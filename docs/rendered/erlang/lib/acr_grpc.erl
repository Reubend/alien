% [Alien pure view (erlang) | 232 fns, 26 structs | 134 effectful]
% effects: spawn=9
-module(acr_grpc).
-export([grpc_ok/0, grpc_cancelled/0, grpc_unknown/0, grpc_invalid_argument/0, grpc_deadline_exceeded/0, grpc_not_found/0, grpc_already_exists/0, grpc_permission_denied/0, grpc_resource_exhausted/0, grpc_failed_precondition/0, grpc_aborted/0, grpc_out_of_range/0, grpc_unimplemented/0, grpc_internal/0, grpc_unavailable/0, grpc_data_loss/0, grpc_unauthenticated/0, grpc_status_name/1, grpc_code/1, grpctlskeyupdate/1, make_grpctlslink/5, grpctlslink_transport/1, grpctlslink_ctl/1, grpctlslink_cipher/1, grpctlslink_alpn/1, grpctlslink_peer_cert/1, grpcrecvmsg/1, grpcrecveof/0, grpcrecverr/2, grpcstreamconn_transport/1, grpcstreamconn_ctl/1, grpcstreamconn_authority/1, grpcstreamconn_cipher/1, grpcstreamconn_alpn/1, grpcstreamconn_peer_cert/1, grpcclientstream_sid/1, make_grpcresponse/5, grpcresponse_status/1, grpcresponse_message/1, grpcresponse_payload/1, grpcresponse_headers/1, grpcresponse_trailers/1, make_grpcstreamresponse/5, grpcstreamresponse_status/1, grpcstreamresponse_message/1, grpcstreamresponse_messages/1, grpcstreamresponse_headers/1, grpcstreamresponse_trailers/1, grpcclient_h2/1, grpcclient_transport/1, grpcclient_ctl/1, grpcclient_authority/1, grpcclient_cipher/1, grpcclient_alpn/1, grpcclient_peer_cert/1, grpc_pct_encode/1, grpc_pct_decode/1, grpc_base64_encode/1, grpc_base64_decode/1, grpc_binary_metadata_values/2, grpc_parse_timeout/1, grpc_format_timeout/1, grpc_http_status_to_code/1, grpc_reply_full/4, grpc_ok/1, grpc_error/2, grpc_status_ok/0, grpc_status_error/2, grpc_new_routes/0, make_grpcroutes/2, grpcroutes_unary/1, grpcroutes_stream/1, grpc_route_unary/4, grpc_route_stream/4, grpc_route_client_stream/4, grpc_route_bidi/4, grpc_with_interceptor/2, grpc_with_post_interceptor/2, grpc_default_server_opts/0, grpc_max_message/0, grpc_h2_tls_transport/1, grpc_h2_start_tls/4, grpc_h2_connect_tls/4, grpc_h2_tls_rekey/2, grpc_dispatch_unary/5, grpc_dispatch_stream/5, grpc_emit/2, grpc_stream_send/2, grpc_stream_recv_timeout/2, grpc_stream_recv/1, grpc_server_start_dispatch_opts/4, grpc_server_start_opts/3, grpc_server_start/2, grpc_server_start_dispatch_tls_opts/7, grpc_server_start_tls_opts/6, grpc_server_start_tls/5, grpc_server_port/1, grpc_server_stop/1, grpc_connect/2, grpc_connect_tls/4, grpc_call_raw/5, grpc_call_stream/6, grpc_call/6, grpc_rekey/2, grpc_close/1, grpc_stream_connect/2, grpc_stream_connect_opts/4, grpc_stream_connect_tls/4, grpc_stream_connect_tls_opts/6, grpc_open_bidi/5, grpc_open_client_stream/5, grpc_client_send/2, grpc_client_close_send/1, grpc_client_recv/1, grpc_client_recv_timeout/2, grpc_client_cancel/1, grpc_client_finish/1, grpc_stream_rekey/2, grpc_stream_close/1]).
-export_type([gsdispatchof/0]).

%% Unary handler result: response message bytes (sent only when status is GRPC-OK), status code,
%% status message, and custom trailing metadata.
-record(grpcreply, {payload, status, message, trailers}).

%% Final status of a server-streaming handler (its messages were already sent by emit).
-record(grpcstatus, {status, message, trailers}).

%% One registered unary method; the nominal wrapper keeps route maps free of raw callback containers.
-record(grpcunarym, {f}).

%% Handle given to a server-streaming handler for sending response messages with grpc-emit.
-record(grpcemitter, {coord, sid, me}).

%% One registered server-streaming method, wrapped like GrpcUnaryM.
-record(grpcstreamm, {f}).

%% Handle given to a client-streaming or bidirectional handler for incremental recv and optional send.
-record(grpcstream, {coord, sid, can_send}).

%% One registered client-streaming method wrapper.
-record(grpcclientstreamm, {f}).

%% One registered bidirectional streaming method wrapper.
-record(grpcbidim, {f}).

%% Call context passed to server interceptors: method path, decoded metadata, monotonic deadline ns (0 = none),
%% and RPC kind ('unary, 'server-stream, 'client-stream, 'bidi).
-record(grpccallinfo, {path, metadata, deadline_ns, kind}).

%% Nominal wrapper for one pre-call interceptor.
-record(grpcinterceptorm, {f}).

%% Nominal wrapper for one post-call interceptor.
-record(grpcpostinterceptorm, {f}).

%% Route tables keyed by "/<service>/<method>" plus ordered pre/post interceptor chains; covariant !e
%% publishes every handler and interceptor capability statically.
-record(grpcroutesof, {unary, stream, client_stream, bidi, interceptors, post_interceptors}).

%% Server bounds: message sizes (clamped to the 16 MiB framing limit), streams per connection, RPC
%% lifetime (0 = only grpc-timeout), acceptors (compatibility only), handshake timeout, and the idle
%% budget after which a connection with no progress is closed with GOAWAY. 256 connections per server.
-record(grpcserveropts, {max_recv, max_send, max_streams, max_handler_ms, acceptors, handshake_ms, idle_ms}).

%% Running gRPC server handle.
-record(grpcserver, {lfd, port, mgr}).

%% Incremental segmented input, O(1) FIFO message queue, and pull waiter state for one stream.
-record(gsinstate, {active, buf, msgs, err, waiter}).

%% Per-stream server state: path, headers, chunks, windows, response queue, trailers, deadline, clen, and input.
-record(gsstream, {path, headers, chunks, recv_bytes, recv_win, unacked, remote_closed, watcher, send_win, resp_started, out, out_off, out_bytes, trailers, finished, waiter, deadline, rx_at, clen, data_bytes, in}).

%% What a running server dispatches through: a caller-supplied thunk or a route table (use-routes
%% selects). Both publish their handlers' effects as the covariant !e, so no call here is dynamic.
-record(gsdisp, {thunk, routes, use_routes}).

%% Server connection coordinator state threaded through its actor loop; wbuf holds wire bytes (newest
%% first), progress-at the last progress event, activity its count, rx-progress the body bytes since
%% the last unit, and watchers every live handler watcher (cancelled ones included) with the stream it runs (0 once
%% its stream finished); idle holds the watchers that reported their handler gone and may take a new stream.
-record(gsconn, {tr, dec, enc, streams, last_sid, cont_sid, cont_chunks, cont_es, conn_recv_win, conn_unacked, conn_send_win, peer_init_win, peer_max_frame, got_settings, goaway_in, wbuf, wbytes, routes_dispatch, routes_paths, opts, peer_cert, preface_until, cont_at, progress_at, activity, rx_progress, buf_bytes, watchers, idle, flood}).

%% Result of applying a SETTINGS payload: err is 0 or an HTTP/2 error code.
-record(gsset, {err, st}).

%% Result of one round-robin DATA drain pass.
-record(gspass, {st, progressed}).

%% Server manager state: routes, bounds, live connections, and the count of acceptor loops (the h2c
%% accept loop or the TLS handshake pool) that have not reported done.
-record(gsmgr, {routes_dispatch, routes_paths, opts, conns, loops}).

%% Control messages accepted by a TLS transport writer actor (defined in lib/acr_grpc_tls.aln).
%% -type grpctlsctl() :: acr_grpc_tls:grpctlsctl().

%% Established TLS 1.3 ALPN h2 link (defined in lib/acr_grpc_stream.aln).
%% -type grpctlslink() :: acr_grpc_stream:grpctlslink().

%% Incremental receive item for server/client gRPC streams (defined in lib/acr_grpc_stream.aln).
%% -type grpcrecvitem() :: acr_grpc_stream:grpcrecvitem().

%% Multiplexed streaming gRPC client connection (defined in lib/acr_grpc_stream.aln).
%% -type grpcstreamconn() :: acr_grpc_stream:grpcstreamconn().

%% Open client/bidi stream handle on a GrpcStreamConn.
%% -type grpcclientstream() :: acr_grpc_stream:grpcclientstream().

