% [Alien pure view (erlang) | 111 fns, 7 structs | 90 effectful]
% effects: spawn=6
-module(acr_http).
-export([acr_http_response/3, acr_http_json/2, acr_http_text/2, acr_http_stream_start/3, acr_http_stream_chunk/2, acr_http_stream_end/1, acr_http_send_file/4, acr_http_route/3, acr_http_route_prefix/3, acr_http_router_typed/1, acr_http_router/1, acr_http_start/3, acr_http_listen/2, acr_http_serve/2, acr_http_port/1, acr_http_stop/1, acr_https_serve_opts/5, acr_https_serve/4, acr_https_serve_routes_opts/5, acr_https_serve_routes/4, acr_http_request/7, acr_http_get/3, acr_http_post/5, acr_https_fetch_pinned/8, acr_https_connect_pinned/4, acr_https_session_request/6, acr_https_session_close/1, acr_http_serve_multi/4, acr_http_pool_start/2, acr_http_pool_request/8, acr_http_pool_stats/1, acr_http_pool_stop/1]).
-export_type([httpstreamhandle/0, httpstreamdone/0, httpserverhandle/0, httpstartopts/0, exactroutes/0, routereq/0, httppoolpending/0]).

%% Persistent keep-alive pinned HTTPS client session (thread latest returned value per request).
-record(httpssession, {conn, host, port, buf}).

%% One dispatch entry: its method ("*" matches any), match path, prefix flag and request handler.
%% The !e parameter publishes the handler's capabilities, so dispatch needs no dynamic call.
-record(route, {method, path, prefix, handler}).

%% Commands to a connection's TLS stream gate, the only encrypter of streamed HTTPS records: Claim hands over the
%% request's TLSConnection and head for one epoch, Write sends a chunk (or the terminator) of stream sid, Close
%% ends the epoch. Claim and Close come only from the connection actor; each command gets one keyed reply.
%% -type tlsgatecmd() :: {tlsgateclaim, pid(), integer(), integer(), acr_tls:tlsconnection(), string(), boolean()} | {tlsgatewrite, pid(), integer(), integer(), string(), boolean()} | {tlsgateclose, pid(), integer(), integer()}.

%% Gate replies: 'ok or 'fail for Claim and Write; for Close 'free (no stream, the connection's own state is
%% current), 'done (finished: continue with conn) or 'abort (close without another record).
%% -type tlsgateans() :: {tlsgatereply, pid(), integer(), integer(), atom(), acr_tls:tlsconnection() | nil, boolean()}.

%% A waited gate reply #(outcome conn ka); outcome is also 'gone (the gate is dead) or 'timeout.
%% -type gateres() :: {atom(), acr_tls:tlsconnection() | nil, boolean()}.

%% Mailbox protocol of a per-connection HTTP/HTTPS actor as the reaper sees it: the reaper only monitors and
%% kills it, so it never sends a module message through this handle. The marker names that empty protocol and
%% closes the reaper alias chain; no value of it is built or sent.
%% -type httpconnmsg() :: {httpconnunmodelled}.

%% Messages accepted by the HTTPS reaper: (list 'accept-fd client-fd), (list 'closed conn-pid), (list 'drained
%% acceptor), (list 'drain n reply-to) and (list 'stop reply-to). The accept loop hands over a raw accepted
%% socket; its TLS handshake runs inside the per-connection actor the reaper spawns.
%% -type httpsreapermsg() :: list(atom() | integer() | pid() | acr_supervisor:suppid()).

%% Messages accepted by the plain-HTTP connection reaper: a bare accepted client fd, or one of the
%% list commands (list 'accept fd), (list 'closed conn-pid), (list 'drained acceptor), (list 'drain n reply-to)
%% and (list 'stop reply-to). Typed senders build those commands with cons so the wire list keeps one
%% closed-union element type.
%% -type httpreapermsg() :: integer() | list(atom() | integer() | pid() | acr_supervisor:suppid()).

%% The manager transfers idle sockets; callers perform all connect/write/read operations.
%% -type httppoolcmd() :: {httppoolcheckout, pid(), integer(), string(), integer()} | {httppoolclaim, pid(), integer()} | {httppoolrelease, pid(), integer()} | {httppoolcheckin, pid(), integer(), string(), integer() | nil, boolean(), boolean()} | {httppoolstats, pid(), integer()} | {httppoolstop, pid(), integer()}.

%% Re-export parsed client response record from acr_http_client.
%% -type httpclientresp() :: acr_http_client:httpclientresp().

%% HTTP/1.1 request record passed to server handlers (HTTPS adds optional :tls-conn and gate bindings).
%% -type httpreq() :: #{':body' := string(), ':fd' := integer(), ':headers' := httpheaders(), ':keep-alive' := boolean(), ':method' := string(), ':path' := string(), ':query' := string(), ':tls-conn' => acr_tls:tlsconnection(), ':tls-epoch' => integer(), ':tls-gate' => pid(), ':tls-owner' => pid(), ':version' := string(), ':write-timeout-ms' := integer()}.

%% Minimal request record accepted by acr-http-stream-start (satisfied by HttpReq, extended maps, and bare map).
%% -type httpstreamreq() :: #{':fd' := integer(), ':keep-alive' := boolean(), ':method' := string(), ':tls-conn' => acr_tls:tlsconnection(), ':tls-epoch' => integer(), ':tls-gate' => pid(), ':tls-owner' => pid(), ':version' := string(), ':write-timeout-ms' := integer(), _ => term()}.

%% Minimal request record accepted by acr-http-send-file (satisfied by HttpReq and lightweight test maps).
%% -type httpsendfilereq() :: #{':fd' => integer(), ':keep-alive' => boolean(), ':method' := string(), ':tls-conn' => acr_tls:tlsconnection(), ':write-timeout-ms' => integer(), _ => term()}.

%% Buffered HTTP/1.1 response record built by acr-http-response / acr-http-json / acr-http-text.
%% -type httpresp() :: #{':body' := string(), ':headers' := httprespheaders(), ':status' := integer()}.

%% Active chunked/SSE stream handle returned by acr-http-stream-start.
-type httpstreamhandle() :: #{':fd' := integer(), ':keep-alive' := boolean(), ':no-body' := boolean(), ':ok' := boolean(), ':raw' := boolean(), ':timeout-ms' := integer(), ':tls-fd' => integer(), ':tls-gate' => pid(), ':tls-sid' => integer(), ':tls-starter' => pid()}.

%% Stream completion marker returned by acr-http-stream-end and zero-copy acr-http-send-file.
-type httpstreamdone() :: #{':keep-alive' := boolean(), ':ok' := boolean(), ':streamed' := boolean()}.

%% Handler return union: either a buffered HttpResp or an HttpStreamDone completion marker.
%% -type httphandlerout() :: httpresp() | httpstreamdone().

%% Running HTTP/HTTPS server handle returned by acr-http-start and acr-https-serve*.
-type httpserverhandle() :: #{':acceptors' => integer(), ':lfd' := integer(), ':listeners' => list(integer()), ':port' := integer(), ':reaper' := pid(), ':sup' := pid()}.

%% Optional server startup configuration record accepted by acr-http-start and acr-https-serve-opts.
-type httpstartopts() :: #{':accept-poll-ms' => integer(), ':acceptors' => integer(), ':handshake-timeout-ms' => integer(), ':max-body-bytes' => integer(), ':max-header-bytes' => integer(), ':max-keep-alive-requests' => integer(), ':read-timeout-ms' => integer(), ':reuseport' => boolean(), ':tls-session-tickets' => boolean(), ':write-timeout-ms' => integer(), _ => term()}.

%% Replies are correlated with the pool PID so independent pools can share a caller mailbox.
%% -type httppoolreply() :: {httppoolsocket, pid(), integer(), integer(), integer() | nil} | {httppoolreturned, pid(), integer()} | {httppoolcounts, pid(), integer(), #{atom() => integer()}} | {httppoolstopped, pid(), integer()}.

%% The rank lets earlier prefix and wildcard routes retain precedence over an exact hit.
-type exactroutes() :: #{string() => #{string() => integer()}}.

%% The request fields a router reads. A router checks only these: the route handler it calls checks the request
%% as its own declaration demands, so a request is not checked twice on every call.
-type routereq() :: #{':method' := string(), ':path' := string(), _ => term()}.

%% Route table built from a legacy untyped route list: its handlers publish no effects, so the
%% table is instantiated at !dyn and only the legacy adapter below pays for dynamic dispatch.
%% -type legacyroute() :: route().

%% Last canonical keep-alive response on this connection: #(status body content-type wire wire-len head-p headers
%% resp). Kept as a tuple so per-request slot-7 identity reads avoid a struct-accessor HttpResp record check.
%% -type wirecache() :: {integer(), string(), string() | nil, string(), integer(), boolean(), httprespheaders() | nil, httpresp() | nil}.

%% Unclaimed checkouts are retained until reconciliation, release, or sweep expiry.
%% Each pending entry stores #(fd deadline claim-nonce) keyed by caller PID.
-type httppoolpending() :: #{pid() => {integer(), integer(), integer()}}.

% module acr_http

make_httpssession(Conn, Host, Port, Buf) -> #httpssession{conn = Conn, host = Host, port = Port, buf = Buf}.
httpssession_p(X) -> is_record(X, httpssession).
httpssession_conn(#httpssession{conn = Val}) -> Val.
httpssession_with_conn(Rec, Val) -> Rec#httpssession{conn = Val}.
httpssession_host(#httpssession{host = Val}) -> Val.
httpssession_with_host(Rec, Val) -> Rec#httpssession{host = Val}.
httpssession_port(#httpssession{port = Val}) -> Val.
httpssession_with_port(Rec, Val) -> Rec#httpssession{port = Val}.
httpssession_buf(#httpssession{buf = Val}) -> Val.
httpssession_with_buf(Rec, Val) -> Rec#httpssession{buf = Val}.

%% Extract the underlying raw TCP file descriptor from an opaque TLSConnection without touching acr_tls.
%% The pattern lists every TLSConnection field (fd first, then keys, sequences, traffic secrets, KeyUpdate flag).
% local
% -spec tls_conn_fd(acr_tls:tlsconnection()) -> integer().
tls_conn_fd(Conn) ->
    case Conn of
        _ -> fd;
        _ -> nil
    end.

%% Builds an HTTP response record with :status, :headers, and :body fields.
% -spec acr_http_response(integer(), httprespheaders() | nil, string()) -> httpresp().
acr_http_response(Status, Headers, Body) ->
    #{':status' => Status, ':headers' => case (Headers =:= nil orelse Headers =:= []) of
    true -> #{};
    false -> Headers
end, ':body' => case is_list(Body) of
    true -> Body;
    false -> ""
end}.

%% Builds a JSON HTTP response with Content-Type: application/json; charset=utf-8.
% -spec acr_http_json(integer(), string()) -> httpresp().
acr_http_json(Status, Body) ->
    acr_http_response(Status, #{"content-type" => "application/json; charset=utf-8"}, Body).

%% Builds a plain-text HTTP response with Content-Type: text/plain; charset=utf-8.
% -spec acr_http_text(integer(), string()) -> httpresp().
acr_http_text(Status, Body) ->
    acr_http_response(Status, #{"content-type" => "text/plain; charset=utf-8"}, Body).

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_read) fd max-bytes timeout-ms).
% local
% !caps: !io
% -spec a___acr_rt_tcp_read(integer(), integer(), integer()) -> string() | nil.
a___acr_rt_tcp_read(Fd, MaxBytes, TimeoutMs) ->
    _T = sys_time_ns(),
    case ((_T =:= 0) orelse (Fd < 0) orelse (MaxBytes < 0) orelse (TimeoutMs < -1)) of
        true -> nil;
        false -> ""
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_tcp_write) fd data timeout-ms).
% local
% !caps: !io
% -spec a___acr_rt_tcp_write(integer(), string(), integer()) -> integer() | nil.
a___acr_rt_tcp_write(Fd, Data, TimeoutMs) ->
    _T = sys_time_ns(),
    case ((_T =:= 0) orelse (Fd < 0) orelse (not is_list(Data)) orelse (TimeoutMs < -1)) of
        true -> nil;
        false -> 0
    end.

%% Writes an already framed response, checking that no partial write is reported as success.
% local
% !caps: !io
% -spec write_http_wire(integer(), string(), integer()) -> boolean().
write_http_wire(Fd, Wire, TimeoutMs) ->
    _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, Wire, TimeoutMs),
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> nil;
        false ->
            Nw = _XarT18Tmp697,
            (Nw =:= al_len(Wire))
    end.

%% Serializes and writes a complete non-chunked HTTP/1.1 response from pre-extracted fields.
% local
% !caps: !io
% -spec write_http_response_parts(integer(), integer(), httprespheaders(), string(), boolean(), integer(), boolean()) -> boolean().
write_http_response_parts(Fd, Status, Hdrs, Body, KeepAlive, TimeoutMs, HeadP) ->
    write_http_wire(Fd, format_http_response_parts(Status, Hdrs, Body, KeepAlive, HeadP), TimeoutMs).

%% Serializes and writes a complete non-chunked HTTP/1.1 response to fd in a single write.
% local
% !caps: !io
% -spec write_http_response(integer(), httpresp(), boolean(), integer(), boolean()) -> boolean().
write_http_response(Fd, Resp, KeepAlive, TimeoutMs, HeadP) ->
    _XarT18Tmp697 = Resp,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':status', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':status', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':headers', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':body', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':body', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp704) andalso al_truthy(_XarT18Tmp706)) of
        true ->
            Status = _XarT18Tmp699,
            Hdrs = _XarT18Tmp702,
            Body = _XarT18Tmp705,
            write_http_response_parts(Fd, Status, Hdrs, Body, KeepAlive, TimeoutMs, HeadP);
        false -> erlang:error(match_failure)
    end.

%% Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3 from pre-extracted fields.
% local
% !caps: !io
% -spec tls_write_http_response_parts(acr_tls:tlsconnection(), integer(), httprespheaders(), string(), boolean(), boolean()) -> acr_tls:tlsconnection() | nil.
tls_write_http_response_parts(Conn, Status, Hdrs, Body, KeepAlive, HeadP) ->
    Wire = format_http_response_parts(Status, Hdrs, Body, KeepAlive, HeadP),
    acr_tls:acr_tls_write(Conn, Wire).

%% Serializes and writes a complete non-chunked HTTP/1.1 response over TLS 1.3, returning updated TLSConnection or nil.
% local
% !caps: !io
% -spec tls_write_http_response(acr_tls:tlsconnection(), httpresp(), boolean(), boolean()) -> acr_tls:tlsconnection() | nil.
tls_write_http_response(Conn, Resp, KeepAlive, HeadP) ->
    _XarT18Tmp697 = Resp,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':status', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':status', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':headers', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':body', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':body', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp704) andalso al_truthy(_XarT18Tmp706)) of
        true ->
            Status = _XarT18Tmp699,
            Hdrs = _XarT18Tmp702,
            Body = _XarT18Tmp705,
            tls_write_http_response_parts(Conn, Status, Hdrs, Body, KeepAlive, HeadP);
        false -> erlang:error(match_failure)
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p): whether a
%% local pid names a live actor, with no monitor, spawn or allocation. Calls (self) so stock -O2 leaf inlining
%% never eliminates the direct call site.
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Connection-scoped TLS stream gate. Holding the stream's TLSConnection here, not as a marker in the handler's
%% mailbox, means no drain (recv, recv-timeout, wildcard recv-match) or ALIEN_ACR_MAX_MBOX can hide a hand-off:
%% one Claim per epoch, and Close tells the connection actor whether its own state is still current.
%% st: 'idle, 'open (streaming), 'done (conn kept for Close) or 'dead; used: some stream was ever granted.
% local
% !caps: (!io !actors)
% -spec tls_gate_loop(pid(), integer(), atom(), acr_tls:tlsconnection() | nil, boolean(), boolean()) -> atom().
tls_gate_loop(Owner, Epoch, St, Conn, Ka, Used) ->
    Me = self(),
    case (not al_truthy(a___acr_rt_pid_alive(Owner))) of
        true -> tls_gate_owner_down(Me, Used);
        false ->
            receive
                {tlsgateclaim, R, E, N, C, Wire, K} -> case ((St =:= idle) andalso (E =:= Epoch) andalso (R =:= Owner)) of
                    true ->
                        C2 = acr_tls:acr_tls_write(C, Wire),
                        (R ! {tlsgatereply, Me, E, N, case (C2 =:= nil orelse C2 =:= []) of
    true -> fail;
    false -> ok
end, nil, nil}),
                        tls_gate_loop(
                            Owner,
                            Epoch,
                            case (C2 =:= nil orelse C2 =:= []) of
                                true -> dead;
                                false -> open
                            end,
                            C2,
                            K,
                            true
                        );
                    false ->
                        (R ! {tlsgatereply, Me, E, N, fail, nil, nil}),
                        tls_gate_loop(Owner, Epoch, St, Conn, Ka, Used)
                end;
                {tlsgatewrite, R_1, Sid, N_1, Wire_1, Fin} -> case ((St =:= open) andalso (Sid =:= Epoch) andalso (not (Conn =:= nil orelse Conn =:= []))) of
                    true ->
                        C2_1 = case (al_len(Wire_1) =:= 0) of
                            true -> Conn;
                            false -> acr_tls:acr_tls_write(Conn, Wire_1)
                        end,
                        (R_1 ! {tlsgatereply, Me, Sid, N_1, case (C2_1 =:= nil orelse C2_1 =:= []) of
    true -> fail;
    false -> ok
end, nil, nil}),
                        tls_gate_loop(
                            Owner,
                            Epoch,
                            case (C2_1 =:= nil orelse C2_1 =:= []) of
                                true -> dead;
                                false -> case al_truthy(Fin) of
                                    true -> done;
                                    false -> open
                                end
                            end,
                            C2_1,
                            Ka,
                            Used
                        );
                    false ->
                        (R_1 ! {tlsgatereply, Me, Sid, N_1, fail, nil, nil}),
                        tls_gate_loop(Owner, Epoch, St, Conn, Ka, Used)
                end;
                {tlsgateclose, R_2, E_1, N_2} -> case (not ((R_2 =:= Owner) andalso (E_1 =:= Epoch))) of
                    true -> (R_2 ! {tlsgatereply, Me, E_1, N_2, abort, nil, nil}),
                    tls_gate_loop(Owner, Epoch, St, Conn, Ka, Used);
                    false -> case (St =:= idle) of
                        true -> (R_2 ! {tlsgatereply, Me, E_1, N_2, free, nil, nil}),
                        tls_gate_loop(Owner, al_wrap((Epoch + 1)), idle, nil, nil, Used);
                        false -> case (St =:= done) of
                            true -> (R_2 ! {tlsgatereply, Me, E_1, N_2, done, Conn, Ka}),
                            tls_gate_loop(Owner, al_wrap((Epoch + 1)), idle, nil, nil, Used);
                            false -> (R_2 ! {tlsgatereply, Me, E_1, N_2, abort, nil, nil}),
                            tls_gate_loop(Owner, Epoch, dead, nil, nil, Used)
                        end
                    end
                end;
                [down, P, _] when (P =:= Owner) -> tls_gate_owner_down(Me, Used);
                _ -> tls_gate_loop(Owner, Epoch, St, Conn, Ka, Used)
            end
    end.

%% The gate's connection actor exited: a gate that never streamed exits at once (no producer can hold one of
%% its handles); one that streamed lingers 500 ms first.
% local
% !caps: (!io !actors)
% -spec tls_gate_owner_down(pid(), boolean()) -> atom().
tls_gate_owner_down(Me, Used) ->
    case al_truthy(Used) of
        true -> tls_gate_linger(Me, al_wrap((sys_time_ns() + 500000000)));
        false -> 'owner-down'
    end.

%% Linger until deadline-ns, failing every command (queued ones first) so a late producer returns at once; the
%% deadline is checked before each receive, so continuous producer traffic cannot extend it. Later callers find
%% the gate dead through the runtime's liveness check.
% local
% !caps: (!io !actors)
% -spec tls_gate_linger(pid(), integer()) -> atom().
tls_gate_linger(Me, DeadlineNs) ->
    LeftMs = al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000)),
    case (LeftMs =< 0) of
        true -> 'owner-down';
        false ->
            receive
                {tlsgatewrite, R, Sid, N, _W, _F} -> (R ! {tlsgatereply, Me, Sid, N, fail, nil, nil}),
                tls_gate_linger(Me, DeadlineNs);
                {tlsgateclaim, R_1, E, N_1, _C, _W_1, _K} -> (R_1 ! {tlsgatereply, Me, E, N_1, fail, nil, nil}),
                tls_gate_linger(Me, DeadlineNs);
                {tlsgateclose, R_2, E_1, N_2} -> (R_2 ! {tlsgatereply, Me, E_1, N_2, abort, nil, nil}),
                tls_gate_linger(Me, DeadlineNs);
                _ -> tls_gate_linger(Me, DeadlineNs)
            after LeftMs ->
                'owner-down'
            end
    end.

%% Spawn the gate for connection actor owner; it exits with owner (after the grace period if it streamed).
% local
% !caps: (!io !actors)
% -spec tls_gate_spawn(pid()) -> pid().
tls_gate_spawn(Owner) ->
    spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Owner),
    tls_gate_loop(Owner, 1, idle, nil, nil, nil) end, nil) end).

%% Build a GateRes; the typed signature carries the tuple type out of recv-match clauses.
% local
% -spec gate_res(atom(), acr_tls:tlsconnection() | nil, boolean()) -> gateres().
gate_res(Outcome, Conn, Ka) ->
    al_vec([Outcome, Conn, Ka]).

