// [Alien pure view (go) | 251 fns, 0 structs | 55 effectful]
// effects: sys-exec=7
package alien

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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
func alTail(x any) any { return x.(AlPair).Tail }
func alList(xs ...any) []any { return xs }
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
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

// Short-circuiting Result binder: (cons t val) binds val, (cons nil err) returns early.
// macro
func xacLetOk(bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alSym("res#"), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xac-let-ok"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Result binder with custom error handler (err-var err-expr) on (cons nil err).
// macro
func xacLetOkWith(errSpec any, bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		evar := alHead(errSpec)
		ebody := alHead(alTail(errSpec))
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alList(alSym("let"), alList(alList(alUnquote(evar), alList(alSym("cdr"), alSym("res#")))), alUnquote(ebody)), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xac-let-ok-with"), alUnquote(errSpec), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Tagged-error binder with custom error handler (err-var err-expr) on ('err . msg).
// macro
func xacLetErrWith(errSpec any, bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		evar := alHead(errSpec)
		ebody := alHead(alTail(errSpec))
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("eq"), alList(alSym("car"), alSym("res#")), alList(alSym("quote"), alSym("err"))), alList(alSym("let"), alList(alList(alUnquote(evar), alList(alSym("cdr"), alSym("res#")))), alUnquote(ebody)), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xac-let-err-with"), alUnquote(errSpec), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Tagged-pair binder for ('err . msg) | (pair-tag . (pair . val)) | (_ . val).
// macro
func xacLetTagged(errSpec any, pairTag any, valVar any, pairVar any, expr any, body ...any) any {
	evar := alHead(errSpec)
	ebody := alHead(alTail(errSpec))
	bforms := func() any { if (body == nil) { return []any{nil} }; return body }()
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(expr))), alList(alSym("if"), alList(alSym("eq"), alList(alSym("car"), alSym("res#")), alList(alSym("quote"), alSym("err"))), alList(alSym("let"), alList(alList(alUnquote(evar), alList(alSym("cdr"), alSym("res#")))), alUnquote(ebody)), alList(alSym("let*"), alList(alList(alSym("ptag#"), alUnquote(pairTag)), alList(alSym("hit#"), alList(alSym("eq"), alList(alSym("car"), alSym("res#")), alSym("ptag#"))), alList(alUnquote(valVar), alList(alSym("if"), alSym("hit#"), alList(alSym("cdr"), alList(alSym("cdr"), alSym("res#"))), alList(alSym("cdr"), alSym("res#")))), alList(alUnquote(pairVar), alList(alSym("if"), alSym("hit#"), alList(alSym("cdr"), alSym("res#")), nil))), alUnquoteSplice(bforms)))))
}

// List of string tokens, paths, or lines.
type XacStrList = []string

// CLI options map keyed by option name.
type XacOpts = map[string]any

// String set represented as a map from key to boolean presence.
type XacStrSet = map[string]bool

// Symbol set represented as a map from symbol to boolean presence.
type XacSymSet = map[AlSym]bool

// String-to-integer map (e.g., declared type arity table).
type XacStrIntMap = map[string]int64

// String-to-string map.
type XacStrMap = map[string]string

// Per-module exported type sets indexed by lowercased module name.
type XacModTypeMap = map[string]XacStrSet

// Duplicate-definition tracker mapping symbol name to (first-path . public-path-or-nil).
type XacDupSeenMap = map[string]struct{ Head string; Tail any }

// Pair of strings (e.g., (tmpdir . filepath) or (path . source)).
type XacStrPair = struct{ Head string; Tail string }

// Standard (ok-flag . value-or-error) result pair.
type XacResult[A any] = struct{ Head bool; Tail A }

// Tagged (tag . payload) result pair (e.g., 'ok/'err/'sec/'direct/'bundled/'expanded).
type XacTagged[A any] = struct{ Head AlSym; Tail A }

// Write non-empty text to stdout without duplicating a trailing newline.
// !caps: !io
func xacWriteStdout(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, -1) == 10) {
		return print(alSub(s, 0, alWrap((n - 1))))
	} else {
		return print(s)
	}
}

// print-err writes to fd 2 without truncating/seeking (unlike write-file on
// /dev/stderr) and appends one newline; drop a trailing newline so the text
// is emitted exactly once.
// !caps: !io
func xacPrintErrRaw(s string, n int64) any {
	if (alAt(s, -1) == 10) {
		return printErr(alSub(s, 0, alWrap((n - 1))))
	} else {
		return printErr(s)
	}
}

// Write text to stderr when /dev/stderr is present, falling back to stdout otherwise.
// !caps: (!io !fs)
func xacWriteStderr(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (!(sysStat("/dev/stderr") == nil)) {
		return xacPrintErrRaw(s, n)
	} else {
		return xacWriteStdout(s)
	}
}

// Print a formatted xa_cli error line to stderr and return exit code 1.
// !caps: (!io !fs)
func xacErr(msg string) int64 {
	xacWriteStderr(alCat("xa_cli: error: ", msg, "\n"))
	return 1
}

// Convert negative signal exit codes from sys-exec into standard POSIX 128+sig status codes.
func xacNormRc(rc int64) int64 {
	if (rc < 0) {
		return alWrap((128 + alWrap((0 - rc))))
	} else {
		return rc
	}
}

// Relay captured child stdout and stderr verbatim to the CLI's own streams.
// !caps: (!io !fs)
func xacForwardIo(out string, err string) any {
	xacWriteStdout(out)
	xacWriteStderr(err)
	return nil
}

// Encode a 4-bit nibble (0..15) as a lowercase hexadecimal ASCII byte.
func xacHexNibble(v int64) string {
	if (v < 10) {
		return bytesByte(alWrap((48 + v)))
	} else {
		return bytesByte(alWrap((87 + v)))
	}
}

// Escape a single special or invalid byte into its JSON string escape sequence.
func xacJsonEscChar(cc int64) string {
	if (cc == 92) {
		return "\\\\"
	} else if (cc == 34) {
		return "\\\""
	} else if (cc == 10) {
		return "\\n"
	} else if (cc == 13) {
		return "\\r"
	} else if (cc == 9) {
		return "\\t"
	} else {
		return alCat("\\u00", xacHexNibble((alShr(cc, 4) & 15)), xacHexNibble((cc & 15)))
	}
}

// Check whether the byte at index i is in bounds and within the UTF-8 continuation range [lo, hi].
func xacContAtP(s string, i int64, n int64, lo int64, hi int64) bool {
	return ((i < n) && (alAt(s, i) >= lo) && (alAt(s, i) <= hi))
}

// Length (2..4) of the strictly valid UTF-8 sequence starting at i whose lead
// byte is >= 128, or 0 when the bytes there are not valid UTF-8 (overlong,
// surrogate, > U+10FFFF, truncated, lone continuation).
func xacUtf8Len(s string, i int64, n int64) int64 {
	c := alAt(s, i)
	if ((c >= 194) && (c <= 223)) {
		if alTruthy(xacContAtP(s, alWrap((i + 1)), n, 128, 191)) {
			return 2
		} else {
			return 0
		}
	} else if (c == 224) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 160, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 237) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 128, 159)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if ((c >= 225) && (c <= 239)) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191))) {
			return 3
		} else {
			return 0
		}
	} else if (c == 240) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 144, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if (c == 244) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 128, 143)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else if ((c >= 241) && (c <= 243)) {
		if (alTruthy(xacContAtP(s, alWrap((i + 1)), n, 128, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 2)), n, 128, 191)) &&
			alTruthy(xacContAtP(s, alWrap((i + 3)), n, 128, 191))) {
			return 4
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Valid UTF-8 passes through unchanged; every byte of an invalid sequence
// becomes \u00XX; quote, backslash and controls are escaped.
func xacJsonEscLoop(s string, i int64, n int64, seg int64, acc XacStrList) string {
	if (i >= n) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cc := alAt(s, i)
		if (cc < 128) {
			if ((cc == 34) || (cc == 92) || (cc < 32)) {
				acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
				return xacJsonEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xacJsonEscChar(cc), acc2))
			} else {
				return xacJsonEscLoop(s, alWrap((i + 1)), n, seg, acc)
			}
		} else {
			ul := xacUtf8Len(s, i, n)
			if (ul > 0) {
				return xacJsonEscLoop(s, alWrap((i + ul)), n, seg, acc)
			} else {
				acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
				return xacJsonEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xacJsonEscChar(cc), acc2))
			}
		}
	}
}

// Escape an arbitrary byte string for safe inclusion inside a JSON string literal.
func xacJsonEsc(s any) string {
	if (s == nil) {
		return ""
	} else {
		n := alLen(s)
		if (n == 0) {
			return ""
		} else {
			return xacJsonEscLoop(s, 0, n, 0, nil)
		}
	}
}

// Wrap a JSON-escaped string in double quotes.
func xacJsonStr(s any) string {
	return alCat("\"", xacJsonEsc(s), "\"")
}

// Identify unsafe ASCII control bytes (NUL..US except tab/LF/CR, plus DEL) rejected in IPC/CLI inputs.
func xacBadCtrlByteP(cc int64) bool {
	return ((cc == 127) || ((cc < 32) && (!((cc == 9) || (cc == 10) || (cc == 13)))))
}

// Tail-recursively scan a string for disallowed ASCII control bytes.
func xacHasBadCtrlLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xacBadCtrlByteP(alAt(s, i))) {
		return true
	} else {
		return xacHasBadCtrlLoop(s, alWrap((i + 1)), n)
	}
}

// Return true if a string contains any unsafe control byte that could corrupt IPC or generated code.
func xacHasBadCtrlP(s any) bool {
	if (s == nil) {
		return nil
	} else {
		return xacHasBadCtrlLoop(s, 0, alLen(s))
	}
}

// Identify any ASCII control byte (NUL..US including tab/LF/CR, plus DEL) forbidden in filesystem paths.
func xacBadPathCtrlByteP(cc int64) bool {
	return ((cc < 32) || (cc == 127))
}

// Tail-recursively scan a path string for disallowed ASCII control bytes (including tab/LF/CR).
func xacHasBadPathCtrlLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return nil
	} else if alTruthy(xacBadPathCtrlByteP(alAt(s, i))) {
		return true
	} else {
		return xacHasBadPathCtrlLoop(s, alWrap((i + 1)), n)
	}
}

// Return true if a filesystem path contains any ASCII control byte (NUL..US or DEL).
func xacHasBadPathCtrlP(s any) bool {
	if (s == nil) {
		return nil
	} else {
		return xacHasBadPathCtrlLoop(s, 0, alLen(s))
	}
}

// Map a special byte to its Alien string literal escape sequence, dropping raw control bytes.
func xacLispEscChar(cc int64) string {
	if (cc == 92) {
		return "\\\\"
	} else if (cc == 34) {
		return "\\\""
	} else if (cc == 10) {
		return "\\n"
	} else if (cc == 13) {
		return "\\r"
	} else if (cc == 9) {
		return "\\t"
	} else {
		return ""
	}
}

// Tail-recursively accumulate escaped chunks for an Alien string literal.
func xacLispEscLoop(s string, i int64, n int64, seg int64, acc XacStrList) string {
	if (i >= n) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else {
		cc := alAt(s, i)
		if ((cc == 34) || (cc == 92) || (cc < 32) || (cc == 127)) {
			acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
			rep := xacLispEscChar(cc)
			acc3 := func() any { if (alLen(rep) > 0) { return alCons(rep, acc2) }; return acc2 }()
			return xacLispEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), acc3)
		} else {
			return xacLispEscLoop(s, alWrap((i + 1)), n, seg, acc)
		}
	}
}

// Escape quotes, backslashes, and control bytes for embedding a string inside generated Alien source.
func xacLispEsc(s any) string {
	if (s == nil) {
		return ""
	} else {
		n := alLen(s)
		if (n == 0) {
			return ""
		} else {
			return xacLispEscLoop(s, 0, n, 0, nil)
		}
	}
}

// Format a string as a double-quoted Alien string literal.
func xacLispStr(s any) string {
	return alCat("\"", xacLispEsc(s), "\"")
}

// Tail-recursively escape embedded single quotes for POSIX single-quoted shell strings.
func xacShQuoteLoop(s string, i int64, n int64, seg int64, acc XacStrList) string {
	if (i >= n) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return bytesConcat(reverse(acc2))
	} else if (alAt(s, i) == 39) {
		acc2 := func() any { if (i > seg) { return alCons(alSub(s, seg, i), acc) }; return acc }()
		return xacShQuoteLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons("'\\''", acc2))
	} else {
		return xacShQuoteLoop(s, alWrap((i + 1)), n, seg, acc)
	}
}

// Safely wrap a string in POSIX single quotes for shell commands and git textconv config.
func xacShQuote(s any) string {
	if (s == nil) {
		return "''"
	} else {
		return alCat("'", xacShQuoteLoop(s, 0, alLen(s), 0, nil), "'")
	}
}

// Test list membership by structural equality.
func xacListContainsP[A any](xs []A, target A) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), target) {
		return true
	} else {
		return xacListContainsP(alTail(xs), target)
	}
}

