// [Alien pure view (go) | 203 fns, 0 structs | 7 effectful]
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
func alList(xs ...any) []any { return xs }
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

// Alien `int` is an exact integer; this Go view spells it as 64-bit AlInt: int arithmetic is checked and
// panics past the int64 range, and an integer literal beyond it is a compile error.
type AlInt = int64

// Hygienic Result short-circuiting binders for (cons t val) / (cons nil err)
// macro
func xalLetOk(bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alSym("res#"), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xal-let-ok"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Short-circuiting Result binder that maps the first error through err-fn before aborting.
// macro
func xalLetOkOr(errFn any, bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alList(alUnquote(errFn), alList(alSym("cdr"), alSym("res#"))), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xal-let-ok-or"), alUnquote(errFn), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Short-circuiting Result binder that collapses any error pair into nil for optional parsers.
// macro
func xalLetOkNil(bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), nil, alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xal-let-ok-nil"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Discovered pure macros (via alien-fmt --discover-macros)
// Checks whether an AST/IR node pair starts with the given tag symbol.
// macro
func xalnTagP(node any, tag any) any {
	return alQuasiquote(alList(alSym("eq"), alList(alSym("car"), alUnquote(node)), alUnquote(tag)))
}

// Emits a typed Lean binary-operator application when both operands match expected scalar types.
// macro
func xalnEmitBinop(e0 any, e1 any, t0 any, t1 any, retTy any, pfx any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("v0#"), alUnquote(e0)), alList(alSym("v1#"), alUnquote(e1))), alList(alSym("if"), alList(alSym("and"), alList(alSym("not"), alList(alSym("null"), alSym("v0#"))), alList(alSym("not"), alList(alSym("null"), alSym("v1#"))), alList(alSym("xaln-tag-p"), alSym("v0#"), alUnquote(t0)), alList(alSym("xaln-tag-p"), alSym("v1#"), alUnquote(t1))), alList(alSym("cons"), alUnquote(retTy), alList(alSym("cat"), alUnquote(pfx), alList(alSym("cdr"), alSym("v0#")), " ", alList(alSym("cdr"), alSym("v1#")), ")")), nil)))
}

// Type aliases for common Alien-to-Lean extractor container, result, and predicate shapes.
type XalStrList = []string

type XalSymList = []AlSym

type XalStrMap = map[string]string

type XalStrSet = map[string]bool

type XalSymSet = map[AlSym]bool

type XalSymUSet = map[AlSym]bool

type XalSymIntUMap = map[AlSym]int64

type XalSymAnyUMap = map[AlSym]any

type XalSymListUMap = map[AlSym][]AlSym

type XalStrPair = struct{ Head string; Tail string }

type XalResPair = struct{ Head bool; Tail any }

type XalRes[A any] = struct{ Head bool; Tail A }

type XalPred[A any] = func(A) bool

// Discards an error message and returns the empty failure sentinel (nil . nil).
func xalFailCons(_msg any) struct{ Head bool; Tail any } {
	return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
}

// Packs an extraction failure message into a 3-slot result vector for callers expecting a triple.
func xalFailVec3(msg string) []any {
	return []any{nil, msg, nil}
}

// Writes a string to stdout, stripping a trailing newline because Alien's print appends one.
// !caps: !io
func xalWriteStdout(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, -1) == 10) {
		return print(alSub(s, 0, alWrap((n - 1))))
	} else {
		return print(s)
	}
}

// Writes diagnostics to stderr when /dev/stderr exists, falling back to stdout otherwise.
// !caps: (!io !fs)
func xalWriteStderr(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (!(sysStat("/dev/stderr") == nil)) {
		if (alAt(s, -1) == 10) {
			return printErr(alSub(s, 0, alWrap((n - 1))))
		} else {
			return printErr(s)
		}
	} else {
		return xalWriteStdout(s)
	}
}

// Prints a prefixed alien-lean error diagnostic to stderr and returns the specified exit status.
// !caps: (!io !fs)
func xalErrCode(msg string, code int64) int64 {
	xalWriteStderr(alCat("alien-lean: error: ", msg, "\n"))
	return code
}

// Prints a prefixed alien-lean error diagnostic to stderr and returns exit code 1.
// !caps: (!io !fs)
func xalErr(msg string) int64 {
	return xalErrCode(msg, 1)
}

// Returns the smaller of two fixnums.
func xalMin2(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

// Tail-recursively prepends a reversed list onto a tail list without stack growth.
func xalRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xalRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Concatenates two lists in linear time using tail-recursive reversal.
func xalAppendFast[A any](xs []A, ys []A) []A {
	return xalRevAppend(reverse(xs), ys)
}

// Tail-recursively checks that every element of a list satisfies a predicate function.
func xalListAllP[A any](pred XalPred[A], xs []A) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xalListAllP(pred, alTail(xs))
	} else {
		return nil
	}
}

// Tail-recursively maps a function over a list into a reversed accumulator.
func xalListMapRev[A any, B any](f func(A) B, xs []A, acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalListMapRev(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Maps a pure function over a list in linear time preserving element order.
func xalListMap[A any, B any](f func(A) B, xs []A) []B {
	return xalListMapRev(f, xs, nil)
}

// Tail-recursively counts elements of a proper list, returning -1 if an improper tail is encountered.
func xalProperListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xalProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Returns the length of a proper list, or -1 for dotted/non-list values.
func xalProperListLen(xs any) int64 {
	return xalProperListLenLoop(xs, 0)
}

// Tests whether a value is a nil-terminated proper list.
func xalProperListP(xs any) bool {
	return (xalProperListLen(xs) >= 0)
}

// Validates that a value is a proper list whose elements are all symbols (e.g. law binder lists).
func xalAllSymbolsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && symbolp(alHead(xs))) {
		return xalAllSymbolsP(alTail(xs))
	} else {
		return nil
	}
}

// Checks the 5-element syntactic shape of law/bidi-law/verify-theorem forms before purity checking.
func xalLawFormValidP(f any) any {
	return alAnd(
		(xalProperListLen(f) == 5),
		func() any {
			return alAnd(
				symbolp(alHead(alTail(f))),
				func() any {
					return alAnd(
						(!(alHead(alTail(f)) == nil)),
						func() any {
							return alAnd((!(alEq(alHead(alTail(f)), true))), func() any { return xalAllSymbolsP(nth(2, f)) })
						},
					)
				},
			)
		},
	)
}

// Builds a uniform error result for syntactically invalid law or verify-theorem declarations.
func xalMalformedLaw(f any) any {
	return alCons(nil, alCat("Malformed ", alStr(alHead(f)), ": expected (name (vars...) lhs rhs)"))
}

// Computes non-negative elapsed milliseconds since a monotonic nanosecond timestamp.
// !caps: !io
func xalMsSince(t0 any) any {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Formats a nanosecond duration as rounded milliseconds with one decimal digit for CLI timing logs.
func xalFormatMs(dtNs any) any {
	safeDt := func() any { if (dtNs < 0) { return 0 }; return dtNs }()
	tenths := alDiv((safeDt + 50000), 100000)
	whole := alDiv(tenths, 10)
	frac := alMod(tenths, 10)
	return alCat(alStr(whole), ".", alStr(frac))
}

// Checks via guarded sys-stat that a path exists and is a regular file (S_IFREG), failing closed on EACCES/ELOOP/FIFO.
// !caps: (!fs-ro !try)
func xalRegularFileP(path string) bool {
	sr := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768))
}

// Checks via guarded sys-stat that a path is a regular file (S_IFREG) with any POSIX execute permission bit (0o111) set.
// !caps: (!fs-ro !try)
func xalExecutableP(path string) bool {
	sr := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0)))
}

// Scans backwards to strip trailing ASCII space, tab, CR, and LF bytes from a string.
func xalTrimWsRight(s string, i int64) string {
	if (i <= 0) {
		return ""
	} else {
		c := alAt(s, alWrap((i - 1)))
		if ((c == 32) || (c == 10) || (c == 13) || (c == 9)) {
			return xalTrimWsRight(s, alWrap((i - 1)))
		} else {
			return alSub(s, 0, i)
		}
	}
}

// Trims trailing ASCII whitespace from a string.
func xalTrimRight(s string) string {
	return xalTrimWsRight(s, alLen(s))
}

// Tail-recursively counts newline bytes in a string using fast byte-search scans.
func xalCountLinesLoop(s string, i int64, n int64, acc int64) int64 {
	hit := bytesFindByte(s, i, 10)
	if (hit < 0) {
		return acc
	} else {
		return xalCountLinesLoop(s, alWrap((hit + 1)), n, alWrap((acc + 1)))
	}
}

// Counts display lines in emitted Lean source, counting a non-newline-terminated final line.
func xalCountLines(s string) int64 {
	n := alLen(s)
	if (n == 0) {
		return 0
	} else {
		nls := xalCountLinesLoop(s, 0, n, 0)
		if (alAt(s, alWrap((n - 1))) == 10) {
			return nls
		} else {
			return alWrap((nls + 1))
		}
	}
}

// Reports whether a string contains a literal byte substring.
func xalStrContainsP(hay string, needle string) bool {
	return (stringFind(hay, needle, 0) >= 0)
}

// Reports whether a string starts with a given literal byte prefix.
func xalStrStartsWithP(s string, pfx string) bool {
	return stringEqAt(s, 0, pfx)
}

// Joins Lean source fragments in one allocation without building an interleaved list.
func xalJoin(items XalStrList, sep string) string {
	return stringJoin(items, sep)
}

// Walks a vector backwards to construct its element list in original order.
func xalVecToListLoop[A any](v []A, i int64, acc []A) []A {
	if (i < 0) {
		return acc
	} else {
		return xalVecToListLoop(v, alWrap((i - 1)), alCons(alAt(v, i), acc))
	}
}

// Converts a vector into a proper list for uniform AST traversal.
func xalVecToList[A any](v []A) []A {
	return xalVecToListLoop(v, alWrap((alLen(v) - 1)), nil)
}

// Source reader.  The extractor MUST read a program exactly as the compiler does, so it uses the builtin `parse-lisp`
// (the compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, dotted tails,
// ASCII case folding of symbols) instead of a private re-implementation; a re-implementation drifted (it did not know
// `|"|`, so `(quote |"|)` read as two atoms and a one-argument `eq` was extracted).  Guarded parsing uses pure `try-parse-lisp`.
// f64 values have no faithful Lean model (a Lean Float is not the runtime's IEEE double under every operation and the
// printed form is only opaque), so a float literal anywhere in a program -- code or quoted data -- is rejected here
// rather than modelled as exact.  (`|1.5|` is a symbol, not a float literal, and is accepted.)
// Checks that every byte in a string slice is an ASCII decimal digit.
func xalAllDigits(s string, idx int64, n int64) bool {
	if (idx >= n) {
		return true
	} else {
		cc := alAt(s, idx)
		if ((cc < 48) || (cc > 57)) {
			return nil
		} else {
			return xalAllDigits(s, alWrap((idx + 1)), n)
		}
	}
}

// Recognizes signed or unsigned base-10 integer spellings to distinguish exact ints from floats.
func xalIsIntStr(s string) bool {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		c0 := alAt(s, 0)
		if ((c0 == 45) && (n > 1)) {
			return xalAllDigits(s, 1, n)
		} else {
			return xalAllDigits(s, 0, n)
		}
	}
}

// Iteratively walks parsed S-expressions and vectors to detect any unmodelled f64 literal.
func xalHasF64P(stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if f64p(x) {
			return true
		} else if pairp(x) {
			return xalHasF64P(alCons(alHead(x), alCons(alTail(x), rest)))
		} else if vecp(x) {
			return xalHasF64P(xalRevAppend(reverse(xalVecToList(x)), rest))
		} else {
			return xalHasF64P(rest)
		}
	}
}

// Tests whether a byte is a UTF-8 continuation byte (0x80..0xBF).
func xalUtf8ContP(b int64) bool {
	return ((b >= 128) && (b <= 191))
}

// Lean reads its source as UTF-8 and silently turns every invalid byte sequence into U+FFFD, so a literal is
// modelled faithfully only when bytes [i, n) are strict RFC 3629 UTF-8 (no overlongs, surrogates or > U+10FFFF).
func xalUtf8ValidP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		b0 := alAt(s, i)
		if (b0 < 128) {
			return xalUtf8ValidP(s, alWrap((i + 1)), n)
		} else if ((b0 >= 194) && (b0 <= 223)) {
			if ((alWrap((i + 1)) < n) && alTruthy(xalUtf8ContP(alAt(s, alWrap((i + 1)))))) {
				return xalUtf8ValidP(s, alWrap((i + 2)), n)
			} else {
				panic("non-exhaustive")
			}
		} else if ((b0 >= 224) && (b0 <= 239)) {
			if ((alWrap((i + 2)) < n) &&
				alTruthy(func() any {
					b1 := alAt(s, alWrap((i + 1)))
					if (b0 == 224) {
						return ((b1 >= 160) && (b1 <= 191))
					} else if (b0 == 237) {
						return ((b1 >= 128) && (b1 <= 159))
					} else {
						return xalUtf8ContP(b1)
					}
				}()) &&
				alTruthy(xalUtf8ContP(alAt(s, alWrap((i + 2)))))) {
				return xalUtf8ValidP(s, alWrap((i + 3)), n)
			} else {
				panic("non-exhaustive")
			}
		} else if ((b0 >= 240) && (b0 <= 244)) {
			if ((alWrap((i + 3)) < n) &&
				alTruthy(func() any {
					b1 := alAt(s, alWrap((i + 1)))
					if (b0 == 240) {
						return ((b1 >= 144) && (b1 <= 191))
					} else if (b0 == 244) {
						return ((b1 >= 128) && (b1 <= 143))
					} else {
						return xalUtf8ContP(b1)
					}
				}()) &&
				alTruthy(xalUtf8ContP(alAt(s, alWrap((i + 2))))) &&
				alTruthy(xalUtf8ContP(alAt(s, alWrap((i + 3)))))) {
				return xalUtf8ValidP(s, alWrap((i + 4)), n)
			} else {
				panic("non-exhaustive")
			}
		} else {
			return nil
		}
	}
}

// Iteratively walks parsed S-expressions and vectors for any string or symbol name whose bytes are not valid UTF-8
// (a runtime byte string that no Lean `String` can represent); returns t when one is found.
func xalHasNonUtf8P(stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if stringp(x) {
			if alTruthy(xalUtf8ValidP(x, 0, alLen(x))) {
				return xalHasNonUtf8P(rest)
			} else {
				return true
			}
		} else if symbolp(x) {
			nm := alStr(x)
			if alTruthy(xalUtf8ValidP(nm, 0, alLen(nm))) {
				return xalHasNonUtf8P(rest)
			} else {
				return true
			}
		} else if pairp(x) {
			return xalHasNonUtf8P(alCons(alHead(x), alCons(alTail(x), rest)))
		} else if vecp(x) {
			return xalHasNonUtf8P(xalRevAppend(reverse(xalVecToList(x)), rest))
		} else {
			return xalHasNonUtf8P(rest)
		}
	}
}

// Fail-closed message for a string or symbol whose bytes Lean would read back as a different (U+FFFD) value.
func xalNonUtf8Msg() string {
	return "string literal or symbol name is not valid UTF-8 (Lean would decode it as a different string; extraction fails closed)"
}

// Parses Alien source via the compiler's own parse-lisp reader and fails closed on any f64 or non-UTF-8 literal.
func xalParseLisp(src string) XalResPair {
	forms := parseLisp(src)
	if alTruthy(xalHasF64P([]any{forms})) {
		return alCons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)")
	} else if alTruthy(xalHasNonUtf8P([]any{forms})) {
		return alCons(nil, xalNonUtf8Msg())
	} else {
		return alCons(true, forms)
	}
}

// Parses Alien source with pure `try-parse-lisp`, returning `(t . forms)` or `(nil . msg)` without `!try`.
func xalParseLispGuarded(src string) XalResPair {
	r := tryParseLisp(src)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCons(nil, alCat("parse error: ", alStr(alAt(r, 1))))
	} else if alTruthy(xalHasF64P([]any{alAt(r, 1)})) {
		return alCons(nil, "float literal is not modelled by the Lean extractor (f64 values are unmodelled; extraction fails closed)")
	} else if alTruthy(xalHasNonUtf8P([]any{alAt(r, 1)})) {
		return alCons(nil, xalNonUtf8Msg())
	} else {
		return alCons(true, alAt(r, 1))
	}
}

// Pushes right-hand-side expressions of let-style bindings onto a traversal worklist.
func xalPushBindVals(binds any, stk any) any {
	if (binds == nil) {
		return stk
	} else {
		b := alHead(binds)
		if (pairp(b) && pairp(alTail(b))) {
			return xalPushBindVals(alTail(binds), alCons(alHead(alTail(b)), stk))
		} else {
			return xalPushBindVals(alTail(binds), stk)
		}
	}
}

// Pushes all test and body expressions from cond clauses onto a traversal worklist.
func xalPushCondClauses(clauses any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		if pairp(cl) {
			return xalPushCondClauses(alTail(clauses), xalRevAppend(cl, stk))
		} else {
			return xalPushCondClauses(alTail(clauses), stk)
		}
	}
}

// Recognizes the case-insensitive :when guard keyword inside match clauses.
func xalWhenKwP(x any) any {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), ":when"))
}

// Returns (vec ok pat has-guard guard body-list)
func xalSplitMatchClause(cl any) any {
	if ((!pairp(cl)) || (!alTruthy(xalProperListP(cl)))) {
		return []any{nil, nil, nil, nil, nil}
	} else {
		pat := alHead(cl)
		rest := alTail(cl)
		if (pairp(rest) && alTruthy(xalWhenKwP(alHead(rest)))) {
			if (pairp(alTail(rest)) && pairp(alTail(alTail(rest)))) {
				return []any{true, pat, true, nth(1, rest), alTail(alTail(rest))}
			} else {
				return []any{nil, nil, nil, nil, nil}
			}
		} else {
			return []any{true, pat, nil, true, rest}
		}
	}
}

// Pushes body expressions of case clauses (skipping datum key lists) onto a traversal worklist.
func xalPushCaseClauses(clauses any, stk any) any {
	if (clauses == nil) {
		return stk
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && pairp(alTail(cl))) {
			return xalPushCaseClauses(alTail(clauses), xalRevAppend(alTail(cl), stk))
		} else {
			return xalPushCaseClauses(alTail(clauses), stk)
		}
	}
}

// Validates match clause structure and pushes each arm's optional :when guard and body onto the stack.
func xalPushMatchClauses(clauses any, stk any) any {
	if (clauses == nil) {
		return alCons(true, stk)
	} else {
		sr := xalSplitMatchClause(alHead(clauses))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, nil)
		} else {
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body := alAt(sr, 4)
			__th_1 := func() any { if alTruthy(hasg) { return alCons(guard, stk) }; return stk }()
			__th_2 := xalRevAppend(body, __th_1)
			return xalPushMatchClauses(alTail(clauses), __th_2)
		}
	}
}

