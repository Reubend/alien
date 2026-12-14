// [Alien pure view (go) | 257 fns, 0 structs | 0 effectful]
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

// 2^63, 2^64 and the signed/unsigned word bounds.
func xaBeLeafIvP63() any {
	return alBigInt("9223372036854775808")
}

func xaBeLeafIvP64() any {
	return alBigInt("18446744073709551616")
}

func xaBeLeafIvSmin() any {
	return -9223372036854775808
}

func xaBeLeafIvSmax() any {
	return 9223372036854775807
}

func xaBeLeafIvUmax() any {
	return alBigInt("18446744073709551615")
}

// Exact integer minimum / maximum.
func xaBeLeafIvMin(a any, b any) any {
	if (a < b) {
		return a
	} else {
		return b
	}
}

func xaBeLeafIvMax(a any, b any) any {
	if (a < b) {
		return b
	} else {
		return a
	}
}

// Exact 2^k for 0 <= k.
func xaBeLeafIvPow2(k any) any {
	return xaBeLeafIvPow2Acc(k, 1)
}

func xaBeLeafIvPow2Acc(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeLeafIvPow2Acc(alWrap((k - 1)), (2 * acc))
	}
}

// Floor division of exact integer x by positive d (exact for negative x too).
func xaBeLeafIvFdiv(x any, d any) any {
	return alDiv((x - alMod(x, d)), d)
}

// Round x up / down to a multiple of 8.
func xaBeLeafIvCeil8(x any) any {
	if (alMod(x, 8) == 0) {
		return x
	} else {
		return (x + (8 - alMod(x, 8)))
	}
}

func xaBeLeafIvFloor8(x any) any {
	return (x - alMod(x, 8))
}

// Smallest 2^k - 1 >= max(a, b) for non-negative a, b (`bit_ceil_mask`).
func xaBeLeafIvBcm(a any, b any) any {
	return xaBeLeafIvBcmLoop(xaBeLeafIvMax(a, b), 0)
}

func xaBeLeafIvBcmLoop(m any, acc any) any {
	if (m <= acc) {
		return acc
	} else {
		return xaBeLeafIvBcmLoop(m, ((acc * 2) + 1))
	}
}

// Put every `key value` pair of the flat list kvs into map m.
func xaBeLeafIvPuts(m any, kvs any) any {
	if ((kvs == nil) || (alTail(kvs) == nil)) {
		return m
	} else {
		return xaBeLeafIvPuts(alPut(m, alHead(kvs), nth(1, kvs)), alTail(alTail(kvs)))
	}
}

// Field accessors.
func xaBeLeafIvLo(v any) any {
	return alVecRef(v, 0)
}

func xaBeLeafIvHi(v any) any {
	return alVecRef(v, 1)
}

func xaBeLeafIvUlo(v any) any {
	return alVecRef(v, 2)
}

func xaBeLeafIvUhi(v any) any {
	return alVecRef(v, 3)
}

func xaBeLeafIvZ(v any) any {
	return alVecRef(v, 4)
}

// The top word `(top_s, top_u, Z = false)`.
func xaBeLeafIvTop() any {
	return []any{xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0, xaBeLeafIvUmax(), nil}
}

// True when AV v is the top word.
func xaBeLeafIvTopP(v any) any {
	return (vecp(v) &&
		(xaBeLeafIvLo(v) == xaBeLeafIvSmin()) &&
		(xaBeLeafIvHi(v) == xaBeLeafIvSmax()) &&
		(xaBeLeafIvUlo(v) == 0) &&
		(xaBeLeafIvUhi(v) == xaBeLeafIvUmax()) &&
		(!alTruthy(xaBeLeafIvZ(v))))
}

// One bridging + Z-rounding pass: `lo >= 0 -> U := U intersect S`, `uhi <= 2^63 - 1 -> S := S intersect U` (the ONLY
// cross-view inference), and `Z` rounds both views inward to multiples of 8.
func xaBeLeafIvBridge(lo any, hi any, ulo any, uhi any, z any) any {
	u1lo := func() any { if (lo >= 0) { return xaBeLeafIvMax(ulo, lo) }; return ulo }()
	u1hi := func() any { if (lo >= 0) { return xaBeLeafIvMin(uhi, hi) }; return uhi }()
	s1lo := func() any { if (u1hi <= xaBeLeafIvSmax()) { return xaBeLeafIvMax(lo, u1lo) }; return lo }()
	s1hi := func() any { if (u1hi <= xaBeLeafIvSmax()) { return xaBeLeafIvMin(hi, u1hi) }; return hi }()
	if alTruthy(z) {
		return []any{
			xaBeLeafIvCeil8(s1lo),
			xaBeLeafIvFloor8(s1hi),
			xaBeLeafIvCeil8(u1lo),
			xaBeLeafIvFloor8(u1hi),
		}
	} else {
		return []any{s1lo, s1hi, u1lo, u1hi}
	}
}

// Normalize raw bounds into an AV: clamp to the word ranges, bridge twice, and return 'bot when any view is empty
// (an inverted interval is never stored).
func xaBeLeafIvNorm(lo any, hi any, ulo any, uhi any, z any) any {
	b1 := xaBeLeafIvBridge(
		xaBeLeafIvMax(lo, xaBeLeafIvSmin()),
		xaBeLeafIvMin(hi, xaBeLeafIvSmax()),
		xaBeLeafIvMax(ulo, 0),
		xaBeLeafIvMin(uhi, xaBeLeafIvUmax()),
		z,
	)
	b2 := xaBeLeafIvBridge(nth(0, b1), nth(1, b1), nth(2, b1), nth(3, b1), z)
	if ((nth(0, b2) > nth(1, b2)) || (nth(2, b2) > nth(3, b2))) {
		return alSym("bot")
	} else {
		return []any{
			nth(0, b2),
			nth(1, b2),
			nth(2, b2),
			nth(3, b2),
			func() any { if alTruthy(z) { return true }; return nil }(),
		}
	}
}

// An AV from a signed interval only (top unsigned view), or top_s when `ok` is false or the bounds leave the word.
func xaBeLeafIvSv(ok any, lo any, hi any, z any) any {
	if (alTruthy(ok) && (lo >= xaBeLeafIvSmin()) && (hi <= xaBeLeafIvSmax()) && (lo <= hi)) {
		return xaBeLeafIvNorm(lo, hi, 0, xaBeLeafIvUmax(), z)
	} else {
		return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0, xaBeLeafIvUmax(), z)
	}
}

// Combine an S result `sv` and a U result `(uok ulo uhi)` into one AV (each view keeps its own proof).
func xaBeLeafIvSu(sv any, uok any, ulo any, uhi any, z any) any {
	uOk := alAnd(uok, func() any { return ((ulo >= 0) && (uhi <= xaBeLeafIvUmax()) && (ulo <= uhi)) })
	if alEq(sv, alSym("bot")) {
		return alSym("bot")
	} else {
		return xaBeLeafIvNorm(
			xaBeLeafIvLo(sv),
			xaBeLeafIvHi(sv),
			func() any { if alTruthy(uOk) { return ulo }; return 0 }(),
			func() any { if alTruthy(uOk) { return uhi }; return xaBeLeafIvUmax() }(),
			z,
		)
	}
}

// Hull (non-loop block-parameter join); 'bot is the identity.
func xaBeLeafIvJoin(a any, b any) any {
	if alEq(a, alSym("bot")) {
		return b
	} else if alEq(b, alSym("bot")) {
		return a
	} else {
		return xaBeLeafIvNorm(
			xaBeLeafIvMin(xaBeLeafIvLo(a), xaBeLeafIvLo(b)),
			xaBeLeafIvMax(xaBeLeafIvHi(a), xaBeLeafIvHi(b)),
			xaBeLeafIvMin(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)),
			xaBeLeafIvMax(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)),
			alAnd(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) }),
		)
	}
}

// Intersection (refinement); 'bot when empty.
func xaBeLeafIvMeet(a any, b any) any {
	if (alEq(a, alSym("bot")) || alEq(b, alSym("bot"))) {
		return alSym("bot")
	} else if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		return xaBeLeafIvNorm(
			xaBeLeafIvMax(xaBeLeafIvLo(a), xaBeLeafIvLo(b)),
			xaBeLeafIvMin(xaBeLeafIvHi(a), xaBeLeafIvHi(b)),
			xaBeLeafIvMax(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)),
			xaBeLeafIvMin(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)),
			alOr(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) }),
		)
	}
}

// Containment `a subset-of b` (every concretization of a is one of b).
func xaBeLeafIvLeq(a any, b any) any {
	if alEq(a, alSym("bot")) {
		return true
	} else if alEq(b, alSym("bot")) {
		return nil
	} else {
		return alAnd(
			(xaBeLeafIvLo(a) >= xaBeLeafIvLo(b)),
			func() any {
				return alAnd(
					(xaBeLeafIvHi(a) <= xaBeLeafIvHi(b)),
					func() any {
						return alAnd(
							(xaBeLeafIvUlo(a) >= xaBeLeafIvUlo(b)),
							func() any {
								return alAnd(
									(xaBeLeafIvUhi(a) <= xaBeLeafIvUhi(b)),
									func() any {
										return alOr((!alTruthy(xaBeLeafIvZ(b))), func() any { return xaBeLeafIvZ(a) })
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

// Exact equality of two AVs.
func xaBeLeafIvEqv(a any, b any) any {
	return alAnd(xaBeLeafIvLeq(a, b), func() any { return xaBeLeafIvLeq(b, a) })
}

// Raw `i64` immediate k normalized to its 64-bit machine word FIRST (Sol R4-1): `u = k mod 2^64`,
// `s = u - 2^64` if `u >= 2^63`; returns `(s . u)`.
func xaBeLeafIvWord(k any) any {
	u := alMod(k, xaBeLeafIvP64())
	return alCons(func() any { if (u >= xaBeLeafIvP63()) { return (u - xaBeLeafIvP64()) }; return u }(), u)
}

// The singleton AV of raw immediate k: `S = [s, s]`, `U = [u, u]`, `Z = ((u & 7) == 0)`.
func xaBeLeafIvConst(k any) any {
	w := xaBeLeafIvWord(k)
	return []any{alHead(w), alHead(w), alTail(w), alTail(w), (alMod(alTail(w), 8) == 0)}
}

// Signed 61-bit fixnum range check of a raw `h.const` integer (NO wrapping: an out-of-range n is a BigInt).
func xaBeLeafIvFixP(n any) any {
	return (numberp(n) && (n >= -1152921504606846976) && (n <= 1152921504606846975))
}

// Representation-tag seed of a packed parameter word (Section 3.3 Seeds), or nil for a tag with no word seed.
func xaBeLeafIvSeed(tag any) any {
	if alEqual(tag, "tagged-56-ptr") {
		return xaBeLeafIvNorm(0, (xaBeLeafIvPow2(59) - 8), 0, xaBeLeafIvUmax(), true)
	} else if alEqual(tag, "tagged-61-signed") {
		return xaBeLeafIvNorm(xaBeLeafIvSmin(), (xaBeLeafIvP63() - 8), 0, xaBeLeafIvUmax(), true)
	} else if alEqual(tag, "tagged-60-unsigned") {
		return xaBeLeafIvNorm(0, (xaBeLeafIvP63() - 8), 0, xaBeLeafIvUmax(), true)
	} else if alEqual(tag, "raw-i32") {
		return xaBeLeafIvNorm((0 - xaBeLeafIvPow2(34)), (xaBeLeafIvPow2(34) - 8), 0, xaBeLeafIvUmax(), true)
	} else if alEqual(tag, "raw-u32") {
		return xaBeLeafIvNorm(0, (xaBeLeafIvPow2(35) - 8), 0, xaBeLeafIvUmax(), true)
	} else if alEqual(tag, "raw-u64-mod") {
		return xaBeLeafIvTop()
	} else if alEqual(tag, "raw-bool") {
		return xaBeLeafIvNorm(0, 1, 0, 1, nil)
	} else {
		return nil
	}
}

// Normalized immediate shift count `u` when operand o is `(imm-i k)` with `0 <= u <= 63`, else nil (Sol R3-1).
func xaBeLeafIvShcnt(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		u := alTail(xaBeLeafIvWord(nth(1, o)))
		if (u <= 63) {
			return u
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Normalized `(s . u)` word of operand o when it is an `(imm-i k)` immediate, else nil.
func xaBeLeafIvImmw(o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		return xaBeLeafIvWord(nth(1, o))
	} else {
		return nil
	}
}

// Bit width of a raw integer AIR type string (b1 counts as 1), or nil.
func xaBeLeafIvWidth(ty any) any {
	if alEqual(ty, "i8") {
		return 8
	} else if alEqual(ty, "i16") {
		return 16
	} else if alEqual(ty, "i32") {
		return 32
	} else if alEqual(ty, "i64") {
		return 64
	} else if alEqual(ty, "b1") {
		return 1
	} else {
		return nil
	}
}

// `l.add` / `l.sub` exact S and U views with Z when both operands have Z.
func xaBeLeafIvAddsub(subP any, a any, b any) any {
	lo := func() any { if alTruthy(subP) { return (xaBeLeafIvLo(a) - xaBeLeafIvHi(b)) }; return (xaBeLeafIvLo(a) + xaBeLeafIvLo(b)) }()
	hi := func() any { if alTruthy(subP) { return (xaBeLeafIvHi(a) - xaBeLeafIvLo(b)) }; return (xaBeLeafIvHi(a) + xaBeLeafIvHi(b)) }()
	z := alAnd(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) })
	sv := xaBeLeafIvSv(true, lo, hi, z)
	if alTruthy(subP) {
		return xaBeLeafIvSu(
			sv,
			(xaBeLeafIvUlo(a) >= xaBeLeafIvUhi(b)),
			(xaBeLeafIvUlo(a) - xaBeLeafIvUhi(b)),
			(xaBeLeafIvUhi(a) - xaBeLeafIvUlo(b)),
			z,
		)
	} else {
		return xaBeLeafIvSu(
			sv,
			true,
			(xaBeLeafIvUlo(a) + xaBeLeafIvUlo(b)),
			(xaBeLeafIvUhi(a) + xaBeLeafIvUhi(b)),
			z,
		)
	}
}

// Singleton normalized `(s . u)` word of AV v when either view is a singleton, else nil.
func xaBeLeafIvSingw(v any) any {
	if (v == nil) {
		return nil
	} else if (xaBeLeafIvLo(v) == xaBeLeafIvHi(v)) {
		return xaBeLeafIvWord(xaBeLeafIvLo(v))
	} else if (xaBeLeafIvUlo(v) == xaBeLeafIvUhi(v)) {
		return xaBeLeafIvWord(xaBeLeafIvUlo(v))
	} else {
		return nil
	}
}

// `l.mul` (d): constant/singleton factor (either operand order) or general 4-corner exact interval multiply; Z when either.
func xaBeLeafIvMul(a any, b any, oa any, ob any) any {
	wb := func() any {
		iw := xaBeLeafIvImmw(ob)
		if alTruthy(iw) {
			return iw
		} else {
			return xaBeLeafIvSingw(b)
		}
	}()
	wa := func() any {
		iw := xaBeLeafIvImmw(oa)
		if alTruthy(iw) {
			return iw
		} else {
			return xaBeLeafIvSingw(a)
		}
	}()
	x := func() any { if (wb == nil) { return b }; return a }()
	w := func() any { if (wb == nil) { return wa }; return wb }()
	z := alOr(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) })
	if (w == nil) {
		la := xaBeLeafIvLo(a)
		ha := xaBeLeafIvHi(a)
		lb := xaBeLeafIvLo(b)
		hb := xaBeLeafIvHi(b)
		p1 := (la * lb)
		p2 := (la * hb)
		p3 := (ha * lb)
		p4 := (ha * hb)
		sv := xaBeLeafIvSv(
			true,
			xaBeLeafIvMin(xaBeLeafIvMin(p1, p2), xaBeLeafIvMin(p3, p4)),
			xaBeLeafIvMax(xaBeLeafIvMax(p1, p2), xaBeLeafIvMax(p3, p4)),
			z,
		)
		return xaBeLeafIvSu(
			sv,
			true,
			(xaBeLeafIvUlo(a) * xaBeLeafIvUlo(b)),
			(xaBeLeafIvUhi(a) * xaBeLeafIvUhi(b)),
			z,
		)
	} else {
		c := alHead(w)
		p1 := (xaBeLeafIvLo(x) * c)
		p2 := (xaBeLeafIvHi(x) * c)
		sv := xaBeLeafIvSv(true, xaBeLeafIvMin(p1, p2), xaBeLeafIvMax(p1, p2), z)
		return xaBeLeafIvSu(sv, (c >= 0), (xaBeLeafIvUlo(x) * c), (xaBeLeafIvUhi(x) * c), z)
	}
}

// `l.and` with a constant/singleton mask (either order) or general intervals; Z(x) with mask in [0, 7] is 0.
// Exact 64-bit unsigned bitwise AND of non-negative integers `u1`, `u2` (Stage-0 BigInt-safe, zero 61-bit fixnum truncation).
func xaBeLeafIvUand(u1 any, u2 any) any {
	return xaBeLeafIvUandAcc(u1, u2, 1, 0)
}

func xaBeLeafIvUandAcc(u1 any, u2 any, bit any, acc any) any {
	if ((u1 == 0) || (u2 == 0)) {
		return acc
	} else {
		return xaBeLeafIvUandAcc(
			alDiv(u1, 2),
			alDiv(u2, 2),
			(bit * 2),
			func() any { if ((alMod(u1, 2) == 1) && (alMod(u2, 2) == 1)) { return (acc + bit) }; return acc }(),
		)
	}
}

func xaBeLeafIvAnd(a any, b any, oa any, ob any) any {
	wb := func() any {
		iw := xaBeLeafIvImmw(ob)
		if alTruthy(iw) {
			return iw
		} else {
			return xaBeLeafIvSingw(b)
		}
	}()
	wa := func() any {
		iw := xaBeLeafIvImmw(oa)
		if alTruthy(iw) {
			return iw
		} else {
			return xaBeLeafIvSingw(a)
		}
	}()
	x := func() any { if (wb == nil) { return b }; return a }()
	w := func() any { if (wb == nil) { return wa }; return wb }()
	if (alTruthy(wa) && alTruthy(wb)) {
		return xaBeLeafIvConst(alHead(xaBeLeafIvWord(xaBeLeafIvUand(alTail(wa), alTail(wb)))))
	} else if (w == nil) {
		z := alOr(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) })
		nn := ((xaBeLeafIvLo(a) >= 0) && (xaBeLeafIvLo(b) >= 0))
		sv := xaBeLeafIvSv(nn, 0, xaBeLeafIvMin(xaBeLeafIvHi(a), xaBeLeafIvHi(b)), z)
		return xaBeLeafIvSu(sv, true, 0, xaBeLeafIvMin(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)), z)
	} else {
		ms := alHead(w)
		mu := alTail(w)
		z := alOr(xaBeLeafIvZ(x), func() any { return (alMod(mu, 8) == 0) })
		if (alTruthy(xaBeLeafIvZ(x)) && (ms >= 0) && (ms <= 7)) {
			return xaBeLeafIvConst(0)
		} else {
			return xaBeLeafIvSu(
				xaBeLeafIvSv(
					(ms >= 0),
					0,
					func() any { if (xaBeLeafIvLo(x) >= 0) { return xaBeLeafIvMin(xaBeLeafIvHi(x), ms) }; return ms }(),
					z,
				),
				true,
				0,
				xaBeLeafIvMin(xaBeLeafIvUhi(x), mu),
				z,
			)
		}
	}
}

// `l.or` / `l.xor` of non-negative signed intervals; `l.or` also has an unsigned rule. Z when both.
func xaBeLeafIvOrxor(xorP any, a any, b any) any {
	z := alAnd(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) })
	nn := ((xaBeLeafIvLo(a) >= 0) && (xaBeLeafIvLo(b) >= 0))
	sv := func() any {
		if alTruthy(nn) {
			return xaBeLeafIvSv(
				true,
				func() any { if alTruthy(xorP) { return 0 }; return xaBeLeafIvMax(xaBeLeafIvLo(a), xaBeLeafIvLo(b)) }(),
				xaBeLeafIvBcm(xaBeLeafIvHi(a), xaBeLeafIvHi(b)),
				z,
			)
		} else {
			return xaBeLeafIvSv(nil, 0, 0, z)
		}
	}()
	return xaBeLeafIvSu(
		sv,
		(!alTruthy(xorP)),
		xaBeLeafIvMax(xaBeLeafIvUlo(a), xaBeLeafIvUlo(b)),
		xaBeLeafIvBcm(xaBeLeafIvUhi(a), xaBeLeafIvUhi(b)),
		z,
	)
}

// `l.shl` / `l.shr` / `l.sar` by a normalized immediate count `0 <= k <= 63` or a variable count whose proven unsigned
// interval lies inside `[0, 63]` (no mod-64 wrap); any out-of-range immediate count is top with NO Z (Sol R3-1).
func xaBeLeafIvShift(op any, a any, ob any) any {
	return xaBeLeafIvShift2(op, a, nil, ob)
}

func xaBeLeafIvShift2(op any, a any, b any, ob any) any {
	immP := (pairp(ob) && alEq(alHead(ob), alSym("imm-i")))
	k := func() any { if alTruthy(immP) { return xaBeLeafIvShcnt(ob) }; return nil }()
	varOk := ((!alTruthy(immP)) &&
		pairp(ob) &&
		alEq(alHead(ob), alSym("var")) &&
		(!(b == nil)) &&
		(xaBeLeafIvUhi(b) <= 63))
	if (!(k == nil)) {
		return xaBeLeafIvShiftRng(op, a, k, k)
	} else if alTruthy(varOk) {
		return xaBeLeafIvShiftRng(op, a, xaBeLeafIvUlo(b), xaBeLeafIvUhi(b))
	} else if (alEqual(op, "l.shl") &&
		pairp(ob) &&
		alEq(alHead(ob), alSym("var")) &&
		alTruthy(xaBeLeafIvZ(a))) {
		return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0, xaBeLeafIvUmax(), true)
	} else {
		return xaBeLeafIvTop()
	}
}

// Exact `l.shl` / `l.shr` / `l.sar` over proven shift-count range `0 <= klo <= khi <= 63`.
func xaBeLeafIvShiftRng(op any, a any, klo any, khi any) any {
	plo := xaBeLeafIvPow2(klo)
	phi := xaBeLeafIvPow2(khi)
	if alEqual(op, "l.shl") {
		z := alOr((klo >= 3), func() any { return xaBeLeafIvZ(a) })
		alo := xaBeLeafIvLo(a)
		ahi := xaBeLeafIvHi(a)
		slo := func() any { if (alo >= 0) { return (alo * plo) }; return (alo * phi) }()
		shi := func() any { if (ahi <= 0) { return (ahi * plo) }; return (ahi * phi) }()
		return xaBeLeafIvSu(
			xaBeLeafIvSv(true, slo, shi, z),
			true,
			(xaBeLeafIvUlo(a) * plo),
			(xaBeLeafIvUhi(a) * phi),
			z,
		)
	} else if alEqual(op, "l.shr") {
		return xaBeLeafIvSu(
			xaBeLeafIvSv(
				(xaBeLeafIvLo(a) >= 0),
				xaBeLeafIvFdiv(xaBeLeafIvLo(a), phi),
				xaBeLeafIvFdiv(xaBeLeafIvHi(a), plo),
				nil,
			),
			true,
			xaBeLeafIvFdiv(xaBeLeafIvUlo(a), phi),
			xaBeLeafIvFdiv(xaBeLeafIvUhi(a), plo),
			nil,
		)
	} else {
		return xaBeLeafIvSv(
			true,
			xaBeLeafIvMin(xaBeLeafIvFdiv(xaBeLeafIvLo(a), plo), xaBeLeafIvFdiv(xaBeLeafIvLo(a), phi)),
			xaBeLeafIvMax(xaBeLeafIvFdiv(xaBeLeafIvHi(a), plo), xaBeLeafIvFdiv(xaBeLeafIvHi(a), phi)),
			nil,
		)
	}
}

// Exact unbounded range of an overflow-checked op (c): `(lo . hi)`.
func xaBeLeafIvOvfRange(op any, a any, b any) any {
	if alEqual(op, "l.add.ovf") {
		return alCons((xaBeLeafIvLo(a) + xaBeLeafIvLo(b)), (xaBeLeafIvHi(a) + xaBeLeafIvHi(b)))
	} else if alEqual(op, "l.sub.ovf") {
		return alCons((xaBeLeafIvLo(a) - xaBeLeafIvHi(b)), (xaBeLeafIvHi(a) - xaBeLeafIvLo(b)))
	} else {
		p1 := (xaBeLeafIvLo(a) * xaBeLeafIvLo(b))
		p2 := (xaBeLeafIvLo(a) * xaBeLeafIvHi(b))
		p3 := (xaBeLeafIvHi(a) * xaBeLeafIvLo(b))
		p4 := (xaBeLeafIvHi(a) * xaBeLeafIvHi(b))
		return alCons(xaBeLeafIvMin(xaBeLeafIvMin(p1, p2), xaBeLeafIvMin(p3, p4)), xaBeLeafIvMax(xaBeLeafIvMax(p1, p2), xaBeLeafIvMax(p3, p4)))
	}
}

// True when the exact overflow-op range lies inside the signed word, so its flag is the constant false.
func xaBeLeafIvOvfFitsP(op any, a any, b any) any {
	r := xaBeLeafIvOvfRange(op, a, b)
	return ((alHead(r) >= xaBeLeafIvSmin()) && (alTail(r) <= xaBeLeafIvSmax()))
}

// Result `r` of an overflow-checked op: the exact range when it fits, else top_s; Z per (e).
func xaBeLeafIvOvfVal(op any, a any, b any) any {
	r := xaBeLeafIvOvfRange(op, a, b)
	z := func() any { if alEqual(op, "l.mul.ovf") { return alOr(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) }) }; return alAnd(xaBeLeafIvZ(a), func() any { return xaBeLeafIvZ(b) }) }()
	return xaBeLeafIvSv(xaBeLeafIvOvfFitsP(op, a, b), alHead(r), alTail(r), z)
}