// Check whether a byte code is ASCII whitespace (space, tab, LF, CR).
func xacWsByteP(cc int64) bool {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Advance past leading ASCII whitespace to find the first non-blank index.
func xacTrimLeft(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else if alTruthy(xacWsByteP(alAt(s, i))) {
		return xacTrimLeft(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Retreat past trailing ASCII whitespace to find the trimmed exclusive end index.
func xacTrimRight(s string, lo int64, hi int64) int64 {
	if (hi <= lo) {
		return lo
	} else if alTruthy(xacWsByteP(alAt(s, alWrap((hi - 1))))) {
		return xacTrimRight(s, lo, alWrap((hi - 1)))
	} else {
		return hi
	}
}

// Strip leading and trailing ASCII whitespace, returning empty string for nil.
func xacTrim(s any) string {
	if (s == nil) {
		return ""
	} else {
		n := alLen(s)
		lo := xacTrimLeft(s, 0, n)
		hi := xacTrimRight(s, lo, n)
		return alSub(s, lo, hi)
	}
}

// Check whether a string begins with the given prefix.
func xacStartsWithP(s any, pfx any) bool {
	if ((s == nil) || (pfx == nil)) {
		return nil
	} else {
		sn := alLen(s)
		pn := alLen(pfx)
		return ((sn >= pn) && alEqual(alSub(s, 0, pn), pfx))
	}
}

// Compare needle bytes against haystack starting at pos.
func xacMatchAtLoop(hay string, pos int64, needle string, j int64, nlen int64) bool {
	if (j >= nlen) {
		return true
	} else if (alAt(hay, alWrap((pos + j))) == alAt(needle, j)) {
		return xacMatchAtLoop(hay, pos, needle, alWrap((j + 1)), nlen)
	} else {
		return nil
	}
}

// Linearly scan haystack positions for the first occurrence of needle.
func xacStrFindLoop(hay string, pos int64, maxpos int64, needle string, nlen int64) int64 {
	if (pos > maxpos) {
		return -1
	} else if alTruthy(xacMatchAtLoop(hay, pos, needle, 0, nlen)) {
		return pos
	} else {
		return xacStrFindLoop(hay, alWrap((pos + 1)), maxpos, needle, nlen)
	}
}

// Find the first index of needle in hay at or after start, returning -1 if absent.
func xacStrFindFrom(hay any, needle any, start int64) int64 {
	if ((hay == nil) || (needle == nil)) {
		return -1
	} else {
		hlen := alLen(hay)
		nlen := alLen(needle)
		if (nlen == 0) {
			return start
		} else if ((start < 0) || (alWrap((start + nlen)) > hlen)) {
			return -1
		} else {
			return xacStrFindLoop(hay, start, alWrap((hlen - nlen)), needle, nlen)
		}
	}
}

// Return true if needle occurs anywhere in hay.
func xacStrContainsP(hay any, needle any) bool {
	return (xacStrFindFrom(hay, needle, 0) >= 0)
}

// Scan forward to the next LF or CR line break, or end of string.
func xacFindNl(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else {
		cc := alAt(s, i)
		if ((cc == 10) || (cc == 13)) {
			return i
		} else {
			return xacFindNl(s, alWrap((i + 1)), n)
		}
	}
}

// Advance past leading whitespace and blank lines before extracting an error summary.
func xacSkipWsNl(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else if alTruthy(xacWsByteP(alAt(s, i))) {
		return xacSkipWsNl(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Extract the headline diagnostic line before any Backtrace section, stripping a leading LispError prefix.
func xacFirstErrLine(s any) string {
	if (s == nil) {
		return ""
	} else {
		n := alLen(s)
		st := xacSkipWsNl(s, 0, n)
		s1 := alSub(s, st, n)
		bt := xacStrFindFrom(s1, "\nBacktrace:", 0)
		s2 := func() any { if (bt >= 0) { return alSub(s1, 0, bt) }; return s1 }()
		nl := xacFindNl(s2, 0, alLen(s2))
		line := alSub(s2, 0, nl)
		ln := alLen(line)
		if ((ln >= 11) && alEqual(alSub(line, 0, 11), "LispError: ")) {
			return alSub(line, 11, ln)
		} else {
			return line
		}
	}
}

// Map a compiler or runtime error message to a structured JSON diagnostic error kind.
func xacClassifyErr(msg string) string {
	if alTruthy(xacStrContainsP(msg, "Security error")) {
		return "security_error"
	} else if alTruthy(xacStrContainsP(msg, "Module error")) {
		return "module_error"
	} else if (alTruthy(xacStrContainsP(msg, "Type error")) ||
		alTruthy(xacStrContainsP(msg, "Strict type error")) ||
		alTruthy(xacStrContainsP(msg, "type error"))) {
		return "type_error"
	} else if alTruthy(xacStrContainsP(msg, "Capability error")) {
		return "capability_error"
	} else if (alTruthy(xacStrContainsP(msg, "Pure error")) ||
		alTruthy(xacStrContainsP(msg, "Pure mode forbids"))) {
		return "pure_error"
	} else if alTruthy(xacStrContainsP(msg, "Contract violation")) {
		return "contract_violation"
	} else if (alTruthy(xacStrContainsP(msg, "Non-exhaustive match")) ||
		alTruthy(xacStrContainsP(msg, "Match error"))) {
		return "match_error"
	} else if (alTruthy(xacStrContainsP(msg, "parse error")) || alTruthy(xacStrContainsP(msg, "Parse error"))) {
		return "parse_error"
	} else if (alTruthy(xacStrContainsP(msg, "Unbound variable")) ||
		alTruthy(xacStrContainsP(msg, "Unbound function")) ||
		alTruthy(xacStrContainsP(msg, "Undefined function"))) {
		return "name_error"
	} else {
		return "runtime_error"
	}
}

// Scan forward to the delimiter ending a function name inside an error diagnostic.
func xacFnEndLoop(s string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		cc := alAt(s, i)
		if ((cc == 58) || (cc == 32) || (cc == 9) || (cc == 10) || (cc == 13) || (cc == 41) || (cc == 44)) {
			return i
		} else {
			return xacFnEndLoop(s, alWrap((i + 1)), n)
		}
	}
}

// Parse the failing function name following 'in ' in a compiler or runtime error headline.
func xacExtractErrFn(msg any) string {
	if (msg == nil) {
		return ""
	} else {
		p0 := xacStrFindFrom(msg, " in ", 0)
		start := func() any {
			if (p0 >= 0) {
				return alWrap((p0 + 4))
			} else if alTruthy(xacStartsWithP(msg, "in ")) {
				return 3
			} else {
				return -1
			}
		}()
		if (start < 0) {
			return ""
		} else {
			end := xacFnEndLoop(msg, start, alLen(msg))
			if (end > start) {
				return alSub(msg, start, end)
			} else {
				return ""
			}
		}
	}
}

// Print a single-line JSON error envelope with stage, kind, function name, exit code, and elapsed ms.
// !caps: !io
func xacEmitJsonErrFn(stage string, msg string, defaultFn string, rc int64, t0 int64) int64 {
	core := xacFirstErrLine(msg)
	kind := func() any { if alEqual(stage, "cli") { return "cli_error" }; return xacClassifyErr(core) }()
	efn := xacExtractErrFn(core)
	fn := func() any { if (alLen(efn) > 0) { return efn }; return defaultFn }()
	ms := xacFormatMs((sysTimeNs() - t0))
	print(
		bytesConcat(
			[]any{
				"{\"ok\":false,\"stage\":",
				xacJsonStr(stage),
				",\"kind\":",
				xacJsonStr(kind),
				",\"fn\":",
				xacJsonStr(fn),
				",\"error\":",
				xacJsonStr(core),
				",\"rc\":",
				alStr(rc),
				",\"ms\":",
				ms,
				"}",
			},
		),
	)
	return rc
}

// Emit a JSON error envelope without a default function name.
// !caps: !io
func xacEmitJsonErr(stage string, msg string, rc int64, t0 int64) int64 {
	return xacEmitJsonErrFn(stage, msg, "", rc, t0)
}

// Report a CLI error as structured JSON when --json is set, or as a stderr message otherwise.
// !caps: (!io !fs)
func xacErrOpts(opts XacOpts, stage string, msg string, rc int64, t0 int64) int64 {
	if alTruthy(alGet(opts, "json")) {
		return xacEmitJsonErr(stage, msg, rc, t0)
	} else {
		xacWriteStderr(alCat("xa_cli: error: ", msg, "\n"))
		return rc
	}
}

// Choose the best available failure message, preferring non-empty stderr, then stdout, then a fallback.
func xacPickErrMsg(out string, err string, fallback string) string {
	te := xacTrim(err)
	if (alLen(te) > 0) {
		return err
	} else {
		to_2 := xacTrim(out)
		if (alLen(to_2) > 0) {
			return out
		} else {
			return fallback
		}
	}
}

// Scan newline-separated output for the first line matching a Lean diagnostic needle (`: error:`, `: warning:`, `sorryAx`).
func xacFindLineWith(s string, pos int64, n int64, needle string) any {
	if (pos >= n) {
		return nil
	} else {
		nl := xacFindNl(s, pos, n)
		line := xacTrim(alSub(s, pos, nl))
		nxt := func() any { if (nl < n) { return alWrap((nl + 1)) }; return n }()
		if ((alLen(line) > 0) && alTruthy(xacStrContainsP(line, needle))) {
			return line
		} else {
			return xacFindLineWith(s, nxt, n, needle)
		}
	}
}

// Pick the actual Lean 4 error/warning diagnostic line ahead of informational `#print axioms` stdout lines.
func xacPickLeanErrMsg(out string, err string, fallback string) string {
	full := alCat(err, "\n", out)
	return alOr(
		xacFindLineWith(full, 0, alLen(full), ": error:"),
		func() any {
			return alOr(
				xacFindLineWith(full, 0, alLen(full), "error:"),
				func() any {
					return alOr(
						xacFindLineWith(full, 0, alLen(full), "sorryAx"),
						func() any {
							return alOr(
								xacFindLineWith(full, 0, alLen(full), ": warning:"),
								func() any {
									return xacPickErrMsg(out, err, fallback)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Format a nanosecond duration as milliseconds rounded to one decimal place.
func xacFormatMs(dtNs int64) string {
	safeDt := func() any { if (dtNs < 0) { return 0 }; return dtNs }()
	tenths := alDiv((safeDt + 50000), 100000)
	whole := alDiv(tenths, 10)
	frac := alMod(tenths, 10)
	return alCat(alStr(whole), ".", alStr(frac))
}

// Tail-recursively parse unsigned base-10 ASCII digits in signed 61-bit fixnum range, returning nil on non-digits or overflow.
func xacParseUintLoop(s string, i int64, n int64, acc int64) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			d := alWrap((c - 48))
			if ((acc > 115292150460684697) || ((acc == 115292150460684697) && (d > 5))) {
				return nil
			} else {
				return xacParseUintLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + d)))
			}
		} else {
			return nil
		}
	}
}

// Parse a non-empty unsigned decimal integer string for numeric CLI flags and PIDs.
func xacParseUint(s any) any {
	if ((s == nil) || (!stringp(s))) {
		return nil
	} else {
		n := alLen(s)
		if (n == 0) {
			return nil
		} else {
			return xacParseUintLoop(s, 0, n, 0)
		}
	}
}

// Scan backward to find the last '/' separator in a path, or -1 if none.
func xacLastSlash(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 47) {
		return i
	} else {
		return xacLastSlash(s, alWrap((i - 1)))
	}
}

// Return the parent directory portion of a POSIX path.
func xacDirname(path string) string {
	n := alLen(path)
	idx := xacLastSlash(path, alWrap((n - 1)))
	if (idx < 0) {
		return "."
	} else if (idx == 0) {
		return "/"
	} else {
		return alSub(path, 0, idx)
	}
}

// Join a directory and filename with a single slash separator.
func xacPathJoin(dir string, name string) string {
	n := alLen(dir)
	if (n == 0) {
		return name
	} else if (alAt(dir, -1) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Test whether a CLI token starts with '-', indicating an option flag.
func xacStartsWithDash(s string) bool {
	return ((alLen(s) > 0) && (alAt(s, 0) == 45))
}

// Probe sys-stat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so CLI file checks emit diagnostics.
// !caps: (!fs-ro !try)
func xacTryStat(path string) any {
	r := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Probe sys-lstat under xa-try, returning nil on I/O errors (e.g. EACCES, ELOOP) so symlink/path checks fail closed.
// !caps: (!fs-ro !try)
func xacTryLstat(path string) any {
	r := xaTry(
		func() any {
			return sysLstat(path)
		},
	)
	if alEq(alAt(r, 0), alSym("ok")) {
		return alAt(r, 1)
	} else {
		return nil
	}
}

// Read a file under xa-try, returning `(cons t bytes)` or `(cons nil err-msg)` so CLI/JSON modes never backtrace on EACCES.
// !caps: (!fs-ro !try)
func xacTryReadFile(path string) XacResult[any] {
	r := xaTry(
		func() any {
			return readFile(path)
		},
	)
	if (vecp(r) && alEq(alAt(r, 0), alSym("ok"))) {
		return alCons(true, alAt(r, 1))
	} else {
		return alCons(nil, alCat("cannot read file: ", path))
	}
}

// Check via sys-stat that a path exists and is a regular file (S_IFREG).
// !caps: (!fs-ro !try)
func xacRegularFileP(path string) bool {
	st := xacTryStat(path)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && ((nth(2, st) & 61440) == 32768))
}

// Check via sys-stat that a non-directory path has at least one execute permission bit.
// !caps: (!fs-ro !try)
func xacExecutableP(path string) bool {
	st := xacTryStat(path)
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && (!((nth(2, st) & 73) == 0)))
}

// Return a file's byte length from sys-stat, or 0 if stat fails.
// !caps: (!fs-ro !try)
func xacFileSize(path string) int64 {
	return alListHeadOr(xacTryStat(path), 0)
}

// Check whether a path is non-empty and starts with '/'.
func xacAbsPathP(p any) bool {
	return ((!(p == nil)) && (alLen(p) > 0) && (alAt(p, 0) == 47))
}

// Check via a precomputed sys-stat tuple whether a path is a regular file (S_IFREG).
// local
func xacStatRegularP(st any) bool {
	return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && ((nth(2, st) & 61440) == 32768))
}

// Check via a precomputed sys-stat tuple whether a path is an executable regular file (S_IFREG + x-bit).
// local
func xacStatRegularExecP(st any) bool {
	return ((!(st == nil)) &&
		(!(alTruthy(nth(3, st)))) &&
		alTruthy(func() any {
			mode := nth(2, st)
			return (((mode & 61440) == 32768) && (!((mode & 73) == 0)))
		}()))
}

// Check via a single sys-stat that a path exists, is a regular file (S_IFREG), and has an execute bit.
// !caps: (!fs-ro !try)
func xacRegularExecP(path string) bool {
	return xacStatRegularExecP(xacTryStat(path))
}

// Return (path . stat-tuple) for the first absolute, regular, executable path from a candidate list, or nil.
// local
// !caps: (!fs-ro !try)
func xacProbeExecSt(paths XacStrList) any {
	if (paths == nil) {
		return nil
	} else {
		p := alHead(paths)
		if alTruthy(xacAbsPathP(p)) {
			st := xacTryStat(p)
			if alTruthy(xacStatRegularExecP(st)) {
				return alCons(p, st)
			} else {
				return xacProbeExecSt(alTail(paths))
			}
		} else {
			return xacProbeExecSt(alTail(paths))
		}
	}
}

// Return the first absolute, regular, executable path from a candidate list.
// !caps: (!fs-ro !try)
func xacProbeExec(paths XacStrList) any {
	hit := xacProbeExecSt(paths)
	if (hit == nil) {
		return nil
	} else {
		return alHead(hit)
	}
}

// Security: only absolute $PATH entries without "."/".." segments are searched (never `command -v`, which in bash's
// POSIX mode turns an empty or "." entry into "$PWD/./tool"), so a CWD-relative or repo-planted tool is never run.
// !caps: (!fs-ro !exec !try)
func xacWhich(name string) any {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"set -f; unset -f printf test 2>/dev/null; case \"$1\" in ''|*/*) exit 1;; esac; IFS=:; for _d in $PATH; do case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ]; then printf %s \"$_p\"; exit 0; fi; done; exit 1",
			"_",
			name,
		},
		"",
	)
	rc := nth(0, ex)
	out := xacTrim(nth(1, ex))
	if ((rc == 0) && alTruthy(xacAbsPathP(out)) && alTruthy(xacExecutableP(out))) {
		return out
	} else {
		return nil
	}
}

// POSIX shell trust predicates for tool discovery (the lib/sh.aln policy): same-named shell functions are unset
// and external tools run with PATH pinned; upg_ok/chk/anc_ok vet ownership and writability of every ancestor up to /,
// chk_hit vets a hit and its readlink -f target, and path_hit prints the first vetted absolute-$PATH match.
func xacShTrustFns() string {
	return "set -f; unset -f ls id getent readlink printf test 2>/dev/null; upg_ok() { u=$(PATH=/usr/bin:/bin id -un 2>/dev/null) || return 1; [ \"$1\" = \"$u\" ] || return 1; ent=$(PATH=/usr/bin:/bin getent group \"$1\" 2>/dev/null) || return 1; mem=\"${ent##*:}\"; [ -z \"$mem\" ] || [ \"$mem\" = \"$u\" ]; }; chk() { [ -O \"$1\" ] || return 1; m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; upg_ok \"$5\" || return 1;; esac; return 0; }; anc_ok() { d=\"$1\"; while :; do m=$(PATH=/usr/bin:/bin ls -ldL -- \"$d\" 2>/dev/null) || return 1; case \"$m\" in ????????w[tT]*) ;; ????????w*) return 1;; ?????w*) set -- \"$d\" $m; upg_ok \"$5\" || return 1; d=\"$1\";; esac; [ \"$d\" = / ] && return 0; n=\"${d%/*}\"; [ -n \"$n\" ] || n=/; d=\"$n\"; done; }; no_ww() { m=$(PATH=/usr/bin:/bin ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; esac; return 0; }; under_home() { case \"$HOME\" in /*) ;; *) return 1;; esac; h=\"$HOME\"; while [ \"${#h}\" -gt 1 ]; do case \"$h\" in */) h=\"${h%/}\";; *) break;; esac; done; [ \"$h\" != \"/\" ] || return 1; case \"$1\" in \"$h\"|\"$h\"/*) return 0;; esac; rh=$(PATH=/usr/bin:/bin readlink -f -- \"$h\" 2>/dev/null || true); rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null || true); if [ -n \"$rh\" ] && [ \"$rh\" != \"/\" ] && [ -n \"$rp\" ]; then case \"$rp\" in \"$rh\"|\"$rh\"/*) return 0;; esac; fi; return 1; }; chk_hit() { [ -f \"$1\" ] && [ -x \"$1\" ] || return 1; hd=\"${1%/*}\"; [ -n \"$hd\" ] || hd=\"/\"; no_ww \"$hd\" && no_ww \"$1\" && anc_ok \"$hd\" || return 1; rp=$(PATH=/usr/bin:/bin readlink -f -- \"$1\" 2>/dev/null) || return 1; [ -n \"$rp\" ] || return 1; rhd=\"${rp%/*}\"; [ -n \"$rhd\" ] || rhd=\"/\"; no_ww \"$rhd\" && no_ww \"$rp\" && anc_ok \"$rhd\" || return 1; if under_home \"$1\"; then chk \"$hd\" && chk \"$1\" || return 1; fi; if under_home \"$rp\"; then chk \"$rhd\" && chk \"$rp\" || return 1; fi; return 0; }; path_hit() ( _ifs=\"$IFS\"; IFS=:; set -f; for _d in $PATH; do IFS=\"$_ifs\"; case \"$_d\" in /*) ;; *) continue;; esac; case \"$_d/\" in */./*|*/../*) continue;; esac; _p=\"$_d/$1\"; if [ -f \"$_p\" ] && [ -x \"$_p\" ] && chk_hit \"$_p\"; then printf '%s' \"$_p\"; exit 0; fi; done; exit 1 )"
}

// Strip trailing '/' characters from a non-root path so lstat inspects the link itself.
func xacStripTrailingSlashesLoop(p string, hi int64) string {
	if ((hi > 1) && (alAt(p, alWrap((hi - 1))) == 47)) {
		return xacStripTrailingSlashesLoop(p, alWrap((hi - 1)))
	} else {
		return alSub(p, 0, hi)
	}
}

// Return path with any redundant trailing slashes removed while preserving root "/".
func xacStripTrailingSlashes(p string) string {
	n := alLen(p)
	if (n <= 1) {
		return p
	} else {
		return xacStripTrailingSlashesLoop(p, n)
	}
}

// Check via sys-lstat whether a path entry itself is a symbolic link (S_IFLNK = 0120000).
// !caps: (!fs-ro !try)
func xacLstatSymlinkP(p string) bool {
	st := xacTryLstat(p)
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 40960))
}

// Check via sys-lstat whether a path entry itself is a non-symlink regular file (S_IFREG = 0100000).
// !caps: (!fs-ro !try)
func xacLstatRegularP(p string) bool {
	st := xacTryLstat(p)
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768))
}

// Tail-recursively split a path string on '/' into non-empty path segments.
func xacSplitPathSegsLoop(s string, i int64, n int64, start int64, acc XacStrList) XacStrList {
	if (i >= n) {
		return reverse(func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }())
	} else if (alAt(s, i) == 47) {
		acc2 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
		return xacSplitPathSegsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), acc2)
	} else {
		return xacSplitPathSegsLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Split a POSIX path into its non-empty '/' delimited segments.
func xacSplitPathSegs(s string) XacStrList {
	return xacSplitPathSegsLoop(s, 0, alLen(s), 0, nil)
}

// Pop the last component of a canonical absolute path, clamping at root "/".
func xacPathParent(cur string) string {
	n := alLen(cur)
	if (n <= 1) {
		return "/"
	} else {
		idx := xacLastSlash(cur, alWrap((n - 1)))
		if (idx <= 0) {
			return "/"
		} else {
			return alSub(cur, 0, idx)
		}
	}
}

// Walk canonical path segments via sys-lstat and sys-readlink (capped at 40 hops), matching readlink -f or -m.
// !caps: (!fs-ro !try)
func xacRealpathLoop(cur string, segs XacStrList, hops int64, allowMissing bool, trail bool) any {
	if (hops > 40) {
		return nil
	} else if (segs == nil) {
		if ((!alTruthy(allowMissing)) && alTruthy(trail) && (!(alEqual(cur, "/")))) {
			st := xacTryLstat(cur)
			if ((!(st == nil)) && (nth(3, st) == nil)) {
				return nil
			} else {
				return cur
			}
		} else {
			return cur
		}
	} else {
		seg := alHead(segs)
		rem := alTail(segs)
		if (alEqual(seg, "") || alEqual(seg, ".")) {
			return xacRealpathLoop(cur, rem, hops, allowMissing, trail)
		} else if alEqual(seg, "..") {
			return xacRealpathLoop(xacPathParent(cur), rem, hops, allowMissing, trail)
		} else {
			nextP := func() any { if alEqual(cur, "/") { return alCat("/", seg) }; return alCat(cur, "/", seg) }()
			st := xacTryLstat(nextP)
			if ((!(st == nil)) && ((nth(2, st) & 61440) == 40960)) {
				target := sysReadlink(nextP)
				if ((target == nil) || (alLen(target) == 0) || alTruthy(xacHasBadCtrlP(target))) {
					return nil
				} else {
					ttrail := ((alLen(target) > 1) && (alAt(target, -1) == 47))
					tsegs := xacSplitPathSegs(target)
					ntrail := func() any { if (rem == nil) { return alOr(trail, func() any { return ttrail }) }; return trail }()
					base := func() any { if alTruthy(xacAbsPathP(target)) { return "/" }; return cur }()
					return xacRealpathLoop(base, append(tsegs, rem), alWrap((hops + 1)), allowMissing, ntrail)
				}
			} else if alTruthy(allowMissing) {
				return xacRealpathLoop(nextP, rem, hops, true, trail)
			} else if (rem == nil) {
				return xacRealpathLoop(nextP, nil, hops, nil, trail)
			} else if ((!(st == nil)) && (!(nth(3, st) == nil))) {
				return xacRealpathLoop(nextP, rem, hops, nil, trail)
			} else {
				return nil
			}
		}
	}
}

// Canonicalize path using native syscalls without forking; allow-missing selects readlink -m vs -f rules.
// !caps: (!fs-ro !try)
func xacRealpathCore(path any, allowMissing bool) any {
	if ((path == nil) || (alLen(path) == 0) || alTruthy(xacHasBadCtrlP(path))) {
		return nil
	} else {
		trail := ((alLen(path) > 1) && (alAt(path, -1) == 47))
		absP := func() any {
			if alTruthy(xacAbsPathP(path)) {
				return path
			} else {
				cwd := xacCurrentDir()
				if (cwd == nil) {
					return nil
				} else {
					return xacPathJoin(cwd, path)
				}
			}
		}()
		if (absP == nil) {
			return nil
		} else {
			return xacRealpathLoop("/", xacSplitPathSegs(absP), 0, allowMissing, trail)
		}
	}
}

// Canonical absolute path of PATH (symlinks resolved, matching readlink -f) or nil.
// !caps: (!fs-ro !try)
func xacRealpath(path any) any {
	return xacRealpathCore(path, nil)
}

// Canonical absolute path of PATH allowing missing components (matching readlink -m) or nil.
// !caps: (!fs-ro !try)
func xacRealpathMissing(path any) any {
	return xacRealpathCore(path, true)
}

// Directory of the running binary, read from /proc/self/exe without forking (Linux, never argv[0]/CWD); without
// /proc (macOS) an absolute argv[0], or a relative one containing '/' (`build/alien`) canonicalized against the CWD.
// !caps: (!fs-ro !try)
func xacRealSelfDir(argv0 string) string {
	out := sysReadlink("/proc/self/exe")
	if ((!(out == nil)) && (alLen(out) > 1) && alTruthy(xacAbsPathP(out))) {
		return xacDirname(out)
	} else if alTruthy(xacAbsPathP(argv0)) {
		return xacDirname(argv0)
	} else if ((alLen(argv0) > 0) && (stringFind(argv0, "/", 0) >= 0)) {
		rp := xacRealpath(argv0)
		if (stringp(rp) && alTruthy(xacAbsPathP(rp))) {
			return xacDirname(rp)
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Zero-fork macOS host probe for the BSD userland and Apple OS symlink rules: no /proc and the SystemVersion.plist
// every macOS install ships is a regular file, so every Linux code path stays unchanged.
// !caps: (!fs-ro !try)
func xacHostIsMacosP() bool {
	return ((xacTryLstat("/proc/self") == nil) &&
		alTruthy(xacRegularFileP("/System/Library/CoreServices/SystemVersion.plist")))
}

// Physical directory ("/private/tmp" or "/private/var") behind the two root-owned Apple OS symlinks /tmp and /var
// on a macOS host, or nil for every other path, link target or host (which the symlink guards keep refusing).
// !caps: (!fs-ro !try)
func xacAppleOsSymlinkTarget(p string) any {
	if ((alEqual(p, "/tmp") || alEqual(p, "/var")) && alTruthy(xacHostIsMacosP())) {
		r := xaTry(
			func() any {
				return sysReadlink(p)
			},
		)
		tg := func() any { if alEq(alAt(r, 0), alSym("ok")) { return alAt(r, 1) }; return nil }()
		phys := alCat("/private", p)
		if (stringp(tg) &&
			(alEqual(tg, alCat("private", p)) || alEqual(tg, phys)) &&
			(!alTruthy(xacLstatSymlinkP("/private"))) &&
			(!alTruthy(xacLstatSymlinkP(phys))) &&
			alTruthy(xacDirP(phys))) {
			return phys
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// POSIX shell prelude for macOS-reachable scripts (GNU coreutils on Linux, BSD userland on macOS): `st FMT ARGS`
// runs GNU `stat -c FMT` or the BSD `stat -f` translation (%a %h %Y %Z %s %f %A), `cm_d` applies a directory mode
// clearing setgid (GNU 5-digit form), `mv_t` replaces a non-directory (`mv -fT` / `mv -fh`), `cp_mode` copies a
// mode (`chmod --reference`), `os_lnk` admits only the Apple /tmp and /var root symlinks, `sha256_` hashes stdin.
func xacShPortableFns() string {
	return "xp_bsd() { [ ! -e /proc/self ] && [ -f /System/Library/CoreServices/SystemVersion.plist ]; }; st() { _sf=$1; shift; if ! xp_bsd; then stat -c \"$_sf\" \"$@\"; return; fi; _so=; _sa=0; while [ -n \"$_sf\" ]; do case $_sf in %a*) _so=\"$_so@%Mp%Lp\"; _sa=1;; %h*) _so=\"$_so%l\";; %Y*) _so=\"$_so%m\";; %Z*) _so=\"$_so%c\";; %s*) _so=\"$_so%z\";; %f*) _so=\"$_so%Xp\";; %A*) _so=\"$_so%Sp\";; %?*) _so=\"$_so${_sf%\"${_sf#??}\"}\";; *) _so=\"$_so${_sf%\"${_sf#?}\"}\"; _sf=${_sf#?}; continue;; esac; _sf=${_sf#??}; done; if [ \"$_sa\" = 0 ]; then stat -f \"$_so\" \"$@\"; return; fi; _sr=$(stat -f \"$_so\" \"$@\") || return 1; printf '%s\\n' \"$_sr\" | sed 's/@0*\\([0-7]\\)/\\1/g'; }; cm_d() { chmod -- \"0$1\" \"$2\" 2>/dev/null || chmod -- \"$1\" \"$2\"; }; mv_t() { if xp_bsd; then if [ -d \"$2\" ] && [ ! -L \"$2\" ]; then return 1; fi; mv -fh -- \"$1\" \"$2\"; else mv -fT -- \"$1\" \"$2\"; fi; }; cp_mode() { if xp_bsd; then _cm=$(stat -f %Mp%Lp -- \"$1\") && chmod -- \"$_cm\" \"$2\"; else chmod --reference=\"$1\" -- \"$2\"; fi; }; os_lnk() { case $1 in /tmp|/var) ;; *) return 1;; esac; xp_bsd || return 1; _ot=$(readlink -- \"$1\" 2>/dev/null) || return 1; case $_ot in \"private$1\"|\"/private$1\") ;; *) return 1;; esac; [ ! -L /private ] && [ -d \"/private$1\" ] && [ ! -L \"/private$1\" ]; }; sha256_() { if xp_bsd; then shasum -a 256; else sha256sum; fi; }; "
}

// Join a candidate binary name onto dir only when dir is an absolute path.
func xacAbsJoin(dir string, name string) string {
	if alTruthy(xacAbsPathP(dir)) {
		return xacPathJoin(dir, name)
	} else {
		return ""
	}
}

// Tail-recursively join candidate tool binary names onto an absolute directory path.
func xacJoinAllLoop(dir string, names XacStrList, acc XacStrList) XacStrList {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xacJoinAllLoop(dir, alTail(names), alCons(xacAbsJoin(dir, alHead(names)), acc))
	}
}

// NOTE: the "self-dir" parameter threaded through the CLI is really argv[0]; the
// real directory of the running binary is computed lazily via /proc/$PPID/exe.
// Map candidate tool binary names onto an absolute directory path for sibling probing.
func xacJoinAll(dir string, names XacStrList) XacStrList {
	return xacJoinAllLoop(dir, names, nil)
}

// The real executable (kernel view, symlinks resolved) is always consulted first;
// argv0 is only a fallback when /proc is unavailable.  Never trust a dir next to a symlink.
// Returns (path . stat-tuple-or-nil), or nil if no tool is found.
// local
// !caps: (!fs-ro !exec !try)
func xacFindToolSt(argv0 string, names XacStrList) any {
	d := xacRealSelfDir(argv0)
	hit := xacProbeExecSt(xacJoinAll(d, names))
	if (!(hit == nil)) {
		return hit
	} else {
		w := xacWhichFirst(names)
		if (w == nil) {
			return nil
		} else {
			return alCons(w, nil)
		}
	}
}

// Resolve a sibling tool next to the running binary or via trusted PATH lookup.
// !caps: (!fs-ro !exec !try)
func xacFindTool(argv0 string, names XacStrList) any {
	hit := xacFindToolSt(argv0, names)
	if (hit == nil) {
		return nil
	} else {
		return alHead(hit)
	}
}

// Resolve the first candidate tool name available via trusted absolute PATH lookup.
// !caps: (!fs-ro !exec !try)
func xacWhichFirst(names XacStrList) any {
	if (names == nil) {
		return nil
	} else {
		hit := xacWhich(alHead(names))
		if (!(hit == nil)) {
			return hit
		} else {
			return xacWhichFirst(alTail(names))
		}
	}
}

// Read $TMPDIR without forking via /proc/self/environ, defaulting to /tmp when unset or empty.
// local
// !caps: (!fs-ro !exec !try)
func xacTmpBase() string {
	td := xacGetenv("TMPDIR")
	if (stringp(td) && (alLen(td) > 0)) {
		return td
	} else {
		return "/tmp"
	}
}

// Create a mode-0700 private temporary directory under $TMPDIR or /tmp using a single mktemp exec when possible.
// !caps: (!fs-ro !exec !try)
func xacMktempDir(pfx string) XacResult[string] {
	template := xacPathJoin(xacTmpBase(), alCat(pfx, ".XXXXXX"))
	ex := sysExec([]any{"mktemp", "-d", "--", template}, "")
	rc := nth(0, ex)
	out := xacTrim(nth(1, ex))
	if ((rc == 0) && (alLen(out) > 0)) {
		st := xacTryLstat(out)
		if ((!(st == nil)) && ((nth(2, st) & 4095) == 448)) {
			return alCons(true, out)
		} else {
			ch0 := sysExec([]any{"chmod", "--", "00700", out}, "")
			ch := func() any { if (nth(0, ch0) == 0) { return ch0 }; return sysExec([]any{"chmod", "--", "0700", out}, "") }()
			if (nth(0, ch) == 0) {
				return alCons(true, out)
			} else {
				xacRmTempDir(out)
				return alCons(nil, "failed to create private temporary directory")
			}
		}
	} else {
		return alCons(nil, "failed to create private temporary directory")
	}
}

// Recursively delete a temporary directory created by the CLI.
// !caps: !exec
func xacRmTempDir(dir any) any {
	if ((!(dir == nil)) && (alLen(dir) > 0)) {
		_ = sysExec([]any{"/bin/rm", "-rf", "--", dir}, "")
		return nil
	} else {
		return nil
	}
}

// Return true when every byte of s is an ASCII hex digit or '-'.
// local
func xacUuidCharsP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		c := alAt(s, i)
		if (((c >= 48) && (c <= 57)) || ((c >= 97) && (c <= 102)) || ((c >= 65) && (c <= 70)) || (c == 45)) {
			return xacUuidCharsP(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Read a 36-byte kernel CSPRNG UUID from /proc/sys/kernel/random/uuid without forking, or nil if unavailable.
// local
// !caps: (!fs-ro !try)
func xacReadProcUuid() any {
	r := xaTry(
		func() any {
			return readFile("/proc/sys/kernel/random/uuid")
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		s := xacTrim(alAt(r, 1))
		n := alLen(s)
		if ((n >= 36) && (n <= 64) && alTruthy(xacUuidCharsP(s, 0, n))) {
			return s
		} else {
			return nil
		}
	}
}

// Read the effective UID from procfs, or return nil if it cannot be established without a fork.
// local
// !caps: (!fs-ro !try)
func xacProcEuid() any {
	r := xaTry(
		func() any {
			return readFile("/proc/self/status")
		},
	)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		txt := alAt(r, 1)
		n := alLen(txt)
		pos := stringFind(txt, "\nUid:\t", 0)
		if (pos < 0) {
			return nil
		} else {
			p0 := alWrap((pos + 6))
			t1 := bytesFindByte(txt, p0, 9)
			if ((t1 < 0) || (alWrap((t1 + 1)) >= n)) {
				return nil
			} else {
				p1 := alWrap((t1 + 1))
				t2 := bytesFindByte(txt, p1, 9)
				euid := func() any { if (t2 > p1) { return alSub(txt, p1, t2) }; return "" }()
				if ((alLen(euid) > 0) && alTruthy(xacAllDigitsP(euid))) {
					return euid
				} else {
					return nil
				}
			}
		}
	}
}

// Restrict the pre-created staging-file path to callers proven not to be root.
// local
// !caps: (!fs-ro !try)
func xacProcEuidNonzeroP() bool {
	euid := xacProcEuid()
	return (alTruthy(euid) && (!(alEqual(euid, "0"))))
}

// Check whether Linux kernel fs.protected_symlinks is enabled ("1") via /proc without forking.
// local
// !caps: (!fs-ro !try)
func xacProtectedSymlinksP() bool {
	r := xaTry(
		func() any {
			return readFile("/proc/sys/fs/protected_symlinks")
		},
	)
	return (alEq(alAt(r, 0), alSym("ok")) && alEqual(xacTrim(alAt(r, 1)), "1"))
}

// Verify dir is safe for a pre-created mode-0600 CSPRNG staging file without a staging subdirectory:
// standard root-owned sticky temp dirs (/tmp, /var/tmp, /dev/shm) verified via lstat (non-symlink + sticky bit)
// under a non-root EUID with kernel protected_symlinks enabled, or a non-group/world-writable dir under a non-root EUID.
// local
// !caps: (!fs-ro !try)
func xacStagingDirSafeForFileP(dir string) bool {
	if (alEqual(dir, "/tmp") || alEqual(dir, "/var/tmp") || alEqual(dir, "/dev/shm")) {
		st := xacTryLstat(dir)
		return ((!(st == nil)) &&
			(!(nth(3, st) == nil)) &&
			alTruthy(func() any {
				mode := nth(2, st)
				return alAnd(
					((mode & 61440) == 16384),
					func() any {
						return alAnd(
							(!((mode & 512) == 0)),
							func() any {
								return alAnd(xacProcEuidNonzeroP(), func() any { return xacProtectedSymlinksP() })
							},
						)
					},
				)
			}()))
	} else {
		st := xacTryStat(dir)
		return ((!(st == nil)) &&
			(!(nth(3, st) == nil)) &&
			alTruthy(func() any {
				mode := nth(2, st)
				return alAnd(
					((mode & 61440) == 16384),
					func() any {
						return alAnd(((mode & 18) == 0), func() any { return xacProcEuidNonzeroP() })
					},
				)
			}()))
	}
}

// Write a private mode-0600 staging file with a kernel CSPRNG name, or return nil for directory staging.
// local
// !caps: (!fs !try)
func xacAllocStagingFile(dir string, body string) any {
	if ((alLen(dir) == 0) || (!alTruthy(xacStagingDirSafeForFileP(dir)))) {
		return nil
	} else {
		uuid := xacReadProcUuid()
		if (uuid == nil) {
			return nil
		} else {
			path := xacPathJoin(dir, alCat(".alien-build.", uuid))
			if (!(xacTryLstat(path) == nil)) {
				return nil
			} else {
				w := xaTry(
					func() any {
						return bytesWriteFile(body, path, 384)
					},
				)
				if (!(alEq(alAt(w, 0), alSym("ok")))) {
					stFail := xacTryLstat(path)
					if ((!(stFail == nil)) && (nth(3, stFail) == nil) && ((nth(2, stFail) & 61440) == 32768)) {
						_ = xaTry(
							func() any {
								return sysUnlink(path)
							},
						)
						return nil
					} else {
						return nil
					}
				} else {
					st := xacTryLstat(path)
					if ((!(st == nil)) &&
						(nth(3, st) == nil) &&
						((nth(2, st) & 61440) == 32768) &&
						(nth(0, st) == alLen(body)) &&
						((nth(2, st) & 511) == 384)) {
						return alCons(alSym("file"), path)
					} else {
						if ((!(st == nil)) && (nth(3, st) == nil) && ((nth(2, st) & 61440) == 32768)) {
							_ = xaTry(
								func() any {
									return sysUnlink(path)
								},
							)
							_ = nil
						}
						return nil
					}
				}
			}
		}
	}
}

// An explicit tool path without a slash is taken relative to the CWD ("./name"): the
// runtime never execs a bare name from the CWD, so make the intent explicit.
func xacExplicitPath(p any) any {
	if ((p == nil) || (alLen(p) == 0) || (xacLastSlash(p, alWrap((alLen(p) - 1))) >= 0)) {
		return p
	} else {
		return alCat("./", p)
	}
}

// Verify via kernel eaccess (test -x) that the current user can execute path, respecting noexec mounts and POSIX ACLs.
// !caps: (!fs-ro !exec !try)
func xacExecOkP(path string) bool {
	st := xacTryStat(path)
	if ((st == nil) ||
		alTruthy(nth(3, st)) ||
		(!((nth(2, st) & 61440) == 32768)) ||
		((nth(2, st) & 73) == 0)) {
		return nil
	} else {
		rc := nth(0, sysExec([]any{"test", "-x", path}, ""))
		if (rc == 127) {
			return (nth(0, sysExec([]any{"/bin/sh", "-c", "[ -x \"$1\" ]", "_", path}, "")) == 0)
		} else {
			return (rc == 0)
		}
	}
}

// Resolve a helper tool binary from an explicit CLI override, sibling executable dir, or trusted PATH.
// !caps: (!fs-ro !exec !try)
func xacResolveTool(opts XacOpts, key string, selfDir string, names XacStrList, label string, flag string) XacResult[string] {
	explicit := xacExplicitPath(alGet(opts, key))
	if (!(explicit == nil)) {
		if (alLen(explicit) == 0) {
			return alCons(nil, alCat(label, " binary path cannot be empty"))
		} else {
			st := xacTryStat(explicit)
			if (!alTruthy(xacStatRegularP(st))) {
				return alCons(nil, alCat(label, " binary not found: ", explicit))
			} else if (!(alTruthy(xacStatRegularExecP(st)) && alTruthy(xacExecOkP(explicit)))) {
				return alCons(nil, alCat(label, " binary is not executable: ", explicit))
			} else {
				return alCons(true, explicit)
			}
		}
	} else {
		hit := xacFindTool(selfDir, names)
		if (!(hit == nil)) {
			return alCons(true, hit)
		} else {
			return alCons(nil, alCat("no native ", alHead(names), " found (pass ", flag, " <path> or run 'make all')"))
		}
	}
}

// Resolve the native Alien compiler binary along with its cached stat tuple (when probed), avoiding redundant stats.
// local
// !caps: (!fs-ro !exec !try)
func xacResolveCompilerSt(opts XacOpts, selfDir string) XacResult[any] {
	explicit := xacExplicitPath(alGet(opts, "compiler"))
	if (!(explicit == nil)) {
		if (alLen(explicit) == 0) {
			return alCons(nil, "compiler binary path cannot be empty")
		} else {
			st := xacTryStat(explicit)
			if (!alTruthy(xacStatRegularP(st))) {
				return alCons(nil, alCat("compiler binary not found: ", explicit))
			} else if (!(alTruthy(xacStatRegularExecP(st)) && alTruthy(xacExecOkP(explicit)))) {
				return alCons(nil, alCat("compiler binary is not executable: ", explicit))
			} else {
				return alCons(true, alCons(explicit, st))
			}
		}
	} else {
		hit := xacFindToolSt(selfDir, []any{"alien-compiler", "xa_stage2"})
		if (!(hit == nil)) {
			return alCons(true, hit)
		} else {
			return alCons(nil, "no native compiler found (pass --compiler <path> or run 'make all')")
		}
	}
}

// Resolve the native Alien compiler binary (alien-compiler or xa_stage2) from --compiler, sibling dir, or PATH.
// !caps: (!fs-ro !exec !try)
func xacResolveCompiler(opts XacOpts, selfDir string) XacResult[string] {
	r := xacResolveCompilerSt(opts, selfDir)
	if alTruthy(alHead(r)) {
		return alCons(true, alHead(alTail(r)))
	} else {
		return r
	}
}

// Resolve the native incremental XAO linker binary (alien-link or xa_xao_linker).
// !caps: (!fs-ro !exec !try)
func xacResolveXaoLinker(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(
		opts,
		"xao-linker",
		selfDir,
		[]any{"alien-link", "xa_xao_linker"},
		"xao linker",
		"--xao-linker",
	)
}

// Resolve the native E-Graph optimizer binary (alien-opt).
// !caps: (!fs-ro !exec !try)
func xacResolveOptBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(opts, "opt-bin", selfDir, []any{"alien-opt"}, "optimizer", "--opt-bin")
}

// Resolve the native Lean 4 extractor binary (alien-lean).
// !caps: (!fs-ro !exec !try)
func xacResolveLeanBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(opts, "lean-bin", selfDir, []any{"alien-lean"}, "lean extractor", "--lean-bin")
}

// Resolve the native zero-dependency certifying verifier binary (alien-verify).
// !caps: (!fs-ro !exec !try)
func xacResolveVerifyBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(
		opts,
		"verify-bin",
		selfDir,
		[]any{"alien-verify"},
		"native verifier",
		"--verify-bin",
	)
}

// Resolve the native Alien source renderer binary (alien-render).
// !caps: (!fs-ro !exec !try)
func xacResolveRenderBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(opts, "render-bin", selfDir, []any{"alien-render"}, "render", "--render-bin")
}

// Resolve the native Alien formatter binary (alien-fmt).
// !caps: (!fs-ro !exec !try)
func xacResolveFmtBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(opts, "fmt-bin", selfDir, []any{"alien-fmt"}, "formatter", "--fmt-bin")
}

// Resolve the native AIR/MIR verifier binary (alien-ir-verify).
// !caps: (!fs-ro !exec !try)
func xacResolveIrVerifyBin(opts XacOpts, selfDir string) XacResult[string] {
	return xacResolveTool(
		opts,
		"ir-verify-bin",
		selfDir,
		[]any{"alien-ir-verify"},
		"ir verifier",
		"--ir-verify-bin",
	)
}

// Reverse-append a reversed prefix list onto a tail list in O(n) tail-recursive steps.
func xacRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xacRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Unlink a path only if it exists as a regular file.
// !caps: (!fs !try)
func xacSafeUnlink(path any) any {
	if ((!(path == nil)) && alTruthy(xacRegularFileP(path))) {
		return sysUnlink(path)
	} else {
		return nil
	}
}

// Print complete CLI usage, mode flags, backend options, and execution flags.
// !caps: !io
func xacPrintHelp() int64 {
	print(" .-- --.   Alien -- Agent Language: Immutable, Effect-safe, Native")
	print("(  \\ /  )  Pure-by-Default Native x86-64 / AArch64 / ELF64 Compiler CLI")
	print(" \\     /")
	print("  `- -'")
	print("")
	print("Usage: alien [options]")
	print("")
	print("Modes:")
	print(alCat("  --assemble [dir]          Assemble ", alStr(alLen(xacCompilerModules())), " compiler .aln modules -> <dir>/xa_compiler_all.aln"))
	print("  --file <path>             Input .aln source file to compile or extract")
	print("  --aln-manifest <path>     Manifest file listing .aln sources to compile")
	print("  --check-only              Run every compile check (types, uniqueness, caps), discard the artifact, never run")
	print("  --jit-aln <path>          Run in-process W^X JIT directly via native compiler")
	print("  --no-macro-cache          Bypass the private macro expansion cache")
	print("  --sandbox                 Run --jit-aln in Tier 1 hardened in-process sandbox")
	print("  --safe-jit                Run --jit-aln in Tier 2 OS-isolated seccomp-bpf sandbox (--caps none)")
	print("  --compile-daemon          Invoke native compiler --compile-daemon")
	print("  --daemon-input <file>     Batch stdin file for --compile-daemon")
	print("  --daemon-start            Start persistent background compile daemon in --daemon-dir")
	print("  --daemon-stop             Stop persistent background compile daemon")
	print("  --daemon-status           Report persistent compile daemon status")
	print("  --daemon-dir <dir>        Daemon socket/PID directory (default: private per-user 0700 dir)")
	print("  --eval-fast <code-str>    Evaluate Lisp snippet in warm daemon sandbox (with --run <fn>)")
	print("  --reader-self-test        Check the source readers against the compiler reader (tests/reader_corpus.aln)")
	print("  --verify                  Verify pure compilation + Lean 4 extraction + Lean 4 kernel")
	print("  --verify-native           Verify pure compilation + zero-dep native certifying verifier (alien-verify)")
	print("  --native                  Use native verifier backend with --verify (alias for --verify-native)")
	print("  --lean                    Extract pure Alien --file to Lean 4 via alien-lean")
	print("  --render <py|js|ts|rust|go|erl|cpp|compact>")
	print("                            Render Alien --file to human-readable or compact Alien syntax via alien-render")
	print("  --fmt                     Format/flatten Alien --file (let->let*, ->>, cond, and/or) via alien-fmt")
	print("  --fmt-in-place, -i        Format --file in place (implies --fmt; requires regular file)")
	print("  --fmt-check               Check if --file needs formatting (implies --fmt; exits non-zero on diff)")
	print("  --expand-macros           Expand pure defmacro forms in --file via native sandbox (stdout or --out <path>)")
	print("  --macroexpand             Alias for --expand-macros")
	print("  --emit-air                Emit verified AIR-H IR for --file (stdout or --out <path>)")
	print("  --emit-air-l              Emit verified AIR-L IR for --file (stdout or --out <path>)")
	print("  --setup-git-diff <py|js|ts|rust|go|erl>")
	print("                            Configure git diff.alien.textconv + .gitattributes for Alien files")
	print("")
	print("Target & Output:")
	print("  --acr                     Opt-in ACR M:N preemptive green-actor runtime (zero stock overhead)")
	print("  --runtime <stock|acr>     Actor runtime: stock (default) or acr (alias for --acr)")
	print("  --acr-coop                Cooperative ACR mode without preemption checkpoints (with --acr)")
	print("  --acr-rt-qos              Opt-in soft-real-time QoS build: stamps lib/acr_qos.aln enabled (with --acr)")
	print("  --acr-workers <N>         ACR worker thread count 1..256 (sets ALIEN_ACR_WORKERS=<N>)")
	print("  --no-actor-fastpath       Disable automatic stock delegation for actor-free programs under --acr")
	print("  --target <triple>         Target OS/arch (default: x86-64-linux; aarch64-apple-darwin on a macOS arm64 host)")
	print("                            Supported: x86-64-linux (x86_64-linux, x86-64), aarch64-linux (arm64-linux, aarch64),")
	print("                            aarch64-apple-darwin (arm64-apple-darwin, arm64-macos, arm64-apple-macos),")
	print("                            aarch64-apple-ios (arm64-ios), aarch64-apple-ios-sim (arm64-ios-sim),")
	print("                            aarch64-linux-android (arm64-android, android-arm64),")
	print("                            x86-64-linux-android (x86_64-linux-android, android-x64),")
	print("                            x86-64-pc-windows-msvc (x86_64-pc-windows-msvc, x86-64-windows, win64),")
	print("                            wasm32-unknown-unknown (wasm32, wasm32-web), wasm32-wasi (wasm32-wasip1),")
	print("                            x86-64-none (x86_64-none, x86_64-unknown-none, x86-64-unknown-none, x86_64-none-elf),")
	print("                            aarch64-none (arm64-none, aarch64-unknown-none, aarch64-none-elf)")
	print("  --a64-lse                 Force ARMv8.1-A LSE atomics on any AArch64 target (auto-ON on macOS, iOS-sim, iOS >= 16)")
	print("  --no-a64-lse              Force ARMv8.0 LL/SC atomics on any AArch64 target (overrides auto-LSE and ALIEN_A64_LSE)")
	print("  --a64-dotprod             Emit ARMv8.2-A +dotprod sdot on AArch64 (OFF by default on every AArch64 target)")
	print("  --no-a64-dotprod          Force ARMv8.0 baseline NEON for v.sdot on AArch64 (default on every AArch64 target)")
	print("  --bin, --out-elf <path>   Output ELF64 path (x86-64-linux/aarch64-linux; a clang-linked Mach-O on a macOS host;")
	print("                            default: temp file cleaned up after run)")
	print("  --out-obj <path>          Emit a relocatable object: ELF64 .o (Linux/Android), Mach-O .o (Apple),")
	print("                            COFF .obj (Windows) or a .wasm module (wasm32); zero external tools")
	print("  --lib                     Library mode (valid with --out-obj/--link-*; required on iOS targets, implied there)")
	print("  --lib-prefix <ident>      ASCII C identifier prefix for the 5 library lifecycle exports")
	print("  --lib-tc=gs|r15           x86-64-linux --lib TC base register: gs (default) or r15 (closed bundle, no %gs/arch_prctl)")
	print("  --freestanding            native --lib --out-obj (x86-64/aarch64-linux): zero-GC, zero-libc, 0-undef leaf .o")
	print("  --strict-c-abi            Reject narrow 61-bit i64/fixnum Alien params for C i64/int64_t export-c/callback entries")
	print("  --win64-leaf-tier2        x86-64-pc-windows-msvc --lib: allow Tier-2 bailout leaf exports (live-qualified baseline)")
	xacPrintHelpWasm()
	print("  --emit-header <path>      Emit deterministic C99/C++ header for exported C-ABI symbols")
	print("  --emit-modulemap <path>   Emit a Clang/Swift module.modulemap for the --emit-header header")
	print("  --android-api <N>         Android API level 21..99 for NDK linking (default: 26)")
	print("  --minos <ver>             Apple LC_BUILD_VERSION minos (major.minor[.patch], Apple targets only)")
	print("  --sdk-version <ver>       Apple LC_BUILD_VERSION sdk (major.minor[.patch], Apple targets only)")
	print("  --link-exe <path>         Emit temp .o and link native executable via host cc")
	print("  --link-shared <path>      Emit temp .o (--lib) and link shared library (.so/.dylib) via host cc")
	print("                            Android: <arch>-linux-android<N>-clang (NDK); Windows: lld-link or link.exe")
	print("                            with kernel32.lib ws2_32.lib bcrypt.lib; wasm32 has no link step (.wasm is final)")
	print("  --link-staticlib <path>   Emit temp .o (--lib) and archive static library (.a/.lib) via host ar")
	print("                            Apple: llvm-ar rcsD --format=darwin ($LLVM_AR or PATH; host ar only on macOS)")
	print("  --soname <name>           ELF DT_SONAME for --link-shared (Android: default output name, -z noexecstack -z text)")
	print("  --link-lib <name>         Repeatable library name (-l<name>) for --link-exe/--link-shared")
	print("  --link-dir <dir>          Repeatable library search dir (-L<dir>) for --link-exe/--link-shared")
	print("  --check-contracts         Enable runtime requires/ensures contract checks")
	print("  --verify-ir               Verify user AIR and backend invariants for ELF, native object, XAO, and Wasm32 builds")
	print("  --no-typecheck            Skip offline static type checking for fast scripting/JIT iteration")
	print("                            (preserves runtime type/memory safety guards and capability checks)")
	print("  --strict-types            Require explicit type annotations on all top-level defs and reject implicit any")
	print("  --caps <list>             Restrict static capabilities: none, all, or a comma list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi")
	print("                            Valid names: io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi (unknown names are an error)")
	print("  --                        End of options; arguments after -- are rejected (use --args for function arguments)")
	print("  --fast                    Use warm background compile daemon when eligible (x86-64; falls back to cold)")
	print("  --json                    Emit machine-readable single-line JSON output and diagnostics")
	print("  --dry-run                 Preview --setup-git-diff changes without writing config or files")
	print("  --opt                     Run proof-carrying E-Graph AST optimizer (alien-opt) before compile")
	print("  --opt-laws <path>         Custom agent rewrite laws file for --opt")
	print("  --opt-stats               Pass --stats to alien-opt and print OPT summary before compile")
	print("  --opt-bin <path>          Path to native alien-opt binary")
	print("  --out, --lean-out, --render-out <path>")
	print("                            Output path for --lean, --render, --expand-macros, --emit-air* (default: stdout)")
	print("  --module, --lean-module <Name>")
	print("                            Lean 4 namespace name for --lean (default: AlienExtracted)")
	print("  --stats                   Print stats summary in --lean or --render mode")
	print("  --lean-bin <path>         Path to native alien-lean binary")
	print("  --verify-bin <path>       Path to native alien-verify binary")
	print("  --annotate                Include original Alien signature comments in --render output")
	print("  --render-bin <path>       Path to native alien-render binary")
	print("  --fmt-bin <path>          Path to native alien-fmt binary")
	print("  --no-letstar              Disable nested let -> let* in --fmt mode")
	print("  --no-thread               Disable linear let* -> ->> in --fmt mode")
	print("  --no-cond                 Disable else-if -> cond in --fmt mode")
	print("  --no-and                  Disable then-guard/and/or flattening in --fmt mode")
	print("  --shake                   Dead-code elimination (tree-shaken ELF64; the default)")
	print("  --no-shake                Disable dead-code elimination")
	print("  -O1, --O1                 Default fast optimization tier (~45 ms cold compile)")
	print("  -O2, --O2                 Release optimization tier (leaf loops, peel inline, escape, FBIP, O2 peephole)")
	print("  -g, --debug-info          Add DWARF debug info, unwind tables and symbols (x86-64/AArch64 Linux, Apple Mach-O, wasm32); docs/DEBUG-INFO.md")
	print("  --debug-prefix-map O=N    With -g, write source paths under O as under N (repeatable; O may be relative)")
	print("  --diag-format=FMT         Diagnostic format: rich (source snippets + carets, default) or plain (also ALIEN_DIAG_PLAIN=1)")
	print("  --warn=KIND               Opt-in static warnings: unused, shadow, unreachable, non-exhaustive, implicit-any, or all (off by default; comma-list or repeatable)")
	print("  -Werror, --warn-error     Treat any emitted compiler warning as a fatal compile error")
	print("  --profile                 Compile instrumented ELF64 and pass --profile on run")
	print("  --profile-json            Compile instrumented ELF64 and pass --profile-json on run")
	print("  --trace <fn>              Trace function calls (or \"*\") during compiled execution")
	print("  --max-bytes <N>           Sandbox heap limit in bytes (--eval-fast: 1048576, --sandbox/--safe-jit: 4194304)")
	print("  --max-steps <N>           Sandbox step limit (default: 1000000)")
	print("  --timeout-ms <N>          Wall-clock timeout in ms for --safe-jit (default: 5000)")
	print("  --xao-cache <dir>         Incremental .xao object cache via native alien-link (xa_xao_linker)")
	print("  --auto-xao                Auto incremental .xao cache in <entry_dir>/.alien_xao_cache")
	print("  --mod-cache [dir]         All-target content-addressed module frontend cache (or ALIEN_MOD_CACHE)")
	print("  --lib-dir <dir>           Additional trusted search root for (import ...) modules")
	print("  --xao-linker <path>       Path to native alien-link (xa_xao_linker) binary")
	print("  --workers <N>             Parallel compile workers for --xao-cache")
	print("  --compiler, --native-compiler <path>")
	print("                            Native stage-2 compiler binary (auto-probes alien-compiler, xa_stage2)")
	xacPrintHelpFreestanding()
	xacPrintHelpRun()
	print("  --help, -h                Show this help message")
	return 0
}

// Print the opt-in freestanding wasm32 flags of the Target & Output help section (all off by default).
// !caps: !io
func xacPrintHelpWasm() int64 {
	print("  --wasm-no-eh              wasm32: emit no exception handling (no tag section, try or throw; errors trap)")
	print("                            a host exception thrown out of an extern-c import needs alien_wasm_reset()")
	print("                            from top level before the instance is reused")
	print("  --wasm-no-simd            wasm32: emit no v128 (runtime copies lowered to i64; loops stay scalar)")
	print("  --wasm-no-tail-call       wasm32: emit call + return instead of return_call / return_call_indirect")
	print("                            (self tail loops stay in constant stack; other tail-call chains use the host stack)")
	print("  --wasm-compact            wasm32: 192 KiB shadow stack, 4 KiB output buffer, 64 KiB FFI arena and nursery")
	print("  --wasm-strip              wasm32: omit the custom name section")
	print("  --wasm-min-pages <N>      wasm32: initial memory floor in 64 KiB pages, 1..65536 (default: min(128, max-pages))")
	print("  --wasm-max-pages <N>      wasm32: linear memory maximum in 64 KiB pages, 1..65536 (default: 4096)")
	print("  --wasm-stack-size <KiB>   wasm32: shadow root stack size in KiB, 128..16384 (default: 1024; 192 compact)")
	print("  --wasm-import-memory      wasm32-web: import non-shared env.memory (min/max pages) and omit section 5")
	print("  --wasm-embedded           wasm32: --wasm-no-eh --wasm-no-simd --wasm-no-tail-call --wasm-compact --wasm-strip")
	print("                            --wasm-min-pages 1 (no exception-handling, SIMD or tail-call proposal needed)")
	return 0
}

// Print the Execution help section (run-time flags forwarded to --run / --call / --jit-aln).
// !caps: !io
func xacPrintHelpRun() int64 {
	print("")
	print("Execution (--run / --call / --jit-aln):")
	print("  --run, --call <fn>        Exported function to invoke on compiled binary or JIT")
	print("  --args <sexp>             S-expression argument list for --run/--call")
	print("  --file-arg <path>         Pass file contents as string arg to --run/--call")
	print("  --aln-file-arg <path>     Pass parsed Alien forms from file as arg to --run/--call")
	print("  --raw                     Print raw string return value")
	print("  --format-program          Format returned Lisp forms as program")
	print("  --bench <N>               Run benchmark loop N iterations")
	print("  --gc-stats                Print GC statistics")
	print("  --gc-size <bytes>         Override the GC nursery size (1..4294967296 bytes; clamped to 64 KiB..1 GiB)")
	print("  --gc-max-heap <bytes>     Hard old-gen heap cap for native ELFs (1..4294967296 bytes; env ALIEN_MAX_HEAP)")
	return 0
}

// Construct the initial (empty) CLI options map.
func xacDefaultOpts() XacOpts {
	return map[any]any{}
}

// Consume a required string flag argument and continue parsing CLI options.
func xacTakeStr(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		return xacParseArgsLoop(alTail(rest), alPut(opts, key, alHead(rest)))
	}
}

// Validates one proper argument list, preserving its spelling and treating whitespace or comments as no arguments.
func xacValidateArgs(raw any) XacResult[any] {
	if (raw == nil) {
		return alCons(true, nil)
	} else {
		parsed := xacParseLisp(raw)
		forms := alTail(parsed)
		if (alHead(parsed) == nil) {
			return alCons(nil, alCat("invalid --args: ", forms))
		} else if (forms == nil) {
			return alCons(true, nil)
		} else if (pairp(forms) && (alTail(forms) == nil) && (xacProperListLenLoop(alHead(forms), 0) >= 0)) {
			return alCons(true, raw)
		} else {
			return alCons(nil, "invalid --args: expected exactly one proper list")
		}
	}
}

// Consume and validate a non-negative decimal integer flag argument and continue parsing.
func xacTakeUint(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing integer value for ", flag))
	} else {
		raw := alHead(rest)
		val := xacParseUint(raw)
		if (val == nil) {
			if (alEqual(key, "max-bytes") || alEqual(key, "max-steps") || alEqual(key, "timeout-ms")) {
				return alCons(nil, alCat(flag, " must be a positive decimal integer (in 61-bit range): ", raw))
			} else {
				return alCons(nil, alCat("invalid non-negative integer for ", flag, ": ", raw))
			}
		} else {
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, raw))
		}
	}
}