%% Wait for the gate's reply to (key, nonce) without monitoring it: after each silent slice (doubling to 1 s) ask
%% the runtime whether the gate still lives. Returns the reply, 'gone (gate dead) or 'timeout at deadline-ns.
% local
% !caps: (!io !actors)
% -spec tls_gate_await(pid(), integer(), integer(), integer(), integer()) -> gateres().
tls_gate_await(Gate, Key, Nonce, SliceMs, DeadlineNs) ->
    LeftMs = al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000)),
    Last = (LeftMs =< SliceMs),
    WaitMs = case (not al_truthy(Last)) of
        true -> SliceMs;
        false -> case (LeftMs > 0) of
            true -> LeftMs;
            false -> 0
        end
    end,
    Res = receive
        {tlsgatereply, From, K, N, Outcome, Conn, Ka} when ((From =:= Gate) andalso (K =:= Key) andalso (N =:= Nonce)) -> gate_res(Outcome, Conn, Ka)
    after WaitMs ->
        gate_res(
            case al_truthy(Last) of
                true -> timeout;
                false -> slow
            end,
            nil,
            nil
        )
    end,
    case (not (al_at(Res, 0) =:= slow)) of
        true -> Res;
        false -> case al_truthy(a___acr_rt_pid_alive(Gate)) of
            true -> tls_gate_await(
                Gate,
                Key,
                Nonce,
                case (SliceMs < 500) of
                    true -> al_wrap((SliceMs * 2));
                    false -> 1000
                end,
                DeadlineNs
            );
            false -> receive
                {tlsgatereply, From_1, K_1, N_1, Outcome_1, Conn_1, Ka_1} when ((From_1 =:= Gate) andalso (K_1 =:= Key) andalso (N_1 =:= Nonce)) -> gate_res(Outcome_1, Conn_1, Ka_1)
            after 0 ->
                gate_res(gone, nil, nil)
            end
        end
    end.

%% Send cmd, keyed by key and nonce, to gate and wait up to wait-ms (1 ms to one day) for its reply; a gate that
%% already exited answers 'gone at once. A timeout aborts the connection by closing raw-fd, which fails any
%% blocked gate write at once, then collects that late reply.
% local
% !caps: (!io !actors)
% -spec tls_gate_request(pid(), tlsgatecmd(), integer(), integer(), integer(), integer()) -> gateres().
tls_gate_request(Gate, Cmd, Key, Nonce, WaitMs, RawFd) ->
    case (not al_truthy(a___acr_rt_pid_alive(Gate))) of
        true -> gate_res(gone, nil, nil);
        false ->
            Ms = case (WaitMs > 86400000) of
                true -> 86400000;
                false -> case (WaitMs < 1) of
                    true -> 1;
                    false -> WaitMs
                end
            end,
            _S = (Gate ! Cmd),
            Res = tls_gate_await(Gate, Key, Nonce, 1, al_wrap((sys_time_ns() + al_wrap((Ms * 1000000))))),
            case (al_at(Res, 0) =:= timeout) of
                true ->
                    acr_net:acr_tcp_close(RawFd),
                    tls_gate_await(Gate, Key, Nonce, 1, al_wrap((sys_time_ns() + 1000000000))),
                    Res;
                false -> Res
            end
    end.

%% Write one chunk (finish nil) or the terminator (finish t) of HTTPS stream st through its gate, from the
%% connection actor or any other actor, returning whether the gate encrypted and sent it.
% local
% !caps: (!io !actors)
% -spec tls_gate_call(httpstreamhandle(), string(), boolean()) -> boolean().
tls_gate_call(St, Wire, Finish) ->
    _XarT18Tmp697 = St,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':tls-gate', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':tls-gate', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':tls-sid', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':tls-sid', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':tls-fd', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':tls-fd', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
    _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
        true -> maps:get(':timeout-ms', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
        true ->
            case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                true -> is_map_key(':timeout-ms', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp707) andalso al_truthy(_XarT18Tmp709)) of
        true ->
            Gate = _XarT18Tmp699,
            Sid = _XarT18Tmp702,
            RawFd = _XarT18Tmp705,
            Tmo = _XarT18Tmp708,
            Me = self(),
            Nonce = sys_time_ns(),
            Res = tls_gate_request(
                Gate,
                {tlsgatewrite, Me, Sid, Nonce, Wire, Finish},
                Sid,
                Nonce,
                case (Tmo > 0) of
                    true -> Tmo;
                    false -> 15000
                end,
                RawFd
            ),
            (al_at(Res, 0) =:= ok);
        false -> nil
    end.

