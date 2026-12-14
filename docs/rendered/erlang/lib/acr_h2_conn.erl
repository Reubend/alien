% [Alien pure view (erlang) | 96 fns, 16 structs | 31 effectful]
-module(acr_h2_conn).
-export([reader_refill/0, parse_header_block/2, map_to_header_pairs/3, drop_pending_stream/3, adjust_stream_wins/3, stream_wins_overflow_p/2, writer_ack/1, writer_ack_close/2, outbuf_new/0, outbuf_push/2, outbuf_defer/2, outbuf_drop_bytes/1, outbuf_wire/1, outbuf_fits_p/3, outbuf_full_p/2, outbuf_data_limit/3, outbuf_idle_p/1, reader_await_credit/1, header_block_too_big/1, active_set/3, active_clear/3, srv_idle_p/2, srv_wake_reader/1, srv_goaway/3, srv_drop_stream/2, srv_send_ctl/2, srv_grant_credit/1, srv_reset_stream/3, srv_reset_stream_checked/3, srv_check_writer_flood/1, srv_apply_writer_ev/3, srv_apply_writer_evs/2, srv_await_slot/2, srv_clear_cont/1, srv_note_open/1, srv_on_rst/2, srv_on_settings/2, stop_all_srv_conns/1, h2_srv_mgr_drain/0, h2_accept_loop/2, srv_pool_cap/1, srv_small_job_p/2, srv_worker_take/1, srv_worker_assign/3, srv_worker_cancel/2, srv_worker_done/4, srv_worker_down/2, srv_worker_idle_exit/2, srv_worker_verdict/3, srv_stop_workers/1, resp_hpack_encode/4, srv_send_resp/5]).

%% Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx.
-record(h2resphpcache, {st, hdrs, hp, blk}).

%% Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window.
-record(h2pendingdata, {sid, data, off, end_stream}).

%% Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
%% write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
-record(h2outbuf, {chunks, bytes, frames, evs}).

%% Per-stream server receive assembly state (clen is -1 when no content-length was received).
-record(h2srvstream, {method, path, scheme, authority, headers, body_chunks, recv_bytes, clen, recv_win, recv_consumed}).

