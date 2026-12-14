// [Alien pure view (go) | 265 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Modulus 2^64 of AIR-L integer arithmetic.
func xaAirOptKbTwo64() any {
	return alBigInt("18446744073709551616")
}

// Bound 2^63 of the signed word range [-2^63, 2^63).
func xaAirOptKbTwo63() any {
	return alBigInt("9223372036854775808")
}

// Exact 2^k for 0 <= k <= 64: a fixnum shift up to 2^59, doubling beyond it.
func xaAirOptKbPow2(k int64) any {
	if (k <= 59) {
		return alWrap(alShl(1, k))
	} else {
		return (576460752303423488 * xaAirOptPow2Val(alWrap((k - 59)), 1))
	}
}

// Signed two's complement view of an exact integer reduced modulo 2^64.
func xaAirOptKbWrap(n any) any {
	if alTruthy(xaAirLFixnumFits(n)) {
		return n
	} else {
		r := alMod(n, xaAirOptKbTwo64())
		if (r >= xaAirOptKbTwo63()) {
			return (r - xaAirOptKbTwo64())
		} else {
			return r
		}
	}
}

// Unsigned view [0, 2^64) of a signed word.
func xaAirOptKbU64(w any) any {
	if (w < 0) {
		return (w + xaAirOptKbTwo64())
	} else {
		return w
	}
}

// True for an exact integer inside the signed word range.
func xaAirOptKbWordP(n any) any {
	return ((n >= -9223372036854775808) && (n < xaAirOptKbTwo63()))
}

// Bitwise AND (and-p) or OR of two signed words, combining the 32-bit halves of their unsigned views.
func xaAirOptKbBitsSlow(a any, b any, andP any) any {
	h := 4294967296
	ua := xaAirOptKbU64(a)
	ub := xaAirOptKbU64(b)
	ah := alDiv(ua, h)
	al := alMod(ua, h)
	bh := alDiv(ub, h)
	bl := alMod(ub, h)
	return xaAirOptKbWrap(((func() any { if alTruthy(andP) { return (ah & bh) }; return (ah | bh) }() * h) + func() any { if alTruthy(andP) { return (al & bl) }; return (al | bl) }()))
}

// Bitwise AND of two signed words; two fixnums AND directly, their 64-bit forms being sign extensions.
func xaAirOptKbAnd(a any, b any) any {
	if (alTruthy(xaAirLFixnumFits(a)) && alTruthy(xaAirLFixnumFits(b))) {
		return (a & b)
	} else {
		return xaAirOptKbBitsSlow(a, b, true)
	}
}

// Bitwise OR of two signed words.
func xaAirOptKbOr(a any, b any) any {
	if (alTruthy(xaAirLFixnumFits(a)) && alTruthy(xaAirLFixnumFits(b))) {
		return (a | b)
	} else {
		return xaAirOptKbBitsSlow(a, b, nil)
	}
}

// Bitwise NOT of a signed word.
func xaAirOptKbNot(w any) any {
	return (-1 - w)
}

// True when no bit set in word a is outside mask m.
func xaAirOptKbSubP(a any, m any) any {
	return (xaAirOptKbAnd(a, xaAirOptKbNot(m)) == 0)
}

// Word shifted left by k in 0..63, modulo 2^64.
func xaAirOptKbShl(w any, k int64) any {
	if (k == 0) {
		return w
	} else {
		return xaAirOptKbWrap((w * xaAirOptKbPow2(k)))
	}
}

// Arithmetic right shift by k in 0..63: fixnum shift fast path avoids BigInt division on 61-bit words.
func xaAirOptKbSar(w any, k int64) any {
	if (k == 0) {
		return w
	} else if alTruthy(xaAirLFixnumFits(w)) {
		return alShr(w, func() any { if (k > 60) { return 60 }; return k }())
	} else {
		return alDiv(w, xaAirOptKbPow2(k))
	}
}

// Logical right shift by k in 0..63 of the unsigned view, avoiding BigInt divmod whenever the result fits a fixnum.
func xaAirOptKbShr(w any, k int64) any {
	if (k == 0) {
		return w
	} else if (alTruthy(xaAirLFixnumFits(w)) && (w >= 0)) {
		if (k >= 60) {
			return 0
		} else {
			return alShr(w, k)
		}
	} else if (alTruthy(xaAirLFixnumFits(w)) && (k >= 5)) {
		return alWrap((alWrap(alShl(1, alWrap((64 - k)))) + alShr(w, k)))
	} else {
		return alDiv(xaAirOptKbU64(w), xaAirOptKbPow2(k))
	}
}

// Smallest all-ones mask 2^j - 1 that is at least the non-negative integer n.
func xaAirOptKbCover(n any) any {
	return xaAirOptKbCoverLoop(n, 0)
}

// Doubling loop of xa-air-opt-kb-cover.
func xaAirOptKbCoverLoop(n any, acc any) any {
	if (n <= acc) {
		return acc
	} else {
		return xaAirOptKbCoverLoop(n, ((acc * 2) + 1))
	}
}

// Fixnum trailing-zero counter avoiding BigInt mod/div on 61-bit words.
// local
func xaAirOptKbTzFx(w int64, k int64) int64 {
	if (!((w & 1) == 0)) {
		return k
	} else {
		return xaAirOptKbTzFx(alShr(w, 1), alWrap((k + 1)))
	}
}

// Number of trailing zero bits of a signed word (64 for zero).
func xaAirOptKbTz(w any) any {
	if (w == 0) {
		return 64
	} else if alTruthy(xaAirLFixnumFits(w)) {
		return xaAirOptKbTzFx(w, 0)
	} else {
		return xaAirOptKbTzLoop(w, 0)
	}
}

// Halving loop of xa-air-opt-kb-tz (floor division keeps negative words exact).
func xaAirOptKbTzLoop(w any, k int64) any {
	if (alMod(w, 2) == 1) {
		return k
	} else {
		return xaAirOptKbTzLoop(alDiv(w, 2), alWrap((k + 1)))
	}
}

// Mask of the bit positions at and above k: the possible ones of a word with k known trailing zeros.
func xaAirOptKbHighMask(k int64) any {
	if (k >= 64) {
		return 0
	} else {
		return (0 - xaAirOptKbPow2(k))
	}
}

// Shift count k mod 64 of a word immediate, as AIR defines every shift count.
func xaAirOptKbShcount(c any) int64 {
	return alMod(c, 64)
}

// True when a word fits a sign-extended 32-bit immediate (one x86-64 `and r, imm32`).
func xaAirOptKbImm32P(w any) any {
	return ((w >= -2147483648) && (w <= 2147483647))
}

// Source of an abstract value: an `i64` SSA name, the symbol `k`, or nil (also for the unknown value nil).
func xaAirOptKbSrc(av any) any {
	if pairp(av) {
		return alHead(av)
	} else {
		return nil
	}
}

// Source shift of an abstract value.
func xaAirOptKbS(av any) any {
	if pairp(av) {
		return nth(1, av)
	} else {
		return 0
	}
}

// Possible-ones mask of an abstract value (every bit for the unknown value).
func xaAirOptKbM(av any) any {
	if pairp(av) {
		return nth(2, av)
	} else {
		return -1
	}
}

// Signed lower bound of an abstract value, or nil when unbounded.
func xaAirOptKbLo(av any) any {
	if pairp(av) {
		return nth(3, av)
	} else {
		return nil
	}
}

// Signed upper bound of an abstract value, or nil when unbounded.
func xaAirOptKbHi(av any) any {
	if pairp(av) {
		return alHead(alTail(alTail(alTail(alTail(av)))))
	} else {
		return nil
	}
}

// The word of a constant abstract value, else nil.
func xaAirOptKbConst(av any) any {
	if (pairp(av) && alEq(alHead(av), alSym("k"))) {
		return nth(2, av)
	} else {
		return nil
	}
}

// Constant abstract value of word c.
func xaAirOptKbK(c any) any {
	return []any{alSym("k"), 0, c, c, c}
}

// Normalized abstract value: a non-negative mask bounds the range to [0, m], a bounded non-negative range narrows
// the mask, low-zero mask bits align non-negative bounds to multiples of `2^k`, a one-point range or zero mask becomes
// a constant, a trivial value becomes nil (unknown), and an empty range gives up to nil.
func xaAirOptKbMk(src any, s int64, m any, lo any, hi any) any {
	if alEq(src, alSym("k")) {
		return xaAirOptKbK(m)
	} else if (m == 0) {
		return xaAirOptKbK(0)
	} else {
		pos := (m >= 0)
		step := func() any { if (alMod(m, 2) == 0) { return xaAirOptKbLowStep(m, 1) }; return 1 }()
		lo0 := func() any { if (alTruthy(pos) && ((lo == nil) || (lo < 0))) { return 0 }; return lo }()
		hi0 := func() any { if (alTruthy(pos) && ((hi == nil) || (hi > m))) { return m }; return hi }()
		lo1 := func() any { if (step > 1) { return xaAirOptKbAlignLo(lo0, step) }; return lo0 }()
		hi1 := func() any { if (step > 1) { return xaAirOptKbAlignHi(hi0, step) }; return hi0 }()
		both := ((!(lo1 == nil)) && (!(hi1 == nil)))
		if ((!(lo1 == nil)) && (lo1 > 9223372036854775807)) {
			return nil
		} else if (alTruthy(both) && (lo1 > hi1)) {
			return nil
		} else if (alTruthy(both) && (lo1 == hi1)) {
			return xaAirOptKbK(lo1)
		} else if (alTruthy(both) && (lo1 >= 0)) {
			return []any{src, s, xaAirOptKbAnd(m, xaAirOptKbCover(hi1)), lo1, hi1}
		} else if ((src == nil) && (m == -1) && (lo1 == nil) && (hi1 == nil)) {
			return nil
		} else {
			return []any{src, s, m, lo1, hi1}
		}
	}
}

// Bitfield view of the `i64` SSA value x whose abstract value is av: x itself stands in for a missing source.
func xaAirOptKbBf(x any, av any) any {
	if (xaAirOptKbSrc(av) == nil) {
		return []any{x, 0, xaAirOptKbM(av), xaAirOptKbLo(av), xaAirOptKbHi(av)}
	} else {
		return av
	}
}

// Smaller of two optional lower bounds (an unbounded one absorbs).
func xaAirOptKbLo2(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if (a < b) {
		return a
	} else {
		return b
	}
}

// Larger of two optional upper bounds (an unbounded one absorbs).
func xaAirOptKbHi2(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if (a > b) {
		return a
	} else {
		return b
	}
}

// Least upper bound of two abstract values at a join. A bitfield is an exact equation, so its SSA source, shift and
// mask survive only when both sides agree on all three; otherwise the value becomes its own source and the possible
// ones unite.
func xaAirOptKbJoin(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else {
		sa := alHead(a)
		same := (stringp(sa) && alEqual(sa, alHead(b)) && (nth(1, a) == nth(1, b)) && (nth(2, a) == nth(2, b)))
		return xaAirOptKbMk(
			func() any { if alTruthy(same) { return sa }; return nil }(),
			func() any { if alTruthy(same) { return nth(1, a) }; return 0 }(),
			xaAirOptKbOr(nth(2, a), nth(2, b)),
			xaAirOptKbLo2(nth(3, a), nth(3, b)),
			xaAirOptKbHi2(xaAirOptKbHi(a), xaAirOptKbHi(b)),
		)
	}
}

// Abstract value of an operand: `imm-i` and `imm-nil` immediates are constant words, SSA vars read av-m.
func xaAirOptKbOpnd(op any, avM any) any {
	tag := xaAirVOpTag(op)
	if alEq(tag, alSym("var")) {
		return alGet(avM, xaAirVOpArg1(op))
	} else if alEq(tag, alSym("imm-i")) {
		c := xaAirVOpArg1(op)
		if (numberp(c) && (!f64p(c))) {
			return xaAirOptKbK(xaAirOptKbWrap(c))
		} else {
			return nil
		}
	} else if alEq(tag, alSym("imm-nil")) {
		return xaAirOptKbK(7)
	} else {
		return nil
	}
}

// Bitfield view of an `i64` operand (an SSA var with no source is its own source), or nil for other operands.
func xaAirOptKbOpndBf(op any, avM any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaAirOptKbBf(xaAirVOpArg1(op), alGet(avM, xaAirVOpArg1(op)))
	} else {
		return xaAirOptKbOpnd(op, avM)
	}
}

// Abstract value of the raw bits of an operand: its tracked value, else tag bits zero for a `fix` fact.
func xaAirOptKbWord(op any, avM any, valtbl any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return xaAirOptKbOpnd(op, avM)
	} else {
		av := alGet(avM, xaAirVOpArg1(op))
		if (!(av == nil)) {
			return av
		} else if alTruthy(xaAirVHasFactP(xaAirVValFacts(xaAirVOpArg1(op), valtbl), "fix")) {
			return []any{nil, 0, -8, nil, nil}
		} else {
			return nil
		}
	}
}

// `f & c` for a bitfield f and word c: exact on the mask. A non-negative c bounds the result to [0, c] (and to f's
// bound when f is non-negative); a negative c only clears non-sign bits, so the result is in [f - ~c, f].
func xaAirOptKbAndC(f any, c any) any {
	if alEq(alHead(f), alSym("k")) {
		return xaAirOptKbK(xaAirOptKbAnd(nth(2, f), c))
	} else if alEqual(xaAirOptKbAnd(nth(2, f), c), nth(2, f)) {
		return f
	} else {
		lo := nth(3, f)
		hi := xaAirOptKbHi(f)
		return xaAirOptKbMk(
			alHead(f),
			nth(1, f),
			xaAirOptKbAnd(nth(2, f), c),
			func() any {
				if (c >= 0) {
					return 0
				} else if (lo == nil) {
					return nil
				} else {
					return (lo - xaAirOptKbAnd(nth(2, f), xaAirOptKbNot(c)))
				}
			}(),
			func() any {
				if (c < 0) {
					return hi
				} else if ((!(lo == nil)) && (lo >= 0) && (!(hi == nil)) && (hi < c)) {
					return hi
				} else {
					return c
				}
			}(),
		)
	}
}

// `a & b` of two non-constant words: masks intersect and a non-negative operand bounds the result by its bound.
func xaAirOptKbAndVv(a any, b any) any {
	la := nth(3, a)
	lb := nth(3, b)
	ha := func() any { if ((!(la == nil)) && (la >= 0)) { return xaAirOptKbHi(a) }; return nil }()
	hb := func() any { if ((!(lb == nil)) && (lb >= 0)) { return xaAirOptKbHi(b) }; return nil }()
	return xaAirOptKbMk(
		nil,
		0,
		xaAirOptKbAnd(nth(2, a), nth(2, b)),
		nil,
		func() any {
			if (ha == nil) {
				return hb
			} else if (hb == nil) {
				return ha
			} else if (ha < hb) {
				return ha
			} else {
				return hb
			}
		}(),
	)
}

// `f << k` for k in 0..63, modulo 2^64: the source shift drops by k and the mask moves up; the range scales only
// when neither scaled bound leaves the word range.
func xaAirOptKbShlC(f any, k int64) any {
	if (k == 0) {
		return f
	} else if alEq(alHead(f), alSym("k")) {
		return xaAirOptKbK(xaAirOptKbShl(nth(2, f), k))
	} else if (alWrap((nth(1, f) - k)) < -63) {
		return xaAirOptKbK(0)
	} else {
		p := xaAirOptKbPow2(k)
		lo := nth(3, f)
		hi := xaAirOptKbHi(f)
		ok := alAnd(
			(!(lo == nil)),
			func() any {
				return alAnd(
					(!(hi == nil)),
					func() any {
						return alAnd(xaAirOptKbWordP((lo * p)), func() any { return xaAirOptKbWordP((hi * p)) })
					},
				)
			},
		)
		return xaAirOptKbMk(
			alHead(f),
			alWrap((nth(1, f) - k)),
			xaAirOptKbShl(nth(2, f), k),
			func() any { if alTruthy(ok) { return (lo * p) }; return nil }(),
			func() any { if alTruthy(ok) { return (hi * p) }; return nil }(),
		)
	}
}

// `f >>a k` for k in 0..63: exact while bit 63 of f is known, that is when the mask leaves it clear or the source is
// read at a non-negative shift (bit 63 is then the source's own sign); otherwise V becomes its own source with the
// arithmetically shifted mask. Bounds shift as floor divisions.
func xaAirOptKbSarC(f any, k int64) any {
	if (k == 0) {
		return f
	} else if alEq(alHead(f), alSym("k")) {
		return xaAirOptKbK(xaAirOptKbSar(nth(2, f), k))
	} else {
		m := nth(2, f)
		lo := nth(3, f)
		hi := xaAirOptKbHi(f)
		exact := ((m >= 0) || (nth(1, f) >= 0))
		s := alWrap((nth(1, f) + k))
		return xaAirOptKbMk(
			func() any { if alTruthy(exact) { return alHead(f) }; return nil }(),
			func() any { if alTruthy(exact) { return func() any { if (s > 63) { return 63 }; return s }() }; return 0 }(),
			xaAirOptKbSar(m, k),
			xaAirOptKbSar(func() any { if (lo == nil) { return -9223372036854775808 }; return lo }(), k),
			xaAirOptKbSar(func() any { if (hi == nil) { return 9223372036854775807 }; return hi }(), k),
		)
	}
}

// `f >>l k` for k in 0..63: always exact, the shifted mask having its top k bits clear; a non-negative f keeps its
// shifted bounds.
func xaAirOptKbShrC(f any, k int64) any {
	if (k == 0) {
		return f
	} else if alEq(alHead(f), alSym("k")) {
		return xaAirOptKbK(xaAirOptKbShr(nth(2, f), k))
	} else {
		lo := nth(3, f)
		hi := xaAirOptKbHi(f)
		nonneg := ((!(lo == nil)) && (lo >= 0))
		s := alWrap((nth(1, f) + k))
		return xaAirOptKbMk(
			alHead(f),
			func() any { if (s > 63) { return 63 }; return s }(),
			xaAirOptKbShr(nth(2, f), k),
			func() any { if alTruthy(nonneg) { return xaAirOptKbShr(lo, k) }; return 0 }(),
			func() any { if (alTruthy(nonneg) && (!(hi == nil))) { return xaAirOptKbShr(hi, k) }; return nil }(),
		)
	}
}

// Shift of f by an unknown count: a right shift keeps a non-negative word within [0, f's bound]; else unknown.
func xaAirOptKbShiftVar(opstr any, f any) any {
	if ((!(alEqual(opstr, "l.shl"))) && (!(nth(3, f) == nil)) && (nth(3, f) >= 0)) {
		return xaAirOptKbMk(nil, 0, -1, 0, xaAirOptKbHi(f))
	} else {
		return nil
	}
}

// Interval of a + b (sub-p: a - b) when every bound is finite and neither end leaves the word range, as
// `(lo . hi)`; nil when the operation may wrap.
func xaAirOptKbRngAddsub(a any, b any, subP any) any {
	la := nth(3, a)
	ha := xaAirOptKbHi(a)
	lb := nth(3, b)
	hb := xaAirOptKbHi(b)
	if ((la == nil) || (ha == nil) || (lb == nil) || (hb == nil)) {
		return nil
	} else {
		lo := func() any { if alTruthy(subP) { return (la - hb) }; return (la + lb) }()
		hi := func() any { if alTruthy(subP) { return (ha - lb) }; return (ha + hb) }()
		if (alTruthy(xaAirOptKbWordP(lo)) && alTruthy(xaAirOptKbWordP(hi))) {
			return alCons(lo, hi)
		} else {
			return nil
		}
	}
}

// Interval of a * b from its four corner products when all are words (so no product in the box wraps), else nil.
func xaAirOptKbRngMul(a any, b any) any {
	la := nth(3, a)
	ha := xaAirOptKbHi(a)
	lb := nth(3, b)
	hb := xaAirOptKbHi(b)
	if ((la == nil) || (ha == nil) || (lb == nil) || (hb == nil)) {
		return nil
	} else {
		p1 := (la * lb)
		p2 := (la * hb)
		p3 := (ha * lb)
		p4 := (ha * hb)
		lo := xaAirOptKbLo2(xaAirOptKbLo2(p1, p2), xaAirOptKbLo2(p3, p4))
		hi := xaAirOptKbHi2(xaAirOptKbHi2(p1, p2), xaAirOptKbHi2(p3, p4))
		if (alTruthy(xaAirOptKbWordP(lo)) && alTruthy(xaAirOptKbWordP(hi))) {
			return alCons(lo, hi)
		} else {
			return nil
		}
	}
}

// `a op b` for l.add / l.sub / l.mul: constants fold modulo 2^64; otherwise V is its own source with the known
// trailing zero bits (the fewer of the two for add/sub, their sum for mul) and the exact interval when no wrap
// is possible.
func xaAirOptKbArith(opstr any, a any, b any) any {
	ca := xaAirOptKbConst(a)
	cb := xaAirOptKbConst(b)
	mulP := alEqual(opstr, "l.mul")
	subP := alEqual(opstr, "l.sub")
	if ((!(ca == nil)) && (!(cb == nil))) {
		return xaAirOptKbK(
			xaAirOptKbWrap(
				func() any {
					if alTruthy(mulP) {
						return (ca * cb)
					} else if alTruthy(subP) {
						return (ca - cb)
					} else {
						return (ca + cb)
					}
				}(),
			),
		)
	} else {
		ta := xaAirOptKbTz(nth(2, a))
		tb := xaAirOptKbTz(nth(2, b))
		tz := func() any {
			if alTruthy(mulP) {
				return alWrap((ta + tb))
			} else if (ta < tb) {
				return ta
			} else {
				return tb
			}
		}()
		r := func() any { if alTruthy(mulP) { return xaAirOptKbRngMul(a, b) }; return xaAirOptKbRngAddsub(a, b, subP) }()
		return xaAirOptKbMk(
			nil,
			0,
			xaAirOptKbHighMask(tz),
			func() any { if (r == nil) { return nil }; return alHead(r) }(),
			func() any { if (r == nil) { return nil }; return alTail(r) }(),
		)
	}
}

// `a | b` (or-p) or `a ^ b`: constants fold; otherwise the masks unite, and an OR of two non-negative words is at
// least the larger lower bound.
func xaAirOptKbOrxor(orP any, a any, b any) any {
	ca := xaAirOptKbConst(a)
	cb := xaAirOptKbConst(b)
	la := nth(3, a)
	lb := nth(3, b)
	if ((!(ca == nil)) && (!(cb == nil))) {
		return xaAirOptKbK(func() any { if alTruthy(orP) { return xaAirOptKbOr(ca, cb) }; return xaAirOptKbWrap((xaAirOptKbOr(ca, cb) - xaAirOptKbAnd(ca, cb))) }())
	} else {
		return xaAirOptKbMk(
			nil,
			0,
			xaAirOptKbOr(nth(2, a), nth(2, b)),
			func() any { if (alTruthy(orP) && (!(la == nil)) && (!(lb == nil)) && (la >= 0) && (lb >= 0)) { return func() any { if (la > lb) { return la }; return lb }() }; return nil }(),
			nil,
		)
	}
}

// Abstract result of a two-operand integer op over operands o0 and o1 (nil when not modelled).
func xaAirOptKbBinop(opstr any, o0 any, o1 any, avM any) any {
	a := xaAirOptKbOpndBf(o0, avM)
	b := xaAirOptKbOpndBf(o1, avM)
	ca := xaAirOptKbConst(a)
	cb := xaAirOptKbConst(b)
	if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(opstr, "l.and") {
		if (!(cb == nil)) {
			return xaAirOptKbAndC(a, cb)
		} else if (!(ca == nil)) {
			return xaAirOptKbAndC(b, ca)
		} else {
			return xaAirOptKbAndVv(a, b)
		}
	} else if alEqual(opstr, "l.shl") {
		if (cb == nil) {
			return nil
		} else {
			return xaAirOptKbShlC(a, xaAirOptKbShcount(cb))
		}
	} else if alEqual(opstr, "l.sar") {
		if (cb == nil) {
			return xaAirOptKbShiftVar(opstr, a)
		} else {
			return xaAirOptKbSarC(a, xaAirOptKbShcount(cb))
		}
	} else if alEqual(opstr, "l.shr") {
		if (cb == nil) {
			return xaAirOptKbShiftVar(opstr, a)
		} else {
			return xaAirOptKbShrC(a, xaAirOptKbShcount(cb))
		}
	} else if alEqual(opstr, "l.or") {
		return xaAirOptKbOrxor(true, a, b)
	} else if alEqual(opstr, "l.xor") {
		return xaAirOptKbOrxor(nil, a, b)
	} else if (alEqual(opstr, "l.add") || alEqual(opstr, "l.sub") || alEqual(opstr, "l.mul")) {
		return xaAirOptKbArith(opstr, a, b)
	} else {
		return nil
	}
}

// Width in bits of a narrow integer type (b1 i8 i16 i32), else 0.
func xaAirOptKbWidth(ty any) int64 {
	s := func() any { if (ty == nil) { return "" }; return alStr(ty) }()
	if alEqual(s, "b1") {
		return 1
	} else if alEqual(s, "i8") {
		return 8
	} else if alEqual(s, "i16") {
		return 16
	} else if alEqual(s, "i32") {
		return 32
	} else {
		return 0
	}
}

// `(l.zext (type i64) x)` is in [0, 2^w - 1] and `(l.sext (type i64) x)` in [-2^(w-1), 2^(w-1) - 1] for the
// width w of x's type.
func xaAirOptKbExt(zextP any, args any, valtbl any) any {
	w := xaAirOptKbWidth(xaAirVOpType(nth(1, args), valtbl))
	if (w == 0) {
		return nil
	} else if alTruthy(zextP) {
		return xaAirOptKbMk(nil, 0, (xaAirOptKbPow2(w) - 1), 0, (xaAirOptKbPow2(w) - 1))
	} else {
		return xaAirOptKbMk(
			nil,
			0,
			-1,
			(0 - xaAirOptKbPow2(alWrap((w - 1)))),
			(xaAirOptKbPow2(alWrap((w - 1))) - 1),
		)
	}
}

// `(l.load (type i64) s (i 6))` reads the length word of string s: a constant for an `h.const` string whose byte
// length slen-m records. `(l.load (type i64) v (i 3))` on a proven packed vector is non-negative (`[0, 2^50]`).
func xaAirOptKbLoad(args any, slenM any, valtbl any) any {
	ty := alHead(args)
	base := nth(1, args)
	off := nth(2, args)
	if (alEq(xaAirVOpTag(ty), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(ty)), "i64") &&
		alEq(xaAirVOpTag(base), alSym("var")) &&
		alEqual(off, []any{alSym("imm-i"), 6})) {
		n := alGet(slenM, xaAirVOpArg1(base))
		if (n == nil) {
			return nil
		} else {
			return xaAirOptKbK(n)
		}
	} else if (alEq(xaAirVOpTag(ty), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(ty)), "i64") &&
		alEq(xaAirVOpTag(base), alSym("var")) &&
		alEqual(off, []any{alSym("imm-i"), 3}) &&
		alTruthy(xaAirOptLicmPvecKindP(xaAirVValFacts(xaAirVOpArg1(base), valtbl)))) {
		return xaAirOptKbMk(nil, 0, 2251799813685247, 0, 1125899906842624)
	} else {
		return nil
	}
}

// Abstract value of a `val` constant's word: a fixnum n is n << 3 and nil is 7.
func xaAirOptKbHconst(args any) any {
	a0 := alHead(args)
	if (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(a0)) &&
		(!f64p(xaAirVOpArg1(a0))) &&
		alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a0)))) {
		return xaAirOptKbK(xaAirOptKbWrap((8 * xaAirVOpArg1(a0))))
	} else if alEq(xaAirVOpTag(a0), alSym("imm-nil")) {
		return xaAirOptKbK(7)
	} else {
		return nil
	}
}

