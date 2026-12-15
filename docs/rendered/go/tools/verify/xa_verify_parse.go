// [Alien pure view (go) | 200 fns, 0 structs | 4 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Hygienic Result short-circuiting binder: (cons t val) continues, (cons nil err) returns early.
// macro
func xanLetOk(bnds any, body ...any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alQuasiquote(alList(alSym("progn"), alUnquoteSplice(body)))
		}
	} else {
		b := alHead(bnds)
		return alQuasiquote(alList(alSym("let"), alList(alList(alSym("res#"), alUnquote(nth(1, b)))), alList(alSym("if"), alList(alSym("null"), alList(alSym("car"), alSym("res#"))), alSym("res#"), alList(alSym("let"), alList(alList(alUnquote(alHead(b)), alList(alSym("cdr"), alSym("res#")))), alList(alSym("xan-let-ok"), alUnquote(alTail(bnds)), alUnquoteSplice(body))))))
	}
}

// Discovered pure macro (via alien-fmt --discover-macros)
// Construct a (cons nil msg) error Result by concatenating two string fragments.
// macro
func xanErrCat(a any, b any) any {
	return alQuasiquote(alList(alSym("cons"), nil, alList(alSym("cat"), alUnquote(a), alUnquote(b))))
}

// Type aliases for common native verifier container, result, and predicate shapes.
type XanStrList = []string

type XanSymList = []AlSym

type XanIntList = []int64

type XanStrMap = map[string]string

type XanStrSet = map[string]bool

type XanSymSet = map[AlSym]bool

type XanIntSet = map[int64]bool

type XanIntUSet = map[int64]bool

type XanIntAnyUMap = map[int64]any

type XanIntCntUMap = map[int64]int64

type XanAnyUMap = map[any]any

type XanStrPair = struct{ Head string; Tail string }

type XanResPair = struct{ Head bool; Tail any }

type XanRes[A any] = struct{ Head bool; Tail A }

type XanPred[A any] = func(A) bool

// Write text to stdout without duplicating a trailing newline.
// !caps: !io
func xanWriteStdout(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alAt(s, -1) == 10) {
		return print(alSub(s, 0, alWrap((n - 1))))
	} else {
		return print(s)
	}
}

// Write text to stderr, falling back to stdout if /dev/stderr is absent.
// !caps: (!io !fs-ro)
func xanWriteStderr(s string) any {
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
		return xanWriteStdout(s)
	}
}

// Print a formatted alien-verify CLI error to stderr and return exit code 1.
// !caps: (!io !fs-ro)
func xanErr(msg string) int64 {
	xanWriteStderr(alCat("alien-verify: error: ", msg, "\n"))
	return 1
}

// Tail-recursively prepend reversed list elements onto a tail without stack growth.
func xanRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xanRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Concatenate two lists in O(n) via tail-recursive reverse-append.
func xanAppendFast[A any](xs []A, ys []A) []A {
	return xanRevAppend(reverse(xs), ys)
}

// Tail-recursively verify that every element of a list satisfies a predicate function.
func xanListAllP[A any](pred XanPred[A], xs []A) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xanListAllP(pred, alTail(xs))
	} else {
		return nil
	}
}

// Tail-recursively check whether some element of a list satisfies a predicate function.
func xanListAnyP[A any](pred XanPred[A], xs []A) bool {
	if (xs == nil) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xanListAnyP(pred, alTail(xs))
	}
}

// Tail-recursively transform each list element through a pure function into a reversed accumulator.
func xanListMapRev[A any, B any](f func(A) B, xs []A, acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xanListMapRev(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Map a pure function over a list in linear time preserving element order.
func xanListMap[A any, B any](f func(A) B, xs []A) []B {
	return xanListMapRev(f, xs, nil)
}

// Tail-recursive proper-list length counter returning -1 on improper/dotted lists.
func xanProperListLenLoop(xs any, acc int64) int64 {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		return xanProperListLenLoop(alTail(xs), alWrap((acc + 1)))
	} else {
		return -1
	}
}

// Return the length of a proper list, or -1 if improper/dotted.
func xanProperListLen(xs any) int64 {
	return xanProperListLenLoop(xs, 0)
}

// Return true if a value is a proper nil-terminated list.
func xanProperListP(xs any) bool {
	return (xanProperListLen(xs) >= 0)
}

// Verify that every element of a proper list is a symbol.
func xanAllSymbolsP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && symbolp(alHead(xs))) {
		return xanAllSymbolsP(alTail(xs))
	} else {
		return nil
	}
}

// Validate the 5-element shape, non-boolean symbol name, and variable list of a law/verify-theorem form.
func xanLawFormValidP(f any) any {
	return alAnd(
		(xanProperListLen(f) == 5),
		func() any {
			return alAnd(xanNameSymP(alHead(alTail(f))), func() any { return xanAllSymbolsP(nth(2, f)) })
		},
	)
}

// Compute exact BigInt absolute value for GCD and linear-combination weights.
func xanAbs(n any) any {
	if (n < 0) {
		return (0 - n)
	} else {
		return n
	}
}

// Euclidean GCD loop over non-negative exact BigInts for Chvatal-Gomory cuts.
func xanGcdLoop(a any, b any) any {
	if (b == 0) {
		return a
	} else {
		return xanGcdLoop(b, alMod(a, b))
	}
}

// Exact ceiling division for d > 0 using Alien's exact floor division / and mod
func xanCeilDiv(a any, d any) any {
	q := alDiv(a, d)
	r := alMod(a, d)
	if (r == 0) {
		return q
	} else {
		return (q + 1)
	}
}

// Return true if a filesystem path exists and is a regular file (S_IFREG), failing closed on stat errors (ELOOP/EACCES).
// !caps: (!fs-ro !try)
func xanRegularFileP(path string) bool {
	r := xaTry(
		func() any {
			return sysStat(path)
		},
	)
	if (!(vecp(r) && alEq(alAt(r, 0), alSym("ok")))) {
		return nil
	} else {
		st := alAt(r, 1)
		return ((!(st == nil)) && (!(alTruthy(nth(3, st)))) && ((nth(2, st) & 61440) == 32768))
	}
}

// Format a nanosecond duration as milliseconds with one decimal place.
func xanFormatMs(dtNs any) string {
	safeDt := func() any { if (dtNs < 0) { return 0 }; return dtNs }()
	tenths := alDiv((safeDt + 50000), 100000)
	whole := alDiv(tenths, 10)
	frac := alMod(tenths, 10)
	return alCat(alStr(whole), ".", alStr(frac))
}

// Recognize a literal byte prefix without an interpreted per-byte loop.
func xanStrStartsWithP(s string, pfx string) bool {
	return stringEqAt(s, 0, pfx)
}

// Return true if a literal byte substring is present.
func xanStrContainsP(hay string, needle string) bool {
	return (stringFind(hay, needle, 0) >= 0)
}

// Escape quotes, backslashes, and control characters for --json diagnostic output.
func xanJsonEscLoop(s string, i int64, n int64, acc XanStrList) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return xanJsonEscLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(func() any {
				if (c == 34) {
					return "\\\""
				} else if (c == 92) {
					return "\\\\"
				} else if (c == 10) {
					return "\\n"
				} else if (c == 13) {
					return "\\r"
				} else if (c == 9) {
					return "\\t"
				} else if (c < 32) {
					return " "
				} else {
					return stringRef(s, i)
				}
			}(), acc),
		)
	}
}

// Format a string as a JSON-escaped double-quoted string literal.
func xanJsonStr(s string) string {
	return alCat("\"", xanJsonEscLoop(s, 0, alLen(s), nil), "\"")
}

// Convert vector elements from high to low index into a list.
func xanVecToListLoop[A any](v []A, i int64, acc []A) []A {
	if (i < 0) {
		return acc
	} else {
		return xanVecToListLoop(v, alWrap((i - 1)), alCons(alAt(v, i), acc))
	}
}

// Convert a vector literal into a list for AST scanning.
func xanVecToList[A any](v []A) []A {
	return xanVecToListLoop(v, alWrap((alLen(v) - 1)), nil)
}

// Runtime exact domain bounds (matching compiled Alien runtime & xa_lean)
func xanFxMin() any {
	return (0 - 1152921504606846976)
}

// Return Alien's maximum signed 61-bit tagged fixnum (2^60 - 1).
func xanFxMax() any {
	return 1152921504606846975
}

// Return the minimum signed 64-bit integer (-2^63) for raw struct fields and packed i64 lanes.
func xanI64RawMin() any {
	return (0 - alBigInt("9223372036854775808"))
}

// Return the maximum signed 64-bit integer (2^63 - 1) for raw struct fields and packed i64 lanes.
func xanI64RawMax() any {
	return 9223372036854775807
}

// Return the maximum sound runtime container length bound (2^47).
func xanVlenMax() any {
	return 140737488355328
}

// True for an exact integer literal outside the signed 64-bit range, whose only source type is the
// arbitrary-precision `int` (`exint`): no `i64` annotation or `i64` impl can ever hold it.
func xanBigintLitP(v any) bool {
	return (numberp(v) && ((v > xanI64RawMax()) || (v < xanI64RawMin())))
}

// Return the minimum signed 32-bit element value (-2^31) for i32-vec bounds.
func xanI32Min() any {
	return (0 - 2147483648)
}

// Return the maximum signed 32-bit element value (2^31 - 1) for i32-vec bounds.
func xanI32Max() any {
	return 2147483647
}

// Return the runtime maximum element count cap for i64-vec and f64-vec allocations.
func xanI64vecCap() any {
	return 33554432
}

// Return the runtime maximum element count cap for i32-vec allocations.
func xanI32vecCap() any {
	return 134217724
}

// Return the runtime maximum element count cap for f32-vec allocations.
func xanF32vecCap() any {
	return 134217724
}

// Return the runtime maximum element count cap for u8-vec allocations.
func xanU8vecCap() any {
	return 268435456
}

// Return the largest length accepted in a length-indexed vector type such as (i64-vec N) or (vec T N).
func xanTylenMax() any {
	return 1048576
}

// Source reader.  The verifier MUST read a program exactly as the compiler does, so it uses pure `try-parse-lisp` (the
// compiler's own reader: `|...|` escaped symbols, string escapes, `#(..)`, quote/quasiquote chains, bare-`.` dotted tails, f64 literals,
// ASCII case folding of symbols) instead of a private re-implementation.  The earlier private tokenizer did not know `|...|`
// (so `|a b|`, `|;|` or `|"|` desynchronised it from the compiler, and a program could be verified against a different
// AST than the one compiled) and read `1.5` as a symbol.  f64 values have no faithful model in the integer/Lean encoding, so a
// float literal anywhere in the source (code or quoted data) is rejected rather than modelled (`|1.5|` is a symbol, not a
// float literal, and is accepted).
func xanHasF64P(stk []any) bool {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rest := alTail(stk)
		if f64p(x) {
			return true
		} else if pairp(x) {
			return xanHasF64P(alCons(alHead(x), alCons(alTail(x), rest)))
		} else if vecp(x) {
			return xanHasF64P(xanRevAppend(reverse(xanVecToList(x)), rest))
		} else {
			return xanHasF64P(rest)
		}
	}
}

// Push vector elements onto an explicit `(expr . depth)` worklist at depth `d1` in O(1) stack.
// local
func xanAstDepthPushVec(v any, i int64, d1 int64, stk any) any {
	if (i < 0) {
		return stk
	} else {
		return xanAstDepthPushVec(v, alWrap((i - 1)), d1, alCons(alCons(alAt(v, i), d1), stk))
	}
}

// Return true when any nested list or vector in worklist `stk` exceeds nesting depth `cap` (O(1) stack).
// local
func xanAstDepthExceedsP(stk any, cap_2 int64) bool {
	if (stk == nil) {
		return nil
	} else {
		item := alHead(stk)
		x := alHead(item)
		d := alTail(item)
		rest := alTail(stk)
		if (d > cap_2) {
			return true
		} else if pairp(x) {
			a := alHead(x)
			b := alTail(x)
			s1 := func() any { if (pairp(b) || vecp(b)) { return alCons(alCons(b, d), rest) }; return rest }()
			s2 := func() any { if (pairp(a) || vecp(a)) { return alCons(alCons(a, alWrap((d + 1))), s1) }; return s1 }()
			return xanAstDepthExceedsP(s2, cap_2)
		} else if vecp(x) {
			return xanAstDepthExceedsP(xanAstDepthPushVec(x, alWrap((alLen(x) - 1)), alWrap((d + 1)), rest), cap_2)
		} else {
			return xanAstDepthExceedsP(rest, cap_2)
		}
	}
}

// Parses Alien source with pure `try-parse-lisp` without `!try`, enforcing a 2048 AST nesting cap and rejecting f64 literals.
func xanParseLisp(src string) XanResPair {
	r := tryParseLisp(src)
	if (!(alEq(alAt(r, 0), alSym("ok")))) {
		return alCons(nil, alCat("parse error: ", alStr(alAt(r, 1))))
	} else if alTruthy(xanAstDepthExceedsP([]any{alCons(alAt(r, 1), 0)}, 2048)) {
		return alCons(nil, "parse error: AST nesting depth exceeds maximum (2048)")
	} else if alTruthy(xanHasF64P([]any{alAt(r, 1)})) {
		return alCons(nil, "float literal is not modelled by the native verifier (f64 values are unmodelled; verification fails closed)")
	} else {
		return alCons(true, alAt(r, 1))
	}
}

// Recognize mutable/linear container base types that permit a leading '!' uniqueness sigil.
func xanBangBaseP(s any) any {
	return (alEqual(s, "strbuf") ||
		alEqual(s, "vec") ||
		alEqual(s, "map") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec"))
}

// Recognize a packed vector base name that may carry a length index, as in (i64-vec N).
func xanPackedVecBaseP(s any) any {
	return (alEqual(s, "i64-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "f64-vec"))
}

// Validate the N of a length-indexed vector type: an exact non-negative integer no larger than the type-length cap.
func xanTylenLitP(x any) any {
	return (numberp(x) && (!f64p(x)) && (x >= 0) && (x <= xanTylenMax()))
}

// Map a length-indexed vector base name to the length builtin whose invariant is assumed, or nil to stay fail-closed
// (f32-vec and f64-vec carry no modelled length fact, matching the verifier's refusal to model float lanes).
func xanTylenLenOp(s any) any {
	if alEqual(s, "i64-vec") {
		return alSym("i64-vec-len")
	} else if alEqual(s, "i32-vec") {
		return alSym("i32-vec-len")
	} else if alEqual(s, "u8-vec") {
		return alSym("u8-vec-len")
	} else if (alEqual(s, "vec") || alEqual(s, "vector")) {
		return alSym("vec-len")
	} else {
		return nil
	}
}

// Strip a valid leading '!' uniqueness prefix from a container type name and lowercase it.
func xanUnbangTypeStr(sym any) any {
	s := stringDowncase(func() any { if symbolp(sym) { return alStr(sym) }; return sym }())
	if ((alLen(s) > 1) && (alAt(s, 0) == 33)) {
		base := alSub(s, 1, alLen(s))
		if alTruthy(xanBangBaseP(base)) {
			return base
		} else {
			return s
		}
	} else {
		return s
	}
}

// Recognize reserved built-in type and keyword names forbidden as type parameter or alias names.
func xanBuiltinTypeNameP(s any) any {
	return (alEqual(s, "any") ||
		alEqual(s, "val") ||
		alEqual(s, "t") ||
		alEqual(s, "nil") ||
		alEqual(s, "_") ||
		alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "integer") ||
		alEqual(s, "fixnum") ||
		alEqual(s, "num") ||
		alEqual(s, "number") ||
		alEqual(s, "f64") ||
		alEqual(s, "float") ||
		alEqual(s, "bool") ||
		alEqual(s, "boolean") ||
		alEqual(s, "str") ||
		alEqual(s, "string") ||
		alEqual(s, "sym") ||
		alEqual(s, "symbol") ||
		alEqual(s, "slice") ||
		alEqual(s, "strbuf") ||
		alEqual(s, "ext-bytes") ||
		alEqual(s, "mut-bytes") ||
		alEqual(s, "f64-vec") ||
		alEqual(s, "i64-vec") ||
		alEqual(s, "f32-vec") ||
		alEqual(s, "i32-vec") ||
		alEqual(s, "u8-vec") ||
		alEqual(s, "vec") ||
		alEqual(s, "vector") ||
		alEqual(s, "pvec") ||
		alEqual(s, "map") ||
		alEqual(s, "pid") ||
		alEqual(s, "pair") ||
		alEqual(s, "list") ||
		alEqual(s, "fn") ||
		alEqual(s, "function") ||
		alEqual(s, "?") ||
		alEqual(s, "or") ||
		alEqual(s, "&rest") ||
		alEqual(s, "tuple") ||
		alEqual(s, "future") ||
		alEqual(s, "values") ||
		alEqual(s, "struct") ||
		alEqual(s, "defstruct") ||
		alEqual(s, "data") ||
		alEqual(s, "type") ||
		alEqual(s, "module") ||
		alEqual(s, "import") ||
		alEqual(s, "export") ||
		alEqual(s, "__xan_nom"))
}

// Builtin type names a DECLARATION may not take. The Wave-T11 numeric names `num` and `number` are not
// among them: an explicit user `(struct Num ...)`, `(data Num ...)`, `(type Num i64)` or `(trait (Num a) ...)`
// shadows the builtin cleanly, exactly as the compiler, `alien-eval` and `lib/semver.aln` expect. Type
// PARAMETER positions keep using `xan-builtin-type-name-p` and so keep rejecting both names outright.
func xanDeclReservedTypeNameP(s any) bool {
	return (alTruthy(xanBuiltinTypeNameP(s)) && (!(alEqual(s, "num"))) && (!(alEqual(s, "number"))))
}

// Check whether a symbol names a built-in Alien primitive or container type.
func xanKnownPrimTypeP(sym any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := xanUnbangTypeStr(sym)
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "integer") ||
			alEqual(s, "fixnum") ||
			alEqual(s, "num") ||
			alEqual(s, "number") ||
			alEqual(s, "f64") ||
			alEqual(s, "float") ||
			alEqual(s, "bool") ||
			alEqual(s, "boolean") ||
			alEqual(s, "str") ||
			alEqual(s, "string") ||
			alEqual(s, "sym") ||
			alEqual(s, "symbol") ||
			alEqual(s, "slice") ||
			alEqual(s, "strbuf") ||
			alEqual(s, "ext-bytes") ||
			alEqual(s, "mut-bytes") ||
			alEqual(s, "f64-vec") ||
			alEqual(s, "i64-vec") ||
			alEqual(s, "f32-vec") ||
			alEqual(s, "i32-vec") ||
			alEqual(s, "u8-vec") ||
			alEqual(s, "vec") ||
			alEqual(s, "vector") ||
			alEqual(s, "pvec") ||
			alEqual(s, "map") ||
			alEqual(s, "pid") ||
			alEqual(s, "any") ||
			alEqual(s, "val") ||
			alEqual(s, "list") ||
			alEqual(s, "pair") ||
			alEqual(s, "fn") ||
			alEqual(s, "function") ||
			alEqual(s, "future"))
	}
}

// Return true if x is a bindable name: a symbol other than nil and t.
func xanNameSymP(x any) any {
	return (symbolp(x) && (!(x == nil)) && (!(alEq(x, true))))
}

// Return true if a token is the '->' return-type separator symbol.
func xanArrowSymP(x any) any {
	return (symbolp(x) && alEqual(alStr(x), "->"))
}

