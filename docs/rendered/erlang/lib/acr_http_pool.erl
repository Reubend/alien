% [Alien pure view (erlang) | 112 fns, 17 structs | 70 effectful]
% effects: spawn=4
-module(acr_http_pool).
-export([http_pool_default_opts/0, http_pool_new/1, http_pool_request_opts/10, http_pool_dial/4, http_pool_dial_error/4, http_pool_request_pinned/9, http_pool_request/8, http_pool_stats/1, http_pool_close/1, http_pool_req_opts_default/1, http_pool_request_pinned_ex/9]).
-export_type([respval/0]).

%% Pool configuration bounds and default TLS client options.
-record(httppoolopts, {max_conns_per_origin, max_idle_ms, request_timeout_ms, max_concurrent_streams, tls_opts}).

%% Strongly-typed pooled HTTP/HTTPS/H2 response with reuse, PSK resumption, and protocol telemetry.
-record(httppoolresp, {status, headers, body, reused, resumed, protocol}).

%% Opt-in pinned dial target: dial-ip (IPv4 literal) is dialed verbatim, authority ("host[:port]") is sent as
%% Host / :authority with its host as TLS SNI, partition-key isolates per top-level site, tls-opts overlays the
%% pool TLS options, and max-response-bytes > 0 caps the returned body (0 keeps the 16 MiB reader bound).
-record(httppooldial, {dial_ip, authority, partition_key, tls_opts, max_response_bytes}).

%% Aggregate runtime statistics snapshot returned by http-pool-stats.
-record(httppoolstats, {requests, connects, reuses, stale_retries, idle_evictions, psk_resumptions, psk_tickets_cached, h2_conns_opened, h2_streams_muxed, idle_conns, active_conns}).

%% Opaque handle to an actor-supervised connection pool.
-record(httppool, {coord, tok_gen, opts}).

%% One active multiplexed HTTP/2 client connection for an h2c/h2 origin (draining stops new checkouts).
-record(h2slot, {id, client, in_flight, last_used_ns, draining}).

%% Per-origin state: HTTP/1.1+HTTPS idle queue, active count, H2 slots, PSK ticket, and waiters.
-record(originst, {idle, active, waiters, h2_slots, h2_connecting, h2_waiters, ticket}).

%% Complete pool coordinator state including active holder leases, monitored PIDs, and graceful-close drain state.
-record(poolst, {opts, origins, leases, monitored, closing, close_waiters, next_h2_id, requests, connects, reuses, stale_retries, idle_evictions, psk_resumptions, h2_conns_opened, h2_streams_muxed}).

%% Options of http-pool-request-pinned-ex: absolute monotonic deadline (net/acr-monotonic-ns), wire head cap
%% (1..1 MiB, cumulative over interim heads), body cap (0 keeps 16 MiB) and no-reuse (fresh, closed after use).
-record(httppoolreqopts, {deadline_ns, max_header_bytes, max_response_bytes, no_reuse}).

%% Typed pinned response: status, raw header lines in wire order, the final head's raw byte count and the body.
-record(httppoolrespex, {status, header_list, head_bytes, body}).

%% Heterogeneous response map value type returned by acr_http_client readers.
-type respval() :: integer() | string() | #{string() => string()}.

%% Monotonic checkout token allocator messages.
%% -type tokreply() :: {tokval, integer()}.

%% -type tokcmd() :: {toknext, pid()} | {tokstop}.

%% One idle HTTP/1.1 or HTTPS connection awaiting reuse before its expiry deadline.
%% -type idleconn() :: {idletcp, integer(), integer()} | {idletls, acr_tls:tlsconnection(), integer()}.

%% A lease retains the generation-checked TCP handle, even as the borrower spends TLS epochs.
%% -type poollease() :: {leaseh1, string(), integer() | nil} | {leaseh2conn, string()} | {leaseh2stream, string(), integer()}.

%% Replies sent from the pool coordinator to caller actors.
%% -type poolreply() :: {checkouttcp, integer(), integer()} | {checkouttls, integer(), acr_tls:tlsconnection(), string()} | {checkoutfresh, integer(), string()} | {h1opened, integer(), acr_http_parse:dlsrc() | nil} | {checkouth2use, integer(), integer(), acr_h2:h2client(), boolean()} | {checkouth2connect, integer(), string()} | {checkoutdenied, integer(), string()} | {poolcancelack, integer()} | {poolstatsres, integer(), httppoolstats()} | {poolack, integer(), boolean()}.

%% Commands accepted by the pool coordinator actor.
%% -type poolcmd() :: {poolcheckout, string(), boolean(), pid(), integer()} | {poolwaitcancel, string(), boolean(), pid(), integer()} | {poolh1opened, pid(), integer(), acr_http_parse:dlsrc() | nil} | {poolreleaseh1, string(), idleconn() | nil, boolean(), boolean(), boolean(), string(), pid(), integer()} | {poolh2register, string(), acr_h2:h2client() | nil, boolean(), string(), pid(), integer(), integer()} | {poolh2done, string(), integer(), atom(), boolean(), pid(), integer()} | {poolstatsreq, pid(), integer()} | {poolclose, pid(), integer()}.

%% Typed pinned failure. PoolErrTrust is a pre-I/O TLS policy refusal; PoolErrTlsOrConnect is every nil of the
%% TLS connector (never retried); only plaintext dials report PoolErrConnect. PoolErrReset0 means no response byte
%% arrived, unlike PoolErrReset. PoolErrBusy means all retained origin slots are in use.
%% -type httppoolerr() :: {poolerrinvalid, string()} | {poolerrtrust} | {poolerrconnect} | {poolerrtlsorconnect} | {poolerrreset0} | {poolerrreset} | {poolerrtimeout} | {poolerrheadtoolarge} | {poolerrbodytoolarge} | {poolerrprotocol, string()} | {poolerrbusy} | {poolerrclosed}.

% module acr_http_pool