// Abstract value of the single destination of instruction op/args (nil when unknown): integer ops, the free
// re-tags `l.val.bits` (same bits) and `l.fix.word` (bits AND -8), `h.refine`, `l.select` and constants.
func xaAirOptKbXfer(opstr any, args any, avM any, foldM any, slenM any, valtbl any) any {
	if (pairp(args) && pairp(alTail(args)) && alTruthy(xaAirOptLBinOpP(opstr))) {
		return xaAirOptKbBinop(opstr, alHead(args), nth(1, args), avM)
	} else if alEqual(opstr, "l.val.bits") {
		return xaAirOptKbWord(alHead(args), avM, valtbl)
	} else if alEqual(opstr, "l.fix.word") {
		f := xaAirOptKbOpndBf(alHead(args), avM)
		if (f == nil) {
			return nil
		} else {
			return xaAirOptKbAndC(f, -8)
		}
	} else if alEqual(opstr, "h.refine") {
		return xaAirOptKbWord(alHead(args), avM, valtbl)
	} else if alEqual(opstr, "h.const") {
		return xaAirOptKbHconst(args)
	} else if alEqual(opstr, "l.zext") {
		return xaAirOptKbExt(true, args, valtbl)
	} else if alEqual(opstr, "l.sext") {
		return xaAirOptKbExt(nil, args, valtbl)
	} else if alEqual(opstr, "l.load") {
		return xaAirOptKbLoad(args, slenM, valtbl)
	} else if (alEqual(opstr, "call.rt") && pairp(args)) {
		rtn := xaAirVCalleeName(args)
		if alEqual(rtn, "rt_b_i32_vec_ref") {
			return xaAirOptKbMk(nil, 0, -8, -17179869184, 17179869176)
		} else if alEqual(rtn, "rt_b_u8_vec_ref") {
			return xaAirOptKbMk(nil, 0, 2040, 0, 2040)
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.select") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args)))) {
		cv := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return alGet(foldM, xaAirVOpArg1(alHead(args))) }; return nil }()
		if alEq(cv, alSym("true")) {
			return xaAirOptKbWord(nth(1, args), avM, valtbl)
		} else if alEq(cv, alSym("false")) {
			return xaAirOptKbWord(nth(2, args), avM, valtbl)
		} else {
			return xaAirOptKbJoin(
				xaAirOptKbWord(nth(1, args), avM, valtbl),
				xaAirOptKbWord(nth(2, args), avM, valtbl),
			)
		}
	} else {
		return nil
	}
}

// Signed `a < b` (or-eq: `a <= b`) decided by the bounds: 'true, 'false or nil.
func xaAirOptKbCmpLt(a any, b any, orEq any) any {
	la := xaAirOptKbLo(a)
	ha := xaAirOptKbHi(a)
	lb := xaAirOptKbLo(b)
	hb := xaAirOptKbHi(b)
	if ((!(ha == nil)) &&
		(!(lb == nil)) &&
		alTruthy(func() any { if alTruthy(orEq) { return (ha <= lb) }; return (ha < lb) }())) {
		return alSym("true")
	} else if ((!(la == nil)) &&
		(!(hb == nil)) &&
		alTruthy(func() any { if alTruthy(orEq) { return (la > hb) }; return (la >= hb) }())) {
		return alSym("false")
	} else {
		return nil
	}
}

// Unsigned `a <u b` (or-eq: `<=u`): the signed test when both words are non-negative, and by sign when exactly one
// is known negative, a negative word being at least 2^63 unsigned.
func xaAirOptKbCmpUlt(a any, b any, orEq any) any {
	la := xaAirOptKbLo(a)
	ha := xaAirOptKbHi(a)
	lb := xaAirOptKbLo(b)
	hb := xaAirOptKbHi(b)
	if ((!(la == nil)) && (la >= 0) && (!(lb == nil)) && (lb >= 0)) {
		return xaAirOptKbCmpLt(a, b, orEq)
	} else if ((!(ha == nil)) && (ha < 0) && (!(lb == nil)) && (lb >= 0)) {
		return alSym("false")
	} else if ((!(la == nil)) && (la >= 0) && (!(hb == nil)) && (hb < 0)) {
		return alSym("true")
	} else {
		return nil
	}
}

// `a == b`: false for disjoint ranges or a constant with a bit the other side never sets, true for equal constants.
func xaAirOptKbCmpEq(a any, b any) any {
	ca := xaAirOptKbConst(a)
	cb := xaAirOptKbConst(b)
	la := xaAirOptKbLo(a)
	ha := xaAirOptKbHi(a)
	lb := xaAirOptKbLo(b)
	hb := xaAirOptKbHi(b)
	if ((!(ca == nil)) && (!(cb == nil))) {
		if (ca == cb) {
			return alSym("true")
		} else {
			return alSym("false")
		}
	} else if ((!(ha == nil)) && (!(lb == nil)) && (ha < lb)) {
		return alSym("false")
	} else if ((!(hb == nil)) && (!(la == nil)) && (hb < la)) {
		return alSym("false")
	} else if ((!(ca == nil)) && (!(alTruthy(xaAirOptKbSubP(ca, xaAirOptKbM(b)))))) {
		return alSym("false")
	} else if ((!(cb == nil)) && (!(alTruthy(xaAirOptKbSubP(cb, xaAirOptKbM(a)))))) {
		return alSym("false")
	} else {
		return nil
	}
}

// Static truth ('true or 'false) of the integer comparison `a opstr b` from its operands' values, else nil.
func xaAirOptKbCmp(opstr any, a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(opstr, "l.lt") {
		return xaAirOptKbCmpLt(a, b, nil)
	} else if alEqual(opstr, "l.le") {
		return xaAirOptKbCmpLt(a, b, true)
	} else if alEqual(opstr, "l.gt") {
		return xaAirOptKbCmpLt(b, a, nil)
	} else if alEqual(opstr, "l.ge") {
		return xaAirOptKbCmpLt(b, a, true)
	} else if alEqual(opstr, "l.ult") {
		return xaAirOptKbCmpUlt(a, b, nil)
	} else if alEqual(opstr, "l.ule") {
		return xaAirOptKbCmpUlt(a, b, true)
	} else if alEqual(opstr, "l.ugt") {
		return xaAirOptKbCmpUlt(b, a, nil)
	} else if alEqual(opstr, "l.uge") {
		return xaAirOptKbCmpUlt(b, a, true)
	} else if alEqual(opstr, "l.eq") {
		return xaAirOptKbCmpEq(a, b)
	} else if alEqual(opstr, "l.ne") {
		r := xaAirOptKbCmpEq(a, b)
		if alEq(r, alSym("true")) {
			return alSym("false")
		} else if alEq(r, alSym("false")) {
			return alSym("true")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Integer attribute `key` of an instruction attribute list, else nil.
func xaAirOptKbAttrInt(attrs any, key any) any {
	if (!pairp(attrs)) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		alEqual(alStr(alHead(alHead(attrs))), key) &&
		pairp(alTail(alHead(attrs))) &&
		numberp(nth(1, alHead(attrs))) &&
		(!(f64p(nth(1, alHead(attrs)))))) {
		return nth(1, alHead(attrs))
	} else {
		return xaAirOptKbAttrInt(alTail(attrs), key)
	}
}

// Marks the targets of the `blk-ref` / `sw-arm` operands of an `h.case` or `h.catch.enter` in spec-m: they are
// entered without visible edge arguments, so their parameters stay unknown.
func xaAirOptKbMarkRefs(args any, blkidx any, specM any) any {
	if (args == nil) {
		return specM
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		bid := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
		return xaAirOptKbMarkRefs(
			alTail(args),
			blkidx,
			func() any { if (bid == nil) { return specM }; return alPut(specM, bid, true) }(),
		)
	}
}

// True for the integer ops whose result the rewriter may replace: and/or/xor/add/sub/mul, shifts, extensions and
// loads.
func xaAirOptKbIntOpP(opstr any) any {
	return alOr(
		xaAirOptLBinOpP(opstr),
		func() any {
			return (alEqual(opstr, "l.load") || alEqual(opstr, "l.zext") || alEqual(opstr, "l.sext"))
		},
	)
}

// True for an AIR operand that is the immediate `(imm-i c)`.
func xaAirOptKbImmP(op any, c any) any {
	return (alEq(xaAirVOpTag(op), alSym("imm-i")) && alEqual(xaAirVOpArg1(op), c))
}

// True when ins already is the strength-reduction constant form `(l.add (imm-i c) (imm-i 0))`.
func xaAirOptKbConstFormP(ins any, c any) any {
	args := xaAirInstArgs(ins)
	return alAnd(
		alEqual(alStr(xaAirInstOp(ins)), "l.add"),
		func() any {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd(
						pairp(alTail(args)),
						func() any {
							return alAnd(xaAirOptKbImmP(alHead(args), c), func() any { return xaAirOptKbImmP(nth(1, args), 0) })
						},
					)
				},
			)
		},
	)
}

