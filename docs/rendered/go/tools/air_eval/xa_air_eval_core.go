// [Alien pure view (go) | 188 fns, 0 structs | 2 effectful]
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
func alVecRef(v any, i int64) any { return alAt(v, i) }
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
func alInt(x any) int64 {
	switch v := x.(type) {
	case int64:
		return v
	case int:
		return int64(v)
	case float64:
		return int64(v)
	case string:
		var n int64
		neg := false
		i := 0
		if i < len(v) && v[i] == '-' { neg = true; i++ }
		for ; i < len(v) && v[i] >= '0' && v[i] <= '9'; i++ { n = n*10 + int64(v[i]-'0') }
		if neg { return -n }
		return n
	default:
		return 0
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
func alApply(fn any, args any) any { _ = args; return fn }
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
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

// Homogeneous list of strings (formatted tokens, function order, CLI args).
type XaaeStrList = []string

// Homogeneous list of fixnum integers (0..255 byte lists, kind metadata, unpacked float parts).
type XaaeIntList = []int64

// Set of exited/dead arena generation ids (`gen -> bool`).
type XaaeGenSet = map[int64]bool

// Map from virtual addresses to fixnum metadata (arena generation ids or allocation byte sizes).
type XaaeIntMap = map[int64]int64

// Sparse word-addressed virtual memory and Thread Context slot map (`addr/offset -> word/val`).
type XaaeMemMap = map[int64]any

// String-keyed metadata table (blocks, functions, data labels, SSA valtypes, CLI config).
type XaaeStrMap = map[string]any

// Heterogeneous host map used for user-level AIR map values.
type XaaeAnyMap = map[any]any

// Runtime SSA environment: dense `vec` when `nregs <= 48` (slot 0 = MV map, slot 1 = slot-map, slots `2..n-1` = values),
// or string-keyed `(map any any)` when `nregs > 48` (O(1) init and updates with zero dead-block precompilation).
type XaaeEnvMap = any

// Stack of active arena frames pairing `(gen-id . owner-frame-id)`.
type XaaeArenaStack = []struct{ Head int64; Tail int64 }

// Explicit tail-recursive formatter stack of `(0 . literal-str)` and `(1 . runtime-val)` entries.
type XaaeFmtStk = []struct{ Head int64; Tail any }

// Parser result pair `(t . value)` on success or `(nil . error-msg)` on failure.
type XaaeParseRes = struct{ Head bool; Tail any }

// Homogeneous list of key-value or element pairs.
type XaaePairList[A any, B any] = []struct{ Head A; Tail B }

// Unary predicate function type.
type XaaePred[A any] = func(A) bool

// Homogeneous list of arbitrary runtime or AST values.
type XaaeAnyList = []any

// Homogeneous flat vector of arbitrary runtime or AST values.
type XaaeAnyVec = []any

// Self-test case outcome #(name passed-p got-str expected-str).
type XaaeStResult = []any

// List of recorded self-test case outcomes.
type XaaeStList = []XaaeStResult

// Recursively expands `xaire-ok*` bindings into nested `(bind (ok v ...) ...)` short-circuit guards.
// local
func xaireExpandOkStar(bnds any, body any, ogs any, idx any) any {
	if (bnds == nil) {
		if (alTail(body) == nil) {
			return alHead(body)
		} else {
			return alCons(alSym("progn"), body)
		}
	} else {
		b := alHead(bnds)
		lhs := alHead(b)
		expr := alHead(alTail(b))
		okSym := alSym(alCat(alStr(ogs), "_", alStr(idx)))
		rest := xaireExpandOkStar(alTail(bnds), body, ogs, (idx + 1))
		if pairp(lhs) {
			return alQuasiquote(alList(alSym("bind"), alUnquote(alCons(okSym, lhs)), alUnquote(expr), alList(alSym("if"), alList(alSym("null"), alUnquote(okSym)), alList(alSym("values"), nil, alUnquote(alHead(lhs))), alUnquote(rest))))
		} else {
			return alQuasiquote(alList(alSym("bind"), alList(alUnquote(okSym), alUnquote(lhs)), alUnquote(expr), alList(alSym("if"), alList(alSym("null"), alUnquote(okSym)), alList(alSym("values"), nil, alUnquote(lhs)), alUnquote(rest))))
		}
	}
}

// Threads `(values ok val)` computations sequentially, short-circuiting on `(null ok)` with `(values nil val)`.
// macro
func xaireOkStar(bindings any, body ...any) any {
	return xaireExpandOkStar(bindings, body, alQuasiquote(alSym("ok#")), 0)
}

// Expands to the standard interpreter trap multi-value `(values nil (list 'trap kind msg))`.
// macro
func xaireTrap(kind any, msg any) any {
	return alQuasiquote(alList(alSym("values"), nil, alList(alSym("list"), alList(alSym("quote"), alSym("trap")), alUnquote(kind), alUnquote(msg))))
}

// Guards an exact argument count for runtime routine `rname`, trapping with canonical arity wording on mismatch.
// macro
func xaireReqArity(n any, rname any, vals any, body ...any) any {
	suffix := func() any { if (n == 1) { return " expects 1 arg" }; return alCat(" expects ", alCat(alStr(n), " args")) }()
	msg := func() any { if stringp(rname) { return alCat(rname, suffix) }; return alQuasiquote(alList(alSym("cat"), alUnquote(rname), alUnquote(suffix))) }()
	thenExpr := func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("progn"), body) }()
	return alQuasiquote(alList(alSym("if"), alList(alSym("="), alList(alSym("xaire-list-len"), alUnquote(vals)), alUnquote(n)), alUnquote(thenExpr), alList(alSym("values"), nil, alList(alSym("list"), alList(alSym("quote"), alSym("trap")), "arity", alUnquote(msg)))))
}

// Guards a minimum argument count for instruction `op`, trapping with canonical arity wording on shortage.
// macro
func xaireReqMinArity(n any, op any, args any, body ...any) any {
	suffix := func() any { if (n == 1) { return " expects 1 arg" }; return alCat(" expects ", alCat(alStr(n), " args")) }()
	msg := func() any { if stringp(op) { return alCat(op, suffix) }; return alQuasiquote(alList(alSym("cat"), alUnquote(op), alUnquote(suffix))) }()
	thenExpr := func() any { if (alTail(body) == nil) { return alHead(body) }; return alCons(alSym("progn"), body) }()
	return alQuasiquote(alList(alSym("if"), alList(alSym("<"), alList(alSym("xaire-list-len"), alUnquote(args)), alUnquote(n)), alList(alSym("values"), nil, alList(alSym("list"), alList(alSym("quote"), alSym("trap")), "arity", alUnquote(msg))), alUnquote(thenExpr)))
}

// Half-modulus (2^60) used for two's-complement sign folding of 61-bit fixnums.
func xaireFxHalf() any {
	return 1152921504606846976
}

// Full 61-bit wraparound modulus (2^61) for h.fx.* wrapping arithmetic.
func xaireFxMod() any {
	return 2305843009213693952
}

// Signed 64-bit minimum (-2^63), also used as the IEEE-754 f64->i64 overflow/NaN sentinel.
func xaireI64Min() any {
	return -9223372036854775808
}

// Signed 64-bit maximum (2^63 - 1) for AIR-L i64 bounds and overflow checks.
func xaireI64Max() any {
	return 9223372036854775807
}

// Unsigned 64-bit sign-bit threshold (2^63) for two's-complement wrapping and f64 sign bits.
func xaireI64Half() any {
	return alBigInt("9223372036854775808")
}

// Full 64-bit modulus (2^64) for AIR-L unsigned wrapping and high-half multiply scaling.
func xaireU64Mod() any {
	return alBigInt("18446744073709551616")
}

// Full 32-bit modulus (2^32) for splitting 64-bit bitwise ops into fixnum-safe halves.
func xaireU32Mod() any {
	return 4294967296
}

// Checks whether a runtime value is a non-float integer within the signed 61-bit fixnum range.
func xaireFixnumP(v any) bool {
	return (numberp(v) && (v >= -1152921504606846976) && (v <= 1152921504606846975))
}

// Wraps an arbitrary integer into signed 61-bit two's-complement range for h.fx.* ops.
func xaireFxWrap(n any) any {
	r := alMod(n, xaireFxMod())
	if (r >= xaireFxHalf()) {
		return (r - xaireFxMod())
	} else {
		return r
	}
}

// Host fixnums fit in signed i64. Keep the original modulo path for boxed integers.
func xaireI64Wrap(n any) any {
	if alTruthy(xaireFixnumP(n)) {
		return n
	} else {
		r := alMod(n, xaireU64Mod())
		if (r >= xaireI64Half()) {
			return (r - xaireU64Mod())
		} else {
			return r
		}
	}
}

// Tail-recursive accumulator for computing 2^k in chunked 16/4/1-bit steps.
func xairePow2Loop(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else if (k >= 16) {
		return xairePow2Loop((k - 16), (acc * 65536))
	} else if (k >= 4) {
		return xairePow2Loop((k - 4), (acc * 16))
	} else {
		return xairePow2Loop((k - 1), (acc * 2))
	}
}

// Computes exact integer 2^k (clamping non-positive exponents to 1) for bit-width masks and shifts.
func xairePow2(k any) any {
	if (k <= 0) {
		return 1
	} else {
		return xairePow2Loop(k, 1)
	}
}

// Maps an AIR scalar type name to its bit width (1..64) for integer wrapping and sign/zero extension.
func xaireTypeBits(ty any) int64 {
	if alEqual(ty, "i8") {
		return 8
	} else if alEqual(ty, "i16") {
		return 16
	} else if alEqual(ty, "i32") {
		return 32
	} else if alEqual(ty, "i64") {
		return 64
	} else if alEqual(ty, "f32") {
		return 32
	} else if alEqual(ty, "f64") {
		return 64
	} else if alEqual(ty, "ptr") {
		return 64
	} else if alEqual(ty, "val") {
		return 64
	} else if alEqual(ty, "b1") {
		return 1
	} else {
		return 64
	}
}

// Computes byte size of an AIR scalar or SIMD vector type for memory alignment and stride calculations.
func xaireTypeBytes(ty any) int64 {
	if stringp(ty) {
		if alEqual(ty, "i8") {
			return 1
		} else if alEqual(ty, "i16") {
			return 2
		} else if alEqual(ty, "i32") {
			return 4
		} else if alEqual(ty, "f32") {
			return 4
		} else if alEqual(ty, "b1") {
			return 1
		} else if (alEqual(ty, "i64") || alEqual(ty, "f64") || alEqual(ty, "ptr") || alEqual(ty, "val")) {
			return 8
		} else {
			return 8
		}
	} else if (pairp(ty) && alEqual(alHead(ty), alSym("vec"))) {
		return (xaireTypeBytes(nth(1, ty)) * nth(2, ty))
	} else {
		return 8
	}
}

// Wraps an integer into signed two's-complement range for an arbitrary AIR integer bit width.
func xaireIntWrap(n any, w any) any {
	if (w == 64) {
		return xaireI64Wrap(n)
	} else {
		m := xairePow2(w)
		h := xairePow2((w - 1))
		r := alMod(n, m)
		if (r >= h) {
			return (r - m)
		} else {
			return r
		}
	}
}

// Masks an integer into unsigned [0, 2^w) range for bitwise, shift, and unsigned AIR-L operations.
func xaireUwrap(n any, w any) any {
	if (w == 64) {
		return alMod(n, xaireU64Mod())
	} else {
		return alMod(n, xairePow2(w))
	}
}

// Splits 64-bit values into 32-bit halves so bitwise AND/OR/XOR stay within 61-bit host fixnums.
func xaireU64Binop(a any, b any, kind any) any {
	ua := xaireUwrap(a, 64)
	ub := xaireUwrap(b, 64)
	m := xaireU32Mod()
	alo := alMod(ua, m)
	ahi := alDiv(ua, m)
	blo := alMod(ub, m)
	bhi := alDiv(ub, m)
	rlo := func() any {
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			return (alo & blo)
		case 1:
			return (alo | blo)
		default:
			return (alo ^ blo)
		}
	}()
	rhi := func() any {
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			return (ahi & bhi)
		case 1:
			return (ahi | bhi)
		default:
			return (ahi ^ bhi)
		}
	}()
	return ((rhi * m) + rlo)
}

// Exact 64-bit unsigned bitwise AND implemented via 32-bit fixnum half-words.
func xaireU64And(a any, b any) any {
	return xaireU64Binop(a, b, 0)
}

// Exact 64-bit unsigned bitwise OR implemented via 32-bit fixnum half-words.
func xaireU64Or(a any, b any) any {
	return xaireU64Binop(a, b, 1)
}

// Exact 64-bit unsigned bitwise XOR implemented via 32-bit fixnum half-words.
func xaireU64Xor(a any, b any) any {
	return xaireU64Binop(a, b, 2)
}

// Computes width-masked bitwise complement by subtracting from 2^w - 1.
func xaireU64Not(a any, w any) any {
	u := xaireUwrap(a, w)
	m := func() any { if (w == 64) { return xaireU64Mod() }; return xairePow2(w) }()
	return ((m - 1) - u)
}

// Tail-recursive bit-counting loop over an unsigned integer for l.popcnt.
func xairePopcntLoop(u any, acc any) any {
	if (u <= 0) {
		return acc
	} else {
		return xairePopcntLoop(alDiv(u, 2), (acc + alMod(u, 2)))
	}
}

// Counts set bits in a width-masked integer for the AIR-L l.popcnt instruction.
func xairePopcnt(a any, w any) any {
	return xairePopcntLoop(xaireUwrap(a, w), 0)
}

// Tail-recursive bit-length counter used by l.clz and dyadic float normalization.
func xaireBitlenLoop(u any, acc any) any {
	if (u <= 0) {
		return acc
	} else {
		return xaireBitlenLoop(alDiv(u, 2), (acc + 1))
	}
}

// Counts leading zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.clz.
func xaireClz64(a any) any {
	u := xaireUwrap(a, 64)
	if (u == 0) {
		return 64
	} else {
		return (64 - xaireBitlenLoop(u, 0))
	}
}

// Tail-recursive trailing-zero counter that halts at the lowest set bit.
func xaireCtzLoop(u any, acc any) any {
	if ((u <= 0) || (alMod(u, 2) == 1)) {
		return acc
	} else {
		return xaireCtzLoop(alDiv(u, 2), (acc + 1))
	}
}

// Counts trailing zeros in a 64-bit unsigned value, returning 64 for zero per AIR-L l.ctz.
func xaireCtz64(a any) any {
	u := xaireUwrap(a, 64)
	if (u == 0) {
		return 64
	} else {
		return xaireCtzLoop(u, 0)
	}
}

// Tail-recursive byte-reversal loop shifting one octet per step for l.bswap.
func xaireBswapLoop(u any, nbytes any, acc any) any {
	if (nbytes <= 0) {
		return acc
	} else {
		return xaireBswapLoop(alDiv(u, 256), (nbytes - 1), ((acc * 256) + alMod(u, 256)))
	}
}

// Reverses byte order of a w-bit integer and re-wraps as signed for AIR-L l.bswap.
func xaireBswap(a any, w any) any {
	nb := alDiv(w, 8)
	return xaireIntWrap(xaireBswapLoop(xaireUwrap(a, w), nb, 0), w)
}

// Performs 32-bit right rotation modulo 32, wrapping signed only when the destination width is i32.
func xaireRotr32(a any, k any, w any) any {
	u := xaireUwrap(a, 32)
	r := alMod(k, 32)
	res := func() any {
		if (r == 0) {
			return u
		} else {
			p := xairePow2(r)
			p2 := xairePow2((32 - r))
			lo := alMod(u, p)
			hi := alDiv(u, p)
			return ((lo * p2) + hi)
		}
	}()
	if (w == 32) {
		return xaireIntWrap(res, 32)
	} else {
		return res
	}
}

// Truncated-toward-zero integer division matching x86-64 IDIV/AIR-L l.sdiv semantics.
func xaireTruncDiv(a any, b any) any {
	neg := (!(alEqual((a < 0), (b < 0))))
	aa := func() any { if (a < 0) { return (0 - a) }; return a }()
	bb := func() any { if (b < 0) { return (0 - b) }; return b }()
	q := alDiv(aa, bb)
	if alTruthy(neg) {
		return (0 - q)
	} else {
		return q
	}
}

// Truncated-toward-zero integer remainder whose sign matches the dividend for AIR-L l.srem.
func xaireTruncRem(a any, b any) any {
	return (a - (xaireTruncDiv(a, b) * b))
}

// Tail-recursive counter for computing proper-list length without host stack growth.
func xaireListLenLoop[A any](xs []A, n int64) int64 {
	if (xs == nil) {
		return n
	} else {
		return xaireListLenLoop(alTail(xs), alWrap((n + 1)))
	}
}

// Computes the length of a proper list in O(n) tail-recursively.
func xaireListLen[A any](xs []A) int64 {
	return xaireListLenLoop(xs, 0)
}

// Verifies that a host value is a nil-terminated proper list (rejecting dotted pairs).
func xaireProperListP(xs any) bool {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		return xaireProperListP(alTail(xs))
	} else {
		return nil
	}
}

// Tail-recursively reverses a prefix list onto a tail list.
func xaireRevAppend[A any](rxs []A, tail []A) []A {
	if (rxs == nil) {
		return tail
	} else {
		return xaireRevAppend(alTail(rxs), alCons(alHead(rxs), tail))
	}
}

// Tail-recursive list concatenation built on reverse and xaire-rev-append.
func xaireAppend[A any](xs []A, ys []A) []A {
	return xaireRevAppend(reverse(xs), ys)
}

