// [Alien pure view (rust) | 75 fns, 8 structs | 0 effectful]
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
fn al_vec_ref<T: Clone>(v: impl AsRef<[T]>, i: i64) -> T { let s = v.as_ref(); let k = if i < 0 { (s.len() as i64) + i } else { i }; s[k as usize].clone() }
fn al_mod(a: i64, b: i64) -> i64 { let m = a % b; if m != 0 && ((m < 0) != (b < 0)) { m + b } else { m } } // floored
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_h2_hpack {
    // export: h2frame, make-h2frame, h2frame-ftype, h2frame-flags, h2frame-stream-id, h2frame-payload, hpintok, hpinterr, hpackctx, hpdecok, hpdecerr, h2settingsvals, make-h2settingsvals, h2settingsvals-ok, h2settingsvals-err-code, h2settingsvals-hdr-tbl, h2settingsvals-init-win, h2settingsvals-max-frame, h2settingsvals-max-streams, h2settingsvals-min-hdr-tbl, h2settingsvals-peak-init-win, acr-h2-preface, read-u24-be, read-u32-be, read-u31-be, parse-dec, fx-min, fx-max, acr-h2-encode-frame, validate-h2-frame, acr-h2-frame-settings, acr-h2-frame-settings-ack, acr-h2-frame-ping, acr-h2-frame-goaway, acr-h2-frame-rst-stream, acr-h2-frame-window-update, strip-data-padding, strip-headers-envelope, parse-settings-loop, parse-settings-for-role, acr-h2-hpack-int-encode, hpack-int-decode, acr-h2-huffman-encode, acr-h2-huffman-decode, acr-h2-hpack-new, acr-h2-hpack-set-max-size, acr-h2-hpack-set-proto-max, acr-h2-hpack-encode, acr-h2-max-header-list, hpack-decode-block, acr-h2-default-max-body, acr-h2-max-conn-buffer, acr-h2-max-pending-ctl, acr-h2-max-ctl-frames, acr-h2-reader-window, hpackctx-entries, hpackctx-size, hpackctx-max-size, hpintres, hpackstrres, hpdecres, h2hufftable, hufftrieacc

    /// Decoded RFC 9113 HTTP/2 frame header and payload bytes.
    pub struct H2Frame {
        pub ftype: i64,
        pub flags: i64,
        pub stream_id: i64,
        pub payload: String,
    }

    pub fn make_h2frame(ftype: i64, flags: i64, stream_id: i64, payload: String) -> H2Frame {
        H2Frame { ftype, flags, stream_id, payload }
    }

    /// Internal result of decoding an HPACK prefix-coded integer (mirrors HpackIntRes).
    #[derive(Debug, Clone, PartialEq)]
    pub enum HpIntRes {
        HpIntOk(i64, i64),
        HpIntErr(String),
    }

    /// Result of decoding an HPACK string literal (value and next byte offset).
    #[derive(Debug, Clone, PartialEq)]
    pub enum HpackStrRes {
        HpackStrOk(String, i64),
        HpackStrErr(String),
    }

    /// RFC 7541 HPACK dynamic table state stored as an O(1)-indexed sequence map [tail..head) (head - 1 is newest).
    pub struct HpackCtx {
        pub table: HashMap<i64, (String, String)>,
        pub tail: i64,
        pub head: i64,
        pub size: i64,
        pub max_size: i64,
        pub proto_max_size: i64,
        pub huff: H2HuffTable,
        pub pending_upd: i64,
        pub static_names: HashMap<String, i64>,
    }

    pub fn make_hpackctx(table: HashMap<i64, (String, String)>, tail: i64, head: i64, size: i64, max_size: i64, proto_max_size: i64, huff: H2HuffTable, pending_upd: i64, static_names: HashMap<String, i64>) -> HpackCtx {
        HpackCtx { table, tail, head, size, max_size, proto_max_size, huff, pending_upd, static_names }
    }

    /// Internal result of decoding an HPACK header block (mirrors HpackDecodeRes).
    #[derive(Debug, Clone, PartialEq)]
    pub enum HpDecRes {
        HpDecOk(Vec<(String, String)>, HpackCtx),
        HpDecErr(String),
    }

    /// Parsed SETTINGS frame values threaded across updates, tracking minimum HEADER_TABLE_SIZE and
    /// peak INITIAL_WINDOW_SIZE across duplicate entries in one frame (RFC 9113 Section 6.5.3).
    pub struct H2SettingsVals {
        pub ok: bool,
        pub err_code: i64,
        pub hdr_tbl: i64,
        pub init_win: i64,
        pub max_frame: i64,
        pub max_streams: i64,
        pub min_hdr_tbl: i64,
        pub peak_init_win: i64,
    }

    pub fn make_h2settingsvals(ok: bool, err_code: i64, hdr_tbl: i64, init_win: i64, max_frame: i64, max_streams: i64, min_hdr_tbl: i64, peak_init_win: i64) -> H2SettingsVals {
        H2SettingsVals { ok, err_code, hdr_tbl, init_win, max_frame, max_streams, min_hdr_tbl, peak_init_win }
    }

    /// Precomputed RFC 7541 Appendix B Huffman encode/decode tables.
    pub struct H2HuffTable {
        pub codes: Vec<i64>,
        pub lens: Vec<i64>,
        pub trie_left: Vec<i64>,
        pub trie_right: Vec<i64>,
        pub trie_sym: Vec<i64>,
    }

    pub fn make_h2hufftable(codes: Vec<i64>, lens: Vec<i64>, trie_left: Vec<i64>, trie_right: Vec<i64>, trie_sym: Vec<i64>) -> H2HuffTable {
        H2HuffTable { codes, lens, trie_left, trie_right, trie_sym }
    }

    /// State threaded while inserting symbols into the Huffman binary decode trie.
    pub struct HuffTrieAcc {
        pub left: Vec<i64>,
        pub right: Vec<i64>,
        pub syms: Vec<i64>,
        pub alloc: i64,
    }

    pub fn make_hufftrieacc(left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, alloc: i64) -> HuffTrieAcc {
        HuffTrieAcc { left, right, syms, alloc }
    }

    /// Return the 24-byte RFC 9113 client connection preface.
    pub fn acr_h2_preface() -> String {
        "PRI * HTTP/2.0\r\n\r\nSM\r\n\r\n"
    }

    /// Encode an unsigned 16-bit integer as 2 big-endian bytes.
    // local
    fn u16_be(v: i64) -> String {
        bytes_concat(vec![bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255))])
    }

    /// Reverse an unsigned 32-bit word for network-order reads and writes.
    // local
    fn swap_u32(v: i64) -> i64 {
        (al_wrap(((v & 255) << 24)) | (al_wrap(((v & 65280) << 8)) | (((v >> 8) & 65280) | ((v >> 24) & 255))))
    }

    /// Encode an unsigned 32-bit integer as 4 big-endian bytes.
    // local
    fn u32_be(v: i64) -> String {
        bytes_u32(swap_u32(v))
    }

    /// Read an unsigned 16-bit big-endian integer from s at offset off.
    // local
    fn read_u16_be(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))
    }

    /// Read an unsigned 24-bit big-endian integer from s at offset off.
    pub fn read_u24_be(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 16)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 8)) | al_at(s, al_wrap((off + 2)))))
    }

    /// Read an unsigned 32-bit big-endian integer from s at offset off.
    pub fn read_u32_be(s: String, off: i64) -> i64 {
        swap_u32(bytes_u32_at(s, off))
    }

    /// Read a 31-bit big-endian integer (masking the reserved MSB) from s at offset off.
    pub fn read_u31_be(s: String, off: i64) -> i64 {
        (read_u32_be(s, off) & 2147483647)
    }

    /// Parse a non-negative ASCII decimal integer string, returning -1 on invalid input.
    // local
    fn parse_dec_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else {
            let c = al_at(s, i);
            if ((c < 48) || (c > 57)) {
                -1
            } else {
                parse_dec_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + al_wrap((c - 48)))))
            }
        }
    }

    /// Parse a non-empty ASCII decimal string into an integer, or -1 if malformed.
    pub fn parse_dec(s: String) -> i64 {
        let n = s.len();
        if ((n <= 0) || (n > 12)) {
            -1
        } else {
            parse_dec_loop(s, 0, n, 0)
        }
    }

    /// Return the smaller of two fixnums.
    pub fn fx_min(a: i64, b: i64) -> i64 {
        if (a < b) {
            a
        } else {
            b
        }
    }

    /// Return the larger of two fixnums.
    pub fn fx_max(a: i64, b: i64) -> i64 {
        if (a > b) {
            a
        } else {
            b
        }
    }

    /// Encode one RFC 9113 frame with 9-byte header (24-bit len, 8-bit type, 8-bit flags, 31-bit stream ID).
    pub fn acr_h2_encode_frame(ftype: i64, flags: i64, stream_id: i64, payload: String) -> String {
        let plen = payload.len();
        let sid = (stream_id & 2147483647);
        concat(u32_be((al_wrap(((plen & 16777215) << 8)) | (ftype & 255))), bytes_byte((flags & 255)), u32_be(sid), payload)
    }

    /// Validate padding length inside a PADDED DATA or HEADERS payload, returning t if valid.
    // local
    fn validate_padded_payload(ftype: i64, flags: i64, payload: String) -> bool {
        let plen = payload.len();
        let is_padded = (!((flags & 8) == 0));
        let is_prio = ((ftype == 1) && (!((flags & 32) == 0)));
        let prio_bytes = (if al_truthy(&(is_prio)) { 5 } else { 0 });
        if (!al_truthy(&(is_padded))) {
            (plen >= prio_bytes)
        } else if (plen < al_wrap((1 + prio_bytes))) {
            None
        } else {
            let pad_len = al_at(payload, 0);
            (al_wrap((1 + al_wrap((prio_bytes + pad_len)))) <= plen)
        }
    }

    /// Validate RFC 9113 stream ID, length, and flag constraints for one decoded frame.
    pub fn validate_h2_frame(frame: H2Frame) -> Option<(i64, String)> {
        let ftype = h2frame_ftype(frame);
        let flags = h2frame_flags(frame);
        let sid = h2frame_stream_id(frame);
        let payload = h2frame_payload(frame);
        let plen = h2frame_payload(frame).len();
        if (ftype == 0) {
            if (sid == 0) {
                cons(1, "DATA frame on stream 0")
            } else if (!(al_truthy(&(validate_padded_payload(0, flags, payload))))) {
                cons(1, "DATA pad length exceeds payload")
            } else {
                None
            }
        } else if (ftype == 1) {
            if (sid == 0) {
                cons(1, "HEADERS frame on stream 0")
            } else if (!(al_truthy(&(validate_padded_payload(1, flags, payload))))) {
                cons(1, "HEADERS pad/priority exceeds payload")
            } else if ((!((flags & 32) == 0)) &&
                (read_u31_be(payload, (if (!((flags & 8) == 0)) { 1 } else { 0 })) == sid)) {
                cons(1, "HEADERS stream cannot depend on itself")
            } else {
                None
            }
        } else if (ftype == 2) {
            if (sid == 0) {
                cons(1, "PRIORITY frame on stream 0")
            } else if (!(plen == 5)) {
                cons(6, "PRIORITY frame length must be 5")
            } else if (read_u31_be(payload, 0) == sid) {
                cons(1, "PRIORITY stream cannot depend on itself")
            } else {
                None
            }
        } else if (ftype == 3) {
            if (sid == 0) {
                cons(1, "RST_STREAM frame on stream 0")
            } else if (!(plen == 4)) {
                cons(6, "RST_STREAM frame length must be 4")
            } else {
                None
            }
        } else if (ftype == 4) {
            let ack = (!((flags & 1) == 0));
            if (!(sid == 0)) {
                cons(1, "SETTINGS frame on non-zero stream")
            } else if (al_truthy(&(ack)) && (!(plen == 0))) {
                cons(6, "SETTINGS ACK must have zero length")
            } else if (!(al_mod(plen, 6) == 0)) {
                cons(6, "SETTINGS length must be a multiple of 6")
            } else {
                None
            }
        } else if (ftype == 5) {
            let padded = (!((flags & 8) == 0));
            let hdr = (if al_truthy(&(padded)) { 5 } else { 4 });
            if (sid == 0) {
                cons(1, "PUSH_PROMISE frame on stream 0")
            } else if (plen < hdr) {
                cons(6, "PUSH_PROMISE frame too short")
            } else if (al_truthy(&(padded)) && (al_wrap((hdr + al_at(payload, 0))) > plen)) {
                cons(1, "PUSH_PROMISE padding exceeds payload")
            } else if (read_u31_be(payload, (if al_truthy(&(padded)) { 1 } else { 0 })) == 0) {
                cons(1, "PUSH_PROMISE promised stream ID is 0")
            } else {
                None
            }
        } else if (ftype == 6) {
            if (!(sid == 0)) {
                cons(1, "PING frame on non-zero stream")
            } else if (!(plen == 8)) {
                cons(6, "PING frame length must be 8")
            } else {
                None
            }
        } else if (ftype == 7) {
            if (!(sid == 0)) {
                cons(1, "GOAWAY frame on non-zero stream")
            } else if (plen < 8) {
                cons(6, "GOAWAY frame length must be >= 8")
            } else {
                None
            }
        } else if (ftype == 8) {
            if (!(plen == 4)) {
                cons(6, "WINDOW_UPDATE frame length must be 4")
            } else if (read_u31_be(payload, 0) == 0) {
                cons(1, "WINDOW_UPDATE increment must be > 0")
            } else {
                None
            }
        } else if (ftype == 9) {
            if (sid == 0) {
                cons(1, "CONTINUATION frame on stream 0")
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Encode a list of (id . value) settings pairs into a SETTINGS frame payload.
    // local
    fn encode_settings_loop(pairs: Vec<(i64, i64)>, acc: Vec<String>) -> String {
        if pairs.is_none() {
            bytes_concat(reverse(acc))
        } else {
            let p = head(pairs);
            let chunk = concat(u16_be(head(p)), u32_be(tail(p)));
            encode_settings_loop(tail(pairs), cons(chunk, acc))
        }
    }

    /// Build a SETTINGS frame from a list of (setting-id . value) pairs.
    pub fn acr_h2_frame_settings(pairs: Vec<(i64, i64)>) -> String {
        acr_h2_encode_frame(4, 0, 0, encode_settings_loop(pairs, None))
    }

    /// Build an empty SETTINGS ACK frame.
    pub fn acr_h2_frame_settings_ack() -> String {
        acr_h2_encode_frame(4, 1, 0, "")
    }

    /// Build a PING (ack=nil) or PING ACK (ack=t) frame with an 8-byte opaque payload.
    pub fn acr_h2_frame_ping(opaque8: String, ack: bool) -> String {
        let n = opaque8.len();
        let p8 = (if (n == 8) { opaque8 } else { (if (n > 8) { (&opaque8[0..8] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { concat(opaque8, (&(concat(bytes_u32(0), bytes_u32(0)))[0..al_wrap((8 - n))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)) }) });
        acr_h2_encode_frame(6, (if al_truthy(&(ack)) { 1 } else { 0 }), 0, p8)
    }

    /// Build a GOAWAY frame carrying last-stream-id, error-code, and optional debug bytes.
    pub fn acr_h2_frame_goaway(last_sid: i64, err_code: i64, debug: String) -> String {
        let payload = concat(u32_be((last_sid & 2147483647)), u32_be(err_code), debug);
        acr_h2_encode_frame(7, 0, 0, payload)
    }

    /// Build a RST_STREAM frame for stream-id with a 32-bit error code.
    pub fn acr_h2_frame_rst_stream(sid: i64, err_code: i64) -> String {
        acr_h2_encode_frame(3, 0, sid, u32_be(err_code))
    }

    /// Build a WINDOW_UPDATE frame for stream-id (0 for connection) with a 31-bit increment.
    pub fn acr_h2_frame_window_update(sid: i64, inc: i64) -> String {
        acr_h2_encode_frame(8, 0, sid, u32_be((inc & 2147483647)))
    }

    /// Strip optional PADDED bytes from a DATA frame payload, failing closed to "" on malformed bounds.
    pub fn strip_data_padding(flags: i64, payload: String) -> String {
        if ((flags & 8) == 0) {
            payload
        } else {
            let plen = payload.len();
            if (plen < 1) {
                ""
            } else {
                let end = al_wrap((plen - al_at(payload, 0)));
                if (end <= 1) {
                    ""
                } else {
                    (&payload[1..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            }
        }
    }

    /// Strip optional PADDED and PRIORITY fields from a HEADERS frame payload, failing closed to "" on bad bounds.
    pub fn strip_headers_envelope(flags: i64, payload: String) -> String {
        let plen = payload.len();
        let is_padded = (!((flags & 8) == 0));
        let is_prio = (!((flags & 32) == 0));
        let start = al_wrap(((if al_truthy(&(is_padded)) { 1 } else { 0 }) + (if al_truthy(&(is_prio)) { 5 } else { 0 })));
        if (plen < start) {
            ""
        } else {
            let end = al_wrap((plen - (if al_truthy(&(is_padded)) { al_at(payload, 0) } else { 0 })));
            if (end <= start) {
                ""
            } else {
                (&payload[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }

    /// Inner loop parsing validated 6-byte SETTINGS entries from payload[off..plen).
    // local
    fn parse_settings_for_role_loop(payload: String, off: i64, plen: i64, st: H2SettingsVals, from_server: bool) -> H2SettingsVals {
        if (off >= plen) {
            st
        } else {
            let id = read_u16_be(payload, off);
            let val = read_u32_be(payload, al_wrap((off + 2)));
            let next = al_wrap((off + 6));
            if (id == 1) {
                parse_settings_for_role_loop(payload, next, plen, h2settingsvals_with_min_hdr_tbl(
                    h2settingsvals_with_hdr_tbl(st, val),
                    fx_min(h2settingsvals_min_hdr_tbl(st), val)
                ), from_server)
            } else if (id == 2) {
                if ((val == 0) || ((!al_truthy(&(from_server))) && (val == 1))) {
                    parse_settings_for_role_loop(payload, next, plen, st, from_server)
                } else {
                    make_h2settingsvals(None, 1, 0, 0, 0, 0, 0, 0)
                }
            } else if (id == 3) {
                parse_settings_for_role_loop(payload, next, plen, h2settingsvals_with_max_streams(st, val), from_server)
            } else if (id == 4) {
                if (val > 2147483647) {
                    make_h2settingsvals(None, 3, 0, 0, 0, 0, 0, 0)
                } else {
                    parse_settings_for_role_loop(payload, next, plen, h2settingsvals_with_peak_init_win(
                        h2settingsvals_with_init_win(st, val),
                        fx_max(h2settingsvals_peak_init_win(st), val)
                    ), from_server)
                }
            } else if (id == 5) {
                if ((val < 16384) || (val > 16777215)) {
                    make_h2settingsvals(None, 1, 0, 0, 0, 0, 0, 0)
                } else {
                    parse_settings_for_role_loop(payload, next, plen, h2settingsvals_with_max_frame(st, val), from_server)
                }
            } else {
                parse_settings_for_role_loop(payload, next, plen, st, from_server)
            }
        }
    }

    /// Parse and validate a SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2 and 6.5.3).
    /// When from-server is t, SETTINGS_ENABLE_PUSH must be 0 per Section 6.5.2.
    pub fn parse_settings_for_role(payload: String, off: i64, plen: i64, st: H2SettingsVals, from_server: bool) -> H2SettingsVals {
        if ((off < 0) ||
            (plen < off) ||
            (plen > payload.len()) ||
            (!(al_mod(al_wrap((plen - off)), 6) == 0))) {
            make_h2settingsvals(None, 6, 0, 0, 0, 0, 0, 0)
        } else {
            parse_settings_for_role_loop(payload, off, plen, st, from_server)
        }
    }

    /// Parse and validate a client SETTINGS payload into H2SettingsVals (RFC 9113 Section 6.5.2).
    pub fn parse_settings_loop(payload: String, off: i64, plen: i64, st: H2SettingsVals) -> H2SettingsVals {
        parse_settings_for_role(payload, off, plen, st, None)
    }

    /// Encode continuation octets of a multi-byte HPACK integer after the prefix byte.
    // local
    fn hpack_int_cont_loop(rem: i64, acc: Vec<String>) -> String {
        if (rem < 128) {
            bytes_concat(reverse(cons(bytes_byte(rem), acc)))
        } else {
            hpack_int_cont_loop((rem >> 7), cons(bytes_byte(((rem & 127) | 128)), acc))
        }
    }

    /// Encode non-negative integer val using RFC 7541 N-bit prefix coding ORed with prefix-bits.
    pub fn acr_h2_hpack_int_encode(val: i64, prefix_bits: i64, n: i64) -> String {
        let v = (if (val < 0) { 0 } else { val });
        let nb = (if (n < 1) { 1 } else { (if (n > 8) { 8 } else { n }) });
        let max_p = al_wrap((al_wrap((1 << (nb & 63))) - 1));
        if (v < max_p) {
            bytes_byte((prefix_bits | v))
        } else {
            hpack_int_cont_loop(al_wrap((v - max_p)), vec![bytes_byte((prefix_bits | max_p))])
        }
    }

    /// Decode continuation octets of a multi-byte HPACK integer with 31-bit overflow protection.
    // local
    fn hpack_int_dec_loop(s: String, pos: i64, end: i64, acc: i64, shift: i64) -> HpIntRes {
        if (pos >= end) {
            acr_h2_hpack::HpIntRes::HpIntErr("truncated HPACK integer")
        } else {
            let b = al_at(s, pos);
            let low7 = (b & 127);
            if ((shift > 28) || ((shift == 28) && (low7 > 7))) {
                acr_h2_hpack::HpIntRes::HpIntErr("HPACK integer overflow")
            } else {
                let nacc = al_wrap((acc + al_wrap((low7 << (shift & 63)))));
                if (nacc > 2147483647) {
                    acr_h2_hpack::HpIntRes::HpIntErr("HPACK integer exceeds 31-bit limit")
                } else if ((b & 128) == 0) {
                    acr_h2_hpack::HpIntRes::HpIntOk(nacc, al_wrap((pos + 1)))
                } else {
                    hpack_int_dec_loop(s, al_wrap((pos + 1)), end, nacc, al_wrap((shift + 7)))
                }
            }
        }
    }

    /// Decode an RFC 7541 N-bit prefix-coded integer from s starting at pos (1 <= n <= 8, 0 <= pos < len s).
    pub fn hpack_int_decode(s: String, pos: i64, n: i64) -> HpIntRes {
        let end = s.len();
        if ((pos < 0) || (pos >= end)) {
            acr_h2_hpack::HpIntRes::HpIntErr("empty input for HPACK integer")
        } else if ((n < 1) || (n > 8)) {
            acr_h2_hpack::HpIntRes::HpIntErr("invalid HPACK integer prefix bits")
        } else {
            let max_p = al_wrap((al_wrap((1 << (n & 63))) - 1));
            let val = (al_at(s, pos) & max_p);
            if (val < max_p) {
                acr_h2_hpack::HpIntRes::HpIntOk(val, al_wrap((pos + 1)))
            } else {
                hpack_int_dec_loop(s, al_wrap((pos + 1)), end, val, 0)
            }
        }
    }

    /// Return the 257-element RFC 7541 Appendix B Huffman code bit-length vector (0..255 + EOS=256).
    // local
    fn huff_bitlens_vec() -> Vec<i64> {
        vec![
            13,
            23,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            24,
            30,
            28,
            28,
            30,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            30,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            28,
            6,
            10,
            10,
            12,
            13,
            6,
            8,
            11,
            10,
            10,
            8,
            11,
            8,
            6,
            6,
            6,
            5,
            5,
            5,
            6,
            6,
            6,
            6,
            6,
            6,
            6,
            7,
            8,
            15,
            6,
            12,
            10,
            13,
            6,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            7,
            8,
            7,
            8,
            13,
            19,
            13,
            14,
            6,
            15,
            5,
            6,
            5,
            6,
            5,
            6,
            6,
            6,
            5,
            7,
            7,
            6,
            6,
            6,
            5,
            6,
            7,
            6,
            5,
            5,
            6,
            7,
            7,
            7,
            7,
            7,
            15,
            11,
            14,
            13,
            28,
            20,
            22,
            20,
            20,
            22,
            22,
            22,
            23,
            22,
            23,
            23,
            23,
            23,
            23,
            24,
            23,
            24,
            24,
            22,
            23,
            24,
            23,
            23,
            23,
            23,
            21,
            22,
            23,
            22,
            23,
            23,
            24,
            22,
            21,
            20,
            22,
            22,
            23,
            23,
            21,
            23,
            22,
            22,
            24,
            21,
            22,
            23,
            23,
            21,
            21,
            22,
            21,
            23,
            22,
            23,
            23,
            20,
            22,
            22,
            22,
            23,
            22,
            22,
            23,
            26,
            26,
            20,
            19,
            22,
            23,
            22,
            25,
            26,
            26,
            26,
            27,
            27,
            26,
            24,
            25,
            19,
            21,
            26,
            27,
            27,
            26,
            27,
            24,
            21,
            21,
            26,
            26,
            28,
            27,
            27,
            27,
            20,
            24,
            20,
            21,
            22,
            21,
            21,
            23,
            22,
            22,
            25,
            25,
            24,
            24,
            26,
            23,
            26,
            27,
            26,
            26,
            27,
            27,
            27,
            27,
            27,
            28,
            27,
            27,
            27,
            27,
            27,
            26,
            30
        ]
    }

    /// Count how many Huffman symbols have each bit length 1..30.
    // local
    fn huff_count_lens(lens: Vec<i64>, i: i64, counts: Vec<i64>) -> Vec<i64> {
        if (i >= 257) {
            counts
        } else {
            let bl = al_at(lens, i);
            let c1 = i64_vec_set(counts, bl, al_wrap((al_vec_ref(counts, bl) + 1)));
            huff_count_lens(lens, al_wrap((i + 1)), c1)
        }
    }

    /// Compute the starting canonical Huffman code for each bit length 1..30.
    // local
    fn huff_next_codes(counts: Vec<i64>, bl: i64, code: i64, next_c: Vec<i64>) -> Vec<i64> {
        if (bl > 30) {
            next_c
        } else {
            let nc = al_wrap((al_wrap((code + al_vec_ref(counts, al_wrap((bl - 1))))) << 1));
            let next_c1 = i64_vec_set(next_c, bl, nc);
            huff_next_codes(counts, al_wrap((bl + 1)), nc, next_c1)
        }
    }

    /// Assign canonical Huffman codewords for symbols 0..256 in ascending symbol order.
    // local
    fn huff_assign_codes(lens: Vec<i64>, next_c: Vec<i64>, i: i64, codes: Vec<i64>) -> Vec<i64> {
        if (i >= 257) {
            codes
        } else {
            let bl = al_at(lens, i);
            let c = al_vec_ref(next_c, bl);
            let codes1 = i64_vec_set(codes, i, c);
            let next_c1 = i64_vec_set(next_c, bl, al_wrap((c + 1)));
            huff_assign_codes(lens, next_c1, al_wrap((i + 1)), codes1)
        }
    }

    /// Insert one Huffman symbol codeword into the binary decode trie, returning updated HuffTrieAcc.
    // local
    fn huff_trie_insert_bits(left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, node: i64, code: i64, bit_idx: i64, sym_2: i64, alloc: i64) -> HuffTrieAcc {
        if (bit_idx < 0) {
            make_hufftrieacc(left, right, i64_vec_set(syms, node, sym_2), alloc)
        } else {
            let b = ((code >> (bit_idx & 63)) & 1);
            let child = (if (b == 0) { al_vec_ref(left, node) } else { al_vec_ref(right, node) });
            if (child >= 0) {
                huff_trie_insert_bits(left, right, syms, child, code, al_wrap((bit_idx - 1)), sym_2, alloc)
            } else {
                let nn = alloc;
                if (b == 0) {
                    huff_trie_insert_bits(i64_vec_set(left, node, nn), right, syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
                } else {
                    huff_trie_insert_bits(left, i64_vec_set(right, node, nn), syms, nn, code, al_wrap((bit_idx - 1)), sym_2, al_wrap((alloc + 1)))
                }
            }
        }
    }

    /// Populate the Huffman decode trie for all 257 symbols (0..255 + EOS=256).
    // local
    fn huff_trie_build(codes: Vec<i64>, lens: Vec<i64>, left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, i: i64, alloc: i64) -> HuffTrieAcc {
        if (i >= 257) {
            make_hufftrieacc(left, right, syms, alloc)
        } else {
            let acc1 = huff_trie_insert_bits(left, right, syms, 0, al_vec_ref(codes, i), al_wrap((al_at(lens, i) - 1)), i, alloc);
            huff_trie_build(codes, lens, hufftrieacc_left(acc1), hufftrieacc_right(acc1), hufftrieacc_syms(acc1), al_wrap((i + 1)), hufftrieacc_alloc(acc1))
        }
    }

    /// Construct the complete RFC 7541 Appendix B Huffman encode and decode tables.
    // local
    fn build_huff_table() -> H2HuffTable {
        let lens = huff_bitlens_vec();
        let counts = huff_count_lens(lens, 0, vec![0; (32) as usize]);
        let next_c = huff_next_codes(counts, 1, 0, vec![0; (32) as usize]);
        let codes = huff_assign_codes(lens, next_c, 0, vec![0; (257) as usize]);
        let tacc = huff_trie_build(codes, lens, vec![-1; (520) as usize], vec![-1; (520) as usize], vec![-1; (520) as usize], 0, 1);
        make_h2hufftable(
            codes,
            lens,
            hufftrieacc_left(tacc),
            hufftrieacc_right(tacc),
            hufftrieacc_syms(tacc)
        )
    }

    /// Drain the up-to-four trailing bytes (lowest byte first) and join output once.
    // local
    fn huff_finish(word: i64, n: i64, out: Vec<String>) -> String {
        if (n == 0) {
            bytes_concat(reverse(out))
        } else {
            huff_finish((word >> 8), al_wrap((n - 1)), cons(bytes_byte(word), out))
        }
    }

    /// Encode full words without a temporary per input byte; keeps nbits <= 23 so nb1 <= 53 << 60 (never touches bit 60).
    // local
    fn huff_encode_loop(s: String, i: i64, n: i64, codes: Vec<i64>, lens: Vec<i64>, acc: i64, nbits: i64, out: Vec<String>) -> String {
        if (i >= n) {
            let pad = (al_wrap((0 - nbits)) & 7);
            let tail_2 = (al_wrap((acc << (pad & 63))) | al_wrap((al_wrap((1 << (pad & 63))) - 1)));
            let bits = al_wrap((nbits + pad));
            if (bits == 0) {
                huff_finish(0, 0, out)
            } else {
                huff_finish(swap_u32(al_wrap((tail_2 << (al_wrap((32 - bits)) & 63)))), (bits >> 3), out)
            }
        } else {
            let b = al_at(s, i);
            let bl = al_at(lens, b);
            let acc1 = (al_wrap((acc << (bl & 63))) | al_vec_ref(codes, b));
            let nb1 = al_wrap((nbits + bl));
            if (nb1 >= 32) {
                let rem = al_wrap((nb1 - 32));
                let word = ((acc1 >> (rem & 63)) & 4294967295);
                huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, (if (rem == 0) { 0 } else { (acc1 & al_wrap((al_wrap((1 << (rem & 63))) - 1))) }), rem, cons(u32_be(word), out))
            } else if (nb1 >= 24) {
                let rem = al_wrap((nb1 - 16));
                let w16 = ((acc1 >> (rem & 63)) & 65535);
                huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, (acc1 & al_wrap((al_wrap((1 << (rem & 63))) - 1))), rem, cons(concat(bytes_byte((w16 >> 8)), bytes_byte((w16 & 255))), out))
            } else {
                huff_encode_loop(s, al_wrap((i + 1)), n, codes, lens, acc1, nb1, out)
            }
        }
    }

    /// Encode s using a prebuilt RFC 7541 Appendix B Huffman table.
    // local
    fn huff_encode_with_table(ht: H2HuffTable, s: String) -> String {
        huff_encode_loop(s, 0, s.len(), h2hufftable_codes(ht), h2hufftable_lens(ht), 0, 0, None)
    }

    /// Encode s using RFC 7541 Appendix B Huffman coding.
    pub fn acr_h2_huffman_encode(s: String) -> String {
        huff_encode_with_table(build_huff_table(), s)
    }

    /// Traverse the trie within each input byte, carrying scalar state across byte boundaries.
    /// Check the output limit before accepting each symbol, even when the word is not yet flushed.
    // local
    fn huff_decode_loop(s: String, i: i64, n: i64, oct: i64, bit_idx: i64, node: i64, bits_in_sym: i64, all_ones: bool, left: Vec<i64>, right: Vec<i64>, syms: Vec<i64>, word: i64, out: Vec<String>, count: i64, limit: i64) -> HpackStrRes {
        if (bit_idx < 0) {
            if (i >= n) {
                if ((bits_in_sym <= 7) && ((bits_in_sym == 0) || al_truthy(&(all_ones)))) {
                    acr_h2_hpack::HpackStrRes::HpackStrOk(huff_finish(word, (count & 3), out), n)
                } else {
                    acr_h2_hpack::HpackStrRes::HpackStrErr("invalid HPACK Huffman string")
                }
            } else {
                huff_decode_loop(s, al_wrap((i + 1)), n, al_at(s, i), 7, node, bits_in_sym, all_ones, left, right, syms, word, out, count, limit)
            }
        } else {
            let b = ((oct >> (bit_idx & 63)) & 1);
            let next = (if (b == 0) { al_vec_ref(left, node) } else { al_vec_ref(right, node) });
            let bit1 = al_wrap((bit_idx - 1));
            if (next < 0) {
                acr_h2_hpack::HpackStrRes::HpackStrErr("invalid HPACK Huffman string")
            } else {
                let symbol = al_vec_ref(syms, next);
                if (symbol == 256) {
                    acr_h2_hpack::HpackStrRes::HpackStrErr("invalid HPACK Huffman string")
                } else if (symbol < 0) {
                    huff_decode_loop(s, i, n, oct, bit1, next, al_wrap((bits_in_sym + 1)), (if al_truthy(&(all_ones)) { (b == 1) } else { None }), left, right, syms, word, out, count, limit)
                } else if (count >= limit) {
                    acr_h2_hpack::HpackStrRes::HpackStrErr(hpack_list_err())
                } else {
                    let slot = (count & 3);
                    let word1 = (word | al_wrap((symbol << (al_wrap((slot << 3)) & 63))));
                    if (slot == 3) {
                        huff_decode_loop(s, i, n, oct, bit1, 0, 0, true, left, right, syms, 0, cons(bytes_u32(word1), out), al_wrap((count + 1)), limit)
                    } else {
                        huff_decode_loop(s, i, n, oct, bit1, 0, 0, true, left, right, syms, word1, out, al_wrap((count + 1)), limit)
                    }
                }
            }
        }
    }

    /// Decode directly from a checked input range, allowing at most limit decoded bytes.
    // local
    fn huff_decode_bounded(ht: H2HuffTable, s: String, start: i64, end: i64, limit: i64) -> HpackStrRes {
        huff_decode_loop(s, start, end, 0, -1, 0, 0, true, h2hufftable_trie_left(ht), h2hufftable_trie_right(ht), h2hufftable_trie_sym(ht), 0, None, 0, limit)
    }

    /// Decode a Huffman-encoded string using a prebuilt RFC 7541 Appendix B Huffman table.
    // local
    fn huff_decode_with_table(ht: H2HuffTable, s: String) -> Option<String> {
        match huff_decode_bounded(ht, s, 0, s.len(), al_wrap((s.len() * 2))) {
            acr_h2_hpack::HpackStrRes::HpackStrOk(v, np) => {
                v
            }
            acr_h2_hpack::HpackStrRes::HpackStrErr(detail) => {
                None
            }
        }
    }

    /// Decode an RFC 7541 Appendix B Huffman-encoded byte string, returning nil on invalid code or padding.
    pub fn acr_h2_huffman_decode(s: String) -> Option<String> {
        huff_decode_with_table(build_huff_table(), s)
    }

    /// RFC 7541 Appendix A in wire-index order; slot zero is not a valid index.
    // local
    fn hpack_static_entries() -> Vec<(String, String)> {
        vec![""(""), ":authority"(""), ":method"("GET"), ":method"("POST"), ":path"("/"), ":path"("/index.html"), ":scheme"("http"), ":scheme"("https"), ":status"("200"), ":status"("204"), ":status"("206"), ":status"("304"), ":status"("400"), ":status"("404"), ":status"("500"), "accept-charset"(""), "accept-encoding"("gzip, deflate"), "accept-language"(""), "accept-ranges"(""), "accept"(""), "access-control-allow-origin"(""), "age"(""), "allow"(""), "authorization"(""), "cache-control"(""), "content-disposition"(""), "content-encoding"(""), "content-language"(""), "content-length"(""), "content-location"(""), "content-range"(""), "content-type"(""), "cookie"(""), "date"(""), "etag"(""), "expect"(""), "expires"(""), "from"(""), "host"(""), "if-match"(""), "if-modified-since"(""), "if-none-match"(""), "if-range"(""), "if-unmodified-since"(""), "last-modified"(""), "link"(""), "location"(""), "max-forwards"(""), "proxy-authenticate"(""), "proxy-authorization"(""), "range"(""), "referer"(""), "refresh"(""), "retry-after"(""), "server"(""), "set-cookie"(""), "strict-transport-security"(""), "transfer-encoding"(""), "user-agent"(""), "vary"(""), "via"(""), "www-authenticate"("")]
    }

    /// Build the name-to-first-index lookup once when creating a context, from the wire table.
    // local
    fn hpack_index_names(idx: i64, names: HashMap<String, i64>) -> HashMap<String, i64> {
        if (idx == 0) {
            names
        } else {
            hpack_index_names(al_wrap((idx - 1)), map_put(names, head(al_at(hpack_static_entries(), idx)), idx))
        }
    }

    /// Compute the RFC 7541 Section 4.1 size of a dynamic table entry (name + value + 32).
    // local
    fn hpack_entry_size(name: String, val: String) -> i64 {
        al_wrap((al_wrap((name.len() + val.len())) + 32))
    }

    /// Collect dynamic table entries from seq up to head - 1 into newest-first list acc.
    // local
    fn hpack_entries_loop(tbl: HashMap<i64, (String, String)>, seq: i64, head_2: i64, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if (seq >= head_2) {
            acc
        } else {
            hpack_entries_loop(tbl, al_wrap((seq + 1)), head_2, cons(tbl.get(seq), acc))
        }
    }

    /// Return dynamic table entries in newest-first RFC 7541 order.
    pub fn hpackctx_entries(ctx: HpackCtx) -> Vec<(String, String)> {
        hpack_entries_loop(hpackctx_table(ctx), hpackctx_tail(ctx), hpackctx_head(ctx), None)
    }

    /// Construct a fresh HPACK context with the given initial and protocol max dynamic table size (clamped >= 0).
    pub fn acr_h2_hpack_new(max_table_size: i64) -> HpackCtx {
        let msz = (if (max_table_size < 0) { 0 } else { max_table_size });
        make_hpackctx(
            HashMap::new(),
            0,
            0,
            0,
            msz,
            msz,
            build_huff_table(),
            -1,
            hpack_index_names(61, HashMap::new())
        )
    }

    /// Evict oldest entries in O(1) per evicted entry until dynamic table size fits within target-max;
    /// emptying the table resets sequence indices to 0 in O(1) to prevent O(N^2) churn and 61-bit growth.
    // local
    fn hpack_evict(tbl: HashMap<i64, (String, String)>, tail_2: i64, head_2: i64, sz: i64, target_max: i64) -> (HashMap<i64, (String, String)>, i64, i64, i64) {
        if ((target_max <= 0) || (tail_2 >= head_2)) {
            (HashMap::new(), 0, 0, 0)
        } else if (sz <= target_max) {
            (tbl, tail_2, head_2, sz)
        } else {
            let old = tbl.get(tail_2);
            let esz = hpack_entry_size(head(old), tail(old));
            let ntail = al_wrap((tail_2 + 1));
            if (ntail >= head_2) {
                (HashMap::new(), 0, 0, 0)
            } else {
                hpack_evict(map_del(tbl, tail_2), ntail, head_2, al_wrap((sz - esz)), target_max)
            }
        }
    }

    /// Update the HPACK context's active max dynamic table size (clamped >= 0), evicting entries as needed.
    pub fn acr_h2_hpack_set_max_size(ctx: HpackCtx, new_max: i64) -> HpackCtx {
        let nm = (if (new_max < 0) { 0 } else { new_max });
        let (tbl, tail_2, head_2, sz): (HashMap<i64, (String, String)>, i64, i64, i64) = hpack_evict(hpackctx_table(ctx), hpackctx_tail(ctx), hpackctx_head(ctx), hpackctx_size(ctx), nm);
        make_hpackctx(
            tbl,
            tail_2,
            head_2,
            sz,
            nm,
            hpackctx_proto_max_size(ctx),
            hpackctx_huff(ctx),
            hpackctx_pending_upd(ctx),
            hpackctx_static_names(ctx)
        )
    }

    /// Apply a peer SETTINGS_HEADER_TABLE_SIZE to an encoder context (clamped >= 0); a shrink evicts entries and
    /// queues the RFC 7541 Section 4.2 dynamic table size update for the next header block.
    pub fn acr_h2_hpack_set_proto_max(ctx: HpackCtx, proto_max: i64) -> HpackCtx {
        let pm = (if (proto_max < 0) { 0 } else { proto_max });
        let old_max = hpackctx_max_size(ctx);
        let eff_max = fx_min(old_max, pm);
        let pend = (if (eff_max == old_max) { hpackctx_pending_upd(ctx) } else { eff_max });
        let (tbl, tail_2, head_2, sz): (HashMap<i64, (String, String)>, i64, i64, i64) = hpack_evict(hpackctx_table(ctx), hpackctx_tail(ctx), hpackctx_head(ctx), hpackctx_size(ctx), eff_max);
        make_hpackctx(
            tbl,
            tail_2,
            head_2,
            sz,
            eff_max,
            pm,
            hpackctx_huff(ctx),
            pend,
            hpackctx_static_names(ctx)
        )
    }

    /// Insert (name . val) at the front of the HPACK dynamic table per RFC 7541 Section 4.4 in amortized O(1).
    // local
    fn hpack_insert(ctx: HpackCtx, name: String, val: String) -> HpackCtx {
        let esz = hpack_entry_size(name, val);
        let msz = hpackctx_max_size(ctx);
        let pmsz = hpackctx_proto_max_size(ctx);
        let ht = hpackctx_huff(ctx);
        if (esz > msz) {
            make_hpackctx(
                HashMap::new(),
                0,
                0,
                0,
                msz,
                pmsz,
                ht,
                hpackctx_pending_upd(ctx),
                hpackctx_static_names(ctx)
            )
        } else {
            let (tbl, tail_2, head_2, sz): (HashMap<i64, (String, String)>, i64, i64, i64) = hpack_evict(hpackctx_table(ctx), hpackctx_tail(ctx), hpackctx_head(ctx), hpackctx_size(ctx), al_wrap((msz - esz)));
            make_hpackctx(
                map_put(tbl, head_2, cons(name, val)),
                tail_2,
                al_wrap((head_2 + 1)),
                al_wrap((sz + esz)),
                msz,
                pmsz,
                ht,
                hpackctx_pending_upd(ctx),
                hpackctx_static_names(ctx)
            )
        }
    }

    /// Look up 1-based HPACK index across static (1..61) and dynamic (62..) tables in O(1).
    // local
    fn hpack_table_get(ctx: HpackCtx, idx: i64) -> Option<(String, String)> {
        if (idx <= 0) {
            None
        } else if (idx <= 61) {
            al_at(hpack_static_entries(), idx)
        } else {
            let rel = al_wrap((idx - 62));
            let head_2 = hpackctx_head(ctx);
            let tail_2 = hpackctx_tail(ctx);
            if (rel >= al_wrap((head_2 - tail_2))) {
                None
            } else {
                hpackctx_table(ctx).get(al_wrap((al_wrap((head_2 - 1)) - rel)))
            }
        }
    }

    /// Check only the selected name's contiguous entries (at most seven, for :status).
    // local
    fn hpack_static_exact(name: String, val: String, idx: i64) -> i64 {
        if (idx > 61) {
            0
        } else {
            let entry = al_at(hpack_static_entries(), idx);
            if (!(head(entry) == name)) {
                0
            } else if (tail(entry) == val) {
                idx
            } else {
                hpack_static_exact(name, val, al_wrap((idx + 1)))
            }
        }
    }

    /// Search dynamic table entries from seq down to tail (newest first) for exact or name-only match.
    // local
    fn hpack_find_dynamic(tbl: HashMap<i64, (String, String)>, seq: i64, tail_2: i64, name: String, val: String, idx: i64, name_idx: i64) -> (i64, bool) {
        if (seq < tail_2) {
            cons(name_idx, None)
        } else {
            let e = tbl.get(seq);
            if (head(e) == name) {
                if (tail(e) == val) {
                    cons(idx, true)
                } else {
                    hpack_find_dynamic(tbl, al_wrap((seq - 1)), tail_2, name, val, al_wrap((idx + 1)), (if (name_idx == 0) { idx } else { name_idx }))
                }
            } else {
                hpack_find_dynamic(tbl, al_wrap((seq - 1)), tail_2, name, val, al_wrap((idx + 1)), name_idx)
            }
        }
    }

    /// Search static then dynamic table for (name . val), returning (cons index exact-match-p).
    // local
    fn hpack_find(ctx: HpackCtx, name: String, val: String) -> (i64, bool) {
        let first = al_map_get_or(hpackctx_static_names(ctx), name, 0);
        let exact = (if (first == 0) { 0 } else { hpack_static_exact(name, val, first) });
        if (exact > 0) {
            cons(exact, true)
        } else {
            hpack_find_dynamic(hpackctx_table(ctx), al_wrap((hpackctx_head(ctx) - 1)), hpackctx_tail(ctx), name, val, 62, first)
        }
    }

    /// Add the HPACK literal's prefix and body to the reverse wire list without copying the body.
    // local
    fn hpack_encode_str(ht: H2HuffTable, s: String, use_huffman: bool, acc: Vec<String>) -> Vec<String> {
        let hs = (if al_truthy(&(use_huffman)) { huff_encode_with_table(ht, s) } else { s });
        if (hs.len() < s.len()) {
            cons(hs, cons(acr_h2_hpack_int_encode(hs.len(), 128, 7), acc))
        } else {
            cons(s, cons(acr_h2_hpack_int_encode(s.len(), 0, 7), acc))
        }
    }

    /// Encode header list sequentially, threading updated HpackCtx.
    // local
    fn hpack_encode_loop(ctx: HpackCtx, hdrs: Vec<(String, String)>, use_huffman: bool, acc: Vec<String>) -> (String, HpackCtx) {
        if hdrs.is_none() {
            cons(bytes_concat(reverse(acc)), ctx)
        } else {
            let h = head(hdrs);
            let name = head(h);
            let val = tail(h);
            let found = hpack_find(ctx, name, val);
            let idx = head(found);
            let exact = tail(found);
            let ht = hpackctx_huff(ctx);
            if al_truthy(&(exact)) {
                let wire = acr_h2_hpack_int_encode(idx, 128, 7);
                hpack_encode_loop(ctx, tail(hdrs), use_huffman, cons(wire, acc))
            } else if (idx > 0) {
                let chunks = hpack_encode_str(ht, val, use_huffman, cons(acr_h2_hpack_int_encode(idx, 64, 6), acc));
                let ctx1 = hpack_insert(ctx, name, val);
                hpack_encode_loop(ctx1, tail(hdrs), use_huffman, chunks)
            } else {
                let name_chunks = hpack_encode_str(ht, name, use_huffman, cons(bytes_byte(64), acc));
                let chunks = hpack_encode_str(ht, val, use_huffman, name_chunks);
                let ctx1 = hpack_insert(ctx, name, val);
                hpack_encode_loop(ctx1, tail(hdrs), use_huffman, chunks)
            }
        }
    }

    /// Encode a list of (name . value) header pairs into an HPACK header block, returning (cons wire ctx).
    pub fn acr_h2_hpack_encode(ctx: HpackCtx, headers: Vec<(String, String)>, use_huffman: bool) -> (String, HpackCtx) {
        let pend = hpackctx_pending_upd(ctx);
        if (pend < 0) {
            hpack_encode_loop(ctx, headers, use_huffman, None)
        } else {
            let ctx1 = make_hpackctx(
                hpackctx_table(ctx),
                hpackctx_tail(ctx),
                hpackctx_head(ctx),
                hpackctx_size(ctx),
                hpackctx_max_size(ctx),
                hpackctx_proto_max_size(ctx),
                hpackctx_huff(ctx),
                -1,
                hpackctx_static_names(ctx)
            );
            hpack_encode_loop(ctx1, headers, use_huffman, vec![acr_h2_hpack_int_encode(pend, 32, 5)])
        }
    }

    /// Error detail for a decoded header list past acr-h2-max-header-list.
    // local
    fn hpack_list_err() -> String {
        "HPACK decoded header list exceeds acr-h2-max-header-list"
    }

    /// Decode an HPACK string literal (raw or Huffman-coded) starting at pos in block, failing closed
    /// before slicing or decoding once its decoded length would exceed budget bytes.
    // local
    fn hpack_decode_str(ht: H2HuffTable, block: String, pos: i64, budget: i64) -> HpackStrRes {
        let blen = block.len();
        if (pos >= blen) {
            acr_h2_hpack::HpackStrRes::HpackStrErr("truncated HPACK string")
        } else if (budget < 0) {
            acr_h2_hpack::HpackStrRes::HpackStrErr(hpack_list_err())
        } else {
            let is_huff = (!((al_at(block, pos) & 128) == 0));
            match hpack_int_decode(block, pos, 7) {
                acr_h2_hpack::HpIntRes::HpIntErr(detail) => {
                    acr_h2_hpack::HpackStrRes::HpackStrErr(detail)
                }
                acr_h2_hpack::HpIntRes::HpIntOk(slen, p1) => {
                    if (al_wrap((p1 + slen)) > blen) {
                        acr_h2_hpack::HpackStrRes::HpackStrErr("HPACK string exceeds header block")
                    } else if (!al_truthy(&(is_huff))) {
                        if (slen > budget) {
                            acr_h2_hpack::HpackStrRes::HpackStrErr(hpack_list_err())
                        } else {
                            acr_h2_hpack::HpackStrRes::HpackStrOk(
                                (&block[p1..al_wrap((p1 + slen))] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                                al_wrap((p1 + slen))
                            )
                        }
                    } else if (al_wrap((slen * 8)) > al_wrap((al_wrap((budget * 30)) + 7))) {
                        acr_h2_hpack::HpackStrRes::HpackStrErr(hpack_list_err())
                    } else {
                        huff_decode_bounded(ht, block, p1, al_wrap((p1 + slen)), budget)
                    }
                }
            }
        }
    }

    /// Remaining decoded bytes available to the next field's name and value under the list bound.
    // local
    fn hpack_field_budget(used: i64) -> i64 {
        al_wrap((al_wrap((acr_h2_max_header_list() - used)) - 32))
    }

    /// Decode one literal header field name+value step without recursing back into hpack-decode-loop.
    /// Returns (values err-or-nil name val next-pos).
    // local
    fn hpack_decode_literal_step(ctx: HpackCtx, block: String, pos: i64, prefix_bits: i64, used: i64) -> (Option<String>, String, String, i64) {
        let ht = hpackctx_huff(ctx);
        match hpack_int_decode(block, pos, prefix_bits) {
            acr_h2_hpack::HpIntRes::HpIntErr(detail) => {
                (detail, "", "", pos)
            }
            acr_h2_hpack::HpIntRes::HpIntOk(name_idx, p1) => {
                if (name_idx > 0) {
                    let entry = hpack_table_get(ctx, name_idx);
                    if entry.is_none() {
                        ("HPACK literal name index out of bounds", "", "", p1)
                    } else {
                        match hpack_decode_str(ht, block, p1, al_wrap((hpack_field_budget(used) - head(entry).len()))) {
                            acr_h2_hpack::HpackStrRes::HpackStrErr(detail) => {
                                (detail, "", "", p1)
                            }
                            acr_h2_hpack::HpackStrRes::HpackStrOk(val, p2) => {
                                (None, head(entry), val, p2)
                            }
                        }
                    }
                } else {
                    match hpack_decode_str(ht, block, p1, hpack_field_budget(used)) {
                        acr_h2_hpack::HpackStrRes::HpackStrErr(detail) => {
                            (detail, "", "", p1)
                        }
                        acr_h2_hpack::HpackStrRes::HpackStrOk(name, p2) => {
                            match hpack_decode_str(ht, block, p2, al_wrap((hpack_field_budget(used) - name.len()))) {
                                acr_h2_hpack::HpackStrRes::HpackStrErr(detail) => {
                                    (detail, "", "", p2)
                                }
                                acr_h2_hpack::HpackStrRes::HpackStrOk(val, p3) => {
                                    (None, name, val, p3)
                                }
                            }
                        }
                    }
                }
            }
        }
    }

    /// Decoded header list bound (RFC 7541 Section 4.1 sizes: name + value + 32 per field). Indexed
    /// references to one large dynamic entry would otherwise expand a 256 KiB block into gigabytes of
    /// repeated fields (an HPACK bomb), so decoding fails closed past this many bytes.
    pub fn acr_h2_max_header_list() -> i64 {
        65536
    }

    /// Decode an HPACK header block byte-by-byte in a single self-tail-recursive loop (O(1) Wasm32 stack), enforcing
    /// RFC 7541 rules, size update placement, a bound on consecutive leading dynamic table size updates (upds-left: -1
    /// after any field), and the acr-h2-max-header-list budget (used) that bounds dynamic-table bombs before they allocate.
    // local
    fn hpack_decode_loop(ctx: HpackCtx, block: String, pos: i64, blen: i64, upds_left: i64, acc: Vec<(String, String)>, used: i64) -> HpDecRes {
        if (pos >= blen) {
            acr_h2_hpack::HpDecRes::HpDecOk(reverse(acc), ctx)
        } else {
            let b = al_at(block, pos);
            if (!((b & 128) == 0)) {
                match hpack_int_decode(block, pos, 7) {
                    acr_h2_hpack::HpIntRes::HpIntErr(detail) => {
                        acr_h2_hpack::HpDecRes::HpDecErr(detail)
                    }
                    acr_h2_hpack::HpIntRes::HpIntOk(idx, p1) => {
                        let entry = hpack_table_get(ctx, idx);
                        if entry.is_none() {
                            acr_h2_hpack::HpDecRes::HpDecErr("HPACK indexed field out of bounds")
                        } else {
                            let used1 = al_wrap((used + hpack_entry_size(head(entry), tail(entry))));
                            if (used1 > acr_h2_max_header_list()) {
                                acr_h2_hpack::HpDecRes::HpDecErr(hpack_list_err())
                            } else {
                                hpack_decode_loop(ctx, block, p1, blen, -1, cons(entry, acc), used1)
                            }
                        }
                    }
                }
            } else if (((b & 64) == 0) && (!((b & 32) == 0))) {
                if (upds_left < 0) {
                    acr_h2_hpack::HpDecRes::HpDecErr("HPACK dynamic table size update after header field")
                } else if (upds_left == 0) {
                    acr_h2_hpack::HpDecRes::HpDecErr("too many HPACK dynamic table size updates")
                } else {
                    match hpack_int_decode(block, pos, 5) {
                        acr_h2_hpack::HpIntRes::HpIntErr(detail) => {
                            acr_h2_hpack::HpDecRes::HpDecErr(detail)
                        }
                        acr_h2_hpack::HpIntRes::HpIntOk(nsz, p1) => {
                            if (nsz > hpackctx_proto_max_size(ctx)) {
                                acr_h2_hpack::HpDecRes::HpDecErr("HPACK dynamic table size update exceeds protocol max")
                            } else {
                                hpack_decode_loop(acr_h2_hpack_set_max_size(ctx, nsz), block, p1, blen, al_wrap((upds_left - 1)), acc, used)
                            }
                        }
                    }
                }
            } else {
                let do_index = (!((b & 64) == 0));
                let pbits = (if (!((b & 64) == 0)) { 6 } else { 4 });
                let (err, name, val, p2): (Option<String>, String, String, i64) = hpack_decode_literal_step(ctx, block, pos, pbits, used);
                if (!err.is_none()) {
                    acr_h2_hpack::HpDecRes::HpDecErr(err)
                } else {
                    let used1 = al_wrap((used + hpack_entry_size(name, val)));
                    if (used1 > acr_h2_max_header_list()) {
                        acr_h2_hpack::HpDecRes::HpDecErr(hpack_list_err())
                    } else {
                        hpack_decode_loop((if al_truthy(&(do_index)) { hpack_insert(ctx, name, val) } else { ctx }), block, p2, blen, -1, cons(cons(name, val), acc), used1)
                    }
                }
            }
        }
    }

    /// Decode an HPACK header block with the internal result type used by the decoder loop.
    pub fn hpack_decode_block(ctx: HpackCtx, block: String) -> HpDecRes {
        hpack_decode_loop(ctx, block, 0, block.len(), 32, None, 0)
    }

    /// Return the default receive body bound (16 MiB) applied by servers and clients.
    pub fn acr_h2_default_max_body() -> i64 {
        16777216
    }

    /// Aggregate request-body bytes one connection may buffer across all of its streams before the server
    /// withholds connection-level WINDOW_UPDATE credit (16 MiB), so unread uploads cannot grow unbounded.
    pub fn acr_h2_max_conn_buffer() -> i64 {
        16777216
    }

    /// Control replies (PING ACK / SETTINGS ACK) a coordinator may hand to its writer before the writer
    /// has flushed them. Past this the peer is flooding faster than the socket drains: GOAWAY
    /// ENHANCE_YOUR_CALM (0x0b) and close instead of queueing without bound.
    pub fn acr_h2_max_pending_ctl() -> i64 {
        128
    }

    /// PING and SETTINGS frames one connection may send in total; a keep-alive peer needs a handful, so a
    /// flood past this earns GOAWAY ENHANCE_YOUR_CALM even when it drains every answer.
    pub fn acr_h2_max_ctl_frames() -> i64 {
        1024
    }

    /// Frames a reader actor may push to its coordinator before waiting for credit, and the batch size the
    /// coordinator refills after consuming. The window bounds the coordinator's mailbox under any flood.
    pub fn acr_h2_reader_window() -> i64 {
        64
    }

}