// Operand that a chain link reads, as an SSA name: the non-constant operand of an `l.and` with a constant, the
// shifted operand of a shift by a constant count, or the operand of a free re-tag; nil for any other instruction.
func xaAirOptKbLinkSrc(ins any, avM any) any {
	op := xaAirInstOp(ins)
	opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
	args := xaAirInstArgs(ins)
	a := alHead(args)
	b := func() any { if pairp(args) { return alHead(alTail(args)) }; return nil }()
	va := func() any { if alEq(xaAirVOpTag(a), alSym("var")) { return xaAirVOpArg1(a) }; return nil }()
	vb := func() any { if alEq(xaAirVOpTag(b), alSym("var")) { return xaAirVOpArg1(b) }; return nil }()
	if (alEqual(opstr, "l.val.bits") || alEqual(opstr, "l.fix.word")) {
		return va
	} else if (b == nil) {
		return nil
	} else if alEqual(opstr, "l.and") {
		if ((!(va == nil)) && (!(xaAirOptKbConst(xaAirOptKbOpnd(b, avM)) == nil))) {
			return va
		} else if ((!(vb == nil)) && (!(xaAirOptKbConst(xaAirOptKbOpnd(a, avM)) == nil))) {
			return vb
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.shl") || alEqual(opstr, "l.sar") || alEqual(opstr, "l.shr")) {
		if ((!(va == nil)) && (!(xaAirOptKbConst(xaAirOptKbOpnd(b, avM)) == nil))) {
			return va
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when instruction ins, whose result has abstract value av, may be rewritten: a constant integer result not
// yet in constant form, or a link reading a source at least two links back or masking nothing.
func xaAirOptKbCandP(ins any, opstr any, av any, avM any) any {
	c := xaAirOptKbConst(av)
	if (!alTruthy(xaAirOptKbIntOpP(opstr))) {
		return nil
	} else if (!(c == nil)) {
		return alAnd(xaAirLFixnumFits(c), func() any { return (!(alTruthy(xaAirOptKbConstFormP(ins, c)))) })
	} else {
		x := xaAirOptKbLinkSrc(ins, avM)
		src := xaAirOptKbSrc(av)
		return alAnd(
			(!(x == nil)),
			func() any {
				return alAnd(
					stringp(src),
					func() any {
						return alOr(
							(!(alEqual(src, x))),
							func() any {
								return alAnd(
									alEqual(opstr, "l.and"),
									func() any {
										return xaAirOptKbSubP(xaAirOptKbM(alGet(avM, x)), nth(2, av))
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

// Walk step for an `l.*` instruction with one destination: a decided comparison enters fold-m, and an `i64` or
// `val` result with a known abstract value enters av-m. Returns the new (av-m fold-m slen-m spec-m cand), or nil.
func xaAirOptKbStepL(ins any, opstr any, valtbl any, avM any, foldM any, slenM any, specM any, cand any) any {
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	if ((dsts == nil) || (!(alTail(dsts) == nil))) {
		return nil
	} else {
		dn := xaAirVDstName(alHead(dsts))
		dty := alStr(xaAirVDstType(alHead(dsts)))
		if alEqual(dty, "b1") {
			if (pairp(args) && pairp(alTail(args)) && alTruthy(xaAirOptLCmpOpP(opstr))) {
				tv := xaAirOptKbCmp(
					opstr,
					xaAirOptKbWord(alHead(args), avM, valtbl),
					xaAirOptKbWord(nth(1, args), avM, valtbl),
				)
				if (tv == nil) {
					return nil
				} else {
					return []any{avM, alPut(foldM, dn, tv), slenM, specM, true}
				}
			} else {
				return nil
			}
		} else if (alEqual(dty, "i64") || alEqual(dty, "val")) {
			if alTruthy(xaAirOptR2HoistedVarP(dn)) {
				return nil
			} else {
				av := xaAirOptKbXfer(opstr, args, avM, foldM, slenM, valtbl)
				if (av == nil) {
					return nil
				} else {
					return []any{
						alPut(avM, dn, av),
						foldM,
						slenM,
						specM,
						alOr(cand, func() any { return xaAirOptKbCandP(ins, opstr, av, avM) }),
					}
				}
			}
		} else {
			return nil
		}
	}
}

// Walk step for an `h.*` instruction: `h.case` / `h.catch.enter` targets enter spec-m, an `h.const` string its
// length into slen-m, and `h.const` / `h.refine` words into av-m. Returns the new state list, or nil.
func xaAirOptKbStepH(ins any, opstr any, blkidx any, valtbl any, avM any, foldM any, slenM any, specM any, cand any) any {
	if (alEqual(opstr, "h.case") || alEqual(opstr, "h.catch.enter")) {
		return []any{avM, foldM, slenM, xaAirOptKbMarkRefs(xaAirInstArgs(ins), blkidx, specM), cand}
	} else if (!(alEqual(opstr, "h.const") || alEqual(opstr, "h.refine"))) {
		return nil
	} else {
		dsts := xaAirInstDsts(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		sl := func() any { if ((!(dn == nil)) && alEqual(opstr, "h.const")) { return xaAirOptKbAttrInt(xaAirInstAttrs(ins), "slen") }; return nil }()
		av := func() any { if (dn == nil) { return nil }; return xaAirOptKbXfer(opstr, xaAirInstArgs(ins), avM, foldM, slenM, valtbl) }()
		if ((sl == nil) && (av == nil)) {
			return nil
		} else {
			return []any{
				func() any { if (av == nil) { return avM }; return alPut(avM, dn, av) }(),
				foldM,
				func() any { if (sl == nil) { return slenM }; return alPut(slenM, dn, sl) }(),
				specM,
				cand,
			}
		}
	}
}

// Abstract interpretation of insts[i..n), threading (av-m fold-m slen-m spec-m cand); cand records that some
// rewrite may apply. Returns that list.
func xaAirOptKbInsts(insts []any, i int64, n int64, blkidx any, valtbl any, avM any, foldM any, slenM any, specM any, cand any) any {
	if (i >= n) {
		return []any{avM, foldM, slenM, specM, cand}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		c0 := func() any { if (alLen(opstr) >= 4) { return alAt(opstr, 0) }; return 0 }()
		r := func() any {
			if (c0 == 108) {
				return xaAirOptKbStepL(ins, opstr, valtbl, avM, foldM, slenM, specM, cand)
			} else if (c0 == 104) {
				return xaAirOptKbStepH(ins, opstr, blkidx, valtbl, avM, foldM, slenM, specM, cand)
			} else if ((c0 == 99) && alEqual(opstr, "call.rt")) {
				return xaAirOptKbStepL(ins, opstr, valtbl, avM, foldM, slenM, specM, cand)
			} else {
				return nil
			}
		}()
		if (r == nil) {
			return xaAirOptKbInsts(insts, alWrap((i + 1)), n, blkidx, valtbl, avM, foldM, slenM, specM, cand)
		} else {
			return xaAirOptKbInsts(
				insts,
				alWrap((i + 1)),
				n,
				blkidx,
				valtbl,
				alHead(r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				alHead(alTail(alTail(alTail(alTail(r))))),
			)
		}
	}
}

// Abstract values of a list of edge arguments, or the symbol `top` when none is known.
func xaAirOptKbArgAvs(args any, avM any, valtbl any, acc any, any_2 any) any {
	if (args == nil) {
		if alTruthy(any_2) {
			return reverse(acc)
		} else {
			return alSym("top")
		}
	} else {
		av := xaAirOptKbWord(alHead(args), avM, valtbl)
		return xaAirOptKbArgAvs(
			alTail(args),
			avM,
			valtbl,
			alCons(av, acc),
			alOr(any_2, func() any { return (!(av == nil)) }),
		)
	}
}

// Records one forward edge `bref` (a `blk-ref`) leaving the block of RPO rank r: the target's pend-m entry gains the
// edge's argument values. Back edges (to a rank at or before r) add nothing; their targets' parameters are unknown.
func xaAirOptKbEdge(bref any, r any, rn any, blkidx any, avM any, valtbl any, pendM any) any {
	s := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
	if (s == nil) {
		return pendM
	} else {
		rs := xaAirOptRnGet(rn, s)
		if ((rs == nil) || (rs <= r)) {
			return pendM
		} else {
			args := xaAirVOpArg2(bref)
			return alPut(pendM, s, alCons(func() any { if (args == nil) { return nil }; return xaAirOptKbArgAvs(args, avM, valtbl, nil, nil) }(), alGet(pendM, s)))
		}
	}
}

// Records every `blk-ref` and `sw-arm` target among terminator operands as a live edge.
func xaAirOptKbEdgesAll(args any, r any, rn any, blkidx any, avM any, valtbl any, pendM any) any {
	if (args == nil) {
		return pendM
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		return xaAirOptKbEdgesAll(
			alTail(args),
			r,
			rn,
			blkidx,
			avM,
			valtbl,
			func() any { if (bref == nil) { return pendM }; return xaAirOptKbEdge(bref, r, rn, blkidx, avM, valtbl, pendM) }(),
		)
	}
}

// Records the live out-edges of a terminator: a `br` on a decided condition keeps only its taken edge.
func xaAirOptKbEdges(term any, r any, rn any, blkidx any, avM any, foldM any, valtbl any, pendM any) any {
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	cv := func() any {
		if ((!(term == nil)) &&
			alEqual(alStr(xaAirTermOp(term)), "br") &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			return alGet(foldM, xaAirVOpArg1(alHead(args)))
		} else {
			return nil
		}
	}()
	if alEq(cv, alSym("true")) {
		return xaAirOptKbEdge(nth(1, args), r, rn, blkidx, avM, valtbl, pendM)
	} else if alEq(cv, alSym("false")) {
		return xaAirOptKbEdge(nth(2, args), r, rn, blkidx, avM, valtbl, pendM)
	} else {
		return xaAirOptKbEdgesAll(args, r, rn, blkidx, avM, valtbl, pendM)
	}
}

// True when some edge record is `top` (every argument unknown).
func xaAirOptKbAnyTopP(edges any) any {
	if (edges == nil) {
		return nil
	} else if alEq(alHead(edges), alSym("top")) {
		return true
	} else {
		return xaAirOptKbAnyTopP(alTail(edges))
	}
}

// Join of the head elements of the edge argument lists (nil when there is no edge).
func xaAirOptKbJoinHeads(edges any, acc any) any {
	if (edges == nil) {
		return acc
	} else if (acc == nil) {
		return nil
	} else {
		return xaAirOptKbJoinHeads(alTail(edges), xaAirOptKbJoin(acc, alHead(alHead(edges))))
	}
}

// Each edge argument list without its head element.
func xaAirOptKbTails(edges any, acc any) any {
	if (edges == nil) {
		return reverse(acc)
	} else {
		return xaAirOptKbTails(alTail(edges), alCons(alTail(alHead(edges)), acc))
	}
}

// Extract `(lo . hi)` from a `(range lo hi)` fact on a parameter, or nil.
func xaAirOptKbParamRng(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		pairp(alTail(alTail(alHead(fs)))) &&
		numberp(nth(1, alHead(fs))) &&
		(!(f64p(nth(1, alHead(fs))))) &&
		numberp(nth(2, alHead(fs))) &&
		(!(f64p(nth(2, alHead(fs))))) &&
		(nth(1, alHead(fs)) <= nth(2, alHead(fs)))) {
		return alCons(nth(1, alHead(fs)), nth(2, alHead(fs)))
	} else {
		return xaAirOptKbParamRng(alTail(fs))
	}
}

// Abstract values of a block's parameters: the join of the live incoming edges' arguments, or for blocks with
// unknown inputs (edges nil) the declared facts (`fix` on a `val` clears the tag bits; `range` narrows [lo, hi]).
func xaAirOptKbParams(params any, edges any, avM any) any {
	if (params == nil) {
		return avM
	} else {
		p := alHead(params)
		j := func() any { if (edges == nil) { return nil }; return xaAirOptKbJoinHeads(alTail(edges), alHead(alHead(edges))) }()
		fs := xaAirVParamFacts(p)
		av := func() any {
			if (!(j == nil)) {
				return j
			} else if (alEqual(alStr(xaAirVParamType(p)), "val") && alTruthy(xaAirVHasFactP(fs, "fix"))) {
				rg := xaAirOptKbParamRng(fs)
				if ((!(rg == nil)) &&
					((alHead(rg) * 8) >= -9223372036854775808) &&
					((alTail(rg) * 8) <= 9223372036854775807)) {
					lo8 := (alHead(rg) * 8)
					hi8 := (alTail(rg) * 8)
					return xaAirOptKbMk(
						nil,
						0,
						func() any { if (lo8 >= 0) { return 9223372036854775800 }; return -8 }(),
						lo8,
						hi8,
					)
				} else {
					return []any{nil, 0, -8, nil, nil}
				}
			} else {
				return nil
			}
		}()
		return xaAirOptKbParams(
			alTail(params),
			func() any { if (edges == nil) { return nil }; return xaAirOptKbTails(edges, nil) }(),
			func() any { if (av == nil) { return avM }; return alPut(avM, xaAirVParamName(p), av) }(),
		)
	}
}

// Marks every target of a terminator operand (`blk-ref` or `sw-arm`) at or before RPO rank r as a back-edge
// target in back-m.
func xaAirOptKbBackArgs(args any, r any, rn any, blkidx any, backM any) any {
	if (args == nil) {
		return backM
	} else {
		a := alHead(args)
		tag := xaAirVOpTag(a)
		bref := func() any {
			if alEq(tag, alSym("blk-ref")) {
				return a
			} else if alEq(tag, alSym("sw-arm")) {
				return nth(2, a)
			} else {
				return nil
			}
		}()
		s := func() any { if (pairp(bref) && alEq(alHead(bref), alSym("blk-ref"))) { return alGet(blkidx, xaAirVOpArg1(bref)) }; return nil }()
		rs := func() any { if (s == nil) { return nil }; return xaAirOptRnGet(rn, s) }()
		return xaAirOptKbBackArgs(
			alTail(args),
			r,
			rn,
			blkidx,
			func() any { if ((!(rs == nil)) && (rs <= r)) { return alPut(backM, s, true) }; return backM }(),
		)
	}
}

// spec-m extended by every block a non-terminator instruction of insts[i..n) targets (`h.case` arms, catch handlers).
func xaAirOptKbSpecInsts(insts []any, i int64, n int64, blkidx any, specM any) any {
	if (i >= n) {
		return specM
	} else {
		return xaAirOptKbSpecInsts(
			insts,
			alWrap((i + 1)),
			n,
			blkidx,
			xaAirOptKbMarkRefs(xaAirInstArgs(alVecRef(insts, i)), blkidx, specM),
		)
	}
}

// Pre-scan of the reachable blocks rpo for instruction-level block targets: such a block is entered with unknown
// values from wherever its `h.case` or `h.catch.enter` sits, before or after it in RPO.
func xaAirOptKbSpecScan(rpo any, blocks any, blkidx any, specM any) any {
	if (rpo == nil) {
		return specM
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, alHead(rpo)))
		return xaAirOptKbSpecScan(
			alTail(rpo),
			blocks,
			blkidx,
			xaAirOptKbSpecInsts(insts, 0, alLen(insts), blkidx, specM),
		)
	}
}

// Back-edge targets (loop headers) of the reachable blocks rpo.
func xaAirOptKbBack(rpo any, blocks any, rn any, blkidx any, backM any) any {
	if (rpo == nil) {
		return backM
	} else {
		b := alHead(rpo)
		term := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirOptKbBack(
			alTail(rpo),
			blocks,
			rn,
			blkidx,
			func() any { if (term == nil) { return backM }; return xaAirOptKbBackArgs(xaAirTermArgs(term), xaAirOptRnGet(rn, b), rn, blkidx, backM) }(),
		)
	}
}

// Forward walk over the blocks rpo. A block is live when it is the entry, a handler, a special target (pre-scanned
// into spec-m), a back-edge target (its back edge may come from a live block visited later) or has a live forward
// incoming edge; other blocks are dead and skipped. Returns (av-m fold-m live-m cand).
func xaAirOptKbWalk(rpo any, blocks any, blkidx any, rn any, valtbl any, avM any, foldM any, slenM any, specM any, pendM any, backM any, liveM any, cand any) any {
	if (rpo == nil) {
		return []any{avM, foldM, liveM, cand}
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		edges := alGet(pendM, b)
		special := alOr(
			(b == 0),
			func() any {
				return alOr(alHas(specM, b), func() any { return xaAirOptTagsHasP(xaAirBlkAttrs(blk), "handler") })
			},
		)
		if ((!alTruthy(special)) && (edges == nil) && (!(alHas(backM, b)))) {
			return xaAirOptKbWalk(
				alTail(rpo),
				blocks,
				blkidx,
				rn,
				valtbl,
				avM,
				foldM,
				slenM,
				specM,
				pendM,
				backM,
				liveM,
				cand,
			)
		} else {
			params := xaAirBlkParams(blk)
			unknown := alOr(
				special,
				func() any {
					return alOr(alHas(backM, b), func() any { return xaAirOptKbAnyTopP(edges) })
				},
			)
			av1 := func() any {
				if (params == nil) {
					return avM
				} else {
					return xaAirOptKbParams(
						params,
						func() any { if alTruthy(unknown) { return nil }; return edges }(),
						avM,
					)
				}
			}()
			insts := xaAirBlkInsts(blk)
			ir := xaAirOptKbInsts(insts, 0, alLen(insts), blkidx, valtbl, av1, foldM, slenM, specM, cand)
			av2 := alHead(ir)
			fold2 := nth(1, ir)
			pend2 := xaAirOptKbEdges(xaAirBlkTerm(blk), xaAirOptRnGet(rn, b), rn, blkidx, av2, fold2, valtbl, pendM)
			return xaAirOptKbWalk(
				alTail(rpo),
				blocks,
				blkidx,
				rn,
				valtbl,
				av2,
				fold2,
				nth(2, ir),
				nth(3, ir),
				pend2,
				backM,
				alPut(liveM, b, true),
				alHead(alTail(alTail(alTail(alTail(ir))))),
			)
		}
	}
}

// Adds the operand uses of insts[i..n) to uses; a decided comparison's operands are not counted.
func xaAirOptKbCountInsts(insts []any, i int64, n int64, foldM any, uses any) any {
	if (i >= n) {
		return uses
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		folded := (pairp(dsts) && (alTail(dsts) == nil) && alHas(foldM, xaAirVDstName(alHead(dsts))))
		return xaAirOptKbCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			foldM,
			func() any { if alTruthy(folded) { return uses }; return xaAirOptCountUsesOps(xaAirInstArgs(ins), uses) }(),
		)
	}
}

// Use counts over the live blocks of rpo, terminators included.
func xaAirOptKbCount(rpo any, blocks any, liveM any, foldM any, uses any) any {
	if (rpo == nil) {
		return uses
	} else {
		b := alHead(rpo)
		if (!(alHas(liveM, b))) {
			return xaAirOptKbCount(alTail(rpo), blocks, liveM, foldM, uses)
		} else {
			blk := alVecRef(blocks, b)
			insts := xaAirBlkInsts(blk)
			term := xaAirBlkTerm(blk)
			u1 := xaAirOptKbCountInsts(insts, 0, alLen(insts), foldM, uses)
			return xaAirOptKbCount(
				alTail(rpo),
				blocks,
				liveM,
				foldM,
				func() any { if (term == nil) { return u1 }; return xaAirOptCountUsesOps(xaAirTermArgs(term), u1) }(),
			)
		}
	}
}

// Backward sweep over insts[i] down to index 0: an effect-free instruction whose results are all unused releases
// its operand uses (decided comparisons never counted theirs).
func xaAirOptKbSweepInsts(insts []any, i int64, foldM any, uses any) any {
	if (i < 0) {
		return uses
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		folded := (pairp(dsts) && (alTail(dsts) == nil) && alHas(foldM, xaAirVDstName(alHead(dsts))))
		return xaAirOptKbSweepInsts(
			insts,
			alWrap((i - 1)),
			foldM,
			func() any { if ((!alTruthy(folded)) && alTruthy(xaAirOptDceDroppableP(ins, uses))) { return xaAirOptDecUsesOps(xaAirInstArgs(ins), uses) }; return uses }(),
		)
	}
}

// Releases the operand uses of dead instructions over the live blocks in reverse RPO (rev-rpo), so that a use count
// reflects only code that survives dead-code elimination.
func xaAirOptKbSweep(revRpo any, blocks any, liveM any, foldM any, uses any) any {
	if (revRpo == nil) {
		return uses
	} else {
		b := alHead(revRpo)
		return xaAirOptKbSweep(
			alTail(revRpo),
			blocks,
			liveM,
			foldM,
			func() any {
				if alHas(liveM, b) {
					insts := xaAirBlkInsts(alVecRef(blocks, b))
					return xaAirOptKbSweepInsts(insts, alWrap((alLen(insts) - 1)), foldM, uses)
				} else {
					return uses
				}
			}(),
		)
	}
}

// Machine instructions a chain link costs: re-tags are free, except an `l.fix.word` the backend must mask.
func xaAirOptKbLinkCost(ins any, avM any) int64 {
	op := xaAirInstOp(ins)
	opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
	if alEqual(opstr, "l.val.bits") {
		return 0
	} else if alEqual(opstr, "l.fix.word") {
		if (alTruthy(xaAirOptTagsHasP(xaAirInstAttrs(ins), "tag0")) ||
			alTruthy(xaAirOptKbSubP(xaAirOptKbM(xaAirOptKbOpnd(alHead(xaAirInstArgs(ins)), avM)), -8))) {
			return 0
		} else {
			return 1
		}
	} else {
		return 1
	}
}

// Instructions that die when chain value vn is recomputed from src, added to acc: the links toward src (starting at
// vn's own operand) that share the source and whose only use is the next link. ctx = (av-m fold-m uses blocks
// valtbl).
func xaAirOptKbOldCost(vn any, src any, ctx any, acc int64) int64 {
	avM := alHead(ctx)
	blocks := nth(3, ctx)
	valtbl := alHead(alTail(alTail(alTail(alTail(ctx)))))
	ins := xaAirOptLKgfDef(vn, valtbl, blocks)
	x := func() any { if (ins == nil) { return nil }; return xaAirOptKbLinkSrc(ins, avM) }()
	xi := func() any { if ((x == nil) || alEqual(x, src) || (!(alEqual(alGet(nth(2, ctx), x), 1)))) { return nil }; return xaAirOptLKgfDef(x, valtbl, blocks) }()
	if ((xi == nil) ||
		(xaAirOptKbLinkSrc(xi, avM) == nil) ||
		(!(alEqual(xaAirOptKbSrc(alGet(avM, x)), src)))) {
		return acc
	} else {
		return xaAirOptKbOldCost(x, src, ctx, alWrap((acc + xaAirOptKbLinkCost(xi, avM))))
	}
}

// Cheapest canonical form of chain value av = (src s m ...) as (cost op shift mask), or nil when none applies: op
// 'copy (src itself), 'and (`src & m`), 'sar / 'shr / 'shl (the shift alone already equals the value), 'sar-and /
// 'shl-and (shift, then mask). A mask outside the sign-extended imm32 range costs one more instruction, and one
// outside the fixnum range is never emitted. A tagged value (tag bits known zero) must end in an instruction the
// MIR verifier's R1 rule accepts as a fixnum witness: a mask with clear tag bits, a left shift by 3 or more, or a
// copy of the source when src-bits says it is the word of a `val` (never a bare right shift or short left shift).
func xaAirOptKbPlan(av any, avM any, srcBits any) any {
	src := alHead(av)
	s := nth(1, av)
	m := nth(2, av)
	poss := xaAirOptKbM(alGet(avM, src))
	tagged := xaAirOptKbSubP(m, -8)
	mc := func() any {
		if alTruthy(xaAirOptKbImm32P(m)) {
			return 1
		} else if alTruthy(xaAirLFixnumFits(m)) {
			return 2
		} else {
			return 0
		}
	}()
	if (s == 0) {
		if (alTruthy(xaAirOptKbSubP(poss, m)) && ((!alTruthy(tagged)) || alTruthy(srcBits))) {
			return []any{0, alSym("copy"), 0, m}
		} else if (mc == 0) {
			return nil
		} else {
			return []any{mc, alSym("and"), 0, m}
		}
	} else if (s > 0) {
		if ((!alTruthy(tagged)) && alTruthy(xaAirOptKbSubP(xaAirOptKbSar(poss, s), m))) {
			return []any{1, alSym("sar"), s, m}
		} else if ((!alTruthy(tagged)) &&
			alTruthy(xaAirOptKbSubP(xaAirOptKbShr(poss, s), m)) &&
			(xaAirOptKbShr(m, alWrap((64 - s))) == 0)) {
			return []any{1, alSym("shr"), s, m}
		} else if (mc == 0) {
			return nil
		} else {
			return []any{alWrap((1 + mc)), alSym("sar-and"), s, m}
		}
	} else if (alTruthy(xaAirOptKbSubP(xaAirOptKbShl(poss, alWrap((0 - s))), m)) &&
		((!alTruthy(tagged)) || (s <= -3))) {
		return []any{1, alSym("shl"), alWrap((0 - s)), m}
	} else if (mc == 0) {
		return nil
	} else {
		return []any{alWrap((1 + mc)), alSym("shl-and"), alWrap((0 - s)), m}
	}
}

// Prepends the instructions of plan pl (from source src into ins's destination) to the reversed list acc, with a
// fresh temporary for the shift of a two-step plan; returns (acc . tmp).
func xaAirOptKbEmit(pl any, src any, ins any, valtbl any, tmp any, acc any) any {
	dsts := xaAirInstDsts(ins)
	facts := xaAirInstFacts(ins)
	isrc := xaAirInstSrc(ins)
	kind := nth(1, pl)
	sv := []any{alSym("var"), src}
	sh := []any{alSym("imm-i"), nth(2, pl)}
	mk := []any{alSym("imm-i"), nth(3, pl)}
	if alEq(kind, alSym("copy")) {
		return alCons(alCons(xaAirMkInst(dsts, "l.add", []any{sv, []any{alSym("imm-i"), 0}}, facts, isrc, nil), acc), tmp)
	} else if alEq(kind, alSym("and")) {
		return alCons(alCons(xaAirMkInst(dsts, "l.and", []any{sv, mk}, facts, isrc, nil), acc), tmp)
	} else if alEq(kind, alSym("sar")) {
		return alCons(alCons(xaAirMkInst(dsts, "l.sar", []any{sv, sh}, facts, isrc, nil), acc), tmp)
	} else if alEq(kind, alSym("shr")) {
		return alCons(alCons(xaAirMkInst(dsts, "l.shr", []any{sv, sh}, facts, isrc, nil), acc), tmp)
	} else if alEq(kind, alSym("shl")) {
		return alCons(alCons(xaAirMkInst(dsts, "l.shl", []any{sv, sh}, facts, isrc, nil), acc), tmp)
	} else {
		fr := xaAirOptFreshVar("kb_", tmp, valtbl)
		t1 := xaAirMkInst(
			[]any{[]any{alHead(fr), "i64"}},
			func() any { if alEq(kind, alSym("sar-and")) { return "l.sar" }; return "l.shl" }(),
			[]any{sv, sh},
			nil,
			isrc,
			nil,
		)
		t2 := xaAirMkInst(dsts, "l.and", []any{[]any{alSym("var"), alHead(fr)}, mk}, facts, isrc, nil)
		return alCons(alCons(t2, alCons(t1, acc)), alTail(fr))
	}
}

// Rewrites one `i64` result dn of ins with abstract value av: a constant becomes the constant form, and a chain
// value whose plan is cheaper than the links that die is recomputed from its source. Returns (acc . tmp), or nil
// when ins stays.
func xaAirOptKbRwInt(ins any, dn any, av any, ctx any, tmp any, acc any) any {
	avM := alHead(ctx)
	c := xaAirOptKbConst(av)
	src := xaAirOptKbSrc(av)
	if (!(alHas(nth(2, ctx), dn))) {
		return nil
	} else if (!(c == nil)) {
		if ((!alTruthy(xaAirLFixnumFits(c))) || alTruthy(xaAirOptKbConstFormP(ins, c))) {
			return nil
		} else {
			return alCons(alCons(xaAirMkInst(
				xaAirInstDsts(ins),
				"l.add",
				[]any{[]any{alSym("imm-i"), c}, []any{alSym("imm-i"), 0}},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				nil,
			), acc), tmp)
		}
	} else if ((!stringp(src)) || alEqual(src, dn) || (xaAirOptKbLinkSrc(ins, avM) == nil)) {
		return nil
	} else {
		valtbl := alHead(alTail(alTail(alTail(alTail(ctx)))))
		d := xaAirOptKbDefOf([]any{alSym("var"), src}, valtbl, nth(3, ctx))
		pl := xaAirOptKbPlan(av, avM, (pairp(d) && alEqual(alHead(d), "l.val.bits")))
		if ((!(pl == nil)) && (alHead(pl) < xaAirOptKbOldCost(dn, src, ctx, 1))) {
			return xaAirOptKbEmit(pl, src, ins, valtbl, tmp, acc)
		} else {
			return nil
		}
	}
}

// Rewrites insts[i..n) under ctx = (av-m fold-m uses blocks valtbl): decided comparisons become b1 constants, then
// constant and chain results as above. Returns (insts-or-nil . tmp), nil when unchanged.
func xaAirOptKbRwInsts(insts []any, i int64, n int64, ctx any, tmp any, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return nil }(), tmp)
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		tv := func() any { if (dn == nil) { return nil }; return alGet(nth(1, ctx), dn) }()
		r := func() any {
			if (dn == nil) {
				return nil
			} else if (!(tv == nil)) {
				return alCons(alCons(xaAirOptLB1FoldInst(dsts, xaAirInstSrc(ins), xaAirInstAttrs(ins), alEq(tv, alSym("true"))), acc), tmp)
			} else if (alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") && alTruthy(xaAirOptKbIntOpP(opstr))) {
				av := alGet(alHead(ctx), dn)
				if (av == nil) {
					return nil
				} else {
					return xaAirOptKbRwInt(ins, dn, av, ctx, tmp, acc)
				}
			} else {
				return nil
			}
		}()
		if (r == nil) {
			return xaAirOptKbRwInsts(insts, alWrap((i + 1)), n, ctx, tmp, alCons(ins, acc), chg)
		} else {
			return xaAirOptKbRwInsts(insts, alWrap((i + 1)), n, ctx, alTail(r), alHead(r), true)
		}
	}
}

// Rewrites the live blocks of rpo, turning each `br` on a decided condition into a jump to its taken target, so the
// CFG keeps exactly the edges the walk found live and every value a rewrite reads still dominates its use. Returns
// (changed-block-map tmp folded), the map from block index to new block and whether a terminator folded.
func xaAirOptKbRwBlks(rpo any, blocks any, liveM any, ctx any, tmp any, blksM any, folded any) any {
	if (rpo == nil) {
		return []any{blksM, tmp, folded}
	} else {
		b := alHead(rpo)
		if (!(alHas(liveM, b))) {
			return xaAirOptKbRwBlks(alTail(rpo), blocks, liveM, ctx, tmp, blksM, folded)
		} else {
			blk := alVecRef(blocks, b)
			insts := xaAirBlkInsts(blk)
			r := xaAirOptKbRwInsts(insts, 0, alLen(insts), ctx, tmp, nil, nil)
			term := xaAirBlkTerm(blk)
			nterm := xaAirOptCfoldTerm(term, nth(1, ctx))
			tchg := (!(alEq(nterm, term)))
			return xaAirOptKbRwBlks(
				alTail(rpo),
				blocks,
				liveM,
				ctx,
				alTail(r),
				func() any {
					if ((alHead(r) == nil) && (!alTruthy(tchg))) {
						return blksM
					} else {
						return alPut(blksM, b, xaAirMkBlk(
							xaAirBlkId(blk),
							xaAirBlkName(blk),
							xaAirBlkParams(blk),
							func() any { if (alHead(r) == nil) { return insts }; return alHead(r) }(),
							nterm,
							xaAirBlkAttrs(blk),
						))
					}
				}(),
				alOr(folded, func() any { return tchg }),
			)
		}
	}
}

// True for an and or shift whose second operand (for an `l.and`, either operand) is an `imm-i`: a chain link shape.
func xaAirOptKbLinkShapeP(opstr any, args any) any {
	return (pairp(args) &&
		pairp(alTail(args)) &&
		((alEqual(opstr, "l.and") &&
				(alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) ||
					alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")))) ||
			((alEqual(opstr, "l.sar") || alEqual(opstr, "l.shr") || alEqual(opstr, "l.shl")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")))))
}

// Defining op and instruction of SSA operand op, as (opstr . ins), or nil for params, immediates and unknown names.
func xaAirOptKbDefOf(op any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("var")))) {
		return nil
	} else {
		ins := xaAirOptLKgfDef(xaAirVOpArg1(op), valtbl, blocks)
		if (ins == nil) {
			return nil
		} else {
			return alCons(xaAirOptLKgfOp(ins), ins)
		}
	}
}

// Instruction among the three before insts[i] that defines SSA operand op, as (index . ins), or nil.
func xaAirOptKbNearIns(insts []any, i int64, op any) any {
	j := func() any { if alEq(xaAirVOpTag(op), alSym("var")) { return xaAirOptKbNearDef(insts, i, xaAirVOpArg1(op), 3) }; return -1 }()
	if (j < 0) {
		return nil
	} else {
		return alCons(j, alVecRef(insts, j))
	}
}

// Opcode string of instruction ins.
func xaAirOptKbOpOf(ins any) any {
	op := xaAirInstOp(ins)
	if stringp(op) {
		return op
	} else {
		return alStr(op)
	}
}

// True when the link insts[i] reads a value computed just before it by another link, directly or through an
// `l.val.bits` of an `l.fix.word` (each definition within three instructions of its use, as the lowering emits
// chains). Chains spread further apart are still folded when another reason brings the function to the walk.
func xaAirOptKbChainP(insts []any, i int64, args any) any {
	x := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("var")) { return alHead(args) }; return nth(1, args) }()
	d := xaAirOptKbNearIns(insts, i, x)
	op := func() any { if (d == nil) { return "" }; return xaAirOptKbOpOf(alTail(d)) }()
	d2 := func() any { if alEqual(op, "l.val.bits") { return xaAirOptKbNearIns(insts, alHead(d), alHead(xaAirInstArgs(alTail(d)))) }; return nil }()
	d3 := func() any { if (pairp(d2) && alEqual(xaAirOptKbOpOf(alTail(d2)), "l.fix.word")) { return xaAirOptKbNearIns(insts, alHead(d2), alHead(xaAirInstArgs(alTail(d2)))) }; return d }()
	return alAnd(
		pairp(d3),
		func() any {
			return alOr(
				xaAirOptKbLinkShapeP(xaAirOptKbOpOf(alTail(d3)), xaAirInstArgs(alTail(d3))),
				func() any {
					return alEqual(xaAirOptKbOpOf(alTail(d3)), "l.mul")
				},
			)
		},
	)
}

// True for `(l.load (type i64) v (i 6))` reading the length word of an `h.const` string with a recorded length.
func xaAirOptKbConstLenLoadP(args any, valtbl any, blocks any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				pairp(alTail(args)),
				func() any {
					return alAnd(
						pairp(alTail(alTail(args))),
						func() any {
							return alAnd(
								alEqual(nth(2, args), []any{alSym("imm-i"), 6}),
								func() any {
									return func() any {
										d := xaAirOptKbDefOf(nth(1, args), valtbl, blocks)
										return (pairp(d) &&
											alEqual(alHead(d), "h.const") &&
											(!(xaAirOptKbAttrInt(xaAirInstAttrs(alTail(d)), "slen") == nil)))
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

// Opcodes whose result range can decide a comparison by themselves (masks, shifts, extensions, arithmetic).
func xaAirOptKbRangeOpP(opstr any) any {
	return (alEqual(opstr, "l.and") ||
		alEqual(opstr, "l.shr") ||
		alEqual(opstr, "l.sar") ||
		alEqual(opstr, "l.shl") ||
		alEqual(opstr, "l.zext") ||
		alEqual(opstr, "l.add") ||
		alEqual(opstr, "l.sub") ||
		alEqual(opstr, "l.mul") ||
		alEqual(opstr, "l.or") ||
		alEqual(opstr, "l.xor"))
}

// Index of the instruction among the k before insts[i] whose single destination is name, or -1.
func xaAirOptKbNearDef(insts []any, i int64, name any, k int64) int64 {
	if ((k <= 0) || (i <= 0)) {
		return -1
	} else if alTruthy(func() any {
		ds := xaAirInstDsts(alVecRef(insts, alWrap((i - 1))))
		return (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), name))
	}()) {
		return alWrap((i - 1))
	} else {
		return xaAirOptKbNearDef(insts, alWrap((i - 1)), name, alWrap((k - 1)))
	}
}

// Abstract value of operand v at insts[i] from the definitions just before it (each within three instructions of its
// use, at most depth deep): range ops and the `l.fix.word` / `l.val.bits` re-tags of the lowering, every other input
// unknown. The scan's cheap view of a value the walk computes at least as precisely.
func xaAirOptKbNearAv(insts []any, i int64, v any, valtbl any, depth int64) any {
	j := func() any { if ((depth > 0) && alEq(xaAirVOpTag(v), alSym("var"))) { return xaAirOptKbNearDef(insts, i, xaAirVOpArg1(v), 3) }; return -1 }()
	d := func() any { if (j < 0) { return nil }; return alVecRef(insts, j) }()
	op0 := func() any { if (d == nil) { return "" }; return xaAirInstOp(d) }()
	op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
	if (!(alEq(xaAirVOpTag(v), alSym("var")))) {
		return xaAirOptKbOpnd(v, map[any]any{})
	} else if alEqual(op, "call.rt") {
		return xaAirOptKbXfer(op, xaAirInstArgs(d), map[any]any{}, map[any]any{}, map[any]any{}, valtbl)
	} else if ((d == nil) ||
		(!(alTruthy(xaAirOptKbRangeOpP(op)) || alEqual(op, "l.fix.word") || alEqual(op, "l.val.bits")))) {
		return nil
	} else {
		args := xaAirInstArgs(d)
		return xaAirOptKbXfer(
			op,
			args,
			xaAirOptKbNearArgs(insts, j, args, valtbl, alWrap((depth - 1)), map[any]any{}),
			map[any]any{},
			map[any]any{},
			valtbl,
		)
	}
}

// av-m holding the near abstract value (xa-air-opt-kb-near-av) at insts[j] of every SSA operand among args.
func xaAirOptKbNearArgs(insts []any, j int64, args any, valtbl any, depth int64, avM any) any {
	if (args == nil) {
		return avM
	} else if alEq(xaAirVOpTag(alHead(args)), alSym("var")) {
		av := xaAirOptKbNearAv(insts, j, alHead(args), valtbl, depth)
		return xaAirOptKbNearArgs(
			insts,
			j,
			alTail(args),
			valtbl,
			depth,
			func() any { if (av == nil) { return avM }; return alPut(avM, xaAirVOpArg1(alHead(args)), av) }(),
		)
	} else {
		return xaAirOptKbNearArgs(insts, j, alTail(args), valtbl, depth, avM)
	}
}

// True when operand v of insts[i] is a tag extraction `(l.and w (i m))` with 0 <= m <= 7 computed just before it:
// its test depends on w's tag bits, which the cheap scan never knows, so no abstract value is built for it.
func xaAirOptKbTagTestP(insts []any, i int64, v any) any {
	d := xaAirOptKbNearIns(insts, i, v)
	args := func() any { if (d == nil) { return nil }; return xaAirInstArgs(alTail(d)) }()
	b := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	return (pairp(d) &&
		alEqual(xaAirOptKbOpOf(alTail(d)), "l.and") &&
		alEq(xaAirVOpTag(b), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(b)) &&
		(!f64p(xaAirVOpArg1(b))) &&
		(xaAirVOpArg1(b) >= 0) &&
		(xaAirVOpArg1(b) <= 7))
}

// Single-step abstract value of SSA operand v from its global defining instruction in valtbl/blocks (used when the
// local near-def window misses a cross-block definition such as a masked slice index checked in a later block).
func xaAirOptKbDefAv(v any, valtbl any, blocks any) any {
	d := xaAirOptKbDefOf(v, valtbl, blocks)
	if (d == nil) {
		return nil
	} else {
		op := alHead(d)
		args := xaAirInstArgs(alTail(d))
		if (alEqual(op, "l.and") ||
			alEqual(op, "l.shr") ||
			alEqual(op, "l.sar") ||
			alEqual(op, "l.shl") ||
			alEqual(op, "l.mul") ||
			alEqual(op, "l.zext") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "call.rt")) {
			return xaAirOptKbXfer(op, args, map[any]any{}, map[any]any{}, map[any]any{}, valtbl)
		} else {
			return nil
		}
	}
}

// True for an integer comparison insts[i] against an immediate that the near abstract value of its other operand
// (a mask, shift, extension or arithmetic result computed just before it, or its cross-block defining instruction)
// already decides, so the walk will fold it.
func xaAirOptKbCmpDecidedP(opstr any, insts []any, i int64, valtbl any, blocks any) any {
	args := xaAirInstArgs(alVecRef(insts, i))
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				pairp(alTail(args)),
				func() any {
					return func() any {
						a := alHead(args)
						b := nth(1, args)
						immB := alEq(xaAirVOpTag(b), alSym("imm-i"))
						v := func() any {
							if alTruthy(immB) {
								return a
							} else if alEq(xaAirVOpTag(a), alSym("imm-i")) {
								return b
							} else {
								return nil
							}
						}()
						av0 := func() any { if ((v == nil) || alTruthy(xaAirOptKbTagTestP(insts, i, v))) { return nil }; return xaAirOptKbNearAv(insts, i, v, valtbl, 6) }()
						av := func() any { if ((!(av0 == nil)) || (v == nil)) { return av0 }; return xaAirOptKbDefAv(v, valtbl, blocks) }()
						k := func() any { if (av == nil) { return nil }; return xaAirOptKbOpnd(func() any { if alTruthy(immB) { return b }; return a }(), map[any]any{}) }()
						return ((!(av == nil)) &&
							(!(func() any { if alTruthy(immB) { return xaAirOptKbCmp(opstr, av, k) }; return xaAirOptKbCmp(opstr, k, av) }() == nil)))
					}()
				},
			)
		},
	)
}

// True for the integer comparison opcodes xa-air-opt-kb-cmp decides (c2 is the opcode's third character).
func xaAirOptKbCmpOpP(opstr any, c2 int64) any {
	return ((alLen(opstr) <= 5) &&
		(alAt(opstr, 0) == 108) &&
		((c2 == 108) || (c2 == 103) || (c2 == 101) || (c2 == 110) || (c2 == 117)) &&
		(alEqual(opstr, "l.lt") ||
			alEqual(opstr, "l.le") ||
			alEqual(opstr, "l.gt") ||
			alEqual(opstr, "l.ge") ||
			alEqual(opstr, "l.eq") ||
			alEqual(opstr, "l.ne") ||
			alEqual(opstr, "l.ult") ||
			alEqual(opstr, "l.ule") ||
			alEqual(opstr, "l.ugt") ||
			alEqual(opstr, "l.uge")))
}

// Scan of insts[i..n) accumulating flag bits: 1 for a reason to analyze (the length load of a constant string, so a
// bounds check may fold; a link fed by another link, so a chain may fold; or a comparison its operands' local values
// decide), 2 for an `h.case` or `h.catch.enter`, whose targets the RPO must follow.
func xaAirOptKbScanInsts(insts []any, i int64, n int64, valtbl any, blocks any, flags int64) int64 {
	if (i >= n) {
		return flags
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		c2 := func() any { if (alLen(opstr) >= 4) { return alAt(opstr, 2) }; return 0 }()
		if ((c2 == 99) &&
			(((alLen(opstr) == 6) && alEqual(opstr, "h.case")) || alEqual(opstr, "h.catch.enter"))) {
			return xaAirOptKbScanInsts(insts, alWrap((i + 1)), n, valtbl, blocks, (flags | 2))
		} else if (((flags & 1) == 0) &&
			(((c2 == 108) &&
					alEqual(opstr, "l.load") &&
					alTruthy(xaAirOptKbConstLenLoadP(xaAirInstArgs(ins), valtbl, blocks))) ||
				(((c2 == 97) || (c2 == 115)) &&
					alTruthy(xaAirOptKbLinkShapeP(opstr, xaAirInstArgs(ins))) &&
					alTruthy(xaAirOptKbChainP(insts, i, xaAirInstArgs(ins)))) ||
				alTruthy(xaAirOptR2KbMulTrigP(opstr, c2, ins, valtbl, blocks)) ||
				(alTruthy(xaAirOptKbCmpOpP(opstr, c2)) &&
					alTruthy(xaAirOptKbCmpDecidedP(opstr, insts, i, valtbl, blocks))))) {
			return xaAirOptKbScanInsts(insts, alWrap((i + 1)), n, valtbl, blocks, (flags | 1))
		} else {
			return xaAirOptKbScanInsts(insts, alWrap((i + 1)), n, valtbl, blocks, flags)
		}
	}
}

// xa-air-opt-kb-scan-insts over blocks[b..nb).
func xaAirOptKbScan(blocks []any, b int64, nb int64, valtbl any, flags int64) int64 {
	if (b >= nb) {
		return flags
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptKbScan(
			blocks,
			alWrap((b + 1)),
			nb,
			valtbl,
			xaAirOptKbScanInsts(insts, 0, alLen(insts), valtbl, blocks, flags),
		)
	}
}

// Counts uses and rewrites the live blocks of a walked function (wr = (av-m fold-m live-m cand)); returns the rebuilt
// function, or fn itself when nothing changes. When a branch folded, the blocks it orphaned are pruned at once
// (xa-air-opt-l-cfg-dce), so the result passes the AIR verifier with no catch handler left untargeted.
func xaAirOptKbApply(fn any, blocks any, blkidx any, valtbl any, rpo any, wr any) any {
	liveM := nth(2, wr)
	foldM := nth(1, wr)
	u0 := xaAirOptKbCount(rpo, blocks, liveM, foldM, map[any]any{})
	uses := xaAirOptKbSweep(reverse(rpo), blocks, liveM, foldM, u0)
	rw := xaAirOptKbRwBlks(
		rpo,
		blocks,
		liveM,
		[]any{alHead(wr), foldM, uses, blocks, valtbl},
		0,
		map[any]any{},
		nil,
	)
	if (alLen(alHead(rw)) == 0) {
		return fn
	} else if alTruthy(nth(2, rw)) {
		return xaAirOptLCfgDce(xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, alLen(blocks), alHead(rw), nil), blkidx))
	} else {
		return xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, alLen(blocks), alHead(rw), nil), blkidx)
	}
}

// AIR-L known-bits pass over one function (see the module header): folds the comparisons, constants and and/shift
// chains its analysis decides and returns the rebuilt function, or fn itself when nothing changes. Functions with
// neither a constant string nor a link chain are skipped, and the rewrite phase runs only when the walk saw a
// candidate.
func xaAirOptKbFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	valtbl := xaAirFnValtbl(fn)
	flags := func() any { if (nb == 0) { return 0 }; return xaAirOptKbScan(blocks, 0, nb, valtbl, 0) }()
	if ((flags & 1) == 0) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		rr := xaAirOptBlksRpoOpt(
			blocks,
			blkidx,
			alOr(((flags & 2) == 2), func() any { return xaAirOptHasHandlerP(blocks, 0, nb) }),
		)
		rpo := alHead(rr)
		rn := alTail(rr)
		backM := xaAirOptKbBack(rpo, blocks, rn, blkidx, map[any]any{})
		specM := func() any { if ((flags & 2) == 2) { return xaAirOptKbSpecScan(rpo, blocks, blkidx, map[any]any{}) }; return map[any]any{} }()
		wr := xaAirOptKbWalk(
			rpo,
			blocks,
			blkidx,
			rn,
			valtbl,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			specM,
			map[any]any{},
			backM,
			map[any]any{},
			nil,
		)
		if (nth(3, wr) == nil) {
			return fn
		} else {
			return xaAirOptKbApply(fn, blocks, blkidx, valtbl, rpo, wr)
		}
	}
}

// Self-test assertion: nil on pass, the check name on failure.
func xaAirOptKbStCheck(ok any, name any) any {
	if alTruthy(ok) {
		return nil
	} else {
		return name
	}
}

// Concrete AIR-L result of `op` ('and 'shl 'sar 'shr) with immediate k on word x, computed directly from the
// definitions (mod 2^64 product, floor quotients, bitwise AND) as the reference for the abstract transfers.
func xaAirOptKbStConc(op any, k any, x any) any {
	if alEq(op, alSym("and")) {
		return xaAirOptKbAnd(x, xaAirOptKbWrap(k))
	} else if alEq(op, alSym("shl")) {
		return xaAirOptKbWrap((x * xaAirOptKbPow2(alMod(k, 64))))
	} else if alEq(op, alSym("sar")) {
		return alDiv(x, xaAirOptKbPow2(alMod(k, 64)))
	} else {
		return alDiv(xaAirOptKbU64(x), xaAirOptKbPow2(alMod(k, 64)))
	}
}

// Abstract transfer of `op` with immediate k over abstract value f (a bitfield).
func xaAirOptKbStAbs(op any, k any, f any) any {
	if alEq(op, alSym("and")) {
		return xaAirOptKbAndC(f, xaAirOptKbWrap(k))
	} else if alEq(op, alSym("shl")) {
		return xaAirOptKbShlC(f, xaAirOptKbShcount(k))
	} else if alEq(op, alSym("sar")) {
		return xaAirOptKbSarC(f, xaAirOptKbShcount(k))
	} else {
		return xaAirOptKbShrC(f, xaAirOptKbShcount(k))
	}
}

// Folds a chain of (op . k) steps over the concrete word x and over its abstract value av; returns
// (concrete . abstract), the abstract side nil once it is unknown (nil, or self-sourced: the result is checked by
// mask and bounds only).
func xaAirOptKbStRun(steps any, x any, av any) any {
	if (steps == nil) {
		return alCons(x, av)
	} else {
		st := alHead(steps)
		cx := xaAirOptKbStConc(alHead(st), alTail(st), x)
		f := func() any {
			if (av == nil) {
				return nil
			} else if (alHead(av) == nil) {
				return xaAirOptKbBf("self", av)
			} else {
				return av
			}
		}()
		ax := func() any { if (f == nil) { return nil }; return xaAirOptKbStAbs(alHead(st), alTail(st), f) }()
		return xaAirOptKbStRun(
			alTail(steps),
			cx,
			func() any { if (pairp(ax) && alEqual(alHead(ax), "self")) { return alCons(nil, alTail(ax)) }; return ax }(),
		)
	}
}

// True when concrete word v is a member of abstract value av for source word x (named "x"): inside the bounds, no
// bit outside the mask, and equal to the canonical shift-and-mask of x for a source "x" (or to the constant).
func xaAirOptKbStMemberP(v any, av any, x any) any {
	lo := xaAirOptKbLo(av)
	hi := xaAirOptKbHi(av)
	src := xaAirOptKbSrc(av)
	s := xaAirOptKbS(av)
	m := xaAirOptKbM(av)
	return alAnd(
		((lo == nil) || (v >= lo)),
		func() any {
			return alAnd(
				((hi == nil) || (v <= hi)),
				func() any {
					return alAnd(
						xaAirOptKbSubP(v, m),
						func() any {
							return func() any {
								if alEq(src, alSym("k")) {
									return (v == m)
								} else if alEqual(src, "x") {
									return (v == xaAirOptKbAnd(
										func() any { if (s >= 0) { return xaAirOptKbSar(x, s) }; return xaAirOptKbShl(x, alWrap((0 - s))) }(),
										m,
									))
								} else {
									return true
								}
							}()
						},
					)
				},
			)
		},
	)
}

// Checks every chain over every word of xs against its abstract fold (see xa-air-opt-kb-st-xs); returns the
// accumulated failing check names.
func xaAirOptKbStChains(chains any, xs any, ranged any, acc any) any {
	if (chains == nil) {
		return acc
	} else {
		return xaAirOptKbStChains(alTail(chains), xs, ranged, xaAirOptKbStXs(alHead(chains), xs, ranged, acc))
	}
}

// Checks one chain over the words xs (when ranged, the start value also bounds x to [0, 4095]).
func xaAirOptKbStXs(chain any, xs any, ranged any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		x := alHead(xs)
		use := ((!alTruthy(ranged)) || ((x >= 0) && (x <= 4095)))
		av0 := func() any { if alTruthy(ranged) { return []any{"x", 0, 4095, 0, 4095} }; return []any{"x", 0, -1, nil, nil} }()
		r := func() any { if alTruthy(use) { return xaAirOptKbStRun(chain, x, av0) }; return nil }()
		ok := alOr(
			(!alTruthy(use)),
			func() any {
				return alOr((alTail(r) == nil), func() any { return xaAirOptKbStMemberP(alHead(r), alTail(r), x) })
			},
		)
		return xaAirOptKbStXs(
			chain,
			alTail(xs),
			ranged,
			func() any { if alTruthy(ok) { return acc }; return alCons(alCat("kb-transfer ", formatSexp(chain), " x=", alStr(x)), acc) }(),
		)
	}
}

// Chains of and/shift steps (constant masks and counts, counts reduced mod 64) used by the transfer self-test.
func xaAirOptKbStChainList() any {
	return []any{
		[]any{
			alCons(alSym("and"), 32760),
			alCons(alSym("sar"), 3),
			alCons(alSym("sar"), 6),
			alCons(alSym("shl"), 3),
			alCons(alSym("and"), 120),
			alCons(alSym("sar"), 3),
		},
		[]any{
			alCons(alSym("sar"), 3),
			alCons(alSym("sar"), 12),
			alCons(alSym("shl"), 3),
			alCons(alSym("and"), 504),
		},
		[]any{
			alCons(alSym("and"), 2040),
			alCons(alSym("shl"), 4),
			alCons(alSym("shl"), 1),
			alCons(alSym("sar"), 3),
		},
		[]any{alCons(alSym("shl"), 61), alCons(alSym("sar"), 61)},
		[]any{alCons(alSym("shl"), 60), alCons(alSym("sar"), 63)},
		[]any{alCons(alSym("shl"), 3), alCons(alSym("sar"), 3)},
		[]any{alCons(alSym("sar"), 3), alCons(alSym("shl"), 3)},
		[]any{alCons(alSym("and"), -8), alCons(alSym("sar"), 3), alCons(alSym("shl"), 64)},
		[]any{alCons(alSym("shr"), 1), alCons(alSym("sar"), 62)},
		[]any{alCons(alSym("sar"), 63), alCons(alSym("shr"), 60), alCons(alSym("and"), 15)},
		[]any{
			alCons(alSym("and"), -9223372036854775808),
			alCons(alSym("sar"), 59),
			alCons(alSym("shl"), 2),
		},
		[]any{alCons(alSym("shl"), 32), alCons(alSym("sar"), 32), alCons(alSym("and"), 4294967295)},
		[]any{
			alCons(alSym("shr"), 4),
			alCons(alSym("shl"), 8),
			alCons(alSym("sar"), 2),
			alCons(alSym("shr"), 1),
		},
		[]any{
			alCons(alSym("and"), 1152921504606846975),
			alCons(alSym("shl"), 3),
			alCons(alSym("sar"), 1),
		},
		[]any{alCons(alSym("sar"), 127), alCons(alSym("shl"), -1), alCons(alSym("shr"), 65)},
		[]any{alCons(alSym("and"), 255), alCons(alSym("shl"), 56), alCons(alSym("sar"), 56)},
		[]any{
			alCons(alSym("and"), 4095),
			alCons(alSym("shr"), 5),
			alCons(alSym("shl"), 58),
			alCons(alSym("sar"), 60),
		},
	}
}

// Words, including sign and fixnum boundaries, fed to every self-test chain.
func xaAirOptKbStWords() any {
	return []any{
		0,
		1,
		-1,
		7,
		8,
		-8,
		9,
		255,
		256,
		4095,
		4096,
		-4096,
		2147483647,
		-2147483648,
		576460752303423488,
		1152921504606846975,
		-1152921504606846976,
		4611686018427387904,
		-9223372036854775808,
		9223372036854775807,
		81985529216486895,
		-81985529216486895,
		3000,
		1234,
	}
}

// AIR-L fixtures: a masked read of a 16-byte constant table (folds), the same read able to reach the length
// (stays), a tagged `(fxshr (fxand x 4095) 6)` chain (two instructions), and a raw `(x << 61) >>a 61` sign
// extension (no exact form, left unchanged).
func xaAirOptKbStSrc() any {
	return alCat("(air-module kb_st (data kbs string \"0123456789abcdef\")\n", "  (func kb_bce ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 120)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", xaAirOptKbStSrc2())
}

// Second half of the fixture module: the reachable-length read, the tagged chain and the raw sign extension.
func xaAirOptKbStSrc2() any {
	return alCat("  (func kb_edge ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (s val) (h.const (data kbs)) (facts (kind string)) (attr slen 16))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (m i64) (l.and w (i 128)))\n", "      (= (mv val) (l.fix.word m) (attr tag0 t))\n", "      (= (i i64) (l.sar m (i 3)))\n", "      (= (n i64) (l.load (type i64) s (i 6)))\n", "      (= (c b1) (l.ult i n))\n", "      (br c ok slow))\n", "    (block ok ()\n", "      (= (b i8) (l.loadx (type i8) s i (i 1) (i 14)))\n", "      (= (z i64) (l.zext (type i64) b))\n", "      (= (t3 i64) (l.shl z (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (jump done r))\n", "    (block slow ()\n", "      (attrs cold)\n", "      (= (q val) (call.rt (sym rt_b_char_code_at) s mv))\n", "      (jump done q))\n", "    (block done ((v val))\n", "      (ret v)))\n", "  (func kb_chain ((x val (fix))) -> (val)\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 32760)))\n", "      (= (u i64) (l.sar a (i 3)))\n", "      (= (s6 i64) (l.sar u (i 6)))\n", "      (= (t3 i64) (l.shl s6 (i 3)))\n", "      (= (r val) (l.fix.word t3) (attr tag0 t))\n", "      (ret r)))\n", "  (func kb_sext ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (h i64) (l.shl x (i 61)))\n", "      (= (g i64) (l.sar h (i 61)))\n", "      (= (k i64) (l.and g (i 255)))\n", "      (ret k)))\n", xaAirOptKbStSrc3())
}

// Review fixtures: joins of different masks of one source (a select and a block parameter), a block whose only live
// entry is a back edge, an `h.case` target ahead of its `h.case`, a folded branch whose dead arm still reaches a
// join, and a right shift feeding an untagged `l.fix.word`.
func xaAirOptKbStSrc3() any {
	return alCat("  (func kb_sel ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (= (a i64) (l.and x (i 15)))\n", "      (= (b i64) (l.and x (i 240)))\n", "      (= (p i64) (l.select cond a b))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_join ((x i64) (cond b1)) -> (i64)\n", "    (block entry ((x i64) (cond b1))\n", "      (br cond lt rt))\n", "    (block lt ()\n", "      (= (a i64) (l.and x (i 15)))\n", "      (jump jn a))\n", "    (block rt ()\n", "      (= (b i64) (l.and x (i 240)))\n", "      (jump jn b))\n", "    (block jn ((p i64))\n", "      (= (s1 i64) (l.sar p (i 2)))\n", "      (= (s2 i64) (l.sar s1 (i 2)))\n", "      (= (r i64) (l.and s2 (i 15)))\n", "      (ret r)))\n", "  (func kb_irr ((x i64) (flag b1) (flag2 b1)) -> (i64)\n", "    (attrs (effects div))\n", "    (block entry ((x i64) (flag b1) (flag2 b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c (bb1 (i 0)) bb2))\n", "    (block bb1 ((v i64))\n", "      (br flag2 bb2 (join v)))\n", "    (block bb2 ()\n", "      (br flag (join (i 0)) (bb1 (i 999))))\n", "    (block join ((p i64))\n", "      (= (is0 b1) (l.eq p (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (ret res)))\n", xaAirOptKbStSrc4())
}

// Remaining review fixtures, then the 105-link chain whose mask leaves the fixnum range and the module end.
func xaAirOptKbStSrc4() any {
	return alCat("  (func kb_hcase ((x i64) (y val) (flag b1)) -> (i64)\n", "    (attrs (effects trap div))\n", "    (block entry ((x i64) (y val) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br c dead_b (arm_blk (i 0))))\n", "    (block dead_b ()\n", "      (ret (i 0)))\n", "    (block arm_blk ((v i64))\n", "      (= (is0 b1) (l.eq v (i 0)))\n", "      (= (res i64) (l.select is0 (i 111) (i 222)))\n", "      (br flag case_blk (done res)))\n", "    (block case_blk ()\n", "      (= (rc val) (h.case y ((1 (arm_blk (i 999)))) (default (arm_blk (i 888)))))\n", "      (ret (i 777)))\n", "    (block done ((rv i64))\n", "      (ret rv)))\n", "  (func kb_dom ((x i64) (flag b1)) -> (i64)\n", "    (block entry ((x i64) (flag b1))\n", "      (= (m i64) (l.and x (i 15)))\n", "      (= (c b1) (l.gt m (i 15)))\n", "      (br flag s1 s2))\n", "    (block s1 ()\n", "      (= (u1 i64) (l.add x (i 3)))\n", "      (jump mid u1))\n", "    (block s2 ()\n", "      (= (u2 i64) (l.add x (i 5)))\n", "      (jump mid u2))\n", "    (block mid ((u i64))\n", "      (br c dead_arm live_arm))\n", "    (block dead_arm ()\n", "      (jump join u))\n", "    (block live_arm ()\n", "      (= (loc i64) (l.add u (i 1)))\n", "      (= (a i64) (l.and loc (i 255)))\n", "      (jump join a))\n", "    (block join ((p i64))\n", "      (= (q1 i64) (l.sar p (i 1)))\n", "      (= (q2 i64) (l.sar q1 (i 1)))\n", "      (= (r i64) (l.shl q2 (i 1)))\n", "      (ret r)))\n", "  (func kb_fixw ((x i64)) -> (val)\n", "    (block entry ((x i64))\n", "      (= (s1 i64) (l.shl x (i 6)))\n", "      (= (s2 i64) (l.sar s1 (i 3)))\n", "      (= (v val) (l.fix.word s2))\n", "      (ret v)))\n", "  (func kb_long ((x i64)) -> (i64)\n", "    (block entry ((x i64))\n", "      (= (a0 i64) (l.and x (i -9223372036854775808)))\n", xaAirOptKbStLongLinks(1, 105, ""), "      (ret a104)))\n", ")\n")
}

// Text of the chain links a<i>..a<n-1>, each masking its predecessor by -2^63, appended to acc.
func xaAirOptKbStLongLinks(i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptKbStLongLinks(
			alWrap((i + 1)),
			n,
			alCat(acc, "      (= (a", alStr(i), " i64) (l.and a", alStr(alWrap((i - 1))), " (i -9223372036854775808)))\n"),
		)
	}
}

// Number of instructions with opcode op in a function's blocks b..nb-1.
func xaAirOptKbStCountOp(blocks any, b int64, nb int64, op any, acc int64) int64 {
	if (b >= nb) {
		return acc
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaAirOptKbStCountOp(
			blocks,
			alWrap((b + 1)),
			nb,
			op,
			alWrap((acc + xaAirOptKbStCountInsts(insts, 0, alLen(insts), op, 0))),
		)
	}
}

// Number of instructions with opcode op in insts[i..n).
func xaAirOptKbStCountInsts(insts []any, i int64, n int64, op any, acc int64) int64 {
	if (i >= n) {
		return acc
	} else {
		return xaAirOptKbStCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			op,
			func() any { if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), op) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Number of `op` instructions in function fname of module m (-1 when it is missing).
func xaAirOptKbStOps(m any, fname any, op any) int64 {
	fn := xaAirOptLicmStFindFn(m, fname)
	if (fn == nil) {
		return -1
	} else {
		bs := xaAirFnBlocks(fn)
		return xaAirOptKbStCountOp(bs, 0, alLen(bs), op, 0)
	}
}

// Module m with xa-air-opt-kb-fn applied to every function, as the first AIR-L pass leaves it.
func xaAirOptKbStKbMod(m any) any {
	return xaAirMkMod(
		xaAirModName(m),
		xaAirModData(m),
		xaAirOptKbStKbFns(xaAirModFuncs(m), nil),
		xaAirModAttrs(m),
	)
}

// xa-air-opt-kb-fn over a function list.
func xaAirOptKbStKbFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptKbStKbFns(alTail(fns), alCons(xaAirOptKbFn(alHead(fns)), acc))
	}
}

// Defining instruction of SSA value dn in function fname of module m, or nil.
func xaAirOptKbStDef(m any, fname any, dn any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	if (fn == nil) {
		return nil
	} else {
		return xaAirOptLKgfDef(dn, xaAirFnValtbl(fn), xaAirFnBlocks(fn))
	}
}

// True when the instruction defining dn in function fname reads only immediates (a comparison folded to a constant).
func xaAirOptKbStFoldedP(m any, fname any, dn any) any {
	ins := xaAirOptKbStDef(m, fname, dn)
	args := func() any { if (ins == nil) { return nil }; return xaAirInstArgs(ins) }()
	return (pairp(args) &&
		pairp(alTail(args)) &&
		(!(alEq(xaAirVOpTag(alHead(args)), alSym("var")))) &&
		(!(alEq(xaAirVOpTag(nth(1, args)), alSym("var")))))
}

// True when an instruction of the block named bname in function fname reads SSA value vname.
func xaAirOptKbStBlkReadsP(m any, fname any, bname any, vname any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	return alAnd(
		(!(fn == nil)),
		func() any {
			return xaAirOptKbStBlksReadP(xaAirFnBlocks(fn), 0, bname, vname)
		},
	)
}

// xa-air-opt-kb-st-blk-reads-p over blocks[b..].
func xaAirOptKbStBlksReadP(blocks []any, b int64, bname any, vname any) any {
	if (b >= alLen(blocks)) {
		return nil
	} else if alEqual(xaAirBlkName(alVecRef(blocks, b)), bname) {
		return xaAirOptKbStInstsReadP(xaAirBlkInsts(alVecRef(blocks, b)), 0, vname)
	} else {
		return xaAirOptKbStBlksReadP(blocks, alWrap((b + 1)), bname, vname)
	}
}

// True when some instruction of insts[i..] has the operand `(var vname)`.
func xaAirOptKbStInstsReadP(insts []any, i int64, vname any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if alTruthy(xaAirOptKbStHasVarP(xaAirInstArgs(alVecRef(insts, i)), vname)) {
		return true
	} else {
		return xaAirOptKbStInstsReadP(insts, alWrap((i + 1)), vname)
	}
}

// True when the operand list args holds `(var vname)`.
func xaAirOptKbStHasVarP(args any, vname any) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vname)) {
		return true
	} else {
		return xaAirOptKbStHasVarP(alTail(args), vname)
	}
}

