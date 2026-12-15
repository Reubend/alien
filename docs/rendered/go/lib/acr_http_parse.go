// [Alien pure view (go) | 149 fns, 4 structs | 39 effectful]
package acr_http_parse

// Alien semantics helpers used below
type AlSym string

type AlPair struct {
	Head any
	Tail any
}

func alSym(s string) AlSym { return AlSym(s) }
func alTruthy(x any) bool { return x != nil && x != false } // only nil is false (0, "", [] are true)
func alAnd(a any, b func() any) any { if alTruthy(a) { return b() }; return nil }
func alOr(a any, b func() any) any { if alTruthy(a) { return a }; return b() }
func alEq(a, b any) (eq bool) {
	switch a.(type) {
	case []any, map[any]any:
		return false
	}
	defer func() {
		if recover() != nil {
			eq = false
		}
	}()
	return a == b
}
func alEqual(a, b any) bool { // structural equality
	switch x := a.(type) {
	case []any:
		y, ok := b.([]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for i := range x {
			if !alEqual(x[i], y[i]) {
				return false
			}
		}
		return true
	case map[any]any:
		y, ok := b.(map[any]any)
		if !ok || len(x) != len(y) {
			return false
		}
		for k, v := range x {
			yv, exists := y[k]
			if !exists || !alEqual(v, yv) {
				return false
			}
		}
		return true
	case AlPair:
		y, ok := b.(AlPair)
		return ok && alEqual(x.Head, y.Head) && alEqual(x.Tail, y.Tail)
	default:
		return alEq(a, b)
	}
}
func alDiv(a, b int64) int64 { q := a / b; if a%b != 0 && (a < 0) != (b < 0) { return q - 1 }; return q } // floored
func alMod(a, b int64) int64 { m := a % b; if m != 0 && (m < 0) != (b < 0) { return m + b }; return m } // floored
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShr(a, b int64) int64 { return a >> (uint(b) & 63) }
func alAt(v any, i int64) any {
	switch x := v.(type) {
	case string:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []any:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []int64:
		if i < 0 { i += int64(len(x)) }
		return x[i]
	case []float32:
		if i < 0 { i += int64(len(x)) }
		return float64(x[i])
	case []int32:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	case []uint8:
		if i < 0 { i += int64(len(x)) }
		return int64(x[i])
	default:
		return nil
	}
}
func alLen(v any) int64 {
	switch x := v.(type) {
	case string:
		return int64(len(x))
	case []any:
		return int64(len(x))
	case []float64:
		return int64(len(x))
	case []int64:
		return int64(len(x))
	case []float32:
		return int64(len(x))
	case []int32:
		return int64(len(x))
	case []uint8:
		return int64(len(x))
	case map[any]any:
		return int64(len(x))
	case AlPair:
		var n int64
		cur := v
		for p, ok := cur.(AlPair); ok; p, ok = cur.(AlPair) {
			n++
			cur = p.Tail
		}
		if s, ok := cur.([]any); ok {
			n += int64(len(s))
		}
		return n
	default:
		return 0
	}
}
func alSub(s any, i, j int64) any {
	switch x := s.(type) {
	case string:
		return x[i:j]
	case []any:
		return x[i:j]
	default:
		return nil
	}
}
func alStr(x any) string {
	switch v := x.(type) {
	case string:
		return v
	case int64:
		if v == 0 { return "0" }
		neg := v < 0
		var u uint64
		if neg { u = uint64(-v) } else { u = uint64(v) }
		var buf [20]byte
		i := len(buf)
		for u > 0 { i--; buf[i] = byte('0' + u%10); u /= 10 }
		if neg { i--; buf[i] = '-' }
		return string(buf[i:])
	case int:
		return alStr(int64(v))
	case bool:
		if v { return "t" }
		return "nil"
	case nil:
		return "nil"
	default:
		return ""
	}
}
func alCat(parts ...any) string { out := ""; for _, p := range parts { if s, ok := p.(string); ok { out += s } }; return out }
func alCons(h, t any) AlPair { return AlPair{Head: h, Tail: t} }
func alHead(x any) any { return x.(AlPair).Head }
func alTail(x any) any { return x.(AlPair).Tail }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// module acr_http_parse

// export: httpheaders, httpcfg, httpparsereq, tcpreq, rdres, statusline, hdrstate, tlshdrres, tlshdrok, tlshdrerr, tlsbufres, tlsbufok, tlsbuftoolarge, tlsbuferr, format-status-line, int-to-hex, starts-with-p, wire-atom-p, sanitize-hdr-str, format-headers-tracked, parse-status-line, read-header-block, read-until-eof-loop, tls-read-header-block, tls-read-exact-body, tls-read-chunked-loop, tls-read-until-eof-loop, read-http-request, read-http-request-from, repeat-http-request, deltamemo, http-intern-method, http-no-ctl-p, http-trim-left, http-trim-right, http-common-prefix-len, try-delta-step, make-prev-req, no-prev-req, tls-read-http-request, http-ascii-lower, http-trim-ows, http-parse-nonneg-int, http-eq-ci-slice-p, http-token-range-p, http-header-has-token-ci-p, http-should-keep-alive-p, http-head-framing-ok-p, http-parse-headers, http-read-exact-body, http-read-chunked, dlsrc, dlfd, dltls, dlres, make-dlres, dlres-tag, dlres-data, dlres-rest, dlres-src, dl-left-ms, read-header-range-dl, read-exact-loop-dl, read-line-crlf-dl, read-chunked-loop-dl, read-chunked-trailers-dl, read-until-eof-dl, httprespheaders, status-no-body-p, status-interim-p, valid-http-status, headers-closes-conn-p, hdrs-closes-conn-p, canonical-content-type-line, format-simple-response, format-http-response-parts, stream-head-wire, strip-framing-loop, copy-str-headers

// import acr_net as net

// import acr_tls as tls

// import acr_http_tls_buf

// Parsed HTTP/1.1 header map: lowercase field names mapped to a string or (for repeated Set-Cookie) a list.
type HttpHeaders = map[string]any /* string | []string */

// Per-server HTTP/1.1 connection and framing configuration.
type HttpCfg = map[any]any /* record {:max-body-bytes int64; :max-header-bytes int64; :max-keep-alive-requests int64; :read-timeout-ms int64; :write-timeout-ms int64} */

// Parsed HTTP/1.1 server request produced by plain TCP and TLS 1.3 request readers.
type HttpParseReq = map[any]any /* record {:body string; :fd int64; :headers HttpHeaders; :keep-alive bool; :method string; :path string; :query string; :tls-conn?: tls.Tlsconnection; :version string; :write-timeout-ms int64} */

// Reader result #(tag value rest): tag is 'ok or an error tag, value the bytes read (or the error
// detail), and rest the bytes already buffered past them.
type RdRes = []any

// Parsed request line #(tag method path query version); an 'err result carries its detail as method.
type ReqLine = []any

// Parsed status line #(tag version status reason); an 'err result carries its detail as version.
type StatusLine = []any

// Header serialization state #(reversed-chunks has-content-length has-connection has-te has-host).
type HdrState = []any

// Result of reading an HTTP header block over TLS 1.3 (threading latest TLSConnection).
type TlsHdrRes interface {
	isTlsHdrRes()
}

type TlsHdrOk struct {
	Conn tls.Tlsconnection
	Block string
	Rest string
}

func (TlsHdrOk) isTlsHdrRes() {}

type TlsHdrErr struct {
	Conn tls.Tlsconnection
	Tag AlSym
	Detail string
}

func (TlsHdrErr) isTlsHdrRes() {}

// Result of reading a body/chunked body/line over TLS 1.3 (threading latest TLSConnection).
type TlsBufRes interface {
	isTlsBufRes()
}

type TlsBufOk struct {
	Conn tls.Tlsconnection
	Data string
	Rest string
}

func (TlsBufOk) isTlsBufRes() {}

type TlsBufTooLarge struct {
	Conn tls.Tlsconnection
	Detail string
}

func (TlsBufTooLarge) isTlsBufRes() {}

type TlsBufErr struct {
	Conn tls.Tlsconnection
	Detail string
}

func (TlsBufErr) isTlsBufRes() {}

// Lowercase field bytes without building and concatenating intermediate lists of chunks.
// local
func asciiLower(s string) string {
	return bytesAsciiDowncase(s)
}

// Advances index i past leading HTTP optional whitespace (SP, HTAB, CR, LF; any byte above SP stops at once).
// local
func trimLeftIdx(s string, i int64, n int64) int64 {
	if ((i >= n) ||
		alTruthy(func() any {
			b := alAt(s, i)
			return ((b > 32) || (!((b == 32) || (b == 9) || (b == 13) || (b == 10))))
		}())) {
		return i
	} else {
		return trimLeftIdx(s, alWrap((i + 1)), n)
	}
}

// Retreats index hi past trailing HTTP optional whitespace, the bytes trim-left-idx skips.
// local
func trimRightIdx(s string, lo int64, hi int64) int64 {
	if ((hi <= lo) ||
		alTruthy(func() any {
			b := alAt(s, alWrap((hi - 1)))
			return ((b > 32) || (!((b == 32) || (b == 9) || (b == 13) || (b == 10))))
		}())) {
		return hi
	} else {
		return trimRightIdx(s, lo, alWrap((hi - 1)))
	}
}

// Trims leading and trailing HTTP optional whitespace from s.
// local
func trimOws(s string) string {
	n := alLen(s)
	lo := trimLeftIdx(s, 0, n)
	hi := trimRightIdx(s, lo, n)
	if ((lo == 0) && (hi == n)) {
		return s
	} else {
		return alSub(s, lo, hi)
	}
}

// Parses non-empty ASCII decimal digits into a non-negative i64, or returns -1 on error.
// Rejects any value above the 61-bit fixnum maximum 1152921504606846975 instead of wrapping.
// local
func parseUintLoop(s string, i int64, n int64, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		b := alAt(s, i)
		if ((b < 48) || (b > 57)) {
			return -1
		} else {
			d := alWrap((b - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return -1
			} else {
				return parseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		}
	}
}

// Parses a trimmed non-negative decimal integer string, returning -1 on invalid input.
// local
func parseNonnegInt(raw string) int64 {
	s := trimOws(raw)
	n := alLen(s)
	if (n == 0) {
		return -1
	} else {
		return parseUintLoop(s, 0, n, 0)
	}
}

// Converts an ASCII hex digit byte to 0..15, or returns -1 if not a hex digit.
// local
func hexDigitVal(b int64) int64 {
	if ((b >= 48) && (b <= 57)) {
		return alWrap((b - 48))
	} else if ((b >= 97) && (b <= 102)) {
		return alWrap((b - 87))
	} else if ((b >= 65) && (b <= 70)) {
		return alWrap((b - 55))
	} else {
		return -1
	}
}

// Returns t if byte b is a control byte other than HTAB (never valid in field values or chunk extensions).
// local
func ctlByteP(b int64) bool {
	return (((b < 32) && (!(b == 9))) || (b == 127))
}

// Fast-path seven visible ASCII bytes at once (a bytes-u56-at word); anything else goes through the exact CTL
// check. With all input high bits clear, neither subtracting 0x20 after setting the high bits nor adding 1 can
// carry between byte lanes. The two tests require each lane to be in [32, 126].
// local
func visibleAsciiWordP(w int64) bool {
	high := 36170086419038336
	return (((w & high) == 0) &&
		((alWrap(((w | high) - 9042521604759584)) & high) == high) &&
		((alWrap((w + 282578800148737)) & high) == 0))
}

// Returns t if s[i..n) holds no control bytes other than HTAB (obs-text remains valid). Fewer than seven bytes
// left are first tested with the visible word ending at n: it may overlap bytes before i, but when it passes,
// every byte left is visible, and when it fails the exact byte test decides.
// local
func noCtlLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if (alWrap((i + 7)) <= n) {
		w := bytesU56At(s, i)
		high := 36170086419038336
		if (((w & high) == 0) &&
			((alWrap(((w | high) - 9042521604759584)) & high) == high) &&
			((alWrap((w + 282578800148737)) & high) == 0)) {
			return noCtlLoop(s, alWrap((i + 7)), n)
		} else {
			return ((!(alTruthy(ctlByteP(alAt(s, i))))) && alTruthy(noCtlLoop(s, alWrap((i + 1)), n)))
		}
	} else if ((n >= 7) && alTruthy(visibleAsciiWordP(bytesU56At(s, alWrap((n - 7)))))) {
		return true
	} else if alTruthy(ctlByteP(alAt(s, i))) {
		return nil
	} else {
		return noCtlLoop(s, alWrap((i + 1)), n)
	}
}

// Fast OWS left trim: skips the common single SP followed by a non-OWS byte without entering the loop.
// local
func fastTrimLeft(s string, lo int64, hi int64) int64 {
	lo1 := func() any { if ((lo < hi) && (alAt(s, lo) == 32)) { return alWrap((lo + 1)) }; return lo }()
	if ((lo1 < hi) && (alAt(s, lo1) <= 32)) {
		return trimLeftIdx(s, lo1, hi)
	} else {
		return lo1
	}
}

// Fast OWS right trim: checks the last byte before entering the loop.
// local
func fastTrimRight(s string, lo int64, hi int64) int64 {
	if ((hi > lo) && (alAt(s, alWrap((hi - 1))) <= 32)) {
		return trimRightIdx(s, lo, hi)
	} else {
		return hi
	}
}

// Fast zero-loop RFC 9112 field-value CTL check over s[lo..hi): 1-2 SWAR 7-byte visible-ASCII tests cover
// lengths 0..14 inline (falling back to no-ctl-loop for HTAB, obs-text, CTLs, or longer values).
// local
func fastNoCtlP(s string, lo int64, hi int64) bool {
	vlen := alWrap((hi - lo))
	if (vlen <= 0) {
		return true
	} else if (vlen <= 7) {
		if ((hi >= 7) && alTruthy(visibleAsciiWordP(bytesU56At(s, alWrap((hi - 7)))))) {
			return true
		} else {
			return noCtlLoop(s, lo, hi)
		}
	} else if (vlen <= 14) {
		if (alTruthy(visibleAsciiWordP(bytesU56At(s, lo))) &&
			alTruthy(visibleAsciiWordP(bytesU56At(s, alWrap((hi - 7)))))) {
			return true
		} else {
			return noCtlLoop(s, lo, hi)
		}
	} else {
		return noCtlLoop(s, lo, hi)
	}
}

// Validates the text after chunk-size digits: end of line, or optional SP/HTAB then a ';' extension.
// Trailing whitespace without an extension and any junk byte are rejected (RFC 9112 7.1).
// local
func chunkExtOkP(s string, i int64, n int64, sawWs bool) bool {
	if (i >= n) {
		return (!alTruthy(sawWs))
	} else {
		b := alAt(s, i)
		if ((b == 32) || (b == 9)) {
			return chunkExtOkP(s, alWrap((i + 1)), n, true)
		} else if (b == 59) {
			return noCtlLoop(s, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// Parses leading ASCII hex digits of a chunk-size line, returning (values size ext-bytes) or (values -1 0) on error.
// Rejects sizes above 2^60-1 so a lenient front end and this parser can never disagree on chunk boundaries.
// local
func parseHexLoop(s string, i int64, n int64, acc int64, digits int64) (int64, int64) {
	if (i >= n) {
		if (digits > 0) {
			return acc, 0
		} else {
			return -1, 0
		}
	} else {
		v := hexDigitVal(alAt(s, i))
		if (v >= 0) {
			if (acc > 72057594037927935) {
				return -1, 0
			} else {
				return parseHexLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 16)) + v)), alWrap((digits + 1)))
			}
		} else if ((digits > 0) && alTruthy(chunkExtOkP(s, i, n, nil))) {
			return acc, alWrap((n - i))
		} else {
			return -1, 0
		}
	}
}

// Parses an HTTP/1.1 chunk-size line directly from s[lo..hi) without slicing.
// local
func parseHexIntExtRange(s string, lo int64, hi int64) (int64, int64) {
	if (lo >= hi) {
		return -1, 0
	} else {
		return parseHexLoop(s, lo, hi, 0, 0)
	}
}

// Encodes a single 0..15 nibble into its lowercase ASCII hex byte string.
// local
func nibbleToHex(d int64) string {
	return bytesByte(func() any { if (d < 10) { return alWrap((48 + d)) }; return alWrap((87 + d)) }())
}

// Builds reversed lowercase hex digit chunks for positive integer n.
// local
func intToHexLoop(n int64, acc []string) string {
	if (n == 0) {
		return bytesConcat(acc)
	} else {
		return intToHexLoop(alDiv(n, 16), alCons(nibbleToHex(alMod(n, 16)), acc))
	}
}