// Identifies stateful, I/O, actor, FFI, JIT, or unmodelled float-vector primitives forbidden in pure code.
func xalImpureOpP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		raw := stringDowncase(alStr(sym))
		s := func() any { if ((alLen(raw) > 7) && alEqual(alSub(raw, 0, 7), "__xa_b_")) { return alSub(raw, 7, alLen(raw)) }; return raw }()
		return (alEqual(s, "defvar") ||
			alEqual(s, "setq") ||
			alEqual(s, "while") ||
			alEqual(s, "print") ||
			alEqual(s, "print-err") ||
			alEqual(s, "write-stdout") ||
			alEqual(s, "read-file") ||
			alEqual(s, "write-file") ||
			alEqual(s, "append-file") ||
			alEqual(s, "bytes-write-file") ||
			alEqual(s, "bytes-patch-u32") ||
			alEqual(s, "read-line") ||
			alEqual(s, "mmap-file") ||
			alEqual(s, "cli-args") ||
			alEqual(s, "spawn") ||
			alEqual(s, "pmap") ||
			alEqual(s, "pmap-vec") ||
			alEqual(s, "pfold") ||
			alEqual(s, "future") ||
			alEqual(s, "force") ||
			alEqual(s, "futurep") ||
			alEqual(s, "self") ||
			alEqual(s, "send") ||
			alEqual(s, "recv") ||
			alEqual(s, "recv-timeout") ||
			alEqual(s, "monitor") ||
			alEqual(s, "make-pid") ||
			alEqual(s, "xa-write-elf-raw") ||
			alEqual(s, "xa-try") ||
			alEqual(s, "error") ||
			alEqual(s, "return-val") ||
			alEqual(s, "catch-return") ||
			alEqual(s, "apply") ||
			alEqual(s, "funcall") ||
			alEqual(s, "map-fold") ||
			alEqual(s, "sys-argv") ||
			alEqual(s, "sys-stat") ||
			alEqual(s, "sys-lstat") ||
			alEqual(s, "sys-readlink") ||
			alEqual(s, "sys-getcwd") ||
			alEqual(s, "sys-mkdir") ||
			alEqual(s, "sys-rename") ||
			alEqual(s, "sys-unlink") ||
			alEqual(s, "sys-time-ns") ||
			alEqual(s, "sys-wall-seconds") ||
			alEqual(s, "sys-readdir") ||
			alEqual(s, "sys-exec") ||
			alEqual(s, "proc-spawn") ||
			alEqual(s, "proc-write") ||
			alEqual(s, "proc-read-line") ||
			alEqual(s, "proc-wait") ||
			alEqual(s, "unix-listen") ||
			alEqual(s, "unix-accept") ||
			alEqual(s, "unix-connect") ||
			alEqual(s, "unix-read-line") ||
			alEqual(s, "unix-read-line-bounded") ||
			alEqual(s, "unix-write") ||
			alEqual(s, "unix-write-bounded") ||
			alEqual(s, "unix-close") ||
			alEqual(s, "node-listen") ||
			alEqual(s, "node-connect") ||
			alEqual(s, "xa-jit-call") ||
			alEqual(s, "xa-jit-sandbox") ||
			alEqual(s, "xa-jit-sandbox-stats") ||
			alEqual(s, "xa-jit-sandbox-isolated") ||
			alEqual(s, "f64-vec-make") ||
			alEqual(s, "f64-vec-from-list") ||
			alEqual(s, "f64-vec-len") ||
			alEqual(s, "f64-vec-ref") ||
			alEqual(s, "f64-vec-set") ||
			alEqual(s, "f64-vec-add") ||
			alEqual(s, "f64-vec-mul") ||
			alEqual(s, "f64-vec-scale") ||
			alEqual(s, "f64-vec-axpy") ||
			alEqual(s, "f64-vec-dot") ||
			alEqual(s, "f64-vec-sum") ||
			alEqual(s, "f32-vec-dot") ||
			alEqual(s, "f32-vec-sum") ||
			alEqual(s, "ffi-ptr-add") ||
			alEqual(s, "ffi-read-bytes") ||
			alEqual(s, "ffi-write-bytes") ||
			alEqual(s, "ffi-read-str") ||
			alEqual(s, "ffi-read-cstr") ||
			alEqual(s, "ffi-read-i64") ||
			alEqual(s, "ffi-read-i64-fx") ||
			alEqual(s, "ffi-write-i64") ||
			alEqual(s, "ffi-read-i32") ||
			alEqual(s, "ffi-read-u32") ||
			alEqual(s, "ffi-write-i32") ||
			alEqual(s, "ffi-read-f64") ||
			alEqual(s, "ffi-write-f64") ||
			alEqual(s, "ffi-read-f32") ||
			alEqual(s, "ffi-write-f32") ||
			alEqual(s, "ffi-read-u32-be") ||
			alEqual(s, "ffi-write-u32-be") ||
			alEqual(s, "ffi-read-u64-be") ||
			alEqual(s, "ffi-write-u64-be") ||
			alEqual(s, "ffi-read-u8") ||
			alEqual(s, "ffi-write-u8") ||
			alEqual(s, "ffi-memcpy") ||
			alEqual(s, "ffi-memset") ||
			alEqual(s, "ffi-find-json-special") ||
			alEqual(s, "ffi-skip-json-ws") ||
			alEqual(s, "ffi-span-eq") ||
			alEqual(s, "ffi-memeq") ||
			alEqual(s, "ffi-copy-at") ||
			alEqual(s, "ffi-scan-copy-json-str") ||
			alEqual(s, "ffi-parse-i64-to") ||
			alEqual(s, "ffi-parse-f64-to") ||
			alEqual(s, "ffi-read-leb128-to") ||
			alEqual(s, "ffi-read-zigzag-to") ||
			alEqual(s, "ffi-read-zigzag-array") ||
			alEqual(s, "ffi-write-i64-dec") ||
			alEqual(s, "ffi-write-leb128") ||
			alEqual(s, "ffi-write-zigzag") ||
			alEqual(s, "ffi-write-zigzag-from") ||
			alEqual(s, "ffi-write-zigzag-array") ||
			alEqual(s, "ffi-read-f64-vec") ||
			alEqual(s, "ffi-read-f64-vec-into!") ||
			alEqual(s, "ffi-write-f64-vec") ||
			alEqual(s, "ffi-read-i64-vec") ||
			alEqual(s, "ffi-write-i64-vec") ||
			alEqual(s, "ffi-alloc-buf") ||
			alEqual(s, "ffi-free-buf") ||
			alEqual(s, "ffi-state-get") ||
			alEqual(s, "ffi-state-set") ||
			alEqual(s, "ffi-secret-alloc") ||
			alEqual(s, "ffi-zeroize!") ||
			alEqual(s, "sys-fd-read-ptr") ||
			alEqual(s, "sys-fd-read-exact-ptr") ||
			alEqual(s, "sys-fd-write-ptr") ||
			alEqual(s, "sys-fd-read-bytes") ||
			alEqual(s, "sys-fd-write-bytes"))
	}
}

// Recognizes pure core special forms accepted by the Lean extractor.
func xalPureSpecialP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("quote"):
		return true
	case alSym("if"):
		return true
	case alSym("let"):
		return true
	case alSym("par-let"):
		return true
	case alSym("let*"):
		return true
	case alSym("mv-let"):
		return true
	case alSym("bind"):
		return true
	case alSym("lambda"):
		return true
	case alSym("values"):
		return true
	case alSym("progn"):
		return true
	case alSym("with-arena"):
		return true
	case alSym("and"):
		return true
	case alSym("or"):
		return true
	case alSym("cond"):
		return true
	case alSym("case"):
		return true
	case alSym("match"):
		return true
	default:
		return nil
	}
}

// Builtin argument-count ranges, mirrored from the compiler (xa-builtin-info / xa-builtin-arity-range in
// src/xa_comp_mac.aln): (min . max), max -1 = unbounded; nil = not checked here (+ * list append vec cat
// string-append and map accept any count).
func xalBuiltinArityRange(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("/"), alSym("mod"), alSym("fx+"), alSym("fx*"), alSym("fx/"), alSym("fxmod"), alSym("fxand"), alSym("fxor"), alSym("fxxor"), alSym("fxshl"), alSym("fxshr"), alSym("fxmulhi"), alSym("<"), alSym(">"), alSym("<="), alSym(">="), alSym("="), alSym("fx<"), alSym("fx>"), alSym("fx<="), alSym("fx>="), alSym("fx="), alSym("eq"), alSym("equal"), alSym("cons"), alSym("nth"), alSym("assoc"), alSym("member"), alSym("vec-ref"), alSym("vec-append"), alSym("vec-push"), alSym("vec-take"), alSym("vec-drop"), alSym("i64-vec-make"), alSym("i64-vec-ref"), alSym("f32-vec-make"), alSym("f32-vec-ref"), alSym("f32-vec-add"), alSym("f32-vec-scale"), alSym("i32-vec-make"), alSym("i32-vec-ref"), alSym("i32-vec-add"), alSym("i32-vec-dot"), alSym("u8-vec-make"), alSym("u8-vec-ref"), alSym("map-get"), alSym("map-has"), alSym("map-del"), alSym("get"), alSym("has"), alSym("del"), alSym("char-code-at"), alSym("byte"), alSym("at"), alSym("list-head-or"):
		return alCons(2, 2)
	case alSym("car"), alSym("cdr"), alSym("cadr"), alSym("cddr"), alSym("caar"), alSym("cdar"), alSym("reverse"), alSym("length"), alSym("null"), alSym("not"), alSym("pairp"), alSym("numberp"), alSym("fixnump"), alSym("symbolp"), alSym("stringp"), alSym("vecp"), alSym("mapp"), alSym("pidp"), alSym("i64-vecp"), alSym("f64-vecp"), alSym("f32-vecp"), alSym("i32-vecp"), alSym("u8-vecp"), alSym("vec-len"), alSym("vec-tail"), alSym("i64-vec-from-list"), alSym("i64-vec-len"), alSym("i64-vec-sum"), alSym("i64-popcnt"), alSym("i64-ctz"), alSym("i64-clz"), alSym("f32-vec-from-list"), alSym("f32-vec-len"), alSym("i32-vec-from-list"), alSym("i32-vec-len"), alSym("i32-vec-sum"), alSym("u8-vec-from-list"), alSym("u8-vec-len"), alSym("u8-vec-sum"), alSym("map-len"), alSym("string-length"), alSym("symbol-to-string"), alSym("string-to-symbol"), alSym("sym"), alSym("number-to-string"), alSym("str"), alSym("string-to-number"), alSym("int"), alSym("len"):
		return alCons(1, 1)
	case alSym("vec-set"), alSym("vec-sub"), alSym("i64-vec-set"), alSym("f32-vec-set"), alSym("i32-vec-set"), alSym("u8-vec-set"), alSym("u8-vec-find"), alSym("map-put"), alSym("put"), alSym("substring"), alSym("sub"), alSym("map-get-or"), alSym("get-or"), alSym("vec-get-or"):
		return alCons(3, 3)
	case alSym("make-map"):
		return alCons(0, 0)
	case alSym("-"):
		return alCons(1, -1)
	case alSym("fx-"):
		return alCons(1, 2)
	default:
		return xalBytesBuiltinArity(op)
	}
}

// Formats a compiler-compatible arity mismatch diagnostic from a builtin's (min . max) range.
func xalArityErrorText(name string, rng struct{ Head int64; Tail int64 }, argc int64) string {
	return alCat("Arity mismatch: ", name, " expects ", func() any {
		if (rng.Head == rng.Tail) {
			return alCat(alStr(rng.Head), func() any { if (rng.Head == 1) { return " argument" }; return " arguments" }())
		} else if (rng.Tail < 0) {
			return alCat("at least ", alStr(rng.Head), func() any { if (rng.Head == 1) { return " argument" }; return " arguments" }())
		} else {
			return alCat(alStr(rng.Head), " to ", alStr(rng.Tail), " arguments")
		}
	}(), ", got ", alStr(argc))
}

// nil when the call is fine (or not a checked builtin), else the compiler's error text
func xalBuiltinArityProblem(hd any, args any) any {
	rng := xalBuiltinArityRange(hd)
	if (rng == nil) {
		return nil
	} else {
		n := xalProperListLen(args)
		if ((n >= alHead(rng)) && ((alTail(rng) < 0) || (n <= alTail(rng)))) {
			return nil
		} else {
			return xalArityErrorText(alStr(hd), rng, n)
		}
	}
}

// Reserve native byte and word primitives without admitting them to the Lean model: the float loads and appends,
// ASCII case maps, range hashes, back-references, the boxed vec-make fill and the IEEE-754 bit casts have no AVal
// definition yet (the integer word loads and appends are modelled byte-exactly in xa_lean_prelude_bytes.aln).
// local
func xalUnmodeledBytesP(op AlSym) bool {
	return (alEq(op, alSym("bytes-find-non-ascii")) ||
		alEq(op, alSym("u8-vec-copy-str")) ||
		alEq(op, alSym("strbuf-push-backref!")) ||
		alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("u8-vec-copy-str-2d"), alSym("u8-vec-blit-2d"), alSym("bytes-find-html-special"), alSym("bytes-f64-at"), alSym("bytes-f32-at"), alSym("bytes-f64be-at"), alSym("bytes-ascii-upcase"), alSym("bytes-ascii-downcase"), alSym("bytes-xxh32"), alSym("bytes-xxh64"), alSym("bytes-xxh64-low"), alSym("strbuf-push-f64!"), alSym("strbuf-push-f32!"), alSym("vec-make"), alSym("f64->bits"), alSym("bits->f64"), alSym("f64-fma"), alSym("f32-fma"), alSym("f64-floor"), alSym("f64-ceil"), alSym("f64-trunc"), alSym("f16-bits->f32"), alSym("f32->f16-bits"), alSym("i64-popcnt"), alSym("i64-ctz"), alSym("i64-clz"):
				return true
			default:
				return nil
			}
		}()))
}

// Whitelists every pure Alien builtin that has a faithful definition in the Lean AVal prelude.
func xalPureBuiltinP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return true
	case alSym("-"):
		return true
	case alSym("*"):
		return true
	case alSym("/"):
		return true
	case alSym("mod"):
		return true
	case alSym("fx+"):
		return true
	case alSym("fx-"):
		return true
	case alSym("fx*"):
		return true
	case alSym("fx/"):
		return true
	case alSym("fxmod"):
		return true
	case alSym("fxand"):
		return true
	case alSym("fxor"):
		return true
	case alSym("fxxor"):
		return true
	case alSym("fxshl"):
		return true
	case alSym("fxshr"):
		return true
	case alSym("fxmulhi"):
		return true
	case alSym("<"):
		return true
	case alSym(">"):
		return true
	case alSym("<="):
		return true
	case alSym(">="):
		return true
	case alSym("="):
		return true
	case alSym("fx<"):
		return true
	case alSym("fx>"):
		return true
	case alSym("fx<="):
		return true
	case alSym("fx>="):
		return true
	case alSym("fx="):
		return true
	case alSym("eq"):
		return true
	case alSym("equal"):
		return true
	case alSym("cons"):
		return true
	case alSym("car"):
		return true
	case alSym("cdr"):
		return true
	case alSym("cadr"):
		return true
	case alSym("cddr"):
		return true
	case alSym("caar"):
		return true
	case alSym("cdar"):
		return true
	case alSym("list"):
		return true
	case alSym("append"):
		return true
	case alSym("reverse"):
		return true
	case alSym("length"):
		return true
	case alSym("nth"):
		return true
	case alSym("assoc"):
		return true
	case alSym("member"):
		return true
	case alSym("list-head-or"):
		return true
	case alSym("null"):
		return true
	case alSym("not"):
		return true
	case alSym("pairp"):
		return true
	case alSym("numberp"):
		return true
	case alSym("fixnump"):
		return true
	case alSym("symbolp"):
		return true
	case alSym("stringp"):
		return true
	case alSym("vecp"):
		return true
	case alSym("mapp"):
		return true
	case alSym("pidp"):
		return true
	case alSym("i64-vecp"):
		return true
	case alSym("f64-vecp"):
		return true
	case alSym("f32-vecp"):
		return true
	case alSym("i32-vecp"):
		return true
	case alSym("u8-vecp"):
		return true
	case alSym("vec"):
		return true
	case alSym("vec-ref"):
		return true
	case alSym("vec-set"):
		return true
	case alSym("vec-len"):
		return true
	case alSym("vec-get-or"):
		return true
	case alSym("vec-append"):
		return true
	case alSym("vec-push"):
		return true
	case alSym("vec-sub"):
		return true
	case alSym("vec-take"):
		return true
	case alSym("vec-drop"):
		return true
	case alSym("vec-tail"):
		return true
	case alSym("i64-vec-make"):
		return true
	case alSym("i64-vec-from-list"):
		return true
	case alSym("i64-vec-len"):
		return true
	case alSym("i64-vec-ref"):
		return true
	case alSym("i64-vec-set"):
		return true
	case alSym("i64-vec-sum"):
		return true
	case alSym("f32-vec-make"):
		return true
	case alSym("f32-vec-from-list"):
		return true
	case alSym("f32-vec-len"):
		return true
	case alSym("f32-vec-ref"):
		return true
	case alSym("f32-vec-set"):
		return true
	case alSym("f32-vec-add"):
		return true
	case alSym("f32-vec-scale"):
		return true
	case alSym("i32-vec-make"):
		return true
	case alSym("i32-vec-from-list"):
		return true
	case alSym("i32-vec-len"):
		return true
	case alSym("i32-vec-ref"):
		return true
	case alSym("i32-vec-set"):
		return true
	case alSym("i32-vec-add"):
		return true
	case alSym("i32-vec-dot"):
		return true
	case alSym("i32-vec-sum"):
		return true
	case alSym("u8-vec-make"):
		return true
	case alSym("u8-vec-from-list"):
		return true
	case alSym("u8-vec-len"):
		return true
	case alSym("u8-vec-ref"):
		return true
	case alSym("u8-vec-set"):
		return true
	case alSym("u8-vec-find"):
		return true
	case alSym("u8-vec-sum"):
		return true
	case alSym("make-map"):
		return true
	case alSym("map"):
		return true
	case alSym("map-get"):
		return true
	case alSym("map-get-or"):
		return true
	case alSym("map-put"):
		return true
	case alSym("map-has"):
		return true
	case alSym("map-del"):
		return true
	case alSym("map-len"):
		return true
	case alSym("get"):
		return true
	case alSym("get-or"):
		return true
	case alSym("put"):
		return true
	case alSym("has"):
		return true
	case alSym("del"):
		return true
	case alSym("string-length"):
		return true
	case alSym("string-append"):
		return true
	case alSym("cat"):
		return true
	case alSym("substring"):
		return true
	case alSym("sub"):
		return true
	case alSym("char-code-at"):
		return true
	case alSym("byte"):
		return true
	case alSym("symbol-to-string"):
		return true
	case alSym("string-to-symbol"):
		return true
	case alSym("sym"):
		return true
	case alSym("number-to-string"):
		return true
	case alSym("str"):
		return true
	case alSym("string-to-number"):
		return true
	case alSym("int"):
		return true
	case alSym("len"):
		return true
	case alSym("at"):
		return true
	default:
		return xalBytesBuiltinP(op)
	}
}

// Recognizes the variadic `&rest` parameter delimiter symbol (case-insensitively).
func xalRestSymP(x any) any {
	return (symbolp(x) &&
		(!(x == nil)) &&
		(!(alEq(x, true))) &&
		alEqual(stringDowncase(alStr(x)), "&rest"))
}

// Parses a let/bind/lambda target into `(vec sym has-ty ty)` (or nil on nil/t/&rest rebinding or bad shape).
func xalLetLhsParts(lhs any) any {
	if (symbolp(lhs) && (!(lhs == nil)) && (!(alEq(lhs, true))) && (!alTruthy(xalRestSymP(lhs)))) {
		return []any{lhs, nil, nil}
	} else if (pairp(lhs) &&
		(xalProperListLen(lhs) == 2) &&
		symbolp(alHead(lhs)) &&
		(!(alHead(lhs) == nil)) &&
		(!(alTruthy(xalnTagP(lhs, true)))) &&
		(!alTruthy(xalRestSymP(alHead(lhs))))) {
		return []any{alHead(lhs), true, alHead(alTail(lhs))}
	} else {
		return nil
	}
}