// Return true if a symbol begins with '!' (capability annotation or uniqueness sigil).
func xanSymBangP(x any) any {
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

// Validate a lowercased capability name against Alien's static capability set.
func xanCapNameValidP(low any) any {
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

// Recognize an effect variable (!e): '!' followed by a non-builtin-cap, non-pure, non-unique-base name.
func xanEffVarP(x any) any {
	return alAnd(
		xanNameSymP(x),
		func() any {
			return func() any {
				raw := alStr(x)
				return alAnd(
					(alLen(raw) > 1),
					func() any {
						return alAnd(
							(alAt(raw, 0) == 33),
							func() any {
								return alAnd(
									(!alTruthy(xanHasSlashP(raw))),
									func() any {
										return func() any {
											low := stringDowncase(alSub(raw, 1, alLen(raw)))
											return ((!(alEqual(low, "pure"))) &&
												(!alTruthy(xanCapNameValidP(low))) &&
												(!alTruthy(xanBangBaseP(low))))
										}()
									},
								)
							},
						)
					},
				)
			}()
		},
	)
}

// Detect whether a header token is a capability annotation (!cap or (!cap ...)).
func xanCapFormP(c0 any) any {
	return alOr(
		xanSymBangP(c0),
		func() any {
			return alAnd(pairp(c0), func() any { return xanSymBangP(alHead(c0)) })
		},
	)
}

// Parse a single capability symbol or in-scope effect variable, rejecting removed !pure and undeclared effects.
func xanParseOneCap(sym any, epSet any) any {
	if (!symbolp(sym)) {
		return xanErrCat("Unknown capability annotation: ", alStr(sym))
	} else {
		raw := alStr(sym)
		if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
			return xanErrCat("Unknown capability annotation: ", raw)
		} else {
			low := stringDowncase(alSub(raw, 1, alLen(raw)))
			if alEqual(low, "pure") {
				return alCons(nil, "Capability error: functions are pure by default; !pure is removed")
			} else if alTruthy(xanCapNameValidP(low)) {
				return alCons(true, low)
			} else if (alTruthy(xanEffVarP(sym)) && (!(epSet == nil)) && alHas(epSet, sym)) {
				return alCons(true, stringDowncase(raw))
			} else {
				return xanErrCat("Unknown capability annotation: ", raw)
			}
		}
	}
}

// Validate and format a parenthesized list of capability annotations and in-scope effect variables.
func xanParseCapListLoop(xs any, hasother any, acc any, epSet any) any {
	if (xs == nil) {
		if (hasother == nil) {
			return alCons(nil, "Unknown capability annotation: empty capability list")
		} else {
			return alCons(true, []any{alSym("effect"), nil, bytesConcat(reverse(alCons(")", acc)))})
		}
	} else if (!pairp(xs)) {
		return alCons(nil, "Unknown capability annotation: invalid capability list")
	} else {
		return xanLetOk(
			(pr(xanParseOneCap(alHead(xs), epSet)))(),
			func() any {
				sep := func() any { if (alTail(acc) == nil) { return "" }; return " " }()
				nacc := alCons(alStr(alHead(xs)), alCons(sep, acc))
				return xanParseCapListLoop(alTail(xs), true, nacc, epSet)
			}(),
		)
	}
}

// Parse a function header capability clause into (vec cap-mode cap-err cap-spec).
func xanParseFnCapSpec(c0 any, epSet any) any {
	if symbolp(c0) {
		pr := xanParseOneCap(c0, epSet)
		if (alHead(pr) == nil) {
			return []any{alSym("effect"), alTail(pr), alStr(c0)}
		} else {
			return []any{alSym("effect"), nil, alStr(c0)}
		}
	} else if (pairp(c0) && alTruthy(xanProperListP(c0))) {
		res := xanParseCapListLoop(c0, nil, []any{"("}, epSet)
		if (alHead(res) == nil) {
			return []any{alSym("effect"), alTail(res), ""}
		} else {
			return alTail(res)
		}
	} else {
		return []any{alSym("effect"), "Unknown capability annotation: invalid capability spec", ""}
	}
}

// Validate every item in a non-empty (fn (...) R (!c1 !e ...)) effect list (rejecting !pure and undeclared !e).
func xanValidFnEffListP(xs any, epSet any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else {
		c := alHead(xs)
		if (!symbolp(c)) {
			return nil
		} else {
			raw := alStr(c)
			if ((alLen(raw) < 2) || (!(alAt(raw, 0) == 33))) {
				return nil
			} else {
				low := stringDowncase(alSub(raw, 1, alLen(raw)))
				if (alTruthy(xanCapNameValidP(low)) ||
					(alTruthy(xanEffVarP(c)) && (!(epSet == nil)) && alHas(epSet, c))) {
					return xanValidFnEffListP(alTail(xs), epSet)
				} else {
					return nil
				}
			}
		}
	}
}

// Validate the 3rd effect argument of (fn (A ...) R eff): (), !pure, !cap/!e, or (!c1 !e ...).
func xanValidFnEffP(eff any, epSet any) any {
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
						xanCapNameValidP(low),
						func() any {
							return alAnd(xanEffVarP(eff), func() any { return ((!(epSet == nil)) && alHas(epSet, eff)) })
						},
					)
				},
			)
		}
	} else if (pairp(eff) && alTruthy(xanProperListP(eff))) {
		return xanValidFnEffListP(eff, epSet)
	} else {
		return nil
	}
}

// Compare two strings lexicographically by byte value for deterministic effect-set canonicalization.
func xanStrLtLoop(a any, b any, i any, na any, nb any) any {
	if ((i >= na) && (i >= nb)) {
		return nil
	} else if (i >= na) {
		return true
	} else if (i >= nb) {
		return nil
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xanStrLtLoop(a, b, alWrap((i + 1)), na, nb)
	}
}

// Insert a lowercased effect name into a strictly sorted deduplicated list.
func xanInsertStrSorted(s any, xs any) any {
	if (xs == nil) {
		return []any{s}
	} else if alEqual(s, alHead(xs)) {
		return xs
	} else if alTruthy(xanStrLtLoop(s, alHead(xs), 0, alLen(s), alLen(alHead(xs)))) {
		return alCons(s, xs)
	} else {
		return alCons(alHead(xs), xanInsertStrSorted(s, alTail(xs)))
	}
}

// Fold a list of validated effect tokens into a sorted deduplicated list of lowercased effect names.
func xanNormFnEffList(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xanNormFnEffList(alTail(xs), xanInsertStrSorted(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// Recognize the ':when' guard keyword inside match clauses.
func xanWhenKwP(x any) any {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), ":when"))
}

// Decompose a match clause into validity flag, pattern, optional :when guard, and body expressions.
func xanSplitMatchClause(cl any) any {
	if ((!pairp(cl)) || (!alTruthy(xanProperListP(cl)))) {
		return []any{nil, nil, nil, nil, nil}
	} else {
		pat := alHead(cl)
		rest := alTail(cl)
		if (pairp(rest) && alTruthy(xanWhenKwP(alHead(rest)))) {
			if (pairp(alTail(rest)) && pairp(alTail(alTail(rest)))) {
				return []any{true, pat, true, nth(1, rest), alTail(alTail(rest))}
			} else {
				return []any{nil, nil, nil, nil, nil}
			}
		} else if (rest == nil) {
			return []any{nil, nil, nil, nil, nil}
		} else {
			return []any{true, pat, nil, true, rest}
		}
	}
}

// Recognize all Alien special forms and top-level keywords that cannot be redefined or used as bare values.
func xanSpecialHeadP(op any) any {
	return alOr(xanPureSpecialP(op), func() any { return xanSpecialDeclHeadP(op) })
}

// Recognize the non-expression special heads: ->>, definition, declaration, module, and contract keywords.
// local
func xanSpecialDeclHeadP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("->>"):
		return true
	case alSym("def"):
		return true
	case alSym("defun"):
		return true
	case alSym("def-"):
		return true
	case alSym("defun-local"):
		return true
	case alSym("struct"):
		return true
	case alSym("defstruct"):
		return true
	case alSym("data"):
		return true
	case alSym("law"):
		return true
	case alSym("bidi-law"):
		return true
	case alSym("verify-theorem"):
		return true
	case alSym("module"):
		return true
	case alSym("import"):
		return true
	case alSym("export"):
		return true
	case alSym("extern-c"):
		return true
	case alSym("export-c"):
		return true
	case alSym("requires"):
		return true
	case alSym("ensures"):
		return true
	case alSym("decreases"):
		return true
	default:
		return nil
	}
}

// Recognize all top-level and module-level function definition heads.
func xanDefHeadP(hd any) any {
	return (alEq(hd, alSym("def")) ||
		alEq(hd, alSym("defun")) ||
		alEq(hd, alSym("def-")) ||
		alEq(hd, alSym("defun-local")))
}

// Recognize pure special forms permitted inside verified pure expressions.
func xanPureSpecialP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("quote"):
		return true
	case alSym("__xa_vec_lit"):
		return true
	case alSym("__xan_float"):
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
	case alSym("lambda"):
		return true
	default:
		return nil
	}
}

// Identify effectful, mutating, concurrency, dynamic-dispatch, and unmodeled float-reduction ops forbidden in pure code.
func xanImpureOpP(sym any) any {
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
			alEqual(s, "par-run") ||
			alEqual(s, "future") ||
			alEqual(s, "force") ||
			alEqual(s, "futurep") ||
			alEqual(s, "spawn-future") ||
			alEqual(s, "await") ||
			alEqual(s, "self") ||
			alEqual(s, "send") ||
			alEqual(s, "recv") ||
			alEqual(s, "recv-timeout") ||
			alEqual(s, "recv-match") ||
			alEqual(s, "monitor") ||
			alEqual(s, "demonitor") ||
			alEqual(s, "make-pid") ||
			alEqual(s, "spawn-link") ||
			alEqual(s, "spawn-monitor") ||
			alEqual(s, "trap-exit") ||
			alEqual(s, "__xa_recv_stash_take") ||
			alEqual(s, "__xa_recv_stash_put") ||
			alEqual(s, "__xa_recv_deadline") ||
			alEqual(s, "__xa_recv_mbox_raw") ||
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
			alEqual(s, "ffi-f64-dot-ptr") ||
			alEqual(s, "ffi-f64-dot-norm-ptr") ||
			alEqual(s, "ffi-alloc-buf") ||
			alEqual(s, "ffi-free-buf") ||
			alEqual(s, "ffi-state-get") ||
			alEqual(s, "ffi-state-set") ||
			alEqual(s, "ffi-secret-alloc") ||
			alEqual(s, "ffi-zeroize!") ||
			alEqual(s, "ffi-ext-bytes-wrap") ||
			alEqual(s, "mut-bytes-set-u8!") ||
			alEqual(s, "mut-bytes-set-u16!") ||
			alEqual(s, "mut-bytes-set-u32!") ||
			alEqual(s, "mut-bytes-set-i64!") ||
			alEqual(s, "mut-bytes-fill!") ||
			alEqual(s, "mut-bytes-copy-from!") ||
			alEqual(s, "mut-bytes-swizzle4!") ||
			alEqual(s, "mut-bytes-color-conv!") ||
			alEqual(s, "mut-bytes-png-unfilter-row!") ||
			alEqual(s, "mut-bytes-yuv420-to-rgba!") ||
			alEqual(s, "sys-fd-read-ptr") ||
			alEqual(s, "sys-fd-read-exact-ptr") ||
			alEqual(s, "sys-fd-write-ptr") ||
			alEqual(s, "sys-fd-read-bytes") ||
			alEqual(s, "sys-fd-write-bytes"))
	}
}

// Allowlist of pure built-in functions permitted during the static purity audit.
func xanPureBuiltinP(op any) any {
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
	case alSym("null"):
		return true
	case alSym("not"):
		return true
	case alSym("pairp"):
		return true
	case alSym("numberp"):
		return true
	case alSym("symbolp"):
		return true
	case alSym("stringp"):
		return true
	case alSym("fixnump"):
		return true
	case alSym("vecp"):
		return true
	case alSym("pvecp"):
		return true
	case alSym("mapp"):
		return true
	case alSym("pidp"):
		return true
	case alSym("f64p"):
		return true
	case alSym("slicep"):
		return true
	case alSym("strbufp"):
		return true
	case alSym("ext-bytes-p"):
		return true
	case alSym("mut-bytes-p"):
		return true
	case alSym("functionp"):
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
	case alSym("vec-make"):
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
	case alSym("pvec-empty"):
		return true
	case alSym("pvec-len"):
		return true
	case alSym("pvec-ref"):
		return true
	case alSym("pvec-set"):
		return true
	case alSym("pvec-push"):
		return true
	case alSym("pvec-get-or"):
		return true
	case alSym("list-head-or"):
		return true
	case alSym("try-parse-lisp"):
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
	case alSym("f64"):
		return true
	case alSym("len"):
		return true
	case alSym("at"):
		return true
	default:
		return nil
	}
}

// Reserve the native byte and word primitives without treating them as proved or exempting their range checks.
func xanReservedOpP(sym any) any {
	return alOr(
		xanSpecialHeadP(sym),
		func() any {
			return alOr(
				xanPureBuiltinP(sym),
				func() any {
					return alOr(
						xanImpureOpP(sym),
						func() any {
							return alOr(
								alEq(sym, alSym("bytes-find-non-ascii")),
								func() any {
									return alOr(
										alEq(sym, alSym("u8-vec-copy-str")),
										func() any {
											return func() any {
												__xar_case_k := sym
												switch __xar_case_k {
												case alSym("u8-vec-copy-str-2d"), alSym("u8-vec-blit-2d"), alSym("bytes-find-html-special"), alSym("bytes-u16-at"), alSym("bytes-u56-at"), alSym("bytes-u16be-at"), alSym("bytes-u32be-at"), alSym("fxmulhi"), alSym("strbuf-push-u16!"), alSym("strbuf-push-u32!"), alSym("strbuf-push-u56!"), alSym("strbuf-push-u64!"), alSym("bytes-f64-at"), alSym("bytes-f32-at"), alSym("bytes-f64be-at"), alSym("bytes-ascii-upcase"), alSym("bytes-ascii-downcase"), alSym("bytes-xxh32"), alSym("bytes-xxh64"), alSym("bytes-xxh64-low"), alSym("strbuf-push-f64!"), alSym("strbuf-push-f32!"), alSym("vec-make"), alSym("f64->bits"), alSym("bits->f64"), alSym("f64-fma"), alSym("f32-fma"), alSym("f64-floor"), alSym("f64-ceil"), alSym("f64-trunc"), alSym("f16-bits->f32"), alSym("f32->f16-bits"), alSym("i64-popcnt"), alSym("i64-ctz"), alSym("i64-clz"), alSym("crc32-ieee-str"), alSym("crc32-ieee-u8-vec"), alSym("adler32-update"), alSym("adler32-combine"), alSym("u8-vec-u16-at"), alSym("u8-vec-u32-at"), alSym("u8-vec-u56-at"), alSym("u8-vec-set-u16"), alSym("u8-vec-set-u32"), alSym("u8-vec-set-u56"), alSym("u8-vec-copy"), alSym("u8-vec-fill"), alSym("u8-vec-eq-range"):
													return true
												default:
													return nil
												}
											}()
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

// Module name validation & flattening
// Validate the leading ASCII letter or underscore of a module-name path segment.
func xanModSegStartP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Validate subsequent characters (letter, digit, underscore, hyphen) in a module-name segment.
func xanModSegCharP(c any) any {
	return alOr(xanModSegStartP(c), func() any { return (((c >= 48) && (c <= 57)) || (c == 45)) })
}

// Validate dot-separated module name segments (up to 8 segments, no empty segments).
func xanModValidNameLoop(s any, i any, n any, segLen any, segCnt any) any {
	if (i >= n) {
		return ((segLen > 0) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			if ((segLen == 0) || (segCnt >= 8)) {
				return nil
			} else {
				return xanModValidNameLoop(s, alWrap((i + 1)), n, 0, alWrap((segCnt + 1)))
			}
		} else if (segLen == 0) {
			if alTruthy(xanModSegStartP(c)) {
				return xanModValidNameLoop(s, alWrap((i + 1)), n, 1, segCnt)
			} else {
				return nil
			}
		} else if alTruthy(xanModSegCharP(c)) {
			return xanModValidNameLoop(s, alWrap((i + 1)), n, alWrap((segLen + 1)), segCnt)
		} else {
			return nil
		}
	}
}

// Validate module name syntax (1..64 chars, valid dot-separated segments, no path traversal).
func xanModValidNameP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd((alLen(s) <= 64), func() any { return xanModValidNameLoop(s, 0, alLen(s), 0, 1) })
				},
			)
		},
	)
}

// Find the index of the final '/' byte in a symbol/module string, or -1 if none.
func xanLastSlashLoop(s any, i any, last any) any {
	if (i >= alLen(s)) {
		return last
	} else {
		return xanLastSlashLoop(
			s,
			alWrap((i + 1)),
			func() any { if (alAt(s, i) == 47) { return i }; return last }(),
		)
	}
}

// Return true if a string contains a '/' qualified-reference separator.
func xanHasSlashP(s any) any {
	return (xanLastSlashLoop(s, 0, -1) >= 0)
}

// Construct the flattened module-qualified symbol <module>__<name>.
func xanModQualSym(mname any, name any) any {
	return alSym(alCat(mname, "__", name))
}

// Fast-path check for whether a program contains any top-level module or import forms.
func xanModHasFormsP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("module")) || alEq(alHead(f), alSym("import")))) {
			return true
		} else {
			return xanModHasFormsP(alTail(forms))
		}
	}
}

// Parse a plain or parameterized struct/data/type header into (name . type-params).
func xanParseTypeHeader(hdr any) any {
	if alTruthy(xanNameSymP(hdr)) {
		return alCons(hdr, nil)
	} else if (pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) >= 2) &&
		alTruthy(xanNameSymP(alHead(hdr))) &&
		alTruthy(xanAllSymbolsP(alTail(hdr)))) {
		return hdr
	} else {
		return nil
	}
}

// Every entry of a def header's parameter list is a bare type or effect parameter, or a Wave-T9C
// `(tyvar Trait ...)` trait-constraint entry; anything else leaves the header unreadable.
func xanHdrParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if (xanHdrParamTv(alHead(ps)) == nil) {
		return nil
	} else {
		return xanHdrParamsOkP(alTail(ps))
	}
}

// Parse a plain or polymorphic def/defun/def- header into (name . type-params). Unlike a struct or data
// header, a def header may also bind a constrained type parameter, so `(mx (a Ord))` is read here.
func xanParseDefHeader(hdr any) any {
	if (symbolp(hdr) && (!(hdr == nil)) && (!(alEq(hdr, true)))) {
		return alCons(hdr, nil)
	} else if (pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))) &&
		alTruthy(xanHdrParamsOkP(alTail(hdr)))) {
		return hdr
	} else {
		return nil
	}
}

// Split a def header's parameter tail at a Wave-T15 `:where` keyword into `(cons pre post)`: `post` is nil
// without one and the `(:where c ...)` tail with one, so module flattening can read both halves.
func xanModWhereSplit(ps any, acc any) any {
	if (!pairp(ps)) {
		return alCons(reverse(acc), nil)
	} else if alEq(alHead(ps), alSym(":where")) {
		return alCons(reverse(acc), ps)
	} else {
		return xanModWhereSplit(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Read a def header that may carry a `:where` tail: `(cons hdr post)` with `hdr` the pre-`:where` header as
// xan-parse-def-header reads it (nil when unreadable) and `post` the `(:where ...)` tail or nil.
func xanModParseWhereHdr(h any) any {
	if (pairp(h) && alTruthy(xanProperListP(h))) {
		sp := xanModWhereSplit(alTail(h), nil)
		return alCons(xanParseDefHeader(func() any { if (alHead(sp) == nil) { return alHead(h) }; return alCons(alHead(h), alHead(sp)) }()), alTail(sp))
	} else {
		return alCons(xanParseDefHeader(h), nil)
	}
}

// Tail-recursively validate generic/function type parameters against builtins, sigils, slashes, and duplicates,
// admitting Wave-T9B effect binders (!e) alongside value type parameters.
func xanValidateTparamsLoop(tps any, seen any, ctx any) any {
	if (tps == nil) {
		return alCons(true, nil)
	} else {
		tp := alHead(tps)
		if ((!symbolp(tp)) || (tp == nil) || alEq(tp, true)) {
			return alCons(nil, alCat("Invalid type parameter in ", ctx, ": ", alStr(tp)))
		} else {
			raw := alStr(tp)
			low := stringDowncase(raw)
			if ((alLen(raw) > 0) && (alAt(raw, 0) == 33)) {
				if (!alTruthy(xanEffVarP(tp))) {
					return alCons(nil, alCat("Invalid effect parameter '", raw, "' in ", ctx))
				} else if alHas(seen, low) {
					return alCons(nil, alCat("Duplicate effect parameter '", low, "' in ", ctx))
				} else {
					return xanValidateTparamsLoop(alTail(tps), alPut(seen, low, true), ctx)
				}
			} else if ((alLen(raw) == 0) || alTruthy(xanHasSlashP(raw)) || alTruthy(xanBuiltinTypeNameP(low))) {
				return alCons(nil, alCat("Invalid type parameter '", raw, "' in ", ctx))
			} else if alHas(seen, low) {
				return alCons(nil, alCat("Duplicate type parameter '", low, "' in ", ctx))
			} else {
				return xanValidateTparamsLoop(alTail(tps), alPut(seen, low, true), ctx)
			}
		}
	}
}

// Validate a list of type parameter symbols for struct, data, or type alias declarations.
func xanValidateTparams(tps any, ctx any) any {
	return xanValidateTparamsLoop(tps, map[any]any{}, ctx)
}

// Build the positional effect-binder flag list of a struct/data/type header, or nil when it binds no effects.
func xanTparamEpflagsLoop(tps any, any_2 any, acc any) any {
	if (tps == nil) {
		if alTruthy(any_2) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		e := xanSymBangP(alHead(tps))
		return xanTparamEpflagsLoop(alTail(tps), alOr(any_2, func() any { return e }), alCons(e, acc))
	}
}

// Return the positional effect-binder flags of a type header so use sites can check each argument's position.
func xanTparamEpflags(tps any) any {
	return xanTparamEpflagsLoop(tps, nil, nil)
}

// Encode a declared type's arity, folding in positional effect flags only when the header binds effect parameters.
func xanTmapEntry(tps any) any {
	fl := xanTparamEpflags(tps)
	if (fl == nil) {
		return xanProperListLen(tps)
	} else {
		return alCons(xanProperListLen(tps), fl)
	}
}

// Encode a declared `data` type's arity and effect flags with a `'data` tag so type resolution can distinguish
// generic ADTs from structs, containers and type aliases before `dmap` is built.
func xanTmapEntryData(tps any) any {
	return []any{alSym("data"), xanProperListLen(tps), xanTparamEpflags(tps)}
}

// Read the declared arity of a type name whose tmap entry may be a bare count, a pair, or a tagged data vector.
func xanTmapArity(tmap any, tn any) any {
	v := alGet(tmap, tn)
	if vecp(v) {
		return alAt(v, 1)
	} else if pairp(v) {
		return alHead(v)
	} else {
		return v
	}
}

// Read the positional effect-binder flags of a declared type name, or nil when it binds only value parameters.
func xanTmapEpflags(tmap any, tn any) any {
	v := alGet(tmap, tn)
	if vecp(v) {
		return alAt(v, 2)
	} else if pairp(v) {
		return alTail(v)
	} else {
		return nil
	}
}

// True when `tn` is registered in `tmap` as a declared `data` (ADT) type.
func xanTmapDataP(tmap any, tn any) any {
	return ((!(tmap == nil)) &&
		alHas(tmap, tn) &&
		vecp(alGet(tmap, tn)) &&
		alEq(alAt(alGet(tmap, tn), 0), alSym("data")))
}

// Type variable one def-header parameter binds: a bare symbol, or the head of a Wave-T9C trait-constraint
// entry `(tyvar Trait ...)`. Anything else yields nil, which fails the header closed.
func xanHdrParamTv(p any) any {
	if symbolp(p) {
		return p
	} else if (pairp(p) &&
		alTruthy(xanProperListP(p)) &&
		(xanProperListLen(p) >= 2) &&
		symbolp(alHead(p)) &&
		alTruthy(xanAllSymbolsP(alTail(p)))) {
		return alHead(p)
	} else {
		return nil
	}
}

// Tail-recursively split and validate polymorphic function header params into value type params and !e effect params.
func xanSplitDefParamsLoop(ps any, seenTp any, seenEp any, tps any, eps any, ctx any) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(tps), reverse(eps)))
	} else {
		p := xanHdrParamTv(alHead(ps))
		if ((!symbolp(p)) || (p == nil) || alEq(p, true)) {
			return alCons(nil, alCat("Invalid parameter in ", ctx, ": ", alStr(alHead(ps))))
		} else {
			raw := alStr(p)
			low := stringDowncase(raw)
			if ((alLen(raw) > 0) && (alAt(raw, 0) == 33)) {
				if (!alTruthy(xanEffVarP(p))) {
					return alCons(nil, alCat("Invalid effect parameter '", raw, "' in ", ctx))
				} else if alHas(seenEp, low) {
					return alCons(nil, alCat("Duplicate effect parameter '", low, "' in ", ctx))
				} else {
					return xanSplitDefParamsLoop(alTail(ps), seenTp, alPut(seenEp, low, true), tps, alCons(p, eps), ctx)
				}
			} else if ((alLen(raw) == 0) || alTruthy(xanHasSlashP(raw)) || alTruthy(xanBuiltinTypeNameP(low))) {
				return alCons(nil, alCat("Invalid type parameter '", raw, "' in ", ctx))
			} else if alHas(seenTp, low) {
				return alCons(nil, alCat("Duplicate type parameter '", low, "' in ", ctx))
			} else {
				return xanSplitDefParamsLoop(alTail(ps), alPut(seenTp, low, true), seenEp, alCons(p, tps), eps, ctx)
			}
		}
	}
}