// Formats a non-negative integer as a lowercase hexadecimal string.
func intToHex(n int64) string {
	if (n <= 0) {
		return "0"
	} else {
		return intToHexLoop(n, nil)
	}
}

// Returns t if string s begins with prefix.
func startsWithP(s string, prefix string) bool {
	ns := alLen(s)
	np := alLen(prefix)
	return ((np <= ns) && alTruthy(stringEqAt(s, 0, prefix)))
}

// Returns the standard HTTP/1.1 reason phrase for status code.
// local
func statusReason(code int64) string {
	__xar_case_k := code
	switch __xar_case_k {
	case 200:
		return "OK"
	case 201:
		return "Created"
	case 202:
		return "Accepted"
	case 204:
		return "No Content"
	case 301:
		return "Moved Permanently"
	case 302:
		return "Found"
	case 304:
		return "Not Modified"
	case 307:
		return "Temporary Redirect"
	case 308:
		return "Permanent Redirect"
	case 400:
		return "Bad Request"
	case 401:
		return "Unauthorized"
	case 403:
		return "Forbidden"
	case 404:
		return "Not Found"
	case 405:
		return "Method Not Allowed"
	case 408:
		return "Request Timeout"
	case 409:
		return "Conflict"
	case 413:
		return "Content Too Large"
	case 422:
		return "Unprocessable Content"
	case 429:
		return "Too Many Requests"
	case 431:
		return "Request Header Fields Too Large"
	case 500:
		return "Internal Server Error"
	case 501:
		return "Not Implemented"
	case 502:
		return "Bad Gateway"
	case 503:
		return "Service Unavailable"
	case 504:
		return "Gateway Timeout"
	default:
		return "OK"
	}
}

// Returns a pre-formatted HTTP/1.1 status line for common status codes, or formats one on demand.
func formatStatusLine(code int64) string {
	__xar_case_k := code
	switch __xar_case_k {
	case 200:
		return "HTTP/1.1 200 OK\r\n"
	case 201:
		return "HTTP/1.1 201 Created\r\n"
	case 202:
		return "HTTP/1.1 202 Accepted\r\n"
	case 204:
		return "HTTP/1.1 204 No Content\r\n"
	case 301:
		return "HTTP/1.1 301 Moved Permanently\r\n"
	case 302:
		return "HTTP/1.1 302 Found\r\n"
	case 304:
		return "HTTP/1.1 304 Not Modified\r\n"
	case 400:
		return "HTTP/1.1 400 Bad Request\r\n"
	case 401:
		return "HTTP/1.1 401 Unauthorized\r\n"
	case 403:
		return "HTTP/1.1 403 Forbidden\r\n"
	case 404:
		return "HTTP/1.1 404 Not Found\r\n"
	case 405:
		return "HTTP/1.1 405 Method Not Allowed\r\n"
	case 413:
		return "HTTP/1.1 413 Content Too Large\r\n"
	case 431:
		return "HTTP/1.1 431 Request Header Fields Too Large\r\n"
	case 500:
		return "HTTP/1.1 500 Internal Server Error\r\n"
	case 503:
		return "HTTP/1.1 503 Service Unavailable\r\n"
	default:
		c := func() any { if ((code >= 100) && (code <= 999)) { return code }; return 200 }()
		return alCat("HTTP/1.1 ", alStr(c), " ", statusReason(c), "\r\n")
	}
}

// Folds A-Z onto a-z in every lane of w, a 7-byte word of ASCII bytes (high bits clear): adding 0x3F sets a
// lane's high bit exactly when it is at least 0x41 and adding 0x25 exactly when it is above 0x5A, and no lane
// carries into the next, so the lanes that differ there are the uppercase letters, which gain 0x20.
// local
func asciiLowerWord(w int64) int64 {
	return (w | alShr(((alWrap((w + 17802464409370431)) ^ alWrap((w + 10455415605503269))) & 36170086419038336), 2))
}

// Case-insensitive ASCII equality check of raw[lo..hi) against lowercase literal target, 7 bytes at a time while
// the raw bytes are ASCII (only A-Z fold, as in the byte step).
// local
func eqCiSliceLoop(raw string, lo int64, target string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if ((alWrap((i + 7)) <= n) && ((bytesU56At(raw, alWrap((lo + i))) & 36170086419038336) == 0)) {
		return ((asciiLowerWord(bytesU56At(raw, alWrap((lo + i)))) == bytesU56At(target, i)) &&
			alTruthy(eqCiSliceLoop(raw, lo, target, alWrap((i + 7)), n)))
	} else {
		b0 := alAt(raw, alWrap((lo + i)))
		b := func() any { if ((b0 >= 65) && (b0 <= 90)) { return alWrap((b0 + 32)) }; return b0 }()
		return ((b == alAt(target, i)) && alTruthy(eqCiSliceLoop(raw, lo, target, alWrap((i + 1)), n)))
	}
}

// Returns t if raw[lo..hi) equals lowercase ASCII string target case-insensitively.
// local
func eqCiSliceP(raw string, lo int64, hi int64, target string) bool {
	n := alLen(target)
	return ((alWrap((hi - lo)) == n) &&
		(alTruthy(stringEqAt(raw, lo, target)) || alTruthy(eqCiSliceLoop(raw, lo, target, 0, n))))
}

// Case-insensitive match of field-name bytes raw[lo..lo+n) against target, a lowercase name of letters and '-' of
// length n. OR-ing 0x20 folds an ASCII letter onto its lowercase form and keeps '-'; the only other byte that
// folds onto either is CR (onto '-'), and a field name never holds one, so folded 4-byte words compare exactly.
// local
func ciNameEqLoop(raw string, lo int64, target string, i int64, n int64) bool {
	if (alWrap((i + 4)) <= n) {
		return (((bytesU32At(raw, alWrap((lo + i))) | 538976288) == bytesU32At(target, i)) &&
			alTruthy(ciNameEqLoop(raw, lo, target, alWrap((i + 4)), n)))
	} else if (i < n) {
		return (((alAt(raw, alWrap((lo + i))) | 32) == alAt(target, i)) &&
			alTruthy(ciNameEqLoop(raw, lo, target, alWrap((i + 1)), n)))
	} else {
		return true
	}
}

// Returns target when field name raw[lo..lo+len(target)) equals it case-insensitively (see ci-name-eq-loop).
// local
func ciNameMatch(raw string, lo int64, target string) *string {
	if alTruthy(ciNameEqLoop(raw, lo, target, 0, alLen(target))) {
		return target
	} else {
		panic("non-exhaustive")
	}
}

// Recognizes common field-name tokens in place, avoiding a token scan or a lowercase copy. The caller passes a
// name range with no CR, as ci-name-eq-loop requires; a matched name proves token syntax.
// local
func commonHeaderName(raw string, lo int64, hi int64) *string {
	__xar_case_k := alWrap((hi - lo))
	switch __xar_case_k {
	case 4:
		return ciNameMatch(raw, lo, "host")
	case 6:
		b := (alAt(raw, lo) | 32)
		if (b == 97) {
			return ciNameMatch(raw, lo, "accept")
		} else if (b == 99) {
			return ciNameMatch(raw, lo, "cookie")
		} else if (b == 111) {
			return ciNameMatch(raw, lo, "origin")
		} else {
			return nil
		}
	case 7:
		b := (alAt(raw, lo) | 32)
		if (b == 114) {
			return ciNameMatch(raw, lo, "referer")
		} else if (b == 117) {
			return ciNameMatch(raw, lo, "upgrade")
		} else {
			return nil
		}
	case 10:
		b := (alAt(raw, lo) | 32)
		if (b == 99) {
			return ciNameMatch(raw, lo, "connection")
		} else if (b == 117) {
			return ciNameMatch(raw, lo, "user-agent")
		} else if (b == 115) {
			return ciNameMatch(raw, lo, "set-cookie")
		} else {
			return nil
		}
	case 12:
		b := (alAt(raw, lo) | 32)
		if (b == 99) {
			return ciNameMatch(raw, lo, "content-type")
		} else if (b == 120) {
			return ciNameMatch(raw, lo, "x-request-id")
		} else {
			return nil
		}
	case 13:
		b := (alAt(raw, lo) | 32)
		if (b == 97) {
			return ciNameMatch(raw, lo, "authorization")
		} else if (b == 99) {
			return ciNameMatch(raw, lo, "cache-control")
		} else {
			return nil
		}
	case 14:
		return ciNameMatch(raw, lo, "content-length")
	case 15:
		b := (alAt(raw, lo) | 32)
		if (b == 97) {
			return ciNameMatch(raw, lo, "accept-encoding")
		} else if (b == 120) {
			return ciNameMatch(raw, lo, "x-forwarded-for")
		} else {
			return nil
		}
	case 17:
		return ciNameMatch(raw, lo, "transfer-encoding")
	default:
		return nil
	}
}

// Returns t if byte b is an RFC 9110 tchar (field-name and method token constituent): ALPHA, DIGIT and
// !#$%&'*+-.^_`|~, tested by byte range so a letter costs two or three compares.
// local
func tcharP(b int64) bool {
	if (b >= 97) {
		return ((b <= 122) || (b == 124) || (b == 126))
	} else if (b >= 65) {
		return ((b <= 90) || (b == 94) || (b == 95) || (b == 96))
	} else if (b >= 48) {
		return (b <= 57)
	} else {
		return ((b == 45) ||
			(b == 46) ||
			(b == 33) ||
			(b == 35) ||
			(b == 36) ||
			(b == 37) ||
			(b == 38) ||
			(b == 39) ||
			(b == 42) ||
			(b == 43))
	}
}

// Returns t if every byte of s[i..n) is a tchar. Letters (OR-ing 0x20 folds exactly A-Z onto a-z) and '-',
// nearly every field-name byte, are tested inline before the full tchar-p class test.
// local
func tokenLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		b := alAt(s, i)
		f := (b | 32)
		return ((((f >= 97) && (f <= 122)) || (b == 45) || alTruthy(tcharP(b))) &&
			alTruthy(tokenLoop(s, alWrap((i + 1)), n)))
	}
}

// Returns t if s[lo..hi) is a non-empty RFC 9110 token.
// local
func tokenRangeP(s string, lo int64, hi int64) bool {
	return ((lo < hi) && alTruthy(tokenLoop(s, lo, hi)))
}

// Validate unknown field names before normalizing; a known name already proves token syntax.
// local
func parseHeaderName(raw string, lo int64, hi int64) *string {
	known := commonHeaderName(raw, lo, hi)
	if alTruthy(known) {
		return known
	} else if alTruthy(tokenRangeP(raw, lo, hi)) {
		return asciiLower(alSub(raw, lo, hi))
	} else {
		return nil
	}
}

// Returns t if s[i..n) has no byte that could split a request line (SP, HTAB, CTL, or DEL).
// local
func atomLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		b := alAt(s, i)
		return ((b <= 32) || (b == 127))
	}()) {
		return nil
	} else {
		return atomLoop(s, alWrap((i + 1)), n)
	}
}

// Returns t if s is non-empty and safe to place between spaces of an HTTP request line or in Host.
func wireAtomP(s string) bool {
	return (stringp(s) && (alLen(s) > 0) && alTruthy(atomLoop(s, 0, alLen(s))))
}

// Returns t if every LF found in s at or after pos is directly preceded by CR.
// local
func lfPairedLoop(s string, pos int64) bool {
	i := bytesFindByte(s, pos, 10)
	if (i < 0) {
		return true
	} else if ((i == 0) || (!(alAt(s, alWrap((i - 1))) == 13))) {
		return nil
	} else {
		return lfPairedLoop(s, alWrap((i + 1)))
	}
}

// Returns t if every CR found in s[pos..n) is directly followed by LF.
// local
func crPairedLoop(s string, pos int64, n int64) bool {
	i := bytesFindByte(s, pos, 13)
	if (i < 0) {
		return true
	} else if ((alWrap((i + 1)) >= n) || (!(alAt(s, alWrap((i + 1))) == 10))) {
		return nil
	} else {
		return crPairedLoop(s, alWrap((i + 1)), n)
	}
}

// Returns t if a request head has no NUL byte and no bare CR or bare LF, so every recipient that
// honors bare LF line ends or NUL truncation sees exactly the same field lines as this parser.
// local
func headFramingOkP(blk string) bool {
	return ((bytesFindByte(blk, 0, 0) < 0) &&
		alTruthy(crPairedLoop(blk, 0, alLen(blk))) &&
		alTruthy(lfPairedLoop(blk, 0)))
}

// Prefixes ", " separators onto duplicate field values given newest-first, yielding arrival order.
// local
func dupChunksLoop(revExtras []string, acc []string) []string {
	if (revExtras == nil) {
		return acc
	} else {
		return dupChunksLoop(alTail(revExtras), alCons(", ", alCons(alHead(revExtras), acc)))
	}
}

// Rewrites each duplicated field in acc to its values joined by ", " in arrival order; Set-Cookie becomes
// a list instead, since a cookie's Expires attribute holds a comma (RFC 9110 5.3).
// local
func mergeDupsLoop(acc HttpHeaders, dups map[string][]string, keys []string) HttpHeaders {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		cur := alGet(acc, k)
		first := func() any { if stringp(cur) { return cur }; return "" }()
		nv := func() any { if alEqual(k, "set-cookie") { return alCons(first, reverse(dups[k])) }; return bytesConcat(alCons(first, dupChunksLoop(dups[k], nil))) }()
		return mergeDupsLoop(alPut(acc, k, nv), dups, alTail(keys))
	}
}

// Parses header lines from raw[pos..n) into a map keyed by interned lowercase names, joining repeated
// fields as merge-dups-loop does. Allocate the duplicate buffer only when a field repeats.
// The first CR must be followed by LF within the range; token and value checks reject bare LF and
// obs-fold. The final field line ends at n because the caller has already found the head delimiter.
// local
func parseHeadersLoop(raw string, pos int64, n int64, acc HttpHeaders, dups *map[string][]string, rejectDupHost bool) *HttpHeaders {
	if (pos >= n) {
		if (dups == nil) {
			return acc
		} else {
			return mergeDupsLoop(acc, dups, mapKeys(dups))
		}
	} else {
		cr := bytesFindByte(raw, pos, 13)
		eol := func() any { if ((cr >= 0) && (cr < n)) { return cr }; return n }()
		nextPos := alWrap((eol + 2))
		if ((eol < n) && ((alWrap((eol + 1)) >= n) || (!(alAt(raw, alWrap((eol + 1))) == 10)))) {
			return nil
		} else if (eol == pos) {
			return parseHeadersLoop(raw, nextPos, n, acc, dups, rejectDupHost)
		} else {
			colon := bytesFindByte(raw, pos, 58)
			k := func() any { if ((colon > pos) && (colon < eol)) { return parseHeaderName(raw, pos, colon) }; return nil }()
			if ((k == nil) || (!(alTruthy(fastNoCtlP(raw, alWrap((colon + 1)), eol))))) {
				return nil
			} else {
				vlo := fastTrimLeft(raw, alWrap((colon + 1)), eol)
				vhi := fastTrimRight(raw, vlo, eol)
				v := func() any {
					if (vlo >= vhi) {
						return ""
					} else if (alEqual(k, "connection") &&
						(alWrap((vhi - vlo)) == 10) &&
						alTruthy(stringEqAt(raw, vlo, "keep-alive"))) {
						return "keep-alive"
					} else if (alEqual(k, "connection") &&
						(alWrap((vhi - vlo)) == 5) &&
						alTruthy(stringEqAt(raw, vlo, "close"))) {
						return "close"
					} else {
						return alSub(raw, vlo, vhi)
					}
				}()
				if (alGet(acc, k) == nil) {
					return parseHeadersLoop(raw, nextPos, n, alPut(acc, k, v), dups, rejectDupHost)
				} else if (alTruthy(rejectDupHost) && alEqual(k, "host")) {
					return nil
				} else {
					extras := func() any { if (dups == nil) { return map[any]any{} }; return dups }()
					return parseHeadersLoop(
						raw,
						nextPos,
						n,
						acc,
						alPut(extras, k, alCons(v, alGet(extras, k))),
						rejectDupHost,
					)
				}
			}
		}
	}
}