// Checks from the soundness review on the fixture module m0, its kb-only rewrite mk and its full AIR-L
// optimization m: joins of different masks keep their select or branch, back-edge and `h.case` targets are not
// folded, the kb-only module verifies (SSA dominance, no orphaned handler), no `tag0` is invented, an out-of-range
// mask is never emitted, and tagged plans keep an R1 fixnum witness.
func xaAirOptKbStReviewChecks(m0 any, mk any, m any) any {
	long0 := xaAirOptLicmStFindFn(m0, "kb_long")
	fw := xaAirOptKbStDef(mk, "kb_fixw", "v")
	am := alPut(map[any]any{}, "w", []any{nil, 0, -8, nil, nil})
	am6 := alPut(map[any]any{}, "w", []any{nil, 0, -512, nil, nil})
	return []any{
		xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(mk)) == nil)), "kb-verify-after-kb"),
		xaAirOptKbStCheck((xaAirOptKbStOps(m, "kb_sel", "l.select") >= 1), "kb-select-join-kept"),
		xaAirOptKbStCheck(
			(!(alTruthy(xaAirOptKbStBlkReadsP(mk, "kb_join", "jn", "x")))),
			"kb-param-join-kept",
		),
		xaAirOptKbStCheck(
			(!(alTruthy(xaAirOptKbStFoldedP(mk, "kb_irr", "is0")))),
			"kb-back-edge-target-live",
		),
		xaAirOptKbStCheck(
			(!(alTruthy(xaAirOptKbStFoldedP(mk, "kb_hcase", "is0")))),
			"kb-hcase-target-prescan",
		),
		xaAirOptKbStCheck(
			((!(fw == nil)) && (!(alTruthy(xaAirOptTagsHasP(xaAirInstAttrs(fw), "tag0"))))),
			"kb-no-invented-tag0",
		),
		xaAirOptKbStCheck(
			((!(long0 == nil)) && alEq(xaAirOptKbFn(long0), long0)),
			"kb-no-nonfixnum-mask",
		),
		xaAirOptKbStCheck(
			alEq(nth(1, xaAirOptKbPlan([]any{"w", 3, -64, nil, nil}, am6, nil)), alSym("sar-and")),
			"kb-tagged-sar-keeps-mask",
		),
		xaAirOptKbStCheck(
			alEq(nth(1, xaAirOptKbPlan([]any{"w", -2, -32, nil, nil}, am, nil)), alSym("shl-and")),
			"kb-tagged-short-shl-keeps-mask",
		),
		xaAirOptKbStCheck(
			alEq(nth(1, xaAirOptKbPlan([]any{"w", 0, -8, nil, nil}, am, nil)), alSym("and")),
			"kb-tagged-copy-needs-val-bits",
		),
		xaAirOptKbStCheck(
			alEq(nth(1, xaAirOptKbPlan([]any{"w", 0, -8, nil, nil}, am, true)), alSym("copy")),
			"kb-tagged-copy-of-val-bits",
		),
		xaAirOptKbStCheck(
			alEq(nth(1, xaAirOptKbPlan([]any{"w", -3, -64, nil, nil}, am, nil)), alSym("shl")),
			"kb-tagged-shl3-witness",
		),
		xaAirOptKbStCheck(
			(xaAirOptKbPlan([]any{"w", 1, -9223372036854775808, nil, nil}, am, nil) == nil),
			"kb-plan-rejects-nonfixnum",
		),
	}
}

// Known-bits self-test: abstract transfers agree with concrete words on every chain, the fixture module optimizes
// to the expected shapes, and both the fixture and the optimized module pass the AIR verifier; also runs the f64 and
// non-imm32 constant CSE self-tests. Returns the failing check names.
func xaAirOptKbSelftest() any {
	return append(xaAirOptKbSelftestCore(), append(xaAirOptKbF64Selftest(), xaAirOptCi64Selftest()))
}

// Known-bits fixture checks of xa-air-opt-kb-selftest (transfer agreement, fixture rewrites, review checks).
func xaAirOptKbSelftestCore() any {
	tr := xaAirOptKbStChains(
		xaAirOptKbStChainList(),
		xaAirOptKbStWords(),
		nil,
		xaAirOptKbStChains(xaAirOptKbStChainList(), xaAirOptKbStWords(), true, nil),
	)
	pr := xaAirParseStr(xaAirOptKbStSrc())
	if alTruthy(xaAirErrP(pr)) {
		return alCons("kb-parse", tr)
	} else {
		m0 := alTail(pr)
		or1 := xaAirOptLMod(m0)
		m := func() any { if alTruthy(xaAirErrP(or1)) { return nil }; return alTail(or1) }()
		mk := xaAirOptKbStKbMod(m0)
		sext0 := xaAirOptLicmStFindFn(m0, "kb_sext")
		if (m == nil) {
			return alCons("kb-opt", tr)
		} else {
			return xaAirOptLicmStFails(
				append(
					tr,
					[]any{
						xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(m0)) == nil)), "kb-fixture-verify"),
						xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(m)) == nil)), "kb-out-verify"),
						xaAirOptKbStCheck((xaAirOptKbStOps(m, "kb_bce", "l.ult") == 0), "kb-bce-folds"),
						xaAirOptKbStCheck((xaAirOptKbStOps(m, "kb_bce", "call.rt") == 0), "kb-bce-cold-gone"),
						xaAirOptKbStCheck((xaAirOptKbStOps(m, "kb_edge", "l.ult") == 1), "kb-edge-check-stays"),
						xaAirOptKbStCheck((xaAirOptKbStOps(m, "kb_edge", "call.rt") == 1), "kb-edge-cold-stays"),
						xaAirOptKbStCheck(
							((xaAirOptKbStOps(m, "kb_chain", "l.sar") == 1) &&
								(xaAirOptKbStOps(m, "kb_chain", "l.and") == 1) &&
								(xaAirOptKbStOps(m, "kb_chain", "l.shl") == 0)),
							"kb-chain-two-ops",
						),
						xaAirOptKbStCheck(((!(sext0 == nil)) && alEq(xaAirOptKbFn(sext0), sext0)), "kb-sext-unchanged"),
					},
					xaAirOptKbStReviewChecks(m0, mk, m),
				),
				nil,
			)
		}
	}
}

// Bitwise XOR of two signed 64-bit integers using BigInt-safe 64-bit two's-complement wrap.
func xaAirOptLXor64(a any, b any) any {
	if (alTruthy(xaAirLFixnumFits(a)) && alTruthy(xaAirLFixnumFits(b))) {
		return (a ^ b)
	} else {
		return xaAirOptKbWrap((xaAirOptKbOr(a, b) - xaAirOptKbAnd(a, b)))
	}
}

// Evaluates 64-bit bitwise/shift constant folds for operands outside 61-bit fixnums (or shifts > 60).
func xaAirOptLEvalBin64(opstr any, a any, b any) any {
	if (!(alTruthy(xaAirOptKbWordP(a)) && alTruthy(xaAirOptKbWordP(b)))) {
		return nil
	} else if alEqual(opstr, "l.and") {
		return alCons(true, xaAirOptKbAnd(a, b))
	} else if alEqual(opstr, "l.or") {
		return alCons(true, xaAirOptKbOr(a, b))
	} else if alEqual(opstr, "l.xor") {
		return alCons(true, xaAirOptLXor64(a, b))
	} else if alEqual(opstr, "l.shl") {
		return alCons(true, xaAirOptKbShl(a, xaAirOptKbShcount(b)))
	} else if alEqual(opstr, "l.shr") {
		return alCons(true, xaAirOptKbShr(a, xaAirOptKbShcount(b)))
	} else if alEqual(opstr, "l.sar") {
		return alCons(true, xaAirOptKbSar(a, xaAirOptKbShcount(b)))
	} else {
		return xaAirOptR2EvalBin64Arith(opstr, a, b)
	}
}

// Records extra defining shapes (`not`, `shl1`, `shr`, `sar`, `or`, `or-imm`, `and-imm`, `xor-imm`) into `def-m`.
func xaAirOptLSrRecordBitDef(defM any, d0 any, opstr any, a0 any, a1 any, ca any, cb any, valtbl any) any {
	if (alEqual(opstr, "l.shl") &&
		(!(ca == nil)) &&
		(alTail(ca) == 1) &&
		alEq(xaAirVOpTag(a1), alSym("var"))) {
		return alPut(defM, d0, []any{alSym("shl1"), a1})
	} else if ((alEqual(opstr, "l.shl") || alEqual(opstr, "l.shr") || alEqual(opstr, "l.sar")) &&
		(!(cb == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(cb))) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64")) {
		return alPut(defM, d0, []any{
			func() any {
				if alEqual(opstr, "l.shl") {
					return alSym("shl")
				} else if alEqual(opstr, "l.shr") {
					return alSym("shr")
				} else {
					return alSym("sar")
				}
			}(),
			a0,
			xaAirOptKbShcount(alTail(cb)),
		})
	} else if (alEqual(opstr, "l.xor") &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		(!(cb == nil)) &&
		(alTail(cb) == -1)) {
		return alPut(defM, d0, []any{alSym("not"), a0})
	} else if (alEqual(opstr, "l.xor") &&
		alEq(xaAirVOpTag(a1), alSym("var")) &&
		(!(ca == nil)) &&
		(alTail(ca) == -1)) {
		return alPut(defM, d0, []any{alSym("not"), a1})
	} else if ((alEqual(opstr, "l.or") || alEqual(opstr, "l.and") || alEqual(opstr, "l.xor")) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		(!(cb == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(cb))) &&
		alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64")) {
		return alPut(defM, d0, []any{
			func() any {
				if alEqual(opstr, "l.or") {
					return alSym("or-imm")
				} else if alEqual(opstr, "l.and") {
					return alSym("and-imm")
				} else {
					return alSym("xor-imm")
				}
			}(),
			a0,
			alTail(cb),
		})
	} else if ((alEqual(opstr, "l.or") || alEqual(opstr, "l.and") || alEqual(opstr, "l.xor")) &&
		alEq(xaAirVOpTag(a1), alSym("var")) &&
		(!(ca == nil)) &&
		alTruthy(xaAirOptKbWordP(alTail(ca))) &&
		alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64")) {
		return alPut(defM, d0, []any{
			func() any {
				if alEqual(opstr, "l.or") {
					return alSym("or-imm")
				} else if alEqual(opstr, "l.and") {
					return alSym("and-imm")
				} else {
					return alSym("xor-imm")
				}
			}(),
			a1,
			alTail(ca),
		})
	} else if (alEqual(opstr, "l.or") &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		alEq(xaAirVOpTag(a1), alSym("var")) &&
		alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64") &&
		alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64")) {
		return alPut(defM, d0, []any{alSym("or"), a0, a1})
	} else {
		return xaAirOptR2RecMulDef(defM, d0, opstr, a0, a1, ca, cb, valtbl)
	}
}