// Split and validate def/def-/defun/defun-local header parameters into (tparams . eparams).
func xanSplitDefParams(ps any, ctx any) any {
	return xanSplitDefParamsLoop(ps, map[any]any{}, map[any]any{}, nil, nil, ctx)
}

// Return true if a token is the '&rest' variadic parameter keyword.
func xanRestKwP(x any) any {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), "&rest"))
}

// Validate that an alias-expanded &rest parameter type is bare list or parameterized (list T).
func xanRestTypeValidP(ty any) any {
	if symbolp(ty) {
		return alEqual(stringDowncase(alStr(ty)), "list")
	} else if (pairp(ty) &&
		alTruthy(xanProperListP(ty)) &&
		(xanProperListLen(ty) == 2) &&
		symbolp(alHead(ty))) {
		return alEqual(stringDowncase(alStr(alHead(ty))), "list")
	} else {
		return nil
	}
}

// Parse mixed bare symbol and typed (sym T) binder items for bind/mv-let, rejecting duplicates and malformed entries.
func xanParseBindSpecsLoop(specs any, seen any, names any, hasT any, acc any, ctx any) any {
	if (specs == nil) {
		return alCons(true, []any{reverse(names), reverse(acc), hasT})
	} else {
		s := alHead(specs)
		if (alTruthy(xanNameSymP(s)) && (!alTruthy(xanRestKwP(s)))) {
			if alHas(seen, s) {
				return alCons(nil, alCat("Duplicate binder '", alStr(s), "' in ", ctx))
			} else {
				return xanParseBindSpecsLoop(
					alTail(specs),
					alPut(seen, s, true),
					alCons(s, names),
					hasT,
					alCons([]any{s, nil, nil}, acc),
					ctx,
				)
			}
		} else if (pairp(s) &&
			alTruthy(xanProperListP(s)) &&
			(xanProperListLen(s) == 2) &&
			alTruthy(xanNameSymP(alHead(s))) &&
			(!alTruthy(xanRestKwP(alHead(s))))) {
			nm := alHead(s)
			ty := alHead(alTail(s))
			if alHas(seen, nm) {
				return alCons(nil, alCat("Duplicate binder '", alStr(nm), "' in ", ctx))
			} else {
				return xanParseBindSpecsLoop(
					alTail(specs),
					alPut(seen, nm, true),
					alCons(nm, names),
					true,
					alCons([]any{nm, true, ty}, acc),
					ctx,
				)
			}
		} else {
			return alCons(nil, alCat("Malformed binder in ", ctx, ": ", alStr(s)))
		}
	}
}

// Parse a non-empty bind/mv-let binder list into (vec names parsed-specs has-typed).
func xanParseBindSpecs(specs any, ctx any) any {
	if ((!alTruthy(xanProperListP(specs))) || (specs == nil)) {
		return alCons(nil, alCat("Malformed binder list in ", ctx))
	} else {
		return xanParseBindSpecsLoop(specs, map[any]any{}, nil, nil, nil, ctx)
	}
}

// Parse one trailing &rest lambda parameter (bare xs or typed (xs T)), rejecting duplicates and extra items.
func xanParseLambdaRest(tail any, seen any, names any, hasT any, acc any, ctx any) any {
	if ((tail == nil) || (!pairp(tail)) || (!(alTail(tail) == nil))) {
		return alCons(nil, alCat("Malformed &rest parameter in ", ctx, ": expected exactly one trailing parameter"))
	} else {
		p := alHead(tail)
		if (alTruthy(xanNameSymP(p)) && (!alTruthy(xanRestKwP(p)))) {
			if alHas(seen, p) {
				return alCons(nil, alCat("Duplicate lambda parameter '", alStr(p), "' in ", ctx))
			} else {
				return alCons(true, []any{reverse(alCons(p, names)), reverse(acc), hasT, true, []any{p, nil, nil}})
			}
		} else if (pairp(p) &&
			alTruthy(xanProperListP(p)) &&
			(xanProperListLen(p) == 2) &&
			alTruthy(xanNameSymP(alHead(p))) &&
			(!alTruthy(xanRestKwP(alHead(p))))) {
			nm := alHead(p)
			ty := alHead(alTail(p))
			if alHas(seen, nm) {
				return alCons(nil, alCat("Duplicate lambda parameter '", alStr(nm), "' in ", ctx))
			} else {
				return alCons(true, []any{reverse(alCons(nm, names)), reverse(acc), true, true, []any{nm, true, ty}})
			}
		} else {
			return alCons(nil, alCat("Malformed &rest lambda parameter in ", ctx, ": ", alStr(p)))
		}
	}
}

// Parse mixed bare symbol, typed (sym T), and trailing &rest lambda params into (vec pnames pspecs has-typed has-rest rest-spec).
func xanParseLambdaParamsLoop(ps any, seen any, names any, hasT any, acc any, ctx any) any {
	if (ps == nil) {
		return alCons(true, []any{reverse(names), reverse(acc), hasT, nil, nil})
	} else {
		p := alHead(ps)
		if alTruthy(xanRestKwP(p)) {
			return xanParseLambdaRest(alTail(ps), seen, names, hasT, acc, ctx)
		} else if alTruthy(xanNameSymP(p)) {
			if alHas(seen, p) {
				return alCons(nil, alCat("Duplicate lambda parameter '", alStr(p), "' in ", ctx))
			} else {
				return xanParseLambdaParamsLoop(
					alTail(ps),
					alPut(seen, p, true),
					alCons(p, names),
					hasT,
					alCons([]any{p, nil, nil}, acc),
					ctx,
				)
			}
		} else if (pairp(p) &&
			alTruthy(xanProperListP(p)) &&
			(xanProperListLen(p) == 2) &&
			alTruthy(xanNameSymP(alHead(p))) &&
			(!alTruthy(xanRestKwP(alHead(p))))) {
			nm := alHead(p)
			ty := alHead(alTail(p))
			if alHas(seen, nm) {
				return alCons(nil, alCat("Duplicate lambda parameter '", alStr(nm), "' in ", ctx))
			} else {
				return xanParseLambdaParamsLoop(
					alTail(ps),
					alPut(seen, nm, true),
					alCons(nm, names),
					true,
					alCons([]any{nm, true, ty}, acc),
					ctx,
				)
			}
		} else {
			return alCons(nil, alCat("Malformed lambda parameter in ", ctx, ": ", alStr(p)))
		}
	}
}

// Parse (lambda params [-> RetType] body...) into (vec pnames pspecs has-typed has-ret ret-ty body has-rest rest-spec).
func xanSplitLambda(expr any, ctx any) any {
	if ((!pairp(expr)) ||
		(!alTruthy(xanProperListP(expr))) ||
		(xanProperListLen(expr) < 3) ||
		(!alTruthy(xanProperListP(alHead(alTail(expr)))))) {
		return alCons(nil, alCat("Malformed lambda in ", ctx))
	} else {
		return xanLetOk(
			(pv(xanParseLambdaParamsLoop(alHead(alTail(expr)), map[any]any{}, nil, nil, nil, ctx)))(),
			func() any {
				rest := alTail(alTail(expr))
				if (pairp(rest) && alTruthy(xanArrowSymP(alHead(rest)))) {
					if ((!pairp(alTail(rest))) || (!pairp(alTail(alTail(rest))))) {
						return alCons(nil, alCat("Malformed lambda return annotation or empty body in ", ctx))
					} else {
						return alCons(true, []any{
							alAt(pv, 0),
							alAt(pv, 1),
							alAt(pv, 2),
							true,
							alHead(alTail(rest)),
							alTail(alTail(rest)),
							alAt(pv, 3),
							alAt(pv, 4),
						})
					}
				} else if (rest == nil) {
					return alCons(nil, alCat("Empty lambda body in ", ctx))
				} else {
					return alCons(true, []any{alAt(pv, 0), alAt(pv, 1), alAt(pv, 2), nil, nil, rest, alAt(pv, 3), alAt(pv, 4)})
				}
			}(),
		)
	}
}

// Non-failing extractor collecting bound symbol names from mixed bare, typed (sym T), and &rest binder lists.
func xanExtractBinderNames(specs any, acc any) any {
	if (!pairp(specs)) {
		return reverse(acc)
	} else if alTruthy(xanRestKwP(alHead(specs))) {
		return xanExtractBinderNames(alTail(specs), acc)
	} else if symbolp(alHead(specs)) {
		return xanExtractBinderNames(alTail(specs), alCons(alHead(specs), acc))
	} else if (pairp(alHead(specs)) && symbolp(alHead(alHead(specs)))) {
		return xanExtractBinderNames(alTail(specs), alCons(alHead(alHead(specs)), acc))
	} else {
		return xanExtractBinderNames(alTail(specs), acc)
	}
}

// Register module-local struct field accessors and updaters while forbidding builtin shadowing.
func xanModAddStructNames(nstr any, fields any, defmap any) any {
	if (fields == nil) {
		return alCons(true, defmap)
	} else {
		f0 := alHead(fields)
		fsym := func() any { if pairp(f0) { return alHead(f0) }; return f0 }()
		if ((!symbolp(fsym)) || (fsym == nil) || alEq(fsym, true) || alTruthy(xanHasSlashP(alStr(fsym)))) {
			return xanErrCat("Module error: invalid struct field in ", nstr)
		} else {
			fnm := stringDowncase(alStr(fsym))
			getNm := alCat(nstr, "-", fnm)
			withNm := alCat(nstr, "-with-", fnm)
			if (alTruthy(xanReservedOpP(alSym(getNm))) || alTruthy(xanReservedOpP(alSym(withNm)))) {
				return xanErrCat("Module error: struct accessor/updater shadows builtin in ", nstr)
			} else {
				d1 := alPut(defmap, getNm, true)
				d2 := alPut(d1, withNm, true)
				return xanModAddStructNames(nstr, alTail(fields), d2)
			}
		}
	}
}

// Register module-local ADT variant field accessors while forbidding builtin shadowing.
func xanModAddDataVarFields(vn any, fspecs any, defmap any) any {
	if (fspecs == nil) {
		return alCons(true, defmap)
	} else {
		f0 := alHead(fspecs)
		fsym := func() any { if pairp(f0) { return alHead(f0) }; return f0 }()
		if ((!symbolp(fsym)) || (fsym == nil) || alEq(fsym, true) || alTruthy(xanHasSlashP(alStr(fsym)))) {
			return xanErrCat("Module error: invalid field in variant ", vn)
		} else {
			accNm := alCat(vn, "-", stringDowncase(alStr(fsym)))
			if alTruthy(xanReservedOpP(alSym(accNm))) {
				return alCons(nil, alCat("Module error: variant accessor '", accNm, "' shadows builtin"))
			} else {
				return xanModAddDataVarFields(vn, alTail(fspecs), alPut(defmap, accNm, true))
			}
		}
	}
}

// Register module-local ADT variant constructors, predicates, and nullary/ctor tags.
func xanModAddDataVars(tname any, vars any, defmap any, adtset any) any {
	if (vars == nil) {
		return alCons(true, alCons(defmap, adtset))
	} else {
		v := alHead(vars)
		vsym := func() any {
			if symbolp(v) {
				return v
			} else if pairp(v) {
				return alHead(v)
			} else {
				return nil
			}
		}()
		if ((!symbolp(vsym)) || (vsym == nil) || alEq(vsym, true) || alTruthy(xanHasSlashP(alStr(vsym)))) {
			return xanErrCat("Module error: invalid variant in ", tname)
		} else {
			vn := stringDowncase(alStr(vsym))
			fspecs := func() any {
				if symbolp(v) {
					return nil
				} else if alTruthy(xanProperListP(alTail(v))) {
					return alTail(v)
				} else {
					return nil
				}
			}()
			if (alTruthy(xanReservedOpP(vsym)) || alTruthy(xanReservedOpP(alSym(alCat(vn, "-p"))))) {
				return alCons(nil, alCat("Module error: variant '", vn, "' shadows builtin/special op"))
			} else {
				d1 := alPut(alPut(defmap, alCat(vn, "-p"), true), vn, true)
				return xanLetOk(
					(fr(xanModAddDataVarFields(vn, fspecs, d1)))(),
					func() any {
						a1 := alPut(adtset, vn, func() any { if (fspecs == nil) { return alSym("nullary") }; return alSym("ctor") }())
						return xanModAddDataVars(tname, alTail(vars), fr, a1)
					}(),
				)
			}
		}
	}
}

// Collect and validate symbol names from an (export ...) declaration, keeping each distinct name once.
func xanModCollectExps(syms any, mname any, exps any, seen any) any {
	if (syms == nil) {
		return alCons(true, alCons(exps, seen))
	} else {
		s := alHead(syms)
		if ((!symbolp(s)) || (s == nil) || alEq(s, true) || alTruthy(xanHasSlashP(alStr(s)))) {
			return xanErrCat("Module error: invalid export in module ", mname)
		} else {
			nm := stringDowncase(alStr(s))
			if alHas(seen, nm) {
				return xanModCollectExps(alTail(syms), mname, exps, seen)
			} else {
				return xanModCollectExps(alTail(syms), mname, alCons(nm, exps), alPut(seen, nm, true))
			}
		}
	}
}

// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
func xanModAssocEntryP(e any) any {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(e))), ":type"))
}

// Lowercased name an associated type declaration `(:type Name Bound ...)` introduces into its module's type
// scope (exported and imported as `m/Name`, like the compiler); a missing, qualified or builtin name fails.
func xanModAssocName(e any, mname any) any {
	nm := func() any { if pairp(alTail(e)) { return alHead(alTail(e)) }; return nil }()
	if ((!symbolp(nm)) || (nm == nil) || alEq(nm, true) || alTruthy(xanHasSlashP(alStr(nm)))) {
		return xanErrCat("Module error: malformed associated type in module ", mname)
	} else if alTruthy(xanDeclReservedTypeNameP(stringDowncase(alStr(nm)))) {
		return alCons(nil, alCat("Module error: associated type '", stringDowncase(alStr(nm)), "' shadows a builtin type name in module ", mname))
	} else {
		return alCons(true, stringDowncase(alStr(nm)))
	}
}

// Register the names a module-scoped trait declaration introduces: the trait name itself, so an impl and a
// bound can resolve it like a type, and every method name, so a call inside the module qualifies to it.
func xanModScanTraitItems(items any, mname any, defmap any, typmap any) any {
	if (items == nil) {
		return alCons(true, alCons(defmap, typmap))
	} else if (symbolp(alHead(items)) &&
		alEqual(stringDowncase(alStr(alHead(items))), ":super") &&
		pairp(alTail(items))) {
		return xanModScanTraitItems(alTail(alTail(items)), mname, defmap, typmap)
	} else if (!(pairp(alHead(items)) &&
		alTruthy(xanProperListP(alHead(items))) &&
		symbolp(alHead(alHead(items))))) {
		return xanErrCat("Module error: malformed trait member in module ", mname)
	} else if alTruthy(xanModAssocEntryP(alHead(items))) {
		return xanLetOk(
			(an(xanModAssocName(alHead(items), mname)))(),
			xanModScanTraitItems(alTail(items), mname, defmap, alPut(typmap, an, true)),
		)
	} else {
		it := alHead(items)
		msym := func() any { if alTruthy(xanDefHeadP(alHead(it))) { return func() any { if pairp(alTail(it)) { return alHead(alTail(it)) }; return nil }() }; return alHead(it) }()
		if ((!symbolp(msym)) ||
			(msym == nil) ||
			alEq(msym, true) ||
			alTruthy(xanHasSlashP(alStr(msym))) ||
			alTruthy(xanReservedOpP(msym))) {
			return xanErrCat("Module error: invalid trait method name in module ", mname)
		} else {
			return xanModScanTraitItems(
				alTail(items),
				mname,
				alPut(defmap, stringDowncase(alStr(msym)), true),
				typmap,
			)
		}
	}
}

// True when every entry of a trait header's parameter list is a non-nil symbol; the Wave-T15 trait pass still
// checks distinctness, keywords and reserved spellings after flattening, as it does for a top-level trait.
func xanModTyvarListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!(pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEq(alHead(xs), true))))) {
		return nil
	} else {
		return xanModTyvarListP(alTail(xs))
	}
}

// Validate a module-scoped trait header and index the names it contributes to its module's scope.
func xanModScanTrait(f any, mname any, defmap any, typmap any) any {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))) &&
		(!alTruthy(xanHasSlashP(alStr(alHead(hdr))))) &&
		alTruthy(xanModTyvarListP(alTail(hdr))))) {
		return xanErrCat("Module error: malformed trait header in module ", mname)
	} else {
		tn := stringDowncase(alStr(alHead(hdr)))
		if alTruthy(xanDeclReservedTypeNameP(tn)) {
			return alCons(nil, alCat("Module error: trait '", tn, "' shadows a builtin type name in module ", mname))
		} else {
			return xanModScanTraitItems(alTail(alTail(f)), mname, defmap, alPut(typmap, tn, true))
		}
	}
}

