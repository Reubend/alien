% [Alien pure view (erlang) | 125 fns, 22 structs | 74 effectful]
% effects: spawn=4
-module(acr_grpc_stream).
-export([grpc_status_name_impl/1, grpc_code_impl/1, gs_decode_frame_impl/1, gs_read_frame_step/3, gs_write_loop_impl/4, tls_opts_ok_impl/3, gs_hs_ms_impl/2, grpc_msgs_bytes/2, mq_empty/0, mq_empty_p/1, mq_push_one/2, mq_push_list/2, mq_pop/1, mq_peek/1, mq_to_list/1, mq_pressure_bytes/1, mq_max_queued_msgs/0, grpc_max_conn_buf/0, grpc_in_buffered/2, grpc_buf_sub/2, grpc_input_empty/0, grpc_input_pending_p/1, grpc_feed_frames/4, grpc_h2_tls_transport/1, grpc_tls_link/1, grpc_h2_start_tls/4, grpc_h2_connect_tls/4, grpc_h2_tls_rekey/2, grpc_call_raw_impl/5, grpc_connect_impl/2, grpc_connect_tls_impl/4, grpc_call_stream_impl/6, grpc_call_impl/6, grpc_rekey_impl/2, grpc_close_impl/1, grpc_stream_connect_opts/4, grpc_stream_connect/2, grpc_stream_connect_tls_opts/6, grpc_stream_connect_tls/4, grpc_open_bidi/5, grpc_open_client_stream/5, grpc_client_send/2, grpc_client_close_send/1, grpc_client_recv_timeout/2, grpc_client_recv/1, grpc_client_cancel/1, grpc_client_finish/1, grpc_stream_rekey/2, grpc_stream_close/1, gs_tls_accept_loop/5, gs_tcp_accept_loop/2]).
-export_type([gshs/0]).

%% An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
%% and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
-record(grpctlslink, {transport, ctl, cipher, alpn, peer_cert}).

%% Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
%% initial response headers, and trailers.
-record(grpcresponse, {status, message, payload, headers, trailers}).

%% A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2.
-record(grpcclient, {h2, transport, ctl, authority, cipher, alpn, peer_cert}).

%% Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
%% received messages in order, initial response headers, and trailers.
-record(grpcstreamresponse, {status, message, messages, headers, trailers}).

%% Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches.
-record(grpcinput, {prefix, size, buffered, blocks, tail, tail_bytes}).

%% Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder.
-record(grpcfeedres, {buf, msgs, err}).

%% O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes.
-record(msgqueue, {front, back, count, bytes}).

%% Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams).
-record(grpcstreamconn, {coord, transport, ctl, authority, cipher, alpn, peer_cert}).

%% Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn.
-record(grpcclientstream, {coord, sid, deadline}).

%% Per-stream state tracked inside the streaming client connection coordinator.
-record(gcstream, {send_win, out, out_off, out_bytes, local_closing, local_closed, recv_win, unacked, headers_done, http_status, interim, clen, recv_bytes, headers, trailers, in_buf, in_msgs, done, status, message, deadline, send_waiter, close_waiter, recv_waiter, finish_waiter}).

%% Complete state of a streaming client connection coordinator.
-record(gcconn, {tr, scheme, authority, dec, enc, streams, next_sid, cont_sid, cont_chunks, cont_es, conn_recv_win, conn_unacked, conn_send_win, peer_init_win, peer_max_frame, peer_max_streams, goaway_in, got_settings, ctl_recv, max_recv, max_send, wbuf}).

%% Result of one outbound DATA drain pass on the streaming client.
-record(gcpass, {st, progressed}).

%% Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy).
%% -type gsreadframe() :: {gsrfok, acr_h2:h2frame(), string(), integer()} | {gsrferr, integer(), string()} | {gsrfeof}.

%% One item received incrementally from a server or client gRPC stream.
%% -type grpcrecvitem() :: {grpcrecvmsg, string()} | {grpcrecveof} | {grpcrecverr, integer(), string()}.

%% One-shot replies isolate late admission, completion and reset messages from the next call.
%% -type grpccallreply() :: {grpccalldone, pid(), acr_h2:h2result()}.

%% Replies sent from the streaming client coordinator back to caller actors.
%% -type gcreply() :: {gcopenres, integer(), integer()} | {gcboolres, integer(), boolean()} | {gcrecvres, integer(), grpcrecvitem()} | {gcfinishres, integer(), grpcstreamresponse()}.

%% Reader flow-control acknowledgement so the client frame reader delivers one frame at a time.
%% -type gcreadack() :: {gcreadnext}.

