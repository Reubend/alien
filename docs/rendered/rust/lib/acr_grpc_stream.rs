// [Alien pure view (rust) | 125 fns, 22 structs | 74 effectful]
// effects: spawn=4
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

pub mod acr_grpc_stream {
    // export: grpctlslink, make-grpctlslink, grpctlslink-transport, grpctlslink-ctl, grpctlslink-cipher, grpctlslink-alpn, grpctlslink-peer-cert, grpcstreamresponse, make-grpcstreamresponse, grpcstreamresponse-status, grpcstreamresponse-message, grpcstreamresponse-messages, grpcstreamresponse-headers, grpcstreamresponse-trailers, grpcrecvitem, grpcrecvmsg, grpcrecveof, grpcrecverr, grpcfeedres, grpcfeedres-buf, grpcfeedres-msgs, grpcfeedres-err, grpcinput, grpc-input-empty, grpc-input-pending-p, grpc-feed-frames, grpc-msgs-bytes, msgqueue, make-msgqueue, msgqueue-front, msgqueue-back, msgqueue-count, msgqueue-bytes, mq-empty, mq-empty-p, mq-push-one, mq-push-list, mq-pop, mq-peek, mq-to-list, mq-pressure-bytes, mq-max-queued-msgs, grpc-max-conn-buf, grpc-in-buffered, grpc-buf-sub, grpc-tls-link, grpc-h2-tls-transport, grpc-h2-start-tls, grpc-h2-connect-tls, grpc-h2-tls-rekey, grpc-status-name-impl, grpc-code-impl, gs-decode-frame-impl, gs-write-loop-impl, tls-opts-ok-impl, gs-hs-ms-impl, gsreadframe, gsrfok, gsrferr, gsrfeof, gs-read-frame-step, grpcresponse, make-grpcresponse, grpcresponse-status, grpcresponse-message, grpcresponse-payload, grpcresponse-headers, grpcresponse-trailers, grpcclient, make-grpcclient, grpcclient-h2, grpcclient-transport, grpcclient-ctl, grpcclient-authority, grpcclient-cipher, grpcclient-alpn, grpcclient-peer-cert, grpc-connect-impl, grpc-connect-tls-impl, grpc-call-raw-impl, grpc-call-stream-impl, grpc-call-impl, grpc-rekey-impl, grpc-close-impl, grpcstreamconn, grpcstreamconn-transport, grpcstreamconn-ctl, grpcstreamconn-authority, grpcstreamconn-cipher, grpcstreamconn-alpn, grpcstreamconn-peer-cert, grpcclientstream, grpcclientstream-sid, grpc-stream-connect, grpc-stream-connect-opts, grpc-stream-connect-tls, grpc-stream-connect-tls-opts, grpc-open-bidi, grpc-open-client-stream, grpc-client-send, grpc-client-close-send, grpc-client-recv, grpc-client-recv-timeout, grpc-client-cancel, grpc-client-finish, grpc-stream-rekey, grpc-stream-close, gsmgrmsg, gsmgraccept, gsmgracceptordone, gsmgrstop, gspoolmsg, gshsdone, gsacceptack, gsacceptacked, gsmgrreply, gsmgrstopped, gs-tcp-accept-loop, gs-tls-accept-loop

    use acr_net as net;

    use acr_h2 as h2;

    use acr_h2_hpack as hp;

    use acr_h2_conn as h2c;

    use acr_tls as tls;

    use acr_proto as pb;

    use acr_supervisor as sup;

    use result::*;

    use acr_grpc_codec as gc;

    use acr_grpc_tls as gt;

    /// An established TLS 1.3 ALPN h2 link: actor-backed H2 transport, writer control handle,
    /// and negotiated cipher suite, ALPN protocol and peer certificate (DER, "" when none).
    pub struct GrpcTlsLink {
        pub transport: h2::H2transport,
        pub ctl: Pid<gt::Grpctlsctl>,
        pub cipher: i64,
        pub alpn: String,
        pub peer_cert: String,
    }

    pub fn make_grpctlslink(transport: h2::H2transport, ctl: Pid<gt::Grpctlsctl>, cipher: i64, alpn: String, peer_cert: String) -> GrpcTlsLink {
        GrpcTlsLink { transport, ctl, cipher, alpn, peer_cert }
    }

    /// Outcome of a unary call: status code, decoded grpc-message, response payload ("" unless OK),
    /// initial response headers, and trailers.
    pub struct GrpcResponse {
        pub status: i64,
        pub message: String,
        pub payload: String,
        pub headers: HashMap<String, String>,
        pub trailers: HashMap<String, String>,
    }

    pub fn make_grpcresponse(status: i64, message: String, payload: String, headers: HashMap<String, String>, trailers: HashMap<String, String>) -> GrpcResponse {
        GrpcResponse { status, message, payload, headers, trailers }
    }

    /// A connected unary/server-streaming gRPC client over h2c or TLS 1.3 ALPN h2.
    pub struct GrpcClient {
        pub h2: h2::H2client,
        pub transport: h2::H2transport,
        pub ctl: Option<Pid<gt::Grpctlsctl>>,
        pub authority: String,
        pub cipher: i64,
        pub alpn: String,
        pub peer_cert: String,
    }

    pub fn make_grpcclient(h2: h2::H2client, transport: h2::H2transport, ctl: Option<Pid<gt::Grpctlsctl>>, authority: String, cipher: i64, alpn: String, peer_cert: String) -> GrpcClient {
        GrpcClient { h2, transport, ctl, authority, cipher, alpn, peer_cert }
    }

    /// Canonical upper-case name of a gRPC status code, or "CODE_<n>" for codes outside 0..16.
    pub fn grpc_status_name_impl(code: i64) -> String {
        let names = vec![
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
        ];
        if ((code >= 0) && (code <= 16)) {
            nth(code, names)
        } else {
            concat("CODE_", code.to_string())
        }
    }

    /// Position of name in names from i, or -1.
    // local
    fn code_index(names: Vec<Symbol>, name: Symbol, i: i64) -> i64 {
        if names.is_none() {
            -1
        } else if al_eq(head(names), name) {
            i
        } else {
            code_index(tail(names), name, al_wrap((i + 1)))
        }
    }

    /// Status code for a lowercase symbol name ('ok .. 'unauthenticated), or -1 for unknown.
    pub fn grpc_code_impl(name: Symbol) -> i64 {
        code_index(vec![
            sym("ok"),
            sym("cancelled"),
            sym("unknown"),
            sym("invalid-argument"),
            sym("deadline-exceeded"),
            sym("not-found"),
            sym("already-exists"),
            sym("permission-denied"),
            sym("resource-exhausted"),
            sym("failed-precondition"),
            sym("aborted"),
            sym("out-of-range"),
            sym("unimplemented"),
            sym("internal"),
            sym("unavailable"),
            sym("data-loss"),
            sym("unauthenticated")
        ], name, 0)
    }

