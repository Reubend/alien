// [Alien pure view (go) | 116 fns, 0 structs | 13 effectful]
// effects: sys-exec=4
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
func alWrap(x int64) int64 { return (x << 3) >> 3 } // 61-bit fixnum wrap
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }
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

// Homogeneous container & callback type aliases shared across IR, AIR, and MIR verification.
type XaiStrList = []string

type XaiIntList = []int64

type XaiStrSet = map[string]bool

type XaiIntSet = map[int64]bool

type XaiStrIntMap = map[string]int64

type XaiBlkMetaMap = map[string]struct{ Head bool; Tail bool }

type XaiIntIntMap = map[int64]int64

type XaiIntListMap = map[int64]XaiIntList

type XaiJtblMap = map[string]XaiIntList

type XaiFpMap = map[int64]any

type XaiDomMap = map[int64]XaiIntSet

type XaiStrStrMap = map[string]string

type XaiStrPair = struct{ Head string; Tail string }

type XaiStrPairList = []XaiStrPair

type XaiIntPair = struct{ Head int64; Tail int64 }

type XaiIntPairList = []XaiIntPair

type XaiRslotsMap = any

type XaiRslotsOv = map[int64]any

type XaiBlkVec = []XaiIntPair

type XaiInstMap = map[int64][]any

type XaiInstVec = []any

type XaiAmirSt = []any

type XaiStateMap = map[int64]XaiAmirSt

type XaiCfgMap = map[string]any

type XaiSymCache = map[string]AlSym

type XaiP1State = []XaiStrSet

type XaiP1StateMap = map[int64]XaiP1State

type XaiRpoFrame = struct{ Head int64; Tail XaiIntList }

type XaiEdge = struct{ Head int64; Tail XaiAmirSt }

type XaiEdgeList = []XaiEdge

type XaiPred[A any] = func(A) bool

type XaiNegChecker = func(any) struct{ Head bool; Tail string }

type XaiNegCaseList = []struct{ Head string; Tail any }

// Inline operand extractors for short IR instruction lists (avoid out-of-line rt_b_nth calls on hot paths).
// macro
func xavI1(x any) any {
	return alQuasiquote(alList(alSym("car"), alList(alSym("cdr"), alUnquote(x))))
}

// Extract 3rd element (index 2) of a proper instruction list via inline car/cdr loads.
// macro
func xavI2(x any) any {
	return alQuasiquote(alList(alSym("car"), alList(alSym("cdr"), alList(alSym("cdr"), alUnquote(x)))))
}

// Extract 4th element (index 3) of a proper instruction list via inline car/cdr loads.
// macro
func xavI3(x any) any {
	return alQuasiquote(alList(alSym("car"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alUnquote(x))))))
}

// Extract 5th element (index 4) of a proper instruction list via inline car/cdr loads.
// macro
func xavI4(x any) any {
	return alQuasiquote(alList(alSym("car"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alUnquote(x)))))))
}

// Extract 6th element (index 5) of a proper instruction list via inline car/cdr loads.
// macro
func xavI5(x any) any {
	return alQuasiquote(alList(alSym("car"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alList(alSym("cdr"), alUnquote(x))))))))
}

// Inline single-bit register mask (1 << r) for hot MIR dataflow loops.
// macro
func xavBitm(r any) any {
	return alQuasiquote(alList(alSym("fxshl"), 1, alUnquote(r)))
}

// Inline bit-test predicate on an abstract-state flags word.
// macro
func xavFlagPm(flags any, bit any) any {
	return alQuasiquote(alList(alSym("not"), alList(alSym("fx="), alList(alSym("fxand"), alUnquote(flags), alUnquote(bit)), 0)))
}

// Hygienic multi-value error-chain binder.
// Each step is:
//   ((ok-var ... err-var) expr [custom-err-expr])
//   (let ((var expr) ...))
//   (guard pred-expr err-expr)
// macro
func xavBindOk(failFn any, steps any, body ...any) any {
	if (steps == nil) {
		if (body == nil) {
			return nil
		} else if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		st := alHead(steps)
		if alEq(alHead(st), alSym("let")) {
			return alQuasiquote(alList(alSym("let*"), alUnquote(alHead(alTail(st))), alList(alSym("xav-bind-ok"), alUnquote(failFn), alUnquote(alTail(steps)), alUnquoteSplice(body))))
		} else if alEq(alHead(st), alSym("guard")) {
			return alQuasiquote(alList(alSym("if"), alList(alSym("not"), alUnquote(alHead(alTail(st)))), alList(alUnquote(failFn), alUnquote(nth(2, st))), alList(alSym("xav-bind-ok"), alUnquote(failFn), alUnquote(alTail(steps)), alUnquoteSplice(body))))
		} else {
			vars := alHead(st)
			expr := alHead(alTail(st))
			okv := alHead(vars)
			errExpr := func() any { if pairp(alTail(alTail(st))) { return nth(2, st) }; return alHead(reverse(vars)) }()
			return alQuasiquote(alList(alSym("bind"), alUnquote(vars), alUnquote(expr), alList(alSym("if"), alList(alSym("null"), alUnquote(okv)), alList(alUnquote(failFn), alUnquote(errExpr)), alList(alSym("xav-bind-ok"), alUnquote(failFn), alUnquote(alTail(steps)), alUnquoteSplice(body)))))
		}
	}
}

// Prepend multiple (list ...) instruction specs onto acc in order.
// macro
func xavPushInsts(acc any, specs ...any) any {
	if (specs == nil) {
		return acc
	} else {
		return alQuasiquote(alList(alSym("cons"), alList(alSym("list"), alUnquoteSplice(alHead(specs))), alList(alSym("xav-push-insts"), alUnquote(acc), alUnquoteSplice(alTail(specs)))))
	}
}

// Negative fault-injection test builders (unframed / framed with canonical prologue & epilogue).
// macro
func xavNegCase(name any, noalloc any, insts ...any) any {
	return alQuasiquote(alList(alSym("cons"), alUnquote(name), alList(alSym("list"), alList(alSym("list"), alList(alSym("quote"), alSym("xa-ir-dump")), alUnquote(noalloc), nil, alList(alSym("list"), alUnquoteSplice(insts))))))
}

// Build a negative IR fault-injection test wrapped in canonical framed prologue/epilogue.
// macro
func xavNegFramed(name any, noalloc any, fnName any, nslots any, body ...any) any {
	return alQuasiquote(alList(alSym("xav-neg-case"), alUnquote(name), alUnquote(noalloc), alList(alSym("list"), 0, alUnquote(fnName)), alList(alSym("list"), 18, 5), alList(alSym("list"), 1, 5, 4), alList(alSym("list"), 20, alUnquote(nslots)), alList(alSym("list"), 18, 3), alList(alSym("list"), 18, 14), alList(alSym("list"), 18, 15), alUnquoteSplice(body), alList(alSym("list"), 2, 15, 5, -32), alList(alSym("list"), 2, 14, 5, -24), alList(alSym("list"), 2, 3, 5, -16), alList(alSym("list"), 1, 4, 5), alList(alSym("list"), 19, 5), alList(alSym("list"), 21)))
}

// Return a 3-value failure tuple for xav-bind-ok error-chaining.
func xavFail3(msg string) (bool, any, string) {
	return nil, nil, msg
}

// Write text to stdout without duplicating a trailing newline.
// !caps: !io
func xavWriteStdout(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, alWrap((n - 1))) == 10) {
		return print(alSub(s, 0, alWrap((n - 1))))
	} else {
		return print(s)
	}
}

// Write text to stderr (falling back to stdout when /dev/stderr is absent).
// !caps: (!io !fs-ro)
func xavWriteStderr(s string) any {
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
		return xavWriteStdout(s)
	}
}

// Print a formatted CLI error to stderr and return failure exit code 1.
// !caps: (!io !fs-ro)
func xavErr(msg string) int64 {
	xavWriteStderr(alCat("alien-ir-verify: error: ", msg, "\n"))
	return 1
}

// Tail-recursively prepend reversed list elements onto a tail without stack growth.
func xavRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xavRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Concatenate two lists in O(n) via tail-recursive reverse-append for large IR streams.
func xavAppendFast[A any](xs []A, ys []A) []A {
	return xavRevAppend(reverse(xs), ys)
}

// Return true if every element of a list satisfies an effect-polymorphic predicate.
// !caps: !e
func xavListAllP[A any](pred func(A) bool, xs []A) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xavListAllP(pred, alTail(xs))
	} else {
		return nil
	}
}

// Return true if any element of a list satisfies an effect-polymorphic predicate.
// !caps: !e
func xavListAnyP[A any](pred func(A) bool, xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xavListAnyP(pred, alTail(xs))
	}
}

// Left-fold a list using an effect-polymorphic accumulator step function.
// !caps: !e
func xavListFold[A any, B any](f func(B, A) B, acc B, xs []A) B {
	if (xs == nil) {
		return acc
	} else {
		return xavListFold(f, f(acc, alHead(xs)), alTail(xs))
	}
}

// Tail-recursive proper-list length counter returning -1 on improper/dotted lists (4x unrolled).
func xavListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if (!pairp(xs)) {
		return -1
	} else {
		t1 := alTail(xs)
		if (t1 == nil) {
			return alWrap((acc + 1))
		} else if (!pairp(t1)) {
			return -1
		} else {
			t2 := alTail(t1)
			if (t2 == nil) {
				return alWrap((acc + 2))
			} else if (!pairp(t2)) {
				return -1
			} else {
				t3 := alTail(t2)
				if (t3 == nil) {
					return alWrap((acc + 3))
				} else if (!pairp(t3)) {
					return -1
				} else {
					return xavListLenLoop(alTail(t3), alWrap((acc + 4)))
				}
			}
		}
	}
}

// Return proper list length or -1 for dotted lists during strict instruction arity checks.
// Unrolls lengths 0..6 inline to avoid recursive calls on 1..6-element IR instructions.
func xavListLen(xs any) int64 {
	if (xs == nil) {
		return 0
	} else if (!pairp(xs)) {
		return -1
	} else {
		t1 := alTail(xs)
		if (t1 == nil) {
			return 1
		} else if (!pairp(t1)) {
			return -1
		} else {
			t2 := alTail(t1)
			if (t2 == nil) {
				return 2
			} else if (!pairp(t2)) {
				return -1
			} else {
				t3 := alTail(t2)
				if (t3 == nil) {
					return 3
				} else if (!pairp(t3)) {
					return -1
				} else {
					t4 := alTail(t3)
					if (t4 == nil) {
						return 4
					} else if (!pairp(t4)) {
						return -1
					} else {
						t5 := alTail(t4)
						if (t5 == nil) {
							return 5
						} else if (!pairp(t5)) {
							return -1
						} else {
							t6 := alTail(t5)
							if (t6 == nil) {
								return 6
							} else if (!pairp(t6)) {
								return -1
							} else {
								return xavListLenLoop(t6, 6)
							}
						}
					}
				}
			}
		}
	}
}

// Compute clamped non-negative elapsed milliseconds since a sys-time-ns timestamp.
// !caps: !io
func xavMsSince(t0 any) int64 {
	dt := (sysTimeNs() - t0)
	if (dt < 0) {
		return 0
	} else {
		return alDiv(dt, 1000000)
	}
}

// Return true if a byte is ASCII space, tab, LF, or CR.
func xavIsWs(cc int64) bool {
	return ((cc == 32) || (cc == 9) || (cc == 10) || (cc == 13))
}

