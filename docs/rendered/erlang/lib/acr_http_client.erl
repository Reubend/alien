% [Alien pure view (erlang) | 36 fns, 2 structs | 20 effectful]
-module(acr_http_client).
-export([format_http_request_wire/7, read_http_response_loop/5, read_http_response_cap/6, http_request_impl/7, tls_read_http_response_loop/5, tls_read_http_response_cap/6, http_ipv4_literal_p/1, http_authority_split/1, https_fetch_pinned_impl/8, tls_connect_safe/4, https_fetch_dial_impl/9, read_http_response_ex/6, tls_read_http_response_ex/6, pool_expire_entries/3, pool_idle_count/2, pool_expire_idle/4, pool_exchange/4, pool_pop_live/2, pool_headers_safe_p/2]).
-export_type([httpclientresp/0, httppoolidle/0]).

%% Typed final response: status, version, raw header lines (name . value) in wire order, the final head's raw byte
%% count, the body, and whether the connection may be pooled (RFC 9112 framing, no bytes past the body).
-record(httprespex, {status, version, header_list, head_bytes, body, keep_alive}).

%% Outcome of an -ex read: tag 'ok (resp set), 'timeout, 'head-too-large, 'body-too-large, 'protocol, 'closed (clean
%% EOF before any response byte), 'reset0 (a read failure before any byte) or 'reset; a detail, the rest and the source.
-record(httpreadex, {tag, why, resp, rest, src}).

%% Parsed HTTP/1.1 client response record returned by plain TCP and TLS 1.3 client readers.
-type httpclientresp() :: #{':body' := string(), ':headers' := #{string() => string() | list(string())}, ':reason' := string(), ':status' := integer(), ':version' := string()}.

%% Each origin has a bounded list of truly idle sockets with monotonic expiries.
-type httppoolidle() :: #{string() => list({integer(), integer()})}.

% module acr_http_client

%% Copies s[i..n) into sb omitting all ASCII whitespace and control bytes (<= 0x20 or 0x7F).
% local
% !unique: Sb: !strbuf
% -spec strip_wire_atom_loop(string(), integer(), integer(), strbuf()) -> string().
strip_wire_atom_loop(S, I, N, Sb) ->
    case (I >= N) of
        true -> strbuf_to_str(Sb);
        false ->
            C = al_at(S, I),
            case ((C =< 32) orelse (C =:= 127)) of
                true -> strip_wire_atom_loop(S, al_wrap((I + 1)), N, Sb);
                false -> strip_wire_atom_loop(S, al_wrap((I + 1)), N, strbuf_push_byte_bang(Sb, C))
            end
    end.

%% Sanitizes a request-line or Host authority atom against CRLF/CTL/space smuggling (zero-copy when already clean).
% local
% -spec sanitize_wire_atom(string()) -> string().
sanitize_wire_atom(S) ->
    case al_truthy(wire_atom_p(S)) of
        true -> S;
        false -> strip_wire_atom_loop(S, 0, al_len(S), strbuf_new(al_len(S)))
    end.

