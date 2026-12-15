// [Alien pure view (rust) | 149 fns, 4 structs | 39 effectful]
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

pub mod acr_http_parse {
    // export: httpheaders, httpcfg, httpparsereq, tcpreq, rdres, statusline, hdrstate, tlshdrres, tlshdrok, tlshdrerr, tlsbufres, tlsbufok, tlsbuftoolarge, tlsbuferr, format-status-line, int-to-hex, starts-with-p, wire-atom-p, sanitize-hdr-str, format-headers-tracked, parse-status-line, read-header-block, read-until-eof-loop, tls-read-header-block, tls-read-exact-body, tls-read-chunked-loop, tls-read-until-eof-loop, read-http-request, read-http-request-from, repeat-http-request, deltamemo, http-intern-method, http-no-ctl-p, http-trim-left, http-trim-right, http-common-prefix-len, try-delta-step, make-prev-req, no-prev-req, tls-read-http-request, http-ascii-lower, http-trim-ows, http-parse-nonneg-int, http-eq-ci-slice-p, http-token-range-p, http-header-has-token-ci-p, http-should-keep-alive-p, http-head-framing-ok-p, http-parse-headers, http-read-exact-body, http-read-chunked, dlsrc, dlfd, dltls, dlres, make-dlres, dlres-tag, dlres-data, dlres-rest, dlres-src, dl-left-ms, read-header-range-dl, read-exact-loop-dl, read-line-crlf-dl, read-chunked-loop-dl, read-chunked-trailers-dl, read-until-eof-dl, httprespheaders, status-no-body-p, status-interim-p, valid-http-status, headers-closes-conn-p, hdrs-closes-conn-p, canonical-content-type-line, format-simple-response, format-http-response-parts, stream-head-wire, strip-framing-loop, copy-str-headers

    use acr_net as net;

    use acr_tls as tls;

    use acr_http_tls_buf::*;

    /// Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list.
    pub type HttpHeaders = HashMap<String, AlienVal<(String, Vec<String>)>>;

    /// Per-server HTTP/1.1 connection and framing configuration.
    pub type HttpCfg = HashMap<Val, Val> /* record {:max-body-bytes: i64, :max-header-bytes: i64, :max-keep-alive-requests: i64, :read-timeout-ms: i64, :write-timeout-ms: i64} */;

    /// Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers.
    pub type HttpParseReq = HashMap<Val, Val> /* record {:body: String, :fd: i64, :headers: HttpHeaders, :keep-alive: bool, :method: String, :path: String, :query: String, :tls-conn?: tls::Tlsconnection, :version: String, :write-timeout-ms: i64} */;

    /// Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
    /// detail), and rest the bytes already buffered past them.
    pub type RdRes = (Symbol, String, String);

    /// Parsed request line #(tag method path query version); an 'err result carries its detail as method.
    pub type ReqLine = (Symbol, String, String, String, String);

    /// Parsed status line #(tag version status reason); an 'err result carries its detail as version.
    pub type StatusLine = (Symbol, String, i64, String);

    /// Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host).
    pub type HdrState = (Vec<String>, bool, bool, bool, bool);

    /// Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection).
    #[derive(Debug, Clone, PartialEq)]
    pub enum TlsHdrRes {
        TlsHdrOk(tls::Tlsconnection, String, String),
        TlsHdrErr(tls::Tlsconnection, Symbol, String),
    }

    /// Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection).
    #[derive(Debug, Clone, PartialEq)]
    pub enum TlsBufRes {
        TlsBufOk(tls::Tlsconnection, String, String),
        TlsBufTooLarge(tls::Tlsconnection, String),
        TlsBufErr(tls::Tlsconnection, String),
    }

    /// Lowercase field bytes without building and concatenating intermediate lists of chunks.
    // local
    fn ascii_lower(s: String) -> String {
        bytes_ascii_downcase(s)
    }

    /// Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once).
    // local
    fn trim_left_idx(s: String, i: i64, n: i64) -> i64 {
        if ((i >= n) ||
            al_truthy(&({
                let b = al_at(s, i);
                ((b > 32) || (!((b == 32) || (b == 9) || (b == 13) || (b == 10))))
            }))) {
            i
        } else {
            trim_left_idx(s, al_wrap((i + 1)), n)
        }
    }

    /// Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips.
    // local
    fn trim_right_idx(s: String, lo: i64, hi: i64) -> i64 {
        if ((hi <= lo) ||
            al_truthy(&({
                let b = al_at(s, al_wrap((hi - 1)));
                ((b > 32) || (!((b == 32) || (b == 9) || (b == 13) || (b == 10))))
            }))) {
            hi
        } else {
            trim_right_idx(s, lo, al_wrap((hi - 1)))
        }
    }