// Extracts the bound variable symbol from a possibly type-annotated let binding target.
func xalLetLhsSym(lhs any) any {
	lp := xalLetLhsParts(lhs)
	if (lp == nil) {
		return nil
	} else {
		return alAt(lp, 0)
	}
}

// Rejects duplicate binding names (case-insensitively) within parallel let/par-let headers.
func xalLetBindsNoDupP(binds any, seen any) any {
	if (binds == nil) {
		return true
	} else {
		b := alHead(binds)
		vs := func() any { if (pairp(b) && (xalProperListLen(b) == 2)) { return xalLetLhsSym(alHead(b)) }; return nil }()
		if (vs == nil) {
			return nil
		} else {
			key := stringDowncase(alStr(vs))
			if alHas(seen, key) {
				return nil
			} else {
				return xalLetBindsNoDupP(alTail(binds), alPut(seen, key, true))
			}
		}
	}
}

// Checks whether an Alien type expression has a faithful `AVal` runtime type guard (failing closed on unmodeled types).
func xalAvalGuardSupportedP(ty any) any {
	if (ty == nil) {
		return true
	} else if symbolp(ty) {
		s := xalUnbangTypeStr(ty)
		return (!(alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "slice") || alEqual(s, "future")))
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty))) {
		s := xalUnbangTypeStr(alHead(ty))
		args := alTail(ty)
		if (alEqual(s, "fn") || alEqual(s, "function") || alEqual(s, "values") || alEqual(s, "future")) {
			return nil
		} else if alEqual(s, "?") {
			return alAnd(pairp(args), func() any { return xalAvalGuardSupportedP(alHead(args)) })
		} else if alEqual(s, "pid") {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd((alTail(args) == nil), func() any { return xalAvalGuardSupportedP(alHead(args)) })
				},
			)
		} else if alEqual(s, "or") {
			return alAnd((xalProperListLen(args) >= 2), func() any { return xalOptTypesAvalGuardSupportedP(args) })
		} else if alEqual(s, "tuple") {
			return true
		} else if alEqual(s, "struct") {
			return alAnd(pairp(args), func() any { return xalAvalGuardSupportedP(alHead(args)) })
		} else {
			return true
		}
	} else {
		return nil
	}
}

// Checks `AVal` runtime type-guard coverage across a list of optional type expressions.
func xalOptTypesAvalGuardSupportedP(tys any) any {
	if (tys == nil) {
		return true
	} else if ((alHead(tys) == nil) || alTruthy(xalAvalGuardSupportedP(alHead(tys)))) {
		return xalOptTypesAvalGuardSupportedP(alTail(tys))
	} else {
		return nil
	}
}

// Validates the shape, type annotations (including effect vars), and purity of all bindings in a let/let*/par-let form.
func xalValidLetBindsEffP(binds any, tmap any, epset any) any {
	if (binds == nil) {
		return true
	} else if (!pairp(binds)) {
		return nil
	} else {
		b := alHead(binds)
		if (pairp(b) && (xalProperListLen(b) == 2)) {
			lp := xalLetLhsParts(alHead(b))
			if ((!(lp == nil)) &&
				((alAt(lp, 1) == nil) ||
					(alTruthy(xalTypeExprPWithEff(alAt(lp, 2), tmap, epset, true, true)) &&
						alTruthy(xalTypePureOkP(alAt(lp, 2))) &&
						(!(alTruthy(xalT21cTypeHasLinP(alAt(lp, 2)))))))) {
				return xalValidLetBindsEffP(alTail(binds), tmap, epset)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Validates the shape and optional type annotations of all bindings in a let/let*/par-let form.
func xalValidLetBindsP(binds any, tmap any) any {
	return xalValidLetBindsEffP(binds, tmap, nil)
}

// Extracts bound variable symbols in order from a bind/mv-let binder list supporting bare sym and typed (sym T).
func xalMvBinderSyms(bnds any, acc any) any {
	if (bnds == nil) {
		return reverse(acc)
	} else {
		vs := xalLetLhsSym(alHead(bnds))
		return xalMvBinderSyms(
			alTail(bnds),
			func() any { if (vs == nil) { return acc }; return alCons(vs, acc) }(),
		)
	}
}

// Validates every binder in a bind/mv-let header, rejecting duplicates, `!` unique types, and invalid/nil annotations.
func xalValidMvBindersP(bnds any, tmap any, epset any, seen any) any {
	if (bnds == nil) {
		return true
	} else if (!pairp(bnds)) {
		return nil
	} else {
		lp := xalLetLhsParts(alHead(bnds))
		if (lp == nil) {
			return nil
		} else {
			key := stringDowncase(alStr(alAt(lp, 0)))
			if ((!(alHas(seen, key))) &&
				((alAt(lp, 1) == nil) ||
					(alTruthy(xalTypeExprPWithEff(alAt(lp, 2), tmap, epset, nil, true)) &&
						alTruthy(xalTypePureOkP(alAt(lp, 2))) &&
						(!(alTruthy(xalT21cTypeHasLinP(alAt(lp, 2)))))))) {
				return xalValidMvBindersP(alTail(bnds), tmap, epset, alPut(seen, key, true))
			} else {
				return nil
			}
		}
	}
}

// Parses a lambda parameter list of bare or typed (sym T) binders plus optional trailing `&rest` param, rejecting duplicates and invalid types.
func xalParseLambdaParamsLoop(ps any, seen any, names any, types any) any {
	if (ps == nil) {
		return alCons(true, []any{reverse(names), reverse(types), nil, nil, nil})
	} else if (!pairp(ps)) {
		return alCons(nil, nil)
	} else if alTruthy(xalRestSymP(alHead(ps))) {
		if (pairp(alTail(ps)) && (alTail(alTail(ps)) == nil)) {
			lp := xalLetLhsParts(alHead(alTail(ps)))
			if ((lp == nil) ||
				(alTruthy(alAt(lp, 1)) &&
					((alAt(lp, 2) == nil) || alEq(alAt(lp, 2), true) || alEq(alAt(lp, 2), alSym("_"))))) {
				return alCons(nil, nil)
			} else {
				key := stringDowncase(alStr(alAt(lp, 0)))
				if alHas(seen, key) {
					return alCons(nil, nil)
				} else {
					return alCons(true, []any{
						reverse(names),
						reverse(types),
						true,
						alAt(lp, 0),
						func() any { if alTruthy(alAt(lp, 1)) { return alAt(lp, 2) }; return nil }(),
					})
				}
			}
		} else {
			return alCons(nil, nil)
		}
	} else {
		lp := xalLetLhsParts(alHead(ps))
		if ((lp == nil) ||
			(alTruthy(alAt(lp, 1)) &&
				((alAt(lp, 2) == nil) || alEq(alAt(lp, 2), true) || alEq(alAt(lp, 2), alSym("_"))))) {
			return alCons(nil, nil)
		} else {
			key := stringDowncase(alStr(alAt(lp, 0)))
			if alHas(seen, key) {
				return alCons(nil, nil)
			} else {
				return xalParseLambdaParamsLoop(
					alTail(ps),
					alPut(seen, key, true),
					alCons(alAt(lp, 0), names),
					alCons(func() any { if alTruthy(alAt(lp, 1)) { return alAt(lp, 2) }; return nil }(), types),
				)
			}
		}
	}
}

// Parses `(lambda ((x T1) y [&rest (xs (list T))]) [-> RetType] body...)` into an 8-slot vector or nil on bad syntax.
func xalParseLambdaForm(expr any) any {
	if (pairp(expr) &&
		alTruthy(xalProperListP(expr)) &&
		alEq(alHead(expr), alSym("lambda")) &&
		(xalProperListLen(expr) >= 3) &&
		alTruthy(xalProperListP(alHead(alTail(expr))))) {
		pr := xalParseLambdaParamsLoop(alHead(alTail(expr)), map[any]any{}, nil, nil)
		if (alHead(pr) == nil) {
			return nil
		} else {
			pi := alTail(pr)
			params := alAt(pi, 0)
			ptypes := alAt(pi, 1)
			hasRest := alAt(pi, 2)
			rname := alAt(pi, 3)
			rty := alAt(pi, 4)
			rest := alTail(alTail(expr))
			if (pairp(rest) && alTruthy(xalArrowSymP(alHead(rest)))) {
				if (pairp(alTail(rest)) && pairp(alTail(alTail(rest)))) {
					return []any{params, ptypes, true, alHead(alTail(rest)), alTail(alTail(rest)), hasRest, rname, rty}
				} else {
					return nil
				}
			} else if pairp(rest) {
				return []any{params, ptypes, nil, nil, rest, hasRest, rname, rty}
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Ensures every clause in a cond form is a non-empty proper list.
func xalValidClausesP(clauses any) any {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xalProperListP(cl))) {
			return xalValidClausesP(alTail(clauses))
		} else {
			return nil
		}
	}
}

// Records a bindable symbol in the lexical-scope map while ignoring nil and t constants.
func xalPureAddSym(s any, bnd XalSymSet) XalSymSet {
	if (symbolp(s) && (!(s == nil)) && (!(alEq(s, true)))) {
		return alNarrow[XalSymSet](alPut(bnd, s, true))
	} else {
		return bnd
	}
}

// Inserts a list of parameter or binder symbols into the purity checker's lexical environment.
func xalPureAddSyms(syms []any, bnd XalSymSet) XalSymSet {
	if (syms == nil) {
		return bnd
	} else {
		return xalPureAddSyms(alTail(syms), xalPureAddSym(alHead(syms), bnd))
	}
}

// Extends the lexical environment with pattern variables from a list of match sub-patterns.
func xalPureAddPatVarsList(pats any, bnd any, vmap any) any {
	if (pats == nil) {
		return bnd
	} else {
		return xalPureAddPatVarsList(alTail(pats), xalPureAddPatVars(alHead(pats), bnd, vmap), vmap)
	}
}

// Adds variables bound by a match pattern (excluding wildcards, quotes, and nullary data ctors) to scope; patterns
// are pre-normalized by `xal-mnorm-pat`, so any `else` left in a pattern is an ordinary binder.
func xalPureAddPatVars(pat any, bnd any, vmap any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return bnd
	} else if symbolp(pat) {
		if (alEq(pat, alSym("_")) ||
			((!(vmap == nil)) && alHas(vmap, pat) && (alAt(alGet(vmap, pat), 2) == nil))) {
			return bnd
		} else {
			return alPut(bnd, pat, true)
		}
	} else if (pairp(pat) && alTruthy(xalProperListP(pat)) && symbolp(alHead(pat))) {
		if (alTruthy(xalnTagP(pat, alSym("quote"))) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
			return bnd
		} else {
			return xalPureAddPatVarsList(alTail(pat), bnd, vmap)
		}
	} else {
		return bnd
	}
}

// Pushes a list of expressions paired with a shared lexical environment onto the purity worklist.
func xalPurePush(exprs any, bnd any, stk any) any {
	if (exprs == nil) {
		return stk
	} else {
		return xalPurePush(alTail(exprs), bnd, alCons(alCons(alHead(exprs), bnd), stk))
	}
}

// The native comparator first checks object identity and raises on deep trees.
// A bounded query with only exact scalar leaves is independent of either case.
// Store a size bound in lexical bindings. Ordinary bindings carry the symbol t.
// Sums bounded structural sizes across compound key constructor arguments, aborting if budget runs out.
func xalKeyPartsSize(args any, bnd any, budget any) any {
	if (args == nil) {
		return 0
	} else if ((budget <= 0) || (!pairp(args))) {
		return nil
	} else {
		n := xalKeySize(alHead(args), bnd, budget)
		if (n == nil) {
			return nil
		} else {
			rest := xalKeyPartsSize(alTail(args), bnd, alWrap((budget - n)))
			if (rest == nil) {
				return nil
			} else {
				return alWrap((n + rest))
			}
		}
	}
}

// Bounds the structural size of a map/member/assoc key expression to guarantee identity-independent equality.
func xalKeySize(expr any, bnd any, budget any) any {
	if (budget <= 0) {
		return nil
	} else if ((expr == nil) || alEq(expr, true) || stringp(expr)) {
		return 1
	} else if numberp(expr) {
		if alTruthy(xalIsIntStr(alStr(expr))) {
			return 1
		} else {
			return nil
		}
	} else if symbolp(expr) {
		n := alGet(bnd, expr)
		if (numberp(n) && (n <= budget)) {
			return n
		} else {
			return nil
		}
	} else if (!pairp(expr)) {
		return nil
	} else if (alTruthy(xalnTagP(expr, alSym("quote"))) &&
		(xalProperListLen(expr) == 2) &&
		(symbolp(alHead(alTail(expr))) ||
			stringp(alHead(alTail(expr))) ||
			(alHead(alTail(expr)) == nil))) {
		return 1
	} else if ((!(alHas(bnd, alHead(expr)))) &&
		alTruthy(member(alHead(expr), []any{alSym("map"), alSym("vec"), alSym("list"), alSym("cons")}))) {
		n := xalKeyPartsSize(alTail(expr), bnd, alWrap((budget - 1)))
		if (n == nil) {
			return nil
		} else {
			return alWrap((n + 1))
		}
	} else {
		return nil
	}
}

// Verifies that every key position in a (map k v ...) literal satisfies the bounded scalar-leaf key check.
func xalMapLiteralKeysOk(args any, bnd any) any {
	if (args == nil) {
		return true
	} else {
		return alAnd(
			pairp(args),
			func() any {
				return alAnd(
					pairp(alTail(args)),
					func() any {
						return alAnd(
							xalKeySize(alHead(args), bnd, 64),
							func() any {
								return xalMapLiteralKeysOk(alTail(alTail(args)), bnd)
							},
						)
					},
				)
			},
		)
	}
}

// Enforces bounded, identity-independent keys on map, member, and assoc calls so Lean and runtime agree.
func xalVerifiedKeysP(expr any, bnd any) any {
	hd := alHead(expr)
	if alEq(hd, alSym("map")) {
		return xalMapLiteralKeysOk(alTail(expr), bnd)
	} else if alTruthy(member(
		hd,
		[]any{
			alSym("get"),
			alSym("map-get"),
			alSym("get-or"),
			alSym("map-get-or"),
			alSym("put"),
			alSym("map-put"),
			alSym("has"),
			alSym("map-has"),
			alSym("del"),
			alSym("map-del"),
		},
	)) {
		return alAnd(pairp(alTail(alTail(expr))), func() any { return xalKeySize(nth(2, expr), bnd, 64) })
	} else if alTruthy(member(hd, []any{alSym("member"), alSym("assoc")})) {
		return alAnd(pairp(alTail(expr)), func() any { return xalKeySize(alHead(alTail(expr)), bnd, 64) })
	} else {
		return true
	}
}

// Refines a lexical variable's key size to 1 in the then-branch of (symbolp x) or (stringp x) guards.
func xalKeyRefineThen(test any, bnd any) any {
	if (pairp(test) &&
		(xalProperListLen(test) == 2) &&
		alTruthy(member(alHead(test), []any{alSym("symbolp"), alSym("stringp")})) &&
		(!(alHas(bnd, alHead(test)))) &&
		symbolp(alHead(alTail(test))) &&
		alHas(bnd, alHead(alTail(test)))) {
		return alPut(bnd, alHead(alTail(test)), 1)
	} else {
		return bnd
	}
}

// Queues let/let* initializer expressions and propagates bounded key sizes into the body scope.
func xalPurePushLetLoop(binds any, evalBnd any, bodyBnd any, seqP any, rvals any) any {
	if (binds == nil) {
		return alCons(rvals, bodyBnd)
	} else {
		b := alHead(binds)
		vsym := xalLetLhsSym(alHead(b))
		rvals1 := alCons(alCons(alHead(alTail(b)), evalBnd), rvals)
		size := xalKeySize(alHead(alTail(b)), evalBnd, 64)
		bodyBnd1 := func() any { if (symbolp(vsym) && (!(vsym == nil)) && (!(alEq(vsym, true)))) { return alPut(bodyBnd, vsym, alOr(size, func() any { return true })) }; return bodyBnd }()
		return xalPurePushLetLoop(
			alTail(binds),
			func() any { if alTruthy(seqP) { return bodyBnd1 }; return evalBnd }(),
			bodyBnd1,
			seqP,
			rvals1,
		)
	}
}

// Schedules let/let*/par-let initializers and body forms in evaluation order for the purity verifier.
func xalPurePushLet(binds any, body any, bnd any, seqP any, rem any) any {
	lr := xalPurePushLetLoop(binds, bnd, bnd, seqP, nil)
	rvals := alHead(lr)
	bodyBnd := alTail(lr)
	stk1 := xalPurePush(reverse(body), bodyBnd, rem)
	return xalRevAppend(rvals, stk1)
}

// Pushes reversed cond clauses onto the purity stack so clauses are checked left-to-right.
func xalPurePushCondClausesRev(rclauses any, bnd any, stk any) any {
	if (rclauses == nil) {
		return stk
	} else {
		cl := alHead(rclauses)
		return xalPurePushCondClausesRev(
			alTail(rclauses),
			bnd,
			func() any { if pairp(cl) { return xalPurePush(reverse(cl), bnd, stk) }; return stk }(),
		)
	}
}

// Pushes reversed case clause bodies onto the purity stack without treating key datums as expressions.
func xalPurePushCaseClausesRev(rclauses any, bnd any, stk any) any {
	if (rclauses == nil) {
		return stk
	} else {
		cl := alHead(rclauses)
		return xalPurePushCaseClausesRev(
			alTail(rclauses),
			bnd,
			func() any { if (pairp(cl) && pairp(alTail(cl))) { return xalPurePush(reverse(alTail(cl)), bnd, stk) }; return stk }(),
		)
	}
}

// Validates reversed match arms and queues each arm's :when guard and body under its pattern bindings.
func xalPurePushMatchClausesRev(rclauses any, bnd any, vmap any, stk any) any {
	if (rclauses == nil) {
		return alCons(true, stk)
	} else {
		sr := xalSplitMatchClause(alHead(rclauses))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, nil)
		} else {
			armBnd := xalPureAddPatVars(alAt(sr, 1), bnd, vmap)
			stk1 := xalPurePush(reverse(alAt(sr, 4)), armBnd, stk)
			stk2 := func() any { if alTruthy(alAt(sr, 2)) { return alCons(alCons(alAt(sr, 3), armBnd), stk1) }; return stk1 }()
			return xalPurePushMatchClausesRev(alTail(rclauses), bnd, vmap, stk2)
		}
	}
}

// Check lambda applications and special call heads before inspecting the argument worklist.
// local
func xalCheckPureCallHead(hd any, expr any, bnd any, rem any, ctx any, allowed any, effects any, vmap any, tmap any, epset any) any {
	if (pairp(hd) && alEq(alHead(hd), alSym("lambda"))) {
		li := xalParseLambdaForm(hd)
		if (li == nil) {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed or invalid lambda application"))
		} else if alTruthy(alAt(li, 5)) {
			if ((!(alAt(li, 7) == nil)) && (!(alTruthy(xalRestListTypeP(alAt(li, 7), tmap, epset))))) {
				return alCons(nil, alCat("Type error: invalid &rest parameter type in lambda in ", ctx))
			} else {
				return alCons(nil, alCat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction"))
			}
		} else if (alTruthy(xalProperListP(alTail(expr))) &&
			(xalProperListLen(alTail(expr)) == xalProperListLen(alAt(li, 0))) &&
			alTruthy(xalCheckOptTypesValidEffP(alAt(li, 1), tmap, epset, nil, true)) &&
			alTruthy(xalOptTypesPureOkP(alAt(li, 1))) &&
			alTruthy(xalOptTypesAvalGuardSupportedP(alAt(li, 1))) &&
			((alAt(li, 2) == nil) ||
				(alTruthy(xalTypeExprPWithEff(alAt(li, 3), tmap, epset, nil, true)) &&
					alTruthy(xalTypePureOkP(alAt(li, 3))) &&
					alTruthy(xalAvalGuardSupportedP(alAt(li, 3)))))) {
			bodyBnd := xalPureAddSyms(alAt(li, 0), bnd)
			stk1 := xalPurePush(reverse(alAt(li, 4)), bodyBnd, rem)
			stk2 := xalPurePush(reverse(alTail(expr)), bnd, stk1)
			return xalCheckExprPureLoop(stk2, ctx, allowed, effects, vmap, tmap, epset)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed or invalid lambda application"))
		}
	} else if (!symbolp(hd)) {
		return alCons(nil, alCat("purity violation in ", ctx, ": non-symbol call head"))
	} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
		return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset)
	} else if alTruthy(xalImpureOpP(hd)) {
		return alCons(nil, alCat("purity violation in ", ctx, ": forbidden impure form (", alStr(hd), " ...)"))
	} else if alEq(hd, alSym("lambda")) {
		li := xalParseLambdaForm(expr)
		if (li == nil) {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed or invalid lambda form"))
		} else if alTruthy(alAt(li, 5)) {
			if ((!(alAt(li, 7) == nil)) && (!(alTruthy(xalRestListTypeP(alAt(li, 7), tmap, epset))))) {
				return alCons(nil, alCat("Type error: invalid &rest parameter type in lambda in ", ctx))
			} else {
				return alCons(nil, alCat("Lean verify error: variadic &rest parameter in lambda in ", ctx, " is unsupported in pure Lean extraction"))
			}
		} else if (alTruthy(xalCheckOptTypesValidEffP(alAt(li, 1), tmap, epset, nil, true)) &&
			alTruthy(xalOptTypesPureOkP(alAt(li, 1))) &&
			alTruthy(xalOptTypesAvalGuardSupportedP(alAt(li, 1))) &&
			((alAt(li, 2) == nil) ||
				(alTruthy(xalTypeExprPWithEff(alAt(li, 3), tmap, epset, nil, true)) &&
					alTruthy(xalTypePureOkP(alAt(li, 3))) &&
					alTruthy(xalAvalGuardSupportedP(alAt(li, 3)))))) {
			bodyBnd := xalPureAddSyms(alAt(li, 0), bnd)
			stk1 := xalPurePush(reverse(alAt(li, 4)), bodyBnd, rem)
			return xalCheckExprPureLoop(stk1, ctx, allowed, effects, vmap, tmap, epset)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed or invalid lambda form"))
		}
	} else {
		return xalCheckPureCallForms(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
	}
}

// Validate structured forms and extend the worklist with their scoped subexpressions.
// local
func xalCheckPureCallForms(hd any, expr any, bnd any, rem any, ctx any, allowed any, effects any, vmap any, tmap any, epset any) any {
	if (alEq(hd, alSym("if")) && (xalProperListLen(expr) == 4)) {
		test := alHead(alTail(expr))
		return xalCheckExprPureLoop(
			alCons(alCons(test, bnd), alCons(alCons(nth(2, expr), xalKeyRefineThen(test, bnd)), alCons(alCons(nth(3, expr), bnd), rem))),
			ctx,
			allowed,
			effects,
			vmap,
			tmap,
			epset,
		)
	} else if (alEq(hd, alSym("map")) &&
		(alHas(bnd, alSym("make-map")) ||
			alHas(bnd, alSym("map-put")) ||
			((!(effects == nil)) && alHas(effects, alSym("make-map"))) ||
			((!(effects == nil)) && alHas(effects, alSym("map-put"))))) {
		return alCons(nil, alCat("Lean verify error: shadowed map constructor in ", ctx))
	} else if (!(alTruthy(xalVerifiedKeysP(expr, bnd)))) {
		return alCons(nil, alCat("Lean verify error: unbounded or identity-sensitive key in ", ctx, " (", alStr(hd), ")"))
	} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
		if (alTruthy(xalProperListP(expr)) &&
			(xalProperListLen(expr) >= 3) &&
			alTruthy(xalValidLetBindsEffP(alHead(alTail(expr)), tmap, epset)) &&
			(alEq(hd, alSym("let*")) || alTruthy(xalLetBindsNoDupP(alHead(alTail(expr)), map[any]any{})))) {
			return xalCheckExprPureLoop(
				xalPurePushLet(alHead(alTail(expr)), alTail(alTail(expr)), bnd, alEq(hd, alSym("let*")), rem),
				ctx,
				allowed,
				effects,
				vmap,
				tmap,
				epset,
			)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed or duplicate ", alStr(hd), " bindings"))
		}
	} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
		if (alTruthy(xalProperListP(expr)) &&
			(xalProperListLen(expr) >= 4) &&
			alTruthy(xalProperListP(alHead(alTail(expr)))) &&
			alTruthy(xalValidMvBindersP(alHead(alTail(expr)), tmap, epset, map[any]any{}))) {
			prod := nth(2, expr)
			bodyBnd := xalPureAddSyms(xalMvBinderSyms(alHead(alTail(expr)), nil), bnd)
			stk1 := xalPurePush(reverse(alTail(alTail(alTail(expr)))), bodyBnd, rem)
			stk2 := func() any { if (pairp(prod) && alTruthy(xalnTagP(prod, alSym("values"))) && alTruthy(xalProperListP(prod))) { return xalPurePush(reverse(alTail(prod)), bnd, stk1) }; return alCons(alCons(prod, bnd), stk1) }()
			return xalCheckExprPureLoop(stk2, ctx, allowed, effects, vmap, tmap, epset)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed ", alStr(hd), " form"))
		}
	} else if (alEq(hd, alSym("values")) && (!(xalProperListLen(alTail(expr)) == 1))) {
		return alCons(nil, alCat("unsupported in verified model in ", ctx, ": (values ...) with ", alStr(xalProperListLen(alTail(expr))), " value(s) is only modelled as the direct producer of bind/mv-let (the runtime returns only the first value in every other context)"))
	} else if alEq(hd, alSym("cond")) {
		if (alTruthy(xalProperListP(expr)) && alTruthy(xalValidClausesP(alTail(expr)))) {
			return xalCheckExprPureLoop(
				xalPurePushCondClausesRev(reverse(alTail(expr)), bnd, rem),
				ctx,
				allowed,
				effects,
				vmap,
				tmap,
				epset,
			)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed cond clauses"))
		}
	} else if (alEq(hd, alSym("case")) &&
		alTruthy(xalProperListP(expr)) &&
		alTruthy(xalCaseBareVecKeyP(alTail(expr)))) {
		return alCons(nil, alCat("Lean verify error: bare vector case key in ", ctx, " (the compiler reads #(a ...) as the key list (__xa_vec_lit a ...), so it matches each element", " and the symbol __xa_vec_lit, never the vector; write ((#(a ...)) ...) to match the vector)"))
	} else if alEq(hd, alSym("case")) {
		if (alTruthy(xalProperListP(expr)) &&
			(xalProperListLen(expr) >= 2) &&
			alTruthy(xalValidCaseClausesP(alTail(alTail(expr)), nil))) {
			scrut := alHead(alTail(expr))
			stk1 := xalPurePushCaseClausesRev(reverse(alTail(alTail(expr))), bnd, rem)
			return xalCheckExprPureLoop(alCons(alCons(scrut, bnd), stk1), ctx, allowed, effects, vmap, tmap, epset)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed case form"))
		}
	} else if alEq(hd, alSym("match")) {
		if (alTruthy(xalProperListP(expr)) &&
			(xalProperListLen(expr) >= 2) &&
			alTruthy(xalProperListP(alTail(alTail(expr))))) {
			scrut := alHead(alTail(expr))
			mr := xalPurePushMatchClausesRev(reverse(alTail(alTail(expr))), bnd, vmap, rem)
			if (alHead(mr) == nil) {
				return alCons(nil, alCat("purity violation in ", ctx, ": malformed match clause (check :when guard and body)"))
			} else {
				return xalCheckExprPureLoop(
					alCons(alCons(scrut, bnd), alTail(mr)),
					ctx,
					allowed,
					effects,
					vmap,
					tmap,
					epset,
				)
			}
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": malformed match form"))
		}
	} else {
		return xalCheckPureRegularCall(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
	}
}