// Returns a canonical static method string when raw[lo..hi) matches a common HTTP method.
// local
func internMethod(raw string, lo int64, hi int64) string {
	n := alWrap((hi - lo))
	if ((n == 3) && alTruthy(stringEqAt(raw, lo, "GET"))) {
		return "GET"
	} else if ((n == 4) && alTruthy(stringEqAt(raw, lo, "POST"))) {
		return "POST"
	} else if ((n == 4) && alTruthy(stringEqAt(raw, lo, "HEAD"))) {
		return "HEAD"
	} else if ((n == 3) && alTruthy(stringEqAt(raw, lo, "PUT"))) {
		return "PUT"
	} else if ((n == 6) && alTruthy(stringEqAt(raw, lo, "DELETE"))) {
		return "DELETE"
	} else {
		return alSub(raw, lo, hi)
	}
}

// Returns the canonical static string for common HTTP methods so router dispatch matches by pointer identity.
func httpInternMethod(m string) string {
	if alEqual(m, "GET") {
		return "GET"
	} else if alEqual(m, "POST") {
		return "POST"
	} else if alEqual(m, "HEAD") {
		return "HEAD"
	} else if alEqual(m, "PUT") {
		return "PUT"
	} else if alEqual(m, "DELETE") {
		return "DELETE"
	} else {
		return m
	}
}

// Exported exact RFC 9112 CTL check over s[lo..hi) (cold fallback when inline SWAR check sees non-visible bytes).
func httpNoCtlP(s string, lo int64, hi int64) bool {
	return noCtlLoop(s, lo, hi)
}

// Exported OWS left trim over s[lo..hi) (cold fallback for multi-space or HTAB values).
func httpTrimLeft(s string, lo int64, hi int64) int64 {
	return trimLeftIdx(s, lo, hi)
}

// Exported OWS right trim over s[lo..hi) (cold fallback for trailing OWS values).
func httpTrimRight(s string, lo int64, hi int64) int64 {
	return trimRightIdx(s, lo, hi)
}

// Exported common prefix length over a[i..n) and b[i..n) (cold fallback when last byte of varied value matches).
func httpCommonPrefixLen(a string, b string, i int64, n int64) int64 {
	return commonPrefixLen(a, b, i, n)
}

// Returns a canonical static HTTP version string when raw[lo..hi) matches HTTP/1.1 or HTTP/1.0.
// local
func internVersion(raw string, lo int64, hi int64) string {
	n := alWrap((hi - lo))
	if ((n == 8) && alTruthy(stringEqAt(raw, lo, "HTTP/1.1"))) {
		return "HTTP/1.1"
	} else if ((n == 8) && alTruthy(stringEqAt(raw, lo, "HTTP/1.0"))) {
		return "HTTP/1.0"
	} else {
		return alSub(raw, lo, hi)
	}
}

// Returns t if raw[lo..hi) is "HTTP/1." followed by a single minor-version digit.
// local
func http1VersionRangeP(raw string, lo int64, hi int64) bool {
	return ((alWrap((hi - lo)) == 8) &&
		alTruthy(stringEqAt(raw, lo, "HTTP/1.")) &&
		alTruthy(func() any {
			d := alAt(raw, alWrap((lo + 7)))
			return ((d >= 48) && (d <= 57))
		}()))
}

// Validate the bounded request target while finding its first '?'. Return end when there is no query.
// local
func requestQueryOffset(raw string, pos int64, end int64) int64 {
	if (pos >= end) {
		return end
	} else {
		b := alAt(raw, pos)
		if ((b <= 32) || (b == 127)) {
			return -1
		} else if (b == 63) {
			if alTruthy(atomLoop(raw, alWrap((pos + 1)), end)) {
				return pos
			} else {
				return -1
			}
		} else {
			return requestQueryOffset(raw, alWrap((pos + 1)), end)
		}
	}
}

// Returns old when raw[lo..hi) repeats its bytes, else a fresh copy of that range, so a request target that
// repeats the previous one on the connection shares its string and needs no record update.
// local
func reuseRange(raw string, lo int64, hi int64, old string) string {
	if ((alLen(old) == alWrap((hi - lo))) && alTruthy(stringEqAt(raw, lo, old))) {
		return old
	} else {
		return alSub(raw, lo, hi)
	}
}

// The fixed-width HTTP version places the second space without scanning the target twice.
// Common methods prove their token by matching the literal; other methods still need validation.
// old-path and old-query are the previous request's target parts ("" when none), reused when repeated.
// local
func parseRequestLineRange(raw string, start int64, n int64, oldPath string, oldQuery string) ReqLine {
	known := func() any {
		if alTruthy(stringEqAt(raw, start, "GET ")) {
			return "GET"
		} else if alTruthy(stringEqAt(raw, start, "POST ")) {
			return "POST"
		} else if alTruthy(stringEqAt(raw, start, "HEAD ")) {
			return "HEAD"
		} else if alTruthy(stringEqAt(raw, start, "PUT ")) {
			return "PUT"
		} else {
			return nil
		}
	}()
	sp1 := func() any { if (known == nil) { return bytesFindByte(raw, start, 32) }; return alWrap((start + alLen(known))) }()
	tlo := alWrap((sp1 + 1))
	sp2 := alWrap((n - 9))
	if (!((sp1 > start) &&
		(tlo < sp2) &&
		(alAt(raw, sp2) == 32) &&
		(alTruthy(known) || alTruthy(tokenRangeP(raw, start, sp1))) &&
		alTruthy(http1VersionRangeP(raw, alWrap((sp2 + 1)), n)))) {
		return []any{alSym("err"), "bad request line", "", "", ""}
	} else {
		qidx := requestQueryOffset(raw, tlo, sp2)
		if (qidx < 0) {
			return []any{alSym("err"), "bad request line", "", "", ""}
		} else {
			return []any{
				alSym("ok"),
				func() any { if (known == nil) { return internMethod(raw, start, sp1) }; return known }(),
				reuseRange(raw, tlo, qidx, oldPath),
				func() any { if (qidx == sp2) { return "" }; return reuseRange(raw, alWrap((qidx + 1)), sp2, oldQuery) }(),
				func() any {
					__xar_case_k := alAt(raw, alWrap((n - 1)))
					switch __xar_case_k {
					case 49:
						return "HTTP/1.1"
					case 48:
						return "HTTP/1.0"
					default:
						return alSub(raw, alWrap((sp2 + 1)), n)
					}
				}(),
			}
		}
	}
}

// Returns t if s[lo..hi) is an exact 3-digit HTTP status code in 100..999.
// local
func statusCodeDigitsP(s string, lo int64, hi int64) bool {
	return ((alWrap((hi - lo)) == 3) &&
		alTruthy(func() any {
			d0 := alAt(s, lo)
			d1 := alAt(s, alWrap((lo + 1)))
			d2 := alAt(s, alWrap((lo + 2)))
			return ((d0 >= 49) && (d0 <= 57) && (d1 >= 48) && (d1 <= 57) && (d2 >= 48) && (d2 <= 57))
		}()))
}

// Parses an HTTP/1.x status line strictly into #('ok version status reason) or #('err detail 0 "").
func parseStatusLine(line string) StatusLine {
	n := alLen(line)
	sp1 := bytesFindByte(line, 0, 32)
	if ((sp1 <= 0) || (!(alTruthy(http1VersionRangeP(line, 0, sp1))))) {
		return []any{alSym("err"), "bad status line", 0, ""}
	} else {
		sp2 := bytesFindByte(line, alWrap((sp1 + 1)), 32)
		codeLo := alWrap((sp1 + 1))
		codeHi := func() any { if (sp2 >= 0) { return sp2 }; return n }()
		rlo := func() any { if (sp2 >= 0) { return alWrap((sp2 + 1)) }; return n }()
		if ((!(alTruthy(statusCodeDigitsP(line, codeLo, codeHi)))) ||
			(!(alTruthy(noCtlLoop(line, rlo, n))))) {
			return []any{alSym("err"), "invalid status code", 0, ""}
		} else {
			code := alWrap((alWrap((alWrap((alAt(line, codeLo) - 48)) * 100)) + alWrap((alWrap((alWrap((alAt(line, alWrap((codeLo + 1))) - 48)) * 10)) + alWrap((alAt(line, alWrap((codeLo + 2))) - 48))))))
			return []any{
				alSym("ok"),
				internVersion(line, 0, sp1),
				code,
				func() any { if (rlo < n) { return alSub(line, rlo, n) }; return "" }(),
			}
		}
	}
}

// Scans comma-separated HTTP header tokens in val[pos..n) for an exact case-insensitive match to target-lower.
// local
func headerHasTokenCiLoop(val string, pos int64, n int64, targetLower string) bool {
	if (pos >= n) {
		return nil
	} else {
		comma := bytesFindByte(val, pos, 44)
		segEnd := func() any { if (comma >= 0) { return comma }; return n }()
		lo := trimLeftIdx(val, pos, segEnd)
		hi := trimRightIdx(val, lo, segEnd)
		if alTruthy(eqCiSliceP(val, lo, hi, targetLower)) {
			return true
		} else if (comma < 0) {
			return nil
		} else {
			return headerHasTokenCiLoop(val, alWrap((comma + 1)), n, targetLower)
		}
	}
}

// Returns t if comma-separated HTTP header value val contains exact token target-lower (case-insensitive).
// local
func headerHasTokenCiP(val string, targetLower string) bool {
	return headerHasTokenCiLoop(val, 0, alLen(val), targetLower)
}

// Determines whether an HTTP connection should be kept alive given version and lowercased headers.
// local
func shouldKeepAliveP(version string, headers HttpHeaders) bool {
	conn0 := alGet(headers, "connection")
	conn := func() any { if stringp(conn0) { return conn0 }; return "" }()
	if ((conn == nil) || (alLen(conn) == 0)) {
		return (!(alEqual(version, "HTTP/1.0")))
	} else if (alEqual(conn, "keep-alive") || alEqual(conn, "Keep-Alive")) {
		return true
	} else if (alEqual(conn, "close") || alEqual(conn, "Close")) {
		return nil
	} else if alTruthy(headerHasTokenCiP(conn, "close")) {
		return nil
	} else if alEqual(version, "HTTP/1.0") {
		return headerHasTokenCiP(conn, "keep-alive")
	} else {
		return true
	}
}

// Accepts URI unreserved and sub-delimiter bytes (ALPHA, DIGIT, -._~ and !$&'()*+,;=), tested by byte range;
// duplicate Host lines are rejected separately.
// local
func hostNameByteP(b int64) bool {
	if (b >= 97) {
		return ((b <= 122) || (b == 126))
	} else if (b >= 65) {
		return ((b <= 90) || (b == 95))
	} else if (b >= 48) {
		return ((b <= 57) || (b == 59) || (b == 61))
	} else {
		return ((b == 45) || (b == 46) || (b == 33) || (b == 36) || ((b >= 38) && (b <= 44)))
	}
}

// Validates a URI registered name in place, including well-formed percent escapes.
// local
func hostNameLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		b := alAt(s, i)
		if alTruthy(hostNameByteP(b)) {
			return hostNameLoop(s, alWrap((i + 1)), n)
		} else if (b == 37) {
			return ((alWrap((i + 2)) < n) &&
				(hexDigitVal(alAt(s, alWrap((i + 1)))) >= 0) &&
				(hexDigitVal(alAt(s, alWrap((i + 2)))) >= 0) &&
				alTruthy(hostNameLoop(s, alWrap((i + 3)), n)))
		} else {
			return nil
		}
	}
}

// Checks a URI port's decimal syntax without imposing a machine-integer limit on the grammar.
// local
func hostPortLoop(s string, i int64, n int64) bool {
	return ((i >= n) ||
		alTruthy(func() any {
			b := alAt(s, i)
			return alAnd(
				(b >= 48),
				func() any {
					return alAnd((b <= 57), func() any { return hostPortLoop(s, alWrap((i + 1)), n) })
				},
			)
		}()))
}

// Checks the nonempty address suffix of an IPvFuture literal.
// local
func hostFutureAddressLoop(s string, i int64, end int64) bool {
	return ((i >= end) ||
		alTruthy(func() any {
			b := alAt(s, i)
			return alAnd(
				alOr(hostNameByteP(b), func() any { return (b == 58) }),
				func() any {
					return hostFutureAddressLoop(s, alWrap((i + 1)), end)
				},
			)
		}()))
}

// Checks the hex version before the separating dot in a bracketed IPvFuture literal.
// local
func hostFutureVersionLoop(s string, i int64, end int64) bool {
	return ((i < end) &&
		alTruthy(func() any {
			b := alAt(s, i)
			if (hexDigitVal(b) >= 0) {
				return hostFutureVersionLoop(s, alWrap((i + 1)), end)
			} else if (b == 46) {
				return alAnd(
					(i > 2),
					func() any {
						return alAnd(
							(alWrap((i + 1)) < end),
							func() any {
								return hostFutureAddressLoop(s, alWrap((i + 1)), end)
							},
						)
					},
				)
			} else {
				return nil
			}
		}()))
}

// Reuses TLS's IPv6 parser via exact IP identity matching rather than accepting malformed literals.
// local
func hostIpLiteralP(s string, end int64) bool {
	first := alAt(s, 1)
	if ((first == 86) || (first == 118)) {
		return hostFutureVersionLoop(s, 2, end)
	} else {
		literal := alSub(s, 0, alWrap((end + 1)))
		return ((bytesFindByte(literal, 1, 58) >= 0) &&
			alTruthy(tls.acrTlsHostnameMatch(literal, []any{literal}, "", true)))
	}
}

// Detects an explicit target authority, for which an empty Host field is not valid.
// local
func targetAuthorityP(method string, path string) bool {
	return (alEqual(method, "CONNECT") ||
		((!(alTruthy(startsWithP(path, "/")))) &&
			alTruthy(func() any {
				colon := bytesFindByte(path, 0, 58)
				first := alWrap((colon + 3))
				return alAnd(
					(colon > 0),
					func() any {
						return alAnd(
							stringEqAt(path, colon, "://"),
							func() any {
								return ((first < alLen(path)) && (!(alAt(path, first) == 47)))
							},
						)
					},
				)
			}())))
}

// t when this request's Host value is nonempty and equals the one of pr, the previous request accepted on the
// connection: request-host-ok-p already validated those bytes, and a nonempty value's validity depends on
// them alone, so a client repeating its Host is not validated again on every request.
// local
func hostRepeatsP(pr *HttpParseReq, headers HttpHeaders) bool {
	if (pr == nil) {
		return nil
	} else {
		h := alGet(headers, "host")
		ph := alGet(alGet(pr, alSym(":headers")), "host")
		return (stringp(h) && stringp(ph) && (alLen(h) > 0) && alEqual(h, ph))
	}
}

// Validates the single Host field. HTTP/1.0 may omit it, and a target with no authority
// may carry an explicitly empty value. The header parser has already removed outer OWS.
// local
func requestHostOkP(version string, method string, path string, headers HttpHeaders) bool {
	host := alGet(headers, "host")
	if (!stringp(host)) {
		if (host == nil) {
			return alEqual(version, "HTTP/1.0")
		} else {
			panic("non-exhaustive")
		}
	} else {
		n := alLen(host)
		if (n == 0) {
			return (!(alTruthy(targetAuthorityP(method, path))))
		} else if (alAt(host, 0) == 91) {
			end := bytesFindByte(host, 1, 93)
			after := alWrap((end + 1))
			return ((end > 1) &&
				alTruthy(hostIpLiteralP(host, end)) &&
				((after == n) ||
					((alAt(host, after) == 58) && alTruthy(hostPortLoop(host, alWrap((after + 1)), n)))))
		} else {
			colon := bytesFindByte(host, 0, 58)
			end := func() any { if (colon < 0) { return n }; return colon }()
			return ((end > 0) &&
				alTruthy(hostNameLoop(host, 0, end)) &&
				((end == n) || alTruthy(hostPortLoop(host, alWrap((end + 1)), n))))
		}
	}
}

