% [Alien pure view (erlang) | 109 fns, 23 structs | 81 effectful]
% effects: spawn=9
-module(acr_ws).
-export([acr_ws_sha1/1, acr_ws_base64_encode/1, acr_ws_accept_key/1, acr_ws_rand_bytes/1, acr_ws_default_opts/0, acr_ws_upgrade/2, acr_ws_connect_opts/4, acr_ws_connect/3, acr_ws_send_text/2, acr_ws_send_binary/2, acr_ws_send_fragment/4, acr_ws_ping/2, acr_ws_recv_timeout/2, acr_ws_recv/1, acr_ws_close/3, acr_ws_serve_opts/3, acr_ws_serve/2, acr_ws_port/1, acr_ws_stop/1, acr_wss_connect_pinned/5, acr_wss_connect_ca/6, acr_wss_serve_opts/5, acr_wss_serve/4]).

%% Configuration options for WebSocket servers, upgrades, and clients.
%% max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
-record(wsopts, {max_frame_bytes, read_timeout_ms, write_timeout_ms, accept_poll_ms}).

%% Full-duplex-safe actor-native WebSocket connection handle.
%% Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
-record(wsconn, {fd, is_client, max_frame_bytes, timeout_ms, writer, reader, path, headers}).

%% Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
%% kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
-record(wsmessage, {kind, data, code}).

%% Running supervised WebSocket server handle.
-record(wsserver, {lfd, port, sup, reaper}).

%% Tracked resource record for one active server connection actor.
-record(wsconntrack, {cfd, writer, reader}).

%% Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
%% tracked handle keeps its own invariant message type.
-record(wspendingdowns, {conns, writers, readers}).

%% In-progress fragmented message state preserved across ws:// receive timeouts.
-record(wsfragstate, {op, total_len, parts, count}).

%% One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3).
-record(wspongwin, {out, pend}).

%% Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag.
-record(wsreadstep, {msg, next_buf, next_off, frag, pong, terminal}).

%% WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
%% count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
%% auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
-record(wssrd, {buf, off, pend, pend_len, need, frag_op, frag_len, frag_parts, frag_count, eof, closed, pong_out, pong_pend}).

%% One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF).
-record(wssrdout, {st, msg}).

%% Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors.
%% -type wsconnreply() :: wswriterreply() | wsreaderreply().

%% Messages sent to a connection's dedicated writer actor.
%% -type wswritercmd() :: {wswriteframe, pid(), integer(), boolean(), string()} | {wswriteclose, pid(), integer(), string(), boolean()} | {wswriterstop, pid()} | {wswritekeyupdate}.

%% Reply from writer actor confirming whether the frame/close completed, tagged with writer pid.
%% -type wswriterreply() :: {wswriteack, pid(), boolean(), boolean()}.

%% Messages sent to a connection's dedicated reader actor.
%% WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
%% -type wsreadercmd() :: {wsreadmsg, pid(), integer()} | {wsreaderdrainclose, pid(), integer()} | {wsreaderstop, pid()} | {wsreaderpumpdata, string()} | {wsreaderpumpeof}.

%% Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
%% Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
%% -type wsreaderreply() :: {wsreadans, pid(), wsmessage() | nil}.

%% Internal messages handled by the WebSocket server connection reaper actor.
%% -type wsreapermsg() :: {wsreaperaccept, integer()} | {wsreapertrack, pid(), pid(), pid()} | {wsreaperclosed, pid()} | {wsreaperstop, pid()}.

%% Reply from the reaper actor confirming shutdown, tagged with the reaper pid.
%% -type wsreaperreply() :: {wsreaperstopped, pid()}.

%% Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off).
%% -type wsframeres() :: {wsframeok, boolean(), integer(), integer(), boolean(), string(), string(), integer()} | {wsframeprotoerr, integer(), string(), string(), integer()} | {wsframetimeout, string(), integer()} | {wsframeeof}.

%% Result of reading an HTTP Upgrade header block from a socket.
%% -type wshdrreadres() :: {wshdrok, string(), string()} | {wshdrerr, atom(), string()}.

%% Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout.
%% -type wsexactres() :: {wsexactok, string()} | {wsexacttimeout, string()} | {wsexacterr}.

%% Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state.
%% -type wsstlshdr() :: {wsstlshdrok, acr_tls:tlsconnection(), string(), string()} | {wsstlshdrerr, acr_tls:tlsconnection(), atom(), string()}.

%% Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
%% a complete frame and the bytes it used, or a protocol error with its close code.
%% -type wssparse() :: {wssparseneed, integer()} | {wssparseframe, boolean(), integer(), string(), integer()} | {wssparseerr, integer(), string()}.

%% Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks.
%% -type wsspumpcmd() :: {wsspumpcredit, integer()}.

% module acr_ws