// Matches associative constant folds for `l.or`/`l.and`/`l.xor`, chained constant shifts, and `(a | b) & mask`
// where `b` has no bits in `mask`. Returns `(kind opnd val)` with kind in `'const`, `'copy`, or `'bin`, else nil.
func xaAirOptLMatchBitReassoc(opstr any, a0 any, a1 any, ca any, cb any, defM any, tag0M any) any {
	varFirst := alAnd(
		alEq(xaAirVOpTag(a0), alSym("var")),
		func() any {
			return alAnd((!(cb == nil)), func() any { return xaAirOptKbWordP(alTail(cb)) })
		},
	)
	varSecond := alAnd(
		(!alTruthy(varFirst)),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(a1), alSym("var")),
				func() any {
					return alAnd((!(ca == nil)), func() any { return xaAirOptKbWordP(alTail(ca)) })
				},
			)
		},
	)
	vop := func() any {
		if alTruthy(varFirst) {
			return a0
		} else if alTruthy(varSecond) {
			return a1
		} else {
			return nil
		}
	}()
	k2 := func() any {
		if alTruthy(varFirst) {
			return alTail(cb)
		} else if alTruthy(varSecond) {
			return alTail(ca)
		} else {
			return nil
		}
	}()
	dv := func() any { if (vop == nil) { return nil }; return alGet(defM, xaAirVOpArg1(vop)) }()
	if (dv == nil) {
		return nil
	} else if (alEqual(opstr, "l.or") && alEq(alHead(dv), alSym("or-imm"))) {
		c := xaAirOptKbOr(nth(2, dv), k2)
		if (c == -1) {
			return []any{alSym("const"), nil, -1}
		} else if (c == 0) {
			return []any{alSym("copy"), nth(1, dv), 0}
		} else {
			return []any{alSym("bin"), nth(1, dv), c}
		}
	} else if (alEqual(opstr, "l.and") && alEq(alHead(dv), alSym("and-imm"))) {
		c := xaAirOptKbAnd(nth(2, dv), k2)
		if (c == 0) {
			return []any{alSym("const"), nil, 0}
		} else if (c == -1) {
			return []any{alSym("copy"), nth(1, dv), 0}
		} else {
			return []any{alSym("bin"), nth(1, dv), c}
		}
	} else if (alEqual(opstr, "l.xor") && alEq(alHead(dv), alSym("xor-imm"))) {
		c := xaAirOptLXor64(nth(2, dv), k2)
		if (c == 0) {
			return []any{alSym("copy"), nth(1, dv), 0}
		} else {
			return []any{alSym("bin"), nth(1, dv), c}
		}
	} else if (alEqual(opstr, "l.and") &&
		alEq(alHead(dv), alSym("or-imm")) &&
		(xaAirOptKbAnd(nth(2, dv), k2) == 0)) {
		return []any{alSym("bin"), nth(1, dv), k2}
	} else if (alEqual(opstr, "l.and") && alEq(alHead(dv), alSym("or")) && (k2 >= 0) && (k2 <= 7)) {
		if alTruthy(xaAirOptLOpTag0P(nth(2, dv), tag0M)) {
			return []any{alSym("bin"), nth(1, dv), k2}
		} else if alTruthy(xaAirOptLOpTag0P(nth(1, dv), tag0M)) {
			return []any{alSym("bin"), nth(2, dv), k2}
		} else {
			return nil
		}
	} else if (alTruthy(varFirst) && alEqual(opstr, "l.shr") && alEq(alHead(dv), alSym("shr"))) {
		s := alWrap((nth(2, dv) + xaAirOptKbShcount(k2)))
		if (s >= 64) {
			return []any{alSym("const"), nil, 0}
		} else {
			return []any{alSym("bin"), nth(1, dv), s}
		}
	} else if (alTruthy(varFirst) && alEqual(opstr, "l.shl") && alEq(alHead(dv), alSym("shl"))) {
		s := alWrap((nth(2, dv) + xaAirOptKbShcount(k2)))
		if (s >= 64) {
			return []any{alSym("const"), nil, 0}
		} else {
			return []any{alSym("bin"), nth(1, dv), s}
		}
	} else if (alTruthy(varFirst) && alEqual(opstr, "l.sar") && alEq(alHead(dv), alSym("sar"))) {
		s := alWrap((nth(2, dv) + xaAirOptKbShcount(k2)))
		return []any{alSym("bin"), nth(1, dv), func() any { if (s >= 64) { return 63 }; return s }()}
	} else {
		return nil
	}
}