// Scan forward past leading ASCII whitespace and return the first non-whitespace index.
func xavTrimLeft(s string, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if alTruthy(xavIsWs(alAt(s, i))) {
		return xavTrimLeft(s, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Scan backward past trailing ASCII whitespace and return the trimmed end index.
func xavTrimRight(s string, end int64, lo int64) int64 {
	if (end <= lo) {
		return lo
	} else if alTruthy(xavIsWs(alAt(s, alWrap((end - 1))))) {
		return xavTrimRight(s, alWrap((end - 1)), lo)
	} else {
		return end
	}
}

// Strip leading and trailing ASCII whitespace from a string.
func xavTrim(s string) string {
	n := alLen(s)
	lo := xavTrimLeft(s, 0, n)
	hi := xavTrimRight(s, n, lo)
	if (lo >= hi) {
		return ""
	} else {
		return alSub(s, lo, hi)
	}
}

// Tail-recursively trim trailing CR/LF bytes from command output.
func xavRstripNlLoop(s string, end int64) string {
	if (end <= 0) {
		return ""
	} else {
		cc := alAt(s, alWrap((end - 1)))
		if ((cc == 10) || (cc == 13)) {
			return xavRstripNlLoop(s, alWrap((end - 1)))
		} else {
			return alSub(s, 0, end)
		}
	}
}

// Strip trailing CR/LF characters from a string.
func xavRstripNl(s string) string {
	return xavRstripNlLoop(s, alLen(s))
}

// Cap diagnostic stdout/stderr snippets to a maximum byte length.
func xavTrunc(s string, maxn int64) string {
	if (alLen(s) <= maxn) {
		return s
	} else {
		return alSub(s, 0, maxn)
	}
}

// Match a literal prefix without an interpreted per-byte loop.
func xavStrStartsWithP(s string, pfx string) bool {
	return stringEqAt(s, 0, pfx)
}

// Match a literal suffix, rejecting shorter strings before computing the offset.
func xavStrEndsWithP(s string, sfx string) bool {
	start := alWrap((alLen(s) - alLen(sfx)))
	return ((start >= 0) && alTruthy(stringEqAt(s, start, sfx)))
}

// Return true if haystack contains the literal substring.
func xavStrContainsP(hay string, needle string) bool {
	return (stringFind(hay, needle, 0) >= 0)
}

// Verify that every byte in a string slice is an ASCII decimal digit (0-9).
func xavAllDigitsP(s string, i int64, end int64) bool {
	if (i >= end) {
		return true
	} else {
		cc := alAt(s, i)
		if ((cc >= 48) && (cc <= 57)) {
			return xavAllDigitsP(s, alWrap((i + 1)), end)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return true if a byte is an ASCII hexadecimal digit.
func xavIsHexCharP(cc int64) bool {
	return (((cc >= 48) && (cc <= 57)) || ((cc >= 97) && (cc <= 102)) || ((cc >= 65) && (cc <= 70)))
}

// Tail-recursive hex-character check over a string range.
func xavAllHexLoop(s string, i int64, end int64) bool {
	if (i >= end) {
		return true
	} else if alTruthy(xavIsHexCharP(alAt(s, i))) {
		return xavAllHexLoop(s, alWrap((i + 1)), end)
	} else {
		return nil
	}
}

// Return true if a non-empty string consists solely of hexadecimal digits.
func xavAllHexP(s string) bool {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		return xavAllHexLoop(s, 0, n)
	}
}

// Decode a single ASCII hex digit byte to 0..15, or -1 if invalid.
func xavHexVal(cc int64) int64 {
	if ((cc >= 48) && (cc <= 57)) {
		return alWrap((cc - 48))
	} else if ((cc >= 97) && (cc <= 102)) {
		return alWrap((cc - 87))
	} else if ((cc >= 65) && (cc <= 70)) {
		return alWrap((cc - 55))
	} else {
		return -1
	}
}

// Accumulate an unsigned hexadecimal integer from ASCII bytes, returning nil on invalid bytes.
func xavParseHexLoop(s string, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		d := xavHexVal(alAt(s, i))
		if (d < 0) {
			return nil
		} else {
			return xavParseHexLoop(s, alWrap((i + 1)), n, ((acc * 16) + d))
		}
	}
}

// Parse an optional-0x hexadecimal string (used for objdump addresses and immediates).
func xavParseHex(s string) any {
	s1 := func() any { if alTruthy(xavStrStartsWithP(s, "0x")) { return alSub(s, 2, alLen(s)) }; return s }()
	n := alLen(s1)
	if (n == 0) {
		return nil
	} else {
		return xavParseHexLoop(s1, 0, n, 0)
	}
}

// Join a directory path and filename with a single slash separator.
func xavPathJoin(dir string, name string) string {
	n := alLen(dir)
	if (n == 0) {
		return name
	} else if (alAt(dir, alWrap((n - 1))) == 47) {
		return alCat(dir, name)
	} else {
		return alCat(dir, "/", name)
	}
}

// Return true if path exists and is a regular file (S_IFREG) under guarded sys-stat (failing closed on EACCES/ELOOP/FIFO).
// !caps: (!fs-ro !try)
func xavFileExistsP(path string) bool {
	sr := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768))
}

// Return true if path is an existing regular file (S_IFREG) with any execute bit set, failing closed on stat errors.
// !caps: (!fs-ro !try)
func xavExecutableP(path string) bool {
	sr := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	st := func() any { if (vecp(sr) && alEq(alAt(sr, 0), alSym("ok"))) { return alAt(sr, 1) }; return nil }()
	return ((!(st == nil)) && ((nth(2, st) & 61440) == 32768) && (!((nth(2, st) & 73) == 0)))
}

// Locate an optional host binary (objdump, as) in standard bin dirs, safe ~/.local/bin, or PATH.
// !caps: (!fs-ro !exec !try)
func xavResolveTool(name string) *string {
	if alTruthy(xavExecutableP(alCat("/usr/bin/", name))) {
		return alCat("/usr/bin/", name)
	} else if alTruthy(xavExecutableP(alCat("/bin/", name))) {
		return alCat("/bin/", name)
	} else if alTruthy(xavExecutableP(alCat("/usr/local/bin/", name))) {
		return alCat("/usr/local/bin/", name)
	} else {
		shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; case \"$1\" in ''|.|*/*|*..*) exit 1;; esac; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) p=\"$HOME/.local/bin/$1\"; if [ -f \"$p\" ] && [ -x \"$p\" ] && chk \"$HOME/.local/bin\" && chk \"$p\"; then printf '%s' \"$p\"; exit 0; fi ;; esac ;; esac; p=$(command -v \"$1\" 2>/dev/null); case \"$p\" in /*) printf '%s' \"$p\" ;; esac"
		ex := sysExec([]any{"/bin/sh", "-c", shCmd, "_", name}, "")
		found := func() any { if (nth(0, ex) == 0) { return xavTrim(nth(1, ex)) }; return "" }()
		if ((alLen(found) > 0) && alTruthy(xavExecutableP(found))) {
			return found
		} else {
			panic("non-exhaustive")
		}
	}
}

// Create a umask-077 private scratch directory for temporary IR, ELF, and GAS artifacts.
// !caps: !exec
func xavMktempDir() struct{ Head bool; Tail string } {
	ex := sysExec(
		[]any{
			"/bin/sh",
			"-c",
			"PATH=/usr/bin:/bin; umask 077; mktemp -d \"${TMPDIR:-/tmp}/xa_irv.XXXXXXXX\"",
		},
		"",
	)
	rc := nth(0, ex)
	td := xavRstripNl(nth(1, ex))
	if ((rc == 0) && (alLen(td) > 0) && (alAt(td, 0) == 47)) {
		return struct{ Head bool; Tail string }{Head: true, Tail: td}
	} else {
		return struct{ Head bool; Tail string }{Head: nil, Tail: "failed to create private temporary directory"}
	}
}

// Recursively delete an absolute scratch directory after verification completes.
// !caps: !exec
func xavRmRf(td *string) any {
	if ((!(td == nil)) && (alLen(td) > 0) && (alAt(td, 0) == 47)) {
		return sysExec([]any{"/bin/rm", "-rf", "--", td}, "")
	} else {
		return nil
	}
}

// Run a subprocess via sys-exec and flag signal crashes or non-zero exits with truncated diagnostics.
// !caps: !exec
func xavRunCmd(argv XaiStrList, label string) (bool, string) {
	res := sysExec(argv, "")
	rc := nth(0, res)
	out := nth(1, res)
	err := nth(2, res)
	if ((rc < 0) || (rc >= 128)) {
		return nil, alCat(label, " SIGNAL CRASH rc=", alStr(rc), " out=", xavTrunc(out, 180), " err=", xavTrunc(err, 180))
	} else if (!(rc == 0)) {
		return nil, alCat(label, " failed rc=", alStr(rc), " out=", xavTrunc(out, 180), " err=", xavTrunc(err, 180))
	} else {
		return true, out
	}
}

// Tail-recursively split a buffer on LF bytes using bytes-find-byte.
func xavSplitLinesLoop(s string, i int64, n int64, acc XaiStrList) XaiStrList {
	if (i >= n) {
		return reverse(acc)
	} else {
		nl := bytesFindByte(s, i, 10)
		if (nl < 0) {
			return reverse(alCons(alSub(s, i, n), acc))
		} else {
			return xavSplitLinesLoop(s, alWrap((nl + 1)), n, alCons(alSub(s, i, nl), acc))
		}
	}
}

// Split subprocess output into a list of newline-delimited lines.
func xavSplitLines(s string) XaiStrList {
	return xavSplitLinesLoop(s, 0, alLen(s), nil)
}

// Insert the entries of set `src` missing from set `dst` into `dst` (an unordered zero-allocation map-fold: the
// union does not depend on the visiting order, so no sorted key list is built).
// local
func xavMapUnionInto(src XaiStrSet, dst XaiStrSet) XaiStrSet {
	return alMapFold(func(acc XaiStrSet, k any, v any) XaiStrSet {
		if alHas(acc, k) {
			return acc
		} else {
			return alNarrow[XaiStrSet](alPut(acc, k, v))
		}
	}, dst, src)
}

// Union the P1 sets, retaining either input unchanged when they already agree.
func xavMapUnion(a XaiStrSet, b XaiStrSet) XaiStrSet {
	if alEq(a, b) {
		return a
	} else if (alLen(a) == 0) {
		return b
	} else if (alLen(b) == 0) {
		return a
	} else if (alLen(a) < alLen(b)) {
		return xavMapUnionInto(a, b)
	} else {
		return xavMapUnionInto(b, a)
	}
}

// Compare boolean sets without materializing and sorting their keys.
func xavSetEqP[K any](a map[K]bool, b map[K]bool) bool {
	return alEqual(a, b)
}

// Encode a live rslots tag (`nil`, `'fx`, `'nfx`, `'nfx-nil`, `'uninit`, `t`, `'clob`, `'adr`) into a 3-bit code
// `0..7`, or `-1` for any other tag (such as legacy `'alloc`, which routes to the overflow HAMT map losslessly).
// `'clob` (code 6) marks a frame spill of a call-clobbered dead register (top of the join lattice); `'adr` (code 7)
// marks an R2-03 address spill right below `'clob`.
// local
func xavRsEnc(v any) int64 {
	if (v == nil) {
		return 0
	} else if alEq(v, alSym("fx")) {
		return 1
	} else if alEq(v, alSym("nfx")) {
		return 2
	} else if alEq(v, alSym("nfx-nil")) {
		return 3
	} else if alEq(v, alSym("uninit")) {
		return 4
	} else if alEq(v, true) {
		return 5
	} else if alEq(v, alSym("clob")) {
		return 6
	} else if alEq(v, alSym("adr")) {
		return 7
	} else {
		return -1
	}
}

// Decode a 3-bit rslots code `0..7` back to its symbolic/boolean tag.
// local
func xavRsDec(c int64) any {
	__xar_case_k := c
	switch __xar_case_k {
	case 0:
		return nil
	case 1:
		return alSym("fx")
	case 2:
		return alSym("nfx")
	case 3:
		return alSym("nfx-nil")
	case 4:
		return alSym("uninit")
	case 6:
		return alSym("clob")
	case 7:
		return alSym("adr")
	default:
		return true
	}
}

// Replace 3-bit lane `slot` (`0..18`, bits `0..56`, leaving bits `57..60` always zero) in word `w` with code `c` (`0..7`).
// local
func xavRsSetLane(w int64, slot int64, c int64) int64 {
	sh := alWrap((slot * 3))
	return ((w & (alWrap(alShl(7, sh)) ^ -1)) | alWrap(alShl(c, sh)))
}

// Read slot tag at rbp-relative offset `off` from compact bit-packed `rs` (`i64` for slots 0..18, or `(w0 w1 . ov)`).
func xavRsGet(rs XaiRslotsMap, off int64) any {
	if alEq(rs, 0) {
		return nil
	} else if (((off & 7) == 0) && (off <= -16)) {
		slot := alShr(alWrap((-16 - off)), 3)
		if (slot < 19) {
			w0 := func() any { if numberp(rs) { return rs }; return alHead(rs) }()
			c := (alShr(w0, alWrap((slot * 3))) & 7)
			if (!(c == 0)) {
				return xavRsDec(c)
			} else if numberp(rs) {
				return nil
			} else {
				ov := alTail(alTail(rs))
				if (alLen(ov) == 0) {
					return nil
				} else {
					return alGet(ov, off)
				}
			}
		} else if numberp(rs) {
			return nil
		} else if (slot < 38) {
			c := (alShr(alHead(alTail(rs)), alWrap((alWrap((slot - 19)) * 3))) & 7)
			if (!(c == 0)) {
				return xavRsDec(c)
			} else {
				ov := alTail(alTail(rs))
				if (alLen(ov) == 0) {
					return nil
				} else {
					return alGet(ov, off)
				}
			}
		} else {
			ov := alTail(alTail(rs))
			if (alLen(ov) == 0) {
				return nil
			} else {
				return alGet(ov, off)
			}
		}
	} else if numberp(rs) {
		return nil
	} else {
		ov := alTail(alTail(rs))
		if (alLen(ov) == 0) {
			return nil
		} else {
			return alGet(ov, off)
		}
	}
}

// Update slot tag at rbp-relative offset `off` in compact bit-packed `rs`, preserving eq when unchanged,
// keeping slots `0..18` (`-16..-160`) as an unboxed 57-bit fixnum, slots `19..37` (`-168..-312`) in `w1`,
// and routing deeper slots or unknown tags to the overflow HAMT map `ov`.
func xavRsPut(rs XaiRslotsMap, off int64, val any) XaiRslotsMap {
	c := xavRsEnc(val)
	if ((c >= 0) && ((off & 7) == 0) && (off <= -16) && (off >= -160)) {
		slot := alShr(alWrap((-16 - off)), 3)
		w0 := func() any { if numberp(rs) { return rs }; return alHead(rs) }()
		nw0 := xavRsSetLane(w0, slot, c)
		if numberp(rs) {
			if (nw0 == w0) {
				return rs
			} else {
				return nw0
			}
		} else {
			w1 := alHead(alTail(rs))
			ov := alTail(alTail(rs))
			nov := func() any { if ((alLen(ov) > 0) && alHas(ov, off)) { return alDel(ov, off) }; return ov }()
			if ((nw0 == w0) && alEq(nov, ov)) {
				return rs
			} else if ((w1 == 0) && (alLen(nov) == 0)) {
				return nw0
			} else {
				return alCons(nw0, alCons(w1, nov))
			}
		}
	} else if ((c >= 0) && ((off & 7) == 0) && (off <= -168) && (off >= -312)) {
		slot := alWrap((alShr(alWrap((-16 - off)), 3) - 19))
		w0 := func() any { if numberp(rs) { return rs }; return alHead(rs) }()
		w1 := func() any { if numberp(rs) { return 0 }; return alHead(alTail(rs)) }()
		ov := func() any { if numberp(rs) { return map[any]any{} }; return alTail(alTail(rs)) }()
		nw1 := xavRsSetLane(w1, slot, c)
		nov := func() any { if ((alLen(ov) > 0) && alHas(ov, off)) { return alDel(ov, off) }; return ov }()
		if ((nw1 == w1) && alEq(nov, ov)) {
			return rs
		} else if ((nw1 == 0) && (alLen(nov) == 0)) {
			return w0
		} else {
			return alCons(w0, alCons(nw1, nov))
		}
	} else {
		w0a := func() any { if numberp(rs) { return rs }; return alHead(rs) }()
		w1a := func() any { if numberp(rs) { return 0 }; return alHead(alTail(rs)) }()
		ov := func() any { if numberp(rs) { return map[any]any{} }; return alTail(alTail(rs)) }()
		w0 := func() any { if (((off & 7) == 0) && (off <= -16) && (off >= -160)) { return xavRsSetLane(w0a, alShr(alWrap((-16 - off)), 3), 0) }; return w0a }()
		w1 := func() any { if (((off & 7) == 0) && (off <= -168) && (off >= -312)) { return xavRsSetLane(w1a, alWrap((alShr(alWrap((-16 - off)), 3) - 19)), 0) }; return w1a }()
		oldv := func() any { if (alLen(ov) == 0) { return nil }; return alGet(ov, off) }()
		if ((w0 == w0a) && (w1 == w1a) && alEq(oldv, val)) {
			return rs
		} else {
			nov := func() any { if (val == nil) { return alDel(ov, off) }; return alPut(ov, off, val) }()
			if ((w1 == 0) && (alLen(nov) == 0)) {
				return w0
			} else {
				return alCons(w0, alCons(w1, nov))
			}
		}
	}
}

// Delete slot tag at rbp-relative offset `off` from compact bit-packed `rs`.
func xavRsDel(rs XaiRslotsMap, off int64) XaiRslotsMap {
	if alEq(rs, 0) {
		return rs
	} else {
		return xavRsPut(rs, off, nil)
	}
}

// Join two 3-bit slot codes `ca`, `cb` using the exact `xav-rslots-merge-val` lattice.
// local
func xavRsMergeCode(ca int64, cb int64) int64 {
	if ((ca == 6) || (cb == 6)) {
		return 6
	} else if ((ca == 7) || (cb == 7)) {
		return 7
	} else if ((ca == 5) || (cb == 5)) {
		return 5
	} else if ((ca == 4) || (cb == 4)) {
		return 4
	} else if ((ca == 2) || (cb == 2)) {
		return 2
	} else if ((ca == 3) || (cb == 3)) {
		return 3
	} else if ((ca == 1) && (cb == 1)) {
		return 1
	} else {
		return 0
	}
}

// Merge differing 3-bit lanes of two 57-bit fixnum slot words `wa`, `wb` (19 lanes, bounded by `sh < 57`).
// local
func xavRsMergeWord(wa int64, wb int64, diff int64, sh int64) int64 {
	if ((diff == 0) || (sh >= 57)) {
		return wa
	} else if ((diff & 7) == 0) {
		return xavRsMergeWord(wa, wb, alShr(diff, 3), alWrap((sh + 3)))
	} else {
		ca := (alShr(wa, sh) & 7)
		cb := (alShr(wb, sh) & 7)
		cm := xavRsMergeCode(ca, cb)
		wa1 := func() any { if (cm == ca) { return wa }; return ((wa & (alWrap(alShl(7, sh)) ^ -1)) | alWrap(alShl(cm, sh))) }()
		return xavRsMergeWord(wa1, wb, alShr(diff, 3), alWrap((sh + 3)))
	}
}

// Join stack-slot taints. A call-clobbered dead spill (`'clob`) dominates `'adr`, which dominates plain raw taint;
// an allocation pointer survives only when both paths agree.
func xavRslotsMergeVal(va any, vb any) any {
	if (alEq(va, alSym("clob")) || alEq(vb, alSym("clob"))) {
		return alSym("clob")
	} else if (alEq(va, alSym("adr")) || alEq(vb, alSym("adr"))) {
		return alSym("adr")
	} else if (alEq(va, true) || alEq(vb, true)) {
		return true
	} else if (alEq(va, alSym("alloc")) && alEq(vb, alSym("alloc"))) {
		return alSym("alloc")
	} else if (alEq(va, alSym("alloc")) || alEq(vb, alSym("alloc"))) {
		return true
	} else if (alEq(va, alSym("uninit")) || alEq(vb, alSym("uninit"))) {
		return alSym("uninit")
	} else if (alEq(va, alSym("nfx")) || alEq(vb, alSym("nfx"))) {
		return alSym("nfx")
	} else if (alEq(va, alSym("nfx-nil")) || alEq(vb, alSym("nfx-nil"))) {
		return alSym("nfx-nil")
	} else if (alEq(va, alSym("fx")) && alEq(vb, alSym("fx"))) {
		return alSym("fx")
	} else {
		return nil
	}
}

// Update only left-hand overflow slots whose taint changes in the join.
func xavRslotsMergeLeft(ks XaiIntList, a XaiRslotsOv, b XaiRslotsOv) XaiRslotsOv {
	if (ks == nil) {
		return a
	} else {
		k := alHead(ks)
		old := alGet(a, k)
		v := xavRslotsMergeVal(old, alGet(b, k))
		return xavRslotsMergeLeft(
			alTail(ks),
			func() any {
				if alEq(v, old) {
					return a
				} else if (v == nil) {
					return alDel(a, k)
				} else {
					return alPut(a, k, v)
				}
			}(),
			b,
		)
	}
}

// Add right-only overflow slots not in `orig-a`, demoting allocation pointers that lack left-hand proof.
func xavRslotsMergeRight(ks XaiIntList, origA XaiRslotsOv, acc XaiRslotsOv, b XaiRslotsOv) XaiRslotsOv {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		v := func() any { if alHas(origA, k) { return nil }; return xavRslotsMergeVal(nil, alGet(b, k)) }()
		return xavRslotsMergeRight(
			alTail(ks),
			origA,
			func() any { if (v == nil) { return acc }; return alPut(acc, k, v) }(),
			b,
		)
	}
}

// Compare two overflow HAMT rslots maps by key/value eq without invoking generic equal.
// local
func xavRslotsOvEqLoop(ks XaiIntList, a XaiRslotsOv, b XaiRslotsOv) bool {
	if (ks == nil) {
		return true
	} else if alTruthy(func() any {
		k := alHead(ks)
		return (alHas(b, k) && alEq(alGet(a, k), alGet(b, k)))
	}()) {
		return xavRslotsOvEqLoop(alTail(ks), a, b)
	} else {
		return nil
	}
}

// Fast pointer-first equality for overflow HAMT rslots maps.
// local
func xavRslotsOvEqP(a XaiRslotsOv, b XaiRslotsOv) bool {
	if alEq(a, b) {
		return true
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else if (alLen(a) == 0) {
		return true
	} else {
		return xavRslotsOvEqLoop(mapKeys(a), a, b)
	}
}

// Merge two overflow HAMT rslots maps keeping `a` pointer-identical when unchanged.
// local
func xavRslotsOvMerge(a XaiRslotsOv, b XaiRslotsOv) XaiRslotsOv {
	if alEq(a, b) {
		return a
	} else if (alLen(a) == 0) {
		return xavRslotsMergeRight(mapKeys(b), a, a, b)
	} else if (alLen(b) == 0) {
		return xavRslotsMergeLeft(mapKeys(a), a, b)
	} else {
		return xavRslotsMergeRight(mapKeys(b), a, xavRslotsMergeLeft(mapKeys(a), a, b), b)
	}
}

// Fast O(1) equality for compact bit-packed `rslots` (1 instruction for <= 19-slot frames).
func xavRslotsEqP(a XaiRslotsMap, b XaiRslotsMap) bool {
	if alEq(a, b) {
		return true
	} else if (numberp(a) || numberp(b)) {
		return nil
	} else {
		return ((alHead(a) == alHead(b)) &&
			(alHead(alTail(a)) == alHead(alTail(b))) &&
			alTruthy(xavRslotsOvEqP(alTail(alTail(a)), alTail(alTail(b)))))
	}
}

// Fold overflow keys `ks` into `acc` using full `(xav-rs-get a k)` / `(xav-rs-get b k)` so mixed packed+overflow slots stay canonical.
// local
func xavRslotsMergeOvKeys(ks XaiIntList, a XaiRslotsMap, b XaiRslotsMap, acc XaiRslotsMap) XaiRslotsMap {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		v := xavRslotsMergeVal(xavRsGet(a, k), xavRsGet(b, k))
		return xavRslotsMergeOvKeys(alTail(ks), a, b, xavRsPut(acc, k, v))
	}
}

// True when any overflow key in `ks` falls in the 38-slot packed range (`-312..-16`, 8-aligned; only synthetic legacy `'alloc` slots).
// local
func xavRsOvHasPackedP(ks XaiIntList) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		k := alHead(ks)
		return ((k <= -16) && (k >= -312) && ((k & 7) == 0))
	}()) {
		return true
	} else {
		return xavRsOvHasPackedP(alTail(ks))
	}
}