// Scan module body -> (cons t (vec exps defmap typmap adtset imps))
func xanModScanBody(body any, mname any, exps any, expseen any, defmap any, typmap any, adtset any, imps any) any {
	if (body == nil) {
		return alCons(true, []any{reverse(exps), defmap, typmap, adtset, reverse(imps)})
	} else {
		f := alHead(body)
		if ((!pairp(f)) || (!alTruthy(xanProperListP(f))) || (!symbolp(alHead(f)))) {
			return xanErrCat("Module error: malformed form inside module ", mname)
		} else {
			hd := alHead(f)
			if alEq(hd, alSym("module")) {
				return alCons(nil, "Module error: nested modules are not allowed")
			} else if alEq(hd, alSym("import")) {
				if ((alTail(f) == nil) ||
					(!symbolp(alHead(alTail(f)))) ||
					(!alTruthy(xanModValidNameP(stringDowncase(alStr(alHead(alTail(f)))))))) {
					return xanErrCat("Module error: invalid import inside module ", mname)
				} else {
					return xanModScanBody(alTail(body), mname, exps, expseen, defmap, typmap, adtset, alCons(f, imps))
				}
			} else if alEq(hd, alSym("export")) {
				return xanLetOk(
					(er(xanModCollectExps(alTail(f), mname, exps, expseen)))(),
					xanModScanBody(alTail(body), mname, alHead(er), alTail(er), defmap, typmap, adtset, imps),
				)
			} else if alTruthy(xanDefHeadP(hd)) {
				hdr := func() any { if pairp(alTail(f)) { return alHead(xanModParseWhereHdr(alHead(alTail(f)))) }; return nil }()
				if ((xanProperListLen(f) < 4) ||
					(hdr == nil) ||
					alTruthy(xanHasSlashP(alStr(alHead(hdr)))) ||
					(!(alTruthy(xanProperListP(nth(2, f)))))) {
					return xanErrCat("Module error: invalid def in module ", mname)
				} else if alTruthy(xanReservedOpP(alHead(hdr))) {
					return alCons(nil, alCat("Module error: cannot redefine builtin/special op '", alStr(alHead(hdr)), "' in module ", mname))
				} else {
					return xanLetOk(
						(_tchk(xanSplitDefParams(alTail(hdr), alCat("def ", alStr(alHead(hdr)), " in module ", mname))))(),
						xanModScanBody(
							alTail(body),
							mname,
							exps,
							expseen,
							alPut(defmap, stringDowncase(alStr(alHead(hdr))), true),
							typmap,
							adtset,
							imps,
						),
					)
				}
			} else if alEq(hd, alSym("type")) {
				hdr := func() any { if (xanProperListLen(f) == 3) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if ((hdr == nil) ||
					alTruthy(xanHasSlashP(alStr(alHead(hdr)))) ||
					alTruthy(xanSymBangP(alHead(hdr)))) {
					return xanErrCat("Module error: invalid type alias in module ", mname)
				} else {
					tn := stringDowncase(alStr(alHead(hdr)))
					if (alTruthy(xanReservedOpP(alHead(hdr))) || alTruthy(xanDeclReservedTypeNameP(tn))) {
						return alCons(nil, alCat("Module error: type alias '", tn, "' shadows reserved/builtin name in module ", mname))
					} else {
						return xanLetOk(
							(_tchk(xanValidateTparams(alTail(hdr), alCat("type ", tn, " in module ", mname))))(),
							xanModScanBody(
								alTail(body),
								mname,
								exps,
								expseen,
								defmap,
								alPut(typmap, tn, true),
								adtset,
								imps,
							),
						)
					}
				}
			} else if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
				hdr := func() any { if pairp(alTail(f)) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if ((hdr == nil) || alTruthy(xanHasSlashP(alStr(alHead(hdr))))) {
					return xanErrCat("Module error: invalid struct in module ", mname)
				} else {
					tn := stringDowncase(alStr(alHead(hdr)))
					if (alTruthy(xanReservedOpP(alHead(hdr))) ||
						alTruthy(xanReservedOpP(alSym(alCat("make-", tn)))) ||
						alTruthy(xanReservedOpP(alSym(alCat(tn, "-p"))))) {
						return alCons(nil, alCat("Module error: struct '", tn, "' shadows builtin/special op in module ", mname))
					} else {
						return xanLetOk(
							(_tchk(xanValidateTparams(alTail(hdr), alCat("struct ", tn, " in module ", mname))))(),
							func() any {
								d0 := alPut(alPut(alPut(defmap, alCat("make-", tn), true), alCat(tn, "-p"), true), tn, true)
								return xanLetOk(
									(sr(xanModAddStructNames(tn, alTail(alTail(f)), d0)))(),
									xanModScanBody(alTail(body), mname, exps, expseen, sr, alPut(typmap, tn, true), adtset, imps),
								)
							}(),
						)
					}
				}
			} else if alEq(hd, alSym("data")) {
				hdr := func() any { if pairp(alTail(f)) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if ((hdr == nil) || alTruthy(xanHasSlashP(alStr(alHead(hdr))))) {
					return xanErrCat("Module error: invalid data in module ", mname)
				} else {
					tn := stringDowncase(alStr(alHead(hdr)))
					if (alTruthy(xanReservedOpP(alHead(hdr))) || alTruthy(xanReservedOpP(alSym(alCat(tn, "-p"))))) {
						return alCons(nil, alCat("Module error: data '", tn, "' shadows builtin/special op in module ", mname))
					} else {
						return xanLetOk(
							(_tchk(xanValidateTparams(alTail(hdr), alCat("data ", tn, " in module ", mname))))(vr(xanModAddDataVars(tn, alTail(alTail(f)), alPut(defmap, alCat(tn, "-p"), true), adtset))),
							xanModScanBody(
								alTail(body),
								mname,
								exps,
								expseen,
								alHead(vr),
								alPut(typmap, tn, true),
								alTail(vr),
								imps,
							),
						)
					}
				}
			} else if (alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")) || alEq(hd, alSym("verify-theorem"))) {
				return xanModScanBody(alTail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
			} else if alEq(hd, alSym("trait")) {
				return xanLetOk(
					(tr(xanModScanTrait(f, mname, defmap, typmap)))(),
					xanModScanBody(alTail(body), mname, exps, expseen, alHead(tr), alTail(tr), adtset, imps),
				)
			} else if alEq(hd, alSym("impl")) {
				return xanModScanBody(alTail(body), mname, exps, expseen, defmap, typmap, adtset, imps)
			} else {
				return alCons(nil, alCat("Module error: unsupported form (", alStr(hd), ") inside module ", mname))
			}
		}
	}
}

// Verify that every symbol listed in a module's export set is actually defined in that module.
func xanModVerifyExports(exps any, defmap any, typmap any, mname any) any {
	if (exps == nil) {
		return alCons(true, nil)
	} else {
		nm := alHead(exps)
		if (alHas(defmap, nm) || alHas(typmap, nm)) {
			return xanModVerifyExports(alTail(exps), defmap, typmap, mname)
		} else {
			return alCons(nil, alCat("Module error: exported name '", nm, "' not defined in module ", mname))
		}
	}
}

// Parse :as alias and :only symbol-list options on an (import ...) form.
func xanModParseImportOpts(opts any, alias any, onlys any, hasOnly any) any {
	if (opts == nil) {
		return alCons(true, []any{alias, onlys, hasOnly})
	} else {
		kw := alHead(opts)
		if (symbolp(kw) &&
			alEqual(stringDowncase(alStr(kw)), ":as") &&
			pairp(alTail(opts)) &&
			symbolp(alHead(alTail(opts))) &&
			(!alTruthy(xanHasSlashP(alStr(alHead(alTail(opts))))))) {
			return xanModParseImportOpts(
				alTail(alTail(opts)),
				stringDowncase(alStr(alHead(alTail(opts)))),
				onlys,
				hasOnly,
			)
		} else if (symbolp(kw) &&
			alEqual(stringDowncase(alStr(kw)), ":only") &&
			pairp(alTail(opts)) &&
			alTruthy(xanProperListP(alHead(alTail(opts)))) &&
			alTruthy(xanAllSymbolsP(alHead(alTail(opts))))) {
			return xanModParseImportOpts(alTail(alTail(opts)), alias, alHead(alTail(opts)), true)
		} else {
			return alCons(nil, "Module error: invalid import option")
		}
	}
}

// Convert a list of symbols or strings into a lowercased string membership map.
func xanModListToStrSet[A any](syms []A, m XanStrSet) XanStrSet {
	if (syms == nil) {
		return m
	} else {
		return xanModListToStrSet(alTail(syms), alPut(m, stringDowncase(alStr(alHead(syms))), true))
	}
}

// Verify that every symbol requested in an import's :only list is exported by the target module.
func xanModCheckOnlyExported(onlys XanSymList, expSet XanStrSet, target string) XanResPair {
	if (onlys == nil) {
		return alCons(true, nil)
	} else {
		nm := stringDowncase(alStr(alHead(onlys)))
		if alHas(expSet, nm) {
			return xanModCheckOnlyExported(alTail(onlys), expSet, target)
		} else {
			return alCons(nil, alCat("Module error: '", nm, "' is not exported by module ", target))
		}
	}
}

// Check whether an imported symbol's (module . name) origin is a nullary ADT constructor.
func xanModIsNullaryOrigP(orig any, mods any) any {
	return (pairp(orig) &&
		alHas(mods, alHead(orig)) &&
		alEq(alGet(alAt(alGet(mods, alHead(orig)), 3), alTail(orig)), alSym("nullary")))
}

// Merge a module's unqualified exports into an import environment, tracking ambiguities and nullary ADT origins.
func xanModAddUnqualExps(exps any, target any, onlySet any, hasOnly any, mods any, umap any, amb any, uorig any) any {
	if (exps == nil) {
		return []any{umap, amb, uorig}
	} else {
		nm := alHead(exps)
		if (alTruthy(hasOnly) && (!(alHas(onlySet, nm)))) {
			return xanModAddUnqualExps(alTail(exps), target, onlySet, hasOnly, mods, umap, amb, uorig)
		} else {
			q := xanModQualSym(target, nm)
			if (alHas(umap, nm) && (!(alEq(alGet(umap, nm), q)))) {
				oldO := alMapGetOr(uorig, nm, nil)
				anyNull := alOr(
					alEq(oldO, alSym("amb-null")),
					func() any {
						return alOr(
							xanModIsNullaryOrigP(oldO, mods),
							func() any {
								return xanModIsNullaryOrigP(alCons(target, nm), mods)
							},
						)
					},
				)
				uorig1 := func() any { if alTruthy(anyNull) { return alPut(uorig, nm, alSym("amb-null")) }; return alDel(uorig, nm) }()
				return xanModAddUnqualExps(
					alTail(exps),
					target,
					onlySet,
					hasOnly,
					mods,
					umap,
					alPut(amb, nm, true),
					uorig1,
				)
			} else {
				return xanModAddUnqualExps(
					alTail(exps),
					target,
					onlySet,
					hasOnly,
					mods,
					alPut(umap, nm, q),
					amb,
					alPut(uorig, nm, alCons(target, nm)),
				)
			}
		}
	}
}

// Build import resolution tables: (vec unqual-map ambig-map alias-map imported-set unqual-origin)
func xanModBuildImpenv(imps any, curMod any, mods any, umap any, amb any, amap any, iset any, uorig any) any {
	if (imps == nil) {
		return alCons(true, []any{umap, amb, amap, iset, uorig})
	} else {
		f := alHead(imps)
		target := stringDowncase(alStr(alHead(alTail(f))))
		if ((!(curMod == nil)) && alEqual(target, curMod)) {
			return alCons(nil, alCat("Module error: circular import ", curMod, " -> ", curMod))
		} else if (!(alHas(mods, target))) {
			return alCons(nil, alCat("Module error: unknown imported module '", target, "'"))
		} else {
			return xanLetOk(
				(ov(xanModParseImportOpts(alTail(alTail(f)), nil, nil, nil)))(),
				func() any {
					alias := alAt(ov, 0)
					onlys := alAt(ov, 1)
					hasOnly := alAt(ov, 2)
					minfo := alGet(mods, target)
					exps := alAt(minfo, 0)
					expset := alAt(minfo, 5)
					return xanLetOk(
						(cr(func() any { if alTruthy(hasOnly) { return xanModCheckOnlyExported(onlys, expset, target) }; return alCons(true, nil) }()))(),
						func() any {
							onlySet := func() any { if alTruthy(hasOnly) { return xanModListToStrSet(onlys, map[any]any{}) }; return map[any]any{} }()
							amap1 := func() any { if (!(alias == nil)) { return alPut(amap, alias, target) }; return amap }()
							iset1 := alPut(iset, target, true)
							if (!(alias == nil)) {
								return xanModBuildImpenv(alTail(imps), curMod, mods, umap, amb, amap1, iset1, uorig)
							} else {
								ur := xanModAddUnqualExps(exps, target, onlySet, hasOnly, mods, umap, amb, uorig)
								return xanModBuildImpenv(
									alTail(imps),
									curMod,
									mods,
									alAt(ur, 0),
									alAt(ur, 1),
									amap1,
									iset1,
									alAt(ur, 2),
								)
							}
						}(),
					)
				}(),
			)
		}
	}
}

// DFS cycle detection across modules
func xanModCycleDfs(mname any, mods any, visiting any, visited any) any {
	if alHas(visiting, mname) {
		return xanErrCat("Module error: circular import involving ", mname)
	} else if alHas(visited, mname) {
		return alCons(true, visited)
	} else {
		minfo := alGet(mods, mname)
		imps := alAt(minfo, 4)
		vis1 := alPut(visiting, mname, true)
		return xanModCycleImps(imps, mods, vis1, visited, mname)
	}
}

// Traverse a module's import edges during DFS import-cycle detection.
func xanModCycleImps(imps any, mods any, visiting any, visited any, cur any) any {
	if (imps == nil) {
		return alCons(true, alPut(visited, cur, true))
	} else {
		target := stringDowncase(alStr(alHead(alTail(alHead(imps)))))
		if (!(alHas(mods, target))) {
			return xanErrCat("Module error: unknown module ", target)
		} else {
			return xanLetOk(
				(r(xanModCycleDfs(target, mods, visiting, visited)))(),
				xanModCycleImps(alTail(imps), mods, visiting, r, cur),
			)
		}
	}
}

// Rewrite identifier in module/top-level scope
func xanModRewriteSym(sym any, curMod any, localDefs any, localTyps any, impenv any, mods any, bnd any) any {
	if ((!symbolp(sym)) || (sym == nil) || alEq(sym, true) || alHas(bnd, sym)) {
		return alCons(true, sym)
	} else {
		s := stringDowncase(alStr(sym))
		sl := xanLastSlashLoop(s, 0, -1)
		if (sl >= 0) {
			pfx := alSub(s, 0, sl)
			nm := alSub(s, alWrap((sl + 1)), alLen(s))
			amap := alAt(impenv, 2)
			iset := alAt(impenv, 3)
			target := func() any {
				if alHas(amap, pfx) {
					return alGet(amap, pfx)
				} else if alHas(iset, pfx) {
					return pfx
				} else {
					return nil
				}
			}()
			if (target == nil) {
				return alCons(nil, alCat("Module error: unimported qualified reference '", s, "'"))
			} else {
				minfo := alGet(mods, target)
				expset := alAt(minfo, 5)
				if alHas(expset, nm) {
					return alCons(true, xanModQualSym(target, nm))
				} else {
					return alCons(nil, alCat("Module error: '", nm, "' is not exported by module ", target))
				}
			}
		} else if ((!(curMod == nil)) && (alHas(localDefs, s) || alHas(localTyps, s))) {
			return alCons(true, xanModQualSym(curMod, s))
		} else if ((curMod == nil) && (alHas(localDefs, s) || alHas(localTyps, s))) {
			return alCons(true, sym)
		} else if alHas(alAt(impenv, 1), s) {
			return alCons(nil, alCat("Module error: ambiguous unqualified import '", s, "'"))
		} else if alHas(alAt(impenv, 0), s) {
			return alCons(true, alGet(alAt(impenv, 0), s))
		} else {
			return alCons(true, sym)
		}
	}
}

// Qualify user-defined type references inside a type expression during module flattening.
func xanModRwType(ty any, curMod any, localTyps any, impenv any, mods any, tparams any) any {
	if symbolp(ty) {
		if (alHas(tparams, ty) ||
			alTruthy(xanSymBangP(ty)) ||
			alTruthy(xanKnownPrimTypeP(ty)) ||
			alTruthy(func() any {
				s := stringDowncase(alStr(ty))
				return (alEqual(s, "fn") ||
					alEqual(s, "function") ||
					alEqual(s, "values") ||
					alEqual(s, "struct") ||
					alEqual(s, "?") ||
					alEqual(s, "or") ||
					alEqual(s, "nil") ||
					alEqual(s, "tuple") ||
					alEqual(s, "future") ||
					alEqual(s, "dyn") ||
					alEqual(s, "="))
			}())) {
			return alCons(true, ty)
		} else {
			return xanModRewriteSym(ty, curMod, map[any]any{}, localTyps, impenv, mods, tparams)
		}
	} else if (pairp(ty) && alTruthy(xanProperListP(ty))) {
		if (symbolp(alHead(ty)) &&
			alEqual(stringDowncase(alStr(alHead(ty))), "fn") &&
			((xanProperListLen(ty) == 3) || (xanProperListLen(ty) == 4)) &&
			alTruthy(xanProperListP(alHead(alTail(ty))))) {
			return xanLetOk(
				(pr(xanModRwTypeList(alHead(alTail(ty)), curMod, localTyps, impenv, mods, tparams, nil)))(rr(xanModRwType(nth(2, ty), curMod, localTyps, impenv, mods, tparams))),
				func() any { if (xanProperListLen(ty) == 4) { return alCons(true, []any{alHead(ty), pr, rr, nth(3, ty)}) }; return alCons(true, []any{alHead(ty), pr, rr}) }(),
			)
		} else {
			return xanModRwTypeList(ty, curMod, localTyps, impenv, mods, tparams, nil)
		}
	} else {
		return alCons(true, ty)
	}
}

// Qualify a list of type argument expressions during module flattening.
func xanModRwTypeList(xs any, curMod any, localTyps any, impenv any, mods any, tparams any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanModRwType(alHead(xs), curMod, localTyps, impenv, mods, tparams)))(),
			xanModRwTypeList(alTail(xs), curMod, localTyps, impenv, mods, tparams, alCons(r, acc)),
		)
	}
}

// Rewrite symbol references across a list of expressions in module scope.
func xanModRwExprList(xs any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanModRwExpr(alHead(xs), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(),
			xanModRwExprList(alTail(xs), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, alCons(r, acc)),
		)
	}
}

// Parse a let/let*/par-let binding LHS as either a bare symbol or a typed `(sym type)` pair, rejecting `&rest`.
func xanLetLhsParts(lhs any) any {
	if (alTruthy(xanNameSymP(lhs)) && (!alTruthy(xanRestKwP(lhs)))) {
		return alCons(lhs, nil)
	} else if (pairp(lhs) &&
		(xanProperListLen(lhs) == 2) &&
		(!(alHead(alTail(lhs)) == nil)) &&
		symbolp(alHead(lhs)) &&
		(!(alHead(lhs) == nil)) &&
		(!(alEq(alHead(lhs), true))) &&
		(!alTruthy(xanRestKwP(alHead(lhs))))) {
		return alCons(alHead(lhs), alHead(alTail(lhs)))
	} else {
		return nil
	}
}

// Rewrite let/let*/par-let binding RHSes and optional type annotations, extending the local binder mask.
func xanModRwLetBinds(binds any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, evalBnd any, bodyBnd any, seqP any, acc any) any {
	if (binds == nil) {
		return alCons(true, alCons(reverse(acc), bodyBnd))
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xanProperListLen(b) == 2)) { return xanLetLhsParts(alHead(b)) }; return nil }()
		if (lp == nil) {
			return alCons(nil, "Module error: malformed let binding")
		} else {
			return xanLetOk(
				(nlhs(
					func() any {
						if (alTail(lp) == nil) {
							return alCons(true, alHead(lp))
						} else {
							return xanLetOk(
								(nty(xanModRwType(alTail(lp), curMod, ltyps, impenv, mods, tparams)))(),
								alCons(true, []any{alHead(lp), nty}),
							)
						}
					}(),
				))(vr(xanModRwExpr(alHead(alTail(b)), curMod, ldefs, ltyps, impenv, mods, tparams, evalBnd))),
				func() any {
					nbnd := alPut(bodyBnd, alHead(lp), true)
					neval := func() any { if alTruthy(seqP) { return nbnd }; return evalBnd }()
					return xanModRwLetBinds(
						alTail(binds),
						curMod,
						ldefs,
						ltyps,
						impenv,
						mods,
						tparams,
						neval,
						nbnd,
						seqP,
						alCons([]any{nlhs, vr}, acc),
					)
				}(),
			)
		}
	}
}

// Rewrite mixed bare/typed binder lists (for bind/mv-let and lambda) in module scope.
func xanModRwTypedSpecs(pspecs any, curMod any, ltyps any, impenv any, mods any, tparams any, acc any) any {
	if (pspecs == nil) {
		return alCons(true, reverse(acc))
	} else {
		sp := alHead(pspecs)
		if alTruthy(alAt(sp, 1)) {
			return xanLetOk(
				(tr(xanModRwType(alAt(sp, 2), curMod, ltyps, impenv, mods, tparams)))(),
				xanModRwTypedSpecs(
					alTail(pspecs),
					curMod,
					ltyps,
					impenv,
					mods,
					tparams,
					alCons([]any{alAt(sp, 0), tr}, acc),
				),
			)
		} else {
			return xanModRwTypedSpecs(
				alTail(pspecs),
				curMod,
				ltyps,
				impenv,
				mods,
				tparams,
				alCons(alAt(sp, 0), acc),
			)
		}
	}
}

// Rewrite match patterns in module scope, distinguishing nullary ADT constructors from pattern variables (patterns are
// pre-normalized by `xan-mnorm-eval`, so an `else` left here is an ordinary binder).
func xanModRwPat(pat any, curMod any, ldefs any, ltyps any, impenv any, mods any, bnd any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return alCons(true, alCons(pat, bnd))
	} else if symbolp(pat) {
		if alEq(pat, alSym("_")) {
			return alCons(true, alCons(pat, bnd))
		} else {
			s := stringDowncase(alStr(pat))
			isLocNull := alAnd(
				(!(curMod == nil)),
				func() any {
					return alAnd(
						alHas(ldefs, s),
						func() any {
							return func() any {
								minfo := alGet(mods, curMod)
								return alEq(alGet(alAt(minfo, 3), s), alSym("nullary"))
							}()
						},
					)
				},
			)
			impOrig := alMapGetOr(alAt(impenv, 4), s, nil)
			if ((!alTruthy(isLocNull)) &&
				(!((!(curMod == nil)) && alHas(ldefs, s))) &&
				alEq(impOrig, alSym("amb-null"))) {
				return alCons(nil, alCat("Module error: ambiguous imported nullary ADT constructor '", s, "' in match pattern"))
			} else if (alTruthy(isLocNull) ||
				alTruthy(xanModIsNullaryOrigP(impOrig, mods)) ||
				alTruthy(xanHasSlashP(s))) {
				return xanLetOk(
					(rr(xanModRewriteSym(pat, curMod, ldefs, ltyps, impenv, mods, map[any]any{})))(),
					alCons(true, alCons(rr, bnd)),
				)
			} else {
				return alCons(true, alCons(pat, alPut(bnd, pat, true)))
			}
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat)) && symbolp(alHead(pat))) {
		hd := alHead(pat)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alCons(true, alCons(pat, bnd))
		} else if (alEq(hd, alSym("cons")) || alEq(hd, alSym("or"))) {
			return xanLetOk(
				(ar(xanModRwPatList(alTail(pat), curMod, ldefs, ltyps, impenv, mods, bnd, nil)))(),
				alCons(true, alCons(alCons(hd, alHead(ar)), alTail(ar))),
			)
		} else {
			return xanLetOk(
				(hr(xanModRewriteSym(hd, curMod, ldefs, ltyps, impenv, mods, map[any]any{})))(ar(xanModRwPatList(alTail(pat), curMod, ldefs, ltyps, impenv, mods, bnd, nil))),
				alCons(true, alCons(alCons(hr, alHead(ar)), alTail(ar))),
			)
		}
	} else {
		return alCons(true, alCons(pat, bnd))
	}
}