    /// Decode frames, preserving the stream ID of a zero WINDOW_UPDATE for scoped validation.
    pub fn gs_decode_frame_impl(buf: String) -> h2::H2framedecoderes {
        if ((buf.len() >= 13) &&
            (al_at(buf, 0) == 0) &&
            (gc::rd_u16(buf, 1) == 4) &&
            (al_at(buf, 3) == 8) &&
            ((gc::rd_u32(buf, 9) & 2147483647) == 0)) {
            h2::h2frameok(
                h2::make_h2frame(
                    8,
                    al_at(buf, 4),
                    (gc::rd_u32(buf, 5) & 2147483647),
                    (&buf[9..13] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                ),
                (&buf[13..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else {
            h2::acr_h2_decode_frame(buf, 16384)
        }
    }

    /// Result of one O(N) cursor-based HTTP/2 frame read on a gRPC transport (zero per-read or per-frame O(N^2) copy).
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsReadFrame {
        GsRfOk(h2::H2frame, String, i64),
        GsRfErr(i64, String),
        GsRfEof,
    }

    /// Gather transport chunks in O(N) until at least need bytes are collected, joining once; returns nil on EOF.
    // local
    // !caps: (!io !actors !try)
    fn gs_gather_at_least(tr: h2::H2transport, chunks: Vec<String>, got: i64, need: i64) -> Option<String> {
        if (got >= need) {
            if tail(chunks).is_none() {
                head(chunks)
            } else {
                bytes_concat(reverse(chunks))
            }
        } else {
            let chunk = gt::tr_read(tr, 65536);
            if (chunk.is_none() || (chunk.len() == 0)) {
                None
            } else {
                gs_gather_at_least(tr, cons(chunk, chunks), al_wrap((got + chunk.len())), need)
            }
        }
    }

    /// Read and validate one HTTP/2 frame from tr + buf[off..) in strictly O(wire) time, advancing off in place and
    /// compacting only when more bytes must be read from tr (preserving zero WINDOW_UPDATE stream IDs for scoped checks).
    // !caps: (!io !actors !try)
    pub fn gs_read_frame_step(tr: h2::H2transport, buf: String, off: i64) -> GsReadFrame {
        let blen = buf.len();
        let avail = al_wrap((blen - off));
        if (avail < 9) {
            let nb = gs_gather_at_least(tr, if (avail == 0) {
                None
            } else {
                vec![
                    if (off == 0) {
                        buf
                    } else {
                        (&buf[off..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    }
                ]
            }, avail, 9);
            if nb.is_none() {
                acr_grpc_stream::GsReadFrame::GsRfEof
            } else {
                gs_read_frame_step(tr, nb, 0)
            }
        } else {
            let plen = hp::read_u24_be(buf, off);
            let ftype = al_at(buf, al_wrap((off + 3)));
            let flags = al_at(buf, al_wrap((off + 4)));
            let sid = hp::read_u31_be(buf, al_wrap((off + 5)));
            if (plen > 16384) {
                acr_grpc_stream::GsReadFrame::GsRfErr(6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE")
            } else {
                let need = al_wrap((9 + plen));
                if (avail < need) {
                    let nb = gs_gather_at_least(tr, vec![
                        if (off == 0) {
                            buf
                        } else {
                            (&buf[off..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                        }
                    ], avail, need);
                    if nb.is_none() {
                        acr_grpc_stream::GsReadFrame::GsRfEof
                    } else {
                        gs_read_frame_step(tr, nb, 0)
                    }
                } else {
                    let pstart = al_wrap((off + 9));
                    let next = al_wrap((off + need));
                    let payload = if (plen == 0) {
                        ""
                    } else {
                        (&buf[pstart..next] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    };
                    let nbuf = (if (next == blen) { "" } else { buf });
                    let noff = (if (next == blen) { 0 } else { next });
                    let frame = h2::make_h2frame(ftype, flags, sid, payload);
                    if ((ftype == 8) && (plen == 4) && (hp::read_u31_be(payload, 0) == 0)) {
                        acr_grpc_stream::GsReadFrame::GsRfOk(frame, nbuf, noff)
                    } else {
                        let __xar_t18_tmp807 = hp::validate_h2_frame(frame);
                        if (__xar_t18_tmp807).is_none() {
                            acr_grpc_stream::GsReadFrame::GsRfOk(frame, nbuf, noff)
                        } else {
                            let verr = __xar_t18_tmp807;
                            acr_grpc_stream::GsReadFrame::GsRfErr(head(verr), tail(verr))
                        }
                    }
                }
            }
        }
    }

    /// Write data from off in 256 KiB chunks, each under its own ms budget.
    // !caps: (!io !actors !try)
    pub fn gs_write_loop_impl(tr: h2::H2transport, data: String, off: i64, ms: i64) -> bool {
        if (off >= data.len()) {
            true
        } else {
            let end = gc::imin(data.len(), al_wrap((off + 262144)));
            if al_truthy(&(gt::tr_write_all(
                    tr,
                    (&data[off..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    ms
                ))) {
                gs_write_loop_impl(tr, data, end, ms)
            } else {
                None
            }
        }
    }

    /// True for a TLS option value naming a supported key kind and cipher preference.
    pub fn tls_opts_ok_impl(key: String, cert_der: String, topts: HashMap<Symbol, String>) -> bool {
        let kk = al_map_get_or(topts, sym("key-kind"), "ed25519");
        let cp = al_map_get_or(topts, sym("cipher-pref"), "");
        (
            (key.len() == 32) &&
            (
                (cert_der.len() > 0) &&
                (
                    ((kk == "ed25519") || (kk == "p256")) &&
                    ((cp == "") || ((cp == "aes128gcm") || (cp == "chacha20")))
                )
            )
        )
    }

    /// Handshake budget from 'timeout-ms option (1..9 digits) or dflt; -1 if malformed.
    pub fn gs_hs_ms_impl(topts: HashMap<Symbol, String>, dflt: i64) -> i64 {
        let s = al_map_get_or(topts, sym("timeout-ms"), "");
        if (!topts.contains_key(sym("timeout-ms"))) {
            dflt
        } else if ((s.len() == 0) || (s.len() > 9)) {
            -1
        } else {
            gc::parse_digits(s, 0, s.len(), 0)
        }
    }

    /// Outcome of a streaming or client-streaming call: status code, decoded grpc-message,
    /// received messages in order, initial response headers, and trailers.
    pub struct GrpcStreamResponse {
        pub status: i64,
        pub message: String,
        pub messages: Vec<String>,
        pub headers: HashMap<String, String>,
        pub trailers: HashMap<String, String>,
    }

    pub fn make_grpcstreamresponse(status: i64, message: String, messages: Vec<String>, headers: HashMap<String, String>, trailers: HashMap<String, String>) -> GrpcStreamResponse {
        GrpcStreamResponse { status, message, messages, headers, trailers }
    }

    /// One item received incrementally from a server or client gRPC stream.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GrpcRecvItem {
        GrpcRecvMsg(String),
        GrpcRecvEof,
        GrpcRecvErr(i64, String),
    }

    /// Unfinished gRPC message. The prefix is at most four bytes; payload fragments are compacted in batches.
    pub struct GrpcInput {
        pub prefix: String,
        pub size: i64,
        pub buffered: i64,
        pub blocks: Vec<String>,
        pub tail: Vec<String>,
        pub tail_bytes: i64,
    }

    pub fn make_grpcinput(prefix: String, size: i64, buffered: i64, blocks: Vec<String>, tail: Vec<String>, tail_bytes: i64) -> GrpcInput {
        GrpcInput { prefix, size, buffered, blocks, tail, tail_bytes }
    }

    /// Result of feeding one DATA chunk into an incremental 5-byte gRPC frame decoder.
    pub struct GrpcFeedRes {
        pub buf: GrpcInput,
        pub msgs: Vec<String>,
        pub err: Option<(i64, String)>,
    }

    pub fn make_grpcfeedres(buf: GrpcInput, msgs: Vec<String>, err: Option<(i64, String)>) -> GrpcFeedRes {
        GrpcFeedRes { buf, msgs, err }
    }

    /// Sum of byte lengths across a list of decoded messages.
    pub fn grpc_msgs_bytes(msgs: Vec<String>, acc: i64) -> i64 {
        if msgs.is_none() {
            acc
        } else {
            grpc_msgs_bytes(tail(msgs), al_wrap((acc + head(msgs).len())))
        }
    }

    /// O(1) amortized two-list FIFO queue (front . rev-back) tracking message count and payload bytes.
    pub struct MsgQueue {
        pub front: Vec<String>,
        pub back: Vec<String>,
        pub count: i64,
        pub bytes: i64,
    }

    pub fn make_msgqueue(front: Vec<String>, back: Vec<String>, count: i64, bytes: i64) -> MsgQueue {
        MsgQueue { front, back, count, bytes }
    }

    /// Construct an empty MsgQueue.
    pub fn mq_empty() -> MsgQueue {
        make_msgqueue(None, None, 0, 0)
    }

    /// True when MsgQueue q holds no messages.
    pub fn mq_empty_p(q: MsgQueue) -> bool {
        (msgqueue_count(q) == 0)
    }

    /// Push one message onto the back of q in O(1).
    pub fn mq_push_one(q: MsgQueue, m: String) -> MsgQueue {
        make_msgqueue(
            msgqueue_front(q),
            cons(m, msgqueue_back(q)),
            al_wrap((msgqueue_count(q) + 1)),
            al_wrap((msgqueue_bytes(q) + m.len()))
        )
    }

    /// Push a list of newly decoded messages (in chronological order) onto q in O(k).
    pub fn mq_push_list(q: MsgQueue, ms: Vec<String>) -> MsgQueue {
        if ms.is_none() {
            q
        } else {
            mq_push_list(mq_push_one(q, head(ms)), tail(ms))
        }
    }

    /// Pop the oldest message from q in O(1) amortized time, returning (cons msg-or-nil updated-q).
    pub fn mq_pop(q: MsgQueue) -> (Option<String>, MsgQueue) {
        let fr = msgqueue_front(q);
        let bk = msgqueue_back(q);
        if (!fr.is_none()) {
            let m = head(fr);
            cons(
                m,
                make_msgqueue(
                    tail(fr),
                    bk,
                    al_wrap((msgqueue_count(q) - 1)),
                    al_wrap((msgqueue_bytes(q) - m.len()))
                )
            )
        } else if (!bk.is_none()) {
            let rev = reverse(bk);
            let m = head(rev);
            cons(
                m,
                make_msgqueue(
                    tail(rev),
                    None,
                    al_wrap((msgqueue_count(q) - 1)),
                    al_wrap((msgqueue_bytes(q) - m.len()))
                )
            )
        } else {
            cons(None, q)
        }
    }

    /// Peek at the oldest message in q (normalizing front if needed), returning (cons msg-or-nil normalized-q).
    pub fn mq_peek(q: MsgQueue) -> (Option<String>, MsgQueue) {
        let fr = msgqueue_front(q);
        let bk = msgqueue_back(q);
        if (!fr.is_none()) {
            cons(head(fr), q)
        } else if (!bk.is_none()) {
            let rev = reverse(bk);
            cons(head(rev), make_msgqueue(rev, None, msgqueue_count(q), msgqueue_bytes(q)))
        } else {
            cons(None, q)
        }
    }

    /// Materialize all queued messages in FIFO order.
    pub fn mq_to_list(q: MsgQueue) -> Vec<String> {
        append(msgqueue_front(q), reverse(msgqueue_back(q)))
    }

    /// Backpressure byte accounting for complete queued messages: payload bytes + 64 bytes per message overhead.
    pub fn mq_pressure_bytes(q: MsgQueue) -> i64 {
        al_wrap((msgqueue_bytes(q) + al_wrap((msgqueue_count(q) * 64))))
    }

    /// Hard per-stream queued complete-message count cap above which WINDOW_UPDATE credit is withheld.
    pub fn mq_max_queued_msgs() -> i64 {
        4096
    }

    /// Per-connection buffered request-body byte cap across all open server streams (16 MiB, matching acr_h2).
    pub fn grpc_max_conn_buf() -> i64 {
        16777216
    }

    /// Total unread request bytes held in a streaming input buffer and its decoded message queue (including 64 B/msg overhead).
    pub fn grpc_in_buffered(buf: GrpcInput, mq: MsgQueue) -> i64 {
        al_wrap((al_wrap((grpcinput_prefix(buf).len() + grpcinput_buffered(buf))) + al_wrap((msgqueue_bytes(mq) + al_wrap((msgqueue_count(mq) * 64))))))
    }

    /// Subtract released bytes from a connection buffer counter, clamping at zero.
    pub fn grpc_buf_sub(cur: i64, delta: i64) -> i64 {
        let n = al_wrap((cur - delta));
        if (n > 0) {
            n
        } else {
            0
        }
    }

    /// Start at a message boundary with no retained bytes.
    pub fn grpc_input_empty() -> GrpcInput {
        make_grpcinput("", -1, 0, None, None, 0)
    }

    /// True for an unfinished prefix or payload (including a parsed prefix with no payload yet).
    pub fn grpc_input_pending_p(in_: GrpcInput) -> bool {
        ((grpcinput_size(in_) >= 0) || (grpcinput_prefix(in_).len() > 0))
    }

    /// Keep small fragments until 4 KiB is available, then compact once. Each stored block is at least
    /// 4 KiB and each unmerged fragment is nonempty, bounding list overhead even on one-byte DATA.
    // local
    fn input_push(in_: GrpcInput, piece: String) -> GrpcInput {
        let tail_2 = grpcinput_tail(in_);
        let blocks = grpcinput_blocks(in_);
        let pending = al_wrap((grpcinput_tail_bytes(in_) + piece.len()));
        let total = al_wrap((grpcinput_buffered(in_) + piece.len()));
        let size = grpcinput_size(in_);
        if (pending < 4096) {
            make_grpcinput("", size, total, blocks, cons(piece, tail_2), pending)
        } else {
            let block = (if tail_2.is_none() { piece } else { bytes_concat(reverse(cons(piece, tail_2))) });
            make_grpcinput("", size, total, cons(block, blocks), None, 0)
        }
    }

    /// Flatten an entire payload once. Unfragmented messages need only the final slice.
    // local
    fn input_finish(in_: GrpcInput, last: String) -> String {
        let blocks = grpcinput_blocks(in_);
        let tail_2 = grpcinput_tail(in_);
        if (blocks.is_none() && tail_2.is_none()) {
            last
        } else {
            bytes_concat(append(reverse(blocks), reverse(cons(last, tail_2))))
        }
    }

    /// Parse each five-byte prefix once and walk new DATA by offset, retaining only unfinished payload segments.
    // local
    fn feed_loop(in_: GrpcInput, chunk: String, off: i64, max_recv: i64, acc: Vec<String>) -> GrpcFeedRes {
        let size = grpcinput_size(in_);
        let avail = al_wrap((chunk.len() - off));
        if (avail == 0) {
            make_grpcfeedres(in_, reverse(acc), None)
        } else if (size < 0) {
            let prefix = grpcinput_prefix(in_);
            let need = al_wrap((5 - prefix.len()));
            if (avail < need) {
                make_grpcfeedres(
                    make_grpcinput(
                        concat(prefix, (&chunk[off..chunk.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                        -1,
                        0,
                        None,
                        None,
                        0
                    ),
                    reverse(acc),
                    None
                )
            } else {
                let end = al_wrap((off + need));
                let buf = if (need == 5) {
                    chunk
                } else {
                    concat(prefix, (&chunk[off..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                };
                let start = (if (need == 5) { off } else { 0 });
                let mlen = gc::rd_u32(buf, al_wrap((start + 1)));
                if (!(al_at(buf, start) == 0)) {
                    make_grpcfeedres(
                        grpc_input_empty(),
                        reverse(acc),
                        cons(13, "compressed message without grpc-encoding")
                    )
                } else if (mlen > max_recv) {
                    make_grpcfeedres(
                        grpc_input_empty(),
                        reverse(acc),
                        cons(8, "message exceeds max receive message size")
                    )
                } else if (mlen == 0) {
                    feed_loop(grpc_input_empty(), chunk, end, max_recv, cons("", acc))
                } else {
                    feed_loop(make_grpcinput("", mlen, 0, None, None, 0), chunk, end, max_recv, acc)
                }
            }
        } else {
            let need = al_wrap((size - grpcinput_buffered(in_)));
            if (avail < need) {
                make_grpcfeedres(
                    input_push(in_, (&chunk[off..chunk.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    reverse(acc),
                    None
                )
            } else {
                let end = al_wrap((off + need));
                feed_loop(grpc_input_empty(), chunk, end, max_recv, cons(
                    input_finish(in_, (&chunk[off..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    acc
                ))
            }
        }
    }

    /// Decode all complete messages and reject an unfinished prefix or payload on END_STREAM.
    pub fn grpc_feed_frames(buf: GrpcInput, chunk: String, max_recv: i64, es: bool) -> GrpcFeedRes {
        let r = feed_loop(buf, chunk, 0, max_recv, None);
        if (grpcfeedres_err(r).is_none() &&
            al_truthy(&(es)) &&
            al_truthy(&(grpc_input_pending_p(grpcfeedres_buf(r))))) {
            make_grpcfeedres(grpc_input_empty(), grpcfeedres_msgs(r), cons(13, "truncated grpc message frame"))
        } else {
            r
        }
    }

    /// Consume an h2 TLS state through the one-shot handoff. On ALPN mismatch, close only if still live.
    // !caps: (!io !actors !try)
    pub fn grpc_h2_tls_transport(conn: tls::Tlsconnection) -> Option<h2::H2transport> {
        if (tls::acr_tls_alpn(conn) == "h2") {
            let sp = gt::tls_split(conn);
            if sp.is_none() {
                None
            } else {
                head(sp)
            }
        } else {
            tls::acr_tls_close(conn);
            None
        }
    }

    /// Build a GrpcTlsLink from a handshaken connection, failing closed unless negotiated ALPN is "h2".
    // !caps: (!io !actors !try)
    pub fn grpc_tls_link(conn: Option<tls::Tlsconnection>) -> Option<GrpcTlsLink> {
        if conn.is_none() {
            None
        } else if (!(tls::acr_tls_alpn(conn) == "h2")) {
            tls::acr_tls_close(conn);
            None
        } else {
            let sp = gt::tls_split(conn);
            if sp.is_none() {
                None
            } else {
                make_grpctlslink(
                    head(sp),
                    tail(sp),
                    tls::acr_tls_cipher(conn),
                    tls::acr_tls_alpn(conn),
                    tls::acr_tls_peer_cert(conn)
                )
            }
        }
    }

    /// Accept one TLS 1.3 connection on listener lfd with ALPN forced to "h2".
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_h2_start_tls(lfd: i64, cert_der: String, key: String, opts: HashMap<Symbol, String>) -> Option<GrpcTlsLink> {
        grpc_tls_link(tls::acr_tls_accept_opts(lfd, cert_der, key, map_put(opts, sym("alpn"), "h2")))
    }

    /// Connect TLS 1.3 to host:port offering only ALPN "h2"; nil unless "h2" was negotiated.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_h2_connect_tls(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcTlsLink> {
        grpc_tls_link(tls::acr_tls_connect_opts(host, port, sni, map_put(opts, sym("alpn"), "h2")))
    }

    /// Ask a TLS link's writer to send a KeyUpdate (request-peer also asks the peer to rotate its keys).
    // !caps: !actors
    pub fn grpc_h2_tls_rekey(ctl: Pid<gt::Grpctlsctl>, request_peer: bool) -> bool {
        send(ctl, gt::grpctlskeyupdate(request_peer));
        true
    }

    /// Build a failed GrpcStreamResponse for paths with neither messages nor metadata.
    // local
    fn stream_err(code: i64, detail: String) -> GrpcStreamResponse {
        make_grpcstreamresponse(code, detail, None, HashMap::new(), HashMap::new())
    }

    /// True when any decoded frame sets the compressed flag.
    // local
    fn frames_compressed(fs: Vec<pb::Grpcframe>) -> bool {
        if fs.is_none() {
            None
        } else if al_truthy(&(pb::grpcframe_compressed(head(fs)))) {
            true
        } else {
            frames_compressed(tail(fs))
        }
    }

    /// Payloads of decoded frames in order.
    // local
    fn frame_payloads(fs: Vec<pb::Grpcframe>, acc: Vec<String>) -> Vec<String> {
        if fs.is_none() {
            reverse(acc)
        } else {
            frame_payloads(tail(fs), cons(pb::grpcframe_payload(head(fs)), acc))
        }
    }

    /// Interpret gRPC status and message framing from an H2Result.
    // local
    fn interpret_h2(res: h2::H2result) -> GrpcStreamResponse {
        let __xar_m = res;
        if false {
            let headers = gc::md_decode(hdrs);
            let trailers = gc::md_decode(trl);
            let src = (if ((trl.len() == 0) && (body.len() == 0)) { hdrs } else { trl });
            let code = gc::parse_status(al_map_get_or(src, "grpc-status", ""));
            let msg = gc::grpc_pct_decode(al_map_get_or(src, "grpc-message", ""));
            if ((!(status == 200)) && ((code < 0) || (code == 0))) {
                make_grpcstreamresponse(
                    gc::grpc_http_status_to_code(status),
                    concat("HTTP status ", status.to_string()),
                    None,
                    headers,
                    trailers
                )
            } else if ((!(al_truthy(&(gc::grpc_content_type_p(al_map_get_or(hdrs, "content-type", "")))))) &&
                ((code < 0) || (code == 0))) {
                make_grpcstreamresponse(2, "invalid response content-type", None, headers, trailers)
            } else if (code < 0) {
                make_grpcstreamresponse(13, "missing or malformed grpc-status", None, headers, trailers)
            } else {
                let __xar_m_2 = pb::grpc_decode_stream(body);
                if false {
                    make_grpcstreamresponse(13, concat("malformed grpc response frame: ", e), None, headers, trailers)
                } else if false {
                    if al_truthy(&(frames_compressed(frames))) {
                        make_grpcstreamresponse(13, "compressed message without grpc-encoding", None, headers, trailers)
                    } else {
                        make_grpcstreamresponse(code, msg, frame_payloads(frames, None), headers, trailers)
                    }
                } else {
                    None
                }
            }
        } else if false {
            stream_err((if (code == 8) { 1 } else { (if (code == 7) { 14 } else { 13 }) }), concat("stream reset (HTTP/2 error ", code.to_string(), ")"))
        } else if false {
            stream_err(14, concat("connection GOAWAY (HTTP/2 error ", code.to_string(), ")"))
        } else if false {
            if (detail == "request timeout") {
                stream_err(4, "deadline exceeded")
            } else {
                stream_err(14, detail)
            }
        } else {
            None
        }
    }

    /// One-shot replies isolate late admission, completion and reset messages from the next call.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GrpcCallReply {
        GrpcCallDone(Pid<GrpcCallReply>, h2::H2result),
    }

    /// Perform one H2 request bounded by monotonic deadline until, cancelling on timeout.
    // local
    // !caps: (!io !actors)
    fn call_h2(client: h2::H2client, path: String, body: String, md: HashMap<String, String>, timeout_p: bool, until: i64) -> h2::H2result {
        let left = gc::ms_until(until, net::acr_monotonic_ns());
        if (left == 0) {
            h2::h2err("request timeout")
        } else {
            let handle = h2::acr_h2_request_async_within(
                client,
                "POST",
                path,
                gc::call_headers(md, (if al_truthy(&(timeout_p)) { left } else { 0 })),
                body,
                left
            );
            let remaining = gc::ms_until(until, net::acr_monotonic_ns());
            let r = if (remaining == 0) {
                h2::h2err("request timeout")
            } else {
                h2::acr_h2_await(handle, remaining)
            };
            let sid = h2::h2streamhandle_stream_id(handle);
            {
                let __xar_m = r;
                if false {
                    if ((detail == "request timeout") && (sid >= 0)) {
                        h2::acr_h2_cancel_stream(client, sid);
                    }
                } else {
                    None;
                }
            }
            r
        }
    }

    /// Consume the down notice of a proxy that is exiting so no monitor message outlives the call.
    // local
    // !caps: !actors
    fn call_reap(proxy: Pid<GrpcCallReply>) -> bool {
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == proxy))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    true
                } else {
                    None
                }
            }
        }
    }

    /// After the caller's deadline, collect the proxy's final reply or normal exit.
    // local
    // !caps: !actors
    fn call_wind_down(proxy: Pid<GrpcCallReply>) -> h2::H2result {
        let __xar_msg = recv_timeout(2000); // recv-match
        match __xar_msg {
            None => {
                h2::h2err("request timeout")
            }
            Some(__xar_m) => {
                if (matches!(__xar_m, acr_grpc_stream::GrpcCallReply::GrpcCallDone(..)) &&
                    (|from, r| (from == proxy))(__xar_m.from, __xar_m.res)) {
                    let from = __xar_m.from;
                    let r = __xar_m.res;
                    call_reap(proxy);
                    r
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == proxy))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    h2::h2err("request timeout")
                } else {
                    None
                }
            }
        }
    }

    /// Wait for the proxy's reply until the deadline, consuming its down notice on every path.
    // local
    // !caps: (!io !actors)
    fn call_await(proxy: Pid<GrpcCallReply>, until: i64) -> h2::H2result {
        let __xar_msg = recv_timeout(gc::ms_until(until, net::acr_monotonic_ns())); // recv-match
        match __xar_msg {
            None => {
                call_wind_down(proxy)
            }
            Some(__xar_m) => {
                if (matches!(__xar_m, acr_grpc_stream::GrpcCallReply::GrpcCallDone(..)) &&
                    (|from, r| (from == proxy))(__xar_m.from, __xar_m.res)) {
                    let from = __xar_m.from;
                    let r = __xar_m.res;
                    call_reap(proxy);
                    r
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p, reason| (p == proxy))(head(tail(__xar_m)), head(tail(tail(__xar_m))))) {
                    let p = head(tail(__xar_m));
                    let reason = head(tail(tail(__xar_m)));
                    if al_eq(reason, sym("normal")) {
                        h2::h2err("request timeout")
                    } else {
                        h2::h2err("request proxy failed")
                    }
                } else {
                    None
                }
            }
        }
    }

    /// Proxy body of one unary/server-stream call, spawned with plain arguments.
    // local
    // !caps: (!io !actors)
    fn call_proxy(me: Pid<GrpcCallReply>, client: h2::H2client, path: String, body: String, md: HashMap<String, String>, timeout_p: bool, until: i64) -> Symbol {
        let r = call_h2(client, path, body, md, timeout_p, until);
        if (gc::ms_until(until, net::acr_monotonic_ns()) > 0) {
            send(me, acr_grpc_stream::GrpcCallReply::GrpcCallDone(self_(), r));
        }
        sym("done")
    }

    /// Execute a raw gRPC call over an H2Client under one deadline in a monitored proxy actor.
    // !caps: (!io !actors)
    pub fn grpc_call_raw_impl(client: h2::H2client, path: String, body: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcStreamResponse {
        if (!al_truthy(&(gc::grpc_path_ok(path)))) {
            stream_err(3, "invalid grpc request path")
        } else {
            let wait = (if (timeout_ms > 0) { gc::imin(timeout_ms, 86400000) } else { 3600000 });
            let until = al_wrap((net::acr_monotonic_ns() + al_wrap((wait * 1000000))));
            let me: Pid<GrpcCallReply> = self_();
            let proxy: Pid<GrpcCallReply> = spawn(call_proxy, vec![me, client, path, body, md, (timeout_ms > 0), until]);
            monitor(proxy);
            interpret_h2(call_await(proxy, until))
        }
    }

    /// Connect a cleartext h2c unary/server-streaming gRPC client to host:port; nil on failure.
    // !caps: (!io !actors)
    pub fn grpc_connect_impl(host: String, port: i64) -> Option<GrpcClient> {
        let fd = net::acr_tcp_connect_opt(host, port, 10000);
        if fd.is_none() {
            None
        } else {
            let tr = h2::h2tcptransport(fd);
            let auth = concat(host, ":", port.to_string());
            let c = h2::acr_h2_connect_transport_opts(tr, auth, "http", 16777221);
            if c.is_none() {
                None
            } else {
                make_grpcclient(c, tr, None, auth, 0, "", "")
            }
        }
    }

    /// Connect a TLS 1.3 ALPN h2 unary/server-streaming gRPC client; nil on failure or ALPN mismatch.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_connect_tls_impl(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcClient> {
        let link = grpc_h2_connect_tls(host, port, sni, opts);
        if link.is_none() {
            None
        } else {
            let tr = grpctlslink_transport(link);
            let auth = concat((if (sni.len() > 0) { sni } else { host }), ":", port.to_string());
            let c = h2::acr_h2_connect_transport_opts(tr, auth, "https", 16777221);
            if c.is_none() {
                None
            } else {
                make_grpcclient(
                    c,
                    tr,
                    grpctlslink_ctl(link),
                    auth,
                    grpctlslink_cipher(link),
                    grpctlslink_alpn(link),
                    grpctlslink_peer_cert(link)
                )
            }
        }
    }

    /// Perform a server-streaming call returning every response message.
    // !caps: (!io !actors)
    pub fn grpc_call_stream_impl(c: GrpcClient, service: String, method: String, req: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcStreamResponse {
        let __xar_m = pb::grpc_encode_frame(None, req);
        if false {
            stream_err(8, e)
        } else if false {
            grpc_call_raw_impl(grpcclient_h2(c), concat("/", service, "/", method), wire, md, timeout_ms)
        } else {
            None
        }
    }

    /// Perform a unary call: a successful response must carry exactly one message.
    // !caps: (!io !actors)
    pub fn grpc_call_impl(c: GrpcClient, service: String, method: String, req: String, md: HashMap<String, String>, timeout_ms: i64) -> GrpcResponse {
        let r = grpc_call_stream_impl(c, service, method, req, md, timeout_ms);
        let msgs = grpcstreamresponse_messages(r);
        let hs = grpcstreamresponse_headers(r);
        let ts = grpcstreamresponse_trailers(r);
        if (!(grpcstreamresponse_status(r) == 0)) {
            make_grpcresponse(grpcstreamresponse_status(r), grpcstreamresponse_message(r), "", hs, ts)
        } else if (!(msgs.len() == 1)) {
            make_grpcresponse(
                13,
                concat("unary response must carry exactly one message, got ", msgs.len().to_string()),
                "",
                hs,
                ts
            )
        } else {
            make_grpcresponse(0, grpcstreamresponse_message(r), head(msgs), hs, ts)
        }
    }

    /// Rotate a GrpcClient's TLS sending keys; nil on h2c.
    // !caps: !actors
    pub fn grpc_rekey_impl(c: GrpcClient, request_peer: bool) -> bool {
        let ctl = grpcclient_ctl(c);
        if ctl.is_none() {
            None
        } else {
            grpc_h2_tls_rekey(ctl, request_peer)
        }
    }

    /// Close a GrpcClient and confirm transport closure within 5 s.
    // !caps: (!io !actors)
    pub fn grpc_close_impl(c: GrpcClient) -> bool {
        let __xar_m = grpcclient_transport(c);
        if false {
            h2::acr_h2_close(grpcclient_h2(c))
        } else if false {
            let until = gt::tls_until(5000);
            monitor(writer);
            let ok = h2::acr_h2_close(grpcclient_h2(c));
            let __xar_msg = recv_timeout(gt::tls_left(until)); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m_2) => {
                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                        (|p, reason| (p == writer))(head(tail(__xar_m_2)), head(tail(tail(__xar_m_2))))) {
                        let p = head(tail(__xar_m_2));
                        let reason = head(tail(tail(__xar_m_2)));
                        (if al_truthy(&(ok)) { al_eq(reason, sym("normal")) } else { None })
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    }

    /// Replies sent from the streaming client coordinator back to caller actors.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GcReply {
        GcOpenRes(i64, i64),
        GcBoolRes(i64, bool),
        GcRecvRes(i64, GrpcRecvItem),
        GcFinishRes(i64, GrpcStreamResponse),
    }

    /// Reader flow-control acknowledgement so the client frame reader delivers one frame at a time.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GcReadAck {
        GcReadNext,
    }

    /// Commands accepted by the streaming client connection coordinator actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GcMsg {
        GcInFrame(h2::H2frame),
        GcInEnd(i64, String),
        GcOpen(String, HashMap<String, String>, i64, Pid<GcReply>, i64),
        GcSend(i64, String, Pid<GcReply>, i64),
        GcSendCancel(i64, i64),
        GcCloseSend(i64, Pid<GcReply>, i64),
        GcCloseSendCancel(i64, i64),
        GcRecv(i64, Pid<GcReply>, i64),
        GcRecvCancel(i64, i64),
        GcCancel(i64),
        GcFinish(i64, Pid<GcReply>, i64),
        GcClose(Pid<GcReply>, i64),
    }

    /// Multiplexed streaming gRPC client connection handle (supports concurrent bidi & client streams).
    pub struct GrpcStreamConn {
        pub coord: Pid<GcMsg>,
        pub transport: h2::H2transport,
        pub ctl: Option<Pid<gt::Grpctlsctl>>,
        pub authority: String,
        pub cipher: i64,
        pub alpn: String,
        pub peer_cert: String,
    }

    pub fn make_grpcstreamconn(coord: Pid<GcMsg>, transport: h2::H2transport, ctl: Option<Pid<gt::Grpctlsctl>>, authority: String, cipher: i64, alpn: String, peer_cert: String) -> GrpcStreamConn {
        GrpcStreamConn { coord, transport, ctl, authority, cipher, alpn, peer_cert }
    }

    /// Handle to one open client-streaming or bidirectional gRPC stream on a GrpcStreamConn.
    pub struct GrpcClientStream {
        pub coord: Pid<GcMsg>,
        pub sid: i64,
        pub deadline: i64,
    }

    pub fn make_grpcclientstream(coord: Pid<GcMsg>, sid: i64, deadline: i64) -> GrpcClientStream {
        GrpcClientStream { coord, sid, deadline }
    }

    /// Per-stream state tracked inside the streaming client connection coordinator.
    pub struct GcStream {
        pub send_win: i64,
        pub out: MsgQueue,
        pub out_off: i64,
        pub out_bytes: i64,
        pub local_closing: bool,
        pub local_closed: bool,
        pub recv_win: i64,
        pub unacked: i64,
        pub headers_done: bool,
        pub http_status: i64,
        pub interim: i64,
        pub clen: i64,
        pub recv_bytes: i64,
        pub headers: HashMap<String, String>,
        pub trailers: HashMap<String, String>,
        pub in_buf: GrpcInput,
        pub in_msgs: MsgQueue,
        pub done: bool,
        pub status: i64,
        pub message: String,
        pub deadline: i64,
        pub send_waiter: Option<(Pid<GcReply>, i64)>,
        pub close_waiter: Option<(Pid<GcReply>, i64)>,
        pub recv_waiter: Option<(Pid<GcReply>, i64)>,
        pub finish_waiter: Option<(Pid<GcReply>, i64)>,
    }

    pub fn make_gcstream(send_win: i64, out: MsgQueue, out_off: i64, out_bytes: i64, local_closing: bool, local_closed: bool, recv_win: i64, unacked: i64, headers_done: bool, http_status: i64, interim: i64, clen: i64, recv_bytes: i64, headers: HashMap<String, String>, trailers: HashMap<String, String>, in_buf: GrpcInput, in_msgs: MsgQueue, done: bool, status: i64, message: String, deadline: i64, send_waiter: Option<(Pid<GcReply>, i64)>, close_waiter: Option<(Pid<GcReply>, i64)>, recv_waiter: Option<(Pid<GcReply>, i64)>, finish_waiter: Option<(Pid<GcReply>, i64)>) -> GcStream {
        GcStream { send_win, out, out_off, out_bytes, local_closing, local_closed, recv_win, unacked, headers_done, http_status, interim, clen, recv_bytes, headers, trailers, in_buf, in_msgs, done, status, message, deadline, send_waiter, close_waiter, recv_waiter, finish_waiter }
    }

    /// Complete state of a streaming client connection coordinator.
    pub struct GcConn {
        pub tr: h2::H2transport,
        pub scheme: String,
        pub authority: String,
        pub dec: h2::Hpackctx,
        pub enc: h2::Hpackctx,
        pub streams: HashMap<i64, GcStream>,
        pub next_sid: i64,
        pub cont_sid: i64,
        pub cont_chunks: Vec<String>,
        pub cont_es: bool,
        pub conn_recv_win: i64,
        pub conn_unacked: i64,
        pub conn_send_win: i64,
        pub peer_init_win: i64,
        pub peer_max_frame: i64,
        pub peer_max_streams: i64,
        pub goaway_in: bool,
        pub got_settings: bool,
        pub ctl_recv: i64,
        pub max_recv: i64,
        pub max_send: i64,
        pub wbuf: Vec<String>,
    }

    pub fn make_gcconn(tr: h2::H2transport, scheme: String, authority: String, dec: h2::Hpackctx, enc: h2::Hpackctx, streams: HashMap<i64, GcStream>, next_sid: i64, cont_sid: i64, cont_chunks: Vec<String>, cont_es: bool, conn_recv_win: i64, conn_unacked: i64, conn_send_win: i64, peer_init_win: i64, peer_max_frame: i64, peer_max_streams: i64, goaway_in: bool, got_settings: bool, ctl_recv: i64, max_recv: i64, max_send: i64, wbuf: Vec<String>) -> GcConn {
        GcConn { tr, scheme, authority, dec, enc, streams, next_sid, cont_sid, cont_chunks, cont_es, conn_recv_win, conn_unacked, conn_send_win, peer_init_win, peer_max_frame, peer_max_streams, goaway_in, got_settings, ctl_recv, max_recv, max_send, wbuf }
    }

    /// Result of one outbound DATA drain pass on the streaming client.
    pub struct GcPass {
        pub st: GcConn,
        pub progressed: bool,
    }

    pub fn make_gcpass(st: GcConn, progressed: bool) -> GcPass {
        GcPass { st, progressed }
    }

    /// Per-stream initial receive window advertised by the streaming client (1 MiB).
    // local
    fn gc_stream_win() -> i64 {
        1048576
    }

    /// Connection receive window advertised by the streaming client (16 MiB).
    // local
    fn gc_conn_win() -> i64 {
        16777216
    }

    /// Queued outbound bytes per stream above which grpc-client-send blocks for backpressure.
    // local
    fn gc_send_bound() -> i64 {
        1048576
    }

    /// Append wire bytes to the coordinator's outbound buffer.
    // local
    fn gc_push(st: GcConn, wire: String) -> GcConn {
        gcconn_with_wbuf(st, cons(wire, gcconn_wbuf(st)))
    }

    /// Store an updated per-stream record.
    // local
    fn gc_put(st: GcConn, sid: i64, s: GcStream) -> GcConn {
        gcconn_with_streams(st, map_put(gcconn_streams(st), sid, s))
    }

    /// HPACK-encode header pairs and queue HEADERS/CONTINUATION frames.
    // local
    fn gc_emit_headers(st: GcConn, sid: i64, pairs: Vec<(String, String)>, es: bool) -> GcConn {
        let enc = h2::acr_h2_hpack_encode(gcconn_enc(st), pairs, true);
        gc_push(gcconn_with_enc(st, tail(enc)), gc::header_frames(sid, head(enc), 0, gcconn_peer_max_frame(st), es, true, None))
    }

    /// Reply with a boolean result to an optional waiter.
    // local
    // !caps: (!actors !try)
    fn gc_ack_bool(w: Option<(Pid<GcReply>, i64)>, ok: bool) -> bool {
        if w.is_none() {
            None;
        } else {
            gt::grpc_send(head(w), acr_grpc_stream::GcReply::GcBoolRes(tail(w), ok));
        }
        true
    }

    /// Reply with a received item to an optional waiter.
    // local
    // !caps: (!actors !try)
    fn gc_ack_recv(w: Option<(Pid<GcReply>, i64)>, item: GrpcRecvItem) -> bool {
        if w.is_none() {
            None;
        } else {
            gt::grpc_send(head(w), acr_grpc_stream::GcReply::GcRecvRes(tail(w), item));
        }
        true
    }

    /// Reply with a final GrpcStreamResponse to an optional finish waiter.
    // local
    // !caps: (!actors !try)
    fn gc_ack_finish(w: Option<(Pid<GcReply>, i64)>, resp: GrpcStreamResponse) -> bool {
        if w.is_none() {
            None;
        } else {
            gt::grpc_send(head(w), acr_grpc_stream::GcReply::GcFinishRes(tail(w), resp));
        }
        true
    }

    /// Convert a completed GcStream into its GrpcStreamResponse.
    // local
    fn gc_stream_resp(s: GcStream) -> GrpcStreamResponse {
        make_grpcstreamresponse(
            gcstream_status(s),
            gcstream_message(s),
            mq_to_list(gcstream_in_msgs(s)),
            gcstream_headers(s),
            gcstream_trailers(s)
        )
    }

    /// Mark stream sid completed with status/message, waking pending send/close/recv/finish waiters.
    // local
    // !caps: (!actors !try)
    fn gc_complete_stream(st: GcConn, sid: i64, status: i64, message: String, trailers: HashMap<String, String>) -> GcConn {
        let ss = gcconn_streams(st);
        if ((!ss.contains_key(sid)) || al_truthy(&(gcstream_done(ss.get(sid))))) {
            st
        } else {
            let s = ss.get(sid);
            let s1 = gcstream_with_trailers(
                gcstream_with_message(gcstream_with_status(gcstream_with_done(s, true), status), message),
                trailers
            );
            gc_ack_bool(gcstream_send_waiter(s1), None);
            gc_ack_bool(gcstream_close_waiter(s1), None);
            let rw = gcstream_recv_waiter(s1);
            let mq = gcstream_in_msgs(s1);
            let s2 = (if rw.is_none() { s1 } else { (if (!al_truthy(&(mq_empty_p(mq)))) { {
                let pr = mq_pop(mq);
                let m = head(pr);
                if (!m.is_none()) {
                    gc_ack_recv(rw, acr_grpc_stream::GrpcRecvItem::GrpcRecvMsg(m));
                }
                gcstream_with_recv_waiter(gcstream_with_in_msgs(s1, tail(pr)), None)
            } } else { (if (status == 0) { {
                gc_ack_recv(rw, acr_grpc_stream::GrpcRecvItem::GrpcRecvEof);
                gcstream_with_recv_waiter(s1, None)
            } } else { {
                gc_ack_recv(rw, acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(status, message));
                gcstream_with_recv_waiter(s1, None)
            } }) }) });
            let fw = gcstream_finish_waiter(s2);
            let s3 = gcstream_with_close_waiter(gcstream_with_send_waiter(s2, None), None);
            if (!fw.is_none()) {
                gc_ack_finish(fw, gc_stream_resp(s3));
                gcconn_with_streams(st, map_del(ss, sid))
            } else {
                gc_put(st, sid, s3)
            }
        }
    }

    /// Send one outbound DATA frame for stream s when windows permit.
    // local
    fn gc_send_one(st: GcConn, sid: i64, s: GcStream) -> GcPass {
        let out = gcstream_out(s);
        if (al_truthy(&(mq_empty_p(out))) ||
            al_truthy(&(gcstream_done(s))) ||
            al_truthy(&(gcstream_local_closed(s)))) {
            make_gcpass(st, None)
        } else {
            let pk = mq_peek(out);
            let head_2 = head(pk);
            let out0 = tail(pk);
            let off = gcstream_out_off(s);
            let rem = (if head_2.is_none() { 0 } else { al_wrap((head_2.len() - off)) });
            let avail = gc::imin(
                gc::imin(gcconn_conn_send_win(st), gcstream_send_win(s)),
                gc::imin(gc::imin(gcconn_peer_max_frame(st), 16384), rem)
            );
            if (head_2.is_none() || (avail <= 0)) {
                make_gcpass(st, None)
            } else {
                let noff = al_wrap((off + avail));
                let done = (noff >= head_2.len());
                let rest_out = (if al_truthy(&(done)) { tail(mq_pop(out0)) } else { out0 });
                let close_now = (if al_truthy(&(mq_empty_p(rest_out))) { gcstream_local_closing(s) } else { None });
                let s1 = gcstream_with_local_closed(
                    gcstream_with_out_bytes(
                        gcstream_with_out_off(
                            gcstream_with_out(gcstream_with_send_win(s, al_wrap((gcstream_send_win(s) - avail))), rest_out),
                            (if al_truthy(&(done)) { 0 } else { noff })
                        ),
                        al_wrap((gcstream_out_bytes(s) - avail))
                    ),
                    close_now
                );
                let frame = h2::acr_h2_encode_frame(
                    0,
                    (if al_truthy(&(close_now)) { 1 } else { 0 }),
                    sid,
                    (&head_2[off..noff] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                );
                let st1 = gc_push(gcconn_with_conn_send_win(st, al_wrap((gcconn_conn_send_win(st) - avail))), frame);
                make_gcpass(gc_put(st1, sid, s1), true)
            }
        }
    }

    /// Release send/close waiters on stream sid once buffered outbound bytes/count drop below bounds or finish.
    // local
    // !caps: (!actors !try)
    fn gc_stream_tail(st: GcConn, sid: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let sw = gcstream_send_waiter(s);
            let out = gcstream_out(s);
            let under_bound = ((mq_pressure_bytes(out) < gc_send_bound()) && (msgqueue_count(out) < mq_max_queued_msgs()));
            let s1 = if ((!sw.is_none()) && al_truthy(&(under_bound))) {
                {
                    gc_ack_bool(sw, true);
                    gcstream_with_send_waiter(s, None)
                }
            } else {
                s
            };
            let emit_es = if al_truthy(&(gcstream_local_closing(s1))) {
                (if (!al_truthy(&(gcstream_local_closed(s1)))) { mq_empty_p(gcstream_out(s1)) } else { None })
            } else {
                None
            };
            let st1 = (if al_truthy(&(emit_es)) { gc_push(st, h2::acr_h2_encode_frame(0, 1, sid, "")) } else { st });
            let s2 = (if al_truthy(&(emit_es)) { gcstream_with_local_closed(s1, true) } else { s1 });
            let cw = gcstream_close_waiter(s2);
            let s3 = if ((!cw.is_none()) && al_truthy(&(gcstream_local_closed(s2)))) {
                {
                    gc_ack_bool(cw, true);
                    gcstream_with_close_waiter(s2, None)
                }
            } else {
                s2
            };
            gc_put(st1, sid, s3)
        }
    }

    /// One round-robin pass draining outbound DATA across all streams.
    // local
    // !caps: (!actors !try)
    fn gc_drain_pass(st: GcConn, sids: Vec<i64>, progressed: bool) -> GcPass {
        if sids.is_none() {
            make_gcpass(st, progressed)
        } else {
            let sid = head(sids);
            let ss = gcconn_streams(st);
            if (!ss.contains_key(sid)) {
                gc_drain_pass(st, tail(sids), progressed)
            } else {
                let r = gc_send_one(st, sid, ss.get(sid));
                let st1 = gc_stream_tail(gcpass_st(r), sid);
                gc_drain_pass(st1, tail(sids), (if al_truthy(&(progressed)) { progressed } else { gcpass_progressed(r) }))
            }
        }
    }

    /// Drain outbound DATA until blocked by flow control or 1 MiB leaves the connection window.
    // local
    // !caps: (!actors !try)
    fn gc_drain_from(st: GcConn, win0: i64) -> GcConn {
        let r = gc_drain_pass(st, map_keys(gcconn_streams(st)), None);
        if (al_truthy(&(gcpass_progressed(r))) &&
            (al_wrap((win0 - gcconn_conn_send_win(gcpass_st(r)))) < 1048576)) {
            gc_drain_from(gcpass_st(r), win0)
        } else {
            gcpass_st(r)
        }
    }

    /// Drain all sendable outbound DATA frames.
    // local
    // !caps: (!actors !try)
    fn gc_drain(st: GcConn) -> GcConn {
        gc_drain_from(st, gcconn_conn_send_win(st))
    }

    /// Build ordered HTTP/2 request header pairs for opening a client gRPC stream.
    // local
    fn gc_req_pairs(scheme: String, auth: String, path: String, md: HashMap<String, String>, timeout_ms: i64) -> Vec<(String, String)> {
        let hdrs = gc::call_headers(md, timeout_ms);
        let ks = map_keys(hdrs);
        append(
            vec![
                cons(":method", "POST"),
                cons(":scheme", scheme),
                cons(":path", path),
                cons(":authority", auth)
            ],
            gc_map_pairs(hdrs, ks, None)
        )
    }

    /// Convert a string map to a list of header pairs.
    // local
    fn gc_map_pairs(m: HashMap<String, String>, ks: Vec<String>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if ks.is_none() {
            reverse(acc)
        } else {
            gc_map_pairs(m, tail(ks), cons(cons(head(ks), m.get(head(ks))), acc))
        }
    }

    /// Count active (non-completed) streams on the connection.
    // local
    fn gc_active_count(ss: HashMap<i64, GcStream>, ks: Vec<i64>, acc: i64) -> i64 {
        if ks.is_none() {
            acc
        } else {
            gc_active_count(ss, tail(ks), (if al_truthy(&(gcstream_done(ss.get(head(ks))))) { acc } else { al_wrap((acc + 1)) }))
        }
    }

    /// Handle GcOpen: validate path and limits, assign odd stream ID, send HEADERS without END_STREAM.
    // local
    // !caps: (!io !actors !try)
    fn gc_on_open(st: GcConn, path: String, md: HashMap<String, String>, timeout_ms: i64, reply_to: Pid<GcReply>, tok: i64) -> GcConn {
        let sid = gcconn_next_sid(st);
        if (al_truthy(&(gcconn_goaway_in(st))) ||
            (!al_truthy(&(gc::grpc_path_ok(path)))) ||
            (sid > 2147483647) ||
            (gc_active_count(gcconn_streams(st), map_keys(gcconn_streams(st)), 0) >= gcconn_peer_max_streams(st))) {
            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcOpenRes(tok, -1));
            st
        } else {
            let deadline = if (timeout_ms > 0) {
                al_wrap((net::acr_monotonic_ns() + al_wrap((gc::imin(timeout_ms, 86400000) * 1000000))))
            } else {
                0
            };
            let pairs = gc_req_pairs(gcconn_scheme(st), gcconn_authority(st), path, md, timeout_ms);
            let s = make_gcstream(
                gcconn_peer_init_win(st),
                mq_empty(),
                0,
                0,
                None,
                None,
                gc_stream_win(),
                0,
                None,
                0,
                0,
                -1,
                0,
                HashMap::new(),
                HashMap::new(),
                grpc_input_empty(),
                mq_empty(),
                None,
                0,
                "",
                deadline,
                None,
                None,
                None,
                None
            );
            let st1 = gc_emit_headers(gc_put(gcconn_with_next_sid(st, al_wrap((sid + 2))), sid, s), sid, pairs, None);
            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcOpenRes(tok, sid));
            st1
        }
    }

    /// Handle GcSend: frame payload, enforce max-send, queue outbound DATA in O(1), and drain.
    // local
    // !caps: (!actors !try)
    fn gc_on_send(st: GcConn, sid: i64, payload: String, reply_to: Pid<GcReply>, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        let w = cons(reply_to, tok);
        if ((!ss.contains_key(sid)) ||
            al_truthy(&(gcstream_done(ss.get(sid)))) ||
            al_truthy(&(gcstream_local_closing(ss.get(sid)))) ||
            al_truthy(&(gcstream_local_closed(ss.get(sid)))) ||
            (!gcstream_send_waiter(ss.get(sid)).is_none())) {
            gc_ack_bool(w, None);
            st
        } else if (payload.len() > gcconn_max_send(st)) {
            gc_ack_bool(w, None);
            st
        } else {
            let __xar_m = pb::grpc_encode_frame(None, payload);
            if false {
                gc_ack_bool(w, None);
                st
            } else if false {
                let s = ss.get(sid);
                let s1 = gcstream_with_send_waiter(
                    gcstream_with_out_bytes(
                        gcstream_with_out(s, mq_push_one(gcstream_out(s), wire)),
                        al_wrap((gcstream_out_bytes(s) + wire.len()))
                    ),
                    w
                );
                gc_drain(gc_put(st, sid, s1))
            } else {
                None
            }
        }
    }

    /// Handle GcCloseSend: mark stream half-closing and emit END_STREAM once queued DATA is flushed.
    // local
    // !caps: (!actors !try)
    fn gc_on_close_send(st: GcConn, sid: i64, reply_to: Pid<GcReply>, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        let w = cons(reply_to, tok);
        if ((!ss.contains_key(sid)) || al_truthy(&(gcstream_done(ss.get(sid))))) {
            gc_ack_bool(w, None);
            st
        } else if al_truthy(&(gcstream_local_closed(ss.get(sid)))) {
            gc_ack_bool(w, true);
            st
        } else {
            let s = ss.get(sid);
            let s1 = gcstream_with_close_waiter(gcstream_with_local_closing(s, true), w);
            gc_stream_tail(gc_drain(gc_put(st, sid, s1)), sid)
        }
    }

    /// Credit stream receive window based solely on complete unconsumed queued messages (excluding the
    /// in-progress frame in in-buf so large single messages up to max-recv never deadlock), charging
    /// 64 B per-message overhead and enforcing mq-max-queued-msgs to prevent zero-length message DoS.
    // local
    fn gc_credit_stream(st: GcConn, sid: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let un = gcstream_unacked(s);
            let mq = gcstream_in_msgs(s);
            if ((!al_truthy(&(gcstream_done(s)))) &&
                (un >= al_wrap(al_div(gc_stream_win(), 4))) &&
                (mq_pressure_bytes(mq) < al_wrap(al_div(gc_stream_win(), 2))) &&
                (msgqueue_count(mq) < mq_max_queued_msgs())) {
                let s1 = gcstream_with_unacked(gcstream_with_recv_win(s, al_wrap((gcstream_recv_win(s) + un))), 0);
                gc_push(gc_put(st, sid, s1), h2::acr_h2_frame_window_update(sid, un))
            } else {
                st
            }
        }
    }

    /// Handle GcRecv: deliver next queued message in O(1), EOF/error if done, or park waiter until data arrives.
    // local
    // !caps: (!actors !try)
    fn gc_on_recv(st: GcConn, sid: i64, reply_to: Pid<GcReply>, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        let w = cons(reply_to, tok);
        if (!ss.contains_key(sid)) {
            gc_ack_recv(w, acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(1, "stream closed"));
            st
        } else {
            let s = ss.get(sid);
            let mq = gcstream_in_msgs(s);
            if (!al_truthy(&(mq_empty_p(mq)))) {
                let pr = mq_pop(mq);
                let m = head(pr);
                if (!m.is_none()) {
                    gc_ack_recv(w, acr_grpc_stream::GrpcRecvItem::GrpcRecvMsg(m));
                }
                gc_credit_stream(gc_put(st, sid, gcstream_with_in_msgs(s, tail(pr))), sid)
            } else if al_truthy(&(gcstream_done(s))) {
                if (gcstream_status(s) == 0) {
                    gc_ack_recv(w, acr_grpc_stream::GrpcRecvItem::GrpcRecvEof);
                } else {
                    gc_ack_recv(w, acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(gcstream_status(s), gcstream_message(s)));
                }
                st
            } else {
                if (!gcstream_recv_waiter(s).is_none()) {
                    gc_ack_recv(gcstream_recv_waiter(s), acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(1, "superseded recv"));
                }
                gc_put(st, sid, gcstream_with_recv_waiter(s, w))
            }
        }
    }

    /// Retract a timed-out recv waiter without cancelling the stream.
    // local
    fn gc_on_recv_cancel(st: GcConn, sid: i64, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let rw = gcstream_recv_waiter(s);
            if ((!rw.is_none()) && (tail(rw) == tok)) {
                gc_put(st, sid, gcstream_with_recv_waiter(s, None))
            } else {
                st
            }
        }
    }

    /// Retract a timed-out send waiter so subsequent sends are not wedged.
    // local
    fn gc_on_send_cancel(st: GcConn, sid: i64, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let sw = gcstream_send_waiter(s);
            if ((!sw.is_none()) && (tail(sw) == tok)) {
                gc_put(st, sid, gcstream_with_send_waiter(s, None))
            } else {
                st
            }
        }
    }

    /// Retract a timed-out close-send waiter without wedging the stream.
    // local
    fn gc_on_close_send_cancel(st: GcConn, sid: i64, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let cw = gcstream_close_waiter(s);
            if ((!cw.is_none()) && (tail(cw) == tok)) {
                gc_put(st, sid, gcstream_with_close_waiter(s, None))
            } else {
                st
            }
        }
    }

    /// Handle GcCancel: send RST_STREAM(CANCEL) if still active and delete stream state immediately.
    // local
    // !caps: (!actors !try)
    fn gc_on_cancel(st: GcConn, sid: i64) -> GcConn {
        let ss = gcconn_streams(st);
        if (!ss.contains_key(sid)) {
            st
        } else {
            let s = ss.get(sid);
            let st1 = if al_truthy(&(gcstream_done(s))) {
                st
            } else {
                gc_push(st, h2::acr_h2_frame_rst_stream(sid, 8))
            };
            gc_ack_bool(gcstream_send_waiter(s), None);
            gc_ack_bool(gcstream_close_waiter(s), None);
            gc_ack_recv(gcstream_recv_waiter(s), acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(1, "cancelled"));
            gc_ack_finish(gcstream_finish_waiter(s), stream_err(1, "cancelled"));
            gcconn_with_streams(st1, map_del(gcconn_streams(st1), sid))
        }
    }

    /// Handle GcFinish: return final status/trailers/remaining-messages immediately if done, else wait.
    // local
    // !caps: (!actors !try)
    fn gc_on_finish(st: GcConn, sid: i64, reply_to: Pid<GcReply>, tok: i64) -> GcConn {
        let ss = gcconn_streams(st);
        let w = cons(reply_to, tok);
        if (!ss.contains_key(sid)) {
            gc_ack_finish(w, stream_err(1, "stream closed"));
            st
        } else {
            let s = ss.get(sid);
            if al_truthy(&(gcstream_done(s))) {
                gc_ack_finish(w, gc_stream_resp(s));
                gcconn_with_streams(st, map_del(ss, sid))
            } else {
                gc_put(st, sid, gcstream_with_finish_waiter(s, w))
            }
        }
    }

    /// True when stream id sid is invalid or still idle on this client connection (even or >= next-sid).
    // local
    fn gc_idle_or_bad_sid_p(st: GcConn, sid: i64) -> bool {
        ((sid <= 0) || (((sid & 1) == 0) || (sid >= gcconn_next_sid(st))))
    }

    /// Interpret terminal gRPC status from response headers or trailers.
    // local
    fn gc_resolve_status(http_status: i64, hdrs: HashMap<String, String>, trl: HashMap<String, String>, trailers_only: bool) -> (i64, String) {
        let src = (if al_truthy(&(trailers_only)) { hdrs } else { trl });
        let code = gc::parse_status(al_map_get_or(src, "grpc-status", ""));
        let msg = gc::grpc_pct_decode(al_map_get_or(src, "grpc-message", ""));
        if ((!(http_status == 200)) && ((code < 0) || (code == 0))) {
            cons(gc::grpc_http_status_to_code(http_status), concat("HTTP status ", http_status.to_string()))
        } else if ((!(al_truthy(&(gc::grpc_content_type_p(al_map_get_or(hdrs, "content-type", "")))))) &&
            ((code < 0) || (code == 0))) {
            cons(2, "invalid response content-type")
        } else if (code < 0) {
            cons(13, "missing or malformed grpc-status")
        } else {
            cons(code, msg)
        }
    }

    /// Send GOAWAY with exact RFC 9113 error code, flush, close transport, fail unfinished streams,
    /// and serve pending GcRecv/GcFinish/GcClose calls until all streams are collected.
    // local
    // !caps: (!io !actors !try)
    fn gc_fatal(st: GcConn, code: i64, detail: String) -> Option<GcConn> {
        let st1 = gc_push(st, h2::acr_h2_frame_goaway(0, code, detail));
        gc_flush(st1);
        gc_closed_loop(gc_shutdown(st1, detail));
        None
    }

    /// Enforce the RFC 9113 control-frame ACK budget for server PING and SETTINGS frames.
    // local
    // !caps: (!io !actors !try)
    fn gc_ctl_reserve(st: GcConn) -> Option<GcConn> {
        let nrecv = al_wrap((gcconn_ctl_recv(st) + 1));
        if (nrecv > h2::acr_h2_max_ctl_frames()) {
            gc_fatal(st, 11, "control frame flood")
        } else {
            gcconn_with_ctl_recv(st, nrecv)
        }
    }

    /// Process a complete decoded HEADERS/CONTINUATION block for client stream sid.
    // local
    // !caps: (!io !actors !try)
    fn gc_finish_headers(st: GcConn, sid: i64, block: String, es: bool) -> Option<GcConn> {
        let __xar_m = gc::gs_hpack_decode(gcconn_dec(st), block, 0, 0, 0, 0, None);
        if false {
            gc_fatal(st, 9, detail)
        } else if false {
            let st1 = gcconn_with_dec(st, dec1);
            let ss = gcconn_streams(st1);
            if ((!ss.contains_key(sid)) || al_truthy(&(gcstream_done(ss.get(sid))))) {
                st1
            } else {
                let s = ss.get(sid);
                if (!al_truthy(&(gcstream_headers_done(s)))) {
                    let ph = h2c::parse_header_block(pairs, 1);
                    let perr = h2c::h2parsedheaders_err(ph);
                    let hst = h2c::h2parsedheaders_status(ph);
                    let clen = h2c::h2parsedheaders_clen(ph);
                    let hdrs = gc::md_decode(h2c::h2parsedheaders_headers(ph));
                    if (!(perr == "")) {
                        gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, concat("malformed response headers: ", perr), HashMap::new())
                    } else if ((hst >= 100) && (hst < 200)) {
                        if (al_truthy(&(es)) || (hst == 101)) {
                            gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "invalid informational response", HashMap::new())
                        } else if (gcstream_interim(s) >= 8) {
                            gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 11)), sid, 13, "too many interim responses", HashMap::new())
                        } else {
                            gc_put(st1, sid, gcstream_with_interim(s, al_wrap((gcstream_interim(s) + 1))))
                        }
                    } else if (al_truthy(&(es)) && (clen > 0)) {
                        gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", HashMap::new())
                    } else if al_truthy(&(es)) {
                        let st_msg = gc_resolve_status(hst, hdrs, HashMap::new(), true);
                        let s1 = gcstream_with_clen(
                            gcstream_with_headers(gcstream_with_http_status(gcstream_with_headers_done(s, true), hst), hdrs),
                            clen
                        );
                        gc_complete_stream(gc_put(st1, sid, s1), sid, head(st_msg), tail(st_msg), HashMap::new())
                    } else {
                        gc_put(st1, sid, gcstream_with_clen(
                            gcstream_with_headers(gcstream_with_http_status(gcstream_with_headers_done(s, true), hst), hdrs),
                            clen
                        ))
                    }
                } else if (!al_truthy(&(es))) {
                    gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "trailers without END_STREAM", HashMap::new())
                } else if ((gcstream_clen(s) >= 0) && (!(gcstream_recv_bytes(s) == gcstream_clen(s)))) {
                    gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", HashMap::new())
                } else {
                    let ph = h2c::parse_header_block(pairs, 2);
                    let perr = h2c::h2parsedheaders_err(ph);
                    if (!(perr == "")) {
                        gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, concat("malformed trailers: ", perr), HashMap::new())
                    } else {
                        let trl = gc::md_decode(h2c::h2parsedheaders_headers(ph));
                        let fr = if al_truthy(&(grpc_input_pending_p(gcstream_in_buf(s)))) {
                            cons(13, "truncated grpc response frame")
                        } else {
                            None
                        };
                        let st_msg = if (!fr.is_none()) {
                            fr
                        } else {
                            gc_resolve_status(gcstream_http_status(s), gcstream_headers(s), trl, None)
                        };
                        gc_complete_stream(st1, sid, head(st_msg), tail(st_msg), trl)
                    }
                }
            }
        } else {
            None
        }
    }