%% Complete server connection coordinator state; active maps a stream ID to a bit set
%% (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
%% the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
%% control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
%% received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
%% workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
%% -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
%% the pooled idle workers, and wsid maps a running stream to its worker.
-record(h2srvstate, {writer, reader, hpack, streams, active, cont_sid, cont_chunks, cont_es, conn_win, conn_consumed, last_sid, peer_init_win, peer_max_frame, peer_hdr_tbl, got_settings, max_body, max_streams, buffered, buf_max, ctl_pending, ctl_recv, rd_consumed, workers, idle, wsid, streams_opened, rst_recv}).

%% Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
%% and clen is the declared content-length or -1.
-record(h2parsedheaders, {err, method, path, scheme, authority, status, headers, clen}).

%% Result of reading one full validated frame from a transport with leftover cursor (rest, off).
-record(readframeres, {tag, frame, err_code, err_detail, rest, off}).

%% Commands accepted by a connection's dedicated writer actor.
%% -type h2writercmd() :: {h2wsendraw, string()} | {h2wsendctl, string()} | {h2wopenstream, integer()} | {h2wsendreq, integer(), string(), string(), string(), string(), #{string() => string()}, string()} | {h2wsendresp, integer(), integer(), #{string() => string()}, string()} | {h2wsendinfo, integer(), #{string() => string()}} | {h2wwindowupdate, integer(), integer()} | {h2wpeersettings, integer(), integer(), integer(), integer(), integer()} | {h2wcancelstream, integer()} | {h2wcancelandreset, integer(), integer()} | {h2wresetifopen, integer(), integer()} | {h2wgoaway, integer(), integer(), string()} | {h2wgoawayandclose, integer(), integer(), string(), pid() | nil} | {h2wstop, pid() | nil}.

%% Synchronous completion acknowledgement from the writer actor on shutdown.
%% -type h2writerack() :: {h2wdone, pid()} | {h2wcloseresult, pid(), boolean()}.

%% Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
%% coordinator's verdict on a finished job (pooled for reuse), or exit.
%% -type h2workermsg() :: {h2wkrun, integer(), string(), string(), string(), string(), #{string() => string()}, #{string() => string()}, string()} | {h2wkpooled} | {h2wkstop}.

%% Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
%% H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
%% worker); H2SrvWorkerIdleExit asks to retire an idle worker.
%% -type h2srvcoordmsg() :: {h2srvinframe, h2frame()} | {h2srvinerr, integer(), string()} | {h2srvineof} | {h2srvwriterev, integer(), integer()} | {h2srvwriterevs, list(integer())} | {h2srvctlack} | {h2srvworkerdone, integer(), pid(), boolean()} | {h2srvworkeridleexit, pid()} | {h2srvstopconn}.

%% Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
%% so a flood cannot grow the coordinator mailbox without limit.
%% -type h2readermsg() :: {h2rdcredit, integer()} | {h2rdstop}.

%% Messages handled by the server manager / connection tracker actor.
%% -type h2srvmgrmsg() :: {h2mgraccept, integer()} | {h2mgraccepterdone} | {h2mgrconndone, pid()} | {h2mgrstop, pid()}.

%% Reply from the server manager confirming shutdown.
%% -type h2srvmgrreply() :: {h2mgrstopped, pid()}.

%% Stop request for the server accept loop actor.
%% -type h2acceptmsg() :: {h2acceptstop}.

%% Result of reading exact byte count from a transport with leftover cursor (rest, off).
%% -type h2exactres() :: {h2exactok, string(), string(), integer()} | {h2exacteof}.

% module acr_h2_conn

make_h2resphpcache(St, Hdrs, Hp, Blk) -> #h2resphpcache{st = St, hdrs = Hdrs, hp = Hp, blk = Blk}.
h2resphpcache_p(X) -> is_record(X, h2resphpcache).
h2resphpcache_st(#h2resphpcache{st = Val}) -> Val.
h2resphpcache_with_st(Rec, Val) -> Rec#h2resphpcache{st = Val}.
h2resphpcache_hdrs(#h2resphpcache{hdrs = Val}) -> Val.
h2resphpcache_with_hdrs(Rec, Val) -> Rec#h2resphpcache{hdrs = Val}.
h2resphpcache_hp(#h2resphpcache{hp = Val}) -> Val.
h2resphpcache_with_hp(Rec, Val) -> Rec#h2resphpcache{hp = Val}.
h2resphpcache_blk(#h2resphpcache{blk = Val}) -> Val.
h2resphpcache_with_blk(Rec, Val) -> Rec#h2resphpcache{blk = Val}.

make_h2pendingdata(Sid, Data, Off, EndStream) -> #h2pendingdata{sid = Sid, data = Data, off = Off, end_stream = EndStream}.
h2pendingdata_p(X) -> is_record(X, h2pendingdata).
h2pendingdata_sid(#h2pendingdata{sid = Val}) -> Val.
h2pendingdata_with_sid(Rec, Val) -> Rec#h2pendingdata{sid = Val}.
h2pendingdata_data(#h2pendingdata{data = Val}) -> Val.
h2pendingdata_with_data(Rec, Val) -> Rec#h2pendingdata{data = Val}.
h2pendingdata_off(#h2pendingdata{off = Val}) -> Val.
h2pendingdata_with_off(Rec, Val) -> Rec#h2pendingdata{off = Val}.
h2pendingdata_end_stream(#h2pendingdata{end_stream = Val}) -> Val.
h2pendingdata_with_end_stream(Rec, Val) -> Rec#h2pendingdata{end_stream = Val}.

make_h2outbuf(Chunks, Bytes, Frames, Evs) -> #h2outbuf{chunks = Chunks, bytes = Bytes, frames = Frames, evs = Evs}.
h2outbuf_p(X) -> is_record(X, h2outbuf).
h2outbuf_chunks(#h2outbuf{chunks = Val}) -> Val.
h2outbuf_with_chunks(Rec, Val) -> Rec#h2outbuf{chunks = Val}.
h2outbuf_bytes(#h2outbuf{bytes = Val}) -> Val.
h2outbuf_with_bytes(Rec, Val) -> Rec#h2outbuf{bytes = Val}.
h2outbuf_frames(#h2outbuf{frames = Val}) -> Val.
h2outbuf_with_frames(Rec, Val) -> Rec#h2outbuf{frames = Val}.
h2outbuf_evs(#h2outbuf{evs = Val}) -> Val.
h2outbuf_with_evs(Rec, Val) -> Rec#h2outbuf{evs = Val}.

make_h2srvstream(Method, Path, Scheme, Authority, Headers, BodyChunks, RecvBytes, Clen, RecvWin, RecvConsumed) -> #h2srvstream{method = Method, path = Path, scheme = Scheme, authority = Authority, headers = Headers, body_chunks = BodyChunks, recv_bytes = RecvBytes, clen = Clen, recv_win = RecvWin, recv_consumed = RecvConsumed}.
h2srvstream_p(X) -> is_record(X, h2srvstream).
h2srvstream_method(#h2srvstream{method = Val}) -> Val.
h2srvstream_with_method(Rec, Val) -> Rec#h2srvstream{method = Val}.
h2srvstream_path(#h2srvstream{path = Val}) -> Val.
h2srvstream_with_path(Rec, Val) -> Rec#h2srvstream{path = Val}.
h2srvstream_scheme(#h2srvstream{scheme = Val}) -> Val.
h2srvstream_with_scheme(Rec, Val) -> Rec#h2srvstream{scheme = Val}.
h2srvstream_authority(#h2srvstream{authority = Val}) -> Val.
h2srvstream_with_authority(Rec, Val) -> Rec#h2srvstream{authority = Val}.
h2srvstream_headers(#h2srvstream{headers = Val}) -> Val.
h2srvstream_with_headers(Rec, Val) -> Rec#h2srvstream{headers = Val}.
h2srvstream_body_chunks(#h2srvstream{body_chunks = Val}) -> Val.
h2srvstream_with_body_chunks(Rec, Val) -> Rec#h2srvstream{body_chunks = Val}.
h2srvstream_recv_bytes(#h2srvstream{recv_bytes = Val}) -> Val.
h2srvstream_with_recv_bytes(Rec, Val) -> Rec#h2srvstream{recv_bytes = Val}.
h2srvstream_clen(#h2srvstream{clen = Val}) -> Val.
h2srvstream_with_clen(Rec, Val) -> Rec#h2srvstream{clen = Val}.
h2srvstream_recv_win(#h2srvstream{recv_win = Val}) -> Val.
h2srvstream_with_recv_win(Rec, Val) -> Rec#h2srvstream{recv_win = Val}.
h2srvstream_recv_consumed(#h2srvstream{recv_consumed = Val}) -> Val.
h2srvstream_with_recv_consumed(Rec, Val) -> Rec#h2srvstream{recv_consumed = Val}.

make_h2srvstate(Writer, Reader, Hpack, Streams, Active, ContSid, ContChunks, ContEs, ConnWin, ConnConsumed, LastSid, PeerInitWin, PeerMaxFrame, PeerHdrTbl, GotSettings, MaxBody, MaxStreams, Buffered, BufMax, CtlPending, CtlRecv, RdConsumed, Workers, Idle, Wsid, StreamsOpened, RstRecv) -> #h2srvstate{writer = Writer, reader = Reader, hpack = Hpack, streams = Streams, active = Active, cont_sid = ContSid, cont_chunks = ContChunks, cont_es = ContEs, conn_win = ConnWin, conn_consumed = ConnConsumed, last_sid = LastSid, peer_init_win = PeerInitWin, peer_max_frame = PeerMaxFrame, peer_hdr_tbl = PeerHdrTbl, got_settings = GotSettings, max_body = MaxBody, max_streams = MaxStreams, buffered = Buffered, buf_max = BufMax, ctl_pending = CtlPending, ctl_recv = CtlRecv, rd_consumed = RdConsumed, workers = Workers, idle = Idle, wsid = Wsid, streams_opened = StreamsOpened, rst_recv = RstRecv}.
h2srvstate_p(X) -> is_record(X, h2srvstate).
h2srvstate_writer(#h2srvstate{writer = Val}) -> Val.
h2srvstate_with_writer(Rec, Val) -> Rec#h2srvstate{writer = Val}.
h2srvstate_reader(#h2srvstate{reader = Val}) -> Val.
h2srvstate_with_reader(Rec, Val) -> Rec#h2srvstate{reader = Val}.
h2srvstate_hpack(#h2srvstate{hpack = Val}) -> Val.
h2srvstate_with_hpack(Rec, Val) -> Rec#h2srvstate{hpack = Val}.
h2srvstate_streams(#h2srvstate{streams = Val}) -> Val.
h2srvstate_with_streams(Rec, Val) -> Rec#h2srvstate{streams = Val}.
h2srvstate_active(#h2srvstate{active = Val}) -> Val.
h2srvstate_with_active(Rec, Val) -> Rec#h2srvstate{active = Val}.
h2srvstate_cont_sid(#h2srvstate{cont_sid = Val}) -> Val.
h2srvstate_with_cont_sid(Rec, Val) -> Rec#h2srvstate{cont_sid = Val}.
h2srvstate_cont_chunks(#h2srvstate{cont_chunks = Val}) -> Val.
h2srvstate_with_cont_chunks(Rec, Val) -> Rec#h2srvstate{cont_chunks = Val}.
h2srvstate_cont_es(#h2srvstate{cont_es = Val}) -> Val.
h2srvstate_with_cont_es(Rec, Val) -> Rec#h2srvstate{cont_es = Val}.
h2srvstate_conn_win(#h2srvstate{conn_win = Val}) -> Val.
h2srvstate_with_conn_win(Rec, Val) -> Rec#h2srvstate{conn_win = Val}.
h2srvstate_conn_consumed(#h2srvstate{conn_consumed = Val}) -> Val.
h2srvstate_with_conn_consumed(Rec, Val) -> Rec#h2srvstate{conn_consumed = Val}.
h2srvstate_last_sid(#h2srvstate{last_sid = Val}) -> Val.
h2srvstate_with_last_sid(Rec, Val) -> Rec#h2srvstate{last_sid = Val}.
h2srvstate_peer_init_win(#h2srvstate{peer_init_win = Val}) -> Val.
h2srvstate_with_peer_init_win(Rec, Val) -> Rec#h2srvstate{peer_init_win = Val}.
h2srvstate_peer_max_frame(#h2srvstate{peer_max_frame = Val}) -> Val.
h2srvstate_with_peer_max_frame(Rec, Val) -> Rec#h2srvstate{peer_max_frame = Val}.
h2srvstate_peer_hdr_tbl(#h2srvstate{peer_hdr_tbl = Val}) -> Val.
h2srvstate_with_peer_hdr_tbl(Rec, Val) -> Rec#h2srvstate{peer_hdr_tbl = Val}.
h2srvstate_got_settings(#h2srvstate{got_settings = Val}) -> Val.
h2srvstate_with_got_settings(Rec, Val) -> Rec#h2srvstate{got_settings = Val}.
h2srvstate_max_body(#h2srvstate{max_body = Val}) -> Val.
h2srvstate_with_max_body(Rec, Val) -> Rec#h2srvstate{max_body = Val}.
h2srvstate_max_streams(#h2srvstate{max_streams = Val}) -> Val.
h2srvstate_with_max_streams(Rec, Val) -> Rec#h2srvstate{max_streams = Val}.
h2srvstate_buffered(#h2srvstate{buffered = Val}) -> Val.
h2srvstate_with_buffered(Rec, Val) -> Rec#h2srvstate{buffered = Val}.
h2srvstate_buf_max(#h2srvstate{buf_max = Val}) -> Val.
h2srvstate_with_buf_max(Rec, Val) -> Rec#h2srvstate{buf_max = Val}.
h2srvstate_ctl_pending(#h2srvstate{ctl_pending = Val}) -> Val.
h2srvstate_with_ctl_pending(Rec, Val) -> Rec#h2srvstate{ctl_pending = Val}.
h2srvstate_ctl_recv(#h2srvstate{ctl_recv = Val}) -> Val.
h2srvstate_with_ctl_recv(Rec, Val) -> Rec#h2srvstate{ctl_recv = Val}.
h2srvstate_rd_consumed(#h2srvstate{rd_consumed = Val}) -> Val.
h2srvstate_with_rd_consumed(Rec, Val) -> Rec#h2srvstate{rd_consumed = Val}.
h2srvstate_workers(#h2srvstate{workers = Val}) -> Val.
h2srvstate_with_workers(Rec, Val) -> Rec#h2srvstate{workers = Val}.
h2srvstate_idle(#h2srvstate{idle = Val}) -> Val.
h2srvstate_with_idle(Rec, Val) -> Rec#h2srvstate{idle = Val}.
h2srvstate_wsid(#h2srvstate{wsid = Val}) -> Val.
h2srvstate_with_wsid(Rec, Val) -> Rec#h2srvstate{wsid = Val}.
h2srvstate_streams_opened(#h2srvstate{streams_opened = Val}) -> Val.
h2srvstate_with_streams_opened(Rec, Val) -> Rec#h2srvstate{streams_opened = Val}.
h2srvstate_rst_recv(#h2srvstate{rst_recv = Val}) -> Val.
h2srvstate_with_rst_recv(Rec, Val) -> Rec#h2srvstate{rst_recv = Val}.

make_h2parsedheaders(Err, Method, Path, Scheme, Authority, Status, Headers, Clen) -> #h2parsedheaders{err = Err, method = Method, path = Path, scheme = Scheme, authority = Authority, status = Status, headers = Headers, clen = Clen}.
h2parsedheaders_p(X) -> is_record(X, h2parsedheaders).
h2parsedheaders_err(#h2parsedheaders{err = Val}) -> Val.
h2parsedheaders_with_err(Rec, Val) -> Rec#h2parsedheaders{err = Val}.
h2parsedheaders_method(#h2parsedheaders{method = Val}) -> Val.
h2parsedheaders_with_method(Rec, Val) -> Rec#h2parsedheaders{method = Val}.
h2parsedheaders_path(#h2parsedheaders{path = Val}) -> Val.
h2parsedheaders_with_path(Rec, Val) -> Rec#h2parsedheaders{path = Val}.
h2parsedheaders_scheme(#h2parsedheaders{scheme = Val}) -> Val.
h2parsedheaders_with_scheme(Rec, Val) -> Rec#h2parsedheaders{scheme = Val}.
h2parsedheaders_authority(#h2parsedheaders{authority = Val}) -> Val.
h2parsedheaders_with_authority(Rec, Val) -> Rec#h2parsedheaders{authority = Val}.
h2parsedheaders_status(#h2parsedheaders{status = Val}) -> Val.
h2parsedheaders_with_status(Rec, Val) -> Rec#h2parsedheaders{status = Val}.
h2parsedheaders_headers(#h2parsedheaders{headers = Val}) -> Val.
h2parsedheaders_with_headers(Rec, Val) -> Rec#h2parsedheaders{headers = Val}.
h2parsedheaders_clen(#h2parsedheaders{clen = Val}) -> Val.
h2parsedheaders_with_clen(Rec, Val) -> Rec#h2parsedheaders{clen = Val}.

make_readframeres(Tag, Frame, ErrCode, ErrDetail, Rest, Off) -> #readframeres{tag = Tag, frame = Frame, err_code = ErrCode, err_detail = ErrDetail, rest = Rest, off = Off}.
readframeres_p(X) -> is_record(X, readframeres).
readframeres_tag(#readframeres{tag = Val}) -> Val.
readframeres_with_tag(Rec, Val) -> Rec#readframeres{tag = Val}.
readframeres_frame(#readframeres{frame = Val}) -> Val.
readframeres_with_frame(Rec, Val) -> Rec#readframeres{frame = Val}.
readframeres_err_code(#readframeres{err_code = Val}) -> Val.
readframeres_with_err_code(Rec, Val) -> Rec#readframeres{err_code = Val}.
readframeres_err_detail(#readframeres{err_detail = Val}) -> Val.
readframeres_with_err_detail(Rec, Val) -> Rec#readframeres{err_detail = Val}.
readframeres_rest(#readframeres{rest = Val}) -> Val.
readframeres_with_rest(Rec, Val) -> Rec#readframeres{rest = Val}.
readframeres_off(#readframeres{off = Val}) -> Val.
readframeres_with_off(Rec, Val) -> Rec#readframeres{off = Val}.

%% Frames a coordinator consumes before granting the reader another batch of credit.
% -spec reader_refill() -> integer().
reader_refill() ->
    32.

%% Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names.
% local
% -spec lower_tchar_p(integer()) -> boolean().
lower_tchar_p(C) ->
    (((C >= 97) andalso (C =< 122)) orelse
        ((C >= 48) andalso (C =< 57)) orelse
        (C =:= 45) orelse
        (C =:= 95) orelse
        (C =:= 46) orelse
        (C =:= 33) orelse
        (C =:= 35) orelse
        (C =:= 36) orelse
        (C =:= 37) orelse
        (C =:= 38) orelse
        (C =:= 39) orelse
        (C =:= 42) orelse
        (C =:= 43) orelse
        (C =:= 94) orelse
        (C =:= 96) orelse
        (C =:= 124) orelse
        (C =:= 126)).

%% Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method).
% local
% -spec token_byte_p(integer()) -> boolean().
token_byte_p(C) ->
    case ((C >= 65) andalso (C =< 90)) of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            lower_tchar_p(C)
    end.

%% Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1).
% local
% -spec hdr_name_ok_loop(string(), integer(), integer()) -> boolean().
hdr_name_ok_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false -> case al_truthy(lower_tchar_p(al_at(S, I))) of
            true -> hdr_name_ok_loop(S, al_wrap((I + 1)), N);
            false -> nil
        end
    end.

%% Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix.
% local
% -spec hdr_name_ok(string()) -> boolean().
hdr_name_ok(Name) ->
    N = al_len(Name),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(Name, 0) =:= 58) of
            true -> case (N > 1) of true -> hdr_name_ok_loop(Name, 1, N); false -> nil end;
            false -> hdr_name_ok_loop(Name, 0, N)
        end
    end.

%% Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only.
% local
% -spec hdr_value_ok_loop(string(), integer(), integer()) -> boolean().
hdr_value_ok_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C =:= 9) orelse ((C >= 32) andalso (C =< 126)) orelse (C >= 128)) of
                true -> hdr_value_ok_loop(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Return t when s[i..n) consists solely of RFC 9110 token bytes.
% local
% -spec token_ok_loop(string(), integer(), integer()) -> boolean().
token_ok_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            case al_truthy(token_byte_p(al_at(S, I))) of
                true ->
                    token_ok_loop(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Return t when s is a non-empty RFC 9110 token (for :method).
% local
% -spec token_ok(string()) -> boolean().
token_ok(S) ->
    case (al_len(S) > 0) of true -> token_ok_loop(S, 0, al_len(S)); false -> nil end.

%% Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes.
% local
% -spec scheme_tail_ok(string(), integer(), integer()) -> boolean().
scheme_tail_ok(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case (((C >= 65) andalso (C =< 90)) orelse
                ((C >= 97) andalso (C =< 122)) orelse
                ((C >= 48) andalso (C =< 57)) orelse
                (C =:= 43) orelse
                (C =:= 45) orelse
                (C =:= 46)) of
                true -> scheme_tail_ok(S, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )).
% local
% -spec scheme_ok(string()) -> boolean().
scheme_ok(S) ->
    N = al_len(S),
    case (N > 0) of
        true ->
            case al_truthy(begin
                C0 = al_at(S, 0),
                (((C0 >= 65) andalso (C0 =< 90)) orelse ((C0 >= 97) andalso (C0 =< 122)))
            end) of
                true ->
                    scheme_tail_ok(S, 1, N);
                false -> nil
            end;
        false -> nil
    end.

%% Return t when s[i..n) contains no SP or HTAB bytes.
% local
% -spec no_ws_loop(string(), integer(), integer()) -> boolean().
no_ws_loop(S, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            C = al_at(S, I),
            case ((C =:= 32) orelse (C =:= 9)) of
                true -> nil;
                false -> no_ws_loop(S, al_wrap((I + 1)), N)
            end
    end.

%% Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]).
% local
% -spec authority_ok(string()) -> boolean().
authority_ok(S) ->
    case (al_len(S) > 0) of true -> http1_lex:valid_host_value_p(S); false -> nil end.

%% Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT).
% local
% -spec has_port_p(string()) -> boolean().
has_port_p(A) ->
    N = al_len(A),
    case (N =:= 0) of
        true -> nil;
        false -> case (al_at(A, 0) =:= 91) of
            true -> Rb = bytes_find_byte(A, 1, 93),
            ((Rb > 1) andalso (al_wrap((Rb + 2)) < N) andalso (al_at(A, al_wrap((Rb + 1))) =:= 58));
            false -> (bytes_find_byte(A, 0, 58) > 0)
        end
    end.

%% Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1).
% local
% -spec forbidden_trailer_p(string()) -> boolean().
forbidden_trailer_p(K) ->
    ((K =:= "content-length") orelse (K =:= "host") orelse (K =:= "te")).

%% Case-insensitive ASCII byte equality over equal-length strings a and b from index i.
% local
% -spec ascii_ci_eq_loop(string(), string(), integer(), integer()) -> boolean().
ascii_ci_eq_loop(A, B, I, N) ->
    case (I >= N) of
        true -> true;
        false ->
            Ca = al_at(A, I),
            Cb = al_at(B, I),
            La = case ((Ca >= 65) andalso (Ca =< 90)) of
                true -> al_wrap((Ca + 32));
                false -> Ca
            end,
            Lb = case ((Cb >= 65) andalso (Cb =< 90)) of
                true -> al_wrap((Cb + 32));
                false -> Cb
            end,
            case (La =:= Lb) of
                true -> ascii_ci_eq_loop(A, B, al_wrap((I + 1)), N);
                false -> nil
            end
    end.

%% Return t when a and b match under ASCII case-insensitive equality.
% local
% -spec ascii_ci_eq(string(), string()) -> boolean().
ascii_ci_eq(A, B) ->
    case (al_len(A) =:= al_len(B)) of true -> ascii_ci_eq_loop(A, B, 0, al_len(A)); false -> nil end.

%% Return t when scheme is "http" or "https" (ASCII case-insensitive).
% local
% -spec http_scheme_p(string()) -> boolean().
http_scheme_p(Scheme) ->
    case ascii_ci_eq(Scheme, "http") of
        AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
        _ ->
            ascii_ci_eq(Scheme, "https")
    end.

%% Return t for space or horizontal tab.
% local
% -spec hdr_ws_p(integer()) -> boolean().
hdr_ws_p(C) ->
    ((C =:= 32) orelse (C =:= 9)).

%% Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace.
% local
% -spec hdr_value_ok(string()) -> boolean().
hdr_value_ok(V) ->
    N = al_len(V),
    case (N =:= 0) of
        true -> true;
        false ->
            case (not al_truthy(hdr_ws_p(al_at(V, 0)))) of
                true ->
                    case (not al_truthy(hdr_ws_p(al_at(V, al_wrap((N - 1)))))) of
                        true ->
                            hdr_value_ok_loop(V, 0, N);
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2.
% local
% -spec conn_specific_hdr_p(string()) -> boolean().
conn_specific_hdr_p(K) ->
    ((K =:= "connection") orelse
        (K =:= "transfer-encoding") orelse
        (K =:= "keep-alive") orelse
        (K =:= "proxy-connection") orelse
        (K =:= "upgrade")).

%% Parse a 3-digit :status value into 100..599, or -1 when malformed.
% local
% -spec parse_status(string()) -> integer().
parse_status(V) ->
    case (not (al_len(V) =:= 3)) of
        true -> -1;
        false ->
            N = parse_dec(V),
            case ((N >= 100) andalso (N =< 599)) of
                true -> N;
                false -> -1
            end
    end.

%% Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
%% joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
% local
% -spec hdr_join_sep(string()) -> string().
hdr_join_sep(K) ->
    case (K =:= "cookie") of
        true -> "; ";
        false -> case (K =:= "set-cookie") of
            true -> "\n";
            false -> ", "
        end
    end.

%% Record one regular field value, newest first, so repeated fields are joined once (linear time).
% local
% -spec hdr_frag_add(#{string() => list(string())}, string(), string()) -> #{string() => list(string())}.
hdr_frag_add(Frags, K, V) ->
    al_put(Frags, K, al_cons(V, case maps:is_key(K, Frags) of
    true -> maps:get(K, Frags, nil);
    false -> nil
end)).

%% Join each field's collected values once with its separator into the regular header map.
% local
% -spec hdr_join_frags(#{string() => list(string())}, list(string()), #{string() => string()}) -> #{string() => string()}.
hdr_join_frags(Frags, Keys, Hdrs) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> Hdrs;
        false ->
            K = al_car(Keys),
            hdr_join_frags(
                Frags,
                al_cdr(Keys),
                al_put(Hdrs, K, string_join(lists:reverse(maps:get(K, Frags, nil)), hdr_join_sep(K)))
            )
    end.

%% Return ph marked malformed with detail.
% local
% -spec ph_fail(h2parsedheaders(), string()) -> h2parsedheaders().
ph_fail(Ph, Detail) ->
    h2parsedheaders_with_err(Ph, Detail).

%% Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only).
% local
% -spec ph_set_req_pseudo(h2parsedheaders(), string(), string()) -> h2parsedheaders().
ph_set_req_pseudo(Ph, K, V) ->
    case (K =:= ":method") of
        true -> case al_truthy(token_ok(V)) of
            true -> h2parsedheaders_with_method(Ph, V);
            false -> ph_fail(Ph, "invalid :method")
        end;
        false -> case (K =:= ":path") of
            true -> case ((al_len(V) > 0) andalso al_truthy(no_ws_loop(V, 0, al_len(V)))) of
                true -> h2parsedheaders_with_path(Ph, V);
                false -> ph_fail(Ph, "invalid :path")
            end;
            false -> case (K =:= ":scheme") of
                true -> case al_truthy(scheme_ok(V)) of
                    true -> h2parsedheaders_with_scheme(Ph, V);
                    false -> ph_fail(Ph, "invalid :scheme")
                end;
                false -> case (K =:= ":authority") of
                    true -> case al_truthy(authority_ok(V)) of
                        true -> h2parsedheaders_with_authority(Ph, V);
                        false -> ph_fail(Ph, "invalid :authority")
                    end;
                    false -> ph_fail(Ph, ("unknown request pseudo-header " ++ K))
                end
            end
        end
    end.

%% Record one content-length field, rejecting malformed or conflicting duplicates.
% local
% -spec ph_add_clen(h2parsedheaders(), string()) -> h2parsedheaders().
ph_add_clen(Ph, V) ->
    N = parse_dec(V),
    Old = h2parsedheaders_clen(Ph),
    case (N < 0) of
        true -> ph_fail(Ph, "invalid content-length");
        false -> case ((Old >= 0) andalso (not (Old =:= N))) of
            true -> ph_fail(Ph, "conflicting content-length");
            false -> case (Old >= 0) of
                true -> Ph;
                false -> h2parsedheaders_with_headers(
                    h2parsedheaders_with_clen(Ph, N),
                    al_put(h2parsedheaders_headers(Ph), "content-length", V)
                )
            end
        end
    end.

%% Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers).
% local
% -spec parse_hdr_loop(list({string(), string()}), integer(), boolean(), #{string() => boolean()}, h2parsedheaders(), #{string() => list(string())}) -> h2parsedheaders().
parse_hdr_loop(Pairs, Mode, SeenReg, Seen, Ph, Frags) ->
    case (not (h2parsedheaders_err(Ph) =:= "")) of
        true -> Ph;
        false -> case (Pairs =:= nil orelse Pairs =:= []) of
            true -> finish_parsed_headers(
                h2parsedheaders_with_headers(
                    Ph,
                    hdr_join_frags(Frags, maps:keys(Frags), h2parsedheaders_headers(Ph))
                ),
                Mode,
                Seen
            );
            false -> K = al_car(al_car(Pairs)),
            V = al_cdr(al_car(Pairs)),
            Rest = al_cdr(Pairs),
            case (not al_truthy(hdr_name_ok(K))) of
                true -> ph_fail(Ph, "invalid header field name");
                false -> case (not al_truthy(hdr_value_ok(V))) of
                    true -> ph_fail(Ph, ("invalid header field value for " ++ K));
                    false -> case (al_at(K, 0) =:= 58) of
                        true -> case al_truthy(SeenReg) of
                            true -> ph_fail(Ph, "pseudo-header after regular header");
                            false -> case (Mode =:= 2) of
                                true -> ph_fail(Ph, "pseudo-header in trailers");
                                false -> case maps:is_key(K, Seen) of
                                    true -> ph_fail(Ph, ("duplicate pseudo-header " ++ K));
                                    false -> case (Mode =:= 1) of
                                        true -> case (K =:= ":status") of
                                            true ->
                                                parse_hdr_loop(
                                                    Rest,
                                                    Mode,
                                                    nil,
                                                    al_put(Seen, K, true),
                                                    h2parsedheaders_with_status(Ph, parse_status(V)),
                                                    Frags
                                                );
                                            false -> ph_fail(Ph, ("unknown response pseudo-header " ++ K))
                                        end;
                                        false -> parse_hdr_loop(Rest, Mode, nil, al_put(Seen, K, true), ph_set_req_pseudo(Ph, K, V), Frags)
                                    end
                                end
                            end
                        end;
                        false -> case al_truthy(conn_specific_hdr_p(K)) of
                            true -> ph_fail(Ph, ("connection-specific header " ++ K));
                            false -> case ((Mode =:= 2) andalso al_truthy(forbidden_trailer_p(K))) of
                                true -> ph_fail(Ph, ("forbidden trailer header " ++ K));
                                false -> case (K =:= "te") of
                                    true -> case ((not (V =:= "trailers")) orelse maps:is_key("te", Frags)) of
                                        true -> ph_fail(Ph, "TE other than single trailers");
                                        false -> parse_hdr_loop(Rest, Mode, true, Seen, Ph, hdr_frag_add(Frags, K, V))
                                    end;
                                    false -> case ((Mode =:= 0) andalso (K =:= "host")) of
                                        true -> case (maps:is_key("host", Frags) orelse (not al_truthy(authority_ok(V)))) of
                                            true -> ph_fail(Ph, "duplicate or invalid host header");
                                            false -> parse_hdr_loop(Rest, Mode, true, Seen, Ph, hdr_frag_add(Frags, K, V))
                                        end;
                                        false -> case (K =:= "content-length") of
                                            true -> parse_hdr_loop(Rest, Mode, true, Seen, ph_add_clen(Ph, V), Frags);
                                            false -> parse_hdr_loop(Rest, Mode, true, Seen, Ph, hdr_frag_add(Frags, K, V))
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

%% Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed.
% local
% -spec finish_parsed_headers(h2parsedheaders(), integer(), #{string() => boolean()}) -> h2parsedheaders().
finish_parsed_headers(Ph, Mode, Seen) ->
    Method = h2parsedheaders_method(Ph),
    Path = h2parsedheaders_path(Ph),
    Scheme = h2parsedheaders_scheme(Ph),
    Auth = h2parsedheaders_authority(Ph),
    Hdrs = h2parsedheaders_headers(Ph),
    HostV = case maps:is_key("host", Hdrs) of
        true -> maps:get("host", Hdrs, nil);
        false -> ""
    end,
    case (Mode =:= 1) of
        true -> St = h2parsedheaders_status(Ph),
        case (St < 100) of
            true -> ph_fail(Ph, "missing or invalid :status");
            false -> case (St =:= 101) of
                true -> ph_fail(Ph, ":status 101 is not allowed in HTTP/2");
                false -> case ((h2parsedheaders_clen(Ph) >= 0) andalso ((St < 200) orelse (St =:= 204))) of
                    true -> ph_fail(Ph, "content-length forbidden on 1xx/204 response");
                    false -> Ph
                end
            end
        end;
        false -> case (Mode =:= 2) of
            true -> Ph;
            false -> case ((not maps:is_key(":method", Seen)) orelse (al_len(Method) =:= 0)) of
                true -> ph_fail(Ph, "missing :method");
                false -> case (maps:is_key(":authority", Seen) andalso
                    maps:is_key("host", Hdrs) andalso
                    (not al_truthy(ascii_ci_eq(Auth, HostV)))) of
                    true -> ph_fail(Ph, "conflicting :authority and host");
                    false -> case (Method =:= "CONNECT") of
                        true -> case (maps:is_key(":scheme", Seen) orelse
                            maps:is_key(":path", Seen) orelse
                            (not al_truthy(has_port_p(Auth)))) of
                            true -> ph_fail(Ph, "malformed CONNECT request");
                            false -> Ph
                        end;
                        false -> case ((not maps:is_key(":scheme", Seen)) orelse (not maps:is_key(":path", Seen))) of
                            true -> ph_fail(Ph, "missing :scheme or :path");
                            false -> case ((al_len(Path) =:= 0) orelse (al_len(Scheme) =:= 0)) of
                                true -> ph_fail(Ph, "empty :path or :scheme");
                                false -> case (al_truthy(http_scheme_p(Scheme)) andalso
                                    (not ((al_at(Path, 0) =:= 47) orelse ((Method =:= "OPTIONS") andalso (Path =:= "*"))))) of
                                    true -> ph_fail(Ph, "invalid :path form for http/https");
                                    false -> Ph
                                end
                            end
                        end
                    end
                end
            end
        end
    end.

%% Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers).
% -spec parse_header_block(list({string(), string()}), integer()) -> h2parsedheaders().
parse_header_block(Pairs, Mode) ->
    parse_hdr_loop(Pairs, Mode, nil, #{}, make_h2parsedheaders("", "", "", "", "", -1, #{}, -1), #{}).

%% Split s on LF bytes from i into a reversed list of pieces.
% local
% -spec split_lf_loop(string(), integer(), integer(), integer(), list(string())) -> list(string()).
split_lf_loop(S, I, Start, N, Acc) ->
    case (I >= N) of
        true -> al_cons(al_sub(S, Start, N), Acc);
        false -> case (al_at(S, I) =:= 10) of
            true -> split_lf_loop(S, al_wrap((I + 1)), al_wrap((I + 1)), N, al_cons(al_sub(S, Start, I), Acc));
            false -> split_lf_loop(S, al_wrap((I + 1)), Start, N, Acc)
        end
    end.

%% Append (name . value) pairs for each valid value piece onto acc (reversed order).
% local
% -spec push_hdr_values(string(), list(string()), list({string(), string()})) -> list({string(), string()}).
push_hdr_values(Name, Vals, Acc) ->
    case (Vals =:= nil orelse Vals =:= []) of
        true -> Acc;
        false ->
            push_hdr_values(
                Name,
                al_cdr(Vals),
                case al_truthy(hdr_value_ok(al_car(Vals))) of
                    true -> al_cons(al_cons(Name, al_car(Vals)), Acc);
                    false -> Acc
                end
            )
    end.

%% Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
%% pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
%% values containing NUL/CR/LF are dropped so handlers can never inject header lines.
% -spec map_to_header_pairs(#{string() => string()}, list(string()), list({string(), string()})) -> list({string(), string()}).
map_to_header_pairs(M, Keys, Acc) ->
    case (Keys =:= nil orelse Keys =:= []) of
        true -> lists:reverse(Acc);
        false ->
            K = al_car(Keys),
            Kl = string:lowercase(K),
            V = maps:get(K, M, nil),
            case ((not al_truthy(hdr_name_ok(Kl))) orelse
                (al_at(Kl, 0) =:= 58) orelse
                al_truthy(conn_specific_hdr_p(Kl)) orelse
                ((Kl =:= "te") andalso (not (V =:= "trailers")))) of
                true -> map_to_header_pairs(M, al_cdr(Keys), Acc);
                false -> case (Kl =:= "set-cookie") of
                    true -> map_to_header_pairs(
                        M,
                        al_cdr(Keys),
                        push_hdr_values(Kl, lists:reverse(split_lf_loop(V, 0, 0, al_len(V), nil)), Acc)
                    );
                    false -> map_to_header_pairs(M, al_cdr(Keys), push_hdr_values(Kl, [V], Acc))
                end
            end
    end.

%% Remove all pending outbound DATA entries belonging to stream sid.
% -spec drop_pending_stream(list(h2pendingdata()), integer(), list(h2pendingdata())) -> list(h2pendingdata()).
drop_pending_stream(Xs, Sid, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false ->
            P = al_car(Xs),
            case (h2pendingdata_sid(P) =:= Sid) of
                true -> drop_pending_stream(al_cdr(Xs), Sid, Acc);
                false -> drop_pending_stream(al_cdr(Xs), Sid, al_cons(P, Acc))
            end
    end.

%% Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes.
% -spec adjust_stream_wins(#{integer() => integer()}, list(integer()), integer()) -> #{integer() => integer()}.
adjust_stream_wins(Swins, Ks, Delta) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> Swins;
        false ->
            Sid = al_car(Ks),
            adjust_stream_wins(
                al_put(Swins, Sid, al_wrap((maps:get(Sid, Swins, nil) + Delta))),
                al_cdr(Ks),
                Delta
            )
    end.

%% Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2).
% -spec stream_wins_overflow_p(#{integer() => integer()}, list(integer())) -> boolean().
stream_wins_overflow_p(Swins, Ks) ->
    case (Ks =:= nil orelse Ks =:= []) of
        true -> nil;
        false -> case (maps:get(al_car(Ks), Swins, nil) > 2147483647) of
            true -> true;
            false -> stream_wins_overflow_p(Swins, al_cdr(Ks))
        end
    end.

%% Reply to an optional shutdown waiter.
% !caps: !actors
% -spec writer_ack(pid() | nil) -> boolean().
writer_ack(ReplyTo) ->
    case (not (ReplyTo =:= nil orelse ReplyTo =:= [])) of
        true -> (ReplyTo ! {h2wdone, self()});
        false -> nil
    end,
    true.

%% Reply with confirmed GOAWAY flush and transport close status to an optional waiter.
% !caps: !actors
% -spec writer_ack_close(pid() | nil, boolean()) -> boolean().
writer_ack_close(ReplyTo, Ok) ->
    case (not (ReplyTo =:= nil orelse ReplyTo =:= [])) of
        true -> (ReplyTo ! {h2wcloseresult, self(), Ok});
        false -> nil
    end,
    true.

%% Fresh empty writer output batch.
% -spec outbuf_new() -> h2outbuf().
outbuf_new() ->
    make_h2outbuf(nil, 0, 0, nil).

%% Append one encoded frame to the batch, keeping wire order.
% -spec outbuf_push(h2outbuf(), string()) -> h2outbuf().
outbuf_push(Ob, Wire) ->
    make_h2outbuf(
        al_cons(Wire, h2outbuf_chunks(Ob)),
        al_wrap((h2outbuf_bytes(Ob) + al_len(Wire))),
        al_wrap((h2outbuf_frames(Ob) + 1)),
        h2outbuf_evs(Ob)
    ).

%% Defer one coordinator event until the bytes buffered so far have been flushed.
% -spec outbuf_defer(h2outbuf(), integer()) -> h2outbuf().
outbuf_defer(Ob, Ev) ->
    h2outbuf_with_evs(Ob, al_cons(Ev, h2outbuf_evs(Ob))).

%% Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver.
% -spec outbuf_drop_bytes(h2outbuf()) -> h2outbuf().
outbuf_drop_bytes(Ob) ->
    make_h2outbuf(nil, 0, 0, h2outbuf_evs(Ob)).

%% Concatenate the batch into the single byte string handed to one transport write.
% -spec outbuf_wire(h2outbuf()) -> string().
outbuf_wire(Ob) ->
    Cs = h2outbuf_chunks(Ob),
    case ((not (Cs =:= nil orelse Cs =:= [])) andalso al_null(al_cdr(Cs))) of
        true -> al_car(Cs);
        false -> bytes_concat(lists:reverse(Cs))
    end.

%% Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame).
% -spec outbuf_fits_p(h2outbuf(), integer(), integer()) -> boolean().
outbuf_fits_p(Ob, N, Cap) ->
    Cur = h2outbuf_bytes(Ob),
    ((Cur =:= 0) orelse ((N >= 0) andalso (Cur =< Cap) andalso (N =< al_wrap((Cap - Cur))))).

%% Return t when the batch reached its byte cap or 64 frames and must be flushed now.
% -spec outbuf_full_p(h2outbuf(), integer()) -> boolean().
outbuf_full_p(Ob, Cap) ->
    ((h2outbuf_bytes(Ob) >= Cap) orelse (h2outbuf_frames(Ob) >= 64)).

%% Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
%% least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
%% otherwise size a fresh cap-sized frame that flushes the batch first.
% -spec outbuf_data_limit(h2outbuf(), integer(), integer()) -> integer().
outbuf_data_limit(Ob, Cap, Rem) ->
    Fill = al_wrap((al_wrap((Cap - h2outbuf_bytes(Ob))) - 9)),
    case ((Fill >= Rem) orelse (Fill >= 1024)) of
        true -> Fill;
        false -> al_wrap((Cap - 9))
    end.

%% Return t when nothing is buffered and no event awaits a flush.
% -spec outbuf_idle_p(h2outbuf()) -> boolean().
outbuf_idle_p(Ob) ->
    (al_null(h2outbuf_chunks(Ob)) andalso al_null(h2outbuf_evs(Ob))).

%% Block until the coordinator grants more read credit, returning -1 once it tells this reader to
%% stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
%% connection; the timeout is only a last resort for a coordinator that died without one.
% !caps: !actors
% -spec reader_await_credit(integer()) -> integer().
reader_await_credit(Credits) ->
    case (Credits > 0) of
        true -> Credits;
        false ->
            receive
                {h2rdcredit, N} -> al_wrap((Credits + N));
                {h2rdstop} -> -1
            after 30000 ->
                1
            end
    end.

%% Sum the byte lengths of a list of header block fragments.
% local
% -spec chunks_total_len(list(string()), integer()) -> integer().
chunks_total_len(Xs, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> Acc;
        false -> chunks_total_len(al_cdr(Xs), al_wrap((Acc + al_len(al_car(Xs)))))
    end.

%% Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
%% bound that stops CONTINUATION floods from growing memory without limit.
% -spec header_block_too_big(list(string())) -> boolean().
header_block_too_big(Chunks) ->
    ((al_len(Chunks) > 64) orelse (chunks_total_len(Chunks, 0) > 262144)).

%% Set bit in the active-stream bit set for sid.
% -spec active_set(#{integer() => integer()}, integer(), integer()) -> #{integer() => integer()}.
active_set(Act, Sid, Bit) ->
    al_put(Act, Sid, (al_map_get_or(Act, Sid, 0) bor Bit)).

%% Clear bit for sid, dropping the entry once neither the stream nor its handler is live.
% -spec active_clear(#{integer() => integer()}, integer(), integer()) -> #{integer() => integer()}.
active_clear(Act, Sid, Bit) ->
    case (not maps:is_key(Sid, Act)) of
        true -> Act;
        false ->
            Nv = (maps:get(Sid, Act, nil) band al_wrap((3 - Bit))),
            case (Nv =:= 0) of
                true -> maps:remove(Sid, Act);
                false -> al_put(Act, Sid, Nv)
            end
    end.

%% Return t when sid names a stream the client has not opened yet (or an even server-push ID).
% -spec srv_idle_p(h2srvstate(), integer()) -> boolean().
srv_idle_p(Ss, Sid) ->
    (((Sid band 1) =:= 0) orelse (Sid > h2srvstate_last_sid(Ss))).

%% Tell this connection's reader to exit, so a reader parked on credit never outlives its
%% coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
% !caps: !actors
% -spec srv_wake_reader(h2srvstate()) -> boolean().
srv_wake_reader(Ss) ->
    (h2srvstate_reader(Ss) ! {h2rdstop}),
    true.

%% Send a connection error GOAWAY and end the coordinator (nil result).
% !caps: !actors
% -spec srv_goaway(h2srvstate(), integer(), string()) -> h2srvstate() | nil.
srv_goaway(Ss, Code, Detail) ->
    (h2srvstate_writer(Ss) ! {h2wgoawayandclose, h2srvstate_last_sid(Ss), Code, Detail, nil}),
    srv_wake_reader(Ss),
    nil.

%% Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget.
% -spec srv_drop_stream(h2srvstate(), integer()) -> h2srvstate().
srv_drop_stream(Ss, Sid) ->
    Streams = h2srvstate_streams(Ss),
    case (not maps:is_key(Sid, Streams)) of
        true -> Ss;
        false ->
            h2srvstate_with_streams(
                h2srvstate_with_buffered(
                    Ss,
                    fx_max(0, al_wrap((h2srvstate_buffered(Ss) - h2srvstream_recv_bytes(maps:get(Sid, Streams, nil)))))
                ),
                maps:remove(Sid, Streams)
            )
    end.

%% Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
%% peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
%% flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
% local
% !caps: (!io !actors)
% -spec srv_linger_drain(h2srvstate(), integer()) -> boolean().
srv_linger_drain(Ss, DeadlineNs) ->
    Rem = al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000)),
    case (Rem =< 0) of
        true -> true;
        false ->
            receive
                {h2srvinframe, _F} -> (h2srvstate_reader(Ss) ! {h2rdcredit, 1}),
                srv_linger_drain(Ss, DeadlineNs);
                {h2srvineof} -> true;
                {h2srvinerr, _Code, _Detail} -> true
            after Rem ->
                true
            end
    end.

%% Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
%% actually receives that frame, then close. Ends the coordinator (nil result).
% local
% !caps: (!io !actors)
% -spec srv_goaway_calm(h2srvstate(), string()) -> h2srvstate() | nil.
srv_goaway_calm(Ss, Detail) ->
    (h2srvstate_writer(Ss) ! {h2wgoaway, h2srvstate_last_sid(Ss), 11, Detail}),
    srv_linger_drain(Ss, al_wrap((sys_time_ns() + 300000000))),
    (h2srvstate_writer(Ss) ! {h2wstop, nil}),
    srv_wake_reader(Ss),
    nil.

%% Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
%% replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
%% the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
%% connection instead of queueing replies without bound.
% local
% !caps: (!io !actors)
% -spec srv_ctl_reserve(h2srvstate()) -> h2srvstate() | nil.
srv_ctl_reserve(Ss) ->
    Nrecv = al_wrap((h2srvstate_ctl_recv(Ss) + 1)),
    case ((h2srvstate_ctl_pending(Ss) >= acr_h2_max_pending_ctl()) orelse
        (Nrecv > acr_h2_max_ctl_frames())) of
        true -> srv_goaway_calm(Ss, "control frame flood");
        false ->
            h2srvstate_with_ctl_recv(
                h2srvstate_with_ctl_pending(Ss, al_wrap((h2srvstate_ctl_pending(Ss) + 1))),
                Nrecv
            )
    end.

%% Queue one reserved control reply for the writer.
% local
% !caps: !actors
% -spec srv_ctl_emit(h2srvstate(), string()) -> h2srvstate().
srv_ctl_emit(Ss, Wire) ->
    (h2srvstate_writer(Ss) ! {h2wsendctl, Wire}),
    Ss.

%% Reserve credit for one control reply and queue it.
% !caps: (!io !actors)
% -spec srv_send_ctl(h2srvstate(), string()) -> h2srvstate() | nil.
srv_send_ctl(Ss, Wire) ->
    Res = srv_ctl_reserve(Ss),
    case (Res =:= nil orelse Res =:= []) of
        true -> nil;
        false -> srv_ctl_emit(Res, Wire)
    end.

%% Count one consumed frame and refill the reader's credit window in batches, bounding how far the
%% reader may run ahead of this coordinator.
% !caps: !actors
% -spec srv_grant_credit(h2srvstate()) -> h2srvstate().
srv_grant_credit(Ss) ->
    N = al_wrap((h2srvstate_rd_consumed(Ss) + 1)),
    case (N < reader_refill()) of
        true -> h2srvstate_with_rd_consumed(Ss, N);
        false ->
            (h2srvstate_reader(Ss) ! {h2rdcredit, N}),
            h2srvstate_with_rd_consumed(Ss, 0)
    end.

%% Reset stream sid with err-code and drop its receive state and open bit.
% !caps: !actors
% -spec srv_reset_stream(h2srvstate(), integer(), integer()) -> h2srvstate().
srv_reset_stream(Ss, Sid, ErrCode) ->
    (h2srvstate_writer(Ss) ! {h2wcancelandreset, Sid, ErrCode}),
    h2srvstate_with_active(srv_drop_stream(Ss, Sid), active_clear(h2srvstate_active(Ss), Sid, 1)).

%% True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000).
% local
% -spec srv_rst_flooded_p(h2srvstate()) -> boolean().
srv_rst_flooded_p(Ss) ->
    (h2srvstate_rst_recv(Ss) > al_wrap(((h2srvstate_streams_opened(Ss) bsr 1) + 1000))).

%% Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
%% terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
% local
% !caps: (!io !actors)
% -spec srv_count_rst(h2srvstate()) -> h2srvstate() | nil.
srv_count_rst(Ss) ->
    Ss1 = h2srvstate_with_rst_recv(Ss, al_wrap((h2srvstate_rst_recv(Ss) + 1))),
    case al_truthy(srv_rst_flooded_p(Ss1)) of
        true -> srv_goaway_calm(Ss, "rapid reset flood");
        false -> Ss1
    end.

%% Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap.
% !caps: (!io !actors)
% -spec srv_reset_stream_checked(h2srvstate(), integer(), integer()) -> h2srvstate() | nil.
srv_reset_stream_checked(Ss, Sid, ErrCode) ->
    _XarT18Tmp502 = srv_count_rst(Ss),
    case (_XarT18Tmp502 =:= nil orelse _XarT18Tmp502 =:= false) of
        true -> nil;
        false ->
            Ss1 = _XarT18Tmp502,
            srv_reset_stream(Ss1, Sid, ErrCode)
    end.

%% Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap.
% !caps: (!io !actors)
% -spec srv_check_writer_flood(h2srvstate()) -> h2srvstate() | nil.
srv_check_writer_flood(Ss) ->
    case al_truthy(srv_rst_flooded_p(Ss)) of
        true -> srv_goaway_calm(Ss, "rapid reset flood");
        false -> Ss
    end.

%% Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset).
% !caps: !actors
% -spec srv_apply_writer_ev(h2srvstate(), integer(), integer()) -> h2srvstate().
srv_apply_writer_ev(Ss, Sid, Kind) ->
    Ss1 = h2srvstate_with_active(Ss, active_clear(h2srvstate_active(Ss), Sid, 1)),
    case (Kind =:= 1) of
        true -> h2srvstate_with_rst_recv(srv_drop_stream(Ss1, Sid), al_wrap((h2srvstate_rst_recv(Ss1) + 1)));
        false -> Ss1
    end.

%% Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order.
% !caps: !actors
% -spec srv_apply_writer_evs(h2srvstate(), list(integer())) -> h2srvstate().
srv_apply_writer_evs(Ss, Evs) ->
    case (Evs =:= nil orelse Evs =:= []) of
        true -> Ss;
        false ->
            Ev = al_car(Evs),
            case (Ev < 0) of
                true ->
                    srv_apply_writer_evs(
                        h2srvstate_with_ctl_pending(Ss, fx_max(0, al_wrap((h2srvstate_ctl_pending(Ss) - 1)))),
                        al_cdr(Evs)
                    );
                false -> srv_apply_writer_evs(srv_apply_writer_ev(Ss, al_wrap(al_div(Ev, 2)), (Ev band 1)), al_cdr(Evs))
            end
    end.

%% At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
%% a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
% !caps: !actors
% -spec srv_await_slot(h2srvstate(), integer()) -> h2srvstate().
srv_await_slot(Ss, Ms) ->
    case ((al_len(h2srvstate_active(Ss)) < h2srvstate_max_streams(Ss)) orelse (Ms =< 0)) of
        true -> Ss;
        false ->
            receive
                {h2srvwriterev, Sid, Kind} -> srv_await_slot(srv_apply_writer_ev(Ss, Sid, Kind), Ms);
                {h2srvwriterevs, Evs} -> srv_await_slot(srv_apply_writer_evs(Ss, Evs), Ms);
                {h2srvworkerdone, Sid_1, W, Reuse} -> srv_await_slot(srv_worker_done(Ss, Sid_1, W, Reuse), Ms);
                [down, P, _] ->
                    case maps:is_key(P, h2srvstate_workers(Ss)) of
                        true -> srv_await_slot(srv_worker_down(Ss, P), Ms);
                        false -> error(invalid_message)
                    end
            after Ms ->
                Ss
            end
    end.

%% Clear any pending CONTINUATION accumulation.
% -spec srv_clear_cont(h2srvstate()) -> h2srvstate().
srv_clear_cont(Ss) ->
    h2srvstate_with_cont_es(h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(Ss, 0), nil), nil).

%% Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting.
% -spec srv_note_open(h2srvstate()) -> h2srvstate().
srv_note_open(Ss) ->
    h2srvstate_with_streams_opened(Ss, al_wrap((h2srvstate_streams_opened(Ss) + 1))).

%% Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
%% (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
% !caps: (!io !actors)
% -spec srv_on_rst(h2srvstate(), integer()) -> h2srvstate() | nil.
srv_on_rst(Ss, Sid) ->
    _XarT18Tmp502 = srv_count_rst(Ss),
    case (_XarT18Tmp502 =:= nil orelse _XarT18Tmp502 =:= false) of
        true -> nil;
        false ->
            Ss1 = _XarT18Tmp502,
            (h2srvstate_writer(Ss1) ! {h2wcancelstream, Sid}),
            srv_worker_cancel(
                h2srvstate_with_active(srv_drop_stream(Ss1, Sid), active_clear(h2srvstate_active(Ss1), Sid, 1)),
                Sid
            )
    end.

%% Handle a non-ACK SETTINGS frame from the client.
% !caps: (!io !actors)
% -spec srv_on_settings(h2srvstate(), string()) -> h2srvstate() | nil.
srv_on_settings(Ss, Payload) ->
    Ht0 = h2srvstate_peer_hdr_tbl(Ss),
    Iw0 = h2srvstate_peer_init_win(Ss),
    Sv = parse_settings_for_role(
        Payload,
        0,
        al_len(Payload),
        make_h2settingsvals(true, 0, Ht0, Iw0, h2srvstate_peer_max_frame(Ss), 0, Ht0, Iw0),
        nil
    ),
    case (not al_truthy(h2settingsvals_ok(Sv))) of
        true -> srv_goaway(Ss, h2settingsvals_err_code(Sv), "invalid SETTINGS");
        false ->
            Acked = srv_ctl_reserve(Ss),
            case (Acked =:= nil orelse Acked =:= []) of
                true -> nil;
                false ->
                    Writer = h2srvstate_writer(Acked),
                    (Writer ! {h2wpeersettings, h2settingsvals_max_frame(Sv), h2settingsvals_init_win(Sv), h2settingsvals_hdr_tbl(Sv), h2settingsvals_min_hdr_tbl(Sv), h2settingsvals_peak_init_win(Sv)}),
                    srv_ctl_emit(Acked, acr_h2_frame_settings_ack()),
                    h2srvstate_with_got_settings(
                        h2srvstate_with_peer_hdr_tbl(
                            h2srvstate_with_peer_init_win(
                                h2srvstate_with_peer_max_frame(Acked, h2settingsvals_max_frame(Sv)),
                                h2settingsvals_init_win(Sv)
                            ),
                            h2settingsvals_hdr_tbl(Sv)
                        ),
                        true
                    )
            end
    end.

%% Notify all active server connection coordinators to stop gracefully.
% !caps: !actors
% -spec stop_all_srv_conns(list(pid())) -> boolean().
stop_all_srv_conns(Conns) ->
    case (Conns =:= nil orelse Conns =:= []) of
        true -> true;
        false ->
            (al_car(Conns) ! {h2srvstopconn}),
            stop_all_srv_conns(al_cdr(Conns))
    end.

%% After asking the accepter to stop, close every descriptor it still hands over until it confirms exit.
% !caps: (!io !actors)
% -spec h2_srv_mgr_drain() -> boolean().
h2_srv_mgr_drain() ->
    receive
        {h2mgraccept, Cfd} -> acr_net:acr_tcp_close(Cfd),
        h2_srv_mgr_drain();
        {h2mgraccepterdone} -> true
    after 5000 ->
        nil
    end.

%% TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
%% accept, and the manager is told when the loop has exited.
% !caps: (!io !actors)
% -spec h2_accept_loop(integer(), pid()) -> atom().
h2_accept_loop(Lfd, Mgr) ->
    receive
        {h2acceptstop} -> (Mgr ! {h2mgraccepterdone}),
        stopped
    after 0 ->
        Cfd = acr_net:acr_tcp_accept_opt(Lfd, 200),
        case (not (Cfd =:= nil orelse Cfd =:= [])) of
            true -> (Mgr ! {h2mgraccept, Cfd});
            false -> nil
        end,
        h2_accept_loop(Lfd, Mgr)
    end.

%% Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending.
% local
% -spec srv_retired_tag() -> integer().
srv_retired_tag() ->
    -1152921504606846976.

%% Idle workers a connection keeps for reuse: at most 32 and never more than max-streams.
% -spec srv_pool_cap(h2srvstate()) -> integer().
srv_pool_cap(Ss) ->
    fx_min(32, h2srvstate_max_streams(Ss)).

%% Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
%% pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
%% minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
% local
% -spec srv_reuse_max_body() -> integer().
srv_reuse_max_body() ->
    65535.

%% True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
%% so its worker may be pooled.
% -spec srv_small_job_p(string(), string()) -> boolean().
srv_small_job_p(ReqBody, RespBody) ->
    ((al_len(ReqBody) =< srv_reuse_max_body()) andalso (al_len(RespBody) =< srv_reuse_max_body())).

%% Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one).
% -spec srv_worker_take(h2srvstate()) -> pid() | nil.
srv_worker_take(Ss) ->
    Idle = h2srvstate_idle(Ss),
    case (Idle =:= nil orelse Idle =:= []) of
        true -> nil;
        false -> al_car(Idle)
    end.

%% Record worker w (the pooled head or a freshly spawned one) as running stream sid.
% -spec srv_worker_assign(h2srvstate(), pid(), integer()) -> h2srvstate().
srv_worker_assign(Ss, W, Sid) ->
    Idle = h2srvstate_idle(Ss),
    h2srvstate_with_wsid(
        h2srvstate_with_workers(
            h2srvstate_with_idle(
                Ss,
                case ((not (Idle =:= nil orelse Idle =:= [])) andalso (al_car(Idle) =:= W)) of
                    true -> al_cdr(Idle);
                    false -> Idle
                end
            ),
            al_put(h2srvstate_workers(Ss), W, Sid)
        ),
        al_put(h2srvstate_wsid(Ss), Sid, W)
    ).

%% After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
%% runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
% -spec srv_worker_cancel(h2srvstate(), integer()) -> h2srvstate().
srv_worker_cancel(Ss, Sid) ->
    M = h2srvstate_wsid(Ss),
    case (not maps:is_key(Sid, M)) of
        true -> Ss;
        false ->
            h2srvstate_with_wsid(
                h2srvstate_with_workers(
                    Ss,
                    al_put(h2srvstate_workers(Ss), maps:get(Sid, M, nil), al_wrap((0 - Sid)))
                ),
                maps:remove(Sid, M)
            )
    end.

%% Tell worker w to exit, keeping it tracked until its down notice arrives.
% local
% !caps: !actors
% -spec srv_retire_worker(h2srvstate(), pid()) -> h2srvstate().
srv_retire_worker(Ss, W) ->
    (W ! {h2wkstop}),
    h2srvstate_with_workers(Ss, al_put(h2srvstate_workers(Ss), W, srv_retired_tag())).

%% Remove pid p from a worker list.
% local
% -spec remove_pid(list(pid()), pid(), list(pid())) -> list(pid()).
remove_pid(Xs, P, Acc) ->
    case (Xs =:= nil orelse Xs =:= []) of
        true -> lists:reverse(Acc);
        false -> case (al_car(Xs) =:= P) of
            true -> remove_pid(al_cdr(Xs), P, Acc);
            false -> remove_pid(al_cdr(Xs), P, al_cons(al_car(Xs), Acc))
        end
    end.

%% A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
%% bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
%% when the stream was reset, or when the job carried a large body (reuse nil).
% !caps: !actors
% -spec srv_worker_done(h2srvstate(), integer(), pid(), boolean()) -> h2srvstate().
srv_worker_done(Ss, Sid, W, Reuse) ->
    Workers = h2srvstate_workers(Ss),
    St = al_map_get_or(Workers, W, 0),
    case (not ((St =:= Sid) orelse (St =:= al_wrap((0 - Sid))))) of
        true -> Ss;
        false ->
            Ss1 = h2srvstate_with_wsid(
                h2srvstate_with_active(Ss, active_clear(h2srvstate_active(Ss), Sid, 2)),
                maps:remove(Sid, h2srvstate_wsid(Ss))
            ),
            case (al_truthy(Reuse) andalso
                (St =:= Sid) andalso
                (al_len(h2srvstate_idle(Ss1)) < srv_pool_cap(Ss1))) of
                true ->
                    (W ! {h2wkpooled}),
                    h2srvstate_with_idle(
                        h2srvstate_with_workers(Ss1, al_put(Workers, W, 0)),
                        al_cons(W, h2srvstate_idle(Ss1))
                    );
                false -> srv_retire_worker(Ss1, W)
            end
    end.

%% A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
%% (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
%% a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
% !caps: !actors
% -spec srv_worker_down(h2srvstate(), pid()) -> h2srvstate().
srv_worker_down(Ss, P) ->
    St = maps:get(P, h2srvstate_workers(Ss), nil),
    Ss1 = h2srvstate_with_workers(Ss, maps:remove(P, h2srvstate_workers(Ss))),
    case (St =:= srv_retired_tag()) of
        true -> Ss1;
        false -> case (St =:= 0) of
            true -> h2srvstate_with_idle(Ss1, remove_pid(h2srvstate_idle(Ss1), P, nil));
            false -> case (St > 0) of
                true -> (h2srvstate_writer(Ss1) ! {h2wresetifopen, St, 2}),
                h2srvstate_with_wsid(
                    h2srvstate_with_active(Ss1, active_clear(h2srvstate_active(Ss1), St, 3)),
                    maps:remove(St, h2srvstate_wsid(Ss1))
                );
                false -> h2srvstate_with_active(Ss1, active_clear(h2srvstate_active(Ss1), al_wrap((0 - St)), 2))
            end
        end
    end.

%% An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
%% already sent to it wins, and the worker serves that job instead).
% !caps: !actors
% -spec srv_worker_idle_exit(h2srvstate(), pid()) -> h2srvstate().
srv_worker_idle_exit(Ss, W) ->
    Workers = h2srvstate_workers(Ss),
    case (maps:is_key(W, Workers) andalso (maps:get(W, Workers, nil) =:= 0)) of
        true -> srv_retire_worker(h2srvstate_with_idle(Ss, remove_pid(h2srvstate_idle(Ss), W, nil)), W);
        false -> Ss
    end.

%% After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
%% stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
%% swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
%% rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
%% extend the deadline.
% !caps: (!io !actors)
% -spec srv_worker_verdict(pid(), integer(), integer()) -> boolean().
srv_worker_verdict(Coord, DeadlineNs, RemMs) ->
    case (RemMs =< 0) of
        true -> nil;
        false ->
            receive
                {h2wkpooled} -> true;
                {h2wkstop} -> nil;
                [down, P, _] when (P =:= Coord) -> nil;
                _ -> srv_worker_verdict(
                    Coord,
                    DeadlineNs,
                    al_wrap(al_div(al_wrap((DeadlineNs - sys_time_ns())), 1000000))
                )
            after RemMs ->
                nil
            end
    end.

%% Send a stop to each worker in ws.
% local
% !caps: !actors
% -spec stop_worker_list(list(pid())) -> boolean().
stop_worker_list(Ws) ->
    case (Ws =:= nil orelse Ws =:= []) of
        true -> true;
        false ->
            (al_car(Ws) ! {h2wkstop}),
            stop_worker_list(al_cdr(Ws))
    end.

%% Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
%% as their handler returns (the closed writer drops their responses).
% !caps: !actors
% -spec srv_stop_workers(h2srvstate()) -> boolean().
srv_stop_workers(Ss) ->
    stop_worker_list(maps:keys(h2srvstate_workers(Ss))).

%% Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
%% Returns #(hblock new-hpack new-rcache).
% -spec resp_hpack_encode(hpackctx(), h2resphpcache() | nil, integer(), #{string() => string()}) -> {string(), hpackctx(), h2resphpcache() | nil}.
resp_hpack_encode(Hp, Rc, St, Headers) ->
    case ((not (Rc =:= nil orelse Rc =:= [])) andalso
        (h2resphpcache_st(Rc) =:= St) andalso
        (h2resphpcache_hp(Rc) =:= Hp) andalso
        (al_len(Headers) =:= al_len(h2resphpcache_hdrs(Rc))) andalso
        (h2resphpcache_hdrs(Rc) =:= Headers)) of
        true -> al_vec([h2resphpcache_blk(Rc), Hp, Rc]);
        false ->
            Sts = case (St =:= 200) of
                true -> "200";
                false -> al_str(St)
            end,
            Reg = map_to_header_pairs(Headers, maps:keys(Headers), nil),
            Enc = acr_h2_hpack_encode(Hp, al_cons(al_cons(":status", Sts), Reg), true),
            Hp1 = al_cdr(Enc),
            al_vec([
                al_car(Enc),
                Hp1,
                case (Hp1 =:= Hp) of
                    true -> make_h2resphpcache(St, Headers, Hp1, al_car(Enc));
                    false -> Rc
                end
            ])
    end.

%% Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
%% :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
% local
% -spec resp_early_hints_info(integer(), #{string() => string()}) -> #{string() => string()} | nil.
resp_early_hints_info(St, Headers) ->
    V = maps:get(":early-hints", Headers, nil),
    case (is_list(V) andalso
        (al_len(V) > 0) andalso
        (St >= 200) andalso
        (St =< 399) andalso
        (not (St =:= 304))) of
        true -> #{"link" => V};
        false -> nil
    end.

%% The final response fields without the reserved :early-hints key (zero copy when it is absent).
% local
% -spec resp_strip_early_hints(#{string() => string()}) -> #{string() => string()}.
resp_strip_early_hints(Headers) ->
    case maps:is_key(":early-hints", Headers) of
        true -> maps:remove(":early-hints", Headers);
        false -> Headers
    end.

%% Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
%% (no END_STREAM), then the final HEADERS and DATA.
% !caps: !actors
% -spec srv_send_resp(pid(), integer(), integer(), #{string() => string()}, string()) -> boolean().
srv_send_resp(Writer, Sid, Status, Headers, Body) ->
    begin
        _XarT18Tmp502 = resp_early_hints_info(Status, Headers),
        case (_XarT18Tmp502 =:= nil orelse _XarT18Tmp502 =:= false) of
            true -> nil;
            false ->
                Info = _XarT18Tmp502,
                (Writer ! {h2wsendinfo, Sid, Info})
        end
    end,
    (Writer ! {h2wsendresp, Sid, Status, resp_strip_early_hints(Headers), Body}),
    true.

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

al_null(nil) -> true;
al_null([]) -> true;
al_null(_) -> false.