// Tail-recursive loop rebuilding a list with one indexed element replaced.
func xaireListSetLoop[A any](xs []A, idx int64, v A, i int64, acc []A) []A {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaireListSetLoop(
			alTail(xs),
			idx,
			v,
			(i + 1),
			alCons(func() any { if (i == idx) { return v }; return alHead(xs) }(), acc),
		)
	}
}

// Functional indexed update for struct field lists without mutating host state.
func xaireListSet[A any](xs []A, idx int64, v A) []A {
	return xaireListSetLoop(xs, idx, v, 0, nil)
}

// Tail-recursively checks whether every element of a list satisfies an effect-polymorphic unary predicate.
// !caps: !e
func xaireListEvery[A any](pred func(A) bool, xs []A) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(pred(alHead(xs))) {
		return xaireListEvery(pred, alTail(xs))
	} else {
		return nil
	}
}

// Tail-recursively maps an effect-polymorphic unary function over a list, preserving element order.
// !caps: !e
func xaireListMapLoop[A any, B any](f func(A) B, xs []A, acc []B) []B {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaireListMapLoop(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Tail-recursive loop interspersing single spaces between string fragments.
func xaireJoinSpLoop(xs XaaeStrList, acc XaaeStrList) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		nxt := alTail(xs)
		if (nxt == nil) {
			return bytesConcat(reverse(alCons(alHead(xs), acc)))
		} else {
			return xaireJoinSpLoop(nxt, alCons(" ", alCons(alHead(xs), acc)))
		}
	}
}

// Joins a list of formatted strings with spaces for multi-value and trap output.
func xaireJoinSp(xs XaaeStrList) string {
	if (xs == nil) {
		return ""
	} else {
		return xaireJoinSpLoop(xs, nil)
	}
}

// Decodes an ASCII hex digit code point to 0..15, returning -1 on invalid characters.
func xaireHexVal(cc int64) int64 {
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

// Tail-recursive hex accumulator returning nil if any character is non-hexadecimal.
func xaireParseHexLoop(s string, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		d := xaireHexVal(alAt(s, i))
		if (d < 0) {
			return nil
		} else {
			return xaireParseHexLoop(s, alWrap((i + 1)), n, ((acc * 16) + d))
		}
	}
}

// Parses an unsigned hexadecimal string for #x... IEEE-754 bit-pattern float literals.
func xaireParseHex(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else {
		return xaireParseHexLoop(s, 0, n, 0)
	}
}

// Checks that every character in a string slice is an ASCII decimal digit.
func xaireAllDigitsP(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else {
		cc := alAt(s, i)
		if ((cc >= 48) && (cc <= 57)) {
			return xaireAllDigitsP(s, alWrap((i + 1)), n)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Safely parses an optional-sign decimal integer string (e.g., --fuel), returning nil on invalid text.
func xaireParseIntStr(s string) any {
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if ((n > 1) && (alAt(s, 0) == 45) && alTruthy(xaireAllDigitsP(s, 1, n))) {
		return alInt(s)
	} else if alTruthy(xaireAllDigitsP(s, 0, n)) {
		return alInt(s)
	} else {
		return nil
	}
}

// Converts a nibble 0..15 to its lowercase ASCII hexadecimal single-byte string.
func xaireHexDigitCh(d int64) string {
	if (d < 10) {
		return bytesByte(alWrap((48 + d)))
	} else {
		return bytesByte(alWrap((87 + d)))
	}
}

// Tail-recursive unsigned integer to lowercase hex digit accumulator.
func xaireToHexLoop(u any, acc XaaeStrList) string {
	if (u == 0) {
		if (acc == nil) {
			return "0"
		} else {
			return bytesConcat(acc)
		}
	} else {
		return xaireToHexLoop(alDiv(u, 16), alCons(xaireHexDigitCh(alMod(u, 16)), acc))
	}
}

// Formats a 64-bit unsigned address or value in lowercase hexadecimal for diagnostics and ptr printing.
func xaireToHex(u any) string {
	return xaireToHexLoop(xaireUwrap(u, 64), nil)
}

// Normalizes an AIR symbol or string token to a non-empty identifier string (lowercasing strings).
func xaireIdentStr(x any) *string {
	if symbolp(x) {
		s := alStr(x)
		if (alLen(s) > 0) {
			return s
		} else {
			panic("non-exhaustive")
		}
	} else if stringp(x) {
		if (alLen(x) > 0) {
			return stringDowncase(x)
		} else {
			panic("non-exhaustive")
		}
	} else {
		return nil
	}
}

// Extracts a valid AIR SSA variable or parameter identifier, rejecting the reserved boolean symbol t.
func xaireValIdentStr(x any) *string {
	s := xaireIdentStr(x)
	if ((s == nil) || alEqual(s, "t")) {
		return nil
	} else {
		return s
	}
}

// Converts a host list to a host vector, handling the empty-list case cleanly.
func xaireListToVec[A any](xs []A) []A {
	if (xs == nil) {
		return []any{}
	} else {
		return alApply(vec, xs)
	}
}

// Tail-recursive reverse-index traversal converting a host vector into a list.
func xaireVecToListLoop[A any](v []A, i int64, acc []A) []A {
	if (i < 0) {
		return acc
	} else {
		return xaireVecToListLoop(v, alWrap((i - 1)), alCons(alVecRef(v, i), acc))
	}
}

// Materializes a host vector's elements as a list for uniform traversal and formatting.
func xaireVecToList[A any](v []A) []A {
	return xaireVecToListLoop(v, alWrap((alLen(v) - 1)), nil)
}

// Constant f64 value 2^64 used to accelerate large-exponent ldexp scaling.
func xaireF64Two64() float64 {
	return (f64(4294967296) * f64(4294967296))
}

// Constructs IEEE-754 negative zero (-0.0) to preserve signed-zero rounding rules.
func xaireF64NegZero() float64 {
	return (f64(0) * f64(-1))
}

// Constructs a canonical IEEE-754 quiet NaN via 0.0 / 0.0.
func xaireF64Nan() float64 {
	return (f64(0) / f64(0))
}

// Constructs IEEE-754 positive infinity (+inf).
func xaireF64Inf() float64 {
	return f64("inf")
}

// Constructs IEEE-754 negative infinity (-inf).
func xaireF64Ninf() float64 {
	return f64("-inf")
}

// Tests IEEE-754 NaN via reflexivity failure (x != x).
func xaireF64NanP(x float64) bool {
	return (!(x == x))
}

// Distinguishes -0.0 from +0.0 using the sign of 1.0 / x.
func xaireF64NegZeroP(x float64) bool {
	return ((x == f64(0)) && ((f64(1) / x) < f64(0)))
}

// Tail-recursive power-of-two scaling (x * 2^k) in 64-bit and 1-bit steps without libm.
func xaireF64Ldexp(x float64, k int64) float64 {
	if (k == 0) {
		return x
	} else if (k >= 64) {
		return xaireF64Ldexp((x * xaireF64Two64()), (k - 64))
	} else if (k >= 1) {
		return xaireF64Ldexp((x * f64(2)), (k - 1))
	} else if (k <= -64) {
		return xaireF64Ldexp((x / xaireF64Two64()), (k + 64))
	} else {
		return xaireF64Ldexp((x / f64(2)), (k + 1))
	}
}

// Decodes a raw 64-bit IEEE-754 bit pattern (wrapped to [0, 2^64 - 1]) into the f64 with exactly those bits, NaN
// payloads included, as AIR-L `l.bitcast` does on hardware.
func xaireBitsToF64(u64 any) float64 {
	return bitsToF64(xaireUwrap(u64, 64))
}

// Returns its argument with no static type, so the bit pattern below stays untyped like the field arithmetic its
// callers do on it (each extracts fixnum-sized fields from the 64-bit word).
// local
func xaireUntyped(v any) any {
	return v
}

// Encodes an f64 into its exact unsigned 64-bit IEEE-754 bit pattern (signed zeros and NaN payloads included).
func xaireF64ToBits(x float64) any {
	return xaireUntyped(f64ToBits(x))
}

// Decodes a 32-bit IEEE-754 binary32 bit pattern into an exact f64 representation.
func xaireBits32ToF64(u32 any) float64 {
	u := xaireUwrap(u32, 32)
	p31 := 2147483648
	p23 := 8388608
	sign := alDiv(u, p31)
	rem1 := alMod(u, p31)
	exp := alDiv(rem1, p23)
	frac := alMod(rem1, p23)
	mag := func() any {
		if (exp == 255) {
			return xaireF64Inf()
		} else if (exp == 0) {
			if (frac == 0) {
				return f64(0)
			} else {
				return xaireF64Ldexp(f64(frac), -149)
			}
		} else {
			return xaireF64Ldexp(f64((p23 + frac)), (exp - 150))
		}
	}()
	if (exp == 255) {
		return xaireBitsToF64(((sign * alBigInt("9223372036854775808")) + 9218868437227405312 + (frac * 536870912)))
	} else if (sign == 1) {
		return (mag * f64(-1))
	} else {
		return mag
	}
}

// Rounds an f64 to IEEE-754 binary32 bits using exact round-to-nearest-even across normal and subnormal ranges.
func xaireF64ToBits32(x float64) int64 {
	if alTruthy(xaireF64NanP(x)) {
		u := xaireF64ToBits(x)
		sign := alDiv(u, alBigInt("9223372036854775808"))
		payload := alDiv(alMod(u, 4503599627370496), 536870912)
		return ((sign * 2147483648) + 2139095040 + func() any { if (payload == 0) { return 4194304 }; return payload }())
	} else if (x == xaireF64Inf()) {
		return 2139095040
	} else if (x == xaireF64Ninf()) {
		return 4286578688
	} else if (x == f64(0)) {
		if alTruthy(xaireF64NegZeroP(x)) {
			return 2147483648
		} else {
			return 0
		}
	} else {
		u64 := xaireF64ToBits(x)
		p52 := 4503599627370496
		sign := alDiv(u64, xaireI64Half())
		rem1 := alMod(u64, xaireI64Half())
		exp64 := alDiv(rem1, p52)
		frac64 := alMod(rem1, p52)
		mant53 := (p52 + frac64)
		e64 := (exp64 - 1075)
		sb32 := (sign * 2147483648)
		if (e64 <= -203) {
			return sb32
		} else {
			shift := (-126 - (e64 + 52))
			totalR := func() any { if (shift > 0) { return (29 + shift) }; return 29 }()
			den := xairePow2(totalR)
			q := alDiv(mant53, den)
			rem := alMod(mant53, den)
			half := alDiv(den, 2)
			up := ((rem > half) || ((rem == half) && (alMod(q, 2) == 1)))
			q1 := func() any { if alTruthy(up) { return (q + 1) }; return q }()
			if (shift > 0) {
				if (q1 >= 8388608) {
					return (sb32 + 8388608)
				} else {
					return (sb32 + q1)
				}
			} else {
				exp32 := ((exp64 - 896) + func() any { if (q1 >= 16777216) { return 1 }; return 0 }())
				q2 := func() any { if (q1 >= 16777216) { return alDiv(q1, 2) }; return q1 }()
				if (exp32 >= 255) {
					return (sb32 + 2139095040)
				} else {
					return (sb32 + ((exp32 * 8388608) + (q2 - 8388608)))
				}
			}
		}
	}
}

// Normalize the nonzero binary16 subnormal significand before rebiasing it to binary32.
// local
func xaireF16Subnormal(frac int64, exp int64) int64 {
	if (frac < 1024) {
		return xaireF16Subnormal(alWrap(alShl(frac, 1)), alWrap((exp - 1)))
	} else {
		return (alWrap(alShl(exp, 23)) | alWrap(alShl((frac & 1023), 13)))
	}
}

// Widen raw binary16 bits to binary32, preserving NaN sign/payload and setting the quiet bit.
func xaireF16WidenBits(bits int64) int64 {
	sign := alWrap(alShl((bits & 32768), 16))
	exp := (alShr(bits, 10) & 31)
	frac := (bits & 1023)
	mant := alWrap(alShl(frac, 13))
	return (sign | func() any {
		if (exp == 0) {
			if (frac == 0) {
				return 0
			} else {
				return xaireF16Subnormal(frac, 113)
			}
		} else if (exp == 31) {
			return (2139095040 | func() any { if (frac == 0) { return 0 }; return (mant | 4194304) }())
		} else {
			return (alWrap(alShl(alWrap((exp + 112)), 23)) | mant)
		}
	}())
}

// Drop low significand bits without using the host floating-point rounding mode.
// local
func xaireF16Rne(mant int64, shift int64) int64 {
	q := alShr(mant, shift)
	den := alWrap(alShl(1, shift))
	r := (mant & alWrap((den - 1)))
	half := alShr(den, 1)
	if ((r > half) || ((r == half) && ((q & 1) == 1))) {
		return alWrap((q + 1))
	} else {
		return q
	}
}

// Narrow raw binary32 to binary16 with one RNE step and a positive canonical NaN.
func xaireF16NarrowBits(bits int64) int64 {
	sign := (alShr(bits, 16) & 32768)
	exp := (alShr(bits, 23) & 255)
	frac := (bits & 8388607)
	if ((exp == 255) && (!(frac == 0))) {
		return 32256
	} else {
		return (sign | func() any {
			if (exp >= 143) {
				return 31744
			} else if (exp >= 113) {
				return alWrap((alWrap(alShl(alWrap((exp - 112)), 10)) + xaireF16Rne(frac, 13)))
			} else if (exp >= 102) {
				return xaireF16Rne((frac | 8388608), alWrap((126 - exp)))
			} else {
				return 0
			}
		}())
	}
}

// Rounds an f64 value to single-precision binary32 semantics via binary32 bit round-trip.
func xaireRoundF32(x float64) float64 {
	return xaireBits32ToF64(xaireF64ToBits32(x))
}

// Implements AIR-L l.cvt.i64.f64 truncating toward zero and returning INT64_MIN on NaN, inf, or |x| >= 2^63.
func xaireCvtF64ToI64(x float64) any {
	u := xaireF64ToBits(x)
	p52 := 4503599627370496
	sign := alDiv(u, xaireI64Half())
	rem1 := alMod(u, xaireI64Half())
	exp := alDiv(rem1, p52)
	frac := alMod(rem1, p52)
	if (exp == 2047) {
		return xaireI64Min()
	} else if (exp < 1023) {
		return 0
	} else {
		ub := (exp - 1023)
		if (ub >= 63) {
			return xaireI64Min()
		} else {
			m := (p52 + frac)
			mag := func() any { if (ub >= 52) { return (m * xairePow2((ub - 52))) }; return alDiv(m, xairePow2((52 - ub))) }()
			if (sign == 1) {
				return (0 - mag)
			} else {
				return mag
			}
		}
	}
}

// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) to binary64 round-to-nearest-even.
func xaireRoundDyadicF64(mag any, exp int64, sign int64) float64 {
	if (mag == 0) {
		if (sign == 1) {
			return xaireF64NegZero()
		} else {
			return f64(0)
		}
	} else {
		bl := xaireBitlenLoop(mag, 0)
		sh := (bl - 53)
		eTop := (exp + (bl - 1))
		if (eTop > 1023) {
			if (sign == 1) {
				return xaireF64Ninf()
			} else {
				return xaireF64Inf()
			}
		} else if (eTop < -1075) {
			if (sign == 1) {
				return xaireF64NegZero()
			} else {
				return f64(0)
			}
		} else {
			sh1 := func() any { if (eTop < -1022) { return (-1074 - exp) }; return sh }()
			mant := func() any {
				if (sh1 <= 0) {
					return (mag * xairePow2((0 - sh1)))
				} else {
					d := xairePow2(sh1)
					q := alDiv(mag, d)
					rem := alMod(mag, d)
					half := alDiv(d, 2)
					up := ((rem > half) || ((rem == half) && (alMod(q, 2) == 1)))
					if alTruthy(up) {
						return (q + 1)
					} else {
						return q
					}
				}
			}()
			exp1 := (exp + sh1)
			p52 := 4503599627370496
			p53 := 9007199254740992
			normMant := func() any { if (mant >= p53) { return alDiv(mant, 2) }; return mant }()
			normExp := func() any { if (mant >= p53) { return (exp1 + 1) }; return exp1 }()
			topE := (normExp + 52)
			if (topE > 1023) {
				if (sign == 1) {
					return xaireF64Ninf()
				} else {
					return xaireF64Inf()
				}
			} else if (normMant < p52) {
				return xaireBitsToF64(((sign * xaireI64Half()) + normMant))
			} else {
				biased := (topE + 1023)
				return xaireBitsToF64(((sign * xaireI64Half()) + ((biased * p52) + (normMant - p52))))
			}
		}
	}
}

// Rounds an exact arbitrary-precision dyadic integer (sign, mag * 2^exp) directly to binary32 without double rounding.
func xaireRoundDyadicF32(mag any, exp int64, sign int64) float64 {
	if (mag == 0) {
		if (sign == 1) {
			return xaireF64NegZero()
		} else {
			return f64(0)
		}
	} else {
		bl := xaireBitlenLoop(mag, 0)
		sh := (bl - 24)
		eTop := (exp + (bl - 1))
		if (eTop > 127) {
			if (sign == 1) {
				return xaireF64Ninf()
			} else {
				return xaireF64Inf()
			}
		} else if (eTop < -150) {
			if (sign == 1) {
				return xaireF64NegZero()
			} else {
				return f64(0)
			}
		} else {
			sh1 := func() any { if (eTop < -126) { return (-149 - exp) }; return sh }()
			mant := func() any {
				if (sh1 <= 0) {
					return (mag * xairePow2((0 - sh1)))
				} else {
					d := xairePow2(sh1)
					q := alDiv(mag, d)
					rem := alMod(mag, d)
					half := alDiv(d, 2)
					up := ((rem > half) || ((rem == half) && (alMod(q, 2) == 1)))
					if alTruthy(up) {
						return (q + 1)
					} else {
						return q
					}
				}
			}()
			exp1 := (exp + sh1)
			p23 := 8388608
			p24 := 16777216
			normMant := func() any { if (mant >= p24) { return alDiv(mant, 2) }; return mant }()
			normExp := func() any { if (mant >= p24) { return (exp1 + 1) }; return exp1 }()
			topE := (normExp + 23)
			if (topE > 127) {
				if (sign == 1) {
					return xaireF64Ninf()
				} else {
					return xaireF64Inf()
				}
			} else if (normMant < p23) {
				return xaireBits32ToF64(((sign * 2147483648) + normMant))
			} else {
				biased := (topE + 127)
				return xaireBits32ToF64(((sign * 2147483648) + ((biased * p23) + (normMant - p23))))
			}
		}
	}
}

// Unpacks a finite f64 into exact integer components (list sign significand exponent) for software FMA.
func xaireF64UnpackFin(x float64) XaaeIntList {
	u := xaireF64ToBits(x)
	p52 := 4503599627370496
	sign := alDiv(u, xaireI64Half())
	rem1 := alMod(u, xaireI64Half())
	exp := alDiv(rem1, p52)
	frac := alMod(rem1, p52)
	if ((exp == 0) && (frac == 0)) {
		return []any{sign, 0, 0}
	} else if (exp == 0) {
		return []any{sign, frac, -1074}
	} else {
		return []any{sign, (p52 + frac), (exp - 1075)}
	}
}

// Use the portable FMA NaN rather than relying on the host's invalid-operation sign and payload.
// local
func xaireFmaNan() float64 {
	return xaireBitsToF64(9221120237041090560)
}

// Computes single-rounding IEEE-754 fused multiply-add (a*b + c) for f64/f32 using exact BigInt arithmetic and sticky bits.
func xaireFmaCore(a float64, b float64, c float64, isF32 bool) float64 {
	if (alTruthy(xaireF64NanP(a)) || alTruthy(xaireF64NanP(b)) || alTruthy(xaireF64NanP(c))) {
		return xaireFmaNan()
	} else if ((a == xaireF64Inf()) || (a == xaireF64Ninf()) || (b == xaireF64Inf()) || (b == xaireF64Ninf())) {
		if ((a == f64(0)) || (b == f64(0))) {
			return xaireFmaNan()
		} else {
			p := (a * b)
			pneg := (p < f64(0))
			if ((c == xaireF64Inf()) && alTruthy(pneg)) {
				return xaireFmaNan()
			} else if ((c == xaireF64Ninf()) && (!alTruthy(pneg))) {
				return xaireFmaNan()
			} else {
				return p
			}
		}
	} else if ((c == xaireF64Inf()) || (c == xaireF64Ninf())) {
		return c
	} else {
		ua := xaireF64UnpackFin(a)
		ub := xaireF64UnpackFin(b)
		uc := xaireF64UnpackFin(c)
		sa := nth(0, ua)
		ma := nth(1, ua)
		ea := nth(2, ua)
		sb := nth(0, ub)
		mb := nth(1, ub)
		eb := nth(2, ub)
		sc := nth(0, uc)
		mc := nth(1, uc)
		ec := nth(2, uc)
		psign := func() any { if (sa == sb) { return 0 }; return 1 }()
		pmag := (ma * mb)
		pexp := (ea + eb)
		if ((pmag == 0) && (mc == 0)) {
			if ((psign == 1) && (sc == 1)) {
				return xaireF64NegZero()
			} else {
				return f64(0)
			}
		} else if (pmag == 0) {
			if alTruthy(isF32) {
				return xaireRoundF32(c)
			} else {
				return c
			}
		} else if (mc == 0) {
			if alTruthy(isF32) {
				return xaireRoundDyadicF32(pmag, pexp, psign)
			} else {
				return xaireRoundDyadicF64(pmag, pexp, psign)
			}
		} else {
			pSigned := func() any { if (psign == 1) { return (0 - pmag) }; return pmag }()
			cSigned := func() any { if (sc == 1) { return (0 - mc) }; return mc }()
			diff := (pexp - ec)
			if (diff > 120) {
				sh := (diff - 120)
				d := xairePow2(sh)
				cHi := xaireTruncDiv(cSigned, d)
				cStk := func() any {
					if (alMod(cSigned, d) == 0) {
						return 0
					} else if (cSigned < 0) {
						return -1
					} else {
						return 1
					}
				}()
				pSc := (pSigned * xairePow2(120))
				tot := (pSc + (cHi + cStk))
				tsign := func() any { if (tot < 0) { return 1 }; return 0 }()
				tmag := func() any { if (tot < 0) { return (0 - tot) }; return tot }()
				if (tot == 0) {
					return f64(0)
				} else if alTruthy(isF32) {
					return xaireRoundDyadicF32(tmag, (pexp - 120), tsign)
				} else {
					return xaireRoundDyadicF64(tmag, (pexp - 120), tsign)
				}
			} else if (diff < -120) {
				sh := (-120 - diff)
				d := xairePow2(sh)
				pHi := xaireTruncDiv(pSigned, d)
				pStk := func() any {
					if (alMod(pSigned, d) == 0) {
						return 0
					} else if (pSigned < 0) {
						return -1
					} else {
						return 1
					}
				}()
				cSc := (cSigned * xairePow2(120))
				tot := (cSc + (pHi + pStk))
				tsign := func() any { if (tot < 0) { return 1 }; return 0 }()
				tmag := func() any { if (tot < 0) { return (0 - tot) }; return tot }()
				if (tot == 0) {
					return f64(0)
				} else if alTruthy(isF32) {
					return xaireRoundDyadicF32(tmag, (ec - 120), tsign)
				} else {
					return xaireRoundDyadicF64(tmag, (ec - 120), tsign)
				}
			} else {
				baseE := func() any { if (pexp < ec) { return pexp }; return ec }()
				pSc := (pSigned * xairePow2((pexp - baseE)))
				cSc := (cSigned * xairePow2((ec - baseE)))
				tot := (pSc + cSc)
				if (tot == 0) {
					return f64(0)
				} else {
					tsign := func() any { if (tot < 0) { return 1 }; return 0 }()
					tmag := func() any { if (tot < 0) { return (0 - tot) }; return tot }()
					if alTruthy(isF32) {
						return xaireRoundDyadicF32(tmag, baseE, tsign)
					} else {
						return xaireRoundDyadicF64(tmag, baseE, tsign)
					}
				}
			}
		}
	}
}

// Double-precision single-rounding FMA wrapper for AIR-L l.fma and SIMD f64 v.fma.
func xaireF64Fma(a float64, b float64, c float64) float64 {
	return xaireFmaCore(a, b, c, nil)
}

// Single-precision single-rounding FMA wrapper avoiding double rounding via direct binary32 rounding.
func xaireF32Fma(a float64, b float64, c float64) float64 {
	return xaireFmaCore(a, b, c, true)
}

// Flip the IEEE-754 sign bit of `x` without rounding (exact for signed zeros, subnormals, Infs, and NaNs).
func xaireF64NegBits(x float64) float64 {
	u := xaireF64ToBits(x)
	h := xaireI64Half()
	return xaireBitsToF64(func() any { if (u >= h) { return (u - h) }; return (u + h) }())
}

// Evaluates ordered and unordered IEEE-754 floating-point comparison predicates for AIR-L l.fcmp.
func xaireFcmp(pred string, a float64, b float64) bool {
	ord := ((a == a) && (b == b))
	if (alEqual(pred, "eq") || alEqual(pred, "oeq") || alEqual(pred, "==")) {
		return (alTruthy(ord) && (a == b))
	} else if (alEqual(pred, "ne") || alEqual(pred, "une") || alEqual(pred, "!=")) {
		return ((!alTruthy(ord)) || (!(a == b)))
	} else if alEqual(pred, "one") {
		return (alTruthy(ord) && (!(a == b)))
	} else if alEqual(pred, "ueq") {
		return ((!alTruthy(ord)) || (a == b))
	} else if (alEqual(pred, "lt") || alEqual(pred, "olt") || alEqual(pred, "<")) {
		return (alTruthy(ord) && (a < b))
	} else if (alEqual(pred, "le") || alEqual(pred, "ole") || alEqual(pred, "<=")) {
		return (alTruthy(ord) && ((a < b) || (a == b)))
	} else if (alEqual(pred, "gt") || alEqual(pred, "ogt") || alEqual(pred, ">")) {
		return (alTruthy(ord) && (a > b))
	} else if (alEqual(pred, "ge") || alEqual(pred, "oge") || alEqual(pred, ">=")) {
		return (alTruthy(ord) && ((a > b) || (a == b)))
	} else if alEqual(pred, "ult") {
		return ((!alTruthy(ord)) || (a < b))
	} else if alEqual(pred, "ule") {
		return ((!alTruthy(ord)) || (a < b) || (a == b))
	} else if alEqual(pred, "ugt") {
		return ((!alTruthy(ord)) || (a > b))
	} else if alEqual(pred, "uge") {
		return ((!alTruthy(ord)) || (a > b) || (a == b))
	} else if alEqual(pred, "ord") {
		return ord
	} else if alEqual(pred, "uno") {
		return (!alTruthy(ord))
	} else {
		return (alTruthy(ord) && (a == b))
	}
}

// Wraps a signed 64-bit wrapped integer as a tagged AIR-L raw i64 runtime value.
func xaireMkI64(n any) any {
	return []any{alSym("xaire-i64"), xaireI64Wrap(n)}
}

// Wraps an integer masked to the signed bit width of an AIR integer type as a raw i64 value.
func xaireMkIntTyped(n any, ty any) any {
	return []any{alSym("xaire-i64"), xaireIntWrap(n, xaireTypeBits(ty))}
}

// Wraps an unboxed host f64 as a tagged AIR-L raw float value.
func xaireMkF64(x any) any {
	return []any{alSym("xaire-f64"), x}
}

// Wraps an unsigned 64-bit address as a tagged AIR-L raw pointer value.
func xaireMkPtr(addr any) any {
	return []any{alSym("xaire-ptr"), xaireUwrap(addr, 64)}
}

// Wraps a boolean condition as a tagged AIR b1 value using pre-allocated singleton pairs.
func xaireMkB1(b any) any {
	if (b == nil) {
		return []any{alSym("xaire-b1"), nil}
	} else {
		return []any{alSym("xaire-b1"), true}
	}
}

// Constructs a tagged SIMD vector value pairing its element type name with a list of raw lane values.
func xaireMkVec(ety any, elems any) any {
	return []any{alSym("xaire-vec"), ety, elems}
}

// Constructs a tagged AIR-L heap reference pairing a 64-bit aligned base address with a 3-bit Alien value tag.
func xaireMkHref(addr any, tag any) any {
	return []any{alSym("xaire-href"), xaireUwrap(addr, 64), tag}
}

// Constructs a tagged AIR-H closure value holding the target function name and captured environment list.
func xaireMkClo(fnName any, caps any) any {
	return []any{alSym("xaire-clo"), fnName, caps}
}

// Constructs a tagged AIR-H struct value pairing its kind name with an ordered field list.
func xaireMkStruct(kind any, fields any) any {
	return []any{alSym("xaire-struct"), kind, fields}
}

// Wraps an arena-allocated value with its generation id so use-after-free can be detected after arena exit.
func xaireMkAobj(gen any, payload any) any {
	return []any{alSym("xaire-aobj"), gen, payload}
}

// Checks whether a runtime value is an internal tagged record with a specific symbol head.
func xaireTagHeadP(v any, tag AlSym) bool {
	return (pairp(v) && alEq(alHead(v), tag))
}

// Recognizes unboxed AIR-L raw values (i64, f64, ptr, b1, SIMD vec) distinct from boxed val objects.
func xaireRawP(v any) bool {
	return (pairp(v) &&
		(alEq(alHead(v), alSym("xaire-i64")) ||
			alEq(alHead(v), alSym("xaire-f64")) ||
			alEq(alHead(v), alSym("xaire-ptr")) ||
			alEq(alHead(v), alSym("xaire-b1")) ||
			alEq(alHead(v), alSym("xaire-vec"))))
}

// Wraps a closure thunk as an interpreter future value for `rt_b_future`/`rt_b_force`.
func xaireMkFut(clo any) any {
	return []any{alSym("xaire-fut"), clo}
}

// Recognizes interpreter-internal boxed wrapper records that must not be treated as user cons pairs.
func xaireSpecialValP(v any) bool {
	return (pairp(v) &&
		(alEq(alHead(v), alSym("xaire-href")) ||
			alEq(alHead(v), alSym("xaire-clo")) ||
			alEq(alHead(v), alSym("xaire-fut")) ||
			alEq(alHead(v), alSym("xaire-struct")) ||
			alEq(alHead(v), alSym("xaire-aobj")) ||
			alEq(alHead(v), alSym("xaire-hamt-fallback"))))
}

// Extracts an integer from raw i64/ptr/b1 or boxed integer values for permissive AIR-L integer consumers.
func xaireUnwrapInt(v any) any {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-i64"))) {
		return nth(1, v)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-ptr"))) {
		return nth(1, v)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-b1"))) {
		if alTruthy(nth(1, v)) {
			return 1
		} else {
			return 0
		}
	} else if numberp(v) {
		return v
	} else {
		return nil
	}
}

// Extracts an integer only from raw i64 or boxed integer values, rejecting pointers and b1 booleans.
func xaireUnwrapStrictInt(v any) any {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-i64"))) {
		return nth(1, v)
	} else if numberp(v) {
		return v
	} else {
		return nil
	}
}

// Extracts a host f64 from either a raw xaire-f64 wrapper or a boxed host f64.
func xaireUnwrapF64(v any) any {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-f64"))) {
		return nth(1, v)
	} else if f64p(v) {
		return v
	} else {
		return nil
	}
}