// Consume a positive byte count up to 4294967296 into option `key` (shared by `--gc-size` and `--gc-max-heap`).
func xacTakeGcBytes(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing integer value for ", flag))
	} else {
		raw := alHead(rest)
		val := xacParseUint(raw)
		if ((val == nil) || (val < 1) || (val > 4294967296)) {
			return alCons(nil, alCat("invalid ", flag, " (expected a byte count from 1 to 4294967296): ", raw))
		} else {
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, raw))
		}
	}
}

// Consume --gc-size: a positive byte count up to 4294967296, forwarded unchanged to every build and run mode, each
// of which clamps it to the runtime's 64 KiB..1 GiB nursery range. 0 is rejected (it used to mean the default heap for
// --file / --jit-aln runs but a 64 KiB nursery for --out-obj objects).
func xacTakeGcSize(flag string, rest XacStrList, opts XacOpts) XacResult[any] {
	return xacTakeGcBytes(flag, rest, opts, "gc-size")
}

// Record the hidden `--fp-contract=fast|off` float-contraction mode (forwarded to the compiler, inert until W13-D).
func xacSetFpContract(val string, rest XacStrList, opts XacOpts) XacResult[any] {
	if (alEqual(val, "fast") || alEqual(val, "off")) {
		return xacParseArgsLoop(rest, alPut(opts, "fp-contract", val))
	} else {
		return alCons(nil, alCat("invalid --fp-contract value: ", val, " (expected fast or off)"))
	}
}