// Rewrite a list of nested match sub-patterns while threading newly bound pattern variables.
func xanModRwPatList(ps any, curMod any, ldefs any, ltyps any, impenv any, mods any, bnd any, acc any) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(acc), bnd))
	} else {
		return xanLetOk(
			(r(xanModRwPat(alHead(ps), curMod, ldefs, ltyps, impenv, mods, bnd)))(),
			xanModRwPatList(
				alTail(ps),
				curMod,
				ldefs,
				ltyps,
				impenv,
				mods,
				alTail(r),
				alCons(alHead(r), acc),
			),
		)
	}
}

// Rewrite match clause patterns, :when guards, and bodies in module scope.
func xanModRwMatchClauses(cls any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		sr := xanSplitMatchClause(alHead(cls))
		if (alAt(sr, 0) == nil) {
			return alCons(nil, "Module error: malformed match clause")
		} else {
			return xanLetOk(
				(pr(xanModRwPat(alAt(sr, 1), curMod, ldefs, ltyps, impenv, mods, bnd)))(
					g1(func() any { if alTruthy(alAt(sr, 2)) { return xanModRwExpr(alAt(sr, 3), curMod, ldefs, ltyps, impenv, mods, tparams, alTail(pr)) }; return alCons(true, nil) }()),
					b1(xanModRwExprList(alAt(sr, 4), curMod, ldefs, ltyps, impenv, mods, tparams, alTail(pr), nil)),
				),
				func() any {
					cl1 := func() any { if alTruthy(alAt(sr, 2)) { return alCons(alHead(pr), alCons(alSym(":when"), alCons(g1, b1))) }; return alCons(alHead(pr), b1) }()
					return xanModRwMatchClauses(
						alTail(cls),
						curMod,
						ldefs,
						ltyps,
						impenv,
						mods,
						tparams,
						bnd,
						alCons(cl1, acc),
					)
				}(),
			)
		}
	}
}

// Rewrite all test and body expressions in cond clauses within module scope.
func xanModRwCondClauses(cls any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)))) {
			return alCons(nil, "Module error: malformed cond clause")
		} else {
			return xanLetOk(
				(e1(xanModRwExprList(cl, curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil)))(),
				xanModRwCondClauses(
					alTail(cls),
					curMod,
					ldefs,
					ltyps,
					impenv,
					mods,
					tparams,
					bnd,
					alCons(e1, acc),
				),
			)
		}
	}
}

// Rewrite case branch bodies while keeping literal dispatch keys untouched.
func xanModRwCaseClauses(cls any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xanProperListP(cl)) && pairp(alTail(cl)))) {
			return alCons(nil, "Module error: malformed case clause")
		} else {
			return xanLetOk(
				(e1(xanModRwExprList(alTail(cl), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil)))(),
				xanModRwCaseClauses(
					alTail(cls),
					curMod,
					ldefs,
					ltyps,
					impenv,
					mods,
					tparams,
					bnd,
					alCons(alCons(alHead(cl), e1), acc),
				),
			)
		}
	}
}