// Reject unmodelled or effectful calls and enqueue arguments of recognized calls.
// local
func xalCheckPureRegularCall(hd any, expr any, bnd any, rem any, ctx any, allowed any, effects any, vmap any, tmap any, epset any) any {
	if ((!(effects == nil)) && alHas(effects, hd)) {
		return alCons(nil, alCat("purity violation in ", ctx, ": pure code cannot call effectful function ", alStr(hd), " (", alGet(effects, hd), ")"))
	} else if (alTruthy(xalUnmodeledBytesP(hd)) && (!(alHas(bnd, hd)))) {
		return alCons(nil, alCat("No Lean model for native primitive ", alStr(hd), " in ", ctx))
	} else if (alEq(hd, alSym("ffi-callback")) && (!(alHas(bnd, hd)))) {
		return alCons(nil, alCat("purity violation in ", ctx, ": ffi-callback is an opaque !ffi effect (static C callback address) with no Lean 4 model; annotate the function !ffi"))
	} else if (alTruthy(xalProperListP(alTail(expr))) &&
		alTruthy(xalPureBuiltinP(hd)) &&
		(!(alHas(bnd, hd))) &&
		(!((!(allowed == nil)) && alHas(allowed, hd))) &&
		alTruthy(xalBuiltinArityProblem(hd, alTail(expr)))) {
		return alCons(nil, xalBuiltinArityProblem(hd, alTail(expr)))
	} else if (alTruthy(xalPureSpecialP(hd)) ||
		alTruthy(xalPureBuiltinP(hd)) ||
		alTruthy(xalT18ContractHeadP(hd)) ||
		alTruthy(xalT18aExprHeadP(hd)) ||
		((!(allowed == nil)) && alHas(allowed, hd))) {
		if alTruthy(xalProperListP(alTail(expr))) {
			return xalCheckExprPureLoop(
				xalPurePush(reverse(alTail(expr)), bnd, rem),
				ctx,
				allowed,
				effects,
				vmap,
				tmap,
				epset,
			)
		} else {
			return alCons(nil, alCat("purity violation in ", ctx, ": improper call form (", alStr(hd), " ...)"))
		}
	} else {
		return alCons(nil, alCat("purity violation in ", ctx, ": disallowed or unmodeled op (", alStr(hd), " ...)"))
	}
}

// Tail-recursive static purity, arity, key-safety, and model-coverage verifier over an expression worklist.
func xalCheckExprPureLoop(stk any, ctx any, allowed any, effects any, vmap any, tmap any, epset any) any {
	if (stk == nil) {
		return alCons(true, nil)
	} else {
		item := alHead(stk)
		expr := alHead(item)
		bnd := alTail(item)
		rem := alTail(stk)
		if vecp(expr) {
			return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset)
		} else if (!pairp(expr)) {
			if ((!symbolp(expr)) || (expr == nil) || alEq(expr, true) || alHas(bnd, expr)) {
				return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset)
			} else if ((!(vmap == nil)) && alHas(vmap, expr) && (alAt(alGet(vmap, expr), 2) == nil)) {
				return alCons(nil, alCat("Lean verify error: bare nullary constructor ", alStr(expr), " is a function value at runtime (write (", alStr(expr), ") to construct it)"))
			} else if (alTruthy(xalImpureOpP(expr)) || ((!(effects == nil)) && alHas(effects, expr))) {
				return alCons(nil, alCat("Lean verify error: effectful op/function cannot be used as value: ", alStr(expr)))
			} else if alTruthy(xalPureSpecialP(expr)) {
				return alCons(nil, alCat("Lean verify error: special form cannot be used as value: ", alStr(expr)))
			} else if alTruthy(xalUnmodeledBytesP(expr)) {
				return alCons(nil, alCat("No Lean model for native primitive ", alStr(expr), " in ", ctx))
			} else if ((((!(allowed == nil)) && alHas(allowed, expr)) || alTruthy(xalPureBuiltinP(expr))) &&
				(!((!(vmap == nil)) && alHas(vmap, expr) && (alAt(alGet(vmap, expr), 2) == nil)))) {
				return alCons(nil, alCat("Lean verify error: first-class function value is unsupported: ", alStr(expr)))
			} else if alTruthy(xalKnownTypeSymP(expr)) {
				return alCons(nil, alCat("Lean verify error: unbound variable ", alStr(expr), " in ", ctx, " (a type name used as a value, e.g. a return type written after the parameter list; the compiler rejects it with Unbound variable)"))
			} else {
				return xalCheckExprPureLoop(rem, ctx, allowed, effects, vmap, tmap, epset)
			}
		} else {
			hd := alHead(expr)
			return xalCheckPureCallHead(hd, expr, bnd, rem, ctx, allowed, effects, vmap, tmap, epset)
		}
	}
}

// Lists collection type names that permit Alien's linear-ownership '!' prefix (e.g. !map, !vec).
func xalBangBaseP(s any) any {
	return (alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "strbuf"))
}

// Recognizes packed numeric vector base type names supporting length-indexed `(T N)` syntax.
// local
func xalPackedVecBaseP(s string) bool {
	return (alEqual(s, "i64-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec"))
}

// Validates a length-indexed vector bound: exact non-negative integer literal <= 1048576.
// local
func xalVecLenLitP(n any) bool {
	return (numberp(n) && (!f64p(n)) && alTruthy(xalIsIntStr(alStr(n))) && (n >= 0) && (n <= 1048576))
}

// Returns the exact length literal of a length-indexed packed numeric vector type, or nil otherwise.
// local
func xalPackedVecTypeLen(ty any) any {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) == 2) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alEq(alHead(ty), true))) &&
		alTruthy(xalPackedVecBaseP(xalUnbangTypeStr(alHead(ty)))) &&
		alTruthy(xalVecLenLitP(alHead(alTail(ty))))) {
		return alHead(alTail(ty))
	} else {
		return nil
	}
}

// Returns the exact length literal of any length-indexed vector type (`(vec T N)` or packed), or nil otherwise.
// local
func xalVecTypeLen(ty any) any {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) == 3) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alEq(alHead(ty), true))) &&
		alEqual(xalUnbangTypeStr(alHead(ty)), "vec") &&
		alTruthy(xalVecLenLitP(nth(2, ty)))) {
		return nth(2, ty)
	} else {
		return xalPackedVecTypeLen(ty)
	}
}

// Lowercases a type name and strips a valid leading linear-ownership '!' sigil.
func xalUnbangTypeStr(sym any) any {
	s := stringDowncase(func() any { if symbolp(sym) { return alStr(sym) }; return sym }())
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		base := alSub(s, 1, alLen(s))
		if alTruthy(xalBangBaseP(base)) {
			return base
		} else {
			return s
		}
	} else {
		return s
	}
}

// Recognizes built-in Alien type keywords (scalars, vectors, maps, lists, pairs, pids, futures).
func xalKnownTypeSymP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := xalUnbangTypeStr(sym)
		return alOr(
			alEqual(s, "i64"),
			func() any {
				return alOr(
					alEqual(s, "int"),
					func() any {
						return alOr(
							alEqual(s, "integer"),
							func() any {
								return alOr(
									alEqual(s, "fixnum"),
									func() any {
										return alOr(
											alEqual(s, "num"),
											func() any {
												return alOr(
													alEqual(s, "number"),
													func() any {
														return alOr(
															alEqual(s, "f64"),
															func() any {
																return alOr(
																	alEqual(s, "float"),
																	func() any {
																		return alOr(
																			alEqual(s, "bool"),
																			func() any {
																				return alOr(
																					alEqual(s, "boolean"),
																					func() any {
																						return alOr(
																							alEqual(s, "str"),
																							func() any {
																								return alOr(
																									alEqual(s, "string"),
																									func() any {
																										return alOr(
																											alEqual(s, "sym"),
																											func() any {
																												return alOr(
																													alEqual(s, "symbol"),
																													func() any {
																														return alOr(
																															alEqual(s, "slice"),
																															func() any {
																																return alOr(
																																	alEqual(s, "f64-vec"),
																																	func() any {
																																		return alOr(
																																			alEqual(s, "i64-vec"),
																																			func() any {
																																				return alOr(
																																					alEqual(s, "f32-vec"),
																																					func() any {
																																						return alOr(
																																							alEqual(s, "i32-vec"),
																																							func() any {
																																								return alOr(
																																									alEqual(s, "u8-vec"),
																																									func() any {
																																										return alOr(
																																											alEqual(s, "vec"),
																																											func() any {
																																												return alOr(
																																													alEqual(s, "vector"),
																																													func() any {
																																														return alOr(
																																															alEqual(s, "pvec"),
																																															func() any {
																																																return alOr(
																																																	alEqual(s, "map"),
																																																	func() any {
																																																		return alOr(
																																																			alEqual(s, "pid"),
																																																			func() any {
																																																				return alOr(
																																																					alEqual(s, "any"),
																																																					func() any {
																																																						return alOr(
																																																							alEqual(s, "val"),
																																																							func() any {
																																																								return alOr(
																																																									alEqual(s, "strbuf"),
																																																									func() any {
																																																										return alOr(
																																																											alEqual(s, "list"),
																																																											func() any {
																																																												return alOr(
																																																													alEqual(s, "pair"),
																																																													func() any {
																																																														return alOr(
																																																															alEqual(s, "fn"),
																																																															func() any {
																																																																return alOr(
																																																																	alEqual(s, "function"),
																																																																	func() any {
																																																																		return alOr(alEqual(s, "future"), func() any { return xalT15RecSymOkP(s) })
																																																																	},
																																																																)
																																																															},
																																																														)
																																																													},
																																																												)
																																																											},
																																																										)
																																																									},
																																																								)
																																																							},
																																																						)
																																																					},
																																																				)
																																																			},
																																																		)
																																																	},
																																																)
																																															},
																																														)
																																													},
																																												)
																																											},
																																										)
																																									},
																																								)
																																							},
																																						)
																																					},
																																				)
																																			},
																																		)
																																	},
																																)
																															},
																														)
																													},
																												)
																											},
																										)
																									},
																								)
																							},
																						)
																					},
																				)
																			},
																		)
																	},
																)
															},
														)
													},
												)
											},
										)
									},
								)
							},
						)
					},
				)
			},
		)
	}
}

// Typed runtime guards of the AVal model (see the SOUNDNESS POLICY): AOT enforces runtime parameter, return,
// and struct/data constructor field guards across i64 (61-bit fixnum, 64-bit for raw all-i64 structs), nullable
// `(? T)`, length-only `(tuple ...)`, `pvec`, primitives, structs, and ADTs.
// Tests whether a type annotation denotes a 61-bit fixnum-checked integer (Wave-T11: `i64`/`fixnum` only, never
// the exact arbitrary-precision `int`, which carries no fix61 range).
func xalI64TypeP(ty any) any {
	if ((ty == nil) || (!symbolp(ty))) {
		return nil
	} else {
		s := xalUnbangTypeStr(ty)
		return (alEqual(s, "i64") || alEqual(s, "fixnum"))
	}
}

// Tests whether a type annotation denotes the exact arbitrary-precision integer type `int` (alias `integer`).
func xalIntExactTypeP(ty any) any {
	if ((ty == nil) || (!symbolp(ty))) {
		return nil
	} else {
		s := xalUnbangTypeStr(ty)
		return (alEqual(s, "int") || alEqual(s, "integer"))
	}
}