// Gather loop for read-header-range: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n\r\n".
// local
// !caps: !io
func readHeaderRangeGather(fd int64, parts []string, pending int64, tail string, maxBytes int64, timeoutMs int64) []any {
	if (pending >= alWrap((maxBytes + 4))) {
		return []any{alSym("too-large"), "header too large", 0, 0}
	} else {
		rem := alWrap((alWrap((maxBytes + 4)) - pending))
		want := func() any { if (rem < 4096) { return rem }; return 4096 }()
		chunk := net.acrTcpReadOpt(fd, want, timeoutMs)
		if (chunk == nil) {
			return []any{alSym("timeout"), "header read timeout", 0, 0}
		} else if (alLen(chunk) == 0) {
			if (pending == 0) {
				return []any{alSym("eof"), "clean eof", 0, 0}
			} else {
				return []any{alSym("eof-partial"), "unexpected eof in headers", 0, 0}
			}
		} else {
			probe := func() any { if (alLen(tail) == 0) { return chunk }; return alCat(tail, chunk) }()
			k := stringFind(probe, "\r\n\r\n", 0)
			nextParts := alCons(chunk, parts)
			nextPending := alWrap((pending + alLen(chunk)))
			if (k >= 0) {
				idx := alWrap((alWrap((pending - alLen(tail))) + k))
				if (idx > maxBytes) {
					return []any{alSym("too-large"), "header too large", 0, 0}
				} else {
					return []any{alSym("ok"), dlJoin(nextParts), idx, 0}
				}
			} else {
				return readHeaderRangeGather(fd, nextParts, nextPending, tlsTail(probe, 3), maxBytes, timeoutMs)
			}
		}
	}
}

// Finds the delimiter from a pipeline cursor without copying the head. Multi-chunk reads accumulate
// linearly via chunk lists and join once when "\r\n\r\n" arrives.
// local
// !caps: !io
func readHeaderRange(fd int64, buf string, start int64, maxBytes int64, timeoutMs int64, scanFrom int64) []any {
	blen := alLen(buf)
	pending := alWrap((blen - start))
	idx := func() any { if (pending == 0) { return -1 }; return stringFind(buf, "\r\n\r\n", scanFrom) }()
	if (idx >= 0) {
		if (alWrap((idx - start)) > maxBytes) {
			return []any{alSym("too-large"), "header too large", 0, 0}
		} else {
			return []any{alSym("ok"), buf, idx, start}
		}
	} else if (pending >= alWrap((maxBytes + 4))) {
		return []any{alSym("too-large"), "header too large", 0, 0}
	} else if (pending == 0) {
		return readHeaderRangeGather(fd, nil, 0, "", maxBytes, timeoutMs)
	} else {
		head := func() any { if (start == 0) { return buf }; return alSub(buf, start, blen) }()
		return readHeaderRangeGather(fd, []any{head}, pending, tlsTail(head, 3), maxBytes, timeoutMs)
	}
}

// Extracts the body or pipeline bytes after the delimiter, sharing the empty string when possible.
// local
func afterHeader(buf string, idx int64) string {
	start := alWrap((idx + 4))
	n := alLen(buf)
	if (start == n) {
		return ""
	} else {
		return alSub(buf, start, n)
	}
}

// Materializes both parts for consumers that need an independent header string.
// !caps: !io
func readHeaderBlock(fd int64, buf string, maxBytes int64, timeoutMs int64, scanFrom int64) RdRes {
	hr := readHeaderRange(fd, buf, 0, maxBytes, timeoutMs, scanFrom)
	if alEq(alAt(hr, 0), alSym("ok")) {
		return []any{alSym("ok"), alSub(alAt(hr, 1), 0, alAt(hr, 2)), afterHeader(alAt(hr, 1), alAt(hr, 2))}
	} else {
		return []any{alAt(hr, 0), alAt(hr, 1), ""}
	}
}

// Reads remaining bytes into reversed chunk list until exactly want bytes are collected.
// local
// !caps: !io
func readExactLoop(fd int64, want int64, got int64, timeoutMs int64, chunks []string) RdRes {
	if (got >= want) {
		return []any{alSym("ok"), bytesConcat(reverse(chunks)), ""}
	} else {
		rem := alWrap((want - got))
		ask := func() any { if (rem < 16384) { return rem }; return 16384 }()
		chunk := net.acrTcpReadOpt(fd, ask, timeoutMs)
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return []any{alSym("err"), "unexpected eof or timeout reading body", ""}
		} else {
			return readExactLoop(fd, want, alWrap((got + alLen(chunk))), timeoutMs, alCons(chunk, chunks))
		}
	}
}

// Reads exactly want bytes starting from buf then fd, returning #('ok body rest-buf) or #('err detail "").
// local
// !caps: !io
func readExactBody(fd int64, buf string, want int64, timeoutMs int64) RdRes {
	blen := alLen(buf)
	if (want <= 0) {
		return []any{alSym("ok"), "", buf}
	} else if (blen >= want) {
		return []any{alSym("ok"), alSub(buf, 0, want), alSub(buf, want, blen)}
	} else if (blen == 0) {
		return readExactLoop(fd, want, 0, timeoutMs, nil)
	} else {
		return readExactLoop(fd, want, blen, timeoutMs, []any{buf})
	}
}

// Gather loop for read-line-crlf: accumulates chunks in O(N) and probes only (tail + chunk) for "\r\n".
// local
// !caps: !io
func readLineCrlfGather(fd int64, parts []string, total int64, tail string, maxLine int64, timeoutMs int64) RdRes {
	if (total >= alWrap((maxLine + 2))) {
		return []any{alSym("err"), "line too long", ""}
	} else {
		rem := alWrap((alWrap((maxLine + 2)) - total))
		want := func() any { if (rem < 1024) { return rem }; return 1024 }()
		chunk := net.acrTcpReadOpt(fd, want, timeoutMs)
		if ((chunk == nil) || (alLen(chunk) == 0)) {
			return []any{alSym("err"), "unexpected eof or timeout reading line", ""}
		} else {
			probe := func() any { if (alLen(tail) == 0) { return chunk }; return alCat(tail, chunk) }()
			k := stringFind(probe, "\r\n", 0)
			nextParts := alCons(chunk, parts)
			nextTotal := alWrap((total + alLen(chunk)))
			if (k >= 0) {
				idx := alWrap((alWrap((total - alLen(tail))) + k))
				if (idx > maxLine) {
					return []any{alSym("err"), "line too long", ""}
				} else {
					joined := dlJoin(nextParts)
					return []any{alSym("ok"), alSub(joined, 0, idx), alSub(joined, alWrap((idx + 2)), alLen(joined))}
				}
			} else {
				return readLineCrlfGather(fd, nextParts, nextTotal, tlsTail(probe, 1), maxLine, timeoutMs)
			}
		}
	}
}

// Reads bytes until "\r\n" (bounded by max-line), returning #('ok line rest-buf) or #('err detail "").
// local
// !caps: !io
func readLineCrlf(fd int64, buf string, maxLine int64, timeoutMs int64, scanFrom int64) RdRes {
	idx := stringFind(buf, "\r\n", scanFrom)
	if (idx >= 0) {
		if (idx > maxLine) {
			return []any{alSym("err"), "line too long", ""}
		} else {
			return []any{alSym("ok"), alSub(buf, 0, idx), alSub(buf, alWrap((idx + 2)), alLen(buf))}
		}
	} else {
		blen := alLen(buf)
		if (blen >= alWrap((maxLine + 2))) {
			return []any{alSym("err"), "line too long", ""}
		} else if (blen == 0) {
			return readLineCrlfGather(fd, nil, 0, "", maxLine, timeoutMs)
		} else {
			return readLineCrlfGather(fd, []any{buf}, blen, tlsTail(buf, 1), maxLine, timeoutMs)
		}
	}
}

// Validates one non-empty chunked trailer line (RFC 9112 7.1.2): token name before ':',
// no CTL bytes in value, and no forbidden framing/routing fields (Content-Length, Transfer-Encoding, Host).
// local
func trailerLineOkP(line string) bool {
	n := alLen(line)
	colon := bytesFindByte(line, 0, 58)
	return ((colon > 0) &&
		alTruthy(tokenRangeP(line, 0, colon)) &&
		alTruthy(noCtlLoop(line, alWrap((colon + 1)), n)) &&
		(!(alTruthy(eqCiSliceP(line, 0, colon, "content-length")))) &&
		(!(alTruthy(eqCiSliceP(line, 0, colon, "transfer-encoding")))) &&
		(!(alTruthy(eqCiSliceP(line, 0, colon, "host")))))
}

// Consumes trailing chunked headers until an empty CRLF line, returning #('ok "" rest-buf) or #('err detail "").
// Rejects non-header, obs-fold, CTL-bearing, or forbidden framing trailer lines.
// local
// !caps: !io
func consumeTrailers(fd int64, buf string, timeoutMs int64, maxLines int64) RdRes {
	if (maxLines <= 0) {
		return []any{alSym("err"), "too many trailer lines", ""}
	} else {
		lr := readLineCrlf(fd, buf, 8192, timeoutMs, 0)
		if (!(alEq(alAt(lr, 0), alSym("ok")))) {
			return lr
		} else {
			line := alAt(lr, 1)
			rest := alAt(lr, 2)
			if (alLen(line) == 0) {
				return []any{alSym("ok"), "", rest}
			} else if (!alTruthy(trailerLineOkP(line))) {
				return []any{alSym("err"), "invalid trailer line", ""}
			} else {
				return consumeTrailers(fd, rest, timeoutMs, alWrap((maxLines - 1)))
			}
		}
	}
}

// Packed initial chunked amplification budget: (65536 chunks << 20) | 65536 cumulative extension bytes.
// local
func chunkBudgetInit() int64 {
	return 68719542272
}

// Reads HTTP/1.1 chunked body from buf[pos..) and fd in O(wire) time with packed chunk-count (<= 65536) and
// cumulative extension-byte (<= 64 KiB) bounds; advances cursor pos in place without copying the unread remainder.
// local
// !caps: !io
func readChunkedBounded(fd int64, buf string, pos int64, maxBody int64, timeoutMs int64, total int64, budget int64, parts []string) RdRes {
	blen := alLen(buf)
	eol := stringFind(buf, "\r\n", pos)
	if (eol < 0) {
		lr := readLineCrlf(
			fd,
			func() any { if (pos == 0) { return buf }; return alSub(buf, pos, blen) }(),
			1024,
			timeoutMs,
			0,
		)
		if (!(alEq(alAt(lr, 0), alSym("ok")))) {
			return lr
		} else {
			return readChunkedBounded(
				fd,
				alCat(alAt(lr, 1), "\r\n", alAt(lr, 2)),
				0,
				maxBody,
				timeoutMs,
				total,
				budget,
				parts,
			)
		}
	} else if (alWrap((eol - pos)) > 1024) {
		return []any{alSym("err"), "line too long", ""}
	} else {
		pos1 := alWrap((eol + 2))
		chunksLeft := alShr(budget, 20)
		extLeft := (budget & 1048575)
		sz, elen := parseHexIntExtRange(buf, pos, eol)
		if (sz < 0) {
			return []any{alSym("err"), "invalid chunk size", ""}
		} else if (elen > extLeft) {
			return []any{alSym("err"), "chunk extensions too large", ""}
		} else if (sz == 0) {
			tr := consumeTrailers(
				fd,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				timeoutMs,
				64,
			)
			if (!(alEq(alAt(tr, 0), alSym("ok")))) {
				return tr
			} else {
				return []any{alSym("ok"), bytesConcat(reverse(parts)), alAt(tr, 2)}
			}
		} else if (chunksLeft <= 0) {
			return []any{alSym("err"), "too many chunks", ""}
		} else if (sz > alWrap((1152921504606846973 - total))) {
			return []any{alSym("err"), "chunk size overflow", ""}
		} else if (sz > alWrap((maxBody - total))) {
			return []any{alSym("body-too-large"), "chunked body too large", ""}
		} else if ((alWrap((blen - pos1)) >= 2) && (sz <= alWrap((alWrap((blen - pos1)) - 2)))) {
			dend := alWrap((pos1 + sz))
			if ((alAt(buf, dend) == 13) && (alAt(buf, alWrap((dend + 1))) == 10)) {
				return readChunkedBounded(
					fd,
					buf,
					alWrap((dend + 2)),
					maxBody,
					timeoutMs,
					alWrap((total + sz)),
					alWrap((alWrap((budget - 1048576)) - elen)),
					alCons(alSub(buf, pos1, dend), parts),
				)
			} else {
				return []any{alSym("err"), "missing chunk CRLF", ""}
			}
		} else {
			br := readExactBody(
				fd,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				alWrap((sz + 2)),
				timeoutMs,
			)
			if (!(alEq(alAt(br, 0), alSym("ok")))) {
				return br
			} else {
				chunkWire := alAt(br, 1)
				if (!(alTruthy(stringEqAt(chunkWire, sz, "\r\n")))) {
					return []any{alSym("err"), "missing chunk CRLF", ""}
				} else {
					return readChunkedBounded(
						fd,
						alAt(br, 2),
						0,
						maxBody,
						timeoutMs,
						alWrap((total + sz)),
						alWrap((alWrap((budget - 1048576)) - elen)),
						alCons(alSub(chunkWire, 0, sz), parts),
					)
				}
			}
		}
	}
}

// Reads HTTP/1.1 chunked transfer-encoded body chunks, returning #('ok body rest-buf),
// #('body-too-large detail ""), or #('err detail ""). Checks 61-bit sum wrap before max-body - total.
// local
// !caps: !io
func readChunkedLoop(fd int64, buf string, maxBody int64, timeoutMs int64, total int64, parts []string) RdRes {
	return readChunkedBounded(fd, buf, 0, maxBody, timeoutMs, total, chunkBudgetInit(), parts)
}

// Reads all remaining bytes from fd until clean EOF, allowing up to max-body bytes inclusively.
// !caps: !io
func readUntilEofLoop(fd int64, maxBody int64, timeoutMs int64, total int64, chunks []string) RdRes {
	if (total > maxBody) {
		return []any{alSym("err"), "body too large", ""}
	} else {
		rem := alWrap((maxBody - total))
		ask := func() any { if (rem < 16383) { return alWrap((rem + 1)) }; return 16384 }()
		chunk := net.acrTcpReadOpt(fd, ask, timeoutMs)
		if (chunk == nil) {
			return []any{alSym("err"), "timeout reading body", ""}
		} else if (alLen(chunk) == 0) {
			return []any{alSym("ok"), bytesConcat(reverse(chunks)), ""}
		} else if (alLen(chunk) > rem) {
			return []any{alSym("err"), "body too large", ""}
		} else {
			return readUntilEofLoop(fd, maxBody, timeoutMs, alWrap((total + alLen(chunk))), alCons(chunk, chunks))
		}
	}
}