%% Commands accepted by the streaming client connection coordinator actor.
%% -type gcmsg() :: {gcinframe, acr_h2:h2frame()} | {gcinend, integer(), string()} | {gcopen, string(), #{string() => string()}, integer(), pid(), integer()} | {gcsend, integer(), string(), pid(), integer()} | {gcsendcancel, integer(), integer()} | {gcclosesend, integer(), pid(), integer()} | {gcclosesendcancel, integer(), integer()} | {gcrecv, integer(), pid(), integer()} | {gcrecvcancel, integer(), integer()} | {gccancel, integer()} | {gcfinish, integer(), pid(), integer()} | {gcclose, pid(), integer()}.

%% Messages handled by the server manager actor that owns every live connection.
%% -type gsmgrmsg() :: {gsmgraccept, acr_h2:h2transport(), string(), pid(), integer()} | {gsmgracceptordone} | {gsmgrstop, pid()}.

%% Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close.
%% -type gspoolmsg() :: {gshsdone, pid()}.

%% Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout.
%% -type gsacceptack() :: {gsacceptacked, integer(), boolean()}.

%% Reply from the server manager once shutdown completed.
%% -type gsmgrreply() :: {gsmgrstopped, boolean()}.

%% In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns.
-type gshs() :: #{pid() => integer()}.

% module acr_grpc_stream

make_grpctlslink(Transport, Ctl, Cipher, Alpn, PeerCert) -> #grpctlslink{transport = Transport, ctl = Ctl, cipher = Cipher, alpn = Alpn, peer_cert = PeerCert}.
grpctlslink_p(X) -> is_record(X, grpctlslink).
grpctlslink_transport(#grpctlslink{transport = Val}) -> Val.
grpctlslink_with_transport(Rec, Val) -> Rec#grpctlslink{transport = Val}.
grpctlslink_ctl(#grpctlslink{ctl = Val}) -> Val.
grpctlslink_with_ctl(Rec, Val) -> Rec#grpctlslink{ctl = Val}.
grpctlslink_cipher(#grpctlslink{cipher = Val}) -> Val.
grpctlslink_with_cipher(Rec, Val) -> Rec#grpctlslink{cipher = Val}.
grpctlslink_alpn(#grpctlslink{alpn = Val}) -> Val.
grpctlslink_with_alpn(Rec, Val) -> Rec#grpctlslink{alpn = Val}.
grpctlslink_peer_cert(#grpctlslink{peer_cert = Val}) -> Val.
grpctlslink_with_peer_cert(Rec, Val) -> Rec#grpctlslink{peer_cert = Val}.

make_grpcresponse(Status, Message, Payload, Headers, Trailers) -> #grpcresponse{status = Status, message = Message, payload = Payload, headers = Headers, trailers = Trailers}.
grpcresponse_p(X) -> is_record(X, grpcresponse).
grpcresponse_status(#grpcresponse{status = Val}) -> Val.
grpcresponse_with_status(Rec, Val) -> Rec#grpcresponse{status = Val}.
grpcresponse_message(#grpcresponse{message = Val}) -> Val.
grpcresponse_with_message(Rec, Val) -> Rec#grpcresponse{message = Val}.
grpcresponse_payload(#grpcresponse{payload = Val}) -> Val.
grpcresponse_with_payload(Rec, Val) -> Rec#grpcresponse{payload = Val}.
grpcresponse_headers(#grpcresponse{headers = Val}) -> Val.
grpcresponse_with_headers(Rec, Val) -> Rec#grpcresponse{headers = Val}.
grpcresponse_trailers(#grpcresponse{trailers = Val}) -> Val.
grpcresponse_with_trailers(Rec, Val) -> Rec#grpcresponse{trailers = Val}.

make_grpcclient(H2, Transport, Ctl, Authority, Cipher, Alpn, PeerCert) -> #grpcclient{h2 = H2, transport = Transport, ctl = Ctl, authority = Authority, cipher = Cipher, alpn = Alpn, peer_cert = PeerCert}.
grpcclient_p(X) -> is_record(X, grpcclient).
grpcclient_h2(#grpcclient{h2 = Val}) -> Val.
grpcclient_with_h2(Rec, Val) -> Rec#grpcclient{h2 = Val}.
grpcclient_transport(#grpcclient{transport = Val}) -> Val.
grpcclient_with_transport(Rec, Val) -> Rec#grpcclient{transport = Val}.
grpcclient_ctl(#grpcclient{ctl = Val}) -> Val.
grpcclient_with_ctl(Rec, Val) -> Rec#grpcclient{ctl = Val}.
grpcclient_authority(#grpcclient{authority = Val}) -> Val.
grpcclient_with_authority(Rec, Val) -> Rec#grpcclient{authority = Val}.
grpcclient_cipher(#grpcclient{cipher = Val}) -> Val.
grpcclient_with_cipher(Rec, Val) -> Rec#grpcclient{cipher = Val}.
grpcclient_alpn(#grpcclient{alpn = Val}) -> Val.
grpcclient_with_alpn(Rec, Val) -> Rec#grpcclient{alpn = Val}.
grpcclient_peer_cert(#grpcclient{peer_cert = Val}) -> Val.
grpcclient_with_peer_cert(Rec, Val) -> Rec#grpcclient{peer_cert = Val}.

%% Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
% -spec grpc_status_name_impl(integer()) -> string().
grpc_status_name_impl(Code) ->
    Names = [
        "OK",
        "CANCELLED",
        "UNKNOWN",
        "INVALID_ARGUMENT",
        "DEADLINE_EXCEEDED",
        "NOT_FOUND",
        "ALREADY_EXISTS",
        "PERMISSION_DENIED",
        "RESOURCE_EXHAUSTED",
        "FAILED_PRECONDITION",
        "ABORTED",
        "OUT_OF_RANGE",
        "UNIMPLEMENTED",
        "INTERNAL",
        "UNAVAILABLE",
        "DATA_LOSS",
        "UNAUTHENTICATED"
    ],
    case ((Code >= 0) andalso (Code =< 16)) of
        true -> al_nth(Code, Names);
        false -> ("CODE_" ++ al_str(Code))
    end.

%% Position of name in names from i, or -1.
% local
% -spec code_index(list(atom()), atom(), integer()) -> integer().
code_index(Names, Name, I) ->
    case (Names =:= nil orelse Names =:= []) of
        true -> -1;
        false -> case (al_car(Names) =:= Name) of
            true -> I;
            false -> code_index(al_cdr(Names), Name, al_wrap((I + 1)))
        end
    end.

%% Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
% -spec grpc_code_impl(atom()) -> integer().
grpc_code_impl(Name) ->
    code_index(
        [
            ok,
            cancelled,
            unknown,
            'invalid-argument',
            'deadline-exceeded',
            'not-found',
            'already-exists',
            'permission-denied',
            'resource-exhausted',
            'failed-precondition',
            aborted,
            'out-of-range',
            unimplemented,
            internal,
            unavailable,
            'data-loss',
            unauthenticated
        ],
        Name,
        0
    ).

%% Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
% -spec gs_decode_frame_impl(string()) -> acr_h2:h2framedecoderes().
gs_decode_frame_impl(Buf) ->
    case ((al_len(Buf) >= 13) andalso
        (al_at(Buf, 0) =:= 0) andalso
        (acr_grpc_codec:rd_u16(Buf, 1) =:= 4) andalso
        (al_at(Buf, 3) =:= 8) andalso
        ((acr_grpc_codec:rd_u32(Buf, 9) band 2147483647) =:= 0)) of
        true ->
            acr_h2:h2frameok(
                acr_h2:make_h2frame(
                    8,
                    al_at(Buf, 4),
                    (acr_grpc_codec:rd_u32(Buf, 5) band 2147483647),
                    al_sub(Buf, 9, 13)
                ),
                al_sub(Buf, 13, al_len(Buf))
            );
        false -> acr_h2:acr_h2_decode_frame(Buf, 16384)
    end.

%% Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF.
% local
% !caps: (!io !actors !try)
% -spec gs_gather_at_least(acr_h2:h2transport(), list(string()), integer(), integer()) -> string() | nil.
gs_gather_at_least(Tr, Chunks, Got, Need) ->
    case (Got >= Need) of
        true ->
            case al_null(al_cdr(Chunks)) of
                true -> al_car(Chunks);
                false -> bytes_concat(lists:reverse(Chunks))
            end;
        false ->
            Chunk = acr_grpc_tls:tr_read(Tr, 65536),
            case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
                true -> nil;
                false -> gs_gather_at_least(Tr, al_cons(Chunk, Chunks), al_wrap((Got + al_len(Chunk))), Need)
            end
    end.

%% Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
%% compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
% !caps: (!io !actors !try)
% -spec gs_read_frame_step(acr_h2:h2transport(), string(), integer()) -> gsreadframe().
gs_read_frame_step(Tr, Buf, Off) ->
    Blen = al_len(Buf),
    Avail = al_wrap((Blen - Off)),
    case (Avail < 9) of
        true ->
            Nb = gs_gather_at_least(
                Tr,
                case (Avail =:= 0) of
                    true -> nil;
                    false ->
                        [
                            case (Off =:= 0) of
                                true -> Buf;
                                false -> al_sub(Buf, Off, Blen)
                            end
                        ]
                end,
                Avail,
                9
            ),
            case (Nb =:= nil orelse Nb =:= []) of
                true -> {gsrfeof};
                false -> gs_read_frame_step(Tr, Nb, 0)
            end;
        false ->
            Plen = acr_h2_hpack:read_u24_be(Buf, Off),
            Ftype = al_at(Buf, al_wrap((Off + 3))),
            Flags = al_at(Buf, al_wrap((Off + 4))),
            Sid = acr_h2_hpack:read_u31_be(Buf, al_wrap((Off + 5))),
            case (Plen > 16384) of
                true -> {gsrferr, 6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE"};
                false ->
                    Need = al_wrap((9 + Plen)),
                    case (Avail < Need) of
                        true ->
                            Nb_1 = gs_gather_at_least(
                                Tr,
                                [
                                    case (Off =:= 0) of
                                        true -> Buf;
                                        false -> al_sub(Buf, Off, Blen)
                                    end
                                ],
                                Avail,
                                Need
                            ),
                            case (Nb_1 =:= nil orelse Nb_1 =:= []) of
                                true -> {gsrfeof};
                                false -> gs_read_frame_step(Tr, Nb_1, 0)
                            end;
                        false ->
                            Pstart = al_wrap((Off + 9)),
                            Next = al_wrap((Off + Need)),
                            Payload = case (Plen =:= 0) of
                                true -> "";
                                false -> al_sub(Buf, Pstart, Next)
                            end,
                            Nbuf = case (Next =:= Blen) of
                                true -> "";
                                false -> Buf
                            end,
                            Noff = case (Next =:= Blen) of
                                true -> 0;
                                false -> Next
                            end,
                            Frame = acr_h2:make_h2frame(Ftype, Flags, Sid, Payload),
                            case ((Ftype =:= 8) andalso (Plen =:= 4) andalso (acr_h2_hpack:read_u31_be(Payload, 0) =:= 0)) of
                                true -> {gsrfok, Frame, Nbuf, Noff};
                                false ->
                                    _XarT18Tmp807 = acr_h2_hpack:validate_h2_frame(Frame),
                                    case (_XarT18Tmp807 =:= nil orelse _XarT18Tmp807 =:= false) of
                                        true -> {gsrfok, Frame, Nbuf, Noff};
                                        false ->
                                            Verr = _XarT18Tmp807,
                                            {gsrferr, al_car(Verr), al_cdr(Verr)}
                                    end
                            end
                    end
            end
    end.

%% Write data from off in 256 KiB chunks, each under its own ms budget.
% !caps: (!io !actors !try)
% -spec gs_write_loop_impl(acr_h2:h2transport(), string(), integer(), integer()) -> boolean().
gs_write_loop_impl(Tr, Data, Off, Ms) ->
    case (Off >= al_len(Data)) of
        true -> true;
        false ->
            End = acr_grpc_codec:imin(al_len(Data), al_wrap((Off + 262144))),
            case al_truthy(acr_grpc_tls:tr_write_all(Tr, al_sub(Data, Off, End), Ms)) of
                true ->
                    gs_write_loop_impl(Tr, Data, End, Ms);
                false -> nil
            end
    end.

%% True for a TLS option value naming a supported key kind and cipher preference.
% -spec tls_opts_ok_impl(string(), string(), #{atom() => string()}) -> boolean().
tls_opts_ok_impl(Key, CertDer, Topts) ->
    Kk = al_map_get_or(Topts, 'key-kind', "ed25519"),
    Cp = al_map_get_or(Topts, 'cipher-pref', ""),
    ((al_len(Key) =:= 32) andalso
        (al_len(CertDer) > 0) andalso
        ((Kk =:= "ed25519") orelse (Kk =:= "p256")) andalso
        ((Cp =:= "") orelse (Cp =:= "aes128gcm") orelse (Cp =:= "chacha20"))).

%% Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed.
% -spec gs_hs_ms_impl(#{atom() => string()}, integer()) -> integer().
gs_hs_ms_impl(Topts, Dflt) ->
    S = al_map_get_or(Topts, 'timeout-ms', ""),
    case (not maps:is_key('timeout-ms', Topts)) of
        true -> Dflt;
        false -> case ((al_len(S) =:= 0) orelse (al_len(S) > 9)) of
            true -> -1;
            false -> acr_grpc_codec:parse_digits(S, 0, al_len(S), 0)
        end
    end.

make_grpcstreamresponse(Status, Message, Messages, Headers, Trailers) -> #grpcstreamresponse{status = Status, message = Message, messages = Messages, headers = Headers, trailers = Trailers}.
grpcstreamresponse_p(X) -> is_record(X, grpcstreamresponse).
grpcstreamresponse_status(#grpcstreamresponse{status = Val}) -> Val.
grpcstreamresponse_with_status(Rec, Val) -> Rec#grpcstreamresponse{status = Val}.
grpcstreamresponse_message(#grpcstreamresponse{message = Val}) -> Val.
grpcstreamresponse_with_message(Rec, Val) -> Rec#grpcstreamresponse{message = Val}.
grpcstreamresponse_messages(#grpcstreamresponse{messages = Val}) -> Val.
grpcstreamresponse_with_messages(Rec, Val) -> Rec#grpcstreamresponse{messages = Val}.
grpcstreamresponse_headers(#grpcstreamresponse{headers = Val}) -> Val.
grpcstreamresponse_with_headers(Rec, Val) -> Rec#grpcstreamresponse{headers = Val}.
grpcstreamresponse_trailers(#grpcstreamresponse{trailers = Val}) -> Val.
grpcstreamresponse_with_trailers(Rec, Val) -> Rec#grpcstreamresponse{trailers = Val}.

make_grpcinput(Prefix, Size, Buffered, Blocks, Tail, TailBytes) -> #grpcinput{prefix = Prefix, size = Size, buffered = Buffered, blocks = Blocks, tail = Tail, tail_bytes = TailBytes}.
grpcinput_p(X) -> is_record(X, grpcinput).
grpcinput_prefix(#grpcinput{prefix = Val}) -> Val.
grpcinput_with_prefix(Rec, Val) -> Rec#grpcinput{prefix = Val}.
grpcinput_size(#grpcinput{size = Val}) -> Val.
grpcinput_with_size(Rec, Val) -> Rec#grpcinput{size = Val}.
grpcinput_buffered(#grpcinput{buffered = Val}) -> Val.
grpcinput_with_buffered(Rec, Val) -> Rec#grpcinput{buffered = Val}.
grpcinput_blocks(#grpcinput{blocks = Val}) -> Val.
grpcinput_with_blocks(Rec, Val) -> Rec#grpcinput{blocks = Val}.
grpcinput_tail(#grpcinput{tail = Val}) -> Val.
grpcinput_with_tail(Rec, Val) -> Rec#grpcinput{tail = Val}.
grpcinput_tail_bytes(#grpcinput{tail_bytes = Val}) -> Val.
grpcinput_with_tail_bytes(Rec, Val) -> Rec#grpcinput{tail_bytes = Val}.

make_grpcfeedres(Buf, Msgs, Err) -> #grpcfeedres{buf = Buf, msgs = Msgs, err = Err}.
grpcfeedres_p(X) -> is_record(X, grpcfeedres).
grpcfeedres_buf(#grpcfeedres{buf = Val}) -> Val.
grpcfeedres_with_buf(Rec, Val) -> Rec#grpcfeedres{buf = Val}.
grpcfeedres_msgs(#grpcfeedres{msgs = Val}) -> Val.
grpcfeedres_with_msgs(Rec, Val) -> Rec#grpcfeedres{msgs = Val}.
grpcfeedres_err(#grpcfeedres{err = Val}) -> Val.
grpcfeedres_with_err(Rec, Val) -> Rec#grpcfeedres{err = Val}.

%% Sum of byte lengths across a list of decoded messages.
% -spec grpc_msgs_bytes(list(string()), integer()) -> integer().
grpc_msgs_bytes(Msgs, Acc) ->
    case (Msgs =:= nil orelse Msgs =:= []) of
        true -> Acc;
        false -> grpc_msgs_bytes(al_cdr(Msgs), al_wrap((Acc + al_len(al_car(Msgs)))))
    end.

make_msgqueue(Front, Back, Count, Bytes) -> #msgqueue{front = Front, back = Back, count = Count, bytes = Bytes}.
msgqueue_p(X) -> is_record(X, msgqueue).
msgqueue_front(#msgqueue{front = Val}) -> Val.
msgqueue_with_front(Rec, Val) -> Rec#msgqueue{front = Val}.
msgqueue_back(#msgqueue{back = Val}) -> Val.
msgqueue_with_back(Rec, Val) -> Rec#msgqueue{back = Val}.
msgqueue_count(#msgqueue{count = Val}) -> Val.
msgqueue_with_count(Rec, Val) -> Rec#msgqueue{count = Val}.
msgqueue_bytes(#msgqueue{bytes = Val}) -> Val.
msgqueue_with_bytes(Rec, Val) -> Rec#msgqueue{bytes = Val}.

%% Construct an empty MsgQueue.
% -spec mq_empty() -> msgqueue().
mq_empty() ->
    make_msgqueue(nil, nil, 0, 0).

%% True when MsgQueue q holds no messages.
% -spec mq_empty_p(msgqueue()) -> boolean().
mq_empty_p(Q) ->
    (msgqueue_count(Q) =:= 0).

%% Push one message onto the back of q in O(1).
% -spec mq_push_one(msgqueue(), string()) -> msgqueue().
mq_push_one(Q, M) ->
    make_msgqueue(
        msgqueue_front(Q),
        al_cons(M, msgqueue_back(Q)),
        al_wrap((msgqueue_count(Q) + 1)),
        al_wrap((msgqueue_bytes(Q) + al_len(M)))
    ).

%% Push a list of newly decoded messages (in chronological order) onto q in O(k).
% -spec mq_push_list(msgqueue(), list(string())) -> msgqueue().
mq_push_list(Q, Ms) ->
    case (Ms =:= nil orelse Ms =:= []) of
        true -> Q;
        false -> mq_push_list(mq_push_one(Q, al_car(Ms)), al_cdr(Ms))
    end.

%% Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q).
% -spec mq_pop(msgqueue()) -> {string() | nil, msgqueue()}.
mq_pop(Q) ->
    Fr = msgqueue_front(Q),
    Bk = msgqueue_back(Q),
    case (not (Fr =:= nil orelse Fr =:= [])) of
        true -> M = al_car(Fr),
        al_cons(M, make_msgqueue(
    al_cdr(Fr),
    Bk,
    al_wrap((msgqueue_count(Q) - 1)),
    al_wrap((msgqueue_bytes(Q) - al_len(M)))
));
        false -> case (not (Bk =:= nil orelse Bk =:= [])) of
            true -> Rev = lists:reverse(Bk),
            M_1 = al_car(Rev),
            al_cons(M_1, make_msgqueue(
    al_cdr(Rev),
    nil,
    al_wrap((msgqueue_count(Q) - 1)),
    al_wrap((msgqueue_bytes(Q) - al_len(M_1)))
));
            false -> al_cons(nil, Q)
        end
    end.

%% Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q).
% -spec mq_peek(msgqueue()) -> {string() | nil, msgqueue()}.
mq_peek(Q) ->
    Fr = msgqueue_front(Q),
    Bk = msgqueue_back(Q),
    case (not (Fr =:= nil orelse Fr =:= [])) of
        true -> al_cons(al_car(Fr), Q);
        false -> case (not (Bk =:= nil orelse Bk =:= [])) of
            true -> Rev = lists:reverse(Bk),
            al_cons(al_car(Rev), make_msgqueue(Rev, nil, msgqueue_count(Q), msgqueue_bytes(Q)));
            false -> al_cons(nil, Q)
        end
    end.

%% Materialize all queued messages in FIFO order.
% -spec mq_to_list(msgqueue()) -> list(string()).
mq_to_list(Q) ->
    (msgqueue_front(Q) ++ lists:reverse(msgqueue_back(Q))).

%% Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead.
% -spec mq_pressure_bytes(msgqueue()) -> integer().
mq_pressure_bytes(Q) ->
    al_wrap((msgqueue_bytes(Q) + al_wrap((msgqueue_count(Q) * 64)))).

%% Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld.
% -spec mq_max_queued_msgs() -> integer().
mq_max_queued_msgs() ->
    4096.

%% Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2).
% -spec grpc_max_conn_buf() -> integer().
grpc_max_conn_buf() ->
    16777216.

%% Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead).
% -spec grpc_in_buffered(grpcinput(), msgqueue()) -> integer().
grpc_in_buffered(Buf, Mq) ->
    al_wrap((al_wrap((al_len(grpcinput_prefix(Buf)) + grpcinput_buffered(Buf))) + al_wrap((msgqueue_bytes(Mq) + al_wrap((msgqueue_count(Mq) * 64)))))).

%% Subtract released bytes from a connection buffer counter, clamping at zero.
% -spec grpc_buf_sub(integer(), integer()) -> integer().
grpc_buf_sub(Cur, Delta) ->
    N = al_wrap((Cur - Delta)),
    case (N > 0) of
        true -> N;
        false -> 0
    end.

%% Start at a message boundary with no retained bytes.
% -spec grpc_input_empty() -> grpcinput().
grpc_input_empty() ->
    make_grpcinput("", -1, 0, nil, nil, 0).

%% True for an unfinished prefix or payload (including a parsed prefix with no payload yet).
% -spec grpc_input_pending_p(grpcinput()) -> boolean().
grpc_input_pending_p(In) ->
    ((grpcinput_size(In) >= 0) orelse (al_len(grpcinput_prefix(In)) > 0)).

%% Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
%% 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
% local
% -spec input_push(grpcinput(), string()) -> grpcinput().
input_push(In, Piece) ->
    Tail = grpcinput_tail(In),
    Blocks = grpcinput_blocks(In),
    Pending = al_wrap((grpcinput_tail_bytes(In) + al_len(Piece))),
    Total = al_wrap((grpcinput_buffered(In) + al_len(Piece))),
    Size = grpcinput_size(In),
    case (Pending < 4096) of
        true -> make_grpcinput("", Size, Total, Blocks, al_cons(Piece, Tail), Pending);
        false ->
            Block = case (Tail =:= nil orelse Tail =:= []) of
                true -> Piece;
                false -> bytes_concat(lists:reverse(al_cons(Piece, Tail)))
            end,
            make_grpcinput("", Size, Total, al_cons(Block, Blocks), nil, 0)
    end.

%% Flatten an entire payload once. Unfragmented messages need only the final slice.
% local
% -spec input_finish(grpcinput(), string()) -> string().
input_finish(In, Last) ->
    Blocks = grpcinput_blocks(In),
    Tail = grpcinput_tail(In),
    case ((Blocks =:= nil orelse Blocks =:= []) andalso (Tail =:= nil orelse Tail =:= [])) of
        true -> Last;
        false -> bytes_concat((lists:reverse(Blocks) ++ lists:reverse(al_cons(Last, Tail))))
    end.

%% Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments.
% local
% -spec feed_loop(grpcinput(), string(), integer(), integer(), list(string())) -> grpcfeedres().
feed_loop(In, Chunk, Off, MaxRecv, Acc) ->
    Size = grpcinput_size(In),
    Avail = al_wrap((al_len(Chunk) - Off)),
    case (Avail =:= 0) of
        true -> make_grpcfeedres(In, lists:reverse(Acc), nil);
        false -> case (Size < 0) of
            true -> Prefix = grpcinput_prefix(In),
            Need = al_wrap((5 - al_len(Prefix))),
            case (Avail < Need) of
                true ->
                    make_grpcfeedres(
                        make_grpcinput((Prefix ++ al_sub(Chunk, Off, al_len(Chunk))), -1, 0, nil, nil, 0),
                        lists:reverse(Acc),
                        nil
                    );
                false ->
                    End = al_wrap((Off + Need)),
                    Buf = case (Need =:= 5) of
                        true -> Chunk;
                        false -> (Prefix ++ al_sub(Chunk, Off, End))
                    end,
                    Start = case (Need =:= 5) of
                        true -> Off;
                        false -> 0
                    end,
                    Mlen = acr_grpc_codec:rd_u32(Buf, al_wrap((Start + 1))),
                    case (not (al_at(Buf, Start) =:= 0)) of
                        true -> make_grpcfeedres(
                            grpc_input_empty(),
                            lists:reverse(Acc),
                            al_cons(13, "compressed message without grpc-encoding")
                        );
                        false -> case (Mlen > MaxRecv) of
                            true -> make_grpcfeedres(
                                grpc_input_empty(),
                                lists:reverse(Acc),
                                al_cons(8, "message exceeds max receive message size")
                            );
                            false -> case (Mlen =:= 0) of
                                true -> feed_loop(grpc_input_empty(), Chunk, End, MaxRecv, al_cons("", Acc));
                                false -> feed_loop(make_grpcinput("", Mlen, 0, nil, nil, 0), Chunk, End, MaxRecv, Acc)
                            end
                        end
                    end
            end;
            false -> Need_1 = al_wrap((Size - grpcinput_buffered(In))),
            case (Avail < Need_1) of
                true -> make_grpcfeedres(input_push(In, al_sub(Chunk, Off, al_len(Chunk))), lists:reverse(Acc), nil);
                false ->
                    End_1 = al_wrap((Off + Need_1)),
                    feed_loop(
                        grpc_input_empty(),
                        Chunk,
                        End_1,
                        MaxRecv,
                        al_cons(input_finish(In, al_sub(Chunk, Off, End_1)), Acc)
                    )
            end
        end
    end.

%% Decode all complete messages and reject an unfinished prefix or payload on END_STREAM.
% -spec grpc_feed_frames(grpcinput(), string(), integer(), boolean()) -> grpcfeedres().
grpc_feed_frames(Buf, Chunk, MaxRecv, Es) ->
    R = feed_loop(Buf, Chunk, 0, MaxRecv, nil),
    case (al_null(grpcfeedres_err(R)) andalso
        al_truthy(Es) andalso
        al_truthy(grpc_input_pending_p(grpcfeedres_buf(R)))) of
        true ->
            make_grpcfeedres(
                grpc_input_empty(),
                grpcfeedres_msgs(R),
                al_cons(13, "truncated grpc message frame")
            );
        false -> R
    end.

%% Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live.
% !caps: (!io !actors !try)
% -spec grpc_h2_tls_transport(acr_tls:tlsconnection()) -> acr_h2:h2transport() | nil.
grpc_h2_tls_transport(Conn) ->
    case (acr_tls:acr_tls_alpn(Conn) =:= "h2") of
        true ->
            Sp = acr_grpc_tls:tls_split(Conn),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false -> al_car(Sp)
            end;
        false ->
            acr_tls:acr_tls_close(Conn),
            nil
    end.

%% Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2".
% !caps: (!io !actors !try)
% -spec grpc_tls_link(acr_tls:tlsconnection() | nil) -> grpctlslink() | nil.
grpc_tls_link(Conn) ->
    case (Conn =:= nil orelse Conn =:= []) of
        true -> nil;
        false -> case (not (acr_tls:acr_tls_alpn(Conn) =:= "h2")) of
            true -> acr_tls:acr_tls_close(Conn),
            nil;
            false -> Sp = acr_grpc_tls:tls_split(Conn),
            case (Sp =:= nil orelse Sp =:= []) of
                true -> nil;
                false ->
                    make_grpctlslink(
                        al_car(Sp),
                        al_cdr(Sp),
                        acr_tls:acr_tls_cipher(Conn),
                        acr_tls:acr_tls_alpn(Conn),
                        acr_tls:acr_tls_peer_cert(Conn)
                    )
            end
        end
    end.

%% Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_h2_start_tls(integer(), string(), string(), #{atom() => string()}) -> grpctlslink() | nil.
grpc_h2_start_tls(Lfd, CertDer, Key, Opts) ->
    grpc_tls_link(acr_tls:acr_tls_accept_opts(Lfd, CertDer, Key, al_put(Opts, alpn, "h2"))).

%% Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_h2_connect_tls(string(), integer(), string(), #{atom() => string()}) -> grpctlslink() | nil.
grpc_h2_connect_tls(Host, Port, Sni, Opts) ->
    grpc_tls_link(acr_tls:acr_tls_connect_opts(Host, Port, Sni, al_put(Opts, alpn, "h2"))).

%% Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
% !caps: !actors
% -spec grpc_h2_tls_rekey(pid(), boolean()) -> boolean().
grpc_h2_tls_rekey(Ctl, RequestPeer) ->
    (Ctl ! acr_grpc_tls:grpctlskeyupdate(RequestPeer)),
    true.

%% Build a failed GrpcStreamResponse for paths with neither messages nor metadata.
% local
% -spec stream_err(integer(), string()) -> grpcstreamresponse().
stream_err(Code, Detail) ->
    make_grpcstreamresponse(Code, Detail, nil, #{}, #{}).

%% True when any decoded frame sets the compressed flag.
% local
% -spec frames_compressed(list(acr_proto:grpcframe())) -> boolean().
frames_compressed(Fs) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> nil;
        false -> case al_truthy(acr_proto:grpcframe_compressed(al_car(Fs))) of
            true -> true;
            false -> frames_compressed(al_cdr(Fs))
        end
    end.

%% Payloads of decoded frames in order.
% local
% -spec frame_payloads(list(acr_proto:grpcframe()), list(string())) -> list(string()).
frame_payloads(Fs, Acc) ->
    case (Fs =:= nil orelse Fs =:= []) of
        true -> lists:reverse(Acc);
        false -> frame_payloads(al_cdr(Fs), al_cons(acr_proto:grpcframe_payload(al_car(Fs)), Acc))
    end.

%% Interpret gRPC status and message framing from an H2Result.
% local
% -spec interpret_h2(acr_h2:h2result()) -> grpcstreamresponse().
interpret_h2(Res) ->
    case Res of
        _ -> Headers = acr_grpc_codec:md_decode(hdrs),
        Trailers = acr_grpc_codec:md_decode(trl),
        Src = case ((al_len(trl) =:= 0) andalso (al_len(body) =:= 0)) of
            true -> hdrs;
            false -> trl
        end,
        Code = acr_grpc_codec:parse_status(al_map_get_or(Src, "grpc-status", "")),
        Msg = acr_grpc_codec:grpc_pct_decode(al_map_get_or(Src, "grpc-message", "")),
        case ((not (status =:= 200)) andalso ((Code < 0) orelse (Code =:= 0))) of
            true -> make_grpcstreamresponse(
                acr_grpc_codec:grpc_http_status_to_code(status),
                ("HTTP status " ++ al_str(status)),
                nil,
                Headers,
                Trailers
            );
            false -> case ((not al_truthy(acr_grpc_codec:grpc_content_type_p(al_map_get_or(hdrs, "content-type", "")))) andalso
                ((Code < 0) orelse (Code =:= 0))) of
                true -> make_grpcstreamresponse(2, "invalid response content-type", nil, Headers, Trailers);
                false -> case (Code < 0) of
                    true -> make_grpcstreamresponse(13, "missing or malformed grpc-status", nil, Headers, Trailers);
                    false -> case acr_proto:grpc_decode_stream(body) of
                        _ -> make_grpcstreamresponse(13, ("malformed grpc response frame: " ++ e), nil, Headers, Trailers);
                        _ -> case al_truthy(frames_compressed(frames)) of
                            true -> make_grpcstreamresponse(13, "compressed message without grpc-encoding", nil, Headers, Trailers);
                            false -> make_grpcstreamresponse(Code, Msg, frame_payloads(frames, nil), Headers, Trailers)
                        end;
                        _ -> nil
                    end
                end
            end
        end;
        _ -> stream_err(
            case (code =:= 8) of
                true -> 1;
                false -> case (code =:= 7) of
                    true -> 14;
                    false -> 13
                end
            end,
            ("stream reset (HTTP/2 error " ++ al_str(code) ++ ")")
        );
        _ -> stream_err(14, ("connection GOAWAY (HTTP/2 error " ++ al_str(code) ++ ")"));
        _ -> case (detail =:= "request timeout") of
            true -> stream_err(4, "deadline exceeded");
            false -> stream_err(14, detail)
        end;
        _ -> nil
    end.

%% Perform one H2 request bounded by monotonic deadline until, cancelling on timeout.
% local
% !caps: (!io !actors)
% -spec call_h2(acr_h2:h2client(), string(), string(), #{string() => string()}, boolean(), integer()) -> acr_h2:h2result().
call_h2(Client, Path, Body, Md, TimeoutP, Until) ->
    Left = acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()),
    case (Left =:= 0) of
        true -> acr_h2:h2err("request timeout");
        false ->
            Handle = acr_h2:acr_h2_request_async_within(
                Client,
                "POST",
                Path,
                acr_grpc_codec:call_headers(
                    Md,
                    case al_truthy(TimeoutP) of
                        true -> Left;
                        false -> 0
                    end
                ),
                Body,
                Left
            ),
            Remaining = acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()),
            R = case (Remaining =:= 0) of
                true -> acr_h2:h2err("request timeout");
                false -> acr_h2:acr_h2_await(Handle, Remaining)
            end,
            Sid = acr_h2:h2streamhandle_stream_id(Handle),
            case R of
                _ -> case ((detail =:= "request timeout") andalso (Sid >= 0)) of
                    true -> acr_h2:acr_h2_cancel_stream(Client, Sid);
                    false -> nil
                end;
                _ -> nil
            end,
            R
    end.

%% Consume the down notice of a proxy that is exiting so no monitor message outlives the call.
% local
% !caps: !actors
% -spec call_reap(pid()) -> boolean().
call_reap(Proxy) ->
    receive
        [down, P, _] when (P =:= Proxy) -> true
    after 2000 ->
        nil
    end.

%% After the caller's deadline, collect the proxy's final reply or normal exit.
% local
% !caps: !actors
% -spec call_wind_down(pid()) -> acr_h2:h2result().
call_wind_down(Proxy) ->
    receive
        {grpccalldone, From, R} when (From =:= Proxy) -> call_reap(Proxy),
        R;
        [down, P, _] when (P =:= Proxy) -> acr_h2:h2err("request timeout")
    after 2000 ->
        acr_h2:h2err("request timeout")
    end.

%% Wait for the proxy's reply until the deadline, consuming its down notice on every path.
% local
% !caps: (!io !actors)
% -spec call_await(pid(), integer()) -> acr_h2:h2result().
call_await(Proxy, Until) ->
    receive
        {grpccalldone, From, R} when (From =:= Proxy) -> call_reap(Proxy),
        R;
        [down, P, Reason] when (P =:= Proxy) -> case (Reason =:= normal) of
            true -> acr_h2:h2err("request timeout");
            false -> acr_h2:h2err("request proxy failed")
        end
    after acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()) ->
        call_wind_down(Proxy)
    end.

%% Proxy body of one unary/server-stream call, spawned with plain arguments.
% local
% !caps: (!io !actors)
% -spec call_proxy(pid(), acr_h2:h2client(), string(), string(), #{string() => string()}, boolean(), integer()) -> atom().
call_proxy(Me, Client, Path, Body, Md, TimeoutP, Until) ->
    R = call_h2(Client, Path, Body, Md, TimeoutP, Until),
    case (acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()) > 0) of
        true -> (Me ! {grpccalldone, self(), R});
        false -> nil
    end,
    done.

%% Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor.
% !caps: (!io !actors)
% -spec grpc_call_raw_impl(acr_h2:h2client(), string(), string(), #{string() => string()}, integer()) -> grpcstreamresponse().
grpc_call_raw_impl(Client, Path, Body, Md, TimeoutMs) ->
    case (not al_truthy(acr_grpc_codec:grpc_path_ok(Path))) of
        true -> stream_err(3, "invalid grpc request path");
        false ->
            Wait = case (TimeoutMs > 0) of
                true -> acr_grpc_codec:imin(TimeoutMs, 86400000);
                false -> 3600000
            end,
            Until = al_wrap((acr_net:acr_monotonic_ns() + al_wrap((Wait * 1000000)))),
            Me = self(),
            Proxy = spawn(fun() -> call_proxy(Me, Client, Path, Body, Md, (TimeoutMs > 0), Until) end),
            erlang:monitor(process, Proxy),
            interpret_h2(call_await(Proxy, Until))
    end.

%% Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure.
% !caps: (!io !actors)
% -spec grpc_connect_impl(string(), integer()) -> grpcclient() | nil.
grpc_connect_impl(Host, Port) ->
    Fd = acr_net:acr_tcp_connect_opt(Host, Port, 10000),
    case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false ->
            Tr = acr_h2:h2tcptransport(Fd),
            Auth = (Host ++ ":" ++ al_str(Port)),
            C = acr_h2:acr_h2_connect_transport_opts(Tr, Auth, "http", 16777221),
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false -> make_grpcclient(C, Tr, nil, Auth, 0, "", "")
            end
    end.

%% Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_connect_tls_impl(string(), integer(), string(), #{atom() => string()}) -> grpcclient() | nil.
grpc_connect_tls_impl(Host, Port, Sni, Opts) ->
    Link = grpc_h2_connect_tls(Host, Port, Sni, Opts),
    case (Link =:= nil orelse Link =:= []) of
        true -> nil;
        false ->
            Tr = grpctlslink_transport(Link),
            Auth = (case (al_len(Sni) > 0) of
    true -> Sni;
    false -> Host
end ++ ":" ++ al_str(Port)),
            C = acr_h2:acr_h2_connect_transport_opts(Tr, Auth, "https", 16777221),
            case (C =:= nil orelse C =:= []) of
                true -> nil;
                false ->
                    make_grpcclient(
                        C,
                        Tr,
                        grpctlslink_ctl(Link),
                        Auth,
                        grpctlslink_cipher(Link),
                        grpctlslink_alpn(Link),
                        grpctlslink_peer_cert(Link)
                    )
            end
    end.

%% Perform a server-streaming call returning every response message.
% !caps: (!io !actors)
% -spec grpc_call_stream_impl(grpcclient(), string(), string(), string(), #{string() => string()}, integer()) -> grpcstreamresponse().
grpc_call_stream_impl(C, Service, Method, Req, Md, TimeoutMs) ->
    case acr_proto:grpc_encode_frame(nil, Req) of
        _ -> stream_err(8, e);
        _ -> grpc_call_raw_impl(grpcclient_h2(C), ("/" ++ Service ++ "/" ++ Method), wire, Md, TimeoutMs);
        _ -> nil
    end.

%% Perform a unary call: a successful response must carry exactly one message.
% !caps: (!io !actors)
% -spec grpc_call_impl(grpcclient(), string(), string(), string(), #{string() => string()}, integer()) -> grpcresponse().
grpc_call_impl(C, Service, Method, Req, Md, TimeoutMs) ->
    R = grpc_call_stream_impl(C, Service, Method, Req, Md, TimeoutMs),
    Msgs = grpcstreamresponse_messages(R),
    Hs = grpcstreamresponse_headers(R),
    Ts = grpcstreamresponse_trailers(R),
    case (not (grpcstreamresponse_status(R) =:= 0)) of
        true -> make_grpcresponse(grpcstreamresponse_status(R), grpcstreamresponse_message(R), "", Hs, Ts);
        false -> case (not (al_len(Msgs) =:= 1)) of
            true -> make_grpcresponse(
                13,
                ("unary response must carry exactly one message, got " ++ al_str(al_len(Msgs))),
                "",
                Hs,
                Ts
            );
            false -> make_grpcresponse(0, grpcstreamresponse_message(R), al_car(Msgs), Hs, Ts)
        end
    end.

%% Rotate a GrpcClient's TLS sending keys; nil on h2c.
% !caps: !actors
% -spec grpc_rekey_impl(grpcclient(), boolean()) -> boolean().
grpc_rekey_impl(C, RequestPeer) ->
    Ctl = grpcclient_ctl(C),
    case (Ctl =:= nil orelse Ctl =:= []) of
        true -> nil;
        false -> grpc_h2_tls_rekey(Ctl, RequestPeer)
    end.

%% Close a GrpcClient and confirm transport closure within 5 s.
% !caps: (!io !actors)
% -spec grpc_close_impl(grpcclient()) -> boolean().
grpc_close_impl(C) ->
    case grpcclient_transport(C) of
        _ -> acr_h2:acr_h2_close(grpcclient_h2(C));
        _ -> Until = acr_grpc_tls:tls_until(5000),
        erlang:monitor(process, writer),
        Ok = acr_h2:acr_h2_close(grpcclient_h2(C)),
        receive
            [down, P, Reason] ->
                case (P =:= writer) of
                    true -> case al_truthy(Ok) of true -> (Reason =:= normal); false -> nil end;
                    false -> error(invalid_message)
                end
        after acr_grpc_tls:tls_left(Until) ->
            nil
        end;
        _ -> nil
    end.

make_grpcstreamconn(Coord, Transport, Ctl, Authority, Cipher, Alpn, PeerCert) -> #grpcstreamconn{coord = Coord, transport = Transport, ctl = Ctl, authority = Authority, cipher = Cipher, alpn = Alpn, peer_cert = PeerCert}.
grpcstreamconn_p(X) -> is_record(X, grpcstreamconn).
grpcstreamconn_coord(#grpcstreamconn{coord = Val}) -> Val.
grpcstreamconn_with_coord(Rec, Val) -> Rec#grpcstreamconn{coord = Val}.
grpcstreamconn_transport(#grpcstreamconn{transport = Val}) -> Val.
grpcstreamconn_with_transport(Rec, Val) -> Rec#grpcstreamconn{transport = Val}.
grpcstreamconn_ctl(#grpcstreamconn{ctl = Val}) -> Val.
grpcstreamconn_with_ctl(Rec, Val) -> Rec#grpcstreamconn{ctl = Val}.
grpcstreamconn_authority(#grpcstreamconn{authority = Val}) -> Val.
grpcstreamconn_with_authority(Rec, Val) -> Rec#grpcstreamconn{authority = Val}.
grpcstreamconn_cipher(#grpcstreamconn{cipher = Val}) -> Val.
grpcstreamconn_with_cipher(Rec, Val) -> Rec#grpcstreamconn{cipher = Val}.
grpcstreamconn_alpn(#grpcstreamconn{alpn = Val}) -> Val.
grpcstreamconn_with_alpn(Rec, Val) -> Rec#grpcstreamconn{alpn = Val}.
grpcstreamconn_peer_cert(#grpcstreamconn{peer_cert = Val}) -> Val.
grpcstreamconn_with_peer_cert(Rec, Val) -> Rec#grpcstreamconn{peer_cert = Val}.

make_grpcclientstream(Coord, Sid, Deadline) -> #grpcclientstream{coord = Coord, sid = Sid, deadline = Deadline}.
grpcclientstream_p(X) -> is_record(X, grpcclientstream).
grpcclientstream_coord(#grpcclientstream{coord = Val}) -> Val.
grpcclientstream_with_coord(Rec, Val) -> Rec#grpcclientstream{coord = Val}.
grpcclientstream_sid(#grpcclientstream{sid = Val}) -> Val.
grpcclientstream_with_sid(Rec, Val) -> Rec#grpcclientstream{sid = Val}.
grpcclientstream_deadline(#grpcclientstream{deadline = Val}) -> Val.
grpcclientstream_with_deadline(Rec, Val) -> Rec#grpcclientstream{deadline = Val}.

make_gcstream(SendWin, Out, OutOff, OutBytes, LocalClosing, LocalClosed, RecvWin, Unacked, HeadersDone, HttpStatus, Interim, Clen, RecvBytes, Headers, Trailers, InBuf, InMsgs, Done, Status, Message, Deadline, SendWaiter, CloseWaiter, RecvWaiter, FinishWaiter) -> #gcstream{send_win = SendWin, out = Out, out_off = OutOff, out_bytes = OutBytes, local_closing = LocalClosing, local_closed = LocalClosed, recv_win = RecvWin, unacked = Unacked, headers_done = HeadersDone, http_status = HttpStatus, interim = Interim, clen = Clen, recv_bytes = RecvBytes, headers = Headers, trailers = Trailers, in_buf = InBuf, in_msgs = InMsgs, done = Done, status = Status, message = Message, deadline = Deadline, send_waiter = SendWaiter, close_waiter = CloseWaiter, recv_waiter = RecvWaiter, finish_waiter = FinishWaiter}.
gcstream_p(X) -> is_record(X, gcstream).
gcstream_send_win(#gcstream{send_win = Val}) -> Val.
gcstream_with_send_win(Rec, Val) -> Rec#gcstream{send_win = Val}.
gcstream_out(#gcstream{out = Val}) -> Val.
gcstream_with_out(Rec, Val) -> Rec#gcstream{out = Val}.
gcstream_out_off(#gcstream{out_off = Val}) -> Val.
gcstream_with_out_off(Rec, Val) -> Rec#gcstream{out_off = Val}.
gcstream_out_bytes(#gcstream{out_bytes = Val}) -> Val.
gcstream_with_out_bytes(Rec, Val) -> Rec#gcstream{out_bytes = Val}.
gcstream_local_closing(#gcstream{local_closing = Val}) -> Val.
gcstream_with_local_closing(Rec, Val) -> Rec#gcstream{local_closing = Val}.
gcstream_local_closed(#gcstream{local_closed = Val}) -> Val.
gcstream_with_local_closed(Rec, Val) -> Rec#gcstream{local_closed = Val}.
gcstream_recv_win(#gcstream{recv_win = Val}) -> Val.
gcstream_with_recv_win(Rec, Val) -> Rec#gcstream{recv_win = Val}.
gcstream_unacked(#gcstream{unacked = Val}) -> Val.
gcstream_with_unacked(Rec, Val) -> Rec#gcstream{unacked = Val}.
gcstream_headers_done(#gcstream{headers_done = Val}) -> Val.
gcstream_with_headers_done(Rec, Val) -> Rec#gcstream{headers_done = Val}.
gcstream_http_status(#gcstream{http_status = Val}) -> Val.
gcstream_with_http_status(Rec, Val) -> Rec#gcstream{http_status = Val}.
gcstream_interim(#gcstream{interim = Val}) -> Val.
gcstream_with_interim(Rec, Val) -> Rec#gcstream{interim = Val}.
gcstream_clen(#gcstream{clen = Val}) -> Val.
gcstream_with_clen(Rec, Val) -> Rec#gcstream{clen = Val}.
gcstream_recv_bytes(#gcstream{recv_bytes = Val}) -> Val.
gcstream_with_recv_bytes(Rec, Val) -> Rec#gcstream{recv_bytes = Val}.
gcstream_headers(#gcstream{headers = Val}) -> Val.
gcstream_with_headers(Rec, Val) -> Rec#gcstream{headers = Val}.
gcstream_trailers(#gcstream{trailers = Val}) -> Val.
gcstream_with_trailers(Rec, Val) -> Rec#gcstream{trailers = Val}.
gcstream_in_buf(#gcstream{in_buf = Val}) -> Val.
gcstream_with_in_buf(Rec, Val) -> Rec#gcstream{in_buf = Val}.
gcstream_in_msgs(#gcstream{in_msgs = Val}) -> Val.
gcstream_with_in_msgs(Rec, Val) -> Rec#gcstream{in_msgs = Val}.
gcstream_done(#gcstream{done = Val}) -> Val.
gcstream_with_done(Rec, Val) -> Rec#gcstream{done = Val}.
gcstream_status(#gcstream{status = Val}) -> Val.
gcstream_with_status(Rec, Val) -> Rec#gcstream{status = Val}.
gcstream_message(#gcstream{message = Val}) -> Val.
gcstream_with_message(Rec, Val) -> Rec#gcstream{message = Val}.
gcstream_deadline(#gcstream{deadline = Val}) -> Val.
gcstream_with_deadline(Rec, Val) -> Rec#gcstream{deadline = Val}.
gcstream_send_waiter(#gcstream{send_waiter = Val}) -> Val.
gcstream_with_send_waiter(Rec, Val) -> Rec#gcstream{send_waiter = Val}.
gcstream_close_waiter(#gcstream{close_waiter = Val}) -> Val.
gcstream_with_close_waiter(Rec, Val) -> Rec#gcstream{close_waiter = Val}.
gcstream_recv_waiter(#gcstream{recv_waiter = Val}) -> Val.
gcstream_with_recv_waiter(Rec, Val) -> Rec#gcstream{recv_waiter = Val}.
gcstream_finish_waiter(#gcstream{finish_waiter = Val}) -> Val.
gcstream_with_finish_waiter(Rec, Val) -> Rec#gcstream{finish_waiter = Val}.

make_gcconn(Tr, Scheme, Authority, Dec, Enc, Streams, NextSid, ContSid, ContChunks, ContEs, ConnRecvWin, ConnUnacked, ConnSendWin, PeerInitWin, PeerMaxFrame, PeerMaxStreams, GoawayIn, GotSettings, CtlRecv, MaxRecv, MaxSend, Wbuf) -> #gcconn{tr = Tr, scheme = Scheme, authority = Authority, dec = Dec, enc = Enc, streams = Streams, next_sid = NextSid, cont_sid = ContSid, cont_chunks = ContChunks, cont_es = ContEs, conn_recv_win = ConnRecvWin, conn_unacked = ConnUnacked, conn_send_win = ConnSendWin, peer_init_win = PeerInitWin, peer_max_frame = PeerMaxFrame, peer_max_streams = PeerMaxStreams, goaway_in = GoawayIn, got_settings = GotSettings, ctl_recv = CtlRecv, max_recv = MaxRecv, max_send = MaxSend, wbuf = Wbuf}.
gcconn_p(X) -> is_record(X, gcconn).
gcconn_tr(#gcconn{tr = Val}) -> Val.
gcconn_with_tr(Rec, Val) -> Rec#gcconn{tr = Val}.
gcconn_scheme(#gcconn{scheme = Val}) -> Val.
gcconn_with_scheme(Rec, Val) -> Rec#gcconn{scheme = Val}.
gcconn_authority(#gcconn{authority = Val}) -> Val.
gcconn_with_authority(Rec, Val) -> Rec#gcconn{authority = Val}.
gcconn_dec(#gcconn{dec = Val}) -> Val.
gcconn_with_dec(Rec, Val) -> Rec#gcconn{dec = Val}.
gcconn_enc(#gcconn{enc = Val}) -> Val.
gcconn_with_enc(Rec, Val) -> Rec#gcconn{enc = Val}.
gcconn_streams(#gcconn{streams = Val}) -> Val.
gcconn_with_streams(Rec, Val) -> Rec#gcconn{streams = Val}.
gcconn_next_sid(#gcconn{next_sid = Val}) -> Val.
gcconn_with_next_sid(Rec, Val) -> Rec#gcconn{next_sid = Val}.
gcconn_cont_sid(#gcconn{cont_sid = Val}) -> Val.
gcconn_with_cont_sid(Rec, Val) -> Rec#gcconn{cont_sid = Val}.
gcconn_cont_chunks(#gcconn{cont_chunks = Val}) -> Val.
gcconn_with_cont_chunks(Rec, Val) -> Rec#gcconn{cont_chunks = Val}.
gcconn_cont_es(#gcconn{cont_es = Val}) -> Val.
gcconn_with_cont_es(Rec, Val) -> Rec#gcconn{cont_es = Val}.
gcconn_conn_recv_win(#gcconn{conn_recv_win = Val}) -> Val.
gcconn_with_conn_recv_win(Rec, Val) -> Rec#gcconn{conn_recv_win = Val}.
gcconn_conn_unacked(#gcconn{conn_unacked = Val}) -> Val.
gcconn_with_conn_unacked(Rec, Val) -> Rec#gcconn{conn_unacked = Val}.
gcconn_conn_send_win(#gcconn{conn_send_win = Val}) -> Val.
gcconn_with_conn_send_win(Rec, Val) -> Rec#gcconn{conn_send_win = Val}.
gcconn_peer_init_win(#gcconn{peer_init_win = Val}) -> Val.
gcconn_with_peer_init_win(Rec, Val) -> Rec#gcconn{peer_init_win = Val}.
gcconn_peer_max_frame(#gcconn{peer_max_frame = Val}) -> Val.
gcconn_with_peer_max_frame(Rec, Val) -> Rec#gcconn{peer_max_frame = Val}.
gcconn_peer_max_streams(#gcconn{peer_max_streams = Val}) -> Val.
gcconn_with_peer_max_streams(Rec, Val) -> Rec#gcconn{peer_max_streams = Val}.
gcconn_goaway_in(#gcconn{goaway_in = Val}) -> Val.
gcconn_with_goaway_in(Rec, Val) -> Rec#gcconn{goaway_in = Val}.
gcconn_got_settings(#gcconn{got_settings = Val}) -> Val.
gcconn_with_got_settings(Rec, Val) -> Rec#gcconn{got_settings = Val}.
gcconn_ctl_recv(#gcconn{ctl_recv = Val}) -> Val.
gcconn_with_ctl_recv(Rec, Val) -> Rec#gcconn{ctl_recv = Val}.
gcconn_max_recv(#gcconn{max_recv = Val}) -> Val.
gcconn_with_max_recv(Rec, Val) -> Rec#gcconn{max_recv = Val}.
gcconn_max_send(#gcconn{max_send = Val}) -> Val.
gcconn_with_max_send(Rec, Val) -> Rec#gcconn{max_send = Val}.
gcconn_wbuf(#gcconn{wbuf = Val}) -> Val.
gcconn_with_wbuf(Rec, Val) -> Rec#gcconn{wbuf = Val}.

make_gcpass(St, Progressed) -> #gcpass{st = St, progressed = Progressed}.
gcpass_p(X) -> is_record(X, gcpass).
gcpass_st(#gcpass{st = Val}) -> Val.
gcpass_with_st(Rec, Val) -> Rec#gcpass{st = Val}.
gcpass_progressed(#gcpass{progressed = Val}) -> Val.
gcpass_with_progressed(Rec, Val) -> Rec#gcpass{progressed = Val}.

%% Per-stream initial receive window advertised by the streaming client (1 MiB).
% local
% -spec gc_stream_win() -> integer().
gc_stream_win() ->
    1048576.

%% Connection receive window advertised by the streaming client (16 MiB).
% local
% -spec gc_conn_win() -> integer().
gc_conn_win() ->
    16777216.

%% Queued outbound bytes per stream above which grpc-client-send blocks for backpressure.
% local
% -spec gc_send_bound() -> integer().
gc_send_bound() ->
    1048576.

%% Append wire bytes to the coordinator's outbound buffer.
% local
% -spec gc_push(gcconn(), string()) -> gcconn().
gc_push(St, Wire) ->
    gcconn_with_wbuf(St, al_cons(Wire, gcconn_wbuf(St))).

%% Store an updated per-stream record.
% local
% -spec gc_put(gcconn(), integer(), gcstream()) -> gcconn().
gc_put(St, Sid, S) ->
    gcconn_with_streams(St, al_put(gcconn_streams(St), Sid, S)).

%% HPACK-encode header pairs and queue HEADERS/CONTINUATION frames.
% local
% -spec gc_emit_headers(gcconn(), integer(), list({string(), string()}), boolean()) -> gcconn().
gc_emit_headers(St, Sid, Pairs, Es) ->
    Enc = acr_h2:acr_h2_hpack_encode(gcconn_enc(St), Pairs, true),
    gc_push(
        gcconn_with_enc(St, al_cdr(Enc)),
        acr_grpc_codec:header_frames(Sid, al_car(Enc), 0, gcconn_peer_max_frame(St), Es, true, nil)
    ).

%% Reply with a boolean result to an optional waiter.
% local
% !caps: (!actors !try)
% -spec gc_ack_bool({pid(), integer()} | nil, boolean()) -> boolean().
gc_ack_bool(W, Ok) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> acr_grpc_tls:grpc_send(al_car(W), {gcboolres, al_cdr(W), Ok})
    end,
    true.

%% Reply with a received item to an optional waiter.
% local
% !caps: (!actors !try)
% -spec gc_ack_recv({pid(), integer()} | nil, grpcrecvitem()) -> boolean().
gc_ack_recv(W, Item) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> acr_grpc_tls:grpc_send(al_car(W), {gcrecvres, al_cdr(W), Item})
    end,
    true.

%% Reply with a final GrpcStreamResponse to an optional finish waiter.
% local
% !caps: (!actors !try)
% -spec gc_ack_finish({pid(), integer()} | nil, grpcstreamresponse()) -> boolean().
gc_ack_finish(W, Resp) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> acr_grpc_tls:grpc_send(al_car(W), {gcfinishres, al_cdr(W), Resp})
    end,
    true.

%% Convert a completed GcStream into its GrpcStreamResponse.
% local
% -spec gc_stream_resp(gcstream()) -> grpcstreamresponse().
gc_stream_resp(S) ->
    make_grpcstreamresponse(
        gcstream_status(S),
        gcstream_message(S),
        mq_to_list(gcstream_in_msgs(S)),
        gcstream_headers(S),
        gcstream_trailers(S)
    ).

%% Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters.
% local
% !caps: (!actors !try)
% -spec gc_complete_stream(gcconn(), integer(), integer(), string(), #{string() => string()}) -> gcconn().
gc_complete_stream(St, Sid, Status, Message, Trailers) ->
    Ss = gcconn_streams(St),
    case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gcstream_done(maps:get(Sid, Ss, nil)))) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            S1 = gcstream_with_trailers(
                gcstream_with_message(gcstream_with_status(gcstream_with_done(S, true), Status), Message),
                Trailers
            ),
            gc_ack_bool(gcstream_send_waiter(S1), nil),
            gc_ack_bool(gcstream_close_waiter(S1), nil),
            Rw = gcstream_recv_waiter(S1),
            Mq = gcstream_in_msgs(S1),
            S2 = case (Rw =:= nil orelse Rw =:= []) of
                true -> S1;
                false -> case (not al_truthy(mq_empty_p(Mq))) of
                    true -> Pr = mq_pop(Mq),
                    M = al_car(Pr),
                    case (not (M =:= nil orelse M =:= [])) of
                        true -> gc_ack_recv(Rw, {grpcrecvmsg, M});
                        false -> nil
                    end,
                    gcstream_with_recv_waiter(gcstream_with_in_msgs(S1, al_cdr(Pr)), nil);
                    false -> case (Status =:= 0) of
                        true -> gc_ack_recv(Rw, {grpcrecveof}),
                        gcstream_with_recv_waiter(S1, nil);
                        false -> gc_ack_recv(Rw, {grpcrecverr, Status, Message}),
                        gcstream_with_recv_waiter(S1, nil)
                    end
                end
            end,
            Fw = gcstream_finish_waiter(S2),
            S3 = gcstream_with_close_waiter(gcstream_with_send_waiter(S2, nil), nil),
            case (not (Fw =:= nil orelse Fw =:= [])) of
                true ->
                    gc_ack_finish(Fw, gc_stream_resp(S3)),
                    gcconn_with_streams(St, maps:remove(Sid, Ss));
                false -> gc_put(St, Sid, S3)
            end
    end.

%% Send one outbound DATA frame for stream s when windows permit.
% local
% -spec gc_send_one(gcconn(), integer(), gcstream()) -> gcpass().
gc_send_one(St, Sid, S) ->
    Out = gcstream_out(S),
    case (al_truthy(mq_empty_p(Out)) orelse
        al_truthy(gcstream_done(S)) orelse
        al_truthy(gcstream_local_closed(S))) of
        true -> make_gcpass(St, nil);
        false ->
            Pk = mq_peek(Out),
            Head = al_car(Pk),
            Out0 = al_cdr(Pk),
            Off = gcstream_out_off(S),
            Rem = case (Head =:= nil orelse Head =:= []) of
                true -> 0;
                false -> al_wrap((al_len(Head) - Off))
            end,
            Avail = acr_grpc_codec:imin(
                acr_grpc_codec:imin(gcconn_conn_send_win(St), gcstream_send_win(S)),
                acr_grpc_codec:imin(acr_grpc_codec:imin(gcconn_peer_max_frame(St), 16384), Rem)
            ),
            case ((Head =:= nil orelse Head =:= []) orelse (Avail =< 0)) of
                true -> make_gcpass(St, nil);
                false ->
                    Noff = al_wrap((Off + Avail)),
                    Done = (Noff >= al_len(Head)),
                    RestOut = case al_truthy(Done) of
                        true -> al_cdr(mq_pop(Out0));
                        false -> Out0
                    end,
                    CloseNow = case al_truthy(mq_empty_p(RestOut)) of true -> gcstream_local_closing(S); false -> nil end,
                    S1 = gcstream_with_local_closed(
                        gcstream_with_out_bytes(
                            gcstream_with_out_off(
                                gcstream_with_out(gcstream_with_send_win(S, al_wrap((gcstream_send_win(S) - Avail))), RestOut),
                                case al_truthy(Done) of
                                    true -> 0;
                                    false -> Noff
                                end
                            ),
                            al_wrap((gcstream_out_bytes(S) - Avail))
                        ),
                        CloseNow
                    ),
                    Frame = acr_h2:acr_h2_encode_frame(
                        0,
                        case al_truthy(CloseNow) of
                            true -> 1;
                            false -> 0
                        end,
                        Sid,
                        al_sub(Head, Off, Noff)
                    ),
                    St1 = gc_push(gcconn_with_conn_send_win(St, al_wrap((gcconn_conn_send_win(St) - Avail))), Frame),
                    make_gcpass(gc_put(St1, Sid, S1), true)
            end
    end.

%% Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish.
% local
% !caps: (!actors !try)
% -spec gc_stream_tail(gcconn(), integer()) -> gcconn().
gc_stream_tail(St, Sid) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Sw = gcstream_send_waiter(S),
            Out = gcstream_out(S),
            UnderBound = ((mq_pressure_bytes(Out) < gc_send_bound()) andalso
                (msgqueue_count(Out) < mq_max_queued_msgs())),
            S1 = case ((not (Sw =:= nil orelse Sw =:= [])) andalso al_truthy(UnderBound)) of
                true ->
                    gc_ack_bool(Sw, true),
                    gcstream_with_send_waiter(S, nil);
                false -> S
            end,
            EmitEs = case al_truthy(gcstream_local_closing(S1)) of
                true ->
                    case (not al_truthy(gcstream_local_closed(S1))) of
                        true ->
                            mq_empty_p(gcstream_out(S1));
                        false -> nil
                    end;
                false -> nil
            end,
            St1 = case al_truthy(EmitEs) of
                true -> gc_push(St, acr_h2:acr_h2_encode_frame(0, 1, Sid, ""));
                false -> St
            end,
            S2 = case al_truthy(EmitEs) of
                true -> gcstream_with_local_closed(S1, true);
                false -> S1
            end,
            Cw = gcstream_close_waiter(S2),
            S3 = case ((not (Cw =:= nil orelse Cw =:= [])) andalso al_truthy(gcstream_local_closed(S2))) of
                true ->
                    gc_ack_bool(Cw, true),
                    gcstream_with_close_waiter(S2, nil);
                false -> S2
            end,
            gc_put(St1, Sid, S3)
    end.

%% One round-robin pass draining outbound DATA across all streams.
% local
% !caps: (!actors !try)
% -spec gc_drain_pass(gcconn(), list(integer()), boolean()) -> gcpass().
gc_drain_pass(St, Sids, Progressed) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> make_gcpass(St, Progressed);
        false ->
            Sid = al_car(Sids),
            Ss = gcconn_streams(St),
            case (not maps:is_key(Sid, Ss)) of
                true -> gc_drain_pass(St, al_cdr(Sids), Progressed);
                false ->
                    R = gc_send_one(St, Sid, maps:get(Sid, Ss, nil)),
                    St1 = gc_stream_tail(gcpass_st(R), Sid),
                    gc_drain_pass(
                        St1,
                        al_cdr(Sids),
                        case Progressed of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                gcpass_progressed(R)
                        end
                    )
            end
    end.

%% Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window.
% local
% !caps: (!actors !try)
% -spec gc_drain_from(gcconn(), integer()) -> gcconn().
gc_drain_from(St, Win0) ->
    R = gc_drain_pass(St, maps:keys(gcconn_streams(St)), nil),
    case (al_truthy(gcpass_progressed(R)) andalso
        (al_wrap((Win0 - gcconn_conn_send_win(gcpass_st(R)))) < 1048576)) of
        true -> gc_drain_from(gcpass_st(R), Win0);
        false -> gcpass_st(R)
    end.

%% Drain all sendable outbound DATA frames.
% local
% !caps: (!actors !try)
% -spec gc_drain(gcconn()) -> gcconn().
gc_drain(St) ->
    gc_drain_from(St, gcconn_conn_send_win(St)).

%% Build ordered HTTP/2 request header pairs for opening a client gRPC stream.
% local
% -spec gc_req_pairs(string(), string(), string(), #{string() => string()}, integer()) -> list({string(), string()}).
gc_req_pairs(Scheme, Auth, Path, Md, TimeoutMs) ->
    Hdrs = acr_grpc_codec:call_headers(Md, TimeoutMs),
    Ks = maps:keys(Hdrs),
    ([
    al_cons(":method", "POST"),
    al_cons(":scheme", Scheme),
    al_cons(":path", Path),
    al_cons(":authority", Auth)
] ++ gc_map_pairs(Hdrs, Ks, nil)).

%% Convert a string map to a list of header pairs.
% local
% -spec gc_map_pairs(#{string() => string()}, list(string()), list({string(), string()})) -> list({string(), string()}).
gc_map_pairs(M, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> lists:reverse(Acc);
        false -> gc_map_pairs(M, al_cdr(Ks), al_cons(al_cons(al_car(Ks), maps:get(al_car(Ks), M, nil)), Acc))
    end.

%% Count active (non-completed) streams on the connection.
% local
% -spec gc_active_count(#{integer() => gcstream()}, list(integer()), integer()) -> integer().
gc_active_count(Ss, Ks, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false ->
            gc_active_count(
                Ss,
                al_cdr(Ks),
                case al_truthy(gcstream_done(maps:get(al_car(Ks), Ss, nil))) of
                    true -> Acc;
                    false -> al_wrap((Acc + 1))
                end
            )
    end.

%% Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM.
% local
% !caps: (!io !actors !try)
% -spec gc_on_open(gcconn(), string(), #{string() => string()}, integer(), pid(), integer()) -> gcconn().
gc_on_open(St, Path, Md, TimeoutMs, ReplyTo, Tok) ->
    Sid = gcconn_next_sid(St),
    case (al_truthy(gcconn_goaway_in(St)) orelse
        (not al_truthy(acr_grpc_codec:grpc_path_ok(Path))) orelse
        (Sid > 2147483647) orelse
        (gc_active_count(gcconn_streams(St), maps:keys(gcconn_streams(St)), 0) >= gcconn_peer_max_streams(St))) of
        true ->
            acr_grpc_tls:grpc_send(ReplyTo, {gcopenres, Tok, -1}),
            St;
        false ->
            Deadline = case (TimeoutMs > 0) of
                true -> al_wrap((acr_net:acr_monotonic_ns() + al_wrap((acr_grpc_codec:imin(TimeoutMs, 86400000) * 1000000))));
                false -> 0
            end,
            Pairs = gc_req_pairs(gcconn_scheme(St), gcconn_authority(St), Path, Md, TimeoutMs),
            S = make_gcstream(
                gcconn_peer_init_win(St),
                mq_empty(),
                0,
                0,
                nil,
                nil,
                gc_stream_win(),
                0,
                nil,
                0,
                0,
                -1,
                0,
                #{},
                #{},
                grpc_input_empty(),
                mq_empty(),
                nil,
                0,
                "",
                Deadline,
                nil,
                nil,
                nil,
                nil
            ),
            St1 = gc_emit_headers(gc_put(gcconn_with_next_sid(St, al_wrap((Sid + 2))), Sid, S), Sid, Pairs, nil),
            acr_grpc_tls:grpc_send(ReplyTo, {gcopenres, Tok, Sid}),
            St1
    end.

%% Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain.
% local
% !caps: (!actors !try)
% -spec gc_on_send(gcconn(), integer(), string(), pid(), integer()) -> gcconn().
gc_on_send(St, Sid, Payload, ReplyTo, Tok) ->
    Ss = gcconn_streams(St),
    W = al_cons(ReplyTo, Tok),
    case ((not maps:is_key(Sid, Ss)) orelse
        al_truthy(gcstream_done(maps:get(Sid, Ss, nil))) orelse
        al_truthy(gcstream_local_closing(maps:get(Sid, Ss, nil))) orelse
        al_truthy(gcstream_local_closed(maps:get(Sid, Ss, nil))) orelse
        (not al_null(gcstream_send_waiter(maps:get(Sid, Ss, nil))))) of
        true -> gc_ack_bool(W, nil),
        St;
        false -> case (al_len(Payload) > gcconn_max_send(St)) of
            true -> gc_ack_bool(W, nil),
            St;
            false -> case acr_proto:grpc_encode_frame(nil, Payload) of
                _ -> gc_ack_bool(W, nil),
                St;
                _ -> S = maps:get(Sid, Ss, nil),
                S1 = gcstream_with_send_waiter(
                    gcstream_with_out_bytes(
                        gcstream_with_out(S, mq_push_one(gcstream_out(S), wire)),
                        al_wrap((gcstream_out_bytes(S) + al_len(wire)))
                    ),
                    W
                ),
                gc_drain(gc_put(St, Sid, S1));
                _ -> nil
            end
        end
    end.

%% Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed.
% local
% !caps: (!actors !try)
% -spec gc_on_close_send(gcconn(), integer(), pid(), integer()) -> gcconn().
gc_on_close_send(St, Sid, ReplyTo, Tok) ->
    Ss = gcconn_streams(St),
    W = al_cons(ReplyTo, Tok),
    case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gcstream_done(maps:get(Sid, Ss, nil)))) of
        true -> gc_ack_bool(W, nil),
        St;
        false -> case al_truthy(gcstream_local_closed(maps:get(Sid, Ss, nil))) of
            true -> gc_ack_bool(W, true),
            St;
            false -> S = maps:get(Sid, Ss, nil),
            S1 = gcstream_with_close_waiter(gcstream_with_local_closing(S, true), W),
            gc_stream_tail(gc_drain(gc_put(St, Sid, S1)), Sid)
        end
    end.

%% Credit stream receive window based solely on complete unconsumed queued messages (excluding the
%% in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
%% 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
% local
% -spec gc_credit_stream(gcconn(), integer()) -> gcconn().
gc_credit_stream(St, Sid) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Un = gcstream_unacked(S),
            Mq = gcstream_in_msgs(S),
            case ((not al_truthy(gcstream_done(S))) andalso
                (Un >= al_wrap(al_div(gc_stream_win(), 4))) andalso
                (mq_pressure_bytes(Mq) < al_wrap(al_div(gc_stream_win(), 2))) andalso
                (msgqueue_count(Mq) < mq_max_queued_msgs())) of
                true ->
                    S1 = gcstream_with_unacked(gcstream_with_recv_win(S, al_wrap((gcstream_recv_win(S) + Un))), 0),
                    gc_push(gc_put(St, Sid, S1), acr_h2:acr_h2_frame_window_update(Sid, Un));
                false -> St
            end
    end.

%% Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives.
% local
% !caps: (!actors !try)
% -spec gc_on_recv(gcconn(), integer(), pid(), integer()) -> gcconn().
gc_on_recv(St, Sid, ReplyTo, Tok) ->
    Ss = gcconn_streams(St),
    W = al_cons(ReplyTo, Tok),
    case (not maps:is_key(Sid, Ss)) of
        true ->
            gc_ack_recv(W, {grpcrecverr, 1, "stream closed"}),
            St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Mq = gcstream_in_msgs(S),
            case (not al_truthy(mq_empty_p(Mq))) of
                true -> Pr = mq_pop(Mq),
                M = al_car(Pr),
                case (not (M =:= nil orelse M =:= [])) of
                    true -> gc_ack_recv(W, {grpcrecvmsg, M});
                    false -> nil
                end,
                gc_credit_stream(gc_put(St, Sid, gcstream_with_in_msgs(S, al_cdr(Pr))), Sid);
                false -> case al_truthy(gcstream_done(S)) of
                    true -> case (gcstream_status(S) =:= 0) of
                        true -> gc_ack_recv(W, {grpcrecveof});
                        false -> gc_ack_recv(W, {grpcrecverr, gcstream_status(S), gcstream_message(S)})
                    end,
                    St;
                    false -> case (not al_null(gcstream_recv_waiter(S))) of
                        true -> gc_ack_recv(gcstream_recv_waiter(S), {grpcrecverr, 1, "superseded recv"});
                        false -> nil
                    end,
                    gc_put(St, Sid, gcstream_with_recv_waiter(S, W))
                end
            end
    end.

%% Retract a timed-out recv waiter without cancelling the stream.
% local
% -spec gc_on_recv_cancel(gcconn(), integer(), integer()) -> gcconn().
gc_on_recv_cancel(St, Sid, Tok) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Rw = gcstream_recv_waiter(S),
            case ((not (Rw =:= nil orelse Rw =:= [])) andalso (al_cdr(Rw) =:= Tok)) of
                true -> gc_put(St, Sid, gcstream_with_recv_waiter(S, nil));
                false -> St
            end
    end.

%% Retract a timed-out send waiter so subsequent sends are not wedged.
% local
% -spec gc_on_send_cancel(gcconn(), integer(), integer()) -> gcconn().
gc_on_send_cancel(St, Sid, Tok) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Sw = gcstream_send_waiter(S),
            case ((not (Sw =:= nil orelse Sw =:= [])) andalso (al_cdr(Sw) =:= Tok)) of
                true -> gc_put(St, Sid, gcstream_with_send_waiter(S, nil));
                false -> St
            end
    end.

%% Retract a timed-out close-send waiter without wedging the stream.
% local
% -spec gc_on_close_send_cancel(gcconn(), integer(), integer()) -> gcconn().
gc_on_close_send_cancel(St, Sid, Tok) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            Cw = gcstream_close_waiter(S),
            case ((not (Cw =:= nil orelse Cw =:= [])) andalso (al_cdr(Cw) =:= Tok)) of
                true -> gc_put(St, Sid, gcstream_with_close_waiter(S, nil));
                false -> St
            end
    end.

%% Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately.
% local
% !caps: (!actors !try)
% -spec gc_on_cancel(gcconn(), integer()) -> gcconn().
gc_on_cancel(St, Sid) ->
    Ss = gcconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            St1 = case al_truthy(gcstream_done(S)) of
                true -> St;
                false -> gc_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, 8))
            end,
            gc_ack_bool(gcstream_send_waiter(S), nil),
            gc_ack_bool(gcstream_close_waiter(S), nil),
            gc_ack_recv(gcstream_recv_waiter(S), {grpcrecverr, 1, "cancelled"}),
            gc_ack_finish(gcstream_finish_waiter(S), stream_err(1, "cancelled")),
            gcconn_with_streams(St1, maps:remove(Sid, gcconn_streams(St1)))
    end.

%% Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait.
% local
% !caps: (!actors !try)
% -spec gc_on_finish(gcconn(), integer(), pid(), integer()) -> gcconn().
gc_on_finish(St, Sid, ReplyTo, Tok) ->
    Ss = gcconn_streams(St),
    W = al_cons(ReplyTo, Tok),
    case (not maps:is_key(Sid, Ss)) of
        true ->
            gc_ack_finish(W, stream_err(1, "stream closed")),
            St;
        false ->
            S = maps:get(Sid, Ss, nil),
            case al_truthy(gcstream_done(S)) of
                true ->
                    gc_ack_finish(W, gc_stream_resp(S)),
                    gcconn_with_streams(St, maps:remove(Sid, Ss));
                false -> gc_put(St, Sid, gcstream_with_finish_waiter(S, W))
            end
    end.

%% True when stream id sid is invalid or still idle on this client connection (even or >= next-sid).
% local
% -spec gc_idle_or_bad_sid_p(gcconn(), integer()) -> boolean().
gc_idle_or_bad_sid_p(St, Sid) ->
    ((Sid =< 0) orelse ((Sid band 1) =:= 0) orelse (Sid >= gcconn_next_sid(St))).

%% Interpret terminal gRPC status from response headers or trailers.
% local
% -spec gc_resolve_status(integer(), #{string() => string()}, #{string() => string()}, boolean()) -> {integer(), string()}.
gc_resolve_status(HttpStatus, Hdrs, Trl, TrailersOnly) ->
    Src = case al_truthy(TrailersOnly) of
        true -> Hdrs;
        false -> Trl
    end,
    Code = acr_grpc_codec:parse_status(al_map_get_or(Src, "grpc-status", "")),
    Msg = acr_grpc_codec:grpc_pct_decode(al_map_get_or(Src, "grpc-message", "")),
    case ((not (HttpStatus =:= 200)) andalso ((Code < 0) orelse (Code =:= 0))) of
        true -> al_cons(acr_grpc_codec:grpc_http_status_to_code(HttpStatus), ("HTTP status " ++ al_str(HttpStatus)));
        false -> case ((not al_truthy(acr_grpc_codec:grpc_content_type_p(al_map_get_or(Hdrs, "content-type", "")))) andalso
            ((Code < 0) orelse (Code =:= 0))) of
            true -> al_cons(2, "invalid response content-type");
            false -> case (Code < 0) of
                true -> al_cons(13, "missing or malformed grpc-status");
                false -> al_cons(Code, Msg)
            end
        end
    end.

%% Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
%% and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
% local
% !caps: (!io !actors !try)
% -spec gc_fatal(gcconn(), integer(), string()) -> gcconn() | nil.
gc_fatal(St, Code, Detail) ->
    St1 = gc_push(St, acr_h2:acr_h2_frame_goaway(0, Code, Detail)),
    gc_flush(St1),
    gc_closed_loop(gc_shutdown(St1, Detail)),
    nil.

%% Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames.
% local
% !caps: (!io !actors !try)
% -spec gc_ctl_reserve(gcconn()) -> gcconn() | nil.
gc_ctl_reserve(St) ->
    Nrecv = al_wrap((gcconn_ctl_recv(St) + 1)),
    case (Nrecv > acr_h2:acr_h2_max_ctl_frames()) of
        true -> gc_fatal(St, 11, "control frame flood");
        false -> gcconn_with_ctl_recv(St, Nrecv)
    end.

%% Process a complete decoded HEADERS/CONTINUATION block for client stream sid.
% local
% !caps: (!io !actors !try)
% -spec gc_finish_headers(gcconn(), integer(), string(), boolean()) -> gcconn() | nil.
gc_finish_headers(St, Sid, Block, Es) ->
    case acr_grpc_codec:gs_hpack_decode(gcconn_dec(St), Block, 0, 0, 0, 0, nil) of
        _ -> gc_fatal(St, 9, detail);
        _ -> St1 = gcconn_with_dec(St, dec1),
        Ss = gcconn_streams(St1),
        case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gcstream_done(maps:get(Sid, Ss, nil)))) of
            true -> St1;
            false ->
                S = maps:get(Sid, Ss, nil),
                case (not al_truthy(gcstream_headers_done(S))) of
                    true -> Ph = acr_h2_conn:parse_header_block(pairs, 1),
                    Perr = acr_h2_conn:h2parsedheaders_err(Ph),
                    Hst = acr_h2_conn:h2parsedheaders_status(Ph),
                    Clen = acr_h2_conn:h2parsedheaders_clen(Ph),
                    Hdrs = acr_grpc_codec:md_decode(acr_h2_conn:h2parsedheaders_headers(Ph)),
                    case (not (Perr =:= "")) of
                        true -> gc_complete_stream(
                            gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                            Sid,
                            13,
                            ("malformed response headers: " ++ Perr),
                            #{}
                        );
                        false -> case ((Hst >= 100) andalso (Hst < 200)) of
                            true -> case (al_truthy(Es) orelse (Hst =:= 101)) of
                                true -> gc_complete_stream(
                                    gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                                    Sid,
                                    13,
                                    "invalid informational response",
                                    #{}
                                );
                                false -> case (gcstream_interim(S) >= 8) of
                                    true -> gc_complete_stream(
                                        gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 11)),
                                        Sid,
                                        13,
                                        "too many interim responses",
                                        #{}
                                    );
                                    false -> gc_put(St1, Sid, gcstream_with_interim(S, al_wrap((gcstream_interim(S) + 1))))
                                end
                            end;
                            false -> case (al_truthy(Es) andalso (Clen > 0)) of
                                true -> gc_complete_stream(
                                    gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                                    Sid,
                                    13,
                                    "content-length mismatch",
                                    #{}
                                );
                                false -> case al_truthy(Es) of
                                    true -> StMsg = gc_resolve_status(Hst, Hdrs, #{}, true),
                                    S1 = gcstream_with_clen(
                                        gcstream_with_headers(gcstream_with_http_status(gcstream_with_headers_done(S, true), Hst), Hdrs),
                                        Clen
                                    ),
                                    gc_complete_stream(gc_put(St1, Sid, S1), Sid, al_car(StMsg), al_cdr(StMsg), #{});
                                    false -> gc_put(
                                        St1,
                                        Sid,
                                        gcstream_with_clen(
                                            gcstream_with_headers(gcstream_with_http_status(gcstream_with_headers_done(S, true), Hst), Hdrs),
                                            Clen
                                        )
                                    )
                                end
                            end
                        end
                    end;
                    false -> case (not al_truthy(Es)) of
                        true -> gc_complete_stream(
                            gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                            Sid,
                            13,
                            "trailers without END_STREAM",
                            #{}
                        );
                        false -> case ((gcstream_clen(S) >= 0) andalso (not (gcstream_recv_bytes(S) =:= gcstream_clen(S)))) of
                            true -> gc_complete_stream(
                                gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                                Sid,
                                13,
                                "content-length mismatch",
                                #{}
                            );
                            false -> Ph_1 = acr_h2_conn:parse_header_block(pairs, 2),
                            Perr_1 = acr_h2_conn:h2parsedheaders_err(Ph_1),
                            case (not (Perr_1 =:= "")) of
                                true ->
                                    gc_complete_stream(
                                        gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                                        Sid,
                                        13,
                                        ("malformed trailers: " ++ Perr_1),
                                        #{}
                                    );
                                false ->
                                    Trl = acr_grpc_codec:md_decode(acr_h2_conn:h2parsedheaders_headers(Ph_1)),
                                    Fr = case al_truthy(grpc_input_pending_p(gcstream_in_buf(S))) of
                                        true -> al_cons(13, "truncated grpc response frame");
                                        false -> nil
                                    end,
                                    StMsg_1 = case (not (Fr =:= nil orelse Fr =:= [])) of
                                        true -> Fr;
                                        false -> gc_resolve_status(gcstream_http_status(S), gcstream_headers(S), Trl, nil)
                                    end,
                                    gc_complete_stream(St1, Sid, al_car(StMsg_1), al_cdr(StMsg_1), Trl)
                            end
                        end
                    end
                end
        end;
        _ -> nil
    end.

%% Credit the connection receive window once a quarter of it is consumed.
% local
% -spec gc_credit_conn(gcconn(), integer()) -> gcconn().
gc_credit_conn(St, N) ->
    Un = al_wrap((gcconn_conn_unacked(St) + N)),
    case (Un >= al_wrap(al_div(gc_conn_win(), 4))) of
        true ->
            gc_push(
                gcconn_with_conn_unacked(gcconn_with_conn_recv_win(St, al_wrap((gcconn_conn_recv_win(St) + Un))), 0),
                acr_h2:acr_h2_frame_window_update(0, Un)
            );
        false -> gcconn_with_conn_unacked(St, Un)
    end.

%% Handle an incoming DATA frame on client stream sid.
% local
% !caps: (!io !actors !try)
% -spec gc_on_data(gcconn(), acr_h2:h2frame()) -> gcconn() | nil.
gc_on_data(St, Frame) ->
    Sid = acr_h2:h2frame_stream_id(Frame),
    Flags = acr_h2:h2frame_flags(Frame),
    Payload = acr_h2:h2frame_payload(Frame),
    N = al_len(Payload),
    Es = (not ((Flags band 1) =:= 0)),
    Cwin = al_wrap((gcconn_conn_recv_win(St) - N)),
    case al_truthy(gc_idle_or_bad_sid_p(St, Sid)) of
        true -> gc_fatal(St, 1, "DATA on idle or invalid stream");
        false -> case (Cwin < 0) of
            true -> gc_fatal(St, 3, "connection receive window exceeded");
            false -> St0 = gc_credit_conn(gcconn_with_conn_recv_win(St, Cwin), N),
            Ss = gcconn_streams(St0),
            case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gcstream_done(maps:get(Sid, Ss, nil)))) of
                true -> St0;
                false ->
                    S = maps:get(Sid, Ss, nil),
                    Swin = al_wrap((gcstream_recv_win(S) - N)),
                    case (not al_truthy(gcstream_headers_done(S))) of
                        true -> gc_complete_stream(
                            gc_push(St0, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                            Sid,
                            13,
                            "DATA before response HEADERS",
                            #{}
                        );
                        false -> case (Swin < 0) of
                            true -> gc_complete_stream(
                                gc_push(St0, acr_h2:acr_h2_frame_rst_stream(Sid, 3)),
                                Sid,
                                13,
                                "stream flow control error",
                                #{}
                            );
                            false -> Data = acr_grpc_codec:strip_data(Flags, Payload),
                            Nbytes = al_wrap((gcstream_recv_bytes(S) + al_len(Data))),
                            Clen = gcstream_clen(S),
                            case ((Clen >= 0) andalso ((Nbytes > Clen) orelse (al_truthy(Es) andalso (not (Nbytes =:= Clen))))) of
                                true ->
                                    gc_complete_stream(
                                        gc_push(St0, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                                        Sid,
                                        13,
                                        "content-length mismatch",
                                        #{}
                                    );
                                false ->
                                    Fr = grpc_feed_frames(gcstream_in_buf(S), Data, gcconn_max_recv(St0), Es),
                                    Ferr = grpcfeedres_err(Fr),
                                    Mq1 = mq_push_list(gcstream_in_msgs(S), grpcfeedres_msgs(Fr)),
                                    Rw = gcstream_recv_waiter(S),
                                    Deliver = ((not (Rw =:= nil orelse Rw =:= [])) andalso (not al_truthy(mq_empty_p(Mq1)))),
                                    PopRes = case al_truthy(Deliver) of
                                        true -> mq_pop(Mq1);
                                        false -> al_cons(nil, Mq1)
                                    end,
                                    PopM = al_car(PopRes),
                                    RemMq = al_cdr(PopRes),
                                    S1 = gcstream_with_recv_bytes(
                                        gcstream_with_recv_waiter(
                                            gcstream_with_in_msgs(
                                                gcstream_with_in_buf(
                                                    gcstream_with_unacked(gcstream_with_recv_win(S, Swin), al_wrap((gcstream_unacked(S) + N))),
                                                    grpcfeedres_buf(Fr)
                                                ),
                                                RemMq
                                            ),
                                            case al_truthy(Deliver) of
                                                true -> nil;
                                                false -> Rw
                                            end
                                        ),
                                        Nbytes
                                    ),
                                    St1 = gc_credit_stream(gc_put(St0, Sid, S1), Sid),
                                    case (al_truthy(Deliver) andalso (not (PopM =:= nil orelse PopM =:= []))) of
                                        true -> gc_ack_recv(Rw, {grpcrecvmsg, PopM});
                                        false -> nil
                                    end,
                                    case (not (Ferr =:= nil orelse Ferr =:= [])) of
                                        true -> gc_complete_stream(
                                            gc_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 8)),
                                            Sid,
                                            al_car(Ferr),
                                            al_cdr(Ferr),
                                            #{}
                                        );
                                        false -> case al_truthy(Es) of
                                            true -> StMsg = gc_resolve_status(gcstream_http_status(S1), gcstream_headers(S1), #{}, (Nbytes =:= 0)),
                                            gc_complete_stream(St1, Sid, al_car(StMsg), al_cdr(StMsg), #{});
                                            false -> St1
                                        end
                                    end
                            end
                        end
                    end
            end
        end
    end.

%% Maximum send window across active (non-done) client streams (or -2^32 when none are active).
% local
% -spec gc_max_win(#{integer() => gcstream()}, list(integer()), integer()) -> integer().
gc_max_win(Ss, Ks, Best) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Best;
        false ->
            S = maps:get(al_car(Ks), Ss, nil),
            case al_truthy(gcstream_done(S)) of
                true -> gc_max_win(Ss, al_cdr(Ks), Best);
                false ->
                    W = gcstream_send_win(S),
                    gc_max_win(
                        Ss,
                        al_cdr(Ks),
                        case (W > Best) of
                            true -> W;
                            false -> Best
                        end
                    )
            end
    end.

%% Adjust every active stream send window by delta in one linear pass (overflow already checked against peak).
% local
% -spec gc_adjust_wins(#{integer() => gcstream()}, list(integer()), integer()) -> #{integer() => gcstream()}.
gc_adjust_wins(Ss, Ks, Delta) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ss;
        false ->
            Sid = al_car(Ks),
            S = maps:get(Sid, Ss, nil),
            case al_truthy(gcstream_done(S)) of
                true -> gc_adjust_wins(Ss, al_cdr(Ks), Delta);
                false ->
                    gc_adjust_wins(
                        al_put(Ss, Sid, gcstream_with_send_win(S, al_wrap((gcstream_send_win(S) + Delta)))),
                        al_cdr(Ks),
                        Delta
                    )
            end
    end.

%% Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st).
% local
% -spec gc_settings_loop(gcconn(), string(), integer()) -> {integer(), gcconn()}.
gc_settings_loop(St, P, _Off) ->
    Ss = gcconn_streams(St),
    OldIw = gcconn_peer_init_win(St),
    Mw = case al_truthy(acr_grpc_codec:grpc_settings_has_iws_p(P, 0, al_len(P))) of
        true -> gc_max_win(Ss, maps:keys(Ss), -4294967296);
        false -> -4294967296
    end,
    Res = acr_grpc_codec:grpc_parse_settings(
        P,
        OldIw,
        Mw,
        gcconn_peer_max_frame(St),
        gcconn_peer_max_streams(St),
        true
    ),
    Err = acr_grpc_codec:grpcsettings_err(Res),
    case (not (Err =:= 0)) of
        true -> al_cons(Err, St);
        false ->
            Enc0 = gcconn_enc(St),
            Enc1 = case al_truthy(acr_grpc_codec:grpcsettings_has_ht(Res)) of
                true ->
                    acr_h2:acr_h2_hpack_set_proto_max(
                        acr_h2:acr_h2_hpack_set_proto_max(Enc0, acr_grpc_codec:grpcsettings_min_ht(Res)),
                        acr_grpc_codec:grpcsettings_ht(Res)
                    );
                false -> Enc0
            end,
            Iw = acr_grpc_codec:grpcsettings_iw(Res),
            Delta = al_wrap((Iw - OldIw)),
            Ss1 = case (Delta =:= 0) of
                true -> Ss;
                false -> gc_adjust_wins(Ss, maps:keys(Ss), Delta)
            end,
            al_cons(0, gcconn_with_peer_max_streams(
    gcconn_with_peer_max_frame(
        gcconn_with_peer_init_win(gcconn_with_streams(gcconn_with_enc(St, Enc1), Ss1), Iw),
        acr_grpc_codec:grpcsettings_mf(Res)
    ),
    acr_grpc_codec:grpcsettings_ms(Res)
))
    end.

%% Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules.
% local
% !caps: (!io !actors !try)
% -spec gc_on_window_update(gcconn(), integer(), integer()) -> gcconn() | nil.
gc_on_window_update(St, Sid, Inc) ->
    case ((Inc =:= 0) andalso (Sid =:= 0)) of
        true -> gc_fatal(St, 1, "zero connection WINDOW_UPDATE");
        false -> case (Inc =:= 0) of
            true -> case maps:is_key(Sid, gcconn_streams(St)) of
                true -> gc_complete_stream(
                    gc_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, 1)),
                    Sid,
                    13,
                    "zero stream WINDOW_UPDATE",
                    #{}
                );
                false -> case ((Sid >= gcconn_next_sid(St)) orelse ((Sid band 1) =:= 0)) of
                    true -> gc_fatal(St, 1, "zero WINDOW_UPDATE on idle stream");
                    false -> gc_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, 1))
                end
            end;
            false -> case (Sid =:= 0) of
                true -> Nw = al_wrap((gcconn_conn_send_win(St) + Inc)),
                case (Nw > 2147483647) of
                    true -> gc_fatal(St, 3, "connection window overflow");
                    false -> gc_drain(gcconn_with_conn_send_win(St, Nw))
                end;
                false -> case maps:is_key(Sid, gcconn_streams(St)) of
                    true -> S = maps:get(Sid, gcconn_streams(St), nil),
                    Nw_1 = al_wrap((gcstream_send_win(S) + Inc)),
                    case (Nw_1 > 2147483647) of
                        true ->
                            gc_complete_stream(
                                gc_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, 3)),
                                Sid,
                                13,
                                "stream send window overflow",
                                #{}
                            );
                        false -> gc_drain(gc_put(St, Sid, gcstream_with_send_win(S, Nw_1)))
                    end;
                    false -> case al_truthy(gc_idle_or_bad_sid_p(St, Sid)) of
                        true -> gc_fatal(St, 1, "WINDOW_UPDATE on idle or invalid stream");
                        false -> St
                    end
                end
            end
        end
    end.

%% Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes.
% local
% !caps: (!actors !try)
% -spec gc_fail_streams(gcconn(), list(integer()), integer(), integer(), string()) -> gcconn().
gc_fail_streams(St, Ks, LastSid, Code, Detail) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            Sid = al_car(Ks),
            gc_fail_streams(
                case (Sid > LastSid) of
                    true -> gc_complete_stream(St, Sid, Code, Detail, #{});
                    false -> St
                end,
                al_cdr(Ks),
                LastSid,
                Code,
                Detail
            )
    end.

%% Dispatch one incoming HTTP/2 frame on the streaming client connection.
% local
% !caps: (!io !actors !try)
% -spec gc_on_frame(gcconn(), acr_h2:h2frame()) -> gcconn() | nil.
gc_on_frame(St, Frame) ->
    Ftype = acr_h2:h2frame_ftype(Frame),
    Flags = acr_h2:h2frame_flags(Frame),
    Sid = acr_h2:h2frame_stream_id(Frame),
    Payload = acr_h2:h2frame_payload(Frame),
    case (not (gcconn_cont_sid(St) =:= 0)) of
        true -> case ((not (Ftype =:= 9)) orelse (not (Sid =:= gcconn_cont_sid(St)))) of
            true -> gc_fatal(St, 1, "expected CONTINUATION");
            false ->
                Chunks = al_cons(Payload, gcconn_cont_chunks(St)),
                case ((al_len(Chunks) > 64) orelse (acr_grpc_codec:chunks_len(Chunks, 0) > 262144)) of
                    true -> gc_fatal(St, 11, "header block too large");
                    false -> case ((Flags band 4) =:= 0) of
                        true -> gcconn_with_cont_chunks(St, Chunks);
                        false -> gc_finish_headers(
                            gcconn_with_cont_es(gcconn_with_cont_chunks(gcconn_with_cont_sid(St, 0), nil), nil),
                            Sid,
                            bytes_concat(lists:reverse(Chunks)),
                            gcconn_cont_es(St)
                        )
                    end
                end
        end;
        false -> case ((not al_truthy(gcconn_got_settings(St))) andalso
            (not ((Ftype =:= 4) andalso ((Flags band 1) =:= 0)))) of
            true -> gc_fatal(St, 1, "first server frame must be SETTINGS");
            false -> case (Ftype =:= 0) of
                true -> gc_on_data(St, Frame);
                false -> case (Ftype =:= 1) of
                    true -> case al_truthy(gc_idle_or_bad_sid_p(St, Sid)) of
                        true -> gc_fatal(St, 1, "HEADERS on idle or invalid stream");
                        false ->
                            Es = (not ((Flags band 1) =:= 0)),
                            Eh = (not ((Flags band 4) =:= 0)),
                            Block = acr_grpc_codec:strip_headers(Flags, Payload),
                            case al_truthy(Eh) of
                                true -> gc_finish_headers(St, Sid, Block, Es);
                                false -> gcconn_with_cont_es(gcconn_with_cont_chunks(gcconn_with_cont_sid(St, Sid), [Block]), Es)
                            end
                    end;
                    false -> case (Ftype =:= 3) of
                        true -> case al_truthy(gc_idle_or_bad_sid_p(St, Sid)) of
                            true -> gc_fatal(St, 1, "RST_STREAM on idle or invalid stream");
                            false ->
                                Ecode = acr_grpc_codec:rd_u32(Payload, 0),
                                gc_complete_stream(
                                    St,
                                    Sid,
                                    case (Ecode =:= 8) of
                                        true -> 1;
                                        false -> case (Ecode =:= 7) of
                                            true -> 14;
                                            false -> case (Ecode =:= 11) of
                                                true -> 8;
                                                false -> 13
                                            end
                                        end
                                    end,
                                    ("stream reset (HTTP/2 error " ++ al_str(Ecode) ++ ")"),
                                    #{}
                                )
                        end;
                        false -> case (Ftype =:= 4) of
                            true -> case (not ((Flags band 1) =:= 0)) of
                                true -> St;
                                false ->
                                    R = gc_settings_loop(St, Payload, 0),
                                    case (not (al_car(R) =:= 0)) of
                                        true -> gc_fatal(St, al_car(R), "invalid SETTINGS");
                                        false ->
                                            St1 = gc_ctl_reserve(gcconn_with_got_settings(al_cdr(R), true)),
                                            case (St1 =:= nil orelse St1 =:= []) of
                                                true -> nil;
                                                false -> gc_drain(gc_push(St1, acr_h2:acr_h2_frame_settings_ack()))
                                            end
                                    end
                            end;
                            false -> case (Ftype =:= 5) of
                                true -> gc_fatal(St, 1, "PUSH_PROMISE received with ENABLE_PUSH=0");
                                false -> case (Ftype =:= 6) of
                                    true -> case (not ((Flags band 1) =:= 0)) of
                                        true -> St;
                                        false ->
                                            St1_1 = gc_ctl_reserve(St),
                                            case (St1_1 =:= nil orelse St1_1 =:= []) of
                                                true -> nil;
                                                false -> gc_push(St1_1, acr_h2:acr_h2_frame_ping(Payload, true))
                                            end
                                    end;
                                    false -> case (Ftype =:= 7) of
                                        true -> Lsid = (acr_grpc_codec:rd_u32(Payload, 0) band 2147483647),
                                        Ecode_1 = acr_grpc_codec:rd_u32(Payload, 4),
                                        gc_fail_streams(
                                            gcconn_with_goaway_in(St, true),
                                            maps:keys(gcconn_streams(St)),
                                            Lsid,
                                            14,
                                            ("connection GOAWAY (HTTP/2 error " ++ al_str(Ecode_1) ++ ")")
                                        );
                                        false -> case (Ftype =:= 8) of
                                            true -> gc_on_window_update(St, Sid, (acr_grpc_codec:rd_u32(Payload, 0) band 2147483647));
                                            false -> case (Ftype =:= 9) of
                                                true -> gc_fatal(St, 1, "unexpected CONTINUATION");
                                                false -> St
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

%% Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL).
% local
% !caps: (!actors !try)
% -spec gc_expire_due(gcconn(), list(integer()), integer()) -> gcconn().
gc_expire_due(St, Ks, Now) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> St;
        false ->
            Sid = al_car(Ks),
            S = maps:get(Sid, gcconn_streams(St), nil),
            D = gcstream_deadline(S),
            gc_expire_due(
                case ((not al_truthy(gcstream_done(S))) andalso (D > 0) andalso (D =< Now)) of
                    true ->
                        gc_complete_stream(
                            gc_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, 8)),
                            Sid,
                            4,
                            "deadline exceeded",
                            #{}
                        );
                    false -> St
                end,
                al_cdr(Ks),
                Now
            )
    end.

%% Earliest active stream deadline in ns, or 0 when no active stream has a deadline.
% local
% -spec gc_next_deadline(#{integer() => gcstream()}, list(integer()), integer()) -> integer().
gc_next_deadline(Ss, Ks, Best) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Best;
        false ->
            S = maps:get(al_car(Ks), Ss, nil),
            D = gcstream_deadline(S),
            Next = case ((not al_truthy(gcstream_done(S))) andalso (D > 0) andalso ((Best =:= 0) orelse (D < Best))) of
                true -> D;
                false -> Best
            end,
            gc_next_deadline(Ss, al_cdr(Ks), Next)
    end.

%% Flush buffered outbound frames to the transport.
% local
% !caps: (!io !actors !try)
% -spec gc_flush(gcconn()) -> boolean().
gc_flush(St) ->
    Wb = gcconn_wbuf(St),
    case (Wb =:= nil orelse Wb =:= []) of
        true -> true;
        false -> acr_grpc_tls:tr_write_all(gcconn_tr(St), bytes_concat(lists:reverse(Wb)), 10000)
    end.

%% Shutdown transport and mark every unfinished stream failed with UNAVAILABLE.
% local
% !caps: (!io !actors !try)
% -spec gc_shutdown(gcconn(), string()) -> gcconn().
gc_shutdown(St, Detail) ->
    acr_grpc_tls:tr_close(gcconn_tr(St)),
    gc_fail_streams(St, maps:keys(gcconn_streams(St)), 0, 14, Detail).

%% Serve remaining buffered messages and final responses after transport EOF until closed or empty.
% local
% !caps: (!actors !try)
% -spec gc_closed_loop(gcconn()) -> atom().
gc_closed_loop(St) ->
    case (al_len(gcconn_streams(St)) =:= 0) of
        true -> closed;
        false ->
            receive
                {gcrecv, Sid, ReplyTo, Tok} -> gc_closed_loop(gc_on_recv(St, Sid, ReplyTo, Tok));
                {gcfinish, Sid_1, ReplyTo_1, Tok_1} -> gc_closed_loop(gc_on_finish(St, Sid_1, ReplyTo_1, Tok_1));
                {gcsend, _Sid, _P, ReplyTo_2, Tok_2} -> acr_grpc_tls:grpc_send(ReplyTo_2, {gcboolres, Tok_2, nil}),
                gc_closed_loop(St);
                {gcclosesend, _Sid_1, ReplyTo_3, Tok_3} -> acr_grpc_tls:grpc_send(ReplyTo_3, {gcboolres, Tok_3, nil}),
                gc_closed_loop(St);
                {gcopen, _P_1, _M, _T, ReplyTo_4, Tok_4} -> acr_grpc_tls:grpc_send(ReplyTo_4, {gcopenres, Tok_4, -1}),
                gc_closed_loop(St);
                {gccancel, Sid_2} -> gc_closed_loop(gc_on_cancel(St, Sid_2));
                {gcclose, ReplyTo_5, Tok_5} -> acr_grpc_tls:grpc_send(ReplyTo_5, {gcboolres, Tok_5, true}),
                closed
            after 5000 ->
                closed
            end
    end.

%% Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing).
% local
% !caps: (!io !actors !try)
% -spec gc_reader_loop(acr_h2:h2transport(), string(), integer(), pid()) -> atom().
gc_reader_loop(Tr, Buf, Off, Coord) ->
    case gs_read_frame_step(Tr, Buf, Off) of
        {gsrfok, Frame, Nbuf, Noff} -> case (not al_truthy(acr_grpc_tls:grpc_send(Coord, {gcinframe, Frame}))) of
            true -> 'coord-gone';
            false ->
                receive
                    {gcreadnext} -> gc_reader_loop(Tr, Nbuf, Noff, Coord);
                    [down, P, _] when (P =:= Coord) -> 'coord-down'
                after 20000 ->
                    'coord-timeout'
                end
        end;
        {gsrferr, Code, Detail} -> acr_grpc_tls:grpc_send(Coord, {gcinend, Code, Detail}),
        'proto-err';
        {gsrfeof} -> acr_grpc_tls:grpc_send(Coord, {gcinend, 0, "eof"}),
        eof;
        _ -> nil
    end.

%% Handle one coordinator message, returning updated state or nil when connection closed.
% local
% !caps: (!io !actors !try)
% -spec gc_handle_msg(gcconn(), pid(), integer()) -> gcconn() | nil.
gc_handle_msg(St, Reader, Until) ->
    WaitMs = case (Until > 0) of
        true -> acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns());
        false -> 60000
    end,
    receive
        {gcinframe, Frame} -> case al_truthy(acr_grpc_tls:grpc_send(Reader, {gcreadnext})) of
            true -> gc_on_frame(St, Frame);
            false ->
                gc_shutdown(St, "reader unavailable"),
                nil
        end;
        {gcinend, Code, Detail} -> case (Code =:= 0) of
            true ->
                St1 = gc_shutdown(St, Detail),
                gc_closed_loop(St1),
                nil;
            false -> gc_fatal(St, Code, Detail)
        end;
        [down, P, _] when (P =:= Reader) -> St1_1 = gc_shutdown(St, "connection closed"),
        gc_closed_loop(St1_1),
        nil;
        {gcopen, Path, Md, Tmo, ReplyTo, Tok} -> gc_on_open(St, Path, Md, Tmo, ReplyTo, Tok);
        {gcsend, Sid, Payload, ReplyTo_1, Tok_1} -> gc_on_send(St, Sid, Payload, ReplyTo_1, Tok_1);
        {gcsendcancel, Sid_1, Tok_2} -> gc_on_send_cancel(St, Sid_1, Tok_2);
        {gcclosesend, Sid_2, ReplyTo_2, Tok_3} -> gc_on_close_send(St, Sid_2, ReplyTo_2, Tok_3);
        {gcclosesendcancel, Sid_3, Tok_4} -> gc_on_close_send_cancel(St, Sid_3, Tok_4);
        {gcrecv, Sid_4, ReplyTo_3, Tok_5} -> gc_on_recv(St, Sid_4, ReplyTo_3, Tok_5);
        {gcrecvcancel, Sid_5, Tok_6} -> gc_on_recv_cancel(St, Sid_5, Tok_6);
        {gccancel, Sid_6} -> gc_on_cancel(St, Sid_6);
        {gcfinish, Sid_7, ReplyTo_4, Tok_7} -> gc_on_finish(St, Sid_7, ReplyTo_4, Tok_7);
        {gcclose, ReplyTo_5, Tok_8} -> St1_2 = gc_push(St, acr_h2:acr_h2_frame_goaway(0, 0, "client close")),
        gc_flush(St1_2),
        Ok = acr_grpc_tls:tr_close(gcconn_tr(St1_2)),
        gc_fail_streams(St1_2, maps:keys(gcconn_streams(St1_2)), 0, 14, "client closed"),
        acr_grpc_tls:grpc_send(ReplyTo_5, {gcboolres, Tok_8, Ok}),
        nil
    after WaitMs ->
        St
    end.

%% Main coordinator loop for a streaming gRPC client connection.
% local
% !caps: (!io !actors !try)
% -spec gc_loop(gcconn(), pid()) -> atom().
gc_loop(St, Reader) ->
    Now = acr_net:acr_monotonic_ns(),
    S0 = gc_drain(gc_expire_due(St, maps:keys(gcconn_streams(St)), Now)),
    case (not al_truthy(gc_flush(S0))) of
        true ->
            gc_shutdown(S0, "write failed"),
            'write-failed';
        false ->
            S1 = gcconn_with_wbuf(S0, nil),
            Until = gc_next_deadline(gcconn_streams(S1), maps:keys(gcconn_streams(S1)), 0),
            R = gc_handle_msg(S1, Reader, Until),
            case (R =:= nil orelse R =:= []) of
                true -> closed;
                false -> gc_loop(R, Reader)
            end
    end.

%% Start a streaming client coordinator over transport tr.
% local
% !caps: (!io !actors !try)
% -spec gc_start_conn(acr_h2:h2transport(), pid() | nil, string(), string(), integer(), string(), string(), integer(), integer()) -> grpcstreamconn() | nil.
gc_start_conn(Tr, Ctl, Scheme, Auth, Cipher, Alpn, PeerCert, MaxRecv, MaxSend) ->
    InitWire = (acr_h2:acr_h2_preface() ++ acr_h2:acr_h2_frame_settings([al_cons(2, 0), al_cons(4, gc_stream_win()), al_cons(5, 16384), al_cons(6, 65536)]) ++ acr_h2:acr_h2_frame_window_update(0, al_wrap((gc_conn_win() - 65535)))),
    Mr = case (MaxRecv > 0) of
        true -> acr_grpc_codec:imin(MaxRecv, 16777216);
        false -> 4194304
    end,
    Ms = case (MaxSend > 0) of
        true -> acr_grpc_codec:imin(MaxSend, 16777216);
        false -> 4194304
    end,
    case (not al_truthy(acr_grpc_tls:tr_write_all(Tr, InitWire, 10000))) of
        true ->
            acr_grpc_tls:tr_close(Tr),
            nil;
        false ->
            Coord = spawn(fun() -> al_apply(fun() -> Me = self(),
    Reader = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Me),
    acr_grpc_tls:tr_watch(Tr),
    gc_reader_loop(Tr, "", 0, Me) end, nil) end),
    St = make_gcconn(
        Tr,
        Scheme,
        Auth,
        acr_h2:acr_h2_hpack_new(4096),
        acr_h2:acr_h2_hpack_new(4096),
        #{},
        1,
        0,
        nil,
        nil,
        gc_conn_win(),
        0,
        65535,
        65535,
        16384,
        100,
        nil,
        nil,
        0,
        Mr,
        Ms,
        nil
    ),
    erlang:monitor(process, Reader),
    gc_loop(St, Reader) end, nil) end),
            make_grpcstreamconn(Coord, Tr, Ctl, Auth, Cipher, Alpn, PeerCert)
    end.

%% Connect a cleartext h2c streaming gRPC client with explicit message size bounds.
% !caps: (!io !actors !try)
% -spec grpc_stream_connect_opts(string(), integer(), integer(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect_opts(Host, Port, MaxRecv, MaxSend) ->
    Fd = acr_net:acr_tcp_connect_opt(Host, Port, 10000),
    case (Fd =:= nil orelse Fd =:= []) of
        true -> nil;
        false ->
            gc_start_conn(
                acr_h2:h2tcptransport(Fd),
                nil,
                "http",
                (Host ++ ":" ++ al_str(Port)),
                0,
                "",
                "",
                MaxRecv,
                MaxSend
            )
    end.

%% Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds.
% !caps: (!io !actors !try)
% -spec grpc_stream_connect(string(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect(Host, Port) ->
    grpc_stream_connect_opts(Host, Port, 4194304, 4194304).

%% Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_stream_connect_tls_opts(string(), integer(), string(), #{atom() => string()}, integer(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect_tls_opts(Host, Port, Sni, Opts, MaxRecv, MaxSend) ->
    Link = grpc_h2_connect_tls(Host, Port, Sni, Opts),
    case (Link =:= nil orelse Link =:= []) of
        true -> nil;
        false ->
            Auth = (case (al_len(Sni) > 0) of
    true -> Sni;
    false -> Host
end ++ ":" ++ al_str(Port)),
            gc_start_conn(
                grpctlslink_transport(Link),
                grpctlslink_ctl(Link),
                "https",
                Auth,
                grpctlslink_cipher(Link),
                grpctlslink_alpn(Link),
                grpctlslink_peer_cert(Link),
                MaxRecv,
                MaxSend
            )
    end.

%% Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_stream_connect_tls(string(), integer(), string(), #{atom() => string()}) -> grpcstreamconn() | nil.
grpc_stream_connect_tls(Host, Port, Sni, Opts) ->
    grpc_stream_connect_tls_opts(Host, Port, Sni, Opts, 4194304, 4194304).

%% Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors).
% local
% !caps: !actors
% -spec await_gc_reply(pid(), integer(), integer(), integer()) -> gcreply() | nil.
await_gc_reply(Coord, Tok, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {gcopenres, T0, S} when (T0 =:= Tok) -> {gcopenres, T0, S};
        {gcboolres, T0_1, Ok} when (T0_1 =:= Tok) -> {gcboolres, T0_1, Ok};
        {gcrecvres, T0_2, Item} when (T0_2 =:= Tok) -> {gcrecvres, T0_2, Item};
        {gcfinishres, T0_3, Resp} when (T0_3 =:= Tok) -> {gcfinishres, T0_3, Resp}
    after W ->
        nil
    end,
    case (not (Got =:= nil orelse Got =:= [])) of
        true -> Got;
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Coord)) of
                true -> await_gc_reply(
                    Coord,
                    Tok,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 250
                    end,
                    al_wrap((Rem - W))
                );
                false -> await_gc_reply(Coord, Tok, 0, 0)
            end
        end
    end.

%% Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid.
% local
% !caps: (!io !actors)
% -spec open_stream_impl(grpcstreamconn(), string(), string(), #{string() => string()}, integer()) -> grpcclientstream() | nil.
open_stream_impl(Conn, Service, Method, Md, TimeoutMs) ->
    Coord = grpcstreamconn_coord(Conn),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> nil;
        false ->
            Path = ("/" ++ Service ++ "/" ++ Method),
            Tok = acr_net:acr_monotonic_ns(),
            Deadline = case (TimeoutMs > 0) of
                true -> al_wrap((Tok + al_wrap((acr_grpc_codec:imin(TimeoutMs, 86400000) * 1000000))));
                false -> 0
            end,
            Me = self(),
            (Coord ! {gcopen, Path, Md, TimeoutMs, Me, Tok}),
            Sid = case await_gc_reply(Coord, Tok, 25, 10000) of
                {gcopenres, _, S} -> S;
                _ -> -1
            end,
            case (Sid < 0) of
                true -> nil;
                false -> make_grpcclientstream(Coord, Sid, Deadline)
            end
    end.

%% Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened.
% !caps: (!io !actors)
% -spec grpc_open_bidi(grpcstreamconn(), string(), string(), #{string() => string()}, integer()) -> grpcclientstream() | nil.
grpc_open_bidi(Conn, Service, Method, Md, TimeoutMs) ->
    open_stream_impl(Conn, Service, Method, Md, TimeoutMs).

%% Open a client-streaming RPC on conn; returns nil if the stream cannot be opened.
% !caps: (!io !actors)
% -spec grpc_open_client_stream(grpcstreamconn(), string(), string(), #{string() => string()}, integer()) -> grpcclientstream() | nil.
grpc_open_client_stream(Conn, Service, Method, Md, TimeoutMs) ->
    open_stream_impl(Conn, Service, Method, Md, TimeoutMs).

%% Remaining wait budget in ms for a client stream operation (clamped to cap-ms).
% local
% !caps: !io
% -spec stream_wait_ms(grpcclientstream(), integer()) -> integer().
stream_wait_ms(Cs, CapMs) ->
    D = grpcclientstream_deadline(Cs),
    case (D > 0) of
        true -> acr_grpc_codec:imin(CapMs, al_wrap((acr_grpc_codec:ms_until(D, acr_net:acr_monotonic_ns()) + 2000)));
        false -> CapMs
    end.

%% Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed.
% !caps: (!io !actors)
% -spec grpc_client_send(grpcclientstream(), string()) -> boolean().
grpc_client_send(Cs, Payload) ->
    Coord = grpcclientstream_coord(Cs),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> nil;
        false ->
            Sid = grpcclientstream_sid(Cs),
            Tok = acr_net:acr_monotonic_ns(),
            Me = self(),
            Wait = stream_wait_ms(Cs, 60000),
            (Coord ! {gcsend, Sid, Payload, Me, Tok}),
            case await_gc_reply(Coord, Tok, 25, Wait) of
                {gcboolres, _, Ok} -> Ok;
                _ -> case al_truthy(a___acr_rt_pid_alive(Coord)) of
                    true -> (Coord ! {gcsendcancel, Sid, Tok});
                    false -> nil
                end,
                nil
            end
    end.

%% Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages.
% !caps: (!io !actors)
% -spec grpc_client_close_send(grpcclientstream()) -> boolean().
grpc_client_close_send(Cs) ->
    Coord = grpcclientstream_coord(Cs),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> nil;
        false ->
            Sid = grpcclientstream_sid(Cs),
            Tok = acr_net:acr_monotonic_ns(),
            Me = self(),
            Wait = stream_wait_ms(Cs, 30000),
            (Coord ! {gcclosesend, Sid, Me, Tok}),
            case await_gc_reply(Coord, Tok, 25, Wait) of
                {gcboolres, _, Ok} -> Ok;
                _ -> case al_truthy(a___acr_rt_pid_alive(Coord)) of
                    true -> (Coord ! {gcclosesendcancel, Sid, Tok});
                    false -> nil
                end,
                nil
            end
    end.

%% Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms.
% !caps: (!io !actors)
% -spec grpc_client_recv_timeout(grpcclientstream(), integer()) -> grpcrecvitem().
grpc_client_recv_timeout(Cs, TimeoutMs) ->
    Coord = grpcclientstream_coord(Cs),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> {grpcrecverr, 14, "connection closed"};
        false ->
            Sid = grpcclientstream_sid(Cs),
            Tok = acr_net:acr_monotonic_ns(),
            Me = self(),
            Wait = case (TimeoutMs > 0) of
                true -> TimeoutMs;
                false -> stream_wait_ms(Cs, 60000)
            end,
            (Coord ! {gcrecv, Sid, Me, Tok}),
            case await_gc_reply(Coord, Tok, 25, Wait) of
                {gcrecvres, _, Item} -> Item;
                _ -> case al_truthy(a___acr_rt_pid_alive(Coord)) of
                    true ->
                        (Coord ! {gcrecvcancel, Sid, Tok}),
                        {grpcrecverr, 4, "recv timeout"};
                    false -> {grpcrecverr, 14, "connection closed"}
                end
            end
    end.

%% Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline.
% !caps: (!io !actors)
% -spec grpc_client_recv(grpcclientstream()) -> grpcrecvitem().
grpc_client_recv(Cs) ->
    grpc_client_recv_timeout(Cs, 0).

%% Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL).
% !caps: !actors
% -spec grpc_client_cancel(grpcclientstream()) -> boolean().
grpc_client_cancel(Cs) ->
    (grpcclientstream_coord(Cs) ! {gccancel, grpcclientstream_sid(Cs)}),
    true.

%% Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages.
% !caps: (!io !actors)
% -spec grpc_client_finish(grpcclientstream()) -> grpcstreamresponse().
grpc_client_finish(Cs) ->
    Coord = grpcclientstream_coord(Cs),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> stream_err(14, "connection closed");
        false ->
            Tok = acr_net:acr_monotonic_ns(),
            Me = self(),
            Wait = stream_wait_ms(Cs, 60000),
            (Coord ! {gcfinish, grpcclientstream_sid(Cs), Me, Tok}),
            case await_gc_reply(Coord, Tok, 25, Wait) of
                {gcfinishres, _, Resp} -> Resp;
                _ -> case al_truthy(a___acr_rt_pid_alive(Coord)) of
                    true -> stream_err(4, "deadline exceeded");
                    false -> stream_err(14, "connection closed")
                end
            end
    end.

%% Rotate TLS sending keys on a streaming client connection; nil on h2c.
% !caps: !actors
% -spec grpc_stream_rekey(grpcstreamconn(), boolean()) -> boolean().
grpc_stream_rekey(Conn, RequestPeer) ->
    Ctl = grpcstreamconn_ctl(Conn),
    case (Ctl =:= nil orelse Ctl =:= []) of
        true -> nil;
        false -> grpc_h2_tls_rekey(Ctl, RequestPeer)
    end.

%% Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure.
% !caps: (!io !actors !try)
% -spec grpc_stream_close(grpcstreamconn()) -> boolean().
grpc_stream_close(Conn) ->
    Coord = grpcstreamconn_coord(Conn),
    Tok = acr_net:acr_monotonic_ns(),
    Me = self(),
    erlang:monitor(process, Coord),
    case grpcstreamconn_transport(Conn) of
        _ -> nil;
        _ -> erlang:monitor(process, writer);
        _ -> nil
    end,
    (Coord ! {gcclose, Me, Tok}),
    Ok = receive
        {gcboolres, T0, R} when (T0 =:= Tok) -> receive
            [down, P, _] when (P =:= Coord) -> true
        after 5000 ->
            nil
        end,
        R;
        [down, P_1, _] when (P_1 =:= Coord) -> nil
    after 5000 ->
        nil
    end,
    case grpcstreamconn_transport(Conn) of
        _ -> Ok;
        _ -> receive
            [down, P_2, Reason] ->
                case (P_2 =:= writer) of
                    true -> case al_truthy(Ok) of true -> ((Reason =:= normal) orelse (Reason =:= noproc)); false -> nil end;
                    false -> error(invalid_message)
                end
        after 5000 ->
            nil
        end;
        _ -> nil
    end.

%% Transfer a transport only after acknowledged admission; otherwise close it here.
% local
% !caps: (!io !actors !try)
% -spec gs_handoff(pid(), acr_h2:h2transport(), string()) -> boolean().
gs_handoff(Mgr, Tr, Pc) ->
    Deadline = al_wrap((acr_net:acr_monotonic_ns() + 1000000000)),
    case (al_truthy(acr_grpc_tls:grpc_send(Mgr, {gsmgraccept, Tr, Pc, self(), Deadline})) andalso
        al_truthy(receive
            {gsacceptacked, D, Owned} when (D =:= Deadline) -> Owned;
            [down, P, _] when (P =:= Mgr) -> nil
        end)) of
        true -> true;
        false ->
            acr_grpc_tls:tr_close(Tr),
            nil
    end.

%% One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket.
% local
% !caps: (!io !fs-ro !actors !try)
% -spec gs_tls_hs_one(integer(), acr_tls:tlsservercfg(), integer(), pid(), pid()) -> atom().
gs_tls_hs_one(Fd, Cfg, Tmo, Mgr, Lp) ->
    Link = grpc_tls_link(acr_tls:acr_tls_accept_fd_opts(Fd, Cfg, Tmo)),
    Me = self(),
    acr_grpc_tls:grpc_send(Lp, {gshsdone, Me}),
    case (Link =:= nil orelse Link =:= []) of
        true -> failed;
        false ->
            gs_handoff(Mgr, grpctlslink_transport(Link), grpctlslink_peer_cert(Link)),
            accepted
    end.

%% Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors.
% local
% !caps: (!io !actors)
% -spec gs_hs_reap(gshs()) -> gshs().
gs_hs_reap(Hs) ->
    receive
        {gshsdone, A} -> gs_hs_reap(maps:remove(A, Hs));
        [down, A_1, _] -> case maps:is_key(A_1, Hs) of
            true -> acr_net:acr_tcp_close(maps:get(A_1, Hs, nil));
            false -> nil
        end,
        gs_hs_reap(maps:remove(A_1, Hs))
    after 0 ->
        Hs
    end.

%% Close every in-flight handshake socket so a stopping server never waits for slow clients.
% local
% !caps: !io
% -spec gs_hs_cancel(gshs(), list(pid())) -> boolean().
gs_hs_cancel(Hs, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            acr_net:acr_tcp_close(maps:get(al_car(Ks), Hs, nil)),
            gs_hs_cancel(Hs, al_cdr(Ks))
    end.

%% Wait (bounded by until) for cancelled handshake actors to report or exit.
% local
% !caps: (!io !actors)
% -spec gs_hs_drain(gshs(), integer()) -> boolean().
gs_hs_drain(Hs, Until) ->
    Left = acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()),
    case ((al_len(Hs) =:= 0) orelse (Left =:= 0)) of
        true -> (al_len(Hs) =:= 0);
        false ->
            receive
                {gshsdone, A} -> gs_hs_drain(maps:remove(A, Hs), Until);
                [down, A_1, _] -> gs_hs_drain(maps:remove(A_1, Hs), Until)
            after Left ->
                gs_hs_drain(Hs, Until)
            end
    end.

%% TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256).
% !caps: (!io !fs-ro !actors !try)
% -spec gs_tls_accept_loop(integer(), acr_tls:tlsservercfg(), integer(), pid(), gshs()) -> atom().
gs_tls_accept_loop(Lfd, Cfg, Tmo, Mgr, Hs) ->
    Fd = acr_net:acr_tcp_accept_opt(Lfd, -1),
    Hs1 = gs_hs_reap(Hs),
    case (not (Fd =:= nil orelse Fd =:= [])) of
        true -> case (al_len(Hs1) >= 256) of
            true ->
                acr_net:acr_tcp_close(Fd),
                gs_tls_accept_loop(Lfd, Cfg, Tmo, Mgr, Hs1);
            false ->
                Lp = self(),
                A = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Mgr),
    gs_tls_hs_one(Fd, Cfg, Tmo, Mgr, Lp) end, nil) end),
                erlang:monitor(process, A),
                gs_tls_accept_loop(Lfd, Cfg, Tmo, Mgr, al_put(Hs1, A, Fd))
        end;
        false -> case al_null(acr_net:acr_tcp_read_opt(Lfd, 0, 0)) of
            true -> gs_hs_cancel(Hs1, maps:keys(Hs1)),
            gs_hs_drain(Hs1, al_wrap((acr_net:acr_monotonic_ns() + 2000000000))),
            acr_grpc_tls:grpc_send(Mgr, {gsmgracceptordone}),
            stopped;
            false -> receive
            after 20 ->
                nil
            end,
            gs_tls_accept_loop(Lfd, Cfg, Tmo, Mgr, Hs1)
        end
    end.

%% Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes.
% !caps: (!io !actors !try)
% -spec gs_tcp_accept_loop(integer(), pid()) -> atom().
gs_tcp_accept_loop(Lfd, Mgr) ->
    Fd = acr_net:acr_tcp_accept_opt(Lfd, -1),
    case (not (Fd =:= nil orelse Fd =:= [])) of
        true -> gs_handoff(Mgr, acr_h2:h2tcptransport(Fd), ""),
        gs_tcp_accept_loop(Lfd, Mgr);
        false -> case al_null(acr_net:acr_tcp_read_opt(Lfd, 0, 0)) of
            true -> acr_grpc_tls:grpc_send(Mgr, {gsmgracceptordone}),
            stopped;
            false -> receive
            after 20 ->
                nil
            end,
            gs_tcp_accept_loop(Lfd, Mgr)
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

al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