// Tests whether a type annotation denotes the numeric union `num` (alias `number`), which widens i64, int and f64.
func xalNumTypeP(ty any) any {
	if ((ty == nil) || (!symbolp(ty))) {
		return nil
	} else {
		s := xalUnbangTypeStr(ty)
		return (alEqual(s, "num") || alEqual(s, "number"))
	}
}

// Tests whether a type annotation denotes an IEEE-754 float (f64 or float).
func xalF64TypeP(ty any) any {
	if ((ty == nil) || (!symbolp(ty))) {
		return nil
	} else {
		s := xalUnbangTypeStr(ty)
		return (alEqual(s, "f64") || alEqual(s, "float"))
	}
}

// Detects all-i64 field type lists used for raw-i64 struct detection.
func xalAllI64TypesP(ftypes []any) bool {
	return xalListAllP(
		func(ty any) any {
			return xalI64TypeP(ty)
		},
		ftypes,
	)
}

// Detects whether a struct declaration qualifies for AOT's unboxed raw-i64 layout (non-generic, 1..6 i64 fields).
func xalStructRawI64P(srec any) any {
	ftypes := alAt(srec, 2)
	hasT := alAt(srec, 3)
	tparams := alAt(srec, 4)
	eparams := func() any { if (alLen(srec) >= 6) { return alAt(srec, 5) }; return nil }()
	return alAnd(
		hasT,
		func() any {
			return alAnd(
				(tparams == nil),
				func() any {
					return alAnd(
						(eparams == nil),
						func() any {
							return alAnd(
								pairp(ftypes),
								func() any {
									return alAnd((xalProperListLen(ftypes) <= 6), func() any { return xalAllI64TypesP(ftypes) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Detects whether a struct declaration qualifies for AOT's unboxed raw-f64 layout (non-generic, 1..6 f64 fields).
func xalStructRawF64P(srec any) any {
	ftypes := alAt(srec, 2)
	hasT := alAt(srec, 3)
	tparams := alAt(srec, 4)
	eparams := func() any { if (alLen(srec) >= 6) { return alAt(srec, 5) }; return nil }()
	return alAnd(
		hasT,
		func() any {
			return alAnd(
				(tparams == nil),
				func() any {
					return alAnd(
						(eparams == nil),
						func() any {
							return alAnd(
								pairp(ftypes),
								func() any {
									return alAnd(
										(xalProperListLen(ftypes) <= 6),
										func() any {
											return xalListAllP(
												func(ty any) any {
													return xalF64TypeP(ty)
												},
												ftypes,
											)
										},
									)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Emits the Lean `AVal -> Bool` runtime type-guard predicate matching AOT's subtag check for struct `sn` (152/120/104).
func xalStructGuardPred(sn any, srec any) any {
	if alTruthy(xalT21aNtSrecP(srec)) {
		return xalT21aNtGuardPred(srec)
	} else {
		tag := xalLeanStr(alCat("__struct_", alStr(sn)))
		nf := alStr(xalProperListLen(alAt(srec, 1)))
		if alTruthy(xalStructRawI64P(srec)) {
			return alCat("(aIsRawStruct 0 ", tag, " ", nf, ")")
		} else if alTruthy(xalStructRawF64P(srec)) {
			return alCat("(aIsRawStruct 1 ", tag, " ", nf, ")")
		} else {
			return alCat("(aIsBoxedStruct ", tag, " ", nf, ")")
		}
	}
}

// Strips one or more leading `(? ...)` nullable wrappers, returning `(cons is-opt inner-type)`.
func xalUnwrapOptType(ty any, isOpt any) any {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(xalUnbangTypeStr(alHead(ty)), "?") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil)) {
		return xalUnwrapOptType(alHead(alTail(ty)), true)
	} else {
		return alCons(isOpt, ty)
	}
}

// Unwraps `(struct Name)` to `Name` only when `Name` is a declared struct or ADT in `tenv`.
func xalUnwrapStructType(ty any, tenv any) any {
	if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(xalUnbangTypeStr(alHead(ty)), "struct") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(alHead(alTail(ty))) &&
		alTruthy(func() any {
			nm := alHead(alTail(ty))
			smap := xalTenvSmap(tenv)
			dmap := xalTenvDmap(tenv)
			return (((!(smap == nil)) && alHas(smap, nm)) || ((!(dmap == nil)) && alHas(dmap, nm)))
		}())) {
		return alHead(alTail(ty))
	} else {
		return ty
	}
}

// Wraps an emitted AVal function body with AOT-faithful parameter and return runtime type guards.
func xalFnI64Guard(d any, bstr any, tenv any) any {
	pnames := xalListMap(
		func(p any) any {
			return xalLeanVar(p)
		},
		alAt(d, 1),
	)
	rbody := xalAvalWrapRetGuardDef(alAt(d, 4), bstr, tenv)
	return xalAvalWrapParamsGuards(pnames, alAt(d, 3), rbody, tenv, nil)
}

// Wraps a constructor or struct body expression with AOT-faithful runtime field type guards.
func xalFieldConds(ftypes any, names any, body any, tenv any, allowBig any) any {
	return xalAvalWrapParamsGuards(names, ftypes, body, tenv, allowBig)
}

// data-constructor application: bind the already-emitted arguments so the guard and the value share one evaluation.
func xalDataCtorWrap(tag string, ftypes []any, es XalStrList, tenv any) string {
	names := xalDataCtorNames(xalProperListLen(es), 1, nil)
	elems := alCons(alCat("AVal.err ", xalLeanStr(tag)), names)
	vecs := alCat("(AVal.vec [", xalJoin(elems, ", "), "])")
	inner := xalFieldConds(ftypes, names, vecs, tenv, nil)
	return alCat("(", xalDataCtorLets(names, es), inner, ")")
}

// Generates temporary Lean let-binder names (__xg1, __xg2, ...) to evaluate constructor args once.
func xalDataCtorNames(n int64, i int64, acc XalStrList) XalStrList {
	if (i > n) {
		return reverse(acc)
	} else {
		return xalDataCtorNames(n, alWrap((i + 1)), alCons(alCat("__xg", alStr(i)), acc))
	}
}

// Formats chained Lean `let __xgN := expr;` bindings preceding a guarded data constructor vector.
func xalDataCtorLets(names XalStrList, es XalStrList) string {
	if (names == nil) {
		return ""
	} else {
		return alCat("let ", alHead(names), " := ", alHead(es), "; ", xalDataCtorLets(alTail(names), alTail(es)))
	}
}

// Tail-recursively parses bare, typed (x ty), refined (x ty pred), and optional trailing `&rest` parameter declarations.
func xalParseParamListLoop(ps any, allowRest any, names any, types any, hasT any, preqs any) any {
	if (ps == nil) {
		return alCons(true, []any{reverse(names), reverse(types), hasT, reverse(preqs), nil, nil, nil})
	} else if (!pairp(ps)) {
		return alCons(nil, nil)
	} else {
		p := alHead(ps)
		if alTruthy(xalRestSymP(p)) {
			if (alTruthy(allowRest) && pairp(alTail(ps)) && (alTail(alTail(ps)) == nil)) {
				rp := alHead(alTail(ps))
				if (symbolp(rp) && (!(rp == nil)) && (!(alEq(rp, true))) && (!alTruthy(xalRestSymP(rp)))) {
					return alCons(true, []any{reverse(names), reverse(types), hasT, reverse(preqs), true, rp, nil})
				} else if (pairp(rp) &&
					alTruthy(xalProperListP(rp)) &&
					(xalProperListLen(rp) == 2) &&
					symbolp(alHead(rp)) &&
					(!(alHead(rp) == nil)) &&
					(!(alEq(alHead(rp), true))) &&
					(!alTruthy(xalRestSymP(alHead(rp)))) &&
					(!(alHead(alTail(rp)) == nil)) &&
					(!(alEq(alHead(alTail(rp)), true))) &&
					(!(alEq(alHead(alTail(rp)), alSym("_"))))) {
					return alCons(true, []any{
						reverse(names),
						reverse(types),
						true,
						reverse(preqs),
						true,
						alHead(rp),
						alHead(alTail(rp)),
					})
				} else {
					return alCons(nil, nil)
				}
			} else {
				return alCons(nil, nil)
			}
		} else if symbolp(p) {
			return xalParseParamListLoop(alTail(ps), allowRest, alCons(p, names), alCons(nil, types), hasT, preqs)
		} else if (pairp(p) &&
			(xalProperListLen(p) == 2) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			(!alTruthy(xalRestSymP(alHead(p))))) {
			return xalParseParamListLoop(
				alTail(ps),
				allowRest,
				alCons(alHead(p), names),
				alCons(alHead(alTail(p)), types),
				true,
				preqs,
			)
		} else if (pairp(p) &&
			(xalProperListLen(p) == 3) &&
			symbolp(alHead(p)) &&
			(!(alHead(p) == nil)) &&
			(!alTruthy(xalRestSymP(alHead(p))))) {
			return xalParseParamListLoop(
				alTail(ps),
				allowRest,
				alCons(alHead(p), names),
				alCons(alHead(alTail(p)), types),
				true,
				alCons(nth(2, p), preqs),
			)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Parses a parameter list with explicit control over whether a trailing `&rest` parameter is permitted.
func xalParseParamListWith(ps any, allowRest any) any {
	return xalParseParamListLoop(ps, allowRest, nil, nil, nil, nil)
}

// Parses a struct/variant field list (disallowing `&rest`) into names, type annotations, typed-flag, and preconditions.
func xalParseParamList(ps any) any {
	return xalParseParamListWith(ps, nil)
}

// Recognizes the `->` return-type delimiter symbol in function headers.
func xalArrowSymP(x any) any {
	return (symbolp(x) && alEqual(alStr(x), "->"))
}

// Checks whether a form is a symbol starting with `!`, identifying capability annotations.
func xalSymBangP(x any) any {
	return alAnd(
		symbolp(x),
		func() any {
			return func() any {
				s := alStr(x)
				return ((alLen(s) > 0) && (alAt(s, 0) == 33))
			}()
		},
	)
}

// Validates a normalized capability name against Alien's supported effect capabilities.
func xalCapNameValidP(low any) any {
	return (alEqual(low, "io") ||
		alEqual(low, "fs-ro") ||
		alEqual(low, "fs-rw") ||
		alEqual(low, "fs") ||
		alEqual(low, "net") ||
		alEqual(low, "exec") ||
		alEqual(low, "actors") ||
		alEqual(low, "jit") ||
		alEqual(low, "try") ||
		alEqual(low, "dyn") ||
		alEqual(low, "ffi"))
}

// Tests whether a symbol is a valid effect variable (`!e` where `e` is not a builtin cap, `pure`, or unique base).
func xalEffVarSymP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		raw := alStr(sym)
		if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
			return nil
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			return ((xalLastSlashLoop(low, 0, -1) < 0) &&
				(!(alEqual(low, "pure"))) &&
				(!alTruthy(xalCapNameValidP(low))) &&
				(!alTruthy(xalBangBaseP(low))))
		}
	}
}

// Tests whether an effect specifier contains any concrete impure capability (`!io`, `!fs`, ..., `!dyn`).
func xalEffHasConcreteCapP(eff any) any {
	if (eff == nil) {
		return nil
	} else if symbolp(eff) {
		raw := alStr(eff)
		return alAnd(
			(alLen(raw) >= 2),
			func() any {
				return alAnd(
					(alAt(raw, 0) == 33),
					func() any {
						return xalCapNameValidP(stringDowncase(alSub(raw, 1, alLen(raw))))
					},
				)
			},
		)
	} else if pairp(eff) {
		return alOr(
			xalEffHasConcreteCapP(alHead(eff)),
			func() any {
				return xalEffHasConcreteCapP(alTail(eff))
			},
		)
	} else {
		return nil
	}
}

// Detects whether a type expression mentions `future` or `(future T)` anywhere (impure concurrency).
func xalTypeHasFutureP(ty any) any {
	if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		return alEqual(xalUnbangTypeStr(ty), "future")
	} else if pairp(ty) {
		return alOr(xalTypeHasFutureP(alHead(ty)), func() any { return xalTypeHasFutureP(alTail(ty)) })
	} else {
		return nil
	}
}

// Detects whether a type expression contains any 3-arg `(fn (...) R eff)` with a concrete impure capability.
func xalTypeHasImpureFnP(ty any) any {
	if ((ty == nil) || (!pairp(ty))) {
		return nil
	} else if (alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alTruthy(func() any {
			s := xalUnbangTypeStr(alHead(ty))
			return (alEqual(s, "fn") || alEqual(s, "function"))
		}()) &&
		(xalProperListLen(alTail(ty)) == 3)) {
		return alOr(
			xalEffHasConcreteCapP(nth(3, ty)),
			func() any {
				return alOr(xalTypeHasImpureFnP(nth(1, ty)), func() any { return xalTypeHasImpureFnP(nth(2, ty)) })
			},
		)
	} else {
		return alOr(xalTypeHasImpureFnP(alHead(ty)), func() any { return xalTypeHasImpureFnP(alTail(ty)) })
	}
}

// Checks that a type expression is admissible in pure Lean extraction (no `future`, concrete impure `fn` caps, or impure effect instantiations).
func xalTypePureOkP(ty any) any {
	return ((!alTruthy(xalTypeHasFutureP(ty))) &&
		(!alTruthy(xalTypeHasImpureFnP(ty))) &&
		(!alTruthy(xalEffHasConcreteCapP(ty))))
}

// Verifies pure-type admissibility across a list of optional type expressions (nil entries are untyped).
func xalOptTypesPureOkP(tys any) any {
	if (tys == nil) {
		return true
	} else if ((alHead(tys) == nil) || alTruthy(xalTypePureOkP(alHead(tys)))) {
		return xalOptTypesPureOkP(alTail(tys))
	} else {
		return nil
	}
}

// Verifies pure-type admissibility across all variant field types of a `data` declaration.
func xalVariantsTypesPureOkP(vs any) any {
	if (vs == nil) {
		return true
	} else if alTruthy(xalOptTypesPureOkP(alAt(alHead(vs), 2))) {
		return xalVariantsTypesPureOkP(alTail(vs))
	} else {
		return nil
	}
}

// Validates each capability or effect variable inside a parenthesized `(fn (...) R (!c1 !e))` effect list.
func xalFnEffListValidP(xs any, epset any, allowAnyEff any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		el := alHead(xs)
		if (!symbolp(el)) {
			return nil
		} else {
			raw := alStr(el)
			if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
				return nil
			} else {
				low := stringDowncase(alSub(raw, 1, alLen(raw)))
				if (alTruthy(xalCapNameValidP(low)) ||
					(alTruthy(xalEffVarSymP(el)) &&
						(alTruthy(allowAnyEff) || ((!(epset == nil)) && alHas(epset, stringDowncase(raw)))))) {
					return xalFnEffListValidP(alTail(xs), epset, allowAnyEff)
				} else {
					return nil
				}
			}
		}
	}
}

// Validates the 3rd effect argument of `(fn (A ...) R eff)`: `()`, `!pure`, `!cap`, declared `!e`, or `(!c1 !e)`.
func xalFnEffSpecValidWithP(eff any, epset any, allowAnyEff any) any {
	if (eff == nil) {
		return true
	} else if symbolp(eff) {
		raw := alStr(eff)
		if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
			return nil
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			return alOr(
				alEqual(low, "pure"),
				func() any {
					return alOr(
						xalCapNameValidP(low),
						func() any {
							return alAnd(
								xalEffVarSymP(eff),
								func() any {
									return alOr(
										allowAnyEff,
										func() any {
											return ((!(epset == nil)) && alHas(epset, stringDowncase(raw)))
										},
									)
								},
							)
						},
					)
				},
			)
		}
	} else if (pairp(eff) && alTruthy(xalProperListP(eff))) {
		return xalFnEffListValidP(eff, epset, allowAnyEff)
	} else {
		return nil
	}
}

// Validates a `(fn (...) R eff)` effect argument against the function's declared effect-variable set.
func xalFnEffSpecValidP(eff any, epset any) any {
	return xalFnEffSpecValidWithP(eff, epset, nil)
}

// Checks syntactic validity of a `(fn (...) R eff)` effect argument before per-definition effect-scope binding.
func xalFnEffSpecShapeP(eff any) any {
	return xalFnEffSpecValidWithP(eff, nil, true)
}

// Tests whether a header token is a single `!cap` symbol or a `(!cap1 !cap2 ...)` capability list.
func xalCapFormP(c0 any) any {
	return alOr(
		xalSymBangP(c0),
		func() any {
			return alAnd(pairp(c0), func() any { return xalSymBangP(alHead(c0)) })
		},
	)
}

// Parses one `!cap` or declared `!e` annotation on a `def` header, rejecting `!pure` and undeclared effect vars.
func xalParseOneCapWith(sym any, epset any) any {
	if (!symbolp(sym)) {
		return alCons(nil, alCat("Unknown capability annotation: ", alStr(sym)))
	} else {
		raw := alStr(sym)
		if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
			return alCons(nil, alCat("Unknown capability annotation: ", raw))
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			fullLow := stringDowncase(raw)
			if alEqual(low, "pure") {
				return alCons(nil, "Capability error: functions are pure by default; !pure is removed")
			} else if alTruthy(xalCapNameValidP(low)) {
				return alCons(true, alCons(alSym("concrete"), low))
			} else if (alTruthy(xalEffVarSymP(sym)) && (!(epset == nil)) && alHas(epset, fullLow)) {
				return alCons(true, alCons(alSym("evar"), fullLow))
			} else if alTruthy(xalEffVarSymP(sym)) {
				return alCons(nil, alCat("Capability error: undeclared effect variable ", raw))
			} else {
				return alCons(nil, alCat("Unknown capability annotation: ", raw))
			}
		}
	}
}

// Parses and validates one `!cap` annotation without declared effect variables.
func xalParseOneCap(sym any) any {
	return xalParseOneCapWith(sym, nil)
}

// Validates every capability or effect variable in a parenthesized cap list, marking `'effect` if any concrete cap appears.
func xalParseCapListLoopWith(xs any, epset any, hasother any, hasConcrete any, acc any) any {
	if (xs == nil) {
		if (hasother == nil) {
			return alCons(nil, "Unknown capability annotation: empty capability list")
		} else {
			return alCons(true, []any{
				func() any { if alTruthy(hasConcrete) { return alSym("effect") }; return alSym("pure") }(),
				nil,
				bytesConcat(reverse(alCons(")", acc))),
			})
		}
	} else if (!pairp(xs)) {
		return alCons(nil, "Unknown capability annotation: invalid capability list")
	} else {
		return xalLetOk(
			(pr(xalParseOneCapWith(alHead(xs), epset)))(),
			func() any {
				sep := func() any { if (alTail(acc) == nil) { return "" }; return " " }()
				nacc := alCons(alStr(alHead(xs)), alCons(sep, acc))
				nc := alOr(hasConcrete, func() any { return alEq(alHead(pr), alSym("concrete")) })
				return xalParseCapListLoopWith(alTail(xs), epset, true, nc, nacc)
			}(),
		)
	}
}

// Parses a `def` capability spec with declared effect variables, returning `(vec cap-mode cap-err cap-spec)`.
func xalParseFnCapSpecWith(c0 any, epset any) any {
	if symbolp(c0) {
		pr := xalParseOneCapWith(c0, epset)
		if (alHead(pr) == nil) {
			return []any{alSym("effect"), alTail(pr), alStr(c0)}
		} else {
			return []any{
				func() any { if alEq(alHead(alTail(pr)), alSym("concrete")) { return alSym("effect") }; return alSym("pure") }(),
				nil,
				alStr(c0),
			}
		}
	} else if (pairp(c0) && alTruthy(xalProperListP(c0))) {
		res := xalParseCapListLoopWith(c0, epset, nil, nil, []any{"("})
		if (alHead(res) == nil) {
			return []any{alSym("effect"), alTail(res), ""}
		} else {
			return alTail(res)
		}
	} else {
		return []any{alSym("effect"), "Unknown capability annotation: invalid capability spec", ""}
	}
}

// Returns `(vec cap-mode cap-err cap-spec)` for a `def` capability spec with no effect variables in scope.
func xalParseFnCapSpec(c0 any) any {
	return xalParseFnCapSpecWith(c0, nil)
}

// Validates that every element of a type-argument list is a well-formed Alien type expression under `epset`.
func xalTypeExprListEffP(xs any, tmap any, epset any, allowBang any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xalTypeExprPWithEff(alHead(xs), tmap, epset, allowBang, true))) {
		return xalTypeExprListEffP(alTail(xs), tmap, epset, allowBang)
	} else {
		return nil
	}
}

// Validates that every element of a type-argument list is a well-formed Alien type expression.
func xalTypeExprListP(xs any, tmap any, allowBang any) any {
	return xalTypeExprListEffP(xs, tmap, nil, allowBang)
}

// Validates union `(or T1 T2 ...)` members: forbids `!unique`, rejects all-nil unions, allows `nil` beside non-nil types.
func xalOrMemberListEffP(xs any, tmap any, epset any, hasNonNil any, inArg any) any {
	if (xs == nil) {
		return hasNonNil
	} else if (!pairp(xs)) {
		return nil
	} else if (alHead(xs) == nil) {
		return xalOrMemberListEffP(alTail(xs), tmap, epset, hasNonNil, inArg)
	} else if (!(xalT12SymlitName(alHead(xs)) == nil)) {
		return alAnd(
			(inArg == nil),
			func() any {
				return xalOrMemberListEffP(alTail(xs), tmap, epset, true, inArg)
			},
		)
	} else if alTruthy(xalTypeExprPWithEff(alHead(xs), tmap, epset, nil, true)) {
		return xalOrMemberListEffP(alTail(xs), tmap, epset, true, inArg)
	} else {
		return nil
	}
}

// Converts a header's ordered parameter list into a `tmap` entry (`0` for arity-0, else `'type`/`'eff` kind list).
// local
func xalTmapEntryFromParamsLoop(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xalTmapEntryFromParamsLoop(
			alTail(ps),
			alCons(func() any { if alTruthy(xalEffVarSymP(alHead(ps))) { return alSym("eff") }; return alSym("type") }(), acc),
		)
	}
}

// Encodes a type declaration's header parameter list as `0` or an ordered `'type`/`'eff` kind list.
// local
func xalTmapEntryFromParams(allParams any) any {
	if (allParams == nil) {
		return 0
	} else {
		return xalTmapEntryFromParamsLoop(allParams, nil)
	}
}

// Tests whether a `tmap` entry denotes an arity-0 type or bound type parameter.
// local
func xalTmapEntryIsZeroP(ent any) any {
	return (numberp(ent) && (ent == 0))
}

// Returns the total parameter arity of a `tmap` entry (`0` for arity-0, list length for generic, `-1` if absent).
// local
func xalTmapEntryArity(ent any) any {
	if numberp(ent) {
		return ent
	} else if pairp(ent) {
		return xalProperListLen(ent)
	} else {
		return -1
	}
}

// Validates positional type and effect arguments against a generic declaration's `'type`/`'eff` kind list.
// local
func xalCheckTypeAppArgsEffP(args any, kinds any, tmap any, epset any) any {
	if ((args == nil) && (kinds == nil)) {
		return true
	} else if ((args == nil) || (kinds == nil) || (!pairp(args)) || (!pairp(kinds))) {
		return nil
	} else if alEq(alHead(kinds), alSym("eff")) {
		if alTruthy(xalFnEffSpecValidP(alHead(args), epset)) {
			return xalCheckTypeAppArgsEffP(alTail(args), alTail(kinds), tmap, epset)
		} else {
			return nil
		}
	} else if alTruthy(xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true)) {
		return xalCheckTypeAppArgsEffP(alTail(args), alTail(kinds), tmap, epset)
	} else {
		return nil
	}
}

// Filters only value-type arguments from a use-site argument list matching a declaration's ordered header params.
// local
func xalFilterTypeArgs(targs any, allParams any, acc any) any {
	if ((targs == nil) || (allParams == nil)) {
		return reverse(acc)
	} else if alTruthy(xalEffVarSymP(alHead(allParams))) {
		return xalFilterTypeArgs(alTail(targs), alTail(allParams), acc)
	} else {
		return xalFilterTypeArgs(alTail(targs), alTail(allParams), alCons(alHead(targs), acc))
	}
}

// Verifies that no effect-position argument in a generic type application contains a concrete impure capability.
// local
func xalEffArgsPureP(targs any, allParams any) any {
	if ((targs == nil) || (allParams == nil)) {
		return true
	} else if alTruthy(xalEffVarSymP(alHead(allParams))) {
		if alTruthy(xalEffHasConcreteCapP(alHead(targs))) {
			return nil
		} else {
			return xalEffArgsPureP(alTail(targs), alTail(allParams))
		}
	} else {
		return xalEffArgsPureP(alTail(targs), alTail(allParams))
	}
}

// Recognizes valid built-in, nullable, union, parameterized pid, length-indexed vec, tuple, future, effect-annotated fn, and user Alien type expressions.
func xalTypeExprPWithEff(expr any, tmap any, epset any, allowBang any, inArg any) any {
	if alTruthy(xalT14RefTypeP(expr)) {
		return xalTypeExprPWithEff(alHead(alTail(expr)), tmap, epset, nil, nil)
	} else if alTruthy(xalT18CtrTypeP(expr)) {
		return true
	} else if (expr == nil) {
		return (inArg == nil)
	} else if symbolp(expr) {
		if (alEq(expr, true) || alEq(expr, alSym("_"))) {
			return (inArg == nil)
		} else if alTruthy(xalSymBangP(expr)) {
			return alAnd(allowBang, func() any { return xalKnownTypeSymP(expr) })
		} else {
			return alOr(
				xalKnownTypeSymP(expr),
				func() any {
					return alAnd(
						(!(tmap == nil)),
						func() any {
							return alAnd(alHas(tmap, expr), func() any { return xalTmapEntryIsZeroP(alGet(tmap, expr)) })
						},
					)
				},
			)
		}
	} else if (pairp(expr) &&
		alTruthy(xalProperListP(expr)) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alTruthy(xalnTagP(expr, true))))) {
		hd := alHead(expr)
		args := alTail(expr)
		hasBang := xalSymBangP(hd)
		s := xalUnbangTypeStr(hd)
		n := xalProperListLen(args)
		if alEq(hd, alSym("quote")) {
			return ((inArg == nil) && (!(xalT12SymlitName(expr) == nil)))
		} else if alTruthy(hasBang) {
			return alAnd(
				allowBang,
				func() any {
					return func() any {
						if alEqual(s, "vec") {
							if (n == 1) {
								return xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true)
							} else if (n == 2) {
								return alAnd(
									xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true),
									func() any {
										return xalT12VlenSlotOkP(alHead(alTail(args)), tmap)
									},
								)
							} else {
								return nil
							}
						} else if alTruthy(xalPackedVecBaseP(s)) {
							return alAnd((n == 1), func() any { return xalT12VlenSlotOkP(alHead(args), tmap) })
						} else if alEqual(s, "map") {
							return alAnd((n == 2), func() any { return xalTypeExprListEffP(args, tmap, epset, nil) })
						} else {
							return nil
						}
					}()
				},
			)
		} else if alEqual(s, "vec") {
			if (n == 1) {
				return xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true)
			} else if (n == 2) {
				return alAnd(
					xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true),
					func() any {
						return xalT12VlenSlotOkP(alHead(alTail(args)), tmap)
					},
				)
			} else {
				return nil
			}
		} else if alTruthy(xalPackedVecBaseP(s)) {
			return alAnd((n == 1), func() any { return xalT12VlenSlotOkP(alHead(args), tmap) })
		} else if (alEqual(s, "list") ||
			alEqual(s, "pvec") ||
			alEqual(s, "?") ||
			alEqual(s, "future") ||
			alEqual(s, "pid")) {
			return alAnd((n == 1), func() any { return xalTypeExprPWithEff(alHead(args), tmap, epset, nil, true) })
		} else if alEqual(s, "or") {
			return alAnd((n >= 2), func() any { return xalOrMemberListEffP(args, tmap, epset, nil, inArg) })
		} else if (alEqual(s, "map") || alEqual(s, "pair")) {
			return alAnd((n == 2), func() any { return xalTypeExprListEffP(args, tmap, epset, nil) })
		} else if alEqual(s, "tuple") {
			return alAnd((n >= 1), func() any { return xalTypeExprListEffP(args, tmap, epset, nil) })
		} else if alEqual(s, "values") {
			return alAnd(
				(inArg == nil),
				func() any {
					return alAnd((n >= 1), func() any { return xalTypeExprListEffP(args, tmap, epset, nil) })
				},
			)
		} else if alEqual(s, "struct") {
			return alAnd(
				(n == 1),
				func() any {
					return alAnd(
						symbolp(alHead(args)),
						func() any {
							return alAnd(
								(!(alHead(args) == nil)),
								func() any {
									return alAnd(
										(!(alEq(alHead(args), true))),
										func() any {
											return alAnd(
												(!alTruthy(xalKnownTypeSymP(alHead(args)))),
												func() any {
													return alAnd(
														(!(tmap == nil)),
														func() any {
															return alAnd(
																alHas(tmap, alHead(args)),
																func() any {
																	return xalTmapEntryIsZeroP(alGet(tmap, alHead(args)))
																},
															)
														},
													)
												},
											)
										},
									)
								},
							)
						},
					)
				},
			)
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			return alAnd(
				((n == 2) || (n == 3)),
				func() any {
					return alAnd(
						xalProperListP(alHead(args)),
						func() any {
							return alAnd(
								xalTypeExprListEffP(alHead(args), tmap, epset, nil),
								func() any {
									return alAnd(
										xalTypeExprPWithEff(alHead(alTail(args)), tmap, epset, nil, true),
										func() any {
											return alOr((n == 2), func() any { return xalFnEffSpecValidP(nth(2, args), epset) })
										},
									)
								},
							)
						},
					)
				},
			)
		} else {
			ent := func() any { if (tmap == nil) { return nil }; return alGet(tmap, hd) }()
			return alAnd(
				pairp(ent),
				func() any {
					return alAnd(
						(n == xalProperListLen(ent)),
						func() any {
							return xalCheckTypeAppArgsEffP(args, ent, tmap, epset)
						},
					)
				},
			)
		}
	} else {
		return nil
	}
}

// Validates that a `&rest` parameter's expanded type annotation is `list` or `(list T)` with a valid non-unique element type.
func xalRestListTypeP(ty any, tmap any, epset any) any {
	if (symbolp(ty) && (!(ty == nil)) && (!(alEq(ty, true))) && (!alTruthy(xalSymBangP(ty)))) {
		return alEqual(stringDowncase(alStr(ty)), "list")
	} else if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		(xalProperListLen(ty) == 2) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!alTruthy(xalSymBangP(alHead(ty)))) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "list")) {
		return xalTypeExprPWithEff(alHead(alTail(ty)), tmap, epset, nil, true)
	} else {
		return nil
	}
}