// Transfer of one `i64`-destination ALU op over operand AVs `a`, `b` (operands `oa`, `ob`, source type `sty` of the
// first operand for `l.zext`/`l.sext`). Every op without an exact rule is top (Z false).
func xaBeLeafIvXfer(op any, a any, b any, oa any, ob any, sty any) any {
	if alEqual(op, "l.add") {
		return xaBeLeafIvAddsub(nil, a, b)
	} else if alEqual(op, "l.sub") {
		return xaBeLeafIvAddsub(true, a, b)
	} else if alEqual(op, "l.mul") {
		return xaBeLeafIvMul(a, b, oa, ob)
	} else if alEqual(op, "l.neg") {
		return xaBeLeafIvSv(
			(xaBeLeafIvLo(a) > xaBeLeafIvSmin()),
			(0 - xaBeLeafIvHi(a)),
			(0 - xaBeLeafIvLo(a)),
			xaBeLeafIvZ(a),
		)
	} else if alEqual(op, "l.not") {
		return xaBeLeafIvNorm(
			(-1 - xaBeLeafIvHi(a)),
			(-1 - xaBeLeafIvLo(a)),
			(xaBeLeafIvUmax() - xaBeLeafIvUhi(a)),
			(xaBeLeafIvUmax() - xaBeLeafIvUlo(a)),
			nil,
		)
	} else if alEqual(op, "l.and") {
		return xaBeLeafIvAnd(a, b, oa, ob)
	} else if alEqual(op, "l.or") {
		return xaBeLeafIvOrxor(nil, a, b)
	} else if alEqual(op, "l.xor") {
		return xaBeLeafIvOrxor(true, a, b)
	} else if (alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) {
		return xaBeLeafIvShift2(op, a, b, ob)
	} else if alEqual(op, "l.urem") {
		if (alTruthy(b) && (xaBeLeafIvUlo(b) >= 1)) {
			return xaBeLeafIvNorm(
				xaBeLeafIvSmin(),
				xaBeLeafIvSmax(),
				0,
				xaBeLeafIvMin(xaBeLeafIvUhi(a), (xaBeLeafIvUhi(b) - 1)),
				nil,
			)
		} else {
			return xaBeLeafIvTop()
		}
	} else if alEqual(op, "l.udiv") {
		if (alTruthy(b) && (xaBeLeafIvUlo(b) >= 1)) {
			return xaBeLeafIvNorm(
				xaBeLeafIvSmin(),
				xaBeLeafIvSmax(),
				xaBeLeafIvFdiv(xaBeLeafIvUlo(a), xaBeLeafIvUhi(b)),
				xaBeLeafIvFdiv(xaBeLeafIvUhi(a), xaBeLeafIvUlo(b)),
				nil,
			)
		} else {
			return xaBeLeafIvTop()
		}
	} else if alEqual(op, "l.srem") {
		if (alTruthy(b) && (xaBeLeafIvLo(b) >= 1)) {
			return xaBeLeafIvSv(
				true,
				func() any { if (xaBeLeafIvLo(a) >= 0) { return 0 }; return xaBeLeafIvMax(xaBeLeafIvLo(a), (1 - xaBeLeafIvHi(b))) }(),
				func() any { if (xaBeLeafIvHi(a) <= 0) { return 0 }; return xaBeLeafIvMin(xaBeLeafIvHi(a), (xaBeLeafIvHi(b) - 1)) }(),
				nil,
			)
		} else {
			return xaBeLeafIvTop()
		}
	} else if alEqual(op, "l.sdiv") {
		if (alTruthy(b) && (xaBeLeafIvLo(a) >= 0) && (xaBeLeafIvLo(b) >= 1)) {
			return xaBeLeafIvSv(
				true,
				xaBeLeafIvFdiv(xaBeLeafIvLo(a), xaBeLeafIvHi(b)),
				xaBeLeafIvFdiv(xaBeLeafIvHi(a), xaBeLeafIvLo(b)),
				nil,
			)
		} else {
			return xaBeLeafIvTop()
		}
	} else if alEqual(op, "l.umulh") {
		return xaBeLeafIvNorm(
			xaBeLeafIvSmin(),
			xaBeLeafIvSmax(),
			0,
			xaBeLeafIvFdiv((xaBeLeafIvUhi(a) * xaBeLeafIvUhi(b)), xaBeLeafIvP64()),
			nil,
		)
	} else if (alEqual(op, "l.ctz") || alEqual(op, "l.clz")) {
		if (!(alEqual(sty, "i64") && vecp(a))) {
			return xaBeLeafIvTop()
		} else {
			if ((xaBeLeafIvUlo(a) == 0) && (xaBeLeafIvUhi(a) == 0)) {
				return xaBeLeafIvConst(64)
			} else if ((xaBeLeafIvUlo(a) >= 1) || (xaBeLeafIvHi(a) < 0)) {
				return xaBeLeafIvNorm(0, 63, 0, 63, nil)
			} else {
				return xaBeLeafIvNorm(0, 64, 0, 64, nil)
			}
		}
	} else if alEqual(op, "l.popcnt") {
		if (!(alEqual(sty, "i64") && vecp(a))) {
			return xaBeLeafIvTop()
		} else {
			if ((xaBeLeafIvUlo(a) == 0) && (xaBeLeafIvUhi(a) == 0)) {
				return xaBeLeafIvConst(0)
			} else if ((xaBeLeafIvUlo(a) >= 1) || (xaBeLeafIvHi(a) < 0)) {
				return xaBeLeafIvNorm(1, 64, 1, 64, nil)
			} else {
				return xaBeLeafIvNorm(0, 64, 0, 64, nil)
			}
		}
	} else if alEqual(op, "l.zext") {
		w := xaBeLeafIvWidth(sty)
		if (w == nil) {
			return xaBeLeafIvTop()
		} else if (w == 64) {
			return a
		} else {
			return xaBeLeafIvNorm(0, (xaBeLeafIvPow2(w) - 1), 0, (xaBeLeafIvPow2(w) - 1), nil)
		}
	} else if alEqual(op, "l.sext") {
		w := xaBeLeafIvWidth(sty)
		if ((w == nil) || (w == 1)) {
			return xaBeLeafIvTop()
		} else if (w == 64) {
			return a
		} else {
			return xaBeLeafIvSv(
				true,
				(0 - xaBeLeafIvPow2(alWrap((w - 1)))),
				(xaBeLeafIvPow2(alWrap((w - 1))) - 1),
				nil,
			)
		}
	} else {
		return xaBeLeafIvTop()
	}
}

// Constrain the S (or U when `u-p`) view of v to [lo, hi].
func xaBeLeafIvCs(v any, uP any, lo any, hi any) any {
	if alTruthy(uP) {
		return xaBeLeafIvMeet(v, xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), lo, hi, nil))
	} else {
		return xaBeLeafIvMeet(v, xaBeLeafIvNorm(lo, hi, 0, xaBeLeafIvUmax(), nil))
	}
}

// Refine `x < y` (strict) or `x <= y` on the S or U view: `(x' . y')`, or 'bot when infeasible.
func xaBeLeafIvRfLt(x any, y any, strict any, uP any) any {
	d := func() any { if alTruthy(strict) { return 1 }; return 0 }()
	xhi := func() any { if alTruthy(uP) { return xaBeLeafIvUhi(y) }; return xaBeLeafIvHi(y) }()
	ylo := func() any { if alTruthy(uP) { return xaBeLeafIvUlo(x) }; return xaBeLeafIvLo(x) }()
	x1 := xaBeLeafIvCs(
		x,
		uP,
		func() any { if alTruthy(uP) { return 0 }; return xaBeLeafIvSmin() }(),
		(xhi - d),
	)
	y1 := xaBeLeafIvCs(
		y,
		uP,
		(ylo + d),
		func() any { if alTruthy(uP) { return xaBeLeafIvUmax() }; return xaBeLeafIvSmax() }(),
	)
	if (alEq(x1, alSym("bot")) || alEq(y1, alSym("bot"))) {
		return alSym("bot")
	} else {
		return alCons(x1, y1)
	}
}

// Remove the single word of y from x on both views when y is a singleton in either view and the point sits on a bound
// (x != y). Both views name the SAME word, so a signed singleton c is the unsigned word `c mod 2^64` and an unsigned
// singleton u is the signed word `u - 2^64` when `u >= 2^63`: the unsigned point is never read from a U view that a
// transfer left at top_u (a computed negative singleton such as `(l.sub 0 8)` keeps `U = top_u`).
func xaBeLeafIvRfNe1(x any, y any) any {
	if ((xaBeLeafIvLo(y) == xaBeLeafIvHi(y)) || (xaBeLeafIvUlo(y) == xaBeLeafIvUhi(y))) {
		s1 := (xaBeLeafIvLo(y) == xaBeLeafIvHi(y))
		u1 := (xaBeLeafIvUlo(y) == xaBeLeafIvUhi(y))
		c := func() any { if alTruthy(s1) { return xaBeLeafIvLo(y) }; return alHead(xaBeLeafIvWord(xaBeLeafIvUlo(y))) }()
		cu := func() any { if alTruthy(u1) { return xaBeLeafIvUlo(y) }; return alTail(xaBeLeafIvWord(xaBeLeafIvLo(y))) }()
		lo := func() any { if (xaBeLeafIvLo(x) == c) { return (c + 1) }; return xaBeLeafIvLo(x) }()
		hi := func() any { if (xaBeLeafIvHi(x) == c) { return (c - 1) }; return xaBeLeafIvHi(x) }()
		ulo := func() any { if (xaBeLeafIvUlo(x) == cu) { return (cu + 1) }; return xaBeLeafIvUlo(x) }()
		uhi := func() any { if (xaBeLeafIvUhi(x) == cu) { return (cu - 1) }; return xaBeLeafIvUhi(x) }()
		return xaBeLeafIvNorm(lo, hi, ulo, uhi, xaBeLeafIvZ(x))
	} else {
		return x
	}
}

// Refine operand AVs `(x . y)` of compare op on edge truth `tv`: `(x' . y')`, 'bot when that edge is infeasible,
// or nil when op is not a refinable compare.
func xaBeLeafIvRefine(op any, x any, y any, tv any) any {
	uP := (alEqual(op, "l.ult") || alEqual(op, "l.ule") || alEqual(op, "l.ugt") || alEqual(op, "l.uge"))
	if (alEqual(op, "l.lt") || alEqual(op, "l.ult")) {
		if alTruthy(tv) {
			return xaBeLeafIvRfLt(x, y, true, uP)
		} else {
			return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, nil, uP))
		}
	} else if (alEqual(op, "l.le") || alEqual(op, "l.ule")) {
		if alTruthy(tv) {
			return xaBeLeafIvRfLt(x, y, nil, uP)
		} else {
			return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, true, uP))
		}
	} else if (alEqual(op, "l.gt") || alEqual(op, "l.ugt")) {
		if alTruthy(tv) {
			return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, true, uP))
		} else {
			return xaBeLeafIvRfLt(x, y, nil, uP)
		}
	} else if (alEqual(op, "l.ge") || alEqual(op, "l.uge")) {
		if alTruthy(tv) {
			return xaBeLeafIvRfSwap(xaBeLeafIvRfLt(y, x, nil, uP))
		} else {
			return xaBeLeafIvRfLt(x, y, true, uP)
		}
	} else if ((alEqual(op, "l.eq") && alTruthy(tv)) || (alEqual(op, "l.ne") && (!alTruthy(tv)))) {
		m := xaBeLeafIvMeet(x, y)
		if alEq(m, alSym("bot")) {
			return alSym("bot")
		} else {
			return alCons(m, m)
		}
	} else if (alEqual(op, "l.eq") || alEqual(op, "l.ne")) {
		x1 := xaBeLeafIvRfNe1(x, y)
		y1 := xaBeLeafIvRfNe1(y, x)
		if (alEq(x1, alSym("bot")) || alEq(y1, alSym("bot"))) {
			return alSym("bot")
		} else {
			return alCons(x1, y1)
		}
	} else {
		return nil
	}
}

// Swap a refinement pair (or pass 'bot through).
func xaBeLeafIvRfSwap(p any) any {
	if alEq(p, alSym("bot")) {
		return alSym("bot")
	} else {
		return alCons(alTail(p), alHead(p))
	}
}

// Evaluate a compare to 'true / 'false / nil: an infeasible true edge proves false, an infeasible false edge true.
func xaBeLeafIvCmpEval(op any, x any, y any) any {
	rt := xaBeLeafIvRefine(op, x, y, true)
	rf := xaBeLeafIvRefine(op, x, y, nil)
	if ((rt == nil) || (rf == nil)) {
		return nil
	} else if (alEq(rt, alSym("bot")) && alEq(rf, alSym("bot"))) {
		return nil
	} else if alEq(rt, alSym("bot")) {
		return alSym("false")
	} else if alEq(rf, alSym("bot")) {
		return alSym("true")
	} else {
		return nil
	}
}

// True when op is an integer compare the domain refines.
func xaBeLeafIvCmpOpP(op any) any {
	return xaBeX64LeafInP(
		op,
		[]any{"l.eq", "l.ne", "l.lt", "l.le", "l.gt", "l.ge", "l.ult", "l.ule", "l.ugt", "l.uge"},
	)
}

// Collect `(slot name args)` for every block reference of terminator `tm` (slot 0 jump, 1/2 br true/false, 3.. switch).
func xaBeLeafIvTermRefs(tm any) any {
	op := alStr(xaAirTermOp(tm))
	ta := xaAirTermArgs(tm)
	if alEqual(op, "jump") {
		return xaBeLeafIvBrefs(ta, 0, nil)
	} else if alEqual(op, "br") {
		return xaBeLeafIvBrefs(alTail(ta), 1, nil)
	} else if alEqual(op, "switch") {
		return xaBeLeafIvBrefs(alTail(ta), 3, nil)
	} else {
		return nil
	}
}

// Walk operands `os` from slot `k`, collecting blk-refs directly or one level inside a switch arm.
func xaBeLeafIvBrefs(os any, k any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if (pairp(alHead(os)) && alEq(alHead(alHead(os)), alSym("blk-ref"))) {
		return xaBeLeafIvBrefs(
			alTail(os),
			alWrap((k + 1)),
			alCons([]any{k, nth(1, alHead(os)), nth(2, alHead(os))}, acc),
		)
	} else if (pairp(alHead(os)) &&
		alEq(alHead(alHead(os)), alSym("sw-arm")) &&
		pairp(alTail(alTail(alHead(os)))) &&
		pairp(nth(2, alHead(os))) &&
		alEq(alHead(nth(2, alHead(os))), alSym("blk-ref"))) {
		r := nth(2, alHead(os))
		return xaBeLeafIvBrefs(alTail(os), alWrap((k + 1)), alCons([]any{k, nth(1, r), nth(2, r)}, acc))
	} else {
		return xaBeLeafIvBrefs(alTail(os), k, acc)
	}
}

// Index block names, instruction definitions, SSA types and use sites into a CFG map, or 'fail on an unknown target
// or a duplicate block/SSA name.
func xaBeLeafIvCfg(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	bi := xaBeLeafIvCfgNames(blks, 0, nb, map[any]any{})
	if alEq(bi, alSym("fail")) {
		return alSym("fail")
	} else {
		c := xaBeLeafIvCfgBlks(
			blks,
			0,
			nb,
			bi,
			xaBeLeafIvPuts(
				map[any]any{},
				[]any{
					"nb",
					nb,
					"bidx",
					bi,
					"succ",
					map[any]any{},
					"pred",
					map[any]any{},
					"ins",
					map[any]any{},
					"pblk",
					map[any]any{},
					"ty",
					xaBeLeafIvCfgPtys(xaAirFnParams(fn), map[any]any{}),
				},
			),
		)
		if alEq(c, alSym("fail")) {
			return alSym("fail")
		} else {
			c1 := alPut(alPut(c, "blks", blks), "uses", xaBeLeafIvCfgUses(blks, 0, nb, map[any]any{}))
			xu := xaBeLeafIvCfgXuses(c1, 0, nb, alGet(c1, "uses"))
			return alPut(c1, "uses", xu)
		}
	}
}

// Map block names to indices, rejecting duplicates.
func xaBeLeafIvCfgNames(blks any, b any, nb any, m any) any {
	if (b >= nb) {
		return m
	} else {
		nm := xaAirBlkName(xaAirVBlkAt(blks, b))
		if alHas(m, nm) {
			return alSym("fail")
		} else {
			return xaBeLeafIvCfgNames(blks, alWrap((b + 1)), nb, alPut(m, nm, b))
		}
	}
}

// Record function parameter types.
func xaBeLeafIvCfgPtys(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafIvCfgPtys(
			alTail(ps),
			alPut(m, xaAirVParamName(alHead(ps)), alStr(xaAirVParamType(alHead(ps)))),
		)
	}
}

// Add one block's parameters, instructions and terminator edges to CFG map c.
func xaBeLeafIvCfgBlks(blks any, b any, nb any, bi any, c any) any {
	if (b >= nb) {
		return c
	} else {
		blk := xaAirVBlkAt(blks, b)
		bps := xaAirBlkParams(blk)
		ty1 := xaBeLeafIvCfgBpTys(bps, alGet(c, "ty"), map[any]any{}, (b == 0))
		pb1 := xaBeLeafIvCfgPblks(bps, b, alGet(c, "pblk"))
		ii := func() any {
			if alEq(ty1, alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafIvCfgInsts(
					xaAirBlkInsts(blk),
					0,
					xaAirVNinsts(xaAirBlkInsts(blk)),
					b,
					alGet(c, "ins"),
					ty1,
				)
			}
		}()
		refs := xaBeLeafIvTermRefs(xaAirBlkTerm(blk))
		e := func() any { if alEq(ii, alSym("fail")) { return alSym("fail") }; return xaBeLeafIvCfgEdges(refs, b, bi, alGet(c, "succ"), alGet(c, "pred")) }()
		if alEq(e, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafIvCfgBlks(
				blks,
				alWrap((b + 1)),
				nb,
				bi,
				alPut(alPut(alPut(alPut(alPut(c, "ins", alHead(ii)), "ty", alTail(ii)), "pblk", pb1), "succ", alHead(e)), "pred", alTail(e)),
			)
		}
	}
}

// Record `param-name -> defining block index` for every block parameter (including block 0 and spliced headers).
func xaBeLeafIvCfgPblks(ps any, b any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafIvCfgPblks(alTail(ps), b, alPut(m, xaAirVParamName(alHead(ps)), b))
	}
}

// Record block-parameter types (the entry block's parameters mirror the function parameters).
func xaBeLeafIvCfgBpTys(ps any, ty any, seen any, entryP any) any {
	if (ps == nil) {
		return ty
	} else if ((!alTruthy(entryP)) && alHas(ty, xaAirVParamName(alHead(ps)))) {
		return alSym("fail")
	} else {
		return xaBeLeafIvCfgBpTys(
			alTail(ps),
			alPut(ty, xaAirVParamName(alHead(ps)), alStr(xaAirVParamType(alHead(ps)))),
			seen,
			entryP,
		)
	}
}

// Record `name -> (block . inst)` and destination types for instructions i..n-1 of block b.
func xaBeLeafIvCfgInsts(insts any, i any, n any, b any, im any, ty any) any {
	if (i >= n) {
		return alCons(im, ty)
	} else {
		ins := xaAirVInstAt(insts, i)
		r := xaBeLeafIvCfgDsts(xaAirInstDsts(ins), b, ins, im, ty)
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafIvCfgInsts(insts, alWrap((i + 1)), n, b, alHead(r), alTail(r))
		}
	}
}

// Record each destination of one instruction.
func xaBeLeafIvCfgDsts(ds any, b any, ins any, im any, ty any) any {
	if (ds == nil) {
		return alCons(im, ty)
	} else if ((xaAirVDstName(alHead(ds)) == nil) || alHas(ty, xaAirVDstName(alHead(ds)))) {
		return alSym("fail")
	} else {
		return xaBeLeafIvCfgDsts(
			alTail(ds),
			b,
			ins,
			alPut(im, xaAirVDstName(alHead(ds)), alCons(b, ins)),
			alPut(ty, xaAirVDstName(alHead(ds)), alStr(xaAirVDstType(alHead(ds)))),
		)
	}
}

// Record successor refs `(slot tgt args)` of b and predecessor refs `(b slot args)` of each target.
func xaBeLeafIvCfgEdges(refs any, b any, bi any, sm any, pm any) any {
	if (refs == nil) {
		return alCons(func() any { if alHas(sm, b) { return sm }; return alPut(sm, b, nil) }(), pm)
	} else {
		r := alHead(refs)
		tgt := func() any { if alHas(bi, nth(1, r)) { return alGet(bi, nth(1, r)) }; return nil }()
		if (tgt == nil) {
			return alSym("fail")
		} else {
			return xaBeLeafIvCfgEdges(
				alTail(refs),
				b,
				bi,
				alPut(sm, b, xaAppendFast(
					func() any { if alHas(sm, b) { return alGet(sm, b) }; return nil }(),
					[]any{[]any{nth(0, r), tgt, nth(2, r)}},
				)),
				alPut(pm, tgt, xaAppendFast(
					func() any { if alHas(pm, tgt) { return alGet(pm, tgt) }; return nil }(),
					[]any{[]any{b, nth(0, r), nth(2, r)}},
				)),
			)
		}
	}
}

// Map each SSA name to the list of block indices whose instructions or terminator read it.
func xaBeLeafIvCfgUses(blks any, b any, nb any, um any) any {
	if (b >= nb) {
		return um
	} else {
		blk := xaAirVBlkAt(blks, b)
		u1 := xaBeLeafIvUsesInsts(xaAirBlkInsts(blk), 0, xaAirVNinsts(xaAirBlkInsts(blk)), b, um)
		return xaBeLeafIvCfgUses(
			blks,
			alWrap((b + 1)),
			nb,
			xaBeLeafIvUsesOps(xaAirTermArgs(xaAirBlkTerm(blk)), b, u1),
		)
	}
}

// Add the reads of instructions i..n-1 of block b.
func xaBeLeafIvUsesInsts(insts any, i any, n any, b any, um any) any {
	if (i >= n) {
		return um
	} else {
		return xaBeLeafIvUsesInsts(
			insts,
			alWrap((i + 1)),
			n,
			b,
			xaBeLeafIvUsesOps(xaAirInstArgs(xaAirVInstAt(insts, i)), b, um),
		)
	}
}

// Add every `(var x)` inside operand list os (block-ref arguments included) as a read in block b.
func xaBeLeafIvUsesOps(os any, b any, um any) any {
	if (os == nil) {
		return um
	} else if (!pairp(alHead(os))) {
		return xaBeLeafIvUsesOps(alTail(os), b, um)
	} else if (alEq(alHead(alHead(os)), alSym("var")) && stringp(nth(1, alHead(os)))) {
		v := nth(1, alHead(os))
		return xaBeLeafIvUsesOps(
			alTail(os),
			b,
			alPut(um, v, alCons(b, func() any { if alHas(um, v) { return alGet(um, v) }; return nil }())),
		)
	} else if alEq(alHead(alHead(os)), alSym("blk-ref")) {
		return xaBeLeafIvUsesOps(xaAppendFast(nth(2, alHead(os)), alTail(os)), b, um)
	} else if alEq(alHead(alHead(os)), alSym("sw-arm")) {
		return xaBeLeafIvUsesOps(xaAppendFast(alTail(alTail(alHead(os))), alTail(os)), b, um)
	} else {
		return xaBeLeafIvUsesOps(alTail(os), b, um)
	}
}

// Add indirect SSA reads in block b (compare operands of `br`/`l.select`, 3-hop `select-eval` operands, and `mid`
// subtraction base) so the worklist always revisits b when an indirect input widens without changing intermediate facts.
func xaBeLeafIvCfgXuses(cfg any, b any, nb any, um any) any {
	if (b >= nb) {
		return um
	} else {
		blk := xaAirVBlkAt(alGet(cfg, "blks"), b)
		tm := xaAirBlkTerm(blk)
		ta := xaAirTermArgs(tm)
		u1 := func() any { if (alEqual(alStr(xaAirTermOp(tm)), "br") && pairp(ta)) { return xaBeLeafIvXusesCmp(cfg, alHead(ta), b, um) }; return um }()
		insts := xaAirBlkInsts(blk)
		return xaBeLeafIvCfgXuses(
			cfg,
			alWrap((b + 1)),
			nb,
			xaBeLeafIvXusesInsts(cfg, insts, 0, xaAirVNinsts(insts), b, u1),
		)
	}
}

// Record block b as a reader of SSA name v without consecutive duplicates.
func xaBeLeafIvUsesAdd(um any, v any, b any) any {
	cur := func() any { if alHas(um, v) { return alGet(um, v) }; return nil }()
	if (pairp(cur) && (alHead(cur) == b)) {
		return um
	} else {
		return alPut(um, v, alCons(b, cur))
	}
}

// Add operand o to block b's reader map when o is `(var x)`.
func xaBeLeafIvXusesOp(o any, b any, um any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var")) && stringp(nth(1, o))) {
		return xaBeLeafIvUsesAdd(um, nth(1, o), b)
	} else {
		return um
	}
}