// Rewrite an expression in module or top-level scope, resolving qualified/imported names and rejecting builtin shadowing.
func xanModRwExpr(expr any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any) any {
	if symbolp(expr) {
		return xanModRewriteSym(
			expr,
			curMod,
			ldefs,
			func() any { if (curMod == nil) { return map[any]any{} }; return ltyps }(),
			impenv,
			mods,
			bnd,
		)
	} else if (!pairp(expr)) {
		return alCons(true, expr)
	} else if (!alTruthy(xanProperListP(expr))) {
		return alCons(true, expr)
	} else {
		hd := alHead(expr)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alCons(true, expr)
		} else if (alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) {
			if ((xanProperListLen(expr) < 3) || (!alTruthy(xanProperListP(alHead(alTail(expr)))))) {
				return xanErrCat("Module error: malformed ", alStr(hd))
			} else {
				return xanLetOk(
					(br(
						xanModRwLetBinds(
							alHead(alTail(expr)),
							curMod,
							ldefs,
							ltyps,
							impenv,
							mods,
							tparams,
							bnd,
							bnd,
							alEq(hd, alSym("let*")),
							nil,
						),
					))(
						bd(
							xanModRwExprList(
								alTail(alTail(expr)),
								curMod,
								ldefs,
								ltyps,
								impenv,
								mods,
								tparams,
								alTail(br),
								nil,
							),
						),
					),
					alCons(true, alCons(hd, alCons(alHead(br), bd))),
				)
			}
		} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) && (!(alHas(bnd, hd)))) {
			if (xanProperListLen(expr) < 4) {
				return xanErrCat("Module error: malformed ", alStr(hd))
			} else {
				return xanLetOk(
					(bv(xanParseBindSpecs(alHead(alTail(expr)), alCat("module ", alStr(hd)))))(
						bs1(xanModRwTypedSpecs(alAt(bv, 1), curMod, ltyps, impenv, mods, tparams, nil)),
						p1(xanModRwExpr(nth(2, expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)),
						bd(
							xanModRwExprList(
								alTail(alTail(alTail(expr))),
								curMod,
								ldefs,
								ltyps,
								impenv,
								mods,
								tparams,
								xanModBindSyms(alAt(bv, 0), bnd),
								nil,
							),
						),
					),
					alCons(true, alCons(hd, alCons(bs1, alCons(p1, bd)))),
				)
			}
		} else if (alEq(hd, alSym("lambda")) && (!(alHas(bnd, hd)))) {
			return xanLetOk(
				(lv(xanSplitLambda(expr, "module lambda")))(
					ps1(xanModRwTypedSpecs(alAt(lv, 1), curMod, ltyps, impenv, mods, tparams, nil)),
					rps(
						func() any {
							if alTruthy(alAt(lv, 6)) {
								rsp := alAt(lv, 7)
								if alTruthy(alAt(rsp, 1)) {
									return xanLetOk(
										(rtr(xanModRwType(alAt(rsp, 2), curMod, ltyps, impenv, mods, tparams)))(),
										alCons(true, append(ps1, []any{alSym("&rest"), []any{alAt(rsp, 0), rtr}})),
									)
								} else {
									return alCons(true, append(ps1, []any{alSym("&rest"), alAt(rsp, 0)}))
								}
							} else {
								return alCons(true, ps1)
							}
						}(),
					),
					rr(func() any { if alTruthy(alAt(lv, 3)) { return xanModRwType(alAt(lv, 4), curMod, ltyps, impenv, mods, tparams) }; return alCons(true, nil) }()),
					bd(
						xanModRwExprList(
							alAt(lv, 5),
							curMod,
							ldefs,
							ltyps,
							impenv,
							mods,
							tparams,
							xanModBindSyms(alAt(lv, 0), bnd),
							nil,
						),
					),
				),
				func() any {
					tail := func() any { if alTruthy(alAt(lv, 3)) { return alCons(alSym("->"), alCons(rr, bd)) }; return bd }()
					return alCons(true, alCons(alSym("lambda"), alCons(rps, tail)))
				}(),
			)
		} else if alEq(hd, alSym("cond")) {
			return xanLetOk(
				(c1(xanModRwCondClauses(alTail(expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil)))(),
				alCons(true, alCons(alSym("cond"), c1)),
			)
		} else if alEq(hd, alSym("case")) {
			if (xanProperListLen(expr) < 2) {
				return alCons(nil, "Module error: malformed case")
			} else {
				return xanLetOk(
					(s1(xanModRwExpr(alHead(alTail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(c1(xanModRwCaseClauses(alTail(alTail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil))),
					alCons(true, alCons(alSym("case"), alCons(s1, c1))),
				)
			}
		} else if alEq(hd, alSym("match")) {
			if (xanProperListLen(expr) < 2) {
				return alCons(nil, "Module error: malformed match")
			} else {
				return xanLetOk(
					(s1(xanModRwExpr(alHead(alTail(expr)), curMod, ldefs, ltyps, impenv, mods, tparams, bnd)))(
						c1(
							xanModRwMatchClauses(
								alTail(alTail(expr)),
								curMod,
								ldefs,
								ltyps,
								impenv,
								mods,
								tparams,
								bnd,
								nil,
							),
						),
					),
					alCons(true, alCons(alSym("match"), alCons(s1, c1))),
				)
			}
		} else if (alEq(hd, alSym("pack-dyn")) && (!(alHas(bnd, hd))) && (xanProperListLen(expr) == 3)) {
			return xanLetOk(
				(sp(xanModRwType(alHead(alTail(expr)), curMod, ltyps, impenv, mods, tparams)))(v1(xanModRwExpr(nth(2, expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd))),
				alCons(true, []any{alSym("pack-dyn"), sp, v1}),
			)
		} else {
			hs := stringDowncase(alStr(hd))
			shadowRes := alAnd(
				xanReservedOpP(hd),
				func() any {
					return (((!(curMod == nil)) && alHas(ldefs, hs)) || alHas(alAt(impenv, 0), hs))
				},
			)
			if alTruthy(shadowRes) {
				return alCons(nil, alCat("Module error: cannot shadow builtin/special op '", hs, "'"))
			} else {
				return xanLetOk(
					(h1(
						func() any {
							if alTruthy(xanReservedOpP(hd)) {
								return alCons(true, hd)
							} else {
								return xanModRewriteSym(
									hd,
									curMod,
									ldefs,
									func() any { if (curMod == nil) { return map[any]any{} }; return ltyps }(),
									impenv,
									mods,
									bnd,
								)
							}
						}(),
					))(a1(xanModRwExprList(alTail(expr), curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil))),
					alCons(true, alCons(h1, a1)),
				)
			}
		}
	}
}

// Insert a list of bound local variable symbols into a lexical binder set.
func xanModBindSyms(syms any, bnd any) any {
	if (syms == nil) {
		return bnd
	} else {
		return xanModBindSyms(alTail(syms), alPut(bnd, alHead(syms), true))
	}
}

// Rewrite function parameter types and inline refinement predicates in module scope, preserving trailing &rest syntax.
func xanModRwParams(ps any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(acc), bnd))
	} else if (!pairp(ps)) {
		return alCons(nil, "Module error: malformed parameter list")
	} else {
		p := alHead(ps)
		if alTruthy(xanRestKwP(p)) {
			if ((alTail(ps) == nil) || (!pairp(alTail(ps))) || (!(alTail(alTail(ps)) == nil))) {
				return alCons(nil, "Module error: malformed &rest parameter")
			} else {
				rp := alHead(alTail(ps))
				if (alTruthy(xanNameSymP(rp)) && (!alTruthy(xanRestKwP(rp)))) {
					return alCons(true, alCons(reverse(alCons(rp, alCons(p, acc))), alPut(bnd, rp, true)))
				} else if (pairp(rp) &&
					(xanProperListLen(rp) == 2) &&
					symbolp(alHead(rp)) &&
					(!(alHead(rp) == nil)) &&
					(!(alEq(alHead(rp), true))) &&
					(!alTruthy(xanRestKwP(alHead(rp))))) {
					return xanLetOk(
						(tr(xanModRwType(alHead(alTail(rp)), curMod, ltyps, impenv, mods, tparams)))(),
						alCons(true, alCons(reverse(alCons([]any{alHead(rp), tr}, alCons(p, acc))), alPut(bnd, alHead(rp), true))),
					)
				} else if (pairp(rp) &&
					(xanProperListLen(rp) == 3) &&
					symbolp(alHead(rp)) &&
					(!(alHead(rp) == nil)) &&
					(!(alEq(alHead(rp), true))) &&
					(!alTruthy(xanRestKwP(alHead(rp))))) {
					return xanLetOk(
						(tr(xanModRwType(alHead(alTail(rp)), curMod, ltyps, impenv, mods, tparams)))(),
						func() any {
							nbnd := alPut(bnd, alHead(rp), true)
							return xanLetOk(
								(pr(xanModRwExpr(nth(2, rp), curMod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(),
								alCons(true, alCons(reverse(alCons([]any{alHead(rp), tr, pr}, alCons(p, acc))), nbnd)),
							)
						}(),
					)
				} else {
					return alCons(nil, "Module error: malformed &rest parameter")
				}
			}
		} else if symbolp(p) {
			return xanModRwParams(
				alTail(ps),
				curMod,
				ldefs,
				ltyps,
				impenv,
				mods,
				tparams,
				alPut(bnd, p, true),
				alCons(p, acc),
			)
		} else if (pairp(p) && (xanProperListLen(p) == 2) && symbolp(alHead(p))) {
			return xanLetOk(
				(tr(xanModRwType(alHead(alTail(p)), curMod, ltyps, impenv, mods, tparams)))(),
				xanModRwParams(
					alTail(ps),
					curMod,
					ldefs,
					ltyps,
					impenv,
					mods,
					tparams,
					alPut(bnd, alHead(p), true),
					alCons([]any{alHead(p), tr}, acc),
				),
			)
		} else if (pairp(p) && (xanProperListLen(p) == 3) && symbolp(alHead(p))) {
			return xanLetOk(
				(tr(xanModRwType(alHead(alTail(p)), curMod, ltyps, impenv, mods, tparams)))(),
				func() any {
					nbnd := alPut(bnd, alHead(p), true)
					return xanLetOk(
						(pr(xanModRwExpr(nth(2, p), curMod, ldefs, ltyps, impenv, mods, tparams, nbnd)))(),
						xanModRwParams(
							alTail(ps),
							curMod,
							ldefs,
							ltyps,
							impenv,
							mods,
							tparams,
							nbnd,
							alCons([]any{alHead(p), tr, pr}, acc),
						),
					)
				}(),
			)
		} else {
			return alCons(nil, "Module error: malformed parameter")
		}
	}
}

// Rewrite field type expressions in a struct declaration during module flattening.
func xanModRwStructFields(fs any, curMod any, ltyps any, impenv any, mods any, tparams any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(fs)
		if (pairp(f) && (xanProperListLen(f) == 2) && symbolp(alHead(f))) {
			return xanLetOk(
				(tr(xanModRwType(alHead(alTail(f)), curMod, ltyps, impenv, mods, tparams)))(),
				xanModRwStructFields(
					alTail(fs),
					curMod,
					ltyps,
					impenv,
					mods,
					tparams,
					alCons([]any{alHead(f), tr}, acc),
				),
			)
		} else {
			return xanModRwStructFields(alTail(fs), curMod, ltyps, impenv, mods, tparams, alCons(f, acc))
		}
	}
}

// Qualify ADT variant names and rewrite variant field types during module flattening.
func xanModRwDataVars(vs any, curMod any, ltyps any, impenv any, mods any, tparams any, acc any) any {
	if (vs == nil) {
		return alCons(true, reverse(acc))
	} else {
		v := alHead(vs)
		if symbolp(v) {
			nv := func() any { if (curMod == nil) { return v }; return xanModQualSym(curMod, stringDowncase(alStr(v))) }()
			return xanModRwDataVars(alTail(vs), curMod, ltyps, impenv, mods, tparams, alCons(nv, acc))
		} else if (pairp(v) && alTruthy(xanProperListP(v)) && symbolp(alHead(v))) {
			nv := func() any { if (curMod == nil) { return alHead(v) }; return xanModQualSym(curMod, stringDowncase(alStr(alHead(v)))) }()
			return xanLetOk(
				(fr(xanModRwStructFields(alTail(v), curMod, ltyps, impenv, mods, tparams, nil)))(),
				xanModRwDataVars(alTail(vs), curMod, ltyps, impenv, mods, tparams, alCons(alCons(nv, fr), acc)),
			)
		} else {
			return alCons(nil, "Module error: malformed data variant")
		}
	}
}

// Check whether a symbol is a type name or type constructor to disambiguate return refinements from parameterized types.
func xanModIsTypeHeadP(sym any, curMod any, ltyps any, impenv any, mods any) any {
	if (!symbolp(sym)) {
		return nil
	} else {
		s := stringDowncase(alStr(sym))
		return alOr(
			xanKnownPrimTypeP(sym),
			func() any {
				return alOr(
					alEqual(s, "fn"),
					func() any {
						return alOr(
							alEqual(s, "function"),
							func() any {
								return alOr(
									alEqual(s, "values"),
									func() any {
										return alOr(
											alEqual(s, "struct"),
											func() any {
												return alOr(
													alEqual(s, "?"),
													func() any {
														return alOr(
															alEqual(s, "tuple"),
															func() any {
																return alOr(
																	alEqual(s, "future"),
																	func() any {
																		return alOr(
																			alHas(ltyps, s),
																			func() any {
																				return alOr(
																					alAnd(
																						alHas(alAt(impenv, 4), s),
																						func() any {
																							return func() any {
																								orig := alGet(alAt(impenv, 4), s)
																								return (pairp(orig) && alHas(alAt(alGet(mods, alHead(orig)), 2), alTail(orig)))
																							}()
																						},
																					),
																					func() any {
																						return func() any {
																							sl := xanLastSlashLoop(s, 0, -1)
																							if (sl >= 0) {
																								pfx := alSub(s, 0, sl)
																								nm := alSub(s, alWrap((sl + 1)), alLen(s))
																								amap := alAt(impenv, 2)
																								iset := alAt(impenv, 3)
																								tgt := func() any {
																									if alHas(amap, pfx) {
																										return alGet(amap, pfx)
																									} else if alHas(iset, pfx) {
																										return pfx
																									} else {
																										return nil
																									}
																								}()
																								return ((!(tgt == nil)) && alHas(alAt(alGet(mods, tgt), 2), nm))
																							} else {
																								return nil
																							}
																						}()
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

// Explicit-stack walk checking whether an expression contains an unquoted value reference to 'result',
// skipping declared type heads like (Result i64 str) so ADT/type names named Result are not confused with 'result'.
func xanRetMentionsResultLoop(stk any, curMod any, ltyps any, impenv any, mods any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			if alEqual(stringDowncase(alStr(e)), "result") {
				return true
			} else {
				return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods)
			}
		} else if pairp(e) {
			hd := alHead(e)
			if (symbolp(hd) &&
				(alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float")))) {
				return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods)
			} else if (symbolp(hd) && alTruthy(xanModIsTypeHeadP(hd, curMod, ltyps, impenv, mods))) {
				return xanRetMentionsResultLoop(alCons(alTail(e), rem), curMod, ltyps, impenv, mods)
			} else {
				return xanRetMentionsResultLoop(alCons(hd, alCons(alTail(e), rem)), curMod, ltyps, impenv, mods)
			}
		} else {
			return xanRetMentionsResultLoop(rem, curMod, ltyps, impenv, mods)
		}
	}
}

// Detect whether a return-annotation subform mentions 'result' as a value, distinguishing refinements from type args.
func xanRetMentionsResultP(expr any, curMod any, ltyps any, impenv any, mods any) any {
	return xanRetMentionsResultLoop([]any{expr}, curMod, ltyps, impenv, mods)
}

// Check whether every member of an (or ...) subform looks like a type expression rather than a boolean predicate in module scope.
func xanModOrMembersTypeP(xs any, curMod any, ltyps any, impenv any, mods any, tparams any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		m := alHead(xs)
		return alAnd(
			func() any {
				if (m == nil) {
					return true
				} else if symbolp(m) {
					return alOr(alHas(tparams, m), func() any { return xanModIsTypeHeadP(m, curMod, ltyps, impenv, mods) })
				} else if (pairp(m) && alTruthy(xanProperListP(m)) && symbolp(alHead(m))) {
					if alEqual(stringDowncase(alStr(alHead(m))), "or") {
						return xanModOrTypeP(m, curMod, ltyps, impenv, mods, tparams)
					} else {
						return xanModIsTypeHeadP(alHead(m), curMod, ltyps, impenv, mods)
					}
				} else {
					return nil
				}
			}(),
			func() any {
				return xanModOrMembersTypeP(alTail(xs), curMod, ltyps, impenv, mods, tparams)
			},
		)
	} else {
		return nil
	}
}

// Return true if expr is a type-shaped (or T1 T2 ...) union rather than a boolean predicate expression.
func xanModOrTypeP(expr any, curMod any, ltyps any, impenv any, mods any, tparams any) any {
	return alAnd(
		pairp(expr),
		func() any {
			return alAnd(
				xanProperListP(expr),
				func() any {
					return alAnd(
						(xanProperListLen(expr) >= 3),
						func() any {
							return alAnd(
								symbolp(alHead(expr)),
								func() any {
									return alAnd(
										alEqual(stringDowncase(alStr(alHead(expr))), "or"),
										func() any {
											return xanModOrMembersTypeP(alTail(expr), curMod, ltyps, impenv, mods, tparams)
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

// Rewrite a return type or inline refined return spec (with 'result bound) during module flattening.
func xanModRwRetSpec(spec any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any) any {
	if (pairp(spec) &&
		(xanProperListLen(spec) == 2) &&
		pairp(alHead(alTail(spec))) &&
		(!(symbolp(alHead(spec)) &&
			alTruthy(func() any {
				s0 := stringDowncase(alStr(alHead(spec)))
				return (alEqual(s0, "?") ||
					alEqual(s0, "or") ||
					alEqual(s0, "tuple") ||
					alEqual(s0, "values") ||
					alEqual(s0, "fn") ||
					alEqual(s0, "struct"))
			}()))) &&
		(!(symbolp(alHead(spec)) &&
			alTruthy(func() any {
				s0 := stringDowncase(alStr(alHead(spec)))
				return alOr(
					alEqual(s0, "list"),
					func() any {
						return alOr(
							alEqual(s0, "vec"),
							func() any {
								return alOr(
									alEqual(s0, "pvec"),
									func() any {
										return alOr(
											alEqual(s0, "!vec"),
											func() any {
												return alOr(
													alEqual(s0, "future"),
													func() any {
														return alOr(
															alEqual(s0, "pid"),
															func() any {
																return alAnd(
																	(!alTruthy(xanKnownPrimTypeP(alHead(spec)))),
																	func() any {
																		return xanModIsTypeHeadP(alHead(spec), curMod, ltyps, impenv, mods)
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
			}()) &&
			alTruthy(xanModOrTypeP(alHead(alTail(spec)), curMod, ltyps, impenv, mods, tparams)) &&
			(!(alTruthy(xanRetMentionsResultP(alHead(alTail(spec)), curMod, ltyps, impenv, mods)))))) &&
		(alTruthy(xanRetMentionsResultP(alHead(alTail(spec)), curMod, ltyps, impenv, mods)) ||
			(!(alTruthy(xanModIsTypeHeadP(alHead(alHead(alTail(spec))), curMod, ltyps, impenv, mods)))))) {
		return xanLetOk(
			(tr(xanModRwType(alHead(spec), curMod, ltyps, impenv, mods, tparams)))(
				er(
					xanModRwExpr(
						alHead(alTail(spec)),
						curMod,
						ldefs,
						ltyps,
						impenv,
						mods,
						tparams,
						alPut(bnd, alSym("result"), true),
					),
				),
			),
			alCons(true, []any{tr, er}),
		)
	} else {
		return xanModRwType(spec, curMod, ltyps, impenv, mods, tparams)
	}
}

// Rewrite leading requires/ensures/decreases contract clauses and body expressions in module scope.
func xanModRwClausesAndBody(rest any, curMod any, ldefs any, ltyps any, impenv any, mods any, tparams any, bnd any, acc any) any {
	if (rest == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(rest)
		if (pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("requires")) ||
				alEq(alHead(f), alSym("ensures")) ||
				alEq(alHead(f), alSym("decreases")))) {
			ebnd := func() any { if alEq(alHead(f), alSym("ensures")) { return alPut(bnd, alSym("result"), true) }; return bnd }()
			return xanLetOk(
				(er(xanModRwExprList(alTail(f), curMod, ldefs, ltyps, impenv, mods, tparams, ebnd, nil)))(),
				xanModRwClausesAndBody(
					alTail(rest),
					curMod,
					ldefs,
					ltyps,
					impenv,
					mods,
					tparams,
					bnd,
					alCons(alCons(alHead(f), er), acc),
				),
			)
		} else {
			return xanLetOk(
				(br(xanModRwExprList(rest, curMod, ldefs, ltyps, impenv, mods, tparams, bnd, nil)))(),
				alCons(true, xanRevAppend(acc, br)),
			)
		}
	}
}

// Base name of a possibly `mod/name` qualified source reference: everything after the last `/`.
func xanModBaseName(s any) any {
	sl := xanLastSlashLoop(s, 0, -1)
	if (sl < 0) {
		return s
	} else {
		return alSub(s, alWrap((sl + 1)), alLen(s))
	}
}

// Module prefix a resolved trait name carries, found by stripping the trait's own base name off the
// flattened symbol. An impl's methods take that same prefix, so an impl written in one module still defines
// the methods of the trait another module declares, exactly as the shared naming contract requires.
func xanModTraitPrefix(resolved any, raw any) any {
	r := stringDowncase(alStr(resolved))
	b := xanModBaseName(stringDowncase(alStr(raw)))
	n := alLen(r)
	m := alLen(b)
	if ((n > m) && alEqual(alSub(r, alWrap((n - m)), n), b)) {
		return alSub(r, 0, alWrap((n - m)))
	} else {
		return ""
	}
}

// Qualify one list of trait names (a `:super` list or a header bound) through the module's local and
// imported scopes, so a bound written inside a module names that module's own flattened trait.
func xanModRwTraitNames(ts any, curMod any, ltyps any, impenv any, mods any, acc any) any {
	if (ts == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanModRewriteSym(alHead(ts), curMod, map[any]any{}, ltyps, impenv, mods, map[any]any{})))(),
			xanModRwTraitNames(alTail(ts), curMod, ltyps, impenv, mods, alCons(r, acc)),
		)
	}
}

// Qualify the trait names a constrained generic header binds, leaving plain type and effect parameters alone.
func xanModRwHdrParams(ps any, curMod any, ltyps any, impenv any, mods any, acc any) any {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else {
		p := alHead(ps)
		if (!(pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) >= 2) && symbolp(alHead(p)))) {
			return xanModRwHdrParams(alTail(ps), curMod, ltyps, impenv, mods, alCons(p, acc))
		} else {
			return xanLetOk(
				(trs(xanModRwTraitNames(alTail(p), curMod, ltyps, impenv, mods, nil)))(),
				xanModRwHdrParams(alTail(ps), curMod, ltyps, impenv, mods, alCons(alCons(alHead(p), trs), acc)),
			)
		}
	}
}

// Qualify the supertrait list of a `:super` option, accepting both the single `(Eq a)` and the
// `((Eq a) (Show a))` spellings so a supertrait declared in another module resolves through its import.
func xanModRwSupers(sv any, curMod any, ltyps any, impenv any, mods any) any {
	if (!(pairp(sv) && alTruthy(xanProperListP(sv)))) {
		return alCons(nil, "Module error: malformed :super list in trait")
	} else if symbolp(alHead(sv)) {
		return xanLetOk(
			(hr(xanModRewriteSym(alHead(sv), curMod, map[any]any{}, ltyps, impenv, mods, map[any]any{})))(),
			alCons(true, alCons(hr, alTail(sv))),
		)
	} else {
		return xanModRwSupersList(sv, curMod, ltyps, impenv, mods, nil)
	}
}

// Qualify each `(Trait tyvar)` entry of a multi-supertrait `:super` list.
func xanModRwSupersList(svs any, curMod any, ltyps any, impenv any, mods any, acc any) any {
	if (svs == nil) {
		return alCons(true, reverse(acc))
	} else {
		e := alHead(svs)
		if (!(pairp(e) && alTruthy(xanProperListP(e)) && symbolp(alHead(e)))) {
			return alCons(nil, "Module error: malformed :super entry in trait")
		} else {
			return xanLetOk(
				(hr(xanModRewriteSym(alHead(e), curMod, map[any]any{}, ltyps, impenv, mods, map[any]any{})))(),
				xanModRwSupersList(alTail(svs), curMod, ltyps, impenv, mods, alCons(alCons(hr, alTail(e)), acc)),
			)
		}
	}
}

// Flatten one bodyless trait method spec `(m ((x a) ...) -> R contract...)`: qualify the method name and the
// types it mentions, keeping the trait's own type variables unqualified, and rewrite its contract clauses.
func xanModRwMethodSpec(m any, curMod any, ldefs any, ltyps any, impenv any, mods any, tps any) any {
	if (!((xanProperListLen(m) >= 4) &&
		symbolp(alHead(m)) &&
		alTruthy(xanProperListP(alHead(alTail(m)))) &&
		alTruthy(xanArrowSymP(nth(2, m))))) {
		return alCons(nil, "Module error: malformed trait method spec")
	} else {
		return xanLetOk(
			(nm(xanModRewriteSym(alHead(m), curMod, ldefs, map[any]any{}, impenv, mods, map[any]any{})))(pr(xanModRwParams(alHead(alTail(m)), curMod, ldefs, ltyps, impenv, mods, tps, map[any]any{}, nil))),
			func() any {
				bnd := alTail(pr)
				tail0 := alTail(alTail(alTail(alTail(m))))
				hasCap := alAnd(pairp(tail0), func() any { return xanCapFormP(alHead(tail0)) })
				tail1 := func() any { if alTruthy(hasCap) { return alTail(tail0) }; return tail0 }()
				return xanLetOk(
					(rr(xanModRwRetSpec(nth(3, m), curMod, ldefs, ltyps, impenv, mods, tps, bnd)))(cr(xanModRwClausesAndBody(tail1, curMod, ldefs, ltyps, impenv, mods, tps, bnd, nil))),
					func() any {
						tail2 := func() any { if alTruthy(hasCap) { return alCons(alHead(tail0), cr) }; return cr }()
						return alCons(true, alCons(nm, alCons(alHead(pr), alCons(alSym("->"), alCons(rr, tail2)))))
					}(),
				)
			}(),
		)
	}
}

// Flatten one trait member carrying a body: a Wave-T11 default method `(def m ((x a) ...) -> R body...)`.
// It is rewritten like an ordinary def except that the trait's type variables stay unqualified.
func xanModRwTraitDef(d any, curMod any, ldefs any, ltyps any, impenv any, mods any, tps any, nmfx any) any {
	if (!((xanProperListLen(d) >= 4) &&
		symbolp(alHead(alTail(d))) &&
		alTruthy(xanProperListP(nth(2, d))))) {
		return alCons(nil, "Module error: malformed default trait method")
	} else {
		return xanLetOk(
			(nm(
				func() any {
					if alTruthy(xanHasSlashP(alStr(alHead(alTail(d))))) {
						return alCons(nil, alCat("Module error: an impl or trait method name may not be qualified: ", alStr(alHead(alTail(d)))))
					} else if (!(nmfx == nil)) {
						return alCons(true, alSym(alCat(nmfx, stringDowncase(alStr(alHead(alTail(d)))))))
					} else {
						return xanModRewriteSym(alHead(alTail(d)), curMod, ldefs, map[any]any{}, impenv, mods, map[any]any{})
					}
				}(),
			))(pr(xanModRwParams(nth(2, d), curMod, ldefs, ltyps, impenv, mods, tps, map[any]any{}, nil))),
			func() any {
				bnd := alTail(pr)
				rest0 := alTail(alTail(alTail(d)))
				hasRet := alAnd(
					pairp(rest0),
					func() any {
						return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
					},
				)
				rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
				hasCap := alAnd(
					pairp(rest1),
					func() any {
						return alAnd(xanCapFormP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
					},
				)
				rest2 := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
				return xanLetOk(
					(rr(func() any { if alTruthy(hasRet) { return xanModRwRetSpec(alHead(alTail(rest0)), curMod, ldefs, ltyps, impenv, mods, tps, bnd) }; return alCons(true, nil) }()))(br(xanModRwClausesAndBody(rest2, curMod, ldefs, ltyps, impenv, mods, tps, bnd, nil))),
					func() any {
						br2 := func() any { if alTruthy(hasCap) { return alCons(alHead(rest1), br) }; return br }()
						return alCons(true, alCons(alHead(d), alCons(nm, alCons(alHead(pr), func() any { if alTruthy(hasRet) { return alCons(alSym("->"), alCons(rr, br2)) }; return br2 }()))))
					}(),
				)
			}(),
		)
	}
}

// Flatten every member of a trait declaration in order: `:super` options, bodyless method specs and
// Wave-T11 default methods. An unreadable member fails the module closed rather than passing through.
func xanModRwTraitItems(items any, curMod any, ldefs any, ltyps any, impenv any, mods any, tps any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else if (symbolp(alHead(items)) &&
		alEqual(stringDowncase(alStr(alHead(items))), ":super") &&
		pairp(alTail(items))) {
		return xanLetOk(
			(sr(xanModRwSupers(alHead(alTail(items)), curMod, ltyps, impenv, mods)))(),
			xanModRwTraitItems(
				alTail(alTail(items)),
				curMod,
				ldefs,
				ltyps,
				impenv,
				mods,
				tps,
				alCons(sr, alCons(alHead(items), acc)),
			),
		)
	} else if (!(pairp(alHead(items)) &&
		alTruthy(xanProperListP(alHead(items))) &&
		symbolp(alHead(alHead(items))))) {
		return alCons(nil, "Module error: malformed trait member")
	} else if alTruthy(xanModAssocEntryP(alHead(items))) {
		return xanLetOk(
			(ar(xanModRwAssocDecl(alHead(items), curMod, ltyps, impenv, mods)))(),
			xanModRwTraitItems(alTail(items), curMod, ldefs, ltyps, impenv, mods, tps, alCons(ar, acc)),
		)
	} else if alTruthy(xanDefHeadP(alHead(alHead(items)))) {
		return xanLetOk(
			(dr(xanModRwTraitDef(alHead(items), curMod, ldefs, ltyps, impenv, mods, tps, nil)))(),
			xanModRwTraitItems(alTail(items), curMod, ldefs, ltyps, impenv, mods, tps, alCons(dr, acc)),
		)
	} else {
		return xanLetOk(
			(sr(xanModRwMethodSpec(alHead(items), curMod, ldefs, ltyps, impenv, mods, tps)))(),
			xanModRwTraitItems(alTail(items), curMod, ldefs, ltyps, impenv, mods, tps, alCons(sr, acc)),
		)
	}
}

// Flatten a trait's `(:type Name Bound ...)` declaration: the name becomes the module member `m__name` (the
// spelling every reference in the module's type scope resolves to) and each bound resolves as a trait name.
func xanModRwAssocDecl(e any, curMod any, ltyps any, impenv any, mods any) any {
	return xanLetOk(
		(an(xanModAssocName(e, func() any { if (curMod == nil) { return "<top>" }; return curMod }())))(bs(xanModRwTraitNames(alTail(alTail(e)), curMod, ltyps, impenv, mods, nil))),
		alCons(true, alCons(alHead(e), alCons(func() any { if (curMod == nil) { return alHead(alTail(e)) }; return xanModQualSym(curMod, an) }(), bs))),
	)
}

// Flatten an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports to
// the trait's own `m__name` member (an unresolvable name stays bare, so the trait pass refuses it) and `T` is
// rewritten as a type with the impl's own type parameters kept.
func xanModRwAssocBind(e any, curMod any, ltyps any, impenv any, mods any, tps any) any {
	if (!(alTruthy(xanProperListP(e)) &&
		(xanProperListLen(e) == 3) &&
		symbolp(alHead(alTail(e))) &&
		(!(alHead(alTail(e)) == nil)))) {
		return alCons(nil, "Module error: malformed associated type binding, expected (:type Name T)")
	} else {
		return xanLetOk(
			(nr(xanModRewriteSym(alHead(alTail(e)), curMod, map[any]any{}, ltyps, impenv, mods, tps)))(tr(xanModRwType(nth(2, e), curMod, ltyps, impenv, mods, tps))),
			alCons(true, []any{alHead(e), nr, tr}),
		)
	}
}

// Flatten a module-scoped `(trait (Name tv ...) ...)` into a qualified top-level trait, so a trait declared in
// module m becomes m's own trait with m's own method and associated type names and no two modules collide.
// A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
func xanModRwTrait(f any, curMod any, ldefs any, ltyps any, impenv any, mods any) any {
	hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		alTruthy(xanModTyvarListP(alTail(hdr))))) {
		return alCons(nil, "Module error: malformed trait header, expected (trait (Name a ...) method ...)")
	} else {
		tn := alHead(hdr)
		tvs := alTail(hdr)
		ntn := func() any { if (curMod == nil) { return tn }; return xanModQualSym(curMod, stringDowncase(alStr(tn))) }()
		tps := xanModBindSyms(tvs, map[any]any{})
		return xanLetOk(
			(mr(xanModRwTraitItems(alTail(alTail(f)), curMod, ldefs, ltyps, impenv, mods, tps, nil)))(),
			alCons(true, []any{alCons(alSym("trait"), alCons(alCons(ntn, tvs), mr))}),
		)
	}
}

// Flatten every member of an impl block, qualifying each method name through the same scope the trait's own
// declaration used, so an impl's lowered method is the one its trait declares; a Wave-T15 `(:type Name T)`
// binding resolves its name in the type scope instead.
func xanModRwImplDefs(ds any, curMod any, ldefs any, ltyps any, impenv any, mods any, tps any, nmfx any, acc any) any {
	if (ds == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(dr(func() any { if alTruthy(xanModAssocEntryP(alHead(ds))) { return xanModRwAssocBind(alHead(ds), curMod, ltyps, impenv, mods, tps) }; return xanModRwTraitDef(alHead(ds), curMod, ldefs, ltyps, impenv, mods, tps, nmfx) }()))(),
			xanModRwImplDefs(alTail(ds), curMod, ldefs, ltyps, impenv, mods, tps, nmfx, alCons(dr, acc)),
		)
	}
}

// Flatten a module-scoped `(impl (Trait T ...) def ...)`, including the parameterized
// `(impl ((a Ord)) (Ord (list a)) def ...)` and bare `(impl (a b) (C a (list b)) ...)` shapes, into a qualified
// top-level impl block. The parameterized shape is told apart by the trait pass's own rule (`xan-t15-pimpl-p`),
// so flattening and trait lowering never disagree about a form, and an N-ary header rewrites every type.
func xanModRwImpl(f any, curMod any, ldefs any, ltyps any, impenv any, mods any) any {
	parm := xanT15PimplP(f)
	a1 := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
	hdr := func() any { if alTruthy(parm) { return nth(2, f) }; return a1 }()
	consPs := func() any { if alTruthy(parm) { return a1 }; return nil }()
	ds := func() any {
		if alTruthy(parm) {
			return alTail(alTail(alTail(f)))
		} else if pairp(alTail(f)) {
			return alTail(alTail(f))
		} else {
			return nil
		}
	}()
	if (!(pairp(hdr) &&
		alTruthy(xanProperListP(hdr)) &&
		(xanProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		alTruthy(xanProperListP(ds)) &&
		((!alTruthy(parm)) || alTruthy(xanProperListP(consPs))))) {
		return alCons(nil, "Module error: malformed impl header, expected (impl (Trait Type ...) def ...)")
	} else {
		sw := xanModWhereSplit(consPs, nil)
		prePs := alHead(sw)
		wtail := alTail(sw)
		tps := xanModBindSyms(xanModImplTyvars(prePs, nil), map[any]any{})
		return xanLetOk(
			(trn(xanModRewriteSym(alHead(hdr), curMod, map[any]any{}, ltyps, impenv, mods, map[any]any{})))(
				cps0(xanModRwHdrParams(prePs, curMod, ltyps, impenv, mods, nil)),
				wcs(func() any { if (wtail == nil) { return alCons(true, nil) }; return xanModRwWhereCons(alTail(wtail), curMod, ltyps, impenv, mods, tps, nil) }()),
				tyr(xanModRwTypeList(alTail(hdr), curMod, ltyps, impenv, mods, tps, nil)),
				dr(
					xanModRwImplDefs(
						ds,
						curMod,
						ldefs,
						ltyps,
						impenv,
						mods,
						tps,
						xanModTraitPrefix(trn, alHead(hdr)),
						nil,
					),
				),
			),
			func() any {
				cps := func() any { if (wtail == nil) { return cps0 }; return xanAppendFast(cps0, alCons(alHead(wtail), wcs)) }()
				return alCons(true, []any{alCons(alSym("impl"), func() any { if alTruthy(parm) { return alCons(cps, alCons(alCons(trn, tyr), dr)) }; return alCons(alCons(trn, tyr), dr) }())})
			}(),
		)
	}
}

// Type variables a parameterized impl's constraint list binds, which its implemented type may mention.
func xanModImplTyvars(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		tv := xanHdrParamTv(alHead(ps))
		return xanModImplTyvars(
			alTail(ps),
			func() any { if (tv == nil) { return acc }; return alCons(tv, acc) }(),
		)
	}
}

// Qualify a type/struct/data header name into the current module, keeping its type parameters.
// local
func xanModQualTypeHdr(tn any, tps any, curMod any) any {
	ntn := func() any { if (curMod == nil) { return tn }; return xanModQualSym(curMod, stringDowncase(alStr(tn))) }()
	if (tps == nil) {
		return ntn
	} else {
		return alCons(ntn, tps)
	}
}

// Qualify the constraints of a Wave-T15 `:where` tail in module scope, exactly as the compiler's module pass
// does: each trait name resolves through the module's own declarations and imports, and every type argument
// and both sides of an `(= (m/Elem c) T)` equality are rewritten as types with the header's parameters `tps` kept.
func xanModRwWhereCons(cs any, curMod any, ltyps any, impenv any, mods any, tps any, acc any) any {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cs)) {
		return alCons(nil, "Module error: malformed :where constraint list")
	} else {
		c := alHead(cs)
		if (pairp(c) && alTruthy(xanProperListP(c)) && alEq(alHead(c), alSym("="))) {
			return xanLetOk(
				(r(xanModRwTypeList(alTail(c), curMod, ltyps, impenv, mods, tps, nil)))(),
				xanModRwWhereCons(
					alTail(cs),
					curMod,
					ltyps,
					impenv,
					mods,
					tps,
					alCons(alCons(alHead(c), r), acc),
				),
			)
		} else if (pairp(c) && alTruthy(xanProperListP(c)) && symbolp(alHead(c)) && (!(alHead(c) == nil))) {
			return xanLetOk(
				(tn(xanModRewriteSym(alHead(c), curMod, map[any]any{}, ltyps, impenv, mods, map[any]any{})))(r(xanModRwTypeList(alTail(c), curMod, ltyps, impenv, mods, tps, nil))),
				xanModRwWhereCons(alTail(cs), curMod, ltyps, impenv, mods, tps, alCons(alCons(tn, r), acc)),
			)
		} else {
			return xanModRwWhereCons(alTail(cs), curMod, ltyps, impenv, mods, tps, alCons(c, acc))
		}
	}
}

// Flatten one def/defun/def-/defun-local form into qualified top-level form: its name, its generic header (the
// Wave-T9C constraint entries and a Wave-T15 `:where` tail alike), its parameters, return spec and body.
func xanModRwDefForm(f any, curMod any, ldefs any, ltyps any, impenv any, mods any) any {
	hd := alHead(f)
	hw := func() any { if pairp(alTail(f)) { return xanModParseWhereHdr(alHead(alTail(f))) }; return alCons(nil, nil) }()
	hdr := alHead(hw)
	wtail := alTail(hw)
	if ((xanProperListLen(f) < 4) || (hdr == nil) || (!(alTruthy(xanProperListP(nth(2, f)))))) {
		return alCons(nil, "Module error: malformed def/defun form")
	} else {
		nm := alHead(hdr)
		rawPs := alTail(hdr)
		nnm := func() any { if (curMod == nil) { return nm }; return xanModQualSym(curMod, stringDowncase(alStr(nm))) }()
		ps := nth(2, f)
		return xanLetOk(
			(sp(xanSplitDefParams(rawPs, alCat("def ", alStr(nm)))))(rps(xanModRwHdrParams(rawPs, curMod, ltyps, impenv, mods, nil))),
			func() any {
				tpSet := xanModBindSyms(alHead(sp), map[any]any{})
				return xanLetOk(
					(wr(xanModRwWhereCons(alTail(wtail), curMod, ltyps, impenv, mods, tpSet, nil)))(),
					func() any {
						nhdr := func() any {
							if (!(wtail == nil)) {
								return alCons(nnm, xanAppendFast(rps, alCons(alHead(wtail), wr)))
							} else if (rawPs == nil) {
								return nnm
							} else {
								return alCons(nnm, rps)
							}
						}()
						return xanLetOk(
							(pr(xanModRwParams(ps, curMod, ldefs, ltyps, impenv, mods, tpSet, map[any]any{}, nil)))(),
							xanModRwDefTail(f, hd, nhdr, alHead(pr), alTail(pr), curMod, ldefs, ltyps, impenv, mods, tpSet),
						)
					}(),
				)
			}(),
		)
	}
}

// Rewrite the `-> R [cap] contracts... body...` tail of a def being flattened and assemble the qualified form.
func xanModRwDefTail(f any, hd any, nhdr any, ps1 any, bnd any, curMod any, ldefs any, ltyps any, impenv any, mods any, tpSet any) any {
	rest0 := alTail(alTail(alTail(f)))
	hasRet := alAnd(
		pairp(rest0),
		func() any {
			return alAnd(xanArrowSymP(alHead(rest0)), func() any { return pairp(alTail(rest0)) })
		},
	)
	return xanLetOk(
		(rr(func() any { if alTruthy(hasRet) { return xanModRwRetSpec(alHead(alTail(rest0)), curMod, ldefs, ltyps, impenv, mods, tpSet, bnd) }; return alCons(true, nil) }()))(),
		func() any {
			rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest0)) }; return rest0 }()
			hasCap := alAnd(
				pairp(rest1),
				func() any {
					return alAnd(xanCapFormP(alHead(rest1)), func() any { return pairp(alTail(rest1)) })
				},
			)
			capTok := func() any { if alTruthy(hasCap) { return alHead(rest1) }; return nil }()
			rest2 := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
			return xanLetOk(
				(br(xanModRwClausesAndBody(rest2, curMod, ldefs, ltyps, impenv, mods, tpSet, bnd, nil)))(),
				func() any {
					tail1 := func() any { if alTruthy(hasCap) { return alCons(capTok, br) }; return br }()
					tail2 := func() any { if alTruthy(hasRet) { return alCons(alSym("->"), alCons(rr, tail1)) }; return tail1 }()
					return alCons(true, []any{alCons(hd, alCons(nhdr, alCons(ps1, tail2)))})
				}(),
			)
		}(),
	)
}

// Flatten one top-level or module-body declaration (def, struct, data, law) into qualified top-level form.
func xanModRwForm(f any, curMod any, ldefs any, ltyps any, impenv any, mods any) any {
	if ((!pairp(f)) || (!alTruthy(xanProperListP(f))) || (!symbolp(alHead(f)))) {
		return alCons(true, []any{f})
	} else {
		hd := alHead(f)
		if (alEq(hd, alSym("import")) || alEq(hd, alSym("export"))) {
			return alCons(true, nil)
		} else if alEq(hd, alSym("trait")) {
			return xanModRwTrait(f, curMod, ldefs, ltyps, impenv, mods)
		} else if alEq(hd, alSym("impl")) {
			return xanModRwImpl(f, curMod, ldefs, ltyps, impenv, mods)
		} else if alTruthy(xanDefHeadP(hd)) {
			return xanModRwDefForm(f, curMod, ldefs, ltyps, impenv, mods)
		} else if alEq(hd, alSym("type")) {
			hdr := func() any { if (xanProperListLen(f) == 3) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
			if (hdr == nil) {
				return alCons(nil, "Module error: malformed type alias")
			} else {
				tn := alHead(hdr)
				tps := alTail(hdr)
				nhdr := xanModQualTypeHdr(tn, tps, curMod)
				tpSet := xanModBindSyms(tps, map[any]any{})
				return xanLetOk(
					(_tchk(xanValidateTparams(tps, alCat("type ", alStr(tn)))))(tr(xanModRwType(nth(2, f), curMod, ltyps, impenv, mods, tpSet))),
					alCons(true, []any{[]any{alSym("type"), nhdr, tr}}),
				)
			}
		} else if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
			hdr := func() any { if pairp(alTail(f)) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
			if (hdr == nil) {
				return alCons(nil, "Module error: malformed struct")
			} else {
				tn := alHead(hdr)
				tps := alTail(hdr)
				nhdr := xanModQualTypeHdr(tn, tps, curMod)
				tpSet := xanModBindSyms(tps, map[any]any{})
				return xanLetOk(
					(_tchk(xanValidateTparams(tps, alCat("struct ", alStr(tn)))))(fr(xanModRwStructFields(alTail(alTail(f)), curMod, ltyps, impenv, mods, tpSet, nil))),
					alCons(true, []any{alCons(hd, alCons(nhdr, fr))}),
				)
			}
		} else if alEq(hd, alSym("data")) {
			hdr := func() any { if pairp(alTail(f)) { return xanParseTypeHeader(alHead(alTail(f))) }; return nil }()
			if (hdr == nil) {
				return alCons(nil, "Module error: malformed data")
			} else {
				tn := alHead(hdr)
				tps := alTail(hdr)
				nhdr := xanModQualTypeHdr(tn, tps, curMod)
				tpSet := xanModBindSyms(tps, map[any]any{})
				return xanLetOk(
					(_tchk(xanValidateTparams(tps, alCat("data ", alStr(tn)))))(vr(xanModRwDataVars(alTail(alTail(f)), curMod, ltyps, impenv, mods, tpSet, nil))),
					alCons(true, []any{alCons(alSym("data"), alCons(nhdr, vr))}),
				)
			}
		} else if (alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")) || alEq(hd, alSym("verify-theorem"))) {
			if (!alTruthy(xanLawFormValidP(f))) {
				return alCons(nil, "Module error: malformed law form")
			} else {
				lnm := alHead(alTail(f))
				nlnm := func() any { if (curMod == nil) { return lnm }; return xanModQualSym(curMod, stringDowncase(alStr(lnm))) }()
				lvars := nth(2, f)
				return xanLetOk(
					(_vchk(xanCheckUniqueSyms(lvars, map[any]any{}, alCat("law ", alStr(nlnm)))))(),
					func() any {
						lbnd := xanModBindSyms(lvars, map[any]any{})
						return xanLetOk(
							(lr(xanModRwExpr(nth(3, f), curMod, ldefs, ltyps, impenv, mods, map[any]any{}, lbnd)))(rr(xanModRwExpr(nth(4, f), curMod, ldefs, ltyps, impenv, mods, map[any]any{}, lbnd))),
							alCons(true, []any{[]any{hd, nlnm, lvars, lr, rr}}),
						)
					}(),
				)
			}
		} else {
			return xanLetOk(
				(er(xanModRwExpr(f, curMod, ldefs, ltyps, impenv, mods, map[any]any{}, map[any]any{})))(),
				alCons(true, []any{er}),
			)
		}
	}
}

// Flatten a list of module or top-level forms into a single flat form stream.
func xanModRwFormList(fs any, curMod any, ldefs any, ltyps any, impenv any, mods any, acc any) any {
	if (fs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xanLetOk(
			(r(xanModRwForm(alHead(fs), curMod, ldefs, ltyps, impenv, mods)))(),
			xanModRwFormList(alTail(fs), curMod, ldefs, ltyps, impenv, mods, xanRevAppend(r, acc)),
		)
	}
}

// Collect and scan all module declarations, top-level imports, and top-level forms before flattening.
func xanModCollectAll(forms any, mods any, modOrder any, topImps any, topForms any) any {
	if (forms == nil) {
		return alCons(true, []any{mods, reverse(modOrder), reverse(topImps), reverse(topForms)})
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanProperListP(f)) && alEq(alHead(f), alSym("module"))) {
			if ((xanProperListLen(f) < 2) || (!symbolp(alHead(alTail(f))))) {
				return alCons(nil, "Module error: malformed module declaration")
			} else {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				if (!alTruthy(xanModValidNameP(mname))) {
					return alCons(nil, alCat("Module error: invalid module name '", mname, "'"))
				} else if alHas(mods, mname) {
					return alCons(nil, alCat("Module error: duplicate module '", mname, "'"))
				} else {
					return xanLetOk(
						mv(
							xanModScanBody(
								alTail(alTail(f)),
								mname,
								nil,
								map[any]any{},
								map[any]any{},
								map[any]any{},
								map[any]any{},
								nil,
							),
						)(vr(xanModVerifyExports(alAt(mv, 0), alAt(mv, 1), alAt(mv, 2), mname))),
						func() any {
							exps1 := xanModExpandTraitExports(
								alTail(alTail(f)),
								alAt(mv, 0),
								xanModListToStrSet(alAt(mv, 0), map[any]any{}),
								nil,
							)
							expset := xanModListToStrSet(exps1, map[any]any{})
							rec := []any{exps1, alAt(mv, 1), alAt(mv, 2), alAt(mv, 3), alAt(mv, 4), expset, alTail(alTail(f))}
							return xanModCollectAll(
								alTail(forms),
								alPut(mods, mname, rec),
								alCons(mname, modOrder),
								topImps,
								topForms,
							)
						}(),
					)
				}
			}
		} else if (pairp(f) && alTruthy(xanProperListP(f)) && alEq(alHead(f), alSym("import"))) {
			if ((alTail(f) == nil) ||
				(!symbolp(alHead(alTail(f)))) ||
				(!alTruthy(xanModValidNameP(stringDowncase(alStr(alHead(alTail(f)))))))) {
				return alCons(nil, "Module error: invalid top-level import")
			} else {
				return xanModCollectAll(alTail(forms), mods, modOrder, alCons(f, topImps), topForms)
			}
		} else {
			return xanModCollectAll(alTail(forms), mods, modOrder, topImps, alCons(f, topForms))
		}
	}
}

// Member names one trait declaration introduces, in declaration order: its methods and, as in the compiler's
// module pass, its associated types, so exporting a trait exports `m/Elem` with it.
func xanModTraitMethodNames(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(items)) &&
		alEqual(stringDowncase(alStr(alHead(items))), ":super") &&
		pairp(alTail(items))) {
		return xanModTraitMethodNames(alTail(alTail(items)), acc)
	} else if (!(pairp(alHead(items)) &&
		alTruthy(xanProperListP(alHead(items))) &&
		symbolp(alHead(alHead(items))))) {
		return reverse(acc)
	} else {
		it := alHead(items)
		msym := func() any { if (alTruthy(xanDefHeadP(alHead(it))) || alTruthy(xanModAssocEntryP(it))) { return func() any { if pairp(alTail(it)) { return alHead(alTail(it)) }; return nil }() }; return alHead(it) }()
		return xanModTraitMethodNames(
			alTail(items),
			func() any { if symbolp(msym) { return alCons(stringDowncase(alStr(msym)), acc) }; return acc }(),
		)
	}
}

// Append the method names of every exported trait to a module's export list: exporting a trait exports the
// methods it declares, so an importer can call them, exactly as the compiler's own trait pass does.
func xanModExpandTraitExports(body any, exps any, seen any, acc any) any {
	if (body == nil) {
		return xanAppendFast(exps, reverse(acc))
	} else {
		f := alHead(body)
		if (!(pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			symbolp(alHead(f)) &&
			alEq(alHead(f), alSym("trait")) &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f)))) &&
			alHas(seen, stringDowncase(alStr(alHead(alHead(alTail(f)))))))) {
			return xanModExpandTraitExports(alTail(body), exps, seen, acc)
		} else {
			return xanModExpandTraitExports(
				alTail(body),
				exps,
				seen,
				xanModAddNewExports(xanModTraitMethodNames(alTail(alTail(f)), nil), exps, acc),
			)
		}
	}
}

// Add the method names a trait contributes, skipping any the module already exports by name.
func xanModAddNewExports(ms any, exps any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xanModAddNewExports(
			alTail(ms),
			exps,
			func() any { if (alTruthy(xanTypeMemberP(alHead(ms), exps)) || alTruthy(xanTypeMemberP(alHead(ms), acc))) { return acc }; return alCons(alHead(ms), acc) }(),
		)
	}
}

// Run DFS cycle detection across all declared modules to reject circular imports.
func xanModCheckCycles(morder any, mods any, visited any) any {
	if (morder == nil) {
		return alCons(true, nil)
	} else {
		return xanLetOk(
			(r(xanModCycleDfs(alHead(morder), mods, map[any]any{}, visited)))(),
			xanModCheckCycles(alTail(morder), mods, r),
		)
	}
}

// Flatten every module's body in declaration order using its resolved import environment.
func xanModFlattenMods(morder any, mods any, acc any) any {
	if (morder == nil) {
		return alCons(true, reverse(acc))
	} else {
		mn := alHead(morder)
		minfo := alGet(mods, mn)
		return xanLetOk(
			(ier(
				xanModBuildImpenv(
					alAt(minfo, 4),
					mn,
					mods,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				),
			))(fr(xanModRwFormList(alAt(minfo, 6), mn, alAt(minfo, 1), alAt(minfo, 2), ier, mods, nil))),
			xanModFlattenMods(alTail(morder), mods, xanRevAppend(fr, acc)),
		)
	}
}

// Add the associated type names a top-level trait body declares to the top-level type scope.
func xanModTopAssocTyps(items any, acc any) any {
	if (!pairp(items)) {
		return acc
	} else if (alTruthy(xanModAssocEntryP(alHead(items))) &&
		pairp(alTail(alHead(items))) &&
		symbolp(alHead(alTail(alHead(items)))) &&
		(!(alHead(alTail(alHead(items))) == nil))) {
		return xanModTopAssocTyps(
			alTail(items),
			alPut(acc, stringDowncase(alStr(alHead(alTail(alHead(items))))), true),
		)
	} else {
		return xanModTopAssocTyps(alTail(items), acc)
	}
}

// Collect top-level struct, data, type alias and associated type names so top-level signatures recognize local
// type heads, and an unqualified import never captures a name the program itself declares.
func xanModCollectTopTyps(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanProperListP(f)) && alEq(alHead(f), alSym("trait"))) {
			return xanModCollectTopTyps(alTail(forms), xanModTopAssocTyps(alTail(alTail(f)), acc))
		} else if (pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			pairp(alTail(f)) &&
			symbolp(alHead(f)) &&
			(alEq(alHead(f), alSym("struct")) ||
				alEq(alHead(f), alSym("defstruct")) ||
				alEq(alHead(f), alSym("data")) ||
				alEq(alHead(f), alSym("type")))) {
			hdr := xanParseTypeHeader(alHead(alTail(f)))
			if (hdr == nil) {
				return xanModCollectTopTyps(alTail(forms), acc)
			} else {
				return xanModCollectTopTyps(alTail(forms), alPut(acc, stringDowncase(alStr(alHead(hdr))), true))
			}
		} else {
			return xanModCollectTopTyps(alTail(forms), acc)
		}
	}
}

// Collect top-level def/defun/def-/defun-local names so top-level value definitions are not hijacked by unqualified imports.
func xanModCollectTopDefs(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alTruthy(xanProperListP(f)) &&
			pairp(alTail(f)) &&
			symbolp(alHead(f)) &&
			alTruthy(xanDefHeadP(alHead(f)))) {
			hdr := alHead(xanModParseWhereHdr(alHead(alTail(f))))
			if (hdr == nil) {
				return xanModCollectTopDefs(alTail(forms), acc)
			} else {
				return xanModCollectTopDefs(alTail(forms), alPut(acc, stringDowncase(alStr(alHead(hdr))), true))
			}
		} else {
			return xanModCollectTopDefs(alTail(forms), acc)
		}
	}
}

// True when a lowercased symbol spells `<mod>__<name>` for one of the program's declared modules, which is
// exactly the name module flattening gives that module's members. Source may not spell one: it would reach a
// module's private definitions, traits and trait methods from outside, straight past its export list.
func xanModForgedNameP(s any, mnames any) any {
	if (mnames == nil) {
		return nil
	} else if ((alLen(s) > alWrap((alLen(alHead(mnames)) + 2))) &&
		alTruthy(stringEqAt(s, 0, alCat(alHead(mnames), "__")))) {
		return true
	} else {
		return xanModForgedNameP(s, alTail(mnames))
	}
}

// Scan every symbol of a program for a forged flattened module member name.
func xanModScanForged(stk any, mnames any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if pairp(e) {
			return xanModScanForged(alCons(alHead(e), alCons(alTail(e), alTail(stk))), mnames)
		} else if vecp(e) {
			return xanModScanForged(xanT9cPushVec(e, alWrap((alLen(e) - 1)), alTail(stk)), mnames)
		} else if (symbolp(e) && (!(e == nil)) && alTruthy(xanModForgedNameP(stringDowncase(alStr(e)), mnames))) {
			return alStr(e)
		} else {
			return xanModScanForged(alTail(stk), mnames)
		}
	}
}

// Validate exports, imports, and acyclic module dependencies and flatten all modules into top-level forms.
func xanFlattenModules(forms any) any {
	if (!alTruthy(xanModHasFormsP(forms))) {
		return alCons(true, forms)
	} else {
		return xanLetOk(
			(cv(xanModCollectAll(forms, map[any]any{}, nil, nil, nil)))(),
			func() any {
				mods := alAt(cv, 0)
				morder := alAt(cv, 1)
				topImps := alAt(cv, 2)
				topForms := alAt(cv, 3)
				topDefs := xanModCollectTopDefs(topForms, map[any]any{})
				topTyps := xanModCollectTopTyps(topForms, map[any]any{})
				return xanLetOk(
					(cycr(xanModCheckCycles(morder, mods, map[any]any{})))(
						_fg(
							func() any {
								bad := xanModScanForged([]any{forms}, morder)
								if (bad == nil) {
									return alCons(true, nil)
								} else {
									return alCons(nil, alCat("Module error: reserved flattened module name is not allowed in source: ", bad))
								}
							}(),
						),
					),
					xanLetOk(
						(mr(xanModFlattenMods(morder, mods, nil)))(
							tier(
								xanModBuildImpenv(
									topImps,
									nil,
									mods,
									map[any]any{},
									map[any]any{},
									map[any]any{},
									map[any]any{},
									map[any]any{},
								),
							),
							tfr(xanModRwFormList(topForms, nil, topDefs, topTyps, tier, mods, nil)),
						),
						alCons(true, xanAppendFast(mr, tfr)),
					),
				)
			}(),
		)
	}
}

// Built-in ->> (thread-last) macro expansion (hygienic, runs after module flattening)
// Reject special forms, keywords, and booleans as step heads inside ->> pipelines.
func xanThreadBadHeadP(hn any) any {
	return (alEqual(hn, "quote") ||
		alEqual(hn, "__xa_vec_lit") ||
		alEqual(hn, "__xan_float") ||
		alEqual(hn, "if") ||
		alEqual(hn, "cond") ||
		alEqual(hn, "case") ||
		alEqual(hn, "match") ||
		alEqual(hn, "recv-match") ||
		alEqual(hn, "if-some") ||
		alEqual(hn, "when-some") ||
		alEqual(hn, "if-match") ||
		alEqual(hn, "when-match") ||
		alEqual(hn, "pack-dyn") ||
		alEqual(hn, "let") ||
		alEqual(hn, "let*") ||
		alEqual(hn, "par-let") ||
		alEqual(hn, "mv-let") ||
		alEqual(hn, "bind") ||
		alEqual(hn, "lambda") ||
		alEqual(hn, "progn") ||
		alEqual(hn, "and") ||
		alEqual(hn, "or") ||
		alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "struct") ||
		alEqual(hn, "defstruct") ||
		alEqual(hn, "newtype") ||
		alEqual(hn, "data") ||
		alEqual(hn, "module") ||
		alEqual(hn, "import") ||
		alEqual(hn, "export") ||
		alEqual(hn, "setq") ||
		alEqual(hn, "defvar") ||
		alEqual(hn, "while") ||
		alEqual(hn, "with-arena") ||
		alEqual(hn, "catch-return") ||
		alEqual(hn, "return-val") ||
		alEqual(hn, "values") ||
		alEqual(hn, "future") ||
		alEqual(hn, "map") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "quasiquote") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		alEqual(hn, "defmacro") ||
		alEqual(hn, "requires") ||
		alEqual(hn, "ensures") ||
		alEqual(hn, "decreases") ||
		alEqual(hn, "law") ||
		alEqual(hn, "bidi-law") ||
		alEqual(hn, "verify-theorem") ||
		alEqual(hn, "nil") ||
		alEqual(hn, "t"))
}

// Fast-path scan checking whether any form in the AST mentions the ->> thread-last macro.
func xanHasThreadLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, alSym("->>")) {
			return true
		} else if pairp(e) {
			return xanHasThreadLoop(alCons(alHead(e), alCons(alTail(e), rem)))
		} else if vecp(e) {
			return xanHasThreadLoop(alCons(xanVecToList(e), rem))
		} else {
			return xanHasThreadLoop(rem)
		}
	}
}

// Collect all existing lowercase symbol names in the program so ->> generates collision-free __th_N binders.
func xanThreadUsedLoop(stk any, used any) any {
	if (stk == nil) {
		return used
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if symbolp(e) {
			return xanThreadUsedLoop(rem, alPut(used, stringDowncase(alStr(e)), true))
		} else if pairp(e) {
			return xanThreadUsedLoop(alCons(alHead(e), alCons(alTail(e), rem)), used)
		} else if vecp(e) {
			return xanThreadUsedLoop(alCons(xanVecToList(e), rem), used)
		} else {
			return xanThreadUsedLoop(rem, used)
		}
	}
}

// Allocate the next fresh hygienic __th_N temporary symbol not present in the source AST.
func xanThreadFresh(n any, used any) (any, any, any) {
	nm := alCat("__th_", alStr(n))
	if alHas(used, nm) {
		return xanThreadFresh(alWrap((n + 1)), used)
	} else {
		return alSym(nm), alWrap((n + 1)), alPut(used, nm, true)
	}
}

// Thread a temporary variable into the final argument position of one ->> pipeline step.
func xanThreadApplyStep(st any, tsym any) any {
	if symbolp(st) {
		if ((st == nil) || alEq(st, true) || alTruthy(xanThreadBadHeadP(stringDowncase(alStr(st))))) {
			return xanErrCat("Invalid ->> step: ", formatSexp(st))
		} else {
			return alCons(true, []any{st, tsym})
		}
	} else if (pairp(st) && alTruthy(xanProperListP(st))) {
		shd := alHead(st)
		if (alTruthy(xanNameSymP(shd)) && (!alTruthy(xanThreadBadHeadP(stringDowncase(alStr(shd)))))) {
			return alCons(true, xanAppendFast(st, []any{tsym}))
		} else {
			return xanErrCat("Invalid ->> step: ", formatSexp(st))
		}
	} else {
		return xanErrCat("Invalid ->> step: ", formatSexp(st))
	}
}

// Lower a multi-step ->> pipeline into a sequential let* binding chain.
func xanThreadBuildLetstar(steps any, prevSym any, n any, used any, acc any) any {
	ar := xanThreadApplyStep(alHead(steps), prevSym)
	if (alHead(ar) == nil) {
		return alValues(nil, alTail(ar), n, used)
	} else if (alTail(steps) == nil) {
		return alValues(true, []any{alSym("let*"), reverse(acc), alTail(ar)}, n, used)
	} else {
		nsym, n1, u1 := xanThreadFresh(n, used)
		return xanThreadBuildLetstar(alTail(steps), nsym, n1, u1, alCons([]any{nsym, alTail(ar)}, acc))
	}
}

// Extend the lexical binder map across a list of match sub-patterns during ->> expansion.
func xanThreadPatBindList(ps any, bnd any) any {
	if (ps == nil) {
		return bnd
	} else {
		return xanThreadPatBindList(alTail(ps), xanThreadPatBind(alHead(ps), bnd))
	}
}

// Record variables bound by a match pattern so shadowed ->> calls are rejected as hygiene errors.
func xanThreadPatBind(pat any, bnd any) any {
	if symbolp(pat) {
		if ((pat == nil) || alEq(pat, true) || alEq(pat, alSym("_"))) {
			return bnd
		} else {
			return alPut(bnd, pat, true)
		}
	} else if (pairp(pat) && alTruthy(xanProperListP(pat))) {
		hd := alHead(pat)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return bnd
		} else {
			return xanThreadPatBindList(alTail(pat), bnd)
		}
	} else {
		return bnd
	}
}

// Hygienically expand ->> pipelines across a list of expressions.
func xanThreadExpandList(xs any, n any, used any, bnd any, acc any) (any, any, any, any) {
	if (xs == nil) {
		return true, reverse(acc), n, used
	} else {
		ok, v, n1, u1 := xanThreadExpandExpr(alHead(xs), n, used, bnd)
		if (ok == nil) {
			return nil, v, n1, u1
		} else {
			return xanThreadExpandList(alTail(xs), n1, u1, bnd, alCons(v, acc))
		}
	}
}

// Expand ->> in let/let*/par-let binding RHSes while tracking shadowed local binders.
func xanThreadExpandBnds(bnds any, n any, used any, evalBnd any, bodyBnd any, seqP any, acc any) (any, any, any, any, any) {
	if (bnds == nil) {
		return true, reverse(acc), n, used, bodyBnd
	} else {
		b := alHead(bnds)
		lp := func() any { if (pairp(b) && alTruthy(xanProperListP(b)) && (xanProperListLen(b) == 2)) { return xanLetLhsParts(alHead(b)) }; return nil }()
		if (!(lp == nil)) {
			ok, rv, n1, u1 := xanThreadExpandExpr(alHead(alTail(b)), n, used, evalBnd)
			if (ok == nil) {
				return nil, rv, n1, u1, bodyBnd
			} else {
				nbnd := alPut(bodyBnd, alHead(lp), true)
				neval := func() any { if alTruthy(seqP) { return nbnd }; return evalBnd }()
				return xanThreadExpandBnds(alTail(bnds), n1, u1, neval, nbnd, seqP, alCons([]any{alHead(b), rv}, acc))
			}
		} else {
			return xanThreadExpandBnds(alTail(bnds), n, used, evalBnd, bodyBnd, seqP, alCons(b, acc))
		}
	}
}

// Expand ->> pipelines inside cond clause tests and bodies.
func xanThreadExpandCond(cls any, n any, used any, bnd any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl))) {
			ok, cl2, n1, u1 := xanThreadExpandList(cl, n, used, bnd, nil)
			if (ok == nil) {
				return nil, cl2, n1, u1
			} else {
				return xanThreadExpandCond(alTail(cls), n1, u1, bnd, alCons(cl2, acc))
			}
		} else {
			return xanThreadExpandCond(alTail(cls), n, used, bnd, alCons(cl, acc))
		}
	}
}

// Expand ->> pipelines inside case branch bodies while keeping literal keys intact.
func xanThreadExpandCase(cls any, n any, used any, bnd any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl))) {
			ok, b2, n1, u1 := xanThreadExpandList(alTail(cl), n, used, bnd, nil)
			if (ok == nil) {
				return nil, b2, n1, u1
			} else {
				return xanThreadExpandCase(alTail(cls), n1, u1, bnd, alCons(alCons(alHead(cl), b2), acc))
			}
		} else {
			return xanThreadExpandCase(alTail(cls), n, used, bnd, alCons(cl, acc))
		}
	}
}

// Expand ->> pipelines inside match :when guards and bodies with pattern variables shadowed.
func xanThreadExpandMatch(cls any, n any, used any, bnd any, acc any) (any, any, any, any) {
	if (cls == nil) {
		return true, reverse(acc), n, used
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xanProperListP(cl)) && pairp(alTail(cl))) {
			pat := alHead(cl)
			rest := alTail(cl)
			abnd := xanThreadPatBind(pat, bnd)
			if (alTruthy(xanWhenKwP(alHead(rest))) && pairp(alTail(rest)) && pairp(alTail(alTail(rest)))) {
				ok, g2, n1, u1 := xanThreadExpandExpr(alHead(alTail(rest)), n, used, abnd)
				if (ok == nil) {
					return nil, g2, n1, u1
				} else {
					ok2, b2, n2, u2 := xanThreadExpandList(alTail(alTail(rest)), n1, u1, abnd, nil)
					if (ok2 == nil) {
						return nil, b2, n2, u2
					} else {
						return xanThreadExpandMatch(
							alTail(cls),
							n2,
							u2,
							bnd,
							alCons(alCons(pat, alCons(alHead(rest), alCons(g2, b2))), acc),
						)
					}
				}
			} else {
				ok, b2, n1, u1 := xanThreadExpandList(rest, n, used, abnd, nil)
				if (ok == nil) {
					return nil, b2, n1, u1
				} else {
					return xanThreadExpandMatch(alTail(cls), n1, u1, bnd, alCons(alCons(pat, b2), acc))
				}
			}
		} else {
			return xanThreadExpandMatch(alTail(cls), n, used, bnd, alCons(cl, acc))
		}
	}
}

// Hygienically expand ->> pipelines within an expression, enforcing syntax and shadowing rules.
func xanThreadExpandExpr(expr any, n any, used any, bnd any) any {
	if (!pairp(expr)) {
		return alValues(true, expr, n, used)
	} else if (!alTruthy(xanProperListP(expr))) {
		if (symbolp(alHead(expr)) && alEq(alHead(expr), alSym("->>"))) {
			return alValues(nil, "Malformed ->>: improper argument list", n, used)
		} else {
			return alValues(true, expr, n, used)
		}
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return xanThreadExpandList(expr, n, used, bnd, nil)
		} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit")) || alEq(hd, alSym("__xan_float"))) {
			return alValues(true, expr, n, used)
		} else if alEq(hd, alSym("->>")) {
			if alHas(bnd, alSym("->>")) {
				return alValues(nil, "Hygiene violation: cannot call local variable '->>' in call-head position", n, used)
			} else if (args == nil) {
				return alValues(nil, "Syntax error: ->> requires at least 1 argument", n, used)
			} else if (alTail(args) == nil) {
				return xanThreadExpandExpr(alHead(args), n, used, bnd)
			} else {
				tsym, n1, u1 := xanThreadFresh(n, used)
				ok, built, n2, u2 := xanThreadBuildLetstar(alTail(args), tsym, n1, u1, []any{[]any{tsym, alHead(args)}})
				if (ok == nil) {
					return alValues(nil, built, n2, u2)
				} else {
					return xanThreadExpandExpr(built, n2, u2, bnd)
				}
			}
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) &&
			pairp(args) &&
			alTruthy(xanProperListP(alHead(args)))) {
			ok, b2, n1, u1, nbnd := xanThreadExpandBnds(alHead(args), n, used, bnd, bnd, alEq(hd, alSym("let*")), nil)
			if (ok == nil) {
				return alValues(nil, b2, n1, u1)
			} else {
				ok2, bd2, n2, u2 := xanThreadExpandList(alTail(args), n1, u1, nbnd, nil)
				if (ok2 == nil) {
					return alValues(nil, bd2, n2, u2)
				} else {
					return alValues(true, alCons(hd, alCons(b2, bd2)), n2, u2)
				}
			}
		} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
			(!(alHas(bnd, hd))) &&
			pairp(args) &&
			pairp(alTail(args))) {
			ok, p2, n1, u1 := xanThreadExpandExpr(alHead(alTail(args)), n, used, bnd)
			if (ok == nil) {
				return alValues(nil, p2, n1, u1)
			} else {
				nbnd := func() any { if alTruthy(xanProperListP(alHead(args))) { return xanModBindSyms(xanExtractBinderNames(alHead(args), nil), bnd) }; return bnd }()
				ok2, bd2, n2, u2 := xanThreadExpandList(alTail(alTail(args)), n1, u1, nbnd, nil)
				if (ok2 == nil) {
					return alValues(nil, bd2, n2, u2)
				} else {
					return alValues(true, alCons(hd, alCons(alHead(args), alCons(p2, bd2))), n2, u2)
				}
			}
		} else if (alEq(hd, alSym("lambda")) && (!(alHas(bnd, hd))) && pairp(args)) {
			nbnd := func() any { if alTruthy(xanProperListP(alHead(args))) { return xanModBindSyms(xanExtractBinderNames(alHead(args), nil), bnd) }; return bnd }()
			lrest := alTail(args)
			if (pairp(lrest) &&
				alTruthy(xanArrowSymP(alHead(lrest))) &&
				pairp(alTail(lrest)) &&
				pairp(alTail(alTail(lrest)))) {
				ok, bd2, n1, u1 := xanThreadExpandList(alTail(alTail(lrest)), n, used, nbnd, nil)
				if (ok == nil) {
					return alValues(nil, bd2, n1, u1)
				} else {
					return alValues(true, alCons(hd, alCons(alHead(args), alCons(alHead(lrest), alCons(alHead(alTail(lrest)), bd2)))), n1, u1)
				}
			} else {
				ok, bd2, n1, u1 := xanThreadExpandList(lrest, n, used, nbnd, nil)
				if (ok == nil) {
					return alValues(nil, bd2, n1, u1)
				} else {
					return alValues(true, alCons(hd, alCons(alHead(args), bd2)), n1, u1)
				}
			}
		} else if alEq(hd, alSym("cond")) {
			ok, c2, n1, u1 := xanThreadExpandCond(args, n, used, bnd, nil)
			if (ok == nil) {
				return alValues(nil, c2, n1, u1)
			} else {
				return alValues(true, alCons(hd, c2), n1, u1)
			}
		} else if (alEq(hd, alSym("case")) && pairp(args)) {
			ok, k2, n1, u1 := xanThreadExpandExpr(alHead(args), n, used, bnd)
			if (ok == nil) {
				return alValues(nil, k2, n1, u1)
			} else {
				ok2, c2, n2, u2 := xanThreadExpandCase(alTail(args), n1, u1, bnd, nil)
				if (ok2 == nil) {
					return alValues(nil, c2, n2, u2)
				} else {
					return alValues(true, alCons(hd, alCons(k2, c2)), n2, u2)
				}
			}
		} else if (alEq(hd, alSym("match")) && pairp(args)) {
			ok, s2, n1, u1 := xanThreadExpandExpr(alHead(args), n, used, bnd)
			if (ok == nil) {
				return alValues(nil, s2, n1, u1)
			} else {
				ok2, c2, n2, u2 := xanThreadExpandMatch(alTail(args), n1, u1, bnd, nil)
				if (ok2 == nil) {
					return alValues(nil, c2, n2, u2)
				} else {
					return alValues(true, alCons(hd, alCons(s2, c2)), n2, u2)
				}
			}
		} else {
			ok, a2, n1, u1 := xanThreadExpandList(args, n, used, bnd, nil)
			if (ok == nil) {
				return alValues(nil, a2, n1, u1)
			} else {
				return alValues(true, alCons(hd, a2), n1, u1)
			}
		}
	}
}