// Validate and store `--diag-format=rich|plain` into opts.
func xacSetDiagFormat(val string, rest XacStrList, opts XacOpts) XacResult[any] {
	if (alEqual(val, "rich") || alEqual(val, "plain")) {
		return xacParseArgsLoop(rest, alPut(opts, "diag-format", val))
	} else {
		return alCons(nil, alCat("invalid --diag-format value: ", val, " (expected rich or plain)"))
	}
}

// Consume and validate `--diag-format <rich|plain>`.
func xacTakeDiagFormat(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --diag-format")
	} else {
		return xacSetDiagFormat(alHead(rest), alTail(rest), opts)
	}
}

// Validate and store a --runtime value ("stock" or "acr") into opts.
func xacSetRuntime(val string, rest XacStrList, opts XacOpts) XacResult[any] {
	if alEqual(val, "acr") {
		return xacParseArgsLoop(rest, alPut(alPut(opts, "acr", true), "runtime-set", true))
	} else if alEqual(val, "stock") {
		return xacParseArgsLoop(rest, alPut(alPut(opts, "acr", nil), "runtime-set", true))
	} else {
		return alCons(nil, alCat("invalid --runtime value: ", val, " (expected stock or acr)"))
	}
}

// Consume and validate the --runtime <stock|acr> flag.
func xacTakeRuntime(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --runtime (expected stock or acr)")
	} else {
		return xacSetRuntime(alHead(rest), alTail(rest), opts)
	}
}

// Validate and store an --acr-workers integer in 1..256 into opts.
func xacSetAcrWorkers(raw string, rest XacStrList, opts XacOpts) XacResult[any] {
	val := xacParseUint(raw)
	if ((val == nil) || (val < 1) || (val > 256)) {
		return alCons(nil, alCat("invalid --acr-workers value: ", raw, " (expected integer 1..256)"))
	} else {
		return xacParseArgsLoop(rest, alPut(opts, "acr-workers", alStr(val)))
	}
}

// Consume and validate the --acr-workers <1..256> flag.
func xacTakeAcrWorkers(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing integer value for --acr-workers (expected 1..256)")
	} else {
		return xacSetAcrWorkers(alHead(rest), alTail(rest), opts)
	}
}

// Return the canonical target triple selected in opts (defaulting to x86-64-linux).
func xacTargetName(opts XacOpts) string {
	return alNarrow[string](alMapGetOr(opts, "target", "x86-64-linux"))
}

// Check whether the parsed CLI options target aarch64-linux.
func xacA64TargetP(opts XacOpts) bool {
	return alEqual(alGet(opts, "target"), "aarch64-linux")
}

// Check whether the parsed CLI options target any AArch64 platform (Linux, Android, Darwin, iOS, or iOS Simulator).
func xacAnyA64TargetP(opts XacOpts) bool {
	return xacStartsWithP(xacTargetName(opts), "aarch64-")
}

// Check whether the parsed CLI options target aarch64-apple-darwin.
func xacDarwinTargetP(opts XacOpts) bool {
	return alEqual(alGet(opts, "target"), "aarch64-apple-darwin")
}

// Check whether the parsed CLI options target iOS or iOS Simulator.
func xacIosTargetP(opts XacOpts) bool {
	return (alEqual(alGet(opts, "target"), "aarch64-apple-ios") ||
		alEqual(alGet(opts, "target"), "aarch64-apple-ios-sim"))
}

// Check whether the parsed CLI options target any Apple Silicon platform (Darwin, iOS, or iOS Simulator).
func xacAppleTargetP(opts XacOpts) bool {
	return (alTruthy(xacDarwinTargetP(opts)) || alTruthy(xacIosTargetP(opts)))
}

// Check whether the parsed CLI options explicitly select a non-x86-64-linux target.
func xacNonX64TargetP(opts XacOpts) bool {
	tgt := alGet(opts, "target")
	return ((!(tgt == nil)) && (!(alEqual(tgt, "x86-64-linux"))))
}

// Check whether any object-emission or host-linking output flag is active (including the native macOS temporary
// link `darwin-tmp-link`).
func xacObjModeP(opts XacOpts) bool {
	return ((!(alGet(opts, "out-obj") == nil)) ||
		alTruthy(alGet(opts, "darwin-tmp-link")) ||
		(!(alGet(opts, "link-exe") == nil)) ||
		(!(alGet(opts, "link-shared") == nil)) ||
		(!(alGet(opts, "link-staticlib") == nil)))
}

// Check whether library mode is active (explicit --lib, iOS target, or --link-shared/--link-staticlib).
func xacEffectiveLibP(opts XacOpts) bool {
	return ((!(alGet(opts, "lib") == nil)) ||
		alTruthy(xacIosTargetP(opts)) ||
		(!(alGet(opts, "link-shared") == nil)) ||
		(!(alGet(opts, "link-staticlib") == nil)))
}

// Normalize target aliases to canonical triples before invoking the compiler.
func xacTargetTable() any {
	return []any{
		[]any{"x86-64-linux", "x86_64-linux", "x86-64"},
		[]any{"aarch64-linux", "arm64-linux", "aarch64"},
		[]any{
			"aarch64-apple-darwin",
			"arm64-apple-darwin",
			"arm64-macos",
			"arm64-apple-macos",
			"aarch64-darwin",
		},
		[]any{"aarch64-apple-ios", "arm64-ios"},
		[]any{"aarch64-apple-ios-sim", "arm64-ios-sim"},
		[]any{"aarch64-linux-android", "aarch64-android", "arm64-android", "android-arm64"},
		[]any{"x86-64-linux-android", "x86_64-linux-android", "android-x64"},
		[]any{"x86-64-pc-windows-msvc", "x86_64-pc-windows-msvc", "x86-64-windows", "win64"},
		[]any{"wasm32-unknown-unknown", "wasm32", "wasm32-web"},
		[]any{"wasm32-wasi", "wasm32-wasip1"},
		[]any{
			"x86-64-none",
			"x86_64-none",
			"x86_64-unknown-none",
			"x86-64-unknown-none",
			"x86_64-none-elf",
		},
		[]any{"aarch64-none", "arm64-none", "aarch64-unknown-none", "aarch64-none-elf"},
	}
}

// Scan the target table for a row whose canonical name or alias equals tgt, returning the canonical triple or nil.
func xacNormalizeTargetLoop(rows any, tgt string) any {
	if (rows == nil) {
		return nil
	} else if alTruthy(xacListContainsP(alHead(rows), tgt)) {
		return alHead(alHead(rows))
	} else {
		return xacNormalizeTargetLoop(alTail(rows), tgt)
	}
}

// Normalize a --target triple or accepted alias to its canonical triple, or nil if unsupported.
func xacNormalizeTarget(tgt string) any {
	return xacNormalizeTargetLoop(xacTargetTable(), tgt)
}

// Human-readable list of the 12 canonical --target triples for diagnostics.
func xacTargetExpectedMsg() string {
	return "expected x86-64-linux, aarch64-linux, aarch64-apple-darwin, aarch64-apple-ios, aarch64-apple-ios-sim, aarch64-linux-android, x86-64-linux-android, x86-64-pc-windows-msvc, wasm32-unknown-unknown, wasm32-wasi, x86-64-none, or aarch64-none"
}

// Consume and normalize the --target flag against all supported canonical triples and aliases, rejecting duplicates.
func xacTakeTarget(rest XacStrList, opts XacOpts) XacResult[any] {
	if alTruthy(alGet(opts, "target-set")) {
		return alCons(nil, "duplicate --target flag")
	} else if (rest == nil) {
		return alCons(nil, alCat("missing value for --target (", xacTargetExpectedMsg(), ")"))
	} else {
		tgt := alHead(rest)
		canon := xacNormalizeTarget(tgt)
		if (canon == nil) {
			return alCons(nil, alCat("invalid --target value: ", tgt, " (", xacTargetExpectedMsg(), ")"))
		} else {
			return xacParseArgsLoop(alTail(rest), alPut(alPut(opts, "target", canon), "target-set", true))
		}
	}
}

// Consume and validate --android-api <N> (Android API level 21..99; 64-bit NDK targets start at API 21).
func xacTakeAndroidApi(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --android-api (expected an integer API level 21..99)")
	} else {
		n := xacParseUint(alHead(rest))
		if ((!(n == nil)) && (n >= 21) && (n <= 99) && (alLen(alHead(rest)) <= 2)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "android-api", alHead(rest)))
		} else {
			return alCons(nil, alCat("invalid --android-api value: ", alHead(rest), " (expected an integer API level 21..99)"))
		}
	}
}

// Return the selected Android API level string (default 26, Android 8.0).
func xacAndroidApi(opts XacOpts) string {
	return alNarrow[string](alMapGetOr(opts, "android-api", "26"))
}

// Check whether the parsed CLI options target Android (aarch64-linux-android or x86-64-linux-android).
func xacAndroidTargetP(opts XacOpts) bool {
	return (alEqual(alGet(opts, "target"), "aarch64-linux-android") ||
		alEqual(alGet(opts, "target"), "x86-64-linux-android"))
}

// Check whether the parsed CLI options target Windows x64 (x86-64-pc-windows-msvc).
func xacWindowsTargetP(opts XacOpts) bool {
	return alEqual(alGet(opts, "target"), "x86-64-pc-windows-msvc")
}

// Check whether the parsed CLI options target WebAssembly (wasm32-unknown-unknown or wasm32-wasi).
func xacWasmTargetP(opts XacOpts) bool {
	return (alEqual(alGet(opts, "target"), "wasm32-unknown-unknown") ||
		alEqual(alGet(opts, "target"), "wasm32-wasi"))
}

// Check whether the parsed CLI options target a freestanding bare-metal platform (x86-64-none or aarch64-none).
func xacFreestandingTargetP(opts XacOpts) bool {
	return (alEqual(alGet(opts, "target"), "x86-64-none") ||
		alEqual(alGet(opts, "target"), "aarch64-none"))
}

// Check whether any opt-in wasm32 flag (--wasm-no-eh/-no-simd/-no-tail-call/-compact/-strip/-embedded/
// -import-memory/-min-pages/-max-pages/-stack-size) is set.
func xacWasmFlagsP(opts XacOpts) bool {
	return (alTruthy(alGet(opts, "wasm-no-eh")) ||
		alTruthy(alGet(opts, "wasm-no-simd")) ||
		alTruthy(alGet(opts, "wasm-no-tail-call")) ||
		alTruthy(alGet(opts, "wasm-compact")) ||
		alTruthy(alGet(opts, "wasm-strip")) ||
		alTruthy(alGet(opts, "wasm-embedded")) ||
		alTruthy(alGet(opts, "wasm-import-memory")) ||
		(!(alGet(opts, "wasm-min-pages") == nil)) ||
		(!(alGet(opts, "wasm-max-pages") == nil)) ||
		(!(alGet(opts, "wasm-stack-size") == nil)))
}

// Canonical `alien-link --target` triple for the 6 XAO-capable targets (Linux, Apple Silicon, Win64), or nil.
func xacXaoLinkTarget(opts XacOpts) any {
	tgt := xacTargetName(opts)
	if alEqual(tgt, "x86-64-linux") {
		return "x86_64-linux"
	} else if alEqual(tgt, "aarch64-linux") {
		return "aarch64-linux"
	} else if alEqual(tgt, "aarch64-apple-darwin") {
		return "aarch64-apple-darwin"
	} else if alEqual(tgt, "aarch64-apple-ios") {
		return "aarch64-apple-ios"
	} else if alEqual(tgt, "aarch64-apple-ios-sim") {
		return "aarch64-apple-ios-sim"
	} else if alEqual(tgt, "x86-64-pc-windows-msvc") {
		return "x86_64-pc-windows-msvc"
	} else {
		return nil
	}
}

// True when the selected target is supported by `alien-link` (`--xao-cache` / `--auto-xao`).
func xacXaoTargetP(opts XacOpts) bool {
	return (!(xacXaoLinkTarget(opts) == nil))
}

// Check whether the selected target can build a static --out-elf executable directly (Linux glibc-free ELF only).
func xacElfExeTargetP(opts XacOpts) bool {
	tgt := xacTargetName(opts)
	return (alEqual(tgt, "x86-64-linux") || alEqual(tgt, "aarch64-linux"))
}

// Return the object-only artifact hint used when a target cannot emit --out-elf executables.
func xacObjOnlyHint(opts XacOpts) string {
	if alTruthy(xacWasmTargetP(opts)) {
		return "use --out-obj <path.wasm>"
	} else if alTruthy(xacWindowsTargetP(opts)) {
		return "use --out-obj <path.obj>, --link-exe, --link-shared, or --link-staticlib"
	} else if alTruthy(xacAndroidTargetP(opts)) {
		return "use --out-obj <path.o>, --link-shared, --link-exe, or --link-staticlib"
	} else {
		return "use --out-obj <path.o>"
	}
}

