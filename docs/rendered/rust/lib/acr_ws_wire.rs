// [Alien pure view (rust) | 52 fns, 0 structs | 2 effectful]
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
fn al_wrap(x: i64) -> i64 { (x << 3) >> 3 } // fixnum ops wrap at 61 bits

pub mod acr_ws_wire {
    // export: u16-be-at, u32-be-at, acr-ws-sha1, acr-ws-base64-encode, acr-ws-accept-key, ws-valid-client-key-p, bytes-ct-eq, acr-ws-rand-bytes, trim-ows, wire-atom-p, header-has-token-ci, head-framing-ok-p, parse-headers-loop, ws-xor-mask-chunks, ws-unmask, encode-ws-frame, ws-valid-utf8-p, encode-close-payload, ws-valid-opcode-p, ws-valid-close-code-p, ws-fast-plen

    /// Encode an unsigned 32-bit word as 4 big-endian bytes.
    // local
    fn bytes_u32_be(v: i64) -> String {
        concat(bytes_byte(((v >> 24) & 255)), bytes_byte(((v >> 16) & 255)), bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Encode an unsigned 16-bit word as 2 big-endian bytes.
    // local
    fn bytes_u16_be(v: i64) -> String {
        concat(bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Read an unsigned 16-bit big-endian integer from s at byte offset i.
    pub fn u16_be_at(s: String, i: i64) -> i64 {
        (al_wrap((al_at(s, i) << 8)) | al_at(s, al_wrap((i + 1))))
    }

    /// Read an unsigned 32-bit big-endian integer from s at byte offset i.
    pub fn u32_be_at(s: String, i: i64) -> i64 {
        (al_wrap((u16_be_at(s, i) << 16)) | u16_be_at(s, al_wrap((i + 2))))
    }

    /// Compute the raw 20-byte SHA-1 digest of msg for RFC 6455 Sec-WebSocket-Accept.
    pub fn acr_ws_sha1(msg: String) -> String {
        bytes_sha1(msg)
    }

    /// Map a 6-bit index 0..63 to its RFC 4648 standard Base64 character byte.
    // local
    fn b64_char_byte(idx: i64) -> String {
        bytes_byte((if (idx < 26) { al_wrap((65 + idx)) } else { (if (idx < 52) { al_wrap((71 + idx)) } else { (if (idx < 62) { al_wrap((idx - 4)) } else { (if (idx == 62) { 43 } else { 47 }) }) }) }))
    }

    /// Encode 3-byte triplets from data[i..n) into reversed 4-char chunks.
    // local
    fn b64_enc_loop(data: String, i: i64, n: i64, acc: Vec<String>) -> String {
        let rem = al_wrap((n - i));
        if (rem <= 0) {
            bytes_concat(reverse(acc))
        } else if (rem >= 3) {
            let b0 = al_at(data, i);
            let b1 = al_at(data, al_wrap((i + 1)));
            let b2 = al_at(data, al_wrap((i + 2)));
            let c0 = b64_char_byte((b0 >> 2));
            let c1 = b64_char_byte((al_wrap(((b0 & 3) << 4)) | (b1 >> 4)));
            let c2 = b64_char_byte((al_wrap(((b1 & 15) << 2)) | (b2 >> 6)));
            let c3 = b64_char_byte((b2 & 63));
            b64_enc_loop(data, al_wrap((i + 3)), n, cons(concat(c0, c1, c2, c3), acc))
        } else if (rem == 2) {
            let b0 = al_at(data, i);
            let b1 = al_at(data, al_wrap((i + 1)));
            let c0 = b64_char_byte((b0 >> 2));
            let c1 = b64_char_byte((al_wrap(((b0 & 3) << 4)) | (b1 >> 4)));
            let c2 = b64_char_byte(al_wrap(((b1 & 15) << 2)));
            bytes_concat(reverse(cons(concat(c0, c1, c2, "="), acc)))
        } else {
            let b0 = al_at(data, i);
            let c0 = b64_char_byte((b0 >> 2));
            let c1 = b64_char_byte(al_wrap(((b0 & 3) << 4)));
            bytes_concat(reverse(cons(concat(c0, c1, "=="), acc)))
        }
    }

    /// Encode raw byte string data using standard RFC 4648 Base64 with '=' padding.
    pub fn acr_ws_base64_encode(data: String) -> String {
        b64_enc_loop(data, 0, data.len(), None)
    }

    /// Compute RFC 6455 Sec-WebSocket-Accept = Base64(SHA-1(key + GUID)).
    pub fn acr_ws_accept_key(client_key: String) -> String {
        acr_ws_base64_encode(acr_ws_sha1(concat(client_key, "258EAFA5-E914-47DA-95CA-C5AB0DC85B11")))
    }

    /// Return t if c is a valid RFC 4648 Base64 data character (A-Z, a-z, 0-9, +, /).
    // local
    fn b64_data_char_p(c: i64) -> bool {
        (
            ((c >= 65) && (c <= 90)) ||
            (((c >= 97) && (c <= 122)) || (((c >= 48) && (c <= 57)) || ((c == 43) || (c == 47))))
        )
    }

    /// Validate that s[i..end) contains only Base64 data characters.
    // local
    fn b64_chars_ok_loop(s: String, i: i64, end: i64) -> bool {
        if (i >= end) {
            true
        } else if al_truthy(&(b64_data_char_p(al_at(s, i)))) {
            b64_chars_ok_loop(s, al_wrap((i + 1)), end)
        } else {
            None
        }
    }

    /// Return t if c is a valid final Base64 character for 16 bytes (zero low 4 pad bits: A, Q, g, w).
    // local
    fn b64_pad4_char_p(c: i64) -> bool {
        ((c == 65) || ((c == 81) || ((c == 103) || (c == 119))))
    }

    /// Validate an RFC 6455 Sec-WebSocket-Key: canonical Base64 of 16 bytes (24 chars ending in "[AQgw]==").
    pub fn ws_valid_client_key_p(key: String) -> bool {
        if (key.len() == 24) {
            if (al_at(key, 22) == 61) {
                if (al_at(key, 23) == 61) {
                    if al_truthy(&(b64_pad4_char_p(al_at(key, 21)))) {
                        b64_chars_ok_loop(key, 0, 21)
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

    /// Constant-time byte-string equality check for Sec-WebSocket-Accept verification.
    pub fn bytes_ct_eq_loop(a: String, b: String, i: i64, n: i64, diff: i64) -> bool {
        if (i >= n) {
            (diff == 0)
        } else {
            bytes_ct_eq_loop(a, b, al_wrap((i + 1)), n, (diff | (al_at(a, i) ^ al_at(b, i))))
        }
    }

    /// Constant-time equality comparison for two byte strings.
    pub fn bytes_ct_eq(a: String, b: String) -> bool {
        let na = a.len();
        let nb = b.len();
        if (!(na == nb)) {
            None
        } else {
            bytes_ct_eq_loop(a, b, 0, na, 0)
        }
    }

    /// Accumulate rem OS CSPRNG bytes in chunks of at most 256 (the sys-random-bytes limit); fails closed on error.
    // local
    // !caps: !fs-ro
    fn rand_bytes_loop(rem: i64, acc: Vec<String>) -> String {
        if (rem <= 0) {
            bytes_concat(reverse(acc))
        } else {
            let k = (if (rem > 256) { 256 } else { rem });
            rand_bytes_loop(al_wrap((rem - k)), cons(sys_random_bytes(k), acc))
        }
    }

    /// Generate n cryptographic random bytes from the OS CSPRNG (0 <= n <= 1048576).
    // !caps: !fs-ro
    pub fn acr_ws_rand_bytes(n: i64) -> String {
        if (n <= 0) {
            ""
        } else if (n > 1048576) {
            panic!("{}", "acr_ws: acr-ws-rand-bytes n exceeds maximum");
        } else {
            rand_bytes_loop(n, None)
        }
    }

    /// Return t if byte b is HTTP optional whitespace (SP or HTAB).
    // local
    fn ows_byte_p(b: i64) -> bool {
        ((b == 32) || (b == 9))
    }

    /// Advance index past leading HTTP optional whitespace.
    // local
    fn trim_left(s: String, i: i64, n: i64) -> i64 {
        if ((i >= n) || (!(al_truthy(&(ows_byte_p(al_at(s, i))))))) {
            i
        } else {
            trim_left(s, al_wrap((i + 1)), n)
        }
    }

    /// Retreat index past trailing HTTP optional whitespace.
    // local
    fn trim_right(s: String, lo: i64, hi: i64) -> i64 {
        if ((hi <= lo) || (!(al_truthy(&(ows_byte_p(al_at(s, al_wrap((hi - 1))))))))) {
            hi
        } else {
            trim_right(s, lo, al_wrap((hi - 1)))
        }
    }

    /// Trim leading and trailing HTTP optional whitespace from s.
    pub fn trim_ows(s: String) -> String {
        let n = s.len();
        let lo = trim_left(s, 0, n);
        let hi = trim_right(s, lo, n);
        if ((lo == 0) && (hi == n)) {
            s
        } else {
            (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Return t if byte b is an uppercase ASCII letter.
    // local
    fn ascii_upper_p(b: i64) -> bool {
        ((b >= 65) && (b <= 90))
    }

    /// Convert ASCII uppercase letters in s[i..n) to lowercase.
    // local
    fn ascii_lower_loop(s: String, i: i64, n: i64, acc: Vec<String>) -> String {
        if (i >= n) {
            bytes_concat(reverse(acc))
        } else {
            let b = al_at(s, i);
            ascii_lower_loop(s, al_wrap((i + 1)), n, cons(bytes_byte((if al_truthy(&(ascii_upper_p(b))) { al_wrap((b + 32)) } else { b })), acc))
        }
    }

    /// Convert s to ASCII lowercase.
    // local
    fn ascii_lower(s: String) -> String {
        ascii_lower_loop(s, 0, s.len(), None)
    }

    /// Return t if s contains no SP, HTAB, CTL, or DEL bytes (safe in request-target / Host).
    // local
    fn wire_atom_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&({
            let b = al_at(s, i);
            ((b <= 32) || (b == 127))
        })) {
            None
        } else {
            wire_atom_loop(s, al_wrap((i + 1)), n)
        }
    }

    /// Validate that s is non-empty and contains no whitespace or control bytes.
    pub fn wire_atom_p(s: String) -> bool {
        (if (s.len() > 0) { wire_atom_loop(s, 0, s.len()) } else { None })
    }

    /// Check whether comma-separated token list val contains token needle-lc (case-insensitive).
    // local
    fn has_token_ci_loop(s: String, pos: i64, n: i64, needle_lc: String) -> bool {
        if (pos >= n) {
            None
        } else {
            let comma = bytes_find_byte(s, pos, 44);
            let end = (if (comma < 0) { n } else { comma });
            let tok = ascii_lower(trim_ows((&s[pos..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)));
            if (tok == needle_lc) {
                true
            } else if (comma < 0) {
                None
            } else {
                has_token_ci_loop(s, al_wrap((comma + 1)), n, needle_lc)
            }
        }
    }

    /// Return t if comma-separated header value val contains token needle-lc.
    pub fn header_has_token_ci(val: String, needle_lc: String) -> bool {
        has_token_ci_loop(val, 0, val.len(), needle_lc)
    }

    /// Return t if byte b is a control byte other than HTAB.
    // local
    fn ctl_byte_p(b: i64) -> bool {
        (((b < 32) && (!(b == 9))) || (b == 127))
    }

    /// Return t if s[i..n) contains no control bytes other than HTAB.
    // local
    fn no_ctl_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&(ctl_byte_p(al_at(s, i)))) {
            None
        } else {
            no_ctl_loop(s, al_wrap((i + 1)), n)
        }
    }

    /// Return t if every LF in s from pos onward is preceded by CR.
    // local
    fn lf_paired_loop(s: String, pos: i64) -> bool {
        let i = bytes_find_byte(s, pos, 10);
        if (i < 0) {
            true
        } else if ((i == 0) || (!(al_at(s, al_wrap((i - 1))) == 13))) {
            None
        } else {
            lf_paired_loop(s, al_wrap((i + 1)))
        }
    }

    /// Return t if every CR in s[pos..n) is followed by LF.
    // local
    fn cr_paired_loop(s: String, pos: i64, n: i64) -> bool {
        let i = bytes_find_byte(s, pos, 13);
        if (i < 0) {
            true
        } else if ((al_wrap((i + 1)) >= n) || (!(al_at(s, al_wrap((i + 1))) == 10))) {
            None
        } else {
            cr_paired_loop(s, al_wrap((i + 1)), n)
        }
    }

    /// Return t if an HTTP Upgrade header block has no NUL byte and no bare CR or bare LF.
    pub fn head_framing_ok_p(blk: String) -> bool {
        if (bytes_find_byte(blk, 0, 0) < 0) {
            (if al_truthy(&(cr_paired_loop(blk, 0, blk.len()))) { lf_paired_loop(blk, 0) } else { None })
        } else {
            None
        }
    }

    /// Validate the field-name token directly in the source. No whitespace is allowed before the colon.
    // local
    fn header_name_loop(s: String, i: i64, end: i64) -> bool {
        if (i == end) {
            true
        } else {
            let b = al_at(s, i);
            if al_truthy(&(if ((b >= 48) && (b <= 57)) {
                    true
                } else {
                    al_or(
                        ascii_upper_p(b),
                        || (
                            ((b >= 97) && (b <= 122)) ||
                            (
                                (b == 33) ||
                                (
                                    ((b >= 35) && (b <= 39)) ||
                                    (
                                        (b == 42) ||
                                        (
                                            (b == 43) ||
                                            (
                                                (b == 45) ||
                                                ((b == 46) || ((b == 94) || ((b == 95) || ((b == 96) || ((b == 124) || (b == 126))))))
                                            )
                                        )
                                    )
                                )
                            )
                        )
                    )
                })) {
                header_name_loop(s, al_wrap((i + 1)), end)
            } else {
                None
            }
        }
    }

    /// Join collected per-header value fragments in wire order into acc in O(N) total time.
    // local
    fn join_header_frags(frags: HashMap<String, Vec<String>>, ks: Vec<String>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if ks.is_none() {
            acc
        } else {
            let k = head(ks);
            let vals = frags.get(k);
            let joined = (if tail(vals).is_none() { head(vals) } else { string_join(reverse(vals), ", ") });
            let v1 = (if acc.contains_key(k) { concat(acc.get(k), ", ", joined) } else { joined });
            join_header_frags(frags, tail(ks), map_put(acc, k, v1))
        }
    }

    /// Scan header lines within raw[pos..n) into reversed per-key value lists without crossing bound n.
    // local
    fn parse_headers_frags(raw: String, pos: i64, n: i64, frags: HashMap<String, Vec<String>>) -> Option<HashMap<String, Vec<String>>> {
        if (pos >= n) {
            frags
        } else {
            let crlf0 = string_find(raw, "\r\n", pos);
            let has_crlf = ((crlf0 >= 0) && (crlf0 < n));
            let eol = (if al_truthy(&(has_crlf)) { crlf0 } else { n });
            let next_pos = (if al_truthy(&(has_crlf)) { al_wrap((crlf0 + 2)) } else { n });
            let colon = bytes_find_byte_in(raw, pos, eol, 58);
            if ((colon <= pos) ||
                (colon >= eol) ||
                (!(al_truthy(&(header_name_loop(raw, pos, colon))))) ||
                (!(al_truthy(&(no_ctl_loop(raw, al_wrap((colon + 1)), eol)))))) {
                None
            } else {
                let k = ascii_lower((&raw[pos..colon] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let v = trim_ows((&raw[al_wrap((colon + 1))..eol] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
                let prev = (if frags.contains_key(k) { frags.get(k) } else { None });
                parse_headers_frags(raw, next_pos, n, map_put(frags, k, cons(v, prev)))
            }
        }
    }

    /// Parse HTTP header lines from raw[pos..n) into a lowercase-keyed map (joining duplicates with ", ").
    /// Reject obs-fold, invalid field names, and control bytes in values without reading past n.
    pub fn parse_headers_loop(raw: String, pos: i64, n: i64, acc: HashMap<String, String>) -> Option<HashMap<String, String>> {
        let lim = {
            let rlen = raw.len();
            if (n < rlen) {
                n
            } else {
                rlen
            }
        };
        let frags = parse_headers_frags(raw, pos, lim, HashMap::new());
        if frags.is_none() {
            None
        } else {
            join_header_frags(frags, map_keys(frags), acc)
        }
    }

    /// Prepend the last few non-word-aligned payload bytes (payload byte i at data[base + i]) in wire order.
    // local
    fn xor_mask_tail(data: String, base: i64, end: i64, stop: i64, mask_u32: i64, acc: Vec<String>) -> Vec<String> {
        if (end == stop) {
            acc
        } else {
            let i = al_wrap((end - 1));
            let k = ((mask_u32 >> (al_wrap(((i & 3) << 3)) & 63)) & 255);
            xor_mask_tail(data, base, i, stop, mask_u32, cons(bytes_byte((al_at(data, al_wrap((base + i))) ^ k)), acc))
        }
    }

    /// XOR eight payload bytes per iteration using two fixnum-safe words, prepending the chunks in wire order
    /// without a reversal; returns the chunk list.
    // local
    fn xor_mask_words(data: String, base: i64, end: i64, mask_u32: i64, acc: Vec<String>) -> Vec<String> {
        if (end == 0) {
            acc
        } else {
            let i = al_wrap((end - 8));
            let lo = bytes_u32((bytes_u32_at(data, al_wrap((base + i))) ^ mask_u32));
            let hi = bytes_u32((bytes_u32_at(data, al_wrap((base + al_wrap((i + 4))))) ^ mask_u32));
            xor_mask_words(data, base, i, mask_u32, cons(lo, cons(hi, acc)))
        }
    }

    /// RFC 6455 XOR masking/unmasking of the n bytes data[base..base+n) with a 4-byte key, as a wire-order chunk
    /// list (masking is relative to the payload start, so base only selects where the payload lies).
    pub fn ws_xor_mask_chunks(data: String, base: i64, n: i64, mask_u32: i64) -> Vec<String> {
        let dlen = data.len();
        if ((n <= 0) || (base < 0) || (base > dlen) || (n > al_wrap((dlen - base)))) {
            None
        } else {
            let aligned = (n & -8);
            xor_mask_words(data, base, aligned, mask_u32, xor_mask_tail(data, base, n, aligned, mask_u32, None))
        }
    }

    /// Unmask the payload directly from its enclosing buffer, with the key at mask-off.
    pub fn ws_unmask(buf: String, base: i64, n: i64, mask_off: i64) -> String {
        let blen = buf.len();
        if ((n <= 0) ||
            (base < 0) ||
            (base > blen) ||
            (n > al_wrap((blen - base))) ||
            (mask_off < 0) ||
            (mask_off > al_wrap((blen - 4)))) {
            ""
        } else {
            bytes_concat(ws_xor_mask_chunks(buf, base, n, bytes_u32_at(buf, mask_off)))
        }
    }

    /// Encode the RFC 6455 payload-length field (7-bit, 16-bit or 64-bit form) with the mask bit mbit.
    // local
    fn ws_len_hdr(plen: i64, mbit: i64) -> String {
        if (plen <= 125) {
            bytes_byte((mbit | plen))
        } else if (plen <= 65535) {
            concat(bytes_byte((mbit | 126)), bytes_u16_be(plen))
        } else {
            concat(bytes_byte((mbit | 127)), bytes_u32_be((plen >> 32)), bytes_u32_be((plen & 4294967295)))
        }
    }

    /// Encode one complete RFC 6455 frame (masked with 4-byte mask4 iff masked-p is true); a masked frame is
    /// assembled in one concatenation of the header and the masked payload chunks.
    pub fn encode_ws_frame(opcode: i64, fin: bool, masked_p: bool, mask4: String, payload: String) -> String {
        let b0 = ((if al_truthy(&(fin)) { 128 } else { 0 }) | (opcode & 15));
        let plen = payload.len();
        if al_truthy(&(masked_p)) {
            let m4 = (if (mask4.len() == 4) { mask4 } else { (if (mask4.len() > 4) { (&mask4[0..4] /* approximate: byte-string sub, panics off a UTF-8 boundary */) } else { bytes_u32(0) }) });
            bytes_concat(
                cons(
                    bytes_byte(b0),
                    cons(ws_len_hdr(plen, 128), cons(m4, ws_xor_mask_chunks(payload, 0, plen, bytes_u32_at(m4, 0))))
                )
            )
        } else {
            concat(bytes_byte(b0), ws_len_hdr(plen, 0), payload)
        }
    }

    /// Return t if byte b is a valid RFC 3629 UTF-8 continuation byte (0x80..0xBF).
    // local
    fn utf8_cont_p(b: i64) -> bool {
        ((b >= 128) && (b <= 191))
    }

    /// Strictly validate s[i..n) as RFC 3629 UTF-8 (rejects invalid leads, truncations, overlongs, surrogates, >U+10FFFF).
    // local
    fn ws_valid_utf8_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if ((al_wrap((n - i)) >= 4) && ((bytes_u32_at(s, i) & 2155905152) == 0)) {
            ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
        } else {
            let b0 = al_at(s, i);
            if (b0 <= 127) {
                ws_valid_utf8_loop(s, al_wrap((i + 1)), n)
            } else if ((b0 >= 194) && (b0 <= 223)) {
                if ((al_wrap((i + 1)) < n) && al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 1))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 2)), n)
                } else {
                    None
                }
            } else if (b0 == 224) {
                if ((al_wrap((i + 2)) < n) &&
                    al_truthy(&({
                        let b1 = al_at(s, al_wrap((i + 1)));
                        ((b1 >= 160) && (b1 <= 191))
                    })) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
                } else {
                    None
                }
            } else if (((b0 >= 225) && (b0 <= 236)) || ((b0 >= 238) && (b0 <= 239))) {
                if ((al_wrap((i + 2)) < n) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 1)))))) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
                } else {
                    None
                }
            } else if (b0 == 237) {
                if ((al_wrap((i + 2)) < n) &&
                    al_truthy(&({
                        let b1 = al_at(s, al_wrap((i + 1)));
                        ((b1 >= 128) && (b1 <= 159))
                    })) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 3)), n)
                } else {
                    None
                }
            } else if (b0 == 240) {
                if ((al_wrap((i + 3)) < n) &&
                    al_truthy(&({
                        let b1 = al_at(s, al_wrap((i + 1)));
                        ((b1 >= 144) && (b1 <= 191))
                    })) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2)))))) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 3))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
                } else {
                    None
                }
            } else if ((b0 >= 241) && (b0 <= 243)) {
                if ((al_wrap((i + 3)) < n) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 1)))))) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2)))))) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 3))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
                } else {
                    None
                }
            } else if (b0 == 244) {
                if ((al_wrap((i + 3)) < n) &&
                    al_truthy(&({
                        let b1 = al_at(s, al_wrap((i + 1)));
                        ((b1 >= 128) && (b1 <= 143))
                    })) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 2)))))) &&
                    al_truthy(&(utf8_cont_p(al_at(s, al_wrap((i + 3))))))) {
                    ws_valid_utf8_loop(s, al_wrap((i + 4)), n)
                } else {
                    None
                }
            } else {
                None
            }
        }
    }

    /// Return t iff byte string s is valid RFC 3629 UTF-8.
    pub fn ws_valid_utf8_p(s: String) -> bool {
        ws_valid_utf8_loop(s, 0, s.len())
    }

    /// Retreat cut index past any trailing UTF-8 continuation bytes so s[0..cut) stays valid UTF-8.
    // local
    fn utf8_truncate_loop(s: String, cut: i64) -> i64 {
        if (cut <= 0) {
            0
        } else if al_truthy(&(utf8_cont_p(al_at(s, cut)))) {
            utf8_truncate_loop(s, al_wrap((cut - 1)))
        } else {
            cut
        }
    }

    /// Truncate valid UTF-8 string s to at most max-bytes on a UTF-8 code-point boundary.
    // local
    fn utf8_truncate(s: String, max_bytes: i64) -> String {
        if (s.len() <= max_bytes) {
            s
        } else {
            (&s[0..utf8_truncate_loop(s, max_bytes)] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Encode a Close frame payload (2-byte big-endian code + UTF-8 reason truncated safely to <= 123 bytes).
    pub fn encode_close_payload(code: i64, reason: String) -> String {
        if (code <= 0) {
            ""
        } else {
            concat(bytes_u16_be(code), utf8_truncate(reason, 123))
        }
    }

    /// Return t iff opcode is a valid RFC 6455 opcode (0, 1, 2, 8, 9, 10).
    pub fn ws_valid_opcode_p(op: i64) -> bool {
        ((op == 0) || ((op == 1) || ((op == 2) || ((op == 8) || ((op == 9) || (op == 10))))))
    }

    /// Return t iff code is a legal RFC 6455 Section 7.4.1/7.4.2 on-the-wire close status code under the IANA
    /// WebSocket Close Code registry: 1000-1003, 1007-1014 (assigned), and 3000-4999 (registered/private use).
    /// Rejects 0-999, 1004-1006 and 1015 (reserved, MUST NOT appear on the wire), unassigned 1016-2999, and 5000+.
    pub fn ws_valid_close_code_p(code: i64) -> bool {
        (
            ((code >= 1000) && (code <= 1003)) ||
            (((code >= 1007) && (code <= 1014)) || ((code >= 3000) && (code <= 4999)))
        )
    }

    /// Payload length of a frame whose header starts buf when it passes every check read-one-frame applies (the
    /// 7/16/64-bit forms, minimal encoding, 64-bit MSB clear, max-frame-bytes), else -1; ext is the extended-length
    /// byte count (0, 2 or 8) and buf holds at least 2 + ext bytes.
    pub fn ws_fast_plen(buf: String, len7: i64, ext: i64, max_frame_bytes: i64) -> i64 {
        if (max_frame_bytes < 0) {
            -1
        } else if (ext == 0) {
            if ((len7 < 0) || (len7 > max_frame_bytes)) {
                -1
            } else {
                len7
            }
        } else if (ext == 2) {
            if (buf.len() < 4) {
                -1
            } else {
                let plen = u16_be_at(buf, 2);
                if ((plen < 126) || (plen > max_frame_bytes)) {
                    -1
                } else {
                    plen
                }
            }
        } else if (ext == 8) {
            if (buf.len() < 10) {
                -1
            } else {
                let hi = u32_be_at(buf, 2);
                let lo = u32_be_at(buf, 6);
                let max_hi = (max_frame_bytes >> 32);
                let max_lo = (max_frame_bytes & 4294967295);
                if ((!((hi & 2147483648) == 0)) ||
                    ((hi == 0) && (lo < 65536)) ||
                    (hi > max_hi) ||
                    ((hi == max_hi) && (lo > max_lo))) {
                    -1
                } else {
                    (al_wrap((hi << 32)) | lo)
                }
            }
        } else {
            -1
        }
    }

}