make_httppoolopts(MaxConnsPerOrigin, MaxIdleMs, RequestTimeoutMs, MaxConcurrentStreams, TlsOpts) -> #httppoolopts{max_conns_per_origin = MaxConnsPerOrigin, max_idle_ms = MaxIdleMs, request_timeout_ms = RequestTimeoutMs, max_concurrent_streams = MaxConcurrentStreams, tls_opts = TlsOpts}.
httppoolopts_p(X) -> is_record(X, httppoolopts).
httppoolopts_max_conns_per_origin(#httppoolopts{max_conns_per_origin = Val}) -> Val.
httppoolopts_with_max_conns_per_origin(Rec, Val) -> Rec#httppoolopts{max_conns_per_origin = Val}.
httppoolopts_max_idle_ms(#httppoolopts{max_idle_ms = Val}) -> Val.
httppoolopts_with_max_idle_ms(Rec, Val) -> Rec#httppoolopts{max_idle_ms = Val}.
httppoolopts_request_timeout_ms(#httppoolopts{request_timeout_ms = Val}) -> Val.
httppoolopts_with_request_timeout_ms(Rec, Val) -> Rec#httppoolopts{request_timeout_ms = Val}.
httppoolopts_max_concurrent_streams(#httppoolopts{max_concurrent_streams = Val}) -> Val.
httppoolopts_with_max_concurrent_streams(Rec, Val) -> Rec#httppoolopts{max_concurrent_streams = Val}.
httppoolopts_tls_opts(#httppoolopts{tls_opts = Val}) -> Val.
httppoolopts_with_tls_opts(Rec, Val) -> Rec#httppoolopts{tls_opts = Val}.

make_httppoolresp(Status, Headers, Body, Reused, Resumed, Protocol) -> #httppoolresp{status = Status, headers = Headers, body = Body, reused = Reused, resumed = Resumed, protocol = Protocol}.
httppoolresp_p(X) -> is_record(X, httppoolresp).
httppoolresp_status(#httppoolresp{status = Val}) -> Val.
httppoolresp_with_status(Rec, Val) -> Rec#httppoolresp{status = Val}.
httppoolresp_headers(#httppoolresp{headers = Val}) -> Val.
httppoolresp_with_headers(Rec, Val) -> Rec#httppoolresp{headers = Val}.
httppoolresp_body(#httppoolresp{body = Val}) -> Val.
httppoolresp_with_body(Rec, Val) -> Rec#httppoolresp{body = Val}.
httppoolresp_reused(#httppoolresp{reused = Val}) -> Val.
httppoolresp_with_reused(Rec, Val) -> Rec#httppoolresp{reused = Val}.
httppoolresp_resumed(#httppoolresp{resumed = Val}) -> Val.
httppoolresp_with_resumed(Rec, Val) -> Rec#httppoolresp{resumed = Val}.
httppoolresp_protocol(#httppoolresp{protocol = Val}) -> Val.
httppoolresp_with_protocol(Rec, Val) -> Rec#httppoolresp{protocol = Val}.

make_httppooldial(DialIp, Authority, PartitionKey, TlsOpts, MaxResponseBytes) -> #httppooldial{dial_ip = DialIp, authority = Authority, partition_key = PartitionKey, tls_opts = TlsOpts, max_response_bytes = MaxResponseBytes}.
httppooldial_p(X) -> is_record(X, httppooldial).
httppooldial_dial_ip(#httppooldial{dial_ip = Val}) -> Val.
httppooldial_with_dial_ip(Rec, Val) -> Rec#httppooldial{dial_ip = Val}.
httppooldial_authority(#httppooldial{authority = Val}) -> Val.
httppooldial_with_authority(Rec, Val) -> Rec#httppooldial{authority = Val}.
httppooldial_partition_key(#httppooldial{partition_key = Val}) -> Val.
httppooldial_with_partition_key(Rec, Val) -> Rec#httppooldial{partition_key = Val}.
httppooldial_tls_opts(#httppooldial{tls_opts = Val}) -> Val.
httppooldial_with_tls_opts(Rec, Val) -> Rec#httppooldial{tls_opts = Val}.
httppooldial_max_response_bytes(#httppooldial{max_response_bytes = Val}) -> Val.
httppooldial_with_max_response_bytes(Rec, Val) -> Rec#httppooldial{max_response_bytes = Val}.

make_httppoolstats(Requests, Connects, Reuses, StaleRetries, IdleEvictions, PskResumptions, PskTicketsCached, H2ConnsOpened, H2StreamsMuxed, IdleConns, ActiveConns) -> #httppoolstats{requests = Requests, connects = Connects, reuses = Reuses, stale_retries = StaleRetries, idle_evictions = IdleEvictions, psk_resumptions = PskResumptions, psk_tickets_cached = PskTicketsCached, h2_conns_opened = H2ConnsOpened, h2_streams_muxed = H2StreamsMuxed, idle_conns = IdleConns, active_conns = ActiveConns}.
httppoolstats_p(X) -> is_record(X, httppoolstats).
httppoolstats_requests(#httppoolstats{requests = Val}) -> Val.
httppoolstats_with_requests(Rec, Val) -> Rec#httppoolstats{requests = Val}.
httppoolstats_connects(#httppoolstats{connects = Val}) -> Val.
httppoolstats_with_connects(Rec, Val) -> Rec#httppoolstats{connects = Val}.
httppoolstats_reuses(#httppoolstats{reuses = Val}) -> Val.
httppoolstats_with_reuses(Rec, Val) -> Rec#httppoolstats{reuses = Val}.
httppoolstats_stale_retries(#httppoolstats{stale_retries = Val}) -> Val.
httppoolstats_with_stale_retries(Rec, Val) -> Rec#httppoolstats{stale_retries = Val}.
httppoolstats_idle_evictions(#httppoolstats{idle_evictions = Val}) -> Val.
httppoolstats_with_idle_evictions(Rec, Val) -> Rec#httppoolstats{idle_evictions = Val}.
httppoolstats_psk_resumptions(#httppoolstats{psk_resumptions = Val}) -> Val.
httppoolstats_with_psk_resumptions(Rec, Val) -> Rec#httppoolstats{psk_resumptions = Val}.
httppoolstats_psk_tickets_cached(#httppoolstats{psk_tickets_cached = Val}) -> Val.
httppoolstats_with_psk_tickets_cached(Rec, Val) -> Rec#httppoolstats{psk_tickets_cached = Val}.
httppoolstats_h2_conns_opened(#httppoolstats{h2_conns_opened = Val}) -> Val.
httppoolstats_with_h2_conns_opened(Rec, Val) -> Rec#httppoolstats{h2_conns_opened = Val}.
httppoolstats_h2_streams_muxed(#httppoolstats{h2_streams_muxed = Val}) -> Val.
httppoolstats_with_h2_streams_muxed(Rec, Val) -> Rec#httppoolstats{h2_streams_muxed = Val}.
httppoolstats_idle_conns(#httppoolstats{idle_conns = Val}) -> Val.
httppoolstats_with_idle_conns(Rec, Val) -> Rec#httppoolstats{idle_conns = Val}.
httppoolstats_active_conns(#httppoolstats{active_conns = Val}) -> Val.
httppoolstats_with_active_conns(Rec, Val) -> Rec#httppoolstats{active_conns = Val}.

make_httppool(Coord, TokGen, Opts) -> #httppool{coord = Coord, tok_gen = TokGen, opts = Opts}.
httppool_p(X) -> is_record(X, httppool).
httppool_coord(#httppool{coord = Val}) -> Val.
httppool_with_coord(Rec, Val) -> Rec#httppool{coord = Val}.
httppool_tok_gen(#httppool{tok_gen = Val}) -> Val.
httppool_with_tok_gen(Rec, Val) -> Rec#httppool{tok_gen = Val}.
httppool_opts(#httppool{opts = Val}) -> Val.
httppool_with_opts(Rec, Val) -> Rec#httppool{opts = Val}.

%% Default pool configuration: 8 conns/origin, 30 s idle TTL, 10 s request timeout, 100 H2 streams/conn.
% -spec http_pool_default_opts() -> httppoolopts().
http_pool_default_opts() ->
    make_httppoolopts(8, 30000, 10000, 100, #{}).

%% Clamp positive option value into [lo, hi], substituting dflt when non-positive.
% local
% -spec clamp_pos(integer(), integer(), integer(), integer()) -> integer().
clamp_pos(V, Dflt, Lo, Hi) ->
    X = case (V > 0) of
        true -> V;
        false -> Dflt
    end,
    case (X < Lo) of
        true -> Lo;
        false -> case (X > Hi) of
            true -> Hi;
            false -> X
        end
    end.

%% Normalize user pool options into safe operational bounds.
% local
% -spec norm_opts(httppoolopts()) -> httppoolopts().
norm_opts(O) ->
    make_httppoolopts(
        clamp_pos(httppoolopts_max_conns_per_origin(O), 8, 1, 256),
        clamp_pos(httppoolopts_max_idle_ms(O), 30000, 10, 86400000),
        clamp_pos(httppoolopts_request_timeout_ms(O), 10000, 50, 86400000),
        clamp_pos(httppoolopts_max_concurrent_streams(O), 100, 1, 1024),
        httppoolopts_tls_opts(O)
    ).

%% Actor loop handing out strictly monotonic 64-bit sequence tokens; exits when coord stops or TokStop arrives.
% local
% !caps: !actors
% -spec tok_gen_loop(integer(), pid()) -> atom().
tok_gen_loop(Seq, Coord) ->
    receive
        {toknext, ReplyTo} -> (ReplyTo ! {tokval, Seq}),
        tok_gen_loop(al_wrap((Seq + 1)), Coord);
        {tokstop} -> stopped;
        [down, P, _] when (P =:= Coord) -> stopped
    end.

%% Allocate the next globally unique monotonic token for pool, or -1 if the pool is already stopped.
% local
% !caps: !actors
% -spec next_tok(httppool()) -> integer().
next_tok(Pool) ->
    Me = self(),
    (httppool_tok_gen(Pool) ! {toknext, Me}),
    receive
        {tokval, T0} -> T0
    after 2000 ->
        -1
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to the runtime's registration-free liveness probe
%% (no monitor): whether a local pid names a live actor.
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Compare two ASCII/UTF-8 strings lexicographically by byte value.
% local
% -spec str_lt_loop(string(), string(), integer(), integer(), integer()) -> boolean().
str_lt_loop(A, B, I, Na, Nb) ->
    case ((I >= Na) andalso (I >= Nb)) of
        true -> nil;
        false -> case (I >= Na) of
            true -> true;
            false -> case (I >= Nb) of
                true -> nil;
                false -> case (al_at(A, I) < al_at(B, I)) of
                    true -> true;
                    false -> case (al_at(A, I) > al_at(B, I)) of
                        true -> nil;
                        false -> str_lt_loop(A, B, al_wrap((I + 1)), Na, Nb)
                    end
                end
            end
        end
    end.

%% Reverse-prepend a prefix of (key-str . sym) pairs onto tail in O(1) stack.
% local
% -spec rev_sym_onto(list({string(), atom()}), list({string(), atom()})) -> list({string(), atom()}).
rev_sym_onto(Pre, Tail) ->
    case (Pre =:= nil orelse Pre =:= []) of
        true -> Tail;
        false -> rev_sym_onto(al_cdr(Pre), al_cons(al_car(Pre), Tail))
    end.

%% Tail-recursive insertion of (cons key-str sym) into a sorted list ascending by key-str (O(1) stack).
% local
% -spec insert_sym_key_loop({string(), atom()}, list({string(), atom()}), list({string(), atom()})) -> list({string(), atom()}).
insert_sym_key_loop(Item, Xs, Pre) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> rev_sym_onto(Pre, [Item]);
        false -> case al_truthy(str_lt_loop(al_car(Item), al_car(al_car(Xs)), 0, al_len(al_car(Item)), al_len(al_car(al_car(Xs))))) of
            true -> rev_sym_onto(Pre, al_cons(Item, Xs));
            false -> insert_sym_key_loop(Item, al_cdr(Xs), al_cons(al_car(Xs), Pre))
        end
    end.

%% Insert (cons key-str sym) into a sorted list ascending by key-str.
% local
% -spec insert_sym_key({string(), atom()}, list({string(), atom()})) -> list({string(), atom()}).
insert_sym_key(Item, Xs) ->
    insert_sym_key_loop(Item, Xs, nil).

%% Sort symbol keys deterministically by their string names.
% local
% -spec sort_sym_keys(list(atom()), list({string(), atom()})) -> list({string(), atom()}).
sort_sym_keys(Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            sort_sym_keys(al_cdr(Ks), insert_sym_key(al_cons(al_str(K), K), Acc))
    end.

%% Hash every sorted TLS security option key/value pair into acc.
% local
% -spec hash_tls_opts_loop(#{atom() => string()}, list({string(), atom()}), list(string())) -> list(string()).
hash_tls_opts_loop(M, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_cdr(al_car(Ks)),
            Ks0 = al_car(al_car(Ks)),
            V = maps:get(K, M, nil),
            hash_tls_opts_loop(M, al_cdr(Ks), al_cons((sha256(Ks0) ++ sha256(V)), Acc))
    end.

%% Compute a canonical 32-byte SHA-256 digest binding scheme, host, port, SNI, ALPN, and ALL TLS security
%% options (excluding transient 'session-ticket and 'timeout-ms) so distinct trust scopes never share conns.
% local
% -spec tls_scope_digest(string(), string(), integer(), #{atom() => string()}, string()) -> string().
tls_scope_digest(Scheme, Host, Port, Topts, Alpn) ->
    Sni = al_map_get_or(Topts, sni, Host),
    Insec = case (al_map_get_or(Topts, 'insecure-skip-verify', "false") =:= "true") of
        true -> "true";
        false -> "false"
    end,
    M0 = maps:remove('timeout-ms', maps:remove('session-ticket', Topts)),
    M1 = al_put(al_put(al_put(M0, sni, Sni), alpn, Alpn), 'insecure-skip-verify', Insec),
    Sorted = sort_sym_keys(maps:keys(M1), nil),
    Hdr = ("alien-http-pool-tls-scope-v1" ++ sha256(Scheme) ++ sha256(Host) ++ sha256(al_str(Port))),
    Parts = hash_tls_opts_loop(M1, Sorted, [Hdr]),
    sha256(bytes_concat(Parts)).

%% Canonical origin + security scope key; TLS schemes ("https", "h2") include full TLS scope digest.
% local
% -spec origin_key_for(string(), string(), integer(), #{atom() => string()}) -> string().
origin_key_for(Scheme, Host, Port, Topts) ->
    case (Scheme =:= "https") of
        true -> ("https://" ++ Host ++ ":" ++ al_str(Port) ++ "#" ++ tls_scope_digest("https", Host, Port, Topts, "http/1.1"));
        false -> case (Scheme =:= "h2") of
            true -> ("h2://" ++ Host ++ ":" ++ al_str(Port) ++ "#" ++ tls_scope_digest("h2", Host, Port, Topts, "h2"));
            false -> (Scheme ++ "://" ++ Host ++ ":" ++ al_str(Port))
        end
    end.

%% True when s[i, n) holds no control byte, space or DEL (partition keys are opaque visible strings).
% local
% -spec visible_p(string(), integer(), integer()) -> boolean().
visible_p(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case ((al_at(S, I) =< 32) orelse (al_at(S, I) =:= 127)) of
            true -> nil;
            false -> visible_p(S, al_wrap((I + 1)), N)
        end
    end.

%% Drop every caller header whose OWS-trimmed name is "host" (any case) so only the pinned authority is sent.
% local
% -spec strip_host_headers(#{string() => string()}, list(string()), #{string() => string()}) -> #{string() => string()}.
strip_host_headers(Hdrs, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            K = al_car(Ks),
            strip_host_headers(
                Hdrs,
                al_cdr(Ks),
                case (acr_http_parse:http_ascii_lower(acr_http_parse:http_trim_ows(K)) =:= "host") of
                    true -> Acc;
                    false -> al_put(Acc, K, maps:get(K, Hdrs, nil))
                end
            )
    end.

%% Reject caller-controlled HTTP/1.1 framing and connection headers (case-insensitive, OWS-trimmed) so a
%% caller cannot smuggle pipelined requests or desynchronize keep-alive state on a pooled connection.
% local
% -spec pool_h1_headers_safe_p(#{string() => string()}, list(string())) -> boolean().
pool_h1_headers_safe_p(Headers, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false ->
            Name = acr_http_parse:http_ascii_lower(acr_http_parse:http_trim_ows(al_car(Keys))),
            case (not ((Name =:= "transfer-encoding") orelse
                (Name =:= "content-length") orelse
                (Name =:= "connection"))) of
                true ->
                    pool_h1_headers_safe_p(Headers, al_cdr(Keys));
                false -> nil
            end
    end.

%% Pool key binding partition-key, scheme, dial-ip, port, authority, body cap (an H2 connection's max-body) and,
%% for TLS, the full TLS scope digest; the "dial:" prefix keeps it disjoint from every legacy origin key.
% local
% -spec dial_origin_key(string(), string(), integer(), string(), string(), #{atom() => string()}, integer()) -> string().
dial_origin_key(Scheme, Ip, Port, Auth, Part, Topts, Cap) ->
    TlsD = case (Scheme =:= "https") of
        true -> tls_scope_digest("https", Ip, Port, Topts, "http/1.1");
        false -> case (Scheme =:= "h2") of
            true -> tls_scope_digest("h2", Ip, Port, Topts, "h2");
            false -> ""
        end
    end,
    ("dial:" ++ Scheme ++ "://" ++ Ip ++ ":" ++ al_str(Port) ++ "#" ++ sha256(
    bytes_concat(
        [
            "alien-http-pool-dial-v1",
            sha256(Scheme),
            sha256(Ip),
            sha256(al_str(Port)),
            sha256(Auth),
            sha256(Part),
            sha256(TlsD),
            sha256(al_str(Cap))
        ]
    )
)).

make_h2slot(Id, Client, InFlight, LastUsedNs, Draining) -> #h2slot{id = Id, client = Client, in_flight = InFlight, last_used_ns = LastUsedNs, draining = Draining}.
h2slot_p(X) -> is_record(X, h2slot).
h2slot_id(#h2slot{id = Val}) -> Val.
h2slot_with_id(Rec, Val) -> Rec#h2slot{id = Val}.
h2slot_client(#h2slot{client = Val}) -> Val.
h2slot_with_client(Rec, Val) -> Rec#h2slot{client = Val}.
h2slot_in_flight(#h2slot{in_flight = Val}) -> Val.
h2slot_with_in_flight(Rec, Val) -> Rec#h2slot{in_flight = Val}.
h2slot_last_used_ns(#h2slot{last_used_ns = Val}) -> Val.
h2slot_with_last_used_ns(Rec, Val) -> Rec#h2slot{last_used_ns = Val}.
h2slot_draining(#h2slot{draining = Val}) -> Val.
h2slot_with_draining(Rec, Val) -> Rec#h2slot{draining = Val}.

make_originst(Idle, Active, Waiters, H2Slots, H2Connecting, H2Waiters, Ticket) -> #originst{idle = Idle, active = Active, waiters = Waiters, h2_slots = H2Slots, h2_connecting = H2Connecting, h2_waiters = H2Waiters, ticket = Ticket}.
originst_p(X) -> is_record(X, originst).
originst_idle(#originst{idle = Val}) -> Val.
originst_with_idle(Rec, Val) -> Rec#originst{idle = Val}.
originst_active(#originst{active = Val}) -> Val.
originst_with_active(Rec, Val) -> Rec#originst{active = Val}.
originst_waiters(#originst{waiters = Val}) -> Val.
originst_with_waiters(Rec, Val) -> Rec#originst{waiters = Val}.
originst_h2_slots(#originst{h2_slots = Val}) -> Val.
originst_with_h2_slots(Rec, Val) -> Rec#originst{h2_slots = Val}.
originst_h2_connecting(#originst{h2_connecting = Val}) -> Val.
originst_with_h2_connecting(Rec, Val) -> Rec#originst{h2_connecting = Val}.
originst_h2_waiters(#originst{h2_waiters = Val}) -> Val.
originst_with_h2_waiters(Rec, Val) -> Rec#originst{h2_waiters = Val}.
originst_ticket(#originst{ticket = Val}) -> Val.
originst_with_ticket(Rec, Val) -> Rec#originst{ticket = Val}.

make_poolst(Opts, Origins, Leases, Monitored, Closing, CloseWaiters, NextH2Id, Requests, Connects, Reuses, StaleRetries, IdleEvictions, PskResumptions, H2ConnsOpened, H2StreamsMuxed) -> #poolst{opts = Opts, origins = Origins, leases = Leases, monitored = Monitored, closing = Closing, close_waiters = CloseWaiters, next_h2_id = NextH2Id, requests = Requests, connects = Connects, reuses = Reuses, stale_retries = StaleRetries, idle_evictions = IdleEvictions, psk_resumptions = PskResumptions, h2_conns_opened = H2ConnsOpened, h2_streams_muxed = H2StreamsMuxed}.
poolst_p(X) -> is_record(X, poolst).
poolst_opts(#poolst{opts = Val}) -> Val.
poolst_with_opts(Rec, Val) -> Rec#poolst{opts = Val}.
poolst_origins(#poolst{origins = Val}) -> Val.
poolst_with_origins(Rec, Val) -> Rec#poolst{origins = Val}.
poolst_leases(#poolst{leases = Val}) -> Val.
poolst_with_leases(Rec, Val) -> Rec#poolst{leases = Val}.
poolst_monitored(#poolst{monitored = Val}) -> Val.
poolst_with_monitored(Rec, Val) -> Rec#poolst{monitored = Val}.
poolst_closing(#poolst{closing = Val}) -> Val.
poolst_with_closing(Rec, Val) -> Rec#poolst{closing = Val}.
poolst_close_waiters(#poolst{close_waiters = Val}) -> Val.
poolst_with_close_waiters(Rec, Val) -> Rec#poolst{close_waiters = Val}.
poolst_next_h2_id(#poolst{next_h2_id = Val}) -> Val.
poolst_with_next_h2_id(Rec, Val) -> Rec#poolst{next_h2_id = Val}.
poolst_requests(#poolst{requests = Val}) -> Val.
poolst_with_requests(Rec, Val) -> Rec#poolst{requests = Val}.
poolst_connects(#poolst{connects = Val}) -> Val.
poolst_with_connects(Rec, Val) -> Rec#poolst{connects = Val}.
poolst_reuses(#poolst{reuses = Val}) -> Val.
poolst_with_reuses(Rec, Val) -> Rec#poolst{reuses = Val}.
poolst_stale_retries(#poolst{stale_retries = Val}) -> Val.
poolst_with_stale_retries(Rec, Val) -> Rec#poolst{stale_retries = Val}.
poolst_idle_evictions(#poolst{idle_evictions = Val}) -> Val.
poolst_with_idle_evictions(Rec, Val) -> Rec#poolst{idle_evictions = Val}.
poolst_psk_resumptions(#poolst{psk_resumptions = Val}) -> Val.
poolst_with_psk_resumptions(Rec, Val) -> Rec#poolst{psk_resumptions = Val}.
poolst_h2_conns_opened(#poolst{h2_conns_opened = Val}) -> Val.
poolst_with_h2_conns_opened(Rec, Val) -> Rec#poolst{h2_conns_opened = Val}.
poolst_h2_streams_muxed(#poolst{h2_streams_muxed = Val}) -> Val.
poolst_with_h2_streams_muxed(Rec, Val) -> Rec#poolst{h2_streams_muxed = Val}.

%% Empty per-origin state record.
% local
% -spec empty_origin() -> originst().
empty_origin() ->
    make_originst(nil, 0, nil, nil, 0, nil, "").

%% True when method is safe for one transparent retry after a 0-byte stale keep-alive EOF/reset.
% local
% -spec idempotent_method_p(string()) -> boolean().
idempotent_method_p(Method) ->
    ((Method =:= "GET") orelse
        (Method =:= "HEAD") orelse
        (Method =:= "PUT") orelse
        (Method =:= "DELETE")).

%% Remaining milliseconds until deadline-ns (0 when expired).
% local
% !caps: !io
% -spec ms_left(integer()) -> integer().
ms_left(DeadlineNs) ->
    Rem = al_wrap((DeadlineNs - acr_net:acr_monotonic_ns())),
    case (Rem =< 0) of
        true -> 0;
        false -> al_wrap(al_div(al_wrap((Rem + 999999)), 1000000))
    end.

%% Safe send ignoring full/dead mailboxes on cleanup or cancel paths.
% local
% !caps: (!actors !try)
% -spec safe_send(pid(), M) -> boolean().
safe_send(To, Msg) ->
    R = al_try(fun() -> (To ! Msg),
    true end),
    ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)).

%% Close one IdleConn (plain TCP fd or TLSConnection) cleanly.
% local
% !caps: (!io !try)
% -spec close_idle_conn(idleconn()) -> boolean().
close_idle_conn(C) ->
    case C of
        {idletcp, Fd, _} -> acr_net:acr_tcp_close(Fd);
        {idletls, Conn, _} -> _ = al_try(fun() -> acr_tls:acr_tls_close(Conn) end),
        true;
        _ -> nil
    end.

%% Close one H2Client asynchronously so the coordinator never blocks on transport teardown.
% local
% !caps: (!io !actors !try)
% -spec close_h2_async(acr_h2:h2client()) -> boolean().
close_h2_async(Cli) ->
    spawn(fun() -> al_apply(fun() -> al_try(fun() -> acr_h2:acr_h2_close(Cli) end),
    closed end, nil) end),
    true.

%% Extract the stable transport handle without relying on an old TLS epoch to close it.
% local
% -spec src_handle(acr_http_parse:dlsrc()) -> integer().
src_handle(S) ->
    case S of
        _ -> fd;
        _ -> case tc of
            _ -> fd;
            _ -> nil
        end;
        _ -> nil
    end.

%% The handle remains safe to close after another path closes the same generation.
% local
% -spec idle_handle(idleconn()) -> integer().
idle_handle(C) ->
    case C of
        {idletcp, Fd, _} -> Fd;
        {idletls, Tc, _} -> src_handle(acr_http_parse:dltls(Tc));
        _ -> nil
    end.

%% Expiry timestamp in ns of an IdleConn.
% local
% -spec idle_expires(idleconn()) -> integer().
idle_expires(C) ->
    case C of
        {idletcp, _, Exp} -> Exp;
        {idletls, _, Exp_1} -> Exp_1;
        _ -> nil
    end.

%% Close every IdleConn in xs and return the count closed.
% local
% !caps: (!io !try)
% -spec close_idle_list(list(idleconn()), integer()) -> integer().
close_idle_list(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false ->
            close_idle_conn(al_car(Xs)),
            close_idle_list(al_cdr(Xs), al_wrap((Acc + 1)))
    end.

%% Partition idle entries into unexpired (kept in order) and expired (closed immediately).
% local
% !caps: (!io !try)
% -spec prune_idle_list(list(idleconn()), integer(), list(idleconn()), integer()) -> {list(idleconn()), integer()}.
prune_idle_list(Xs, Now, Keep, Evicted) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> al_cons(lists:reverse(Keep), Evicted);
        false ->
            C = al_car(Xs),
            case (idle_expires(C) =< Now) of
                true ->
                    close_idle_conn(C),
                    prune_idle_list(al_cdr(Xs), Now, Keep, al_wrap((Evicted + 1)));
                false -> prune_idle_list(al_cdr(Xs), Now, al_cons(C, Keep), Evicted)
            end
    end.

%% Evict idle H2 slots (in-flight == 0) that are past idle-ns or draining; returns (cons kept evicted).
% local
% !caps: (!io !actors !try)
% -spec prune_h2_slots(list(h2slot()), integer(), integer(), list(h2slot()), integer()) -> {list(h2slot()), integer()}.
prune_h2_slots(Slots, Now, IdleNs, Keep, Evicted) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> al_cons(lists:reverse(Keep), Evicted);
        false ->
            S = al_car(Slots),
            case ((h2slot_in_flight(S) =:= 0) andalso
                (al_truthy(h2slot_draining(S)) orelse (al_wrap((h2slot_last_used_ns(S) + IdleNs)) =< Now))) of
                true ->
                    close_h2_async(h2slot_client(S)),
                    prune_h2_slots(al_cdr(Slots), Now, IdleNs, Keep, al_wrap((Evicted + 1)));
                false -> prune_h2_slots(al_cdr(Slots), Now, IdleNs, al_cons(S, Keep), Evicted)
            end
    end.

%% No outstanding work can depend on an origin once its leases and waiters are gone.
% local
% -spec origin_quiescent_p(originst()) -> boolean().
origin_quiescent_p(O) ->
    case (originst_active(O) =:= 0) of
        true ->
            case (originst_h2_connecting(O) =:= 0) of
                true ->
                    case al_null(originst_waiters(O)) of
                        true ->
                            case al_null(originst_h2_waiters(O)) of
                                true ->
                                    h2_slots_idle_p(originst_h2_slots(O));
                                false -> nil
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% Do not evict an H2 origin while any multiplexed stream still uses it.
% local
% -spec h2_slots_idle_p(list(h2slot())) -> boolean().
h2_slots_idle_p(Xs) ->
    case (Xs =:= nil orelse Xs =:= []) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (h2slot_in_flight(al_car(Xs)) =:= 0) of
                true ->
                    h2_slots_idle_p(al_cdr(Xs));
                false -> nil
            end
    end.

%% Evict expired connections and tickets, then drop origins with no remaining state.
% local
% !caps: (!io !actors !try)
% -spec prune_all_origins(poolst(), list(string()), integer()) -> poolst().
prune_all_origins(St, Ks, Now) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            K = al_car(Ks),
            O = maps:get(K, poolst_origins(St), nil),
            IdleNs = al_wrap((httppoolopts_max_idle_ms(poolst_opts(St)) * 1000000)),
            Pr1 = prune_idle_list(originst_idle(O), Now, nil, 0),
            Pr2 = prune_h2_slots(originst_h2_slots(O), Now, IdleNs, nil, 0),
            Ticket = fresh_ticket_or_empty(originst_ticket(O)),
            O1 = originst_with_ticket(
                originst_with_h2_slots(originst_with_idle(O, al_car(Pr1)), al_car(Pr2)),
                Ticket
            ),
            Ev = al_wrap((al_cdr(Pr1) + al_cdr(Pr2))),
            Empty = case al_null(al_car(Pr1)) of
                true ->
                    case al_null(al_car(Pr2)) of
                        true ->
                            case (Ticket =:= "") of true -> origin_quiescent_p(O1); false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            Origins = poolst_origins(St),
            St1 = poolst_with_idle_evictions(
                poolst_with_origins(
                    St,
                    case al_truthy(Empty) of
                        true -> maps:remove(K, Origins);
                        false -> al_put(Origins, K, O1)
                    end
                ),
                al_wrap((poolst_idle_evictions(St) + Ev))
            ),
            prune_all_origins(St1, al_cdr(Ks), Now)
    end.

%% Bound retained origin keys, including those holding only idle sockets or TLS tickets.
% local
% -spec max_origins() -> integer().
max_origins() ->
    256.

%% Evict one quiescent origin under table pressure, even if it still has idle sockets or a fresh ticket.
% local
% !caps: (!io !actors !try)
% -spec evict_origin(poolst(), list(string())) -> poolst().
evict_origin(St, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            Os = poolst_origins(St),
            K = al_car(Ks),
            O = maps:get(K, Os, nil),
            case (not al_truthy(origin_quiescent_p(O))) of
                true -> evict_origin(St, al_cdr(Ks));
                false ->
                    H1 = close_idle_list(originst_idle(O), 0),
                    H2 = originst_h2_slots(O),
                    drain_h2_slots_on_close(H2, nil),
                    poolst_with_idle_evictions(
                        poolst_with_origins(St, maps:remove(K, Os)),
                        al_wrap((poolst_idle_evictions(St) + al_wrap((H1 + al_len(H2)))))
                    )
            end
    end.

%% Earliest idle expiry timestamp across a single H1 idle list.
% local
% -spec min_idle_exp(list(idleconn()), integer()) -> integer().
min_idle_exp(Xs, Best) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Best;
        false ->
            E = idle_expires(al_car(Xs)),
            min_idle_exp(
                al_cdr(Xs),
                case ((Best =:= 0) orelse (E < Best)) of
                    true -> E;
                    false -> Best
                end
            )
    end.

%% Earliest idle expiry timestamp across idle (in-flight == 0) H2 slots.
% local
% -spec min_h2_exp(list(h2slot()), integer(), integer()) -> integer().
min_h2_exp(Slots, IdleNs, Best) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Best;
        false ->
            S = al_car(Slots),
            case (h2slot_in_flight(S) =:= 0) of
                true ->
                    E = al_wrap((h2slot_last_used_ns(S) + IdleNs)),
                    min_h2_exp(
                        al_cdr(Slots),
                        IdleNs,
                        case ((Best =:= 0) orelse (E < Best)) of
                            true -> E;
                            false -> Best
                        end
                    );
                false -> min_h2_exp(al_cdr(Slots), IdleNs, Best)
            end
    end.

%% Earliest idle expiry timestamp across all origins (0 when no idle connections exist).
% local
% -spec next_evict_ns(#{string() => originst()}, list(string()), integer(), integer()) -> integer().
next_evict_ns(Origins, Ks, IdleNs, Best) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Best;
        false ->
            O = maps:get(al_car(Ks), Origins, nil),
            B1 = min_idle_exp(originst_idle(O), Best),
            B2 = min_h2_exp(originst_h2_slots(O), IdleNs, B1),
            next_evict_ns(Origins, al_cdr(Ks), IdleNs, B2)
    end.

%% Remove a waiter matching both reply-to pid and tok from a waiter queue.
% local
% -spec drop_waiter(list({pid(), integer()}), pid(), integer(), list({pid(), integer()})) -> list({pid(), integer()}).
drop_waiter(Ws, Who, Tok, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case ((al_car(al_car(Ws)) =:= Who) andalso (al_cdr(al_car(Ws)) =:= Tok)) of
            true -> drop_waiter(al_cdr(Ws), Who, Tok, Acc);
            false -> drop_waiter(al_cdr(Ws), Who, Tok, al_cons(al_car(Ws), Acc))
        end
    end.

%% Remove every waiter belonging to exited actor who from a waiter queue.
% local
% -spec drop_waiters_of(list({pid(), integer()}), pid(), list({pid(), integer()})) -> list({pid(), integer()}).
drop_waiters_of(Ws, Who, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(al_car(Ws)) =:= Who) of
            true -> drop_waiters_of(al_cdr(Ws), Who, Acc);
            false -> drop_waiters_of(al_cdr(Ws), Who, al_cons(al_car(Ws), Acc))
        end
    end.

%% Reply CheckoutDenied to every waiting actor in ws.
% local
% !caps: (!actors !try)
% -spec fail_waiters(list({pid(), integer()}), string()) -> boolean().
fail_waiters(Ws, Reason) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            safe_send(al_car(al_car(Ws)), {checkoutdenied, al_cdr(al_car(Ws)), Reason}),
            fail_waiters(al_cdr(Ws), Reason)
    end.

%% Reply PoolAck to every pending PoolClose caller.
% local
% !caps: (!actors !try)
% -spec ack_close_waiters(list({pid(), integer()}), boolean()) -> boolean().
ack_close_waiters(Ws, Ok) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            safe_send(al_car(al_car(Ws)), {poolack, al_cdr(al_car(Ws)), Ok}),
            ack_close_waiters(al_cdr(Ws), Ok)
    end.

%% Close idle H2 slots immediately and mark busy H2 slots as draining during PoolClose.
% local
% !caps: (!io !actors !try)
% -spec drain_h2_slots_on_close(list(h2slot()), list(h2slot())) -> list(h2slot()).
drain_h2_slots_on_close(Slots, Keep) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> lists:reverse(Keep);
        false ->
            S = al_car(Slots),
            case (h2slot_in_flight(S) =:= 0) of
                true ->
                    close_h2_async(h2slot_client(S)),
                    drain_h2_slots_on_close(al_cdr(Slots), Keep);
                false -> drain_h2_slots_on_close(al_cdr(Slots), al_cons(h2slot_with_draining(S, true), Keep))
            end
    end.

%% Begin graceful close across all origins: close idle conns/H2 slots, mark busy H2 draining, fail waiters.
% local
% !caps: (!io !actors !try)
% -spec begin_close_origins(#{string() => originst()}, list(string())) -> #{string() => originst()}.
begin_close_origins(Origins, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Origins;
        false ->
            K = al_car(Ks),
            O = maps:get(K, Origins, nil),
            close_idle_list(originst_idle(O), 0),
            fail_waiters(originst_waiters(O), "pool closed"),
            fail_waiters(originst_h2_waiters(O), "pool closed"),
            RemH2 = drain_h2_slots_on_close(originst_h2_slots(O), nil),
            O1 = originst_with_h2_waiters(
                originst_with_h2_slots(originst_with_waiters(originst_with_idle(O, nil), nil), RemH2),
                nil
            ),
            begin_close_origins(al_put(Origins, K, O1), al_cdr(Ks))
    end.

%% True when zero in-flight H1 requests, zero H2 connects, and zero busy H2 slots remain across all origins.
% local
% -spec origins_drained_p(#{string() => originst()}, list(string())) -> boolean().
origins_drained_p(Origins, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            O = maps:get(al_car(Ks), Origins, nil),
            case ((originst_active(O) > 0) orelse
                (originst_h2_connecting(O) > 0) orelse
                (not al_null(originst_h2_slots(O)))) of
                true -> nil;
                false -> origins_drained_p(Origins, al_cdr(Ks))
            end
    end.

%% Record a holder's active lease, monitoring each caller PID at most once until its 'down arrives.
% local
% !caps: !actors
% -spec track_lease(poolst(), pid(), integer(), poollease()) -> poolst().
track_lease(St, Holder, Tok, Lease) ->
    Ls = poolst_leases(St),
    Hm = al_map_get_or(Ls, Holder, nil),
    Mon = poolst_monitored(St),
    St0 = case maps:is_key(Holder, Mon) of
        true -> St;
        false ->
            erlang:monitor(process, Holder),
            poolst_with_monitored(St, al_put(Mon, Holder, true))
    end,
    poolst_with_leases(
        St0,
        al_put(Ls, Holder, al_put(case (Hm =:= nil orelse Hm =:= []) of
            true -> #{};
            false -> Hm
        end, Tok, Lease))
    ).

%% Look up the lease before accepting a socket from a fresh connector or releasing a handle.
% local
% -spec holder_lease(poolst(), pid(), integer()) -> poollease() | nil.
holder_lease(St, Holder, Tok) ->
    Hm = al_map_get_or(poolst_leases(St), Holder, nil),
    case (Hm =:= nil orelse Hm =:= []) of
        true -> nil;
        false -> al_map_get_or(Hm, Tok, nil)
    end.

%% Remove a holder's lease for tok; returns (cons updated-st found-bool).
% local
% -spec untrack_lease(poolst(), pid(), integer()) -> {poolst(), boolean()}.
untrack_lease(St, Holder, Tok) ->
    Ls = poolst_leases(St),
    Hm = al_map_get_or(Ls, Holder, nil),
    case ((Hm =:= nil orelse Hm =:= []) orelse (not maps:is_key(Tok, Hm))) of
        true -> [St];
        false ->
            Hm1 = maps:remove(Tok, Hm),
            Ls1 = case (al_len(Hm1) =:= 0) of
                true -> maps:remove(Holder, Ls);
                false -> al_put(Ls, Holder, Hm1)
            end,
            al_cons(poolst_with_leases(St, Ls1), true)
    end.

%% Aggregate idle/active/ticket counts across origins for http-pool-stats.
% local
% -spec sum_origin_counts(#{string() => originst()}, list(string()), integer(), integer(), integer()) -> {integer(), integer(), integer()}.
sum_origin_counts(Origins, Ks, IdleC, ActC, TktC) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> al_vec([IdleC, ActC, TktC]);
        false ->
            O = maps:get(al_car(Ks), Origins, nil),
            Ic = al_wrap((IdleC + al_len(originst_idle(O)))),
            Ac = al_wrap((ActC + al_wrap((originst_active(O) + al_len(originst_h2_slots(O)))))),
            Tc = case (al_len(originst_ticket(O)) > 0) of
                true -> al_wrap((TktC + 1));
                false -> TktC
            end,
            sum_origin_counts(Origins, al_cdr(Ks), Ic, Ac, Tc)
    end.

%% Build an HttpPoolStats snapshot from current coordinator state.
% local
% -spec build_stats(poolst()) -> httppoolstats().
build_stats(St) ->
    C = sum_origin_counts(poolst_origins(St), maps:keys(poolst_origins(St)), 0, 0, 0),
    make_httppoolstats(
        poolst_requests(St),
        poolst_connects(St),
        poolst_reuses(St),
        poolst_stale_retries(St),
        poolst_idle_evictions(St),
        poolst_psk_resumptions(St),
        al_at(C, 2),
        poolst_h2_conns_opened(St),
        poolst_h2_streams_muxed(St),
        al_at(C, 0),
        al_at(C, 1)
    ).

%% Count non-draining H2 slots for an origin.
% local
% -spec h2_live_slot_count(list(h2slot()), integer()) -> integer().
h2_live_slot_count(Slots, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> Acc;
        false ->
            h2_live_slot_count(
                al_cdr(Slots),
                case al_truthy(h2slot_draining(al_car(Slots))) of
                    true -> Acc;
                    false -> al_wrap((Acc + 1))
                end
            )
    end.

%% Find the first non-draining H2Slot with in-flight < max-streams, returning (cons matched updated-slots).
% local
% -spec h2_acquire_slot(list(h2slot()), integer(), integer(), list(h2slot())) -> {h2slot() | nil, list(h2slot())}.
h2_acquire_slot(Slots, MaxS, Now, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> al_cons(nil, lists:reverse(Acc));
        false ->
            S = al_car(Slots),
            case ((not al_truthy(h2slot_draining(S))) andalso (h2slot_in_flight(S) < MaxS)) of
                true ->
                    S1 = h2slot_with_last_used_ns(h2slot_with_in_flight(S, al_wrap((h2slot_in_flight(S) + 1))), Now),
                    al_cons(S1, (lists:reverse(Acc) ++ al_cons(S1, al_cdr(Slots))));
                false -> h2_acquire_slot(al_cdr(Slots), MaxS, Now, al_cons(S, Acc))
            end
    end.

%% Transfer a checked-out connection without dropping the coordinator's closeable reference.
% local
% !caps: (!actors !try)
% -spec grant_h1(poolst(), string(), pid(), integer(), idleconn() | nil, string()) -> {poolst(), boolean()}.
grant_h1(St, Origin, Holder, Tok, C, Ticket) ->
    Next = track_lease(
        St,
        Holder,
        Tok,
        {leaseh1, Origin, case (C =:= nil orelse C =:= []) of
            true -> nil;
            false -> idle_handle(C)
        end}
    ),
    Ok = case al_truthy(a___acr_rt_pid_alive(Holder)) of
        true ->
            case C of
                {idletcp, Fd, _} -> safe_send(Holder, {checkouttcp, Tok, Fd});
                {idletls, Tc, _} -> safe_send(Holder, {checkouttls, Tok, Tc, Ticket});
                _ -> safe_send(Holder, {checkoutfresh, Tok, Ticket})
            end;
        false -> nil
    end,
    al_cons(Next, Ok).

%% Abandon an undelivered grant; close the handle before freeing the slot.
% local
% !caps: (!io !actors !try)
% -spec abandon_h1(poolst(), string(), pid(), integer(), integer() | nil) -> poolst().
abandon_h1(St, Origin, Holder, Tok, Handle) ->
    case (Handle =:= nil orelse Handle =:= []) of
        true -> nil;
        false -> acr_net:acr_tcp_close(Handle)
    end,
    release_h1_core(al_car(untrack_lease(St, Holder, Tok)), Origin, nil).

%% Handle an HTTP/1.1 or HTTPS checkout request for origin.
% local
% !caps: (!io !actors !try)
% -spec coord_checkout_h1(poolst(), string(), pid(), integer(), integer()) -> poolst().
coord_checkout_h1(St, Origin, ReplyTo, Tok, Now) ->
    case al_truthy(poolst_closing(St)) of
        true ->
            safe_send(ReplyTo, {checkoutdenied, Tok, "pool closed"}),
            St;
        false ->
            O0 = al_map_get_or(poolst_origins(St), Origin, empty_origin()),
            Pr = prune_idle_list(originst_idle(O0), Now, nil, 0),
            O = originst_with_idle(O0, al_car(Pr)),
            St0 = poolst_with_idle_evictions(
                poolst_with_requests(St, al_wrap((poolst_requests(St) + 1))),
                al_wrap((poolst_idle_evictions(St) + al_cdr(Pr)))
            ),
            Idle = originst_idle(O),
            MaxC = httppoolopts_max_conns_per_origin(poolst_opts(St0)),
            case (not (Idle =:= nil orelse Idle =:= [])) of
                true -> C = al_car(Idle),
                O1 = originst_with_active(originst_with_idle(O, al_cdr(Idle)), al_wrap((originst_active(O) + 1))),
                St1 = poolst_with_reuses(
                    poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1)),
                    al_wrap((poolst_reuses(St0) + 1))
                ),
                G = grant_h1(St1, Origin, ReplyTo, Tok, C, originst_ticket(O)),
                case al_truthy(al_cdr(G)) of
                    true -> al_car(G);
                    false -> abandon_h1(al_car(G), Origin, ReplyTo, Tok, idle_handle(C))
                end;
                false -> case (originst_active(O) < MaxC) of
                    true -> O1_1 = originst_with_active(O, al_wrap((originst_active(O) + 1))),
                    St1_1 = poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1_1)),
                    G_1 = grant_h1(St1_1, Origin, ReplyTo, Tok, nil, originst_ticket(O)),
                    case al_truthy(al_cdr(G_1)) of
                        true -> al_car(G_1);
                        false -> abandon_h1(al_car(G_1), Origin, ReplyTo, Tok, nil)
                    end;
                    false -> case al_truthy(a___acr_rt_pid_alive(ReplyTo)) of
                        true -> O1_2 = originst_with_waiters(O, (originst_waiters(O) ++ [al_cons(ReplyTo, Tok)])),
                        poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1_2));
                        false -> St0
                    end
                end
            end
    end.

%% Handle an H2 (h2c or h2 over TLS) checkout request for origin, sharing non-draining slots up to max-streams.
% local
% !caps: (!actors !try)
% -spec coord_checkout_h2(poolst(), string(), pid(), integer(), integer()) -> poolst().
coord_checkout_h2(St, Origin, ReplyTo, Tok, Now) ->
    case al_truthy(poolst_closing(St)) of
        true ->
            safe_send(ReplyTo, {checkoutdenied, Tok, "pool closed"}),
            St;
        false ->
            O = al_map_get_or(poolst_origins(St), Origin, empty_origin()),
            St0 = poolst_with_requests(St, al_wrap((poolst_requests(St) + 1))),
            MaxC = httppoolopts_max_conns_per_origin(poolst_opts(St0)),
            MaxS = httppoolopts_max_concurrent_streams(poolst_opts(St0)),
            LiveCnt = h2_live_slot_count(originst_h2_slots(O), 0),
            Acq = h2_acquire_slot(originst_h2_slots(O), MaxS, Now, nil),
            Slot = al_car(Acq),
            case (not al_truthy(a___acr_rt_pid_alive(ReplyTo))) of
                true -> St0;
                false -> case (not (Slot =:= nil orelse Slot =:= [])) of
                    true -> case al_truthy(safe_send(ReplyTo, {checkouth2use, Tok, h2slot_id(Slot), h2slot_client(Slot), true})) of
                        true ->
                            track_lease(
                                poolst_with_h2_streams_muxed(
                                    poolst_with_reuses(
                                        poolst_with_origins(
                                            St0,
                                            al_put(poolst_origins(St0), Origin, originst_with_h2_slots(O, al_cdr(Acq)))
                                        ),
                                        al_wrap((poolst_reuses(St0) + 1))
                                    ),
                                    al_wrap((poolst_h2_streams_muxed(St0) + 1))
                                ),
                                ReplyTo,
                                Tok,
                                {leaseh2stream, Origin, h2slot_id(Slot)}
                            );
                        false -> St0
                    end;
                    false -> case ((LiveCnt =:= 0) andalso (originst_h2_connecting(O) > 0)) of
                        true -> O1 = originst_with_h2_waiters(O, (originst_h2_waiters(O) ++ [al_cons(ReplyTo, Tok)])),
                        poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1));
                        false -> case (al_wrap((LiveCnt + originst_h2_connecting(O))) < MaxC) of
                            true -> case al_truthy(safe_send(ReplyTo, {checkouth2connect, Tok, originst_ticket(O)})) of
                                true ->
                                    O1_1 = originst_with_h2_connecting(O, al_wrap((originst_h2_connecting(O) + 1))),
                                    track_lease(
                                        poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1_1)),
                                        ReplyTo,
                                        Tok,
                                        {leaseh2conn, Origin}
                                    );
                                false -> St0
                            end;
                            false -> O1_2 = originst_with_h2_waiters(O, (originst_h2_waiters(O) ++ [al_cons(ReplyTo, Tok)])),
                            poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1_2))
                        end
                    end
                end
            end
    end.

%% Dispatch waiting H2 actors onto available non-draining slots or allow one to open a fresh H2 connection.
% local
% !caps: (!actors !try)
% -spec h2_wake_waiters(poolst(), string(), originst(), integer()) -> poolst().
h2_wake_waiters(St, Origin, O, Now) ->
    Ws = originst_h2_waiters(O),
    case ((Ws =:= nil orelse Ws =:= []) orelse al_truthy(poolst_closing(St))) of
        true -> poolst_with_origins(St, al_put(poolst_origins(St), Origin, O));
        false ->
            W = al_car(Ws),
            MaxS = httppoolopts_max_concurrent_streams(poolst_opts(St)),
            MaxC = httppoolopts_max_conns_per_origin(poolst_opts(St)),
            LiveCnt = h2_live_slot_count(originst_h2_slots(O), 0),
            Acq = h2_acquire_slot(originst_h2_slots(O), MaxS, Now, nil),
            Slot = al_car(Acq),
            case (not al_truthy(a___acr_rt_pid_alive(al_car(W)))) of
                true -> h2_wake_waiters(St, Origin, originst_with_h2_waiters(O, al_cdr(Ws)), Now);
                false -> case (not (Slot =:= nil orelse Slot =:= [])) of
                    true -> case al_truthy(safe_send(al_car(W), {checkouth2use, al_cdr(W), h2slot_id(Slot), h2slot_client(Slot), true})) of
                        true ->
                            O1 = originst_with_h2_waiters(originst_with_h2_slots(O, al_cdr(Acq)), al_cdr(Ws)),
                            St1 = track_lease(
                                poolst_with_h2_streams_muxed(
                                    poolst_with_reuses(St, al_wrap((poolst_reuses(St) + 1))),
                                    al_wrap((poolst_h2_streams_muxed(St) + 1))
                                ),
                                al_car(W),
                                al_cdr(W),
                                {leaseh2stream, Origin, h2slot_id(Slot)}
                            ),
                            h2_wake_waiters(St1, Origin, O1, Now);
                        false -> h2_wake_waiters(St, Origin, originst_with_h2_waiters(O, al_cdr(Ws)), Now)
                    end;
                    false -> case ((originst_h2_connecting(O) =:= 0) andalso (LiveCnt < MaxC)) of
                        true -> case al_truthy(safe_send(al_car(W), {checkouth2connect, al_cdr(W), originst_ticket(O)})) of
                            true ->
                                O1_1 = originst_with_h2_connecting(originst_with_h2_waiters(O, al_cdr(Ws)), 1),
                                track_lease(
                                    poolst_with_origins(St, al_put(poolst_origins(St), Origin, O1_1)),
                                    al_car(W),
                                    al_cdr(W),
                                    {leaseh2conn, Origin}
                                );
                            false -> h2_wake_waiters(St, Origin, originst_with_h2_waiters(O, al_cdr(Ws)), Now)
                        end;
                        false -> poolst_with_origins(St, al_put(poolst_origins(St), Origin, O))
                    end
                end
            end
    end.

%% Release one H1 slot on origin (handing conn directly to next waiter, pooling, or closing if pool closing).
% local
% !caps: (!io !actors !try)
% -spec release_h1_core(poolst(), string(), idleconn() | nil) -> poolst().
release_h1_core(St, Origin, Conn) ->
    O1 = al_map_get_or(poolst_origins(St), Origin, empty_origin()),
    Ws = originst_waiters(O1),
    case al_truthy(poolst_closing(St)) of
        true -> case (not (Conn =:= nil orelse Conn =:= [])) of
            true -> close_idle_conn(Conn);
            false -> nil
        end,
        Act = case (originst_active(O1) > 0) of
            true -> al_wrap((originst_active(O1) - 1));
            false -> 0
        end,
        O2 = originst_with_active(O1, Act),
        poolst_with_origins(St, al_put(poolst_origins(St), Origin, O2));
        false -> case (not (Ws =:= nil orelse Ws =:= [])) of
            true -> W = al_car(Ws),
            O2_1 = originst_with_waiters(O1, al_cdr(Ws)),
            St1 = poolst_with_origins(St, al_put(poolst_origins(St), Origin, O2_1)),
            St2 = case (Conn =:= nil orelse Conn =:= []) of
                true -> St1;
                false -> poolst_with_reuses(St1, al_wrap((poolst_reuses(St1) + 1)))
            end,
            G = grant_h1(St2, Origin, al_car(W), al_cdr(W), Conn, originst_ticket(O2_1)),
            case al_truthy(al_cdr(G)) of
                true -> al_car(G);
                false ->
                    case (Conn =:= nil orelse Conn =:= []) of
                        true -> nil;
                        false -> acr_net:acr_tcp_close(idle_handle(Conn))
                    end,
                    release_h1_core(al_car(untrack_lease(al_car(G), al_car(W), al_cdr(W))), Origin, nil)
            end;
            false -> Act_1 = case (originst_active(O1) > 0) of
                true -> al_wrap((originst_active(O1) - 1));
                false -> 0
            end,
            Idle1 = case (Conn =:= nil orelse Conn =:= []) of
                true -> originst_idle(O1);
                false -> al_cons(Conn, originst_idle(O1))
            end,
            O2_2 = originst_with_active(originst_with_idle(O1, Idle1), Act_1),
            poolst_with_origins(St, al_put(poolst_origins(St), Origin, O2_2))
        end
    end.

%% Handle PoolReleaseH1: untrack holder lease, update stats/ticket, and return/close conn.
% local
% !caps: (!io !actors !try)
% -spec coord_release_h1(poolst(), string(), idleconn() | nil, boolean(), boolean(), boolean(), string(), pid(), integer()) -> poolst().
coord_release_h1(St, Origin, Conn, Connected, Resumed, StaleRetry, Ticket, Holder, Tok) ->
    Lease = holder_lease(St, Holder, Tok),
    St0 = al_car(untrack_lease(St, Holder, Tok)),
    case (Lease =:= nil orelse Lease =:= []) of
        true ->
            case (not (Conn =:= nil orelse Conn =:= [])) of
                true -> close_idle_conn(Conn);
                false -> nil
            end,
            St0;
        false ->
            O0 = al_map_get_or(poolst_origins(St0), Origin, empty_origin()),
            O1 = case (al_len(Ticket) > 0) of
                true -> originst_with_ticket(O0, Ticket);
                false -> O0
            end,
            St1 = poolst_with_psk_resumptions(
                poolst_with_stale_retries(
                    poolst_with_connects(
                        poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1)),
                        case al_truthy(Connected) of
                            true -> al_wrap((poolst_connects(St0) + 1));
                            false -> poolst_connects(St0)
                        end
                    ),
                    case al_truthy(StaleRetry) of
                        true -> al_wrap((poolst_stale_retries(St0) + 1));
                        false -> poolst_stale_retries(St0)
                    end
                ),
                case al_truthy(Resumed) of
                    true -> al_wrap((poolst_psk_resumptions(St0) + 1));
                    false -> poolst_psk_resumptions(St0)
                end
            ),
            case Lease of
                {leaseh1, _, Fd} -> case ((Conn =:= nil orelse Conn =:= []) andalso (not (Fd =:= nil orelse Fd =:= []))) of
                    true -> acr_net:acr_tcp_close(Fd);
                    false -> nil
                end;
                _ -> nil
            end,
            release_h1_core(St1, Origin, Conn)
    end.

%% Accept a worker's fresh socket only while the borrower still holds its slot. Register before replying.
% local
% !caps: (!io !actors !try)
% -spec coord_h1_opened(poolst(), pid(), integer(), acr_http_parse:dlsrc() | nil) -> poolst().
coord_h1_opened(St, Holder, Tok, Src) ->
    Fd = case (Src =:= nil orelse Src =:= []) of
        true -> nil;
        false -> src_handle(Src)
    end,
    case holder_lease(St, Holder, Tok) of
        {leaseh1, Origin, Prev} -> case (Prev =:= nil orelse Prev =:= []) of
            true -> nil;
            false -> acr_net:acr_tcp_close(Prev)
        end,
        Next = track_lease(St, Holder, Tok, {leaseh1, Origin, Fd}),
        case (al_truthy(a___acr_rt_pid_alive(Holder)) andalso
            al_truthy(safe_send(Holder, {h1opened, Tok, Src}))) of
            true -> Next;
            false -> abandon_h1(Next, Origin, Holder, Tok, Fd)
        end;
        _ -> case (Fd =:= nil orelse Fd =:= []) of
            true -> nil;
            false -> acr_net:acr_tcp_close(Fd)
        end,
        St
    end.

%% Register a newly connected H2Client (or nil on failure) and wake queued H2 waiters.
% local
% !caps: (!io !actors !try)
% -spec coord_h2_register(poolst(), string(), acr_h2:h2client() | nil, boolean(), string(), pid(), integer(), integer(), integer()) -> poolst().
coord_h2_register(St, Origin, Client, Resumed, Ticket, ReplyTo, ConnTok, RegTok, Now) ->
    Ur = untrack_lease(St, ReplyTo, ConnTok),
    St0 = al_car(Ur),
    HadLease = al_cdr(Ur),
    case ((not al_truthy(HadLease)) orelse al_truthy(poolst_closing(St0))) of
        true ->
            O0 = al_map_get_or(poolst_origins(St0), Origin, empty_origin()),
            O1 = case al_truthy(HadLease) of
                true ->
                    originst_with_h2_connecting(
                        O0,
                        case (originst_h2_connecting(O0) > 0) of
                            true -> al_wrap((originst_h2_connecting(O0) - 1));
                            false -> 0
                        end
                    );
                false -> O0
            end,
            case (not (Client =:= nil orelse Client =:= [])) of
                true -> close_h2_async(Client);
                false -> nil
            end,
            safe_send(ReplyTo, {checkoutdenied, RegTok, "pool closed"}),
            case al_truthy(HadLease) of
                true -> poolst_with_origins(St0, al_put(poolst_origins(St0), Origin, O1));
                false -> St0
            end;
        false ->
            O0_1 = al_map_get_or(poolst_origins(St0), Origin, empty_origin()),
            O1_1 = originst_with_h2_connecting(
                case (al_len(Ticket) > 0) of
                    true -> originst_with_ticket(O0_1, Ticket);
                    false -> O0_1
                end,
                case (originst_h2_connecting(O0_1) > 0) of
                    true -> al_wrap((originst_h2_connecting(O0_1) - 1));
                    false -> 0
                end
            ),
            case (Client =:= nil orelse Client =:= []) of
                true ->
                    safe_send(ReplyTo, {checkoutdenied, RegTok, "h2 connect failed"}),
                    h2_wake_waiters(St0, Origin, O1_1, Now);
                false ->
                    Sid = poolst_next_h2_id(St0),
                    Delivered = case al_truthy(a___acr_rt_pid_alive(ReplyTo)) of
                        true ->
                            safe_send(ReplyTo, {checkouth2use, RegTok, Sid, Client, nil});
                        false -> nil
                    end,
                    Slot = make_h2slot(
                        Sid,
                        Client,
                        case al_truthy(Delivered) of
                            true -> 1;
                            false -> 0
                        end,
                        Now,
                        nil
                    ),
                    O2 = originst_with_h2_slots(O1_1, al_cons(Slot, originst_h2_slots(O1_1))),
                    StBase = poolst_with_h2_conns_opened(
                        poolst_with_psk_resumptions(
                            poolst_with_connects(
                                poolst_with_next_h2_id(St0, al_wrap((Sid + 1))),
                                al_wrap((poolst_connects(St0) + 1))
                            ),
                            case al_truthy(Resumed) of
                                true -> al_wrap((poolst_psk_resumptions(St0) + 1));
                                false -> poolst_psk_resumptions(St0)
                            end
                        ),
                        al_wrap((poolst_h2_conns_opened(St0) + 1))
                    ),
                    St1 = case al_truthy(Delivered) of
                        true ->
                            track_lease(
                                poolst_with_h2_streams_muxed(StBase, al_wrap((poolst_h2_streams_muxed(StBase) + 1))),
                                ReplyTo,
                                RegTok,
                                {leaseh2stream, Origin, Sid}
                            );
                        false -> StBase
                    end,
                    h2_wake_waiters(St1, Origin, O2, Now)
            end
    end.

%% Update, drain, or evict an H2Slot when one multiplexed stream finishes.
%% health is 'ok (healthy), 'drain (GOAWAY: no new checkouts, close once in-flight == 0), or 'dead (close now).
% local
% -spec h2_release_slot(list(h2slot()), integer(), atom(), boolean(), integer(), list(h2slot())) -> {acr_h2:h2client() | nil, list(h2slot())}.
h2_release_slot(Slots, SlotId, Health, Closing, Now, Acc) ->
    case (Slots =:= nil orelse Slots =:= []) of
        true -> al_cons(nil, lists:reverse(Acc));
        false ->
            S = al_car(Slots),
            case (not (h2slot_id(S) =:= SlotId)) of
                true -> h2_release_slot(al_cdr(Slots), SlotId, Health, Closing, Now, al_cons(S, Acc));
                false -> case (Health =:= dead) of
                    true -> al_cons(h2slot_client(S), (lists:reverse(Acc) ++ al_cdr(Slots)));
                    false -> Inf = case (h2slot_in_flight(S) > 0) of
                        true -> al_wrap((h2slot_in_flight(S) - 1));
                        false -> 0
                    end,
                    Dr = case Closing of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            case (Health =:= drain) of
                                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                                _ ->
                                    h2slot_draining(S)
                            end
                    end,
                    case (al_truthy(Dr) andalso (Inf =:= 0)) of
                        true -> al_cons(h2slot_client(S), (lists:reverse(Acc) ++ al_cdr(Slots)));
                        false ->
                            S1 = h2slot_with_draining(h2slot_with_last_used_ns(h2slot_with_in_flight(S, Inf), Now), Dr),
                            al_cons(nil, (lists:reverse(Acc) ++ al_cons(S1, al_cdr(Slots))))
                    end
                end
            end
    end.

%% Release one H2 slot stream lease without untrack (shared by PoolH2Done and holder crash reclamation).
% local
% !caps: (!io !actors !try)
% -spec release_h2_core(poolst(), string(), integer(), atom(), integer()) -> poolst().
release_h2_core(St, Origin, SlotId, Health, Now) ->
    O = al_map_get_or(poolst_origins(St), Origin, empty_origin()),
    Res = h2_release_slot(originst_h2_slots(O), SlotId, Health, poolst_closing(St), Now, nil),
    DeadCli = al_car(Res),
    O1 = originst_with_h2_slots(O, al_cdr(Res)),
    case (not (DeadCli =:= nil orelse DeadCli =:= [])) of
        true -> close_h2_async(DeadCli);
        false -> nil
    end,
    h2_wake_waiters(St, Origin, O1, Now).

%% Handle completion of one H2 multiplexed stream, supporting graceful GOAWAY drain and fatal eviction.
% local
% !caps: (!io !actors !try)
% -spec coord_h2_done(poolst(), string(), integer(), atom(), boolean(), pid(), integer(), integer()) -> poolst().
coord_h2_done(St, Origin, SlotId, Health, StaleRetry, Holder, Tok, Now) ->
    Ur = untrack_lease(St, Holder, Tok),
    St0 = al_car(Ur),
    case (not al_truthy(al_cdr(Ur))) of
        true -> St0;
        false ->
            St1 = case al_truthy(StaleRetry) of
                true -> poolst_with_stale_retries(St0, al_wrap((poolst_stale_retries(St0) + 1)));
                false -> St0
            end,
            release_h2_core(St1, Origin, SlotId, Health, Now)
    end.

%% Cancel a timed-out checkout waiter from origin's queue and send PoolCancelAck so the caller can drain races.
% local
% !caps: (!actors !try)
% -spec coord_cancel_wait(poolst(), string(), boolean(), pid(), integer()) -> poolst().
coord_cancel_wait(St, Origin, H2P, Who, Tok) ->
    St1 = case (not maps:is_key(Origin, poolst_origins(St))) of
        true -> St;
        false ->
            O = maps:get(Origin, poolst_origins(St), nil),
            O1 = case al_truthy(H2P) of
                true -> originst_with_h2_waiters(O, drop_waiter(originst_h2_waiters(O), Who, Tok, nil));
                false -> originst_with_waiters(O, drop_waiter(originst_waiters(O), Who, Tok, nil))
            end,
            poolst_with_origins(St, al_put(poolst_origins(St), Origin, O1))
    end,
    safe_send(Who, {poolcancelack, Tok}),
    St1.

%% Remove exited actor who from all origin waiter queues.
% local
% -spec purge_waiters_all(#{string() => originst()}, list(string()), pid()) -> #{string() => originst()}.
purge_waiters_all(Origins, Ks, Who) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Origins;
        false ->
            K = al_car(Ks),
            O = maps:get(K, Origins, nil),
            O1 = originst_with_h2_waiters(
                originst_with_waiters(O, drop_waiters_of(originst_waiters(O), Who, nil)),
                drop_waiters_of(originst_h2_waiters(O), Who, nil)
            ),
            purge_waiters_all(al_put(Origins, K, O1), al_cdr(Ks), Who)
    end.

%% Reclaim every active lease held by a crashed/killed caller actor.
% local
% !caps: (!io !actors !try)
% -spec reclaim_leases_loop(poolst(), #{integer() => poollease()}, list(integer()), integer()) -> poolst().
reclaim_leases_loop(St, Hm, Ks, Now) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            St1 = case maps:get(al_car(Ks), Hm, nil) of
                {leaseh1, Origin, Fd} -> case (Fd =:= nil orelse Fd =:= []) of
                    true -> nil;
                    false -> acr_net:acr_tcp_close(Fd)
                end,
                release_h1_core(St, Origin, nil);
                {leaseh2conn, Origin_1} -> O0 = al_map_get_or(poolst_origins(St), Origin_1, empty_origin()),
                O1 = originst_with_h2_connecting(
                    O0,
                    case (originst_h2_connecting(O0) > 0) of
                        true -> al_wrap((originst_h2_connecting(O0) - 1));
                        false -> 0
                    end
                ),
                h2_wake_waiters(St, Origin_1, O1, Now);
                {leaseh2stream, Origin_2, Sid} -> release_h2_core(St, Origin_2, Sid, ok, Now);
                _ -> nil
            end,
            reclaim_leases_loop(St1, Hm, al_cdr(Ks), Now)
    end.

%% Handle 'down for a monitored checkout holder, clearing its monitor entry, reclaiming slots, and purging waiters.
% local
% !caps: (!io !actors !try)
% -spec coord_holder_down(poolst(), pid(), integer()) -> poolst().
coord_holder_down(St, Who, Now) ->
    Ls = poolst_leases(St),
    Hm = al_map_get_or(Ls, Who, nil),
    Mon = poolst_monitored(St),
    Mon1 = case maps:is_key(Who, Mon) of
        true -> maps:remove(Who, Mon);
        false -> Mon
    end,
    Origins1 = purge_waiters_all(poolst_origins(St), maps:keys(poolst_origins(St)), Who),
    St0 = poolst_with_monitored(
        poolst_with_origins(
            poolst_with_leases(
                St,
                case (Hm =:= nil orelse Hm =:= []) of
                    true -> Ls;
                    false -> maps:remove(Who, Ls)
                end
            ),
            Origins1
        ),
        Mon1
    ),
    case (Hm =:= nil orelse Hm =:= []) of
        true -> St0;
        false -> reclaim_leases_loop(St0, Hm, maps:keys(Hm), Now)
    end.

%% Handle PoolClose: close idle connections immediately, drain in-flight requests, and record close waiter.
% local
% !caps: (!io !actors !try)
% -spec coord_begin_close(poolst(), pid(), integer()) -> poolst().
coord_begin_close(St, ReplyTo, Tok) ->
    Origins1 = begin_close_origins(poolst_origins(St), maps:keys(poolst_origins(St))),
    St1 = poolst_with_close_waiters(
        poolst_with_closing(poolst_with_origins(St, Origins1), true),
        al_cons(al_cons(ReplyTo, Tok), poolst_close_waiters(St))
    ),
    St1.

%% Admit existing keys, or make room for a new key within the global cap without disturbing in-flight work.
% local
% !caps: (!io !actors !try)
% -spec coord_checkout(poolst(), string(), boolean(), pid(), integer()) -> poolst().
coord_checkout(St, Origin, H2P, Holder, Tok) ->
    Os = poolst_origins(St),
    Full = ((not maps:is_key(Origin, Os)) andalso (al_len(Os) >= max_origins())),
    S = case (al_truthy(Full) andalso (not al_truthy(poolst_closing(St)))) of
        true -> evict_origin(St, maps:keys(Os));
        false -> St
    end,
    case al_truthy(poolst_closing(S)) of
        true -> safe_send(Holder, {checkoutdenied, Tok, "pool closed"}),
        S;
        false -> case (al_truthy(Full) andalso (al_len(poolst_origins(S)) >= max_origins())) of
            true -> safe_send(Holder, {checkoutdenied, Tok, "origin capacity"}),
            S;
            false -> case al_truthy(H2P) of
                true -> coord_checkout_h2(S, Origin, Holder, Tok, acr_net:acr_monotonic_ns());
                false -> coord_checkout_h1(S, Origin, Holder, Tok, acr_net:acr_monotonic_ns())
            end
        end
    end.

%% Pool coordinator actor loop with automatic idle TTL eviction, holder crash reclamation, and drain-on-close.
% local
% !caps: (!io !actors !try)
% -spec pool_coord_loop(poolst()) -> atom().
pool_coord_loop(St) ->
    case (al_truthy(poolst_closing(St)) andalso
        al_truthy(origins_drained_p(poolst_origins(St), maps:keys(poolst_origins(St))))) of
        true ->
            ack_close_waiters(poolst_close_waiters(St), true),
            closed;
        false ->
            Now = acr_net:acr_monotonic_ns(),
            IdleNs = al_wrap((httppoolopts_max_idle_ms(poolst_opts(St)) * 1000000)),
            St0 = case al_truthy(poolst_closing(St)) of
                true -> St;
                false -> prune_all_origins(St, maps:keys(poolst_origins(St)), Now)
            end,
            Nxt = case al_truthy(poolst_closing(St0)) of
                true -> 0;
                false -> next_evict_ns(poolst_origins(St0), maps:keys(poolst_origins(St0)), IdleNs, 0)
            end,
            WaitMs = case (Nxt =:= 0) of
                true -> 60000;
                false ->
                    Diff = al_wrap((Nxt - Now)),
                    clamp_pos(al_wrap((al_wrap(al_div(Diff, 1000000)) + 1)), 1, 1, 60000)
            end,
            receive
                {poolcheckout, Origin, H2P, ReplyTo, Tok} -> pool_coord_loop(coord_checkout(St0, Origin, H2P, ReplyTo, Tok));
                {poolh1opened, Holder, Tok_1, Src} -> pool_coord_loop(coord_h1_opened(St0, Holder, Tok_1, Src));
                {poolwaitcancel, Origin_1, H2P_1, Who, Tok_2} -> pool_coord_loop(coord_cancel_wait(St0, Origin_1, H2P_1, Who, Tok_2));
                {poolreleaseh1, Origin_2, Conn, Connected, Resumed, StaleRetry, Ticket, Holder_1, Tok_3} -> pool_coord_loop(coord_release_h1(St0, Origin_2, Conn, Connected, Resumed, StaleRetry, Ticket, Holder_1, Tok_3));
                {poolh2register, Origin_3, Client, Resumed_1, Ticket_1, ReplyTo_1, ConnTok, RegTok} -> pool_coord_loop(
                    coord_h2_register(
                        St0,
                        Origin_3,
                        Client,
                        Resumed_1,
                        Ticket_1,
                        ReplyTo_1,
                        ConnTok,
                        RegTok,
                        acr_net:acr_monotonic_ns()
                    )
                );
                {poolh2done, Origin_4, SlotId, Health, StaleRetry_1, Holder_2, Tok_4} -> pool_coord_loop(
                    coord_h2_done(
                        St0,
                        Origin_4,
                        SlotId,
                        Health,
                        StaleRetry_1,
                        Holder_2,
                        Tok_4,
                        acr_net:acr_monotonic_ns()
                    )
                );
                {poolstatsreq, ReplyTo_2, Tok_5} -> St1 = case al_truthy(poolst_closing(St0)) of
                    true -> St0;
                    false -> prune_all_origins(St0, maps:keys(poolst_origins(St0)), acr_net:acr_monotonic_ns())
                end,
                safe_send(ReplyTo_2, {poolstatsres, Tok_5, build_stats(St1)}),
                pool_coord_loop(St1);
                {poolclose, ReplyTo_3, Tok_6} -> pool_coord_loop(coord_begin_close(St0, ReplyTo_3, Tok_6));
                [down, P, _] -> pool_coord_loop(coord_holder_down(St0, P, acr_net:acr_monotonic_ns()))
            after WaitMs ->
                pool_coord_loop(St0)
            end
    end.

%% Fold raw (name . value) response headers into a lowercase map, joining duplicates with ", ".
% local
% -spec ex_headers_to_map(list({string(), string()}), #{string() => string()}) -> #{string() => string()}.
ex_headers_to_map(Hl, Acc) ->
    case (Hl =:= nil orelse Hl =:= []) of
        true -> Acc;
        false ->
            K = acr_http_parse:http_ascii_lower(al_car(al_car(Hl))),
            V = al_cdr(al_car(Hl)),
            ex_headers_to_map(
                al_cdr(Hl),
                al_put(Acc, K, case maps:is_key(K, Acc) of
                    true -> (maps:get(K, Acc, nil) ++ ", " ++ V);
                    false -> V
                end)
            )
    end.

%% Extract strongly-typed HttpPoolResp fields from a deadline-bounded HttpRespEx record.
% local
% -spec resp_ex_to_struct(acr_http_client:httprespex(), boolean(), boolean()) -> httppoolresp().
resp_ex_to_struct(Rp, Reused, Resumed) ->
    make_httppoolresp(
        acr_http_client:httprespex_status(Rp),
        ex_headers_to_map(acr_http_client:httprespex_header_list(Rp), #{}),
        acr_http_client:httprespex_body(Rp),
        Reused,
        Resumed,
        "http/1.1"
    ).

%% Return ticket when it holds a valid unexpired ACT1 client ticket (after its 32-byte scope prefix), else "".
% local
% !caps: !io
% -spec fresh_ticket_or_empty(string()) -> string().
fresh_ticket_or_empty(Ticket) ->
    case (al_len(Ticket) =< 36) of
        true -> "";
        false ->
            Now0 = acr_tls_asn1:x509_now_seconds(),
            Body = al_sub(Ticket, 32, al_len(Ticket)),
            D0 = case (Now0 < 0) of
                true -> nil;
                false -> acr_tls_psk:tls_psk_decode_client_ticket(Body, Now0)
            end,
            D1 = case ((D0 =:= nil orelse D0 =:= []) andalso (Now0 >= 0)) of
                true -> acr_tls_psk:tls_psk_decode_client_ticket(Body, al_wrap((Now0 + 1)));
                false -> D0
            end,
            case ((not (D1 =:= nil orelse D1 =:= [])) andalso
                al_truthy(acr_tls_psk:tls_psk_client_fresh_p(
                    D1,
                    case (D0 =:= nil orelse D0 =:= []) of
                        true -> al_wrap((Now0 + 1));
                        false -> Now0
                    end
                ))) of
                true -> Ticket;
                false -> ""
            end
    end.

%% Overlay keys from src onto dst.
% local
% -spec merge_sym_map(#{atom() => string()}, #{atom() => string()}, list(atom())) -> #{atom() => string()}.
merge_sym_map(Dst, Src, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Dst;
        false -> merge_sym_map(al_put(Dst, al_car(Ks), maps:get(al_car(Ks), Src, nil)), Src, al_cdr(Ks))
    end.

%% Merge caller TLS options with optional validated PSK ticket and ALPN override.
%% Single-use 'ephemeral-seed is stripped so pooled connections and retries always use fresh OS CSPRNG entropy.
% local
% !caps: !io
% -spec build_tls_opts(#{atom() => string()}, #{atom() => string()} | nil, string(), string()) -> #{atom() => string()}.
build_tls_opts(Base, Override, Ticket, Alpn) ->
    M0 = maps:remove('ephemeral-seed', case (Override =:= nil orelse Override =:= []) of
    true -> Base;
    false -> merge_sym_map(Base, Override, maps:keys(Override))
end),
    M1 = case (al_len(Alpn) > 0) of
        true -> al_put(M0, alpn, Alpn);
        false -> M0
    end,
    Tkt = fresh_ticket_or_empty(Ticket),
    case (al_len(Tkt) > 0) of
        true -> al_put(M1, 'session-ticket', Tkt);
        false -> M1
    end.

%% Release an H1 connection back to coord, closing it locally if coord is unreachable.
% local
% !caps: (!io !actors !try)
% -spec send_release_h1(pid(), string(), idleconn() | nil, boolean(), boolean(), boolean(), string(), pid(), integer()) -> boolean().
send_release_h1(Coord, Origin, Conn, Connected, Resumed, StaleRetry, Ticket, Me, Tok) ->
    case al_truthy(safe_send(Coord, {poolreleaseh1, Origin, Conn, Connected, Resumed, StaleRetry, Ticket, Me, Tok})) of
        true -> true;
        false ->
            case (not (Conn =:= nil orelse Conn =:= [])) of
                true -> close_idle_conn(Conn);
                false -> nil
            end,
            nil
    end.

%% Connect in an independent worker so borrower exit during a dial or TLS handshake cannot orphan the socket.
%% Delivery to the coordinator transfers ownership, not to the borrower until its lease has the handle.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec open_h1_worker(pid(), pid(), integer(), string(), integer(), #{atom() => string()} | nil, integer()) -> boolean().
open_h1_worker(Coord, Holder, Tok, Host, Port, Topts, Dl) ->
    Ms = ms_left(Dl),
    Src = case (Ms =< 0) of
        true -> nil;
        false -> case (Topts =:= nil orelse Topts =:= []) of
            true -> Fd = acr_net:acr_tcp_connect_opt(Host, Port, Ms),
            case (Fd =:= nil orelse Fd =:= []) of
                true -> nil;
                false -> acr_http_parse:dlfd(Fd)
            end;
            false -> C = acr_http_client:tls_connect_safe(
                Host,
                Port,
                al_map_get_or(Topts, sni, Host),
                al_put(Topts, 'timeout-ms', al_str(Ms))
            ),
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> acr_http_parse:dltls(C)
            end
        end
    end,
    case (al_truthy(safe_send(Coord, {poolh1opened, Holder, Tok, Src})) andalso
        al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> true;
        false -> case (Src =:= nil orelse Src =:= []) of
            true -> nil;
            false -> acr_net:acr_tcp_close(src_handle(Src))
        end
    end.

%% Fence a raced fresh grant after giving up its lease, so its reply cannot accumulate in the mailbox.
% local
% !caps: !actors
% -spec drain_h1_open(integer()) -> boolean().
drain_h1_open(Tok) ->
    receive
        {h1opened, T0, _} when (T0 =:= Tok) -> drain_h1_open(Tok);
        {poolcancelack, T0_1} when (T0_1 =:= Tok) -> true
    after 2000 ->
        nil
    end.

%% Wait for a registered fresh connection within the exchange deadline.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec open_h1(pid(), string(), pid(), integer(), string(), integer(), #{atom() => string()} | nil, integer()) -> acr_http_parse:dlsrc() | nil.
open_h1(Coord, Origin, Holder, Tok, Host, Port, Topts, Dl) ->
    case (ms_left(Dl) =< 0) of
        true -> nil;
        false ->
            spawn(fun() -> open_h1_worker(Coord, Holder, Tok, Host, Port, Topts, Dl) end),
            Left = ms_left(Dl),
            receive
                {h1opened, T0, Src} when (T0 =:= Tok) -> Src
            after Left ->
                send_release_h1(Coord, Origin, nil, nil, nil, nil, "", Holder, Tok),
                case (al_truthy(safe_send(Coord, {poolwaitcancel, Origin, nil, Holder, Tok})) andalso
                    al_truthy(a___acr_rt_pid_alive(Coord))) of
                    true -> drain_h1_open(Tok);
                    false -> nil
                end,
                nil
            end
    end.

%% Execute one HTTP/1.1 exchange under deadline-ns; returns #(resp keep-alive stale-0byte-eof).
%% Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
% local
% !caps: !io
% -spec exchange_http(integer(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), boolean()) -> {httppoolresp() | nil, boolean(), boolean()}.
exchange_http(Fd, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, Reused) ->
    case (ms_left(DeadlineNs) =< 0) of
        true -> al_vec([nil, nil, nil]);
        false ->
            Wire = acr_http_client:format_http_request_wire(Host, Port, Method, Path, Headers, Body, true),
            R = exchange_ex(acr_http_parse:dlfd(Fd), Wire, Method, DeadlineNs, 65536, Cap),
            Rp = acr_http_client:httpreadex_resp(R),
            Tg = acr_http_client:httpreadex_tag(R),
            case (not (Rp =:= nil orelse Rp =:= [])) of
                true -> al_vec([resp_ex_to_struct(Rp, Reused, nil), acr_http_client:httprespex_keep_alive(Rp), nil]);
                false ->
                    al_vec([
                        nil,
                        nil,
                        case al_truthy(Reused) of
                            true ->
                                ((Tg =:= closed) orelse ((Tg =:= reset0) andalso (ms_left(DeadlineNs) > 5)));
                            false -> nil
                        end
                    ])
            end
    end.

%% Execute one HTTPS exchange under deadline-ns; returns #(resp keep-alive next-conn ticket stale-0byte-eof).
%% Enforces absolute deadline-ns across write and every read; marks stale only on 0-byte EOF/reset before deadline.
% local
% !caps: !io
% -spec exchange_https(acr_tls:tlsconnection(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), boolean(), boolean()) -> {httppoolresp() | nil, boolean(), acr_tls:tlsconnection(), string(), boolean()}.
exchange_https(Conn, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, Reused, Resumed) ->
    case (ms_left(DeadlineNs) =< 0) of
        true -> al_vec([nil, nil, Conn, "", nil]);
        false ->
            Wire = acr_http_client:format_http_request_wire(Host, Port, Method, Path, Headers, Body, true),
            R = exchange_ex(acr_http_parse:dltls(Conn), Wire, Method, DeadlineNs, 65536, Cap),
            Rp = acr_http_client:httpreadex_resp(R),
            Tg = acr_http_client:httpreadex_tag(R),
            C3 = case acr_http_client:httpreadex_src(R) of
                _ -> c;
                _ -> Conn
            end,
            Tkt = acr_tls:acr_tls_take_ticket(C3),
            case (not (Rp =:= nil orelse Rp =:= [])) of
                true ->
                    al_vec([
                        resp_ex_to_struct(Rp, Reused, Resumed),
                        acr_http_client:httprespex_keep_alive(Rp),
                        C3,
                        Tkt,
                        nil
                    ]);
                false ->
                    al_vec([
                        nil,
                        nil,
                        C3,
                        Tkt,
                        case al_truthy(Reused) of
                            true ->
                                ((Tg =:= closed) orelse ((Tg =:= reset0) andalso (ms_left(DeadlineNs) > 5)));
                            false -> nil
                        end
                    ])
            end
    end.

%% Perform one fresh HTTP/1.1 connect + exchange under deadline-ns and release back to pool.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec run_fresh_http(pid(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), integer(), boolean(), pid(), integer()) -> httppoolresp() | nil.
run_fresh_http(Coord, Origin, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, IdleNs, StaleRetry, Me, Tok) ->
    case open_h1(Coord, Origin, Me, Tok, Host, Port, nil, DeadlineNs) of
        _ -> Ex = exchange_http(fd, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, nil),
        Resp = al_at(Ex, 0),
        Ka = al_at(Ex, 1),
        Ret = case ((not (Resp =:= nil orelse Resp =:= [])) andalso al_truthy(Ka)) of
            true -> {idletcp, fd, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))};
            false -> nil
        end,
        case (Ret =:= nil orelse Ret =:= []) of
            true -> acr_net:acr_tcp_close(fd);
            false -> nil
        end,
        send_release_h1(Coord, Origin, Ret, true, nil, StaleRetry, "", Me, Tok),
        Resp;
        _ -> send_release_h1(Coord, Origin, nil, nil, nil, StaleRetry, "", Me, Tok),
        nil
    end.

%% Perform one fresh HTTPS (TLS 1.3 + optional PSK ticket) connect + exchange under deadline-ns and release.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec run_fresh_https(pid(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), integer(), #{atom() => string()}, string(), boolean(), pid(), integer()) -> httppoolresp() | nil.
run_fresh_https(Coord, Origin, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, IdleNs, Topts, Ticket, StaleRetry, Me, Tok) ->
    case open_h1(
    Coord,
    Origin,
    Me,
    Tok,
    Host,
    Port,
    build_tls_opts(Topts, nil, Ticket, "http/1.1"),
    DeadlineNs
) of
        _ -> Resumed = acr_tls:acr_tls_resumed(conn),
        Ex = exchange_https(conn, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, nil, Resumed),
        Resp = al_at(Ex, 0),
        Ka = al_at(Ex, 1),
        C3 = al_at(Ex, 2),
        Tkt = al_at(Ex, 3),
        Ret = case ((not (Resp =:= nil orelse Resp =:= [])) andalso al_truthy(Ka)) of
            true -> {idletls, C3, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))};
            false -> nil
        end,
        case (Ret =:= nil orelse Ret =:= []) of
            true -> al_try(fun() -> acr_tls:acr_tls_close(C3) end);
            false -> nil
        end,
        send_release_h1(Coord, Origin, Ret, true, Resumed, StaleRetry, Tkt, Me, Tok),
        Resp;
        _ -> send_release_h1(Coord, Origin, nil, nil, nil, StaleRetry, "", Me, Tok),
        nil
    end.

%% Drain any racing H1 checkout reply delivered before PoolCancelAck, returning resources cleanly.
% local
% !caps: (!io !actors !try)
% -spec drain_cancel_h1(pid(), string(), integer(), pid(), integer()) -> boolean().
drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok) ->
    receive
        {poolcancelack, T0} when (T0 =:= Tok) -> true;
        {checkouttcp, T0_1, Fd} when (T0_1 =:= Tok) -> send_release_h1(
            Coord,
            Origin,
            {idletcp, Fd, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))},
            nil,
            nil,
            nil,
            "",
            Me,
            Tok
        ),
        drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok);
        {checkouttls, T0_2, C, Tkt} when (T0_2 =:= Tok) -> send_release_h1(
            Coord,
            Origin,
            {idletls, C, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))},
            nil,
            nil,
            nil,
            Tkt,
            Me,
            Tok
        ),
        drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok);
        {checkoutfresh, T0_3, _} when (T0_3 =:= Tok) -> send_release_h1(Coord, Origin, nil, nil, nil, nil, "", Me, Tok),
        drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok);
        {checkoutdenied, T0_4, _} when (T0_4 =:= Tok) -> drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok)
    after 2000 ->
        nil
    end.

%% Execute an HTTP/1.1 or HTTPS request under deadline-ns, retrying strictly on 0-byte stale keep-alive EOF/reset.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec exec_h1(httppool(), string(), boolean(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), #{atom() => string()}) -> httppoolresp() | nil.
exec_h1(Pool, Origin, HttpsP, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, Topts) ->
    Coord = httppool_coord(Pool),
    IdleNs = al_wrap((httppoolopts_max_idle_ms(httppool_opts(Pool)) * 1000000)),
    Tok = next_tok(Pool),
    WMs = ms_left(DeadlineNs),
    Me = self(),
    case ((Tok < 0) orelse
        (WMs =< 0) orelse
        (not al_truthy(safe_send(Coord, {poolcheckout, Origin, nil, Me, Tok})))) of
        true -> nil;
        false ->
            Co = receive
                {checkouttcp, T0, Fd} when (T0 =:= Tok) -> {checkouttcp, T0, Fd};
                {checkouttls, T0_1, C, Tkt} when (T0_1 =:= Tok) -> {checkouttls, T0_1, C, Tkt};
                {checkoutfresh, T0_2, Tkt_1} when (T0_2 =:= Tok) -> {checkoutfresh, T0_2, Tkt_1};
                {checkoutdenied, T0_3, R} when (T0_3 =:= Tok) -> {checkoutdenied, T0_3, R}
            after WMs ->
                safe_send(Coord, {poolwaitcancel, Origin, nil, Me, Tok}),
                drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok),
                {checkoutdenied, Tok, "checkout timeout"}
            end,
            case Co of
                {checkoutfresh, _, Tkt_2} -> case al_truthy(HttpsP) of
                    true ->
                        run_fresh_https(
                            Coord,
                            Origin,
                            Host,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            IdleNs,
                            Topts,
                            Tkt_2,
                            nil,
                            Me,
                            Tok
                        );
                    false ->
                        run_fresh_http(
                            Coord,
                            Origin,
                            Host,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            IdleNs,
                            nil,
                            Me,
                            Tok
                        )
                end;
                {checkouttcp, _, Fd_1} -> Ex = exchange_http(Fd_1, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, true),
                Resp = al_at(Ex, 0),
                Ka = al_at(Ex, 1),
                Stale = al_at(Ex, 2),
                case (not (Resp =:= nil orelse Resp =:= [])) of
                    true -> Ret = case al_truthy(Ka) of
                        true -> {idletcp, Fd_1, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))};
                        false -> nil
                    end,
                    case (Ret =:= nil orelse Ret =:= []) of
                        true -> acr_net:acr_tcp_close(Fd_1);
                        false -> nil
                    end,
                    send_release_h1(Coord, Origin, Ret, nil, nil, nil, "", Me, Tok),
                    Resp;
                    false -> case (al_truthy(Stale) andalso
                        al_truthy(idempotent_method_p(Method)) andalso
                        (ms_left(DeadlineNs) > 0)) of
                        true -> acr_net:acr_tcp_close(Fd_1),
                        run_fresh_http(
                            Coord,
                            Origin,
                            Host,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            IdleNs,
                            true,
                            Me,
                            Tok
                        );
                        false -> acr_net:acr_tcp_close(Fd_1),
                        send_release_h1(Coord, Origin, nil, nil, nil, nil, "", Me, Tok),
                        nil
                    end
                end;
                {checkouttls, _, Conn, CachedTkt} -> Ex_1 = exchange_https(Conn, Host, Port, Method, Path, Headers, Body, DeadlineNs, Cap, true, nil),
                Resp_1 = al_at(Ex_1, 0),
                Ka_1 = al_at(Ex_1, 1),
                C3 = al_at(Ex_1, 2),
                Tkt_3 = al_at(Ex_1, 3),
                Stale_1 = al_at(Ex_1, 4),
                BestTkt = case (al_len(Tkt_3) > 0) of
                    true -> Tkt_3;
                    false -> CachedTkt
                end,
                case (not (Resp_1 =:= nil orelse Resp_1 =:= [])) of
                    true -> Ret_1 = case al_truthy(Ka_1) of
                        true -> {idletls, C3, al_wrap((acr_net:acr_monotonic_ns() + IdleNs))};
                        false -> nil
                    end,
                    case (Ret_1 =:= nil orelse Ret_1 =:= []) of
                        true -> al_try(fun() -> acr_tls:acr_tls_close(C3) end);
                        false -> nil
                    end,
                    send_release_h1(Coord, Origin, Ret_1, nil, nil, nil, BestTkt, Me, Tok),
                    Resp_1;
                    false -> case (al_truthy(Stale_1) andalso
                        al_truthy(idempotent_method_p(Method)) andalso
                        (ms_left(DeadlineNs) > 0)) of
                        true -> al_try(fun() -> acr_tls:acr_tls_close(C3) end),
                        run_fresh_https(
                            Coord,
                            Origin,
                            Host,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            IdleNs,
                            Topts,
                            BestTkt,
                            true,
                            Me,
                            Tok
                        );
                        false -> al_try(fun() -> acr_tls:acr_tls_close(C3) end),
                        send_release_h1(Coord, Origin, nil, nil, nil, nil, BestTkt, Me, Tok),
                        nil
                    end
                end;
                _ -> nil
            end
    end.

%% Open one fresh HTTP/2 client connection (h2c or TLS 1.3 ALPN h2) under deadline-ns; a non-empty auth is the
%% RFC 9113 :authority (else host:port for h2c, sni:port for h2).
% local
% !caps: (!io !fs-ro !actors !try)
% -spec connect_h2_one(boolean(), string(), string(), integer(), #{atom() => string()}, string(), integer(), integer()) -> {acr_h2:h2client() | nil, boolean(), string()}.
connect_h2_one(TlsP, Host, Auth, Port, Topts, Ticket, DeadlineNs, Cap) ->
    CMs = ms_left(DeadlineNs),
    case (CMs =< 0) of
        true -> al_vec([nil, nil, ""]);
        false -> case (not al_truthy(TlsP)) of
            true -> Fd = acr_net:acr_tcp_connect_opt(Host, Port, CMs),
            case (Fd =:= nil orelse Fd =:= []) of
                true -> al_vec([nil, nil, ""]);
                false ->
                    al_vec([
                        acr_h2:acr_h2_connect_transport_opts(
                            acr_h2:acr_h2_tcp_transport(Fd),
                            case (al_len(Auth) > 0) of
                                true -> Auth;
                                false -> (Host ++ ":" ++ al_str(Port))
                            end,
                            "http",
                            Cap
                        ),
                        nil,
                        ""
                    ])
            end;
            false -> Sni = al_map_get_or(Topts, sni, Host),
            Copts0 = build_tls_opts(Topts, nil, Ticket, "h2"),
            Copts = al_put(Copts0, 'timeout-ms', al_str(CMs)),
            Conn = acr_http_client:tls_connect_safe(Host, Port, Sni, Copts),
            case (Conn =:= nil orelse Conn =:= []) of
                true -> al_vec([nil, nil, ""]);
                false -> case (not (acr_tls:acr_tls_alpn(Conn) =:= "h2")) of
                    true -> al_try(fun() -> acr_tls:acr_tls_close(Conn) end),
                    al_vec([nil, nil, ""]);
                    false -> Resumed = acr_tls:acr_tls_resumed(Conn),
                    Tkt = acr_tls:acr_tls_take_ticket(Conn),
                    Sp = acr_grpc_tls:tls_split(Conn),
                    case (Sp =:= nil orelse Sp =:= []) of
                        true ->
                            al_try(fun() -> acr_tls:acr_tls_close(Conn) end),
                            al_vec([nil, Resumed, Tkt]);
                        false ->
                            A1 = case (al_len(Auth) > 0) of
                                true -> Auth;
                                false ->
                                    (case (al_len(Sni) > 0) of
    true -> Sni;
    false -> Host
end ++ ":" ++ al_str(Port))
                            end,
                            Cli = acr_h2:acr_h2_connect_transport_opts(al_car(Sp), A1, "https", Cap),
                            al_vec([Cli, Resumed, Tkt])
                    end
                end
            end
        end
    end.

%% Drain any racing H2 checkout reply delivered before PoolCancelAck, returning slots cleanly.
% local
% !caps: (!io !actors !try)
% -spec drain_cancel_h2(pid(), string(), pid(), integer()) -> boolean().
drain_cancel_h2(Coord, Origin, Me, Tok) ->
    receive
        {poolcancelack, T0} when (T0 =:= Tok) -> true;
        {checkouth2use, T0_1, Sid, _, _} when (T0_1 =:= Tok) -> safe_send(Coord, {poolh2done, Origin, Sid, ok, nil, Me, Tok}),
        drain_cancel_h2(Coord, Origin, Me, Tok);
        {checkouth2connect, T0_2, _} when (T0_2 =:= Tok) -> safe_send(Coord, {poolh2register, Origin, nil, nil, "", Me, Tok, Tok}),
        drain_cancel_h2(Coord, Origin, Me, Tok);
        {checkoutdenied, T0_3, _} when (T0_3 =:= Tok) -> drain_cancel_h2(Coord, Origin, Me, Tok)
    after 2000 ->
        nil
    end.

%% Execute an HTTP/2 request under one overall deadline-ns, with stream-isolated timeouts and GOAWAY drain.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec exec_h2(httppool(), string(), boolean(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), #{atom() => string()}, boolean()) -> httppoolresp() | nil.
exec_h2(Pool, Origin, TlsP, Host, Auth, Port, Method, Path, Headers, Body, DeadlineNs, Cap, Topts, CanRetry) ->
    Coord = httppool_coord(Pool),
    Tok = next_tok(Pool),
    WMs = ms_left(DeadlineNs),
    Me = self(),
    case ((Tok < 0) orelse
        (WMs =< 0) orelse
        (not al_truthy(safe_send(Coord, {poolcheckout, Origin, true, Me, Tok})))) of
        true -> nil;
        false ->
            Co = receive
                {checkouth2use, T0, Sid, Cli, Reused} when (T0 =:= Tok) -> {checkouth2use, T0, Sid, Cli, Reused};
                {checkouth2connect, T0_1, Tkt} when (T0_1 =:= Tok) -> {checkouth2connect, T0_1, Tkt};
                {checkoutdenied, T0_2, R} when (T0_2 =:= Tok) -> {checkoutdenied, T0_2, R}
            after WMs ->
                safe_send(Coord, {poolwaitcancel, Origin, true, Me, Tok}),
                drain_cancel_h2(Coord, Origin, Me, Tok),
                {checkoutdenied, Tok, "checkout timeout"}
            end,
            case Co of
                {checkouth2connect, _, Tkt_1} -> Cr = connect_h2_one(TlsP, Host, Auth, Port, Topts, Tkt_1, DeadlineNs, Cap),
                Cli_1 = al_at(Cr, 0),
                Resumed = al_at(Cr, 1),
                Tkt1 = al_at(Cr, 2),
                Tok2 = next_tok(Pool),
                RMs = ms_left(DeadlineNs),
                case (Tok2 < 0) of
                    true -> case (not (Cli_1 =:= nil orelse Cli_1 =:= [])) of
                        true -> close_h2_async(Cli_1);
                        false -> nil
                    end,
                    safe_send(Coord, {poolh2register, Origin, nil, nil, "", Me, Tok, 0}),
                    nil;
                    false -> case (not al_truthy(safe_send(Coord, {poolh2register, Origin, Cli_1, Resumed, Tkt1, Me, Tok, Tok2}))) of
                        true -> case (not (Cli_1 =:= nil orelse Cli_1 =:= [])) of
                            true -> close_h2_async(Cli_1);
                            false -> nil
                        end,
                        nil;
                        false -> Reg = receive
                            {checkouth2use, T0_3, Sid_1, C0, Reused_1} when (T0_3 =:= Tok2) -> {checkouth2use, T0_3, Sid_1, C0, Reused_1};
                            {checkoutdenied, T0_4, R_1} when (T0_4 =:= Tok2) -> {checkoutdenied, T0_4, R_1}
                        after case (RMs > 0) of
    true -> RMs;
    false -> 500
end ->
                            safe_send(Coord, {poolwaitcancel, Origin, true, Me, Tok2}),
                            drain_cancel_h2(Coord, Origin, Me, Tok2),
                            {checkoutdenied, Tok2, "register timeout"}
                        end,
                        case Reg of
                            {checkouth2use, _, Sid_2, C0_1, Reused_2} -> run_h2_on_slot(
                                Pool,
                                Origin,
                                TlsP,
                                Host,
                                Auth,
                                Port,
                                Method,
                                Path,
                                Headers,
                                Body,
                                DeadlineNs,
                                Cap,
                                Topts,
                                Sid_2,
                                C0_1,
                                Reused_2,
                                Resumed,
                                CanRetry,
                                Me,
                                Tok2
                            );
                            _ -> nil
                        end
                    end
                end;
                {checkouth2use, _, Sid_3, Cli_2, Reused_3} -> run_h2_on_slot(
                    Pool,
                    Origin,
                    TlsP,
                    Host,
                    Auth,
                    Port,
                    Method,
                    Path,
                    Headers,
                    Body,
                    DeadlineNs,
                    Cap,
                    Topts,
                    Sid_3,
                    Cli_2,
                    Reused_3,
                    nil,
                    CanRetry,
                    Me,
                    Tok
                );
                _ -> nil
            end
    end.

%% Run one H2 request strictly within deadline-ns, cancelling the stream via RST_STREAM on timeout.
% local
% !caps: (!io !actors)
% -spec h2_request_until(acr_h2:h2client(), string(), string(), #{string() => string()}, string(), integer()) -> acr_h2:h2result().
h2_request_until(Cli, Method, Path, Headers, Body, DeadlineNs) ->
    AMs = ms_left(DeadlineNs),
    case (AMs =< 0) of
        true -> acr_h2:h2err("request timeout");
        false ->
            H = acr_h2:acr_h2_request_async_within(Cli, Method, Path, Headers, Body, AMs),
            Sid = acr_h2:h2streamhandle_stream_id(H),
            case (Sid < 0) of
                true -> acr_h2:h2err("stream failed to start");
                false ->
                    RMs = ms_left(DeadlineNs),
                    R = case (RMs =< 0) of
                        true -> acr_h2:h2err("request timeout");
                        false -> acr_h2:acr_h2_await(H, RMs)
                    end,
                    case R of
                        _ -> case (d =:= "request timeout") of
                            true -> acr_h2:acr_h2_cancel_stream(Cli, Sid);
                            false -> nil
                        end,
                        R;
                        _ -> R
                    end
            end
    end.

%% Execute one HTTP/2 stream on a checked-out H2Slot:
%%   - per-stream timeout / RST_STREAM keeps the shared H2 connection healthy ('ok), never killing siblings
%%   - GOAWAY marks the slot draining ('drain) so sibling streams <= last-stream-id finish cleanly
%%   - fatal transport/protocol errors evict & close immediately ('dead)
% local
% !caps: (!io !fs-ro !actors !try)
% -spec run_h2_on_slot(httppool(), string(), boolean(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), integer(), #{atom() => string()}, integer(), acr_h2:h2client(), boolean(), boolean(), boolean(), pid(), integer()) -> httppoolresp() | nil.
run_h2_on_slot(Pool, Origin, TlsP, Host, Auth, Port, Method, Path, Headers, Body, DeadlineNs, Cap, Topts, SlotId, Cli, Reused, Resumed, CanRetry, Me, Tok) ->
    Coord = httppool_coord(Pool),
    Res = h2_request_until(Cli, Method, Path, Headers, Body, DeadlineNs),
    case Res of
        _ -> safe_send(Coord, {poolh2done, Origin, SlotId, ok, nil, Me, Tok}),
        make_httppoolresp(status, hdrs, rbody, Reused, Resumed, "h2");
        _ -> safe_send(Coord, {poolh2done, Origin, SlotId, ok, nil, Me, Tok}),
        nil;
        _ -> Retry = case al_truthy(CanRetry) of
            true ->
                case al_truthy(Reused) of
                    true ->
                        case al_truthy(idempotent_method_p(Method)) of
                            true ->
                                (ms_left(DeadlineNs) > 0);
                            false -> nil
                        end;
                    false -> nil
                end;
            false -> nil
        end,
        safe_send(Coord, {poolh2done, Origin, SlotId, drain, Retry, Me, Tok}),
        case al_truthy(Retry) of
            true ->
                exec_h2(
                    Pool,
                    Origin,
                    TlsP,
                    Host,
                    Auth,
                    Port,
                    Method,
                    Path,
                    Headers,
                    Body,
                    DeadlineNs,
                    Cap,
                    Topts,
                    nil
                );
            false -> nil
        end;
        _ -> case ((detail =:= "request timeout") orelse (detail =:= "response body exceeds max-body")) of
            true -> safe_send(Coord, {poolh2done, Origin, SlotId, ok, nil, Me, Tok}),
            nil;
            false -> case (detail =:= "stream failed to start") of
                true -> Retry_1 = case al_truthy(CanRetry) of true -> (ms_left(DeadlineNs) > 0); false -> nil end,
                safe_send(Coord, {poolh2done, Origin, SlotId, drain, Retry_1, Me, Tok}),
                case al_truthy(Retry_1) of
                    true ->
                        exec_h2(
                            Pool,
                            Origin,
                            TlsP,
                            Host,
                            Auth,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            Topts,
                            nil
                        );
                    false -> nil
                end;
                false -> Retry_2 = case al_truthy(CanRetry) of
                    true ->
                        case al_truthy(Reused) of
                            true ->
                                case al_truthy(idempotent_method_p(Method)) of
                                    true ->
                                        (ms_left(DeadlineNs) > 0);
                                    false -> nil
                                end;
                            false -> nil
                        end;
                    false -> nil
                end,
                safe_send(Coord, {poolh2done, Origin, SlotId, dead, Retry_2, Me, Tok}),
                case al_truthy(Retry_2) of
                    true ->
                        exec_h2(
                            Pool,
                            Origin,
                            TlsP,
                            Host,
                            Auth,
                            Port,
                            Method,
                            Path,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            Topts,
                            nil
                        );
                    false -> nil
                end
            end
        end;
        _ -> nil
    end.

%% Create a new actor-supervised persistent HTTP/1.1 + HTTPS/TLS-PSK + HTTP/2 connection pool.
% !caps: (!io !actors !try)
% -spec http_pool_new(httppoolopts()) -> httppool().
http_pool_new(Opts) ->
    O = norm_opts(Opts),
    St = make_poolst(O, #{}, #{}, #{}, nil, nil, 1, 0, 0, 0, 0, 0, 0, 0, 0),
    Coord = spawn(fun() -> pool_coord_loop(St) end),
    Tgen = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Coord),
    tok_gen_loop(1, Coord) end, nil) end),
    make_httppool(Coord, Tgen, O).

%% Validate the request line target and route one pooled request to the HTTP/1.1, HTTPS, h2c or h2 executor;
%% host is the socket dial target, a non-empty auth overrides the HTTP/2 :authority, and cap bounds the body read.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec pool_dispatch(httppool(), string(), string(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), #{atom() => string()}, integer()) -> httppoolresp() | nil.
pool_dispatch(Pool, Scheme, Origin, Host, Auth, Port, Method, Path, Headers, Body, TimeoutMs, Topts, Cap) ->
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    Tmo = clamp_pos(TimeoutMs, httppoolopts_request_timeout_ms(httppool_opts(Pool)), 1, 86400000),
    DeadlineNs = al_wrap((acr_net:acr_monotonic_ns() + al_wrap((Tmo * 1000000)))),
    case (not (al_truthy(acr_http_parse:http_token_range_p(Method, 0, al_len(Method))) andalso
        al_truthy(acr_http_parse:wire_atom_p(ReqPath)) andalso
        al_truthy(acr_http_parse:wire_atom_p(Host)) andalso
        (Port > 0))) of
        true -> nil;
        false -> case (Scheme =:= "http") of
            true -> case al_truthy(pool_h1_headers_safe_p(Headers, maps:keys(Headers))) of
                true -> exec_h1(Pool, Origin, nil, Host, Port, Method, ReqPath, Headers, Body, DeadlineNs, Cap, Topts);
                false -> nil
            end;
            false -> case (Scheme =:= "https") of
                true -> case al_truthy(pool_h1_headers_safe_p(Headers, maps:keys(Headers))) of
                    true -> exec_h1(Pool, Origin, true, Host, Port, Method, ReqPath, Headers, Body, DeadlineNs, Cap, Topts);
                    false -> nil
                end;
                false -> case (Scheme =:= "h2c") of
                    true -> exec_h2(
                        Pool,
                        Origin,
                        nil,
                        Host,
                        Auth,
                        Port,
                        Method,
                        ReqPath,
                        Headers,
                        Body,
                        DeadlineNs,
                        Cap,
                        Topts,
                        true
                    );
                    false -> case (Scheme =:= "h2") of
                        true -> exec_h2(
                            Pool,
                            Origin,
                            true,
                            Host,
                            Auth,
                            Port,
                            Method,
                            ReqPath,
                            Headers,
                            Body,
                            DeadlineNs,
                            Cap,
                            Topts,
                            true
                        );
                        false -> nil
                    end
                end
            end
        end
    end.

%% Perform a pooled HTTP/HTTPS/H2 request with explicit timeout-ms (<= 0 uses pool default) and optional TLS overrides.
%% Supported schemes: "http" (HTTP/1.1), "https" (TLS 1.3 + PSK), "h2c" (cleartext HTTP/2), "h2" (TLS 1.3 ALPN h2).
% !caps: (!io !fs-ro !actors !try)
% -spec http_pool_request_opts(httppool(), string(), string(), integer(), string(), string(), #{string() => string()}, string(), integer(), #{atom() => string()} | nil) -> httppoolresp() | nil.
http_pool_request_opts(Pool, Scheme, Host, Port, Method, Path, Headers, Body, TimeoutMs, TlsOverride) ->
    Base = httppoolopts_tls_opts(httppool_opts(Pool)),
    HasSeed = (maps:is_key('ephemeral-seed', Base) orelse
        ((not (TlsOverride =:= nil orelse TlsOverride =:= [])) andalso
            maps:is_key('ephemeral-seed', TlsOverride))),
    case (al_truthy(HasSeed) andalso ((Scheme =:= "https") orelse (Scheme =:= "h2"))) of
        true -> nil;
        false ->
            Topts = build_tls_opts(Base, TlsOverride, "", ""),
            pool_dispatch(
                Pool,
                Scheme,
                origin_key_for(Scheme, Host, Port, Topts),
                Host,
                "",
                Port,
                Method,
                Path,
                Headers,
                Body,
                TimeoutMs,
                Topts,
                16777216
            )
    end.

%% Build a pinned dial target with no extra response cap (see HttpPoolDial for field semantics).
% -spec http_pool_dial(string(), string(), string(), #{atom() => string()}) -> httppooldial().
http_pool_dial(DialIp, Authority, PartitionKey, TlsOpts) ->
    make_httppooldial(DialIp, Authority, PartitionKey, TlsOpts, 0).

%% Fail-closed check of a pinned request: "" when valid, else the first defect as a stable ERR_POOL_* code. An
%% authority port must equal port. TLS schemes need a DNS-name or IPv4 authority (no bracketed IPv6 SNI), a 32-byte
%% 'pin or a 'ca-pem after merging pool defaults (CA contents are verified at connect), never
%% 'insecure-skip-verify, and any explicit 'sni must equal the authority host.
% !caps: !io
% -spec http_pool_dial_error(httppool(), string(), httppooldial(), integer()) -> string().
http_pool_dial_error(Pool, Scheme, D, Port) ->
    Ip = httppooldial_dial_ip(D),
    Asp = acr_http_client:http_authority_split(httppooldial_authority(D)),
    Ah = al_car(Asp),
    Pk = httppooldial_partition_key(D),
    To = build_tls_opts(httppoolopts_tls_opts(httppool_opts(Pool)), httppooldial_tls_opts(D), "", ""),
    Pin = al_map_get_or(To, pin, ""),
    case (not ((Scheme =:= "http") orelse
        (Scheme =:= "https") orelse
        (Scheme =:= "h2c") orelse
        (Scheme =:= "h2"))) of
        true -> "ERR_POOL_SCHEME";
        false -> case (not ((Port > 0) andalso (Port =< 65535))) of
            true -> "ERR_POOL_PORT";
            false -> case (not al_truthy(acr_http_client:http_ipv4_literal_p(Ip))) of
                true -> "ERR_POOL_DIAL_IP";
                false -> case ((Ah =:= "") orelse (not ((al_cdr(Asp) =:= 0) orelse (al_cdr(Asp) =:= Port)))) of
                    true -> "ERR_POOL_AUTHORITY";
                    false -> case (not ((al_len(Pk) =< 2048) andalso al_truthy(visible_p(Pk, 0, al_len(Pk))))) of
                        true -> "ERR_POOL_PARTITION";
                        false -> case (httppooldial_max_response_bytes(D) < 0) of
                            true -> "ERR_POOL_LIMIT";
                            false -> case ((Scheme =:= "http") orelse (Scheme =:= "h2c")) of
                                true -> "";
                                false -> case (maps:is_key('ephemeral-seed', httppoolopts_tls_opts(httppool_opts(Pool))) orelse
                                    maps:is_key('ephemeral-seed', httppooldial_tls_opts(D))) of
                                    true -> "ERR_POOL_TLS_SEED";
                                    false -> case ((al_at(httppooldial_authority(D), 0) =:= 91) orelse (not (al_map_get_or(To, sni, Ah) =:= Ah))) of
                                        true -> "ERR_POOL_SNI";
                                        false -> case (not (al_map_get_or(To, 'insecure-skip-verify', "false") =:= "false")) of
                                            true -> "ERR_POOL_TLS_INSECURE";
                                            false -> case (not ((al_len(Pin) =:= 32) orelse
                                                ((Pin =:= "") andalso (al_len(al_map_get_or(To, 'ca-pem', "")) > 0)))) of
                                                true -> "ERR_POOL_TLS_TRUST";
                                                false -> ""
                                            end
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% DNS-rebind-safe pooled request: dials the validated dial-ip verbatim while sending the authority as the only
%% HTTP/1.1 Host (caller host headers are dropped) or as HTTP/2 :authority, and its host as TLS SNI. Connections,
%% H2 streams and PSK tickets are keyed by (partition-key, scheme, dial-ip, port, authority, cap, TLS scope), so
%% distinct sites, vhosts or pins never share one (a caller or pool-default 'session-ticket is dropped). Returns nil
%% on invalid input (before any I/O), on an unloadable 'ca-pem or client identity, on failure, or once a body exceeds
%% max-response-bytes (the read stops there and that HTTP/1.1 connection is not pooled).
% !caps: (!io !fs-ro !actors !try)
% -spec http_pool_request_pinned(httppool(), string(), httppooldial(), integer(), string(), string(), #{string() => string()}, string(), integer()) -> httppoolresp() | nil.
http_pool_request_pinned(Pool, Scheme, D, Port, Method, Path, Headers, Body, TimeoutMs) ->
    case (not (http_pool_dial_error(Pool, Scheme, D, Port) =:= "")) of
        true -> nil;
        false ->
            Auth = httppooldial_authority(D),
            Ip = httppooldial_dial_ip(D),
            To = maps:remove('session-ticket', build_tls_opts(httppoolopts_tls_opts(httppool_opts(Pool)), httppooldial_tls_opts(D), "", "")),
            Topts = al_put(To, sni, al_car(acr_http_client:http_authority_split(Auth))),
            H1P = ((Scheme =:= "http") orelse (Scheme =:= "https")),
            Hdrs0 = strip_host_headers(Headers, maps:keys(Headers), #{}),
            Cap0 = httppooldial_max_response_bytes(D),
            Cap = case ((Cap0 > 0) andalso (Cap0 < 16777216)) of
                true -> Cap0;
                false -> 16777216
            end,
            Origin = dial_origin_key(Scheme, Ip, Port, Auth, httppooldial_partition_key(D), Topts, Cap),
            pool_dispatch(
                Pool,
                Scheme,
                Origin,
                Ip,
                case al_truthy(H1P) of
                    true -> "";
                    false -> Auth
                end,
                Port,
                Method,
                Path,
                case al_truthy(H1P) of
                    true -> al_put(Hdrs0, "Host", Auth);
                    false -> Hdrs0
                end,
                Body,
                TimeoutMs,
                Topts,
                Cap
            )
    end.

%% Perform a pooled HTTP/HTTPS/H2 request using the pool's default timeout and TLS options.
% !caps: (!io !fs-ro !actors !try)
% -spec http_pool_request(httppool(), string(), string(), integer(), string(), string(), #{string() => string()}, string()) -> httppoolresp() | nil.
http_pool_request(Pool, Scheme, Host, Port, Method, Path, Headers, Body) ->
    http_pool_request_opts(Pool, Scheme, Host, Port, Method, Path, Headers, Body, 0, nil).

%% Return a point-in-time HttpPoolStats snapshot (evicting expired idle sockets first).
% !caps: (!io !actors)
% -spec http_pool_stats(httppool()) -> httppoolstats().
http_pool_stats(Pool) ->
    Coord = httppool_coord(Pool),
    Tok = next_tok(Pool),
    Me = self(),
    case (Tok < 0) of
        true -> make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
        false ->
            (Coord ! {poolstatsreq, Me, Tok}),
            receive
                {poolstatsres, T0, St} when (T0 =:= Tok) -> St
            after 5000 ->
                make_httppoolstats(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0)
            end
    end.

%% Gracefully close all idle HTTP/1.1, HTTPS, and H2 connections, drain in-flight requests without leaking fds,
%% and stop the pool coordinator.
% !caps: (!io !actors)
% -spec http_pool_close(httppool()) -> boolean().
http_pool_close(Pool) ->
    Coord = httppool_coord(Pool),
    Tok = next_tok(Pool),
    Me = self(),
    erlang:monitor(process, Coord),
    case (Tok < 0) of
        true -> true;
        false ->
            (Coord ! {poolclose, Me, Tok}),
            Ok = receive
                {poolack, T0, Ok0} when (T0 =:= Tok) -> receive
                    [down, P, _] when (P =:= Coord) -> true
                after 5000 ->
                    nil
                end,
                Ok0;
                [down, P_1, _] when (P_1 =:= Coord) -> true
            after 10000 ->
                nil
            end,
            (httppool_tok_gen(Pool) ! {tokstop}),
            Ok
    end.

make_httppoolreqopts(DeadlineNs, MaxHeaderBytes, MaxResponseBytes, NoReuse) -> #httppoolreqopts{deadline_ns = DeadlineNs, max_header_bytes = MaxHeaderBytes, max_response_bytes = MaxResponseBytes, no_reuse = NoReuse}.
httppoolreqopts_p(X) -> is_record(X, httppoolreqopts).
httppoolreqopts_deadline_ns(#httppoolreqopts{deadline_ns = Val}) -> Val.
httppoolreqopts_with_deadline_ns(Rec, Val) -> Rec#httppoolreqopts{deadline_ns = Val}.
httppoolreqopts_max_header_bytes(#httppoolreqopts{max_header_bytes = Val}) -> Val.
httppoolreqopts_with_max_header_bytes(Rec, Val) -> Rec#httppoolreqopts{max_header_bytes = Val}.
httppoolreqopts_max_response_bytes(#httppoolreqopts{max_response_bytes = Val}) -> Val.
httppoolreqopts_with_max_response_bytes(Rec, Val) -> Rec#httppoolreqopts{max_response_bytes = Val}.
httppoolreqopts_no_reuse(#httppoolreqopts{no_reuse = Val}) -> Val.
httppoolreqopts_with_no_reuse(Rec, Val) -> Rec#httppoolreqopts{no_reuse = Val}.

make_httppoolrespex(Status, HeaderList, HeadBytes, Body) -> #httppoolrespex{status = Status, header_list = HeaderList, head_bytes = HeadBytes, body = Body}.
httppoolrespex_p(X) -> is_record(X, httppoolrespex).
httppoolrespex_status(#httppoolrespex{status = Val}) -> Val.
httppoolrespex_with_status(Rec, Val) -> Rec#httppoolrespex{status = Val}.
httppoolrespex_header_list(#httppoolrespex{header_list = Val}) -> Val.
httppoolrespex_with_header_list(Rec, Val) -> Rec#httppoolrespex{header_list = Val}.
httppoolrespex_head_bytes(#httppoolrespex{head_bytes = Val}) -> Val.
httppoolrespex_with_head_bytes(Rec, Val) -> Rec#httppoolrespex{head_bytes = Val}.
httppoolrespex_body(#httppoolrespex{body = Val}) -> Val.
httppoolrespex_with_body(Rec, Val) -> Rec#httppoolrespex{body = Val}.

%% Default pinned-ex options: deadline timeout-ms from now (clamped to 1..86400000 ms), 64 KiB head cap,
%% 16 MiB body cap, reuse allowed.
% !caps: !io
% -spec http_pool_req_opts_default(integer()) -> httppoolreqopts().
http_pool_req_opts_default(TimeoutMs) ->
    make_httppoolreqopts(
        al_wrap((acr_net:acr_monotonic_ns() + al_wrap((clamp_pos(TimeoutMs, 10000, 1, 86400000) * 1000000)))),
        65536,
        16777216,
        nil
    ).

%% HttpPoolErr of a failed -ex read outcome.
% local
% -spec read_err(acr_http_client:httpreadex()) -> httppoolerr().
read_err(R) ->
    Tg = acr_http_client:httpreadex_tag(R),
    case (Tg =:= timeout) of
        true -> {poolerrtimeout};
        false -> case (Tg =:= 'head-too-large') of
            true -> {poolerrheadtoolarge};
            false -> case (Tg =:= 'body-too-large') of
                true -> {poolerrbodytoolarge};
                false -> case (Tg =:= closed) of
                    true -> {poolerrclosed};
                    false -> case (Tg =:= reset0) of
                        true -> {poolerrreset0};
                        false -> case (Tg =:= reset) of
                            true -> {poolerrreset};
                            false -> {poolerrprotocol, acr_http_client:httpreadex_why(R)}
                        end
                    end
                end
            end
        end
    end.

%% Write wire[i..] to fd in slices of at most 16 KiB, the deadline checked before each slice: t iff all were sent.
% local
% !caps: !io
% -spec write_slices_dl(integer(), string(), integer(), integer()) -> boolean().
write_slices_dl(Fd, Wire, I, Dl) ->
    case (I >= al_len(Wire)) of
        true -> true;
        false ->
            Left = ms_left(Dl),
            J = case (al_wrap((I + 16384)) < al_len(Wire)) of
                true -> al_wrap((I + 16384));
                false -> al_len(Wire)
            end,
            Nw = case (Left =< 0) of
                true -> nil;
                false -> acr_net:acr_tcp_write_opt(Fd, al_sub(Wire, I, J), Left)
            end,
            case ((not (Nw =:= nil orelse Nw =:= [])) andalso (Nw =:= al_wrap((J - I)))) of
                true -> write_slices_dl(Fd, Wire, J, Dl);
                false -> nil
            end
    end.

%% Outcome of a failed request write on src: 'reset0 (no response byte arrived) or 'timeout.
% local
% !caps: !io
% -spec write_fail(acr_http_parse:dlsrc(), integer()) -> acr_http_client:httpreadex().
write_fail(Src, Dl) ->
    acr_http_client:make_httpreadex(
        case (ms_left(Dl) =< 0) of
            true -> timeout;
            false -> reset0
        end,
        "write failed",
        nil,
        "",
        Src
    ).

%% One request and response on src before dl.
% local
% !caps: !io
% -spec exchange_ex(acr_http_parse:dlsrc(), string(), string(), integer(), integer(), integer()) -> acr_http_client:httpreadex().
exchange_ex(Src, Wire, Method, Dl, Mh, Mb) ->
    case Src of
        _ -> case al_truthy(write_slices_dl(fd, Wire, 0, Dl)) of
            true -> acr_http_client:read_http_response_ex(Src, "", Method, Dl, Mh, Mb);
            false -> write_fail(Src, Dl)
        end;
        _ -> C2 = acr_tls:acr_tls_write_deadline(c, Wire, Dl),
        case (C2 =:= nil orelse C2 =:= []) of
            true -> write_fail(Src, Dl);
            false -> acr_http_client:tls_read_http_response_ex(C2, "", Method, Dl, Mh, Mb)
        end;
        _ -> nil
    end.

%% Close the connection of src (TLS close_notify best effort).
% local
% !caps: (!io !try)
% -spec close_src(acr_http_parse:dlsrc()) -> boolean().
close_src(Src) ->
    case Src of
        _ -> acr_net:acr_tcp_close(fd);
        _ -> _ = al_try(fun() -> acr_tls:acr_tls_close(c) end),
        true;
        _ -> nil
    end.

%% Return src to the idle set when keep, else close it, then release the checkout slot (with any TLS ticket).
% local
% !caps: (!io !actors !try)
% -spec release_ex(pid(), string(), acr_http_parse:dlsrc(), boolean(), boolean(), boolean(), string(), integer(), pid(), integer()) -> boolean().
release_ex(Coord, Origin, Src, Keep, Connected, Resumed, Tkt, IdleNs, Me, Tok) ->
    Exp = al_wrap((acr_net:acr_monotonic_ns() + IdleNs)),
    Ic = case al_truthy(Keep) of
        true ->
            case Src of
                _ -> {idletcp, fd, Exp};
                _ -> {idletls, c, Exp};
                _ -> nil
            end;
        false -> nil
    end,
    case (Ic =:= nil orelse Ic =:= []) of
        true -> close_src(Src);
        false -> nil
    end,
    send_release_h1(Coord, Origin, Ic, Connected, Resumed, nil, Tkt, Me, Tok).

%% Typed result of a finished exchange, releasing its connection (pooled only when ok, keep-alive and reusable); a
%% no-reuse exchange stores no TLS session ticket, so no-reuse callers never share resumption state.
% local
% !caps: (!io !actors !try)
% -spec finish_ex(pid(), string(), acr_http_client:httpreadex(), boolean(), boolean(), boolean(), string(), integer(), pid(), integer()) -> result:result(httppoolrespex(), httppoolerr()).
finish_ex(Coord, Origin, R, Reuse, Connected, Resumed, Tkt0, IdleNs, Me, Tok) ->
    Src = acr_http_client:httpreadex_src(R),
    Rp = acr_http_client:httpreadex_resp(R),
    Tkt = case (not al_truthy(Reuse)) of
        true -> "";
        false ->
            case Src of
                _ -> T1 = acr_tls:acr_tls_take_ticket(c),
                case (al_len(T1) > 0) of
                    true -> T1;
                    false -> Tkt0
                end;
                _ -> Tkt0
            end
    end,
    release_ex(
        Coord,
        Origin,
        Src,
        case al_truthy(Reuse) of
            true ->
                case (not (Rp =:= nil orelse Rp =:= [])) of
                    true ->
                        acr_http_client:httprespex_keep_alive(Rp);
                    false -> nil
                end;
            false -> nil
        end,
        Connected,
        Resumed,
        Tkt,
        IdleNs,
        Me,
        Tok
    ),
    case (Rp =:= nil orelse Rp =:= []) of
        true -> result:err(read_err(R));
        false ->
            result:ok(
                make_httppoolrespex(
                    acr_http_client:httprespex_status(Rp),
                    acr_http_client:httprespex_header_list(Rp),
                    acr_http_client:httprespex_head_bytes(Rp),
                    acr_http_client:httprespex_body(Rp)
                )
            )
    end.

%% Fresh connection and exchange: http dials under the deadline (nil is PoolErrConnect); https gives the TLS
%% connector min(remaining, 15 s) as 'timeout-ms, and every nil it returns is PoolErrTlsOrConnect. A no-reuse
%% request never offers a cached PSK ticket.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec fresh_ex(pid(), string(), boolean(), string(), integer(), #{atom() => string()}, string(), string(), string(), httppoolreqopts(), integer(), integer(), pid(), integer()) -> result:result(httppoolrespex(), httppoolerr()).
fresh_ex(Coord, Origin, HttpsP, Ip, Port, Topts, Tkt, Wire, Method, O, Mb, IdleNs, Me, Tok) ->
    Dl = httppoolreqopts_deadline_ns(O),
    Expired = (ms_left(Dl) =< 0),
    Mh = httppoolreqopts_max_header_bytes(O),
    Top = case al_truthy(HttpsP) of
        true ->
            build_tls_opts(
                Topts,
                nil,
                case al_truthy(httppoolreqopts_no_reuse(O)) of
                    true -> "";
                    false -> Tkt
                end,
                "http/1.1"
            );
        false -> nil
    end,
    TlsDl = al_wrap((acr_net:acr_monotonic_ns() + 15000000000)),
    DialDl = case (al_truthy(HttpsP) andalso (TlsDl < Dl)) of
        true -> TlsDl;
        false -> Dl
    end,
    Src = open_h1(Coord, Origin, Me, Tok, Ip, Port, Top, DialDl),
    case (Src =:= nil orelse Src =:= []) of
        true ->
            send_release_h1(Coord, Origin, nil, nil, nil, nil, "", Me, Tok),
            result:err(
                case al_truthy(Expired) of
                    true -> {poolerrtimeout};
                    false -> case al_truthy(HttpsP) of
                        true -> {poolerrtlsorconnect};
                        false -> case (ms_left(Dl) =< 0) of
                            true -> {poolerrtimeout};
                            false -> {poolerrconnect}
                        end
                    end
                end
            );
        false ->
            finish_ex(
                Coord,
                Origin,
                exchange_ex(Src, Wire, Method, Dl, Mh, Mb),
                (not al_truthy(httppoolreqopts_no_reuse(O))),
                true,
                case Src of
                    _ -> acr_tls:acr_tls_resumed(c);
                    _ -> nil
                end,
                "",
                IdleNs,
                Me,
                Tok
            )
    end.

%% Exchange on a pooled connection; a 0-byte stale keep-alive EOF or reset of an idempotent request is retried once
%% on a fresh connection under the same deadline and checkout slot.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec reused_ex(pid(), string(), boolean(), string(), integer(), #{atom() => string()}, string(), acr_http_parse:dlsrc(), string(), string(), httppoolreqopts(), integer(), integer(), pid(), integer()) -> result:result(httppoolrespex(), httppoolerr()).
reused_ex(Coord, Origin, HttpsP, Ip, Port, Topts, Tkt, Src, Wire, Method, O, Mb, IdleNs, Me, Tok) ->
    Dl = httppoolreqopts_deadline_ns(O),
    R = exchange_ex(Src, Wire, Method, Dl, httppoolreqopts_max_header_bytes(O), Mb),
    Tg = acr_http_client:httpreadex_tag(R),
    case (((Tg =:= closed) orelse (Tg =:= reset0)) andalso
        al_truthy(idempotent_method_p(Method)) andalso
        (ms_left(Dl) > 0)) of
        true ->
            close_src(acr_http_client:httpreadex_src(R)),
            fresh_ex(Coord, Origin, HttpsP, Ip, Port, Topts, Tkt, Wire, Method, O, Mb, IdleNs, Me, Tok);
        false -> finish_ex(Coord, Origin, R, true, nil, nil, Tkt, IdleNs, Me, Tok)
    end.

%% Checkout under the absolute deadline (a timed-out wait is withdrawn by token and a late grant fenced) and dispatch.
%% A closed pool (token allocator or coordinator gone) answers PoolErrClosed at once, before the deadline check.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec pinned_ex_run(httppool(), string(), boolean(), string(), integer(), #{atom() => string()}, string(), string(), httppoolreqopts(), integer()) -> result:result(httppoolrespex(), httppoolerr()).
pinned_ex_run(Pool, Origin, HttpsP, Ip, Port, Topts, Wire, Method, O, Mb) ->
    Coord = httppool_coord(Pool),
    IdleNs = al_wrap((httppoolopts_max_idle_ms(httppool_opts(Pool)) * 1000000)),
    Live = case al_truthy(a___acr_rt_pid_alive(httppool_tok_gen(Pool))) of
        true ->
            a___acr_rt_pid_alive(Coord);
        false -> nil
    end,
    Tok = case al_truthy(Live) of
        true -> next_tok(Pool);
        false -> -1
    end,
    WMs = ms_left(httppoolreqopts_deadline_ns(O)),
    Me = self(),
    case ((Tok < 0) orelse
        (WMs =< 0) orelse
        (not al_truthy(safe_send(Coord, {poolcheckout, Origin, nil, Me, Tok})))) of
        true ->
            result:err(
                case ((Tok < 0) orelse (WMs > 0)) of
                    true -> {poolerrclosed};
                    false -> {poolerrtimeout}
                end
            );
        false ->
            case receive
    {checkouttcp, T0, Fd} when (T0 =:= Tok) -> {checkouttcp, T0, Fd};
    {checkouttls, T0_1, C, Tkt} when (T0_1 =:= Tok) -> {checkouttls, T0_1, C, Tkt};
    {checkoutfresh, T0_2, Tkt_1} when (T0_2 =:= Tok) -> {checkoutfresh, T0_2, Tkt_1};
    {checkoutdenied, T0_3, R} when (T0_3 =:= Tok) -> {checkoutdenied, T0_3, R}
after WMs ->
    safe_send(Coord, {poolwaitcancel, Origin, nil, Me, Tok}),
    drain_cancel_h1(Coord, Origin, IdleNs, Me, Tok),
    {checkoutdenied, Tok, "checkout timeout"}
end of
                {checkoutfresh, _, Tkt_2} -> fresh_ex(Coord, Origin, HttpsP, Ip, Port, Topts, Tkt_2, Wire, Method, O, Mb, IdleNs, Me, Tok);
                {checkouttcp, _, Fd_1} -> reused_ex(
                    Coord,
                    Origin,
                    HttpsP,
                    Ip,
                    Port,
                    Topts,
                    "",
                    acr_http_parse:dlfd(Fd_1),
                    Wire,
                    Method,
                    O,
                    Mb,
                    IdleNs,
                    Me,
                    Tok
                );
                {checkouttls, _, C_1, Tkt_3} -> reused_ex(
                    Coord,
                    Origin,
                    HttpsP,
                    Ip,
                    Port,
                    Topts,
                    Tkt_3,
                    acr_http_parse:dltls(C_1),
                    Wire,
                    Method,
                    O,
                    Mb,
                    IdleNs,
                    Me,
                    Tok
                );
                {checkoutdenied, _, R_1} -> result:err(
                    case (R_1 =:= "checkout timeout") of
                        true -> {poolerrtimeout};
                        false -> case (R_1 =:= "origin capacity") of
                            true -> {poolerrbusy};
                            false -> {poolerrclosed}
                        end
                    end
                );
                _ -> result:err({poolerrclosed})
            end
    end.

%% http-pool-request-pinned with one absolute deadline, a wire head cap and typed errors (HTTP/1.1 schemes "http" and
%% "https"): every dial, checkout, read, plaintext write slice and TLS write batch stops at o's deadline-ns (only the
%% TLS handshake connector is bounded by min(remaining, 15 s)), 101 is refused, and the raw header list is returned.
%% With no-reuse the connection is fresh and closed after the response. Validation happens before any I/O.
% !caps: (!io !fs-ro !actors !try)
% -spec http_pool_request_pinned_ex(httppool(), string(), httppooldial(), integer(), string(), string(), #{string() => string()}, string(), httppoolreqopts()) -> result:result(httppoolrespex(), httppoolerr()).
http_pool_request_pinned_ex(Pool, Scheme, D, Port, Method, Path, Headers, Body, O) ->
    Code = http_pool_dial_error(Pool, Scheme, D, Port),
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    Mh = httppoolreqopts_max_header_bytes(O),
    Mb0 = httppoolreqopts_max_response_bytes(O),
    Cap0 = httppooldial_max_response_bytes(D),
    Mb = begin
        A = case (Mb0 > 0) of
            true -> Mb0;
            false -> 16777216
        end,
        case ((Cap0 > 0) andalso (Cap0 < A)) of
            true -> Cap0;
            false -> A
        end
    end,
    case ((Code =:= "ERR_POOL_SNI") orelse
        (Code =:= "ERR_POOL_TLS_INSECURE") orelse
        (Code =:= "ERR_POOL_TLS_TRUST")) of
        true -> result:err({poolerrtrust});
        false -> case (not (Code =:= "")) of
            true -> result:err({poolerrinvalid, Code});
            false -> case (not ((Scheme =:= "http") orelse (Scheme =:= "https"))) of
                true -> result:err({poolerrinvalid, "ERR_POOL_SCHEME"});
                false -> case (not (al_truthy(acr_http_parse:http_token_range_p(Method, 0, al_len(Method))) andalso
                    (not (Method =:= "CONNECT")) andalso
                    al_truthy(acr_http_parse:wire_atom_p(ReqPath)) andalso
                    al_truthy(pool_h1_headers_safe_p(Headers, maps:keys(Headers))))) of
                    true -> result:err({poolerrinvalid, "ERR_POOL_REQUEST"});
                    false -> case ((Mh < 64) orelse
                        (Mh > 1048576) orelse
                        (Mb0 < 0) orelse
                        (Mb0 > 1073741824) orelse
                        (Mb > 1073741824)) of
                        true -> result:err({poolerrinvalid, "ERR_POOL_LIMIT"});
                        false -> case (ms_left(httppoolreqopts_deadline_ns(O)) =< 0) of
                            true -> result:err({poolerrtimeout});
                            false -> Auth = httppooldial_authority(D),
                            Ip = httppooldial_dial_ip(D),
                            To = maps:remove('session-ticket', build_tls_opts(httppoolopts_tls_opts(httppool_opts(Pool)), httppooldial_tls_opts(D), "", "")),
                            Topts = al_put(To, sni, al_car(acr_http_client:http_authority_split(Auth))),
                            Nr = httppoolreqopts_no_reuse(O),
                            Origin = (dial_origin_key(Scheme, Ip, Port, Auth, httppooldial_partition_key(D), Topts, Mb) ++ case al_truthy(Nr) of
    true -> "#no-reuse";
    false -> "#ex"
end),
                            Wire = acr_http_client:format_http_request_wire(
                                Ip,
                                Port,
                                Method,
                                ReqPath,
                                al_put(strip_host_headers(Headers, maps:keys(Headers), #{}), "Host", Auth),
                                Body,
                                (not al_truthy(Nr))
                            ),
                            pinned_ex_run(Pool, Origin, (Scheme =:= "https"), Ip, Port, Topts, Wire, Method, O, Mb)
                        end
                    end
                end
            end
        end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->
    Q = A div B,
    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of
        true -> Q - 1;
        false -> Q
    end;
al_div(A, B) when is_float(A), is_float(B) ->
    A / B.

al_wrap(X) when is_integer(X) ->
    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).

al_vec(Xs) -> {al_vec, Xs}.

al_at(nil, _) -> nil;
al_at({al_vec, L}, I) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L);
al_at(L, I) when is_list(L) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    lists:nth(K + 1, L).

al_map_get_or(M, K, D) when is_map(M) ->
    case maps:find(K, M) of
        {ok, V} -> V;
        error -> D
    end;
al_map_get_or(_, _, _) -> erlang:error(badarg).

al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);
al_put({al_vec, L}, I, V) ->
    Len = length(L),
    K = case I < 0 of true -> Len + I; false -> I end,
    {Prefix, [_ | Suffix]} = lists:split(K, L),
    {al_vec, Prefix ++ [V | Suffix]}.

al_len(nil) -> 0;
al_len({al_vec, L}) -> length(L);
al_len(M) when is_map(M) -> map_size(M);
al_len(L) when is_list(L) -> length(L);
al_len(B) when is_binary(B) -> byte_size(B).

al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};
al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).

al_cons(H, nil) -> [H];
al_cons(H, T) -> [H | T].

al_car([H | _]) -> H;
al_car(_) -> nil.

al_cdr([_ | T]) -> T;
al_cdr(_) -> nil.

al_str(X) when is_integer(X) -> integer_to_list(X);
al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);
al_str(X) when is_atom(X) -> atom_to_list(X);
al_str(X) when is_list(X) -> X;
al_str(X) -> lists:flatten(io_lib:format("~p", [X])).

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