// Expand ->> pipelines inside inline parameter refinement predicates while binding parameter names.
func xanThreadExpandParams(ps any, n any, used any, bnd any, acc any) (any, any, any, any, any) {
	if (ps == nil) {
		return true, reverse(acc), n, used, bnd
	} else {
		p := alHead(ps)
		if alTruthy(xanRestKwP(p)) {
			return xanThreadExpandParams(alTail(ps), n, used, bnd, alCons(p, acc))
		} else if symbolp(p) {
			return xanThreadExpandParams(alTail(ps), n, used, alPut(bnd, p, true), alCons(p, acc))
		} else if (pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) == 2) && symbolp(alHead(p))) {
			return xanThreadExpandParams(alTail(ps), n, used, alPut(bnd, alHead(p), true), alCons(p, acc))
		} else if (pairp(p) && alTruthy(xanProperListP(p)) && (xanProperListLen(p) == 3) && symbolp(alHead(p))) {
			nbnd := alPut(bnd, alHead(p), true)
			ok, pr2, n1, u1 := xanThreadExpandExpr(nth(2, p), n, used, nbnd)
			if (ok == nil) {
				return nil, pr2, n1, u1, nbnd
			} else {
				return xanThreadExpandParams(
					alTail(ps),
					n1,
					u1,
					nbnd,
					alCons([]any{alHead(p), alHead(alTail(p)), pr2}, acc),
				)
			}
		} else {
			return xanThreadExpandParams(alTail(ps), n, used, bnd, alCons(p, acc))
		}
	}
}

