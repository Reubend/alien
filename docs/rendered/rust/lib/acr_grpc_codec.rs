// [Alien pure view (rust) | 82 fns, 3 structs | 0 effectful]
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

pub mod acr_grpc_codec {
    // export: imin, ms-until, u32-be, u16-be, rd-u16, rd-u32, starts-with, ends-with, grpc-pct-encode, grpc-pct-decode, grpc-base64-encode, grpc-base64-decode, grpc-binary-metadata-values, grpc-parse-timeout, grpc-format-timeout, grpc-http-status-to-code, parse-digits, md-to-wire, md-decode, pairs-to-map, grpc-content-type-p, gsreqhdrs, make-gsreqhdrs, gsreqhdrs-err, gsreqhdrs-pseudo, gsreqhdrs-headers, gsflood, gs-flood-new, gs-flood-ctl, gs-flood-open, gs-flood-reset, gs-parse-hdrs, gs-req-hdrs, gs-hdr-clen, gs-hpack-decode, strip-headers, strip-data, chunks-len, header-frames, status-pairs, resp-pairs, call-headers, parse-status, grpc-path-ok, grpcsettings, grpcsettings-err, grpcsettings-has-ht, grpcsettings-ht, grpcsettings-min-ht, grpcsettings-iw, grpcsettings-mf, grpcsettings-ms, grpc-settings-has-iws-p, grpc-parse-settings

    use acr_h2 as h2;

    use http1_lex as h1x;

    /// Smaller of two integers.
    pub fn imin(a: i64, b: i64) -> i64 {
        if (a < b) {
            a
        } else {
            b
        }
    }

    /// Convert a monotonic deadline to a receive timeout without expiring early or wrapping 61-bit fixnums.
    pub fn ms_until(deadline: i64, now: i64) -> i64 {
        if (deadline <= now) {
            0
        } else if ((deadline >= 0) && (now < 0)) {
            let d1 = al_wrap(al_div(deadline, 1000000));
            let r1 = al_mod(deadline, 1000000);
            let a2 = al_wrap((-1 - now));
            let q2 = al_wrap(al_div(a2, 1000000));
            let r2 = al_wrap((al_mod(a2, 1000000) + 1));
            let rs = al_wrap((r1 + r2));
            al_wrap((al_wrap((d1 + q2)) + (if (rs == 0) { 0 } else { (if (rs <= 1000000) { 1 } else { 2 }) })))
        } else {
            let diff = al_wrap((deadline - now));
            let q = al_wrap(al_div(diff, 1000000));
            if (al_mod(diff, 1000000) == 0) {
                q
            } else {
                al_wrap((q + 1))
            }
        }
    }