// Checks whether `s-op` computes `(l.shl 1 (l.ctz (l.not w-name)))` in `def-m`.
// local
func xaAirOptLCtzSet0P(sOp any, wName any, defM any) any {
	if (!(alEq(xaAirVOpTag(sOp), alSym("var")))) {
		return nil
	} else {
		ds := alGet(defM, xaAirVOpArg1(sOp))
		if (pairp(ds) && alEq(alHead(ds), alSym("shl1")) && alEq(xaAirVOpTag(nth(1, ds)), alSym("var"))) {
			dc := alGet(defM, xaAirVOpArg1(nth(1, ds)))
			if (pairp(dc) && alEq(alHead(dc), alSym("ctz")) && alEq(xaAirVOpTag(nth(1, dc)), alSym("var"))) {
				dn := alGet(defM, xaAirVOpArg1(nth(1, dc)))
				return (pairp(dn) &&
					alEq(alHead(dn), alSym("not")) &&
					alEq(xaAirVOpTag(nth(1, dn)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, dn)), wName))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Checks whether `m-op` computes `(l.not (l.shl 1 (l.ctz w-name)))` in `def-m`.
// local
func xaAirOptLCtzClr1P(mOp any, wName any, defM any) any {
	if (!(alEq(xaAirVOpTag(mOp), alSym("var")))) {
		return nil
	} else {
		dm := alGet(defM, xaAirVOpArg1(mOp))
		if (pairp(dm) && alEq(alHead(dm), alSym("not")) && alEq(xaAirVOpTag(nth(1, dm)), alSym("var"))) {
			ds := alGet(defM, xaAirVOpArg1(nth(1, dm)))
			if (pairp(ds) && alEq(alHead(ds), alSym("shl1")) && alEq(xaAirVOpTag(nth(1, ds)), alSym("var"))) {
				dc := alGet(defM, xaAirVOpArg1(nth(1, ds)))
				return (pairp(dc) &&
					alEq(alHead(dc), alSym("ctz")) &&
					alEq(xaAirVOpTag(nth(1, dc)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, dc)), wName))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Matches exact 64-bit bit-twiddling identities:
//   `w | (1 << ctz(~w))` -> `('set-low0 . w)` (`w | (w + 1)`),
//   `w & ~(1 << ctz(w))` -> `('clr-low1 . w)` (`w & (w - 1)`).
func xaAirOptLMatchCtzBit(opstr any, a0 any, a1 any, defM any, valtbl any) any {
	if (!(alEq(xaAirVOpTag(a0), alSym("var")) && alEq(xaAirVOpTag(a1), alSym("var")))) {
		return nil
	} else {
		v0 := xaAirVOpArg1(a0)
		v1 := xaAirVOpArg1(a1)
		if alEqual(opstr, "l.or") {
			if (alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64") && alTruthy(xaAirOptLCtzSet0P(a1, v0, defM))) {
				return alCons(alSym("set-low0"), a0)
			} else if (alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64") && alTruthy(xaAirOptLCtzSet0P(a0, v1, defM))) {
				return alCons(alSym("set-low0"), a1)
			} else {
				return nil
			}
		} else if alEqual(opstr, "l.and") {
			if (alEqual(alStr(xaAirVOpType(a0, valtbl)), "i64") && alTruthy(xaAirOptLCtzClr1P(a1, v0, defM))) {
				return alCons(alSym("clr-low1"), a0)
			} else if (alEqual(alStr(xaAirVOpType(a1, valtbl)), "i64") && alTruthy(xaAirOptLCtzClr1P(a0, v1, defM))) {
				return alCons(alSym("clr-low1"), a1)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// True when `op` is a pure `i64` arithmetic/bitwise/compare op whose non-imm32 `imm-i` operands can be CSE'd.
// local
func xaAirOptCi64OpP(op any) any {
	return alOr(
		alEqual(op, "l.and"),
		func() any {
			return alOr(
				alEqual(op, "l.or"),
				func() any {
					return alOr(
						alEqual(op, "l.xor"),
						func() any {
							return alOr(
								alEqual(op, "l.add"),
								func() any {
									return alOr(
										alEqual(op, "l.sub"),
										func() any {
											return alOr(alEqual(op, "l.mul"), func() any { return xaAirOptLCmpOpP(op) })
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

// True when `opnd` is a signed 64-bit `imm-i` outside signed 32-bit range (requiring `movabs`/`mov r32` load).
// local
func xaAirOptCi64BigImmP(opnd any) any {
	return alAnd(
		alEq(xaAirVOpTag(opnd), alSym("imm-i")),
		func() any {
			return func() any {
				k := xaAirVOpArg1(opnd)
				return alAnd(xaAirOptKbWordP(k), func() any { return ((k < -2147483648) || (k > 2147483647)) })
			}()
		},
	)
}

// xa-air-opt-ci64-big-imm-p except the free `l.and` mask 0xffffffff (x86-64 `mov r32, r32`): sharing adds spills.
// local
func xaAirOptCi64ImmP(opnd any, op any) any {
	return alAnd(
		xaAirOptCi64BigImmP(opnd),
		func() any {
			return (!(alEqual(op, "l.and") && (xaAirVOpArg1(opnd) == 4294967295)))
		},
	)
}

// True when instruction `ins` is an eligible `i64` binop/cmp (excluding constant-form `l.add imm 0`).
// local
func xaAirOptCi64InstOkP(ins any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	dsts := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	return alAnd(
		pairp(dsts),
		func() any {
			return alAnd(
				(alTail(dsts) == nil),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								pairp(alTail(args)),
								func() any {
									return alAnd(
										(alTail(alTail(args)) == nil),
										func() any {
											return alAnd(
												xaAirOptCi64OpP(op),
												func() any {
													return alAnd(
														(!(alEqual(op, "l.add") && alEqual(nth(1, args), []any{alSym("imm-i"), 0}))),
														func() any {
															return alOr(
																alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64"),
																func() any {
																	return alAnd(
																		alEqual(alStr(xaAirVDstType(alHead(dsts))), "b1"),
																		func() any {
																			return alAnd(
																				xaAirOptLDpI64OpP(alHead(args), valtbl),
																				func() any {
																					return xaAirOptLDpI64OpP(nth(1, args), valtbl)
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

// Counts non-imm32 `imm-i` occurrences across eligible instructions of a block into `(cnt-m . ord-rev)`.
// local
func xaAirOptCi64Count(insts []any, i int64, n int64, valtbl any, cntM any, ordRev any) any {
	if (i >= n) {
		return alCons(cntM, reverse(ordRev))
	} else {
		ins := alVecRef(insts, i)
		if (!(alTruthy(xaAirOptCi64InstOkP(ins, valtbl)))) {
			return xaAirOptCi64Count(insts, alWrap((i + 1)), n, valtbl, cntM, ordRev)
		} else {
			args := xaAirInstArgs(ins)
			a0 := alHead(args)
			a1 := nth(1, args)
			r1 := func() any {
				if alTruthy(xaAirOptCi64ImmP(a0, alStr(xaAirInstOp(ins)))) {
					k := xaAirVOpArg1(a0)
					c := alGet(cntM, k)
					return alCons(alPut(cntM, k, alWrap((func() any { if (c == nil) { return 0 }; return c }() + 1))), func() any { if (c == nil) { return alCons(k, ordRev) }; return ordRev }())
				} else {
					return alCons(cntM, ordRev)
				}
			}()
			r2 := func() any {
				if alTruthy(xaAirOptCi64ImmP(a1, alStr(xaAirInstOp(ins)))) {
					k := xaAirVOpArg1(a1)
					c := alGet(alHead(r1), k)
					return alCons(alPut(alHead(r1), k, alWrap((func() any { if (c == nil) { return 0 }; return c }() + 1))), func() any { if (c == nil) { return alCons(k, alTail(r1)) }; return alTail(r1) }())
				} else {
					return r1
				}
			}()
			return xaAirOptCi64Count(insts, alWrap((i + 1)), n, valtbl, alHead(r2), alTail(r2))
		}
	}
}

// Selects up to `lim` non-imm32 constants occurring >= 2 times in a block, mapping `k -> fresh-var`.
// local
func xaAirOptCi64Pick(ks any, cntM any, valtbl any, id any, lim int64, km any) any {
	if ((ks == nil) || (lim <= 0)) {
		return alCons(km, id)
	} else {
		k := alHead(ks)
		c := alGet(cntM, k)
		if ((!(c == nil)) && (c >= 2)) {
			fr := xaAirOptFreshVar("_c64_", id, valtbl)
			return xaAirOptCi64Pick(
				alTail(ks),
				cntM,
				valtbl,
				alTail(fr),
				alWrap((lim - 1)),
				alPut(km, k, alHead(fr)),
			)
		} else {
			return xaAirOptCi64Pick(alTail(ks), cntM, valtbl, id, lim, km)
		}
	}
}

// Rewrites the instructions `insts[i..n)` onto `acc` (reversed), materializing each chosen constant right before its
// first use.
// local
func xaAirOptCi64RwInsts(insts []any, i int64, n int64, valtbl any, km any, emitted any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		if (!(alTruthy(xaAirOptCi64InstOkP(ins, valtbl)))) {
			return xaAirOptCi64RwInsts(insts, alWrap((i + 1)), n, valtbl, km, emitted, alCons(ins, acc))
		} else {
			args := xaAirInstArgs(ins)
			a0 := alHead(args)
			a1 := nth(1, args)
			v0 := func() any { if alTruthy(xaAirOptCi64ImmP(a0, alStr(xaAirInstOp(ins)))) { return alGet(km, xaAirVOpArg1(a0)) }; return nil }()
			v1 := func() any { if alTruthy(xaAirOptCi64ImmP(a1, alStr(xaAirInstOp(ins)))) { return alGet(km, xaAirVOpArg1(a1)) }; return nil }()
			acc0 := func() any {
				if ((!(v0 == nil)) && (!(alHas(emitted, v0)))) {
					return alCons(xaAirMkInst(
						[]any{[]any{v0, "i64"}},
						"l.add",
						[]any{a0, []any{alSym("imm-i"), 0}},
						nil,
						xaAirInstSrc(ins),
						nil,
					), acc)
				} else {
					return acc
				}
			}()
			em0 := func() any { if (!(v0 == nil)) { return alPut(emitted, v0, true) }; return emitted }()
			acc1 := func() any {
				if ((!(v1 == nil)) && (!(alHas(em0, v1)))) {
					return alCons(xaAirMkInst(
						[]any{[]any{v1, "i64"}},
						"l.add",
						[]any{a1, []any{alSym("imm-i"), 0}},
						nil,
						xaAirInstSrc(ins),
						nil,
					), acc0)
				} else {
					return acc0
				}
			}()
			em1 := func() any { if (!(v1 == nil)) { return alPut(em0, v1, true) }; return em0 }()
			nins := func() any {
				if ((v0 == nil) && (v1 == nil)) {
					return ins
				} else {
					return xaAirMkInst(
						xaAirInstDsts(ins),
						xaAirInstOp(ins),
						[]any{
							func() any { if (v0 == nil) { return a0 }; return []any{alSym("var"), v0} }(),
							func() any { if (v1 == nil) { return a1 }; return []any{alSym("var"), v1} }(),
						},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
				}
			}()
			return xaAirOptCi64RwInsts(insts, alWrap((i + 1)), n, valtbl, km, em1, alCons(nins, acc1))
		}
	}
}

// True when `ins` ends a constant-sharing run: a call, an allocation, a barrier store or a region/safepoint AIR-H op
// (xa-air-l-r1w-call-ins-p, except the code-free `h.const` and `h.refine`). A shared constant live across one would
// take a callee-saved register or a spill and reload, which cost more than a second `movabs`, and alien-ir-verify
// treats a raw spill slot left unscanned across a GC call as stale, so an `l.and` by a constant reloaded there no
// longer proves the `tag0` of the fixnum it builds (R1 at a later GC root count).
// local
func xaAirOptCi64BarrierP(ins any) any {
	o := alStr(xaAirInstOp(ins))
	return alAnd(
		(!(alEqual(o, "h.const"))),
		func() any {
			return alAnd((!(alEqual(o, "h.refine"))), func() any { return xaAirLR1wCallInsP(ins) })
		},
	)
}

// Index of the first instruction of `insts[i..n)` that ends a constant-sharing run (xa-air-opt-ci64-barrier-p), or `n`.
// local
func xaAirOptCi64RunEnd(insts []any, i int64, n int64) int64 {
	if (i >= n) {
		return n
	} else if alTruthy(xaAirOptCi64BarrierP(alVecRef(insts, i))) {
		return i
	} else {
		return xaAirOptCi64RunEnd(insts, alWrap((i + 1)), n)
	}
}

// Rewrites `insts[i..n)` onto `acc` (reversed) one barrier-free run at a time, each run sharing only its own repeated
// constants (at most 2, xa-air-opt-ci64-pick) and each barrier copied unchanged: `(acc id changed)`.
// local
func xaAirOptCi64Runs(insts []any, i int64, n int64, valtbl any, id any, acc any, chg any) any {
	if (i >= n) {
		return []any{acc, id, chg}
	} else {
		e := xaAirOptCi64RunEnd(insts, i, n)
		cr := xaAirOptCi64Count(insts, i, e, valtbl, map[any]any{}, nil)
		pr := xaAirOptCi64Pick(alTail(cr), alHead(cr), valtbl, id, 2, map[any]any{})
		km := alHead(pr)
		acc1 := xaAirOptCi64RwInsts(insts, i, e, valtbl, km, map[any]any{}, acc)
		return xaAirOptCi64Runs(
			insts,
			alWrap((e + 1)),
			n,
			valtbl,
			alTail(pr),
			func() any { if (e < n) { return alCons(alVecRef(insts, e), acc1) }; return acc1 }(),
			alOr(chg, func() any { return (alLen(km) > 0) }),
		)
	}
}

// True when some constant of `ks` occurs at least twice in `cnt-m` (xa-air-opt-ci64-count), so a run may share it.
// local
func xaAirOptCi64RepP(ks any, cntM any) any {
	if (ks == nil) {
		return nil
	} else if (alGet(cntM, alHead(ks)) >= 2) {
		return true
	} else {
		return xaAirOptCi64RepP(alTail(ks), cntM)
	}
}

// Zero-alloc pre-check: true when `insts` contains at least 2 non-imm32 `imm-i` operands (needed for intra-block CSE).
// local
func xaAirOptCi64Has2P(insts []any, i int64, n int64, seen int64) bool {
	if (seen >= 2) {
		return true
	} else if (i >= n) {
		return nil
	} else {
		args := xaAirInstArgs(alVecRef(insts, i))
		s1 := func() any { if (pairp(args) && pairp(alTail(args)) && (alTail(alTail(args)) == nil)) { return alWrap((seen + alWrap((func() any { if alTruthy(xaAirOptCi64BigImmP(alHead(args))) { return 1 }; return 0 }() + func() any { if alTruthy(xaAirOptCi64BigImmP(alHead(alTail(args)))) { return 1 }; return 0 }())))) }; return seen }()
		return xaAirOptCi64Has2P(insts, alWrap((i + 1)), n, s1)
	}
}

// Copies unchanged blocks `0..end-1` in reverse onto `acc` on the first edited block in `xa-air-opt-ci64-blks`.
// local
func xaAirOptCi64BlkPfx(blocks []any, i int64, end int64, acc any) any {
	if (i >= end) {
		return acc
	} else {
		return xaAirOptCi64BlkPfx(blocks, alWrap((i + 1)), end, alCons(alVecRef(blocks, i), acc))
	}
}

// Walks blocks `b..nb-1` materializing the non-imm32 `imm-i` constants repeated within one barrier-free run of a
// block (xa-air-opt-ci64-runs), skipping map/list allocations on blocks without at least two big immediates.
// local
func xaAirOptCi64Blks(blocks []any, b int64, nb int64, valtbl any, id any, acc any, chg any) any {
	if (b >= nb) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return blocks }(), chg)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		ni := alLen(insts)
		r := func() any {
			if ((ni < 2) || (!(alTruthy(xaAirOptCi64Has2P(insts, 0, ni, 0))))) {
				return nil
			} else {
				cr := xaAirOptCi64Count(insts, 0, ni, valtbl, map[any]any{}, nil)
				if alTruthy(xaAirOptCi64RepP(alTail(cr), alHead(cr))) {
					return xaAirOptCi64Runs(insts, 0, ni, valtbl, id, nil, nil)
				} else {
					return nil
				}
			}
		}()
		if ((r == nil) || (!(alTruthy(nth(2, r))))) {
			return xaAirOptCi64Blks(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				func() any { if (r == nil) { return id }; return nth(1, r) }(),
				func() any { if alTruthy(chg) { return alCons(blk, acc) }; return acc }(),
				chg,
			)
		} else {
			pfx := func() any { if alTruthy(chg) { return acc }; return xaAirOptCi64BlkPfx(blocks, 0, b, nil) }()
			return xaAirOptCi64Blks(
				blocks,
				alWrap((b + 1)),
				nb,
				valtbl,
				nth(1, r),
				alCons(xaAirMkBlk(
					b,
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirListToVec(reverse(nth(0, r))),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				), pfx),
				true,
			)
		}
	}
}

// Intra-block CSE for non-imm32 64-bit `imm-i` constants repeated between two calls or safepoints (max 2 per run,
// xa-air-opt-ci64-barrier-p), avoiding repeated `movabs` without keeping a constant live across a call.
func xaAirOptLCseImm64Fn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if (nb == 0) {
		return fn
	} else {
		r := xaAirOptCi64Blks(blocks, 0, nb, xaAirFnValtbl(fn), 0, nil, nil)
		if (alTail(r) == nil) {
			return fn
		} else {
			return xaAirOptRebuildFnBi(fn, alHead(r), xaAirFnBlkidx(fn))
		}
	}
}

// AIR-L fixture of xa-air-opt-l-cse-imm64-fn: `ci_run` masks two words by 0x7FFFFFFF8 with no call between (one shared
// constant), `ci_call` masks before and after a call, `ci_zx` masks by 0xffffffff (each use keeps its immediate).
func xaAirOptCi64StSrc() any {
	return alCat("(air-module ci64_st\n", "  (func ci_run ((x val (fix)) (y val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)) (y val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (u i64) (l.val.bits y))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (b i64) (l.and u (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_call ((x val (fix))) -> (val)\n", "    (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x val (fix)))\n", "      (= (w i64) (l.val.bits x))\n", "      (= (a i64) (l.and w (i 34359738360)))\n", "      (= (q val) (call (sym ci_run) x x))\n", "      (= (k i64) (l.val.bits q))\n", "      (= (b i64) (l.and k (i 34359738360)))\n", "      (= (c i64) (l.or a b))\n", "      (= (r val) (l.fix.word c) (attr tag0 t))\n", "      (ret r)))\n", "  (func ci_zx ((x i64) (y i64)) -> (i64) (attrs (effects read write alloc move hp trap div))\n", "    (block entry ((x i64) (y i64)) (= (a i64) (l.and x (i 4294967295))) (= (b i64) (l.and y (i 4294967295)))\n", "      (= (c i64) (l.or a b)) (ret c))))\n")
}

// xa-air-opt-l-cse-imm64-fn over a function list.
func xaAirOptCi64StFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptCi64StFns(alTail(fns), alCons(xaAirOptLCseImm64Fn(alHead(fns)), acc))
	}
}

// Non-imm32 constant CSE self-test: the call-free pair shares one materialized constant, the pair split by a call
// and the 0xffffffff masks share none, and the rewritten module verifies. Returns the failing check names.
func xaAirOptCi64Selftest() any {
	pr := xaAirParseStr(xaAirOptCi64StSrc())
	if alTruthy(xaAirErrP(pr)) {
		return []any{"ci64-parse"}
	} else {
		m0 := alTail(pr)
		m := xaAirMkMod(
			xaAirModName(m0),
			xaAirModData(m0),
			xaAirOptCi64StFns(xaAirModFuncs(m0), nil),
			xaAirModAttrs(m0),
		)
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(m)) == nil)), "ci64-out-verify"),
				xaAirOptKbStCheck((xaAirOptKbStOps(m, "ci_run", "l.add") == 1), "ci64-call-free-pair-shared"),
				xaAirOptKbStCheck((xaAirOptKbStOps(m, "ci_call", "l.add") == 0), "ci64-no-constant-across-call"),
				xaAirOptKbStCheck((xaAirOptKbStOps(m, "ci_zx", "l.add") == 0), "ci64-zext32-mask-not-shared"),
			},
			nil,
		)
	}
}

// Collects entry-block `i64` parameter names into a map.
// local
func xaAirOptUsEntryI64(params any, m any) any {
	if (params == nil) {
		return m
	} else {
		p := alHead(params)
		return xaAirOptUsEntryI64(
			alTail(params),
			func() any { if alTruthy(xaAirVTypeIsP(xaAirVParamType(p), "i64")) { return alPut(m, xaAirVParamName(p), true) }; return m }(),
		)
	}
}

// Returns `(v . k)` when block `blk` tests `(l.lt (var v) (imm-i k))` (`v` in `e64`, `1 <= k <= 4096`) in its `br`, else nil.
// local
func xaAirOptUsBlkGuard(blk any, e64 any) any {
	tm := xaAirBlkTerm(blk)
	if (!((!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "br") &&
		pairp(xaAirTermArgs(tm)) &&
		alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("var")))) {
		return nil
	} else {
		cn := xaAirVOpArg1(alHead(xaAirTermArgs(tm)))
		insts := xaAirBlkInsts(blk)
		return xaAirOptUsFindLt(insts, alWrap((alLen(insts) - 1)), cn, e64)
	}
}

// Scans block `insts` backwards for `(= (cn b1) (l.lt (var v) (imm-i k)))` with `v` in `e64` and `1 <= k <= 4096`.
// local
func xaAirOptUsFindLt(insts []any, i int64, cn any, e64 any) any {
	if (i < 0) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		if (pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), cn)) {
			args := xaAirInstArgs(ins)
			if (alEqual(alStr(xaAirInstOp(ins)), "l.lt") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(e64, xaAirVOpArg1(alHead(args))) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
				k := xaAirVOpArg1(nth(1, args))
				if (numberp(k) && (!f64p(k)) && (k >= 1) && (k <= 4096)) {
					return alCons(xaAirVOpArg1(alHead(args)), k)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return xaAirOptUsFindLt(insts, alWrap((i - 1)), cn, e64)
		}
	}
}

// Scans blocks `b..nb-1` validating no `handler`/`switch`/`h.case`/`h.catch.enter` and grouping `(v . k)` guard sites.
// local
func xaAirOptUsScan(blocks []any, b int64, nb int64, e64 any, grp any, ord any) any {
	if (b >= nb) {
		return alCons(grp, reverse(ord))
	} else {
		blk := alVecRef(blocks, b)
		attrs := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alTruthy(xaAirOptTagsHasP(attrs, "handler")) ||
			alEqual(top, "switch") ||
			alTruthy(xaAirOptUsHasAbnP(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk))))) {
			return nil
		} else {
			g := func() any { if ((b == 0) || alTruthy(xaAirOptTagsHasP(attrs, "cold"))) { return nil }; return xaAirOptUsBlkGuard(blk, e64) }()
			if (g == nil) {
				return xaAirOptUsScan(blocks, alWrap((b + 1)), nb, e64, grp, ord)
			} else {
				key := alCat(alHead(g), ":", alStr(alTail(g)))
				prev := alGet(grp, key)
				return xaAirOptUsScan(
					blocks,
					alWrap((b + 1)),
					nb,
					e64,
					alPut(grp, key, func() any { if (prev == nil) { return []any{alHead(g), alTail(g), []any{b}} }; return []any{alHead(g), alTail(g), alCons(b, nth(2, prev))} }()),
					func() any { if (prev == nil) { return alCons(key, ord) }; return ord }(),
				)
			}
		}
	}
}

// True when any instruction in `insts[i..n)` is `h.case`/`h.catch.enter`, volatile/fence I/O, or carries facts.
// local
func xaAirOptUsHasAbnP(insts []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "h.case") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "l.load.vol") ||
			alEqual(op, "l.store.vol") ||
			alEqual(op, "l.fence") ||
			(!(xaAirInstFacts(ins) == nil))) {
			return true
		} else {
			return xaAirOptUsHasAbnP(insts, alWrap((i + 1)), n)
		}
	}
}

// First candidate `(v k bids)` from `ks` appearing in >= 2 non-cold blocks, else nil.
// local
func xaAirOptUsPick(ks any, grp any) any {
	if (ks == nil) {
		return nil
	} else {
		ent := alGet(grp, alHead(ks))
		if ((!(ent == nil)) && pairp(alTail(nth(2, ent)))) {
			return ent
		} else {
			return xaAirOptUsPick(alTail(ks), grp)
		}
	}
}

// Lowest common dominator of two blocks `a` and `b` using `idom` and `rpo-pos`.
// local
func xaAirOptUsLca2(a int64, b int64, idom any, rpoPos any, fuel int64) int64 {
	if (a == b) {
		return a
	} else if (fuel <= 0) {
		return 0
	} else {
		ra := xaAirOptRnGet(rpoPos, a)
		rb := xaAirOptRnGet(rpoPos, b)
		if ((ra == nil) || (rb == nil)) {
			return 0
		} else if (ra > rb) {
			pa := alGet(idom, a)
			if ((pa == nil) || (pa == a)) {
				return 0
			} else {
				return xaAirOptUsLca2(pa, b, idom, rpoPos, alWrap((fuel - 1)))
			}
		} else {
			pb := alGet(idom, b)
			if ((pb == nil) || (pb == b)) {
				return 0
			} else {
				return xaAirOptUsLca2(a, pb, idom, rpoPos, alWrap((fuel - 1)))
			}
		}
	}
}

// Lowest common dominator of block list `bs`.
// local
func xaAirOptUsLca(bs any, cur any, idom any, rpoPos any, fuel int64) int64 {
	if (bs == nil) {
		return cur
	} else {
		return xaAirOptUsLca(
			alTail(bs),
			xaAirOptUsLca2(cur, alHead(bs), idom, rpoPos, fuel),
			idom,
			rpoPos,
			fuel,
		)
	}
}

// Collects all blocks `b..nb-1` dominated by `s` into map `reg-m`, verifying block params carry no facts.
// local
func xaAirOptUsDomSet(blocks []any, b int64, nb int64, s int64, idom any, regM any) any {
	if (b >= nb) {
		return regM
	} else if alTruthy(xaAirVDomP(s, b, idom)) {
		if alTruthy(xaAirOptUsParamsFactsP(xaAirBlkParams(alVecRef(blocks, b)))) {
			return nil
		} else {
			return xaAirOptUsDomSet(blocks, alWrap((b + 1)), nb, s, idom, alPut(regM, b, true))
		}
	} else {
		return xaAirOptUsDomSet(blocks, alWrap((b + 1)), nb, s, idom, regM)
	}
}

// True when any block parameter carries refinement facts.
// local
func xaAirOptUsParamsFactsP(ps any) any {
	if (ps == nil) {
		return nil
	} else if (!(xaAirVParamFacts(alHead(ps)) == nil)) {
		return true
	} else {
		return xaAirOptUsParamsFactsP(alTail(ps))
	}
}

// True when no string in `ks` begins with `pfx`.
// local
func xaAirOptUsPfxFreeP(ks any, pfx any) any {
	if (ks == nil) {
		return true
	} else if ((alLen(alHead(ks)) >= alLen(pfx)) && alEqual(alSub(alHead(ks), 0, alLen(pfx)), pfx)) {
		return nil
	} else {
		return xaAirOptUsPfxFreeP(alTail(ks), pfx)
	}
}

// Picks prefix `"us<k>#"` unused as a prefix by any block name in `blkidx` or SSA var in `valtbl`.
// local
func xaAirOptUsPickPfx(k int64, blkidx any, valtbl any) any {
	pfx := alCat("us", alStr(k), "#")
	if (alTruthy(xaAirOptUsPfxFreeP(mapKeys(blkidx), pfx)) &&
		alTruthy(xaAirOptUsPfxFreeP(mapKeys(valtbl), pfx))) {
		return pfx
	} else {
		return xaAirOptUsPickPfx(alWrap((k + 1)), blkidx, valtbl)
	}
}

// Builds `(bren-m . vren-m)` renaming maps for every block and SSA definition inside `reg-m`.
// local
func xaAirOptUsRenMaps(blocks []any, b int64, nb int64, regM any, pfx any, bren any, vren any) any {
	if (b >= nb) {
		return alCons(bren, vren)
	} else if (!(alHas(regM, b))) {
		return xaAirOptUsRenMaps(blocks, alWrap((b + 1)), nb, regM, pfx, bren, vren)
	} else {
		blk := alVecRef(blocks, b)
		bren1 := alPut(bren, xaAirBlkName(blk), alCat(pfx, xaAirBlkName(blk)))
		vren1 := xaAirOptUsRenParams(xaAirBlkParams(blk), pfx, vren)
		insts := xaAirBlkInsts(blk)
		vren2 := xaAirOptUsRenInsts(insts, 0, alLen(insts), pfx, vren1)
		return xaAirOptUsRenMaps(blocks, alWrap((b + 1)), nb, regM, pfx, bren1, vren2)
	}
}

// Adds param-name renamings `pn -> (var (cat pfx pn))` to `vren`.
// local
func xaAirOptUsRenParams(ps any, pfx any, vren any) any {
	if (ps == nil) {
		return vren
	} else {
		pn := xaAirVParamName(alHead(ps))
		return xaAirOptUsRenParams(alTail(ps), pfx, alPut(vren, pn, []any{alSym("var"), alCat(pfx, pn)}))
	}
}

// Adds instruction-dst renamings `dn -> (var (cat pfx dn))` to `vren`.
// local
func xaAirOptUsRenInsts(insts []any, i int64, n int64, pfx any, vren any) any {
	if (i >= n) {
		return vren
	} else {
		return xaAirOptUsRenInsts(
			insts,
			alWrap((i + 1)),
			n,
			pfx,
			xaAirOptUsRenDsts(xaAirInstDsts(alVecRef(insts, i)), pfx, vren),
		)
	}
}

// Adds one instruction's destination names to `vren`.
// local
func xaAirOptUsRenDsts(ds any, pfx any, vren any) any {
	if (ds == nil) {
		return vren
	} else {
		dn := xaAirVDstName(alHead(ds))
		return xaAirOptUsRenDsts(alTail(ds), pfx, alPut(vren, dn, []any{alSym("var"), alCat(pfx, dn)}))
	}
}

// Renames `(name type ...)` param or dst tuples with `pfx`.
// local
func xaAirOptUsPfxDefs(ds any, pfx any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		return xaAirOptUsPfxDefs(
			alTail(ds),
			pfx,
			alCons(alCons(alCat(pfx, alHead(alHead(ds))), alTail(alHead(ds))), acc),
		)
	}
}

// Clones an operand tree renaming vars via `vren` and `blk-ref` targets via `bren`.
// local
func xaAirOptUsCloneOp(o any, vren any, bren any) any {
	if (!pairp(o)) {
		return o
	} else {
		tg := alHead(o)
		if alEq(tg, alSym("var")) {
			h := alGet(vren, nth(1, o))
			if (h == nil) {
				return o
			} else {
				return h
			}
		} else if alEq(tg, alSym("blk-ref")) {
			nh := alGet(bren, nth(1, o))
			return []any{
				alSym("blk-ref"),
				func() any { if (nh == nil) { return nth(1, o) }; return nh }(),
				xaAirOptUsCloneOps(nth(2, o), vren, bren, nil),
			}
		} else {
			return o
		}
	}
}

// Clones an operand list via `xa-air-opt-us-clone-op`.
// local
func xaAirOptUsCloneOps(ops any, vren any, bren any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		return xaAirOptUsCloneOps(
			alTail(ops),
			vren,
			bren,
			alCons(xaAirOptUsCloneOp(alHead(ops), vren, bren), acc),
		)
	}
}

// Clones one block's instruction vector with renamed dsts and operands.
// local
func xaAirOptUsCloneInsts(insts []any, i int64, n int64, pfx any, vren any, bren any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		ins := alVecRef(insts, i)
		return xaAirOptUsCloneInsts(
			insts,
			alWrap((i + 1)),
			n,
			pfx,
			vren,
			bren,
			alCons(xaAirMkInst(
				xaAirOptUsPfxDefs(xaAirInstDsts(ins), pfx, nil),
				xaAirInstOp(ins),
				xaAirOptUsCloneOps(xaAirInstArgs(ins), vren, bren, nil),
				nil,
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			), acc),
		)
	}
}

// Rewrites outside-region blocks to redirect `sname -> gname`, and builds cold clones of `reg-m`.
// local
func xaAirOptUsAssemble(blocks []any, b int64, nb int64, regM any, sname any, gname any, pfx any, bren any, vren any, hotAcc any, coldAcc any) any {
	if (b >= nb) {
		return alCons(reverse(hotAcc), reverse(coldAcc))
	} else {
		blk := alVecRef(blocks, b)
		if (!(alHas(regM, b))) {
			tm := xaAirBlkTerm(blk)
			ntm := func() any {
				if (tm == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm),
						xaAirOptUsCloneOps(xaAirTermArgs(tm), map[any]any{}, alPut(map[any]any{}, sname, gname), nil),
						xaAirTermSrc(tm),
						xaAirTermAttrs(tm),
					)
				}
			}()
			nblk := xaAirMkBlk(
				b,
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				ntm,
				xaAirBlkAttrs(blk),
			)
			return xaAirOptUsAssemble(
				blocks,
				alWrap((b + 1)),
				nb,
				regM,
				sname,
				gname,
				pfx,
				bren,
				vren,
				alCons(nblk, hotAcc),
				coldAcc,
			)
		} else {
			tm := xaAirBlkTerm(blk)
			ctm := func() any {
				if (tm == nil) {
					return nil
				} else {
					return xaAirMkTerm(
						xaAirTermOp(tm),
						xaAirOptUsCloneOps(xaAirTermArgs(tm), vren, bren, nil),
						xaAirTermSrc(tm),
						xaAirTermAttrs(tm),
					)
				}
			}()
			attrs := xaAirBlkAttrs(blk)
			cattrs := func() any { if alTruthy(xaAirOptTagsHasP(attrs, "cold")) { return attrs }; return alCons("cold", attrs) }()
			cblk := xaAirMkBlk(
				-1,
				alGet(bren, xaAirBlkName(blk)),
				xaAirOptUsPfxDefs(xaAirBlkParams(blk), pfx, nil),
				xaAirOptUsCloneInsts(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), pfx, vren, bren, nil),
				ctm,
				cattrs,
			)
			return xaAirOptUsAssemble(
				blocks,
				alWrap((b + 1)),
				nb,
				regM,
				sname,
				gname,
				pfx,
				bren,
				vren,
				alCons(blk, hotAcc),
				alCons(cblk, coldAcc),
			)
		}
	}
}

// Unswitches repeated entry-parameter length guards `(l.lt v K)` in `no-tc` raw functions by placing a single
// dominating guard at the lowest common dominator `S` and cloning `S`'s dominated subtree as cold (`v < K`).
func xaAirOptLUnswitchFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	if ((nb < 4) || (nb > 128) || (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "no-tc"))))) {
		return fn
	} else {
		e64 := xaAirOptUsEntryI64(xaAirBlkParams(alVecRef(blocks, 0)), map[any]any{})
		sc := func() any { if (alLen(e64) == 0) { return nil }; return xaAirOptUsScan(blocks, 0, nb, e64, map[any]any{}, nil) }()
		cand := func() any { if (sc == nil) { return nil }; return xaAirOptUsPick(alTail(sc), alHead(sc)) }()
		if (cand == nil) {
			return fn
		} else {
			v := nth(0, cand)
			k := nth(1, cand)
			bids := nth(2, cand)
			blkidx := xaAirFnBlkidx(fn)
			pri := xaAirOptBlksPri(blocks, blkidx)
			rpo := nth(1, pri)
			idom := nth(2, pri)
			rpoPos := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			s := xaAirOptUsLca(alTail(bids), alHead(bids), idom, rpoPos, alWrap((nb + 2)))
			regM := func() any { if (s <= 0) { return nil }; return xaAirOptUsDomSet(blocks, 0, nb, s, idom, map[any]any{}) }()
			if ((regM == nil) || (alLen(regM) > 80)) {
				return fn
			} else {
				pfx := xaAirOptUsPickPfx(0, blkidx, xaAirFnValtbl(fn))
				sblk := alVecRef(blocks, s)
				sname := xaAirBlkName(sblk)
				gname := alCat(pfx, "guard")
				cnm := alCat(pfx, "c")
				gparams := xaAirOptUsPfxDefs(xaAirBlkParams(sblk), alCat(pfx, "p_"), nil)
				gargs := xaAirOptLicmParamVars(gparams, nil)
				rm := xaAirOptUsRenMaps(blocks, 0, nb, regM, pfx, map[any]any{}, map[any]any{})
				bren := alHead(rm)
				vren := alTail(rm)
				gblk := xaAirMkBlk(
					-1,
					gname,
					gparams,
					[]any{
						xaAirMkInst(
							[]any{[]any{cnm, "b1"}},
							"l.lt",
							[]any{[]any{alSym("var"), v}, []any{alSym("imm-i"), k}},
							nil,
							nil,
							nil,
						),
					},
					xaAirMkTerm(
						"br",
						[]any{
							[]any{alSym("var"), cnm},
							[]any{alSym("blk-ref"), alGet(bren, sname), gargs},
							[]any{alSym("blk-ref"), sname, gargs},
						},
						nil,
						nil,
					),
					nil,
				)
				ab := xaAirOptUsAssemble(blocks, 0, nb, regM, sname, gname, pfx, bren, vren, nil, nil)
				allBlks := xaAirListToVec(xaAppendFast(alHead(ab), alCons(gblk, alTail(ab))))
				return xaAirOptLFnCore(xaAirOptRebuildFn(fn, allBlks))
			}
		}
	}
}

// Bit pattern of the binary64 constant 2.0, the multiplier that `l.fmul x 2.0` -> `l.fadd x x` removes.
func xaAirOptKbF64TwoBits() any {
	return 4611686018427387904
}

// 2^52, the weight of the lowest biased-exponent bit of a binary64 pattern.
func xaAirOptKbF64P52() any {
	return 4503599627370496
}

// Fields `(neg e m)` of a signed 64-bit binary64 pattern: the sign flag, the biased exponent 0..2047 and the 52
// significand bits.
func xaAirOptKbF64Fields(b any) any {
	neg := (b < 0)
	mag := func() any { if alTruthy(neg) { return (b + xaAirOptKbTwo63()) }; return b }()
	e := alDiv(mag, xaAirOptKbF64P52())
	return []any{neg, e, (mag - (e * xaAirOptKbF64P52()))}
}

// Exact binary64 value of a signed 64-bit pattern, or nil for a NaN pattern. Only power-of-two scaling of an integer
// below 2^53 is used (xa-be-a64-f64-ldexp), and every intermediate value is representable, so no step rounds.
func xaAirOptKbF64OfBits(b any) any {
	fl := xaAirOptKbF64Fields(b)
	e := nth(1, fl)
	m := nth(2, fl)
	if ((e == 2047) && (!(m == 0))) {
		return nil
	} else {
		v := func() any {
			if (e == 2047) {
				return f64("inf")
			} else if (e == 0) {
				return xaBeA64F64Ldexp(f64(m), -1074)
			} else {
				return xaBeA64F64Ldexp(f64((m + xaAirOptKbF64P52())), (e - 1075))
			}
		}()
		if alTruthy(nth(0, fl)) {
			return (v * f64(-1))
		} else {
			return v
		}
	}
}

// Pattern of 1/c for a constant pattern c = +-2^k with -1022 <= k <= 1022 (zero significand, biased exponent e in
// 1..2045, so 1/c = +-2^-k has biased exponent 2046 - e and is normal too), or nil for any other pattern.
func xaAirOptKbF64RecipPow2(b any) any {
	fl := xaAirOptKbF64Fields(b)
	e := nth(1, fl)
	if ((!(nth(2, fl) == 0)) || (e < 1) || (e > 2045)) {
		return nil
	} else {
		r := ((2046 - e) * xaAirOptKbF64P52())
		if alTruthy(nth(0, fl)) {
			return (r - xaAirOptKbTwo63())
		} else {
			return r
		}
	}
}

// Pattern of a folded result, or nil when it is a NaN (whose sign is target-specific).
func xaAirOptKbF64Result(r any) any {
	if (r == r) {
		return xaBeA64F64ToBits(r)
	} else {
		return nil
	}
}

// Folds `l.fadd`/`l.fsub`/`l.fmul`/`l.fdiv` over two constant patterns with the compiler's IEEE-754 arithmetic, or
// nil when an operand or the result is a NaN.
func xaAirOptKbF64Bin(opstr any, ba any, bb any) any {
	x := xaAirOptKbF64OfBits(ba)
	y := xaAirOptKbF64OfBits(bb)
	if ((x == nil) || (y == nil)) {
		return nil
	} else if alEqual(opstr, "l.fadd") {
		return xaAirOptKbF64Result((x + y))
	} else if alEqual(opstr, "l.fsub") {
		return xaAirOptKbF64Result((x - y))
	} else if alEqual(opstr, "l.fmul") {
		return xaAirOptKbF64Result((x * y))
	} else {
		return xaAirOptKbF64Result((x / y))
	}
}

// Folds `l.fsqrt` of a constant pattern (correctly rounded on every host; sqrt(-0) = -0), or nil for a NaN operand or
// a negative one (NaN result).
func xaAirOptKbF64Sqrt(ba any) any {
	x := xaAirOptKbF64OfBits(ba)
	if (x == nil) {
		return nil
	} else {
		return xaAirOptKbF64Result(f64sqrt(x))
	}
}

// Truth ('true or 'false) of `l.fcmp pred` over two non-NaN constant patterns, or nil for a NaN operand or an unknown
// predicate. With no NaN, every ordered and unordered predicate reduces to the plain comparison (x <= y is not y < x).
func xaAirOptKbF64Cmp(pred any, ba any, bb any) any {
	x := xaAirOptKbF64OfBits(ba)
	y := xaAirOptKbF64OfBits(bb)
	if ((x == nil) || (y == nil)) {
		return nil
	} else if (alEqual(pred, "olt") || alEqual(pred, "lt")) {
		if (x < y) {
			return alSym("true")
		} else {
			return alSym("false")
		}
	} else if (alEqual(pred, "ogt") || alEqual(pred, "gt")) {
		if (y < x) {
			return alSym("true")
		} else {
			return alSym("false")
		}
	} else if (alEqual(pred, "ole") || alEqual(pred, "le")) {
		if (y < x) {
			return alSym("false")
		} else {
			return alSym("true")
		}
	} else if (alEqual(pred, "oge") || alEqual(pred, "ge")) {
		if (x < y) {
			return alSym("false")
		} else {
			return alSym("true")
		}
	} else if (alEqual(pred, "oeq") || alEqual(pred, "eq") || alEqual(pred, "ueq")) {
		if (x == y) {
			return alSym("true")
		} else {
			return alSym("false")
		}
	} else if (alEqual(pred, "one") || alEqual(pred, "une") || alEqual(pred, "ne")) {
		if (x == y) {
			return alSym("false")
		} else {
			return alSym("true")
		}
	} else {
		return nil
	}
}

// Constant pattern of an operand under the constant map cm (an `f64` SSA name -> its pattern), or nil.
func xaAirOptKbF64Opnd(op any, cm any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return alGet(cm, xaAirVOpArg1(op))
	} else {
		return nil
	}
}

// Pattern an instruction defines when it is an `f64` constant `(l.bitcast (type f64) (i BITS))`, or nil.
func xaAirOptKbF64ConstOf(ins any, opstr any) any {
	args := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	if (alEqual(opstr, "l.bitcast") &&
		pairp(ds) &&
		(alTail(ds) == nil) &&
		alEqual(alStr(xaAirVDstType(alHead(ds))), "f64") &&
		pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) &&
		alEqual(alStr(xaAirVOpArg1(alHead(args))), "f64") &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(nth(1, args))) &&
		(!(f64p(xaAirVOpArg1(nth(1, args))))) &&
		alTruthy(xaAirOptKbWordP(xaAirVOpArg1(nth(1, args))))) {
		return xaAirVOpArg1(nth(1, args))
	} else {
		return nil
	}
}

// True for the float ops this section rewrites.
func xaAirOptKbF64OpP(opstr any) any {
	return (alEqual(opstr, "l.fdiv") ||
		alEqual(opstr, "l.fmul") ||
		alEqual(opstr, "l.fadd") ||
		alEqual(opstr, "l.fsub") ||
		alEqual(opstr, "l.fsqrt") ||
		alEqual(opstr, "l.fcmp"))
}

// Scan of insts[i..n) adding every `f64` constant to cm and setting the flag once a rewritable float op appears;
// returns `(cm . flag)`.
func xaAirOptKbF64ScanInsts(insts []any, i int64, n int64, cm any, flag any) any {
	if (i >= n) {
		return alCons(cm, flag)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirInstOp(ins)
		opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
		c := func() any { if ((alLen(opstr) < 4) || (!(alAt(opstr, 2) == 98))) { return nil }; return xaAirOptKbF64ConstOf(ins, opstr) }()
		return xaAirOptKbF64ScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (c == nil) { return cm }; return alPut(cm, xaAirVDstName(alHead(xaAirInstDsts(ins))), c) }(),
			alOr(
				flag,
				func() any {
					return alAnd(
						(alLen(opstr) >= 5),
						func() any {
							return alAnd((alAt(opstr, 2) == 102), func() any { return xaAirOptKbF64OpP(opstr) })
						},
					)
				},
			),
		)
	}
}

// xa-air-opt-kb-f64-scan-insts over blocks[b..nb).
func xaAirOptKbF64Scan(blocks []any, b int64, nb int64, cm any, flag any) any {
	if (b >= nb) {
		return alCons(cm, flag)
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaAirOptKbF64ScanInsts(insts, 0, alLen(insts), cm, flag)
		return xaAirOptKbF64Scan(blocks, alWrap((b + 1)), nb, alHead(r), alTail(r))
	}
}

// `f64` constant instruction defining dsts as the pattern bits, keeping the replaced instruction's source.
func xaAirOptKbF64ConstInst(dsts any, bits any, isrc any) any {
	return xaAirMkInst(
		dsts,
		"l.bitcast",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("imm-i"), bits}},
		nil,
		isrc,
		nil,
	)
}

// Rewrite of one binary `f64` op (dst d, operands a and b): a folded constant (outside loops, lp nil), `x / 2^k` as
// `x * 2^-k` (with a fresh constant from tmp) or `x * 2.0` as `x + x`. Returns `(acc cm tmp)` with the replacement
// prepended to the reversed list acc, or nil when the instruction stays.
func xaAirOptKbF64RwBin(ins any, opstr any, d any, a any, b any, cm any, valtbl any, tmp any, acc any, lp any) any {
	ca := xaAirOptKbF64Opnd(a, cm)
	cb := xaAirOptKbF64Opnd(b, cm)
	dsts := xaAirInstDsts(ins)
	isrc := xaAirInstSrc(ins)
	fv := func() any { if (alTruthy(lp) || (ca == nil) || (cb == nil)) { return nil }; return xaAirOptKbF64Bin(opstr, ca, cb) }()
	rb := func() any { if ((!(fv == nil)) || (cb == nil) || (!(alEqual(opstr, "l.fdiv")))) { return nil }; return xaAirOptKbF64RecipPow2(cb) }()
	if (!(fv == nil)) {
		return []any{alCons(xaAirOptKbF64ConstInst(dsts, fv, isrc), acc), alPut(cm, d, fv), tmp}
	} else if (!(rb == nil)) {
		fr := xaAirOptFreshVar("kf_", tmp, valtbl)
		return []any{
			alCons(xaAirMkInst(
				dsts,
				"l.fmul",
				[]any{a, []any{alSym("var"), alHead(fr)}},
				xaAirInstFacts(ins),
				isrc,
				xaAirInstAttrs(ins),
			), alCons(xaAirOptKbF64ConstInst([]any{[]any{alHead(fr), "f64"}}, rb, isrc), acc)),
			cm,
			alTail(fr),
		}
	} else if (!(alEqual(opstr, "l.fmul"))) {
		return nil
	} else if ((!(cb == nil)) && (cb == xaAirOptKbF64TwoBits())) {
		return []any{
			alCons(xaAirMkInst(dsts, "l.fadd", []any{a, a}, xaAirInstFacts(ins), isrc, xaAirInstAttrs(ins)), acc),
			cm,
			tmp,
		}
	} else if ((!(ca == nil)) && (ca == xaAirOptKbF64TwoBits())) {
		return []any{
			alCons(xaAirMkInst(dsts, "l.fadd", []any{b, b}, xaAirInstFacts(ins), isrc, xaAirInstAttrs(ins)), acc),
			cm,
			tmp,
		}
	} else {
		return nil
	}
}

// Rewrite of one instruction (see xa-air-opt-kb-f64-rw-bin; `l.fsqrt` folds outside loops, `l.fcmp` anywhere).
// Returns `(acc cm tmp)` or nil when the instruction stays.
func xaAirOptKbF64Rw(ins any, cm any, valtbl any, tmp any, acc any, lp any) any {
	ds := xaAirInstDsts(ins)
	dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
	dty := func() any { if (dn == nil) { return "" }; return alStr(xaAirVDstType(alHead(ds))) }()
	op := xaAirInstOp(ins)
	opstr := func() any { if stringp(op) { return op }; return alStr(op) }()
	args := xaAirInstArgs(ins)
	na := xaListLen(args)
	if ((dn == nil) ||
		(alLen(opstr) < 6) ||
		(!(alAt(opstr, 2) == 102)) ||
		(!alTruthy(xaAirOptKbF64OpP(opstr)))) {
		return nil
	} else if alEqual(opstr, "l.fcmp") {
		tv := func() any {
			if (alEqual(dty, "b1") &&
				(na == 3) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")) &&
				(!(xaAirOptKbF64Opnd(nth(1, args), cm) == nil)) &&
				(!(xaAirOptKbF64Opnd(nth(2, args), cm) == nil))) {
				return xaAirOptKbF64Cmp(
					alStr(xaAirVOpArg1(alHead(args))),
					xaAirOptKbF64Opnd(nth(1, args), cm),
					xaAirOptKbF64Opnd(nth(2, args), cm),
				)
			} else {
				return nil
			}
		}()
		if (tv == nil) {
			return nil
		} else {
			return []any{
				alCons(xaAirOptLB1FoldInst(ds, xaAirInstSrc(ins), xaAirInstAttrs(ins), alEq(tv, alSym("true"))), acc),
				cm,
				tmp,
			}
		}
	} else if (!(alEqual(dty, "f64"))) {
		return nil
	} else if alEqual(opstr, "l.fsqrt") {
		ca := func() any { if ((na == 1) && (!alTruthy(lp))) { return xaAirOptKbF64Opnd(alHead(args), cm) }; return nil }()
		fv := func() any { if (ca == nil) { return nil }; return xaAirOptKbF64Sqrt(ca) }()
		if (fv == nil) {
			return nil
		} else {
			return []any{alCons(xaAirOptKbF64ConstInst(ds, fv, xaAirInstSrc(ins)), acc), alPut(cm, dn, fv), tmp}
		}
	} else if (na == 2) {
		return xaAirOptKbF64RwBin(ins, opstr, dn, alHead(args), nth(1, args), cm, valtbl, tmp, acc, lp)
	} else {
		return nil
	}
}