    /// Credit the connection receive window once a quarter of it is consumed.
    // local
    fn gc_credit_conn(st: GcConn, n: i64) -> GcConn {
        let un = al_wrap((gcconn_conn_unacked(st) + n));
        if (un >= al_wrap(al_div(gc_conn_win(), 4))) {
            gc_push(gcconn_with_conn_unacked(gcconn_with_conn_recv_win(st, al_wrap((gcconn_conn_recv_win(st) + un))), 0), h2::acr_h2_frame_window_update(0, un))
        } else {
            gcconn_with_conn_unacked(st, un)
        }
    }

    /// Handle an incoming DATA frame on client stream sid.
    // local
    // !caps: (!io !actors !try)
    fn gc_on_data(st: GcConn, frame: h2::H2frame) -> Option<GcConn> {
        let sid = h2::h2frame_stream_id(frame);
        let flags = h2::h2frame_flags(frame);
        let payload = h2::h2frame_payload(frame);
        let n = payload.len();
        let es = (!((flags & 1) == 0));
        let cwin = al_wrap((gcconn_conn_recv_win(st) - n));
        if al_truthy(&(gc_idle_or_bad_sid_p(st, sid))) {
            gc_fatal(st, 1, "DATA on idle or invalid stream")
        } else if (cwin < 0) {
            gc_fatal(st, 3, "connection receive window exceeded")
        } else {
            let st0 = gc_credit_conn(gcconn_with_conn_recv_win(st, cwin), n);
            let ss = gcconn_streams(st0);
            if ((!ss.contains_key(sid)) || al_truthy(&(gcstream_done(ss.get(sid))))) {
                st0
            } else {
                let s = ss.get(sid);
                let swin = al_wrap((gcstream_recv_win(s) - n));
                if (!al_truthy(&(gcstream_headers_done(s)))) {
                    gc_complete_stream(gc_push(st0, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "DATA before response HEADERS", HashMap::new())
                } else if (swin < 0) {
                    gc_complete_stream(gc_push(st0, h2::acr_h2_frame_rst_stream(sid, 3)), sid, 13, "stream flow control error", HashMap::new())
                } else {
                    let data = gc::strip_data(flags, payload);
                    let nbytes = al_wrap((gcstream_recv_bytes(s) + data.len()));
                    let clen = gcstream_clen(s);
                    if ((clen >= 0) && ((nbytes > clen) || (al_truthy(&(es)) && (!(nbytes == clen))))) {
                        gc_complete_stream(gc_push(st0, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "content-length mismatch", HashMap::new())
                    } else {
                        let fr = grpc_feed_frames(gcstream_in_buf(s), data, gcconn_max_recv(st0), es);
                        let ferr = grpcfeedres_err(fr);
                        let mq1 = mq_push_list(gcstream_in_msgs(s), grpcfeedres_msgs(fr));
                        let rw = gcstream_recv_waiter(s);
                        let deliver = ((!rw.is_none()) && (!al_truthy(&(mq_empty_p(mq1)))));
                        let pop_res = (if al_truthy(&(deliver)) { mq_pop(mq1) } else { cons(None, mq1) });
                        let pop_m = head(pop_res);
                        let rem_mq = tail(pop_res);
                        let s1 = gcstream_with_recv_bytes(
                            gcstream_with_recv_waiter(
                                gcstream_with_in_msgs(
                                    gcstream_with_in_buf(
                                        gcstream_with_unacked(gcstream_with_recv_win(s, swin), al_wrap((gcstream_unacked(s) + n))),
                                        grpcfeedres_buf(fr)
                                    ),
                                    rem_mq
                                ),
                                (if al_truthy(&(deliver)) { None } else { rw })
                            ),
                            nbytes
                        );
                        let st1 = gc_credit_stream(gc_put(st0, sid, s1), sid);
                        if (al_truthy(&(deliver)) && (!pop_m.is_none())) {
                            gc_ack_recv(rw, acr_grpc_stream::GrpcRecvItem::GrpcRecvMsg(pop_m));
                        }
                        if (!ferr.is_none()) {
                            gc_complete_stream(gc_push(st1, h2::acr_h2_frame_rst_stream(sid, 8)), sid, head(ferr), tail(ferr), HashMap::new())
                        } else if al_truthy(&(es)) {
                            let st_msg = gc_resolve_status(gcstream_http_status(s1), gcstream_headers(s1), HashMap::new(), (nbytes == 0));
                            gc_complete_stream(st1, sid, head(st_msg), tail(st_msg), HashMap::new())
                        } else {
                            st1
                        }
                    }
                }
            }
        }
    }

    /// Maximum send window across active (non-done) client streams (or -2^32 when none are active).
    // local
    fn gc_max_win(ss: HashMap<i64, GcStream>, ks: Vec<i64>, best: i64) -> i64 {
        if ks.is_none() {
            best
        } else {
            let s = ss.get(head(ks));
            if al_truthy(&(gcstream_done(s))) {
                gc_max_win(ss, tail(ks), best)
            } else {
                let w = gcstream_send_win(s);
                gc_max_win(ss, tail(ks), (if (w > best) { w } else { best }))
            }
        }
    }

    /// Adjust every active stream send window by delta in one linear pass (overflow already checked against peak).
    // local
    fn gc_adjust_wins(ss: HashMap<i64, GcStream>, ks: Vec<i64>, delta: i64) -> HashMap<i64, GcStream> {
        if ks.is_none() {
            ss
        } else {
            let sid = head(ks);
            let s = ss.get(sid);
            if al_truthy(&(gcstream_done(s))) {
                gc_adjust_wins(ss, tail(ks), delta)
            } else {
                gc_adjust_wins(map_put(ss, sid, gcstream_with_send_win(s, al_wrap((gcstream_send_win(s) + delta)))), tail(ks), delta)
            }
        }
    }

    /// Apply and validate peer SETTINGS in O(K + M) (RFC 9113 Section 6.5.2/6.5.3), returning (cons err-code st).
    // local
    fn gc_settings_loop(st: GcConn, p: String, _off: i64) -> (i64, GcConn) {
        let ss = gcconn_streams(st);
        let old_iw = gcconn_peer_init_win(st);
        let mw = if al_truthy(&(gc::grpc_settings_has_iws_p(p, 0, p.len()))) {
            gc_max_win(ss, map_keys(ss), -4294967296)
        } else {
            -4294967296
        };
        let res = gc::grpc_parse_settings(p, old_iw, mw, gcconn_peer_max_frame(st), gcconn_peer_max_streams(st), true);
        let err = gc::grpcsettings_err(res);
        if (!(err == 0)) {
            cons(err, st)
        } else {
            let enc0 = gcconn_enc(st);
            let enc1 = if al_truthy(&(gc::grpcsettings_has_ht(res))) {
                h2::acr_h2_hpack_set_proto_max(
                    h2::acr_h2_hpack_set_proto_max(enc0, gc::grpcsettings_min_ht(res)),
                    gc::grpcsettings_ht(res)
                )
            } else {
                enc0
            };
            let iw = gc::grpcsettings_iw(res);
            let delta = al_wrap((iw - old_iw));
            let ss1 = (if (delta == 0) { ss } else { gc_adjust_wins(ss, map_keys(ss), delta) });
            cons(
                0,
                gcconn_with_peer_max_streams(
                    gcconn_with_peer_max_frame(
                        gcconn_with_peer_init_win(gcconn_with_streams(gcconn_with_enc(st, enc1), ss1), iw),
                        gc::grpcsettings_mf(res)
                    ),
                    gc::grpcsettings_ms(res)
                )
            )
        }
    }

    /// Handle WINDOW_UPDATE enforcing RFC 9113 Section 6.9.1 zero-increment and 2^31 - 1 overflow rules.
    // local
    // !caps: (!io !actors !try)
    fn gc_on_window_update(st: GcConn, sid: i64, inc: i64) -> Option<GcConn> {
        if ((inc == 0) && (sid == 0)) {
            gc_fatal(st, 1, "zero connection WINDOW_UPDATE")
        } else if (inc == 0) {
            if gcconn_streams(st).contains_key(sid) {
                gc_complete_stream(gc_push(st, h2::acr_h2_frame_rst_stream(sid, 1)), sid, 13, "zero stream WINDOW_UPDATE", HashMap::new())
            } else if ((sid >= gcconn_next_sid(st)) || ((sid & 1) == 0)) {
                gc_fatal(st, 1, "zero WINDOW_UPDATE on idle stream")
            } else {
                gc_push(st, h2::acr_h2_frame_rst_stream(sid, 1))
            }
        } else if (sid == 0) {
            let nw = al_wrap((gcconn_conn_send_win(st) + inc));
            if (nw > 2147483647) {
                gc_fatal(st, 3, "connection window overflow")
            } else {
                gc_drain(gcconn_with_conn_send_win(st, nw))
            }
        } else if gcconn_streams(st).contains_key(sid) {
            let s = gcconn_streams(st).get(sid);
            let nw = al_wrap((gcstream_send_win(s) + inc));
            if (nw > 2147483647) {
                gc_complete_stream(gc_push(st, h2::acr_h2_frame_rst_stream(sid, 3)), sid, 13, "stream send window overflow", HashMap::new())
            } else {
                gc_drain(gc_put(st, sid, gcstream_with_send_win(s, nw)))
            }
        } else if al_truthy(&(gc_idle_or_bad_sid_p(st, sid))) {
            gc_fatal(st, 1, "WINDOW_UPDATE on idle or invalid stream")
        } else {
            st
        }
    }

    /// Fail all streams above last-sid when GOAWAY arrives or all streams when connection closes.
    // local
    // !caps: (!actors !try)
    fn gc_fail_streams(st: GcConn, ks: Vec<i64>, last_sid: i64, code: i64, detail: String) -> GcConn {
        if ks.is_none() {
            st
        } else {
            let sid = head(ks);
            gc_fail_streams((if (sid > last_sid) { gc_complete_stream(st, sid, code, detail, HashMap::new()) } else { st }), tail(ks), last_sid, code, detail)
        }
    }

    /// Dispatch one incoming HTTP/2 frame on the streaming client connection.
    // local
    // !caps: (!io !actors !try)
    fn gc_on_frame(st: GcConn, frame: h2::H2frame) -> Option<GcConn> {
        let ftype = h2::h2frame_ftype(frame);
        let flags = h2::h2frame_flags(frame);
        let sid = h2::h2frame_stream_id(frame);
        let payload = h2::h2frame_payload(frame);
        if (!(gcconn_cont_sid(st) == 0)) {
            if ((!(ftype == 9)) || (!(sid == gcconn_cont_sid(st)))) {
                gc_fatal(st, 1, "expected CONTINUATION")
            } else {
                let chunks = cons(payload, gcconn_cont_chunks(st));
                if ((chunks.len() > 64) || (gc::chunks_len(chunks, 0) > 262144)) {
                    gc_fatal(st, 11, "header block too large")
                } else if ((flags & 4) == 0) {
                    gcconn_with_cont_chunks(st, chunks)
                } else {
                    gc_finish_headers(gcconn_with_cont_es(gcconn_with_cont_chunks(gcconn_with_cont_sid(st, 0), None), None), sid, bytes_concat(reverse(chunks)), gcconn_cont_es(st))
                }
            }
        } else if ((!al_truthy(&(gcconn_got_settings(st)))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
            gc_fatal(st, 1, "first server frame must be SETTINGS")
        } else if (ftype == 0) {
            gc_on_data(st, frame)
        } else if (ftype == 1) {
            if al_truthy(&(gc_idle_or_bad_sid_p(st, sid))) {
                gc_fatal(st, 1, "HEADERS on idle or invalid stream")
            } else {
                let es = (!((flags & 1) == 0));
                let eh = (!((flags & 4) == 0));
                let block = gc::strip_headers(flags, payload);
                if al_truthy(&(eh)) {
                    gc_finish_headers(st, sid, block, es)
                } else {
                    gcconn_with_cont_es(gcconn_with_cont_chunks(gcconn_with_cont_sid(st, sid), vec![block]), es)
                }
            }
        } else if (ftype == 3) {
            if al_truthy(&(gc_idle_or_bad_sid_p(st, sid))) {
                gc_fatal(st, 1, "RST_STREAM on idle or invalid stream")
            } else {
                let ecode = gc::rd_u32(payload, 0);
                gc_complete_stream(st, sid, (if (ecode == 8) { 1 } else { (if (ecode == 7) { 14 } else { (if (ecode == 11) { 8 } else { 13 }) }) }), concat("stream reset (HTTP/2 error ", ecode.to_string(), ")"), HashMap::new())
            }
        } else if (ftype == 4) {
            if (!((flags & 1) == 0)) {
                st
            } else {
                let r = gc_settings_loop(st, payload, 0);
                if (!(head(r) == 0)) {
                    gc_fatal(st, head(r), "invalid SETTINGS")
                } else {
                    let st1 = gc_ctl_reserve(gcconn_with_got_settings(tail(r), true));
                    if st1.is_none() {
                        None
                    } else {
                        gc_drain(gc_push(st1, h2::acr_h2_frame_settings_ack()))
                    }
                }
            }
        } else if (ftype == 5) {
            gc_fatal(st, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
        } else if (ftype == 6) {
            if (!((flags & 1) == 0)) {
                st
            } else {
                let st1 = gc_ctl_reserve(st);
                if st1.is_none() {
                    None
                } else {
                    gc_push(st1, h2::acr_h2_frame_ping(payload, true))
                }
            }
        } else if (ftype == 7) {
            let lsid = (gc::rd_u32(payload, 0) & 2147483647);
            let ecode = gc::rd_u32(payload, 4);
            gc_fail_streams(gcconn_with_goaway_in(st, true), map_keys(gcconn_streams(st)), lsid, 14, concat("connection GOAWAY (HTTP/2 error ", ecode.to_string(), ")"))
        } else if (ftype == 8) {
            gc_on_window_update(st, sid, (gc::rd_u32(payload, 0) & 2147483647))
        } else if (ftype == 9) {
            gc_fatal(st, 1, "unexpected CONTINUATION")
        } else {
            st
        }
    }

    /// Expire active streams whose per-RPC deadline elapsed, sending RST_STREAM(CANCEL).
    // local
    // !caps: (!actors !try)
    fn gc_expire_due(st: GcConn, ks: Vec<i64>, now: i64) -> GcConn {
        if ks.is_none() {
            st
        } else {
            let sid = head(ks);
            let s = gcconn_streams(st).get(sid);
            let d = gcstream_deadline(s);
            gc_expire_due(if ((!al_truthy(&(gcstream_done(s)))) && (d > 0) && (d <= now)) {
                gc_complete_stream(gc_push(st, h2::acr_h2_frame_rst_stream(sid, 8)), sid, 4, "deadline exceeded", HashMap::new())
            } else {
                st
            }, tail(ks), now)
        }
    }

    /// Earliest active stream deadline in ns, or 0 when no active stream has a deadline.
    // local
    fn gc_next_deadline(ss: HashMap<i64, GcStream>, ks: Vec<i64>, best: i64) -> i64 {
        if ks.is_none() {
            best
        } else {
            let s = ss.get(head(ks));
            let d = gcstream_deadline(s);
            let next = if ((!al_truthy(&(gcstream_done(s)))) && (d > 0) && ((best == 0) || (d < best))) {
                d
            } else {
                best
            };
            gc_next_deadline(ss, tail(ks), next)
        }
    }

    /// Flush buffered outbound frames to the transport.
    // local
    // !caps: (!io !actors !try)
    fn gc_flush(st: GcConn) -> bool {
        let wb = gcconn_wbuf(st);
        if wb.is_none() {
            true
        } else {
            gt::tr_write_all(gcconn_tr(st), bytes_concat(reverse(wb)), 10000)
        }
    }

    /// Shutdown transport and mark every unfinished stream failed with UNAVAILABLE.
    // local
    // !caps: (!io !actors !try)
    fn gc_shutdown(st: GcConn, detail: String) -> GcConn {
        gt::tr_close(gcconn_tr(st));
        gc_fail_streams(st, map_keys(gcconn_streams(st)), 0, 14, detail)
    }

    /// Serve remaining buffered messages and final responses after transport EOF until closed or empty.
    // local
    // !caps: (!actors !try)
    fn gc_closed_loop(st: GcConn) -> Symbol {
        if (gcconn_streams(st).len() == 0) {
            sym("closed")
        } else {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    sym("closed")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_stream::GcMsg::GcRecv(sid, reply_to, tok) => {
                            gc_closed_loop(gc_on_recv(st, sid, reply_to, tok))
                        }
                        acr_grpc_stream::GcMsg::GcFinish(sid, reply_to, tok) => {
                            gc_closed_loop(gc_on_finish(st, sid, reply_to, tok))
                        }
                        acr_grpc_stream::GcMsg::GcSend(_sid, _p_2, reply_to, tok) => {
                            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcBoolRes(tok, None));
                            gc_closed_loop(st)
                        }
                        acr_grpc_stream::GcMsg::GcCloseSend(_sid, reply_to, tok) => {
                            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcBoolRes(tok, None));
                            gc_closed_loop(st)
                        }
                        acr_grpc_stream::GcMsg::GcOpen(_p_2, _m, _t, reply_to, tok) => {
                            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcOpenRes(tok, -1));
                            gc_closed_loop(st)
                        }
                        acr_grpc_stream::GcMsg::GcCancel(sid) => {
                            gc_closed_loop(gc_on_cancel(st, sid))
                        }
                        acr_grpc_stream::GcMsg::GcClose(reply_to, tok) => {
                            gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcBoolRes(tok, true));
                            sym("closed")
                        }
                    }
                }
            }
        }
    }

    /// Frame reader actor for a streaming client connection (O(wire) cursor + chunk-gather framing).
    // local
    // !caps: (!io !actors !try)
    fn gc_reader_loop(tr: h2::H2transport, buf: String, off: i64, coord: Pid<GcMsg>) -> Symbol {
        match gs_read_frame_step(tr, buf, off) {
            acr_grpc_stream::GsReadFrame::GsRfOk(frame, nbuf, noff) => {
                if (!(al_truthy(&(gt::grpc_send(coord, acr_grpc_stream::GcMsg::GcInFrame(frame)))))) {
                    sym("coord-gone")
                } else {
                    let __xar_msg = recv_timeout(20000); // recv-match
                    match __xar_msg {
                        None => {
                            sym("coord-timeout")
                        }
                        Some(__xar_m) => {
                            if matches!(__xar_m, acr_grpc_stream::GcReadAck::GcReadNext) {
                                gc_reader_loop(tr, nbuf, noff, coord)
                            } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == coord))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                sym("coord-down")
                            } else {
                                None
                            }
                        }
                    }
                }
            }
            acr_grpc_stream::GsReadFrame::GsRfErr(code, detail) => {
                gt::grpc_send(coord, acr_grpc_stream::GcMsg::GcInEnd(code, detail));
                sym("proto-err")
            }
            acr_grpc_stream::GsReadFrame::GsRfEof => {
                gt::grpc_send(coord, acr_grpc_stream::GcMsg::GcInEnd(0, "eof"));
                sym("eof")
            }
        }
    }

    /// Handle one coordinator message, returning updated state or nil when connection closed.
    // local
    // !caps: (!io !actors !try)
    fn gc_handle_msg(st: GcConn, reader: Pid<GcReadAck>, until: i64) -> Option<GcConn> {
        let wait_ms = (if (until > 0) { gc::ms_until(until, net::acr_monotonic_ns()) } else { 60000 });
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                st
            }
            Some(__xar_m) => {
                if matches!(__xar_m, acr_grpc_stream::GcMsg::GcInFrame(..)) {
                    let frame = __xar_m.frame;
                    if al_truthy(&(gt::grpc_send(reader, acr_grpc_stream::GcReadAck::GcReadNext))) {
                        gc_on_frame(st, frame)
                    } else {
                        gc_shutdown(st, "reader unavailable");
                        None
                    }
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcInEnd(..)) {
                    let code = __xar_m.code;
                    let detail = __xar_m.detail;
                    if (code == 0) {
                        let st1 = gc_shutdown(st, detail);
                        gc_closed_loop(st1);
                        None
                    } else {
                        gc_fatal(st, code, detail)
                    }
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == reader))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    let st1 = gc_shutdown(st, "connection closed");
                    gc_closed_loop(st1);
                    None
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcOpen(..)) {
                    let path = __xar_m.path;
                    let md = __xar_m.md;
                    let tmo = __xar_m.timeout_ms;
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    gc_on_open(st, path, md, tmo, reply_to, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcSend(..)) {
                    let sid = __xar_m.sid;
                    let payload = __xar_m.payload;
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    gc_on_send(st, sid, payload, reply_to, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcSendCancel(..)) {
                    let sid = __xar_m.sid;
                    let tok = __xar_m.tok;
                    gc_on_send_cancel(st, sid, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcCloseSend(..)) {
                    let sid = __xar_m.sid;
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    gc_on_close_send(st, sid, reply_to, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcCloseSendCancel(..)) {
                    let sid = __xar_m.sid;
                    let tok = __xar_m.tok;
                    gc_on_close_send_cancel(st, sid, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcRecv(..)) {
                    let sid = __xar_m.sid;
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    gc_on_recv(st, sid, reply_to, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcRecvCancel(..)) {
                    let sid = __xar_m.sid;
                    let tok = __xar_m.tok;
                    gc_on_recv_cancel(st, sid, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcCancel(..)) {
                    let sid = __xar_m.sid;
                    gc_on_cancel(st, sid)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcFinish(..)) {
                    let sid = __xar_m.sid;
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    gc_on_finish(st, sid, reply_to, tok)
                } else if matches!(__xar_m, acr_grpc_stream::GcMsg::GcClose(..)) {
                    let reply_to = __xar_m.reply_to;
                    let tok = __xar_m.tok;
                    let st1 = gc_push(st, h2::acr_h2_frame_goaway(0, 0, "client close"));
                    gc_flush(st1);
                    let ok = gt::tr_close(gcconn_tr(st1));
                    gc_fail_streams(st1, map_keys(gcconn_streams(st1)), 0, 14, "client closed");
                    gt::grpc_send(reply_to, acr_grpc_stream::GcReply::GcBoolRes(tok, ok));
                    None
                } else {
                    None
                }
            }
        }
    }

    /// Main coordinator loop for a streaming gRPC client connection.
    // local
    // !caps: (!io !actors !try)
    fn gc_loop(st: GcConn, reader: Pid<GcReadAck>) -> Symbol {
        let now = net::acr_monotonic_ns();
        let s0 = gc_drain(gc_expire_due(st, map_keys(gcconn_streams(st)), now));
        if (!al_truthy(&(gc_flush(s0)))) {
            gc_shutdown(s0, "write failed");
            sym("write-failed")
        } else {
            let s1 = gcconn_with_wbuf(s0, None);
            let until = gc_next_deadline(gcconn_streams(s1), map_keys(gcconn_streams(s1)), 0);
            let r = gc_handle_msg(s1, reader, until);
            if r.is_none() {
                sym("closed")
            } else {
                gc_loop(r, reader)
            }
        }
    }

    /// Start a streaming client coordinator over transport tr.
    // local
    // !caps: (!io !actors !try)
    fn gc_start_conn(tr: h2::H2transport, ctl: Option<Pid<gt::Grpctlsctl>>, scheme: String, auth: String, cipher: i64, alpn: String, peer_cert: String, max_recv: i64, max_send: i64) -> Option<GrpcStreamConn> {
        let init_wire = concat(h2::acr_h2_preface(), h2::acr_h2_frame_settings(vec![cons(2, 0), cons(4, gc_stream_win()), cons(5, 16384), cons(6, 65536)]), h2::acr_h2_frame_window_update(0, al_wrap((gc_conn_win() - 65535))));
        let mr = (if (max_recv > 0) { gc::imin(max_recv, 16777216) } else { 4194304 });
        let ms = (if (max_send > 0) { gc::imin(max_send, 16777216) } else { 4194304 });
        if (!(al_truthy(&(gt::tr_write_all(tr, init_wire, 10000))))) {
            gt::tr_close(tr);
            None
        } else {
            let coord = spawn(
                (|| {
                    let me: Pid<GcMsg> = self_();
                    let reader: Pid<GcReadAck> = spawn(
                        (|| {
                            monitor(me);
                            gt::tr_watch(tr);
                            gc_reader_loop(tr, "", 0, me)
                        }),
                        None
                    );
                    let st = make_gcconn(
                        tr,
                        scheme,
                        auth,
                        h2::acr_h2_hpack_new(4096),
                        h2::acr_h2_hpack_new(4096),
                        HashMap::new(),
                        1,
                        0,
                        None,
                        None,
                        gc_conn_win(),
                        0,
                        65535,
                        65535,
                        16384,
                        100,
                        None,
                        None,
                        0,
                        mr,
                        ms,
                        None
                    );
                    monitor(reader);
                    gc_loop(st, reader)
                }),
                None
            );
            make_grpcstreamconn(coord, tr, ctl, auth, cipher, alpn, peer_cert)
        }
    }

    /// Connect a cleartext h2c streaming gRPC client with explicit message size bounds.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_connect_opts(host: String, port: i64, max_recv: i64, max_send: i64) -> Option<GrpcStreamConn> {
        let fd = net::acr_tcp_connect_opt(host, port, 10000);
        if fd.is_none() {
            None
        } else {
            gc_start_conn(h2::h2tcptransport(fd), None, "http", concat(host, ":", port.to_string()), 0, "", "", max_recv, max_send)
        }
    }

    /// Connect a cleartext h2c streaming gRPC client with default 4 MiB message bounds.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_connect(host: String, port: i64) -> Option<GrpcStreamConn> {
        grpc_stream_connect_opts(host, port, 4194304, 4194304)
    }

    /// Connect a TLS 1.3 ALPN h2 streaming gRPC client with explicit message size bounds.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_stream_connect_tls_opts(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>, max_recv: i64, max_send: i64) -> Option<GrpcStreamConn> {
        let link = grpc_h2_connect_tls(host, port, sni, opts);
        if link.is_none() {
            None
        } else {
            let auth = concat((if (sni.len() > 0) { sni } else { host }), ":", port.to_string());
            gc_start_conn(grpctlslink_transport(link), grpctlslink_ctl(link), "https", auth, grpctlslink_cipher(link), grpctlslink_alpn(link), grpctlslink_peer_cert(link), max_recv, max_send)
        }
    }

    /// Connect a TLS 1.3 ALPN h2 streaming gRPC client with default 4 MiB message bounds.
    // !caps: (!io !fs-ro !actors !try)
    pub fn grpc_stream_connect_tls(host: String, port: i64, sni: String, opts: HashMap<Symbol, String>) -> Option<GrpcStreamConn> {
        grpc_stream_connect_tls_opts(host, port, sni, opts, 4194304, 4194304)
    }

    /// Non-inlinable hook stub rewritten by acr-pass to (call.rt (sym rt_acr_pid_alive) p).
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

    /// Await any GcReply matching tok from coord up to rem ms, fast-failing if coord exits (zero leaked monitors).
    // local
    // !caps: !actors
    fn await_gc_reply(coord: Pid<GcMsg>, tok: i64, slice: i64, rem: i64) -> Option<GcReply> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_grpc_stream::GcReply::GcOpenRes(t0, s) if (t0 == tok) => {
                            acr_grpc_stream::GcReply::GcOpenRes(t0, s)
                        }
                        acr_grpc_stream::GcReply::GcBoolRes(t0, ok) if (t0 == tok) => {
                            acr_grpc_stream::GcReply::GcBoolRes(t0, ok)
                        }
                        acr_grpc_stream::GcReply::GcRecvRes(t0, item) if (t0 == tok) => {
                            acr_grpc_stream::GcReply::GcRecvRes(t0, item)
                        }
                        acr_grpc_stream::GcReply::GcFinishRes(t0, resp) if (t0 == tok) => {
                            acr_grpc_stream::GcReply::GcFinishRes(t0, resp)
                        }
                        _ => None
                    }
                }
            }
        };
        if (!got.is_none()) {
            got
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(coord))) {
            await_gc_reply(coord, tok, (if (slice < 250) { al_wrap((slice * 2)) } else { 250 }), al_wrap((rem - w)))
        } else {
            await_gc_reply(coord, tok, 0, 0)
        }
    }

    /// Open a streaming gRPC RPC (bidi or client-stream) on conn; returns nil when refused, closed, or invalid.
    // local
    // !caps: (!io !actors)
    fn open_stream_impl(conn: GrpcStreamConn, service: String, method: String, md: HashMap<String, String>, timeout_ms: i64) -> Option<GrpcClientStream> {
        let coord = grpcstreamconn_coord(conn);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            None
        } else {
            let path = concat("/", service, "/", method);
            let tok = net::acr_monotonic_ns();
            let deadline = if (timeout_ms > 0) {
                al_wrap((tok + al_wrap((gc::imin(timeout_ms, 86400000) * 1000000))))
            } else {
                0
            };
            let me: Pid<GcReply> = self_();
            send(coord, acr_grpc_stream::GcMsg::GcOpen(path, md, timeout_ms, me, tok));
            let sid = {
                match await_gc_reply(coord, tok, 25, 10000) {
                    acr_grpc_stream::GcReply::GcOpenRes(_, s) => {
                        s
                    }
                    _ => {
                        -1
                    }
                }
            };
            if (sid < 0) {
                None
            } else {
                make_grpcclientstream(coord, sid, deadline)
            }
        }
    }

    /// Open a bidirectional streaming RPC on conn; returns nil if the stream cannot be opened.
    // !caps: (!io !actors)
    pub fn grpc_open_bidi(conn: GrpcStreamConn, service: String, method: String, md: HashMap<String, String>, timeout_ms: i64) -> Option<GrpcClientStream> {
        open_stream_impl(conn, service, method, md, timeout_ms)
    }

    /// Open a client-streaming RPC on conn; returns nil if the stream cannot be opened.
    // !caps: (!io !actors)
    pub fn grpc_open_client_stream(conn: GrpcStreamConn, service: String, method: String, md: HashMap<String, String>, timeout_ms: i64) -> Option<GrpcClientStream> {
        open_stream_impl(conn, service, method, md, timeout_ms)
    }

    /// Remaining wait budget in ms for a client stream operation (clamped to cap-ms).
    // local
    // !caps: !io
    fn stream_wait_ms(cs: GrpcClientStream, cap_ms: i64) -> i64 {
        let d = grpcclientstream_deadline(cs);
        if (d > 0) {
            gc::imin(cap_ms, al_wrap((gc::ms_until(d, net::acr_monotonic_ns()) + 2000)))
        } else {
            cap_ms
        }
    }

    /// Send one framed protobuf payload message on an open client/bidi stream; nil if closed/failed.
    // !caps: (!io !actors)
    pub fn grpc_client_send(cs: GrpcClientStream, payload: String) -> bool {
        let coord = grpcclientstream_coord(cs);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            None
        } else {
            let sid = grpcclientstream_sid(cs);
            let tok = net::acr_monotonic_ns();
            let me: Pid<GcReply> = self_();
            let wait = stream_wait_ms(cs, 60000);
            send(coord, acr_grpc_stream::GcMsg::GcSend(sid, payload, me, tok));
            match await_gc_reply(coord, tok, 25, wait) {
                acr_grpc_stream::GcReply::GcBoolRes(_, ok) => {
                    ok
                }
                _ => {
                    if al_truthy(&(__acr_rt_pid_alive(coord))) {
                        send(coord, acr_grpc_stream::GcMsg::GcSendCancel(sid, tok));
                    }
                    None
                }
            }
        }
    }

    /// Half-close the client send side (HTTP/2 END_STREAM on DATA) after flushing queued messages.
    // !caps: (!io !actors)
    pub fn grpc_client_close_send(cs: GrpcClientStream) -> bool {
        let coord = grpcclientstream_coord(cs);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            None
        } else {
            let sid = grpcclientstream_sid(cs);
            let tok = net::acr_monotonic_ns();
            let me: Pid<GcReply> = self_();
            let wait = stream_wait_ms(cs, 30000);
            send(coord, acr_grpc_stream::GcMsg::GcCloseSend(sid, me, tok));
            match await_gc_reply(coord, tok, 25, wait) {
                acr_grpc_stream::GcReply::GcBoolRes(_, ok) => {
                    ok
                }
                _ => {
                    if al_truthy(&(__acr_rt_pid_alive(coord))) {
                        send(coord, acr_grpc_stream::GcMsg::GcCloseSendCancel(sid, tok));
                    }
                    None
                }
            }
        }
    }

    /// Receive the next framed message (or EOF/error) from the server, waiting at most timeout-ms.
    // !caps: (!io !actors)
    pub fn grpc_client_recv_timeout(cs: GrpcClientStream, timeout_ms: i64) -> GrpcRecvItem {
        let coord = grpcclientstream_coord(cs);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(14, "connection closed")
        } else {
            let sid = grpcclientstream_sid(cs);
            let tok = net::acr_monotonic_ns();
            let me: Pid<GcReply> = self_();
            let wait = (if (timeout_ms > 0) { timeout_ms } else { stream_wait_ms(cs, 60000) });
            send(coord, acr_grpc_stream::GcMsg::GcRecv(sid, me, tok));
            match await_gc_reply(coord, tok, 25, wait) {
                acr_grpc_stream::GcReply::GcRecvRes(_, item) => {
                    item
                }
                _ => {
                    if al_truthy(&(__acr_rt_pid_alive(coord))) {
                        send(coord, acr_grpc_stream::GcMsg::GcRecvCancel(sid, tok));
                        acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(4, "recv timeout")
                    } else {
                        acr_grpc_stream::GrpcRecvItem::GrpcRecvErr(14, "connection closed")
                    }
                }
            }
        }
    }

    /// Receive the next framed message (or EOF/error) from the server, bounded by the RPC deadline.
    // !caps: (!io !actors)
    pub fn grpc_client_recv(cs: GrpcClientStream) -> GrpcRecvItem {
        grpc_client_recv_timeout(cs, 0)
    }

    /// Cancel an active client/bidi stream immediately with HTTP/2 RST_STREAM(CANCEL).
    // !caps: !actors
    pub fn grpc_client_cancel(cs: GrpcClientStream) -> bool {
        send(grpcclientstream_coord(cs), acr_grpc_stream::GcMsg::GcCancel(grpcclientstream_sid(cs)));
        true
    }

    /// Await stream completion and return final gRPC status, message, headers, trailers, and any unread messages.
    // !caps: (!io !actors)
    pub fn grpc_client_finish(cs: GrpcClientStream) -> GrpcStreamResponse {
        let coord = grpcclientstream_coord(cs);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            stream_err(14, "connection closed")
        } else {
            let tok = net::acr_monotonic_ns();
            let me: Pid<GcReply> = self_();
            let wait = stream_wait_ms(cs, 60000);
            send(coord, acr_grpc_stream::GcMsg::GcFinish(grpcclientstream_sid(cs), me, tok));
            match await_gc_reply(coord, tok, 25, wait) {
                acr_grpc_stream::GcReply::GcFinishRes(_, resp) => {
                    resp
                }
                _ => {
                    if al_truthy(&(__acr_rt_pid_alive(coord))) {
                        stream_err(4, "deadline exceeded")
                    } else {
                        stream_err(14, "connection closed")
                    }
                }
            }
        }
    }

    /// Rotate TLS sending keys on a streaming client connection; nil on h2c.
    // !caps: !actors
    pub fn grpc_stream_rekey(conn: GrpcStreamConn, request_peer: bool) -> bool {
        let ctl = grpcstreamconn_ctl(conn);
        if ctl.is_none() {
            None
        } else {
            grpc_h2_tls_rekey(ctl, request_peer)
        }
    }

    /// Gracefully close a streaming client connection with GOAWAY(NO_ERROR) and wait for closure.
    // !caps: (!io !actors !try)
    pub fn grpc_stream_close(conn: GrpcStreamConn) -> bool {
        let coord = grpcstreamconn_coord(conn);
        let tok = net::acr_monotonic_ns();
        let me: Pid<GcReply> = self_();
        monitor(coord);
        {
            let __xar_m = grpcstreamconn_transport(conn);
            if false {
                None;
            } else if false {
                monitor(writer);
            }
        }
        send(coord, acr_grpc_stream::GcMsg::GcClose(me, tok));
        let ok = {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_grpc_stream::GcReply::GcBoolRes(..)) &&
                        (|t0, r| (t0 == tok))(__xar_m.tok, __xar_m.ok)) {
                        let t0 = __xar_m.tok;
                        let r = __xar_m.ok;
                        {
                            let __xar_msg_2 = recv_timeout(5000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == coord))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        r
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == coord))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        };
        let __xar_m = grpcstreamconn_transport(conn);
        if false {
            ok
        } else if false {
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m_2) => {
                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                        (|p, reason| (p == writer))(head(tail(__xar_m_2)), head(tail(tail(__xar_m_2))))) {
                        let p = head(tail(__xar_m_2));
                        let reason = head(tail(tail(__xar_m_2)));
                        if al_truthy(&(ok)) {
                            (al_eq(reason, sym("normal")) || al_eq(reason, sym("noproc")))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            }
        } else {
            None
        }
    }

    /// Messages handled by the server manager actor that owns every live connection.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsMgrMsg {
        GsMgrAccept(h2::H2transport, String, Pid<GsAcceptAck>, i64),
        GsMgrAcceptorDone,
        GsMgrStop(Pid<GsMgrReply>),
    }

    /// Report from a TLS handshake actor to its accept loop: its socket is no longer the loop's to close.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsPoolMsg {
        GsHsDone(Pid<GsAcceptAck>),
    }

    /// Acknowledgement transfers transport ownership; the acceptor closes on refusal or timeout.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsAcceptAck {
        GsAcceptAcked(i64, bool),
    }

    /// Reply from the server manager once shutdown completed.
    #[derive(Debug, Clone, PartialEq)]
    pub enum GsMgrReply {
        GsMgrStopped(bool),
    }

    /// In-flight TLS handshakes: handshake actor to the accepted socket the loop still owns.
    pub type GsHs = HashMap<Pid<GsAcceptAck>, i64>;

    /// Transfer a transport only after acknowledged admission; otherwise close it here.
    // local
    // !caps: (!io !actors !try)
    fn gs_handoff(mgr: Pid<GsMgrMsg>, tr: h2::H2transport, pc: String) -> bool {
        let deadline = al_wrap((net::acr_monotonic_ns() + 1000000000));
        if (al_truthy(&(gt::grpc_send(mgr, acr_grpc_stream::GsMgrMsg::GsMgrAccept(tr, pc, self_(), deadline)))) &&
            al_truthy(&({
                let __xar_msg = recv(); // recv-match
                if (matches!(__xar_msg, acr_grpc_stream::GsAcceptAck::GsAcceptAcked(..)) &&
                    (|d, owned| (d == deadline))(__xar_msg.deadline, __xar_msg.owned)) {
                    let d = __xar_msg.deadline;
                    let owned = __xar_msg.owned;
                    owned
                } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                    (|p| (p == mgr))(head(tail(__xar_msg)))) {
                    let p = head(tail(__xar_msg));
                    None
                } else {
                    None
                }
            }))) {
            true
        } else {
            gt::tr_close(tr);
            None
        }
    }

    /// One TLS handshake actor: run the parsed server profile (ALPN h2 enforced) on one accepted socket.
    // local
    // !caps: (!io !fs-ro !actors !try)
    fn gs_tls_hs_one(fd: i64, cfg: tls::Tlsservercfg, tmo: i64, mgr: Pid<GsMgrMsg>, lp: Pid<GsPoolMsg>) -> Symbol {
        let link = grpc_tls_link(tls::acr_tls_accept_fd_opts(fd, cfg, tmo));
        let me: Pid<GsAcceptAck> = self_();
        gt::grpc_send(lp, acr_grpc_stream::GsPoolMsg::GsHsDone(me));
        if link.is_none() {
            sym("failed")
        } else {
            gs_handoff(mgr, grpctlslink_transport(link), grpctlslink_peer_cert(link));
            sym("accepted")
        }
    }

    /// Forget finished handshakes whose reports already arrived, closing sockets of crashed handshake actors.
    // local
    // !caps: (!io !actors)
    fn gs_hs_reap(hs: GsHs) -> GsHs {
        let __xar_msg = recv_timeout(0); // recv-match
        match __xar_msg {
            None => {
                hs
            }
            Some(__xar_m) => {
                if matches!(__xar_m, acr_grpc_stream::GsPoolMsg::GsHsDone(..)) {
                    let a = __xar_m.acceptor;
                    gs_hs_reap(map_del(hs, a))
                } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                    let a = head(tail(__xar_m));
                    if hs.contains_key(a) {
                        net::acr_tcp_close(hs.get(a));
                    }
                    gs_hs_reap(map_del(hs, a))
                } else {
                    None
                }
            }
        }
    }

    /// Close every in-flight handshake socket so a stopping server never waits for slow clients.
    // local
    // !caps: !io
    fn gs_hs_cancel(hs: GsHs, ks: Vec<Pid<GsAcceptAck>>) -> bool {
        if ks.is_none() {
            true
        } else {
            net::acr_tcp_close(hs.get(head(ks)));
            gs_hs_cancel(hs, tail(ks))
        }
    }

    /// Wait (bounded by until) for cancelled handshake actors to report or exit.
    // local
    // !caps: (!io !actors)
    fn gs_hs_drain(hs: GsHs, until: i64) -> bool {
        let left = gc::ms_until(until, net::acr_monotonic_ns());
        if ((hs.len() == 0) || (left == 0)) {
            (hs.len() == 0)
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    gs_hs_drain(hs, until)
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_grpc_stream::GsPoolMsg::GsHsDone(..)) {
                        let a = __xar_m.acceptor;
                        gs_hs_drain(map_del(hs, a), until)
                    } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let a = head(tail(__xar_m));
                        gs_hs_drain(map_del(hs, a), until)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// TLS accept loop: accept TCP sockets and spawn one bounded handshake actor per socket (max 256).
    // !caps: (!io !fs-ro !actors !try)
    pub fn gs_tls_accept_loop(lfd: i64, cfg: tls::Tlsservercfg, tmo: i64, mgr: Pid<GsMgrMsg>, hs: GsHs) -> Symbol {
        let fd = net::acr_tcp_accept_opt(lfd, -1);
        let hs1 = gs_hs_reap(hs);
        if (!fd.is_none()) {
            if (hs1.len() >= 256) {
                net::acr_tcp_close(fd);
                gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1)
            } else {
                let lp: Pid<GsPoolMsg> = self_();
                let a: Pid<GsAcceptAck> = spawn(
                    (|| {
                        monitor(mgr);
                        gs_tls_hs_one(fd, cfg, tmo, mgr, lp)
                    }),
                    None
                );
                monitor(a);
                gs_tls_accept_loop(lfd, cfg, tmo, mgr, map_put(hs1, a, fd))
            }
        } else if (net::acr_tcp_read_opt(lfd, 0, 0)).is_none() {
            gs_hs_cancel(hs1, map_keys(hs1));
            gs_hs_drain(hs1, al_wrap((net::acr_monotonic_ns() + 2000000000)));
            gt::grpc_send(mgr, acr_grpc_stream::GsMgrMsg::GsMgrAcceptorDone);
            sym("stopped")
        } else {
            {
                let __xar_msg = recv_timeout(20); // recv-match
                match __xar_msg {
                    None => {
                        None;
                    }
                    Some(__xar_m) => {
                                        }
                }
            }
            gs_tls_accept_loop(lfd, cfg, tmo, mgr, hs1)
        }
    }

    /// Cleartext h2c accept loop: hand each accepted socket to the manager until the listener closes.
    // !caps: (!io !actors !try)
    pub fn gs_tcp_accept_loop(lfd: i64, mgr: Pid<GsMgrMsg>) -> Symbol {
        let fd = net::acr_tcp_accept_opt(lfd, -1);
        if (!fd.is_none()) {
            gs_handoff(mgr, h2::h2tcptransport(fd), "");
            gs_tcp_accept_loop(lfd, mgr)
        } else if (net::acr_tcp_read_opt(lfd, 0, 0)).is_none() {
            gt::grpc_send(mgr, acr_grpc_stream::GsMgrMsg::GsMgrAcceptorDone);
            sym("stopped")
        } else {
            {
                let __xar_msg = recv_timeout(20); // recv-match
                match __xar_msg {
                    None => {
                        None;
                    }
                    Some(__xar_m) => {
                                        }
                }
            }
            gs_tcp_accept_loop(lfd, mgr)
        }
    }

}

