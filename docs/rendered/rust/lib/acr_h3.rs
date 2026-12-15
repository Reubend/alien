// [Alien pure view (rust) | 169 fns, 16 structs | 63 effectful]
// effects: spawn=9
fn cons<A, B, A0: Into<A>, B0: Into<B>>(a: A0, b: B0) -> (A, B) { (a.into(), b.into()) }
fn concat(a: impl AsRef<str>, b: impl AsRef<str>) -> String { format!("{}{}", a.as_ref(), b.as_ref()) }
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
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_h3 {
    // export: h3frame, h3data, h3headers, h3settings, h3goaway, h3cancelpush, h3maxpushid, h3unknown, h3request, h3response, h3server, h3client, make-h3request, h3request-method, h3request-path, h3request-authority, h3request-headers, h3request-body, make-h3response, h3response-status, h3response-headers, h3response-body, h3client-conn, qpack-static-count, qpack-static-entry, qpack-encode-int, qpack-decode-int, qpack-encode-field-section, qpack-decode-field-section, h3-encode-frame, h3-encode-frames, h3-decode-frames, h3-header-get, h3-parse-request, h3-parse-response, h3-parse-response-with, h3-control-check, h3-control-check-client, h3-request-frame-check, h3-uni-check, h3-scan-data-bytes, h3-qpack-enc-check, h3-qpack-parse-probe, acr-h3-start, acr-h3-start-opts, acr-h3-start-qpack, acr-h3-port, acr-h3-stop, acr-h3-stop-deadline, acr-h3-connect, acr-h3-connect-qpack, acr-h3-qpack-stats, acr-h3-client-with-authority, acr-h3-request, acr-h3-request-cap, acr-h3-request-cap-result, acr-h3-goaway, acr-h3-client-polling, acr-h3-close

    use acr_net as net;

    use acr_supervisor as sup;

    use acr_quic as q;

    use acr_quic_wire as qw;

    use acr_h3_qpack as qp;

    use http1_lex as h1x;

    use result as res;

    /// Encode v with an n-bit prefix; flags supplies the bits above the prefix in the first byte.
    pub fn qpack_encode_int(flags: i64, n: i64, v: i64) -> String {
        qp::qpack_encode_int(flags, n, v)
    }

    /// Decode an n-bit prefix integer at off as (value . next-offset), or nil when truncated/oversized.
    pub fn qpack_decode_int(s: String, off: i64, n: i64) -> Option<(i64, i64)> {
        qp::qpack_decode_int(s, off, n)
    }

    /// Number of static table entries (99).
    pub fn qpack_static_count() -> i64 {
        qp::qpack_static_count()
    }

    /// Static table entry i as (name . value); i must be 0..98.
    pub fn qpack_static_entry(i: i64) -> (String, String) {
        qp::qpack_static_entry(i)
    }

    /// Encode a static-only field section (Required Insert Count = 0, Delta Base = 0).
    pub fn qpack_encode_field_section(fields: Vec<(String, String)>) -> String {
        qp::qpack_encode_field_section_static(fields)
    }

    /// Decode a static-only field section (rejecting dynamic references and Huffman literals).
    pub fn qpack_decode_field_section(s: String) -> Option<Vec<(String, String)>> {
        qp::qpack_decode_field_section_static(s)
    }

    /// Value of the first field named name, or "".
    pub fn h3_header_get(fs: Vec<(String, String)>, name: String) -> String {
        if fs.is_none() {
            ""
        } else if (head(head(fs)) == name) {
            tail(head(fs))
        } else {
            h3_header_get(tail(fs), name)
        }
    }

    /// HTTP/3 frames; H3Unknown keeps reserved/unknown frame types so receivers can skip them.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H3Frame {
        H3Data(String),
        H3Headers(String),
        H3Settings(Vec<(i64, i64)>),
        H3Goaway(i64),
        H3CancelPush(i64),
        H3MaxPushId(i64),
        H3Unknown(i64, String),
    }

    /// Encode a varint the library produced itself; an out-of-range value is a bug.
    // local
    fn vlq(v: i64) -> String {
        let e = q::quic_vlq_encode(v);
        if e.is_none() {
            panic!("{}", "acr_h3: varint out of range");
        } else {
            e
        }
    }

    /// Encode SETTINGS identifier/value pairs.
    // local
    fn enc_settings(ps: Vec<(i64, i64)>, acc: Vec<String>) -> String {
        if ps.is_none() {
            bytes_concat(reverse(acc))
        } else {
            enc_settings(tail(ps), cons(concat(vlq(head(head(ps))), vlq(tail(head(ps)))), acc))
        }
    }

    /// Frame type and payload of a frame.
    // local
    fn frame_parts(f: H3Frame) -> (i64, String) {
        match f {
            acr_h3::H3Frame::H3Data(d) => {
                cons(0, d)
            }
            acr_h3::H3Frame::H3Headers(b) => {
                cons(1, b)
            }
            acr_h3::H3Frame::H3Settings(ps) => {
                cons(4, enc_settings(ps, None))
            }
            acr_h3::H3Frame::H3Goaway(id) => {
                cons(7, vlq(id))
            }
            acr_h3::H3Frame::H3CancelPush(id) => {
                cons(3, vlq(id))
            }
            acr_h3::H3Frame::H3MaxPushId(id) => {
                cons(13, vlq(id))
            }
            acr_h3::H3Frame::H3Unknown(ft, p) => {
                cons(ft, p)
            }
        }
    }

    /// Wire encoding: type varint, length varint, payload.
    pub fn h3_encode_frame(f: H3Frame) -> String {
        let p = frame_parts(f);
        concat(vlq(head(p)), vlq(tail(p).len()), tail(p))
    }

    /// Append type varint, length varint, and payload of each frame into a single reversed chunk list.
    // local
    fn h3_enc_parts(fs: Vec<H3Frame>, acc: Vec<String>) -> Vec<String> {
        if fs.is_none() {
            reverse(acc)
        } else {
            let p = frame_parts(head(fs));
            h3_enc_parts(tail(fs), cons(tail(p), cons(vlq(tail(p).len()), cons(vlq(head(p)), acc))))
        }
    }

    /// Concatenated wire encoding of several frames in a single bytes-concat allocation.
    pub fn h3_encode_frames(fs: Vec<H3Frame>) -> String {
        if fs.is_none() {
            ""
        } else {
            bytes_concat(h3_enc_parts(fs, None))
        }
    }

    /// True for identifiers reserved for greasing (0x1f * N + 0x21).
    // local
    fn reserved_id(v: i64) -> bool {
        ((v >= 33) && (al_mod(al_wrap((v - 33)), 31) == 0))
    }

    /// True when a SETTINGS payload is a complete list of pairs with no duplicate and no HTTP/2-only ids;
    /// seen ids live in a map so the duplicate check stays linear.
    // local
    fn settings_valid(s: String, off: i64, seen: HashMap<i64, bool>) -> bool {
        if (off >= s.len()) {
            true
        } else {
            let k = q::quic_vlq_decode(s, off);
            if k.is_none() {
                None
            } else {
                let v = q::quic_vlq_decode(s, tail(k));
                if v.is_none() {
                    None
                } else if ((head(k) == 0) || ((head(k) >= 2) && (head(k) <= 5))) {
                    None
                } else if seen.contains_key(head(k)) {
                    None
                } else {
                    settings_valid(s, tail(v), map_put(seen, head(k), true))
                }
            }
        }
    }

    /// Bind adjacent QUIC varint results without attempting the second read when the first fails.
    // macro
    pub fn with_vlq_pair(names: Val, s: Val, off: Val, body: Val) -> Val {
        let fst = head(names);
        let snd = head(tail(names));
        vec![sym("let*"), vec![vec![fst, vec![sym("q/quic-vlq-decode"), s, off]], vec![snd, vec![sym("if"), vec![sym("null"), fst], None, vec![sym("q/quic-vlq-decode"), s, vec![sym("cdr"), fst]]]]], unquote_splicing(body)]
    }

    /// Decode the pairs of a validated SETTINGS payload.
    // local
    fn dec_settings(s: String, off: i64, acc: Vec<(i64, i64)>) -> Vec<(i64, i64)> {
        with_vlq_pair(k(v), s, off, if (k.is_none() || v.is_none()) {
            reverse(acc)
        } else {
            dec_settings(s, tail(v), cons(cons(head(k), head(v)), acc))
        })
    }

    /// Decode a payload that must be exactly one varint.
    // local
    fn dec_one(p: String) -> i64 {
        let r = q::quic_vlq_decode(p, 0);
        if ((!r.is_none()) && (tail(r) == p.len())) {
            head(r)
        } else {
            -1
        }
    }

    /// Build a frame of type ft from its payload; nil for malformed payloads, PUSH_PROMISE and HTTP/2 types.
    // local
    fn make_frame(ft: i64, p: String) -> Option<H3Frame> {
        if (ft == 0) {
            acr_h3::H3Frame::H3Data(p)
        } else if (ft == 1) {
            acr_h3::H3Frame::H3Headers(p)
        } else if (ft == 4) {
            if al_truthy(&(settings_valid(p, 0, HashMap::new()))) {
                acr_h3::H3Frame::H3Settings(dec_settings(p, 0, None))
            } else {
                None
            }
        } else if ((ft == 3) || (ft == 7) || (ft == 13)) {
            let v = dec_one(p);
            if (v < 0) {
                None
            } else if (ft == 3) {
                acr_h3::H3Frame::H3CancelPush(v)
            } else if (ft == 7) {
                acr_h3::H3Frame::H3Goaway(v)
            } else {
                acr_h3::H3Frame::H3MaxPushId(v)
            }
        } else if ((ft == 2) || (ft == 5) || (ft == 6) || (ft == 8) || (ft == 9)) {
            None
        } else {
            acr_h3::H3Frame::H3Unknown(ft, p)
        }
    }

    /// Status of the frame at off: 1 complete, 0 incomplete, -1 malformed (a varint that does not decode
    /// although 8 bytes are present); bounds use subtraction so a huge length cannot wrap.
    // local
    fn frame_status(s: String, off: i64) -> i64 {
        let t1 = q::quic_vlq_decode(s, off);
        if t1.is_none() {
            if (8 <= al_wrap((s.len() - off))) {
                -1
            } else {
                0
            }
        } else {
            let l1 = q::quic_vlq_decode(s, tail(t1));
            if l1.is_none() {
                if (8 <= al_wrap((s.len() - tail(t1)))) {
                    -1
                } else {
                    0
                }
            } else if ((head(l1) < 0) || (head(l1) > al_wrap((s.len() - tail(l1))))) {
                0
            } else {
                1
            }
        }
    }

    /// Decode the complete frame at off as (frame . next).
    // local
    fn frame_at(s: String, off: i64) -> Option<(H3Frame, i64)> {
        with_vlq_pair(t1(l1), s, off, if (t1.is_none() || l1.is_none()) {
            None
        } else {
            {
                let p0 = tail(l1);
                let n = head(l1);
                let f = if ((n < 0) || (n > al_wrap((s.len() - p0)))) {
                    None
                } else {
                    make_frame(head(t1), (&s[p0..al_wrap((p0 + n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
                };
                if f.is_none() {
                    None
                } else {
                    cons(f, al_wrap((p0 + n)))
                }
            }
        })
    }

    /// Decode every frame in a complete buffer.
    // local
    fn dec_frames(s: String, off: i64, acc: Vec<H3Frame>) -> Option<Vec<H3Frame>> {
        if (off >= s.len()) {
            reverse(acc)
        } else {
            let r = frame_at(s, off);
            if r.is_none() {
                None
            } else {
                dec_frames(s, tail(r), cons(head(r), acc))
            }
        }
    }

    /// Decode a complete sequence of frames (a finished request or response stream), or nil.
    pub fn h3_decode_frames(s: String) -> Option<Vec<H3Frame>> {
        dec_frames(s, 0, None)
    }

    /// An HTTP/3 request as seen by handlers (headers exclude pseudo-header fields).
    pub struct H3Request {
        pub method: String,
        pub path: String,
        pub authority: String,
        pub headers: Vec<(String, String)>,
        pub body: String,
    }

    pub fn make_h3request(method: String, path: String, authority: String, headers: Vec<(String, String)>, body: String) -> H3Request {
        H3Request { method, path, authority, headers, body }
    }

    /// An HTTP/3 response (headers exclude :status).
    pub struct H3Response {
        pub status: i64,
        pub headers: Vec<(String, String)>,
        pub body: String,
    }

    pub fn make_h3response(status: i64, headers: Vec<(String, String)>, body: String) -> H3Response {
        H3Response { status, headers, body }
    }

    /// Command protocol for pooled per-connection HTTP/3 request worker actors.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H3WkCmd {
        H3WkRun(i64, bool, String, bool),
        H3WkPooled,
        H3WkStop,
    }

    /// Control protocol of HTTP/3 server and client helper actors. H3Charge asks a server connection
    /// actor to reserve n buffered request-body bytes for the sending stream (n <= 0 releases, unanswered).
    #[derive(Debug, Clone, PartialEq)]
    pub enum H3Ctl {
        H3Stop(Pid<H3Ack>, i64),
        H3StopDeadline(Pid<H3Ack>, i64, i64),
        H3GoawaySeen(i64),
        H3PeerSettings(i64, i64),
        H3QpackEncBytes(String),
        H3QpackDecBytes(String),
        H3QpackEncReq(Pid<H3Ack>, i64, i64, Vec<(String, String)>),
        H3QpackDecReq(Pid<H3Ack>, i64, i64, String),
        H3QpackCancel(i64),
        H3QpackStats(Pid<H3Ack>, i64),
        H3Query(Pid<H3Ack>, i64),
        H3Polling(Pid<H3Ack>, i64),
        H3Claim(Pid<H3Ack>, i64, i64),
        H3Charge(Pid<H3Ack>, i64, i64),
        H3WkDone(Pid<H3WkCmd>, i64, bool),
    }

    /// Replies to H3Ctl RPCs.
    #[derive(Debug, Clone, PartialEq)]
    pub enum H3Ack {
        H3Ok(i64, i64),
        H3EncReply(i64, String),
        H3DecReply(i64, Option<Vec<(String, String)>>, i64),
        H3Pair(i64, i64, i64),
    }

    /// Running HTTP/3 server handle.
    pub struct H3Server {
        pub lst: q::Quiclistener,
        pub pid: Pid<H3Ctl>,
        pub port: i64,
    }

    pub fn make_h3server(lst: q::Quiclistener, pid: Pid<H3Ctl>, port: i64) -> H3Server {
        H3Server { lst, pid, port }
    }

    /// Connected HTTP/3 client handle: QUIC connection, control stream id, helper actor, authority, and QPACK flag.
    pub struct H3Client {
        pub conn: q::Quicconn,
        pub ctl_sid: i64,
        pub ctl: Pid<H3Ctl>,
        pub host: String,
        pub qpack: bool,
    }

    pub fn make_h3client(conn: q::Quicconn, ctl_sid: i64, ctl: Pid<H3Ctl>, host: String, qpack: bool) -> H3Client {
        H3Client { conn, ctl_sid, ctl, host, qpack }
    }

    /// Our SETTINGS: QPACK table capacity & blocked stream cap, 64 KiB field sections, plus one grease pair.
    // local
    fn our_settings(qcap: i64, qblocked: i64) -> H3Frame {
        acr_h3::H3Frame::H3Settings(vec![cons(1, qcap), cons(7, qblocked), cons(6, 65536), cons(64, 7)])
    }

    /// Control stream preface: stream type 0x00, SETTINGS, then a reserved frame receivers must skip.
    // local
    fn control_preface(qcap: i64, qblocked: i64) -> String {
        concat(bytes_byte(0), h3_encode_frame(our_settings(qcap, qblocked)), h3_encode_frame(acr_h3::H3Frame::H3Unknown(33, "grease")))
    }

    /// Lowercase ASCII header names (RFC 9114 Section 4.2 requires lowercase field names).
    // local
    fn lower_loop(s: String, i: i64, acc: Vec<String>) -> String {
        if (i >= s.len()) {
            bytes_concat(reverse(acc))
        } else {
            let c = al_at(s, i);
            lower_loop(s, al_wrap((i + 1)), cons(bytes_byte((if ((c >= 65) && (c <= 90)) { al_wrap((c + 32)) } else { c })), acc))
        }
    }

    /// Lowercase every header name.
    // local
    fn lower_headers(hs: Vec<(String, String)>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if hs.is_none() {
            reverse(acc)
        } else {
            lower_headers(tail(hs), cons(cons(lower_loop(head(head(hs)), 0, None), tail(head(hs))), acc))
        }
    }

    /// True for an RFC 9110 tchar that may appear in an HTTP/3 field name: lowercase letters, digits and
    /// !#$%&'*+-.^_`|~ (uppercase is malformed in HTTP/3, RFC 9114 Section 4.2).
    // local
    fn tchar_lower(c: i64) -> bool {
        (
            ((c >= 97) && (c <= 122)) ||
            (
                ((c >= 48) && (c <= 57)) ||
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
                                        (
                                            (c == 42) ||
                                            (
                                                (c == 43) ||
                                                (
                                                    (c == 45) ||
                                                    ((c == 46) || ((c == 94) || ((c == 95) || ((c == 96) || ((c == 124) || (c == 126))))))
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

    /// True when s[i..] is non-empty and made only of lowercase tchar bytes (an RFC 9110 token).
    // local
    fn token_lower(s: String, i: i64) -> bool {
        if (i >= s.len()) {
            (i > 0)
        } else if al_truthy(&(tchar_lower(al_at(s, i)))) {
            token_lower(s, al_wrap((i + 1)))
        } else {
            None
        }
    }

    /// True for any RFC 9110 tchar byte (including uppercase letters, used to validate :method).
    // local
    fn tchar(c: i64) -> bool {
        (if ((c >= 65) && (c <= 90)) { true } else { tchar_lower(c) })
    }

    /// True when s[i..] is non-empty and made only of RFC 9110 tchar bytes.
    // local
    fn token_ok(s: String, i: i64) -> bool {
        if (i >= s.len()) {
            (i > 0)
        } else if al_truthy(&(tchar(al_at(s, i)))) {
            token_ok(s, al_wrap((i + 1)))
        } else {
            None
        }
    }

    /// True for an ASCII letter (A-Z or a-z).
    // local
    fn alpha_p(c: i64) -> bool {
        (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
    }

    /// True when s[i..] matches RFC 3986 Section 3.1 scheme tail characters (ALPHA / DIGIT / "+" / "-" / ".").
    // local
    fn scheme_tail(s: String, i: i64) -> bool {
        if (i >= s.len()) {
            true
        } else {
            let c = al_at(s, i);
            if (al_truthy(&(alpha_p(c))) || ((c >= 48) && (c <= 57)) || (c == 43) || (c == 45) || (c == 46)) {
                scheme_tail(s, al_wrap((i + 1)))
            } else {
                None
            }
        }
    }

    /// True when s is a valid RFC 3986 URI scheme.
    // local
    fn scheme_ok(s: String) -> bool {
        if (s.len() > 0) {
            (if al_truthy(&(alpha_p(al_at(s, 0)))) { scheme_tail(s, 1) } else { None })
        } else {
            None
        }
    }

    /// True when s contains ASCII space or horizontal tab.
    // local
    fn has_ws(s: String) -> bool {
        ((bytes_find_byte(s, 0, 32) >= 0) || (bytes_find_byte(s, 0, 9) >= 0))
    }

    /// True when s is a well-formed RFC 9114 Section 4.3.1 :authority or host value (non-empty host[:port]).
    // local
    fn authority_ok(s: String) -> bool {
        (if (s.len() > 0) { h1x::valid_host_value_p(s) } else { None })
    }

    /// True when validated authority a carries an explicit ":port" suffix (RFC 9114 Section 4.4 CONNECT).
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

    /// True when n is a valid field name: a lowercase token, or ':' followed by one for pseudo-headers.
    // local
    fn name_ok(n: String) -> bool {
        if al_truthy(&(pseudo_p(n))) {
            if (n.len() > 1) {
                token_lower((&n[1..n.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */), 0)
            } else {
                None
            }
        } else {
            token_lower(n, 0)
        }
    }

    /// True for a byte allowed in a field value: HTAB, SP, VCHAR or obs-text (RFC 9110 Section 5.5).
    // local
    fn value_byte(b: i64) -> bool {
        ((b == 9) || (((b >= 32) && (b <= 126)) || (b >= 128)))
    }

    /// True when s[i..] holds only field value bytes.
    // local
    fn value_bytes(s: String, i: i64) -> bool {
        if (i >= s.len()) {
            true
        } else if al_truthy(&(value_byte(al_at(s, i)))) {
            value_bytes(s, al_wrap((i + 1)))
        } else {
            None
        }
    }

    /// True when b is SP or HTAB.
    // local
    fn ows_byte(b: i64) -> bool {
        ((b == 32) || (b == 9))
    }

    /// True when s is not a valid field-content sequence: a control byte (NUL, CR, LF and other CTLs, DEL)
    /// or leading/trailing SP/HTAB makes the field malformed (RFC 9114 Sections 4.2 and 10.3).
    // local
    fn has_ctl(s: String) -> bool {
        if (!(al_truthy(&(value_bytes(s, 0))))) {
            true
        } else {
            if (s.len() > 0) {
                al_or(ows_byte(al_at(s, 0)), || ows_byte(al_at(s, al_wrap((s.len() - 1)))))
            } else {
                None
            }
        }
    }

    /// True when field names are lowercase RFC 9110 tokens, every value is valid field-content and every
    /// pseudo-header precedes the regular fields.
    // local
    fn fields_valid(fs: Vec<(String, String)>, seen_regular: bool) -> bool {
        if fs.is_none() {
            true
        } else {
            let n = head(head(fs));
            let pseudo = pseudo_p(n);
            if ((!al_truthy(&(name_ok(n)))) || al_truthy(&(has_ctl(tail(head(fs)))))) {
                None
            } else if (al_truthy(&(pseudo)) && al_truthy(&(seen_regular))) {
                None
            } else {
                fields_valid(tail(fs), (if al_truthy(&(seen_regular)) { seen_regular } else { (!al_truthy(&(pseudo))) }))
            }
        }
    }

    /// True for a pseudo-header field name (leading colon).
    // local
    fn pseudo_p(n: String) -> bool {
        ((n.len() > 0) && (al_at(n, 0) == 58))
    }

    /// True for connection-specific fields that make an HTTP/3 message malformed (RFC 9114 Section 4.2);
    /// te is allowed only with the value "trailers".
    // local
    fn conn_specific(n: String, v: String) -> bool {
        (
            (n == "connection") ||
            (
                (n == "keep-alive") ||
                (
                    (n == "proxy-connection") ||
                    ((n == "transfer-encoding") || ((n == "upgrade") || ((n == "te") && (!(v == "trailers")))))
                )
            )
        )
    }

    /// True when every pseudo-header is one of allowed and appears once, no connection-specific field is present,
    /// and te: trailers appears at most once (RFC 9114 Sections 4.2 and 4.3).
    // local
    fn fields_allowed(fs: Vec<(String, String)>, allowed: Vec<String>, seen: Vec<String>) -> bool {
        if fs.is_none() {
            true
        } else {
            let n = head(head(fs));
            if al_truthy(&(conn_specific(n, tail(head(fs))))) {
                None
            } else if (n == "te") {
                if (!((member("te", seen)).is_none())) {
                    None
                } else {
                    fields_allowed(tail(fs), allowed, cons("te", seen))
                }
            } else if al_truthy(&(pseudo_p(n))) {
                if ((member(n, allowed)).is_none() || (!((member(n, seen)).is_none()))) {
                    None
                } else {
                    fields_allowed(tail(fs), allowed, cons(n, seen))
                }
            } else {
                fields_allowed(tail(fs), allowed, seen)
            }
        }
    }

    /// Number of fields named name.
    // local
    fn count_field(fs: Vec<(String, String)>, name: String, acc: i64) -> i64 {
        if fs.is_none() {
            acc
        } else {
            count_field(tail(fs), name, (if (head(head(fs)) == name) { al_wrap((acc + 1)) } else { acc }))
        }
    }

    /// True when :authority and host headers (when present) are valid and consistent (RFC 9114 Section 4.3.1).
    // local
    fn host_authority_ok(fs: Vec<(String, String)>) -> bool {
        let ac = count_field(fs, ":authority", 0);
        let hc = count_field(fs, "host", 0);
        let au = h3_header_get(fs, ":authority");
        let ho = h3_header_get(fs, "host");
        if (hc <= 1) {
            if al_truthy(&((if (ac == 0) { true } else { authority_ok(au) }))) {
                if (hc == 0) {
                    true
                } else {
                    if al_truthy(&(authority_ok(ho))) {
                        ((ac == 0) || (lower_loop(au, 0, None) == lower_loop(ho, 0, None)))
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// True when :path is valid for the request scheme and method (RFC 9114 Section 4.3.1).
    // local
    fn path_ok(m: String, sc: String, p: String) -> bool {
        let sl = lower_loop(sc, 0, None);
        (
            (p.len() > 0) &&
            (
                (!al_truthy(&(has_ws(p)))) &&
                (
                    (!((sl == "http") || (sl == "https"))) ||
                    ((al_at(p, 0) == 47) || ((m == "OPTIONS") && (p == "*")))
                )
            )
        )
    }

    /// True for a well-formed request header section: valid names/values, only request pseudo-headers, each at
    /// most once, valid :method token, consistent :authority/host, and :scheme plus :path for every method but CONNECT.
    // local
    fn request_fields_ok(fs: Vec<(String, String)>) -> bool {
        let m = h3_header_get(fs, ":method");
        let sc = h3_header_get(fs, ":scheme");
        let p = h3_header_get(fs, ":path");
        if al_truthy(&(fields_valid(fs, None))) {
            if al_truthy(&(fields_allowed(fs, vec![":method", ":scheme", ":authority", ":path"], None))) {
                if al_truthy(&(token_ok(m, 0))) {
                    if al_truthy(&(host_authority_ok(fs))) {
                        if (m == "CONNECT") {
                            if (count_field(fs, ":scheme", 0) == 0) {
                                if (count_field(fs, ":path", 0) == 0) {
                                    if (count_field(fs, ":authority", 0) == 1) {
                                        has_port_p(h3_header_get(fs, ":authority"))
                                    } else {
                                        None
                                    }
                                } else {
                                    None
                                }
                            } else {
                                None
                            }
                        } else {
                            (if al_truthy(&(scheme_ok(sc))) { path_ok(m, sc, p) } else { None })
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// True for a well-formed response header section: valid names and exactly one :status pseudo-header.
    // local
    fn response_fields_ok(fs: Vec<(String, String)>) -> bool {
        if al_truthy(&(fields_valid(fs, None))) {
            if al_truthy(&(fields_allowed(fs, vec![":status"], None))) {
                (count_field(fs, ":status", 0) == 1)
            } else {
                None
            }
        } else {
            None
        }
    }

    /// True when a decoded trailer section is well formed: valid names, no pseudo-headers, no
    /// connection-specific fields, and no forbidden framing/routing trailers (RFC 9114 Section 4.1, RFC 9110 Section 6.5.1).
    // local
    fn trailers_fields_ok(fs: Option<Vec<(String, String)>>) -> bool {
        if (!fs.is_none()) {
            if al_truthy(&(fields_valid(fs, None))) {
                if al_truthy(&(fields_allowed(fs, None, None))) {
                    (
                        (count_field(fs, "content-length", 0) == 0) &&
                        ((count_field(fs, "host", 0) == 0) && (count_field(fs, "te", 0) == 0))
                    )
                } else {
                    None
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Regular (non-pseudo) fields in order.
    // local
    fn regular_fields(fs: Vec<(String, String)>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if fs.is_none() {
            reverse(acc)
        } else {
            regular_fields(tail(fs), (if al_truthy(&(pseudo_p(head(head(fs))))) { acc } else { cons(head(fs), acc) }))
        }
    }

    /// Split DATA bodies into frames of at most 16 KiB (zero-copy fast path for <= 16 KiB).
    // local
    fn data_frames(body: String, off: i64, acc: Vec<H3Frame>) -> Vec<H3Frame> {
        if ((off == 0) && (body.len() == 0)) {
            None
        } else if ((off == 0) && (body.len() <= 16384)) {
            vec![acr_h3::H3Frame::H3Data(body)]
        } else if (off >= body.len()) {
            reverse(acc)
        } else {
            let e = (if (al_wrap((off + 16384)) < body.len()) { al_wrap((off + 16384)) } else { body.len() });
            data_frames(body, e, cons(
                acr_h3::H3Frame::H3Data((&body[off..e] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                acc
            ))
        }
    }

    /// Parse a decimal string of 1..18 digits, or -1.
    // local
    fn parse_dec(s: String, i: i64, acc: i64) -> i64 {
        if ((s.len() == 0) || (s.len() > 18)) {
            -1
        } else if (i >= s.len()) {
            acc
        } else if ((al_at(s, i) >= 48) && (al_at(s, i) <= 57)) {
            parse_dec(s, al_wrap((i + 1)), al_wrap((al_wrap((acc * 10)) + al_wrap((al_at(s, i) - 48)))))
        } else {
            -1
        }
    }

    /// True when content-length appears at most once with a decimal value that (when check) equals the
    /// received body length; duplicate, empty or non-numeric values are malformed.
    // local
    fn length_ok(fields: Vec<(String, String)>, n: i64, check: bool) -> bool {
        let k = count_field(fields, "content-length", 0);
        if (k == 0) {
            true
        } else if (k > 1) {
            None
        } else {
            let v = parse_dec(h3_header_get(fields, "content-length"), 0, 0);
            ((v >= 0) && ((!al_truthy(&(check))) || (v == n)))
        }
    }

    /// Parse a three-digit :status value in 100..599, or -1.
    // local
    fn parse_status(s: String) -> i64 {
        if (!(s.len() == 3)) {
            -1
        } else {
            let a = al_wrap((al_at(s, 0) - 48));
            let b = al_wrap((al_at(s, 1) - 48));
            let c = al_wrap((al_at(s, 2) - 48));
            if ((a < 1) || (a > 5) || (b < 0) || (b > 9) || (c < 0) || (c > 9)) {
                -1
            } else {
                al_wrap((al_wrap((a * 100)) + al_wrap((al_wrap((b * 10)) + c))))
            }
        }
    }

    /// Preserve connection-level framing errors without allocating a frame list.
    pub struct H3Parsed {
        pub code: i64,
        pub fields: Vec<(String, String)>,
        pub status: i64,
        pub body: String,
    }

    pub fn make_h3parsed(code: i64, fields: Vec<(String, String)>, status: i64, body: String) -> H3Parsed {
        H3Parsed { code, fields, status, body }
    }

    /// Bound work on frames that make no progress on headers or body bytes.
    // local
    fn ignorable_frame_limit() -> i64 {
        8192
    }

    /// Maximum interim 1xx HEADERS frames accepted on one response stream (matches HTTP/1.1).
    // local
    fn interim_limit() -> i64 {
        8
    }

    /// Charge empty DATA and extensions only, after checking for forbidden frame types.
    // local
    fn ignorable_frame(ft: i64, n: i64) -> bool {
        if (ft == 0) {
            (n == 0)
        } else {
            (!(ft == 1))
        }
    }

    /// Connection-level error for a prohibited type or truncated frame header/payload.
    // local
    fn message_frame_error(ft: i64, valid: bool, response: bool) -> i64 {
        if (ft == 5) {
            if al_truthy(&(response)) {
                264
            } else {
                261
            }
        } else if al_truthy(&(req_forbidden(ft))) {
            261
        } else if (!al_truthy(&(valid))) {
            262
        } else {
            0
        }
    }

    /// Verify initial headers. A valid interim response has status 1 until final headers arrive.
    // local
    fn message_status(fs: Vec<(String, String)>, response: bool) -> i64 {
        if fs.is_none() {
            -1
        } else if (!al_truthy(&(response))) {
            if al_truthy(&(request_fields_ok(fs))) {
                0
            } else {
                -1
            }
        } else if (!al_truthy(&(response_fields_ok(fs)))) {
            -1
        } else {
            let st = parse_status(h3_header_get(fs, ":status"));
            if ((st < 0) || (st == 101)) {
                -1
            } else if (st >= 200) {
                st
            } else if ((count_field(fs, "content-length", 0) > 0) || (count_field(fs, "transfer-encoding", 0) > 0)) {
                -1
            } else {
                1
            }
        }
    }

    /// Static QPACK field-section decoder adapter returning (fields . timed-out).
    // local
    fn decode_static(blk: String) -> (Option<Vec<(String, String)>>, bool) {
        cons(qpack_decode_field_section(blk), None)
    }

    /// Assemble DATA in an affine, growing buffer, with no per-frame slices or retained list cells.
    /// Negative status (-1 malformed, -2 QPACK timeout) still checks frame envelopes but stops collecting payloads.
    // local
    // !caps: !e
    // !unique: body: !strbuf
    fn message_loop(wire: String, off: i64, left: i64, interim: i64, response: bool, decode: impl Fn(String) -> (Option<Vec<(String, String)>>, bool), fs: Vec<(String, String)>, st: i64, body: Strbuf, trailers: bool) -> H3Parsed {
        if (off == wire.len()) {
            make_h3parsed(
                (if (st == -2) { -1 } else { 0 }),
                fs,
                st,
                (if (st < 0) { "" } else { strbuf_to_str(body) })
            )
        } else {
            let size = wire.len();
            let type_ok = qw::vlq_ok(wire, off, size);
            let ft = (if al_truthy(&(type_ok)) { qw::vlq_at(wire, off) } else { -1 });
            let lo = (if al_truthy(&(type_ok)) { al_wrap((off + qw::vlq_size_at(wire, off))) } else { off });
            let len_ok = (if al_truthy(&(type_ok)) { qw::vlq_ok(wire, lo, size) } else { None });
            let p = (if al_truthy(&(len_ok)) { al_wrap((lo + qw::vlq_size_at(wire, lo))) } else { off });
            let n = (if al_truthy(&(len_ok)) { qw::vlq_at(wire, lo) } else { 0 });
            let rem = (if al_truthy(&(ignorable_frame(ft, n))) { al_wrap((left - 1)) } else { left });
            let err = message_frame_error(ft, (if al_truthy(&(len_ok)) { (n <= al_wrap((size - p))) } else { None }), response);
            let end = (if (err == 0) { al_wrap((p + n)) } else { p });
            if (err > 0) {
                make_h3parsed(err, None, -1, "")
            } else if (rem < 0) {
                make_h3parsed(0, None, -1, "")
            } else if (st < 0) {
                message_loop(wire, end, rem, interim, response, decode, None, st, body, None)
            } else if (ft == 0) {
                if (fs.is_none() || al_truthy(&(trailers))) {
                    message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
                } else if (n == 0) {
                    message_loop(wire, end, rem, interim, response, decode, fs, st, body, None)
                } else {
                    message_loop(wire, end, rem, interim, response, decode, fs, st, strbuf_push_slice_bang(body, wire, p, end), None)
                }
            } else if (ft == 1) {
                if fs.is_none() {
                    let dec = decode((&wire[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    let fields = head(dec);
                    let status = (if al_truthy(&(tail(dec))) { -2 } else { message_status(fields, response) });
                    if ((status == 1) && (interim >= interim_limit())) {
                        make_h3parsed(0, None, -1, "")
                    } else {
                        message_loop(wire, end, rem, (if (status == 1) { al_wrap((interim + 1)) } else { interim }), response, decode, (if ((status < 0) || (status == 1)) { None } else { fields }), status, body, None)
                    }
                } else if (!al_truthy(&(trailers))) {
                    let dec = decode((&wire[p..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                    if al_truthy(&(tail(dec))) {
                        message_loop(wire, end, rem, interim, response, decode, None, -2, body, None)
                    } else if al_truthy(&(trailers_fields_ok(head(dec)))) {
                        message_loop(wire, end, rem, interim, response, decode, fs, st, body, true)
                    } else {
                        message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
                    }
                } else {
                    message_loop(wire, end, rem, interim, response, decode, None, -1, body, None)
                }
            } else {
                message_loop(wire, end, rem, interim, response, decode, fs, st, body, trailers)
            }
        }
    }

    /// Build a validated request, checking content-length against the assembled DATA.
    // local
    fn parsed_request(p: H3Parsed) -> Option<H3Request> {
        let fs = h3parsed_fields(p);
        let body = h3parsed_body(p);
        if (fs.is_none() || (!(al_truthy(&(length_ok(fs, body.len(), true)))))) {
            None
        } else {
            make_h3request(
                h3_header_get(fs, ":method"),
                h3_header_get(fs, ":path"),
                h3_header_get(fs, ":authority"),
                regular_fields(fs, None),
                body
            )
        }
    }

    /// Build a final response; HEAD, 204 and 304 forbid content independently of content-length.
    // local
    fn parsed_response(p: H3Parsed, head_2: bool) -> Option<H3Response> {
        let fs = h3parsed_fields(p);
        let body = h3parsed_body(p);
        let st = h3parsed_status(p);
        let no_content = (if al_truthy(&(head_2)) { head_2 } else { ((st == 204) || (st == 304)) });
        if (fs.is_none() ||
            (al_truthy(&(no_content)) && (body.len() > 0)) ||
            (!(al_truthy(&(length_ok(fs, body.len(), (!al_truthy(&(no_content))))))))) {
            None
        } else {
            make_h3response(st, regular_fields(fs, None), body)
        }
    }

    /// Parse a complete request with static QPACK, or nil on malformed or excessive framing.
    pub fn h3_parse_request(wire: String) -> Option<H3Request> {
        parsed_request(message_loop(wire, 0, ignorable_frame_limit(), 0, None, decode_static, None, 0, strbuf_new(0), None))
    }

    /// Parse a complete response with static QPACK, skipping valid interim responses.
    pub fn h3_parse_response(wire: String, head_2: bool) -> Option<H3Response> {
        parsed_response(message_loop(wire, 0, ignorable_frame_limit(), 0, true, decode_static, None, 0, strbuf_new(0), None), head_2)
    }

    /// Parse a complete response with a caller-provided QPACK decoder for both headers and trailers.
    // !caps: !e
    pub fn h3_parse_response_with(wire: String, head_2: bool, decode: impl Fn(String) -> Option<Vec<(String, String)>>) -> Option<H3Response> {
        parsed_response(message_loop(wire, 0, ignorable_frame_limit(), 0, true, (|blk: String| {
            cons(decode(blk), None)
        }), None, 0, strbuf_new(0), None), head_2)
    }

    /// Drop pseudo-headers, content-length, connection-specific, and invalid/CTL-bearing fields so
    /// the library-generated message stays well formed and immune to header injection.
    // local
    fn user_headers(hs: Vec<(String, String)>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if hs.is_none() {
            reverse(acc)
        } else {
            let n = head(head(hs));
            let v = tail(head(hs));
            user_headers(tail(hs), if (al_truthy(&(pseudo_p(n))) ||
                    (!al_truthy(&(name_ok(n)))) ||
                    al_truthy(&(has_ctl(v))) ||
                    (n == "content-length") ||
                    (n == "te") ||
                    al_truthy(&(conn_specific(n, v)))) {
                acc
            } else {
                cons(head(hs), acc)
            })
        }
    }

    /// Response header fields for r. A HEAD response sends no content (RFC 9110 8.6): a strict decimal content-length
    /// supplied by the handler is the GET length it reports; without one the body length is used when a body was
    /// supplied, and content-length is omitted for an empty body.
    // local
    fn response_fields(r: H3Response, head_2: bool) -> Vec<(String, String)> {
        let body = h3response_body(r);
        let st = h3response_status(r);
        let bare = ((st == 204) || (st == 304));
        let uhs = h3response_headers(r);
        let hcl = if al_truthy(&(head_2)) {
            parse_dec(h3_header_get(lower_headers(uhs, None), "content-length"), 0, 0)
        } else {
            -1
        };
        let cl = (if al_truthy(&(bare)) { None } else { (if (hcl >= 0) { vec![cons("content-length", hcl.to_string())] } else { (if (al_truthy(&(head_2)) && (body.len() == 0)) { None } else { vec![cons("content-length", body.len().to_string())] }) }) });
        if uhs.is_none() {
            cons(cons(":status", st.to_string()), cl)
        } else {
            append(vec![cons(":status", st.to_string())], user_headers(lower_headers(uhs, None), None), cl)
        }
    }

    /// Wire form of a response using a pre-encoded QPACK header block blk.
    // local
    fn response_wire_blk(r: H3Response, head_2: bool, blk: String) -> String {
        let st = h3response_status(r);
        h3_encode_frames(cons(
            acr_h3::H3Frame::H3Headers(blk),
            if (al_truthy(&(head_2)) || (st == 204) || (st == 304)) {
                None
            } else {
                data_frames(h3response_body(r), 0, None)
            }
        ))
    }

    /// Wire form of a response using static-only QPACK encoding.
    // local
    fn response_wire(r: H3Response, head_2: bool) -> String {
        response_wire_blk(r, head_2, qpack_encode_field_section(response_fields(r, head_2)))
    }

    /// H3 connection error for the first frame that may not appear on a request stream (RFC 9114 Sections
    /// 7.1, 7.2): HTTP/2-only types (0x02, 0x06, 0x08, 0x09) and control-only frames (CANCEL_PUSH,
    /// SETTINGS, GOAWAY, MAX_PUSH_ID) are H3_FRAME_UNEXPECTED (261), as is a client's PUSH_PROMISE; a
    /// server's PUSH_PROMISE is H3_ID_ERROR (264) since push is never enabled, and a frame truncated by the
    /// end of the stream is H3_FRAME_ERROR (262). Budget exhaustion is stream-local, so returns 0.
    // local
    fn request_frame_code(s: String, off: i64, from_server: bool, left: i64) -> i64 {
        if (off == s.len()) {
            0
        } else {
            with_vlq_pair(t1(l1), s, off, {
                let ft = (if t1.is_none() { -1 } else { head(t1) });
                let err = message_frame_error(ft, ((!l1.is_none()) && (head(l1) <= al_wrap((s.len() - tail(l1))))), from_server);
                if ((err > 0) || l1.is_none()) {
                    err
                } else if (!(al_truthy(&(ignorable_frame(ft, head(l1)))))) {
                    request_frame_code(s, al_wrap((tail(l1) + head(l1))), from_server, left)
                } else if (left == 0) {
                    0
                } else {
                    request_frame_code(s, al_wrap((tail(l1) + head(l1))), from_server, al_wrap((left - 1)))
                }
            })
        }
    }

    /// Frame types never allowed on a request stream (RFC 9114 Section 7.2): reserved HTTP/2 types, SETTINGS,
    /// PUSH_PROMISE, GOAWAY and MAX_PUSH_ID.
    // local
    fn req_forbidden(ft: i64) -> bool {
        (((ft >= 2) && (ft <= 9)) || (ft == 13))
    }

    /// Test hook: the H3 connection error for a complete request (from-server nil) or response stream, or 0.
    pub fn h3_request_frame_check(wire: String, from_server: bool) -> i64 {
        request_frame_code(wire, 0, from_server, ignorable_frame_limit())
    }

    /// Incremental response scan for the wire/body caps. Negative ft marks start (-1), a framing error (-2),
    /// or an exhausted frame budget (-3). hb holds a split header; left counts ignorable frame slots; hdrs
    /// counts HEADERS frames and phase tracks DATA/trailers (0 before DATA, 1 after DATA, 2 after trailers).
    pub struct H3Scan {
        pub ft: i64,
        pub rem: i64,
        pub data: i64,
        pub hb: String,
        pub left: i64,
        pub hdrs: i64,
        pub phase: i64,
    }

    pub fn make_h3scan(ft: i64, rem: i64, data: i64, hb: String, left: i64, hdrs: i64, phase: i64) -> H3Scan {
        H3Scan { ft, rem, data, hb, left, hdrs, phase }
    }

    /// Advance the response byte counter without per-frame allocations. Only a split header needs copying.
    // local
    fn scan_chunk_loop(s: String, i: i64, ft: i64, rem: i64, n: i64, hb: String, left: i64, hdrs: i64, phase: i64) -> H3Scan {
        if ((i >= s.len()) || (ft <= -2)) {
            make_h3scan(ft, rem, n, hb, left, hdrs, phase)
        } else if (rem > 0) {
            let k = (if (rem < al_wrap((s.len() - i))) { rem } else { al_wrap((s.len() - i)) });
            scan_chunk_loop(s, al_wrap((i + k)), ft, al_wrap((rem - k)), (if (ft == 0) { al_wrap((n + k)) } else { n }), "", left, hdrs, phase)
        } else {
            let carry = hb.len();
            let start = (if (carry == 0) { i } else { 0 });
            let end = (if (al_wrap((i + 16)) < s.len()) { al_wrap((i + 16)) } else { s.len() });
            let b = if (carry == 0) {
                s
            } else {
                concat(hb, (&s[i..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
            };
            let type_ok = qw::vlq_ok(b, start, b.len());
            let ty = (if al_truthy(&(type_ok)) { qw::vlq_at(b, start) } else { -1 });
            let lo = (if al_truthy(&(type_ok)) { al_wrap((start + qw::vlq_size_at(b, start))) } else { start });
            let len_ok = (if al_truthy(&(type_ok)) { qw::vlq_ok(b, lo, b.len()) } else { None });
            if (al_truthy(&(req_forbidden(ty))) || ((!al_truthy(&(len_ok))) && (al_wrap((b.len() - lo)) >= 8))) {
                make_h3scan(-2, 0, n, "", left, hdrs, phase)
            } else if al_truthy(&(len_ok)) {
                let next = al_wrap((lo + qw::vlq_size_at(b, lo)));
                let size = qw::vlq_at(b, lo);
                let slots = (if al_truthy(&(ignorable_frame(ty, size))) { al_wrap((left - 1)) } else { left });
                let hdr_over = (if (ty == 1) { (if (phase == 0) { (hdrs >= al_wrap((interim_limit() + 2))) } else { (if (phase == 1) { None } else { true }) }) } else { (if ((ty == 0) && (phase == 0)) { (hdrs > al_wrap((interim_limit() + 1))) } else { None }) });
                let nhdrs = (if (ty == 1) { al_wrap((hdrs + 1)) } else { hdrs });
                let nphase = (if ((ty == 1) && (phase == 1)) { 2 } else { (if ((ty == 0) && (phase == 0) && (hdrs > 0)) { 1 } else { phase }) });
                if ((slots < 0) || al_truthy(&(hdr_over))) {
                    make_h3scan(-3, 0, n, "", 0, nhdrs, nphase)
                } else {
                    scan_chunk_loop(s, (if (carry == 0) { next } else { al_wrap((i + al_wrap((next - carry)))) }), ty, size, n, "", slots, nhdrs, nphase)
                }
            } else {
                make_h3scan(
                    ft,
                    0,
                    n,
                    concat(hb, (&s[i..s.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)),
                    left,
                    hdrs,
                    phase
                )
            }
        }
    }

    /// Count DATA while receiving, so over-cap responses can be refused before FIN.
    // local
    fn scan_chunk(sc: H3Scan, s: String, i: i64) -> H3Scan {
        scan_chunk_loop(s, i, h3scan_ft(sc), h3scan_rem(sc), h3scan_data(sc), h3scan_hb(sc), h3scan_left(sc), h3scan_hdrs(sc), h3scan_phase(sc))
    }

    /// Test hook: DATA bytes counted across chunks, -1 for a bad header, or -2 for frame-budget exhaustion.
    pub fn h3_scan_data_bytes(chunks: Vec<String>) -> i64 {
        let sc = scan_all(make_h3scan(-1, 0, 0, "", ignorable_frame_limit(), 0, 0), chunks);
        let ft = h3scan_ft(sc);
        if (ft == -3) {
            -2
        } else if (ft == -2) {
            -1
        } else {
            h3scan_data(sc)
        }
    }

    /// Scan every chunk in order.
    // local
    fn scan_all(sc: H3Scan, cs: Vec<String>) -> H3Scan {
        if cs.is_none() {
            sc
        } else {
            scan_all(scan_chunk(sc, head(cs), 0), tail(cs))
        }
    }

    /// Scan a response stream as chunks arrive. Pass FIN or bad framing to the final parser but report the
    /// ignorable-frame budget, byte caps (64 MiB raw or cap + 128 KiB) and deadline separately.
    // local
    // !caps: (!io !actors)
    fn read_response(c: q::Quicconn, sid: i64, acc: Vec<String>, total: i64, sc: H3Scan, fin: bool, cap: i64, deadline: i64) -> (Symbol, String) {
        let left = al_wrap(al_div(al_wrap((deadline - sys_time_ns())), 1000000));
        let raw = if ((cap >= 0) && (cap < al_wrap((67108864 - 131072)))) {
            al_wrap((cap + 131072))
        } else {
            67108864
        };
        if (h3scan_ft(sc) == -3) {
            cons(sym("frame-budget"), "")
        } else if ((!(h3scan_ft(sc) == -2)) && ((total > raw) || ((cap >= 0) && (h3scan_data(sc) > cap)))) {
            cons(sym("too-large"), "")
        } else if (al_truthy(&(fin)) || (h3scan_ft(sc) == -2)) {
            cons(sym("ok"), (if tail(acc).is_none() { head(acc) } else { bytes_concat(reverse(acc)) }))
        } else if (left <= 0) {
            cons(sym("timeout"), "")
        } else {
            let r = q::quic_stream_recv(c, sid, (if (left < 5000) { left } else { 5000 }));
            if r.is_none() {
                cons(sym("transport"), "")
            } else {
                read_response(c, sid, cons(head(r), acc), al_wrap((total + head(r).len())), scan_chunk(sc, head(r), 0), tail(r), cap, deadline)
            }
        }
    }

    /// Abort only this stream, then drain for up to 10 s to return connection credit and collect the stream state.
    // local
    // !caps: (!io !actors)
    fn cancel_stream(c: q::Quicconn, sid: i64, code: i64) -> bool {
        q::quic_stream_abort(c, sid, code);
        spawn(
            (|| {
                drain_until(c, sid, al_wrap((sys_time_ns() + 10000000000)))
            }),
            None
        );
        true
    }

    /// Look up setting identifier k in decoded SETTINGS pairs, returning defval when absent.
    // local
    fn setting_val(ps: Vec<(i64, i64)>, k: i64, defval: i64) -> i64 {
        if ps.is_none() {
            defval
        } else if (head(head(ps)) == k) {
            tail(head(ps))
        } else {
            setting_val(tail(ps), k, defval)
        }
    }

    /// Outcome of examining a frame at off in a control stream buffer: code 0 means more data is needed, 1
    /// means one frame was consumed (next offset, GOAWAY id or -1, SETTINGS flag, peer QPACK cap & blocked),
    /// and any code >= 256 is the H3 error to close the connection with.
    pub struct H3CtlStep {
        pub code: i64,
        pub next: i64,
        pub goaway: i64,
        pub settings: bool,
        pub qcap: i64,
        pub qblk: i64,
    }

    pub fn make_h3ctlstep(code: i64, next: i64, goaway: i64, settings: bool, qcap: i64, qblk: i64) -> H3CtlStep {
        H3CtlStep { code, next, goaway, settings, qcap, qblk }
    }

    /// Largest control stream buffer kept while waiting for a frame to complete (64 KiB).
    // local
    fn ctl_buf_max() -> i64 {
        65536
    }

    /// H3 error for a complete control frame at off that failed to decode: malformed SETTINGS is
    /// H3_SETTINGS_ERROR, other malformed known frames H3_FRAME_ERROR and reserved HTTP/2 or
    /// PUSH_PROMISE types H3_FRAME_UNEXPECTED, all preceded by the SETTINGS-first rule.
    // local
    fn bad_ctl_code(buf: String, off: i64, got: bool) -> i64 {
        let t1 = q::quic_vlq_decode(buf, off);
        let ft = (if t1.is_none() { -1 } else { head(t1) });
        if (ft == 4) {
            if al_truthy(&(got)) {
                261
            } else {
                265
            }
        } else if (!al_truthy(&(got))) {
            266
        } else if ((ft == 3) || (ft == 7) || (ft == 13)) {
            262
        } else {
            261
        }
    }

    /// Declared payload length of the frame at off in buf, or -1 while its header is incomplete.
    // local
    fn declared_len(buf: String, off: i64) -> i64 {
        with_vlq_pair(t1(l1), buf, off, (if l1.is_none() { -1 } else { head(l1) }))
    }

    /// Apply the control stream rules (RFC 9114 Sections 5.2, 6.2.1, 7.2, 9) to the frame at off in buf.
    // local
    fn control_next(buf: String, off: i64, got: bool, client: bool, last: i64) -> H3CtlStep {
        let st = frame_status(buf, off);
        if (st < 0) {
            make_h3ctlstep(262, 0, -1, None, 0, 0)
        } else if (declared_len(buf, off) > ctl_buf_max()) {
            make_h3ctlstep(263, 0, -1, None, 0, 0)
        } else if (st == 0) {
            if (al_wrap((buf.len() - off)) > al_wrap((ctl_buf_max() + 16))) {
                make_h3ctlstep(263, 0, -1, None, 0, 0)
            } else {
                make_h3ctlstep(0, 0, -1, None, 0, 0)
            }
        } else {
            let r = frame_at(buf, off);
            if r.is_none() {
                make_h3ctlstep(bad_ctl_code(buf, off, got), 0, -1, None, 0, 0)
            } else {
                let nx = tail(r);
                match head(r) {
                    acr_h3::H3Frame::H3Settings(ps) => {
                        if al_truthy(&(got)) {
                            make_h3ctlstep(261, 0, -1, None, 0, 0)
                        } else {
                            make_h3ctlstep(1, nx, -1, true, setting_val(ps, 1, 0), setting_val(ps, 7, 0))
                        }
                    }
                    acr_h3::H3Frame::H3Goaway(id) => {
                        if (!al_truthy(&(got))) {
                            make_h3ctlstep(266, 0, -1, None, 0, 0)
                        } else if ((al_truthy(&(client)) && (!((id & 3) == 0))) || ((last >= 0) && (id > last))) {
                            make_h3ctlstep(264, 0, -1, None, 0, 0)
                        } else {
                            make_h3ctlstep(1, nx, id, None, 0, 0)
                        }
                    }
                    acr_h3::H3Frame::H3Unknown(_, _) => {
                        if al_truthy(&(got)) {
                            make_h3ctlstep(1, nx, -1, None, 0, 0)
                        } else {
                            make_h3ctlstep(266, 0, -1, None, 0, 0)
                        }
                    }
                    acr_h3::H3Frame::H3MaxPushId(_) => {
                        if (!al_truthy(&(got))) {
                            make_h3ctlstep(266, 0, -1, None, 0, 0)
                        } else if al_truthy(&(client)) {
                            make_h3ctlstep(261, 0, -1, None, 0, 0)
                        } else {
                            make_h3ctlstep(1, nx, -1, None, 0, 0)
                        }
                    }
                    acr_h3::H3Frame::H3CancelPush(_) => {
                        if al_truthy(&(got)) {
                            make_h3ctlstep(1, nx, -1, None, 0, 0)
                        } else {
                            make_h3ctlstep(266, 0, -1, None, 0, 0)
                        }
                    }
                    _ => {
                        make_h3ctlstep((if al_truthy(&(got)) { 261 } else { 266 }), 0, -1, None, 0, 0)
                    }
                }
            }
        }
    }

    /// Fold control-next over buf by offset (zero per-frame copies), returning the first H3 error code or 0.
    // local
    fn ctl_check(buf: String, off: i64, got: bool, client: bool, last: i64) -> i64 {
        let s = control_next(buf, off, got, client, last);
        if (h3ctlstep_code(s) == 1) {
            ctl_check(buf, h3ctlstep_next(s), (if al_truthy(&(got)) { got } else { h3ctlstep_settings(s) }), client, (if (h3ctlstep_goaway(s) >= 0) { h3ctlstep_goaway(s) } else { last }))
        } else {
            h3ctlstep_code(s)
        }
    }

    /// Test hook: run the control stream rules a server applies to a client's control stream bytes
    /// (after the stream type); returns the H3 error code the connection would close with, or 0.
    pub fn h3_control_check(buf: String) -> i64 {
        ctl_check(buf, 0, None, None, -1)
    }

    /// Test hook: the control stream rules a client applies to a server's control stream bytes.
    pub fn h3_control_check_client(buf: String) -> i64 {
        ctl_check(buf, 0, None, true, -1)
    }

    /// H3 error for a new peer unidirectional stream of type ty given the critical types already seen:
    /// push streams and duplicate control/QPACK streams are H3_STREAM_CREATION_ERROR (259), else 0.
    pub fn h3_uni_check(claimed: Vec<i64>, ty: i64) -> i64 {
        if (ty == 1) {
            259
        } else if (((ty == 0) || (ty == 2) || (ty == 3)) && (!((member(ty, claimed)).is_none()))) {
            259
        } else {
            0
        }
    }

    /// True while the QUIC connection is still open (a closed or vanished connection ends reads quietly).
    // local
    // !caps: (!io !actors)
    fn conn_open(c: q::Quicconn) -> bool {
        let st = q::quic_stats(c);
        ((!st.is_none()) && (q::quicstats_state(st) < 2))
    }

    /// A critical stream ended: close with H3_CLOSED_CRITICAL_STREAM unless the connection is already closing.
    // local
    // !caps: (!io !actors)
    fn critical_closed(c: q::Quicconn) -> Symbol {
        if al_truthy(&(conn_open(c))) {
            q::quic_close(c, 260, "critical stream closed");
            sym("error")
        } else {
            sym("closed")
        }
    }

    /// Bytes required before the leading control frame in buf can decode: exact header + payload length
    /// once both QUIC varints arrive, -2 if declared length exceeds ctl-buf-max, or -1 on invalid varint.
    // local
    fn ctl_frame_need(buf: String) -> i64 {
        let n = buf.len();
        if (n == 0) {
            2
        } else {
            let t1 = q::quic_vlq_decode(buf, 0);
            if t1.is_none() {
                let ts = al_wrap((1 << ((al_at(buf, 0) >> 6) & 63)));
                if (ts > n) {
                    al_wrap((ts + 1))
                } else {
                    -1
                }
            } else {
                let p1 = tail(t1);
                if (p1 >= n) {
                    al_wrap((p1 + 1))
                } else {
                    let l1 = q::quic_vlq_decode(buf, p1);
                    if l1.is_none() {
                        let ls = al_wrap((1 << ((al_at(buf, p1) >> 6) & 63)));
                        if (al_wrap((p1 + ls)) > n) {
                            al_wrap((p1 + ls))
                        } else {
                            -1
                        }
                    } else {
                        let plen = head(l1);
                        if (plen > ctl_buf_max()) {
                            -2
                        } else {
                            al_wrap((tail(l1) + plen))
                        }
                    }
                }
            }
        }
    }

    /// Accumulate trickled control-stream chunks in O(1) per arrival without copying until have >= need,
    /// then join once and hand the complete frame buffer back to control-loop (prevents O(N^2) buffer copy DoS).
    // local
    // !caps: (!io !actors)
    fn control_fill(c: q::Quicconn, sid: i64, chunks: Vec<String>, have: i64, need: i64, got_settings: bool, owner: Pid<H3Ctl>, client: bool, last: i64) -> Symbol {
        if (have >= need) {
            let joined = (if chunks.is_none() { "" } else { (if tail(chunks).is_none() { head(chunks) } else { bytes_concat(reverse(chunks)) }) });
            let need2 = ctl_frame_need(joined);
            if (need2 == -2) {
                q::quic_close(c, 263, "control stream error");
                sym("error")
            } else if ((need2 < 0) || (have >= need2)) {
                control_loop(c, sid, joined, 0, got_settings, owner, client, last)
            } else {
                control_fill(c, sid, vec![joined], have, need2, got_settings, owner, client, last)
            }
        } else {
            let r = q::quic_stream_recv(c, sid, 30000);
            if (r.is_none() || al_truthy(&(tail(r)))) {
                critical_closed(c)
            } else if (head(r).len() == 0) {
                control_fill(c, sid, chunks, have, need, got_settings, owner, client, last)
            } else {
                let ch = head(r);
                control_fill(c, sid, cons(ch, chunks), al_wrap((have + ch.len())), need, got_settings, owner, client, last)
            }
        }
    }

    /// Read and act on a peer control stream: SETTINGS first, GOAWAY reported to owner; walks buf by offset
    /// and accumulates trickled frames in a chunk list (O(N) copies). Violations close with the H3 error;
    /// stream EOF closes with 260.
    // local
    // !caps: (!io !actors)
    fn control_loop(c: q::Quicconn, sid: i64, buf: String, off: i64, got_settings: bool, owner: Pid<H3Ctl>, client: bool, last: i64) -> Symbol {
        let s = control_next(buf, off, got_settings, client, last);
        let code = h3ctlstep_code(s);
        if (code >= 256) {
            q::quic_close(c, code, "control stream error");
            sym("error")
        } else if (code == 1) {
            if al_truthy(&(h3ctlstep_settings(s))) {
                send(owner, acr_h3::H3Ctl::H3PeerSettings(h3ctlstep_qcap(s), h3ctlstep_qblk(s)));
            }
            if (h3ctlstep_goaway(s) >= 0) {
                send(owner, acr_h3::H3Ctl::H3GoawaySeen(h3ctlstep_goaway(s)));
            }
            control_loop(c, sid, buf, h3ctlstep_next(s), (if al_truthy(&(got_settings)) { got_settings } else { h3ctlstep_settings(s) }), owner, client, (if (h3ctlstep_goaway(s) >= 0) { h3ctlstep_goaway(s) } else { last }))
        } else {
            let rem = (if (off == 0) { buf } else { (if (off >= buf.len()) { "" } else { (&buf[off..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) }) });
            let rlen = rem.len();
            let nd0 = ctl_frame_need(rem);
            if (nd0 == -2) {
                q::quic_close(c, 263, "control stream error");
                sym("error")
            } else {
                let need = (if (nd0 > rlen) { nd0 } else { al_wrap((rlen + 1)) });
                control_fill(c, sid, (if (rlen == 0) { None } else { vec![rem] }), rlen, need, got_settings, owner, client, last)
            }
        }
    }

    /// Discard the rest of an unknown unidirectional stream.
    // local
    // !caps: (!io !actors)
    fn drain_loop(c: q::Quicconn, sid: i64) -> Symbol {
        let r = q::quic_stream_recv(c, sid, 30000);
        if (r.is_none() || al_truthy(&(tail(r)))) {
            sym("done")
        } else {
            drain_loop(c, sid)
        }
    }

    /// Forward QPACK encoder (0x02) or decoder (0x03) stream bytes to owner; closing is H3_CLOSED_CRITICAL_STREAM.
    // local
    // !caps: (!io !actors)
    fn qpack_uni_loop(c: q::Quicconn, sid: i64, owner: Pid<H3Ctl>, is_enc: bool, init: String) -> Symbol {
        if (init.len() > 0) {
            send(
                owner,
                if al_truthy(&(is_enc)) {
                    acr_h3::H3Ctl::H3QpackEncBytes(init)
                } else {
                    acr_h3::H3Ctl::H3QpackDecBytes(init)
                }
            );
        }
        let r = q::quic_stream_recv(c, sid, 30000);
        if (r.is_none() || al_truthy(&(tail(r)))) {
            critical_closed(c)
        } else {
            qpack_uni_loop(c, sid, owner, is_enc, head(r))
        }
    }

    /// Ask the connection owner to register a critical stream type; returns the H3 error code (0 = ok,
    /// -1 when the owner did not answer).
    // local
    // !caps: (!io !actors)
    fn claim_type(owner: Pid<H3Ctl>, ty: i64) -> i64 {
        let tag = sys_time_ns();
        send(owner, acr_h3::H3Ctl::H3Claim(self_(), tag, ty));
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                -1
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ack::H3Ok(tg, v) if (tg == tag) => {
                        v
                    }
                    _ => None
                }
            }
        }
    }

    /// Peer unidirectional stream: dispatch on the stream type varint (at most 8 bytes; larger types
    /// are unknown and drained); control and QPACK streams are registered with the owner first.
    // local
    // !caps: (!io !actors)
    fn uni_stream(c: q::Quicconn, sid: i64, owner: Pid<H3Ctl>, buf: String, client: bool) -> Symbol {
        let ty = q::quic_vlq_decode(buf, 0);
        if (ty.is_none() && (buf.len() >= 8)) {
            drain_loop(c, sid)
        } else if ty.is_none() {
            let r = q::quic_stream_recv(c, sid, 30000);
            if (r.is_none() || (al_truthy(&(tail(r))) && (head(r).len() == 0))) {
                sym("closed")
            } else {
                uni_stream(c, sid, owner, concat(buf, head(r)), client)
            }
        } else if (head(ty) > 3) {
            drain_loop(c, sid)
        } else {
            let code = claim_type(owner, head(ty));
            let rest = (&buf[tail(ty)..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (code < 0) {
                sym("closed")
            } else if (code > 0) {
                q::quic_close(c, code, "unidirectional stream not allowed");
                sym("error")
            } else if (head(ty) == 0) {
                control_loop(c, sid, rest, 0, None, owner, client, -1)
            } else if (head(ty) == 2) {
                qpack_uni_loop(c, sid, owner, true, rest)
            } else {
                qpack_uni_loop(c, sid, owner, None, rest)
            }
        }
    }

    /// One stream blocked awaiting Required Insert Count <= decoder insert-count.
    pub struct H3QpackBlk {
        pub reply: Pid<H3Ack>,
        pub tag: i64,
        pub sid: i64,
        pub blk: String,
        pub ric: i64,
    }

    pub fn make_h3qpackblk(reply: Pid<H3Ack>, tag: i64, sid: i64, blk: String, ric: i64) -> H3QpackBlk {
        H3QpackBlk { reply, tag, sid, blk, ric }
    }

    /// Linear chunk-list accumulator for peer QPACK encoder stream bytes: buffers incomplete chunks in O(1)
    /// per arrival and flattens only once enough bytes arrive to decode or validate the next instruction.
    pub struct H3QpackEncState {
        pub tbl: qp::Qpacktable,
        pub chunks: Vec<String>,
        pub bytes: i64,
        pub need: i64,
        pub err: i64,
    }

    pub fn make_h3qpackencstate(tbl: qp::Qpacktable, chunks: Vec<String>, bytes: i64, need: i64, err: i64) -> H3QpackEncState {
        H3QpackEncState { tbl, chunks, bytes, need, err }
    }

    /// Per-connection QPACK state owned by server-conn or client-ctl.
    pub struct H3QpackCtx {
        pub local_cap: i64,
        pub local_blk: i64,
        pub enc_sid: i64,
        pub dec_sid: i64,
        pub dec_acked: i64,
        pub enc_tbl: qp::Qpacktable,
        pub dec_tbl: qp::Qpacktable,
        pub enc_chunks: Vec<String>,
        pub enc_bytes: i64,
        pub enc_need: i64,
        pub dec_buf: String,
        pub blocked: Vec<H3QpackBlk>,
    }

    pub fn make_h3qpackctx(local_cap: i64, local_blk: i64, enc_sid: i64, dec_sid: i64, dec_acked: i64, enc_tbl: qp::Qpacktable, dec_tbl: qp::Qpacktable, enc_chunks: Vec<String>, enc_bytes: i64, enc_need: i64, dec_buf: String, blocked: Vec<H3QpackBlk>) -> H3QpackCtx {
        H3QpackCtx { local_cap, local_blk, enc_sid, dec_sid, dec_acked, enc_tbl, dec_tbl, enc_chunks, enc_bytes, enc_need, dec_buf, blocked }
    }

    /// Build initial QPACK connection context (enc-tbl stays cap=0 until peer SETTINGS advertises > 0).
    // local
    fn h3_qpack_new(local_cap: i64, local_blk: i64, enc_sid: i64, dec_sid: i64) -> H3QpackCtx {
        make_h3qpackctx(
            local_cap,
            local_blk,
            enc_sid,
            dec_sid,
            0,
            qp::qpack_table_new(0, 0),
            qp::qpack_table_new(local_cap, local_blk),
            None,
            0,
            0,
            "",
            None
        )
    }

    /// Open local QPACK encoder (0x02) and decoder (0x03) uni streams when local-cap > 0; returns (enc . dec).
    // local
    // !caps: (!io !actors)
    fn open_qpack_streams(c: q::Quicconn, local_cap: i64) -> (i64, i64) {
        if (local_cap <= 0) {
            cons(-1, -1)
        } else {
            let es = q::quic_open_stream(c, None);
            let ds = q::quic_open_stream(c, None);
            if (es >= 0) {
                q::quic_stream_send(c, es, bytes_byte(2), None);
            }
            if (ds >= 0) {
                q::quic_stream_send(c, ds, bytes_byte(3), None);
            }
            cons(es, ds)
        }
    }

    /// Apply peer's advertised SETTINGS_QPACK_MAX_TABLE_CAPACITY and SETTINGS_QPACK_BLOCKED_STREAMS,
    /// preserving peer-max-cap separately from active eff-cap for RFC 9204 Section 3.2.3 MaxEntries.
    // local
    // !caps: (!io !actors)
    fn h3_qpack_on_settings(c: q::Quicconn, qctx: H3QpackCtx, pcap: i64, pblk: i64) -> H3QpackCtx {
        let lcap = h3qpackctx_local_cap(qctx);
        let eff = (if ((lcap <= 0) || (pcap <= 0)) { 0 } else { (if (lcap < pcap) { lcap } else { pcap }) });
        let es = h3qpackctx_enc_sid(qctx);
        if ((eff <= 0) || (es < 0)) {
            qctx
        } else {
            let t1 = qp::qpack_table_new_encoder(pcap, eff, pblk);
            if t1.is_none() {
                qctx
            } else {
                q::quic_stream_send(c, es, qp::qpack_enc_set_cap(eff), None);
                h3qpackctx_with_enc_tbl(qctx, t1)
            }
        }
    }

    /// Retry blocked QPACK decode waiters after dec-tbl insert-count advances; returns (kept . dec-acked).
    // local
    // !caps: (!io !actors)
    fn h3_qpack_unblock(c: q::Quicconn, dec_sid: i64, dt: qp::Qpacktable, ws: Vec<H3QpackBlk>, keep: Vec<H3QpackBlk>, dack: i64) -> (Vec<H3QpackBlk>, i64) {
        if ws.is_none() {
            cons(reverse(keep), dack)
        } else {
            let w = head(ws);
            if (h3qpackblk_ric(w) > qp::qpacktable_insert_count(dt)) {
                h3_qpack_unblock(c, dec_sid, dt, tail(ws), cons(w, keep), dack)
            } else {
                let r = qp::qpack_decode_section_dyn(dt, h3qpackblk_blk(w));
                if (qp::qpackdecres_status(r) == 0) {
                    let ric = qp::qpackdecres_ric(r);
                    let ndack = if ((ric > 0) && (dec_sid >= 0)) {
                        {
                            q::quic_stream_send(c, dec_sid, qp::qpack_enc_section_ack(h3qpackblk_sid(w)), None);
                            if (ric > dack) {
                                ric
                            } else {
                                dack
                            }
                        }
                    } else {
                        dack
                    };
                    send(
                        h3qpackblk_reply(w),
                        acr_h3::H3Ack::H3DecReply(h3qpackblk_tag(w), qp::qpackdecres_fields(r), 0)
                    );
                    h3_qpack_unblock(c, dec_sid, dt, tail(ws), keep, ndack)
                } else {
                    q::quic_close(c, 512, "QPACK decompression failed");
                    send(h3qpackblk_reply(w), acr_h3::H3Ack::H3DecReply(h3qpackblk_tag(w), None, 512));
                    h3_qpack_unblock(c, dec_sid, dt, tail(ws), keep, dack)
                }
            }
        }
    }

    /// Maximum bytes buffered for one incomplete QPACK encoder stream instruction (active cap + header overhead).
    // local
    fn h3_qpack_enc_cap(dt: qp::Qpacktable) -> i64 {
        al_wrap((qp::qpacktable_cap(dt) + 32))
    }

    /// Store residual encoder stream bytes into an H3QpackEncState, computing the next byte target or error 513.
    // local
    fn h3_qpack_enc_store(dt: qp::Qpacktable, rest: String) -> H3QpackEncState {
        let rlen = rest.len();
        if (rlen == 0) {
            make_h3qpackencstate(dt, None, 0, 0, 0)
        } else {
            let need = qp::qpack_enc_stream_need(dt, rest);
            if ((need < 0) || (rlen > h3_qpack_enc_cap(dt))) {
                make_h3qpackencstate(dt, None, 0, 0, 513)
            } else {
                make_h3qpackencstate(dt, vec![rest], rlen, need, 0)
            }
        }
    }

    /// Advance the encoder stream chunk accumulator by one incoming chunk without quadratic copying.
    // local
    fn h3_qpack_enc_step(st: H3QpackEncState, chunk: String) -> H3QpackEncState {
        let clen = chunk.len();
        if (h3qpackencstate_err(st) > 0) {
            st
        } else if (clen == 0) {
            st
        } else {
            let dt0 = h3qpackencstate_tbl(st);
            let prev = h3qpackencstate_chunks(st);
            let chunks1 = cons(chunk, prev);
            let nbytes = al_wrap((h3qpackencstate_bytes(st) + clen));
            let need = h3qpackencstate_need(st);
            if ((need > 0) && (nbytes < need)) {
                if (nbytes > h3_qpack_enc_cap(dt0)) {
                    make_h3qpackencstate(dt0, None, 0, 0, 513)
                } else {
                    make_h3qpackencstate(dt0, chunks1, nbytes, need, 0)
                }
            } else {
                let buf = (if prev.is_none() { chunk } else { bytes_concat(reverse(chunks1)) });
                let r = qp::qpack_apply_encoder_stream(dt0, buf);
                if (qp::qpackstreamres_err(r) > 0) {
                    make_h3qpackencstate(dt0, None, 0, 0, qp::qpackstreamres_err(r))
                } else {
                    h3_qpack_enc_store(qp::qpackstreamres_tbl(r), qp::qpackstreamres_rest(r))
                }
            }
        }
    }

    /// Fold chunks through h3-qpack-enc-step, returning (err . (insert-count . chunks-consumed)).
    // local
    fn h3_qpack_enc_check_loop(st: H3QpackEncState, chunks: Vec<String>, n: i64) -> (i64, (i64, i64)) {
        if (h3qpackencstate_err(st) > 0) {
            cons(h3qpackencstate_err(st), cons(qp::qpacktable_insert_count(h3qpackencstate_tbl(st)), n))
        } else if chunks.is_none() {
            cons(0, cons(qp::qpacktable_insert_count(h3qpackencstate_tbl(st)), n))
        } else {
            h3_qpack_enc_check_loop(h3_qpack_enc_step(st, head(chunks)), tail(chunks), al_wrap((n + 1)))
        }
    }

    /// Test hook: feed peer QPACK encoder stream chunks through the linear accumulator with decoder max-cap;
    /// returns (err . (insert-count . chunks-consumed)) stopping immediately on error 513.
    pub fn h3_qpack_enc_check(max_cap: i64, chunks: Vec<String>) -> (i64, (i64, i64)) {
        h3_qpack_enc_check_loop(make_h3qpackencstate(qp::qpack_table_new(max_cap, 16), None, 0, 0, 0), chunks, 0)
    }

    /// Apply incoming peer QPACK encoder stream bytes (0x02), buffering incomplete chunks linearly in a list,
    /// waking unblocked streams, and emitting Insert Count Increment for inserts not covered by Section Ack.
    // local
    // !caps: (!io !actors)
    fn h3_qpack_on_enc(c: q::Quicconn, qctx: H3QpackCtx, chunk: String) -> H3QpackCtx {
        let dt0 = h3qpackctx_dec_tbl(qctx);
        let st0 = make_h3qpackencstate(
            dt0,
            h3qpackctx_enc_chunks(qctx),
            h3qpackctx_enc_bytes(qctx),
            h3qpackctx_enc_need(qctx),
            0
        );
        let st1 = h3_qpack_enc_step(st0, chunk);
        if (h3qpackencstate_err(st1) > 0) {
            q::quic_close(c, h3qpackencstate_err(st1), "QPACK encoder stream error");
            h3qpackctx_with_enc_need(h3qpackctx_with_enc_bytes(h3qpackctx_with_enc_chunks(qctx, None), 0), 0)
        } else {
            let dt2 = h3qpackencstate_tbl(st1);
            let ds = h3qpackctx_dec_sid(qctx);
            let dack0 = h3qpackctx_dec_acked(qctx);
            let nic = qp::qpacktable_insert_count(dt2);
            let ub = if (h3qpackctx_blocked(qctx).is_none() || (nic == qp::qpacktable_insert_count(dt0))) {
                cons(h3qpackctx_blocked(qctx), dack0)
            } else {
                h3_qpack_unblock(c, ds, dt2, h3qpackctx_blocked(qctx), None, dack0)
            };
            let rem = head(ub);
            let dack1 = tail(ub);
            let dack2 = if ((nic > dack1) && (ds >= 0)) {
                {
                    q::quic_stream_send(c, ds, qp::qpack_enc_ic_inc(al_wrap((nic - dack1))), None);
                    nic
                }
            } else {
                dack1
            };
            h3qpackctx_with_dec_acked(
                h3qpackctx_with_blocked(
                    h3qpackctx_with_enc_need(
                        h3qpackctx_with_enc_bytes(
                            h3qpackctx_with_enc_chunks(h3qpackctx_with_dec_tbl(qctx, dt2), h3qpackencstate_chunks(st1)),
                            h3qpackencstate_bytes(st1)
                        ),
                        h3qpackencstate_need(st1)
                    ),
                    rem
                ),
                dack2
            )
        }
    }

    /// Apply incoming peer QPACK decoder stream bytes (0x03).
    // local
    // !caps: (!io !actors)
    fn h3_qpack_on_dec(c: q::Quicconn, qctx: H3QpackCtx, chunk: String) -> H3QpackCtx {
        let buf = if (h3qpackctx_dec_buf(qctx).len() == 0) {
            chunk
        } else {
            concat(h3qpackctx_dec_buf(qctx), chunk)
        };
        let r = qp::qpack_apply_decoder_stream(h3qpackctx_enc_tbl(qctx), buf);
        if (qp::qpackstreamres_err(r) > 0) {
            q::quic_close(c, qp::qpackstreamres_err(r), "QPACK decoder stream error");
            qctx
        } else {
            h3qpackctx_with_dec_buf(
                h3qpackctx_with_enc_tbl(qctx, qp::qpackstreamres_tbl(r)),
                qp::qpackstreamres_rest(r)
            )
        }
    }

    /// Partition blocked waiters removing entries for sid; returns (kept . removed-any).
    // local
    fn drop_blocked_sid(ws: Vec<H3QpackBlk>, sid: i64, keep: Vec<H3QpackBlk>, hit: bool) -> (Vec<H3QpackBlk>, bool) {
        if ws.is_none() {
            cons(reverse(keep), hit)
        } else if (h3qpackblk_sid(head(ws)) == sid) {
            drop_blocked_sid(tail(ws), sid, keep, true)
        } else {
            drop_blocked_sid(tail(ws), sid, cons(head(ws), keep), hit)
        }
    }

    /// Release any blocked QPACK decoder entry for stream sid and emit RFC 9204 Section 4.4.2
    /// Stream Cancellation whenever QPACK dynamic table decoding is active.
    // local
    // !caps: (!io !actors)
    fn h3_qpack_cancel_sid(c: q::Quicconn, qctx: H3QpackCtx, sid: i64) -> H3QpackCtx {
        let ds = h3qpackctx_dec_sid(qctx);
        let active = ((sid >= 0) && ((ds >= 0) && (qp::qpacktable_max_cap(h3qpackctx_dec_tbl(qctx)) > 0)));
        let r = if h3qpackctx_blocked(qctx).is_none() {
            cons(None, None)
        } else {
            drop_blocked_sid(h3qpackctx_blocked(qctx), sid, None, None)
        };
        if al_truthy(&(active)) {
            q::quic_stream_send(c, ds, qp::qpack_enc_stream_cancel(sid), None);
        }
        if al_truthy(&(tail(r))) {
            h3qpackctx_with_blocked(qctx, head(r))
        } else {
            qctx
        }
    }

    /// Encode outbound fields for stream sid via dynamic table, transmitting encoder stream instructions first.
    // local
    // !caps: (!io !actors)
    fn h3_qpack_do_enc(c: q::Quicconn, qctx: H3QpackCtx, reply: Pid<H3Ack>, tag: i64, sid: i64, fields: Vec<(String, String)>) -> H3QpackCtx {
        let r = qp::qpack_encode_section_stream(h3qpackctx_enc_tbl(qctx), sid, fields, true);
        let insts = qp::qpackencres_enc_insts(r);
        if ((insts.len() > 0) && (h3qpackctx_enc_sid(qctx) >= 0)) {
            q::quic_stream_send(c, h3qpackctx_enc_sid(qctx), insts, None);
        }
        send(reply, acr_h3::H3Ack::H3EncReply(tag, qp::qpackencres_block(r)));
        h3qpackctx_with_enc_tbl(qctx, qp::qpackencres_tbl(r))
    }

    /// Decode an inbound HEADERS block via dynamic table, enforcing 64 KiB blocked cap & SETTINGS_QPACK_BLOCKED_STREAMS.
    // local
    // !caps: (!io !actors)
    fn h3_qpack_do_dec(c: q::Quicconn, qctx: H3QpackCtx, reply: Pid<H3Ack>, tag: i64, sid: i64, blk: String) -> H3QpackCtx {
        if (blk.len() > 65536) {
            q::quic_close(c, 512, "QPACK field section exceeds 64 KiB cap");
            send(reply, acr_h3::H3Ack::H3DecReply(tag, None, 512));
            qctx
        } else {
            let r = qp::qpack_decode_section_dyn(h3qpackctx_dec_tbl(qctx), blk);
            if (qp::qpackdecres_status(r) == 0) {
                let ric = qp::qpackdecres_ric(r);
                let ds = h3qpackctx_dec_sid(qctx);
                let dack = h3qpackctx_dec_acked(qctx);
                let ndack = if ((ric > 0) && (ds >= 0)) {
                    {
                        q::quic_stream_send(c, ds, qp::qpack_enc_section_ack(sid), None);
                        if (ric > dack) {
                            ric
                        } else {
                            dack
                        }
                    }
                } else {
                    dack
                };
                send(reply, acr_h3::H3Ack::H3DecReply(tag, qp::qpackdecres_fields(r), 0));
                if (ndack == dack) {
                    qctx
                } else {
                    h3qpackctx_with_dec_acked(qctx, ndack)
                }
            } else if (qp::qpackdecres_status(r) == 1) {
                if (h3qpackctx_blocked(qctx).len() >= h3qpackctx_local_blk(qctx)) {
                    q::quic_close(c, 512, "QPACK blocked streams exceeded");
                    send(reply, acr_h3::H3Ack::H3DecReply(tag, None, 512));
                    qctx
                } else {
                    h3qpackctx_with_blocked(
                        qctx,
                        append(
                            h3qpackctx_blocked(qctx),
                            vec![make_h3qpackblk(reply, tag, sid, blk, qp::qpackdecres_ric(r))]
                        )
                    )
                }
            } else {
                q::quic_close(c, 512, "QPACK decompression failed");
                send(reply, acr_h3::H3Ack::H3DecReply(tag, None, 512));
                qctx
            }
        }
    }

    /// RPC helper: encode fields for stream sid via owner's QPACK encoder stream; returns nil on 5 s timeout.
    // local
    // !caps: (!io !actors)
    fn qpack_rpc_enc_opt(owner: Pid<H3Ctl>, sid: i64, fields: Vec<(String, String)>) -> Option<String> {
        let tag = sys_time_ns();
        send(owner, acr_h3::H3Ctl::H3QpackEncReq(self_(), tag, sid, fields));
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ack::H3EncReply(tg, blk) if (tg == tag) => {
                        blk
                    }
                    _ => None
                }
            }
        }
    }

    /// RPC helper: encode fields for stream sid via owner's QPACK encoder stream, falling back to static encoding on timeout.
    // local
    // !caps: (!io !actors)
    fn qpack_rpc_enc(owner: Pid<H3Ctl>, sid: i64, fields: Vec<(String, String)>) -> String {
        let blk = qpack_rpc_enc_opt(owner, sid, fields);
        if blk.is_none() {
            qpack_encode_field_section(fields)
        } else {
            blk
        }
    }

    /// RPC helper: decode HEADERS block via owner's QPACK decoder table, canceling blocked slot on timeout. Returns
    /// (fields . timed-out); waits at most 5 s and uses ceiling ms up to dl (absolute sys-time-ns, 0 for none) so a
    /// sub-millisecond remaining window never truncates to 0 and deadline aborts are always classified as 'timeout.
    // local
    // !caps: (!io !actors)
    fn qpack_rpc_dec(owner: Pid<H3Ctl>, sid: i64, blk: String, dl: i64) -> (Option<Vec<(String, String)>>, bool) {
        let tag = sys_time_ns();
        let rem_ns = (if (dl <= 0) { 5000000000 } else { al_wrap((dl - tag)) });
        let wait = (if (rem_ns <= 0) { 0 } else { (if (rem_ns >= 5000000000) { 5000 } else { al_wrap(al_div(al_wrap((rem_ns + 999999)), 1000000)) }) });
        if (wait <= 0) {
            cons(None, true)
        } else {
            send(owner, acr_h3::H3Ctl::H3QpackDecReq(self_(), tag, sid, blk));
            let __xar_msg = recv_timeout(wait); // recv-match
            match __xar_msg {
                None => {
                    send(owner, acr_h3::H3Ctl::H3QpackCancel(sid));
                    cons(None, true)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h3::H3Ack::H3DecReply(tg, fs, _) if (tg == tag) => {
                            cons(fs, None)
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Largest request (frames as received) one stream may buffer before it is refused (16 MiB).
    // local
    fn max_request_bytes() -> i64 {
        16777216
    }

    /// Default request-body bytes one server connection may buffer across all of its unfinished request
    /// streams (16 MiB, the acr_h2 per-connection cap; acr-h3-start-opts sets another); without it a single peer
    /// could pin up to 100 streams x 16 MiB, since QUIC keeps granting credit while each stream's reader consumes.
    // local
    fn conn_body_budget() -> i64 {
        16777216
    }

    /// Bytes each request stream buffers before charging the connection budget, and the reservation step
    /// after that, so requests up to 64 KiB never message the connection actor.
    // local
    fn body_quantum() -> i64 {
        65536
    }

    /// Ask the connection actor to reserve n more buffered request bytes for this stream; nil when the
    /// connection budget is exhausted or the actor does not answer.
    // local
    // !caps: (!io !actors)
    fn reserve(owner: Pid<H3Ctl>, n: i64) -> bool {
        let tag = sys_time_ns();
        send(owner, acr_h3::H3Ctl::H3Charge(self_(), tag, n));
        let __xar_msg = recv_timeout(5000); // recv-match
        match __xar_msg {
            None => {
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ack::H3Ok(tg, v) if (tg == tag) => {
                        (v == 1)
                    }
                    _ => None
                }
            }
        }
    }

    /// Outcome of reading one request stream: the frames (nil on error, timeout, size limit or refusal),
    /// the bytes reserved from the connection budget (to release) and whether the budget refused it.
    pub struct H3Body {
        pub wire: Option<String>,
        pub held: i64,
        pub refused: bool,
    }

    pub fn make_h3body(wire: Option<String>, held: i64, refused: bool) -> H3Body {
        H3Body { wire, held, refused }
    }

    /// Server read-to-fin: past the free first quantum, buffered bytes are reserved from the connection
    /// budget one quantum at a time, and a refusal stops buffering at once.
    // local
    // !caps: (!io !actors)
    fn read_request(c: q::Quicconn, sid: i64, owner: Pid<H3Ctl>, acc: Vec<String>, total: i64, held: i64, deadline: i64) -> H3Body {
        let left = al_wrap(al_div(al_wrap((deadline - sys_time_ns())), 1000000));
        if (left <= 0) {
            make_h3body(None, held, None)
        } else {
            let r = q::quic_stream_recv(c, sid, (if (left < 5000) { left } else { 5000 }));
            if r.is_none() {
                make_h3body(None, held, None)
            } else {
                let n = al_wrap((total + head(r).len()));
                let need = al_wrap((n - al_wrap((body_quantum() + held))));
                let grant = if (need <= 0) {
                    0
                } else {
                    al_wrap((body_quantum() * al_wrap(al_div(al_wrap((need + al_wrap((body_quantum() - 1)))), body_quantum()))))
                };
                if (n > max_request_bytes()) {
                    make_h3body(None, held, None)
                } else if ((grant > 0) && (!(al_truthy(&(reserve(owner, grant)))))) {
                    make_h3body(None, held, true)
                } else if al_truthy(&(tail(r))) {
                    make_h3body(
                        (if acc.is_none() { head(r) } else { bytes_concat(reverse(cons(head(r), acc))) }),
                        al_wrap((held + grant)),
                        None
                    )
                } else {
                    read_request(c, sid, owner, cons(head(r), acc), n, al_wrap((held + grant)), deadline)
                }
            }
        }
    }

    /// Discard the rest of a refused request stream until FIN, reset or the deadline: without
    /// STOP_SENDING the peer keeps sending, and only reading returns that flow-control credit.
    // local
    // !caps: (!io !actors)
    fn drain_until(c: q::Quicconn, sid: i64, deadline: i64) -> Symbol {
        let left = al_wrap(al_div(al_wrap((deadline - sys_time_ns())), 1000000));
        if (left <= 0) {
            sym("drained")
        } else {
            let r = q::quic_stream_recv(c, sid, (if (left < 5000) { left } else { 5000 }));
            if (r.is_none() || al_truthy(&(tail(r)))) {
                sym("drained")
            } else {
                drain_until(c, sid, deadline)
            }
        }
    }

    /// Parse a stream with optional dynamic QPACK, using the same bounded frame walk in both modes. Dynamic decodes
    /// (each interim response, the final response and its trailers) share the deadline dl (absolute sys-time-ns, 0 for none).
    // local
    // !caps: (!io !actors)
    fn parse_message_opt(wire: String, sid: i64, owner: Pid<H3Ctl>, response: bool, qpack_on: bool, dl: i64) -> H3Parsed {
        if al_truthy(&(qpack_on)) {
            message_loop(wire, 0, ignorable_frame_limit(), 0, response, (|blk: String| {
                qpack_rpc_dec(owner, sid, blk, dl)
            }), None, 0, strbuf_new(0), None)
        } else {
            message_loop(wire, 0, ignorable_frame_limit(), 0, response, decode_static, None, 0, strbuf_new(0), None)
        }
    }

    /// Stand-in QPACK owner for h3-qpack-parse-probe: answers each decode request with the static decoding after
    /// delay-ms, and answers H3QpackStats with the number of decode requests it answered, then exits.
    // local
    // !caps: (!actors)
    fn probe_owner_loop(delay_ms: i64, n: i64) -> bool {
        let __xar_msg = recv_timeout(30000); // recv-match
        match __xar_msg {
            None => {
                true
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ctl::H3QpackDecReq(r, tag, _, blk) => {
                        {
                            let __xar_msg_2 = recv_timeout(delay_ms); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                                                }
                            }
                        }
                        send(r, acr_h3::H3Ack::H3DecReply(tag, qpack_decode_field_section(blk), 0));
                        probe_owner_loop(delay_ms, al_wrap((n + 1)))
                    }
                    acr_h3::H3Ctl::H3QpackStats(r, tag) => {
                        send(r, acr_h3::H3Ack::H3Pair(tag, n, 0));
                        true
                    }
                    acr_h3::H3Ctl::H3QpackCancel(_) => {
                        probe_owner_loop(delay_ms, n)
                    }
                }
            }
        }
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

    /// Clamp a non-negative timeout in ms to [0, 86400000] so ms->ns conversion never overflows 61-bit fixnums.
    // local
    fn h3_clamp_ms(ms: i64) -> i64 {
        if (ms <= 0) {
            0
        } else if (ms > 86400000) {
            86400000
        } else {
            ms
        }
    }

    /// Clamp a positive microsecond deadline to [1, 86400000000] so us->ns conversion never overflows 61-bit fixnums.
    // local
    fn h3_clamp_us(us: i64) -> i64 {
        if (us > 86400000000) {
            86400000000
        } else {
            us
        }
    }

    /// Test hook: parse a response stream through the dynamic-QPACK decode path against a stand-in owner that answers
    /// every field section after delay-ms, under a deadline dl-us microseconds from now (0 for none); returns
    /// (Result H3Response sym . decodes answered), matching finish-response's 'timeout vs 'invalid-response classification.
    // !caps: (!io !actors)
    pub fn h3_qpack_parse_probe(wire: String, delay_ms: i64, dl_us: i64) -> (res::Result<H3Response, Symbol>, i64) {
        let owner: Pid<H3Ctl> = spawn(
            (|| {
                probe_owner_loop(delay_ms, 0)
            }),
            None
        );
        let dl = (if (dl_us <= 0) { 0 } else { al_wrap((sys_time_ns() + al_wrap((h3_clamp_us(dl_us) * 1000)))) });
        let parsed = parse_message_opt(wire, 0, owner, true, true, dl);
        let code = h3parsed_code(parsed);
        let pr = parsed_response(parsed, None);
        let res_2 = (if (code > 0) { res::err(sym("invalid-response")) } else { (if (!pr.is_none()) { res::ok(pr) } else { (if (code < 0) { res::err(sym("timeout")) } else { res::err(sym("invalid-response")) }) }) });
        let tag = sys_time_ns();
        send(owner, acr_h3::H3Ctl::H3QpackStats(self_(), tag));
        cons(
            res_2,
            {
                let __xar_msg = recv_timeout(30000); // recv-match
                match __xar_msg {
                    None => {
                        -1
                    }
                    Some(__xar_m) => {
                        match __xar_m {
                            acr_h3::H3Ack::H3Pair(tg, n, _) if (tg == tag) => {
                                n
                            }
                            _ => None
                        }
                    }
                }
            }
        )
    }

    /// Serve one HTTP/3 request stream: consume pre-delivered bytes (or read within the connection budget),
    /// release any reservation, run the handler and write the response with FIN asynchronously.
    /// Skips the deadline clock read on the fast path where the complete request arrived in init.
    // local
    // !caps: (!io !actors !e)
    fn request_actor(c: q::Quicconn, sid: i64, owner: Pid<H3Ctl>, handler: impl Fn(H3Request) -> H3Response, qpack_on: bool, init: String, init_fin: bool) -> bool {
        let ilen = init.len();
        let fast = (if al_truthy(&(init_fin)) { (ilen <= body_quantum()) } else { None });
        let deadline = (if al_truthy(&(fast)) { 0 } else { al_wrap((sys_time_ns() + 30000000000)) });
        let rd = (if al_truthy(&(fast)) { make_h3body(init, 0, None) } else { (if (ilen > 0) { {
            let need = al_wrap((ilen - body_quantum()));
            let grant = if (need <= 0) {
                0
            } else {
                al_wrap((body_quantum() * al_wrap(al_div(al_wrap((need + al_wrap((body_quantum() - 1)))), body_quantum()))))
            };
            if (ilen > max_request_bytes()) {
                make_h3body(None, 0, None)
            } else if ((grant > 0) && (!(al_truthy(&(reserve(owner, grant)))))) {
                make_h3body(None, 0, true)
            } else if al_truthy(&(init_fin)) {
                make_h3body(init, grant, None)
            } else {
                read_request(c, sid, owner, vec![init], ilen, grant, deadline)
            }
        } } else { read_request(c, sid, owner, None, 0, 0, deadline) }) });
        let wire = h3body_wire(rd);
        let parsed = if wire.is_none() {
            make_h3parsed(0, None, -1, "")
        } else {
            parse_message_opt(wire, sid, owner, None, qpack_on, deadline)
        };
        let code = h3parsed_code(parsed);
        let req = parsed_request(parsed);
        let _rel = if (h3body_held(rd) > 0) {
            send(owner, acr_h3::H3Ctl::H3Charge(self_(), 0, al_wrap((0 - h3body_held(rd)))))
        } else {
            None
        };
        if (code > 0) {
            q::quic_close(c, code, "frame not allowed on request stream");
            None
        } else if req.is_none() {
            if al_truthy(&(qpack_on)) {
                send(owner, acr_h3::H3Ctl::H3QpackCancel(sid));
            }
            q::quic_stream_reset(c, sid, (if al_truthy(&(h3body_refused(rd))) { 263 } else { 270 }));
            if wire.is_none() {
                drain_until(c, sid, (if (deadline == 0) { al_wrap((sys_time_ns() + 30000000000)) } else { deadline }));
            }
            None
        } else {
            let resp = handler(req);
            let head_2 = (h3request_method(req) == "HEAD");
            let enc_blk = if al_truthy(&(qpack_on)) {
                qpack_rpc_enc_opt(owner, sid, response_fields(resp, head_2))
            } else {
                None
            };
            let enc_ok = ((!al_truthy(&(qpack_on))) || (!enc_blk.is_none()));
            let out = if al_truthy(&(qpack_on)) {
                response_wire_blk(resp, head_2, if enc_blk.is_none() {
                    qpack_encode_field_section(response_fields(resp, head_2))
                } else {
                    enc_blk
                })
            } else {
                response_wire(resp, head_2)
            };
            q::quic_stream_send_async(c, sid, out, true);
            if al_truthy(&(fast)) {
                if al_truthy(&(enc_ok)) {
                    ((h3response_status(resp) < 500) && (out.len() <= 16384))
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Wait for the connection actor's pool verdict after H3WkDone, draining any stray messages left
    /// behind by the handler or late RPC replies so the next request sees a clean mailbox.
    // local
    // !caps: (!io !actors)
    fn worker_verdict(owner: Pid<H3Ctl>, deadline_ns: i64, rem_ms: i64) -> bool {
        if (rem_ms <= 0) {
            None
        } else {
            let __xar_msg = recv_timeout(rem_ms); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_h3::H3WkCmd::H3WkPooled) {
                        true
                    } else if matches!(__xar_m, acr_h3::H3WkCmd::H3WkStop) {
                        None
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == owner))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        worker_verdict(owner, deadline_ns, al_wrap(al_div(al_wrap((deadline_ns - sys_time_ns())), 1000000)))
                    }
                }
            }
        }
    }

    /// Pooled per-connection HTTP/3 request worker: serves small requests repeatedly without per-stream spawn/monitor.
    /// Waits for the owner's pool verdict after each reusable request to drain stray mailbox messages before reuse.
    // local
    // !caps: (!io !actors !e)
    fn request_worker_loop(c: q::Quicconn, owner: Pid<H3Ctl>, handler: impl Fn(H3Request) -> H3Response) -> Symbol {
        let __xar_msg = recv(); // recv-match
        if matches!(__xar_msg, acr_h3::H3WkCmd::H3WkRun(..)) {
            let sid = __xar_msg.sid;
            let qon = __xar_msg.qon;
            let init = __xar_msg.init;
            let fin = __xar_msg.init_fin;
            let reuse = request_actor(c, sid, owner, handler, qon, init, fin);
            let me: Pid<H3WkCmd> = self_();
            send(owner, acr_h3::H3Ctl::H3WkDone(me, sid, reuse));
            if (al_truthy(&(reuse)) &&
                al_truthy(&(worker_verdict(owner, al_wrap((sys_time_ns() + 10000000000)), 10000)))) {
                request_worker_loop(c, owner, handler)
            } else {
                sym("retired")
            }
        } else if matches!(__xar_msg, acr_h3::H3WkCmd::H3WkStop) {
            sym("stopped")
        } else if ((is_pair(__xar_msg) && (head(__xar_msg) == sym("down")) && (is_pair(tail(__xar_msg)) && (is_pair(tail(tail(__xar_msg))) && tail(tail(tail(__xar_msg))).is_none()))) &&
            (|p| (p == owner))(head(tail(__xar_msg)))) {
            let p = head(tail(__xar_msg));
            sym("orphaned")
        } else {
            request_worker_loop(c, owner, handler)
        }
    }

    /// Send H3WkStop to every idle worker in ws.
    // local
    // !caps: !actors
    fn stop_idle_workers(ws: Vec<Pid<H3WkCmd>>) -> bool {
        if ws.is_none() {
            true
        } else {
            send(head(ws), acr_h3::H3WkCmd::H3WkStop);
            stop_idle_workers(tail(ws))
        }
    }

    /// Remove worker p from an idle worker list.
    // local
    fn drop_idle_worker(ws: Vec<Pid<H3WkCmd>>, p: Pid<H3WkCmd>, acc: Vec<Pid<H3WkCmd>>) -> Vec<Pid<H3WkCmd>> {
        if ws.is_none() {
            reverse(acc)
        } else if (head(ws) == p) {
            drop_idle_worker(tail(ws), p, acc)
        } else {
            drop_idle_worker(tail(ws), p, cons(head(ws), acc))
        }
    }

    /// Per-connection request-body accounting: the byte cap, the bytes currently reserved and each request
    /// actor's share (released when its body is complete or the actor exits).
    pub struct H3Budget {
        pub cap: i64,
        pub held: i64,
        pub charged: HashMap<Pid<H3Ack>, i64>,
    }

    pub fn make_h3budget(cap: i64, held: i64, charged: HashMap<Pid<H3Ack>, i64>) -> H3Budget {
        H3Budget { cap, held, charged }
    }

    /// Apply one H3Charge of n bytes from requester r (n <= 0 releases at most what r holds): returns
    /// (reply . budget), reply 1 when granted and 0 when the cap would be exceeded.
    // local
    fn budget_step(b: H3Budget, r: Pid<H3Ack>, n: i64) -> (i64, H3Budget) {
        let charged = h3budget_charged(b);
        let held = h3budget_held(b);
        let cap = h3budget_cap(b);
        let have = al_map_get_or(charged, r, 0);
        let d = (if (n > 0) { (if ((held <= cap) && (n <= al_wrap((cap - held)))) { n } else { 0 }) } else { (if (n < al_wrap((0 - have))) { al_wrap((0 - have)) } else { n }) });
        let left = al_wrap((have + d));
        cons(
            (if ((n <= 0) || (d > 0)) { 1 } else { 0 }),
            make_h3budget(
                cap,
                al_wrap((held + d)),
                (if (left > 0) { map_put(charged, r, left) } else { (if charged.contains_key(r) { map_del(charged, r) } else { charged }) })
            )
        )
    }

    /// Release whatever an exited request actor p still held.
    // local
    fn budget_drop(b: H3Budget, p: Pid<H3Ack>) -> H3Budget {
        let charged = h3budget_charged(b);
        if charged.contains_key(p) {
            make_h3budget(h3budget_cap(b), al_wrap((h3budget_held(b) - charged.get(p))), map_del(charged, p))
        } else {
            b
        }
    }

    /// Remove one entry from a request tracking map if present.
    // local
    fn untrack(active: HashMap<Pid<H3WkCmd>, i64>, p: Pid<H3WkCmd>) -> HashMap<Pid<H3WkCmd>, i64> {
        if active.contains_key(p) {
            map_del(active, p)
        } else {
            active
        }
    }

    /// Wait for in-flight requests to finish (bounded), then close with H3_NO_ERROR. Budget requests keep
    /// being answered so uploads already in flight can complete during the drain.
    // local
    // !caps: (!io !actors)
    fn conn_drain(c: q::Quicconn, active: HashMap<Pid<H3WkCmd>, i64>, deadline: i64, bud: H3Budget) -> bool {
        if ((map_keys(active).len() == 0) || (sys_time_ns() >= deadline)) {
            q::quic_close(c, 256, "server shutdown")
        } else {
            let __xar_msg = recv_timeout(50); // recv-match
            match __xar_msg {
                None => {
                    conn_drain(c, active, deadline, bud)
                }
                Some(__xar_m) => {
                    if matches!(__xar_m, acr_h3::H3Ctl::H3WkDone(..)) {
                        let w = __xar_m.w;
                        let reuse = __xar_m.reuse;
                        if al_truthy(&(reuse)) {
                            send(w, acr_h3::H3WkCmd::H3WkStop);
                        }
                        conn_drain(c, untrack(active, w), deadline, bud)
                    } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let p = head(tail(__xar_m));
                        conn_drain(c, untrack(active, p), deadline, budget_drop(bud, p))
                    } else if matches!(__xar_m, acr_h3::H3Ctl::H3Charge(..)) {
                        let reply = __xar_m.reply;
                        let rtag = __xar_m.tag;
                        let n = __xar_m.n;
                        let r = budget_step(bud, reply, n);
                        if (n > 0) {
                            send(reply, acr_h3::H3Ack::H3Ok(rtag, head(r)));
                        }
                        conn_drain(c, active, deadline, tail(r))
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Per-connection server actor: control stream, pooled request worker dispatch, critical unidirectional stream
    /// registration, QPACK dynamic table encoder/decoder streams, request-body budget, and graceful GOAWAY.
    // local
    // !caps: (!io !actors !e)
    fn server_conn(c: q::Quicconn, handler: impl Fn(H3Request) -> H3Response, ctl_sid: i64, tag: i64, active: HashMap<Pid<H3WkCmd>, i64>, idle: Vec<Pid<H3WkCmd>>, max_bidi: i64, claimed: Vec<i64>, bud: H3Budget, qctx: H3QpackCtx) -> Symbol {
        let __xar_msg = recv_timeout(60000); // recv-match
        match __xar_msg {
            None => {
                server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx)
            }
            Some(__xar_m) => {
                if (false && (tg == tag)) {
                    if (sid >= 0) {
                        let me = self_();
                        let ntag = al_wrap((tag + 1));
                        let _acc = q::quic_accept_stream_data_async(c, ntag, 1000);
                        if ((sid & 2) == 2) {
                            let up = spawn(
                                (|| {
                                    uni_stream(c, sid, me, "", None)
                                }),
                                None
                            );
                            monitor(up);
                            server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx)
                        } else {
                            let qon = (h3qpackctx_local_cap(qctx) > 0);
                            let have_idle = (!idle.is_none());
                            let w: Pid<H3WkCmd> = if al_truthy(&(have_idle)) {
                                head(idle)
                            } else {
                                {
                                    let nw: Pid<H3WkCmd> = spawn(
                                        (|| {
                                            monitor(me);
                                            request_worker_loop(c, me, handler)
                                        }),
                                        None
                                    );
                                    monitor(nw);
                                    nw
                                }
                            };
                            let idle1 = (if al_truthy(&(have_idle)) { tail(idle) } else { idle });
                            send(w, acr_h3::H3WkCmd::H3WkRun(sid, qon, init, fin));
                            server_conn(c, handler, ctl_sid, ntag, map_put(active, w, sid), idle1, (if (sid > max_bidi) { sid } else { max_bidi }), claimed, bud, qctx)
                        }
                    } else {
                        if (!al_truthy(&(conn_open(c)))) {
                            stop_idle_workers(idle);
                            sym("closed")
                        } else {
                            let ntag = al_wrap((tag + 1));
                            q::quic_accept_stream_data_async(c, ntag, 1000);
                            server_conn(c, handler, ctl_sid, ntag, active, idle, max_bidi, claimed, bud, qctx)
                        }
                    }
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3WkDone(..)) {
                    let w = __xar_m.w;
                    let sid = __xar_m.sid;
                    let reuse = __xar_m.reuse;
                    let qctx2 = if h3qpackctx_blocked(qctx).is_none() {
                        qctx
                    } else {
                        {
                            let r = drop_blocked_sid(h3qpackctx_blocked(qctx), sid, None, None);
                            if al_truthy(&(tail(r))) {
                                h3_qpack_cancel_sid(c, qctx, sid)
                            } else {
                                qctx
                            }
                        }
                    };
                    let pool_ok = (if al_truthy(&(reuse)) { (idle.len() < 32) } else { None });
                    let idle1 = (if al_truthy(&(pool_ok)) { cons(w, idle) } else { idle });
                    if al_truthy(&(reuse)) {
                        send(
                            w,
                            (if al_truthy(&(pool_ok)) { acr_h3::H3WkCmd::H3WkPooled } else { acr_h3::H3WkCmd::H3WkStop })
                        );
                    }
                    server_conn(c, handler, ctl_sid, tag, untrack(active, w), idle1, max_bidi, claimed, bud, qctx2)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Claim(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let ty = __xar_m.ty;
                    let code = h3_uni_check(claimed, ty);
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, code));
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, (if (code == 0) { cons(ty, claimed) } else { claimed }), bud, qctx)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3PeerSettings(..)) {
                    let pcap = __xar_m.qcap;
                    let pblk = __xar_m.qblocked;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_on_settings(c, qctx, pcap, pblk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackEncBytes(..)) {
                    let chunk = __xar_m.data;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_on_enc(c, qctx, chunk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackDecBytes(..)) {
                    let chunk = __xar_m.data;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_on_dec(c, qctx, chunk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackEncReq(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let sid = __xar_m.sid;
                    let fields = __xar_m.fields;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackDecReq(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let sid = __xar_m.sid;
                    let blk = __xar_m.blk;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackCancel(..)) {
                    let sid = __xar_m.sid;
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, h3_qpack_cancel_sid(c, qctx, sid))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Charge(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let n = __xar_m.n;
                    let r = budget_step(bud, reply, n);
                    if (n > 0) {
                        send(reply, acr_h3::H3Ack::H3Ok(rtag, head(r)));
                    }
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, tail(r), qctx)
                } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                    let p = head(tail(__xar_m));
                    let reason = head(tail(tail(__xar_m)));
                    let qctx2 = if active.contains_key(p) {
                        {
                            let asid = active.get(p);
                            if (!(al_eq(reason, sym("normal")))) {
                                q::quic_stream_reset(c, asid, 258);
                                h3_qpack_cancel_sid(c, qctx, asid)
                            } else if h3qpackctx_blocked(qctx).is_none() {
                                qctx
                            } else {
                                let r = drop_blocked_sid(h3qpackctx_blocked(qctx), asid, None, None);
                                if al_truthy(&(tail(r))) {
                                    h3_qpack_cancel_sid(c, qctx, asid)
                                } else {
                                    qctx
                                }
                            }
                        }
                    } else {
                        qctx
                    };
                    server_conn(c, handler, ctl_sid, tag, untrack(active, p), drop_idle_worker(idle, p, None), max_bidi, claimed, budget_drop(bud, p), qctx2)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Stop(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let goaway = (if (max_bidi < 0) { 0 } else { (if (max_bidi > al_wrap((qw::vlq_ceiling() - 4))) { qw::vlq_ceiling() } else { al_wrap((max_bidi + 4)) }) });
                    stop_idle_workers(idle);
                    q::quic_stream_send(c, ctl_sid, h3_encode_frame(acr_h3::H3Frame::H3Goaway(goaway)), None);
                    conn_drain(c, active, al_wrap((sys_time_ns() + 5000000000)), bud);
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                    sym("stopped")
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3StopDeadline(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let dl_ns = __xar_m.dl_ns;
                    let goaway = (if (max_bidi < 0) { 0 } else { (if (max_bidi > al_wrap((qw::vlq_ceiling() - 4))) { qw::vlq_ceiling() } else { al_wrap((max_bidi + 4)) }) });
                    let rem = al_wrap((dl_ns - net::acr_monotonic_ns()));
                    let span = (if (rem <= 0) { 0 } else { (if (rem < 5000000000) { rem } else { 5000000000 }) });
                    stop_idle_workers(idle);
                    q::quic_stream_send(c, ctl_sid, h3_encode_frame(acr_h3::H3Frame::H3Goaway(goaway)), None);
                    conn_drain(c, active, al_wrap((sys_time_ns() + span)), bud);
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                    sym("stopped")
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3GoawaySeen(..)) {
                    server_conn(c, handler, ctl_sid, tag, active, idle, max_bidi, claimed, bud, qctx)
                } else {
                    None
                }
            }
        }
    }

    /// Per-connection actor entry: open the control stream (and QPACK uni streams if enabled), then serve.
    // local
    // !caps: (!io !actors !e)
    fn server_conn_start(c: q::Quicconn, handler: impl Fn(H3Request) -> H3Response, cap: i64, qcap: i64, qblk: i64) -> Symbol {
        let ctl = q::quic_open_stream(c, None);
        let tag = 1;
        if (ctl < 0) {
            q::quic_close(c, 259, "cannot open control stream");
            sym("error")
        } else {
            let qs = open_qpack_streams(c, qcap);
            q::quic_stream_send(c, ctl, control_preface(qcap, qblk), None);
            q::quic_accept_stream_data_async(c, tag, 1000);
            server_conn(c, handler, ctl, tag, HashMap::new(), None, -1, None, make_h3budget(cap, 0, HashMap::new()), h3_qpack_new(qcap, qblk, head(qs), tail(qs)))
        }
    }

    /// Ask every connection actor to shut down gracefully, all at once.
    // local
    // !caps: !actors
    fn send_stops(ps: Vec<Pid<H3Ctl>>, tag: i64) -> bool {
        if ps.is_none() {
            true
        } else {
            send(head(ps), acr_h3::H3Ctl::H3Stop(self_(), tag));
            send_stops(tail(ps), tag)
        }
    }

    /// Ask every connection actor to shut down within dl-ns, all at once.
    // local
    // !caps: !actors
    fn send_stops_dl(ps: Vec<Pid<H3Ctl>>, tag: i64, dl_ns: i64) -> bool {
        if ps.is_none() {
            true
        } else {
            send(head(ps), acr_h3::H3Ctl::H3StopDeadline(self_(), tag, dl_ns));
            send_stops_dl(tail(ps), tag, dl_ns)
        }
    }

    /// Run live acr_quic's 60 s quic-listener-close inside a spawned bounded-wait helper clipped to dl-ns.
    /// Kills the wait helper on timeout and returns nil so callers report ShutdownDeadlineExpired.
    // local
    // !caps: (!io !actors)
    fn close_quic_listener_bounded(l: q::Quiclistener, dl_ns: i64) -> bool {
        let tag = net::acr_monotonic_ns();
        let me: Pid<H3Ack> = self_();
        let helper = spawn(
            (|| -> bool {
                let ok = q::quic_listener_close(l);
                send(me, acr_h3::H3Ack::H3Ok(tag, (if al_truthy(&(ok)) { 1 } else { 0 })));
                ok
            }),
            None
        );
        let rem_ms = al_wrap(al_div(al_wrap((dl_ns - net::acr_monotonic_ns())), 1000000));
        let wait_ms = (if (rem_ms > 0) { rem_ms } else { 0 });
        let __xar_msg = recv_timeout(wait_ms); // recv-match
        match __xar_msg {
            None => {
                sup::exit_actor(helper, sym("kill"));
                None
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ack::H3Ok(tg, v) if (tg == tag) => {
                        (v == 1)
                    }
                    _ => None
                }
            }
        }
    }

    /// Wait (bounded by deadline) until every connection actor acknowledged or exited.
    // local
    // !caps: (!io !actors)
    fn await_stops(ps: Vec<Pid<H3Ctl>>, tag: i64, deadline: i64) -> bool {
        let left = al_wrap(al_div(al_wrap((deadline - sys_time_ns())), 1000000));
        if (ps.is_none() || (left <= 0)) {
            ps.is_none()
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let p = head(tail(__xar_m));
                        await_stops(remove_pid(ps, p, None), tag, deadline)
                    } else if (matches!(__xar_m, acr_h3::H3Ack::H3Ok(..)) && (|tg| (tg == tag))(__xar_m.tag)) {
                        let tg = __xar_m.tag;
                        await_stops(ps, tag, deadline)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Force-kill surviving H3 connection actors after deadline expiry so none are orphaned.
    // local
    // !caps: !actors
    fn kill_h3_conns(ps: Vec<Pid<H3Ctl>>) -> bool {
        if ps.is_none() {
            None
        } else {
            sup::exit_actor(head(ps), sym("kill"));
            kill_h3_conns(tail(ps))
        }
    }

    /// Wait (bounded by deadline) until every connection actor exits; kills survivors on expiry.
    // local
    // !caps: (!io !actors)
    fn await_stops_kill(ps: Vec<Pid<H3Ctl>>, tag: i64, deadline: i64) -> bool {
        let left = al_wrap(al_div(al_wrap((deadline - sys_time_ns())), 1000000));
        if ps.is_none() {
            true
        } else if (left <= 0) {
            kill_h3_conns(ps)
        } else {
            let __xar_msg = recv_timeout(left); // recv-match
            match __xar_msg {
                None => {
                    kill_h3_conns(ps)
                }
                Some(__xar_m) => {
                    if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                        let p = head(tail(__xar_m));
                        await_stops_kill(remove_pid(ps, p, None), tag, deadline)
                    } else if (matches!(__xar_m, acr_h3::H3Ack::H3Ok(..)) && (|tg| (tg == tag))(__xar_m.tag)) {
                        let tg = __xar_m.tag;
                        await_stops_kill(ps, tag, deadline)
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Remove a pid from a list.
    // local
    fn remove_pid(ps: Vec<Pid<H3Ctl>>, p: Pid<H3Ctl>, acc: Vec<Pid<H3Ctl>>) -> Vec<Pid<H3Ctl>> {
        if ps.is_none() {
            reverse(acc)
        } else if (head(ps) == p) {
            remove_pid(tail(ps), p, acc)
        } else {
            remove_pid(tail(ps), p, cons(head(ps), acc))
        }
    }

    /// Acceptor actor: accept QUIC connections and spawn a server actor for each until stopped.
    // local
    // !caps: (!io !actors !e)
    fn acceptor(l: q::Quiclistener, handler: impl Fn(H3Request) -> H3Response, tag: i64, conns: Vec<Pid<H3Ctl>>, cap: i64, qcap: i64, qblk: i64) -> Symbol {
        let __xar_msg = recv_timeout(60000); // recv-match
        match __xar_msg {
            None => {
                acceptor(l, handler, tag, conns, cap, qcap, qblk)
            }
            Some(__xar_m) => {
                if (false && (tg == tag)) {
                    let ntag = sys_time_ns();
                    q::quic_accept_async(l, ntag, 1000);
                    if al_truthy(&(pidp(p))) {
                        let qc = q::make_quicconn(p, None);
                        let cp = spawn(
                            (|| {
                                server_conn_start(qc, handler, cap, qcap, qblk)
                            }),
                            None
                        );
                        monitor(cp);
                        acceptor(l, handler, ntag, cons(cp, conns), cap, qcap, qblk)
                    } else {
                        acceptor(l, handler, ntag, conns, cap, qcap, qblk)
                    }
                } else if (is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) {
                    let p = head(tail(__xar_m));
                    acceptor(l, handler, tag, remove_pid(conns, p, None), cap, qcap, qblk)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Stop(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    {
                        let tag2 = sys_time_ns();
                        send_stops(conns, tag2);
                        await_stops(conns, tag2, al_wrap((sys_time_ns() + 20000000000)));
                    }
                    q::quic_listener_close(l);
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, conns.len()));
                    sym("stopped")
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3StopDeadline(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let dl_ns = __xar_m.dl_ns;
                    let tag2 = sys_time_ns();
                    let rem = al_wrap((dl_ns - net::acr_monotonic_ns()));
                    let cdl = al_wrap((sys_time_ns() + (if (rem > 0) { rem } else { 0 })));
                    send_stops_dl(conns, tag2, dl_ns);
                    let conns_ok = await_stops_kill(conns, tag2, cdl);
                    let q_ok = close_quic_listener_bounded(l, dl_ns);
                    send(
                        reply,
                        acr_h3::H3Ack::H3Ok(rtag, (if (al_truthy(&(conns_ok)) && al_truthy(&(q_ok))) { 1 } else { 0 }))
                    );
                    sym("stopped")
                } else {
                    None
                }
            }
        }
    }

    /// Start an HTTP/3 server with explicit request-body budget and RFC 9204 QPACK dynamic table limits.
    // !caps: (!io !actors !fs-ro !e)
    pub fn acr_h3_start_qpack(host: String, port: i64, cfg: q::Quicconfig, handler: impl Fn(H3Request) -> H3Response, max_buffered: i64, qpack_cap: i64, qpack_blocked: i64) -> Option<H3Server> {
        let l = q::quic_listen(host, port, cfg);
        let cap = (if (max_buffered < 0) { 0 } else { max_buffered });
        let qc = (if (qpack_cap < 0) { 0 } else { (if (qpack_cap > 65536) { 65536 } else { qpack_cap }) });
        let qb = (if (qpack_blocked < 0) { 0 } else { (if (qpack_blocked > 1024) { 1024 } else { qpack_blocked }) });
        if l.is_none() {
            None
        } else {
            let p = spawn(
                (|| {
                    let tag = sys_time_ns();
                    q::quic_accept_async(l, tag, 1000);
                    acceptor(l, handler, tag, None, cap, qc, qb)
                }),
                None
            );
            make_h3server(l, p, q::quic_listener_port(l))
        }
    }

    /// Start an HTTP/3 server on host:port with max-buffered request-body budget and static QPACK (cap=0).
    // !caps: (!io !actors !fs-ro !e)
    pub fn acr_h3_start_opts(host: String, port: i64, cfg: q::Quicconfig, handler: impl Fn(H3Request) -> H3Response, max_buffered: i64) -> Option<H3Server> {
        acr_h3_start_qpack(host, port, cfg, handler, max_buffered, 0, 0)
    }

    /// Start an HTTP/3 server with the default 16 MiB per-connection request-body budget.
    // !caps: (!io !actors !fs-ro !e)
    pub fn acr_h3_start(host: String, port: i64, cfg: q::Quicconfig, handler: impl Fn(H3Request) -> H3Response) -> Option<H3Server> {
        acr_h3_start_opts(host, port, cfg, handler, conn_body_budget())
    }

    /// Bound UDP port of a server.
    pub fn acr_h3_port(s: H3Server) -> i64 {
        h3server_port(s)
    }

    /// Gracefully stop: GOAWAY on every connection, drain in-flight requests, CONNECTION_CLOSE
    /// with H3_NO_ERROR, then close the listener. Fast-fails if the acceptor is already gone and
    /// consumes its DOWN notice so zero stale mail leaks.
    // !caps: (!io !actors)
    pub fn acr_h3_stop(s: H3Server) -> bool {
        let ap = h3server_pid(s);
        if (!al_truthy(&(__acr_rt_pid_alive(ap)))) {
            None
        } else {
            let tag = sys_time_ns();
            monitor(ap);
            send(ap, acr_h3::H3Ctl::H3Stop(self_(), tag));
            let __xar_msg = recv_timeout(30000); // recv-match
            match __xar_msg {
                None => {
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_h3::H3Ack::H3Ok(..)) && (|tg| (tg == tag))(__xar_m.tag)) {
                        let tg = __xar_m.tag;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == ap))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        true
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == ap))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Bounded deadline stop: bounds connection drain and quic-listener-close to monotonic dl-ns
    /// with a 250 ms inner margin so the acceptor completes force-kill cleanup before the caller times out.
    // !caps: (!io !actors)
    pub fn acr_h3_stop_deadline(s: H3Server, dl_ns: i64) -> bool {
        let ap = h3server_pid(s);
        if (!al_truthy(&(__acr_rt_pid_alive(ap)))) {
            None
        } else {
            let now = net::acr_monotonic_ns();
            let inner0 = al_wrap((dl_ns - 250000000));
            let inner_dl = (if (inner0 > now) { inner0 } else { now });
            let tag = now;
            let me: Pid<H3Ack> = self_();
            let rem_ms = al_wrap(al_div(al_wrap((dl_ns - now)), 1000000));
            let wait_ms = (if (rem_ms > 0) { rem_ms } else { 0 });
            monitor(ap);
            send(ap, acr_h3::H3Ctl::H3StopDeadline(me, tag, inner_dl));
            let __xar_msg = recv_timeout(wait_ms); // recv-match
            match __xar_msg {
                None => {
                    sup::exit_actor(ap, sym("kill"));
                    {
                        let __xar_msg_2 = recv_timeout(500); // recv-match
                        match __xar_msg_2 {
                            None => {
                                None;
                            }
                            Some(__xar_m) => {
                                if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                                    (|p| (p == ap))(head(tail(__xar_m)))) {
                                    let p = head(tail(__xar_m));
                                    true;
                                }
                            }
                        }
                    }
                    None
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_h3::H3Ack::H3Ok(..)) && (|tg, v| (tg == tag))(__xar_m.tag, __xar_m.v)) {
                        let tg = __xar_m.tag;
                        let v = __xar_m.v;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == ap))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        (v == 1)
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == ap))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        None
                    } else {
                        None
                    }
                }
            }
        }
    }

    /// Client helper actor: read server unidirectional streams, enforce critical stream uniqueness,
    /// drive RFC 9204 QPACK dynamic table streams, and track GOAWAY until the QUIC connection closes.
    // local
    // !caps: (!io !actors)
    fn client_ctl(c: q::Quicconn, tag: i64, goaway: i64, claimed: Vec<i64>, qctx: H3QpackCtx) -> Symbol {
        let __xar_msg = recv_timeout(60000); // recv-match
        match __xar_msg {
            None => {
                if al_truthy(&(conn_open(c))) {
                    client_ctl(c, tag, goaway, claimed, qctx)
                } else {
                    client_ctl_closed(goaway)
                }
            }
            Some(__xar_m) => {
                if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                    (|p| (p == q::quicconn_pid(c)))(head(tail(__xar_m)))) {
                    let p = head(tail(__xar_m));
                    client_ctl_closed(goaway)
                } else if (false && (tg == tag)) {
                    if ((sid < 0) && (!al_truthy(&(conn_open(c))))) {
                        client_ctl_closed(goaway)
                    } else if ((sid >= 0) && ((sid & 2) == 0)) {
                        q::quic_close(c, 259, "server-initiated bidirectional stream");
                        client_ctl_closed(goaway)
                    } else {
                        let ntag = sys_time_ns();
                        let me = self_();
                        if (sid >= 0) {
                            spawn(
                                (|| {
                                    uni_stream(c, sid, me, "", true)
                                }),
                                None
                            );
                        }
                        q::quic_accept_stream_async(c, ntag, 1000);
                        client_ctl(c, ntag, goaway, claimed, qctx)
                    }
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Claim(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let ty = __xar_m.ty;
                    let code = h3_uni_check(claimed, ty);
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, code));
                    client_ctl(c, tag, goaway, (if (code == 0) { cons(ty, claimed) } else { claimed }), qctx)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3PeerSettings(..)) {
                    let pcap = __xar_m.qcap;
                    let pblk = __xar_m.qblocked;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_on_settings(c, qctx, pcap, pblk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackEncBytes(..)) {
                    let chunk = __xar_m.data;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_on_enc(c, qctx, chunk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackDecBytes(..)) {
                    let chunk = __xar_m.data;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_on_dec(c, qctx, chunk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackEncReq(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let sid = __xar_m.sid;
                    let fields = __xar_m.fields;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_do_enc(c, qctx, reply, rtag, sid, fields))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackDecReq(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    let sid = __xar_m.sid;
                    let blk = __xar_m.blk;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_do_dec(c, qctx, reply, rtag, sid, blk))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackCancel(..)) {
                    let sid = __xar_m.sid;
                    client_ctl(c, tag, goaway, claimed, h3_qpack_cancel_sid(c, qctx, sid))
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3QpackStats(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    send(
                        reply,
                        acr_h3::H3Ack::H3Pair(
                            rtag,
                            qp::qpacktable_insert_count(h3qpackctx_enc_tbl(qctx)),
                            qp::qpacktable_insert_count(h3qpackctx_dec_tbl(qctx))
                        )
                    );
                    client_ctl(c, tag, goaway, claimed, qctx)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3GoawaySeen(..)) {
                    let id = __xar_m.id;
                    if ((goaway >= 0) && (id > goaway)) {
                        q::quic_close(c, 264, "GOAWAY id increased");
                        client_ctl(c, tag, goaway, claimed, qctx)
                    } else {
                        q::quic_set_goaway(c, id);
                        client_ctl(c, tag, id, claimed, qctx)
                    }
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Query(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                    client_ctl(c, tag, goaway, claimed, qctx)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Polling(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, 1));
                    client_ctl(c, tag, goaway, claimed, qctx)
                } else if matches!(__xar_m, acr_h3::H3Ctl::H3Stop(..)) {
                    let reply = __xar_m.reply;
                    let rtag = __xar_m.tag;
                    send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                    sym("stopped")
                } else {
                    None
                }
            }
        }
    }

    /// Client helper after the QUIC connection closed: answer queries without polling the connection.
    // local
    // !caps: !actors
    fn client_ctl_closed(goaway: i64) -> Symbol {
        let __xar_msg = recv_timeout(60000); // recv-match
        match __xar_msg {
            None => {
                sym("closed")
            }
            Some(__xar_m) => {
                match __xar_m {
                    acr_h3::H3Ctl::H3GoawaySeen(id) => {
                        client_ctl_closed((if (goaway < 0) { id } else { goaway }))
                    }
                    acr_h3::H3Ctl::H3Claim(reply, rtag, _) => {
                        send(reply, acr_h3::H3Ack::H3Ok(rtag, 0));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3Query(reply, rtag) => {
                        send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3Polling(reply, rtag) => {
                        send(reply, acr_h3::H3Ack::H3Ok(rtag, 0));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3QpackStats(reply, rtag) => {
                        send(reply, acr_h3::H3Ack::H3Pair(rtag, 0, 0));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3QpackDecReq(reply, rtag, _, _) => {
                        send(reply, acr_h3::H3Ack::H3DecReply(rtag, None, 512));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3QpackEncReq(reply, rtag, _, fields) => {
                        send(reply, acr_h3::H3Ack::H3EncReply(rtag, qpack_encode_field_section(fields)));
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3QpackCancel(_) => {
                        client_ctl_closed(goaway)
                    }
                    acr_h3::H3Ctl::H3Stop(reply, rtag) => {
                        send(reply, acr_h3::H3Ack::H3Ok(rtag, goaway));
                        sym("closed")
                    }
                }
            }
        }
    }

    /// Connect to an HTTP/3 server with explicit RFC 9204 QPACK dynamic table capacity and blocked-stream cap.
    // !caps: (!io !actors !fs-ro)
    pub fn acr_h3_connect_qpack(host: String, port: i64, cfg: q::Quicconfig, tmo: i64, qpack_cap: i64, qpack_blocked: i64) -> Option<H3Client> {
        let c = q::quic_connect(host, port, cfg, tmo);
        let qc = (if (qpack_cap < 0) { 0 } else { (if (qpack_cap > 65536) { 65536 } else { qpack_cap }) });
        let qb = (if (qpack_blocked < 0) { 0 } else { (if (qpack_blocked > 1024) { 1024 } else { qpack_blocked }) });
        if c.is_none() {
            None
        } else {
            let ctl = q::quic_open_stream(c, None);
            if ((ctl < 0) || (!(al_truthy(&(q::quic_stream_send(c, ctl, control_preface(qc, qb), None)))))) {
                q::quic_close(c, 258, "control stream");
                None
            } else {
                let qs = open_qpack_streams(c, qc);
                let qctx = h3_qpack_new(qc, qb, head(qs), tail(qs));
                let p = spawn(
                    (|| {
                        let tag = sys_time_ns();
                        monitor(q::quicconn_pid(c));
                        q::quic_accept_stream_async(c, tag, 1000);
                        client_ctl(c, tag, -1, None, qctx)
                    }),
                    None
                );
                make_h3client(c, ctl, p, host, (qc > 0))
            }
        }
    }

    /// Connect to an HTTP/3 server with static QPACK (SETTINGS_QPACK_MAX_TABLE_CAPACITY = 0).
    // !caps: (!io !actors !fs-ro)
    pub fn acr_h3_connect(host: String, port: i64, cfg: q::Quicconfig, tmo: i64) -> Option<H3Client> {
        acr_h3_connect_qpack(host, port, cfg, tmo, 0, 0)
    }

    /// Return a copy of cl sending explicit RFC 9114 :authority (e.g. "host:port") on requests.
    pub fn acr_h3_client_with_authority(cl: H3Client, authority: String) -> H3Client {
        h3client_with_host(cl, authority)
    }

    /// Wait up to rem-ms for H3Pair(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
    // local
    // !caps: !actors
    fn h3_await_pair(ctl: Pid<H3Ctl>, tag: i64, slice: i64, rem: i64) -> (i64, i64) {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, cons(0, 0))
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h3::H3Ack::H3Pair(tg, a, b) if (tg == tag) => {
                            cons(true, cons(a, b))
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            cons(0, 0)
        } else if al_truthy(&(__acr_rt_pid_alive(ctl))) {
            h3_await_pair(ctl, tag, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    cons(0, 0)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h3::H3Ack::H3Pair(tg, a, b) if (tg == tag) => {
                            cons(a, b)
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Wait up to rem-ms for H3Ok(tag) from ctl, fast-failing if ctl exits (zero leaked monitors).
    // local
    // !caps: !actors
    fn h3_await_ok(ctl: Pid<H3Ctl>, tag: i64, slice: i64, rem: i64) -> i64 {
        let w = (if (rem <= 0) { 0 } else { (if (rem < slice) { rem } else { slice }) });
        let got = {
            let __xar_msg = recv_timeout(w); // recv-match
            match __xar_msg {
                None => {
                    cons(None, -1)
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h3::H3Ack::H3Ok(tg, v) if (tg == tag) => {
                            cons(true, v)
                        }
                        _ => None
                    }
                }
            }
        };
        if al_truthy(&(head(got))) {
            tail(got)
        } else if (al_wrap((rem - w)) <= 0) {
            -1
        } else if al_truthy(&(__acr_rt_pid_alive(ctl))) {
            h3_await_ok(ctl, tag, (if (slice < 250) { al_wrap((slice * 2)) } else { 500 }), al_wrap((rem - w)))
        } else {
            let __xar_msg = recv_timeout(0); // recv-match
            match __xar_msg {
                None => {
                    -1
                }
                Some(__xar_m) => {
                    match __xar_m {
                        acr_h3::H3Ack::H3Ok(tg, v) if (tg == tag) => {
                            v
                        }
                        _ => None
                    }
                }
            }
        }
    }

    /// Return (encoder-insert-count . decoder-insert-count) for an HTTP/3 client connection (fast-fails if closed).
    // !caps: (!io !actors)
    pub fn acr_h3_qpack_stats(cl: H3Client) -> (i64, i64) {
        let ctl = h3client_ctl(cl);
        if (!al_truthy(&(__acr_rt_pid_alive(ctl)))) {
            cons(0, 0)
        } else {
            let tag = sys_time_ns();
            send(ctl, acr_h3::H3Ctl::H3QpackStats(self_(), tag));
            h3_await_pair(ctl, tag, 25, 5000)
        }
    }

    /// GOAWAY stream id received from the server, or -1 when none arrived yet or the client is closed.
    // !caps: (!io !actors)
    pub fn acr_h3_goaway(cl: H3Client) -> i64 {
        let ctl = h3client_ctl(cl);
        if (!al_truthy(&(__acr_rt_pid_alive(ctl)))) {
            -1
        } else {
            let tag = sys_time_ns();
            send(ctl, acr_h3::H3Ctl::H3Query(self_(), tag));
            h3_await_ok(ctl, tag, 25, 5000)
        }
    }

    /// Diagnostic hook: 1 while the client helper still polls the QUIC connection for peer streams, 0
    /// once it noticed the connection is gone, -1 when the helper does not answer or is closed.
    // !caps: (!io !actors)
    pub fn acr_h3_client_polling(cl: H3Client) -> i64 {
        let ctl = h3client_ctl(cl);
        if (!al_truthy(&(__acr_rt_pid_alive(ctl)))) {
            -1
        } else {
            let tag = sys_time_ns();
            send(ctl, acr_h3::H3Ctl::H3Polling(self_(), tag));
            h3_await_ok(ctl, tag, 25, 5000)
        }
    }

    /// Send one request on a new bidirectional stream (single-RPC quic-stream-rpc when static, or explicit
    /// stream open + stream-scoped QPACK dynamic encoding when QPACK is enabled) and wait up to tmo ms.
    // !caps: (!io !actors)
    pub fn acr_h3_request(cl: H3Client, method: String, path: String, headers: Vec<(String, String)>, body: String, tmo: i64) -> Option<H3Response> {
        acr_h3_request_cap(cl, method, path, headers, body, tmo, -1)
    }

    /// As acr-h3-request, but with max-bytes >= 0 a response whose DATA payload exceeds max-bytes is refused while
    /// it streams in: only its stream is cancelled (H3_REQUEST_CANCELLED) and nil is returned, so the shared QUIC
    /// connection keeps serving concurrent and later requests. A timed-out request is cancelled the same way.
    // !caps: (!io !actors)
    pub fn acr_h3_request_cap(cl: H3Client, method: String, path: String, headers: Vec<(String, String)>, body: String, tmo: i64, max_bytes: i64) -> Option<H3Response> {
        let __xar_m = acr_h3_request_cap_result(cl, method, path, headers, body, tmo, max_bytes);
        if false {
            r
        } else if false {
            None
        } else {
            None
        }
    }

    /// Capped request with a diagnostic result. 'frame-budget means too many empty DATA or extension frames;
    /// 'too-large, 'timeout, 'transport and 'invalid-response distinguish other known failures.
    // !caps: (!io !actors)
    pub fn acr_h3_request_cap_result(cl: H3Client, method: String, path: String, headers: Vec<(String, String)>, body: String, tmo: i64, max_bytes: i64) -> res::Result<H3Response, Symbol> {
        let c = h3client_conn(cl);
        let qon = h3client_qpack(cl);
        let base = vec![
            cons(":method", method),
            cons(":scheme", "https"),
            cons(":authority", h3client_host(cl)),
            cons(":path", path)
        ];
        let tail_2 = (if (body.len() > 0) { vec![cons("content-length", body.len().to_string())] } else { None });
        let fields = if headers.is_none() {
            (if tail_2.is_none() { base } else { append(base, tail_2) })
        } else {
            append(base, user_headers(lower_headers(headers, None), None), tail_2)
        };
        let tmo_c = h3_clamp_ms(tmo);
        let deadline = al_wrap((sys_time_ns() + al_wrap((tmo_c * 1000000))));
        let sc0 = make_h3scan(-1, 0, 0, "", ignorable_frame_limit(), 0, 0);
        if (!al_truthy(&(qon))) {
            let wire = h3_encode_frames(cons(acr_h3::H3Frame::H3Headers(qpack_encode_field_section(fields)), data_frames(body, 0, None)));
            let r0 = q::quic_stream_rpc(c, wire, tmo_c);
            if r0.is_none() {
                res::err(sym("transport"))
            } else {
                let sid = head(r0);
                let first = head(tail(r0));
                finish_response(cl, sid, read_response(c, sid, vec![first], first.len(), scan_chunk(sc0, first, 0), tail(tail(r0)), max_bytes, deadline), (method == "HEAD"), deadline)
            }
        } else if (acr_h3_goaway(cl) >= 0) {
            res::err(sym("transport"))
        } else {
            let sid = q::quic_open_stream(c, true);
            if (sid < 0) {
                res::err(sym("transport"))
            } else {
                let hblk = qpack_rpc_enc(h3client_ctl(cl), sid, fields);
                let wire = h3_encode_frames(cons(acr_h3::H3Frame::H3Headers(hblk), data_frames(body, 0, None)));
                let _s = q::quic_stream_send_async(c, sid, wire, true);
                finish_response(cl, sid, read_response(c, sid, vec![""], 0, sc0, None, max_bytes, deadline), (method == "HEAD"), deadline)
            }
        }
    }

    /// Parse the response or return a stream-local error. Only framing violations close the connection. Dynamic-QPACK
    /// decodes share the request deadline, and a parse cut short by it reports 'timeout.
    // local
    // !caps: (!io !actors)
    fn finish_response(cl: H3Client, sid: i64, rr: (Symbol, String), head_2: bool, deadline: i64) -> res::Result<H3Response, Symbol> {
        let c = h3client_conn(cl);
        let qon = h3client_qpack(cl);
        let tag = rr.0;
        let parsed = if al_eq(tag, sym("ok")) {
            parse_message_opt(rr.1, sid, h3client_ctl(cl), true, qon, deadline)
        } else {
            make_h3parsed(0, None, -1, "")
        };
        let code = h3parsed_code(parsed);
        let pr = parsed_response(parsed, head_2);
        if (code > 0) {
            q::quic_close(c, code, "frame not allowed on request stream");
            res::err(sym("invalid-response"))
        } else if (!pr.is_none()) {
            res::ok(pr)
        } else {
            if al_truthy(&(qon)) {
                send(h3client_ctl(cl), acr_h3::H3Ctl::H3QpackCancel(sid));
            }
            if al_eq(tag, sym("frame-budget")) {
                cancel_stream(c, sid, 263);
            } else if (al_eq(tag, sym("too-large")) || al_eq(tag, sym("timeout"))) {
                cancel_stream(c, sid, 268);
            } else {
                None;
            }
            res::err((if (!(al_eq(tag, sym("ok")))) { tag } else { (if (code < 0) { sym("timeout") } else { sym("invalid-response") }) }))
        }
    }

    /// Close the client: GOAWAY on the control stream, stop the helper (consuming its DOWN), then close QUIC.
    // !caps: (!io !actors)
    pub fn acr_h3_close(cl: H3Client) -> bool {
        let c = h3client_conn(cl);
        let ctl = h3client_ctl(cl);
        if al_truthy(&(__acr_rt_pid_alive(ctl))) {
            let tag = sys_time_ns();
            q::quic_stream_send(c, h3client_ctl_sid(cl), h3_encode_frame(acr_h3::H3Frame::H3Goaway(0)), None);
            monitor(ctl);
            send(ctl, acr_h3::H3Ctl::H3Stop(self_(), tag));
            let __xar_msg = recv_timeout(2000); // recv-match
            match __xar_msg {
                None => {
                    None;
                }
                Some(__xar_m) => {
                    if (matches!(__xar_m, acr_h3::H3Ack::H3Ok(..)) && (|tg| (tg == tag))(__xar_m.tag)) {
                        let tg = __xar_m.tag;
                        {
                            let __xar_msg_2 = recv_timeout(2000); // recv-match
                            match __xar_msg_2 {
                                None => {
                                    None;
                                }
                                Some(__xar_m_2) => {
                                    if ((is_pair(__xar_m_2) && (head(__xar_m_2) == sym("down")) && (is_pair(tail(__xar_m_2)) && (is_pair(tail(tail(__xar_m_2))) && tail(tail(tail(__xar_m_2))).is_none()))) &&
                                        (|p| (p == ctl))(head(tail(__xar_m_2)))) {
                                        let p = head(tail(__xar_m_2));
                                        true;
                                    }
                                }
                            }
                        }
                        true;
                    } else if ((is_pair(__xar_m) && (head(__xar_m) == sym("down")) && (is_pair(tail(__xar_m)) && (is_pair(tail(tail(__xar_m))) && tail(tail(tail(__xar_m))).is_none()))) &&
                        (|p| (p == ctl))(head(tail(__xar_m)))) {
                        let p = head(tail(__xar_m));
                        true;
                    }
                }
            }
        }
        q::quic_close(c, 256, "client done")
    }

}