%% Start a chunked/SSE response, or a header-only response when the method or status forbids a body.
%% Handler framing fields are replaced; an informational status never keeps the connection alive. Over HTTPS
%% only the connection actor may start, with the unmodified current request record (anything else is refused
%% without writing); its TLS gate grants one stream per request, whose handle any actor may write and end.
%% RFC 9112 Section 6.1: an HTTP/1.0 request never gets Transfer-Encoding, so its body streams raw and the
%% connection closes to delimit it (:raw), while HTTP/1.1 keeps chunked framing.
% !caps: (!io !actors)
% -spec acr_http_stream_start(httpstreamreq(), integer(), #{K => U} | nil) -> httpstreamhandle().
acr_http_stream_start(Rq, Status0, Headers) ->
    _XarT18Tmp697 = Rq,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':fd', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':fd', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':method', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':method', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':version', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':version', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
    _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
        true -> maps:get(':keep-alive', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
        true ->
            case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                true -> is_map_key(':keep-alive', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp710 = case al_truthy(_XarT18Tmp707) of true -> _XarT18Tmp709; false -> nil end,
    _XarT18Tmp711 = case al_truthy(_XarT18Tmp710) of
        true -> maps:get(':write-timeout-ms', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp712 = case al_truthy(_XarT18Tmp710) of
        true ->
            case (_XarT18Tmp711 =:= nil orelse _XarT18Tmp711 =:= false) of
                true -> is_map_key(':write-timeout-ms', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp710) andalso al_truthy(_XarT18Tmp712)) of
        true ->
            Fd = _XarT18Tmp699,
            Method = _XarT18Tmp702,
            Version = _XarT18Tmp705,
            ReqKa = _XarT18Tmp708,
            Tmo = _XarT18Tmp711,
            Status = valid_http_status(Status0),
            NoBody = case status_no_body_p(Status) of
                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                _ ->
                    (Method =:= "HEAD")
            end,
            Raw = ((not al_truthy(NoBody)) andalso (Version =:= "HTTP/1.0")),
            Ka = case al_truthy(status_interim_p(Status)) of
                true -> nil;
                false -> ReqKa
            end,
            Hdrs = case (Headers =:= nil orelse Headers =:= []) of
                true -> #{};
                false -> Headers
            end,
            KaEff = case al_truthy(Ka) of
                true ->
                    ((not al_truthy(Raw)) andalso (not al_truthy(headers_closes_conn_p(Hdrs))));
                false -> nil
            end,
            Wire = stream_head_wire(Status, Hdrs, NoBody, Raw, KaEff),
            _XarT18Tmp697_1 = Rq,
            _XarT18Tmp698_1 = is_map(_XarT18Tmp697_1),
            _XarT18Tmp699_1 = case al_truthy(_XarT18Tmp698_1) of
                true -> maps:get(':tls-conn', _XarT18Tmp697_1, nil);
                false -> nil
            end,
            _XarT18Tmp700_1 = case al_truthy(_XarT18Tmp698_1) of
                true ->
                    case (_XarT18Tmp699_1 =:= nil orelse _XarT18Tmp699_1 =:= false) of
                        true -> is_map_key(':tls-conn', _XarT18Tmp697_1);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp701_1 = case al_truthy(_XarT18Tmp698_1) of true -> _XarT18Tmp700_1; false -> nil end,
            _XarT18Tmp702_1 = case al_truthy(_XarT18Tmp701_1) of
                true -> maps:get(':tls-owner', _XarT18Tmp697_1, nil);
                false -> nil
            end,
            _XarT18Tmp703_1 = case al_truthy(_XarT18Tmp701_1) of
                true ->
                    case (_XarT18Tmp702_1 =:= nil orelse _XarT18Tmp702_1 =:= false) of
                        true -> is_map_key(':tls-owner', _XarT18Tmp697_1);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp704_1 = case al_truthy(_XarT18Tmp701_1) of true -> _XarT18Tmp703_1; false -> nil end,
            _XarT18Tmp705_1 = case al_truthy(_XarT18Tmp704_1) of
                true -> maps:get(':tls-gate', _XarT18Tmp697_1, nil);
                false -> nil
            end,
            _XarT18Tmp706_1 = case al_truthy(_XarT18Tmp704_1) of
                true ->
                    case (_XarT18Tmp705_1 =:= nil orelse _XarT18Tmp705_1 =:= false) of
                        true -> is_map_key(':tls-gate', _XarT18Tmp697_1);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp707_1 = case al_truthy(_XarT18Tmp704_1) of true -> _XarT18Tmp706_1; false -> nil end,
            _XarT18Tmp708_1 = case al_truthy(_XarT18Tmp707_1) of
                true -> maps:get(':tls-epoch', _XarT18Tmp697_1, nil);
                false -> nil
            end,
            _XarT18Tmp709_1 = case al_truthy(_XarT18Tmp707_1) of
                true ->
                    case (_XarT18Tmp708_1 =:= nil orelse _XarT18Tmp708_1 =:= false) of
                        true -> is_map_key(':tls-epoch', _XarT18Tmp697_1);
                        false -> true
                    end;
                false -> nil
            end,
            case (al_truthy(_XarT18Tmp707_1) andalso al_truthy(_XarT18Tmp709_1)) of
                true ->
                    TlsConn = _XarT18Tmp699_1,
                    Owner = _XarT18Tmp702_1,
                    Gate = _XarT18Tmp705_1,
                    Epoch = _XarT18Tmp708_1,
                    Me = self(),
                    case (Me =:= Owner) of
                        true ->
                            RawFd = tls_conn_fd(TlsConn),
                            Nonce = sys_time_ns(),
                            Res = tls_gate_request(
                                Gate,
                                {tlsgateclaim, Me, Epoch, Nonce, TlsConn, Wire, KaEff},
                                Epoch,
                                Nonce,
                                case (Tmo > 0) of
                                    true -> Tmo;
                                    false -> 15000
                                end,
                                RawFd
                            ),
                            #{':fd' => Fd, ':keep-alive' => KaEff, ':timeout-ms' => Tmo, ':ok' => (al_at(Res, 0) =:= ok), ':no-body' => NoBody, ':raw' => Raw, ':tls-gate' => Gate, ':tls-sid' => Epoch, ':tls-fd' => RawFd, ':tls-starter' => Me};
                        false -> #{':fd' => Fd, ':keep-alive' => nil, ':timeout-ms' => Tmo, ':ok' => nil, ':no-body' => NoBody, ':raw' => nil}
                    end;
                false ->
                    _XarT18Tmp698_2 = is_map(_XarT18Tmp697_1),
                    _XarT18Tmp699_2 = case al_truthy(_XarT18Tmp698_2) of
                        true -> maps:get(':tls-conn', _XarT18Tmp697_1, nil);
                        false -> nil
                    end,
                    _XarT18Tmp700_2 = case al_truthy(_XarT18Tmp698_2) of
                        true ->
                            case (_XarT18Tmp699_2 =:= nil orelse _XarT18Tmp699_2 =:= false) of
                                true -> is_map_key(':tls-conn', _XarT18Tmp697_1);
                                false -> true
                            end;
                        false -> nil
                    end,
                    case (al_truthy(_XarT18Tmp698_2) andalso al_truthy(_XarT18Tmp700_2)) of
                        true -> #{':fd' => Fd, ':keep-alive' => nil, ':timeout-ms' => Tmo, ':ok' => nil, ':no-body' => NoBody, ':raw' => nil};
                        false ->
                            Ok = begin
                                _XarT18Tmp697_2 = acr_net:acr_tcp_write_opt(Fd, Wire, Tmo),
                                case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                                    true -> nil;
                                    false ->
                                        Nw = _XarT18Tmp697_2,
                                        (Nw =:= al_len(Wire))
                                end
                            end,
                            #{':fd' => Fd, ':keep-alive' => KaEff, ':timeout-ms' => Tmo, ':ok' => Ok, ':no-body' => NoBody, ':raw' => Raw}
                    end
            end;
        false -> erlang:error(match_failure)
    end.

%% Writes one HTTP/1.1 chunked transfer-encoding frame (raw bytes for an HTTP/1.0 :raw stream) to stream
%% handle st (HTTP or HTTPS), returning t on success.
% !caps: (!io !actors)
% -spec acr_http_stream_chunk(httpstreamhandle(), string()) -> boolean().
acr_http_stream_chunk(St, Data) ->
    _XarT18Tmp697 = St,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':ok', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':ok', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':no-body', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':no-body', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':fd', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':fd', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
    _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
        true -> maps:get(':timeout-ms', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
        true ->
            case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                true -> is_map_key(':timeout-ms', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp710 = case al_truthy(_XarT18Tmp707) of true -> _XarT18Tmp709; false -> nil end,
    _XarT18Tmp711 = case al_truthy(_XarT18Tmp710) of
        true -> maps:get(':raw', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp712 = case al_truthy(_XarT18Tmp710) of
        true ->
            case (_XarT18Tmp711 =:= nil orelse _XarT18Tmp711 =:= false) of
                true -> is_map_key(':raw', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp713 = case al_truthy(_XarT18Tmp710) of true -> _XarT18Tmp712; false -> nil end,
    _XarT18Tmp714 = case al_truthy(_XarT18Tmp713) of
        true -> maps:get(':tls-gate', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp715 = case al_truthy(_XarT18Tmp713) of
        true ->
            case (_XarT18Tmp714 =:= nil orelse _XarT18Tmp714 =:= false) of
                true -> is_map_key(':tls-gate', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case al_truthy(_XarT18Tmp713) of
        true ->
            Ok = _XarT18Tmp699,
            NoBody = _XarT18Tmp702,
            Fd = _XarT18Tmp705,
            Tmo = _XarT18Tmp708,
            Raw = _XarT18Tmp711,
            Gate = _XarT18Tmp714,
            case (not al_truthy(Ok)) of
                true -> nil;
                false -> case (al_truthy(NoBody) orelse (al_len(Data) =:= 0)) of
                    true -> true;
                    false -> Frame = case al_truthy(Raw) of
                        true -> Data;
                        false -> (int_to_hex(al_len(Data)) ++ "\r\n" ++ Data ++ "\r\n")
                    end,
                    _XarT18Tmp697_1 = Gate,
                    case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                        true ->
                            _XarT18Tmp697_2 = acr_net:acr_tcp_write_opt(Fd, Frame, Tmo),
                            case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                                true -> nil;
                                false ->
                                    Nw = _XarT18Tmp697_2,
                                    (Nw =:= al_len(Frame))
                            end;
                        false -> tls_gate_call(St, Frame, nil)
                    end
                end
            end;
        false -> erlang:error(match_failure)
    end.

%% Finish a chunked stream (no terminator on header-only or HTTP/1.0 :raw responses, whose close ends the body),
%% returning a streamed completion marker record handlers can return directly; HTTPS final state stays at the gate.
% !caps: (!io !actors)
% -spec acr_http_stream_end(httpstreamhandle()) -> httpstreamdone().
acr_http_stream_end(St) ->
    _XarT18Tmp697 = St,
    _XarT18Tmp698 = is_map(_XarT18Tmp697),
    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
        true -> maps:get(':ok', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
        true ->
            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                true -> is_map_key(':ok', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
        true -> maps:get(':keep-alive', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
        true ->
            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                true -> is_map_key(':keep-alive', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
        true -> maps:get(':no-body', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
        true ->
            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                true -> is_map_key(':no-body', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
    _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
        true -> maps:get(':raw', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
        true ->
            case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                true -> is_map_key(':raw', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp710 = case al_truthy(_XarT18Tmp707) of true -> _XarT18Tmp709; false -> nil end,
    _XarT18Tmp711 = case al_truthy(_XarT18Tmp710) of
        true -> maps:get(':fd', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp712 = case al_truthy(_XarT18Tmp710) of
        true ->
            case (_XarT18Tmp711 =:= nil orelse _XarT18Tmp711 =:= false) of
                true -> is_map_key(':fd', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp713 = case al_truthy(_XarT18Tmp710) of true -> _XarT18Tmp712; false -> nil end,
    _XarT18Tmp714 = case al_truthy(_XarT18Tmp713) of
        true -> maps:get(':timeout-ms', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp715 = case al_truthy(_XarT18Tmp713) of
        true ->
            case (_XarT18Tmp714 =:= nil orelse _XarT18Tmp714 =:= false) of
                true -> is_map_key(':timeout-ms', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp716 = case al_truthy(_XarT18Tmp713) of true -> _XarT18Tmp715; false -> nil end,
    _XarT18Tmp717 = case al_truthy(_XarT18Tmp716) of
        true -> maps:get(':tls-gate', _XarT18Tmp697, nil);
        false -> nil
    end,
    _XarT18Tmp718 = case al_truthy(_XarT18Tmp716) of
        true ->
            case (_XarT18Tmp717 =:= nil orelse _XarT18Tmp717 =:= false) of
                true -> is_map_key(':tls-gate', _XarT18Tmp697);
                false -> true
            end;
        false -> nil
    end,
    case al_truthy(_XarT18Tmp716) of
        true ->
            Ok = _XarT18Tmp699,
            Ka = _XarT18Tmp702,
            NoBody = _XarT18Tmp705,
            Raw = _XarT18Tmp708,
            Fd = _XarT18Tmp711,
            Tmo = _XarT18Tmp714,
            Gate = _XarT18Tmp717,
            case (not al_truthy(Ok)) of
                true -> #{':streamed' => true, ':keep-alive' => nil, ':ok' => nil};
                false -> case (not (Gate =:= nil orelse Gate =:= [])) of
                    true -> WroteOk = tls_gate_call(
                        St,
                        case (al_truthy(NoBody) orelse al_truthy(Raw)) of
                            true -> "";
                            false -> "0\r\n\r\n"
                        end,
                        true
                    ),
                    #{':streamed' => true, ':keep-alive' => case al_truthy(WroteOk) of true -> Ka; false -> nil end, ':ok' => WroteOk};
                    false -> case (al_truthy(NoBody) orelse al_truthy(Raw)) of
                        true -> #{':streamed' => true, ':keep-alive' => Ka, ':ok' => true};
                        false -> WroteOk_1 = begin
                            _XarT18Tmp697_1 = acr_net:acr_tcp_write_opt(Fd, "0\r\n\r\n", Tmo),
                            case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                                true -> nil;
                                false ->
                                    Nw = _XarT18Tmp697_1,
                                    (Nw =:= 5)
                            end
                        end,
                        #{':streamed' => true, ':keep-alive' => case al_truthy(WroteOk_1) of true -> Ka; false -> nil end, ':ok' => WroteOk_1}
                    end
                end
            end;
        false -> erlang:error(match_failure)
    end.

%% Read path into a buffered HTTP response for HTTPS or fd-less requests, turning any read failure into 404.
% local
% !caps: (!fs-ro !try)
% -spec send_file_read_fallback(integer(), #{K => U}, boolean(), string()) -> httphandlerout().
send_file_read_fallback(Status, Hdrs, Closes, Path) ->
    Rd = al_try(fun() -> read_file(Path) end),
    HdrsTls = copy_str_headers(
        Hdrs,
        maps:keys(Hdrs),
        case al_truthy(Closes) of
            true -> #{"connection" => "close"};
            false -> #{}
        end
    ),
    case ((is_tuple(Rd) andalso element(1, Rd) =:= al_vec) andalso
        (al_at(Rd, 0) =:= ok) andalso
        is_list(al_at(Rd, 1))) of
        true -> acr_http_response(Status, HdrsTls, al_at(Rd, 1));
        false -> acr_http_text(404, "Not Found")
    end.

%% Zero-copy send-file path for plain TCP: writes headers and file bytes directly to fd.
% local
% !caps: (!io !fs-ro !actors)
% -spec send_file_zero_copy(integer(), string(), boolean(), integer(), integer(), #{K => U}, boolean(), string(), integer()) -> httphandlerout().
send_file_zero_copy(Fd, Method, ReqKa, Tmo, Status, Hdrs, Closes, Path, Size) ->
    Bodyless = case status_no_body_p(Status) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            (Method =:= "HEAD")
    end,
    Ka = case al_truthy(status_interim_p(Status)) of
        true -> nil;
        false -> ReqKa
    end,
    KaEff = case al_truthy(Ka) of true -> (not al_truthy(Closes)); false -> nil end,
    Ft = format_headers_tracked(
        Hdrs,
        maps:keys(Hdrs),
        [format_status_line(Status)],
        nil,
        nil,
        nil,
        nil,
        true,
        true
    ),
    H1 = al_at(Ft, 0),
    H2 = case al_truthy(status_no_body_p(Status)) of
        true -> H1;
        false -> al_cons(("content-length: " ++ al_str(Size) ++ "\r\n"), H1)
    end,
    H3 = al_cons(case al_truthy(KaEff) of
    true -> "connection: keep-alive\r\n";
    false -> "connection: close\r\n"
end, H2),
    Wire = bytes_concat(lists:reverse(al_cons("\r\n", H3))),
    BodyCnt = case al_truthy(Bodyless) of
        true -> 0;
        false -> Size
    end,
    case ((BodyCnt + al_len(Wire)) > 1152921504606846975) of
        true -> acr_http_text(500, "Internal Server Error");
        false ->
            _XarT18Tmp697 = acr_net:acr_net_sendfile_status(Fd, Wire, Path, 0, BodyCnt, Tmo),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> #{':streamed' => true, ':keep-alive' => nil, ':ok' => nil};
                false ->
                    Nw = _XarT18Tmp697,
                    case (Nw < 0) of
                        true -> acr_http_text(404, "Not Found");
                        false ->
                            Ok = (Nw =:= al_wrap((al_len(Wire) + BodyCnt))),
                            #{':streamed' => true, ':keep-alive' => case al_truthy(Ok) of true -> KaEff; false -> nil end, ':ok' => Ok}
                    end
            end
    end.

%% Serves regular file path as a complete response from inside a handler. Handler Content-Length,
%% Transfer-Encoding and Connection entries are normalized (one canonical Connection: close is emitted
%% if closing), on both transports. Over plain TCP (including HEAD/304) the runtime reopens path
%% non-blocking and validates regular-file mode & size before writing headers + zero-copy body; over
%% HTTPS the fallback catches open/read failures cleanly as 404. A missing, unreadable, or non-regular
%% path (directory, FIFO, socket, device) yields a 404 response; a size beyond the fixnum range yields 500.
% !caps: (!io !actors !fs-ro !try)
% -spec acr_http_send_file(httpsendfilereq(), integer(), #{K => U} | nil, string()) -> httphandlerout().
acr_http_send_file(Rq, Status0, Headers, Path) ->
    Status = valid_http_status(Status0),
    St = sys_stat(Path),
    Hdrs0 = case (Headers =:= nil orelse Headers =:= []) of
        true -> #{};
        false -> Headers
    end,
    Closes = headers_closes_conn_p(Hdrs0),
    Hdrs = strip_framing_loop(Hdrs0, maps:keys(Hdrs0)),
    case ((St =:= nil orelse St =:= []) orelse (not ((al_nth(2, St) band 61440) =:= 32768))) of
        true -> acr_http_text(404, "Not Found");
        false -> case (al_car(St) > 1152921504606846975) of
            true -> acr_http_text(500, "Internal Server Error");
            false -> _XarT18Tmp697 = Rq,
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':tls-conn', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':tls-conn', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case (al_truthy(_XarT18Tmp698) andalso al_truthy(_XarT18Tmp700)) of
                true -> send_file_read_fallback(Status, Hdrs, Closes, Path);
                false ->
                    _XarT18Tmp698_1 = is_map(_XarT18Tmp697),
                    _XarT18Tmp699_1 = case al_truthy(_XarT18Tmp698_1) of
                        true -> maps:get(':fd', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp700_1 = case al_truthy(_XarT18Tmp698_1) of
                        true ->
                            case (_XarT18Tmp699_1 =:= nil orelse _XarT18Tmp699_1 =:= false) of
                                true -> is_map_key(':fd', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698_1) of true -> _XarT18Tmp700_1; false -> nil end,
                    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
                        true -> maps:get(':method', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
                        true ->
                            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                                true -> is_map_key(':method', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
                    _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
                        true -> maps:get(':keep-alive', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
                        true ->
                            case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                                true -> is_map_key(':keep-alive', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of
                        true -> maps:get(':write-timeout-ms', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp708 = case al_truthy(_XarT18Tmp704) of
                        true ->
                            case (_XarT18Tmp707 =:= nil orelse _XarT18Tmp707 =:= false) of
                                true -> is_map_key(':write-timeout-ms', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    case al_truthy(_XarT18Tmp704) of
                        true ->
                            _XarT18Tmp709 = case al_truthy(_XarT18Tmp706) of
                                true -> _XarT18Tmp705;
                                false -> nil
                            end,
                            _XarT18Tmp710 = case al_truthy(_XarT18Tmp708) of
                                true -> _XarT18Tmp707;
                                false -> 15000
                            end,
                            Fd = _XarT18Tmp699_1,
                            Method = _XarT18Tmp702,
                            ReqKa = _XarT18Tmp709,
                            Tmo = _XarT18Tmp710,
                            send_file_zero_copy(Fd, Method, ReqKa, Tmo, Status, Hdrs, Closes, Path, al_car(St));
                        false -> send_file_read_fallback(Status, Hdrs, Closes, Path)
                    end
            end
        end
    end.

%% Checks whether route method matches request method ("*" matches any method).
% local
% -spec route_method_ok_p(string(), string()) -> boolean().
route_method_ok_p(RouteMethod, ReqMethod) ->
    ((RouteMethod =:= "*") orelse (RouteMethod =:= ReqMethod)).

make_route(Method, Path, Prefix, Handler) -> #route{method = Method, path = Path, prefix = Prefix, handler = Handler}.
route_p(X) -> is_record(X, route).
route_method(#route{method = Val}) -> Val.
route_with_method(Rec, Val) -> Rec#route{method = Val}.
route_path(#route{path = Val}) -> Val.
route_with_path(Rec, Val) -> Rec#route{path = Val}.
route_prefix(#route{prefix = Val}) -> Val.
route_with_prefix(Rec, Val) -> Rec#route{prefix = Val}.
route_handler(#route{handler = Val}) -> Val.
route_with_handler(Rec, Val) -> Rec#route{handler = Val}.

%% Builds an exact-path route for acr-http-router-typed ("*" as the method matches every method).
% !caps: !e
% -spec acr_http_route(string(), string(), fun((httpreq()) -> httphandlerout())) -> route().
acr_http_route(Method, Path, Handler) ->
    make_route(Method, Path, nil, Handler).

%% Builds a prefix route matching every request path that starts with path.
% !caps: !e
% -spec acr_http_route_prefix(string(), string(), fun((httpreq()) -> httphandlerout())) -> route().
acr_http_route_prefix(Method, Path, Handler) ->
    make_route(Method, Path, true, Handler).

%% Index exact routes once, retaining the first declaration for each method/path pair.
%% Two map levels avoid allocating a composite string at dispatch or conflating keys with spaces.
% local
% !caps: !e
% -spec index_routes(list(route()), integer(), exactroutes(), list(integer())) -> {exactroutes(), list(integer())}.
index_routes(Routes, Rank, Exact, Dynamic) ->
    case (Routes =:= nil orelse Routes =:= []) of
        true -> al_cons(Exact, lists:reverse(Dynamic));
        false ->
            R = al_car(Routes),
            Method = route_method(R),
            Path = route_path(R),
            case (al_truthy(route_prefix(R)) orelse (Method =:= "*")) of
                true -> index_routes(al_cdr(Routes), al_wrap((Rank + 1)), Exact, al_cons(Rank, Dynamic));
                false ->
                    Paths = begin
                        _XarT18Tmp697 = maps:get(Method, Exact, nil),
                        case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                            true -> #{};
                            false ->
                                Old = _XarT18Tmp697,
                                Old
                        end
                    end,
                    index_routes(
                        al_cdr(Routes),
                        al_wrap((Rank + 1)),
                        case maps:is_key(Path, Paths) of
                            true -> Exact;
                            false -> al_put(Exact, Method, al_put(Paths, Path, Rank))
                        end,
                        Dynamic
                    )
            end
    end.

%% Only prefix or wildcard routes declared before an exact match can override it. The dead-branch union hands the
%% request to the handler unchecked here (see RouteReq).
% local
% !caps: (!io !actors !e)
% -spec route_dispatch_loop(list(route()), list(integer()), routereq(), string(), string(), integer() | nil) -> httphandlerout().
route_dispatch_loop(Routes, Dynamic, Req, Method, Path, Exact) ->
    case ((Dynamic =:= nil orelse Dynamic =:= []) orelse
        ((not (Exact =:= nil orelse Exact =:= [])) andalso (al_car(Dynamic) >= Exact))) of
        true ->
            case (Exact =:= nil orelse Exact =:= []) of
                true -> acr_http_text(404, "Not Found");
                false ->
                    (route_handler(al_at(Routes, Exact)))(case (0 =:= 1) of
    true -> req;
    false -> Req
end)
            end;
        false ->
            R = al_at(Routes, al_car(Dynamic)),
            case (al_truthy(route_method_ok_p(route_method(R), Method)) andalso
                al_truthy(case al_truthy(route_prefix(R)) of
                    true -> starts_with_p(Path, route_path(R));
                    false -> (Path =:= route_path(R))
                end)) of
                true ->
                    (route_handler(R))(case (0 =:= 1) of
    true -> req;
    false -> Req
end);
                false -> route_dispatch_loop(Routes, al_cdr(Dynamic), Req, Method, Path, Exact)
            end
    end.

%% Builds a typed handler with constant-time exact lookup and declaration-order fallback. The closures declare no
%% result type: each branch returns a route handler's HttpHandlerOut or a 404 HttpResp, so the result needs no
%% second runtime check on every request, and they check only the RouteReq fields of the request.
% !caps: (!io !actors !e)
% -spec acr_http_router_typed(list(route())) -> fun((httpreq()) -> httphandlerout()).
acr_http_router_typed(Routes) ->
    case ((not (Routes =:= nil orelse Routes =:= [])) andalso
        al_null(al_cdr(Routes)) andalso
        (not al_truthy(route_prefix(al_car(Routes))))) of
        true ->
            R = al_car(Routes),
            Method = http_intern_method(route_method(R)),
            Path = route_path(R),
            Action = route_handler(R),
            AnyMethod = (Method =:= "*"),
            fun(Req) -> M = maps:get(':method', Req, nil),
                P = maps:get(':path', Req, nil),
                case ((al_truthy(AnyMethod) orelse (Method =:= M) orelse (Method =:= M)) andalso
                    ((Path =:= P) orelse (Path =:= P))) of
                    true ->
                        Action(case (0 =:= 1) of
    true -> req;
    false -> Req
end);
                    false -> acr_http_text(404, "Not Found")
                end end;
        false ->
            Table = index_routes(Routes, 0, #{}, nil),
            Exact = al_car(Table),
            Dynamic = al_cdr(Table),
            Entries = al_apply(vec, Routes),
            fun(Req_1) -> _XarT18Tmp697 = Req_1,
                _XarT18Tmp698 = is_map(_XarT18Tmp697),
                _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                    true -> maps:get(':method', _XarT18Tmp697, nil);
                    false -> nil
                end,
                _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                    true ->
                        case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                            true -> is_map_key(':method', _XarT18Tmp697);
                            false -> true
                        end;
                    false -> nil
                end,
                _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
                _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
                    true -> maps:get(':path', _XarT18Tmp697, nil);
                    false -> nil
                end,
                _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
                    true ->
                        case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                            true -> is_map_key(':path', _XarT18Tmp697);
                            false -> true
                        end;
                    false -> nil
                end,
                case (al_truthy(_XarT18Tmp701) andalso al_truthy(_XarT18Tmp703)) of
                    true ->
                        Method_1 = _XarT18Tmp699,
                        Path_1 = _XarT18Tmp702,
                        Hit = begin
                            _XarT18Tmp697_1 = maps:get(Method_1, Exact, nil),
                            case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                                true -> nil;
                                false ->
                                    ByPath = _XarT18Tmp697_1,
                                    maps:get(Path_1, ByPath, nil)
                            end
                        end,
                        route_dispatch_loop(Entries, Dynamic, Req_1, Method_1, Path_1, Hit);
                    false -> erlang:error(match_failure)
                end end
    end.

%% Keeps a legacy route's method/path typed: a non-string field can never match a request.
% local
% -spec route_field_str(A) -> string().
route_field_str(Field) ->
    case is_list(Field) of
        true -> al_str(Field);
        false -> ""
    end.

%% Coerce a runtime-checked map into HttpRespHeaders at the shallow container guard boundary.
% local
% -spec coerce_resp_hdrs(httprespheaders()) -> httprespheaders().
coerce_resp_hdrs(H) ->
    H.

%% Normalize any map returned by an untyped/legacy handler into HttpHandlerOut (defaulting missing
%% :headers to an empty map, dropping unknown extra keys, and ignoring a falsy :streamed nil).
% local
% -spec normalize_handler_map(#{atom() => V}) -> httphandlerout().
normalize_handler_map(Res) ->
    case (maps:is_key(':streamed', Res) andalso (not al_null(maps:get(':streamed', Res, nil)))) of
        true ->
            #{':streamed' => true, ':keep-alive' => (maps:is_key(':keep-alive', Res) andalso (not al_null(maps:get(':keep-alive', Res, nil)))), ':ok' => case maps:is_key(':ok', Res) of
    true -> (not al_null(maps:get(':ok', Res, nil)));
    false -> true
end};
        false ->
            S0 = case maps:is_key(':status', Res) of
                true -> maps:get(':status', Res, nil);
                false -> 200
            end,
            Status = case (al_truthy(fixnump(S0)) andalso (S0 >= 100) andalso (S0 =< 999)) of
                true -> S0;
                false -> 200
            end,
            H0 = case maps:is_key(':headers', Res) of
                true -> maps:get(':headers', Res, nil);
                false -> nil
            end,
            Hdrs = case is_map(H0) of
                true -> coerce_resp_hdrs(H0);
                false -> #{}
            end,
            B0 = case maps:is_key(':body', Res) of
                true -> maps:get(':body', Res, nil);
                false -> ""
            end,
            Body = case is_list(B0) of
                true -> B0;
                false -> ""
            end,
            #{':status' => Status, ':headers' => Hdrs, ':body' => Body}
    end.

%% True when a legacy handler's map already is a normalized buffered response: exactly the three fields
%% :status (a valid 3-digit fixnum), :headers (a map) and :body (a string), which normalize-handler-map copies unchanged.
% local
% -spec normalized_resp_p(#{atom() => V}) -> boolean().
normalized_resp_p(Res) ->
    St = maps:get(':status', Res, nil),
    case (al_len(Res) =:= 3) of
        true ->
            case al_truthy(fixnump(St)) of
                true ->
                    ((St >= 100) andalso
                        (St =< 999) andalso
                        is_map(maps:get(':headers', Res, nil)) andalso
                        is_list(maps:get(':body', Res, nil)));
                false -> nil
            end;
        false -> nil
    end.

%% Views a response map that normalized-resp-p accepted as an HttpResp; the parameter check proves the record.
% local
% -spec as_http_resp(httpresp()) -> httpresp().
as_http_resp(R) ->
    R.

%% Wrap an untyped legacy route handler in a closure whose return value is normalized to HttpHandlerOut.
% local
% !caps: !dyn
% -spec wrap_legacy_handler(H) -> fun((httpreq()) -> httphandlerout()).
wrap_legacy_handler(Handler) ->
    fun(Req) -> Out = (case (0 =:= 1) of
    true -> fn;
    false -> Handler
end)(case (0 =:= 1) of
    true -> req;
    false -> Req
end),
        Res = case (0 =:= 1) of
            true -> res;
            false -> Out
        end,
        case (not is_map(Res)) of
            true -> acr_http_text(500, "Invalid Handler Response");
            false -> case al_truthy(normalized_resp_p(Res)) of
                true -> Out;
                false -> normalize_handler_map(Res)
            end
        end end.

%% Converts one legacy (method path handler) or ('prefix method path handler) list into a Route,
%% normalizing a trailing-star pattern to a prefix match; nil for a malformed entry.
% local
% !caps: !dyn
% -spec legacy_route(R) -> legacyroute() | nil.
legacy_route(Route0) ->
    Route = case (0 =:= 1) of
        true -> route;
        false -> Route0
    end,
    case (not (is_list(Route) andalso Route =/= [])) of
        true -> nil;
        false -> case (al_car(Route) =:= prefix) of
            true -> make_route(
                route_field_str(al_nth(1, Route)),
                route_field_str(al_nth(2, Route)),
                true,
                wrap_legacy_handler(al_nth(3, Route))
            );
            false -> Pattern = route_field_str(al_nth(1, Route)),
            N = al_len(Pattern),
            case ((N > 0) andalso (al_at(Pattern, al_wrap((N - 1))) =:= 42)) of
                true ->
                    make_route(
                        route_field_str(al_nth(0, Route)),
                        al_sub(Pattern, 0, al_wrap((N - 1))),
                        true,
                        wrap_legacy_handler(al_nth(2, Route))
                    );
                false -> make_route(route_field_str(al_nth(0, Route)), Pattern, nil, wrap_legacy_handler(al_nth(2, Route)))
            end
        end
    end.

%% Builds the typed route table of a legacy route list, preserving declaration order and skipping malformed entries.
% local
% !caps: !dyn
% -spec legacy_routes(list(R), list(legacyroute())) -> list(legacyroute()).
legacy_routes(Routes, Acc) ->
    case (Routes =:= nil orelse Routes =:= []) of
        true -> lists:reverse(Acc);
        false ->
            Rt = legacy_route(al_car(Routes)),
            legacy_routes(
                al_cdr(Routes),
                case (Rt =:= nil orelse Rt =:= []) of
                    true -> Acc;
                    false -> al_cons(Rt, Acc)
                end
            )
    end.

%% Dispatches a single exact 4..8B legacy route with direct closure call and zero-tag-check 32-bit path compares.
% local
% !caps: !dyn
% -spec legacy_single_exact_4_8(string(), integer(), integer(), integer(), integer(), H) -> fun((httpreq()) -> httphandlerout()).
legacy_single_exact_4_8(Method, Plen, W0, Off1, W1, Handler) ->
    fun(Req) -> case (not is_map(Req)) of
            true -> acr_http_text(404, "Not Found");
            false ->
                M = maps:get(':method', Req, nil),
                P = maps:get(':path', Req, nil),
                case (((Method =:= M) orelse (Method =:= M)) andalso
                    is_list(P) andalso
                    (al_len(P) =:= Plen) andalso
                    (bytes_u32_at(P, 0) =:= W0) andalso
                    (bytes_u32_at(P, Off1) =:= W1)) of
                    true ->
                        Out = (case (0 =:= 1) of
    true -> fn;
    false -> Handler
end)(case (0 =:= 1) of
    true -> req;
    false -> Req
end),
                        Res = case (0 =:= 1) of
                            true -> res;
                            false -> Out
                        end,
                        case (not is_map(Res)) of
                            true -> acr_http_text(500, "Invalid Handler Response");
                            false -> case ((al_len(Res) =:= 3) andalso
                                al_truthy(begin
                                    St = maps:get(':status', Res, nil),
                                    case al_truthy(fixnump(St)) of true -> ((St >= 100) andalso (St =< 999)); false -> nil end
                                end) andalso
                                is_map(maps:get(':headers', Res, nil)) andalso
                                is_list(maps:get(':body', Res, nil))) of
                                true -> Out;
                                false -> normalize_handler_map(Res)
                            end
                        end;
                    false -> acr_http_text(404, "Not Found")
                end
        end end.

%% Dispatches a single exact legacy route in one fused closure: specializes exact-method 4..8B paths into a
%% typed-capture direct-call closure and keeps a compact fused closure for wildcard or non-4..8B paths.
% local
% !caps: !dyn
% -spec legacy_single_exact_router(string(), string(), H) -> fun((httpreq()) -> httphandlerout()).
legacy_single_exact_router(Method0, Path, Handler) ->
    Method = http_intern_method(Method0),
    AnyMethod = (Method =:= "*"),
    Plen = al_len(Path),
    case ((not al_truthy(AnyMethod)) andalso (Plen >= 4) andalso (Plen =< 8)) of
        true ->
            legacy_single_exact_4_8(
                Method,
                Plen,
                bytes_u32_at(Path, 0),
                al_wrap((Plen - 4)),
                bytes_u32_at(Path, al_wrap((Plen - 4))),
                Handler
            );
        false ->
            fun(Req) -> case (not is_map(Req)) of
                    true -> acr_http_text(404, "Not Found");
                    false ->
                        M = maps:get(':method', Req, nil),
                        P = maps:get(':path', Req, nil),
                        case ((al_truthy(AnyMethod) orelse (Method =:= M) orelse (Method =:= M)) andalso
                            is_list(P) andalso
                            ((Path =:= P) orelse (Path =:= P))) of
                            true ->
                                Out = (case (0 =:= 1) of
    true -> fn;
    false -> Handler
end)(case (0 =:= 1) of
    true -> req;
    false -> Req
end),
                                Res = case (0 =:= 1) of
                                    true -> res;
                                    false -> Out
                                end,
                                case (not is_map(Res)) of
                                    true -> acr_http_text(500, "Invalid Handler Response");
                                    false -> case al_truthy(normalized_resp_p(Res)) of
                                        true -> Out;
                                        false -> normalize_handler_map(Res)
                                    end
                                end;
                            false -> acr_http_text(404, "Not Found")
                        end
                end end
    end.

%% Builds an HTTP request handler closure dispatching exact and prefix routes with 404 fallback.
%% Legacy route lists carry untyped handlers, so their effects stay dynamic; acr-http-router-typed takes static tables.
% !caps: (!io !actors !dyn)
% -spec acr_http_router(list(R)) -> fun((httpreq()) -> httphandlerout()).
acr_http_router(Routes) ->
    case ((not (Routes =:= nil orelse Routes =:= [])) andalso al_null(al_cdr(Routes))) of
        true ->
            R0 = case (0 =:= 1) of
                true -> route;
                false -> al_car(Routes)
            end,
            case ((is_list(R0) andalso R0 =/= []) andalso (not (al_car(R0) =:= prefix))) of
                true ->
                    Pat = route_field_str(al_nth(1, R0)),
                    N = al_len(Pat),
                    case ((N > 0) andalso (al_at(Pat, al_wrap((N - 1))) =:= 42)) of
                        true -> acr_http_router_typed(legacy_routes(Routes, nil));
                        false -> legacy_single_exact_router(route_field_str(al_nth(0, R0)), Pat, al_nth(2, R0))
                    end;
                false -> acr_http_router_typed(legacy_routes(Routes, nil))
            end;
        false -> acr_http_router_typed(legacy_routes(Routes, nil))
    end.

%% Invokes the handler on every request, including cache hits, and reports whether to read again. The request
%% type q is the handler's own parameter type, so a request the parser just built reaches the handler without a
%% second record check here; the handler checks it as its own declaration demands.
% local
% !caps: (!io !actors !e)
% -spec serve_tcp_request(integer(), fun((Q) -> #{atom() => V}), Q, boolean(), boolean(), integer()) -> boolean().
serve_tcp_request(Fd, Handler, Req, Ka, HeadP, WrTmo) ->
    serve_response(Fd, Handler(Req), Ka, HeadP, WrTmo).

%% Writes one handler response and reports whether to read again.
%% An informational response ends the connection: it cannot be followed by another final response.
% local
% !caps: !io
% -spec serve_response(integer(), #{atom() => V}, boolean(), boolean(), integer()) -> boolean().
serve_response(Fd, Resp, Ka, HeadP, WrTmo) ->
    case (not is_map(Resp)) of
        true -> write_http_response(Fd, acr_http_text(500, "Invalid Handler Response"), nil, WrTmo, nil),
        nil;
        false -> case (maps:is_key(':streamed', Resp) andalso (not al_null(maps:get(':streamed', Resp, nil)))) of
            true -> case al_truthy(Ka) of
                true ->
                    (maps:is_key(':keep-alive', Resp) andalso (not al_null(maps:get(':keep-alive', Resp, nil))));
                false -> nil
            end;
            false -> S0 = case maps:is_key(':status', Resp) of
                true -> maps:get(':status', Resp, nil);
                false -> 200
            end,
            Status = case (al_truthy(fixnump(S0)) andalso (S0 >= 100) andalso (S0 =< 999)) of
                true -> S0;
                false -> 200
            end,
            Line = case (Status =:= 200) of
                true -> "HTTP/1.1 200 OK\r\n";
                false -> case (Status =:= 404) of
                    true -> "HTTP/1.1 404 Not Found\r\n";
                    false -> nil
                end
            end,
            H0 = case maps:is_key(':headers', Resp) of
                true -> maps:get(':headers', Resp, nil);
                false -> nil
            end,
            Hdrs = case is_map(H0) of
                true -> coerce_resp_hdrs(H0);
                false -> #{}
            end,
            TypeLine = case ((not (Line =:= nil orelse Line =:= [])) andalso (al_len(Hdrs) =:= 1)) of
                true -> canonical_content_type_line(maps:get("content-type", Hdrs, nil));
                false -> nil
            end,
            B0 = case maps:is_key(':body', Resp) of
                true -> maps:get(':body', Resp, nil);
                false -> ""
            end,
            Body = case is_list(B0) of
                true -> B0;
                false -> ""
            end,
            case ((not (TypeLine =:= nil orelse TypeLine =:= [])) andalso
                (not (Line =:= nil orelse Line =:= []))) of
                true ->
                    Conn = case al_truthy(Ka) of
                        true -> "connection: keep-alive\r\n\r\n";
                        false -> "connection: close\r\n\r\n"
                    end,
                    Wire = format_simple_response(
                        Line,
                        TypeLine,
                        Conn,
                        case al_truthy(HeadP) of
                            true -> "";
                            false -> Body
                        end,
                        al_len(Body),
                        nil
                    ),
                    case al_truthy(write_http_wire(Fd, Wire, WrTmo)) of true -> Ka; false -> nil end;
                false ->
                    Keep = case al_truthy(Ka) of
                        true ->
                            ((not al_truthy(status_interim_p(Status))) andalso (not al_truthy(hdrs_closes_conn_p(Hdrs))));
                        false -> nil
                    end,
                    case al_truthy(write_http_response_parts(Fd, Status, Hdrs, Body, Keep, WrTmo, HeadP)) of
                        true ->
                            Keep;
                        false -> nil
                    end
            end
        end
    end.

%% Start each connection with no response to reuse.
% local
% -spec empty_wire_cache() -> wirecache().
empty_wire_cache() ->
    al_vec([0, "", nil, "", 0, nil, nil, nil]).

%% Inspect a fresh response header map only when it is not the cached single-entry map.
% local
% -spec repeat_content_type(H, wirecache()) -> string() | nil.
repeat_content_type(Headers0, Cache) ->
    Headers = case (0 =:= 1) of
        true -> headers;
        false -> Headers0
    end,
    Ch = al_at(Cache, 6),
    case ((not (Ch =:= nil orelse Ch =:= [])) andalso (Headers =:= Ch)) of
        true -> al_at(Cache, 2);
        false -> case (is_map(Headers) andalso (al_len(Headers) =:= 1)) of
            true -> Ct = maps:get("content-type", Headers, nil),
            case is_list(Ct) of
                true -> Ct;
                false -> nil
            end;
            false -> nil
        end
    end.

%% Handle a response that missed the cached-response pointer hit in serve-keep-alive, conn-serve-exact, or conn-serve-memo.
% local
% !caps: !io
% -spec serve_keep_alive_miss(integer(), #{atom() => V}, boolean(), integer(), wirecache()) -> wirecache() | nil.
serve_keep_alive_miss(Fd, Resp, HeadP, WrTmo, Cache) ->
    case ((not is_map(Resp)) orelse (not al_null(maps:get(':streamed', Resp, nil)))) of
        true ->
            case al_truthy(serve_response(Fd, Resp, true, HeadP, WrTmo)) of
                true -> Cache;
                false -> nil
            end;
        false -> serve_fresh_keep_alive(Fd, Resp, HeadP, WrTmo, Cache)
    end.

%% Always run the handler. Reuse response framing when the handler returns the cached response object itself, or
%% when status, body and content-type objects match, and both requests agree on HEAD. Returns the next cache, or
%% nil to stop. Generic in the request type q for the reason given at serve-tcp-request; a missing field reads as
%% nil, so each is looked up once.
% local
% !caps: (!io !actors !e)
% -spec serve_keep_alive(integer(), fun((Q) -> #{atom() => V}), Q, boolean(), integer(), wirecache()) -> wirecache() | nil.
serve_keep_alive(Fd, Handler, Req, HeadP, WrTmo, Cache) ->
    Resp = Handler(Req),
    case ((Resp =:= al_at(Cache, 7)) andalso
        (not (Resp =:= nil orelse Resp =:= [])) andalso
        (HeadP =:= al_at(Cache, 5))) of
        true ->
            _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, al_at(Cache, 3), WrTmo),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> nil;
                false ->
                    Nw = _XarT18Tmp697,
                    case (Nw =:= al_at(Cache, 4)) of
                        true -> Cache;
                        false -> nil
                    end
            end;
        false -> serve_keep_alive_miss(Fd, Resp, HeadP, WrTmo, Cache)
    end.

%% serve-keep-alive for a buffered response map that is not the cached response object.
% local
% !caps: !io
% -spec serve_fresh_keep_alive(integer(), #{atom() => V}, boolean(), integer(), wirecache()) -> wirecache() | nil.
serve_fresh_keep_alive(Fd, Resp, HeadP, WrTmo, Cache) ->
    S0 = maps:get(':status', Resp, nil),
    Status = case (al_truthy(fixnump(S0)) andalso (S0 >= 100) andalso (S0 =< 999)) of
        true -> S0;
        false -> 200
    end,
    Hdrs0 = maps:get(':headers', Resp, nil),
    B0 = maps:get(':body', Resp, nil),
    Body0 = case is_list(B0) of
        true -> B0;
        false -> ""
    end,
    Ct = repeat_content_type(Hdrs0, Cache),
    case ((not (Ct =:= nil orelse Ct =:= [])) andalso
        (Status =:= al_at(Cache, 0)) andalso
        (Body0 =:= al_at(Cache, 1)) andalso
        (Ct =:= al_at(Cache, 2)) andalso
        (HeadP =:= al_at(Cache, 5))) of
        true ->
            _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, al_at(Cache, 3), WrTmo),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> nil;
                false ->
                    Nw = _XarT18Tmp697,
                    case (Nw =:= al_at(Cache, 4)) of
                        true -> Cache;
                        false -> nil
                    end
            end;
        false ->
            Line = case (Status =:= 200) of
                true -> "HTTP/1.1 200 OK\r\n";
                false -> case (Status =:= 404) of
                    true -> "HTTP/1.1 404 Not Found\r\n";
                    false -> nil
                end
            end,
            TypeLine = case ((not (Line =:= nil orelse Line =:= [])) andalso (not (Ct =:= nil orelse Ct =:= []))) of
                true -> canonical_content_type_line(Ct);
                false -> nil
            end,
            case ((not (Line =:= nil orelse Line =:= [])) andalso
                (not (TypeLine =:= nil orelse TypeLine =:= [])) andalso
                is_list(Ct)) of
                true -> Wire = format_simple_response(
                    Line,
                    TypeLine,
                    "connection: keep-alive\r\n\r\n",
                    case al_truthy(HeadP) of
                        true -> "";
                        false -> Body0
                    end,
                    al_len(Body0),
                    nil
                ),
                case al_truthy(write_http_wire(Fd, Wire, WrTmo)) of
                    true ->
                        al_vec([
                            case (Status =:= 200) of
                                true -> 200;
                                false -> 404
                            end,
                            Body0,
                            Ct,
                            Wire,
                            al_len(Wire),
                            HeadP,
                            case is_map(Hdrs0) of
                                true -> coerce_resp_hdrs(Hdrs0);
                                false -> nil
                            end,
                            case al_truthy(normalized_resp_p(Resp)) of
                                true ->
                                    as_http_resp(
                                        case (0 =:= 1) of
                                            true -> resp;
                                            false -> Resp
                                        end
                                    );
                                false -> nil
                            end
                        ]);
                    false -> nil
                end;
                false -> case al_truthy(serve_response(Fd, Resp, true, HeadP, WrTmo)) of
                    true -> Cache;
                    false -> nil
                end
            end
    end.

%% Inline 7-byte SWAR visible non-space ASCII test [33..126]: proves both RFC 9112 non-CTL and zero OWS in one check.
% local
% -spec vis_nosp_word7_p(integer()) -> boolean().
vis_nosp_word7_p(W) ->
    High = 36170086419038336,
    (((W band High) =:= 0) andalso
        ((al_wrap(((W bor High) - 9325100404908321)) band High) =:= High) andalso
        ((al_wrap((W + 282578800148737)) band High) =:= 0)).

%% Inline 7-byte SWAR visible ASCII test [32..126] (private to acr_http for closed-world inlining in memo-extract-slow).
% local
% -spec vis_word7_p(integer()) -> boolean().
vis_word7_p(W) ->
    High = 36170086419038336,
    (((W band High) =:= 0) andalso
        ((al_wrap(((W bor High) - 9042521604759584)) band High) =:= High) andalso
        ((al_wrap((W + 282578800148737)) band High) =:= 0)).

%% Serve the first single-header-delta request after try-delta-step succeeds, then enter the unpacked memo loop.
% local
% !caps: (!io !actors !e)
% -spec conn_serve_delta_enter(integer(), fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), string(), #{atom() => U}, httpheaders(), deltamemo(), boolean(), integer(), integer(), integer(), wirecache(), string(), integer(), R) -> atom().
conn_serve_delta_enter(Fd, Handler, Cfg, RemReqs, Nwire, Nreq, Nhdrs, Memo, HeadP, Want, RdTmo, WrTmo, Cache, Cwire, Cwlen, Cresp) ->
    Resp = Handler(case (0 =:= 1) of
    true -> req;
    false -> Nreq
end),
    Wlen = al_len(Nwire),
    Suflen = al_at(Memo, 3),
    Wel = al_wrap((Wlen - Suflen)),
    Wtail7 = case (Wel >= 7) of
        true -> bytes_u56_at(Nwire, al_wrap((Wel - 7)));
        false -> -1
    end,
    case ((not (Cresp =:= nil orelse Cresp =:= [])) andalso (Resp =:= Cresp)) of
        true ->
            _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, Cwire, WrTmo),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> done;
                false ->
                    Nw = _XarT18Tmp697,
                    case (Nw =:= Cwlen) of
                        true ->
                            conn_serve_memo(
                                Fd,
                                Handler,
                                Cfg,
                                al_wrap((RemReqs - 1)),
                                Nwire,
                                Wlen,
                                Wtail7,
                                Nreq,
                                Nhdrs,
                                al_at(Memo, 0),
                                al_at(Memo, 1),
                                al_at(Memo, 2),
                                Suflen,
                                al_at(Memo, 4),
                                HeadP,
                                Want,
                                RdTmo,
                                WrTmo,
                                Cache,
                                Cwire,
                                Cwlen,
                                Cresp
                            );
                        false -> done
                    end
            end;
        false ->
            _XarT18Tmp697_1 = serve_keep_alive_miss(Fd, Resp, HeadP, WrTmo, Cache),
            case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                true -> done;
                false ->
                    Nc = _XarT18Tmp697_1,
                    conn_serve_memo(
                        Fd,
                        Handler,
                        Cfg,
                        al_wrap((RemReqs - 1)),
                        Nwire,
                        Wlen,
                        Wtail7,
                        Nreq,
                        Nhdrs,
                        al_at(Memo, 0),
                        al_at(Memo, 1),
                        al_at(Memo, 2),
                        Suflen,
                        al_at(Memo, 4),
                        HeadP,
                        Want,
                        RdTmo,
                        WrTmo,
                        Nc,
                        al_at(Nc, 3),
                        al_at(Nc, 4),
                        case (HeadP =:= al_at(Nc, 5)) of
                            true -> al_at(Nc, 7);
                            false -> nil
                        end
                    )
            end
    end.

%% Cold fallback for conn-serve-memo when the inline 7-byte SWAR fast path sees OWS, obs-text, long values or CTLs.
% local
% -spec memo_extract_slow(string(), integer(), integer()) -> string() | nil.
memo_extract_slow(Chunk, Vlo0, Nel) ->
    Vl = al_wrap((Nel - Vlo0)),
    case (not al_truthy(case (Vl =< 0) of
        true -> true;
        false -> case ((Vl >= 8) andalso (Vl =< 14)) of
            true -> case (al_truthy(vis_word7_p(bytes_u56_at(Chunk, Vlo0))) andalso
                al_truthy(vis_word7_p(bytes_u56_at(Chunk, al_wrap((Nel - 7)))))) of
                true -> true;
                false -> http_no_ctl_p(Chunk, Vlo0, Nel)
            end;
            false -> case ((Vl =< 7) andalso
                (Nel >= 7) andalso
                al_truthy(vis_word7_p(bytes_u56_at(Chunk, al_wrap((Nel - 7)))))) of
                true -> true;
                false -> http_no_ctl_p(Chunk, Vlo0, Nel)
            end
        end
    end)) of
        true -> nil;
        false ->
            V1 = al_wrap((Vlo0 + 1)),
            Vlo = case ((Vlo0 < Nel) andalso (al_at(Chunk, Vlo0) =< 32)) of
                true ->
                    case ((al_at(Chunk, Vlo0) =:= 32) andalso (V1 < Nel) andalso (al_at(Chunk, V1) > 32)) of
                        true -> V1;
                        false -> http_trim_left(Chunk, Vlo0, Nel)
                    end;
                false -> Vlo0
            end,
            Vhi = case ((Nel > Vlo) andalso (al_at(Chunk, al_wrap((Nel - 1))) =< 32)) of
                true -> http_trim_right(Chunk, Vlo, Nel);
                false -> Nel
            end,
            case (Vlo < Vhi) of
                true -> al_sub(Chunk, Vlo, Vhi);
                false -> ""
            end
    end.

%% Unpacked direct keep-alive loop for single-header-delta GET/HEAD requests; runs handlers outside any arena so
%% large FBIP vectors keep in-place updates and fresh dynamic responses never trigger old-gen arena evacuation.
% local
% !caps: (!io !actors !e)
% -spec conn_serve_memo(integer(), fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), string(), integer(), integer(), #{atom() => U}, httpheaders(), string(), string(), integer(), integer(), string(), boolean(), integer(), integer(), integer(), wirecache(), string(), integer(), R) -> atom().
conn_serve_memo(Fd, Handler, Cfg, RemReqs, Wire, Wlen, Wtail7, Req, Hdrs, Pre, Suf, Vlo0, Suflen, Key, HeadP, Want, RdTmo, WrTmo, Cache, Cwire, Cwlen, Cresp) ->
    Chunk = a___acr_rt_tcp_read(Fd, Want, RdTmo),
    case (not is_list(Chunk)) of
        true -> timeout;
        false ->
            Cn = al_len(Chunk),
            Nel = al_wrap((Cn - Suflen)),
            case (Cn =:= 0) of
                true -> eof;
                false -> case (RemReqs =< 1) of
                    true -> conn_serve_loop(
                        Fd,
                        Chunk,
                        0,
                        Handler,
                        Cfg,
                        RemReqs,
                        Cache,
                        make_prev_req(
                            case (0 =:= 1) of
                                true -> req;
                                false -> Req
                            end,
                            Wire
                        )
                    );
                    false -> case ((Cn > 256) orelse
                        (Nel < Vlo0) orelse
                        (not al_truthy(string_eq_at(Chunk, Nel, Suf))) orelse
                        (not al_truthy(string_eq_at(Chunk, 0, Pre)))) of
                        true -> {values, St, Nreq, Nhdrs, Nmemo} = try_delta_step(Chunk, Wire, Req, Hdrs, Key),
                        case ((St =:= 2) andalso (not (Nmemo =:= nil orelse Nmemo =:= []))) of
                            true ->
                                conn_serve_delta_enter(
                                    Fd,
                                    Handler,
                                    Cfg,
                                    RemReqs,
                                    Chunk,
                                    Nreq,
                                    Nhdrs,
                                    Nmemo,
                                    HeadP,
                                    Want,
                                    RdTmo,
                                    WrTmo,
                                    Cache,
                                    Cwire,
                                    Cwlen,
                                    Cresp
                                );
                            false ->
                                conn_serve_loop(
                                    Fd,
                                    Chunk,
                                    0,
                                    Handler,
                                    Cfg,
                                    RemReqs,
                                    Cache,
                                    make_prev_req(
                                        case (0 =:= 1) of
                                            true -> req;
                                            false -> Req
                                        end,
                                        Wire
                                    )
                                )
                        end;
                        false -> HasT7 = (Nel >= 7),
                        Tail7 = case al_truthy(HasT7) of
                            true -> bytes_u56_at(Chunk, al_wrap((Nel - 7)));
                            false -> -1
                        end,
                        SameVal = case (Cn =:= Wlen) of
                            true ->
                                case (Vlo0 =:= Nel) of
                                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                    _ ->
                                        case al_truthy(case (al_truthy(HasT7) andalso (Wtail7 >= 0)) of
                                            true -> (Tail7 =:= Wtail7);
                                            false -> (al_at(Chunk, al_wrap((Nel - 1))) =:= al_at(Wire, al_wrap((Nel - 1))))
                                        end) of
                                            true ->
                                                (http_common_prefix_len(Chunk, Wire, Vlo0, Nel) =:= Nel);
                                            false -> nil
                                        end
                                end;
                            false -> nil
                        end,
                        case al_truthy(SameVal) of
                            true ->
                                Resp = Handler(case (0 =:= 1) of
    true -> req;
    false -> Req
end),
                                case ((not (Cresp =:= nil orelse Cresp =:= [])) andalso (Resp =:= Cresp)) of
                                    true ->
                                        _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, Cwire, WrTmo),
                                        case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                                            true -> done;
                                            false ->
                                                Nw = _XarT18Tmp697,
                                                case (Nw =:= Cwlen) of
                                                    true ->
                                                        conn_serve_memo(
                                                            Fd,
                                                            Handler,
                                                            Cfg,
                                                            al_wrap((RemReqs - 1)),
                                                            Wire,
                                                            Wlen,
                                                            Wtail7,
                                                            Req,
                                                            Hdrs,
                                                            Pre,
                                                            Suf,
                                                            Vlo0,
                                                            Suflen,
                                                            Key,
                                                            HeadP,
                                                            Want,
                                                            RdTmo,
                                                            WrTmo,
                                                            Cache,
                                                            Cwire,
                                                            Cwlen,
                                                            Cresp
                                                        );
                                                    false -> done
                                                end
                                        end;
                                    false ->
                                        _XarT18Tmp697_1 = serve_keep_alive_miss(Fd, Resp, HeadP, WrTmo, Cache),
                                        case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                                            true -> done;
                                            false ->
                                                Nc = _XarT18Tmp697_1,
                                                conn_serve_memo(
                                                    Fd,
                                                    Handler,
                                                    Cfg,
                                                    al_wrap((RemReqs - 1)),
                                                    Wire,
                                                    Wlen,
                                                    Wtail7,
                                                    Req,
                                                    Hdrs,
                                                    Pre,
                                                    Suf,
                                                    Vlo0,
                                                    Suflen,
                                                    Key,
                                                    HeadP,
                                                    Want,
                                                    RdTmo,
                                                    WrTmo,
                                                    Nc,
                                                    al_at(Nc, 3),
                                                    al_at(Nc, 4),
                                                    case (HeadP =:= al_at(Nc, 5)) of
                                                        true -> al_at(Nc, 7);
                                                        false -> nil
                                                    end
                                                )
                                        end
                                end;
                            false ->
                                Vl = al_wrap((Nel - Vlo0)),
                                Val = case ((Vl >= 8) andalso
                                    (Vl =< 14) andalso
                                    al_truthy(HasT7) andalso
                                    al_truthy(vis_nosp_word7_p(bytes_u56_at(Chunk, Vlo0))) andalso
                                    al_truthy(vis_nosp_word7_p(Tail7))) of
                                    true -> al_sub(Chunk, Vlo0, Nel);
                                    false -> case ((Vl > 0) andalso (Vl =< 7) andalso al_truthy(HasT7) andalso al_truthy(vis_nosp_word7_p(Tail7))) of
                                        true -> al_sub(Chunk, Vlo0, Nel);
                                        false -> memo_extract_slow(Chunk, Vlo0, Nel)
                                    end
                                end,
                                case (Val =:= nil orelse Val =:= []) of
                                    true ->
                                        {values, St_1, Nreq_1, Nhdrs_1, Nmemo_1} = try_delta_step(Chunk, Wire, Req, Hdrs, Key),
                                        case ((St_1 =:= 2) andalso (not (Nmemo_1 =:= nil orelse Nmemo_1 =:= []))) of
                                            true ->
                                                conn_serve_delta_enter(
                                                    Fd,
                                                    Handler,
                                                    Cfg,
                                                    RemReqs,
                                                    Chunk,
                                                    Nreq_1,
                                                    Nhdrs_1,
                                                    Nmemo_1,
                                                    HeadP,
                                                    Want,
                                                    RdTmo,
                                                    WrTmo,
                                                    Cache,
                                                    Cwire,
                                                    Cwlen,
                                                    Cresp
                                                );
                                            false ->
                                                conn_serve_loop(
                                                    Fd,
                                                    Chunk,
                                                    0,
                                                    Handler,
                                                    Cfg,
                                                    RemReqs,
                                                    Cache,
                                                    make_prev_req(
                                                        case (0 =:= 1) of
                                                            true -> req;
                                                            false -> Req
                                                        end,
                                                        Wire
                                                    )
                                                )
                                        end;
                                    false ->
                                        Nhdrs_2 = maps:put(Key, Val, Hdrs),
                                        Nreq_2 = maps:put(':headers', case (0 =:= 1) of
    true -> maps:get(':headers', Req, nil);
    false -> Nhdrs_2
end, Req),
                                        Resp_1 = Handler(case (0 =:= 1) of
    true -> req;
    false -> Nreq_2
end),
                                        case ((not (Cresp =:= nil orelse Cresp =:= [])) andalso (Resp_1 =:= Cresp)) of
                                            true ->
                                                _XarT18Tmp697_2 = a___acr_rt_tcp_write(Fd, Cwire, WrTmo),
                                                case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                                                    true -> done;
                                                    false ->
                                                        Nw_1 = _XarT18Tmp697_2,
                                                        case (Nw_1 =:= Cwlen) of
                                                            true ->
                                                                conn_serve_memo(
                                                                    Fd,
                                                                    Handler,
                                                                    Cfg,
                                                                    al_wrap((RemReqs - 1)),
                                                                    Wire,
                                                                    Wlen,
                                                                    Wtail7,
                                                                    Req,
                                                                    Hdrs,
                                                                    Pre,
                                                                    Suf,
                                                                    Vlo0,
                                                                    Suflen,
                                                                    Key,
                                                                    HeadP,
                                                                    Want,
                                                                    RdTmo,
                                                                    WrTmo,
                                                                    Cache,
                                                                    Cwire,
                                                                    Cwlen,
                                                                    Cresp
                                                                );
                                                            false -> done
                                                        end
                                                end;
                                            false ->
                                                _XarT18Tmp697_3 = serve_keep_alive_miss(Fd, Resp_1, HeadP, WrTmo, Cache),
                                                case (_XarT18Tmp697_3 =:= nil orelse _XarT18Tmp697_3 =:= false) of
                                                    true -> done;
                                                    false ->
                                                        Nc_1 = _XarT18Tmp697_3,
                                                        conn_serve_memo(
                                                            Fd,
                                                            Handler,
                                                            Cfg,
                                                            al_wrap((RemReqs - 1)),
                                                            Wire,
                                                            Wlen,
                                                            Wtail7,
                                                            Req,
                                                            Hdrs,
                                                            Pre,
                                                            Suf,
                                                            Vlo0,
                                                            Suflen,
                                                            Key,
                                                            HeadP,
                                                            Want,
                                                            RdTmo,
                                                            WrTmo,
                                                            Nc_1,
                                                            al_at(Nc_1, 3),
                                                            al_at(Nc_1, 4),
                                                            case (HeadP =:= al_at(Nc_1, 5)) of
                                                                true -> al_at(Nc_1, 7);
                                                                false -> nil
                                                            end
                                                        )
                                                end
                                        end
                                end
                        end
                    end
                end
            end
    end.

%% Direct keep-alive loop for byte-identical GET/HEAD requests; promotes to conn-serve-memo on a single non-framing
%% header delta, or falls back to conn-serve-loop on any other frame without opening an arena around user handlers.
% local
% !caps: (!io !actors !e)
% -spec conn_serve_exact(integer(), fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), string(), integer(), #{atom() => U}, httpheaders(), boolean(), integer(), integer(), integer(), wirecache(), string(), integer(), R) -> atom().
conn_serve_exact(Fd, Handler, Cfg, RemReqs, Wire, Wlen, Req, Hdrs, HeadP, Want, RdTmo, WrTmo, Cache, Cwire, Cwlen, Cresp) ->
    Chunk = a___acr_rt_tcp_read(Fd, Want, RdTmo),
    case (not is_list(Chunk)) of
        true -> timeout;
        false ->
            Cn = al_len(Chunk),
            case (Cn =:= 0) of
                true -> eof;
                false -> case (RemReqs =< 1) of
                    true -> conn_serve_loop(
                        Fd,
                        Chunk,
                        0,
                        Handler,
                        Cfg,
                        RemReqs,
                        Cache,
                        make_prev_req(
                            case (0 =:= 1) of
                                true -> req;
                                false -> Req
                            end,
                            Wire
                        )
                    );
                    false -> case ((not (Cn =:= Wlen)) orelse (not al_truthy(string_eq_at(Chunk, 0, Wire)))) of
                        true -> {values, St, Nreq, Nhdrs, Nmemo} = try_delta_step(Chunk, Wire, Req, Hdrs, ""),
                        case ((St =:= 2) andalso (not (Nmemo =:= nil orelse Nmemo =:= []))) of
                            true ->
                                conn_serve_delta_enter(
                                    Fd,
                                    Handler,
                                    Cfg,
                                    RemReqs,
                                    Chunk,
                                    Nreq,
                                    Nhdrs,
                                    Nmemo,
                                    HeadP,
                                    Want,
                                    RdTmo,
                                    WrTmo,
                                    Cache,
                                    Cwire,
                                    Cwlen,
                                    Cresp
                                );
                            false ->
                                conn_serve_loop(
                                    Fd,
                                    Chunk,
                                    0,
                                    Handler,
                                    Cfg,
                                    RemReqs,
                                    Cache,
                                    make_prev_req(
                                        case (0 =:= 1) of
                                            true -> req;
                                            false -> Req
                                        end,
                                        Wire
                                    )
                                )
                        end;
                        false -> Resp = Handler(case (0 =:= 1) of
    true -> req;
    false -> Req
end),
                        case ((not (Cresp =:= nil orelse Cresp =:= [])) andalso (Resp =:= Cresp)) of
                            true ->
                                _XarT18Tmp697 = a___acr_rt_tcp_write(Fd, Cwire, WrTmo),
                                case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                                    true -> done;
                                    false ->
                                        Nw = _XarT18Tmp697,
                                        case (Nw =:= Cwlen) of
                                            true ->
                                                conn_serve_exact(
                                                    Fd,
                                                    Handler,
                                                    Cfg,
                                                    al_wrap((RemReqs - 1)),
                                                    Wire,
                                                    Wlen,
                                                    Req,
                                                    Hdrs,
                                                    HeadP,
                                                    Want,
                                                    RdTmo,
                                                    WrTmo,
                                                    Cache,
                                                    Cwire,
                                                    Cwlen,
                                                    Cresp
                                                );
                                            false -> done
                                        end
                                end;
                            false ->
                                _XarT18Tmp697_1 = serve_keep_alive_miss(Fd, Resp, HeadP, WrTmo, Cache),
                                case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                                    true -> done;
                                    false ->
                                        Nc = _XarT18Tmp697_1,
                                        conn_serve_exact(
                                            Fd,
                                            Handler,
                                            Cfg,
                                            al_wrap((RemReqs - 1)),
                                            Wire,
                                            Wlen,
                                            Req,
                                            Hdrs,
                                            HeadP,
                                            Want,
                                            RdTmo,
                                            WrTmo,
                                            Nc,
                                            al_at(Nc, 3),
                                            al_at(Nc, 4),
                                            case (HeadP =:= al_at(Nc, 5)) of
                                                true -> al_at(Nc, 7);
                                                false -> nil
                                            end
                                        )
                                end
                        end
                    end
                end
            end
    end.

%% Serves sequential requests, retaining an unread pipeline suffix via its cursor. prev is the previous parse
%% on the connection, the template of the next request record (no-prev-req before the first).
% local
% !caps: (!io !actors !e)
% -spec conn_serve_loop(integer(), string(), integer(), fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), wirecache(), tcpreq()) -> atom().
conn_serve_loop(Fd, Buf, Start, Handler, Cfg, RemReqs, Cache, Prev) ->
    case (RemReqs =< 0) of
        true -> 'max-requests';
        false ->
            _XarT18Tmp697 = Cfg,
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':read-timeout-ms', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':read-timeout-ms', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
            _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
                true -> maps:get(':write-timeout-ms', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
                true ->
                    case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                        true -> is_map_key(':write-timeout-ms', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
            _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
                true -> maps:get(':max-header-bytes', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
                true ->
                    case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                        true -> is_map_key(':max-header-bytes', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
            _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
                true -> maps:get(':max-body-bytes', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
                true ->
                    case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                        true -> is_map_key(':max-body-bytes', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case (al_truthy(_XarT18Tmp707) andalso al_truthy(_XarT18Tmp709)) of
                true ->
                    RdTmo = _XarT18Tmp699,
                    WrTmo = _XarT18Tmp702,
                    MaxHdr = _XarT18Tmp705,
                    MaxBody = _XarT18Tmp708,
                    Rr = read_http_request_from(Fd, Buf, Start, RdTmo, MaxHdr, MaxBody, WrTmo, Prev),
                    Req0 = al_at(Rr, 2),
                    case ((not (al_at(Rr, 0) =:= ok)) orelse (Req0 =:= nil orelse Req0 =:= [])) of
                        true ->
                            Tag = al_at(Rr, 0),
                            case (Tag =:= 'too-large') of
                                true -> write_http_response(Fd, acr_http_text(431, "Request Header Fields Too Large"), nil, WrTmo, nil);
                                false -> case (Tag =:= 'body-too-large') of
                                    true -> write_http_response(Fd, acr_http_text(413, "Content Too Large"), nil, WrTmo, nil);
                                    false -> case (Tag =:= 'bad-request') of
                                        true -> write_http_response(Fd, acr_http_text(400, "Bad Request"), nil, WrTmo, nil);
                                        false -> nil
                                    end
                                end
                            end,
                            Tag;
                        false ->
                            _XarT18Tmp697_1 = Req0,
                            _XarT18Tmp698_1 = is_map(_XarT18Tmp697_1),
                            _XarT18Tmp699_1 = case al_truthy(_XarT18Tmp698_1) of
                                true -> maps:get(':keep-alive', _XarT18Tmp697_1, nil);
                                false -> nil
                            end,
                            _XarT18Tmp700_1 = case al_truthy(_XarT18Tmp698_1) of
                                true ->
                                    case (_XarT18Tmp699_1 =:= nil orelse _XarT18Tmp699_1 =:= false) of
                                        true -> is_map_key(':keep-alive', _XarT18Tmp697_1);
                                        false -> true
                                    end;
                                false -> nil
                            end,
                            _XarT18Tmp701_1 = case al_truthy(_XarT18Tmp698_1) of true -> _XarT18Tmp700_1; false -> nil end,
                            _XarT18Tmp702_1 = case al_truthy(_XarT18Tmp701_1) of
                                true -> maps:get(':method', _XarT18Tmp697_1, nil);
                                false -> nil
                            end,
                            _XarT18Tmp703_1 = case al_truthy(_XarT18Tmp701_1) of
                                true ->
                                    case (_XarT18Tmp702_1 =:= nil orelse _XarT18Tmp702_1 =:= false) of
                                        true -> is_map_key(':method', _XarT18Tmp697_1);
                                        false -> true
                                    end;
                                false -> nil
                            end,
                            _XarT18Tmp704_1 = case al_truthy(_XarT18Tmp701_1) of true -> _XarT18Tmp703_1; false -> nil end,
                            _XarT18Tmp705_1 = case al_truthy(_XarT18Tmp704_1) of
                                true -> maps:get(':headers', _XarT18Tmp697_1, nil);
                                false -> nil
                            end,
                            _XarT18Tmp706_1 = case al_truthy(_XarT18Tmp704_1) of
                                true ->
                                    case (_XarT18Tmp705_1 =:= nil orelse _XarT18Tmp705_1 =:= false) of
                                        true -> is_map_key(':headers', _XarT18Tmp697_1);
                                        false -> true
                                    end;
                                false -> nil
                            end,
                            case (al_truthy(_XarT18Tmp704_1) andalso al_truthy(_XarT18Tmp706_1)) of
                                true ->
                                    ReqKa = _XarT18Tmp699_1,
                                    Method = _XarT18Tmp702_1,
                                    Hdrs = _XarT18Tmp705_1,
                                    NextBuf = al_at(Rr, 3),
                                    NextStart = al_at(Rr, 4),
                                    Ka = case al_truthy(ReqKa) of true -> (RemReqs > 1); false -> nil end,
                                    Req = case (ReqKa =:= Ka) of
                                        true -> Req0;
                                        false -> maps:put(':keep-alive', Ka, Req0)
                                    end,
                                    HeadP = (Method =:= "HEAD"),
                                    case (not al_truthy(Ka)) of
                                        true ->
                                            serve_tcp_request(Fd, Handler, Req, nil, HeadP, WrTmo),
                                            done;
                                        false ->
                                            _XarT18Tmp697_2 = serve_keep_alive(Fd, Handler, Req, HeadP, WrTmo, Cache),
                                            case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                                                true -> done;
                                                false ->
                                                    Next = _XarT18Tmp697_2,
                                                    case al_truthy(al_at(Rr, 5)) of
                                                        true ->
                                                            Lim = al_wrap((MaxHdr + 4)),
                                                            conn_serve_exact(
                                                                Fd,
                                                                Handler,
                                                                Cfg,
                                                                al_wrap((RemReqs - 1)),
                                                                NextBuf,
                                                                al_len(NextBuf),
                                                                Req,
                                                                Hdrs,
                                                                HeadP,
                                                                case (Lim < 4096) of
                                                                    true -> Lim;
                                                                    false -> 4096
                                                                end,
                                                                RdTmo,
                                                                WrTmo,
                                                                Next,
                                                                al_at(Next, 3),
                                                                al_at(Next, 4),
                                                                case (HeadP =:= al_at(Next, 5)) of
                                                                    true -> al_at(Next, 7);
                                                                    false -> nil
                                                                end
                                                            );
                                                        false -> conn_serve_loop(Fd, NextBuf, NextStart, Handler, Cfg, al_wrap((RemReqs - 1)), Next, Rr)
                                                    end
                                            end
                                    end;
                                false -> erlang:error(match_failure)
                            end
                    end;
                false -> erlang:error(match_failure)
            end
    end.

%% RFC 9112 9.6: closing a socket that still holds unread input makes the kernel reset the connection, which drops
%% response bytes still queued for the client. Wait up to first-ms for input (0 only takes what is pending); once
%% some arrives, discard input until the client closes or goes quiet for 100 ms (1 s at most) so the caller's close
%% is graceful. Returns nil only when that budget ran out.
% local
% !caps: !io
% -spec linger_drain(integer(), integer()) -> boolean().
linger_drain(Fd, FirstMs) ->
    First = acr_net:acr_tcp_read_opt(Fd, 65536, FirstMs),
    case ((First =:= nil orelse First =:= []) orelse (al_len(First) =:= 0)) of
        true -> true;
        false -> linger_drain_loop(Fd, al_wrap((sys_time_ns() + 1000000000)))
    end.

%% Discard input in 64 KiB reads until EOF, an error, a 100 ms lull or deadline-ns.
% local
% !caps: !io
% -spec linger_drain_loop(integer(), integer()) -> boolean().
linger_drain_loop(Fd, DeadlineNs) ->
    LeftMs = al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000)),
    case (LeftMs =< 0) of
        true -> nil;
        false ->
            Chunk = acr_net:acr_tcp_read_opt(
                Fd,
                65536,
                case (LeftMs < 100) of
                    true -> LeftMs;
                    false -> 100
                end
            ),
            case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
                true -> true;
                false -> linger_drain_loop(Fd, DeadlineNs)
            end
    end.

%% Per-connection green actor: serves requests, closes fd cleanly (lingering briefly on early error rejections
%% per RFC 9112 9.6 so in-flight client writes do not provoke a TCP RST that drops the 400/413/431 response),
%% and notifies reaper before exiting.
% local
% !caps: (!io !actors !e)
% -spec conn_actor(integer(), fun((httpreq()) -> #{atom() => V}), httpcfg(), pid()) -> atom().
conn_actor(Fd, Handler, Cfg, Reaper) ->
    begin
        Tag = conn_serve_loop(
            Fd,
            "",
            0,
            Handler,
            Cfg,
            maps:get(':max-keep-alive-requests', Cfg, nil),
            empty_wire_cache(),
            no_prev_req()
        ),
        case ((Tag =:= eof) orelse (Tag =:= 'eof-partial')) of
            true -> nil;
            false -> case ((Tag =:= 'too-large') orelse (Tag =:= 'body-too-large') orelse (Tag =:= 'bad-request')) of
                true -> linger_drain(Fd, 20);
                false -> linger_drain(Fd, 0)
            end
        end
    end,
    acr_net:acr_tcp_close(Fd),
    (Reaper ! [closed | [self()]]),
    ok.

%% Close every active connection socket (when fd >= 0) and forcefully kill its actor during server shutdown.
% local
% !caps: (!io !actors)
% -spec reaper_kill_all(#{pid() => integer()}, list(pid())) -> boolean().
reaper_kill_all(Active, Pids) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> true;
        false ->
            Cpid = al_car(Pids),
            Cfd = maps:get(Cpid, Active, nil),
            case (Cfd >= 0) of
                true -> acr_net:acr_tcp_close(Cfd);
                false -> nil
            end,
            acr_supervisor:exit_actor(Cpid, kill),
            reaper_kill_all(Active, al_cdr(Pids))
    end.

%% Wait for 'down from every killed plain-HTTP connection actor (or deadline), closing any late accepted sockets.
% local
% !caps: (!io !actors)
% -spec reaper_await_downs(#{pid() => integer()}, integer()) -> boolean().
reaper_await_downs(Active, DeadlineNs) ->
    case (al_len(Active) =:= 0) of
        true -> true;
        false ->
            RemMs = al_div((DeadlineNs - sys_time_ns()), 1000000),
            case (RemMs =< 0) of
                true -> nil;
                false ->
                    _XarT18Tmp697 = receive AlMsg_1 -> AlMsg_1 after RemMs -> nil end,
                    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                        true -> nil;
                        false ->
                            Got = _XarT18Tmp697,
                            Msg = al_cdr(Got),
                            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                                true -> Cpid = al_nth(1, Msg),
                                reaper_await_downs(
                                    case (is_pid(Cpid) andalso maps:is_key(Cpid, Active)) of
                                        true -> maps:remove(Cpid, Active);
                                        false -> Active
                                    end,
                                    DeadlineNs
                                );
                                false -> case (is_number(Msg) andalso (not is_float(Msg))) of
                                    true -> acr_net:acr_tcp_close(Msg),
                                    reaper_await_downs(Active, DeadlineNs);
                                    false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= accept)) of
                                        true -> acr_net:acr_tcp_close(al_nth(1, Msg)),
                                        reaper_await_downs(Active, DeadlineNs);
                                        false -> reaper_await_downs(Active, DeadlineNs)
                                    end
                                end
                            end
                    end
            end
    end.

%% Ends a reaper drain: in their original order, every request set aside while draining is re-queued, except
%% that a concurrent stop's own drain request is answered at once (this drain has just covered it).
% local
% !caps: !actors
% -spec reaper_drain_finish(list(H)) -> boolean().
reaper_drain_finish(Held) ->
    case (Held =:= nil orelse Held =:= []) of
        true -> true;
        false ->
            Msg = case (0 =:= 1) of
                true -> held;
                false -> al_car(Held)
            end,
            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= drain)) of
                true -> (al_nth(2, Msg) ! ['reaper-drained', self()]);
                false -> (self() ! Msg)
            end,
            reaper_drain_finish(al_cdr(Held))
    end.

%% Stop-time drain of a plain or HTTPS reaper (acr-http-stop): until pending distinct acceptors have reported
%% 'drained (each after handing over its last accepted fd; acked lists them, so a repeated report never counts
%% twice) or deadline-ns passes, every accepted socket still arriving is closed instead of served, and connection
%% exits are tracked as usual. Other requests are set aside for reaper-drain-finish.
%% Returns the updated active map.
% local
% !caps: (!io !actors)
% -spec reaper_drain(#{pid() => integer()}, integer(), list(A), integer(), list(H)) -> #{pid() => integer()}.
reaper_drain(Active, Pending, Acked, DeadlineNs, Held) ->
    RemMs = al_div((DeadlineNs - sys_time_ns()), 1000000),
    case ((Pending =< 0) orelse (RemMs =< 0)) of
        true ->
            reaper_drain_finish(lists:reverse(Held)),
            Active;
        false ->
            Got = receive AlMsg_1 -> AlMsg_1 after RemMs -> nil end,
            case (Got =:= nil orelse Got =:= []) of
                true ->
                    reaper_drain_finish(lists:reverse(Held)),
                    Active;
                false ->
                    Msg = al_cdr(Got),
                    case (is_number(Msg) andalso (not is_float(Msg))) of
                        true -> acr_net:acr_tcp_close(Msg),
                        reaper_drain(Active, Pending, Acked, DeadlineNs, Held);
                        false -> case ((is_list(Msg) andalso Msg =/= []) andalso
                            ((al_car(Msg) =:= accept) orelse (al_car(Msg) =:= 'accept-fd'))) of
                            true -> acr_net:acr_tcp_close(al_nth(1, Msg)),
                            reaper_drain(Active, Pending, Acked, DeadlineNs, Held);
                            false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= drained)) of
                                true -> From = al_nth(1, Msg),
                                case al_truthy(member(From, Acked)) of
                                    true -> reaper_drain(Active, Pending, Acked, DeadlineNs, Held);
                                    false -> reaper_drain(Active, al_wrap((Pending - 1)), al_cons(From, Acked), DeadlineNs, Held)
                                end;
                                false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= closed)) of
                                    true -> Cpid = al_nth(1, Msg),
                                    reaper_drain(
                                        case maps:is_key(Cpid, Active) of
                                            true -> maps:remove(Cpid, Active);
                                            false -> Active
                                        end,
                                        Pending,
                                        Acked,
                                        DeadlineNs,
                                        Held
                                    );
                                    false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                                        true -> Cpid_1 = al_nth(1, Msg),
                                        case maps:is_key(Cpid_1, Active) of
                                            true ->
                                                Cfd = maps:get(Cpid_1, Active, nil),
                                                case ((not (al_nth(2, Msg) =:= normal)) andalso (Cfd >= 0)) of
                                                    true -> acr_net:acr_tcp_close(Cfd);
                                                    false -> nil
                                                end,
                                                reaper_drain(maps:remove(Cpid_1, Active), Pending, Acked, DeadlineNs, Held);
                                            false -> reaper_drain(Active, Pending, Acked, DeadlineNs, Held)
                                        end;
                                        false -> reaper_drain(Active, Pending, Acked, DeadlineNs, al_cons(Msg, Held))
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Waits for the acceptor drain only once per reaper.
% local
% !caps: (!io !actors)
% -spec reaper_start_drain(#{pid() => integer()}, integer(), boolean()) -> #{pid() => integer()}.
reaper_start_drain(Active, N, Drained) ->
    case al_truthy(Drained) of
        true -> Active;
        false -> reaper_drain(Active, N, nil, (sys_time_ns() + 3000000000), nil)
    end.

%% Spawns connection actors and closes their sockets if they crash.
% local
% !caps: (!io !actors !e)
% -spec conn_reaper_loop(fun((httpreq()) -> #{atom() => V}), httpcfg(), pid(), #{pid() => integer()}, boolean()) -> atom().
conn_reaper_loop(Handler, Cfg, ReaperSelf, Active, Drained) ->
    Msg = receive AlMsg_1 -> AlMsg_1 end,
    case ((is_number(Msg) andalso (not is_float(Msg))) orelse
        ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= accept))) of
        true -> Cfd = case (is_list(Msg) andalso Msg =/= []) of
            true -> al_nth(1, Msg);
            false -> Msg
        end,
        case al_truthy(Drained) of
            true ->
                acr_net:acr_tcp_close(Cfd),
                conn_reaper_loop(Handler, Cfg, ReaperSelf, Active, true);
            false ->
                Cpid = spawn(fun() -> al_apply(fun() -> conn_actor(Cfd, Handler, Cfg, ReaperSelf) end, nil) end),
                erlang:monitor(process, Cpid),
                conn_reaper_loop(Handler, Cfg, ReaperSelf, al_put(Active, Cpid, Cfd), nil)
        end;
        false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= closed)) of
            true -> Cpid_1 = al_nth(1, Msg),
            NextActive = case maps:is_key(Cpid_1, Active) of
                true -> maps:remove(Cpid_1, Active);
                false -> Active
            end,
            conn_reaper_loop(Handler, Cfg, ReaperSelf, NextActive, Drained);
            false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                true -> Cpid_2 = al_nth(1, Msg),
                Reason = al_nth(2, Msg),
                case maps:is_key(Cpid_2, Active) of
                    true ->
                        case (not (Reason =:= normal)) of
                            true -> acr_net:acr_tcp_close(maps:get(Cpid_2, Active, nil));
                            false -> nil
                        end,
                        conn_reaper_loop(Handler, Cfg, ReaperSelf, maps:remove(Cpid_2, Active), Drained);
                    false -> conn_reaper_loop(Handler, Cfg, ReaperSelf, Active, Drained)
                end;
                false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= drain)) of
                    true -> Next = reaper_start_drain(Active, al_nth(1, Msg), Drained),
                    (al_nth(2, Msg) ! ['reaper-drained', ReaperSelf]),
                    conn_reaper_loop(Handler, Cfg, ReaperSelf, Next, true);
                    false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= stop)) of
                        true -> reaper_kill_all(Active, maps:keys(Active)),
                        reaper_await_downs(Active, (sys_time_ns() + 2000000000)),
                        (al_nth(1, Msg) ! ['reaper-stopped', ReaperSelf]),
                        stopped;
                        false -> conn_reaper_loop(Handler, Cfg, ReaperSelf, Active, Drained)
                    end
                end
            end
        end
    end.

%% True once listener handle lfd has been closed (acr-http-stop closes every listener before its acceptors drain).
%% A zero-byte read only borrows the handle, never touching the socket: "" while it is open, nil once closed.
% local
% !caps: !io
% -spec listener_closed_p(integer()) -> boolean().
listener_closed_p(Lfd) ->
    al_null(acr_net:acr_tcp_read_opt(Lfd, 0, 0)).

%% A drained acceptor holds no socket and only waits for the supervisor to terminate it.
% local
% !caps: !actors
% -spec acceptor_park() -> atom().
acceptor_park() ->
    _M = receive AlMsg_1 -> AlMsg_1 end,
    acceptor_park().

%% Supervised TCP accept loop forwarding each accepted client fd to the connection reaper. It drains on its own
%% once its listener is closed: every fd it accepted has then been handed over, so it reports (drained self) to
%% the reaper behind its last fd and parks, and the supervisor's stop never kills it while it holds a socket.
% local
% !caps: (!io !actors)
% -spec accept_loop_actor(integer(), pid(), integer()) -> atom().
accept_loop_actor(Lfd, Reaper, PollMs) ->
    _XarT18Tmp697 = acr_net:acr_tcp_accept_opt(Lfd, PollMs),
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true ->
            case al_truthy(listener_closed_p(Lfd)) of
                true ->
                    (Reaper ! [drained | [self()]]),
                    acceptor_park();
                false -> accept_loop_actor(Lfd, Reaper, PollMs)
            end;
        false ->
            Cfd = _XarT18Tmp697,
            (Reaper ! Cfd),
            accept_loop_actor(Lfd, Reaper, PollMs)
    end.

%% Closes every listener acquired by this server, including partial groups on bind failure.
% local
% !caps: !io
% -spec close_http_listeners(list(integer())) -> boolean().
close_http_listeners(Listeners) ->
    case (Listeners =:= nil orelse Listeners =:= []) of
        true -> true;
        false ->
            acr_net:acr_tcp_close(al_car(Listeners)),
            close_http_listeners(al_cdr(Listeners))
    end.

%% Binds the rest of a reuseport group to the first socket's address and actual port.
% local
% !caps: !io
% -spec bind_http_listeners(integer(), integer(), list(integer())) -> list(integer()).
bind_http_listeners(Port, Remaining, Listeners) ->
    case (Remaining =< 0) of
        true -> lists:reverse(Listeners);
        false ->
            _XarT18Tmp697 = acr_net:acr_tcp_listen_reuseport_opt(Port),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true ->
                    close_http_listeners(Listeners),
                    nil;
                false ->
                    Lp = _XarT18Tmp697,
                    bind_http_listeners(Port, al_wrap((Remaining - 1)), al_cons(al_car(Lp), Listeners))
            end
    end.

%% Repeats a shared listener for concurrent accept actors without binding the port again.
% local
% -spec http_shared_listeners(integer(), integer()) -> list(integer()).
http_shared_listeners(Fd, N) ->
    case (N =< 0) of
        true -> nil;
        false -> al_cons(Fd, http_shared_listeners(Fd, al_wrap((N - 1))))
    end.

%% Builds supervisor specs for all listeners so shutdown covers the entire group; each listener child gets a
%% distinct id (http-listener-<i>) because the supervisor rejects duplicate child ids.
%% Each spec carries the listener's accept-actor thunk, so the supervisor starts it statically.
% local
% !caps: (!io !actors !e)
% -spec http_listener_specs(list(integer()), pid(), integer(), integer()) -> list().
http_listener_specs(Listeners, Reaper, PollMs, Idx) ->
    Result_1 = case (Listeners =:= nil orelse Listeners =:= []) of
        true -> nil;
        false ->
            al_cons(acr_supervisor:acr_child_spec(
    al_sym(("http-listener-" ++ al_str(Idx))),
    fun() -> accept_loop_actor(al_car(Listeners), Reaper, PollMs) end
), http_listener_specs(al_cdr(Listeners), Reaper, PollMs, al_wrap((Idx + 1))))
    end,
    al_assert(al_truthy(acr_supervisor:childspec(sym, sym, '!e')), "ensures"),
    Result_1.

%% Build an HttpCfg record from optional startup options.
% local
% -spec build_http_cfg(httpstartopts() | nil) -> httpcfg().
build_http_cfg(Opts) ->
    _XarT18Tmp697 = Opts,
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> #{':read-timeout-ms' => 15000, ':write-timeout-ms' => 15000, ':max-header-bytes' => 65536, ':max-body-bytes' => 16777216, ':max-keep-alive-requests' => 1000};
        false ->
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':read-timeout-ms', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':read-timeout-ms', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':write-timeout-ms', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp702 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp701 =:= nil orelse _XarT18Tmp701 =:= false) of
                        true -> is_map_key(':write-timeout-ms', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp703 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':max-header-bytes', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp704 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp703 =:= nil orelse _XarT18Tmp703 =:= false) of
                        true -> is_map_key(':max-header-bytes', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp705 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':max-body-bytes', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp706 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                        true -> is_map_key(':max-body-bytes', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp707 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':max-keep-alive-requests', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp708 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp707 =:= nil orelse _XarT18Tmp707 =:= false) of
                        true -> is_map_key(':max-keep-alive-requests', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case al_truthy(_XarT18Tmp698) of
                true ->
                    _XarT18Tmp709 = case al_truthy(_XarT18Tmp700) of
                        true -> _XarT18Tmp699;
                        false -> 15000
                    end,
                    _XarT18Tmp710 = case al_truthy(_XarT18Tmp702) of
                        true -> _XarT18Tmp701;
                        false -> 15000
                    end,
                    _XarT18Tmp711 = case al_truthy(_XarT18Tmp704) of
                        true -> _XarT18Tmp703;
                        false -> 65536
                    end,
                    _XarT18Tmp712 = case al_truthy(_XarT18Tmp706) of
                        true -> _XarT18Tmp705;
                        false -> 16777216
                    end,
                    _XarT18Tmp713 = case al_truthy(_XarT18Tmp708) of
                        true -> _XarT18Tmp707;
                        false -> 1000
                    end,
                    Rd = _XarT18Tmp709,
                    Wr = _XarT18Tmp710,
                    Mh = _XarT18Tmp711,
                    Mb = _XarT18Tmp712,
                    Mk = _XarT18Tmp713,
                    #{':read-timeout-ms' => Rd, ':write-timeout-ms' => Wr, ':max-header-bytes' => Mh, ':max-body-bytes' => Mb, ':max-keep-alive-requests' => Mk};
                false -> erlang:error(match_failure)
            end
    end.

%% Acquires all listeners before starting actors, returning nil if any bind fails.
% local
% !caps: (!io !actors !e)
% -spec http_start_impl(integer(), fun((httpreq()) -> #{atom() => V}), httpstartopts() | nil, integer(), boolean()) -> httpserverhandle() | nil.
http_start_impl(Port, Handler, Opts, N, Reuseport) ->
    _XarT18Tmp697 = case al_truthy(Reuseport) of
        true -> acr_net:acr_tcp_listen_reuseport_opt(Port);
        false -> acr_net:acr_tcp_listen_opt(Port)
    end,
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> nil;
        false ->
            Lp = _XarT18Tmp697,
            Lfd = al_car(Lp),
            BoundPort = al_cdr(Lp),
            Listeners = case al_truthy(Reuseport) of
                true ->
                    bind_http_listeners(
                        case (Port < 0) of
                            true -> al_wrap((0 - BoundPort));
                            false -> BoundPort
                        end,
                        al_wrap((N - 1)),
                        [Lfd]
                    );
                false -> [Lfd]
            end,
            AcceptListeners = case al_truthy(Reuseport) of
                true -> Listeners;
                false -> http_shared_listeners(Lfd, N)
            end,
            case (Listeners =:= nil orelse Listeners =:= []) of
                true -> nil;
                false ->
                    Cfg = build_http_cfg(Opts),
                    PollMs = begin
                        _XarT18Tmp697_1 = Opts,
                        _XarT18Tmp698 = is_map(_XarT18Tmp697_1),
                        _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                            true -> maps:get(':accept-poll-ms', _XarT18Tmp697_1, nil);
                            false -> nil
                        end,
                        _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                            true ->
                                case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                                    true -> is_map_key(':accept-poll-ms', _XarT18Tmp697_1);
                                    false -> true
                                end;
                            false -> nil
                        end,
                        case al_truthy(_XarT18Tmp698) of
                            true ->
                                _XarT18Tmp701 = case al_truthy(_XarT18Tmp700) of
                                    true -> _XarT18Tmp699;
                                    false -> 200
                                end,
                                P = _XarT18Tmp701,
                                P;
                            false -> 200
                        end
                    end,
                    Reaper = spawn(fun() -> al_apply(fun() -> conn_reaper_loop(Handler, Cfg, self(), #{}, nil) end, nil) end),
                    Specs = http_listener_specs(AcceptListeners, Reaper, PollMs, 0),
                    SupPid = acr_supervisor:start_supervisor_typed_opts('one-for-one', Specs, 100, 60),
                    Handle = #{':lfd' => Lfd, ':listeners' => Listeners, ':port' => BoundPort, ':sup' => SupPid, ':reaper' => Reaper, ':acceptors' => al_len(AcceptListeners)},
                    receive
                        ['sup-ready', P_1, _] when (P_1 =:= SupPid) -> Handle
                    after 5000 ->
                        acr_http_stop(Handle),
                        nil
                    end
            end
    end.

%% Starts an exclusive HTTP server with concurrent acceptors sharing one listener by default.
%% :reuseport t explicitly permits kernel port sharing; :acceptors sets the count (1..16).
% !caps: (!io !actors !e)
% -spec acr_http_start(integer(), fun((httpreq()) -> #{atom() => V}), httpstartopts() | nil) -> httpserverhandle() | nil.
acr_http_start(Port, Handler, Opts) ->
    DefN = case (Port < 0) of
        true -> 1;
        false -> 4
    end,
    _XarT18Tmp697 = Opts,
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> http_start_impl(Port, Handler, Opts, DefN, nil);
        false ->
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':acceptors', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':acceptors', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':reuseport', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp702 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp701 =:= nil orelse _XarT18Tmp701 =:= false) of
                        true -> is_map_key(':reuseport', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case al_truthy(_XarT18Tmp698) of
                true ->
                    _XarT18Tmp703 = case al_truthy(_XarT18Tmp700) of
                        true -> _XarT18Tmp699;
                        false -> DefN
                    end,
                    _XarT18Tmp704 = case al_truthy(_XarT18Tmp702) of
                        true -> _XarT18Tmp701;
                        false -> nil
                    end,
                    N = _XarT18Tmp703,
                    Reuseport = _XarT18Tmp704,
                    http_start_impl(
                        Port,
                        Handler,
                        Opts,
                        case (N < 1) of
                            true -> 1;
                            false ->
                                case (N > 16) of
                                    true -> 16;
                                    false -> N
                                end
                        end,
                        Reuseport
                    );
                false -> erlang:error(match_failure)
            end
    end.

%% Starts a green-actor HTTP/1.1 server on port with default options, returning a server handle record.
% !caps: (!io !actors !e)
% -spec acr_http_listen(integer(), fun((httpreq()) -> #{atom() => V})) -> httpserverhandle() | nil.
acr_http_listen(Port, Handler) ->
    acr_http_start(Port, Handler, #{}).

%% Alias for acr-http-listen starting a green-actor HTTP/1.1 server on port with default options.
% !caps: (!io !actors !e)
% -spec acr_http_serve(integer(), fun((httpreq()) -> #{atom() => V})) -> httpserverhandle() | nil.
acr_http_serve(Port, Handler) ->
    acr_http_start(Port, Handler, #{}).

%% Returns the bound TCP port number of a running HTTP server handle.
% -spec acr_http_port(httpserverhandle() | nil) -> integer().
acr_http_port(Handle) ->
    _XarT18Tmp697 = Handle,
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> error("acr-http-port: nil server handle");
        false ->
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':port', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':port', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case (al_truthy(_XarT18Tmp698) andalso al_truthy(_XarT18Tmp700)) of
                true ->
                    Port = _XarT18Tmp699,
                    Port;
                false -> erlang:error(match_failure)
            end
    end.

%% Consumes one queued (tag from) acknowledgement if present so stop leaves no stale replies in the caller mailbox.
% local
% !caps: !actors
% -spec stop_drain_reply(atom(), P) -> boolean().
stop_drain_reply(Tag, From) ->
    receive
        [K, Pid] when ((K =:= Tag) andalso (Pid =:= From)) -> true
    after 0 ->
        nil
    end.

%% Awaits the monitored child rather than its optional protocol acknowledgement.
% local
% !caps: !actors
% -spec stop_await_down(P) -> boolean().
stop_await_down(Child) ->
    receive
        [down, Pid, _] when (Pid =:= Child) -> true
    after 5000 ->
        nil
    end.

%% Drain accepts before shutdown, then monitor both children so concurrent or repeated stops do not wait on timeouts.
% !caps: (!io !actors)
% -spec acr_http_stop(httpserverhandle() | nil) -> boolean().
acr_http_stop(Handle) ->
    _XarT18Tmp697 = Handle,
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> nil;
        false ->
            _XarT18Tmp698 = is_map(_XarT18Tmp697),
            _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                true -> maps:get(':sup', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                true ->
                    case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                        true -> is_map_key(':sup', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
            _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
                true -> maps:get(':lfd', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
                true ->
                    case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                        true -> is_map_key(':lfd', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp704 = case al_truthy(_XarT18Tmp701) of true -> _XarT18Tmp703; false -> nil end,
            _XarT18Tmp705 = case al_truthy(_XarT18Tmp704) of
                true -> maps:get(':reaper', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp706 = case al_truthy(_XarT18Tmp704) of
                true ->
                    case (_XarT18Tmp705 =:= nil orelse _XarT18Tmp705 =:= false) of
                        true -> is_map_key(':reaper', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            _XarT18Tmp707 = case al_truthy(_XarT18Tmp704) of true -> _XarT18Tmp706; false -> nil end,
            _XarT18Tmp708 = case al_truthy(_XarT18Tmp707) of
                true -> maps:get(':acceptors', _XarT18Tmp697, nil);
                false -> nil
            end,
            _XarT18Tmp709 = case al_truthy(_XarT18Tmp707) of
                true ->
                    case (_XarT18Tmp708 =:= nil orelse _XarT18Tmp708 =:= false) of
                        true -> is_map_key(':acceptors', _XarT18Tmp697);
                        false -> true
                    end;
                false -> nil
            end,
            case al_truthy(_XarT18Tmp707) of
                true ->
                    _XarT18Tmp710 = case al_truthy(_XarT18Tmp709) of
                        true -> _XarT18Tmp708;
                        false -> 1
                    end,
                    SupPid = _XarT18Tmp699,
                    Lfd = _XarT18Tmp702,
                    Reaper = _XarT18Tmp705,
                    Acceptors = _XarT18Tmp710,
                    Me = self(),
                    erlang:monitor(process, Reaper),
                    (Reaper ! [drain | [Acceptors | [Me]]]),
                    begin
                        _XarT18Tmp697_1 = Handle,
                        _XarT18Tmp698_1 = is_map(_XarT18Tmp697_1),
                        _XarT18Tmp699_1 = case al_truthy(_XarT18Tmp698_1) of
                            true -> maps:get(':listeners', _XarT18Tmp697_1, nil);
                            false -> nil
                        end,
                        _XarT18Tmp700_1 = case al_truthy(_XarT18Tmp698_1) of
                            true ->
                                case (_XarT18Tmp699_1 =:= nil orelse _XarT18Tmp699_1 =:= false) of
                                    true -> is_map_key(':listeners', _XarT18Tmp697_1);
                                    false -> true
                                end;
                            false -> nil
                        end,
                        case (al_truthy(_XarT18Tmp698_1) andalso al_truthy(_XarT18Tmp700_1)) of
                            true ->
                                Ls = _XarT18Tmp699_1,
                                close_http_listeners(Ls);
                            false -> acr_net:acr_tcp_close(Lfd)
                        end
                    end,
                    ReaperDead = receive
                        ['reaper-drained', P] when (P =:= Reaper) -> nil;
                        [down, P_1, _] when (P_1 =:= Reaper) -> true
                    after 5000 ->
                        nil
                    end,
                    erlang:monitor(process, SupPid),
                    (SupPid ! [stop | [Me]]),
                    stop_await_down(SupPid),
                    stop_drain_reply('sup-stopped', SupPid),
                    case al_truthy(ReaperDead) of
                        true -> nil;
                        false ->
                            (Reaper ! [stop | [Me]]),
                            stop_await_down(Reaper),
                            stop_drain_reply('reaper-stopped', Reaper)
                    end,
                    stop_drain_reply('reaper-drained', Reaper),
                    true;
                false -> erlang:error(match_failure)
            end
    end.

%% Upgrade a parsed HTTPS request into HttpReq with its effective keep-alive flag and TLS gate binding.
% local
% -spec https_bind_req(httpreq(), boolean(), pid(), pid(), integer()) -> httpreq().
https_bind_req(Req, Ka, Owner, Gate, Epoch) ->
    R1 = case (maps:get(':keep-alive', Req, nil) =:= Ka) of
        true -> Req;
        false -> al_put(Req, ':keep-alive', Ka)
    end,
    al_put(al_put(al_put(R1, ':tls-owner', Owner), ':tls-gate', Gate), ':tls-epoch', Epoch).

%% Serves sequential keep-alive requests over one TLS 1.3 connection, closing each request's epoch at the
%% connection's TLS gate (spawned with the first request) before writing: its own state only on 'free, the
%% gate's final state on 'done, nothing otherwise. Returns the TLSConnection for close_notify, or nil.
% local
% !caps: (!io !actors !e)
% -spec https_conn_serve_loop(acr_tls:tlsconnection(), string(), fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), pid() | nil, integer()) -> acr_tls:tlsconnection() | nil.
https_conn_serve_loop(Conn, Buf, Handler, Cfg, RemReqs, Gate0, Epoch) ->
    case (RemReqs =< 0) of
        true -> Conn;
        false ->
            Rr = tls_read_http_request(Conn, Buf, Cfg),
            Req0 = al_at(Rr, 2),
            C1 = al_at(Rr, 4),
            case ((not (al_at(Rr, 0) =:= ok)) orelse (Req0 =:= nil orelse Req0 =:= [])) of
                true ->
                    Tag = al_at(Rr, 0),
                    case (Tag =:= 'too-large') of
                        true -> tls_write_http_response(C1, acr_http_text(431, "Request Header Fields Too Large"), nil, nil);
                        false -> case (Tag =:= 'body-too-large') of
                            true -> tls_write_http_response(C1, acr_http_text(413, "Content Too Large"), nil, nil);
                            false -> case (Tag =:= 'bad-request') of
                                true -> tls_write_http_response(C1, acr_http_text(400, "Bad Request"), nil, nil);
                                false -> C1
                            end
                        end
                    end;
                false ->
                    _XarT18Tmp697 = Req0,
                    _XarT18Tmp698 = is_map(_XarT18Tmp697),
                    _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                        true -> maps:get(':keep-alive', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                        true ->
                            case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                                true -> is_map_key(':keep-alive', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    _XarT18Tmp701 = case al_truthy(_XarT18Tmp698) of true -> _XarT18Tmp700; false -> nil end,
                    _XarT18Tmp702 = case al_truthy(_XarT18Tmp701) of
                        true -> maps:get(':method', _XarT18Tmp697, nil);
                        false -> nil
                    end,
                    _XarT18Tmp703 = case al_truthy(_XarT18Tmp701) of
                        true ->
                            case (_XarT18Tmp702 =:= nil orelse _XarT18Tmp702 =:= false) of
                                true -> is_map_key(':method', _XarT18Tmp697);
                                false -> true
                            end;
                        false -> nil
                    end,
                    case (al_truthy(_XarT18Tmp701) andalso al_truthy(_XarT18Tmp703)) of
                        true ->
                            ReqKa = _XarT18Tmp699,
                            Method = _XarT18Tmp702,
                            Me = self(),
                            Gate = begin
                                _XarT18Tmp697_1 = Gate0,
                                case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
                                    true -> tls_gate_spawn(Me);
                                    false ->
                                        G = _XarT18Tmp697_1,
                                        G
                                end
                            end,
                            NextBuf = al_at(Rr, 3),
                            Ka = case al_truthy(ReqKa) of true -> (RemReqs > 1); false -> nil end,
                            Req = https_bind_req(Req0, Ka, Me, Gate, Epoch),
                            HeadP = (Method =:= "HEAD"),
                            Resp = Handler(Req),
                            Tmo = maps:get(':write-timeout-ms', Cfg, nil),
                            Nonce = sys_time_ns(),
                            Closed = tls_gate_request(
                                Gate,
                                {tlsgateclose, Me, Epoch, Nonce},
                                Epoch,
                                Nonce,
                                case (Tmo > 0) of
                                    true -> Tmo;
                                    false -> 15000
                                end,
                                tls_conn_fd(C1)
                            ),
                            Outcome = al_at(Closed, 0),
                            case (Outcome =:= done) of
                                true -> _XarT18Tmp697_2 = al_at(Closed, 1),
                                case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                                    true -> nil;
                                    false ->
                                        Cf = _XarT18Tmp697_2,
                                        case (al_truthy(Ka) andalso
                                            al_truthy(al_at(Closed, 2)) andalso
                                            is_map(Resp) andalso
                                            maps:is_key(':streamed', Resp) andalso
                                            (not al_null(maps:get(':streamed', Resp, nil))) andalso
                                            maps:is_key(':keep-alive', Resp) andalso
                                            (not al_null(maps:get(':keep-alive', Resp, nil)))) of
                                            true -> https_conn_serve_loop(Cf, NextBuf, Handler, Cfg, al_wrap((RemReqs - 1)), Gate, al_wrap((Epoch + 1)));
                                            false -> Cf
                                        end
                                end;
                                false -> case (not (Outcome =:= free)) of
                                    true -> nil;
                                    false -> case (not is_map(Resp)) of
                                        true -> tls_write_http_response(C1, acr_http_text(500, "Invalid Handler Response"), nil, nil);
                                        false -> case (maps:is_key(':streamed', Resp) andalso (not al_null(maps:get(':streamed', Resp, nil)))) of
                                            true -> nil;
                                            false -> S0 = case maps:is_key(':status', Resp) of
                                                true -> maps:get(':status', Resp, nil);
                                                false -> 200
                                            end,
                                            Status = case (al_truthy(fixnump(S0)) andalso (S0 >= 100) andalso (S0 =< 999)) of
                                                true -> S0;
                                                false -> 200
                                            end,
                                            H0 = case maps:is_key(':headers', Resp) of
                                                true -> maps:get(':headers', Resp, nil);
                                                false -> nil
                                            end,
                                            Hdrs = case is_map(H0) of
                                                true -> coerce_resp_hdrs(H0);
                                                false -> #{}
                                            end,
                                            B0 = case maps:is_key(':body', Resp) of
                                                true -> maps:get(':body', Resp, nil);
                                                false -> ""
                                            end,
                                            Body = case is_list(B0) of
                                                true -> B0;
                                                false -> ""
                                            end,
                                            Ka2 = case al_truthy(Ka) of
                                                true ->
                                                    ((not al_truthy(status_interim_p(Status))) andalso (not al_truthy(hdrs_closes_conn_p(Hdrs))));
                                                false -> nil
                                            end,
                                            _XarT18Tmp697_3 = tls_write_http_response_parts(C1, Status, Hdrs, Body, Ka2, HeadP),
                                            case (_XarT18Tmp697_3 =:= nil orelse _XarT18Tmp697_3 =:= false) of
                                                true -> nil;
                                                false ->
                                                    C2 = _XarT18Tmp697_3,
                                                    case al_truthy(Ka2) of
                                                        true -> https_conn_serve_loop(C2, NextBuf, Handler, Cfg, al_wrap((RemReqs - 1)), Gate, al_wrap((Epoch + 1)));
                                                        false -> C2
                                                    end
                                            end
                                        end
                                    end
                                end
                            end;
                        false -> erlang:error(match_failure)
                    end
            end
    end.

%% Per-connection green actor for HTTPS: runs the TLS 1.3 handshake on the raw socket the reaper
%% already tracks (so one slow or idle client blocks only itself, never the accept loop), then serves
%% keep-alive requests, sends close_notify, lingers over unanswered input, closes, and notifies the reaper.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec https_conn_actor(integer(), acr_tls:tlsservercfg() | nil, fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), pid()) -> atom().
https_conn_actor(Cfd, Tcfg, Handler, Cfg, HsTmo, Reaper) ->
    _XarT18Tmp697_1 = begin
        _XarT18Tmp697 = Tcfg,
        case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
            true -> nil;
            false ->
                Tc = _XarT18Tmp697,
                acr_tls:acr_tls_accept_fd_opts(Cfd, Tc, HsTmo)
        end
    end,
    case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
        true ->
            acr_net:acr_tcp_close(Cfd),
            (Reaper ! [closed | [self()]]),
            'bad-handshake';
        false ->
            Conn = _XarT18Tmp697_1,
            begin
                _XarT18Tmp697_2 = https_conn_serve_loop(
                    Conn,
                    "",
                    Handler,
                    Cfg,
                    maps:get(':max-keep-alive-requests', Cfg, nil),
                    nil,
                    1
                ),
                case (_XarT18Tmp697_2 =:= nil orelse _XarT18Tmp697_2 =:= false) of
                    true -> nil;
                    false ->
                        FinalConn = _XarT18Tmp697_2,
                        acr_tls:acr_tls_close_notify(FinalConn),
                        linger_drain(Cfd, 20)
                end
            end,
            acr_net:acr_tcp_close(Cfd),
            (Reaper ! [closed | [self()]]),
            ok
    end.

%% Wait for 'down from every killed HTTPS connection actor (or deadline), closing any late accepted sockets.
% local
% !caps: (!io !actors)
% -spec https_reaper_await_downs(#{pid() => integer()}, integer()) -> boolean().
https_reaper_await_downs(Active, DeadlineNs) ->
    case (al_len(Active) =:= 0) of
        true -> true;
        false ->
            RemMs = al_div((DeadlineNs - sys_time_ns()), 1000000),
            case (RemMs =< 0) of
                true -> nil;
                false ->
                    _XarT18Tmp697 = receive AlMsg_1 -> AlMsg_1 after RemMs -> nil end,
                    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                        true -> nil;
                        false ->
                            Got = _XarT18Tmp697,
                            Msg = al_cdr(Got),
                            case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                                true -> Cpid = al_nth(1, Msg),
                                https_reaper_await_downs(
                                    case (is_pid(Cpid) andalso maps:is_key(Cpid, Active)) of
                                        true -> maps:remove(Cpid, Active);
                                        false -> Active
                                    end,
                                    DeadlineNs
                                );
                                false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= 'accept-fd')) of
                                    true -> acr_net:acr_tcp_close(al_nth(1, Msg)),
                                    https_reaper_await_downs(Active, DeadlineNs);
                                    false -> https_reaper_await_downs(Active, DeadlineNs)
                                end
                            end
                    end
            end
    end.

%% Connection spawner & crash-cleanup reaper for HTTPS connections. Tracks only raw TCP fds (never TLS seq state),
%% so cleanup cannot reuse an AEAD nonce; each TLS gate monitors its connection actor and ends with it.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec https_reaper_loop(acr_tls:tlsservercfg() | nil, fun((httpreq()) -> #{atom() => V}), httpcfg(), integer(), pid(), #{pid() => integer()}, boolean()) -> atom().
https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, Active, Drained) ->
    Msg = receive AlMsg_1 -> AlMsg_1 end,
    case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= 'accept-fd')) of
        true -> Cfd = al_nth(1, Msg),
        case al_truthy(Drained) of
            true ->
                acr_net:acr_tcp_close(Cfd),
                https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, Active, Drained);
            false ->
                Cpid = spawn(fun() -> al_apply(fun() -> https_conn_actor(Cfd, Tcfg, Handler, Cfg, HsTmo, ReaperSelf) end, nil) end),
                erlang:monitor(process, Cpid),
                https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, al_put(Active, Cpid, Cfd), Drained)
        end;
        false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= closed)) of
            true -> Cpid_1 = al_nth(1, Msg),
            NextActive = case maps:is_key(Cpid_1, Active) of
                true -> maps:remove(Cpid_1, Active);
                false -> Active
            end,
            https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, NextActive, Drained);
            false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= down)) of
                true -> Cpid_2 = al_nth(1, Msg),
                Reason = al_nth(2, Msg),
                case maps:is_key(Cpid_2, Active) of
                    true ->
                        case (not (Reason =:= normal)) of
                            true -> acr_net:acr_tcp_close(maps:get(Cpid_2, Active, nil));
                            false -> nil
                        end,
                        https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, maps:remove(Cpid_2, Active), Drained);
                    false -> https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, Active, Drained)
                end;
                false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= drain)) of
                    true -> Next = reaper_start_drain(Active, al_nth(1, Msg), Drained),
                    (al_nth(2, Msg) ! ['reaper-drained', ReaperSelf]),
                    https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, Next, true);
                    false -> case ((is_list(Msg) andalso Msg =/= []) andalso (al_car(Msg) =:= stop)) of
                        true -> reaper_kill_all(Active, maps:keys(Active)),
                        https_reaper_await_downs(Active, (sys_time_ns() + 2000000000)),
                        (al_nth(1, Msg) ! ['reaper-stopped', ReaperSelf]),
                        stopped;
                        false -> https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, ReaperSelf, Active, Drained)
                    end
                end
            end
        end
    end.

%% Supervised TCP accept loop handing each accepted socket to the HTTPS reaper. Only the raw accept
%% happens here: the TLS handshake runs in the per-connection actor, so an idle or stalled client
%% cannot hold up every other connection for the handshake timeout. Drains like accept-loop-actor.
% local
% !caps: (!io !actors)
% -spec https_accept_loop_actor(integer(), pid(), integer()) -> atom().
https_accept_loop_actor(Lfd, Reaper, PollMs) ->
    _XarT18Tmp697 = acr_net:acr_tcp_accept_opt(Lfd, PollMs),
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true ->
            case al_truthy(listener_closed_p(Lfd)) of
                true ->
                    (Reaper ! [drained | [self()]]),
                    acceptor_park();
                false -> https_accept_loop_actor(Lfd, Reaper, PollMs)
            end;
        false ->
            Cfd = _XarT18Tmp697,
            (Reaper ! ['accept-fd' | [Cfd]]),
            https_accept_loop_actor(Lfd, Reaper, PollMs)
    end.

%% Bind and supervise HTTPS once the shared TLS configuration has been validated.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec https_start_impl(integer(), fun((httpreq()) -> #{atom() => V}), acr_tls:tlsservercfg(), httpstartopts() | nil) -> httpserverhandle() | nil.
https_start_impl(Port, Handler, Tcfg, Opts) ->
    _XarT18Tmp697 = acr_net:acr_tcp_listen_opt(Port),
    case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
        true -> nil;
        false ->
            Lp = _XarT18Tmp697,
            Lfd = al_car(Lp),
            BoundPort = al_cdr(Lp),
            Cfg = build_http_cfg(Opts),
            RdTmo = maps:get(':read-timeout-ms', Cfg, nil),
            HsTmo = begin
                _XarT18Tmp697_1 = Opts,
                _XarT18Tmp698 = is_map(_XarT18Tmp697_1),
                _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
                    true -> maps:get(':handshake-timeout-ms', _XarT18Tmp697_1, nil);
                    false -> nil
                end,
                _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
                    true ->
                        case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                            true -> is_map_key(':handshake-timeout-ms', _XarT18Tmp697_1);
                            false -> true
                        end;
                    false -> nil
                end,
                case al_truthy(_XarT18Tmp698) of
                    true ->
                        _XarT18Tmp701 = case al_truthy(_XarT18Tmp700) of
                            true -> _XarT18Tmp699;
                            false -> RdTmo
                        end,
                        H = _XarT18Tmp701,
                        H;
                    false -> RdTmo
                end
            end,
            PollMs = begin
                _XarT18Tmp697_2 = Opts,
                _XarT18Tmp698_1 = is_map(_XarT18Tmp697_2),
                _XarT18Tmp699_1 = case al_truthy(_XarT18Tmp698_1) of
                    true -> maps:get(':accept-poll-ms', _XarT18Tmp697_2, nil);
                    false -> nil
                end,
                _XarT18Tmp700_1 = case al_truthy(_XarT18Tmp698_1) of
                    true ->
                        case (_XarT18Tmp699_1 =:= nil orelse _XarT18Tmp699_1 =:= false) of
                            true -> is_map_key(':accept-poll-ms', _XarT18Tmp697_2);
                            false -> true
                        end;
                    false -> nil
                end,
                case al_truthy(_XarT18Tmp698_1) of
                    true ->
                        _XarT18Tmp701_1 = case al_truthy(_XarT18Tmp700_1) of
                            true -> _XarT18Tmp699_1;
                            false -> 200
                        end,
                        P = _XarT18Tmp701_1,
                        P;
                    false -> 200
                end
            end,
            Reaper = spawn(fun() -> al_apply(fun() -> https_reaper_loop(Tcfg, Handler, Cfg, HsTmo, self(), #{}, nil) end, nil) end),
            Specs = [
                acr_supervisor:acr_child_spec(
                    'https-listener',
                    fun() -> https_accept_loop_actor(Lfd, Reaper, PollMs) end
                )
            ],
            SupPid = acr_supervisor:start_supervisor_typed_opts('one-for-one', Specs, 100, 60),
            _Ready = receive
                ['sup-ready', P_1, _] when (P_1 =:= SupPid) -> ok
            after 5000 ->
                timeout
            end,
            #{':lfd' => Lfd, ':port' => BoundPort, ':sup' => SupPid, ':reaper' => Reaper, ':acceptors' => 1}
    end.

%% Starts a supervised green-actor HTTPS (TLS 1.3) server on port with handler, Ed25519 cert/seed, and opts.
%% Returned server handle works with acr-http-port and acr-http-stop.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_https_serve_opts(integer(), fun((httpreq()) -> #{atom() => V}), string(), string(), httpstartopts() | nil) -> httpserverhandle() | nil.
acr_https_serve_opts(Port, Handler, CertDer, PrivSeed, Opts) ->
    Tickets = begin
        _XarT18Tmp697 = Opts,
        _XarT18Tmp698 = is_map(_XarT18Tmp697),
        _XarT18Tmp699 = case al_truthy(_XarT18Tmp698) of
            true -> maps:get(':tls-session-tickets', _XarT18Tmp697, nil);
            false -> nil
        end,
        _XarT18Tmp700 = case al_truthy(_XarT18Tmp698) of
            true ->
                case (_XarT18Tmp699 =:= nil orelse _XarT18Tmp699 =:= false) of
                    true -> is_map_key(':tls-session-tickets', _XarT18Tmp697);
                    false -> true
                end;
            false -> nil
        end,
        case al_truthy(_XarT18Tmp698) of
            true ->
                _XarT18Tmp701 = case al_truthy(_XarT18Tmp700) of
                    true -> _XarT18Tmp699;
                    false -> nil
                end,
                Enabled = _XarT18Tmp701,
                Enabled;
            false -> nil
        end
    end,
    Topts = case al_truthy(Tickets) of
        true -> #{'session-tickets' => "true"};
        false -> #{}
    end,
    _XarT18Tmp697_1 = acr_tls:acr_tls_server_cfg_opts(CertDer, PrivSeed, Topts),
    case (_XarT18Tmp697_1 =:= nil orelse _XarT18Tmp697_1 =:= false) of
        true -> nil;
        false ->
            Tcfg = _XarT18Tmp697_1,
            https_start_impl(Port, Handler, Tcfg, Opts)
    end.

%% Starts a supervised green-actor HTTPS (TLS 1.3) server on port with default options.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_https_serve(integer(), fun((httpreq()) -> #{atom() => V}), string(), string()) -> httpserverhandle() | nil.
acr_https_serve(Port, Handler, CertDer, PrivSeed) ->
    acr_https_serve_opts(Port, Handler, CertDer, PrivSeed, #{}).

%% Starts a supervised HTTPS server dispatching routes via acr-http-router with custom options.
% !caps: (!io !fs-ro !actors !dyn)
% -spec acr_https_serve_routes_opts(integer(), list(E), string(), string(), httpstartopts() | nil) -> httpserverhandle() | nil.
acr_https_serve_routes_opts(Port, Routes, CertDer, PrivSeed, Opts) ->
    acr_https_serve_opts(Port, acr_http_router(Routes), CertDer, PrivSeed, Opts).

%% Starts a supervised HTTPS server dispatching routes via acr-http-router with default options.
% !caps: (!io !fs-ro !actors !dyn)
% -spec acr_https_serve_routes(integer(), list(E), string(), string()) -> httpserverhandle() | nil.
acr_https_serve_routes(Port, Routes, CertDer, PrivSeed) ->
    acr_https_serve_opts(Port, acr_http_router(Routes), CertDer, PrivSeed, #{}).

%% Performs an HTTP/1.1 request to host:port with method, path, headers map, body, and timeout-ms.
%% Supports Content-Length and Transfer-Encoding: chunked responses; returns HttpClientResp or nil.
%% Returns nil without connecting when method is not a token or path/host hold SP, CTL, or DEL bytes,
%% so caller-supplied strings can never inject extra header lines or a second pipelined request.
% !caps: !io
% -spec acr_http_request(string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
acr_http_request(Host, Port, Method, Path, Headers, Body, TimeoutMs) ->
    acr_http_client:http_request_impl(Host, Port, Method, Path, Headers, Body, TimeoutMs).

%% Convenience HTTP/1.1 GET client returning response record or nil on error.
% !caps: !io
% -spec acr_http_get(string(), integer(), string()) -> httpclientresp() | nil.
acr_http_get(Host, Port, Path) ->
    acr_http_request(Host, Port, "GET", Path, #{}, "", 10000).

%% Convenience HTTP/1.1 POST client returning response record or nil on error.
% !caps: !io
% -spec acr_http_post(string(), integer(), string(), #{K => U} | nil, string()) -> httpclientresp() | nil.
acr_http_post(Host, Port, Path, Headers, Body) ->
    acr_http_request(Host, Port, "POST", Path, Headers, Body, 10000).

%% Performs a one-shot pinned HTTPS/1.1 request returning the full HttpClientResp or nil.
%% Pins server identity to the 32-byte Ed25519 public key expected-pub and validates request inputs.
% !caps: (!io !fs-ro)
% -spec acr_https_fetch_pinned(string(), integer(), string(), string(), #{K => U} | nil, string(), string(), integer()) -> httpclientresp() | nil.
acr_https_fetch_pinned(Host, Port, Method, Path, Headers, Body, ExpectedPub, TimeoutMs) ->
    acr_http_client:https_fetch_pinned_impl(
        Host,
        Port,
        Method,
        Path,
        Headers,
        Body,
        ExpectedPub,
        TimeoutMs
    ).

%% Opens a persistent pinned TLS 1.3 HTTPS keep-alive session to host:port.
% !caps: (!io !fs-ro)
% -spec acr_https_connect_pinned(string(), integer(), string(), integer()) -> httpssession() | nil.
acr_https_connect_pinned(Host, Port, ExpectedPub, TimeoutMs) ->
    case (not (al_truthy(wire_atom_p(Host)) andalso (al_len(ExpectedPub) =:= 32))) of
        true -> nil;
        false ->
            _XarT18Tmp697 = acr_tls:acr_tls_connect_pinned(Host, Port, ExpectedPub, TimeoutMs),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> nil;
                false ->
                    Conn = _XarT18Tmp697,
                    make_httpssession(Conn, Host, Port, "")
            end
    end.

%% Internal implementation of acr-https-session-request returning (? (pair HttpsSession HttpClientResp)).
%% Always closes the session TLS connection on invalid inputs or framing/read error before returning nil.
% local
% !caps: !io
% -spec https_session_request_impl(httpssession(), string(), string(), #{K => U} | nil, string(), integer()) -> {httpssession(), httpclientresp()} | nil.
https_session_request_impl(Sess, Method, Path, Headers, Body, TimeoutMs) ->
    ReqPath = case (is_list(Path) andalso (al_len(Path) > 0)) of
        true -> Path;
        false -> "/"
    end,
    case (not (is_list(Method) andalso
        al_truthy(http_token_range_p(Method, 0, al_len(Method))) andalso
        al_truthy(wire_atom_p(ReqPath)))) of
        true ->
            acr_tls:acr_tls_close(httpssession_conn(Sess)),
            nil;
        false ->
            Conn = httpssession_conn(Sess),
            Host = httpssession_host(Sess),
            Port = httpssession_port(Sess),
            Buf = httpssession_buf(Sess),
            Wire = acr_http_client:format_http_request_wire(Host, Port, Method, ReqPath, Headers, Body, true),
            _XarT18Tmp697 = acr_tls:acr_tls_write(Conn, Wire),
            case (_XarT18Tmp697 =:= nil orelse _XarT18Tmp697 =:= false) of
                true -> nil;
                false ->
                    C2 = _XarT18Tmp697,
                    Rr = acr_http_client:tls_read_http_response_loop(C2, Buf, Method, TimeoutMs, 16),
                    Resp = al_at(Rr, 1),
                    case ((al_at(Rr, 0) =:= ok) andalso (not (Resp =:= nil orelse Resp =:= []))) of
                        true -> al_cons(make_httpssession(al_at(Rr, 3), Host, Port, al_at(Rr, 2)), Resp);
                        false ->
                            acr_tls:acr_tls_close(al_at(Rr, 3)),
                            nil
                    end
            end
    end.

%% Sends one HTTP/1.1 keep-alive request on an open pinned HttpsSession.
%% Returns (cons updated-session response-record) on success, or nil on error (closing the session socket).
% !caps: !io
% -spec acr_https_session_request(httpssession(), string(), string(), #{K => U} | nil, string(), integer()) -> {httpssession(), httpclientresp()} | nil.
acr_https_session_request(Sess, Method, Path, Headers, Body, TimeoutMs) ->
    https_session_request_impl(Sess, Method, Path, Headers, Body, TimeoutMs).

%% Cleanly closes a persistent pinned HttpsSession with authenticated TLS 1.3 close_notify.
% !caps: !io
% -spec acr_https_session_close(httpssession()) -> boolean().
acr_https_session_close(Sess) ->
    acr_tls:acr_tls_close(httpssession_conn(Sess)).

%% Starts a supervised HTTP/1.1 server with 1..16 listeners on the same bind address.
% !caps: (!io !actors !e)
% -spec acr_http_serve_multi(integer(), fun((httpreq()) -> #{atom() => V}), integer(), httpstartopts() | nil) -> httpserverhandle() | nil.
acr_http_serve_multi(Port, Handler, NAcceptors, Opts) ->
    http_start_impl(
        Port,
        Handler,
        Opts,
        case (NAcceptors < 1) of
            true -> 1;
            false ->
                case (NAcceptors > 16) of
                    true -> 16;
                    false -> NAcceptors
                end
        end,
        true
    ).

%% Sweeps unclaimed checkouts 30 s after their deadline so queued claims have time to land.
%% Checkout reconciliation, explicit release and graceful stop still close immediately.
% local
% !caps: !io
% -spec pool_expire_pending(httppoolpending(), list(pid()), integer(), boolean()) -> httppoolpending().
pool_expire_pending(Pending, Keys, Now, Stop) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Pending;
        false ->
            Entry = maps:get(al_car(Keys), Pending, nil),
            case (al_truthy(Stop) orelse (al_wrap((al_at(Entry, 1) + 30000000000)) =< Now)) of
                true ->
                    acr_net:acr_tcp_close(al_at(Entry, 0)),
                    pool_expire_pending(maps:remove(al_car(Keys), Pending), al_cdr(Keys), Now, Stop);
                false -> pool_expire_pending(Pending, al_cdr(Keys), Now, Stop)
            end
    end.

%% Only manages idle ownership and statistics; no connect/read/write can stall other callers.
%% Full map sweeps run on idle timeout, every 64 messages, or on stats/stop; checkout and
%% full-origin checkin still enforce exact per-entry expiry and pending reconciliation immediately.
% local
% !caps: (!io !actors)
% -spec pool_actor_loop(integer(), integer(), acr_http_client:httppoolidle(), httppoolpending(), integer(), integer(), integer(), integer()) -> atom().
pool_actor_loop(Limit, IdleNs, OldIdle, OldPending, Hits, Misses, SweepCnt, Seq) ->
    Got = receive AlMsg_1 -> AlMsg_1 after 1000 -> nil end,
    Now = acr_net:acr_monotonic_ns(),
    SweepDue = ((Got =:= nil orelse Got =:= []) orelse (SweepCnt >= 63)),
    NextSweep = case al_truthy(SweepDue) of
        true -> 0;
        false -> al_wrap((SweepCnt + 1))
    end,
    Idle = case (al_truthy(SweepDue) andalso (al_len(OldIdle) > 0)) of
        true -> acr_http_client:pool_expire_idle(OldIdle, maps:keys(OldIdle), Now, nil);
        false -> OldIdle
    end,
    Pending = case (al_truthy(SweepDue) andalso (al_len(OldPending) > 0)) of
        true -> pool_expire_pending(OldPending, maps:keys(OldPending), Now, nil);
        false -> OldPending
    end,
    case case (Got =:= nil orelse Got =:= []) of
    true -> nil;
    false -> al_cdr(Got)
end of
        {httppoolcheckout, ReplyTo, Nonce, Key, Deadline} -> Entries = al_map_get_or(Idle, Key, nil),
        Popped = case ((Entries =:= nil orelse Entries =:= []) orelse (Now >= Deadline)) of
            true -> al_cons(nil, Entries);
            false -> acr_http_client:pool_pop_live(Entries, Now)
        end,
        Cached = al_car(Popped),
        RemEntries = al_cdr(Popped),
        Rest = case (Entries =:= nil orelse Entries =:= []) of
            true -> Idle;
            false -> case (RemEntries =:= nil orelse RemEntries =:= []) of
                true -> maps:remove(Key, Idle);
                false -> case ((Cached =:= nil orelse Cached =:= []) andalso (Now >= Deadline)) of
                    true -> Idle;
                    false -> al_put(Idle, Key, RemEntries)
                end
            end
        end,
        PrevPend = al_map_get_or(Pending, ReplyTo, nil),
        Pending1 = case (PrevPend =:= nil orelse PrevPend =:= []) of
            true -> Pending;
            false ->
                acr_net:acr_tcp_close(al_at(PrevPend, 0)),
                maps:remove(ReplyTo, Pending)
        end,
        NextSeq = case (Cached =:= nil orelse Cached =:= []) of
            true -> Seq;
            false -> al_wrap((Seq + 1))
        end,
        NextPending = case (Cached =:= nil orelse Cached =:= []) of
            true -> Pending1;
            false -> al_put(Pending1, ReplyTo, al_vec([Cached, Deadline, NextSeq]))
        end,
        (ReplyTo ! {httppoolsocket, self(), Nonce, case (Cached =:= nil orelse Cached =:= []) of
    true -> 0;
    false -> NextSeq
end, Cached}),
        pool_actor_loop(Limit, IdleNs, Rest, NextPending, Hits, Misses, NextSweep, NextSeq);
        {httppoolclaim, ReplyTo_1, ClaimNonce} -> Cur = al_map_get_or(Pending, ReplyTo_1, nil),
        pool_actor_loop(
            Limit,
            IdleNs,
            Idle,
            case ((not (Cur =:= nil orelse Cur =:= [])) andalso (al_at(Cur, 2) =:= ClaimNonce)) of
                true -> maps:remove(ReplyTo_1, Pending);
                false -> Pending
            end,
            Hits,
            Misses,
            NextSweep,
            Seq
        );
        {httppoolrelease, ReplyTo_2, ClaimNonce_1} -> Cur_1 = al_map_get_or(Pending, ReplyTo_2, nil),
        case ((not (Cur_1 =:= nil orelse Cur_1 =:= [])) andalso (al_at(Cur_1, 2) =:= ClaimNonce_1)) of
            true ->
                acr_net:acr_tcp_close(al_at(Cur_1, 0)),
                pool_actor_loop(Limit, IdleNs, Idle, maps:remove(ReplyTo_2, Pending), Hits, Misses, NextSweep, Seq);
            false -> pool_actor_loop(Limit, IdleNs, Idle, Pending, Hits, Misses, NextSweep, Seq)
        end;
        {httppoolcheckin, ReplyTo_3, Nonce_1, Key_1, Fd, Hit, Miss} -> Entries_1 = al_map_get_or(Idle, Key_1, nil),
        Live = case ((not (Fd =:= nil orelse Fd =:= [])) andalso (IdleNs > 0) andalso (al_len(Entries_1) >= Limit)) of
            true -> acr_http_client:pool_expire_entries(Entries_1, Now, nil);
            false -> Entries_1
        end,
        Retain = ((not (Fd =:= nil orelse Fd =:= [])) andalso (IdleNs > 0) andalso (al_len(Live) < Limit)),
        NextIdle = case al_truthy(Retain) of
            true -> case (Fd =:= nil orelse Fd =:= []) of
                true -> Idle;
                false -> al_put(Idle, Key_1, al_cons(al_cons(Fd, al_wrap((Now + IdleNs))), Live))
            end;
            false -> case ((not (Entries_1 =:= nil orelse Entries_1 =:= [])) andalso (Live =:= nil orelse Live =:= [])) of
                true -> maps:remove(Key_1, Idle);
                false -> case ((not (Entries_1 =:= nil orelse Entries_1 =:= [])) andalso (al_len(Live) < al_len(Entries_1))) of
                    true -> al_put(Idle, Key_1, Live);
                    false -> Idle
                end
            end
        end,
        case ((not (Fd =:= nil orelse Fd =:= [])) andalso (not al_truthy(Retain))) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        (ReplyTo_3 ! {httppoolreturned, self(), Nonce_1}),
        pool_actor_loop(
            Limit,
            IdleNs,
            NextIdle,
            Pending,
            case al_truthy(Hit) of
                true -> al_wrap((Hits + 1));
                false -> Hits
            end,
            case al_truthy(Miss) of
                true -> al_wrap((Misses + 1));
                false -> Misses
            end,
            NextSweep,
            Seq
        );
        {httppoolstats, ReplyTo_4, Nonce_2} -> SIdle = case ((not al_truthy(SweepDue)) andalso (al_len(Idle) > 0)) of
            true -> acr_http_client:pool_expire_idle(Idle, maps:keys(Idle), Now, nil);
            false -> Idle
        end,
        SPending = case ((not al_truthy(SweepDue)) andalso (al_len(Pending) > 0)) of
            true -> pool_expire_pending(Pending, maps:keys(Pending), Now, nil);
            false -> Pending
        end,
        (ReplyTo_4 ! {httppoolcounts, self(), Nonce_2, #{hits => Hits, misses => Misses, idle => acr_http_client:pool_idle_count(SIdle, maps:keys(SIdle))}}),
        pool_actor_loop(Limit, IdleNs, SIdle, SPending, Hits, Misses, 0, Seq);
        {httppoolstop, ReplyTo_5, Nonce_3} -> acr_http_client:pool_expire_idle(Idle, maps:keys(Idle), Now, true),
        pool_expire_pending(Pending, maps:keys(Pending), Now, true),
        (ReplyTo_5 ! {httppoolstopped, self(), Nonce_3}),
        stopped;
        _ -> pool_actor_loop(Limit, IdleNs, Idle, Pending, Hits, Misses, NextSweep, Seq)
    end.

%% Wait up to rem-ms for a matching HttpPoolReply from pool, fast-failing if pool dies mid-RPC (zero leaked monitors).
% local
% !caps: !actors
% -spec pool_await_reply(pid(), integer(), integer(), integer()) -> httppoolreply() | nil.
pool_await_reply(Pool, Nonce, Slice, Rem) ->
    W = case (Rem < Slice) of
        true -> Rem;
        false -> Slice
    end,
    Got = receive
        {httppoolsocket, From, Tag, Cn, Fd} when ((From =:= Pool) andalso (Tag =:= Nonce)) -> {httppoolsocket, From, Tag, Cn, Fd};
        {httppoolreturned, From_1, Tag_1} when ((From_1 =:= Pool) andalso (Tag_1 =:= Nonce)) -> {httppoolreturned, From_1, Tag_1};
        {httppoolcounts, From_2, Tag_2, C} when ((From_2 =:= Pool) andalso (Tag_2 =:= Nonce)) -> {httppoolcounts, From_2, Tag_2, C}
    after W ->
        nil
    end,
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Pool)) of
                true -> pool_await_reply(
                    Pool,
                    Nonce,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {httppoolsocket, From_3, Tag_3, Cn_1, Fd_1} when ((From_3 =:= Pool) andalso (Tag_3 =:= Nonce)) -> {httppoolsocket, From_3, Tag_3, Cn_1, Fd_1};
                    {httppoolreturned, From_4, Tag_4} when ((From_4 =:= Pool) andalso (Tag_4 =:= Nonce)) -> {httppoolreturned, From_4, Tag_4};
                    {httppoolcounts, From_5, Tag_5, C_1} when ((From_5 =:= Pool) andalso (Tag_5 =:= Nonce)) -> {httppoolcounts, From_5, Tag_5, C_1}
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Runs caller-owned I/O and retries a failed cached exchange once, only for GET/HEAD/OPTIONS.
% local
% !caps: (!io !actors)
% -spec pool_caller_exchange(pid(), string(), integer() | nil, string(), integer(), string(), string(), integer()) -> httpclientresp() | nil.
pool_caller_exchange(Pool, Key, Cached, Host, Port, Method, Wire, TimeoutMs) ->
    Clean = ((not (Cached =:= nil orelse Cached =:= [])) andalso
        al_null(acr_net:acr_tcp_read_opt(Cached, 1, 0))),
    Fd = case al_truthy(Clean) of
        true -> Cached;
        false ->
            case (not (Cached =:= nil orelse Cached =:= [])) of
                true -> acr_net:acr_tcp_close(Cached);
                false -> nil
            end,
            acr_net:acr_tcp_connect_opt(Host, Port, TimeoutMs)
    end,
    First = case (Fd =:= nil orelse Fd =:= []) of
        true -> al_vec([nil, nil, nil]);
        false -> acr_http_client:pool_exchange(Fd, Wire, Method, TimeoutMs)
    end,
    Retry = case al_truthy(Clean) of
        true ->
            (((not al_truthy(al_at(First, 2))) orelse al_null(al_at(First, 0))) andalso
                ((Method =:= "GET") orelse (Method =:= "HEAD") orelse (Method =:= "OPTIONS")));
        false -> nil
    end,
    Fresh = case al_truthy(Retry) of
        true ->
            case (not (Fd =:= nil orelse Fd =:= [])) of
                true -> acr_net:acr_tcp_close(Fd);
                false -> nil
            end,
            acr_net:acr_tcp_connect_opt(Host, Port, TimeoutMs);
        false -> Fd
    end,
    Result = case al_truthy(Retry) of
        true ->
            case (Fresh =:= nil orelse Fresh =:= []) of
                true -> al_vec([nil, nil, nil]);
                false -> acr_http_client:pool_exchange(Fresh, Wire, Method, TimeoutMs)
            end;
        false -> First
    end,
    Retain = case (not (Fresh =:= nil orelse Fresh =:= [])) of true -> al_at(Result, 1); false -> nil end,
    Hit = case al_truthy(Clean) of
        true ->
            case al_truthy(al_at(First, 2)) of true -> (not al_null(al_at(First, 0))); false -> nil end;
        false -> nil
    end,
    case ((not (Fresh =:= nil orelse Fresh =:= [])) andalso (not al_truthy(Retain))) of
        true -> acr_net:acr_tcp_close(Fresh);
        false -> nil
    end,
    case (not al_truthy(a___acr_rt_pid_alive(Pool))) of
        true ->
            case (al_truthy(Retain) andalso (not (Fresh =:= nil orelse Fresh =:= []))) of
                true -> acr_net:acr_tcp_close(Fresh);
                false -> nil
            end;
        false ->
            Nonce = acr_net:acr_monotonic_ns(),
            (Pool ! {httppoolcheckin, self(), Nonce, Key, case al_truthy(Retain) of
    true -> Fresh;
    false -> nil
end, Hit, case (not al_truthy(Clean)) of
    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
    _ ->
        Retry
end}),
            case (al_null(pool_await_reply(Pool, Nonce, 25, 2000)) andalso
                al_truthy(Retain) andalso
                (not (Fresh =:= nil orelse Fresh =:= []))) of
                true -> acr_net:acr_tcp_close(Fresh);
                false -> nil
            end
    end,
    al_at(Result, 0).

%% Starts a bounded per-origin idle pool; caller actors perform exchanges concurrently.
% !caps: (!io !actors)
% -spec acr_http_pool_start(integer(), integer()) -> pid().
acr_http_pool_start(MaxIdlePerHost, IdleTimeoutMs) ->
    IdleMs = case ((MaxIdlePerHost =< 0) orelse (IdleTimeoutMs < 0)) of
        true -> 0;
        false -> case (IdleTimeoutMs > 86400000) of
            true -> 86400000;
            false -> IdleTimeoutMs
        end
    end,
    spawn(fun() -> al_apply(fun() -> pool_actor_loop(MaxIdlePerHost, al_wrap((IdleMs * 1000000)), #{}, #{}, 0, 0, 0, 0) end, nil) end).

%% Validates framing, checks out an idle socket, then performs TCP I/O in the caller.
% local
% !caps: (!io !actors)
% -spec pool_request_impl(pid(), string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
pool_request_impl(Pool, Host, Port, Method, Path, Headers, Body, TimeoutMs) ->
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    case ((not al_truthy(a___acr_rt_pid_alive(Pool))) orelse
        (not (al_truthy(http_token_range_p(Method, 0, al_len(Method))) andalso
            al_truthy(wire_atom_p(ReqPath)) andalso
            al_truthy(wire_atom_p(Host)) andalso
            ((Headers =:= nil orelse Headers =:= []) orelse
                al_truthy(acr_http_client:pool_headers_safe_p(Headers, maps:keys(Headers))))))) of
        true -> nil;
        false ->
            Wire = acr_http_client:format_http_request_wire(Host, Port, Method, ReqPath, Headers, Body, true),
            Nonce = acr_net:acr_monotonic_ns(),
            Key = (Host ++ ":" ++ al_str(Port)),
            IoMs = case (TimeoutMs < 0) of
                true -> 15000;
                false -> case (TimeoutMs > 86400000) of
                    true -> 86400000;
                    false -> TimeoutMs
                end
            end,
            Deadline = al_wrap((Nonce + 2000000000)),
            (Pool ! {httppoolcheckout, self(), Nonce, Key, Deadline}),
            Rep = pool_await_reply(Pool, Nonce, 25, 2000),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> nil;
                false ->
                    case Rep of
                        {httppoolsocket, _, _, ClaimNonce, Fd} -> case (acr_net:acr_monotonic_ns() >= al_wrap((Deadline - 50000000))) of
                            true ->
                                case (not (Fd =:= nil orelse Fd =:= [])) of
                                    true -> (Pool ! {httppoolrelease, self(), ClaimNonce});
                                    false -> nil
                                end,
                                nil;
                            false ->
                                case (not (Fd =:= nil orelse Fd =:= [])) of
                                    true -> (Pool ! {httppoolclaim, self(), ClaimNonce});
                                    false -> nil
                                end,
                                pool_caller_exchange(Pool, Key, Fd, Host, Port, Method, Wire, IoMs)
                        end;
                        _ -> nil
                    end
            end
    end.

%% Returns the response or nil; rejects caller Transfer-Encoding, Content-Length and Connection headers.
% !caps: (!io !actors)
% -spec acr_http_pool_request(pid(), string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
acr_http_pool_request(Pool, Host, Port, Method, Path, Headers, Body, TimeoutMs) ->
    pool_request_impl(Pool, Host, Port, Method, Path, Headers, Body, TimeoutMs).

%% Returns counts of reused, newly opened, and currently cached sockets (zero map if pool is stopped).
% !caps: (!io !actors)
% -spec acr_http_pool_stats(pid()) -> #{atom() => integer()}.
acr_http_pool_stats(Pool) ->
    case (not al_truthy(a___acr_rt_pid_alive(Pool))) of
        true -> #{hits => 0, misses => 0, idle => 0};
        false ->
            Nonce = sys_time_ns(),
            (Pool ! {httppoolstats, self(), Nonce}),
            Rep = pool_await_reply(Pool, Nonce, 25, 2000),
            case (Rep =:= nil orelse Rep =:= []) of
                true -> #{hits => 0, misses => 0, idle => 0};
                false ->
                    case Rep of
                        {httppoolcounts, _, _, Counts} -> Counts;
                        _ -> #{hits => 0, misses => 0, idle => 0}
                    end
            end
    end.

%% Stops the pool, releasing idle sockets and consuming its DOWN notice before returning (zero stale mail).
% !caps: (!io !actors)
% -spec acr_http_pool_stop(pid()) -> boolean().
acr_http_pool_stop(Pool) ->
    case (not al_truthy(a___acr_rt_pid_alive(Pool))) of
        true -> nil;
        false ->
            Nonce = sys_time_ns(),
            erlang:monitor(process, Pool),
            (Pool ! {httppoolstop, self(), Nonce}),
            receive
                {httppoolstopped, From, Tag} when ((From =:= Pool) andalso (Tag =:= Nonce)) -> receive
                    [down, P, _] when (P =:= Pool) -> true
                after 2000 ->
                    nil
                end,
                true;
                [down, P_1, _] when (P_1 =:= Pool) -> nil
            after 2000 ->
                nil
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

al_assert(Cond, Kind) ->
    case al_truthy(Cond) of
        true -> ok;
        false -> erlang:error({contract_failed, Kind})
    end.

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

al_nth(I, L) when is_list(L), I >= 0 ->
    case I < length(L) of
        true -> lists:nth(I + 1, L);
        false -> nil
    end;
al_nth(_, _) -> nil.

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

al_sym(S) when is_list(S) -> list_to_atom(S);
al_sym(A) when is_atom(A) -> A.

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