// Recognizes valid Alien type expressions without declared effect variables in scope.
func xalTypeExprPWith(expr any, tmap any, allowBang any, inArg any) any {
	return xalTypeExprPWithEff(expr, tmap, nil, allowBang, inArg)
}

// Recognizes valid top-level Alien type expressions (allowing top-level `!` uniqueness annotations).
func xalTypeExprP(expr any, tmap any) any {
	return xalTypeExprPWith(expr, tmap, true, nil)
}

// Alias delegating type-expression recognition during signature parsing.
func xalTypeExprHeadP(expr any, tmap any) any {
	return xalTypeExprP(expr, tmap)
}

// Tail-recursive worklist mirror of the compiler's xa-ret-mentions-result-loop: does an unquoted `result` occur
// anywhere in a return-refinement candidate, call heads included (V-03: the compiler splits on any mention)?
func xalRetMentionsResultLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			if alEqual(stringDowncase(alStr(expr)), "result") {
				return true
			} else {
				return xalRetMentionsResultLoop(rem)
			}
		} else if pairp(expr) {
			hd := alHead(expr)
			if (symbolp(hd) &&
				(alEqual(stringDowncase(alStr(hd)), "quote") || alEqual(alStr(hd), "__xa_vec_lit"))) {
				return xalRetMentionsResultLoop(rem)
			} else {
				return xalRetMentionsResultLoop(alCons(hd, alCons(alTail(expr), rem)))
			}
		} else {
			return xalRetMentionsResultLoop(rem)
		}
	}
}

// Detects whether a candidate return refinement mentions `result` (skipping quoted datums).
func xalRetMentionsResultP(expr any) any {
	return xalRetMentionsResultLoop([]any{expr})
}

// Checks whether a 2-element return spec's second item starts with a known refinement predicate head.
func xalRetPredHeadP(p0 any) any {
	return alAnd(
		pairp(p0),
		func() any {
			return alAnd(
				symbolp(alHead(p0)),
				func() any {
					return func() any {
						s := stringDowncase(alStr(alHead(p0)))
						return (alEqual(s, "=") ||
							alEqual(s, "<") ||
							alEqual(s, ">") ||
							alEqual(s, "<=") ||
							alEqual(s, ">=") ||
							alEqual(s, "fx=") ||
							alEqual(s, "fx<") ||
							alEqual(s, "fx>") ||
							alEqual(s, "fx<=") ||
							alEqual(s, "fx>=") ||
							alEqual(s, "f64=") ||
							alEqual(s, "f64<") ||
							alEqual(s, "f64>") ||
							alEqual(s, "f64<=") ||
							alEqual(s, "f64>=") ||
							alEqual(s, "and") ||
							alEqual(s, "or") ||
							alEqual(s, "not") ||
							alEqual(s, "eq") ||
							alEqual(s, "equal") ||
							alEqual(s, "null") ||
							alEqual(s, "pairp") ||
							alEqual(s, "vecp") ||
							alEqual(s, "pvecp") ||
							alEqual(s, "mapp") ||
							alEqual(s, "pidp") ||
							alEqual(s, "numberp") ||
							alEqual(s, "stringp") ||
							alEqual(s, "symbolp"))
					}()
				},
			)
		},
	)
}

// Checks whether a list of type-parameter symbols contains a given lowercased name (e.g. `"result"`).
func xalTparamsHasNameP(tps any, name any) any {
	if (tps == nil) {
		return nil
	} else if alEqual(stringDowncase(alStr(alHead(tps))), name) {
		return true
	} else {
		return xalTparamsHasNameP(alTail(tps), name)
	}
}

// Splits a return type `(ty pred)` into base type and postcondition exactly like the compiler's return splitter
// (xa-split-ret-refinement-tp), so a refinement the compiler checks at runtime is never read as a type (V-03).
func xalSplitRetRefinementIn(rawret any, tmap any, epset any, resIsTp any) any {
	if (pairp(rawret) && (xalProperListLen(rawret) == 2)) {
		t0 := alHead(rawret)
		p0 := nth(1, rawret)
		mres := alAnd((!alTruthy(resIsTp)), func() any { return xalRetMentionsResultP(p0) })
		if (!pairp(p0)) {
			return alCons(rawret, nil)
		} else if (!symbolp(t0)) {
			return alCons(t0, p0)
		} else {
			ts := stringDowncase(alStr(t0))
			ent := func() any { if ((tmap == nil) || (!(alHas(tmap, t0)))) { return nil }; return alGet(tmap, t0) }()
			nt := xalTmapEntryArity(ent)
			if (alEqual(ts, "values") ||
				alEqual(ts, "fn") ||
				alEqual(ts, "function") ||
				alEqual(ts, "struct") ||
				alEqual(ts, "?") ||
				alEqual(ts, "tuple") ||
				alEqual(ts, "or")) {
				return alCons(rawret, nil)
			} else if (nt > 0) {
				if ((nt == 1) &&
					(!alTruthy(mres)) &&
					pairp(ent) &&
					alTruthy(func() any { if alEq(alHead(ent), alSym("eff")) { return xalFnEffSpecValidP(p0, epset) }; return xalTypeExprPWithEff(p0, tmap, epset, nil, true) }())) {
					return alCons(rawret, nil)
				} else if alTruthy(mres) {
					return alCons(t0, p0)
				} else {
					return alCons(rawret, nil)
				}
			} else if (alEqual(ts, "list") ||
				alEqual(ts, "vec") ||
				alEqual(ts, "pvec") ||
				alEqual(ts, "!vec") ||
				alEqual(ts, "future") ||
				alEqual(ts, "pid")) {
				if ((!alTruthy(mres)) &&
					symbolp(alHead(p0)) &&
					alEqual(stringDowncase(alStr(alHead(p0))), "or") &&
					alTruthy(xalTypeExprPWithEff(p0, tmap, epset, nil, true))) {
					return alCons(rawret, nil)
				} else if (alTruthy(mres) || alTruthy(xalRetPredHeadP(p0))) {
					return alCons(t0, p0)
				} else {
					return alCons(rawret, nil)
				}
			} else if alTruthy(xalPackedVecBaseP(xalUnbangTypeStr(t0))) {
				if (alTruthy(mres) || alTruthy(xalRetPredHeadP(p0))) {
					return alCons(t0, p0)
				} else {
					return alCons(rawret, nil)
				}
			} else {
				return alCons(t0, p0)
			}
		}
	} else {
		return alCons(rawret, nil)
	}
}

// Splits a return type `(ty pred)` when `result` is not shadowed by a generic type parameter.
func xalSplitRetRefinementWith(rawret any, tmap any) any {
	return xalSplitRetRefinementIn(rawret, tmap, nil, nil)
}

// Strips leading `(requires ...)`, `(ensures ...)`, and `(decreases ...)` clauses from a function body.
func xalSplitContractsLoop(forms any, reqsRev any, ensRev any, decsRev any) any {
	if (pairp(forms) && pairp(alTail(forms)) && pairp(alHead(forms)) && symbolp(alHead(alHead(forms)))) {
		hd := stringDowncase(alStr(alHead(alHead(forms))))
		tail := alTail(alHead(forms))
		if (alEqual(hd, "requires") && alTruthy(xalProperListP(tail))) {
			return xalSplitContractsLoop(alTail(forms), xalRevAppend(tail, reqsRev), ensRev, decsRev)
		} else if (alEqual(hd, "ensures") && alTruthy(xalProperListP(tail))) {
			return xalSplitContractsLoop(alTail(forms), reqsRev, xalRevAppend(tail, ensRev), decsRev)
		} else if (alEqual(hd, "decreases") && alTruthy(xalProperListP(tail))) {
			return xalSplitContractsLoop(alTail(forms), reqsRev, ensRev, xalRevAppend(tail, decsRev))
		} else {
			return []any{reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms}
		}
	} else {
		return []any{reverse(reqsRev), reverse(ensRev), reverse(decsRev), forms}
	}
}

// Recognizes reserved type/declaration names forbidden as generic type parameters or type alias names.
func xalReservedTypeNameP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := xalUnbangTypeStr(sym)
		return alOr(
			xalKnownTypeSymP(sym),
			func() any {
				return (alEqual(s, "?") ||
					alEqual(s, "tuple") ||
					alEqual(s, "future") ||
					alEqual(s, "or") ||
					alEqual(s, "&rest") ||
					alEqual(s, "values") ||
					alEqual(s, "struct") ||
					alEqual(s, "data") ||
					alEqual(s, "type") ||
					alEqual(s, "module") ||
					alEqual(s, "import"))
			},
		)
	}
}