// Return true if byte cc is an ASCII letter or underscore ([A-Za-z_]).
func xacCIdentHeadP(cc int64) bool {
	return (((cc >= 65) && (cc <= 90)) || ((cc >= 97) && (cc <= 122)) || (cc == 95))
}

// Return true if byte cc is an ASCII alphanumeric or underscore ([A-Za-z0-9_]).
func xacCIdentBodyP(cc int64) bool {
	return (alTruthy(xacCIdentHeadP(cc)) || ((cc >= 48) && (cc <= 57)))
}

// Tail-recursively verify all remaining bytes in a C identifier satisfy [A-Za-z0-9_].
func xacCIdentLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xacCIdentBodyP(alAt(s, i))) {
		return xacCIdentLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Return true iff s matches the strict ASCII C identifier grammar ^[A-Za-z_][A-Za-z0-9_]*$.
func xacCIdentP(s string) bool {
	n := alLen(s)
	return ((n > 0) && alTruthy(xacCIdentHeadP(alAt(s, 0))) && alTruthy(xacCIdentLoop(s, 1, n)))
}

// Consume and validate --lib-prefix <ident> against ^[A-Za-z_][A-Za-z0-9_]*$.
func xacTakeLibPrefix(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --lib-prefix")
	} else {
		pfx := alHead(rest)
		if alTruthy(xacCIdentP(pfx)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "lib-prefix", pfx))
		} else {
			return alCons(nil, alCat("invalid --lib-prefix value: ", pfx, " (must match ^[A-Za-z_][A-Za-z0-9_]*$)"))
		}
	}
}

// Validate and record --lib-tc value (`gs` or `r15`).
func xacSetLibTc(v string, rest XacStrList, opts XacOpts) XacResult[any] {
	if (alEqual(v, "gs") || alEqual(v, "r15")) {
		return xacParseArgsLoop(rest, alPut(opts, "lib-tc", v))
	} else {
		return alCons(nil, alCat("invalid --lib-tc value: ", v, " (expected gs or r15)"))
	}
}

// Consume and validate space-separated --lib-tc gs|r15.
func xacTakeLibTc(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --lib-tc (expected gs or r15)")
	} else {
		return xacSetLibTc(alHead(rest), alTail(rest), opts)
	}
}

// Split a dot-separated Apple version string into raw component strings without empty-segment loss.
func xacSplitDotsLoop(s string, i int64, n int64, start int64, acc XacStrList) XacStrList {
	if (i >= n) {
		return reverse(alCons(alSub(s, start, n), acc))
	} else if (alAt(s, i) == 46) {
		return xacSplitDotsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(alSub(s, start, i), acc))
	} else {
		return xacSplitDotsLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Parse a numeric Apple version component and check that it lies within [0, maxv].
func xacAppleVerPartOkP(part string, maxv int64) bool {
	v := xacParseUint(part)
	return ((!(v == nil)) && (v >= 0) && (v <= maxv))
}

// Validate an Apple version string major.minor[.patch] against Mach-O LC_BUILD_VERSION ranges.
func xacValidAppleVerP(s string) bool {
	if ((alLen(s) == 0) || alTruthy(xacHasBadPathCtrlP(s))) {
		return nil
	} else {
		parts := xacSplitDotsLoop(s, 0, alLen(s), 0, nil)
		cnt := alLen(parts)
		if (cnt == 2) {
			return (alTruthy(xacAppleVerPartOkP(nth(0, parts), 65535)) &&
				alTruthy(xacAppleVerPartOkP(nth(1, parts), 255)))
		} else if (cnt == 3) {
			return (alTruthy(xacAppleVerPartOkP(nth(0, parts), 65535)) &&
				alTruthy(xacAppleVerPartOkP(nth(1, parts), 255)) &&
				alTruthy(xacAppleVerPartOkP(nth(2, parts), 255)))
		} else {
			return nil
		}
	}
}

// Consume and validate --minos or --sdk-version as major.minor[.patch].
func xacTakeAppleVer(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag, " (expected major.minor[.patch])"))
	} else {
		ver := alHead(rest)
		if alTruthy(xacValidAppleVerP(ver)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, ver))
		} else {
			return alCons(nil, alCat("invalid ", flag, " value: ", ver, " (expected numeric major.minor[.patch])"))
		}
	}
}

// Consume and validate repeatable --link-lib / --link-dir arguments, rejecting empty, control-char, or flag-injecting prefixes.
func xacTakeLinkArg(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag))
	} else {
		val := alHead(rest)
		c0 := func() any { if (alLen(val) > 0) { return alAt(val, 0) }; return -1 }()
		if ((alLen(val) == 0) || alTruthy(xacHasBadPathCtrlP(val))) {
			return alCons(nil, alCat("invalid ", flag, " value (empty or contains control characters)"))
		} else if (c0 == 45) {
			return alCons(nil, alCat("invalid ", flag, " value: ", val, " (leading '-' is forbidden)"))
		} else if (alEqual(flag, "--link-lib") && ((c0 == 47) || (c0 == 92) || (c0 == 64))) {
			return alCons(nil, alCat("invalid --link-lib value: ", val, " (leading '/', '\\', or '@' is forbidden)"))
		} else {
			prev := alMapGetOr(opts, key, nil)
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, alCons(val, prev)))
		}
	}
}

// Validate a --render target language alias (py, js, ts, rust, go, erl, cpp/c++/cxx, compact/alien).
func xacValidRenderLangP(raw string) bool {
	low := stringDowncase(raw)
	return (alEqual(low, "py") ||
		alEqual(low, "python") ||
		alEqual(low, "js") ||
		alEqual(low, "javascript") ||
		alEqual(low, "ts") ||
		alEqual(low, "typescript") ||
		alEqual(low, "rust") ||
		alEqual(low, "rs") ||
		alEqual(low, "go") ||
		alEqual(low, "golang") ||
		alEqual(low, "erl") ||
		alEqual(low, "erlang") ||
		alEqual(low, "cpp") ||
		alEqual(low, "c++") ||
		alEqual(low, "cxx") ||
		alEqual(low, "compact") ||
		alEqual(low, "alien"))
}

// Consume and validate the --render language option.
func xacTakeRender(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --render (expected py, js, ts, rust, go, erl, cpp, or compact)")
	} else {
		lang := alHead(rest)
		if alTruthy(xacValidRenderLangP(lang)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "render", lang))
		} else {
			return alCons(nil, alCat("invalid --render value: ", lang, " (expected py, js, ts, rust, go, erl, cpp, or compact)"))
		}
	}
}

// Normalize a --setup-git-diff language alias to its canonical short name (py, js, ts, rust, go, erl).
func xacNormalizeGitDiffLang(raw string) any {
	low := stringDowncase(raw)
	if (alEqual(low, "py") || alEqual(low, "python")) {
		return "py"
	} else if (alEqual(low, "js") || alEqual(low, "javascript")) {
		return "js"
	} else if (alEqual(low, "ts") || alEqual(low, "typescript")) {
		return "ts"
	} else if (alEqual(low, "rust") || alEqual(low, "rs")) {
		return "rust"
	} else if (alEqual(low, "go") || alEqual(low, "golang")) {
		return "go"
	} else if (alEqual(low, "erl") || alEqual(low, "erlang")) {
		return "erl"
	} else {
		return nil
	}
}

// Consume and validate the --setup-git-diff language option.
func xacTakeGitDiff(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --setup-git-diff (expected py, js, ts, rust, go, or erl)")
	} else {
		raw := alHead(rest)
		norm := xacNormalizeGitDiffLang(raw)
		if (norm == nil) {
			return alCons(nil, alCat("invalid --setup-git-diff value: ", raw, " (expected py, js, ts, rust, go, or erl)"))
		} else {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "setup-git-diff", norm))
		}
	}
}

// Check whether a single capability token is one of the 10 supported static capability names.
func xacCapsFlagNameOkP(s string) bool {
	return (alEqual(s, "io") ||
		alEqual(s, "fs-ro") ||
		alEqual(s, "fs-rw") ||
		alEqual(s, "fs") ||
		alEqual(s, "net") ||
		alEqual(s, "exec") ||
		alEqual(s, "actors") ||
		alEqual(s, "jit") ||
		alEqual(s, "try") ||
		alEqual(s, "ffi"))
}

// Validate each comma-separated capability name in a --caps list.
func xacCapsPartsValidLoop(s string, n int64, start int64, i int64) bool {
	if (i >= n) {
		return xacCapsFlagNameOkP(alSub(s, start, n))
	} else if (alAt(s, i) == 44) {
		return (alTruthy(xacCapsFlagNameOkP(alSub(s, start, i))) &&
			alTruthy(xacCapsPartsValidLoop(s, n, alWrap((i + 1)), alWrap((i + 1)))))
	} else {
		return xacCapsPartsValidLoop(s, n, start, alWrap((i + 1)))
	}
}

// "none" / "all" / "*" / "" stand alone; otherwise every comma-separated name must be a known capability.
func xacCapsValidP(s string) bool {
	return (alEqual(s, "") ||
		alEqual(s, "none") ||
		alEqual(s, "all") ||
		alEqual(s, "*") ||
		alTruthy(xacCapsPartsValidLoop(s, alLen(s), 0, 0)))
}

// Consume, lowercase, and validate the --caps static capability specification.
func xacTakeCaps(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --caps")
	} else {
		v := stringDowncase(alHead(rest))
		if alTruthy(xacCapsValidP(v)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "caps", v))
		} else {
			return alCons(nil, alCat("invalid --caps value: ", alHead(rest), " (valid: none, all, or a comma-separated list of io, fs-ro, fs-rw, fs, net, exec, actors, jit, try, ffi)"))
		}
	}
}

// Consume the --assemble flag and its optional directory argument (defaulting to '.').
func xacTakeAssemble(rest XacStrList, opts XacOpts) XacResult[any] {
	if ((!(rest == nil)) && (!alTruthy(xacStartsWithDash(alHead(rest))))) {
		return xacParseArgsLoop(alTail(rest), alPut(opts, "assemble", alHead(rest)))
	} else {
		return xacParseArgsLoop(rest, alPut(opts, "assemble", "."))
	}
}

// Consume the --mod-cache flag and its optional directory argument ("" means auto-default dir).
func xacTakeModCache(rest XacStrList, opts XacOpts) XacResult[any] {
	if ((!(rest == nil)) && (!alTruthy(xacStartsWithDash(alHead(rest))))) {
		return xacParseArgsLoop(alTail(rest), alPut(opts, "mod-cache", alHead(rest)))
	} else {
		return xacParseArgsLoop(rest, alPut(opts, "mod-cache", ""))
	}
}

// Map simple single-key boolean CLI flags to their options map key, or nil when not a simple boolean flag.
// local
func xacBoolFlagKey(a string) any {
	if (alEqual(a, "--help") || alEqual(a, "-h")) {
		return "help"
	} else if alEqual(a, "--no-macro-cache") {
		return "no-macro-cache"
	} else if alEqual(a, "--reader-self-test") {
		return "reader-self-test"
	} else if alEqual(a, "--sandbox") {
		return "sandbox"
	} else if alEqual(a, "--safe-jit") {
		return "safe-jit"
	} else if alEqual(a, "--compile-daemon") {
		return "compile-daemon"
	} else if alEqual(a, "--daemon-start") {
		return "daemon-start"
	} else if alEqual(a, "--daemon-stop") {
		return "daemon-stop"
	} else if alEqual(a, "--daemon-status") {
		return "daemon-status"
	} else if alEqual(a, "--fast") {
		return "fast"
	} else if alEqual(a, "--verify") {
		return "verify"
	} else if alEqual(a, "--verify-native") {
		return "verify-native"
	} else if (alEqual(a, "--expand-macros") || alEqual(a, "--macroexpand")) {
		return "expand-macros"
	} else if alEqual(a, "--emit-air") {
		return "emit-air"
	} else if alEqual(a, "--emit-air-l") {
		return "emit-air-l"
	} else if alEqual(a, "--native") {
		return "native"
	} else if alEqual(a, "--json") {
		return "json"
	} else if alEqual(a, "--dry-run") {
		return "dry-run"
	} else if alEqual(a, "--check-only") {
		return "check-only"
	} else if alEqual(a, "--check-contracts") {
		return "check-contracts"
	} else if alEqual(a, "--verify-ir") {
		return "verify-ir"
	} else if alEqual(a, "--no-typecheck") {
		return "no-typecheck"
	} else if alEqual(a, "--strict-types") {
		return "strict-types"
	} else if alEqual(a, "--strict-c-abi") {
		return "strict-c-abi"
	} else if alEqual(a, "--win64-leaf-tier2") {
		return "win64-leaf-tier2"
	} else if alEqual(a, "--acr-coop") {
		return "acr-coop"
	} else if alEqual(a, "--acr-rt-qos") {
		return "acr-rt-qos"
	} else if alEqual(a, "--no-actor-fastpath") {
		return "no-actor-fastpath"
	} else if alEqual(a, "--lib") {
		return "lib"
	} else if alEqual(a, "--freestanding") {
		return "freestanding"
	} else if alEqual(a, "--wasm-no-eh") {
		return "wasm-no-eh"
	} else if alEqual(a, "--wasm-no-simd") {
		return "wasm-no-simd"
	} else if alEqual(a, "--wasm-no-tail-call") {
		return "wasm-no-tail-call"
	} else if alEqual(a, "--wasm-compact") {
		return "wasm-compact"
	} else if alEqual(a, "--wasm-strip") {
		return "wasm-strip"
	} else if alEqual(a, "--wasm-import-memory") {
		return "wasm-import-memory"
	} else if alEqual(a, "--wasm-embedded") {
		return "wasm-embedded"
	} else if alEqual(a, "--auto-xao") {
		return "auto-xao"
	} else if alEqual(a, "--raw") {
		return "raw"
	} else if alEqual(a, "--format-program") {
		return "format-program"
	} else if alEqual(a, "--gc-stats") {
		return "gc-stats"
	} else if alEqual(a, "--opt") {
		return "opt"
	} else if alEqual(a, "--opt-stats") {
		return "opt-stats"
	} else if alEqual(a, "--lean") {
		return "lean"
	} else if alEqual(a, "--annotate") {
		return "annotate"
	} else if alEqual(a, "--fmt") {
		return "fmt"
	} else if alEqual(a, "--no-letstar") {
		return "no-letstar"
	} else if alEqual(a, "--no-thread") {
		return "no-thread"
	} else if alEqual(a, "--no-cond") {
		return "no-cond"
	} else if alEqual(a, "--no-and") {
		return "no-and"
	} else if alEqual(a, "--stats") {
		return "stats"
	} else if alEqual(a, "--profile") {
		return "profile"
	} else if (alEqual(a, "-g") || alEqual(a, "--debug-info")) {
		return "debug-info"
	} else if (alEqual(a, "-Werror") || alEqual(a, "--warn-error")) {
		return "warn-error"
	} else if alEqual(a, "--alien-s") {
		return "alien-s"
	} else if alEqual(a, "--allow-priv-isa") {
		return "allow-priv-isa"
	} else if alEqual(a, "--allow-fp-simd") {
		return "allow-fp-simd"
	} else if alEqual(a, "--standalone-leaves") {
		return "standalone-leaves"
	} else if alEqual(a, "--emit-prelude") {
		return "emit-prelude"
	} else if alEqual(a, "--import-prelude") {
		return "import-prelude"
	} else if alEqual(a, "--model-unchecked-as-checked") {
		return "model-unchecked-as-checked"
	} else if alEqual(a, "--check") {
		return "check"
	} else if alEqual(a, "--verify-lean") {
		return "verify-lean"
	} else {
		return nil
	}
}

// Map simple string-valued CLI flags to their options map key, or nil when not a simple string flag.
// local
func xacStrFlagKey(a string) any {
	if alEqual(a, "--file") {
		return "file"
	} else if alEqual(a, "--aln-manifest") {
		return "manifest"
	} else if alEqual(a, "--jit-aln") {
		return "jit-aln"
	} else if alEqual(a, "--daemon-input") {
		return "daemon-input"
	} else if alEqual(a, "--daemon-dir") {
		return "daemon-dir"
	} else if alEqual(a, "--eval-fast") {
		return "eval-fast"
	} else if alEqual(a, "--verify-bin") {
		return "verify-bin"
	} else if alEqual(a, "--trace") {
		return "trace"
	} else if (alEqual(a, "--bin") || alEqual(a, "--out-elf")) {
		return "bin"
	} else if alEqual(a, "--out-obj") {
		return "out-obj"
	} else if alEqual(a, "--emit-header") {
		return "emit-header"
	} else if alEqual(a, "--emit-modulemap") {
		return "emit-modulemap"
	} else if alEqual(a, "--link-exe") {
		return "link-exe"
	} else if alEqual(a, "--link-shared") {
		return "link-shared"
	} else if alEqual(a, "--link-staticlib") {
		return "link-staticlib"
	} else if alEqual(a, "--soname") {
		return "soname"
	} else if (alEqual(a, "--native-compiler") || alEqual(a, "--compiler")) {
		return "compiler"
	} else if alEqual(a, "--xao-cache") {
		return "xao-cache"
	} else if alEqual(a, "--lib-dir") {
		return "lib-dir"
	} else if alEqual(a, "--xao-linker") {
		return "xao-linker"
	} else if (alEqual(a, "--run") || alEqual(a, "--call")) {
		return "run"
	} else if alEqual(a, "--args") {
		return "args"
	} else if alEqual(a, "--file-arg") {
		return "file-arg"
	} else if alEqual(a, "--aln-file-arg") {
		return "aln-file-arg"
	} else if alEqual(a, "--opt-laws") {
		return "opt-laws"
	} else if alEqual(a, "--opt-bin") {
		return "opt-bin"
	} else if (alEqual(a, "--lean-module") || alEqual(a, "--module")) {
		return "lean-module"
	} else if alEqual(a, "--lean-bin") {
		return "lean-bin"
	} else if alEqual(a, "--render-bin") {
		return "render-bin"
	} else if alEqual(a, "--fmt-bin") {
		return "fmt-bin"
	} else if alEqual(a, "--out-bin") {
		return "out-bin"
	} else if alEqual(a, "--emit-symmap") {
		return "emit-symmap"
	} else if alEqual(a, "--emit-mir") {
		return "emit-mir"
	} else if alEqual(a, "--base-addr") {
		return "base-addr"
	} else if alEqual(a, "--phys-addr") {
		return "phys-addr"
	} else if alEqual(a, "--entry") {
		return "entry"
	} else if alEqual(a, "--section") {
		return "section"
	} else if alEqual(a, "--sym-prefix") {
		return "sym-prefix"
	} else if alEqual(a, "--leaf-align") {
		return "leaf-align"
	} else if alEqual(a, "--trap-mode") {
		return "trap-mode"
	} else if alEqual(a, "--ir-verify-bin") {
		return "ir-verify-bin"
	} else if alEqual(a, "--roots") {
		return "roots"
	} else if alEqual(a, "--prelude-module") {
		return "prelude-module"
	} else if alEqual(a, "--mmio-model") {
		return "mmio-model"
	} else if alEqual(a, "--isa-oracle") {
		return "isa-oracle"
	} else if alEqual(a, "--lean-exe") {
		return "lean-exe"
	} else {
		return nil
	}
}

// Consume and validate --wasm-min-pages / --wasm-max-pages as an integer in 1..65536.
func xacTakeWasmPages(flag string, rest XacStrList, opts XacOpts, key string) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag, " (expected integer 1..65536)"))
	} else {
		raw := alHead(rest)
		n := xacParseUint(raw)
		if ((!(n == nil)) && (n >= 1) && (n <= 65536)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, key, alStr(n)))
		} else {
			return alCons(nil, alCat(flag, " expects a page count from 1 to 65536, got: ", raw))
		}
	}
}

// Consume and validate --wasm-stack-size as a KiB integer in 128..16384.
func xacTakeWasmStack(flag string, rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, alCat("missing value for ", flag, " (expected integer KiB 128..16384)"))
	} else {
		raw := alHead(rest)
		n := xacParseUint(raw)
		if ((!(n == nil)) && (n >= 128) && (n <= 16384)) {
			return xacParseArgsLoop(alTail(rest), alPut(opts, "wasm-stack-size", alStr(n)))
		} else {
			return alCons(nil, alCat(flag, " expects a KiB stack size from 128 to 16384, got: ", raw))
		}
	}
}

// Map one --warn category token to its bitmask (0 on unknown).
// local
func xacWarnCatBit(val string) int64 {
	if alEqual(val, "unused") {
		return 1
	} else if alEqual(val, "shadow") {
		return 2
	} else if alEqual(val, "unreachable") {
		return 4
	} else if alEqual(val, "non-exhaustive") {
		return 8
	} else if alEqual(val, "implicit-any") {
		return 16
	} else if alEqual(val, "all") {
		return 15
	} else {
		return 0
	}
}

// Merge a comma-separated --warn list into `cur`, returning `(cons t mask)` or `(cons nil err)`.
// local
func xacWarnParseList(val string, i int64, n int64, cur int64) XacResult[any] {
	cm := stringFind(val, ",", i)
	end := func() any { if (cm < 0) { return n }; return cm }()
	tok := alSub(val, i, end)
	bit := xacWarnCatBit(tok)
	if (bit == 0) {
		return alCons(nil, alCat("unknown --warn category (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all): ", tok))
	} else if (cm < 0) {
		return alCons(true, (cur | bit))
	} else {
		return xacWarnParseList(val, alWrap((cm + 1)), n, (cur | bit))
	}
}

// Validate and merge one or more comma-separated --warn categories into the options warn-mask bitset.
// local
func xacSetWarn(val string, rest XacStrList, opts XacOpts) XacResult[any] {
	cur := alMapGetOr(opts, "warn-mask", 0)
	r := xacWarnParseList(val, 0, alLen(val), cur)
	if alTruthy(alHead(r)) {
		return xacParseArgsLoop(rest, alPut(opts, "warn-mask", alTail(r)))
	} else {
		return r
	}
}

// Consume the argument following --warn and merge it into the options warn-mask bitset.
// local
func xacTakeWarn(rest XacStrList, opts XacOpts) XacResult[any] {
	if (rest == nil) {
		return alCons(nil, "missing value for --warn (expected unused, shadow, unreachable, non-exhaustive, implicit-any, or all)")
	} else {
		return xacSetWarn(alHead(rest), alTail(rest), opts)
	}
}