// Rewrites insts[i..n) under cm (lp: the block lies on a cycle); returns `(insts-or-nil cm tmp)`, the new vector
// being nil when nothing changed.
func xaAirOptKbF64RwInsts(insts []any, i int64, n int64, cm any, valtbl any, tmp any, acc any, chg any, lp any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return nil }(),
			cm,
			tmp,
		}
	} else {
		ins := alVecRef(insts, i)
		r := xaAirOptKbF64Rw(ins, cm, valtbl, tmp, acc, lp)
		if (r == nil) {
			return xaAirOptKbF64RwInsts(insts, alWrap((i + 1)), n, cm, valtbl, tmp, alCons(ins, acc), chg, lp)
		} else {
			return xaAirOptKbF64RwInsts(
				insts,
				alWrap((i + 1)),
				n,
				nth(1, r),
				valtbl,
				nth(2, r),
				alHead(r),
				true,
				lp,
			)
		}
	}
}

// True when insts[i..n) hold an `f64` arithmetic op or square root whose operands are all constants under cm (a
// fold candidate).
func xaAirOptKbF64CcP(insts []any, i int64, n int64, cm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		opstr := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alTruthy(xaAirOptKbF64OpP(opstr)) &&
			(!(alEqual(opstr, "l.fcmp"))) &&
			pairp(args) &&
			(!(xaAirOptKbF64Opnd(alHead(args), cm) == nil)) &&
			((alTail(args) == nil) || (!(xaAirOptKbF64Opnd(nth(1, args), cm) == nil)))) {
			return true
		} else {
			return xaAirOptKbF64CcP(insts, alWrap((i + 1)), n, cm)
		}
	}
}

// Rewrites the reachable blocks in reverse post-order, so a constant folded in a dominator feeds its users; returns
// the block index -> rewritten block map. Arithmetic folds only in blocks off every cycle: inside a loop, LICM already
// computes an invariant constant expression once in the preheader, while a folded constant becomes an optional move
// that LICM's register-pressure budget may keep in the loop, rematerialized on every iteration.
func xaAirOptKbF64RwBlks(rpo any, blocks []any, blkidx any, cm any, valtbl any, tmp any, blksM any) any {
	if (rpo == nil) {
		return blksM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		lp := alAnd(
			xaAirOptKbF64CcP(insts, 0, alLen(insts), cm),
			func() any {
				return xaAirOptLicmSinkCycP(
					xaAirOptBlkSuccsOpt(blk, blkidx, nil),
					b,
					-1,
					map[any]any{},
					blocks,
					blkidx,
				)
			},
		)
		r := xaAirOptKbF64RwInsts(insts, 0, alLen(insts), cm, valtbl, tmp, nil, nil, lp)
		return xaAirOptKbF64RwBlks(
			alTail(rpo),
			blocks,
			blkidx,
			nth(1, r),
			valtbl,
			nth(2, r),
			func() any {
				if (alHead(r) == nil) {
					return blksM
				} else {
					return alPut(blksM, alHead(rpo), xaAirMkBlk(
						xaAirBlkId(blk),
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						alHead(r),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					))
				}
			}(),
		)
	}
}

// Exact f64 constant folding and strength reduction over one `loop-opt` function (see the section header): returns
// the rebuilt function, or fn itself when it has no `f64` constant feeding a rewritable float op.
func xaAirOptKbF64Fn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	sc := func() any { if ((nb == 0) || (!(alTruthy(xaAirOptLicmTagP(xaAirFnAttrs(fn), "loop-opt"))))) { return nil }; return xaAirOptKbF64Scan(blocks, 0, nb, map[any]any{}, nil) }()
	if ((sc == nil) || (alTail(sc) == nil) || (alLen(alHead(sc)) == 0)) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		rpo := alHead(xaAirOptBlksRpoOpt(blocks, blkidx, xaAirOptHasHandlerP(blocks, 0, nb)))
		bm := xaAirOptKbF64RwBlks(rpo, blocks, blkidx, alHead(sc), xaAirFnValtbl(fn), 0, map[any]any{})
		if (alLen(bm) == 0) {
			return fn
		} else {
			return xaAirOptRebuildFnBi(fn, xaAirOptHMergeBlks(blocks, 0, nb, bm, nil), blkidx)
		}
	}
}

// Non-NaN bit patterns the f64 self-test round-trips: both zeros, the smallest and largest positive subnormals,
// the smallest normal, +-1.0, 0.1, 1e-300, 2^1023, +-DBL_MAX, both infinities and the smallest negative subnormal.
func xaAirOptKbF64StPats() any {
	return []any{
		0,
		-9223372036854775808,
		1,
		4503599627370495,
		4503599627370496,
		4607182418800017408,
		-4616189618054758400,
		4591870180066957722,
		118622047889322841,
		9214364837600034816,
		9218868437227405311,
		-4503599627370497,
		9218868437227405312,
		-4503599627370496,
		-9223372036854775807,
	}
}

// NaN bit patterns (quiet, signaling, negative quiet, all ones): none may decode or fold.
func xaAirOptKbF64StNans() any {
	return []any{9221120237041090560, 9218868437227405313, -2251799813685248, -1}
}

// Failing pattern of a list whose decode and re-encode is not the identity, or nil.
func xaAirOptKbF64StRt(ps any) any {
	if (ps == nil) {
		return nil
	} else if alTruthy(func() any {
		v := xaAirOptKbF64OfBits(alHead(ps))
		return ((!(v == nil)) && (xaBeA64F64ToBits(v) == alHead(ps)))
	}()) {
		return xaAirOptKbF64StRt(alTail(ps))
	} else {
		return alHead(ps)
	}
}

// True when no pattern of the list decodes (all are NaNs).
func xaAirOptKbF64StNanP(ps any) any {
	if (ps == nil) {
		return true
	} else if (xaAirOptKbF64OfBits(alHead(ps)) == nil) {
		return xaAirOptKbF64StNanP(alTail(ps))
	} else {
		return nil
	}
}

// Pattern of +-2^k for -1074 <= k <= 1023 (negative when neg).
func xaAirOptKbF64StPow2(k int64, neg any) any {
	m := func() any { if (k >= -1022) { return (alWrap((k + 1023)) * xaAirOptKbF64P52()) }; return xaAirOptKbPow2(alWrap((k + 1074))) }()
	if alTruthy(neg) {
		return (m - xaAirOptKbTwo63())
	} else {
		return m
	}
}

// True when, for every x pattern, x / c and x * c' have equal bits, x * 2 equals x + x, and c' is 1/c for c = +-2^k.
func xaAirOptKbF64StIdentP(xs any, c any, rc any) any {
	if (xs == nil) {
		return true
	} else {
		x := xaAirOptKbF64OfBits(alHead(xs))
		cv := xaAirOptKbF64OfBits(c)
		rv := xaAirOptKbF64OfBits(rc)
		return alAnd(
			(xaBeA64F64ToBits((x / cv)) == xaBeA64F64ToBits((x * rv))),
			func() any {
				return alAnd(
					(xaBeA64F64ToBits((x * f64(2))) == xaBeA64F64ToBits((x + x))),
					func() any {
						return xaAirOptKbF64StIdentP(alTail(xs), c, rc)
					},
				)
			},
		)
	}
}

// True when every exponent k of ks (and -k) has a reciprocal pattern 2^-k that also satisfies the identities.
func xaAirOptKbF64StRecipP(ks any, neg any) any {
	if (ks == nil) {
		return true
	} else {
		c := xaAirOptKbF64StPow2(alHead(ks), neg)
		rc := xaAirOptKbF64RecipPow2(c)
		return alAnd(
			(!(rc == nil)),
			func() any {
				return alAnd(
					(rc == xaAirOptKbF64StPow2(alWrap((0 - alHead(ks))), neg)),
					func() any {
						return alAnd(
							xaAirOptKbF64StIdentP(xaAirOptKbF64StPats(), c, rc),
							func() any {
								return xaAirOptKbF64StRecipP(alTail(ks), neg)
							},
						)
					},
				)
			},
		)
	}
}

// Fixture functions of the f64 folding self-test: reducible and irreducible divisions, doubling, constant folds
// (finite, subnormal, overflowing, signed-zero) and NaN-producing operations that must stay, and a folded compare.
func xaAirOptKbF64StSrc() any {
	return alCat("(air-module kbf_st\n", "  (func kbf_div ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (q1 f64) (l.fdiv x c2))\n", "      (= (cq f64) (l.bitcast (type f64) (i -4625196817309499392)))\n", "      (= (q2 f64) (l.fdiv q1 cq))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (q3 f64) (l.fdiv q2 c3))\n", "      (= (cb f64) (l.bitcast (type f64) (i 9214364837600034816)))\n", "      (= (q4 f64) (l.fdiv q3 cb))\n", "      (= (cs f64) (l.bitcast (type f64) (i 2251799813685248)))\n", "      (= (q5 f64) (l.fdiv q4 cs))\n", "      (= (cz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (q6 f64) (l.fdiv q5 cz))\n", "      (= (q7 f64) (l.fdiv c2 q6))\n", "      (ret q7)))\n", "  (func kbf_mul ((x f64)) -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ((x f64))\n", "      (= (c2 f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (m1 f64) (l.fmul x c2))\n", "      (= (m2 f64) (l.fmul c2 m1))\n", "      (= (c3 f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (m3 f64) (l.fmul m2 c3))\n", "      (ret m3)))\n", "  (func kbf_fold () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (c f64) (l.bitcast (type f64) (i 4613937818241073152)))\n", "      (= (p f64) (l.fmul b c))\n", "      (= (s f64) (l.fadd a p))\n", "      (= (o1 f64) (l.bitcast (type f64) (i 4591870180066957722)))\n", "      (= (o2 f64) (l.bitcast (type f64) (i 4596373779694328218)))\n", "      (= (o3 f64) (l.fadd o1 o2))\n", "      (= (g f64) (l.bitcast (type f64) (i 4612248968380809216)))\n", "      (= (sq f64) (l.fsqrt g))\n", "      (= (d f64) (l.fdiv s sq))\n", "      (= (e f64) (l.fsub d o3))\n", "      (ret e)))\n", "  (func kbf_edge () -> (f64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (mn f64) (l.bitcast (type f64) (i 4503599627370496)))\n", "      (= (c4 f64) (l.bitcast (type f64) (i 4616189618054758400)))\n", "      (= (sn f64) (l.fdiv mn c4))\n", "      (= (h f64) (l.bitcast (type f64) (i 9094988921128908188)))\n", "      (= (ov f64) (l.fmul h h))\n", "      (= (nz f64) (l.bitcast (type f64) (i -9223372036854775808)))\n", "      (= (zz f64) (l.fadd nz nz))\n", "      (= (z f64) (l.bitcast (type f64) (i 0)))\n", "      (= (nn f64) (l.fdiv z z))\n", "      (= (iv f64) (l.bitcast (type f64) (i 9218868437227405312)))\n", "      (= (ni f64) (l.fsub iv iv))\n", "      (= (m1 f64) (l.bitcast (type f64) (i -4616189618054758400)))\n", "      (= (sr f64) (l.fsqrt m1))\n", "      (= (qn f64) (l.bitcast (type f64) (i 9221120237041090561)))\n", "      (= (pn f64) (l.fadd qn z))\n", "      (= (t1 f64) (l.fadd sn ov))\n", "      (= (t2 f64) (l.fadd t1 zz))\n", "      (= (t3 f64) (l.fadd t2 nn))\n", "      (= (t4 f64) (l.fadd t3 ni))\n", "      (= (t5 f64) (l.fadd t4 sr))\n", "      (= (t6 f64) (l.fadd t5 pn))\n", "      (ret t6)))\n", "  (func kbf_cmp () -> (i64)\n", "    (attrs loop-opt)\n", "    (block entry ()\n", "      (= (a f64) (l.bitcast (type f64) (i 4609434218613702656)))\n", "      (= (b f64) (l.bitcast (type f64) (i 4611686018427387904)))\n", "      (= (k1 b1) (l.fcmp (sym olt) a b))\n", "      (= (k2 b1) (l.fcmp (sym oge) a b))\n", "      (= (one i64) (l.add (i 1) (i 0)))\n", "      (= (two i64) (l.add (i 2) (i 0)))\n", "      (br k1 yes no))\n", "    (block yes () (ret one))\n", "    (block no () (ret two))))\n")
}

// Number of instructions of function fname in module m whose op is op, after xa-air-opt-kb-f64-fn.
func xaAirOptKbF64StOps(m any, fname any, op any) int64 {
	fn := xaAirOptLicmStFindFn(m, fname)
	if (fn == nil) {
		return -1
	} else {
		bs := xaAirFnBlocks(fn)
		return xaAirOptKbStCountOp(bs, 0, alLen(bs), op, 0)
	}
}

// Constant pattern now defining dn in function fname of module m, or nil when dn is not an `f64` constant.
func xaAirOptKbF64StBits(m any, fname any, dn any) any {
	ins := xaAirOptKbStDef(m, fname, dn)
	if (ins == nil) {
		return nil
	} else {
		return xaAirOptKbF64ConstOf(ins, alStr(xaAirInstOp(ins)))
	}
}

// True when an instruction of function fname multiplies by an `f64` constant of pattern bits.
func xaAirOptKbF64StMulByP(m any, fname any, bits any) any {
	fn := xaAirOptLicmStFindFn(m, fname)
	return alAnd(
		(!(fn == nil)),
		func() any {
			return xaAirOptKbF64StMulInstsP(xaAirBlkInsts(alVecRef(xaAirFnBlocks(fn), 0)), 0, m, fname, bits)
		},
	)
}

// xa-air-opt-kb-f64-st-mul-by-p over insts[i..].
func xaAirOptKbF64StMulInstsP(insts []any, i int64, m any, fname any, bits any) any {
	if (i >= alLen(insts)) {
		return nil
	} else if (alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "l.fmul") &&
		alTruthy(func() any {
			a1 := nth(1, xaAirInstArgs(alVecRef(insts, i)))
			return (alEq(xaAirVOpTag(a1), alSym("var")) &&
				alEqual(xaAirOptKbF64StBits(m, fname, xaAirVOpArg1(a1)), bits))
		}())) {
		return true
	} else {
		return xaAirOptKbF64StMulInstsP(insts, alWrap((i + 1)), m, fname, bits)
	}
}

// f64 folding self-test: exact pattern decoding, the reciprocal rule and its identities on the host's own IEEE-754
// arithmetic (signed zeros, subnormals, DBL_MAX and infinities included), and the fixture's rewrites. Returns the
// failing check names.
func xaAirOptKbF64Selftest() any {
	pr := xaAirParseStr(xaAirOptKbF64StSrc())
	m0 := func() any { if alTruthy(xaAirErrP(pr)) { return nil }; return alTail(pr) }()
	m := func() any {
		if (m0 == nil) {
			return nil
		} else {
			return xaAirMkMod(
				xaAirModName(m0),
				xaAirModData(m0),
				xaAirOptKbF64StFns(xaAirModFuncs(m0), nil),
				xaAirModAttrs(m0),
			)
		}
	}()
	ks := []any{1, 2, 3, 100, 1022, 0}
	if (m == nil) {
		return []any{"kbf-parse"}
	} else {
		return xaAirOptLicmStFails(
			[]any{
				xaAirOptKbStCheck((xaAirOptKbF64StRt(xaAirOptKbF64StPats()) == nil), "kbf-roundtrip"),
				xaAirOptKbStCheck(xaAirOptKbF64StNanP(xaAirOptKbF64StNans()), "kbf-nan-no-decode"),
				xaAirOptKbStCheck(
					alAnd(
						xaAirOptKbF64StRecipP(ks, nil),
						func() any {
							return alAnd(
								xaAirOptKbF64StRecipP(ks, true),
								func() any {
									return alAnd(
										xaAirOptKbF64StRecipP([]any{-1, -3, -100, -1022}, nil),
										func() any {
											return xaAirOptKbF64StRecipP([]any{-1, -3, -100, -1022}, true)
										},
									)
								},
							)
						},
					),
					"kbf-recip-identities",
				),
				xaAirOptKbStCheck(
					((xaAirOptKbF64RecipPow2(9214364837600034816) == nil) &&
						(xaAirOptKbF64RecipPow2(2251799813685248) == nil) &&
						(xaAirOptKbF64RecipPow2(4613937818241073152) == nil) &&
						(xaAirOptKbF64RecipPow2(-9223372036854775808) == nil) &&
						(xaAirOptKbF64RecipPow2(9218868437227405312) == nil)),
					"kbf-recip-rejects",
				),
				xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(m0)) == nil)), "kbf-fixture-verify"),
				xaAirOptKbStCheck((!(alHead(xaAirVerifyMod(m)) == nil)), "kbf-out-verify"),
				xaAirOptKbStCheck(
					alAnd(
						(xaAirOptKbF64StOps(m, "kbf_div", "l.fdiv") == 5),
						func() any {
							return alAnd(
								(xaAirOptKbF64StOps(m, "kbf_div", "l.fmul") == 2),
								func() any {
									return alAnd(
										xaAirOptKbF64StMulByP(m, "kbf_div", 4602678819172646912),
										func() any {
											return xaAirOptKbF64StMulByP(m, "kbf_div", -4607182418800017408)
										},
									)
								},
							)
						},
					),
					"kbf-div-pow2",
				),
				xaAirOptKbStCheck(
					((xaAirOptKbF64StOps(m, "kbf_mul", "l.fadd") == 2) &&
						(xaAirOptKbF64StOps(m, "kbf_mul", "l.fmul") == 1)),
					"kbf-mul2-add",
				),
				xaAirOptKbStCheck(
					(alEqual(xaAirOptKbF64StBits(m, "kbf_fold", "s"), 4620130267728707584) &&
						alEqual(xaAirOptKbF64StBits(m, "kbf_fold", "o3"), 4599075939470750516) &&
						alEqual(xaAirOptKbF64StBits(m, "kbf_fold", "sq"), 4609434218613702656) &&
						alEqual(xaAirOptKbF64StBits(m, "kbf_fold", "e"), 4616977747989548237)),
					"kbf-fold-chain",
				),
				xaAirOptKbStCheck(
					(alEqual(xaAirOptKbF64StBits(m, "kbf_edge", "sn"), 1125899906842624) &&
						alEqual(xaAirOptKbF64StBits(m, "kbf_edge", "ov"), 9218868437227405312) &&
						alEqual(xaAirOptKbF64StBits(m, "kbf_edge", "zz"), -9223372036854775808) &&
						(xaAirOptKbF64StBits(m, "kbf_edge", "nn") == nil) &&
						(xaAirOptKbF64StBits(m, "kbf_edge", "ni") == nil) &&
						(xaAirOptKbF64StBits(m, "kbf_edge", "sr") == nil) &&
						(xaAirOptKbF64StBits(m, "kbf_edge", "pn") == nil)),
					"kbf-fold-edges",
				),
				xaAirOptKbStCheck(
					alAnd(
						xaAirOptKbStFoldedP(m, "kbf_cmp", "k1"),
						func() any {
							return xaAirOptKbStFoldedP(m, "kbf_cmp", "k2")
						},
					),
					"kbf-fcmp-fold",
				),
			},
			nil,
		)
	}
}

// xa-air-opt-kb-f64-fn over a function list.
func xaAirOptKbF64StFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirOptKbF64StFns(alTail(fns), alCons(xaAirOptKbF64Fn(alHead(fns)), acc))
	}
}

// Key of the struct shape proof list of SSA value `v` in the known-struct map.
func xaAirOptKbSpKey(v any) any {
	return alCat(v, " sp")
}

// Known-struct map (FBIP slot 2) of lowering state `st`, or nil.
func xaAirOptKbSpKm(st any) any {
	return xaAirLNthOrNil(xaAirLStFbip(st), 2)
}

// Store `val` under key `k` of the known-struct map of `st`.
func xaAirOptKbSpPut(k any, val any, st any) any {
	return xaAirLStSetFbipAt(st, 2, xaSbPut(k, val, xaAirOptKbSpKm(st)))
}