// Reserved names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not among
// them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
// shadows the builtin cleanly, exactly as the compiler, `alien-eval`, `alien-verify` and
// `lib/semver.aln` expect. Generic type PARAMETER positions keep using `xal-reserved-type-name-p`
// and so keep rejecting both names outright.
func xalDeclReservedTypeNameP(sym any) any {
	return alAnd(
		xalReservedTypeNameP(sym),
		func() any {
			return func() any {
				s := xalUnbangTypeStr(sym)
				return (!(alEqual(s, "num") || alEqual(s, "number")))
			}()
		},
	)
}

// Validates a generic type parameter symbol, rejecting constants, wildcards, capabilities, slashes, and builtin types.
func xalTparamSymValidP(tp any) any {
	return alAnd(
		symbolp(tp),
		func() any {
			return alAnd(
				(!(tp == nil)),
				func() any {
					return alAnd(
						(!(alEq(tp, true))),
						func() any {
							return alAnd(
								(!(alEq(tp, alSym("_")))),
								func() any {
									return func() any {
										s := stringDowncase(alStr(tp))
										return ((alLen(s) > 0) &&
											(!(alAt(s, 0) == 33)) &&
											(xalLastSlashLoop(s, 0, -1) < 0) &&
											(!alTruthy(xalReservedTypeNameP(tp))))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Validates a list of generic type parameters, returning `(t . tps)` or `(nil . "Type error: ...")`.
func xalParseTparamsChecked(tps any, nstr any, seen any, acc any) any {
	if (tps == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(tps)) {
		return alCons(nil, alCat("Type error: malformed type parameter list in ", nstr))
	} else {
		tp := alHead(tps)
		if (!alTruthy(xalTparamSymValidP(tp))) {
			return alCons(nil, alCat("Type error: invalid type parameter ", alStr(tp), " in ", nstr))
		} else {
			low := stringDowncase(alStr(tp))
			if alHas(seen, low) {
				return alCons(nil, alCat("Type error: duplicate type parameter ", low, " in ", nstr))
			} else {
				return xalParseTparamsChecked(alTail(tps), nstr, alPut(seen, low, true), alCons(tp, acc))
			}
		}
	}
}

// Validates a generic function header parameter list, partitioning value type params from `!e` effect params.
func xalParseDefunTparamsChecked(tps any, nstr any, seenTp any, seenEp any, tacc any, eacc any) any {
	if (tps == nil) {
		return alCons(true, alCons(reverse(tacc), reverse(eacc)))
	} else if (!pairp(tps)) {
		return alCons(nil, alCat("Type error: malformed type parameter list in ", nstr))
	} else {
		tp := alHead(tps)
		if alTruthy(xalTparamSymValidP(tp)) {
			low := stringDowncase(alStr(tp))
			if alHas(seenTp, low) {
				return alCons(nil, alCat("Type error: duplicate type parameter ", low, " in ", nstr))
			} else {
				return xalParseDefunTparamsChecked(
					alTail(tps),
					nstr,
					alPut(seenTp, low, true),
					seenEp,
					alCons(tp, tacc),
					eacc,
				)
			}
		} else if alTruthy(xalEffVarSymP(tp)) {
			low := stringDowncase(alStr(tp))
			if alHas(seenEp, low) {
				return alCons(nil, alCat("Type error: duplicate effect parameter ", low, " in ", nstr))
			} else {
				return xalParseDefunTparamsChecked(
					alTail(tps),
					nstr,
					seenTp,
					alPut(seenEp, low, true),
					tacc,
					alCons(tp, eacc),
				)
			}
		} else {
			return alCons(nil, alCat("Type error: invalid type parameter ", alStr(tp), " in ", nstr))
		}
	}
}

// Parses a plain `name` or generic `(name a !e ...)` function header into `(t . (vec name tparams eparams))` or `(nil . "Type error: ...")`.
func xalParseDefunHeaderChecked(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
		return alCons(true, []any{hdr, nil, nil})
	} else if pairp(hdr) {
		if (!alTruthy(xalProperListP(hdr))) {
			return alCons(nil, alCat("Type error: malformed function header ", formatSexp(hdr)))
		} else {
			fn := alHead(hdr)
			if ((!symbolp(fn)) || (fn == nil) || alEq(fn, true)) {
				return alCons(nil, alCat("Type error: invalid function name in header ", formatSexp(hdr)))
			} else if (alTail(hdr) == nil) {
				return alCons(nil, alCat("Type error: generic function ", alStr(fn), " expects at least 1 type parameter"))
			} else {
				return xalLetOk(
					(te(xalParseDefunTparamsChecked(alTail(hdr), alStr(fn), map[any]any{}, map[any]any{}, nil, nil)))(),
					alCons(true, []any{fn, alHead(te), alTail(te)}),
				)
			}
		}
	} else {
		return alCons(nil, alCat("Type error: invalid function name ", formatSexp(hdr)))
	}
}

// Parses a plain `Alias` or generic `(Alias tp1 !e ...)` type alias header, returning `(t . (vec name all-params tparams eparams))`.
func xalParseTypeAliasHeaderChecked(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true))) && (!(alEq(hdr, alSym("_"))))) {
		s := stringDowncase(alStr(hdr))
		if ((alLen(s) == 0) || (alAt(s, 0) == 33) || alTruthy(xalDeclReservedTypeNameP(hdr))) {
			return alCons(nil, alCat("Type error: invalid type alias name ", alStr(hdr)))
		} else {
			return alCons(true, []any{hdr, nil, nil, nil})
		}
	} else if pairp(hdr) {
		if (!alTruthy(xalProperListP(hdr))) {
			return alCons(nil, alCat("Type error: malformed type alias header ", formatSexp(hdr)))
		} else {
			nm := alHead(hdr)
			if ((!symbolp(nm)) ||
				(nm == nil) ||
				alEq(nm, true) ||
				alEq(nm, alSym("_")) ||
				alTruthy(func() any {
					s := stringDowncase(alStr(nm))
					return alOr(
						(alLen(s) == 0),
						func() any {
							return alOr((alAt(s, 0) == 33), func() any { return xalDeclReservedTypeNameP(nm) })
						},
					)
				}())) {
				return alCons(nil, alCat("Type error: invalid type alias name ", formatSexp(nm)))
			} else if (alTail(hdr) == nil) {
				return alCons(nil, alCat("Type error: generic type alias ", alStr(nm), " expects at least 1 type parameter"))
			} else {
				return xalLetOk(
					(te(xalParseDefunTparamsChecked(alTail(hdr), alStr(nm), map[any]any{}, map[any]any{}, nil, nil)))(),
					alCons(true, []any{nm, alTail(hdr), alHead(te), alTail(te)}),
				)
			}
		}
	} else {
		return alCons(nil, alCat("Type error: invalid type alias header ", formatSexp(hdr)))
	}
}

// Returns nil or (vec nm params body ptypes ret-ty has-t reqs ens decs cap-mode cap-err cap-spec tparams eparams has-rest rest-name rest-ty)
func xalParseDefunFormWith(f any, tmap any) any {
	if (pairp(f) &&
		(alTruthy(xalnTagP(f, alSym("defun"))) ||
			alTruthy(xalnTagP(f, alSym("defun-local"))) ||
			alTruthy(xalnTagP(f, alSym("def"))) ||
			alTruthy(xalnTagP(f, alSym("def-")))) &&
		(xalProperListLen(f) >= 4)) {
		return xalLetOkNil(
			hdr(xalParseDefunHeaderChecked(alHead(alTail(f))))(info(xalParseParamListWith(nth(2, f), true))),
			func() any {
				fnm := alAt(hdr, 0)
				tparams := alAt(hdr, 1)
				eparams := alAt(hdr, 2)
				epset := func() any { if (eparams == nil) { return nil }; return xalModStrListToMap(eparams, map[any]any{}) }()
				tmap2 := func() any {
					if (tparams == nil) {
						return tmap
					} else {
						return xalTmapWithTparams(
							func() any { if (tmap == nil) { return map[any]any{} }; return tmap }(),
							tparams,
						)
					}
				}()
				params := alAt(info, 0)
				ptypes := alAt(info, 1)
				hasPt := alAt(info, 2)
				preqs := alAt(info, 3)
				hasRest := alAt(info, 4)
				restName := alAt(info, 5)
				restTy := alAt(info, 6)
				after := alTail(alTail(alTail(f)))
				if (pairp(after) && alTruthy(xalArrowSymP(alHead(after)))) {
					if (xalProperListLen(after) >= 3) {
						rr := xalSplitRetRefinementIn(
							alHead(alTail(after)),
							tmap2,
							epset,
							xalTparamsHasNameP(tparams, "result"),
						)
						retTy := alHead(rr)
						retPred := alTail(rr)
						rest1 := alTail(alTail(after))
						hascap := alAnd(pairp(rest1), func() any { return xalCapFormP(alHead(rest1)) })
						if (alTruthy(hascap) && (alTail(rest1) == nil)) {
							return nil
						} else {
							cvec := func() any { if alTruthy(hascap) { return xalParseFnCapSpecWith(alHead(rest1), epset) }; return []any{alSym("pure"), nil, ""} }()
							bforms := func() any { if alTruthy(hascap) { return alTail(rest1) }; return rest1 }()
							cinfo := xalSplitContractsLoop(bforms, nil, nil, nil)
							reqs := xalAppendFast(preqs, alAt(cinfo, 0))
							ens := func() any { if (retPred == nil) { return alAt(cinfo, 1) }; return alCons(retPred, alAt(cinfo, 1)) }()
							return []any{
								fnm,
								params,
								alAt(cinfo, 3),
								ptypes,
								retTy,
								true,
								reqs,
								ens,
								alAt(cinfo, 2),
								alAt(cvec, 0),
								alAt(cvec, 1),
								alAt(cvec, 2),
								tparams,
								eparams,
								hasRest,
								restName,
								restTy,
							}
						}
					} else {
						return nil
					}
				} else {
					hascap := alAnd(pairp(after), func() any { return xalCapFormP(alHead(after)) })
					if (alTruthy(hascap) && (alTail(after) == nil)) {
						return nil
					} else {
						cvec := func() any { if alTruthy(hascap) { return xalParseFnCapSpecWith(alHead(after), epset) }; return []any{alSym("pure"), nil, ""} }()
						bforms := func() any { if alTruthy(hascap) { return alTail(after) }; return after }()
						cinfo := xalSplitContractsLoop(bforms, nil, nil, nil)
						reqs := xalAppendFast(preqs, alAt(cinfo, 0))
						return []any{
							fnm,
							params,
							alAt(cinfo, 3),
							ptypes,
							nil,
							hasPt,
							reqs,
							alAt(cinfo, 1),
							alAt(cinfo, 2),
							alAt(cvec, 0),
							alAt(cvec, 1),
							alAt(cvec, 2),
							tparams,
							eparams,
							hasRest,
							restName,
							restTy,
						}
					}
				}
			}(),
		)
	} else {
		return nil
	}
}

// Parses a def/defun form without a user-defined type map (builtin types only).
func xalParseDefunForm(f any) any {
	return xalParseDefunFormWith(f, nil)
}

// Ensures all generic type parameters on a struct/data declaration are valid and pairwise distinct.
func xalCheckTparamsLoop(tps any, seen any) any {
	if (tps == nil) {
		return true
	} else {
		tp := alHead(tps)
		if alTruthy(xalTparamSymValidP(tp)) {
			low := stringDowncase(alStr(tp))
			if (!(alHas(seen, low))) {
				return xalCheckTparamsLoop(alTail(tps), alPut(seen, low, true))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Validates a struct or data declaration name, rejecting nil, t, `_`, empty symbols, `!`-prefixed names, and reserved type names.
func xalTypeDeclNameValidP(nm any) any {
	return alAnd(
		symbolp(nm),
		func() any {
			return alAnd(
				(!(nm == nil)),
				func() any {
					return alAnd(
						(!(alEq(nm, true))),
						func() any {
							return alAnd(
								(!(alEq(nm, alSym("_")))),
								func() any {
									return func() any {
										s := stringDowncase(alStr(nm))
										return ((alLen(s) > 0) && (!(alAt(s, 0) == 33)) && (!alTruthy(xalDeclReservedTypeNameP(nm))))
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Parses a struct or data header (`Name` or `(Name T1 !e ...)`) into `(vec name all-params tparams eparams)` or nil.
func xalParseTypeHeader(hdr any) any {
	if alTruthy(xalTypeDeclNameValidP(hdr)) {
		return []any{hdr, nil, nil, nil}
	} else if (pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) >= 2) &&
		alTruthy(xalTypeDeclNameValidP(alHead(hdr)))) {
		te := xalParseDefunTparamsChecked(
			alTail(hdr),
			alStr(alHead(hdr)),
			map[any]any{},
			map[any]any{},
			nil,
			nil,
		)
		if alTruthy(alHead(te)) {
			return []any{alHead(hdr), alTail(hdr), alHead(alTail(te)), alTail(alTail(te))}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pre-scans top-level struct/data forms to map each user type name to its generic param-kind entry.
func xalCollectTypeNamesLoop(forms []any, tmap XalSymAnyUMap) XalSymAnyUMap {
	if (forms == nil) {
		return tmap
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			(alTruthy(xalnTagP(f, alSym("defstruct"))) ||
				alTruthy(xalnTagP(f, alSym("struct"))) ||
				alTruthy(xalnTagP(f, alSym("data")))) &&
			(xalProperListLen(f) >= 2)) {
			hdr := xalParseTypeHeader(alHead(alTail(f)))
			if (!(hdr == nil)) {
				return xalCollectTypeNamesLoop(
					alTail(forms),
					alPut(tmap, alAt(hdr, 0), xalTmapEntryFromParams(alAt(hdr, 1))),
				)
			} else {
				return xalCollectTypeNamesLoop(alTail(forms), tmap)
			}
		} else {
			return xalCollectTypeNamesLoop(alTail(forms), tmap)
		}
	}
}

// Normalizes both parenthesized `((x i64) (y i64))` and flat `(x i64) (y i64)` defstruct field lists.
func xalDefstructRawFieldsWith(r2 any, tmap any, tparams any) any {
	if (r2 == nil) {
		return nil
	} else if ((alTail(r2) == nil) && ((alHead(r2) == nil) || pairp(alHead(r2)))) {
		f0 := alHead(r2)
		if (f0 == nil) {
			return nil
		} else if (symbolp(alHead(f0)) &&
			pairp(alTail(f0)) &&
			(alTail(alTail(f0)) == nil) &&
			(alTruthy(xalKnownTypeSymP(alHead(alTail(f0)))) ||
				alTruthy(xalSymBangP(alHead(alTail(f0)))) ||
				alTruthy(xalReservedTypeNameP(alHead(alTail(f0)))) ||
				pairp(alHead(alTail(f0))) ||
				(symbolp(alHead(alTail(f0))) && (xalLastSlashLoop(alStr(alHead(alTail(f0))), 0, -1) >= 0)) ||
				((!(tparams == nil)) && (!(member(alHead(alTail(f0)), tparams) == nil))) ||
				((!(tmap == nil)) && alHas(tmap, alHead(alTail(f0)))))) {
			return []any{f0}
		} else {
			return f0
		}
	} else {
		return r2
	}
}

// Returns nil or (vec sname fields ftypes has-t tparams eparams all-params)
func xalParseDefstructFormWith(f any, tmap any) any {
	if (pairp(f) &&
		(alTruthy(xalnTagP(f, alSym("defstruct"))) || alTruthy(xalnTagP(f, alSym("struct")))) &&
		(xalProperListLen(f) >= 2)) {
		hdr := xalParseTypeHeader(alHead(alTail(f)))
		if (hdr == nil) {
			return nil
		} else {
			sn := alAt(hdr, 0)
			allParams := alAt(hdr, 1)
			tparams := alAt(hdr, 2)
			eparams := alAt(hdr, 3)
			r2 := alTail(alTail(f))
			raw := xalDefstructRawFieldsWith(r2, tmap, tparams)
			ntSr := xalT21aParseNtStruct(sn, raw, tparams, eparams, allParams)
			if (!(ntSr == nil)) {
				return ntSr
			} else {
				pres := xalParseParamList(raw)
				if ((alHead(pres) == nil) || (!(alAt(alTail(pres), 3) == nil))) {
					return nil
				} else {
					info := alTail(pres)
					hasT := alOr(alAt(info, 2), func() any { return (!(allParams == nil)) })
					return []any{sn, alAt(info, 0), alAt(info, 1), hasT, tparams, eparams, allParams}
				}
			}
		}
	} else {
		return nil
	}
}

// Parses a defstruct/struct declaration without an external user-type map.
func xalParseDefstructForm(f any) any {
	return xalParseDefstructFormWith(f, nil)
}

// Returns nil or (vec vname fields ftypes)
func xalParseDataVariant(v any) any {
	if (symbolp(v) && (!(alEq(v, true)))) {
		return []any{v, nil, nil}
	} else if (pairp(v) && alTruthy(xalProperListP(v)) && symbolp(alHead(v))) {
		pres := xalParseParamList(alTail(v))
		if ((alHead(pres) == nil) || (!(alAt(alTail(pres), 3) == nil))) {
			return nil
		} else {
			info := alTail(pres)
			return []any{alHead(v), alAt(info, 0), alAt(info, 1)}
		}
	} else {
		return nil
	}
}

// Parses all variant clauses of a `data` ADT declaration into variant descriptor vectors.
func xalParseDataVariantsLoop(vs any, acc any) any {
	if (vs == nil) {
		return alCons(true, reverse(acc))
	} else {
		vr := xalParseDataVariant(alHead(vs))
		if (vr == nil) {
			return alCons(nil, nil)
		} else {
			return xalParseDataVariantsLoop(alTail(vs), alCons(vr, acc))
		}
	}
}

// Returns nil or (vec tname variants tparams eparams all-params) where each variant is (vec vname fields ftypes)
func xalParseDataForm(f any) any {
	if (pairp(f) && alTruthy(xalnTagP(f, alSym("data"))) && (xalProperListLen(f) >= 2)) {
		hdr := xalParseTypeHeader(alHead(alTail(f)))
		if (hdr == nil) {
			return nil
		} else {
			return xalLetOkNil(
				(vres(xalParseDataVariantsLoop(alTail(alTail(f)), nil)))(),
				[]any{alAt(hdr, 0), vres, alAt(hdr, 2), alAt(hdr, 3), alAt(hdr, 1)},
			)
		}
	} else {
		return nil
	}
}

// Finds the index of the final `/` byte in a module-qualified identifier string.
func xalLastSlashLoop(s string, i int64, last int64) int64 {
	if (i >= alLen(s)) {
		return last
	} else {
		return xalLastSlashLoop(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Splits 'mod/name -> (cons "mod/" "name"), 'name -> (cons "" "name")
func xalModSplitPrefix(sym any) XalStrPair {
	s := alStr(sym)
	sl := xalLastSlashLoop(s, 0, -1)
	if (sl < 0) {
		return alCons("", s)
	} else {
		return alCons(alSub(s, 0, alWrap((sl + 1))), alSub(s, alWrap((sl + 1)), alLen(s)))
	}
}

// Interns a freshly sliced copy of a string as a permanent symbol safe across arena lifetimes.
func xalSymPerm(s string) AlSym {
	return alSym(alSub(s, 0, alLen(s)))
}

// Synthesizes the module-preserving constructor symbol `mod/make-Name` for a struct.
func xalStructOpSymMake(sn any) any {
	sp := xalModSplitPrefix(sn)
	return xalSymPerm(alCat(alHead(sp), "make-", alTail(sp)))
}

// Synthesizes the module-preserving predicate symbol `mod/Name-p` for a struct.
func xalStructOpSymPred(sn any) any {
	sp := xalModSplitPrefix(sn)
	return xalSymPerm(alCat(alHead(sp), alTail(sp), "-p"))
}

// Synthesizes the module-preserving field accessor symbol `mod/Name-field` for a struct.
func xalStructOpSymGet(sn any, fn any) any {
	sp := xalModSplitPrefix(sn)
	return xalSymPerm(alCat(alHead(sp), alTail(sp), "-", alStr(fn)))
}

// Synthesizes the module-preserving functional updater symbol `mod/Name-with-field` for a struct.
func xalStructOpSymSet(sn any, fn any) any {
	sp := xalModSplitPrefix(sn)
	return xalSymPerm(alCat(alHead(sp), alTail(sp), "-with-", alStr(fn)))
}

// Registers all generated field getter and `-with-` setter symbols of a struct as allowed pure ops.
func xalAllowStructFields(sn any, fields any, allowed any) any {
	if (fields == nil) {
		return allowed
	} else {
		fn := alHead(fields)
		m1 := alPut(allowed, xalStructOpSymGet(sn, fn), true)
		m2 := alPut(m1, xalStructOpSymSet(sn, fn), true)
		return xalAllowStructFields(sn, alTail(fields), m2)
	}
}

// Registers all constructor symbols of a `data` declaration as allowed pure ops.
func xalAllowDataVariants(vs any, allowed any) any {
	if (vs == nil) {
		return allowed
	} else {
		return xalAllowDataVariants(alTail(vs), alPut(allowed, alAt(alHead(vs), 0), true))
	}
}

// Partitions top-level declarations into pure callable symbols (functions/structs/variants) and effectful fns.
func xalCollectAllowedOpsLoop(forms any, tmap any, allowed any, effects any, parsed any) any {
	if (forms == nil) {
		return []any{allowed, effects, reverse(parsed)}
	} else {
		f := alHead(forms)
		drec := xalParseDefunFormWith(f, tmap)
		srec := func() any { if (drec == nil) { return xalParseDefstructFormWith(f, tmap) }; return nil }()
		darec := func() any { if ((drec == nil) && (srec == nil)) { return xalParseDataForm(f) }; return nil }()
		if (!(drec == nil)) {
			pitem := []any{alSym("defun"), f, drec}
			if alEq(alAt(drec, 9), alSym("effect")) {
				return xalCollectAllowedOpsLoop(
					alTail(forms),
					tmap,
					allowed,
					alPut(effects, alAt(drec, 0), alAt(drec, 11)),
					alCons(pitem, parsed),
				)
			} else {
				return xalCollectAllowedOpsLoop(
					alTail(forms),
					tmap,
					alPut(allowed, alAt(drec, 0), true),
					effects,
					alCons(pitem, parsed),
				)
			}
		} else if (!(srec == nil)) {
			sn := alAt(srec, 0)
			m1 := alPut(allowed, xalStructOpSymMake(sn), true)
			m2 := alPut(m1, xalStructOpSymPred(sn), true)
			m3 := xalAllowStructFields(sn, alAt(srec, 1), m2)
			return xalCollectAllowedOpsLoop(
				alTail(forms),
				tmap,
				m3,
				effects,
				alCons([]any{alSym("struct"), f, srec}, parsed),
			)
		} else if (!(darec == nil)) {
			return xalCollectAllowedOpsLoop(
				alTail(forms),
				tmap,
				xalAllowDataVariants(alAt(darec, 1), allowed),
				effects,
				alCons([]any{alSym("data"), f, darec}, parsed),
			)
		} else if (pairp(f) &&
			alTruthy(xalnTagP(f, alSym("extern-c"))) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xalCollectAllowedOpsLoop(
				alTail(forms),
				tmap,
				allowed,
				alPut(effects, alHead(alTail(f)), "!ffi"),
				alCons([]any{alSym("other"), f, nil}, parsed),
			)
		} else {
			return xalCollectAllowedOpsLoop(
				alTail(forms),
				tmap,
				allowed,
				effects,
				alCons([]any{alSym("other"), f, nil}, parsed),
			)
		}
	}
}

// Populate the ADT variant-constructor map from already-parsed `'data` entries so purity checks recognize constructors without re-parsing.
func xalCollectVmapFromParsed(parsed []any, acc XalSymAnyUMap) XalSymAnyUMap {
	if (parsed == nil) {
		return acc
	} else {
		it := alHead(parsed)
		if alEq(alAt(it, 0), alSym("data")) {
			darec := alAt(it, 2)
			return xalCollectVmapFromParsed(
				alTail(parsed),
				xalRegVariantsLoop(alAt(darec, 0), alAt(darec, 1), alAt(darec, 2), acc),
			)
		} else {
			return xalCollectVmapFromParsed(alTail(parsed), acc)
		}
	}
}

// Extends a type-arity map with generic type parameter symbols bound at arity 0.
func xalTmapWithTparams(tmap any, tps any) any {
	if (tps == nil) {
		return tmap
	} else {
		return xalTmapWithTparams(alPut(tmap, alHead(tps), 0), alTail(tps))
	}
}

// Validates a list of optional type expressions under declared effect vars with explicit `!` and `in-arg` control.
func xalCheckOptTypesValidEffP(tys any, tmap any, epset any, allowBang any, inArg any) any {
	if (tys == nil) {
		return true
	} else if ((alHead(tys) == nil) ||
		alTruthy(xalTypeExprPWithEff(alHead(tys), tmap, epset, allowBang, inArg))) {
		return xalCheckOptTypesValidEffP(alTail(tys), tmap, epset, allowBang, inArg)
	} else {
		return nil
	}
}

// Validates a list of optional type expressions with explicit control over top-level `!` uniqueness annotations.
func xalCheckOptTypesValidWithP(tys any, tmap any, allowBang any) any {
	return xalCheckOptTypesValidEffP(tys, tmap, nil, allowBang, nil)
}

// Validates a list of optional type expressions (nil entries are untyped and accepted; top-level `!` allowed).
func xalCheckOptTypesValidP(tys any, tmap any) any {
	return xalCheckOptTypesValidWithP(tys, tmap, true)
}

// Validates all field type annotations across every variant of a parsed data declaration under declared effect vars (rejecting `!` fields).
func xalCheckVariantsTypesValidEffP(vs any, tmap any, epset any) any {
	if (vs == nil) {
		return true
	} else if alTruthy(xalCheckOptTypesValidEffP(alAt(alHead(vs), 2), tmap, epset, nil, nil)) {
		return xalCheckVariantsTypesValidEffP(alTail(vs), tmap, epset)
	} else {
		return nil
	}
}

// Validates all field type annotations across every variant of a parsed data declaration (rejecting `!` fields).
func xalCheckVariantsTypesValidP(vs any, tmap any) any {
	return xalCheckVariantsTypesValidEffP(vs, tmap, nil)
}

// Collects all type parameters declared by generic structs and data types into tmap for defun signature validation.
func xalCollectAllTparamsTmap(parsed any, tmap any) any {
	if (parsed == nil) {
		return tmap
	} else {
		it := alHead(parsed)
		tag := alAt(it, 0)
		if alEq(tag, alSym("struct")) {
			return xalCollectAllTparamsTmap(alTail(parsed), xalTmapWithTparams(tmap, alAt(alAt(it, 2), 4)))
		} else if alEq(tag, alSym("data")) {
			return xalCollectAllTparamsTmap(alTail(parsed), xalTmapWithTparams(tmap, alAt(alAt(it, 2), 2)))
		} else {
			return xalCollectAllTparamsTmap(alTail(parsed), tmap)
		}
	}
}

// Builds an identity substitution map `{tp -> tp, "!e" -> !e}` so active generic type and effect parameters shadow globals.
func xalTaIdSubst(tps any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		p := alHead(tps)
		if alTruthy(xalEffVarSymP(p)) {
			return xalTaIdSubst(alTail(tps), alPut(acc, stringDowncase(alStr(p)), p))
		} else {
			return xalTaIdSubst(alTail(tps), alPut(acc, p, p))
		}
	}
}

// Zips alias type and effect parameters with expanded argument values into a substitution map.
func xalTaBindSubst(tps any, args any, acc any) any {
	if ((tps == nil) || (args == nil)) {
		return acc
	} else {
		p := alHead(tps)
		if alTruthy(xalEffVarSymP(p)) {
			return xalTaBindSubst(alTail(tps), alTail(args), alPut(acc, stringDowncase(alStr(p)), alHead(args)))
		} else {
			return xalTaBindSubst(alTail(tps), alTail(args), alPut(acc, p, alHead(args)))
		}
	}
}

// Substitutes effect variables across elements of a parenthesized effect list, flattening nested lists and dropping pure identities.
// local
func xalTaSubstEffList(xs any, subst any, acc any) any {
	if (xs == nil) {
		if (acc == nil) {
			return nil
		} else {
			return reverse(acc)
		}
	} else {
		sv := xalTaSubstEff(alHead(xs), subst)
		if ((sv == nil) || (symbolp(sv) && alEqual(stringDowncase(alStr(sv)), "!pure"))) {
			return xalTaSubstEffList(alTail(xs), subst, acc)
		} else if (pairp(sv) && alTruthy(xalProperListP(sv))) {
			return xalTaSubstEffList(alTail(xs), subst, xalRevAppend(reverse(sv), acc))
		} else {
			return xalTaSubstEffList(alTail(xs), subst, alCons(sv, acc))
		}
	}
}

// Substitutes bound effect variables inside an effect specifier (`()`, `!pure`, `!cap`, `!e`, or `(!c1 !e ...)`).
// local
func xalTaSubstEff(eff any, subst any) any {
	if (eff == nil) {
		return nil
	} else if symbolp(eff) {
		low := stringDowncase(alStr(eff))
		if ((!(subst == nil)) && alHas(subst, low)) {
			return alGet(subst, low)
		} else {
			return eff
		}
	} else if (pairp(eff) && alTruthy(xalProperListP(eff))) {
		return xalTaSubstEffList(eff, subst, nil)
	} else {
		return eff
	}
}

// Charges the node count of a substituted type tree against the expansion budget, returning -1 on exhaustion.
func xalTaChargeSize(stk any, budget any) any {
	if (budget < 0) {
		return -1
	} else if (stk == nil) {
		return budget
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			return xalTaChargeSize(alCons(alHead(x), alCons(alTail(x), rem)), alWrap((budget - 1)))
		} else {
			return xalTaChargeSize(rem, alWrap((budget - 1)))
		}
	}
}

// Expands positional type and effect arguments according to a declaration's `'type`/`'eff` kind list under a shared budget.
// local
func xalTaExpandAppArgsBudget(args any, kinds any, taenv any, subst any, active any, depth any, budget any, acc any) any {
	if ((args == nil) || (kinds == nil)) {
		return alCons(true, alCons(reverse(acc), budget))
	} else if alEq(alHead(kinds), alSym("eff")) {
		raw := alHead(args)
		if (!alTruthy(xalFnEffSpecShapeP(raw))) {
			return alCons(nil, alCat("Type error: invalid effect argument ", formatSexp(raw)))
		} else {
			se := xalTaSubstEff(raw, subst)
			b2 := xalTaChargeSize([]any{se}, budget)
			if (b2 < 0) {
				return alCons(nil, "Type error: type alias expansion limit exceeded")
			} else {
				return xalTaExpandAppArgsBudget(
					alTail(args),
					alTail(kinds),
					taenv,
					subst,
					active,
					depth,
					b2,
					alCons(se, acc),
				)
			}
		}
	} else {
		return xalLetOk(
			(er(xalTaExpandTypeBudget(alHead(args), taenv, subst, active, depth, budget)))(),
			xalTaExpandAppArgsBudget(
				alTail(args),
				alTail(kinds),
				taenv,
				subst,
				active,
				depth,
				alTail(er),
				alCons(alHead(er), acc),
			),
		)
	}
}

// Expands type aliases across a list of type expressions while threading the remaining expansion budget.
func xalTaExpandTypeListBudget(xs any, amap any, subst any, active any, depth any, budget any, acc any) any {
	if (xs == nil) {
		return alCons(true, alCons(reverse(acc), budget))
	} else {
		return xalLetOk(
			(er(xalTaExpandTypeBudget(alHead(xs), amap, subst, active, depth, budget)))(),
			xalTaExpandTypeListBudget(
				alTail(xs),
				amap,
				subst,
				active,
				depth,
				alTail(er),
				alCons(alHead(er), acc),
			),
		)
	}
}

// Wraps a type in `(? ...)` while collapsing idempotent `(? (? T))` to `(? T)`.
func xalTaMakeOpt(inner any) any {
	if (pairp(inner) &&
		alTruthy(xalProperListP(inner)) &&
		symbolp(alHead(inner)) &&
		alEqual(stringDowncase(alStr(alHead(inner))), "?") &&
		(xalProperListLen(alTail(inner)) == 1)) {
		return inner
	} else {
		return []any{alSym("?"), inner}
	}
}

// Canonicalizes built-in primitive type synonym symbols (int/fixnum -> i64, string -> str, etc.) for union deduplication.
func xalCanonPrimSym(s any) any {
	low := stringDowncase(alStr(s))
	if (alEqual(low, "i64") || alEqual(low, "fixnum")) {
		return alSym("i64")
	} else if (alEqual(low, "int") || alEqual(low, "integer")) {
		return alSym("int")
	} else if (alEqual(low, "num") || alEqual(low, "number")) {
		return alSym("num")
	} else if (alEqual(low, "f64") || alEqual(low, "float")) {
		return alSym("f64")
	} else if (alEqual(low, "bool") || alEqual(low, "boolean")) {
		return alSym("bool")
	} else if (alEqual(low, "str") || alEqual(low, "string")) {
		return alSym("str")
	} else if (alEqual(low, "sym") || alEqual(low, "symbol")) {
		return alSym("sym")
	} else if (alEqual(low, "vec") || alEqual(low, "vector")) {
		return alSym("vec")
	} else if (alEqual(low, "fn") || alEqual(low, "function")) {
		return alSym("fn")
	} else if (alEqual(low, "any") || alEqual(low, "val")) {
		return alSym("any")
	} else if alEqual(low, "list") {
		return alSym("list")
	} else if alEqual(low, "pair") {
		return alSym("pair")
	} else if alEqual(low, "map") {
		return alSym("map")
	} else if alEqual(low, "pvec") {
		return alSym("pvec")
	} else if alEqual(low, "pid") {
		return alSym("pid")
	} else if alEqual(low, "tuple") {
		return alSym("tuple")
	} else if alEqual(low, "or") {
		return alSym("or")
	} else if alEqual(low, "?") {
		return alSym("?")
	} else if alEqual(low, "i64-vec") {
		return alSym("i64-vec")
	} else if alEqual(low, "f64-vec") {
		return alSym("f64-vec")
	} else if alEqual(low, "f32-vec") {
		return alSym("f32-vec")
	} else if alEqual(low, "i32-vec") {
		return alSym("i32-vec")
	} else if alEqual(low, "u8-vec") {
		return alSym("u8-vec")
	} else {
		return s
	}
}

// Recursively canonicalizes built-in primitive type synonyms across a list of type expressions.
func xalCanonPrimTypeList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalCanonPrimTypeList(alTail(xs), alCons(xalCanonPrimTypeExpr(alHead(xs)), acc))
	}
}

// Recursively canonicalizes primitive type synonyms inside a type expression for union member deduplication.
func xalCanonPrimTypeExpr(ty any) any {
	if ((ty == nil) || alEq(ty, true)) {
		return ty
	} else if symbolp(ty) {
		return xalCanonPrimSym(ty)
	} else if (pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		hd := alHead(ty)
		hs := stringDowncase(alStr(hd))
		n := xalProperListLen(ty)
		if alEqual(hs, "struct") {
			return ty
		} else if ((alEqual(hs, "fn") || alEqual(hs, "function")) &&
			((n == 3) || (n == 4)) &&
			alTruthy(xalProperListP(alHead(alTail(ty))))) {
			ps := xalCanonPrimTypeList(alHead(alTail(ty)), nil)
			rt := xalCanonPrimTypeExpr(nth(2, ty))
			if (n == 4) {
				return []any{alSym("fn"), ps, rt, nth(3, ty)}
			} else {
				return []any{alSym("fn"), ps, rt}
			}
		} else {
			return alCons(xalCanonPrimSym(hd), xalCanonPrimTypeList(alTail(ty), nil))
		}
	} else {
		return ty
	}
}

// Checks structural membership of a canonicalized type expression in a list.
func xalTypeMemberP(ty any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(ty, alHead(xs)) {
		return true
	} else {
		return xalTypeMemberP(ty, alTail(xs))
	}
}

// Detects top-level `!unique` type forms (bare `!vec` or compound `(!vec T)` / `(!map K V)`) forbidden in unions.
func xalTypeIsUniqueP(ty any) any {
	if symbolp(ty) {
		return alAnd(
			(!(ty == nil)),
			func() any {
				return alAnd((!(alEq(ty, true))), func() any { return xalSymBangP(ty) })
			},
		)
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return xalSymBangP(alHead(ty))
	} else {
		return nil
	}
}

// Flattens nested `(or ...)` and `(? T)`, rejects `!unique`/`t`/`_`/`(values ...)`, canonicalizes synonyms, and deduplicates members.
func xalTaFlattenOr(xs any, nonNilRev any, hasNil any) any {
	if (xs == nil) {
		return alCons(true, alCons(hasNil, reverse(nonNilRev)))
	} else {
		m := alHead(xs)
		if (m == nil) {
			return xalTaFlattenOr(alTail(xs), nonNilRev, true)
		} else if (alEq(m, true) || alEq(m, alSym("_"))) {
			return alCons(nil, alCat("Type error: invalid member ", alStr(m), " in union type or"))
		} else if alTruthy(xalTypeIsUniqueP(m)) {
			return alCons(nil, alCat("Type error: unique '!' type is not allowed inside (or ...) union: ", formatSexp(m)))
		} else if (pairp(m) &&
			alTruthy(xalProperListP(m)) &&
			symbolp(alHead(m)) &&
			(!(alHead(m) == nil)) &&
			(!alTruthy(xalSymBangP(alHead(m)))) &&
			alEqual(stringDowncase(alStr(alHead(m))), "values")) {
			return alCons(nil, "Type error: (values ...) is not allowed inside (or ...) union")
		} else if (pairp(m) &&
			alTruthy(xalProperListP(m)) &&
			symbolp(alHead(m)) &&
			(!(alHead(m) == nil)) &&
			(!alTruthy(xalSymBangP(alHead(m)))) &&
			alEqual(stringDowncase(alStr(alHead(m))), "or")) {
			return xalTaFlattenOr(xalAppendFast(alTail(m), alTail(xs)), nonNilRev, hasNil)
		} else if (pairp(m) &&
			alTruthy(xalProperListP(m)) &&
			(xalProperListLen(m) == 2) &&
			symbolp(alHead(m)) &&
			(!(alHead(m) == nil)) &&
			(!alTruthy(xalSymBangP(alHead(m)))) &&
			alEqual(stringDowncase(alStr(alHead(m))), "?")) {
			return xalTaFlattenOr(alCons(alHead(alTail(m)), alTail(xs)), nonNilRev, true)
		} else {
			cm := xalCanonPrimTypeExpr(m)
			if alTruthy(xalTypeMemberP(cm, nonNilRev)) {
				return xalTaFlattenOr(alTail(xs), nonNilRev, hasNil)
			} else {
				return xalTaFlattenOr(alTail(xs), alCons(cm, nonNilRev), hasNil)
			}
		}
	}
}

