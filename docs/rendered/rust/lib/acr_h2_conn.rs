// [Alien pure view (rust) | 96 fns, 16 structs | 31 effectful]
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
fn al_or<T: AlienTruthy>(a: T, b: impl FnOnce() -> T) -> T { if a.is_alien_truthy() { a } else { b() } } // first non-nil operand
fn al_div(a: i64, b: i64) -> i64 { let q = a / b; if a % b != 0 && ((a < 0) != (b < 0)) { q - 1 } else { q } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_h2_conn {
    // export: h2pendingdata, make-h2pendingdata, h2pendingdata-sid, h2pendingdata-data, h2pendingdata-off, h2pendingdata-end-stream, h2writercmd, h2wsendraw, h2wsendctl, h2wopenstream, h2wsendreq, h2wsendresp, h2wwindowupdate, h2wpeersettings, h2wcancelstream, h2wcancelandreset, h2wresetifopen, h2wgoaway, h2wgoawayandclose, h2wstop, h2srvstream, make-h2srvstream, h2srvstream-method, h2srvstream-path, h2srvstream-scheme, h2srvstream-authority, h2srvstream-headers, h2srvstream-body-chunks, h2srvstream-recv-bytes, h2srvstream-clen, h2srvstream-recv-win, h2srvstream-recv-consumed, h2srvcoordmsg, h2srvinframe, h2srvinerr, h2srvineof, h2srvwriterev, h2srvwriterevs, h2srvctlack, h2srvworkerdone, h2srvworkeridleexit, h2srvstopconn, h2readermsg, h2rdcredit, h2rdstop, h2srvstate, make-h2srvstate, h2srvstate-writer, h2srvstate-hpack, h2srvstate-streams, h2srvstate-active, h2srvstate-cont-sid, h2srvstate-cont-chunks, h2srvstate-cont-es, h2srvstate-conn-win, h2srvstate-conn-consumed, h2srvstate-last-sid, h2srvstate-got-settings, h2srvstate-max-body, h2srvstate-max-streams, h2srvstate-buffered, h2srvstate-buf-max, h2srvstate-ctl-pending, h2srvstate-with-hpack, h2srvstate-with-streams, h2srvstate-with-active, h2srvstate-with-cont-sid, h2srvstate-with-cont-chunks, h2srvstate-with-cont-es, h2srvstate-with-conn-win, h2srvstate-with-conn-consumed, h2srvstate-with-last-sid, h2srvstate-with-buffered, h2srvstate-with-ctl-pending, h2srvstate-workers, h2srvstate-idle, h2srvstate-wsid, h2workermsg, h2wkrun, h2wkpooled, h2wkstop, h2srvmgrmsg, h2mgraccept, h2mgraccepterdone, h2mgrconndone, h2mgrstop, h2mgrstopped, h2acceptmsg, h2acceptstop, h2exactres, h2exactok, h2exacteof, h2parsedheaders, h2parsedheaders-err, h2parsedheaders-method, h2parsedheaders-path, h2parsedheaders-scheme, h2parsedheaders-authority, h2parsedheaders-status, h2parsedheaders-headers, h2parsedheaders-clen, readframeres, make-readframeres, readframeres-tag, readframeres-frame, readframeres-err-code, readframeres-err-detail, readframeres-rest, readframeres-off, reader-refill, parse-header-block, map-to-header-pairs, drop-pending-stream, adjust-stream-wins, stream-wins-overflow-p, writer-ack, writer-ack-close, reader-await-credit, header-block-too-big, active-set, active-clear, srv-idle-p, srv-wake-reader, srv-goaway, srv-drop-stream, srv-send-ctl, srv-grant-credit, srv-reset-stream, srv-reset-stream-checked, srv-check-writer-flood, srv-apply-writer-ev, srv-apply-writer-evs, srv-await-slot, srv-clear-cont, srv-on-settings, stop-all-srv-conns, h2-srv-mgr-drain, h2-accept-loop, h2writerack, h2wdone, h2wcloseresult, srv-pool-cap, srv-worker-take, srv-worker-assign, srv-worker-cancel, srv-worker-done, srv-worker-down, srv-worker-idle-exit, srv-stop-workers, srv-worker-verdict, srv-small-job-p, h2srvmgrreply, h2outbuf, h2outbuf-bytes, h2outbuf-evs, outbuf-new, outbuf-push, outbuf-defer, outbuf-drop-bytes, outbuf-wire, outbuf-fits-p, outbuf-full-p, outbuf-idle-p, outbuf-data-limit, h2resphpcache, resp-hpack-encode, h2wsendinfo, srv-send-resp, srv-note-open, srv-on-rst

    use acr_net as net;

    use acr_h2_hpack::*;

    use http1_lex as h1x;

    /// Cached HPACK response header block when a response's headers are already indexed without mutating HpackCtx.
    pub struct H2RespHpCache {
        pub st: i64,
        pub hdrs: HashMap<String, String>,
        pub hp: Hpackctx,
        pub blk: String,
    }

    pub fn make_h2resphpcache(st: i64, hdrs: HashMap<String, String>, hp: Hpackctx, blk: String) -> H2RespHpCache {
        H2RespHpCache { st, hdrs, hp, blk }
    }

    /// Pending outbound DATA buffer for one stream awaiting connection or stream flow-control window.
    pub struct H2PendingData {
        pub sid: i64,
        pub data: String,
        pub off: i64,
        pub end_stream: bool,
    }

    pub fn make_h2pendingdata(sid: i64, data: String, off: i64, end_stream: bool) -> H2PendingData {
        H2PendingData { sid, data, off, end_stream }
    }

    /// Frames the writer encoded but has not yet handed to the transport (newest first), flushed as one
    /// write; evs holds coordinator events (-1 = control-reply ack, else sid*2+kind) released after it.
    pub struct H2OutBuf {
        pub chunks: Vec<String>,
        pub bytes: i64,
        pub frames: i64,
        pub evs: Vec<i64>,
    }

    pub fn make_h2outbuf(chunks: Vec<String>, bytes: i64, frames: i64, evs: Vec<i64>) -> H2OutBuf {
        H2OutBuf { chunks, bytes, frames, evs }
    }

    /// Commands accepted by a connection's dedicated writer actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2WriterCmd {
        H2WSendRaw(String),
        H2WSendCtl(String),
        H2WOpenStream(i64),
        H2WSendReq(i64, String, String, String, String, HashMap<String, String>, String),
        H2WSendResp(i64, i64, HashMap<String, String>, String),
        H2WSendInfo(i64, HashMap<String, String>),
        H2WWindowUpdate(i64, i64),
        H2WPeerSettings(i64, i64, i64, i64, i64),
        H2WCancelStream(i64),
        H2WCancelAndReset(i64, i64),
        H2WResetIfOpen(i64, i64),
        H2WGoAway(i64, i64, String),
        H2WGoAwayAndClose(i64, i64, String, Option<Pid<H2WriterAck>>),
        H2WStop(Option<Pid<H2WriterAck>>),
    }

    /// Synchronous completion acknowledgement from the writer actor on shutdown.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2WriterAck {
        H2WDone(Pid<H2WriterCmd>),
        H2WCloseResult(Pid<H2WriterCmd>, bool),
    }

    /// Per-stream server receive assembly state (clen is -1 when no content-length was received).
    pub struct H2SrvStream {
        pub method: String,
        pub path: String,
        pub scheme: String,
        pub authority: String,
        pub headers: HashMap<String, String>,
        pub body_chunks: Vec<String>,
        pub recv_bytes: i64,
        pub clen: i64,
        pub recv_win: i64,
        pub recv_consumed: i64,
    }

    pub fn make_h2srvstream(method: String, path: String, scheme: String, authority: String, headers: HashMap<String, String>, body_chunks: Vec<String>, recv_bytes: i64, clen: i64, recv_win: i64, recv_consumed: i64) -> H2SrvStream {
        H2SrvStream { method, path, scheme, authority, headers, body_chunks, recv_bytes, clen, recv_win, recv_consumed }
    }

    /// Messages to a pooled per-connection handler worker: run one complete request of stream sid, the
    /// coordinator's verdict on a finished job (pooled for reuse), or exit.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2WorkerMsg {
        H2WkRun(i64, String, String, String, String, HashMap<String, String>, HashMap<String, String>, String),
        H2WkPooled,
        H2WkStop,
    }

    /// Incoming frame events, writer/worker lifecycle events, and control signals for a server connection.
    /// H2SrvWorkerDone reports a clean handler completion (reuse nil after a large body: retire, do not pool the
    /// worker); H2SrvWorkerIdleExit asks to retire an idle worker.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2SrvCoordMsg {
        H2SrvInFrame(H2frame),
        H2SrvInErr(i64, String),
        H2SrvInEof,
        H2SrvWriterEv(i64, i64),
        H2SrvWriterEvs(Vec<i64>),
        H2SrvCtlAck,
        H2SrvWorkerDone(i64, Pid<H2WorkerMsg>, bool),
        H2SrvWorkerIdleExit(Pid<H2WorkerMsg>),
        H2SrvStopConn,
    }

    /// Receive credit a coordinator grants its frame reader actor, bounding frames in flight between them
    /// so a flood cannot grow the coordinator mailbox without limit.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2ReaderMsg {
        H2RdCredit(i64),
        H2RdStop,
    }

    /// Complete server connection coordinator state; active maps a stream ID to a bit set
    /// (1 = stream open until its response ends or it is reset, 2 = handler still running). buffered is
    /// the total request-body bytes held across live streams (bounded by buf-max), ctl-pending counts
    /// control replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames
    /// received on this connection, and rd-consumed counts frames awaiting a reader credit refill.
    /// workers maps each live monitored handler worker to its state (0 idle, sid > 0 running stream sid,
    /// -sid still running stream sid after the client reset it, srv-retired-tag stopping), idle lists
    /// the pooled idle workers, and wsid maps a running stream to its worker.
    pub struct H2SrvState {
        pub writer: Pid<H2WriterCmd>,
        pub reader: Pid<H2ReaderMsg>,
        pub hpack: Hpackctx,
        pub streams: HashMap<i64, H2SrvStream>,
        pub active: HashMap<i64, i64>,
        pub cont_sid: i64,
        pub cont_chunks: Vec<String>,
        pub cont_es: bool,
        pub conn_win: i64,
        pub conn_consumed: i64,
        pub last_sid: i64,
        pub peer_init_win: i64,
        pub peer_max_frame: i64,
        pub peer_hdr_tbl: i64,
        pub got_settings: bool,
        pub max_body: i64,
        pub max_streams: i64,
        pub buffered: i64,
        pub buf_max: i64,
        pub ctl_pending: i64,
        pub ctl_recv: i64,
        pub rd_consumed: i64,
        pub workers: HashMap<Pid<H2WorkerMsg>, i64>,
        pub idle: Vec<Pid<H2WorkerMsg>>,
        pub wsid: HashMap<i64, Pid<H2WorkerMsg>>,
        pub streams_opened: i64,
        pub rst_recv: i64,
    }

    pub fn make_h2srvstate(writer: Pid<H2WriterCmd>, reader: Pid<H2ReaderMsg>, hpack: Hpackctx, streams: HashMap<i64, H2SrvStream>, active: HashMap<i64, i64>, cont_sid: i64, cont_chunks: Vec<String>, cont_es: bool, conn_win: i64, conn_consumed: i64, last_sid: i64, peer_init_win: i64, peer_max_frame: i64, peer_hdr_tbl: i64, got_settings: bool, max_body: i64, max_streams: i64, buffered: i64, buf_max: i64, ctl_pending: i64, ctl_recv: i64, rd_consumed: i64, workers: HashMap<Pid<H2WorkerMsg>, i64>, idle: Vec<Pid<H2WorkerMsg>>, wsid: HashMap<i64, Pid<H2WorkerMsg>>, streams_opened: i64, rst_recv: i64) -> H2SrvState {
        H2SrvState { writer, reader, hpack, streams, active, cont_sid, cont_chunks, cont_es, conn_win, conn_consumed, last_sid, peer_init_win, peer_max_frame, peer_hdr_tbl, got_settings, max_body, max_streams, buffered, buf_max, ctl_pending, ctl_recv, rd_consumed, workers, idle, wsid, streams_opened, rst_recv }
    }

    /// Messages handled by the server manager / connection tracker actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2SrvMgrMsg {
        H2MgrAccept(i64),
        H2MgrAccepterDone,
        H2MgrConnDone(Pid<H2SrvCoordMsg>),
        H2MgrStop(Pid<H2SrvMgrReply>),
    }

    /// Reply from the server manager confirming shutdown.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2SrvMgrReply {
        H2MgrStopped(Pid<H2SrvMgrMsg>),
    }

    /// Stop request for the server accept loop actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2AcceptMsg {
        H2AcceptStop,
    }

    /// Result of reading exact byte count from a transport with leftover cursor (rest, off).
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2ExactRes {
        H2ExactOk(String, String, i64),
        H2ExactEof,
    }

    /// Validated RFC 9113 header block: err is "" when well-formed, status is -1 when absent,
    /// and clen is the declared content-length or -1.
    pub struct H2ParsedHeaders {
        pub err: String,
        pub method: String,
        pub path: String,
        pub scheme: String,
        pub authority: String,
        pub status: i64,
        pub headers: HashMap<String, String>,
        pub clen: i64,
    }

    pub fn make_h2parsedheaders(err: String, method: String, path: String, scheme: String, authority: String, status: i64, headers: HashMap<String, String>, clen: i64) -> H2ParsedHeaders {
        H2ParsedHeaders { err, method, path, scheme, authority, status, headers, clen }
    }

    /// Result of reading one full validated frame from a transport with leftover cursor (rest, off).
    pub struct ReadFrameRes {
        pub tag: Symbol,
        pub frame: Option<H2frame>,
        pub err_code: i64,
        pub err_detail: String,
        pub rest: String,
        pub off: i64,
    }

    pub fn make_readframeres(tag: Symbol, frame: Option<H2frame>, err_code: i64, err_detail: String, rest: String, off: i64) -> ReadFrameRes {
        ReadFrameRes { tag, frame, err_code, err_detail, rest, off }
    }

    /// Frames a coordinator consumes before granting the reader another batch of credit.
    pub fn reader_refill() -> i64 {
        32
    }

    /// Return t when c is an RFC 9110 tchar byte valid in lowercase HTTP/2 field names.
    // local
    fn lower_tchar_p(c: i64) -> bool {
        (
            ((c >= 97) && (c <= 122)) ||
            (
                ((c >= 48) && (c <= 57)) ||
                (
                    (c == 45) ||
                    (
                        (c == 95) ||
                        (
                            (c == 46) ||
                            (
                                (c == 33) ||
                                (
                                    (c == 35) ||
                                    (
                                        (c == 36) ||
                                        (
                                            (c == 37) ||
                                            (
                                                (c == 38) ||
                                                (
                                                    (c == 39) ||
                                                    ((c == 42) || ((c == 43) || ((c == 94) || ((c == 96) || ((c == 124) || (c == 126))))))
                                                )
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    }

    /// Return t when c is any RFC 9110 tchar byte (including uppercase ASCII letters for :method).
    // local
    fn token_byte_p(c: i64) -> bool {
        (if ((c >= 65) && (c <= 90)) { true } else { lower_tchar_p(c) })
    }

    /// Check field-name bytes from i against strict lowercase RFC 9110 tchar (RFC 9113 Section 8.2.1).
    // local
    fn hdr_name_ok_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&(lower_tchar_p(al_at(s, i)))) {
            hdr_name_ok_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// Return t when name is a valid lowercase field name, or a pseudo-header with a valid suffix.
    // local
    fn hdr_name_ok(name: String) -> bool {
        let n = name.len();
        if (n == 0) {
            None
        } else if (al_at(name, 0) == 58) {
            (if (n > 1) { hdr_name_ok_loop(name, 1, n) } else { None })
        } else {
            hdr_name_ok_loop(name, 0, n)
        }
    }

    /// Check field-value bytes from i: HTAB (9), visible ASCII (32..126), or obs-text (>= 128) only.
    // local
    fn hdr_value_ok_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let c = al_at(s, i);
            if ((c == 9) || ((c >= 32) && (c <= 126)) || (c >= 128)) {
                hdr_value_ok_loop(s, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Return t when s[i..n) consists solely of RFC 9110 token bytes.
    // local
    fn token_ok_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            if al_truthy(&(token_byte_p(al_at(s, i)))) {
                token_ok_loop(s, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Return t when s is a non-empty RFC 9110 token (for :method).
    // local
    fn token_ok(s: String) -> bool {
        (if (s.len() > 0) { token_ok_loop(s, 0, s.len()) } else { None })
    }

    /// Return t when s[i..n) holds valid RFC 3986 scheme continuation bytes.
    // local
    fn scheme_tail_ok(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let c = al_at(s, i);
            if (((c >= 65) && (c <= 90)) ||
                ((c >= 97) && (c <= 122)) ||
                ((c >= 48) && (c <= 57)) ||
                (c == 43) ||
                (c == 45) ||
                (c == 46)) {
                scheme_tail_ok(s, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Return t when s is a valid RFC 3986 scheme (ALPHA *( ALPHA / DIGIT / "+" / "-" / "." )).
    // local
    fn scheme_ok(s: String) -> bool {
        let n = s.len();
        if (n > 0) {
            if al_truthy(&({
                    let c0 = al_at(s, 0);
                    (((c0 >= 65) && (c0 <= 90)) || ((c0 >= 97) && (c0 <= 122)))
                })) {
                scheme_tail_ok(s, 1, n)
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Return t when s[i..n) contains no SP or HTAB bytes.
    // local
    fn no_ws_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let c = al_at(s, i);
            if ((c == 32) || (c == 9)) {
                None
            } else {
                no_ws_loop(s, al_wrap((i + 1)), n)
            }
        }
    }

    /// Return t when s is a valid RFC 9113 Section 8.3.1 :authority or Host value (non-empty host[:port]).
    // local
    fn authority_ok(s: String) -> bool {
        (if (s.len() > 0) { h1x::valid_host_value_p(s) } else { None })
    }

    /// Return t when validated authority a carries an explicit ":port" suffix (RFC 9113 Section 8.5 CONNECT).
    // local
    fn has_port_p(a: String) -> bool {
        let n = a.len();
        if (n == 0) {
            None
        } else if (al_at(a, 0) == 91) {
            let rb = bytes_find_byte(a, 1, 93);
            ((rb > 1) && ((al_wrap((rb + 2)) < n) && (al_at(a, al_wrap((rb + 1))) == 58)))
        } else {
            (bytes_find_byte(a, 0, 58) > 0)
        }
    }

    /// Return t for message-framing/routing fields forbidden in trailers (RFC 9110 Section 6.5.1).
    // local
    fn forbidden_trailer_p(k: String) -> bool {
        ((k == "content-length") || ((k == "host") || (k == "te")))
    }

    /// Case-insensitive ASCII byte equality over equal-length strings a and b from index i.
    // local
    fn ascii_ci_eq_loop(a: String, b: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let ca = al_at(a, i);
            let cb = al_at(b, i);
            let la = (if ((ca >= 65) && (ca <= 90)) { al_wrap((ca + 32)) } else { ca });
            let lb = (if ((cb >= 65) && (cb <= 90)) { al_wrap((cb + 32)) } else { cb });
            if (la == lb) {
                ascii_ci_eq_loop(a, b, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Return t when a and b match under ASCII case-insensitive equality.
    // local
    fn ascii_ci_eq(a: String, b: String) -> bool {
        (if (a.len() == b.len()) { ascii_ci_eq_loop(a, b, 0, a.len()) } else { None })
    }

    /// Return t when scheme is "http" or "https" (ASCII case-insensitive).
    // local
    fn http_scheme_p(scheme: String) -> bool {
        al_or(ascii_ci_eq(scheme, "http"), || ascii_ci_eq(scheme, "https"))
    }

    /// Return t for space or horizontal tab.
    // local
    fn hdr_ws_p(c: i64) -> bool {
        ((c == 32) || (c == 9))
    }

    /// Return t when a field value has only valid RFC 9110 bytes and no leading or trailing whitespace.
    // local
    fn hdr_value_ok(v: String) -> bool {
        let n = v.len();
        if (n == 0) {
            true
        } else {
            if (!(al_truthy(&(hdr_ws_p(al_at(v, 0)))))) {
                if (!(al_truthy(&(hdr_ws_p(al_at(v, al_wrap((n - 1)))))))) {
                    hdr_value_ok_loop(v, 0, n)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Return t for connection-specific fields that RFC 9113 Section 8.2.2 forbids in HTTP/2.
    // local
    fn conn_specific_hdr_p(k: String) -> bool {
        (
            (k == "connection") ||
            (
                (k == "transfer-encoding") ||
                ((k == "keep-alive") || ((k == "proxy-connection") || (k == "upgrade")))
            )
        )
    }

    /// Parse a 3-digit :status value into 100..599, or -1 when malformed.
    // local
    fn parse_status(v: String) -> i64 {
        if (!(v.len() == 3)) {
            -1
        } else {
            let n = parse_dec(v);
            if ((n >= 100) && (n <= 599)) {
                n
            } else {
                -1
            }
        }
    }

    /// Separator for a repeated regular field: cookie joins with "; " (RFC 9113 Section 8.2.3), set-cookie
    /// joins with LF (never valid inside a value, so the split is lossless), and others join with ", ".
    // local
    fn hdr_join_sep(k: String) -> String {
        if (k == "cookie") {
            "; "
        } else if (k == "set-cookie") {
            "\n"
        } else {
            ", "
        }
    }

    /// Record one regular field value, newest first, so repeated fields are joined once (linear time).
    // local
    fn hdr_frag_add(frags: HashMap<String, Vec<String>>, k: String, v: String) -> HashMap<String, Vec<String>> {
        map_put(frags, k, cons(v, (if frags.contains_key(k) { frags.get(k) } else { None })))
    }

    /// Join each field's collected values once with its separator into the regular header map.
    // local
    fn hdr_join_frags(frags: HashMap<String, Vec<String>>, keys: Vec<String>, hdrs: HashMap<String, String>) -> HashMap<String, String> {
        if keys.is_none() {
            hdrs
        } else {
            let k = head(keys);
            hdr_join_frags(frags, tail(keys), map_put(hdrs, k, string_join(reverse(frags.get(k)), hdr_join_sep(k))))
        }
    }

    /// Return ph marked malformed with detail.
    // local
    fn ph_fail(ph: H2ParsedHeaders, detail: String) -> H2ParsedHeaders {
        h2parsedheaders_with_err(ph, detail)
    }

    /// Record one request pseudo-header, validating its syntax and rejecting unknown names (mode 0 only).
    // local
    fn ph_set_req_pseudo(ph: H2ParsedHeaders, k: String, v: String) -> H2ParsedHeaders {
        if (k == ":method") {
            if al_truthy(&(token_ok(v))) {
                h2parsedheaders_with_method(ph, v)
            } else {
                ph_fail(ph, "invalid :method")
            }
        } else if (k == ":path") {
            if ((v.len() > 0) && al_truthy(&(no_ws_loop(v, 0, v.len())))) {
                h2parsedheaders_with_path(ph, v)
            } else {
                ph_fail(ph, "invalid :path")
            }
        } else if (k == ":scheme") {
            if al_truthy(&(scheme_ok(v))) {
                h2parsedheaders_with_scheme(ph, v)
            } else {
                ph_fail(ph, "invalid :scheme")
            }
        } else if (k == ":authority") {
            if al_truthy(&(authority_ok(v))) {
                h2parsedheaders_with_authority(ph, v)
            } else {
                ph_fail(ph, "invalid :authority")
            }
        } else {
            ph_fail(ph, concat("unknown request pseudo-header ", k))
        }
    }

    /// Record one content-length field, rejecting malformed or conflicting duplicates.
    // local
    fn ph_add_clen(ph: H2ParsedHeaders, v: String) -> H2ParsedHeaders {
        let n = parse_dec(v);
        let old = h2parsedheaders_clen(ph);
        if (n < 0) {
            ph_fail(ph, "invalid content-length")
        } else if ((old >= 0) && (!(old == n))) {
            ph_fail(ph, "conflicting content-length")
        } else if (old >= 0) {
            ph
        } else {
            h2parsedheaders_with_headers(
                h2parsedheaders_with_clen(ph, n),
                map_put(h2parsedheaders_headers(ph), "content-length", v)
            )
        }
    }

    /// Validate header pairs in order for mode 0 (request), 1 (response), or 2 (trailers).
    // local
    fn parse_hdr_loop(pairs: Vec<(String, String)>, mode: i64, seen_reg: bool, seen: HashMap<String, bool>, ph: H2ParsedHeaders, frags: HashMap<String, Vec<String>>) -> H2ParsedHeaders {
        if (!(h2parsedheaders_err(ph) == "")) {
            ph
        } else if pairs.is_none() {
            finish_parsed_headers(h2parsedheaders_with_headers(
                ph,
                hdr_join_frags(frags, map_keys(frags), h2parsedheaders_headers(ph))
            ), mode, seen)
        } else {
            let k = head(head(pairs));
            let v = tail(head(pairs));
            let rest = tail(pairs);
            if (!al_truthy(&(hdr_name_ok(k)))) {
                ph_fail(ph, "invalid header field name")
            } else if (!al_truthy(&(hdr_value_ok(v)))) {
                ph_fail(ph, concat("invalid header field value for ", k))
            } else if (al_at(k, 0) == 58) {
                if al_truthy(&(seen_reg)) {
                    ph_fail(ph, "pseudo-header after regular header")
                } else if (mode == 2) {
                    ph_fail(ph, "pseudo-header in trailers")
                } else if seen.contains_key(k) {
                    ph_fail(ph, concat("duplicate pseudo-header ", k))
                } else if (mode == 1) {
                    if (k == ":status") {
                        parse_hdr_loop(rest, mode, None, map_put(seen, k, true), h2parsedheaders_with_status(ph, parse_status(v)), frags)
                    } else {
                        ph_fail(ph, concat("unknown response pseudo-header ", k))
                    }
                } else {
                    parse_hdr_loop(rest, mode, None, map_put(seen, k, true), ph_set_req_pseudo(ph, k, v), frags)
                }
            } else if al_truthy(&(conn_specific_hdr_p(k))) {
                ph_fail(ph, concat("connection-specific header ", k))
            } else if ((mode == 2) && al_truthy(&(forbidden_trailer_p(k)))) {
                ph_fail(ph, concat("forbidden trailer header ", k))
            } else if (k == "te") {
                if ((!(v == "trailers")) || frags.contains_key("te")) {
                    ph_fail(ph, "TE other than single trailers")
                } else {
                    parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v))
                }
            } else if ((mode == 0) && (k == "host")) {
                if (frags.contains_key("host") || (!al_truthy(&(authority_ok(v))))) {
                    ph_fail(ph, "duplicate or invalid host header")
                } else {
                    parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v))
                }
            } else if (k == "content-length") {
                parse_hdr_loop(rest, mode, true, seen, ph_add_clen(ph, v), frags)
            } else {
                parse_hdr_loop(rest, mode, true, seen, ph, hdr_frag_add(frags, k, v))
            }
        }
    }

    /// Apply the required pseudo-header and host/:authority consistency rules once all fields are parsed.
    // local
    fn finish_parsed_headers(ph: H2ParsedHeaders, mode: i64, seen: HashMap<String, bool>) -> H2ParsedHeaders {
        let method = h2parsedheaders_method(ph);
        let path = h2parsedheaders_path(ph);
        let scheme = h2parsedheaders_scheme(ph);
        let auth = h2parsedheaders_authority(ph);
        let hdrs = h2parsedheaders_headers(ph);
        let host_v = (if hdrs.contains_key("host") { hdrs.get("host") } else { "" });
        if (mode == 1) {
            let st = h2parsedheaders_status(ph);
            if (st < 100) {
                ph_fail(ph, "missing or invalid :status")
            } else if (st == 101) {
                ph_fail(ph, ":status 101 is not allowed in HTTP/2")
            } else if ((h2parsedheaders_clen(ph) >= 0) && ((st < 200) || (st == 204))) {
                ph_fail(ph, "content-length forbidden on 1xx/204 response")
            } else {
                ph
            }
        } else if (mode == 2) {
            ph
        } else if ((!seen.contains_key(":method")) || (method.len() == 0)) {
            ph_fail(ph, "missing :method")
        } else if (seen.contains_key(":authority") &&
            hdrs.contains_key("host") &&
            (!(al_truthy(&(ascii_ci_eq(auth, host_v)))))) {
            ph_fail(ph, "conflicting :authority and host")
        } else if (method == "CONNECT") {
            if (seen.contains_key(":scheme") ||
                seen.contains_key(":path") ||
                (!al_truthy(&(has_port_p(auth))))) {
                ph_fail(ph, "malformed CONNECT request")
            } else {
                ph
            }
        } else if ((!seen.contains_key(":scheme")) || (!seen.contains_key(":path"))) {
            ph_fail(ph, "missing :scheme or :path")
        } else if ((path.len() == 0) || (scheme.len() == 0)) {
            ph_fail(ph, "empty :path or :scheme")
        } else if (al_truthy(&(http_scheme_p(scheme))) &&
            (!((al_at(path, 0) == 47) || ((method == "OPTIONS") && (path == "*"))))) {
            ph_fail(ph, "invalid :path form for http/https")
        } else {
            ph
        }
    }

    /// Validate a decoded header block for mode 0 (request), 1 (response), or 2 (trailers).
    pub fn parse_header_block(pairs: Vec<(String, String)>, mode: i64) -> H2ParsedHeaders {
        parse_hdr_loop(pairs, mode, None, HashMap::new(), make_h2parsedheaders("", "", "", "", "", -1, HashMap::new(), -1), HashMap::new())
    }

    /// Split s on LF bytes from i into a reversed list of pieces.
    // local
    fn split_lf_loop(s: String, i: i64, start: i64, n: i64, acc: Vec<String>) -> Vec<String> {
        if (i >= n) {
            cons((&s[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc)
        } else if (al_at(s, i) == 10) {
            split_lf_loop(s, al_wrap((i + 1)), al_wrap((i + 1)), n, cons((&s[start..i] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
        } else {
            split_lf_loop(s, al_wrap((i + 1)), start, n, acc)
        }
    }

    /// Append (name . value) pairs for each valid value piece onto acc (reversed order).
    // local
    fn push_hdr_values(name: String, vals: Vec<String>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if vals.is_none() {
            acc
        } else {
            push_hdr_values(name, tail(vals), (if al_truthy(&(hdr_value_ok(head(vals)))) { cons(cons(name, head(vals)), acc) } else { acc }))
        }
    }

    /// Convert a regular header map into lowercased HPACK (name . value) pairs: connection-specific,
    /// pseudo, and malformed names are dropped, set-cookie is split on LF into separate fields, and
    /// values containing NUL/CR/LF are dropped so handlers can never inject header lines.
    pub fn map_to_header_pairs(m: HashMap<String, String>, keys: Vec<String>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if keys.is_none() {
            reverse(acc)
        } else {
            let k = head(keys);
            let kl = string_downcase(k);
            let v = m.get(k);
            if ((!al_truthy(&(hdr_name_ok(kl)))) ||
                (al_at(kl, 0) == 58) ||
                al_truthy(&(conn_specific_hdr_p(kl))) ||
                ((kl == "te") && (!(v == "trailers")))) {
                map_to_header_pairs(m, tail(keys), acc)
            } else if (kl == "set-cookie") {
                map_to_header_pairs(m, tail(keys), push_hdr_values(kl, reverse(split_lf_loop(v, 0, 0, v.len(), None)), acc))
            } else {
                map_to_header_pairs(m, tail(keys), push_hdr_values(kl, vec![v], acc))
            }
        }
    }

    /// Remove all pending outbound DATA entries belonging to stream sid.
    pub fn drop_pending_stream(xs: Vec<H2PendingData>, sid: i64, acc: Vec<H2PendingData>) -> Vec<H2PendingData> {
        if xs.is_none() {
            reverse(acc)
        } else {
            let p = head(xs);
            if (h2pendingdata_sid(p) == sid) {
                drop_pending_stream(tail(xs), sid, acc)
            } else {
                drop_pending_stream(tail(xs), sid, cons(p, acc))
            }
        }
    }

    /// Adjust every open per-stream send window by delta when peer SETTINGS_INITIAL_WINDOW_SIZE changes.
    pub fn adjust_stream_wins(swins: HashMap<i64, i64>, ks: Vec<i64>, delta: i64) -> HashMap<i64, i64> {
        if ks.is_none() {
            swins
        } else {
            let sid = head(ks);
            adjust_stream_wins(map_put(swins, sid, al_wrap((swins.get(sid) + delta))), tail(ks), delta)
        }
    }

    /// Return t when any stream send window exceeds the 2^31 - 1 maximum (RFC 9113 Section 6.9.2).
    pub fn stream_wins_overflow_p(swins: HashMap<i64, i64>, ks: Vec<i64>) -> bool {
        if ks.is_none() {
            None
        } else if (swins.get(head(ks)) > 2147483647) {
            true
        } else {
            stream_wins_overflow_p(swins, tail(ks))
        }
    }

    /// Reply to an optional shutdown waiter.
    // !caps: !actors
    pub fn writer_ack(reply_to: Option<Pid<H2WriterAck>>) -> bool {
        if (!reply_to.is_none()) {
            send(reply_to, acr_h2_conn::H2WriterAck::H2WDone(self_()));
        }
        true
    }

    /// Reply with confirmed GOAWAY flush and transport close status to an optional waiter.
    // !caps: !actors
    pub fn writer_ack_close(reply_to: Option<Pid<H2WriterAck>>, ok: bool) -> bool {
        if (!reply_to.is_none()) {
            send(reply_to, acr_h2_conn::H2WriterAck::H2WCloseResult(self_(), ok));
        }
        true
    }

    /// Fresh empty writer output batch.
    pub fn outbuf_new() -> H2OutBuf {
        make_h2outbuf(None, 0, 0, None)
    }

    /// Append one encoded frame to the batch, keeping wire order.
    pub fn outbuf_push(ob: H2OutBuf, wire: String) -> H2OutBuf {
        make_h2outbuf(
            cons(wire, h2outbuf_chunks(ob)),
            al_wrap((h2outbuf_bytes(ob) + wire.len())),
            al_wrap((h2outbuf_frames(ob) + 1)),
            h2outbuf_evs(ob)
        )
    }

    /// Defer one coordinator event until the bytes buffered so far have been flushed.
    pub fn outbuf_defer(ob: H2OutBuf, ev: i64) -> H2OutBuf {
        h2outbuf_with_evs(ob, cons(ev, h2outbuf_evs(ob)))
    }

    /// Drop the buffered bytes (the transport failed) while keeping the deferred events to deliver.
    pub fn outbuf_drop_bytes(ob: H2OutBuf) -> H2OutBuf {
        make_h2outbuf(None, 0, 0, h2outbuf_evs(ob))
    }

    /// Concatenate the batch into the single byte string handed to one transport write.
    pub fn outbuf_wire(ob: H2OutBuf) -> String {
        let cs = h2outbuf_chunks(ob);
        if ((!cs.is_none()) && tail(cs).is_none()) {
            head(cs)
        } else {
            bytes_concat(reverse(cs))
        }
    }

    /// Return t when n more bytes still fit the batch cap (an empty batch always accepts a frame).
    pub fn outbuf_fits_p(ob: H2OutBuf, n: i64, cap: i64) -> bool {
        let cur = h2outbuf_bytes(ob);
        ((cur == 0) || ((n >= 0) && ((cur <= cap) && (n <= al_wrap((cap - cur))))))
    }

    /// Return t when the batch reached its byte cap or 64 frames and must be flushed now.
    pub fn outbuf_full_p(ob: H2OutBuf, cap: i64) -> bool {
        ((h2outbuf_bytes(ob) >= cap) || (h2outbuf_frames(ob) >= 64))
    }

    /// Largest DATA payload to encode next: fill the rest of the batch when the remaining body fits or at
    /// least 1 KiB of room is left (so a TLS record is never split into a full record plus a 9-byte tail),
    /// otherwise size a fresh cap-sized frame that flushes the batch first.
    pub fn outbuf_data_limit(ob: H2OutBuf, cap: i64, rem: i64) -> i64 {
        let fill = al_wrap((al_wrap((cap - h2outbuf_bytes(ob))) - 9));
        if ((fill >= rem) || (fill >= 1024)) {
            fill
        } else {
            al_wrap((cap - 9))
        }
    }

    /// Return t when nothing is buffered and no event awaits a flush.
    pub fn outbuf_idle_p(ob: H2OutBuf) -> bool {
        (h2outbuf_chunks(ob).is_none() && h2outbuf_evs(ob).is_none())
    }

    /// Block until the coordinator grants more read credit, returning -1 once it tells this reader to
    /// stop. Every coordinator exit path sends that stop, so a parked reader never outlives its
    /// connection; the timeout is only a last resort for a coordinator that died without one.
    // !caps: !actors
    pub fn reader_await_credit(credits: i64) -> i64 {
        if (credits > 0) {
            credits
        } else {
            let __xar_msg = recv_timeout(30000); // recv-match
            match __xar_msg {
                None => {
                    1
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h2_conn::H2ReaderMsg::H2RdCredit(n) => {
                            al_wrap((credits + n))
                        }
                        acr_h2_conn::H2ReaderMsg::H2RdStop => {
                            -1
                        }
                    }
                }
            }
        }
    }

    /// Sum the byte lengths of a list of header block fragments.
    // local
    fn chunks_total_len(xs: Vec<String>, acc: i64) -> i64 {
        if xs.is_none() {
            acc
        } else {
            chunks_total_len(tail(xs), al_wrap((acc + head(xs).len())))
        }
    }

    /// Return t when an accumulating HEADERS+CONTINUATION block exceeds 64 frames or 256 KiB, the
    /// bound that stops CONTINUATION floods from growing memory without limit.
    pub fn header_block_too_big(chunks: Vec<String>) -> bool {
        ((chunks.len() > 64) || (chunks_total_len(chunks, 0) > 262144))
    }

    /// Set bit in the active-stream bit set for sid.
    pub fn active_set(act: HashMap<i64, i64>, sid: i64, bit: i64) -> HashMap<i64, i64> {
        map_put(act, sid, (al_map_get_or(act, sid, 0) | bit))
    }

    /// Clear bit for sid, dropping the entry once neither the stream nor its handler is live.
    pub fn active_clear(act: HashMap<i64, i64>, sid: i64, bit: i64) -> HashMap<i64, i64> {
        if (!act.contains_key(sid)) {
            act
        } else {
            let nv = (act.get(sid) & al_wrap((3 - bit)));
            if (nv == 0) {
                map_del(act, sid)
            } else {
                map_put(act, sid, nv)
            }
        }
    }

    /// Return t when sid names a stream the client has not opened yet (or an even server-push ID).
    pub fn srv_idle_p(ss: H2SrvState, sid: i64) -> bool {
        (((sid & 1) == 0) || (sid > h2srvstate_last_sid(ss)))
    }

    /// Tell this connection's reader to exit, so a reader parked on credit never outlives its
    /// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
    // !caps: !actors
    pub fn srv_wake_reader(ss: H2SrvState) -> bool {
        send(h2srvstate_reader(ss), acr_h2_conn::H2ReaderMsg::H2RdStop);
        true
    }

    /// Send a connection error GOAWAY and end the coordinator (nil result).
    // !caps: !actors
    pub fn srv_goaway(ss: H2SrvState, code: i64, detail: String) -> Option<H2SrvState> {
        send(
            h2srvstate_writer(ss),
            acr_h2_conn::H2WriterCmd::H2WGoAwayAndClose(h2srvstate_last_sid(ss), code, detail, None)
        );
        srv_wake_reader(ss);
        None
    }

    /// Drop stream sid's receive state, returning its buffered request-body bytes to the connection budget.
    pub fn srv_drop_stream(ss: H2SrvState, sid: i64) -> H2SrvState {
        let streams = h2srvstate_streams(ss);
        if (!streams.contains_key(sid)) {
            ss
        } else {
            h2srvstate_with_streams(
                h2srvstate_with_buffered(
                    ss,
                    fx_max(0, al_wrap((h2srvstate_buffered(ss) - h2srvstream_recv_bytes(streams.get(sid)))))
                ),
                map_del(streams, sid)
            )
        }
    }

    /// Discard incoming frames, keeping the reader credited, until deadline-ns. A socket closed while the
    /// peer still has frames in flight is reset, which would discard the GOAWAY the peer must read, so a
    /// flooding peer is drained briefly (and its frames thrown away) before the connection goes down.
    // local
    // !caps: (!io !actors)
    fn srv_linger_drain(ss: H2SrvState, deadline_ns: i64) -> bool {
        let rem = al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000));
        if (rem <= 0) {
            true
        } else {
            let __xar_msg = recv_timeout(rem); // recv-match
            match __xar_msg {
                None => {
                    true
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h2_conn::H2SrvCoordMsg::H2SrvInFrame(_f) => {
                            send(h2srvstate_reader(ss), acr_h2_conn::H2ReaderMsg::H2RdCredit(1));
                            srv_linger_drain(ss, deadline_ns)
                        }
                        acr_h2_conn::H2SrvCoordMsg::H2SrvInEof => {
                            true
                        }
                        acr_h2_conn::H2SrvCoordMsg::H2SrvInErr(_code, _detail) => {
                            true
                        }
                    }
                }
            }
        }
    }

    /// Answer an excessive-load peer with GOAWAY ENHANCE_YOUR_CALM, let it drain for a grace period so it
    /// actually receives that frame, then close. Ends the coordinator (nil result).
    // local
    // !caps: (!io !actors)
    fn srv_goaway_calm(ss: H2SrvState, detail: String) -> Option<H2SrvState> {
        send(
            h2srvstate_writer(ss),
            acr_h2_conn::H2WriterCmd::H2WGoAway(h2srvstate_last_sid(ss), 11, detail)
        );
        srv_linger_drain(ss, al_wrap((sys_time_ns() + 300000000)));
        send(h2srvstate_writer(ss), acr_h2_conn::H2WriterCmd::H2WStop(None));
        srv_wake_reader(ss);
        None
    }

    /// Reserve credit for one control reply (PING ACK / SETTINGS ACK): past acr-h2-max-pending-ctl
    /// replies the writer has not flushed, or acr-h2-max-ctl-frames control frames on this connection,
    /// the peer is generating excessive load, so answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the
    /// connection instead of queueing replies without bound.
    // local
    // !caps: (!io !actors)
    fn srv_ctl_reserve(ss: H2SrvState) -> Option<H2SrvState> {
        let nrecv = al_wrap((h2srvstate_ctl_recv(ss) + 1));
        if ((h2srvstate_ctl_pending(ss) >= acr_h2_max_pending_ctl()) || (nrecv > acr_h2_max_ctl_frames())) {
            srv_goaway_calm(ss, "control frame flood")
        } else {
            h2srvstate_with_ctl_recv(
                h2srvstate_with_ctl_pending(ss, al_wrap((h2srvstate_ctl_pending(ss) + 1))),
                nrecv
            )
        }
    }

    /// Queue one reserved control reply for the writer.
    // local
    // !caps: !actors
    fn srv_ctl_emit(ss: H2SrvState, wire: String) -> H2SrvState {
        send(h2srvstate_writer(ss), acr_h2_conn::H2WriterCmd::H2WSendCtl(wire));
        ss
    }

    /// Reserve credit for one control reply and queue it.
    // !caps: (!io !actors)
    pub fn srv_send_ctl(ss: H2SrvState, wire: String) -> Option<H2SrvState> {
        let res = srv_ctl_reserve(ss);
        if res.is_none() {
            None
        } else {
            srv_ctl_emit(res, wire)
        }
    }

    /// Count one consumed frame and refill the reader's credit window in batches, bounding how far the
    /// reader may run ahead of this coordinator.
    // !caps: !actors
    pub fn srv_grant_credit(ss: H2SrvState) -> H2SrvState {
        let n = al_wrap((h2srvstate_rd_consumed(ss) + 1));
        if (n < reader_refill()) {
            h2srvstate_with_rd_consumed(ss, n)
        } else {
            send(h2srvstate_reader(ss), acr_h2_conn::H2ReaderMsg::H2RdCredit(n));
            h2srvstate_with_rd_consumed(ss, 0)
        }
    }

    /// Reset stream sid with err-code and drop its receive state and open bit.
    // !caps: !actors
    pub fn srv_reset_stream(ss: H2SrvState, sid: i64, err_code: i64) -> H2SrvState {
        send(h2srvstate_writer(ss), acr_h2_conn::H2WriterCmd::H2WCancelAndReset(sid, err_code));
        h2srvstate_with_active(srv_drop_stream(ss, sid), active_clear(h2srvstate_active(ss), sid, 1))
    }

    /// True when cumulative client/server stream resets exceed the rapid-reset budget (streams-opened/2 + 1000).
    // local
    fn srv_rst_flooded_p(ss: H2SrvState) -> bool {
        (h2srvstate_rst_recv(ss) > al_wrap(((h2srvstate_streams_opened(ss) >> 1) + 1000)))
    }

    /// Account for one client-triggered or server-emitted error RST_STREAM (CVE-2023-44487 / CVE-2025-8671);
    /// terminates with GOAWAY(ENHANCE_YOUR_CALM) once the rapid-reset budget is exceeded.
    // local
    // !caps: (!io !actors)
    fn srv_count_rst(ss: H2SrvState) -> Option<H2SrvState> {
        let ss1 = h2srvstate_with_rst_recv(ss, al_wrap((h2srvstate_rst_recv(ss) + 1)));
        if al_truthy(&(srv_rst_flooded_p(ss1))) {
            srv_goaway_calm(ss, "rapid reset flood")
        } else {
            ss1
        }
    }

    /// Reset stream sid with err-code and enforce the rapid-reset / MadeYouReset flood cap.
    // !caps: (!io !actors)
    pub fn srv_reset_stream_checked(ss: H2SrvState, sid: i64, err_code: i64) -> Option<H2SrvState> {
        let __xar_t18_tmp502 = srv_count_rst(ss);
        if (__xar_t18_tmp502).is_none() {
            None
        } else {
            let ss1 = __xar_t18_tmp502;
            srv_reset_stream(ss1, sid, err_code)
        }
    }

    /// Check whether writer-triggered stream resets (e.g. WINDOW_UPDATE overflow) pushed past the flood cap.
    // !caps: (!io !actors)
    pub fn srv_check_writer_flood(ss: H2SrvState) -> Option<H2SrvState> {
        if al_truthy(&(srv_rst_flooded_p(ss))) {
            srv_goaway_calm(ss, "rapid reset flood")
        } else {
            ss
        }
    }

    /// Apply a writer lifecycle event: the stream is no longer open (kind 1 also drops receive state and counts reset).
    // !caps: !actors
    pub fn srv_apply_writer_ev(ss: H2SrvState, sid: i64, kind: i64) -> H2SrvState {
        let ss1 = h2srvstate_with_active(ss, active_clear(h2srvstate_active(ss), sid, 1));
        if (kind == 1) {
            h2srvstate_with_rst_recv(srv_drop_stream(ss1, sid), al_wrap((h2srvstate_rst_recv(ss1) + 1)))
        } else {
            ss1
        }
    }

    /// Apply a batch of deferred writer events (control acks and stream completions/resets) in wire order.
    // !caps: !actors
    pub fn srv_apply_writer_evs(ss: H2SrvState, evs: Vec<i64>) -> H2SrvState {
        if evs.is_none() {
            ss
        } else {
            let ev = head(evs);
            if (ev < 0) {
                srv_apply_writer_evs(h2srvstate_with_ctl_pending(ss, fx_max(0, al_wrap((h2srvstate_ctl_pending(ss) - 1)))), tail(evs))
            } else {
                srv_apply_writer_evs(srv_apply_writer_ev(ss, al_wrap(al_div(ev, 2)), (ev & 1)), tail(evs))
            }
        }
    }

    /// At the concurrency limit, absorb already-sent writer/handler completion events for up to ms so
    /// a stream whose END_STREAM was just written is not miscounted (the peer may legally reuse its slot).
    // !caps: !actors
    pub fn srv_await_slot(ss: H2SrvState, ms: i64) -> H2SrvState {
        if ((h2srvstate_active(ss).len() < h2srvstate_max_streams(ss)) || (ms <= 0)) {
            ss
        } else {
            let __xar_msg = recv_timeout(ms); // recv-match
            match __xar_msg {
                None => {
                    ss
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_h2_conn::H2SrvCoordMsg::H2SrvWriterEv(..)) {
                        let sid = __xar_m.sid;
                        let kind = __xar_m.kind;
                        srv_await_slot(srv_apply_writer_ev(ss, sid, kind), ms)
                    } else if matches!(__xar_m, acr_h2_conn::H2SrvCoordMsg::H2SrvWriterEvs(..)) {
                        let evs = __xar_m.evs;
                        srv_await_slot(srv_apply_writer_evs(ss, evs), ms)
                    } else if matches!(__xar_m, acr_h2_conn::H2SrvCoordMsg::H2SrvWorkerDone(..)) {
                        let sid = __xar_m.sid;
                        let w = __xar_m.w;
                        let reuse = __xar_m.reuse;
                        srv_await_slot(srv_worker_done(ss, sid, w, reuse), ms)
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| h2srvstate_workers(ss).contains_key(p))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        srv_await_slot(srv_worker_down(ss, p), ms)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Clear any pending CONTINUATION accumulation.
    pub fn srv_clear_cont(ss: H2SrvState) -> H2SrvState {
        h2srvstate_with_cont_es(h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(ss, 0), None), None)
    }

    /// Record a newly opened client stream for CVE-2023-44487 rapid-reset rate accounting.
    pub fn srv_note_open(ss: H2SrvState) -> H2SrvState {
        h2srvstate_with_streams_opened(ss, al_wrap((h2srvstate_streams_opened(ss) + 1)))
    }

    /// Handle a client RST_STREAM on non-idle sid; terminate with GOAWAY(ENHANCE_YOUR_CALM) on rapid-reset floods
    /// (allows up to streams-opened/2 + 1000 resets per connection, matching H7 burst headroom while stopping CVE-2023-44487).
    // !caps: (!io !actors)
    pub fn srv_on_rst(ss: H2SrvState, sid: i64) -> Option<H2SrvState> {
        let __xar_t18_tmp502 = srv_count_rst(ss);
        if (__xar_t18_tmp502).is_none() {
            None
        } else {
            let ss1 = __xar_t18_tmp502;
            send(h2srvstate_writer(ss1), acr_h2_conn::H2WriterCmd::H2WCancelStream(sid));
            srv_worker_cancel(h2srvstate_with_active(srv_drop_stream(ss1, sid), active_clear(h2srvstate_active(ss1), sid, 1)), sid)
        }
    }

    /// Handle a non-ACK SETTINGS frame from the client.
    // !caps: (!io !actors)
    pub fn srv_on_settings(ss: H2SrvState, payload: String) -> Option<H2SrvState> {
        let ht0 = h2srvstate_peer_hdr_tbl(ss);
        let iw0 = h2srvstate_peer_init_win(ss);
        let sv = parse_settings_for_role(
            payload,
            0,
            payload.len(),
            make_h2settingsvals(true, 0, ht0, iw0, h2srvstate_peer_max_frame(ss), 0, ht0, iw0),
            None
        );
        if (!al_truthy(&(h2settingsvals_ok(sv)))) {
            srv_goaway(ss, h2settingsvals_err_code(sv), "invalid SETTINGS")
        } else {
            let acked = srv_ctl_reserve(ss);
            if acked.is_none() {
                None
            } else {
                let writer = h2srvstate_writer(acked);
                send(
                    writer,
                    acr_h2_conn::H2WriterCmd::H2WPeerSettings(
                        h2settingsvals_max_frame(sv),
                        h2settingsvals_init_win(sv),
                        h2settingsvals_hdr_tbl(sv),
                        h2settingsvals_min_hdr_tbl(sv),
                        h2settingsvals_peak_init_win(sv)
                    )
                );
                srv_ctl_emit(acked, acr_h2_frame_settings_ack());
                h2srvstate_with_got_settings(
                    h2srvstate_with_peer_hdr_tbl(
                        h2srvstate_with_peer_init_win(
                            h2srvstate_with_peer_max_frame(acked, h2settingsvals_max_frame(sv)),
                            h2settingsvals_init_win(sv)
                        ),
                        h2settingsvals_hdr_tbl(sv)
                    ),
                    true
                )
            }
        }
    }

    /// Notify all active server connection coordinators to stop gracefully.
    // !caps: !actors
    pub fn stop_all_srv_conns(conns: Vec<Pid<H2SrvCoordMsg>>) -> bool {
        if conns.is_none() {
            true
        } else {
            send(head(conns), acr_h2_conn::H2SrvCoordMsg::H2SrvStopConn);
            stop_all_srv_conns(tail(conns))
        }
    }

    /// After asking the accepter to stop, close every descriptor it still hands over until it confirms exit.
    // !caps: (!io !actors)
    pub fn h2_srv_mgr_drain() -> bool {
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h2_conn::H2SrvMgrMsg::H2MgrAccept(cfd) => {
                        net::acr_tcp_close(cfd);
                        h2_srv_mgr_drain()
                    }
                    acr_h2_conn::H2SrvMgrMsg::H2MgrAccepterDone => {
                        true
                    }
                }
            }
        }
    }

    /// TCP accept loop forwarding accepted fds to the manager; the stop request is checked before every
    /// accept, and the manager is told when the loop has exited.
    // !caps: (!io !actors)
    pub fn h2_accept_loop(lfd: i64, mgr: Pid<H2SrvMgrMsg>) -> Symbol {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                let cfd = net::acr_tcp_accept_opt(lfd, 200);
                if (!cfd.is_none()) {
                    send(mgr, acr_h2_conn::H2SrvMgrMsg::H2MgrAccept(cfd));
                }
                h2_accept_loop(lfd, mgr)
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h2_conn::H2AcceptMsg::H2AcceptStop => {
                        send(mgr, acr_h2_conn::H2SrvMgrMsg::H2MgrAccepterDone);
                        sym("stopped")
                    }
                }
            }
        }
    }

    /// Worker state of a worker told to stop (pool full or idle retirement) whose down notice is pending.
    // local
    fn srv_retired_tag() -> i64 {
        -1152921504606846976
    }

    /// Idle workers a connection keeps for reuse: at most 32 and never more than max-streams.
    pub fn srv_pool_cap(ss: H2SrvState) -> i64 {
        fx_min(32, h2srvstate_max_streams(ss))
    }

    /// Largest request or response body (bytes) a job may carry and still return its worker to the pool. An idle
    /// pooled worker keeps its whole heap until it next runs, so a larger body would stay resident for up to its
    /// minute of idleness on each of up to 32 idle workers per connection; such a worker is retired instead.
    // local
    fn srv_reuse_max_body() -> i64 {
        65535
    }

    /// True when neither the request body nor the response body of a finished job exceeds srv-reuse-max-body,
    /// so its worker may be pooled.
    pub fn srv_small_job_p(req_body: String, resp_body: String) -> bool {
        ((req_body.len() <= srv_reuse_max_body()) && (resp_body.len() <= srv_reuse_max_body()))
    }

    /// Most recently pooled idle worker, or nil when none is idle (the caller then spawns a fresh one).
    pub fn srv_worker_take(ss: H2SrvState) -> Option<Pid<H2WorkerMsg>> {
        let idle = h2srvstate_idle(ss);
        if idle.is_none() {
            None
        } else {
            head(idle)
        }
    }

    /// Record worker w (the pooled head or a freshly spawned one) as running stream sid.
    pub fn srv_worker_assign(ss: H2SrvState, w: Pid<H2WorkerMsg>, sid: i64) -> H2SrvState {
        let idle = h2srvstate_idle(ss);
        h2srvstate_with_wsid(
            h2srvstate_with_workers(
                h2srvstate_with_idle(ss, (if ((!idle.is_none()) && (head(idle) == w)) { tail(idle) } else { idle })),
                map_put(h2srvstate_workers(ss), w, sid)
            ),
            map_put(h2srvstate_wsid(ss), sid, w)
        )
    }

    /// After a client reset of stream sid, mark its running worker cancelled. As before pooling, the handler
    /// runs to completion and keeps its slot (the writer drops its response), but the worker is never reused.
    pub fn srv_worker_cancel(ss: H2SrvState, sid: i64) -> H2SrvState {
        let m = h2srvstate_wsid(ss);
        if (!m.contains_key(sid)) {
            ss
        } else {
            h2srvstate_with_wsid(
                h2srvstate_with_workers(ss, map_put(h2srvstate_workers(ss), m.get(sid), al_wrap((0 - sid)))),
                map_del(m, sid)
            )
        }
    }

    /// Tell worker w to exit, keeping it tracked until its down notice arrives.
    // local
    // !caps: !actors
    fn srv_retire_worker(ss: H2SrvState, w: Pid<H2WorkerMsg>) -> H2SrvState {
        send(w, acr_h2_conn::H2WorkerMsg::H2WkStop);
        h2srvstate_with_workers(ss, map_put(h2srvstate_workers(ss), w, srv_retired_tag()))
    }

    /// Remove pid p from a worker list.
    // local
    fn remove_pid(xs: Vec<Pid<H2WorkerMsg>>, p: Pid<H2WorkerMsg>, acc: Vec<Pid<H2WorkerMsg>>) -> Vec<Pid<H2WorkerMsg>> {
        if xs.is_none() {
            reverse(acc)
        } else if (head(xs) == p) {
            remove_pid(tail(xs), p, acc)
        } else {
            remove_pid(tail(xs), p, cons(head(xs), acc))
        }
    }

    /// A worker finished stream sid cleanly (response queueing follows on the writer): release the handler
    /// bit (bit 1 remains held until writer completion) and pool the worker, or stop it past the pool bound,
    /// when the stream was reset, or when the job carried a large body (reuse nil).
    // !caps: !actors
    pub fn srv_worker_done(ss: H2SrvState, sid: i64, w: Pid<H2WorkerMsg>, reuse: bool) -> H2SrvState {
        let workers = h2srvstate_workers(ss);
        let st = al_map_get_or(workers, w, 0);
        if (!((st == sid) || (st == al_wrap((0 - sid))))) {
            ss
        } else {
            let ss1 = h2srvstate_with_wsid(
                h2srvstate_with_active(ss, active_clear(h2srvstate_active(ss), sid, 2)),
                map_del(h2srvstate_wsid(ss), sid)
            );
            if (al_truthy(&(reuse)) && (st == sid) && (h2srvstate_idle(ss1).len() < srv_pool_cap(ss1))) {
                send(w, acr_h2_conn::H2WorkerMsg::H2WkPooled);
                h2srvstate_with_idle(
                    h2srvstate_with_workers(ss1, map_put(workers, w, 0)),
                    cons(w, h2srvstate_idle(ss1))
                )
            } else {
                srv_retire_worker(ss1, w)
            }
        }
    }

    /// A monitored worker exited. One still running a stream crashed, so that stream is reset with INTERNAL_ERROR
    /// (when still open) and both its open and handler bits are cleared (the writer reports no end for a reset);
    /// a cancelled one releases the handler slot of its reset stream; an idle one leaves the pool.
    // !caps: !actors
    pub fn srv_worker_down(ss: H2SrvState, p: Pid<H2WorkerMsg>) -> H2SrvState {
        let st = h2srvstate_workers(ss).get(p);
        let ss1 = h2srvstate_with_workers(ss, map_del(h2srvstate_workers(ss), p));
        if (st == srv_retired_tag()) {
            ss1
        } else if (st == 0) {
            h2srvstate_with_idle(ss1, remove_pid(h2srvstate_idle(ss1), p, None))
        } else if (st > 0) {
            send(h2srvstate_writer(ss1), acr_h2_conn::H2WriterCmd::H2WResetIfOpen(st, 2));
            h2srvstate_with_wsid(
                h2srvstate_with_active(ss1, active_clear(h2srvstate_active(ss1), st, 3)),
                map_del(h2srvstate_wsid(ss1), st)
            )
        } else {
            h2srvstate_with_active(ss1, active_clear(h2srvstate_active(ss1), al_wrap((0 - st)), 2))
        }
    }

    /// An idle worker asked to retire after a long idle spell: stop it while it is still idle (a job
    /// already sent to it wins, and the worker serves that job instead).
    // !caps: !actors
    pub fn srv_worker_idle_exit(ss: H2SrvState, w: Pid<H2WorkerMsg>) -> H2SrvState {
        let workers = h2srvstate_workers(ss);
        if (workers.contains_key(w) && (workers.get(w) == 0)) {
            srv_retire_worker(h2srvstate_with_idle(ss, remove_pid(h2srvstate_idle(ss), w, None)), w)
        } else {
            ss
        }
    }

    /// After reporting a finished job, wait for the coordinator's verdict: t once pooled, nil to exit (told to
    /// stop, coordinator gone, or no verdict by deadline-ns because the coordinator loop ended while the handler
    /// swallowed its stop). Stray messages, such as a handler's leftovers, are dropped so no job inherits them.
    /// rem-ms is the wait left until deadline-ns, which the caller derives on entry, so stray messages never
    /// extend the deadline.
    // !caps: (!io !actors)
    pub fn srv_worker_verdict(coord: Pid<H2SrvCoordMsg>, deadline_ns: i64, rem_ms: i64) -> bool {
        if (rem_ms <= 0) {
            None
        } else {
            let __xar_msg = recv_timeout(rem_ms); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_h2_conn::H2WorkerMsg::H2WkPooled) {
                        true
                    } else if matches!(__xar_m, acr_h2_conn::H2WorkerMsg::H2WkStop) {
                        None
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == coord))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        srv_worker_verdict(coord, deadline_ns, al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000)))
                    }
                }
            }
        }
    }

    /// Send a stop to each worker in ws.
    // local
    // !caps: !actors
    fn stop_worker_list(ws: Vec<Pid<H2WorkerMsg>>) -> bool {
        if ws.is_none() {
            true
        } else {
            send(head(ws), acr_h2_conn::H2WorkerMsg::H2WkStop);
            stop_worker_list(tail(ws))
        }
    }

    /// Tell every live worker to exit as the connection ends: idle ones exit at once and running ones as soon
    /// as their handler returns (the closed writer drops their responses).
    // !caps: !actors
    pub fn srv_stop_workers(ss: H2SrvState) -> bool {
        stop_worker_list(map_keys(h2srvstate_workers(ss)))
    }

    /// Encode response status + headers with a single-slot HPACK cache (reused when status, headers and HpackCtx match).
    /// Returns #(hblock new-hpack new-rcache).
    pub fn resp_hpack_encode(hp: Hpackctx, rc: Option<H2RespHpCache>, st: i64, headers: HashMap<String, String>) -> (String, Hpackctx, Option<H2RespHpCache>) {
        if ((!rc.is_none()) &&
            (h2resphpcache_st(rc) == st) &&
            al_eq(h2resphpcache_hp(rc), hp) &&
            (headers.len() == h2resphpcache_hdrs(rc).len()) &&
            (h2resphpcache_hdrs(rc) == headers)) {
            vec![h2resphpcache_blk(rc), hp, rc]
        } else {
            let sts = (if (st == 200) { "200" } else { st.to_string() });
            let reg = map_to_header_pairs(headers, map_keys(headers), None);
            let enc = acr_h2_hpack_encode(hp, cons(cons(":status", sts), reg), true);
            let hp1 = tail(enc);
            vec![
                head(enc),
                hp1,
                (if al_eq(hp1, hp) { make_h2resphpcache(st, headers, hp1, head(enc)) } else { rc })
            ]
        }
    }

    /// Fields of the interim RFC 8297 103 Early Hints HEADERS frame a handler requested through the reserved
    /// :early-hints key (comma-joined Link values), or nil when absent, empty, or the final status is 304, 4xx or 5xx.
    // local
    fn resp_early_hints_info(st: i64, headers: HashMap<String, String>) -> Option<HashMap<String, String>> {
        let v = headers.get(":early-hints");
        if (stringp(v) && (v.len() > 0) && (st >= 200) && (st <= 399) && (!(st == 304))) {
            HashMap::from([("link", v)])
        } else {
            None
        }
    }

    /// The final response fields without the reserved :early-hints key (zero copy when it is absent).
    // local
    fn resp_strip_early_hints(headers: HashMap<String, String>) -> HashMap<String, String> {
        if headers.contains_key(":early-hints") {
            map_del(headers, ":early-hints")
        } else {
            headers
        }
    }

    /// Queue a handler response on the writer: the interim 103 Early Hints HEADERS frame first when requested
    /// (no END_STREAM), then the final HEADERS and DATA.
    // !caps: !actors
    pub fn srv_send_resp(writer: Pid<H2WriterCmd>, sid: i64, status: i64, headers: HashMap<String, String>, body: String) -> bool {
        {
            let __xar_t18_tmp502 = resp_early_hints_info(status, headers);
            if (__xar_t18_tmp502).is_none() {
                None;
            } else {
                let info = __xar_t18_tmp502;
                send(writer, acr_h2_conn::H2WriterCmd::H2WSendInfo(sid, info));
            }
        }
        send(
            writer,
            acr_h2_conn::H2WriterCmd::H2WSendResp(sid, status, resp_strip_early_hints(headers), body)
        );
        true
    }

}

