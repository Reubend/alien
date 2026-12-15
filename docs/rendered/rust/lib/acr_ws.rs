// [Alien pure view (rust) | 109 fns, 23 structs | 81 effectful]
// effects: spawn=9
// Alien semantics helpers used below
// al_truthy(v): false only for nil (0, "", empty vec are true); al_or(a, f): first non-nil
// al_eq(a, b): identity (numbers by value); al_equal: structural; al_at(v, i): string -> byte, i < 0 counts from the end
// al_vec_ref(v, i): negative i counts from the end, out of range is an error
// al_map_get_or(m, k, d): lookup preserving nil; al_map_fold(fn, init, m): unordered entry fold; al_vec_get_or(v, i, d): safe indexed get; al_list_head_or(xs, d): head or default
pub trait AlienTruthy { fn is_alien_truthy(&self) -> bool; } // nil is the only false value
impl AlienTruthy for bool { fn is_alien_truthy(&self) -> bool { *self } }
impl<T> AlienTruthy for Option<T> { fn is_alien_truthy(&self) -> bool { self.is_some() } } // nil is spelled None
impl<T> AlienTruthy for Vec<T> { fn is_alien_truthy(&self) -> bool { true } } // an empty vec is true in Alien
impl<T> AlienTruthy for [T] { fn is_alien_truthy(&self) -> bool { true } }
impl<T: AlienTruthy + ?Sized> AlienTruthy for &T { fn is_alien_truthy(&self) -> bool { (**self).is_alien_truthy() } }
macro_rules! alien_truthy_always { ($($t:ty),+) => { $(impl AlienTruthy for $t { fn is_alien_truthy(&self) -> bool { true } })+ }; }
alien_truthy_always!(i8, i16, i32, i64, i128, isize, u8, u16, u32, u64, u128, usize, f32, f64, char, str, String);
fn al_truthy<T: AlienTruthy + ?Sized>(x: &T) -> bool { x.is_alien_truthy() }
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_ws {
    // export: wsconn, wsmessage, wsserver, wsopts, make-wsopts, wsopts-max-frame-bytes, wsopts-read-timeout-ms, wsopts-write-timeout-ms, wsopts-accept-poll-ms, wsmessage-kind, wsmessage-data, wsmessage-code, wsconn-path, wsconn-headers, wsconn-is-client, wsconn-max-frame-bytes, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, acr-ws-rand-bytes, acr-ws-default-opts, acr-ws-upgrade, acr-ws-serve-opts, acr-ws-serve, acr-ws-port, acr-ws-stop, acr-ws-connect-opts, acr-ws-connect, acr-ws-send-text, acr-ws-send-binary, acr-ws-send-fragment, acr-ws-ping, acr-ws-recv, acr-ws-recv-timeout, acr-ws-close, acr-wss-serve, acr-wss-serve-opts, acr-wss-connect-pinned, acr-wss-connect-ca

    use acr_net as net;

    use acr_supervisor as sup;

    use acr_tls as tls;

    use acr_ws_wire as wire;

    use http1_lex as h1x;

    /// Configuration options for WebSocket servers, upgrades, and clients.
    /// max-frame-bytes caps both single frames and reassembled fragmented messages (default 4 MiB).
    pub struct WsOpts {
        pub max_frame_bytes: i64,
        pub read_timeout_ms: i64,
        pub write_timeout_ms: i64,
        pub accept_poll_ms: i64,
    }

    pub fn make_wsopts(max_frame_bytes: i64, read_timeout_ms: i64, write_timeout_ms: i64, accept_poll_ms: i64) -> WsOpts {
        WsOpts { max_frame_bytes, read_timeout_ms, write_timeout_ms, accept_poll_ms }
    }

    /// Full-duplex-safe actor-native WebSocket connection handle.
    /// Dedicated writer and reader actors serialize concurrent sends and buffered reads across green actors.
    pub struct WsConn {
        pub fd: i64,
        pub is_client: bool,
        pub max_frame_bytes: i64,
        pub timeout_ms: i64,
        pub writer: Pid<WsWriterCmd>,
        pub reader: Pid<WsReaderCmd>,
        pub path: String,
        pub headers: HashMap<String, String>,
    }

    pub fn make_wsconn(fd: i64, is_client: bool, max_frame_bytes: i64, timeout_ms: i64, writer: Pid<WsWriterCmd>, reader: Pid<WsReaderCmd>, path: String, headers: HashMap<String, String>) -> WsConn {
        WsConn { fd, is_client, max_frame_bytes, timeout_ms, writer, reader, path, headers }
    }

    /// Decoded WebSocket message returned by acr-ws-recv / acr-ws-recv-timeout.
    /// kind is one of 'text, 'binary, 'pong, 'close, or 'error; code is status code (0 for data/pong).
    pub struct WsMessage {
        pub kind: Symbol,
        pub data: String,
        pub code: i64,
    }

    pub fn make_wsmessage(kind: Symbol, data: String, code: i64) -> WsMessage {
        WsMessage { kind, data, code }
    }

    /// Running supervised WebSocket server handle.
    pub struct WsServer {
        pub lfd: i64,
        pub port: i64,
        pub sup: Pid<sup::Supctl>,
        pub reaper: Pid<WsReaperMsg>,
    }

    pub fn make_wsserver(lfd: i64, port: i64, sup: Pid<sup::Supctl>, reaper: Pid<WsReaperMsg>) -> WsServer {
        WsServer { lfd, port, sup, reaper }
    }

    /// Replies an actor owning a WsConn receives from the connection's dedicated writer and reader actors.
    pub type WsConnReply = AlienVal<(WsWriterReply, WsReaderReply)>;

    /// Messages sent to a connection's dedicated writer actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsWriterCmd {
        WsWriteFrame(Pid<WsWriterReply>, i64, bool, String),
        WsWriteClose(Pid<WsWriterReply>, i64, String, bool),
        WsWriterStop(Pid<WsWriterReply>),
        WsWriteKeyUpdate,
    }

    /// Reply from writer actor confirming whether the frame/close completed, tagged with writer pid.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsWriterReply {
        WsWriteAck(Pid<WsWriterCmd>, bool, bool),
    }

    /// Messages sent to a connection's dedicated reader actor.
    /// WsReaderPumpData / WsReaderPumpEof carry decrypted plaintext from a WSS connection's TLS pump.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsReaderCmd {
        WsReadMsg(Pid<WsReaderReply>, i64),
        WsReaderDrainClose(Pid<WsReaderReply>, i64),
        WsReaderStop(Pid<WsReaderReply>),
        WsReaderPumpData(String),
        WsReaderPumpEof,
    }

    /// Reply from reader actor carrying decoded message or nil on timeout/EOF, tagged with reader pid.
    /// Callers drain stale answers and kill a reader that misses its deadline, so tags never go stale.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsReaderReply {
        WsReadAns(Pid<WsReaderCmd>, Option<WsMessage>),
    }

    /// Internal messages handled by the WebSocket server connection reaper actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsReaperMsg {
        WsReaperAccept(i64),
        WsReaperTrack(Pid<WsConnReply>, Pid<WsWriterCmd>, Pid<WsReaderCmd>),
        WsReaperClosed(Pid<WsConnReply>),
        WsReaperStop(Pid<WsReaperReply>),
    }

    /// Reply from the reaper actor confirming shutdown, tagged with the reaper pid.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsReaperReply {
        WsReaperStopped(Pid<WsReaperMsg>),
    }

    /// Tracked resource record for one active server connection actor.
    pub struct WsConnTrack {
        pub cfd: i64,
        pub writer: Option<Pid<WsWriterCmd>>,
        pub reader: Option<Pid<WsReaderCmd>>,
    }

    pub fn make_wsconntrack(cfd: i64, writer: Option<Pid<WsWriterCmd>>, reader: Option<Pid<WsReaderCmd>>) -> WsConnTrack {
        WsConnTrack { cfd, writer, reader }
    }

    /// Actors the reaper killed and still owes a 'down notice, kept one map per protocol so every
    /// tracked handle keeps its own invariant message type.
    pub struct WsPendingDowns {
        pub conns: HashMap<Pid<WsConnReply>, bool>,
        pub writers: HashMap<Pid<WsWriterCmd>, bool>,
        pub readers: HashMap<Pid<WsReaderCmd>, bool>,
    }

    pub fn make_wspendingdowns(conns: HashMap<Pid<WsConnReply>, bool>, writers: HashMap<Pid<WsWriterCmd>, bool>, readers: HashMap<Pid<WsReaderCmd>, bool>) -> WsPendingDowns {
        WsPendingDowns { conns, writers, readers }
    }

    /// Result of reading one raw WebSocket frame from the buffered TCP stream at cursor (next-buf, next-off).
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsFrameRes {
        WsFrameOk(bool, i64, i64, bool, String, String, i64),
        WsFrameProtoErr(i64, String, String, i64),
        WsFrameTimeout(String, i64),
        WsFrameEof,
    }

    /// Result of reading an HTTP Upgrade header block from a socket.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsHdrReadRes {
        WsHdrOk(String, String),
        WsHdrErr(Symbol, String),
    }

    /// Result of gathering at least want bytes from a buffered TCP stream, preserving partial bytes on timeout.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WsExactRes {
        WsExactOk(String),
        WsExactTimeout(String),
        WsExactErr,
    }

    /// In-progress fragmented message state preserved across ws:// receive timeouts.
    pub struct WsFragState {
        pub op: i64,
        pub total_len: i64,
        pub parts: Vec<String>,
        pub count: i64,
    }

    pub fn make_wsfragstate(op: i64, total_len: i64, parts: Vec<String>, count: i64) -> WsFragState {
        WsFragState { op, total_len, parts, count }
    }

    /// One-slot auto-Pong credit window for ws:// reader (mirrors WssRd pong-out/pong-pend, RFC 6455 5.5.3).
    pub struct WsPongWin {
        pub out: bool,
        pub pend: Option<String>,
    }

    pub fn make_wspongwin(out: bool, pend: Option<String>) -> WsPongWin {
        WsPongWin { out, pend }
    }

    /// Outcome of one ws-read-message-loop invocation: decoded message, leftover cursor, fragment state, pong window, and terminal flag.
    pub struct WsReadStep {
        pub msg: Option<WsMessage>,
        pub next_buf: String,
        pub next_off: i64,
        pub frag: WsFragState,
        pub pong: WsPongWin,
        pub terminal: bool,
    }

    pub fn make_wsreadstep(msg: Option<WsMessage>, next_buf: String, next_off: i64, frag: WsFragState, pong: WsPongWin, terminal: bool) -> WsReadStep {
        WsReadStep { msg, next_buf, next_off, frag, pong, terminal }
    }

    /// Compute the raw 20-byte SHA-1 digest of msg (RFC 3174).
    pub fn acr_ws_sha1(msg: String) -> String {
        wire::acr_ws_sha1(msg)
    }

    /// Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
    pub fn acr_ws_base64_encode(data: String) -> String {
        wire::acr_ws_base64_encode(data)
    }

    /// Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
    pub fn acr_ws_accept_key(client_key: String) -> String {
        wire::acr_ws_accept_key(client_key)
    }

    /// Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
    // !caps: !fs-ro
    pub fn acr_ws_rand_bytes(n: i64) -> String {
        wire::acr_ws_rand_bytes(n)
    }

    /// Return the last n bytes of s (or all of s when shorter) for O(N) delimiter overlap probing.
    // local
    fn ws_tail(s: String, n: i64) -> String {
        let m = s.len();
        if (m <= n) {
            s
        } else {
            (&s[al_wrap((m - n))..m] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Timeout for the next header read: -1 (wait forever) for the infinite deadline -1, 0 once it expired.
    // local
    // !caps: !io
    fn ws_hdr_ms_left(deadline_ns: i64) -> i64 {
        if (deadline_ns < 0) {
            -1
        } else {
            wss_ms_left(deadline_ns)
        }
    }

    /// Split a completed HTTP Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
    // local
    fn ws_hdr_split(full: String, idx: i64, max_bytes: i64) -> WsHdrReadRes {
        if (idx > max_bytes) {
            acr_ws::WsHdrReadRes::WsHdrErr(sym("too-large"), "header too large")
        } else {
            let after = al_wrap((idx + 4));
            let flen = full.len();
            acr_ws::WsHdrReadRes::WsHdrOk(
                (&full[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                if (after == flen) {
                    ""
                } else {
                    (&full[after..flen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            )
        }
    }

    /// O(N) gather loop behind read-http-hdr-block: accumulates chunks in parts and probes only (tail + chunk)
    /// for "\r\n\r\n" under one monotonic deadline-ns (prevents quadratic copying on 1-byte TCP trickles).
    // local
    // !caps: !io
    fn read_http_hdr_gather(fd: i64, parts: Vec<String>, total: i64, tail_2: String, max_bytes: i64, deadline_ns: i64) -> WsHdrReadRes {
        let ms = ws_hdr_ms_left(deadline_ns);
        if (total >= al_wrap((max_bytes + 4))) {
            acr_ws::WsHdrReadRes::WsHdrErr(sym("too-large"), "header too large")
        } else if (ms == 0) {
            acr_ws::WsHdrReadRes::WsHdrErr(sym("timeout"), "header read timeout")
        } else {
            let rem = al_wrap((al_wrap((max_bytes + 4)) - total));
            let want = (if (rem < 4096) { rem } else { 4096 });
            let chunk = net::acr_tcp_read_opt(fd, want, ms);
            if chunk.is_none() {
                acr_ws::WsHdrReadRes::WsHdrErr(sym("timeout"), "header read timeout")
            } else if (chunk.len() == 0) {
                acr_ws::WsHdrReadRes::WsHdrErr(
                    sym("eof"),
                    (if (total == 0) { "unexpected eof" } else { "unexpected eof in headers" })
                )
            } else {
                let probe = (if (tail_2.len() == 0) { chunk } else { concat(tail_2, chunk) });
                let k = string_find(probe, "\r\n\r\n", 0);
                let next_parts = cons(chunk, parts);
                let next_total = al_wrap((total + chunk.len()));
                if (k >= 0) {
                    ws_hdr_split(ws_join_chunks(next_parts), al_wrap((al_wrap((total - tail_2.len())) + k)), max_bytes)
                } else {
                    read_http_hdr_gather(fd, next_parts, next_total, ws_tail(probe, 3), max_bytes, deadline_ns)
                }
            }
        }
    }

    /// Read HTTP headers until "\r\n\r\n" (bounded by max-bytes and one deadline of timeout-ms across all reads,
    /// like the WSS handshake, so a 1-byte trickle cannot hold the handshake open or cause O(N^2) copying).
    // local
    // !caps: !io
    fn read_http_hdr_block(fd: i64, buf: String, max_bytes: i64, timeout_ms: i64, scan_from: i64) -> WsHdrReadRes {
        let blen = buf.len();
        let idx = (if (blen == 0) { -1 } else { string_find(buf, "\r\n\r\n", scan_from) });
        if (idx >= 0) {
            ws_hdr_split(buf, idx, max_bytes)
        } else if (blen >= al_wrap((max_bytes + 4))) {
            acr_ws::WsHdrReadRes::WsHdrErr(sym("too-large"), "header too large")
        } else {
            read_http_hdr_gather(fd, (if (blen == 0) { None } else { vec![buf] }), blen, ws_tail(buf, 3), max_bytes, wss_deadline(timeout_ms))
        }
    }

    /// Return an empty ws:// fragmentation state.
    // local
    fn ws_empty_frag() -> WsFragState {
        make_wsfragstate(0, 0, None, 0)
    }

    /// Return an idle ws:// auto-Pong credit window with no Pong in flight.
    // local
    fn ws_empty_pong() -> WsPongWin {
        make_wspongwin(None, None)
    }

    /// Retire one in-flight ws:// Pong on writer ack: dispatch the latest queued Ping payload if any, unless closed.
    // local
    // !caps: !actors
    fn ws_pong_acked(pw: WsPongWin, writer: Pid<WsWriterCmd>, closed: bool) -> WsPongWin {
        let pending = wspongwin_pend(pw);
        if al_truthy(&(closed)) {
            ws_empty_pong()
        } else if pending.is_none() {
            make_wspongwin(None, None)
        } else {
            wss_post_frame(writer, 10, pending);
            make_wspongwin(true, None)
        }
    }

    /// Non-blockingly drain ready writer acknowledgements in the ws:// reader mailbox to free Pong credit.
    // local
    // !caps: !actors
    fn ws_pong_drain_acks(pw: WsPongWin, writer: Pid<WsWriterCmd>) -> WsPongWin {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                pw
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ws::WsWriterReply::WsWriteAck(_, _, _) => {
                        ws_pong_drain_acks(ws_pong_acked(pw, writer, None), writer)
                    }
                }
            }
        }
    }

    /// Answer a ws:// Ping with at most one in-flight Pong (RFC 6455 5.5.3), never blocking on writer backpressure.
    // local
    // !caps: !actors
    fn ws_queue_pong(pw: WsPongWin, writer: Pid<WsWriterCmd>, payload: String) -> WsPongWin {
        let pw1 = ws_pong_drain_acks(pw, writer);
        if al_truthy(&(wspongwin_out(pw1))) {
            make_wspongwin(true, payload)
        } else {
            wss_post_frame(writer, 10, payload);
            make_wspongwin(true, None)
        }
    }

    /// Join a reversed chunk list into one contiguous byte string.
    // local
    fn ws_join_chunks(chunks: Vec<String>) -> String {
        if chunks.is_none() {
            ""
        } else if tail(chunks).is_none() {
            head(chunks)
        } else {
            bytes_concat(reverse(chunks))
        }
    }

    /// Convert a relative ws:// read timeout-ms to a deadline token: -1 infinite, -2 non-blocking poll (0), or >= 0 ns.
    // local
    // !caps: !io
    fn ws_read_deadline(timeout_ms: i64) -> i64 {
        if (timeout_ms < 0) {
            -1
        } else if (timeout_ms == 0) {
            -2
        } else {
            wss_deadline(timeout_ms)
        }
    }

    /// True when a non-blocking poll (-2) has completed one step or a monotonic deadline-ns has elapsed.
    // local
    // !caps: !io
    fn ws_deadline_expired_p(deadline_ns: i64) -> bool {
        ((deadline_ns == -2) || ((deadline_ns >= 0) && (wss_ms_left(deadline_ns) == 0)))
    }

    /// Read from fd into reversed chunk list until at least want bytes are gathered, preserving all
    /// already-read bytes on timeout. deadline-ns is -1 (infinite), -2 (non-blocking MSG_DONTWAIT), or >= 0.
    // local
    // !caps: !io
    fn read_at_least_more(fd: i64, want: i64, got: i64, deadline_ns: i64, chunks: Vec<String>) -> WsExactRes {
        if (got >= want) {
            acr_ws::WsExactRes::WsExactOk(ws_join_chunks(chunks))
        } else {
            let rem = al_wrap((want - got));
            let ask = (if (rem < 4096) { 4096 } else { (if (rem > 65536) { 65536 } else { rem }) });
            let ms = (if (deadline_ns == -1) { -1 } else { (if (deadline_ns == -2) { 0 } else { wss_ms_left(deadline_ns) }) });
            let chunk = (if ((deadline_ns >= 0) && (ms == 0)) { None } else { net::acr_tcp_read_opt(fd, ask, ms) });
            if chunk.is_none() {
                acr_ws::WsExactRes::WsExactTimeout(ws_join_chunks(chunks))
            } else if (chunk.len() == 0) {
                acr_ws::WsExactRes::WsExactErr
            } else {
                read_at_least_more(fd, want, al_wrap((got + chunk.len())), deadline_ns, cons(chunk, chunks))
            }
        }
    }

    /// Write complete string data to fd within timeout-ms, returning t iff every byte was sent.
    // local
    // !caps: !io
    fn tcp_write_all(fd: i64, data: String, timeout_ms: i64) -> bool {
        let nw = net::acr_tcp_write_opt(fd, data, timeout_ms);
        ((!nw.is_none()) && (nw == data.len()))
    }

    /// Read and validate one RFC 6455 frame from fd + buf[off..) in O(wire) time using wss-parse-frame:
    /// advances off in place without copying the unread remainder, compacting only when more bytes are needed.
    // local
    // !caps: !io
    fn read_one_frame(fd: i64, buf: String, off: i64, is_client: bool, max_frame_bytes: i64, deadline_ns: i64) -> WsFrameRes {
        match wss_parse_frame(buf, off, is_client, max_frame_bytes) {
            acr_ws::WssParse::WssParseFrame(fin, opcode, payload, used) => {
                let off1 = al_wrap((off + used));
                let blen = buf.len();
                if (off1 == blen) {
                    acr_ws::WsFrameRes::WsFrameOk(fin, 0, opcode, None, payload, "", 0)
                } else {
                    acr_ws::WsFrameRes::WsFrameOk(fin, 0, opcode, None, payload, buf, off1)
                }
            }
            acr_ws::WssParse::WssParseErr(code, detail) => {
                acr_ws::WsFrameRes::WsFrameProtoErr(code, detail, buf, off)
            }
            acr_ws::WssParse::WssParseNeed(need) => {
                let blen = buf.len();
                let rest = if (off == 0) {
                    buf
                } else {
                    (&buf[off..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                let rlen = rest.len();
                match read_at_least_more(fd, need, rlen, deadline_ns, (if (rlen == 0) { None } else { vec![rest] })) {
                    acr_ws::WsExactRes::WsExactOk(buf1) => {
                        read_one_frame(fd, buf1, 0, is_client, max_frame_bytes, deadline_ns)
                    }
                    acr_ws::WsExactRes::WsExactTimeout(partial) => {
                        acr_ws::WsFrameRes::WsFrameTimeout(partial, 0)
                    }
                    acr_ws::WsExactRes::WsExactErr => {
                        acr_ws::WsFrameRes::WsFrameEof
                    }
                }
            }
        }
    }

    /// Non-inlinable hook stub rewritten by src/xa_acr_pass.aln to (call.rt (sym rt_acr_pid_alive) p):
    /// registration-free local actor liveness check (no monitor allocation per send/recv).
    // local
    // !caps: !actors
    fn __acr_rt_pid_alive<M>(p: Pid<M>) -> bool {
        let _s = self_();
        if al_eq(p, _s) {
            true
        } else {
            pidp(p)
        }
    }

    /// Discard writer acknowledgements left over from an earlier timed-out request (requests are synchronous).
    // local
    // !caps: !actors
    fn ws_flush_write_acks() -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ws::WsWriterReply::WsWriteAck(_, _, _) => {
                        ws_flush_write_acks()
                    }
                }
            }
        }
    }

    /// Wait up to rem-ms for writer's acknowledgement, checking liveness on doubling slices so a closed or
    /// crashed writer returns nil promptly instead of stalling for 30 s.
    // local
    // !caps: !actors
    fn ws_await_write_ack(writer: Pid<WsWriterCmd>, slice_ms: i64, rem_ms: i64) -> bool {
        if (rem_ms <= 0) {
            None
        } else {
            let w = (if (rem_ms < slice_ms) { rem_ms } else { slice_ms });
            let st = {
                let __xar_msg = recv_timeout(w); // recv-match
                match __xar_msg {
                    None => {
                        sym("wait")
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_ws::WsWriterReply::WsWriteAck(from, ok, _) if (from == writer) => {
                                if al_truthy(&(ok)) {
                                    sym("ok")
                                } else {
                                    sym("fail")
                                }
                            }
                            _ => None
                        }
                    }
                }
            };
            if al_eq(st, sym("ok")) {
                true
            } else if al_eq(st, sym("fail")) {
                None
            } else if al_truthy(&(__acr_rt_pid_alive(writer))) {
                ws_await_write_ack(writer, (if (slice_ms < 500) { al_wrap((slice_ms * 2)) } else { 500 }), al_wrap((rem_ms - w)))
            } else {
                let __xar_msg = recv_timeout(0); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_ws::WsWriterReply::WsWriteAck(from, ok, _) if (from == writer) => {
                                ok
                            }
                            _ => None
                        }
                    }
                }
            }
        }
    }

    /// Synchronously request writer actor to transmit one frame, returning t on success (nil immediately if dead).
    // local
    // !caps: !actors
    fn writer_send_frame(writer: Pid<WsWriterCmd>, opcode: i64, fin: bool, payload: String) -> bool {
        ws_flush_write_acks();
        if (!al_truthy(&(__acr_rt_pid_alive(writer)))) {
            None
        } else {
            let me = self_();
            send(writer, acr_ws::WsWriterCmd::WsWriteFrame(me, opcode, fin, payload));
            ws_await_write_ack(writer, 50, 30000)
        }
    }

    /// Dedicated per-connection writer actor serializing all outgoing frames and close handshake on fd.
    // local
    // !caps: (!io !fs-ro !actors)
    fn ws_writer_loop(fd: i64, is_client: bool, write_tmo: i64, close_sent: bool, fd_closed: bool, owner: Option<Pid<WsConnReply>>) -> Symbol {
        let wself = self_();
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p, reason| ((!owner.is_none()) && (p == owner)))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_eq(reason, sym("normal")) && (!al_truthy(&(fd_closed)))) {
                net::acr_tcp_close(fd);
            }
            sym("owner-down")
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriteFrame(..)) {
            let reply_to = __xar_msg.reply_to;
            let opcode = __xar_msg.opcode;
            let fin = __xar_msg.fin;
            let payload = __xar_msg.payload;
            if (al_truthy(&(close_sent)) || al_truthy(&(fd_closed))) {
                send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, None, true));
                ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)
            } else {
                let mask4 = (if al_truthy(&(is_client)) { acr_ws_rand_bytes(4) } else { "" });
                let wire_2 = wire::encode_ws_frame(opcode, fin, is_client, mask4, payload);
                let ok = tcp_write_all(fd, wire_2, write_tmo);
                send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, ok, None));
                ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)
            }
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriteClose(..)) {
            let reply_to = __xar_msg.reply_to;
            let code = __xar_msg.code;
            let reason = __xar_msg.reason;
            let shutdown_fd = __xar_msg.shutdown_fd;
            let already = close_sent;
            let ok = if (al_truthy(&(close_sent)) || al_truthy(&(fd_closed))) {
                true
            } else {
                {
                    let payload = wire::encode_close_payload(code, reason);
                    let mask4 = (if al_truthy(&(is_client)) { acr_ws_rand_bytes(4) } else { "" });
                    let wire_2 = wire::encode_ws_frame(8, true, is_client, mask4, payload);
                    tcp_write_all(fd, wire_2, write_tmo)
                }
            };
            let _cl = if (al_truthy(&(shutdown_fd)) && (!al_truthy(&(fd_closed)))) {
                net::acr_tcp_close(fd)
            } else {
                None
            };
            let next_closed = (if al_truthy(&(fd_closed)) { fd_closed } else { shutdown_fd });
            send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, ok, already));
            ws_writer_loop(fd, is_client, write_tmo, true, next_closed, owner)
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            if (!al_truthy(&(fd_closed))) {
                net::acr_tcp_close(fd);
            }
            send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, true, true));
            sym("stopped")
        } else {
            ws_writer_loop(fd, is_client, write_tmo, close_sent, fd_closed, owner)
        }
    }

    /// Read one complete WebSocket message (handling fragmentation, credit-bounded auto-Pong on Ping, and
    /// Close reply) under one shared monotonic deadline-ns (-1 = infinite, -2 = non-blocking poll, >= 0 = ns)
    /// so Ping floods or Slowloris frames cannot stretch a receive past its timeout while preserving partial
    /// cursor, fragment state, and in-flight Pong state across timeouts.
    // local
    // !caps: (!io !actors)
    fn ws_read_message_loop(fd: i64, buf: String, off: i64, is_client: bool, max_frame_bytes: i64, deadline_ns: i64, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin) -> WsReadStep {
        let frag_op = wsfragstate_op(frag);
        let frag_len = wsfragstate_total_len(frag);
        let frag_parts = wsfragstate_parts(frag);
        let frag_count = wsfragstate_count(frag);
        match read_one_frame(fd, buf, off, is_client, max_frame_bytes, deadline_ns) {
            acr_ws::WsFrameRes::WsFrameTimeout(partial_buf, partial_off) => {
                make_wsreadstep(None, partial_buf, partial_off, frag, pong, None)
            }
            acr_ws::WsFrameRes::WsFrameEof => {
                make_wsreadstep(None, "", 0, ws_empty_frag(), ws_empty_pong(), true)
            }
            acr_ws::WsFrameRes::WsFrameProtoErr(code, detail, buf1, off1) => {
                wss_post_close(writer, code, detail, None);
                make_wsreadstep(
                    make_wsmessage(sym("error"), detail, code),
                    buf1,
                    off1,
                    ws_empty_frag(),
                    ws_empty_pong(),
                    true
                )
            }
            acr_ws::WsFrameRes::WsFrameOk(fin, _rsv, opcode, _masked, payload, buf1, off1) => {
                if (opcode == 9) {
                    let pong1 = ws_queue_pong(pong, writer, payload);
                    if al_truthy(&(ws_deadline_expired_p(deadline_ns))) {
                        make_wsreadstep(None, buf1, off1, frag, pong1, None)
                    } else {
                        ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag, pong1)
                    }
                } else if (opcode == 10) {
                    if (frag_op > 0) {
                        if al_truthy(&(ws_deadline_expired_p(deadline_ns))) {
                            make_wsreadstep(None, buf1, off1, frag, pong, None)
                        } else {
                            ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag, pong)
                        }
                    } else {
                        make_wsreadstep(make_wsmessage(sym("pong"), payload, 0), buf1, off1, ws_empty_frag(), pong, None)
                    }
                } else if (opcode == 8) {
                    let plen = payload.len();
                    if (plen == 0) {
                        wss_post_close(writer, 0, "", None);
                        make_wsreadstep(
                            make_wsmessage(sym("close"), "", 1005),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else if (plen == 1) {
                        wss_post_close(writer, 1002, "invalid close payload length", None);
                        make_wsreadstep(
                            make_wsmessage(sym("error"), "invalid close payload length", 1002),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else {
                        let code = wire::u16_be_at(payload, 0);
                        let reason = if (plen > 2) {
                            (&payload[2..plen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                        } else {
                            ""
                        };
                        if (!al_truthy(&(wire::ws_valid_close_code_p(code)))) {
                            wss_post_close(writer, 1002, "invalid close status code", None);
                            make_wsreadstep(
                                make_wsmessage(sym("error"), "invalid close status code", 1002),
                                buf1,
                                off1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            )
                        } else if (!al_truthy(&(wire::ws_valid_utf8_p(reason)))) {
                            wss_post_close(writer, 1007, "invalid UTF-8 in close reason", None);
                            make_wsreadstep(
                                make_wsmessage(sym("error"), "invalid UTF-8 in close reason", 1007),
                                buf1,
                                off1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            )
                        } else {
                            wss_post_close(writer, code, reason, None);
                            make_wsreadstep(
                                make_wsmessage(sym("close"), reason, code),
                                buf1,
                                off1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            )
                        }
                    }
                } else if (opcode == 0) {
                    if (frag_op == 0) {
                        wss_post_close(writer, 1002, "unexpected continuation frame", None);
                        make_wsreadstep(
                            make_wsmessage(sym("error"), "unexpected continuation frame", 1002),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else if (payload.len() > al_wrap((max_frame_bytes - frag_len))) {
                        wss_post_close(writer, 1009, "fragmented message exceeds max-frame-bytes", None);
                        make_wsreadstep(
                            make_wsmessage(sym("error"), "fragmented message exceeds max-frame-bytes", 1009),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else if (frag_count >= wss_max_fragments()) {
                        wss_post_close(writer, 1009, "fragmented message has too many frames", None);
                        make_wsreadstep(
                            make_wsmessage(sym("error"), "fragmented message has too many frames", 1009),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else {
                        let parts1 = (if (payload.len() == 0) { frag_parts } else { cons(payload, frag_parts) });
                        let frag1 = make_wsfragstate(frag_op, al_wrap((frag_len + payload.len())), parts1, al_wrap((frag_count + 1)));
                        if al_truthy(&(fin)) {
                            let full = bytes_concat(reverse(parts1));
                            if ((frag_op == 1) && (!al_truthy(&(wire::ws_valid_utf8_p(full))))) {
                                wss_post_close(writer, 1007, "invalid UTF-8 in text message", None);
                                make_wsreadstep(
                                    make_wsmessage(sym("error"), "invalid UTF-8 in text message", 1007),
                                    buf1,
                                    off1,
                                    ws_empty_frag(),
                                    ws_empty_pong(),
                                    true
                                )
                            } else {
                                let kind = (if (frag_op == 1) { sym("text") } else { sym("binary") });
                                make_wsreadstep(make_wsmessage(kind, full, 0), buf1, off1, ws_empty_frag(), pong, None)
                            }
                        } else if al_truthy(&(ws_deadline_expired_p(deadline_ns))) {
                            make_wsreadstep(None, buf1, off1, frag1, pong, None)
                        } else {
                            ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag1, pong)
                        }
                    }
                } else {
                    if (frag_op > 0) {
                        wss_post_close(writer, 1002, "data frame interleaved in fragmented message", None);
                        make_wsreadstep(
                            make_wsmessage(sym("error"), "data frame interleaved in fragmented message", 1002),
                            buf1,
                            off1,
                            ws_empty_frag(),
                            ws_empty_pong(),
                            true
                        )
                    } else if al_truthy(&(fin)) {
                        if ((opcode == 1) && (!al_truthy(&(wire::ws_valid_utf8_p(payload))))) {
                            wss_post_close(writer, 1007, "invalid UTF-8 in text frame", None);
                            make_wsreadstep(
                                make_wsmessage(sym("error"), "invalid UTF-8 in text frame", 1007),
                                buf1,
                                off1,
                                ws_empty_frag(),
                                ws_empty_pong(),
                                true
                            )
                        } else {
                            let kind = (if (opcode == 1) { sym("text") } else { sym("binary") });
                            make_wsreadstep(make_wsmessage(kind, payload, 0), buf1, off1, ws_empty_frag(), pong, None)
                        }
                    } else {
                        let frag1 = make_wsfragstate(
                            opcode,
                            payload.len(),
                            (if (payload.len() == 0) { None } else { vec![payload] }),
                            1
                        );
                        if al_truthy(&(ws_deadline_expired_p(deadline_ns))) {
                            make_wsreadstep(None, buf1, off1, frag1, pong, None)
                        } else {
                            ws_read_message_loop(fd, buf1, off1, is_client, max_frame_bytes, deadline_ns, writer, frag1, pong)
                        }
                    }
                }
            }
        }
    }

    /// After this side sent Close, keep reading (discarding in-flight data and Pong messages) until the
    /// peer's Close, a protocol error, EOF, or the shared deadline; returns the terminating message or nil.
    // local
    // !caps: (!io !actors)
    fn ws_drain_close_loop(fd: i64, buf: String, off: i64, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin, deadline_ns: i64) -> Option<WsMessage> {
        if (ws_hdr_ms_left(deadline_ns) == 0) {
            None
        } else {
            let step = ws_read_message_loop(fd, buf, off, is_client, max_frame_bytes, deadline_ns, writer, frag, pong);
            let msg = wsreadstep_msg(step);
            if (msg.is_none() || al_truthy(&(wsreadstep_terminal(step)))) {
                msg
            } else if (al_eq(wsmessage_kind(msg), sym("close")) || al_eq(wsmessage_kind(msg), sym("error"))) {
                msg
            } else {
                ws_drain_close_loop(fd, wsreadstep_next_buf(step), wsreadstep_next_off(step), is_client, max_frame_bytes, writer, wsreadstep_frag(step), wsreadstep_pong(step), deadline_ns)
            }
        }
    }

    /// Dedicated per-connection reader actor owning the leftover byte cursor, reassembly state, and Pong window.
    /// Retires in-flight auto-Pong acknowledgements between reads so Pong bursts never backpressure the reader.
    // local
    // !caps: (!io !actors)
    fn ws_reader_loop(fd: i64, buf: String, off: i64, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, frag: WsFragState, pong: WsPongWin, closed: bool, owner: Option<Pid<WsConnReply>>) -> Symbol {
        let rself = self_();
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| ((!owner.is_none()) && (p == owner)))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("owner-down")
        } else if matches!(__xar_msg, acr_ws::WsWriterReply::WsWriteAck(..)) {
            ws_reader_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, ws_pong_acked(pong, writer, closed), closed, owner)
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReadMsg(..)) {
            let reply_to = __xar_msg.reply_to;
            let timeout_ms = __xar_msg.timeout_ms;
            if al_truthy(&(closed)) {
                send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, None));
                ws_reader_loop(fd, "", 0, is_client, max_frame_bytes, writer, ws_empty_frag(), ws_empty_pong(), true, owner)
            } else {
                let step = ws_read_message_loop(fd, buf, off, is_client, max_frame_bytes, ws_read_deadline(timeout_ms), writer, frag, pong);
                let msg = wsreadstep_msg(step);
                let buf1 = wsreadstep_next_buf(step);
                let off1 = wsreadstep_next_off(step);
                let frag1 = wsreadstep_frag(step);
                let pong1 = wsreadstep_pong(step);
                let is_term = wsreadstep_terminal(step);
                send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, msg));
                ws_reader_loop(fd, (if al_truthy(&(is_term)) { "" } else { buf1 }), (if al_truthy(&(is_term)) { 0 } else { off1 }), is_client, max_frame_bytes, writer, (if al_truthy(&(is_term)) { ws_empty_frag() } else { frag1 }), (if al_truthy(&(is_term)) { ws_empty_pong() } else { pong1 }), is_term, owner)
            }
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReaderDrainClose(..)) {
            let reply_to = __xar_msg.reply_to;
            let timeout_ms = __xar_msg.timeout_ms;
            if al_truthy(&(closed)) {
                send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, None));
                sym("stopped")
            } else {
                let msg = ws_drain_close_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, pong, wss_deadline(timeout_ms));
                send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, msg));
                sym("stopped")
            }
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReaderStop(..)) {
            let reply_to = __xar_msg.reply_to;
            send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, None));
            sym("stopped")
        } else {
            ws_reader_loop(fd, buf, off, is_client, max_frame_bytes, writer, frag, pong, closed, owner)
        }
    }

    /// Construct a WsConn spawning its dedicated writer and reader green actors (monitoring owner when set).
    // local
    // !caps: (!io !fs-ro !actors)
    fn ws_make_conn(fd: i64, is_client: bool, opts: WsOpts, leftover: String, path: String, headers: HashMap<String, String>, owner: Option<Pid<WsConnReply>>) -> WsConn {
        let max_fb = wsopts_max_frame_bytes(opts);
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let wr_tmo = wsopts_write_timeout_ms(opts);
        let writer = spawn(
            (|| {
                if (!owner.is_none()) {
                    monitor(owner);
                }
                ws_writer_loop(fd, is_client, wr_tmo, None, None, owner)
            }),
            None
        );
        let reader = spawn(
            (|| {
                if (!owner.is_none()) {
                    monitor(owner);
                }
                ws_reader_loop(fd, leftover, 0, is_client, max_fb, writer, ws_empty_frag(), ws_empty_pong(), None, owner)
            }),
            None
        );
        make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers)
    }

    /// Return default WebSocket options (4 MiB max frame/message size, 30s read, 15s write, 200ms accept poll).
    pub fn acr_ws_default_opts() -> WsOpts {
        make_wsopts(4194304, 30000, 15000, 200)
    }

    /// Send an HTTP error response on a failed WebSocket Upgrade handshake.
    // local
    // !caps: !io
    fn send_upgrade_reject(fd: i64, status_line: String, body: String, tmo: i64) -> bool {
        let wire_2 = concat(status_line, "Content-Type: text/plain\r\n", "Content-Length: ", body.len().to_string(), "\r\n", "Connection: close\r\n\r\n", body);
        tcp_write_all(fd, wire_2, tmo)
    }

    /// Validate an HTTP/1.1 Upgrade request line "GET <path> HTTP/1.1", returning (? path).
    // local
    fn parse_ws_req_line(line: String) -> Option<String> {
        let sp1 = bytes_find_byte(line, 0, 32);
        if (sp1 <= 0) {
            None
        } else {
            let sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32);
            if ((sp2 <= al_wrap((sp1 + 1))) || (al_wrap((sp2 + 1)) >= line.len())) {
                None
            } else {
                let method = (&line[0..sp1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let target = (&line[al_wrap((sp1 + 1))..sp2] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let ver = (&line[al_wrap((sp2 + 1))..line.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                if ((method == "GET") && (ver == "HTTP/1.1") && al_truthy(&(wire::wire_atom_p(target)))) {
                    target
                } else {
                    None
                }
            }
        }
    }

    /// Return t if Host header value is a non-empty, OWS-trimmed, valid RFC 9110 host[:port].
    // local
    fn ws_valid_host_p(host: String) -> bool {
        let trimmed = wire::trim_ows(host);
        if (trimmed.len() > 0) {
            (if (trimmed == host) { h1x::valid_host_value_p(trimmed) } else { None })
        } else {
            None
        }
    }

    /// Bind path and hdrs from a parsed HTTP/1.1 Upgrade request head (hdrs is nil unless the request line and
    /// framing are valid), then evaluate body. Shared by the plain-TCP and TLS server upgrades.
    // macro
    pub fn ws_with_req_head(block: Val, path: Val, hdrs: Val, body: Val) -> Val {
        vec![sym("let*"), vec![vec![sym("blen"), vec![sym("len"), block]], vec![sym("first-crlf"), vec![sym("string-find"), block, "\r\n", 0]], vec![sym("rline"), vec![sym("if"), vec![sym("fx>="), sym("first-crlf"), 0], vec![sym("sub"), block, 0, sym("first-crlf")], block]], vec![sym("hdr-start"), vec![sym("if"), vec![sym("fx>="), sym("first-crlf"), 0], vec![sym("fx+"), sym("first-crlf"), 2], sym("blen")]], vec![path, vec![sym("if"), vec![sym("wire/head-framing-ok-p"), block], vec![sym("parse-ws-req-line"), sym("rline")], None]], vec![hdrs, vec![sym("if"), vec![sym("null"), path], None, vec![sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), vec![sym("map")]]]]], body]
    }

    /// Bind hdrs from a parsed HTTP/1.1 101 response head (nil unless status line and framing are valid), then
    /// evaluate body. Shared by the plain-TCP and TLS clients.
    // macro
    pub fn ws_with_resp_head(block: Val, hdrs: Val, body: Val) -> Val {
        vec![sym("let*"), vec![vec![sym("blen"), vec![sym("len"), block]], vec![sym("first-crlf"), vec![sym("string-find"), block, "\r\n", 0]], vec![sym("sline"), vec![sym("if"), vec![sym("fx>="), sym("first-crlf"), 0], vec![sym("sub"), block, 0, sym("first-crlf")], block]], vec![sym("hdr-start"), vec![sym("if"), vec![sym("fx>="), sym("first-crlf"), 0], vec![sym("fx+"), sym("first-crlf"), 2], sym("blen")]], vec![hdrs, vec![sym("if"), vec![sym("and"), vec![sym("wire/head-framing-ok-p"), block], vec![sym("ws-status-101-p"), sym("sline")]], vec![sym("wire/parse-headers-loop"), block, sym("hdr-start"), sym("blen"), vec![sym("map")]], None]]], body]
    }

    /// True when an HTTP/1.1 Upgrade request carries Transfer-Encoding or a non-zero/duplicate Content-Length
    /// (RFC 9112 / RFC 6455 request smuggling: body bytes would otherwise be parsed as WebSocket frames).
    // local
    fn ws_req_body_framing_p(hdrs: HashMap<String, String>) -> bool {
        (
            hdrs.contains_key("transfer-encoding") ||
            (hdrs.contains_key("content-length") && (!(hdrs.get("content-length") == "0")))
        )
    }

    /// Validate the Upgrade request in order: request line, body framing, version, then headers.
    /// Run the matching rejection and return nil, or run the success form.
    // macro
    pub fn ws_upgrade_dispatch(path: Val, hdrs: Val, bad_req: Val, bad_ver: Val, bad_hdrs: Val, ok: Val) -> Val {
        vec![sym("cond"), vec![vec![sym("or"), vec![sym("null"), path], vec![sym("null"), hdrs], vec![sym("ws-req-body-framing-p"), hdrs]], bad_req, None], vec![vec![sym("not"), vec![sym("equal"), vec![sym("get-or"), hdrs, "sec-websocket-version", ""], "13"]], bad_ver, None], vec![vec![sym("not"), vec![sym("and"), vec![sym("ws-valid-host-p"), vec![sym("get-or"), hdrs, "host", ""]], vec![sym("wire/header-has-token-ci"), vec![sym("get-or"), hdrs, "upgrade", ""], "websocket"], vec![sym("wire/header-has-token-ci"), vec![sym("get-or"), hdrs, "connection", ""], "upgrade"], vec![sym("wire/ws-valid-client-key-p"), vec![sym("get-or"), hdrs, "sec-websocket-key", ""]]]], bad_hdrs, None], vec![true, ok]]
    }

    /// The 101 Switching Protocols response wire text carrying the computed accept value.
    // macro
    pub fn ws_101_wire(accept: Val) -> Val {
        vec![sym("cat"), "HTTP/1.1 101 Switching Protocols\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Accept: ", accept, "\r\n\r\n"]
    }

    /// The client Upgrade request for host:port at req-path with key ws-key (bracketing raw IPv6 literals).
    // macro
    pub fn ws_client_req_wire(req_path: Val, host: Val, port: Val, ws_key: Val) -> Val {
        vec![sym("let"), vec![vec![sym("host-hdr#"), vec![sym("if"), vec![sym("and"), vec![sym("fx>"), vec![sym("len"), host], 0], vec![sym("fx>="), vec![sym("bytes-find-byte"), host, 0, 58], 0], vec![sym("not"), vec![sym("fx="), vec![sym("byte"), host, 0], 91]]], vec![sym("cat"), "[", host, "]"], host]]], vec![sym("cat"), "GET ", req_path, " HTTP/1.1\r\n", "Host: ", sym("host-hdr#"), ":", vec![sym("str"), port], "\r\n", "Upgrade: websocket\r\n", "Connection: Upgrade\r\n", "Sec-WebSocket-Key: ", ws_key, "\r\n", "Sec-WebSocket-Version: 13\r\n\r\n"]]
    }

    /// t when the parsed 101 response hdrs is non-nil, carries no forbidden 1xx body framing headers
    /// (RFC 9112 Section 6.1/6.3), upgrades to websocket, offers neither a subprotocol nor an extension
    /// (the client offered none), and carries the exact expected Sec-WebSocket-Accept.
    // macro
    pub fn ws_client_resp_ok_p(hdrs: Val, expected_accept: Val) -> Val {
        vec![sym("and"), vec![sym("not"), vec![sym("null"), hdrs]], vec![sym("not"), vec![sym("has"), hdrs, "transfer-encoding"]], vec![sym("not"), vec![sym("has"), hdrs, "content-length"]], vec![sym("wire/header-has-token-ci"), vec![sym("get-or"), hdrs, "upgrade", ""], "websocket"], vec![sym("wire/header-has-token-ci"), vec![sym("get-or"), hdrs, "connection", ""], "upgrade"], vec![sym("not"), vec![sym("has"), hdrs, "sec-websocket-protocol"]], vec![sym("not"), vec![sym("has"), hdrs, "sec-websocket-extensions"]], vec![sym("wire/bytes-ct-eq"), vec![sym("get-or"), hdrs, "sec-websocket-accept", ""], expected_accept]]
    }

    /// Internal HTTP/1.1 Upgrade handshake allowing server connections to bind reader/writer lifetime to owner.
    // local
    // !caps: (!io !fs-ro !actors)
    fn ws_upgrade_impl(fd: i64, opts: WsOpts, owner: Option<Pid<WsConnReply>>) -> Option<WsConn> {
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let wr_tmo = wsopts_write_timeout_ms(opts);
        match read_http_hdr_block(fd, "", 16384, rd_tmo, 0) {
            acr_ws::WsHdrReadRes::WsHdrErr(_, _) => {
                None
            }
            acr_ws::WsHdrReadRes::WsHdrOk(block, rest) => {
                ws_with_req_head(block, path, hdrs, ws_upgrade_dispatch(path, hdrs, send_upgrade_reject(fd, "HTTP/1.1 400 Bad Request\r\n", "Bad WebSocket Upgrade Request", wr_tmo), send_upgrade_reject(fd, "HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Unsupported WebSocket Version", wr_tmo), send_upgrade_reject(fd, "HTTP/1.1 400 Bad Request\r\n", "Missing or Invalid WebSocket Headers", wr_tmo), {
                    let accept = acr_ws_accept_key(hdrs.get("sec-websocket-key"));
                    let resp = ws_101_wire(accept);
                    if (!(al_truthy(&(tcp_write_all(fd, resp, wr_tmo))))) {
                        None
                    } else {
                        ws_make_conn(fd, None, opts, rest, path, hdrs, owner)
                    }
                }))
            }
        }
    }

    /// Upgrade an already-accepted TCP socket fd via RFC 6455 HTTP/1.1 Upgrade handshake.
    /// Returns WsConn on success, or sends 400/426 and returns nil on invalid handshake.
    // !caps: (!io !fs-ro !actors)
    pub fn acr_ws_upgrade(fd: i64, opts: WsOpts) -> Option<WsConn> {
        ws_upgrade_impl(fd, opts, None)
    }

    /// Validate HTTP/1.1 101 Switching Protocols response status line, rejecting CTL/DEL bytes in the reason phrase.
    // local
    fn ws_status_101_p(line: String) -> bool {
        let sp1 = bytes_find_byte(line, 0, 32);
        if (sp1 <= 0) {
            None
        } else {
            let ver = (&line[0..sp1] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            let sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32);
            let code = if (sp2 >= 0) {
                (&line[al_wrap((sp1 + 1))..sp2] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                (&line[al_wrap((sp1 + 1))..line.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            if (ver == "HTTP/1.1") {
                if (code == "101") {
                    (if (sp2 < 0) { true } else { h1x::all_field_bytes_loop(line, al_wrap((sp2 + 1)), line.len()) })
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Connect as a WebSocket client to host:port at path with custom WsOpts.
    /// Generates a cryptographic 16-byte Sec-WebSocket-Key and verifies 101 + Sec-WebSocket-Accept exact match.
    // !caps: (!io !fs-ro !actors)
    pub fn acr_ws_connect_opts(host: String, port: i64, path: String, opts: WsOpts) -> Option<WsConn> {
        let req_path = (if (path.len() > 0) { path } else { "/" });
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let wr_tmo = wsopts_write_timeout_ms(opts);
        if (!(al_truthy(&(wire::wire_atom_p(host))) && al_truthy(&(wire::wire_atom_p(req_path))))) {
            None
        } else {
            let fd = net::acr_tcp_connect_opt(host, port, rd_tmo);
            if fd.is_none() {
                None
            } else {
                let nonce16 = acr_ws_rand_bytes(16);
                let ws_key = acr_ws_base64_encode(nonce16);
                let expected_accept = acr_ws_accept_key(ws_key);
                let req = ws_client_req_wire(req_path, host, port, ws_key);
                if (!(al_truthy(&(tcp_write_all(fd, req, wr_tmo))))) {
                    net::acr_tcp_close(fd);
                    None
                } else {
                    match read_http_hdr_block(fd, "", 16384, rd_tmo, 0) {
                        acr_ws::WsHdrReadRes::WsHdrErr(_, _) => {
                            net::acr_tcp_close(fd);
                            None
                        }
                        acr_ws::WsHdrReadRes::WsHdrOk(block, rest) => {
                            ws_with_resp_head(block, hdrs, if al_truthy(&(ws_client_resp_ok_p(hdrs, expected_accept))) {
                                ws_make_conn(fd, true, opts, rest, req_path, hdrs, None)
                            } else {
                                {
                                    net::acr_tcp_close(fd);
                                    None
                                }
                            })
                        }
                    }
                }
            }
        }
    }

    /// Connect as a WebSocket client to host:port at path using default WsOpts.
    // !caps: (!io !fs-ro !actors)
    pub fn acr_ws_connect(host: String, port: i64, path: String) -> Option<WsConn> {
        acr_ws_connect_opts(host, port, path, acr_ws_default_opts())
    }

    /// Send a complete RFC 6455 text frame (opcode 0x1, FIN=1), rejecting invalid UTF-8 and returning t on success.
    // !caps: !actors
    pub fn acr_ws_send_text(conn: WsConn, text: String) -> bool {
        if (!al_truthy(&(wire::ws_valid_utf8_p(text)))) {
            None
        } else {
            writer_send_frame(wsconn_writer(conn), 1, true, text)
        }
    }

    /// Send a complete RFC 6455 binary frame (opcode 0x2, FIN=1), returning t on success.
    // !caps: !actors
    pub fn acr_ws_send_binary(conn: WsConn, data: String) -> bool {
        writer_send_frame(wsconn_writer(conn), 2, true, data)
    }

    /// Send an individual data or continuation frame (opcode 0x0/0x1/0x2, explicit fin flag).
    // !caps: !actors
    pub fn acr_ws_send_fragment(conn: WsConn, opcode: i64, fin: bool, payload: String) -> bool {
        if (!((opcode == 0) || (opcode == 1) || (opcode == 2))) {
            None
        } else if ((opcode == 1) && al_truthy(&(fin)) && (!al_truthy(&(wire::ws_valid_utf8_p(payload))))) {
            None
        } else {
            writer_send_frame(wsconn_writer(conn), opcode, fin, payload)
        }
    }

    /// Send an RFC 6455 Ping control frame (opcode 0x9, payload <= 125 bytes), returning t on success.
    // !caps: !actors
    pub fn acr_ws_ping(conn: WsConn, payload: String) -> bool {
        if (payload.len() > 125) {
            None
        } else {
            writer_send_frame(wsconn_writer(conn), 9, true, payload)
        }
    }

    /// Discard reader answers left over from an earlier call; receives are synchronous, so none are current.
    // local
    // !caps: !actors
    fn ws_flush_read_answers() -> bool {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_ws::WsReaderReply::WsReadAns(_, _) => {
                        ws_flush_read_answers()
                    }
                }
            }
        }
    }

    /// Retire a reader that missed its answer deadline: kill it, wait for its 'down so it can send nothing
    /// more, then drop any answer it sent meanwhile, so a late answer can never satisfy a later receive.
    // local
    // !caps: !actors
    fn ws_abandon_reader(reader: Pid<WsReaderCmd>) -> bool {
        monitor(reader);
        sup::exit_actor(reader, sym("kill"));
        {
            let __xar_msg = recv_timeout(1000); // recv-match
            match __xar_msg {
                None => {
                    None;
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == reader))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true;
                    }
                }
            }
        }
        ws_flush_read_answers()
    }

    /// Wait indefinitely for reader's answer, checking liveness on doubling slices so a closed/dead reader never hangs.
    // local
    // !caps: !actors
    fn ws_await_read_inf(reader: Pid<WsReaderCmd>, slice_ms: i64) -> Option<WsMessage> {
        let got = {
            let __xar_msg = recv_timeout(slice_ms); // recv-match
            match __xar_msg {
                None => {
                    cons(None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WsReaderReply::WsReadAns(from, msg) if (from == reader) => {
                            cons(true, msg)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if al_truthy(&(__acr_rt_pid_alive(reader))) {
            ws_await_read_inf(reader, (if (slice_ms < 500) { al_wrap((slice_ms * 2)) } else { 1000 }))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WsReaderReply::WsReadAns(from, msg) if (from == reader) => {
                            msg
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Wait up to rem-ms for reader's answer, returning nil promptly if reader exits and abandoning it on deadline miss.
    // local
    // !caps: !actors
    fn ws_await_read_bounded(reader: Pid<WsReaderCmd>, slice_ms: i64, rem_ms: i64) -> Option<WsMessage> {
        if (rem_ms <= 0) {
            ws_abandon_reader(reader);
            None
        } else {
            let w = (if (rem_ms < slice_ms) { rem_ms } else { slice_ms });
            let got = {
                let __xar_msg = recv_timeout(w); // recv-match
                match __xar_msg {
                    None => {
                        cons(None, None)
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_ws::WsReaderReply::WsReadAns(from, msg) if (from == reader) => {
                                cons(true, msg)
                            }
                            _ => None
                        }
                    }
                }
            };
            if al_truthy(&(head(got))) {
                tail(got)
            } else if (al_wrap((rem_ms - w)) <= 0) {
                ws_abandon_reader(reader);
                None
            } else if al_truthy(&(__acr_rt_pid_alive(reader))) {
                ws_await_read_bounded(reader, (if (slice_ms < 500) { al_wrap((slice_ms * 2)) } else { 1000 }), al_wrap((rem_ms - w)))
            } else {
                let __xar_msg = recv_timeout(0); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_ws::WsReaderReply::WsReadAns(from, msg) if (from == reader) => {
                                msg
                            }
                            _ => None
                        }
                    }
                }
            }
        }
    }

    /// Receive the next WebSocket message with explicit timeout-ms (handling fragmentation and Ping->Pong).
    /// Values < 0 or > 1e12 ms wait until a message arrives or the reader exits, 0 polls non-blockingly, and
    /// other values return nil on timeout (killing an unresponsive reader after timeout-ms + 5 s).
    // !caps: !actors
    pub fn acr_ws_recv_timeout(conn: WsConn, timeout_ms: i64) -> Option<WsMessage> {
        let me = self_();
        let reader = wsconn_reader(conn);
        ws_flush_read_answers();
        if (!al_truthy(&(__acr_rt_pid_alive(reader)))) {
            None
        } else {
            send(reader, acr_ws::WsReaderCmd::WsReadMsg(me, timeout_ms));
            if ((timeout_ms < 0) || (timeout_ms > 1000000000000)) {
                ws_await_read_inf(reader, 50)
            } else {
                ws_await_read_bounded(reader, 50, al_wrap((timeout_ms + 5000)))
            }
        }
    }

    /// Receive the next WebSocket message using the connection's configured read timeout.
    // !caps: !actors
    pub fn acr_ws_recv(conn: WsConn) -> Option<WsMessage> {
        acr_ws_recv_timeout(conn, wsconn_timeout_ms(conn))
    }

    /// Abandon a wedged Close handshake: kill the reader (and with it any TLS pump) and queue WsWriterStop,
    /// which the writer runs as soon as its bounded in-progress write returns, closing the socket exactly once.
    // local
    // !caps: !actors
    fn ws_force_teardown(conn: WsConn) -> bool {
        let me = self_();
        let writer = wsconn_writer(conn);
        let reader = wsconn_reader(conn);
        sup::exit_actor(reader, sym("kill"));
        send(writer, acr_ws::WsWriterCmd::WsWriterStop(me));
        {
            let __xar_msg = recv_timeout(1000); // recv-match
            match __xar_msg {
                None => {
                    None;
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == reader))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true;
                    }
                }
            }
        }
        ws_flush_read_answers()
    }

    /// Perform a clean, idempotent RFC 6455 Close handshake (validating UTF-8 reason and wire close code),
    /// stop helper actors, drain monitor notices, and close fd. Returns nil for an invalid code/reason or
    /// when the writer could not finish within 5 s (the connection is then torn down forcibly).
    // !caps: !actors
    pub fn acr_ws_close(conn: WsConn, code: i64, reason: String) -> bool {
        if ((!al_truthy(&(wire::ws_valid_utf8_p(reason)))) ||
            ((code <= 0) && (reason.len() > 0)) ||
            ((code > 0) && (!al_truthy(&(wire::ws_valid_close_code_p(code)))))) {
            None
        } else {
            let me = self_();
            let writer = wsconn_writer(conn);
            let reader = wsconn_reader(conn);
            ws_flush_read_answers();
            ws_flush_write_acks();
            monitor(writer);
            monitor(reader);
            send(writer, acr_ws::WsWriterCmd::WsWriteClose(me, code, reason, None));
            let w_state = {
                let __xar_msg = recv_timeout(5000); // recv-match
                match __xar_msg {
                    None => {
                        sym("timeout")
                    }
                    Some(__xar_m) => {
                        if (matches!(__xar_m, acr_ws::WsWriterReply::WsWriteAck(..)) &&
                            (|from, already| (from == writer))(__xar_m.from, __xar_m.already_closed)) {
                            let from = __xar_m.from;
                            let already = __xar_m.already_closed;
                            if al_truthy(&(already)) {
                                sym("already")
                            } else {
                                sym("sent")
                            }
                        } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                            (|p| (p == writer))(head(tail(__xar_m)))) {
                            let p = head(tail(__xar_m));
                            sym("dead")
                        } else {
                            None
                        }
                    }
                }
            };
            if al_eq(w_state, sym("dead")) {
                {
                    let __xar_msg = recv_timeout(50); // recv-match
                    match __xar_msg {
                        None => {
                            true;
                        }
                        Some(__xar_m) => {
                            if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == reader))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                true;
                            }
                        }
                    }
                }
                true
            } else if al_eq(w_state, sym("timeout")) {
                ws_force_teardown(conn);
                None
            } else {
                if al_eq(w_state, sym("sent")) {
                    send(reader, acr_ws::WsReaderCmd::WsReaderDrainClose(me, 500));
                } else {
                    send(reader, acr_ws::WsReaderCmd::WsReaderStop(me));
                }
                {
                    let answered = {
                        let __xar_msg = recv_timeout(1500); // recv-match
                        match __xar_msg {
                            None => {
                                None
                            }
                            Some(__xar_m) => {
                                if (matches!(__xar_m, acr_ws::WsReaderReply::WsReadAns(..)) &&
                                    (|from| (from == reader))(__xar_m.from)) {
                                    let from = __xar_m.from;
                                    true
                                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                    (|p| (p == reader))(head(tail(__xar_m)))) {
                                    let p = head(tail(__xar_m));
                                    true
                                } else {
                                    None
                                }
                            }
                        }
                    };
                    if al_truthy(&(answered)) {
                        None;
                    } else {
                        sup::exit_actor(reader, sym("kill"));
                    }
                }
                send(writer, acr_ws::WsWriterCmd::WsWriterStop(me));
                {
                    let __xar_msg = recv_timeout(2000); // recv-match
                    match __xar_msg {
                        None => {
                            None;
                        }
                        Some(__xar_m) => {
                            if (matches!(__xar_m, acr_ws::WsWriterReply::WsWriteAck(..)) &&
                                (|from| (from == writer))(__xar_m.from)) {
                                let from = __xar_m.from;
                                true;
                            } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == writer))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                true;
                            }
                        }
                    }
                }
                {
                    let __xar_msg = recv_timeout(200); // recv-match
                    match __xar_msg {
                        None => {
                            None;
                        }
                        Some(__xar_m) => {
                            if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == writer))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                true;
                            }
                        }
                    }
                }
                {
                    let __xar_msg = recv_timeout(200); // recv-match
                    match __xar_msg {
                        None => {
                            None;
                        }
                        Some(__xar_m) => {
                            if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == reader))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                true;
                            }
                        }
                    }
                }
                ws_flush_read_answers();
                true
            }
        }
    }

    /// Per-connection green actor: performs Upgrade handshake, invokes user handler, and cleans up.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn ws_conn_actor<R>(cfd: i64, handler: impl Fn(WsConn) -> R, opts: WsOpts, reaper: Pid<WsReaperMsg>) -> Symbol {
        let conn = ws_upgrade_impl(cfd, opts, self_());
        if conn.is_none() {
            net::acr_tcp_close(cfd);
            send(reaper, acr_ws::WsReaperMsg::WsReaperClosed(self_()));
            sym("bad-upgrade")
        } else {
            send(reaper, acr_ws::WsReaperMsg::WsReaperTrack(self_(), wsconn_writer(conn), wsconn_reader(conn)));
            handler(conn);
            acr_ws_close(conn, 1000, "");
            send(reaper, acr_ws::WsReaperMsg::WsReaperClosed(self_()));
            sym("ok")
        }
    }

    /// Cleanly close socket fd and terminate helper actors when a WebSocket connection actor crashes.
    // local
    // !caps: (!io !actors)
    fn ws_reaper_cleanup(tr: WsConnTrack) -> bool {
        let w = wsconntrack_writer(tr);
        let r = wsconntrack_reader(tr);
        net::acr_tcp_close(wsconntrack_cfd(tr));
        if (!r.is_none()) {
            sup::exit_actor(r, sym("kill"));
        }
        if (!w.is_none()) {
            sup::exit_actor(w, sym("kill"));
        }
        true
    }

    /// Close every active connection socket, monitor helper actors, kill all active actors, and return the
    /// grouped set of handles still owing a 'down notice.
    // local
    // !caps: (!io !actors)
    fn ws_reaper_kill_all(active: HashMap<Pid<WsConnReply>, WsConnTrack>, pids: Vec<Pid<WsConnReply>>, pending: WsPendingDowns) -> WsPendingDowns {
        if pids.is_none() {
            pending
        } else {
            let cpid = head(pids);
            let tr = active.get(cpid);
            let w = wsconntrack_writer(tr);
            let r = wsconntrack_reader(tr);
            let p1 = make_wspendingdowns(
                map_put(wspendingdowns_conns(pending), cpid, true),
                wspendingdowns_writers(pending),
                wspendingdowns_readers(pending)
            );
            let p2 = if (!r.is_none()) {
                {
                    monitor(r);
                    make_wspendingdowns(
                        wspendingdowns_conns(p1),
                        wspendingdowns_writers(p1),
                        map_put(wspendingdowns_readers(p1), r, true)
                    )
                }
            } else {
                p1
            };
            let p3 = if (!w.is_none()) {
                {
                    monitor(w);
                    make_wspendingdowns(
                        wspendingdowns_conns(p2),
                        map_put(wspendingdowns_writers(p2), w, true),
                        wspendingdowns_readers(p2)
                    )
                }
            } else {
                p2
            };
            net::acr_tcp_close(wsconntrack_cfd(tr));
            sup::exit_actor(cpid, sym("kill"));
            if (!r.is_none()) {
                sup::exit_actor(r, sym("kill"));
            }
            if (!w.is_none()) {
                sup::exit_actor(w, sym("kill"));
            }
            ws_reaper_kill_all(active, tail(pids), p3)
        }
    }

    /// Count of killed actors still owing a 'down notice across all three protocol maps.
    // local
    fn ws_pending_downs_count(pending: WsPendingDowns) -> i64 {
        al_wrap((wspendingdowns_conns(pending).len() + al_wrap((wspendingdowns_writers(pending).len() + wspendingdowns_readers(pending).len()))))
    }

    /// Wait for 'down from every killed connection/reader/writer actor (or deadline), cleaning up late arrivals.
    // local
    // !caps: (!io !actors)
    fn ws_reaper_await_downs(pending: WsPendingDowns, deadline_ns: i64) -> bool {
        if (ws_pending_downs_count(pending) == 0) {
            true
        } else {
            let rem_ms = al_div((deadline_ns - sys_time_ns()), 1000000);
            if (rem_ms <= 0) {
                None
            } else {
                let __xar_msg = recv_timeout(rem_ms); // recv-match
                match __xar_msg {
                    None => {
                        None
                    }
                    Some(__xar_m) => {
                        if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                            let p = head(tail(__xar_m));
                            ws_reaper_await_downs(if al_truthy(&(pidp(p))) {
                                {
                                    let cm = wspendingdowns_conns(pending);
                                    let wm = wspendingdowns_writers(pending);
                                    let rm = wspendingdowns_readers(pending);
                                    make_wspendingdowns(
                                        (if cm.contains_key(p) { map_del(cm, p) } else { cm }),
                                        (if wm.contains_key(p) { map_del(wm, p) } else { wm }),
                                        (if rm.contains_key(p) { map_del(rm, p) } else { rm })
                                    )
                                }
                            } else {
                                pending
                            }, deadline_ns)
                        } else if matches!(__xar_m, acr_ws::WsReaperMsg::WsReaperTrack(..)) {
                            let writer = __xar_m.writer;
                            let reader = __xar_m.reader;
                            monitor(reader);
                            monitor(writer);
                            sup::exit_actor(reader, sym("kill"));
                            sup::exit_actor(writer, sym("kill"));
                            ws_reaper_await_downs(make_wspendingdowns(
                                wspendingdowns_conns(pending),
                                map_put(wspendingdowns_writers(pending), writer, true),
                                map_put(wspendingdowns_readers(pending), reader, true)
                            ), deadline_ns)
                        } else if matches!(__xar_m, acr_ws::WsReaperMsg::WsReaperAccept(..)) {
                            let cfd = __xar_m.cfd;
                            net::acr_tcp_close(cfd);
                            ws_reaper_await_downs(pending, deadline_ns)
                        } else {
                            None
                        }
                    }
                }
            }
        }
    }

    /// Connection spawner & crash-cleanup reaper for supervised WebSocket servers.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn ws_reaper_loop<R>(handler: impl Fn(WsConn) -> R, opts: WsOpts, reaper_self: Pid<WsReaperMsg>, active: HashMap<Pid<WsConnReply>, WsConnTrack>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let cpid = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_truthy(&(pidp(cpid))) && active.contains_key(cpid)) {
                if (!(al_eq(reason, sym("normal")))) {
                    ws_reaper_cleanup(active.get(cpid));
                }
                ws_reaper_loop(handler, opts, reaper_self, map_del(active, cpid))
            } else {
                ws_reaper_loop(handler, opts, reaper_self, active)
            }
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperAccept(..)) {
            let cfd = __xar_msg.cfd;
            let cpid = spawn(
                (|| {
                    ws_conn_actor(cfd, handler, opts, reaper_self)
                }),
                None
            );
            monitor(cpid);
            ws_reaper_loop(handler, opts, reaper_self, map_put(active, cpid, make_wsconntrack(cfd, None, None)))
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperTrack(..)) {
            let cpid = __xar_msg.cpid;
            let writer = __xar_msg.writer;
            let reader = __xar_msg.reader;
            if active.contains_key(cpid) {
                let tr = active.get(cpid);
                ws_reaper_loop(handler, opts, reaper_self, map_put(active, cpid, make_wsconntrack(wsconntrack_cfd(tr), writer, reader)))
            } else {
                ws_reaper_loop(handler, opts, reaper_self, active)
            }
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperClosed(..)) {
            let cpid = __xar_msg.cpid;
            ws_reaper_loop(handler, opts, reaper_self, (if active.contains_key(cpid) { map_del(active, cpid) } else { active }))
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperStop(..)) {
            let reply_to = __xar_msg.reply_to;
            {
                let pending = ws_reaper_kill_all(active, map_keys(active), make_wspendingdowns(HashMap::new(), HashMap::new(), HashMap::new()));
                ws_reaper_await_downs(pending, (sys_time_ns() + 2000000000));
            }
            send(reply_to, acr_ws::WsReaperReply::WsReaperStopped(reaper_self));
            sym("stopped")
        } else {
            ws_reaper_loop(handler, opts, reaper_self, active)
        }
    }

    /// Supervised TCP accept loop forwarding each accepted socket to the WebSocket reaper.
    // local
    // !caps: (!io !actors)
    fn ws_accept_loop(lfd: i64, reaper: Pid<WsReaperMsg>, poll_ms: i64) -> Symbol {
        let cfd = net::acr_tcp_accept_opt(lfd, poll_ms);
        if (!cfd.is_none()) {
            send(reaper, acr_ws::WsReaperMsg::WsReaperAccept(cfd));
        }
        ws_accept_loop(lfd, reaper, poll_ms)
    }

    /// Open the shared WS/WSS TCP listener and supervise the accept loop feeding its reaper.
    /// Return the server handle, or nil if the port cannot be bound.
    // macro
    pub fn ws_serve_listener(port: Val, opts: Val, child: Val, reaper_expr: Val) -> Val {
        vec![sym("let"), vec![vec![sym("lp"), vec![sym("net/acr-tcp-listen-opt"), port]]], vec![sym("if"), vec![sym("null"), sym("lp")], None, vec![sym("let*"), vec![vec![sym("lfd"), vec![sym("car"), sym("lp")]], vec![sym("bound-port"), vec![sym("cdr"), sym("lp")]], vec![sym("poll-ms"), vec![sym("wsopts-accept-poll-ms"), opts]], vec![sym("reaper"), reaper_expr], vec![sym("specs"), vec![sym("list"), vec![sym("sup/acr-child-spec"), child, vec![sym("lambda"), None, vec![sym("ws-accept-loop"), sym("lfd"), sym("reaper"), sym("poll-ms")]]]]], vec![vec![sym("sup-pid"), vec![sym("pid"), sym("sup/supctl")]], vec![sym("sup/start-supervisor-typed-opts"), vec![sym("quote"), sym("one-for-one")], sym("specs"), 100, 60]], vec![sym("_ready"), vec![sym("recv-match"), vec![vec![sym("list"), vec![sym("quote"), sym("sup-ready")], sym("p"), sym("_")], sym(":when"), vec![sym("equal"), sym("p"), sym("sup-pid")], vec![sym("quote"), sym("ok")]], vec![vec![sym(":after"), 5000], vec![sym("quote"), sym("timeout")]]]]], vec![sym("make-wsserver"), sym("lfd"), sym("bound-port"), sym("sup-pid"), sym("reaper")]]]]
    }

    /// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with custom WsOpts.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_ws_serve_opts<R>(port: i64, handler: impl Fn(WsConn) -> R, opts: WsOpts) -> Option<WsServer> {
        ws_serve_listener(port, opts, sym("ws-listener"), spawn(
            (|| {
                ws_reaper_loop(handler, opts, self_(), HashMap::new())
            }),
            None
        ))
    }

    /// Start a supervised green-actor WebSocket server on port (0 = ephemeral) with default WsOpts.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_ws_serve<R>(port: i64, handler: impl Fn(WsConn) -> R) -> Option<WsServer> {
        acr_ws_serve_opts(port, handler, acr_ws_default_opts())
    }

    /// Return the bound TCP port number of a running WebSocket server.
    pub fn acr_ws_port(srv: WsServer) -> i64 {
        wsserver_port(srv)
    }

    /// Cleanly stop a running WebSocket server: stop supervisor, close listener socket, stop reaper.
    // !caps: (!io !actors)
    pub fn acr_ws_stop(srv: WsServer) -> bool {
        let sup_pid = wsserver_sup(srv);
        let lfd = wsserver_lfd(srv);
        let reaper = wsserver_reaper(srv);
        let me = self_();
        send(sup_pid, cons(sym("stop"), cons(me, None)));
        net::acr_tcp_close(lfd);
        {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    sym("timeout");
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("sup-stopped")) && (is_pair(tail(__xar_m)) && tail(tail(__xar_m)).is_none())) &&
                        (|p| (p == sup_pid))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        sym("ok");
                    }
                }
            }
        }
        send(reaper, acr_ws::WsReaperMsg::WsReaperStop(me));
        {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    sym("timeout");
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WsReaperReply::WsReaperStopped(p) if (p == reaper) => {
                            sym("ok");
                        }
                        _ => {}
                    }
                }
            }
        }
        true
    }

    /// Result of reading an HTTP Upgrade header block from a TLS stream; both carry the latest TLS state.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WssTlsHdr {
        WssTlsHdrOk(tls::Tlsconnection, String, String),
        WssTlsHdrErr(tls::Tlsconnection, Symbol, String),
    }

    /// Result of parsing one WebSocket frame from buffered plaintext: bytes still needed past the offset,
    /// a complete frame and the bytes it used, or a protocol error with its close code.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WssParse {
        WssParseNeed(i64),
        WssParseFrame(bool, i64, String, i64),
        WssParseErr(i64, String),
    }

    /// Messages accepted by a WSS TLS pump actor: credits returned by the reader as it consumes chunks.
    #[derive(Debug, Clone, PartialEq)]
    pub enum WssPumpCmd {
        WssPumpCredit(i64),
    }

    /// WSS reader buffering state: plaintext buf from off, unjoined chunks (newest first) with their byte
    /// count, bytes needed for progress, fragmented-message reassembly, pump EOF / terminal flags, and the
    /// auto-Pong window: whether a Pong awaits the writer's acknowledgement, and the latest unanswered Ping.
    pub struct WssRd {
        pub buf: String,
        pub off: i64,
        pub pend: Vec<String>,
        pub pend_len: i64,
        pub need: i64,
        pub frag_op: i64,
        pub frag_len: i64,
        pub frag_parts: Vec<String>,
        pub frag_count: i64,
        pub eof: bool,
        pub closed: bool,
        pub pong_out: bool,
        pub pong_pend: Option<String>,
    }

    pub fn make_wssrd(buf: String, off: i64, pend: Vec<String>, pend_len: i64, need: i64, frag_op: i64, frag_len: i64, frag_parts: Vec<String>, frag_count: i64, eof: bool, closed: bool, pong_out: bool, pong_pend: Option<String>) -> WssRd {
        WssRd { buf, off, pend, pend_len, need, frag_op, frag_len, frag_parts, frag_count, eof, closed, pong_out, pong_pend }
    }

    /// One reader step: the updated buffering state and the message to deliver (nil on timeout or EOF).
    pub struct WssRdOut {
        pub st: WssRd,
        pub msg: Option<WsMessage>,
    }

    pub fn make_wssrdout(st: WssRd, msg: Option<WsMessage>) -> WssRdOut {
        WssRdOut { st, msg }
    }

    /// Extract the underlying TCP socket descriptor from a TLSConnection.
    // local
    fn wss_tls_fd(conn: tls::Tlsconnection) -> i64 {
        let __xar_m = conn;
        if false {
            f
        } else {
            None
        }
    }

    /// Write complete plaintext data through TLS, returning the updated connection or nil (socket closed).
    // local
    // !caps: !io
    fn wss_tls_write_all(conn: tls::Tlsconnection, data: String) -> Option<tls::Tlsconnection> {
        tls::acr_tls_write(conn, data)
    }

    /// Milliseconds left before an absolute deadline (at least 1 while time remains, 0 once expired).
    // local
    // !caps: !io
    fn wss_ms_left(deadline_ns: i64) -> i64 {
        let left = al_wrap((deadline_ns - sys_time_ns()));
        if (left <= 0) {
            0
        } else {
            al_wrap((al_wrap(al_div(left, 1000000)) + 1))
        }
    }

    /// Absolute deadline for a relative timeout, or -1 for an infinite (negative or overflow-clamped) timeout.
    // local
    // !caps: !io
    fn wss_deadline(timeout_ms: i64) -> i64 {
        if (timeout_ms < 0) {
            -1
        } else {
            let now = sys_time_ns();
            let max_ms = al_wrap(al_div(al_wrap((1152921504606846975 - now)), 1000000));
            if (timeout_ms > max_ms) {
                -1
            } else {
                al_wrap((now + al_wrap((timeout_ms * 1000000))))
            }
        }
    }

    /// Split a completed WSS TLS Upgrade header buffer at "\r\n\r\n" offset idx, failing closed above max-bytes.
    // local
    fn wss_tls_hdr_split(conn: tls::Tlsconnection, full: String, idx: i64, max_bytes: i64) -> WssTlsHdr {
        if (idx > max_bytes) {
            acr_ws::WssTlsHdr::WssTlsHdrErr(conn, sym("too-large"), "header too large")
        } else {
            let after = al_wrap((idx + 4));
            let flen = full.len();
            acr_ws::WssTlsHdr::WssTlsHdrOk(
                conn,
                (&full[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                if (after == flen) {
                    ""
                } else {
                    (&full[after..flen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            )
        }
    }

    /// O(N) TLS header gather loop: accumulates decrypted records in parts and probes only (tail + data)
    /// for "\r\n\r\n" under one deadline-ns (prevents quadratic copying on 1-byte TLS record trickles).
    // local
    // !caps: !io
    fn wss_tls_hdr_gather(conn: tls::Tlsconnection, parts: Vec<String>, total: i64, tail_2: String, max_bytes: i64, deadline_ns: i64, empty_budget: i64) -> WssTlsHdr {
        if (total >= al_wrap((max_bytes + 4))) {
            acr_ws::WssTlsHdr::WssTlsHdrErr(conn, sym("too-large"), "header too large")
        } else {
            let ms = ws_hdr_ms_left(deadline_ns);
            if (ms == 0) {
                acr_ws::WssTlsHdr::WssTlsHdrErr(conn, sym("timeout"), "header read timeout")
            } else {
                let rd = tls::acr_tls_read(conn, ms);
                if rd.is_none() {
                    acr_ws::WssTlsHdr::WssTlsHdrErr(conn, sym("eof"), "tls read failed")
                } else if (!stringp(tail(rd))) {
                    acr_ws::WssTlsHdr::WssTlsHdrErr(head(rd), sym("eof"), "unexpected eof in headers")
                } else if (tail(rd).len() == 0) {
                    if (empty_budget <= 0) {
                        acr_ws::WssTlsHdr::WssTlsHdrErr(head(rd), sym("eof"), "empty record flood")
                    } else {
                        wss_tls_hdr_gather(head(rd), parts, total, tail_2, max_bytes, deadline_ns, al_wrap((empty_budget - 1)))
                    }
                } else {
                    let data = tail(rd);
                    let probe = (if (tail_2.len() == 0) { data } else { concat(tail_2, data) });
                    let k = string_find(probe, "\r\n\r\n", 0);
                    let next_parts = cons(data, parts);
                    let next_total = al_wrap((total + data.len()));
                    if (k >= 0) {
                        wss_tls_hdr_split(head(rd), ws_join_chunks(next_parts), al_wrap((al_wrap((total - tail_2.len())) + k)), max_bytes)
                    } else {
                        wss_tls_hdr_gather(head(rd), next_parts, next_total, ws_tail(probe, 3), max_bytes, deadline_ns, 32)
                    }
                }
            }
        }
    }

    /// Read HTTP headers from TLS until "\r\n\r\n" (bounded by max-bytes and one absolute deadline) in O(N) time.
    /// A nil TLS read is terminal, so every error returns the latest state for the caller to close.
    // local
    // !caps: !io
    fn wss_tls_read_http_hdr(conn: tls::Tlsconnection, buf: String, max_bytes: i64, deadline_ns: i64, scan_from: i64, empty_budget: i64) -> WssTlsHdr {
        let blen = buf.len();
        let idx = (if (blen == 0) { -1 } else { string_find(buf, "\r\n\r\n", scan_from) });
        if (idx >= 0) {
            wss_tls_hdr_split(conn, buf, idx, max_bytes)
        } else if (blen >= al_wrap((max_bytes + 4))) {
            acr_ws::WssTlsHdr::WssTlsHdrErr(conn, sym("too-large"), "header too large")
        } else {
            wss_tls_hdr_gather(conn, (if (blen == 0) { None } else { vec![buf] }), blen, ws_tail(buf, 3), max_bytes, deadline_ns, empty_budget)
        }
    }

    /// Finish parsing once header and payload length are known: wait for the whole frame, then unmask it.
    /// Guard against 61-bit fixnum wraparound when plen approaches 2^60 - 1.
    // local
    fn wss_parse_body(buf: String, off: i64, n: i64, fin: bool, opcode: i64, masked: bool, hlen: i64, plen: i64) -> WssParse {
        let hdr = al_wrap((hlen + (if al_truthy(&(masked)) { 4 } else { 0 })));
        let fx_max = 1152921504606846975;
        if ((n < hdr) || (plen > al_wrap((n - hdr)))) {
            acr_ws::WssParse::WssParseNeed((if (plen > al_wrap((fx_max - hdr))) { fx_max } else { al_wrap((hdr + plen)) }))
        } else {
            let pstart = al_wrap((off + hdr));
            acr_ws::WssParse::WssParseFrame(
                fin,
                opcode,
                if al_truthy(&(masked)) {
                    wire::ws_unmask(buf, pstart, plen, al_wrap((off + hlen)))
                } else {
                    (&buf[pstart..al_wrap((pstart + plen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                },
                al_wrap((hdr + plen))
            )
        }
    }

    /// Parse and validate one RFC 6455 frame at buf[off..]: RSV, opcode, control-frame FIN and length,
    /// mask direction, minimal length encoding, and max-frame-bytes, reporting errors as soon as known.
    // local
    fn wss_parse_frame(buf: String, off: i64, is_client: bool, max_frame_bytes: i64) -> WssParse {
        let n = al_wrap((buf.len() - off));
        if (n < 2) {
            acr_ws::WssParse::WssParseNeed(2)
        } else {
            let b0 = al_at(buf, off);
            let b1 = al_at(buf, al_wrap((off + 1)));
            let fin = (!((b0 & 128) == 0));
            let rsv = (b0 & 112);
            let opcode = (b0 & 15);
            let masked = (!((b1 & 128) == 0));
            let len7 = (b1 & 127);
            let is_ctrl = (opcode >= 8);
            let hlen = (if (len7 == 126) { 4 } else { (if (len7 == 127) { 10 } else { 2 }) });
            if (!(rsv == 0)) {
                acr_ws::WssParse::WssParseErr(1002, "non-zero RSV bits")
            } else if (!al_truthy(&(wire::ws_valid_opcode_p(opcode)))) {
                acr_ws::WssParse::WssParseErr(1002, "unsupported opcode")
            } else if (al_truthy(&(is_ctrl)) && (!al_truthy(&(fin)))) {
                acr_ws::WssParse::WssParseErr(1002, "fragmented control frame")
            } else if (al_truthy(&(is_ctrl)) && (len7 > 125)) {
                acr_ws::WssParse::WssParseErr(1002, "control frame payload > 125")
            } else if ((!al_truthy(&(is_client))) && (!al_truthy(&(masked)))) {
                acr_ws::WssParse::WssParseErr(1002, "unmasked client frame")
            } else if (al_truthy(&(is_client)) && al_truthy(&(masked))) {
                acr_ws::WssParse::WssParseErr(1002, "masked server frame")
            } else if (len7 <= 125) {
                if (len7 > max_frame_bytes) {
                    acr_ws::WssParse::WssParseErr(1009, "frame exceeds max-frame-bytes")
                } else {
                    wss_parse_body(buf, off, n, fin, opcode, masked, 2, len7)
                }
            } else if (n < hlen) {
                acr_ws::WssParse::WssParseNeed(hlen)
            } else if (len7 == 126) {
                let plen = wire::u16_be_at(buf, al_wrap((off + 2)));
                if (plen < 126) {
                    acr_ws::WssParse::WssParseErr(1002, "non-minimal 16-bit payload length")
                } else if (plen > max_frame_bytes) {
                    acr_ws::WssParse::WssParseErr(1009, "frame exceeds max-frame-bytes")
                } else {
                    wss_parse_body(buf, off, n, fin, opcode, masked, 4, plen)
                }
            } else {
                let hi = wire::u32_be_at(buf, al_wrap((off + 2)));
                let lo = wire::u32_be_at(buf, al_wrap((off + 6)));
                let max_hi = (max_frame_bytes >> 32);
                let max_lo = (max_frame_bytes & 4294967295);
                if (!((hi & 2147483648) == 0)) {
                    acr_ws::WssParse::WssParseErr(1002, "64-bit payload length has MSB set")
                } else if ((hi == 0) && (lo < 65536)) {
                    acr_ws::WssParse::WssParseErr(1002, "non-minimal 64-bit payload length")
                } else if ((hi > max_hi) || ((hi == max_hi) && (lo > max_lo))) {
                    acr_ws::WssParse::WssParseErr(1009, "frame exceeds max-frame-bytes")
                } else {
                    wss_parse_body(buf, off, n, fin, opcode, masked, 10, (al_wrap((hi << 32)) | lo))
                }
            }
        }
    }

    /// Maximum frames (including empty continuations) in one fragmented message, for ws:// and wss://.
    // local
    fn wss_max_fragments() -> i64 {
        65536
    }

    /// Plaintext chunks the pump may forward before it must wait for reader credit.
    // local
    fn wss_pump_window() -> i64 {
        16
    }

    /// Fresh reader state holding the plaintext left over from the HTTP upgrade.
    // local
    fn wss_rd_init(leftover: String) -> WssRd {
        make_wssrd(leftover, 0, None, 0, 2, 0, 0, None, 0, None, None, None, None)
    }

    /// Copy a WssRd, replacing the named fields: (wssrd-copy st buf expr off expr ...). Every other field is
    /// read from st through its accessor, in declaration order.
    // macro
    pub fn wssrd_copy(st: Val, kvs: Val) -> Val {
        let defaults = vec![
            cons(sym("buf"), vec![sym("wssrd-buf"), st]),
            cons(sym("off"), vec![sym("wssrd-off"), st]),
            cons(sym("pend"), vec![sym("wssrd-pend"), st]),
            cons(sym("pend-len"), vec![sym("wssrd-pend-len"), st]),
            cons(sym("need"), vec![sym("wssrd-need"), st]),
            cons(sym("frag-op"), vec![sym("wssrd-frag-op"), st]),
            cons(sym("frag-len"), vec![sym("wssrd-frag-len"), st]),
            cons(sym("frag-parts"), vec![sym("wssrd-frag-parts"), st]),
            cons(sym("frag-count"), vec![sym("wssrd-frag-count"), st]),
            cons(sym("eof"), vec![sym("wssrd-eof"), st]),
            cons(sym("closed"), vec![sym("wssrd-closed"), st]),
            cons(sym("pong-out"), vec![sym("wssrd-pong-out"), st]),
            cons(sym("pong-pend"), vec![sym("wssrd-pong-pend"), st])
        ];
        let find = (|self_, k, xs| {
            if xs.is_none() {
                None
            } else if al_eq(head(xs), k) {
                xs
            } else {
                self_(self_, k, tail(tail(xs)))
            }
        });
        let fill = (|self_, fields| {
            if fields.is_none() {
                None
            } else {
                let field = head(fields);
                let hit = find(find, head(field), kvs);
                cons((if hit.is_none() { tail(field) } else { head(tail(hit)) }), self_(self_, tail(fields)))
            }
        });
        vec![sym("make-wssrd"), unquote_splicing(fill(fill, defaults))]
    }

    /// Copy a reader state with new buffer position, need, and fragment state.
    // local
    fn wss_rd_with(st: WssRd, buf: String, off: i64, need: i64, frag_op: i64, frag_len: i64, frag_parts: Vec<String>, frag_count: i64) -> WssRd {
        wssrd_copy(st, buf, buf, off, off, need, need, frag_op, frag_op, frag_len, frag_len, frag_parts, frag_parts, frag_count, frag_count)
    }

    /// Terminal reader state: every buffer released and further reads answered with nil.
    // local
    fn wss_rd_closed(st: WssRd) -> WssRd {
        make_wssrd("", 0, None, 0, 2, 0, 0, None, 0, true, true, None, None)
    }

    /// Join pending chunks onto the unread tail of buf in one copy.
    // local
    fn wss_rd_compact(st: WssRd) -> WssRd {
        let buf = wssrd_buf(st);
        let tail_2 = (&buf[wssrd_off(st)..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
        wssrd_copy(st, buf, bytes_concat(cons(tail_2, reverse(wssrd_pend(st)))), off, 0, pend, None, pend_len, 0)
    }

    /// Queue one plaintext chunk from the pump without copying the buffer.
    // local
    fn wss_rd_add_chunk(st: WssRd, chunk: String) -> WssRd {
        wssrd_copy(st, pend, cons(chunk, wssrd_pend(st)), pend_len, al_wrap((wssrd_pend_len(st) + chunk.len())))
    }

    /// Record that the pump finished (TLS EOF, close_notify, or a terminal TLS error).
    // local
    fn wss_rd_set_eof(st: WssRd) -> WssRd {
        wssrd_copy(st, eof, true)
    }

    /// Copy a reader state with a new auto-Pong window (in-flight flag and pending Ping payload).
    // local
    fn wss_rd_pong(st: WssRd, out: bool, pending: Option<String>) -> WssRd {
        wssrd_copy(st, pong_out, out, pong_pend, pending)
    }

    /// Queue a frame on the writer without waiting for its acknowledgement, so a backpressured writer cannot
    /// stretch a receive past its deadline; the acknowledgement comes back to this reader.
    // local
    // !caps: !actors
    fn wss_post_frame(writer: Pid<WsWriterCmd>, opcode: i64, payload: String) -> bool {
        let me: Pid<WsWriterReply> = self_();
        send(writer, acr_ws::WsWriterCmd::WsWriteFrame(me, opcode, true, payload))
    }

    /// Answer a Ping. At most one Pong is in flight: while the writer has not acknowledged it, only the
    /// latest Ping payload is remembered (RFC 6455 5.5.3), so a Ping flood cannot queue unbounded Pong
    /// records on the writer or acknowledgements on this reader.
    // local
    // !caps: !actors
    fn wss_rd_queue_pong(st: WssRd, writer: Pid<WsWriterCmd>, payload: String) -> WssRd {
        if al_truthy(&(wssrd_pong_out(st))) {
            wss_rd_pong(st, true, payload)
        } else {
            wss_post_frame(writer, 10, payload);
            wss_rd_pong(st, true, None)
        }
    }

    /// A writer acknowledgement retires the in-flight Pong: send the latest pending Ping's Pong, if any,
    /// or leave the window empty. Terminal states ignore it (only the Close acknowledgement remains).
    // local
    // !caps: !actors
    fn wss_rd_pong_acked(st: WssRd, writer: Pid<WsWriterCmd>) -> WssRd {
        let pending = wssrd_pong_pend(st);
        if al_truthy(&(wssrd_closed(st))) {
            st
        } else if pending.is_none() {
            wss_rd_pong(st, None, None)
        } else {
            wss_post_frame(writer, 10, pending);
            wss_rd_pong(st, true, None)
        }
    }

    /// Queue a Close frame (at most once per connection) on the writer, optionally closing the transport.
    // local
    // !caps: !actors
    fn wss_post_close(writer: Pid<WsWriterCmd>, code: i64, reason: String, shutdown: bool) -> bool {
        let me: Pid<WsWriterReply> = self_();
        send(writer, acr_ws::WsWriterCmd::WsWriteClose(me, code, reason, shutdown))
    }

    /// Fail the connection with a protocol error: queue the Close and deliver a terminal 'error message.
    // local
    // !caps: !actors
    fn wss_rd_fail(writer: Pid<WsWriterCmd>, code: i64, detail: String) -> WssRdOut {
        wss_post_close(writer, code, detail, None);
        make_wssrdout(wss_rd_closed(wss_rd_init("")), make_wsmessage(sym("error"), detail, code))
    }

    /// Handle a validated peer Close frame: check status code and UTF-8 reason, echo Close, and finish.
    // local
    // !caps: !actors
    fn wss_rd_close_frame(writer: Pid<WsWriterCmd>, payload: String) -> WssRdOut {
        let plen = payload.len();
        let done = wss_rd_closed(wss_rd_init(""));
        if (plen == 0) {
            wss_post_close(writer, 0, "", None);
            make_wssrdout(done, make_wsmessage(sym("close"), "", 1005))
        } else if (plen == 1) {
            wss_rd_fail(writer, 1002, "invalid close payload length")
        } else {
            let code = wire::u16_be_at(payload, 0);
            let reason = if (plen > 2) {
                (&payload[2..plen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            } else {
                ""
            };
            if (!al_truthy(&(wire::ws_valid_close_code_p(code)))) {
                wss_rd_fail(writer, 1002, "invalid close status code")
            } else if (!al_truthy(&(wire::ws_valid_utf8_p(reason)))) {
                wss_rd_fail(writer, 1007, "invalid UTF-8 in close reason")
            } else {
                wss_post_close(writer, code, reason, None);
                make_wssrdout(done, make_wsmessage(sym("close"), reason, code))
            }
        }
    }

    /// True when a non-negative WSS deadline has elapsed.
    // local
    // !caps: !io
    fn wss_deadline_expired_p(deadline_ns: i64) -> bool {
        ((deadline_ns >= 0) && (wss_ms_left(deadline_ns) == 0))
    }

    /// Wait (until the deadline, -1 = forever, 0 ms = non-blocking poll of already-queued pump chunks) for the
    /// pump's next chunk or EOF, returning credit for each chunk consumed and retiring the in-flight Pong on each
    /// writer acknowledgement; on timeout the state is returned with a nil message.
    // local
    // !caps: (!io !actors)
    fn wss_rd_wait(st: WssRd, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, deadline_ns: i64) -> WssRdOut {
        let ms = (if (deadline_ns < 0) { -1 } else { wss_ms_left(deadline_ns) });
        if (ms < 0) {
            let __xar_msg = recv(); // recv-match
            match __xar_msg {
                acr_ws::WsReaderCmd::WsReaderPumpData(chunk) => {
                    if pump.is_none() {
                        None;
                    } else {
                        send(pump, acr_ws::WssPumpCmd::WssPumpCredit(1));
                    }
                    wss_rd_next(wss_rd_add_chunk(st, chunk), is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
                acr_ws::WsReaderCmd::WsReaderPumpEof => {
                    wss_rd_next(wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
                acr_ws::WsWriterReply::WsWriteAck(_, _, _) => {
                    wss_rd_wait(wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
            }
        } else {
            let __xar_msg = recv_timeout(ms); // recv-match
            match __xar_msg {
                None => {
                    make_wssrdout(st, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WsReaderCmd::WsReaderPumpData(chunk) => {
                            if pump.is_none() {
                                None;
                            } else {
                                send(pump, acr_ws::WssPumpCmd::WssPumpCredit(1));
                            }
                            wss_rd_next(wss_rd_add_chunk(st, chunk), is_client, max_frame_bytes, writer, pump, deadline_ns)
                        }
                        acr_ws::WsReaderCmd::WsReaderPumpEof => {
                            wss_rd_next(wss_rd_set_eof(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
                        }
                        acr_ws::WsWriterReply::WsWriteAck(_, _, _) => {
                            wss_rd_wait(wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, deadline_ns)
                        }
                    }
                }
            }
        }
    }

    /// Apply one parsed frame: answer Pings through the one-Pong window, deliver Pongs outside fragmentation,
    /// finish on Close, and reassemble data/continuation frames with size, fragment-count, and UTF-8 checks.
    // local
    // !caps: (!io !actors)
    fn wss_rd_frame(st: WssRd, fin: bool, opcode: i64, payload: String, used: i64, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, deadline_ns: i64) -> WssRdOut {
        let frag_op = wssrd_frag_op(st);
        let frag_len = wssrd_frag_len(st);
        let parts = wssrd_frag_parts(st);
        let fcount = wssrd_frag_count(st);
        let buf = wssrd_buf(st);
        let off1 = al_wrap((wssrd_off(st) + used));
        let plen = payload.len();
        if (opcode == 9) {
            let st1 = wss_rd_queue_pong(wss_rd_with(st, buf, off1, 2, frag_op, frag_len, parts, fcount), writer, payload);
            if al_truthy(&(wss_deadline_expired_p(deadline_ns))) {
                make_wssrdout(st1, None)
            } else {
                wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
            }
        } else if (opcode == 10) {
            let st1 = wss_rd_with(st, buf, off1, 2, frag_op, frag_len, parts, fcount);
            if (frag_op > 0) {
                if al_truthy(&(wss_deadline_expired_p(deadline_ns))) {
                    make_wssrdout(st1, None)
                } else {
                    wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
            } else {
                make_wssrdout(st1, make_wsmessage(sym("pong"), payload, 0))
            }
        } else if (opcode == 8) {
            wss_rd_close_frame(writer, payload)
        } else if (opcode == 0) {
            if (frag_op == 0) {
                wss_rd_fail(writer, 1002, "unexpected continuation frame")
            } else if (plen > al_wrap((max_frame_bytes - frag_len))) {
                wss_rd_fail(writer, 1009, "fragmented message exceeds max-frame-bytes")
            } else if (fcount >= wss_max_fragments()) {
                wss_rd_fail(writer, 1009, "fragmented message has too many frames")
            } else if al_truthy(&(fin)) {
                let full = bytes_concat(reverse((if (plen == 0) { parts } else { cons(payload, parts) })));
                if ((frag_op == 1) && (!al_truthy(&(wire::ws_valid_utf8_p(full))))) {
                    wss_rd_fail(writer, 1007, "invalid UTF-8 in text message")
                } else {
                    make_wssrdout(
                        wss_rd_with(st, buf, off1, 2, 0, 0, None, 0),
                        make_wsmessage((if (frag_op == 1) { sym("text") } else { sym("binary") }), full, 0)
                    )
                }
            } else {
                let st1 = wss_rd_with(st, buf, off1, 2, frag_op, al_wrap((frag_len + plen)), (if (plen == 0) { parts } else { cons(payload, parts) }), al_wrap((fcount + 1)));
                if al_truthy(&(wss_deadline_expired_p(deadline_ns))) {
                    make_wssrdout(st1, None)
                } else {
                    wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
            }
        } else if (frag_op > 0) {
            wss_rd_fail(writer, 1002, "data frame interleaved in fragmented message")
        } else if al_truthy(&(fin)) {
            if ((opcode == 1) && (!al_truthy(&(wire::ws_valid_utf8_p(payload))))) {
                wss_rd_fail(writer, 1007, "invalid UTF-8 in text frame")
            } else {
                make_wssrdout(
                    wss_rd_with(st, buf, off1, 2, 0, 0, None, 0),
                    make_wsmessage((if (opcode == 1) { sym("text") } else { sym("binary") }), payload, 0)
                )
            }
        } else {
            let st1 = wss_rd_with(st, buf, off1, 2, opcode, plen, (if (plen == 0) { None } else { vec![payload] }), 1);
            if al_truthy(&(wss_deadline_expired_p(deadline_ns))) {
                make_wssrdout(st1, None)
            } else {
                wss_rd_next(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
            }
        }
    }

    /// Produce the next complete message from buffered plaintext, pulling pump chunks until the deadline.
    /// Pending chunks are joined only once enough bytes for the next parse step have arrived.
    // local
    // !caps: (!io !actors)
    fn wss_rd_next(st: WssRd, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, deadline_ns: i64) -> WssRdOut {
        let avail = al_wrap((al_wrap((wssrd_buf(st).len() - wssrd_off(st))) + wssrd_pend_len(st)));
        if al_truthy(&(wssrd_closed(st))) {
            make_wssrdout(st, None)
        } else if ((!wssrd_pend(st).is_none()) && (avail >= wssrd_need(st))) {
            wss_rd_next(wss_rd_compact(st), is_client, max_frame_bytes, writer, pump, deadline_ns)
        } else {
            match wss_parse_frame(wssrd_buf(st), wssrd_off(st), is_client, max_frame_bytes) {
                acr_ws::WssParse::WssParseErr(code, detail) => {
                    wss_rd_fail(writer, code, detail)
                }
                acr_ws::WssParse::WssParseFrame(fin, opcode, payload, used) => {
                    wss_rd_frame(st, fin, opcode, payload, used, is_client, max_frame_bytes, writer, pump, deadline_ns)
                }
                acr_ws::WssParse::WssParseNeed(k) => {
                    let st1 = wss_rd_with(st, wssrd_buf(st), wssrd_off(st), k, wssrd_frag_op(st), wssrd_frag_len(st), wssrd_frag_parts(st), wssrd_frag_count(st));
                    if ((!wssrd_pend(st).is_none()) && (avail >= k)) {
                        wss_rd_next(wss_rd_compact(st1), is_client, max_frame_bytes, writer, pump, deadline_ns)
                    } else if al_truthy(&(wssrd_eof(st))) {
                        make_wssrdout(wss_rd_closed(st), None)
                    } else {
                        wss_rd_wait(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
                    }
                }
            }
        }
    }

    /// After the peer's Close was requested, keep reading (discarding in-flight data and Pongs) until the
    /// peer's Close, a protocol error, EOF, or the shared deadline.
    // local
    // !caps: (!io !actors)
    fn wss_rd_drain(st: WssRd, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, deadline_ns: i64) -> Option<WsMessage> {
        let out = wss_rd_next(st, is_client, max_frame_bytes, writer, pump, deadline_ns);
        let msg = wssrdout_msg(out);
        let st1 = wssrdout_st(out);
        if (msg.is_none() || al_truthy(&(wssrd_closed(st1)))) {
            msg
        } else if (al_eq(wsmessage_kind(msg), sym("close")) || al_eq(wsmessage_kind(msg), sym("error"))) {
            msg
        } else {
            wss_rd_drain(st1, is_client, max_frame_bytes, writer, pump, deadline_ns)
        }
    }

    /// Collect returned credits without blocking, then block for credit while the window is full; a dead
    /// reader never returns credit, but its link then kills the pump.
    // local
    // !caps: !actors
    fn wss_pump_credits(inflight: i64) -> i64 {
        if (inflight >= wss_pump_window()) {
            let __xar_msg = recv(); // recv-match
            match __xar_msg {
                acr_ws::WssPumpCmd::WssPumpCredit(n) => {
                    wss_pump_credits(al_wrap((inflight - n)))
                }
            }
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    inflight
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WssPumpCmd::WssPumpCredit(n) => {
                            wss_pump_credits(al_wrap((inflight - n)))
                        }
                    }
                }
            }
        }
    }

    /// Forward plaintext to the reader; signal authenticated KeyUpdate requests even without following data.
    // local
    // !caps: (!io !actors)
    fn wss_pump_loop(conn: tls::Tlsconnection, reader: Pid<WsReaderCmd>, writer: Pid<WsWriterCmd>, inflight: i64) -> Symbol {
        let credit = wss_pump_credits(inflight);
        let rd = tls::acr_tls_read_duplex(
            conn,
            -1,
            (|| {
                send(writer, acr_ws::WsWriterCmd::WsWriteKeyUpdate);
                true
            })
        );
        if rd.is_none() {
            send(reader, acr_ws::WsReaderCmd::WsReaderPumpEof);
            sym("tls-error")
        } else if (!stringp(tail(rd))) {
            send(reader, acr_ws::WsReaderCmd::WsReaderPumpEof);
            sym("close-notify")
        } else {
            let c1 = head(rd);
            let chunk = tail(rd);
            if (chunk.len() == 0) {
                wss_pump_loop(c1, reader, writer, credit)
            } else {
                send(reader, acr_ws::WsReaderCmd::WsReaderPumpData(chunk));
                wss_pump_loop(c1, reader, writer, al_wrap((credit + 1)))
            }
        }
    }

    /// Prioritize already authenticated KeyUpdate requests over a queued application frame.
    // local
    // !caps: (!io !actors)
    fn wss_write_ready(c: Option<tls::Tlsconnection>) -> Option<tls::Tlsconnection> {
        if c.is_none() {
            None
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    c
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_ws::WsWriterCmd::WsWriteKeyUpdate => {
                            wss_write_ready(tls::acr_tls_key_update(c, None))
                        }
                    }
                }
            }
        }
    }

    /// Dedicated WSS writer actor serializing outgoing frames through TLS (never reuses AEAD nonces). It
    /// also answers a KeyUpdate the peer requested and sends close_notify with its latest state.
    // local
    // !caps: (!io !fs-ro !actors)
    fn wss_writer_loop(conn: Option<tls::Tlsconnection>, is_client: bool, close_sent: bool, conn_closed: bool, owner: Option<Pid<WsConnReply>>) -> Symbol {
        let wself = self_();
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p, reason| ((!owner.is_none()) && (p == owner)))(head(tail(__xar_msg)), head(tail(tail(__xar_msg))))) {
            let p = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_eq(reason, sym("normal")) && (!al_truthy(&(conn_closed))) && (!conn.is_none())) {
                tls::acr_tls_close(conn);
            }
            sym("owner-down")
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriteFrame(..)) {
            let reply_to = __xar_msg.reply_to;
            let opcode = __xar_msg.opcode;
            let fin = __xar_msg.fin;
            let payload = __xar_msg.payload;
            if (al_truthy(&(close_sent)) || al_truthy(&(conn_closed)) || conn.is_none()) {
                send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, None, true));
                wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)
            } else {
                let mask4 = (if al_truthy(&(is_client)) { acr_ws_rand_bytes(4) } else { "" });
                let wire_2 = wire::encode_ws_frame(opcode, fin, is_client, mask4, payload);
                let ready = wss_write_ready(conn);
                let c1 = (if ready.is_none() { None } else { wss_tls_write_all(ready, wire_2) });
                let ok = (!c1.is_none());
                send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, ok, None));
                wss_writer_loop((if al_truthy(&(ok)) { c1 } else { conn }), is_client, close_sent, (!al_truthy(&(ok))), owner)
            }
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriteKeyUpdate) {
            if (al_truthy(&(conn_closed)) || conn.is_none()) {
                wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)
            } else {
                let c1 = tls::acr_tls_key_update(conn, None);
                wss_writer_loop((if c1.is_none() { conn } else { c1 }), is_client, close_sent, c1.is_none(), owner)
            }
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriteClose(..)) {
            let reply_to = __xar_msg.reply_to;
            let code = __xar_msg.code;
            let reason = __xar_msg.reason;
            let shutdown_fd = __xar_msg.shutdown_fd;
            let already = close_sent;
            let c1 = if (al_truthy(&(close_sent)) || al_truthy(&(conn_closed)) || conn.is_none()) {
                conn
            } else {
                {
                    let payload = wire::encode_close_payload(code, reason);
                    let mask4 = (if al_truthy(&(is_client)) { acr_ws_rand_bytes(4) } else { "" });
                    let wire_2 = wire::encode_ws_frame(8, true, is_client, mask4, payload);
                    let ready = wss_write_ready(conn);
                    if ready.is_none() {
                        None
                    } else {
                        wss_tls_write_all(ready, wire_2)
                    }
                }
            };
            let ok = if al_truthy(&(close_sent)) {
                close_sent
            } else {
                (if al_truthy(&(conn_closed)) { conn_closed } else { (conn.is_none() || (!c1.is_none())) })
            };
            let write_failed = (
                (!al_truthy(&(close_sent))) &&
                ((!al_truthy(&(conn_closed))) && ((!conn.is_none()) && c1.is_none()))
            );
            let already_closed = (if al_truthy(&(conn_closed)) { conn_closed } else { write_failed });
            let _cl = if (al_truthy(&(shutdown_fd)) && (!al_truthy(&(already_closed))) && (!c1.is_none())) {
                tls::acr_tls_close(c1)
            } else {
                None
            };
            let next_closed = (if al_truthy(&(already_closed)) { already_closed } else { shutdown_fd });
            send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, ok, already));
            wss_writer_loop((if c1.is_none() { conn } else { c1 }), is_client, true, next_closed, owner)
        } else if matches!(__xar_msg, acr_ws::WsWriterCmd::WsWriterStop(..)) {
            let reply_to = __xar_msg.reply_to;
            if ((!al_truthy(&(conn_closed))) && (!conn.is_none())) {
                tls::acr_tls_close(conn);
            }
            send(reply_to, acr_ws::WsWriterReply::WsWriteAck(wself, true, true));
            sym("stopped")
        } else {
            wss_writer_loop(conn, is_client, close_sent, conn_closed, owner)
        }
    }

    /// Unlink (so its death cannot propagate back to the reader), kill the pump if still running, and wait
    /// briefly for its 'down so it is gone before the writer closes the socket.
    // local
    // !caps: !actors
    fn wss_stop_pump(pump: Option<Pid<WssPumpCmd>>) -> bool {
        if pump.is_none() {
            true
        } else {
            sup::unlink(pump);
            monitor(pump);
            sup::exit_actor(pump, sym("kill"));
            let __xar_msg = recv_timeout(1000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == pump))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// React to the reader reaching a terminal state: stop the pump, and on a client (which has no owning
    /// connection actor) ask the writer to close the transport so a dropped handle leaks nothing.
    // local
    // !caps: !actors
    fn wss_rd_terminal(is_client: bool, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, owner: Option<Pid<WsConnReply>>) -> bool {
        wss_stop_pump(pump);
        if (al_truthy(&(is_client)) && owner.is_none()) {
            wss_post_close(writer, 0, "", true)
        } else {
            None
        }
    }

    /// Dedicated WSS reader actor: owns buffered plaintext and reassembly state, answers each request by its
    /// deadline, and leaves pump chunks in its mailbox between requests (preserving TLS backpressure).
    // local
    // !caps: (!io !actors)
    fn wss_reader_loop(st: WssRd, is_client: bool, max_frame_bytes: i64, writer: Pid<WsWriterCmd>, pump: Option<Pid<WssPumpCmd>>, owner: Option<Pid<WsConnReply>>) -> Symbol {
        let rself = self_();
        let __xar_msg = recv(); // recv-match
        if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| ((!owner.is_none()) && (p == owner)))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            wss_stop_pump(pump);
            sym("owner-down")
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReadMsg(..)) {
            let reply_to = __xar_msg.reply_to;
            let timeout_ms = __xar_msg.timeout_ms;
            let out = wss_rd_next(st, is_client, max_frame_bytes, writer, pump, wss_deadline(timeout_ms));
            let st1 = wssrdout_st(out);
            let now_closed = (if al_truthy(&(wssrd_closed(st1))) { (!al_truthy(&(wssrd_closed(st)))) } else { None });
            if al_truthy(&(now_closed)) {
                wss_rd_terminal(is_client, writer, pump, owner);
            }
            send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, wssrdout_msg(out)));
            wss_reader_loop(st1, is_client, max_frame_bytes, writer, (if al_truthy(&(wssrd_closed(st1))) { None } else { pump }), owner)
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReaderDrainClose(..)) {
            let reply_to = __xar_msg.reply_to;
            let timeout_ms = __xar_msg.timeout_ms;
            let msg = if al_truthy(&(wssrd_closed(st))) {
                None
            } else {
                wss_rd_drain(st, is_client, max_frame_bytes, writer, pump, wss_deadline(timeout_ms))
            };
            wss_stop_pump(pump);
            send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, msg));
            sym("stopped")
        } else if matches!(__xar_msg, acr_ws::WsReaderCmd::WsReaderStop(..)) {
            let reply_to = __xar_msg.reply_to;
            wss_stop_pump(pump);
            send(reply_to, acr_ws::WsReaderReply::WsReadAns(rself, None));
            sym("stopped")
        } else if matches!(__xar_msg, acr_ws::WsWriterReply::WsWriteAck(..)) {
            wss_reader_loop(wss_rd_pong_acked(st, writer), is_client, max_frame_bytes, writer, pump, owner)
        } else if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            wss_reader_loop(st, is_client, max_frame_bytes, writer, pump, owner)
        } else {
            None
        }
    }

    /// Give the writer only the sending capability and the linked pump only the receiving capability.
    // local
    // !caps: (!io !fs-ro !actors)
    fn wss_start_owned(tx: tls::Tlsconnection, rx: tls::Tlsconnection, is_client: bool, opts: WsOpts, leftover: String, path: String, headers: HashMap<String, String>, owner: Option<Pid<WsConnReply>>) -> WsConn {
        let max_fb = wsopts_max_frame_bytes(opts);
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let fd = wss_tls_fd(tx);
        let writer: Pid<WsWriterCmd> = spawn(
            (|| {
                if (!owner.is_none()) {
                    monitor(owner);
                }
                wss_writer_loop(tx, is_client, None, None, owner)
            }),
            None
        );
        let reader: Pid<WsReaderCmd> = spawn(
            (|| {
                if (!owner.is_none()) {
                    monitor(owner);
                }
                let rself: Pid<WsReaderCmd> = self_();
                let pump: Pid<WssPumpCmd> = spawn(
                    (|| {
                        let __xar_msg = recv(); // recv-match
                        match __xar_msg {
                            acr_ws::WssPumpCmd::WssPumpCredit(n) => {
                                wss_pump_loop(rx, rself, writer, n)
                            }
                        }
                    }),
                    None
                );
                let _lp = sup::link(pump);
                let _sp = send(pump, acr_ws::WssPumpCmd::WssPumpCredit(0));
                wss_reader_loop(wss_rd_init(leftover), is_client, max_fb, writer, pump, owner)
            }),
            None
        );
        make_wsconn(fd, is_client, max_fb, rd_tmo, writer, reader, path, headers)
    }

    /// Consume the upgraded TLS state before starting either actor, never by copying the original handle.
    // local
    // !caps: (!io !fs-ro !actors)
    fn wss_make_conn(conn: tls::Tlsconnection, is_client: bool, opts: WsOpts, leftover: String, path: String, headers: HashMap<String, String>, owner: Option<Pid<WsConnReply>>) -> Option<WsConn> {
        let owned = tls::acr_tls_handoff_duplex(conn);
        if owned.is_none() {
            None
        } else {
            wss_start_owned(head(owned), tail(owned), is_client, opts, leftover, path, headers, owner)
        }
    }

    /// Send an HTTP rejection over TLS, then close with the state returned by that write (never an older
    /// one, so close_notify cannot reuse the response's AEAD nonce); a nil write already closed the socket.
    // local
    // !caps: !io
    fn wss_reject(conn: tls::Tlsconnection, wire: String) -> bool {
        let c1 = wss_tls_write_all(conn, wire);
        if c1.is_none() {
            None
        } else {
            tls::acr_tls_close(c1)
        }
    }

    /// Perform HTTP/1.1 WebSocket Upgrade over an accepted TLS 1.3 connection. On any failure the TLS
    /// connection is closed here with its latest state and nil returned; the caller must not close it again.
    // local
    // !caps: (!io !fs-ro !actors)
    fn wss_upgrade_impl(tls_conn: tls::Tlsconnection, opts: WsOpts, owner: Option<Pid<WsConnReply>>) -> Option<WsConn> {
        let rd_tmo = wsopts_read_timeout_ms(opts);
        match wss_tls_read_http_hdr(tls_conn, "", 16384, wss_deadline((if (rd_tmo > 0) { rd_tmo } else { 15000 })), 0, 32) {
            acr_ws::WssTlsHdr::WssTlsHdrErr(c1, _, _) => {
                tls::acr_tls_close(c1);
                None
            }
            acr_ws::WssTlsHdr::WssTlsHdrOk(c1, block, rest) => {
                ws_with_req_head(block, path, hdrs, ws_upgrade_dispatch(path, hdrs, wss_reject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), wss_reject(c1, concat("HTTP/1.1 426 Upgrade Required\r\nSec-WebSocket-Version: 13\r\n", "Content-Length: 0\r\nConnection: close\r\n\r\n")), wss_reject(c1, "HTTP/1.1 400 Bad Request\r\nContent-Length: 0\r\nConnection: close\r\n\r\n"), {
                    let accept = acr_ws_accept_key(hdrs.get("sec-websocket-key"));
                    let resp = ws_101_wire(accept);
                    let c2 = wss_tls_write_all(c1, resp);
                    if c2.is_none() {
                        None
                    } else {
                        wss_make_conn(c2, None, opts, rest, path, hdrs, owner)
                    }
                }))
            }
        }
    }

    /// Complete client-side HTTP/1.1 WebSocket Upgrade over an established TLS 1.3 connection, closing the
    /// TLS connection with its latest state on any failure.
    // local
    // !caps: (!io !fs-ro !actors)
    fn wss_client_upgrade(tls_conn: tls::Tlsconnection, host: String, port: i64, req_path: String, opts: WsOpts) -> Option<WsConn> {
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let nonce16 = acr_ws_rand_bytes(16);
        let ws_key = acr_ws_base64_encode(nonce16);
        let expected_accept = acr_ws_accept_key(ws_key);
        let req = ws_client_req_wire(req_path, host, port, ws_key);
        let c1 = wss_tls_write_all(tls_conn, req);
        if c1.is_none() {
            None
        } else {
            match wss_tls_read_http_hdr(c1, "", 16384, wss_deadline((if (rd_tmo > 0) { rd_tmo } else { 15000 })), 0, 32) {
                acr_ws::WssTlsHdr::WssTlsHdrErr(c2, _, _) => {
                    tls::acr_tls_close(c2);
                    None
                }
                acr_ws::WssTlsHdr::WssTlsHdrOk(c2, block, rest) => {
                    ws_with_resp_head(block, hdrs, if al_truthy(&(ws_client_resp_ok_p(hdrs, expected_accept))) {
                        wss_make_conn(c2, true, opts, rest, req_path, hdrs, None)
                    } else {
                        {
                            tls::acr_tls_close(c2);
                            None
                        }
                    })
                }
            }
        }
    }

    /// Connect as a WSS client with Ed25519 public key pinning.
    // !caps: (!io !fs-ro !actors)
    pub fn acr_wss_connect_pinned(host: String, port: i64, path: String, expected_pub: String, opts: WsOpts) -> Option<WsConn> {
        let req_path = (if (path.len() > 0) { path } else { "/" });
        let rd_tmo = wsopts_read_timeout_ms(opts);
        if (!(al_truthy(&(wire::wire_atom_p(host))) && al_truthy(&(wire::wire_atom_p(req_path))))) {
            None
        } else {
            let tls_conn = tls::acr_tls_connect_pinned(host, port, expected_pub, rd_tmo);
            if tls_conn.is_none() {
                None
            } else {
                wss_client_upgrade(tls_conn, host, port, req_path, opts)
            }
        }
    }

    /// Connect as a WSS client with CA-based certificate validation.
    // !caps: (!io !fs-ro !actors)
    pub fn acr_wss_connect_ca(host: String, port: i64, sni: String, path: String, ca_pem_or_path: String, opts: WsOpts) -> Option<WsConn> {
        let req_path = (if (path.len() > 0) { path } else { "/" });
        if (!(al_truthy(&(wire::wire_atom_p(host))) && al_truthy(&(wire::wire_atom_p(req_path))))) {
            None
        } else {
            let tls_conn = tls::acr_tls_connect_ca(host, port, sni, ca_pem_or_path);
            if tls_conn.is_none() {
                None
            } else {
                wss_client_upgrade(tls_conn, host, port, req_path, opts)
            }
        }
    }

    /// Per-connection WSS green actor: runs the TLS handshake on the raw socket the reaper already tracks
    /// (so a stalled client blocks only itself and is closed on stop), then upgrades and runs the handler.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn wss_conn_actor<R>(cfd: i64, cert_der: String, priv_seed: String, handler: impl Fn(WsConn) -> R, opts: WsOpts, reaper: Pid<WsReaperMsg>) -> Symbol {
        let rd_tmo = wsopts_read_timeout_ms(opts);
        let tls_conn = tls::acr_tls_accept_fd(cfd, cert_der, priv_seed, (if (rd_tmo > 0) { rd_tmo } else { 15000 }));
        if tls_conn.is_none() {
            send(reaper, acr_ws::WsReaperMsg::WsReaperClosed(self_()));
            sym("bad-handshake")
        } else {
            let ws_conn = wss_upgrade_impl(tls_conn, opts, self_());
            if ws_conn.is_none() {
                send(reaper, acr_ws::WsReaperMsg::WsReaperClosed(self_()));
                sym("bad-upgrade")
            } else {
                send(
                    reaper,
                    acr_ws::WsReaperMsg::WsReaperTrack(self_(), wsconn_writer(ws_conn), wsconn_reader(ws_conn))
                );
                handler(ws_conn);
                acr_ws_close(ws_conn, 1000, "");
                send(reaper, acr_ws::WsReaperMsg::WsReaperClosed(self_()));
                sym("ok")
            }
        }
    }

    /// WSS reaper: takes ownership of each accepted socket before its handshake, spawns its connection
    /// actor, and closes sockets / kills helpers of crashed or (on stop) still-running connections.
    // local
    // !caps: (!io !fs-ro !actors !e)
    fn wss_reaper_loop<R>(cert_der: String, priv_seed: String, handler: impl Fn(WsConn) -> R, opts: WsOpts, reaper_self: Pid<WsReaperMsg>, active: HashMap<Pid<WsConnReply>, WsConnTrack>) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if (is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) {
            let cpid = head(tail(__xar_msg));
            let reason = head(tail(tail(__xar_msg)));
            if (al_truthy(&(pidp(cpid))) && active.contains_key(cpid)) {
                if (!(al_eq(reason, sym("normal")))) {
                    ws_reaper_cleanup(active.get(cpid));
                }
                wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_del(active, cpid))
            } else {
                wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)
            }
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperAccept(..)) {
            let cfd = __xar_msg.cfd;
            let cpid = spawn(
                (|| {
                    wss_conn_actor(cfd, cert_der, priv_seed, handler, opts, reaper_self)
                }),
                None
            );
            monitor(cpid);
            wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_put(active, cpid, make_wsconntrack(cfd, None, None)))
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperTrack(..)) {
            let cpid = __xar_msg.cpid;
            let writer = __xar_msg.writer;
            let reader = __xar_msg.reader;
            if active.contains_key(cpid) {
                let tr = active.get(cpid);
                wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, map_put(active, cpid, make_wsconntrack(wsconntrack_cfd(tr), writer, reader)))
            } else {
                wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)
            }
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperClosed(..)) {
            let cpid = __xar_msg.cpid;
            wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, (if active.contains_key(cpid) { map_del(active, cpid) } else { active }))
        } else if matches!(__xar_msg, acr_ws::WsReaperMsg::WsReaperStop(..)) {
            let reply_to = __xar_msg.reply_to;
            {
                let pending = ws_reaper_kill_all(active, map_keys(active), make_wspendingdowns(HashMap::new(), HashMap::new(), HashMap::new()));
                ws_reaper_await_downs(pending, (sys_time_ns() + 2000000000));
            }
            send(reply_to, acr_ws::WsReaperReply::WsReaperStopped(reaper_self));
            sym("stopped")
        } else {
            wss_reaper_loop(cert_der, priv_seed, handler, opts, reaper_self, active)
        }
    }

    /// Start a supervised green-actor WSS server on port (0 = ephemeral) with custom WsOpts. The accept loop
    /// only accepts raw TCP (polling every accept-poll-ms); each TLS handshake runs in its own actor, bounded
    /// by read-timeout-ms (15 s when <= 0). TLS record writes use acr_tls's fixed per-record write timeout.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_wss_serve_opts<R>(port: i64, cert_der: String, priv_seed: String, handler: impl Fn(WsConn) -> R, opts: WsOpts) -> Option<WsServer> {
        ws_serve_listener(port, opts, sym("wss-listener"), spawn(
            (|| {
                wss_reaper_loop(cert_der, priv_seed, handler, opts, self_(), HashMap::new())
            }),
            None
        ))
    }

    /// Start a supervised green-actor WSS server on port (0 = ephemeral) with default WsOpts.
    // !caps: (!io !fs-ro !actors !e)
    pub fn acr_wss_serve<R>(port: i64, cert_der: String, priv_seed: String, handler: impl Fn(WsConn) -> R) -> Option<WsServer> {
        acr_wss_serve_opts(port, cert_der, priv_seed, handler, acr_ws_default_opts())
    }

}