// Interprets a b1, raw i64 (nonzero), or boxed val (non-nil) as a branch/select truth value.
func xaireB1TrueP(v any) bool {
	if pairp(v) {
		h := alHead(v)
		if alEq(h, alSym("xaire-b1")) {
			return (!(alHead(alTail(v)) == nil))
		} else if alEq(h, alSym("xaire-i64")) {
			return (!(alHead(alTail(v)) == 0))
		} else {
			return true
		}
	} else {
		return (!(v == nil))
	}
}

// Dereference arena wrapper (checking dead_gens). Returns (values ok v-or-trap).
func xaireDeref(v any, deadGens XaaeGenSet) (bool, any) {
	if (pairp(v) && alEq(alHead(v), alSym("xaire-aobj"))) {
		gen := alHead(alTail(v))
		payload := alHead(alTail(alTail(v)))
		if alHas(deadGens, gen) {
			return nil, []any{
				alSym("trap"),
				"arena-use-after-free",
				alCat("deref of dead arena generation ", alStr(gen)),
			}
		} else {
			return xaireDeref(payload, deadGens)
		}
	} else {
		return true, v
	}
}

// Tags a newly allocated value with the innermost active arena generation, or leaves it bare outside arenas.
func xaireWrapArena(v any, arenaStack XaaeArenaStack) any {
	if (arenaStack == nil) {
		return v
	} else {
		return xaireMkAobj(alHead(alHead(arenaStack)), v)
	}
}

// Tail-recursive deep check ensuring no nested dead arena objects exist
// Prepends a list of values onto the dead-arena traversal worklist.
func xairePushAllWl[A any](xs []A, wl []A) []A {
	if (xs == nil) {
		return wl
	} else {
		return xairePushAllWl(alTail(xs), alCons(alHead(xs), wl))
	}
}

// Pushes all keys and values of a map onto the dead-arena traversal worklist.
func xairePushMapWl[Kt any, Vt any](ks []Kt, m map[Kt]Vt, wl XaaeAnyList) XaaeAnyList {
	if (ks == nil) {
		return wl
	} else {
		k := alHead(ks)
		return xairePushMapWl(alTail(ks), m, alCons(k, alCons(m[k], wl)))
	}
}

// Iteratively walks nested values and hrefs via an explicit worklist, trapping on any dead arena generation.
func xaireCheckNoDeadWl(wl XaaeAnyList, deadGens XaaeGenSet, agen XaaeIntMap) (bool, any) {
	if (wl == nil) {
		return true, nil
	} else {
		cur := alHead(wl)
		rem := alTail(wl)
		ok, dv := xaireDeref(cur, deadGens)
		if (ok == nil) {
			return nil, dv
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
			addr := nth(1, dv)
			g := alGet(agen, addr)
			if (numberp(g) && alHas(deadGens, g)) {
				return nil, []any{alSym("trap"), "arena-use-after-free", alCat("dead arena href 0x", xaireToHex(addr))}
			} else {
				return xaireCheckNoDeadWl(rem, deadGens, agen)
			}
		} else if alTruthy(xaireRawP(dv)) {
			return xaireCheckNoDeadWl(rem, deadGens, agen)
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-clo"))) {
			return xaireCheckNoDeadWl(xairePushAllWl(nth(2, dv), rem), deadGens, agen)
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-fut"))) {
			return xaireCheckNoDeadWl(alCons(nth(1, dv), rem), deadGens, agen)
		} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
			return xaireCheckNoDeadWl(xairePushAllWl(nth(2, dv), rem), deadGens, agen)
		} else if pairp(dv) {
			return xaireCheckNoDeadWl(alCons(alHead(dv), alCons(alTail(dv), rem)), deadGens, agen)
		} else if vecp(dv) {
			return xaireCheckNoDeadWl(xairePushAllWl(xaireVecToList(dv), rem), deadGens, agen)
		} else if mapp(dv) {
			return xaireCheckNoDeadWl(xairePushMapWl(mapKeys(dv), dv, rem), deadGens, agen)
		} else {
			return xaireCheckNoDeadWl(rem, deadGens, agen)
		}
	}
}