// Merge two compact bit-packed `rslots` values with zero allocation for <= 19-slot frames and shared-HAMT fast paths.
func xavRslotsMerge(a XaiRslotsMap, b XaiRslotsMap) XaiRslotsMap {
	if alEq(a, b) {
		return a
	} else if (numberp(a) && numberp(b)) {
		return xavRsMergeWord(a, b, (a ^ b), 0)
	} else {
		w0a := func() any { if numberp(a) { return a }; return alHead(a) }()
		w1a := func() any { if numberp(a) { return 0 }; return alHead(alTail(a)) }()
		ova := func() any { if numberp(a) { return map[any]any{} }; return alTail(alTail(a)) }()
		w0b := func() any { if numberp(b) { return b }; return alHead(b) }()
		w1b := func() any { if numberp(b) { return 0 }; return alHead(alTail(b)) }()
		ovb := func() any { if numberp(b) { return map[any]any{} }; return alTail(alTail(b)) }()
		nw0 := func() any { if (w0a == w0b) { return w0a }; return xavRsMergeWord(w0a, w0b, (w0a ^ w0b), 0) }()
		nw1 := func() any { if (w1a == w1b) { return w1a }; return xavRsMergeWord(w1a, w1b, (w1a ^ w1b), 0) }()
		if (alEq(ova, ovb) || ((alLen(ova) == 0) && (alLen(ovb) == 0))) {
			if ((nw1 == 0) && (alLen(ova) == 0)) {
				return nw0
			} else if ((!numberp(a)) && (nw0 == w0a) && (nw1 == w1a)) {
				return a
			} else {
				return alCons(nw0, alCons(nw1, ova))
			}
		} else {
			ka := func() any { if (alLen(ova) == 0) { return nil }; return mapKeys(ova) }()
			kb := func() any { if (alLen(ovb) == 0) { return nil }; return mapKeys(ovb) }()
			if (alTruthy(xavRsOvHasPackedP(ka)) || alTruthy(xavRsOvHasPackedP(kb))) {
				base := func() any { if (nw1 == 0) { return nw0 }; return alCons(nw0, alCons(nw1, map[any]any{})) }()
				r1 := func() any { if (ka == nil) { return base }; return xavRslotsMergeOvKeys(ka, a, b, base) }()
				r2 := func() any { if (kb == nil) { return r1 }; return xavRslotsMergeOvKeys(kb, a, b, r1) }()
				if alTruthy(xavRslotsEqP(a, r2)) {
					return a
				} else {
					return r2
				}
			} else {
				nov0 := func() any { if (ka == nil) { return ova }; return xavRslotsMergeLeft(ka, ova, ovb) }()
				nov := func() any { if (kb == nil) { return nov0 }; return xavRslotsMergeRight(kb, ova, nov0, ovb) }()
				if ((nw1 == 0) && (alLen(nov) == 0)) {
					return nw0
				} else if ((!numberp(a)) && (nw0 == w0a) && (nw1 == w1a) && alEq(nov, ova)) {
					return a
				} else {
					return alCons(nw0, alCons(nw1, nov))
				}
			}
		}
	}
}

// True when any slot in 57-bit word `w` (starting at `slot`, bounded to `rem` lanes) is raw (`5/6/7`) below `hi` or `'uninit` (`4`) below `lo`.
func xavRsWordBadP(w int64, slot int64, rem int64, lo int64, hi int64) bool {
	if ((w == 0) || (rem <= 0) || (slot >= hi)) {
		return nil
	} else {
		c := (w & 7)
		if ((c >= 5) || ((c == 4) && (slot < lo))) {
			return true
		} else {
			return xavRsWordBadP(alShr(w, 3), alWrap((slot + 1)), alWrap((rem - 1)), lo, hi)
		}
	}
}

// Clear every `'fx` (code 1) 3-bit lane in 57-bit word `w` to `0` (`nil`), bounded by `sh < 57`.
func xavRsWordDropFx(w int64, cur int64, sh int64) int64 {
	if ((cur == 0) || (sh >= 57)) {
		return w
	} else if ((cur & 7) == 1) {
		return xavRsWordDropFx((w & (alWrap(alShl(7, sh)) ^ -1)), alShr(cur, 3), alWrap((sh + 3)))
	} else {
		return xavRsWordDropFx(w, alShr(cur, 3), alWrap((sh + 3)))
	}
}

// Test whether GPR `r` is marked non-fixnum-tagged in the 16-bit `nfx` mask.
func xavNfxP(nfx int64, r int64) bool {
	return (!((nfx & xavBit(r)) == 0))
}

// Set GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
func xavNfxSet(nfx int64, r int64) int64 {
	return (nfx | xavBit(r))
}

// Clear GPR `r`'s non-fixnum bit in the 16-bit `nfx` mask.
func xavNfxClr(nfx int64, r int64) int64 {
	return (nfx & ((xavBit(r) ^ 65535) & 65535))
}

// Set or clear GPR `r`'s non-fixnum bit in `nfx` according to `flag`.
func xavNfxPut(nfx int64, r int64, flag any) int64 {
	if alTruthy(flag) {
		return xavNfxSet(nfx, r)
	} else {
		return xavNfxClr(nfx, r)
	}
}

// Format an x86-64 GPR index (0..15) as its canonical register name for diagnostics.
func xavRegName(r int64) string {
	__xar_case_k := r
	switch __xar_case_k {
	case 0:
		return "rax"
	case 1:
		return "rcx"
	case 2:
		return "rdx"
	case 3:
		return "rbx"
	case 4:
		return "rsp"
	case 5:
		return "rbp"
	case 6:
		return "rsi"
	case 7:
		return "rdi"
	case 8:
		return "r8"
	case 9:
		return "r9"
	case 10:
		return "r10"
	case 11:
		return "r11"
	case 12:
		return "r12"
	case 13:
		return "r13"
	case 14:
		return "r14"
	case 15:
		return "r15"
	default:
		return alCat("r?", alStr(r))
	}
}

// Normalize numeric or string IR labels into a unified map key.
func xavLblKey(lbl any) any {
	if numberp(lbl) {
		return alCat(".L#", alStr(lbl))
	} else {
		return lbl
	}
}

// Validate that a conditional jump/cmov mnemonic suffix is one of the 14 supported x86-64 codes.
func xavValidCcP(cc any) bool {
	if (!stringp(cc)) {
		return nil
	} else {
		return (alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "l") ||
			alEqual(cc, "le") ||
			alEqual(cc, "g") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "b") ||
			alEqual(cc, "be") ||
			alEqual(cc, "a") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "o") ||
			alEqual(cc, "no") ||
			alEqual(cc, "s") ||
			alEqual(cc, "ns"))
	}
}