// Map unsigned-integer CLI flags to their options map key, or nil when not a simple uint flag.
// local
func xacUintFlagKey(a string) any {
	if alEqual(a, "--timeout-ms") {
		return "timeout-ms"
	} else if alEqual(a, "--max-bytes") {
		return "max-bytes"
	} else if alEqual(a, "--max-steps") {
		return "max-steps"
	} else if alEqual(a, "--workers") {
		return "workers"
	} else if alEqual(a, "--bench") {
		return "bench"
	} else {
		return nil
	}
}

// Parse all CLI argv tokens into a HAMT options map, rejecting unknown flags and post-'--' args.
func xacParseArgsLoop(args XacStrList, opts XacOpts) XacResult[any] {
	if (args == nil) {
		return alCons(true, opts)
	} else {
		a := alHead(args)
		rest := alTail(args)
		bk := xacBoolFlagKey(a)
		sk := func() any { if (bk == nil) { return xacStrFlagKey(a) }; return nil }()
		uk := func() any { if ((bk == nil) && (sk == nil)) { return xacUintFlagKey(a) }; return nil }()
		if (!(bk == nil)) {
			return xacParseArgsLoop(rest, alPut(opts, bk, true))
		} else if (!(sk == nil)) {
			return xacTakeStr(a, rest, opts, sk)
		} else if (!(uk == nil)) {
			return xacTakeUint(a, rest, opts, uk)
		} else if alEqual(a, "--assemble") {
			return xacTakeAssemble(rest, opts)
		} else if alEqual(a, "--mod-cache") {
			return xacTakeModCache(rest, opts)
		} else if alEqual(a, "--setup-git-diff") {
			return xacTakeGitDiff(rest, opts)
		} else if alEqual(a, "--caps") {
			return xacTakeCaps(rest, opts)
		} else if alEqual(a, "--acr") {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "acr", true), "runtime-set", true))
		} else if alEqual(a, "--runtime") {
			return xacTakeRuntime(rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--runtime=")) {
			return xacSetRuntime(alSub(a, 10, alLen(a)), rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--fp-contract=")) {
			return xacSetFpContract(alSub(a, 14, alLen(a)), rest, opts)
		} else if alEqual(a, "--diag-format") {
			return xacTakeDiagFormat(rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--diag-format=")) {
			return xacSetDiagFormat(alSub(a, 14, alLen(a)), rest, opts)
		} else if alEqual(a, "--warn") {
			return xacTakeWarn(rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--warn=")) {
			return xacSetWarn(alSub(a, 7, alLen(a)), rest, opts)
		} else if alEqual(a, "--acr-workers") {
			return xacTakeAcrWorkers(rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--acr-workers=")) {
			return xacSetAcrWorkers(alSub(a, 14, alLen(a)), rest, opts)
		} else if alEqual(a, "--target") {
			return xacTakeTarget(rest, opts)
		} else if alEqual(a, "--wasm-min-pages") {
			return xacTakeWasmPages(a, rest, opts, "wasm-min-pages")
		} else if alEqual(a, "--wasm-max-pages") {
			return xacTakeWasmPages(a, rest, opts, "wasm-max-pages")
		} else if alEqual(a, "--wasm-stack-size") {
			return xacTakeWasmStack(a, rest, opts)
		} else if alEqual(a, "--a64-lse") {
			return xacParseArgsLoop(rest, alPut(opts, "a64-lse", "on"))
		} else if alEqual(a, "--no-a64-lse") {
			return xacParseArgsLoop(rest, alPut(opts, "a64-lse", "off"))
		} else if alEqual(a, "--a64-dotprod") {
			return xacParseArgsLoop(rest, alPut(opts, "a64-dotprod", "on"))
		} else if alEqual(a, "--no-a64-dotprod") {
			return xacParseArgsLoop(rest, alPut(opts, "a64-dotprod", "off"))
		} else if alEqual(a, "--lib-prefix") {
			return xacTakeLibPrefix(rest, opts)
		} else if alEqual(a, "--lib-tc") {
			return xacTakeLibTc(rest, opts)
		} else if alTruthy(xacStartsWithP(a, "--lib-tc=")) {
			return xacSetLibTc(alSub(a, 9, alLen(a)), rest, opts)
		} else if alEqual(a, "--android-api") {
			return xacTakeAndroidApi(rest, opts)
		} else if alEqual(a, "--minos") {
			return xacTakeAppleVer(a, rest, opts, "minos")
		} else if alEqual(a, "--sdk-version") {
			return xacTakeAppleVer(a, rest, opts, "sdk-version")
		} else if alEqual(a, "--link-lib") {
			return xacTakeLinkArg(a, rest, opts, "link-libs-rev")
		} else if alEqual(a, "--link-dir") {
			return xacTakeLinkArg(a, rest, opts, "link-dirs-rev")
		} else if alEqual(a, "--debug-prefix-map") {
			return xacTakeLinkArg(a, rest, opts, "debug-prefix-map-rev")
		} else if alEqual(a, "--quoted-def") {
			return xacTakeRepStr(a, rest, opts, "quoted-defs-rev")
		} else if alEqual(a, "--source") {
			return xacTakeRepStr(a, rest, opts, "sources-rev")
		} else if alEqual(a, "--gc-size") {
			return xacTakeGcSize(a, rest, opts)
		} else if alEqual(a, "--gc-max-heap") {
			return xacTakeGcBytes(a, rest, opts, "gc-max-heap")
		} else if (alEqual(a, "--lean-out") || alEqual(a, "--out") || alEqual(a, "--render-out")) {
			prev := alGet(opts, "lean-out-flag")
			flg := func() any { if ((!(prev == nil)) && (!(alEqual(prev, "--out")))) { return prev }; return a }()
			return xacTakeStr(a, rest, alPut(opts, "lean-out-flag", flg), "lean-out")
		} else if alEqual(a, "--render") {
			return xacTakeRender(rest, opts)
		} else if (alEqual(a, "--fmt-in-place") || alEqual(a, "-i")) {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "fmt", true), "fmt-in-place", true))
		} else if alEqual(a, "--fmt-check") {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "fmt", true), "fmt-check", true))
		} else if alEqual(a, "--shake") {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "shake", true), "no-shake", nil))
		} else if alEqual(a, "--no-shake") {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "shake", nil), "no-shake", true))
		} else if (alEqual(a, "-O0") || alEqual(a, "--O0")) {
			return xacParseArgsLoop(
				rest,
				alPut(alPut(alPut(alPut(opts, "o0", true), "o2", nil), "opt-size", nil), "o1-set", nil),
			)
		} else if (alEqual(a, "-O1") || alEqual(a, "--O1")) {
			return xacParseArgsLoop(
				rest,
				alPut(alPut(alPut(alPut(opts, "o0", nil), "o2", nil), "opt-size", nil), "o1-set", true),
			)
		} else if (alEqual(a, "-O2") || alEqual(a, "--O2")) {
			return xacParseArgsLoop(rest, alPut(alPut(alPut(opts, "o0", nil), "o2", true), "opt-size", nil))
		} else if (alEqual(a, "-Os") || alEqual(a, "--Os")) {
			return xacParseArgsLoop(rest, alPut(alPut(alPut(opts, "o0", nil), "o2", true), "opt-size", true))
		} else if alEqual(a, "--profile-json") {
			return xacParseArgsLoop(rest, alPut(alPut(opts, "profile", true), "profile-json", true))
		} else if alEqual(a, "--") {
			if (rest == nil) {
				return alCons(true, opts)
			} else {
				return alCons(nil, alCat("arguments after -- are not supported (they would be silently ignored): ", alHead(rest), " (use --args for function arguments)"))
			}
		} else {
			return alCons(nil, alCat("unknown argument: ", a))
		}
	}
}

// Return true when a numeric option string parses to a strictly positive integer.
func xacPosUintStr(s any) bool {
	if (s == nil) {
		return nil
	} else {
		v := xacParseUint(s)
		return ((!(v == nil)) && (v > 0))
	}
}

// Prepend a flag/value pair onto a reversed argv accumulator when val is non-nil.
func xacPushOptKv(rev XacStrList, flag string, val any) XacStrList {
	if (val == nil) {
		return rev
	} else {
		return alCons(val, alCons(flag, rev))
	}
}

// Prepend a boolean flag onto a reversed argv accumulator when enabled.
func xacPushOptFlag(rev XacStrList, flag string, on any) XacStrList {
	if (on == nil) {
		return rev
	} else {
		return alCons(flag, rev)
	}
}

// Append execution-time flags (--args, --file-arg, --bench, GC, profiling) to a compiled binary command.
func xacAppendRunFlags(baseCmd XacStrList, opts XacOpts) XacStrList {
	r0 := reverse(baseCmd)
	r1 := xacPushOptKv(r0, "--args", alGet(opts, "args"))
	r2 := xacPushOptKv(r1, "--file-arg", alGet(opts, "file-arg"))
	r3 := xacPushOptKv(r2, "--aln-file-arg", alGet(opts, "aln-file-arg"))
	r4 := xacPushOptFlag(r3, "--raw", alGet(opts, "raw"))
	r5 := xacPushOptFlag(r4, "--format-program", alGet(opts, "format-program"))
	benchS := alGet(opts, "bench")
	r6 := func() any { if alTruthy(xacPosUintStr(benchS)) { return xacPushOptKv(r5, "--bench", benchS) }; return r5 }()
	r7 := xacPushOptFlag(r6, "--gc-stats", alGet(opts, "gc-stats"))
	gcszS := alGet(opts, "gc-size")
	r8 := func() any { if alTruthy(xacPosUintStr(gcszS)) { return xacPushOptKv(r7, "--gc-size", gcszS) }; return r7 }()
	r9 := func() any {
		if alTruthy(alGet(opts, "profile-json")) {
			return xacPushOptFlag(r8, "--profile-json", true)
		} else if alTruthy(alGet(opts, "profile")) {
			return xacPushOptFlag(r8, "--profile", true)
		} else {
			return r8
		}
	}()
	return reverse(r9)
}

// True when identifier name should be ignored by unused/shadow warnings (_-prefixed or keywords).
// local
func xacWarnIgnoredP(s string) bool {
	return ((alLen(s) == 0) ||
		(alAt(s, 0) == 95) ||
		alEqual(s, "&rest") ||
		alEqual(s, "->") ||
		alEqual(s, "t") ||
		alEqual(s, "nil"))
}

// Lowercased symbol string for non-nil symbols, or "" for all other values.
// local
func xacWarnSymStr(x any) string {
	if (symbolp(x) && (!(x == nil))) {
		return stringDowncase(alStr(x))
	} else {
		return ""
	}
}

// Lowercased head symbol name of a pair form, or "".
// local
func xacWarnHead(f any) string {
	if pairp(f) {
		return xacWarnSymStr(alHead(f))
	} else {
		return ""
	}
}

// Extract lowercased definition name from `foo` or `(foo a !e)`.
// local
func xacWarnDefName(hdr any) string {
	if (symbolp(hdr) && (!(hdr == nil))) {
		return stringDowncase(alStr(hdr))
	} else if pairp(hdr) {
		return xacWarnSymStr(alHead(hdr))
	} else {
		return ""
	}
}

// Extract binder symbol name from `x` or `(x T)`.
// local
func xacWarnBinderName(b any) string {
	if (symbolp(b) && (!(b == nil))) {
		return stringDowncase(alStr(b))
	} else if pairp(b) {
		return xacWarnSymStr(alHead(b))
	} else {
		return ""
	}
}

// Add parameter names from a parameter list into `env`.
// local
func xacWarnBindParams(ps any, env XacStrSet) XacStrSet {
	if (!pairp(ps)) {
		return env
	} else {
		nm := xacWarnBinderName(alHead(ps))
		return xacWarnBindParams(
			alTail(ps),
			func() any { if (alEqual(nm, "") || alEqual(nm, "&rest")) { return env }; return alPut(env, nm, true) }(),
		)
	}
}

// True when every element of `xs` is a `!`-prefixed capability/effect symbol (e.g. `(!io !fs)`).
// local
func xacWarnEffListLoop(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		s := xacWarnSymStr(alHead(xs))
		if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
			return xacWarnEffListLoop(alTail(xs))
		} else {
			panic("non-exhaustive")
		}
	}
}

// True when `xs` is a non-empty proper list of `!`-prefixed effect symbols, never a function call like `(!fn x)`.
// local
func xacWarnEffListP(xs any) bool {
	if (!pairp(xs)) {
		return nil
	} else {
		return xacWarnEffListLoop(xs)
	}
}

// Skip an optional `-> RetType` before a lambda body: lambdas take no body effect tag, so a leading `!x` or `(!f !x)` is an expression.
// local
func xacWarnSkipRet(body any) any {
	if (pairp(body) && alEqual(xacWarnSymStr(alHead(body)), "->") && pairp(alTail(body))) {
		return alTail(alTail(body))
	} else {
		return body
	}
}

// Skip optional `-> RetType` and optional effect tag (`!io` or `(!io !fs)`) before a function body.
// local
func xacWarnSkipRetEff(body any) any {
	b1 := func() any { if (pairp(body) && alEqual(xacWarnSymStr(alHead(body)), "->") && pairp(alTail(body))) { return alTail(alTail(body)) }; return body }()
	h := func() any { if pairp(b1) { return alHead(b1) }; return nil }()
	hs := xacWarnSymStr(h)
	isEff := alOr(((alLen(hs) > 1) && (alAt(hs, 0) == 33)), func() any { return xacWarnEffListP(h) })
	if (alTruthy(isEff) && pairp(alTail(b1))) {
		return alTail(b1)
	} else {
		return b1
	}
}

// Push all elements of a list onto worklist `stk`.
// local
func xacWarnPushList(xs any, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xacWarnPushList(alTail(xs), alCons(alHead(xs), stk))
	}
}

// Push all elements of vector `v` from `i` to `n` onto worklist `stk`.
// local
func xacWarnPushVec(v []any, i int64, n int64, stk []any) []any {
	if (i >= n) {
		return stk
	} else {
		return xacWarnPushVec(v, alWrap((i + 1)), n, alCons(alAt(v, i), stk))
	}
}

// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus `alias/` prefixes.
// Index of the last `/` byte in `s`, or -1 when absent.
// local
func xacWarnLastSlash(s string, i int64, n int64, last int64) int64 {
	if (i >= n) {
		return last
	} else {
		return xacWarnLastSlash(
			s,
			alWrap((i + 1)),
			n,
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Collect every symbol token appearing in `stk` (including quoted/quasiquoted forms) plus module qualifiers.
// local
func xacWarnCollectSymsStk(stk []any, acc XacStrSet) XacStrSet {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if (symbolp(x) && (!(x == nil))) {
			s := stringDowncase(alStr(x))
			sl := xacWarnLastSlash(s, 0, alLen(s), -1)
			a1 := alPut(acc, s, true)
			a2 := func() any { if (sl > 0) { return alPut(a1, alCat("@pfx:", alSub(s, 0, alWrap((sl + 1)))), true) }; return a1 }()
			return xacWarnCollectSymsStk(rest, a2)
		} else if pairp(x) {
			return xacWarnCollectSymsStk(alCons(alHead(x), alCons(alTail(x), rest)), acc)
		} else if vecp(x) {
			return xacWarnCollectSymsStk(xacWarnPushVec(x, 0, alLen(x), rest), acc)
		} else {
			return xacWarnCollectSymsStk(rest, acc)
		}
	}
}

// Increment counts in `cnts` for every key in `ks`.
// local
func xacWarnBumpCounts(ks XacStrList, cnts XacStrIntMap) XacStrIntMap {
	if (ks == nil) {
		return cnts
	} else {
		k := alHead(ks)
		return xacWarnBumpCounts(alTail(ks), alPut(cnts, k, alWrap((alMapGetOr(cnts, k, 0) + 1))))
	}
}

// Flatten top-level forms (unpacking `(module M ...)` bodies) while collecting `(export ...)` symbols.
// local
func xacWarnFlattenTop(forms any, acc []any, exps XacStrSet) struct{ Head []any; Tail XacStrSet } {
	if (!pairp(forms)) {
		return struct{ Head []any; Tail XacStrSet }{Head: reverse(acc), Tail: exps}
	} else {
		f := alHead(forms)
		h := xacWarnHead(f)
		if (alEqual(h, "module") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			return xacWarnFlattenTop(append(alTail(alTail(f)), alTail(forms)), acc, exps)
		} else if alEqual(h, "export") {
			return xacWarnFlattenTop(alTail(forms), alCons(f, acc), xacWarnCollectSymsStk(alTail(f), exps))
		} else {
			return xacWarnFlattenTop(alTail(forms), alCons(f, acc), exps)
		}
	}
}

// Build per-form symbol presence counts across all non-import top-level forms so imports never self-count.
// local
func xacWarnCountForms(forms []any, cnts XacStrIntMap) XacStrIntMap {
	if (forms == nil) {
		return cnts
	} else if alEqual(xacWarnHead(alHead(forms)), "import") {
		return xacWarnCountForms(alTail(forms), cnts)
	} else {
		fset := xacWarnCollectSymsStk([]any{alHead(forms)}, map[any]any{})
		return xacWarnCountForms(alTail(forms), xacWarnBumpCounts(mapKeys(fset), cnts))
	}
}

// True when any symbol in `:only` list `xs` appears in at least one non-import top-level form.
// local
func xacWarnAnyOnlyUsedP(xs any, cnts XacStrIntMap) bool {
	if (!pairp(xs)) {
		return nil
	} else {
		nm := xacWarnSymStr(alHead(xs))
		if ((alLen(nm) > 0) && (alMapGetOr(cnts, nm, 0) > 0)) {
			return true
		} else {
			return xacWarnAnyOnlyUsedP(alTail(xs), cnts)
		}
	}
}

// Inspect one `(import ...)` form and return a warning tuple `(vec "unused" sym msg "" 'import)` or nil.
// local
func xacWarnCheckImport(f any, cnts XacStrIntMap, exps XacStrSet) any {
	if (!(pairp(alTail(f)) && pairp(alTail(alTail(f))))) {
		return nil
	} else {
		modNm := xacWarnSymStr(nth(1, f))
		kw := xacWarnSymStr(nth(2, f))
		arg := func() any { if pairp(alTail(alTail(alTail(f)))) { return nth(3, f) }; return nil }()
		if alEqual(kw, ":as") {
			al := xacWarnSymStr(arg)
			if ((!alTruthy(xacWarnIgnoredP(al))) &&
				(alMapGetOr(cnts, alCat("@pfx:", al, "/"), 0) == 0) &&
				(!(alHas(exps, al)))) {
				return []any{
					"unused",
					modNm,
					alCat("unused import '", modNm, "' (alias '", al, "')"),
					"",
					alSym("import"),
				}
			} else {
				return nil
			}
		} else if (alEqual(kw, ":only") && pairp(arg)) {
			if ((!(alTruthy(xacWarnAnyOnlyUsedP(arg, cnts)))) &&
				(alMapGetOr(cnts, alCat("@pfx:", modNm, "/"), 0) == 0)) {
				return []any{"unused", modNm, alCat("unused import '", modNm, "'"), "", alSym("import")}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Check top-level private `def-`/`defun-local` definitions and explicit imports for unused items.
// local
func xacWarnTopUnused(forms []any, cnts XacStrIntMap, exps XacStrSet, acc [][]any) [][]any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		h := xacWarnHead(f)
		if ((alEqual(h, "def-") || alEqual(h, "defun-local")) && pairp(alTail(f))) {
			nm := xacWarnDefName(nth(1, f))
			if ((!alTruthy(xacWarnIgnoredP(nm))) &&
				(!(alEqual(nm, "main"))) &&
				(!(alEqual(nm, "xa-cli-main"))) &&
				(!(alHas(exps, nm))) &&
				(alMapGetOr(cnts, nm, 0) <= 1)) {
				return xacWarnTopUnused(
					alTail(forms),
					cnts,
					exps,
					alCons([]any{"unused", nm, alCat("unused private function '", nm, "'"), "", alSym("def")}, acc),
				)
			} else {
				return xacWarnTopUnused(alTail(forms), cnts, exps, acc)
			}
		} else if alEqual(h, "import") {
			w := xacWarnCheckImport(f, cnts, exps)
			return xacWarnTopUnused(
				alTail(forms),
				cnts,
				exps,
				func() any { if alTruthy(w) { return alCons(w, acc) }; return acc }(),
			)
		} else {
			return xacWarnTopUnused(alTail(forms), cnts, exps, acc)
		}
	}
}

// Collect bare nullary constructor names from `(data TypeName Ctor1 (Ctor2 ...) ...)` clauses into `acc`.
// local
func xacWarnAddDataCtors(cs any, acc XacStrSet) XacStrSet {
	if (!pairp(cs)) {
		return acc
	} else {
		c := alHead(cs)
		return xacWarnAddDataCtors(
			alTail(cs),
			func() any { if (symbolp(c) && (!(c == nil))) { return alPut(acc, stringDowncase(alStr(c)), true) }; return acc }(),
		)
	}
}

// Collect all nullary `(data ...)` constructor names declared in `forms` into a lowercase name set.
// local
func xacWarnCollectCtors(forms []any, acc XacStrSet) XacStrSet {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		h := xacWarnHead(f)
		if (alEqual(h, "data") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			return xacWarnCollectCtors(alTail(forms), xacWarnAddDataCtors(alTail(alTail(f)), acc))
		} else {
			return xacWarnCollectCtors(alTail(forms), acc)
		}
	}
}

// True when symbol `p` in a `match` pattern binds a local variable (not wildcard, bool, keyword, qualified, or nullary ctor).
// local
func xacWarnPatVarP(p any, ctors XacStrSet) bool {
	if (!(symbolp(p) && (!(p == nil)))) {
		return nil
	} else {
		raw := alStr(p)
		if (alLen(raw) == 0) {
			return nil
		} else {
			c0 := alAt(raw, 0)
			low := stringDowncase(raw)
			return ((!(c0 == 58)) &&
				(stringFind(raw, "/", 0) < 0) &&
				(!(alHas(ctors, low))) &&
				(!(alEqual(low, "_"))) &&
				(!(alEqual(low, "t"))) &&
				(!(alEqual(low, "nil"))) &&
				(!(alEqual(low, "else"))) &&
				(!(alEqual(low, "&rest"))))
		}
	}
}

// Extract binders and sub-patterns from `(record ...)` field specs, ignoring `:opt` default expressions.
// local
func xacWarnBindRecFields(fs any, stk []any, env XacStrSet) struct{ Head []any; Tail XacStrSet } {
	if (!pairp(fs)) {
		return struct{ Head []any; Tail XacStrSet }{Head: stk, Tail: env}
	} else {
		f := alHead(fs)
		if (!pairp(f)) {
			return xacWarnBindRecFields(alTail(fs), stk, env)
		} else {
			ks := xacWarnSymStr(alHead(f))
			r := alTail(f)
			if (r == nil) {
				e1 := func() any { if ((alLen(ks) > 1) && (alAt(ks, 0) == 58)) { return alPut(env, alSub(ks, 1, alLen(ks)), true) }; return env }()
				return xacWarnBindRecFields(alTail(fs), stk, e1)
			} else if (alEqual(xacWarnSymStr(alHead(r)), ":opt") && pairp(alTail(r))) {
				return xacWarnBindRecFields(alTail(fs), alCons(nth(1, r), stk), env)
			} else {
				return xacWarnBindRecFields(alTail(fs), alCons(alHead(r), stk), env)
			}
		}
	}
}

// Collect `:opt` default expressions and nested sub-patterns from `(record ...)` field specs.
// local
func xacWarnRecDflts(fs any, stk []any, acc []any) struct{ Head []any; Tail []any } {
	if (!pairp(fs)) {
		return struct{ Head []any; Tail []any }{Head: stk, Tail: acc}
	} else {
		f := alHead(fs)
		if (pairp(f) && pairp(alTail(f))) {
			r := alTail(f)
			if (alEqual(xacWarnSymStr(alHead(r)), ":opt") && pairp(alTail(r))) {
				acc1 := func() any { if pairp(alTail(alTail(r))) { return alCons(nth(2, r), acc) }; return acc }()
				return xacWarnRecDflts(alTail(fs), alCons(nth(1, r), stk), acc1)
			} else {
				return xacWarnRecDflts(alTail(fs), alCons(alHead(r), stk), acc)
			}
		} else {
			return xacWarnRecDflts(alTail(fs), stk, acc)
		}
	}
}

// Collect all `:opt` default expressions embedded in `(record ...)` patterns so free-var and shadow walks visit them.
// local
func xacWarnCollectPatDflts(stk []any, acc []any) []any {
	if (stk == nil) {
		return acc
	} else {
		p := alHead(stk)
		rest := alTail(stk)
		if (!pairp(p)) {
			return xacWarnCollectPatDflts(rest, acc)
		} else {
			h := xacWarnSymStr(alHead(p))
			if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
				return xacWarnCollectPatDflts(rest, acc)
			} else if alEqual(h, ":") {
				return xacWarnCollectPatDflts(
					func() any { if pairp(alTail(p)) { return alCons(nth(1, p), rest) }; return rest }(),
					acc,
				)
			} else if alEqual(h, "record") {
				r := xacWarnRecDflts(alTail(p), rest, acc)
				return xacWarnCollectPatDflts(alHead(r), alTail(r))
			} else {
				return xacWarnCollectPatDflts(xacWarnPushList(alTail(p), rest), acc)
			}
		}
	}
}

// Bind pattern variables from a `match` pattern into `env`.
// local
func xacWarnBindPatStk(stk []any, ctors XacStrSet, env XacStrSet) XacStrSet {
	if (stk == nil) {
		return env
	} else {
		p := alHead(stk)
		rest := alTail(stk)
		if alTruthy(xacWarnPatVarP(p, ctors)) {
			return xacWarnBindPatStk(rest, ctors, alPut(env, stringDowncase(alStr(p)), true))
		} else if pairp(p) {
			h := xacWarnSymStr(alHead(p))
			if (alEqual(h, "quote") || alEqual(h, "quasiquote")) {
				return xacWarnBindPatStk(rest, ctors, env)
			} else if alEqual(h, ":") {
				return xacWarnBindPatStk(
					func() any { if pairp(alTail(p)) { return alCons(nth(1, p), rest) }; return rest }(),
					ctors,
					env,
				)
			} else if alEqual(h, "record") {
				r := xacWarnBindRecFields(alTail(p), rest, env)
				return xacWarnBindPatStk(alHead(r), ctors, alTail(r))
			} else {
				return xacWarnBindPatStk(xacWarnPushList(alTail(p), rest), ctors, env)
			}
		} else {
			return xacWarnBindPatStk(rest, ctors, env)
		}
	}
}

// True when `target` is bound by any pair in `bnds` (let binding list).
// local
func xacWarnBndsBindP(bnds any, target string) bool {
	if (!pairp(bnds)) {
		return nil
	} else {
		b := alHead(bnds)
		if (pairp(b) && alEqual(xacWarnBinderName(alHead(b)), target)) {
			return true
		} else {
			return xacWarnBndsBindP(alTail(bnds), target)
		}
	}
}

// Push binding init expressions of `let` onto `stk` with `qq=0`.
// local
func xacWarnPushLetInits(bnds any, stk []any) []any {
	if (!pairp(bnds)) {
		return stk
	} else {
		b := alHead(bnds)
		return xacWarnPushLetInits(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), 0), stk) }; return stk }(),
		)
	}
}