// Tail-recursive deep structural equality (checking dead-gens at every level; closures compared by eq)
// Pushes element-wise pairs from two lists onto the deep structural-equality worklist.
func xairePushZipWl[A any, B any](xs []A, ys []B, wl XaaePairList[A, B]) XaaePairList[A, B] {
	if ((xs == nil) || (ys == nil)) {
		return wl
	} else {
		return xairePushZipWl(alTail(xs), alTail(ys), alCons(alCons(alHead(xs), alHead(ys)), wl))
	}
}

// Verifies matching map keys and pushes corresponding value pairs onto the deep equality worklist.
func xairePushMapCmpWl[Kt any, Vt any](ks []Kt, m1 map[Kt]Vt, m2 map[Kt]Vt, wl XaaePairList[Vt, Vt]) (bool, XaaePairList[Vt, Vt]) {
	if (ks == nil) {
		return true, wl
	} else {
		k := alHead(ks)
		if (!(alHas(m2, k))) {
			return nil, nil
		} else {
			return xairePushMapCmpWl(alTail(ks), m1, m2, alCons(alCons(m1[k], m2[k]), wl))
		}
	}
}

// Accumulates 32-bit little-endian unsigned limbs of a tag-6 heap BigInt href from highest to lowest limb.
func xaireHrefBigintMag(mem XaaeMemMap, addr any, i int64, acc any) any {
	if (i < 0) {
		return acc
	} else {
		limb := xaireReadBytesLeLoop(mem, (addr + 24 + (i * 4)), 0, 4, 0)
		return xaireHrefBigintMag(mem, addr, (i - 1), ((acc * 4294967296) + limb))
	}
}

// Reconstructs the signed host integer value of a tag-6 heap BigInt href (header kind 48, sign at +8, nlimbs at +16, u32 limbs at +24).
func xaireHrefBigintVal(addr any, mem XaaeMemMap) any {
	hk := xaireHrefHdrKind(addr, mem)
	sign := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
	nl := xaireUnwrapInt(xaireMemLoad(mem, (addr + 16), "i64"))
	if (numberp(hk) && (hk == 48) && numberp(sign) && numberp(nl) && (nl >= 0) && (nl <= 16384)) {
		mag := xaireHrefBigintMag(mem, addr, (nl - 1), 0)
		if (sign < 0) {
			return (0 - mag)
		} else {
			return mag
		}
	} else {
		return nil
	}
}

// Reads raw f64 or i64 fields from a kind-120/152 heap struct href (starting at offset 16 up to totb) as host values.
func xaireHrefRawStructFields(mem XaaeMemMap, addr any, off int64, totb int64, isF64 bool, acc XaaeAnyList) XaaeAnyList {
	if (off >= totb) {
		return reverse(acc)
	} else {
		el := func() any { if alTruthy(isF64) { return xaireUnwrapF64(xaireMemLoad(mem, (addr + off), "f64")) }; return xaireUnwrapInt(xaireMemLoad(mem, (addr + off), "i64")) }()
		return xaireHrefRawStructFields(mem, addr, (off + 8), totb, isF64, alCons(el, acc))
	}
}

// Validates a kind-104 heap vector length against a safe cap (65536) and header totb when present.
// local
func xaireHrefVecLenOkP(addr any, vlen any, mem XaaeMemMap) bool {
	return (numberp(vlen) &&
		(!f64p(vlen)) &&
		(vlen >= 0) &&
		(vlen <= 65536) &&
		alTruthy(func() any {
			tb := xaireHrefTotb(addr, mem)
			return ((tb == 0) || ((16 + (vlen * 8)) <= tb))
		}()))
}

// Validates a kind-120/152 raw-struct header byte count (8-byte aligned within [16, 524288]).
// local
func xaireHrefRawTotbOkP(totb any) bool {
	return (numberp(totb) && (!f64p(totb)) && (totb >= 16) && (totb <= 524288) && (alMod(totb, 8) == 0))
}

// Dereferences arena wrappers and reifies single-level heap hrefs (pairs, vecs, boxed f64, BigInt) from virtual memory.
func xaireDerefMem(v any, deadGens XaaeGenSet, mem XaaeMemMap) (bool, any) {
	if (!pairp(v)) {
		return true, v
	} else {
		ok, dv := xaireDeref(v, deadGens)
		if (ok == nil) {
			return nil, dv
		} else if (pairp(dv) && alEq(alHead(dv), alSym("xaire-href")) && (!(mem == nil))) {
			addr := alHead(alTail(dv))
			htag := alHead(alTail(alTail(dv)))
			if (htag == 1) {
				return true, alCons(xaireMemLoad(mem, (addr + 8), "val"), xaireMemLoad(mem, (addr + 16), "val"))
			} else if (htag == 5) {
				hk := xaireHrefHdrKind(addr, mem)
				if (numberp(hk) && (hk == 104)) {
					vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
					if alTruthy(xaireHrefVecLenOkP(addr, vlen, mem)) {
						return true, xaireListToVec(xaireHrefVecToList(mem, addr, 0, vlen, nil))
					} else {
						return true, dv
					}
				} else if (numberp(hk) && (hk == 216)) {
					return true, xaireUnwrapF64(xaireMemLoad(mem, (addr + 8), "f64"))
				} else {
					return true, dv
				}
			} else if (htag == 6) {
				iv := xaireHrefBigintVal(addr, mem)
				if numberp(iv) {
					return true, iv
				} else {
					return true, dv
				}
			} else {
				return true, dv
			}
		} else {
			return true, dv
		}
	}
}

// Walks a cons spine (unwrapping arena wrappers and tag-1 heap hrefs) with cycle detection and node budget.
func xaireReifyMemCollectSpine(cur any, mem XaaeMemMap, revAcc XaaeAnyList, vis XaaeGenSet, spVis XaaeGenSet, budget int64) any {
	if (budget <= 0) {
		return alValues(reverse(revAcc), cur, 0)
	} else if alTruthy(xaireTagHeadP(cur, alSym("xaire-aobj"))) {
		return xaireReifyMemCollectSpine(nth(2, cur), mem, revAcc, vis, spVis, alWrap((budget - 1)))
	} else if (cur == nil) {
		return alValues(reverse(revAcc), nil, budget)
	} else if (alTruthy(xaireTagHeadP(cur, alSym("xaire-href"))) && (nth(2, cur) == 1) && (!(mem == nil))) {
		addr := nth(1, cur)
		if (alHas(vis, addr) || alHas(spVis, addr)) {
			return alValues(reverse(revAcc), cur, budget)
		} else {
			return xaireReifyMemCollectSpine(
				xaireMemLoad(mem, (addr + 16), "val"),
				mem,
				alCons(xaireMemLoad(mem, (addr + 8), "val"), revAcc),
				vis,
				alPut(spVis, addr, true),
				alWrap((budget - 1)),
			)
		}
	} else if (pairp(cur) && (!alTruthy(xaireRawP(cur))) && (!alTruthy(xaireSpecialValP(cur)))) {
		return xaireReifyMemCollectSpine(
			alTail(cur),
			mem,
			alCons(alHead(cur), revAcc),
			vis,
			spVis,
			alWrap((budget - 1)),
		)
	} else {
		return alValues(reverse(revAcc), cur, budget)
	}
}

// Enters an AIR-L heap href during iterative reification, bounding cycles, DAG expansion, and forged header sizes.
// local
func xaireReifyEnterHref(v any, stk XaaeAnyList, mem XaaeMemMap, vis XaaeGenSet, budget int64) any {
	addr := nth(1, v)
	htag := nth(2, v)
	if ((budget <= 0) || alHas(vis, addr)) {
		return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, budget)
	} else {
		vis1 := alPut(vis, addr, true)
		stk1 := alCons([]any{alSym("leave-href"), addr}, stk)
		b1 := alWrap((budget - 1))
		if (htag == 1) {
			elems, tail, b2 := xaireReifyMemCollectSpine(v, mem, nil, vis, map[any]any{}, b1)
			if (elems == nil) {
				return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b2)
			} else {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(elems),
					alCons([]any{alSym("list-elems"), alTail(elems), nil, (!(tail == nil)), tail}, stk1),
					mem,
					vis1,
					b2,
				)
			}
		} else if (htag == 5) {
			hk := xaireHrefHdrKind(addr, mem)
			if (numberp(hk) && (hk == 104)) {
				vlen := xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64"))
				if (alTruthy(xaireHrefVecLenOkP(addr, vlen, mem)) && (vlen <= b1)) {
					items := xaireHrefVecToList(mem, addr, 0, vlen, nil)
					if (items == nil) {
						return xaireReifyMemLoop(alSym("ret"), []any{}, stk, mem, vis, b1)
					} else {
						return xaireReifyMemLoop(
							alSym("enter"),
							alHead(items),
							alCons([]any{alSym("vec-items"), alTail(items), nil}, stk1),
							mem,
							vis1,
							alWrap((b1 - vlen)),
						)
					}
				} else {
					return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b1)
				}
			} else if (numberp(hk) && ((hk == 120) || (hk == 152))) {
				totb := xaireHrefTotb(addr, mem)
				if (alTruthy(xaireHrefRawTotbOkP(totb)) && (alDiv((totb - 16), 8) <= b1)) {
					fs := xaireHrefRawStructFields(mem, addr, 16, totb, (hk == 120), nil)
					return xaireReifyMemLoop(
						alSym("enter"),
						xaireMemLoad(mem, (addr + 8), "val"),
						alCons([]any{alSym("raw-struct"), fs}, stk1),
						mem,
						vis1,
						alWrap((b1 - alDiv((totb - 16), 8))),
					)
				} else {
					return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b1)
				}
			} else if (numberp(hk) && (hk == 216)) {
				return xaireReifyMemLoop(
					alSym("ret"),
					xaireUnwrapF64(xaireMemLoad(mem, (addr + 8), "f64")),
					stk,
					mem,
					vis,
					b1,
				)
			} else {
				return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b1)
			}
		} else if (htag == 6) {
			iv := xaireHrefBigintVal(addr, mem)
			return xaireReifyMemLoop(
				alSym("ret"),
				func() any { if numberp(iv) { return iv }; return v }(),
				stk,
				mem,
				vis,
				b1,
			)
		} else {
			return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b1)
		}
	}
}

// Explicit-stack iterative loop materializing AIR-L heap hrefs and arena wrappers with cycle and work-budget bounds.
func xaireReifyMemLoop(mode AlSym, v any, stk XaaeAnyList, mem XaaeMemMap, vis XaaeGenSet, budget int64) any {
	if alEq(mode, alSym("enter")) {
		if (budget <= 0) {
			return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, 0)
		} else if alTruthy(xaireTagHeadP(v, alSym("xaire-aobj"))) {
			return xaireReifyMemLoop(alSym("enter"), nth(2, v), stk, mem, vis, alWrap((budget - 1)))
		} else if (alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) && (!(mem == nil))) {
			return xaireReifyEnterHref(v, stk, mem, vis, budget)
		} else if (pairp(v) && (!alTruthy(xaireRawP(v))) && (!alTruthy(xaireSpecialValP(v)))) {
			elems, tail, b2 := xaireReifyMemCollectSpine(v, mem, nil, vis, map[any]any{}, budget)
			if (elems == nil) {
				return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, b2)
			} else {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(elems),
					alCons([]any{alSym("list-elems"), alTail(elems), nil, (!(tail == nil)), tail}, stk),
					mem,
					vis,
					b2,
				)
			}
		} else if vecp(v) {
			items := xaireVecToList(v)
			if (items == nil) {
				return xaireReifyMemLoop(alSym("ret"), []any{}, stk, mem, vis, alWrap((budget - 1)))
			} else {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(items),
					alCons([]any{alSym("vec-items"), alTail(items), nil}, stk),
					mem,
					vis,
					alWrap((budget - 1)),
				)
			}
		} else if mapp(v) {
			kvs := xaireMapPlainPairs(v)
			if (kvs == nil) {
				return xaireReifyMemLoop(alSym("ret"), map[any]any{}, stk, mem, vis, alWrap((budget - 1)))
			} else {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(alHead(kvs)),
					alCons([]any{alSym("map-kvs"), alTail(kvs), nil, alSym("key"), alTail(alHead(kvs)), nil}, stk),
					mem,
					vis,
					alWrap((budget - 1)),
				)
			}
		} else {
			return xaireReifyMemLoop(alSym("ret"), v, stk, mem, vis, alWrap((budget - 1)))
		}
	} else if (stk == nil) {
		return v
	} else {
		fr := alHead(stk)
		rest := alTail(stk)
		ftag := alHead(fr)
		if alEq(ftag, alSym("leave-href")) {
			return xaireReifyMemLoop(alSym("ret"), v, rest, mem, alDel(vis, nth(1, fr)), budget)
		} else if alEq(ftag, alSym("vec-items")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			if (rem == nil) {
				return xaireReifyMemLoop(alSym("ret"), xaireListToVec(reverse(ndone)), rest, mem, vis, budget)
			} else {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("vec-items"), alTail(rem), ndone}, rest),
					mem,
					vis,
					budget,
				)
			}
		} else if alEq(ftag, alSym("raw-struct")) {
			return xaireReifyMemLoop(alSym("ret"), xaireListToVec(alCons(v, nth(1, fr))), rest, mem, vis, budget)
		} else if alEq(ftag, alSym("list-elems")) {
			rem := nth(1, fr)
			ndone := alCons(v, nth(2, fr))
			hasTail := nth(3, fr)
			rawTail := nth(4, fr)
			if (!(rem == nil)) {
				return xaireReifyMemLoop(
					alSym("enter"),
					alHead(rem),
					alCons([]any{alSym("list-elems"), alTail(rem), ndone, hasTail, rawTail}, rest),
					mem,
					vis,
					budget,
				)
			} else if alTruthy(hasTail) {
				return xaireReifyMemLoop(
					alSym("enter"),
					rawTail,
					alCons([]any{alSym("list-tail"), ndone}, rest),
					mem,
					vis,
					budget,
				)
			} else {
				return xaireReifyMemLoop(alSym("ret"), reverse(ndone), rest, mem, vis, budget)
			}
		} else if alEq(ftag, alSym("list-tail")) {
			return xaireReifyMemLoop(alSym("ret"), xaireRtAppendPrefix(nth(1, fr), v), rest, mem, vis, budget)
		} else {
			remKvs := nth(1, fr)
			phase := nth(3, fr)
			slot := nth(4, fr)
			rpairs := nth(5, fr)
			if alEq(phase, alSym("key")) {
				return xaireReifyMemLoop(
					alSym("enter"),
					slot,
					alCons([]any{alSym("map-kvs"), remKvs, nil, alSym("val"), v, rpairs}, rest),
					mem,
					vis,
					budget,
				)
			} else {
				np := alCons(alCons(slot, v), rpairs)
				if (remKvs == nil) {
					return xaireReifyMemLoop(alSym("ret"), xaireMapFromReified(np, map[any]any{}), rest, mem, vis, budget)
				} else {
					return xaireReifyMemLoop(
						alSym("enter"),
						alHead(alHead(remKvs)),
						alCons([]any{alSym("map-kvs"), alTail(remKvs), nil, alSym("key"), alTail(alHead(remKvs)), np}, rest),
						mem,
						vis,
						budget,
					)
				}
			}
		}
	}
}

// Host map of reified (key . value) entries; a key containing NaN gets its own entry with its value kept in the map's
// registry (as xaire-map-put-key does), so displaying the reified map still shows it.
func xaireMapFromReified(ps XaaePairList[any, any], m XaaeAnyMap) XaaeAnyMap {
	if (ps == nil) {
		return m
	} else {
		k := alHead(alHead(ps))
		v := alTail(alHead(ps))
		return xaireMapFromReified(
			alTail(ps),
			func() any { if alEqual(k, k) { return alPut(m, k, v) }; return alPut(alPut(m, k, xaireMkvTag), xaireNanregKey(), alCons([]any{xaireMkvTag, k, v, k}, xaireMapNanreg(m))) }(),
		)
	}
}

// Converts AIR-L heap hrefs (pairs, vecs, raw structs, boxed f64, BigInt) and arena wrappers into host values iteratively.
func xaireReifyMemVal(v any, mem XaaeMemMap) any {
	return xaireReifyMemLoop(alSym("enter"), v, nil, mem, map[any]any{}, 65536)
}

// Worklist walk: true when a (dereferenced) map key is an AIR-L heap href, or reaches an href, arena wrapper, or
// internal map-entry box (xaire-mkv / nanreg) through pairs, vectors, structs or maps; such keys need a canonical form
// because host `equal` would compare their addresses, generations, or internal wrapper boxes.
func xaireKeyCanonLoop(wl XaaeAnyList, top bool) bool {
	if (wl == nil) {
		return nil
	} else {
		v := alHead(wl)
		rem := alTail(wl)
		if alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) {
			return true
		} else if alTruthy(xaireTagHeadP(v, alSym("xaire-aobj"))) {
			if alTruthy(top) {
				return xaireKeyCanonLoop(alCons(nth(2, v), rem), nil)
			} else {
				return true
			}
		} else if alTruthy(xaireTagHeadP(v, alSym("xaire-struct"))) {
			return xaireKeyCanonLoop(append(nth(2, v), rem), nil)
		} else if (alTruthy(xaireMkvP(v)) || alTruthy(xaireNanregKeyP(v))) {
			return true
		} else if (pairp(v) && (!alTruthy(xaireRawP(v))) && (!alTruthy(xaireSpecialValP(v)))) {
			return xaireKeyCanonLoop(alCons(alHead(v), alCons(alTail(v), rem)), nil)
		} else if vecp(v) {
			return xaireKeyCanonLoop(append(xaireVecToList(v), rem), nil)
		} else if mapp(v) {
			return xaireKeyCanonLoop(xairePushMapWl(mapKeys(v), v, rem), nil)
		} else {
			return xaireKeyCanonLoop(rem, nil)
		}
	}
}