// Unwrap up to `fuel` single-predecessor non-entry block parameters (fuel is charged per parameter followed) to reach
// `(l.sar|l.shr (var w) (i 3))`: returns `(cons op wop)` or nil.
func xaBeLeafIvSar3Src(cfg any, vn any, fuel any) any {
	if (vn == nil) {
		return nil
	} else {
		ins := xaBeLeafIvDef(cfg, vn)
		if alTruthy(ins) {
			op := alStr(xaAirInstOp(ins))
			as := func() any { if (alEqual(op, "l.sar") || alEqual(op, "l.shr")) { return xaBeLeafIvVargs(ins) }; return nil }()
			if (pairp(as) &&
				pairp(alTail(as)) &&
				alEqual(xaBeLeafIvShcnt(nth(1, as)), 3) &&
				pairp(alHead(as)) &&
				alEq(alHead(alHead(as)), alSym("var")) &&
				alEqual(xaBeLeafIvOty(cfg, alHead(as)), "i64")) {
				return alCons(op, alHead(as))
			} else {
				return nil
			}
		} else {
			pb := xaBeLeafIvDefBlk(cfg, vn)
			prs := func() any { if (pb > 0) { return xaBeLeafIvPreds(cfg, pb) }; return nil }()
			if (pairp(prs) && (alTail(prs) == nil) && (fuel > 0)) {
				bps := xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), pb))
				j := xaBeLeafIvPidx(bps, vn, 0)
				a := func() any { if (alTruthy(j) && (j < xaListLen(nth(2, alHead(prs))))) { return nth(j, nth(2, alHead(prs))) }; return nil }()
				if (pairp(a) && alEq(alHead(a), alSym("var"))) {
					return xaBeLeafIvSar3Src(cfg, nth(1, a), alWrap((fuel - 1)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

func xaBeLeafIvPidx(ps any, vn any, i any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVParamName(alHead(ps)), vn) {
		return i
	} else {
		return xaBeLeafIvPidx(alTail(ps), vn, alWrap((i + 1)))
	}
}

// Add compare operands of condition operand oc (when defined by a compare instruction) to block b's reader map,
// including the base word of `(l.sar|l.shr w 3)` so back-propagated refinements revisit b if `w` widens.
func xaBeLeafIvXusesCmpOp(cfg any, o any, b any, um any) any {
	u1 := xaBeLeafIvXusesOp(o, b, um)
	sr := func() any { if (pairp(o) && alEq(alHead(o), alSym("var"))) { return xaBeLeafIvSar3Src(cfg, nth(1, o), 4) }; return nil }()
	if alTruthy(sr) {
		return xaBeLeafIvXusesOp(alTail(sr), b, u1)
	} else {
		return u1
	}
}

func xaBeLeafIvXusesCmp(cfg any, oc any, b any, um any) any {
	cv := func() any { if (pairp(oc) && alEq(alHead(oc), alSym("var"))) { return nth(1, oc) }; return nil }()
	ci := func() any { if alTruthy(cv) { return xaBeLeafIvDef(cfg, cv) }; return nil }()
	cop := func() any { if alTruthy(ci) { return alStr(xaAirInstOp(ci)) }; return "" }()
	cas := func() any { if alTruthy(ci) { return xaBeLeafIvVargs(ci) }; return nil }()
	if (alTruthy(ci) && alTruthy(xaBeLeafIvCmpOpP(cop)) && pairp(cas) && pairp(alTail(cas))) {
		return xaBeLeafIvXusesCmpOp(cfg, nth(1, cas), b, xaBeLeafIvXusesCmpOp(cfg, alHead(cas), b, um))
	} else {
		return um
	}
}

// Tail-recursive 3-hop `select-eval` indirect-reader collector over worklist wl of `(operand . fuel)` pairs.
func xaBeLeafIvXusesSel(cfg any, wl any, b any, um any) any {
	if (wl == nil) {
		return um
	} else {
		o := alHead(alHead(wl))
		fuel := alTail(alHead(wl))
		rest := alTail(wl)
		if ((fuel <= 0) || (!(pairp(o) && alEq(alHead(o), alSym("var"))))) {
			return xaBeLeafIvXusesSel(cfg, rest, b, um)
		} else {
			k := xaBeLeafIvCkey(cfg, nth(1, o))
			ins := xaBeLeafIvDef(cfg, k)
			op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
			as := func() any { if alTruthy(ins) { return xaBeLeafIvVargs(ins) }; return nil }()
			f1 := alWrap((fuel - 1))
			if ((alEqual(op, "l.fix.word") ||
					alEqual(op, "l.sar") ||
					alEqual(op, "l.shr") ||
					alEqual(op, "l.shl")) &&
				pairp(as)) {
				return xaBeLeafIvXusesSel(
					cfg,
					alCons(alCons(alHead(as), f1), rest),
					b,
					xaBeLeafIvXusesOp(alHead(as), b, um),
				)
			} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && pairp(as) && pairp(alTail(as))) {
				return xaBeLeafIvXusesSel(
					cfg,
					alCons(alCons(alHead(as), f1), alCons(alCons(nth(1, as), f1), rest)),
					b,
					xaBeLeafIvXusesOp(nth(1, as), b, xaBeLeafIvXusesOp(alHead(as), b, um)),
				)
			} else {
				return xaBeLeafIvXusesSel(cfg, rest, b, um)
			}
		}
	}
}

// Add the indirect `b` operand of `mid`'s `(l.sub b a)` under `l.and`/`l.shl` + `l.sar` to block b's reader map.
func xaBeLeafIvXusesMid(cfg any, om any, b any, um any) any {
	if (!(pairp(om) && alEq(alHead(om), alSym("var")))) {
		return um
	} else {
		mi := xaBeLeafIvDef(cfg, nth(1, om))
		mop := func() any { if alTruthy(mi) { return alStr(xaAirInstOp(mi)) }; return "" }()
		mas := func() any { if alTruthy(mi) { return xaAirInstArgs(mi) }; return nil }()
		hn := func() any {
			if (alEqual(mop, "l.and") && pairp(mas) && pairp(alTail(mas))) {
				if (pairp(alHead(mas)) && alEq(alHead(alHead(mas)), alSym("var"))) {
					return nth(1, alHead(mas))
				} else if (pairp(nth(1, mas)) && alEq(alHead(nth(1, mas)), alSym("var"))) {
					return nth(1, nth(1, mas))
				} else {
					return nil
				}
			} else if (alEqual(mop, "l.shl") &&
				pairp(mas) &&
				pairp(alHead(mas)) &&
				alEq(alHead(alHead(mas)), alSym("var"))) {
				return nth(1, alHead(mas))
			} else {
				return nth(1, om)
			}
		}()
		hi := func() any { if alTruthy(hn) { return xaBeLeafIvDef(cfg, hn) }; return nil }()
		has := func() any { if (alTruthy(hi) && alEqual(alStr(xaAirInstOp(hi)), "l.sar")) { return xaAirInstArgs(hi) }; return nil }()
		di := func() any { if (pairp(has) && pairp(alHead(has)) && alEq(alHead(alHead(has)), alSym("var"))) { return xaBeLeafIvDef(cfg, nth(1, alHead(has))) }; return nil }()
		das := func() any { if (alTruthy(di) && alEqual(alStr(xaAirInstOp(di)), "l.sub")) { return xaAirInstArgs(di) }; return nil }()
		if pairp(das) {
			return xaBeLeafIvXusesOp(alHead(das), b, um)
		} else {
			return um
		}
	}
}

// Add the indirect base operand `x` of a strength-reduced `(l.shl x (imm-i k))` operand to block b's reader map.
func xaBeLeafIvXusesSr(cfg any, om any, b any, um any) any {
	if (!(pairp(om) && alEq(alHead(om), alSym("var")))) {
		return um
	} else {
		si := xaBeLeafIvDef(cfg, nth(1, om))
		sas := func() any { if (alTruthy(si) && alEqual(alStr(xaAirInstOp(si)), "l.shl")) { return xaAirInstArgs(si) }; return nil }()
		if (pairp(sas) && pairp(alTail(sas))) {
			return xaBeLeafIvXusesOp(alHead(sas), b, um)
		} else {
			return um
		}
	}
}

// Scan instructions i..n-1 of block b for `l.select`, `mid`, and strength-reduced linear-combination indirect SSA reads.
func xaBeLeafIvXusesInsts(cfg any, insts any, i any, n any, b any, um any) any {
	if (i >= n) {
		return um
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaBeLeafIvVargs(ins)
		u1 := func() any {
			if (alEqual(op, "l.select") && pairp(as) && pairp(alTail(as)) && pairp(alTail(alTail(as)))) {
				u0 := xaBeLeafIvXusesCmp(cfg, alHead(as), b, um)
				return xaBeLeafIvXusesSel(cfg, []any{alCons(nth(1, as), 3), alCons(nth(2, as), 3)}, b, u0)
			} else if (alEqual(op, "l.add") && pairp(as) && pairp(alTail(as))) {
				u0 := xaBeLeafIvXusesMid(cfg, alHead(as), b, xaBeLeafIvXusesMid(cfg, nth(1, as), b, um))
				return xaBeLeafIvXusesSr(cfg, alHead(as), b, xaBeLeafIvXusesSr(cfg, nth(1, as), b, u0))
			} else if (alEqual(op, "l.sub") && pairp(as) && pairp(alTail(as))) {
				return xaBeLeafIvXusesSr(cfg, alHead(as), b, xaBeLeafIvXusesSr(cfg, nth(1, as), b, um))
			} else {
				return um
			}
		}()
		return xaBeLeafIvXusesInsts(cfg, insts, alWrap((i + 1)), n, b, u1)
	}
}

// Successor refs / predecessor refs of block b.
func xaBeLeafIvSuccs(cfg any, b any) any {
	m := alGet(cfg, "succ")
	if alHas(m, b) {
		return alGet(m, b)
	} else {
		return nil
	}
}

func xaBeLeafIvPreds(cfg any, b any) any {
	m := alGet(cfg, "pred")
	if alHas(m, b) {
		return alGet(m, b)
	} else {
		return nil
	}
}

// Reverse postorder of the blocks reachable from entry (iterative DFS).
func xaBeLeafIvRpo(cfg any) any {
	return xaBeLeafIvRpoLoop(
		cfg,
		[]any{alCons(0, xaBeLeafIvSuccs(cfg, 0))},
		alPut(map[any]any{}, 0, true),
		nil,
	)
}

func xaBeLeafIvRpoLoop(cfg any, stk any, seen any, post any) any {
	if (stk == nil) {
		return post
	} else {
		top := alHead(stk)
		b := alHead(top)
		rs := alTail(top)
		if (rs == nil) {
			return xaBeLeafIvRpoLoop(cfg, alTail(stk), seen, alCons(b, post))
		} else if alHas(seen, nth(1, alHead(rs))) {
			return xaBeLeafIvRpoLoop(cfg, alCons(alCons(b, alTail(rs)), alTail(stk)), seen, post)
		} else {
			s := nth(1, alHead(rs))
			return xaBeLeafIvRpoLoop(
				cfg,
				alCons(alCons(s, xaBeLeafIvSuccs(cfg, s)), alCons(alCons(b, alTail(rs)), alTail(stk))),
				alPut(seen, s, true),
				post,
			)
		}
	}
}

// Map block -> RPO position.
func xaBeLeafIvRpoPos(rpo any, i any, m any) any {
	if (rpo == nil) {
		return m
	} else {
		return xaBeLeafIvRpoPos(alTail(rpo), alWrap((i + 1)), alPut(m, alHead(rpo), i))
	}
}

// Immediate dominators over the RPO (Cooper-Harvey-Kennedy), restricted to reachable predecessors.
func xaBeLeafIvIdom(cfg any, rpo any, pos any) any {
	return xaBeLeafIvIdomFix(cfg, alTail(rpo), pos, alPut(map[any]any{}, 0, 0), 0)
}

func xaBeLeafIvIdomFix(cfg any, rest any, pos any, idom any, guard any) any {
	r := xaBeLeafIvIdomPass(cfg, rest, pos, idom, nil)
	if ((!alTruthy(alTail(r))) || (guard > 1024)) {
		return alHead(r)
	} else {
		return xaBeLeafIvIdomFix(cfg, rest, pos, alHead(r), alWrap((guard + 1)))
	}
}

func xaBeLeafIvIdomPass(cfg any, bs any, pos any, idom any, chg any) any {
	if (bs == nil) {
		return alCons(idom, chg)
	} else {
		b := alHead(bs)
		nd := xaBeLeafIvIdomPreds(xaBeLeafIvPreds(cfg, b), pos, idom, nil)
		if ((nd == nil) || (alHas(idom, b) && alEqual(alGet(idom, b), nd))) {
			return xaBeLeafIvIdomPass(cfg, alTail(bs), pos, idom, chg)
		} else {
			return xaBeLeafIvIdomPass(cfg, alTail(bs), pos, alPut(idom, b, nd), true)
		}
	}
}

func xaBeLeafIvIdomPreds(ps any, pos any, idom any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (!(alHas(idom, alHead(alHead(ps))))) {
		return xaBeLeafIvIdomPreds(alTail(ps), pos, idom, acc)
	} else if (acc == nil) {
		return xaBeLeafIvIdomPreds(alTail(ps), pos, idom, alHead(alHead(ps)))
	} else {
		return xaBeLeafIvIdomPreds(alTail(ps), pos, idom, xaBeLeafIvIsect(alHead(alHead(ps)), acc, pos, idom))
	}
}

func xaBeLeafIvIsect(a any, b any, pos any, idom any) any {
	if (a == b) {
		return a
	} else if (alGet(pos, a) > alGet(pos, b)) {
		return xaBeLeafIvIsect(alGet(idom, a), b, pos, idom)
	} else {
		return xaBeLeafIvIsect(a, alGet(idom, b), pos, idom)
	}
}

// True when block a dominates block b (both reachable).
func xaBeLeafIvDomP(idom any, a any, b any) any {
	if (a == b) {
		return true
	} else if ((!(alHas(idom, b))) || (b == 0)) {
		return nil
	} else {
		return xaBeLeafIvDomP(idom, a, alGet(idom, b))
	}
}

// Reducibility gate (Sol R3-5): every RPO-retreating edge must target a dominator of its source, which is
// equivalent to every cyclic SCC having a single dominating header at every nesting level.
func xaBeLeafIvReducibleP(cfg any, rpo any, pos any, idom any) any {
	if (rpo == nil) {
		return true
	} else if alTruthy(xaBeLeafIvRetreatOkP(xaBeLeafIvSuccs(cfg, alHead(rpo)), alHead(rpo), pos, idom)) {
		return xaBeLeafIvReducibleP(cfg, alTail(rpo), pos, idom)
	} else {
		return nil
	}
}

func xaBeLeafIvRetreatOkP(rs any, b any, pos any, idom any) any {
	if (rs == nil) {
		return true
	} else if ((alGet(pos, nth(1, alHead(rs))) <= alGet(pos, b)) &&
		(!(alTruthy(xaBeLeafIvDomP(idom, nth(1, alHead(rs)), b))))) {
		return nil
	} else {
		return xaBeLeafIvRetreatOkP(alTail(rs), b, pos, idom)
	}
}

// Defining instruction of SSA name nm, or nil for a parameter.
func xaBeLeafIvDef(cfg any, nm any) any {
	m := alGet(cfg, "ins")
	if alHas(m, nm) {
		return alTail(alGet(m, nm))
	} else {
		return nil
	}
}

// Defining block of nm (instruction def or block/function parameter; -1 only for unknown names).
func xaBeLeafIvDefBlk(cfg any, nm any) any {
	m := alGet(cfg, "ins")
	pm := alGet(cfg, "pblk")
	if alHas(m, nm) {
		return alHead(alGet(m, nm))
	} else if (alTruthy(pm) && alHas(pm, nm)) {
		return alGet(pm, nm)
	} else {
		return -1
	}
}

// AIR type string of SSA name nm, or "".
func xaBeLeafIvTy(cfg any, nm any) any {
	m := alGet(cfg, "ty")
	if alHas(m, nm) {
		return alGet(m, nm)
	} else {
		return ""
	}
}

// Operand-1 SSA name of instruction ins when it is `(var x)`, else nil.
func xaBeLeafIvA0var(ins any) any {
	a := xaAirInstArgs(ins)
	if (pairp(a) && pairp(alHead(a)) && alEq(alHead(alHead(a)), alSym("var"))) {
		return nth(1, alHead(a))
	} else {
		return nil
	}
}

// vb-m key of an `i64` word: `(l.val.bits v)` shares the key of `v`; other names key themselves.
func xaBeLeafIvKey(cfg any, nm any) any {
	return xaBeLeafIvKeyF(cfg, nm, 64)
}

func xaBeLeafIvKeyF(cfg any, nm any, fuel any) any {
	ins := xaBeLeafIvDef(cfg, nm)
	if (alTruthy(ins) &&
		(fuel > 0) &&
		alEqual(alStr(xaAirInstOp(ins)), "l.val.bits") &&
		alTruthy(xaBeLeafIvA0var(ins))) {
		return xaBeLeafIvVkeyF(cfg, xaBeLeafIvA0var(ins), alWrap((fuel - 1)))
	} else {
		return nm
	}
}

// vb-m key of a `val`: `h.refine` is identity on the word; `l.fix.word` clears the low three bits and therefore
// keeps its own key (evaluated by `xa-be-leaf-iv-mask8` in `inst-eval`, never conflated with an unmasked input).
func xaBeLeafIvVkey(cfg any, v any) any {
	return xaBeLeafIvVkeyF(cfg, v, 64)
}

func xaBeLeafIvVkeyF(cfg any, v any, fuel any) any {
	ins := xaBeLeafIvDef(cfg, v)
	op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
	if ((ins == nil) || (fuel <= 0) || (xaBeLeafIvA0var(ins) == nil)) {
		return v
	} else if alEqual(op, "h.refine") {
		return xaBeLeafIvVkeyF(cfg, xaBeLeafIvA0var(ins), alWrap((fuel - 1)))
	} else {
		return v
	}
}

// Exact 64-bit `w & ~7` transfer for `l.fix.word`: Euclidean `floor8` matches two's-complement bit clearing on both
// signed and unsigned bounds and sets `Z = true`.
func xaBeLeafIvMask8(a any) any {
	return xaBeLeafIvNorm(
		xaBeLeafIvFloor8(xaBeLeafIvLo(a)),
		xaBeLeafIvFloor8(xaBeLeafIvHi(a)),
		xaBeLeafIvFloor8(xaBeLeafIvUlo(a)),
		xaBeLeafIvFloor8(xaBeLeafIvUhi(a)),
		true,
	)
}

// Canonical key of any SSA name by its type (val names use the val congruence).
func xaBeLeafIvCkey(cfg any, nm any) any {
	if alEqual(xaBeLeafIvTy(cfg, nm), "val") {
		return xaBeLeafIvVkey(cfg, nm)
	} else {
		return xaBeLeafIvKey(cfg, nm)
	}
}

// Stored base AV of key k (top when not yet computed).
func xaBeLeafIvBase(st any, k any) any {
	vals := alGet(st, "vals")
	if alHas(vals, k) {
		return alGet(vals, k)
	} else {
		return xaBeLeafIvTop()
	}
}

// AV of operand o under refinement map env: immediates by their word, nil/val consts by their word.
func xaBeLeafIvOpvEnv(st any, env any, o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		return xaBeLeafIvConst(nth(1, o))
	} else if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		k := xaBeLeafIvCkey(alGet(st, "cfg"), nth(1, o))
		b := xaBeLeafIvBase(st, k)
		if (alTruthy(env) && alHas(env, k)) {
			return xaBeLeafIvMeet(b, alGet(env, k))
		} else {
			return b
		}
	} else {
		return xaBeLeafIvTop()
	}
}

// Stored refinement map at the entry of block b.
func xaBeLeafIvEnv(st any, b any) any {
	m := alGet(st, "env")
	if alHas(m, b) {
		return alGet(m, b)
	} else {
		return map[any]any{}
	}
}

// AV of operand o used in block b (base value met with every refinement dominating b).
func xaBeLeafIvAt(st any, b any, o any) any {
	return xaBeLeafIvOpvEnv(st, xaBeLeafIvEnv(st, b), o)
}

// Operand type string (immediates are `i64`).
func xaBeLeafIvOty(cfg any, o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i"))) {
		return "i64"
	} else if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		return xaBeLeafIvTy(cfg, nth(1, o))
	} else {
		return ""
	}
}

// Meet one refinement into a refinement map.
func xaBeLeafIvEnvAdd(env any, k any, v any) any {
	if alHas(env, k) {
		return alPut(env, k, xaBeLeafIvMeet(alGet(env, k), v))
	} else {
		return alPut(env, k, v)
	}
}

// Meet every entry of refinement map b into a (either may be 'bot).
func xaBeLeafIvEnvMerge(a any, b any) any {
	if (alEq(a, alSym("bot")) || alEq(b, alSym("bot"))) {
		return alSym("bot")
	} else {
		return xaBeLeafIvEnvMergeKs(a, b, mapKeys(b))
	}
}

func xaBeLeafIvEnvMergeKs(a any, b any, ks any) any {
	if (ks == nil) {
		return a
	} else {
		a1 := xaBeLeafIvEnvAdd(a, alHead(ks), alGet(b, alHead(ks)))
		if alEq(alGet(a1, alHead(ks)), alSym("bot")) {
			return alSym("bot")
		} else {
			return xaBeLeafIvEnvMergeKs(a1, b, alTail(ks))
		}
	}
}

// Operand list of ins with a leading `(imm-type ...)` dropped.
func xaBeLeafIvVargs(ins any) any {
	a := xaAirInstArgs(ins)
	if (pairp(a) && pairp(alHead(a)) && alEq(alHead(alHead(a)), alSym("imm-type"))) {
		return alTail(a)
	} else {
		return a
	}
}

// Abstract result of one instruction under env: a list of `('av key AV)` / `('bc name const)` facts.
func xaBeLeafIvInstEval(st any, env any, ins any) any {
	cfg := alGet(st, "cfg")
	op := alStr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	d0 := func() any { if pairp(ds) { return xaAirVDstName(alHead(ds)) }; return nil }()
	dty := func() any { if pairp(ds) { return alStr(xaAirVDstType(alHead(ds))) }; return "" }()
	as := xaBeLeafIvVargs(ins)
	oa := func() any { if pairp(as) { return alHead(as) }; return nil }()
	ob := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
	if (d0 == nil) {
		return nil
	} else if (alEqual(op, "l.val.bits") || alEqual(op, "h.refine")) {
		return nil
	} else if alEqual(op, "l.fix.word") {
		a := xaBeLeafIvOpvEnv(st, env, oa)
		m := xaBeLeafIvMask8(a)
		t0 := xaBeX64AttrFlagP(xaAirInstAttrs(ins), "tag0")
		return []any{
			[]any{
				alSym("av"),
				d0,
				func() any { if (alTruthy(t0) && (!alTruthy(xaBeLeafIvZ(a)))) { return xaBeLeafIvJoin(a, m) }; return m }(),
			},
		}
	} else if (alEqual(op, "l.add.ovf") || alEqual(op, "l.sub.ovf") || alEqual(op, "l.mul.ovf")) {
		a := xaBeLeafIvOpvEnv(st, env, oa)
		b := xaBeLeafIvOpvEnv(st, env, ob)
		if (pairp(alTail(ds)) &&
			alEqual(xaBeLeafIvOty(cfg, oa), "i64") &&
			alEqual(xaBeLeafIvOty(cfg, ob), "i64")) {
			return []any{
				[]any{alSym("av"), d0, xaBeLeafIvOvfVal(op, a, b)},
				[]any{
					alSym("bc"),
					xaAirVDstName(nth(1, ds)),
					func() any { if alTruthy(xaBeLeafIvOvfFitsP(op, a, b)) { return alSym("false") }; return nil }(),
				},
			}
		} else {
			return []any{[]any{alSym("av"), d0, xaBeLeafIvTop()}}
		}
	} else if alEqual(dty, "b1") {
		if (alTruthy(xaBeLeafIvCmpOpP(op)) &&
			alEqual(xaBeLeafIvOty(cfg, oa), "i64") &&
			alEqual(xaBeLeafIvOty(cfg, ob), "i64")) {
			return []any{
				[]any{
					alSym("bc"),
					d0,
					xaBeLeafIvCmpEval(op, xaBeLeafIvOpvEnv(st, env, oa), xaBeLeafIvOpvEnv(st, env, ob)),
				},
			}
		} else {
			return []any{[]any{alSym("bc"), d0, nil}}
		}
	} else if alEqual(op, "h.const") {
		return []any{[]any{alSym("av"), d0, xaBeLeafIvHconst(oa, dty)}}
	} else if (alEqual(op, "l.select") && (!(alEqual(dty, "i64") || alEqual(dty, "val")))) {
		return []any{[]any{alSym("av"), d0, xaBeLeafIvTop()}}
	} else if alEqual(op, "l.select") {
		c := xaBeLeafIvB1Of(st, oa)
		if alEq(c, alSym("true")) {
			return []any{[]any{alSym("av"), d0, xaBeLeafIvOpvEnv(st, env, ob)}}
		} else if alEq(c, alSym("false")) {
			return []any{[]any{alSym("av"), d0, xaBeLeafIvOpvEnv(st, env, nth(2, as))}}
		} else {
			return []any{[]any{alSym("av"), d0, xaBeLeafIvSelectEval(st, env, cfg, oa, ob, nth(2, as))}}
		}
	} else if (alEqual(op, "l.zext") && alEqual(dty, "i64") && alEqual(xaBeLeafIvOty(cfg, oa), "b1")) {
		c := xaBeLeafIvB1Of(st, oa)
		return []any{
			[]any{
				alSym("av"),
				d0,
				func() any {
					if alEq(c, alSym("true")) {
						return xaBeLeafIvConst(1)
					} else if alEq(c, alSym("false")) {
						return xaBeLeafIvConst(0)
					} else {
						return xaBeLeafIvNorm(0, 1, 0, 1, nil)
					}
				}(),
			},
		}
	} else if alEqual(dty, "i64") {
		va := xaBeLeafIvOpvEnv(st, env, oa)
		vb := func() any { if (ob == nil) { return nil }; return xaBeLeafIvOpvEnv(st, env, ob) }()
		r0 := xaBeLeafIvXfer(op, va, vb, oa, ob, xaBeLeafIvOty(cfg, oa))
		gm := func() any { if alEqual(op, "l.sub") { return xaBeLeafIvGmRem(cfg, oa, ob, va) }; return nil }()
		mr := func() any { if alEqual(op, "l.sub") { return xaBeLeafIvMaskRem(cfg, oa, ob, va) }; return nil }()
		md := func() any { if alEqual(op, "l.add") { return xaBeLeafIvMid(st, env, cfg, oa, ob) }; return nil }()
		sr := func() any { if (alEqual(op, "l.add") || alEqual(op, "l.sub")) { return xaBeLeafIvSrLin(st, env, cfg, alEqual(op, "l.sub"), oa, ob) }; return nil }()
		r1 := func() any { if alTruthy(gm) { return xaBeLeafIvMeet(r0, gm) }; return r0 }()
		r2 := func() any { if alTruthy(mr) { return xaBeLeafIvMeet(r1, mr) }; return r1 }()
		r3 := func() any { if alTruthy(md) { return xaBeLeafIvMeet(r2, md) }; return r2 }()
		return []any{
			[]any{
				alSym("av"),
				d0,
				func() any { if alTruthy(sr) { return xaBeLeafIvMeet(r3, sr) }; return r3 }(),
			},
		}
	} else {
		return []any{[]any{alSym("av"), d0, xaBeLeafIvTop()}}
	}
}

// Decompose operand o as `(base-var-op . scale)` for strength-reduced `(l.shl x (imm-i k))` (`1 <= k <= 62`) or `x` (`scale = 1`).
func xaBeLeafIvShlFactor(cfg any, o any) any {
	if (!(pairp(o) && alEq(alHead(o), alSym("var")))) {
		return nil
	} else {
		si := xaBeLeafIvDef(cfg, nth(1, o))
		sas := func() any { if (alTruthy(si) && alEqual(alStr(xaAirInstOp(si)), "l.shl")) { return xaAirInstArgs(si) }; return nil }()
		k := func() any {
			if (pairp(sas) &&
				pairp(alTail(sas)) &&
				pairp(alHead(sas)) &&
				alEq(alHead(alHead(sas)), alSym("var"))) {
				return xaBeLeafIvShcnt(nth(1, sas))
			} else {
				return nil
			}
		}()
		if ((!(k == nil)) && (k >= 1) && (k <= 62)) {
			return alCons(alHead(sas), xaBeLeafIvPow2(k))
		} else {
			return alCons(o, 1)
		}
	}
}

// Strength-reduced linear combination `(l.sub|l.add (l.shl x k1) (l.shl x k2))` / `(l.sub|l.add (l.shl x k) x)` / `(l.sub x x)`
// on the same canonical `vb-m` base key `x`: in Z / 2^64 Z, `(ca * x mod 2^64) +/- (cb * x mod 2^64) == ((ca +/- cb) * x) mod 2^64`,
// yielding exact signed and unsigned bounds whenever the combined product `c * x` does not wrap 64-bit bounds.
func xaBeLeafIvSrLin(st any, env any, cfg any, subP any, oa any, ob any) any {
	fa := xaBeLeafIvShlFactor(cfg, oa)
	fb := xaBeLeafIvShlFactor(cfg, ob)
	if (!(alTruthy(fa) &&
		alTruthy(fb) &&
		alEqual(xaBeLeafIvCkey(cfg, nth(1, alHead(fa))), xaBeLeafIvCkey(cfg, nth(1, alHead(fb)))))) {
		return nil
	} else {
		c := func() any { if alTruthy(subP) { return (alTail(fa) - alTail(fb)) }; return (alTail(fa) + alTail(fb)) }()
		if (c <= 0) {
			return nil
		} else {
			vx := xaBeLeafIvOpvEnv(st, env, alHead(fa))
			z := alOr(xaBeLeafIvZ(vx), func() any { return (alMod(c, 8) == 0) })
			sv := xaBeLeafIvSv(true, (xaBeLeafIvLo(vx) * c), (xaBeLeafIvHi(vx) * c), z)
			return xaBeLeafIvSu(sv, true, (xaBeLeafIvUlo(vx) * c), (xaBeLeafIvUhi(vx) * c), z)
		}
	}
}