make_wsopts(MaxFrameBytes, ReadTimeoutMs, WriteTimeoutMs, AcceptPollMs) -> #wsopts{max_frame_bytes = MaxFrameBytes, read_timeout_ms = ReadTimeoutMs, write_timeout_ms = WriteTimeoutMs, accept_poll_ms = AcceptPollMs}.
wsopts_p(X) -> is_record(X, wsopts).
wsopts_max_frame_bytes(#wsopts{max_frame_bytes = Val}) -> Val.
wsopts_with_max_frame_bytes(Rec, Val) -> Rec#wsopts{max_frame_bytes = Val}.
wsopts_read_timeout_ms(#wsopts{read_timeout_ms = Val}) -> Val.
wsopts_with_read_timeout_ms(Rec, Val) -> Rec#wsopts{read_timeout_ms = Val}.
wsopts_write_timeout_ms(#wsopts{write_timeout_ms = Val}) -> Val.
wsopts_with_write_timeout_ms(Rec, Val) -> Rec#wsopts{write_timeout_ms = Val}.
wsopts_accept_poll_ms(#wsopts{accept_poll_ms = Val}) -> Val.
wsopts_with_accept_poll_ms(Rec, Val) -> Rec#wsopts{accept_poll_ms = Val}.

make_wsconn(Fd, IsClient, MaxFrameBytes, TimeoutMs, Writer, Reader, Path, Headers) -> #wsconn{fd = Fd, is_client = IsClient, max_frame_bytes = MaxFrameBytes, timeout_ms = TimeoutMs, writer = Writer, reader = Reader, path = Path, headers = Headers}.
wsconn_p(X) -> is_record(X, wsconn).
wsconn_fd(#wsconn{fd = Val}) -> Val.
wsconn_with_fd(Rec, Val) -> Rec#wsconn{fd = Val}.
wsconn_is_client(#wsconn{is_client = Val}) -> Val.
wsconn_with_is_client(Rec, Val) -> Rec#wsconn{is_client = Val}.
wsconn_max_frame_bytes(#wsconn{max_frame_bytes = Val}) -> Val.
wsconn_with_max_frame_bytes(Rec, Val) -> Rec#wsconn{max_frame_bytes = Val}.
wsconn_timeout_ms(#wsconn{timeout_ms = Val}) -> Val.
wsconn_with_timeout_ms(Rec, Val) -> Rec#wsconn{timeout_ms = Val}.
wsconn_writer(#wsconn{writer = Val}) -> Val.
wsconn_with_writer(Rec, Val) -> Rec#wsconn{writer = Val}.
wsconn_reader(#wsconn{reader = Val}) -> Val.
wsconn_with_reader(Rec, Val) -> Rec#wsconn{reader = Val}.
wsconn_path(#wsconn{path = Val}) -> Val.
wsconn_with_path(Rec, Val) -> Rec#wsconn{path = Val}.
wsconn_headers(#wsconn{headers = Val}) -> Val.
wsconn_with_headers(Rec, Val) -> Rec#wsconn{headers = Val}.

make_wsmessage(Kind, Data, Code) -> #wsmessage{kind = Kind, data = Data, code = Code}.
wsmessage_p(X) -> is_record(X, wsmessage).
wsmessage_kind(#wsmessage{kind = Val}) -> Val.
wsmessage_with_kind(Rec, Val) -> Rec#wsmessage{kind = Val}.
wsmessage_data(#wsmessage{data = Val}) -> Val.
wsmessage_with_data(Rec, Val) -> Rec#wsmessage{data = Val}.
wsmessage_code(#wsmessage{code = Val}) -> Val.
wsmessage_with_code(Rec, Val) -> Rec#wsmessage{code = Val}.

make_wsserver(Lfd, Port, Sup, Reaper) -> #wsserver{lfd = Lfd, port = Port, sup = Sup, reaper = Reaper}.
wsserver_p(X) -> is_record(X, wsserver).
wsserver_lfd(#wsserver{lfd = Val}) -> Val.
wsserver_with_lfd(Rec, Val) -> Rec#wsserver{lfd = Val}.
wsserver_port(#wsserver{port = Val}) -> Val.
wsserver_with_port(Rec, Val) -> Rec#wsserver{port = Val}.
wsserver_sup(#wsserver{sup = Val}) -> Val.
wsserver_with_sup(Rec, Val) -> Rec#wsserver{sup = Val}.
wsserver_reaper(#wsserver{reaper = Val}) -> Val.
wsserver_with_reaper(Rec, Val) -> Rec#wsserver{reaper = Val}.

make_wsconntrack(Cfd, Writer, Reader) -> #wsconntrack{cfd = Cfd, writer = Writer, reader = Reader}.
wsconntrack_p(X) -> is_record(X, wsconntrack).
wsconntrack_cfd(#wsconntrack{cfd = Val}) -> Val.
wsconntrack_with_cfd(Rec, Val) -> Rec#wsconntrack{cfd = Val}.
wsconntrack_writer(#wsconntrack{writer = Val}) -> Val.
wsconntrack_with_writer(Rec, Val) -> Rec#wsconntrack{writer = Val}.
wsconntrack_reader(#wsconntrack{reader = Val}) -> Val.
wsconntrack_with_reader(Rec, Val) -> Rec#wsconntrack{reader = Val}.

make_wspendingdowns(Conns, Writers, Readers) -> #wspendingdowns{conns = Conns, writers = Writers, readers = Readers}.
wspendingdowns_p(X) -> is_record(X, wspendingdowns).
wspendingdowns_conns(#wspendingdowns{conns = Val}) -> Val.
wspendingdowns_with_conns(Rec, Val) -> Rec#wspendingdowns{conns = Val}.
wspendingdowns_writers(#wspendingdowns{writers = Val}) -> Val.
wspendingdowns_with_writers(Rec, Val) -> Rec#wspendingdowns{writers = Val}.
wspendingdowns_readers(#wspendingdowns{readers = Val}) -> Val.
wspendingdowns_with_readers(Rec, Val) -> Rec#wspendingdowns{readers = Val}.

make_wsfragstate(Op, TotalLen, Parts, Count) -> #wsfragstate{op = Op, total_len = TotalLen, parts = Parts, count = Count}.
wsfragstate_p(X) -> is_record(X, wsfragstate).
wsfragstate_op(#wsfragstate{op = Val}) -> Val.
wsfragstate_with_op(Rec, Val) -> Rec#wsfragstate{op = Val}.
wsfragstate_total_len(#wsfragstate{total_len = Val}) -> Val.
wsfragstate_with_total_len(Rec, Val) -> Rec#wsfragstate{total_len = Val}.
wsfragstate_parts(#wsfragstate{parts = Val}) -> Val.
wsfragstate_with_parts(Rec, Val) -> Rec#wsfragstate{parts = Val}.
wsfragstate_count(#wsfragstate{count = Val}) -> Val.
wsfragstate_with_count(Rec, Val) -> Rec#wsfragstate{count = Val}.

make_wspongwin(Out, Pend) -> #wspongwin{out = Out, pend = Pend}.
wspongwin_p(X) -> is_record(X, wspongwin).
wspongwin_out(#wspongwin{out = Val}) -> Val.
wspongwin_with_out(Rec, Val) -> Rec#wspongwin{out = Val}.
wspongwin_pend(#wspongwin{pend = Val}) -> Val.
wspongwin_with_pend(Rec, Val) -> Rec#wspongwin{pend = Val}.

make_wsreadstep(Msg, NextBuf, NextOff, Frag, Pong, Terminal) -> #wsreadstep{msg = Msg, next_buf = NextBuf, next_off = NextOff, frag = Frag, pong = Pong, terminal = Terminal}.
wsreadstep_p(X) -> is_record(X, wsreadstep).
wsreadstep_msg(#wsreadstep{msg = Val}) -> Val.
wsreadstep_with_msg(Rec, Val) -> Rec#wsreadstep{msg = Val}.
wsreadstep_next_buf(#wsreadstep{next_buf = Val}) -> Val.
wsreadstep_with_next_buf(Rec, Val) -> Rec#wsreadstep{next_buf = Val}.
wsreadstep_next_off(#wsreadstep{next_off = Val}) -> Val.
wsreadstep_with_next_off(Rec, Val) -> Rec#wsreadstep{next_off = Val}.
wsreadstep_frag(#wsreadstep{frag = Val}) -> Val.
wsreadstep_with_frag(Rec, Val) -> Rec#wsreadstep{frag = Val}.
wsreadstep_pong(#wsreadstep{pong = Val}) -> Val.
wsreadstep_with_pong(Rec, Val) -> Rec#wsreadstep{pong = Val}.
wsreadstep_terminal(#wsreadstep{terminal = Val}) -> Val.
wsreadstep_with_terminal(Rec, Val) -> Rec#wsreadstep{terminal = Val}.

%% Compute the raw 20-byte SHA-1 digest of msg (RFC 3174).
% -spec acr_ws_sha1(string()) -> string().
acr_ws_sha1(Msg) ->
    acr_ws_wire:acr_ws_sha1(Msg).

%% Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
% -spec acr_ws_base64_encode(string()) -> string().
acr_ws_base64_encode(Data) ->
    acr_ws_wire:acr_ws_base64_encode(Data).

%% Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
% -spec acr_ws_accept_key(string()) -> string().
acr_ws_accept_key(ClientKey) ->
    acr_ws_wire:acr_ws_accept_key(ClientKey).

%% Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
% !caps: !fs-ro
% -spec acr_ws_rand_bytes(integer()) -> string().
acr_ws_rand_bytes(N) ->
    acr_ws_wire:acr_ws_rand_bytes(N).

%% Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing.
% local
% -spec ws_tail(string(), integer()) -> string().
ws_tail(S, N) ->
    M = al_len(S),
    case (M =< N) of
        true -> S;
        false -> al_sub(S, al_wrap((M - N)), M)
    end.

%% Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired.
% local
% !caps: !io
% -spec ws_hdr_ms_left(integer()) -> integer().
ws_hdr_ms_left(DeadlineNs) ->
    case (DeadlineNs < 0) of
        true -> -1;
        false -> wss_ms_left(DeadlineNs)
    end.

%% Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
% local
% -spec ws_hdr_split(string(), integer(), integer()) -> wshdrreadres().
ws_hdr_split(Full, Idx, MaxBytes) ->
    case (Idx > MaxBytes) of
        true -> {wshdrerr, 'too-large', "header too large"};
        false ->
            After = al_wrap((Idx + 4)),
            Flen = al_len(Full),
            {wshdrok, al_sub(Full, 0, Idx), case (After =:= Flen) of
    true -> "";
    false -> al_sub(Full, After, Flen)
end}
    end.

%% O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
%% for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
% local
% !caps: !io
% -spec read_http_hdr_gather(integer(), list(string()), integer(), string(), integer(), integer()) -> wshdrreadres().
read_http_hdr_gather(Fd, Parts, Total, Tail, MaxBytes, DeadlineNs) ->
    Ms = ws_hdr_ms_left(DeadlineNs),
    case (Total >= al_wrap((MaxBytes + 4))) of
        true -> {wshdrerr, 'too-large', "header too large"};
        false -> case (Ms =:= 0) of
            true -> {wshdrerr, timeout, "header read timeout"};
            false -> Rem = al_wrap((al_wrap((MaxBytes + 4)) - Total)),
            Want = case (Rem < 4096) of
                true -> Rem;
                false -> 4096
            end,
            Chunk = acr_net:acr_tcp_read_opt(Fd, Want, Ms),
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> {wshdrerr, timeout, "header read timeout"};
                false -> case (al_len(Chunk) =:= 0) of
                    true -> {wshdrerr, eof, case (Total =:= 0) of
    true -> "unexpected eof";
    false -> "unexpected eof in headers"
end};
                    false -> Probe = case (al_len(Tail) =:= 0) of
                        true -> Chunk;
                        false -> (Tail ++ Chunk)
                    end,
                    K = string_find(Probe, "\r\n\r\n", 0),
                    NextParts = al_cons(Chunk, Parts),
                    NextTotal = al_wrap((Total + al_len(Chunk))),
                    case (K >= 0) of
                        true -> ws_hdr_split(ws_join_chunks(NextParts), al_wrap((al_wrap((Total - al_len(Tail))) + K)), MaxBytes);
                        false -> read_http_hdr_gather(Fd, NextParts, NextTotal, ws_tail(Probe, 3), MaxBytes, DeadlineNs)
                    end
                end
            end
        end
    end.

%% Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
%% like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
% local
% !caps: !io
% -spec read_http_hdr_block(integer(), string(), integer(), integer(), integer()) -> wshdrreadres().
read_http_hdr_block(Fd, Buf, MaxBytes, TimeoutMs, ScanFrom) ->
    Blen = al_len(Buf),
    Idx = case (Blen =:= 0) of
        true -> -1;
        false -> string_find(Buf, "\r\n\r\n", ScanFrom)
    end,
    case (Idx >= 0) of
        true -> ws_hdr_split(Buf, Idx, MaxBytes);
        false -> case (Blen >= al_wrap((MaxBytes + 4))) of
            true -> {wshdrerr, 'too-large', "header too large"};
            false -> read_http_hdr_gather(
                Fd,
                case (Blen =:= 0) of
                    true -> nil;
                    false -> [Buf]
                end,
                Blen,
                ws_tail(Buf, 3),
                MaxBytes,
                wss_deadline(TimeoutMs)
            )
        end
    end.

%% Return an empty ws:// fragmentation state.
% local
% -spec ws_empty_frag() -> wsfragstate().
ws_empty_frag() ->
    make_wsfragstate(0, 0, nil, 0).

%% Return an idle ws:// auto-Pong credit window with no Pong in flight.
% local
% -spec ws_empty_pong() -> wspongwin().
ws_empty_pong() ->
    make_wspongwin(nil, nil).

%% Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed.
% local
% !caps: !actors
% -spec ws_pong_acked(wspongwin(), pid(), boolean()) -> wspongwin().
ws_pong_acked(Pw, Writer, Closed) ->
    Pending = wspongwin_pend(Pw),
    case al_truthy(Closed) of
        true -> ws_empty_pong();
        false -> case (Pending =:= nil orelse Pending =:= []) of
            true -> make_wspongwin(nil, nil);
            false -> wss_post_frame(Writer, 10, Pending),
            make_wspongwin(true, nil)
        end
    end.

%% Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit.
% local
% !caps: !actors
% -spec ws_pong_drain_acks(wspongwin(), pid()) -> wspongwin().
ws_pong_drain_acks(Pw, Writer) ->
    receive
        {wswriteack, _, _, _} -> ws_pong_drain_acks(ws_pong_acked(Pw, Writer, nil), Writer)
    after 0 ->
        Pw
    end.

%% Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure.
% local
% !caps: !actors
% -spec ws_queue_pong(wspongwin(), pid(), string()) -> wspongwin().
ws_queue_pong(Pw, Writer, Payload) ->
    Pw1 = ws_pong_drain_acks(Pw, Writer),
    case al_truthy(wspongwin_out(Pw1)) of
        true -> make_wspongwin(true, Payload);
        false ->
            wss_post_frame(Writer, 10, Payload),
            make_wspongwin(true, nil)
    end.

%% Join a reversed chunk list into one contiguous byte string.
% local
% -spec ws_join_chunks(list(string())) -> string().
ws_join_chunks(Chunks) ->
    case (Chunks =:= nil orelse Chunks =:= []) of
        true -> "";
        false -> case al_null(al_cdr(Chunks)) of
            true -> al_car(Chunks);
            false -> bytes_concat(lists:reverse(Chunks))
        end
    end.

%% Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns.
% local
% !caps: !io
% -spec ws_read_deadline(integer()) -> integer().
ws_read_deadline(TimeoutMs) ->
    case (TimeoutMs < 0) of
        true -> -1;
        false -> case (TimeoutMs =:= 0) of
            true -> -2;
            false -> wss_deadline(TimeoutMs)
        end
    end.

%% True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed.
% local
% !caps: !io
% -spec ws_deadline_expired_p(integer()) -> boolean().
ws_deadline_expired_p(DeadlineNs) ->
    ((DeadlineNs =:= -2) orelse ((DeadlineNs >= 0) andalso (wss_ms_left(DeadlineNs) =:= 0))).

%% Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
%% already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
% local
% !caps: !io
% -spec read_at_least_more(integer(), integer(), integer(), integer(), list(string())) -> wsexactres().
read_at_least_more(Fd, Want, Got, DeadlineNs, Chunks) ->
    case (Got >= Want) of
        true -> {wsexactok, ws_join_chunks(Chunks)};
        false ->
            Rem = al_wrap((Want - Got)),
            Ask = case (Rem < 4096) of
                true -> 4096;
                false -> case (Rem > 65536) of
                    true -> 65536;
                    false -> Rem
                end
            end,
            Ms = case (DeadlineNs =:= -1) of
                true -> -1;
                false -> case (DeadlineNs =:= -2) of
                    true -> 0;
                    false -> wss_ms_left(DeadlineNs)
                end
            end,
            Chunk = case ((DeadlineNs >= 0) andalso (Ms =:= 0)) of
                true -> nil;
                false -> acr_net:acr_tcp_read_opt(Fd, Ask, Ms)
            end,
            case (Chunk =:= nil orelse Chunk =:= []) of
                true -> {wsexacttimeout, ws_join_chunks(Chunks)};
                false -> case (al_len(Chunk) =:= 0) of
                    true -> {wsexacterr};
                    false -> read_at_least_more(Fd, Want, al_wrap((Got + al_len(Chunk))), DeadlineNs, al_cons(Chunk, Chunks))
                end
            end
    end.

%% Write complete string data to fd within timeout-ms, returning t iff every byte was sent.
% local
% !caps: !io
% -spec tcp_write_all(integer(), string(), integer()) -> boolean().
tcp_write_all(Fd, Data, TimeoutMs) ->
    Nw = acr_net:acr_tcp_write_opt(Fd, Data, TimeoutMs),
    ((not (Nw =:= nil orelse Nw =:= [])) andalso (Nw =:= al_len(Data))).

%% Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
%% advances off in place without copying the unread remainder, compacting only when more bytes are needed.
% local
% !caps: !io
% -spec read_one_frame(integer(), string(), integer(), boolean(), integer(), integer()) -> wsframeres().
read_one_frame(Fd, Buf, Off, IsClient, MaxFrameBytes, DeadlineNs) ->
    case wss_parse_frame(Buf, Off, IsClient, MaxFrameBytes) of
        {wssparseframe, Fin, Opcode, Payload, Used} -> Off1 = al_wrap((Off + Used)),
        Blen = al_len(Buf),
        case (Off1 =:= Blen) of
            true -> {wsframeok, Fin, 0, Opcode, nil, Payload, "", 0};
            false -> {wsframeok, Fin, 0, Opcode, nil, Payload, Buf, Off1}
        end;
        {wssparseerr, Code, Detail} -> {wsframeprotoerr, Code, Detail, Buf, Off};
        {wssparseneed, Need} -> Blen_1 = al_len(Buf),
        Rest = case (Off =:= 0) of
            true -> Buf;
            false -> al_sub(Buf, Off, Blen_1)
        end,
        Rlen = al_len(Rest),
        case read_at_least_more(
    Fd,
    Need,
    Rlen,
    DeadlineNs,
    case (Rlen =:= 0) of
        true -> nil;
        false -> [Rest]
    end
) of
            {wsexactok, Buf1} -> read_one_frame(Fd, Buf1, 0, IsClient, MaxFrameBytes, DeadlineNs);
            {wsexacttimeout, Partial} -> {wsframetimeout, Partial, 0};
            {wsexacterr} -> {wsframeeof};
            _ -> nil
        end;
        _ -> nil
    end.

%% Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
%% registration-free local actor liveness check (no monitor allocation per send/recv).
% local
% !caps: !actors
% -spec a___acr_rt_pid_alive(pid()) -> boolean().
a___acr_rt_pid_alive(P) ->
    _S = self(),
    case (P =:= _S) of
        true -> true;
        false -> is_pid(P)
    end.

%% Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous).
% local
% !caps: !actors
% -spec ws_flush_write_acks() -> boolean().
ws_flush_write_acks() ->
    receive
        {wswriteack, _, _, _} -> ws_flush_write_acks()
    after 0 ->
        true
    end.

%% Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
%% crashed writer returns nil promptly instead of stalling for 30 s.
% local
% !caps: !actors
% -spec ws_await_write_ack(pid(), integer(), integer()) -> boolean().
ws_await_write_ack(Writer, SliceMs, RemMs) ->
    case (RemMs =< 0) of
        true -> nil;
        false ->
            W = case (RemMs < SliceMs) of
                true -> RemMs;
                false -> SliceMs
            end,
            St = receive
                {wswriteack, From, Ok, _} when (From =:= Writer) -> case al_truthy(Ok) of
                    true -> ok;
                    false -> fail
                end
            after W ->
                wait
            end,
            case (St =:= ok) of
                true -> true;
                false -> case (St =:= fail) of
                    true -> nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Writer)) of
                        true -> ws_await_write_ack(
                            Writer,
                            case (SliceMs < 500) of
                                true -> al_wrap((SliceMs * 2));
                                false -> 500
                            end,
                            al_wrap((RemMs - W))
                        );
                        false -> receive
                            {wswriteack, From_1, Ok_1, _} when (From_1 =:= Writer) -> Ok_1
                        after 0 ->
                            nil
                        end
                    end
                end
            end
    end.

%% Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead).
% local
% !caps: !actors
% -spec writer_send_frame(pid(), integer(), boolean(), string()) -> boolean().
writer_send_frame(Writer, Opcode, Fin, Payload) ->
    ws_flush_write_acks(),
    case (not al_truthy(a___acr_rt_pid_alive(Writer))) of
        true -> nil;
        false ->
            Me = self(),
            (Writer ! {wswriteframe, Me, Opcode, Fin, Payload}),
            ws_await_write_ack(Writer, 50, 30000)
    end.

%% Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd.
% local
% !caps: (!io !fs-ro !actors)
% -spec ws_writer_loop(integer(), boolean(), integer(), boolean(), boolean(), pid() | nil) -> atom().
ws_writer_loop(Fd, IsClient, WriteTmo, CloseSent, FdClosed, Owner) ->
    Wself = self(),
    receive
        [down, P, Reason] when ((not (Owner =:= nil orelse Owner =:= [])) andalso (P =:= Owner)) -> case ((Reason =:= normal) andalso (not al_truthy(FdClosed))) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        'owner-down';
        {wswriteframe, ReplyTo, Opcode, Fin, Payload} -> case (al_truthy(CloseSent) orelse al_truthy(FdClosed)) of
            true ->
                (ReplyTo ! {wswriteack, Wself, nil, true}),
                ws_writer_loop(Fd, IsClient, WriteTmo, CloseSent, FdClosed, Owner);
            false ->
                Mask4 = case al_truthy(IsClient) of
                    true -> acr_ws_rand_bytes(4);
                    false -> ""
                end,
                Wire = acr_ws_wire:encode_ws_frame(Opcode, Fin, IsClient, Mask4, Payload),
                Ok = tcp_write_all(Fd, Wire, WriteTmo),
                (ReplyTo ! {wswriteack, Wself, Ok, nil}),
                ws_writer_loop(Fd, IsClient, WriteTmo, CloseSent, FdClosed, Owner)
        end;
        {wswriteclose, ReplyTo_1, Code, Reason_1, ShutdownFd} -> Already = CloseSent,
        Ok_1 = case (al_truthy(CloseSent) orelse al_truthy(FdClosed)) of
            true -> true;
            false ->
                Payload_1 = acr_ws_wire:encode_close_payload(Code, Reason_1),
                Mask4_1 = case al_truthy(IsClient) of
                    true -> acr_ws_rand_bytes(4);
                    false -> ""
                end,
                Wire_1 = acr_ws_wire:encode_ws_frame(8, true, IsClient, Mask4_1, Payload_1),
                tcp_write_all(Fd, Wire_1, WriteTmo)
        end,
        _Cl = case (al_truthy(ShutdownFd) andalso (not al_truthy(FdClosed))) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        NextClosed = case FdClosed of AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1; _ -> ShutdownFd end,
        (ReplyTo_1 ! {wswriteack, Wself, Ok_1, Already}),
        ws_writer_loop(Fd, IsClient, WriteTmo, true, NextClosed, Owner);
        {wswriterstop, ReplyTo_2} -> case (not al_truthy(FdClosed)) of
            true -> acr_net:acr_tcp_close(Fd);
            false -> nil
        end,
        (ReplyTo_2 ! {wswriteack, Wself, true, true}),
        stopped;
        _ -> ws_writer_loop(Fd, IsClient, WriteTmo, CloseSent, FdClosed, Owner)
    end.

%% Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
%% Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
%% so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
%% cursor, fragment state, and in-flight Pong state across timeouts.
% local
% !caps: (!io !actors)
% -spec ws_read_message_loop(integer(), string(), integer(), boolean(), integer(), integer(), pid(), wsfragstate(), wspongwin()) -> wsreadstep().
ws_read_message_loop(Fd, Buf, Off, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag, Pong) ->
    FragOp = wsfragstate_op(Frag),
    FragLen = wsfragstate_total_len(Frag),
    FragParts = wsfragstate_parts(Frag),
    FragCount = wsfragstate_count(Frag),
    case read_one_frame(Fd, Buf, Off, IsClient, MaxFrameBytes, DeadlineNs) of
        {wsframetimeout, PartialBuf, PartialOff} -> make_wsreadstep(nil, PartialBuf, PartialOff, Frag, Pong, nil);
        {wsframeeof} -> make_wsreadstep(nil, "", 0, ws_empty_frag(), ws_empty_pong(), true);
        {wsframeprotoerr, Code, Detail, Buf1, Off1} -> wss_post_close(Writer, Code, Detail, nil),
        make_wsreadstep(
            make_wsmessage(error, Detail, Code),
            Buf1,
            Off1,
            ws_empty_frag(),
            ws_empty_pong(),
            true
        );
        {wsframeok, Fin, _Rsv, Opcode, _Masked, Payload, Buf1_1, Off1_1} -> case (Opcode =:= 9) of
            true -> Pong1 = ws_queue_pong(Pong, Writer, Payload),
            case al_truthy(ws_deadline_expired_p(DeadlineNs)) of
                true -> make_wsreadstep(nil, Buf1_1, Off1_1, Frag, Pong1, nil);
                false -> ws_read_message_loop(Fd, Buf1_1, Off1_1, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag, Pong1)
            end;
            false -> case (Opcode =:= 10) of
                true -> case (FragOp > 0) of
                    true ->
                        case al_truthy(ws_deadline_expired_p(DeadlineNs)) of
                            true -> make_wsreadstep(nil, Buf1_1, Off1_1, Frag, Pong, nil);
                            false -> ws_read_message_loop(Fd, Buf1_1, Off1_1, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag, Pong)
                        end;
                    false -> make_wsreadstep(make_wsmessage(pong, Payload, 0), Buf1_1, Off1_1, ws_empty_frag(), Pong, nil)
                end;
                false -> case (Opcode =:= 8) of
                    true -> Plen = al_len(Payload),
                    case (Plen =:= 0) of
                        true -> wss_post_close(Writer, 0, "", nil),
                        make_wsreadstep(
                            make_wsmessage(close, "", 1005),
                            Buf1_1,
                            Off1_1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        );
                        false -> case (Plen =:= 1) of
                            true -> wss_post_close(Writer, 1002, "invalid close payload length", nil),
                            make_wsreadstep(
                                make_wsmessage(error, "invalid close payload length", 1002),
                                Buf1_1,
                                Off1_1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            );
                            false -> Code_1 = acr_ws_wire:u16_be_at(Payload, 0),
                            Reason = case (Plen > 2) of
                                true -> al_sub(Payload, 2, Plen);
                                false -> ""
                            end,
                            case (not al_truthy(acr_ws_wire:ws_valid_close_code_p(Code_1))) of
                                true -> wss_post_close(Writer, 1002, "invalid close status code", nil),
                                make_wsreadstep(
                                    make_wsmessage(error, "invalid close status code", 1002),
                                    Buf1_1,
                                    Off1_1,
                                    ws_empty_frag(),
                                    ws_empty_pong(),
                                    true
                                );
                                false -> case (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Reason))) of
                                    true -> wss_post_close(Writer, 1007, "invalid UTF-8 in close reason", nil),
                                    make_wsreadstep(
                                        make_wsmessage(error, "invalid UTF-8 in close reason", 1007),
                                        Buf1_1,
                                        Off1_1,
                                        ws_empty_frag(),
                                        ws_empty_pong(),
                                        true
                                    );
                                    false -> wss_post_close(Writer, Code_1, Reason, nil),
                                    make_wsreadstep(
                                        make_wsmessage(close, Reason, Code_1),
                                        Buf1_1,
                                        Off1_1,
                                        ws_empty_frag(),
                                        ws_empty_pong(),
                                        true
                                    )
                                end
                            end
                        end
                    end;
                    false -> case (Opcode =:= 0) of
                        true -> case (FragOp =:= 0) of
                            true -> wss_post_close(Writer, 1002, "unexpected continuation frame", nil),
                            make_wsreadstep(
                                make_wsmessage(error, "unexpected continuation frame", 1002),
                                Buf1_1,
                                Off1_1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            );
                            false -> case (al_len(Payload) > al_wrap((MaxFrameBytes - FragLen))) of
                                true -> wss_post_close(Writer, 1009, "fragmented message exceeds max-frame-bytes", nil),
                                make_wsreadstep(
                                    make_wsmessage(error, "fragmented message exceeds max-frame-bytes", 1009),
                                    Buf1_1,
                                    Off1_1,
                                    ws_empty_frag(),
                                    ws_empty_pong(),
                                    true
                                );
                                false -> case (FragCount >= wss_max_fragments()) of
                                    true -> wss_post_close(Writer, 1009, "fragmented message has too many frames", nil),
                                    make_wsreadstep(
                                        make_wsmessage(error, "fragmented message has too many frames", 1009),
                                        Buf1_1,
                                        Off1_1,
                                        ws_empty_frag(),
                                        ws_empty_pong(),
                                        true
                                    );
                                    false -> Parts1 = case (al_len(Payload) =:= 0) of
                                        true -> FragParts;
                                        false -> al_cons(Payload, FragParts)
                                    end,
                                    Frag1 = make_wsfragstate(FragOp, al_wrap((FragLen + al_len(Payload))), Parts1, al_wrap((FragCount + 1))),
                                    case al_truthy(Fin) of
                                        true -> Full = bytes_concat(lists:reverse(Parts1)),
                                        case ((FragOp =:= 1) andalso (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Full)))) of
                                            true ->
                                                wss_post_close(Writer, 1007, "invalid UTF-8 in text message", nil),
                                                make_wsreadstep(
                                                    make_wsmessage(error, "invalid UTF-8 in text message", 1007),
                                                    Buf1_1,
                                                    Off1_1,
                                                    ws_empty_frag(),
                                                    ws_empty_pong(),
                                                    true
                                                );
                                            false ->
                                                Kind = case (FragOp =:= 1) of
                                                    true -> text;
                                                    false -> binary
                                                end,
                                                make_wsreadstep(make_wsmessage(Kind, Full, 0), Buf1_1, Off1_1, ws_empty_frag(), Pong, nil)
                                        end;
                                        false -> case al_truthy(ws_deadline_expired_p(DeadlineNs)) of
                                            true -> make_wsreadstep(nil, Buf1_1, Off1_1, Frag1, Pong, nil);
                                            false -> ws_read_message_loop(Fd, Buf1_1, Off1_1, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag1, Pong)
                                        end
                                    end
                                end
                            end
                        end;
                        false -> case (FragOp > 0) of
                            true -> wss_post_close(Writer, 1002, "data frame interleaved in fragmented message", nil),
                            make_wsreadstep(
                                make_wsmessage(error, "data frame interleaved in fragmented message", 1002),
                                Buf1_1,
                                Off1_1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            );
                            false -> case al_truthy(Fin) of
                                true -> case ((Opcode =:= 1) andalso (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Payload)))) of
                                    true ->
                                        wss_post_close(Writer, 1007, "invalid UTF-8 in text frame", nil),
                                        make_wsreadstep(
                                            make_wsmessage(error, "invalid UTF-8 in text frame", 1007),
                                            Buf1_1,
                                            Off1_1,
                                            ws_empty_frag(),
                                            ws_empty_pong(),
                                            true
                                        );
                                    false ->
                                        Kind_1 = case (Opcode =:= 1) of
                                            true -> text;
                                            false -> binary
                                        end,
                                        make_wsreadstep(make_wsmessage(Kind_1, Payload, 0), Buf1_1, Off1_1, ws_empty_frag(), Pong, nil)
                                end;
                                false -> Frag1_1 = make_wsfragstate(
                                    Opcode,
                                    al_len(Payload),
                                    case (al_len(Payload) =:= 0) of
                                        true -> nil;
                                        false -> [Payload]
                                    end,
                                    1
                                ),
                                case al_truthy(ws_deadline_expired_p(DeadlineNs)) of
                                    true -> make_wsreadstep(nil, Buf1_1, Off1_1, Frag1_1, Pong, nil);
                                    false -> ws_read_message_loop(Fd, Buf1_1, Off1_1, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag1_1, Pong)
                                end
                            end
                        end
                    end
                end
            end
        end;
        _ -> nil
    end.

%% After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
%% peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
% local
% !caps: (!io !actors)
% -spec ws_drain_close_loop(integer(), string(), integer(), boolean(), integer(), pid(), wsfragstate(), wspongwin(), integer()) -> wsmessage() | nil.
ws_drain_close_loop(Fd, Buf, Off, IsClient, MaxFrameBytes, Writer, Frag, Pong, DeadlineNs) ->
    case (ws_hdr_ms_left(DeadlineNs) =:= 0) of
        true -> nil;
        false ->
            Step = ws_read_message_loop(Fd, Buf, Off, IsClient, MaxFrameBytes, DeadlineNs, Writer, Frag, Pong),
            Msg = wsreadstep_msg(Step),
            case ((Msg =:= nil orelse Msg =:= []) orelse al_truthy(wsreadstep_terminal(Step))) of
                true -> Msg;
                false -> case ((wsmessage_kind(Msg) =:= close) orelse (wsmessage_kind(Msg) =:= error)) of
                    true -> Msg;
                    false -> ws_drain_close_loop(
                        Fd,
                        wsreadstep_next_buf(Step),
                        wsreadstep_next_off(Step),
                        IsClient,
                        MaxFrameBytes,
                        Writer,
                        wsreadstep_frag(Step),
                        wsreadstep_pong(Step),
                        DeadlineNs
                    )
                end
            end
    end.

%% Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
%% Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
% local
% !caps: (!io !actors)
% -spec ws_reader_loop(integer(), string(), integer(), boolean(), integer(), pid(), wsfragstate(), wspongwin(), boolean(), pid() | nil) -> atom().
ws_reader_loop(Fd, Buf, Off, IsClient, MaxFrameBytes, Writer, Frag, Pong, Closed, Owner) ->
    Rself = self(),
    receive
        [down, P, _] when ((not (Owner =:= nil orelse Owner =:= [])) andalso (P =:= Owner)) -> 'owner-down';
        {wswriteack, _, _, _} -> ws_reader_loop(
            Fd,
            Buf,
            Off,
            IsClient,
            MaxFrameBytes,
            Writer,
            Frag,
            ws_pong_acked(Pong, Writer, Closed),
            Closed,
            Owner
        );
        {wsreadmsg, ReplyTo, TimeoutMs} -> case al_truthy(Closed) of
            true ->
                (ReplyTo ! {wsreadans, Rself, nil}),
                ws_reader_loop(
                    Fd,
                    "",
                    0,
                    IsClient,
                    MaxFrameBytes,
                    Writer,
                    ws_empty_frag(),
                    ws_empty_pong(),
                    true,
                    Owner
                );
            false ->
                Step = ws_read_message_loop(
                    Fd,
                    Buf,
                    Off,
                    IsClient,
                    MaxFrameBytes,
                    ws_read_deadline(TimeoutMs),
                    Writer,
                    Frag,
                    Pong
                ),
                Msg = wsreadstep_msg(Step),
                Buf1 = wsreadstep_next_buf(Step),
                Off1 = wsreadstep_next_off(Step),
                Frag1 = wsreadstep_frag(Step),
                Pong1 = wsreadstep_pong(Step),
                IsTerm = wsreadstep_terminal(Step),
                (ReplyTo ! {wsreadans, Rself, Msg}),
                ws_reader_loop(
                    Fd,
                    case al_truthy(IsTerm) of
                        true -> "";
                        false -> Buf1
                    end,
                    case al_truthy(IsTerm) of
                        true -> 0;
                        false -> Off1
                    end,
                    IsClient,
                    MaxFrameBytes,
                    Writer,
                    case al_truthy(IsTerm) of
                        true -> ws_empty_frag();
                        false -> Frag1
                    end,
                    case al_truthy(IsTerm) of
                        true -> ws_empty_pong();
                        false -> Pong1
                    end,
                    IsTerm,
                    Owner
                )
        end;
        {wsreaderdrainclose, ReplyTo_1, TimeoutMs_1} -> case al_truthy(Closed) of
            true ->
                (ReplyTo_1 ! {wsreadans, Rself, nil}),
                stopped;
            false ->
                Msg_1 = ws_drain_close_loop(
                    Fd,
                    Buf,
                    Off,
                    IsClient,
                    MaxFrameBytes,
                    Writer,
                    Frag,
                    Pong,
                    wss_deadline(TimeoutMs_1)
                ),
                (ReplyTo_1 ! {wsreadans, Rself, Msg_1}),
                stopped
        end;
        {wsreaderstop, ReplyTo_2} -> (ReplyTo_2 ! {wsreadans, Rself, nil}),
        stopped;
        _ -> ws_reader_loop(Fd, Buf, Off, IsClient, MaxFrameBytes, Writer, Frag, Pong, Closed, Owner)
    end.

%% Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set).
% local
% !caps: (!io !fs-ro !actors)
% -spec ws_make_conn(integer(), boolean(), wsopts(), string(), string(), #{string() => string()}, pid() | nil) -> wsconn().
ws_make_conn(Fd, IsClient, Opts, Leftover, Path, Headers, Owner) ->
    MaxFb = wsopts_max_frame_bytes(Opts),
    RdTmo = wsopts_read_timeout_ms(Opts),
    WrTmo = wsopts_write_timeout_ms(Opts),
    Writer = spawn(fun() -> al_apply(fun() -> case (not (Owner =:= nil orelse Owner =:= [])) of
        true -> erlang:monitor(process, Owner);
        false -> nil
    end,
    ws_writer_loop(Fd, IsClient, WrTmo, nil, nil, Owner) end, nil) end),
    Reader = spawn(fun() -> al_apply(fun() -> case (not (Owner =:= nil orelse Owner =:= [])) of
        true -> erlang:monitor(process, Owner);
        false -> nil
    end,
    ws_reader_loop(
        Fd,
        Leftover,
        0,
        IsClient,
        MaxFb,
        Writer,
        ws_empty_frag(),
        ws_empty_pong(),
        nil,
        Owner
    ) end, nil) end),
    make_wsconn(Fd, IsClient, MaxFb, RdTmo, Writer, Reader, Path, Headers).

%% Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll).
% -spec acr_ws_default_opts() -> wsopts().
acr_ws_default_opts() ->
    make_wsopts(4194304, 30000, 15000, 200).

%% Send an HTTP error response on a failed WebSocket Upgrade handshake.
% local
% !caps: !io
% -spec send_upgrade_reject(integer(), string(), string(), integer()) -> boolean().
send_upgrade_reject(Fd, StatusLine, Body, Tmo) ->
    Wire = (StatusLine ++ "Content-Type: text/plain\r\n" ++ "Content-Length: " ++ al_str(al_len(Body)) ++ "\r\n" ++ "Connection: close\r\n\r\n" ++ Body),
    tcp_write_all(Fd, Wire, Tmo).

%% Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path).
% local
% -spec parse_ws_req_line(string()) -> string() | nil.
parse_ws_req_line(Line) ->
    Sp1 = bytes_find_byte(Line, 0, 32),
    case (Sp1 =< 0) of
        true -> nil;
        false ->
            Sp2 = bytes_find_byte(Line, al_wrap((Sp1 + 1)), 32),
            case ((Sp2 =< al_wrap((Sp1 + 1))) orelse (al_wrap((Sp2 + 1)) >= al_len(Line))) of
                true -> nil;
                false ->
                    Method = al_sub(Line, 0, Sp1),
                    Target = al_sub(Line, al_wrap((Sp1 + 1)), Sp2),
                    Ver = al_sub(Line, al_wrap((Sp2 + 1)), al_len(Line)),
                    case ((Method =:= "GET") andalso
                        (Ver =:= "HTTP/1.1") andalso
                        al_truthy(acr_ws_wire:wire_atom_p(Target))) of
                        true -> Target;
                        false -> nil
                    end
            end
    end.

%% Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port].
% local
% -spec ws_valid_host_p(string()) -> boolean().
ws_valid_host_p(Host) ->
    Trimmed = acr_ws_wire:trim_ows(Host),
    case (al_len(Trimmed) > 0) of
        true ->
            case (Trimmed =:= Host) of true -> http1_lex:valid_host_value_p(Trimmed); false -> nil end;
        false -> nil
    end.

%% Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
%% framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
% @macro
ws_with_req_head(Block, Path, Hdrs, Body) ->
    ['let*', [[blen, [len, Block]], ['first-crlf', ['string-find', Block, "\r\n", 0]], [rline, ['if', ['fx>=', 'first-crlf', 0], [sub, Block, 0, 'first-crlf'], Block]], ['hdr-start', ['if', ['fx>=', 'first-crlf', 0], ['fx+', 'first-crlf', 2], blen]], [Path, ['if', ['wire/head-framing-ok-p', Block], ['parse-ws-req-line', rline], nil]], [Hdrs, ['if', [null, Path], nil, ['wire/parse-headers-loop', Block, 'hdr-start', blen, [map]]]]], Body].

%% Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
%% evaluate body. Shared by the plain-TCP and TLS clients.
% @macro
ws_with_resp_head(Block, Hdrs, Body) ->
    ['let*', [[blen, [len, Block]], ['first-crlf', ['string-find', Block, "\r\n", 0]], [sline, ['if', ['fx>=', 'first-crlf', 0], [sub, Block, 0, 'first-crlf'], Block]], ['hdr-start', ['if', ['fx>=', 'first-crlf', 0], ['fx+', 'first-crlf', 2], blen]], [Hdrs, ['if', ['and', ['wire/head-framing-ok-p', Block], ['ws-status-101-p', sline]], ['wire/parse-headers-loop', Block, 'hdr-start', blen, [map]], nil]]], Body].

%% True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
%% (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
% local
% -spec ws_req_body_framing_p(#{string() => string()}) -> boolean().
ws_req_body_framing_p(Hdrs) ->
    (maps:is_key("transfer-encoding", Hdrs) orelse
        (maps:is_key("content-length", Hdrs) andalso
            (not (maps:get("content-length", Hdrs, nil) =:= "0")))).

%% Validate the Upgrade request in order: request line, body framing, version, then headers.
%% Run the matching rejection and return nil, or run the success form.
% @macro
ws_upgrade_dispatch(Path, Hdrs, BadReq, BadVer, BadHdrs, Ok) ->
    ['cond', [['or', [null, Path], [null, Hdrs], ['ws-req-body-framing-p', Hdrs]], BadReq, nil], [['not', [equal, ['get-or', Hdrs, "sec-websocket-version", ""], "13"]], BadVer, nil], [['not', ['and', ['ws-valid-host-p', ['get-or', Hdrs, "host", ""]], ['wire/header-has-token-ci', ['get-or', Hdrs, "upgrade", ""], "websocket"], ['wire/header-has-token-ci', ['get-or', Hdrs, "connection", ""], "upgrade"], ['wire/ws-valid-client-key-p', ['get-or', Hdrs, "sec-websocket-key", ""]]]], BadHdrs, nil], [true, Ok]].

%% The 101 Switching Protocols response wire text carrying the computed accept value.
% @macro
ws_101_wire(Accept) ->
    [cat, "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", Accept, "\r\n\r\n"].

%% The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals).
% @macro
ws_client_req_wire(ReqPath, Host, Port, WsKey) ->
    ['let', [['host-hdr#', ['if', ['and', ['fx>', [len, Host], 0], ['fx>=', ['bytes-find-byte', Host, 0, 58], 0], ['not', ['fx=', [byte, Host, 0], 91]]], [cat, "[", Host, "]"], Host]]], [cat, "GET ", ReqPath, " HTTP/1.1\r\n", "Host: ", 'host-hdr#', ":", [str, Port], "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", WsKey, "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n"]].

%% t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
%% (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
%% (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
% @macro
ws_client_resp_ok_p(Hdrs, ExpectedAccept) ->
    ['and', ['not', [null, Hdrs]], ['not', [has, Hdrs, "transfer-encoding"]], ['not', [has, Hdrs, "content-length"]], ['wire/header-has-token-ci', ['get-or', Hdrs, "upgrade", ""], "websocket"], ['wire/header-has-token-ci', ['get-or', Hdrs, "connection", ""], "upgrade"], ['not', [has, Hdrs, "sec-websocket-protocol"]], ['not', [has, Hdrs, "sec-websocket-extensions"]], ['wire/bytes-ct-eq', ['get-or', Hdrs, "sec-websocket-accept", ""], ExpectedAccept]].

%% Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner.
% local
% !caps: (!io !fs-ro !actors)
% -spec ws_upgrade_impl(integer(), wsopts(), pid() | nil) -> wsconn() | nil.
ws_upgrade_impl(Fd, Opts, Owner) ->
    RdTmo = wsopts_read_timeout_ms(Opts),
    WrTmo = wsopts_write_timeout_ms(Opts),
    case read_http_hdr_block(Fd, "", 16384, RdTmo, 0) of
        {wshdrerr, _, _} -> nil;
        {wshdrok, Block, Rest} -> ws_with_req_head(
            Block,
            path,
            hdrs,
            ws_upgrade_dispatch(
                path,
                hdrs,
                send_upgrade_reject(Fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", WrTmo),
                send_upgrade_reject(
                    Fd,
                    "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n",
                    "Unsupported WebSocket Version",
                    WrTmo
                ),
                send_upgrade_reject(
                    Fd,
                    "HTTP/1.1 400 Bad Request\r\n",
                    "Missing or Invalid WebSocket Headers",
                    WrTmo
                ),
                begin
                    Accept = acr_ws_accept_key(maps:get("sec-websocket-key", hdrs, nil)),
                    Resp = ws_101_wire(Accept),
                    case (not al_truthy(tcp_write_all(Fd, Resp, WrTmo))) of
                        true -> nil;
                        false -> ws_make_conn(Fd, nil, Opts, Rest, path, hdrs, Owner)
                    end
                end
            )
        );
        _ -> nil
    end.

%% Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
%% Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
% !caps: (!io !fs-ro !actors)
% -spec acr_ws_upgrade(integer(), wsopts()) -> wsconn() | nil.
acr_ws_upgrade(Fd, Opts) ->
    ws_upgrade_impl(Fd, Opts, nil).

%% Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase.
% local
% -spec ws_status_101_p(string()) -> boolean().
ws_status_101_p(Line) ->
    Sp1 = bytes_find_byte(Line, 0, 32),
    case (Sp1 =< 0) of
        true -> nil;
        false ->
            Ver = al_sub(Line, 0, Sp1),
            Sp2 = bytes_find_byte(Line, al_wrap((Sp1 + 1)), 32),
            Code = case (Sp2 >= 0) of
                true -> al_sub(Line, al_wrap((Sp1 + 1)), Sp2);
                false -> al_sub(Line, al_wrap((Sp1 + 1)), al_len(Line))
            end,
            case (Ver =:= "HTTP/1.1") of
                true ->
                    case (Code =:= "101") of
                        true ->
                            case (Sp2 < 0) of
                                AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
                                _ ->
                                    http1_lex:all_field_bytes_loop(Line, al_wrap((Sp2 + 1)), al_len(Line))
                            end;
                        false -> nil
                    end;
                false -> nil
            end
    end.

%% Connect as a WebSocket client to host:port at path with custom WsOpts.
%% Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
% !caps: (!io !fs-ro !actors)
% -spec acr_ws_connect_opts(string(), integer(), string(), wsopts()) -> wsconn() | nil.
acr_ws_connect_opts(Host, Port, Path, Opts) ->
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    RdTmo = wsopts_read_timeout_ms(Opts),
    WrTmo = wsopts_write_timeout_ms(Opts),
    case (not (al_truthy(acr_ws_wire:wire_atom_p(Host)) andalso al_truthy(acr_ws_wire:wire_atom_p(ReqPath)))) of
        true -> nil;
        false ->
            Fd = acr_net:acr_tcp_connect_opt(Host, Port, RdTmo),
            case (Fd =:= nil orelse Fd =:= []) of
                true -> nil;
                false ->
                    Nonce16 = acr_ws_rand_bytes(16),
                    WsKey = acr_ws_base64_encode(Nonce16),
                    ExpectedAccept = acr_ws_accept_key(WsKey),
                    Req = ws_client_req_wire(ReqPath, Host, Port, WsKey),
                    case (not al_truthy(tcp_write_all(Fd, Req, WrTmo))) of
                        true ->
                            acr_net:acr_tcp_close(Fd),
                            nil;
                        false ->
                            case read_http_hdr_block(Fd, "", 16384, RdTmo, 0) of
                                {wshdrerr, _, _} -> acr_net:acr_tcp_close(Fd),
                                nil;
                                {wshdrok, Block, Rest} -> ws_with_resp_head(
                                    Block,
                                    hdrs,
                                    case al_truthy(ws_client_resp_ok_p(hdrs, ExpectedAccept)) of
                                        true -> ws_make_conn(Fd, true, Opts, Rest, ReqPath, hdrs, nil);
                                        false ->
                                            acr_net:acr_tcp_close(Fd),
                                            nil
                                    end
                                );
                                _ -> nil
                            end
                    end
            end
    end.

%% Connect as a WebSocket client to host:port at path using default WsOpts.
% !caps: (!io !fs-ro !actors)
% -spec acr_ws_connect(string(), integer(), string()) -> wsconn() | nil.
acr_ws_connect(Host, Port, Path) ->
    acr_ws_connect_opts(Host, Port, Path, acr_ws_default_opts()).

%% Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success.
% !caps: !actors
% -spec acr_ws_send_text(wsconn(), string()) -> boolean().
acr_ws_send_text(Conn, Text) ->
    case (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Text))) of
        true -> nil;
        false -> writer_send_frame(wsconn_writer(Conn), 1, true, Text)
    end.

%% Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success.
% !caps: !actors
% -spec acr_ws_send_binary(wsconn(), string()) -> boolean().
acr_ws_send_binary(Conn, Data) ->
    writer_send_frame(wsconn_writer(Conn), 2, true, Data).

%% Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag).
% !caps: !actors
% -spec acr_ws_send_fragment(wsconn(), integer(), boolean(), string()) -> boolean().
acr_ws_send_fragment(Conn, Opcode, Fin, Payload) ->
    case (not ((Opcode =:= 0) orelse (Opcode =:= 1) orelse (Opcode =:= 2))) of
        true -> nil;
        false -> case ((Opcode =:= 1) andalso
            al_truthy(Fin) andalso
            (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Payload)))) of
            true -> nil;
            false -> writer_send_frame(wsconn_writer(Conn), Opcode, Fin, Payload)
        end
    end.

%% Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success.
% !caps: !actors
% -spec acr_ws_ping(wsconn(), string()) -> boolean().
acr_ws_ping(Conn, Payload) ->
    case (al_len(Payload) > 125) of
        true -> nil;
        false -> writer_send_frame(wsconn_writer(Conn), 9, true, Payload)
    end.

%% Discard reader answers left over from an earlier call; receives are synchronous, so none are current.
% local
% !caps: !actors
% -spec ws_flush_read_answers() -> boolean().
ws_flush_read_answers() ->
    receive
        {wsreadans, _, _} -> ws_flush_read_answers()
    after 0 ->
        true
    end.

%% Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
%% more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
% local
% !caps: !actors
% -spec ws_abandon_reader(pid()) -> boolean().
ws_abandon_reader(Reader) ->
    erlang:monitor(process, Reader),
    acr_supervisor:exit_actor(Reader, kill),
    receive
        [down, P, _] when (P =:= Reader) -> true
    after 1000 ->
        nil
    end,
    ws_flush_read_answers().

%% Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs.
% local
% !caps: !actors
% -spec ws_await_read_inf(pid(), integer()) -> wsmessage() | nil.
ws_await_read_inf(Reader, SliceMs) ->
    Got = receive
        {wsreadans, From, Msg} when (From =:= Reader) -> al_cons(true, Msg)
    after SliceMs ->
        [nil]
    end,
    case al_truthy(al_car(Got)) of
        true -> al_cdr(Got);
        false -> case al_truthy(a___acr_rt_pid_alive(Reader)) of
            true -> ws_await_read_inf(
                Reader,
                case (SliceMs < 500) of
                    true -> al_wrap((SliceMs * 2));
                    false -> 1000
                end
            );
            false -> receive
                {wsreadans, From_1, Msg_1} when (From_1 =:= Reader) -> Msg_1
            after 0 ->
                nil
            end
        end
    end.

%% Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss.
% local
% !caps: !actors
% -spec ws_await_read_bounded(pid(), integer(), integer()) -> wsmessage() | nil.
ws_await_read_bounded(Reader, SliceMs, RemMs) ->
    case (RemMs =< 0) of
        true ->
            ws_abandon_reader(Reader),
            nil;
        false ->
            W = case (RemMs < SliceMs) of
                true -> RemMs;
                false -> SliceMs
            end,
            Got = receive
                {wsreadans, From, Msg} when (From =:= Reader) -> al_cons(true, Msg)
            after W ->
                [nil]
            end,
            case al_truthy(al_car(Got)) of
                true -> al_cdr(Got);
                false -> case (al_wrap((RemMs - W)) =< 0) of
                    true -> ws_abandon_reader(Reader),
                    nil;
                    false -> case al_truthy(a___acr_rt_pid_alive(Reader)) of
                        true -> ws_await_read_bounded(
                            Reader,
                            case (SliceMs < 500) of
                                true -> al_wrap((SliceMs * 2));
                                false -> 1000
                            end,
                            al_wrap((RemMs - W))
                        );
                        false -> receive
                            {wsreadans, From_1, Msg_1} when (From_1 =:= Reader) -> Msg_1
                        after 0 ->
                            nil
                        end
                    end
                end
            end
    end.

%% Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
%% Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
%% other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
% !caps: !actors
% -spec acr_ws_recv_timeout(wsconn(), integer()) -> wsmessage() | nil.
acr_ws_recv_timeout(Conn, TimeoutMs) ->
    Me = self(),
    Reader = wsconn_reader(Conn),
    ws_flush_read_answers(),
    case (not al_truthy(a___acr_rt_pid_alive(Reader))) of
        true -> nil;
        false ->
            (Reader ! {wsreadmsg, Me, TimeoutMs}),
            case ((TimeoutMs < 0) orelse (TimeoutMs > 1000000000000)) of
                true -> ws_await_read_inf(Reader, 50);
                false -> ws_await_read_bounded(Reader, 50, al_wrap((TimeoutMs + 5000)))
            end
    end.

%% Receive the next WebSocket message using the connection's configured read timeout.
% !caps: !actors
% -spec acr_ws_recv(wsconn()) -> wsmessage() | nil.
acr_ws_recv(Conn) ->
    acr_ws_recv_timeout(Conn, wsconn_timeout_ms(Conn)).

%% Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
%% which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
% local
% !caps: !actors
% -spec ws_force_teardown(wsconn()) -> boolean().
ws_force_teardown(Conn) ->
    Me = self(),
    Writer = wsconn_writer(Conn),
    Reader = wsconn_reader(Conn),
    acr_supervisor:exit_actor(Reader, kill),
    (Writer ! {wswriterstop, Me}),
    receive
        [down, P, _] when (P =:= Reader) -> true
    after 1000 ->
        nil
    end,
    ws_flush_read_answers().

%% Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
%% stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
%% when the writer could not finish within 5 s (the connection is then torn down forcibly).
% !caps: !actors
% -spec acr_ws_close(wsconn(), integer(), string()) -> boolean().
acr_ws_close(Conn, Code, Reason) ->
    case ((not al_truthy(acr_ws_wire:ws_valid_utf8_p(Reason))) orelse
        ((Code =< 0) andalso (al_len(Reason) > 0)) orelse
        ((Code > 0) andalso (not al_truthy(acr_ws_wire:ws_valid_close_code_p(Code))))) of
        true -> nil;
        false ->
            Me = self(),
            Writer = wsconn_writer(Conn),
            Reader = wsconn_reader(Conn),
            ws_flush_read_answers(),
            ws_flush_write_acks(),
            erlang:monitor(process, Writer),
            erlang:monitor(process, Reader),
            (Writer ! {wswriteclose, Me, Code, Reason, nil}),
            WState = receive
                {wswriteack, From, _, Already} when (From =:= Writer) -> case al_truthy(Already) of
                    true -> already;
                    false -> sent
                end;
                [down, P, _] when (P =:= Writer) -> dead
            after 5000 ->
                timeout
            end,
            case (WState =:= dead) of
                true -> receive
                    [down, P_1, _] when (P_1 =:= Reader) -> true
                after 50 ->
                    true
                end,
                true;
                false -> case (WState =:= timeout) of
                    true -> ws_force_teardown(Conn),
                    nil;
                    false -> case (WState =:= sent) of
                        true -> (Reader ! {wsreaderdrainclose, Me, 500});
                        false -> (Reader ! {wsreaderstop, Me})
                    end,
                    begin
                        Answered = receive
                            {wsreadans, From_1, _} when (From_1 =:= Reader) -> true;
                            [down, P_2, _] when (P_2 =:= Reader) -> true
                        after 1500 ->
                            nil
                        end,
                        case al_truthy(Answered) of
                            true -> nil;
                            false -> acr_supervisor:exit_actor(Reader, kill)
                        end
                    end,
                    (Writer ! {wswriterstop, Me}),
                    receive
                        {wswriteack, From_2, _, _} when (From_2 =:= Writer) -> true;
                        [down, P_3, _] when (P_3 =:= Writer) -> true
                    after 2000 ->
                        nil
                    end,
                    receive
                        [down, P_4, _] when (P_4 =:= Writer) -> true
                    after 200 ->
                        nil
                    end,
                    receive
                        [down, P_5, _] when (P_5 =:= Reader) -> true
                    after 200 ->
                        nil
                    end,
                    ws_flush_read_answers(),
                    true
                end
            end
    end.

%% Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec ws_conn_actor(integer(), fun((wsconn()) -> R), wsopts(), pid()) -> atom().
ws_conn_actor(Cfd, Handler, Opts, Reaper) ->
    Conn = ws_upgrade_impl(Cfd, Opts, self()),
    case (Conn =:= nil orelse Conn =:= []) of
        true ->
            acr_net:acr_tcp_close(Cfd),
            (Reaper ! {wsreaperclosed, self()}),
            'bad-upgrade';
        false ->
            (Reaper ! {wsreapertrack, self(), wsconn_writer(Conn), wsconn_reader(Conn)}),
            Handler(Conn),
            acr_ws_close(Conn, 1000, ""),
            (Reaper ! {wsreaperclosed, self()}),
            ok
    end.

%% Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes.
% local
% !caps: (!io !actors)
% -spec ws_reaper_cleanup(wsconntrack()) -> boolean().
ws_reaper_cleanup(Tr) ->
    W = wsconntrack_writer(Tr),
    R = wsconntrack_reader(Tr),
    acr_net:acr_tcp_close(wsconntrack_cfd(Tr)),
    case (not (R =:= nil orelse R =:= [])) of
        true -> acr_supervisor:exit_actor(R, kill);
        false -> nil
    end,
    case (not (W =:= nil orelse W =:= [])) of
        true -> acr_supervisor:exit_actor(W, kill);
        false -> nil
    end,
    true.

%% Close every active connection socket, monitor helper actors, kill all active actors, and return the
%% grouped set of handles still owing a 'down notice.
% local
% !caps: (!io !actors)
% -spec ws_reaper_kill_all(#{pid() => wsconntrack()}, list(pid()), wspendingdowns()) -> wspendingdowns().
ws_reaper_kill_all(Active, Pids, Pending) ->
    case (Pids =:= nil orelse Pids =:= []) of
        true -> Pending;
        false ->
            Cpid = al_car(Pids),
            Tr = maps:get(Cpid, Active, nil),
            W = wsconntrack_writer(Tr),
            R = wsconntrack_reader(Tr),
            P1 = make_wspendingdowns(
                al_put(wspendingdowns_conns(Pending), Cpid, true),
                wspendingdowns_writers(Pending),
                wspendingdowns_readers(Pending)
            ),
            P2 = case (not (R =:= nil orelse R =:= [])) of
                true ->
                    erlang:monitor(process, R),
                    make_wspendingdowns(
                        wspendingdowns_conns(P1),
                        wspendingdowns_writers(P1),
                        al_put(wspendingdowns_readers(P1), R, true)
                    );
                false -> P1
            end,
            P3 = case (not (W =:= nil orelse W =:= [])) of
                true ->
                    erlang:monitor(process, W),
                    make_wspendingdowns(
                        wspendingdowns_conns(P2),
                        al_put(wspendingdowns_writers(P2), W, true),
                        wspendingdowns_readers(P2)
                    );
                false -> P2
            end,
            acr_net:acr_tcp_close(wsconntrack_cfd(Tr)),
            acr_supervisor:exit_actor(Cpid, kill),
            case (not (R =:= nil orelse R =:= [])) of
                true -> acr_supervisor:exit_actor(R, kill);
                false -> nil
            end,
            case (not (W =:= nil orelse W =:= [])) of
                true -> acr_supervisor:exit_actor(W, kill);
                false -> nil
            end,
            ws_reaper_kill_all(Active, al_cdr(Pids), P3)
    end.

%% Count of killed actors still owing a 'down notice across all three protocol maps.
% local
% -spec ws_pending_downs_count(wspendingdowns()) -> integer().
ws_pending_downs_count(Pending) ->
    al_wrap((al_len(wspendingdowns_conns(Pending)) + al_wrap((al_len(wspendingdowns_writers(Pending)) + al_len(wspendingdowns_readers(Pending)))))).

%% Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals.
% local
% !caps: (!io !actors)
% -spec ws_reaper_await_downs(wspendingdowns(), integer()) -> boolean().
ws_reaper_await_downs(Pending, DeadlineNs) ->
    case (ws_pending_downs_count(Pending) =:= 0) of
        true -> true;
        false ->
            RemMs = al_div((DeadlineNs - sys_time_ns()), 1000000),
            case (RemMs =< 0) of
                true -> nil;
                false ->
                    receive
                        [down, P, _] -> ws_reaper_await_downs(
                            case is_pid(P) of
                                true ->
                                    Cm = wspendingdowns_conns(Pending),
                                    Wm = wspendingdowns_writers(Pending),
                                    Rm = wspendingdowns_readers(Pending),
                                    make_wspendingdowns(
                                        case maps:is_key(P, Cm) of
                                            true -> maps:remove(P, Cm);
                                            false -> Cm
                                        end,
                                        case maps:is_key(P, Wm) of
                                            true -> maps:remove(P, Wm);
                                            false -> Wm
                                        end,
                                        case maps:is_key(P, Rm) of
                                            true -> maps:remove(P, Rm);
                                            false -> Rm
                                        end
                                    );
                                false -> Pending
                            end,
                            DeadlineNs
                        );
                        {wsreapertrack, _, Writer, Reader} -> erlang:monitor(process, Reader),
                        erlang:monitor(process, Writer),
                        acr_supervisor:exit_actor(Reader, kill),
                        acr_supervisor:exit_actor(Writer, kill),
                        ws_reaper_await_downs(
                            make_wspendingdowns(
                                wspendingdowns_conns(Pending),
                                al_put(wspendingdowns_writers(Pending), Writer, true),
                                al_put(wspendingdowns_readers(Pending), Reader, true)
                            ),
                            DeadlineNs
                        );
                        {wsreaperaccept, Cfd} -> acr_net:acr_tcp_close(Cfd),
                        ws_reaper_await_downs(Pending, DeadlineNs)
                    after RemMs ->
                        nil
                    end
            end
    end.

%% Connection spawner & crash-cleanup reaper for supervised WebSocket servers.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec ws_reaper_loop(fun((wsconn()) -> R), wsopts(), pid(), #{pid() => wsconntrack()}) -> atom().
ws_reaper_loop(Handler, Opts, ReaperSelf, Active) ->
    receive
        [down, Cpid, Reason] -> case (is_pid(Cpid) andalso maps:is_key(Cpid, Active)) of
            true ->
                case (not (Reason =:= normal)) of
                    true -> ws_reaper_cleanup(maps:get(Cpid, Active, nil));
                    false -> nil
                end,
                ws_reaper_loop(Handler, Opts, ReaperSelf, maps:remove(Cpid, Active));
            false -> ws_reaper_loop(Handler, Opts, ReaperSelf, Active)
        end;
        {wsreaperaccept, Cfd} -> Cpid_1 = spawn(fun() -> al_apply(fun() -> ws_conn_actor(Cfd, Handler, Opts, ReaperSelf) end, nil) end),
        erlang:monitor(process, Cpid_1),
        ws_reaper_loop(Handler, Opts, ReaperSelf, al_put(Active, Cpid_1, make_wsconntrack(Cfd, nil, nil)));
        {wsreapertrack, Cpid_2, Writer, Reader} -> case maps:is_key(Cpid_2, Active) of
            true ->
                Tr = maps:get(Cpid_2, Active, nil),
                ws_reaper_loop(
                    Handler,
                    Opts,
                    ReaperSelf,
                    al_put(Active, Cpid_2, make_wsconntrack(wsconntrack_cfd(Tr), Writer, Reader))
                );
            false -> ws_reaper_loop(Handler, Opts, ReaperSelf, Active)
        end;
        {wsreaperclosed, Cpid_3} -> ws_reaper_loop(
            Handler,
            Opts,
            ReaperSelf,
            case maps:is_key(Cpid_3, Active) of
                true -> maps:remove(Cpid_3, Active);
                false -> Active
            end
        );
        {wsreaperstop, ReplyTo} -> begin
            Pending = ws_reaper_kill_all(Active, maps:keys(Active), make_wspendingdowns(#{}, #{}, #{})),
            ws_reaper_await_downs(Pending, (sys_time_ns() + 2000000000))
        end,
        (ReplyTo ! {wsreaperstopped, ReaperSelf}),
        stopped;
        _ -> ws_reaper_loop(Handler, Opts, ReaperSelf, Active)
    end.

%% Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper.
% local
% !caps: (!io !actors)
% -spec ws_accept_loop(integer(), pid(), integer()) -> atom().
ws_accept_loop(Lfd, Reaper, PollMs) ->
    Cfd = acr_net:acr_tcp_accept_opt(Lfd, PollMs),
    case (not (Cfd =:= nil orelse Cfd =:= [])) of
        true -> (Reaper ! {wsreaperaccept, Cfd});
        false -> nil
    end,
    ws_accept_loop(Lfd, Reaper, PollMs).

%% Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
%% Return the server handle, or nil if the port cannot be bound.
% @macro
ws_serve_listener(Port, Opts, Child, ReaperExpr) ->
    ['let', [[lp, ['net/acr-tcp-listen-opt', Port]]], ['if', [null, lp], nil, ['let*', [[lfd, [car, lp]], ['bound-port', [cdr, lp]], ['poll-ms', ['wsopts-accept-poll-ms', Opts]], [reaper, ReaperExpr], [specs, [list, ['sup/acr-child-spec', Child, [lambda, nil, ['ws-accept-loop', lfd, reaper, 'poll-ms']]]]], [['sup-pid', [pid, 'sup/supctl']], ['sup/start-supervisor-typed-opts', [quote, 'one-for-one'], specs, 100, 60]], ['_ready', ['recv-match', [[list, [quote, 'sup-ready'], p, '_'], ':when', [equal, p, 'sup-pid'], [quote, ok]], [[':after', 5000], [quote, timeout]]]]], ['make-wsserver', lfd, 'bound-port', 'sup-pid', reaper]]]].

%% Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_ws_serve_opts(integer(), fun((wsconn()) -> R), wsopts()) -> wsserver() | nil.
acr_ws_serve_opts(Port, Handler, Opts) ->
    ws_serve_listener(
        Port,
        Opts,
        'ws-listener',
        spawn(fun() -> al_apply(fun() -> ws_reaper_loop(Handler, Opts, self(), #{}) end, nil) end)
    ).

%% Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_ws_serve(integer(), fun((wsconn()) -> R)) -> wsserver() | nil.
acr_ws_serve(Port, Handler) ->
    acr_ws_serve_opts(Port, Handler, acr_ws_default_opts()).

%% Return the bound TCP port number of a running WebSocket server.
% -spec acr_ws_port(wsserver()) -> integer().
acr_ws_port(Srv) ->
    wsserver_port(Srv).

%% Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper.
% !caps: (!io !actors)
% -spec acr_ws_stop(wsserver()) -> boolean().
acr_ws_stop(Srv) ->
    SupPid = wsserver_sup(Srv),
    Lfd = wsserver_lfd(Srv),
    Reaper = wsserver_reaper(Srv),
    Me = self(),
    (SupPid ! [stop | [Me]]),
    acr_net:acr_tcp_close(Lfd),
    receive
        ['sup-stopped', P] when (P =:= SupPid) -> ok
    after 5000 ->
        timeout
    end,
    (Reaper ! {wsreaperstop, Me}),
    receive
        {wsreaperstopped, P_1} when (P_1 =:= Reaper) -> ok
    after 5000 ->
        timeout
    end,
    true.

make_wssrd(Buf, Off, Pend, PendLen, Need, FragOp, FragLen, FragParts, FragCount, Eof, Closed, PongOut, PongPend) -> #wssrd{buf = Buf, off = Off, pend = Pend, pend_len = PendLen, need = Need, frag_op = FragOp, frag_len = FragLen, frag_parts = FragParts, frag_count = FragCount, eof = Eof, closed = Closed, pong_out = PongOut, pong_pend = PongPend}.
wssrd_p(X) -> is_record(X, wssrd).
wssrd_buf(#wssrd{buf = Val}) -> Val.
wssrd_with_buf(Rec, Val) -> Rec#wssrd{buf = Val}.
wssrd_off(#wssrd{off = Val}) -> Val.
wssrd_with_off(Rec, Val) -> Rec#wssrd{off = Val}.
wssrd_pend(#wssrd{pend = Val}) -> Val.
wssrd_with_pend(Rec, Val) -> Rec#wssrd{pend = Val}.
wssrd_pend_len(#wssrd{pend_len = Val}) -> Val.
wssrd_with_pend_len(Rec, Val) -> Rec#wssrd{pend_len = Val}.
wssrd_need(#wssrd{need = Val}) -> Val.
wssrd_with_need(Rec, Val) -> Rec#wssrd{need = Val}.
wssrd_frag_op(#wssrd{frag_op = Val}) -> Val.
wssrd_with_frag_op(Rec, Val) -> Rec#wssrd{frag_op = Val}.
wssrd_frag_len(#wssrd{frag_len = Val}) -> Val.
wssrd_with_frag_len(Rec, Val) -> Rec#wssrd{frag_len = Val}.
wssrd_frag_parts(#wssrd{frag_parts = Val}) -> Val.
wssrd_with_frag_parts(Rec, Val) -> Rec#wssrd{frag_parts = Val}.
wssrd_frag_count(#wssrd{frag_count = Val}) -> Val.
wssrd_with_frag_count(Rec, Val) -> Rec#wssrd{frag_count = Val}.
wssrd_eof(#wssrd{eof = Val}) -> Val.
wssrd_with_eof(Rec, Val) -> Rec#wssrd{eof = Val}.
wssrd_closed(#wssrd{closed = Val}) -> Val.
wssrd_with_closed(Rec, Val) -> Rec#wssrd{closed = Val}.
wssrd_pong_out(#wssrd{pong_out = Val}) -> Val.
wssrd_with_pong_out(Rec, Val) -> Rec#wssrd{pong_out = Val}.
wssrd_pong_pend(#wssrd{pong_pend = Val}) -> Val.
wssrd_with_pong_pend(Rec, Val) -> Rec#wssrd{pong_pend = Val}.

make_wssrdout(St, Msg) -> #wssrdout{st = St, msg = Msg}.
wssrdout_p(X) -> is_record(X, wssrdout).
wssrdout_st(#wssrdout{st = Val}) -> Val.
wssrdout_with_st(Rec, Val) -> Rec#wssrdout{st = Val}.
wssrdout_msg(#wssrdout{msg = Val}) -> Val.
wssrdout_with_msg(Rec, Val) -> Rec#wssrdout{msg = Val}.

%% Extract the underlying TCP socket descriptor from a TLSConnection.
% local
% -spec wss_tls_fd(acr_tls:tlsconnection()) -> integer().
wss_tls_fd(Conn) ->
    case Conn of
        _ -> f;
        _ -> nil
    end.

%% Write complete plaintext data through TLS, returning the updated connection or nil (socket closed).
% local
% !caps: !io
% -spec wss_tls_write_all(acr_tls:tlsconnection(), string()) -> acr_tls:tlsconnection() | nil.
wss_tls_write_all(Conn, Data) ->
    acr_tls:acr_tls_write(Conn, Data).

%% Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired).
% local
% !caps: !io
% -spec wss_ms_left(integer()) -> integer().
wss_ms_left(DeadlineNs) ->
    Left = al_wrap((DeadlineNs - sys_time_ns())),
    case (Left =< 0) of
        true -> 0;
        false -> al_wrap((al_wrap(al_div(Left, 1000000)) + 1))
    end.

%% Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout.
% local
% !caps: !io
% -spec wss_deadline(integer()) -> integer().
wss_deadline(TimeoutMs) ->
    case (TimeoutMs < 0) of
        true -> -1;
        false ->
            Now = sys_time_ns(),
            MaxMs = al_wrap(al_div(al_wrap((1152921504606846975 - Now)), 1000000)),
            case (TimeoutMs > MaxMs) of
                true -> -1;
                false -> al_wrap((Now + al_wrap((TimeoutMs * 1000000))))
            end
    end.

%% Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
% local
% -spec wss_tls_hdr_split(acr_tls:tlsconnection(), string(), integer(), integer()) -> wsstlshdr().
wss_tls_hdr_split(Conn, Full, Idx, MaxBytes) ->
    case (Idx > MaxBytes) of
        true -> {wsstlshdrerr, Conn, 'too-large', "header too large"};
        false ->
            After = al_wrap((Idx + 4)),
            Flen = al_len(Full),
            {wsstlshdrok, Conn, al_sub(Full, 0, Idx), case (After =:= Flen) of
    true -> "";
    false -> al_sub(Full, After, Flen)
end}
    end.

%% O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
%% for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
% local
% !caps: !io
% -spec wss_tls_hdr_gather(acr_tls:tlsconnection(), list(string()), integer(), string(), integer(), integer(), integer()) -> wsstlshdr().
wss_tls_hdr_gather(Conn, Parts, Total, Tail, MaxBytes, DeadlineNs, EmptyBudget) ->
    case (Total >= al_wrap((MaxBytes + 4))) of
        true -> {wsstlshdrerr, Conn, 'too-large', "header too large"};
        false ->
            Ms = ws_hdr_ms_left(DeadlineNs),
            case (Ms =:= 0) of
                true -> {wsstlshdrerr, Conn, timeout, "header read timeout"};
                false ->
                    Rd = acr_tls:acr_tls_read(Conn, Ms),
                    case (Rd =:= nil orelse Rd =:= []) of
                        true -> {wsstlshdrerr, Conn, eof, "tls read failed"};
                        false -> case (not is_list(al_cdr(Rd))) of
                            true -> {wsstlshdrerr, al_car(Rd), eof, "unexpected eof in headers"};
                            false -> case (al_len(al_cdr(Rd)) =:= 0) of
                                true -> case (EmptyBudget =< 0) of
                                    true -> {wsstlshdrerr, al_car(Rd), eof, "empty record flood"};
                                    false -> wss_tls_hdr_gather(al_car(Rd), Parts, Total, Tail, MaxBytes, DeadlineNs, al_wrap((EmptyBudget - 1)))
                                end;
                                false -> Data = al_cdr(Rd),
                                Probe = case (al_len(Tail) =:= 0) of
                                    true -> Data;
                                    false -> (Tail ++ Data)
                                end,
                                K = string_find(Probe, "\r\n\r\n", 0),
                                NextParts = al_cons(Data, Parts),
                                NextTotal = al_wrap((Total + al_len(Data))),
                                case (K >= 0) of
                                    true ->
                                        wss_tls_hdr_split(
                                            al_car(Rd),
                                            ws_join_chunks(NextParts),
                                            al_wrap((al_wrap((Total - al_len(Tail))) + K)),
                                            MaxBytes
                                        );
                                    false -> wss_tls_hdr_gather(al_car(Rd), NextParts, NextTotal, ws_tail(Probe, 3), MaxBytes, DeadlineNs, 32)
                                end
                            end
                        end
                    end
            end
    end.

%% Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
%% A nil TLS read is terminal, so every error returns the latest state for the caller to close.
% local
% !caps: !io
% -spec wss_tls_read_http_hdr(acr_tls:tlsconnection(), string(), integer(), integer(), integer(), integer()) -> wsstlshdr().
wss_tls_read_http_hdr(Conn, Buf, MaxBytes, DeadlineNs, ScanFrom, EmptyBudget) ->
    Blen = al_len(Buf),
    Idx = case (Blen =:= 0) of
        true -> -1;
        false -> string_find(Buf, "\r\n\r\n", ScanFrom)
    end,
    case (Idx >= 0) of
        true -> wss_tls_hdr_split(Conn, Buf, Idx, MaxBytes);
        false -> case (Blen >= al_wrap((MaxBytes + 4))) of
            true -> {wsstlshdrerr, Conn, 'too-large', "header too large"};
            false -> wss_tls_hdr_gather(
                Conn,
                case (Blen =:= 0) of
                    true -> nil;
                    false -> [Buf]
                end,
                Blen,
                ws_tail(Buf, 3),
                MaxBytes,
                DeadlineNs,
                EmptyBudget
            )
        end
    end.

%% Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
%% Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
% local
% -spec wss_parse_body(string(), integer(), integer(), boolean(), integer(), boolean(), integer(), integer()) -> wssparse().
wss_parse_body(Buf, Off, N, Fin, Opcode, Masked, Hlen, Plen) ->
    Hdr = al_wrap((Hlen + case al_truthy(Masked) of
    true -> 4;
    false -> 0
end)),
    FxMax = 1152921504606846975,
    case ((N < Hdr) orelse (Plen > al_wrap((N - Hdr)))) of
        true ->
            {wssparseneed, case (Plen > al_wrap((FxMax - Hdr))) of
    true -> FxMax;
    false -> al_wrap((Hdr + Plen))
end};
        false ->
            Pstart = al_wrap((Off + Hdr)),
            {wssparseframe, Fin, Opcode, case al_truthy(Masked) of
    true -> acr_ws_wire:ws_unmask(Buf, Pstart, Plen, al_wrap((Off + Hlen)));
    false -> al_sub(Buf, Pstart, al_wrap((Pstart + Plen)))
end, al_wrap((Hdr + Plen))}
    end.

%% Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
%% mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
% local
% -spec wss_parse_frame(string(), integer(), boolean(), integer()) -> wssparse().
wss_parse_frame(Buf, Off, IsClient, MaxFrameBytes) ->
    N = al_wrap((al_len(Buf) - Off)),
    case (N < 2) of
        true -> {wssparseneed, 2};
        false ->
            B0 = al_at(Buf, Off),
            B1 = al_at(Buf, al_wrap((Off + 1))),
            Fin = (not ((B0 band 128) =:= 0)),
            Rsv = (B0 band 112),
            Opcode = (B0 band 15),
            Masked = (not ((B1 band 128) =:= 0)),
            Len7 = (B1 band 127),
            IsCtrl = (Opcode >= 8),
            Hlen = case (Len7 =:= 126) of
                true -> 4;
                false -> case (Len7 =:= 127) of
                    true -> 10;
                    false -> 2
                end
            end,
            case (not (Rsv =:= 0)) of
                true -> {wssparseerr, 1002, "non-zero RSV bits"};
                false -> case (not al_truthy(acr_ws_wire:ws_valid_opcode_p(Opcode))) of
                    true -> {wssparseerr, 1002, "unsupported opcode"};
                    false -> case (al_truthy(IsCtrl) andalso (not al_truthy(Fin))) of
                        true -> {wssparseerr, 1002, "fragmented control frame"};
                        false -> case (al_truthy(IsCtrl) andalso (Len7 > 125)) of
                            true -> {wssparseerr, 1002, "control frame payload > 125"};
                            false -> case ((not al_truthy(IsClient)) andalso (not al_truthy(Masked))) of
                                true -> {wssparseerr, 1002, "unmasked client frame"};
                                false -> case (al_truthy(IsClient) andalso al_truthy(Masked)) of
                                    true -> {wssparseerr, 1002, "masked server frame"};
                                    false -> case (Len7 =< 125) of
                                        true -> case (Len7 > MaxFrameBytes) of
                                            true -> {wssparseerr, 1009, "frame exceeds max-frame-bytes"};
                                            false -> wss_parse_body(Buf, Off, N, Fin, Opcode, Masked, 2, Len7)
                                        end;
                                        false -> case (N < Hlen) of
                                            true -> {wssparseneed, Hlen};
                                            false -> case (Len7 =:= 126) of
                                                true -> Plen = acr_ws_wire:u16_be_at(Buf, al_wrap((Off + 2))),
                                                case (Plen < 126) of
                                                    true -> {wssparseerr, 1002, "non-minimal 16-bit payload length"};
                                                    false -> case (Plen > MaxFrameBytes) of
                                                        true -> {wssparseerr, 1009, "frame exceeds max-frame-bytes"};
                                                        false -> wss_parse_body(Buf, Off, N, Fin, Opcode, Masked, 4, Plen)
                                                    end
                                                end;
                                                false -> Hi = acr_ws_wire:u32_be_at(Buf, al_wrap((Off + 2))),
                                                Lo = acr_ws_wire:u32_be_at(Buf, al_wrap((Off + 6))),
                                                MaxHi = (MaxFrameBytes bsr 32),
                                                MaxLo = (MaxFrameBytes band 4294967295),
                                                case (not ((Hi band 2147483648) =:= 0)) of
                                                    true -> {wssparseerr, 1002, "64-bit payload length has MSB set"};
                                                    false -> case ((Hi =:= 0) andalso (Lo < 65536)) of
                                                        true -> {wssparseerr, 1002, "non-minimal 64-bit payload length"};
                                                        false -> case ((Hi > MaxHi) orelse ((Hi =:= MaxHi) andalso (Lo > MaxLo))) of
                                                            true -> {wssparseerr, 1009, "frame exceeds max-frame-bytes"};
                                                            false -> wss_parse_body(Buf, Off, N, Fin, Opcode, Masked, 10, (al_wrap((Hi bsl 32)) bor Lo))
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
            end
    end.

%% Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://.
% local
% -spec wss_max_fragments() -> integer().
wss_max_fragments() ->
    65536.

%% Plaintext chunks the pump may forward before it must wait for reader credit.
% local
% -spec wss_pump_window() -> integer().
wss_pump_window() ->
    16.

%% Fresh reader state holding the plaintext left over from the HTTP upgrade.
% local
% -spec wss_rd_init(string()) -> wssrd().
wss_rd_init(Leftover) ->
    make_wssrd(Leftover, 0, nil, 0, 2, 0, 0, nil, 0, nil, nil, nil, nil).

%% Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
%% read from st through its accessor, in declaration order.
% @macro
wssrd_copy(St, Kvs) ->
    Defaults = [
        al_cons(buf, ['wssrd-buf', St]),
        al_cons(off, ['wssrd-off', St]),
        al_cons(pend, ['wssrd-pend', St]),
        al_cons('pend-len', ['wssrd-pend-len', St]),
        al_cons(need, ['wssrd-need', St]),
        al_cons('frag-op', ['wssrd-frag-op', St]),
        al_cons('frag-len', ['wssrd-frag-len', St]),
        al_cons('frag-parts', ['wssrd-frag-parts', St]),
        al_cons('frag-count', ['wssrd-frag-count', St]),
        al_cons(eof, ['wssrd-eof', St]),
        al_cons(closed, ['wssrd-closed', St]),
        al_cons('pong-out', ['wssrd-pong-out', St]),
        al_cons('pong-pend', ['wssrd-pong-pend', St])
    ],
    Find = fun(Self, K, Xs) -> case (Xs =:= nil orelse Xs =:= []) of
            true -> nil;
            false ->
                case (al_car(Xs) =:= K) of
                    true -> Xs;
                    false -> Self(Self, K, al_cdr(al_cdr(Xs)))
                end
        end end,
    Fill = fun(Self_1, Fields) -> case (Fields =:= nil orelse Fields =:= []) of
            true -> nil;
            false ->
                Field = al_car(Fields),
                Hit = Find(Find, al_car(Field), Kvs),
                al_cons(case (Hit =:= nil orelse Hit =:= []) of
    true -> al_cdr(Field);
    false -> al_car(al_cdr(Hit))
end, Self_1(Self_1, al_cdr(Fields)))
        end end,
    (['make-wssrd'] ++ Fill(Fill, Defaults)).

%% Copy a reader state with new buffer position, need, and fragment state.
% local
% -spec wss_rd_with(wssrd(), string(), integer(), integer(), integer(), integer(), list(string()), integer()) -> wssrd().
wss_rd_with(St, Buf, Off, Need, FragOp, FragLen, FragParts, FragCount) ->
    wssrd_copy(
        St,
        [Buf, Buf, Off, Off, Need, Need, FragOp, FragOp, FragLen, FragLen, FragParts, FragParts, FragCount, FragCount]
    ).

%% Terminal reader state: every buffer released and further reads answered with nil.
% local
% -spec wss_rd_closed(wssrd()) -> wssrd().
wss_rd_closed(St) ->
    make_wssrd("", 0, nil, 0, 2, 0, 0, nil, 0, true, true, nil, nil).

%% Join pending chunks onto the unread tail of buf in one copy.
% local
% -spec wss_rd_compact(wssrd()) -> wssrd().
wss_rd_compact(St) ->
    Buf = wssrd_buf(St),
    Tail = al_sub(Buf, wssrd_off(St), al_len(Buf)),
    wssrd_copy(
        St,
        [Buf, bytes_concat(al_cons(Tail, lists:reverse(wssrd_pend(St)))), off, 0, pend, nil, 'pend-len', 0]
    ).

%% Queue one plaintext chunk from the pump without copying the buffer.
% local
% -spec wss_rd_add_chunk(wssrd(), string()) -> wssrd().
wss_rd_add_chunk(St, Chunk) ->
    wssrd_copy(
        St,
        [pend, al_cons(Chunk, wssrd_pend(St)), 'pend-len', al_wrap((wssrd_pend_len(St) + al_len(Chunk)))]
    ).

%% Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error).
% local
% -spec wss_rd_set_eof(wssrd()) -> wssrd().
wss_rd_set_eof(St) ->
    wssrd_copy(St, [eof, true]).

%% Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload).
% local
% -spec wss_rd_pong(wssrd(), boolean(), string() | nil) -> wssrd().
wss_rd_pong(St, Out, Pending) ->
    wssrd_copy(St, ['pong-out', Out, 'pong-pend', Pending]).

%% Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
%% stretch a receive past its deadline; the acknowledgement comes back to this reader.
% local
% !caps: !actors
% -spec wss_post_frame(pid(), integer(), string()) -> boolean().
wss_post_frame(Writer, Opcode, Payload) ->
    Me = self(),
    (Writer ! {wswriteframe, Me, Opcode, true, Payload}).

%% Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
%% latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
%% records on the writer or acknowledgements on this reader.
% local
% !caps: !actors
% -spec wss_rd_queue_pong(wssrd(), pid(), string()) -> wssrd().
wss_rd_queue_pong(St, Writer, Payload) ->
    case al_truthy(wssrd_pong_out(St)) of
        true -> wss_rd_pong(St, true, Payload);
        false ->
            wss_post_frame(Writer, 10, Payload),
            wss_rd_pong(St, true, nil)
    end.

%% A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
%% or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
% local
% !caps: !actors
% -spec wss_rd_pong_acked(wssrd(), pid()) -> wssrd().
wss_rd_pong_acked(St, Writer) ->
    Pending = wssrd_pong_pend(St),
    case al_truthy(wssrd_closed(St)) of
        true -> St;
        false -> case (Pending =:= nil orelse Pending =:= []) of
            true -> wss_rd_pong(St, nil, nil);
            false -> wss_post_frame(Writer, 10, Pending),
            wss_rd_pong(St, true, nil)
        end
    end.

%% Queue a Close frame (at most once per connection) on the writer, optionally closing the transport.
% local
% !caps: !actors
% -spec wss_post_close(pid(), integer(), string(), boolean()) -> boolean().
wss_post_close(Writer, Code, Reason, Shutdown) ->
    Me = self(),
    (Writer ! {wswriteclose, Me, Code, Reason, Shutdown}).

%% Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message.
% local
% !caps: !actors
% -spec wss_rd_fail(pid(), integer(), string()) -> wssrdout().
wss_rd_fail(Writer, Code, Detail) ->
    wss_post_close(Writer, Code, Detail, nil),
    make_wssrdout(wss_rd_closed(wss_rd_init("")), make_wsmessage(error, Detail, Code)).

%% Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish.
% local
% !caps: !actors
% -spec wss_rd_close_frame(pid(), string()) -> wssrdout().
wss_rd_close_frame(Writer, Payload) ->
    Plen = al_len(Payload),
    Done = wss_rd_closed(wss_rd_init("")),
    case (Plen =:= 0) of
        true -> wss_post_close(Writer, 0, "", nil),
        make_wssrdout(Done, make_wsmessage(close, "", 1005));
        false -> case (Plen =:= 1) of
            true -> wss_rd_fail(Writer, 1002, "invalid close payload length");
            false -> Code = acr_ws_wire:u16_be_at(Payload, 0),
            Reason = case (Plen > 2) of
                true -> al_sub(Payload, 2, Plen);
                false -> ""
            end,
            case (not al_truthy(acr_ws_wire:ws_valid_close_code_p(Code))) of
                true -> wss_rd_fail(Writer, 1002, "invalid close status code");
                false -> case (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Reason))) of
                    true -> wss_rd_fail(Writer, 1007, "invalid UTF-8 in close reason");
                    false -> wss_post_close(Writer, Code, Reason, nil),
                    make_wssrdout(Done, make_wsmessage(close, Reason, Code))
                end
            end
        end
    end.

%% True when a non-negative WSS deadline has elapsed.
% local
% !caps: !io
% -spec wss_deadline_expired_p(integer()) -> boolean().
wss_deadline_expired_p(DeadlineNs) ->
    ((DeadlineNs >= 0) andalso (wss_ms_left(DeadlineNs) =:= 0)).

%% Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
%% pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
%% writer acknowledgement; on timeout the state is returned with a nil message.
% local
% !caps: (!io !actors)
% -spec wss_rd_wait(wssrd(), boolean(), integer(), pid(), pid() | nil, integer()) -> wssrdout().
wss_rd_wait(St, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs) ->
    Ms = case (DeadlineNs < 0) of
        true -> -1;
        false -> wss_ms_left(DeadlineNs)
    end,
    case (Ms < 0) of
        true ->
            receive
                {wsreaderpumpdata, Chunk} -> case (Pump =:= nil orelse Pump =:= []) of
                    true -> nil;
                    false -> (Pump ! {wsspumpcredit, 1})
                end,
                wss_rd_next(wss_rd_add_chunk(St, Chunk), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                {wsreaderpumpeof} -> wss_rd_next(wss_rd_set_eof(St), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                {wswriteack, _, _, _} -> wss_rd_wait(wss_rd_pong_acked(St, Writer), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
            end;
        false ->
            receive
                {wsreaderpumpdata, Chunk_1} -> case (Pump =:= nil orelse Pump =:= []) of
                    true -> nil;
                    false -> (Pump ! {wsspumpcredit, 1})
                end,
                wss_rd_next(wss_rd_add_chunk(St, Chunk_1), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                {wsreaderpumpeof} -> wss_rd_next(wss_rd_set_eof(St), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                {wswriteack, _, _, _} -> wss_rd_wait(wss_rd_pong_acked(St, Writer), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
            after Ms ->
                make_wssrdout(St, nil)
            end
    end.

%% Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
%% finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
% local
% !caps: (!io !actors)
% -spec wss_rd_frame(wssrd(), boolean(), integer(), string(), integer(), boolean(), integer(), pid(), pid() | nil, integer()) -> wssrdout().
wss_rd_frame(St, Fin, Opcode, Payload, Used, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs) ->
    FragOp = wssrd_frag_op(St),
    FragLen = wssrd_frag_len(St),
    Parts = wssrd_frag_parts(St),
    Fcount = wssrd_frag_count(St),
    Buf = wssrd_buf(St),
    Off1 = al_wrap((wssrd_off(St) + Used)),
    Plen = al_len(Payload),
    case (Opcode =:= 9) of
        true -> St1 = wss_rd_queue_pong(wss_rd_with(St, Buf, Off1, 2, FragOp, FragLen, Parts, Fcount), Writer, Payload),
        case al_truthy(wss_deadline_expired_p(DeadlineNs)) of
            true -> make_wssrdout(St1, nil);
            false -> wss_rd_next(St1, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
        end;
        false -> case (Opcode =:= 10) of
            true -> St1_1 = wss_rd_with(St, Buf, Off1, 2, FragOp, FragLen, Parts, Fcount),
            case (FragOp > 0) of
                true ->
                    case al_truthy(wss_deadline_expired_p(DeadlineNs)) of
                        true -> make_wssrdout(St1_1, nil);
                        false -> wss_rd_next(St1_1, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
                    end;
                false -> make_wssrdout(St1_1, make_wsmessage(pong, Payload, 0))
            end;
            false -> case (Opcode =:= 8) of
                true -> wss_rd_close_frame(Writer, Payload);
                false -> case (Opcode =:= 0) of
                    true -> case (FragOp =:= 0) of
                        true -> wss_rd_fail(Writer, 1002, "unexpected continuation frame");
                        false -> case (Plen > al_wrap((MaxFrameBytes - FragLen))) of
                            true -> wss_rd_fail(Writer, 1009, "fragmented message exceeds max-frame-bytes");
                            false -> case (Fcount >= wss_max_fragments()) of
                                true -> wss_rd_fail(Writer, 1009, "fragmented message has too many frames");
                                false -> case al_truthy(Fin) of
                                    true -> Full = bytes_concat(
                                        lists:reverse(case (Plen =:= 0) of
                                            true -> Parts;
                                            false -> al_cons(Payload, Parts)
                                        end)
                                    ),
                                    case ((FragOp =:= 1) andalso (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Full)))) of
                                        true -> wss_rd_fail(Writer, 1007, "invalid UTF-8 in text message");
                                        false ->
                                            make_wssrdout(
                                                wss_rd_with(St, Buf, Off1, 2, 0, 0, nil, 0),
                                                make_wsmessage(
                                                    case (FragOp =:= 1) of
                                                        true -> text;
                                                        false -> binary
                                                    end,
                                                    Full,
                                                    0
                                                )
                                            )
                                    end;
                                    false -> St1_2 = wss_rd_with(
                                        St,
                                        Buf,
                                        Off1,
                                        2,
                                        FragOp,
                                        al_wrap((FragLen + Plen)),
                                        case (Plen =:= 0) of
                                            true -> Parts;
                                            false -> al_cons(Payload, Parts)
                                        end,
                                        al_wrap((Fcount + 1))
                                    ),
                                    case al_truthy(wss_deadline_expired_p(DeadlineNs)) of
                                        true -> make_wssrdout(St1_2, nil);
                                        false -> wss_rd_next(St1_2, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
                                    end
                                end
                            end
                        end
                    end;
                    false -> case (FragOp > 0) of
                        true -> wss_rd_fail(Writer, 1002, "data frame interleaved in fragmented message");
                        false -> case al_truthy(Fin) of
                            true -> case ((Opcode =:= 1) andalso (not al_truthy(acr_ws_wire:ws_valid_utf8_p(Payload)))) of
                                true -> wss_rd_fail(Writer, 1007, "invalid UTF-8 in text frame");
                                false ->
                                    make_wssrdout(
                                        wss_rd_with(St, Buf, Off1, 2, 0, 0, nil, 0),
                                        make_wsmessage(
                                            case (Opcode =:= 1) of
                                                true -> text;
                                                false -> binary
                                            end,
                                            Payload,
                                            0
                                        )
                                    )
                            end;
                            false -> St1_3 = wss_rd_with(
                                St,
                                Buf,
                                Off1,
                                2,
                                Opcode,
                                Plen,
                                case (Plen =:= 0) of
                                    true -> nil;
                                    false -> [Payload]
                                end,
                                1
                            ),
                            case al_truthy(wss_deadline_expired_p(DeadlineNs)) of
                                true -> make_wssrdout(St1_3, nil);
                                false -> wss_rd_next(St1_3, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
                            end
                        end
                    end
                end
            end
        end
    end.

%% Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
%% Pending chunks are joined only once enough bytes for the next parse step have arrived.
% local
% !caps: (!io !actors)
% -spec wss_rd_next(wssrd(), boolean(), integer(), pid(), pid() | nil, integer()) -> wssrdout().
wss_rd_next(St, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs) ->
    Avail = al_wrap((al_wrap((al_len(wssrd_buf(St)) - wssrd_off(St))) + wssrd_pend_len(St))),
    case al_truthy(wssrd_closed(St)) of
        true -> make_wssrdout(St, nil);
        false -> case ((not al_null(wssrd_pend(St))) andalso (Avail >= wssrd_need(St))) of
            true -> wss_rd_next(wss_rd_compact(St), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
            false -> case wss_parse_frame(wssrd_buf(St), wssrd_off(St), IsClient, MaxFrameBytes) of
                {wssparseerr, Code, Detail} -> wss_rd_fail(Writer, Code, Detail);
                {wssparseframe, Fin, Opcode, Payload, Used} -> wss_rd_frame(St, Fin, Opcode, Payload, Used, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                {wssparseneed, K} -> St1 = wss_rd_with(
                    St,
                    wssrd_buf(St),
                    wssrd_off(St),
                    K,
                    wssrd_frag_op(St),
                    wssrd_frag_len(St),
                    wssrd_frag_parts(St),
                    wssrd_frag_count(St)
                ),
                case ((not al_null(wssrd_pend(St))) andalso (Avail >= K)) of
                    true -> wss_rd_next(wss_rd_compact(St1), IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs);
                    false -> case al_truthy(wssrd_eof(St)) of
                        true -> make_wssrdout(wss_rd_closed(St), nil);
                        false -> wss_rd_wait(St1, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
                    end
                end;
                _ -> nil
            end
        end
    end.

%% After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
%% peer's Close, a protocol error, EOF, or the shared deadline.
% local
% !caps: (!io !actors)
% -spec wss_rd_drain(wssrd(), boolean(), integer(), pid(), pid() | nil, integer()) -> wsmessage() | nil.
wss_rd_drain(St, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs) ->
    Out = wss_rd_next(St, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs),
    Msg = wssrdout_msg(Out),
    St1 = wssrdout_st(Out),
    case ((Msg =:= nil orelse Msg =:= []) orelse al_truthy(wssrd_closed(St1))) of
        true -> Msg;
        false -> case ((wsmessage_kind(Msg) =:= close) orelse (wsmessage_kind(Msg) =:= error)) of
            true -> Msg;
            false -> wss_rd_drain(St1, IsClient, MaxFrameBytes, Writer, Pump, DeadlineNs)
        end
    end.

%% Collect returned credits without blocking, then block for credit while the window is full; a dead
%% reader never returns credit, but its link then kills the pump.
% local
% !caps: !actors
% -spec wss_pump_credits(integer()) -> integer().
wss_pump_credits(Inflight) ->
    case (Inflight >= wss_pump_window()) of
        true ->
            receive
                {wsspumpcredit, N} -> wss_pump_credits(al_wrap((Inflight - N)))
            end;
        false ->
            receive
                {wsspumpcredit, N_1} -> wss_pump_credits(al_wrap((Inflight - N_1)))
            after 0 ->
                Inflight
            end
    end.

%% Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data.
% local
% !caps: (!io !actors)
% -spec wss_pump_loop(acr_tls:tlsconnection(), pid(), pid(), integer()) -> atom().
wss_pump_loop(Conn, Reader, Writer, Inflight) ->
    Credit = wss_pump_credits(Inflight),
    Rd = acr_tls:acr_tls_read_duplex(
        Conn,
        -1,
        fun() -> (Writer ! {wswritekeyupdate}),
            true end
    ),
    case (Rd =:= nil orelse Rd =:= []) of
        true -> (Reader ! {wsreaderpumpeof}),
        'tls-error';
        false -> case (not is_list(al_cdr(Rd))) of
            true -> (Reader ! {wsreaderpumpeof}),
            'close-notify';
            false -> C1 = al_car(Rd),
            Chunk = al_cdr(Rd),
            case (al_len(Chunk) =:= 0) of
                true -> wss_pump_loop(C1, Reader, Writer, Credit);
                false ->
                    (Reader ! {wsreaderpumpdata, Chunk}),
                    wss_pump_loop(C1, Reader, Writer, al_wrap((Credit + 1)))
            end
        end
    end.

%% Prioritize already authenticated KeyUpdate requests over a queued application frame.
% local
% !caps: (!io !actors)
% -spec wss_write_ready(acr_tls:tlsconnection() | nil) -> acr_tls:tlsconnection() | nil.
wss_write_ready(C) ->
    case (C =:= nil orelse C =:= []) of
        true -> nil;
        false ->
            receive
                {wswritekeyupdate} -> wss_write_ready(acr_tls:acr_tls_key_update(C, nil))
            after 0 ->
                C
            end
    end.

%% Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
%% also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
% local
% !caps: (!io !fs-ro !actors)
% -spec wss_writer_loop(acr_tls:tlsconnection() | nil, boolean(), boolean(), boolean(), pid() | nil) -> atom().
wss_writer_loop(Conn, IsClient, CloseSent, ConnClosed, Owner) ->
    Wself = self(),
    receive
        [down, P, Reason] when ((not (Owner =:= nil orelse Owner =:= [])) andalso (P =:= Owner)) -> case ((Reason =:= normal) andalso
            (not al_truthy(ConnClosed)) andalso
            (not (Conn =:= nil orelse Conn =:= []))) of
            true -> acr_tls:acr_tls_close(Conn);
            false -> nil
        end,
        'owner-down';
        {wswriteframe, ReplyTo, Opcode, Fin, Payload} -> case (al_truthy(CloseSent) orelse al_truthy(ConnClosed) orelse (Conn =:= nil orelse Conn =:= [])) of
            true ->
                (ReplyTo ! {wswriteack, Wself, nil, true}),
                wss_writer_loop(Conn, IsClient, CloseSent, ConnClosed, Owner);
            false ->
                Mask4 = case al_truthy(IsClient) of
                    true -> acr_ws_rand_bytes(4);
                    false -> ""
                end,
                Wire = acr_ws_wire:encode_ws_frame(Opcode, Fin, IsClient, Mask4, Payload),
                Ready = wss_write_ready(Conn),
                C1 = case (Ready =:= nil orelse Ready =:= []) of
                    true -> nil;
                    false -> wss_tls_write_all(Ready, Wire)
                end,
                Ok = (not (C1 =:= nil orelse C1 =:= [])),
                (ReplyTo ! {wswriteack, Wself, Ok, nil}),
                wss_writer_loop(
                    case al_truthy(Ok) of
                        true -> C1;
                        false -> Conn
                    end,
                    IsClient,
                    CloseSent,
                    (not al_truthy(Ok)),
                    Owner
                )
        end;
        {wswritekeyupdate} -> case (al_truthy(ConnClosed) orelse (Conn =:= nil orelse Conn =:= [])) of
            true -> wss_writer_loop(Conn, IsClient, CloseSent, ConnClosed, Owner);
            false ->
                C1_1 = acr_tls:acr_tls_key_update(Conn, nil),
                wss_writer_loop(
                    case (C1_1 =:= nil orelse C1_1 =:= []) of
                        true -> Conn;
                        false -> C1_1
                    end,
                    IsClient,
                    CloseSent,
                    (C1_1 =:= nil orelse C1_1 =:= []),
                    Owner
                )
        end;
        {wswriteclose, ReplyTo_1, Code, Reason_1, ShutdownFd} -> Already = CloseSent,
        C1_2 = case (al_truthy(CloseSent) orelse al_truthy(ConnClosed) orelse (Conn =:= nil orelse Conn =:= [])) of
            true -> Conn;
            false ->
                Payload_1 = acr_ws_wire:encode_close_payload(Code, Reason_1),
                Mask4_1 = case al_truthy(IsClient) of
                    true -> acr_ws_rand_bytes(4);
                    false -> ""
                end,
                Wire_1 = acr_ws_wire:encode_ws_frame(8, true, IsClient, Mask4_1, Payload_1),
                Ready_1 = wss_write_ready(Conn),
                case (Ready_1 =:= nil orelse Ready_1 =:= []) of
                    true -> nil;
                    false -> wss_tls_write_all(Ready_1, Wire_1)
                end
        end,
        Ok_1 = case CloseSent of
            AlOr_1 when AlOr_1 =/= nil, AlOr_1 =/= false -> AlOr_1;
            _ ->
                case ConnClosed of
                    AlOr_2 when AlOr_2 =/= nil, AlOr_2 =/= false -> AlOr_2;
                    _ ->
                        ((Conn =:= nil orelse Conn =:= []) orelse (not (C1_2 =:= nil orelse C1_2 =:= [])))
                end
        end,
        WriteFailed = ((not al_truthy(CloseSent)) andalso
            (not al_truthy(ConnClosed)) andalso
            (not (Conn =:= nil orelse Conn =:= [])) andalso
            (C1_2 =:= nil orelse C1_2 =:= [])),
        AlreadyClosed = case ConnClosed of AlOr_3 when AlOr_3 =/= nil, AlOr_3 =/= false -> AlOr_3; _ -> WriteFailed end,
        _Cl = case (al_truthy(ShutdownFd) andalso
            (not al_truthy(AlreadyClosed)) andalso
            (not (C1_2 =:= nil orelse C1_2 =:= []))) of
            true -> acr_tls:acr_tls_close(C1_2);
            false -> nil
        end,
        NextClosed = case AlreadyClosed of
            AlOr_4 when AlOr_4 =/= nil, AlOr_4 =/= false -> AlOr_4;
            _ ->
                ShutdownFd
        end,
        (ReplyTo_1 ! {wswriteack, Wself, Ok_1, Already}),
        wss_writer_loop(
            case (C1_2 =:= nil orelse C1_2 =:= []) of
                true -> Conn;
                false -> C1_2
            end,
            IsClient,
            true,
            NextClosed,
            Owner
        );
        {wswriterstop, ReplyTo_2} -> case ((not al_truthy(ConnClosed)) andalso (not (Conn =:= nil orelse Conn =:= []))) of
            true -> acr_tls:acr_tls_close(Conn);
            false -> nil
        end,
        (ReplyTo_2 ! {wswriteack, Wself, true, true}),
        stopped;
        _ -> wss_writer_loop(Conn, IsClient, CloseSent, ConnClosed, Owner)
    end.

%% Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
%% briefly for its 'down so it is gone before the writer closes the socket.
% local
% !caps: !actors
% -spec wss_stop_pump(pid() | nil) -> boolean().
wss_stop_pump(Pump) ->
    case (Pump =:= nil orelse Pump =:= []) of
        true -> true;
        false ->
            acr_supervisor:unlink(Pump),
            erlang:monitor(process, Pump),
            acr_supervisor:exit_actor(Pump, kill),
            receive
                [down, P, _] when (P =:= Pump) -> true
            after 1000 ->
                nil
            end
    end.

%% React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
%% connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
% local
% !caps: !actors
% -spec wss_rd_terminal(boolean(), pid(), pid() | nil, pid() | nil) -> boolean().
wss_rd_terminal(IsClient, Writer, Pump, Owner) ->
    wss_stop_pump(Pump),
    case (al_truthy(IsClient) andalso (Owner =:= nil orelse Owner =:= [])) of
        true -> wss_post_close(Writer, 0, "", true);
        false -> nil
    end.

%% Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
%% deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
% local
% !caps: (!io !actors)
% -spec wss_reader_loop(wssrd(), boolean(), integer(), pid(), pid() | nil, pid() | nil) -> atom().
wss_reader_loop(St, IsClient, MaxFrameBytes, Writer, Pump, Owner) ->
    Rself = self(),
    receive
        [down, P, _] when ((not (Owner =:= nil orelse Owner =:= [])) andalso (P =:= Owner)) -> wss_stop_pump(Pump),
        'owner-down';
        {wsreadmsg, ReplyTo, TimeoutMs} -> Out = wss_rd_next(St, IsClient, MaxFrameBytes, Writer, Pump, wss_deadline(TimeoutMs)),
        St1 = wssrdout_st(Out),
        NowClosed = case al_truthy(wssrd_closed(St1)) of true -> (not al_truthy(wssrd_closed(St))); false -> nil end,
        case al_truthy(NowClosed) of
            true -> wss_rd_terminal(IsClient, Writer, Pump, Owner);
            false -> nil
        end,
        (ReplyTo ! {wsreadans, Rself, wssrdout_msg(Out)}),
        wss_reader_loop(
            St1,
            IsClient,
            MaxFrameBytes,
            Writer,
            case al_truthy(wssrd_closed(St1)) of
                true -> nil;
                false -> Pump
            end,
            Owner
        );
        {wsreaderdrainclose, ReplyTo_1, TimeoutMs_1} -> Msg = case al_truthy(wssrd_closed(St)) of
            true -> nil;
            false -> wss_rd_drain(St, IsClient, MaxFrameBytes, Writer, Pump, wss_deadline(TimeoutMs_1))
        end,
        wss_stop_pump(Pump),
        (ReplyTo_1 ! {wsreadans, Rself, Msg}),
        stopped;
        {wsreaderstop, ReplyTo_2} -> wss_stop_pump(Pump),
        (ReplyTo_2 ! {wsreadans, Rself, nil}),
        stopped;
        {wswriteack, _, _, _} -> wss_reader_loop(wss_rd_pong_acked(St, Writer), IsClient, MaxFrameBytes, Writer, Pump, Owner);
        [down, _, _] -> wss_reader_loop(St, IsClient, MaxFrameBytes, Writer, Pump, Owner)
    end.

%% Give the writer only the sending capability and the linked pump only the receiving capability.
% local
% !caps: (!io !fs-ro !actors)
% -spec wss_start_owned(acr_tls:tlsconnection(), acr_tls:tlsconnection(), boolean(), wsopts(), string(), string(), #{string() => string()}, pid() | nil) -> wsconn().
wss_start_owned(Tx, Rx, IsClient, Opts, Leftover, Path, Headers, Owner) ->
    MaxFb = wsopts_max_frame_bytes(Opts),
    RdTmo = wsopts_read_timeout_ms(Opts),
    Fd = wss_tls_fd(Tx),
    Writer = spawn(fun() -> al_apply(fun() -> case (not (Owner =:= nil orelse Owner =:= [])) of
        true -> erlang:monitor(process, Owner);
        false -> nil
    end,
    wss_writer_loop(Tx, IsClient, nil, nil, Owner) end, nil) end),
    Reader = spawn(fun() -> al_apply(fun() -> case (not (Owner =:= nil orelse Owner =:= [])) of
        true -> erlang:monitor(process, Owner);
        false -> nil
    end,
    Rself = self(),
    Pump = spawn(fun() -> al_apply(fun() -> receive
        {wsspumpcredit, N} -> wss_pump_loop(Rx, Rself, Writer, N)
    end end, nil) end),
    _Lp = acr_supervisor:link(Pump),
    _Sp = (Pump ! {wsspumpcredit, 0}),
    wss_reader_loop(wss_rd_init(Leftover), IsClient, MaxFb, Writer, Pump, Owner) end, nil) end),
    make_wsconn(Fd, IsClient, MaxFb, RdTmo, Writer, Reader, Path, Headers).

%% Consume the upgraded TLS state before starting either actor, never by copying the original handle.
% local
% !caps: (!io !fs-ro !actors)
% -spec wss_make_conn(acr_tls:tlsconnection(), boolean(), wsopts(), string(), string(), #{string() => string()}, pid() | nil) -> wsconn() | nil.
wss_make_conn(Conn, IsClient, Opts, Leftover, Path, Headers, Owner) ->
    Owned = acr_tls:acr_tls_handoff_duplex(Conn),
    case (Owned =:= nil orelse Owned =:= []) of
        true -> nil;
        false -> wss_start_owned(al_car(Owned), al_cdr(Owned), IsClient, Opts, Leftover, Path, Headers, Owner)
    end.

%% Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
%% one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
% local
% !caps: !io
% -spec wss_reject(acr_tls:tlsconnection(), string()) -> boolean().
wss_reject(Conn, Wire) ->
    C1 = wss_tls_write_all(Conn, Wire),
    case (C1 =:= nil orelse C1 =:= []) of
        true -> nil;
        false -> acr_tls:acr_tls_close(C1)
    end.

%% Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
%% connection is closed here with its latest state and nil returned; the caller must not close it again.
% local
% !caps: (!io !fs-ro !actors)
% -spec wss_upgrade_impl(acr_tls:tlsconnection(), wsopts(), pid() | nil) -> wsconn() | nil.
wss_upgrade_impl(TlsConn, Opts, Owner) ->
    RdTmo = wsopts_read_timeout_ms(Opts),
    case wss_tls_read_http_hdr(
    TlsConn,
    "",
    16384,
    wss_deadline(
        case (RdTmo > 0) of
            true -> RdTmo;
            false -> 15000
        end
    ),
    0,
    32
) of
        {wsstlshdrerr, C1, _, _} -> acr_tls:acr_tls_close(C1),
        nil;
        {wsstlshdrok, C1_1, Block, Rest} -> ws_with_req_head(
            Block,
            path,
            hdrs,
            ws_upgrade_dispatch(
                path,
                hdrs,
                wss_reject(C1_1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"),
                wss_reject(
                    C1_1,
                    ("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n" ++ "Content-Length: 0\r\nConnection: close\r\n\r\n")
                ),
                wss_reject(C1_1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"),
                begin
                    Accept = acr_ws_accept_key(maps:get("sec-websocket-key", hdrs, nil)),
                    Resp = ws_101_wire(Accept),
                    C2 = wss_tls_write_all(C1_1, Resp),
                    case (C2 =:= nil orelse C2 =:= []) of
                        true -> nil;
                        false -> wss_make_conn(C2, nil, Opts, Rest, path, hdrs, Owner)
                    end
                end
            )
        );
        _ -> nil
    end.

%% Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
%% TLS connection with its latest state on any failure.
% local
% !caps: (!io !fs-ro !actors)
% -spec wss_client_upgrade(acr_tls:tlsconnection(), string(), integer(), string(), wsopts()) -> wsconn() | nil.
wss_client_upgrade(TlsConn, Host, Port, ReqPath, Opts) ->
    RdTmo = wsopts_read_timeout_ms(Opts),
    Nonce16 = acr_ws_rand_bytes(16),
    WsKey = acr_ws_base64_encode(Nonce16),
    ExpectedAccept = acr_ws_accept_key(WsKey),
    Req = ws_client_req_wire(ReqPath, Host, Port, WsKey),
    C1 = wss_tls_write_all(TlsConn, Req),
    case (C1 =:= nil orelse C1 =:= []) of
        true -> nil;
        false ->
            case wss_tls_read_http_hdr(
    C1,
    "",
    16384,
    wss_deadline(
        case (RdTmo > 0) of
            true -> RdTmo;
            false -> 15000
        end
    ),
    0,
    32
) of
                {wsstlshdrerr, C2, _, _} -> acr_tls:acr_tls_close(C2),
                nil;
                {wsstlshdrok, C2_1, Block, Rest} -> ws_with_resp_head(
                    Block,
                    hdrs,
                    case al_truthy(ws_client_resp_ok_p(hdrs, ExpectedAccept)) of
                        true -> wss_make_conn(C2_1, true, Opts, Rest, ReqPath, hdrs, nil);
                        false ->
                            acr_tls:acr_tls_close(C2_1),
                            nil
                    end
                );
                _ -> nil
            end
    end.

%% Connect as a WSS client with Ed25519 public key pinning.
% !caps: (!io !fs-ro !actors)
% -spec acr_wss_connect_pinned(string(), integer(), string(), string(), wsopts()) -> wsconn() | nil.
acr_wss_connect_pinned(Host, Port, Path, ExpectedPub, Opts) ->
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    RdTmo = wsopts_read_timeout_ms(Opts),
    case (not (al_truthy(acr_ws_wire:wire_atom_p(Host)) andalso al_truthy(acr_ws_wire:wire_atom_p(ReqPath)))) of
        true -> nil;
        false ->
            TlsConn = acr_tls:acr_tls_connect_pinned(Host, Port, ExpectedPub, RdTmo),
            case (TlsConn =:= nil orelse TlsConn =:= []) of
                true -> nil;
                false -> wss_client_upgrade(TlsConn, Host, Port, ReqPath, Opts)
            end
    end.

%% Connect as a WSS client with CA-based certificate validation.
% !caps: (!io !fs-ro !actors)
% -spec acr_wss_connect_ca(string(), integer(), string(), string(), string(), wsopts()) -> wsconn() | nil.
acr_wss_connect_ca(Host, Port, Sni, Path, CaPemOrPath, Opts) ->
    ReqPath = case (al_len(Path) > 0) of
        true -> Path;
        false -> "/"
    end,
    case (not (al_truthy(acr_ws_wire:wire_atom_p(Host)) andalso al_truthy(acr_ws_wire:wire_atom_p(ReqPath)))) of
        true -> nil;
        false ->
            TlsConn = acr_tls:acr_tls_connect_ca(Host, Port, Sni, CaPemOrPath),
            case (TlsConn =:= nil orelse TlsConn =:= []) of
                true -> nil;
                false -> wss_client_upgrade(TlsConn, Host, Port, ReqPath, Opts)
            end
    end.

%% Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
%% (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec wss_conn_actor(integer(), string(), string(), fun((wsconn()) -> R), wsopts(), pid()) -> atom().
wss_conn_actor(Cfd, CertDer, PrivSeed, Handler, Opts, Reaper) ->
    RdTmo = wsopts_read_timeout_ms(Opts),
    TlsConn = acr_tls:acr_tls_accept_fd(
        Cfd,
        CertDer,
        PrivSeed,
        case (RdTmo > 0) of
            true -> RdTmo;
            false -> 15000
        end
    ),
    case (TlsConn =:= nil orelse TlsConn =:= []) of
        true ->
            (Reaper ! {wsreaperclosed, self()}),
            'bad-handshake';
        false ->
            WsConn = wss_upgrade_impl(TlsConn, Opts, self()),
            case (WsConn =:= nil orelse WsConn =:= []) of
                true ->
                    (Reaper ! {wsreaperclosed, self()}),
                    'bad-upgrade';
                false ->
                    (Reaper ! {wsreapertrack, self(), wsconn_writer(WsConn), wsconn_reader(WsConn)}),
                    Handler(WsConn),
                    acr_ws_close(WsConn, 1000, ""),
                    (Reaper ! {wsreaperclosed, self()}),
                    ok
            end
    end.

%% WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
%% actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
% local
% !caps: (!io !fs-ro !actors !e)
% -spec wss_reaper_loop(string(), string(), fun((wsconn()) -> R), wsopts(), pid(), #{pid() => wsconntrack()}) -> atom().
wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, ReaperSelf, Active) ->
    receive
        [down, Cpid, Reason] -> case (is_pid(Cpid) andalso maps:is_key(Cpid, Active)) of
            true ->
                case (not (Reason =:= normal)) of
                    true -> ws_reaper_cleanup(maps:get(Cpid, Active, nil));
                    false -> nil
                end,
                wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, ReaperSelf, maps:remove(Cpid, Active));
            false -> wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, ReaperSelf, Active)
        end;
        {wsreaperaccept, Cfd} -> Cpid_1 = spawn(fun() -> al_apply(fun() -> wss_conn_actor(Cfd, CertDer, PrivSeed, Handler, Opts, ReaperSelf) end, nil) end),
        erlang:monitor(process, Cpid_1),
        wss_reaper_loop(
            CertDer,
            PrivSeed,
            Handler,
            Opts,
            ReaperSelf,
            al_put(Active, Cpid_1, make_wsconntrack(Cfd, nil, nil))
        );
        {wsreapertrack, Cpid_2, Writer, Reader} -> case maps:is_key(Cpid_2, Active) of
            true ->
                Tr = maps:get(Cpid_2, Active, nil),
                wss_reaper_loop(
                    CertDer,
                    PrivSeed,
                    Handler,
                    Opts,
                    ReaperSelf,
                    al_put(Active, Cpid_2, make_wsconntrack(wsconntrack_cfd(Tr), Writer, Reader))
                );
            false -> wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, ReaperSelf, Active)
        end;
        {wsreaperclosed, Cpid_3} -> wss_reaper_loop(
            CertDer,
            PrivSeed,
            Handler,
            Opts,
            ReaperSelf,
            case maps:is_key(Cpid_3, Active) of
                true -> maps:remove(Cpid_3, Active);
                false -> Active
            end
        );
        {wsreaperstop, ReplyTo} -> begin
            Pending = ws_reaper_kill_all(Active, maps:keys(Active), make_wspendingdowns(#{}, #{}, #{})),
            ws_reaper_await_downs(Pending, (sys_time_ns() + 2000000000))
        end,
        (ReplyTo ! {wsreaperstopped, ReaperSelf}),
        stopped;
        _ -> wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, ReaperSelf, Active)
    end.

%% Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
%% only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
%% by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_wss_serve_opts(integer(), string(), string(), fun((wsconn()) -> R), wsopts()) -> wsserver() | nil.
acr_wss_serve_opts(Port, CertDer, PrivSeed, Handler, Opts) ->
    ws_serve_listener(
        Port,
        Opts,
        'wss-listener',
        spawn(fun() -> al_apply(fun() -> wss_reaper_loop(CertDer, PrivSeed, Handler, Opts, self(), #{}) end, nil) end)
    ).

%% Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts.
% !caps: (!io !fs-ro !actors !e)
% -spec acr_wss_serve(integer(), string(), string(), fun((wsconn()) -> R)) -> wsserver() | nil.
acr_wss_serve(Port, CertDer, PrivSeed, Handler) ->
    acr_wss_serve_opts(Port, CertDer, PrivSeed, Handler, acr_ws_default_opts()).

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