// Splits buf at the header delimiter offset idx, refusing a header block longer than max-bytes.
// local
func tlsHeaderSplit(conn tls.Tlsconnection, buf string, idx int64, maxBytes int64) TlsHdrRes {
	if (idx > maxBytes) {
		return TlsHdrErr{Conn: conn, Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		after := alWrap((idx + 4))
		blen := alLen(buf)
		return TlsHdrOk{Conn: conn, Block: alSub(buf, 0, idx), Rest: func() any { if (after == blen) { return "" }; return alSub(buf, after, blen) }()}
	}
}

// Reads bytes over TLS until "\r\n\r\n" is found (bounded by max-bytes), returning TlsHdrRes.
// !caps: !io
func tlsReadHeaderBlock(conn tls.Tlsconnection, buf string, maxBytes int64, timeoutMs int64, scanFrom int64) TlsHdrRes {
	blen := alLen(buf)
	idx := func() any { if (blen == 0) { return -1 }; return stringFind(buf, "\r\n\r\n", scanFrom) }()
	if (idx >= 0) {
		return tlsHeaderSplit(conn, buf, idx, maxBytes)
	} else if (blen >= alWrap((maxBytes + 4))) {
		return TlsHdrErr{Conn: conn, Tag: alSym("too-large"), Detail: "header too large"}
	} else {
		g := tlsGatherDelim(
			conn,
			func() any { if (blen == 0) { return nil }; return []any{buf} }(),
			blen,
			tlsTail(buf, 3),
			"\r\n\r\n",
			alWrap((maxBytes + 4)),
			timeoutMs,
		)
		tag := alAt(g, 0)
		c1 := alAt(g, 1)
		if alEq(tag, alSym("ok")) {
			return tlsHeaderSplit(c1, alAt(g, 2), alAt(g, 3), maxBytes)
		} else if alEq(tag, alSym("cap")) {
			return TlsHdrErr{Conn: c1, Tag: alSym("too-large"), Detail: "header too large"}
		} else if alEq(tag, alSym("timeout")) {
			return TlsHdrErr{Conn: c1, Tag: alSym("timeout"), Detail: "header read timeout"}
		} else if (alAt(g, 3) == 0) {
			return TlsHdrErr{Conn: c1, Tag: alSym("eof"), Detail: "clean eof"}
		} else {
			return TlsHdrErr{Conn: c1, Tag: alSym("eof-partial"), Detail: "unexpected eof in headers"}
		}
	}
}

// Reads remaining TLS bytes into reversed chunk list until at least want bytes are collected.
// local
// !caps: !io
func tlsReadExactLoop(conn tls.Tlsconnection, want int64, got int64, timeoutMs int64, chunks []string) TlsBufRes {
	if (got >= want) {
		joined := bytesConcat(reverse(chunks))
		jlen := alLen(joined)
		return TlsBufOk{Conn: conn, Data: alSub(joined, 0, want), Rest: func() any { if (jlen == want) { return "" }; return alSub(joined, want, jlen) }()}
	} else {
		rd := tlsReadChunk(conn, timeoutMs)
		if (rd == nil) {
			return TlsBufErr{Conn: conn, Detail: "unexpected eof or timeout reading body"}
		} else if (alLen(alTail(rd)) == 0) {
			return TlsBufErr{Conn: alHead(rd), Detail: "unexpected eof reading body"}
		} else {
			return tlsReadExactLoop(
				alHead(rd),
				want,
				alWrap((got + alLen(alTail(rd)))),
				timeoutMs,
				alCons(alTail(rd), chunks),
			)
		}
	}
}

// Reads exactly want bytes starting from buf then TLS connection conn, preserving excess bytes.
// !caps: !io
func tlsReadExactBody(conn tls.Tlsconnection, buf string, want int64, timeoutMs int64) TlsBufRes {
	blen := alLen(buf)
	if (want <= 0) {
		return TlsBufOk{Conn: conn, Data: "", Rest: buf}
	} else if (blen >= want) {
		return TlsBufOk{Conn: conn, Data: alSub(buf, 0, want), Rest: alSub(buf, want, blen)}
	} else if (blen == 0) {
		return tlsReadExactLoop(conn, want, 0, timeoutMs, nil)
	} else {
		return tlsReadExactLoop(conn, want, blen, timeoutMs, []any{buf})
	}
}

// Splits buf at the CRLF offset idx, refusing a line longer than max-line.
// local
func tlsLineSplit(conn tls.Tlsconnection, buf string, idx int64, maxLine int64) TlsBufRes {
	if (idx > maxLine) {
		return TlsBufErr{Conn: conn, Detail: "line too long"}
	} else {
		return TlsBufOk{Conn: conn, Data: alSub(buf, 0, idx), Rest: alSub(buf, alWrap((idx + 2)), alLen(buf))}
	}
}

// Reads bytes over TLS until "\r\n" (bounded by max-line), returning TlsBufRes.
// local
// !caps: !io
func tlsReadLineCrlf(conn tls.Tlsconnection, buf string, maxLine int64, timeoutMs int64, scanFrom int64) TlsBufRes {
	idx := stringFind(buf, "\r\n", scanFrom)
	blen := alLen(buf)
	if (idx >= 0) {
		return tlsLineSplit(conn, buf, idx, maxLine)
	} else if (blen >= alWrap((maxLine + 2))) {
		return TlsBufErr{Conn: conn, Detail: "line too long"}
	} else {
		g := tlsGatherDelim(
			conn,
			func() any { if (blen == 0) { return nil }; return []any{buf} }(),
			blen,
			tlsTail(buf, 1),
			"\r\n",
			alWrap((maxLine + 2)),
			timeoutMs,
		)
		tag := alAt(g, 0)
		c1 := alAt(g, 1)
		if alEq(tag, alSym("ok")) {
			return tlsLineSplit(c1, alAt(g, 2), alAt(g, 3), maxLine)
		} else if alEq(tag, alSym("cap")) {
			return TlsBufErr{Conn: c1, Detail: "line too long"}
		} else if alEq(tag, alSym("timeout")) {
			return TlsBufErr{Conn: c1, Detail: "unexpected eof or timeout reading line"}
		} else {
			return TlsBufErr{Conn: c1, Detail: "unexpected eof reading line"}
		}
	}
}

// Consumes trailing chunked headers over TLS until an empty CRLF line.
// local
// !caps: !io
func tlsConsumeTrailers(conn tls.Tlsconnection, buf string, timeoutMs int64, maxLines int64) TlsBufRes {
	if (maxLines <= 0) {
		return TlsBufErr{Conn: conn, Detail: "too many trailer lines"}
	} else {
		__xar_m := tlsReadLineCrlf(conn, buf, 8192, timeoutMs, 0)
		if __xar_v, ok := __xar_m.(TlsBufErr); ok {
			c1 := __xar_v.Conn
			_ = c1
			msg := __xar_v.Detail
			_ = msg
			return TlsBufErr{Conn: c1, Detail: msg}
		}
		if __xar_v, ok := __xar_m.(TlsBufTooLarge); ok {
			c1 := __xar_v.Conn
			_ = c1
			msg := __xar_v.Detail
			_ = msg
			return TlsBufTooLarge{Conn: c1, Detail: msg}
		}
		if __xar_v, ok := __xar_m.(TlsBufOk); ok {
			c1 := __xar_v.Conn
			_ = c1
			line := __xar_v.Data
			_ = line
			rest := __xar_v.Rest
			_ = rest
			if (alLen(line) == 0) {
				return TlsBufOk{Conn: c1, Data: "", Rest: rest}
			} else if (!alTruthy(trailerLineOkP(line))) {
				return TlsBufErr{Conn: c1, Detail: "invalid trailer line"}
			} else {
				return tlsConsumeTrailers(c1, rest, timeoutMs, alWrap((maxLines - 1)))
			}
		}
		panic("non-exhaustive")
	}
}

// Reads HTTP/1.1 chunked body over TLS 1.3 from buf[pos..) in O(wire) time with packed chunk-count and
// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
// local
// !caps: !io
func tlsReadChunkedBounded(conn tls.Tlsconnection, buf string, pos int64, maxBody int64, timeoutMs int64, total int64, budget int64, parts []string) TlsBufRes {
	blen := alLen(buf)
	eol := stringFind(buf, "\r\n", pos)
	if (eol < 0) {
		__xar_m := tlsReadLineCrlf(
			conn,
			func() any { if (pos == 0) { return buf }; return alSub(buf, pos, blen) }(),
			1024,
			timeoutMs,
			0,
		)
		if __xar_v, ok := __xar_m.(TlsBufErr); ok {
			c1 := __xar_v.Conn
			_ = c1
			msg := __xar_v.Detail
			_ = msg
			return TlsBufErr{Conn: c1, Detail: msg}
		}
		if __xar_v, ok := __xar_m.(TlsBufTooLarge); ok {
			c1 := __xar_v.Conn
			_ = c1
			msg := __xar_v.Detail
			_ = msg
			return TlsBufTooLarge{Conn: c1, Detail: msg}
		}
		if __xar_v, ok := __xar_m.(TlsBufOk); ok {
			c1 := __xar_v.Conn
			_ = c1
			szLine := __xar_v.Data
			_ = szLine
			buf1 := __xar_v.Rest
			_ = buf1
			return tlsReadChunkedBounded(
				c1,
				alCat(szLine, "\r\n", buf1),
				0,
				maxBody,
				timeoutMs,
				total,
				budget,
				parts,
			)
		}
		panic("non-exhaustive")
	} else if (alWrap((eol - pos)) > 1024) {
		return TlsBufErr{Conn: conn, Detail: "line too long"}
	} else {
		pos1 := alWrap((eol + 2))
		chunksLeft := alShr(budget, 20)
		extLeft := (budget & 1048575)
		sz, elen := parseHexIntExtRange(buf, pos, eol)
		if (sz < 0) {
			return TlsBufErr{Conn: conn, Detail: "invalid chunk size"}
		} else if (elen > extLeft) {
			return TlsBufErr{Conn: conn, Detail: "chunk extensions too large"}
		} else if (sz == 0) {
			__xar_m := tlsConsumeTrailers(
				conn,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				timeoutMs,
				64,
			)
			if __xar_v, ok := __xar_m.(TlsBufErr); ok {
				c2 := __xar_v.Conn
				_ = c2
				msg := __xar_v.Detail
				_ = msg
				return TlsBufErr{Conn: c2, Detail: msg}
			}
			if __xar_v, ok := __xar_m.(TlsBufTooLarge); ok {
				c2 := __xar_v.Conn
				_ = c2
				msg := __xar_v.Detail
				_ = msg
				return TlsBufTooLarge{Conn: c2, Detail: msg}
			}
			if __xar_v, ok := __xar_m.(TlsBufOk); ok {
				c2 := __xar_v.Conn
				_ = c2
				rest := __xar_v.Rest
				_ = rest
				return TlsBufOk{Conn: c2, Data: bytesConcat(reverse(parts)), Rest: rest}
			}
			panic("non-exhaustive")
		} else if (chunksLeft <= 0) {
			return TlsBufErr{Conn: conn, Detail: "too many chunks"}
		} else if (sz > alWrap((1152921504606846973 - total))) {
			return TlsBufErr{Conn: conn, Detail: "chunk size overflow"}
		} else if (sz > alWrap((maxBody - total))) {
			return TlsBufTooLarge{Conn: conn, Detail: "chunked body too large"}
		} else if ((alWrap((blen - pos1)) >= 2) && (sz <= alWrap((alWrap((blen - pos1)) - 2)))) {
			dend := alWrap((pos1 + sz))
			if ((alAt(buf, dend) == 13) && (alAt(buf, alWrap((dend + 1))) == 10)) {
				return tlsReadChunkedBounded(
					conn,
					buf,
					alWrap((dend + 2)),
					maxBody,
					timeoutMs,
					alWrap((total + sz)),
					alWrap((alWrap((budget - 1048576)) - elen)),
					alCons(alSub(buf, pos1, dend), parts),
				)
			} else {
				return TlsBufErr{Conn: conn, Detail: "missing chunk CRLF"}
			}
		} else {
			__xar_m := tlsReadExactBody(
				conn,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				alWrap((sz + 2)),
				timeoutMs,
			)
			if __xar_v, ok := __xar_m.(TlsBufErr); ok {
				c2 := __xar_v.Conn
				_ = c2
				msg := __xar_v.Detail
				_ = msg
				return TlsBufErr{Conn: c2, Detail: msg}
			}
			if __xar_v, ok := __xar_m.(TlsBufTooLarge); ok {
				c2 := __xar_v.Conn
				_ = c2
				msg := __xar_v.Detail
				_ = msg
				return TlsBufTooLarge{Conn: c2, Detail: msg}
			}
			if __xar_v, ok := __xar_m.(TlsBufOk); ok {
				c2 := __xar_v.Conn
				_ = c2
				chunkWire := __xar_v.Data
				_ = chunkWire
				buf2 := __xar_v.Rest
				_ = buf2
				if (!(alTruthy(stringEqAt(chunkWire, sz, "\r\n")))) {
					return TlsBufErr{Conn: c2, Detail: "missing chunk CRLF"}
				} else {
					return tlsReadChunkedBounded(
						c2,
						buf2,
						0,
						maxBody,
						timeoutMs,
						alWrap((total + sz)),
						alWrap((alWrap((budget - 1048576)) - elen)),
						alCons(alSub(chunkWire, 0, sz), parts),
					)
				}
			}
			panic("non-exhaustive")
		}
	}
}

// Reads HTTP/1.1 chunked transfer-encoded body chunks over TLS 1.3.
// Checks 61-bit sum wrap before max-body - total and distinguishes body-too-large (413) from parse errors.
// !caps: !io
func tlsReadChunkedLoop(conn tls.Tlsconnection, buf string, maxBody int64, timeoutMs int64, total int64, parts []string) TlsBufRes {
	return tlsReadChunkedBounded(conn, buf, 0, maxBody, timeoutMs, total, chunkBudgetInit(), parts)
}

// Reads all remaining TLS application data until authenticated close_notify EOF, allowing up to max-body bytes inclusively.
// !caps: !io
func tlsReadUntilEofLoop(conn tls.Tlsconnection, maxBody int64, timeoutMs int64, total int64, chunks []string) TlsBufRes {
	if (total > maxBody) {
		return TlsBufTooLarge{Conn: conn, Detail: "body too large"}
	} else {
		rd := tlsReadChunk(conn, timeoutMs)
		if (rd == nil) {
			return TlsBufErr{Conn: conn, Detail: "timeout reading body"}
		} else if (alLen(alTail(rd)) == 0) {
			return TlsBufOk{Conn: alHead(rd), Data: bytesConcat(reverse(chunks)), Rest: ""}
		} else {
			c1 := alHead(rd)
			d1 := alTail(rd)
			if (alLen(d1) > alWrap((maxBody - total))) {
				return TlsBufTooLarge{Conn: c1, Detail: "body too large"}
			} else {
				return tlsReadUntilEofLoop(c1, maxBody, timeoutMs, alWrap((total + alLen(d1))), alCons(d1, chunks))
			}
		}
	}
}

// A byte source of the -dl readers: a plain TCP fd, or a TLS 1.3 connection threaded through every read.
type DlSrc interface {
	isDlSrc()
}

type DlFd struct {
	Fd int64
}

func (DlFd) isDlSrc() {}

type DlTls struct {
	Conn tls.Tlsconnection
}

func (DlTls) isDlSrc() {}

// -dl reader result: tag 'ok, 'timeout, 'too-large, 'eof / 'err (nothing read), 'eof-partial / 'err-partial, or
// 'bad (malformed framing); the bytes read (or a detail), the bytes buffered past them, and the latest source.
type DlRes struct {
	Tag AlSym
	Data string
	Rest string
	Src DlSrc
}

func makeDlres(tag AlSym, data string, rest string, src DlSrc) DlRes {
	return DlRes{Tag: tag, Data: data, Rest: rest, Src: src}
}

// Milliseconds left before the monotonic deadline dl-ns (0 once it passed).
// !caps: !io
func dlLeftMs(dlNs int64) int64 {
	rem := alWrap((dlNs - net.acrMonotonicNs()))
	if (rem <= 0) {
		return 0
	} else {
		return alWrap(alDiv(alWrap((rem + 999999)), 1000000))
	}
}

// Plain socket reads may resume after a one-second slice, but early failures are terminal.
// local
// !caps: !io
func dlReadFd(s DlSrc, fd int64, want int64, dl int64) []any {
	left := dlLeftMs(dl)
	w := func() any { if (left > 1000) { return 1000 }; return left }()
	slack := func() any { if (w < 40) { return alWrap(alDiv(alWrap((w + 1)), 2)) }; return 20 }()
	t0 := net.acrMonotonicNs()
	r := func() any { if (left <= 0) { return nil }; return net.acrTcpReadOpt(fd, want, w) }()
	if (!(r == nil)) {
		return []any{alSym("ok"), s, r}
	} else if (left <= 0) {
		return []any{alSym("timeout"), s, ""}
	} else if (alWrap((net.acrMonotonicNs() - t0)) < alWrap((alWrap((w - slack)) * 1000000))) {
		return []any{alSym("err"), s, ""}
	} else if (dlLeftMs(dl) <= 0) {
		return []any{alSym("timeout"), s, ""}
	} else {
		return dlReadFd(s, fd, want, dl)
	}
}

// A TLS read claims its state and closes on failure, so it gets the full remaining deadline exactly once.
// local
// !caps: !io
func dlRead(s DlSrc, want int64, dl int64) []any {
	__xar_m := s
	if __xar_v, ok := __xar_m.(DlFd); ok {
		fd := __xar_v.Fd
		_ = fd
		return dlReadFd(s, fd, want, dl)
	}
	if __xar_v, ok := __xar_m.(DlTls); ok {
		c := __xar_v.Conn
		_ = c
		r := tlsReadChunkDl(c, dl)
		return []any{alAt(r, 0), DlTls{Conn: alAt(r, 1)}, alAt(r, 2)}
	}
	panic("non-exhaustive")
}

// DlRes for a failed dl-read: 'timeout, or err-tag for any other failure.
// local
func dlFail(rd []any, errTag AlSym) DlRes {
	return makeDlres(
		func() any { if alEq(alAt(rd, 0), alSym("timeout")) { return alSym("timeout") }; return errTag }(),
		"read failed",
		"",
		alAt(rd, 1),
	)
}

// Joined reversed pieces.
// local
func dlJoin(parts []string) string {
	if (alTail(parts) == nil) {
		if (parts == nil) {
			return ""
		} else {
			return alHead(parts)
		}
	} else {
		return bytesConcat(reverse(parts))
	}
}

// Bytes from buf then s until delim, the cap checked as bytes arrive: 'ok with the bytes before delim and the rest,
// 'too-large once cap bytes hold no delimiter or it starts beyond cap (no byte after it is ever parsed).
// !caps: !io
func readHeaderRangeDl(s DlSrc, buf string, delim string, cap_2 int64, dl int64) DlRes {
	k := stringFind(buf, delim, 0)
	if (k > cap_2) {
		return makeDlres(alSym("too-large"), "head too large", "", s)
	} else if (k >= 0) {
		return makeDlres(alSym("ok"), alSub(buf, 0, k), alSub(buf, alWrap((k + alLen(delim))), alLen(buf)), s)
	} else if (alLen(buf) >= alWrap((cap_2 + alLen(delim)))) {
		return makeDlres(alSym("too-large"), "head too large", "", s)
	} else {
		return delimDlLoop(
			s,
			func() any { if alEqual(buf, "") { return nil }; return []any{buf} }(),
			alLen(buf),
			tlsTail(buf, alWrap((alLen(delim) - 1))),
			delim,
			cap_2,
			dl,
		)
	}
}

// Gather loop of read-header-range-dl: searches only each new read and the tail before it.
// local
// !caps: !io
func delimDlLoop(s DlSrc, parts []string, total int64, tail string, delim string, cap_2 int64, dl int64) DlRes {
	rd := dlRead(s, 4096, dl)
	if (!(alEq(alAt(rd, 0), alSym("ok")))) {
		return dlFail(
			rd,
			func() any { if (total == 0) { return alSym("err") }; return alSym("err-partial") }(),
		)
	} else if (alLen(alAt(rd, 2)) == 0) {
		return makeDlres(
			func() any { if (total == 0) { return alSym("eof") }; return alSym("eof-partial") }(),
			"eof",
			"",
			alAt(rd, 1),
		)
	} else {
		d := alAt(rd, 2)
		probe := alCat(tail, d)
		k := stringFind(probe, delim, 0)
		n := alWrap((total + alLen(d)))
		if (k >= 0) {
			return readHeaderRangeDl(alAt(rd, 1), dlJoin(alCons(d, parts)), delim, cap_2, dl)
		} else if (n >= alWrap((cap_2 + alLen(delim)))) {
			return makeDlres(alSym("too-large"), "head too large", "", alAt(rd, 1))
		} else {
			return delimDlLoop(
				alAt(rd, 1),
				alCons(d, parts),
				n,
				tlsTail(probe, alWrap((alLen(delim) - 1))),
				delim,
				cap_2,
				dl,
			)
		}
	}
}

// Exactly want bytes from buf then s before dl: 'ok bytes rest, or 'timeout / 'err-partial / 'eof-partial.
// !caps: !io
func readExactLoopDl(s DlSrc, buf string, want int64, dl int64) DlRes {
	if (alLen(buf) >= want) {
		return makeDlres(alSym("ok"), alSub(buf, 0, want), alSub(buf, want, alLen(buf)), s)
	} else {
		return exactDlLoop(s, []any{buf}, alLen(buf), want, dl)
	}
}

// Read loop of read-exact-loop-dl over reversed pieces (no quadratic copying).
// local
// !caps: !io
func exactDlLoop(s DlSrc, parts []string, got int64, want int64, dl int64) DlRes {
	if (got >= want) {
		return readExactLoopDl(s, dlJoin(parts), want, dl)
	} else {
		rd := dlRead(
			s,
			func() any { if (alWrap((want - got)) < 16384) { return alWrap((want - got)) }; return 16384 }(),
			dl,
		)
		if (!(alEq(alAt(rd, 0), alSym("ok")))) {
			return dlFail(rd, alSym("err-partial"))
		} else if (alLen(alAt(rd, 2)) == 0) {
			return makeDlres(alSym("eof-partial"), "eof in body", "", alAt(rd, 1))
		} else {
			return exactDlLoop(
				alAt(rd, 1),
				alCons(alAt(rd, 2), parts),
				alWrap((got + alLen(alAt(rd, 2)))),
				want,
				dl,
			)
		}
	}
}

// One CRLF-terminated line of at most max-line bytes before dl.
// !caps: !io
func readLineCrlfDl(s DlSrc, buf string, maxLine int64, dl int64) DlRes {
	r := readHeaderRangeDl(s, buf, "\r\n", maxLine, dl)
	if alEq(dlresTag(r), alSym("too-large")) {
		return makeDlres(alSym("bad"), "line too long", "", dlresSrc(r))
	} else {
		return r
	}
}

// Chunked trailer lines until the empty line (each checked by trailer-line-ok-p, at most n lines).
// local
// !caps: !io
func trailersDl(s DlSrc, buf string, dl int64, n int64) DlRes {
	lr := readLineCrlfDl(s, buf, 8192, dl)
	if (!(alEq(dlresTag(lr), alSym("ok")))) {
		return lr
	} else if (alLen(dlresData(lr)) == 0) {
		return makeDlres(alSym("ok"), "", dlresRest(lr), dlresSrc(lr))
	} else if ((n <= 0) || (!alTruthy(trailerLineOkP(dlresData(lr))))) {
		return makeDlres(alSym("bad"), "invalid trailer line", "", dlresSrc(lr))
	} else {
		return trailersDl(dlresSrc(lr), dlresRest(lr), dl, alWrap((n - 1)))
	}
}

// Discard up to 64 well-formed HTTP/1.1 trailers, requiring a final empty line before reporting success.
// !caps: !io
func readChunkedTrailersDl(s DlSrc, buf string, dl int64) DlRes {
	return trailersDl(s, buf, dl, 64)
}

// Deadline-bounded chunked body loop from buf[pos..) in O(wire) time with packed chunk-count and
// cumulative extension-byte bounds; advances cursor pos in place without copying the unread remainder.
// local
// !caps: !io
func readChunkedDlBounded(s DlSrc, buf string, pos int64, maxBody int64, dl int64, total int64, budget int64, parts []string) DlRes {
	blen := alLen(buf)
	eol := stringFind(buf, "\r\n", pos)
	if (eol < 0) {
		lr := readLineCrlfDl(
			s,
			func() any { if (pos == 0) { return buf }; return alSub(buf, pos, blen) }(),
			1024,
			dl,
		)
		if (!(alEq(dlresTag(lr), alSym("ok")))) {
			return lr
		} else {
			return readChunkedDlBounded(
				dlresSrc(lr),
				alCat(dlresData(lr), "\r\n", dlresRest(lr)),
				0,
				maxBody,
				dl,
				total,
				budget,
				parts,
			)
		}
	} else if (alWrap((eol - pos)) > 1024) {
		return makeDlres(alSym("bad"), "line too long", "", s)
	} else {
		pos1 := alWrap((eol + 2))
		chunksLeft := alShr(budget, 20)
		extLeft := (budget & 1048575)
		sz, elen := parseHexIntExtRange(buf, pos, eol)
		if (sz < 0) {
			return makeDlres(alSym("bad"), "invalid chunk size", "", s)
		} else if (elen > extLeft) {
			return makeDlres(alSym("bad"), "chunk extensions too large", "", s)
		} else if (sz == 0) {
			tr := readChunkedTrailersDl(
				s,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				dl,
			)
			if alEq(dlresTag(tr), alSym("ok")) {
				return makeDlres(alSym("ok"), dlJoin(parts), dlresRest(tr), dlresSrc(tr))
			} else {
				return tr
			}
		} else if (chunksLeft <= 0) {
			return makeDlres(alSym("bad"), "too many chunks", "", s)
		} else if (sz > alWrap((1152921504606846973 - total))) {
			return makeDlres(alSym("bad"), "chunk size overflow", "", s)
		} else if (sz > alWrap((maxBody - total))) {
			return makeDlres(alSym("too-large"), "chunked body too large", "", s)
		} else if ((alWrap((blen - pos1)) >= 2) && (sz <= alWrap((alWrap((blen - pos1)) - 2)))) {
			dend := alWrap((pos1 + sz))
			if ((alAt(buf, dend) == 13) && (alAt(buf, alWrap((dend + 1))) == 10)) {
				return readChunkedDlBounded(
					s,
					buf,
					alWrap((dend + 2)),
					maxBody,
					dl,
					alWrap((total + sz)),
					alWrap((alWrap((budget - 1048576)) - elen)),
					alCons(alSub(buf, pos1, dend), parts),
				)
			} else {
				return makeDlres(alSym("bad"), "missing chunk CRLF", "", s)
			}
		} else {
			br := readExactLoopDl(
				s,
				func() any { if (pos1 == blen) { return "" }; return alSub(buf, pos1, blen) }(),
				alWrap((sz + 2)),
				dl,
			)
			if (!(alEq(dlresTag(br), alSym("ok")))) {
				return br
			} else if (!(alTruthy(stringEqAt(dlresData(br), sz, "\r\n")))) {
				return makeDlres(alSym("bad"), "missing chunk CRLF", "", dlresSrc(br))
			} else {
				return readChunkedDlBounded(
					dlresSrc(br),
					dlresRest(br),
					0,
					maxBody,
					dl,
					alWrap((total + sz)),
					alWrap((alWrap((budget - 1048576)) - elen)),
					alCons(alSub(dlresData(br), 0, sz), parts),
				)
			}
		}
	}
}

// Chunked body of at most max-body bytes before dl ('too-large past max-body, 'bad on malformed framing).
// !caps: !io
func readChunkedLoopDl(s DlSrc, buf string, maxBody int64, dl int64, total int64, parts []string) DlRes {
	return readChunkedDlBounded(s, buf, 0, maxBody, dl, total, chunkBudgetInit(), parts)
}

// Body delimited by connection close: every byte until EOF, at most max-body bytes, before dl.
// !caps: !io
func readUntilEofDl(s DlSrc, parts []string, total int64, maxBody int64, dl int64) DlRes {
	if (total > maxBody) {
		return makeDlres(alSym("too-large"), "body too large", "", s)
	} else {
		rem := alWrap((maxBody - total))
		ask := func() any { if (rem < 16383) { return alWrap((rem + 1)) }; return 16384 }()
		rd := dlRead(s, ask, dl)
		if (!(alEq(alAt(rd, 0), alSym("ok")))) {
			return dlFail(rd, alSym("err-partial"))
		} else if (alLen(alAt(rd, 2)) == 0) {
			return makeDlres(alSym("ok"), dlJoin(parts), "", alAt(rd, 1))
		} else if (alLen(alAt(rd, 2)) > rem) {
			return makeDlres(alSym("too-large"), "body too large", "", alAt(rd, 1))
		} else {
			return readUntilEofDl(
				alAt(rd, 1),
				alCons(alAt(rd, 2), parts),
				alWrap((total + alLen(alAt(rd, 2)))),
				maxBody,
				dl,
			)
		}
	}
}

// Accumulates s[i..n) into sb omitting all RFC 9110 forbidden control bytes (0x00..0x08, 0x0A..0x1F, 0x7F).
// local
// !unique: sb: !strbuf
func stripCtlLoop(s string, i int64, n int64, sb Strbuf) string {
	if (i >= n) {
		return strbufToStr(sb)
	} else {
		c := alAt(s, i)
		if alTruthy(ctlByteP(c)) {
			return stripCtlLoop(s, alWrap((i + 1)), n, sb)
		} else {
			return stripCtlLoop(s, alWrap((i + 1)), n, strbufPushByteBang(sb, c))
		}
	}
}

// Sanitize a header value string by removing all RFC 9110/9112 forbidden CTL bytes (CR, LF, NUL, 0x01..0x08,
// 0x0B..0x1F, 0x7F), preserving HTAB (0x09) and obs-text (>= 0x80); zero-copy when clean.
func sanitizeHdrStr(s string) string {
	n := alLen(s)
	if alTruthy(fastNoCtlP(s, 0, n)) {
		return s
	} else {
		return stripCtlLoop(s, 0, n, strbufNew(n))
	}
}

// Serializes one reversed "Name: cookie" line per element of cookies (none for an empty list), because a
// cookie's Expires attribute holds a comma and repeated Set-Cookie fields cannot be joined.
// local
func formatCookiesLoop[C any](ks string, cookies0 C, acc []string) []string {
	cookies := func() any { if (0 == 1) { return alSym("cs") }; return cookies0 }()
	if pairp(cookies) {
		return formatCookiesLoop(
			ks,
			alTail(cookies),
			alCons(alCat(ks, ": ", sanitizeHdrStr(alStr(alHead(cookies))), "\r\n"), acc),
		)
	} else {
		return acc
	}
}

// Emit only valid field names, and use the same OWS-trimmed spelling for wire output and framing.
// Return #(chunks has-cl has-conn has-te has-host), with at most one caller-supplied Content-Length.
func formatHeadersTracked[K any, U any](hdrs map[K]U, keys []K, acc []string, hasCl bool, hasConn bool, hasTe bool, hasHost bool, dropCl bool, dropTe bool) HdrState {
	if (keys == nil) {
		return []any{acc, hasCl, hasConn, hasTe, hasHost}
	} else {
		k0 := alHead(keys)
		name := trimOws(alStr(k0))
		n := alLen(name)
		cl := alAnd((n == 14), func() any { return eqCiSliceP(name, 0, 14, "content-length") })
		te := alAnd((n == 17), func() any { return eqCiSliceP(name, 0, 17, "transfer-encoding") })
		if ((alTruthy(cl) && (alTruthy(dropCl) || alTruthy(hasCl))) ||
			(alTruthy(te) && alTruthy(dropTe)) ||
			(!(alTruthy(tokenRangeP(name, 0, n))))) {
			return formatHeadersTracked(hdrs, alTail(keys), acc, hasCl, hasConn, hasTe, hasHost, dropCl, dropTe)
		} else {
			v := func() any { if (0 == 1) { return alSym("v") }; return hdrs[k0] }()
			lines := func() any { if ((n == 10) && alTruthy(eqCiSliceP(name, 0, 10, "set-cookie")) && ((v == nil) || pairp(v))) { return formatCookiesLoop(name, v, acc) }; return alCons(alCat(name, ": ", sanitizeHdrStr(alStr(v)), "\r\n"), acc) }()
			return formatHeadersTracked(
				hdrs,
				alTail(keys),
				lines,
				alOr(hasCl, func() any { return cl }),
				alOr(
					hasConn,
					func() any {
						return alAnd((n == 10), func() any { return eqCiSliceP(name, 0, 10, "connection") })
					},
				),
				alOr(hasTe, func() any { return te }),
				alOr(
					hasHost,
					func() any {
						return alAnd((n == 4), func() any { return eqCiSliceP(name, 0, 4, "host") })
					},
				),
				dropCl,
				dropTe,
			)
		}
	}
}

// Lowercases ASCII letters of s (exported ascii-lower).
func httpAsciiLower(s string) string {
	return asciiLower(s)
}

// Trims HTTP optional whitespace from both ends of s (exported trim-ows).
func httpTrimOws(s string) string {
	return trimOws(s)
}

// Parses an OWS-trimmed non-negative decimal integer, returning -1 on invalid input (exported parse-nonneg-int).
func httpParseNonnegInt(raw string) int64 {
	return parseNonnegInt(raw)
}

// Case-insensitive ASCII equality of raw[lo..hi) and lowercase target (exported eq-ci-slice-p).
func httpEqCiSliceP(raw string, lo int64, hi int64, target string) bool {
	return eqCiSliceP(raw, lo, hi, target)
}

// True when s[lo..hi) is a non-empty RFC 9110 token (exported token-range-p).
func httpTokenRangeP(s string, lo int64, hi int64) bool {
	return tokenRangeP(s, lo, hi)
}

// True when comma-separated header value val lists target-lower case-insensitively (exported header-has-token-ci-p).
func httpHeaderHasTokenCiP(val string, targetLower string) bool {
	return headerHasTokenCiP(val, targetLower)
}

// Keep-alive decision for an HTTP version and parsed headers (exported should-keep-alive-p).
func httpShouldKeepAliveP(version string, headers HttpHeaders) bool {
	return shouldKeepAliveP(version, headers)
}

// True when an HTTP head block has no NUL byte and no bare CR or bare LF (exported head-framing-ok-p).
func httpHeadFramingOkP(blk string) bool {
	return headFramingOkP(blk)
}

// Parses the response header fields of raw[pos..n) with strict RFC 9112 5.1 syntax, returning nil on malformed headers.
func httpParseHeaders(raw string, pos int64, n int64) *HttpHeaders {
	return parseHeadersLoop(raw, pos, n, map[any]any{}, nil, nil)
}

// Reads exactly want body bytes starting from buf then fd (exported read-exact-body).
// !caps: !io
func httpReadExactBody(fd int64, buf string, want int64, timeoutMs int64) RdRes {
	return readExactBody(fd, buf, want, timeoutMs)
}

// Reads a chunked body of at most max-body bytes from buf then fd (exported read-chunked-loop from a fresh total).
// !caps: !io
func httpReadChunked(fd int64, buf string, maxBody int64, timeoutMs int64) RdRes {
	return readChunkedLoop(fd, buf, maxBody, timeoutMs, 0, nil)
}

// Request result #(tag detail req buf cursor reusable memo): a cursor into the unread buffer and whether the
// complete head can be reused. A head delta result (delta-tcp-request) names in detail the field it changed and
// keeps in memo the bytes of buf around that field's value: everything through its colon, and everything from the
// CR ending its line (nil otherwise).
type TcpReq = []any

// Reports a framing failure without retaining the rejected input.
// local
func tcpReqError(tag AlSym, detail string) TcpReq {
	return []any{tag, detail, nil, "", 0, nil, nil}
}

// Resolves framing before reading a request body. An empty field still counts as present.
// local
// !caps: !io
func readTcpRequestBody(fd int64, rest string, te *string, cl *string, maxBody int64, timeoutMs int64) RdRes {
	if ((!(te == nil)) && (!(cl == nil))) {
		return []any{alSym("bad-request"), "conflicting transfer-encoding and content-length", ""}
	} else if (!(te == nil)) {
		if alEqual(asciiLower(trimOws(te)), "chunked") {
			return readChunkedLoop(fd, rest, maxBody, timeoutMs, 0, nil)
		} else {
			return []any{alSym("bad-request"), "unsupported transfer-encoding", ""}
		}
	} else if (!(cl == nil)) {
		size := parseNonnegInt(cl)
		if (size < 0) {
			return []any{alSym("bad-request"), "invalid content-length", ""}
		} else if (size > maxBody) {
			return []any{alSym("body-too-large"), "body too large", ""}
		} else {
			return readExactBody(fd, rest, size, timeoutMs)
		}
	} else {
		return []any{alSym("ok"), "", rest}
	}
}

// The request record of one parse. prev is the previous result on the same connection: when its request holds
// exactly the nine plain fields it is the template, and only the fields whose values differ are put, which is
// much cheaper than building a fresh nine-field record; otherwise a fresh record is built.
// local
func buildTcpReq(prev TcpReq, method string, path string, query string, version string, headers HttpHeaders, body string, fd int64, ka bool, wrTmo int64) HttpParseReq {
	pr := alAt(prev, 2)
	if ((pr == nil) || (!(alLen(pr) == 9))) {
		return map[any]any{
			alSym(":method"): method,
			alSym(":path"): path,
			alSym(":query"): query,
			alSym(":version"): version,
			alSym(":headers"): headers,
			alSym(":body"): body,
			alSym(":fd"): fd,
			alSym(":keep-alive"): ka,
			alSym(":write-timeout-ms"): wrTmo,
		}
	} else {
		r0 := func() any { if alEq(alGet(pr, alSym(":method")), method) { return pr }; return alPut(pr, alSym(":method"), method) }()
		r1 := func() any { if alEq(alGet(r0, alSym(":path")), path) { return r0 }; return alPut(r0, alSym(":path"), path) }()
		r2 := func() any { if alEq(alGet(r1, alSym(":query")), query) { return r1 }; return alPut(r1, alSym(":query"), query) }()
		r3 := func() any { if alEq(alGet(r2, alSym(":version")), version) { return r2 }; return alPut(r2, alSym(":version"), version) }()
		r4 := func() any { if alEq(alGet(r3, alSym(":headers")), headers) { return r3 }; return alPut(r3, alSym(":headers"), headers) }()
		r5 := func() any { if alEq(alGet(r4, alSym(":body")), body) { return r4 }; return alPut(r4, alSym(":body"), body) }()
		r6 := func() any { if (alGet(r5, alSym(":fd")) == fd) { return r5 }; return alPut(r5, alSym(":fd"), fd) }()
		r7 := func() any { if alEq(alGet(r6, alSym(":keep-alive")), ka) { return r6 }; return alPut(r6, alSym(":keep-alive"), ka) }()
		if (alGet(r7, alSym(":write-timeout-ms")) == wrTmo) {
			return r7
		} else {
			return alNarrow[HttpParseReq](alPut(r7, alSym(":write-timeout-ms"), wrTmo))
		}
	}
}

// Validates a delimited head and copies the unread suffix only for a framed body. prev is the previous result on
// the connection (see build-tcp-req), whose target strings are reused when the new request repeats them.
// local
// !caps: !io
func parseTcpRequest(fd int64, raw string, base int64, end int64, rdTmo int64, maxBody int64, wrTmo int64, prev TcpReq) TcpReq {
	pr := alAt(prev, 2)
	rlineEnd := stringFind(raw, "\r\n", base)
	rl := parseRequestLineRange(
		raw,
		base,
		rlineEnd,
		func() any { if (pr == nil) { return "" }; return alGet(pr, alSym(":path")) }(),
		func() any { if (pr == nil) { return "" }; return alGet(pr, alSym(":query")) }(),
	)
	headers := func() any { if alEq(alAt(rl, 0), alSym("ok")) { return parseHeadersLoop(raw, alWrap((rlineEnd + 2)), end, map[any]any{}, nil, true) }; return nil }()
	if (!(alEq(alAt(rl, 0), alSym("ok")))) {
		return tcpReqError(alSym("bad-request"), alAt(rl, 1))
	} else if (headers == nil) {
		return tcpReqError(alSym("bad-request"), "invalid header field")
	} else if (!(alTruthy(hostRepeatsP(pr, headers)) ||
		alTruthy(requestHostOkP(alAt(rl, 4), alAt(rl, 1), alAt(rl, 2), headers)))) {
		return tcpReqError(alSym("bad-request"), "missing or invalid Host")
	} else {
		method := alAt(rl, 1)
		version := alAt(rl, 4)
		te0 := alGet(headers, "transfer-encoding")
		te := func() any { if stringp(te0) { return te0 }; return nil }()
		hasTe := (!(te == nil))
		ka := func() any { if (alTruthy(hasTe) && alEqual(version, "HTTP/1.0")) { return nil }; return shouldKeepAliveP(version, headers) }()
		cl0 := alGet(headers, "content-length")
		cl := func() any { if stringp(cl0) { return cl0 }; return nil }()
		framed := alOr(hasTe, func() any { return (!(cl == nil)) })
		next := alWrap((end + 4))
		br := func() any { if alTruthy(framed) { return readTcpRequestBody(fd, afterHeader(raw, end), te, cl, maxBody, rdTmo) }; return nil }()
		if ((!(br == nil)) && (!(alEq(alAt(br, 0), alSym("ok"))))) {
			return tcpReqError(
				func() any { if alEq(alAt(br, 0), alSym("body-too-large")) { return alSym("body-too-large") }; return alSym("bad-request") }(),
				alAt(br, 1),
			)
		} else {
			return []any{
				alSym("ok"),
				"",
				buildTcpReq(
					prev,
					method,
					alAt(rl, 2),
					alAt(rl, 3),
					version,
					headers,
					func() any { if (br == nil) { return "" }; return alAt(br, 1) }(),
					fd,
					ka,
					wrTmo,
				),
				func() any { if (br == nil) { return raw }; return alAt(br, 2) }(),
				func() any { if (br == nil) { return next }; return 0 }(),
				alAnd(
					(!alTruthy(framed)),
					func() any {
						return alAnd(
							ka,
							func() any {
								return ((base == 0) &&
									(next <= 256) &&
									(next == alLen(raw)) &&
									alEqual(version, "HTTP/1.1") &&
									(alEqual(method, "GET") || alEqual(method, "HEAD")))
							},
						)
					},
				),
				nil,
			}
		}
	}
}

// Cached framing #(pre suf pre-len suf-len key) around one varying non-framing field value on a keep-alive connection.
type DeltaMemo = []any

// Length of the common prefix of a and b, scanning from i up to n (at most both lengths), 7 bytes at a time.
// local
func commonPrefixLen(a string, b string, i int64, n int64) int64 {
	if ((alWrap((i + 7)) <= n) && (bytesU56At(a, i) == bytesU56At(b, i))) {
		return commonPrefixLen(a, b, alWrap((i + 7)), n)
	} else if ((i < n) && (alAt(a, i) == alAt(b, i))) {
		return commonPrefixLen(a, b, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Length of the common suffix of a[..ae) and b[..be), counting from j matched bytes up to m, 7 bytes at a time.
// local
func commonSuffixLen(a string, ae int64, b string, be int64, j int64, m int64) int64 {
	if ((alWrap((j + 7)) <= m) &&
		(bytesU56At(a, alWrap((ae - alWrap((j + 7))))) == bytesU56At(b, alWrap((be - alWrap((j + 7))))))) {
		return commonSuffixLen(a, ae, b, be, alWrap((j + 7)), m)
	} else if ((j < m) &&
		(alAt(a, alWrap((ae - alWrap((j + 1))))) == alAt(b, alWrap((be - alWrap((j + 1))))))) {
		return commonSuffixLen(a, ae, b, be, alWrap((j + 1)), m)
	} else {
		return j
	}
}

// Start of the CRLF-terminated line of w that holds offset p, walking lines from pos.
// local
func fieldLineStart(w string, pos int64, p int64) int64 {
	cr := bytesFindByte(w, pos, 13)
	if ((cr < 0) || (cr >= p)) {
		return pos
	} else {
		return fieldLineStart(w, alWrap((cr + 2)), p)
	}
}

// Field names whose values drive Host validation, body framing or connection reuse: a head that changes one
// of them always takes the full parse.
// local
func framingFieldP(k string) bool {
	__xar_case_k := alLen(k)
	switch __xar_case_k {
	case 4:
		return alEqual(k, "host")
	case 10:
		return alEqual(k, "connection")
	case 14:
		return alEqual(k, "content-length")
	case 17:
		return alEqual(k, "transfer-encoding")
	default:
		return nil
	}
}

// The lowercase name of field raw[lo..hi): memo, the name the previous delta changed, when it matches (the match
// folds only A-Z onto memo's lowercase token bytes, so it proves token syntax), else the parsed name.
// local
func deltaFieldName(raw string, lo int64, hi int64, memo string) *string {
	if ((alLen(memo) > 0) && alTruthy(eqCiSliceP(raw, lo, hi, memo))) {
		return memo
	} else {
		return parseHeaderName(raw, lo, hi)
	}
}

// The previous field value of k when head w holds it on exactly one line, whose trimmed value is w[lo..hi): a
// repeated field has a merged value longer than any one line's, and a Set-Cookie list is not a string.
// local
func singleFieldValue(hdrs HttpHeaders, k string, w string, lo int64, hi int64) *string {
	pv := alGet(hdrs, k)
	if (stringp(pv) && (alLen(pv) == alWrap((hi - lo))) && alTruthy(stringEqAt(w, lo, pv))) {
		return pv
	} else {
		panic("non-exhaustive")
	}
}

// Attempts a single non-framing field delta from w to chunk, returning (values status next-req next-hdrs next-memo).
// status 2 = delta matched and memoized, 0 = fall back to full strict parse.
func tryDeltaStep[V any](chunk string, w string, req map[AlSym]V, hdrs HttpHeaders, lastKey string) (int64, map[AlSym]V, HttpHeaders, *DeltaMemo) {
	cn := alLen(chunk)
	wn := alLen(w)
	p := commonPrefixLen(chunk, w, 0, func() any { if (cn < wn) { return cn }; return wn }())
	s := commonSuffixLen(
		w,
		wn,
		chunk,
		cn,
		0,
		alWrap((func() any { if (cn < wn) { return cn }; return wn }() - p)),
	)
	rlEnd := stringFind(w, "\r\n", 0)
	pos := fieldLineStart(w, alWrap((rlEnd + 2)), p)
	eol := bytesFindByte(w, pos, 13)
	colon := func() any { if (eol > pos) { return bytesFindByteIn(w, pos, eol, 58) }; return -1 }()
	nel := alWrap((eol + alWrap((cn - wn))))
	if (!((cn <= 256) &&
		(rlEnd >= 0) &&
		(colon > pos) &&
		(colon < p) &&
		(alWrap((wn - s)) <= eol) &&
		alTruthy(fastNoCtlP(chunk, alWrap((colon + 1)), nel)))) {
		return 0, req, hdrs, nil
	} else {
		k := deltaFieldName(chunk, pos, colon, lastKey)
		if ((k == nil) || alTruthy(framingFieldP(k))) {
			return 0, req, hdrs, nil
		} else {
			ovlo := fastTrimLeft(w, alWrap((colon + 1)), eol)
			if (singleFieldValue(hdrs, k, w, ovlo, fastTrimRight(w, ovlo, eol)) == nil) {
				return 0, req, hdrs, nil
			} else {
				vlo0 := alWrap((colon + 1))
				hasSp := ((vlo0 < nel) && (alAt(chunk, vlo0) == 32))
				preEnd := func() any { if alTruthy(hasSp) { return alWrap((vlo0 + 1)) }; return vlo0 }()
				vlo := fastTrimLeft(chunk, preEnd, nel)
				vhi := fastTrimRight(chunk, vlo, nel)
				val := func() any { if (vlo < vhi) { return alSub(chunk, vlo, vhi) }; return "" }()
				nhdrs := alPut(hdrs, k, val)
				nreq := alPut(req, alSym(":headers"), func() any { if (0 == 1) { return req[alSym(":headers")] }; return nhdrs }())
				pre := alSub(chunk, 0, preEnd)
				suf := alSub(chunk, nel, cn)
				nmemo := []any{pre, suf, preEnd, alWrap((cn - nel)), k}
				return 2, nreq, nhdrs, nmemo
			}
		}
	}
}

// Exported legacy compatibility wrapper over try-delta-step: reuses rr on exact repeat or derives a TcpReq
// for a single non-framing field-value delta, returning nil for any other head.
func repeatHttpRequest(chunk string, w string, rr TcpReq) *TcpReq {
	req := alAt(rr, 2)
	if ((!(alTruthy(alAt(rr, 5)))) || (req == nil)) {
		return nil
	} else if ((alLen(chunk) == alLen(w)) && alTruthy(stringEqAt(chunk, 0, w))) {
		return rr
	} else {
		hdrs := alGet(req, alSym(":headers"))
		st, _, nhdrs, nmemo := tryDeltaStep(chunk, w, map[any]any{alSym(":headers"): hdrs}, hdrs, alAt(rr, 1))
		if (st == 2) {
			m := func() any { if (nmemo == nil) { return nil }; return alCons(alAt(nmemo, 0), alAt(nmemo, 1)) }()
			k := func() any { if (nmemo == nil) { return "" }; return alAt(nmemo, 4) }()
			return []any{alSym("ok"), k, alPut(req, alSym(":headers"), nhdrs), chunk, alLen(chunk), true, m}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Wraps an existing request record as a prev TcpReq template for fallback to read-http-request-from.
func makePrevReq(req HttpParseReq, wire string) TcpReq {
	return []any{alSym("ok"), "", req, wire, alLen(wire), true, nil}
}

// A placeholder previous result for a connection's first request: no template request.
func noPrevReq() TcpReq {
	return []any{alSym("none"), "", nil, "", 0, nil, nil}
}

// read-http-request with the connection limits passed directly (no record to check per request) and prev, the
// previous result this function returned on the same connection (no-prev-req for the first): the new record
// is built from its request (see build-tcp-req), and a repeated Host value is not validated again.
// !caps: !io
func readHttpRequestFrom(fd int64, buf string, start int64, rdTmo int64, maxHdr int64, maxBody int64, wrTmo int64, prev TcpReq) TcpReq {
	hr := readHeaderRange(fd, buf, start, maxHdr, rdTmo, start)
	if alEq(alAt(hr, 0), alSym("ok")) {
		return parseTcpRequest(fd, alAt(hr, 1), alAt(hr, 3), alAt(hr, 2), rdTmo, maxBody, wrTmo, prev)
	} else {
		return tcpReqError(alAt(hr, 0), alAt(hr, 1))
	}
}

// Delimits the current request and dispatches it to the strict parser without copying the head.
// !caps: !io
func readHttpRequest(fd int64, buf string, start int64, cfg HttpCfg) TcpReq {
	return readHttpRequestFrom(
		fd,
		buf,
		start,
		alNarrow[int64](alGet(cfg, alSym(":read-timeout-ms"))),
		alNarrow[int64](alGet(cfg, alSym(":max-header-bytes"))),
		alNarrow[int64](alGet(cfg, alSym(":max-body-bytes"))),
		alNarrow[int64](alGet(cfg, alSym(":write-timeout-ms"))),
		noPrevReq(),
	)
}

// Parses one complete HTTP/1.1 request over TLS 1.3, returning #('ok "" req next-buf conn1)
// or #(err-tag detail nil "" conn1). Enforces identical strict RFC 9112 validation as plain HTTP.
// !caps: !io
func tlsReadHttpRequest(conn tls.Tlsconnection, buf string, cfg HttpCfg) []any {
	maxHdr := alNarrow[int64](alGet(cfg, alSym(":max-header-bytes")))
	maxBody := alNarrow[int64](alGet(cfg, alSym(":max-body-bytes")))
	rdTmo := alNarrow[int64](alGet(cfg, alSym(":read-timeout-ms")))
	wrTmo := alNarrow[int64](alGet(cfg, alSym(":write-timeout-ms")))
	__xar_m := tlsReadHeaderBlock(conn, buf, maxHdr, rdTmo, 0)
	if __xar_v, ok := __xar_m.(TlsHdrErr); ok {
		c1 := __xar_v.Conn
		_ = c1
		tag := __xar_v.Tag
		_ = tag
		detail := __xar_v.Detail
		_ = detail
		return []any{tag, detail, nil, "", c1}
	}
	if __xar_v, ok := __xar_m.(TlsHdrOk); ok {
		c1 := __xar_v.Conn
		_ = c1
		hdrBlock := __xar_v.Block
		_ = hdrBlock
		rest0 := __xar_v.Rest
		_ = rest0
		hblen := alLen(hdrBlock)
		firstCrlf := stringFind(hdrBlock, "\r\n", 0)
		rlineEnd := func() any { if (firstCrlf >= 0) { return firstCrlf }; return hblen }()
		hdrStart := func() any { if (firstCrlf >= 0) { return alWrap((firstCrlf + 2)) }; return hblen }()
		rl := func() any { if alTruthy(headFramingOkP(hdrBlock)) { return parseRequestLineRange(hdrBlock, 0, rlineEnd, "", "") }; return []any{alSym("err"), "invalid header framing", "", "", ""} }()
		headers := func() any { if alEq(alAt(rl, 0), alSym("ok")) { return parseHeadersLoop(hdrBlock, hdrStart, hblen, map[any]any{}, nil, true) }; return nil }()
		if (!(alEq(alAt(rl, 0), alSym("ok")))) {
			return []any{alSym("bad-request"), alAt(rl, 1), nil, "", c1}
		} else if (headers == nil) {
			return []any{alSym("bad-request"), "invalid header field", nil, "", c1}
		} else if (!(alTruthy(requestHostOkP(alAt(rl, 4), alAt(rl, 1), alAt(rl, 2), headers)))) {
			return []any{alSym("bad-request"), "missing or invalid Host", nil, "", c1}
		} else {
			method := alAt(rl, 1)
			path := alAt(rl, 2)
			query := alAt(rl, 3)
			version := alAt(rl, 4)
			hasTe := alHas(headers, "transfer-encoding")
			ka := func() any { if (alTruthy(hasTe) && alEqual(version, "HTTP/1.0")) { return nil }; return shouldKeepAliveP(version, headers) }()
			te0 := func() any { if alTruthy(hasTe) { return alGet(headers, "transfer-encoding") }; return "" }()
			te := func() any { if stringp(te0) { return te0 }; return "" }()
			hasCl := alHas(headers, "content-length")
			if (alTruthy(hasTe) && alTruthy(hasCl)) {
				return []any{alSym("bad-request"), "conflicting transfer-encoding and content-length", nil, "", c1}
			} else if alTruthy(hasTe) {
				if (!(alEqual(asciiLower(trimOws(te)), "chunked"))) {
					return []any{alSym("bad-request"), "unsupported transfer-encoding", nil, "", c1}
				} else {
					__xar_m_2 := tlsReadChunkedLoop(c1, rest0, maxBody, rdTmo, 0, nil)
					if __xar_v_2, ok := __xar_m_2.(TlsBufTooLarge); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						msg := __xar_v_2.Detail
						_ = msg
						return []any{alSym("body-too-large"), msg, nil, "", c2}
					}
					if __xar_v_2, ok := __xar_m_2.(TlsBufErr); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						msg := __xar_v_2.Detail
						_ = msg
						return []any{alSym("bad-request"), msg, nil, "", c2}
					}
					if __xar_v_2, ok := __xar_m_2.(TlsBufOk); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						body := __xar_v_2.Data
						_ = body
						rest1 := __xar_v_2.Rest
						_ = rest1
						return []any{
							alSym("ok"),
							"",
							map[any]any{
								alSym(":method"): method,
								alSym(":path"): path,
								alSym(":query"): query,
								alSym(":version"): version,
								alSym(":headers"): headers,
								alSym(":body"): body,
								alSym(":fd"): -1,
								alSym(":tls-conn"): c2,
								alSym(":keep-alive"): ka,
								alSym(":write-timeout-ms"): wrTmo,
							},
							rest1,
							c2,
						}
					}
					panic("non-exhaustive")
				}
			} else if alTruthy(hasCl) {
				cl0 := alGet(headers, "content-length")
				cl := func() any { if stringp(cl0) { return parseNonnegInt(cl0) }; return -1 }()
				if (cl < 0) {
					return []any{alSym("bad-request"), "invalid content-length", nil, "", c1}
				} else if (cl > maxBody) {
					return []any{alSym("body-too-large"), "body too large", nil, "", c1}
				} else {
					__xar_m_2 := tlsReadExactBody(c1, rest0, cl, rdTmo)
					if __xar_v_2, ok := __xar_m_2.(TlsBufTooLarge); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						msg := __xar_v_2.Detail
						_ = msg
						return []any{alSym("body-too-large"), msg, nil, "", c2}
					}
					if __xar_v_2, ok := __xar_m_2.(TlsBufErr); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						msg := __xar_v_2.Detail
						_ = msg
						return []any{alSym("bad-request"), msg, nil, "", c2}
					}
					if __xar_v_2, ok := __xar_m_2.(TlsBufOk); ok {
						c2 := __xar_v_2.Conn
						_ = c2
						body := __xar_v_2.Data
						_ = body
						rest1 := __xar_v_2.Rest
						_ = rest1
						return []any{
							alSym("ok"),
							"",
							map[any]any{
								alSym(":method"): method,
								alSym(":path"): path,
								alSym(":query"): query,
								alSym(":version"): version,
								alSym(":headers"): headers,
								alSym(":body"): body,
								alSym(":fd"): -1,
								alSym(":tls-conn"): c2,
								alSym(":keep-alive"): ka,
								alSym(":write-timeout-ms"): wrTmo,
							},
							rest1,
							c2,
						}
					}
					panic("non-exhaustive")
				}
			} else {
				return []any{
					alSym("ok"),
					"",
					map[any]any{
						alSym(":method"): method,
						alSym(":path"): path,
						alSym(":query"): query,
						alSym(":version"): version,
						alSym(":headers"): headers,
						alSym(":body"): "",
						alSym(":fd"): -1,
						alSym(":tls-conn"): c1,
						alSym(":keep-alive"): ka,
						alSym(":write-timeout-ms"): wrTmo,
					},
					rest0,
					c1,
				}
			}
		}
	}
	panic("non-exhaustive")
}

// Response header map accepted by acr-http-response (nil value represents an empty repeated header list).
type HttpRespHeaders = map[string]any /* string | []string */

// Returns t if status forbids a response body and an implied Content-Length (1xx, 204, 304).
func statusNoBodyP(status int64) bool {
	return (((status >= 100) && (status < 200)) || (status == 204) || (status == 304))
}

// Returns t if status is informational (1xx), which a client never takes as the final response to a request.
func statusInterimP(status int64) bool {
	return ((status >= 100) && (status < 200))
}

// Normalizes an HTTP status code to an RFC 9110 3-digit code (100..999), defaulting invalid values to 200.
func validHttpStatus(status int64) int64 {
	if ((status >= 100) && (status <= 999)) {
		return status
	} else {
		return 200
	}
}

// Returns t if any header entry in hdrs specifies Connection containing exact token "close".
// local
func headersCloseLoop[K any, U any](hdrs map[K]U, keys []K) bool {
	if (keys == nil) {
		return nil
	} else {
		k0 := alHead(keys)
		name := trimOws(alStr(k0))
		if ((alLen(name) == 10) &&
			alTruthy(eqCiSliceP(name, 0, 10, "connection")) &&
			alTruthy(headerHasTokenCiP(sanitizeHdrStr(alStr(hdrs[k0])), "close"))) {
			return true
		} else {
			return headersCloseLoop(hdrs, alTail(keys))
		}
	}
}

// Returns t if headers map hdrs explicitly sets a Connection header with exact token "close".
func headersClosesConnP[K any, U any](hdrs map[K]U) bool {
	return headersCloseLoop(hdrs, mapKeys(hdrs))
}

// Returns t if header map hdrs explicitly sets a Connection header with exact token "close".
func hdrsClosesConnP(hdrs HttpRespHeaders) bool {
	return ((alLen(hdrs) > 0) &&
		(!((alLen(hdrs) == 1) && alHas(hdrs, "content-type"))) &&
		alTruthy(headersClosesConnP(hdrs)))
}

// Returns a complete wire line for either built-in media type without converting or sanitizing it.
func canonicalContentTypeLine[U any](ct U) *string {
	if alEqual(ct, "application/json; charset=utf-8") {
		return "content-type: application/json; charset=utf-8\r\n"
	} else if alEqual(ct, "text/plain; charset=utf-8") {
		return "content-type: text/plain; charset=utf-8\r\n"
	} else {
		return nil
	}
}

// Small responses can reuse decimal length strings instead of allocating a conversion per write.
// local
func bodyLengthText(size int64) string {
	if (size < 100) {
		return alAt([]any{
			"0",
			"1",
			"2",
			"3",
			"4",
			"5",
			"6",
			"7",
			"8",
			"9",
			"10",
			"11",
			"12",
			"13",
			"14",
			"15",
			"16",
			"17",
			"18",
			"19",
			"20",
			"21",
			"22",
			"23",
			"24",
			"25",
			"26",
			"27",
			"28",
			"29",
			"30",
			"31",
			"32",
			"33",
			"34",
			"35",
			"36",
			"37",
			"38",
			"39",
			"40",
			"41",
			"42",
			"43",
			"44",
			"45",
			"46",
			"47",
			"48",
			"49",
			"50",
			"51",
			"52",
			"53",
			"54",
			"55",
			"56",
			"57",
			"58",
			"59",
			"60",
			"61",
			"62",
			"63",
			"64",
			"65",
			"66",
			"67",
			"68",
			"69",
			"70",
			"71",
			"72",
			"73",
			"74",
			"75",
			"76",
			"77",
			"78",
			"79",
			"80",
			"81",
			"82",
			"83",
			"84",
			"85",
			"86",
			"87",
			"88",
			"89",
			"90",
			"91",
			"92",
			"93",
			"94",
			"95",
			"96",
			"97",
			"98",
			"99",
		}, size)
	} else {
		return alStr(size)
	}
}

// Emits default framing and a canonical Content-Type (or no type) directly into one buffer.
func formatSimpleResponse(statusLine string, typeLine string, connLine string, body string, bodySize int64, noBody bool) string {
	if alTruthy(noBody) {
		return alCat(statusLine, typeLine, connLine)
	} else {
		return alCat(statusLine, typeLine, "content-length: ", bodyLengthText(bodySize), "\r\n", connLine, body)
	}
}

// Serializes a complete non-chunked HTTP/1.1 response into a single wire string.
func formatHttpResponseParts(status0 int64, hdrs HttpRespHeaders, body0 string, keepAlive bool, headP bool) string {
	status := validHttpStatus(status0)
	noBody := statusNoBodyP(status)
	body := func() any { if (alTruthy(headP) || alTruthy(noBody)) { return "" }; return body0 }()
	statusLine := formatStatusLine(status)
	hlen := alLen(hdrs)
	connHdr := func() any { if alTruthy(keepAlive) { return "connection: keep-alive\r\n\r\n" }; return "connection: close\r\n\r\n" }()
	if (hlen == 0) {
		return formatSimpleResponse(statusLine, "", connHdr, body, alLen(body0), noBody)
	} else if ((hlen == 1) && alHas(hdrs, "content-type")) {
		ct := alGet(hdrs, "content-type")
		return formatSimpleResponse(
			statusLine,
			func() any {
				__xar_t18_tmp535 := canonicalContentTypeLine(ct)
				if func(x any) bool { switch p := x.(type) { case nil: return true; case bool: return !p; case *int64: return p == nil; case *int: return p == nil; case *float64: return p == nil; case *string: return p == nil; case *bool: return p == nil || !*p; case *AlSym: return p == nil; case *map[any]any: return p == nil; default: return false } }(__xar_t18_tmp535) {
					return alCat("content-type: ", sanitizeHdrStr(alStr(ct)), "\r\n")
				} else {
					line := __xar_t18_tmp535
					return line
				}
			}(),
			connHdr,
			body,
			alLen(body0),
			noBody,
		)
	} else {
		keepCl := alOr(
			alAnd(headP, func() any { return (!alTruthy(noBody)) }),
			func() any {
				return (status == 304)
			},
		)
		ft := formatHeadersTracked(
			hdrs,
			mapKeys(hdrs),
			[]any{statusLine},
			nil,
			nil,
			nil,
			nil,
			(!alTruthy(keepCl)),
			true,
		)
		h1 := alAt(ft, 0)
		hasCl := alAt(ft, 1)
		hasConn := alAt(ft, 2)
		hasTe := alAt(ft, 3)
		h2 := func() any { if (alTruthy(noBody) || alTruthy(hasCl) || alTruthy(hasTe)) { return h1 }; return alCons(alCat("content-length: ", alStr(alLen(body0)), "\r\n"), h1) }()
		h3 := func() any { if alTruthy(hasConn) { return h2 }; return alCons(func() any { if alTruthy(keepAlive) { return "connection: keep-alive\r\n" }; return "connection: close\r\n" }(), h2) }()
		parts := func() any { if (alLen(body) > 0) { return alCons(body, alCons("\r\n", h3)) }; return alCons("\r\n", h3) }()
		return bytesConcat(reverse(parts))
	}
}

// Drops Content-Length, Transfer-Encoding and every Connection header variant from handler headers.
func stripFramingLoop[K any, U any](hdrs map[K]U, keys []K) map[K]U {
	if (keys == nil) {
		return hdrs
	} else {
		k0 := alHead(keys)
		name := trimOws(alStr(k0))
		n := alLen(name)
		drop := alOr(
			alAnd((n == 14), func() any { return eqCiSliceP(name, 0, 14, "content-length") }),
			func() any {
				return alOr(
					alAnd((n == 17), func() any { return eqCiSliceP(name, 0, 17, "transfer-encoding") }),
					func() any {
						return alAnd((n == 10), func() any { return eqCiSliceP(name, 0, 10, "connection") })
					},
				)
			},
		)
		return stripFramingLoop(
			func() any { if alTruthy(drop) { return alDel(hdrs, k0) }; return hdrs }(),
			alTail(keys),
		)
	}
}

// Copy headers into a canonical (map str str) so HTTPS fallback can attach canonical framing headers.
func copyStrHeaders[K any, U any](hdrs map[K]U, keys []K, acc map[string]string) map[string]string {
	if (keys == nil) {
		return acc
	} else {
		k0 := alHead(keys)
		return copyStrHeaders(hdrs, alTail(keys), alPut(acc, alStr(k0), alStr(hdrs[k0])))
	}
}

// Format the initial wire head for a chunked, raw HTTP/1.0, or header-only stream response.
func streamHeadWire[K any, U any](status int64, hdrs map[K]U, noBody bool, raw bool, kaEff bool) string {
	statusLine := formatStatusLine(status)
	hdrsOut := func() any { if alTruthy(raw) { return stripFramingLoop(hdrs, mapKeys(hdrs)) }; return hdrs }()
	ft := formatHeadersTracked(
		hdrsOut,
		mapKeys(hdrsOut),
		[]any{statusLine},
		nil,
		nil,
		nil,
		nil,
		true,
		true,
	)
	h1 := alAt(ft, 0)
	hasConn := alAt(ft, 2)
	h2 := func() any { if (alTruthy(noBody) || alTruthy(raw)) { return h1 }; return alCons("transfer-encoding: chunked\r\n", h1) }()
	h3 := func() any { if alTruthy(hasConn) { return h2 }; return alCons(func() any { if alTruthy(kaEff) { return "connection: keep-alive\r\n" }; return "connection: close\r\n" }(), h2) }()
	return bytesConcat(reverse(alCons("\r\n", h3)))
}