    /// Trims leading and trailing HTTP optional whitespace from s.
    // local
    fn trim_ows(s: String) -> String {
        let n = s.len();
        let lo = trim_left_idx(s, 0, n);
        let hi = trim_right_idx(s, lo, n);
        if ((lo == 0) && (hi == n)) {
            s
        } else {
            (&s[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
    /// Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
    // local
    fn parse_uint_loop(s: String, i: i64, n: i64, acc: i64) -> i64 {
        if (i >= n) {
            acc
        } else {
            let b = al_at(s, i);
            if ((b < 48) || (b > 57)) {
                -1
            } else {
                let d = al_wrap((b - 48));
                if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
                    -1
                } else {
                    parse_uint_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 10)) + d)))
                }
            }
        }
    }

    /// Parses a trimmed non-negative decimal integer string, returning -1 on invalid input.
    // local
    fn parse_nonneg_int(raw: String) -> i64 {
        let s = trim_ows(raw);
        let n = s.len();
        if (n == 0) {
            -1
        } else {
            parse_uint_loop(s, 0, n, 0)
        }
    }

    /// Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit.
    // local
    fn hex_digit_val(b: i64) -> i64 {
        if ((b >= 48) && (b <= 57)) {
            al_wrap((b - 48))
        } else if ((b >= 97) && (b <= 102)) {
            al_wrap((b - 87))
        } else if ((b >= 65) && (b <= 70)) {
            al_wrap((b - 55))
        } else {
            -1
        }
    }

    /// Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions).
    // local
    fn ctl_byte_p(b: i64) -> bool {
        (((b < 32) && (!(b == 9))) || (b == 127))
    }

    /// Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
    /// check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
    /// carry between byte lanes. The two tests require each lane to be in [32, 126].
    // local
    fn visible_ascii_word_p(w: i64) -> bool {
        let high = 36170086419038336;
        (
            ((w & high) == 0) &&
            (
                ((al_wrap(((w | high) - 9042521604759584)) & high) == high) &&
                ((al_wrap((w + 282578800148737)) & high) == 0)
            )
        )
    }

    /// Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
    /// left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
    /// every byte left is visible, and when it fails the exact byte test decides.
    // local
    fn no_ctl_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if (al_wrap((i + 7)) <= n) {
            let w = bytes_u56_at(s, i);
            let high = 36170086419038336;
            if (((w & high) == 0) &&
                ((al_wrap(((w | high) - 9042521604759584)) & high) == high) &&
                ((al_wrap((w + 282578800148737)) & high) == 0)) {
                no_ctl_loop(s, al_wrap((i + 7)), n)
            } else {
                if (!(al_truthy(&(ctl_byte_p(al_at(s, i)))))) {
                    no_ctl_loop(s, al_wrap((i + 1)), n)
                } else {
                    None
                }
            }
        } else if ((n >= 7) && al_truthy(&(visible_ascii_word_p(bytes_u56_at(s, al_wrap((n - 7))))))) {
            true
        } else if al_truthy(&(ctl_byte_p(al_at(s, i)))) {
            None
        } else {
            no_ctl_loop(s, al_wrap((i + 1)), n)
        }
    }

    /// Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop.
    // local
    fn fast_trim_left(s: String, lo: i64, hi: i64) -> i64 {
        let lo1 = (if ((lo < hi) && (al_at(s, lo) == 32)) { al_wrap((lo + 1)) } else { lo });
        if ((lo1 < hi) && (al_at(s, lo1) <= 32)) {
            trim_left_idx(s, lo1, hi)
        } else {
            lo1
        }
    }

    /// Fast OWS right trim: checks the last byte before entering the loop.
    // local
    fn fast_trim_right(s: String, lo: i64, hi: i64) -> i64 {
        if ((hi > lo) && (al_at(s, al_wrap((hi - 1))) <= 32)) {
            trim_right_idx(s, lo, hi)
        } else {
            hi
        }
    }

    /// Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
    /// lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
    // local
    fn fast_no_ctl_p(s: String, lo: i64, hi: i64) -> bool {
        let vlen = al_wrap((hi - lo));
        if (vlen <= 0) {
            true
        } else if (vlen <= 7) {
            if ((hi >= 7) && al_truthy(&(visible_ascii_word_p(bytes_u56_at(s, al_wrap((hi - 7))))))) {
                true
            } else {
                no_ctl_loop(s, lo, hi)
            }
        } else if (vlen <= 14) {
            if (al_truthy(&(visible_ascii_word_p(bytes_u56_at(s, lo)))) &&
                al_truthy(&(visible_ascii_word_p(bytes_u56_at(s, al_wrap((hi - 7))))))) {
                true
            } else {
                no_ctl_loop(s, lo, hi)
            }
        } else {
            no_ctl_loop(s, lo, hi)
        }
    }

    /// Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
    /// Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
    // local
    fn chunk_ext_ok_p(s: String, i: i64, n: i64, saw_ws: bool) -> bool {
        if (i >= n) {
            (!al_truthy(&(saw_ws)))
        } else {
            let b = al_at(s, i);
            if ((b == 32) || (b == 9)) {
                chunk_ext_ok_p(s, al_wrap((i + 1)), n, true)
            } else if (b == 59) {
                no_ctl_loop(s, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
    /// Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
    // local
    fn parse_hex_loop(s: String, i: i64, n: i64, acc: i64, digits: i64) -> (i64, i64) {
        if (i >= n) {
            if (digits > 0) {
                (acc, 0)
            } else {
                (-1, 0)
            }
        } else {
            let v = hex_digit_val(al_at(s, i));
            if (v >= 0) {
                if (acc > 72057594037927935) {
                    (-1, 0)
                } else {
                    parse_hex_loop(s, al_wrap((i + 1)), n, al_wrap((al_wrap((acc * 16)) + v)), al_wrap((digits + 1)))
                }
            } else if ((digits > 0) && al_truthy(&(chunk_ext_ok_p(s, i, n, None)))) {
                (acc, al_wrap((n - i)))
            } else {
                (-1, 0)
            }
        }
    }

    /// Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing.
    // local
    fn parse_hex_int_ext_range(s: String, lo: i64, hi: i64) -> (i64, i64) {
        if (lo >= hi) {
            (-1, 0)
        } else {
            parse_hex_loop(s, lo, hi, 0, 0)
        }
    }

    /// Encodes a single 0..15 nibble into its lowercase ASCII hex byte string.
    // local
    fn nibble_to_hex(d: i64) -> String {
        bytes_byte((if (d < 10) { al_wrap((48 + d)) } else { al_wrap((87 + d)) }))
    }

    /// Builds reversed lowercase hex digit chunks for positive integer n.
    // local
    fn int_to_hex_loop(n: i64, acc: Vec<String>) -> String {
        if (n == 0) {
            bytes_concat(acc)
        } else {
            int_to_hex_loop(al_div(n, 16), cons(nibble_to_hex(al_mod(n, 16)), acc))
        }
    }

    /// Formats a non-negative integer as a lowercase hexadecimal string.
    pub fn int_to_hex(n: i64) -> String {
        if (n <= 0) {
            "0"
        } else {
            int_to_hex_loop(n, None)
        }
    }

    /// Returns t if string s begins with prefix.
    pub fn starts_with_p(s: String, prefix: String) -> bool {
        let ns = s.len();
        let np = prefix.len();
        (if (np <= ns) { string_eq_at(s, 0, prefix) } else { None })
    }

    /// Returns the standard HTTP/1.1 reason phrase for status code.
    // local
    fn status_reason(code: i64) -> String {
        match code {
            200 => {
                "OK"
            }
            201 => {
                "Created"
            }
            202 => {
                "Accepted"
            }
            204 => {
                "No Content"
            }
            301 => {
                "Moved Permanently"
            }
            302 => {
                "Found"
            }
            304 => {
                "Not Modified"
            }
            307 => {
                "Temporary Redirect"
            }
            308 => {
                "Permanent Redirect"
            }
            400 => {
                "Bad Request"
            }
            401 => {
                "Unauthorized"
            }
            403 => {
                "Forbidden"
            }
            404 => {
                "Not Found"
            }
            405 => {
                "Method Not Allowed"
            }
            408 => {
                "Request Timeout"
            }
            409 => {
                "Conflict"
            }
            413 => {
                "Content Too Large"
            }
            422 => {
                "Unprocessable Content"
            }
            429 => {
                "Too Many Requests"
            }
            431 => {
                "Request Header Fields Too Large"
            }
            500 => {
                "Internal Server Error"
            }
            501 => {
                "Not Implemented"
            }
            502 => {
                "Bad Gateway"
            }
            503 => {
                "Service Unavailable"
            }
            504 => {
                "Gateway Timeout"
            }
            _ => {
                "OK"
            }
        }
    }

    /// Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand.
    pub fn format_status_line(code: i64) -> String {
        match code {
            200 => {
                "HTTP/1.1 200 OK\r\n"
            }
            201 => {
                "HTTP/1.1 201 Created\r\n"
            }
            202 => {
                "HTTP/1.1 202 Accepted\r\n"
            }
            204 => {
                "HTTP/1.1 204 No Content\r\n"
            }
            301 => {
                "HTTP/1.1 301 Moved Permanently\r\n"
            }
            302 => {
                "HTTP/1.1 302 Found\r\n"
            }
            304 => {
                "HTTP/1.1 304 Not Modified\r\n"
            }
            400 => {
                "HTTP/1.1 400 Bad Request\r\n"
            }
            401 => {
                "HTTP/1.1 401 Unauthorized\r\n"
            }
            403 => {
                "HTTP/1.1 403 Forbidden\r\n"
            }
            404 => {
                "HTTP/1.1 404 Not Found\r\n"
            }
            405 => {
                "HTTP/1.1 405 Method Not Allowed\r\n"
            }
            413 => {
                "HTTP/1.1 413 Content Too Large\r\n"
            }
            431 => {
                "HTTP/1.1 431 Request Header Fields Too Large\r\n"
            }
            500 => {
                "HTTP/1.1 500 Internal Server Error\r\n"
            }
            503 => {
                "HTTP/1.1 503 Service Unavailable\r\n"
            }
            _ => {
                let c = (if ((code >= 100) && (code <= 999)) { code } else { 200 });
                concat("HTTP/1.1 ", c.to_string(), " ", status_reason(c), "\r\n")
            }
        }
    }

    /// Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
    /// lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
    /// carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
    // local
    fn ascii_lower_word(w: i64) -> i64 {
        (w | (((al_wrap((w + 17802464409370431)) ^ al_wrap((w + 10455415605503269))) & 36170086419038336) >> 2))
    }

    /// Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
    /// the raw bytes are ASCII (only A-Z fold, as in the byte step).
    // local
    fn eq_ci_slice_loop(raw: String, lo: i64, target: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if ((al_wrap((i + 7)) <= n) && ((bytes_u56_at(raw, al_wrap((lo + i))) & 36170086419038336) == 0)) {
            if (ascii_lower_word(bytes_u56_at(raw, al_wrap((lo + i)))) == bytes_u56_at(target, i)) {
                eq_ci_slice_loop(raw, lo, target, al_wrap((i + 7)), n)
            } else {
                None
            }
        } else {
            let b0 = al_at(raw, al_wrap((lo + i)));
            let b = (if ((b0 >= 65) && (b0 <= 90)) { al_wrap((b0 + 32)) } else { b0 });
            if (b == al_at(target, i)) {
                eq_ci_slice_loop(raw, lo, target, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively.
    // local
    fn eq_ci_slice_p(raw: String, lo: i64, hi: i64, target: String) -> bool {
        let n = target.len();
        if (al_wrap((hi - lo)) == n) {
            al_or(string_eq_at(raw, lo, target), || eq_ci_slice_loop(raw, lo, target, 0, n))
        } else {
            None
        }
    }

    /// Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
    /// length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
    /// folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
    // local
    fn ci_name_eq_loop(raw: String, lo: i64, target: String, i: i64, n: i64) -> bool {
        if (al_wrap((i + 4)) <= n) {
            if ((bytes_u32_at(raw, al_wrap((lo + i))) | 538976288) == bytes_u32_at(target, i)) {
                ci_name_eq_loop(raw, lo, target, al_wrap((i + 4)), n)
            } else {
                None
            }
        } else if (i < n) {
            if ((al_at(raw, al_wrap((lo + i))) | 32) == al_at(target, i)) {
                ci_name_eq_loop(raw, lo, target, al_wrap((i + 1)), n)
            } else {
                None
            }
        } else {
            true
        }
    }

    /// Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop).
    // local
    fn ci_name_match(raw: String, lo: i64, target: String) -> Option<String> {
        if al_truthy(&(ci_name_eq_loop(raw, lo, target, 0, target.len()))) {
            target
        } else {
            None
        }
    }

    /// Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
    /// name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
    // local
    fn common_header_name(raw: String, lo: i64, hi: i64) -> Option<String> {
        match al_wrap((hi - lo)) {
            4 => {
                ci_name_match(raw, lo, "host")
            }
            6 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 97) {
                    ci_name_match(raw, lo, "accept")
                } else if (b == 99) {
                    ci_name_match(raw, lo, "cookie")
                } else if (b == 111) {
                    ci_name_match(raw, lo, "origin")
                } else {
                    None
                }
            }
            7 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 114) {
                    ci_name_match(raw, lo, "referer")
                } else if (b == 117) {
                    ci_name_match(raw, lo, "upgrade")
                } else {
                    None
                }
            }
            10 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 99) {
                    ci_name_match(raw, lo, "connection")
                } else if (b == 117) {
                    ci_name_match(raw, lo, "user-agent")
                } else if (b == 115) {
                    ci_name_match(raw, lo, "set-cookie")
                } else {
                    None
                }
            }
            12 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 99) {
                    ci_name_match(raw, lo, "content-type")
                } else if (b == 120) {
                    ci_name_match(raw, lo, "x-request-id")
                } else {
                    None
                }
            }
            13 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 97) {
                    ci_name_match(raw, lo, "authorization")
                } else if (b == 99) {
                    ci_name_match(raw, lo, "cache-control")
                } else {
                    None
                }
            }
            14 => {
                ci_name_match(raw, lo, "content-length")
            }
            15 => {
                let b = (al_at(raw, lo) | 32);
                if (b == 97) {
                    ci_name_match(raw, lo, "accept-encoding")
                } else if (b == 120) {
                    ci_name_match(raw, lo, "x-forwarded-for")
                } else {
                    None
                }
            }
            17 => {
                ci_name_match(raw, lo, "transfer-encoding")
            }
            _ => {
                None
            }
        }
    }

    /// Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
    /// !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
    // local
    fn tchar_p(b: i64) -> bool {
        if (b >= 97) {
            ((b <= 122) || ((b == 124) || (b == 126)))
        } else if (b >= 65) {
            ((b <= 90) || ((b == 94) || ((b == 95) || (b == 96))))
        } else if (b >= 48) {
            (b <= 57)
        } else {
            (
                (b == 45) ||
                (
                    (b == 46) ||
                    (
                        (b == 33) ||
                        (
                            (b == 35) ||
                            ((b == 36) || ((b == 37) || ((b == 38) || ((b == 39) || ((b == 42) || (b == 43))))))
                        )
                    )
                )
            )
        }
    }

    /// Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
    /// nearly every field-name byte, are tested inline before the full tchar-p class test.
    // local
    fn token_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let b = al_at(s, i);
            let f = (b | 32);
            if al_truthy(&((if ((f >= 97) && (f <= 122)) { true } else { (if (b == 45) { true } else { tchar_p(b) }) }))) {
                token_loop(s, al_wrap((i + 1)), n)
            } else {
                None
            }
        }
    }

    /// Returns t if s[lo..hi) is a non-empty RFC 9110 token.
    // local
    fn token_range_p(s: String, lo: i64, hi: i64) -> bool {
        (if (lo < hi) { token_loop(s, lo, hi) } else { None })
    }

    /// Validate unknown field names before normalizing; a known name already proves token syntax.
    // local
    fn parse_header_name(raw: String, lo: i64, hi: i64) -> Option<String> {
        let known = common_header_name(raw, lo, hi);
        if al_truthy(&(known)) {
            known
        } else if al_truthy(&(token_range_p(raw, lo, hi))) {
            ascii_lower((&raw[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */))
        } else {
            None
        }
    }

    /// Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL).
    // local
    fn atom_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else if al_truthy(&({
            let b = al_at(s, i);
            ((b <= 32) || (b == 127))
        })) {
            None
        } else {
            atom_loop(s, al_wrap((i + 1)), n)
        }
    }

    /// Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host.
    pub fn wire_atom_p(s: String) -> bool {
        (if stringp(s) { (if (s.len() > 0) { atom_loop(s, 0, s.len()) } else { None }) } else { None })
    }

    /// Returns t if every LF found in s at or after pos is directly preceded by CR.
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

    /// Returns t if every CR found in s[pos..n) is directly followed by LF.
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

    /// Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
    /// honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
    // local
    fn head_framing_ok_p(blk: String) -> bool {
        if (bytes_find_byte(blk, 0, 0) < 0) {
            (if al_truthy(&(cr_paired_loop(blk, 0, blk.len()))) { lf_paired_loop(blk, 0) } else { None })
        } else {
            None
        }
    }

    /// Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order.
    // local
    fn dup_chunks_loop(rev_extras: Vec<String>, acc: Vec<String>) -> Vec<String> {
        if rev_extras.is_none() {
            acc
        } else {
            dup_chunks_loop(tail(rev_extras), cons(", ", cons(head(rev_extras), acc)))
        }
    }

    /// Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
    /// a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
    // local
    fn merge_dups_loop(acc: HttpHeaders, dups: HashMap<String, Vec<String>>, keys: Vec<String>) -> HttpHeaders {
        if keys.is_none() {
            acc
        } else {
            let k = head(keys);
            let cur = acc.get(k);
            let first = (if stringp(cur) { cur } else { "" });
            let nv = if (k == "set-cookie") {
                cons(first, reverse(dups.get(k)))
            } else {
                bytes_concat(cons(first, dup_chunks_loop(dups.get(k), None)))
            };
            merge_dups_loop(map_put(acc, k, nv), dups, tail(keys))
        }
    }

    /// Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
    /// fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
    /// The first CR must be followed by LF within the range; token and value checks reject bare LF and
    /// obs-fold. The final field line ends at n because the caller has already found the head delimiter.
    // local
    fn parse_headers_loop(raw: String, pos: i64, n: i64, acc: HttpHeaders, dups: Option<HashMap<String, Vec<String>>>, reject_dup_host: bool) -> Option<HttpHeaders> {
        if (pos >= n) {
            if dups.is_none() {
                acc
            } else {
                merge_dups_loop(acc, dups, map_keys(dups))
            }
        } else {
            let cr = bytes_find_byte(raw, pos, 13);
            let eol = (if ((cr >= 0) && (cr < n)) { cr } else { n });
            let next_pos = al_wrap((eol + 2));
            if ((eol < n) && ((al_wrap((eol + 1)) >= n) || (!(al_at(raw, al_wrap((eol + 1))) == 10)))) {
                None
            } else if (eol == pos) {
                parse_headers_loop(raw, next_pos, n, acc, dups, reject_dup_host)
            } else {
                let colon = bytes_find_byte(raw, pos, 58);
                let k = (if ((colon > pos) && (colon < eol)) { parse_header_name(raw, pos, colon) } else { None });
                if (k.is_none() || (!(al_truthy(&(fast_no_ctl_p(raw, al_wrap((colon + 1)), eol)))))) {
                    None
                } else {
                    let vlo = fast_trim_left(raw, al_wrap((colon + 1)), eol);
                    let vhi = fast_trim_right(raw, vlo, eol);
                    let v = (if (vlo >= vhi) { "" } else { (if ((k == "connection") &&
                        (al_wrap((vhi - vlo)) == 10) &&
                        al_truthy(&(string_eq_at(raw, vlo, "keep-alive")))) { "keep-alive" } else { (if ((k == "connection") &&
                        (al_wrap((vhi - vlo)) == 5) &&
                        al_truthy(&(string_eq_at(raw, vlo, "close")))) { "close" } else { (&raw[vlo..vhi] /* approximate: byte-string sub, panics off a UTF-8 boundary */) }) }) });
                    if acc.get(k).is_none() {
                        parse_headers_loop(raw, next_pos, n, map_put(acc, k, v), dups, reject_dup_host)
                    } else if (al_truthy(&(reject_dup_host)) && (k == "host")) {
                        None
                    } else {
                        let extras = (if dups.is_none() { HashMap::new() } else { dups });
                        parse_headers_loop(raw, next_pos, n, acc, map_put(extras, k, cons(v, extras.get(k))), reject_dup_host)
                    }
                }
            }
        }
    }

    /// Returns a canonical static method string when raw[lo..hi) matches a common HTTP method.
    // local
    fn intern_method(raw: String, lo: i64, hi: i64) -> String {
        let n = al_wrap((hi - lo));
        if ((n == 3) && al_truthy(&(string_eq_at(raw, lo, "GET")))) {
            "GET"
        } else if ((n == 4) && al_truthy(&(string_eq_at(raw, lo, "POST")))) {
            "POST"
        } else if ((n == 4) && al_truthy(&(string_eq_at(raw, lo, "HEAD")))) {
            "HEAD"
        } else if ((n == 3) && al_truthy(&(string_eq_at(raw, lo, "PUT")))) {
            "PUT"
        } else if ((n == 6) && al_truthy(&(string_eq_at(raw, lo, "DELETE")))) {
            "DELETE"
        } else {
            (&raw[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity.
    pub fn http_intern_method(m: String) -> String {
        if (m == "GET") {
            "GET"
        } else if (m == "POST") {
            "POST"
        } else if (m == "HEAD") {
            "HEAD"
        } else if (m == "PUT") {
            "PUT"
        } else if (m == "DELETE") {
            "DELETE"
        } else {
            m
        }
    }

    /// Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes).
    pub fn http_no_ctl_p(s: String, lo: i64, hi: i64) -> bool {
        no_ctl_loop(s, lo, hi)
    }

    /// Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values).
    pub fn http_trim_left(s: String, lo: i64, hi: i64) -> i64 {
        trim_left_idx(s, lo, hi)
    }

    /// Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values).
    pub fn http_trim_right(s: String, lo: i64, hi: i64) -> i64 {
        trim_right_idx(s, lo, hi)
    }

    /// Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches).
    pub fn http_common_prefix_len(a: String, b: String, i: i64, n: i64) -> i64 {
        common_prefix_len(a, b, i, n)
    }

    /// Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0.
    // local
    fn intern_version(raw: String, lo: i64, hi: i64) -> String {
        let n = al_wrap((hi - lo));
        if ((n == 8) && al_truthy(&(string_eq_at(raw, lo, "HTTP/1.1")))) {
            "HTTP/1.1"
        } else if ((n == 8) && al_truthy(&(string_eq_at(raw, lo, "HTTP/1.0")))) {
            "HTTP/1.0"
        } else {
            (&raw[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit.
    // local
    fn http1_version_range_p(raw: String, lo: i64, hi: i64) -> bool {
        if (al_wrap((hi - lo)) == 8) {
            if al_truthy(&(string_eq_at(raw, lo, "HTTP/1."))) {
                {
                    let d = al_at(raw, al_wrap((lo + 7)));
                    ((d >= 48) && (d <= 57))
                }
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Validate the bounded request target while finding its first '?'. Return end when there is no query.
    // local
    fn request_query_offset(raw: String, pos: i64, end: i64) -> i64 {
        if (pos >= end) {
            end
        } else {
            let b = al_at(raw, pos);
            if ((b <= 32) || (b == 127)) {
                -1
            } else if (b == 63) {
                if al_truthy(&(atom_loop(raw, al_wrap((pos + 1)), end))) {
                    pos
                } else {
                    -1
                }
            } else {
                request_query_offset(raw, al_wrap((pos + 1)), end)
            }
        }
    }

    /// Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
    /// repeats the previous one on the connection shares its string and needs no record update.
    // local
    fn reuse_range(raw: String, lo: i64, hi: i64, old: String) -> String {
        if ((old.len() == al_wrap((hi - lo))) && al_truthy(&(string_eq_at(raw, lo, old)))) {
            old
        } else {
            (&raw[lo..hi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// The fixed-width HTTP version places the second space without scanning the target twice.
    /// Common methods prove their token by matching the literal; other methods still need validation.
    /// old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
    // local
    fn parse_request_line_range(raw: String, start: i64, n: i64, old_path: String, old_query: String) -> ReqLine {
        let known = (if al_truthy(&(string_eq_at(raw, start, "GET "))) { "GET" } else { (if al_truthy(&(string_eq_at(raw, start, "POST "))) { "POST" } else { (if al_truthy(&(string_eq_at(raw, start, "HEAD "))) { "HEAD" } else { (if al_truthy(&(string_eq_at(raw, start, "PUT "))) { "PUT" } else { None }) }) }) });
        let sp1 = (if known.is_none() { bytes_find_byte(raw, start, 32) } else { al_wrap((start + known.len())) });
        let tlo = al_wrap((sp1 + 1));
        let sp2 = al_wrap((n - 9));
        if (!((sp1 > start) &&
            (tlo < sp2) &&
            (al_at(raw, sp2) == 32) &&
            (al_truthy(&(known)) || al_truthy(&(token_range_p(raw, start, sp1)))) &&
            al_truthy(&(http1_version_range_p(raw, al_wrap((sp2 + 1)), n))))) {
            vec![sym("err"), "bad request line", "", "", ""]
        } else {
            let qidx = request_query_offset(raw, tlo, sp2);
            if (qidx < 0) {
                vec![sym("err"), "bad request line", "", "", ""]
            } else {
                vec![
                    sym("ok"),
                    (if known.is_none() { intern_method(raw, start, sp1) } else { known }),
                    reuse_range(raw, tlo, qidx, old_path),
                    (if (qidx == sp2) { "" } else { reuse_range(raw, al_wrap((qidx + 1)), sp2, old_query) }),
                    {
                        match al_at(raw, al_wrap((n - 1))) {
                            49 => {
                                "HTTP/1.1"
                            }
                            48 => {
                                "HTTP/1.0"
                            }
                            _ => {
                                (&raw[al_wrap((sp2 + 1))..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                            }
                        }
                    }
                ]
            }
        }
    }

    /// Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999.
    // local
    fn status_code_digits_p(s: String, lo: i64, hi: i64) -> bool {
        if (al_wrap((hi - lo)) == 3) {
            {
                let d0 = al_at(s, lo);
                let d1 = al_at(s, al_wrap((lo + 1)));
                let d2 = al_at(s, al_wrap((lo + 2)));
                ((d0 >= 49) && ((d0 <= 57) && ((d1 >= 48) && ((d1 <= 57) && ((d2 >= 48) && (d2 <= 57))))))
            }
        } else {
            None
        }
    }

    /// Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 "").
    pub fn parse_status_line(line: String) -> StatusLine {
        let n = line.len();
        let sp1 = bytes_find_byte(line, 0, 32);
        if ((sp1 <= 0) || (!(al_truthy(&(http1_version_range_p(line, 0, sp1)))))) {
            vec![sym("err"), "bad status line", 0, ""]
        } else {
            let sp2 = bytes_find_byte(line, al_wrap((sp1 + 1)), 32);
            let code_lo = al_wrap((sp1 + 1));
            let code_hi = (if (sp2 >= 0) { sp2 } else { n });
            let rlo = (if (sp2 >= 0) { al_wrap((sp2 + 1)) } else { n });
            if ((!(al_truthy(&(status_code_digits_p(line, code_lo, code_hi))))) ||
                (!(al_truthy(&(no_ctl_loop(line, rlo, n)))))) {
                vec![sym("err"), "invalid status code", 0, ""]
            } else {
                let code = al_wrap((al_wrap((al_wrap((al_at(line, code_lo) - 48)) * 100)) + al_wrap((al_wrap((al_wrap((al_at(line, al_wrap((code_lo + 1))) - 48)) * 10)) + al_wrap((al_at(line, al_wrap((code_lo + 2))) - 48))))));
                vec![
                    sym("ok"),
                    intern_version(line, 0, sp1),
                    code,
                    if (rlo < n) {
                        (&line[rlo..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    } else {
                        ""
                    }
                ]
            }
        }
    }

    /// Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower.
    // local
    fn header_has_token_ci_loop(val: String, pos: i64, n: i64, target_lower: String) -> bool {
        if (pos >= n) {
            None
        } else {
            let comma = bytes_find_byte(val, pos, 44);
            let seg_end = (if (comma >= 0) { comma } else { n });
            let lo = trim_left_idx(val, pos, seg_end);
            let hi = trim_right_idx(val, lo, seg_end);
            if al_truthy(&(eq_ci_slice_p(val, lo, hi, target_lower))) {
                true
            } else if (comma < 0) {
                None
            } else {
                header_has_token_ci_loop(val, al_wrap((comma + 1)), n, target_lower)
            }
        }
    }

    /// Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive).
    // local
    fn header_has_token_ci_p(val: String, target_lower: String) -> bool {
        header_has_token_ci_loop(val, 0, val.len(), target_lower)
    }

    /// Determines whether an HTTP connection should be kept alive given version and lowercased headers.
    // local
    fn should_keep_alive_p(version: String, headers: HttpHeaders) -> bool {
        let conn0 = headers.get("connection");
        let conn = (if stringp(conn0) { conn0 } else { "" });
        if (conn.is_none() || (conn.len() == 0)) {
            (!(version == "HTTP/1.0"))
        } else if ((conn == "keep-alive") || (conn == "Keep-Alive")) {
            true
        } else if ((conn == "close") || (conn == "Close")) {
            None
        } else if al_truthy(&(header_has_token_ci_p(conn, "close"))) {
            None
        } else if (version == "HTTP/1.0") {
            header_has_token_ci_p(conn, "keep-alive")
        } else {
            true
        }
    }

    /// Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
    /// duplicate Host lines are rejected separately.
    // local
    fn host_name_byte_p(b: i64) -> bool {
        if (b >= 97) {
            ((b <= 122) || (b == 126))
        } else if (b >= 65) {
            ((b <= 90) || (b == 95))
        } else if (b >= 48) {
            ((b <= 57) || ((b == 59) || (b == 61)))
        } else {
            ((b == 45) || ((b == 46) || ((b == 33) || ((b == 36) || ((b >= 38) && (b <= 44))))))
        }
    }

    /// Validates a URI registered name in place, including well-formed percent escapes.
    // local
    fn host_name_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            let b = al_at(s, i);
            if al_truthy(&(host_name_byte_p(b))) {
                host_name_loop(s, al_wrap((i + 1)), n)
            } else if (b == 37) {
                if (al_wrap((i + 2)) < n) {
                    if (hex_digit_val(al_at(s, al_wrap((i + 1)))) >= 0) {
                        if (hex_digit_val(al_at(s, al_wrap((i + 2)))) >= 0) {
                            host_name_loop(s, al_wrap((i + 3)), n)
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
    }

    /// Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar.
    // local
    fn host_port_loop(s: String, i: i64, n: i64) -> bool {
        if (i >= n) {
            true
        } else {
            {
                let b = al_at(s, i);
                if (b >= 48) {
                    (if (b <= 57) { host_port_loop(s, al_wrap((i + 1)), n) } else { None })
                } else {
                    None
                }
            }
        }
    }

    /// Checks the nonempty address suffix of an IPvFuture literal.
    // local
    fn host_future_address_loop(s: String, i: i64, end: i64) -> bool {
        if (i >= end) {
            true
        } else {
            {
                let b = al_at(s, i);
                if al_truthy(&(al_or(host_name_byte_p(b), || (b == 58)))) {
                    host_future_address_loop(s, al_wrap((i + 1)), end)
                } else {
                    None
                }
            }
        }
    }

    /// Checks the hex version before the separating dot in a bracketed IPvFuture literal.
    // local
    fn host_future_version_loop(s: String, i: i64, end: i64) -> bool {
        if (i < end) {
            {
                let b = al_at(s, i);
                if (hex_digit_val(b) >= 0) {
                    host_future_version_loop(s, al_wrap((i + 1)), end)
                } else if (b == 46) {
                    if (i > 2) {
                        if (al_wrap((i + 1)) < end) {
                            host_future_address_loop(s, al_wrap((i + 1)), end)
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
        } else {
            None
        }
    }

    /// Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals.
    // local
    fn host_ip_literal_p(s: String, end: i64) -> bool {
        let first = al_at(s, 1);
        if ((first == 86) || (first == 118)) {
            host_future_version_loop(s, 2, end)
        } else {
            let literal = (&s[0..al_wrap((end + 1))] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
            if (bytes_find_byte(literal, 1, 58) >= 0) {
                tls::acr_tls_hostname_match(literal, vec![literal], "", true)
            } else {
                None
            }
        }
    }

    /// Detects an explicit target authority, for which an empty Host field is not valid.
    // local
    fn target_authority_p(method: String, path: String) -> bool {
        if (method == "CONNECT") {
            true
        } else {
            if (!(al_truthy(&(starts_with_p(path, "/"))))) {
                {
                    let colon = bytes_find_byte(path, 0, 58);
                    let first = al_wrap((colon + 3));
                    if (colon > 0) {
                        if al_truthy(&(string_eq_at(path, colon, "://"))) {
                            ((first < path.len()) && (!(al_at(path, first) == 47)))
                        } else {
                            None
                        }
                    } else {
                        None
                    }
                }
            } else {
                None
            }
        }
    }

    /// t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
    /// connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
    /// them alone, so a client repeating its Host is not validated again on every request.
    // local
    fn host_repeats_p(pr: Option<HttpParseReq>, headers: HttpHeaders) -> bool {
        if pr.is_none() {
            None
        } else {
            let h = headers.get("host");
            let ph = pr.get(sym(":headers")).get("host");
            (stringp(h) && (stringp(ph) && ((h.len() > 0) && (h == ph))))
        }
    }

    /// Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
    /// may carry an explicitly empty value. The header parser has already removed outer OWS.
    // local
    fn request_host_ok_p(version: String, method: String, path: String, headers: HttpHeaders) -> bool {
        let host = headers.get("host");
        if (!stringp(host)) {
            if host.is_none() {
                (version == "HTTP/1.0")
            } else {
                None
            }
        } else {
            let n = host.len();
            if (n == 0) {
                (!(al_truthy(&(target_authority_p(method, path)))))
            } else if (al_at(host, 0) == 91) {
                let end = bytes_find_byte(host, 1, 93);
                let after = al_wrap((end + 1));
                if (end > 1) {
                    if al_truthy(&(host_ip_literal_p(host, end))) {
                        if (after == n) {
                            true
                        } else {
                            (if (al_at(host, after) == 58) { host_port_loop(host, al_wrap((after + 1)), n) } else { None })
                        }
                    } else {
                        None
                    }
                } else {
                    None
                }
            } else {
                let colon = bytes_find_byte(host, 0, 58);
                let end = (if (colon < 0) { n } else { colon });
                if (end > 0) {
                    if al_truthy(&(host_name_loop(host, 0, end))) {
                        (if (end == n) { true } else { host_port_loop(host, al_wrap((end + 1)), n) })
                    } else {
                        None
                    }
                } else {
                    None
                }
            }
        }
    }

    /// Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n".
    // local
    // !caps: !io
    fn read_header_range_gather(fd: i64, parts: Vec<String>, pending: i64, tail_2: String, max_bytes: i64, timeout_ms: i64) -> (Symbol, String, i64, i64) {
        if (pending >= al_wrap((max_bytes + 4))) {
            vec![sym("too-large"), "header too large", 0, 0]
        } else {
            let rem = al_wrap((al_wrap((max_bytes + 4)) - pending));
            let want = (if (rem < 4096) { rem } else { 4096 });
            let chunk = net::acr_tcp_read_opt(fd, want, timeout_ms);
            if chunk.is_none() {
                vec![sym("timeout"), "header read timeout", 0, 0]
            } else if (chunk.len() == 0) {
                if (pending == 0) {
                    vec![sym("eof"), "clean eof", 0, 0]
                } else {
                    vec![sym("eof-partial"), "unexpected eof in headers", 0, 0]
                }
            } else {
                let probe = (if (tail_2.len() == 0) { chunk } else { concat(tail_2, chunk) });
                let k = string_find(probe, "\r\n\r\n", 0);
                let next_parts = cons(chunk, parts);
                let next_pending = al_wrap((pending + chunk.len()));
                if (k >= 0) {
                    let idx = al_wrap((al_wrap((pending - tail_2.len())) + k));
                    if (idx > max_bytes) {
                        vec![sym("too-large"), "header too large", 0, 0]
                    } else {
                        vec![sym("ok"), dl_join(next_parts), idx, 0]
                    }
                } else {
                    read_header_range_gather(fd, next_parts, next_pending, tls_tail(probe, 3), max_bytes, timeout_ms)
                }
            }
        }
    }

    /// Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
    /// linearly via chunk lists and join once when "\r\n\r\n" arrives.
    // local
    // !caps: !io
    fn read_header_range(fd: i64, buf: String, start: i64, max_bytes: i64, timeout_ms: i64, scan_from: i64) -> (Symbol, String, i64, i64) {
        let blen = buf.len();
        let pending = al_wrap((blen - start));
        let idx = (if (pending == 0) { -1 } else { string_find(buf, "\r\n\r\n", scan_from) });
        if (idx >= 0) {
            if (al_wrap((idx - start)) > max_bytes) {
                vec![sym("too-large"), "header too large", 0, 0]
            } else {
                vec![sym("ok"), buf, idx, start]
            }
        } else if (pending >= al_wrap((max_bytes + 4))) {
            vec![sym("too-large"), "header too large", 0, 0]
        } else if (pending == 0) {
            read_header_range_gather(fd, None, 0, "", max_bytes, timeout_ms)
        } else {
            let head_2 = if (start == 0) {
                buf
            } else {
                (&buf[start..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            };
            read_header_range_gather(fd, vec![head_2], pending, tls_tail(head_2, 3), max_bytes, timeout_ms)
        }
    }

    /// Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible.
    // local
    fn after_header(buf: String, idx: i64) -> String {
        let start = al_wrap((idx + 4));
        let n = buf.len();
        if (start == n) {
            ""
        } else {
            (&buf[start..n] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
        }
    }

    /// Materializes both parts for consumers that need an independent header string.
    // !caps: !io
    pub fn read_header_block(fd: i64, buf: String, max_bytes: i64, timeout_ms: i64, scan_from: i64) -> RdRes {
        let hr = read_header_range(fd, buf, 0, max_bytes, timeout_ms, scan_from);
        if al_eq(al_at(hr, 0), sym("ok")) {
            vec![
                sym("ok"),
                (&(al_at(hr, 1))[0..al_at(hr, 2)] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                after_header(al_at(hr, 1), al_at(hr, 2))
            ]
        } else {
            vec![al_at(hr, 0), al_at(hr, 1), ""]
        }
    }

    /// Reads remaining bytes into reversed chunk list until exactly want bytes are collected.
    // local
    // !caps: !io
    fn read_exact_loop(fd: i64, want: i64, got: i64, timeout_ms: i64, chunks: Vec<String>) -> RdRes {
        if (got >= want) {
            vec![sym("ok"), bytes_concat(reverse(chunks)), ""]
        } else {
            let rem = al_wrap((want - got));
            let ask = (if (rem < 16384) { rem } else { 16384 });
            let chunk = net::acr_tcp_read_opt(fd, ask, timeout_ms);
            if (chunk.is_none() || (chunk.len() == 0)) {
                vec![sym("err"), "unexpected eof or timeout reading body", ""]
            } else {
                read_exact_loop(fd, want, al_wrap((got + chunk.len())), timeout_ms, cons(chunk, chunks))
            }
        }
    }

    /// Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail "").
    // local
    // !caps: !io
    fn read_exact_body(fd: i64, buf: String, want: i64, timeout_ms: i64) -> RdRes {
        let blen = buf.len();
        if (want <= 0) {
            vec![sym("ok"), "", buf]
        } else if (blen >= want) {
            vec![
                sym("ok"),
                (&buf[0..want] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&buf[want..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            ]
        } else if (blen == 0) {
            read_exact_loop(fd, want, 0, timeout_ms, None)
        } else {
            read_exact_loop(fd, want, blen, timeout_ms, vec![buf])
        }
    }

    /// Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n".
    // local
    // !caps: !io
    fn read_line_crlf_gather(fd: i64, parts: Vec<String>, total: i64, tail_2: String, max_line: i64, timeout_ms: i64) -> RdRes {
        if (total >= al_wrap((max_line + 2))) {
            vec![sym("err"), "line too long", ""]
        } else {
            let rem = al_wrap((al_wrap((max_line + 2)) - total));
            let want = (if (rem < 1024) { rem } else { 1024 });
            let chunk = net::acr_tcp_read_opt(fd, want, timeout_ms);
            if (chunk.is_none() || (chunk.len() == 0)) {
                vec![sym("err"), "unexpected eof or timeout reading line", ""]
            } else {
                let probe = (if (tail_2.len() == 0) { chunk } else { concat(tail_2, chunk) });
                let k = string_find(probe, "\r\n", 0);
                let next_parts = cons(chunk, parts);
                let next_total = al_wrap((total + chunk.len()));
                if (k >= 0) {
                    let idx = al_wrap((al_wrap((total - tail_2.len())) + k));
                    if (idx > max_line) {
                        vec![sym("err"), "line too long", ""]
                    } else {
                        let joined = dl_join(next_parts);
                        vec![
                            sym("ok"),
                            (&joined[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                            (&joined[al_wrap((idx + 2))..joined.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                        ]
                    }
                } else {
                    read_line_crlf_gather(fd, next_parts, next_total, tls_tail(probe, 1), max_line, timeout_ms)
                }
            }
        }
    }

    /// Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail "").
    // local
    // !caps: !io
    fn read_line_crlf(fd: i64, buf: String, max_line: i64, timeout_ms: i64, scan_from: i64) -> RdRes {
        let idx = string_find(buf, "\r\n", scan_from);
        if (idx >= 0) {
            if (idx > max_line) {
                vec![sym("err"), "line too long", ""]
            } else {
                vec![
                    sym("ok"),
                    (&buf[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                    (&buf[al_wrap((idx + 2))..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                ]
            }
        } else {
            let blen = buf.len();
            if (blen >= al_wrap((max_line + 2))) {
                vec![sym("err"), "line too long", ""]
            } else if (blen == 0) {
                read_line_crlf_gather(fd, None, 0, "", max_line, timeout_ms)
            } else {
                read_line_crlf_gather(fd, vec![buf], blen, tls_tail(buf, 1), max_line, timeout_ms)
            }
        }
    }

    /// Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
    /// no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
    // local
    fn trailer_line_ok_p(line: String) -> bool {
        let n = line.len();
        let colon = bytes_find_byte(line, 0, 58);
        if (colon > 0) {
            if al_truthy(&(token_range_p(line, 0, colon))) {
                if al_truthy(&(no_ctl_loop(line, al_wrap((colon + 1)), n))) {
                    (
                        (!(al_truthy(&(eq_ci_slice_p(line, 0, colon, "content-length"))))) &&
                        (
                            (!(al_truthy(&(eq_ci_slice_p(line, 0, colon, "transfer-encoding"))))) &&
                            (!(al_truthy(&(eq_ci_slice_p(line, 0, colon, "host")))))
                        )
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

    /// Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
    /// Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
    // local
    // !caps: !io
    fn consume_trailers(fd: i64, buf: String, timeout_ms: i64, max_lines: i64) -> RdRes {
        if (max_lines <= 0) {
            vec![sym("err"), "too many trailer lines", ""]
        } else {
            let lr = read_line_crlf(fd, buf, 8192, timeout_ms, 0);
            if (!(al_eq(al_at(lr, 0), sym("ok")))) {
                lr
            } else {
                let line = al_at(lr, 1);
                let rest = al_at(lr, 2);
                if (line.len() == 0) {
                    vec![sym("ok"), "", rest]
                } else if (!al_truthy(&(trailer_line_ok_p(line)))) {
                    vec![sym("err"), "invalid trailer line", ""]
                } else {
                    consume_trailers(fd, rest, timeout_ms, al_wrap((max_lines - 1)))
                }
            }
        }
    }

    /// Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes.
    // local
    fn chunk_budget_init() -> i64 {
        68719542272
    }

    /// Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
    /// cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
    // local
    // !caps: !io
    fn read_chunked_bounded(fd: i64, buf: String, pos: i64, max_body: i64, timeout_ms: i64, total: i64, budget: i64, parts: Vec<String>) -> RdRes {
        let blen = buf.len();
        let eol = string_find(buf, "\r\n", pos);
        if (eol < 0) {
            let lr = read_line_crlf(fd, if (pos == 0) {
                buf
            } else {
                (&buf[pos..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }, 1024, timeout_ms, 0);
            if (!(al_eq(al_at(lr, 0), sym("ok")))) {
                lr
            } else {
                read_chunked_bounded(fd, concat(al_at(lr, 1), "\r\n", al_at(lr, 2)), 0, max_body, timeout_ms, total, budget, parts)
            }
        } else if (al_wrap((eol - pos)) > 1024) {
            vec![sym("err"), "line too long", ""]
        } else {
            let pos1 = al_wrap((eol + 2));
            let chunks_left = (budget >> 20);
            let ext_left = (budget & 1048575);
            let (sz, elen): (i64, i64) = parse_hex_int_ext_range(buf, pos, eol);
            if (sz < 0) {
                vec![sym("err"), "invalid chunk size", ""]
            } else if (elen > ext_left) {
                vec![sym("err"), "chunk extensions too large", ""]
            } else if (sz == 0) {
                let tr = consume_trailers(fd, if (pos1 == blen) {
                    ""
                } else {
                    (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }, timeout_ms, 64);
                if (!(al_eq(al_at(tr, 0), sym("ok")))) {
                    tr
                } else {
                    vec![sym("ok"), bytes_concat(reverse(parts)), al_at(tr, 2)]
                }
            } else if (chunks_left <= 0) {
                vec![sym("err"), "too many chunks", ""]
            } else if (sz > al_wrap((1152921504606846973 - total))) {
                vec![sym("err"), "chunk size overflow", ""]
            } else if (sz > al_wrap((max_body - total))) {
                vec![sym("body-too-large"), "chunked body too large", ""]
            } else if ((al_wrap((blen - pos1)) >= 2) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))) {
                let dend = al_wrap((pos1 + sz));
                if ((al_at(buf, dend) == 13) && (al_at(buf, al_wrap((dend + 1))) == 10)) {
                    read_chunked_bounded(fd, buf, al_wrap((dend + 2)), max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons((&buf[pos1..dend] /* approximate: byte-string sub, panics off a UTF-8 boundary */), parts))
                } else {
                    vec![sym("err"), "missing chunk CRLF", ""]
                }
            } else {
                let br = read_exact_body(fd, if (pos1 == blen) {
                    ""
                } else {
                    (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }, al_wrap((sz + 2)), timeout_ms);
                if (!(al_eq(al_at(br, 0), sym("ok")))) {
                    br
                } else {
                    let chunk_wire = al_at(br, 1);
                    if (!(al_truthy(&(string_eq_at(chunk_wire, sz, "\r\n"))))) {
                        vec![sym("err"), "missing chunk CRLF", ""]
                    } else {
                        read_chunked_bounded(fd, al_at(br, 2), 0, max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons((&chunk_wire[0..sz] /* approximate: byte-string sub, panics off a UTF-8 boundary */), parts))
                    }
                }
            }
        }
    }

    /// Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
    /// #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
    // local
    // !caps: !io
    fn read_chunked_loop(fd: i64, buf: String, max_body: i64, timeout_ms: i64, total: i64, parts: Vec<String>) -> RdRes {
        read_chunked_bounded(fd, buf, 0, max_body, timeout_ms, total, chunk_budget_init(), parts)
    }

    /// Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively.
    // !caps: !io
    pub fn read_until_eof_loop(fd: i64, max_body: i64, timeout_ms: i64, total: i64, chunks: Vec<String>) -> RdRes {
        if (total > max_body) {
            vec![sym("err"), "body too large", ""]
        } else {
            let rem = al_wrap((max_body - total));
            let ask = (if (rem < 16383) { al_wrap((rem + 1)) } else { 16384 });
            let chunk = net::acr_tcp_read_opt(fd, ask, timeout_ms);
            if chunk.is_none() {
                vec![sym("err"), "timeout reading body", ""]
            } else if (chunk.len() == 0) {
                vec![sym("ok"), bytes_concat(reverse(chunks)), ""]
            } else if (chunk.len() > rem) {
                vec![sym("err"), "body too large", ""]
            } else {
                read_until_eof_loop(fd, max_body, timeout_ms, al_wrap((total + chunk.len())), cons(chunk, chunks))
            }
        }
    }

    /// Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes.
    // local
    fn tls_header_split(conn: tls::Tlsconnection, buf: String, idx: i64, max_bytes: i64) -> TlsHdrRes {
        if (idx > max_bytes) {
            acr_http_parse::TlsHdrRes::TlsHdrErr(conn, sym("too-large"), "header too large")
        } else {
            let after = al_wrap((idx + 4));
            let blen = buf.len();
            acr_http_parse::TlsHdrRes::TlsHdrOk(
                conn,
                (&buf[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                if (after == blen) {
                    ""
                } else {
                    (&buf[after..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            )
        }
    }

    /// Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes.
    // !caps: !io
    pub fn tls_read_header_block(conn: tls::Tlsconnection, buf: String, max_bytes: i64, timeout_ms: i64, scan_from: i64) -> TlsHdrRes {
        let blen = buf.len();
        let idx = (if (blen == 0) { -1 } else { string_find(buf, "\r\n\r\n", scan_from) });
        if (idx >= 0) {
            tls_header_split(conn, buf, idx, max_bytes)
        } else if (blen >= al_wrap((max_bytes + 4))) {
            acr_http_parse::TlsHdrRes::TlsHdrErr(conn, sym("too-large"), "header too large")
        } else {
            let g = tls_gather_delim(
                conn,
                (if (blen == 0) { None } else { vec![buf] }),
                blen,
                tls_tail(buf, 3),
                "\r\n\r\n",
                al_wrap((max_bytes + 4)),
                timeout_ms
            );
            let tag = al_at(g, 0);
            let c1 = al_at(g, 1);
            if al_eq(tag, sym("ok")) {
                tls_header_split(c1, al_at(g, 2), al_at(g, 3), max_bytes)
            } else if al_eq(tag, sym("cap")) {
                acr_http_parse::TlsHdrRes::TlsHdrErr(c1, sym("too-large"), "header too large")
            } else if al_eq(tag, sym("timeout")) {
                acr_http_parse::TlsHdrRes::TlsHdrErr(c1, sym("timeout"), "header read timeout")
            } else if (al_at(g, 3) == 0) {
                acr_http_parse::TlsHdrRes::TlsHdrErr(c1, sym("eof"), "clean eof")
            } else {
                acr_http_parse::TlsHdrRes::TlsHdrErr(c1, sym("eof-partial"), "unexpected eof in headers")
            }
        }
    }

    /// Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected.
    // local
    // !caps: !io
    fn tls_read_exact_loop(conn: tls::Tlsconnection, want: i64, got: i64, timeout_ms: i64, chunks: Vec<String>) -> TlsBufRes {
        if (got >= want) {
            let joined = bytes_concat(reverse(chunks));
            let jlen = joined.len();
            acr_http_parse::TlsBufRes::TlsBufOk(
                conn,
                (&joined[0..want] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                if (jlen == want) {
                    ""
                } else {
                    (&joined[want..jlen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }
            )
        } else {
            let rd = tls_read_chunk(conn, timeout_ms);
            if rd.is_none() {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "unexpected eof or timeout reading body")
            } else if (tail(rd).len() == 0) {
                acr_http_parse::TlsBufRes::TlsBufErr(head(rd), "unexpected eof reading body")
            } else {
                tls_read_exact_loop(head(rd), want, al_wrap((got + tail(rd).len())), timeout_ms, cons(tail(rd), chunks))
            }
        }
    }

    /// Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes.
    // !caps: !io
    pub fn tls_read_exact_body(conn: tls::Tlsconnection, buf: String, want: i64, timeout_ms: i64) -> TlsBufRes {
        let blen = buf.len();
        if (want <= 0) {
            acr_http_parse::TlsBufRes::TlsBufOk(conn, "", buf)
        } else if (blen >= want) {
            acr_http_parse::TlsBufRes::TlsBufOk(
                conn,
                (&buf[0..want] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&buf[want..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        } else if (blen == 0) {
            tls_read_exact_loop(conn, want, 0, timeout_ms, None)
        } else {
            tls_read_exact_loop(conn, want, blen, timeout_ms, vec![buf])
        }
    }

    /// Splits buf at the CRLF offset idx, refusing a line longer than max-line.
    // local
    fn tls_line_split(conn: tls::Tlsconnection, buf: String, idx: i64, max_line: i64) -> TlsBufRes {
        if (idx > max_line) {
            acr_http_parse::TlsBufRes::TlsBufErr(conn, "line too long")
        } else {
            acr_http_parse::TlsBufRes::TlsBufOk(
                conn,
                (&buf[0..idx] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&buf[al_wrap((idx + 2))..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            )
        }
    }

    /// Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes.
    // local
    // !caps: !io
    fn tls_read_line_crlf(conn: tls::Tlsconnection, buf: String, max_line: i64, timeout_ms: i64, scan_from: i64) -> TlsBufRes {
        let idx = string_find(buf, "\r\n", scan_from);
        let blen = buf.len();
        if (idx >= 0) {
            tls_line_split(conn, buf, idx, max_line)
        } else if (blen >= al_wrap((max_line + 2))) {
            acr_http_parse::TlsBufRes::TlsBufErr(conn, "line too long")
        } else {
            let g = tls_gather_delim(
                conn,
                (if (blen == 0) { None } else { vec![buf] }),
                blen,
                tls_tail(buf, 1),
                "\r\n",
                al_wrap((max_line + 2)),
                timeout_ms
            );
            let tag = al_at(g, 0);
            let c1 = al_at(g, 1);
            if al_eq(tag, sym("ok")) {
                tls_line_split(c1, al_at(g, 2), al_at(g, 3), max_line)
            } else if al_eq(tag, sym("cap")) {
                acr_http_parse::TlsBufRes::TlsBufErr(c1, "line too long")
            } else if al_eq(tag, sym("timeout")) {
                acr_http_parse::TlsBufRes::TlsBufErr(c1, "unexpected eof or timeout reading line")
            } else {
                acr_http_parse::TlsBufRes::TlsBufErr(c1, "unexpected eof reading line")
            }
        }
    }

    /// Consumes trailing chunked headers over TLS until an empty CRLF line.
    // local
    // !caps: !io
    fn tls_consume_trailers(conn: tls::Tlsconnection, buf: String, timeout_ms: i64, max_lines: i64) -> TlsBufRes {
        if (max_lines <= 0) {
            acr_http_parse::TlsBufRes::TlsBufErr(conn, "too many trailer lines")
        } else {
            match tls_read_line_crlf(conn, buf, 8192, timeout_ms, 0) {
                acr_http_parse::TlsBufRes::TlsBufErr(c1, msg) => {
                    acr_http_parse::TlsBufRes::TlsBufErr(c1, msg)
                }
                acr_http_parse::TlsBufRes::TlsBufTooLarge(c1, msg) => {
                    acr_http_parse::TlsBufRes::TlsBufTooLarge(c1, msg)
                }
                acr_http_parse::TlsBufRes::TlsBufOk(c1, line, rest) => {
                    if (line.len() == 0) {
                        acr_http_parse::TlsBufRes::TlsBufOk(c1, "", rest)
                    } else if (!al_truthy(&(trailer_line_ok_p(line)))) {
                        acr_http_parse::TlsBufRes::TlsBufErr(c1, "invalid trailer line")
                    } else {
                        tls_consume_trailers(c1, rest, timeout_ms, al_wrap((max_lines - 1)))
                    }
                }
            }
        }
    }

    /// Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
    /// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
    // local
    // !caps: !io
    fn tls_read_chunked_bounded(conn: tls::Tlsconnection, buf: String, pos: i64, max_body: i64, timeout_ms: i64, total: i64, budget: i64, parts: Vec<String>) -> TlsBufRes {
        let blen = buf.len();
        let eol = string_find(buf, "\r\n", pos);
        if (eol < 0) {
            match tls_read_line_crlf(conn, if (pos == 0) {
        buf
    } else {
        (&buf[pos..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }, 1024, timeout_ms, 0) {
                acr_http_parse::TlsBufRes::TlsBufErr(c1, msg) => {
                    acr_http_parse::TlsBufRes::TlsBufErr(c1, msg)
                }
                acr_http_parse::TlsBufRes::TlsBufTooLarge(c1, msg) => {
                    acr_http_parse::TlsBufRes::TlsBufTooLarge(c1, msg)
                }
                acr_http_parse::TlsBufRes::TlsBufOk(c1, sz_line, buf1) => {
                    tls_read_chunked_bounded(c1, concat(sz_line, "\r\n", buf1), 0, max_body, timeout_ms, total, budget, parts)
                }
            }
        } else if (al_wrap((eol - pos)) > 1024) {
            acr_http_parse::TlsBufRes::TlsBufErr(conn, "line too long")
        } else {
            let pos1 = al_wrap((eol + 2));
            let chunks_left = (budget >> 20);
            let ext_left = (budget & 1048575);
            let (sz, elen): (i64, i64) = parse_hex_int_ext_range(buf, pos, eol);
            if (sz < 0) {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "invalid chunk size")
            } else if (elen > ext_left) {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "chunk extensions too large")
            } else if (sz == 0) {
                match tls_consume_trailers(conn, if (pos1 == blen) {
        ""
    } else {
        (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }, timeout_ms, 64) {
                    acr_http_parse::TlsBufRes::TlsBufErr(c2, msg) => {
                        acr_http_parse::TlsBufRes::TlsBufErr(c2, msg)
                    }
                    acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg) => {
                        acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg)
                    }
                    acr_http_parse::TlsBufRes::TlsBufOk(c2, _, rest) => {
                        acr_http_parse::TlsBufRes::TlsBufOk(c2, bytes_concat(reverse(parts)), rest)
                    }
                }
            } else if (chunks_left <= 0) {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "too many chunks")
            } else if (sz > al_wrap((1152921504606846973 - total))) {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "chunk size overflow")
            } else if (sz > al_wrap((max_body - total))) {
                acr_http_parse::TlsBufRes::TlsBufTooLarge(conn, "chunked body too large")
            } else if ((al_wrap((blen - pos1)) >= 2) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))) {
                let dend = al_wrap((pos1 + sz));
                if ((al_at(buf, dend) == 13) && (al_at(buf, al_wrap((dend + 1))) == 10)) {
                    tls_read_chunked_bounded(conn, buf, al_wrap((dend + 2)), max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons((&buf[pos1..dend] /* approximate: byte-string sub, panics off a UTF-8 boundary */), parts))
                } else {
                    acr_http_parse::TlsBufRes::TlsBufErr(conn, "missing chunk CRLF")
                }
            } else {
                match tls_read_exact_body(conn, if (pos1 == blen) {
        ""
    } else {
        (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
    }, al_wrap((sz + 2)), timeout_ms) {
                    acr_http_parse::TlsBufRes::TlsBufErr(c2, msg) => {
                        acr_http_parse::TlsBufRes::TlsBufErr(c2, msg)
                    }
                    acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg) => {
                        acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg)
                    }
                    acr_http_parse::TlsBufRes::TlsBufOk(c2, chunk_wire, buf2) => {
                        if (!(al_truthy(&(string_eq_at(chunk_wire, sz, "\r\n"))))) {
                            acr_http_parse::TlsBufRes::TlsBufErr(c2, "missing chunk CRLF")
                        } else {
                            tls_read_chunked_bounded(c2, buf2, 0, max_body, timeout_ms, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons((&chunk_wire[0..sz] /* approximate: byte-string sub, panics off a UTF-8 boundary */), parts))
                        }
                    }
                }
            }
        }
    }

    /// Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
    /// Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
    // !caps: !io
    pub fn tls_read_chunked_loop(conn: tls::Tlsconnection, buf: String, max_body: i64, timeout_ms: i64, total: i64, parts: Vec<String>) -> TlsBufRes {
        tls_read_chunked_bounded(conn, buf, 0, max_body, timeout_ms, total, chunk_budget_init(), parts)
    }

    /// Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively.
    // !caps: !io
    pub fn tls_read_until_eof_loop(conn: tls::Tlsconnection, max_body: i64, timeout_ms: i64, total: i64, chunks: Vec<String>) -> TlsBufRes {
        if (total > max_body) {
            acr_http_parse::TlsBufRes::TlsBufTooLarge(conn, "body too large")
        } else {
            let rd = tls_read_chunk(conn, timeout_ms);
            if rd.is_none() {
                acr_http_parse::TlsBufRes::TlsBufErr(conn, "timeout reading body")
            } else if (tail(rd).len() == 0) {
                acr_http_parse::TlsBufRes::TlsBufOk(head(rd), bytes_concat(reverse(chunks)), "")
            } else {
                let c1 = head(rd);
                let d1 = tail(rd);
                if (d1.len() > al_wrap((max_body - total))) {
                    acr_http_parse::TlsBufRes::TlsBufTooLarge(c1, "body too large")
                } else {
                    tls_read_until_eof_loop(c1, max_body, timeout_ms, al_wrap((total + d1.len())), cons(d1, chunks))
                }
            }
        }
    }

    /// A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read.
    #[derive(Debug, Clone, PartialEq)]
    pub enum DlSrc {
        DlFd(i64),
        DlTls(tls::Tlsconnection),
    }

    /// -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
    /// 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
    pub struct DlRes {
        pub tag: Symbol,
        pub data: String,
        pub rest: String,
        pub src: DlSrc,
    }

    pub fn make_dlres(tag: Symbol, data: String, rest: String, src: DlSrc) -> DlRes {
        DlRes { tag, data, rest, src }
    }

    /// Milliseconds left before the monotonic deadline dl-ns (0 once it passed).
    // !caps: !io
    pub fn dl_left_ms(dl_ns: i64) -> i64 {
        let rem = al_wrap((dl_ns - net::acr_monotonic_ns()));
        if (rem <= 0) {
            0
        } else {
            al_wrap(al_div(al_wrap((rem + 999999)), 1000000))
        }
    }

    /// Plain socket reads may resume after a one-second slice, but early failures are terminal.
    // local
    // !caps: !io
    fn dl_read_fd(s: DlSrc, fd: i64, want: i64, dl: i64) -> (Symbol, DlSrc, String) {
        let left = dl_left_ms(dl);
        let w = (if (left > 1000) { 1000 } else { left });
        let slack = (if (w < 40) { al_wrap(al_div(al_wrap((w + 1)), 2)) } else { 20 });
        let t0 = net::acr_monotonic_ns();
        let r = (if (left <= 0) { None } else { net::acr_tcp_read_opt(fd, want, w) });
        if (!r.is_none()) {
            vec![sym("ok"), s, r]
        } else if (left <= 0) {
            vec![sym("timeout"), s, ""]
        } else if (al_wrap((net::acr_monotonic_ns() - t0)) < al_wrap((al_wrap((w - slack)) * 1000000))) {
            vec![sym("err"), s, ""]
        } else if (dl_left_ms(dl) <= 0) {
            vec![sym("timeout"), s, ""]
        } else {
            dl_read_fd(s, fd, want, dl)
        }
    }

    /// A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once.
    // local
    // !caps: !io
    fn dl_read(s: DlSrc, want: i64, dl: i64) -> (Symbol, DlSrc, String) {
        match s {
            acr_http_parse::DlSrc::DlFd(fd) => {
                dl_read_fd(s, fd, want, dl)
            }
            acr_http_parse::DlSrc::DlTls(c) => {
                let r = tls_read_chunk_dl(c, dl);
                vec![al_at(r, 0), acr_http_parse::DlSrc::DlTls(al_at(r, 1)), al_at(r, 2)]
            }
        }
    }

    /// DlRes for a failed dl-read: 'timeout, or err-tag for any other failure.
    // local
    fn dl_fail(rd: (Symbol, DlSrc, String), err_tag: Symbol) -> DlRes {
        make_dlres(
            (if al_eq(al_at(rd, 0), sym("timeout")) { sym("timeout") } else { err_tag }),
            "read failed",
            "",
            al_at(rd, 1)
        )
    }

    /// Joined reversed pieces.
    // local
    fn dl_join(parts: Vec<String>) -> String {
        if tail(parts).is_none() {
            if parts.is_none() {
                ""
            } else {
                head(parts)
            }
        } else {
            bytes_concat(reverse(parts))
        }
    }

    /// Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
    /// 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
    // !caps: !io
    pub fn read_header_range_dl(s: DlSrc, buf: String, delim: String, cap: i64, dl: i64) -> DlRes {
        let k = string_find(buf, delim, 0);
        if (k > cap) {
            make_dlres(sym("too-large"), "head too large", "", s)
        } else if (k >= 0) {
            make_dlres(
                sym("ok"),
                (&buf[0..k] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&buf[al_wrap((k + delim.len()))..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                s
            )
        } else if (buf.len() >= al_wrap((cap + delim.len()))) {
            make_dlres(sym("too-large"), "head too large", "", s)
        } else {
            delim_dl_loop(s, (if (buf == "") { None } else { vec![buf] }), buf.len(), tls_tail(buf, al_wrap((delim.len() - 1))), delim, cap, dl)
        }
    }

    /// Gather loop of read-header-range-dl: searches only each new read and the tail before it.
    // local
    // !caps: !io
    fn delim_dl_loop(s: DlSrc, parts: Vec<String>, total: i64, tail_2: String, delim: String, cap: i64, dl: i64) -> DlRes {
        let rd = dl_read(s, 4096, dl);
        if (!(al_eq(al_at(rd, 0), sym("ok")))) {
            dl_fail(rd, (if (total == 0) { sym("err") } else { sym("err-partial") }))
        } else if ((al_at(rd, 2)).len() == 0) {
            make_dlres((if (total == 0) { sym("eof") } else { sym("eof-partial") }), "eof", "", al_at(rd, 1))
        } else {
            let d = al_at(rd, 2);
            let probe = concat(tail_2, d);
            let k = string_find(probe, delim, 0);
            let n = al_wrap((total + d.len()));
            if (k >= 0) {
                read_header_range_dl(al_at(rd, 1), dl_join(cons(d, parts)), delim, cap, dl)
            } else if (n >= al_wrap((cap + delim.len()))) {
                make_dlres(sym("too-large"), "head too large", "", al_at(rd, 1))
            } else {
                delim_dl_loop(al_at(rd, 1), cons(d, parts), n, tls_tail(probe, al_wrap((delim.len() - 1))), delim, cap, dl)
            }
        }
    }

    /// Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial.
    // !caps: !io
    pub fn read_exact_loop_dl(s: DlSrc, buf: String, want: i64, dl: i64) -> DlRes {
        if (buf.len() >= want) {
            make_dlres(
                sym("ok"),
                (&buf[0..want] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                (&buf[want..buf.len()] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                s
            )
        } else {
            exact_dl_loop(s, vec![buf], buf.len(), want, dl)
        }
    }

    /// Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying).
    // local
    // !caps: !io
    fn exact_dl_loop(s: DlSrc, parts: Vec<String>, got: i64, want: i64, dl: i64) -> DlRes {
        if (got >= want) {
            read_exact_loop_dl(s, dl_join(parts), want, dl)
        } else {
            let rd = dl_read(s, (if (al_wrap((want - got)) < 16384) { al_wrap((want - got)) } else { 16384 }), dl);
            if (!(al_eq(al_at(rd, 0), sym("ok")))) {
                dl_fail(rd, sym("err-partial"))
            } else if ((al_at(rd, 2)).len() == 0) {
                make_dlres(sym("eof-partial"), "eof in body", "", al_at(rd, 1))
            } else {
                exact_dl_loop(al_at(rd, 1), cons(al_at(rd, 2), parts), al_wrap((got + (al_at(rd, 2)).len())), want, dl)
            }
        }
    }

    /// One CRLF-terminated line of at most max-line bytes before dl.
    // !caps: !io
    pub fn read_line_crlf_dl(s: DlSrc, buf: String, max_line: i64, dl: i64) -> DlRes {
        let r = read_header_range_dl(s, buf, "\r\n", max_line, dl);
        if al_eq(dlres_tag(r), sym("too-large")) {
            make_dlres(sym("bad"), "line too long", "", dlres_src(r))
        } else {
            r
        }
    }

    /// Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines).
    // local
    // !caps: !io
    fn trailers_dl(s: DlSrc, buf: String, dl: i64, n: i64) -> DlRes {
        let lr = read_line_crlf_dl(s, buf, 8192, dl);
        if (!(al_eq(dlres_tag(lr), sym("ok")))) {
            lr
        } else if (dlres_data(lr).len() == 0) {
            make_dlres(sym("ok"), "", dlres_rest(lr), dlres_src(lr))
        } else if ((n <= 0) || (!al_truthy(&(trailer_line_ok_p(dlres_data(lr)))))) {
            make_dlres(sym("bad"), "invalid trailer line", "", dlres_src(lr))
        } else {
            trailers_dl(dlres_src(lr), dlres_rest(lr), dl, al_wrap((n - 1)))
        }
    }

    /// Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success.
    // !caps: !io
    pub fn read_chunked_trailers_dl(s: DlSrc, buf: String, dl: i64) -> DlRes {
        trailers_dl(s, buf, dl, 64)
    }

    /// Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
    /// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
    // local
    // !caps: !io
    fn read_chunked_dl_bounded(s: DlSrc, buf: String, pos: i64, max_body: i64, dl: i64, total: i64, budget: i64, parts: Vec<String>) -> DlRes {
        let blen = buf.len();
        let eol = string_find(buf, "\r\n", pos);
        if (eol < 0) {
            let lr = read_line_crlf_dl(s, if (pos == 0) {
                buf
            } else {
                (&buf[pos..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
            }, 1024, dl);
            if (!(al_eq(dlres_tag(lr), sym("ok")))) {
                lr
            } else {
                read_chunked_dl_bounded(dlres_src(lr), concat(dlres_data(lr), "\r\n", dlres_rest(lr)), 0, max_body, dl, total, budget, parts)
            }
        } else if (al_wrap((eol - pos)) > 1024) {
            make_dlres(sym("bad"), "line too long", "", s)
        } else {
            let pos1 = al_wrap((eol + 2));
            let chunks_left = (budget >> 20);
            let ext_left = (budget & 1048575);
            let (sz, elen): (i64, i64) = parse_hex_int_ext_range(buf, pos, eol);
            if (sz < 0) {
                make_dlres(sym("bad"), "invalid chunk size", "", s)
            } else if (elen > ext_left) {
                make_dlres(sym("bad"), "chunk extensions too large", "", s)
            } else if (sz == 0) {
                let tr = read_chunked_trailers_dl(s, if (pos1 == blen) {
                    ""
                } else {
                    (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }, dl);
                if al_eq(dlres_tag(tr), sym("ok")) {
                    make_dlres(sym("ok"), dl_join(parts), dlres_rest(tr), dlres_src(tr))
                } else {
                    tr
                }
            } else if (chunks_left <= 0) {
                make_dlres(sym("bad"), "too many chunks", "", s)
            } else if (sz > al_wrap((1152921504606846973 - total))) {
                make_dlres(sym("bad"), "chunk size overflow", "", s)
            } else if (sz > al_wrap((max_body - total))) {
                make_dlres(sym("too-large"), "chunked body too large", "", s)
            } else if ((al_wrap((blen - pos1)) >= 2) && (sz <= al_wrap((al_wrap((blen - pos1)) - 2)))) {
                let dend = al_wrap((pos1 + sz));
                if ((al_at(buf, dend) == 13) && (al_at(buf, al_wrap((dend + 1))) == 10)) {
                    read_chunked_dl_bounded(s, buf, al_wrap((dend + 2)), max_body, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons((&buf[pos1..dend] /* approximate: byte-string sub, panics off a UTF-8 boundary */), parts))
                } else {
                    make_dlres(sym("bad"), "missing chunk CRLF", "", s)
                }
            } else {
                let br = read_exact_loop_dl(s, if (pos1 == blen) {
                    ""
                } else {
                    (&buf[pos1..blen] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                }, al_wrap((sz + 2)), dl);
                if (!(al_eq(dlres_tag(br), sym("ok")))) {
                    br
                } else if (!(al_truthy(&(string_eq_at(dlres_data(br), sz, "\r\n"))))) {
                    make_dlres(sym("bad"), "missing chunk CRLF", "", dlres_src(br))
                } else {
                    read_chunked_dl_bounded(dlres_src(br), dlres_rest(br), 0, max_body, dl, al_wrap((total + sz)), al_wrap((al_wrap((budget - 1048576)) - elen)), cons(
                        (&dlres_data(br)[0..sz] /* approximate: byte-string sub, panics off a UTF-8 boundary */),
                        parts
                    ))
                }
            }
        }
    }

    /// Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing).
    // !caps: !io
    pub fn read_chunked_loop_dl(s: DlSrc, buf: String, max_body: i64, dl: i64, total: i64, parts: Vec<String>) -> DlRes {
        read_chunked_dl_bounded(s, buf, 0, max_body, dl, total, chunk_budget_init(), parts)
    }

    /// Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl.
    // !caps: !io
    pub fn read_until_eof_dl(s: DlSrc, parts: Vec<String>, total: i64, max_body: i64, dl: i64) -> DlRes {
        if (total > max_body) {
            make_dlres(sym("too-large"), "body too large", "", s)
        } else {
            let rem = al_wrap((max_body - total));
            let ask = (if (rem < 16383) { al_wrap((rem + 1)) } else { 16384 });
            let rd = dl_read(s, ask, dl);
            if (!(al_eq(al_at(rd, 0), sym("ok")))) {
                dl_fail(rd, sym("err-partial"))
            } else if ((al_at(rd, 2)).len() == 0) {
                make_dlres(sym("ok"), dl_join(parts), "", al_at(rd, 1))
            } else if ((al_at(rd, 2)).len() > rem) {
                make_dlres(sym("too-large"), "body too large", "", al_at(rd, 1))
            } else {
                read_until_eof_dl(al_at(rd, 1), cons(al_at(rd, 2), parts), al_wrap((total + (al_at(rd, 2)).len())), max_body, dl)
            }
        }
    }

    /// Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F).
    // local
    // !unique: sb: !strbuf
    fn strip_ctl_loop(s: String, i: i64, n: i64, sb: Strbuf) -> String {
        if (i >= n) {
            strbuf_to_str(sb)
        } else {
            let c = al_at(s, i);
            if al_truthy(&(ctl_byte_p(c))) {
                strip_ctl_loop(s, al_wrap((i + 1)), n, sb)
            } else {
                strip_ctl_loop(s, al_wrap((i + 1)), n, strbuf_push_byte_bang(sb, c))
            }
        }
    }

    /// Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
    /// 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
    pub fn sanitize_hdr_str(s: String) -> String {
        let n = s.len();
        if al_truthy(&(fast_no_ctl_p(s, 0, n))) {
            s
        } else {
            strip_ctl_loop(s, 0, n, strbuf_new(n))
        }
    }

    /// Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
    /// cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
    // local
    fn format_cookies_loop<C>(ks: String, cookies0: C, acc: Vec<String>) -> Vec<String> {
        let cookies = (if (0 == 1) { sym("cs") } else { cookies0 });
        if pairp(cookies) {
            format_cookies_loop(ks, tail(cookies), cons(concat(ks, ": ", sanitize_hdr_str(head(cookies).to_string()), "\r\n"), acc))
        } else {
            acc
        }
    }

    /// Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
    /// Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
    pub fn format_headers_tracked<K, U>(hdrs: HashMap<K, U>, keys: Vec<K>, acc: Vec<String>, has_cl: bool, has_conn: bool, has_te: bool, has_host: bool, drop_cl: bool, drop_te: bool) -> HdrState {
        if keys.is_none() {
            vec![acc, has_cl, has_conn, has_te, has_host]
        } else {
            let k0 = head(keys);
            let name = trim_ows(k0.to_string());
            let n = name.len();
            let cl = (if (n == 14) { eq_ci_slice_p(name, 0, 14, "content-length") } else { None });
            let te = (if (n == 17) { eq_ci_slice_p(name, 0, 17, "transfer-encoding") } else { None });
            if ((al_truthy(&(cl)) && (al_truthy(&(drop_cl)) || al_truthy(&(has_cl)))) ||
                (al_truthy(&(te)) && al_truthy(&(drop_te))) ||
                (!(al_truthy(&(token_range_p(name, 0, n)))))) {
                format_headers_tracked(hdrs, tail(keys), acc, has_cl, has_conn, has_te, has_host, drop_cl, drop_te)
            } else {
                let v = (if (0 == 1) { sym("v") } else { hdrs.get(k0) });
                let lines = if ((n == 10) &&
                        al_truthy(&(eq_ci_slice_p(name, 0, 10, "set-cookie"))) &&
                        (v.is_none() || pairp(v))) {
                    format_cookies_loop(name, v, acc)
                } else {
                    cons(concat(name, ": ", sanitize_hdr_str(v.to_string()), "\r\n"), acc)
                };
                format_headers_tracked(hdrs, tail(keys), lines, (if al_truthy(&(has_cl)) { has_cl } else { cl }), if al_truthy(&(has_conn)) {
                    has_conn
                } else {
                    (if (n == 10) { eq_ci_slice_p(name, 0, 10, "connection") } else { None })
                }, (if al_truthy(&(has_te)) { has_te } else { te }), if al_truthy(&(has_host)) {
                    has_host
                } else {
                    (if (n == 4) { eq_ci_slice_p(name, 0, 4, "host") } else { None })
                }, drop_cl, drop_te)
            }
        }
    }

    /// Lowercases ASCII letters of s (exported ascii-lower).
    pub fn http_ascii_lower(s: String) -> String {
        ascii_lower(s)
    }

    /// Trims HTTP optional whitespace from both ends of s (exported trim-ows).
    pub fn http_trim_ows(s: String) -> String {
        trim_ows(s)
    }

    /// Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int).
    pub fn http_parse_nonneg_int(raw: String) -> i64 {
        parse_nonneg_int(raw)
    }

    /// Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p).
    pub fn http_eq_ci_slice_p(raw: String, lo: i64, hi: i64, target: String) -> bool {
        eq_ci_slice_p(raw, lo, hi, target)
    }

    /// True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p).
    pub fn http_token_range_p(s: String, lo: i64, hi: i64) -> bool {
        token_range_p(s, lo, hi)
    }

    /// True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p).
    pub fn http_header_has_token_ci_p(val: String, target_lower: String) -> bool {
        header_has_token_ci_p(val, target_lower)
    }

    /// Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p).
    pub fn http_should_keep_alive_p(version: String, headers: HttpHeaders) -> bool {
        should_keep_alive_p(version, headers)
    }

    /// True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p).
    pub fn http_head_framing_ok_p(blk: String) -> bool {
        head_framing_ok_p(blk)
    }

    /// Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers.
    pub fn http_parse_headers(raw: String, pos: i64, n: i64) -> Option<HttpHeaders> {
        parse_headers_loop(raw, pos, n, HashMap::new(), None, None)
    }

    /// Reads exactly want body bytes starting from buf then fd (exported read-exact-body).
    // !caps: !io
    pub fn http_read_exact_body(fd: i64, buf: String, want: i64, timeout_ms: i64) -> RdRes {
        read_exact_body(fd, buf, want, timeout_ms)
    }

    /// Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total).
    // !caps: !io
    pub fn http_read_chunked(fd: i64, buf: String, max_body: i64, timeout_ms: i64) -> RdRes {
        read_chunked_loop(fd, buf, max_body, timeout_ms, 0, None)
    }

    /// Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
    /// complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
    /// keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
    /// CR ending its line (nil otherwise).
    pub type TcpReq = (Symbol, String, Option<HttpParseReq>, String, i64, bool, Option<(String, String)>);

    /// Reports a framing failure without retaining the rejected input.
    // local
    fn tcp_req_error(tag: Symbol, detail: String) -> TcpReq {
        vec![tag, detail, None, "", 0, None, None]
    }

    /// Resolves framing before reading a request body. An empty field still counts as present.
    // local
    // !caps: !io
    fn read_tcp_request_body(fd: i64, rest: String, te: Option<String>, cl: Option<String>, max_body: i64, timeout_ms: i64) -> RdRes {
        if ((!te.is_none()) && (!cl.is_none())) {
            vec![sym("bad-request"), "conflicting transfer-encoding and content-length", ""]
        } else if (!te.is_none()) {
            if (ascii_lower(trim_ows(te)) == "chunked") {
                read_chunked_loop(fd, rest, max_body, timeout_ms, 0, None)
            } else {
                vec![sym("bad-request"), "unsupported transfer-encoding", ""]
            }
        } else if (!cl.is_none()) {
            let size = parse_nonneg_int(cl);
            if (size < 0) {
                vec![sym("bad-request"), "invalid content-length", ""]
            } else if (size > max_body) {
                vec![sym("body-too-large"), "body too large", ""]
            } else {
                read_exact_body(fd, rest, size, timeout_ms)
            }
        } else {
            vec![sym("ok"), "", rest]
        }
    }

    /// The request record of one parse. prev is the previous result on the same connection: when its request holds
    /// exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
    /// much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
    // local
    fn build_tcp_req(prev: TcpReq, method: String, path: String, query: String, version: String, headers: HttpHeaders, body: String, fd: i64, ka: bool, wr_tmo: i64) -> HttpParseReq {
        let pr = al_at(prev, 2);
        if (pr.is_none() || (!(pr.len() == 9))) {
            HashMap::from([
                (sym(":method"), method),
                (sym(":path"), path),
                (sym(":query"), query),
                (sym(":version"), version),
                (sym(":headers"), headers),
                (sym(":body"), body),
                (sym(":fd"), fd),
                (sym(":keep-alive"), ka),
                (sym(":write-timeout-ms"), wr_tmo)
            ])
        } else {
            let r0 = (if al_eq(pr.get(sym(":method")), method) { pr } else { map_put(pr, sym(":method"), method) });
            let r1 = (if al_eq(r0.get(sym(":path")), path) { r0 } else { map_put(r0, sym(":path"), path) });
            let r2 = (if al_eq(r1.get(sym(":query")), query) { r1 } else { map_put(r1, sym(":query"), query) });
            let r3 = if al_eq(r2.get(sym(":version")), version) {
                r2
            } else {
                map_put(r2, sym(":version"), version)
            };
            let r4 = if al_eq(r3.get(sym(":headers")), headers) {
                r3
            } else {
                map_put(r3, sym(":headers"), headers)
            };
            let r5 = (if al_eq(r4.get(sym(":body")), body) { r4 } else { map_put(r4, sym(":body"), body) });
            let r6 = (if (r5.get(sym(":fd")) == fd) { r5 } else { map_put(r5, sym(":fd"), fd) });
            let r7 = (if al_eq(r6.get(sym(":keep-alive")), ka) { r6 } else { map_put(r6, sym(":keep-alive"), ka) });
            if (r7.get(sym(":write-timeout-ms")) == wr_tmo) {
                r7
            } else {
                map_put(r7, sym(":write-timeout-ms"), wr_tmo)
            }
        }
    }

    /// Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
    /// the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
    // local
    // !caps: !io
    fn parse_tcp_request(fd: i64, raw: String, base: i64, end: i64, rd_tmo: i64, max_body: i64, wr_tmo: i64, prev: TcpReq) -> TcpReq {
        let pr = al_at(prev, 2);
        let rline_end = string_find(raw, "\r\n", base);
        let rl = parse_request_line_range(raw, base, rline_end, (if pr.is_none() { "" } else { pr.get(sym(":path")) }), (if pr.is_none() { "" } else { pr.get(sym(":query")) }));
        let headers = if al_eq(al_at(rl, 0), sym("ok")) {
            parse_headers_loop(raw, al_wrap((rline_end + 2)), end, HashMap::new(), None, true)
        } else {
            None
        };
        if (!(al_eq(al_at(rl, 0), sym("ok")))) {
            tcp_req_error(sym("bad-request"), al_at(rl, 1))
        } else if headers.is_none() {
            tcp_req_error(sym("bad-request"), "invalid header field")
        } else if (!(al_truthy(&(host_repeats_p(pr, headers))) ||
            al_truthy(&(request_host_ok_p(al_at(rl, 4), al_at(rl, 1), al_at(rl, 2), headers))))) {
            tcp_req_error(sym("bad-request"), "missing or invalid Host")
        } else {
            let method = al_at(rl, 1);
            let version = al_at(rl, 4);
            let te0 = headers.get("transfer-encoding");
            let te = (if stringp(te0) { te0 } else { None });
            let has_te = (!te.is_none());
            let ka = if (al_truthy(&(has_te)) && (version == "HTTP/1.0")) {
                None
            } else {
                should_keep_alive_p(version, headers)
            };
            let cl0 = headers.get("content-length");
            let cl = (if stringp(cl0) { cl0 } else { None });
            let framed = (if al_truthy(&(has_te)) { has_te } else { (!cl.is_none()) });
            let next = al_wrap((end + 4));
            let br = if al_truthy(&(framed)) {
                read_tcp_request_body(fd, after_header(raw, end), te, cl, max_body, rd_tmo)
            } else {
                None
            };
            if ((!br.is_none()) && (!(al_eq(al_at(br, 0), sym("ok"))))) {
                tcp_req_error(if al_eq(al_at(br, 0), sym("body-too-large")) {
                    sym("body-too-large")
                } else {
                    sym("bad-request")
                }, al_at(br, 1))
            } else {
                vec![
                    sym("ok"),
                    "",
                    build_tcp_req(prev, method, al_at(rl, 2), al_at(rl, 3), version, headers, (if br.is_none() { "" } else { al_at(br, 1) }), fd, ka, wr_tmo),
                    (if br.is_none() { raw } else { al_at(br, 2) }),
                    (if br.is_none() { next } else { 0 }),
                    if (!al_truthy(&(framed))) {
                        if al_truthy(&(ka)) {
                            (
                                (base == 0) &&
                                (
                                    (next <= 256) &&
                                    ((next == raw.len()) && ((version == "HTTP/1.1") && ((method == "GET") || (method == "HEAD"))))
                                )
                            )
                        } else {
                            None
                        }
                    } else {
                        None
                    },
                    None
                ]
            }
        }
    }

    /// Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection.
    pub type DeltaMemo = (String, String, i64, i64, String);

    /// Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time.
    // local
    fn common_prefix_len(a: String, b: String, i: i64, n: i64) -> i64 {
        if ((al_wrap((i + 7)) <= n) && (bytes_u56_at(a, i) == bytes_u56_at(b, i))) {
            common_prefix_len(a, b, al_wrap((i + 7)), n)
        } else if ((i < n) && (al_at(a, i) == al_at(b, i))) {
            common_prefix_len(a, b, al_wrap((i + 1)), n)
        } else {
            i
        }
    }

    /// Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time.
    // local
    fn common_suffix_len(a: String, ae: i64, b: String, be: i64, j: i64, m: i64) -> i64 {
        if ((al_wrap((j + 7)) <= m) &&
            (bytes_u56_at(a, al_wrap((ae - al_wrap((j + 7))))) == bytes_u56_at(b, al_wrap((be - al_wrap((j + 7))))))) {
            common_suffix_len(a, ae, b, be, al_wrap((j + 7)), m)
        } else if ((j < m) &&
            (al_at(a, al_wrap((ae - al_wrap((j + 1))))) == al_at(b, al_wrap((be - al_wrap((j + 1))))))) {
            common_suffix_len(a, ae, b, be, al_wrap((j + 1)), m)
        } else {
            j
        }
    }

    /// Start of the CRLF-terminated line of w that holds offset p, walking lines from pos.
    // local
    fn field_line_start(w: String, pos: i64, p: i64) -> i64 {
        let cr = bytes_find_byte(w, pos, 13);
        if ((cr < 0) || (cr >= p)) {
            pos
        } else {
            field_line_start(w, al_wrap((cr + 2)), p)
        }
    }

    /// Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
    /// of them always takes the full parse.
    // local
    fn framing_field_p(k: String) -> bool {
        match k.len() {
            4 => {
                (k == "host")
            }
            10 => {
                (k == "connection")
            }
            14 => {
                (k == "content-length")
            }
            17 => {
                (k == "transfer-encoding")
            }
            _ => {
                None
            }
        }
    }

    /// The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
    /// folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
    // local
    fn delta_field_name(raw: String, lo: i64, hi: i64, memo: String) -> Option<String> {
        if ((memo.len() > 0) && al_truthy(&(eq_ci_slice_p(raw, lo, hi, memo)))) {
            memo
        } else {
            parse_header_name(raw, lo, hi)
        }
    }

    /// The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
    /// repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
    // local
    fn single_field_value(hdrs: HttpHeaders, k: String, w: String, lo: i64, hi: i64) -> Option<String> {
        let pv = hdrs.get(k);
        if (stringp(pv) && (pv.len() == al_wrap((hi - lo))) && al_truthy(&(string_eq_at(w, lo, pv)))) {
            pv
        } else {
            None
        }
    }

    /// Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
    /// status 2 = delta matched and memoized, 0 = fall back to full strict parse.
    pub fn try_delta_step<V>(chunk: String, w: String, req: HashMap<Symbol, V>, hdrs: HttpHeaders, last_key: String) -> (i64, HashMap<Symbol, V>, HttpHeaders, Option<DeltaMemo>) {
        let cn = chunk.len();
        let wn = w.len();
        let p = common_prefix_len(chunk, w, 0, (if (cn < wn) { cn } else { wn }));
        let s = common_suffix_len(w, wn, chunk, cn, 0, al_wrap(((if (cn < wn) { cn } else { wn }) - p)));
        let rl_end = string_find(w, "\r\n", 0);
        let pos = field_line_start(w, al_wrap((rl_end + 2)), p);
        let eol = bytes_find_byte(w, pos, 13);
        let colon = (if (eol > pos) { bytes_find_byte_in(w, pos, eol, 58) } else { -1 });
        let nel = al_wrap((eol + al_wrap((cn - wn))));
        if (!((cn <= 256) &&
            (rl_end >= 0) &&
            (colon > pos) &&
            (colon < p) &&
            (al_wrap((wn - s)) <= eol) &&
            al_truthy(&(fast_no_ctl_p(chunk, al_wrap((colon + 1)), nel))))) {
            (0, req, hdrs, None)
        } else {
            let k = delta_field_name(chunk, pos, colon, last_key);
            if (k.is_none() || al_truthy(&(framing_field_p(k)))) {
                (0, req, hdrs, None)
            } else {
                let ovlo = fast_trim_left(w, al_wrap((colon + 1)), eol);
                if (single_field_value(hdrs, k, w, ovlo, fast_trim_right(w, ovlo, eol))).is_none() {
                    (0, req, hdrs, None)
                } else {
                    let vlo0 = al_wrap((colon + 1));
                    let has_sp = ((vlo0 < nel) && (al_at(chunk, vlo0) == 32));
                    let pre_end = (if al_truthy(&(has_sp)) { al_wrap((vlo0 + 1)) } else { vlo0 });
                    let vlo = fast_trim_left(chunk, pre_end, nel);
                    let vhi = fast_trim_right(chunk, vlo, nel);
                    let val = if (vlo < vhi) {
                        (&chunk[vlo..vhi] /* approximate: byte-string sub, panics off a UTF-8 boundary */)
                    } else {
                        ""
                    };
                    let nhdrs = map_put(hdrs, k, val);
                    let nreq = map_put(req, sym(":headers"), (if (0 == 1) { req.get(sym(":headers")) } else { nhdrs }));
                    let pre = (&chunk[0..pre_end] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let suf = (&chunk[nel..cn] /* approximate: byte-string sub, panics off a UTF-8 boundary */);
                    let nmemo = vec![pre, suf, pre_end, al_wrap((cn - nel)), k];
                    (2, nreq, nhdrs, nmemo)
                }
            }
        }
    }

    /// Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
    /// for a single non-framing field-value delta, returning nil for any other head.
    pub fn repeat_http_request(chunk: String, w: String, rr: TcpReq) -> Option<TcpReq> {
        let req = al_at(rr, 2);
        if ((!(al_truthy(&(al_at(rr, 5))))) || req.is_none()) {
            None
        } else if ((chunk.len() == w.len()) && al_truthy(&(string_eq_at(chunk, 0, w)))) {
            rr
        } else {
            let hdrs = req.get(sym(":headers"));
            let (st, _r, nhdrs, nmemo): (i64, HashMap<Symbol, HttpHeaders>, HttpHeaders, Option<DeltaMemo>) = try_delta_step(chunk, w, HashMap::from([(sym(":headers"), hdrs)]), hdrs, al_at(rr, 1));
            if (st == 2) {
                let m = (if nmemo.is_none() { None } else { cons(al_at(nmemo, 0), al_at(nmemo, 1)) });
                let k = (if nmemo.is_none() { "" } else { al_at(nmemo, 4) });
                vec![sym("ok"), k, map_put(req, sym(":headers"), nhdrs), chunk, chunk.len(), true, m]
            } else {
                None
            }
        }
    }

    /// Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from.
    pub fn make_prev_req(req: HttpParseReq, wire: String) -> TcpReq {
        vec![sym("ok"), "", req, wire, wire.len(), true, None]
    }

    /// A placeholder previous result for a connection's first request: no template request.
    pub fn no_prev_req() -> TcpReq {
        vec![sym("none"), "", None, "", 0, None, None]
    }

    /// read-http-request with the connection limits passed directly (no record to check per request) and prev, the
    /// previous result this function returned on the same connection (no-prev-req for the first): the new record
    /// is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
    // !caps: !io
    pub fn read_http_request_from(fd: i64, buf: String, start: i64, rd_tmo: i64, max_hdr: i64, max_body: i64, wr_tmo: i64, prev: TcpReq) -> TcpReq {
        let hr = read_header_range(fd, buf, start, max_hdr, rd_tmo, start);
        if al_eq(al_at(hr, 0), sym("ok")) {
            parse_tcp_request(fd, al_at(hr, 1), al_at(hr, 3), al_at(hr, 2), rd_tmo, max_body, wr_tmo, prev)
        } else {
            tcp_req_error(al_at(hr, 0), al_at(hr, 1))
        }
    }

    /// Delimits the current request and dispatches it to the strict parser without copying the head.
    // !caps: !io
    pub fn read_http_request(fd: i64, buf: String, start: i64, cfg: HttpCfg) -> TcpReq {
        read_http_request_from(fd, buf, start, cfg.get(sym(":read-timeout-ms")), cfg.get(sym(":max-header-bytes")), cfg.get(sym(":max-body-bytes")), cfg.get(sym(":write-timeout-ms")), no_prev_req())
    }

    /// Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
    /// or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
    // !caps: !io
    pub fn tls_read_http_request(conn: tls::Tlsconnection, buf: String, cfg: HttpCfg) -> (Symbol, String, Option<HttpParseReq>, String, tls::Tlsconnection) {
        let max_hdr = cfg.get(sym(":max-header-bytes"));
        let max_body = cfg.get(sym(":max-body-bytes"));
        let rd_tmo = cfg.get(sym(":read-timeout-ms"));
        let wr_tmo = cfg.get(sym(":write-timeout-ms"));
        match tls_read_header_block(conn, buf, max_hdr, rd_tmo, 0) {
            acr_http_parse::TlsHdrRes::TlsHdrErr(c1, tag, detail) => {
                vec![tag, detail, None, "", c1]
            }
            acr_http_parse::TlsHdrRes::TlsHdrOk(c1, hdr_block, rest0) => {
                let hblen = hdr_block.len();
                let first_crlf = string_find(hdr_block, "\r\n", 0);
                let rline_end = (if (first_crlf >= 0) { first_crlf } else { hblen });
                let hdr_start = (if (first_crlf >= 0) { al_wrap((first_crlf + 2)) } else { hblen });
                let rl = if al_truthy(&(head_framing_ok_p(hdr_block))) {
                    parse_request_line_range(hdr_block, 0, rline_end, "", "")
                } else {
                    vec![sym("err"), "invalid header framing", "", "", ""]
                };
                let headers = if al_eq(al_at(rl, 0), sym("ok")) {
                    parse_headers_loop(hdr_block, hdr_start, hblen, HashMap::new(), None, true)
                } else {
                    None
                };
                if (!(al_eq(al_at(rl, 0), sym("ok")))) {
                    vec![sym("bad-request"), al_at(rl, 1), None, "", c1]
                } else if headers.is_none() {
                    vec![sym("bad-request"), "invalid header field", None, "", c1]
                } else if (!(al_truthy(&(request_host_ok_p(al_at(rl, 4), al_at(rl, 1), al_at(rl, 2), headers))))) {
                    vec![sym("bad-request"), "missing or invalid Host", None, "", c1]
                } else {
                    let method = al_at(rl, 1);
                    let path = al_at(rl, 2);
                    let query = al_at(rl, 3);
                    let version = al_at(rl, 4);
                    let has_te = headers.contains_key("transfer-encoding");
                    let ka = if (al_truthy(&(has_te)) && (version == "HTTP/1.0")) {
                        None
                    } else {
                        should_keep_alive_p(version, headers)
                    };
                    let te0 = (if al_truthy(&(has_te)) { headers.get("transfer-encoding") } else { "" });
                    let te = (if stringp(te0) { te0 } else { "" });
                    let has_cl = headers.contains_key("content-length");
                    if (al_truthy(&(has_te)) && al_truthy(&(has_cl))) {
                        vec![sym("bad-request"), "conflicting transfer-encoding and content-length", None, "", c1]
                    } else if al_truthy(&(has_te)) {
                        if (!(ascii_lower(trim_ows(te)) == "chunked")) {
                            vec![sym("bad-request"), "unsupported transfer-encoding", None, "", c1]
                        } else {
                            match tls_read_chunked_loop(c1, rest0, max_body, rd_tmo, 0, None) {
                                acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg) => {
                                    vec![sym("body-too-large"), msg, None, "", c2]
                                }
                                acr_http_parse::TlsBufRes::TlsBufErr(c2, msg) => {
                                    vec![sym("bad-request"), msg, None, "", c2]
                                }
                                acr_http_parse::TlsBufRes::TlsBufOk(c2, body, rest1) => {
                                    vec![
                                        sym("ok"),
                                        "",
                                        HashMap::from([
                                            (sym(":method"), method),
                                            (sym(":path"), path),
                                            (sym(":query"), query),
                                            (sym(":version"), version),
                                            (sym(":headers"), headers),
                                            (sym(":body"), body),
                                            (sym(":fd"), -1),
                                            (sym(":tls-conn"), c2),
                                            (sym(":keep-alive"), ka),
                                            (sym(":write-timeout-ms"), wr_tmo)
                                        ]),
                                        rest1,
                                        c2
                                    ]
                                }
                            }
                        }
                    } else if al_truthy(&(has_cl)) {
                        let cl0 = headers.get("content-length");
                        let cl = (if stringp(cl0) { parse_nonneg_int(cl0) } else { -1 });
                        if (cl < 0) {
                            vec![sym("bad-request"), "invalid content-length", None, "", c1]
                        } else if (cl > max_body) {
                            vec![sym("body-too-large"), "body too large", None, "", c1]
                        } else {
                            match tls_read_exact_body(c1, rest0, cl, rd_tmo) {
                                acr_http_parse::TlsBufRes::TlsBufTooLarge(c2, msg) => {
                                    vec![sym("body-too-large"), msg, None, "", c2]
                                }
                                acr_http_parse::TlsBufRes::TlsBufErr(c2, msg) => {
                                    vec![sym("bad-request"), msg, None, "", c2]
                                }
                                acr_http_parse::TlsBufRes::TlsBufOk(c2, body, rest1) => {
                                    vec![
                                        sym("ok"),
                                        "",
                                        HashMap::from([
                                            (sym(":method"), method),
                                            (sym(":path"), path),
                                            (sym(":query"), query),
                                            (sym(":version"), version),
                                            (sym(":headers"), headers),
                                            (sym(":body"), body),
                                            (sym(":fd"), -1),
                                            (sym(":tls-conn"), c2),
                                            (sym(":keep-alive"), ka),
                                            (sym(":write-timeout-ms"), wr_tmo)
                                        ]),
                                        rest1,
                                        c2
                                    ]
                                }
                            }
                        }
                    } else {
                        vec![
                            sym("ok"),
                            "",
                            HashMap::from([
                                (sym(":method"), method),
                                (sym(":path"), path),
                                (sym(":query"), query),
                                (sym(":version"), version),
                                (sym(":headers"), headers),
                                (sym(":body"), ""),
                                (sym(":fd"), -1),
                                (sym(":tls-conn"), c1),
                                (sym(":keep-alive"), ka),
                                (sym(":write-timeout-ms"), wr_tmo)
                            ]),
                            rest0,
                            c1
                        ]
                    }
                }
            }
        }
    }

    /// Response header map accepted by acr-http-response (nil value represents an empty repeated header list).
    pub type HttpRespHeaders = HashMap<String, Option<AlienVal<(String, Vec<String>)>>>;

    /// Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304).
    pub fn status_no_body_p(status: i64) -> bool {
        (((status >= 100) && (status < 200)) || ((status == 204) || (status == 304)))
    }

    /// Returns t if status is informational (1xx), which a client never takes as the final response to a request.
    pub fn status_interim_p(status: i64) -> bool {
        ((status >= 100) && (status < 200))
    }

    /// Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200.
    pub fn valid_http_status(status: i64) -> i64 {
        if ((status >= 100) && (status <= 999)) {
            status
        } else {
            200
        }
    }

    /// Returns t if any header entry in hdrs specifies Connection containing exact token "close".
    // local
    fn headers_close_loop<K, U>(hdrs: HashMap<K, U>, keys: Vec<K>) -> bool {
        if keys.is_none() {
            None
        } else {
            let k0 = head(keys);
            let name = trim_ows(k0.to_string());
            if ((name.len() == 10) &&
                al_truthy(&(eq_ci_slice_p(name, 0, 10, "connection"))) &&
                al_truthy(&(header_has_token_ci_p(sanitize_hdr_str(hdrs.get(k0).to_string()), "close")))) {
                true
            } else {
                headers_close_loop(hdrs, tail(keys))
            }
        }
    }

    /// Returns t if headers map hdrs explicitly sets a Connection header with exact token "close".
    pub fn headers_closes_conn_p<K, U>(hdrs: HashMap<K, U>) -> bool {
        headers_close_loop(hdrs, map_keys(hdrs))
    }

    /// Returns t if header map hdrs explicitly sets a Connection header with exact token "close".
    pub fn hdrs_closes_conn_p(hdrs: HttpRespHeaders) -> bool {
        if (hdrs.len() > 0) {
            if (!((hdrs.len() == 1) && hdrs.contains_key("content-type"))) {
                headers_closes_conn_p(hdrs)
            } else {
                None
            }
        } else {
            None
        }
    }

    /// Returns a complete wire line for either built-in media type without converting or sanitizing it.
    pub fn canonical_content_type_line<U>(ct: U) -> Option<String> {
        if (ct == "application/json; charset=utf-8") {
            "content-type: application/json; charset=utf-8\r\n"
        } else if (ct == "text/plain; charset=utf-8") {
            "content-type: text/plain; charset=utf-8\r\n"
        } else {
            None
        }
    }

    /// Small responses can reuse decimal length strings instead of allocating a conversion per write.
    // local
    fn body_length_text(size: i64) -> String {
        if (size < 100) {
            al_at(vec!["0", "1", "2", "3", "4", "5", "6", "7", "8", "9", "10", "11", "12", "13", "14", "15", "16", "17", "18", "19", "20", "21", "22", "23", "24", "25", "26", "27", "28", "29", "30", "31", "32", "33", "34", "35", "36", "37", "38", "39", "40", "41", "42", "43", "44", "45", "46", "47", "48", "49", "50", "51", "52", "53", "54", "55", "56", "57", "58", "59", "60", "61", "62", "63", "64", "65", "66", "67", "68", "69", "70", "71", "72", "73", "74", "75", "76", "77", "78", "79", "80", "81", "82", "83", "84", "85", "86", "87", "88", "89", "90", "91", "92", "93", "94", "95", "96", "97", "98", "99"], size)
        } else {
            size.to_string()
        }
    }

    /// Emits default framing and a canonical Content-Type (or no type) directly into one buffer.
    pub fn format_simple_response(status_line: String, type_line: String, conn_line: String, body: String, body_size: i64, no_body: bool) -> String {
        if al_truthy(&(no_body)) {
            concat(status_line, type_line, conn_line)
        } else {
            concat(status_line, type_line, "content-length: ", body_length_text(body_size), "\r\n", conn_line, body)
        }
    }

    /// Serializes a complete non-chunked HTTP/1.1 response into a single wire string.
    pub fn format_http_response_parts(status0: i64, hdrs: HttpRespHeaders, body0: String, keep_alive: bool, head_p: bool) -> String {
        let status = valid_http_status(status0);
        let no_body = status_no_body_p(status);
        let body = (if (al_truthy(&(head_p)) || al_truthy(&(no_body))) { "" } else { body0 });
        let status_line = format_status_line(status);
        let hlen = hdrs.len();
        let conn_hdr = if al_truthy(&(keep_alive)) {
            "connection: keep-alive\r\n\r\n"
        } else {
            "connection: close\r\n\r\n"
        };
        if (hlen == 0) {
            format_simple_response(status_line, "", conn_hdr, body, body0.len(), no_body)
        } else if ((hlen == 1) && hdrs.contains_key("content-type")) {
            let ct = hdrs.get("content-type");
            format_simple_response(status_line, {
                let __xar_t18_tmp535 = canonical_content_type_line(ct);
                if (__xar_t18_tmp535).is_none() {
                    concat("content-type: ", sanitize_hdr_str(ct.to_string()), "\r\n")
                } else {
                    let line = __xar_t18_tmp535;
                    line
                }
            }, conn_hdr, body, body0.len(), no_body)
        } else {
            let keep_cl = al_or((if al_truthy(&(head_p)) { (!al_truthy(&(no_body))) } else { None }), || (status == 304));
            let ft = format_headers_tracked(hdrs, map_keys(hdrs), vec![status_line], None, None, None, None, (!al_truthy(&(keep_cl))), true);
            let h1 = al_at(ft, 0);
            let has_cl = al_at(ft, 1);
            let has_conn = al_at(ft, 2);
            let has_te = al_at(ft, 3);
            let h2 = if (al_truthy(&(no_body)) || al_truthy(&(has_cl)) || al_truthy(&(has_te))) {
                h1
            } else {
                cons(concat("content-length: ", body0.len().to_string(), "\r\n"), h1)
            };
            let h3 = if al_truthy(&(has_conn)) {
                h2
            } else {
                cons(
                    (if al_truthy(&(keep_alive)) { "connection: keep-alive\r\n" } else { "connection: close\r\n" }),
                    h2
                )
            };
            let parts = (if (body.len() > 0) { cons(body, cons("\r\n", h3)) } else { cons("\r\n", h3) });
            bytes_concat(reverse(parts))
        }
    }

    /// Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers.
    pub fn strip_framing_loop<K, U>(hdrs: HashMap<K, U>, keys: Vec<K>) -> HashMap<K, U> {
        if keys.is_none() {
            hdrs
        } else {
            let k0 = head(keys);
            let name = trim_ows(k0.to_string());
            let n = name.len();
            let drop = al_or(
                (if (n == 14) { eq_ci_slice_p(name, 0, 14, "content-length") } else { None }),
                || al_or(
                    (if (n == 17) { eq_ci_slice_p(name, 0, 17, "transfer-encoding") } else { None }),
                    || (if (n == 10) { eq_ci_slice_p(name, 0, 10, "connection") } else { None })
                )
            );
            strip_framing_loop((if al_truthy(&(drop)) { map_del(hdrs, k0) } else { hdrs }), tail(keys))
        }
    }

    /// Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers.
    pub fn copy_str_headers<K, U>(hdrs: HashMap<K, U>, keys: Vec<K>, acc: HashMap<String, String>) -> HashMap<String, String> {
        if keys.is_none() {
            acc
        } else {
            let k0 = head(keys);
            copy_str_headers(hdrs, tail(keys), map_put(acc, k0.to_string(), hdrs.get(k0).to_string()))
        }
    }

    /// Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response.
    pub fn stream_head_wire<K, U>(status: i64, hdrs: HashMap<K, U>, no_body: bool, raw: bool, ka_eff: bool) -> String {
        let status_line = format_status_line(status);
        let hdrs_out = (if al_truthy(&(raw)) { strip_framing_loop(hdrs, map_keys(hdrs)) } else { hdrs });
        let ft = format_headers_tracked(hdrs_out, map_keys(hdrs_out), vec![status_line], None, None, None, None, true, true);
        let h1 = al_at(ft, 0);
        let has_conn = al_at(ft, 2);
        let h2 = if (al_truthy(&(no_body)) || al_truthy(&(raw))) {
            h1
        } else {
            cons("transfer-encoding: chunked\r\n", h1)
        };
        let h3 = if al_truthy(&(has_conn)) {
            h2
        } else {
            cons(
                (if al_truthy(&(ka_eff)) { "connection: keep-alive\r\n" } else { "connection: close\r\n" }),
                h2
            )
        };
        bytes_concat(reverse(cons("\r\n", h3)))
    }

}