// Path-sensitive `l.select c x y`: when `c` is defined by an `i64` compare `(op a b)`, refine `env` for the true and
// false arms and re-evaluate `x` under `et` and `y` under `ef` (including up to 3 hops of pure local `l.sar`/`l.sub`/
// `l.add`/`l.fix.word` expressions so `(select (x >= 2^31) (x - 2^32) x)` and `(select (r < n) r 0)` keep exact bounds).
func xaBeLeafIvSelectEval(st any, env any, cfg any, oc any, ox any, oy any) any {
	cv := func() any { if (pairp(oc) && alEq(alHead(oc), alSym("var"))) { return nth(1, oc) }; return nil }()
	ci := func() any { if alTruthy(cv) { return xaBeLeafIvDef(cfg, cv) }; return nil }()
	cop := func() any { if alTruthy(ci) { return alStr(xaAirInstOp(ci)) }; return "" }()
	cas := func() any { if alTruthy(ci) { return xaBeLeafIvVargs(ci) }; return nil }()
	cmpP := alAnd(
		ci,
		func() any {
			return alAnd(
				xaBeLeafIvCmpOpP(cop),
				func() any {
					return (pairp(cas) &&
						pairp(alTail(cas)) &&
						alEqual(xaBeLeafIvOty(cfg, alHead(cas)), "i64") &&
						alEqual(xaBeLeafIvOty(cfg, nth(1, cas)), "i64"))
				},
			)
		},
	)
	if (!alTruthy(cmpP)) {
		return xaBeLeafIvJoin(xaBeLeafIvOpvEnv(st, env, ox), xaBeLeafIvOpvEnv(st, env, oy))
	} else {
		xv := xaBeLeafIvOpvEnv(st, env, alHead(cas))
		yv := xaBeLeafIvOpvEnv(st, env, nth(1, cas))
		rt := func() any { if (alEq(xv, alSym("bot")) || alEq(yv, alSym("bot"))) { return alSym("bot") }; return xaBeLeafIvRfMap(st, env, cfg, cas, xaBeLeafIvRefine(cop, xv, yv, true)) }()
		rf := func() any { if (alEq(xv, alSym("bot")) || alEq(yv, alSym("bot"))) { return alSym("bot") }; return xaBeLeafIvRfMap(st, env, cfg, cas, xaBeLeafIvRefine(cop, xv, yv, nil)) }()
		et := func() any { if alEq(rt, alSym("bot")) { return alSym("bot") }; return xaBeLeafIvEnvMerge(env, rt) }()
		ef := func() any { if alEq(rf, alSym("bot")) { return alSym("bot") }; return xaBeLeafIvEnvMerge(env, rf) }()
		vx := func() any { if alEq(et, alSym("bot")) { return alSym("bot") }; return xaBeLeafIvSelOp(st, et, cfg, ox, 3) }()
		vy := func() any { if alEq(ef, alSym("bot")) { return alSym("bot") }; return xaBeLeafIvSelOp(st, ef, cfg, oy, 3) }()
		if alEq(vx, alSym("bot")) {
			if alEq(vy, alSym("bot")) {
				return xaBeLeafIvTop()
			} else {
				return vy
			}
		} else if alEq(vy, alSym("bot")) {
			return vx
		} else {
			return xaBeLeafIvJoin(vx, vy)
		}
	}
}

func xaBeLeafIvSelOp(st any, env any, cfg any, o any, fuel any) any {
	base := xaBeLeafIvOpvEnv(st, env, o)
	if (alEq(base, alSym("bot")) || (fuel <= 0) || (!(pairp(o) && alEq(alHead(o), alSym("var"))))) {
		return base
	} else {
		r := xaBeLeafIvSelOpStep(st, env, cfg, xaBeLeafIvCkey(cfg, nth(1, o)), alWrap((fuel - 1)))
		if alTruthy(r) {
			return xaBeLeafIvMeet(base, r)
		} else {
			return base
		}
	}
}

func xaBeLeafIvSelOpStep(st any, env any, cfg any, k any, fuel any) any {
	ins := xaBeLeafIvDef(cfg, k)
	op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
	as := func() any { if alTruthy(ins) { return xaBeLeafIvVargs(ins) }; return nil }()
	if (alEqual(op, "l.fix.word") && pairp(as)) {
		a := xaBeLeafIvSelOp(st, env, cfg, alHead(as), fuel)
		if alEq(a, alSym("bot")) {
			return alSym("bot")
		} else {
			m := xaBeLeafIvMask8(a)
			t0 := xaBeX64AttrFlagP(xaAirInstAttrs(ins), "tag0")
			if (alTruthy(t0) && (!alTruthy(xaBeLeafIvZ(a)))) {
				return xaBeLeafIvJoin(a, m)
			} else {
				return m
			}
		}
	} else if ((alEqual(op, "l.sar") || alEqual(op, "l.shr") || alEqual(op, "l.shl")) &&
		pairp(as) &&
		pairp(alTail(as))) {
		a := xaBeLeafIvSelOp(st, env, cfg, alHead(as), fuel)
		if alEq(a, alSym("bot")) {
			return alSym("bot")
		} else {
			return xaBeLeafIvShift(op, a, nth(1, as))
		}
	} else if ((alEqual(op, "l.add") || alEqual(op, "l.sub")) && pairp(as) && pairp(alTail(as))) {
		a := xaBeLeafIvSelOp(st, env, cfg, alHead(as), fuel)
		b := xaBeLeafIvSelOp(st, env, cfg, nth(1, as), fuel)
		if (alEq(a, alSym("bot")) || alEq(b, alSym("bot"))) {
			return alSym("bot")
		} else {
			return xaBeLeafIvAddsub(alEqual(op, "l.sub"), a, b)
		}
	} else {
		return nil
	}
}

// Verify exact Granlund-Montgomery constant-divisor unsigned remainder `x - q * d` (from `-O2` strength reduction of
// `l.urem` by constant d >= 2): checks exact arbitrary-precision bounds proving `q == floor(x / d)` for every unsigned
// word x <= uhi(x) (this analysis's own bound, so bounded-dividend magics from `xa-air-opt-kd-div-rw` qualify),
// returning `U = [0, min(uhi(x), d - 1)]`, or nil when the shape or inequality does not hold.
func xaBeLeafIvGmRem(cfg any, oa any, ob any, va any) any {
	xk := func() any { if (pairp(oa) && alEq(alHead(oa), alSym("var"))) { return xaBeLeafIvCkey(cfg, nth(1, oa)) }; return nil }()
	qdi := func() any { if (alTruthy(xk) && pairp(ob) && alEq(alHead(ob), alSym("var"))) { return xaBeLeafIvDef(cfg, nth(1, ob)) }; return nil }()
	dw := xaBeLeafIvGmQd(cfg, qdi)
	q := func() any {
		if (alTruthy(dw) &&
			(alTail(dw) >= 2) &&
			pairp(alHead(dw)) &&
			alEq(alHead(alHead(dw)), alSym("var"))) {
			return nth(1, alHead(dw))
		} else {
			return nil
		}
	}()
	d := func() any { if alTruthy(q) { return alTail(dw) }; return nil }()
	if (alTruthy(q) &&
		alTruthy(xaBeLeafIvGmQOkP(
			cfg,
			q,
			xk,
			d,
			func() any { if vecp(va) { return xaBeLeafIvUhi(va) }; return nil }(),
		))) {
		return xaBeLeafIvNorm(
			xaBeLeafIvSmin(),
			xaBeLeafIvSmax(),
			0,
			xaBeLeafIvMin(xaBeLeafIvUhi(va), (d - 1)),
			nil,
		)
	} else {
		return nil
	}
}

// `(q-op . d)` when instruction `qdi` computes `q * d` (mod 2^64) for a constant d: `(l.mul q d)` (either order), or
// the strength-reduced `(l.add (l.shl q k) q)` (d = 2^k + 1, either add order) or `(l.sub (l.shl q k) q)` (d = 2^k - 1).
// Every matched product instruction must have one full-width `i64` destination (a narrow one would wrap).
func xaBeLeafIvGmQd(cfg any, qdi any) any {
	op := func() any { if alTruthy(qdi) { return alStr(xaAirInstOp(qdi)) }; return "" }()
	as := func() any { if alTruthy(qdi) { return xaAirInstArgs(qdi) }; return nil }()
	if (!(pairp(as) && pairp(alTail(as)) && alTruthy(xaBeLeafIvGmI64DstP(qdi)))) {
		return nil
	} else if alEqual(op, "l.mul") {
		if alTruthy(xaBeLeafIvImmw(nth(1, as))) {
			return alCons(alHead(as), alTail(xaBeLeafIvImmw(nth(1, as))))
		} else if alTruthy(xaBeLeafIvImmw(alHead(as))) {
			return alCons(nth(1, as), alTail(xaBeLeafIvImmw(alHead(as))))
		} else {
			return nil
		}
	} else if alEqual(op, "l.sub") {
		return xaBeLeafIvGmShq(cfg, alHead(as), nth(1, as), true)
	} else if alEqual(op, "l.add") {
		r := xaBeLeafIvGmShq(cfg, alHead(as), nth(1, as), nil)
		if alTruthy(r) {
			return r
		} else {
			return xaBeLeafIvGmShq(cfg, nth(1, as), alHead(as), nil)
		}
	} else {
		return nil
	}
}

// `(qop . 2^k -/+ 1)` when `sop` names `(l.shl q (imm k))` for the same SSA variable q as `qop` and 1 <= k <= 62.
func xaBeLeafIvGmShq(cfg any, sop any, qop any, subP any) any {
	si := func() any { if (pairp(sop) && alEq(alHead(sop), alSym("var"))) { return xaBeLeafIvDef(cfg, nth(1, sop)) }; return nil }()
	sas := func() any { if (alTruthy(si) && alEqual(alStr(xaAirInstOp(si)), "l.shl") && alTruthy(xaBeLeafIvGmI64DstP(si))) { return xaAirInstArgs(si) }; return nil }()
	k := func() any { if (pairp(sas) && pairp(alTail(sas))) { return xaBeLeafIvShcnt(nth(1, sas)) }; return nil }()
	if (alTruthy(k) &&
		(k >= 1) &&
		(k <= 62) &&
		pairp(qop) &&
		alEq(alHead(qop), alSym("var")) &&
		pairp(alHead(sas)) &&
		alEq(alHead(alHead(sas)), alSym("var")) &&
		alEqual(nth(1, alHead(sas)), nth(1, qop))) {
		return alCons(qop, func() any { if alTruthy(subP) { return (xaBeLeafIvPow2(k) - 1) }; return (xaBeLeafIvPow2(k) + 1) }())
	} else {
		return nil
	}
}

// True when instruction `i` has exactly one destination and its type is `i64`.
func xaBeLeafIvGmI64DstP(i any) any {
	ds := xaAirInstDsts(i)
	return (pairp(ds) && (alTail(ds) == nil) && alEqual(alStr(xaAirVDstType(alHead(ds))), "i64"))
}

// True when SSA name q computes exact `floor(x / d)` for every u64 word x <= xhi by either the simple
// `(umulh x m) >> sh` or add-shift `(t1 + ((x - t1) >> 1)) >> sh` Granlund-Montgomery sequence, every step `i64`.
func xaBeLeafIvGmQOkP(cfg any, q any, xk any, d any, xhi any) any {
	qi := xaBeLeafIvDef(cfg, q)
	qop := func() any { if alTruthy(qi) { return alStr(xaAirInstOp(qi)) }; return "" }()
	qas := func() any { if alTruthy(qi) { return xaAirInstArgs(qi) }; return nil }()
	sh := func() any {
		if (alEqual(qop, "l.shr") &&
			pairp(qas) &&
			pairp(alTail(qas)) &&
			pairp(alHead(qas)) &&
			alEq(alHead(alHead(qas)), alSym("var"))) {
			return xaBeLeafIvShcnt(nth(1, qas))
		} else {
			return nil
		}
	}()
	shOk := alOr((sh == nil), func() any { return xaBeLeafIvGmI64DstP(qi) })
	src := func() any { if (!(sh == nil)) { return nth(1, alHead(qas)) }; return q }()
	shn := func() any { if (!(sh == nil)) { return sh }; return 0 }()
	m1 := xaBeLeafIvGmUmulh(cfg, src, xk)
	m2 := func() any { if alTruthy(m1) { return nil }; return xaBeLeafIvGmAddsh(cfg, src, xk) }()
	if (!alTruthy(shOk)) {
		return nil
	} else if (!(m1 == nil)) {
		return xaBeLeafIvGmIneq(m1, xaBeLeafIvPow2(alWrap((64 + shn))), d, xhi)
	} else if (!(m2 == nil)) {
		return xaBeLeafIvGmIneq((xaBeLeafIvP64() + m2), xaBeLeafIvPow2(alWrap((65 + shn))), d, xhi)
	} else {
		return nil
	}
}

// Exact GM inequality for effective multiplier M and power P: `M * d >= P` and `kmax * (M * d - P) + (d - 1) * M < P`
// with kmax = floor(min(xhi, 2^64 - 1) / d) for dividends x <= xhi (x = k*d + r, k <= kmax, r <= d - 1).
func xaBeLeafIvGmIneq(m any, p any, d any, xhi any) any {
	md := (m * d)
	xm := func() any { if (numberp(xhi) && (xhi >= 0) && (xhi < xaBeLeafIvUmax())) { return xhi }; return xaBeLeafIvUmax() }()
	return ((md >= p) && (((xaBeLeafIvFdiv(xm, d) * (md - p)) + ((d - 1) * m)) < p))
}

// Match `src = (l.umulh x (imm-i m))` (either operand order) for key xk, returning unsigned m or nil.
func xaBeLeafIvGmUmulh(cfg any, src any, xk any) any {
	i := xaBeLeafIvDef(cfg, src)
	as := func() any { if (alTruthy(i) && alEqual(alStr(xaAirInstOp(i)), "l.umulh") && alTruthy(xaBeLeafIvGmI64DstP(i))) { return xaAirInstArgs(i) }; return nil }()
	if (!(pairp(as) && pairp(alTail(as)))) {
		return nil
	} else if (pairp(alHead(as)) &&
		alEq(alHead(alHead(as)), alSym("var")) &&
		alEqual(xaBeLeafIvCkey(cfg, nth(1, alHead(as))), xk) &&
		alTruthy(xaBeLeafIvImmw(nth(1, as)))) {
		return alTail(xaBeLeafIvImmw(nth(1, as)))
	} else if (pairp(nth(1, as)) &&
		alEq(alHead(nth(1, as)), alSym("var")) &&
		alEqual(xaBeLeafIvCkey(cfg, nth(1, nth(1, as))), xk) &&
		alTruthy(xaBeLeafIvImmw(alHead(as)))) {
		return alTail(xaBeLeafIvImmw(alHead(as)))
	} else {
		return nil
	}
}

// Match `src = (l.add t1 (l.shr (l.sub x t1) (i 1)))` (either add order) where `t1 = (l.umulh x m)`, returning m or nil.
func xaBeLeafIvGmAddsh(cfg any, src any, xk any) any {
	i := xaBeLeafIvDef(cfg, src)
	as := func() any { if (alTruthy(i) && alEqual(alStr(xaAirInstOp(i)), "l.add") && alTruthy(xaBeLeafIvGmI64DstP(i))) { return xaAirInstArgs(i) }; return nil }()
	if (pairp(as) &&
		pairp(alTail(as)) &&
		pairp(alHead(as)) &&
		alEq(alHead(alHead(as)), alSym("var")) &&
		pairp(nth(1, as)) &&
		alEq(alHead(nth(1, as)), alSym("var"))) {
		a := xaBeLeafIvGmAddsh1(cfg, nth(1, alHead(as)), nth(1, nth(1, as)), xk)
		if alTruthy(a) {
			return a
		} else {
			return xaBeLeafIvGmAddsh1(cfg, nth(1, nth(1, as)), nth(1, alHead(as)), xk)
		}
	} else {
		return nil
	}
}

func xaBeLeafIvGmAddsh1(cfg any, t1 any, t3 any, xk any) any {
	m := xaBeLeafIvGmUmulh(cfg, t1, xk)
	i3 := func() any { if alTruthy(m) { return xaBeLeafIvDef(cfg, t3) }; return nil }()
	a3 := func() any { if (alTruthy(i3) && alEqual(alStr(xaAirInstOp(i3)), "l.shr") && alTruthy(xaBeLeafIvGmI64DstP(i3))) { return xaAirInstArgs(i3) }; return nil }()
	t2 := func() any {
		if (pairp(a3) &&
			pairp(alTail(a3)) &&
			pairp(alHead(a3)) &&
			alEq(alHead(alHead(a3)), alSym("var")) &&
			alEqual(xaBeLeafIvShcnt(nth(1, a3)), 1)) {
			return nth(1, alHead(a3))
		} else {
			return nil
		}
	}()
	i2 := func() any { if alTruthy(t2) { return xaBeLeafIvDef(cfg, t2) }; return nil }()
	a2 := func() any { if (alTruthy(i2) && alEqual(alStr(xaAirInstOp(i2)), "l.sub") && alTruthy(xaBeLeafIvGmI64DstP(i2))) { return xaAirInstArgs(i2) }; return nil }()
	if (pairp(a2) &&
		pairp(alTail(a2)) &&
		pairp(alHead(a2)) &&
		alEq(alHead(alHead(a2)), alSym("var")) &&
		alEqual(xaBeLeafIvCkey(cfg, nth(1, alHead(a2))), xk) &&
		pairp(nth(1, a2)) &&
		alEq(alHead(nth(1, a2)), alSym("var")) &&
		alEqual(nth(1, nth(1, a2)), t1)) {
		return m
	} else {
		return nil
	}
}

// Unwrap single-source non-entry block parameters and `l.val.bits`/`h.refine` congruence (up to `fuel` hops).
func xaBeLeafIvSsrc(cfg any, nm any, fuel any) any {
	k := xaBeLeafIvCkey(cfg, nm)
	if (fuel <= 0) {
		return k
	} else {
		pb := alGet(cfg, "pblk")
		b := func() any { if alHas(pb, k) { return alGet(pb, k) }; return nil }()
		if ((b == nil) || (b == 0)) {
			return k
		} else {
			ps := xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b))
			j := xaBeLeafIvPidxName(ps, k, 0)
			src := func() any { if alTruthy(j) { return xaBeLeafIvSingleEdgeVar(xaBeLeafIvPreds(cfg, b), j, nil) }; return nil }()
			if (alTruthy(src) && (!(alEqual(src, k)))) {
				return xaBeLeafIvSsrc(cfg, src, alWrap((fuel - 1)))
			} else {
				return k
			}
		}
	}
}

func xaBeLeafIvPidxName(ps any, nm any, j any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaAirVParamName(alHead(ps)), nm) {
		return j
	} else {
		return xaBeLeafIvPidxName(alTail(ps), nm, alWrap((j + 1)))
	}
}

func xaBeLeafIvSingleEdgeVar(pr any, j any, acc any) any {
	if (pr == nil) {
		return acc
	} else {
		a := nth(j, nth(2, alHead(pr)))
		vn := func() any { if (pairp(a) && alEq(alHead(a), alSym("var"))) { return nth(1, a) }; return nil }()
		if (alTruthy(vn) && ((acc == nil) || alEqual(vn, acc))) {
			return xaBeLeafIvSingleEdgeVar(alTail(pr), j, vn)
		} else {
			return nil
		}
	}
}

