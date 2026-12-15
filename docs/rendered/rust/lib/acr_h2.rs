// [Alien pure view (rust) | 151 fns, 18 structs | 91 effectful]
// effects: spawn=11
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

pub mod acr_h2 {
    // export: h2transport, h2tcptransport, h2actortransport, h2transportcmd, h2trread, h2trwrite, h2trclose, h2transportreply, h2trreadres, h2trwriteres, h2trcloseres, h2frame, h2framedecoderes, h2frameok, h2frameneedmore, h2frameerr, hpackintres, hpackintok, hpackinterr, hpackctx, hpackdecoderes, hpackok, hpackerr, h2reqmap, h2respmap, h2result, h2ok, h2streamreset, h2goawayerr, h2err, h2client, h2streamhandle, h2server, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, h2streamhandle-stream-id, hpackctx-entries, hpackctx-size, hpackctx-max-size, acr-h2-preface, acr-h2-encode-frame, acr-h2-decode-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, acr-h2-hpack-int-encode, acr-h2-hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-hpack-decode, acr-h2-tcp-transport, acr-h2-make-transport, acr-h2-response, acr-h2-req-method, acr-h2-req-path, acr-h2-req-scheme, acr-h2-req-authority, acr-h2-req-headers, acr-h2-req-body, acr-h2-req-trailers, acr-h2-default-max-body, acr-h2-max-header-list, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, acr-h2-resp-status, acr-h2-resp-headers, acr-h2-resp-body, acr-h2-serve-transport, acr-h2-serve-transport-opts, acr-h2-start, acr-h2-start-opts, acr-h2-serve, acr-h2-port, acr-h2-stop, acr-h2-connect-transport, acr-h2-connect-transport-opts, acr-h2-connect, acr-h2-connect-opts, acr-h2-request, acr-h2-request-timeout, acr-h2-request-async, acr-h2-request-async-within, acr-h2-await, acr-h2-reset-stream, acr-h2-cancel-stream, acr-h2-ping, acr-h2-close

    use acr_net as net;

    use acr_supervisor as sup;

    use acr_h2_hpack as hp;

    use acr_h2_conn::*;

    /// Commands accepted by a pluggable custom transport actor (e.g. TLS 1.3 ALPN h2).
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2TransportCmd {
        H2TrRead(Pid<H2TransportReply>, i64, i64),
        H2TrWrite(Pid<H2TransportReply>, String, i64),
        H2TrClose(Pid<H2TransportReply>),
    }