// Expand ->> pipelines in return refinements, contract clauses, and function body expressions.
func xanThreadExpandRest(rest any, n any, used any, bnd any) any {
	if (pairp(rest) &&
		alTruthy(xanArrowSymP(alHead(rest))) &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest)))) {
		rt := alHead(alTail(rest))
		after := alTail(alTail(rest))
		ok, rt2, n1, u1 := func() any {
	if (pairp(rt) &&
		alTruthy(xanProperListP(rt)) &&
		(xanProperListLen(rt) == 2) &&
		pairp(alHead(alTail(rt))) &&
		(!(symbolp(alHead(rt)) &&
			alTruthy(func() any {
				s0 := stringDowncase(alStr(alHead(rt)))
				return (alEqual(s0, "?") ||
					alEqual(s0, "or") ||
					alEqual(s0, "tuple") ||
					alEqual(s0, "values") ||
					alEqual(s0, "fn") ||
					alEqual(s0, "struct"))
			}())))) {
		okp, pr2, np, up := xanThreadExpandExpr(alHead(alTail(rt)), n, used, alPut(bnd, alSym("result"), true))
		if (okp == nil) {
			return alValues(nil, pr2, np, up)
		} else {
			return alValues(true, []any{alHead(rt), pr2}, np, up)
		}
	} else {
		return alValues(true, rt, n, used)
	}
}()
		if (ok == nil) {
			return alValues(nil, rt2, n1, u1)
		} else if (pairp(after) && alTruthy(xanCapFormP(alHead(after))) && pairp(alTail(after))) {
			ok2, b2, n2, u2 := xanThreadExpandList(alTail(after), n1, u1, bnd, nil)
			if (ok2 == nil) {
				return alValues(nil, b2, n2, u2)
			} else {
				return alValues(true, alCons(alHead(rest), alCons(rt2, alCons(alHead(after), b2))), n2, u2)
			}
		} else {
			ok2, b2, n2, u2 := xanThreadExpandList(after, n1, u1, bnd, nil)
			if (ok2 == nil) {
				return alValues(nil, b2, n2, u2)
			} else {
				return alValues(true, alCons(alHead(rest), alCons(rt2, b2)), n2, u2)
			}
		}
	} else if (pairp(rest) && alTruthy(xanCapFormP(alHead(rest))) && pairp(alTail(rest))) {
		ok, b2, n1, u1 := xanThreadExpandList(alTail(rest), n, used, bnd, nil)
		if (ok == nil) {
			return alValues(nil, b2, n1, u1)
		} else {
			return alValues(true, alCons(alHead(rest), b2), n1, u1)
		}
	} else {
		return xanThreadExpandList(rest, n, used, bnd, nil)
	}
}

// Expand ->> pipelines across all top-level definitions, laws, and expressions.
func xanThreadExpandTopLoop(forms any, n any, used any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xanProperListP(f)) && symbolp(alHead(f))) {
			hd := alHead(f)
			if (alEq(hd, alSym("struct")) ||
				alEq(hd, alSym("defstruct")) ||
				alEq(hd, alSym("data")) ||
				alEq(hd, alSym("type")) ||
				alEq(hd, alSym("export")) ||
				alEq(hd, alSym("extern-c")) ||
				alEq(hd, alSym("export-c"))) {
				return xanThreadExpandTopLoop(alTail(forms), n, used, alCons(f, acc))
			} else if (alTruthy(xanDefHeadP(hd)) &&
				pairp(alTail(f)) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xanProperListP(nth(2, f)))) {
				ok, ps2, n1, u1, bnd := xanThreadExpandParams(nth(2, f), n, used, map[any]any{}, nil)
				if (ok == nil) {
					return alCons(nil, ps2)
				} else {
					ok2, r2, n2, u2 := xanThreadExpandRest(alTail(alTail(alTail(f))), n1, u1, bnd)
					if (ok2 == nil) {
						return alCons(nil, r2)
					} else {
						return xanThreadExpandTopLoop(
							alTail(forms),
							n2,
							u2,
							alCons(alCons(hd, alCons(alHead(alTail(f)), alCons(ps2, r2))), acc),
						)
					}
				}
			} else if ((alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")) || alEq(hd, alSym("verify-theorem"))) &&
				(xanProperListLen(f) >= 5) &&
				symbolp(alHead(alTail(f))) &&
				alTruthy(xanProperListP(nth(2, f)))) {
				lbnd := func() any { if alTruthy(xanAllSymbolsP(nth(2, f))) { return xanModBindSyms(nth(2, f), map[any]any{}) }; return map[any]any{} }()
				ok1, l2, n1, u1 := xanThreadExpandExpr(nth(3, f), n, used, lbnd)
				if (ok1 == nil) {
					return alCons(nil, l2)
				} else {
					ok2, r2, n2, u2 := xanThreadExpandExpr(nth(4, f), n1, u1, lbnd)
					if (ok2 == nil) {
						return alCons(nil, r2)
					} else {
						return xanThreadExpandTopLoop(
							alTail(forms),
							n2,
							u2,
							alCons(alCons(hd, alCons(alHead(alTail(f)), alCons(nth(2, f), alCons(l2, alCons(r2, alTail(alTail(alTail(alTail(alTail(f)))))))))), acc),
						)
					}
				}
			} else {
				ok, f2, n1, u1 := xanThreadExpandExpr(f, n, used, map[any]any{})
				if (ok == nil) {
					return alCons(nil, f2)
				} else {
					return xanThreadExpandTopLoop(alTail(forms), n1, u1, alCons(f2, acc))
				}
			}
		} else if (pairp(f) && symbolp(alHead(f)) && alEq(alHead(f), alSym("->>"))) {
			return alCons(nil, "Malformed ->>: improper argument list")
		} else {
			return xanThreadExpandTopLoop(alTail(forms), n, used, alCons(f, acc))
		}
	}
}

// Hygienically desugar all ->> thread-last forms across a flattened program.
func xanExpandThreadForms(forms any) any {
	if (!alTruthy(xanHasThreadLoop([]any{forms}))) {
		return alCons(true, forms)
	} else {
		used := xanThreadUsedLoop([]any{forms}, map[any]any{})
		return xanThreadExpandTopLoop(forms, 1, used, nil)
	}
}