// Canonical host map key: a key reaching AIR-L heap hrefs (raw structs, pairs, vecs, boxed f64, BigInt) is reified to a
// host value, so lookups use the same structural `equal` (and map-keys the same order) as native code and alien-eval
// instead of the virtual address of one particular copy; other keys are used as-is.
func xaireMapKey(dk any, mem XaaeMemMap) any {
	if ((!(mem == nil)) && alTruthy(xaireKeyCanonLoop([]any{dk}, true))) {
		return xaireReifyMemVal(dk, mem)
	} else {
		return dk
	}
}

// Unforgeable private tag of a map entry stored under a canonical key: #(tag original-key value), or
// #(tag original-key value canonical-key) for an entry whose key contains NaN (see xaire-map-put-key).
func xaireMkvTag(x any) any {
	return x
}

// True when a stored map value is a canonical-key entry box.
func xaireMkvP(v any) bool {
	return (vecp(v) && (alLen(v) >= 3) && (alLen(v) <= 4) && alEq(alAt(v, 0), xaireMkvTag))
}

// Stored map value -> program value (unboxing a canonical-key entry).
func xaireMkvVal(v any) any {
	if alTruthy(xaireMkvP(v)) {
		return alAt(v, 2)
	} else {
		return v
	}
}

// Stored map key/value -> the key object the program inserted (raw-struct hrefs stay usable by accessors).
func xaireMkvKey(k any, v any) any {
	if alTruthy(xaireMkvP(v)) {
		return alAt(v, 1)
	} else {
		return k
	}
}

// Host key of a map's NaN-key registry: it holds a private host closure, so no program key is ever equal to it.
func xaireNanregKey() any {
	return []any{xaireMkvTag, alSym("nanreg")}
}

// True for the registry key in a host key list.
func xaireNanregKeyP(k any) bool {
	return (vecp(k) && (alLen(k) == 2) && alEq(alAt(k, 0), xaireMkvTag))
}

// The NaN-key entry boxes #(tag original-key value canonical-key) of a host map (nil when it has none).
func xaireMapNanreg(m XaaeAnyMap) XaaeAnyList {
	return alNarrow[XaaeAnyList](alMapGetOr(m, xaireNanregKey(), nil))
}

// Insert KEY -> VAL with structural key semantics. A key needing canonicalization is stored under its reified form with
// the value boxed together with the original key object, so map-keys returns what the program put. A key containing
// NaN never equals itself, so (exactly as natively) each such put adds an entry that no get/has/del can find; its host
// entry only orders it among the keys, and its data lives in the map's registry, matched back by xaire-map-entries.
func xaireMapPutKey(m XaaeAnyMap, k any, v any, mem XaaeMemMap) XaaeAnyMap {
	ck := xaireMapKey(k, mem)
	if (!(alEqual(ck, ck))) {
		return alNarrow[XaaeAnyMap](alPut(alPut(m, ck, xaireMkvTag), xaireNanregKey(), alCons([]any{xaireMkvTag, k, v, ck}, xaireMapNanreg(m))))
	} else if alEq(ck, k) {
		return alNarrow[XaaeAnyMap](alPut(m, k, v))
	} else {
		return alNarrow[XaaeAnyMap](alPut(m, ck, []any{xaireMkvTag, k, v}))
	}
}

// Look up KEY with structural key semantics, unboxing canonical-key entries (nil when absent).
func xaireMapGetKey(m XaaeAnyMap, k any, mem XaaeMemMap) any {
	return xaireMkvVal(alGet(m, xaireMapKey(k, mem)))
}

// Number of program entries of a host map (the NaN-key registry is not one).
func xaireMapCount(m XaaeAnyMap) int64 {
	if alHas(m, xaireNanregKey()) {
		return (alLen(m) - 1)
	} else {
		return alLen(m)
	}
}

// Merge two host maps like map-merge: NaN-key entries never collide, so both registries survive.
func xaireMapMerge(a XaaeAnyMap, b XaaeAnyMap) XaaeAnyMap {
	ra := xaireMapNanreg(a)
	rb := xaireMapNanreg(b)
	m := mapMerge(a, b)
	if ((ra == nil) || (rb == nil)) {
		return m
	} else {
		return alNarrow[XaaeAnyMap](alPut(m, xaireNanregKey(), append(rb, ra)))
	}
}

// Element-wise equality of two f64-vec or f32-vec values treating two NaNs as equal.
func xaireFvecNanEqP(a any, b any, i int64, n int64, isF32 bool) bool {
	if (i >= n) {
		return true
	} else {
		x := func() any { if alTruthy(isF32) { return alVecRef(a, i) }; return alVecRef(a, i) }()
		y := func() any { if alTruthy(isF32) { return alVecRef(b, i) }; return alVecRef(b, i) }()
		if ((alTruthy(xaireF64NanP(x)) && alTruthy(xaireF64NanP(y))) || alEqual(x, y)) {
			return xaireFvecNanEqP(a, b, (i + 1), n, isF32)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Structural equality treating two NaNs as equal (worklist of pairs), used to match a NaN host key to its registry box.
func xaireNanEqualWl(wl XaaePairList[any, any]) bool {
	if (wl == nil) {
		return true
	} else {
		a := alHead(alHead(wl))
		b := alTail(alHead(wl))
		rem := alTail(wl)
		if (f64p(a) && f64p(b)) {
			if ((alTruthy(xaireF64NanP(a)) && alTruthy(xaireF64NanP(b))) || alEqual(a, b)) {
				return xaireNanEqualWl(rem)
			} else {
				panic("non-exhaustive")
			}
		} else if (pairp(a) && pairp(b)) {
			return xaireNanEqualWl(alCons(alCons(alHead(a), alHead(b)), alCons(alCons(alTail(a), alTail(b)), rem)))
		} else if (vecp(a) && vecp(b)) {
			if (alLen(a) == alLen(b)) {
				return xaireNanEqualWl(xairePushZipWl(xaireVecToList(a), xaireVecToList(b), rem))
			} else {
				panic("non-exhaustive")
			}
		} else if (mapp(a) && mapp(b)) {
			if (xaireMapCount(a) == xaireMapCount(b)) {
				return xaireNanEqualWl(xairePushZipWl(xaireMapPlainPairs(a), xaireMapPlainPairs(b), rem))
			} else {
				panic("non-exhaustive")
			}
		} else if (f64Vecp(a) && f64Vecp(b)) {
			if ((alLen(a) == alLen(b)) && alTruthy(xaireFvecNanEqP(a, b, 0, alLen(a), nil))) {
				return xaireNanEqualWl(rem)
			} else {
				panic("non-exhaustive")
			}
		} else if (f32Vecp(a) && f32Vecp(b)) {
			if ((alLen(a) == alLen(b)) && alTruthy(xaireFvecNanEqP(a, b, 0, alLen(a), true))) {
				return xaireNanEqualWl(rem)
			} else {
				panic("non-exhaustive")
			}
		} else if alEqual(a, b) {
			return xaireNanEqualWl(rem)
		} else {
			return nil
		}
	}
}

// Remove and return the first registry box whose canonical key matches CK up to NaN: (values box rest-of-registry).
func xaireNanregTake(reg XaaeAnyList, ck any, acc XaaeAnyList) any {
	if (reg == nil) {
		return alValues(nil, reverse(acc))
	} else if alTruthy(xaireNanEqualWl([]any{alCons(alAt(alHead(reg), 3), ck)})) {
		return alValues(alHead(reg), append(reverse(acc), alTail(reg)))
	} else {
		return xaireNanregTake(alTail(reg), ck, alCons(alHead(reg), acc))
	}
}

// (host-key . stored-value) entries of a host map in its (canonical, native-matching) key order, without the registry;
// each NaN key takes one matching registry box (entries with equal-up-to-NaN keys are indistinguishable natively).
func xaireMapEntriesLoop(ks XaaeAnyList, m XaaeAnyMap, reg XaaeAnyList, acc XaaePairList[any, any]) XaaePairList[any, any] {
	if (ks == nil) {
		return reverse(acc)
	} else if alTruthy(xaireNanregKeyP(alHead(ks))) {
		return xaireMapEntriesLoop(alTail(ks), m, reg, acc)
	} else if alEqual(alHead(ks), alHead(ks)) {
		return xaireMapEntriesLoop(alTail(ks), m, reg, alCons(alCons(alHead(ks), alGet(m, alHead(ks))), acc))
	} else {
		box, reg1 := xaireNanregTake(reg, alHead(ks), nil)
		return xaireMapEntriesLoop(alTail(ks), m, reg1, alCons(alCons(alHead(ks), box), acc))
	}
}

// All program entries of a host map as (host-key . stored-value), in key order.
func xaireMapEntries(m XaaeAnyMap) XaaePairList[any, any] {
	return xaireMapEntriesLoop(mapKeys(m), m, xaireMapNanreg(m), nil)
}

// Original key objects of a host map in its (canonical, native-matching) key order.
func xaireMapOrigKeys(m XaaeAnyMap) XaaeAnyList {
	return xaireEntriesOrigKeys(xaireMapEntries(m), nil)
}

// Original key objects of host-map entries.
func xaireEntriesOrigKeys(es XaaePairList[any, any], acc XaaeAnyList) XaaeAnyList {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaireEntriesOrigKeys(
			alTail(es),
			alCons(xaireMkvKey(alHead(alHead(es)), alTail(alHead(es))), acc),
		)
	}
}

// True when any stored value of the map is a canonical-key entry box.
func xaireMapHasMkvP(ks XaaeAnyList, m XaaeAnyMap) bool {
	if (ks == nil) {
		return nil
	} else if alTruthy(xaireMkvP(alGet(m, alHead(ks)))) {
		return true
	} else {
		return xaireMapHasMkvP(alTail(ks), m)
	}
}

// Rebuild a host map with canonical-key entry boxes replaced by their values and no registry (for printing, equality
// and reification, where the canonical key prints and compares exactly like the original object).
func xaireMapPlain(m XaaeAnyMap) XaaeAnyMap {
	if ((!(alHas(m, xaireNanregKey()))) && (!(alTruthy(xaireMapHasMkvP(mapKeys(m), m))))) {
		return m
	} else {
		return xairePlainFromEntries(xaireMapEntries(m), map[any]any{})
	}
}

// Host map of (host-key -> program-value) from entries (a NaN key is re-added as its own entry, as natively).
func xairePlainFromEntries(es XaaePairList[any, any], acc XaaeAnyMap) XaaeAnyMap {
	if (es == nil) {
		return acc
	} else {
		return xairePlainFromEntries(
			alTail(es),
			alPut(acc, alHead(alHead(es)), xaireMkvVal(alTail(alHead(es)))),
		)
	}
}

// (canonical-key . program-value) pairs of a host map in key order, unboxing canonical-key entries.
func xaireMapPlainPairs(m XaaeAnyMap) XaaePairList[any, any] {
	return xaireEntriesPlainPairs(xaireMapEntries(m), nil)
}

// (host-key . program-value) pairs of host-map entries.
func xaireEntriesPlainPairs(es XaaePairList[any, any], acc XaaePairList[any, any]) XaaePairList[any, any] {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaireEntriesPlainPairs(
			alTail(es),
			alCons(alCons(alHead(alHead(es)), xaireMkvVal(alTail(alHead(es)))), acc),
		)
	}
}

// Reifies a list of return values from virtual memory before finalizing interpreter output.
func xaireReifyMemList(vals XaaeAnyList, mem XaaeMemMap, dgen XaaeGenSet, acc XaaeAnyList) XaaeAnyList {
	if (vals == nil) {
		return reverse(acc)
	} else {
		return xaireReifyMemList(alTail(vals), mem, dgen, alCons(xaireReifyMemVal(alHead(vals), mem), acc))
	}
}

// Compares raw f64 or i64 payload words of two raw-struct heap objects word-by-word.
func xaireHrefRawPayloadEq(a1 any, a2 any, off int64, totb int64, isF64 bool, mem XaaeMemMap) bool {
	if (off >= totb) {
		return true
	} else if alTruthy(isF64) {
		f1 := xaireUnwrapF64(xaireMemLoad(mem, (a1 + off), "f64"))
		f2 := xaireUnwrapF64(xaireMemLoad(mem, (a2 + off), "f64"))
		if (f64p(f1) && f64p(f2) && (f1 == f2)) {
			return xaireHrefRawPayloadEq(a1, a2, (off + 8), totb, isF64, mem)
		} else {
			panic("non-exhaustive")
		}
	} else {
		i1 := xaireUnwrapInt(xaireMemLoad(mem, (a1 + off), "i64"))
		i2 := xaireUnwrapInt(xaireMemLoad(mem, (a2 + off), "i64"))
		if (numberp(i1) && numberp(i2) && (i1 == i2)) {
			return xaireHrefRawPayloadEq(a1, a2, (off + 8), totb, isF64, mem)
		} else {
			panic("non-exhaustive")
		}
	}
}

// Pushes element pairs of two heap-allocated vec hrefs onto the structural-equality worklist.
func xaireHrefVecPushWl(a1 any, a2 any, i int64, n int64, wl XaaePairList[any, any], mem XaaeMemMap) XaaePairList[any, any] {
	if (i >= n) {
		return wl
	} else {
		e1 := xaireMemLoad(mem, (a1 + 16 + (i * 8)), "val")
		e2 := xaireMemLoad(mem, (a2 + 16 + (i * 8)), "val")
		return xaireHrefVecPushWl(a1, a2, (i + 1), n, alCons(alCons(e1, e2), wl), mem)
	}
}

// Compares raw-f64/raw-i64 heap struct payload fields against a host vector's boxed elements.
func xaireHrefRawVsVecEq(a1 any, v2 XaaeAnyVec, i int64, k int64, isF64 bool, deadGens XaaeGenSet, mem XaaeMemMap) (any, any) {
	if (i > k) {
		return true, true
	} else {
		ok2, el2 := xaireDerefMem(alVecRef(v2, i), deadGens, mem)
		if (ok2 == nil) {
			return nil, el2
		} else if alTruthy(isF64) {
			f1 := xaireUnwrapF64(xaireMemLoad(mem, (a1 + 8 + (i * 8)), "f64"))
			f2 := xaireUnwrapF64(el2)
			if (f64p(f1) && f64p(f2) && (f1 == f2)) {
				return xaireHrefRawVsVecEq(a1, v2, (i + 1), k, isF64, deadGens, mem)
			} else {
				return true, nil
			}
		} else {
			i1 := xaireUnwrapInt(xaireMemLoad(mem, (a1 + 8 + (i * 8)), "i64"))
			i2 := xaireUnwrapStrictInt(el2)
			if (numberp(i1) && numberp(i2) && (i1 == i2)) {
				return xaireHrefRawVsVecEq(a1, v2, (i + 1), k, isF64, deadGens, mem)
			} else {
				return true, nil
			}
		}
	}
}

// Tail-recursive structural equality across host values and heap hrefs with cycle/step budget and forged-header caps.
// local
func xaireDeepEqualWlStep(wl XaaePairList[any, any], deadGens XaaeGenSet, mem XaaeMemMap, budget int64) any {
	if (wl == nil) {
		return alValues(true, true)
	} else if (budget <= 0) {
		return alValues(nil, []any{alSym("trap"), "fuel", "equal step or cycle limit exceeded"})
	} else {
		pr := alHead(wl)
		rem := alTail(wl)
		b1 := alWrap((budget - 1))
		ok1, dx := xaireDerefMem(alHead(pr), deadGens, mem)
		if (ok1 == nil) {
			return alValues(nil, dx)
		} else {
			ok2, dy := xaireDerefMem(alTail(pr), deadGens, mem)
			if (ok2 == nil) {
				return alValues(nil, dy)
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-clo"))) &&
				alTruthy(xaireTagHeadP(dy, alSym("xaire-clo")))) {
				if alEq(dx, dy) {
					return xaireDeepEqualWlStep(rem, deadGens, mem, b1)
				} else {
					return alValues(true, nil)
				}
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-clo"))) ||
				alTruthy(xaireTagHeadP(dy, alSym("xaire-clo")))) {
				return alValues(true, nil)
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-fut"))) &&
				alTruthy(xaireTagHeadP(dy, alSym("xaire-fut")))) {
				if alEq(dx, dy) {
					return xaireDeepEqualWlStep(rem, deadGens, mem, b1)
				} else {
					return alValues(true, nil)
				}
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-fut"))) ||
				alTruthy(xaireTagHeadP(dy, alSym("xaire-fut")))) {
				return alValues(true, nil)
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-href"))) &&
				alTruthy(xaireTagHeadP(dy, alSym("xaire-href")))) {
				if ((nth(1, dx) == nth(1, dy)) &&
					(nth(2, dx) == nth(2, dy)) &&
					(!((nth(2, dx) == 5) && (!(mem == nil)) && alEqual(xaireHrefHdrKind(nth(1, dx), mem), 120)))) {
					return xaireDeepEqualWlStep(rem, deadGens, mem, b1)
				} else if ((nth(2, dx) == 5) && (nth(2, dy) == 5) && (!(mem == nil))) {
					a1 := nth(1, dx)
					a2 := nth(1, dy)
					hk1 := xaireHrefHdrKind(a1, mem)
					hk2 := xaireHrefHdrKind(a2, mem)
					tb1 := xaireHrefTotb(a1, mem)
					tb2 := xaireHrefTotb(a2, mem)
					if (numberp(hk1) &&
						numberp(hk2) &&
						(hk1 == hk2) &&
						((hk1 == 120) || (hk1 == 152)) &&
						(tb1 == tb2) &&
						alTruthy(xaireHrefRawTotbOkP(tb1))) {
						if alTruthy(xaireHrefRawPayloadEq(a1, a2, 16, tb1, (hk1 == 120), mem)) {
							t1 := xaireMemLoad(mem, (a1 + 8), "val")
							t2 := xaireMemLoad(mem, (a2 + 8), "val")
							return xaireDeepEqualWlStep(alCons(alCons(t1, t2), rem), deadGens, mem, b1)
						} else {
							return alValues(true, nil)
						}
					} else if (numberp(hk1) && numberp(hk2) && (hk1 == 104) && (hk2 == 104)) {
						n1 := xaireUnwrapInt(xaireMemLoad(mem, (a1 + 8), "i64"))
						n2 := xaireUnwrapInt(xaireMemLoad(mem, (a2 + 8), "i64"))
						if (alTruthy(xaireHrefVecLenOkP(a1, n1, mem)) &&
							alTruthy(xaireHrefVecLenOkP(a2, n2, mem)) &&
							(n1 == n2)) {
							return xaireDeepEqualWlStep(xaireHrefVecPushWl(a1, a2, 0, n1, rem, mem), deadGens, mem, b1)
						} else {
							return alValues(true, nil)
						}
					} else {
						return alValues(true, nil)
					}
				} else {
					return alValues(true, nil)
				}
			} else if (((alTruthy(xaireTagHeadP(dx, alSym("xaire-href"))) && (nth(2, dx) == 5) && vecp(dy)) ||
					(alTruthy(xaireTagHeadP(dy, alSym("xaire-href"))) && (nth(2, dy) == 5) && vecp(dx))) &&
				(!(mem == nil))) {
				hv := func() any { if alTruthy(xaireTagHeadP(dx, alSym("xaire-href"))) { return dx }; return dy }()
				vv := func() any { if alTruthy(xaireTagHeadP(dx, alSym("xaire-href"))) { return dy }; return dx }()
				a1 := nth(1, hv)
				hk := xaireHrefHdrKind(a1, mem)
				tb := xaireHrefTotb(a1, mem)
				if (numberp(hk) &&
					((hk == 120) || (hk == 152)) &&
					alTruthy(xaireHrefRawTotbOkP(tb)) &&
					(alLen(vv) == alDiv((tb - 8), 8))) {
					k := alDiv((tb - 16), 8)
					okc, eqp := xaireHrefRawVsVecEq(a1, vv, 1, k, (hk == 120), deadGens, mem)
					if (okc == nil) {
						return alValues(nil, eqp)
					} else if (eqp == nil) {
						return alValues(true, nil)
					} else {
						t1 := xaireMemLoad(mem, (a1 + 8), "val")
						return xaireDeepEqualWlStep(alCons(alCons(t1, alVecRef(vv, 0)), rem), deadGens, mem, b1)
					}
				} else {
					return alValues(true, nil)
				}
			} else if (alTruthy(xaireTagHeadP(dx, alSym("xaire-struct"))) &&
				alTruthy(xaireTagHeadP(dy, alSym("xaire-struct")))) {
				fx_2 := nth(2, dx)
				fy := nth(2, dy)
				if (alEqual(nth(1, dx), nth(1, dy)) && (xaireListLen(fx_2) == xaireListLen(fy))) {
					return xaireDeepEqualWlStep(xairePushZipWl(fx_2, fy, rem), deadGens, mem, b1)
				} else {
					return alValues(true, nil)
				}
			} else if (pairp(dx) &&
				(!alTruthy(xaireRawP(dx))) &&
				(!alTruthy(xaireSpecialValP(dx))) &&
				pairp(dy) &&
				(!alTruthy(xaireRawP(dy))) &&
				(!alTruthy(xaireSpecialValP(dy)))) {
				return xaireDeepEqualWlStep(
					alCons(alCons(alHead(dx), alHead(dy)), alCons(alCons(alTail(dx), alTail(dy)), rem)),
					deadGens,
					mem,
					b1,
				)
			} else if (vecp(dx) && vecp(dy)) {
				if (alLen(dx) == alLen(dy)) {
					return xaireDeepEqualWlStep(
						xairePushZipWl(xaireVecToList(dx), xaireVecToList(dy), rem),
						deadGens,
						mem,
						b1,
					)
				} else {
					return alValues(true, nil)
				}
			} else if (mapp(dx) && mapp(dy)) {
				if (!(xaireMapCount(dx) == xaireMapCount(dy))) {
					return alValues(true, nil)
				} else {
					okm, nwl := xairePushMapCmpWl(mapKeys(xaireMapPlain(dx)), xaireMapPlain(dx), xaireMapPlain(dy), rem)
					if (okm == nil) {
						return alValues(true, nil)
					} else {
						return xaireDeepEqualWlStep(nwl, deadGens, mem, b1)
					}
				}
			} else if alEqual(dx, dy) {
				return xaireDeepEqualWlStep(rem, deadGens, mem, b1)
			} else {
				return alValues(true, nil)
			}
		}
	}
}

// Tail-recursive structural equality across host values and heap hrefs, checking dead arenas and comparing closures by eq.
func xaireDeepEqualWl(wl XaaePairList[any, any], deadGens XaaeGenSet, mem XaaeMemMap) any {
	return xaireDeepEqualWlStep(wl, deadGens, mem, 262144)
}

// Computes proper-list length while dereferencing each cons link against dead-arena generations.
func xaireListLenDeref(xs any, deadGens XaaeGenSet, n int64) any {
	ok, dv := xaireDeref(xs, deadGens)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if (dv == nil) {
		return alValues(true, n)
	} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
		return xaireListLenDeref(alTail(dv), deadGens, alWrap((n + 1)))
	} else {
		return alValues(true, nil)
	}
}