    /// Replies from a pluggable custom transport actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2TransportReply {
        H2TrReadRes(Pid<H2TransportCmd>, Option<String>),
        H2TrWriteRes(Pid<H2TransportCmd>, Option<i64>),
        H2TrCloseRes(Pid<H2TransportCmd>, bool),
    }

    /// Pluggable byte-stream transport (cleartext TCP h2c or full-duplex actor-backed TLS 1.3 ALPN h2).
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2Transport {
        H2TcpTransport(i64),
        H2ActorTransport(Pid<H2TransportCmd>, Pid<H2TransportCmd>),
    }

    /// Decoded RFC 9113 HTTP/2 frame header and payload bytes (the record lives in lib/acr_h2_hpack.aln).
    pub type H2Frame = hp::H2frame;

    /// Build a decoded frame record from its type, flags, stream ID and payload.
    pub fn make_h2frame(ftype: i64, flags: i64, stream_id: i64, payload: String) -> H2Frame {
        hp::make_h2frame(ftype, flags, stream_id, payload)
    }

    /// Frame type byte of a decoded frame.
    pub fn h2frame_ftype(f: H2Frame) -> i64 {
        hp::h2frame_ftype(f)
    }

    /// Flags byte of a decoded frame.
    pub fn h2frame_flags(f: H2Frame) -> i64 {
        hp::h2frame_flags(f)
    }

    /// 31-bit stream identifier of a decoded frame.
    pub fn h2frame_stream_id(f: H2Frame) -> i64 {
        hp::h2frame_stream_id(f)
    }

    /// Payload bytes of a decoded frame.
    pub fn h2frame_payload(f: H2Frame) -> String {
        hp::h2frame_payload(f)
    }

    /// RFC 7541 HPACK dynamic table state with cached Huffman tables (the record lives in lib/acr_h2_hpack.aln).
    pub type HpackCtx = hp::Hpackctx;

    /// Dynamic table entries of an HPACK context, newest first.
    pub fn hpackctx_entries(c: HpackCtx) -> Vec<(String, String)> {
        hp::hpackctx_entries(c)
    }

    /// Current RFC 7541 size of the dynamic table in bytes.
    pub fn hpackctx_size(c: HpackCtx) -> i64 {
        hp::hpackctx_size(c)
    }

    /// Active maximum dynamic table size in bytes.
    pub fn hpackctx_max_size(c: HpackCtx) -> i64 {
        hp::hpackctx_max_size(c)
    }

    /// Result of decoding and validating one RFC 9113 frame from a byte buffer.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2FrameDecodeRes {
        H2FrameOk(H2Frame, String),
        H2FrameNeedMore,
        H2FrameErr(i64, String),
    }

    /// Result of decoding an HPACK prefix-coded integer (value and next byte offset).
    #[derive(Debug, Clone, PartialEq)]
    pub enum HpackIntRes {
        HpackIntOk(i64, i64),
        HpackIntErr(String),
    }

    /// Result of decoding an HPACK header block.
    #[derive(Debug, Clone, PartialEq)]
    pub enum HpackDecodeRes {
        HpackOk(Vec<(String, String)>, HpackCtx),
        HpackErr(String),
    }

    /// HTTP/2 request record containing :method, :path, :scheme, :authority, :headers, :trailers, :body.
    pub type H2ReqMap = HashMap<Val, Val> /* record {:authority: String, :body: String, :headers: HashMap<String, String>, :method: String, :path: String, :scheme: String, :trailers: HashMap<String, String>} */;

    /// HTTP/2 response record containing :status, :headers, :body.
    pub type H2RespMap = HashMap<Val, Val> /* record {:body: String, :headers: HashMap<String, String>, :status: i64} */;

    /// Outcome of an HTTP/2 client request; trailers are kept apart from the initial response headers.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2Result {
        H2Ok(i64, HashMap<String, String>, String, i64, HashMap<String, String>),
        H2StreamReset(i64, i64),
        H2GoAwayErr(i64, i64, String),
        H2Err(String),
    }

    /// Replies sent from the client coordinator actor to callers.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2ClientReply {
        H2StreamStarted(Pid<H2ClientCmd>, i64),
        H2StreamDone(Pid<H2ClientCmd>, i64, H2Result),
        H2PingStarted(Pid<H2ClientCmd>, i64),
        H2PingAns(Pid<H2ClientCmd>, i64, Option<String>),
        H2ResetAns(Pid<H2ClientCmd>, bool),
        H2CloseAns(Pid<H2ClientCmd>, bool),
    }

    /// Commands, writer events, and incoming frame events handled by the client coordinator actor.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H2ClientCmd {
        H2CliReq(Pid<H2ClientReply>, String, String, HashMap<String, String>, String),
        H2CliPing(Pid<H2ClientReply>, String),
        H2CliPingCancel(i64),
        H2CliReset(Pid<H2ClientReply>, i64, i64),
        H2CliCancel(i64),
        H2CliClose(Pid<H2ClientReply>),
        H2CliWriterEv(i64, i64),
        H2CliCtlAck,
        H2CliInFrame(H2Frame),
        H2CliInErr(i64, String),
        H2CliInEof,
    }

    /// Per-stream client receive assembly state (clen is -1 when no content-length was received).
    pub struct H2CliStream {
        pub reply_to: Pid<H2ClientReply>,
        pub method: String,
        pub status: i64,
        pub headers: HashMap<String, String>,
        pub body_chunks: Vec<String>,
        pub recv_bytes: i64,
        pub clen: i64,
        pub recv_win: i64,
        pub recv_consumed: i64,
        pub headers_done: bool,
        pub interim: i64,
    }

    pub fn make_h2clistream(reply_to: Pid<H2ClientReply>, method: String, status: i64, headers: HashMap<String, String>, body_chunks: Vec<String>, recv_bytes: i64, clen: i64, recv_win: i64, recv_consumed: i64, headers_done: bool, interim: i64) -> H2CliStream {
        H2CliStream { reply_to, method, status, headers, body_chunks, recv_bytes, clen, recv_win, recv_consumed, headers_done, interim }
    }

    /// A client request with an assigned stream ID waiting for a peer MAX_CONCURRENT_STREAMS slot.
    pub struct H2CliQueued {
        pub sid: i64,
        pub reply_to: Pid<H2ClientReply>,
        pub method: String,
        pub path: String,
        pub headers: HashMap<String, String>,
        pub body: String,
    }

    pub fn make_h2cliqueued(sid: i64, reply_to: Pid<H2ClientReply>, method: String, path: String, headers: HashMap<String, String>, body: String) -> H2CliQueued {
        H2CliQueued { sid, reply_to, method, path, headers, body }
    }

    /// Outstanding client PING keyed by opaque payload; a nil reply-to marks a timed-out (stale) waiter.
    pub struct H2PingWait {
        pub token: i64,
        pub reply_to: Option<Pid<H2ClientReply>>,
    }

    pub fn make_h2pingwait(token: i64, reply_to: Option<Pid<H2ClientReply>>) -> H2PingWait {
        H2PingWait { token, reply_to }
    }

    /// Complete client coordinator state threaded through its actor loop; ctl-pending counts control
    /// replies handed to the writer but not yet flushed, ctl-recv counts PING/SETTINGS frames received,
    /// and rd-consumed counts frames awaiting a reader credit refill.
    pub struct H2CliState {
        pub writer: Pid<H2writercmd>,
        pub reader: Pid<H2readermsg>,
        pub authority: String,
        pub scheme: String,
        pub next_sid: i64,
        pub last_sent: i64,
        pub hpack: HpackCtx,
        pub streams: HashMap<i64, H2CliStream>,
        pub queue: Vec<H2CliQueued>,
        pub pings: HashMap<String, H2PingWait>,
        pub ping_seq: i64,
        pub cont_sid: i64,
        pub cont_chunks: Vec<String>,
        pub cont_es: bool,
        pub conn_win: i64,
        pub conn_consumed: i64,
        pub peer_init_win: i64,
        pub peer_max_frame: i64,
        pub peer_hdr_tbl: i64,
        pub peer_max_streams: i64,
        pub got_settings: bool,
        pub goaway_recvd: bool,
        pub max_body: i64,
        pub ctl_pending: i64,
        pub ctl_recv: i64,
        pub rd_consumed: i64,
    }

    pub fn make_h2clistate(writer: Pid<H2writercmd>, reader: Pid<H2readermsg>, authority: String, scheme: String, next_sid: i64, last_sent: i64, hpack: HpackCtx, streams: HashMap<i64, H2CliStream>, queue: Vec<H2CliQueued>, pings: HashMap<String, H2PingWait>, ping_seq: i64, cont_sid: i64, cont_chunks: Vec<String>, cont_es: bool, conn_win: i64, conn_consumed: i64, peer_init_win: i64, peer_max_frame: i64, peer_hdr_tbl: i64, peer_max_streams: i64, got_settings: bool, goaway_recvd: bool, max_body: i64, ctl_pending: i64, ctl_recv: i64, rd_consumed: i64) -> H2CliState {
        H2CliState { writer, reader, authority, scheme, next_sid, last_sent, hpack, streams, queue, pings, ping_seq, cont_sid, cont_chunks, cont_es, conn_win, conn_consumed, peer_init_win, peer_max_frame, peer_hdr_tbl, peer_max_streams, got_settings, goaway_recvd, max_body, ctl_pending, ctl_recv, rd_consumed }
    }

    /// Handle to a multiplexed HTTP/2 client connection.
    pub struct H2Client {
        pub coord: Pid<H2ClientCmd>,
        pub authority: String,
        pub scheme: String,
    }

    pub fn make_h2client(coord: Pid<H2ClientCmd>, authority: String, scheme: String) -> H2Client {
        H2Client { coord, authority, scheme }
    }

    /// Handle to an in-flight asynchronous HTTP/2 client stream.
    pub struct H2StreamHandle {
        pub stream_id: i64,
        pub coord: Pid<H2ClientCmd>,
    }

    pub fn make_h2streamhandle(stream_id: i64, coord: Pid<H2ClientCmd>) -> H2StreamHandle {
        H2StreamHandle { stream_id, coord }
    }

    /// Running multiplexed HTTP/2 server handle.
    pub struct H2Server {
        pub lfd: i64,
        pub port: i64,
        pub mgr: Pid<H2srvmgrmsg>,
    }

    pub fn make_h2server(lfd: i64, port: i64, mgr: Pid<H2srvmgrmsg>) -> H2Server {
        H2Server { lfd, port, mgr }
    }

    /// Writer actor state: open-stream send windows (swins doubles as the set of streams the writer
    /// may still send on), pending DATA, and the coordinator to notify when a stream ends or resets.
    pub struct H2WState {
        pub tr: H2Transport,
        pub hpack: HpackCtx,
        pub conn_win: i64,
        pub peer_init_win: i64,
        pub max_frame: i64,
        pub swins: HashMap<i64, i64>,
        pub pending: Vec<H2pendingdata>,
        pub closed: bool,
        pub srv_owner: Option<Pid<H2srvcoordmsg>>,
        pub cli_owner: Option<Pid<H2ClientCmd>>,
        pub out: H2outbuf,
        pub rcache: Option<H2resphpcache>,
    }

    pub fn make_h2wstate(tr: H2Transport, hpack: HpackCtx, conn_win: i64, peer_init_win: i64, max_frame: i64, swins: HashMap<i64, i64>, pending: Vec<H2pendingdata>, closed: bool, srv_owner: Option<Pid<H2srvcoordmsg>>, cli_owner: Option<Pid<H2ClientCmd>>, out: H2outbuf, rcache: Option<H2resphpcache>) -> H2WState {
        H2WState { tr, hpack, conn_win, peer_init_win, max_frame, swins, pending, closed, srv_owner, cli_owner, out, rcache }
    }

    /// Result of one round-robin pass draining pending outbound DATA frames.
    pub struct DrainPassRes {
        pub ws: H2WState,
        pub progressed: bool,
    }

    pub fn make_drainpassres(ws: H2WState, progressed: bool) -> DrainPassRes {
        DrainPassRes { ws, progressed }
    }

    /// Return the 24-byte RFC 9113 client connection preface.
    pub fn acr_h2_preface() -> String {
        hp::acr_h2_preface()
    }

    /// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
    pub fn acr_h2_encode_frame(ftype: i64, flags: i64, stream_id: i64, payload: String) -> String {
        hp::acr_h2_encode_frame(ftype, flags, stream_id, payload)
    }

    /// Decode and validate one RFC 9113 frame from buf, enforcing max-frame-size.
    pub fn acr_h2_decode_frame(buf: String, max_frame_size: i64) -> H2FrameDecodeRes {
        let blen = buf.len();
        if (blen < 9) {
            acr_h2::H2FrameDecodeRes::H2FrameNeedMore
        } else {
            let plen = hp::read_u24_be(buf, 0);
            let ftype = al_at(buf, 3);
            let flags = al_at(buf, 4);
            let sid = hp::read_u31_be(buf, 5);
            if (plen > max_frame_size) {
                acr_h2::H2FrameDecodeRes::H2FrameErr(6, "frame length exceeds SETTINGS_MAX_FRAME_SIZE")
            } else if (blen < al_wrap((9 + plen))) {
                acr_h2::H2FrameDecodeRes::H2FrameNeedMore
            } else {
                let payload = (&buf[9..al_wrap((9 + plen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                let rest = if (blen == al_wrap((9 + plen))) {
                    ""
                } else {
                    (&buf[al_wrap((9 + plen))..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                let frame = make_h2frame(ftype, flags, sid, payload);
                let __xar_t18_tmp933 = hp::validate_h2_frame(frame);
                if (__xar_t18_tmp933).is_none() {
                    acr_h2::H2FrameDecodeRes::H2FrameOk(frame, rest)
                } else {
                    let verr = __xar_t18_tmp933;
                    acr_h2::H2FrameDecodeRes::H2FrameErr(head(verr), tail(verr))
                }
            }
        }
    }

    /// Build a SETTINGS frame from a list of (setting-id . value) pairs.
    pub fn acr_h2_frame_settings(pairs: Vec<(i64, i64)>) -> String {
        hp::acr_h2_frame_settings(pairs)
    }

    /// Build an empty SETTINGS ACK frame.
    pub fn acr_h2_frame_settings_ack() -> String {
        hp::acr_h2_frame_settings_ack()
    }

    /// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
    pub fn acr_h2_frame_ping(opaque8: String, ack: bool) -> String {
        hp::acr_h2_frame_ping(opaque8, ack)
    }

    /// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
    pub fn acr_h2_frame_goaway(last_sid: i64, err_code: i64, debug: String) -> String {
        hp::acr_h2_frame_goaway(last_sid, err_code, debug)
    }

    /// Build a RST_STREAM frame for stream-id with a 32-bit error code.
    pub fn acr_h2_frame_rst_stream(sid: i64, err_code: i64) -> String {
        hp::acr_h2_frame_rst_stream(sid, err_code)
    }

    /// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
    pub fn acr_h2_frame_window_update(sid: i64, inc: i64) -> String {
        hp::acr_h2_frame_window_update(sid, inc)
    }

    /// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
    pub fn acr_h2_hpack_int_encode(val: i64, prefix_bits: i64, n: i64) -> String {
        hp::acr_h2_hpack_int_encode(val, prefix_bits, n)
    }

    /// Encode s using RFC 7541 Appendix B Huffman coding.
    pub fn acr_h2_huffman_encode(s: String) -> String {
        hp::acr_h2_huffman_encode(s)
    }

    /// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
    pub fn acr_h2_huffman_decode(s: String) -> Option<String> {
        hp::acr_h2_huffman_decode(s)
    }

    /// Construct a fresh HPACK context with the given initial and protocol max dynamic table size.
    pub fn acr_h2_hpack_new(max_table_size: i64) -> HpackCtx {
        hp::acr_h2_hpack_new(max_table_size)
    }

    /// Update the HPACK context's active max dynamic table size, evicting entries as needed.
    pub fn acr_h2_hpack_set_max_size(ctx: HpackCtx, new_max: i64) -> HpackCtx {
        hp::acr_h2_hpack_set_max_size(ctx, new_max)
    }

    /// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context; a shrink evicts entries and
    /// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
    pub fn acr_h2_hpack_set_proto_max(ctx: HpackCtx, proto_max: i64) -> HpackCtx {
        hp::acr_h2_hpack_set_proto_max(ctx, proto_max)
    }

    /// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
    pub fn acr_h2_hpack_encode(ctx: HpackCtx, headers: Vec<(String, String)>, use_huffman: bool) -> (String, HpackCtx) {
        hp::acr_h2_hpack_encode(ctx, headers, use_huffman)
    }

    /// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
    /// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
    /// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
    pub fn acr_h2_max_header_list() -> i64 {
        hp::acr_h2_max_header_list()
    }

    /// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos.
    pub fn acr_h2_hpack_int_decode(s: String, pos: i64, n: i64) -> HpackIntRes {
        let __xar_m = hp::hpack_int_decode(s, pos, n);
        if false {
            acr_h2::HpackIntRes::HpackIntOk(v, p)
        } else if false {
            acr_h2::HpackIntRes::HpackIntErr(d)
        } else {
            None
        }
    }

    /// Decode an RFC 7541 HPACK header block, returning HpackOk(headers, updated-ctx) or HpackErr.
    pub fn acr_h2_hpack_decode(ctx: HpackCtx, block: String) -> HpackDecodeRes {
        let __xar_m = hp::hpack_decode_block(ctx, block);
        if false {
            acr_h2::HpackDecodeRes::HpackOk(hs, c)
        } else if false {
            acr_h2::HpackDecodeRes::HpackErr(d)
        } else {
            None
        }
    }

    /// Wrap a lib/acr_net.aln TCP socket descriptor in a pluggable H2Transport.
    pub fn acr_h2_tcp_transport(fd: i64) -> H2Transport {
        acr_h2::H2Transport::H2TcpTransport(fd)
    }

    /// Actor loop backing a closure-based pluggable H2Transport; only the owns-close actor invokes cfn
    /// so the underlying descriptor is closed exactly once.
    /// The !e parameter publishes the closures' capabilities, so each call is statically effect-checked.
    // local
    // !caps: (!io !actors !e)
    fn h2_closure_tr_loop(rfn: impl Fn(i64, i64) -> Option<String>, wfn: impl Fn(String, i64) -> Option<i64>, cfn: impl Fn() -> bool, owns_close: bool) -> Symbol {
        let tself = self_();
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_h2::H2TransportCmd::H2TrRead(reply_to, max_bytes, timeout_ms) => {
                send(reply_to, acr_h2::H2TransportReply::H2TrReadRes(tself, rfn(max_bytes, timeout_ms)));
                h2_closure_tr_loop(rfn, wfn, cfn, owns_close)
            }
            acr_h2::H2TransportCmd::H2TrWrite(reply_to, data, timeout_ms) => {
                send(reply_to, acr_h2::H2TransportReply::H2TrWriteRes(tself, wfn(data, timeout_ms)));
                h2_closure_tr_loop(rfn, wfn, cfn, owns_close)
            }
            acr_h2::H2TransportCmd::H2TrClose(reply_to) => {
                send(
                    reply_to,
                    acr_h2::H2TransportReply::H2TrCloseRes(tself, (if al_truthy(&(owns_close)) { cfn() } else { true }))
                );
                sym("closed")
            }
        }
    }

    /// Construct a full-duplex pluggable H2Transport from read, write, and close closures (e.g. TLS 1.3 ALPN h2).
    // !caps: (!io !actors !e)
    pub fn acr_h2_make_transport(rfn: impl Fn(i64, i64) -> Option<String>, wfn: impl Fn(String, i64) -> Option<i64>, cfn: impl Fn() -> bool) -> H2Transport {
        let r_actor = spawn(
            (|| {
                h2_closure_tr_loop(rfn, wfn, cfn, None)
            }),
            None
        );
        let w_actor = spawn(
            (|| {
                h2_closure_tr_loop(rfn, wfn, cfn, true)
            }),
            None
        );
        acr_h2::H2Transport::H2ActorTransport(r_actor, w_actor)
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

    /// Clamp a millisecond timeout to [0, 86400000] so adding 5000 ms never overflows 61-bit fixnums.
    // local
    fn h2_clamp_tmo(ms: i64) -> i64 {
        if (ms <= 0) {
            0
        } else if (ms > 86400000) {
            86400000
        } else {
            ms
        }
    }

    /// Wait up to rem-ms for H2TrWriteRes from writer, fast-failing if writer exits (zero leaked monitors).
    // local
    // !caps: !actors
    fn tr_await_write(writer: Pid<H2TransportCmd>, slice: i64, rem: i64) -> Option<i64> {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, None)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h2::H2TransportReply::H2TrWriteRes(from, wrote) if (from == writer) => {
                            cons(true, wrote)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            None
        } else if al_truthy(&(__acr_rt_pid_alive(writer))) {
            tr_await_write(writer, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h2::H2TransportReply::H2TrWriteRes(from, wrote) if (from == writer) => {
                            wrote
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Perform one read on H2Transport tr; a negative timeout-ms waits indefinitely (idle connections).
    // local
    // !caps: (!io !actors)
    fn transport_read(tr: H2Transport, max_bytes: i64, timeout_ms: i64) -> Option<String> {
        match tr {
            acr_h2::H2Transport::H2TcpTransport(fd) => {
                net::acr_tcp_read_opt(fd, max_bytes, timeout_ms)
            }
            acr_h2::H2Transport::H2ActorTransport(reader, _writer) => {
                if (!al_truthy(&(__acr_rt_pid_alive(reader)))) {
                    None
                } else {
                    send(reader, acr_h2::H2TransportCmd::H2TrRead(self_(), max_bytes, timeout_ms));
                    if (timeout_ms < 0) {
                        let __xar_msg = recv(); // recv-match
                        if (matches!(__xar_msg, acr_h2::H2TransportReply::H2TrReadRes(..)) &&
                            (|from, data| (from == reader))(__xar_msg.from, __xar_msg.data)) {
                            let from = __xar_msg.from;
                            let data = __xar_msg.data;
                            data
                        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
                            (|p| (p == reader))(head(tail(__xar_msg)))) {
                            let p = head(tail(__xar_msg));
                            None
                        } else {
                            None
                        }
                    } else {
                        let __xar_msg = recv_timeout(al_wrap((h2_clamp_tmo(timeout_ms) + 5000))); // recv-match
                        match __xar_msg {
                            None => {
                                None
                            }
                            Some(__xar_m) => {
                                if (matches!(__xar_m, acr_h2::H2TransportReply::H2TrReadRes(..)) &&
                                    (|from, data| (from == reader))(__xar_m.from, __xar_m.data)) {
                                    let from = __xar_m.from;
                                    let data = __xar_m.data;
                                    data
                                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                    (|p| (p == reader))(head(tail(__xar_m)))) {
                                    let p = head(tail(__xar_m));
                                    None
                                } else {
                                    None
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /// Monitor an actor-backed transport's read actor so close wakes an indefinitely blocked frame reader.
    // local
    // !caps: !actors
    fn transport_watch(tr: H2Transport) -> bool {
        match tr {
            acr_h2::H2Transport::H2ActorTransport(reader, _writer) => {
                monitor(reader);
                true
            }
            _ => {
                None
            }
        }
    }

    /// Perform one write on H2Transport tr, fast-failing if an actor-backed writer already exited.
    // local
    // !caps: (!io !actors)
    fn transport_write(tr: H2Transport, data: String, timeout_ms: i64) -> Option<i64> {
        match tr {
            acr_h2::H2Transport::H2TcpTransport(fd) => {
                net::acr_tcp_write_opt(fd, data, timeout_ms)
            }
            acr_h2::H2Transport::H2ActorTransport(_reader, writer) => {
                if (!al_truthy(&(__acr_rt_pid_alive(writer)))) {
                    None
                } else {
                    send(writer, acr_h2::H2TransportCmd::H2TrWrite(self_(), data, timeout_ms));
                    tr_await_write(writer, 25, al_wrap((h2_clamp_tmo(timeout_ms) + 5000)))
                }
            }
        }
    }

    /// Close H2Transport tr within tmo-ms, monitoring actor writer so an already-exited writer never stalls.
    // local
    // !caps: (!io !actors)
    fn transport_close(tr: H2Transport, tmo_ms: i64) -> bool {
        match tr {
            acr_h2::H2Transport::H2TcpTransport(fd) => {
                net::acr_tcp_close(fd)
            }
            acr_h2::H2Transport::H2ActorTransport(reader, writer) => {
                let me = self_();
                let wait = (if (tmo_ms > 0) { tmo_ms } else { 0 });
                monitor(writer);
                send(writer, acr_h2::H2TransportCmd::H2TrClose(me));
                let ok = {
                    let __xar_msg = recv_timeout(wait); // recv-match
                    match __xar_msg {
                        None => {
                            None
                        }
                        Some(__xar_m) => {
                            if (matches!(__xar_m, acr_h2::H2TransportReply::H2TrCloseRes(..)) &&
                                (|from, res| (from == writer))(__xar_m.from, __xar_m.ok)) {
                                let from = __xar_m.from;
                                let res = __xar_m.ok;
                                res
                            } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == writer))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                None
                            } else {
                                None
                            }
                        }
                    }
                };
                send(reader, acr_h2::H2TransportCmd::H2TrClose(me));
                ok
            }
        }
    }

    /// Write all bytes of data to tr, returning t on full write or nil on error/EOF.
    // local
    // !caps: (!io !actors)
    fn transport_write_all(tr: H2Transport, data: String, timeout_ms: i64) -> bool {
        let n = data.len();
        if (n == 0) {
            true
        } else {
            let __xar_t18_tmp933 = transport_write(tr, data, timeout_ms);
            if (__xar_t18_tmp933).is_none() {
                None
            } else {
                let wrote = __xar_t18_tmp933;
                if (wrote <= 0) {
                    None
                } else if (wrote >= n) {
                    true
                } else {
                    transport_write_all(tr, (&data[wrote..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */), timeout_ms)
                }
            }
        }
    }

    /// Gather short transport reads without recopying the accumulated prefix or unread tail on every read.
    // local
    // !caps: (!io !actors)
    fn transport_read_more(tr: H2Transport, rem: i64, timeout_ms: i64, chunks: Vec<String>) -> H2exactres {
        let __xar_t18_tmp933 = transport_read(tr, hp::fx_max(4096, rem), timeout_ms);
        if (__xar_t18_tmp933).is_none() {
            h2exacteof()
        } else {
            let chunk = __xar_t18_tmp933;
            let n = chunk.len();
            if (n == 0) {
                h2exacteof()
            } else if (n < rem) {
                transport_read_more(tr, al_wrap((rem - n)), timeout_ms, cons(chunk, chunks))
            } else {
                let last = if (n == rem) {
                    chunk
                } else {
                    (&chunk[0..rem] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                };
                h2exactok(
                    (if chunks.is_none() { last } else { bytes_concat(reverse(cons(last, chunks))) }),
                    (if (n == rem) { "" } else { chunk }),
                    (if (n == rem) { 0 } else { rem })
                )
            }
        }
    }

    /// Read exactly need bytes from buf[off..) then tr, advancing off in place with zero O(N^2) tail copying.
    // local
    // !caps: (!io !actors)
    fn transport_read_exact(tr: H2Transport, buf: String, off: i64, need: i64, timeout_ms: i64) -> H2exactres {
        let blen = buf.len();
        let avail = al_wrap((blen - off));
        if (need == 0) {
            h2exactok("", buf, off)
        } else if (avail == need) {
            h2exactok(
                if (off == 0) {
                    buf
                } else {
                    (&buf[off..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                },
                "",
                0
            )
        } else if (avail > need) {
            h2exactok(
                (&buf[off..al_wrap((off + need))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                buf,
                al_wrap((off + need))
            )
        } else {
            transport_read_more(tr, al_wrap((need - avail)), timeout_ms, if (avail == 0) {
                None
            } else {
                vec![
                    if (off == 0) {
                        buf
                    } else {
                        (&buf[off..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    }
                ]
            })
        }
    }

    /// Build a typed HTTP/2 response record with :status, :headers, and :body.
    pub fn acr_h2_response(status: i64, headers: HashMap<String, String>, body: String) -> H2RespMap {
        HashMap::from([(sym(":status"), status), (sym(":headers"), headers), (sym(":body"), body)])
    }

    /// Return the :method string from an HTTP/2 request record.
    pub fn acr_h2_req_method(req: H2ReqMap) -> String {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":method"))))) {
            let m = ((__xar_t18_tmp933).get(&(sym(":method"))).cloned()).expect("record key present");
            m
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :path string from an HTTP/2 request record.
    pub fn acr_h2_req_path(req: H2ReqMap) -> String {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":path"))))) {
            let p = ((__xar_t18_tmp933).get(&(sym(":path"))).cloned()).expect("record key present");
            p
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :scheme string from an HTTP/2 request record.
    pub fn acr_h2_req_scheme(req: H2ReqMap) -> String {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":scheme"))))) {
            let s = ((__xar_t18_tmp933).get(&(sym(":scheme"))).cloned()).expect("record key present");
            s
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :authority string from an HTTP/2 request record.
    pub fn acr_h2_req_authority(req: H2ReqMap) -> String {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":authority"))))) {
            let a = ((__xar_t18_tmp933).get(&(sym(":authority"))).cloned()).expect("record key present");
            a
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :headers map from an HTTP/2 request record.
    pub fn acr_h2_req_headers(req: H2ReqMap) -> HashMap<String, String> {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":headers"))))) {
            let h = ((__xar_t18_tmp933).get(&(sym(":headers"))).cloned()).expect("record key present");
            h
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :body string from an HTTP/2 request record.
    pub fn acr_h2_req_body(req: H2ReqMap) -> String {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":body"))))) {
            let b = ((__xar_t18_tmp933).get(&(sym(":body"))).cloned()).expect("record key present");
            b
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :status code from an HTTP/2 response record.
    pub fn acr_h2_resp_status(resp: H2RespMap) -> i64 {
        let __xar_t18_tmp933 = resp;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":status"))))) {
            let s = ((__xar_t18_tmp933).get(&(sym(":status"))).cloned()).expect("record key present");
            s
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :headers map from an HTTP/2 response record.
    pub fn acr_h2_resp_headers(resp: H2RespMap) -> HashMap<String, String> {
        let __xar_t18_tmp933 = resp;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":headers"))))) {
            let h = ((__xar_t18_tmp933).get(&(sym(":headers"))).cloned()).expect("record key present");
            h
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the :body string from an HTTP/2 response record.
    pub fn acr_h2_resp_body(resp: H2RespMap) -> String {
        let __xar_t18_tmp933 = resp;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":body"))))) {
            let b = ((__xar_t18_tmp933).get(&(sym(":body"))).cloned()).expect("record key present");
            b
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Return the request trailer fields (kept apart from :headers so trailers never override them).
    pub fn acr_h2_req_trailers(req: H2ReqMap) -> HashMap<String, String> {
        let __xar_t18_tmp933 = req;
        if (true && ((__xar_t18_tmp933).contains_key(&(sym(":trailers"))))) {
            let tr = ((__xar_t18_tmp933).get(&(sym(":trailers"))).cloned()).expect("record key present");
            tr
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Build an HTTP/2 request record from decoded pseudo-headers, regular headers, trailers, and body.
    // local
    fn make_req_map(method: String, path: String, scheme: String, authority: String, headers: HashMap<String, String>, trailers: HashMap<String, String>, body: String) -> H2ReqMap {
        HashMap::from([
            (sym(":method"), method),
            (sym(":path"), path),
            (sym(":scheme"), scheme),
            (sym(":authority"), authority),
            (sym(":headers"), headers),
            (sym(":trailers"), trailers),
            (sym(":body"), body)
        ])
    }

    /// Return the default receive body bound (16 MiB) applied by servers and clients.
    pub fn acr_h2_default_max_body() -> i64 {
        hp::acr_h2_default_max_body()
    }

    /// Aggregate request-body bytes one connection may buffer across all of its streams before the server
    /// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
    pub fn acr_h2_max_conn_buffer() -> i64 {
        hp::acr_h2_max_conn_buffer()
    }

    /// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
    /// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
    /// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
    pub fn acr_h2_max_pending_ctl() -> i64 {
        hp::acr_h2_max_pending_ctl()
    }

    /// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
    /// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
    pub fn acr_h2_max_ctl_frames() -> i64 {
        hp::acr_h2_max_ctl_frames()
    }

    /// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
    /// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
    pub fn acr_h2_reader_window() -> i64 {
        hp::acr_h2_reader_window()
    }

    /// Emit an HPACK header block split across contiguous HEADERS and CONTINUATION frames per peer-max-frame.
    // local
    // !caps: (!io !actors)
    fn write_header_block(ws: H2WState, sid: i64, hblock: String, off: i64, end_stream: bool, first: bool) -> H2WState {
        let hlen = hblock.len();
        let take = hp::fx_min(al_wrap((hlen - off)), h2wstate_max_frame(ws));
        let is_last = (al_wrap((off + take)) >= hlen);
        let f_es = (if (al_truthy(&(first)) && al_truthy(&(end_stream))) { 1 } else { 0 });
        let f_eh = (if al_truthy(&(is_last)) { 4 } else { 0 });
        let seg = if ((off == 0) && al_truthy(&(is_last))) {
            hblock
        } else {
            (&hblock[off..al_wrap((off + take))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        };
        let ws1 = writer_write(ws, acr_h2_encode_frame((if al_truthy(&(first)) { 1 } else { 9 }), (f_es | f_eh), sid, seg));
        if (al_truthy(&(is_last)) || al_truthy(&(h2wstate_closed(ws1)))) {
            ws1
        } else {
            write_header_block(ws1, sid, hblock, al_wrap((off + take)), end_stream, None)
        }
    }

    /// Queue a coordinator event behind the frames already batched, so it is only reported once they
    /// have actually reached the transport.
    // local
    fn writer_defer(ws: H2WState, ev: i64) -> H2WState {
        h2wstate_with_out(ws, outbuf_defer(h2wstate_out(ws), ev))
    }

    /// Report to the owning coordinator that the writer finished sending (kind 0) or reset (kind 1) sid.
    // local
    fn writer_notify(ws: H2WState, sid: i64, kind: i64) -> H2WState {
        writer_defer(ws, al_wrap((al_wrap((sid * 2)) + kind)))
    }

    /// Report that one control reply left the writer, returning its credit to the coordinator.
    // local
    fn writer_ctl_ack(ws: H2WState) -> H2WState {
        writer_defer(ws, -1)
    }

    /// Deliver deferred coordinator events in the order they were queued.
    // local
    // !caps: !actors
    fn writer_emit_evs(ws: H2WState, evs: Vec<i64>) -> bool {
        if evs.is_none() {
            true
        } else {
            let so = h2wstate_srv_owner(ws);
            let co = h2wstate_cli_owner(ws);
            let ev = head(evs);
            if (ev < 0) {
                {
                    let __xar_t18_tmp933 = so;
                    if (__xar_t18_tmp933).is_none() {
                        None;
                    } else {
                        let s = __xar_t18_tmp933;
                        send(s, h2srvctlack());
                    }
                }
                let __xar_t18_tmp933 = co;
                if (__xar_t18_tmp933).is_none() {
                    None;
                } else {
                    let c = __xar_t18_tmp933;
                    send(c, acr_h2::H2ClientCmd::H2CliCtlAck);
                }
            } else {
                {
                    let __xar_t18_tmp933 = so;
                    if (__xar_t18_tmp933).is_none() {
                        None;
                    } else {
                        let s = __xar_t18_tmp933;
                        send(s, h2srvwriterev(al_wrap(al_div(ev, 2)), (ev & 1)));
                    }
                }
                let __xar_t18_tmp933 = co;
                if (__xar_t18_tmp933).is_none() {
                    None;
                } else {
                    let c = __xar_t18_tmp933;
                    send(c, acr_h2::H2ClientCmd::H2CliWriterEv(al_wrap(al_div(ev, 2)), (ev & 1)));
                }
            }
            writer_emit_evs(ws, tail(evs))
        }
    }

    /// Close the transport exactly once (waking the reader) and drop all send state and unsent bytes;
    /// deferred events stay queued so every coordinator waiter is still answered.
    // local
    // !caps: (!io !actors)
    fn writer_fail(ws: H2WState) -> H2WState {
        if al_truthy(&(h2wstate_closed(ws))) {
            ws
        } else {
            transport_close(h2wstate_tr(ws), 5000);
            h2wstate_with_out(
                h2wstate_with_closed(h2wstate_with_pending(h2wstate_with_swins(ws, HashMap::new()), None), true),
                outbuf_drop_bytes(h2wstate_out(ws))
            )
        }
    }

    /// Hand the whole batch to ONE transport write (a single TLS record / sendto when it fits), then
    /// release its deferred events; server events batch into one H2SrvWriterEvs message to cut lock contention.
    // local
    // !caps: (!io !actors)
    fn writer_flush(ws: H2WState, tmo: i64) -> H2WState {
        let ob = h2wstate_out(ws);
        let ok = al_or(
            h2wstate_closed(ws),
            || if (h2outbuf_bytes(ob) == 0) {
                true
            } else {
                transport_write_all(h2wstate_tr(ws), outbuf_wire(ob), tmo)
            }
        );
        let ws1 = (if al_truthy(&(ok)) { ws } else { writer_fail(ws) });
        let evs = h2outbuf_evs(ob);
        let so = h2wstate_srv_owner(ws1);
        if ((!so.is_none()) && (!evs.is_none()) && h2wstate_cli_owner(ws1).is_none()) {
            send(so, h2srvwriterevs(reverse(evs)));
        } else {
            writer_emit_evs(ws1, reverse(evs));
        }
        h2wstate_with_out(ws1, outbuf_new())
    }

    /// Flush queued wire bytes and close the transport, returning t iff BOTH flush and transport close succeeded.
    // local
    // !caps: (!io !actors)
    fn writer_flush_and_close(ws: H2WState, tmo: i64) -> bool {
        let ws1 = writer_flush(ws, tmo);
        let flush_ok = (!al_truthy(&(h2wstate_closed(ws1))));
        let close_ok = (if al_truthy(&(flush_ok)) { transport_close(h2wstate_tr(ws1), tmo) } else { None });
        (if al_truthy(&(flush_ok)) { close_ok } else { None })
    }

    /// Flush everything still batched, then close the transport.
    // local
    // !caps: (!io !actors)
    fn writer_close(ws: H2WState, tmo: i64) -> H2WState {
        writer_fail(writer_flush(ws, tmo))
    }

    /// Per-write batch cap: one 16 KiB TLS plaintext record for actor-backed (TLS) transports, 64 KiB
    /// for cleartext h2c sockets.
    // local
    fn writer_cap(ws: H2WState) -> i64 {
        match h2wstate_tr(ws) {
            acr_h2::H2Transport::H2TcpTransport(_fd) => {
                65536
            }
            _ => {
                16384
            }
        }
    }

    /// Append wire bytes to the outbound batch unless already closed; a frame that would overflow the cap
    /// flushes the batch first, and a full batch is flushed at once, so wire order is always preserved.
    // local
    // !caps: (!io !actors)
    fn writer_write(ws: H2WState, wire: String) -> H2WState {
        if al_truthy(&(h2wstate_closed(ws))) {
            ws
        } else {
            let cap = writer_cap(ws);
            let ws1 = if al_truthy(&(outbuf_fits_p(h2wstate_out(ws), wire.len(), cap))) {
                ws
            } else {
                writer_flush(ws, 15000)
            };
            if al_truthy(&(h2wstate_closed(ws1))) {
                ws1
            } else {
                let ws2 = h2wstate_with_out(ws1, outbuf_push(h2wstate_out(ws1), wire));
                if al_truthy(&(outbuf_full_p(h2wstate_out(ws2), cap))) {
                    writer_flush(ws2, 15000)
                } else {
                    ws2
                }
            }
        }
    }

    /// Forget stream sid: drop its send window (so late responses are discarded) and pending DATA.
    // local
    fn writer_drop_stream(ws: H2WState, sid: i64) -> H2WState {
        h2wstate_with_pending(
            h2wstate_with_swins(ws, map_del(h2wstate_swins(ws), sid)),
            drop_pending_stream(h2wstate_pending(ws), sid, None)
        )
    }

    /// Run one round-robin pass over pending DATA, sending up to one frame per unblocked open stream.
    // local
    // !caps: (!io !actors)
    fn drain_pending_pass(ws: H2WState, items: Vec<H2pendingdata>, kept: Vec<H2pendingdata>, progressed: bool) -> DrainPassRes {
        if al_truthy(&(h2wstate_closed(ws))) {
            make_drainpassres(ws, None)
        } else if items.is_none() {
            make_drainpassres(h2wstate_with_pending(ws, reverse(kept)), progressed)
        } else {
            let item = head(items);
            let sid = h2pendingdata_sid(item);
            let swins = h2wstate_swins(ws);
            if (!swins.contains_key(sid)) {
                drain_pending_pass(ws, tail(items), kept, progressed)
            } else {
                let data = h2pendingdata_data(item);
                let off = h2pendingdata_off(item);
                let es = h2pendingdata_end_stream(item);
                let rem = al_wrap((data.len() - off));
                let swin = swins.get(sid);
                let cwin = h2wstate_conn_win(ws);
                let avail = hp::fx_min(
                    hp::fx_min(cwin, swin),
                    hp::fx_min(
                        hp::fx_min(h2wstate_max_frame(ws), rem),
                        outbuf_data_limit(h2wstate_out(ws), writer_cap(ws), rem)
                    )
                );
                if (avail <= 0) {
                    drain_pending_pass(ws, tail(items), cons(item, kept), progressed)
                } else {
                    let noff = al_wrap((off + avail));
                    let done = (noff >= data.len());
                    let fin = (if al_truthy(&(done)) { es } else { None });
                    let wire = acr_h2_encode_frame(0, (if al_truthy(&(fin)) { 1 } else { 0 }), sid, (&data[off..noff] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let ws1 = writer_write(ws, wire);
                    if al_truthy(&(h2wstate_closed(ws1))) {
                        make_drainpassres(ws1, None)
                    } else {
                        let ws2 = h2wstate_with_conn_win(ws1, al_wrap((cwin - avail)));
                        let ws3 = h2wstate_with_swins(
                            ws2,
                            if al_truthy(&(fin)) {
                                map_del(swins, sid)
                            } else {
                                map_put(swins, sid, al_wrap((swin - avail)))
                            }
                        );
                        let kept1 = (if al_truthy(&(done)) { kept } else { cons(make_h2pendingdata(sid, data, noff, es), kept) });
                        drain_pending_pass((if al_truthy(&(fin)) { writer_notify(ws3, sid, 0) } else { ws3 }), tail(items), kept1, true)
                    }
                }
            }
        }
    }

    /// Repeatedly drain pending outbound DATA until all is sent or flow-control windows block.
    // local
    // !caps: (!io !actors)
    fn drain_pending_all(ws: H2WState) -> H2WState {
        if (al_truthy(&(h2wstate_closed(ws))) ||
            h2wstate_pending(ws).is_none() ||
            (h2wstate_conn_win(ws) <= 0)) {
            ws
        } else {
            let r = drain_pending_pass(ws, h2wstate_pending(ws), None, None);
            if al_truthy(&(drainpassres_progressed(r))) {
                drain_pending_all(drainpassres_ws(r))
            } else {
                drainpassres_ws(r)
            }
        }
    }

    /// Emit a pre-encoded HPACK block and body; small bodies with open flow-control windows write directly.
    // local
    // !caps: (!io !actors)
    fn writer_emit_block(ws: H2WState, sid: i64, hblock: String, body: String) -> H2WState {
        let blen = body.len();
        let ws1 = write_header_block(ws, sid, hblock, 0, (blen == 0), true);
        if al_truthy(&(h2wstate_closed(ws1))) {
            ws1
        } else if (blen == 0) {
            h2wstate_with_swins(writer_notify(ws1, sid, 0), map_del(h2wstate_swins(ws1), sid))
        } else {
            let sw = h2wstate_swins(ws1);
            let swin = (if sw.contains_key(sid) { sw.get(sid) } else { h2wstate_peer_init_win(ws1) });
            let cwin = h2wstate_conn_win(ws1);
            if (h2wstate_pending(ws1).is_none() &&
                (blen <= cwin) &&
                (blen <= swin) &&
                (blen <= h2wstate_max_frame(ws1))) {
                let ws2 = writer_write(ws1, acr_h2_encode_frame(0, 1, sid, body));
                if al_truthy(&(h2wstate_closed(ws2))) {
                    ws2
                } else {
                    writer_notify(h2wstate_with_swins(h2wstate_with_conn_win(ws2, al_wrap((cwin - blen))), map_del(sw, sid)), sid, 0)
                }
            } else {
                drain_pending_all(h2wstate_with_pending(
                    h2wstate_with_swins(ws1, (if sw.contains_key(sid) { sw } else { map_put(sw, sid, swin) })),
                    append(h2wstate_pending(ws1), vec![make_h2pendingdata(sid, body, 0, true)])
                ))
            }
        }
    }

    /// HPACK-encode and emit a header block for sid with optional body.
    // local
    // !caps: (!io !actors)
    fn writer_send_headers(ws: H2WState, sid: i64, pseudo: Vec<(String, String)>, headers: HashMap<String, String>, body: String) -> H2WState {
        let enc = acr_h2_hpack_encode(h2wstate_hpack(ws), append(pseudo, map_to_header_pairs(headers, map_keys(headers), None)), true);
        writer_emit_block(h2wstate_with_hpack(ws, tail(enc)), sid, head(enc), body)
    }

    /// Emit a response using the single-slot HPACK response cache via acr_h2_conn/resp-hpack-encode.
    // local
    // !caps: (!io !actors)
    fn writer_send_resp(ws: H2WState, sid: i64, st: i64, headers: HashMap<String, String>, body: String) -> H2WState {
        let res = resp_hpack_encode(h2wstate_hpack(ws), h2wstate_rcache(ws), st, headers);
        let ws1 = h2wstate_with_rcache(h2wstate_with_hpack(ws, al_at(res, 1)), al_at(res, 2));
        writer_emit_block(ws1, sid, al_at(res, 0), body)
    }

    /// HPACK-encode an interim 103 Early Hints HEADERS block (no END_STREAM) on a stream the writer still tracks.
    // local
    // !caps: (!io !actors)
    fn writer_send_info(ws: H2WState, sid: i64, headers: HashMap<String, String>) -> H2WState {
        if (al_truthy(&(h2wstate_closed(ws))) || (!h2wstate_swins(ws).contains_key(sid))) {
            ws
        } else {
            let enc = acr_h2_hpack_encode(h2wstate_hpack(ws), cons(cons(":status", "103"), map_to_header_pairs(headers, map_keys(headers), None)), true);
            write_header_block(h2wstate_with_hpack(ws, tail(enc)), sid, head(enc), 0, None, true)
        }
    }

    /// Apply a peer WINDOW_UPDATE: connection overflow is a GOAWAY, stream overflow resets only that
    /// stream (notifying the coordinator), and updates for streams the writer no longer tracks are ignored.
    // local
    // !caps: (!io !actors)
    fn writer_window_update(ws: H2WState, sid: i64, inc: i64) -> H2WState {
        let swins = h2wstate_swins(ws);
        if al_truthy(&(h2wstate_closed(ws))) {
            ws
        } else if (sid == 0) {
            let nw = al_wrap((h2wstate_conn_win(ws) + inc));
            if (nw > 2147483647) {
                writer_close(writer_write(ws, acr_h2_frame_goaway(0, 3, "connection window overflow")), 5000)
            } else {
                drain_pending_all(h2wstate_with_conn_win(ws, nw))
            }
        } else if (!swins.contains_key(sid)) {
            ws
        } else {
            let nw = al_wrap((swins.get(sid) + inc));
            if (nw > 2147483647) {
                writer_notify(writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, 3)), sid), sid, 1)
            } else {
                drain_pending_all(h2wstate_with_swins(ws, map_put(swins, sid, nw)))
            }
        }
    }

    /// Apply peer SETTINGS to the writer, failing closed with GOAWAY(FLOW_CONTROL_ERROR) when any
    /// INITIAL_WINDOW_SIZE entry (including intermediate duplicates) pushes a stream window above 2^31 - 1.
    // local
    // !caps: (!io !actors)
    fn writer_peer_settings(ws: H2WState, mf: i64, iw: i64, ht: i64, min_ht: i64, peak_iw: i64) -> H2WState {
        if al_truthy(&(h2wstate_closed(ws))) {
            ws
        } else {
            let old_iw = h2wstate_peer_init_win(ws);
            let sw0 = h2wstate_swins(ws);
            let ks = map_keys(sw0);
            let peak_ovf = if (peak_iw > iw) {
                if (peak_iw > old_iw) {
                    stream_wins_overflow_p(adjust_stream_wins(sw0, ks, al_wrap((peak_iw - old_iw))), ks)
                } else {
                    None
                }
            } else {
                None
            };
            let delta = al_wrap((iw - old_iw));
            let sw1 = (if (delta == 0) { sw0 } else { adjust_stream_wins(sw0, ks, delta) });
            let hp1 = acr_h2_hpack_set_proto_max(acr_h2_hpack_set_proto_max(h2wstate_hpack(ws), min_ht), ht);
            let ws1 = make_h2wstate(
                h2wstate_tr(ws),
                hp1,
                h2wstate_conn_win(ws),
                iw,
                mf,
                sw1,
                h2wstate_pending(ws),
                None,
                h2wstate_srv_owner(ws),
                h2wstate_cli_owner(ws),
                h2wstate_out(ws),
                None
            );
            if (al_truthy(&(peak_ovf)) || al_truthy(&(stream_wins_overflow_p(sw1, ks)))) {
                writer_close(writer_write(ws1, acr_h2_frame_goaway(0, 3, "initial window size overflow")), 5000)
            } else {
                drain_pending_all(ws1)
            }
        }
    }

    /// Dedicated per-connection writer actor owning HPACK encoder, wire writes, and send flow control;
    /// any write failure closes the transport exactly once so descriptors never leak. Frames from every
    /// command already queued are batched and flushed in one write once the mailbox is momentarily empty.
    // local
    // !caps: (!io !actors)
    fn h2_writer_loop(ws: H2WState) -> Symbol {
        let __xar_msg = recv_timeout((if al_truthy(&(outbuf_idle_p(h2wstate_out(ws)))) { 3600000 } else { 0 })); // recv-match
        match __xar_msg {
            None => {
                h2_writer_loop(writer_flush(ws, 15000))
            }
            Some(__xar_m) => {
                if false {
                    h2_writer_loop(writer_write(ws, wire))
                } else if false {
                    h2_writer_loop(writer_ctl_ack(writer_write(ws, wire)))
                } else if false {
                    if al_truthy(&(h2wstate_closed(ws))) {
                        h2_writer_loop(ws)
                    } else {
                        h2_writer_loop(h2wstate_with_swins(ws, map_put(h2wstate_swins(ws), sid, h2wstate_peer_init_win(ws))))
                    }
                } else if false {
                    if al_truthy(&(h2wstate_closed(ws))) {
                        h2_writer_loop(ws)
                    } else {
                        h2_writer_loop(writer_send_headers(ws, sid, if (method == "CONNECT") {
                            vec![cons(":method", method), cons(":authority", authority)]
                        } else {
                            vec![
                                cons(":method", method),
                                cons(":scheme", scheme),
                                cons(":authority", authority),
                                cons(":path", path)
                            ]
                        }, headers, body))
                    }
                } else if false {
                    h2_writer_loop(writer_send_info(ws, sid, headers))
                } else if false {
                    if (al_truthy(&(h2wstate_closed(ws))) || (!h2wstate_swins(ws).contains_key(sid))) {
                        h2_writer_loop(ws)
                    } else {
                        let st = (if ((status >= 200) && (status <= 599)) { status } else { 500 });
                        h2_writer_loop(writer_send_resp(ws, sid, st, headers, body))
                    }
                } else if false {
                    h2_writer_loop(writer_window_update(ws, sid, inc))
                } else if false {
                    h2_writer_loop(writer_peer_settings(ws, new_max_frame, new_init_win, new_hdr_tbl, min_ht, peak_iw))
                } else if false {
                    h2_writer_loop(writer_drop_stream(ws, sid))
                } else if false {
                    h2_writer_loop(writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, err_code)), sid))
                } else if false {
                    if h2wstate_swins(ws).contains_key(sid) {
                        h2_writer_loop(writer_drop_stream(writer_write(ws, acr_h2_frame_rst_stream(sid, err_code)), sid))
                    } else {
                        h2_writer_loop(ws)
                    }
                } else if false {
                    h2_writer_loop(writer_write(ws, acr_h2_frame_goaway(last_sid, err_code, debug)))
                } else if false {
                    let ok = writer_flush_and_close(writer_write(ws, acr_h2_frame_goaway(last_sid, err_code, debug)), 3000);
                    writer_ack_close(reply_to, ok);
                    sym("closed")
                } else if false {
                    writer_close(ws, 3000);
                    writer_ack(reply_to);
                    sym("stopped")
                } else {
                    None
                }
            }
        }
    }

    /// Read one full validated RFC 9113 frame from tr + buf[off..) into a ReadFrameRes record in O(wire) time.
    // local
    // !caps: (!io !actors)
    fn read_frame_from_transport(tr: H2Transport, buf: String, off: i64, max_frame: i64) -> Readframeres {
        let __xar_m = transport_read_exact(tr, buf, off, 9, -1);
        if false {
            make_readframeres(sym("eof"), None, 0, "", "", 0)
        } else if false {
            let plen = hp::read_u24_be(hdr9, 0);
            let ftype = al_at(hdr9, 3);
            let flags = al_at(hdr9, 4);
            let sid = hp::read_u31_be(hdr9, 5);
            if (plen > max_frame) {
                make_readframeres(sym("err"), None, 6, "frame exceeds SETTINGS_MAX_FRAME_SIZE", "", 0)
            } else {
                let __xar_m_2 = transport_read_exact(tr, buf1, off1, plen, -1);
                if false {
                    make_readframeres(sym("eof"), None, 0, "", "", 0)
                } else if false {
                    let frame = make_h2frame(ftype, flags, sid, payload);
                    let __xar_t18_tmp933 = hp::validate_h2_frame(frame);
                    if (__xar_t18_tmp933).is_none() {
                        make_readframeres(sym("ok"), frame, 0, "", buf2, off2)
                    } else {
                        let verr = __xar_t18_tmp933;
                        make_readframeres(sym("err"), None, head(verr), tail(verr), "", 0)
                    }
                } else {
                    None
                }
            }
        } else {
            None
        }
    }

    /// Reader actor for a client connection: pushes decoded frames to the client coordinator, never more
    /// than acr-h2-reader-window ahead of it.
    // local
    // !caps: (!io !actors)
    fn h2_cli_reader_loop(tr: H2Transport, buf: String, off: i64, max_frame: i64, coord: Pid<H2ClientCmd>, credits: i64) -> Symbol {
        let cr = reader_await_credit(credits);
        if (cr < 0) {
            sym("stopped")
        } else {
            let r = read_frame_from_transport(tr, buf, off, max_frame);
            let tag = readframeres_tag(r);
            let mframe = readframeres_frame(r);
            if (al_eq(tag, sym("ok")) && (!mframe.is_none())) {
                send(coord, acr_h2::H2ClientCmd::H2CliInFrame(mframe));
                h2_cli_reader_loop(tr, readframeres_rest(r), readframeres_off(r), max_frame, coord, al_wrap((cr - 1)))
            } else if al_eq(tag, sym("err")) {
                send(coord, acr_h2::H2ClientCmd::H2CliInErr(readframeres_err_code(r), readframeres_err_detail(r)));
                sym("err")
            } else {
                send(coord, acr_h2::H2ClientCmd::H2CliInEof);
                sym("eof")
            }
        }
    }

    /// Reader actor for a server connection: pushes decoded frames to the server coordinator, never more
    /// than acr-h2-reader-window ahead of it.
    // local
    // !caps: (!io !actors)
    fn h2_srv_reader_loop(tr: H2Transport, buf: String, off: i64, max_frame: i64, coord: Pid<H2srvcoordmsg>, credits: i64) -> Symbol {
        let cr = reader_await_credit(credits);
        if (cr < 0) {
            sym("stopped")
        } else {
            let r = read_frame_from_transport(tr, buf, off, max_frame);
            let tag = readframeres_tag(r);
            let mframe = readframeres_frame(r);
            if (al_eq(tag, sym("ok")) && (!mframe.is_none())) {
                send(coord, h2srvinframe(mframe));
                h2_srv_reader_loop(tr, readframeres_rest(r), readframeres_off(r), max_frame, coord, al_wrap((cr - 1)))
            } else if al_eq(tag, sym("err")) {
                send(coord, h2srvinerr(readframeres_err_code(r), readframeres_err_detail(r)));
                sym("err")
            } else {
                send(coord, h2srvineof());
                sym("eof")
            }
        }
    }

    /// Run one request on a pooled worker. Notify the coordinator before queueing the response on the writer so
    /// H2SrvWorkerDone is in the coordinator's FIFO mailbox before the peer can observe the response and send a
    /// follow-up request (the stream's open bit still holds its slot until the writer finishes); a large body asks
    /// to retire the worker (srv-small-job-p).
    // local
    // !caps: (!io !actors !e)
    fn srv_worker_run(handler: impl Fn(H2ReqMap) -> H2RespMap, writer: Pid<H2writercmd>, coord: Pid<H2srvcoordmsg>, sid: i64, req: H2ReqMap) -> bool {
        let __xar_t18_tmp933 = handler(req);
        if (mapp(__xar_t18_tmp933) &&
            ((__xar_t18_tmp933).contains_key(&(sym(":status")))) &&
            ((__xar_t18_tmp933).contains_key(&(sym(":headers")))) &&
            ((__xar_t18_tmp933).contains_key(&(sym(":body"))))) {
            let status = ((__xar_t18_tmp933).get(&(sym(":status"))).cloned()).expect("record key present");
            let hdrs = ((__xar_t18_tmp933).get(&(sym(":headers"))).cloned()).expect("record key present");
            let body = ((__xar_t18_tmp933).get(&(sym(":body"))).cloned()).expect("record key present");
            send(coord, h2srvworkerdone(sid, self_(), srv_small_job_p(acr_h2_req_body(req), body)));
            srv_send_resp(writer, sid, status, hdrs, body);
            true
        } else {
            panic!("{}", "Match failure");
        }
    }

    /// Pooled handler worker of one connection (like an HTTP/1.1 keep-alive connection actor), one stream at a time;
    /// only clean completions of unreset streams are reused. It exits on a stop, a missing verdict, coordinator exit,
    /// or a minute idle (asking first, so a job already sent is still served); stray messages are dropped while idle.
    // local
    // !caps: (!io !actors !e)
    fn h2_srv_worker_loop(handler: impl Fn(H2ReqMap) -> H2RespMap, writer: Pid<H2writercmd>, coord: Pid<H2srvcoordmsg>, retiring: bool) -> Symbol {
        let __xar_msg = recv_timeout((if al_truthy(&(retiring)) { 5000 } else { 60000 })); // recv-match
        match __xar_msg {
            None => {
                if al_truthy(&(retiring)) {
                    sym("retired")
                } else {
                    send(coord, h2srvworkeridleexit(self_()));
                    h2_srv_worker_loop(handler, writer, coord, true)
                }
            }
            Some(__xar_m) => {
                if false {
                    srv_worker_run(handler, writer, coord, sid, make_req_map(method, path, scheme, authority, headers, trailers, body));
                    if al_truthy(&(srv_worker_verdict(coord, al_wrap((sys_time_ns() + 10000000000)), 10000))) {
                        h2_srv_worker_loop(handler, writer, coord, None)
                    } else {
                        sym("stopped")
                    }
                } else if false {
                    sym("stopped")
                } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == coord))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    sym("orphaned")
                } else {
                    h2_srv_worker_loop(handler, writer, coord, retiring)
                }
            }
        }
    }

    /// Spawn a pooled worker, each side monitoring the other; the handler closure is copied once per worker
    /// rather than once per stream.
    // local
    // !caps: (!io !actors !e)
    fn spawn_srv_worker(handler: impl Fn(H2ReqMap) -> H2RespMap, writer: Pid<H2writercmd>) -> Pid<H2workermsg> {
        let coord = self_();
        let w: Pid<H2workermsg> = spawn(
            (|| {
                monitor(coord);
                h2_srv_worker_loop(handler, writer, coord, None)
            }),
            None
        );
        monitor(w);
        w
    }

    /// Dispatch a complete request on sid to an idle pooled worker (spawning one only when none is idle) and
    /// mark the handler live.
    // local
    // !caps: (!io !actors !e)
    fn srv_dispatch(ss: H2srvstate, sid: i64, method: String, path: String, scheme: String, authority: String, headers: HashMap<String, String>, trailers: HashMap<String, String>, body: String, handler: impl Fn(H2ReqMap) -> H2RespMap) -> H2srvstate {
        let w = {
            let __xar_t18_tmp933 = srv_worker_take(ss);
            if (__xar_t18_tmp933).is_none() {
                spawn_srv_worker(handler, h2srvstate_writer(ss))
            } else {
                let pooled = __xar_t18_tmp933;
                pooled
            }
        };
        send(w, h2wkrun(sid, method, path, scheme, authority, headers, trailers, body));
        h2srvstate_with_active(
            srv_drop_stream(srv_worker_assign(ss, w, sid), sid),
            active_set(h2srvstate_active(ss), sid, 2)
        )
    }

    /// Open a new client stream: refuse past max-streams (counting reset streams whose handlers still
    /// run), reject malformed headers, and dispatch at once when the request carries no body.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_new_stream(ss: H2srvstate, sid: i64, pairs: Vec<(String, String)>, es: bool, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let ss_2 = srv_await_slot(ss, 100);
        let ph = parse_header_block(pairs, 0);
        let writer = h2srvstate_writer(ss_2);
        if (h2srvstate_active(ss_2).len() >= h2srvstate_max_streams(ss_2)) {
            srv_reset_stream_checked(ss_2, sid, 7)
        } else if (!(h2parsedheaders_err(ph) == "")) {
            srv_reset_stream_checked(ss_2, sid, 1)
        } else if (h2parsedheaders_clen(ph) > h2srvstate_max_body(ss_2)) {
            srv_reset_stream_checked(ss_2, sid, 8)
        } else {
            send(writer, h2wopenstream(sid));
            let ss1 = h2srvstate_with_active(ss_2, active_set(h2srvstate_active(ss_2), sid, 1));
            if (al_truthy(&(es)) && (h2parsedheaders_clen(ph) > 0)) {
                srv_reset_stream_checked(ss1, sid, 1)
            } else if al_truthy(&(es)) {
                srv_dispatch(ss1, sid, h2parsedheaders_method(ph), h2parsedheaders_path(ph), h2parsedheaders_scheme(ph), h2parsedheaders_authority(ph), h2parsedheaders_headers(ph), HashMap::new(), "", handler)
            } else {
                h2srvstate_with_streams(
                    ss1,
                    map_put(h2srvstate_streams(ss1), sid, make_h2srvstream(
                        h2parsedheaders_method(ph),
                        h2parsedheaders_path(ph),
                        h2parsedheaders_scheme(ph),
                        h2parsedheaders_authority(ph),
                        h2parsedheaders_headers(ph),
                        None,
                        0,
                        h2parsedheaders_clen(ph),
                        65535,
                        0
                    ))
                )
            }
        }
    }

    /// Handle trailing HEADERS on an open server stream: it must carry END_STREAM, hold no
    /// pseudo-headers, and satisfy content-length; trailers are delivered apart from the headers.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_trailers(ss: H2srvstate, sid: i64, pairs: Vec<(String, String)>, es: bool, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let st = h2srvstate_streams(ss).get(sid);
        let ph = parse_header_block(pairs, 2);
        if ((!al_truthy(&(es))) || (!(h2parsedheaders_err(ph) == ""))) {
            srv_reset_stream_checked(ss, sid, 1)
        } else if ((h2srvstream_clen(st) >= 0) && (!(h2srvstream_clen(st) == h2srvstream_recv_bytes(st)))) {
            srv_reset_stream_checked(ss, sid, 1)
        } else {
            srv_dispatch(ss, sid, h2srvstream_method(st), h2srvstream_path(st), h2srvstream_scheme(st), h2srvstream_authority(st), h2srvstream_headers(st), h2parsedheaders_headers(ph), bytes_concat(reverse(h2srvstream_body_chunks(st))), handler)
        }
    }

    /// Decode a complete server header block (keeping HPACK state in sync even for refused streams).
    // local
    // !caps: (!io !actors !e)
    fn srv_finish_headers(ss: H2srvstate, sid: i64, hblock: String, es: bool, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let __xar_m = hp::hpack_decode_block(h2srvstate_hpack(ss), hblock);
        if false {
            srv_goaway(ss, 9, detail)
        } else if false {
            let ss1 = h2srvstate_with_hpack(ss, hpack1);
            if h2srvstate_streams(ss1).contains_key(sid) {
                srv_on_trailers(ss1, sid, pairs, es, handler)
            } else {
                srv_on_new_stream(ss1, sid, pairs, es, handler)
            }
        } else {
            None
        }
    }

    /// Handle a CONTINUATION frame while a header block is open on cont-sid.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_continuation(ss: H2srvstate, frame: H2Frame, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let cont_sid = h2srvstate_cont_sid(ss);
        if ((!(h2frame_ftype(frame) == 9)) || (!(h2frame_stream_id(frame) == cont_sid))) {
            srv_goaway(ss, 1, "expected CONTINUATION frame")
        } else {
            let chunks1 = cons(h2frame_payload(frame), h2srvstate_cont_chunks(ss));
            let eh = (!((h2frame_flags(frame) & 4) == 0));
            if al_truthy(&(header_block_too_big(chunks1))) {
                srv_goaway(ss, 11, "header block too large")
            } else if (!al_truthy(&(eh))) {
                h2srvstate_with_cont_chunks(ss, chunks1)
            } else {
                srv_finish_headers(srv_clear_cont(ss), cont_sid, bytes_concat(reverse(chunks1)), h2srvstate_cont_es(ss), handler)
            }
        }
    }

    /// Handle a HEADERS frame: open a new stream (odd, increasing ID) or deliver trailers.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_headers(ss: H2srvstate, frame: H2Frame, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let sid = h2frame_stream_id(frame);
        let flags = h2frame_flags(frame);
        if ((!h2srvstate_streams(ss).contains_key(sid)) &&
            (((sid & 1) == 0) || (sid <= h2srvstate_last_sid(ss)))) {
            srv_goaway(ss, 1, "invalid client stream ID")
        } else {
            let frag = hp::strip_headers_envelope(flags, h2frame_payload(frame));
            let es = (!((flags & 1) == 0));
            let eh = (!((flags & 4) == 0));
            let is_new = (!h2srvstate_streams(ss).contains_key(sid));
            let ss0 = (if al_truthy(&(is_new)) { srv_note_open(ss) } else { ss });
            let ss1 = h2srvstate_with_last_sid(ss0, hp::fx_max(sid, h2srvstate_last_sid(ss0)));
            if (!al_truthy(&(eh))) {
                h2srvstate_with_cont_es(
                    h2srvstate_with_cont_chunks(h2srvstate_with_cont_sid(ss1, sid), vec![frag]),
                    es
                )
            } else {
                srv_finish_headers(ss1, sid, frag, es, handler)
            }
        }
    }

    /// Handle a DATA frame: connection flow control, idle/closed checks, stream window, max-body,
    /// content-length enforcement, the per-connection buffered-body budget, and dispatch on END_STREAM.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_data(ss: H2srvstate, frame: H2Frame, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let sid = h2frame_stream_id(frame);
        let flags = h2frame_flags(frame);
        let payload = h2frame_payload(frame);
        let flen = payload.len();
        let writer = h2srvstate_writer(ss);
        let conn_win = h2srvstate_conn_win(ss);
        if (flen > conn_win) {
            srv_goaway(ss, 3, "connection receive window exceeded")
        } else {
            let cwin1 = al_wrap((conn_win - flen));
            let ccons1 = al_wrap((h2srvstate_conn_consumed(ss) + flen));
            let upd_c = (ccons1 >= 16384);
            let ss1 = h2srvstate_with_conn_consumed(
                h2srvstate_with_conn_win(ss, (if al_truthy(&(upd_c)) { al_wrap((cwin1 + ccons1)) } else { cwin1 })),
                (if al_truthy(&(upd_c)) { 0 } else { ccons1 })
            );
            if al_truthy(&(upd_c)) {
                send(writer, h2wsendraw(acr_h2_frame_window_update(0, ccons1)));
            }
            if al_truthy(&(srv_idle_p(ss1, sid))) {
                srv_goaway(ss1, 1, "DATA on idle stream")
            } else if (!h2srvstate_streams(ss1).contains_key(sid)) {
                srv_reset_stream_checked(ss1, sid, 5)
            } else {
                let st = h2srvstate_streams(ss1).get(sid);
                let data = hp::strip_data_padding(flags, payload);
                let dlen = data.len();
                let nbytes = al_wrap((h2srvstream_recv_bytes(st) + dlen));
                let nbuffered = al_wrap((h2srvstate_buffered(ss1) + dlen));
                let clen = h2srvstream_clen(st);
                let es = (!((flags & 1) == 0));
                let chunks1 = if (dlen == 0) {
                    h2srvstream_body_chunks(st)
                } else {
                    cons(data, h2srvstream_body_chunks(st))
                };
                if (flen > h2srvstream_recv_win(st)) {
                    srv_reset_stream_checked(ss1, sid, 3)
                } else if (nbytes > h2srvstate_max_body(ss1)) {
                    srv_reset_stream_checked(ss1, sid, 8)
                } else if ((clen >= 0) && (nbytes > clen)) {
                    srv_reset_stream_checked(ss1, sid, 1)
                } else if (al_truthy(&(es)) && (clen >= 0) && (!(nbytes == clen))) {
                    srv_reset_stream_checked(ss1, sid, 1)
                } else if al_truthy(&(es)) {
                    srv_dispatch(ss1, sid, h2srvstream_method(st), h2srvstream_path(st), h2srvstream_scheme(st), h2srvstream_authority(st), h2srvstream_headers(st), HashMap::new(), bytes_concat(reverse(chunks1)), handler)
                } else if (nbuffered > h2srvstate_buf_max(ss1)) {
                    srv_reset_stream_checked(ss1, sid, 11)
                } else {
                    let swin1 = al_wrap((h2srvstream_recv_win(st) - flen));
                    let scons1 = al_wrap((h2srvstream_recv_consumed(st) + flen));
                    let upd_s = (scons1 >= 16384);
                    let st1 = make_h2srvstream(
                        h2srvstream_method(st),
                        h2srvstream_path(st),
                        h2srvstream_scheme(st),
                        h2srvstream_authority(st),
                        h2srvstream_headers(st),
                        chunks1,
                        nbytes,
                        clen,
                        (if al_truthy(&(upd_s)) { al_wrap((swin1 + scons1)) } else { swin1 }),
                        (if al_truthy(&(upd_s)) { 0 } else { scons1 })
                    );
                    if al_truthy(&(upd_s)) {
                        send(writer, h2wsendraw(acr_h2_frame_window_update(sid, scons1)));
                    }
                    h2srvstate_with_buffered(
                        h2srvstate_with_streams(ss1, map_put(h2srvstate_streams(ss1), sid, st1)),
                        nbuffered
                    )
                }
            }
        }
    }

    /// Dispatch one validated incoming frame on a server connection; nil ends the connection.
    // local
    // !caps: (!io !actors !e)
    fn srv_on_frame(ss: H2srvstate, frame: H2Frame, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2srvstate> {
        let ftype = h2frame_ftype(frame);
        let flags = h2frame_flags(frame);
        let sid = h2frame_stream_id(frame);
        let payload = h2frame_payload(frame);
        let writer = h2srvstate_writer(ss);
        if (h2srvstate_cont_sid(ss) > 0) {
            srv_on_continuation(ss, frame, handler)
        } else if ((!al_truthy(&(h2srvstate_got_settings(ss)))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
            srv_goaway(ss, 1, "first frame must be SETTINGS")
        } else if (ftype == 9) {
            srv_goaway(ss, 1, "unexpected CONTINUATION frame")
        } else if (ftype == 4) {
            if (!((flags & 1) == 0)) {
                ss
            } else {
                srv_on_settings(ss, payload)
            }
        } else if (ftype == 6) {
            if ((flags & 1) == 0) {
                srv_send_ctl(ss, acr_h2_frame_ping(payload, true))
            } else {
                ss
            }
        } else if (ftype == 8) {
            if (sid == 0) {
                send(writer, h2wwindowupdate(0, hp::read_u31_be(payload, 0)));
                ss
            } else if al_truthy(&(srv_idle_p(ss, sid))) {
                srv_goaway(ss, 1, "WINDOW_UPDATE on idle stream")
            } else if h2srvstate_active(ss).contains_key(sid) {
                send(writer, h2wwindowupdate(sid, hp::read_u31_be(payload, 0)));
                ss
            } else {
                ss
            }
        } else if (ftype == 3) {
            if al_truthy(&(srv_idle_p(ss, sid))) {
                srv_goaway(ss, 1, "RST_STREAM on idle stream")
            } else {
                srv_on_rst(ss, sid)
            }
        } else if (ftype == 7) {
            send(writer, h2wstop(None));
            srv_wake_reader(ss);
            None
        } else if (ftype == 5) {
            srv_goaway(ss, 1, "PUSH_PROMISE from client")
        } else if (ftype == 1) {
            srv_on_headers(ss, frame, handler)
        } else if (ftype == 0) {
            srv_on_data(ss, frame, handler)
        } else {
            ss
        }
    }

    /// Confirm GOAWAY wire-buffer flush and transport close within 3.5 s; on stall kill writer & close transport.
    // local
    // !caps: (!io !actors)
    fn srv_stop_conn_close(ss: H2srvstate, tr: H2Transport) -> Symbol {
        let dl = al_wrap((net::acr_monotonic_ns() + 3500000000));
        let w = h2srvstate_writer(ss);
        let rep: Pid<H2writerack> = self_();
        monitor(w);
        send(w, h2wgoawayandclose(h2srvstate_last_sid(ss), 0, "server stopping", rep));
        let ok = {
            let __xar_msg = recv_timeout(3500); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (false && (from == w)) {
                        res
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == w))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        };
        srv_wake_reader(ss);
        srv_stop_workers(ss);
        if al_truthy(&(ok)) {
            sym("stopped")
        } else {
            let rem = al_wrap(al_div(al_wrap((dl - net::acr_monotonic_ns())), 1000000));
            sup::unlink(w);
            sup::exit_actor(w, sym("kill"));
            if (!(al_truthy(&(transport_close(tr, rem))))) {
                match tr {
                    acr_h2::H2Transport::H2ActorTransport(rd, wr) => {
                        sup::exit_actor(wr, sym("kill"));
                        sup::exit_actor(rd, sym("kill"));
                        None;
                    }
                    _ => {
                        None;
                    }
                }
            }
            sym("timeout")
        }
    }

    /// Server connection coordinator loop: processes frames and lifecycle events without blocking on handlers.
    // local
    // !caps: (!io !actors !e)
    fn h2_srv_coord_loop(ss: H2srvstate, tr: H2Transport, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if false {
            srv_stop_conn_close(ss, tr)
        } else if false {
            send(h2srvstate_writer(ss), h2wstop(None));
            srv_wake_reader(ss);
            srv_stop_workers(ss);
            sym("eof")
        } else if false {
            send(h2srvstate_writer(ss), h2wgoawayandclose(h2srvstate_last_sid(ss), code, detail, None));
            srv_wake_reader(ss);
            srv_stop_workers(ss);
            sym("proto-err")
        } else if false {
            let __xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_ev(ss, sid, kind));
            if (__xar_t18_tmp933).is_none() {
                srv_stop_workers(ss);
                sym("closed")
            } else {
                let r = __xar_t18_tmp933;
                h2_srv_coord_loop(r, tr, handler)
            }
        } else if false {
            let __xar_t18_tmp933 = srv_check_writer_flood(srv_apply_writer_evs(ss, evs));
            if (__xar_t18_tmp933).is_none() {
                srv_stop_workers(ss);
                sym("closed")
            } else {
                let r = __xar_t18_tmp933;
                h2_srv_coord_loop(r, tr, handler)
            }
        } else if false {
            h2_srv_coord_loop(h2srvstate_with_ctl_pending(ss, hp::fx_max(0, al_wrap((h2srvstate_ctl_pending(ss) - 1)))), tr, handler)
        } else if false {
            h2_srv_coord_loop(srv_worker_done(ss, sid, w, reuse), tr, handler)
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| h2srvstate_workers(ss).contains_key(p))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            h2_srv_coord_loop(srv_worker_down(ss, p), tr, handler)
        } else if false {
            h2_srv_coord_loop(srv_worker_idle_exit(ss, w), tr, handler)
        } else if false {
            let __xar_t18_tmp933 = srv_on_frame(ss, frame, handler);
            if (__xar_t18_tmp933).is_none() {
                srv_stop_workers(ss);
                sym("closed")
            } else {
                let r = __xar_t18_tmp933;
                h2_srv_coord_loop(srv_grant_credit(r), tr, handler)
            }
        } else {
            None
        }
    }

    /// Run the HTTP/2 server protocol over a connected transport with explicit receive body and
    /// concurrent-stream bounds (advertised as SETTINGS_MAX_CONCURRENT_STREAMS).
    // !caps: (!io !actors !e)
    pub fn acr_h2_serve_transport_opts(tr: H2Transport, handler: impl Fn(H2ReqMap) -> H2RespMap, max_body: i64, max_streams: i64) -> Symbol {
        let __xar_m = transport_read_exact(tr, "", 0, 24, 10000);
        if false {
            transport_close(tr, 5000);
            sym("bad-preface")
        } else if false {
            if (!(pref == acr_h2_preface())) {
                transport_close(tr, 5000);
                sym("bad-preface")
            } else {
                let init_settings = acr_h2_frame_settings(vec![cons(3, max_streams), cons(4, 65535), cons(5, 16384), cons(6, acr_h2_max_header_list())]);
                let ok_w = transport_write_all(tr, init_settings, 10000);
                if (!al_truthy(&(ok_w))) {
                    transport_close(tr, 5000);
                    sym("write-err")
                } else {
                    let coord = self_();
                    let writer = spawn(
                        (|| {
                            h2_writer_loop(make_h2wstate(
                                tr,
                                acr_h2_hpack_new(4096),
                                65535,
                                65535,
                                16384,
                                HashMap::new(),
                                None,
                                None,
                                coord,
                                None,
                                outbuf_new(),
                                None
                            ))
                        }),
                        None
                    );
                    let _lw = sup::link(writer);
                    let reader: Pid<H2readermsg> = spawn(
                        (|| {
                            let __xar_msg = recv(); // recv-match
                            if false {
                                transport_watch(tr);
                                h2_srv_reader_loop(tr, rest, roff, 16384, coord, n)
                            } else if false {
                                sym("stopped")
                            } else {
                                None
                            }
                        }),
                        None
                    );
                    let _lr = sup::link(reader);
                    let _sr = send(reader, h2rdcredit(acr_h2_reader_window()));
                    h2_srv_coord_loop(make_h2srvstate(
                        writer,
                        reader,
                        acr_h2_hpack_new(4096),
                        HashMap::new(),
                        HashMap::new(),
                        0,
                        None,
                        None,
                        65535,
                        0,
                        0,
                        65535,
                        16384,
                        4096,
                        None,
                        max_body,
                        max_streams,
                        0,
                        hp::fx_max(acr_h2_max_conn_buffer(), max_body),
                        0,
                        0,
                        0,
                        HashMap::new(),
                        None,
                        HashMap::new(),
                        0,
                        0
                    ), tr, handler)
                }
            }
        } else {
            None
        }
    }

    /// Run the HTTP/2 server protocol over an already-connected pluggable H2Transport (h2c or TLS ALPN h2).
    // !caps: (!io !actors !e)
    pub fn acr_h2_serve_transport(tr: H2Transport, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Symbol {
        acr_h2_serve_transport_opts(tr, handler, acr_h2_default_max_body(), 128)
    }

    /// Server manager actor tracking accepted connections; on stop it drains the accepter before
    /// closing the listener so no accepted descriptor is ever orphaned.
    // local
    // !caps: (!io !actors !e)
    fn h2_srv_mgr_loop(handler: impl Fn(H2ReqMap) -> H2RespMap, lfd: i64, max_body: i64, max_streams: i64, acc: Pid<H2acceptmsg>, conns: HashMap<Pid<H2srvcoordmsg>, bool>) -> Symbol {
        let mself = self_();
        let __xar_msg = recv(); // recv-match
        if false {
            let cpid = spawn(
                (|| {
                    acr_h2_serve_transport_opts(acr_h2_tcp_transport(cfd), handler, max_body, max_streams);
                    send(mself, h2mgrconndone(self_()));
                    sym("done")
                }),
                None
            );
            h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, map_put(conns, cpid, true))
        } else if false {
            h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, map_del(conns, cpid))
        } else if false {
            h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, conns)
        } else if false {
            send(acc, h2acceptstop());
            h2_srv_mgr_drain();
            net::acr_tcp_close(lfd);
            stop_all_srv_conns(map_keys(conns));
            send(reply_to, h2mgrstopped(mself));
            sym("stopped")
        } else {
            None
        }
    }

    /// Start a multiplexed HTTP/2 (h2c) server with explicit max request body and max concurrent streams.
    // !caps: (!io !actors !e)
    pub fn acr_h2_start_opts(port: i64, handler: impl Fn(H2ReqMap) -> H2RespMap, max_body: i64, max_streams: i64) -> Option<H2Server> {
        let __xar_t18_tmp933 = net::acr_tcp_listen_opt(port);
        if (__xar_t18_tmp933).is_none() {
            None
        } else {
            let lp = __xar_t18_tmp933;
            let lfd = head(lp);
            let bport = tail(lp);
            let mgr = spawn(
                (|| {
                    let mself = self_();
                    let acc = spawn(
                        (|| {
                            h2_accept_loop(lfd, mself)
                        }),
                        None
                    );
                    h2_srv_mgr_loop(handler, lfd, max_body, max_streams, acc, HashMap::new())
                }),
                None
            );
            make_h2server(lfd, bport, mgr)
        }
    }

    /// Start a multiplexed HTTP/2 (h2c) server on port (0 for ephemeral) with handler and default bounds.
    // !caps: (!io !actors !e)
    pub fn acr_h2_start(port: i64, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2Server> {
        acr_h2_start_opts(port, handler, acr_h2_default_max_body(), 128)
    }

    /// Alias for acr-h2-start matching acr_http/acr_ws naming conventions.
    // !caps: (!io !actors !e)
    pub fn acr_h2_serve(port: i64, handler: impl Fn(H2ReqMap) -> H2RespMap) -> Option<H2Server> {
        acr_h2_start(port, handler)
    }

    /// Return the bound TCP port of a running H2Server.
    pub fn acr_h2_port(srv: H2Server) -> i64 {
        h2server_port(srv)
    }

    /// Stop a running H2Server: the manager stops the accepter, closes late descriptors and the
    /// listener, and notifies active connections before confirming.
    // !caps: (!io !actors)
    pub fn acr_h2_stop(srv: H2Server) -> bool {
        let me = self_();
        let mgr = h2server_mgr(srv);
        send(mgr, h2mgrstop(me));
        let __xar_msg = recv_timeout(10000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                if (false && (from == mgr)) {
                    true
                } else {
                    None
                }
            }
        }
    }

    /// Fail all pending client streams with res.
    // local
    // !caps: !actors
    fn fail_all_cli_streams(streams: HashMap<i64, H2CliStream>, ks: Vec<i64>, cself: Pid<H2ClientCmd>, res: H2Result) -> bool {
        if ks.is_none() {
            true
        } else {
            let sid = head(ks);
            let st = streams.get(sid);
            send(h2clistream_reply_to(st), acr_h2::H2ClientReply::H2StreamDone(cself, sid, res));
            fail_all_cli_streams(streams, tail(ks), cself, res)
        }
    }

    /// Fail all queued (never sent) client requests with res.
    // local
    // !caps: !actors
    fn fail_cli_queue(q: Vec<H2CliQueued>, cself: Pid<H2ClientCmd>, res: H2Result) -> bool {
        if q.is_none() {
            true
        } else {
            let item = head(q);
            send(
                h2cliqueued_reply_to(item),
                acr_h2::H2ClientReply::H2StreamDone(cself, h2cliqueued_sid(item), res)
            );
            fail_cli_queue(tail(q), cself, res)
        }
    }

    /// Fail every live PING waiter with a nil answer.
    // local
    // !caps: !actors
    fn fail_all_ping_waiters(waiters: HashMap<String, H2PingWait>, ks: Vec<String>, cself: Pid<H2ClientCmd>) -> bool {
        if ks.is_none() {
            true
        } else {
            let w = waiters.get(head(ks));
            {
                let __xar_t18_tmp933 = h2pingwait_reply_to(w);
                if (__xar_t18_tmp933).is_none() {
                    None;
                } else {
                    let rt = __xar_t18_tmp933;
                    send(rt, acr_h2::H2ClientReply::H2PingAns(cself, h2pingwait_token(w), None));
                }
            }
            fail_all_ping_waiters(waiters, tail(ks), cself)
        }
    }

    /// Fail every stream, queued request, and PING waiter of a client connection.
    // local
    // !caps: !actors
    fn cli_fail_everything(cs: H2CliState, res: H2Result) -> bool {
        let cself = self_();
        let streams = h2clistate_streams(cs);
        let pings = h2clistate_pings(cs);
        fail_all_cli_streams(streams, map_keys(streams), cself, res);
        fail_cli_queue(h2clistate_queue(cs), cself, res);
        fail_all_ping_waiters(pings, map_keys(pings), cself)
    }

    /// Tell this connection's reader to exit, so a reader parked on credit never outlives its
    /// coordinator. Harmless when the reader already exited: a send to a dead actor is dropped.
    // local
    // !caps: !actors
    fn cli_wake_reader(cs: H2CliState) -> bool {
        send(h2clistate_reader(cs), h2rdstop());
        true
    }

    /// Send a connection error GOAWAY, fail everything, and end the coordinator (nil result).
    // local
    // !caps: !actors
    fn cli_fatal(cs: H2CliState, code: i64, detail: String) -> Option<H2CliState> {
        send(h2clistate_writer(cs), h2wgoawayandclose(0, code, detail, None));
        cli_wake_reader(cs);
        cli_fail_everything(cs, acr_h2::H2Result::H2Err(detail));
        None
    }

    /// Hand one control reply (PING ACK / SETTINGS ACK) to the writer under bounded credit; past
    /// acr-h2-max-pending-ctl unflushed replies or acr-h2-max-ctl-frames control frames from this server,
    /// answer GOAWAY ENHANCE_YOUR_CALM (0x0b) and end the connection rather than queueing without bound.
    // local
    // !caps: !actors
    fn cli_ctl_reserve(cs: H2CliState) -> Option<H2CliState> {
        let nrecv = al_wrap((h2clistate_ctl_recv(cs) + 1));
        if ((h2clistate_ctl_pending(cs) >= acr_h2_max_pending_ctl()) || (nrecv > acr_h2_max_ctl_frames())) {
            cli_fatal(cs, 11, "control frame flood")
        } else {
            h2clistate_with_ctl_recv(
                h2clistate_with_ctl_pending(cs, al_wrap((h2clistate_ctl_pending(cs) + 1))),
                nrecv
            )
        }
    }

    /// Queue one reserved control reply for the writer.
    // local
    // !caps: !actors
    fn cli_ctl_emit(cs: H2CliState, wire: String) -> H2CliState {
        send(h2clistate_writer(cs), h2wsendctl(wire));
        cs
    }

    /// Reserve credit for one control reply and queue it.
    // local
    // !caps: !actors
    fn cli_send_ctl(cs: H2CliState, wire: String) -> Option<H2CliState> {
        let __xar_t18_tmp933 = cli_ctl_reserve(cs);
        if (__xar_t18_tmp933).is_none() {
            None
        } else {
            let res = __xar_t18_tmp933;
            cli_ctl_emit(res, wire)
        }
    }

    /// Count one consumed frame and refill the reader's credit window in batches.
    // local
    // !caps: !actors
    fn cli_grant_credit(cs: H2CliState) -> H2CliState {
        let n = al_wrap((h2clistate_rd_consumed(cs) + 1));
        if (n < reader_refill()) {
            h2clistate_with_rd_consumed(cs, n)
        } else {
            send(h2clistate_reader(cs), h2rdcredit(n));
            h2clistate_with_rd_consumed(cs, 0)
        }
    }

    /// Send queued requests while the peer's MAX_CONCURRENT_STREAMS allows more open streams.
    // local
    // !caps: !actors
    fn cli_dispatch(cs: H2CliState) -> H2CliState {
        let q = h2clistate_queue(cs);
        let streams = h2clistate_streams(cs);
        if (q.is_none() ||
            al_truthy(&(h2clistate_goaway_recvd(cs))) ||
            (streams.len() >= h2clistate_peer_max_streams(cs))) {
            cs
        } else {
            let item = head(q);
            let sid = h2cliqueued_sid(item);
            let st = make_h2clistream(
                h2cliqueued_reply_to(item),
                h2cliqueued_method(item),
                0,
                HashMap::new(),
                None,
                0,
                -1,
                65535,
                0,
                None,
                0
            );
            send(
                h2clistate_writer(cs),
                h2wsendreq(
                    sid,
                    h2cliqueued_method(item),
                    h2cliqueued_path(item),
                    h2clistate_scheme(cs),
                    h2clistate_authority(cs),
                    h2cliqueued_headers(item),
                    h2cliqueued_body(item)
                )
            );
            cli_dispatch(h2clistate_with_last_sent(
                h2clistate_with_streams(h2clistate_with_queue(cs, tail(q)), map_put(streams, sid, st)),
                sid
            ))
        }
    }

    /// Complete stream sid with res, dropping any unsent upload body in the writer and freeing its slot.
    // local
    // !caps: !actors
    fn cli_stream_done(cs: H2CliState, sid: i64, res: H2Result) -> H2CliState {
        let st = h2clistate_streams(cs).get(sid);
        send(h2clistate_writer(cs), h2wcancelstream(sid));
        send(h2clistream_reply_to(st), acr_h2::H2ClientReply::H2StreamDone(self_(), sid, res));
        cli_dispatch(h2clistate_with_streams(cs, map_del(h2clistate_streams(cs), sid)))
    }

    /// Reset stream sid with err-code and fail its caller with an H2Err detail.
    // local
    // !caps: !actors
    fn cli_stream_error(cs: H2CliState, sid: i64, err_code: i64, detail: String) -> H2CliState {
        send(h2clistate_writer(cs), h2wcancelandreset(sid, err_code));
        cli_stream_done(cs, sid, acr_h2::H2Result::H2Err(detail))
    }

    /// Return t when sid is a stream this client never sent (or an even server-initiated ID).
    // local
    fn cli_idle_p(cs: H2CliState, sid: i64) -> bool {
        (((sid & 1) == 0) || (sid > h2clistate_last_sent(cs)))
    }

    /// HEAD, 204 and 304 cannot carry content, regardless of their advertised length.
    // local
    fn cli_bodyless_p(st: H2CliStream) -> bool {
        (
            (h2clistream_method(st) == "HEAD") ||
            ((h2clistream_status(st) == 204) || (h2clistream_status(st) == 304))
        )
    }

    /// Only responses that can carry content must match a declared length.
    // local
    fn cli_clen_enforced(st: H2CliStream) -> bool {
        ((!al_truthy(&(cli_bodyless_p(st)))) && (h2clistream_clen(st) >= 0))
    }

    /// Finish stream sid with H2Ok after verifying the received body against content-length.
    /// Cancel any still-open upload on sid (e.g. early trailers-only rejection) so the writer drops it.
    // local
    // !caps: !actors
    fn cli_complete(cs: H2CliState, sid: i64, st: H2CliStream, trailers: HashMap<String, String>) -> H2CliState {
        if (al_truthy(&(cli_clen_enforced(st))) && (!(h2clistream_clen(st) == h2clistream_recv_bytes(st)))) {
            cli_stream_error(cs, sid, 1, "content-length mismatch")
        } else {
            send(h2clistate_writer(cs), h2wresetifopen(sid, 8));
            cli_stream_done(cs, sid, acr_h2::H2Result::H2Ok(
                h2clistream_status(st),
                h2clistream_headers(st),
                bytes_concat(reverse(h2clistream_body_chunks(st))),
                sid,
                trailers
            ))
        }
    }

    /// Handle the response HEADERS block: validate pseudo-headers, skip interim 1xx, and complete or record it.
    // local
    // !caps: !actors
    fn cli_on_response_headers(cs: H2CliState, sid: i64, st: H2CliStream, pairs: Vec<(String, String)>, es: bool) -> H2CliState {
        let ph = parse_header_block(pairs, 1);
        let status = h2parsedheaders_status(ph);
        if (!(h2parsedheaders_err(ph) == "")) {
            cli_stream_error(cs, sid, 1, concat("malformed response headers: ", h2parsedheaders_err(ph)))
        } else if (status < 200) {
            if (al_truthy(&(es)) || (status == 101)) {
                cli_stream_error(cs, sid, 1, "invalid interim response")
            } else if (h2clistream_interim(st) >= 8) {
                cli_stream_error(cs, sid, 11, "too many interim responses")
            } else {
                h2clistate_with_streams(
                    cs,
                    map_put(h2clistate_streams(cs), sid, h2clistream_with_interim(st, al_wrap((h2clistream_interim(st) + 1))))
                )
            }
        } else {
            let st1 = make_h2clistream(
                h2clistream_reply_to(st),
                h2clistream_method(st),
                status,
                h2parsedheaders_headers(ph),
                h2clistream_body_chunks(st),
                h2clistream_recv_bytes(st),
                h2parsedheaders_clen(ph),
                h2clistream_recv_win(st),
                h2clistream_recv_consumed(st),
                true,
                h2clistream_interim(st)
            );
            if al_truthy(&(es)) {
                cli_complete(cs, sid, st1, HashMap::new())
            } else {
                h2clistate_with_streams(cs, map_put(h2clistate_streams(cs), sid, st1))
            }
        }
    }

    /// Handle trailing HEADERS: they must end the stream and hold no pseudo-headers.
    // local
    // !caps: !actors
    fn cli_on_trailers(cs: H2CliState, sid: i64, st: H2CliStream, pairs: Vec<(String, String)>, es: bool) -> H2CliState {
        let ph = parse_header_block(pairs, 2);
        if (!al_truthy(&(es))) {
            cli_stream_error(cs, sid, 1, "trailers without END_STREAM")
        } else if (!(h2parsedheaders_err(ph) == "")) {
            cli_stream_error(cs, sid, 1, concat("malformed trailers: ", h2parsedheaders_err(ph)))
        } else {
            cli_complete(cs, sid, st, h2parsedheaders_headers(ph))
        }
    }

    /// Decode a complete client header block (HPACK state stays in sync for closed streams too).
    // local
    // !caps: !actors
    fn cli_finish_headers(cs: H2CliState, sid: i64, hblock: String, es: bool) -> Option<H2CliState> {
        let __xar_m = hp::hpack_decode_block(h2clistate_hpack(cs), hblock);
        if false {
            cli_fatal(cs, 9, detail)
        } else if false {
            let cs1 = h2clistate_with_hpack(cs, hpack1);
            if (!h2clistate_streams(cs1).contains_key(sid)) {
                cs1
            } else {
                let st = h2clistate_streams(cs1).get(sid);
                if al_truthy(&(h2clistream_headers_done(st))) {
                    cli_on_trailers(cs1, sid, st, pairs, es)
                } else {
                    cli_on_response_headers(cs1, sid, st, pairs, es)
                }
            }
        } else {
            None
        }
    }

    /// Clear any pending CONTINUATION accumulation.
    // local
    fn cli_clear_cont(cs: H2CliState) -> H2CliState {
        h2clistate_with_cont_es(h2clistate_with_cont_chunks(h2clistate_with_cont_sid(cs, 0), None), None)
    }

    /// Handle a CONTINUATION frame while a header block is open on cont-sid.
    // local
    // !caps: !actors
    fn cli_on_continuation(cs: H2CliState, frame: H2Frame) -> Option<H2CliState> {
        let cont_sid = h2clistate_cont_sid(cs);
        if ((!(h2frame_ftype(frame) == 9)) || (!(h2frame_stream_id(frame) == cont_sid))) {
            cli_fatal(cs, 1, "expected CONTINUATION frame")
        } else {
            let chunks1 = cons(h2frame_payload(frame), h2clistate_cont_chunks(cs));
            let eh = (!((h2frame_flags(frame) & 4) == 0));
            if al_truthy(&(header_block_too_big(chunks1))) {
                cli_fatal(cs, 11, "header block too large")
            } else if (!al_truthy(&(eh))) {
                h2clistate_with_cont_chunks(cs, chunks1)
            } else {
                cli_finish_headers(cli_clear_cont(cs), cont_sid, bytes_concat(reverse(chunks1)), h2clistate_cont_es(cs))
            }
        }
    }

    /// Handle DATA: enforce flow control, frame order, body rules and length, and complete on END_STREAM.
    // local
    // !caps: !actors
    fn cli_on_data(cs: H2CliState, frame: H2Frame) -> Option<H2CliState> {
        let sid = h2frame_stream_id(frame);
        let flags = h2frame_flags(frame);
        let payload = h2frame_payload(frame);
        let flen = payload.len();
        let writer = h2clistate_writer(cs);
        let conn_win = h2clistate_conn_win(cs);
        if (flen > conn_win) {
            cli_fatal(cs, 3, "connection receive window exceeded")
        } else {
            let cwin1 = al_wrap((conn_win - flen));
            let ccons1 = al_wrap((h2clistate_conn_consumed(cs) + flen));
            let upd_c = (ccons1 >= 16384);
            let cs1 = h2clistate_with_conn_consumed(
                h2clistate_with_conn_win(cs, (if al_truthy(&(upd_c)) { al_wrap((cwin1 + ccons1)) } else { cwin1 })),
                (if al_truthy(&(upd_c)) { 0 } else { ccons1 })
            );
            if al_truthy(&(upd_c)) {
                send(writer, h2wsendraw(acr_h2_frame_window_update(0, ccons1)));
            }
            if al_truthy(&(cli_idle_p(cs1, sid))) {
                cli_fatal(cs1, 1, "DATA on idle stream")
            } else if (!h2clistate_streams(cs1).contains_key(sid)) {
                cs1
            } else {
                let st = h2clistate_streams(cs1).get(sid);
                let data = hp::strip_data_padding(flags, payload);
                let nbytes = al_wrap((h2clistream_recv_bytes(st) + data.len()));
                let es = (!((flags & 1) == 0));
                let chunks1 = if (data.len() == 0) {
                    h2clistream_body_chunks(st)
                } else {
                    cons(data, h2clistream_body_chunks(st))
                };
                let swin1 = al_wrap((h2clistream_recv_win(st) - flen));
                let scons1 = al_wrap((h2clistream_recv_consumed(st) + flen));
                let upd_s = ((!al_truthy(&(es))) && (scons1 >= 16384));
                let st1 = make_h2clistream(
                    h2clistream_reply_to(st),
                    h2clistream_method(st),
                    h2clistream_status(st),
                    h2clistream_headers(st),
                    chunks1,
                    nbytes,
                    h2clistream_clen(st),
                    (if al_truthy(&(upd_s)) { al_wrap((swin1 + scons1)) } else { swin1 }),
                    (if al_truthy(&(upd_s)) { 0 } else { scons1 }),
                    true,
                    h2clistream_interim(st)
                );
                if (!al_truthy(&(h2clistream_headers_done(st)))) {
                    cli_stream_error(cs1, sid, 1, "DATA before response HEADERS")
                } else if (flen > h2clistream_recv_win(st)) {
                    cli_stream_error(cs1, sid, 3, "stream flow control error")
                } else if ((data.len() > 0) && al_truthy(&(cli_bodyless_p(st)))) {
                    cli_stream_error(cs1, sid, 1, "DATA on bodyless response")
                } else if (nbytes > h2clistate_max_body(cs1)) {
                    cli_stream_error(cs1, sid, 8, "response body exceeds max-body")
                } else if (al_truthy(&(cli_clen_enforced(st))) && (nbytes > h2clistream_clen(st))) {
                    cli_stream_error(cs1, sid, 1, "content-length mismatch")
                } else if al_truthy(&(es)) {
                    cli_complete(cs1, sid, st1, HashMap::new())
                } else {
                    if al_truthy(&(upd_s)) {
                        send(writer, h2wsendraw(acr_h2_frame_window_update(sid, scons1)));
                    }
                    h2clistate_with_streams(cs1, map_put(h2clistate_streams(cs1), sid, st1))
                }
            }
        }
    }

    /// Handle a non-ACK SETTINGS frame from the server, including SETTINGS_MAX_CONCURRENT_STREAMS.
    // local
    // !caps: !actors
    fn cli_on_settings(cs: H2CliState, payload: String) -> Option<H2CliState> {
        let ht0 = h2clistate_peer_hdr_tbl(cs);
        let iw0 = h2clistate_peer_init_win(cs);
        let sv = hp::parse_settings_for_role(
            payload,
            0,
            payload.len(),
            hp::make_h2settingsvals(
                true,
                0,
                ht0,
                iw0,
                h2clistate_peer_max_frame(cs),
                h2clistate_peer_max_streams(cs),
                ht0,
                iw0
            ),
            true
        );
        if (!al_truthy(&(hp::h2settingsvals_ok(sv)))) {
            cli_fatal(cs, hp::h2settingsvals_err_code(sv), "invalid peer SETTINGS")
        } else {
            let __xar_t18_tmp933 = cli_ctl_reserve(cs);
            if (__xar_t18_tmp933).is_none() {
                None
            } else {
                let acked = __xar_t18_tmp933;
                let writer = h2clistate_writer(acked);
                send(
                    writer,
                    h2wpeersettings(
                        hp::h2settingsvals_max_frame(sv),
                        hp::h2settingsvals_init_win(sv),
                        hp::h2settingsvals_hdr_tbl(sv),
                        hp::h2settingsvals_min_hdr_tbl(sv),
                        hp::h2settingsvals_peak_init_win(sv)
                    )
                );
                cli_ctl_emit(acked, acr_h2_frame_settings_ack());
                cli_dispatch(h2clistate_with_got_settings(
                    h2clistate_with_peer_max_streams(
                        h2clistate_with_peer_hdr_tbl(
                            h2clistate_with_peer_init_win(
                                h2clistate_with_peer_max_frame(acked, hp::h2settingsvals_max_frame(sv)),
                                hp::h2settingsvals_init_win(sv)
                            ),
                            hp::h2settingsvals_hdr_tbl(sv)
                        ),
                        hp::h2settingsvals_max_streams(sv)
                    ),
                    true
                ))
            }
        }
    }

    /// Fail streams above last-sid on GOAWAY, cancelling their outbound uploads in the writer.
    // local
    // !caps: !actors
    fn fail_streams_after_goaway(cs: H2CliState, ks: Vec<i64>, last_sid: i64, res: H2Result) -> H2CliState {
        if ks.is_none() {
            cs
        } else {
            let sid = head(ks);
            if (sid > last_sid) {
                let st = h2clistate_streams(cs).get(sid);
                send(h2clistate_writer(cs), h2wcancelstream(sid));
                send(h2clistream_reply_to(st), acr_h2::H2ClientReply::H2StreamDone(self_(), sid, res));
                fail_streams_after_goaway(h2clistate_with_streams(cs, map_del(h2clistate_streams(cs), sid)), tail(ks), last_sid, res)
            } else {
                fail_streams_after_goaway(cs, tail(ks), last_sid, res)
            }
        }
    }

    /// Handle a GOAWAY frame: unprocessed streams and every queued request fail; no new streams open.
    // local
    // !caps: !actors
    fn cli_on_goaway(cs: H2CliState, payload: String) -> H2CliState {
        let lsid = hp::read_u31_be(payload, 0);
        let ecode = hp::read_u32_be(payload, 4);
        let dbg = if (payload.len() > 8) {
            (&payload[8..payload.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        } else {
            ""
        };
        let res = acr_h2::H2Result::H2GoAwayErr(lsid, ecode, dbg);
        let cs1 = fail_streams_after_goaway(cs, map_keys(h2clistate_streams(cs)), lsid, res);
        fail_cli_queue(h2clistate_queue(cs1), self_(), res);
        h2clistate_with_goaway_recvd(h2clistate_with_queue(cs1, None), true)
    }

    /// Handle a PING frame: answer pings under bounded control credit and resolve the matching waiter of
    /// a PING ACK.
    // local
    // !caps: !actors
    fn cli_on_ping(cs: H2CliState, flags: i64, payload: String) -> Option<H2CliState> {
        let pings = h2clistate_pings(cs);
        if ((flags & 1) == 0) {
            cli_send_ctl(cs, acr_h2_frame_ping(payload, true))
        } else if (!pings.contains_key(payload)) {
            cs
        } else {
            let w = pings.get(payload);
            {
                let __xar_t18_tmp933 = h2pingwait_reply_to(w);
                if (__xar_t18_tmp933).is_none() {
                    None;
                } else {
                    let rt = __xar_t18_tmp933;
                    send(rt, acr_h2::H2ClientReply::H2PingAns(self_(), h2pingwait_token(w), payload));
                }
            }
            h2clistate_with_pings(cs, map_del(pings, payload))
        }
    }

    /// Dispatch one validated incoming frame on a client connection; nil ends the connection.
    // local
    // !caps: !actors
    fn cli_on_frame(cs: H2CliState, frame: H2Frame) -> Option<H2CliState> {
        let ftype = h2frame_ftype(frame);
        let flags = h2frame_flags(frame);
        let sid = h2frame_stream_id(frame);
        let payload = h2frame_payload(frame);
        let writer = h2clistate_writer(cs);
        if (h2clistate_cont_sid(cs) > 0) {
            cli_on_continuation(cs, frame)
        } else if ((!al_truthy(&(h2clistate_got_settings(cs)))) && (!((ftype == 4) && ((flags & 1) == 0)))) {
            cli_fatal(cs, 1, "first server frame must be SETTINGS")
        } else if (ftype == 9) {
            cli_fatal(cs, 1, "unexpected CONTINUATION frame")
        } else if (ftype == 4) {
            if (!((flags & 1) == 0)) {
                cs
            } else {
                cli_on_settings(cs, payload)
            }
        } else if (ftype == 6) {
            cli_on_ping(cs, flags, payload)
        } else if (ftype == 8) {
            if ((!(sid == 0)) && al_truthy(&(cli_idle_p(cs, sid)))) {
                cli_fatal(cs, 1, "WINDOW_UPDATE on idle stream")
            } else {
                send(writer, h2wwindowupdate(sid, hp::read_u31_be(payload, 0)));
                cs
            }
        } else if (ftype == 3) {
            if al_truthy(&(cli_idle_p(cs, sid))) {
                cli_fatal(cs, 1, "RST_STREAM on idle stream")
            } else if h2clistate_streams(cs).contains_key(sid) {
                send(writer, h2wcancelstream(sid));
                cli_stream_done(cs, sid, acr_h2::H2Result::H2StreamReset(sid, hp::read_u32_be(payload, 0)))
            } else {
                cs
            }
        } else if (ftype == 7) {
            cli_on_goaway(cs, payload)
        } else if (ftype == 5) {
            cli_fatal(cs, 1, "PUSH_PROMISE received with ENABLE_PUSH=0")
        } else if (ftype == 1) {
            if al_truthy(&(cli_idle_p(cs, sid))) {
                cli_fatal(cs, 1, "HEADERS on idle stream")
            } else {
                let frag = hp::strip_headers_envelope(flags, payload);
                let es = (!((flags & 1) == 0));
                let eh = (!((flags & 4) == 0));
                if (!al_truthy(&(eh))) {
                    h2clistate_with_cont_es(
                        h2clistate_with_cont_chunks(h2clistate_with_cont_sid(cs, sid), vec![frag]),
                        es
                    )
                } else {
                    cli_finish_headers(cs, sid, frag, es)
                }
            }
        } else if (ftype == 0) {
            cli_on_data(cs, frame)
        } else {
            cs
        }
    }

    /// Queue a new request with the next stream ID (sent as soon as a concurrency slot is free).
    // local
    // !caps: !actors
    fn cli_on_req(cs: H2CliState, reply_to: Pid<H2ClientReply>, method: String, path: String, headers: HashMap<String, String>, body: String) -> H2CliState {
        let sid = h2clistate_next_sid(cs);
        let cself = self_();
        if (al_truthy(&(h2clistate_goaway_recvd(cs))) ||
            (sid > 2147483647) ||
            (h2clistate_queue(cs).len() >= 4096)) {
            send(reply_to, acr_h2::H2ClientReply::H2StreamStarted(cself, -1));
            cs
        } else {
            send(reply_to, acr_h2::H2ClientReply::H2StreamStarted(cself, sid));
            cli_dispatch(h2clistate_with_next_sid(
                h2clistate_with_queue(
                    cs,
                    append(h2clistate_queue(cs), vec![make_h2cliqueued(sid, reply_to, method, path, headers, body)])
                ),
                al_wrap((sid + 2))
            ))
        }
    }

    /// Return t when q holds a queued request for sid.
    // local
    fn cli_queue_has(q: Vec<H2CliQueued>, sid: i64) -> bool {
        if q.is_none() {
            None
        } else if (h2cliqueued_sid(head(q)) == sid) {
            true
        } else {
            cli_queue_has(tail(q), sid)
        }
    }

    /// Remove the queued request for sid from q.
    // local
    fn cli_queue_remove(q: Vec<H2CliQueued>, sid: i64, acc: Vec<H2CliQueued>) -> Vec<H2CliQueued> {
        if q.is_none() {
            reverse(acc)
        } else if (h2cliqueued_sid(head(q)) == sid) {
            cli_queue_remove(tail(q), sid, acc)
        } else {
            cli_queue_remove(tail(q), sid, cons(head(q), acc))
        }
    }

    /// Cancel stream sid locally: RST_STREAM an open stream, or drop a queued (never sent) request.
    // local
    // !caps: !actors
    fn cli_cancel_stream(cs: H2CliState, sid: i64, err_code: i64) -> H2CliState {
        if h2clistate_streams(cs).contains_key(sid) {
            send(h2clistate_writer(cs), h2wcancelandreset(sid, err_code));
            cli_dispatch(h2clistate_with_streams(cs, map_del(h2clistate_streams(cs), sid)))
        } else {
            h2clistate_with_queue(cs, cli_queue_remove(h2clistate_queue(cs), sid, None))
        }
    }

    /// Find the payload key of the oldest stale (timed-out, reply-to=nil) PING entry, or nil if none.
    // local
    fn cli_oldest_stale_ping(pings: HashMap<String, H2PingWait>, ks: Vec<String>, best_k: Option<String>, best_tok: i64) -> Option<String> {
        if ks.is_none() {
            best_k
        } else {
            let k = head(ks);
            let w = pings.get(k);
            let tok = h2pingwait_token(w);
            if (h2pingwait_reply_to(w).is_none() && (best_k.is_none() || (tok < best_tok))) {
                cli_oldest_stale_ping(pings, tail(ks), k, tok)
            } else {
                cli_oldest_stale_ping(pings, tail(ks), best_k, best_tok)
            }
        }
    }

    /// Register a PING waiter; refuses any payload already in the 64-slot table (live or stale) to
    /// prevent ACK aliasing, and refuses when all 64 slots hold live waiters. When full for a distinct
    /// fresh payload, evicts the oldest stale timed-out entry so transient timeouts cannot wedge PINGs.
    // local
    // !caps: !actors
    fn cli_on_ping_req(cs: H2CliState, reply_to: Pid<H2ClientReply>, opaque8: String) -> H2CliState {
        let pings0 = h2clistate_pings(cs);
        let cself = self_();
        let tok = h2clistate_ping_seq(cs);
        let evict = if ((!pings0.contains_key(opaque8)) && (pings0.len() >= 64)) {
            cli_oldest_stale_ping(pings0, map_keys(pings0), None, 0)
        } else {
            None
        };
        let pings = (if evict.is_none() { pings0 } else { map_del(pings0, evict) });
        if (pings.contains_key(opaque8) || (pings.len() >= 64)) {
            send(reply_to, acr_h2::H2ClientReply::H2PingStarted(cself, -1));
            cs
        } else {
            send(h2clistate_writer(cs), h2wsendraw(acr_h2_frame_ping(opaque8, None)));
            send(reply_to, acr_h2::H2ClientReply::H2PingStarted(cself, tok));
            h2clistate_with_ping_seq(
                h2clistate_with_pings(cs, map_put(pings, opaque8, make_h2pingwait(tok, reply_to))),
                al_wrap((tok + 1))
            )
        }
    }

    /// Mark the waiter holding token as stale so its late ACK is absorbed without answering anyone.
    // local
    fn cli_ping_cancel_loop(pings: HashMap<String, H2PingWait>, ks: Vec<String>, tok: i64) -> HashMap<String, H2PingWait> {
        if ks.is_none() {
            pings
        } else {
            let w = pings.get(head(ks));
            if (h2pingwait_token(w) == tok) {
                map_put(pings, head(ks), make_h2pingwait(tok, None))
            } else {
                cli_ping_cancel_loop(pings, tail(ks), tok)
            }
        }
    }

    /// Client connection coordinator loop: multiplexes streams, flow control, PING, RST_STREAM, and GOAWAY.
    // local
    // !caps: !actors
    fn h2_cli_coord_loop(cs: H2CliState) -> Symbol {
        let cself = self_();
        let writer = h2clistate_writer(cs);
        let __xar_msg = recv(); // recv-match
        match __xar_msg {
            acr_h2::H2ClientCmd::H2CliReq(reply_to, method, path, headers, body) => {
                h2_cli_coord_loop(cli_on_req(cs, reply_to, method, path, headers, body))
            }
            acr_h2::H2ClientCmd::H2CliPing(reply_to, opaque8) => {
                h2_cli_coord_loop(cli_on_ping_req(cs, reply_to, opaque8))
            }
            acr_h2::H2ClientCmd::H2CliPingCancel(tok) => {
                let pings = h2clistate_pings(cs);
                h2_cli_coord_loop(h2clistate_with_pings(cs, cli_ping_cancel_loop(pings, map_keys(pings), tok)))
            }
            acr_h2::H2ClientCmd::H2CliReset(reply_to, sid, err_code) => {
                let known = if h2clistate_streams(cs).contains_key(sid) {
                    true
                } else {
                    cli_queue_has(h2clistate_queue(cs), sid)
                };
                send(reply_to, acr_h2::H2ClientReply::H2ResetAns(cself, known));
                h2_cli_coord_loop(cli_cancel_stream(cs, sid, err_code))
            }
            acr_h2::H2ClientCmd::H2CliCancel(sid) => {
                h2_cli_coord_loop(cli_cancel_stream(cs, sid, 8))
            }
            acr_h2::H2ClientCmd::H2CliWriterEv(sid, kind) => {
                if ((kind == 1) && h2clistate_streams(cs).contains_key(sid)) {
                    h2_cli_coord_loop(cli_stream_done(cs, sid, acr_h2::H2Result::H2StreamReset(sid, 3)))
                } else {
                    h2_cli_coord_loop(cs)
                }
            }
            acr_h2::H2ClientCmd::H2CliCtlAck => {
                h2_cli_coord_loop(h2clistate_with_ctl_pending(cs, hp::fx_max(0, al_wrap((h2clistate_ctl_pending(cs) - 1)))))
            }
            acr_h2::H2ClientCmd::H2CliClose(reply_to) => {
                monitor(writer);
                send(writer, h2wgoawayandclose(0, 0, "client close", None));
                let closed_ok = {
                    let __xar_msg_2 = recv_timeout(2000); // recv-match
                    match __xar_msg_2 {
                        None => {
                            None
                        }
                        Some(__xar_m) => {
                            if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                (|p| (p == writer))(head(tail(__xar_m)))) {
                                let p = head(tail(__xar_m));
                                true
                            } else {
                                None
                            }
                        }
                    }
                };
                cli_wake_reader(cs);
                cli_fail_everything(cs, acr_h2::H2Result::H2Err("client closed"));
                send(reply_to, acr_h2::H2ClientReply::H2CloseAns(cself, closed_ok));
                sym("closed")
            }
            acr_h2::H2ClientCmd::H2CliInEof => {
                send(writer, h2wstop(None));
                cli_wake_reader(cs);
                cli_fail_everything(cs, acr_h2::H2Result::H2Err("connection closed"));
                sym("eof")
            }
            acr_h2::H2ClientCmd::H2CliInErr(code, detail) => {
                send(writer, h2wgoawayandclose(0, code, detail, None));
                cli_wake_reader(cs);
                cli_fail_everything(cs, acr_h2::H2Result::H2Err(detail));
                sym("proto-err")
            }
            acr_h2::H2ClientCmd::H2CliInFrame(frame) => {
                let __xar_t18_tmp933 = cli_on_frame(cs, frame);
                if (__xar_t18_tmp933).is_none() {
                    sym("closed")
                } else {
                    let r = __xar_t18_tmp933;
                    h2_cli_coord_loop(cli_grant_credit(r))
                }
            }
        }
    }

    /// Establish an HTTP/2 client connection over a transport with an explicit response body bound;
    /// the coordinator owns its writer (to receive stream lifecycle events) and reader.
    // !caps: (!io !actors)
    pub fn acr_h2_connect_transport_opts(tr: H2Transport, authority: String, scheme: String, max_body: i64) -> Option<H2Client> {
        let init_wire = concat(acr_h2_preface(), acr_h2_frame_settings(vec![cons(2, 0), cons(4, 65535), cons(5, 16384), cons(6, acr_h2_max_header_list())]));
        let ok = transport_write_all(tr, init_wire, 10000);
        if (!al_truthy(&(ok))) {
            transport_close(tr, 5000);
            None
        } else {
            let coord = spawn(
                (|| {
                    let cself = self_();
                    let writer = spawn(
                        (|| {
                            h2_writer_loop(make_h2wstate(
                                tr,
                                acr_h2_hpack_new(4096),
                                65535,
                                65535,
                                16384,
                                HashMap::new(),
                                None,
                                None,
                                None,
                                cself,
                                outbuf_new(),
                                None
                            ))
                        }),
                        None
                    );
                    let reader: Pid<H2readermsg> = spawn(
                        (|| {
                            transport_watch(tr);
                            h2_cli_reader_loop(tr, "", 0, 16384, cself, acr_h2_reader_window())
                        }),
                        None
                    );
                    h2_cli_coord_loop(make_h2clistate(
                        writer,
                        reader,
                        authority,
                        scheme,
                        1,
                        0,
                        acr_h2_hpack_new(4096),
                        HashMap::new(),
                        None,
                        HashMap::new(),
                        0,
                        0,
                        None,
                        None,
                        65535,
                        0,
                        65535,
                        16384,
                        4096,
                        2147483647,
                        None,
                        None,
                        max_body,
                        0,
                        0,
                        0
                    ))
                }),
                None
            );
            make_h2client(coord, authority, scheme)
        }
    }

    /// Establish an HTTP/2 client connection over an existing pluggable H2Transport (h2c or TLS ALPN h2).
    // !caps: (!io !actors)
    pub fn acr_h2_connect_transport(tr: H2Transport, authority: String, scheme: String) -> Option<H2Client> {
        acr_h2_connect_transport_opts(tr, authority, scheme, acr_h2_default_max_body())
    }

    /// Connect a cleartext HTTP/2 (h2c) client to host:port with an explicit response body bound.
    // !caps: (!io !actors)
    pub fn acr_h2_connect_opts(host: String, port: i64, max_body: i64) -> Option<H2Client> {
        let __xar_t18_tmp933 = net::acr_tcp_connect_opt(host, port, 10000);
        if (__xar_t18_tmp933).is_none() {
            None
        } else {
            let fd = __xar_t18_tmp933;
            acr_h2_connect_transport_opts(acr_h2_tcp_transport(fd), concat(host, ":", port.to_string()), "http", max_body)
        }
    }

    /// Connect a cleartext HTTP/2 (h2c) client to host:port over ACR non-blocking TCP.
    // !caps: (!io !actors)
    pub fn acr_h2_connect(host: String, port: i64) -> Option<H2Client> {
        acr_h2_connect_opts(host, port, acr_h2_default_max_body())
    }

    /// Emit one liveness-sliced coordinator await helper (zero leaked monitors, drains final reply on exit).
    // macro
    pub fn def_h2_coord_await(name: Val, extra_params: Val, extra_args: Val, ret_ty: Val, pat: Val, guard: Val, ok_expr: Val, dead_expr: Val, tmo_expr: Val) -> Val {
        vec![sym("def-"), name, vec![vec![sym("coord"), vec![sym("pid"), sym("h2clientcmd")]], unquote_splicing(extra_params), vec![sym("slice"), sym("i64")], vec![sym("rem"), sym("i64")]], sym("->"), ret_ty, sym("!actors"), vec![sym("let*"), vec![vec![sym("w"), vec![sym("cond"), vec![vec![sym("fx<="), sym("rem"), 0], 0], vec![vec![sym("fx<"), sym("rem"), sym("slice")], sym("rem")], vec![true, sym("slice")]]], vec![sym("got"), vec![sym("recv-match"), vec![pat, sym(":when"), guard, vec![sym("cons"), true, ok_expr]], vec![vec![sym(":after"), sym("w")], vec![sym("cons"), None, tmo_expr]]]]], vec![sym("cond"), vec![vec![sym("car"), sym("got")], vec![sym("cdr"), sym("got")]], vec![vec![sym("fx<="), vec![sym("fx-"), sym("rem"), sym("w")], 0], tmo_expr], vec![vec![sym("__acr_rt_pid_alive"), sym("coord")], vec![name, sym("coord"), unquote_splicing(extra_args), vec![sym("if"), vec![sym("fx<"), sym("slice"), 250], vec![sym("fx*"), sym("slice"), 2], 500], vec![sym("fx-"), sym("rem"), sym("w")]]], vec![true, vec![sym("recv-match"), vec![pat, sym(":when"), guard, ok_expr], vec![vec![sym(":after"), 0], dead_expr]]]]]]
    }

    /// Start an asynchronous HTTP/2 request on client, returning its H2StreamHandle (sid -1 if closed/timeout).
    // !caps: !actors
    pub fn acr_h2_request_async(client: H2Client, method: String, path: String, headers: HashMap<String, String>, body: String) -> H2StreamHandle {
        acr_h2_request_async_within(client, method, path, headers, body, 10000)
    }

    /// acr-h2-request-async waiting at most admit-ms for the stream ID; fast-fails immediately when coord is dead.
    // !caps: !actors
    pub fn acr_h2_request_async_within(client: H2Client, method: String, path: String, headers: HashMap<String, String>, body: String, admit_ms: i64) -> H2StreamHandle {
        let coord = h2client_coord(client);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            make_h2streamhandle(-1, coord)
        } else {
            send(coord, acr_h2::H2ClientCmd::H2CliReq(self_(), method, path, headers, body));
            make_h2streamhandle(h2_await_started(coord, 25, hp::fx_max(admit_ms, 0)), coord)
        }
    }

    /// Wait up to timeout-ms for an asynchronous HTTP/2 stream handle to complete, fast-failing if coord dies.
    // !caps: !actors
    pub fn acr_h2_await(handle: H2StreamHandle, timeout_ms: i64) -> H2Result {
        let sid = h2streamhandle_stream_id(handle);
        let coord = h2streamhandle_coord(handle);
        if (sid < 0) {
            acr_h2::H2Result::H2Err("stream failed to start")
        } else if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    acr_h2::H2Result::H2Err("connection closed")
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h2::H2ClientReply::H2StreamDone(from, rsid, res) if ((from == coord) && (rsid == sid)) => {
                            res
                        }
                        _ => None
                    }
                }
            }
        } else {
            h2_await_done(coord, sid, 25, hp::fx_max(timeout_ms, 0))
        }
    }

    /// Perform a synchronous request with a deadline; on timeout the stream is cancelled (RST_STREAM CANCEL or dequeued).
    // !caps: !actors
    pub fn acr_h2_request_timeout(client: H2Client, method: String, path: String, headers: HashMap<String, String>, body: String, timeout_ms: i64) -> H2Result {
        let h = acr_h2_request_async(client, method, path, headers, body);
        let r = acr_h2_await(h, timeout_ms);
        match r {
            acr_h2::H2Result::H2Err(d) => {
                if ((d == "request timeout") && (h2streamhandle_stream_id(h) >= 0)) {
                    send(h2streamhandle_coord(h), acr_h2::H2ClientCmd::H2CliCancel(h2streamhandle_stream_id(h)));
                }
                r
            }
            _ => {
                r
            }
        }
    }

    /// Perform a synchronous HTTP/2 request on client (30 s deadline) and return its H2Result.
    // !caps: !actors
    pub fn acr_h2_request(client: H2Client, method: String, path: String, headers: HashMap<String, String>, body: String) -> H2Result {
        acr_h2_request_timeout(client, method, path, headers, body, 30000)
    }

    /// Cancel an active or queued client stream (RST_STREAM err-code); fast-fails immediately if coord is dead.
    // !caps: !actors
    pub fn acr_h2_reset_stream(client: H2Client, stream_id: i64, err_code: i64) -> bool {
        let coord = h2client_coord(client);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            None
        } else {
            send(coord, acr_h2::H2ClientCmd::H2CliReset(self_(), stream_id, err_code));
            h2_await_reset(coord, 25, 5000)
        }
    }

    /// Cancel a client stream like acr-h2-reset-stream with CANCEL (8) without waiting for an answer.
    // !caps: !actors
    pub fn acr_h2_cancel_stream(client: H2Client, stream_id: i64) -> bool {
        send(h2client_coord(client), acr_h2::H2ClientCmd::H2CliCancel(stream_id));
        true
    }

    /// Send an HTTP/2 PING with an 8-byte opaque payload and wait up to timeout-ms for its ACK; fast-fails if coord died.
    // !caps: !actors
    pub fn acr_h2_ping(client: H2Client, opaque8: String, timeout_ms: i64) -> Option<String> {
        let coord = h2client_coord(client);
        if ((!(opaque8.len() == 8)) || (!al_truthy(&(__acr_rt_pid_alive(coord))))) {
            None
        } else {
            send(coord, acr_h2::H2ClientCmd::H2CliPing(self_(), opaque8));
            let tok = h2_await_ping_tok(coord, 25, 5000);
            if (tok < 0) {
                None
            } else {
                let ans = h2_await_ping_ans(coord, tok, 25, hp::fx_max(timeout_ms, 0));
                if ans.is_none() {
                    send(coord, acr_h2::H2ClientCmd::H2CliPingCancel(tok));
                    None
                } else {
                    ans
                }
            }
        }
    }

    /// Gracefully close an HTTP/2 client connection by sending GOAWAY(NO_ERROR) and closing transport.
    // !caps: !actors
    pub fn acr_h2_close(client: H2Client) -> bool {
        let me = self_();
        let coord = h2client_coord(client);
        if (!al_truthy(&(__acr_rt_pid_alive(coord)))) {
            None
        } else {
            monitor(coord);
            send(coord, acr_h2::H2ClientCmd::H2CliClose(me));
            let __xar_msg = recv_timeout(5000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_h2::H2ClientReply::H2CloseAns(..)) &&
                        (|from, ok| (from == coord))(__xar_m.from, __xar_m.ok)) {
                        let from = __xar_m.from;
                        let ok = __xar_m.ok;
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
                        ok
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == coord))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

    pub fn al_toplevel() {
        def_h2_coord_await(h2_await_started, None, None, i64, acr_h2::H2ClientReply::H2StreamStarted(from, s), (from == coord), s, -1, -1);
        def_h2_coord_await(h2_await_done, sid(i64)(), sid(), h2result, acr_h2::H2ClientReply::H2StreamDone(from, rsid, res), ((from == coord) && (rsid == sid)), res, acr_h2::H2Result::H2Err("connection closed"), acr_h2::H2Result::H2Err("request timeout"));
        def_h2_coord_await(h2_await_reset, None, None, bool, acr_h2::H2ClientReply::H2ResetAns(from, ok), (from == coord), ok, None, None);
        def_h2_coord_await(h2_await_ping_tok, None, None, i64, acr_h2::H2ClientReply::H2PingStarted(from, tk), (from == coord), tk, -1, -1);
        def_h2_coord_await(h2_await_ping_ans, tok(i64)(), tok(), _p(str), acr_h2::H2ClientReply::H2PingAns(from, tk, ans), ((from == coord) && (tk == tok)), ans, None, None);
    }

}