%% Formats a validated HTTP/1.1 request wire message with sanitized request-line, headers, Host, Connection, and
%% Content-Length. Suppresses Content-Length when Transfer-Encoding is already supplied.
% -spec format_http_request_wire(string(), integer(), string(), string(), #{K => U} | nil, string(), boolean()) -> string().
format_http_request_wire(Host, Port, Method, ReqPath, Headers, Body, KeepAlive) ->
    Hdrs = case is_map(Headers) of
        true -> Headers;
        false -> #{}
    end,
    ReqBody = case is_list(Body) of
        true -> Body;
        false -> ""
    end,
    SafeMethod = sanitize_wire_atom(Method),
    SafePath = begin
        Sp = sanitize_wire_atom(ReqPath),
        case (al_len(Sp) > 0) of
            true -> Sp;
            false -> "/"
        end
    end,
    SafeHost = sanitize_wire_atom(Host),
    ReqLine = (SafeMethod ++ " " ++ SafePath ++ " HTTP/1.1\r\n"),
    Ft = format_headers_tracked(Hdrs, maps:keys(Hdrs), [ReqLine], nil, nil, nil, nil, true, nil),
    H1 = al_at(Ft, 0),
    HasCl = al_at(Ft, 1),
    HasConn = al_at(Ft, 2),
    HasTe = al_at(Ft, 3),
    HasHost = al_at(Ft, 4),
    HostHdr = case ((al_len(SafeHost) > 0) andalso
        (bytes_find_byte(SafeHost, 0, 58) >= 0) andalso
        (not (al_at(SafeHost, 0) =:= 91))) of
        true -> ("[" ++ SafeHost ++ "]");
        false -> SafeHost
    end,
    H2 = case al_truthy(HasHost) of
        true -> H1;
        false -> al_cons(("Host: " ++ HostHdr ++ ":" ++ al_str(Port) ++ "\r\n"), H1)
    end,
    H3 = case al_truthy(HasConn) of
        true -> H2;
        false ->
            al_cons(case al_truthy(KeepAlive) of
    true -> "Connection: keep-alive\r\n";
    false -> "Connection: close\r\n"
end, H2)
    end,
    H4 = case (al_truthy(HasCl) orelse
        al_truthy(HasTe) orelse
        ((al_len(ReqBody) =:= 0) andalso ((SafeMethod =:= "GET") orelse (SafeMethod =:= "HEAD")))) of
        true -> H3;
        false -> al_cons(("Content-Length: " ++ al_str(al_len(ReqBody)) ++ "\r\n"), H3)
    end,
    Parts = case (al_len(ReqBody) > 0) of
        true -> [ReqBody | al_cons("\r\n", H4)];
        false -> al_cons("\r\n", H4)
    end,
    bytes_concat(lists:reverse(Parts)).

%% Validates response Transfer-Encoding and Content-Length framing headers per RFC 9110 Section 8.6
%% and RFC 9112 Sections 6.1/6.3, including for bodyless responses (101, 204, 304, HEAD, CONNECT 2xx).
% local
% -spec resp_framing_ok_p(integer(), boolean(), boolean(), string(), boolean(), integer()) -> boolean().
resp_framing_ok_p(Status, Upgrade, HasTe, Te, HasCl, Cl) ->
    case ((al_truthy(Upgrade) orelse (Status =:= 204)) andalso
        (al_truthy(HasTe) orelse al_truthy(HasCl))) of
        true -> nil;
        false -> case (al_truthy(HasTe) andalso al_truthy(HasCl)) of
            true -> nil;
            false -> case (al_truthy(HasTe) andalso (not (http_ascii_lower(http_trim_ows(Te)) =:= "chunked"))) of
                true -> nil;
                false -> case (al_truthy(HasCl) andalso (Cl < 0)) of
                    true -> nil;
                    false -> true
                end
            end
        end
    end.

%% read-http-response-cap with the default 16 MiB response body bound.
% !caps: !io
% -spec read_http_response_loop(integer(), string(), string(), integer(), integer()) -> {httpclientresp() | nil, boolean()}.
read_http_response_loop(Fd, Buf, Method, TimeoutMs, Rem1xx) ->
    read_http_response_cap(Fd, Buf, Method, TimeoutMs, Rem1xx, 16777216).

%% Reads and parses an HTTP/1.1 response from connected socket fd, skipping bounded 1xx interim
%% responses (other than 101 Switching Protocols) per RFC 9110/9112 before parsing the final response;
%% a body (declared or read) over max-body fails the read.
% !caps: !io
% -spec read_http_response_cap(integer(), string(), string(), integer(), integer(), integer()) -> {httpclientresp() | nil, boolean()}.
read_http_response_cap(Fd, Buf, Method, TimeoutMs, Rem1xx, MaxBody) ->
    Hr = read_header_block(Fd, Buf, 65536, TimeoutMs, 0),
    case (not (al_at(Hr, 0) =:= ok)) of
        true -> [nil];
        false ->
            HdrBlock = al_at(Hr, 1),
            Rest0 = al_at(Hr, 2),
            Hblen = al_len(HdrBlock),
            FirstCrlf = string_find(HdrBlock, "\r\n", 0),
            Sline = case (FirstCrlf >= 0) of
                true -> al_sub(HdrBlock, 0, FirstCrlf);
                false -> HdrBlock
            end,
            HdrStart = case (FirstCrlf >= 0) of
                true -> al_wrap((FirstCrlf + 2));
                false -> Hblen
            end,
            Sl = case al_truthy(http_head_framing_ok_p(HdrBlock)) of
                true -> parse_status_line(Sline);
                false -> al_vec([err, "invalid header framing", 0, ""])
            end,
            case (not (al_at(Sl, 0) =:= ok)) of
                true -> [nil];
                false ->
                    Version = al_at(Sl, 1),
                    Status = al_at(Sl, 2),
                    Reason = al_at(Sl, 3),
                    Headers0 = http_parse_headers(HdrBlock, HdrStart, Hblen),
                    Headers = case (Headers0 =:= nil orelse Headers0 =:= []) of
                        true -> #{};
                        false -> Headers0
                    end,
                    HasTe = maps:is_key("transfer-encoding", Headers),
                    Te0 = case al_truthy(HasTe) of
                        true -> maps:get("transfer-encoding", Headers, nil);
                        false -> ""
                    end,
                    Te = case is_list(Te0) of
                        true -> Te0;
                        false -> ""
                    end,
                    HasCl = maps:is_key("content-length", Headers),
                    Cl0 = case al_truthy(HasCl) of
                        true -> maps:get("content-length", Headers, nil);
                        false -> ""
                    end,
                    Cl = case (al_truthy(HasCl) andalso is_list(Cl0)) of
                        true -> http_parse_nonneg_int(Cl0);
                        false -> -1
                    end,
                    IsInterim = ((Status >= 100) andalso (Status < 200) andalso (not (Status =:= 101))),
                    Upgrade = ((Status =:= 101) orelse
                        ((Method =:= "CONNECT") andalso (Status >= 200) andalso (Status < 300))),
                    NoBody = case Upgrade of
                        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                        _ ->
                            ((Method =:= "HEAD") orelse (Status =:= 204) orelse (Status =:= 304))
                    end,
                    case (Headers0 =:= nil orelse Headers0 =:= []) of
                        true -> [nil];
                        false -> case al_truthy(IsInterim) of
                            true -> case (al_truthy(HasTe) orelse al_truthy(HasCl) orelse (Rem1xx =< 0)) of
                                true -> [nil];
                                false -> read_http_response_cap(Fd, Rest0, Method, TimeoutMs, al_wrap((Rem1xx - 1)), MaxBody)
                            end;
                            false -> case (not al_truthy(resp_framing_ok_p(Status, Upgrade, HasTe, Te, HasCl, Cl))) of
                                true -> [nil];
                                false -> case al_truthy(NoBody) of
                                    true -> [#{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => ""}];
                                    false -> Br = case al_truthy(HasTe) of
                                        true -> http_read_chunked(Fd, Rest0, MaxBody, TimeoutMs);
                                        false -> case al_truthy(HasCl) of
                                            true -> case (Cl =< MaxBody) of
                                                true -> http_read_exact_body(Fd, Rest0, Cl, TimeoutMs);
                                                false -> al_vec([err, "invalid content length", ""])
                                            end;
                                            false -> case (al_len(Rest0) > 0) of
                                                true -> read_until_eof_loop(Fd, MaxBody, TimeoutMs, al_len(Rest0), [Rest0]);
                                                false -> read_until_eof_loop(Fd, MaxBody, TimeoutMs, 0, nil)
                                            end
                                        end
                                    end,
                                    case (not (al_at(Br, 0) =:= ok)) of
                                        true -> [nil];
                                        false ->
                                            al_cons(#{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => al_at(Br, 1)}, case (al_truthy(HasTe) orelse al_truthy(HasCl)) of
    true ->
        case (al_len(al_at(Br, 2)) =:= 0) of
            true ->
                case (not (al_truthy(HasTe) andalso (Version =:= "HTTP/1.0"))) of
                    true ->
                        http_should_keep_alive_p(Version, Headers);
                    false -> nil
                end;
            false -> nil
        end;
    false -> nil
end)
                                    end
                                end
                            end
                        end
                    end
            end
    end.

%% Reads and parses an HTTP/1.1 response from connected socket fd, returning response record or nil.
% local
% !caps: !io
% -spec read_http_response(integer(), string(), integer()) -> httpclientresp() | nil.
read_http_response(Fd, Method, TimeoutMs) ->
    al_car(read_http_response_loop(Fd, "", Method, TimeoutMs, 16)).

%% Validates the request target and performs the request for acr-http-request, returning the response or nil.
% !caps: !io
% -spec http_request_impl(string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
http_request_impl(Host, Port, Method, Path, Headers, Body, TimeoutMs) ->
    ReqPath = case (is_list(Path) andalso (al_len(Path) > 0)) of
        true -> Path;
        false -> "/"
    end,
    case (not (is_list(Method) andalso
        al_truthy(http_token_range_p(Method, 0, al_len(Method))) andalso
        al_truthy(wire_atom_p(ReqPath)) andalso
        al_truthy(wire_atom_p(Host)))) of
        true -> nil;
        false -> acr_http_send_request(Host, Port, Method, ReqPath, Headers, Body, TimeoutMs)
    end.

%% Connects, writes one validated HTTP/1.1 request, and reads the response for acr-http-request.
% local
% !caps: !io
% -spec acr_http_send_request(string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
acr_http_send_request(Host, Port, Method, ReqPath, Headers, Body, TimeoutMs) ->
    Fd = acr_net:acr_tcp_connect_opt(Host, Port, TimeoutMs),
    case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false ->
            Wire = format_http_request_wire(Host, Port, Method, ReqPath, Headers, Body, nil),
            Nw = acr_net:acr_tcp_write_opt(Fd, Wire, TimeoutMs),
            case ((Nw =:= nil orelse Nw =:= []) orelse (not (Nw =:= al_len(Wire)))) of
                true ->
                    acr_net:acr_tcp_close(Fd),
                    nil;
                false ->
                    Resp = read_http_response(Fd, Method, TimeoutMs),
                    acr_net:acr_tcp_close(Fd),
                    Resp
            end
    end.

%% tls-read-http-response-cap with the default 16 MiB response body bound.
% !caps: !io
% -spec tls_read_http_response_loop(acr_tls:tlsconnection(), string(), string(), integer(), integer()) -> {atom(), httpclientresp() | nil, string(), acr_tls:tlsconnection()}.
tls_read_http_response_loop(Conn, Buf, Method, TimeoutMs, Rem1xx) ->
    tls_read_http_response_cap(Conn, Buf, Method, TimeoutMs, Rem1xx, 16777216).

%% Reads and parses an HTTP/1.1 response over TLS 1.3, skipping bounded 1xx interim responses
%% (other than 101 Switching Protocols) per RFC 9110/9112; a body over max-body fails the read.
%% Returns #('ok resp next-buf conn1) or #('err nil "" conn1).
% !caps: !io
% -spec tls_read_http_response_cap(acr_tls:tlsconnection(), string(), string(), integer(), integer(), integer()) -> {atom(), httpclientresp() | nil, string(), acr_tls:tlsconnection()}.
tls_read_http_response_cap(Conn, Buf, Method, TimeoutMs, Rem1xx, MaxBody) ->
    case tls_read_header_block(Conn, Buf, 65536, TimeoutMs, 0) of
        _ -> al_vec([err, nil, "", c1]);
        _ -> Hblen = al_len('hdr-block'),
        FirstCrlf = string_find('hdr-block', "\r\n", 0),
        Sline = case (FirstCrlf >= 0) of
            true -> al_sub('hdr-block', 0, FirstCrlf);
            false -> 'hdr-block'
        end,
        HdrStart = case (FirstCrlf >= 0) of
            true -> al_wrap((FirstCrlf + 2));
            false -> Hblen
        end,
        Sl = case al_truthy(http_head_framing_ok_p('hdr-block')) of
            true -> parse_status_line(Sline);
            false -> al_vec([err, "invalid header framing", 0, ""])
        end,
        case (not (al_at(Sl, 0) =:= ok)) of
            true -> al_vec([err, nil, "", c1]);
            false ->
                Version = al_at(Sl, 1),
                Status = al_at(Sl, 2),
                Reason = al_at(Sl, 3),
                Headers0 = http_parse_headers('hdr-block', HdrStart, Hblen),
                Headers = case (Headers0 =:= nil orelse Headers0 =:= []) of
                    true -> #{};
                    false -> Headers0
                end,
                HasTe = maps:is_key("transfer-encoding", Headers),
                Te0 = case al_truthy(HasTe) of
                    true -> maps:get("transfer-encoding", Headers, nil);
                    false -> ""
                end,
                Te = case is_list(Te0) of
                    true -> Te0;
                    false -> ""
                end,
                HasCl = maps:is_key("content-length", Headers),
                Cl0 = case al_truthy(HasCl) of
                    true -> maps:get("content-length", Headers, nil);
                    false -> ""
                end,
                Cl = case (al_truthy(HasCl) andalso is_list(Cl0)) of
                    true -> http_parse_nonneg_int(Cl0);
                    false -> -1
                end,
                IsInterim = ((Status >= 100) andalso (Status < 200) andalso (not (Status =:= 101))),
                Upgrade = ((Status =:= 101) orelse
                    ((Method =:= "CONNECT") andalso (Status >= 200) andalso (Status < 300))),
                NoBody = case Upgrade of
                    AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                    _ ->
                        ((Method =:= "HEAD") orelse (Status =:= 204) orelse (Status =:= 304))
                end,
                case (Headers0 =:= nil orelse Headers0 =:= []) of
                    true -> al_vec([err, nil, "", c1]);
                    false -> case al_truthy(IsInterim) of
                        true -> case (al_truthy(HasTe) orelse al_truthy(HasCl) orelse (Rem1xx =< 0)) of
                            true -> al_vec([err, nil, "", c1]);
                            false -> tls_read_http_response_cap(c1, rest0, Method, TimeoutMs, al_wrap((Rem1xx - 1)), MaxBody)
                        end;
                        false -> case (not al_truthy(resp_framing_ok_p(Status, Upgrade, HasTe, Te, HasCl, Cl))) of
                            true -> al_vec([err, nil, "", c1]);
                            false -> case al_truthy(NoBody) of
                                true -> al_vec([
                                    ok,
                                    #{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => ""},
                                    rest0,
                                    c1
                                ]);
                                false -> case al_truthy(HasTe) of
                                    true -> case tls_read_chunked_loop(c1, rest0, MaxBody, TimeoutMs, 0, nil) of
                                        _ -> al_vec([err, nil, "", c2]);
                                        _ -> al_vec([err, nil, "", c2]);
                                        _ -> al_vec([
                                            ok,
                                            #{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => body},
                                            rest1,
                                            c2
                                        ]);
                                        _ -> nil
                                    end;
                                    false -> case al_truthy(HasCl) of
                                        true -> case (Cl > MaxBody) of
                                            true -> al_vec([err, nil, "", c1]);
                                            false ->
                                                case tls_read_exact_body(c1, rest0, Cl, TimeoutMs) of
                                                    _ -> al_vec([err, nil, "", c2]);
                                                    _ -> al_vec([err, nil, "", c2]);
                                                    _ -> al_vec([
                                                        ok,
                                                        #{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => body},
                                                        rest1,
                                                        c2
                                                    ]);
                                                    _ -> nil
                                                end
                                        end;
                                        false -> Br = case (al_len(rest0) > 0) of
                                            true -> tls_read_until_eof_loop(c1, MaxBody, TimeoutMs, al_len(rest0), [rest0]);
                                            false -> tls_read_until_eof_loop(c1, MaxBody, TimeoutMs, 0, nil)
                                        end,
                                        case Br of
                                            _ -> al_vec([err, nil, "", c2]);
                                            _ -> al_vec([err, nil, "", c2]);
                                            _ -> al_vec([
                                                ok,
                                                #{':status' => Status, ':reason' => Reason, ':version' => Version, ':headers' => Headers, ':body' => body},
                                                rest1,
                                                c2
                                            ]);
                                            _ -> nil
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
        end;
        _ -> nil
    end.

%% Decimal value of s[i, hi), or -1 when any byte is not an ASCII digit.
% local
% -spec dec_val(string(), integer(), integer(), integer()) -> integer().
dec_val(S, I, Hi, Acc) ->
    case (I >= Hi) of
        true -> Acc;
        false -> case ((al_at(S, I) < 48) orelse (al_at(S, I) > 57)) of
            true -> -1;
            false -> dec_val(S, al_wrap((I + 1)), Hi, al_wrap((al_wrap((Acc * 10)) + al_wrap((al_at(S, I) - 48)))))
        end
    end.

%% True when s[lo, hi) is a canonical decimal (1-5 digits, no leading zero) within [min-v, max-v].
% local
% -spec dec_ok_p(string(), integer(), integer(), integer(), integer()) -> boolean().
dec_ok_p(S, Lo, Hi, MinV, MaxV) ->
    N = al_wrap((Hi - Lo)),
    case (N > 0) of
        true ->
            case (N =< 5) of
                true ->
                    case ((N =:= 1) orelse (not (al_at(S, Lo) =:= 48))) of
                        true ->
                            begin
                                V = dec_val(S, Lo, Hi, 0),
                                ((V >= MinV) andalso (V =< MaxV))
                            end;
                        false -> nil
                    end;
                false -> nil
            end;
        false -> nil
    end.

%% True when ip[i..] completes a canonical IPv4 dotted quad.
% local
% -spec ipv4_octets_p(string(), integer(), integer(), integer()) -> boolean().
ipv4_octets_p(Ip, I, N, Parts) ->
    D = bytes_find_byte(Ip, I, 46),
    E = case (D < 0) of
        true -> N;
        false -> D
    end,
    case (not al_truthy(dec_ok_p(Ip, I, E, 0, 255))) of
        true -> nil;
        false -> case (D < 0) of
            true -> (Parts =:= 3);
            false -> case (Parts < 3) of
                true ->
                    ipv4_octets_p(Ip, al_wrap((D + 1)), N, al_wrap((Parts + 1)));
                false -> nil
            end
        end
    end.

%% True when ip is a canonical IPv4 dotted quad (no leading zeros), the only literal ACR TCP and TLS dial verbatim.
% -spec http_ipv4_literal_p(string()) -> boolean().
http_ipv4_literal_p(Ip) ->
    case (al_len(Ip) =< 15) of true -> ipv4_octets_p(Ip, 0, al_len(Ip), 0); false -> nil end.

%% True when every byte of s[i, hi) is an ASCII letter, digit, '.', '-', or '_' (reg-name host byte).
% local
% -spec host_chars_p(string(), integer(), integer()) -> boolean().
host_chars_p(S, I, Hi) ->
    case (I >= Hi) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 48) andalso (C =< 57)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                ((C >= 65) andalso (C =< 90)) orelse
                (C =:= 46) orelse
                (C =:= 45) orelse
                (C =:= 95)) of
                true ->
                    host_chars_p(S, al_wrap((I + 1)), Hi);
                false -> nil
            end
    end.

%% Split a "host[:port]" or "[v6][:port]" authority into (host . port) with brackets stripped and port 0 when
%% absent; host is "" when the authority is invalid (CTL, space, userinfo, path, bad IPv6/port, or over 262 bytes).
% -spec http_authority_split(string()) -> {string(), integer()}.
http_authority_split(A) ->
    N = al_len(A),
    case ((N =:= 0) orelse (N > 262)) of
        true -> al_cons("", 0);
        false -> case (al_at(A, 0) =:= 91) of
            true -> Rb = bytes_find_byte(A, 0, 93),
            Lit = case (Rb > 1) of
                true -> al_sub(A, 0, al_wrap((Rb + 1)));
                false -> ""
            end,
            case (not ((Rb > 1) andalso
                (bytes_find_byte(Lit, 1, 58) >= 0) andalso
                al_truthy(acr_tls:acr_tls_hostname_match(Lit, [Lit], "", true)))) of
                true -> al_cons("", 0);
                false -> case (al_wrap((Rb + 1)) =:= N) of
                    true -> al_cons(al_sub(A, 1, Rb), 0);
                    false -> case ((al_at(A, al_wrap((Rb + 1))) =:= 58) andalso
                        al_truthy(dec_ok_p(A, al_wrap((Rb + 2)), N, 1, 65535))) of
                        true -> al_cons(al_sub(A, 1, Rb), dec_val(A, al_wrap((Rb + 2)), N, 0));
                        false -> al_cons("", 0)
                    end
                end
            end;
            false -> C = bytes_find_byte(A, 0, 58),
            case (C < 0) of
                true -> al_cons(case al_truthy(host_chars_p(A, 0, N)) of
    true -> A;
    false -> ""
end, 0);
                false -> case ((C > 0) andalso
                    al_truthy(host_chars_p(A, 0, C)) andalso
                    al_truthy(dec_ok_p(A, al_wrap((C + 1)), N, 1, 65535))) of
                    true -> al_cons(al_sub(A, 0, C), dec_val(A, al_wrap((C + 1)), N, 0));
                    false -> al_cons("", 0)
                end
            end
        end
    end.

%% Write one request on an established TLS connection, read the response and close the connection.
% local
% !caps: !io
% -spec tls_exchange_once(acr_tls:tlsconnection(), string(), integer(), string(), string(), #{K => U} | nil, string(), integer()) -> httpclientresp() | nil.
tls_exchange_once(Conn, Host, Port, Method, ReqPath, Headers, Body, TimeoutMs) ->
    Wire = format_http_request_wire(Host, Port, Method, ReqPath, Headers, Body, nil),
    C2 = acr_tls:acr_tls_write(Conn, Wire),
    case (C2 =:= nil orelse C2 =:= []) of
        true -> nil;
        false ->
            Rr = tls_read_http_response_loop(C2, "", Method, TimeoutMs, 16),
            acr_tls:acr_tls_close(al_at(Rr, 3)),
            case (al_at(Rr, 0) =:= ok) of
                true -> al_at(Rr, 1);
                false -> nil
            end
    end.

%% True when method and request target are valid for one HTTP/1.1 request line.
% local
% -spec request_target_ok_p(string(), string()) -> boolean().
request_target_ok_p(Method, ReqPath) ->
    case is_list(Method) of
        true ->
            case al_truthy(http_token_range_p(Method, 0, al_len(Method))) of
                true ->
                    wire_atom_p(ReqPath);
                false -> nil
            end;
        false -> nil
    end.

%% Internal implementation of acr-https-fetch-pinned returning (? HttpClientResp).
% !caps: (!io !fs-ro)
% -spec https_fetch_pinned_impl(string(), integer(), string(), string(), #{K => U} | nil, string(), string(), integer()) -> httpclientresp() | nil.
https_fetch_pinned_impl(Host, Port, Method, Path, Headers, Body, ExpectedPub, TimeoutMs) ->
    ReqPath = case (is_list(Path) andalso (al_len(Path) > 0)) of
        true -> Path;
        false -> "/"
    end,
    case (not (al_truthy(request_target_ok_p(Method, ReqPath)) andalso
        al_truthy(wire_atom_p(Host)) andalso
        (al_len(ExpectedPub) =:= 32))) of
        true -> nil;
        false ->
            Conn = acr_tls:acr_tls_connect_pinned(Host, Port, ExpectedPub, TimeoutMs),
            case (Conn =:= nil orelse Conn =:= []) of
                true -> nil;
                false -> tls_exchange_once(Conn, Host, Port, Method, ReqPath, Headers, Body, TimeoutMs)
            end
    end.

%% Fail-closed acr-tls-connect-opts: a CA or client identity load that throws (non-PEM string read as a path,
%% NUL byte, missing or unreadable file) yields nil before any socket is opened instead of unwinding the caller.
% !caps: (!io !fs-ro !try)
% -spec tls_connect_safe(string(), integer(), string(), #{atom() => string()}) -> acr_tls:tlsconnection() | nil.
tls_connect_safe(Host, Port, Sni, Opts) ->
    R = al_try(fun() -> acr_tls:acr_tls_connect_opts(Host, Port, Sni, Opts) end),
    case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
        true -> al_at(R, 1);
        false -> nil
    end.

%% One-shot DNS-rebind-safe HTTPS: dials the canonical IPv4 dial-ip verbatim while sending the non-empty DNS name
%% sni as TLS server name (and as the default Host). tls-opts are acr-tls-connect-opts options that must carry a
%% 32-byte 'pin or a 'ca-pem (checked against sni) and never 'insecure-skip-verify; returns nil (never throws) on
%% bad input before connecting, on an unloadable 'ca-pem or client identity, or on any TLS/HTTP failure.
% !caps: (!io !fs-ro !try)
% -spec https_fetch_dial_impl(string(), integer(), string(), string(), string(), #{K => U} | nil, string(), #{atom() => string()}, integer()) -> httpclientresp() | nil.
https_fetch_dial_impl(DialIp, Port, Sni, Method, Path, Headers, Body, TlsOpts, TimeoutMs) ->
    ReqPath = case (is_list(Path) andalso (al_len(Path) > 0)) of
        true -> Path;
        false -> "/"
    end,
    Pin = al_map_get_or(TlsOpts, pin, ""),
    case (not (al_truthy(request_target_ok_p(Method, ReqPath)) andalso
        al_truthy(http_ipv4_literal_p(DialIp)) andalso
        (Port > 0) andalso
        (Port =< 65535) andalso
        (al_len(Sni) > 0) andalso
        (http_authority_split(Sni) =:= al_cons(Sni, 0)) andalso
        (al_map_get_or(TlsOpts, 'insecure-skip-verify', "false") =:= "false") andalso
        ((al_len(Pin) =:= 32) orelse
            ((Pin =:= "") andalso (al_len(al_map_get_or(TlsOpts, 'ca-pem', "")) > 0))))) of
        true -> nil;
        false ->
            Conn = tls_connect_safe(DialIp, Port, Sni, al_put(TlsOpts, 'timeout-ms', al_str(TimeoutMs))),
            case (Conn =:= nil orelse Conn =:= []) of
                true -> nil;
                false -> tls_exchange_once(Conn, Sni, Port, Method, ReqPath, Headers, Body, TimeoutMs)
            end
    end.

make_httprespex(Status, Version, HeaderList, HeadBytes, Body, KeepAlive) -> #httprespex{status = Status, version = Version, header_list = HeaderList, head_bytes = HeadBytes, body = Body, keep_alive = KeepAlive}.
httprespex_p(X) -> is_record(X, httprespex).
httprespex_status(#httprespex{status = Val}) -> Val.
httprespex_with_status(Rec, Val) -> Rec#httprespex{status = Val}.
httprespex_version(#httprespex{version = Val}) -> Val.
httprespex_with_version(Rec, Val) -> Rec#httprespex{version = Val}.
httprespex_header_list(#httprespex{header_list = Val}) -> Val.
httprespex_with_header_list(Rec, Val) -> Rec#httprespex{header_list = Val}.
httprespex_head_bytes(#httprespex{head_bytes = Val}) -> Val.
httprespex_with_head_bytes(Rec, Val) -> Rec#httprespex{head_bytes = Val}.
httprespex_body(#httprespex{body = Val}) -> Val.
httprespex_with_body(Rec, Val) -> Rec#httprespex{body = Val}.
httprespex_keep_alive(#httprespex{keep_alive = Val}) -> Val.
httprespex_with_keep_alive(Rec, Val) -> Rec#httprespex{keep_alive = Val}.

make_httpreadex(Tag, Why, Resp, Rest, Src) -> #httpreadex{tag = Tag, why = Why, resp = Resp, rest = Rest, src = Src}.
httpreadex_p(X) -> is_record(X, httpreadex).
httpreadex_tag(#httpreadex{tag = Val}) -> Val.
httpreadex_with_tag(Rec, Val) -> Rec#httpreadex{tag = Val}.
httpreadex_why(#httpreadex{why = Val}) -> Val.
httpreadex_with_why(Rec, Val) -> Rec#httpreadex{why = Val}.
httpreadex_resp(#httpreadex{resp = Val}) -> Val.
httpreadex_with_resp(Rec, Val) -> Rec#httpreadex{resp = Val}.
httpreadex_rest(#httpreadex{rest = Val}) -> Val.
httpreadex_with_rest(Rec, Val) -> Rec#httpreadex{rest = Val}.
httpreadex_src(#httpreadex{src = Val}) -> Val.
httpreadex_with_src(Rec, Val) -> Rec#httpreadex{src = Val}.

%% HttpReadEx of a failed -dl read: 'too-large becomes big, a clean EOF or read failure before any byte of the first
%% head becomes 'closed / 'reset0. EOF or transport failure after any response bytes is 'reset.
% local
% -spec ex_fail(dlres(), boolean(), atom()) -> httpreadex().
ex_fail(R, First, Big) ->
    Tg = dlres_tag(R),
    make_httpreadex(
        case (Tg =:= timeout) of
            true -> timeout;
            false -> case (Tg =:= 'too-large') of
                true -> Big;
                false -> case (al_truthy(First) andalso (Tg =:= eof)) of
                    true -> closed;
                    false -> case (al_truthy(First) andalso (Tg =:= err)) of
                        true -> reset0;
                        false -> case ((Tg =:= err) orelse (Tg =:= 'err-partial') orelse (Tg =:= eof) orelse (Tg =:= 'eof-partial')) of
                            true -> reset;
                            false -> protocol
                        end
                    end
                end
            end
        end,
        dlres_data(R),
        nil,
        "",
        dlres_src(R)
    ).

%% Raw (name . OWS-trimmed value) header lines of the validated head blk[i, n) in wire order.
% local
% -spec raw_header_list(string(), integer(), integer(), list({string(), string()})) -> list({string(), string()}).
raw_header_list(Blk, I, N, Acc) ->
    case (I >= N) of
        true -> lists:reverse(Acc);
        false ->
            E0 = string_find(Blk, "\r\n", I),
            E = case ((E0 < 0) orelse (E0 > N)) of
                true -> N;
                false -> E0
            end,
            C = bytes_find_byte(Blk, I, 58),
            raw_header_list(
                Blk,
                al_wrap((E + 2)),
                N,
                case ((C < 0) orelse (C > E)) of
                    true -> Acc;
                    false -> al_cons(al_cons(al_sub(Blk, I, C), http_trim_ows(al_sub(Blk, al_wrap((C + 1)), E))), Acc)
                end
            )
    end.

%% One HTTP/1.1 response from s (buf already buffered) before the absolute monotonic deadline dl: the raw bytes of every
%% interim 1xx head (at most 8; 101 is 'protocol "switching-protocols") and of the final head count against one
%% cumulative max-head cap, enforced before any body byte is parsed or read; the body is capped at max-body.
% !caps: !io
% -spec read_http_response_ex(dlsrc(), string(), string(), integer(), integer(), integer()) -> httpreadex().
read_http_response_ex(S, Buf, Method, Dl, MaxHead, MaxBody) ->
    resp_ex_loop(S, Buf, Method, Dl, MaxHead, MaxBody, 0, 0).

%% read-http-response-ex over a TLS 1.3 connection (the result's source carries the latest connection).
% !caps: !io
% -spec tls_read_http_response_ex(acr_tls:tlsconnection(), string(), string(), integer(), integer(), integer()) -> httpreadex().
tls_read_http_response_ex(Conn, Buf, Method, Dl, MaxHead, MaxBody) ->
    read_http_response_ex(dltls(Conn), Buf, Method, Dl, MaxHead, MaxBody).

%% Head loop of read-http-response-ex: used raw head bytes so far and n interim heads consumed.
% local
% !caps: !io
% -spec resp_ex_loop(dlsrc(), string(), string(), integer(), integer(), integer(), integer(), integer()) -> httpreadex().
resp_ex_loop(S, Buf, Method, Dl, MaxHead, MaxBody, Used, N) ->
    Hr = case (al_wrap((MaxHead - Used)) < 4) of
        true -> make_dlres('too-large', "head too large", "", S);
        false -> read_header_range_dl(S, Buf, "\r\n\r\n", al_wrap((al_wrap((MaxHead - Used)) - 4)), Dl)
    end,
    case (not (dlres_tag(Hr) =:= ok)) of
        true -> ex_fail(Hr, (Used =:= 0), 'head-too-large');
        false ->
            Blk = dlres_data(Hr),
            S1 = dlres_src(Hr),
            Fc0 = string_find(Blk, "\r\n", 0),
            Fc = case (Fc0 < 0) of
                true -> al_len(Blk);
                false -> Fc0
            end,
            Hs = case (Fc0 < 0) of
                true -> al_len(Blk);
                false -> al_wrap((Fc0 + 2))
            end,
            Sl = case al_truthy(http_head_framing_ok_p(Blk)) of
                true -> parse_status_line(al_sub(Blk, 0, Fc));
                false -> al_vec([err, "invalid header framing", 0, ""])
            end,
            Hm = http_parse_headers(Blk, Hs, al_len(Blk)),
            St = al_at(Sl, 2),
            case ((not (al_at(Sl, 0) =:= ok)) orelse (Hm =:= nil orelse Hm =:= [])) of
                true -> make_httpreadex(protocol, "malformed response head", nil, "", S1);
                false -> case (St =:= 101) of
                    true -> make_httpreadex(protocol, "switching-protocols", nil, "", S1);
                    false -> case ((St >= 100) andalso (St < 200)) of
                        true -> case (maps:is_key("transfer-encoding", Hm) orelse maps:is_key("content-length", Hm)) of
                            true -> make_httpreadex(protocol, "framing header in interim response", nil, "", S1);
                            false -> case (N >= 8) of
                                true -> make_httpreadex('head-too-large', "too many interim heads", nil, "", S1);
                                false -> resp_ex_loop(
                                    S1,
                                    dlres_rest(Hr),
                                    Method,
                                    Dl,
                                    MaxHead,
                                    MaxBody,
                                    al_wrap((Used + al_wrap((al_len(Blk) + 4)))),
                                    al_wrap((N + 1))
                                )
                            end
                        end;
                        false -> resp_ex_body(
                            S1,
                            dlres_rest(Hr),
                            Method,
                            Dl,
                            MaxBody,
                            al_at(Sl, 1),
                            St,
                            Hm,
                            raw_header_list(Blk, Hs, al_len(Blk), nil),
                            al_wrap((al_len(Blk) + 4))
                        )
                    end
                end
            end
    end.

%% Body of a final response (RFC 9112 framing: HEAD, 204 and 304 have none; Transfer-Encoding with Content-Length,
%% a non-chunked coding or a bad length is 'protocol; a declared length over max-body fails before any body read).
% local
% !caps: !io
% -spec resp_ex_body(dlsrc(), string(), string(), integer(), integer(), string(), integer(), httpheaders(), list({string(), string()}), integer()) -> httpreadex().
resp_ex_body(S, Rest, Method, Dl, MaxBody, Ver, Status, Hm, Hl, Hb) ->
    HasTe = maps:is_key("transfer-encoding", Hm),
    HasCl = maps:is_key("content-length", Hm),
    Te0 = case al_truthy(HasTe) of
        true -> maps:get("transfer-encoding", Hm, nil);
        false -> ""
    end,
    Te = case is_list(Te0) of
        true -> Te0;
        false -> ""
    end,
    Cl0 = case al_truthy(HasCl) of
        true -> maps:get("content-length", Hm, nil);
        false -> ""
    end,
    Cl = case is_list(Cl0) of
        true -> http_parse_nonneg_int(Cl0);
        false -> -1
    end,
    Connect2xx = ((Method =:= "CONNECT") andalso (Status >= 200) andalso (Status < 300)),
    NoBody = case (Method =:= "HEAD") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (Status =:= 204) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    case (Status =:= 304) of
                        AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3;
                        _ ->
                            Connect2xx
                    end
            end
    end,
    Br = case ((Status =:= 204) andalso (al_truthy(HasTe) orelse al_truthy(HasCl))) of
        true -> make_dlres(bad, "framing header in 204 response", "", S);
        false -> case (al_truthy(Connect2xx) andalso (al_truthy(HasTe) orelse al_truthy(HasCl))) of
            true -> make_dlres(bad, "framing header in CONNECT 2xx response", "", S);
            false -> case (al_truthy(HasTe) andalso al_truthy(HasCl)) of
                true -> make_dlres(bad, "transfer-encoding with content-length", "", S);
                false -> case (al_truthy(HasTe) andalso (not (http_ascii_lower(http_trim_ows(Te)) =:= "chunked"))) of
                    true -> make_dlres(bad, "unsupported transfer encoding", "", S);
                    false -> case (al_truthy(HasCl) andalso (Cl < 0)) of
                        true -> make_dlres(bad, "invalid content length", "", S);
                        false -> case al_truthy(NoBody) of
                            true -> make_dlres(ok, "", Rest, S);
                            false -> case al_truthy(HasTe) of
                                true -> read_chunked_loop_dl(S, Rest, MaxBody, Dl, 0, nil);
                                false -> case (al_truthy(HasCl) andalso (Cl > MaxBody)) of
                                    true -> make_dlres('too-large', "body too large", "", S);
                                    false -> case al_truthy(HasCl) of
                                        true -> read_exact_loop_dl(S, Rest, Cl, Dl);
                                        false -> read_until_eof_dl(
                                            S,
                                            case (Rest =:= "") of
                                                true -> nil;
                                                false -> [Rest]
                                            end,
                                            al_len(Rest),
                                            MaxBody,
                                            Dl
                                        )
                                    end
                                end
                            end
                        end
                    end
                end
            end
        end
    end,
    case (not (dlres_tag(Br) =:= ok)) of
        true -> ex_fail(Br, nil, 'body-too-large');
        false ->
            make_httpreadex(
                ok,
                "",
                make_httprespex(
                    Status,
                    Ver,
                    Hl,
                    Hb,
                    dlres_data(Br),
                    case (not al_truthy(NoBody)) of
                        true ->
                            case (not (Method =:= "CONNECT")) of
                                true ->
                                    case (al_truthy(HasTe) orelse al_truthy(HasCl)) of
                                        true ->
                                            case (al_len(dlres_rest(Br)) =:= 0) of
                                                true ->
                                                    case (not (al_truthy(HasTe) andalso (Ver =:= "HTTP/1.0"))) of
                                                        true ->
                                                            case al_truthy(case dlres_src(Br) of
                                                                _ -> (al_len(acr_tls:acr_tls_read_ahead(c)) =:= 0);
                                                                _ -> true
                                                            end) of
                                                                true ->
                                                                    http_should_keep_alive_p(Ver, Hm);
                                                                false -> nil
                                                            end;
                                                        false -> nil
                                                    end;
                                                false -> nil
                                            end;
                                        false -> nil
                                    end;
                                false -> nil
                            end;
                        false -> nil
                    end
                ),
                dlres_rest(Br),
                dlres_src(Br)
            )
    end.

%% Tail-recursive helper closing expired idle entries in O(1) stack while preserving live entry order.
% local
% !caps: !io
% -spec pool_expire_entries_loop(list({integer(), integer()}), integer(), boolean(), list({integer(), integer()})) -> list({integer(), integer()}).
pool_expire_entries_loop(Entries, Now, Stop, Acc) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_truthy(Stop) orelse (al_cdr(al_car(Entries)) =< Now)) of
            true -> acr_net:acr_tcp_close(al_car(al_car(Entries))),
            pool_expire_entries_loop(al_cdr(Entries), Now, Stop, Acc);
            false -> pool_expire_entries_loop(al_cdr(Entries), Now, Stop, al_cons(al_car(Entries), Acc))
        end
    end.

%% Closes expired entries without probing TCP or waiting for network activity.
% !caps: !io
% -spec pool_expire_entries(list({integer(), integer()}), integer(), boolean()) -> list({integer(), integer()}).
pool_expire_entries(Entries, Now, Stop) ->
    pool_expire_entries_loop(Entries, Now, Stop, nil).

%% Tail-recursive helper summing idle socket counts across origin keys in O(1) stack.
% local
% -spec pool_idle_count_loop(httppoolidle(), list(string()), integer()) -> integer().
pool_idle_count_loop(Idle, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Acc;
        false -> pool_idle_count_loop(Idle, al_cdr(Keys), al_wrap((Acc + al_len(maps:get(al_car(Keys), Idle, nil)))))
    end.

%% Counts sockets rather than origins for the public idle statistic.
% -spec pool_idle_count(httppoolidle(), list(string())) -> integer().
pool_idle_count(Idle, Keys) ->
    pool_idle_count_loop(Idle, Keys, 0).

%% Releases expired sockets during a sweep, or all sockets on graceful stop.
% !caps: !io
% -spec pool_expire_idle(httppoolidle(), list(string()), integer(), boolean()) -> httppoolidle().
pool_expire_idle(Idle, Keys, NowNs, Stop) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Idle;
        false ->
            Key = al_car(Keys),
            Entries = pool_expire_entries(maps:get(Key, Idle, nil), NowNs, Stop),
            pool_expire_idle(
                case (Entries =:= nil orelse Entries =:= []) of
                    true -> maps:remove(Key, Idle);
                    false -> al_put(Idle, Key, Entries)
                end,
                al_cdr(Keys),
                NowNs,
                Stop
            )
    end.

%% Reports write completion separately so stale-cache failures are not counted as hits.
% !caps: !io
% -spec pool_exchange(integer(), string(), string(), integer()) -> {httpclientresp() | nil, boolean(), boolean()}.
pool_exchange(Fd, Wire, Method, TimeoutMs) ->
    _XarT18Tmp320 = acr_net:acr_tcp_write_opt(Fd, Wire, TimeoutMs),
    case (_XarT18Tmp320 =:= nil orelse _XarT18Tmp320 =:= false) of
        true -> al_vec([nil, nil, nil]);
        false ->
            Nw = _XarT18Tmp320,
            case (Nw =:= al_len(Wire)) of
                true ->
                    Result = read_http_response_loop(Fd, "", Method, TimeoutMs, 16),
                    al_vec([al_car(Result), al_cdr(Result), true]);
                false -> al_vec([nil, nil, nil])
            end
    end.

%% Pops the first non-expired idle socket for an origin, closing any expired entries found.
% !caps: !io
% -spec pool_pop_live(list({integer(), integer()}), integer()) -> {integer() | nil, list({integer(), integer()})}.
pool_pop_live(Entries, Now) ->
    case (Entries =:= nil orelse Entries =:= []) of
        true -> [nil];
        false -> case (al_cdr(al_car(Entries)) =< Now) of
            true -> acr_net:acr_tcp_close(al_car(al_car(Entries))),
            pool_pop_live(al_cdr(Entries), Now);
            false -> al_cons(al_car(al_car(Entries)), al_cdr(Entries))
        end
    end.

%% Rejects caller-controlled framing and connection headers, including case aliases and lists.
% -spec pool_headers_safe_p(#{K => U}, list(K)) -> boolean().
pool_headers_safe_p(Headers, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> true;
        false ->
            Name = http_ascii_lower(http_trim_ows(al_str(al_car(Keys)))),
            case (not ((Name =:= "transfer-encoding") orelse
                (Name =:= "content-length") orelse
                (Name =:= "connection"))) of
                true ->
                    pool_headers_safe_p(Headers, al_cdr(Keys));
                false -> nil
            end
    end.

%% Alien semantics helpers

al_truthy(nil) -> false;
al_truthy(false) -> false;
al_truthy(_) -> true.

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

al_try(Thunk) ->
    try {al_vec, [ok, Thunk()]}
    catch _:Reason -> {al_vec, [err, Reason]}
    end.