// Cycle-guarded helper computing runtime list length across host pairs and tag-1 heap pair hrefs.
// local
func xaireRtListLengthVis(xs any, deadGens XaaeGenSet, mem XaaeMemMap, n int64, vis XaaeGenSet) any {
	ok, dv := xaireDeref(xs, deadGens)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (nth(2, dv) == 1)) {
		addr := nth(1, dv)
		if alHas(vis, addr) {
			return alValues(nil, []any{alSym("trap"), "fuel", "cyclic heap list in length"})
		} else {
			return xaireRtListLengthVis(
				xaireMemLoad(mem, (addr + 16), "val"),
				deadGens,
				mem,
				alWrap((n + 1)),
				alPut(vis, addr, true),
			)
		}
	} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
		return xaireRtListLengthVis(alTail(dv), deadGens, mem, alWrap((n + 1)), vis)
	} else {
		return alValues(true, []any{n})
	}
}

// Computes runtime list length across both host cons lists and tag-1 heap pair hrefs for rt_b_length.
func xaireRtListLength(xs any, deadGens XaaeGenSet, mem XaaeMemMap, n int64) any {
	return xaireRtListLengthVis(xs, deadGens, mem, n, map[any]any{})
}

// Cycle-guarded helper reversing a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness.
// local
func xaireRevAppendDerefVis(xs any, tail XaaeAnyList, deadGens XaaeGenSet, mem XaaeMemMap, vis XaaeGenSet) any {
	ok0, dv0 := xaireDeref(xs, deadGens)
	if (ok0 == nil) {
		return alValues(nil, dv0)
	} else if (alTruthy(xaireTagHeadP(dv0, alSym("xaire-href"))) && (nth(2, dv0) == 1) && (!(mem == nil))) {
		addr := nth(1, dv0)
		if alHas(vis, addr) {
			return alValues(nil, []any{alSym("trap"), "fuel", "cyclic heap list in h.rev.reuse"})
		} else {
			return xaireRevAppendDerefVis(
				xaireMemLoad(mem, (addr + 16), "val"),
				alCons(xaireMemLoad(mem, (addr + 8), "val"), tail),
				deadGens,
				mem,
				alPut(vis, addr, true),
			)
		}
	} else if (dv0 == nil) {
		return alValues(true, tail)
	} else if (pairp(dv0) && (!alTruthy(xaireRawP(dv0))) && (!alTruthy(xaireSpecialValP(dv0)))) {
		return xaireRevAppendDerefVis(alTail(dv0), alCons(alHead(dv0), tail), deadGens, mem, vis)
	} else {
		return alValues(nil, []any{alSym("trap"), "type", "h.rev.reuse expects proper list"})
	}
}

// Reverses a list (host pairs or tag-1 hrefs) onto a tail while checking arena liveness; traps on improper lists.
func xaireRevAppendDeref(xs any, tail XaaeAnyList, deadGens XaaeGenSet, mem XaaeMemMap) any {
	return xaireRevAppendDerefVis(xs, tail, deadGens, mem, map[any]any{})
}

// Marks every 8-byte aligned word of a heap allocation with its owning arena generation for UAF checks.
func xaireRecordAllocGen(agen XaaeIntMap, base any, off int64, limit int64, gen int64) XaaeIntMap {
	if (off >= limit) {
		return agen
	} else {
		return xaireRecordAllocGen(alPut(agen, (base + off), gen), base, (off + 8), limit, gen)
	}
}

// Tail-recursive explicit-stack evacuator for h.arena.exit and h.catch-ret.
// evst = (list mem hp agen asize)
func xaireEvacHrefStep(srcAddr any, dstBase any, off int64, limit int64, tag int64, stk XaaeAnyList, deadGens XaaeGenSet, outerGen int64, evst XaaeAnyList) any {
	if (off >= limit) {
		return xaireEvacFinish(xaireMkHref(dstBase, tag), stk, deadGens, outerGen, evst)
	} else {
		mem := nth(0, evst)
		sw := alGet(mem, (srcAddr + off))
		if alTruthy(xaireTagHeadP(sw, alSym("wval"))) {
			return xaireEvacPush(
				nth(1, sw),
				alCons([]any{alSym("ev-href-slot"), srcAddr, dstBase, off, limit, tag}, stk),
				deadGens,
				outerGen,
				evst,
			)
		} else if (sw == nil) {
			return xaireEvacHrefStep(srcAddr, dstBase, (off + 8), limit, tag, stk, deadGens, outerGen, evst)
		} else {
			nm := alPut(mem, (dstBase + off), sw)
			return xaireEvacHrefStep(
				srcAddr,
				dstBase,
				(off + 8),
				limit,
				tag,
				stk,
				deadGens,
				outerGen,
				[]any{nm, nth(1, evst), nth(2, evst), nth(3, evst)},
			)
		}
	}
}

// Unwinds explicit evacuation continuation frames, rebuilding copied values in the surviving outer generation.
func xaireEvacFinish(val any, stk XaaeAnyList, deadGens XaaeGenSet, outerGen int64, evst XaaeAnyList) (any, any) {
	if (stk == nil) {
		return true, alCons(val, evst)
	} else {
		fr := alHead(stk)
		rem := alTail(stk)
		tag := nth(0, fr)
		if alEq(tag, alSym("ev-aobj")) {
			og := nth(1, fr)
			return xaireEvacFinish(
				func() any { if (og == 0) { return val }; return xaireMkAobj(og, val) }(),
				rem,
				deadGens,
				outerGen,
				evst,
			)
		} else if alEq(tag, alSym("ev-href-slot")) {
			srcAddr := nth(1, fr)
			dstBase := nth(2, fr)
			off := nth(3, fr)
			limit := nth(4, fr)
			htag := nth(5, fr)
			nm := alPut(nth(0, evst), (dstBase + off), []any{alSym("wval"), val})
			nev := []any{nm, nth(1, evst), nth(2, evst), nth(3, evst)}
			return xaireEvacHrefStep(srcAddr, dstBase, (off + 8), limit, htag, rem, deadGens, outerGen, nev)
		} else if alEq(tag, alSym("ev-cons-l")) {
			return xaireEvacPush(
				nth(2, fr),
				alCons([]any{alSym("ev-cons-r"), nth(1, fr), val}, rem),
				deadGens,
				outerGen,
				evst,
			)
		} else if alEq(tag, alSym("ev-cons-r")) {
			p := alCons(nth(2, fr), val)
			return xaireEvacFinish(p, rem, deadGens, outerGen, evst)
		} else if alEq(tag, alSym("ev-vec")) {
			done := alCons(val, nth(2, fr))
			todo := nth(3, fr)
			if (todo == nil) {
				return xaireEvacFinish(xaireListToVec(reverse(done)), rem, deadGens, outerGen, evst)
			} else {
				return xaireEvacPush(
					alHead(todo),
					alCons([]any{alSym("ev-vec"), nth(1, fr), done, alTail(todo)}, rem),
					deadGens,
					outerGen,
					evst,
				)
			}
		} else if alEq(tag, alSym("ev-struct")) {
			done := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				return xaireEvacFinish(xaireMkStruct(nth(2, fr), reverse(done)), rem, deadGens, outerGen, evst)
			} else {
				return xaireEvacPush(
					alHead(todo),
					alCons([]any{alSym("ev-struct"), nth(1, fr), nth(2, fr), done, alTail(todo)}, rem),
					deadGens,
					outerGen,
					evst,
				)
			}
		} else if alEq(tag, alSym("ev-clo")) {
			done := alCons(val, nth(3, fr))
			todo := nth(4, fr)
			if (todo == nil) {
				nclo := func() any { if alTruthy(nth(1, fr)) { return []any{alSym("xaire-clo"), nth(2, fr), reverse(done), alSym("builtin")} }; return xaireMkClo(nth(2, fr), reverse(done)) }()
				return xaireEvacFinish(nclo, rem, deadGens, outerGen, evst)
			} else {
				return xaireEvacPush(
					alHead(todo),
					alCons([]any{alSym("ev-clo"), nth(1, fr), nth(2, fr), done, alTail(todo)}, rem),
					deadGens,
					outerGen,
					evst,
				)
			}
		} else if alEq(tag, alSym("ev-fut")) {
			return xaireEvacFinish(xaireMkFut(val), rem, deadGens, outerGen, evst)
		} else if alEq(tag, alSym("ev-map-k")) {
			curPair := nth(1, fr)
			return xaireEvacPush(
				alTail(curPair),
				alCons([]any{alSym("ev-map-v"), val, nth(2, fr), nth(3, fr)}, rem),
				deadGens,
				outerGen,
				evst,
			)
		} else if alEq(tag, alSym("ev-map-v")) {
			done := alCons(alCons(nth(1, fr), val), nth(3, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaireEvacFinish(mapFromPairs(reverse(done)), rem, deadGens, outerGen, evst)
			} else {
				return xaireEvacPush(
					alHead(alHead(todo)),
					alCons([]any{alSym("ev-map-k"), alHead(todo), alTail(todo), done}, rem),
					deadGens,
					outerGen,
					evst,
				)
			}
		} else {
			return xaireEvacFinish(val, rem, deadGens, outerGen, evst)
		}
	}
}

// Extracts a map's entries into an explicit (key . val) list for tail-recursive evacuation and formatting.
func xaireEvacMapPairs[Kt any, Vt any](ks []Kt, m map[Kt]Vt, acc XaaePairList[Kt, Vt]) XaaePairList[Kt, Vt] {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaireEvacMapPairs(alTail(ks), m, alCons(alCons(k, m[k]), acc))
	}
}

// Inspects a value during arena evacuation, deep-copying younger-generation aobj/href allocations into outer-gen.
func xaireEvacPush(v any, stk XaaeAnyList, deadGens XaaeGenSet, outerGen int64, evst XaaeAnyList) any {
	if alTruthy(xaireTagHeadP(v, alSym("xaire-aobj"))) {
		gen := nth(1, v)
		pl := nth(2, v)
		if alHas(deadGens, gen) {
			return alValues(nil, []any{
				alSym("trap"),
				"arena-use-after-free",
				alCat("evacuate dead arena generation ", alStr(gen)),
			})
		} else if (gen > outerGen) {
			return xaireEvacPush(pl, alCons([]any{alSym("ev-aobj"), outerGen}, stk), deadGens, outerGen, evst)
		} else {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		}
	} else if alTruthy(xaireRawP(v)) {
		return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-href"))) {
		addr := nth(1, v)
		htag := nth(2, v)
		agen := nth(2, evst)
		g := alGet(agen, addr)
		if (numberp(g) && alHas(deadGens, g)) {
			return alValues(nil, []any{
				alSym("trap"),
				"arena-use-after-free",
				alCat("evacuate dead arena href 0x", xaireToHex(addr)),
			})
		} else if (numberp(g) && (g > outerGen)) {
			asize := nth(3, evst)
			asz := alMapGetOr(asize, addr, 8)
			hp := nth(1, evst)
			nhp := (hp + asz)
			agen1 := func() any { if (outerGen > 0) { return xaireRecordAllocGen(agen, hp, 0, asz, outerGen) }; return agen }()
			__th_1 := asz
			__th_2 := alPut(asize, hp, __th_1)
			__th_3 := []any{nth(0, evst), nhp, agen1, __th_2}
			return xaireEvacHrefStep(addr, hp, 0, asz, htag, stk, deadGens, outerGen, __th_3)
		} else {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		}
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-clo"))) {
		caps := nth(2, v)
		isBclo := (pairp(alTail(alTail(alTail(v)))) && alEq(nth(3, v), alSym("builtin")))
		if (caps == nil) {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		} else {
			return xaireEvacPush(
				alHead(caps),
				alCons([]any{alSym("ev-clo"), isBclo, nth(1, v), nil, alTail(caps)}, stk),
				deadGens,
				outerGen,
				evst,
			)
		}
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-fut"))) {
		return xaireEvacPush(nth(1, v), alCons([]any{alSym("ev-fut")}, stk), deadGens, outerGen, evst)
	} else if alTruthy(xaireTagHeadP(v, alSym("xaire-struct"))) {
		fs := nth(2, v)
		if (fs == nil) {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		} else {
			return xaireEvacPush(
				alHead(fs),
				alCons([]any{alSym("ev-struct"), 0, nth(1, v), nil, alTail(fs)}, stk),
				deadGens,
				outerGen,
				evst,
			)
		}
	} else if pairp(v) {
		return xaireEvacPush(
			alHead(v),
			alCons([]any{alSym("ev-cons-l"), 0, alTail(v)}, stk),
			deadGens,
			outerGen,
			evst,
		)
	} else if vecp(v) {
		xs := xaireVecToList(v)
		if (xs == nil) {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		} else {
			return xaireEvacPush(
				alHead(xs),
				alCons([]any{alSym("ev-vec"), 0, nil, alTail(xs)}, stk),
				deadGens,
				outerGen,
				evst,
			)
		}
	} else if mapp(v) {
		ks := mapKeys(v)
		if (ks == nil) {
			return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
		} else {
			kvs := xaireEvacMapPairs(ks, v, nil)
			return xaireEvacPush(
				alHead(alHead(kvs)),
				alCons([]any{alSym("ev-map-k"), alHead(kvs), alTail(kvs), nil}, stk),
				deadGens,
				outerGen,
				evst,
			)
		}
	} else {
		return xaireEvacFinish(v, stk, deadGens, outerGen, evst)
	}
}