%% Unary method implementation: (request bytes, metadata) -> GrpcReply, publishing its own effects !e.
%% -type grpcunaryfnof() :: fun((string(), #{string() => string()}) -> grpcreply()).

%% Unary handler at the default ACR handler effects, for callers naming the type without an !e.
%% -type grpcunaryfn() :: grpcunaryfnof().

%% Server-streaming method implementation: (request, metadata, emitter) -> GrpcStatus, effects !e.
%% -type grpcstreamfnof() :: fun((string(), #{string() => string()}, grpcemitter()) -> grpcstatus()).

%% Server-streaming handler at the default ACR handler effects.
%% -type grpcstreamfn() :: grpcstreamfnof().

%% Client-streaming method implementation: (metadata, stream) -> GrpcReply, effects !e.
%% -type grpcclientstreamfnof() :: fun((#{string() => string()}, grpcstream()) -> grpcreply()).

%% Client-streaming handler at the default ACR handler effects.
%% -type grpcclientstreamfn() :: grpcclientstreamfnof().

%% Bidirectional streaming method implementation: (metadata, stream) -> GrpcStatus, effects !e.
%% -type grpcbidifnof() :: fun((#{string() => string()}, grpcstream()) -> grpcstatus()).

%% Bidirectional streaming handler at the default ACR handler effects.
%% -type grpcbidifn() :: grpcbidifnof().

%% Result of a pre-call server interceptor: allow with updated metadata or reject immediately with status.
%% -type grpcinterceptres() :: {grpcinterceptallow, #{string() => string()}} | {grpcinterceptdeny, integer(), string(), #{string() => string()}}.

%% Pre-call server interceptor function with covariant effect variable !e.
%% -type grpcinterceptorof() :: fun((grpccallinfo()) -> grpcinterceptres()).

%% Post-call server interceptor receiving (info, status, message, trailers) and returning updated trailers.
%% -type grpcpostinterceptorof() :: fun((grpccallinfo(), integer(), string(), #{string() => string()}) -> #{string() => string()}).

%% Route table at the default ACR handler effects.
%% -type grpcroutes() :: grpcroutesof().

%% Outcome of a unary call (defined in lib/acr_grpc_stream.aln).
%% -type grpcresponse() :: acr_grpc_stream:grpcresponse().

%% Outcome of a streaming call (defined in lib/acr_grpc_stream.aln).
%% -type grpcstreamresponse() :: acr_grpc_stream:grpcstreamresponse().

%% Connected gRPC client handle (defined in lib/acr_grpc_stream.aln).
%% -type grpcclient() :: acr_grpc_stream:grpcclient().

%% Messages to a pooled handler watcher: run stream sid in a fresh handler actor, or cancel stream sid (0 stops
%% the watcher; a stale id is ignored).
%% -type gswatchmsg() :: {gswatchrun, integer(), string(), string(), #{string() => string()}, integer()} | {gswatchcancel, integer()}.

%% Messages handled by a server connection coordinator: frames and end-of-input from its reader,
%% streamed messages, client-stream pulls and final statuses from handler actors, idle reports, and stop.
%% -type gsmsg() :: {gsinframe, acr_h2:h2frame(), integer()} | {gsinend, integer(), string()} | {gsemit, integer(), string(), pid(), integer()} | {gsemitcancel, integer(), integer()} | {gspull, integer(), pid(), integer()} | {gspullcancel, integer(), integer()} | {gsfinish, integer(), integer(), string(), string(), boolean(), #{string() => string()}} | {gswatchidle, pid()} | {gsstop}.

%% Acknowledgements to streaming handler emit and pull operations.
%% -type gsack() :: {gsackok, integer(), boolean()} | {gspullres, integer(), grpcrecvitem()}.

%% The coordinator admits just one frame at a time from the reader.
%% -type gsreadack() :: {gsreadnext}.

%% Dispatch thunk of a running server: starts the method registered at path for one stream, as the entry of that
%% stream's fresh handler actor. Its !e publishes the handler capabilities, so no dispatch here is dynamic. It should
%% end by tail-calling grpc-dispatch-unary or grpc-dispatch-stream: work after the final status still holds an
%% in-flight handler slot, with no stream deadline left to cancel it. A top-level function is spawned directly, so no
%% closure is copied per call.
-type gsdispatchof() :: fun((pid(), integer(), string(), string(), #{string() => string()}) -> boolean()).

%% Live connections: coordinator pid to its transport (closed by the manager if the coordinator crashes).
%% -type gsconns() :: #{pid() => acr_h2:h2transport()}.

% module acr_grpc

%% gRPC status 0: the call completed successfully.
% -spec grpc_ok() -> integer().
grpc_ok() ->
    0.

%% gRPC status 1: the call was cancelled (typically by the caller).
% -spec grpc_cancelled() -> integer().
grpc_cancelled() ->
    1.

%% gRPC status 2: unknown error (also used for unmapped HTTP statuses and crashed handlers).
% -spec grpc_unknown() -> integer().
grpc_unknown() ->
    2.

%% gRPC status 3: the client supplied an invalid argument.
% -spec grpc_invalid_argument() -> integer().
grpc_invalid_argument() ->
    3.

%% gRPC status 4: the deadline expired before the call completed.
% -spec grpc_deadline_exceeded() -> integer().
grpc_deadline_exceeded() ->
    4.

%% gRPC status 5: a requested entity was not found.
% -spec grpc_not_found() -> integer().
grpc_not_found() ->
    5.

%% gRPC status 6: the entity the client tried to create already exists.
% -spec grpc_already_exists() -> integer().
grpc_already_exists() ->
    6.

%% gRPC status 7: the caller lacks permission for the operation.
% -spec grpc_permission_denied() -> integer().
grpc_permission_denied() ->
    7.

%% gRPC status 8: a resource (such as the message size bound) was exhausted.
% -spec grpc_resource_exhausted() -> integer().
grpc_resource_exhausted() ->
    8.

%% gRPC status 9: the system is not in a state required for the operation.
% -spec grpc_failed_precondition() -> integer().
grpc_failed_precondition() ->
    9.

%% gRPC status 10: the operation was aborted (concurrency conflict).
% -spec grpc_aborted() -> integer().
grpc_aborted() ->
    10.

%% gRPC status 11: the operation was attempted past the valid range.
% -spec grpc_out_of_range() -> integer().
grpc_out_of_range() ->
    11.

%% gRPC status 12: the method is not implemented or not registered.
% -spec grpc_unimplemented() -> integer().
grpc_unimplemented() ->
    12.

%% gRPC status 13: an internal invariant (including wire framing) was broken.
% -spec grpc_internal() -> integer().
grpc_internal() ->
    13.

%% gRPC status 14: the service is unavailable (transport failure, refused stream, GOAWAY).
% -spec grpc_unavailable() -> integer().
grpc_unavailable() ->
    14.

%% gRPC status 15: unrecoverable data loss or corruption.
% -spec grpc_data_loss() -> integer().
grpc_data_loss() ->
    15.

%% gRPC status 16: the request lacks valid authentication credentials.
% -spec grpc_unauthenticated() -> integer().
grpc_unauthenticated() ->
    16.

%% Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
% -spec grpc_status_name(integer()) -> string().
grpc_status_name(Code) ->
    acr_grpc_stream:grpc_status_name_impl(Code).

%% Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
% -spec grpc_code(atom()) -> integer().
grpc_code(Name) ->
    acr_grpc_stream:grpc_code_impl(Name).

%% Ask a TLS transport writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
% -spec grpctlskeyupdate(boolean()) -> grpctlsctl().
grpctlskeyupdate(RequestPeer) ->
    acr_grpc_tls:grpctlskeyupdate(RequestPeer).

%% Construct a GrpcTlsLink (re-export wrapper).
% -spec make_grpctlslink(acr_h2:h2transport(), pid(), integer(), string(), string()) -> grpctlslink().
make_grpctlslink(Tr, Ctl, Cipher, Alpn, Pc) ->
    acr_grpc_stream:make_grpctlslink(Tr, Ctl, Cipher, Alpn, Pc).

%% Transport of a GrpcTlsLink.
% -spec grpctlslink_transport(grpctlslink()) -> acr_h2:h2transport().
grpctlslink_transport(L) ->
    acr_grpc_stream:grpctlslink_transport(L).

%% Control pid of a GrpcTlsLink.
% -spec grpctlslink_ctl(grpctlslink()) -> pid().
grpctlslink_ctl(L) ->
    acr_grpc_stream:grpctlslink_ctl(L).

%% Negotiated TLS cipher suite of a GrpcTlsLink.
% -spec grpctlslink_cipher(grpctlslink()) -> integer().
grpctlslink_cipher(L) ->
    acr_grpc_stream:grpctlslink_cipher(L).

%% Negotiated ALPN protocol of a GrpcTlsLink.
% -spec grpctlslink_alpn(grpctlslink()) -> string().
grpctlslink_alpn(L) ->
    acr_grpc_stream:grpctlslink_alpn(L).

%% Peer DER certificate of a GrpcTlsLink.
% -spec grpctlslink_peer_cert(grpctlslink()) -> string().
grpctlslink_peer_cert(L) ->
    acr_grpc_stream:grpctlslink_peer_cert(L).

%% Construct a received message item.
% -spec grpcrecvmsg(string()) -> grpcrecvitem().
grpcrecvmsg(Payload) ->
    acr_grpc_stream:grpcrecvmsg(Payload).

%% Construct an end-of-stream item.
% -spec grpcrecveof() -> grpcrecvitem().
grpcrecveof() ->
    acr_grpc_stream:grpcrecveof().

%% Construct a stream receive error item.
% -spec grpcrecverr(integer(), string()) -> grpcrecvitem().
grpcrecverr(Code, Detail) ->
    acr_grpc_stream:grpcrecverr(Code, Detail).

%% Transport of a GrpcStreamConn.
% -spec grpcstreamconn_transport(grpcstreamconn()) -> acr_h2:h2transport().
grpcstreamconn_transport(C) ->
    acr_grpc_stream:grpcstreamconn_transport(C).

%% TLS control handle of a GrpcStreamConn.
% -spec grpcstreamconn_ctl(grpcstreamconn()) -> pid() | nil.
grpcstreamconn_ctl(C) ->
    acr_grpc_stream:grpcstreamconn_ctl(C).

%% Authority string of a GrpcStreamConn.
% -spec grpcstreamconn_authority(grpcstreamconn()) -> string().
grpcstreamconn_authority(C) ->
    acr_grpc_stream:grpcstreamconn_authority(C).

%% Negotiated TLS cipher of a GrpcStreamConn.
% -spec grpcstreamconn_cipher(grpcstreamconn()) -> integer().
grpcstreamconn_cipher(C) ->
    acr_grpc_stream:grpcstreamconn_cipher(C).

%% Negotiated ALPN protocol of a GrpcStreamConn.
% -spec grpcstreamconn_alpn(grpcstreamconn()) -> string().
grpcstreamconn_alpn(C) ->
    acr_grpc_stream:grpcstreamconn_alpn(C).

%% Peer DER certificate of a GrpcStreamConn.
% -spec grpcstreamconn_peer_cert(grpcstreamconn()) -> string().
grpcstreamconn_peer_cert(C) ->
    acr_grpc_stream:grpcstreamconn_peer_cert(C).

%% HTTP/2 stream ID of an open GrpcClientStream.
% -spec grpcclientstream_sid(grpcclientstream()) -> integer().
grpcclientstream_sid(Cs) ->
    acr_grpc_stream:grpcclientstream_sid(Cs).

make_grpcreply(Payload, Status, Message, Trailers) -> #grpcreply{payload = Payload, status = Status, message = Message, trailers = Trailers}.
grpcreply_p(X) -> is_record(X, grpcreply).
grpcreply_payload(#grpcreply{payload = Val}) -> Val.
grpcreply_with_payload(Rec, Val) -> Rec#grpcreply{payload = Val}.
grpcreply_status(#grpcreply{status = Val}) -> Val.
grpcreply_with_status(Rec, Val) -> Rec#grpcreply{status = Val}.
grpcreply_message(#grpcreply{message = Val}) -> Val.
grpcreply_with_message(Rec, Val) -> Rec#grpcreply{message = Val}.
grpcreply_trailers(#grpcreply{trailers = Val}) -> Val.
grpcreply_with_trailers(Rec, Val) -> Rec#grpcreply{trailers = Val}.

make_grpcstatus(Status, Message, Trailers) -> #grpcstatus{status = Status, message = Message, trailers = Trailers}.
grpcstatus_p(X) -> is_record(X, grpcstatus).
grpcstatus_status(#grpcstatus{status = Val}) -> Val.
grpcstatus_with_status(Rec, Val) -> Rec#grpcstatus{status = Val}.
grpcstatus_message(#grpcstatus{message = Val}) -> Val.
grpcstatus_with_message(Rec, Val) -> Rec#grpcstatus{message = Val}.
grpcstatus_trailers(#grpcstatus{trailers = Val}) -> Val.
grpcstatus_with_trailers(Rec, Val) -> Rec#grpcstatus{trailers = Val}.

make_grpcunarym(F) -> #grpcunarym{f = F}.
grpcunarym_p(X) -> is_record(X, grpcunarym).
grpcunarym_f(#grpcunarym{f = Val}) -> Val.
grpcunarym_with_f(Rec, Val) -> Rec#grpcunarym{f = Val}.

make_grpcemitter(Coord, Sid, Me) -> #grpcemitter{coord = Coord, sid = Sid, me = Me}.
grpcemitter_p(X) -> is_record(X, grpcemitter).
grpcemitter_coord(#grpcemitter{coord = Val}) -> Val.
grpcemitter_with_coord(Rec, Val) -> Rec#grpcemitter{coord = Val}.
grpcemitter_sid(#grpcemitter{sid = Val}) -> Val.
grpcemitter_with_sid(Rec, Val) -> Rec#grpcemitter{sid = Val}.
grpcemitter_me(#grpcemitter{me = Val}) -> Val.
grpcemitter_with_me(Rec, Val) -> Rec#grpcemitter{me = Val}.

make_grpcstreamm(F) -> #grpcstreamm{f = F}.
grpcstreamm_p(X) -> is_record(X, grpcstreamm).
grpcstreamm_f(#grpcstreamm{f = Val}) -> Val.
grpcstreamm_with_f(Rec, Val) -> Rec#grpcstreamm{f = Val}.

make_grpcstream(Coord, Sid, CanSend) -> #grpcstream{coord = Coord, sid = Sid, can_send = CanSend}.
grpcstream_p(X) -> is_record(X, grpcstream).
grpcstream_coord(#grpcstream{coord = Val}) -> Val.
grpcstream_with_coord(Rec, Val) -> Rec#grpcstream{coord = Val}.
grpcstream_sid(#grpcstream{sid = Val}) -> Val.
grpcstream_with_sid(Rec, Val) -> Rec#grpcstream{sid = Val}.
grpcstream_can_send(#grpcstream{can_send = Val}) -> Val.
grpcstream_with_can_send(Rec, Val) -> Rec#grpcstream{can_send = Val}.

make_grpcclientstreamm(F) -> #grpcclientstreamm{f = F}.
grpcclientstreamm_p(X) -> is_record(X, grpcclientstreamm).
grpcclientstreamm_f(#grpcclientstreamm{f = Val}) -> Val.
grpcclientstreamm_with_f(Rec, Val) -> Rec#grpcclientstreamm{f = Val}.

make_grpcbidim(F) -> #grpcbidim{f = F}.
grpcbidim_p(X) -> is_record(X, grpcbidim).
grpcbidim_f(#grpcbidim{f = Val}) -> Val.
grpcbidim_with_f(Rec, Val) -> Rec#grpcbidim{f = Val}.

make_grpccallinfo(Path, Metadata, DeadlineNs, Kind) -> #grpccallinfo{path = Path, metadata = Metadata, deadline_ns = DeadlineNs, kind = Kind}.
grpccallinfo_p(X) -> is_record(X, grpccallinfo).
grpccallinfo_path(#grpccallinfo{path = Val}) -> Val.
grpccallinfo_with_path(Rec, Val) -> Rec#grpccallinfo{path = Val}.
grpccallinfo_metadata(#grpccallinfo{metadata = Val}) -> Val.
grpccallinfo_with_metadata(Rec, Val) -> Rec#grpccallinfo{metadata = Val}.
grpccallinfo_deadline_ns(#grpccallinfo{deadline_ns = Val}) -> Val.
grpccallinfo_with_deadline_ns(Rec, Val) -> Rec#grpccallinfo{deadline_ns = Val}.
grpccallinfo_kind(#grpccallinfo{kind = Val}) -> Val.
grpccallinfo_with_kind(Rec, Val) -> Rec#grpccallinfo{kind = Val}.

make_grpcinterceptorm(F) -> #grpcinterceptorm{f = F}.
grpcinterceptorm_p(X) -> is_record(X, grpcinterceptorm).
grpcinterceptorm_f(#grpcinterceptorm{f = Val}) -> Val.
grpcinterceptorm_with_f(Rec, Val) -> Rec#grpcinterceptorm{f = Val}.

make_grpcpostinterceptorm(F) -> #grpcpostinterceptorm{f = F}.
grpcpostinterceptorm_p(X) -> is_record(X, grpcpostinterceptorm).
grpcpostinterceptorm_f(#grpcpostinterceptorm{f = Val}) -> Val.
grpcpostinterceptorm_with_f(Rec, Val) -> Rec#grpcpostinterceptorm{f = Val}.

make_grpcroutesof(Unary, Stream, ClientStream, Bidi, Interceptors, PostInterceptors) -> #grpcroutesof{unary = Unary, stream = Stream, client_stream = ClientStream, bidi = Bidi, interceptors = Interceptors, post_interceptors = PostInterceptors}.
grpcroutesof_p(X) -> is_record(X, grpcroutesof).
grpcroutesof_unary(#grpcroutesof{unary = Val}) -> Val.
grpcroutesof_with_unary(Rec, Val) -> Rec#grpcroutesof{unary = Val}.
grpcroutesof_stream(#grpcroutesof{stream = Val}) -> Val.
grpcroutesof_with_stream(Rec, Val) -> Rec#grpcroutesof{stream = Val}.
grpcroutesof_client_stream(#grpcroutesof{client_stream = Val}) -> Val.
grpcroutesof_with_client_stream(Rec, Val) -> Rec#grpcroutesof{client_stream = Val}.
grpcroutesof_bidi(#grpcroutesof{bidi = Val}) -> Val.
grpcroutesof_with_bidi(Rec, Val) -> Rec#grpcroutesof{bidi = Val}.
grpcroutesof_interceptors(#grpcroutesof{interceptors = Val}) -> Val.
grpcroutesof_with_interceptors(Rec, Val) -> Rec#grpcroutesof{interceptors = Val}.
grpcroutesof_post_interceptors(#grpcroutesof{post_interceptors = Val}) -> Val.
grpcroutesof_with_post_interceptors(Rec, Val) -> Rec#grpcroutesof{post_interceptors = Val}.

%% Construct a GrpcResponse.
% -spec make_grpcresponse(integer(), string(), string(), #{string() => string()}, #{string() => string()}) -> grpcresponse().
make_grpcresponse(Status, Msg, Payload, Hdrs, Trl) ->
    acr_grpc_stream:make_grpcresponse(Status, Msg, Payload, Hdrs, Trl).

%% Status code of a GrpcResponse.
% -spec grpcresponse_status(grpcresponse()) -> integer().
grpcresponse_status(R) ->
    acr_grpc_stream:grpcresponse_status(R).

%% Decoded status message of a GrpcResponse.
% -spec grpcresponse_message(grpcresponse()) -> string().
grpcresponse_message(R) ->
    acr_grpc_stream:grpcresponse_message(R).

%% Payload bytes of a GrpcResponse.
% -spec grpcresponse_payload(grpcresponse()) -> string().
grpcresponse_payload(R) ->
    acr_grpc_stream:grpcresponse_payload(R).

%% Response headers of a GrpcResponse.
% -spec grpcresponse_headers(grpcresponse()) -> #{string() => string()}.
grpcresponse_headers(R) ->
    acr_grpc_stream:grpcresponse_headers(R).

%% Response trailers of a GrpcResponse.
% -spec grpcresponse_trailers(grpcresponse()) -> #{string() => string()}.
grpcresponse_trailers(R) ->
    acr_grpc_stream:grpcresponse_trailers(R).

%% Construct a GrpcStreamResponse.
% -spec make_grpcstreamresponse(integer(), string(), list(string()), #{string() => string()}, #{string() => string()}) -> grpcstreamresponse().
make_grpcstreamresponse(Status, Msg, Msgs, Hdrs, Trl) ->
    acr_grpc_stream:make_grpcstreamresponse(Status, Msg, Msgs, Hdrs, Trl).

%% Status code of a GrpcStreamResponse.
% -spec grpcstreamresponse_status(grpcstreamresponse()) -> integer().
grpcstreamresponse_status(R) ->
    acr_grpc_stream:grpcstreamresponse_status(R).

%% Decoded status message of a GrpcStreamResponse.
% -spec grpcstreamresponse_message(grpcstreamresponse()) -> string().
grpcstreamresponse_message(R) ->
    acr_grpc_stream:grpcstreamresponse_message(R).

%% Received message payloads of a GrpcStreamResponse.
% -spec grpcstreamresponse_messages(grpcstreamresponse()) -> list(string()).
grpcstreamresponse_messages(R) ->
    acr_grpc_stream:grpcstreamresponse_messages(R).

%% Response headers of a GrpcStreamResponse.
% -spec grpcstreamresponse_headers(grpcstreamresponse()) -> #{string() => string()}.
grpcstreamresponse_headers(R) ->
    acr_grpc_stream:grpcstreamresponse_headers(R).

%% Response trailers of a GrpcStreamResponse.
% -spec grpcstreamresponse_trailers(grpcstreamresponse()) -> #{string() => string()}.
grpcstreamresponse_trailers(R) ->
    acr_grpc_stream:grpcstreamresponse_trailers(R).

make_grpcserveropts(MaxRecv, MaxSend, MaxStreams, MaxHandlerMs, Acceptors, HandshakeMs, IdleMs) -> #grpcserveropts{max_recv = MaxRecv, max_send = MaxSend, max_streams = MaxStreams, max_handler_ms = MaxHandlerMs, acceptors = Acceptors, handshake_ms = HandshakeMs, idle_ms = IdleMs}.
grpcserveropts_p(X) -> is_record(X, grpcserveropts).
grpcserveropts_max_recv(#grpcserveropts{max_recv = Val}) -> Val.
grpcserveropts_with_max_recv(Rec, Val) -> Rec#grpcserveropts{max_recv = Val}.
grpcserveropts_max_send(#grpcserveropts{max_send = Val}) -> Val.
grpcserveropts_with_max_send(Rec, Val) -> Rec#grpcserveropts{max_send = Val}.
grpcserveropts_max_streams(#grpcserveropts{max_streams = Val}) -> Val.
grpcserveropts_with_max_streams(Rec, Val) -> Rec#grpcserveropts{max_streams = Val}.
grpcserveropts_max_handler_ms(#grpcserveropts{max_handler_ms = Val}) -> Val.
grpcserveropts_with_max_handler_ms(Rec, Val) -> Rec#grpcserveropts{max_handler_ms = Val}.
grpcserveropts_acceptors(#grpcserveropts{acceptors = Val}) -> Val.
grpcserveropts_with_acceptors(Rec, Val) -> Rec#grpcserveropts{acceptors = Val}.
grpcserveropts_handshake_ms(#grpcserveropts{handshake_ms = Val}) -> Val.
grpcserveropts_with_handshake_ms(Rec, Val) -> Rec#grpcserveropts{handshake_ms = Val}.
grpcserveropts_idle_ms(#grpcserveropts{idle_ms = Val}) -> Val.
grpcserveropts_with_idle_ms(Rec, Val) -> Rec#grpcserveropts{idle_ms = Val}.

%% Underlying H2Client of a GrpcClient.
% -spec grpcclient_h2(grpcclient()) -> acr_h2:h2client().
grpcclient_h2(C) ->
    acr_grpc_stream:grpcclient_h2(C).

%% Underlying H2Transport of a GrpcClient.
% -spec grpcclient_transport(grpcclient()) -> acr_h2:h2transport().
grpcclient_transport(C) ->
    acr_grpc_stream:grpcclient_transport(C).

%% TLS control handle of a GrpcClient.
% -spec grpcclient_ctl(grpcclient()) -> pid() | nil.
grpcclient_ctl(C) ->
    acr_grpc_stream:grpcclient_ctl(C).

%% Authority string of a GrpcClient.
% -spec grpcclient_authority(grpcclient()) -> string().
grpcclient_authority(C) ->
    acr_grpc_stream:grpcclient_authority(C).

%% Negotiated TLS cipher of a GrpcClient.
% -spec grpcclient_cipher(grpcclient()) -> integer().
grpcclient_cipher(C) ->
    acr_grpc_stream:grpcclient_cipher(C).

%% Negotiated ALPN protocol of a GrpcClient.
% -spec grpcclient_alpn(grpcclient()) -> string().
grpcclient_alpn(C) ->
    acr_grpc_stream:grpcclient_alpn(C).

%% Peer DER certificate of a GrpcClient.
% -spec grpcclient_peer_cert(grpcclient()) -> string().
grpcclient_peer_cert(C) ->
    acr_grpc_stream:grpcclient_peer_cert(C).

make_grpcserver(Lfd, Port, Mgr) -> #grpcserver{lfd = Lfd, port = Port, mgr = Mgr}.
grpcserver_p(X) -> is_record(X, grpcserver).
grpcserver_lfd(#grpcserver{lfd = Val}) -> Val.
grpcserver_with_lfd(Rec, Val) -> Rec#grpcserver{lfd = Val}.
grpcserver_port(#grpcserver{port = Val}) -> Val.
grpcserver_with_port(Rec, Val) -> Rec#grpcserver{port = Val}.
grpcserver_mgr(#grpcserver{mgr = Val}) -> Val.
grpcserver_with_mgr(Rec, Val) -> Rec#grpcserver{mgr = Val}.

make_gsinstate(Active, Buf, Msgs, Err, Waiter) -> #gsinstate{active = Active, buf = Buf, msgs = Msgs, err = Err, waiter = Waiter}.
gsinstate_p(X) -> is_record(X, gsinstate).
gsinstate_active(#gsinstate{active = Val}) -> Val.
gsinstate_with_active(Rec, Val) -> Rec#gsinstate{active = Val}.
gsinstate_buf(#gsinstate{buf = Val}) -> Val.
gsinstate_with_buf(Rec, Val) -> Rec#gsinstate{buf = Val}.
gsinstate_msgs(#gsinstate{msgs = Val}) -> Val.
gsinstate_with_msgs(Rec, Val) -> Rec#gsinstate{msgs = Val}.
gsinstate_err(#gsinstate{err = Val}) -> Val.
gsinstate_with_err(Rec, Val) -> Rec#gsinstate{err = Val}.
gsinstate_waiter(#gsinstate{waiter = Val}) -> Val.
gsinstate_with_waiter(Rec, Val) -> Rec#gsinstate{waiter = Val}.

make_gsstream(Path, Headers, Chunks, RecvBytes, RecvWin, Unacked, RemoteClosed, Watcher, SendWin, RespStarted, Out, OutOff, OutBytes, Trailers, Finished, Waiter, Deadline, RxAt, Clen, DataBytes, In) -> #gsstream{path = Path, headers = Headers, chunks = Chunks, recv_bytes = RecvBytes, recv_win = RecvWin, unacked = Unacked, remote_closed = RemoteClosed, watcher = Watcher, send_win = SendWin, resp_started = RespStarted, out = Out, out_off = OutOff, out_bytes = OutBytes, trailers = Trailers, finished = Finished, waiter = Waiter, deadline = Deadline, rx_at = RxAt, clen = Clen, data_bytes = DataBytes, in = In}.
gsstream_p(X) -> is_record(X, gsstream).
gsstream_path(#gsstream{path = Val}) -> Val.
gsstream_with_path(Rec, Val) -> Rec#gsstream{path = Val}.
gsstream_headers(#gsstream{headers = Val}) -> Val.
gsstream_with_headers(Rec, Val) -> Rec#gsstream{headers = Val}.
gsstream_chunks(#gsstream{chunks = Val}) -> Val.
gsstream_with_chunks(Rec, Val) -> Rec#gsstream{chunks = Val}.
gsstream_recv_bytes(#gsstream{recv_bytes = Val}) -> Val.
gsstream_with_recv_bytes(Rec, Val) -> Rec#gsstream{recv_bytes = Val}.
gsstream_recv_win(#gsstream{recv_win = Val}) -> Val.
gsstream_with_recv_win(Rec, Val) -> Rec#gsstream{recv_win = Val}.
gsstream_unacked(#gsstream{unacked = Val}) -> Val.
gsstream_with_unacked(Rec, Val) -> Rec#gsstream{unacked = Val}.
gsstream_remote_closed(#gsstream{remote_closed = Val}) -> Val.
gsstream_with_remote_closed(Rec, Val) -> Rec#gsstream{remote_closed = Val}.
gsstream_watcher(#gsstream{watcher = Val}) -> Val.
gsstream_with_watcher(Rec, Val) -> Rec#gsstream{watcher = Val}.
gsstream_send_win(#gsstream{send_win = Val}) -> Val.
gsstream_with_send_win(Rec, Val) -> Rec#gsstream{send_win = Val}.
gsstream_resp_started(#gsstream{resp_started = Val}) -> Val.
gsstream_with_resp_started(Rec, Val) -> Rec#gsstream{resp_started = Val}.
gsstream_out(#gsstream{out = Val}) -> Val.
gsstream_with_out(Rec, Val) -> Rec#gsstream{out = Val}.
gsstream_out_off(#gsstream{out_off = Val}) -> Val.
gsstream_with_out_off(Rec, Val) -> Rec#gsstream{out_off = Val}.
gsstream_out_bytes(#gsstream{out_bytes = Val}) -> Val.
gsstream_with_out_bytes(Rec, Val) -> Rec#gsstream{out_bytes = Val}.
gsstream_trailers(#gsstream{trailers = Val}) -> Val.
gsstream_with_trailers(Rec, Val) -> Rec#gsstream{trailers = Val}.
gsstream_finished(#gsstream{finished = Val}) -> Val.
gsstream_with_finished(Rec, Val) -> Rec#gsstream{finished = Val}.
gsstream_waiter(#gsstream{waiter = Val}) -> Val.
gsstream_with_waiter(Rec, Val) -> Rec#gsstream{waiter = Val}.
gsstream_deadline(#gsstream{deadline = Val}) -> Val.
gsstream_with_deadline(Rec, Val) -> Rec#gsstream{deadline = Val}.
gsstream_rx_at(#gsstream{rx_at = Val}) -> Val.
gsstream_with_rx_at(Rec, Val) -> Rec#gsstream{rx_at = Val}.
gsstream_clen(#gsstream{clen = Val}) -> Val.
gsstream_with_clen(Rec, Val) -> Rec#gsstream{clen = Val}.
gsstream_data_bytes(#gsstream{data_bytes = Val}) -> Val.
gsstream_with_data_bytes(Rec, Val) -> Rec#gsstream{data_bytes = Val}.
gsstream_in(#gsstream{in = Val}) -> Val.
gsstream_with_in(Rec, Val) -> Rec#gsstream{in = Val}.

make_gsdisp(Thunk, Routes, UseRoutes) -> #gsdisp{thunk = Thunk, routes = Routes, use_routes = UseRoutes}.
gsdisp_p(X) -> is_record(X, gsdisp).
gsdisp_thunk(#gsdisp{thunk = Val}) -> Val.
gsdisp_with_thunk(Rec, Val) -> Rec#gsdisp{thunk = Val}.
gsdisp_routes(#gsdisp{routes = Val}) -> Val.
gsdisp_with_routes(Rec, Val) -> Rec#gsdisp{routes = Val}.
gsdisp_use_routes(#gsdisp{use_routes = Val}) -> Val.
gsdisp_with_use_routes(Rec, Val) -> Rec#gsdisp{use_routes = Val}.

make_gsconn(Tr, Dec, Enc, Streams, LastSid, ContSid, ContChunks, ContEs, ConnRecvWin, ConnUnacked, ConnSendWin, PeerInitWin, PeerMaxFrame, GotSettings, GoawayIn, Wbuf, Wbytes, RoutesDispatch, RoutesPaths, Opts, PeerCert, PrefaceUntil, ContAt, ProgressAt, Activity, RxProgress, BufBytes, Watchers, Idle, Flood) -> #gsconn{tr = Tr, dec = Dec, enc = Enc, streams = Streams, last_sid = LastSid, cont_sid = ContSid, cont_chunks = ContChunks, cont_es = ContEs, conn_recv_win = ConnRecvWin, conn_unacked = ConnUnacked, conn_send_win = ConnSendWin, peer_init_win = PeerInitWin, peer_max_frame = PeerMaxFrame, got_settings = GotSettings, goaway_in = GoawayIn, wbuf = Wbuf, wbytes = Wbytes, routes_dispatch = RoutesDispatch, routes_paths = RoutesPaths, opts = Opts, peer_cert = PeerCert, preface_until = PrefaceUntil, cont_at = ContAt, progress_at = ProgressAt, activity = Activity, rx_progress = RxProgress, buf_bytes = BufBytes, watchers = Watchers, idle = Idle, flood = Flood}.
gsconn_p(X) -> is_record(X, gsconn).
gsconn_tr(#gsconn{tr = Val}) -> Val.
gsconn_with_tr(Rec, Val) -> Rec#gsconn{tr = Val}.
gsconn_dec(#gsconn{dec = Val}) -> Val.
gsconn_with_dec(Rec, Val) -> Rec#gsconn{dec = Val}.
gsconn_enc(#gsconn{enc = Val}) -> Val.
gsconn_with_enc(Rec, Val) -> Rec#gsconn{enc = Val}.
gsconn_streams(#gsconn{streams = Val}) -> Val.
gsconn_with_streams(Rec, Val) -> Rec#gsconn{streams = Val}.
gsconn_last_sid(#gsconn{last_sid = Val}) -> Val.
gsconn_with_last_sid(Rec, Val) -> Rec#gsconn{last_sid = Val}.
gsconn_cont_sid(#gsconn{cont_sid = Val}) -> Val.
gsconn_with_cont_sid(Rec, Val) -> Rec#gsconn{cont_sid = Val}.
gsconn_cont_chunks(#gsconn{cont_chunks = Val}) -> Val.
gsconn_with_cont_chunks(Rec, Val) -> Rec#gsconn{cont_chunks = Val}.
gsconn_cont_es(#gsconn{cont_es = Val}) -> Val.
gsconn_with_cont_es(Rec, Val) -> Rec#gsconn{cont_es = Val}.
gsconn_conn_recv_win(#gsconn{conn_recv_win = Val}) -> Val.
gsconn_with_conn_recv_win(Rec, Val) -> Rec#gsconn{conn_recv_win = Val}.
gsconn_conn_unacked(#gsconn{conn_unacked = Val}) -> Val.
gsconn_with_conn_unacked(Rec, Val) -> Rec#gsconn{conn_unacked = Val}.
gsconn_conn_send_win(#gsconn{conn_send_win = Val}) -> Val.
gsconn_with_conn_send_win(Rec, Val) -> Rec#gsconn{conn_send_win = Val}.
gsconn_peer_init_win(#gsconn{peer_init_win = Val}) -> Val.
gsconn_with_peer_init_win(Rec, Val) -> Rec#gsconn{peer_init_win = Val}.
gsconn_peer_max_frame(#gsconn{peer_max_frame = Val}) -> Val.
gsconn_with_peer_max_frame(Rec, Val) -> Rec#gsconn{peer_max_frame = Val}.
gsconn_got_settings(#gsconn{got_settings = Val}) -> Val.
gsconn_with_got_settings(Rec, Val) -> Rec#gsconn{got_settings = Val}.
gsconn_goaway_in(#gsconn{goaway_in = Val}) -> Val.
gsconn_with_goaway_in(Rec, Val) -> Rec#gsconn{goaway_in = Val}.
gsconn_wbuf(#gsconn{wbuf = Val}) -> Val.
gsconn_with_wbuf(Rec, Val) -> Rec#gsconn{wbuf = Val}.
gsconn_wbytes(#gsconn{wbytes = Val}) -> Val.
gsconn_with_wbytes(Rec, Val) -> Rec#gsconn{wbytes = Val}.
gsconn_routes_dispatch(#gsconn{routes_dispatch = Val}) -> Val.
gsconn_with_routes_dispatch(Rec, Val) -> Rec#gsconn{routes_dispatch = Val}.
gsconn_routes_paths(#gsconn{routes_paths = Val}) -> Val.
gsconn_with_routes_paths(Rec, Val) -> Rec#gsconn{routes_paths = Val}.
gsconn_opts(#gsconn{opts = Val}) -> Val.
gsconn_with_opts(Rec, Val) -> Rec#gsconn{opts = Val}.
gsconn_peer_cert(#gsconn{peer_cert = Val}) -> Val.
gsconn_with_peer_cert(Rec, Val) -> Rec#gsconn{peer_cert = Val}.
gsconn_preface_until(#gsconn{preface_until = Val}) -> Val.
gsconn_with_preface_until(Rec, Val) -> Rec#gsconn{preface_until = Val}.
gsconn_cont_at(#gsconn{cont_at = Val}) -> Val.
gsconn_with_cont_at(Rec, Val) -> Rec#gsconn{cont_at = Val}.
gsconn_progress_at(#gsconn{progress_at = Val}) -> Val.
gsconn_with_progress_at(Rec, Val) -> Rec#gsconn{progress_at = Val}.
gsconn_activity(#gsconn{activity = Val}) -> Val.
gsconn_with_activity(Rec, Val) -> Rec#gsconn{activity = Val}.
gsconn_rx_progress(#gsconn{rx_progress = Val}) -> Val.
gsconn_with_rx_progress(Rec, Val) -> Rec#gsconn{rx_progress = Val}.
gsconn_buf_bytes(#gsconn{buf_bytes = Val}) -> Val.
gsconn_with_buf_bytes(Rec, Val) -> Rec#gsconn{buf_bytes = Val}.
gsconn_watchers(#gsconn{watchers = Val}) -> Val.
gsconn_with_watchers(Rec, Val) -> Rec#gsconn{watchers = Val}.
gsconn_idle(#gsconn{idle = Val}) -> Val.
gsconn_with_idle(Rec, Val) -> Rec#gsconn{idle = Val}.
gsconn_flood(#gsconn{flood = Val}) -> Val.
gsconn_with_flood(Rec, Val) -> Rec#gsconn{flood = Val}.

make_gsset(Err, St) -> #gsset{err = Err, st = St}.
gsset_p(X) -> is_record(X, gsset).
gsset_err(#gsset{err = Val}) -> Val.
gsset_with_err(Rec, Val) -> Rec#gsset{err = Val}.
gsset_st(#gsset{st = Val}) -> Val.
gsset_with_st(Rec, Val) -> Rec#gsset{st = Val}.

make_gspass(St, Progressed) -> #gspass{st = St, progressed = Progressed}.
gspass_p(X) -> is_record(X, gspass).
gspass_st(#gspass{st = Val}) -> Val.
gspass_with_st(Rec, Val) -> Rec#gspass{st = Val}.
gspass_progressed(#gspass{progressed = Val}) -> Val.
gspass_with_progressed(Rec, Val) -> Rec#gspass{progressed = Val}.

%% Percent-encode a status message for the grpc-message header.
% -spec grpc_pct_encode(string()) -> string().
grpc_pct_encode(S) ->
    acr_grpc_codec:grpc_pct_encode(S).

%% Decode a percent-encoded grpc-message value.
% -spec grpc_pct_decode(string()) -> string().
grpc_pct_decode(S) ->
    acr_grpc_codec:grpc_pct_decode(S).

%% Base64-encode binary metadata ("-bin" header values).
% -spec grpc_base64_encode(string()) -> string().
grpc_base64_encode(S) ->
    acr_grpc_codec:grpc_base64_encode(S).

%% Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
% -spec grpc_base64_decode(string()) -> string() | nil.
grpc_base64_decode(S) ->
    acr_grpc_codec:grpc_base64_decode(S).

%% Read all decoded occurrences of a binary metadata key, in wire order.
% -spec grpc_binary_metadata_values(#{string() => string()}, string()) -> list(string()).
grpc_binary_metadata_values(Md, K) ->
    acr_grpc_codec:grpc_binary_metadata_values(Md, K).

%% Parse a grpc-timeout value into milliseconds; -1 when malformed.
% -spec grpc_parse_timeout(string()) -> integer().
grpc_parse_timeout(S) ->
    acr_grpc_codec:grpc_parse_timeout(S).

%% Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large).
% -spec grpc_format_timeout(integer()) -> string().
grpc_format_timeout(Ms) ->
    acr_grpc_codec:grpc_format_timeout(Ms).

%% Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
% -spec grpc_http_status_to_code(integer()) -> integer().
grpc_http_status_to_code(Status) ->
    acr_grpc_codec:grpc_http_status_to_code(Status).

%% Build a unary handler reply.
% -spec grpc_reply_full(string(), integer(), string(), #{string() => string()}) -> grpcreply().
grpc_reply_full(Payload, Status, Message, Trailers) ->
    make_grpcreply(Payload, Status, Message, Trailers).

%% Successful unary reply carrying payload and no custom trailers.
% -spec grpc_ok(string()) -> grpcreply().
grpc_ok(Payload) ->
    make_grpcreply(Payload, 0, "", #{}).

%% Failed unary reply (sent as a trailers-only response).
% -spec grpc_error(integer(), string()) -> grpcreply().
grpc_error(Status, Message) ->
    make_grpcreply("", Status, Message, #{}).

%% Successful final status for a server-streaming handler.
% -spec grpc_status_ok() -> grpcstatus().
grpc_status_ok() ->
    make_grpcstatus(0, "", #{}).

%% Failed final status for a server-streaming handler.
% -spec grpc_status_error(integer(), string()) -> grpcstatus().
grpc_status_error(Status, Message) ->
    make_grpcstatus(Status, Message, #{}).

%% An empty route table. It is pure, so covariance widens it into whatever effects its methods use.
% -spec grpc_new_routes() -> grpcroutesof().
grpc_new_routes() ->
    U = #{},
    S = #{},
    C = #{},
    B = #{},
    make_grpcroutesof(U, S, C, B, nil, nil).

%% Build a route table from its unary and server-streaming method maps (back-compat constructor).
% !caps: !e
% -spec make_grpcroutes(#{string() => grpcunarym()}, #{string() => grpcstreamm()}) -> grpcroutesof().
make_grpcroutes(Unary, Stream) ->
    C = #{},
    B = #{},
    make_grpcroutesof(Unary, Stream, C, B, nil, nil).

%% Unary method map of a route table (back-compat accessor).
% !caps: !e
% -spec grpcroutes_unary(grpcroutesof()) -> #{string() => grpcunarym()}.
grpcroutes_unary(Routes) ->
    grpcroutesof_unary(Routes).

%% Server-streaming method map of a route table (back-compat accessor).
% !caps: !e
% -spec grpcroutes_stream(grpcroutesof()) -> #{string() => grpcstreamm()}.
grpcroutes_stream(Routes) ->
    grpcroutesof_stream(Routes).

%% Register a unary method under /<service>/<method> (replacing any method at that path).
% !caps: !e
% -spec grpc_route_unary(grpcroutesof(), string(), string(), grpcunaryfnof()) -> grpcroutesof().
grpc_route_unary(Routes, Service, Method, F) ->
    Path = ("/" ++ Service ++ "/" ++ Method),
    make_grpcroutesof(
        al_put(grpcroutesof_unary(Routes), Path, make_grpcunarym(F)),
        maps:remove(Path, grpcroutesof_stream(Routes)),
        maps:remove(Path, grpcroutesof_client_stream(Routes)),
        maps:remove(Path, grpcroutesof_bidi(Routes)),
        grpcroutesof_interceptors(Routes),
        grpcroutesof_post_interceptors(Routes)
    ).

%% Register a server-streaming method under /<service>/<method> (replacing any method at that path).
% !caps: !e
% -spec grpc_route_stream(grpcroutesof(), string(), string(), grpcstreamfnof()) -> grpcroutesof().
grpc_route_stream(Routes, Service, Method, F) ->
    Path = ("/" ++ Service ++ "/" ++ Method),
    make_grpcroutesof(
        maps:remove(Path, grpcroutesof_unary(Routes)),
        al_put(grpcroutesof_stream(Routes), Path, make_grpcstreamm(F)),
        maps:remove(Path, grpcroutesof_client_stream(Routes)),
        maps:remove(Path, grpcroutesof_bidi(Routes)),
        grpcroutesof_interceptors(Routes),
        grpcroutesof_post_interceptors(Routes)
    ).

%% Register a client-streaming method under /<service>/<method> (replacing any method at that path).
% !caps: !e
% -spec grpc_route_client_stream(grpcroutesof(), string(), string(), grpcclientstreamfnof()) -> grpcroutesof().
grpc_route_client_stream(Routes, Service, Method, F) ->
    Path = ("/" ++ Service ++ "/" ++ Method),
    make_grpcroutesof(
        maps:remove(Path, grpcroutesof_unary(Routes)),
        maps:remove(Path, grpcroutesof_stream(Routes)),
        al_put(grpcroutesof_client_stream(Routes), Path, make_grpcclientstreamm(F)),
        maps:remove(Path, grpcroutesof_bidi(Routes)),
        grpcroutesof_interceptors(Routes),
        grpcroutesof_post_interceptors(Routes)
    ).

%% Register a bidirectional streaming method under /<service>/<method> (replacing any method at that path).
% !caps: !e
% -spec grpc_route_bidi(grpcroutesof(), string(), string(), grpcbidifnof()) -> grpcroutesof().
grpc_route_bidi(Routes, Service, Method, F) ->
    Path = ("/" ++ Service ++ "/" ++ Method),
    make_grpcroutesof(
        maps:remove(Path, grpcroutesof_unary(Routes)),
        maps:remove(Path, grpcroutesof_stream(Routes)),
        maps:remove(Path, grpcroutesof_client_stream(Routes)),
        al_put(grpcroutesof_bidi(Routes), Path, make_grpcbidim(F)),
        grpcroutesof_interceptors(Routes),
        grpcroutesof_post_interceptors(Routes)
    ).

%% Prepend a pre-call server interceptor to routes (outermost added runs first for all RPC kinds).
% !caps: !e
% -spec grpc_with_interceptor(grpcroutesof(), grpcinterceptorof()) -> grpcroutesof().
grpc_with_interceptor(Routes, Ic) ->
    grpcroutesof_with_interceptors(
        Routes,
        al_cons(make_grpcinterceptorm(Ic), grpcroutesof_interceptors(Routes))
    ).

%% Prepend a post-call server interceptor to routes (runs after handler or denial for logging/trailers).
% !caps: !e
% -spec grpc_with_post_interceptor(grpcroutesof(), grpcpostinterceptorof()) -> grpcroutesof().
grpc_with_post_interceptor(Routes, Ic) ->
    grpcroutesof_with_post_interceptors(
        Routes,
        al_cons(make_grpcpostinterceptorm(Ic), grpcroutesof_post_interceptors(Routes))
    ).

%% Add every key of a method map to a path-mode map (1 = buffered request, 2 = streaming input).
% local
% -spec path_set_add(list(string()), integer(), #{string() => integer()}) -> #{string() => integer()}.
path_set_add(Ks, Mode, Acc) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Acc;
        false -> path_set_add(al_cdr(Ks), Mode, al_put(Acc, al_car(Ks), Mode))
    end.

%% Registered method paths of a route table with dispatch mode (1 = unary/server-stream, 2 = client-stream/bidi).
% local
% !caps: !e
% -spec route_paths(grpcroutesof()) -> #{string() => integer()}.
route_paths(Routes) ->
    path_set_add(
        maps:keys(grpcroutesof_unary(Routes)),
        1,
        path_set_add(
            maps:keys(grpcroutesof_stream(Routes)),
            1,
            path_set_add(
                maps:keys(grpcroutesof_client_stream(Routes)),
                2,
                path_set_add(maps:keys(grpcroutesof_bidi(Routes)), 2, #{})
            )
        )
    ).

%% Convert a legacy bool path set to buffered-request mode entries.
% local
% -spec bool_paths_to_modes(#{string() => boolean()}) -> #{string() => integer()}.
bool_paths_to_modes(Ps) ->
    path_set_add(maps:keys(Ps), 1, #{}).

%% Default server bounds: 4 MiB messages, 100 streams, no extra handler limit, acceptors 4 (unused),
%% 10 s TLS handshakes, 15 s idle budget.
% -spec grpc_default_server_opts() -> grpcserveropts().
grpc_default_server_opts() ->
    make_grpcserveropts(4194304, 4194304, 100, 0, 4, 10000, 15000).

%% Largest gRPC message the 5-byte framing carries (16 MiB); max-recv and max-send are clamped to it.
% -spec grpc_max_message() -> integer().
grpc_max_message() ->
    16777216.

%% Clamp v into [lo, hi], replacing a non-positive value with dflt first.
% local
% -spec clamp_opt(integer(), integer(), integer(), integer()) -> integer().
clamp_opt(V, Dflt, Lo, Hi) ->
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

%% Normalize server bounds once at start: message limits within the framing limit, at least one
%% stream, acceptors within 1..256, and positive handshake and idle budgets.
% local
% -spec gs_norm_opts(grpcserveropts()) -> grpcserveropts().
gs_norm_opts(O) ->
    make_grpcserveropts(
        clamp_opt(grpcserveropts_max_recv(O), 4194304, 1, grpc_max_message()),
        clamp_opt(grpcserveropts_max_send(O), 4194304, 1, grpc_max_message()),
        clamp_opt(grpcserveropts_max_streams(O), 100, 1, 2147483647),
        case (grpcserveropts_max_handler_ms(O) > 0) of
            true -> acr_grpc_codec:imin(grpcserveropts_max_handler_ms(O), 1000000000);
            false -> 0
        end,
        clamp_opt(grpcserveropts_acceptors(O), 4, 1, 256),
        clamp_opt(grpcserveropts_handshake_ms(O), 10000, 1, 86400000),
        clamp_opt(grpcserveropts_idle_ms(O), 15000, 1, 86400000)
    ).

%% Consume an h2 TLS state through the one-shot handoff; nil on ALPN mismatch.
% !caps: (!io !actors !try)
% -spec grpc_h2_tls_transport(acr_tls:tlsconnection()) -> acr_h2:h2transport() | nil.
grpc_h2_tls_transport(Conn) ->
    acr_grpc_stream:grpc_h2_tls_transport(Conn).

%% Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_h2_start_tls(integer(), string(), string(), #{atom() => string()}) -> grpctlslink() | nil.
grpc_h2_start_tls(Lfd, CertDer, Key, Opts) ->
    acr_grpc_stream:grpc_h2_start_tls(Lfd, CertDer, Key, Opts).

%% Connect TLS 1.3 to host:port offering only ALPN "h2".
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_h2_connect_tls(string(), integer(), string(), #{atom() => string()}) -> grpctlslink() | nil.
grpc_h2_connect_tls(Host, Port, Sni, Opts) ->
    acr_grpc_stream:grpc_h2_connect_tls(Host, Port, Sni, Opts).

%% Ask a TLS link's writer to send a KeyUpdate.
% !caps: !actors
% -spec grpc_h2_tls_rekey(pid(), boolean()) -> boolean().
grpc_h2_tls_rekey(Ctl, RequestPeer) ->
    acr_grpc_stream:grpc_h2_tls_rekey(Ctl, RequestPeer).

%% Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
% local
% -spec gs_decode_frame(string()) -> acr_h2:h2framedecoderes().
gs_decode_frame(Buf) ->
    acr_grpc_stream:gs_decode_frame_impl(Buf).

%% If a mailbox cannot take the terminal message, kill the coordinator so the manager's monitor closes
%% the transport exactly once (avoiding double-close on raw TCP fds).
% local
% !caps: (!actors !try)
% -spec gs_reader_abort(pid()) -> atom().
gs_reader_abort(Coord) ->
    acr_supervisor:exit_actor(Coord, kill),
    'coord-unavailable'.

%% Forward EOF or a protocol error, with an out-of-band teardown on mailbox failure.
% local
% !caps: (!actors !try)
% -spec gs_reader_end(pid(), integer(), string()) -> atom().
gs_reader_end(Coord, Code, Detail) ->
    case al_truthy(acr_grpc_tls:grpc_send(Coord, {gsinend, Code, Detail})) of
        true -> 'input-ended';
        false -> gs_reader_abort(Coord)
    end.

%% Deliver one frame at a time, aborting when the coordinator cannot keep up.
% local
% !caps: (!io !actors !try)
% -spec gs_reader_loop(acr_h2:h2transport(), string(), pid()) -> atom().
gs_reader_loop(Tr, Buf, Coord) ->
    case gs_decode_frame(Buf) of
        _ -> case (not al_truthy(acr_grpc_tls:grpc_send(Coord, {gsinframe, frame, acr_net:acr_monotonic_ns()}))) of
            true -> gs_reader_abort(Coord);
            false ->
                receive
                    {gsreadnext} -> gs_reader_loop(Tr, rest, Coord);
                    [down, P, _] when (P =:= Coord) -> 'coord-down'
                after 20000 ->
                    gs_reader_abort(Coord)
                end
        end;
        _ -> gs_reader_end(Coord, code, detail);
        _ -> Chunk = acr_grpc_tls:tr_read(Tr, 65536),
        case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
            true -> gs_reader_end(Coord, 0, "eof");
            false -> gs_reader_loop(Tr, (Buf ++ Chunk), Coord)
        end;
        _ -> nil
    end.

%% Read and verify the 24-byte client connection preface, failing fast on the first mismatching byte.
% local
% !caps: (!io !actors !try)
% -spec gs_reader_preface(acr_h2:h2transport(), string(), pid()) -> atom().
gs_reader_preface(Tr, Buf, Coord) ->
    Pre = acr_h2:acr_h2_preface(),
    N = acr_grpc_codec:imin(al_len(Buf), 24),
    case (not (al_sub(Buf, 0, N) =:= al_sub(Pre, 0, N))) of
        true -> gs_reader_end(Coord, 1, "invalid connection preface");
        false -> case (al_len(Buf) >= 24) of
            true -> gs_reader_loop(Tr, al_sub(Buf, 24, al_len(Buf)), Coord);
            false -> Chunk = acr_grpc_tls:tr_read(Tr, 65536),
            case ((Chunk =:= nil orelse Chunk =:= []) orelse (al_len(Chunk) =:= 0)) of
                true -> gs_reader_end(Coord, 0, "eof");
                false -> gs_reader_preface(Tr, (Buf ++ Chunk), Coord)
            end
        end
    end.

%% Per-stream initial receive window advertised in our SETTINGS.
% local
% -spec gs_stream_window() -> integer().
gs_stream_window() ->
    1048576.

%% Connection receive window after our initial WINDOW_UPDATE.
% local
% -spec gs_conn_window() -> integer().
gs_conn_window() ->
    16777216.

%% Queued response bytes above which a streaming handler's emit waits for the peer.
% local
% -spec gs_emit_bound() -> integer().
gs_emit_bound() ->
    1048576.

%% Append wire bytes to the connection's output buffer.
% local
% !caps: !e
% -spec gs_push(gsconn(), string()) -> gsconn().
gs_push(St, Wire) ->
    gsconn_with_wbytes(
        gsconn_with_wbuf(St, al_cons(Wire, gsconn_wbuf(St))),
        al_wrap((gsconn_wbytes(St) + al_len(Wire)))
    ).

%% HPACK-encode pairs (advancing the encoder state in wire order) and queue the header frames.
% local
% !caps: !e
% -spec gs_emit_headers(gsconn(), integer(), list({string(), string()}), boolean()) -> gsconn().
gs_emit_headers(St, Sid, Pairs, Es) ->
    Enc = acr_h2:acr_h2_hpack_encode(gsconn_enc(St), Pairs, true),
    gs_push(
        gsconn_with_enc(St, al_cdr(Enc)),
        acr_grpc_codec:header_frames(Sid, al_car(Enc), 0, gsconn_peer_max_frame(St), Es, true, nil)
    ).

%% Tell a waiting streaming handler whether its emit succeeded.
% local
% !caps: !actors
% -spec gs_ack({pid(), integer()} | nil, boolean()) -> boolean().
gs_ack(W, Ok) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> (al_car(W) ! {gsackok, al_cdr(W), Ok})
    end,
    true.

%% Reply to a waiting streaming-input pull waiter.
% local
% !caps: !actors
% -spec gs_ack_pull({pid(), integer()} | nil, grpcrecvitem()) -> boolean().
gs_ack_pull(W, Item) ->
    case (W =:= nil orelse W =:= []) of
        true -> nil;
        false -> (al_car(W) ! {gspullres, al_cdr(W), Item})
    end,
    true.

%% Forget stream sid: cancel its handler watcher, release buffered request bytes, and wake waiters.
% local
% !caps: (!actors !e)
% -spec gs_drop(gsconn(), integer()) -> gsconn().
gs_drop(St, Sid) ->
    Ss = gsconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            W = gsstream_watcher(S),
            Nbuf = acr_grpc_stream:grpc_buf_sub(gsconn_buf_bytes(St), gsstream_recv_bytes(S)),
            case (W =:= nil orelse W =:= []) of
                true -> nil;
                false -> (W ! {gswatchcancel, Sid})
            end,
            gs_ack(gsstream_waiter(S), nil),
            gs_ack_pull(gsinstate_waiter(gsstream_in(S)), acr_grpc_stream:grpcrecverr(1, "stream cancelled")),
            gsconn_with_buf_bytes(gsconn_with_streams(St, maps:remove(Sid, Ss)), Nbuf)
    end.

%% Reset stream sid with err-code and forget it.
% local
% !caps: (!actors !e)
% -spec gs_reset(gsconn(), integer(), integer()) -> gsconn().
gs_reset(St, Sid, ErrCode) ->
    gs_drop(gs_push(St, acr_h2:acr_h2_frame_rst_stream(Sid, ErrCode)), Sid).

%% Reset stream sid while counting against the rapid-reset / MadeYouReset flood budget (GOAWAY ENHANCE_YOUR_CALM).
% local
% !caps: (!io !actors !try !e)
% -spec gs_reset_checked(gsconn(), integer(), integer()) -> gsconn() | nil.
gs_reset_checked(St, Sid, ErrCode) ->
    Fl = acr_grpc_codec:gs_flood_reset(gsconn_flood(St)),
    case (Fl =:= nil orelse Fl =:= []) of
        true -> gs_fatal(St, 11, "rapid reset flood");
        false -> gs_reset(gsconn_with_flood(St, Fl), Sid, ErrCode)
    end.

%% Send an HTTP-level error response (no gRPC status) and end the stream.
% local
% !caps: !e
% -spec gs_http_error(gsconn(), integer(), integer()) -> gsconn().
gs_http_error(St, Sid, Status) ->
    gs_emit_headers(
        St,
        Sid,
        [al_cons(":status", al_str(Status)), al_cons("content-type", "text/plain")],
        true
    ).

%% Send a trailers-only gRPC response (HEADERS with :status 200, grpc-status and END_STREAM).
% local
% !caps: !e
% -spec gs_trailers_only(gsconn(), integer(), integer(), string(), #{string() => string()}) -> gsconn().
gs_trailers_only(St, Sid, Status, Message, Md) ->
    gs_emit_headers(
        St,
        Sid,
        (acr_grpc_codec:resp_pairs() ++ acr_grpc_codec:status_pairs(Status, Message, Md)),
        true
    ).

%% Reject a new stream before its body: answer with a trailers-only status, and when the client is
%% still sending, reset with NO_ERROR so it stops (the stream is then forgotten).
% local
% !caps: (!actors !e)
% -spec gs_reject(gsconn(), integer(), boolean(), integer(), string()) -> gsconn().
gs_reject(St, Sid, Es, Status, Message) ->
    St1 = gs_trailers_only(St, Sid, Status, Message, #{}),
    gs_drop(
        case al_truthy(Es) of
            true -> St1;
            false -> gs_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 0))
        end,
        Sid
    ).

%% Reject with an HTTP status (405, 415) in the same way.
% local
% !caps: (!actors !e)
% -spec gs_reject_http(gsconn(), integer(), boolean(), integer()) -> gsconn().
gs_reject_http(St, Sid, Es, Status) ->
    St1 = gs_http_error(St, Sid, Status),
    gs_drop(
        case al_truthy(Es) of
            true -> St1;
            false -> gs_push(St1, acr_h2:acr_h2_frame_rst_stream(Sid, 0))
        end,
        Sid
    ).

%% Store an updated stream record.
% local
% !caps: !e
% -spec gs_put(gsconn(), integer(), gsstream()) -> gsconn().
gs_put(St, Sid, S) ->
    gsconn_with_streams(St, al_put(gsconn_streams(St), Sid, S)).

%% Largest DATA payload sent per frame, whatever SETTINGS_MAX_FRAME_SIZE the peer allows, so one frame
%% can never overshoot the per-iteration drain cap.
% local
% -spec gs_data_frame_max() -> integer().
gs_data_frame_max() ->
    16384.

%% Send one DATA frame for stream s when windows allow, returning the updated connection and stream.
% local
% !caps: !e
% -spec gs_send_one(gsconn(), integer(), gsstream()) -> gspass().
gs_send_one(St, Sid, S) ->
    Out = gsstream_out(S),
    case (Out =:= nil orelse Out =:= []) of
        true -> make_gspass(St, nil);
        false ->
            Head = al_car(Out),
            Off = gsstream_out_off(S),
            Rem = al_wrap((al_len(Head) - Off)),
            Avail = acr_grpc_codec:imin(
                acr_grpc_codec:imin(gsconn_conn_send_win(St), gsstream_send_win(S)),
                acr_grpc_codec:imin(acr_grpc_codec:imin(gsconn_peer_max_frame(St), gs_data_frame_max()), Rem)
            ),
            case (Avail =< 0) of
                true -> make_gspass(St, nil);
                false ->
                    Noff = al_wrap((Off + Avail)),
                    Done = (Noff >= al_len(Head)),
                    S1 = gsstream_with_out_bytes(
                        gsstream_with_out_off(
                            gsstream_with_out(
                                gsstream_with_send_win(S, al_wrap((gsstream_send_win(S) - Avail))),
                                case al_truthy(Done) of
                                    true -> al_cdr(Out);
                                    false -> Out
                                end
                            ),
                            case al_truthy(Done) of
                                true -> 0;
                                false -> Noff
                            end
                        ),
                        al_wrap((gsstream_out_bytes(S) - Avail))
                    ),
                    St1 = gs_push(
                        gs_bump(gsconn_with_conn_send_win(St, al_wrap((gsconn_conn_send_win(St) - Avail)))),
                        acr_h2:acr_h2_encode_frame(0, 0, Sid, al_sub(Head, Off, Noff))
                    ),
                    make_gspass(gs_put(St1, Sid, S1), true)
            end
    end.

%% After DATA progress: release an emit waiter below the bound, and once all bytes are out send
%% the pending trailers with END_STREAM (plus RST_STREAM NO_ERROR if client still sending) and drop.
% local
% !caps: (!actors !e)
% -spec gs_stream_tail(gsconn(), integer()) -> gsconn().
gs_stream_tail(St, Sid) ->
    Ss = gsconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            W = gsstream_waiter(S),
            Trl = gsstream_trailers(S),
            case (al_null(gsstream_out(S)) andalso (not (Trl =:= nil orelse Trl =:= []))) of
                true -> gs_ack(W, true),
                St1 = case (W =:= nil orelse W =:= []) of
                    true -> St;
                    false -> gs_put(St, Sid, gsstream_with_waiter(S, nil))
                end,
                St2 = gs_emit_headers(St1, Sid, Trl, true),
                gs_drop(
                    case al_truthy(gsstream_remote_closed(S)) of
                        true -> St2;
                        false -> gs_push(St2, acr_h2:acr_h2_frame_rst_stream(Sid, 0))
                    end,
                    Sid
                );
                false -> case ((not (W =:= nil orelse W =:= [])) andalso (gsstream_out_bytes(S) < gs_emit_bound())) of
                    true -> gs_ack(W, true),
                    gs_put(St, Sid, gsstream_with_waiter(S, nil));
                    false -> St
                end
            end
    end.

%% One round-robin pass sending at most one DATA frame per stream in sids.
% local
% !caps: (!actors !e)
% -spec gs_drain_pass(gsconn(), list(integer()), boolean()) -> gspass().
gs_drain_pass(St, Sids, Progressed) ->
    case (Sids =:= nil orelse Sids =:= []) of
        true -> make_gspass(St, Progressed);
        false ->
            Sid = al_car(Sids),
            S = al_map_get_or(gsconn_streams(St), Sid, nil),
            case ((S =:= nil orelse S =:= []) orelse
                (al_null(gsstream_out(S)) andalso
                    al_null(gsstream_trailers(S)) andalso
                    al_null(gsstream_waiter(S)))) of
                true -> gs_drain_pass(St, al_cdr(Sids), Progressed);
                false ->
                    R = gs_send_one(St, Sid, S),
                    St1 = gs_stream_tail(gspass_st(R), Sid),
                    gs_drain_pass(
                        St1,
                        al_cdr(Sids),
                        case Progressed of
                            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                            _ ->
                                gspass_progressed(R)
                        end
                    )
            end
    end.

%% Most response DATA bytes queued by one drain, so the coordinator returns to its loop (deadlines,
%% resets, window updates) between socket writes to a slow reader.
% local
% -spec gs_drain_cap() -> integer().
gs_drain_cap() ->
    1048576.

%% Drain passes until nothing progresses or gs-drain-cap bytes left the connection window since win0.
% local
% !caps: (!actors !e)
% -spec gs_drain_from(gsconn(), integer()) -> gsconn().
gs_drain_from(St, Win0) ->
    R = gs_drain_pass(St, maps:keys(gsconn_streams(St)), nil),
    case (al_truthy(gspass_progressed(R)) andalso
        (al_wrap((Win0 - gsconn_conn_send_win(gspass_st(R)))) < gs_drain_cap())) of
        true -> gs_drain_from(gspass_st(R), Win0);
        false -> gspass_st(R)
    end.

%% Send queued DATA round-robin until everything is out, the windows block, or the drain cap is hit.
% local
% !caps: (!actors !e)
% -spec gs_drain(gsconn()) -> gsconn().
gs_drain(St) ->
    gs_drain_from(St, gsconn_conn_send_win(St)).

%% True when some stream still has queued DATA the current windows allow sending.
% local
% !caps: !e
% -spec gs_sendable_p(gsconn(), list(integer())) -> boolean().
gs_sendable_p(St, Ks) ->
    case ((Ks =:= nil orelse Ks =:= []) orelse (gsconn_conn_send_win(St) =< 0)) of
        true -> nil;
        false -> case al_truthy(begin
            S = maps:get(al_car(Ks), gsconn_streams(St), nil),
            ((not al_null(gsstream_out(S))) andalso (gsstream_send_win(S) > 0))
        end) of
            true -> true;
            false -> gs_sendable_p(St, al_cdr(Ks))
        end
    end.

%% Queue one encoded gRPC message on stream sid, sending the response HEADERS first if needed.
% local
% !caps: !e
% -spec gs_queue_msg(gsconn(), integer(), gsstream(), string()) -> gsconn().
gs_queue_msg(St, Sid, S, Wire) ->
    St1 = case al_truthy(gsstream_resp_started(S)) of
        true -> St;
        false -> gs_emit_headers(St, Sid, acr_grpc_codec:resp_pairs(), nil)
    end,
    S1 = gsstream_with_out_bytes(
        gsstream_with_out(gsstream_with_resp_started(S, true), (gsstream_out(S) ++ [Wire])),
        al_wrap((gsstream_out_bytes(S) + al_len(Wire)))
    ),
    gs_put(St1, Sid, S1).

%% Handle a streamed message from a server-streaming handler.
% local
% !caps: (!actors !e)
% -spec gs_on_emit(gsconn(), integer(), string(), pid(), integer()) -> gsconn().
gs_on_emit(St, Sid, Data, ReplyTo, Token) ->
    Ss = gsconn_streams(St),
    Waiter = al_cons(ReplyTo, Token),
    case ((not maps:is_key(Sid, Ss)) orelse
        al_truthy(gsstream_finished(maps:get(Sid, Ss, nil))) orelse
        (not al_null(gsstream_waiter(maps:get(Sid, Ss, nil))))) of
        true -> gs_ack(Waiter, nil),
        St;
        false -> case (al_len(Data) > grpcserveropts_max_send(gsconn_opts(St))) of
            true -> gs_ack(Waiter, nil),
            gs_on_finish(St, Sid, 8, "response message exceeds max send message size", "", nil, #{});
            false -> case acr_proto:grpc_encode_frame(nil, Data) of
                _ -> gs_ack(Waiter, nil),
                gs_on_finish(St, Sid, 8, "response message exceeds gRPC framing limit", "", nil, #{});
                _ -> St1 = gs_queue_msg(St, Sid, maps:get(Sid, Ss, nil), wire),
                S1 = maps:get(Sid, gsconn_streams(St1), nil),
                St2 = gs_put(St1, Sid, gsstream_with_waiter(S1, Waiter)),
                gs_drain(St2);
                _ -> nil
            end
        end
    end.

%% Handle a handler's final status: the first one wins; unary success sends HEADERS + DATA + trailers,
%% and any status before response headers becomes a trailers-only response.
% local
% !caps: (!actors !e)
% -spec gs_on_finish(gsconn(), integer(), integer(), string(), string(), boolean(), #{string() => string()}) -> gsconn().
gs_on_finish(St, Sid, Status, Message, Payload, Unary, Md) ->
    Ss = gsconn_streams(St),
    case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gsstream_finished(maps:get(Sid, Ss, nil)))) of
        true -> St;
        false ->
            TooBig = case al_truthy(Unary) of
                true ->
                    ((Status =:= 0) andalso (al_len(Payload) > grpcserveropts_max_send(gsconn_opts(St))));
                false -> nil
            end,
            Framed = case (al_truthy(Unary) andalso (Status =:= 0) andalso (not al_truthy(TooBig))) of
                true ->
                    case acr_proto:grpc_encode_frame(nil, Payload) of
                        _ -> w;
                        _ -> nil;
                        _ -> nil
                    end;
                false -> ""
            end,
            Status1 = case (al_truthy(TooBig) orelse (Framed =:= nil orelse Framed =:= [])) of
                true -> 8;
                false -> Status
            end,
            Message1 = case al_truthy(TooBig) of
                true -> "response exceeds max send message size";
                false -> case (Framed =:= nil orelse Framed =:= []) of
                    true -> "response exceeds gRPC framing limit";
                    false -> Message
                end
            end,
            Wire = case (Framed =:= nil orelse Framed =:= []) of
                true -> "";
                false -> Framed
            end,
            St1 = gs_bump(
                case (al_len(Wire) > 0) of
                    true -> gs_queue_msg(St, Sid, maps:get(Sid, Ss, nil), Wire);
                    false -> St
                end
            ),
            S1 = maps:get(Sid, gsconn_streams(St1), nil),
            case ((not al_truthy(gsstream_resp_started(S1))) andalso al_null(gsstream_out(S1))) of
                true ->
                    St2 = gs_trailers_only(St1, Sid, Status1, Message1, Md),
                    gs_drop(
                        case al_truthy(gsstream_remote_closed(S1)) of
                            true -> St2;
                            false -> gs_push(St2, acr_h2:acr_h2_frame_rst_stream(Sid, 0))
                        end,
                        Sid
                    );
                false ->
                    In1 = gsstream_in(S1),
                    Nbuf = acr_grpc_stream:grpc_buf_sub(gsconn_buf_bytes(St1), gsstream_recv_bytes(S1)),
                    S2 = gsstream_with_recv_bytes(
                        gsstream_with_in(
                            gsstream_with_finished(
                                gsstream_with_trailers(S1, acr_grpc_codec:status_pairs(Status1, Message1, Md)),
                                true
                            ),
                            make_gsinstate(
                                gsinstate_active(In1),
                                acr_grpc_stream:grpc_input_empty(),
                                acr_grpc_stream:mq_empty(),
                                nil,
                                nil
                            )
                        ),
                        0
                    ),
                    gs_ack_pull(gsinstate_waiter(In1), acr_grpc_stream:grpcrecverr(1, "stream closed")),
                    gs_drain(gs_put(gsconn_with_buf_bytes(St1, Nbuf), Sid, S2))
            end
    end.

%% Credit stream receive window based solely on complete unconsumed queued messages (excluding the
%% in-progress frame in buf so large single messages up to max-recv never deadlock), charging
%% 64 B per-message overhead and enforcing mq-max-queued-msgs against zero-length message DoS.
% local
% !caps: !e
% -spec gs_credit_stream_in(gsconn(), integer()) -> gsconn().
gs_credit_stream_in(St, Sid) ->
    Ss = gsconn_streams(St),
    case (not maps:is_key(Sid, Ss)) of
        true -> St;
        false ->
            S = maps:get(Sid, Ss, nil),
            In = gsstream_in(S),
            Un = gsstream_unacked(S),
            Mq = gsinstate_msgs(In),
            case ((not al_truthy(gsstream_remote_closed(S))) andalso
                (Un >= al_wrap(al_div(gs_stream_window(), 4))) andalso
                (acr_grpc_stream:mq_pressure_bytes(Mq) < al_wrap(al_div(gs_stream_window(), 2))) andalso
                (acr_grpc_stream:msgqueue_count(Mq) < acr_grpc_stream:mq_max_queued_msgs())) of
                true ->
                    S1 = gsstream_with_unacked(gsstream_with_recv_win(S, al_wrap((gsstream_recv_win(S) + Un))), 0),
                    gs_push(gs_put(St, Sid, S1), acr_h2:acr_h2_frame_window_update(Sid, Un));
                false -> St
            end
    end.

%% Handle GsPull from a client-streaming or bidi handler: pop buffered message in O(1), return EOF/error, or park.
% local
% !caps: (!actors !e)
% -spec gs_on_pull(gsconn(), integer(), pid(), integer()) -> gsconn().
gs_on_pull(St, Sid, ReplyTo, Token) ->
    Ss = gsconn_streams(St),
    W = al_cons(ReplyTo, Token),
    case ((not maps:is_key(Sid, Ss)) orelse al_truthy(gsstream_finished(maps:get(Sid, Ss, nil)))) of
        true ->
            gs_ack_pull(W, acr_grpc_stream:grpcrecverr(1, "stream closed")),
            St;
        false ->
            S = maps:get(Sid, Ss, nil),
            In = gsstream_in(S),
            Mq = gsinstate_msgs(In),
            Err = gsinstate_err(In),
            case (not al_truthy(acr_grpc_stream:mq_empty_p(Mq))) of
                true -> Pr = acr_grpc_stream:mq_pop(Mq),
                M = al_car(Pr),
                NewHeld = acr_grpc_stream:grpc_in_buffered(gsinstate_buf(In), al_cdr(Pr)),
                Nbuf = al_wrap((acr_grpc_stream:grpc_buf_sub(gsconn_buf_bytes(St), gsstream_recv_bytes(S)) + NewHeld)),
                case (not (M =:= nil orelse M =:= [])) of
                    true -> gs_ack_pull(W, acr_grpc_stream:grpcrecvmsg(M));
                    false -> nil
                end,
                gs_credit_stream_in(
                    gs_put(
                        gsconn_with_buf_bytes(St, Nbuf),
                        Sid,
                        gsstream_with_recv_bytes(gsstream_with_in(S, gsinstate_with_msgs(In, al_cdr(Pr))), NewHeld)
                    ),
                    Sid
                );
                false -> case (not (Err =:= nil orelse Err =:= [])) of
                    true -> gs_ack_pull(W, acr_grpc_stream:grpcrecverr(al_car(Err), al_cdr(Err))),
                    St;
                    false -> case al_truthy(gsstream_remote_closed(S)) of
                        true -> gs_ack_pull(W, acr_grpc_stream:grpcrecveof()),
                        St;
                        false -> case (not al_null(gsinstate_waiter(In))) of
                            true -> gs_ack_pull(gsinstate_waiter(In), acr_grpc_stream:grpcrecverr(1, "superseded recv"));
                            false -> nil
                        end,
                        gs_put(St, Sid, gsstream_with_in(S, gsinstate_with_waiter(In, W)))
                    end
                end
            end
    end.

%% Retract a timed-out pull waiter on stream sid without closing the stream.
% local
% !caps: !e
% -spec gs_cancel_pull(gsconn(), integer(), integer()) -> gsconn().
gs_cancel_pull(St, Sid, Token) ->
    S = al_map_get_or(gsconn_streams(St), Sid, nil),
    case (S =:= nil orelse S =:= []) of
        true -> St;
        false ->
            In = gsstream_in(S),
            W = gsinstate_waiter(In),
            case ((not (W =:= nil orelse W =:= [])) andalso (al_cdr(W) =:= Token)) of
                true -> gs_put(St, Sid, gsstream_with_in(S, gsinstate_with_waiter(In, nil)));
                false -> St
            end
    end.

%% Run a unary handler in its actor and report its final status and payload.
% local
% !caps: (!io !actors !e)
% -spec gs_run_unary(pid(), integer(), fun((string(), #{string() => string()}) -> grpcreply()), string(), #{string() => string()}) -> boolean().
gs_run_unary(Coord, Sid, F, Req, Md) ->
    R = F(Req, Md),
    (Coord ! {gsfinish, Sid, grpcreply_status(R), grpcreply_message(R), grpcreply_payload(R), true, grpcreply_trailers(R)}),
    true.

%% Run a server-streaming handler in its actor with a synchronous emit, then report its final status.
% local
% !caps: (!io !actors !e)
% -spec gs_run_stream(pid(), integer(), fun((string(), #{string() => string()}, grpcemitter()) -> grpcstatus()), string(), #{string() => string()}) -> boolean().
gs_run_stream(Coord, Sid, F, Req, Md) ->
    Me = self(),
    R = F(Req, Md, make_grpcemitter(Coord, Sid, Me)),
    (Coord ! {gsfinish, Sid, grpcstatus_status(R), grpcstatus_message(R), "", nil, grpcstatus_trailers(R)}),
    true.

%% Run a typed unary handler for stream sid, for a GsDispatchOf thunk: !e publishes the handler's
%% capabilities, so a typed server dispatches its methods with no dynamic call at all.
% !caps: (!io !actors !e)
% -spec grpc_dispatch_unary(pid(), integer(), fun((string(), #{string() => string()}) -> grpcreply()), string(), #{string() => string()}) -> boolean().
grpc_dispatch_unary(Coord, Sid, F, Req, Md) ->
    gs_run_unary(Coord, Sid, F, Req, Md).

%% Run a typed server-streaming handler for stream sid, for a GsDispatchOf thunk.
% !caps: (!io !actors !e)
% -spec grpc_dispatch_stream(pid(), integer(), fun((string(), #{string() => string()}, grpcemitter()) -> grpcstatus()), string(), #{string() => string()}) -> boolean().
grpc_dispatch_stream(Coord, Sid, F, Req, Md) ->
    gs_run_stream(Coord, Sid, F, Req, Md).

%% Discard acknowledgements from earlier emits without extending the current wait.
% local
% !caps: (!io !actors)
% -spec gs_await_emit(pid(), integer(), integer(), integer()) -> boolean().
gs_await_emit(Coord, Sid, Token, Until) ->
    Left = acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()),
    case (Left =:= 0) of
        true ->
            (Coord ! {gsemitcancel, Sid, Token}),
            nil;
        false ->
            receive
                {gsackok, Tok, Ok} when (Tok =:= Token) -> Ok;
                {gsackok, _, _} -> gs_await_emit(Coord, Sid, Token, Until)
            after Left ->
                (Coord ! {gsemitcancel, Sid, Token}),
                nil
            end
    end.

%% Wait for this emit only. Timeout retracts its waiter by terminating the stream if still pending.
% !caps: (!io !actors)
% -spec grpc_emit(grpcemitter(), string()) -> boolean().
grpc_emit(Em, Msg) ->
    Coord = grpcemitter_coord(Em),
    Sid = grpcemitter_sid(Em),
    Token = acr_net:acr_monotonic_ns(),
    (Coord ! {gsemit, Sid, Msg, grpcemitter_me(Em), Token}),
    gs_await_emit(Coord, Sid, Token, al_wrap((Token + 60000000000))).

%% Send one framed response message from a bidirectional streaming handler; nil on client-stream or failure.
% !caps: (!io !actors)
% -spec grpc_stream_send(grpcstream(), string()) -> boolean().
grpc_stream_send(Strm, Msg) ->
    case (not al_truthy(grpcstream_can_send(Strm))) of
        true -> nil;
        false ->
            Me = self(),
            Coord = grpcstream_coord(Strm),
            Sid = grpcstream_sid(Strm),
            Token = acr_net:acr_monotonic_ns(),
            (Coord ! {gsemit, Sid, Msg, Me, Token}),
            gs_await_emit(Coord, Sid, Token, al_wrap((Token + 60000000000)))
    end.

%% Discard stale pull replies and wait up to until for token's GrpcRecvItem.
% local
% !caps: (!io !actors)
% -spec gs_await_pull(pid(), integer(), integer(), integer()) -> grpcrecvitem().
gs_await_pull(Coord, Sid, Token, Until) ->
    Left = acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()),
    case (Left =:= 0) of
        true ->
            (Coord ! {gspullcancel, Sid, Token}),
            acr_grpc_stream:grpcrecverr(4, "recv timeout");
        false ->
            receive
                {gspullres, Tok, Item} when (Tok =:= Token) -> Item;
                {gspullres, _, _} -> gs_await_pull(Coord, Sid, Token, Until)
            after Left ->
                (Coord ! {gspullcancel, Sid, Token}),
                acr_grpc_stream:grpcrecverr(4, "recv timeout")
            end
    end.

%% Receive the next client message (or EOF/error) on a client-stream or bidi handler within timeout-ms.
% !caps: (!io !actors)
% -spec grpc_stream_recv_timeout(grpcstream(), integer()) -> grpcrecvitem().
grpc_stream_recv_timeout(Strm, TimeoutMs) ->
    Me = self(),
    Coord = grpcstream_coord(Strm),
    Sid = grpcstream_sid(Strm),
    Token = acr_net:acr_monotonic_ns(),
    Ms = case (TimeoutMs > 0) of
        true -> acr_grpc_codec:imin(TimeoutMs, 86400000);
        false -> 60000
    end,
    (Coord ! {gspull, Sid, Me, Token}),
    gs_await_pull(Coord, Sid, Token, al_wrap((Token + al_wrap((Ms * 1000000))))).

%% Receive the next client message (or EOF/error) on a client-stream or bidi handler.
% !caps: (!io !actors)
% -spec grpc_stream_recv(grpcstream()) -> grpcrecvitem().
grpc_stream_recv(Strm) ->
    grpc_stream_recv_timeout(Strm, 60000).

%% Run pre-call interceptors in order, threading modified metadata or short-circuiting on denial.
% local
% !caps: !e
% -spec gs_run_pre(list(grpcinterceptorm()), grpccallinfo()) -> grpcinterceptres().
gs_run_pre(Ics, Info) ->
    case (Ics =:= nil orelse Ics =:= []) of
        true -> {grpcinterceptallow, grpccallinfo_metadata(Info)};
        false ->
            case (grpcinterceptorm_f(al_car(Ics)))(Info) of
                {grpcinterceptallow, Md1} -> gs_run_pre(al_cdr(Ics), grpccallinfo_with_metadata(Info, Md1));
                {grpcinterceptdeny, Code, Msg, Trl} -> {grpcinterceptdeny, Code, Msg, Trl};
                _ -> nil
            end
    end.

%% Run post-call interceptors in order, threading response trailers.
% local
% !caps: !e
% -spec gs_run_post(list(grpcpostinterceptorm()), grpccallinfo(), integer(), string(), #{string() => string()}) -> #{string() => string()}.
gs_run_post(Pics, Info, Status, Msg, Trl) ->
    case (Pics =:= nil orelse Pics =:= []) of
        true -> Trl;
        false ->
            gs_run_post(
                al_cdr(Pics),
                Info,
                Status,
                Msg,
                (grpcpostinterceptorm_f(al_car(Pics)))(Info, Status, Msg, Trl)
            )
    end.

%% Identify the RPC kind registered for path in routes.
% local
% !caps: !e
% -spec gs_route_kind(grpcroutesof(), string()) -> atom().
gs_route_kind(Routes, Path) ->
    case maps:is_key(Path, grpcroutesof_unary(Routes)) of
        true -> unary;
        false -> case maps:is_key(Path, grpcroutesof_stream(Routes)) of
            true -> 'server-stream';
            false -> case maps:is_key(Path, grpcroutesof_client_stream(Routes)) of
                true -> 'client-stream';
                false -> bidi
            end
        end
    end.

%% Run post-call interceptors and send GsFinish to the connection coordinator.
% local
% !caps: (!actors !e)
% -spec gs_finish_send(pid(), integer(), list(grpcpostinterceptorm()), grpccallinfo(), integer(), string(), string(), boolean(), #{string() => string()}) -> boolean().
gs_finish_send(Coord, Sid, Pics, Info, Status, Msg, Payload, Unary, Trl) ->
    Trl1 = gs_run_post(Pics, Info, Status, Msg, Trl),
    (Coord ! {gsfinish, Sid, Status, Msg, Payload, Unary, Trl1}),
    true.

%% Run the method registered at path (unary, server-stream, client-stream, or bidi) wrapped by any
%% configured pre/post interceptors.
% local
% !caps: (!io !actors !e)
% -spec gs_run_handler(pid(), integer(), grpcroutesof(), string(), string(), #{string() => string()}, integer()) -> boolean().
gs_run_handler(Coord, Sid, Routes, Path, Req, Md, Deadline) ->
    Kind = gs_route_kind(Routes, Path),
    Info0 = make_grpccallinfo(Path, Md, Deadline, Kind),
    Pics = grpcroutesof_post_interceptors(Routes),
    case gs_run_pre(grpcroutesof_interceptors(Routes), Info0) of
        {grpcinterceptdeny, Code, Msg, Trl} -> gs_finish_send(Coord, Sid, Pics, Info0, Code, Msg, "", nil, Trl);
        {grpcinterceptallow, Md1} -> Info1 = grpccallinfo_with_metadata(Info0, Md1),
        case (Kind =:= unary) of
            true -> R = (grpcunarym_f(maps:get(Path, grpcroutesof_unary(Routes), nil)))(Req, Md1),
            gs_finish_send(
                Coord,
                Sid,
                Pics,
                Info1,
                grpcreply_status(R),
                grpcreply_message(R),
                grpcreply_payload(R),
                true,
                grpcreply_trailers(R)
            );
            false -> case (Kind =:= 'server-stream') of
                true -> Me = self(),
                R_1 = (grpcstreamm_f(maps:get(Path, grpcroutesof_stream(Routes), nil)))(Req, Md1, make_grpcemitter(Coord, Sid, Me)),
                gs_finish_send(
                    Coord,
                    Sid,
                    Pics,
                    Info1,
                    grpcstatus_status(R_1),
                    grpcstatus_message(R_1),
                    "",
                    nil,
                    grpcstatus_trailers(R_1)
                );
                false -> case (Kind =:= 'client-stream') of
                    true -> R_2 = (grpcclientstreamm_f(maps:get(Path, grpcroutesof_client_stream(Routes), nil)))(Md1, make_grpcstream(Coord, Sid, nil)),
                    gs_finish_send(
                        Coord,
                        Sid,
                        Pics,
                        Info1,
                        grpcreply_status(R_2),
                        grpcreply_message(R_2),
                        grpcreply_payload(R_2),
                        true,
                        grpcreply_trailers(R_2)
                    );
                    false -> R_3 = (grpcbidim_f(maps:get(Path, grpcroutesof_bidi(Routes), nil)))(Md1, make_grpcstream(Coord, Sid, true)),
                    gs_finish_send(
                        Coord,
                        Sid,
                        Pics,
                        Info1,
                        grpcstatus_status(R_3),
                        grpcstatus_message(R_3),
                        "",
                        nil,
                        grpcstatus_trailers(R_3)
                    )
                end
            end
        end;
        _ -> nil
    end.

%% Placeholder thunk stored by a route-table dispatch source; it is never called.
% local
% !caps: !e
% -spec gs_no_dispatch(pid(), integer(), string(), string(), #{string() => string()}) -> boolean().
gs_no_dispatch(Coord, Sid, Path, Req, Md) ->
    nil.

%% Kill the handler and exit only once it is really gone (a handler in dirty I/O dies late), so the
%% watcher's exit, which frees the coordinator's in-flight slot, never precedes the handler's.
% local
% !caps: (!actors !try)
% -spec gs_kill_handler(pid()) -> atom().
gs_kill_handler(Hp) ->
    acr_supervisor:exit_actor(Hp, kill),
    receive
        [down, P, _] when (P =:= Hp) -> cancelled
    end.

%% Run post-call interceptors on handler crash safely inside xa-try, returning updated trailers.
% local
% !caps: (!e !try)
% -spec gs_crash_trailers(gsdisp(), grpccallinfo()) -> #{string() => string()}.
gs_crash_trailers(Dispatch, Info) ->
    case (not al_truthy(gsdisp_use_routes(Dispatch))) of
        true -> #{};
        false ->
            Pics = grpcroutesof_post_interceptors(gsdisp_routes(Dispatch)),
            R = case (Pics =:= nil orelse Pics =:= []) of
                true -> nil;
                false -> al_try(fun() -> gs_run_post(Pics, Info, 2, "handler crashed", #{}) end)
            end,
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
                true -> al_at(R, 1);
                false -> #{}
            end
    end.

%% Supervise the fresh handler of stream sid: kill it when the stream is cancelled or the coordinator exits.
%% Once it is gone, report the watcher idle after a normal exit (its final status was sent first), or run
%% post-interceptors and report any other exit as a crash.
% local
% !caps: (!io !actors !e !try)
% -spec gs_watch(pid(), gsdisp(), integer(), pid(), grpccallinfo()) -> atom().
gs_watch(Coord, Dispatch, Sid, Hp, Info) ->
    receive
        {gswatchcancel, C} when ((C =:= Sid) orelse (C =:= 0)) -> gs_kill_handler(Hp);
        {gswatchcancel, _} -> gs_watch(Coord, Dispatch, Sid, Hp, Info);
        [down, P, _] when (P =:= Coord) -> gs_kill_handler(Hp);
        [down, P_1, Reason] when (P_1 =:= Hp) -> case (not (Reason =:= normal)) of
            true -> begin
                Trl = gs_crash_trailers(Dispatch, Info),
                case al_truthy(acr_grpc_tls:grpc_send(Coord, {gsfinish, Sid, 2, "handler crashed", "", nil, Trl})) of
                    true -> nil;
                    false -> acr_supervisor:exit_actor(Coord, kill)
                end
            end,
            crashed;
            false -> case al_truthy(acr_grpc_tls:grpc_send(Coord, {gswatchidle, self()})) of
                true -> gs_watch_idle(Coord, Dispatch);
                false -> acr_supervisor:exit_actor(Coord, kill),
                crashed
            end
        end
    end.

%% An idle pooled watcher: run the next stream in a fresh handler actor (so no mailbox, link or monitor of one
%% call reaches the next), or exit when stopped or when the coordinator exits.
% local
% !caps: (!io !actors !e !try)
% -spec gs_watch_idle(pid(), gsdisp()) -> atom().
gs_watch_idle(Coord, Dispatch) ->
    receive
        {gswatchrun, Sid, Path, Req, Md, Deadline} -> Kind = case al_truthy(gsdisp_use_routes(Dispatch)) of
            true -> gs_route_kind(gsdisp_routes(Dispatch), Path);
            false -> unary
        end,
        Info = make_grpccallinfo(Path, Md, Deadline, Kind),
        Hp = gs_spawn_handler(Coord, Dispatch, Sid, Path, Req, Md, Deadline),
        erlang:monitor(process, Hp),
        gs_watch(Coord, Dispatch, Sid, Hp, Info);
        {gswatchcancel, C} when (C =:= 0) -> stopped;
        {gswatchcancel, _} -> gs_watch_idle(Coord, Dispatch);
        [down, P, _] when (P =:= Coord) -> 'coordinator-down'
    end.

%% Spawn a dispatch thunk as the entry of a fresh handler actor with plain arguments: a top-level function is
%% spawned without copying any closure (a capturing lambda still has its captures copied).
% local
% !caps: (!io !actors !e)
% -spec gs_spawn_thunk(gsdispatchof(), pid(), integer(), string(), string(), #{string() => string()}) -> pid().
gs_spawn_thunk(Thunk, Coord, Sid, Path, Req, Md) ->
    spawn(fun() -> (Thunk)(Coord, Sid, Path, Req, Md) end).

%% Spawn the fresh handler actor of one stream: the server's dispatch thunk itself, or a closure over its route
%% table (spawning a closure copies what it captures). Watchers run no user code.
% local
% !caps: (!io !actors !e !try)
% -spec gs_spawn_handler(pid(), gsdisp(), integer(), string(), string(), #{string() => string()}, integer()) -> pid().
gs_spawn_handler(Coord, Disp, Sid, Path, Req, Md, Deadline) ->
    case al_truthy(gsdisp_use_routes(Disp)) of
        true ->
            Routes = gsdisp_routes(Disp),
            spawn(fun() -> al_apply(fun() -> gs_run_handler(Coord, Sid, Routes, Path, Req, Md, Deadline) end, nil) end);
        false -> gs_spawn_thunk(gsdisp_thunk(Disp), Coord, Sid, Path, Req, Md)
    end.

%% Spawn a pooled watcher. Watchers outlive their streams (only their handlers are per call), so a busy
%% connection spawns one actor per RPC rather than two.
% local
% !caps: (!io !actors !e !try)
% -spec gs_spawn_watcher(pid(), gsdisp()) -> pid().
gs_spawn_watcher(Coord, Dispatch) ->
    spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Coord),
    gs_watch_idle(Coord, Dispatch) end, nil) end).

%% Idle watchers a connection keeps for reuse (never more than max-streams); a watcher reporting idle past this
%% bound is stopped.
% local
% -spec gs_pool_cap() -> integer().
gs_pool_cap() ->
    64.

%% Live watchers that are not idle: running a handler, finishing one, or being cancelled.
% local
% !caps: !e
% -spec gs_busy_handlers(gsconn()) -> integer().
gs_busy_handlers(St) ->
    al_wrap((al_len(gsconn_watchers(St)) - al_len(gsconn_idle(St)))).

%% Run stream sid through an idle watcher, or a new monitored one, and record it on the stream.
% local
% !caps: (!io !actors !e !try)
% -spec gs_start_handler(gsconn(), integer(), gsstream(), string(), #{string() => string()}) -> gsconn().
gs_start_handler(St, Sid, S0, Req, Md) ->
    Idle = gsconn_idle(St),
    W = case (Idle =:= nil orelse Idle =:= []) of
        true -> gs_spawn_watcher(self(), gsconn_routes_dispatch(St));
        false -> al_car(Idle)
    end,
    case (Idle =:= nil orelse Idle =:= []) of
        true -> erlang:monitor(process, W);
        false -> nil
    end,
    (W ! {gswatchrun, Sid, gsstream_path(S0), Req, Md, gsstream_deadline(S0)}),
    gs_put(
        gs_bump(
            gsconn_with_watchers(
                gsconn_with_idle(
                    St,
                    case (Idle =:= nil orelse Idle =:= []) of
                        true -> Idle;
                        false -> al_cdr(Idle)
                    end
                ),
                al_put(gsconn_watchers(St), W, Sid)
            )
        ),
        Sid,
        gsstream_with_watcher(S0, W)
    ).

%% Unlink watcher w from stream sid, if the stream still names it, so completing or dropping the stream no
%% longer cancels a watcher whose handler already finished.
% local
% !caps: !e
% -spec gs_detach(gsconn(), integer(), pid()) -> gsconn().
gs_detach(St, Sid, W) ->
    S = al_map_get_or(gsconn_streams(St), Sid, nil),
    case ((S =:= nil orelse S =:= []) orelse (not (gsstream_watcher(S) =:= W))) of
        true -> St;
        false -> gs_put(St, Sid, gsstream_with_watcher(S, nil))
    end.

%% A handler reported stream sid's final status: unlink the stream's watcher first (it reports idle once the
%% handler is gone).
% local
% !caps: !e
% -spec gs_finished_by(gsconn(), integer()) -> gsconn().
gs_finished_by(St, Sid) ->
    S = al_map_get_or(gsconn_streams(St), Sid, nil),
    W = case (S =:= nil orelse S =:= []) of
        true -> nil;
        false -> gsstream_watcher(S)
    end,
    case ((W =:= nil orelse W =:= []) orelse (not (al_map_get_or(gsconn_watchers(St), W, 0) =:= Sid))) of
        true -> St;
        false -> gs_detach(gsconn_with_watchers(St, al_put(gsconn_watchers(St), W, 0)), Sid, W)
    end.

%% A watcher's handler exited normally: fail its stream if no final status arrived first (a handler that ended
%% itself early), then pool the watcher, or stop it past the pool bound.
% local
% !caps: (!actors !e)
% -spec gs_watcher_idle(gsconn(), pid()) -> gsconn().
gs_watcher_idle(St, W) ->
    Sid = al_map_get_or(gsconn_watchers(St), W, -1),
    case (Sid < 0) of
        true -> St;
        false ->
            S = al_map_get_or(gsconn_streams(St), Sid, nil),
            St0 = gsconn_with_watchers(St, al_put(gsconn_watchers(St), W, 0)),
            St1 = case ((S =:= nil orelse S =:= []) orelse (not (gsstream_watcher(S) =:= W))) of
                true -> St0;
                false -> gs_on_finish(gs_detach(St0, Sid, W), Sid, 2, "handler exited without a status", "", nil, #{})
            end,
            case (al_len(gsconn_idle(St1)) >= acr_grpc_codec:imin(gs_pool_cap(), grpcserveropts_max_streams(gsconn_opts(St1)))) of
                true ->
                    (W ! {gswatchcancel, 0}),
                    St1;
                false -> gsconn_with_idle(St1, al_cons(W, gsconn_idle(St1)))
            end
    end.

%% Handler metadata: request headers with "-bin" values decoded, client-sent grpc-peer-cert-bin
%% removed, and the verified mTLS client certificate (DER) added under grpc-peer-cert-bin.
% local
% !caps: !e
% -spec gs_handler_md(gsconn(), #{string() => string()}) -> #{string() => string()}.
gs_handler_md(St, Hdrs) ->
    Md = acr_grpc_codec:md_decode(maps:remove("grpc-peer-cert", maps:remove("grpc-peer-cert-bin", Hdrs))),
    case (al_len(gsconn_peer_cert(St)) =:= 0) of
        true -> Md;
        false -> al_put(Md, "grpc-peer-cert-bin", gsconn_peer_cert(St))
    end.

%% Calculate one RPC deadline from the first HEADERS, including the configured server cap.
%% Clamps effective duration to 1_000_000_000 ms (~11.5 days) so ns conversion never wraps i64.
% local
% !caps: !e
% -spec gs_deadline(gsconn(), #{string() => string()}, integer()) -> integer().
gs_deadline(St, Hdrs, AtNs) ->
    Cap = grpcserveropts_max_handler_ms(gsconn_opts(St)),
    Tmo = case maps:is_key("grpc-timeout", Hdrs) of
        true -> grpc_parse_timeout(maps:get("grpc-timeout", Hdrs, nil));
        false -> -1
    end,
    Eff0 = case (Tmo < 0) of
        true -> case (Cap > 0) of
            true -> Cap;
            false -> -1
        end;
        false -> case (Cap > 0) of
            true -> acr_grpc_codec:imin(Cap, Tmo);
            false -> Tmo
        end
    end,
    Eff = case (Eff0 > 1000000000) of
        true -> 1000000000;
        false -> Eff0
    end,
    case (Eff < 0) of
        true -> 0;
        false -> al_wrap((AtNs + al_wrap((Eff * 1000000))))
    end.

%% Detect expiration without treating the zero sentinel as an elapsed deadline.
% local
% -spec gs_expired_p(gsstream(), integer()) -> boolean().
gs_expired_p(S, Now) ->
    ((gsstream_deadline(S) > 0) andalso (gsstream_deadline(S) =< Now)).

%% Drop unsent DATA at expiration. Reset if sending trailers would leave a partial gRPC message.
% local
% !caps: (!actors !e)
% -spec gs_expire(gsconn(), integer(), gsstream()) -> gsconn().
gs_expire(St, Sid, S) ->
    case (not al_truthy(gsstream_resp_started(S))) of
        true -> gs_reject(St, Sid, gsstream_remote_closed(S), 4, "deadline exceeded");
        false -> case (gsstream_out_off(S) > 0) of
            true -> gs_reset(St, Sid, 8);
            false -> gs_drop(
                gs_emit_headers(St, Sid, acr_grpc_codec:status_pairs(4, "deadline exceeded", #{}), true),
                Sid
            )
        end
    end.

%% Validate a complete request body (exactly one uncompressed message within max-recv, else INTERNAL or
%% RESOURCE_EXHAUSTED), then start the handler actor unless max-streams handlers are already live.
% local
% !caps: (!io !actors !e !try)
% -spec gs_dispatch_body(gsconn(), integer(), gsstream(), string()) -> gsconn().
gs_dispatch_body(St, Sid, S0, Body) ->
    case acr_proto:grpc_decode_stream(Body) of
        _ -> gs_drop(gs_trailers_only(St, Sid, 13, ("malformed grpc request frame: " ++ e), #{}), Sid);
        _ -> case (not (al_len(frames) =:= 1)) of
            true -> gs_drop(
                gs_trailers_only(
                    St,
                    Sid,
                    13,
                    ("unary request must carry exactly one message, got " ++ al_str(al_len(frames))),
                    #{}
                ),
                Sid
            );
            false -> case al_truthy(acr_proto:grpcframe_compressed(al_car(frames))) of
                true -> gs_drop(gs_trailers_only(St, Sid, 13, "compressed message without grpc-encoding", #{}), Sid);
                false -> case (al_len(acr_proto:grpcframe_payload(al_car(frames))) > grpcserveropts_max_recv(gsconn_opts(St))) of
                    true -> gs_drop(gs_trailers_only(St, Sid, 8, "request exceeds max receive message size", #{}), Sid);
                    false -> case (gs_busy_handlers(St) >= grpcserveropts_max_streams(gsconn_opts(St))) of
                        true -> gs_drop(gs_trailers_only(St, Sid, 14, "too many in-flight handlers", #{}), Sid);
                        false -> Md = gs_handler_md(St, gsstream_headers(S0)),
                        case al_truthy(gs_expired_p(S0, acr_net:acr_monotonic_ns())) of
                            true -> gs_expire(St, Sid, S0);
                            false -> gs_start_handler(St, Sid, S0, acr_proto:grpcframe_payload(al_car(frames)), Md)
                        end
                    end
                end
            end
        end;
        _ -> nil
    end.

%% Dispatch a stream whose request is complete; releases buffered request bytes before running the
%% handler. Only a started handler counts as idle-budget progress.
% local
% !caps: (!io !actors !e !try)
% -spec gs_dispatch(gsconn(), integer(), gsstream()) -> gsconn().
gs_dispatch(St, Sid, S) ->
    Nbuf = acr_grpc_stream:grpc_buf_sub(gsconn_buf_bytes(St), gsstream_recv_bytes(S)),
    S0 = gsstream_with_recv_bytes(gsstream_with_chunks(S, nil), 0),
    St0 = gs_put(gsconn_with_buf_bytes(St, Nbuf), Sid, S0),
    case al_truthy(gs_expired_p(S0, acr_net:acr_monotonic_ns())) of
        true -> gs_expire(St0, Sid, S0);
        false -> gs_dispatch_body(St0, Sid, S0, bytes_concat(lists:reverse(gsstream_chunks(S))))
    end.

%% Open a validated new stream: answer HTTP and gRPC protocol errors at once, otherwise record it
%% (dispatching immediately when the HEADERS already ended the stream).
% local
% !caps: (!io !actors !e !try)
% -spec gs_open_stream(gsconn(), integer(), list({string(), string()}), boolean(), integer()) -> gsconn() | nil.
gs_open_stream(St, Sid, Pairs, Es, AtNs) ->
    R = acr_grpc_codec:gs_req_hdrs(Pairs),
    Ps = acr_grpc_codec:gsreqhdrs_pseudo(R),
    Hs = acr_grpc_codec:gsreqhdrs_headers(R),
    Path = al_map_get_or(Ps, ":path", ""),
    TmoS = al_map_get_or(Hs, "grpc-timeout", ""),
    Enc = al_map_get_or(Hs, "grpc-encoding", "identity"),
    Clen = acr_grpc_codec:gs_hdr_clen(Hs),
    case (not (acr_grpc_codec:gsreqhdrs_err(R) =:= "")) of
        true -> gs_reset_checked(St, Sid, 1);
        false -> case (al_truthy(Es) andalso (Clen > 0)) of
            true -> gs_reset_checked(St, Sid, 1);
            false -> case (not (maps:get(":method", Ps, nil) =:= "POST")) of
                true -> gs_reject_http(St, Sid, Es, 405);
                false -> case (not al_truthy(acr_grpc_codec:grpc_content_type_p(al_map_get_or(Hs, "content-type", "")))) of
                    true -> gs_reject_http(St, Sid, Es, 415);
                    false -> case (not (al_map_get_or(Hs, "te", "") =:= "trailers")) of
                        true -> gs_reject(St, Sid, Es, 13, "te: trailers required");
                        false -> case (not (Enc =:= "identity")) of
                            true -> gs_reject(St, Sid, Es, 12, ("unsupported grpc-encoding " ++ Enc));
                            false -> case (maps:is_key("grpc-timeout", Hs) andalso (grpc_parse_timeout(TmoS) < 0)) of
                                true -> gs_reject(St, Sid, Es, 13, "malformed grpc-timeout");
                                false -> case (not maps:is_key(Path, gsconn_routes_paths(St))) of
                                    true -> gs_reject(St, Sid, Es, 12, ("unknown method " ++ Path));
                                    false -> StreamIn = (maps:get(Path, gsconn_routes_paths(St), nil) =:= 2),
                                    S = make_gsstream(
                                        Path,
                                        Hs,
                                        nil,
                                        0,
                                        gs_stream_window(),
                                        0,
                                        Es,
                                        nil,
                                        gsconn_peer_init_win(St),
                                        nil,
                                        nil,
                                        0,
                                        0,
                                        nil,
                                        nil,
                                        nil,
                                        gs_deadline(St, Hs, AtNs),
                                        AtNs,
                                        Clen,
                                        0,
                                        make_gsinstate(StreamIn, acr_grpc_stream:grpc_input_empty(), acr_grpc_stream:mq_empty(), nil, nil)
                                    ),
                                    St1 = gs_put(St, Sid, S),
                                    case ((not al_truthy(StreamIn)) andalso
                                        (Clen > al_wrap((grpcserveropts_max_recv(gsconn_opts(St)) + 5)))) of
                                        true -> gs_reject(St1, Sid, Es, 8, "request exceeds max receive message size");
                                        false -> case al_truthy(gs_expired_p(S, acr_net:acr_monotonic_ns())) of
                                            true -> gs_expire(St1, Sid, S);
                                            false -> case al_truthy(StreamIn) of
                                                true -> case (gs_busy_handlers(St1) >= grpcserveropts_max_streams(gsconn_opts(St1))) of
                                                    true -> gs_reject(St1, Sid, Es, 14, "too many in-flight handlers");
                                                    false -> gs_start_handler(St1, Sid, S, "", gs_handler_md(St1, Hs))
                                                end;
                                                false -> case al_truthy(Es) of
                                                    true -> gs_dispatch(St1, Sid, S);
                                                    false -> St1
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
        end
    end.

%% Decode before admitting the stream, since all header blocks share a dynamic table.
% local
% !caps: (!io !actors !e !try)
% -spec gs_finish_headers(gsconn(), integer(), string(), boolean(), integer()) -> gsconn() | nil.
gs_finish_headers(St, Sid, Block, Es, AtNs) ->
    case acr_grpc_codec:gs_hpack_decode(gsconn_dec(St), Block, 0, 0, 0, 0, nil) of
        _ -> gs_fatal(St, 9, detail);
        _ -> St1 = gsconn_with_dec(St, dec1),
        Ss = gsconn_streams(St1),
        case maps:is_key(Sid, Ss) of
            true -> S = maps:get(Sid, Ss, nil),
            case al_truthy(gsstream_remote_closed(S)) of
                true -> gs_reset_checked(St1, Sid, 5);
                false -> case (not al_truthy(Es)) of
                    true -> gs_reset_checked(St1, Sid, 1);
                    false -> case (not (acr_grpc_codec:gsreqhdrs_err(acr_grpc_codec:gs_parse_hdrs(pairs, true, nil, acr_grpc_codec:make_gsreqhdrs("", #{}, #{}), #{})) =:= "")) of
                        true -> gs_reset_checked(St1, Sid, 1);
                        false -> case ((gsstream_clen(S) >= 0) andalso (not (gsstream_data_bytes(S) =:= gsstream_clen(S)))) of
                            true -> gs_reset_checked(St1, Sid, 1);
                            false -> case al_truthy(gsstream_finished(S)) of
                                true -> gs_put(St1, Sid, gsstream_with_remote_closed(S, true));
                                false -> case al_truthy(gsinstate_active(gsstream_in(S))) of
                                    true -> gs_on_data_stream(St1, Sid, S, "", 0, true, AtNs);
                                    false -> S1 = gsstream_with_remote_closed(S, true),
                                    gs_dispatch(gs_put(St1, Sid, S1), Sid, S1)
                                end
                            end
                        end
                    end
                end
            end;
            false -> case ((Sid band 1) =:= 0) of
                true -> gs_fatal(St1, 1, "even stream id from client");
                false -> case (Sid =< gsconn_last_sid(St1)) of
                    true -> gs_fatal(St1, 1, "HEADERS on closed or non-increasing stream ID");
                    false -> St2 = gsconn_with_flood(gsconn_with_last_sid(St1, Sid), acr_grpc_codec:gs_flood_open(gsconn_flood(St1))),
                    case al_truthy(gsconn_goaway_in(St2)) of
                        true -> gs_reset_checked(St2, Sid, 7);
                        false -> case ((al_len(gsconn_streams(St2)) >= grpcserveropts_max_streams(gsconn_opts(St2))) orelse
                            (gs_busy_handlers(St2) >= grpcserveropts_max_streams(gsconn_opts(St2)))) of
                            true -> gs_reset_checked(St2, Sid, 7);
                            false -> gs_open_stream(St2, Sid, pairs, Es, AtNs)
                        end
                    end
                end
            end
        end;
        _ -> nil
    end.

%% Handle HEADERS: start a CONTINUATION sequence or finish the block now.
% local
% !caps: (!io !actors !e !try)
% -spec gs_on_headers(gsconn(), acr_h2:h2frame(), integer()) -> gsconn() | nil.
gs_on_headers(St, Frame, AtNs) ->
    Flags = acr_h2:h2frame_flags(Frame),
    Sid = acr_h2:h2frame_stream_id(Frame),
    Es = (not ((Flags band 1) =:= 0)),
    Block = acr_grpc_codec:strip_headers(Flags, acr_h2:h2frame_payload(Frame)),
    case ((Flags band 4) =:= 0) of
        true ->
            gsconn_with_cont_at(
                gsconn_with_cont_es(gsconn_with_cont_chunks(gsconn_with_cont_sid(St, Sid), [Block]), Es),
                AtNs
            );
        false -> gs_finish_headers(St, Sid, Block, Es, AtNs)
    end.

%% Handle a frame while a header block is open: only CONTINUATION on the same stream is legal, and
%% blocks over 64 frames or 256 KiB are refused (ENHANCE_YOUR_CALM).
% local
% !caps: (!io !actors !e !try)
% -spec gs_on_continuation(gsconn(), acr_h2:h2frame()) -> gsconn() | nil.
gs_on_continuation(St, Frame) ->
    Sid = gsconn_cont_sid(St),
    case ((not (acr_h2:h2frame_ftype(Frame) =:= 9)) orelse
        (not (acr_h2:h2frame_stream_id(Frame) =:= Sid))) of
        true -> gs_fatal(St, 1, "expected CONTINUATION");
        false ->
            Chunks = al_cons(acr_h2:h2frame_payload(Frame), gsconn_cont_chunks(St)),
            case ((al_len(Chunks) > 64) orelse (acr_grpc_codec:chunks_len(Chunks, 0) > 262144)) of
                true -> gs_fatal(St, 11, "header block too large");
                false -> case ((acr_h2:h2frame_flags(Frame) band 4) =:= 0) of
                    true -> gsconn_with_cont_chunks(St, Chunks);
                    false -> Es = gsconn_cont_es(St),
                    gs_finish_headers(
                        gsconn_with_cont_es(gsconn_with_cont_chunks(gsconn_with_cont_sid(St, 0), nil), nil),
                        Sid,
                        bytes_concat(lists:reverse(Chunks)),
                        Es,
                        gsconn_cont_at(St)
                    )
                end
            end
    end.

%% Credit the connection receive window once a quarter of it has been consumed.
% local
% !caps: !e
% -spec gs_credit_conn(gsconn(), integer()) -> gsconn().
gs_credit_conn(St, N) ->
    Un = al_wrap((gsconn_conn_unacked(St) + N)),
    case (Un >= al_wrap(al_div(gs_conn_window(), 4))) of
        true ->
            gs_push(
                gsconn_with_conn_unacked(gsconn_with_conn_recv_win(St, al_wrap((gsconn_conn_recv_win(St) + Un))), 0),
                acr_h2:acr_h2_frame_window_update(0, Un)
            );
        false -> gsconn_with_conn_unacked(St, Un)
    end.

%% Request body bytes that count as one unit of idle-budget progress, so a 1-byte trickle cannot
%% keep an otherwise idle connection alive.
% local
% -spec gs_rx_unit() -> integer().
gs_rx_unit() ->
    16384.

%% Record one progress event (first SETTINGS, handler start or finish, response DATA, request body).
% local
% !caps: !e
% -spec gs_bump(gsconn()) -> gsconn().
gs_bump(St) ->
    gsconn_with_activity(St, al_wrap((gsconn_activity(St) + 1))).

%% Count accepted request body bytes, recording progress once per gs-rx-unit bytes.
% local
% !caps: !e
% -spec gs_rx_credit(gsconn(), integer()) -> gsconn().
gs_rx_credit(St, N) ->
    Total = al_wrap((gsconn_rx_progress(St) + N)),
    case (Total >= gs_rx_unit()) of
        true -> gs_bump(gsconn_with_rx_progress(St, 0));
        false -> gsconn_with_rx_progress(St, Total)
    end.

%% Feed DATA bytes into a streaming-input (client-stream or bidi) stream in O(1) amortized queue time,
%% enforcing the per-connection buffered request cap and waking a pull waiter or failing on framing error.
% local
% !caps: (!io !actors !try !e)
% -spec gs_on_data_stream(gsconn(), integer(), gsstream(), string(), integer(), boolean(), integer()) -> gsconn() | nil.
gs_on_data_stream(St, Sid, S, Data, N, Es, AtNs) ->
    In = gsstream_in(S),
    Pw = gsinstate_waiter(In),
    BaseBuf = acr_grpc_stream:grpc_buf_sub(gsconn_buf_bytes(St), gsstream_recv_bytes(S)),
    case ((Pw =:= nil orelse Pw =:= []) andalso
        (al_wrap((gsconn_buf_bytes(St) + al_len(Data))) > acr_grpc_stream:grpc_max_conn_buf())) of
        true -> gs_reset_checked(St, Sid, 11);
        false ->
            Fr = acr_grpc_stream:grpc_feed_frames(
                gsinstate_buf(In),
                Data,
                grpcserveropts_max_recv(gsconn_opts(St)),
                Es
            ),
            Ferr = acr_grpc_stream:grpcfeedres_err(Fr),
            Mq1 = acr_grpc_stream:mq_push_list(gsinstate_msgs(In), acr_grpc_stream:grpcfeedres_msgs(Fr)),
            DeliverMsg = ((not (Pw =:= nil orelse Pw =:= [])) andalso (not al_truthy(acr_grpc_stream:mq_empty_p(Mq1)))),
            DeliverErr = ((not al_truthy(DeliverMsg)) andalso
                (not (Pw =:= nil orelse Pw =:= [])) andalso
                (not (Ferr =:= nil orelse Ferr =:= []))),
            DeliverEof = case (not al_truthy(DeliverMsg)) of
                true ->
                    case (not al_truthy(DeliverErr)) of
                        true ->
                            case (not (Pw =:= nil orelse Pw =:= [])) of true -> Es; false -> nil end;
                        false -> nil
                    end;
                false -> nil
            end,
            PopRes = case al_truthy(DeliverMsg) of
                true -> acr_grpc_stream:mq_pop(Mq1);
                false -> al_cons(nil, Mq1)
            end,
            PopM = al_car(PopRes),
            NewHeld = acr_grpc_stream:grpc_in_buffered(acr_grpc_stream:grpcfeedres_buf(Fr), al_cdr(PopRes)),
            Nbuf = al_wrap((BaseBuf + NewHeld)),
            case (Nbuf > acr_grpc_stream:grpc_max_conn_buf()) of
                true -> gs_reset_checked(St, Sid, 11);
                false ->
                    In1 = make_gsinstate(
                        true,
                        acr_grpc_stream:grpcfeedres_buf(Fr),
                        al_cdr(PopRes),
                        case al_null(gsinstate_err(In)) of
                            true -> Ferr;
                            false -> gsinstate_err(In)
                        end,
                        case (al_truthy(DeliverMsg) orelse al_truthy(DeliverErr) orelse al_truthy(DeliverEof)) of
                            true -> nil;
                            false -> Pw
                        end
                    ),
                    S1 = gsstream_with_in(
                        gsstream_with_rx_at(
                            gsstream_with_remote_closed(
                                gsstream_with_unacked(
                                    gsstream_with_recv_win(gsstream_with_recv_bytes(S, NewHeld), al_wrap((gsstream_recv_win(S) - N))),
                                    al_wrap((gsstream_unacked(S) + N))
                                ),
                                Es
                            ),
                            case (al_len(Data) > 0) of
                                true -> AtNs;
                                false -> gsstream_rx_at(S)
                            end
                        ),
                        In1
                    ),
                    St1 = gs_credit_stream_in(
                        gs_put(gs_rx_credit(gsconn_with_buf_bytes(St, Nbuf), al_len(Data)), Sid, S1),
                        Sid
                    ),
                    case (al_truthy(DeliverMsg) andalso
                        (not (Pw =:= nil orelse Pw =:= [])) andalso
                        (not (PopM =:= nil orelse PopM =:= []))) of
                        true -> gs_ack_pull(Pw, acr_grpc_stream:grpcrecvmsg(PopM));
                        false -> case (al_truthy(DeliverErr) andalso
                            (not (Pw =:= nil orelse Pw =:= [])) andalso
                            (not (Ferr =:= nil orelse Ferr =:= []))) of
                            true -> gs_ack_pull(Pw, acr_grpc_stream:grpcrecverr(al_car(Ferr), al_cdr(Ferr)));
                            false -> case (al_truthy(DeliverEof) andalso (not (Pw =:= nil orelse Pw =:= []))) of
                                true -> gs_ack_pull(Pw, acr_grpc_stream:grpcrecveof());
                                false -> nil
                            end
                        end
                    end,
                    case (not (Ferr =:= nil orelse Ferr =:= [])) of
                        true -> gs_on_finish(St1, Sid, al_car(Ferr), al_cdr(Ferr), "", nil, #{});
                        false -> St1
                    end
            end
    end.

%% Handle DATA: enforce connection and stream receive windows, per-stream and per-connection request
%% buffer caps, content-length, and stream state; buffer the body (or decode incrementally) and dispatch on END_STREAM.
% local
% !caps: (!io !actors !e !try)
% -spec gs_on_data(gsconn(), acr_h2:h2frame(), integer()) -> gsconn() | nil.
gs_on_data(St, Frame, AtNs) ->
    Sid = acr_h2:h2frame_stream_id(Frame),
    Flags = acr_h2:h2frame_flags(Frame),
    Payload = acr_h2:h2frame_payload(Frame),
    N = al_len(Payload),
    Es = (not ((Flags band 1) =:= 0)),
    Cwin = al_wrap((gsconn_conn_recv_win(St) - N)),
    case (Cwin < 0) of
        true -> gs_fatal(St, 3, "connection receive window exceeded");
        false ->
            St0 = gs_credit_conn(gsconn_with_conn_recv_win(St, Cwin), N),
            Ss = gsconn_streams(St0),
            S0 = al_map_get_or(Ss, Sid, nil),
            case ((S0 =:= nil orelse S0 =:= []) andalso al_truthy(gs_idle_sid_p(St0, Sid))) of
                true -> gs_fatal(St0, 1, "DATA on idle stream");
                false -> case (S0 =:= nil orelse S0 =:= []) of
                    true -> St0;
                    false -> case al_truthy(gsstream_remote_closed(S0)) of
                        true -> gs_reset_checked(St0, Sid, 5);
                        false -> case (al_wrap((gsstream_recv_win(S0) - N)) < 0) of
                            true -> gs_reset_checked(St0, Sid, 3);
                            false -> case al_truthy(gsstream_finished(S0)) of
                                true -> gs_put(
                                    St0,
                                    Sid,
                                    gsstream_with_remote_closed(gsstream_with_recv_win(S0, al_wrap((gsstream_recv_win(S0) - N))), Es)
                                );
                                false -> Data = acr_grpc_codec:strip_data(Flags, Payload),
                                Dlen = al_len(Data),
                                Dtot = al_wrap((gsstream_data_bytes(S0) + Dlen)),
                                Clen = gsstream_clen(S0),
                                S = gsstream_with_data_bytes(S0, Dtot),
                                case ((Clen >= 0) andalso ((Dtot > Clen) orelse (al_truthy(Es) andalso (not (Dtot =:= Clen))))) of
                                    true -> gs_reset_checked(St0, Sid, 1);
                                    false -> case al_truthy(gsinstate_active(gsstream_in(S))) of
                                        true -> gs_on_data_stream(St0, Sid, S, Data, N, Es, AtNs);
                                        false -> Total = al_wrap((gsstream_recv_bytes(S) + Dlen)),
                                        Nbuf = al_wrap((gsconn_buf_bytes(St0) + Dlen)),
                                        case (Total > al_wrap((grpcserveropts_max_recv(gsconn_opts(St0)) + 5))) of
                                            true -> gs_reject(St0, Sid, Es, 8, "request exceeds max receive message size");
                                            false -> case (Nbuf > acr_grpc_stream:grpc_max_conn_buf()) of
                                                true -> gs_reset_checked(St0, Sid, 11);
                                                false -> Un = al_wrap((gsstream_unacked(S) + N)),
                                                Credit = ((not al_truthy(Es)) andalso (Un >= al_wrap(al_div(gs_stream_window(), 4)))),
                                                S1 = gsstream_with_rx_at(
                                                    gsstream_with_remote_closed(
                                                        gsstream_with_unacked(
                                                            gsstream_with_recv_win(
                                                                gsstream_with_recv_bytes(
                                                                    gsstream_with_chunks(
                                                                        S,
                                                                        case (Dlen > 0) of
                                                                            true -> al_cons(Data, gsstream_chunks(S));
                                                                            false -> gsstream_chunks(S)
                                                                        end
                                                                    ),
                                                                    Total
                                                                ),
                                                                al_wrap((al_wrap((gsstream_recv_win(S) - N)) + case al_truthy(Credit) of
                                                                    true -> Un;
                                                                    false -> 0
                                                                end))
                                                            ),
                                                            case al_truthy(Credit) of
                                                                true -> 0;
                                                                false -> Un
                                                            end
                                                        ),
                                                        Es
                                                    ),
                                                    case (Dlen > 0) of
                                                        true -> AtNs;
                                                        false -> gsstream_rx_at(S)
                                                    end
                                                ),
                                                St1 = gs_put(
                                                    gs_rx_credit(
                                                        gsconn_with_buf_bytes(
                                                            case al_truthy(Credit) of
                                                                true -> gs_push(St0, acr_h2:acr_h2_frame_window_update(Sid, Un));
                                                                false -> St0
                                                            end,
                                                            Nbuf
                                                        ),
                                                        Dlen
                                                    ),
                                                    Sid,
                                                    S1
                                                ),
                                                case al_truthy(Es) of
                                                    true -> gs_dispatch(St1, Sid, S1);
                                                    false -> St1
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

%% Maximum send window across active server streams (or -2^32 when none are open).
% local
% -spec gs_max_win(#{integer() => gsstream()}, list(integer()), integer()) -> integer().
gs_max_win(Ss, Ks, Best) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Best;
        false ->
            W = gsstream_send_win(maps:get(al_car(Ks), Ss, nil)),
            gs_max_win(
                Ss,
                al_cdr(Ks),
                case (W > Best) of
                    true -> W;
                    false -> Best
                end
            )
    end.

%% Add delta to every stream send window in one linear pass (overflow already checked against peak).
% local
% -spec gs_adjust_wins(#{integer() => gsstream()}, list(integer()), integer()) -> #{integer() => gsstream()}.
gs_adjust_wins(Ss, Ks, Delta) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Ss;
        false ->
            S = maps:get(al_car(Ks), Ss, nil),
            Nw = al_wrap((gsstream_send_win(S) + Delta)),
            gs_adjust_wins(al_put(Ss, al_car(Ks), gsstream_with_send_win(S, Nw)), al_cdr(Ks), Delta)
    end.

%% Apply peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning the first error code or 0.
% local
% !caps: !e
% -spec gs_settings_loop(gsconn(), string(), integer()) -> gsset().
gs_settings_loop(St, P, _Off) ->
    Ss = gsconn_streams(St),
    OldIw = gsconn_peer_init_win(St),
    Mw = case al_truthy(acr_grpc_codec:grpc_settings_has_iws_p(P, 0, al_len(P))) of
        true -> gs_max_win(Ss, maps:keys(Ss), -4294967296);
        false -> -4294967296
    end,
    Res = acr_grpc_codec:grpc_parse_settings(P, OldIw, Mw, gsconn_peer_max_frame(St), 0, nil),
    Err = acr_grpc_codec:grpcsettings_err(Res),
    case (not (Err =:= 0)) of
        true -> make_gsset(Err, St);
        false ->
            Enc0 = gsconn_enc(St),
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
                false -> gs_adjust_wins(Ss, maps:keys(Ss), Delta)
            end,
            make_gsset(
                0,
                gsconn_with_peer_max_frame(
                    gsconn_with_peer_init_win(gsconn_with_streams(gsconn_with_enc(St, Enc1), Ss1), Iw),
                    acr_grpc_codec:grpcsettings_mf(Res)
                )
            )
    end.

%% True for a stream ID that is still idle: every even ID (the server never pushes) and every odd ID
%% above the highest one the client opened (RFC 9113 Sections 5.1 and 5.1.1).
% local
% !caps: !e
% -spec gs_idle_sid_p(gsconn(), integer()) -> boolean().
gs_idle_sid_p(St, Sid) ->
    (((Sid band 1) =:= 0) orelse (Sid > gsconn_last_sid(St))).

%% Handle WINDOW_UPDATE for the connection or one stream, then send any DATA it unblocked.
% local
% !caps: (!io !actors !try !e)
% -spec gs_on_window_update(gsconn(), integer(), integer()) -> gsconn() | nil.
gs_on_window_update(St, Sid, Inc) ->
    Ss = gsconn_streams(St),
    case ((Inc =:= 0) andalso (Sid =:= 0)) of
        true -> gs_fatal(St, 1, "zero connection WINDOW_UPDATE");
        false -> case ((Inc =:= 0) andalso (not maps:is_key(Sid, Ss)) andalso al_truthy(gs_idle_sid_p(St, Sid))) of
            true -> gs_fatal(St, 1, "WINDOW_UPDATE on idle stream");
            false -> case (Inc =:= 0) of
                true -> gs_reset_checked(St, Sid, 1);
                false -> case (Sid =:= 0) of
                    true -> Nw = al_wrap((gsconn_conn_send_win(St) + Inc)),
                    case (Nw > 2147483647) of
                        true -> gs_fatal(St, 3, "connection window overflow");
                        false -> gs_drain(gsconn_with_conn_send_win(St, Nw))
                    end;
                    false -> case maps:is_key(Sid, Ss) of
                        true -> Nw_1 = al_wrap((gsstream_send_win(maps:get(Sid, Ss, nil)) + Inc)),
                        case (Nw_1 > 2147483647) of
                            true -> gs_reset_checked(St, Sid, 3);
                            false -> gs_drain(gs_put(St, Sid, gsstream_with_send_win(maps:get(Sid, Ss, nil), Nw_1)))
                        end;
                        false -> case al_truthy(gs_idle_sid_p(St, Sid)) of
                            true -> gs_fatal(St, 1, "WINDOW_UPDATE on idle stream");
                            false -> St
                        end
                    end
                end
            end
        end
    end.

%% Dispatch one validated frame by type; nil means the connection was torn down.
% local
% !caps: (!io !actors !e !try)
% -spec gs_on_frame(gsconn(), acr_h2:h2frame(), integer()) -> gsconn() | nil.
gs_on_frame(St, Frame, AtNs) ->
    Ftype = acr_h2:h2frame_ftype(Frame),
    Flags = acr_h2:h2frame_flags(Frame),
    Sid = acr_h2:h2frame_stream_id(Frame),
    Payload = acr_h2:h2frame_payload(Frame),
    case (not (gsconn_cont_sid(St) =:= 0)) of
        true -> gs_on_continuation(St, Frame);
        false -> case ((not al_truthy(gsconn_got_settings(St))) andalso
            (not ((Ftype =:= 4) andalso ((Flags band 1) =:= 0)))) of
            true -> gs_fatal(St, 1, "first frame must be SETTINGS");
            false -> case (Ftype =:= 0) of
                true -> gs_on_data(St, Frame, AtNs);
                false -> case (Ftype =:= 1) of
                    true -> gs_on_headers(St, Frame, AtNs);
                    false -> case (Ftype =:= 3) of
                        true -> case ((not maps:is_key(Sid, gsconn_streams(St))) andalso al_truthy(gs_idle_sid_p(St, Sid))) of
                            true -> gs_fatal(St, 1, "RST_STREAM on idle stream");
                            false ->
                                Fl = acr_grpc_codec:gs_flood_reset(gsconn_flood(St)),
                                case (Fl =:= nil orelse Fl =:= []) of
                                    true -> gs_fatal(St, 11, "rapid reset flood");
                                    false -> gs_drop(gsconn_with_flood(St, Fl), Sid)
                                end
                        end;
                        false -> case (Ftype =:= 4) of
                            true -> case (not ((Flags band 1) =:= 0)) of
                                true -> St;
                                false ->
                                    Fl_1 = acr_grpc_codec:gs_flood_ctl(gsconn_flood(St)),
                                    case (Fl_1 =:= nil orelse Fl_1 =:= []) of
                                        true -> gs_fatal(St, 11, "control frame flood");
                                        false ->
                                            R = gs_settings_loop(
                                                gsconn_with_flood(
                                                    case al_truthy(gsconn_got_settings(St)) of
                                                        true -> St;
                                                        false -> gs_bump(gsconn_with_got_settings(St, true))
                                                    end,
                                                    Fl_1
                                                ),
                                                Payload,
                                                0
                                            ),
                                            case (gsset_err(R) =:= 0) of
                                                true -> gs_drain(gs_push(gsset_st(R), acr_h2:acr_h2_frame_settings_ack()));
                                                false -> gs_fatal(St, gsset_err(R), "invalid SETTINGS")
                                            end
                                    end
                            end;
                            false -> case (Ftype =:= 5) of
                                true -> gs_fatal(St, 1, "PUSH_PROMISE from client");
                                false -> case (Ftype =:= 6) of
                                    true -> case (not ((Flags band 1) =:= 0)) of
                                        true -> St;
                                        false ->
                                            Fl_2 = acr_grpc_codec:gs_flood_ctl(gsconn_flood(St)),
                                            case (Fl_2 =:= nil orelse Fl_2 =:= []) of
                                                true -> gs_fatal(St, 11, "control frame flood");
                                                false -> gs_push(gsconn_with_flood(St, Fl_2), acr_h2:acr_h2_frame_ping(Payload, true))
                                            end
                                    end;
                                    false -> case (Ftype =:= 7) of
                                        true -> gsconn_with_goaway_in(St, true);
                                        false -> case (Ftype =:= 8) of
                                            true -> gs_on_window_update(St, Sid, (acr_grpc_codec:rd_u32(Payload, 0) band 2147483647));
                                            false -> case (Ftype =:= 9) of
                                                true -> gs_fatal(St, 1, "unexpected CONTINUATION");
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

%% Cancel every live handler watcher and release every waiting emit.
% local
% !caps: (!actors !e)
% -spec gs_cancel_all(gsconn(), list(integer())) -> boolean().
gs_cancel_all(St, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            gs_drop(St, al_car(Ks)),
            gs_cancel_all(St, al_cdr(Ks))
    end.

%% Reset the wire batch after a successful write without copying an already-empty state.
% local
% !caps: !e
% -spec gs_clear_out(gsconn()) -> gsconn().
gs_clear_out(St) ->
    case al_null(gsconn_wbuf(St)) of
        true -> St;
        false -> gsconn_with_wbytes(gsconn_with_wbuf(St, nil), 0)
    end.

%% Flush the output buffer under budget ms (at least 1).
% local
% !caps: (!io !actors !try !e)
% -spec gs_write_out_ms(gsconn(), integer()) -> boolean().
gs_write_out_ms(St, Ms) ->
    Wb = gsconn_wbuf(St),
    case (Wb =:= nil orelse Wb =:= []) of
        true -> true;
        false ->
            acr_grpc_stream:gs_write_loop_impl(
                gsconn_tr(St),
                bytes_concat(lists:reverse(Wb)),
                0,
                case (Ms < 1) of
                    true -> 1;
                    false -> Ms
                end
            )
    end.

%% Try to deliver already queued frames on input failure without holding teardown behind a slow peer.
% local
% !caps: (!io !actors !try !e)
% -spec gs_input_closed(gsconn()) -> gsconn() | nil.
gs_input_closed(St) ->
    gs_write_out_ms(St, 1000),
    gs_shutdown(St),
    nil.

%% Flush the output buffer: bounded by the preface deadline until SETTINGS arrived, then 10 s per chunk.
% local
% !caps: (!io !actors !try !e)
% -spec gs_write_out(gsconn()) -> boolean().
gs_write_out(St) ->
    gs_write_out_ms(
        St,
        case al_truthy(gsconn_got_settings(St)) of
            true -> 10000;
            false -> acr_grpc_codec:ms_until(gsconn_preface_until(St), acr_net:acr_monotonic_ns())
        end
    ).

%% Tear the connection down: cancel handlers, stop idle watchers and close the transport exactly once.
% local
% !caps: (!io !actors !try !e)
% -spec gs_shutdown(gsconn()) -> boolean().
gs_shutdown(St) ->
    gs_cancel_all(St, maps:keys(gsconn_streams(St))),
    gs_stop_idle(gsconn_idle(St)),
    acr_grpc_tls:tr_close(gsconn_tr(St)).

%% Stop every idle pooled watcher.
% local
% !caps: !actors
% -spec gs_stop_idle(list(pid())) -> boolean().
gs_stop_idle(Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            (al_car(Ws) ! {gswatchcancel, 0}),
            gs_stop_idle(al_cdr(Ws))
    end.

%% Connection error: queue GOAWAY with code and detail, write it (1 s budget: the peer may be the
%% reason the connection is going away), and tear down (always nil).
% local
% !caps: (!io !actors !try !e)
% -spec gs_fatal(gsconn(), integer(), string()) -> gsconn() | nil.
gs_fatal(St, Code, Detail) ->
    St1 = gs_push(St, acr_h2:acr_h2_frame_goaway(gsconn_last_sid(St), Code, Detail)),
    gs_write_out_ms(St1, 1000),
    gs_shutdown(St1),
    nil.

%% Idle budget of a connection in nanoseconds.
% local
% !caps: !e
% -spec gs_idle_ns(gsconn()) -> integer().
gs_idle_ns(St) ->
    al_wrap((grpcserveropts_idle_ms(gsconn_opts(St)) * 1000000)).

%% True for a stream still waiting for its request (no END_STREAM yet, so no handler).
% local
% -spec gs_awaiting_p(gsstream()) -> boolean().
gs_awaiting_p(S) ->
    ((not al_truthy(gsstream_remote_closed(S))) andalso al_null(gsstream_watcher(S))).

%% True for an incomplete request that received no bytes for the idle budget.
% local
% -spec gs_stalled_p(gsstream(), integer(), integer()) -> boolean().
gs_stalled_p(S, Now, IdleNs) ->
    case al_truthy(gs_awaiting_p(S)) of
        true ->
            (al_wrap((gsstream_rx_at(S) + IdleNs)) =< Now);
        false -> nil
    end.

%% Expire all due RPCs and cancel stalled requests before processing another frame or handler output.
% local
% !caps: (!actors !e)
% -spec gs_expire_due(gsconn(), list(integer()), integer()) -> gsconn().
gs_expire_due(St, Keys, Now) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> St;
        false ->
            Sid = al_car(Keys),
            S = maps:get(Sid, gsconn_streams(St), nil),
            gs_expire_due(
                case al_truthy(gs_expired_p(S, Now)) of
                    true -> gs_expire(St, Sid, S);
                    false -> case al_truthy(gs_stalled_p(S, Now, gs_idle_ns(St))) of
                        true -> case al_truthy(gsstream_resp_started(S)) of
                            true -> gs_reset(St, Sid, 8);
                            false -> gs_reject(St, Sid, nil, 1, "request idle timeout")
                        end;
                        false -> St
                    end
                end,
                al_cdr(Keys),
                Now
            )
    end.

%% Recheck expiry after a blocking receive, before accepting new work for any stream.
% local
% !caps: (!io !actors !e)
% -spec gs_check_deadlines(gsconn()) -> gsconn().
gs_check_deadlines(St) ->
    gs_expire_due(St, maps:keys(gsconn_streams(St)), acr_net:acr_monotonic_ns()).

%% Bound the next blocking operation by the earliest RPC deadline or stalled-request cutoff.
% local
% -spec gs_next_deadline(#{integer() => gsstream()}, list(integer()), integer(), integer()) -> integer().
gs_next_deadline(Streams, Keys, Until, IdleNs) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Until;
        false ->
            S = maps:get(al_car(Keys), Streams, nil),
            D = gsstream_deadline(S),
            U1 = case (D > 0) of
                true -> acr_grpc_codec:imin(Until, D);
                false -> Until
            end,
            U2 = case al_truthy(gs_awaiting_p(S)) of
                true -> acr_grpc_codec:imin(U1, al_wrap((gsstream_rx_at(S) + IdleNs)));
                false -> U1
            end,
            gs_next_deadline(Streams, al_cdr(Keys), U2, IdleNs)
    end.

%% True when some stream's handler is still running: the connection then never counts as idle.
% local
% -spec gs_busy_p(#{integer() => gsstream()}, list(integer())) -> boolean().
gs_busy_p(Streams, Keys) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> nil;
        false -> case al_truthy(begin
            S = maps:get(al_car(Keys), Streams, nil),
            ((not al_null(gsstream_watcher(S))) andalso (not al_truthy(gsstream_finished(S))))
        end) of
            true -> true;
            false -> gs_busy_p(Streams, al_cdr(Keys))
        end
    end.

%% Retract a timed-out emit, leaving a later emit's waiter untouched.
% local
% !caps: (!actors !e)
% -spec gs_cancel_emit(gsconn(), integer(), integer()) -> gsconn().
gs_cancel_emit(St, Sid, Token) ->
    S = al_map_get_or(gsconn_streams(St), Sid, nil),
    case (S =:= nil orelse S =:= []) of
        true -> St;
        false ->
            W = gsstream_waiter(S),
            case ((not (W =:= nil orelse W =:= [])) andalso (al_cdr(W) =:= Token)) of
                true -> gs_reset(St, Sid, 8);
                false -> St
            end
    end.

%% Forget a watcher that exited, freeing its in-flight slot. A stream it was still running fails with UNKNOWN,
%% so a stream handed to a watcher that died first never waits for its deadline.
% local
% !caps: (!actors !e)
% -spec gs_watcher_down(gsconn(), pid()) -> gsconn().
gs_watcher_down(St, W) ->
    case (not maps:is_key(W, gsconn_watchers(St))) of
        true -> St;
        false ->
            Sid = maps:get(W, gsconn_watchers(St), nil),
            St1 = gsconn_with_idle(
                gsconn_with_watchers(St, maps:remove(W, gsconn_watchers(St))),
                gs_without(gsconn_idle(St), W, nil)
            ),
            S = al_map_get_or(gsconn_streams(St1), Sid, nil),
            case ((S =:= nil orelse S =:= []) orelse (not (gsstream_watcher(S) =:= W))) of
                true -> St1;
                false -> gs_on_finish(gs_detach(St1, Sid, W), Sid, 2, "handler crashed", "", nil, #{})
            end
    end.

%% ws without w.
% local
% -spec gs_without(list(pid()), pid(), list(pid())) -> list(pid()).
gs_without(Ws, W, Acc) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Ws) =:= W) of
            true -> gs_without(al_cdr(Ws), W, Acc);
            false -> gs_without(al_cdr(Ws), W, al_cons(al_car(Ws), Acc))
        end
    end.

%% Coalesce small writes across ready events in FIFO order, without waiting for more work. The
%% turn and byte caps bound control-frame delay; a full TLS plaintext record flushes immediately.
% local
% !caps: (!io !actors !e !try)
% -spec gs_loop(gsconn(), pid(), integer(), integer()) -> atom().
gs_loop(St, Reader, Seen, Turn) ->
    Now = acr_net:acr_monotonic_ns(),
    Init = (not al_truthy(gsconn_got_settings(St))),
    InCont = (not (gsconn_cont_sid(St) =:= 0)),
    ContUntil = case al_truthy(InCont) of
        true -> al_wrap((gsconn_cont_at(St) + 2000000000));
        false -> 0
    end,
    S0 = gs_expire_due(St, maps:keys(gsconn_streams(St)), Now),
    Sendable = gs_sendable_p(S0, maps:keys(gsconn_streams(S0))),
    S1 = case al_truthy(Sendable) of
        true -> gs_drain(S0);
        false -> S0
    end,
    Ss = gsconn_streams(S1),
    Keys = maps:keys(Ss),
    Busy = gs_busy_p(Ss, Keys),
    S = case (al_truthy(Busy) orelse (not (gsconn_activity(S1) =:= Seen))) of
        true -> gsconn_with_progress_at(S1, Now);
        false -> S1
    end,
    IdleNs = gs_idle_ns(S),
    IdleAt = al_wrap((gsconn_progress_at(S) + IdleNs)),
    BaseUntil = case al_truthy(Init) of
        true -> gsconn_preface_until(S);
        false -> IdleAt
    end,
    Batch = ((Turn > 0) andalso (gsconn_wbytes(S) > 0) andalso (gsconn_wbytes(S) < 16384)),
    Until = case (al_truthy(Batch) orelse (al_truthy(Sendable) andalso al_truthy(gs_sendable_p(S, Keys)))) of
        true -> Now;
        false ->
            gs_next_deadline(
                Ss,
                Keys,
                case al_truthy(InCont) of
                    true -> acr_grpc_codec:imin(BaseUntil, ContUntil);
                    false -> BaseUntil
                end,
                IdleNs
            )
    end,
    case (al_truthy(Init) andalso (Now >= gsconn_preface_until(S))) of
        true -> gs_shutdown(S),
        'preface-timeout';
        false -> case (al_truthy(InCont) andalso (Now >= ContUntil)) of
            true -> gs_fatal(S, 1, "header block timeout"),
            'header-timeout';
            false -> case ((not al_truthy(Init)) andalso (not al_truthy(Busy)) andalso (Now >= IdleAt)) of
                true -> gs_fatal(S, 0, "idle timeout"),
                'idle-timeout';
                false -> case ((not al_truthy(Batch)) andalso (not al_truthy(gs_write_out(S)))) of
                    true -> gs_shutdown(S),
                    'write-failed';
                    false -> S2 = case al_truthy(Batch) of
                        true -> S;
                        false -> gs_clear_out(S)
                    end,
                    R = receive
                        {gsinframe, Frame, AtNs} -> case al_truthy(acr_grpc_tls:grpc_send(Reader, {gsreadnext})) of
                            true -> gs_on_frame(gs_check_deadlines(S2), Frame, AtNs);
                            false -> gs_input_closed(S2)
                        end;
                        {gsinend, Code, Detail} -> case (Code =:= 0) of
                            true -> gs_input_closed(S2);
                            false -> gs_fatal(S2, Code, Detail)
                        end;
                        [down, P, _] when (P =:= Reader) -> gs_input_closed(S2);
                        [down, P_1, _] -> gs_watcher_down(S2, P_1);
                        {gsemit, Sid, Data, ReplyTo, Token} -> gs_on_emit(gs_check_deadlines(S2), Sid, Data, ReplyTo, Token);
                        {gsemitcancel, Sid_1, Token_1} -> gs_cancel_emit(S2, Sid_1, Token_1);
                        {gspull, Sid_2, ReplyTo_1, Token_2} -> gs_on_pull(gs_check_deadlines(S2), Sid_2, ReplyTo_1, Token_2);
                        {gspullcancel, Sid_3, Token_3} -> gs_cancel_pull(S2, Sid_3, Token_3);
                        {gsfinish, Sid_4, Status, Message, Payload, Unary, Md} -> gs_on_finish(
                            gs_finished_by(gs_check_deadlines(S2), Sid_4),
                            Sid_4,
                            Status,
                            Message,
                            Payload,
                            Unary,
                            Md
                        );
                        {gswatchidle, W} -> gs_watcher_idle(S2, W);
                        {gsstop} -> gs_fatal(S2, 0, "server shutdown")
                    after acr_grpc_codec:ms_until(Until, acr_net:acr_monotonic_ns()) ->
                        case (not al_truthy(Batch)) of
                            true -> S2;
                            false -> case al_truthy(gs_write_out(S2)) of
                                true -> gs_clear_out(S2);
                                false -> gs_shutdown(S2),
                                nil
                            end
                        end
                    end,
                    case (R =:= nil orelse R =:= []) of
                        true -> closed;
                        false -> case (al_truthy(gsconn_goaway_in(R)) andalso (al_len(gsconn_streams(R)) =:= 0)) of
                            true -> gs_write_out_ms(R, 1000),
                            gs_shutdown(R),
                            goaway;
                            false -> gs_loop(
                                R,
                                Reader,
                                gsconn_activity(S),
                                case al_truthy(Batch) of
                                    true -> al_wrap((Turn - 1));
                                    false -> 8
                                end
                            )
                        end
                    end
                end
            end
        end
    end.

%% Run one server connection: spawn its frame reader, send SETTINGS and the connection window
%% increment, then enter the coordinator loop.
% local
% !caps: (!io !actors !e !try)
% -spec gs_conn_run(acr_h2:h2transport(), gsdisp(), #{string() => integer()}, grpcserveropts(), string()) -> atom().
gs_conn_run(Tr, Dispatch, Paths, Opts, PeerCert) ->
    Me = self(),
    Now = acr_net:acr_monotonic_ns(),
    Until = al_wrap((Now + 2000000000)),
    Reader = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Me),
    acr_grpc_tls:tr_watch(Tr),
    gs_reader_preface(Tr, "", Me) end, nil) end),
    Init = (acr_h2:acr_h2_frame_settings([al_cons(3, grpcserveropts_max_streams(Opts)), al_cons(4, gs_stream_window()), al_cons(6, 65536)]) ++ acr_h2:acr_h2_frame_window_update(0, al_wrap((gs_conn_window() - 65535)))),
    St = make_gsconn(
        Tr,
        acr_h2:acr_h2_hpack_new(4096),
        acr_h2:acr_h2_hpack_new(4096),
        #{},
        0,
        0,
        nil,
        nil,
        gs_conn_window(),
        0,
        65535,
        65535,
        16384,
        nil,
        nil,
        [Init],
        al_len(Init),
        Dispatch,
        Paths,
        Opts,
        PeerCert,
        Until,
        0,
        Now,
        0,
        0,
        0,
        #{},
        nil,
        acr_grpc_codec:gs_flood_new()
    ),
    erlang:monitor(process, Reader),
    gs_loop(St, Reader, 0, 0).

make_gsmgr(RoutesDispatch, RoutesPaths, Opts, Conns, Loops) -> #gsmgr{routes_dispatch = RoutesDispatch, routes_paths = RoutesPaths, opts = Opts, conns = Conns, loops = Loops}.
gsmgr_p(X) -> is_record(X, gsmgr).
gsmgr_routes_dispatch(#gsmgr{routes_dispatch = Val}) -> Val.
gsmgr_with_routes_dispatch(Rec, Val) -> Rec#gsmgr{routes_dispatch = Val}.
gsmgr_routes_paths(#gsmgr{routes_paths = Val}) -> Val.
gsmgr_with_routes_paths(Rec, Val) -> Rec#gsmgr{routes_paths = Val}.
gsmgr_opts(#gsmgr{opts = Val}) -> Val.
gsmgr_with_opts(Rec, Val) -> Rec#gsmgr{opts = Val}.
gsmgr_conns(#gsmgr{conns = Val}) -> Val.
gsmgr_with_conns(Rec, Val) -> Rec#gsmgr{conns = Val}.
gsmgr_loops(#gsmgr{loops = Val}) -> Val.
gsmgr_with_loops(Rec, Val) -> Rec#gsmgr{loops = Val}.

%% Live connections per server.
% local
% -spec gs_conn_cap() -> integer().
gs_conn_cap() ->
    256.

%% Ask every connection coordinator to stop.
% local
% !caps: (!actors !try)
% -spec gs_stop_conns(list(pid())) -> boolean().
gs_stop_conns(Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            case al_truthy(acr_grpc_tls:grpc_send(al_car(Ks), {gsstop})) of
                true -> nil;
                false -> acr_supervisor:exit_actor(al_car(Ks), kill)
            end,
            gs_stop_conns(al_cdr(Ks))
    end.

%% Forget a coordinator that went down; one that did not exit normally may not have closed its
%% transport, so a helper actor closes it (without blocking the manager on an unresponsive transport).
% local
% !caps: (!io !actors !try)
% -spec gs_conn_down(gsconns(), pid(), atom()) -> gsconns().
gs_conn_down(Conns, P, Reason) ->
    case (not maps:is_key(P, Conns)) of
        true -> Conns;
        false ->
            Tr = maps:get(P, Conns, nil),
            case (Reason =:= normal) of
                true -> nil;
                false -> spawn(fun() -> al_apply(fun() -> acr_grpc_tls:tr_close(Tr) end, nil) end)
            end,
            maps:remove(P, Conns)
    end.

%% Drain after stop: refuse late-accepted transports and wait (bounded by deadline-ns) until every
%% acceptor loop reported done and every connection is down.
% local
% !caps: (!io !actors !try !e)
% -spec gs_mgr_drain(gsmgr(), integer()) -> boolean().
gs_mgr_drain(M, DeadlineNs) ->
    Left = al_wrap(al_div(al_wrap((DeadlineNs - acr_net:acr_monotonic_ns())), 1000000)),
    Done = ((al_len(gsmgr_conns(M)) =:= 0) andalso (gsmgr_loops(M) =< 0)),
    case (al_truthy(Done) orelse (Left =< 0)) of
        true -> Done;
        false ->
            receive
                _ -> acr_grpc_tls:grpc_send(acceptor, acr_grpc_stream:gsacceptacked(deadline, nil)),
                gs_mgr_drain(M, DeadlineNs);
                _ -> gs_mgr_drain(gsmgr_with_loops(M, al_wrap((gsmgr_loops(M) - 1))), DeadlineNs);
                [down, P, Reason] -> gs_mgr_drain(gsmgr_with_conns(M, gs_conn_down(gsmgr_conns(M), P, Reason)), DeadlineNs)
            after Left ->
                gs_mgr_drain(M, DeadlineNs)
            end
    end.

%% Admit one handed-off transport: spawn and monitor its coordinator unless the server is at its
%% connection cap or the offer already expired; the acceptor closes the transport when not owned.
% local
% !caps: (!io !actors !e !try)
% -spec gs_mgr_admit(gsmgr(), acr_h2:h2transport(), string(), pid(), integer()) -> gsmgr().
gs_mgr_admit(M, Tr, Pc, Acceptor, Deadline) ->
    case ((not (acr_net:acr_monotonic_ns() < Deadline)) orelse (al_len(gsmgr_conns(M)) >= gs_conn_cap())) of
        true -> acr_grpc_tls:grpc_send(Acceptor, acr_grpc_stream:gsacceptacked(Deadline, nil)),
        M;
        false -> Dispatch = gsmgr_routes_dispatch(M),
        Paths = gsmgr_routes_paths(M),
        Opts = gsmgr_opts(M),
        C = spawn(fun() -> al_apply(fun() -> gs_conn_run(Tr, Dispatch, Paths, Opts, Pc) end, nil) end),
        erlang:monitor(process, C),
        case al_truthy(acr_grpc_tls:grpc_send(Acceptor, acr_grpc_stream:gsacceptacked(Deadline, true))) of
            true -> nil;
            false -> case al_truthy(acr_grpc_tls:grpc_send(C, {gsstop})) of
                true -> nil;
                false -> acr_supervisor:exit_actor(C, kill)
            end
        end,
        gsmgr_with_conns(M, al_put(gsmgr_conns(M), C, Tr))
    end.

%% Manager loop: spawns and monitors one coordinator per accepted transport and stops them all on
%% GsMgrStop, replying once draining completes.
% local
% !caps: (!io !actors !e !try)
% -spec gs_mgr_loop(gsmgr()) -> atom().
gs_mgr_loop(M) ->
    receive
        _ -> gs_mgr_loop(gs_mgr_admit(M, tr, pc, acceptor, deadline));
        _ -> gs_mgr_loop(gsmgr_with_loops(M, al_wrap((gsmgr_loops(M) - 1))));
        [down, P, Reason] -> gs_mgr_loop(gsmgr_with_conns(M, gs_conn_down(gsmgr_conns(M), P, Reason)));
        _ -> gs_stop_conns(maps:keys(gsmgr_conns(M))),
        Ok = gs_mgr_drain(
            M,
            al_wrap((acr_net:acr_monotonic_ns() + al_wrap((al_wrap((grpcserveropts_handshake_ms(gsmgr_opts(M)) + 3000)) * 1000000))))
        ),
        acr_grpc_tls:grpc_send('reply-to', acr_grpc_stream:gsmgrstopped(Ok)),
        stopped
    end.

%% Spawn the server manager actor expecting loops acceptor-loop done reports.
% local
% !caps: (!io !actors !e !try)
% -spec gs_spawn_mgr(gsdisp(), #{string() => integer()}, grpcserveropts(), integer()) -> pid().
gs_spawn_mgr(Dispatch, Paths, Opts, Loops) ->
    spawn(fun() -> al_apply(fun() -> gs_mgr_loop(make_gsmgr(Dispatch, Paths, Opts, #{}, Loops)) end, nil) end).

%% Bind port (0 picks an ephemeral one) and run an h2c server over a dispatch source; nil when the
%% port cannot be bound.
% local
% !caps: (!io !actors !e !try)
% -spec gs_start_h2c(integer(), gsdisp(), #{string() => integer()}, grpcserveropts()) -> grpcserver() | nil.
gs_start_h2c(Port, Disp, Paths, Opts) ->
    Lr = acr_net:acr_tcp_listen_opt(Port),
    case (Lr =:= nil orelse Lr =:= []) of
        true -> nil;
        false ->
            Lfd = al_car(Lr),
            Mgr = gs_spawn_mgr(Disp, Paths, gs_norm_opts(Opts), 1),
            spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Mgr),
    acr_grpc_stream:gs_tcp_accept_loop(Lfd, Mgr) end, nil) end),
            make_grpcserver(Lfd, al_cdr(Lr), Mgr)
    end.

%% Start a cleartext h2c gRPC server dispatching through a statically effect-checked thunk: paths
%% names every method the server answers (anything else is UNIMPLEMENTED) and dispatch starts the
%% method at path in its handler actor. No dynamic dispatch, whatever capabilities the handlers use.
% !caps: (!io !actors !e !try)
% -spec grpc_server_start_dispatch_opts(integer(), gsdispatchof(), #{string() => boolean()}, grpcserveropts()) -> grpcserver() | nil.
grpc_server_start_dispatch_opts(Port, Dispatch, Paths, Opts) ->
    gs_start_h2c(Port, make_gsdisp(Dispatch, grpc_new_routes(), nil), bool_paths_to_modes(Paths), Opts).

%% Start a cleartext h2c gRPC server on port (0 picks an ephemeral port) with explicit bounds.
% !caps: (!io !actors !e !try)
% -spec grpc_server_start_opts(integer(), grpcroutesof(), grpcserveropts()) -> grpcserver() | nil.
grpc_server_start_opts(Port, Routes, Opts) ->
    gs_start_h2c(Port, make_gsdisp(fun gs_no_dispatch/5, Routes, true), route_paths(Routes), Opts).

%% Start a cleartext h2c gRPC server with default bounds.
% !caps: (!io !actors !e !try)
% -spec grpc_server_start(integer(), grpcroutesof()) -> grpcserver() | nil.
grpc_server_start(Port, Routes) ->
    grpc_server_start_opts(Port, Routes, grpc_default_server_opts()).

%% Bind port and run a TLS 1.3 ALPN h2 server over a dispatch source: the options are parsed once and
%% one accept loop hands every socket to its own handshake actor. nil on invalid options or bind failure.
% local
% !caps: (!io !fs-ro !actors !e !try)
% -spec gs_start_tls(integer(), gsdisp(), #{string() => integer()}, string(), string(), #{atom() => string()}, grpcserveropts()) -> grpcserver() | nil.
gs_start_tls(Port, Disp, Paths, CertDer, Key, Topts, Opts) ->
    O = gs_norm_opts(Opts),
    Tmo = acr_grpc_stream:gs_hs_ms_impl(Topts, grpcserveropts_handshake_ms(O)),
    Cfg = case (al_truthy(acr_grpc_stream:tls_opts_ok_impl(Key, CertDer, Topts)) andalso (Tmo > 0)) of
        true ->
            R = al_try(fun() -> acr_tls:acr_tls_server_cfg_opts(CertDer, Key, al_put(Topts, alpn, "h2")) end),
            case ((is_tuple(R) andalso element(1, R) =:= al_vec) andalso (al_at(R, 0) =:= ok)) of
                true -> al_at(R, 1);
                false -> nil
            end;
        false -> nil
    end,
    case (Cfg =:= nil orelse Cfg =:= []) of
        true -> nil;
        false ->
            Lr = acr_net:acr_tcp_listen_opt(Port),
            case (Lr =:= nil orelse Lr =:= []) of
                true -> nil;
                false ->
                    Lfd = al_car(Lr),
                    Mgr = gs_spawn_mgr(Disp, Paths, O, 1),
                    spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Mgr),
    acr_grpc_stream:gs_tls_accept_loop(Lfd, Cfg, Tmo, Mgr, #{}) end, nil) end),
                    make_grpcserver(Lfd, al_cdr(Lr), Mgr)
            end
    end.

%% Start a TLS 1.3 ALPN h2 gRPC server dispatching through a statically effect-checked thunk: cert-der
%% and key (32-byte Ed25519 seed or P-256 scalar per 'key-kind) plus acr-tls-accept-opts options
%% ('cipher-pref, 'client-ca-pem, 'require-client-cert for mTLS, 'timeout-ms); ALPN is always "h2".
% !caps: (!io !fs-ro !actors !e !try)
% -spec grpc_server_start_dispatch_tls_opts(integer(), gsdispatchof(), #{string() => boolean()}, string(), string(), #{atom() => string()}, grpcserveropts()) -> grpcserver() | nil.
grpc_server_start_dispatch_tls_opts(Port, Dispatch, Paths, CertDer, Key, Topts, Opts) ->
    gs_start_tls(
        Port,
        make_gsdisp(Dispatch, grpc_new_routes(), nil),
        bool_paths_to_modes(Paths),
        CertDer,
        Key,
        Topts,
        Opts
    ).

%% Start a TLS 1.3 ALPN h2 gRPC server from a route table, with explicit bounds.
% !caps: (!io !fs-ro !actors !e !try)
% -spec grpc_server_start_tls_opts(integer(), grpcroutesof(), string(), string(), #{atom() => string()}, grpcserveropts()) -> grpcserver() | nil.
grpc_server_start_tls_opts(Port, Routes, CertDer, Key, Topts, Opts) ->
    gs_start_tls(
        Port,
        make_gsdisp(fun gs_no_dispatch/5, Routes, true),
        route_paths(Routes),
        CertDer,
        Key,
        Topts,
        Opts
    ).

%% Start a TLS 1.3 ALPN h2 gRPC server with default bounds.
% !caps: (!io !fs-ro !actors !e !try)
% -spec grpc_server_start_tls(integer(), grpcroutesof(), string(), string(), #{atom() => string()}) -> grpcserver() | nil.
grpc_server_start_tls(Port, Routes, CertDer, Key, Topts) ->
    grpc_server_start_tls_opts(Port, Routes, CertDer, Key, Topts, grpc_default_server_opts()).

%% Bound port of a running server.
% -spec grpc_server_port(grpcserver()) -> integer().
grpc_server_port(Srv) ->
    grpcserver_port(Srv).

%% Stop a server: close the listener, GOAWAY and close every connection, and wait until acceptors and
%% connections are gone; t on a timely shutdown. The caller's mailbox is left exactly as it was.
% !caps: (!io !actors)
% -spec grpc_server_stop(grpcserver()) -> boolean().
grpc_server_stop(Srv) ->
    Me = self(),
    Mgr = grpcserver_mgr(Srv),
    acr_net:acr_tcp_close(grpcserver_lfd(Srv)),
    erlang:monitor(process, Mgr),
    (Mgr ! acr_grpc_stream:gsmgrstop(Me)),
    receive
        _ -> receive
            [down, P, _] when (P =:= Mgr) -> true
        after 5000 ->
            nil
        end,
        ok;
        [down, P_1, _] when (P_1 =:= Mgr) -> nil
    after 30000 ->
        nil
    end.

%% Connect a cleartext h2c gRPC client to host:port; nil on failure.
% !caps: (!io !actors)
% -spec grpc_connect(string(), integer()) -> grpcclient() | nil.
grpc_connect(Host, Port) ->
    acr_grpc_stream:grpc_connect_impl(Host, Port).

%% Connect a gRPC client over TLS 1.3 offering only ALPN "h2".
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_connect_tls(string(), integer(), string(), #{atom() => string()}) -> grpcclient() | nil.
grpc_connect_tls(Host, Port, Sni, Opts) ->
    acr_grpc_stream:grpc_connect_tls_impl(Host, Port, Sni, Opts).

%% Execute a raw gRPC call under one deadline.
% !caps: (!io !actors)
% -spec grpc_call_raw(grpcclient(), string(), string(), #{string() => string()}, integer()) -> grpcstreamresponse().
grpc_call_raw(C, Path, Body, Md, TimeoutMs) ->
    acr_grpc_stream:grpc_call_raw_impl(grpcclient_h2(C), Path, Body, Md, TimeoutMs).

%% Perform a server-streaming call returning every response message.
% !caps: (!io !actors)
% -spec grpc_call_stream(grpcclient(), string(), string(), string(), #{string() => string()}, integer()) -> grpcstreamresponse().
grpc_call_stream(C, Service, Method, Req, Md, TimeoutMs) ->
    acr_grpc_stream:grpc_call_stream_impl(C, Service, Method, Req, Md, TimeoutMs).

%% Perform a unary call: a successful response must carry exactly one message.
% !caps: (!io !actors)
% -spec grpc_call(grpcclient(), string(), string(), string(), #{string() => string()}, integer()) -> grpcresponse().
grpc_call(C, Service, Method, Req, Md, TimeoutMs) ->
    acr_grpc_stream:grpc_call_impl(C, Service, Method, Req, Md, TimeoutMs).

%% Rotate the client's TLS sending keys; nil on h2c.
% !caps: !actors
% -spec grpc_rekey(grpcclient(), boolean()) -> boolean().
grpc_rekey(C, RequestPeer) ->
    acr_grpc_stream:grpc_rekey_impl(C, RequestPeer).

%% Close a client and confirm transport closure.
% !caps: (!io !actors)
% -spec grpc_close(grpcclient()) -> boolean().
grpc_close(C) ->
    acr_grpc_stream:grpc_close_impl(C).

%% Connect a cleartext h2c multiplexed streaming gRPC client.
% !caps: (!io !actors !try)
% -spec grpc_stream_connect(string(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect(Host, Port) ->
    acr_grpc_stream:grpc_stream_connect(Host, Port).

%% Connect a cleartext h2c multiplexed streaming gRPC client with explicit message size bounds.
% !caps: (!io !actors !try)
% -spec grpc_stream_connect_opts(string(), integer(), integer(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect_opts(Host, Port, MaxRecv, MaxSend) ->
    acr_grpc_stream:grpc_stream_connect_opts(Host, Port, MaxRecv, MaxSend).

%% Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_stream_connect_tls(string(), integer(), string(), #{atom() => string()}) -> grpcstreamconn() | nil.
grpc_stream_connect_tls(Host, Port, Sni, Opts) ->
    acr_grpc_stream:grpc_stream_connect_tls(Host, Port, Sni, Opts).

%% Connect a TLS 1.3 ALPN h2 multiplexed streaming gRPC client with explicit message size bounds.
% !caps: (!io !fs-ro !actors !try)
% -spec grpc_stream_connect_tls_opts(string(), integer(), string(), #{atom() => string()}, integer(), integer()) -> grpcstreamconn() | nil.
grpc_stream_connect_tls_opts(Host, Port, Sni, Opts, MaxRecv, MaxSend) ->
    acr_grpc_stream:grpc_stream_connect_tls_opts(Host, Port, Sni, Opts, MaxRecv, MaxSend).

%% Open a bidirectional streaming RPC on conn.
% !caps: (!io !actors)
% -spec grpc_open_bidi(grpcstreamconn(), string(), string(), #{string() => string()}, integer()) -> grpcclientstream() | nil.
grpc_open_bidi(Conn, Service, Method, Md, TimeoutMs) ->
    acr_grpc_stream:grpc_open_bidi(Conn, Service, Method, Md, TimeoutMs).

%% Open a client-streaming RPC on conn.
% !caps: (!io !actors)
% -spec grpc_open_client_stream(grpcstreamconn(), string(), string(), #{string() => string()}, integer()) -> grpcclientstream() | nil.
grpc_open_client_stream(Conn, Service, Method, Md, TimeoutMs) ->
    acr_grpc_stream:grpc_open_client_stream(Conn, Service, Method, Md, TimeoutMs).

%% Send one framed payload message on an open client/bidi stream.
% !caps: (!io !actors)
% -spec grpc_client_send(grpcclientstream(), string()) -> boolean().
grpc_client_send(Cs, Payload) ->
    acr_grpc_stream:grpc_client_send(Cs, Payload).

%% Half-close the client send side (END_STREAM) on an open client/bidi stream.
% !caps: (!io !actors)
% -spec grpc_client_close_send(grpcclientstream()) -> boolean().
grpc_client_close_send(Cs) ->
    acr_grpc_stream:grpc_client_close_send(Cs).

%% Receive the next framed server message (or EOF/error) on an open client/bidi stream.
% !caps: (!io !actors)
% -spec grpc_client_recv(grpcclientstream()) -> grpcrecvitem().
grpc_client_recv(Cs) ->
    acr_grpc_stream:grpc_client_recv(Cs).

%% Receive the next framed server message (or EOF/error) within timeout-ms.
% !caps: (!io !actors)
% -spec grpc_client_recv_timeout(grpcclientstream(), integer()) -> grpcrecvitem().
grpc_client_recv_timeout(Cs, TimeoutMs) ->
    acr_grpc_stream:grpc_client_recv_timeout(Cs, TimeoutMs).

%% Cancel an active client/bidi stream with HTTP/2 RST_STREAM(CANCEL).
% !caps: !actors
% -spec grpc_client_cancel(grpcclientstream()) -> boolean().
grpc_client_cancel(Cs) ->
    acr_grpc_stream:grpc_client_cancel(Cs).

%% Await stream completion and return final gRPC status, message, trailers, and any unread messages.
% !caps: (!io !actors)
% -spec grpc_client_finish(grpcclientstream()) -> grpcstreamresponse().
grpc_client_finish(Cs) ->
    acr_grpc_stream:grpc_client_finish(Cs).

%% Rotate TLS sending keys on a streaming client connection.
% !caps: !actors
% -spec grpc_stream_rekey(grpcstreamconn(), boolean()) -> boolean().
grpc_stream_rekey(Conn, RequestPeer) ->
    acr_grpc_stream:grpc_stream_rekey(Conn, RequestPeer).

%% Gracefully close a streaming client connection.
% !caps: (!io !actors !try)
% -spec grpc_stream_close(grpcstreamconn()) -> boolean().
grpc_stream_close(Conn) ->
    acr_grpc_stream:grpc_stream_close(Conn).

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