// Non-negative mask remainder `x - (x & m)` when `lo(x) >= 0`: since `0 <= (x & m) <= x` for every 64-bit mask `m`,
// `0 <= x - (x & m) <= x` (preserving `Z` when `x` and `m` preserve low 3 zero bits, and capping `hi <= (-m) - 1`
// when `m < 0` is `-2^k`, e.g. `m = -8` or `m = -64`). Follows single-source block parameters and `l.fix.word`.
func xaBeLeafIvMaskRem(cfg any, oa any, ob any, va any) any {
	if (!((xaBeLeafIvLo(va) >= 0) &&
		pairp(oa) &&
		alEq(alHead(oa), alSym("var")) &&
		pairp(ob) &&
		alEq(alHead(ob), alSym("var")))) {
		return nil
	} else {
		xk := xaBeLeafIvSsrc(cfg, nth(1, oa), 8)
		bk0 := xaBeLeafIvSsrc(cfg, nth(1, ob), 8)
		bi0 := xaBeLeafIvDef(cfg, bk0)
		fwP := alAnd(
			bi0,
			func() any {
				return alAnd(
					alEqual(alStr(xaAirInstOp(bi0)), "l.fix.word"),
					func() any {
						return xaBeLeafIvA0var(bi0)
					},
				)
			},
		)
		bk := func() any { if alTruthy(fwP) { return xaBeLeafIvSsrc(cfg, xaBeLeafIvA0var(bi0), 4) }; return bk0 }()
		bi := xaBeLeafIvDef(cfg, bk)
		bas := func() any { if (alTruthy(bi) && alEqual(alStr(xaAirInstOp(bi)), "l.and")) { return xaAirInstArgs(bi) }; return nil }()
		mw0 := func() any {
			if (pairp(bas) && pairp(alTail(bas))) {
				if (pairp(alHead(bas)) &&
					alEq(alHead(alHead(bas)), alSym("var")) &&
					alEqual(xaBeLeafIvSsrc(cfg, nth(1, alHead(bas)), 8), xk) &&
					alTruthy(xaBeLeafIvImmw(nth(1, bas)))) {
					return alHead(xaBeLeafIvImmw(nth(1, bas)))
				} else if (pairp(nth(1, bas)) &&
					alEq(alHead(nth(1, bas)), alSym("var")) &&
					alEqual(xaBeLeafIvSsrc(cfg, nth(1, nth(1, bas)), 8), xk) &&
					alTruthy(xaBeLeafIvImmw(alHead(bas)))) {
					return alHead(xaBeLeafIvImmw(alHead(bas)))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		mw := func() any {
			if (mw0 == nil) {
				return nil
			} else if alTruthy(fwP) {
				return xaBeLeafIvFloor8(mw0)
			} else {
				return mw0
			}
		}()
		if (mw == nil) {
			return nil
		} else {
			negP := ((mw < 0) && (mw > xaBeLeafIvSmin()))
			p := func() any { if alTruthy(negP) { return (0 - mw) }; return 0 }()
			pow2P := alAnd(negP, func() any { return ((p > 0) && (xaBeLeafIvBcm((p - 1), 0) == (p - 1))) })
			hi := func() any { if alTruthy(pow2P) { return xaBeLeafIvMin(xaBeLeafIvHi(va), (p - 1)) }; return xaBeLeafIvHi(va) }()
			return xaBeLeafIvSv(true, 0, hi, alAnd(xaBeLeafIvZ(va), func() any { return (alMod(mw, 8) == 0) }))
		}
	}
}

// Binary-search midpoint convexity bound for `a + ((b - a) >>_arith k)`, `a + (((b - a) >>_arith k) & -8)`, or
// `a + (((b - a) >>_arith k0) << 3)` (either operand order, `1 <= k <= 63`, `k0 > 3`): when `b - a` cannot overflow
// signed 64-bit, the result stays within `[min(lo(a), lo(b)), max(hi(a), hi(b) - step)]` where `step = 8` for masked
// or `<< 3` tag-0 words (`Z(a) && Z(b)`) and `1` otherwise (proven for both `a < b` and `a >= b`). Returns AV or nil.
func xaBeLeafIvMid(st any, env any, cfg any, oa any, ob any) any {
	r := xaBeLeafIvMid1(st, env, cfg, oa, ob)
	if alTruthy(r) {
		return r
	} else {
		return xaBeLeafIvMid1(st, env, cfg, ob, oa)
	}
}

func xaBeLeafIvMid1(st any, env any, cfg any, oa any, om any) any {
	if (!(pairp(oa) && alEq(alHead(oa), alSym("var")) && pairp(om) && alEq(alHead(om), alSym("var")))) {
		return nil
	} else {
		ak := xaBeLeafIvCkey(cfg, nth(1, oa))
		mi := xaBeLeafIvDef(cfg, nth(1, om))
		mop := func() any { if alTruthy(mi) { return alStr(xaAirInstOp(mi)) }; return "" }()
		mas := func() any { if alTruthy(mi) { return xaAirInstArgs(mi) }; return nil }()
		m8P := alAnd(
			alEqual(mop, "l.and"),
			func() any {
				return alAnd(
					pairp(mas),
					func() any {
						return alAnd(
							pairp(alTail(mas)),
							func() any {
								return alOr(
									alAnd(
										pairp(alHead(mas)),
										func() any {
											return alAnd(
												alEq(alHead(alHead(mas)), alSym("var")),
												func() any {
													return alAnd(
														xaBeLeafIvImmw(nth(1, mas)),
														func() any {
															return (alHead(xaBeLeafIvImmw(nth(1, mas))) == -8)
														},
													)
												},
											)
										},
									),
									func() any {
										return alAnd(
											pairp(nth(1, mas)),
											func() any {
												return alAnd(
													alEq(alHead(nth(1, mas)), alSym("var")),
													func() any {
														return alAnd(
															xaBeLeafIvImmw(alHead(mas)),
															func() any {
																return (alHead(xaBeLeafIvImmw(alHead(mas))) == -8)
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
		shS := func() any {
			if (alEqual(mop, "l.shl") &&
				pairp(mas) &&
				pairp(alTail(mas)) &&
				pairp(alHead(mas)) &&
				alEq(alHead(alHead(mas)), alSym("var"))) {
				return xaBeLeafIvShcnt(nth(1, mas))
			} else {
				return nil
			}
		}()
		shP := alAnd(shS, func() any { return ((shS >= 1) && (shS <= 62)) })
		hn := func() any {
			if alTruthy(m8P) {
				if (pairp(alHead(mas)) && alEq(alHead(alHead(mas)), alSym("var"))) {
					return nth(1, alHead(mas))
				} else {
					return nth(1, nth(1, mas))
				}
			} else if alTruthy(shP) {
				return nth(1, alHead(mas))
			} else {
				return nth(1, om)
			}
		}()
		hi := xaBeLeafIvDef(cfg, hn)
		has := func() any { if (alTruthy(hi) && alEqual(alStr(xaAirInstOp(hi)), "l.sar")) { return xaAirInstArgs(hi) }; return nil }()
		k0 := func() any {
			if (pairp(has) &&
				pairp(alTail(has)) &&
				pairp(alHead(has)) &&
				alEq(alHead(alHead(has)), alSym("var"))) {
				return xaBeLeafIvShcnt(nth(1, has))
			} else {
				return nil
			}
		}()
		k := func() any {
			if (k0 == nil) {
				return nil
			} else if alTruthy(shP) {
				if (k0 > shS) {
					return alWrap((k0 - shS))
				} else {
					return nil
				}
			} else {
				return k0
			}
		}()
		align8P := alOr(m8P, func() any { return alAnd(shP, func() any { return (shS == 3) }) })
		di := func() any { if (alTruthy(k) && (k >= 1) && (k <= 63)) { return xaBeLeafIvDef(cfg, nth(1, alHead(has))) }; return nil }()
		das := func() any { if (alTruthy(di) && alEqual(alStr(xaAirInstOp(di)), "l.sub")) { return xaAirInstArgs(di) }; return nil }()
		if (pairp(das) &&
			pairp(alTail(das)) &&
			pairp(nth(1, das)) &&
			alEq(alHead(nth(1, das)), alSym("var")) &&
			alEqual(xaBeLeafIvCkey(cfg, nth(1, nth(1, das))), ak)) {
			va := xaBeLeafIvOpvEnv(st, env, oa)
			vb := xaBeLeafIvOpvEnv(st, env, alHead(das))
			if (alEq(va, alSym("bot")) || alEq(vb, alSym("bot"))) {
				return nil
			} else {
				alo := xaBeLeafIvLo(va)
				ahi := xaBeLeafIvHi(va)
				blo := xaBeLeafIvLo(vb)
				bhi := xaBeLeafIvHi(vb)
				za := xaBeLeafIvZ(va)
				zb := xaBeLeafIvZ(vb)
				noOvf := (((bhi - alo) <= xaBeLeafIvSmax()) && ((blo - ahi) >= xaBeLeafIvSmin()))
				if (!alTruthy(noOvf)) {
					return nil
				} else if (alTruthy(align8P) && alTruthy(za) && alTruthy(zb)) {
					return xaBeLeafIvSv(true, xaBeLeafIvMin(alo, blo), xaBeLeafIvMax(ahi, (bhi - 8)), true)
				} else if (!(alTruthy(m8P) || alTruthy(shP))) {
					return xaBeLeafIvSv(true, xaBeLeafIvMin(alo, blo), xaBeLeafIvMax(ahi, (bhi - 1)), nil)
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Word AV of an `h.const`: an in-range `val` fixnum is the word `8n` (Z), out-of-range `imm-i` is top (a BigInt),
// `imm-nil` is the word 7, `imm-t` is the symbolic `sym-t` (top, Z false); an `i64` immediate is its word.
func xaBeLeafIvHconst(o any, dty any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && alEqual(dty, "val")) {
		if alTruthy(xaBeLeafIvFixP(nth(1, o))) {
			return xaBeLeafIvConst((8 * nth(1, o)))
		} else {
			return xaBeLeafIvTop()
		}
	} else if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o))) {
		return xaBeLeafIvConst(nth(1, o))
	} else if (pairp(o) && alEq(alHead(o), alSym("imm-nil"))) {
		return xaBeLeafIvConst(7)
	} else {
		return xaBeLeafIvTop()
	}
}

// Proven b1 constant of operand o ('true / 'false / nil).
func xaBeLeafIvB1Of(st any, o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		m := alGet(st, "bc")
		if alHas(m, nth(1, o)) {
			return alGet(m, nth(1, o))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Branch facts of block p: `(decision rf-true rf-false)`; decision 'true / 'false / nil, each rf a refinement map
// or 'bot. Rule (f) zero-trip continuation edges are 'bot and their continuation facts are met into their slot.
func xaBeLeafIvBrInfo(st any, p any) any {
	cfg := alGet(st, "cfg")
	tm := xaAirBlkTerm(xaAirVBlkAt(alGet(cfg, "blks"), p))
	ta := xaAirTermArgs(tm)
	cv := func() any {
		if (alEqual(alStr(xaAirTermOp(tm)), "br") &&
			pairp(ta) &&
			pairp(alHead(ta)) &&
			alEq(alHead(alHead(ta)), alSym("var"))) {
			return nth(1, alHead(ta))
		} else {
			return nil
		}
	}()
	ins := func() any { if alTruthy(cv) { return xaBeLeafIvDef(cfg, cv) }; return nil }()
	op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
	as := func() any { if alTruthy(ins) { return xaBeLeafIvVargs(ins) }; return nil }()
	cmpP := alAnd(
		ins,
		func() any {
			return alAnd(
				xaBeLeafIvCmpOpP(op),
				func() any {
					return (pairp(as) &&
						pairp(alTail(as)) &&
						alEqual(xaBeLeafIvOty(cfg, alHead(as)), "i64") &&
						alEqual(xaBeLeafIvOty(cfg, nth(1, as)), "i64"))
				},
			)
		},
	)
	env := xaBeLeafIvEnv(st, p)
	xv := func() any { if alTruthy(cmpP) { return xaBeLeafIvOpvEnv(st, env, alHead(as)) }; return nil }()
	yv := func() any { if alTruthy(cmpP) { return xaBeLeafIvOpvEnv(st, env, nth(1, as)) }; return nil }()
	rt := func() any { if alTruthy(cmpP) { return xaBeLeafIvRfMap(st, env, cfg, as, xaBeLeafIvRefine(op, xv, yv, true)) }; return map[any]any{} }()
	rf := func() any { if alTruthy(cmpP) { return xaBeLeafIvRfMap(st, env, cfg, as, xaBeLeafIvRefine(op, xv, yv, nil)) }; return map[any]any{} }()
	b1 := func() any { if (cv == nil) { return nil }; return xaBeLeafIvB1Of(st, alHead(ta)) }()
	d0 := func() any {
		if (cv == nil) {
			return nil
		} else if alEq(rt, alSym("bot")) {
			return alSym("false")
		} else if alEq(rf, alSym("bot")) {
			return alSym("true")
		} else {
			return b1
		}
	}()
	ef := alGet(st, "ef")
	e1 := func() any { if alHas(ef, alCat(alStr(p), ":1")) { return alGet(ef, alCat(alStr(p), ":1")) }; return nil }()
	e2 := func() any { if alHas(ef, alCat(alStr(p), ":2")) { return alGet(ef, alCat(alStr(p), ":2")) }; return nil }()
	rt1 := func() any {
		if alEq(d0, alSym("false")) {
			return alSym("bot")
		} else if (e1 == nil) {
			return rt
		} else {
			return xaBeLeafIvEnvMerge(rt, e1)
		}
	}()
	rf1 := func() any {
		if alEq(d0, alSym("true")) {
			return alSym("bot")
		} else if (e2 == nil) {
			return rf
		} else {
			return xaBeLeafIvEnvMerge(rf, e2)
		}
	}()
	return []any{
		func() any {
			if alEq(rt1, alSym("bot")) {
				if alEq(rf1, alSym("bot")) {
					return d0
				} else {
					return alSym("false")
				}
			} else if alEq(rf1, alSym("bot")) {
				return alSym("true")
			} else {
				return d0
			}
		}(),
		rt1,
		rf1,
	}
}

// Add `(ckey o) -> av` to refinement map `m`; when `o = (var vn)` is `(l.sar|l.shr (var w) (i 3))` with `Z(w) = true`
// under `(st, env)`, also back-propagate the exact 8x word bounds onto `ckey(w)`.
func xaBeLeafIvRfAdd(st any, env any, cfg any, m any, o any, av any) any {
	if (alEq(m, alSym("bot")) || alEq(av, alSym("bot"))) {
		return alSym("bot")
	} else if (!(pairp(o) && alEq(alHead(o), alSym("var")))) {
		return m
	} else {
		vn := nth(1, o)
		k := xaBeLeafIvCkey(cfg, vn)
		m1 := xaBeLeafIvEnvAdd(m, k, av)
		if alEq(alGet(m1, k), alSym("bot")) {
			return alSym("bot")
		} else {
			sr := xaBeLeafIvSar3Src(cfg, vn, 4)
			op := func() any { if alTruthy(sr) { return alHead(sr) }; return "" }()
			wop := func() any { if alTruthy(sr) { return alTail(sr) }; return nil }()
			wv := func() any { if alTruthy(wop) { return xaBeLeafIvOpvEnv(st, env, wop) }; return nil }()
			if (vecp(wv) && alTruthy(xaBeLeafIvZ(wv))) {
				wav := func() any {
					if alEqual(op, "l.sar") {
						return xaBeLeafIvNorm((8 * xaBeLeafIvLo(av)), (8 * xaBeLeafIvHi(av)), 0, xaBeLeafIvUmax(), true)
					} else {
						return xaBeLeafIvNorm(
							xaBeLeafIvSmin(),
							xaBeLeafIvSmax(),
							(8 * xaBeLeafIvUlo(av)),
							(8 * xaBeLeafIvUhi(av)),
							true,
						)
					}
				}()
				wk := xaBeLeafIvCkey(cfg, nth(1, wop))
				m2 := func() any { if alEq(wav, alSym("bot")) { return alSym("bot") }; return xaBeLeafIvEnvAdd(m1, wk, wav) }()
				if (alEq(m2, alSym("bot")) || alEq(alGet(m2, wk), alSym("bot"))) {
					return alSym("bot")
				} else {
					return m2
				}
			} else {
				return m1
			}
		}
	}
}

// Refinement map `key -> AV` for the variable operands of a refined compare pair (or 'bot when same-key meet is empty).
func xaBeLeafIvRfMap(st any, env any, cfg any, as any, pr any) any {
	if alEq(pr, alSym("bot")) {
		return alSym("bot")
	} else if (pr == nil) {
		return map[any]any{}
	} else {
		return xaBeLeafIvRfAdd(
			st,
			env,
			cfg,
			xaBeLeafIvRfAdd(st, env, cfg, map[any]any{}, alHead(as), alHead(pr)),
			nth(1, as),
			alTail(pr),
		)
	}
}

// Refinement map of edge (p, slot), or 'bot when p is unreached or the edge is proven never taken.
func xaBeLeafIvEdgeRf(st any, p any, slot any) any {
	if (!(alHas(alGet(st, "reach"), p))) {
		return alSym("bot")
	} else if ((slot == 1) || (slot == 2)) {
		bi := xaBeLeafIvBrInfo(st, p)
		if (slot == 1) {
			return nth(1, bi)
		} else {
			return nth(2, bi)
		}
	} else {
		return map[any]any{}
	}
}

// Refinement map in force on edge (p, slot) at the end of p (p's entry env met with the edge's own refinement, then
// closed under p's checked `n > 0 => ptr >= 8` implications).
func xaBeLeafIvEdgeEnv(st any, p any, slot any) any {
	e0 := xaBeLeafIvEnvMerge(xaBeLeafIvEnv(st, p), xaBeLeafIvEdgeRf(st, p, slot))
	if alEq(e0, alSym("bot")) {
		return alSym("bot")
	} else {
		return xaBeLeafIvApplyImp(st, p, e0)
	}
}

// Checked `n > 0 => p >= 8` implication map stored at block b (`n-ckey -> list of p-ckeys`).
func xaBeLeafIvImpOf(st any, b any) any {
	m := alGet(st, "imp")
	if (alTruthy(m) && alHas(m, b)) {
		return alGet(m, b)
	} else {
		return map[any]any{}
	}
}

func xaBeLeafIvImpHasP(im any, n any, pk any) any {
	return alAnd(alHas(im, n), func() any { return xaBeX64LeafInP(pk, alGet(im, n)) })
}

// Modus ponens on edge env e0 at block p's exit using p's checked live-in implications `im`: tightens `pk` to
// `lo >= 8` whenever `lo(n) > 0` directly for `n` in `im`, or when a refined key `rk` in `e0` with `lo(rk) > 0`
// reaches a live-in parent `n` in `im` along a current-iteration non-negative sub-count chain.
func xaBeLeafIvApplyImp(st any, p any, e0 any) any {
	im := xaBeLeafIvImpOf(st, p)
	if (alLen(im) == 0) {
		return e0
	} else {
		e1 := xaBeLeafIvApplyImpKs(st, im, mapKeys(im), e0)
		if alEq(e1, alSym("bot")) {
			return alSym("bot")
		} else {
			cfg := alGet(st, "cfg")
			pm := xaBeLeafIvImpPidx(cfg, xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), p)), 0, map[any]any{})
			return xaBeLeafIvApplyImpE0(cfg, st, p, pm, im, mapKeys(e1), e1)
		}
	}
}

func xaBeLeafIvApplyImpKs(st any, im any, ks any, e0 any) any {
	if ((ks == nil) || alEq(e0, alSym("bot"))) {
		return e0
	} else {
		av := xaBeLeafIvOpvEnv(st, e0, []any{alSym("var"), alHead(ks)})
		if alEq(av, alSym("bot")) {
			return alSym("bot")
		} else if (xaBeLeafIvLo(av) > 0) {
			return xaBeLeafIvApplyImpKs(st, im, alTail(ks), xaBeLeafIvApplyImpPs(st, alGet(im, alHead(ks)), e0))
		} else {
			return xaBeLeafIvApplyImpKs(st, im, alTail(ks), e0)
		}
	}
}

func xaBeLeafIvApplyImpE0(cfg any, st any, p any, pm any, im any, rks any, e0 any) any {
	if ((rks == nil) || alEq(e0, alSym("bot"))) {
		return e0
	} else {
		av := func() any { if alHas(im, alHead(rks)) { return nil }; return xaBeLeafIvOpvEnv(st, e0, []any{alSym("var"), alHead(rks)}) }()
		if alEq(av, alSym("bot")) {
			return alSym("bot")
		} else if (alTruthy(av) && (xaBeLeafIvLo(av) > 0)) {
			par := xaBeLeafIvImpChainParent(cfg, st, p, pm, e0, im, alHead(rks), 4)
			return xaBeLeafIvApplyImpE0(
				cfg,
				st,
				p,
				pm,
				im,
				alTail(rks),
				func() any { if alTruthy(par) { return xaBeLeafIvApplyImpPs(st, alGet(im, par), e0) }; return e0 }(),
			)
		} else {
			return xaBeLeafIvApplyImpE0(cfg, st, p, pm, im, alTail(rks), e0)
		}
	}
}

// Find a live-in parent key `n` in `im` implied by `nk > 0` at block `p`'s exit under `e0`, or nil.
func xaBeLeafIvImpChainParent(cfg any, st any, p any, pm any, e0 any, im any, nk any, fuel any) any {
	if (alTruthy(xaBeLeafIvImpLiveInP(st, p, pm, nk)) && alHas(im, nk)) {
		return nk
	} else if (fuel <= 0) {
		return nil
	} else {
		db := xaBeLeafIvDefBlk(cfg, nk)
		if ((db >= 0) && alTruthy(xaBeLeafIvDomP(alGet(st, "idom"), db, p))) {
			par := xaBeLeafIvImpSubSrc(cfg, st, e0, nk)
			if (alTruthy(par) && (!(alEqual(par, nk)))) {
				return xaBeLeafIvImpChainParent(cfg, st, p, pm, e0, im, par, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

func xaBeLeafIvApplyImpPs(st any, pks any, e0 any) any {
	if ((pks == nil) || alEq(e0, alSym("bot"))) {
		return e0
	} else {
		pk := alHead(pks)
		av := xaBeLeafIvOpvEnv(st, e0, []any{alSym("var"), pk})
		nv := func() any {
			if alEq(av, alSym("bot")) {
				return alSym("bot")
			} else if (xaBeLeafIvLo(av) >= 8) {
				return av
			} else {
				return xaBeLeafIvCs(av, nil, 8, xaBeLeafIvSmax())
			}
		}()
		if alEq(nv, alSym("bot")) {
			return alSym("bot")
		} else if alTruthy(xaBeLeafIvEqv(nv, av)) {
			return xaBeLeafIvApplyImpPs(st, alTail(pks), e0)
		} else {
			return xaBeLeafIvApplyImpPs(st, alTail(pks), xaBeLeafIvEnvAdd(e0, pk, nv))
		}
	}
}

// Candidate `tagged-56-ptr` pointer keys (entry `c-ptr` params plus pass-through block params receiving them).
func xaBeLeafIvImpSeedPs(cfg any, seeds any) any {
	p0 := xaBeLeafIvImpEntryPs(cfg, xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), 0)), seeds, nil)
	if (p0 == nil) {
		return nil
	} else {
		return xaBeLeafIvImpGrowPs(cfg, p0, 8)
	}
}

func xaBeLeafIvImpEntryPs(cfg any, ps any, seeds any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		pn := xaAirVParamName(alHead(ps))
		sv := func() any { if alHas(seeds, pn) { return alGet(seeds, pn) }; return nil }()
		ptrP := alAnd(
			sv,
			func() any {
				return alAnd(
					xaBeLeafIvZ(sv),
					func() any {
						return ((xaBeLeafIvLo(sv) == 0) && (xaBeLeafIvHi(sv) == 576460752303423480))
					},
				)
			},
		)
		return xaBeLeafIvImpEntryPs(
			cfg,
			alTail(ps),
			seeds,
			func() any { if alTruthy(ptrP) { return alCons(xaBeLeafIvCkey(cfg, pn), acc) }; return acc }(),
		)
	}
}

func xaBeLeafIvImpGrowPs(cfg any, ks any, fuel any) any {
	if ((fuel <= 0) || (xaListLen(ks) >= 12)) {
		return ks
	} else {
		ks1 := xaBeLeafIvImpGrowBlks(cfg, 1, alGet(cfg, "nb"), ks, true)
		if (xaListLen(ks1) == xaListLen(ks)) {
			return ks
		} else {
			return xaBeLeafIvImpGrowPs(cfg, ks1, alWrap((fuel - 1)))
		}
	}
}

func xaBeLeafIvImpGrowBlks(cfg any, b any, nb any, ks any, strictP any) any {
	if ((b >= nb) || (xaListLen(ks) >= func() any { if alTruthy(strictP) { return 12 }; return 24 }())) {
		return ks
	} else {
		ps := xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b))
		pr := xaBeLeafIvPreds(cfg, b)
		return xaBeLeafIvImpGrowBlks(
			cfg,
			alWrap((b + 1)),
			nb,
			xaBeLeafIvImpGrowPs1(cfg, ps, 0, pr, ks, strictP),
			strictP,
		)
	}
}

func xaBeLeafIvImpGrowPs1(cfg any, ps any, j any, pr any, ks any, strictP any) any {
	if ((ps == nil) ||
		(xaListLen(ks) >= func() any { if alTruthy(strictP) { return 12 }; return 24 }())) {
		return ks
	} else {
		k := xaBeLeafIvCkey(cfg, xaAirVParamName(alHead(ps)))
		addP := alAnd(
			pairp(pr),
			func() any {
				return alAnd(
					(!(alTruthy(xaBeX64LeafInP(k, ks)))),
					func() any {
						return xaBeLeafIvImpArgsInP(cfg, pr, j, ks, strictP, nil)
					},
				)
			},
		)
		return xaBeLeafIvImpGrowPs1(
			cfg,
			alTail(ps),
			alWrap((j + 1)),
			pr,
			func() any { if alTruthy(addP) { return alCons(k, ks) }; return ks }(),
			strictP,
		)
	}
}

func xaBeLeafIvImpArgsInP(cfg any, pr any, j any, ks any, strictP any, hit any) any {
	if (pr == nil) {
		return hit
	} else {
		a := nth(j, nth(2, alHead(pr)))
		vn := func() any { if (pairp(a) && alEq(alHead(a), alSym("var"))) { return nth(1, a) }; return nil }()
		ak := func() any { if alTruthy(vn) { return xaBeLeafIvCkey(cfg, vn) }; return nil }()
		c0 := alAnd(
			(!alTruthy(strictP)),
			func() any {
				return alAnd(
					vn,
					func() any {
						return func() any {
							di := xaBeLeafIvDef(cfg, vn)
							return alAnd(
								di,
								func() any {
									return (alEqual(alStr(xaAirInstOp(di)), "h.const") &&
										pairp(alHead(xaAirInstArgs(di))) &&
										alEq(alHead(alHead(xaAirInstArgs(di))), alSym("imm-i")) &&
										(nth(1, alHead(xaAirInstArgs(di))) == 0))
								},
							)
						}()
					},
				)
			},
		)
		if (alTruthy(ak) && alTruthy(xaBeX64LeafInP(ak, ks))) {
			return xaBeLeafIvImpArgsInP(cfg, alTail(pr), j, ks, strictP, true)
		} else if alTruthy(c0) {
			return xaBeLeafIvImpArgsInP(cfg, alTail(pr), j, ks, strictP, hit)
		} else {
			return nil
		}
	}
}

// Candidate length/count keys tested in `br` compares (plus pass-through copies, capped at 32).
func xaBeLeafIvImpSeedNs(cfg any, pks any) any {
	if (pks == nil) {
		return nil
	} else {
		n0 := xaBeLeafIvImpBrNs(cfg, 0, alGet(cfg, "nb"), pks, nil)
		if (n0 == nil) {
			return nil
		} else {
			return xaBeLeafIvImpGrowNs(cfg, n0, 8)
		}
	}
}

func xaBeLeafIvImpBrAdd(cfg any, o any, pks any, acc any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var")) && (xaListLen(acc) < 24)) {
		k := xaBeLeafIvCkey(cfg, nth(1, o))
		if ((!(alTruthy(xaBeX64LeafInP(k, pks)))) && (!(alTruthy(xaBeX64LeafInP(k, acc))))) {
			return alCons(k, acc)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

func xaBeLeafIvImpBrNs(cfg any, b any, nb any, pks any, acc any) any {
	if ((b >= nb) || (xaListLen(acc) >= 24)) {
		return acc
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(alGet(cfg, "blks"), b))
		ta := xaAirTermArgs(tm)
		cv := func() any {
			if (alEqual(alStr(xaAirTermOp(tm)), "br") &&
				pairp(ta) &&
				pairp(alHead(ta)) &&
				alEq(alHead(alHead(ta)), alSym("var"))) {
				return nth(1, alHead(ta))
			} else {
				return nil
			}
		}()
		ins := func() any { if alTruthy(cv) { return xaBeLeafIvDef(cfg, cv) }; return nil }()
		op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
		as := func() any { if alTruthy(ins) { return xaBeLeafIvVargs(ins) }; return nil }()
		acc1 := func() any { if (alTruthy(xaBeLeafIvCmpOpP(op)) && pairp(as) && pairp(alTail(as))) { return xaBeLeafIvImpBrAdd(cfg, nth(1, as), pks, xaBeLeafIvImpBrAdd(cfg, alHead(as), pks, acc)) }; return acc }()
		return xaBeLeafIvImpBrNs(cfg, alWrap((b + 1)), nb, pks, acc1)
	}
}

func xaBeLeafIvImpGrowNs(cfg any, ks any, fuel any) any {
	if ((fuel <= 0) || (xaListLen(ks) >= 32)) {
		return ks
	} else {
		ks1 := xaBeLeafIvImpGrowBlks(cfg, 1, alGet(cfg, "nb"), ks, nil)
		if (xaListLen(ks1) == xaListLen(ks)) {
			return ks
		} else {
			return xaBeLeafIvImpGrowNs(cfg, ks1, alWrap((fuel - 1)))
		}
	}
}

// True when AV `av` is non-bot with non-negative signed lower bound `lo(av) >= 0`.
func xaBeLeafIvNonnegP(av any) any {
	return ((!(alEq(av, alSym("bot")))) && (xaBeLeafIvLo(av) >= 0))
}

// Parent key `x` of non-negative sub-count `nm` (`y > 0 => x > 0`): `l.and x imm`, `l.sub x (imm >= 0)`,
// `l.shr`/`l.sar x imm`, `l.fix.word x` (Z), or non-wrapping `l.shl x imm` when `lo(x) >= 0` in `eenv`.
func xaBeLeafIvImpSubSrc(cfg any, st any, eenv any, nm any) any {
	ins := xaBeLeafIvDef(cfg, nm)
	op := func() any { if alTruthy(ins) { return alStr(xaAirInstOp(ins)) }; return "" }()
	as := func() any { if alTruthy(ins) { return xaAirInstArgs(ins) }; return nil }()
	a0 := func() any { if pairp(as) { return alHead(as) }; return nil }()
	a1 := func() any { if (pairp(as) && pairp(alTail(as))) { return nth(1, as) }; return nil }()
	xk := func() any {
		if (alEqual(op, "l.fix.word") && pairp(a0) && alEq(alHead(a0), alSym("var"))) {
			av := xaBeLeafIvOpvEnv(st, eenv, a0)
			if (alTruthy(xaBeLeafIvNonnegP(av)) && alTruthy(xaBeLeafIvZ(av))) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.and") &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("var")) &&
			alTruthy(xaBeLeafIvImmw(a1))) {
			if alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a0))) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.and") &&
			pairp(a1) &&
			alEq(alHead(a1), alSym("var")) &&
			alTruthy(xaBeLeafIvImmw(a0))) {
			if alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a1))) {
				return xaBeLeafIvCkey(cfg, nth(1, a1))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.sub") &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("var")) &&
			alTruthy(xaBeLeafIvImmw(a1)) &&
			(alHead(xaBeLeafIvImmw(a1)) >= 0)) {
			if alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a0))) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.sub") &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("var")) &&
			pairp(a1) &&
			alEq(alHead(a1), alSym("var"))) {
			if (alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a0))) &&
				alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a1)))) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else if ((alEqual(op, "l.shr") || alEqual(op, "l.sar")) &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("var")) &&
			alTruthy(xaBeLeafIvShcnt(a1))) {
			if alTruthy(xaBeLeafIvNonnegP(xaBeLeafIvOpvEnv(st, eenv, a0))) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else if (alEqual(op, "l.shl") &&
			pairp(a0) &&
			alEq(alHead(a0), alSym("var")) &&
			alTruthy(xaBeLeafIvShcnt(a1))) {
			av := xaBeLeafIvOpvEnv(st, eenv, a0)
			p2 := xaBeLeafIvPow2(xaBeLeafIvShcnt(a1))
			if (alTruthy(xaBeLeafIvNonnegP(av)) && ((xaBeLeafIvHi(av) * p2) <= xaBeLeafIvSmax())) {
				return xaBeLeafIvCkey(cfg, nth(1, a0))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}()
	return xk
}

// True when canonical key k is live-in at block b: either a block parameter of b (in pm) or defined in a block
// that strictly dominates b (never defined in b's own body or reaching b only around a backedge).
func xaBeLeafIvImpLiveInP(st any, b any, pm any, k any) any {
	return alOr(
		alHas(pm, k),
		func() any {
			return func() any {
				db := xaBeLeafIvDefBlk(alGet(st, "cfg"), k)
				return alAnd(
					(db >= 0),
					func() any {
						return alAnd((!(db == b)), func() any { return xaBeLeafIvDomP(alGet(st, "idom"), db, b) })
					},
				)
			}()
		},
	)
}

// Follow derived non-negative sub-count parents from nk at src's exit; matches `im` (which describes src's entry)
// ONLY when both the matched count key and pointer key pk are live-in at src.
func xaBeLeafIvImpChainHasP(cfg any, st any, src any, srcPm any, eenv any, im any, nk any, pk any, fuel any) any {
	if (!(alTruthy(xaBeLeafIvImpLiveInP(st, src, srcPm, pk)))) {
		return nil
	} else if (alTruthy(xaBeLeafIvImpLiveInP(st, src, srcPm, nk)) && alTruthy(xaBeLeafIvImpHasP(im, nk, pk))) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		db := xaBeLeafIvDefBlk(cfg, nk)
		if ((db >= 0) && alTruthy(xaBeLeafIvDomP(alGet(st, "idom"), db, src))) {
			p := xaBeLeafIvImpSubSrc(cfg, st, eenv, nk)
			if (alTruthy(p) && (!(alEqual(p, nk)))) {
				return xaBeLeafIvImpChainHasP(cfg, st, src, srcPm, eenv, im, p, pk, alWrap((fuel - 1)))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Map `ckey(param_j) -> j` for block b's parameter list.
func xaBeLeafIvImpPidx(cfg any, ps any, j any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaBeLeafIvImpPidx(
			cfg,
			alTail(ps),
			alWrap((j + 1)),
			alPut(m, xaBeLeafIvCkey(cfg, xaAirVParamName(alHead(ps))), j),
		)
	}
}

// True when `(n => pk)` holds on EVERY feasible incoming edge e in frs for block b (with param-index map pm).
func xaBeLeafIvImpHoldsP(st any, pm any, frs any, n any, pk any) any {
	if (frs == nil) {
		return true
	} else if alTruthy(xaBeLeafIvImpEdgeOkP(st, pm, alHead(frs), n, pk)) {
		return xaBeLeafIvImpHoldsP(st, pm, alTail(frs), n, pk)
	} else {
		return nil
	}
}

func xaBeLeafIvImpEdgeOkP(st any, pm any, e any, n any, pk any) any {
	cfg := alGet(st, "cfg")
	src := nth(0, e)
	args := nth(2, e)
	eenv := nth(3, e)
	on := func() any { if alHas(pm, n) { return nth(alGet(pm, n), args) }; return []any{alSym("var"), n} }()
	op := func() any { if alHas(pm, pk) { return nth(alGet(pm, pk), args) }; return []any{alSym("var"), pk} }()
	avn := xaBeLeafIvOpvEnv(st, eenv, on)
	avp := xaBeLeafIvOpvEnv(st, eenv, op)
	return alOr(
		alEq(avn, alSym("bot")),
		func() any {
			return alOr(
				alEq(avp, alSym("bot")),
				func() any {
					return alOr(
						(xaBeLeafIvHi(avn) <= 0),
						func() any {
							return alOr(
								(xaBeLeafIvLo(avp) >= 8),
								func() any {
									return alAnd(
										pairp(on),
										func() any {
											return alAnd(
												alEq(alHead(on), alSym("var")),
												func() any {
													return alAnd(
														pairp(op),
														func() any {
															return alAnd(
																alEq(alHead(op), alSym("var")),
																func() any {
																	return func() any {
																		srcPm := xaBeLeafIvImpPidx(cfg, xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), src)), 0, map[any]any{})
																		return xaBeLeafIvImpChainHasP(
																			cfg,
																			st,
																			src,
																			srcPm,
																			eenv,
																			xaBeLeafIvImpOf(st, src),
																			xaBeLeafIvCkey(cfg, nth(1, on)),
																			xaBeLeafIvCkey(cfg, nth(1, op)),
																			4,
																		)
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
}

// Compute the checked `n > 0 => p >= 8` implication map for block b from its feasible incoming edges frs,
// strictly admitting only live-in count and pointer keys at b.
func xaBeLeafIvBlkImp(st any, b any, frs any, env any) any {
	pks := alGet(st, "imp-ps")
	nks := alGet(st, "imp-ns")
	if ((b == 0) || (pks == nil) || (nks == nil) || (frs == nil)) {
		return map[any]any{}
	} else {
		cfg := alGet(st, "cfg")
		pm := xaBeLeafIvImpPidx(cfg, xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b)), 0, map[any]any{})
		return xaBeLeafIvBlkImpNs(st, b, pm, frs, env, nks, pks, map[any]any{})
	}
}

func xaBeLeafIvBlkImpNs(st any, b any, pm any, frs any, env any, nks any, pks any, acc any) any {
	if (nks == nil) {
		return acc
	} else {
		n := alHead(nks)
		avn := func() any { if alHas(pm, n) { return nil }; return xaBeLeafIvOpvEnv(st, env, []any{alSym("var"), n}) }()
		ps1 := func() any {
			if ((!(alTruthy(xaBeLeafIvImpLiveInP(st, b, pm, n)))) ||
				((!(alHas(pm, n))) && (alEq(avn, alSym("bot")) || (xaBeLeafIvHi(avn) <= 0)))) {
				return nil
			} else {
				return xaBeLeafIvBlkImpPs(st, b, pm, frs, env, n, pks, nil)
			}
		}()
		return xaBeLeafIvBlkImpNs(
			st,
			b,
			pm,
			frs,
			env,
			alTail(nks),
			pks,
			func() any { if pairp(ps1) { return alPut(acc, n, ps1) }; return acc }(),
		)
	}
}

func xaBeLeafIvBlkImpPs(st any, b any, pm any, frs any, env any, n any, pks any, acc any) any {
	if (pks == nil) {
		return reverse(acc)
	} else {
		pk := alHead(pks)
		avp := func() any { if alHas(pm, pk) { return nil }; return xaBeLeafIvOpvEnv(st, env, []any{alSym("var"), pk}) }()
		ok := alAnd(
			(!(alEqual(n, pk))),
			func() any {
				return alAnd(
					xaBeLeafIvImpLiveInP(st, b, pm, pk),
					func() any {
						return alAnd(
							(alHas(pm, pk) || ((!(alEq(avp, alSym("bot")))) && (xaBeLeafIvLo(avp) < 8))),
							func() any {
								return xaBeLeafIvImpHoldsP(st, pm, frs, n, pk)
							},
						)
					},
				)
			},
		)
		return xaBeLeafIvBlkImpPs(
			st,
			b,
			pm,
			frs,
			env,
			n,
			alTail(pks),
			func() any { if alTruthy(ok) { return alCons(pk, acc) }; return acc }(),
		)
	}
}

// Equality and independent post-fixpoint soundness check for `imp` maps (independently enforcing live-in domination).
func xaBeLeafIvImpEq(a any, b any) any {
	return alAnd((alLen(a) == alLen(b)), func() any { return xaBeLeafIvImpEqKs(a, b, mapKeys(a)) })
}

func xaBeLeafIvImpEqKs(a any, b any, ks any) any {
	if (ks == nil) {
		return true
	} else if (alHas(b, alHead(ks)) && alEqual(alGet(a, alHead(ks)), alGet(b, alHead(ks)))) {
		return xaBeLeafIvImpEqKs(a, b, alTail(ks))
	} else {
		return nil
	}
}

func xaBeLeafIvImpSoundP(st any, b any, frs any, im any) any {
	if (alLen(im) == 0) {
		return true
	} else if ((b == 0) || (frs == nil)) {
		return nil
	} else {
		cfg := alGet(st, "cfg")
		pm := xaBeLeafIvImpPidx(cfg, xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b)), 0, map[any]any{})
		return xaBeLeafIvImpSoundKs(st, b, pm, frs, im, mapKeys(im))
	}
}

func xaBeLeafIvImpSoundKs(st any, b any, pm any, frs any, im any, ks any) any {
	if (ks == nil) {
		return true
	} else if (alTruthy(xaBeLeafIvImpLiveInP(st, b, pm, alHead(ks))) &&
		alTruthy(xaBeLeafIvImpSoundPs(st, b, pm, frs, alHead(ks), alGet(im, alHead(ks))))) {
		return xaBeLeafIvImpSoundKs(st, b, pm, frs, im, alTail(ks))
	} else {
		return nil
	}
}

func xaBeLeafIvImpSoundPs(st any, b any, pm any, frs any, n any, pks any) any {
	if (pks == nil) {
		return true
	} else if ((!(alEqual(n, alHead(pks)))) &&
		alTruthy(xaBeLeafIvImpLiveInP(st, b, pm, alHead(pks))) &&
		alTruthy(xaBeLeafIvImpHoldsP(st, pm, frs, n, alHead(pks)))) {
		return xaBeLeafIvImpSoundPs(st, b, pm, frs, n, alTail(pks))
	} else {
		return nil
	}
}

// Classify predecessor refs of header h into `(backs . ents)` (a backedge source is dominated by h).
func xaBeLeafIvSplitPreds(ps any, h any, idom any, reach any, backs any, ents any) any {
	if (ps == nil) {
		return alCons(reverse(backs), reverse(ents))
	} else if (!(alHas(idom, alHead(alHead(ps))))) {
		return xaBeLeafIvSplitPreds(alTail(ps), h, idom, reach, backs, ents)
	} else if alTruthy(xaBeLeafIvDomP(idom, h, alHead(alHead(ps)))) {
		return xaBeLeafIvSplitPreds(alTail(ps), h, idom, reach, alCons(alHead(ps), backs), ents)
	} else {
		return xaBeLeafIvSplitPreds(alTail(ps), h, idom, reach, backs, alCons(alHead(ps), ents))
	}
}

// True when every backedge ref passes `(var pn)` itself at parameter position j (a pass-through parameter).
func xaBeLeafIvPassP(backs any, j any, pn any) any {
	if (backs == nil) {
		return true
	} else if alTruthy(func() any {
		a := nth(j, nth(2, alHead(backs)))
		return (pairp(a) && alEq(alHead(a), alSym("var")) && alEqual(nth(1, a), pn))
	}()) {
		return xaBeLeafIvPassP(alTail(backs), j, pn)
	} else {
		return nil
	}
}

// Signed step of a backedge argument for loop header key xk: returns `(step . shl3-p)` or nil. Admits
// `(l.fix.word (l.add|l.sub X' (imm-i s)))` (for `val`, strictly requiring `s mod 8 == 0` so the tag mask is
// redundant once entry `Z` holds), `(l.add|l.sub X' (imm-i s))` (for `i64`), and the `-O2` `uiv2` unboxed-IV step
// `(l.sar (l.add|l.sub (l.shl X' 3) (imm-i 8*s)) 3)` (for `i64`, `shl3-p = t` so `closed-f` also verifies `8*X`
// never wraps). Any `l.add.ovf` join stays unmatched per Section 3.3 (f).
func xaBeLeafIvStepOf(cfg any, a any, xk any, valP any) any {
	y := func() any { if (pairp(a) && alEq(alHead(a), alSym("var"))) { return nth(1, a) }; return nil }()
	yi := func() any { if alTruthy(y) { return xaBeLeafIvDef(cfg, y) }; return nil }()
	yop := func() any { if alTruthy(yi) { return alStr(xaAirInstOp(yi)) }; return "" }()
	z := func() any {
		if (yi == nil) {
			return nil
		} else if (!alTruthy(valP)) {
			return y
		} else if alEqual(yop, "l.fix.word") {
			return xaBeLeafIvA0var(yi)
		} else {
			return nil
		}
	}()
	s0 := xaBeLeafIvStepAddsub(cfg, z, xk, nil)
	if ((!(s0 == nil)) && ((!alTruthy(valP)) || (alMod(s0, 8) == 0))) {
		return alCons(s0, nil)
	} else if ((!alTruthy(valP)) &&
		alTruthy(yi) &&
		alEqual(yop, "l.sar") &&
		alEqual(xaBeLeafIvTy(cfg, y), "i64") &&
		pairp(xaAirInstArgs(yi)) &&
		pairp(alTail(xaAirInstArgs(yi))) &&
		alEqual(xaBeLeafIvShcnt(nth(1, xaAirInstArgs(yi))), 3)) {
		s1 := xaBeLeafIvStepAddsub(cfg, xaBeLeafIvA0var(yi), xk, true)
		if (alTruthy(s1) && (alMod(s1, 8) == 0)) {
			return alCons(xaBeLeafIvFdiv(s1, 8), true)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extract signed immediate step from `z = (l.add|l.sub base (imm-i s))` where base is congruent to xk (or `(l.shl X' 3)`
// when `shl3-p` is true).
func xaBeLeafIvStepAddsub(cfg any, z any, xk any, shl3P any) any {
	zi := func() any { if alTruthy(z) { return xaBeLeafIvDef(cfg, z) }; return nil }()
	zop := func() any { if alTruthy(zi) { return alStr(xaAirInstOp(zi)) }; return "" }()
	as := func() any { if alTruthy(zi) { return xaAirInstArgs(zi) }; return nil }()
	if (!(alTruthy(zi) && alEqual(xaBeLeafIvTy(cfg, z), "i64") && pairp(as) && pairp(alTail(as)))) {
		return nil
	} else if (alEqual(zop, "l.add") &&
		alTruthy(xaBeLeafIvStepBaseP(cfg, alHead(as), xk, shl3P)) &&
		alTruthy(xaBeLeafIvImmw(nth(1, as)))) {
		return alHead(xaBeLeafIvImmw(nth(1, as)))
	} else if (alEqual(zop, "l.add") &&
		alTruthy(xaBeLeafIvStepBaseP(cfg, nth(1, as), xk, shl3P)) &&
		alTruthy(xaBeLeafIvImmw(alHead(as)))) {
		return alHead(xaBeLeafIvImmw(alHead(as)))
	} else if (alEqual(zop, "l.sub") &&
		alTruthy(xaBeLeafIvStepBaseP(cfg, alHead(as), xk, shl3P)) &&
		alTruthy(xaBeLeafIvImmw(nth(1, as)))) {
		return (0 - alHead(xaBeLeafIvImmw(nth(1, as))))
	} else {
		return nil
	}
}

func xaBeLeafIvStepBaseP(cfg any, o any, xk any, shl3P any) any {
	if (!(pairp(o) && alEq(alHead(o), alSym("var")))) {
		return nil
	} else if (!alTruthy(shl3P)) {
		return alEqual(xaBeLeafIvCkey(cfg, nth(1, o)), xk)
	} else {
		si := xaBeLeafIvDef(cfg, nth(1, o))
		sas := func() any { if (alTruthy(si) && alEqual(alStr(xaAirInstOp(si)), "l.shl")) { return xaAirInstArgs(si) }; return nil }()
		return (pairp(sas) &&
			pairp(alTail(sas)) &&
			pairp(alHead(sas)) &&
			alEq(alHead(alHead(sas)), alSym("var")) &&
			alEqual(xaBeLeafIvCkey(cfg, nth(1, alHead(sas))), xk) &&
			alEqual(xaBeLeafIvShcnt(nth(1, sas)), 3))
	}
}

// Steps of every backedge at parameter j as `(steps . any-shl3-p)`, or nil when any backedge fails the step shape.
func xaBeLeafIvSteps(cfg any, backs any, j any, xk any, valP any, acc any, shl3 any) any {
	if (backs == nil) {
		return alCons(reverse(acc), shl3)
	} else {
		sr := xaBeLeafIvStepOf(cfg, nth(j, nth(2, alHead(backs))), xk, valP)
		if ((sr == nil) || (alHead(sr) == 0)) {
			return nil
		} else {
			return xaBeLeafIvSteps(
				cfg,
				alTail(backs),
				j,
				xk,
				valP,
				alCons(alHead(sr), acc),
				alOr(shl3, func() any { return alTail(sr) }),
			)
		}
	}
}

// Canonical step operand of one rule (g) backedge argument `a` from latch block `lb` for parameter `qn` (`valp` when `val`):
// returns `('imm . c)` for immediate `c >= 0` (`c mod 8 == 0` for `val`), `('var . k)` for a loop-invariant `i64` operand
// whose `ckey` is `k`, or `('latch lb . sv)` for a loop-body `i64` operand `sv` (bounded at latch `lb`), else nil.
func xaBeLeafIvQstepOne(cfg any, idom any, h any, pass any, lb any, a any, qk any, valp any) any {
	y := func() any { if (pairp(a) && alEq(alHead(a), alSym("var"))) { return nth(1, a) }; return nil }()
	yi := func() any { if alTruthy(y) { return xaBeLeafIvDef(cfg, y) }; return nil }()
	z := func() any {
		if (yi == nil) {
			return nil
		} else if (!alTruthy(valp)) {
			return y
		} else if alEqual(alStr(xaAirInstOp(yi)), "l.fix.word") {
			return xaBeLeafIvA0var(yi)
		} else {
			return nil
		}
	}()
	zi := func() any { if alTruthy(z) { return xaBeLeafIvDef(cfg, z) }; return nil }()
	as := func() any {
		if (alTruthy(zi) &&
			alEqual(alStr(xaAirInstOp(zi)), "l.add") &&
			alEqual(xaBeLeafIvTy(cfg, z), "i64")) {
			return xaAirInstArgs(zi)
		} else {
			return nil
		}
	}()
	other := func() any {
		if (!(pairp(as) && pairp(alTail(as)))) {
			return nil
		} else if (pairp(alHead(as)) &&
			alEq(alHead(alHead(as)), alSym("var")) &&
			alEqual(xaBeLeafIvCkey(cfg, nth(1, alHead(as))), qk)) {
			return nth(1, as)
		} else if (pairp(nth(1, as)) &&
			alEq(alHead(nth(1, as)), alSym("var")) &&
			alEqual(xaBeLeafIvCkey(cfg, nth(1, nth(1, as))), qk)) {
			return alHead(as)
		} else {
			return nil
		}
	}()
	if (other == nil) {
		return nil
	} else if alTruthy(xaBeLeafIvImmw(other)) {
		c := alHead(xaBeLeafIvImmw(other))
		if ((c >= 0) && ((!alTruthy(valp)) || (alMod(c, 8) == 0))) {
			return alCons(alSym("imm"), c)
		} else {
			return nil
		}
	} else if (pairp(other) && alEq(alHead(other), alSym("var")) && alEqual(xaBeLeafIvOty(cfg, other), "i64")) {
		k := xaBeLeafIvCkey(cfg, nth(1, other))
		if alTruthy(xaBeLeafIvInvariantP(cfg, idom, h, other, pass)) {
			return alCons(alSym("var"), k)
		} else if alEqual(k, qk) {
			return nil
		} else {
			return alCons(alSym("latch"), alCons(lb, nth(1, other)))
		}
	} else {
		return nil
	}
}

// Lockstep step of header parameter q across all backedges: returns `('imm . c)`, `('var . k)`, or `('latches . pairs)`, or nil.
func xaBeLeafIvQstepExpand(lbs any, sp any, acc any) any {
	if (lbs == nil) {
		return acc
	} else {
		return xaBeLeafIvQstepExpand(alTail(lbs), sp, alCons(alCons(alHead(lbs), sp), acc))
	}
}

func xaBeLeafIvQstep(cfg any, idom any, h any, pass any, backs any, j any, qk any, valp any, prev any, prevLbs any) any {
	if (backs == nil) {
		return prev
	} else {
		bk := alHead(backs)
		lb := alHead(bk)
		st := xaBeLeafIvQstepOne(cfg, idom, h, pass, lb, nth(j, nth(2, bk)), qk, valp)
		if (st == nil) {
			return nil
		} else if (prev == nil) {
			return xaBeLeafIvQstep(
				cfg,
				idom,
				h,
				pass,
				alTail(backs),
				j,
				qk,
				valp,
				func() any { if alEq(alHead(st), alSym("latch")) { return alCons(alSym("latches"), []any{alTail(st)}) }; return st }(),
				[]any{lb},
			)
		} else if ((!(alEq(alHead(prev), alSym("latches")))) && alEqual(prev, st)) {
			return xaBeLeafIvQstep(cfg, idom, h, pass, alTail(backs), j, qk, valp, prev, alCons(lb, prevLbs))
		} else if alEq(alHead(prev), alSym("latches")) {
			p1 := func() any { if alEq(alHead(st), alSym("latch")) { return alTail(st) }; return alCons(lb, st) }()
			return xaBeLeafIvQstep(
				cfg,
				idom,
				h,
				pass,
				alTail(backs),
				j,
				qk,
				valp,
				alCons(alSym("latches"), alCons(p1, alTail(prev))),
				nil,
			)
		} else {
			p0 := func() any { if alEq(alHead(st), alSym("latch")) { return alTail(st) }; return alCons(lb, st) }()
			return xaBeLeafIvQstep(
				cfg,
				idom,
				h,
				pass,
				alTail(backs),
				j,
				qk,
				valp,
				alCons(alSym("latches"), alCons(p0, xaBeLeafIvQstepExpand(prevLbs, prev, nil))),
				nil,
			)
		}
	}
}

// Index of the header parameter whose congruence key is xk, or nil.
func xaBeLeafIvPhiIdx(cfg any, ps any, xk any, i any) any {
	if (ps == nil) {
		return nil
	} else if alEqual(xaBeLeafIvCkey(cfg, xaAirVParamName(alHead(ps))), xk) {
		return i
	} else {
		return xaBeLeafIvPhiIdx(cfg, alTail(ps), xk, alWrap((i + 1)))
	}
}

// True when every element of xs satisfies the sign of `pos-p`.
func xaBeLeafIvAllSignP(xs any, posP any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(func() any { if alTruthy(posP) { return (alHead(xs) > 0) }; return (alHead(xs) < 0) }()) {
		return xaBeLeafIvAllSignP(alTail(xs), posP)
	} else {
		return nil
	}
}

// True when every element of xs equals x.
func xaBeLeafIvAllEqP(xs any, x any) any {
	if (xs == nil) {
		return true
	} else if (alHead(xs) == x) {
		return xaBeLeafIvAllEqP(alTail(xs), x)
	} else {
		return nil
	}
}

// Loop invariance of bound operand o at header h: an immediate, a key defined outside the loop (not dominated by h),
// or a pass-through parameter of h.
func xaBeLeafIvInvariantP(cfg any, idom any, h any, o any, passNames any) any {
	if (pairp(o) && alEq(alHead(o), alSym("imm-i"))) {
		return true
	} else if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		k := xaBeLeafIvCkey(cfg, nth(1, o))
		d := xaBeLeafIvDefBlk(cfg, k)
		if alTruthy(xaBeX64LeafInP(k, passNames)) {
			return true
		} else if (d >= 0) {
			return (!(alTruthy(xaBeLeafIvDomP(idom, h, d))))
		} else {
			return alAnd((h > 0), func() any { return xaBeLeafIvEntryParamP(cfg, k) })
		}
	} else {
		return nil
	}
}

// True when name k is a function (entry-block) parameter.
func xaBeLeafIvEntryParamP(cfg any, k any) any {
	return xaBeX64LeafInP(k, xaBeX64LeafNames(xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), 0)), nil))
}

// Names of the pass-through parameters of header params ps.
func xaBeLeafIvPassNames(ps any, backs any, j any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alTruthy(xaBeLeafIvPassP(backs, j, xaAirVParamName(alHead(ps)))) {
		return xaBeLeafIvPassNames(
			alTail(ps),
			backs,
			alWrap((j + 1)),
			alCons(xaAirVParamName(alHead(ps)), acc),
		)
	} else {
		return xaBeLeafIvPassNames(alTail(ps), backs, alWrap((j + 1)), acc)
	}
}

// Collect rule (g) parameters `(j qname step-spec valp)` of header params ps (`i64` or `val`, not the loop word itself).
func xaBeLeafIvGparams(cfg any, idom any, h any, pass any, ps any, backs any, j any, phiJ any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		valp := alEqual(pty, "val")
		ok := alAnd(
			(!(j == phiJ)),
			func() any {
				return alAnd(
					(!(alTruthy(xaBeX64LeafInP(pn, pass)))),
					func() any {
						return alOr(valp, func() any { return alEqual(pty, "i64") })
					},
				)
			},
		)
		sp := func() any { if alTruthy(ok) { return xaBeLeafIvQstep(cfg, idom, h, pass, backs, j, xaBeLeafIvCkey(cfg, pn), valp, nil, nil) }; return nil }()
		return xaBeLeafIvGparams(
			cfg,
			idom,
			h,
			pass,
			alTail(ps),
			backs,
			alWrap((j + 1)),
			phiJ,
			func() any { if (sp == nil) { return acc }; return alCons([]any{j, pn, sp, valp}, acc) }(),
		)
	}
}

// Swap an ordered compare opcode when flipping operand order (`B op X` -> `X op' B`).
func xaBeLeafIvFlipCmp(op any) any {
	if alEqual(op, "l.lt") {
		return "l.gt"
	} else if alEqual(op, "l.le") {
		return "l.ge"
	} else if alEqual(op, "l.gt") {
		return "l.lt"
	} else if alEqual(op, "l.ge") {
		return "l.le"
	} else {
		return ""
	}
}

// Match operand o as a non-pass-through header parameter `(j xk csh coff)`: direct phi `(j k nil 0)`, `-O2`
// unboxed-IV scaled form `(l.shl phi (imm-i 3))` `(ju ku t 0)`, or constant-offset `(l.add|l.sub X (imm-i c))`
// `(ja ka nil c)` / `(ja ka nil -c)` (chunked buffer loops `(<= (+ i k) n)`).
func xaBeLeafIvHdrPhi(cfg any, ps any, pass any, o any) any {
	if (pairp(o) && alEq(alHead(o), alSym("var"))) {
		v := nth(1, o)
		k := xaBeLeafIvCkey(cfg, v)
		j := xaBeLeafIvPhiIdx(cfg, ps, k, 0)
		if (alTruthy(j) && (!(alTruthy(xaBeX64LeafInP(xaAirVParamName(nth(j, ps)), pass))))) {
			return []any{j, k, nil, 0}
		} else {
			si := xaBeLeafIvDef(cfg, v)
			sop := func() any { if alTruthy(si) { return alStr(xaAirInstOp(si)) }; return "" }()
			sas := func() any { if (alTruthy(si) && alEqual(xaBeLeafIvTy(cfg, v), "i64")) { return xaAirInstArgs(si) }; return nil }()
			if (alEqual(sop, "l.shl") &&
				pairp(sas) &&
				pairp(alTail(sas)) &&
				pairp(alHead(sas)) &&
				alEq(alHead(alHead(sas)), alSym("var")) &&
				alEqual(xaBeLeafIvShcnt(nth(1, sas)), 3)) {
				ku := xaBeLeafIvCkey(cfg, nth(1, alHead(sas)))
				ju := xaBeLeafIvPhiIdx(cfg, ps, ku, 0)
				if (alTruthy(ju) &&
					alEqual(alStr(xaAirVParamType(nth(ju, ps))), "i64") &&
					(!(alTruthy(xaBeX64LeafInP(xaAirVParamName(nth(ju, ps)), pass))))) {
					return []any{ju, ku, true, 0}
				} else {
					return nil
				}
			} else if ((alEqual(sop, "l.add") || alEqual(sop, "l.sub")) && pairp(sas) && pairp(alTail(sas))) {
				return xaBeLeafIvHdrOff(cfg, ps, pass, sop, alHead(sas), nth(1, sas))
			} else {
				return nil
			}
		}
	} else {
		return nil
	}
}

// Match constant-offset `(l.add|l.sub X (imm-i c))` (either order for `l.add`) against header phi list ps.
func xaBeLeafIvHdrOff(cfg any, ps any, pass any, op any, a any, b any) any {
	wb := xaBeLeafIvImmw(b)
	wa := func() any { if ((wb == nil) && alEqual(op, "l.add")) { return xaBeLeafIvImmw(a) }; return nil }()
	vo := func() any {
		if alTruthy(wb) {
			return a
		} else if alTruthy(wa) {
			return b
		} else {
			return nil
		}
	}()
	c := func() any {
		if alTruthy(wb) {
			if alEqual(op, "l.sub") {
				return (0 - alHead(wb))
			} else {
				return alHead(wb)
			}
		} else if alTruthy(wa) {
			return alHead(wa)
		} else {
			return nil
		}
	}()
	k := func() any { if (alTruthy(c) && pairp(vo) && alEq(alHead(vo), alSym("var"))) { return xaBeLeafIvCkey(cfg, nth(1, vo)) }; return nil }()
	j := func() any { if alTruthy(k) { return xaBeLeafIvPhiIdx(cfg, ps, k, 0) }; return nil }()
	if (alTruthy(j) && (!(alTruthy(xaBeX64LeafInP(xaAirVParamName(nth(j, ps)), pass))))) {
		return []any{j, k, nil, c}
	} else {
		return nil
	}
}

// Rule (f)/(g) shape match of header h: a map of the loop description, or a map with only "backs"/"pass" when the
// counted-loop rule is unmatched (its parameters then widen). Accepts `(op X B)`, `(op (l.shl X 3) B)`,
// `(op (l.add|l.sub X c) B)`, and symmetric forms.
func xaBeLeafIvMatchLoop(cfg any, idom any, h any, backs any, ents any) any {
	blk := xaAirVBlkAt(alGet(cfg, "blks"), h)
	ps := xaAirBlkParams(blk)
	pass := xaBeLeafIvPassNames(ps, backs, 0, nil)
	base := alPut(alPut(alPut(map[any]any{}, "backs", backs), "ents", ents), "pass", pass)
	tm := xaAirBlkTerm(blk)
	ta := xaAirTermArgs(tm)
	cv := func() any {
		if (alEqual(alStr(xaAirTermOp(tm)), "br") &&
			pairp(ta) &&
			pairp(alHead(ta)) &&
			alEq(alHead(alHead(ta)), alSym("var"))) {
			return nth(1, alHead(ta))
		} else {
			return nil
		}
	}()
	ci := func() any { if alTruthy(cv) { return xaBeLeafIvDef(cfg, cv) }; return nil }()
	op0 := func() any { if alTruthy(ci) { return alStr(xaAirInstOp(ci)) }; return "" }()
	as := func() any { if alTruthy(ci) { return xaAirInstArgs(ci) }; return nil }()
	ordP := alAnd(
		xaBeX64LeafInP(op0, []any{"l.lt", "l.le", "l.gt", "l.ge"}),
		func() any {
			return (pairp(as) &&
				pairp(alTail(as)) &&
				alEqual(xaBeLeafIvOty(cfg, alHead(as)), "i64") &&
				alEqual(xaBeLeafIvOty(cfg, nth(1, as)), "i64"))
		},
	)
	m0 := func() any { if alTruthy(ordP) { return xaBeLeafIvHdrPhi(cfg, ps, pass, alHead(as)) }; return nil }()
	m1 := func() any { if (alTruthy(ordP) && (m0 == nil)) { return xaBeLeafIvHdrPhi(cfg, ps, pass, nth(1, as)) }; return nil }()
	flip := ((m0 == nil) && (!(m1 == nil)))
	mh := func() any { if alTruthy(flip) { return m1 }; return m0 }()
	op := func() any { if alTruthy(flip) { return xaBeLeafIvFlipCmp(op0) }; return op0 }()
	j := func() any { if alTruthy(mh) { return nth(0, mh) }; return nil }()
	xk := func() any { if alTruthy(mh) { return nth(1, mh) }; return nil }()
	csh := func() any { if alTruthy(mh) { return nth(2, mh) }; return nil }()
	coff := func() any { if alTruthy(mh) { return nth(3, mh) }; return 0 }()
	bop := func() any { if alTruthy(ordP) { return func() any { if alTruthy(flip) { return alHead(as) }; return nth(1, as) }() }; return nil }()
	pn := func() any { if alTruthy(j) { return xaAirVParamName(nth(j, ps)) }; return nil }()
	valp := alAnd(j, func() any { return alEqual(alStr(xaAirVParamType(nth(j, ps))), "val") })
	sr := func() any { if alTruthy(j) { return xaBeLeafIvSteps(cfg, backs, j, xk, valp, nil, nil) }; return nil }()
	steps := func() any { if alTruthy(sr) { return alHead(sr) }; return nil }()
	shl3 := func() any { if alTruthy(sr) { return alTail(sr) }; return nil }()
	inc := alAnd(steps, func() any { return xaBeLeafIvAllSignP(steps, true) })
	dec := alAnd(steps, func() any { return xaBeLeafIvAllSignP(steps, nil) })
	slot := func() any {
		if (steps == nil) {
			return nil
		} else if alTruthy(inc) {
			if (alEqual(op, "l.lt") || alEqual(op, "l.le")) {
				return 1
			} else {
				return 2
			}
		} else if alTruthy(dec) {
			if (alEqual(op, "l.gt") || alEqual(op, "l.ge")) {
				return 1
			} else {
				return 2
			}
		} else {
			return nil
		}
	}()
	strict := func() any { if alTruthy(inc) { return (alEqual(op, "l.lt") || alEqual(op, "l.ge")) }; return (alEqual(op, "l.gt") || alEqual(op, "l.le")) }()
	cref := func() any { if alTruthy(slot) { return xaBeLeafIvSlotRef(xaBeLeafIvSuccs(cfg, h), slot) }; return nil }()
	c := func() any { if alTruthy(cref) { return nth(1, cref) }; return nil }()
	if (alTruthy(c) &&
		(xaListLen(xaBeLeafIvPreds(cfg, c)) == 1) &&
		(xaListLen(backs) > 0) &&
		alTruthy(xaBeLeafIvBacksDomP(idom, c, backs)) &&
		alTruthy(xaBeLeafIvInvariantP(cfg, idom, h, bop, pass)) &&
		(!(alTruthy(xaBeX64LeafInP(pn, pass))))) {
		return xaBeLeafIvPuts(
			base,
			[]any{
				"f",
				true,
				"j",
				j,
				"pn",
				pn,
				"xk",
				xk,
				"bop",
				bop,
				"slot",
				slot,
				"strict",
				strict,
				"inc",
				inc,
				"steps",
				steps,
				"shl3",
				shl3,
				"csh",
				csh,
				"coff",
				coff,
				"valp",
				valp,
				"c",
				c,
				"g",
				func() any { if (alTruthy(inc) && alTruthy(xaBeLeafIvAllEqP(steps, alHead(steps)))) { return xaBeLeafIvGparams(cfg, idom, h, pass, ps, backs, 0, j, nil) }; return nil }(),
			},
		)
	} else {
		return base
	}
}

// The successor ref of slot k.
func xaBeLeafIvSlotRef(rs any, k any) any {
	if (rs == nil) {
		return nil
	} else if (nth(0, alHead(rs)) == k) {
		return alHead(rs)
	} else {
		return xaBeLeafIvSlotRef(alTail(rs), k)
	}
}

// True when block c dominates every backedge source.
func xaBeLeafIvBacksDomP(idom any, c any, backs any) any {
	if (backs == nil) {
		return true
	} else if alTruthy(xaBeLeafIvDomP(idom, c, alHead(alHead(backs)))) {
		return xaBeLeafIvBacksDomP(idom, c, alTail(backs))
	} else {
		return nil
	}
}

// Map every loop header (a block with a backedge predecessor) to its loop description.
func xaBeLeafIvLoops(cfg any, rpo any, idom any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		h := alHead(rpo)
		sp := xaBeLeafIvSplitPreds(xaBeLeafIvPreds(cfg, h), h, idom, nil, nil, nil)
		return xaBeLeafIvLoops(
			cfg,
			alTail(rpo),
			idom,
			func() any { if (alHead(sp) == nil) { return acc }; return alPut(acc, h, xaBeLeafIvMatchLoop(cfg, idom, h, alHead(sp), alTail(sp))) }(),
		)
	}
}

// Hull of a list of AVs ('bot when empty).
func xaBeLeafIvHull(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafIvHull(alTail(xs), xaBeLeafIvJoin(acc, alHead(xs)))
	}
}

// Join of a list of b1 constants: the common constant, or nil.
func xaBeLeafIvB1Join(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == nil) {
		return nil
	} else if alTruthy(xaBeLeafIvAllSameP(alTail(xs), alHead(xs))) {
		return alHead(xs)
	} else {
		return nil
	}
}

func xaBeLeafIvAllSameP(xs any, x any) any {
	if (xs == nil) {
		return true
	} else if alEq(alHead(xs), x) {
		return xaBeLeafIvAllSameP(alTail(xs), x)
	} else {
		return nil
	}
}

// Feasible incoming refs of block b: `(p slot args env)` for every reached predecessor whose edge is not 'bot.
func xaBeLeafIvFeasible(st any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		r := alHead(ps)
		e := func() any { if alHas(alGet(st, "reach"), nth(0, r)) { return xaBeLeafIvEdgeEnv(st, nth(0, r), nth(1, r)) }; return alSym("bot") }()
		return xaBeLeafIvFeasible(
			st,
			alTail(ps),
			func() any { if alEq(e, alSym("bot")) { return acc }; return alCons([]any{nth(0, r), nth(1, r), nth(2, r), e}, acc) }(),
		)
	}
}

// Contribution of argument a (to a parameter of type pty) evaluated at the end of its predecessor under env e.
func xaBeLeafIvContrib(st any, pty any, a any, e any) any {
	if alEqual(pty, "b1") {
		return xaBeLeafIvB1Of(st, a)
	} else {
		return xaBeLeafIvOpvEnv(st, e, a)
	}
}

// Contributions at parameter position j from refs rs.
func xaBeLeafIvContribs(st any, rs any, j any, pty any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafIvContribs(
			st,
			alTail(rs),
			j,
			pty,
			alCons(xaBeLeafIvContrib(st, pty, nth(j, nth(2, alHead(rs))), nth(3, alHead(rs))), acc),
		)
	}
}

// Synthetic entry-edge seed of function parameter pn (Section 3.3): its representation-tag seed, top otherwise.
func xaBeLeafIvSeedOf(st any, pn any, pty any) any {
	sd := alGet(st, "seeds")
	if alEqual(pty, "b1") {
		return nil
	} else if (alHas(sd, pn) && (!(alGet(sd, pn) == nil))) {
		return alGet(sd, pn)
	} else {
		return xaBeLeafIvTop()
	}
}

// Rule (f) closed form at header h from entry-side hull `eh` of the loop word and bound AV bv:
// `(hdr cont cont-bot xmax ilo)` or nil when the overflow precondition fails (rule unmatched).
func xaBeLeafIvClosedF(lp any, eh any, bv any) any {
	steps := alGet(lp, "steps")
	shl3 := alGet(lp, "shl3")
	csh := alGet(lp, "csh")
	coff0 := alGet(lp, "coff")
	coff := func() any { if numberp(coff0) { return coff0 }; return 0 }()
	zs := xaBeLeafIvStepsZ8P(steps)
	zx := alAnd(xaBeLeafIvZ(eh), func() any { return zs })
	zb := xaBeLeafIvZ(bv)
	ilo := xaBeLeafIvLo(eh)
	ihi := xaBeLeafIvHi(eh)
	smin := xaBeLeafIvSmin()
	smax := xaBeLeafIvSmax()
	if (alTruthy(alGet(lp, "valp")) && (!alTruthy(zx))) {
		return nil
	} else if (alTruthy(csh) && (((8 * ilo) < smin) || ((8 * ihi) > smax))) {
		return nil
	} else if ((!(coff == 0)) && (((ilo + coff) < smin) || ((ihi + coff) > smax))) {
		return nil
	} else if alTruthy(alGet(lp, "inc")) {
		smx := xaBeLeafIvListMax(steps)
		bhi := xaBeLeafIvHi(bv)
		xmax := func() any {
			if alTruthy(csh) {
				return xaBeLeafIvFdiv(
					func() any { if alTruthy(alGet(lp, "strict")) { return (bhi - 1) }; return bhi }(),
					8,
				)
			} else if (!(alTruthy(alGet(lp, "strict")))) {
				return (bhi - coff)
			} else if (alTruthy(zx) && alTruthy(zb) && (alMod(coff, 8) == 0)) {
				return ((bhi - 8) - coff)
			} else {
				return ((bhi - 1) - coff)
			}
		}()
		hhi := xaBeLeafIvMax(ihi, (xmax + smx))
		coffOk := ((coff == 0) || (((ilo + coff) >= smin) && ((hhi + coff) <= smax)))
		shOk := func() any {
			if alTruthy(csh) {
				return (((8 * ilo) >= smin) && ((8 * hhi) <= smax))
			} else if alTruthy(shl3) {
				return (((8 * ilo) >= smin) && ((8 * (xmax + smx)) <= smax))
			} else {
				return true
			}
		}()
		if (xmax < ilo) {
			return []any{xaBeLeafIvSv(true, ilo, ihi, zx), alSym("bot"), true, xmax, ilo}
		} else if (alTruthy(coffOk) && alTruthy(shOk) && ((xmax + smx) <= smax)) {
			return []any{xaBeLeafIvSv(true, ilo, hhi, zx), xaBeLeafIvSv(true, ilo, xmax, zx), nil, xmax, ilo}
		} else {
			return nil
		}
	} else {
		smn := xaBeLeafIvListMin(steps)
		blo := xaBeLeafIvLo(bv)
		xmin := func() any {
			if alTruthy(csh) {
				return xaBeLeafIvFdiv(
					(blo + func() any { if alTruthy(alGet(lp, "strict")) { return 8 }; return 7 }()),
					8,
				)
			} else if (!(alTruthy(alGet(lp, "strict")))) {
				return (blo - coff)
			} else if (alTruthy(zx) && alTruthy(zb) && (alMod(coff, 8) == 0)) {
				return ((blo + 8) - coff)
			} else {
				return ((blo + 1) - coff)
			}
		}()
		hlo := xaBeLeafIvMin(ilo, (xmin + smn))
		coffOk := ((coff == 0) || (((hlo + coff) >= smin) && ((ihi + coff) <= smax)))
		shOk := func() any {
			if alTruthy(csh) {
				return (((8 * hlo) >= smin) && ((8 * ihi) <= smax))
			} else if alTruthy(shl3) {
				return (((8 * (xmin + smn)) >= smin) && ((8 * ihi) <= smax))
			} else {
				return true
			}
		}()
		if (xmin > ihi) {
			return []any{xaBeLeafIvSv(true, ilo, ihi, zx), alSym("bot"), true, xmin, ihi}
		} else if (alTruthy(coffOk) && alTruthy(shOk) && ((xmin + smn) >= smin)) {
			return []any{xaBeLeafIvSv(true, hlo, ihi, zx), xaBeLeafIvSv(true, xmin, ihi, zx), nil, xmin, ihi}
		} else {
			return nil
		}
	}
}

// True when every step is a multiple of 8.
func xaBeLeafIvStepsZ8P(xs any) any {
	if (xs == nil) {
		return true
	} else if (alMod(alHead(xs), 8) == 0) {
		return xaBeLeafIvStepsZ8P(alTail(xs))
	} else {
		return nil
	}
}

func xaBeLeafIvListMax(xs any) any {
	return xaBeLeafIvListExt(alTail(xs), alHead(xs), true)
}

func xaBeLeafIvListExt(xs any, acc any, maxP any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeLeafIvListExt(
			alTail(xs),
			func() any { if alTruthy(maxP) { return xaBeLeafIvMax(acc, alHead(xs)) }; return xaBeLeafIvMin(acc, alHead(xs)) }(),
			maxP,
		)
	}
}

func xaBeLeafIvListMin(xs any) any {
	return xaBeLeafIvListExt(alTail(xs), alHead(xs), nil)
}

// Rule (g) closed form of a lockstep `i64` parameter with entry hull qh, step c, loop step s, and rule (f) result fr:
// `(hdr . cont)`, or nil when `qhi + c*(T + 1)` leaves the signed word (q then widens).
// Rule (g) closed form for lockstep parameter with entry hull `qh`, non-negative step AV `cav` (`valp` requires Z),
// loop step `s > 0`, and matched rule (f) result `fr`: `(hdr . cont)` or nil.
func xaBeLeafIvClosedG(qh any, cav any, valp any, s any, fr any) any {
	clo := xaBeLeafIvLo(cav)
	chi := xaBeLeafIvHi(cav)
	zq := alAnd(xaBeLeafIvZ(qh), func() any { return xaBeLeafIvZ(cav) })
	qlo := xaBeLeafIvLo(qh)
	qhi := xaBeLeafIvHi(qh)
	if ((clo < 0) || (alTruthy(valp) && (!alTruthy(zq)))) {
		return nil
	} else if alTruthy(nth(2, fr)) {
		return alCons(xaBeLeafIvSv(true, qlo, qhi, zq), alSym("bot"))
	} else {
		tt := xaBeLeafIvFdiv((nth(3, fr) - nth(4, fr)), s)
		top1 := (qhi + (chi * (tt + 1)))
		if (top1 <= xaBeLeafIvSmax()) {
			return alCons(xaBeLeafIvSv(true, qlo, top1, zq), xaBeLeafIvSv(true, qlo, (qhi + (chi * tt)), zq))
		} else {
			return nil
		}
	}
}

// Entry refinement map of block b from its feasible refs frs: the edge env of a single feasible ref (that edge
// dominates b), otherwise the env of b's immediate dominator; the entry block has none.
func xaBeLeafIvBlkEnv(st any, b any, frs any) any {
	if (b == 0) {
		return map[any]any{}
	} else if (pairp(frs) && (alTail(frs) == nil)) {
		return nth(3, alHead(frs))
	} else {
		idom := alGet(st, "idom")
		if alHas(idom, b) {
			return xaBeLeafIvEnv(st, alGet(idom, b))
		} else {
			return map[any]any{}
		}
	}
}

// Refs among frs whose source is NOT dominated by header h (entry-side contributions).
func xaBeLeafIvEnts(st any, h any, frs any, acc any) any {
	if (frs == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeLeafIvDomP(alGet(st, "idom"), h, nth(0, alHead(frs)))) {
		return xaBeLeafIvEnts(st, h, alTail(frs), acc)
	} else {
		return xaBeLeafIvEnts(st, h, alTail(frs), alCons(alHead(frs), acc))
	}
}

// Parameter results of block b: `(plist efacts)` where plist holds `(name type kind value)` (kind 'join / 'cf /
// 'widen) and efacts is nil or `(slot . refmap-or-bot)` for a matched counted loop's continuation edge.
func xaBeLeafIvParamsEval(st any, b any, frs any, env any) any {
	cfg := alGet(st, "cfg")
	ps := xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b))
	lps := alGet(st, "loops")
	lp := func() any { if (alHas(lps, b) && (!(alHas(alGet(st, "um"), b)))) { return alGet(lps, b) }; return nil }()
	ents := func() any { if alTruthy(lp) { return xaBeLeafIvEnts(st, b, frs, nil) }; return frs }()
	fp := alAnd(lp, func() any { return alGet(lp, "f") })
	j0 := func() any { if alTruthy(fp) { return alGet(lp, "j") }; return -1 }()
	eh := func() any { if alTruthy(fp) { return xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, j0, ps), alSym("bot")) }; return alSym("bot") }()
	fr := func() any { if (alTruthy(fp) && (!(alEq(eh, alSym("bot"))))) { return xaBeLeafIvClosedF(lp, eh, xaBeLeafIvOpvEnv(st, env, alGet(lp, "bop"))) }; return nil }()
	gs := func() any { if alTruthy(fr) { return xaBeLeafIvGvals(st, b, ents, env, ps, lp, fr, alGet(lp, "g"), nil) }; return nil }()
	return []any{
		xaBeLeafIvPlist(st, b, frs, ents, ps, ps, 0, lp, fr, gs, nil),
		func() any { if alTruthy(fr) { return alCons(alGet(lp, "slot"), func() any { if alTruthy(nth(2, fr)) { return alSym("bot") }; return xaBeLeafIvGfacts(cfg, gs, alPut(map[any]any{}, alGet(lp, "xk"), nth(1, fr))) }()) }; return nil }(),
	}
}

// Contributions at parameter j of block b from refs rs, plus the synthetic entry edge when b is the entry block.
func xaBeLeafIvPcontribs(st any, b any, rs any, j any, ps any) any {
	p := nth(j, ps)
	pty := alStr(xaAirVParamType(p))
	cs := xaBeLeafIvContribs(st, rs, j, pty, nil)
	if (b == 0) {
		return alCons(xaBeLeafIvSeedOf(st, xaAirVParamName(p), pty), cs)
	} else {
		return cs
	}
}

// Hull of step AVs across all latch entries `ps` (`(lb . sv-or-spec)`), or nil when any latch is unreachable yet.
func xaBeLeafIvGstepLatches(st any, env any, ps any, acc any) any {
	if (ps == nil) {
		if alEq(acc, alSym("bot")) {
			return nil
		} else {
			return acc
		}
	} else {
		it := alHead(ps)
		lb := alHead(it)
		sv := alTail(it)
		if (!(alHas(alGet(st, "reach"), lb))) {
			return nil
		} else {
			av := func() any {
				if stringp(sv) {
					return xaBeLeafIvOpvEnv(st, xaBeLeafIvEnv(st, lb), []any{alSym("var"), sv})
				} else if (pairp(sv) && alEq(alHead(sv), alSym("imm"))) {
					return xaBeLeafIvConst(alTail(sv))
				} else if (pairp(sv) && alEq(alHead(sv), alSym("var"))) {
					return xaBeLeafIvOpvEnv(st, env, []any{alSym("var"), alTail(sv)})
				} else {
					return xaBeLeafIvTop()
				}
			}()
			return xaBeLeafIvGstepLatches(st, env, alTail(ps), xaBeLeafIvJoin(acc, av))
		}
	}
}

// Rule (g) values `(j qname hdr cont)` of the lockstep parameters gl whose closed form exists.
func xaBeLeafIvGvals(st any, b any, ents any, env any, ps any, lp any, fr any, gl any, acc any) any {
	if (gl == nil) {
		return reverse(acc)
	} else {
		g := alHead(gl)
		sp := nth(2, g)
		cav := func() any {
			if alEq(alHead(sp), alSym("imm")) {
				return xaBeLeafIvConst(alTail(sp))
			} else if alEq(alHead(sp), alSym("var")) {
				return xaBeLeafIvOpvEnv(st, env, []any{alSym("var"), alTail(sp)})
			} else if alEq(alHead(sp), alSym("latches")) {
				return xaBeLeafIvGstepLatches(st, env, alTail(sp), alSym("bot"))
			} else {
				return nil
			}
		}()
		qh := xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, nth(0, g), ps), alSym("bot"))
		cg := func() any { if ((cav == nil) || alEq(qh, alSym("bot"))) { return nil }; return xaBeLeafIvClosedG(qh, cav, nth(3, g), alHead(alGet(lp, "steps")), fr) }()
		return xaBeLeafIvGvals(
			st,
			b,
			ents,
			env,
			ps,
			lp,
			fr,
			alTail(gl),
			func() any { if (cg == nil) { return acc }; return alCons([]any{nth(0, g), nth(1, g), alHead(cg), alTail(cg)}, acc) }(),
		)
	}
}

// Add each rule (g) continuation fact to refinement map m.
func xaBeLeafIvGfacts(cfg any, gs any, m any) any {
	if (gs == nil) {
		return m
	} else {
		return xaBeLeafIvGfacts(
			cfg,
			alTail(gs),
			alPut(m, xaBeLeafIvCkey(cfg, nth(1, alHead(gs))), nth(3, alHead(gs))),
		)
	}
}

// Rule (g) entry for parameter index j, or nil.
func xaBeLeafIvGfind(gs any, j any) any {
	if (gs == nil) {
		return nil
	} else if (nth(0, alHead(gs)) == j) {
		return alHead(gs)
	} else {
		return xaBeLeafIvGfind(alTail(gs), j)
	}
}

// Per-parameter results in order (aps is the full parameter list, ps its unvisited tail at index j).
func xaBeLeafIvPlist(st any, b any, frs any, ents any, aps any, ps any, j any, lp any, fr any, gs any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		g := xaBeLeafIvGfind(gs, j)
		r := func() any {
			if alEqual(pty, "b1") {
				return []any{alSym("join"), xaBeLeafIvB1Join(xaBeLeafIvPcontribs(st, b, frs, j, aps))}
			} else if (alTruthy(fr) && (j == alGet(lp, "j"))) {
				return []any{alSym("cf"), nth(0, fr)}
			} else if alTruthy(g) {
				return []any{alSym("cf"), nth(2, g)}
			} else if (alTruthy(lp) && alTruthy(xaBeX64LeafInP(pn, alGet(lp, "pass")))) {
				return []any{alSym("join"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, ents, j, aps), alSym("bot"))}
			} else if alTruthy(lp) {
				return []any{alSym("widen"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, frs, j, aps), alSym("bot"))}
			} else {
				return []any{alSym("join"), xaBeLeafIvHull(xaBeLeafIvPcontribs(st, b, frs, j, aps), alSym("bot"))}
			}
		}()
		return xaBeLeafIvPlist(
			st,
			b,
			frs,
			ents,
			aps,
			alTail(ps),
			alWrap((j + 1)),
			lp,
			fr,
			gs,
			alCons([]any{pn, pty, nth(0, r), nth(1, r)}, acc),
		)
	}
}

// Store one block parameter result under the per-SSA widening budget (Neon R4-3): at most 4 `(S, U)` growths per
// round (a 5th is absorbing top), unmatched loop-header parameters widen still-growing bounds after 2 visits.
// Returns `(st . changed-p)`.
func xaBeLeafIvPutParam(st any, pe any) any {
	pn := nth(0, pe)
	pty := nth(1, pe)
	kind := nth(2, pe)
	val := nth(3, pe)
	if alEqual(pty, "b1") {
		bc := alGet(st, "bc")
		old := func() any { if alHas(bc, pn) { return alGet(bc, pn) }; return alSym("none") }()
		v := func() any {
			if alEq(old, alSym("none")) {
				return val
			} else if alEq(old, val) {
				return val
			} else {
				return nil
			}
		}()
		return alCons(alPut(st, "bc", alPut(bc, pn, v)), (!(alEq(old, v))))
	} else {
		vals := alGet(st, "vals")
		old := func() any { if alHas(vals, pn) { return alGet(vals, pn) }; return alSym("bot") }()
		nv := func() any { if alEq(val, alSym("bot")) { return xaBeLeafIvTop() }; return val }()
		v0 := func() any { if alEq(kind, alSym("cf")) { return nv }; return xaBeLeafIvJoin(old, nv) }()
		sug := ((!(alEq(old, alSym("bot")))) &&
			(!(alTruthy(xaBeLeafIvLeq(
				xaBeLeafIvNorm(xaBeLeafIvLo(v0), xaBeLeafIvHi(v0), xaBeLeafIvUlo(v0), xaBeLeafIvUhi(v0), nil),
				xaBeLeafIvNorm(
					xaBeLeafIvLo(old),
					xaBeLeafIvHi(old),
					xaBeLeafIvUlo(old),
					xaBeLeafIvUhi(old),
					nil,
				),
			)))))
		gm := alGet(st, "grow")
		gn := func() any {
			if alTruthy(sug) {
				return alWrap((func() any { if alHas(gm, pn) { return alGet(gm, pn) }; return 0 }() + 1))
			} else if alHas(gm, pn) {
				return alGet(gm, pn)
			} else {
				return 0
			}
		}()
		vm := alGet(st, "vis")
		vn := alWrap((func() any { if alHas(vm, pn) { return alGet(vm, pn) }; return 0 }() + 1))
		v := func() any {
			if (gn > 4) {
				return xaBeLeafIvTop()
			} else if (alEq(kind, alSym("widen")) && alTruthy(sug) && (gn > 1)) {
				if alTruthy(xaBeLeafIvZ(v0)) {
					wlo := func() any { if (xaBeLeafIvLo(v0) < xaBeLeafIvLo(old)) { return xaBeLeafIvSmin() }; return xaBeLeafIvLo(old) }()
					whi := func() any { if (xaBeLeafIvHi(v0) > xaBeLeafIvHi(old)) { return xaBeLeafIvSmax() }; return xaBeLeafIvHi(old) }()
					return xaBeLeafIvSv(true, wlo, whi, true)
				} else {
					return xaBeLeafIvNorm(xaBeLeafIvSmin(), xaBeLeafIvSmax(), 0, xaBeLeafIvUmax(), nil)
				}
			} else {
				return v0
			}
		}()
		return alCons(alPut(alPut(alPut(st, "vals", alPut(vals, pn, v)), "grow", alPut(gm, pn, gn)), "vis", alPut(vm, pn, vn)), (!((!(alEq(old, alSym("bot")))) && alTruthy(xaBeLeafIvEqv(v, old)))))
	}
}

// Store all parameter results; `(st . changed-keys)`.
func xaBeLeafIvPutParams(st any, pl any, chg any) any {
	if (pl == nil) {
		return alCons(st, chg)
	} else {
		r := xaBeLeafIvPutParam(st, alHead(pl))
		return xaBeLeafIvPutParams(
			alHead(r),
			alTail(pl),
			func() any { if alTruthy(alTail(r)) { return alCons(nth(0, alHead(pl)), chg) }; return chg }(),
		)
	}
}

// Store instruction facts monotonically (AVs join, a b1 constant that changes becomes unknown); `(st . changed-keys)`.
func xaBeLeafIvPutFacts(st any, fs any, chg any) any {
	if (fs == nil) {
		return alCons(st, chg)
	} else {
		f := alHead(fs)
		if alEq(nth(0, f), alSym("bc")) {
			bc := alGet(st, "bc")
			old := func() any { if alHas(bc, nth(1, f)) { return alGet(bc, nth(1, f)) }; return alSym("none") }()
			v := func() any {
				if alEq(old, alSym("none")) {
					return nth(2, f)
				} else if alEq(old, nth(2, f)) {
					return old
				} else {
					return nil
				}
			}()
			return xaBeLeafIvPutFacts(
				alPut(st, "bc", alPut(bc, nth(1, f), v)),
				alTail(fs),
				func() any { if (!(alEq(old, v))) { return alCons(nth(1, f), chg) }; return chg }(),
			)
		} else {
			vals := alGet(st, "vals")
			old := func() any { if alHas(vals, nth(1, f)) { return alGet(vals, nth(1, f)) }; return alSym("bot") }()
			v := xaBeLeafIvJoin(old, nth(2, f))
			return xaBeLeafIvPutFacts(
				alPut(st, "vals", alPut(vals, nth(1, f), v)),
				alTail(fs),
				func() any { if (alEq(old, alSym("bot")) || (!(alTruthy(xaBeLeafIvEqv(v, old))))) { return alCons(nth(1, f), chg) }; return chg }(),
			)
		}
	}
}

// Evaluate and store instructions i..n-1 of a block under env; `(st . changed-keys)`.
func xaBeLeafIvPutInsts(st any, env any, insts any, i any, n any, chg any) any {
	if (i >= n) {
		return alCons(st, chg)
	} else {
		r := xaBeLeafIvPutFacts(st, xaBeLeafIvInstEval(st, env, xaAirVInstAt(insts, i)), chg)
		return xaBeLeafIvPutInsts(alHead(r), env, insts, alWrap((i + 1)), n, alTail(r))
	}
}

// Equality of two refinement maps (or 'bot).
func xaBeLeafIvEnvEq(a any, b any) any {
	if (alEq(a, alSym("bot")) || alEq(b, alSym("bot"))) {
		return alEq(a, b)
	} else if ((a == nil) || (b == nil)) {
		return ((a == nil) && (b == nil))
	} else if (!(alLen(a) == alLen(b))) {
		return nil
	} else {
		return xaBeLeafIvEnvEqKs(a, b, mapKeys(a))
	}
}

func xaBeLeafIvEnvEqKs(a any, b any, ks any) any {
	if (ks == nil) {
		return true
	} else if (alHas(b, alHead(ks)) && alTruthy(xaBeLeafIvEqv(alGet(a, alHead(ks)), alGet(b, alHead(ks))))) {
		return xaBeLeafIvEnvEqKs(a, b, alTail(ks))
	} else {
		return nil
	}
}

// Published outgoing edge-env list for block b (slots 1 and 2 for `br`, slot 0 for other blocks with successors).
func xaBeLeafIvOutEenvs(st any, b any) any {
	cfg := alGet(st, "cfg")
	tm := xaAirBlkTerm(xaAirVBlkAt(alGet(cfg, "blks"), b))
	if alEqual(alStr(xaAirTermOp(tm)), "br") {
		return []any{xaBeLeafIvEdgeEnv(st, b, 1), xaBeLeafIvEdgeEnv(st, b, 2)}
	} else if pairp(xaBeLeafIvSuccs(cfg, b)) {
		return []any{xaBeLeafIvEdgeEnv(st, b, 0)}
	} else {
		return nil
	}
}

func xaBeLeafIvEenvsEq(a any, b any) any {
	if ((a == nil) && (b == nil)) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if alTruthy(xaBeLeafIvEnvEq(alHead(a), alHead(b))) {
		return xaBeLeafIvEenvsEq(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// Visit block b: recompute its env, parameters (joins, closed forms, budget), instruction facts, counted-loop
// continuation facts, and outgoing edge-envs. Returns `(st . blocks-to-enqueue)`.
func xaBeLeafIvVisit(st any, b any) any {
	cfg := alGet(st, "cfg")
	frs := xaBeLeafIvFeasible(st, xaBeLeafIvPreds(cfg, b), nil)
	if ((!(b == 0)) && (frs == nil)) {
		return alCons(st, nil)
	} else {
		first := (!(alHas(alGet(st, "reach"), b)))
		env := xaBeLeafIvBlkEnv(st, b, frs)
		envChg := alOr(first, func() any { return (!(alTruthy(xaBeLeafIvEnvEq(env, xaBeLeafIvEnv(st, b))))) })
		imp1 := xaBeLeafIvBlkImp(st, b, frs, env)
		impChg := alOr(first, func() any { return (!(alTruthy(xaBeLeafIvImpEq(imp1, xaBeLeafIvImpOf(st, b))))) })
		st1 := alPut(alPut(alPut(st, "reach", alPut(alGet(st, "reach"), b, true)), "env", alPut(alGet(st, "env"), b, env)), "imp", alPut(alGet(st, "imp"), b, imp1))
		pe := xaBeLeafIvParamsEval(st1, b, frs, env)
		r2 := xaBeLeafIvPutParams(st1, nth(0, pe), nil)
		efk := func() any { if alTruthy(nth(1, pe)) { return alCat(alStr(b), ":", alStr(alHead(nth(1, pe)))) }; return nil }()
		ef0 := alGet(alHead(r2), "ef")
		stale := xaBeLeafIvEfStale(ef0, b, efk)
		ef := xaBeLeafIvEfDrop(ef0, stale)
		efChg := alOr(
			pairp(stale),
			func() any {
				return alAnd(
					efk,
					func() any {
						return ((!(alHas(ef, efk))) || (!(alTruthy(xaBeLeafIvEnvEq(alGet(ef, efk), alTail(nth(1, pe)))))))
					},
				)
			},
		)
		st3 := alPut(alHead(r2), "ef", func() any { if alTruthy(efk) { return alPut(ef, efk, alTail(nth(1, pe))) }; return ef }())
		insts := xaAirBlkInsts(xaAirVBlkAt(alGet(cfg, "blks"), b))
		r4 := xaBeLeafIvPutInsts(st3, env, insts, 0, xaAirVNinsts(insts), nil)
		st4 := alHead(r4)
		ee := xaBeLeafIvOutEenvs(st4, b)
		eem := alGet(st4, "eenv")
		eeChg := alOr(
			first,
			func() any {
				return ((!(alHas(eem, b))) || (!(alTruthy(xaBeLeafIvEenvsEq(ee, alGet(eem, b))))))
			},
		)
		st5 := func() any { if alTruthy(eeChg) { return alPut(st4, "eenv", alPut(eem, b, ee)) }; return st4 }()
		ck := xaAppendFast(alTail(r2), alTail(r4))
		if (alTruthy(first) ||
			alTruthy(envChg) ||
			alTruthy(impChg) ||
			alTruthy(efChg) ||
			alTruthy(eeChg) ||
			pairp(ck)) {
			return alCons(st5, xaBeLeafIvDependentsCk(st5, b, ck))
		} else {
			return alCons(st5, nil)
		}
	}
}

// Keys of the continuation-edge facts `b:1` / `b:2` stored in ef for header b other than efk (the slot the current
// visit matched, nil when rule (f) is unmatched or its closed form failed): every such fact is stale and must go.
func xaBeLeafIvEfStale(ef any, b any, efk any) any {
	k1 := alCat(alStr(b), ":1")
	k2 := alCat(alStr(b), ":2")
	return xaAppendFast(
		func() any { if (alHas(ef, k1) && (!(alEqual(k1, efk)))) { return []any{k1} }; return nil }(),
		func() any { if (alHas(ef, k2) && (!(alEqual(k2, efk)))) { return []any{k2} }; return nil }(),
	)
}

// ef without the keys ks.
func xaBeLeafIvEfDrop(ef any, ks any) any {
	if (ks == nil) {
		return ef
	} else {
		return xaBeLeafIvEfDrop(alDel(ef, alHead(ks)), alTail(ks))
	}
}

// Blocks to revisit after block b changed: CFG successors, dominator children (inheriting env/imp from b), and
// readers of only the keys `ck` whose stored `vals`/`bc` entry actually changed (preventing O(V^2) wakeups from
// unchanged `l.val.bits`/`h.refine` aliases).
func xaBeLeafIvDependentsCk(st any, b any, ck any) any {
	cfg := alGet(st, "cfg")
	s1 := xaBeLeafIvRefTgts(xaBeLeafIvSuccs(cfg, b), nil)
	s2 := func() any { if (ck == nil) { return s1 }; return xaBeLeafIvReaders(st, ck, s1) }()
	kids := alGet(st, "kids")
	return xaAppendFast(func() any { if alHas(kids, b) { return alGet(kids, b) }; return nil }(), s2)
}

// Targets of successor refs rs.
func xaBeLeafIvRefTgts(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafIvRefTgts(alTail(rs), alCons(nth(1, alHead(rs)), acc))
	}
}

// Blocks reading any name congruent (same key) to a name of nms (including blocks whose `imp` map mentions key k).
func xaBeLeafIvReaders(st any, nms any, acc any) any {
	if (nms == nil) {
		return acc
	} else {
		ku := alGet(st, "kuses")
		k := xaBeLeafIvCkey(alGet(st, "cfg"), alHead(nms))
		a1 := xaAppendFast(func() any { if alHas(ku, k) { return alGet(ku, k) }; return nil }(), acc)
		a2 := func() any {
			if (alTruthy(xaBeX64LeafInP(k, alGet(st, "imp-ns"))) ||
				alTruthy(xaBeX64LeafInP(k, alGet(st, "imp-ps")))) {
				return xaBeLeafIvImpReaders(alGet(st, "imp"), mapKeys(alGet(st, "imp")), k, a1)
			} else {
				return a1
			}
		}()
		return xaBeLeafIvReaders(st, alTail(nms), a2)
	}
}

func xaBeLeafIvImpReaders(imp any, bs any, k any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		im := alGet(imp, alHead(bs))
		return xaBeLeafIvImpReaders(
			imp,
			alTail(bs),
			k,
			func() any { if ((alLen(im) > 0) && alTruthy(xaBeLeafIvImpMentionsP(im, mapKeys(im), k))) { return alCons(alHead(bs), acc) }; return acc }(),
		)
	}
}

func xaBeLeafIvImpMentionsP(im any, ks any, k any) any {
	if (ks == nil) {
		return nil
	} else if (alEqual(alHead(ks), k) || alTruthy(xaBeX64LeafInP(k, alGet(im, alHead(ks))))) {
		return true
	} else {
		return xaBeLeafIvImpMentionsP(im, alTail(ks), k)
	}
}

// Insert the blocks of bs into the RPO-sorted, deduplicated worklist wl.
func xaBeLeafIvWlAdd(wl any, bs any, pos any) any {
	if (bs == nil) {
		return wl
	} else {
		return xaBeLeafIvWlAdd(xaBeLeafIvWlIns(wl, alHead(bs), pos), alTail(bs), pos)
	}
}

func xaBeLeafIvWlIns(wl any, b any, pos any) any {
	return xaBeLeafIvWlInsAcc(wl, b, pos, nil)
}

func xaBeLeafIvWlInsAcc(wl any, b any, pos any, acc any) any {
	if (!(alHas(pos, b))) {
		return xaRevPrepend(acc, wl)
	} else if (wl == nil) {
		return reverse(alCons(b, acc))
	} else if (alHead(wl) == b) {
		return xaRevPrepend(acc, wl)
	} else if (alGet(pos, b) < alGet(pos, alHead(wl))) {
		return xaRevPrepend(acc, alCons(b, wl))
	} else {
		return xaBeLeafIvWlInsAcc(alTail(wl), b, pos, alCons(alHead(wl), acc))
	}
}

// Deduplicated worklist that always pops the earliest queued block in RPO, hard-capped at `fuel` visits
// (reaching the cap is an implementation fault: 'fail declines cloning).
func xaBeLeafIvWl(st any, wl any, fuel any) any {
	if (wl == nil) {
		return st
	} else if (fuel <= 0) {
		return alSym("fail")
	} else {
		r := xaBeLeafIvVisit(st, alHead(wl))
		return xaBeLeafIvWl(
			alHead(r),
			xaBeLeafIvWlAdd(alTail(wl), alTail(r), alGet(st, "pos")),
			alWrap((fuel - 1)),
		)
	}
}

// True when every key of the stored env `se` is refined at least as tightly by the recomputed env `re`.
func xaBeLeafIvEnvSoundP(re any, se any, ks any) any {
	if (ks == nil) {
		return true
	} else if alEq(re, alSym("bot")) {
		return true
	} else if (alHas(re, alHead(ks)) && alTruthy(xaBeLeafIvLeq(alGet(re, alHead(ks)), alGet(se, alHead(ks))))) {
		return xaBeLeafIvEnvSoundP(re, se, alTail(ks))
	} else {
		return nil
	}
}

// True when every AV of xs is contained in stored AV s.
func xaBeLeafIvAllLeqP(xs any, s any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(xaBeLeafIvLeq(alHead(xs), s)) {
		return xaBeLeafIvAllLeqP(alTail(xs), s)
	} else {
		return nil
	}
}

// Check one recomputed parameter result against the stored state (closed forms must equal and contain every latch).
func xaBeLeafIvChkParam(st any, b any, frs any, ents any, ps any, j any, pe any) any {
	pn := nth(0, pe)
	pty := nth(1, pe)
	kind := nth(2, pe)
	val := nth(3, pe)
	if alEqual(pty, "b1") {
		bc := alGet(st, "bc")
		return (alHas(bc, pn) && ((alGet(bc, pn) == nil) || alEq(alGet(bc, pn), val)))
	} else {
		vals := alGet(st, "vals")
		return alAnd(
			alHas(vals, pn),
			func() any {
				return alAnd(
					(!(alEq(alGet(vals, pn), alSym("bot")))),
					func() any {
						return func() any {
							if alEq(kind, alSym("cf")) {
								return alAnd(
									xaBeLeafIvEqv(val, alGet(vals, pn)),
									func() any {
										return xaBeLeafIvAllLeqP(
											xaBeLeafIvContribs(st, xaBeLeafIvMinusRefs(frs, ents), j, pty, nil),
											alGet(vals, pn),
										)
									},
								)
							} else {
								return xaBeLeafIvLeq(val, alGet(vals, pn))
							}
						}()
					},
				)
			},
		)
	}
}

// Refs of frs not in ents (by identity).
func xaBeLeafIvMinusRefs(frs any, ents any) any {
	return xaBeLeafIvMinusRefsAcc(frs, ents, nil)
}

func xaBeLeafIvMinusRefsAcc(frs any, ents any, acc any) any {
	if (frs == nil) {
		return reverse(acc)
	} else if alTruthy(member(alHead(frs), ents)) {
		return xaBeLeafIvMinusRefsAcc(alTail(frs), ents, acc)
	} else {
		return xaBeLeafIvMinusRefsAcc(alTail(frs), ents, alCons(alHead(frs), acc))
	}
}

// Check every parameter result of block b.
func xaBeLeafIvChkParams(st any, b any, frs any, ents any, ps any, j any, pl any) any {
	if (pl == nil) {
		return true
	} else if alTruthy(xaBeLeafIvChkParam(st, b, frs, ents, ps, j, alHead(pl))) {
		return xaBeLeafIvChkParams(st, b, frs, ents, ps, alWrap((j + 1)), alTail(pl))
	} else {
		return nil
	}
}

// Check recomputed instruction facts of insts i..n-1 against the stored ones.
func xaBeLeafIvChkInsts(st any, env any, insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaBeLeafIvChkFacts(st, xaBeLeafIvInstEval(st, env, xaAirVInstAt(insts, i)))) {
		return xaBeLeafIvChkInsts(st, env, insts, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

func xaBeLeafIvChkFacts(st any, fs any) any {
	if (fs == nil) {
		return true
	} else if alEq(nth(0, alHead(fs)), alSym("bc")) {
		bc := alGet(st, "bc")
		f := alHead(fs)
		return alAnd(
			alHas(bc, nth(1, f)),
			func() any {
				return alAnd(
					((alGet(bc, nth(1, f)) == nil) || alEq(alGet(bc, nth(1, f)), nth(2, f))),
					func() any {
						return xaBeLeafIvChkFacts(st, alTail(fs))
					},
				)
			},
		)
	} else {
		vals := alGet(st, "vals")
		f := alHead(fs)
		return alAnd(
			alHas(vals, nth(1, f)),
			func() any {
				return alAnd(
					xaBeLeafIvLeq(nth(2, f), alGet(vals, nth(1, f))),
					func() any {
						return xaBeLeafIvChkFacts(st, alTail(fs))
					},
				)
			},
		)
	}
}

// Checked post-fixpoint for block b (Opus R4-1, Neon R4-1, Sol R3-5): reachability agrees with stored facts, the
// stored env is sound, every parameter contains each reachable incoming contribution (closed forms equal), counted
// loop continuation facts equal their closed forms, and every transfer is contained in the stored value.
func xaBeLeafIvChkBlk(st any, b any) any {
	cfg := alGet(st, "cfg")
	frs := xaBeLeafIvFeasible(st, xaBeLeafIvPreds(cfg, b), nil)
	now := ((b == 0) || pairp(frs))
	stored := alHas(alGet(st, "reach"), b)
	if (alTruthy(now) && (!alTruthy(stored))) {
		return nil
	} else if (!alTruthy(stored)) {
		return true
	} else {
		env := xaBeLeafIvBlkEnv(st, b, frs)
		senv := xaBeLeafIvEnv(st, b)
		pe := xaBeLeafIvParamsEval(st, b, frs, senv)
		lps := alGet(st, "loops")
		lp := func() any { if (alHas(lps, b) && (!(alHas(alGet(st, "um"), b)))) { return alGet(lps, b) }; return nil }()
		ents := func() any { if alTruthy(lp) { return xaBeLeafIvEnts(st, b, frs, nil) }; return frs }()
		ps := xaAirBlkParams(xaAirVBlkAt(alGet(cfg, "blks"), b))
		efk := func() any { if alTruthy(nth(1, pe)) { return alCat(alStr(b), ":", alStr(alHead(nth(1, pe)))) }; return nil }()
		insts := xaAirBlkInsts(xaAirVBlkAt(alGet(cfg, "blks"), b))
		return alAnd(
			xaBeLeafIvEnvSoundP(env, senv, mapKeys(senv)),
			func() any {
				return alAnd(
					xaBeLeafIvImpSoundP(st, b, frs, xaBeLeafIvImpOf(st, b)),
					func() any {
						return alAnd(
							xaBeLeafIvChkParams(st, b, frs, ents, ps, 0, nth(0, pe)),
							func() any {
								return alAnd(
									(xaBeLeafIvEfStale(alGet(st, "ef"), b, efk) == nil),
									func() any {
										return alAnd(
											alOr(
												(efk == nil),
												func() any {
													return alAnd(
														alHas(alGet(st, "ef"), efk),
														func() any {
															return xaBeLeafIvEnvEq(alGet(alGet(st, "ef"), efk), alTail(nth(1, pe)))
														},
													)
												},
											),
											func() any {
												return xaBeLeafIvChkInsts(st, senv, insts, 0, xaAirVNinsts(insts))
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

// Check every block of the RPO.
func xaBeLeafIvChkAll(st any, rpo any) any {
	if (rpo == nil) {
		return true
	} else if alTruthy(xaBeLeafIvChkBlk(st, alHead(rpo))) {
		return xaBeLeafIvChkAll(st, alTail(rpo))
	} else {
		return nil
	}
}

// Map every key to the blocks reading any congruent name.
func xaBeLeafIvKuses(cfg any, ks any, um any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := xaBeLeafIvCkey(cfg, alHead(ks))
		return xaBeLeafIvKuses(
			cfg,
			alTail(ks),
			um,
			alPut(acc, k, xaAppendFast(
				alGet(um, alHead(ks)),
				func() any { if alHas(acc, k) { return alGet(acc, k) }; return nil }(),
			)),
		)
	}
}

// Map every block to its dominator-tree children.
func xaBeLeafIvKids(rpo any, idom any, acc any) any {
	if (rpo == nil) {
		return acc
	} else {
		b := alHead(rpo)
		return xaBeLeafIvKids(
			alTail(rpo),
			idom,
			func() any { if (b == 0) { return acc }; return alPut(acc, alGet(idom, b), alCons(b, func() any { if alHas(acc, alGet(idom, b)) { return alGet(acc, alGet(idom, b)) }; return nil }())) }(),
		)
	}
}

// Total block-parameter count of blks.
func xaBeLeafIvNparams(blks any, b any, nb any, n any) any {
	if (b >= nb) {
		return n
	} else {
		return xaBeLeafIvNparams(
			blks,
			alWrap((b + 1)),
			nb,
			alWrap((n + xaListLen(xaAirBlkParams(xaAirVBlkAt(blks, b))))),
		)
	}
}

// One round of the Section 3.3 abstract interpretation on fn with parameter seeds `seeds` (name -> AV): the
// reducibility gate, the deduplicated RPO worklist under the 7-transition per-SSA budget and the
// `#blocks * (7 * #block-params + 1)` visit cap, then the checked post-fixpoint. Returns the analysis state or 'fail.
func xaBeLeafIvAnalyze(fn any, seeds any) any {
	cfg := xaBeLeafIvCfg(fn)
	if alEq(cfg, alSym("fail")) {
		return alSym("fail")
	} else {
		rpo := xaBeLeafIvRpo(cfg)
		pos := xaBeLeafIvRpoPos(rpo, 0, map[any]any{})
		idom := xaBeLeafIvIdom(cfg, rpo, pos)
		if (!(alTruthy(xaBeLeafIvReducibleP(cfg, rpo, pos, idom)))) {
			return alSym("fail")
		} else {
			nb := alGet(cfg, "nb")
			cap_2 := alWrap((nb * alWrap((alWrap((7 * xaBeLeafIvNparams(alGet(cfg, "blks"), 0, nb, 0))) + 1))))
			ips := xaBeLeafIvImpSeedPs(cfg, seeds)
			ins := xaBeLeafIvImpSeedNs(cfg, ips)
			st0 := xaBeLeafIvPuts(
				map[any]any{},
				[]any{
					"cfg",
					cfg,
					"rpo",
					rpo,
					"pos",
					pos,
					"idom",
					idom,
					"seeds",
					seeds,
					"loops",
					xaBeLeafIvLoops(cfg, rpo, idom, map[any]any{}),
					"um",
					map[any]any{},
					"kuses",
					xaBeLeafIvKuses(cfg, mapKeys(alGet(cfg, "uses")), alGet(cfg, "uses"), map[any]any{}),
					"kids",
					xaBeLeafIvKids(rpo, idom, map[any]any{}),
					"imp-ps",
					ips,
					"imp-ns",
					ins,
					"imp",
					map[any]any{},
					"vals",
					map[any]any{},
					"bc",
					map[any]any{},
					"env",
					map[any]any{},
					"eenv",
					map[any]any{},
					"reach",
					map[any]any{},
					"grow",
					map[any]any{},
					"vis",
					map[any]any{},
					"ef",
					map[any]any{},
				},
			)
			st1 := xaBeLeafIvWl(st0, []any{0}, cap_2)
			if (alEq(st1, alSym("fail")) || (!(alTruthy(xaBeLeafIvChkAll(st1, rpo))))) {
				return alSym("fail")
			} else {
				return st1
			}
		}
	}
}

// True when block b is reachable in analysis state st.
func xaBeLeafIvReachedP(st any, b any) any {
	return alHas(alGet(st, "reach"), b)
}

// Proven branch decision of reachable block b ('true / 'false / nil): an infeasible or rule (f) 'bot edge is never
// taken.
func xaBeLeafIvDecision(st any, b any) any {
	if alTruthy(xaBeLeafIvReachedP(st, b)) {
		return nth(0, xaBeLeafIvBrInfo(st, b))
	} else {
		return nil
	}
}

// Block index of block name nm in analysis state st, or nil.
func xaBeLeafIvBidx(st any, nm any) any {
	bi := alGet(alGet(st, "cfg"), "bidx")
	if alHas(bi, nm) {
		return alGet(bi, nm)
	} else {
		return nil
	}
}