// Evacuates a list of escaping values (from h.arena.exit or h.catch-ret) out of dying arena generations.
func xaireEvacuateList(vals XaaeAnyList, deadGens XaaeGenSet, outerGen int64, evst XaaeAnyList, acc XaaeAnyList) (any, any) {
	if (vals == nil) {
		return true, alCons(reverse(acc), evst)
	} else {
		ok, res := xaireEvacPush(alHead(vals), nil, deadGens, outerGen, evst)
		if (ok == nil) {
			return nil, res
		} else {
			return xaireEvacuateList(alTail(vals), deadGens, outerGen, alTail(res), alCons(alHead(res), acc))
		}
	}
}

// Canonical formatter (tail-recursive explicit stack)
// Formats a host f64 using canonical lowercase nan, inf, and -inf spellings for non-finite values.
func xaireFmtF64(x float64) string {
	if alTruthy(xaireF64NanP(x)) {
		return "nan"
	} else if (x == xaireF64Inf()) {
		return "inf"
	} else if (x == xaireF64Ninf()) {
		return "-inf"
	} else {
		return alStr(x)
	}
}

// Joins a list of strings with a separator string using tail-recursive accumulation.
func xaireFmtListJoin(xs XaaeStrList, sep string, acc XaaeStrList) string {
	if (xs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		nxt := alTail(xs)
		if (nxt == nil) {
			return bytesConcat(reverse(alCons(alHead(xs), acc)))
		} else {
			return xaireFmtListJoin(nxt, sep, alCons(sep, alCons(alHead(xs), acc)))
		}
	}
}

// Schedules reversed map key:value entries onto the explicit formatter stack.
func xairePushMapFmtRev(rkvs XaaePairList[any, any], stk XaaeFmtStk) XaaeFmtStk {
	if (rkvs == nil) {
		return stk
	} else {
		kv := alHead(rkvs)
		nxt := alTail(rkvs)
		s1 := alCons(alCons(1, alHead(kv)), alCons(alCons(0, ":"), alCons(alCons(1, alTail(kv)), stk)))
		if (nxt == nil) {
			return s1
		} else {
			return xairePushMapFmtRev(nxt, alCons(alCons(0, " "), s1))
		}
	}
}

// Decodes raw f64/f32 bit lanes of a SIMD vector into printable floats before formatting.
func xaireFmtVecElems(ety string, elems XaaeAnyList, acc XaaeAnyList) XaaeAnyList {
	if (elems == nil) {
		return reverse(acc)
	} else {
		el := alHead(elems)
		return xaireFmtVecElems(
			ety,
			alTail(elems),
			alCons(func() any {
				if alEqual(ety, "f64") {
					return xaireBitsToF64(el)
				} else if alEqual(ety, "f32") {
					return xaireBits32ToF64(el)
				} else {
					return el
				}
			}(), acc),
		)
	}
}