    /// Encode v as 4 big-endian bytes.
    pub fn u32_be(v: i64) -> String {
        concat(bytes_byte(((v >> 24) & 255)), bytes_byte(((v >> 16) & 255)), bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Encode v as 2 big-endian bytes.
    pub fn u16_be(v: i64) -> String {
        concat(bytes_byte(((v >> 8) & 255)), bytes_byte((v & 255)))
    }

    /// Read a big-endian 16-bit integer at off.
    pub fn rd_u16(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 8)) | al_at(s, al_wrap((off + 1))))
    }

    /// Read a big-endian 32-bit integer at off.
    pub fn rd_u32(s: String, off: i64) -> i64 {
        (al_wrap((al_at(s, off) << 24)) | (al_wrap((al_at(s, al_wrap((off + 1))) << 16)) | (al_wrap((al_at(s, al_wrap((off + 2))) << 8)) | al_at(s, al_wrap((off + 3))))))
    }

    /// True when s begins with prefix.
    pub fn starts_with(s: String, prefix: String) -> bool {
        (
            (s.len() >= prefix.len()) &&
            ((&s[0..prefix.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == prefix)
        )
    }

    /// True when s ends with suffix.
    pub fn ends_with(s: String, suffix: String) -> bool {
        let n = s.len();
        let k = suffix.len();
        (
            (n >= k) &&
            ((&s[al_wrap((n - k))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */) == suffix)
        )
    }

    /// Upper-case hexadecimal digit for a nibble.
    // local
    fn hex_char(n: i64) -> String {
        (&"0123456789ABCDEF"[n..al_wrap((n + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }

    /// Value of an ASCII hexadecimal digit, or -1.
    // local
    fn hex_val(c: i64) -> i64 {
        if ((c >= 48) && (c <= 57)) {
            al_wrap((c - 48))
        } else if ((c >= 65) && (c <= 70)) {
            al_wrap((c - 55))
        } else if ((c >= 97) && (c <= 102)) {
            al_wrap((c - 87))
        } else {
            -1
        }
    }

    /// Percent-encode bytes outside printable ASCII and '%' (gRPC grpc-message encoding), plus a leading
    /// or trailing space, which RFC 9113 Section 8.2.1 forbids at the edges of a field value.
    // local
    fn pct_enc_loop(s: String, i: i64, n: i64, acc: Vec<String>) -> String {
        if (i >= n) {
            bytes_concat(reverse(acc))
        } else {
            let c = al_at(s, i);
            pct_enc_loop(s, al_wrap((i + 1)), n, cons(
                if ((c < 32) || (c > 126) || (c == 37) || ((c == 32) && ((i == 0) || (i == al_wrap((n - 1)))))) {
                    concat("%", hex_char((c >> 4)), hex_char((c & 15)))
                } else {
                    (&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                },
                acc
            ))
        }
    }

    /// Percent-encode a status message for the grpc-message header.
    pub fn grpc_pct_encode(s: String) -> String {
        pct_enc_loop(s, 0, s.len(), None)
    }

    /// Decode %XX escapes; malformed escapes are kept verbatim as the gRPC spec requires.
    // local
    fn pct_dec_loop(s: String, i: i64, n: i64, acc: Vec<String>) -> String {
        if (i >= n) {
            bytes_concat(reverse(acc))
        } else {
            let c = al_at(s, i);
            if ((c == 37) &&
                (al_wrap((i + 2)) < n) &&
                (hex_val(al_at(s, al_wrap((i + 1)))) >= 0) &&
                (hex_val(al_at(s, al_wrap((i + 2)))) >= 0)) {
                pct_dec_loop(s, al_wrap((i + 3)), n, cons(
                    bytes_byte((al_wrap((hex_val(al_at(s, al_wrap((i + 1)))) << 4)) | hex_val(al_at(s, al_wrap((i + 2)))))),
                    acc
                ))
            } else {
                pct_dec_loop(s, al_wrap((i + 1)), n, cons((&s[i..al_wrap((i + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */), acc))
            }
        }
    }

    /// Decode a percent-encoded grpc-message value.
    pub fn grpc_pct_decode(s: String) -> String {
        pct_dec_loop(s, 0, s.len(), None)
    }

    /// The standard Base64 alphabet.
    // local
    fn b64_alpha() -> String {
        "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
    }

    /// One Base64 output character for a 6-bit value.
    // local
    fn b64_char(v: i64) -> String {
        (&b64_alpha()[v..al_wrap((v + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }

    /// Padded Base64 encoding, three input bytes per step.
    // local
    fn b64_enc_loop(s: String, i: i64, n: i64, acc: Vec<String>) -> String {
        if (i >= n) {
            bytes_concat(reverse(acc))
        } else {
            let r = al_wrap((n - i));
            let b0 = al_at(s, i);
            let b1 = (if (r > 1) { al_at(s, al_wrap((i + 1))) } else { 0 });
            let b2 = (if (r > 2) { al_at(s, al_wrap((i + 2))) } else { 0 });
            let chunk = concat(b64_char((b0 >> 2)), b64_char((al_wrap(((b0 & 3) << 4)) | (b1 >> 4))), (if (r > 1) { b64_char((al_wrap(((b1 & 15) << 2)) | (b2 >> 6))) } else { "=" }), (if (r > 2) { b64_char((b2 & 63)) } else { "=" }));
            b64_enc_loop(s, al_wrap((i + 3)), n, cons(chunk, acc))
        }
    }

    /// Base64-encode binary metadata ("-bin" header values).
    pub fn grpc_base64_encode(s: String) -> String {
        b64_enc_loop(s, 0, s.len(), None)
    }

    /// Value of a standard RFC 4648 Base64 character, or -1.
    // local
    fn b64_val(c: i64) -> i64 {
        if ((c >= 65) && (c <= 90)) {
            al_wrap((c - 65))
        } else if ((c >= 97) && (c <= 122)) {
            al_wrap((c - 71))
        } else if ((c >= 48) && (c <= 57)) {
            al_wrap((c + 4))
        } else if (c == 43) {
            62
        } else if (c == 47) {
            63
        } else {
            -1
        }
    }

    /// Decode Base64 sextets from i, accumulating bits; nil on any invalid character.
    // local
    fn b64_dec_loop(s: String, i: i64, n: i64, bits: i64, nbits: i64, acc: Vec<String>) -> Option<String> {
        if (i >= n) {
            if ((nbits >= 6) || (!((bits & al_wrap((al_wrap((1 << (nbits & 63))) - 1))) == 0))) {
                None
            } else {
                bytes_concat(reverse(acc))
            }
        } else {
            let v = b64_val(al_at(s, i));
            if (v < 0) {
                None
            } else {
                let b = ((al_wrap((bits << 6)) | v) & 4095);
                let nb = al_wrap((nbits + 6));
                if (nb >= 8) {
                    b64_dec_loop(s, al_wrap((i + 1)), n, b, al_wrap((nb - 8)), cons(bytes_byte(((b >> (al_wrap((nb - 8)) & 63)) & 255)), acc))
                } else {
                    b64_dec_loop(s, al_wrap((i + 1)), n, b, nb, acc)
                }
            }
        }
    }

    /// Strip trailing '=' padding (at most two) before decoding.
    // local
    fn b64_unpadded_len(s: String, n: i64, k: i64) -> i64 {
        if ((n > 0) && (k < 2) && (al_at(s, al_wrap((n - 1))) == 61)) {
            b64_unpadded_len(s, al_wrap((n - 1)), al_wrap((k + 1)))
        } else {
            n
        }
    }

    /// Decode padded or unpadded Base64 (gRPC binary metadata); nil when malformed.
    pub fn grpc_base64_decode(s: String) -> Option<String> {
        let n = b64_unpadded_len(s, s.len(), 0);
        let r = al_mod(n, 4);
        let pad = al_wrap((s.len() - n));
        if ((r == 1) || ((pad > 0) && ((r < 2) || (!(pad == al_wrap((4 - r))))))) {
            None
        } else {
            b64_dec_loop(s, 0, n, 0, 0, None)
        }
    }

    /// Parse decimal digits s[i..n) into a 61-bit fixnum; -1 on any non-digit or overflow.
    pub fn parse_digits(s: String, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else {
            let c = al_at(s, i);
            if ((c >= 48) && (c <= 57)) {
                let d = al_wrap((c - 48));
                if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                    -1
                } else {
                    parse_digits(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
                }
            } else {
                -1
            }
        }
    }

    /// Ceiling division for non-negative operands.
    // local
    fn ceil_div(a: i64, b: i64) -> i64 {
        al_wrap(al_div(al_wrap((a + al_wrap((b - 1)))), b))
    }

    /// Parse a grpc-timeout value (1..8 ASCII digits plus unit H, M, S, m, u or n) into milliseconds,
    /// rounding sub-millisecond units up; -1 when malformed.
    pub fn grpc_parse_timeout(s: String) -> i64 {
        let n = s.len();
        if ((n < 2) || (n > 9)) {
            -1
        } else {
            let v = parse_digits(s, 0, al_wrap((n - 1)), 0);
            let unit = al_at(s, al_wrap((n - 1)));
            if (v < 0) {
                -1
            } else if (unit == 72) {
                al_wrap((v * 3600000))
            } else if (unit == 77) {
                al_wrap((v * 60000))
            } else if (unit == 83) {
                al_wrap((v * 1000))
            } else if (unit == 109) {
                v
            } else if (unit == 117) {
                ceil_div(v, 1000)
            } else if (unit == 110) {
                ceil_div(v, 1000000)
            } else {
                -1
            }
        }
    }

    /// Format a millisecond deadline as grpc-timeout ("250m", or whole seconds when too large); a non-positive
    /// one is "0m" and seconds round up without overflowing, so the value is always 1..8 digits plus a unit.
    pub fn grpc_format_timeout(ms: i64) -> String {
        if (ms <= 0) {
            "0m"
        } else if (ms <= 99999999) {
            concat(ms.to_string(), "m")
        } else {
            concat((imin(al_wrap((al_wrap(al_div(ms, 1000)) + (if (al_mod(ms, 1000) == 0) { 0 } else { 1 }))), 99999999)).to_string(), "S")
        }
    }

    /// Map a non-200 HTTP status to a gRPC code (gRPC HTTP-to-gRPC status mapping).
    pub fn grpc_http_status_to_code(status: i64) -> i64 {
        if (status == 400) {
            13
        } else if (status == 401) {
            16
        } else if (status == 403) {
            7
        } else if (status == 404) {
            12
        } else if ((status == 429) || (status == 502) || (status == 503) || (status == 504)) {
            14
        } else {
            2
        }
    }

    /// True for a valid lowercase metadata name byte: a-z, 0-9, '-', '_', '.'.
    // local
    fn md_name_byte_ok(c: i64) -> bool {
        (
            ((c >= 97) && (c <= 122)) ||
            (((c >= 48) && (c <= 57)) || ((c == 45) || ((c == 95) || (c == 46))))
        )
    }

    /// Check every byte of a metadata name from i.
    // local
    fn md_name_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&(md_name_byte_ok(al_at(s, i)))) {
            md_name_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for a non-empty, lowercase gRPC metadata name.
    // local
    fn md_name_ok(s: String) -> bool {
        (if (s.len() > 0) { md_name_loop(s, 0, s.len()) } else { None })
    }

    /// Check every byte of an ASCII metadata value from i (printable ASCII and space only).
    // local
    fn md_value_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if ((al_at(s, i) >= 32) && (al_at(s, i) <= 126)) {
            md_value_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for a printable-ASCII metadata value.
    // local
    fn md_value_ok(s: String) -> bool {
        md_value_loop(s, 0, s.len())
    }

    /// Names an application may never set as custom metadata (transport and gRPC-reserved headers).
    // local
    fn md_reserved(k: String) -> bool {
        al_or(
            starts_with(k, "grpc-"),
            || (
                (k == "content-type") ||
                (
                    (k == "te") ||
                    (
                        (k == "user-agent") ||
                        (
                            (k == "host") ||
                            (
                                (k == "connection") ||
                                (
                                    (k == "keep-alive") ||
                                    (
                                        (k == "proxy-connection") ||
                                        ((k == "transfer-encoding") || ((k == "upgrade") || (k == "content-length")))
                                    )
                                )
                            )
                        )
                    )
                )
            )
        )
    }

    /// Encode custom metadata into wire header pairs: names are lowercased, reserved or invalid names
    /// are dropped, "-bin" values are Base64-encoded, and other values have surrounding SP/HTAB trimmed
    /// (RFC 9113 Section 8.2.1 forbids them on the wire) and must be printable ASCII.
    pub fn md_to_wire(md: HashMap<String, String>, keys: Vec<String>, acc: Vec<(String, String)>) -> Vec<(String, String)> {
        if keys.is_none() {
            reverse(acc)
        } else {
            let k0 = head(keys);
            let k = string_downcase(k0);
            let v0 = md.get(k0);
            let start = md_left(v0, 0, v0.len());
            let v = if al_truthy(&(ends_with(k, "-bin"))) {
                v0
            } else {
                (&v0[start..md_right(v0, start, v0.len())] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            if ((!al_truthy(&(md_name_ok(k)))) || al_truthy(&(md_reserved(k)))) {
                md_to_wire(md, tail(keys), acc)
            } else if al_truthy(&(ends_with(k, "-bin"))) {
                md_to_wire(md, tail(keys), cons(cons(k, grpc_base64_encode(v)), acc))
            } else if al_truthy(&(md_value_ok(v))) {
                md_to_wire(md, tail(keys), cons(cons(k, v), acc))
            } else {
                md_to_wire(md, tail(keys), acc)
            }
        }
    }

    /// Trim HTTP optional whitespace from the left of one metadata value.
    // local
    fn md_left(s: String, i: i64, end: i64) -> i64 {
        if ((i < end) && ((al_at(s, i) == 32) || (al_at(s, i) == 9))) {
            md_left(s, al_wrap((i + 1)), end)
        } else {
            i
        }
    }

    /// Trim HTTP optional whitespace from the right of one metadata value.
    // local
    fn md_right(s: String, start: i64, end: i64) -> i64 {
        if ((start < end) && ((al_at(s, al_wrap((end - 1))) == 32) || (al_at(s, al_wrap((end - 1))) == 9))) {
            md_right(s, start, al_wrap((end - 1)))
        } else {
            end
        }
    }

    /// Decode each comma-separated binary metadata occurrence; nil if any occurrence is malformed.
    // local
    fn md_bin_decode(s: String, i: i64, acc: Vec<String>) -> Vec<String> {
        let comma = bytes_find_byte(s, i, 44);
        let end = (if (comma < 0) { s.len() } else { comma });
        let start = md_left(s, i, end);
        let v = grpc_base64_decode((&s[start..md_right(s, start, end)] /* approximate: byte-string sub, panics off a UTF-8 boundary */));
        if v.is_none() {
            None
        } else if (comma < 0) {
            reverse(cons(v, acc))
        } else {
            md_bin_decode(s, al_wrap((comma + 1)), cons(v, acc))
        }
    }

    /// Use a key that cannot occur on the wire to retain repeated binary values alongside the first.
    // local
    fn md_bin_key(k: String) -> String {
        concat(":grpc-bin:", k)
    }

    /// Read all decoded occurrences of a binary metadata key, in wire order.
    /// The ordinary metadata lookup still returns the first occurrence for compatibility.
    pub fn grpc_binary_metadata_values(md: HashMap<String, String>, k: String) -> Vec<String> {
        let multi = md_bin_key(k);
        if md.contains_key(multi) {
            md_bin_decode(md.get(multi), 0, None)
        } else if (al_truthy(&(ends_with(k, "-bin"))) && md.contains_key(k)) {
            vec![md.get(k)]
        } else {
            None
        }
    }

    /// Decode binary metadata, retaining repeated occurrences and dropping malformed values.
    // local
    fn md_from_wire(hdrs: HashMap<String, String>, keys: Vec<String>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if keys.is_none() {
            acc
        } else {
            let k = head(keys);
            let v = hdrs.get(k);
            if al_truthy(&(ends_with(k, "-bin"))) {
                let ds = md_bin_decode(v, 0, None);
                md_from_wire(hdrs, tail(keys), (if ds.is_none() { acc } else { (if tail(ds).is_none() { map_put(acc, k, head(ds)) } else { map_put(map_put(acc, k, head(ds)), md_bin_key(k), v) }) }))
            } else {
                md_from_wire(hdrs, tail(keys), map_put(acc, k, v))
            }
        }
    }

    /// Decode all "-bin" values of a header map.
    pub fn md_decode(hdrs: HashMap<String, String>) -> HashMap<String, String> {
        md_from_wire(hdrs, map_keys(hdrs), HashMap::new())
    }

    /// Convert a list of header pairs into a map (later duplicates overwrite earlier ones).
    pub fn pairs_to_map(ps: Vec<(String, String)>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if ps.is_none() {
            acc
        } else {
            pairs_to_map(tail(ps), map_put(acc, head(head(ps)), tail(head(ps))))
        }
    }

    /// True when a content-type names the gRPC protocol ("application/grpc", "+proto", ";params").
    pub fn grpc_content_type_p(ct: String) -> bool {
        let c = string_downcase(ct);
        if (c == "application/grpc") {
            true
        } else {
            al_or(starts_with(c, "application/grpc+"), || starts_with(c, "application/grpc;"))
        }
    }

    /// Validated request header block: err is "" when well-formed.
    pub struct GsReqHdrs {
        pub err: String,
        pub pseudo: HashMap<String, String>,
        pub headers: HashMap<String, String>,
    }

    pub fn make_gsreqhdrs(err: String, pseudo: HashMap<String, String>, headers: HashMap<String, String>) -> GsReqHdrs {
        GsReqHdrs { err, pseudo, headers }
    }

    /// Per-connection HTTP/2 control-frame and rapid-reset flood counters (CVE-2019-9512/9515, CVE-2023-44487).
    pub struct GsFlood {
        pub ctl_frames: i64,
        pub opened: i64,
        pub resets: i64,
    }

    pub fn make_gsflood(ctl_frames: i64, opened: i64, resets: i64) -> GsFlood {
        GsFlood { ctl_frames, opened, resets }
    }

    /// Construct zeroed flood counters for a fresh gRPC HTTP/2 connection.
    pub fn gs_flood_new() -> GsFlood {
        make_gsflood(0, 0, 0)
    }

    /// Count one non-ACK PING or SETTINGS control frame; returns nil once the 1024-frame flood cap is exceeded.
    pub fn gs_flood_ctl(fl: GsFlood) -> Option<GsFlood> {
        let n = al_wrap((gsflood_ctl_frames(fl) + 1));
        if (n > 1024) {
            None
        } else {
            gsflood_with_ctl_frames(fl, n)
        }
    }

    /// Count one newly opened peer stream for rapid-reset ratio accounting.
    pub fn gs_flood_open(fl: GsFlood) -> GsFlood {
        gsflood_with_opened(fl, al_wrap((gsflood_opened(fl) + 1)))
    }

    /// Count one peer RST_STREAM; returns nil once resets exceed opened/2 + 100 (CVE-2023-44487 rapid-reset cap).
    pub fn gs_flood_reset(fl: GsFlood) -> Option<GsFlood> {
        let nr = al_wrap((gsflood_resets(fl) + 1));
        if (nr > al_wrap(((gsflood_opened(fl) >> 1) + 100))) {
            None
        } else {
            gsflood_with_resets(fl, nr)
        }
    }

    /// Connection-specific header names forbidden in HTTP/2 (RFC 9113 Section 8.2.2).
    // local
    fn conn_specific_p(k: String) -> bool {
        (
            (k == "connection") ||
            (
                (k == "keep-alive") ||
                ((k == "proxy-connection") || ((k == "transfer-encoding") || (k == "upgrade")))
            )
        )
    }

    /// True when a header value holds only RFC 9110 field-content bytes (HTAB, SP, VCHAR, obs-text; no CTL/DEL).
    // local
    fn hv_ok_loop(v: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&({
            let c = al_at(v, i);
            (((c < 32) && (!(c == 9))) || (c == 127))
        })) {
            None
        } else {
            hv_ok_loop(v, al_wrap((i + 1)), n)
        }
    }

    /// True for ASCII SP or HTAB.
    // local
    fn ws_byte_p(c: i64) -> bool {
        ((c == 32) || (c == 9))
    }

    /// RFC 9113 Section 8.2.1 field value check: valid field-content bytes only and no leading or trailing SP/HTAB.
    // local
    fn hv_ok(v: String) -> bool {
        let n = v.len();
        if al_truthy(&(hv_ok_loop(v, 0, n))) {
            (
                (n == 0) ||
                (!(al_truthy(&(ws_byte_p(al_at(v, 0)))) || al_truthy(&(ws_byte_p(al_at(v, al_wrap((n - 1))))))))
            )
        } else {
            None
        }
    }

    /// True for a lowercase RFC 9110 tchar byte (RFC 9113 Section 8.2.1 regular field-name alphabet).
    // local
    fn hn_tchar_lower_p(c: i64) -> bool {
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

    /// True when a header name consists strictly of lowercase RFC 9110 tchar bytes.
    // local
    fn hn_ok_loop(k: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&(hn_tchar_lower_p(al_at(k, i)))) {
            hn_ok_loop(k, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for a non-empty RFC 9110 token (tchar including A-Z, for :method).
    // local
    fn pseudo_token_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            (n > 0)
        } else if al_truthy(&({
            let c = al_at(s, i);
            (if ((c >= 65) && (c <= 90)) { true } else { hn_tchar_lower_p(c) })
        })) {
            pseudo_token_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for an ASCII letter (A-Z or a-z).
    // local
    fn ascii_alpha_p(c: i64) -> bool {
        (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)))
    }

    /// True for an RFC 3986 Section 3.1 scheme tail: *(ALPHA / DIGIT / "+" / "-" / ".").
    // local
    fn pseudo_scheme_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&({
            let c = al_at(s, i);
            al_or(
                ascii_alpha_p(c),
                || (((c >= 48) && (c <= 57)) || ((c == 43) || ((c == 45) || (c == 46))))
            )
        })) {
            pseudo_scheme_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for a valid RFC 3986 :scheme pseudo-header.
    // local
    fn pseudo_scheme_ok(s: String) -> bool {
        if (s.len() > 0) {
            if al_truthy(&(ascii_alpha_p(al_at(s, 0)))) {
                pseudo_scheme_loop(s, 1, s.len())
            } else {
                None
            }
        } else {
            None
        }
    }

    /// True for a valid RFC 9113 Section 8.3.1 :authority or host value (non-empty host[:port]).
    // local
    fn pseudo_authority_ok(a: String) -> bool {
        (if (a.len() > 0) { h1x::valid_host_value_p(a) } else { None })
    }

    /// True for message-framing/routing headers forbidden in trailers (RFC 9110 Section 6.5.1).
    // local
    fn gs_forbidden_trailer_p(k: String) -> bool {
        ((k == "content-length") || ((k == "host") || (k == "te")))
    }

    /// Parse a non-empty decimal content-length value, or -1 if malformed or overflowing.
    // local
    fn gs_parse_clen(v: String) -> i64 {
        if (v.len() == 0) {
            -1
        } else {
            parse_digits(v, 0, v.len(), 0)
        }
    }

    /// Declared request content-length from validated headers, or -1 when absent.
    pub fn gs_hdr_clen(hs: HashMap<String, String>) -> i64 {
        if hs.contains_key("content-length") {
            gs_parse_clen(hs.get("content-length"))
        } else {
            -1
        }
    }

    /// True for a valid RFC 9113 Section 8.3.1 :path (visible non-space ASCII; starts with '/' or '*' for OPTIONS).
    // local
    fn pseudo_path_ok(method: String, scheme: String, path: String) -> bool {
        let n = path.len();
        let sl = string_downcase(scheme);
        if (n > 0) {
            if al_truthy(&(path_ok_loop(path, 0, n))) {
                (
                    (!((sl == "http") || (sl == "https"))) ||
                    ((al_at(path, 0) == 47) || ((method == "OPTIONS") && (path == "*")))
                )
            } else {
                None
            }
        } else {
            None
        }
    }

    /// A failed header validation result carrying detail d.
    pub fn make_gsreqhdrs_err(ps: HashMap<String, String>, hs: HashMap<String, String>, d: String) -> GsReqHdrs {
        make_gsreqhdrs(d, ps, hs)
    }

    /// Join each field once, in wire order, keeping cookies' distinct HTTP/2 separator.
    // local
    fn gs_join_hdrs(frags: HashMap<String, Vec<String>>, ks: Vec<String>, out: HashMap<String, String>) -> HashMap<String, String> {
        if ks.is_none() {
            out
        } else {
            let k = head(ks);
            let parts = frags.get(k);
            gs_join_hdrs(frags, tail(ks), map_put(out, k, bytes_concat(reverse(parts))))
        }
    }

    /// Validate decoded fields in wire order; hold duplicates as fragments until the entire list is valid.
    pub fn gs_parse_hdrs(pairs: Vec<(String, String)>, trailers_p: bool, seen_reg: bool, r: GsReqHdrs, frags: HashMap<String, Vec<String>>) -> GsReqHdrs {
        if pairs.is_none() {
            gsreqhdrs_with_headers(
                r,
                if al_truthy(&(trailers_p)) {
                    HashMap::new()
                } else {
                    gs_join_hdrs(frags, map_keys(frags), HashMap::new())
                }
            )
        } else {
            let k = head(head(pairs));
            let v = tail(head(pairs));
            let ps = gsreqhdrs_pseudo(r);
            let hs = gsreqhdrs_headers(r);
            if (k.len() == 0) {
                make_gsreqhdrs_err(ps, hs, "empty header name")
            } else if (!al_truthy(&(hv_ok(v)))) {
                make_gsreqhdrs_err(ps, hs, "invalid header value")
            } else if (al_at(k, 0) == 58) {
                if al_truthy(&(trailers_p)) {
                    make_gsreqhdrs_err(ps, hs, "pseudo-header in trailers")
                } else if al_truthy(&(seen_reg)) {
                    make_gsreqhdrs_err(ps, hs, "pseudo-header after regular header")
                } else if (!((k == ":method") || (k == ":scheme") || (k == ":path") || (k == ":authority"))) {
                    make_gsreqhdrs_err(ps, hs, concat("unknown pseudo-header ", k))
                } else if ps.contains_key(k) {
                    make_gsreqhdrs_err(ps, hs, concat("duplicate pseudo-header ", k))
                } else {
                    gs_parse_hdrs(tail(pairs), trailers_p, None, gsreqhdrs_with_pseudo(r, map_put(ps, k, v)), frags)
                }
            } else if (!(al_truthy(&(hn_ok_loop(k, 0, k.len()))))) {
                make_gsreqhdrs_err(ps, hs, "invalid header name")
            } else if al_truthy(&(conn_specific_p(k))) {
                make_gsreqhdrs_err(ps, hs, concat("connection-specific header ", k))
            } else if (al_truthy(&(trailers_p)) && al_truthy(&(gs_forbidden_trailer_p(k)))) {
                make_gsreqhdrs_err(ps, hs, concat("forbidden trailer header ", k))
            } else if (k == "te") {
                if ((!(v == "trailers")) || frags.contains_key("te")) {
                    make_gsreqhdrs_err(ps, hs, "te other than single trailers")
                } else {
                    gs_parse_hdrs(tail(pairs), trailers_p, true, r, map_put(frags, k, vec![v]))
                }
            } else if ((!al_truthy(&(trailers_p))) && (k == "host")) {
                if (frags.contains_key("host") || (!al_truthy(&(pseudo_authority_ok(v))))) {
                    make_gsreqhdrs_err(ps, hs, "duplicate or invalid host header")
                } else {
                    gs_parse_hdrs(tail(pairs), trailers_p, true, r, map_put(frags, k, vec![v]))
                }
            } else if ((!al_truthy(&(trailers_p))) && (k == "content-length")) {
                let n = gs_parse_clen(v);
                let prev = al_map_get_or(frags, "content-length", None);
                if (n < 0) {
                    make_gsreqhdrs_err(ps, hs, "invalid content-length")
                } else if ((!prev.is_none()) && (!(gs_parse_clen(head(prev)) == n))) {
                    make_gsreqhdrs_err(ps, hs, "conflicting content-length")
                } else {
                    gs_parse_hdrs(tail(pairs), trailers_p, true, r, (if prev.is_none() { map_put(frags, k, vec![v]) } else { frags }))
                }
            } else {
                let prev = al_map_get_or(frags, k, None);
                let parts = if prev.is_none() {
                    vec![v]
                } else {
                    cons(v, cons((if (k == "cookie") { "; " } else { ", " }), prev))
                };
                gs_parse_hdrs(tail(pairs), trailers_p, true, r, (if al_truthy(&(trailers_p)) { frags } else { map_put(frags, k, parts) }))
            }
        }
    }

    /// Check required request pseudo-headers and their syntax after parsing (RFC 9113 Section 8.3.1).
    pub fn gs_req_hdrs(pairs: Vec<(String, String)>) -> GsReqHdrs {
        let r = gs_parse_hdrs(pairs, None, None, make_gsreqhdrs("", HashMap::new(), HashMap::new()), HashMap::new());
        let ps = gsreqhdrs_pseudo(r);
        let hs = gsreqhdrs_headers(r);
        if (!(gsreqhdrs_err(r) == "")) {
            r
        } else if (!(ps.contains_key(":method") && ps.contains_key(":scheme") && ps.contains_key(":path"))) {
            gsreqhdrs_with_err(r, "missing required pseudo-header")
        } else {
            let m = ps.get(":method");
            let sc = ps.get(":scheme");
            let p = ps.get(":path");
            if (!(al_truthy(&(pseudo_token_loop(m, 0, m.len()))))) {
                gsreqhdrs_with_err(r, "invalid :method pseudo-header")
            } else if (!al_truthy(&(pseudo_scheme_ok(sc)))) {
                gsreqhdrs_with_err(r, "invalid :scheme pseudo-header")
            } else if (!(al_truthy(&(pseudo_path_ok(m, sc, p))))) {
                gsreqhdrs_with_err(r, "invalid :path pseudo-header")
            } else if (ps.contains_key(":authority") && (!al_truthy(&(pseudo_authority_ok(ps.get(":authority")))))) {
                gsreqhdrs_with_err(r, "invalid :authority pseudo-header")
            } else if (ps.contains_key(":authority") &&
                hs.contains_key("host") &&
                (!(string_downcase(ps.get(":authority")) == string_downcase(hs.get("host"))))) {
                gsreqhdrs_with_err(r, "conflicting :authority and host")
            } else {
                r
            }
        }
    }

    /// Skip a length-prefixed HPACK literal without decoding its string bytes.
    // local
    fn gs_hpack_skip_str(block: String, pos: i64) -> i64 {
        let __xar_m = h2::acr_h2_hpack_int_decode(block, pos, 7);
        if false {
            -1
        } else if false {
            if (size > al_wrap((block.len() - start))) {
                -1
            } else {
                al_wrap((start + size))
            }
        } else {
            None
        }
    }

    /// Locate the end of a literal field; indexed fields and size updates end at the prefix integer.
    // local
    fn gs_hpack_field_end(block: String, pos: i64, prefix: i64) -> i64 {
        let __xar_m = h2::acr_h2_hpack_int_decode(block, pos, prefix);
        if false {
            -1
        } else if false {
            if ((prefix == 7) || (prefix == 5)) {
                next
            } else {
                let val = (if (idx == 0) { gs_hpack_skip_str(block, next) } else { next });
                if (val < 0) {
                    -1
                } else {
                    gs_hpack_skip_str(block, val)
                }
            }
        } else {
            None
        }
    }

    /// Decode one representation at a time, charging RFC 7541 field sizes and bounding leading dynamic
    /// table size updates before retaining any pair. On overflow close the connection.
    pub fn gs_hpack_decode(ctx: h2::Hpackctx, block: String, pos: i64, size: i64, count: i64, upds: i64, acc: Vec<(String, String)>) -> h2::Hpackdecoderes {
        if (pos == block.len()) {
            h2::hpackok(reverse(acc), ctx)
        } else {
            let b = al_at(block, pos);
            let prefix = (if (b >= 128) { 7 } else { (if (b >= 64) { 6 } else { (if (b >= 32) { 5 } else { 4 }) }) });
            let next = gs_hpack_field_end(block, pos, prefix);
            if (next < 0) {
                h2::hpackerr("truncated HPACK representation")
            } else if ((prefix == 5) && (count > 0)) {
                h2::hpackerr("HPACK size update after header field")
            } else if ((prefix == 5) && (upds >= 32)) {
                h2::hpackerr("too many HPACK dynamic table size updates")
            } else if ((!(prefix == 5)) && (count >= 128)) {
                h2::hpackerr("too many decoded header fields")
            } else {
                let __xar_m = h2::acr_h2_hpack_decode(
        ctx,
        (&block[pos..next] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    );
                if false {
                    h2::hpackerr(detail)
                } else if false {
                    if fields.is_none() {
                        gs_hpack_decode(ctx1, block, next, size, count, al_wrap((upds + 1)), acc)
                    } else {
                        let p = head(fields);
                        let total = al_wrap((size + al_wrap((32 + al_wrap((head(p).len() + tail(p).len()))))));
                        if (total > 65536) {
                            h2::hpackerr("decoded header list exceeds 64 KiB")
                        } else {
                            gs_hpack_decode(ctx1, block, next, total, al_wrap((count + 1)), upds, cons(p, acc))
                        }
                    }
                } else {
                    None
                }
            }
        }
    }

    /// Strip PADDED and PRIORITY fields from a HEADERS payload, failing closed to "" if truncated or over-padded.
    pub fn strip_headers(flags: i64, payload: String) -> String {
        let n = payload.len();
        let padded = (!((flags & 8) == 0));
        let prio = (!((flags & 32) == 0));
        let start = al_wrap(((if al_truthy(&(padded)) { 1 } else { 0 }) + (if al_truthy(&(prio)) { 5 } else { 0 })));
        if (start > n) {
            ""
        } else {
            let pad = (if al_truthy(&(padded)) { al_at(payload, 0) } else { 0 });
            let end = al_wrap((n - pad));
            if (end <= start) {
                ""
            } else {
                (&payload[start..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }
        }
    }

    /// Strip PADDED bytes from a DATA payload, failing closed to "" if empty or over-padded.
    pub fn strip_data(flags: i64, payload: String) -> String {
        if ((flags & 8) == 0) {
            payload
        } else {
            let n = payload.len();
            if (n <= 0) {
                ""
            } else {
                let end = al_wrap((n - al_at(payload, 0)));
                if (end <= 1) {
                    ""
                } else {
                    (&payload[1..end] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            }
        }
    }

    /// Sum of fragment lengths.
    pub fn chunks_len(xs: Vec<String>, acc: i64) -> i64 {
        if xs.is_none() {
            acc
        } else {
            chunks_len(tail(xs), al_wrap((acc + head(xs).len())))
        }
    }

    /// Split an HPACK block into HEADERS + CONTINUATION frames no larger than max-frame (clamped >= 1 to guarantee progress).
    pub fn header_frames(sid: i64, block: String, off: i64, max_frame: i64, es: bool, first: bool, acc: Vec<String>) -> String {
        let n = block.len();
        let pos = (if (off < 0) { 0 } else { (if (off > n) { n } else { off }) });
        let mf = (if (max_frame < 1) { 16384 } else { max_frame });
        let take = imin(al_wrap((n - pos)), mf);
        let last = (al_wrap((pos + take)) >= n);
        let flags = ((if (al_truthy(&(first)) && al_truthy(&(es))) { 1 } else { 0 }) | (if al_truthy(&(last)) { 4 } else { 0 }));
        let frame = h2::acr_h2_encode_frame(
            (if al_truthy(&(first)) { 1 } else { 9 }),
            flags,
            sid,
            (&block[pos..al_wrap((pos + take))] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        );
        let acc1 = cons(frame, acc);
        if al_truthy(&(last)) {
            bytes_concat(reverse(acc1))
        } else {
            header_frames(sid, block, al_wrap((pos + take)), mf, es, None, acc1)
        }
    }

    /// Trailer pairs carrying grpc-status, an optional percent-encoded grpc-message, and validated custom
    /// metadata (the same rules as client metadata).
    pub fn status_pairs(status: i64, message: String, md: HashMap<String, String>) -> Vec<(String, String)> {
        let base = if (message.len() == 0) {
            vec![cons("grpc-status", status.to_string())]
        } else {
            vec![cons("grpc-status", status.to_string()), cons("grpc-message", grpc_pct_encode(message))]
        };
        append(base, md_to_wire(md, map_keys(md), None))
    }

    /// Initial response header pairs for a gRPC response.
    pub fn resp_pairs() -> Vec<(String, String)> {
        vec![
            cons(":status", "200"),
            cons("content-type", "application/grpc"),
            cons("grpc-accept-encoding", "identity")
        ]
    }

    /// Request headers for a call: gRPC content-type, te: trailers, optional grpc-timeout, user agent,
    /// and validated custom metadata.
    pub fn call_headers(md: HashMap<String, String>, timeout_ms: i64) -> HashMap<String, String> {
        let base = HashMap::from([
            ("content-type", "application/grpc"),
            ("te", "trailers"),
            ("user-agent", "alien-grpc/1.0")
        ]);
        let b1 = if (timeout_ms > 0) {
            map_put(base, "grpc-timeout", grpc_format_timeout(timeout_ms))
        } else {
            base
        };
        pairs_to_map(md_to_wire(md, map_keys(md), None), b1)
    }

    /// Parse a grpc-status value: a decimal code, or -1 when malformed.
    pub fn parse_status(s: String) -> i64 {
        if ((s.len() == 0) || (s.len() > 2)) {
            -1
        } else {
            let v = parse_digits(s, 0, s.len(), 0);
            if (v > 16) {
                -1
            } else {
                v
            }
        }
    }

    /// Check every byte of a request :path from i (visible non-space ASCII only, preventing header injection).
    // local
    fn path_ok_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&({
            let c = al_at(s, i);
            ((c >= 33) && (c <= 126))
        })) {
            path_ok_loop(s, al_wrap((i + 1)), n)
        } else {
            None
        }
    }

    /// True for a non-empty HTTP/2 :path beginning with '/' and holding only visible ASCII bytes.
    pub fn grpc_path_ok(path: String) -> bool {
        if (path.len() > 0) {
            (if (al_at(path, 0) == 47) { path_ok_loop(path, 0, path.len()) } else { None })
        } else {
            None
        }
    }

    /// Summary of one validated RFC 9113 SETTINGS frame applied in O(K + M) instead of O(K * M).
    pub struct GrpcSettings {
        pub err: i64,
        pub has_ht: bool,
        pub ht: i64,
        pub min_ht: i64,
        pub iw: i64,
        pub mf: i64,
        pub ms: i64,
    }

    pub fn make_grpcsettings(err: i64, has_ht: bool, ht: i64, min_ht: i64, iw: i64, mf: i64, ms: i64) -> GrpcSettings {
        GrpcSettings { err, has_ht, ht, min_ht, iw, mf, ms }
    }

    /// Return t iff SETTINGS payload p[off..n) contains any SETTINGS_INITIAL_WINDOW_SIZE (id 4) entry.
    pub fn grpc_settings_has_iws_p(p: String, off: i64, n: i64) -> bool {
        if (off >= n) {
            None
        } else if (rd_u16(p, off) == 4) {
            true
        } else {
            grpc_settings_has_iws_p(p, al_wrap((off + 6)), n)
        }
    }

    /// Single-pass RFC 9113 Section 6.5.2/6.5.3 SETTINGS validator checking in-order window overflow
    /// against max-win and tracking min HEADER_TABLE_SIZE so callers adjust streams and HPACK once.
    // local
    fn parse_settings_go(p: String, off: i64, n: i64, old_iw: i64, max_win: i64, from_server: bool, has_ht: bool, ht: i64, min_ht: i64, iw: i64, mf: i64, ms: i64) -> GrpcSettings {
        if (off >= n) {
            make_grpcsettings(0, has_ht, ht, min_ht, iw, mf, ms)
        } else {
            let id = rd_u16(p, off);
            let v = rd_u32(p, al_wrap((off + 2)));
            let next = al_wrap((off + 6));
            if (id == 1) {
                parse_settings_go(p, next, n, old_iw, max_win, from_server, true, v, (if al_truthy(&(has_ht)) { imin(min_ht, v) } else { v }), iw, mf, ms)
            } else if (id == 2) {
                if al_truthy(&((if al_truthy(&(from_server)) { (!(v == 0)) } else { (v > 1) }))) {
                    make_grpcsettings(1, None, 0, 0, iw, mf, ms)
                } else {
                    parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, ms)
                }
            } else if (id == 3) {
                parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, v)
            } else if (id == 4) {
                if ((v > 2147483647) || (al_wrap((max_win + al_wrap((v - old_iw)))) > 2147483647)) {
                    make_grpcsettings(3, None, 0, 0, iw, mf, ms)
                } else {
                    parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, v, mf, ms)
                }
            } else if (id == 5) {
                if ((v < 16384) || (v > 16777215)) {
                    make_grpcsettings(1, None, 0, 0, iw, mf, ms)
                } else {
                    parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, v, ms)
                }
            } else {
                parse_settings_go(p, next, n, old_iw, max_win, from_server, has_ht, ht, min_ht, iw, mf, ms)
            }
        }
    }

    /// Validate SETTINGS payload p in O(K), checking intermediate INITIAL_WINDOW_SIZE overflow against max-win.
    pub fn grpc_parse_settings(p: String, old_iw: i64, max_win: i64, old_mf: i64, old_ms: i64, from_server: bool) -> GrpcSettings {
        parse_settings_go(p, 0, p.len(), old_iw, max_win, from_server, None, 0, 0, old_iw, old_mf, old_ms)
    }

}