// First `n` elements of list `xs` (prepended to `acc` in reverse, then restored).
func xaAirOptKbSpTake(xs any, n int64, acc any) any {
	if ((!pairp(xs)) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xaAirOptKbSpTake(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Record proof `(kind nf tag c f)` for SSA value `v`, keeping its 8 newest proofs.
func xaAirOptKbSpAdd(v any, kind any, nf any, tag any, c any, f any, st any) any {
	if ((!stringp(v)) || (!numberp(nf)) || (!stringp(tag))) {
		return st
	} else {
		old := xaSbGetVal(xaAirOptKbSpKey(v), xaAirOptKbSpKm(st))
		return xaAirOptKbSpPut(
			xaAirOptKbSpKey(v),
			alCons([]any{kind, nf, tag, c, f}, xaAirOptKbSpTake(old, 7, nil)),
			st,
		)
	}
}

// True when the string `s` is a member of list `xs`.
func xaAirOptKbSpMemP(s any, xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xaAirOptKbSpMemP(s, alTail(xs))
	}
}

// Block names the `blk-ref` operands of `args` name, directly or one level down (`sw-arm`), prepended to `acc`.
func xaAirOptKbSpRefs(args any, acc any) any {
	if (!pairp(args)) {
		return acc
	} else {
		a := alHead(args)
		return xaAirOptKbSpRefs(
			alTail(args),
			func() any {
				if (!pairp(a)) {
					return acc
				} else if alEq(alHead(a), alSym("blk-ref")) {
					if stringp(nth(1, a)) {
						return alCons(nth(1, a), acc)
					} else {
						return acc
					}
				} else {
					return xaAirOptKbSpRefs1(a, acc)
				}
			}(),
		)
	}
}

// Block names of the `blk-ref` elements of the operand list `xs`, prepended to `acc`.
func xaAirOptKbSpRefs1(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (pairp(alHead(xs)) && alEq(alHead(alHead(xs)), alSym("blk-ref")) && stringp(nth(1, alHead(xs)))) {
		return xaAirOptKbSpRefs1(alTail(xs), alCons(nth(1, alHead(xs)), acc))
	} else {
		return xaAirOptKbSpRefs1(alTail(xs), acc)
	}
}

// Successor names of a finished block `(name params insts term attrs)`: its terminator's and instructions' block refs.
func xaAirOptKbSpSuccs(fblk any) any {
	term := nth(3, fblk)
	return xaAirOptKbSpInstRefs(
		nth(2, fblk),
		func() any { if (!(term == nil)) { return xaAirOptKbSpRefs(xaAirTermArgs(term), nil) }; return nil }(),
	)
}

// Block refs of every instruction operand list in `insts`, prepended to `acc`.
func xaAirOptKbSpInstRefs(insts any, acc any) any {
	if (!pairp(insts)) {
		return acc
	} else {
		return xaAirOptKbSpInstRefs(alTail(insts), xaAirOptKbSpRefs(xaAirInstArgs(alHead(insts)), acc))
	}
}

// Add block `name` as a predecessor of every name in `ss` in map `pm`.
func xaAirOptKbSpAddPreds(ss any, name any, pm any) any {
	if (!pairp(ss)) {
		return pm
	} else {
		return xaAirOptKbSpAddPreds(
			alTail(ss),
			name,
			alPut(pm, alHead(ss), alCons(name, alGet(pm, alHead(ss)))),
		)
	}
}

// Fold finished blocks `fbs` into `(pm . hm)`: predecessor map and handler-block set.
func xaAirOptKbSpCfgAdd(fbs any, pm any, hm any) any {
	if (!pairp(fbs)) {
		return alCons(pm, hm)
	} else {
		fb := alHead(fbs)
		return xaAirOptKbSpCfgAdd(
			alTail(fbs),
			xaAirOptKbSpAddPreds(xaAirOptKbSpSuccs(fb), alHead(fb), pm),
			func() any { if alTruthy(xaAirOptKbSpMemP("handler", nth(4, fb))) { return alPut(hm, alHead(fb), true) }; return hm }(),
		)
	}
}

// Blocks of the finished-block list `fbs` in front of the cell `head`, and whether `head` was reached: `(hit . new)`.
func xaAirOptKbSpNewBlks(fbs any, head any, acc any) any {
	if alEq(fbs, head) {
		return alCons(true, acc)
	} else if (!pairp(fbs)) {
		return alCons(nil, acc)
	} else {
		return xaAirOptKbSpNewBlks(alTail(fbs), head, alCons(alHead(fbs), acc))
	}
}

// CFG summary `(head pm hm)` of the finished blocks of `st`, extended from the cached one: `(cfg . st)`.
func xaAirOptKbSpCfg(st any) any {
	fbs := xaAirLStFblks(st)
	c := xaSbGetVal(" sp-cfg", xaAirOptKbSpKm(st))
	if (pairp(c) && alEq(alHead(c), fbs)) {
		return alCons(c, st)
	} else {
		nw := xaAirOptKbSpNewBlks(fbs, func() any { if pairp(c) { return alHead(c) }; return nil }(), nil)
		keep := alAnd(pairp(c), func() any { return alHead(nw) })
		r := xaAirOptKbSpCfgAdd(
			alTail(nw),
			func() any { if alTruthy(keep) { return nth(1, c) }; return map[any]any{} }(),
			func() any { if alTruthy(keep) { return nth(2, c) }; return map[any]any{} }(),
		)
		nc := []any{fbs, alHead(r), alTail(r)}
		return alCons(nc, xaAirOptKbSpPut(" sp-cfg", nc, st))
	}
}

// Push the names `ps` onto worklist `wl`, skipping `skip`.
func xaAirOptKbSpPush(ps any, skip any, wl any) any {
	if (!pairp(ps)) {
		return wl
	} else if alEqual(alHead(ps), skip) {
		return xaAirOptKbSpPush(alTail(ps), skip, wl)
	} else {
		return xaAirOptKbSpPush(alTail(ps), skip, alCons(alHead(ps), wl))
	}
}

// Backward walk from worklist `wl`: true when every path from `entry` into it crosses the edge `c -> f` (any edge
// into `f` when `c` is nil); fails on `entry`, a handler, a block without predecessors or exhausted fuel.
func xaAirOptKbSpWalk(wl any, vis any, c any, f any, pm any, hm any, fuel int64) any {
	if (!pairp(wl)) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		x := alHead(wl)
		if alHas(vis, x) {
			return xaAirOptKbSpWalk(alTail(wl), vis, c, f, pm, hm, fuel)
		} else if alHas(hm, x) {
			return nil
		} else if alEqual(x, f) {
			return xaAirOptKbSpWalk(
				func() any { if (c == nil) { return alTail(wl) }; return xaAirOptKbSpPush(alGet(pm, x), c, alTail(wl)) }(),
				alPut(vis, x, true),
				c,
				f,
				pm,
				hm,
				alWrap((fuel - 1)),
			)
		} else if alEqual(x, "entry") {
			return nil
		} else if (!(pairp(alGet(pm, x)))) {
			return nil
		} else {
			return xaAirOptKbSpWalk(
				xaAirOptKbSpPush(alGet(pm, x), nil, alTail(wl)),
				alPut(vis, x, true),
				c,
				f,
				pm,
				hm,
				alWrap((fuel - 1)),
			)
		}
	}
}

// Whether proof scope `c`/`f` covers the open block of `st`: `(bool . st)`.
func xaAirOptKbSpDomP(c any, f any, st any) any {
	b := xaAirLStBname(st)
	if alEq(c, alSym("all")) {
		return alCons(true, st)
	} else if ((!stringp(b)) || (!stringp(f)) || alTruthy(xaAirOptKbSpMemP("handler", xaAirLStBattrs(st)))) {
		return alCons(nil, st)
	} else if ((c == nil) && alEqual(b, f)) {
		return alCons(true, st)
	} else {
		cr := xaAirOptKbSpCfg(st)
		return alCons(xaAirOptKbSpWalk([]any{b}, map[any]any{}, c, f, nth(1, alHead(cr)), nth(2, alHead(cr)), 256), alTail(cr))
	}
}

// First proof in `ps` of kind `kind` (and shape `nf`/`tag` unless `nf` is nil) covering the open block: `(p . st)`.
func xaAirOptKbSpFindLoop(ps any, kind any, nf any, tag any, st any) any {
	if (!pairp(ps)) {
		return alCons(nil, st)
	} else {
		p := alHead(ps)
		if (alEq(alHead(p), kind) && ((nf == nil) || (alEqual(nth(1, p), nf) && alEqual(nth(2, p), tag)))) {
			dr := xaAirOptKbSpDomP(nth(3, p), nth(4, p), st)
			if alTruthy(alHead(dr)) {
				return alCons(p, alTail(dr))
			} else {
				return xaAirOptKbSpFindLoop(alTail(ps), kind, nf, tag, alTail(dr))
			}
		} else {
			return xaAirOptKbSpFindLoop(alTail(ps), kind, nf, tag, st)
		}
	}
}

// First proof of SSA value `v` of kind `kind` covering the open block, as `(proof-or-nil . st)`.
func xaAirOptKbSpFind(v any, kind any, nf any, tag any, st any) any {
	if stringp(v) {
		return xaAirOptKbSpFindLoop(xaSbGetVal(xaAirOptKbSpKey(v), xaAirOptKbSpKm(st)), kind, nf, tag, st)
	} else {
		return alCons(nil, st)
	}
}

// `(nf . tag)` of a nullable exact boxed struct guard descriptor `(opt (struct nf tag))`, else nil.
func xaAirOptKbSpOptStruct(gk any) any {
	if (pairp(gk) && alEq(alHead(gk), alSym("opt"))) {
		d := xaAirLGkOptInner(gk)
		if (pairp(d) && alEq(alHead(d), alSym("struct")) && numberp(nth(1, d)) && stringp(nth(2, d))) {
			return alCons(nth(1, d), nth(2, d))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// `xa-air-l-finish-args` for a planned call: a covering `st` proof proves an -O2 accessor's argument (a temporary
// `xa-air-l-sacc-key` entry), and an `sp-call` frame records the proofs the returning call yields.
func xaAirOptKbSpCall(ctag any, cdata any, vnames any, env any, kstk any, st any) any {
	cf := alEq(ctag, alSym("call-fn"))
	sacc := func() any { if alTruthy(cf) { return xaAirLNthOrNil(cdata, 8) }; return nil }()
	obj := func() any { if (pairp(sacc) && pairp(vnames) && (alTail(vnames) == nil) && stringp(alHead(vnames))) { return alHead(vnames) }; return nil }()
	rgs := func() any { if alTruthy(cf) { return xaAirLNthOrNil(cdata, 5) }; return nil }()
	og := func() any { if (pairp(rgs) && (alTail(rgs) == nil)) { return xaAirOptKbSpOptStruct(alHead(rgs)) }; return nil }()
	if ((obj == nil) && (og == nil)) {
		return xaAirLFinishArgs(ctag, cdata, vnames, env, kstk, st)
	} else {
		nf := func() any { if (obj == nil) { return nil }; return nth(1, sacc) }()
		tag := func() any { if (obj == nil) { return nil }; return nth(2, sacc) }()
		pr := func() any { if ((obj == nil) || alTruthy(xaAirLSaccProvenP(obj, nf, tag, st))) { return alCons(nil, st) }; return xaAirOptKbSpFind(obj, alSym("st"), nf, tag, st) }()
		tmp := (!(alHead(pr) == nil))
		k := func() any { if (obj == nil) { return nil }; return xaAirLSaccKey(obj) }()
		prev := func() any { if alTruthy(tmp) { return xaSbGetVal(k, xaAirOptKbSpKm(st)) }; return nil }()
		st1 := func() any { if alTruthy(tmp) { return xaAirOptKbSpPut(k, alCons(nf, tag), alTail(pr)) }; return alTail(pr) }()
		return xaAirLFinishArgs(
			ctag,
			cdata,
			vnames,
			env,
			alCons([]any{alSym("sp-call"), obj, nf, tag, tmp, og, prev}, kstk),
			st1,
		)
	}
}

// Resume after a call planned by xa-air-opt-kb-sp-call: drop its temporary accessor proof, then record that the
// accessor's argument is its struct where the call returned and that a `(? S)` guarded result is nil or an `S`.
func xaAirOptKbSpCallDone(vres any, fr any, rem any, st any) any {
	obj := nth(1, fr)
	og := nth(5, fr)
	st1 := func() any { if alTruthy(nth(4, fr)) { return xaAirOptKbSpPut(xaAirLSaccKey(obj), nth(6, fr), st) }; return st }()
	b := xaAirLStBname(st1)
	ok := (alEq(alHead(vres), alSym("ok")) && stringp(b))
	st2 := func() any { if (alTruthy(ok) && stringp(obj)) { return xaAirOptKbSpAdd(obj, alSym("st"), nth(2, fr), nth(3, fr), nil, b, st1) }; return st1 }()
	st3 := func() any { if (alTruthy(ok) && pairp(og)) { return xaAirOptKbSpAdd(nth(1, vres), alSym("ost"), alHead(og), alTail(og), alSym("all"), nil, st2) }; return st2 }()
	return xaAirLCont(vres, rem, st3)
}

// Before the branch on `(h.null? v)` closes the open block: a covering `ost` proof of `v` becomes an `st` proof on
// the edge to the non-nil target `nn-b` (none when both targets coincide).
func xaAirOptKbSpNarrow(v any, nnB any, nilB any, st any) any {
	if ((!stringp(v)) ||
		alEqual(nnB, nilB) ||
		(!stringp(xaAirLStBname(st))) ||
		(xaSbGetVal(xaAirOptKbSpKey(v), xaAirOptKbSpKm(st)) == nil)) {
		return st
	} else {
		pr := xaAirOptKbSpFind(v, alSym("ost"), nil, nil, st)
		if (alHead(pr) == nil) {
			return alTail(pr)
		} else {
			return xaAirOptKbSpAdd(
				v,
				alSym("st"),
				nth(1, alHead(pr)),
				nth(2, alHead(pr)),
				xaAirLStBname(st),
				nnB,
				alTail(pr),
			)
		}
	}
}

// `(nf . tag)` when `e` is the synthesized boxed struct shape test `(and (__xa_plain_vec_p p) (__xa_b_fx=
// (__xa_b_vec-len p) K) (__xa_b_eq (__xa_b_vec-ref p 0) (quote TAG)))` of symbol `p` (nf = K - 1), else nil.
func xaAirOptKbSpShape(e any, p any) any {
	if (alTruthy(xaAirProperListP(e)) && (xaListLen(e) == 4) && alEq(alHead(e), alSym("and"))) {
		a := nth(1, e)
		b := nth(2, e)
		c := nth(3, e)
		if (alEqual(a, []any{alSym("__xa_plain_vec_p"), p}) &&
			alTruthy(xaAirProperListP(b)) &&
			(xaListLen(b) == 3) &&
			alEq(alHead(b), alSym("__xa_b_fx=")) &&
			alEqual(nth(1, b), []any{alSym("__xa_b_vec-len"), p}) &&
			numberp(nth(2, b)) &&
			(!(f64p(nth(2, b)))) &&
			(nth(2, b) >= 1) &&
			alTruthy(xaAirProperListP(c)) &&
			(xaListLen(c) == 3) &&
			alEq(alHead(c), alSym("__xa_b_eq")) &&
			alEqual(nth(1, c), []any{alSym("__xa_b_vec-ref"), p, 0}) &&
			alTruthy(xaAirProperListP(nth(2, c))) &&
			(xaListLen(nth(2, c)) == 2) &&
			alEq(alHead(nth(2, c)), alSym("quote")) &&
			symbolp(nth(1, nth(2, c))) &&
			(!(nth(1, nth(2, c)) == nil))) {
			return alCons(alWrap((nth(2, b) - 1)), alStr(nth(1, nth(2, c))))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Record the shape proof an `if` test `tst` gives its then block `thn-b`: `(or (__xa_b_null p) SHAPE)` proves the
// value of symbol `p` nil or the struct (`ost`), `SHAPE` alone proves the struct (`st`).
func xaAirOptKbSpGuard(tst any, env any, thnB any, st any) any {
	orp := alAnd(
		xaAirProperListP(tst),
		func() any {
			return alAnd(
				(xaListLen(tst) == 3),
				func() any {
					return alAnd(
						alEq(alHead(tst), alSym("or")),
						func() any {
							return alAnd(
								xaAirProperListP(nth(1, tst)),
								func() any {
									return ((xaListLen(nth(1, tst)) == 2) && alEq(alHead(nth(1, tst)), alSym("__xa_b_null")))
								},
							)
						},
					)
				},
			)
		},
	)
	p := func() any {
		if alTruthy(orp) {
			return nth(1, nth(1, tst))
		} else if (alTruthy(xaAirProperListP(tst)) && (xaListLen(tst) == 4) && pairp(nth(1, tst))) {
			return nth(1, nth(1, tst))
		} else {
			return nil
		}
	}()
	s := func() any { if (symbolp(p) && (!(p == nil)) && (!(alEq(p, true)))) { return xaAirOptKbSpShape(func() any { if alTruthy(orp) { return nth(2, tst) }; return tst }(), p) }; return nil }()
	v := func() any { if (s == nil) { return nil }; return xaSbGetVal(alStr(p), env) }()
	if stringp(v) {
		return xaAirOptKbSpAdd(
			v,
			func() any { if alTruthy(orp) { return alSym("ost") }; return alSym("st") }(),
			alHead(s),
			alTail(s),
			nil,
			thnB,
			st,
		)
	} else {
		return st
	}
}

// True when `op` is a 100% pure, non-memory, non-trapping AIR-L op safe to sink down the dominator tree.
// local
func xaAirCsPureOpP(op any) any {
	n := alLen(op)
	if (n < 4) {
		return nil
	} else {
		c0 := alAt(op, 0)
		c2 := alAt(op, 2)
		if (c0 == 104) {
			return alEqual(op, "h.const")
		} else if (!((c0 == 108) && (alAt(op, 1) == 46))) {
			return nil
		} else if (c2 == 97) {
			return (alEqual(op, "l.add") || alEqual(op, "l.and"))
		} else if (c2 == 101) {
			return alEqual(op, "l.eq")
		} else if (c2 == 102) {
			return alEqual(op, "l.fix.word")
		} else if (c2 == 103) {
			return (alEqual(op, "l.gt") || alEqual(op, "l.ge"))
		} else if (c2 == 108) {
			return (alEqual(op, "l.lt") || alEqual(op, "l.le"))
		} else if (c2 == 110) {
			return (alEqual(op, "l.ne") || alEqual(op, "l.neg") || alEqual(op, "l.not"))
		} else if (c2 == 111) {
			return alEqual(op, "l.or")
		} else if (c2 == 115) {
			return (alEqual(op, "l.shl") ||
				alEqual(op, "l.sar") ||
				alEqual(op, "l.shr") ||
				alEqual(op, "l.sub") ||
				alEqual(op, "l.sext"))
		} else if (c2 == 116) {
			return alEqual(op, "l.trunc")
		} else if (c2 == 117) {
			return (alEqual(op, "l.ult") || alEqual(op, "l.ule") || alEqual(op, "l.ugt") || alEqual(op, "l.uge"))
		} else if (c2 == 118) {
			return alEqual(op, "l.val.bits")
		} else if (c2 == 120) {
			return alEqual(op, "l.xor")
		} else if (c2 == 122) {
			return alEqual(op, "l.zext")
		} else {
			return nil
		}
	}
}

// Count `'var` operands in `ops`.
// local
func xaAirCsVarCnt(ops any, acc int64) any {
	if (ops == nil) {
		return acc
	} else if alEq(xaAirVOpTag(alHead(ops)), alSym("var")) {
		return xaAirCsVarCnt(alTail(ops), alWrap((acc + 1)))
	} else {
		return xaAirCsVarCnt(alTail(ops), acc)
	}
}

// Update `ub-m` (`var -> (map blk-id -> count)`) adding `delta` (`+1` or `-1`) at block `b` for each `'var` in `ops`.
// local
func xaAirCsAddOps(ops any, b int64, delta int64, ubM any) any {
	if (ops == nil) {
		return ubM
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("var")) {
			vn := xaAirVOpArg1(op)
			bm0 := alGet(ubM, vn)
			bm := func() any { if (bm0 == nil) { return map[any]any{} }; return bm0 }()
			c0 := func() any {
				v := alGet(bm, b)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}()
			c1 := alWrap((c0 + delta))
			bm1 := func() any { if (c1 <= 0) { return alDel(bm, b) }; return alPut(bm, b, c1) }()
			return xaAirCsAddOps(alTail(ops), b, delta, alPut(ubM, vn, bm1))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirCsAddOps(xaAppendFast(nth(2, op), alTail(ops)), b, delta, ubM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirCsAddOps(alCons(nth(2, op), alTail(ops)), b, delta, ubM)
		} else {
			return xaAirCsAddOps(alTail(ops), b, delta, ubM)
		}
	}
}

// Build initial `ub-m` across all blocks in `rpo`.
// local
func xaAirCsBuildUb(rpo any, blocks []any, ubM any) any {
	if (rpo == nil) {
		return ubM
	} else {
		b := alHead(rpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		m1 := xaAirCsBuildUbIs(iv, 0, alLen(iv), b, ubM)
		tm := xaAirBlkTerm(blk)
		m2 := func() any { if (tm == nil) { return m1 }; return xaAirCsAddOps(xaAirTermArgs(tm), b, 1, m1) }()
		return xaAirCsBuildUb(alTail(rpo), blocks, m2)
	}
}

// Records per-block operand use counts from instruction vector `iv` into `ub-m`.
// local
func xaAirCsBuildUbIs(iv []any, i int64, n int64, b int64, ubM any) any {
	if (i >= n) {
		return ubM
	} else {
		return xaAirCsBuildUbIs(
			iv,
			alWrap((i + 1)),
			n,
			b,
			xaAirCsAddOps(xaAirInstArgs(alVecRef(iv, i)), b, 1, ubM),
		)
	}
}

// Collect natural-loop back-edge sources grouped by header block ID `h -> (list u ...)`.
// local
func xaAirCsBackEdges(rpo any, blocks []any, blkidx any, idom any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		u := alHead(rpo)
		tm := xaAirBlkTerm(alVecRef(blocks, u))
		acc1 := func() any { if (tm == nil) { return acc }; return xaAirCsBeOps(xaAirTermArgs(tm), u, blkidx, idom, acc) }()
		return xaAirCsBackEdges(alTail(rpo), blocks, blkidx, idom, acc1)
	}
}

// Collects retreating back-edges `b -> h` from terminator operands `ops` using dominator relation `idom`.
// local
func xaAirCsBeOps(ops any, u int64, blkidx any, idom any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		if alEq(tg, alSym("blk-ref")) {
			h := alGet(blkidx, alStr(xaAirVOpArg1(op)))
			return xaAirCsBeOps(
				alTail(ops),
				u,
				blkidx,
				idom,
				func() any { if ((!(h == nil)) && alTruthy(xaAirVDomP(h, u, idom))) { return alPut(acc, h, alCons(u, alGet(acc, h))) }; return acc }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirCsBeOps(alCons(nth(2, op), alTail(ops)), u, blkidx, idom, acc)
		} else {
			return xaAirCsBeOps(alTail(ops), u, blkidx, idom, acc)
		}
	}
}

// Compute exact natural-loop nesting depth per block ID from header -> back-edge-srcs map `be-m`.
// local
func xaAirCsLoopDepths(hdrs any, beM any, predsM any, dm any) any {
	if (hdrs == nil) {
		return dm
	} else {
		h := alHead(hdrs)
		body := xaAirCsLoopBfs(alGet(beM, h), h, predsM, alPut(map[any]any{}, h, true))
		return xaAirCsLoopDepths(alTail(hdrs), beM, predsM, xaAirCsIncDepth(mapKeys(body), dm))
	}
}

// Computes the natural-loop block set of header `h` by reverse BFS from its back-edge sources.
// local
func xaAirCsLoopBfs(wl any, h int64, predsM any, seen any) any {
	if (wl == nil) {
		return seen
	} else {
		x := alHead(wl)
		if alHas(seen, x) {
			return xaAirCsLoopBfs(alTail(wl), h, predsM, seen)
		} else {
			return xaAirCsLoopBfs(xaAppendFast(alGet(predsM, x), alTail(wl)), h, predsM, alPut(seen, x, true))
		}
	}
}

// Increments loop nesting depth in `dm` for every block in one natural loop body.
// local
func xaAirCsIncDepth(ks any, dm any) any {
	if (ks == nil) {
		return dm
	} else {
		k := alHead(ks)
		return xaAirCsIncDepth(
			alTail(ks),
			alPut(dm, k, alWrap((func() any {
				v := alGet(dm, k)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}() + 1))),
		)
	}
}

// Dominator-tree LCA of block IDs `a` and `b` using `idom` and `rpo-pos`.
// local
func xaAirCsLca2(a int64, b int64, idom any, rpoPos any) any {
	if (a == b) {
		return a
	} else if (alGet(rpoPos, a) > alGet(rpoPos, b)) {
		return xaAirCsLca2(alGet(idom, a), b, idom, rpoPos)
	} else {
		return xaAirCsLca2(a, alGet(idom, b), idom, rpoPos)
	}
}

// Computes the dominator-tree LCA of a non-empty list of user block ids.
// local
func xaAirCsLcaList(bs any, cur any, idom any, rpoPos any) any {
	if (bs == nil) {
		return cur
	} else {
		return xaAirCsLcaList(alTail(bs), xaAirCsLca2(cur, alHead(bs), idom, rpoPos), idom, rpoPos)
	}
}

// Sink pure instructions in reverse-RPO + reverse-inst order down to their dominator-tree LCA target `T`.
// True when `iv` contains a `call.rt` to `rt_fbip_*_vec_set` (never sink into PTW vector-set fallback blocks before PTW runs!).
// local
func xaAirCsHasFbipP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(iv, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		if (alEqual(op, "call.rt") &&
			pairp(as) &&
			alEq(xaAirVOpTag(alHead(as)), alSym("imm-sym")) &&
			alTruthy(func() any {
				rn := alStr(xaAirVOpArg1(alHead(as)))
				return (alEqual(rn, "rt_fbip_i32_vec_set") ||
					alEqual(rn, "rt_fbip_i64_vec_set") ||
					alEqual(rn, "rt_fbip_u8_vec_set") ||
					alEqual(rn, "rt_fbip_f64_vec_set") ||
					alEqual(rn, "rt_fbip_f32_vec_set") ||
					alEqual(rn, "rt_fbip_vec_set"))
			}())) {
			return true
		} else {
			return xaAirCsHasFbipP(iv, alWrap((i + 1)), n)
		}
	}
}

// True when `attrs` contains only ordinary fixnum/tag0 annotations (excludes CT/secret or special attributes).
// local
func xaAirCsAttrsOkP(attrs any) any {
	if (attrs == nil) {
		return true
	} else if (pairp(alHead(attrs)) &&
		alTruthy(func() any {
			k := alStr(alHead(alHead(attrs)))
			return (alEqual(k, "k0") || alEqual(k, "k1") || alEqual(k, "tag0"))
		}())) {
		return xaAirCsAttrsOkP(alTail(attrs))
	} else {
		return nil
	}
}

// True when any block in `blocks[b..nb)` contains `h.arena.exit` (prevents sinking any load across an arena exit).
// local
func xaAirCsHasAexitP(blocks []any, b int64, nb int64) any {
	if (b >= nb) {
		return nil
	} else {
		iv := xaAirBlkInsts(alVecRef(blocks, b))
		if alTruthy(xaAirCsBlkAexitP(iv, 0, alLen(iv))) {
			return true
		} else {
			return xaAirCsHasAexitP(blocks, alWrap((b + 1)), nb)
		}
	}
}

// Scans one block's instructions for `h.arena.exit`.
// local
func xaAirCsBlkAexitP(iv []any, i int64, n int64) any {
	if (i >= n) {
		return nil
	} else if alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(iv, i))), "h.arena.exit") {
		return true
	} else {
		return xaAirCsBlkAexitP(iv, alWrap((i + 1)), n)
	}
}

// Walks blocks in reverse RPO, sinking eligible pure instructions toward their user-block LCA.
// local
func xaAirCsRrpo(rrpo any, blocks []any, valtbl any, nomv any, hasAexit any, idom any, rpoPos any, dm any, frefs any, ubM any, sunkM any, keepM any, chg any) any {
	if (rrpo == nil) {
		return []any{sunkM, keepM, chg}
	} else {
		b := alHead(rrpo)
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		db := func() any {
			v := alGet(dm, b)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		r := xaAirCsScanBlk(
			iv,
			alWrap((alLen(iv) - 1)),
			b,
			db,
			blocks,
			valtbl,
			nomv,
			hasAexit,
			idom,
			rpoPos,
			dm,
			frefs,
			ubM,
			sunkM,
			nil,
			nil,
		)
		return xaAirCsRrpo(
			alTail(rrpo),
			blocks,
			valtbl,
			nomv,
			hasAexit,
			idom,
			rpoPos,
			dm,
			frefs,
			nth(0, r),
			nth(1, r),
			func() any { if alTruthy(nth(3, r)) { return alPut(keepM, b, nth(2, r)) }; return keepM }(),
			alOr(chg, func() any { return nth(3, r) }),
		)
	}
}

// Scans block `b` backward and sinks pure single-result instructions into dominated colder/lower-depth blocks.
// local
func xaAirCsScanBlk(iv []any, i int64, b int64, db int64, blocks []any, valtbl any, nomv any, hasAexit any, idom any, rpoPos any, dm any, frefs any, ubM any, sunkM any, kept any, bchg any) any {
	if (i < 0) {
		return []any{ubM, sunkM, kept, bchg}
	} else {
		ins := alVecRef(iv, i)
		dsts := xaAirInstDsts(ins)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		immStrLen := alAnd(
			(!alTruthy(hasAexit)),
			func() any {
				return alAnd(
					alEqual(op, "l.load"),
					func() any {
						return alAnd(
							(xaListLen(as) == 3),
							func() any {
								return alAnd(
									alEqual(nth(2, as), []any{alSym("imm-i"), 6}),
									func() any {
										return xaAirOptLicmVecLenArgsP(as, valtbl)
									},
								)
							},
						)
					},
				)
			},
		)
		one := alAnd(
			pairp(dsts),
			func() any {
				return alAnd(
					(alTail(dsts) == nil),
					func() any {
						return alAnd(
							(xaAirInstFacts(ins) == nil),
							func() any {
								return alAnd(
									xaAirCsAttrsOkP(xaAirInstAttrs(ins)),
									func() any {
										return alOr(xaAirCsPureOpP(op), func() any { return immStrLen })
									},
								)
							},
						)
					},
				)
			},
		)
		d0 := func() any { if alTruthy(one) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if alTruthy(one) { return alStr(xaAirVDstType(alHead(dsts))) }; return "" }()
		bm := func() any { if (alTruthy(one) && (!(alHas(frefs, d0)))) { return alGet(ubM, d0) }; return nil }()
		uks := func() any { if ((!(bm == nil)) && (alLen(bm) > 0)) { return mapKeys(bm) }; return nil }()
		tgt := func() any { if pairp(uks) { return xaAirCsLcaList(alTail(uks), alHead(uks), idom, rpoPos) }; return nil }()
		dt := func() any {
			if (tgt == nil) {
				return 9999
			} else {
				v := alGet(dm, tgt)
				if (v == nil) {
					return 0
				} else {
					return v
				}
			}
		}()
		tblk := func() any { if (tgt == nil) { return nil }; return alVecRef(blocks, tgt) }()
		tattrs := func() any { if (tblk == nil) { return nil }; return xaAirBlkAttrs(tblk) }()
		ok := alAnd(
			(!(tgt == nil)),
			func() any {
				return alAnd(
					(!(tgt == b)),
					func() any {
						return alAnd(
							(dt <= db),
							func() any {
								return alAnd(
									xaAirVDomP(b, tgt, idom),
									func() any {
										return alAnd(
											alOr(nomv, func() any { return ((dt < db) || (!(alEqual(dty, "val")))) }),
											func() any {
												return alAnd(
													(!(alTruthy(xaAirVHasAttrP(tattrs, "handler")))),
													func() any {
														return alAnd(
															(!(alTruthy(xaAirR1BlkPinnedUsesP(blocks, tgt, d0)))),
															func() any {
																return alAnd(
																	(!(alTruthy(xaAirCsHasFbipP(xaAirBlkInsts(tblk), 0, alLen(xaAirBlkInsts(tblk)))))),
																	func() any {
																		return alOr(
																			(dt < db),
																			func() any {
																				return alOr(xaAirVHasAttrP(tattrs, "cold"), func() any { return xaAirVHasAttrP(tattrs, "pwf-cold") })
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
		if alTruthy(ok) {
			ub1 := xaAirCsAddOps(as, tgt, 1, xaAirCsAddOps(as, b, -1, ubM))
			sm1 := alPut(sunkM, tgt, alCons(ins, alGet(sunkM, tgt)))
			return xaAirCsScanBlk(
				iv,
				alWrap((i - 1)),
				b,
				db,
				blocks,
				valtbl,
				nomv,
				hasAexit,
				idom,
				rpoPos,
				dm,
				frefs,
				ub1,
				sm1,
				kept,
				true,
			)
		} else {
			return xaAirCsScanBlk(
				iv,
				alWrap((i - 1)),
				b,
				db,
				blocks,
				valtbl,
				nomv,
				hasAexit,
				idom,
				rpoPos,
				dm,
				frefs,
				ubM,
				sunkM,
				alCons(ins, kept),
				bchg,
			)
		}
	}
}

// Rebuilds the block vector by removing sunk instructions from source blocks and inserting them after target pinned prefixes.
// local
func xaAirCsRebuildBlks(blocks []any, b int64, nb int64, sunkM any, keepM any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blocks, b)
		sk := alGet(sunkM, b)
		hasK := alHas(keepM, b)
		return xaAirCsRebuildBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			sunkM,
			keepM,
			alCons(func() any {
				if ((sk == nil) && (!alTruthy(hasK))) {
					return blk
				} else {
					body := func() any { if alTruthy(hasK) { return alGet(keepM, b) }; return reverse(xaAirOptGvnPrefix(xaAirBlkInsts(blk), 0, alLen(xaAirBlkInsts(blk)), nil)) }()
					nins := xaAirListToVec(func() any { if (sk == nil) { return body }; return xaAirR1PrependList(sk, body) }())
					return xaAirMkBlk(
						b,
						xaAirBlkName(blk),
						xaAirBlkParams(blk),
						nins,
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					)
				}
			}(), acc),
		)
	}
}

// `-O2` general pure cold/exit code sinking pass: sinks pure non-memory ops to dominator-tree LCA (`depth[T] <= depth[B]`).
func xaAirOptLColdSinkFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	if ((nb <= 2) ||
		(!alTruthy(xaAirOptLoopEnabledP(fn))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirCsHasAexitP(blocks, 0, nb))) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		if ((!(xaListLen(rpo) == nb)) || alTruthy(xaAirOptRpoHasHcaseP(rpo, blocks))) {
			return fn
		} else {
			rpoPos := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			beM := xaAirCsBackEdges(rpo, blocks, blkidx, idom, map[any]any{})
			dm := xaAirCsLoopDepths(mapKeys(beM), beM, predsM, map[any]any{})
			frefs := xaAirUivFactRefs(fn, blocks, 0, nb, xaAirDbpMarkPfacts(xaAirFnParams(fn), map[any]any{}))
			ubM := xaAirCsBuildUb(rpo, blocks, map[any]any{})
			nomv := xaAirVHasAttrP(xaAirFnAttrs(fn), "sv-nomv")
			hasAexit := xaAirCsHasAexitP(blocks, 0, nb)
			r := xaAirCsRrpo(
				reverse(rpo),
				blocks,
				xaAirFnValtbl(fn),
				nomv,
				hasAexit,
				idom,
				rpoPos,
				dm,
				frefs,
				ubM,
				map[any]any{},
				map[any]any{},
				nil,
			)
			if (!(alTruthy(nth(2, r)))) {
				return fn
			} else {
				return xaAirOptRebuildFnBi(fn, xaAirCsRebuildBlks(blocks, 0, nb, nth(0, r), nth(1, r), nil), blkidx)
			}
		}
	}
}