// Non-returning trap/error/unwind labels in Alien runtime (audited against src/xa_rt_*.aln;
// NEVER wildcard rt_sb_ or rt_sandbox_ because rt_sandbox_tick & rt_sb_chk_cap return normally!).
// Dispatches on byte 3 after confirming the "rt_" prefix for O(1) rejection of non-trap symbols.
func xavTrapLabelP(lbl any) bool {
	if (!(stringp(lbl) && (alLen(lbl) >= 6) && alTruthy(stringEqAt(lbl, 0, "rt_")))) {
		return nil
	} else {
		__xar_case_k := alAt(lbl, 3)
		switch __xar_case_k {
		case 98:
			return (alEqual(lbl, "rt_b_error") ||
				alEqual(lbl, "rt_b_error_sb") ||
				alEqual(lbl, "rt_bytes_notstr") ||
				alEqual(lbl, "rt_bad_ret"))
		case 99:
			return (alEqual(lbl, "rt_cap_err") || alEqual(lbl, "rt_contract_err"))
		case 100:
			return alEqual(lbl, "rt_div_zero")
		case 101:
			return stringEqAt(lbl, 0, "rt_err_")
		case 102:
			return (alEqual(lbl, "rt_fatal") || alEqual(lbl, "rt_fx_ovf"))
		case 103:
			return alEqual(lbl, "rt_gc_oom")
		case 105:
			return alEqual(lbl, "rt_io_err")
		case 111:
			return (alEqual(lbl, "rt_oom") || alEqual(lbl, "rt_oob_err"))
		case 112:
			return alEqual(lbl, "rt_prim_oob")
		case 115:
			return (alTruthy(stringEqAt(lbl, 0, "rt_sb_unwind")) ||
				alEqual(lbl, "rt_sandbox_fuel_err") ||
				alEqual(lbl, "rt_sandbox_mem_err") ||
				alEqual(lbl, "rt_sandbox_stack_err") ||
				alEqual(lbl, "rt_sb_stack_err") ||
				alEqual(lbl, "rt_sb_cap_err") ||
				alEqual(lbl, "rt_sb_bad_lim") ||
				alEqual(lbl, "rt_sb_bad_arity") ||
				alEqual(lbl, "rt_sb_fn_notstr") ||
				alEqual(lbl, "rt_sb_nested_err") ||
				alEqual(lbl, "rt_sb_nested_sb_err") ||
				alEqual(lbl, "rt_sb_nested_try_err") ||
				alEqual(lbl, "rt_sb_do_longjmp"))
		case 116:
			return alEqual(lbl, "rt_type_err")
		case 117:
			return alEqual(lbl, "rt_unwind_return")
		default:
			return nil
		}
	}
}

// O(1) byte-dispatched check for variadic `(rdi=argc, rsi=argv)` runtime helpers matching `xa-be-x64-rt-variadic-p`.
func xavRtVariadicNameP(lbl string) bool {
	if (!((alLen(lbl) >= 8) && alTruthy(stringEqAt(lbl, 0, "rt_b_")))) {
		return nil
	} else {
		__xar_case_k := alAt(lbl, 5)
		switch __xar_case_k {
		case 97:
			return (alEqual(lbl, "rt_b_append") || alEqual(lbl, "rt_b_apply") || alEqual(lbl, "rt_b_add"))
		case 101:
			return alEqual(lbl, "rt_b_error")
		case 102:
			return (alEqual(lbl, "rt_b_funcall") || alEqual(lbl, "rt_b_fx_sub_v"))
		case 108:
			return alEqual(lbl, "rt_b_list")
		case 109:
			return (alEqual(lbl, "rt_b_mul") || alEqual(lbl, "rt_b_map_new"))
		case 112:
			return (alEqual(lbl, "rt_b_print") || alEqual(lbl, "rt_b_print_err"))
		case 115:
			return (alEqual(lbl, "rt_b_string_append") || alEqual(lbl, "rt_b_sub"))
		case 118:
			return alEqual(lbl, "rt_b_vec")
		case 120:
			return (alEqual(lbl, "rt_b_xa_jit_sandbox") ||
				alEqual(lbl, "rt_b_xa_jit_sandbox_stats") ||
				alEqual(lbl, "rt_b_xa_jit_sandbox_isolated"))
		default:
			return nil
		}
	}
}

// Populate a HAMT membership set from a list of keys via checked higher-order fold.
func xavBuildSetLoop[K any](xs []K, m map[K]bool) map[K]bool {
	return xavListFold(
		func(acc map[K]bool, x K) map[K]bool {
			return alNarrow[map[K]bool](alPut(acc, x, true))
		},
		m,
		xs,
	)
}

// Map a list of keys to a shared value via checked higher-order fold.
func xavBuildMaskMapLoop[K any, V any](xs []K, mask V, m map[K]V) map[K]V {
	return xavListFold(
		func(acc map[K]V, x K) map[K]V {
			return alNarrow[map[K]V](alPut(acc, x, mask))
		},
		m,
		xs,
	)
}

