% [Alien pure view (erlang) | 151 fns, 18 structs | 91 effectful]
% effects: spawn=11
-module(acr_h2).
-export([make_h2frame/4, h2frame_ftype/1, h2frame_flags/1, h2frame_stream_id/1, h2frame_payload/1, hpackctx_entries/1, hpackctx_size/1, hpackctx_max_size/1, acr_h2_preface/0, acr_h2_encode_frame/4, acr_h2_decode_frame/2, acr_h2_frame_settings/1, acr_h2_frame_settings_ack/0, acr_h2_frame_ping/2, acr_h2_frame_goaway/3, acr_h2_frame_rst_stream/2, acr_h2_frame_window_update/2, acr_h2_hpack_int_encode/3, acr_h2_huffman_encode/1, acr_h2_huffman_decode/1, acr_h2_hpack_new/1, acr_h2_hpack_set_max_size/2, acr_h2_hpack_set_proto_max/2, acr_h2_hpack_encode/3, acr_h2_max_header_list/0, acr_h2_hpack_int_decode/3, acr_h2_hpack_decode/2, acr_h2_tcp_transport/1, acr_h2_make_transport/3, acr_h2_response/3, acr_h2_req_method/1, acr_h2_req_path/1, acr_h2_req_scheme/1, acr_h2_req_authority/1, acr_h2_req_headers/1, acr_h2_req_body/1, acr_h2_resp_status/1, acr_h2_resp_headers/1, acr_h2_resp_body/1, acr_h2_req_trailers/1, acr_h2_default_max_body/0, acr_h2_max_conn_buffer/0, acr_h2_max_pending_ctl/0, acr_h2_max_ctl_frames/0, acr_h2_reader_window/0, acr_h2_serve_transport_opts/4, acr_h2_serve_transport/2, acr_h2_start_opts/4, acr_h2_start/2, acr_h2_serve/2, acr_h2_port/1, acr_h2_stop/1, acr_h2_connect_transport_opts/4, acr_h2_connect_transport/3, acr_h2_connect_opts/3, acr_h2_connect/2, acr_h2_request_async/5, acr_h2_request_async_within/6, acr_h2_await/2, acr_h2_request_timeout/6, acr_h2_request/5, acr_h2_reset_stream/3, acr_h2_cancel_stream/2, acr_h2_ping/3, acr_h2_close/1, al_toplevel/0]).
-export_type([h2reqmap/0, h2respmap/0]).

%% Per-stream client receive assembly state (clen is -1 when no content-length was received).
-record(h2clistream, {reply_to, method, status, headers, body_chunks, recv_bytes, clen, recv_win, recv_consumed, headers_done, interim}).

%% A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot.
-record(h2cliqueued, {sid, reply_to, method, path, headers, body}).

%% Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter.
-record(h2pingwait, {token, reply_to}).

%% Complete client coordinator state threaded through its actor loop; ctl-pending counts control
%% replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
%% and rd-consumed counts frames awaiting a reader credit refill.
-record(h2clistate, {writer, reader, authority, scheme, next_sid, last_sent, hpack, streams, queue, pings, ping_seq, cont_sid, cont_chunks, cont_es, conn_win, conn_consumed, peer_init_win, peer_max_frame, peer_hdr_tbl, peer_max_streams, got_settings, goaway_recvd, max_body, ctl_pending, ctl_recv, rd_consumed}).

%% Handle to a multiplexed HTTP/2 client connection.
-record(h2client, {coord, authority, scheme}).

%% Handle to an in-flight asynchronous HTTP/2 client stream.
-record(h2streamhandle, {stream_id, coord}).

%% Running multiplexed HTTP/2 server handle.
-record(h2server, {lfd, port, mgr}).

%% Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
%% may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
-record(h2wstate, {tr, hpack, conn_win, peer_init_win, max_frame, swins, pending, closed, srv_owner, cli_owner, out, rcache}).

%% Result of one round-robin pass draining pending outbound DATA frames.
-record(drainpassres, {ws, progressed}).

%% Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2).
%% -type h2transportcmd() :: {h2trread, pid(), integer(), integer()} | {h2trwrite, pid(), string(), integer()} | {h2trclose, pid()}.

%% Replies from a pluggable custom transport actor.
%% -type h2transportreply() :: {h2trreadres, pid(), string() | nil} | {h2trwriteres, pid(), integer() | nil} | {h2trcloseres, pid(), boolean()}.

%% Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2).
%% -type h2transport() :: {h2tcptransport, integer()} | {h2actortransport, pid(), pid()}.

%% Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln).
%% -type h2frame() :: acr_h2_hpack:h2frame().

%% RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln).
%% -type hpackctx() :: acr_h2_hpack:hpackctx().

%% Result of decoding and validating one RFC 9113 frame from a byte buffer.
%% -type h2framedecoderes() :: {h2frameok, h2frame(), string()} | {h2frameneedmore} | {h2frameerr, integer(), string()}.

%% Result of decoding an HPACK prefix-coded integer (value and next byte offset).
%% -type hpackintres() :: {hpackintok, integer(), integer()} | {hpackinterr, string()}.

%% Result of decoding an HPACK header block.
%% -type hpackdecoderes() :: {hpackok, list({string(), string()}), hpackctx()} | {hpackerr, string()}.

%% HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body.
-type h2reqmap() :: #{':authority' := string(), ':body' := string(), ':headers' := #{string() => string()}, ':method' := string(), ':path' := string(), ':scheme' := string(), ':trailers' := #{string() => string()}}.

%% HTTP/2 response record containing :status, :headers, :body.
-type h2respmap() :: #{':body' := string(), ':headers' := #{string() => string()}, ':status' := integer()}.

%% Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers.
%% -type h2result() :: {h2ok, integer(), #{string() => string()}, string(), integer(), #{string() => string()}} | {h2streamreset, integer(), integer()} | {h2goawayerr, integer(), integer(), string()} | {h2err, string()}.

%% Replies sent from the client coordinator actor to callers.
%% -type h2clientreply() :: {h2streamstarted, pid(), integer()} | {h2streamdone, pid(), integer(), h2result()} | {h2pingstarted, pid(), integer()} | {h2pingans, pid(), integer(), string() | nil} | {h2resetans, pid(), boolean()} | {h2closeans, pid(), boolean()}.

%% Commands, writer events, and incoming frame events handled by the client coordinator actor.
%% -type h2clientcmd() :: {h2clireq, pid(), string(), string(), #{string() => string()}, string()} | {h2cliping, pid(), string()} | {h2clipingcancel, integer()} | {h2clireset, pid(), integer(), integer()} | {h2clicancel, integer()} | {h2cliclose, pid()} | {h2cliwriterev, integer(), integer()} | {h2clictlack} | {h2cliinframe, h2frame()} | {h2cliinerr, integer(), string()} | {h2cliineof}.

% module acr_h2

%% Build a decoded frame record from its type, flags, stream ID and payload.
% -spec make_h2frame(integer(), integer(), integer(), string()) -> h2frame().
make_h2frame(Ftype, Flags, StreamId, Payload) ->
    acr_h2_hpack:make_h2frame(Ftype, Flags, StreamId, Payload).

%% Frame type byte of a decoded frame.
% -spec h2frame_ftype(h2frame()) -> integer().
h2frame_ftype(F) ->
    acr_h2_hpack:h2frame_ftype(F).

%% Flags byte of a decoded frame.
% -spec h2frame_flags(h2frame()) -> integer().
h2frame_flags(F) ->
    acr_h2_hpack:h2frame_flags(F).

%% 31-bit stream identifier of a decoded frame.
% -spec h2frame_stream_id(h2frame()) -> integer().
h2frame_stream_id(F) ->
    acr_h2_hpack:h2frame_stream_id(F).

%% Payload bytes of a decoded frame.
% -spec h2frame_payload(h2frame()) -> string().
h2frame_payload(F) ->
    acr_h2_hpack:h2frame_payload(F).

%% Dynamic table entries of an HPACK context, newest first.
% -spec hpackctx_entries(hpackctx()) -> list({string(), string()}).
hpackctx_entries(C) ->
    acr_h2_hpack:hpackctx_entries(C).

%% Current RFC 7541 size of the dynamic table in bytes.
% -spec hpackctx_size(hpackctx()) -> integer().
hpackctx_size(C) ->
    acr_h2_hpack:hpackctx_size(C).

%% Active maximum dynamic table size in bytes.
% -spec hpackctx_max_size(hpackctx()) -> integer().
hpackctx_max_size(C) ->
    acr_h2_hpack:hpackctx_max_size(C).

make_h2clistream(ReplyTo, Method, Status, Headers, BodyChunks, RecvBytes, Clen, RecvWin, RecvConsumed, HeadersDone, Interim) -> #h2clistream{reply_to = ReplyTo, method = Method, status = Status, headers = Headers, body_chunks = BodyChunks, recv_bytes = RecvBytes, clen = Clen, recv_win = RecvWin, recv_consumed = RecvConsumed, headers_done = HeadersDone, interim = Interim}.
h2clistream_p(X) -> is_record(X, h2clistream).
h2clistream_reply_to(#h2clistream{reply_to = Val}) -> Val.
h2clistream_with_reply_to(Rec, Val) -> Rec#h2clistream{reply_to = Val}.
h2clistream_method(#h2clistream{method = Val}) -> Val.
h2clistream_with_method(Rec, Val) -> Rec#h2clistream{method = Val}.
h2clistream_status(#h2clistream{status = Val}) -> Val.
h2clistream_with_status(Rec, Val) -> Rec#h2clistream{status = Val}.
h2clistream_headers(#h2clistream{headers = Val}) -> Val.
h2clistream_with_headers(Rec, Val) -> Rec#h2clistream{headers = Val}.
h2clistream_body_chunks(#h2clistream{body_chunks = Val}) -> Val.
h2clistream_with_body_chunks(Rec, Val) -> Rec#h2clistream{body_chunks = Val}.
h2clistream_recv_bytes(#h2clistream{recv_bytes = Val}) -> Val.
h2clistream_with_recv_bytes(Rec, Val) -> Rec#h2clistream{recv_bytes = Val}.
h2clistream_clen(#h2clistream{clen = Val}) -> Val.
h2clistream_with_clen(Rec, Val) -> Rec#h2clistream{clen = Val}.
h2clistream_recv_win(#h2clistream{recv_win = Val}) -> Val.
h2clistream_with_recv_win(Rec, Val) -> Rec#h2clistream{recv_win = Val}.
h2clistream_recv_consumed(#h2clistream{recv_consumed = Val}) -> Val.
h2clistream_with_recv_consumed(Rec, Val) -> Rec#h2clistream{recv_consumed = Val}.
h2clistream_headers_done(#h2clistream{headers_done = Val}) -> Val.
h2clistream_with_headers_done(Rec, Val) -> Rec#h2clistream{headers_done = Val}.
h2clistream_interim(#h2clistream{interim = Val}) -> Val.
h2clistream_with_interim(Rec, Val) -> Rec#h2clistream{interim = Val}.

make_h2cliqueued(Sid, ReplyTo, Method, Path, Headers, Body) -> #h2cliqueued{sid = Sid, reply_to = ReplyTo, method = Method, path = Path, headers = Headers, body = Body}.
h2cliqueued_p(X) -> is_record(X, h2cliqueued).
h2cliqueued_sid(#h2cliqueued{sid = Val}) -> Val.
h2cliqueued_with_sid(Rec, Val) -> Rec#h2cliqueued{sid = Val}.
h2cliqueued_reply_to(#h2cliqueued{reply_to = Val}) -> Val.
h2cliqueued_with_reply_to(Rec, Val) -> Rec#h2cliqueued{reply_to = Val}.
h2cliqueued_method(#h2cliqueued{method = Val}) -> Val.
h2cliqueued_with_method(Rec, Val) -> Rec#h2cliqueued{method = Val}.
h2cliqueued_path(#h2cliqueued{path = Val}) -> Val.
h2cliqueued_with_path(Rec, Val) -> Rec#h2cliqueued{path = Val}.
h2cliqueued_headers(#h2cliqueued{headers = Val}) -> Val.
h2cliqueued_with_headers(Rec, Val) -> Rec#h2cliqueued{headers = Val}.
h2cliqueued_body(#h2cliqueued{body = Val}) -> Val.
h2cliqueued_with_body(Rec, Val) -> Rec#h2cliqueued{body = Val}.

make_h2pingwait(Token, ReplyTo) -> #h2pingwait{token = Token, reply_to = ReplyTo}.
h2pingwait_p(X) -> is_record(X, h2pingwait).
h2pingwait_token(#h2pingwait{token = Val}) -> Val.
h2pingwait_with_token(Rec, Val) -> Rec#h2pingwait{token = Val}.
h2pingwait_reply_to(#h2pingwait{reply_to = Val}) -> Val.
h2pingwait_with_reply_to(Rec, Val) -> Rec#h2pingwait{reply_to = Val}.

make_h2clistate(Writer, Reader, Authority, Scheme, NextSid, LastSent, Hpack, Streams, Queue, Pings, PingSeq, ContSid, ContChunks, ContEs, ConnWin, ConnConsumed, PeerInitWin, PeerMaxFrame, PeerHdrTbl, PeerMaxStreams, GotSettings, GoawayRecvd, MaxBody, CtlPending, CtlRecv, RdConsumed) -> #h2clistate{writer = Writer, reader = Reader, authority = Authority, scheme = Scheme, next_sid = NextSid, last_sent = LastSent, hpack = Hpack, streams = Streams, queue = Queue, pings = Pings, ping_seq = PingSeq, cont_sid = ContSid, cont_chunks = ContChunks, cont_es = ContEs, conn_win = ConnWin, conn_consumed = ConnConsumed, peer_init_win = PeerInitWin, peer_max_frame = PeerMaxFrame, peer_hdr_tbl = PeerHdrTbl, peer_max_streams = PeerMaxStreams, got_settings = GotSettings, goaway_recvd = GoawayRecvd, max_body = MaxBody, ctl_pending = CtlPending, ctl_recv = CtlRecv, rd_consumed = RdConsumed}.
h2clistate_p(X) -> is_record(X, h2clistate).
h2clistate_writer(#h2clistate{writer = Val}) -> Val.
h2clistate_with_writer(Rec, Val) -> Rec#h2clistate{writer = Val}.
h2clistate_reader(#h2clistate{reader = Val}) -> Val.
h2clistate_with_reader(Rec, Val) -> Rec#h2clistate{reader = Val}.
h2clistate_authority(#h2clistate{authority = Val}) -> Val.
h2clistate_with_authority(Rec, Val) -> Rec#h2clistate{authority = Val}.
h2clistate_scheme(#h2clistate{scheme = Val}) -> Val.
h2clistate_with_scheme(Rec, Val) -> Rec#h2clistate{scheme = Val}.
h2clistate_next_sid(#h2clistate{next_sid = Val}) -> Val.
h2clistate_with_next_sid(Rec, Val) -> Rec#h2clistate{next_sid = Val}.
h2clistate_last_sent(#h2clistate{last_sent = Val}) -> Val.
h2clistate_with_last_sent(Rec, Val) -> Rec#h2clistate{last_sent = Val}.
h2clistate_hpack(#h2clistate{hpack = Val}) -> Val.
h2clistate_with_hpack(Rec, Val) -> Rec#h2clistate{hpack = Val}.
h2clistate_streams(#h2clistate{streams = Val}) -> Val.
h2clistate_with_streams(Rec, Val) -> Rec#h2clistate{streams = Val}.
h2clistate_queue(#h2clistate{queue = Val}) -> Val.
h2clistate_with_queue(Rec, Val) -> Rec#h2clistate{queue = Val}.
h2clistate_pings(#h2clistate{pings = Val}) -> Val.
h2clistate_with_pings(Rec, Val) -> Rec#h2clistate{pings = Val}.
h2clistate_ping_seq(#h2clistate{ping_seq = Val}) -> Val.
h2clistate_with_ping_seq(Rec, Val) -> Rec#h2clistate{ping_seq = Val}.
h2clistate_cont_sid(#h2clistate{cont_sid = Val}) -> Val.
h2clistate_with_cont_sid(Rec, Val) -> Rec#h2clistate{cont_sid = Val}.
h2clistate_cont_chunks(#h2clistate{cont_chunks = Val}) -> Val.
h2clistate_with_cont_chunks(Rec, Val) -> Rec#h2clistate{cont_chunks = Val}.
h2clistate_cont_es(#h2clistate{cont_es = Val}) -> Val.
h2clistate_with_cont_es(Rec, Val) -> Rec#h2clistate{cont_es = Val}.
h2clistate_conn_win(#h2clistate{conn_win = Val}) -> Val.
h2clistate_with_conn_win(Rec, Val) -> Rec#h2clistate{conn_win = Val}.
h2clistate_conn_consumed(#h2clistate{conn_consumed = Val}) -> Val.
h2clistate_with_conn_consumed(Rec, Val) -> Rec#h2clistate{conn_consumed = Val}.
h2clistate_peer_init_win(#h2clistate{peer_init_win = Val}) -> Val.
h2clistate_with_peer_init_win(Rec, Val) -> Rec#h2clistate{peer_init_win = Val}.
h2clistate_peer_max_frame(#h2clistate{peer_max_frame = Val}) -> Val.
h2clistate_with_peer_max_frame(Rec, Val) -> Rec#h2clistate{peer_max_frame = Val}.
h2clistate_peer_hdr_tbl(#h2clistate{peer_hdr_tbl = Val}) -> Val.
h2clistate_with_peer_hdr_tbl(Rec, Val) -> Rec#h2clistate{peer_hdr_tbl = Val}.
h2clistate_peer_max_streams(#h2clistate{peer_max_streams = Val}) -> Val.
h2clistate_with_peer_max_streams(Rec, Val) -> Rec#h2clistate{peer_max_streams = Val}.
h2clistate_got_settings(#h2clistate{got_settings = Val}) -> Val.
h2clistate_with_got_settings(Rec, Val) -> Rec#h2clistate{got_settings = Val}.
h2clistate_goaway_recvd(#h2clistate{goaway_recvd = Val}) -> Val.
h2clistate_with_goaway_recvd(Rec, Val) -> Rec#h2clistate{goaway_recvd = Val}.
h2clistate_max_body(#h2clistate{max_body = Val}) -> Val.
h2clistate_with_max_body(Rec, Val) -> Rec#h2clistate{max_body = Val}.
h2clistate_ctl_pending(#h2clistate{ctl_pending = Val}) -> Val.
h2clistate_with_ctl_pending(Rec, Val) -> Rec#h2clistate{ctl_pending = Val}.
h2clistate_ctl_recv(#h2clistate{ctl_recv = Val}) -> Val.
h2clistate_with_ctl_recv(Rec, Val) -> Rec#h2clistate{ctl_recv = Val}.
h2clistate_rd_consumed(#h2clistate{rd_consumed = Val}) -> Val.
h2clistate_with_rd_consumed(Rec, Val) -> Rec#h2clistate{rd_consumed = Val}.

make_h2client(Coord, Authority, Scheme) -> #h2client{coord = Coord, authority = Authority, scheme = Scheme}.
h2client_p(X) -> is_record(X, h2client).
h2client_coord(#h2client{coord = Val}) -> Val.
h2client_with_coord(Rec, Val) -> Rec#h2client{coord = Val}.
h2client_authority(#h2client{authority = Val}) -> Val.
h2client_with_authority(Rec, Val) -> Rec#h2client{authority = Val}.
h2client_scheme(#h2client{scheme = Val}) -> Val.
h2client_with_scheme(Rec, Val) -> Rec#h2client{scheme = Val}.

make_h2streamhandle(StreamId, Coord) -> #h2streamhandle{stream_id = StreamId, coord = Coord}.
h2streamhandle_p(X) -> is_record(X, h2streamhandle).
h2streamhandle_stream_id(#h2streamhandle{stream_id = Val}) -> Val.
h2streamhandle_with_stream_id(Rec, Val) -> Rec#h2streamhandle{stream_id = Val}.
h2streamhandle_coord(#h2streamhandle{coord = Val}) -> Val.
h2streamhandle_with_coord(Rec, Val) -> Rec#h2streamhandle{coord = Val}.

make_h2server(Lfd, Port, Mgr) -> #h2server{lfd = Lfd, port = Port, mgr = Mgr}.
h2server_p(X) -> is_record(X, h2server).
h2server_lfd(#h2server{lfd = Val}) -> Val.
h2server_with_lfd(Rec, Val) -> Rec#h2server{lfd = Val}.
h2server_port(#h2server{port = Val}) -> Val.
h2server_with_port(Rec, Val) -> Rec#h2server{port = Val}.
h2server_mgr(#h2server{mgr = Val}) -> Val.
h2server_with_mgr(Rec, Val) -> Rec#h2server{mgr = Val}.

make_h2wstate(Tr, Hpack, ConnWin, PeerInitWin, MaxFrame, Swins, Pending, Closed, SrvOwner, CliOwner, Out, Rcache) -> #h2wstate{tr = Tr, hpack = Hpack, conn_win = ConnWin, peer_init_win = PeerInitWin, max_frame = MaxFrame, swins = Swins, pending = Pending, closed = Closed, srv_owner = SrvOwner, cli_owner = CliOwner, out = Out, rcache = Rcache}.
h2wstate_p(X) -> is_record(X, h2wstate).
h2wstate_tr(#h2wstate{tr = Val}) -> Val.
h2wstate_with_tr(Rec, Val) -> Rec#h2wstate{tr = Val}.
h2wstate_hpack(#h2wstate{hpack = Val}) -> Val.
h2wstate_with_hpack(Rec, Val) -> Rec#h2wstate{hpack = Val}.
h2wstate_conn_win(#h2wstate{conn_win = Val}) -> Val.
h2wstate_with_conn_win(Rec, Val) -> Rec#h2wstate{conn_win = Val}.
h2wstate_peer_init_win(#h2wstate{peer_init_win = Val}) -> Val.
h2wstate_with_peer_init_win(Rec, Val) -> Rec#h2wstate{peer_init_win = Val}.
h2wstate_max_frame(#h2wstate{max_frame = Val}) -> Val.
h2wstate_with_max_frame(Rec, Val) -> Rec#h2wstate{max_frame = Val}.
h2wstate_swins(#h2wstate{swins = Val}) -> Val.
h2wstate_with_swins(Rec, Val) -> Rec#h2wstate{swins = Val}.
h2wstate_pending(#h2wstate{pending = Val}) -> Val.
h2wstate_with_pending(Rec, Val) -> Rec#h2wstate{pending = Val}.
h2wstate_closed(#h2wstate{closed = Val}) -> Val.
h2wstate_with_closed(Rec, Val) -> Rec#h2wstate{closed = Val}.
h2wstate_srv_owner(#h2wstate{srv_owner = Val}) -> Val.
h2wstate_with_srv_owner(Rec, Val) -> Rec#h2wstate{srv_owner = Val}.
h2wstate_cli_owner(#h2wstate{cli_owner = Val}) -> Val.
h2wstate_with_cli_owner(Rec, Val) -> Rec#h2wstate{cli_owner = Val}.
h2wstate_out(#h2wstate{out = Val}) -> Val.
h2wstate_with_out(Rec, Val) -> Rec#h2wstate{out = Val}.
h2wstate_rcache(#h2wstate{rcache = Val}) -> Val.
h2wstate_with_rcache(Rec, Val) -> Rec#h2wstate{rcache = Val}.

make_drainpassres(Ws, Progressed) -> #drainpassres{ws = Ws, progressed = Progressed}.
drainpassres_p(X) -> is_record(X, drainpassres).
drainpassres_ws(#drainpassres{ws = Val}) -> Val.
drainpassres_with_ws(Rec, Val) -> Rec#drainpassres{ws = Val}.
drainpassres_progressed(#drainpassres{progressed = Val}) -> Val.
drainpassres_with_progressed(Rec, Val) -> Rec#drainpassres{progressed = Val}.

%% Return the 24-byte RFC 9113 client connection preface.
% -spec acr_h2_preface() -> string().
acr_h2_preface() ->
    acr_h2_hpack:acr_h2_preface().

%% Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
% -spec acr_h2_encode_frame(integer(), integer(), integer(), string()) -> string().
acr_h2_encode_frame(Ftype, Flags, StreamId, Payload) ->
    acr_h2_hpack:acr_h2_encode_frame(Ftype, Flags, StreamId, Payload).

%% Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size.
% -spec acr_h2_decode_frame(string(), integer()) -> h2framedecoderes().
acr_h2_decode_frame(Buf, MaxFrameSize) ->
    Blen = al_len(Buf),
    case (Blen < 9) of
        true -> {h2frameneedmore};
        false ->
            Plen = acr_h2_hpack:read_u24_be(Buf, 0),
            Ftype = al_at(Buf, 3),
            Flags = al_at(Buf, 4),
            Sid = acr_h2_hpack:read_u31_be(Buf, 5),
            case (Plen > MaxFrameSize) of
                true -> {h2frameerr, 6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE"};
                false -> case (Blen < al_wrap((9 + Plen))) of
                    true -> {h2frameneedmore};
                    false -> Payload = al_sub(Buf, 9, al_wrap((9 + Plen))),
                    Rest = case (Blen =:= al_wrap((9 + Plen))) of
                        true -> "";
                        false -> al_sub(Buf, al_wrap((9 + Plen)), Blen)
                    end,
                    Frame = make_h2frame(Ftype, Flags, Sid, Payload),
                    _XarT18Tmp933 = acr_h2_hpack:validate_h2_frame(Frame),
                    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                        true -> {h2frameok, Frame, Rest};
                        false ->
                            Verr = _XarT18Tmp933,
                            {h2frameerr, al_car(Verr), al_cdr(Verr)}
                    end
                end
            end
    end.

%% Build a SETTINGS frame from a list of (setting-id . value) pairs.
% -spec acr_h2_frame_settings(list({integer(), integer()})) -> string().
acr_h2_frame_settings(Pairs) ->
    acr_h2_hpack:acr_h2_frame_settings(Pairs).

%% Build an empty SETTINGS ACK frame.
% -spec acr_h2_frame_settings_ack() -> string().
acr_h2_frame_settings_ack() ->
    acr_h2_hpack:acr_h2_frame_settings_ack().

%% Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
% -spec acr_h2_frame_ping(string(), boolean()) -> string().
acr_h2_frame_ping(Opaque8, Ack) ->
    acr_h2_hpack:acr_h2_frame_ping(Opaque8, Ack).

%% Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
% -spec acr_h2_frame_goaway(integer(), integer(), string()) -> string().
acr_h2_frame_goaway(LastSid, ErrCode, Debug) ->
    acr_h2_hpack:acr_h2_frame_goaway(LastSid, ErrCode, Debug).

%% Build a RST_STREAM frame for stream-id with a 32-bit error code.
% -spec acr_h2_frame_rst_stream(integer(), integer()) -> string().
acr_h2_frame_rst_stream(Sid, ErrCode) ->
    acr_h2_hpack:acr_h2_frame_rst_stream(Sid, ErrCode).

%% Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
% -spec acr_h2_frame_window_update(integer(), integer()) -> string().
acr_h2_frame_window_update(Sid, Inc) ->
    acr_h2_hpack:acr_h2_frame_window_update(Sid, Inc).

%% Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
% -spec acr_h2_hpack_int_encode(integer(), integer(), integer()) -> string().
acr_h2_hpack_int_encode(Val, PrefixBits, N) ->
    acr_h2_hpack:acr_h2_hpack_int_encode(Val, PrefixBits, N).

%% Encode s using RFC 7541 Appendix B Huffman coding.
% -spec acr_h2_huffman_encode(string()) -> string().
acr_h2_huffman_encode(S) ->
    acr_h2_hpack:acr_h2_huffman_encode(S).

%% Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
% -spec acr_h2_huffman_decode(string()) -> string() | nil.
acr_h2_huffman_decode(S) ->
    acr_h2_hpack:acr_h2_huffman_decode(S).

%% Construct a fresh HPACK context with the given initial and protocol max dynamic table size.
% -spec acr_h2_hpack_new(integer()) -> hpackctx().
acr_h2_hpack_new(MaxTableSize) ->
    acr_h2_hpack:acr_h2_hpack_new(MaxTableSize).

%% Update the HPACK context's active max dynamic table size, evicting entries as needed.
% -spec acr_h2_hpack_set_max_size(hpackctx(), integer()) -> hpackctx().
acr_h2_hpack_set_max_size(Ctx, NewMax) ->
    acr_h2_hpack:acr_h2_hpack_set_max_size(Ctx, NewMax).

%% Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
%% queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
% -spec acr_h2_hpack_set_proto_max(hpackctx(), integer()) -> hpackctx().
acr_h2_hpack_set_proto_max(Ctx, ProtoMax) ->
    acr_h2_hpack:acr_h2_hpack_set_proto_max(Ctx, ProtoMax).

%% Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
% -spec acr_h2_hpack_encode(hpackctx(), list({string(), string()}), boolean()) -> {string(), hpackctx()}.
acr_h2_hpack_encode(Ctx, Headers, UseHuffman) ->
    acr_h2_hpack:acr_h2_hpack_encode(Ctx, Headers, UseHuffman).

%% Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
%% references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
%% repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
% -spec acr_h2_max_header_list() -> integer().
acr_h2_max_header_list() ->
    acr_h2_hpack:acr_h2_max_header_list().

%% Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos.
% -spec acr_h2_hpack_int_decode(string(), integer(), integer()) -> hpackintres().
acr_h2_hpack_int_decode(S, Pos, N) ->
    case acr_h2_hpack:hpack_int_decode(S, Pos, N) of
        _ -> {hpackintok, v, p};
        _ -> {hpackinterr, d};
        _ -> nil
    end.

%% Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr.
% -spec acr_h2_hpack_decode(hpackctx(), string()) -> hpackdecoderes().
acr_h2_hpack_decode(Ctx, Block) ->
    case acr_h2_hpack:hpack_decode_block(Ctx, Block) of
        _ -> {hpackok, hs, c};
        _ -> {hpackerr, d};
        _ -> nil
    end.

%% Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport.
% -spec acr_h2_tcp_transport(integer()) -> h2transport().
acr_h2_tcp_transport(Fd) ->
    {h2tcptransport, Fd}.

%% Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
%% so the underlying descriptor is closed exactly once.
%% The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
% local
% !caps: (!io !actors !e)
% -spec h2_closure_tr_loop(fun((integer(), integer()) -> string() | nil), fun((string(), integer()) -> integer() | nil), fun(() -> boolean()), boolean()) -> atom().
h2_closure_tr_loop(Rfn, Wfn, Cfn, OwnsClose) ->
    Tself = self(),
    receive
        {h2trread, ReplyTo, MaxBytes, TimeoutMs} -> (ReplyTo ! {h2trreadres, Tself, Rfn(MaxBytes, TimeoutMs)}),
        h2_closure_tr_loop(Rfn, Wfn, Cfn, OwnsClose);
        {h2trwrite, ReplyTo_1, Data, TimeoutMs_1} -> (ReplyTo_1 ! {h2trwriteres, Tself, Wfn(Data, TimeoutMs_1)}),
        h2_closure_tr_loop(Rfn, Wfn, Cfn, OwnsClose);
        {h2trclose, ReplyTo_2} -> (ReplyTo_2 ! {h2trcloseres, Tself, case al_truthy(OwnsClose) of
    true -> Cfn();
    false -> true
end}),
        closed
    end.

%% Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2).
% !caps: (!io !actors !e)
% -spec acr_h2_make_transport(fun((integer(), integer()) -> string() | nil), fun((string(), integer()) -> integer() | nil), fun(() -> boolean())) -> h2transport().
acr_h2_make_transport(Rfn, Wfn, Cfn) ->
    RActor = spawn(fun() -> al_apply(fun() -> h2_closure_tr_loop(Rfn, Wfn, Cfn, nil) end, nil) end),
    WActor = spawn(fun() -> al_apply(fun() -> h2_closure_tr_loop(Rfn, Wfn, Cfn, true) end, nil) end),
    {h2actortransport, RActor, WActor}.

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

%% Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums.
% local
% -spec h2_clamp_tmo(integer()) -> integer().
h2_clamp_tmo(Ms) ->
    case (Ms =< 0) of
        true -> 0;
        false -> case (Ms > 86400000) of
            true -> 86400000;
            false -> Ms
        end
    end.

%% Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors).
% local
% !caps: !actors
% -spec tr_await_write(pid(), integer(), integer()) -> integer() | nil.
tr_await_write(Writer, Slice, Rem) ->
    W = case (Rem =< 0) of
        true -> 0;
        false -> case (Rem < Slice) of
            true -> Rem;
            false -> Slice
        end
    end,
    Got = receive
        {h2trwriteres, From, Wrote} when (From =:= Writer) -> al_cons(true, Wrote)
    after W ->
        [nil]
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case (al_wrap((Rem - W)) =< 0) of
            true -> nil;
            false -> case al_truthy(a___acr_rt_pid_alive(Writer)) of
                true -> tr_await_write(
                    Writer,
                    case (Slice < 250) of
                        true -> al_wrap((Slice * 2));
                        false -> 500
                    end,
                    al_wrap((Rem - W))
                );
                false -> receive
                    {h2trwriteres, From_1, Wrote_1} when (From_1 =:= Writer) -> Wrote_1
                after 0 ->
                    nil
                end
            end
        end
    end.

%% Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections).
% local
% !caps: (!io !actors)
% -spec transport_read(h2transport(), integer(), integer()) -> string() | nil.
transport_read(Tr, MaxBytes, TimeoutMs) ->
    case Tr of
        {h2tcptransport, Fd} -> acr_net:acr_tcp_read_opt(Fd, MaxBytes, TimeoutMs);
        {h2actortransport, Reader, _Writer} -> case (not al_truthy(a___acr_rt_pid_alive(Reader))) of
            true -> nil;
            false ->
                (Reader ! {h2trread, self(), MaxBytes, TimeoutMs}),
                case (TimeoutMs < 0) of
                    true ->
                        receive
                            {h2trreadres, From, Data} when (From =:= Reader) -> Data;
                            [down, P, _] when (P =:= Reader) -> nil
                        end;
                    false ->
                        receive
                            {h2trreadres, From_1, Data_1} when (From_1 =:= Reader) -> Data_1;
                            [down, P_1, _] when (P_1 =:= Reader) -> nil
                        after al_wrap((h2_clamp_tmo(TimeoutMs) + 5000)) ->
                            nil
                        end
                end
        end;
        _ -> nil
    end.

%% Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader.
% local
% !caps: !actors
% -spec transport_watch(h2transport()) -> boolean().
transport_watch(Tr) ->
    case Tr of
        {h2actortransport, Reader, _Writer} -> erlang:monitor(process, Reader),
        true;
        _ -> nil
    end.

%% Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited.
% local
% !caps: (!io !actors)
% -spec transport_write(h2transport(), string(), integer()) -> integer() | nil.
transport_write(Tr, Data, TimeoutMs) ->
    case Tr of
        {h2tcptransport, Fd} -> acr_net:acr_tcp_write_opt(Fd, Data, TimeoutMs);
        {h2actortransport, _Reader, Writer} -> case (not al_truthy(a___acr_rt_pid_alive(Writer))) of
            true -> nil;
            false ->
                (Writer ! {h2trwrite, self(), Data, TimeoutMs}),
                tr_await_write(Writer, 25, al_wrap((h2_clamp_tmo(TimeoutMs) + 5000)))
        end;
        _ -> nil
    end.

%% Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls.
% local
% !caps: (!io !actors)
% -spec transport_close(h2transport(), integer()) -> boolean().
transport_close(Tr, TmoMs) ->
    case Tr of
        {h2tcptransport, Fd} -> acr_net:acr_tcp_close(Fd);
        {h2actortransport, Reader, Writer} -> Me = self(),
        Wait = case (TmoMs > 0) of
            true -> TmoMs;
            false -> 0
        end,
        erlang:monitor(process, Writer),
        (Writer ! {h2trclose, Me}),
        Ok = receive
            {h2trcloseres, From, Res} when (From =:= Writer) -> Res;
            [down, P, _] when (P =:= Writer) -> nil
        after Wait ->
            nil
        end,
        (Reader ! {h2trclose, Me}),
        Ok;
        _ -> nil
    end.

%% Write all bytes of data to tr, returning t on full write or nil on error/EOF.
% local
% !caps: (!io !actors)
% -spec transport_write_all(h2transport(), string(), integer()) -> boolean().
transport_write_all(Tr, Data, TimeoutMs) ->
    N = al_len(Data),
    case (N =:= 0) of
        true -> true;
        false ->
            _XarT18Tmp933 = transport_write(Tr, Data, TimeoutMs),
            case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                true -> nil;
                false ->
                    Wrote = _XarT18Tmp933,
                    case (Wrote =< 0) of
                        true -> nil;
                        false -> case (Wrote >= N) of
                            true -> true;
                            false -> transport_write_all(Tr, al_sub(Data, Wrote, N), TimeoutMs)
                        end
                    end
            end
    end.

%% Gather short transport reads without recopying the accumulated prefix or unread tail on every read.
% local
% !caps: (!io !actors)
% -spec transport_read_more(h2transport(), integer(), integer(), list(string())) -> h2exactres().
transport_read_more(Tr, Rem, TimeoutMs, Chunks) ->
    _XarT18Tmp933 = transport_read(Tr, acr_h2_hpack:fx_max(4096, Rem), TimeoutMs),
    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
        true -> h2exacteof();
        false ->
            Chunk = _XarT18Tmp933,
            N = al_len(Chunk),
            case (N =:= 0) of
                true -> h2exacteof();
                false -> case (N < Rem) of
                    true -> transport_read_more(Tr, al_wrap((Rem - N)), TimeoutMs, al_cons(Chunk, Chunks));
                    false -> Last = case (N =:= Rem) of
                        true -> Chunk;
                        false -> al_sub(Chunk, 0, Rem)
                    end,
                    h2exactok(
                        case (Chunks =:= nil orelse Chunks =:= []) of
                            true -> Last;
                            false -> bytes_concat(lists:reverse(al_cons(Last, Chunks)))
                        end,
                        case (N =:= Rem) of
                            true -> "";
                            false -> Chunk
                        end,
                        case (N =:= Rem) of
                            true -> 0;
                            false -> Rem
                        end
                    )
                end
            end
    end.

%% Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying.
% local
% !caps: (!io !actors)
% -spec transport_read_exact(h2transport(), string(), integer(), integer(), integer()) -> h2exactres().
transport_read_exact(Tr, Buf, Off, Need, TimeoutMs) ->
    Blen = al_len(Buf),
    Avail = al_wrap((Blen - Off)),
    case (Need =:= 0) of
        true -> h2exactok("", Buf, Off);
        false -> case (Avail =:= Need) of
            true -> h2exactok(
                case (Off =:= 0) of
                    true -> Buf;
                    false -> al_sub(Buf, Off, Blen)
                end,
                "",
                0
            );
            false -> case (Avail > Need) of
                true -> h2exactok(al_sub(Buf, Off, al_wrap((Off + Need))), Buf, al_wrap((Off + Need)));
                false -> transport_read_more(
                    Tr,
                    al_wrap((Need - Avail)),
                    TimeoutMs,
                    case (Avail =:= 0) of
                        true -> nil;
                        false ->
                            [
                                case (Off =:= 0) of
                                    true -> Buf;
                                    false -> al_sub(Buf, Off, Blen)
                                end
                            ]
                    end
                )
            end
        end
    end.

%% Build a typed HTTP/2 response record with :status, :headers, and :body.
% -spec acr_h2_response(integer(), #{string() => string()}, string()) -> h2respmap().
acr_h2_response(Status, Headers, Body) ->
    #{':status' => Status, ':headers' => Headers, ':body' => Body}.

%% Return the :method string from an HTTP/2 request record.
% -spec acr_h2_req_method(h2reqmap()) -> string().
acr_h2_req_method(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':method', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':method', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            M = _XarT18Tmp935,
            M;
        false -> erlang:error(match_failure)
    end.

%% Return the :path string from an HTTP/2 request record.
% -spec acr_h2_req_path(h2reqmap()) -> string().
acr_h2_req_path(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':path', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':path', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            P = _XarT18Tmp935,
            P;
        false -> erlang:error(match_failure)
    end.

%% Return the :scheme string from an HTTP/2 request record.
% -spec acr_h2_req_scheme(h2reqmap()) -> string().
acr_h2_req_scheme(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':scheme', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':scheme', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            S = _XarT18Tmp935,
            S;
        false -> erlang:error(match_failure)
    end.

%% Return the :authority string from an HTTP/2 request record.
% -spec acr_h2_req_authority(h2reqmap()) -> string().
acr_h2_req_authority(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':authority', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':authority', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            A = _XarT18Tmp935,
            A;
        false -> erlang:error(match_failure)
    end.

%% Return the :headers map from an HTTP/2 request record.
% -spec acr_h2_req_headers(h2reqmap()) -> #{string() => string()}.
acr_h2_req_headers(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':headers', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            H = _XarT18Tmp935,
            H;
        false -> erlang:error(match_failure)
    end.

%% Return the :body string from an HTTP/2 request record.
% -spec acr_h2_req_body(h2reqmap()) -> string().
acr_h2_req_body(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':body', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':body', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            B = _XarT18Tmp935,
            B;
        false -> erlang:error(match_failure)
    end.

%% Return the :status code from an HTTP/2 response record.
% -spec acr_h2_resp_status(h2respmap()) -> integer().
acr_h2_resp_status(Resp) ->
    _XarT18Tmp933 = Resp,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':status', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':status', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            S = _XarT18Tmp935,
            S;
        false -> erlang:error(match_failure)
    end.

%% Return the :headers map from an HTTP/2 response record.
% -spec acr_h2_resp_headers(h2respmap()) -> #{string() => string()}.
acr_h2_resp_headers(Resp) ->
    _XarT18Tmp933 = Resp,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':headers', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            H = _XarT18Tmp935,
            H;
        false -> erlang:error(match_failure)
    end.

%% Return the :body string from an HTTP/2 response record.
% -spec acr_h2_resp_body(h2respmap()) -> string().
acr_h2_resp_body(Resp) ->
    _XarT18Tmp933 = Resp,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':body', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':body', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            B = _XarT18Tmp935,
            B;
        false -> erlang:error(match_failure)
    end.

%% Return the request trailer fields (kept apart from :headers so trailers never override them).
% -spec acr_h2_req_trailers(h2reqmap()) -> #{string() => string()}.
acr_h2_req_trailers(Req) ->
    _XarT18Tmp933 = Req,
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':trailers', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':trailers', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp934) andalso al_truthy(_XarT18Tmp936)) of
        true ->
            Tr = _XarT18Tmp935,
            Tr;
        false -> erlang:error(match_failure)
    end.

%% Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body.
% local
% -spec make_req_map(string(), string(), string(), string(), #{string() => string()}, #{string() => string()}, string()) -> h2reqmap().
make_req_map(Method, Path, Scheme, Authority, Headers, Trailers, Body) ->
    #{':method' => Method, ':path' => Path, ':scheme' => Scheme, ':authority' => Authority, ':headers' => Headers, ':trailers' => Trailers, ':body' => Body}.

%% Return the default receive body bound (16 MiB) applied by servers and clients.
% -spec acr_h2_default_max_body() -> integer().
acr_h2_default_max_body() ->
    acr_h2_hpack:acr_h2_default_max_body().

%% Aggregate request-body bytes one connection may buffer across all of its streams before the server
%% withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
% -spec acr_h2_max_conn_buffer() -> integer().
acr_h2_max_conn_buffer() ->
    acr_h2_hpack:acr_h2_max_conn_buffer().

%% Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
%% has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
%% ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
% -spec acr_h2_max_pending_ctl() -> integer().
acr_h2_max_pending_ctl() ->
    acr_h2_hpack:acr_h2_max_pending_ctl().

%% PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
%% flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
% -spec acr_h2_max_ctl_frames() -> integer().
acr_h2_max_ctl_frames() ->
    acr_h2_hpack:acr_h2_max_ctl_frames().

%% Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
%% coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
% -spec acr_h2_reader_window() -> integer().
acr_h2_reader_window() ->
    acr_h2_hpack:acr_h2_reader_window().

%% Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame.
% local
% !caps: (!io !actors)
% -spec write_header_block(h2wstate(), integer(), string(), integer(), boolean(), boolean()) -> h2wstate().
write_header_block(Ws, Sid, Hblock, Off, EndStream, First) ->
    Hlen = al_len(Hblock),
    Take = acr_h2_hpack:fx_min(al_wrap((Hlen - Off)), h2wstate_max_frame(Ws)),
    IsLast = (al_wrap((Off + Take)) >= Hlen),
    FEs = case (al_truthy(First) andalso al_truthy(EndStream)) of
        true -> 1;
        false -> 0
    end,
    FEh = case al_truthy(IsLast) of
        true -> 4;
        false -> 0
    end,
    Seg = case ((Off =:= 0) andalso al_truthy(IsLast)) of
        true -> Hblock;
        false -> al_sub(Hblock, Off, al_wrap((Off + Take)))
    end,
    Ws1 = writer_write(
        Ws,
        acr_h2_encode_frame(
            case al_truthy(First) of
                true -> 1;
                false -> 9
            end,
            (FEs bor FEh),
            Sid,
            Seg
        )
    ),
    case (al_truthy(IsLast) orelse al_truthy(h2wstate_closed(Ws1))) of
        true -> Ws1;
        false -> write_header_block(Ws1, Sid, Hblock, al_wrap((Off + Take)), EndStream, nil)
    end.

%% Queue a coordinator event behind the frames already batched, so it is only reported once they
%% have actually reached the transport.
% local
% -spec writer_defer(h2wstate(), integer()) -> h2wstate().
writer_defer(Ws, Ev) ->
    h2wstate_with_out(Ws, outbuf_defer(h2wstate_out(Ws), Ev)).

%% Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid.
% local
% -spec writer_notify(h2wstate(), integer(), integer()) -> h2wstate().
writer_notify(Ws, Sid, Kind) ->
    writer_defer(Ws, al_wrap((al_wrap((Sid * 2)) + Kind))).

%% Report that one control reply left the writer, returning its credit to the coordinator.
% local
% -spec writer_ctl_ack(h2wstate()) -> h2wstate().
writer_ctl_ack(Ws) ->
    writer_defer(Ws, -1).

%% Deliver deferred coordinator events in the order they were queued.
% local
% !caps: !actors
% -spec writer_emit_evs(h2wstate(), list(integer())) -> boolean().
writer_emit_evs(Ws, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> true;
        false ->
            So = h2wstate_srv_owner(Ws),
            Co = h2wstate_cli_owner(Ws),
            Ev = al_car(Evs),
            case (Ev < 0) of
                true -> begin
                    _XarT18Tmp933 = So,
                    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                        true -> nil;
                        false ->
                            S = _XarT18Tmp933,
                            (S ! h2srvctlack())
                    end
                end,
                _XarT18Tmp933_1 = Co,
                case (_XarT18Tmp933_1 =:= nil orelse _XarT18Tmp933_1 =:= false) of
                    true -> nil;
                    false ->
                        C = _XarT18Tmp933_1,
                        (C ! {h2clictlack})
                end;
                false -> begin
                    _XarT18Tmp933_2 = So,
                    case (_XarT18Tmp933_2 =:= nil orelse _XarT18Tmp933_2 =:= false) of
                        true -> nil;
                        false ->
                            S_1 = _XarT18Tmp933_2,
                            (S_1 ! h2srvwriterev(al_wrap(al_div(Ev, 2)), (Ev band 1)))
                    end
                end,
                _XarT18Tmp933_3 = Co,
                case (_XarT18Tmp933_3 =:= nil orelse _XarT18Tmp933_3 =:= false) of
                    true -> nil;
                    false ->
                        C_1 = _XarT18Tmp933_3,
                        (C_1 ! {h2cliwriterev, al_wrap(al_div(Ev, 2)), (Ev band 1)})
                end
            end,
            writer_emit_evs(Ws, al_cdr(Evs))
    end.

%% Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
%% deferred events stay queued so every coordinator waiter is still answered.
% local
% !caps: (!io !actors)
% -spec writer_fail(h2wstate()) -> h2wstate().
writer_fail(Ws) ->
    case al_truthy(h2wstate_closed(Ws)) of
        true -> Ws;
        false ->
            transport_close(h2wstate_tr(Ws), 5000),
            h2wstate_with_out(
                h2wstate_with_closed(h2wstate_with_pending(h2wstate_with_swins(Ws, #{}), nil), true),
                outbuf_drop_bytes(h2wstate_out(Ws))
            )
    end.

%% Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
%% release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
% local
% !caps: (!io !actors)
% -spec writer_flush(h2wstate(), integer()) -> h2wstate().
writer_flush(Ws, Tmo) ->
    Ob = h2wstate_out(Ws),
    Ok = case h2wstate_closed(Ws) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            case (h2outbuf_bytes(Ob) =:= 0) of
                AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                _ ->
                    transport_write_all(h2wstate_tr(Ws), outbuf_wire(Ob), Tmo)
            end
    end,
    Ws1 = case al_truthy(Ok) of
        true -> Ws;
        false -> writer_fail(Ws)
    end,
    Evs = h2outbuf_evs(Ob),
    So = h2wstate_srv_owner(Ws1),
    case ((not (So =:= nil orelse So =:= [])) andalso
        (not (Evs =:= nil orelse Evs =:= [])) andalso
        al_null(h2wstate_cli_owner(Ws1))) of
        true -> (So ! h2srvwriterevs(lists:reverse(Evs)));
        false -> writer_emit_evs(Ws1, lists:reverse(Evs))
    end,
    h2wstate_with_out(Ws1, outbuf_new()).

%% Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded.
% local
% !caps: (!io !actors)
% -spec writer_flush_and_close(h2wstate(), integer()) -> boolean().
writer_flush_and_close(Ws, Tmo) ->
    Ws1 = writer_flush(Ws, Tmo),
    FlushOk = (not al_truthy(h2wstate_closed(Ws1))),
    CloseOk = case al_truthy(FlushOk) of
        true -> transport_close(h2wstate_tr(Ws1), Tmo);
        false -> nil
    end,
    case al_truthy(FlushOk) of true -> CloseOk; false -> nil end.

%% Flush everything still batched, then close the transport.
% local
% !caps: (!io !actors)
% -spec writer_close(h2wstate(), integer()) -> h2wstate().
writer_close(Ws, Tmo) ->
    writer_fail(writer_flush(Ws, Tmo)).

%% Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
%% for cleartext h2c sockets.
% local
% -spec writer_cap(h2wstate()) -> integer().
writer_cap(Ws) ->
    case h2wstate_tr(Ws) of
        {h2tcptransport, _Fd} -> 65536;
        _ -> 16384
    end.

%% Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
%% flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
% local
% !caps: (!io !actors)
% -spec writer_write(h2wstate(), string()) -> h2wstate().
writer_write(Ws, Wire) ->
    case al_truthy(h2wstate_closed(Ws)) of
        true -> Ws;
        false ->
            Cap = writer_cap(Ws),
            Ws1 = case al_truthy(outbuf_fits_p(h2wstate_out(Ws), al_len(Wire), Cap)) of
                true -> Ws;
                false -> writer_flush(Ws, 15000)
            end,
            case al_truthy(h2wstate_closed(Ws1)) of
                true -> Ws1;
                false ->
                    Ws2 = h2wstate_with_out(Ws1, outbuf_push(h2wstate_out(Ws1), Wire)),
                    case al_truthy(outbuf_full_p(h2wstate_out(Ws2), Cap)) of
                        true -> writer_flush(Ws2, 15000);
                        false -> Ws2
                    end
            end
    end.

%% Forget stream sid: drop its send window (so late responses are discarded) and pending DATA.
% local
% -spec writer_drop_stream(h2wstate(), integer()) -> h2wstate().
writer_drop_stream(Ws, Sid) ->
    h2wstate_with_pending(
        h2wstate_with_swins(Ws, maps:remove(Sid, h2wstate_swins(Ws))),
        drop_pending_stream(h2wstate_pending(Ws), Sid, nil)
    ).

%% Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream.
% local
% !caps: (!io !actors)
% -spec drain_pending_pass(h2wstate(), list(h2pendingdata()), list(h2pendingdata()), boolean()) -> drainpassres().
drain_pending_pass(Ws, Items, Kept, Progressed) ->
    case al_truthy(h2wstate_closed(Ws)) of
        true -> make_drainpassres(Ws, nil);
        false -> case (Items =:= nil orelse Items =:= []) of
            true -> make_drainpassres(h2wstate_with_pending(Ws, lists:reverse(Kept)), Progressed);
            false -> Item = al_car(Items),
            Sid = h2pendingdata_sid(Item),
            Swins = h2wstate_swins(Ws),
            case (not maps:is_key(Sid, Swins)) of
                true -> drain_pending_pass(Ws, al_cdr(Items), Kept, Progressed);
                false ->
                    Data = h2pendingdata_data(Item),
                    Off = h2pendingdata_off(Item),
                    Es = h2pendingdata_end_stream(Item),
                    Rem = al_wrap((al_len(Data) - Off)),
                    Swin = maps:get(Sid, Swins, nil),
                    Cwin = h2wstate_conn_win(Ws),
                    Avail = acr_h2_hpack:fx_min(
                        acr_h2_hpack:fx_min(Cwin, Swin),
                        acr_h2_hpack:fx_min(
                            acr_h2_hpack:fx_min(h2wstate_max_frame(Ws), Rem),
                            outbuf_data_limit(h2wstate_out(Ws), writer_cap(Ws), Rem)
                        )
                    ),
                    case (Avail =< 0) of
                        true -> drain_pending_pass(Ws, al_cdr(Items), al_cons(Item, Kept), Progressed);
                        false ->
                            Noff = al_wrap((Off + Avail)),
                            Done = (Noff >= al_len(Data)),
                            Fin = case al_truthy(Done) of true -> Es; false -> nil end,
                            Wire = acr_h2_encode_frame(
                                0,
                                case al_truthy(Fin) of
                                    true -> 1;
                                    false -> 0
                                end,
                                Sid,
                                al_sub(Data, Off, Noff)
                            ),
                            Ws1 = writer_write(Ws, Wire),
                            case al_truthy(h2wstate_closed(Ws1)) of
                                true -> make_drainpassres(Ws1, nil);
                                false ->
                                    Ws2 = h2wstate_with_conn_win(Ws1, al_wrap((Cwin - Avail))),
                                    Ws3 = h2wstate_with_swins(
                                        Ws2,
                                        case al_truthy(Fin) of
                                            true -> maps:remove(Sid, Swins);
                                            false -> al_put(Swins, Sid, al_wrap((Swin - Avail)))
                                        end
                                    ),
                                    Kept1 = case al_truthy(Done) of
                                        true -> Kept;
                                        false -> al_cons(make_h2pendingdata(Sid, Data, Noff, Es), Kept)
                                    end,
                                    drain_pending_pass(
                                        case al_truthy(Fin) of
                                            true -> writer_notify(Ws3, Sid, 0);
                                            false -> Ws3
                                        end,
                                        al_cdr(Items),
                                        Kept1,
                                        true
                                    )
                            end
                    end
            end
        end
    end.

%% Repeatedly drain pending outbound DATA until all is sent or flow-control windows block.
% local
% !caps: (!io !actors)
% -spec drain_pending_all(h2wstate()) -> h2wstate().
drain_pending_all(Ws) ->
    case (al_truthy(h2wstate_closed(Ws)) orelse
        al_null(h2wstate_pending(Ws)) orelse
        (h2wstate_conn_win(Ws) =< 0)) of
        true -> Ws;
        false ->
            R = drain_pending_pass(Ws, h2wstate_pending(Ws), nil, nil),
            case al_truthy(drainpassres_progressed(R)) of
                true -> drain_pending_all(drainpassres_ws(R));
                false -> drainpassres_ws(R)
            end
    end.

%% Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly.
% local
% !caps: (!io !actors)
% -spec writer_emit_block(h2wstate(), integer(), string(), string()) -> h2wstate().
writer_emit_block(Ws, Sid, Hblock, Body) ->
    Blen = al_len(Body),
    Ws1 = write_header_block(Ws, Sid, Hblock, 0, (Blen =:= 0), true),
    case al_truthy(h2wstate_closed(Ws1)) of
        true -> Ws1;
        false -> case (Blen =:= 0) of
            true -> h2wstate_with_swins(writer_notify(Ws1, Sid, 0), maps:remove(Sid, h2wstate_swins(Ws1)));
            false -> Sw = h2wstate_swins(Ws1),
            Swin = case maps:is_key(Sid, Sw) of
                true -> maps:get(Sid, Sw, nil);
                false -> h2wstate_peer_init_win(Ws1)
            end,
            Cwin = h2wstate_conn_win(Ws1),
            case (al_null(h2wstate_pending(Ws1)) andalso
                (Blen =< Cwin) andalso
                (Blen =< Swin) andalso
                (Blen =< h2wstate_max_frame(Ws1))) of
                true ->
                    Ws2 = writer_write(Ws1, acr_h2_encode_frame(0, 1, Sid, Body)),
                    case al_truthy(h2wstate_closed(Ws2)) of
                        true -> Ws2;
                        false ->
                            writer_notify(
                                h2wstate_with_swins(h2wstate_with_conn_win(Ws2, al_wrap((Cwin - Blen))), maps:remove(Sid, Sw)),
                                Sid,
                                0
                            )
                    end;
                false ->
                    drain_pending_all(
                        h2wstate_with_pending(
                            h2wstate_with_swins(
                                Ws1,
                                case maps:is_key(Sid, Sw) of
                                    true -> Sw;
                                    false -> al_put(Sw, Sid, Swin)
                                end
                            ),
                            (h2wstate_pending(Ws1) ++ [make_h2pendingdata(Sid, Body, 0, true)])
                        )
                    )
            end
        end
    end.

%% HPACK-encode and emit a header block for sid with optional body.
% local
% !caps: (!io !actors)
% -spec writer_send_headers(h2wstate(), integer(), list({string(), string()}), #{string() => string()}, string()) -> h2wstate().
writer_send_headers(Ws, Sid, Pseudo, Headers, Body) ->
    Enc = acr_h2_hpack_encode(
        h2wstate_hpack(Ws),
        (Pseudo ++ map_to_header_pairs(Headers, maps:keys(Headers), nil)),
        true
    ),
    writer_emit_block(h2wstate_with_hpack(Ws, al_cdr(Enc)), Sid, al_car(Enc), Body).

%% Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode.
% local
% !caps: (!io !actors)
% -spec writer_send_resp(h2wstate(), integer(), integer(), #{string() => string()}, string()) -> h2wstate().
writer_send_resp(Ws, Sid, St, Headers, Body) ->
    Res = resp_hpack_encode(h2wstate_hpack(Ws), h2wstate_rcache(Ws), St, Headers),
    Ws1 = h2wstate_with_rcache(h2wstate_with_hpack(Ws, al_at(Res, 1)), al_at(Res, 2)),
    writer_emit_block(Ws1, Sid, al_at(Res, 0), Body).

%% HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks.
% local
% !caps: (!io !actors)
% -spec writer_send_info(h2wstate(), integer(), #{string() => string()}) -> h2wstate().
writer_send_info(Ws, Sid, Headers) ->
    case (al_truthy(h2wstate_closed(Ws)) orelse (not maps:is_key(Sid, h2wstate_swins(Ws)))) of
        true -> Ws;
        false ->
            Enc = acr_h2_hpack_encode(
                h2wstate_hpack(Ws),
                al_cons(al_cons(":status", "103"), map_to_header_pairs(Headers, maps:keys(Headers), nil)),
                true
            ),
            write_header_block(h2wstate_with_hpack(Ws, al_cdr(Enc)), Sid, al_car(Enc), 0, nil, true)
    end.

%% Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
%% stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
% local
% !caps: (!io !actors)
% -spec writer_window_update(h2wstate(), integer(), integer()) -> h2wstate().
writer_window_update(Ws, Sid, Inc) ->
    Swins = h2wstate_swins(Ws),
    case al_truthy(h2wstate_closed(Ws)) of
        true -> Ws;
        false -> case (Sid =:= 0) of
            true -> Nw = al_wrap((h2wstate_conn_win(Ws) + Inc)),
            case (Nw > 2147483647) of
                true -> writer_close(writer_write(Ws, acr_h2_frame_goaway(0, 3, "connection window overflow")), 5000);
                false -> drain_pending_all(h2wstate_with_conn_win(Ws, Nw))
            end;
            false -> case (not maps:is_key(Sid, Swins)) of
                true -> Ws;
                false -> Nw_1 = al_wrap((maps:get(Sid, Swins, nil) + Inc)),
                case (Nw_1 > 2147483647) of
                    true -> writer_notify(writer_drop_stream(writer_write(Ws, acr_h2_frame_rst_stream(Sid, 3)), Sid), Sid, 1);
                    false -> drain_pending_all(h2wstate_with_swins(Ws, al_put(Swins, Sid, Nw_1)))
                end
            end
        end
    end.

%% Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
%% INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
% local
% !caps: (!io !actors)
% -spec writer_peer_settings(h2wstate(), integer(), integer(), integer(), integer(), integer()) -> h2wstate().
writer_peer_settings(Ws, Mf, Iw, Ht, MinHt, PeakIw) ->
    case al_truthy(h2wstate_closed(Ws)) of
        true -> Ws;
        false ->
            OldIw = h2wstate_peer_init_win(Ws),
            Sw0 = h2wstate_swins(Ws),
            Ks = maps:keys(Sw0),
            PeakOvf = case (PeakIw > Iw) of
                true ->
                    case (PeakIw > OldIw) of
                        true ->
                            stream_wins_overflow_p(adjust_stream_wins(Sw0, Ks, al_wrap((PeakIw - OldIw))), Ks);
                        false -> nil
                    end;
                false -> nil
            end,
            Delta = al_wrap((Iw - OldIw)),
            Sw1 = case (Delta =:= 0) of
                true -> Sw0;
                false -> adjust_stream_wins(Sw0, Ks, Delta)
            end,
            Hp1 = acr_h2_hpack_set_proto_max(acr_h2_hpack_set_proto_max(h2wstate_hpack(Ws), MinHt), Ht),
            Ws1 = make_h2wstate(
                h2wstate_tr(Ws),
                Hp1,
                h2wstate_conn_win(Ws),
                Iw,
                Mf,
                Sw1,
                h2wstate_pending(Ws),
                nil,
                h2wstate_srv_owner(Ws),
                h2wstate_cli_owner(Ws),
                h2wstate_out(Ws),
                nil
            ),
            case (al_truthy(PeakOvf) orelse al_truthy(stream_wins_overflow_p(Sw1, Ks))) of
                true -> writer_close(writer_write(Ws1, acr_h2_frame_goaway(0, 3, "initial window size overflow")), 5000);
                false -> drain_pending_all(Ws1)
            end
    end.

%% Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
%% any write failure closes the transport exactly once so descriptors never leak. Frames from every
%% command already queued are batched and flushed in one write once the mailbox is momentarily empty.
% local
% !caps: (!io !actors)
% -spec h2_writer_loop(h2wstate()) -> atom().
h2_writer_loop(Ws) ->
    receive
        _ -> h2_writer_loop(writer_write(Ws, wire));
        _ -> h2_writer_loop(writer_ctl_ack(writer_write(Ws, wire)));
        _ -> case al_truthy(h2wstate_closed(Ws)) of
            true -> h2_writer_loop(Ws);
            false -> h2_writer_loop(h2wstate_with_swins(Ws, al_put(h2wstate_swins(Ws), sid, h2wstate_peer_init_win(Ws))))
        end;
        _ -> case al_truthy(h2wstate_closed(Ws)) of
            true -> h2_writer_loop(Ws);
            false ->
                h2_writer_loop(
                    writer_send_headers(
                        Ws,
                        sid,
                        case (method =:= "CONNECT") of
                            true -> [al_cons(":method", method), al_cons(":authority", authority)];
                            false ->
                                [
                                    al_cons(":method", method),
                                    al_cons(":scheme", scheme),
                                    al_cons(":authority", authority),
                                    al_cons(":path", path)
                                ]
                        end,
                        headers,
                        body
                    )
                )
        end;
        _ -> h2_writer_loop(writer_send_info(Ws, sid, headers));
        _ -> case (al_truthy(h2wstate_closed(Ws)) orelse (not maps:is_key(sid, h2wstate_swins(Ws)))) of
            true -> h2_writer_loop(Ws);
            false ->
                St = case ((status >= 200) andalso (status =< 599)) of
                    true -> status;
                    false -> 500
                end,
                h2_writer_loop(writer_send_resp(Ws, sid, St, headers, body))
        end;
        _ -> h2_writer_loop(writer_window_update(Ws, sid, inc));
        _ -> h2_writer_loop(writer_peer_settings(Ws, 'new-max-frame', 'new-init-win', 'new-hdr-tbl', 'min-ht', 'peak-iw'));
        _ -> h2_writer_loop(writer_drop_stream(Ws, sid));
        _ -> h2_writer_loop(writer_drop_stream(writer_write(Ws, acr_h2_frame_rst_stream(sid, 'err-code')), sid));
        _ -> case maps:is_key(sid, h2wstate_swins(Ws)) of
            true -> h2_writer_loop(writer_drop_stream(writer_write(Ws, acr_h2_frame_rst_stream(sid, 'err-code')), sid));
            false -> h2_writer_loop(Ws)
        end;
        _ -> h2_writer_loop(writer_write(Ws, acr_h2_frame_goaway('last-sid', 'err-code', debug)));
        _ -> Ok = writer_flush_and_close(writer_write(Ws, acr_h2_frame_goaway('last-sid', 'err-code', debug)), 3000),
        writer_ack_close('reply-to', Ok),
        closed;
        _ -> writer_close(Ws, 3000),
        writer_ack('reply-to'),
        stopped
    after case al_truthy(outbuf_idle_p(h2wstate_out(Ws))) of
    true -> 3600000;
    false -> 0
end ->
        h2_writer_loop(writer_flush(Ws, 15000))
    end.

%% Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time.
% local
% !caps: (!io !actors)
% -spec read_frame_from_transport(h2transport(), string(), integer(), integer()) -> readframeres().
read_frame_from_transport(Tr, Buf, Off, MaxFrame) ->
    case transport_read_exact(Tr, Buf, Off, 9, -1) of
        _ -> make_readframeres(eof, nil, 0, "", "", 0);
        _ -> Plen = acr_h2_hpack:read_u24_be(hdr9, 0),
        Ftype = al_at(hdr9, 3),
        Flags = al_at(hdr9, 4),
        Sid = acr_h2_hpack:read_u31_be(hdr9, 5),
        case (Plen > MaxFrame) of
            true -> make_readframeres(err, nil, 6, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0);
            false ->
                case transport_read_exact(Tr, buf1, off1, Plen, -1) of
                    _ -> make_readframeres(eof, nil, 0, "", "", 0);
                    _ -> Frame = make_h2frame(Ftype, Flags, Sid, payload),
                    _XarT18Tmp933 = acr_h2_hpack:validate_h2_frame(Frame),
                    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                        true -> make_readframeres(ok, Frame, 0, "", buf2, off2);
                        false ->
                            Verr = _XarT18Tmp933,
                            make_readframeres(err, nil, al_car(Verr), al_cdr(Verr), "", 0)
                    end;
                    _ -> nil
                end
        end;
        _ -> nil
    end.

%% Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
%% than acr-h2-reader-window ahead of it.
% local
% !caps: (!io !actors)
% -spec h2_cli_reader_loop(h2transport(), string(), integer(), integer(), pid(), integer()) -> atom().
h2_cli_reader_loop(Tr, Buf, Off, MaxFrame, Coord, Credits) ->
    Cr = reader_await_credit(Credits),
    case (Cr < 0) of
        true -> stopped;
        false ->
            R = read_frame_from_transport(Tr, Buf, Off, MaxFrame),
            Tag = readframeres_tag(R),
            Mframe = readframeres_frame(R),
            case ((Tag =:= ok) andalso (not (Mframe =:= nil orelse Mframe =:= []))) of
                true -> (Coord ! {h2cliinframe, Mframe}),
                h2_cli_reader_loop(
                    Tr,
                    readframeres_rest(R),
                    readframeres_off(R),
                    MaxFrame,
                    Coord,
                    al_wrap((Cr - 1))
                );
                false -> case (Tag =:= err) of
                    true -> (Coord ! {h2cliinerr, readframeres_err_code(R), readframeres_err_detail(R)}),
                    err;
                    false -> (Coord ! {h2cliineof}),
                    eof
                end
            end
    end.

%% Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
%% than acr-h2-reader-window ahead of it.
% local
% !caps: (!io !actors)
% -spec h2_srv_reader_loop(h2transport(), string(), integer(), integer(), pid(), integer()) -> atom().
h2_srv_reader_loop(Tr, Buf, Off, MaxFrame, Coord, Credits) ->
    Cr = reader_await_credit(Credits),
    case (Cr < 0) of
        true -> stopped;
        false ->
            R = read_frame_from_transport(Tr, Buf, Off, MaxFrame),
            Tag = readframeres_tag(R),
            Mframe = readframeres_frame(R),
            case ((Tag =:= ok) andalso (not (Mframe =:= nil orelse Mframe =:= []))) of
                true -> (Coord ! h2srvinframe(Mframe)),
                h2_srv_reader_loop(
                    Tr,
                    readframeres_rest(R),
                    readframeres_off(R),
                    MaxFrame,
                    Coord,
                    al_wrap((Cr - 1))
                );
                false -> case (Tag =:= err) of
                    true -> (Coord ! h2srvinerr(readframeres_err_code(R), readframeres_err_detail(R))),
                    err;
                    false -> (Coord ! h2srvineof()),
                    eof
                end
            end
    end.

%% Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
%% H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
%% follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
%% to retire the worker (srv-small-job-p).
% local
% !caps: (!io !actors !e)
% -spec srv_worker_run(fun((h2reqmap()) -> h2respmap()), pid(), pid(), integer(), h2reqmap()) -> boolean().
srv_worker_run(Handler, Writer, Coord, Sid, Req) ->
    _XarT18Tmp933 = Handler(Req),
    _XarT18Tmp934 = is_map(_XarT18Tmp933),
    _XarT18Tmp935 = case al_truthy(_XarT18Tmp934) of
        true -> maps:get(':status', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp936 = case al_truthy(_XarT18Tmp934) of
        true ->
            case (_XarT18Tmp935 =:= nil orelse _XarT18Tmp935 =:= false) of
                true -> is_map_key(':status', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp937 = case al_truthy(_XarT18Tmp934) of true -> _XarT18Tmp936; false -> nil end,
    _XarT18Tmp938 = case al_truthy(_XarT18Tmp937) of
        true -> maps:get(':headers', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp939 = case al_truthy(_XarT18Tmp937) of
        true ->
            case (_XarT18Tmp938 =:= nil orelse _XarT18Tmp938 =:= false) of
                true -> is_map_key(':headers', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    _XarT18Tmp940 = case al_truthy(_XarT18Tmp937) of true -> _XarT18Tmp939; false -> nil end,
    _XarT18Tmp941 = case al_truthy(_XarT18Tmp940) of
        true -> maps:get(':body', _XarT18Tmp933, nil);
        false -> nil
    end,
    _XarT18Tmp942 = case al_truthy(_XarT18Tmp940) of
        true ->
            case (_XarT18Tmp941 =:= nil orelse _XarT18Tmp941 =:= false) of
                true -> is_map_key(':body', _XarT18Tmp933);
                false -> true
            end;
        false -> nil
    end,
    case (al_truthy(_XarT18Tmp940) andalso al_truthy(_XarT18Tmp942)) of
        true ->
            Status = _XarT18Tmp935,
            Hdrs = _XarT18Tmp938,
            Body = _XarT18Tmp941,
            (Coord ! h2srvworkerdone(Sid, self(), srv_small_job_p(acr_h2_req_body(Req), Body))),
            srv_send_resp(Writer, Sid, Status, Hdrs, Body),
            true;
        false -> erlang:error(match_failure)
    end.

%% Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
%% only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
%% or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
% local
% !caps: (!io !actors !e)
% -spec h2_srv_worker_loop(fun((h2reqmap()) -> h2respmap()), pid(), pid(), boolean()) -> atom().
h2_srv_worker_loop(Handler, Writer, Coord, Retiring) ->
    receive
        _ -> srv_worker_run(
            Handler,
            Writer,
            Coord,
            sid,
            make_req_map(method, path, scheme, authority, headers, trailers, body)
        ),
        case al_truthy(srv_worker_verdict(Coord, al_wrap((sys_time_ns() + 10000000000)), 10000)) of
            true -> h2_srv_worker_loop(Handler, Writer, Coord, nil);
            false -> stopped
        end;
        _ -> stopped;
        [down, P, _] when (P =:= Coord) -> orphaned;
        _ -> h2_srv_worker_loop(Handler, Writer, Coord, Retiring)
    after case al_truthy(Retiring) of
    true -> 5000;
    false -> 60000
end ->
        case al_truthy(Retiring) of
            true -> retired;
            false ->
                (Coord ! h2srvworkeridleexit(self())),
                h2_srv_worker_loop(Handler, Writer, Coord, true)
        end
    end.

%% Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
%% rather than once per stream.
% local
% !caps: (!io !actors !e)
% -spec spawn_srv_worker(fun((h2reqmap()) -> h2respmap()), pid()) -> pid().
spawn_srv_worker(Handler, Writer) ->
    Coord = self(),
    W = spawn(fun() -> al_apply(fun() -> erlang:monitor(process, Coord),
    h2_srv_worker_loop(Handler, Writer, Coord, nil) end, nil) end),
    erlang:monitor(process, W),
    W.

%% Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
%% mark the handler live.
% local
% !caps: (!io !actors !e)
% -spec srv_dispatch(h2srvstate(), integer(), string(), string(), string(), string(), #{string() => string()}, #{string() => string()}, string(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate().
srv_dispatch(Ss, Sid, Method, Path, Scheme, Authority, Headers, Trailers, Body, Handler) ->
    W = begin
        _XarT18Tmp933 = srv_worker_take(Ss),
        case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
            true -> spawn_srv_worker(Handler, h2srvstate_writer(Ss));
            false ->
                Pooled = _XarT18Tmp933,
                Pooled
        end
    end,
    (W ! h2wkrun(Sid, Method, Path, Scheme, Authority, Headers, Trailers, Body)),
    h2srvstate_with_active(
        srv_drop_stream(srv_worker_assign(Ss, W, Sid), Sid),
        active_set(h2srvstate_active(Ss), Sid, 2)
    ).

%% Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
%% run), reject malformed headers, and dispatch at once when the request carries no body.
% local
% !caps: (!io !actors !e)
% -spec srv_on_new_stream(h2srvstate(), integer(), list({string(), string()}), boolean(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_new_stream(Ss, Sid, Pairs, Es, Handler) ->
    Ss_1 = srv_await_slot(Ss, 100),
    Ph = parse_header_block(Pairs, 0),
    Writer = h2srvstate_writer(Ss_1),
    case (al_len(h2srvstate_active(Ss_1)) >= h2srvstate_max_streams(Ss_1)) of
        true -> srv_reset_stream_checked(Ss_1, Sid, 7);
        false -> case (not (h2parsedheaders_err(Ph) =:= "")) of
            true -> srv_reset_stream_checked(Ss_1, Sid, 1);
            false -> case (h2parsedheaders_clen(Ph) > h2srvstate_max_body(Ss_1)) of
                true -> srv_reset_stream_checked(Ss_1, Sid, 8);
                false -> (Writer ! h2wopenstream(Sid)),
                Ss1 = h2srvstate_with_active(Ss_1, active_set(h2srvstate_active(Ss_1), Sid, 1)),
                case (al_truthy(Es) andalso (h2parsedheaders_clen(Ph) > 0)) of
                    true -> srv_reset_stream_checked(Ss1, Sid, 1);
                    false -> case al_truthy(Es) of
                        true -> srv_dispatch(
                            Ss1,
                            Sid,
                            h2parsedheaders_method(Ph),
                            h2parsedheaders_path(Ph),
                            h2parsedheaders_scheme(Ph),
                            h2parsedheaders_authority(Ph),
                            h2parsedheaders_headers(Ph),
                            #{},
                            "",
                            Handler
                        );
                        false -> h2srvstate_with_streams(
                            Ss1,
                            al_put(h2srvstate_streams(Ss1), Sid, make_h2srvstream(
                                h2parsedheaders_method(Ph),
                                h2parsedheaders_path(Ph),
                                h2parsedheaders_scheme(Ph),
                                h2parsedheaders_authority(Ph),
                                h2parsedheaders_headers(Ph),
                                nil,
                                0,
                                h2parsedheaders_clen(Ph),
                                65535,
                                0
                            ))
                        )
                    end
                end
            end
        end
    end.

%% Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
%% pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
% local
% !caps: (!io !actors !e)
% -spec srv_on_trailers(h2srvstate(), integer(), list({string(), string()}), boolean(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_trailers(Ss, Sid, Pairs, Es, Handler) ->
    St = maps:get(Sid, h2srvstate_streams(Ss), nil),
    Ph = parse_header_block(Pairs, 2),
    case ((not al_truthy(Es)) orelse (not (h2parsedheaders_err(Ph) =:= ""))) of
        true -> srv_reset_stream_checked(Ss, Sid, 1);
        false -> case ((h2srvstream_clen(St) >= 0) andalso
            (not (h2srvstream_clen(St) =:= h2srvstream_recv_bytes(St)))) of
            true -> srv_reset_stream_checked(Ss, Sid, 1);
            false -> srv_dispatch(
                Ss,
                Sid,
                h2srvstream_method(St),
                h2srvstream_path(St),
                h2srvstream_scheme(St),
                h2srvstream_authority(St),
                h2srvstream_headers(St),
                h2parsedheaders_headers(Ph),
                bytes_concat(lists:reverse(h2srvstream_body_chunks(St))),
                Handler
            )
        end
    end.

%% Decode a complete server header block (keeping HPACK state in sync even for refused streams).
% local
% !caps: (!io !actors !e)
% -spec srv_finish_headers(h2srvstate(), integer(), string(), boolean(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_finish_headers(Ss, Sid, Hblock, Es, Handler) ->
    case acr_h2_hpack:hpack_decode_block(h2srvstate_hpack(Ss), Hblock) of
        _ -> srv_goaway(Ss, 9, detail);
        _ -> Ss1 = h2srvstate_with_hpack(Ss, hpack1),
        case maps:is_key(Sid, h2srvstate_streams(Ss1)) of
            true -> srv_on_trailers(Ss1, Sid, pairs, Es, Handler);
            false -> srv_on_new_stream(Ss1, Sid, pairs, Es, Handler)
        end;
        _ -> nil
    end.

%% Handle a CONTINUATION frame while a header block is open on cont-sid.
% local
% !caps: (!io !actors !e)
% -spec srv_on_continuation(h2srvstate(), h2frame(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_continuation(Ss, Frame, Handler) ->
    ContSid = h2srvstate_cont_sid(Ss),
    case ((not (h2frame_ftype(Frame) =:= 9)) orelse (not (h2frame_stream_id(Frame) =:= ContSid))) of
        true -> srv_goaway(Ss, 1, "expected CONTINUATION frame");
        false ->
            Chunks1 = al_cons(h2frame_payload(Frame), h2srvstate_cont_chunks(Ss)),
            Eh = (not ((h2frame_flags(Frame) band 4) =:= 0)),
            case al_truthy(header_block_too_big(Chunks1)) of
                true -> srv_goaway(Ss, 11, "header block too large");
                false -> case (not al_truthy(Eh)) of
                    true -> h2srvstate_with_cont_chunks(Ss, Chunks1);
                    false -> srv_finish_headers(
                        srv_clear_cont(Ss),
                        ContSid,
                        bytes_concat(lists:reverse(Chunks1)),
                        h2srvstate_cont_es(Ss),
                        Handler
                    )
                end
            end
    end.

%% Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers.
% local
% !caps: (!io !actors !e)
% -spec srv_on_headers(h2srvstate(), h2frame(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_headers(Ss, Frame, Handler) ->
    Sid = h2frame_stream_id(Frame),
    Flags = h2frame_flags(Frame),
    case ((not maps:is_key(Sid, h2srvstate_streams(Ss))) andalso
        (((Sid band 1) =:= 0) orelse (Sid =< h2srvstate_last_sid(Ss)))) of
        true -> srv_goaway(Ss, 1, "invalid client stream ID");
        false ->
            Frag = acr_h2_hpack:strip_headers_envelope(Flags, h2frame_payload(Frame)),
            Es = (not ((Flags band 1) =:= 0)),
            Eh = (not ((Flags band 4) =:= 0)),
            IsNew = (not maps:is_key(Sid, h2srvstate_streams(Ss))),
            Ss0 = case al_truthy(IsNew) of
                true -> srv_note_open(Ss);
                false -> Ss
            end,
            Ss1 = h2srvstate_with_last_sid(Ss0, acr_h2_hpack:fx_max(Sid, h2srvstate_last_sid(Ss0))),
            case (not al_truthy(Eh)) of
                true -> h2srvstate_with_cont_es(h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(Ss1, Sid), [Frag]), Es);
                false -> srv_finish_headers(Ss1, Sid, Frag, Es, Handler)
            end
    end.

%% Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
%% content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
% local
% !caps: (!io !actors !e)
% -spec srv_on_data(h2srvstate(), h2frame(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_data(Ss, Frame, Handler) ->
    Sid = h2frame_stream_id(Frame),
    Flags = h2frame_flags(Frame),
    Payload = h2frame_payload(Frame),
    Flen = al_len(Payload),
    Writer = h2srvstate_writer(Ss),
    ConnWin = h2srvstate_conn_win(Ss),
    case (Flen > ConnWin) of
        true -> srv_goaway(Ss, 3, "connection receive window exceeded");
        false ->
            Cwin1 = al_wrap((ConnWin - Flen)),
            Ccons1 = al_wrap((h2srvstate_conn_consumed(Ss) + Flen)),
            UpdC = (Ccons1 >= 16384),
            Ss1 = h2srvstate_with_conn_consumed(
                h2srvstate_with_conn_win(
                    Ss,
                    case al_truthy(UpdC) of
                        true -> al_wrap((Cwin1 + Ccons1));
                        false -> Cwin1
                    end
                ),
                case al_truthy(UpdC) of
                    true -> 0;
                    false -> Ccons1
                end
            ),
            case al_truthy(UpdC) of
                true -> (Writer ! h2wsendraw(acr_h2_frame_window_update(0, Ccons1)));
                false -> nil
            end,
            case al_truthy(srv_idle_p(Ss1, Sid)) of
                true -> srv_goaway(Ss1, 1, "DATA on idle stream");
                false -> case (not maps:is_key(Sid, h2srvstate_streams(Ss1))) of
                    true -> srv_reset_stream_checked(Ss1, Sid, 5);
                    false -> St = maps:get(Sid, h2srvstate_streams(Ss1), nil),
                    Data = acr_h2_hpack:strip_data_padding(Flags, Payload),
                    Dlen = al_len(Data),
                    Nbytes = al_wrap((h2srvstream_recv_bytes(St) + Dlen)),
                    Nbuffered = al_wrap((h2srvstate_buffered(Ss1) + Dlen)),
                    Clen = h2srvstream_clen(St),
                    Es = (not ((Flags band 1) =:= 0)),
                    Chunks1 = case (Dlen =:= 0) of
                        true -> h2srvstream_body_chunks(St);
                        false -> al_cons(Data, h2srvstream_body_chunks(St))
                    end,
                    case (Flen > h2srvstream_recv_win(St)) of
                        true -> srv_reset_stream_checked(Ss1, Sid, 3);
                        false -> case (Nbytes > h2srvstate_max_body(Ss1)) of
                            true -> srv_reset_stream_checked(Ss1, Sid, 8);
                            false -> case ((Clen >= 0) andalso (Nbytes > Clen)) of
                                true -> srv_reset_stream_checked(Ss1, Sid, 1);
                                false -> case (al_truthy(Es) andalso (Clen >= 0) andalso (not (Nbytes =:= Clen))) of
                                    true -> srv_reset_stream_checked(Ss1, Sid, 1);
                                    false -> case al_truthy(Es) of
                                        true -> srv_dispatch(
                                            Ss1,
                                            Sid,
                                            h2srvstream_method(St),
                                            h2srvstream_path(St),
                                            h2srvstream_scheme(St),
                                            h2srvstream_authority(St),
                                            h2srvstream_headers(St),
                                            #{},
                                            bytes_concat(lists:reverse(Chunks1)),
                                            Handler
                                        );
                                        false -> case (Nbuffered > h2srvstate_buf_max(Ss1)) of
                                            true -> srv_reset_stream_checked(Ss1, Sid, 11);
                                            false -> Swin1 = al_wrap((h2srvstream_recv_win(St) - Flen)),
                                            Scons1 = al_wrap((h2srvstream_recv_consumed(St) + Flen)),
                                            UpdS = (Scons1 >= 16384),
                                            St1 = make_h2srvstream(
                                                h2srvstream_method(St),
                                                h2srvstream_path(St),
                                                h2srvstream_scheme(St),
                                                h2srvstream_authority(St),
                                                h2srvstream_headers(St),
                                                Chunks1,
                                                Nbytes,
                                                Clen,
                                                case al_truthy(UpdS) of
                                                    true -> al_wrap((Swin1 + Scons1));
                                                    false -> Swin1
                                                end,
                                                case al_truthy(UpdS) of
                                                    true -> 0;
                                                    false -> Scons1
                                                end
                                            ),
                                            case al_truthy(UpdS) of
                                                true -> (Writer ! h2wsendraw(acr_h2_frame_window_update(Sid, Scons1)));
                                                false -> nil
                                            end,
                                            h2srvstate_with_buffered(
                                                h2srvstate_with_streams(Ss1, al_put(h2srvstate_streams(Ss1), Sid, St1)),
                                                Nbuffered
                                            )
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Dispatch one validated incoming frame on a server connection; nil ends the connection.
% local
% !caps: (!io !actors !e)
% -spec srv_on_frame(h2srvstate(), h2frame(), fun((h2reqmap()) -> h2respmap())) -> h2srvstate() | nil.
srv_on_frame(Ss, Frame, Handler) ->
    Ftype = h2frame_ftype(Frame),
    Flags = h2frame_flags(Frame),
    Sid = h2frame_stream_id(Frame),
    Payload = h2frame_payload(Frame),
    Writer = h2srvstate_writer(Ss),
    case (h2srvstate_cont_sid(Ss) > 0) of
        true -> srv_on_continuation(Ss, Frame, Handler);
        false -> case ((not al_truthy(h2srvstate_got_settings(Ss))) andalso
            (not ((Ftype =:= 4) andalso ((Flags band 1) =:= 0)))) of
            true -> srv_goaway(Ss, 1, "first frame must be SETTINGS");
            false -> case (Ftype =:= 9) of
                true -> srv_goaway(Ss, 1, "unexpected CONTINUATION frame");
                false -> case (Ftype =:= 4) of
                    true -> case (not ((Flags band 1) =:= 0)) of
                        true -> Ss;
                        false -> srv_on_settings(Ss, Payload)
                    end;
                    false -> case (Ftype =:= 6) of
                        true -> case ((Flags band 1) =:= 0) of
                            true -> srv_send_ctl(Ss, acr_h2_frame_ping(Payload, true));
                            false -> Ss
                        end;
                        false -> case (Ftype =:= 8) of
                            true -> case (Sid =:= 0) of
                                true -> (Writer ! h2wwindowupdate(0, acr_h2_hpack:read_u31_be(Payload, 0))),
                                Ss;
                                false -> case al_truthy(srv_idle_p(Ss, Sid)) of
                                    true -> srv_goaway(Ss, 1, "WINDOW_UPDATE on idle stream");
                                    false -> case maps:is_key(Sid, h2srvstate_active(Ss)) of
                                        true -> (Writer ! h2wwindowupdate(Sid, acr_h2_hpack:read_u31_be(Payload, 0))),
                                        Ss;
                                        false -> Ss
                                    end
                                end
                            end;
                            false -> case (Ftype =:= 3) of
                                true -> case al_truthy(srv_idle_p(Ss, Sid)) of
                                    true -> srv_goaway(Ss, 1, "RST_STREAM on idle stream");
                                    false -> srv_on_rst(Ss, Sid)
                                end;
                                false -> case (Ftype =:= 7) of
                                    true -> (Writer ! h2wstop(nil)),
                                    srv_wake_reader(Ss),
                                    nil;
                                    false -> case (Ftype =:= 5) of
                                        true -> srv_goaway(Ss, 1, "PUSH_PROMISE from client");
                                        false -> case (Ftype =:= 1) of
                                            true -> srv_on_headers(Ss, Frame, Handler);
                                            false -> case (Ftype =:= 0) of
                                                true -> srv_on_data(Ss, Frame, Handler);
                                                false -> Ss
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

%% Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport.
% local
% !caps: (!io !actors)
% -spec srv_stop_conn_close(h2srvstate(), h2transport()) -> atom().
srv_stop_conn_close(Ss, Tr) ->
    Dl = al_wrap((acr_net:acr_monotonic_ns() + 3500000000)),
    W = h2srvstate_writer(Ss),
    Rep = self(),
    erlang:monitor(process, W),
    (W ! h2wgoawayandclose(h2srvstate_last_sid(Ss), 0, "server stopping", Rep)),
    Ok = receive
        _ ->
            case (from =:= W) of
                true -> res;
                false -> error(invalid_message)
            end;
        [down, P, _] when (P =:= W) -> nil
    after 3500 ->
        nil
    end,
    srv_wake_reader(Ss),
    srv_stop_workers(Ss),
    case al_truthy(Ok) of
        true -> stopped;
        false ->
            Rem = al_wrap(al_div(al_wrap((Dl - acr_net:acr_monotonic_ns())), 1000000)),
            acr_supervisor:unlink(W),
            acr_supervisor:exit_actor(W, kill),
            case (not al_truthy(transport_close(Tr, Rem))) of
                true ->
                    case Tr of
                        {h2actortransport, Rd, Wr} -> acr_supervisor:exit_actor(Wr, kill),
                        acr_supervisor:exit_actor(Rd, kill),
                        nil;
                        _ -> nil
                    end;
                false -> nil
            end,
            timeout
    end.

%% Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers.
% local
% !caps: (!io !actors !e)
% -spec h2_srv_coord_loop(h2srvstate(), h2transport(), fun((h2reqmap()) -> h2respmap())) -> atom().
h2_srv_coord_loop(Ss, Tr, Handler) ->
    receive
        _ -> srv_stop_conn_close(Ss, Tr);
        _ -> (h2srvstate_writer(Ss) ! h2wstop(nil)),
        srv_wake_reader(Ss),
        srv_stop_workers(Ss),
        eof;
        _ -> (h2srvstate_writer(Ss) ! h2wgoawayandclose(h2srvstate_last_sid(Ss), code, detail, nil)),
        srv_wake_reader(Ss),
        srv_stop_workers(Ss),
        'proto-err';
        _ -> _XarT18Tmp933 = srv_check_writer_flood(srv_apply_writer_ev(Ss, sid, kind)),
        case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
            true ->
                srv_stop_workers(Ss),
                closed;
            false ->
                R = _XarT18Tmp933,
                h2_srv_coord_loop(R, Tr, Handler)
        end;
        _ -> _XarT18Tmp933_1 = srv_check_writer_flood(srv_apply_writer_evs(Ss, evs)),
        case (_XarT18Tmp933_1 =:= nil orelse _XarT18Tmp933_1 =:= false) of
            true ->
                srv_stop_workers(Ss),
                closed;
            false ->
                R_1 = _XarT18Tmp933_1,
                h2_srv_coord_loop(R_1, Tr, Handler)
        end;
        _ -> h2_srv_coord_loop(
            h2srvstate_with_ctl_pending(Ss, acr_h2_hpack:fx_max(0, al_wrap((h2srvstate_ctl_pending(Ss) - 1)))),
            Tr,
            Handler
        );
        _ -> h2_srv_coord_loop(srv_worker_done(Ss, sid, w, reuse), Tr, Handler);
        [down, P, _] ->
            case maps:is_key(P, h2srvstate_workers(Ss)) of
                true -> h2_srv_coord_loop(srv_worker_down(Ss, P), Tr, Handler);
                false -> error(invalid_message)
            end;
        _ -> h2_srv_coord_loop(srv_worker_idle_exit(Ss, w), Tr, Handler);
        _ -> _XarT18Tmp933_2 = srv_on_frame(Ss, frame, Handler),
        case (_XarT18Tmp933_2 =:= nil orelse _XarT18Tmp933_2 =:= false) of
            true ->
                srv_stop_workers(Ss),
                closed;
            false ->
                R_2 = _XarT18Tmp933_2,
                h2_srv_coord_loop(srv_grant_credit(R_2), Tr, Handler)
        end
    end.

%% Run the HTTP/2 server protocol over a connected transport with explicit receive body and
%% concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
% !caps: (!io !actors !e)
% -spec acr_h2_serve_transport_opts(h2transport(), fun((h2reqmap()) -> h2respmap()), integer(), integer()) -> atom().
acr_h2_serve_transport_opts(Tr, Handler, MaxBody, MaxStreams) ->
    case transport_read_exact(Tr, "", 0, 24, 10000) of
        _ -> transport_close(Tr, 5000),
        'bad-preface';
        _ -> case (not (pref =:= acr_h2_preface())) of
            true ->
                transport_close(Tr, 5000),
                'bad-preface';
            false ->
                InitSettings = acr_h2_frame_settings([al_cons(3, MaxStreams), al_cons(4, 65535), al_cons(5, 16384), al_cons(6, acr_h2_max_header_list())]),
                OkW = transport_write_all(Tr, InitSettings, 10000),
                case (not al_truthy(OkW)) of
                    true ->
                        transport_close(Tr, 5000),
                        'write-err';
                    false ->
                        Coord = self(),
                        Writer = spawn(fun() -> al_apply(fun() -> h2_writer_loop(
        make_h2wstate(
            Tr,
            acr_h2_hpack_new(4096),
            65535,
            65535,
            16384,
            #{},
            nil,
            nil,
            Coord,
            nil,
            outbuf_new(),
            nil
        )
    ) end, nil) end),
                        _Lw = acr_supervisor:link(Writer),
                        Reader = spawn(fun() -> al_apply(fun() -> receive
        _ -> transport_watch(Tr),
        h2_srv_reader_loop(Tr, rest, roff, 16384, Coord, n);
        _ -> stopped
    end end, nil) end),
                        _Lr = acr_supervisor:link(Reader),
                        _Sr = (Reader ! h2rdcredit(acr_h2_reader_window())),
                        h2_srv_coord_loop(
                            make_h2srvstate(
                                Writer,
                                Reader,
                                acr_h2_hpack_new(4096),
                                #{},
                                #{},
                                0,
                                nil,
                                nil,
                                65535,
                                0,
                                0,
                                65535,
                                16384,
                                4096,
                                nil,
                                MaxBody,
                                MaxStreams,
                                0,
                                acr_h2_hpack:fx_max(acr_h2_max_conn_buffer(), MaxBody),
                                0,
                                0,
                                0,
                                #{},
                                nil,
                                #{},
                                0,
                                0
                            ),
                            Tr,
                            Handler
                        )
                end
        end;
        _ -> nil
    end.

%% Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2).
% !caps: (!io !actors !e)
% -spec acr_h2_serve_transport(h2transport(), fun((h2reqmap()) -> h2respmap())) -> atom().
acr_h2_serve_transport(Tr, Handler) ->
    acr_h2_serve_transport_opts(Tr, Handler, acr_h2_default_max_body(), 128).

%% Server manager actor tracking accepted connections; on stop it drains the accepter before
%% closing the listener so no accepted descriptor is ever orphaned.
% local
% !caps: (!io !actors !e)
% -spec h2_srv_mgr_loop(fun((h2reqmap()) -> h2respmap()), integer(), integer(), integer(), pid(), #{pid() => boolean()}) -> atom().
h2_srv_mgr_loop(Handler, Lfd, MaxBody, MaxStreams, Acc, Conns) ->
    Mself = self(),
    receive
        _ -> Cpid = spawn(fun() -> al_apply(fun() -> acr_h2_serve_transport_opts(acr_h2_tcp_transport(cfd), Handler, MaxBody, MaxStreams),
    (Mself ! h2mgrconndone(self())),
    done end, nil) end),
        h2_srv_mgr_loop(Handler, Lfd, MaxBody, MaxStreams, Acc, al_put(Conns, Cpid, true));
        _ -> h2_srv_mgr_loop(Handler, Lfd, MaxBody, MaxStreams, Acc, maps:remove(cpid, Conns));
        _ -> h2_srv_mgr_loop(Handler, Lfd, MaxBody, MaxStreams, Acc, Conns);
        _ -> (Acc ! h2acceptstop()),
        h2_srv_mgr_drain(),
        acr_net:acr_tcp_close(Lfd),
        stop_all_srv_conns(maps:keys(Conns)),
        ('reply-to' ! h2mgrstopped(Mself)),
        stopped
    end.

%% Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams.
% !caps: (!io !actors !e)
% -spec acr_h2_start_opts(integer(), fun((h2reqmap()) -> h2respmap()), integer(), integer()) -> h2server() | nil.
acr_h2_start_opts(Port, Handler, MaxBody, MaxStreams) ->
    _XarT18Tmp933 = acr_net:acr_tcp_listen_opt(Port),
    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
        true -> nil;
        false ->
            Lp = _XarT18Tmp933,
            Lfd = al_car(Lp),
            Bport = al_cdr(Lp),
            Mgr = spawn(fun() -> al_apply(fun() -> Mself = self(),
    Acc = spawn(fun() -> al_apply(fun() -> h2_accept_loop(Lfd, Mself) end, nil) end),
    h2_srv_mgr_loop(Handler, Lfd, MaxBody, MaxStreams, Acc, #{}) end, nil) end),
            make_h2server(Lfd, Bport, Mgr)
    end.

%% Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds.
% !caps: (!io !actors !e)
% -spec acr_h2_start(integer(), fun((h2reqmap()) -> h2respmap())) -> h2server() | nil.
acr_h2_start(Port, Handler) ->
    acr_h2_start_opts(Port, Handler, acr_h2_default_max_body(), 128).

%% Alias for acr-h2-start matching acr_http/acr_ws naming conventions.
% !caps: (!io !actors !e)
% -spec acr_h2_serve(integer(), fun((h2reqmap()) -> h2respmap())) -> h2server() | nil.
acr_h2_serve(Port, Handler) ->
    acr_h2_start(Port, Handler).

%% Return the bound TCP port of a running H2Server.
% -spec acr_h2_port(h2server()) -> integer().
acr_h2_port(Srv) ->
    h2server_port(Srv).

%% Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
%% listener, and notifies active connections before confirming.
% !caps: (!io !actors)
% -spec acr_h2_stop(h2server()) -> boolean().
acr_h2_stop(Srv) ->
    Me = self(),
    Mgr = h2server_mgr(Srv),
    (Mgr ! h2mgrstop(Me)),
    receive
        _ ->
            case (from =:= Mgr) of
                true -> true;
                false -> error(invalid_message)
            end
    after 10000 ->
        nil
    end.

%% Fail all pending client streams with res.
% local
% !caps: !actors
% -spec fail_all_cli_streams(#{integer() => h2clistream()}, list(integer()), pid(), h2result()) -> boolean().
fail_all_cli_streams(Streams, Ks, Cself, Res) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            Sid = al_car(Ks),
            St = maps:get(Sid, Streams, nil),
            (h2clistream_reply_to(St) ! {h2streamdone, Cself, Sid, Res}),
            fail_all_cli_streams(Streams, al_cdr(Ks), Cself, Res)
    end.

%% Fail all queued (never sent) client requests with res.
% local
% !caps: !actors
% -spec fail_cli_queue(list(h2cliqueued()), pid(), h2result()) -> boolean().
fail_cli_queue(Q, Cself, Res) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> true;
        false ->
            Item = al_car(Q),
            (h2cliqueued_reply_to(Item) ! {h2streamdone, Cself, h2cliqueued_sid(Item), Res}),
            fail_cli_queue(al_cdr(Q), Cself, Res)
    end.

%% Fail every live PING waiter with a nil answer.
% local
% !caps: !actors
% -spec fail_all_ping_waiters(#{string() => h2pingwait()}, list(string()), pid()) -> boolean().
fail_all_ping_waiters(Waiters, Ks, Cself) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> true;
        false ->
            W = maps:get(al_car(Ks), Waiters, nil),
            begin
                _XarT18Tmp933 = h2pingwait_reply_to(W),
                case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                    true -> nil;
                    false ->
                        Rt = _XarT18Tmp933,
                        (Rt ! {h2pingans, Cself, h2pingwait_token(W), nil})
                end
            end,
            fail_all_ping_waiters(Waiters, al_cdr(Ks), Cself)
    end.

%% Fail every stream, queued request, and PING waiter of a client connection.
% local
% !caps: !actors
% -spec cli_fail_everything(h2clistate(), h2result()) -> boolean().
cli_fail_everything(Cs, Res) ->
    Cself = self(),
    Streams = h2clistate_streams(Cs),
    Pings = h2clistate_pings(Cs),
    fail_all_cli_streams(Streams, maps:keys(Streams), Cself, Res),
    fail_cli_queue(h2clistate_queue(Cs), Cself, Res),
    fail_all_ping_waiters(Pings, maps:keys(Pings), Cself).

%% Tell this connection's reader to exit, so a reader parked on credit never outlives its
%% coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
% local
% !caps: !actors
% -spec cli_wake_reader(h2clistate()) -> boolean().
cli_wake_reader(Cs) ->
    (h2clistate_reader(Cs) ! h2rdstop()),
    true.

%% Send a connection error GOAWAY, fail everything, and end the coordinator (nil result).
% local
% !caps: !actors
% -spec cli_fatal(h2clistate(), integer(), string()) -> h2clistate() | nil.
cli_fatal(Cs, Code, Detail) ->
    (h2clistate_writer(Cs) ! h2wgoawayandclose(0, Code, Detail, nil)),
    cli_wake_reader(Cs),
    cli_fail_everything(Cs, {h2err, Detail}),
    nil.

%% Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
%% acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
%% answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
% local
% !caps: !actors
% -spec cli_ctl_reserve(h2clistate()) -> h2clistate() | nil.
cli_ctl_reserve(Cs) ->
    Nrecv = al_wrap((h2clistate_ctl_recv(Cs) + 1)),
    case ((h2clistate_ctl_pending(Cs) >= acr_h2_max_pending_ctl()) orelse
        (Nrecv > acr_h2_max_ctl_frames())) of
        true -> cli_fatal(Cs, 11, "control frame flood");
        false ->
            h2clistate_with_ctl_recv(
                h2clistate_with_ctl_pending(Cs, al_wrap((h2clistate_ctl_pending(Cs) + 1))),
                Nrecv
            )
    end.

%% Queue one reserved control reply for the writer.
% local
% !caps: !actors
% -spec cli_ctl_emit(h2clistate(), string()) -> h2clistate().
cli_ctl_emit(Cs, Wire) ->
    (h2clistate_writer(Cs) ! h2wsendctl(Wire)),
    Cs.

%% Reserve credit for one control reply and queue it.
% local
% !caps: !actors
% -spec cli_send_ctl(h2clistate(), string()) -> h2clistate() | nil.
cli_send_ctl(Cs, Wire) ->
    _XarT18Tmp933 = cli_ctl_reserve(Cs),
    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
        true -> nil;
        false ->
            Res = _XarT18Tmp933,
            cli_ctl_emit(Res, Wire)
    end.

%% Count one consumed frame and refill the reader's credit window in batches.
% local
% !caps: !actors
% -spec cli_grant_credit(h2clistate()) -> h2clistate().
cli_grant_credit(Cs) ->
    N = al_wrap((h2clistate_rd_consumed(Cs) + 1)),
    case (N < reader_refill()) of
        true -> h2clistate_with_rd_consumed(Cs, N);
        false ->
            (h2clistate_reader(Cs) ! h2rdcredit(N)),
            h2clistate_with_rd_consumed(Cs, 0)
    end.

%% Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams.
% local
% !caps: !actors
% -spec cli_dispatch(h2clistate()) -> h2clistate().
cli_dispatch(Cs) ->
    Q = h2clistate_queue(Cs),
    Streams = h2clistate_streams(Cs),
    case ((Q =:= nil orelse Q =:= []) orelse
        al_truthy(h2clistate_goaway_recvd(Cs)) orelse
        (al_len(Streams) >= h2clistate_peer_max_streams(Cs))) of
        true -> Cs;
        false ->
            Item = al_car(Q),
            Sid = h2cliqueued_sid(Item),
            St = make_h2clistream(
                h2cliqueued_reply_to(Item),
                h2cliqueued_method(Item),
                0,
                #{},
                nil,
                0,
                -1,
                65535,
                0,
                nil,
                0
            ),
            (h2clistate_writer(Cs) ! h2wsendreq(
    Sid,
    h2cliqueued_method(Item),
    h2cliqueued_path(Item),
    h2clistate_scheme(Cs),
    h2clistate_authority(Cs),
    h2cliqueued_headers(Item),
    h2cliqueued_body(Item)
)),
            cli_dispatch(
                h2clistate_with_last_sent(
                    h2clistate_with_streams(h2clistate_with_queue(Cs, al_cdr(Q)), al_put(Streams, Sid, St)),
                    Sid
                )
            )
    end.

%% Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot.
% local
% !caps: !actors
% -spec cli_stream_done(h2clistate(), integer(), h2result()) -> h2clistate().
cli_stream_done(Cs, Sid, Res) ->
    St = maps:get(Sid, h2clistate_streams(Cs), nil),
    (h2clistate_writer(Cs) ! h2wcancelstream(Sid)),
    (h2clistream_reply_to(St) ! {h2streamdone, self(), Sid, Res}),
    cli_dispatch(h2clistate_with_streams(Cs, maps:remove(Sid, h2clistate_streams(Cs)))).

%% Reset stream sid with err-code and fail its caller with an H2Err detail.
% local
% !caps: !actors
% -spec cli_stream_error(h2clistate(), integer(), integer(), string()) -> h2clistate().
cli_stream_error(Cs, Sid, ErrCode, Detail) ->
    (h2clistate_writer(Cs) ! h2wcancelandreset(Sid, ErrCode)),
    cli_stream_done(Cs, Sid, {h2err, Detail}).

%% Return t when sid is a stream this client never sent (or an even server-initiated ID).
% local
% -spec cli_idle_p(h2clistate(), integer()) -> boolean().
cli_idle_p(Cs, Sid) ->
    (((Sid band 1) =:= 0) orelse (Sid > h2clistate_last_sent(Cs))).

%% HEAD, 204 and 304 cannot carry content, regardless of their advertised length.
% local
% -spec cli_bodyless_p(h2clistream()) -> boolean().
cli_bodyless_p(St) ->
    ((h2clistream_method(St) =:= "HEAD") orelse
        (h2clistream_status(St) =:= 204) orelse
        (h2clistream_status(St) =:= 304)).

%% Only responses that can carry content must match a declared length.
% local
% -spec cli_clen_enforced(h2clistream()) -> boolean().
cli_clen_enforced(St) ->
    ((not al_truthy(cli_bodyless_p(St))) andalso (h2clistream_clen(St) >= 0)).

%% Finish stream sid with H2Ok after verifying the received body against content-length.
%% Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
% local
% !caps: !actors
% -spec cli_complete(h2clistate(), integer(), h2clistream(), #{string() => string()}) -> h2clistate().
cli_complete(Cs, Sid, St, Trailers) ->
    case (al_truthy(cli_clen_enforced(St)) andalso
        (not (h2clistream_clen(St) =:= h2clistream_recv_bytes(St)))) of
        true -> cli_stream_error(Cs, Sid, 1, "content-length mismatch");
        false ->
            (h2clistate_writer(Cs) ! h2wresetifopen(Sid, 8)),
            cli_stream_done(
                Cs,
                Sid,
                {h2ok, h2clistream_status(St), h2clistream_headers(St), bytes_concat(lists:reverse(h2clistream_body_chunks(St))), Sid, Trailers}
            )
    end.

%% Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it.
% local
% !caps: !actors
% -spec cli_on_response_headers(h2clistate(), integer(), h2clistream(), list({string(), string()}), boolean()) -> h2clistate().
cli_on_response_headers(Cs, Sid, St, Pairs, Es) ->
    Ph = parse_header_block(Pairs, 1),
    Status = h2parsedheaders_status(Ph),
    case (not (h2parsedheaders_err(Ph) =:= "")) of
        true -> cli_stream_error(Cs, Sid, 1, ("malformed response headers: " ++ h2parsedheaders_err(Ph)));
        false -> case (Status < 200) of
            true -> case (al_truthy(Es) orelse (Status =:= 101)) of
                true -> cli_stream_error(Cs, Sid, 1, "invalid interim response");
                false -> case (h2clistream_interim(St) >= 8) of
                    true -> cli_stream_error(Cs, Sid, 11, "too many interim responses");
                    false -> h2clistate_with_streams(
                        Cs,
                        al_put(h2clistate_streams(Cs), Sid, h2clistream_with_interim(St, al_wrap((h2clistream_interim(St) + 1))))
                    )
                end
            end;
            false -> St1 = make_h2clistream(
                h2clistream_reply_to(St),
                h2clistream_method(St),
                Status,
                h2parsedheaders_headers(Ph),
                h2clistream_body_chunks(St),
                h2clistream_recv_bytes(St),
                h2parsedheaders_clen(Ph),
                h2clistream_recv_win(St),
                h2clistream_recv_consumed(St),
                true,
                h2clistream_interim(St)
            ),
            case al_truthy(Es) of
                true -> cli_complete(Cs, Sid, St1, #{});
                false -> h2clistate_with_streams(Cs, al_put(h2clistate_streams(Cs), Sid, St1))
            end
        end
    end.

%% Handle trailing HEADERS: they must end the stream and hold no pseudo-headers.
% local
% !caps: !actors
% -spec cli_on_trailers(h2clistate(), integer(), h2clistream(), list({string(), string()}), boolean()) -> h2clistate().
cli_on_trailers(Cs, Sid, St, Pairs, Es) ->
    Ph = parse_header_block(Pairs, 2),
    case (not al_truthy(Es)) of
        true -> cli_stream_error(Cs, Sid, 1, "trailers without END_STREAM");
        false -> case (not (h2parsedheaders_err(Ph) =:= "")) of
            true -> cli_stream_error(Cs, Sid, 1, ("malformed trailers: " ++ h2parsedheaders_err(Ph)));
            false -> cli_complete(Cs, Sid, St, h2parsedheaders_headers(Ph))
        end
    end.

%% Decode a complete client header block (HPACK state stays in sync for closed streams too).
% local
% !caps: !actors
% -spec cli_finish_headers(h2clistate(), integer(), string(), boolean()) -> h2clistate() | nil.
cli_finish_headers(Cs, Sid, Hblock, Es) ->
    case acr_h2_hpack:hpack_decode_block(h2clistate_hpack(Cs), Hblock) of
        _ -> cli_fatal(Cs, 9, detail);
        _ -> Cs1 = h2clistate_with_hpack(Cs, hpack1),
        case (not maps:is_key(Sid, h2clistate_streams(Cs1))) of
            true -> Cs1;
            false ->
                St = maps:get(Sid, h2clistate_streams(Cs1), nil),
                case al_truthy(h2clistream_headers_done(St)) of
                    true -> cli_on_trailers(Cs1, Sid, St, pairs, Es);
                    false -> cli_on_response_headers(Cs1, Sid, St, pairs, Es)
                end
        end;
        _ -> nil
    end.

%% Clear any pending CONTINUATION accumulation.
% local
% -spec cli_clear_cont(h2clistate()) -> h2clistate().
cli_clear_cont(Cs) ->
    h2clistate_with_cont_es(h2clistate_with_cont_chunks(h2clistate_with_cont_sid(Cs, 0), nil), nil).

%% Handle a CONTINUATION frame while a header block is open on cont-sid.
% local
% !caps: !actors
% -spec cli_on_continuation(h2clistate(), h2frame()) -> h2clistate() | nil.
cli_on_continuation(Cs, Frame) ->
    ContSid = h2clistate_cont_sid(Cs),
    case ((not (h2frame_ftype(Frame) =:= 9)) orelse (not (h2frame_stream_id(Frame) =:= ContSid))) of
        true -> cli_fatal(Cs, 1, "expected CONTINUATION frame");
        false ->
            Chunks1 = al_cons(h2frame_payload(Frame), h2clistate_cont_chunks(Cs)),
            Eh = (not ((h2frame_flags(Frame) band 4) =:= 0)),
            case al_truthy(header_block_too_big(Chunks1)) of
                true -> cli_fatal(Cs, 11, "header block too large");
                false -> case (not al_truthy(Eh)) of
                    true -> h2clistate_with_cont_chunks(Cs, Chunks1);
                    false -> cli_finish_headers(
                        cli_clear_cont(Cs),
                        ContSid,
                        bytes_concat(lists:reverse(Chunks1)),
                        h2clistate_cont_es(Cs)
                    )
                end
            end
    end.

%% Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM.
% local
% !caps: !actors
% -spec cli_on_data(h2clistate(), h2frame()) -> h2clistate() | nil.
cli_on_data(Cs, Frame) ->
    Sid = h2frame_stream_id(Frame),
    Flags = h2frame_flags(Frame),
    Payload = h2frame_payload(Frame),
    Flen = al_len(Payload),
    Writer = h2clistate_writer(Cs),
    ConnWin = h2clistate_conn_win(Cs),
    case (Flen > ConnWin) of
        true -> cli_fatal(Cs, 3, "connection receive window exceeded");
        false ->
            Cwin1 = al_wrap((ConnWin - Flen)),
            Ccons1 = al_wrap((h2clistate_conn_consumed(Cs) + Flen)),
            UpdC = (Ccons1 >= 16384),
            Cs1 = h2clistate_with_conn_consumed(
                h2clistate_with_conn_win(
                    Cs,
                    case al_truthy(UpdC) of
                        true -> al_wrap((Cwin1 + Ccons1));
                        false -> Cwin1
                    end
                ),
                case al_truthy(UpdC) of
                    true -> 0;
                    false -> Ccons1
                end
            ),
            case al_truthy(UpdC) of
                true -> (Writer ! h2wsendraw(acr_h2_frame_window_update(0, Ccons1)));
                false -> nil
            end,
            case al_truthy(cli_idle_p(Cs1, Sid)) of
                true -> cli_fatal(Cs1, 1, "DATA on idle stream");
                false -> case (not maps:is_key(Sid, h2clistate_streams(Cs1))) of
                    true -> Cs1;
                    false -> St = maps:get(Sid, h2clistate_streams(Cs1), nil),
                    Data = acr_h2_hpack:strip_data_padding(Flags, Payload),
                    Nbytes = al_wrap((h2clistream_recv_bytes(St) + al_len(Data))),
                    Es = (not ((Flags band 1) =:= 0)),
                    Chunks1 = case (al_len(Data) =:= 0) of
                        true -> h2clistream_body_chunks(St);
                        false -> al_cons(Data, h2clistream_body_chunks(St))
                    end,
                    Swin1 = al_wrap((h2clistream_recv_win(St) - Flen)),
                    Scons1 = al_wrap((h2clistream_recv_consumed(St) + Flen)),
                    UpdS = ((not al_truthy(Es)) andalso (Scons1 >= 16384)),
                    St1 = make_h2clistream(
                        h2clistream_reply_to(St),
                        h2clistream_method(St),
                        h2clistream_status(St),
                        h2clistream_headers(St),
                        Chunks1,
                        Nbytes,
                        h2clistream_clen(St),
                        case al_truthy(UpdS) of
                            true -> al_wrap((Swin1 + Scons1));
                            false -> Swin1
                        end,
                        case al_truthy(UpdS) of
                            true -> 0;
                            false -> Scons1
                        end,
                        true,
                        h2clistream_interim(St)
                    ),
                    case (not al_truthy(h2clistream_headers_done(St))) of
                        true -> cli_stream_error(Cs1, Sid, 1, "DATA before response HEADERS");
                        false -> case (Flen > h2clistream_recv_win(St)) of
                            true -> cli_stream_error(Cs1, Sid, 3, "stream flow control error");
                            false -> case ((al_len(Data) > 0) andalso al_truthy(cli_bodyless_p(St))) of
                                true -> cli_stream_error(Cs1, Sid, 1, "DATA on bodyless response");
                                false -> case (Nbytes > h2clistate_max_body(Cs1)) of
                                    true -> cli_stream_error(Cs1, Sid, 8, "response body exceeds max-body");
                                    false -> case (al_truthy(cli_clen_enforced(St)) andalso (Nbytes > h2clistream_clen(St))) of
                                        true -> cli_stream_error(Cs1, Sid, 1, "content-length mismatch");
                                        false -> case al_truthy(Es) of
                                            true -> cli_complete(Cs1, Sid, St1, #{});
                                            false -> case al_truthy(UpdS) of
                                                true -> (Writer ! h2wsendraw(acr_h2_frame_window_update(Sid, Scons1)));
                                                false -> nil
                                            end,
                                            h2clistate_with_streams(Cs1, al_put(h2clistate_streams(Cs1), Sid, St1))
                                        end
                                    end
                                end
                            end
                        end
                    end
                end
            end
    end.

%% Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS.
% local
% !caps: !actors
% -spec cli_on_settings(h2clistate(), string()) -> h2clistate() | nil.
cli_on_settings(Cs, Payload) ->
    Ht0 = h2clistate_peer_hdr_tbl(Cs),
    Iw0 = h2clistate_peer_init_win(Cs),
    Sv = acr_h2_hpack:parse_settings_for_role(
        Payload,
        0,
        al_len(Payload),
        acr_h2_hpack:make_h2settingsvals(
            true,
            0,
            Ht0,
            Iw0,
            h2clistate_peer_max_frame(Cs),
            h2clistate_peer_max_streams(Cs),
            Ht0,
            Iw0
        ),
        true
    ),
    case (not al_truthy(acr_h2_hpack:h2settingsvals_ok(Sv))) of
        true -> cli_fatal(Cs, acr_h2_hpack:h2settingsvals_err_code(Sv), "invalid peer SETTINGS");
        false ->
            _XarT18Tmp933 = cli_ctl_reserve(Cs),
            case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                true -> nil;
                false ->
                    Acked = _XarT18Tmp933,
                    Writer = h2clistate_writer(Acked),
                    (Writer ! h2wpeersettings(
    acr_h2_hpack:h2settingsvals_max_frame(Sv),
    acr_h2_hpack:h2settingsvals_init_win(Sv),
    acr_h2_hpack:h2settingsvals_hdr_tbl(Sv),
    acr_h2_hpack:h2settingsvals_min_hdr_tbl(Sv),
    acr_h2_hpack:h2settingsvals_peak_init_win(Sv)
)),
                    cli_ctl_emit(Acked, acr_h2_frame_settings_ack()),
                    cli_dispatch(
                        h2clistate_with_got_settings(
                            h2clistate_with_peer_max_streams(
                                h2clistate_with_peer_hdr_tbl(
                                    h2clistate_with_peer_init_win(
                                        h2clistate_with_peer_max_frame(Acked, acr_h2_hpack:h2settingsvals_max_frame(Sv)),
                                        acr_h2_hpack:h2settingsvals_init_win(Sv)
                                    ),
                                    acr_h2_hpack:h2settingsvals_hdr_tbl(Sv)
                                ),
                                acr_h2_hpack:h2settingsvals_max_streams(Sv)
                            ),
                            true
                        )
                    )
            end
    end.

%% Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer.
% local
% !caps: !actors
% -spec fail_streams_after_goaway(h2clistate(), list(integer()), integer(), h2result()) -> h2clistate().
fail_streams_after_goaway(Cs, Ks, LastSid, Res) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Cs;
        false ->
            Sid = al_car(Ks),
            case (Sid > LastSid) of
                true ->
                    St = maps:get(Sid, h2clistate_streams(Cs), nil),
                    (h2clistate_writer(Cs) ! h2wcancelstream(Sid)),
                    (h2clistream_reply_to(St) ! {h2streamdone, self(), Sid, Res}),
                    fail_streams_after_goaway(
                        h2clistate_with_streams(Cs, maps:remove(Sid, h2clistate_streams(Cs))),
                        al_cdr(Ks),
                        LastSid,
                        Res
                    );
                false -> fail_streams_after_goaway(Cs, al_cdr(Ks), LastSid, Res)
            end
    end.

%% Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open.
% local
% !caps: !actors
% -spec cli_on_goaway(h2clistate(), string()) -> h2clistate().
cli_on_goaway(Cs, Payload) ->
    Lsid = acr_h2_hpack:read_u31_be(Payload, 0),
    Ecode = acr_h2_hpack:read_u32_be(Payload, 4),
    Dbg = case (al_len(Payload) > 8) of
        true -> al_sub(Payload, 8, al_len(Payload));
        false -> ""
    end,
    Res = {h2goawayerr, Lsid, Ecode, Dbg},
    Cs1 = fail_streams_after_goaway(Cs, maps:keys(h2clistate_streams(Cs)), Lsid, Res),
    fail_cli_queue(h2clistate_queue(Cs1), self(), Res),
    h2clistate_with_goaway_recvd(h2clistate_with_queue(Cs1, nil), true).

%% Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
%% a PING ACK.
% local
% !caps: !actors
% -spec cli_on_ping(h2clistate(), integer(), string()) -> h2clistate() | nil.
cli_on_ping(Cs, Flags, Payload) ->
    Pings = h2clistate_pings(Cs),
    case ((Flags band 1) =:= 0) of
        true -> cli_send_ctl(Cs, acr_h2_frame_ping(Payload, true));
        false -> case (not maps:is_key(Payload, Pings)) of
            true -> Cs;
            false -> W = maps:get(Payload, Pings, nil),
            begin
                _XarT18Tmp933 = h2pingwait_reply_to(W),
                case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
                    true -> nil;
                    false ->
                        Rt = _XarT18Tmp933,
                        (Rt ! {h2pingans, self(), h2pingwait_token(W), Payload})
                end
            end,
            h2clistate_with_pings(Cs, maps:remove(Payload, Pings))
        end
    end.

%% Dispatch one validated incoming frame on a client connection; nil ends the connection.
% local
% !caps: !actors
% -spec cli_on_frame(h2clistate(), h2frame()) -> h2clistate() | nil.
cli_on_frame(Cs, Frame) ->
    Ftype = h2frame_ftype(Frame),
    Flags = h2frame_flags(Frame),
    Sid = h2frame_stream_id(Frame),
    Payload = h2frame_payload(Frame),
    Writer = h2clistate_writer(Cs),
    case (h2clistate_cont_sid(Cs) > 0) of
        true -> cli_on_continuation(Cs, Frame);
        false -> case ((not al_truthy(h2clistate_got_settings(Cs))) andalso
            (not ((Ftype =:= 4) andalso ((Flags band 1) =:= 0)))) of
            true -> cli_fatal(Cs, 1, "first server frame must be SETTINGS");
            false -> case (Ftype =:= 9) of
                true -> cli_fatal(Cs, 1, "unexpected CONTINUATION frame");
                false -> case (Ftype =:= 4) of
                    true -> case (not ((Flags band 1) =:= 0)) of
                        true -> Cs;
                        false -> cli_on_settings(Cs, Payload)
                    end;
                    false -> case (Ftype =:= 6) of
                        true -> cli_on_ping(Cs, Flags, Payload);
                        false -> case (Ftype =:= 8) of
                            true -> case ((not (Sid =:= 0)) andalso al_truthy(cli_idle_p(Cs, Sid))) of
                                true -> cli_fatal(Cs, 1, "WINDOW_UPDATE on idle stream");
                                false -> (Writer ! h2wwindowupdate(Sid, acr_h2_hpack:read_u31_be(Payload, 0))),
                                Cs
                            end;
                            false -> case (Ftype =:= 3) of
                                true -> case al_truthy(cli_idle_p(Cs, Sid)) of
                                    true -> cli_fatal(Cs, 1, "RST_STREAM on idle stream");
                                    false -> case maps:is_key(Sid, h2clistate_streams(Cs)) of
                                        true -> (Writer ! h2wcancelstream(Sid)),
                                        cli_stream_done(Cs, Sid, {h2streamreset, Sid, acr_h2_hpack:read_u32_be(Payload, 0)});
                                        false -> Cs
                                    end
                                end;
                                false -> case (Ftype =:= 7) of
                                    true -> cli_on_goaway(Cs, Payload);
                                    false -> case (Ftype =:= 5) of
                                        true -> cli_fatal(Cs, 1, "PUSH_PROMISE received with ENABLE_PUSH=0");
                                        false -> case (Ftype =:= 1) of
                                            true -> case al_truthy(cli_idle_p(Cs, Sid)) of
                                                true -> cli_fatal(Cs, 1, "HEADERS on idle stream");
                                                false ->
                                                    Frag = acr_h2_hpack:strip_headers_envelope(Flags, Payload),
                                                    Es = (not ((Flags band 1) =:= 0)),
                                                    Eh = (not ((Flags band 4) =:= 0)),
                                                    case (not al_truthy(Eh)) of
                                                        true -> h2clistate_with_cont_es(h2clistate_with_cont_chunks(h2clistate_with_cont_sid(Cs, Sid), [Frag]), Es);
                                                        false -> cli_finish_headers(Cs, Sid, Frag, Es)
                                                    end
                                            end;
                                            false -> case (Ftype =:= 0) of
                                                true -> cli_on_data(Cs, Frame);
                                                false -> Cs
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

%% Queue a new request with the next stream ID (sent as soon as a concurrency slot is free).
% local
% !caps: !actors
% -spec cli_on_req(h2clistate(), pid(), string(), string(), #{string() => string()}, string()) -> h2clistate().
cli_on_req(Cs, ReplyTo, Method, Path, Headers, Body) ->
    Sid = h2clistate_next_sid(Cs),
    Cself = self(),
    case (al_truthy(h2clistate_goaway_recvd(Cs)) orelse
        (Sid > 2147483647) orelse
        (al_len(h2clistate_queue(Cs)) >= 4096)) of
        true ->
            (ReplyTo ! {h2streamstarted, Cself, -1}),
            Cs;
        false ->
            (ReplyTo ! {h2streamstarted, Cself, Sid}),
            cli_dispatch(
                h2clistate_with_next_sid(
                    h2clistate_with_queue(
                        Cs,
                        (h2clistate_queue(Cs) ++ [make_h2cliqueued(Sid, ReplyTo, Method, Path, Headers, Body)])
                    ),
                    al_wrap((Sid + 2))
                )
            )
    end.

%% Return t when q holds a queued request for sid.
% local
% -spec cli_queue_has(list(h2cliqueued()), integer()) -> boolean().
cli_queue_has(Q, Sid) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> nil;
        false -> case (h2cliqueued_sid(al_car(Q)) =:= Sid) of
            true -> true;
            false -> cli_queue_has(al_cdr(Q), Sid)
        end
    end.

%% Remove the queued request for sid from q.
% local
% -spec cli_queue_remove(list(h2cliqueued()), integer(), list(h2cliqueued())) -> list(h2cliqueued()).
cli_queue_remove(Q, Sid, Acc) ->
    case (Q =:= nil orelse Q =:= []) of
        true -> lists:reverse(Acc);
        false -> case (h2cliqueued_sid(al_car(Q)) =:= Sid) of
            true -> cli_queue_remove(al_cdr(Q), Sid, Acc);
            false -> cli_queue_remove(al_cdr(Q), Sid, al_cons(al_car(Q), Acc))
        end
    end.

%% Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request.
% local
% !caps: !actors
% -spec cli_cancel_stream(h2clistate(), integer(), integer()) -> h2clistate().
cli_cancel_stream(Cs, Sid, ErrCode) ->
    case maps:is_key(Sid, h2clistate_streams(Cs)) of
        true -> (h2clistate_writer(Cs) ! h2wcancelandreset(Sid, ErrCode)),
        cli_dispatch(h2clistate_with_streams(Cs, maps:remove(Sid, h2clistate_streams(Cs))));
        false -> h2clistate_with_queue(Cs, cli_queue_remove(h2clistate_queue(Cs), Sid, nil))
    end.

%% Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none.
% local
% -spec cli_oldest_stale_ping(#{string() => h2pingwait()}, list(string()), string() | nil, integer()) -> string() | nil.
cli_oldest_stale_ping(Pings, Ks, BestK, BestTok) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> BestK;
        false ->
            K = al_car(Ks),
            W = maps:get(K, Pings, nil),
            Tok = h2pingwait_token(W),
            case (al_null(h2pingwait_reply_to(W)) andalso
                ((BestK =:= nil orelse BestK =:= []) orelse (Tok < BestTok))) of
                true -> cli_oldest_stale_ping(Pings, al_cdr(Ks), K, Tok);
                false -> cli_oldest_stale_ping(Pings, al_cdr(Ks), BestK, BestTok)
            end
    end.

%% Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
%% prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
%% fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
% local
% !caps: !actors
% -spec cli_on_ping_req(h2clistate(), pid(), string()) -> h2clistate().
cli_on_ping_req(Cs, ReplyTo, Opaque8) ->
    Pings0 = h2clistate_pings(Cs),
    Cself = self(),
    Tok = h2clistate_ping_seq(Cs),
    Evict = case ((not maps:is_key(Opaque8, Pings0)) andalso (al_len(Pings0) >= 64)) of
        true -> cli_oldest_stale_ping(Pings0, maps:keys(Pings0), nil, 0);
        false -> nil
    end,
    Pings = case (Evict =:= nil orelse Evict =:= []) of
        true -> Pings0;
        false -> maps:remove(Evict, Pings0)
    end,
    case (maps:is_key(Opaque8, Pings) orelse (al_len(Pings) >= 64)) of
        true ->
            (ReplyTo ! {h2pingstarted, Cself, -1}),
            Cs;
        false ->
            (h2clistate_writer(Cs) ! h2wsendraw(acr_h2_frame_ping(Opaque8, nil))),
            (ReplyTo ! {h2pingstarted, Cself, Tok}),
            h2clistate_with_ping_seq(
                h2clistate_with_pings(Cs, al_put(Pings, Opaque8, make_h2pingwait(Tok, ReplyTo))),
                al_wrap((Tok + 1))
            )
    end.

%% Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone.
% local
% -spec cli_ping_cancel_loop(#{string() => h2pingwait()}, list(string()), integer()) -> #{string() => h2pingwait()}.
cli_ping_cancel_loop(Pings, Ks, Tok) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Pings;
        false ->
            W = maps:get(al_car(Ks), Pings, nil),
            case (h2pingwait_token(W) =:= Tok) of
                true -> al_put(Pings, al_car(Ks), make_h2pingwait(Tok, nil));
                false -> cli_ping_cancel_loop(Pings, al_cdr(Ks), Tok)
            end
    end.

%% Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY.
% local
% !caps: !actors
% -spec h2_cli_coord_loop(h2clistate()) -> atom().
h2_cli_coord_loop(Cs) ->
    Cself = self(),
    Writer = h2clistate_writer(Cs),
    receive
        {h2clireq, ReplyTo, Method, Path, Headers, Body} -> h2_cli_coord_loop(cli_on_req(Cs, ReplyTo, Method, Path, Headers, Body));
        {h2cliping, ReplyTo_1, Opaque8} -> h2_cli_coord_loop(cli_on_ping_req(Cs, ReplyTo_1, Opaque8));
        {h2clipingcancel, Tok} -> Pings = h2clistate_pings(Cs),
        h2_cli_coord_loop(h2clistate_with_pings(Cs, cli_ping_cancel_loop(Pings, maps:keys(Pings), Tok)));
        {h2clireset, ReplyTo_2, Sid, ErrCode} -> Known = case maps:is_key(Sid, h2clistate_streams(Cs)) of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                cli_queue_has(h2clistate_queue(Cs), Sid)
        end,
        (ReplyTo_2 ! {h2resetans, Cself, Known}),
        h2_cli_coord_loop(cli_cancel_stream(Cs, Sid, ErrCode));
        {h2clicancel, Sid_1} -> h2_cli_coord_loop(cli_cancel_stream(Cs, Sid_1, 8));
        {h2cliwriterev, Sid_2, Kind} -> case ((Kind =:= 1) andalso maps:is_key(Sid_2, h2clistate_streams(Cs))) of
            true -> h2_cli_coord_loop(cli_stream_done(Cs, Sid_2, {h2streamreset, Sid_2, 3}));
            false -> h2_cli_coord_loop(Cs)
        end;
        {h2clictlack} -> h2_cli_coord_loop(h2clistate_with_ctl_pending(Cs, acr_h2_hpack:fx_max(0, al_wrap((h2clistate_ctl_pending(Cs) - 1)))));
        {h2cliclose, ReplyTo_3} -> erlang:monitor(process, Writer),
        (Writer ! h2wgoawayandclose(0, 0, "client close", nil)),
        ClosedOk = receive
            [down, P, _] when (P =:= Writer) -> true
        after 2000 ->
            nil
        end,
        cli_wake_reader(Cs),
        cli_fail_everything(Cs, {h2err, "client closed"}),
        (ReplyTo_3 ! {h2closeans, Cself, ClosedOk}),
        closed;
        {h2cliineof} -> (Writer ! h2wstop(nil)),
        cli_wake_reader(Cs),
        cli_fail_everything(Cs, {h2err, "connection closed"}),
        eof;
        {h2cliinerr, Code, Detail} -> (Writer ! h2wgoawayandclose(0, Code, Detail, nil)),
        cli_wake_reader(Cs),
        cli_fail_everything(Cs, {h2err, Detail}),
        'proto-err';
        {h2cliinframe, Frame} -> _XarT18Tmp933 = cli_on_frame(Cs, Frame),
        case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
            true -> closed;
            false ->
                R = _XarT18Tmp933,
                h2_cli_coord_loop(cli_grant_credit(R))
        end
    end.

%% Establish an HTTP/2 client connection over a transport with an explicit response body bound;
%% the coordinator owns its writer (to receive stream lifecycle events) and reader.
% !caps: (!io !actors)
% -spec acr_h2_connect_transport_opts(h2transport(), string(), string(), integer()) -> h2client() | nil.
acr_h2_connect_transport_opts(Tr, Authority, Scheme, MaxBody) ->
    InitWire = (acr_h2_preface() ++ acr_h2_frame_settings([al_cons(2, 0), al_cons(4, 65535), al_cons(5, 16384), al_cons(6, acr_h2_max_header_list())])),
    Ok = transport_write_all(Tr, InitWire, 10000),
    case (not al_truthy(Ok)) of
        true ->
            transport_close(Tr, 5000),
            nil;
        false ->
            Coord = spawn(fun() -> al_apply(fun() -> Cself = self(),
    Writer = spawn(fun() -> al_apply(fun() -> h2_writer_loop(
        make_h2wstate(
            Tr,
            acr_h2_hpack_new(4096),
            65535,
            65535,
            16384,
            #{},
            nil,
            nil,
            nil,
            Cself,
            outbuf_new(),
            nil
        )
    ) end, nil) end),
    Reader = spawn(fun() -> al_apply(fun() -> transport_watch(Tr),
    h2_cli_reader_loop(Tr, "", 0, 16384, Cself, acr_h2_reader_window()) end, nil) end),
    h2_cli_coord_loop(
        make_h2clistate(
            Writer,
            Reader,
            Authority,
            Scheme,
            1,
            0,
            acr_h2_hpack_new(4096),
            #{},
            nil,
            #{},
            0,
            0,
            nil,
            nil,
            65535,
            0,
            65535,
            16384,
            4096,
            2147483647,
            nil,
            nil,
            MaxBody,
            0,
            0,
            0
        )
    ) end, nil) end),
            make_h2client(Coord, Authority, Scheme)
    end.

%% Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2).
% !caps: (!io !actors)
% -spec acr_h2_connect_transport(h2transport(), string(), string()) -> h2client() | nil.
acr_h2_connect_transport(Tr, Authority, Scheme) ->
    acr_h2_connect_transport_opts(Tr, Authority, Scheme, acr_h2_default_max_body()).

%% Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound.
% !caps: (!io !actors)
% -spec acr_h2_connect_opts(string(), integer(), integer()) -> h2client() | nil.
acr_h2_connect_opts(Host, Port, MaxBody) ->
    _XarT18Tmp933 = acr_net:acr_tcp_connect_opt(Host, Port, 10000),
    case (_XarT18Tmp933 =:= nil orelse _XarT18Tmp933 =:= false) of
        true -> nil;
        false ->
            Fd = _XarT18Tmp933,
            acr_h2_connect_transport_opts(
                acr_h2_tcp_transport(Fd),
                (Host ++ ":" ++ al_str(Port)),
                "http",
                MaxBody
            )
    end.

%% Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP.
% !caps: (!io !actors)
% -spec acr_h2_connect(string(), integer()) -> h2client() | nil.
acr_h2_connect(Host, Port) ->
    acr_h2_connect_opts(Host, Port, acr_h2_default_max_body()).

%% Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit).
% @macro
def_h2_coord_await(Name, ExtraParams, ExtraArgs, RetTy, Pat, Guard, OkExpr, DeadExpr, TmoExpr) ->
    ['def-', Name, ([[coord, [pid, h2clientcmd]]] ++ ExtraParams ++ [[slice, i64]] ++ [['rem', i64]]), '->', RetTy, '!actors', ['let*', [[w, ['cond', [['fx<=', 'rem', 0], 0], [['fx<', 'rem', slice], 'rem'], [true, slice]]], [got, ['recv-match', [Pat, ':when', Guard, [cons, true, OkExpr]], [[':after', w], [cons, nil, TmoExpr]]]]], ['cond', [[car, got], [cdr, got]], [['fx<=', ['fx-', 'rem', w], 0], TmoExpr], [['__acr_rt_pid_alive', coord], ([Name] ++ [coord] ++ ExtraArgs ++ [['if', ['fx<', slice, 250], ['fx*', slice, 2], 500]] ++ [['fx-', 'rem', w]])], [true, ['recv-match', [Pat, ':when', Guard, OkExpr], [[':after', 0], DeadExpr]]]]]].

%% Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout).
% !caps: !actors
% -spec acr_h2_request_async(h2client(), string(), string(), #{string() => string()}, string()) -> h2streamhandle().
acr_h2_request_async(Client, Method, Path, Headers, Body) ->
    acr_h2_request_async_within(Client, Method, Path, Headers, Body, 10000).

%% acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead.
% !caps: !actors
% -spec acr_h2_request_async_within(h2client(), string(), string(), #{string() => string()}, string(), integer()) -> h2streamhandle().
acr_h2_request_async_within(Client, Method, Path, Headers, Body, AdmitMs) ->
    Coord = h2client_coord(Client),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> make_h2streamhandle(-1, Coord);
        false ->
            (Coord ! {h2clireq, self(), Method, Path, Headers, Body}),
            make_h2streamhandle(h2_await_started(Coord, 25, acr_h2_hpack:fx_max(AdmitMs, 0)), Coord)
    end.

%% Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies.
% !caps: !actors
% -spec acr_h2_await(h2streamhandle(), integer()) -> h2result().
acr_h2_await(Handle, TimeoutMs) ->
    Sid = h2streamhandle_stream_id(Handle),
    Coord = h2streamhandle_coord(Handle),
    case (Sid < 0) of
        true -> {h2err, "stream failed to start"};
        false -> case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
            true -> receive
                {h2streamdone, From, Rsid, Res} when ((From =:= Coord) andalso (Rsid =:= Sid)) -> Res
            after 0 ->
                {h2err, "connection closed"}
            end;
            false -> h2_await_done(Coord, Sid, 25, acr_h2_hpack:fx_max(TimeoutMs, 0))
        end
    end.

%% Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued).
% !caps: !actors
% -spec acr_h2_request_timeout(h2client(), string(), string(), #{string() => string()}, string(), integer()) -> h2result().
acr_h2_request_timeout(Client, Method, Path, Headers, Body, TimeoutMs) ->
    H = acr_h2_request_async(Client, Method, Path, Headers, Body),
    R = acr_h2_await(H, TimeoutMs),
    case R of
        {h2err, D} -> case ((D =:= "request timeout") andalso (h2streamhandle_stream_id(H) >= 0)) of
            true -> (h2streamhandle_coord(H) ! {h2clicancel, h2streamhandle_stream_id(H)});
            false -> nil
        end,
        R;
        _ -> R
    end.

%% Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result.
% !caps: !actors
% -spec acr_h2_request(h2client(), string(), string(), #{string() => string()}, string()) -> h2result().
acr_h2_request(Client, Method, Path, Headers, Body) ->
    acr_h2_request_timeout(Client, Method, Path, Headers, Body, 30000).

%% Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead.
% !caps: !actors
% -spec acr_h2_reset_stream(h2client(), integer(), integer()) -> boolean().
acr_h2_reset_stream(Client, StreamId, ErrCode) ->
    Coord = h2client_coord(Client),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> nil;
        false ->
            (Coord ! {h2clireset, self(), StreamId, ErrCode}),
            h2_await_reset(Coord, 25, 5000)
    end.

%% Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer.
% !caps: !actors
% -spec acr_h2_cancel_stream(h2client(), integer()) -> boolean().
acr_h2_cancel_stream(Client, StreamId) ->
    (h2client_coord(Client) ! {h2clicancel, StreamId}),
    true.

%% Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died.
% !caps: !actors
% -spec acr_h2_ping(h2client(), string(), integer()) -> string() | nil.
acr_h2_ping(Client, Opaque8, TimeoutMs) ->
    Coord = h2client_coord(Client),
    case ((not (al_len(Opaque8) =:= 8)) orelse (not al_truthy(a___acr_rt_pid_alive(Coord)))) of
        true -> nil;
        false ->
            (Coord ! {h2cliping, self(), Opaque8}),
            Tok = h2_await_ping_tok(Coord, 25, 5000),
            case (Tok < 0) of
                true -> nil;
                false ->
                    Ans = h2_await_ping_ans(Coord, Tok, 25, acr_h2_hpack:fx_max(TimeoutMs, 0)),
                    case (Ans =:= nil orelse Ans =:= []) of
                        true ->
                            (Coord ! {h2clipingcancel, Tok}),
                            nil;
                        false -> Ans
                    end
            end
    end.

%% Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport.
% !caps: !actors
% -spec acr_h2_close(h2client()) -> boolean().
acr_h2_close(Client) ->
    Me = self(),
    Coord = h2client_coord(Client),
    case (not al_truthy(a___acr_rt_pid_alive(Coord))) of
        true -> nil;
        false ->
            erlang:monitor(process, Coord),
            (Coord ! {h2cliclose, Me}),
            receive
                {h2closeans, From, Ok} when (From =:= Coord) -> receive
                    [down, P, _] when (P =:= Coord) -> true
                after 5000 ->
                    nil
                end,
                Ok;
                [down, P_1, _] when (P_1 =:= Coord) -> nil
            after 5000 ->
                nil
            end
    end.

al_toplevel() ->
    def_h2_coord_await(
        'h2-await-started',
        nil,
        nil,
        i64,
        h2streamstarted(from, s),
        (from =:= coord),
        s,
        -1,
        -1
    ),
    def_h2_coord_await(
        'h2-await-done',
        (sid(i64))(),
        sid(),
        h2result,
        h2streamdone(from, rsid, res),
        ((from =:= coord) andalso (rsid =:= sid)),
        res,
        h2err("connection closed"),
        h2err("request timeout")
    ),
    def_h2_coord_await(
        'h2-await-reset',
        nil,
        nil,
        bool,
        h2resetans(from, ok),
        (from =:= coord),
        ok,
        nil,
        nil
    ),
    def_h2_coord_await(
        'h2-await-ping-tok',
        nil,
        nil,
        i64,
        h2pingstarted(from, tk),
        (from =:= coord),
        tk,
        -1,
        -1
    ),
    def_h2_coord_await(
        'h2-await-ping-ans',
        (tok(i64))(),
        tok(),
        a__p(str),
        h2pingans(from, tk, ans),
        ((from =:= coord) andalso (tk =:= tok)),
        ans,
        nil,
        nil
    ).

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