// Tail-recursive explicit-stack value printer handling raw AIR values, hrefs, closures, structs, lists, vecs, and maps.
func xaireFmtLoop(stk XaaeFmtStk, out XaaeStrList) string {
	if (stk == nil) {
		return bytesConcat(reverse(out))
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		item := alTail(top)
		if (tag == 0) {
			return xaireFmtLoop(rem, alCons(item, out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-aobj"))) {
			return xaireFmtLoop(alCons(alCons(1, nth(2, item)), rem), out)
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-i64"))) {
			return xaireFmtLoop(rem, alCons(alStr(nth(1, item)), out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-f64"))) {
			return xaireFmtLoop(rem, alCons(xaireFmtF64(nth(1, item)), out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-b1"))) {
			return xaireFmtLoop(
				rem,
				alCons(func() any { if alTruthy(nth(1, item)) { return "t" }; return "nil" }(), out),
			)
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-ptr"))) {
			return xaireFmtLoop(rem, alCons(alCat("#<ptr 0x", alCat(xaireToHex(nth(1, item)), ">")), out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-href"))) {
			return xaireFmtLoop(
				rem,
				alCons(alCat("#<href 0x", alCat(xaireToHex((nth(1, item) + nth(2, item))), ">")), out),
			)
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-clo"))) {
			return xaireFmtLoop(rem, alCons(alCat("#<closure ", alCat(nth(1, item), ">")), out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-fut"))) {
			return xaireFmtLoop(rem, alCons("#<future>", out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-hamt-fallback"))) {
			return xaireFmtLoop(rem, alCons("#<hamt-fallback>", out))
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-struct"))) {
			fs := nth(2, item)
			return xaireFmtLoop(
				xairePushSepItems(fs, alCons(alCons(0, ">"), rem)),
				alCons(alCat("#<struct ", alCat(nth(1, item), " ")), out),
			)
		} else if alTruthy(xaireTagHeadP(item, alSym("xaire-vec"))) {
			es := xaireFmtVecElems(nth(1, item), nth(2, item), nil)
			return xaireFmtLoop(xairePushSepItems(es, alCons(alCons(0, ")"), rem)), alCons("#(", out))
		} else if pairp(item) {
			col := xaireCollectPair(item, nil)
			if ((alTail(col) == nil) && alTruthy(xaireQuoteFormRevP(alHead(col)))) {
				return xaireFmtLoop(alCons(alCons(1, alHead(alHead(col))), rem), alCons("'", out))
			} else {
				return xaireFmtLoop(
					xairePushSepItems(
						reverse(alHead(col)),
						func() any { if (alTail(col) == nil) { return alCons(alCons(0, ")"), rem) }; return alCons(alCons(0, " . "), alCons(alCons(1, alTail(col)), alCons(alCons(0, ")"), rem))) }(),
					),
					alCons("(", out),
				)
			}
		} else if vecp(item) {
			es := xaireVecToList(item)
			return xaireFmtLoop(xairePushSepItems(es, alCons(alCons(0, ")"), rem)), alCons("#(", out))
		} else if mapp(item) {
			ks := mapKeys(item)
			if (ks == nil) {
				return xaireFmtLoop(rem, alCons("#{}", out))
			} else {
				kvs := xaireMapPlainPairs(item)
				return xaireFmtLoop(xairePushMapFmtRev(reverse(kvs), alCons(alCons(0, "}"), rem)), alCons("#{", out))
			}
		} else if f64p(item) {
			return xaireFmtLoop(rem, alCons(xaireFmtF64(item), out))
		} else {
			return xaireFmtLoop(rem, alCons(formatSexp(item), out))
		}
	}
}

// True when reversed proper-list elements spell `(quote x)`, which the native printer abbreviates as `'x`.
func xaireQuoteFormRevP(ritems XaaeAnyList) bool {
	return (pairp(ritems) &&
		pairp(alTail(ritems)) &&
		(alTail(alTail(ritems)) == nil) &&
		alEq(alHead(alTail(ritems)), alSym("quote")))
}

// Walks a cons spine (unwrapping arena objects) to separate list elements from any non-nil dotted tail.
func xaireCollectPair(p any, acc XaaeAnyList) struct{ Head XaaeAnyList; Tail any } {
	if alTruthy(xaireTagHeadP(p, alSym("xaire-aobj"))) {
		return xaireCollectPair(nth(2, p), acc)
	} else if (pairp(p) && (!alTruthy(xaireRawP(p))) && (!alTruthy(xaireSpecialValP(p)))) {
		return xaireCollectPair(alTail(p), alCons(alHead(p), acc))
	} else {
		return struct{ Head XaaeAnyList; Tail any }{Head: acc, Tail: p}
	}
}

// Pushes reversed items separated by space tokens onto the explicit formatter stack.
func xairePushSepItemsRev(ritems XaaeAnyList, stk XaaeFmtStk) XaaeFmtStk {
	if (ritems == nil) {
		return stk
	} else {
		it := alHead(ritems)
		nxt := alTail(ritems)
		s1 := alCons(alCons(1, it), stk)
		if (nxt == nil) {
			return s1
		} else {
			return xairePushSepItemsRev(nxt, alCons(alCons(0, " "), s1))
		}
	}
}

// Schedules a sequence of values onto the formatter stack in forward order with space separators.
func xairePushSepItems(items XaaeAnyList, stk XaaeFmtStk) XaaeFmtStk {
	return xairePushSepItemsRev(reverse(items), stk)
}

// Formats any interpreter runtime value into its canonical printable string representation.
func xaireFormatVal(v any) string {
	return xaireFmtLoop([]any{alCons(1, v)}, nil)
}

// Kind info: (list kind-num tag)
func xaireKindInfo(name string) XaaeIntList {
	if alEqual(name, "pair") {
		return []any{8, 1}
	} else if alEqual(name, "string") {
		return []any{16, 2}
	} else if alEqual(name, "symbol") {
		return []any{24, 3}
	} else if alEqual(name, "closure") {
		return []any{32, 4}
	} else if alEqual(name, "cell") {
		return []any{40, 5}
	} else if alEqual(name, "bigint") {
		return []any{48, 6}
	} else if alEqual(name, "f64-vec") {
		return []any{56, 5}
	} else if alEqual(name, "ext-bytes") {
		return []any{64, 5}
	} else if alEqual(name, "pid") {
		return []any{72, 5}
	} else if alEqual(name, "f32-vec") {
		return []any{88, 5}
	} else if alEqual(name, "vec") {
		return []any{104, 5}
	} else if alEqual(name, "raw-f64-struct") {
		return []any{120, 5}
	} else if alEqual(name, "i64-vec") {
		return []any{136, 5}
	} else if alEqual(name, "raw-i64-struct") {
		return []any{152, 5}
	} else if alEqual(name, "map") {
		return []any{168, 5}
	} else if alEqual(name, "future") {
		return []any{176, 5}
	} else if alEqual(name, "i32-vec") {
		return []any{184, 5}
	} else if alEqual(name, "slice") {
		return []any{200, 5}
	} else if alEqual(name, "strbuf") {
		return []any{208, 5}
	} else if alEqual(name, "f64") {
		return []any{216, 5}
	} else if alEqual(name, "hnode") {
		return []any{232, 5}
	} else if alEqual(name, "u8-vec") {
		return []any{248, 5}
	} else {
		return nil
	}
}

// Maps a Thread Context (TC) slot name to its byte offset and GC-root boolean flag per the Alien runtime ABI.
func xaireTcSlotInfo(name string) XaaeAnyList {
	if alEqual(name, "base") {
		return []any{0, nil}
	} else if alEqual(name, "thread-kind") {
		return []any{8, nil}
	} else if alEqual(name, "nursery-start") {
		return []any{16, nil}
	} else if alEqual(name, "nursery-end") {
		return []any{24, nil}
	} else if alEqual(name, "nursery-size") {
		return []any{32, nil}
	} else if alEqual(name, "old-start") {
		return []any{40, nil}
	} else if alEqual(name, "old-end") {
		return []any{48, nil}
	} else if alEqual(name, "old-bump") {
		return []any{56, nil}
	} else if alEqual(name, "old-alt-start") {
		return []any{64, nil}
	} else if alEqual(name, "old-alt-end") {
		return []any{72, nil}
	} else if alEqual(name, "semi-size") {
		return []any{80, nil}
	} else if alEqual(name, "is-major") {
		return []any{96, nil}
	} else if alEqual(name, "weak-sym-head") {
		return []any{104, nil}
	} else if alEqual(name, "weak-sym-dirty") {
		return []any{112, nil}
	} else if alEqual(name, "remset-buf") {
		return []any{120, nil}
	} else if alEqual(name, "remset-count") {
		return []any{128, nil}
	} else if alEqual(name, "remset-cap") {
		return []any{136, nil}
	} else if alEqual(name, "gc-minor-cnt") {
		return []any{144, nil}
	} else if alEqual(name, "gc-major-cnt") {
		return []any{152, nil}
	} else if alEqual(name, "gc-bytes-alloc") {
		return []any{160, nil}
	} else if alEqual(name, "gc-bytes-live") {
		return []any{168, nil}
	} else if alEqual(name, "extra-argc") {
		return []any{200, nil}
	} else if alEqual(name, "catch-top") {
		return []any{208, nil}
	} else if alEqual(name, "mv-count") {
		return []any{216, nil}
	} else if alEqual(name, "mv-marker") {
		return []any{224, nil}
	} else if alEqual(name, "mv-roots") {
		return []any{232, true}
	} else if alEqual(name, "non-main") {
		return []any{272, nil}
	} else if alEqual(name, "jit-roots") {
		return []any{280, true}
	} else if alEqual(name, "sandbox") {
		return []any{320, nil}
	} else if alEqual(name, "jit-chain") {
		return []any{400, true}
	} else if alEqual(name, "equal-depth") {
		return []any{440, nil}
	} else if alEqual(name, "fmt-depth") {
		return []any{448, nil}
	} else if alEqual(name, "caps-mask") {
		return []any{496, nil}
	} else if alEqual(name, "stack-limit") {
		return []any{504, nil}
	} else if alEqual(name, "extra-args") {
		return []any{512, true}
	} else if alEqual(name, "catch-records") {
		return []any{8704, nil}
	} else if alEqual(name, "arena-stack") {
		return []any{63424, nil}
	} else if alEqual(name, "sb-stack-limit") {
		return []any{65472, nil}
	} else if alEqual(name, "root-stash") {
		return []any{65480, true}
	} else if alEqual(name, "arena-base") {
		return []any{65488, nil}
	} else if alEqual(name, "arena-depth") {
		return []any{65496, nil}
	} else if alEqual(name, "arena-epoch") {
		return []any{70112, nil}
	} else if alEqual(name, "arena-epoch-gen") {
		return []any{70120, nil}
	} else if alEqual(name, "arena-epochs") {
		return []any{72192, nil}
	} else if alEqual(name, "errbuf") {
		return []any{65536, nil}
	} else if alEqual(name, "efw") {
		return []any{66560, nil}
	} else if alEqual(name, "ffi-saved-hp") {
		return []any{70016, nil}
	} else if alEqual(name, "ffi-saved-hl") {
		return []any{70024, nil}
	} else if alEqual(name, "ffi-host-gs") {
		return []any{70032, nil}
	} else if alEqual(name, "ffi-depth") {
		return []any{70040, nil}
	} else if alEqual(name, "ffi-last-err") {
		return []any{70048, nil}
	} else if alEqual(name, "ffi-saved-fp") {
		return []any{70056, nil}
	} else if alEqual(name, "ffi-cleanup-top") {
		return []any{70064, nil}
	} else if alEqual(name, "ffi-tramp-prev") {
		return []any{70072, nil}
	} else {
		return nil
	}
}

// Returns the qword array capacity of a named TC slot for bounds-checking indexed l.tc.load/l.tc.store.
func xaireTcSlotQwords(name string) int64 {
	if alEqual(name, "mv-roots") {
		return 4
	} else if alEqual(name, "extra-args") {
		return 1024
	} else if alEqual(name, "jit-roots") {
		return 2
	} else if alEqual(name, "sandbox") {
		return 10
	} else if alEqual(name, "catch-records") {
		return 6836
	} else if alEqual(name, "arena-stack") {
		return 256
	} else if alEqual(name, "arena-epochs") {
		return 64
	} else if alEqual(name, "errbuf") {
		return 128
	} else if alEqual(name, "efw") {
		return 8
	} else if (!(xaireTcSlotInfo(name) == nil)) {
		return 1
	} else {
		return 0
	}
}

// Computes the 3-bit Alien runtime tag (0..7, or -1 for raw values) of a dereferenced value for (tag N) fact checks.
func xaireValTag(v any, deadGens XaaeGenSet, mem XaaeMemMap) (any, any) {
	ok, dv := xaireDeref(v, deadGens)
	if (ok == nil) {
		return nil, dv
	} else {
		return true, func() any {
			if alTruthy(xaireRawP(dv)) {
				return -1
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
				return nth(2, dv)
			} else if alTruthy(xaireFixnumP(dv)) {
				return 0
			} else if numberp(dv) {
				return 6
			} else if (dv == nil) {
				return 7
			} else if stringp(dv) {
				return 2
			} else if symbolp(dv) {
				return 3
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-clo"))) {
				return 4
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-fut"))) {
				return 5
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
				return 5
			} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-hamt-fallback"))) {
				return 5
			} else if pairp(dv) {
				return 1
			} else if (vecp(dv) ||
				mapp(dv) ||
				f64p(dv) ||
				f64Vecp(dv) ||
				f32Vecp(dv) ||
				i64Vecp(dv) ||
				i32Vecp(dv) ||
				u8Vecp(dv) ||
				alTruthy(slicep(dv)) ||
				alTruthy(strbufp(dv)) ||
				alTruthy(pidp(dv)) ||
				alTruthy(futurep(dv))) {
				return 5
			} else {
				return -1
			}
		}()
	}
}

// Reads the masked object-kind subtag (bits 3..7) from an AIR-L heap object's header word at its base address.
func xaireHrefHdrKind(addr any, mem XaaeMemMap) any {
	w := alGet(mem, addr)
	if (w == nil) {
		return nil
	} else if alTruthy(xaireTagHeadP(w, alSym("wraw"))) {
		return (alMod(nth(1, w), 256) & 248)
	} else if numberp(w) {
		return (alMod(w, 256) & 248)
	} else {
		return nil
	}
}

// Recognizes special guard categories (fix, nil, number, list) alongside heap-header kinds.
func xaireGuardKindP(k any) bool {
	return (stringp(k) &&
		((!(xaireKindInfo(k) == nil)) ||
			alEqual(k, "fix") ||
			alEqual(k, "nil") ||
			alEqual(k, "number") ||
			alEqual(k, "list")))
}

// Checks whether a dereferenced value or heap href matches an AIR kind name (fix, nil, number, list, pair, vec, etc.).
func xaireValIsKindP(v any, kname string, deadGens XaaeGenSet, mem XaaeMemMap) any {
	ok, dv := xaireDeref(v, deadGens)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if alEqual(kname, "fix") {
		return alValues(true, xaireFixnumP(dv))
	} else if alEqual(kname, "nil") {
		return alValues(true, (dv == nil))
	} else if alEqual(kname, "number") {
		return alValues(true, func() any {
			if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
				tg := nth(2, dv)
				hk := xaireHrefHdrKind(nth(1, dv), mem)
				return ((tg == 6) || ((tg == 5) && numberp(hk) && (hk == 216)))
			} else {
				return (numberp(dv) || f64p(dv))
			}
		}())
	} else if alEqual(kname, "list") {
		return alValues(true, func() any {
			if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
				return (nth(2, dv) == 1)
			} else {
				return ((dv == nil) || (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))))
			}
		}())
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) {
		ki := xaireKindInfo(kname)
		addr := nth(1, dv)
		tg := nth(2, dv)
		hk := xaireHrefHdrKind(addr, mem)
		return alValues(true, func() any { if alEqual(kname, "vec") { return ((tg == 5) && numberp(hk) && ((hk == 104) || (hk == 120) || (hk == 152))) }; return ((!(ki == nil)) && (tg == nth(1, ki)) && numberp(hk) && (hk == nth(0, ki))) }())
	} else {
		return alValues(true, func() any {
			if alTruthy(xaireRawP(dv)) {
				return nil
			} else if alEqual(kname, "pair") {
				return (pairp(dv) && (!alTruthy(xaireSpecialValP(dv))))
			} else if alEqual(kname, "string") {
				return stringp(dv)
			} else if alEqual(kname, "symbol") {
				return ((!(dv == nil)) && symbolp(dv))
			} else if alEqual(kname, "closure") {
				return xaireTagHeadP(dv, alSym("xaire-clo"))
			} else if alEqual(kname, "bigint") {
				return (numberp(dv) && (!alTruthy(xaireFixnumP(dv))))
			} else if alEqual(kname, "f64-vec") {
				return f64Vecp(dv)
			} else if alEqual(kname, "pid") {
				return pidp(dv)
			} else if alEqual(kname, "f32-vec") {
				return f32Vecp(dv)
			} else if alEqual(kname, "vec") {
				return alOr(
					vecp(dv),
					func() any {
						return alAnd(
							xaireTagHeadP(dv, alSym("xaire-struct")),
							func() any {
								return (alEqual(nth(1, dv), "vec") ||
									alEqual(nth(1, dv), "raw-f64-struct") ||
									alEqual(nth(1, dv), "raw-i64-struct"))
							},
						)
					},
				)
			} else if alEqual(kname, "raw-f64-struct") {
				return alAnd(
					xaireTagHeadP(dv, alSym("xaire-struct")),
					func() any {
						return alEqual(nth(1, dv), "raw-f64-struct")
					},
				)
			} else if alEqual(kname, "i64-vec") {
				return i64Vecp(dv)
			} else if alEqual(kname, "raw-i64-struct") {
				return alAnd(
					xaireTagHeadP(dv, alSym("xaire-struct")),
					func() any {
						return alEqual(nth(1, dv), "raw-i64-struct")
					},
				)
			} else if alEqual(kname, "map") {
				return mapp(dv)
			} else if alEqual(kname, "future") {
				return alOr(futurep(dv), func() any { return xaireTagHeadP(dv, alSym("xaire-fut")) })
			} else if alEqual(kname, "i32-vec") {
				return i32Vecp(dv)
			} else if alEqual(kname, "slice") {
				return slicep(dv)
			} else if alEqual(kname, "strbuf") {
				return strbufp(dv)
			} else if alEqual(kname, "f64") {
				return f64p(dv)
			} else if alEqual(kname, "u8-vec") {
				return u8Vecp(dv)
			} else if alEqual(kname, "cell") {
				return alAnd(
					xaireTagHeadP(dv, alSym("xaire-struct")),
					func() any {
						return alEqual(nth(1, dv), "cell")
					},
				)
			} else if alEqual(kname, "hnode") {
				return alAnd(
					xaireTagHeadP(dv, alSym("xaire-struct")),
					func() any {
						return alEqual(nth(1, dv), "hnode")
					},
				)
			} else if alEqual(kname, "ext-bytes") {
				return alAnd(
					xaireTagHeadP(dv, alSym("xaire-struct")),
					func() any {
						return alEqual(nth(1, dv), "ext-bytes")
					},
				)
			} else {
				return nil
			}
		}())
	}
}

// Computes logical length of a collection, string, struct, href, or list for dynamic (len-of ...) fact verification.
func xaireValLen(v any, deadGens XaaeGenSet, mem XaaeMemMap) any {
	ok, dv := xaireDeref(v, deadGens)
	if (ok == nil) {
		return alValues(nil, dv)
	} else if vecp(dv) {
		return alValues(true, alLen(dv))
	} else if stringp(dv) {
		return alValues(true, alLen(dv))
	} else if mapp(dv) {
		return alValues(true, xaireMapCount(dv))
	} else if f64Vecp(dv) {
		return alValues(true, alLen(dv))
	} else if f32Vecp(dv) {
		return alValues(true, alLen(dv))
	} else if i64Vecp(dv) {
		return alValues(true, alLen(dv))
	} else if i32Vecp(dv) {
		return alValues(true, alLen(dv))
	} else if u8Vecp(dv) {
		return alValues(true, alLen(dv))
	} else if alTruthy(slicep(dv)) {
		return alValues(true, alLen(dv))
	} else if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
		return alValues(true, xaireListLen(nth(2, dv)))
	} else if (alTruthy(xaireTagHeadP(dv, alSym("xaire-href"))) && (!(mem == nil))) {
		addr := nth(1, dv)
		htag := nth(2, dv)
		if (htag == 1) {
			okl, rlen := xaireRtListLength(dv, deadGens, mem, 0)
			if (okl == nil) {
				return alValues(nil, rlen)
			} else {
				return alValues(true, alHead(rlen))
			}
		} else if (htag == 5) {
			hk := xaireHrefHdrKind(addr, mem)
			if (alEqual(hk, 104) ||
				alEqual(hk, 168) ||
				alEqual(hk, 56) ||
				alEqual(hk, 88) ||
				alEqual(hk, 136) ||
				alEqual(hk, 184) ||
				alEqual(hk, 248)) {
				return alValues(true, xaireUnwrapInt(xaireMemLoad(mem, (addr + 8), "i64")))
			} else if (alEqual(hk, 120) || alEqual(hk, 152)) {
				return alValues(true, alDiv((xaireHrefTotb(addr, mem) - 8), 8))
			} else if alEqual(hk, 200) {
				return alValues(true, xaireUnwrapInt(xaireMemLoad(mem, (addr + 24), "i64")))
			} else {
				return alValues(true, nil)
			}
		} else {
			return alValues(true, nil)
		}
	} else if (pairp(dv) && (!alTruthy(xaireRawP(dv))) && (!alTruthy(xaireSpecialValP(dv)))) {
		return xaireListLenDeref(dv, deadGens, 0)
	} else if (dv == nil) {
		return alValues(true, 0)
	} else {
		return alValues(true, nil)
	}
}

// Marks an unbound SSA slot without confusing it with a bound AIR nil value.
func xaireMissingOperand() any {
	return nil
}

// Looks up an SSA variable by name in the register-file vector via its slot-map at index 1.
func xaireEnvGetByName(env XaaeEnvMap, nm string) any {
	if vecp(env) {
		sl := alMapGetOr(alAt(env, 1), nm, -1)
		if (sl >= 2) {
			return alAt(env, sl)
		} else {
			return xaireMissingOperand
		}
	} else {
		return alMapGetOr(env, nm, xaireMissingOperand)
	}
}

// Dynamically verifies a single AIR §4.2 fact (fix, nonzero, kind, tag, range, len-of, len-lin, shape) under --check-facts.
func xaireCheckFact(v any, fact any, env XaaeEnvMap, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) any {
	ok0, dv := xaireDeref(v, deadGens)
	if (ok0 == nil) {
		return alValues(nil, dv)
	} else if stringp(fact) {
		if alEqual(fact, "fix") {
			if alTruthy(xaireFixnumP(dv)) {
				return alValues(true, nil)
			} else {
				return alValues(nil, []any{alSym("fact-fail"), alCat(ctx, ": expected fix, got ", xaireFormatVal(v))})
			}
		} else if alEqual(fact, "nonzero") {
			nv := xaireUnwrapStrictInt(dv)
			fv := xaireUnwrapF64(dv)
			if numberp(nv) {
				if (!(nv == 0)) {
					return alValues(true, nil)
				} else {
					return alValues(nil, []any{alSym("fact-fail"), alCat(ctx, ": expected nonzero, got 0")})
				}
			} else if f64p(fv) {
				if (!(fv == f64(0))) {
					return alValues(true, nil)
				} else {
					return alValues(nil, []any{alSym("fact-fail"), alCat(ctx, ": expected nonzero f64, got 0.0")})
				}
			} else {
				return alValues(nil, []any{alSym("fact-fail"), alCat(ctx, ": nonzero on non-numeric ", xaireFormatVal(v))})
			}
		} else {
			return alValues(true, nil)
		}
	} else if pairp(fact) {
		hd := alHead(fact)
		if alEqual(hd, "kind") {
			k := nth(1, fact)
			ok, res := xaireValIsKindP(dv, k, deadGens, mem)
			if (ok == nil) {
				return alValues(nil, res)
			} else if alTruthy(res) {
				return alValues(true, nil)
			} else {
				return alValues(nil, []any{
					alSym("fact-fail"),
					alCat(ctx, ": expected (kind ", alCat(k, alCat("), got ", xaireFormatVal(v)))),
				})
			}
		} else if alEqual(hd, "tag") {
			tg := nth(1, fact)
			ok, actual := xaireValTag(dv, deadGens, mem)
			if (ok == nil) {
				return alValues(nil, actual)
			} else if (actual == tg) {
				return alValues(true, nil)
			} else {
				return alValues(nil, []any{
					alSym("fact-fail"),
					alCat(ctx, ": expected (tag ", alCat(alStr(tg), alCat("), got tag ", alStr(actual)))),
				})
			}
		} else if alEqual(hd, "range") {
			lo := nth(1, fact)
			hi := nth(2, fact)
			nv := xaireUnwrapStrictInt(dv)
			if (numberp(nv) && (nv >= lo) && (nv <= hi)) {
				return alValues(true, nil)
			} else {
				return alValues(nil, []any{
					alSym("fact-fail"),
					alCat(ctx, ": expected (range ", alCat(alStr(lo), alCat(" ", alCat(alStr(hi), alCat("), got ", xaireFormatVal(v)))))),
				})
			}
		} else if alEqual(hd, "len-of") {
			tname := nth(1, fact)
			nv := xaireUnwrapStrictInt(dv)
			tv := xaireEnvGetByName(env, tname)
			if alEq(tv, xaireMissingOperand) {
				return alValues(nil, []any{alSym("fact-fail"), alCat(ctx, ": len-of target not in scope: ", tname)})
			} else {
				ok, tlen := xaireValLen(tv, deadGens, mem)
				if (ok == nil) {
					return alValues(nil, tlen)
				} else if (numberp(nv) && numberp(tlen) && (nv == tlen)) {
					return alValues(true, nil)
				} else {
					return alValues(nil, []any{
						alSym("fact-fail"),
						alCat(ctx, ": expected (len-of ", alCat(tname, alCat(")=", alCat(alStr(tlen), alCat(", got ", xaireFormatVal(v)))))),
					})
				}
			}
		} else if alEqual(hd, "len-is") {
			k := nth(1, fact)
			ok, l := xaireValLen(v, deadGens, mem)
			if (ok == nil) {
				return alValues(nil, l)
			} else if (numberp(l) && (l == k)) {
				return alValues(true, nil)
			} else {
				return alValues(nil, []any{
					alSym("fact-fail"),
					alCat(ctx, ": expected (len-is ", alCat(alStr(k), alCat("), got ", alStr(l)))),
				})
			}
		} else if alEqual(hd, "len-class") {
			return alValues(true, nil)
		} else if alEqual(hd, "len-lin") {
			return xaireCheckLenLin(v, fact, env, deadGens, mem, ctx)
		} else if alEqual(hd, "shape") {
			return xaireCheckShape(dv, alStr(nth(1, fact)), ctx)
		} else {
			return alValues(true, nil)
		}
	} else {
		return alValues(true, nil)
	}
}

// Exact `K + sum C*len(P)` of the `(C P)` peer terms `ts` of a `len-lin` fact in `env`, or `(values nil err)`.
func xaireLenLinRhs(ts any, acc any, env XaaeEnvMap, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) (any, any) {
	if (ts == nil) {
		return true, acc
	} else {
		pn := alStr(nth(1, alHead(ts)))
		pv := xaireEnvGetByName(env, pn)
		if alEq(pv, xaireMissingOperand) {
			return nil, []any{alSym("fact-fail"), alCat(ctx, ": len-lin peer not in scope: ", pn)}
		} else {
			ok, l := xaireValLen(pv, deadGens, mem)
			if (ok == nil) {
				return nil, l
			} else if (!numberp(l)) {
				return nil, []any{alSym("fact-fail"), alCat(ctx, ": len-lin peer ", alCat(pn, " has no length"))}
			} else {
				return xaireLenLinRhs(alTail(ts), (acc + (nth(0, alHead(ts)) * l)), env, deadGens, mem, ctx)
			}
		}
	}
}

// Dynamically verifies a W13-C `(len-lin K (C P) ...)` claim under --check-facts with exact arithmetic.
func xaireCheckLenLin(v any, fact any, env XaaeEnvMap, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) (any, any) {
	ok, l := xaireValLen(v, deadGens, mem)
	if (ok == nil) {
		return nil, l
	} else {
		okr, rhs := xaireLenLinRhs(alTail(alTail(fact)), nth(1, fact), env, deadGens, mem, ctx)
		if (okr == nil) {
			return nil, rhs
		} else if (numberp(l) && (l == rhs)) {
			return true, nil
		} else {
			return nil, []any{
				alSym("fact-fail"),
				alCat(ctx, ": expected len-lin length ", alCat(alStr(rhs), alCat(", got ", alStr(l)))),
			}
		}
	}
}

// Dynamically verifies a W13-C `(shape NAME)` claim: the value is a struct whose name (or slot-0 symbol) is `NAME`.
func xaireCheckShape(dv any, nm string, ctx string) (any, any) {
	ok := func() any {
		if alTruthy(xaireTagHeadP(dv, alSym("xaire-struct"))) {
			return alEqual(alStr(nth(1, dv)), nm)
		} else if (vecp(dv) && (alLen(dv) > 0)) {
			s0 := alStr(alVecRef(dv, 0))
			return (alEqual(s0, nm) || alEqual(s0, alCat("__struct_", nm)))
		} else {
			return nil
		}
	}()
	if alTruthy(ok) {
		return true, nil
	} else {
		return nil, []any{
			alSym("fact-fail"),
			alCat(ctx, ": expected (shape ", alCat(nm, alCat("), got ", xaireFormatVal(dv)))),
		}
	}
}

// Checks a list of AIR facts against a value, halting on the first fact-fail or dead-arena trap.
func xaireCheckFactsList(v any, facts XaaeAnyList, env XaaeEnvMap, deadGens XaaeGenSet, mem XaaeMemMap, ctx string) (any, any) {
	if (facts == nil) {
		return true, nil
	} else {
		ok, err := xaireCheckFact(v, alHead(facts), env, deadGens, mem, ctx)
		if (ok == nil) {
			return nil, err
		} else {
			return xaireCheckFactsList(v, alTail(facts), env, deadGens, mem, ctx)
		}
	}
}