// Identifies runtime calls whose result in `rax` is raw/unboxed or undefined/clobbered (never a valid GC-traced
// Alien `val`): integer/u64/bool unboxers and probes, float/vector-scratch helpers returning in `xmm0` or frame
// scratch, void helpers, and raw/void-returning `rt_ffi_*` helpers.
func xavRtI64UnboxP(tgt any) any {
	return alOr(
		alEqual(tgt, "rt_val_to_i64"),
		func() any {
			return alOr(
				alEqual(tgt, "rt_val_to_raw_i64"),
				func() any {
					return alOr(
						alEqual(tgt, "rt_w1d_val_to_low_u64"),
						func() any {
							return alOr(
								alEqual(tgt, "rt_w1d_in_nursery"),
								func() any {
									return alOr(
										alEqual(tgt, "rt_w1d_strbuf_writable"),
										func() any {
											return alOr(
												alEqual(tgt, "rt_w1d_vec_writable"),
												func() any {
													return alOr(
														alEqual(tgt, "rt_w1d_hash_seed"),
														func() any {
															return alOr(
																alEqual(tgt, "rt_b_i64_bit_raw"),
																func() any {
																	return alOr(
																		alEqual(tgt, "rt_cmp"),
																		func() any {
																			return alOr(
																				alEqual(tgt, "rt_cmp_i"),
																				func() any {
																					return alOr(
																						alEqual(tgt, "rt_equal_bool"),
																						func() any {
																							return alOr(
																								alEqual(tgt, "rt_f32_to_f16"),
																								func() any {
																									return alOr(
																										alEqual(tgt, "rt_f64_unbox"),
																										func() any {
																											return alOr(
																												alEqual(tgt, "rt_f64_from_i64_u"),
																												func() any {
																													return alOr(
																														alEqual(tgt, "rt_f64_both"),
																														func() any {
																															return alOr(
																																alEqual(tgt, "rt_f16_to_f32"),
																																func() any {
																																	return alOr(
																																		alEqual(tgt, "rt_b_f64_vec_sum_u"),
																																		func() any {
																																			return alOr(
																																				alEqual(tgt, "rt_b_f64_vec_dot_u"),
																																				func() any {
																																					return alOr(
																																						alEqual(tgt, "rt_ext_bytes_f32_dot_at_u"),
																																						func() any {
																																							return alOr(
																																								alEqual(tgt, "rt_ext_bytes_f32_l2_at_u"),
																																								func() any {
																																									return alOr(
																																										alEqual(tgt, "rt_fma_soft_f64"),
																																										func() any {
																																											return alOr(
																																												alEqual(tgt, "rt_fma_soft_f32"),
																																												func() any {
																																													return alOr(
																																														alEqual(tgt, "rt_fmsub_soft_f64"),
																																														func() any {
																																															return alOr(
																																																alEqual(tgt, "rt_fmsub_soft_f32"),
																																																func() any {
																																																	return alOr(
																																																		alEqual(tgt, "rt_soft_f64_floor"),
																																																		func() any {
																																																			return alOr(
																																																				alEqual(tgt, "rt_soft_f64_ceil"),
																																																				func() any {
																																																					return alOr(
																																																						alEqual(tgt, "rt_soft_f64_trunc"),
																																																						func() any {
																																																							return alOr(
																																																								alEqual(tgt, "rt_soft_f64_round"),
																																																								func() any {
																																																									return alOr(
																																																										alEqual(tgt, "rt_rem_slot"),
																																																										func() any {
																																																											return alOr(
																																																												alEqual(tgt, "rt_arena_enter"),
																																																												func() any {
																																																													return alOr(
																																																														alEqual(tgt, "rt_arena_unwind_to"),
																																																														func() any {
																																																															return alOr(
																																																																alEqual(tgt, "rt_arena_unwind_to_depth"),
																																																																func() any {
																																																																	return alOr(
																																																																		alEqual(tgt, "rt_arena_exit_mv"),
																																																																		func() any {
																																																																			return alOr(
																																																																				alEqual(tgt, "rt_sandbox_tick"),
																																																																				func() any {
																																																																					return alOr(
																																																																						alEqual(tgt, "rt_ffi_f64_dot_ptr_u"),
																																																																						func() any {
																																																																							return alOr(
																																																																								alEqual(tgt, "rt_ffi_cleanup_pop_one"),
																																																																								func() any {
																																																																									return alOr(
																																																																										alEqual(tgt, "rt_ffi_cleanup_unwind"),
																																																																										func() any {
																																																																											return alOr(
																																																																												alEqual(tgt, "rt_ffi_set_last_err"),
																																																																												func() any {
																																																																													return alOr(
																																																																														alEqual(tgt, "rt_ffi_clear_last_err"),
																																																																														func() any {
																																																																															return alOr(
																																																																																alEqual(tgt, "rt_ffi_set_last_err_val"),
																																																																																func() any {
																																																																																	return alOr(
																																																																																		alAnd(stringp(tgt), func() any { return stringEqAt(tgt, 0, "rt_ffi_val_to_") }),
																																																																																		func() any {
																																																																																			return (xavAmirVecScratchSize(tgt) > 0)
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

// Strictly non-allocating rt_* helpers (verified via CFG fixed-point over src/xa_rt_*.aln)
func xavRtStrictNoallocSet() XaiStrSet {
	return xavBuildSetLoop(
		[]any{
			"rt_b_car",
			"rt_b_cdr",
			"rt_b_cadr",
			"rt_b_cddr",
			"rt_b_caar",
			"rt_b_cdar",
			"rt_b_null",
			"rt_b_not",
			"rt_b_pairp",
			"rt_b_symbolp",
			"rt_b_stringp",
			"rt_b_numberp",
			"rt_b_vecp",
			"rt_b_mapp",
			"rt_b_slicep",
			"rt_b_pidp",
			"rt_b_f64p",
			"rt_b_i64_vecp",
			"rt_b_f64_vecp",
			"rt_b_f32_vecp",
			"rt_b_i32_vecp",
			"rt_b_u8_vecp",
			"rt_b_functionp",
			"rt_b_futurep",
			"rt_b_string_length",
			"rt_b_vec_len",
			"rt_b_map_len",
			"rt_b_slice_len",
			"rt_b_i64_vec_len",
			"rt_b_f64_vec_len",
			"rt_b_f32_vec_len",
			"rt_b_i32_vec_len",
			"rt_b_u8_vec_len",
			"rt_b_len",
			"rt_b_length",
			"rt_b_char_code",
			"rt_b_char_code_at",
			"rt_b_string_ref",
			"rt_b_eq",
			"rt_b_equal",
			"rt_equal_bool",
			"rt_cmp",
			"rt_cmp_i",
			"rt_b_fx_add",
			"rt_b_fx_sub",
			"rt_b_fx_sub_v",
			"rt_b_fx_mul",
			"rt_b_fx_div",
			"rt_b_fx_mod",
			"rt_b_fx_lt",
			"rt_b_fx_gt",
			"rt_b_fx_le",
			"rt_b_fx_ge",
			"rt_b_fx_eq",
			"rt_b_lt",
			"rt_b_le",
			"rt_b_gt",
			"rt_b_ge",
			"rt_b_num_eq",
			"rt_b_fxand",
			"rt_b_fxor",
			"rt_b_fxxor",
			"rt_b_fxshl",
			"rt_b_fxshr",
			"rt_b_bytes_skip_ws",
			"rt_b_bytes_scan_atom",
			"rt_b_bytes_find_byte",
			"rt_b_bytes_u32_at",
			"rt_b_bytes_u16_at",
			"rt_b_bytes_u56_at",
			"rt_b_bytes_u16be_at",
			"rt_b_bytes_u32be_at",
			"rt_b_fxmulhi",
			"rt_w1d_val_to_low_u64",
			"rt_b_u64_add_carry",
			"rt_b_u64_sub_borrow",
			"rt_b_u64_eq",
			"rt_b_u64_lt",
			"rt_b_u64_le",
			"rt_b_u64_gt",
			"rt_b_u64_ge",
			"rt_b_i64_bit_raw",
			"rt_b_i64_popcnt",
			"rt_b_i64_ctz",
			"rt_b_i64_clz",
			"rt_b_bytes_byte",
			"rt_b_bytes_find_non_ascii",
			"rt_b_bytes_find_byte_in",
			"rt_b_crc32_ieee_str",
			"rt_b_crc32_ieee_u8_vec",
			"rt_b_adler32_update",
			"rt_b_adler32_combine",
			"rt_ext_bytes_len",
			"rt_ext_bytes_u8_at",
			"rt_ext_bytes_u16_at",
			"rt_ext_bytes_u32_at",
			"rt_ext_bytes_eq",
			"rt_ext_bytes_eq_str_at",
			"rt_ext_bytes_cmp_str_range",
			"rt_ext_bytes_crc32c",
			"rt_ext_bytes_f32_dot_at_u",
			"rt_ext_bytes_f32_l2_at_u",
			"rt_mut_bytes_len",
			"rt_mut_bytes_u8_at",
			"rt_mut_bytes_u16_at",
			"rt_mut_bytes_u32_at",
			"rt_mut_bytes_set_u8",
			"rt_mut_bytes_set_u16",
			"rt_mut_bytes_set_u32",
			"rt_mut_bytes_set_i64",
			"rt_mut_bytes_fill",
			"rt_mut_bytes_copy_from",
			"rt_mut_bytes_swizzle4",
			"rt_mut_bytes_color_conv",
			"rt_mut_bytes_png_unfilter",
			"rt_mut_bytes_yuv420_to_rgba",
			"rt_b_bytes_find_json_special",
			"rt_b_bytes_skip_json_ws",
			"rt_b_bytes_find_html_special",
			"rt_fma_soft_f64",
			"rt_fma_soft_f32",
			"rt_fmsub_soft_f64",
			"rt_fmsub_soft_f32",
			"rt_w1d_strbuf_writable",
			"rt_w1d_in_nursery",
			"rt_w1d_vec_writable",
			"rt_w1d_hash_seed",
			"rt_x64_wr_slow",
			"rt_b_i32_vec_ref",
			"rt_b_u8_vec_ref",
			"rt_b_u8_vec_u16_at",
			"rt_b_u8_vec_u32_at",
			"rt_b_u8_vec_u56_at",
			"rt_b_u8_vec_find",
			"rt_b_u8_vec_sum",
			"rt_b_nth",
			"rt_b_assoc",
			"rt_b_member",
			"rt_b_f64_vec_sum_u",
			"rt_b_f64_vec_dot_u",
			"rt_b_map_get",
			"rt_b_map_has",
			"rt_b_map_get_raw",
			"rt_b_map_has_raw",
			"rt_b_map_get_sym_raw",
			"rt_b_map_has_sym_raw",
			"rt_b_map_get_id_sub",
			"rt_b_map_get_str_sub",
			"rt_map_get_str_range",
			"rt_b_string_eq_at",
			"rt_b_string_find",
			"rt_b_slice_ref",
			"rt_b_slice_eq",
			"rt_str_range_eq",
			"rt_b_f64_eq",
			"rt_b_f64_lt",
			"rt_b_f64_gt",
			"rt_f64_unbox",
			"rt_f64_from_i64_u",
			"rt_f64_both",
			"rt_big_cmp_abs",
			"rt_crc32c_hw",
			"rt_el_core",
			"rt_ryu_ent_mv",
			"rt_slice_chk",
			"rt_sha256_blocks_shani",
			"rt_sha1_blocks_shani",
			"rt_ffi_find_json_special",
			"rt_ffi_skip_json_ws",
			"rt_ffi_span_eq",
			"rt_ffi_memeq",
			"rt_ffi_copy_at",
			"rt_ffi_memcpy",
			"rt_ffi_read_u8",
			"rt_ffi_write_u8",
			"rt_ffi_read_i64_fx",
			"rt_ffi_read_i32",
			"rt_ffi_read_u32",
			"rt_ffi_write_i32",
			"rt_ffi_write_i64",
			"rt_ffi_write_f64",
			"rt_ffi_write_f32",
			"rt_ffi_read_u32_be",
			"rt_ffi_write_u32_be",
			"rt_ffi_write_u64_be",
			"rt_ffi_f64_dot_ptr_u",
			"rt_ffi_scan_copy_json_str",
			"rt_ffi_parse_i64_to",
			"rt_ffi_parse_f64_to",
			"rt_ffi_read_leb128_to",
			"rt_ffi_read_zigzag_to",
			"rt_ffi_read_zigzag_array",
			"rt_ffi_write_i64_dec",
			"rt_ffi_write_leb128",
			"rt_ffi_write_zigzag",
			"rt_ffi_write_zigzag_from",
			"rt_ffi_write_zigzag_array",
			"rt_val_to_i64",
			"rt_val_to_raw_i64",
			"rt_rem_slot",
			"rt_cell_set",
			"rt_sandbox_tick",
			"rt_sb_chk_cap",
			"rt_tail_guard_chk",
			"rt_arena_unwind_to",
			"rt_arena_unwind_to_depth",
			"rt_fma_soft_f64",
			"rt_fma_soft_f32",
			"rt_fmsub_soft_f64",
			"rt_fmsub_soft_f32",
			"rt_fma_soft_v2f64",
			"rt_fma_soft_v4f32",
			"rt_f16_to_f32",
			"rt_f32_to_f16",
			"rt_f16_widen_v",
			"rt_f16_narrow_v",
			"rt_soft_f64_floor",
			"rt_soft_f64_ceil",
			"rt_soft_f64_trunc",
			"rt_soft_f64_round",
		},
		map[any]any{},
	)
}

// Decode an uncounted no-heap-regs `[rbp - 8]` tag `0x5A5A5A00 | (q12 << 4) | q13` into its 8-bit `(q12<<4)|q13`
// payload (with `q12`/`q13` in `{0, 2..6}`, at least one non-zero and distinct), or `0` for any other immediate.
func xavAmirNhrHdrMeta(imm int64) int64 {
	if (!(alShr(imm, 8) == 5921370)) {
		return 0
	} else {
		q12 := (alShr(imm, 4) & 15)
		q13 := (imm & 15)
		ok12 := ((q12 == 0) || ((q12 >= 2) && (q12 <= 6)))
		ok13 := ((q13 == 0) || ((q13 >= 2) && (q13 <= 6)))
		if (alTruthy(ok12) &&
			alTruthy(ok13) &&
			((q12 > 0) || (q13 > 0)) &&
			((q12 == 0) || (q13 == 0) || (!(q12 == q13)))) {
			return (imm & 255)
		} else {
			return 0
		}
	}
}

// Leaf rt_* helpers proven to ONLY write rax(0) (preserve all other GPRs and all XMM0..15)
func xavRtRaxOnlySet() XaiStrSet {
	return xavBuildSetLoop(
		[]any{
			"rt_b_car",
			"rt_b_cdr",
			"rt_b_vec_len",
			"rt_b_map_len",
			"rt_b_slice_len",
			"rt_b_string_length",
			"rt_b_i64_vec_len",
			"rt_b_f64_vec_len",
			"rt_b_char_code",
			"rt_sandbox_tick",
			"rt_sb_chk_cap",
		},
		map[any]any{},
	)
}

// rt_* helpers proven to clobber only (rax, rcx, rdx, rsi) and preserve r8..r11 + XMM0..15
// (rt_cmp / rt_cmp_i: the O1 branch codegen keeps chained-compare operands in r8..r11 across the call; the integer,
// BigInt and dynamic boxed-f64 slow paths touch only rax/rcx/rdx and the f64 wrappers save and restore the rest.)
func xavRtCcaPreserveSet() XaiStrSet {
	return xavBuildSetLoop(
		[]any{"rt_b_char_code_at", "rt_b_string_ref", "rt_cmp", "rt_cmp_i"},
		map[any]any{},
	)
}

// Audited allowlist of rt_* helpers proven XMM-preserving (xmm_clob == 0 across all returning
// paths in src/xa_rt_*.aln). Any rt_* helper NOT listed here or in xav-rt-xmm-partial-map
// fails closed and clobbers ALL xmm0..15 (65535)!
func xavRtXmmPreserveSet() XaiStrSet {
	return xavBuildSetLoop(
		[]any{
			"rt_alloc",
			"rt_gc",
			"rt_alloc_cell",
			"rt_alloc_clo",
			"rt_cons_slow",
			"rt_f64_box_slow",
			"rt_f64_xmm0_to_int",
			"rt_rem_slot",
			"rt_cell_set",
			"rt_val_to_i64",
			"rt_val_to_raw_i64",
			"rt_i64_to_val",
			"rt_intern_buf",
			"rt_cstr_to_num",
			"rt_slice_chk",
			"rt_sandbox_tick",
			"rt_sb_chk_cap",
			"rt_add2",
			"rt_sub2",
			"rt_mul2",
			"rt_div2",
			"rt_mod2",
			"rt_neg",
			"rt_cmp",
			"rt_cmp_i",
			"rt_b_add",
			"rt_b_sub",
			"rt_b_mul",
			"rt_b_fx_add",
			"rt_b_fx_sub",
			"rt_b_fx_sub_v",
			"rt_b_fx_mul",
			"rt_b_fx_div",
			"rt_b_fx_mod",
			"rt_b_fx_lt",
			"rt_b_fx_gt",
			"rt_b_fx_le",
			"rt_b_fx_ge",
			"rt_b_fx_eq",
			"rt_b_fxand",
			"rt_b_fxor",
			"rt_b_fxxor",
			"rt_b_fxshl",
			"rt_b_fxshr",
			"rt_b_eq",
			"rt_b_lt",
			"rt_b_gt",
			"rt_b_le",
			"rt_b_ge",
			"rt_b_num_eq",
			"rt_b_cons",
			"rt_b_car",
			"rt_b_cdr",
			"rt_b_cadr",
			"rt_b_cddr",
			"rt_b_caar",
			"rt_b_cdar",
			"rt_b_list",
			"rt_b_append",
			"rt_b_reverse",
			"rt_fbip_reverse",
			"rt_b_nth",
			"rt_b_null",
			"rt_b_not",
			"rt_b_pairp",
			"rt_b_symbolp",
			"rt_b_stringp",
			"rt_b_numberp",
			"rt_b_vecp",
			"rt_b_mapp",
			"rt_b_slicep",
			"rt_b_pidp",
			"rt_b_f64p",
			"rt_b_i64_vecp",
			"rt_b_f64_vecp",
			"rt_b_f32_vecp",
			"rt_b_i32_vecp",
			"rt_b_u8_vecp",
			"rt_b_functionp",
			"rt_b_futurep",
			"rt_b_len",
			"rt_b_length",
			"rt_b_elt",
			"rt_b_string_length",
			"rt_b_vec_len",
			"rt_b_map_len",
			"rt_b_slice_len",
			"rt_b_i64_vec_len",
			"rt_b_f64_vec_len",
			"rt_b_f32_vec_len",
			"rt_b_i32_vec_len",
			"rt_b_u8_vec_len",
			"rt_b_vec",
			"rt_b_vec_ref",
			"rt_b_vec_set",
			"rt_fbip_vec_set",
			"rt_b_i64_vec_make",
			"rt_b_i64_vec_from_list",
			"rt_b_i64_vec_ref",
			"rt_b_i64_vec_set",
			"rt_fbip_i64_vec_set",
			"rt_b_i64_vec_sum",
			"rt_b_i32_vec_make",
			"rt_b_i32_vec_from_list",
			"rt_b_i32_vec_ref",
			"rt_b_i32_vec_set",
			"rt_fbip_i32_vec_set",
			"rt_b_i32_vec_sum",
			"rt_b_u8_vec_make",
			"rt_b_u8_vec_from_list",
			"rt_b_u8_vec_ref",
			"rt_b_u8_vec_u16_at",
			"rt_b_u8_vec_u32_at",
			"rt_b_u8_vec_u56_at",
			"rt_b_u8_vec_set",
			"rt_fbip_u8_vec_set",
			"rt_b_u8_vec_sum",
			"rt_b_f64_vec_ref",
			"rt_b_char_code",
			"rt_b_char_code_at",
			"rt_b_string_ref",
			"rt_b_string_append",
			"rt_str_append2",
			"rt_b_string_downcase",
			"rt_b_string_join",
			"rt_b_string_eq_at",
			"rt_b_string_find",
			"rt_str_range_eq",
			"rt_b_substring",
			"rt_b_sub",
			"rt_b_slice",
			"rt_b_slice_eq",
			"rt_b_slice_ref",
			"rt_b_slice_to_string",
			"rt_b_slice_to_symbol",
			"rt_str_range_to_str",
			"rt_str_range_to_sym",
			"rt_b_string_to_number",
			"rt_b_number_to_string",
			"rt_b_string_to_symbol",
			"rt_b_symbol_to_string",
			"rt_b_sym",
			"rt_b_bytes_byte",
			"rt_b_bytes_concat",
			"rt_b_bytes_scan_atom",
			"rt_b_bytes_u32",
			"rt_b_bytes_u32_at",
			"rt_b_bytes_u64",
			"rt_b_bytes_u64_at",
			"rt_b_bytes_u16_at",
			"rt_b_bytes_u56_at",
			"rt_b_bytes_u16be_at",
			"rt_b_bytes_u32be_at",
			"rt_b_fxmulhi",
			"rt_w1d_val_to_low_u64",
			"rt_w1d_u64_to_val",
			"rt_w1d_i64_to_val",
			"rt_b_u64",
			"rt_b_u64_to_i64",
			"rt_b_u64_not",
			"rt_b_u64_bswap",
			"rt_b_u64_add",
			"rt_b_u64_sub",
			"rt_b_u64_mul",
			"rt_b_u64_mulhi",
			"rt_b_u64_div",
			"rt_b_u64_rem",
			"rt_b_u64_add_carry",
			"rt_b_u64_sub_borrow",
			"rt_b_u64_and",
			"rt_b_u64_or",
			"rt_b_u64_xor",
			"rt_b_u64_shl",
			"rt_b_u64_shr",
			"rt_b_u64_sar",
			"rt_b_u64_rotl",
			"rt_b_u64_rotr",
			"rt_b_u64_eq",
			"rt_b_u64_lt",
			"rt_b_u64_le",
			"rt_b_u64_gt",
			"rt_b_u64_ge",
			"rt_b_i64_bit_raw",
			"rt_b_i64_popcnt",
			"rt_b_i64_ctz",
			"rt_b_i64_clz",
			"rt_w1d_strbuf_writable",
			"rt_b_bytes_i64_at",
			"rt_b_bytes_patch_u32",
			"rt_b_bytes_write_file",
			"rt_b_make_map",
			"rt_b_map_get_sym_raw",
			"rt_b_map_get_id_sub",
			"rt_b_map_has_sym_raw",
			"rt_map_get_str_range",
			"rt_b_read_file",
			"rt_b_read_line",
			"rt_b_write_file",
			"rt_b_write_stdout",
			"rt_b_print_str",
			"rt_b_print_err_str",
			"rt_b_append_file",
			"rt_b_write_elf_raw",
			"rt_b_mmap_file",
			"rt_b_sys_argv",
			"rt_b_cli_args",
			"rt_b_sys_mkdir",
			"rt_b_sys_readdir",
			"rt_b_sys_rename",
			"rt_b_sys_stat",
			"rt_b_sys_lstat",
			"rt_b_sys_readlink",
			"rt_b_sys_getcwd",
			"rt_b_sys_time_ns",
			"rt_b_sys_wall_seconds",
			"rt_b_sys_unlink",
			"rt_b_self",
			"rt_b_send",
			"rt_b_make_pid",
			"rt_b_monitor",
			"rt_b_node_listen",
			"rt_b_unix_accept",
			"rt_b_unix_close",
			"rt_b_unix_connect",
			"rt_b_unix_listen",
			"rt_b_unix_read_line",
			"rt_b_unix_read_line_bounded",
			"rt_b_unix_write",
			"rt_b_unix_write_bounded",
			"rt_b_proc_spawn",
			"rt_b_proc_write",
			"rt_b_proc_read_line",
			"rt_b_proc_wait",
		},
		map[any]any{},
	)
}

// Audited partial XMM clobber masks for rt_* helpers that touch a bounded subset of XMM/YMMs
// (verified via fixed-point CFG audit of src/xa_rt_*.aln; axpy clobbers xmm0..8 = 511!)
func xavRtXmmPartialMap() XaiStrIntMap {
	m0 := map[any]any{}
	m1 := xavBuildMaskMapLoop(
		[]any{
			"rt_equal_bool",
			"rt_b_equal",
			"rt_b_assoc",
			"rt_b_member",
			"rt_b_bytes_find_byte",
			"rt_b_u8_vec_find",
			"rt_b_map_get",
			"rt_b_map_get_raw",
			"rt_b_map_get_str_sub",
			"rt_b_map_has",
			"rt_b_map_has_raw",
			"rt_b_map_put",
			"rt_b_map_del",
			"rt_b_map_merge",
			"rt_b_map_from_pairs",
			"rt_fbip_map_put",
			"rt_b_recv",
			"rt_b_recv_timeout",
		},
		3,
		m0,
	)
	m2 := xavBuildMaskMapLoop(
		[]any{
			"rt_b_f64",
			"rt_b_f64_i64",
			"rt_b_f64_add",
			"rt_b_f64_sub",
			"rt_b_f64_mul",
			"rt_b_f64_div",
			"rt_b_f64_sqrt",
			"rt_b_f64_floor",
			"rt_b_f64_ceil",
			"rt_b_f64_trunc",
			"rt_b_f64_eq",
			"rt_b_f64_lt",
			"rt_b_f64_gt",
			"rt_b_f64_to_int",
			"rt_b_f64_to_str",
			"rt_b_int",
			"rt_b_f64_vec_add",
			"rt_b_f64_vec_mul",
			"rt_b_f64_vec_set",
			"rt_fbip_f64_vec_set",
			"rt_b_f64_vec_scale",
			"rt_b_f64_vec_from_list",
			"rt_b_print",
			"rt_b_print_err",
			"rt_b_at",
			"rt_b_put",
			"rt_b_str",
			"rt_b_format_sexp",
		},
		15,
		m1,
	)
	m3 := alPut(alPut(m2, "rt_b_f64_vec_sum", 31), "rt_b_f64_vec_sum_u", 31)
	m4 := alPut(alPut(m3, "rt_b_f64_vec_dot", 63), "rt_b_f64_vec_dot_u", 63)
	m5 := alPut(m4, "rt_b_bytes_skip_ws", 255)
	m6 := alPut(m5, "rt_b_f64_vec_axpy", 511)
	m7 := alPut(m6, "rt_fbip_f64_vec_axpy", 511)
	return xavBuildMaskMapLoop([]any{"rt_b_sha256", "rt_b_hmac_sha256", "rt_b_node_connect"}, 2047, m7)
}

// Tables record passed around: (list strict-noalloc-set rax-only-set cca-set xmm-preserve-set xmm-partial-map)
func xavMakeRtTables() []any {
	return []any{
		xavRtStrictNoallocSet(),
		xavRtRaxOnlySet(),
		xavRtCcaPreserveSet(),
		xavRtXmmPreserveSet(),
		xavRtXmmPartialMap(),
	}
}

// Fallback k-step walk for legacy list-shaped runtime tables.
// local
func xavRtTblList(rtTbls any, k int64, dflt any) any {
	if (!pairp(rtTbls)) {
		return dflt
	} else if (k <= 0) {
		return alHead(rtTbls)
	} else {
		return xavRtTblList(alTail(rtTbls), alWrap((k - 1)), dflt)
	}
}

// Slot `k` of the runtime tables record (O(1) on vec `tbls`, k-step walk on legacy list `rt-tbls`), or `dflt`.
func xavRtTbl(rtTbls any, k int64, dflt any) any {
	if vecp(rtTbls) {
		if ((k >= 0) && (k < alLen(rtTbls))) {
			return alAt(rtTbls, k)
		} else {
			return dflt
		}
	} else {
		return xavRtTblList(rtTbls, k, dflt)
	}
}

// Return true if `fn-name` is in `mir-nhr` (O(1) cached slot 18 on per-fn vec `rt-tbls`, else map lookup).
func xavRtInNhrP(rtTbls any, fnName string) bool {
	if (vecp(rtTbls) && (alLen(rtTbls) >= 22)) {
		return alAt(rtTbls, 18)
	} else {
		mnhr := xavRtTbl(rtTbls, 5, nil)
		return ((!(mnhr == nil)) && alHas(mnhr, fnName))
	}
}

// Return true if `fn-name` is a bound AIR-L `raw-mv` function (O(1) cached slot 19 on per-fn vec `rt-tbls`).
func xavRtInRawMvP(rtTbls any, fnName string) bool {
	if (vecp(rtTbls) && (alLen(rtTbls) >= 22)) {
		return alAt(rtTbls, 19)
	} else {
		rm := xavRtTbl(rtTbls, 16, nil)
		return ((!(rm == nil)) && alHas(rm, fnName))
	}
}

// Return true if `fn-name` is in `mir-ipra` (O(1) cached slot 21 on per-fn vec `rt-tbls`).
func xavRtInIpraP(rtTbls any, fnName string) bool {
	if (vecp(rtTbls) && (alLen(rtTbls) >= 22)) {
		return alAt(rtTbls, 21)
	} else {
		mp := xavRtTbl(rtTbls, 13, nil)
		return ((!(mp == nil)) && alHas(mp, fnName))
	}
}

// Convert a register index 0..15 into its single-bit 16-bit mask.
func xavBit(r int64) int64 {
	return alWrap(alShl(1, r))
}

// Normalize a callee label: strip "$u" suffix so xfn_12$u resolves to xfn_12
func xavNormCalleeFn(lbl any) any {
	if (stringp(lbl) && alTruthy(xavStrEndsWithP(lbl, "$u"))) {
		return alSub(lbl, 0, alWrap((alLen(lbl) - 2)))
	} else {
		return lbl
	}
}

// True for an indirect call, a direct user-function call, or a closure dispatcher that runs the callee and
// forwards its multi-value return registers (rt_b_funcall tail-jumps into rt_call_clo; rt_b_apply into its apply loop).
func xavMvUserCallP(lbl any) bool {
	return ((lbl == nil) ||
		alEqual(lbl, "rt_call_clo") ||
		alEqual(lbl, "rt_b_apply") ||
		alEqual(lbl, "rt_b_funcall") ||
		(!(alTruthy(xavStrStartsWithP(lbl, "rt_")))))
}

// Returns (values gpr-set-clob gpr-clear-clob xmm-set-clob xmm-clear-clob) for a call target
func xavCallClobberMasks(lbl any, rtTbls any, fnMvMin XaiStrIntMap) (int64, int64, int64, int64) {
	raxOnly := func() any { if vecp(rtTbls) { return alAt(rtTbls, 1) }; return nth(1, rtTbls) }()
	ccaSet := func() any { if vecp(rtTbls) { return alAt(rtTbls, 2) }; return nth(2, rtTbls) }()
	xmmPres := func() any { if vecp(rtTbls) { return alAt(rtTbls, 3) }; return nth(3, rtTbls) }()
	xmmPart := func() any { if vecp(rtTbls) { return alAt(rtTbls, 4) }; return nth(4, rtTbls) }()
	if alTruthy(xavMvUserCallP(lbl)) {
		isF64abi := alAnd(stringp(lbl), func() any { return xavStrEndsWithP(lbl, "$f64") })
		mvn0 := func() any { if ((!(lbl == nil)) && (!(alTruthy(xavStrStartsWithP(lbl, "rt_"))))) { return alMapGetOr(fnMvMin, xavNormCalleeFn(lbl), 1) }; return 1 }()
		mvn := func() any { if (mvn0 > 4) { return 1 }; return mvn0 }()
		gclr := func() any {
			if (mvn >= 4) {
				return 263
			} else if (mvn == 3) {
				return 7
			} else if (mvn == 2) {
				return 5
			} else {
				return 1
			}
		}()
		gset := (4038 & (gclr ^ 65535))
		if alTruthy(isF64abi) {
			return 4039, 0, 65534, 1
		} else {
			return gset, gclr, 65535, 0
		}
	} else if alEqual(lbl, "rt_apply_tp") {
		return 3014, 1025, 65535, 0
	} else if alEqual(lbl, "rt_x64_wr_slow") {
		return 2048, 1024, 0, 0
	} else if alHas(raxOnly, lbl) {
		return 0, 1, 0, 0
	} else if alHas(ccaSet, lbl) {
		return 70, 1, 0, 0
	} else if alHas(xmmPres, lbl) {
		return 4038, 1, 0, 0
	} else if alHas(xmmPart, lbl) {
		return 4038, 1, alGet(xmmPart, lbl), 0
	} else if (xavAmirVecScratchSize(lbl) > 0) {
		return 4038, 65537, 65535, 0
	} else {
		return 4038, 1, 65535, 0
	}
}

// Check that an operand is a valid x86-64 GPR/XMM/YMM register index in 0..15 (an exact fixnum, never an f64).
func xavRegOkP(x any) bool {
	return (alTruthy(fixnump(x)) && (x >= 0) && (x <= 15))
}

// Check that a displacement or immediate is an exact integer (never an f64) fitting in a signed 32-bit integer.
func xavI32OkP(x any) bool {
	return (alTruthy(fixnump(x)) && (x >= -2147483648) && (x <= 2147483647))
}

// Check that a 64-bit immediate is an exact integer (never an f64) within signed/unsigned 64-bit bounds.
func xavI64OkP(x any) bool {
	return (numberp(x) &&
		(!f64p(x)) &&
		(x >= -9223372036854775808) &&
		(x <= alBigInt("18446744073709551615")))
}

// Check exact arity and register/immediate classes for the W13-D numeric MIR forms.
func xavCheckFpxInst(ins any, fnName string, idx int64, op int64, alen int64) *string {
	s := xavI2(ins)
	u := xavI3(ins)
	ok := alAnd(
		xavRegOkP(xavI1(ins)),
		func() any {
			return func() any {
				__xar_case_k := op
				switch __xar_case_k {
				case 215, 216:
					return alAnd(
						(alen == 4),
						func() any {
							return alAnd(xavRegOkP(s), func() any { return xavRegOkP(u) })
						},
					)
				case 220:
					return alAnd(
						(alen == 3),
						func() any {
							return alAnd(fixnump(s), func() any { return ((s >= 0) && (s <= 255)) })
						},
					)
				case 221, 223:
					return alAnd(
						(alen == 4),
						func() any {
							return alAnd(
								xavRegOkP(s),
								func() any {
									return alAnd(fixnump(u), func() any { return ((u >= 0) && (u <= 255)) })
								},
							)
						},
					)
				case 226:
					return alAnd(
						(alen == 4),
						func() any {
							return alAnd(xavRegOkP(s), func() any { return alAnd(fixnump(u), func() any { return (u == 0) }) })
						},
					)
				default:
					return alAnd((alen == 3), func() any { return xavRegOkP(s) })
				}
			}()
		},
	)
	if alTruthy(ok) {
		return nil
	} else {
		return alCat(fnName, "@", alStr(idx), ": invalid numeric SIMD operand in op ", alStr(op))
	}
}

// Check that a branch, call, or RIP-relative label operand is a non-empty string or numeric ID.
func xavLblOperandOkP(x any) bool {
	return ((stringp(x) && (alLen(x) > 0)) || numberp(x))
}

// Analysis 1: validate opcode range 0..139, arity, register/immediate bounds, SIB rsp-index ban, and label targets.
func xavCheckInstBounds[V any](ins any, fnName string, idx int64, localLbls map[string]V, fnEntries XaiStrSet) any {
	if (!pairp(ins)) {
		return alCat(fnName, "@", alStr(idx), ": instruction is not a list")
	} else {
		op := alHead(ins)
		alen := xavListLen(ins)
		if ((!numberp(op)) || (op < 0) || ((op > 139) && (!(op == 142)))) {
			return alCat(fnName, "@", alStr(idx), ": opcode out of range 0..139 (or 142): ", alStr(op))
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case 0:
				if (!((alen == 2) && alTruthy(xavLblOperandOkP(nth(1, ins))))) {
					return alCat(fnName, "@", alStr(idx), ": malformed label inst")
				} else {
					lbl := nth(1, ins)
					if (stringp(lbl) && alTruthy(xavStrStartsWithP(lbl, "rt_"))) {
						return alCat(fnName, "@", alStr(idx), ": forbidden rt_* label definition in user/std IR: ", lbl)
					} else if (stringp(lbl) &&
						(alTruthy(xavStrEndsWithP(lbl, "$u")) ||
							alTruthy(xavStrEndsWithP(lbl, "_body")) ||
							alTruthy(xavStrEndsWithP(lbl, "_ret")) ||
							alTruthy(xavIsTgSublabelP(lbl))) &&
						(!(alEqual(lbl, fnName) ||
							alEqual(lbl, alCat(fnName, "$u")) ||
							alEqual(lbl, alCat(fnName, "_body")) ||
							alEqual(lbl, alCat(fnName, "_ret")) ||
							alTruthy(xavStrStartsWithP(lbl, alCat(fnName, "_tg")))))) {
						return alCat(fnName, "@", alStr(idx), ": foreign sublabel inside ", fnName, ": ", lbl)
					} else {
						return nil
					}
				}
			case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 79, 80, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 99, 100, 101, 102, 116, 117, 118, 119, 132, 133, 139:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid reg-reg operand in op ", alStr(op))
				}
			case 2, 14, 38, 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 135, 261:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavRegOkP(xavI2(ins))) &&
					alTruthy(xavI32OkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid reg-mem operand/disp in op ", alStr(op))
				}
			case 3, 39, 72, 73, 74, 96, 98, 107, 115, 122, 128, 136:
				if ((alen == 4) &&
					alTruthy(xavRegOkP(xavI1(ins))) &&
					alTruthy(xavI32OkP(xavI2(ins))) &&
					alTruthy(xavRegOkP(xavI3(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid mem-reg operand/disp in op ", alStr(op))
				}
			case 4:
				if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavI64OkP(xavI2(ins)))) {
					return nil
				} else {
					return alCat(fnName, "@", alStr(idx), ": invalid mov-ri operand/imm64")
				}
			case 5, 6:
				if (!((alen == 3) && alTruthy(xavValidCcP(xavI1(ins))) && alTruthy(xavLblOperandOkP(xavI2(ins))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid jcc condition/label in op ", alStr(op))
				} else {
					tgt := xavI2(ins)
					k := xavLblKey(tgt)
					if (alHas(localLbls, k) || alTruthy(xavTrapLabelP(tgt))) {
						return nil
					} else {
						return alCat(fnName, "@", alStr(idx), ": jcc target neither local nor known trap: ", alStr(tgt))
					}
				}
			case 7, 8:
				if (!((alen == 2) && alTruthy(xavLblOperandOkP(xavI1(ins))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid jmp label in op ", alStr(op))
				} else {
					tgt := xavI1(ins)
					k := xavLblKey(tgt)
					if (alHas(localLbls, k) ||
						alHas(fnEntries, k) ||
						(stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_")))) {
						return nil
					} else {
						return alCat(fnName, "@", alStr(idx), ": jmp target neither local nor valid fn entry/rt_*: ", alStr(tgt))
					}
				}
			case 9:
				if (!((alen == 2) && alTruthy(xavLblOperandOkP(xavI1(ins))))) {
					return alCat(fnName, "@", alStr(idx), ": invalid call label")
				} else {
					tgt := xavI1(ins)
					k := xavLblKey(tgt)
					if (alHas(fnEntries, k) || (stringp(tgt) && alTruthy(stringEqAt(tgt, 0, "rt_")))) {
						return nil
					} else {
						return alCat(fnName, "@", alStr(idx), ": call target not a valid fn entry or rt_* helper: ", alStr(tgt))
					}
				}
			default:
				return xavCheckInstOperands(ins, fnName, idx, op, alen)
			}
		}
	}
}

// Analysis 1 operand checks for immediate ALU, rip-relative, push/pop, shift/rotate and SIB opcodes.
// local
func xavCheckInstOperands(ins any, fnName string, idx int64, op any, alen int64) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 10, 11, 12, 13, 31, 32, 33, 70:
		if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavI32OkP(xavI2(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid alu/gs imm32 operand in op ", alStr(op))
		}
	case 15, 16:
		if ((alen == 3) && alTruthy(xavRegOkP(xavI1(ins))) && alTruthy(xavLblOperandOkP(xavI2(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid rip-load operand in op ", alStr(op))
		}
	case 17:
		if ((alen == 3) && alTruthy(xavLblOperandOkP(xavI1(ins))) && alTruthy(xavRegOkP(xavI2(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid mov-ripr operand")
		}
	case 18, 19, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 138, 207, 235, 236, 238:
		if ((alen == 2) && alTruthy(xavRegOkP(xavI1(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid unary reg operand in op ", alStr(op))
		}
	case 20:
		if ((alen == 2) && alTruthy(xavI32OkP(xavI1(ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid push-i imm32")
		}
	case 21, 50, 51, 52, 53, 54, 55, 68, 75, 103, 104, 105, 227, 228, 229, 230, 231, 232, 233, 234, 237, 243, 244:
		if (alen == 1) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": unexpected operands on 0-arg op ", alStr(op))
		}
	case 34, 35, 36:
		if ((alen == 3) &&
			alTruthy(xavRegOkP(xavI1(ins))) &&
			numberp(xavI2(ins)) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 63)) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": shift immediate out of 0..63 in op ", alStr(op))
		}
	case 137:
		if ((alen == 3) &&
			alTruthy(xavRegOkP(xavI1(ins))) &&
			numberp(xavI2(ins)) &&
			(xavI2(ins) >= 0) &&
			(xavI2(ins) <= 31)) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": rotate immediate out of 0..31 in op 137")
		}
	case 40, 42, 44, 120:
		if (!((alen == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins))))) {
			return alCat(fnName, "@", alStr(idx), ": invalid SIB load regs in op ", alStr(op))
		} else if (nth(3, ins) == 4) {
			return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
		} else {
			return nil
		}
	case 41, 43, 45:
		if (!((alen == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins))))) {
			return alCat(fnName, "@", alStr(idx), ": invalid SIB store regs in op ", alStr(op))
		} else if (nth(2, ins) == 4) {
			return alCat(fnName, "@", alStr(idx), ": forbidden rsp (reg 4) as SIB index in op ", alStr(op))
		} else {
			return nil
		}
	default:
		return xavCheckInstOperandsB(ins, fnName, idx, op, alen)
	}
}

// Analysis 1 operand checks for mov-mi64, data pseudo-ops, gs:/cmov/imul-rri and VEX opcodes; others are unhandled.
// local
func xavCheckInstOperandsB(ins any, fnName string, idx int64, op any, alen int64) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 142:
		if ((alen == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavI32OkP(nth(2, ins))) &&
			alTruthy(xavI32OkP(nth(3, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid mov-mi64 operand")
		}
	case 46:
		if ((alen == 2) && numberp(nth(1, ins))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid quad-data")
		}
	case 47:
		if ((alen == 2) && alTruthy(xavLblOperandOkP(nth(1, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid quad-label")
		}
	case 48:
		if ((alen == 2) && (stringp(nth(1, ins)) || (numberp(nth(1, ins)) && (nth(1, ins) >= 0)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid ascii pseudo")
		}
	case 49:
		if ((alen == 2) && numberp(nth(1, ins)) && (nth(1, ins) >= 0)) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid zero-bytes pseudo")
		}
	case 71:
		if ((alen == 3) && alTruthy(xavI32OkP(nth(1, ins))) && alTruthy(xavRegOkP(nth(2, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid mov-gsr operand")
		}
	case 76:
		if ((alen == 4) &&
			alTruthy(xavValidCcP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid cmovcc operand")
		}
	case 77:
		if ((alen == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavI32OkP(nth(3, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid imul-rri operand")
		}
	case 108, 109, 110, 113, 123, 124, 125, 129, 130, 131:
		if (((alen == 4) || ((alen == 5) && ((op == 110) || (op == 125)) && alEqual(nth(4, ins), 0))) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			alTruthy(xavRegOkP(nth(3, ins)))) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid VEX yyy operand in op ", alStr(op))
		}
	case 112:
		if ((alen == 4) &&
			alTruthy(xavRegOkP(nth(1, ins))) &&
			alTruthy(xavRegOkP(nth(2, ins))) &&
			numberp(nth(3, ins)) &&
			(nth(3, ins) >= 0) &&
			(nth(3, ins) <= 255)) {
			return nil
		} else {
			return alCat(fnName, "@", alStr(idx), ": invalid vextractf128 operand/imm8")
		}
	default:
		return alCat(fnName, "@", alStr(idx), ": unhandled opcode ", alStr(op))
	}
}

// Recognize param-type-guard sublabel "<fn>_tg<digits>"
func xavIsTgSublabelP(lbl string) bool {
	pos := stringFind(lbl, "_tg", 0)
	if (pos < 0) {
		return nil
	} else {
		after := alWrap((pos + 3))
		n := alLen(lbl)
		return ((after < n) && alTruthy(xavAllDigitsP(lbl, after, n)))
	}
}

// Index function instructions into map (idx -> ins), lbl-to-idx map, local-lbls list, block-starts set
// Return true if an instruction terminates a basic block (branch, jump, ret, jmp-r, or trap call).
func xavIsTermInstP(ins []any) bool {
	op := alHead(ins)
	return ((op == 5) ||
		(op == 6) ||
		(op == 7) ||
		(op == 8) ||
		(op == 21) ||
		(op == 60) ||
		((op == 9) && pairp(alTail(ins)) && alTruthy(xavTrapLabelP(xavI1(ins)))))
}

// True when MIR instruction `ins` (opcode `op`) can consume unsigned upper bounds: a jump-table dispatch or table
// address (`lea-rip` of an `xjtbl_*` label, whose loads are bounded), a staged-array call, or a multi-value count store.
// local
func xavInstNeedsUbndP(ins []any, op int64) bool {
	if (op == 60) {
		return true
	} else if (op == 15) {
		l := xavI2(ins)
		return (stringp(l) && alTruthy(xavStrContainsP(l, "xjtbl_")))
	} else if (op == 71) {
		return alEqual(xavI1(ins), 216)
	} else if (((op == 5) || (op == 6)) && pairp(alTail(ins)) && pairp(alTail(alTail(ins)))) {
		tgt := xavI2(ins)
		return (stringp(tgt) &&
			(alEqual(tgt, "rt_call_clo") ||
				alEqual(tgt, "rt_f16_widen_v") ||
				alTruthy(xavRtVariadicNameP(tgt))))
	} else if (((op == 7) || (op == 8) || (op == 9)) && pairp(alTail(ins))) {
		tgt := xavI1(ins)
		return (stringp(tgt) &&
			(alEqual(tgt, "rt_call_clo") ||
				alEqual(tgt, "rt_f16_widen_v") ||
				alTruthy(xavRtVariadicNameP(tgt))))
	} else {
		return nil
	}
}

// True when MIR instruction `ins` (opcode `op`) can read `cd.ptr60` or distinguish `'nfx` from `'nfx-nil`
// (`cmp-ri`, whose `r != 7` edge clears a nil-only `nfx` (xav-nonnil-guard-edge), `and-rr`, non-tag `and-ri`, lock RMW,
// GPR->XMM, XMM/YMM loads, `mov-ripr`, writable-TC `mov-gsr`, or `'tcb` base load `gs:[0]`).
// local
func xavInstNeedsPtr60P(ins []any, op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 10, 17, 26, 72, 73, 74, 79, 81, 92, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171, 259:
		return true
	case 31:
		return (pairp(alTail(ins)) &&
			(!(alEqual(xavI1(ins), 4))) &&
			pairp(alTail(alTail(ins))) &&
			alTruthy(func() any {
				imm := xavI2(ins)
				return (!(numberp(imm) && (imm >= 0) && (imm <= 7)))
			}()))
	case 70:
		return (pairp(alTail(ins)) && pairp(alTail(alTail(ins))) && alEqual(xavI2(ins), 0))
	case 71:
		return (pairp(alTail(ins)) &&
			alTruthy(func() any {
				off := xavI1(ins)
				return (numberp(off) &&
					(((off < 232) && (alWrap((off + 8)) > 216)) || ((off < 336) && (alWrap((off + 8)) > 328))))
			}()))
	default:
		return nil
	}
}

// True when MIR instruction `ins` (opcode `op`) reads the closure CFI or fuel state of Section 9d (a static CFI sink):
// an indirect call or jump, a sandbox fuel store, or a direct transfer to a closure-taking runtime routine
// (xav-amir-cfi-rt-kind). A function with no such sink and no direct transfer into an r10-reading closure body is
// verified with fail-closed constant CFI slots (xav-amir-verify-fn), so no CFI word is computed for it.
// local
func xavInstNeedsCfiP(ins []any, op int64) bool {
	__xar_case_k := op
	switch __xar_case_k {
	case 59, 60:
		return true
	case 71:
		return (pairp(alTail(ins)) && alEqual(xavI1(ins), 328))
	case 5, 6:
		return (pairp(alTail(ins)) && pairp(alTail(alTail(ins))) && (xavAmirCfiRtKind(xavI2(ins)) > 0))
	case 7, 8, 9:
		return (pairp(alTail(ins)) && (xavAmirCfiRtKind(xavI1(ins)) > 0))
	default:
		return nil
	}
}

// Single-pass CFG builder: builds flat block-range vector `(cons start end)`, block count, `l2b`, label list, packed
// need bits (bit 0 = `need-ubnd`, bit 1 = `need-ptr60`, bit 2 = the static CFI sink flag `need-cfi`,
// xav-inst-needs-cfi-p), the user function entries whose exact address a lea-rip takes (`erefs`) and the
// `(idx . lbl)` static closure records it takes (`crefs`, xav-sclo-roots), without intermediate
// `bstarts`/`l2i`/`i2b` sorting.
func xavIndexFnLoop(insts []any, idx int64, curStart int64, nb int64, prevTerm bool, bacc []any, l2b XaiStrIntMap, llist []any, nfBits int64, erefs []any, crefs []any) []any {
	if (insts == nil) {
		hasTail := (curStart < idx)
		bacc2 := func() any { if alTruthy(hasTail) { return alCons(alCons(curStart, idx), bacc) }; return bacc }()
		nb2 := func() any { if alTruthy(hasTail) { return alWrap((nb + 1)) }; return nb }()
		return []any{
			idx,
			alApply(vec, reverse(bacc2)),
			nb2,
			l2b,
			reverse(llist),
			(!((nfBits & 1) == 0)),
			(!((nfBits & 2) == 0)),
			(!((nfBits & 4) == 0)),
			erefs,
			crefs,
		}
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		isLbl := ((op == 0) && pairp(alTail(ins)))
		newBlk := alAnd((idx > curStart), func() any { return alOr(isLbl, func() any { return prevTerm }) })
		bacc1 := func() any { if alTruthy(newBlk) { return alCons(alCons(curStart, idx), bacc) }; return bacc }()
		nb1 := func() any { if alTruthy(newBlk) { return alWrap((nb + 1)) }; return nb }()
		cs1 := func() any { if alTruthy(newBlk) { return idx }; return curStart }()
		l2b1 := func() any { if alTruthy(isLbl) { return alPut(l2b, xavLblKey(xavI1(ins)), nb1) }; return l2b }()
		llist1 := func() any { if alTruthy(isLbl) { return alCons(xavI1(ins), llist) }; return llist }()
		termP := xavIsTermInstP(ins)
		nf1 := func() any { if (((nfBits & 1) == 0) && alTruthy(xavInstNeedsUbndP(ins, op))) { return (nfBits | 1) }; return nfBits }()
		nf2 := func() any { if (((nf1 & 2) == 0) && alTruthy(xavInstNeedsPtr60P(ins, op))) { return (nf1 | 2) }; return nf1 }()
		nf3 := func() any { if (((nf2 & 4) == 0) && alTruthy(xavInstNeedsCfiP(ins, op))) { return (nf2 | 4) }; return nf2 }()
		lrip := ((op == 15) && pairp(alTail(ins)) && pairp(alTail(alTail(ins))) && stringp(xavI2(ins)))
		er1 := func() any {
			if (alTruthy(lrip) &&
				(stringFind(xavI2(ins), "xfn", 0) >= 0) &&
				(alTruthy(xavAmirUserNsP(xavI2(ins), "xfn_")) || alTruthy(xavAmirUserNsP(xavI2(ins), "xfn:")))) {
				return alCons(xavI2(ins), erefs)
			} else {
				return erefs
			}
		}()
		cr1 := func() any {
			if (alTruthy(lrip) &&
				(stringFind(xavI2(ins), "xclo", 0) >= 0) &&
				alTruthy(xavScloLblP(xavI2(ins)))) {
				return alCons(alCons(idx, xavI2(ins)), crefs)
			} else {
				return crefs
			}
		}()
		return xavIndexFnLoop(
			alTail(insts),
			alWrap((idx + 1)),
			cs1,
			nb1,
			termP,
			bacc1,
			l2b1,
			llist1,
			nf3,
			er1,
			cr1,
		)
	}
}

// Build O(1) instruction vector, flat block vector, block count, `l2b` map, label list, `need-ubnd`, `need-ptr60`, the
// static CFI sink flag, the lea-rip user entry references and the lea-rip static closure records (xav-index-fn-loop)
// in one pass: (n imap bvec nb l2b llist need-ubnd need-ptr60 need-cfi erefs crefs).
func xavIndexFn(insts []any) []any {
	res := xavIndexFnLoop(insts, 0, 0, 0, nil, nil, map[any]any{}, nil, 0, nil, nil)
	return []any{
		nth(0, res),
		alApply(vec, insts),
		nth(1, res),
		nth(2, res),
		nth(3, res),
		nth(4, res),
		nth(5, res),
		nth(6, res),
		nth(7, res),
		nth(8, res),
		nth(9, res),
	}
}

// Check if jmp-r at last-idx is a case jump-table dispatch:
// Pattern: (15 base "...Lctbl_<tid>") followed by (44 dst base idx) followed by (60 dst)
// Returns jump-table label string or nil
func xavJtblLabelAt(imap XaiInstVec, startIdx int64, lastIdx int64, dstReg int64) any {
	if (alWrap((lastIdx - startIdx)) < 2) {
		return nil
	} else {
		i1 := alAt(imap, alWrap((lastIdx - 1)))
		i2 := alAt(imap, alWrap((lastIdx - 2)))
		if ((alHead(i1) == 44) &&
			(xavI1(i1) == dstReg) &&
			(alHead(i2) == 15) &&
			(xavI1(i2) == xavI2(i1)) &&
			stringp(xavI2(i2)) &&
			alTruthy(xavStrContainsP(xavI2(i2), ".Lctbl_"))) {
			return xavI2(i2)
		} else {
			return nil
		}
	}
}

// Given tlbl = "<pfx>.Lctbl_<tid>", collect all local block IDs matching "<pfx>.Lcta_<tid>_" or "<pfx>.Lctd_<tid>"
func xavCollectJtblSuccsLoop(llist []any, armPfx string, defLbl string, l2b XaiStrIntMap, acc XaiIntList) XaiIntList {
	if (llist == nil) {
		return acc
	} else {
		lbl := alHead(llist)
		if (stringp(lbl) && (alTruthy(xavStrStartsWithP(lbl, armPfx)) || alEqual(lbl, defLbl))) {
			b := alGet(l2b, xavLblKey(lbl))
			return xavCollectJtblSuccsLoop(alTail(llist), armPfx, defLbl, l2b, alCons(b, acc))
		} else {
			return xavCollectJtblSuccsLoop(alTail(llist), armPfx, defLbl, l2b, acc)
		}
	}
}

// Resolve a case jump-table label (.Lctbl_<tid>) to all matching local arm (.Lcta_) and default (.Lctd_) blocks.
func xavJtblSuccs(tlbl string, llist []any, l2b XaiStrIntMap) XaiIntList {
	pos := stringFind(tlbl, ".Lctbl_", 0)
	pfx := alSub(tlbl, 0, pos)
	tid := alSub(tlbl, alWrap((pos + 7)), alLen(tlbl))
	armPfx := alCat(pfx, ".Lcta_", tid, "_")
	defLbl := alCat(pfx, ".Lctd_", tid)
	return xavCollectJtblSuccsLoop(llist, armPfx, defLbl, l2b, nil)
}

// Compute successors of block b: (values succs is-jtbl-p fall-err)
// Rejects any reachable fallthrough off the end of a function (b == nb - 1)!
func xavBlockSuccs(b int64, nb int64, bmap XaiBlkVec, imap XaiInstVec, llist []any, l2b XaiStrIntMap, fnName string) any {
	br := alAt(bmap, b)
	s := alHead(br)
	e := alTail(br)
	lastIdx := alWrap((e - 1))
	ins := alAt(imap, lastIdx)
	op := alHead(ins)
	hasFall := (alWrap((b + 1)) < nb)
	fall := func() any { if alTruthy(hasFall) { return []any{alWrap((b + 1))} }; return nil }()
	if ((op == 7) || (op == 8)) {
		k := xavLblKey(xavI1(ins))
		if alHas(l2b, k) {
			return alValues([]any{alGet(l2b, k)}, nil, nil)
		} else {
			return alValues(nil, nil, nil)
		}
	} else if ((op == 5) || (op == 6)) {
		if (!alTruthy(hasFall)) {
			return alValues(nil, nil, alCat(fnName, "@", alStr(lastIdx), ": conditional branch falls off end of function without ret/jmp/trap"))
		} else {
			k := xavLblKey(xavI2(ins))
			if alHas(l2b, k) {
				return alValues(alCons(alGet(l2b, k), fall), nil, nil)
			} else {
				return alValues(fall, nil, nil)
			}
		}
	} else if (op == 21) {
		return alValues(nil, nil, nil)
	} else if (op == 60) {
		tlbl := xavJtblLabelAt(imap, s, lastIdx, xavI1(ins))
		if (tlbl == nil) {
			return alValues(nil, nil, nil)
		} else {
			js := xavJtblSuccs(tlbl, llist, l2b)
			if (js == nil) {
				return alValues(nil, nil, nil)
			} else {
				return alValues(js, true, nil)
			}
		}
	} else if ((op == 9) && alTruthy(xavTrapLabelP(xavI1(ins)))) {
		return alValues(nil, nil, nil)
	} else {
		if (!alTruthy(hasFall)) {
			return alValues(nil, nil, alCat(fnName, "@", alStr(lastIdx), ": control falls off end of function without ret/jmp/trap"))
		} else {
			return alValues(fall, nil, nil)
		}
	}
}

// Rows `(KEY PRED (add EDGE ...) (remove EDGE ...))`: KEY an AIR-L op or terminator, or `(fn KIND)` for a
// function-level emission owned by no occurrence; PRED names the backend predicate under which the row applies.
func xavX64LowerEdges() []any {
	return []any{
		[]any{
			"l.sdiv",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_div_zero"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.udiv",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_div_zero"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.srem",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_div_zero"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.urem",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_div_zero"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.alloc",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_alloc"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.alloc.fill",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_alloc"}, []any{alSym("call"), "rt_rem_slot"}},
			[]any{alSym("remove")},
		},
		[]any{
			"l.store.wb",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_rem_slot"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.clo.new",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_alloc_clo"}, []any{alSym("call"), "rt_rem_slot"}},
			[]any{alSym("remove")},
		},
		[]any{
			"call.clo",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_call_clo"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.mv.call",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_call_clo"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.arena.enter",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_arena_enter"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.arena.exit",
			alSym("one-value"),
			[]any{alSym("add"), []any{alSym("call"), "rt_arena_exit"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.arena.exit",
			alSym("multi-value"),
			[]any{alSym("add"), []any{alSym("call"), "rt_arena_exit_mv"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.catch.enter",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_catch_depth"}},
			[]any{alSym("remove")},
		},
		[]any{
			"call.rt",
			alSym("rt-in-nursery-1x1"),
			[]any{alSym("add")},
			[]any{alSym("remove"), []any{alSym("call"), "rt_w1d_in_nursery"}},
		},
		[]any{
			"call.rt",
			alSym("rt-vec-writable-1x1"),
			[]any{alSym("add"), []any{alSym("call"), "rt_x64_wr_slow"}},
			[]any{alSym("remove"), []any{alSym("call"), "rt_w1d_vec_writable"}},
		},
		[]any{
			"call.rt",
			alSym("rt-hash-seed-0x1"),
			[]any{alSym("add")},
			[]any{alSym("remove"), []any{alSym("call"), "rt_w1d_hash_seed"}},
		},
		[]any{
			"br",
			alSym("fused-writable-probe"),
			[]any{alSym("add"), []any{alSym("call"), "rt_x64_wr_slow"}},
			[]any{
				alSym("remove"),
				[]any{alSym("call"), "rt_w1d_in_nursery"},
				[]any{alSym("call"), "rt_w1d_vec_writable"},
			},
		},
		[]any{
			"tailcall.clo",
			alSym("unguarded"),
			[]any{alSym("add"), []any{alSym("call"), "rt_call_clo"}},
			[]any{alSym("remove")},
		},
		[]any{
			"tailcall.clo",
			alSym("guarded"),
			[]any{
				alSym("add"),
				[]any{alSym("call"), "rt_call_clo"},
				[]any{alSym("tail"), "rt_tail_guard"},
				[]any{alSym("call"), "rt_tail_guard_chk"},
			},
			[]any{alSym("remove")},
		},
		[]any{
			"tailcall",
			alSym("self-unguarded"),
			[]any{alSym("add")},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall",
			alSym("guarded"),
			[]any{alSym("add"), []any{alSym("addr"), "F"}, []any{alSym("tail"), "rt_tail_guard"}},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall.u",
			alSym("self-unguarded"),
			[]any{alSym("add")},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall.u",
			alSym("guarded"),
			[]any{alSym("add"), []any{alSym("addr"), "F"}, []any{alSym("tail"), "rt_tail_guard"}},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall.rt",
			alSym("self-unguarded"),
			[]any{alSym("add")},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall.rt",
			alSym("guarded"),
			[]any{alSym("add"), []any{alSym("addr"), "F"}, []any{alSym("tail"), "rt_tail_guard"}},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"tailcall.rt",
			alSym("variadic"),
			[]any{alSym("add"), []any{alSym("call"), "F"}, []any{alSym("call"), "rt_tail_guard_chk"}},
			[]any{alSym("remove"), []any{alSym("tail"), "F"}},
		},
		[]any{
			"trap",
			alSym("type"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_type"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("pair"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_pair"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("int"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_not_num"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("i64"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_i64_val"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("bounds"),
			[]any{alSym("add"), []any{alSym("call"), "rt_prim_oob"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("arity"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_arity"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("overflow"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_i64raw_ovf"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("cap"),
			[]any{alSym("add"), []any{alSym("call"), "rt_sb_cap_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("stack"),
			[]any{alSym("add"), []any{alSym("call"), "rt_sb_stack_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("fuel"),
			[]any{alSym("add"), []any{alSym("call"), "rt_sandbox_fuel_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("oom"),
			[]any{alSym("add"), []any{alSym("call"), "rt_gc_oom"}},
			[]any{alSym("remove")},
		},
		[]any{
			"trap",
			alSym("user"),
			[]any{alSym("add"), []any{alSym("call"), "rt_b_error"}},
			[]any{alSym("remove")},
		},
		[]any{
			"unreachable",
			alSym("always"),
			[]any{alSym("add"), []any{alSym("call"), "rt_err_type"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.catch-ret",
			alSym("values-0-1"),
			[]any{alSym("add"), []any{alSym("tail"), "rt_unwind_return"}},
			[]any{alSym("remove")},
		},
		[]any{
			"h.catch-ret",
			alSym("values-n"),
			[]any{
				alSym("add"),
				[]any{alSym("cjmp"), "rt_unwind_return"},
				[]any{alSym("call"), "rt_arena_unwind_to"},
			},
			[]any{alSym("remove")},
		},
		[]any{
			[]any{alSym("fn"), alSym("prologue")},
			alSym("stack-guard"),
			[]any{alSym("add"), []any{alSym("cjmp"), "rt_sb_stack_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			[]any{alSym("fn"), alSym("prologue")},
			alSym("frame-above-i32"),
			[]any{alSym("add"), []any{alSym("tail"), "rt_sb_stack_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			[]any{alSym("fn"), alSym("prologue")},
			alSym("sandbox-fuel"),
			[]any{alSym("add"), []any{alSym("cjmp"), "rt_sandbox_fuel_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			[]any{alSym("fn"), alSym("loop-header")},
			alSym("sandbox-fuel-frameless"),
			[]any{alSym("add"), []any{alSym("cjmp"), "rt_sandbox_fuel_err"}},
			[]any{alSym("remove")},
		},
		[]any{
			[]any{alSym("fn"), alSym("loop-header")},
			alSym("sandbox-fuel-framed"),
			[]any{alSym("add"), []any{alSym("call"), "rt_sandbox_fuel_err"}},
			[]any{alSym("remove")},
		},
	}
}

// Runtime names the x86-64 selectors only compare and never emit as an edge: the syscall name table, the `nogc` /
// `nhr` / `tco-rt-ok` whitelists, the noreturn-label predicate, the stack-guard matcher, name-prefix tests and the JIT-only init.
func xavX64LowerEdgeNonEdges() []any {
	return []any{
		"rt_sigaction",
		"rt_",
		"rt_err_",
		"rt_arena_",
		"rt_fatal_str",
		"rt_prim_oob_val",
		"rt_map_get_str_range",
		"rt_ffi_memset",
		"rt_equal_bool",
		"rt_b_recv_stash_put",
		"rt_b_map_has_sym_raw",
		"rt_b_map_has_raw",
		"rt_b_map_has",
		"rt_b_map_get_sym_raw",
		"rt_b_map_get_raw",
		"rt_b_map_get_id_sub",
		"rt_b_map_get_str_sub",
		"rt_b_map_get",
		"rt_b_fx_sub",
		"rt_b_fx_mul",
		"rt_b_fx_mod",
		"rt_b_fx_div",
		"rt_b_fx_add",
		"rt_b_equal",
		"rt_w1d_strbuf_writable",
		"rt_w2s_jit_init_freeze",
		"rt_sha1_blocks_shani",
		"rt_alloc_slow",
		"rt_b_cons",
	}
}

// RW data words the lowering reads RIP-relative (CPU feature flags): data references, never code-item edges.
func xavX64LowerEdgeDataSyms() []any {
	return []any{
		"rt_has_fsgsbase",
		"rt_has_avx2_fma",
		"rt_has_f16c",
		"rt_has_sse41",
		"rt_has_avx512vl_dq",
		"rt_hash_seed",
	}
}

// True for a well-formed edge `(KIND CALLEE)` of the lowering edge table.
// local
func xavX64EdgeOkP(e any) bool {
	return (pairp(e) &&
		(xavListLen(e) == 2) &&
		stringp(nth(1, e)) &&
		(alEq(alHead(e), alSym("call")) ||
			alEq(alHead(e), alSym("tail")) ||
			alEq(alHead(e), alSym("cjmp")) ||
			alEq(alHead(e), alSym("addr"))))
}

// True when every element of `es` is a well-formed edge.
// local
func xavX64EdgesOkP(es any) bool {
	if (es == nil) {
		return true
	} else if alTruthy(xavX64EdgeOkP(alHead(es))) {
		return xavX64EdgesOkP(alTail(es))
	} else {
		return nil
	}
}

// First malformed row of the lowering edge table as a diagnostic, or "" when every row is well formed.
func xavX64LowerEdgesErr(rows []any) string {
	if (rows == nil) {
		return ""
	} else {
		r := alHead(rows)
		if (pairp(r) &&
			(xavListLen(r) == 4) &&
			(stringp(nth(0, r)) || pairp(nth(0, r))) &&
			symbolp(nth(1, r)) &&
			pairp(nth(2, r)) &&
			alEq(alHead(nth(2, r)), alSym("add")) &&
			alTruthy(xavX64EdgesOkP(alTail(nth(2, r)))) &&
			pairp(nth(3, r)) &&
			alEq(alHead(nth(3, r)), alSym("remove")) &&
			alTruthy(xavX64EdgesOkP(alTail(nth(3, r)))) &&
			(pairp(alTail(nth(2, r))) || pairp(alTail(nth(3, r))))) {
			return xavX64LowerEdgesErr(alTail(rows))
		} else {
			return alCat("malformed x86-64 lowering edge row: ", alStr(r))
		}
	}
}

// Callee names of every edge in `es` onto `acc`.
// local
func xavX64EdgeNames(es any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		return xavX64EdgeNames(alTail(es), alCons(nth(1, alHead(es)), acc))
	}
}

// Every runtime name the table accounts for (row add / remove callees, non-edges, data symbols), for the static scan.
func xavX64LowerEdgeNames(rows []any, acc any) []any {
	if (rows == nil) {
		return append(acc, xavX64LowerEdgeNonEdges(), xavX64LowerEdgeDataSyms())
	} else {
		return xavX64LowerEdgeNames(
			alTail(rows),
			xavX64EdgeNames(
				alTail(nth(2, alHead(rows))),
				xavX64EdgeNames(alTail(nth(3, alHead(rows))), acc),
			),
		)
	}
}