// Push `let*` init expressions (and `body` if `target` is never rebound) onto `stk` until `target` is shadowed.
// local
func xacWarnPushLetstarFree(bnds any, body any, target string, stk []any) []any {
	if (!pairp(bnds)) {
		return xacWarnPushQlist(body, 0, stk)
	} else {
		b := alHead(bnds)
		s1 := func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(alCons(nth(1, b), 0), stk) }; return stk }()
		if (pairp(b) && alEqual(xacWarnBinderName(alHead(b)), target)) {
			return s1
		} else {
			return xacWarnPushLetstarFree(alTail(bnds), body, target, s1)
		}
	}
}

// Push list elements paired with quasiquote depth `qq` onto `stk`.
// local
func xacWarnPushQlist(xs any, qq int64, stk []any) []any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xacWarnPushQlist(alTail(xs), qq, alCons(alCons(alHead(xs), qq), stk))
	}
}

// Push `case` clause body expressions onto `stk`, skipping quoted key datums.
// local
func xacWarnPushCaseFree(cls any, stk []any) []any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		return xacWarnPushCaseFree(
			alTail(cls),
			func() any { if (pairp(cl) && pairp(alTail(cl))) { return xacWarnPushQlist(alTail(cl), 0, stk) }; return stk }(),
		)
	}
}

// Push `match` record-pattern defaults and non-shadowed clause bodies onto `stk`.
// local
func xacWarnPushMatchFree(cls any, target string, ctors XacStrSet, stk []any) []any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			dflts := xacWarnCollectPatDflts([]any{alHead(cl)}, nil)
			s1 := xacWarnPushQlist(dflts, 0, stk)
			s2 := func() any { if (!(alHas(xacWarnBindPatStk([]any{alHead(cl)}, ctors, map[any]any{}), target))) { return xacWarnPushQlist(alTail(cl), 0, s1) }; return s1 }()
			return xacWarnPushMatchFree(alTail(cls), target, ctors, s2)
		} else {
			return xacWarnPushMatchFree(alTail(cls), target, ctors, stk)
		}
	}
}

// Collect all locally defined `defmacro` names in `forms` into a lowercase name set.
// local
func xacWarnCollectLocalMacros(forms []any, acc XacStrSet) XacStrSet {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		h := xacWarnHead(f)
		if (alEqual(h, "defmacro") && pairp(alTail(f))) {
			nm := xacWarnDefName(nth(1, f))
			return xacWarnCollectLocalMacros(
				alTail(forms),
				func() any { if alEqual(nm, "") { return acc }; return alPut(acc, nm, true) }(),
			)
		} else {
			return xacWarnCollectLocalMacros(alTail(forms), acc)
		}
	}
}

// Explicit-stack lexical free-variable check: true when `target` appears free in `stk` (or a local macro call could capture it).
// local
func xacWarnFreeStk(target string, ctx struct{ Head XacStrSet; Tail XacStrSet }, stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		it := alHead(stk)
		ex := alHead(it)
		qq := alTail(it)
		rest := alTail(stk)
		if (symbolp(ex) && (!(ex == nil))) {
			if ((qq == 0) && alEqual(stringDowncase(alStr(ex)), target)) {
				return true
			} else {
				return xacWarnFreeStk(target, ctx, rest)
			}
		} else if (!pairp(ex)) {
			return xacWarnFreeStk(target, ctx, rest)
		} else {
			h := xacWarnSymStr(alHead(ex))
			args := alTail(ex)
			if ((qq == 0) && alEqual(h, "quote")) {
				return xacWarnFreeStk(target, ctx, rest)
			} else if alEqual(h, "quasiquote") {
				return xacWarnFreeStk(target, ctx, xacWarnPushQlist(args, alWrap((qq + 1)), rest))
			} else if (alEqual(h, "unquote") || alEqual(h, "unquote-splicing")) {
				if (qq > 0) {
					return xacWarnFreeStk(target, ctx, xacWarnPushQlist(args, alWrap((qq - 1)), rest))
				} else {
					return xacWarnFreeStk(target, ctx, rest)
				}
			} else if (qq > 0) {
				return xacWarnFreeStk(
					target,
					ctx,
					alCons(alCons(alHead(ex), qq), alCons(alCons(alTail(ex), qq), rest)),
				)
			} else if alHas(ctx.Head, h) {
				return true
			} else if ((alEqual(h, "let") || alEqual(h, "par-let")) && pairp(args)) {
				named := (alEqual(h, "let") && symbolp(alHead(args)) && (!(alHead(args) == nil)) && pairp(alTail(args)))
				lname := func() any { if alTruthy(named) { return xacWarnSymStr(alHead(args)) }; return "" }()
				bnds := func() any { if alTruthy(named) { return nth(1, args) }; return alHead(args) }()
				body := func() any { if alTruthy(named) { return alTail(alTail(args)) }; return alTail(args) }()
				s1 := xacWarnPushLetInits(bnds, rest)
				s2 := func() any { if (alEqual(lname, target) || alTruthy(xacWarnBndsBindP(bnds, target))) { return s1 }; return xacWarnPushQlist(body, 0, s1) }()
				return xacWarnFreeStk(target, ctx, s2)
			} else if (alEqual(h, "let*") && pairp(args)) {
				return xacWarnFreeStk(target, ctx, xacWarnPushLetstarFree(alHead(args), alTail(args), target, rest))
			} else if (alEqual(h, "lambda") && pairp(args)) {
				if alHas(xacWarnBindParams(alHead(args), map[any]any{}), target) {
					return xacWarnFreeStk(target, ctx, rest)
				} else {
					return xacWarnFreeStk(target, ctx, xacWarnPushQlist(xacWarnSkipRet(alTail(args)), 0, rest))
				}
			} else if ((alEqual(h, "bind") || alEqual(h, "mv-let")) && pairp(args) && pairp(alTail(args))) {
				s1 := alCons(alCons(nth(1, args), 0), rest)
				s2 := func() any { if alHas(xacWarnBindParams(alHead(args), map[any]any{}), target) { return s1 }; return xacWarnPushQlist(alTail(alTail(args)), 0, s1) }()
				return xacWarnFreeStk(target, ctx, s2)
			} else if (alEqual(h, "case") && pairp(args)) {
				return xacWarnFreeStk(
					target,
					ctx,
					alCons(alCons(alHead(args), 0), xacWarnPushCaseFree(alTail(args), rest)),
				)
			} else if ((alEqual(h, "match") || alEqual(h, "recv-match-timeout")) && pairp(args)) {
				return xacWarnFreeStk(
					target,
					ctx,
					alCons(alCons(alHead(args), 0), xacWarnPushMatchFree(alTail(args), target, ctx.Tail, rest)),
				)
			} else if alEqual(h, "recv-match") {
				return xacWarnFreeStk(target, ctx, xacWarnPushMatchFree(args, target, ctx.Tail, rest))
			} else {
				return xacWarnFreeStk(target, ctx, xacWarnPushQlist(ex, 0, rest))
			}
		}
	}
}

// Push `(vec expr env qq lenv)` frames for a list of expressions onto `stk`.
// local
func xacWarnPushFrames(xs any, env XacStrSet, qq int64, lenv XacStrSet, stk [][]any) [][]any {
	if (!pairp(xs)) {
		return stk
	} else {
		return xacWarnPushFrames(alTail(xs), env, qq, lenv, alCons([]any{alHead(xs), env, qq, lenv}, stk))
	}
}

// Check all bindings of one `let`/`par-let` form for unused/shadow warnings and return `(vec body-env new-stk new-warns)`.
// local
func xacWarnCheckLet(bnds any, body any, env XacStrSet, benv XacStrSet, lenv XacStrSet, blenv XacStrSet, mask int64, ctx struct{ Head XacStrSet; Tail XacStrSet }, fn string, lbl string, stk [][]any, warns [][]any) []any {
	if (!pairp(bnds)) {
		return []any{benv, xacWarnPushFrames(body, benv, 0, blenv, stk), warns}
	} else {
		b := alHead(bnds)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xacWarnCheckLet(alTail(bnds), body, env, benv, lenv, blenv, mask, ctx, fn, lbl, stk, warns)
		} else {
			nm := xacWarnBinderName(alHead(b))
			ign := xacWarnIgnoredP(nm)
			stag := func() any { if alHas(lenv, nm) { return alSym("shadow-local") }; return alSym("shadow-param") }()
			w1 := func() any { if ((!alTruthy(ign)) && (!((mask & 2) == 0)) && alHas(env, nm)) { return alCons([]any{"shadow", nm, alCat("variable '", nm, "' shadows outer binding"), fn, stag}, warns) }; return warns }()
			w2 := func() any {
				if ((!alTruthy(ign)) &&
					(!((mask & 1) == 0)) &&
					(!(alTruthy(xacWarnFreeStk(nm, ctx, xacWarnPushQlist(body, 0, nil)))))) {
					return alCons([]any{"unused", nm, alCat("unused variable '", nm, "' in ", lbl), fn, alSym("unused")}, w1)
				} else {
					return w1
				}
			}()
			benv2 := func() any { if alEqual(nm, "") { return benv }; return alPut(benv, nm, true) }()
			blenv2 := func() any { if alEqual(nm, "") { return blenv }; return alPut(blenv, nm, true) }()
			return xacWarnCheckLet(
				alTail(bnds),
				body,
				env,
				benv2,
				lenv,
				blenv2,
				mask,
				ctx,
				fn,
				lbl,
				alCons([]any{nth(1, b), env, 0, lenv}, stk),
				w2,
			)
		}
	}
}

// Check all bindings of one `let*` form sequentially for unused/shadow warnings and return `(vec new-stk new-warns)`.
// local
func xacWarnCheckLetstar(bnds any, body any, env XacStrSet, lenv XacStrSet, mask int64, ctx struct{ Head XacStrSet; Tail XacStrSet }, fn string, stk [][]any, warns [][]any) []any {
	if (!pairp(bnds)) {
		return []any{xacWarnPushFrames(body, env, 0, lenv, stk), warns}
	} else {
		b := alHead(bnds)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xacWarnCheckLetstar(alTail(bnds), body, env, lenv, mask, ctx, fn, stk, warns)
		} else {
			nm := xacWarnBinderName(alHead(b))
			ign := xacWarnIgnoredP(nm)
			stag := func() any { if alHas(lenv, nm) { return alSym("shadow-local") }; return alSym("shadow-param") }()
			w1 := func() any { if ((!alTruthy(ign)) && (!((mask & 2) == 0)) && alHas(env, nm)) { return alCons([]any{"shadow", nm, alCat("variable '", nm, "' shadows outer binding"), fn, stag}, warns) }; return warns }()
			w2 := func() any {
				if ((!alTruthy(ign)) &&
					(!((mask & 1) == 0)) &&
					(!(alTruthy(xacWarnFreeStk(nm, ctx, xacWarnPushLetstarFree(alTail(bnds), body, nm, nil)))))) {
					return alCons([]any{"unused", nm, alCat("unused variable '", nm, "' in let*"), fn, alSym("unused")}, w1)
				} else {
					return w1
				}
			}()
			env2 := func() any { if alEqual(nm, "") { return env }; return alPut(env, nm, true) }()
			lenv2 := func() any { if alEqual(nm, "") { return lenv }; return alPut(lenv, nm, true) }()
			return xacWarnCheckLetstar(
				alTail(bnds),
				body,
				env2,
				lenv2,
				mask,
				ctx,
				fn,
				alCons([]any{nth(1, b), env, 0, lenv}, stk),
				w2,
			)
		}
	}
}

// Push `case` clause body frames onto `stk`, skipping quoted key datums.
// local
func xacWarnPushCaseFrames(cls any, env XacStrSet, lenv XacStrSet, stk [][]any) [][]any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		return xacWarnPushCaseFrames(
			alTail(cls),
			env,
			lenv,
			func() any { if (pairp(cl) && pairp(alTail(cl))) { return xacWarnPushFrames(alTail(cl), env, 0, lenv, stk) }; return stk }(),
		)
	}
}

// Push `match` record-pattern defaults (in outer `env`/`lenv`) and clause bodies (with pattern vars bound) onto `stk`.
// local
func xacWarnPushMatchFrames(cls any, env XacStrSet, lenv XacStrSet, ctors XacStrSet, stk [][]any) [][]any {
	if (!pairp(cls)) {
		return stk
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			dflts := xacWarnCollectPatDflts([]any{alHead(cl)}, nil)
			s1 := xacWarnPushFrames(dflts, env, 0, lenv, stk)
			env2 := xacWarnBindPatStk([]any{alHead(cl)}, ctors, env)
			lenv2 := xacWarnBindPatStk([]any{alHead(cl)}, ctors, lenv)
			return xacWarnPushMatchFrames(
				alTail(cls),
				env,
				lenv,
				ctors,
				xacWarnPushFrames(alTail(cl), env2, 0, lenv2, s1),
			)
		} else {
			return xacWarnPushMatchFrames(alTail(cls), env, lenv, ctors, stk)
		}
	}
}

// Explicit-stack body walker collecting unused/shadow warnings for one function.
// local
func xacWarnWalkFn(stk [][]any, mask int64, ctx struct{ Head XacStrSet; Tail XacStrSet }, fn string, warns [][]any) [][]any {
	if (stk == nil) {
		return warns
	} else {
		fr := alHead(stk)
		ex := alAt(fr, 0)
		env := alAt(fr, 1)
		qq := alAt(fr, 2)
		lenv := alAt(fr, 3)
		rest := alTail(stk)
		if (!pairp(ex)) {
			return xacWarnWalkFn(rest, mask, ctx, fn, warns)
		} else {
			h := xacWarnSymStr(alHead(ex))
			args := alTail(ex)
			if ((qq == 0) && alEqual(h, "quote")) {
				return xacWarnWalkFn(rest, mask, ctx, fn, warns)
			} else if alEqual(h, "quasiquote") {
				return xacWarnWalkFn(xacWarnPushFrames(args, env, alWrap((qq + 1)), lenv, rest), mask, ctx, fn, warns)
			} else if (alEqual(h, "unquote") || alEqual(h, "unquote-splicing")) {
				if (qq > 0) {
					return xacWarnWalkFn(xacWarnPushFrames(args, env, alWrap((qq - 1)), lenv, rest), mask, ctx, fn, warns)
				} else {
					return xacWarnWalkFn(rest, mask, ctx, fn, warns)
				}
			} else if (qq > 0) {
				return xacWarnWalkFn(
					alCons([]any{alHead(ex), env, qq, lenv}, alCons([]any{alTail(ex), env, qq, lenv}, rest)),
					mask,
					ctx,
					fn,
					warns,
				)
			} else if ((alEqual(h, "let") || alEqual(h, "par-let")) && pairp(args)) {
				named := (alEqual(h, "let") && symbolp(alHead(args)) && (!(alHead(args) == nil)) && pairp(alTail(args)))
				lname := func() any { if alTruthy(named) { return xacWarnSymStr(alHead(args)) }; return "" }()
				bnds := func() any { if alTruthy(named) { return nth(1, args) }; return alHead(args) }()
				body := func() any { if alTruthy(named) { return alTail(alTail(args)) }; return alTail(args) }()
				benv0 := func() any { if alEqual(lname, "") { return env }; return alPut(env, lname, true) }()
				blenv0 := func() any { if alEqual(lname, "") { return lenv }; return alPut(lenv, lname, true) }()
				r := xacWarnCheckLet(bnds, body, env, benv0, lenv, blenv0, mask, ctx, fn, h, rest, warns)
				return xacWarnWalkFn(alAt(r, 1), mask, ctx, fn, alAt(r, 2))
			} else if (alEqual(h, "let*") && pairp(args)) {
				r := xacWarnCheckLetstar(alHead(args), alTail(args), env, lenv, mask, ctx, fn, rest, warns)
				return xacWarnWalkFn(alAt(r, 0), mask, ctx, fn, alAt(r, 1))
			} else if (alEqual(h, "lambda") && pairp(args)) {
				env2 := xacWarnBindParams(alHead(args), env)
				lenv2 := xacWarnBindParams(alHead(args), lenv)
				return xacWarnWalkFn(
					xacWarnPushFrames(xacWarnSkipRet(alTail(args)), env2, 0, lenv2, rest),
					mask,
					ctx,
					fn,
					warns,
				)
			} else if ((alEqual(h, "bind") || alEqual(h, "mv-let")) && pairp(args) && pairp(alTail(args))) {
				env2 := xacWarnBindParams(alHead(args), env)
				lenv2 := xacWarnBindParams(alHead(args), lenv)
				return xacWarnWalkFn(
					alCons([]any{nth(1, args), env, 0, lenv}, xacWarnPushFrames(alTail(alTail(args)), env2, 0, lenv2, rest)),
					mask,
					ctx,
					fn,
					warns,
				)
			} else if (alEqual(h, "case") && pairp(args)) {
				return xacWarnWalkFn(
					alCons([]any{alHead(args), env, 0, lenv}, xacWarnPushCaseFrames(alTail(args), env, lenv, rest)),
					mask,
					ctx,
					fn,
					warns,
				)
			} else if ((alEqual(h, "match") || alEqual(h, "recv-match-timeout")) && pairp(args)) {
				return xacWarnWalkFn(
					alCons([]any{alHead(args), env, 0, lenv}, xacWarnPushMatchFrames(alTail(args), env, lenv, ctx.Tail, rest)),
					mask,
					ctx,
					fn,
					warns,
				)
			} else if alEqual(h, "recv-match") {
				return xacWarnWalkFn(xacWarnPushMatchFrames(args, env, lenv, ctx.Tail, rest), mask, ctx, fn, warns)
			} else {
				return xacWarnWalkFn(xacWarnPushFrames(ex, env, 0, lenv, rest), mask, ctx, fn, warns)
			}
		}
	}
}

// Walk all function definitions (including `(impl ...)` bodies) to collect local unused/shadow warnings.
// local
func xacWarnWalkDefs(forms []any, mask int64, ctx struct{ Head XacStrSet; Tail XacStrSet }, acc [][]any) [][]any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		h := xacWarnHead(f)
		if ((alEqual(h, "def") ||
				alEqual(h, "def-") ||
				alEqual(h, "defun") ||
				alEqual(h, "defun-local") ||
				alEqual(h, "defmacro")) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			fn := xacWarnDefName(nth(1, f))
			env0 := xacWarnBindParams(nth(2, f), map[any]any{})
			body := xacWarnSkipRetEff(alTail(alTail(alTail(f))))
			ws := xacWarnWalkFn(xacWarnPushFrames(body, env0, 0, map[any]any{}, nil), mask, ctx, fn, acc)
			return xacWarnWalkDefs(alTail(forms), mask, ctx, ws)
		} else if (alEqual(h, "impl") && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
			return xacWarnWalkDefs(append(alTail(alTail(f)), alTail(forms)), mask, ctx, acc)
		} else {
			return xacWarnWalkDefs(alTail(forms), mask, ctx, acc)
		}
	}
}

// True for ASCII bytes that belong to a bare Lisp symbol token.
// local
func xacWarnSymChP(c int64) bool {
	return ((c > 32) &&
		(c < 127) &&
		(!(c == 40)) &&
		(!(c == 41)) &&
		(!(c == 91)) &&
		(!(c == 93)) &&
		(!(c == 34)) &&
		(!(c == 39)) &&
		(!(c == 59)) &&
		(!(c == 44)) &&
		(!(c == 96)) &&
		(!(c == 124)))
}

// Skip a double-quoted string literal starting at `i`, returning `(vec next-i next-ln next-ls)`.
// local
func xacWarnSkipStr(s string, i int64, n int64, ln int64, ls int64) []any {
	if (i >= n) {
		return []any{i, ln, ls}
	} else if (alAt(s, i) == 92) {
		if ((alWrap((i + 1)) < n) && (alAt(s, alWrap((i + 1))) == 10)) {
			return xacWarnSkipStr(s, alWrap((i + 2)), n, alWrap((ln + 1)), alWrap((i + 2)))
		} else {
			return xacWarnSkipStr(s, alWrap((i + 2)), n, ln, ls)
		}
	} else if (alAt(s, i) == 34) {
		return []any{alWrap((i + 1)), ln, ls}
	} else if (alAt(s, i) == 10) {
		return xacWarnSkipStr(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)))
	} else {
		return xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
	}
}

// Scan a `|...|` escaped symbol starting right after the opening `|`, returning `(vec next-i next-ln next-ls content)`.
// local
func xacWarnReadPipeSym(s string, i int64, n int64, ln int64, ls int64, acc XacStrList) []any {
	if (i >= n) {
		return []any{i, ln, ls, bytesConcat(reverse(acc))}
	} else {
		c := alAt(s, i)
		if ((c == 92) && (alWrap((i + 1)) < n)) {
			nc := alAt(s, alWrap((i + 1)))
			nln := func() any { if (nc == 10) { return alWrap((ln + 1)) }; return ln }()
			nls := func() any { if (nc == 10) { return alWrap((i + 2)) }; return ls }()
			return xacWarnReadPipeSym(s, alWrap((i + 2)), n, nln, nls, alCons(bytesByte(nc), acc))
		} else if (c == 124) {
			return []any{alWrap((i + 1)), ln, ls, bytesConcat(reverse(acc))}
		} else if (c == 10) {
			return xacWarnReadPipeSym(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), alCons("\n", acc))
		} else {
			return xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, alCons(bytesByte(c), acc))
		}
	}
}

// Advance to the end of a bare symbol token starting at `i`.
// local
func xacWarnSymEnd(s string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xacWarnSymChP(alAt(s, i)))) {
		return xacWarnSymEnd(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Skip ASCII whitespace and `;` line comments from `i`, returning `(vec next-i next-ln next-ls)`.
// local
func xacWarnSkipWs(s string, i int64, n int64, ln int64, ls int64) []any {
	if (i >= n) {
		return []any{i, ln, ls}
	} else {
		c := alAt(s, i)
		if (c == 10) {
			return xacWarnSkipWs(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)))
		} else if (c <= 32) {
			return xacWarnSkipWs(s, alWrap((i + 1)), n, ln, ls)
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				return []any{n, ln, ls}
			} else {
				return xacWarnSkipWs(s, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)))
			}
		} else {
			return []any{i, ln, ls}
		}
	}
}

// Read one bare or `|...|` symbol at `i`, returning `(vec low start-i ln col end-i end-ln end-ls)` or nil.
// local
func xacWarnReadSym(s string, i int64, n int64, ln int64, ls int64) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 124) {
			r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
			return []any{
				stringDowncase(alAt(r, 3)),
				i,
				ln,
				alWrap((alWrap((i - ls)) + 1)),
				alAt(r, 0),
				alAt(r, 1),
				alAt(r, 2),
			}
		} else if alTruthy(xacWarnSymChP(c)) {
			e := xacWarnSymEnd(s, i, n)
			return []any{stringDowncase(alSub(s, i, e)), i, ln, alWrap((alWrap((i - ls)) + 1)), e, ln, ls}
		} else {
			return nil
		}
	}
}

// Skip one balanced S-expression starting at `i` (call with `depth=0`), returning `(vec next-i next-ln next-ls)`.
// local
func xacWarnSkipSexp(s string, i int64, n int64, ln int64, ls int64, depth int64) []any {
	if (i >= n) {
		return []any{i, ln, ls}
	} else {
		c := alAt(s, i)
		if (depth == 0) {
			if ((c == 40) || (c == 91)) {
				return xacWarnSkipSexp(s, alWrap((i + 1)), n, ln, ls, 1)
			} else if (c == 34) {
				return xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
			} else if (c == 124) {
				r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
				return []any{alAt(r, 0), alAt(r, 1), alAt(r, 2)}
			} else if alTruthy(xacWarnSymChP(c)) {
				return []any{xacWarnSymEnd(s, i, n), ln, ls}
			} else {
				return []any{alWrap((i + 1)), ln, ls}
			}
		} else if (c == 10) {
			return xacWarnSkipSexp(s, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), depth)
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				return []any{n, ln, ls}
			} else {
				return xacWarnSkipSexp(s, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)), depth)
			}
		} else if (c == 34) {
			r := xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
			return xacWarnSkipSexp(s, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), depth)
		} else if (c == 124) {
			r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
			return xacWarnSkipSexp(s, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), depth)
		} else if ((c == 40) || (c == 91)) {
			return xacWarnSkipSexp(s, alWrap((i + 1)), n, ln, ls, alWrap((depth + 1)))
		} else if ((c == 41) || (c == 93)) {
			if (depth == 1) {
				return []any{alWrap((i + 1)), ln, ls}
			} else {
				return xacWarnSkipSexp(s, alWrap((i + 1)), n, ln, ls, alWrap((depth - 1)))
			}
		} else {
			return xacWarnSkipSexp(s, alWrap((i + 1)), n, ln, ls, depth)
		}
	}
}

// True when `kw` introduces a top-level or impl function/macro definition.
// local
func xacWarnDefKwP(kw string) bool {
	return (alEqual(kw, "def") ||
		alEqual(kw, "def-") ||
		alEqual(kw, "defun") ||
		alEqual(kw, "defun-local") ||
		alEqual(kw, "defmacro"))
}

// Match `(def <fn> ...)` or `(def (<fn> ...) ...)` at opening `(` offset `i`, returning header loc or body start `(vec i ln ls)`.
// local
func xacWarnMatchDefAt(s string, fn string, wantHdr bool, i int64, n int64, ln int64, ls int64) any {
	w1 := xacWarnSkipWs(s, alWrap((i + 1)), n, ln, ls)
	kw := xacWarnReadSym(s, alAt(w1, 0), n, alAt(w1, 1), alAt(w1, 2))
	if ((kw == nil) || (!(alTruthy(xacWarnDefKwP(alAt(kw, 0)))))) {
		return nil
	} else {
		w2 := xacWarnSkipWs(s, alAt(kw, 4), n, alAt(kw, 5), alAt(kw, 6))
		j := alAt(w2, 0)
		gen := ((j < n) && (alAt(s, j) == 40))
		w3 := func() any { if alTruthy(gen) { return xacWarnSkipWs(s, alWrap((j + 1)), n, alAt(w2, 1), alAt(w2, 2)) }; return w2 }()
		nm := xacWarnReadSym(s, alAt(w3, 0), n, alAt(w3, 1), alAt(w3, 2))
		if ((nm == nil) || (!(alEqual(alAt(nm, 0), fn)))) {
			return nil
		} else if alTruthy(wantHdr) {
			return []any{alAt(nm, 1), alAt(nm, 2), alAt(nm, 3)}
		} else {
			afterHdr := func() any { if alTruthy(gen) { return xacWarnSkipSexp(s, j, n, alAt(w2, 1), alAt(w2, 2), 0) }; return []any{alAt(nm, 4), alAt(nm, 5), alAt(nm, 6)} }()
			wp := xacWarnSkipWs(s, alAt(afterHdr, 0), n, alAt(afterHdr, 1), alAt(afterHdr, 2))
			return xacWarnSkipSexp(s, alAt(wp, 0), n, alAt(wp, 1), alAt(wp, 2), 0)
		}
	}
}

// Scan `s` for `(def* fn ...)` (respecting strings/comments/`|...|`), returning header loc or post-params body start.
// local
func xacWarnFindDef(s string, fn string, wantHdr bool, i int64, n int64, ln int64, ls int64) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 10) {
			return xacWarnFindDef(s, fn, wantHdr, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)))
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				return nil
			} else {
				return xacWarnFindDef(s, fn, wantHdr, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)))
			}
		} else if (c == 34) {
			r := xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
			return xacWarnFindDef(s, fn, wantHdr, alAt(r, 0), n, alAt(r, 1), alAt(r, 2))
		} else if (c == 124) {
			r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
			return xacWarnFindDef(s, fn, wantHdr, alAt(r, 0), n, alAt(r, 1), alAt(r, 2))
		} else if (c == 40) {
			hit := xacWarnMatchDefAt(s, fn, wantHdr, i, n, ln, ls)
			if alTruthy(hit) {
				return hit
			} else {
				return xacWarnFindDef(s, fn, wantHdr, alWrap((i + 1)), n, ln, ls)
			}
		} else {
			return xacWarnFindDef(s, fn, wantHdr, alWrap((i + 1)), n, ln, ls)
		}
	}
}

// Scan `s` for `(import mod-nm ...)`, returning `(vec start-i ln col)` of `mod-nm` or nil.
// local
func xacWarnFindImport(s string, modNm string, i int64, n int64, ln int64, ls int64) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 10) {
			return xacWarnFindImport(s, modNm, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)))
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				return nil
			} else {
				return xacWarnFindImport(s, modNm, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)))
			}
		} else if (c == 34) {
			r := xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
			return xacWarnFindImport(s, modNm, alAt(r, 0), n, alAt(r, 1), alAt(r, 2))
		} else if (c == 124) {
			r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
			return xacWarnFindImport(s, modNm, alAt(r, 0), n, alAt(r, 1), alAt(r, 2))
		} else if (c == 40) {
			w1 := xacWarnSkipWs(s, alWrap((i + 1)), n, ln, ls)
			kw := xacWarnReadSym(s, alAt(w1, 0), n, alAt(w1, 1), alAt(w1, 2))
			if (alTruthy(kw) && alEqual(alAt(kw, 0), "import")) {
				w2 := xacWarnSkipWs(s, alAt(kw, 4), n, alAt(kw, 5), alAt(kw, 6))
				nm := xacWarnReadSym(s, alAt(w2, 0), n, alAt(w2, 1), alAt(w2, 2))
				if (alTruthy(nm) && alEqual(alAt(nm, 0), modNm)) {
					return []any{alAt(nm, 1), alAt(nm, 2), alAt(nm, 3)}
				} else {
					return xacWarnFindImport(s, modNm, alWrap((i + 1)), n, ln, ls)
				}
			} else {
				return xacWarnFindImport(s, modNm, alWrap((i + 1)), n, ln, ls)
			}
		} else {
			return xacWarnFindImport(s, modNm, alWrap((i + 1)), n, ln, ls)
		}
	}
}

// Find `(vec start-i line col end-i end-ln end-ls)` of standalone symbol `sym` (bare or `|...|`) starting at `i`.
// local
func xacWarnFindTok(s string, sym string, i int64, n int64, ln int64, ls int64, needLp bool) any {
	if (i >= n) {
		return nil
	} else {
		c := alAt(s, i)
		if (c == 10) {
			return xacWarnFindTok(s, sym, alWrap((i + 1)), n, alWrap((ln + 1)), alWrap((i + 1)), needLp)
		} else if (c == 59) {
			nl := stringFind(s, "\n", i)
			if (nl < 0) {
				return nil
			} else {
				return xacWarnFindTok(s, sym, alWrap((nl + 1)), n, alWrap((ln + 1)), alWrap((nl + 1)), needLp)
			}
		} else if (c == 34) {
			r := xacWarnSkipStr(s, alWrap((i + 1)), n, ln, ls)
			return xacWarnFindTok(s, sym, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), needLp)
		} else if (c == 124) {
			r := xacWarnReadPipeSym(s, alWrap((i + 1)), n, ln, ls, nil)
			tok := stringDowncase(alAt(r, 3))
			if (alEqual(tok, sym) && ((!alTruthy(needLp)) || ((i > 0) && (alAt(s, alWrap((i - 1))) == 40)))) {
				return []any{i, ln, alWrap((alWrap((i - ls)) + 1)), alAt(r, 0), alAt(r, 1), alAt(r, 2)}
			} else {
				return xacWarnFindTok(s, sym, alAt(r, 0), n, alAt(r, 1), alAt(r, 2), needLp)
			}
		} else if alTruthy(xacWarnSymChP(c)) {
			e := xacWarnSymEnd(s, i, n)
			tok := stringDowncase(alSub(s, i, e))
			if (alEqual(tok, sym) && ((!alTruthy(needLp)) || ((i > 0) && (alAt(s, alWrap((i - 1))) == 40)))) {
				return []any{i, ln, alWrap((alWrap((i - ls)) + 1)), e, ln, ls}
			} else {
				return xacWarnFindTok(s, sym, e, n, ln, ls, needLp)
			}
		} else {
			return xacWarnFindTok(s, sym, alWrap((i + 1)), n, ln, ls, needLp)
		}
	}
}

// Locate `(vec line col)` for a warning `(vec kind sym msg fn tag)` in source text `src`.
// local
func xacWarnLocate(src string, w []any) []any {
	n := alLen(src)
	sym := alAt(w, 1)
	fn := alAt(w, 3)
	tag := alAt(w, 4)
	if alEq(tag, alSym("import")) {
		hit := alOr(
			xacWarnFindImport(src, sym, 0, n, 1, 0),
			func() any {
				return xacWarnFindTok(src, sym, 0, n, 1, 0, nil)
			},
		)
		if alTruthy(hit) {
			return []any{alAt(hit, 1), alAt(hit, 2)}
		} else {
			return []any{1, 1}
		}
	} else if alEq(tag, alSym("def")) {
		hit := alOr(
			xacWarnFindDef(src, sym, true, 0, n, 1, 0),
			func() any {
				return xacWarnFindTok(src, sym, 0, n, 1, 0, nil)
			},
		)
		if alTruthy(hit) {
			return []any{alAt(hit, 1), alAt(hit, 2)}
		} else {
			return []any{1, 1}
		}
	} else {
		bpos := func() any { if (alLen(fn) > 0) { return xacWarnFindDef(src, fn, nil, 0, n, 1, 0) }; return nil }()
		i0 := func() any { if alTruthy(bpos) { return alAt(bpos, 0) }; return 0 }()
		ln0 := func() any { if alTruthy(bpos) { return alAt(bpos, 1) }; return 1 }()
		ls0 := func() any { if alTruthy(bpos) { return alAt(bpos, 2) }; return 0 }()
		h1 := xacWarnFindTok(src, sym, i0, n, ln0, ls0, (alLen(fn) > 0))
		hit := func() any {
			if (alEq(tag, alSym("shadow-local")) && alTruthy(h1)) {
				return alOr(
					xacWarnFindTok(src, sym, alAt(h1, 3), n, alAt(h1, 4), alAt(h1, 5), true),
					func() any {
						return h1
					},
				)
			} else {
				return alOr(
					h1,
					func() any {
						return alOr(
							xacWarnFindTok(src, sym, i0, n, ln0, ls0, nil),
							func() any {
								return xacWarnFindTok(src, sym, 0, n, 1, 0, nil)
							},
						)
					},
				)
			}
		}()
		if alTruthy(hit) {
			return []any{alAt(hit, 1), alAt(hit, 2)}
		} else {
			return []any{1, 1}
		}
	}
}

// Attach `(line, col)` spans to raw warnings, returning `(vec kind sym msg line col)` entries.
// local
func xacWarnAttachLocs(src string, ws [][]any, acc [][]any) [][]any {
	if (ws == nil) {
		return reverse(acc)
	} else {
		w := alHead(ws)
		loc := xacWarnLocate(src, w)
		return xacWarnAttachLocs(
			src,
			alTail(ws),
			alCons([]any{alAt(w, 0), alAt(w, 1), alAt(w, 2), alAt(loc, 0), alAt(loc, 1)}, acc),
		)
	}
}

// Analyze entry source `src` under `warn-mask` (bit 0 = unused, bit 1 = shadow, bit 2 = unreachable) and return located warning vectors.
// !caps: !try
func xacWarnAnalyzeSrc(src string, mask int64) [][]any {
	if (mask == 0) {
		return nil
	} else {
		baseWs := func() any {
			if ((mask & 3) == 0) {
				return nil
			} else {
				pr := xaTry(
					func() any {
						return xaStdParseLisp(src)
					},
				)
				if (!(alEq(alAt(pr, 0), alSym("ok")))) {
					return nil
				} else {
					fl := xacWarnFlattenTop(alAt(pr, 1), nil, map[any]any{})
					forms := alHead(fl)
					exps := alTail(fl)
					macs := xacWarnCollectLocalMacros(forms, map[any]any{})
					ctors := xacWarnCollectCtors(forms, map[any]any{})
					topWs := func() any { if (!((mask & 1) == 0)) { return xacWarnTopUnused(forms, xacWarnCountForms(forms, map[any]any{}), exps, nil) }; return nil }()
					fnWs := xacWarnWalkDefs(forms, mask, alCons(macs, ctors), nil)
					return xacWarnAttachLocs(src, append(topWs, fnWs), nil)
				}
			}
		}()
		unreachWs := func() any { if (!((mask & 4) == 0)) { return xacWarnAnalyzeUnreachable(src) }; return nil }()
		nonexWs := func() any { if (!((mask & 8) == 0)) { return xacWarnAnalyzeNonExhaustive(src) }; return nil }()
		impanyWs := func() any { if (!((mask & 16) == 0)) { return xacWarnAnalyzeImplicitAny(src) }; return nil }()
		return append(baseWs, append(unreachWs, append(nonexWs, impanyWs)))
	}
}

// Extract 1-based line `target` from `text` for warning caret rendering.
// local
func xacWarnLineAt(text string, i int64, n int64, cur int64, target int64) string {
	if (i > n) {
		return ""
	} else {
		nl := stringFind(text, "\n", i)
		end := func() any { if (nl < 0) { return n }; return nl }()
		if (cur == target) {
			e2 := func() any { if ((end > i) && (alAt(text, alWrap((end - 1))) == 13)) { return alWrap((end - 1)) }; return end }()
			return alSub(text, i, e2)
		} else if (nl < 0) {
			return ""
		} else {
			return xacWarnLineAt(text, alWrap((nl + 1)), n, alWrap((cur + 1)), target)
		}
	}
}

// Repeat single-character string `ch` `n` times (clamped to 0..256).
// local
func xacWarnRep(ch string, n int64, acc XacStrList) string {
	if (n <= 0) {
		return bytesConcat(acc)
	} else {
		return xacWarnRep(
			ch,
			alWrap((func() any { if (n > 256) { return 256 }; return n }() - 1)),
			alCons(ch, acc),
		)
	}
}

// Format located warnings for stderr in rich caret format or plain single-line format.
func xacWarnFormatText(file string, src string, ws [][]any, plain bool, acc XacStrList) string {
	if (ws == nil) {
		return bytesConcat(reverse(acc))
	} else {
		w := alHead(ws)
		kind := alAt(w, 0)
		sym := alAt(w, 1)
		msg := alAt(w, 2)
		ln := alAt(w, 3)
		col := alAt(w, 4)
		lstr := alStr(ln)
		cstr := alStr(col)
		txt := func() any {
			if alTruthy(plain) {
				return alCat(file, ":", lstr, ":", cstr, ": warning[", kind, "]: ", msg, "\n")
			} else {
				lt := xacWarnLineAt(src, 0, alLen(src), 1, ln)
				c0 := func() any { if (col > 0) { return alWrap((col - 1)) }; return 0 }()
				c1 := func() any { if (c0 > alLen(lt)) { return alLen(lt) }; return c0 }()
				nlInSym := stringFind(sym, "\n", 0)
				w0 := func() any { if (nlInSym >= 0) { return alWrap((nlInSym + 1)) }; return alLen(sym) }()
				wlen := func() any { if (w0 > 0) { return w0 }; return 1 }()
				avail := func() any { if (alLen(lt) > c1) { return alWrap((alLen(lt) - c1)) }; return 1 }()
				w1 := func() any { if (wlen > avail) { return avail }; return wlen }()
				w2 := func() any { if (w1 > 64) { return 64 }; return w1 }()
				return alCat("warning[", kind, "]: ", msg, "\n", "  --> ", file, ":", lstr, ":", cstr, "\n", "  ", lstr, " | ", lt, "\n", "  ", xacWarnRep(" ", alLen(lstr), nil), " | ", xacWarnRep(" ", c1, nil), xacWarnRep("^", w2, nil), "\n")
			}
		}()
		return xacWarnFormatText(file, src, alTail(ws), plain, alCons(txt, acc))
	}
}

// Serialize located warnings as a JSON array string `[{...},...]`.
func xacWarnJsonArray(file string, ws [][]any, acc XacStrList) string {
	if (ws == nil) {
		return alCat("[", bytesConcat(reverse(acc)), "]")
	} else {
		w := alHead(ws)
		item := bytesConcat(
			[]any{
				func() any { if (acc == nil) { return "" }; return "," }(),
				"{\"kind\":",
				xacJsonStr(alAt(w, 0)),
				",\"message\":",
				xacJsonStr(alAt(w, 2)),
				",\"file\":",
				xacJsonStr(file),
				",\"line\":",
				alStr(alAt(w, 3)),
				",\"col\":",
				alStr(alAt(w, 4)),
				",\"symbol\":",
				xacJsonStr(alAt(w, 1)),
				"}",
			},
		)
		return xacWarnJsonArray(file, alTail(ws), alCons(item, acc))
	}
}

