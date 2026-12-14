// [Alien pure view (go) | 261 fns, 0 structs | 0 effectful]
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

// True for an integer that fits the 61-bit fixnum range (BigInt literals and floats are never fixnums).
func xctFixP(x any) bool {
	return (numberp(x) && (x >= -1152921504606846976) && (x < 1152921504606846976))
}

// Build a normalized abstract value: a fully known value is always public.
func xctMk(s any, kz int64, ko int64, hz any, fx any, rs any, so any) any {
	full := alAnd(hz, func() any { return ((kz | ko) == 65535) })
	return []any{
		func() any { if alTruthy(full) { return nil }; return s }(),
		kz,
		ko,
		hz,
		func() any { if alTruthy(full) { return true }; return fx }(),
		rs,
		so,
		hz,
		nil,
		nil,
		nil,
		nil,
		nil,
	}
}

// Secret flag of an abstract value.
func xctS(v any) any {
	return alAt(v, 0)
}

// Known-zero mask of bits 0..15.
func xctKz(v any) int64 {
	return alAt(v, 1)
}

// Known-one mask of bits 0..15.
func xctKo(v any) int64 {
	return alAt(v, 2)
}

// True when bits 16..63 are known zero.
func xctHz(v any) any {
	return alAt(v, 3)
}

// True when the value lies in the signed 61-bit fixnum range.
func xctFx(v any) any {
	return alAt(v, 4)
}

// Region set the value may point into (nil = not a pointer).
func xctRs(v any) any {
	return alAt(v, 5)
}

// Stack offset of a stack pointer (Level B), or nil.
func xctSo(v any) any {
	return alAt(v, 6)
}

// True when the value is known non-negative.
func xctNn(v any) any {
	return alAt(v, 7)
}

// Object position of a pointer (exact, (lb) or nil).
func xctPo(v any) any {
	return alAt(v, 8)
}

// Possible exact byte lengths of the string v points to, when v is a tagged string pointer (object position 2).
func xctLn(v any) any {
	if alEqual(xctPo(v), 2) {
		return alAt(v, 9)
	} else {
		return nil
	}
}

// True for an object length/capacity word: it counts elements of an allocated object, so it is below 2^57 (no
// virtual address space holds 2^57 bytes) and shifting it left by at most 3 stays a non-negative fixnum.
func xctSm(v any) any {
	return alAt(v, 10)
}

// Known signed lower bound of a non-negative fixnum scalar (Level B `xcb-sgn-refine`), or nil.
func xctLb(v any) any {
	return alAt(v, 11)
}

// Proven exclusive unsigned upper bound u > 0 (0 <=u v < u, Level B `xcb-uub-refine`), or nil.
func xctUub(v any) any {
	return alAt(v, 12)
}

// Effective exclusive unsigned upper bound u > 0 (0 <=u v < u) from slot 12 and known bits (hz + kz), or nil.
func xctUubOf(v any) any {
	u0 := xctUub(v)
	kb := func() any { if alTruthy(xctHz(v)) { return alWrap(((xctKz(v) ^ 65535) + 1)) }; return nil }()
	if (numberp(u0) && numberp(kb)) {
		if (u0 < kb) {
			return u0
		} else {
			return kb
		}
	} else if numberp(u0) {
		return u0
	} else if numberp(kb) {
		return kb
	} else {
		return nil
	}
}

// Effective lower bound of a non-negative scalar `v` (from slot 11 or exact known constant), or nil.
func xctLbOf(v any) any {
	if numberp(xctLb(v)) {
		return xctLb(v)
	} else if alTruthy(xctKnownP(v)) {
		return xctKo(v)
	} else {
		return nil
	}
}

// Align an inclusive non-negative bound `m` down using trailing known-zero bits `kz` (up to 64-byte stride).
// local
func xctAlignMax(m int64, kz int64) int64 {
	if ((kz & 63) == 63) {
		return (m & -64)
	} else if ((kz & 31) == 31) {
		return (m & -32)
	} else if ((kz & 15) == 15) {
		return (m & -16)
	} else if ((kz & 7) == 7) {
		return (m & -8)
	} else if ((kz & 3) == 3) {
		return (m & -4)
	} else if ((kz & 1) == 1) {
		return (m & -2)
	} else {
		return m
	}
}

// Inclusive upper bound of a proven non-negative scalar `v` (from exclusive `xct-uub-of` and trailing known-zero
// alignment bits in `kz`), or nil when unbounded.
func xctMaxOf(v any) any {
	u := xctUubOf(v)
	if ((!numberp(u)) || (u <= 0)) {
		return nil
	} else {
		return xctAlignMax(alWrap((u - 1)), xctKz(v))
	}
}

// Copy v with length set ln.
func xctWithLn(v any, ln any) any {
	return alPut(v, 9, ln)
}

// Join of two length sets: their union, or unknown (nil) when either is unknown or the union exceeds 8 lengths.
func xctLnJoin(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else {
		u := xavListFold(
			func(acc any, k any) any {
				return alPut(acc, k, true)
			},
			a,
			mapKeys(b),
		)
		if (alLen(u) > 8) {
			return nil
		} else {
			return u
		}
	}
}

// Copy v marked non-negative.
func xctWithNn(v any) any {
	return alPut(v, 7, true)
}

// Copy v with object position po.
func xctWithPo(v any, po any) any {
	return alPut(v, 8, po)
}

// The region set of an unattributed pointer.
func xctUnkRs() any {
	return alPut(map[any]any{}, "unk", true)
}

// A public value with no known bits that is not a pointer.
func xctPub() any {
	return xctMk(nil, 0, 0, nil, nil, nil, nil)
}

// Fail-closed top: a secret value that may point anywhere.
func xctTop() any {
	return xctMk(true, 0, 0, nil, nil, xctUnkRs(), nil)
}

// A secret scalar with no known bits.
func xctSec() any {
	return xctMk(true, 0, 0, nil, nil, nil, nil)
}

// Abstract value of an integer constant (BigInt constants are public with no known bits).
func xctConst(c any) any {
	if alTruthy(xctFixP(c)) {
		lo := (c & 65535)
		v := xctMk(nil, (lo ^ 65535), lo, ((c >= 0) && (c < 65536)), true, nil, nil)
		if (c >= 0) {
			return xctWithNn(v)
		} else {
			return v
		}
	} else {
		return xctPub()
	}
}

// Copy v with a new secret flag.
func xctWithS(v any, s any) any {
	return alPut(v, 0, func() any { if alTruthy(xctKnownP(v)) { return nil }; return s }())
}

// Copy v with a new region set and stack offset.
func xctWithRs(v any, rs any, so any) any {
	return alPut(alPut(v, 5, rs), 6, so)
}

// True when every bit of v is known (v is a public constant).
func xctKnownP(v any) bool {
	return (alTruthy(xctHz(v)) && ((xctKz(v) | xctKo(v)) == 65535))
}

// The low 3 bits (object tag) of v when all three are known, else -1.
func xctLow3(v any) int64 {
	if (((xctKz(v) | xctKo(v)) & 7) == 7) {
		return (xctKo(v) & 7)
	} else {
		return -1
	}
}

// True when v is statically a tagged fixnum (low 3 bits known zero), so type dispatch on it is public.
func xctFixnumP(v any) bool {
	return (xctLow3(v) == 0)
}

// Number of consecutive known low bits of v (0..16).
func xctTknown(v any, i int64) int64 {
	if (i >= 16) {
		return 16
	} else if ((alShr((xctKz(v) | xctKo(v)), i) & 1) == 0) {
		return i
	} else {
		return xctTknown(v, alWrap((i + 1)))
	}
}

// Mask with the low n bits set (0 <= n <= 16).
func xctLomask(n int64) int64 {
	return alWrap((alWrap(alShl(1, n)) - 1))
}

// Union of two region sets where nil means not a pointer.
func xctRsUnion(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else {
		return xavMapUnion(a, b)
	}
}

// Add the unattributed region to a region set.
func xctRsAddUnk(rs any) any {
	return alPut(func() any { if (rs == nil) { return map[any]any{} }; return rs }(), "unk", true)
}

// Region set of v once its bytes round-trip through memory or a partial rewrite: its own regions, plus the
// unattributed region for a stack address (the frame offset is lost).
func xctMemRs(v any) any {
	if (xctSo(v) == nil) {
		return xctRs(v)
	} else {
		return xctRsAddUnk(xctRs(v))
	}
}

// Region set rs of the words a memory access at byte offset off overlaps, as the accessed bytes carry it: an
// unaligned access mixes the bytes of a pointer with its neighbour's, so any pointer there becomes unattributed.
func xctSpanRs(rs any, off int64) any {
	if ((rs == nil) || ((off & 7) == 0)) {
		return rs
	} else {
		return xctRsAddUnk(rs)
	}
}

// Join of two region sets at a control-flow merge: a pointer joined with a non-pointer becomes unattributed.
func xctRsJoin(a any, b any) any {
	if ((a == nil) && (b == nil)) {
		return nil
	} else if ((a == nil) || (b == nil)) {
		return alPut(xctRsUnion(a, b), "unk", true)
	} else {
		return xavMapUnion(a, b)
	}
}

// Monotonic finite-height upper-bound join for `slot 12` (`uub`): preserves exact `u` when both sides agree or one
// side is a known constant `< u`, otherwise jumps up through a 9-level power-of-two ladder to guarantee O(1) fixpoint.
// local
func xctUubLadder(u int64) any {
	if (u <= 16) {
		return 16
	} else if (u <= 32) {
		return 32
	} else if (u <= 64) {
		return 64
	} else if (u <= 128) {
		return 128
	} else if (u <= 256) {
		return 256
	} else if (u <= 512) {
		return 512
	} else if (u <= 1024) {
		return 1024
	} else if (u <= 4096) {
		return 4096
	} else {
		return nil
	}
}

// Join two optional exclusive unsigned upper bounds (`a`/`b` abstract values, `ua`/`ub` effective `xct-uub-of`).
// Keeps slot 12 nil when neither side carries an explicit bound (known bits already capture `0|k`), adopts an explicit
// bound `sb`/`sa` verbatim when it covers the other side's known-bit bound, and ladders distinct explicit bounds.
// local
func xctUubJoin(a any, b any, ua any, ub any) any {
	sa := xctUub(a)
	sb := xctUub(b)
	if ((!numberp(ua)) || (!numberp(ub))) {
		return nil
	} else if ((sa == nil) && (sb == nil)) {
		return nil
	} else if (numberp(sa) && ((sb == nil) || (sb <= sa)) && (ub <= sa)) {
		return sa
	} else if ((sa == nil) && numberp(sb) && (ua <= sb)) {
		return sb
	} else if (numberp(sa) && numberp(sb) && (sa == sb)) {
		return sa
	} else if (ua == ub) {
		return ua
	} else if (alTruthy(xctKnownP(a)) && (xctKo(a) < ub)) {
		return ub
	} else if (alTruthy(xctKnownP(b)) && (xctKo(b) < ua)) {
		return ua
	} else {
		return xctUubLadder(func() any { if (ua > ub) { return ua }; return ub }())
	}
}

// Least upper bound of two abstract values (nil is bottom = not yet reached).
// Joining a heap pointer with the exact tagged nil sentinel (word 7, modeled as "const" at Level A) keeps
// its region set plus "const" rather than widening to "unk".
func xctJoin(a any, b any) any {
	if (a == nil) {
		return b
	} else if (b == nil) {
		return a
	} else if alTruthy(xctSameP(a, b)) {
		return a
	} else {
		soA := xctSo(a)
		soB := xctSo(b)
		soEq := ((!(soA == nil)) && (!(soB == nil)) && (soA == soB))
		ra := func() any { if (alTruthy(xctExactNilP(a)) && (!(xctRs(b) == nil))) { return alPut(map[any]any{}, "const", true) }; return xctRs(a) }()
		rb := func() any { if (alTruthy(xctExactNilP(b)) && (!(xctRs(a) == nil))) { return alPut(map[any]any{}, "const", true) }; return xctRs(b) }()
		rs := xctRsJoin(ra, rb)
		rs2 := func() any { if ((!alTruthy(soEq)) && ((!(soA == nil)) || (!(soB == nil)))) { return xctRsAddUnk(rs) }; return rs }()
		r := xctMk(
			alOr(xctS(a), func() any { return xctS(b) }),
			(xctKz(a) & xctKz(b)),
			(xctKo(a) & xctKo(b)),
			alAnd(xctHz(a), func() any { return xctHz(b) }),
			alAnd(xctFx(a), func() any { return xctFx(b) }),
			rs2,
			func() any { if alTruthy(soEq) { return soA }; return nil }(),
		)
		la := xctLbOf(a)
		lb := xctLbOf(b)
		ua := xctUubOf(a)
		ub := xctUubOf(b)
		return alPut(alPut(alPut(xctWithLn(
			xctWithPo(
				func() any { if (alTruthy(xctNn(a)) && alTruthy(xctNn(b))) { return xctWithNn(r) }; return r }(),
				xctPoJoin(xctPo(a), xctPo(b)),
			),
			xctLnJoin(xctLn(a), xctLn(b)),
		), 10, alAnd(xctSm(a), func() any { return xctSm(b) })), 11, func() any { if (numberp(la) && numberp(lb) && (numberp(xctLb(a)) || numberp(xctLb(b)) || (!(la == lb)))) { return func() any { if (la < lb) { return la }; return lb }() }; return nil }()), 12, xctUubJoin(a, b, ua, ub))
	}
}

// Lower bound of an object position (nil when unknown).
func xctPoLb(p any) any {
	if (p == nil) {
		return nil
	} else if pairp(p) {
		return alHead(p)
	} else {
		return p
	}
}

// Upper bound of an object position (exact integer or `(lo . hi)` finite interval; nil when unbounded/unknown).
func xctPoUb(p any) any {
	if numberp(p) {
		return p
	} else if (pairp(p) && numberp(alTail(p))) {
		return alTail(p)
	} else {
		return nil
	}
}

// Join of two object positions: equal exact or interval positions stay unchanged, otherwise the smaller lower bound.
func xctPoJoin(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(a, b) {
		return a
	} else {
		return []any{func() any { if (xctPoLb(a) < xctPoLb(b)) { return xctPoLb(a) }; return xctPoLb(b) }()}
	}
}

// Add two fixnums, returning nil if either operand or the sum leaves [-2^58, 2^58] so object positions stay below 2^63.
func xctPoSum(a int64, b int64) any {
	lim := 288230376151711744
	if ((a < alWrap((0 - lim))) || (a > lim) || (b < alWrap((0 - lim))) || (b > lim)) {
		return nil
	} else {
		s := alWrap((a + b))
		if ((s < alWrap((0 - lim))) || (s > lim)) {
			return nil
		} else {
			return s
		}
	}
}

// Shift an object position by a constant (preserving exact integers and `(lo . hi)` intervals).
func xctPoAdd(p any, k int64) any {
	if (p == nil) {
		return nil
	} else {
		s := xctPoSum(xctPoLb(p), k)
		u := xctPoUb(p)
		if (s == nil) {
			return nil
		} else if (!pairp(p)) {
			return s
		} else if numberp(u) {
			su := xctPoSum(u, k)
			if (su == nil) {
				return []any{s}
			} else {
				return alCons(s, su)
			}
		} else {
			return []any{s}
		}
	}
}

// Position of a + b (or a - b): pointer plus a known constant shifts it; a pointer with a known upper bound plus a
// bounded non-negative scalar keeps an exact `(lo . hi)` interval; an exact pointer plus an unbounded nn scalar
// keeps a lower bound `(lo)` (chaining a second unbounded nn offset fails closed against 2^64 wrap).
func xctPoAddsub(a any, b any, subP bool) any {
	pa := xctPo(a)
	pb := xctPo(b)
	if ((!(pa == nil)) && (pb == nil) && alTruthy(xctKnownP(b))) {
		return xctPoAdd(
			pa,
			func() any { if alTruthy(subP) { return alWrap((0 - xctKo(b))) }; return xctKo(b) }(),
		)
	} else if ((!(pa == nil)) && (pb == nil) && (!alTruthy(subP)) && alTruthy(xctNn(b)) && (xctRs(b) == nil)) {
		ua := xctPoUb(pa)
		mb := xctMaxOf(b)
		lbb := xctLbOf(b)
		if (numberp(ua) && numberp(mb) && (mb <= 67108864)) {
			lo0 := func() any { if (numberp(lbb) && (lbb >= 0)) { return xctPoSum(xctPoLb(pa), lbb) }; return xctPoLb(pa) }()
			lo := func() any { if (lo0 == nil) { return xctPoLb(pa) }; return lo0 }()
			hi := xctPoSum(ua, mb)
			if (hi == nil) {
				return []any{lo}
			} else {
				return alCons(lo, hi)
			}
		} else if numberp(pa) {
			return []any{pa}
		} else {
			return nil
		}
	} else if ((!alTruthy(subP)) && (!(pb == nil)) && (pa == nil) && alTruthy(xctKnownP(a))) {
		return xctPoAdd(pb, xctKo(a))
	} else if ((!alTruthy(subP)) && (!(pb == nil)) && (pa == nil) && alTruthy(xctNn(a)) && (xctRs(a) == nil)) {
		ub := xctPoUb(pb)
		ma := xctMaxOf(a)
		lba := xctLbOf(a)
		if (numberp(ub) && numberp(ma) && (ma <= 67108864)) {
			lo0 := func() any { if (numberp(lba) && (lba >= 0)) { return xctPoSum(xctPoLb(pb), lba) }; return xctPoLb(pb) }()
			lo := func() any { if (lo0 == nil) { return xctPoLb(pb) }; return lo0 }()
			hi := xctPoSum(ub, ma)
			if (hi == nil) {
				return []any{lo}
			} else {
				return alCons(lo, hi)
			}
		} else if numberp(pb) {
			return []any{pb}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Canonical string of a region set.
func xctRsSer(rs any) string {
	if (rs == nil) {
		return "-"
	} else {
		return alStr(mapKeys(rs))
	}
}

// Canonical string of an abstract value, used for change detection and call-context keys.
func xctSer(v any) string {
	if (v == nil) {
		return "_"
	} else {
		return alCat(func() any { if alTruthy(xctS(v)) { return "S" }; return "P" }(), alStr(xctKz(v)), "/", alStr(xctKo(v)), func() any { if alTruthy(xctHz(v)) { return "h" }; return "" }(), func() any { if alTruthy(xctFx(v)) { return "f" }; return "" }(), xctRsSer(xctRs(v)), func() any { if (xctSo(v) == nil) { return "" }; return alCat("@", alStr(xctSo(v))) }(), func() any { if alTruthy(xctNn(v)) { return "n" }; return "" }(), func() any { if (xctPo(v) == nil) { return "" }; return alCat("p", alStr(xctPo(v))) }(), func() any { if (xctLn(v) == nil) { return "" }; return alCat("l", alStr(mapKeys(xctLn(v)))) }(), func() any { if alTruthy(xctSm(v)) { return "q" }; return "" }(), func() any { if (xctLb(v) == nil) { return "" }; return alCat("b", alStr(xctLb(v))) }(), func() any { if (xctUub(v) == nil) { return "" }; return alCat("u", alStr(xctUub(v))) }())
	}
}

// True when two abstract values are identical.
func xctSameP(a any, b any) bool {
	return alEqual(xctSer(a), xctSer(b))
}

// Bitwise and: a bit is known zero when either side is, known one when both are. Masking with a value known to be
// a non-negative fixnum m gives a result in [0, m], and for any non-negative scalar `a` with `0 <= a < u`,
// `(a & b) <= a < u` preserves the exclusive upper bound `u` (and symmetrically for `b`).
func xctAnd(a any, b any) any {
	hz := alOr(xctHz(a), func() any { return xctHz(b) })
	nfx := alOr(
		alAnd(xctNn(a), func() any { return xctFx(a) }),
		func() any {
			return alAnd(xctNn(b), func() any { return xctFx(b) })
		},
	)
	r := xctMk(
		alOr(xctS(a), func() any { return xctS(b) }),
		(xctKz(a) | xctKz(b)),
		(xctKo(a) & xctKo(b)),
		hz,
		alOr(
			hz,
			func() any {
				return alOr(nfx, func() any { return alAnd(xctFx(a), func() any { return xctFx(b) }) })
			},
		),
		xctRsUnion(xctMemRs(a), xctMemRs(b)),
		nil,
	)
	r1 := func() any { if (alTruthy(xctNn(a)) || alTruthy(xctNn(b))) { return xctWithNn(r) }; return r }()
	ua := func() any { if (alTruthy(xctNn(a)) && alTruthy(xctScalarP(a)) && alTruthy(xctScalarP(b))) { return xctUub(a) }; return nil }()
	ub := func() any { if (alTruthy(xctNn(b)) && alTruthy(xctScalarP(a)) && alTruthy(xctScalarP(b))) { return xctUub(b) }; return nil }()
	u := func() any {
		if (numberp(ua) && numberp(ub)) {
			if (ua < ub) {
				return ua
			} else {
				return ub
			}
		} else if numberp(ua) {
			return ua
		} else if numberp(ub) {
			return ub
		} else {
			return nil
		}
	}()
	if (numberp(u) && (!alTruthy(xctKnownP(r1)))) {
		return alPut(r1, 12, u)
	} else {
		return r1
	}
}

// Bitwise or.
func xctOr(a any, b any) any {
	return xctMk(
		alOr(xctS(a), func() any { return xctS(b) }),
		(xctKz(a) & xctKz(b)),
		(xctKo(a) | xctKo(b)),
		alAnd(xctHz(a), func() any { return xctHz(b) }),
		alAnd(xctFx(a), func() any { return xctFx(b) }),
		xctRsUnion(xctMemRs(a), xctMemRs(b)),
		nil,
	)
}

// Bitwise xor.
func xctXor(a any, b any) any {
	kz := ((xctKz(a) & xctKz(b)) | (xctKo(a) & xctKo(b)))
	ko := ((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b)))
	return xctMk(
		alOr(xctS(a), func() any { return xctS(b) }),
		kz,
		ko,
		alAnd(xctHz(a), func() any { return xctHz(b) }),
		alAnd(xctFx(a), func() any { return xctFx(b) }),
		xctRsUnion(xctMemRs(a), xctMemRs(b)),
		nil,
	)
}

// True when v carries no pointer provenance (neither heap/global/TCB region set nor stack offset).
func xctScalarP(v any) bool {
	return ((xctRs(v) == nil) && (xctSo(v) == nil))
}

// Addition or subtraction: low bits stay known up to the first unknown bit of either operand. For pure non-pointer
// 64-bit scalars, adding two [0, 2^16) values stays in [0, 2^17 - 2] (nn and fx, not hz), and adding two non-negative
// fixnums [0, 2^60) stays in [0, 2^61 - 2] < 2^63 (nn only, fx cleared so sums cannot chain toward 2^63).
func xctAddsub(a any, b any, subP bool) any {
	n := func() any { if (xctTknown(a, 0) < xctTknown(b, 0)) { return xctTknown(a, 0) }; return xctTknown(b, 0) }()
	m := xctLomask(n)
	r := (func() any { if alTruthy(subP) { return alWrap((xctKo(a) - xctKo(b))) }; return alWrap((xctKo(a) + xctKo(b))) }() & m)
	so := func() any {
		if ((!(xctSo(a) == nil)) && alTruthy(xctKnownP(b))) {
			if alTruthy(subP) {
				return xcbFxSub(xctSo(a), xctKo(b))
			} else {
				return xcbFxAdd(xctSo(a), xctKo(b))
			}
		} else if ((!alTruthy(subP)) && (!(xctSo(b) == nil)) && alTruthy(xctKnownP(a))) {
			return xcbFxAdd(xctSo(b), xctKo(a))
		} else {
			return nil
		}
	}()
	rs := xctRsUnion(xctRs(a), xctRs(b))
	rs2 := func() any { if ((so == nil) && ((!(xctSo(a) == nil)) || (!(xctSo(b) == nil)))) { return xctRsAddUnk(rs) }; return rs }()
	pure := alAnd(
		(rs2 == nil),
		func() any {
			return alAnd(
				(so == nil),
				func() any {
					return alAnd(xctScalarP(a), func() any { return xctScalarP(b) })
				},
			)
		},
	)
	s := alOr(xctS(a), func() any { return xctS(b) })
	kz := ((r ^ m) & m)
	return xctLbSub(
		a,
		b,
		subP,
		xctWithPo(
			func() any {
				if (alTruthy(xctKnownP(a)) && alTruthy(xctKnownP(b))) {
					return xctWithRs(
						xctConst(func() any { if alTruthy(subP) { return (xctKo(a) - xctKo(b)) }; return (xctKo(a) + xctKo(b)) }()),
						rs2,
						so,
					)
				} else if (alTruthy(xctKnownP(b)) && (xctKo(b) == 0) && (!alTruthy(xctS(b))) && alTruthy(xctScalarP(b))) {
					return a
				} else if ((!alTruthy(subP)) &&
					alTruthy(xctKnownP(a)) &&
					(xctKo(a) == 0) &&
					(!alTruthy(xctS(a))) &&
					alTruthy(xctScalarP(a))) {
					return b
				} else if ((!alTruthy(subP)) && alTruthy(pure) && alTruthy(xctHz(a)) && alTruthy(xctHz(b))) {
					return xctWithNn(xctMk(s, kz, r, nil, true, nil, nil))
				} else if ((!alTruthy(subP)) &&
					alTruthy(pure) &&
					alTruthy(xctNn(a)) &&
					alTruthy(xctFx(a)) &&
					alTruthy(xctNn(b)) &&
					alTruthy(xctFx(b))) {
					return xctWithNn(xctMk(s, kz, r, nil, nil, nil, nil))
				} else {
					return xctMk(s, kz, r, nil, nil, rs2, so)
				}
			}(),
			xctPoAddsub(a, b, subP),
		),
	)
}

// Propagate lower bound (`lb`, slot 11) and exclusive unsigned upper bound (`uub`, slot 12) for pure scalar
// `a - k` (when `lb(a) >= k >= 0`) and `a + b` (when both `a` and `b` are non-negative with bounded `xct-max-of`).
func xctLbSub(a any, b any, subP bool, r any) any {
	pure := alAnd(xctScalarP(a), func() any { return xctScalarP(b) })
	la := xctLbOf(a)
	r1 := func() any {
		if (alTruthy(subP) && alTruthy(xctNfxKP(a, b)) && numberp(la) && (la >= xctKo(b))) {
			k := xctKo(b)
			r0 := alPut(xctWithNn(alPut(r, 4, true)), 11, alWrap((la - k)))
			ma := xctMaxOf(a)
			if (numberp(ma) && (ma <= 67108864) && (ma >= k)) {
				return alPut(r0, 12, alWrap((alWrap((ma - k)) + 1)))
			} else {
				return r0
			}
		} else if ((!alTruthy(subP)) &&
			alTruthy(xctNfxKP(a, b)) &&
			numberp(la) &&
			(la >= 0) &&
			(xctKo(b) >= 0) &&
			(!alTruthy(xctKnownP(r)))) {
			return alPut(r, 11, la)
		} else {
			return r
		}
	}()
	if ((!alTruthy(subP)) &&
		alTruthy(pure) &&
		alTruthy(xctNn(a)) &&
		alTruthy(xctNn(b)) &&
		(!alTruthy(xctKnownP(r1)))) {
		ma := xctMaxOf(a)
		mb := xctMaxOf(b)
		if (numberp(ma) && numberp(mb) && (ma <= 67108864) && (mb <= 67108864)) {
			sm := alWrap((ma + mb))
			r2 := alPut(xctWithNn(r1), 4, true)
			r3 := func() any { if (sm < 65536) { return alPut(r2, 3, true) }; return r2 }()
			if ((numberp(xctUub(a)) || numberp(xctUub(b))) && (sm <= 4096)) {
				ea := func() any { if numberp(xctUub(a)) { return xctAlignMax(alWrap((xctUub(a) - 1)), xctKz(a)) }; return ma }()
				eb := func() any { if numberp(xctUub(b)) { return xctAlignMax(alWrap((xctUub(b) - 1)), xctKz(b)) }; return mb }()
				es := alWrap((ea + eb))
				if (es <= 4096) {
					return alPut(r3, 12, alWrap((es + 1)))
				} else {
					return r3
				}
			} else {
				return r3
			}
		} else {
			return r1
		}
	} else {
		return r1
	}
}

// True when a is a non-negative fixnum scalar and b a known constant in [0, 2^16): a + b < 2^61 stays non-negative.
func xctNfxKP(a any, b any) bool {
	return (alTruthy(xctNn(a)) &&
		alTruthy(xctFx(a)) &&
		(xctRs(a) == nil) &&
		(xctSo(a) == nil) &&
		alTruthy(xctKnownP(b)) &&
		(xctRs(b) == nil) &&
		(xctSo(b) == nil))
}

// Multiplication: trailing known-zero bits add up.
func xctMul(a any, b any) any {
	za := xctTz(a, 0)
	zb := xctTz(b, 0)
	z := func() any { if (alWrap((za + zb)) > 16) { return 16 }; return alWrap((za + zb)) }()
	rs := xctRsUnion(xctMemRs(a), xctMemRs(b))
	if (alTruthy(xctKnownP(a)) && alTruthy(xctKnownP(b))) {
		return xctWithRs(xctConst((xctKo(a) * xctKo(b))), rs, nil)
	} else {
		return xctMk(alOr(xctS(a), func() any { return xctS(b) }), xctLomask(z), 0, nil, nil, rs, nil)
	}
}

// Number of consecutive known-zero low bits of v (0..16).
func xctTz(v any, i int64) int64 {
	if (i >= 16) {
		return 16
	} else if ((alShr(xctKz(v), i) & 1) == 0) {
		return i
	} else {
		return xctTz(v, alWrap((i + 1)))
	}
}

// Shift a scalar by constant k, preserving non-negativity when the sign bit is proved zero.
// Keep the 16-bit bound only when the source bits that would leave the low 16 are also known zero.
func xctShlK(a any, k int64) any {
	if (k <= 0) {
		return a
	} else if (alTruthy(xctKnownP(a)) && (k < 32) && (xctRs(a) == nil) && (xctSo(a) == nil)) {
		return xctConst(alWrap(alShl(xctKo(a), k)))
	} else if (k >= 16) {
		return xctMk(xctS(a), 65535, 0, nil, nil, xctMemRs(a), nil)
	} else {
		hzNn := alAnd(xctHz(a), func() any { return ((xctRs(a) == nil) && (xctSo(a) == nil)) })
		hz := alAnd(hzNn, func() any { return (alShr(xctKz(a), alWrap((16 - k))) == xctLomask(k)) })
		fxNn := alAnd(
			(k <= 3),
			func() any {
				return alAnd(
					xctNn(a),
					func() any {
						return alAnd(xctFx(a), func() any { return ((xctRs(a) == nil) && (xctSo(a) == nil)) })
					},
				)
			},
		)
		r := xctMk(
			xctS(a),
			((alWrap(alShl(xctKz(a), k)) | xctLomask(k)) & 65535),
			(alWrap(alShl(xctKo(a), k)) & 65535),
			hz,
			alOr(hzNn, func() any { return alAnd(fxNn, func() any { return xctSm(a) }) }),
			xctMemRs(a),
			nil,
		)
		ua := func() any { if (alTruthy(xctNn(a)) && (xctRs(a) == nil) && (xctSo(a) == nil)) { return func() any { if numberp(xctUub(a)) { return xctUub(a) }; return xctUubOf(a) }() }; return nil }()
		nu := func() any { if (numberp(ua) && (ua > 0) && (ua <= 67108864) && (alWrap(alShl(ua, k)) <= 67108864)) { return alWrap(alShl(ua, k)) }; return nil }()
		r1 := func() any { if (alTruthy(hzNn) || alTruthy(fxNn) || numberp(nu)) { return xctWithNn(r) }; return r }()
		if numberp(nu) {
			return alPut(r1, 12, nu)
		} else {
			return r1
		}
	}
}

// Arithmetic (arith-p) or logical right shift by the constant k; either shift keeps a non-negative value
// non-negative (the sign bit shifted in by sar is 0) and tightens any proven `uub`.
func xctShrK(a any, k int64, arithP bool) any {
	fx := alOr(
		alAnd(arithP, func() any { return (k >= 3) }),
		func() any {
			return alOr(
				(k >= 4),
				func() any {
					return alOr(xctHz(a), func() any { return alAnd(arithP, func() any { return xctFx(a) }) })
				},
			)
		},
	)
	rs := xctMemRs(a)
	ua := func() any { if (alTruthy(xctNn(a)) && (xctRs(a) == nil) && (xctSo(a) == nil)) { return xctUubOf(a) }; return nil }()
	nu := func() any { if (numberp(ua) && (ua > 0) && (k < 16)) { return alWrap((alShr(alWrap((ua - 1)), k) + 1)) }; return nil }()
	r := func() any {
		if (k <= 0) {
			return a
		} else if ((k >= 16) && alTruthy(xctHz(a))) {
			return xctWithRs(xctConst(0), rs, nil)
		} else if (k >= 16) {
			return xctMk(xctS(a), 0, 0, nil, fx, rs, nil)
		} else if alTruthy(xctHz(a)) {
			return xctMk(
				xctS(a),
				(alShr(xctKz(a), k) | (65535 ^ alShr(65535, k))),
				alShr(xctKo(a), k),
				true,
				true,
				rs,
				nil,
			)
		} else if (!alTruthy(xctNn(a))) {
			return xctMk(xctS(a), alShr(xctKz(a), k), alShr(xctKo(a), k), nil, fx, rs, nil)
		} else {
			return xctWithNn(xctMk(xctS(a), alShr(xctKz(a), k), alShr(xctKo(a), k), nil, fx, rs, nil))
		}
	}()
	if ((k > 0) && numberp(nu)) {
		return alPut(r, 12, nu)
	} else {
		return r
	}
}

// Bitwise not.
func xctNot(a any) any {
	return xctMk(xctS(a), xctKo(a), xctKz(a), nil, xctFx(a), xctMemRs(a), nil)
}

// A data-dependent scalar result of the given operands with no known bits.
func xctData(avs []any) any {
	rs := xavListFold(
		func(acc any, v any) any {
			return xctRsUnion(acc, xctMemRs(v))
		},
		nil,
		avs,
	)
	return xctMk(
		xavListAnyP(
			func(v any) bool {
				return (!(xctS(v) == nil))
			},
			avs,
		),
		0,
		0,
		nil,
		nil,
		rs,
		nil,
	)
}

// Zero-extension from a width in bits (8, 16 or 32; 1 for booleans).
func xctZext(a any, w int64) any {
	rs := xctMemRs(a)
	if (w <= 1) {
		return xctMk(xctS(a), (xctKz(a) | 65534), (xctKo(a) & 1), true, true, rs, nil)
	} else if (w <= 8) {
		return xctMk(xctS(a), (xctKz(a) | 65280), (xctKo(a) & 255), true, true, rs, nil)
	} else if (w <= 16) {
		return xctMk(xctS(a), xctKz(a), xctKo(a), true, true, rs, nil)
	} else if (w <= 32) {
		return xctWithNn(xctMk(xctS(a), xctKz(a), xctKo(a), nil, true, rs, nil))
	} else {
		return a
	}
}

// Width in bits of an AIR scalar type name (64 when unknown).
func xctTyWidth(ty any) int64 {
	if alEqual(ty, "b1") {
		return 1
	} else if (alEqual(ty, "i8") || alEqual(ty, "u8")) {
		return 8
	} else if (alEqual(ty, "i16") || alEqual(ty, "u16")) {
		return 16
	} else if (alEqual(ty, "i32") || alEqual(ty, "u32") || alEqual(ty, "f32")) {
		return 32
	} else {
		return 64
	}
}

// Decide a comparison: 1 = always true, 0 = always false, -1 = data dependent. same-p means both operands are the
// same dynamic value. Fully known operands are small non-negative integers, so signed and unsigned orders agree.
func xctCmpDecide(op string, a any, b any, sameP bool) int64 {
	eqk := func() any {
		if alTruthy(sameP) {
			return 1
		} else if (alTruthy(xctKnownP(a)) && alTruthy(xctKnownP(b))) {
			if (xctKo(a) == xctKo(b)) {
				return 1
			} else {
				return 0
			}
		} else if (!(((xctKz(a) & xctKo(b)) | (xctKo(a) & xctKz(b))) == 0)) {
			return 0
		} else {
			return -1
		}
	}()
	lt := func() any {
		if alTruthy(sameP) {
			return 0
		} else if (alTruthy(xctKnownP(a)) && alTruthy(xctKnownP(b))) {
			if (xctKo(a) < xctKo(b)) {
				return 1
			} else {
				return 0
			}
		} else {
			return -1
		}
	}()
	if alEqual(op, "eq") {
		return eqk
	} else if alEqual(op, "ne") {
		if (eqk < 0) {
			return -1
		} else {
			return alWrap((1 - eqk))
		}
	} else if (lt < 0) {
		return -1
	} else if (alEqual(op, "lt") || alEqual(op, "ult")) {
		return lt
	} else if (alEqual(op, "ge") || alEqual(op, "uge")) {
		return alWrap((1 - lt))
	} else if (alEqual(op, "le") || alEqual(op, "ule")) {
		if ((lt == 1) || (eqk == 1)) {
			return 1
		} else {
			return 0
		}
	} else if (alEqual(op, "gt") || alEqual(op, "ugt")) {
		if ((lt == 1) || (eqk == 1)) {
			return 0
		} else {
			return 1
		}
	} else {
		return -1
	}
}

// Boolean (b1) result of a comparison with decision d over operands a and b.
func xctBoolAv(d int64, a any, b any) any {
	if (d == 1) {
		return xctConst(1)
	} else if (d == 0) {
		return xctConst(0)
	} else {
		return xctMk(alOr(xctS(a), func() any { return xctS(b) }), 65534, 0, true, true, nil, nil)
	}
}

// Decide a b1 branch condition: 1 / 0 when the low bit is known, -1 otherwise.
func xctB1Decide(c any) int64 {
	if ((xctKo(c) & 1) == 1) {
		return 1
	} else if ((xctKz(c) & 1) == 1) {
		return 0
	} else {
		return -1
	}
}

// Record a violation when the context is in its checking pass (deduplicated, insertion ordered).
func xctViol(c XaiCfgMap, msg string) XaiCfgMap {
	if (!(alTruthy(alGet(c, "check")))) {
		return c
	} else if alHas(alGet(c, "vseen"), msg) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "vseen", alPut(alGet(c, "vseen"), msg, true)), "viol", alCons(msg, alGet(c, "viol"))))
	}
}

// Region record for id: unattributed and unknown regions are fully secret; immutable constants default public,
// and absent mutable globals ("g:*") default public only while no unattributed secret store ("unkst") occurred.
// The thread control block ("tcb") always reads as fully secret: its record joins only stores through TCB pointers,
// while secrets stored at exact offsets live in the "gs" map, and a read through a TCB pointer at an offset a runtime
// helper picks may leave the 128 KiB block (exact TCB loads read "gs" instead, xcb-tc-load-w).
func xctRgGet(c XaiCfgMap, id string) any {
	r := alGet(alGet(c, "store"), id)
	if alEqual(id, "tcb") {
		return []any{true, true, nil, "obj"}
	} else if (!(r == nil)) {
		return r
	} else if alEqual(id, "const") {
		return []any{nil, nil, true, "obj"}
	} else if alEqual(id, "cstr") {
		return []any{nil, nil, true, "str"}
	} else if (alTruthy(xavStrStartsWithP(id, "g:")) &&
		(alTruthy(xctConstCellP(alSub(id, 2, alLen(id)))) || (!(alTruthy(alGet(c, "unkst")))))) {
		return []any{nil, nil, true, "obj"}
	} else {
		return []any{true, true, nil, "obj"}
	}
}

// Weakly join a region record into the store, flagging a store change.
func xctRgPut(c XaiCfgMap, id string, ms any, cs any, cfx any, kind string) XaiCfgMap {
	if alEqual(id, "unk") {
		return c
	} else {
		old := alGet(alGet(c, "store"), id)
		nr := func() any {
			if (old == nil) {
				return []any{ms, cs, cfx, kind}
			} else {
				return []any{
					alOr(ms, func() any { return alAt(old, 0) }),
					alOr(cs, func() any { return alAt(old, 1) }),
					alAnd(cfx, func() any { return alAt(old, 2) }),
					func() any { if alEqual(kind, alAt(old, 3)) { return kind }; return "obj" }(),
				}
			}
		}()
		if ((!(old == nil)) && alEqual(old, nr)) {
			return c
		} else {
			return alNarrow[XaiCfgMap](alPut(alPut(c, "store", alPut(alGet(c, "store"), id, nr)), "sver", alWrap((alMapGetOr(c, "sver", 0) + 1))))
		}
	}
}

// True for region kinds whose header and length words are laid out separately from the content.
func xctMetaKindP(kind any) bool {
	return (alEqual(kind, "str") || alEqual(kind, "i64vec") || alEqual(kind, "sbuf"))
}

// End of the header/length words of a region kind (strbufs also keep their capacity in the header).
func xctMetaEnd(kind string) int64 {
	if alEqual(kind, "sbuf") {
		return 24
	} else {
		return 16
	}
}

// Classify an access at object-relative offset objrel (an exact offset, (lb) for an indexed access known to lie at
// or above lb, or nil when unknown) into 0 meta, 1 content or 2 both.
func xctCls(kind string, objrel any) int64 {
	if (!alTruthy(xctMetaKindP(kind))) {
		return 2
	} else if (objrel == nil) {
		return 2
	} else if pairp(objrel) {
		if (alHead(objrel) >= xctMetaEnd(kind)) {
			return 1
		} else {
			return 2
		}
	} else if (objrel < 0) {
		return 2
	} else if (objrel < xctMetaEnd(kind)) {
		return 0
	} else {
		return 1
	}
}

// Object-relative offset of [base + disp (+ idx*scale)] from the base's object position: exact, (lb) when adding
// one proven non-negative index to an exact base position (never chaining onto a lower-bounded base), or nil.
func xctObjrel(base any, disp any, idxP bool, idxNn bool) any {
	p := xctPo(base)
	if ((p == nil) || (!alTruthy(xctFixP(disp)))) {
		return nil
	} else if (alTruthy(idxP) && (!alTruthy(idxNn))) {
		return nil
	} else if alTruthy(idxP) {
		if numberp(p) {
			s := xctPoSum(p, disp)
			if (s == nil) {
				return nil
			} else {
				return []any{s}
			}
		} else {
			return nil
		}
	} else {
		return xctPoAdd(p, disp)
	}
}

// Widen an exact object-relative offset of a w-byte access that straddles a header/content boundary (16 for
// strings and i64 vectors, 24 for strbufs) to the lower bound (lb), so it touches both header and content.
func xctOrelW(objrel any, w int64) any {
	if (!numberp(objrel)) {
		return objrel
	} else if (objrel < 0) {
		return nil
	} else if (((objrel < 16) && (alWrap((objrel + w)) > 16)) ||
		((objrel < 24) && (alWrap((objrel + w)) > 24))) {
		return []any{objrel}
	} else {
		return objrel
	}
}

// True when an aligned 8-byte load at [base + objrel] reads a real header/length word of every region in base.
func xctMetaLoadP(c XaiCfgMap, base any, objrel any, w int64) bool {
	return ((w == 8) &&
		numberp(objrel) &&
		(objrel >= 0) &&
		((objrel & 7) == 0) &&
		(!(xctRs(base) == nil)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				k := alAt(xctRgGet(c, id), 3)
				return (alTruthy(xctMetaKindP(k)) && (objrel < xctMetaEnd(k)))
			},
			mapKeys(xctRs(base)),
		)))
}

// Tag an untainted aligned metadata word load as non-negative, and as a fixnum length/capacity word when objrel >= 8.
func xctMetaAv(v any, objrel any) any {
	if alTruthy(xctS(v)) {
		return v
	} else {
		return xctWithNn(func() any { if (numberp(objrel) && (objrel >= 8)) { return alPut(alPut(v, 4, true), 10, true) }; return v }())
	}
}

// Region ids of a base value; a non-pointer base is unattributed.
func xctBaseIds(base any) XaiStrList {
	if (xctRs(base) == nil) {
		return []any{"unk"}
	} else {
		return mapKeys(xctRs(base))
	}
}

// Read through base: returns (values s fx). Unattributed regions read as secret. A region-wide read of an inline
// bump object ("hp@...") also reads the shared "hp" region, which absorbs stores made through the heap pointer.
func xctRgReadLoop(c XaiCfgMap, ids XaiStrList, objrel any, s any, fx any) (any, any) {
	if (ids == nil) {
		return s, fx
	} else {
		r := xctRgGet(c, alHead(ids))
		k := xctCls(alAt(r, 3), objrel)
		ids_2 := func() any { if alTruthy(xavStrStartsWithP(alHead(ids), "hp@")) { return alCons(alHead(ids), alCons("hp", alTail(ids))) }; return ids }()
		if (k == 0) {
			return xctRgReadLoop(c, alTail(ids_2), objrel, alOr(s, func() any { return alAt(r, 0) }), fx)
		} else if (k == 1) {
			return xctRgReadLoop(
				c,
				alTail(ids_2),
				objrel,
				alOr(s, func() any { return alAt(r, 1) }),
				alAnd(fx, func() any { return alAt(r, 2) }),
			)
		} else {
			return xctRgReadLoop(
				c,
				alTail(ids_2),
				objrel,
				alOr(s, func() any { return alOr(alAt(r, 0), func() any { return alAt(r, 1) }) }),
				alAnd(fx, func() any { return alAt(r, 2) }),
			)
		}
	}
}

// Read the length word (object offset 8) through regions ids: (values s fx), exact from the field slots when every
// region tracks it (an inline-allocated string or vector keeps its public length there), else the region-wide bits.
func xctRgReadMeta(c XaiCfgMap, ids XaiStrList) any {
	return xctRgReadWord(c, ids, 8, 8)
}

// Read the header word (object offset 0) through regions ids: (values s fx).
func xctRgReadHdr(c XaiCfgMap, ids XaiStrList) any {
	return xctRgReadWord(c, ids, 0, 8)
}

// True when any metadata word (header at 0, length at 8, and for sbufs capacity at 16) of regions ids is secret.
func xctRgMetaSecP(c XaiCfgMap, ids XaiStrList, sbufP bool) bool {
	hs, _ := xctRgReadHdr(c, ids)
	ms, _ := xctRgReadMeta(c, ids)
	if (alTruthy(hs) || alTruthy(ms)) {
		return true
	} else if alTruthy(sbufP) {
		cs, _ := xctRgReadWord(c, ids, 16, 8)
		return cs
	} else {
		return nil
	}
}

// Taint and range flag of a w-byte read at objrel through regions ids: (values s fx), per region from its exact field
// slot when it tracks one there, else from its region-wide bits.
func xctRgReadWord(c XaiCfgMap, ids XaiStrList, objrel any, w int64) (any, any) {
	r := xavListFold(
		func(acc any, id string) any {
			fv := xctFldLoad(c, []any{id}, objrel, w)
			s, fx := func() any { if (fv == nil) { return xctRgReadLoop(c, []any{id}, objrel, nil, true) }; return alValues(xctS(fv), xctFx(fv)) }()
			return alCons(alOr(alHead(acc), func() any { return s }), alAnd(alTail(acc), func() any { return fx }))
		},
		alCons(nil, true),
		ids,
	)
	return alHead(r), alTail(r)
}

// Join a stored value's taint into every region of ids (weak update), splitting metadata from content, and drop the
// field-sensitive slots of each written region (the store is not an exact aligned word write).
func xctRgWriteLoop(c XaiCfgMap, ids XaiStrList, objrel any, s any, fx any) XaiCfgMap {
	return xctRgJoinLoop(
		xavListFold(
			func(acc XaiCfgMap, id string) XaiCfgMap {
				return xctFldKill(acc, id)
			},
			c,
			ids,
		),
		ids,
		objrel,
		s,
		fx,
	)
}

// True when a heap store at object-relative offset objrel is not provably at offset >= 8 (so it may overwrite [obj-8] or [obj+0]).
func xctHdrTouchP(objrel any) bool {
	return (!((numberp(objrel) && (objrel >= 8)) || (pairp(objrel) && (alHead(objrel) >= 8))))
}

// Mark region id as having had a store that may touch bytes < 8 (refcount or header word), flagging a store change.
func xctMarkDhdr(c XaiCfgMap, id string) XaiCfgMap {
	dm := alGet(c, "dhdr")
	if ((!(dm == nil)) && alHas(dm, id)) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "dhdr", alPut(func() any { if (dm == nil) { return map[any]any{} }; return dm }(), id, true)), "sver", alWrap((alMapGetOr(c, "sver", 0) + 1))))
	}
}

// Region-wide weak join of a store into every region of ids (field slots untouched). A store into an inline-bump
// object ("hp@...") also joins into the shared "hp" region, so reads through the heap pointer itself stay sound;
// a store through the heap pointer itself ("hp") may reach any bump object, so it kills and joins into every one.
func xctRgJoinLoop(c XaiCfgMap, ids XaiStrList, objrel any, s any, fx any) XaiCfgMap {
	if (ids == nil) {
		return c
	} else {
		id := alHead(ids)
		r := xctRgGet(c, id)
		k := xctCls(alAt(r, 3), objrel)
		c1 := func() any {
			if alTruthy(xavStrStartsWithP(id, "hp@")) {
				return xctRgPut(c, "hp", s, s, fx, "obj")
			} else if alEqual(id, "hp") {
				return xctHpJoinAll(c, s, fx)
			} else {
				return c
			}
		}()
		c2 := func() any {
			if alEqual(id, "unk") {
				cu0 := xctRgWriteAll(c1, mapKeys(alGet(c1, "store")), s, fx)
				cu := func() any { if alTruthy(alGet(cu0, "unkdhdr")) { return cu0 }; return alPut(alPut(cu0, "unkdhdr", true), "sver", alWrap((alMapGetOr(cu0, "sver", 0) + 1))) }()
				if (alTruthy(s) && (!(alTruthy(alGet(cu, "unkst"))))) {
					return alPut(alPut(cu, "unkst", true), "sver", alWrap((alMapGetOr(cu, "sver", 0) + 1)))
				} else {
					return cu
				}
			} else if (k == 0) {
				return xctRgPut(c1, id, s, nil, true, alAt(r, 3))
			} else if (k == 1) {
				return xctRgPut(c1, id, nil, s, fx, alAt(r, 3))
			} else {
				return xctRgPut(c1, id, s, s, fx, alAt(r, 3))
			}
		}()
		c3 := func() any { if ((!(alEqual(id, "unk"))) && alTruthy(xctHdrTouchP(objrel))) { return xctMarkDhdr(c2, id) }; return c2 }()
		return xctRgJoinLoop(c3, alTail(ids), objrel, s, fx)
	}
}

// Join a store through the heap pointer into every inline bump object region, dropping their field slots.
func xctHpJoinAll(c XaiCfgMap, s any, fx any) XaiCfgMap {
	return xavListFold(
		func(acc XaiCfgMap, id string) XaiCfgMap {
			if alTruthy(xavStrStartsWithP(id, "hp@")) {
				return xctRgPut(xctFldKill(acc, id), id, s, s, fx, "obj")
			} else {
				return acc
			}
		},
		c,
		mapKeys(alGet(c, "store")),
	)
}

// A store through an unattributed pointer may alias every region: join into all of them and drop all field slots.
func xctRgWriteAll(c XaiCfgMap, ids XaiStrList, s any, fx any) XaiCfgMap {
	if (ids == nil) {
		return c
	} else {
		r := xctRgGet(c, alHead(ids))
		return xctRgWriteAll(
			xctRgPut(xctFldKill(c, alHead(ids)), alHead(ids), s, s, fx, alAt(r, 3)),
			alTail(ids),
			s,
			fx,
		)
	}
}

// True for an exact, non-negative, 8-byte aligned word access (the only shape a field slot tracks).
func xctFldWordP(objrel any, w int64) bool {
	return (numberp(objrel) && (w == 8) && (objrel >= 0) && ((objrel & 7) == 0))
}

// Start tracking the field slots of region id with initial slots m (no-op when already tracked or killed).
func xctFldInit(c XaiCfgMap, id string, m XctAmap) XaiCfgMap {
	if alHas(alGet(c, "fld"), id) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(c, "fld", alPut(alGet(c, "fld"), id, m)))
	}
}

// True when region id has live field slots.
func xctFldLiveP(c XaiCfgMap, id string) bool {
	m := alGet(alGet(c, "fld"), id)
	return ((!(m == nil)) && (!stringp(m)))
}

// Stop tracking region id's slots (its loads fall back to the region-wide bits), flagging a store change.
func xctFldKill(c XaiCfgMap, id string) XaiCfgMap {
	if alTruthy(xctFldLiveP(c, id)) {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "fld", alPut(alGet(c, "fld"), id, "x")), "sver", alWrap((alMapGetOr(c, "sver", 0) + 1))))
	} else {
		return c
	}
}

// Weakly join v into slot off of region id, flagging a store change. A stack pointer (whose frame offset is only
// meaningful in the storing function) is not tracked: the region falls back to its region-wide bits.
func xctFldPut(c XaiCfgMap, id string, off int64, v any) XaiCfgMap {
	if (!(alTruthy(xctFldLiveP(c, id)))) {
		return c
	} else if (!(xctSo(v) == nil)) {
		return xctFldKill(c, id)
	} else {
		m := alGet(alGet(c, "fld"), id)
		old := alGet(m, off)
		nv := xctJoin(old, v)
		if ((!(old == nil)) && alTruthy(xctSameP(old, nv))) {
			return c
		} else {
			return alNarrow[XaiCfgMap](alPut(alPut(c, "fld", alPut(alGet(c, "fld"), id, alPut(m, off, nv))), "sver", alWrap((alMapGetOr(c, "sver", 0) + 1))))
		}
	}
}

// Heap store of v (taint s, range flag fx) through regions ids: an exact aligned word store updates the field slots
// of every tracked region and joins the region-wide bits; any other store (or one through an unattributed pointer)
// drops the slots of every region it may reach.
func xctHeapStore(c XaiCfgMap, ids XaiStrList, objrel any, w int64, v any, s any, fx any) XaiCfgMap {
	if (alTruthy(xctFldWordP(objrel, w)) &&
		(!(alTruthy(xavListAnyP(
			func(id string) bool {
				return alEqual(id, "unk")
			},
			ids,
		))))) {
		return xavListFold(
			func(acc XaiCfgMap, id string) XaiCfgMap {
				return xctFldPut(acc, id, objrel, v)
			},
			xctRgJoinLoop(c, ids, objrel, s, fx),
			ids,
		)
	} else {
		return xctRgWriteLoop(c, ids, objrel, s, fx)
	}
}

// Exact value of an aligned word load at objrel through regions ids: the join of their slots when every region is
// tracked and holds that slot, else nil (the caller uses the region-wide bits).
func xctFldLoad(c XaiCfgMap, ids XaiStrList, objrel any, w int64) any {
	if (alTruthy(xctFldWordP(objrel, w)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				return (alTruthy(xctFldLiveP(c, id)) && alHas(alGet(alGet(c, "fld"), id), objrel))
			},
			ids,
		))) {
		return xavListFold(
			func(acc any, id string) any {
				return xctJoin(acc, alGet(alGet(alGet(c, "fld"), id), objrel))
			},
			nil,
			ids,
		)
	} else {
		return nil
	}
}

// True when a store of v to the exact thread-context byte offset off is a GC-scanned value slot write that carries
// no secret type information: off is one of the four x86-64 multi-value roots gs:[232..264) or an aligned word of the
// extra-argument area [512..8704), and v is statically a tagged fixnum word (low 3 bits known zero; the region set of
// a raw address it may carry travels with it through the "gs" map).
// The root scanner's type dispatch on such a word is public, as for a secret fixnum in a GC frame slot or an
// xct-need-fixnum heap store; every other secret TC store stays a sink, and the slot keeps v's taint for reloads.
func xctTcFixSlotP(off int64, v any) bool {
	return (alTruthy(xctTcValSlotP(off)) && alTruthy(xctFixnumP(v)))
}

// True for the exact GC-scanned value-slot words of xct-tc-fix-slot-p (multi-value roots and extra arguments).
func xctTcValSlotP(off int64) bool {
	return (((off & 7) == 0) && (((off >= 232) && (off < 264)) || ((off >= 512) && (off < 8704))))
}

// True when the w bytes at thread-context offset off lie inside the 128 KiB block (docs/ACR.md): the memory around it
// belongs to other mappings (another thread's block in the ACR pool), which no compiled code reaches through it.
func xctTcInBlockP(off int64, w int64) bool {
	return ((off >= 0) && (alWrap((off + w)) <= 131072))
}

// Initial content of thread-context word off, which the runtime owns: public (it predates the analyzed code, whose
// secret TCB stores are sinks or set "unkst", which xca-tc-region-join adds), but possibly a pointer: a GC heap
// address or a stale value in the plain-data words (xav-tc-clean-p, mv-roots and the extra-argument area included),
// and in every other word also a frame or TCB address (the catch chain, the stack limits, the arena and FFI frames).
// A pointer derived from it is unattributed, so it reads and writes nothing as another region's data, and outside
// the plain-data words it may also reach the TCB (xca-tc-p).
func xctTcInitAv(off int64) any {
	return xctMk(
		nil,
		0,
		0,
		nil,
		nil,
		func() any { if alTruthy(xavTcCleanP(off, 8)) { return xctUnkRs() }; return alPut(xctUnkRs(), "tcb", true) }(),
		nil,
	)
}

// Abstract load of thread-context word off from the "gs" map: (values c av). The map joins every analyzed store,
// wherever it ran, and the word may still hold its initial content (xct-tc-init-av) where none reached it first, so
// the result joins that content too. A value slot no analyzed code has written (and the entry function did not
// receive) reads as a public tagged fixnum so a caller's later store does not join stale unknown bits into it while
// the rounds converge, and records a violation: in the final round the map holds every store of the converged
// analysis, so such a read is a genuinely unwritten slot (fail closed).
func xctTcLoad(c XaiCfgMap, off int64, where string) any {
	v := alGet(alGet(c, "gs"), off)
	if (!(v == nil)) {
		return alValues(c, xctJoin(v, xctTcInitAv(off)))
	} else if alTruthy(xctTcValSlotP(off)) {
		return alValues(xctViol(
			c,
			alCat(where, ": read of thread-context value slot ", alStr(off), " that no analyzed code writes (fail closed)"),
		), xctMk(nil, 7, 0, nil, true, nil, nil))
	} else {
		return alValues(c, xctTcInitAv(off))
	}
}

// Taint and region-set union of the "gs" slots in slots: (values c s rs). Each slot reads through xct-tc-load (an
// unwritten value slot fails closed) and contributes its region set as its bytes carry it (xct-mem-rs).
func xctTcLoadSpanLoop(c XaiCfgMap, slots []any, where string, s any, rs any) (any, any, any) {
	if (slots == nil) {
		return c, s, rs
	} else {
		c1, v := xctTcLoad(c, alHead(slots), where)
		return xctTcLoadSpanLoop(
			c1,
			alTail(slots),
			where,
			alOr(s, func() any { return (!(xctS(v) == nil)) }),
			xctRsUnion(rs, xctMemRs(v)),
		)
	}
}

// Width- and alignment-aware TCB load over every 8-byte aligned slot overlapping [off, off + w): (values c av). It
// joins the taint of every overlapped slot and strips exact bit-level facts (overlapping writes to adjacent aligned
// slots cannot be laundered, and no flow-insensitive "gs" word is ever read verbatim), but keeps their region sets
// (xct-span-rs): a 16-byte or unaligned reload of a public pointer to secret data still reaches it.
func xctTcLoadSpan(c XaiCfgMap, off int64, w int64, where string) (any, any) {
	c1, s, rs := xctTcLoadSpanLoop(c, xcbSpan(off, w), where, nil, nil)
	return c1, xctMk(s, 0, 0, nil, (w <= 4), xctSpanRs(rs, off), nil)
}

// True for a rip-relative / literal-pool value cell of an immutable constant: a quoted literal (xq_*), an
// interned symbol (xsym_*), a BigInt literal (xbig_*) or the runtime's frozen empty-string root (rt_val_empty_str).
// The value it holds points into constant data, which no code writes (the Level B counterpart of a Level A h.const).
func xctConstCellP(lbl any) bool {
	return (stringp(lbl) &&
		(alTruthy(xavStrStartsWithP(lbl, "xq_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xsym_")) ||
			alTruthy(xavStrStartsWithP(lbl, "xbig_")) ||
			alEqual(lbl, "rt_val_empty_str")))
}

// Abstract value loaded from the value cell lbl: the cell's own taint, and for an immutable constant cell a
// pointer into the public "const" region, a tagged string of length 0 for the empty-string root (any other cell
// may hold a pointer anywhere: unattributed).
func xctCellLoadAv(c XaiCfgMap, lbl any) any {
	s, fx := xctRgReadLoop(c, []any{alCat("g:", alStr(lbl))}, nil, nil, true)
	if ((s == nil) && alTruthy(xctConstCellP(lbl))) {
		if alEqual(lbl, "rt_val_empty_str") {
			return xctWithLn(xctPtrAv("cstr", "str"), alPut(map[any]any{}, 0, true))
		} else {
			return xctPtrAv("const", "obj")
		}
	} else {
		return xctMk(s, 0, 0, nil, fx, xctUnkRs(), nil)
	}
}

// True when the value or anything it may point to is secret (fail closed for unattributed pointers).
func xctReachSecretP(c XaiCfgMap, v any) bool {
	if (v == nil) {
		return nil
	} else if alTruthy(xctS(v)) {
		return true
	} else if (xctRs(v) == nil) {
		return nil
	} else {
		return xavListAnyP(
			func(id string) bool {
				r := xctRgGet(c, id)
				return ((!(alAt(r, 0) == nil)) || (!(alAt(r, 1) == nil)))
			},
			mapKeys(xctRs(v)),
		)
	}
}

// Abstract tag value for a pointer to a region kind (string tag 2, i64-vec tag 5), unknown otherwise.
func xctKindTag(kind string) int64 {
	if alEqual(kind, "str") {
		return 2
	} else if (alEqual(kind, "i64vec") || alEqual(kind, "sbuf")) {
		return 5
	} else {
		return -1
	}
}

// Public pointer to region id with the tag implied by kind.
func xctPtrAv(id string, kind string) any {
	tg := xctKindTag(kind)
	if (tg < 0) {
		return xctWithPo(
			xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil),
			func() any { if alEqual(kind, "obj") { return nil }; return 0 }(),
		)
	} else {
		return xctWithPo(xctMk(nil, (tg ^ 7), tg, nil, nil, alPut(map[any]any{}, id, true), nil), tg)
	}
}

// The pinned heap pointer (x86-64 r12, AArch64 x27): a public pointer into the "hp" region, which holds every object
// allocated inline by bumping it (its content taint is the join of all their stores; object positions are unknown).
// Object position 0 marks it fresh: no live copy of its current value exists (see xct-hp-fresh-p).
func xctHpAv() any {
	return xctPtrAv("hp", "obj")
}

// The pinned heap pointer at a function entry: fresh (no copy of its value is live yet).
func xctHpEntryAv() any {
	return xctWithPo(xctHpAv(), 0)
}

// Register the "hp" region as initially public (an unknown region would read as fully secret).
func xctHpInit(c XaiCfgMap) XaiCfgMap {
	return xctRgPut(c, "hp", nil, nil, true, "obj")
}

// True when v is exactly the public pinned heap pointer (region set {"hp"}).
func xctHpRegP(v any) bool {
	return ((!alTruthy(xctS(v))) &&
		(!(xctRs(v) == nil)) &&
		alHas(xctRs(v), "hp") &&
		(alLen(mapKeys(xctRs(v))) == 1))
}

// True when v is the fresh pinned heap pointer: a copy of it starts a new object that no other pointer reaches.
func xctHpFreshP(v any) bool {
	return (alTruthy(xctHpRegP(v)) && alEqual(xctPo(v), 0))
}

// Copy of the pinned heap pointer at instruction idx (the start of an inline bump allocation): (values c av), a public
// pointer at object position 0 into the fresh field-tracked region "hp@<fn>@<idx>", whose stores also join into
// "hp". The object is reached only through this copy until it is tagged, as compiled bump sequences guarantee; callers
// take it only from a fresh heap pointer (xcb-hp-copy), so two copies of one value never become two objects.
func xctHpCopy(c XaiCfgMap, idx int64) (any, any) {
	site := alCat("hp@", alGet(c, "fn"), "@", alStr(idx))
	return xctFldInit(xctRgPut(c, site, nil, nil, true, "obj"), site, map[any]any{}), xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, site, true), nil), 0)
}

// Public tagged fixnum result with taint s (low 3 bits known zero).
func xctFixnumAv(s any) any {
	return xctMk(s, 7, 0, nil, nil, nil, nil)
}

// Explicit M4b x86-64 JIT compatibility trap aliases (`rt_err_i64_r0..15` -> `rt_err_not_num`,
// `src/xa_comp_mod_m4b.aln:671-678`), audited by exact name with zero prefix wildcards.
// local
func xctRtErrRAliasP(name string) bool {
	return ((alLen(name) >= 13) &&
		(alLen(name) <= 14) &&
		alTruthy(stringEqAt(name, 0, "rt_err_i64_r")) &&
		(alEqual(name, "rt_err_i64_r0") ||
			alEqual(name, "rt_err_i64_r1") ||
			alEqual(name, "rt_err_i64_r2") ||
			alEqual(name, "rt_err_i64_r3") ||
			alEqual(name, "rt_err_i64_r4") ||
			alEqual(name, "rt_err_i64_r5") ||
			alEqual(name, "rt_err_i64_r6") ||
			alEqual(name, "rt_err_i64_r7") ||
			alEqual(name, "rt_err_i64_r8") ||
			alEqual(name, "rt_err_i64_r9") ||
			alEqual(name, "rt_err_i64_r10") ||
			alEqual(name, "rt_err_i64_r11") ||
			alEqual(name, "rt_err_i64_r12") ||
			alEqual(name, "rt_err_i64_r13") ||
			alEqual(name, "rt_err_i64_r14") ||
			alEqual(name, "rt_err_i64_r15")))
}

// Explicit audited `rt_err_*` noreturn trap definitions across core/Wave-1 runtimes (`src/xa_air_rt_{core,w1_data,w1_num_big,w1_sys_gc}.aln`)
// and M4b `rt_err_i64_r0..15` aliases; explicitly excludes returning helper `rt_err_i64_msg` and rejects unknown names.
// local
func xctRtErrAbortP(name string) bool {
	return ((alLen(name) >= 9) &&
		alTruthy(stringEqAt(name, 0, "rt_err_")) &&
		(alEqual(name, "rt_err_pair") ||
			alEqual(name, "rt_err_pair_val") ||
			alEqual(name, "rt_err_not_num") ||
			alEqual(name, "rt_err_not_num_val") ||
			alEqual(name, "rt_err_not_str") ||
			alEqual(name, "rt_err_not_str_val") ||
			alEqual(name, "rt_err_not_vec") ||
			alEqual(name, "rt_err_str_big") ||
			alEqual(name, "rt_err_str_big_val") ||
			alEqual(name, "rt_err_arity") ||
			alEqual(name, "rt_err_arity_clo") ||
			alEqual(name, "rt_err_notfn") ||
			alEqual(name, "rt_err_user") ||
			alEqual(name, "rt_err_type") ||
			alEqual(name, "rt_err_type_val") ||
			alEqual(name, "rt_err_i64raw_ovf") ||
			alEqual(name, "rt_err_i64_val") ||
			alEqual(name, "rt_err_catch_depth") ||
			alEqual(name, "rt_err_expects") ||
			alEqual(name, "rt_err_len_type") ||
			alEqual(name, "rt_err_not_map") ||
			alEqual(name, "rt_err_not_slice") ||
			alEqual(name, "rt_err_depth") ||
			alEqual(name, "rt_err_i32_rng") ||
			alEqual(name, "rt_err_u8_rng") ||
			alEqual(name, "rt_err_vsz") ||
			alEqual(name, "rt_err_not_f64") ||
			alEqual(name, "rt_err_not_i64v") ||
			alEqual(name, "rt_err_not_f64v") ||
			alEqual(name, "rt_err_not_f32v") ||
			alEqual(name, "rt_err_not_i32v") ||
			alEqual(name, "rt_err_not_u8v") ||
			alEqual(name, "rt_err_f32add_len") ||
			alEqual(name, "rt_err_i32add_len") ||
			alEqual(name, "rt_err_nul") ||
			alEqual(name, "rt_err_io") ||
			alEqual(name, "rt_err_f64_int") ||
			alEqual(name, "rt_err_arena_depth") ||
			alTruthy(xctRtErrRAliasP(name))))
}

// Explicit audited noreturn runtime abort traps and aliases across supported runtimes (zero prefix wildcards;
// excludes returning helpers such as `rt_err_i64_msg` and fails closed on unknown or non-trap names).
func xctRtAbortP(name string) bool {
	return ((alLen(name) >= 9) &&
		alTruthy(stringEqAt(name, 0, "rt_")) &&
		(alEqual(name, "rt_prim_oob") ||
			alEqual(name, "rt_prim_oob_val") ||
			alEqual(name, "rt_div_zero") ||
			alEqual(name, "rt_b_error") ||
			alEqual(name, "rt_sb_stack_err") ||
			alEqual(name, "rt_sb_cap_err") ||
			alEqual(name, "rt_sandbox_fuel_err") ||
			alEqual(name, "rt_sandbox_stack_err") ||
			alEqual(name, "rt_sandbox_mem_err") ||
			alEqual(name, "rt_gc_oom") ||
			alEqual(name, "rt_fatal_str") ||
			alEqual(name, "rt_fatal_str_plain") ||
			alEqual(name, "rt_bad_ret") ||
			alEqual(name, "rt_bytes_notstr") ||
			alTruthy(xctRtErrAbortP(name))))
}

// Summary class of a runtime helper, or nil when it has no audited constant-time summary.
func xctRtKind(name string) any {
	if (alEqual(name, "rt_b_len") ||
		alEqual(name, "rt_b_length") ||
		alEqual(name, "rt_b_string_length") ||
		alEqual(name, "rt_b_vec_len") ||
		alEqual(name, "rt_b_i64_vec_len")) {
		return "len"
	} else if (alEqual(name, "rt_b_at") || alEqual(name, "rt_b_i64_vec_ref")) {
		return "at"
	} else if (alEqual(name, "rt_b_bytes_u32_at") ||
		alEqual(name, "rt_b_bytes_u16_at") ||
		alEqual(name, "rt_b_bytes_u56_at") ||
		alEqual(name, "rt_b_bytes_u16be_at") ||
		alEqual(name, "rt_b_bytes_u32be_at") ||
		alEqual(name, "rt_b_char_code_at")) {
		return "bytes"
	} else if (alEqual(name, "rt_b_put") ||
		alEqual(name, "rt_fbip_i64_vec_set") ||
		alEqual(name, "rt_b_i64_vec_set")) {
		return "vset"
	} else if alEqual(name, "rt_b_i64_vec_make") {
		return "vmake"
	} else if alEqual(name, "rt_b_i64_vec_from_list") {
		return "vlist"
	} else if (alEqual(name, "rt_b_i64_vec_ntt") || alEqual(name, "rt_fbip_i64_vec_ntt")) {
		return "vntt"
	} else if (alEqual(name, "rt_b_i64_vec_pqmul") || alEqual(name, "rt_fbip_i64_vec_pqmul")) {
		return "vpqmul"
	} else if (alEqual(name, "rt_b_i64_vec_ecc") || alEqual(name, "rt_fbip_i64_vec_ecc")) {
		return "vecc"
	} else if (alEqual(name, "rt_b_bytes_keccak_f1600") ||
		alEqual(name, "rt_b_bytes_keccak_absorb") ||
		alEqual(name, "rt_b_bytes_keccak_sponge") ||
		alEqual(name, "rt_b_bytes_sha512") ||
		alEqual(name, "rt_b_bytes_sha384") ||
		alEqual(name, "rt_b_bytes_sha1") ||
		alEqual(name, "rt_b_bytes_hmac_sha256_init") ||
		alEqual(name, "rt_b_sha256") ||
		alEqual(name, "rt_b_bytes_sha256_midstate") ||
		alEqual(name, "rt_b_bytes_keccak_f1600_4x") ||
		alEqual(name, "rt_b_bytes_keccak_xof4x")) {
		return "keccak"
	} else if (alEqual(name, "rt_b_hmac_sha256") ||
		alEqual(name, "rt_b_bytes_hmac_sha1") ||
		alEqual(name, "rt_b_bytes_hmac_sha256_mac")) {
		return "hmac"
	} else if alEqual(name, "rt_b_bytes_sha256_from_midstate") {
		return "sha256-mid"
	} else if (alEqual(name, "rt_b_bytes_blake2b") || alEqual(name, "rt_b_bytes_blake2b_param")) {
		return "blake2b"
	} else if (alEqual(name, "rt_b_bytes_aes128_ecb_block") ||
		alEqual(name, "rt_b_bytes_aes256_ecb_block") ||
		alEqual(name, "rt_b_bytes_aes128_ecb_decrypt_block") ||
		alEqual(name, "rt_b_bytes_aes256_ecb_decrypt_block")) {
		return "aead-ecb"
	} else if alEqual(name, "rt_b_bytes_aes128_cbc_mac") {
		return "aead-cbcmac"
	} else if alEqual(name, "rt_b_bytes_aes128_ctr32be") {
		return "aead-ctr"
	} else if (alEqual(name, "rt_b_bytes_aes128_gcm_seal") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_seal") ||
		alEqual(name, "rt_b_bytes_aes128_gcm_seal_iv") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_seal_iv") ||
		alEqual(name, "rt_b_bytes_chacha20_poly1305_seal") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_siv_seal")) {
		return "aead-seal"
	} else if (alEqual(name, "rt_b_bytes_aes128_gcm_open") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_open") ||
		alEqual(name, "rt_b_bytes_aes128_gcm_open_iv") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_open_iv") ||
		alEqual(name, "rt_b_bytes_chacha20_poly1305_open") ||
		alEqual(name, "rt_b_bytes_aes256_gcm_siv_open")) {
		return "aead-open"
	} else if (alEqual(name, "rt_b_secret_slot_aead_seal_into") ||
		alEqual(name, "rt_fbip_secret_slot_aead_seal_into")) {
		return "sslot-seal-into"
	} else if (alEqual(name, "rt_b_secret_slot_aead_open_into") ||
		alEqual(name, "rt_fbip_secret_slot_aead_open_into")) {
		return "sslot-open-into"
	} else if (alEqual(name, "rt_b_secret_slot_quic_1rtt_seal_into") ||
		alEqual(name, "rt_fbip_secret_slot_quic_1rtt_seal_into")) {
		return "sslot-quic-seal"
	} else if (alEqual(name, "rt_b_secret_slot_quic_1rtt_open_into") ||
		alEqual(name, "rt_fbip_secret_slot_quic_1rtt_open_into")) {
		return "sslot-quic-open"
	} else if alEqual(name, "rt_b_secret_slot_tls13_seal") {
		return "sslot-tls13-seal"
	} else if alEqual(name, "rt_b_secret_slot_tls13_open") {
		return "sslot-tls13-open"
	} else if (alEqual(name, "rt_b_i32_vec_argon2_fill_block") ||
		alEqual(name, "rt_fbip_i32_vec_argon2_fill_block")) {
		return "argon2-fill"
	} else if alEqual(name, "rt_b_bytes_modexp_ct") {
		return "modexp"
	} else if alEqual(name, "rt_b_strbuf_new") {
		return "sbnew"
	} else if alEqual(name, "rt_alloc") {
		return "alloc"
	} else if (alEqual(name, "rt_fbip_strbuf_push_u56") ||
		alEqual(name, "rt_fbip_strbuf_push_u32") ||
		alEqual(name, "rt_fbip_strbuf_push_u16") ||
		alEqual(name, "rt_fbip_strbuf_push_byte")) {
		return "sbpush"
	} else if (alEqual(name, "rt_b_strbuf_push_str") || alEqual(name, "rt_fbip_strbuf_push_str")) {
		return "sbpush-str"
	} else if (alEqual(name, "rt_b_strbuf_push_slice") || alEqual(name, "rt_fbip_strbuf_push_slice")) {
		return "sbpush-slice"
	} else if (alEqual(name, "rt_b_strbuf_to_str") || alEqual(name, "rt_fbip_strbuf_to_str")) {
		return "sbstr"
	} else if (alEqual(name, "rt_str_append2") || alEqual(name, "rt_b_substring")) {
		return "strcopy"
	} else if alEqual(name, "rt_b_bytes_patch_u32") {
		return "patch32"
	} else if (alEqual(name, "rt_w1d_vec_writable") ||
		alEqual(name, "rt_w1d_strbuf_writable") ||
		alEqual(name, "rt_w1d_in_nursery") ||
		alEqual(name, "rt_w1d_hash_seed")) {
		return "meta0"
	} else if alEqual(name, "rt_b_fxmulhi") {
		return "mulhi"
	} else if alEqual(name, "rt_val_to_raw_i64") {
		return "unbox"
	} else if alEqual(name, "rt_i64_to_val") {
		return "box"
	} else if alEqual(name, "rt_aead_hw_probe") {
		return "hw-probe"
	} else if (alEqual(name, "rt_aead_aes128_gcm_hw") || alEqual(name, "rt_aead_aes256_gcm_hw")) {
		return "zc-gcm-hw"
	} else if (alEqual(name, "rt_aead_chacha20_avx2") || alEqual(name, "rt_aead_chacha20_avx512")) {
		return "zc-cc-hw"
	} else if alEqual(name, "rt_sha256_blocks_shani") {
		return "zc-shani"
	} else if (alEqual(name, "rt_ffi_zc_sha256") || alEqual(name, "rt_ffi_zc_hmac_sha256")) {
		return "zc-ffi-hash"
	} else if (alEqual(name, "rt_ffi_zc_aes128_gcm_seal") ||
		alEqual(name, "rt_ffi_zc_aes128_gcm_open") ||
		alEqual(name, "rt_ffi_zc_aes256_gcm_seal") ||
		alEqual(name, "rt_ffi_zc_aes256_gcm_open") ||
		alEqual(name, "rt_ffi_zc_chacha20_poly1305_seal") ||
		alEqual(name, "rt_ffi_zc_chacha20_poly1305_open")) {
		return "zc-ffi-aead"
	} else if alTruthy(xctRtAbortP(name)) {
		return "abort"
	} else {
		return nil
	}
}

// Argument n of a helper call (public when absent).
func xctArg(args []any, n int64) any {
	v := nth(n, args)
	if (v == nil) {
		return xctPub()
	} else {
		return v
	}
}

// Require a public argument for a helper, recording a violation otherwise.
func xctNeedPub(c XaiCfgMap, v any, what string, where string) XaiCfgMap {
	if alTruthy(xctS(v)) {
		return xctViol(c, alCat(where, ": secret ", what))
	} else {
		return c
	}
}

// Require that a value stored by a helper has a public type tag (a secret non-fixnum would be boxed or dispatched).
func xctNeedFixnum(c XaiCfgMap, v any, name string, where string) XaiCfgMap {
	if (alTruthy(xctS(v)) && (!alTruthy(xctFixnumP(v)))) {
		return xctViol(
			c,
			alCat(where, ": secret value of unproven type passed to ", name, " (secret-dependent dispatch or boxing)"),
		)
	} else {
		return c
	}
}

// True when every region v may point into has a proven O(1) raw-buffer layout (str, i64vec or sbuf).
func xctBaseMetaP(c XaiCfgMap, v any) bool {
	return ((!(xctRs(v) == nil)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				return xctMetaKindP(alAt(xctRgGet(c, id), 3))
			},
			mapKeys(xctRs(v)),
		)))
}

// True when every region v may point into is proven to be an i64-vec.
func xctBaseI64vecP(c XaiCfgMap, v any) bool {
	return ((!(xctRs(v) == nil)) &&
		alTruthy(xavListAllP(
			func(id string) bool {
				return alEqual(alAt(xctRgGet(c, id), 3), "i64vec")
			},
			mapKeys(xctRs(v)),
		)))
}

// Apply the CT summary of a reading helper class (len, at, bytes) to args. The O(1) len/at summaries apply only
// when every base region is proven str, i64vec or sbuf; otherwise polymorphic helpers may walk a list or dispatch
// on object headers, so any reachable secret fails closed. Runtime readers branch on header/length words (and
// compute negative-index addresses from length), so bytes/at require public header and length metadata, and len
// helpers that dispatch on the header word require a public header word.
func xctRtRead(c XaiCfgMap, kind string, name string, args []any, where string) (any, any) {
	v := xctArg(args, 0)
	i := xctArg(args, 1)
	c1 := xctNeedPub(c, v, alCat("object pointer passed to ", name), where)
	c2 := func() any { if alEqual(kind, "len") { return c1 }; return xctNeedPub(c1, i, alCat("index passed to ", name), where) }()
	ids := xctBaseIds(v)
	if ((alEqual(kind, "len") || alEqual(kind, "at")) && (!(alTruthy(xctBaseMetaP(c2, v))))) {
		if alTruthy(xctReachSecretP(c2, v)) {
			return xctViol(
				c2,
				alCat(where, ": ", name, " on unproven container kind reaching secret data (may walk a list or dispatch on secret header, fail closed)"),
			), xctTop()
		} else {
			return c2, func() any { if alEqual(kind, "len") { return xctWithNn(xctMk(nil, 7, 0, nil, nil, nil, nil)) }; return xctMk(nil, 0, 0, nil, nil, xctUnkRs(), nil) }()
		}
	} else {
		s, fx := func() any { if alEqual(kind, "len") { return xctRgReadMeta(c2, ids) }; return xctRgReadLoop(c2, ids, nil, nil, true) }()
		if alEqual(kind, "len") {
			hdrDisp := ((!(alEqual(name, "rt_b_string_length"))) &&
				(!((alEqual(name, "rt_b_len") || alEqual(name, "rt_b_length")) && (xctLow3(v) == 2))))
			hs, _ := func() any { if alTruthy(hdrDisp) { return xctRgReadHdr(c2, ids) }; return alValues(nil, true) }()
			c3 := func() any {
				if alTruthy(hs) {
					return xctViol(
						c2,
						alCat(where, ": secret container header passed to ", name, " (header-dependent dispatch)"),
					)
				} else {
					return c2
				}
			}()
			return c3, xctWithNn(xctMk(s, 7, 0, nil, nil, nil, nil))
		} else if alEqual(kind, "bytes") {
			c3 := func() any {
				if alTruthy(xctRgMetaSecP(c2, ids, nil)) {
					return xctViol(
						c2,
						alCat(where, ": secret container length or metadata passed to ", name, " (length-dependent bounds check or negative-index address)"),
					)
				} else {
					return c2
				}
			}()
			return c3, xctFixnumAv(s)
		} else {
			c3 := func() any {
				if alTruthy(xctRgMetaSecP(c2, ids, nil)) {
					return xctViol(
						c2,
						alCat(where, ": secret container length or metadata passed to ", name, " (header dispatch, length-dependent bounds check or negative-index address)"),
					)
				} else {
					return c2
				}
			}()
			if (alTruthy(s) && (!alTruthy(fx))) {
				return xctViol(
					c3,
					alCat(where, ": ", name, " on secret content of unproven fixnum range (secret-dependent boxing)"),
				), xctTop()
			} else {
				return c3, func() any { if alTruthy(fx) { return xctFixnumAv(s) }; return xctMk(s, 0, 0, nil, nil, xctUnkRs(), nil) }()
			}
		}
	}
}

// Only the fixnum fast path of `rt_val_to_raw_i64` is modeled (an arithmetic shift by 3 keeping taint and provenance);
// an unproven tag may take the BigInt path, which reads through the pointer and is not modeled: fail closed.
func xctRtUnbox(c XaiCfgMap, v any, name string, where string) (any, any, any) {
	return func() any {
		if alTruthy(xctFixnumP(v)) {
			return c
		} else {
			return xctViol(
				c,
				alCat(where, ": value of unproven type passed to ", name, " (BigInt path not modeled, fail closed)"),
			)
		}
	}(), xctShrK(v, 3, true), true
}

// Only the non-allocating path of `rt_i64_to_val` is modeled (a shift by 3 keeping taint and provenance); a raw value
// outside proven signed 61-bit range may allocate a BigInt and run the GC, which is not modeled: fail closed.
func xctRtBox(c XaiCfgMap, r any, name string, where string) (any, any, any) {
	return func() any {
		if alTruthy(xctFx(r)) {
			return c
		} else {
			return xctViol(
				c,
				alCat(where, ": raw value of unproven fixnum range passed to ", name, " (allocating path not modeled, fail closed)"),
			)
		}
	}(), xctShlK(r, 3), true
}

// Apply the CT summary of a writing or allocating helper class to args; site names a fresh region.
func xctRtWrite(c XaiCfgMap, kind string, name string, args []any, site string, where string) any {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	if alEqual(kind, "vset") {
		c1 := xctNeedPub(
			xctNeedPub(c, a0, alCat("object pointer passed to ", name), where),
			a1,
			alCat("index passed to ", name),
			where,
		)
		ids := xctBaseIds(a0)
		if (alEqual(name, "rt_b_put") && (!(alTruthy(xctBaseI64vecP(c1, a0))))) {
			c2 := func() any {
				if alTruthy(xctStoreTaint(c1, a2)) {
					return xctViol(
						c1,
						alCat(where, ": secret value passed to polymorphic rt_b_put on unproven container kind (may range-trap or dispatch on secret, fail closed)"),
					)
				} else if alTruthy(xctReachSecretP(c1, a0)) {
					return xctViol(
						c1,
						alCat(where, ": polymorphic rt_b_put on unproven container reaching secret data (fail closed)"),
					)
				} else {
					return c1
				}
			}()
			return alValues(xctRgWriteLoop(c2, ids, nil, xctStoreTaint(c2, a2), nil), a0)
		} else {
			c2 := xctNeedFixnum(c1, a2, name, where)
			c3 := func() any { if alTruthy(xctRgMetaSecP(c2, ids, nil)) { return xctViol(c2, alCat(where, ": secret vector length or metadata passed to ", name)) }; return c2 }()
			return alValues(xctRgWriteLoop(c3, ids, 16, xctStoreTaint(c3, a2), xctFixnumP(a2)), a0)
		}
	} else if alEqual(kind, "vntt") {
		return xctRtNtt(c, name, args, site, where)
	} else if alEqual(kind, "vpqmul") {
		return xctRtPqmul(c, name, args, site, where)
	} else if alEqual(kind, "vecc") {
		return xctRtEcc(c, name, args, site, where)
	} else if alEqual(kind, "keccak") {
		return xctRtKeccak(c, name, args, site, where)
	} else if alEqual(kind, "hmac") {
		return xctRtHmac(c, name, args, site, where)
	} else if alEqual(kind, "sha256-mid") {
		return xctRtSha256Mid(c, name, args, site, where)
	} else if alEqual(kind, "blake2b") {
		return xctRtBlake2b(c, name, args, site, where)
	} else if (alEqual(kind, "aead-ecb") ||
		alEqual(kind, "aead-cbcmac") ||
		alEqual(kind, "aead-ctr") ||
		alEqual(kind, "aead-seal") ||
		alEqual(kind, "aead-open")) {
		return xctRtAead(c, kind, name, args, site, where)
	} else if (alEqual(kind, "sslot-seal-into") || alEqual(kind, "sslot-open-into")) {
		return xctRtSslotAeadInto(c, alEqual(kind, "sslot-open-into"), name, args, site, where)
	} else if (alEqual(kind, "sslot-quic-seal") || alEqual(kind, "sslot-quic-open")) {
		return xctRtSslotQuic(c, alEqual(kind, "sslot-quic-open"), name, args, site, where)
	} else if (alEqual(kind, "sslot-tls13-seal") || alEqual(kind, "sslot-tls13-open")) {
		return xctRtSslotTls13(c, alEqual(kind, "sslot-tls13-open"), name, args, site, where)
	} else if alEqual(kind, "argon2-fill") {
		return xctRtArgon2Fill(c, name, args, site, where)
	} else if alEqual(kind, "modexp") {
		return xctRtModexp(c, name, args, site, where)
	} else if alEqual(kind, "strcopy") {
		return xctRtStrcopy(c, name, args, site, where)
	} else if alEqual(kind, "patch32") {
		c1 := xctNeedPub(
			xctNeedPub(c, a0, alCat("string pointer passed to ", name), where),
			a1,
			alCat("offset passed to ", name),
			where,
		)
		c2 := xctNeedFixnum(c1, a2, name, where)
		ids := xctBaseIds(a0)
		ms, _ := xctRgReadMeta(c2, ids)
		cs, _ := xctRgReadLoop(c2, ids, 16, nil, true)
		return alValues(xctRgPut(
			func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret string length passed to ", name)) }; return c2 }(),
			site,
			nil,
			alOr(cs, func() any { return xctS(a2) }),
			nil,
			"str",
		), xctWithLn(xctPtrAv(site, "str"), xctLn(a0)))
	} else if alEqual(kind, "vmake") {
		c1 := xctNeedFixnum(
			xctNeedPub(c, a0, alCat("allocation length passed to ", name), where),
			a1,
			name,
			where,
		)
		return alValues(xctRgPut(c1, site, nil, xctS(a1), xctFixnumP(a1), "i64vec"), xctPtrAv(site, "i64vec"))
	} else if alEqual(kind, "sbnew") {
		return alValues(xctRgPut(
			xctNeedPub(c, a0, alCat("capacity passed to ", name), where),
			site,
			nil,
			nil,
			nil,
			"sbuf",
		), xctPtrAv(site, "sbuf"))
	} else if alEqual(kind, "vlist") {
		c0 := xctNeedPub(c, a0, alCat("list pointer passed to ", name), where)
		c1 := func() any {
			if alTruthy(xctReachSecretP(c0, a0)) {
				return xctViol(
					c0,
					alCat(where, ": secret list content passed to ", name, " (secret-dependent spine walk, allocation length and element tag dispatch)"),
				)
			} else {
				return c0
			}
		}()
		return alValues(xctRgPut(c1, site, nil, nil, nil, "i64vec"), xctPtrAv(site, "i64vec"))
	} else if alEqual(kind, "alloc") {
		return alValues(xctFldInit(
			xctRgPut(
				xctNeedPub(c, a0, alCat("allocation length passed to ", name), where),
				site,
				nil,
				nil,
				nil,
				"obj",
			),
			site,
			map[any]any{},
		), xctWithPo(xctPtrAv(site, "obj"), 0))
	} else if alEqual(kind, "sbpush") {
		c1 := xctNeedFixnum(
			xctNeedPub(c, a0, alCat("buffer pointer passed to ", name), where),
			a1,
			name,
			where,
		)
		ids := xctBaseIds(a0)
		c2 := func() any { if alTruthy(xctRgMetaSecP(c1, ids, true)) { return xctViol(c1, alCat(where, ": secret buffer metadata or length passed to ", name)) }; return c1 }()
		return alValues(xctRgWriteLoop(c2, ids, 24, xctS(a1), nil), a0)
	} else if (alEqual(kind, "sbpush-str") || alEqual(kind, "sbpush-slice")) {
		return xctRtSbpushSpan(c, alEqual(kind, "sbpush-slice"), name, args, site, where)
	} else {
		return xctRtSbstr(c, name, a0, site, where)
	}
}

// CT summary of `strbuf-push-str!` / `strbuf-push-slice!` (`rt_b_` copy, `rt_fbip_` in place): builder pointer,
// source string pointer, builder metadata (header/len/cap), source string metadata (header/len), and slice bounds
// must all be public (they govern capacity checks, range checks and copy widths); byte content copies are
// data-independent (zero rt_d_byte_strs lookup), so source content taint joins into the builder / fresh result.
func xctRtSbpushSpan(c XaiCfgMap, sliceP bool, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	c1 := xctNeedPub(
		xctNeedPub(c, a0, alCat("buffer pointer passed to ", name), where),
		a1,
		alCat("string pointer passed to ", name),
		where,
	)
	c2 := func() any {
		if alTruthy(sliceP) {
			return xctNeedPub(
				xctNeedPub(c1, xctArg(args, 2), alCat("start passed to ", name), where),
				xctArg(args, 3),
				alCat("end passed to ", name),
				where,
			)
		} else {
			return c1
		}
	}()
	ids := xctBaseIds(a0)
	sids := xctBaseIds(a1)
	fb := xavStrStartsWithP(name, "rt_fbip_")
	bc, _ := xctRgReadLoop(c2, ids, 24, nil, true)
	sc, _ := xctRgReadLoop(c2, sids, 16, nil, true)
	c3 := func() any { if alTruthy(xctRgMetaSecP(c2, ids, true)) { return xctViol(c2, alCat(where, ": secret buffer metadata or length passed to ", name)) }; return c2 }()
	c4 := func() any { if alTruthy(xctRgMetaSecP(c3, sids, nil)) { return xctViol(c3, alCat(where, ": secret string length or metadata passed to ", name)) }; return c3 }()
	taint := alOr(bc, func() any { return sc })
	c5 := func() any { if alTruthy(fb) { return xctRgWriteLoop(c4, ids, 24, sc, nil) }; return c4 }()
	c6 := xctRgPut(c5, site, nil, taint, nil, "sbuf")
	sv := xctPtrAv(site, "sbuf")
	return c6, func() any { if alTruthy(fb) { return xctWithRs(sv, xctRsUnion(xctRs(sv), xctMemRs(a0)), nil) }; return sv }()
}

// CT summary of `strbuf-to-str`: the builder pointer and its length must be public (the length fixes the copy), and
// the result string takes the builder's taints. The copying `rt_b_strbuf_to_str` returns a fresh string; the
// consuming `rt_fbip_strbuf_to_str` retags the builder's block in place (its header, length and capacity words and the
// last content word, src/xa_air_rt_w1_data_str.aln) and returns a pointer into it, so it writes the builder's regions
// (dropping their field slots) and its result also points into them. Level B then retires every pointer to the
// consumed block (xcb-rt-consume), whose tail the allocator may hand out again.
func xctRtSbstr(c XaiCfgMap, name string, a0 any, site string, where string) (any, any) {
	c1 := xctNeedPub(c, a0, alCat("buffer pointer passed to ", name), where)
	ids := xctBaseIds(a0)
	fb := alEqual(name, "rt_fbip_strbuf_to_str")
	cs, _ := xctRgReadLoop(c1, ids, 24, nil, true)
	ms := xctRgMetaSecP(c1, ids, true)
	c2 := func() any { if alTruthy(ms) { return xctViol(c1, alCat(where, ": secret buffer length passed to ", name, " (length-dependent copy)")) }; return c1 }()
	c3 := func() any { if alTruthy(fb) { return xctRgWriteLoop(xctRgWriteLoop(c2, ids, 8, ms, true), ids, 24, cs, nil) }; return c2 }()
	sv := xctPtrAv(site, "str")
	return xctRgPut(c3, site, ms, cs, nil, "str"), func() any { if alTruthy(fb) { return xctWithRs(sv, xctRsUnion(xctRs(sv), xctMemRs(a0)), nil) }; return sv }()
}

// CT summary of two-string `cat` (rt_str_append2) and `sub` (rt_b_substring): the string pointers, their lengths and
// the substring bounds must be public (they fix every branch, copy length and allocation); the bytes are copied with
// data-independent control flow into a fresh string, or the result shares an operand (an empty side, a full range)
// or the constant empty string, so it may point into any of those regions. A 1-byte substring is interned through a
// lookup in rt_d_byte_strs indexed by its byte, so a secret source fails unless every possible length rules it out.
func xctRtStrcopy(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	catP := alEqual(name, "rt_str_append2")
	srcs := func() any { if alTruthy(catP) { return []any{xctArg(args, 0), xctArg(args, 1)} }; return []any{xctArg(args, 0)} }()
	c1 := xavListFold(
		func(acc XaiCfgMap, v any) XaiCfgMap {
			return xctNeedPub(acc, v, alCat("string pointer passed to ", name), where)
		},
		c,
		srcs,
	)
	c2 := func() any {
		if alTruthy(catP) {
			return c1
		} else {
			return xctNeedPub(
				xctNeedPub(c1, xctArg(args, 1), alCat("start passed to ", name), where),
				xctArg(args, 2),
				alCat("end passed to ", name),
				where,
			)
		}
	}()
	ids := xavListFold(
		func(acc []any, v any) []any {
			return append(xctBaseIds(v), acc)
		},
		nil,
		srcs,
	)
	ln := func() any { if alTruthy(catP) { return xctLnSums(xctLn(xctArg(args, 0)), xctLn(xctArg(args, 1))) }; return xctSubLens(xctLn(xctArg(args, 0)), xctArg(args, 1), xctArg(args, 2)) }()
	cs, _ := xctRgReadLoop(c2, ids, 16, nil, true)
	ms := xctRgMetaSecP(c2, ids, nil)
	rs := xavListFold(
		func(acc any, v any) any {
			return xctRsUnion(acc, xctMemRs(v))
		},
		alPut(alPut(map[any]any{}, site, true), "cstr", true),
		srcs,
	)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret string length passed to ", name)) }; return c2 }()
	c4 := func() any {
		if (alTruthy(cs) && (!alTruthy(catP)) && ((ln == nil) || (alLen(ln) == 0) || alHas(ln, 1))) {
			return xctViol(
				c3,
				alCat(where, ": secret string passed to ", name, " with a possible 1-byte result", " (interned by a secret-indexed rt_d_byte_strs lookup)"),
			)
		} else {
			return c3
		}
	}()
	return xctRgPut(c4, site, nil, cs, nil, "str"), xctWithLn(xctWithRs(xctPtrAv(site, "str"), rs, nil), ln)
}

// Length set of a two-string concatenation: every pairwise sum, or nil when either side is unknown.
func xctLnSums(a any, b any) any {
	if ((a == nil) || (b == nil)) {
		return nil
	} else {
		return xavListFold(
			func(acc any, x any) any {
				return xctLnJoin(
					acc,
					xavListFold(
						func(m any, y any) any {
							return alPut(m, alWrap((x + y)), true)
						},
						map[any]any{},
						mapKeys(b),
					),
				)
			},
			map[any]any{},
			mapKeys(a),
		)
	}
}

// Length set of (sub s start end) for the length set ln of s and known non-negative fixnum bounds: the runtime clamps
// both bounds to the length, so each result is max(0, min(end, n) - min(start, n)); nil when anything is unknown.
func xctSubLens(ln any, a1 any, a2 any) any {
	if ((ln == nil) ||
		(!alTruthy(xctKnownP(a1))) ||
		(!alTruthy(xctKnownP(a2))) ||
		(!((xctKo(a1) & 7) == 0)) ||
		(!((xctKo(a2) & 7) == 0))) {
		return nil
	} else {
		s := alShr(xctKo(a1), 3)
		e := alShr(xctKo(a2), 3)
		return xavListFold(
			func(m any, n int64) any {
				d := alWrap((func() any { if (e < n) { return e }; return n }() - func() any { if (s < n) { return s }; return n }()))
				return alPut(m, func() any { if (d > 0) { return d }; return 0 }(), true)
			},
			map[any]any{},
			mapKeys(ln),
		)
	}
}

// CT summary of `i64-vec-ntt` (`rt_b_` copy, `rt_fbip_` in place): the vector pointer, mode, offset and count must be
// public (the runtime's loop bounds, indices and twiddles depend on nothing else); every output lane depends on every
// input lane, so the content taint joins into the whole result. Lanes outside the transformed window keep their
// raw input bits, so the result is in fixnum range only when the input was; a secret vector length also fails.
func xctRtNtt(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	c1 := xctNeedPub(
		xctNeedPub(c, a0, alCat("object pointer passed to ", name), where),
		xctArg(args, 1),
		alCat("mode passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(c1, xctArg(args, 2), alCat("offset passed to ", name), where),
		xctArg(args, 3),
		alCat("polynomial count passed to ", name),
		where,
	)
	s, fx := xctRgReadLoop(c2, xctBaseIds(a0), 16, nil, true)
	ms := xctRgMetaSecP(c2, xctBaseIds(a0), nil)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret vector length or metadata passed to ", name)) }; return c2 }()
	if alEqual(name, "rt_fbip_i64_vec_ntt") {
		return xctRgWriteLoop(c3, xctBaseIds(a0), 16, s, fx), a0
	} else {
		return xctRgPut(c3, site, nil, s, fx, "i64vec"), xctPtrAv(site, "i64vec")
	}
}

// CT summary of `i64-vec-pqmul` (`rt_b_` copy, `rt_fbip_` in place): the three vector pointers and the spec (mode,
// term count and polynomial indices) must be public, as must the three vector lengths; the product reads every lane of
// the addressed operand polynomials with data-independent control flow, so the content taint of the destination and
// both operands joins into the result, whose untouched lanes keep the destination's fixnum-range status.
func xctRtPqmul(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	c1 := xctNeedPub(
		xctNeedPub(c, a0, alCat("object pointer passed to ", name), where),
		a1,
		alCat("operand pointer passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(c1, a2, alCat("operand pointer passed to ", name), where),
		xctArg(args, 3),
		alCat("spec passed to ", name),
		where,
	)
	s, fx := xctRgReadLoop(c2, xctBaseIds(a0), 16, nil, true)
	so, _ := xctRgReadLoop(c2, append(xctBaseIds(a1), xctBaseIds(a2)), 16, nil, true)
	ms := xctRgMetaSecP(c2, append(xctBaseIds(a0), append(xctBaseIds(a1), xctBaseIds(a2))), nil)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret vector length or metadata passed to ", name)) }; return c2 }()
	taint := alOr(s, func() any { return so })
	if alEqual(name, "rt_fbip_i64_vec_pqmul") {
		return xctRgWriteLoop(c3, xctBaseIds(a0), 16, taint, fx), a0
	} else {
		return xctRgPut(c3, site, nil, taint, fx, "i64vec"), xctPtrAv(site, "i64vec")
	}
}

// CT summary of `i64-vec-ecc` (`rt_b_` copy, `rt_fbip_` in place): the state pointer and length, the program
// string (pointer, length and content: it fixes every lane and code address) and lo / hi must be public; the field
// VM touches lanes at program-fixed addresses only, so the state content taint carries over. Lanes are provably in
// fixnum range afterwards only when hi carries the statically known sanitize bit (4096 -> tagged bit 32768), which
// makes the runtime mask every lane to 52 bits ([0, 2^52)) before returning.
func xctRtEcc(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a3 := xctArg(args, 3)
	san := alAnd(xctKnownP(a3), func() any { return (!((xctKo(a3) & 32768) == 0)) })
	c1 := xctNeedPub(
		xctNeedPub(c, a0, alCat("object pointer passed to ", name), where),
		a1,
		alCat("program pointer passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(c1, xctArg(args, 2), alCat("range passed to ", name), where),
		a3,
		alCat("range passed to ", name),
		where,
	)
	ms, _ := xctRgReadLoop(c2, append(xctBaseIds(a0), xctBaseIds(a1)), 8, nil, true)
	ps, _ := xctRgReadLoop(c2, xctBaseIds(a1), 16, nil, true)
	s, _ := xctRgReadLoop(c2, xctBaseIds(a0), 16, nil, true)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret vector or program length passed to ", name)) }; return c2 }()
	c4 := func() any { if alTruthy(ps) { return xctViol(c3, alCat(where, ": secret program passed to ", name)) }; return c3 }()
	if ((san == nil) && alEqual(name, "rt_fbip_i64_vec_ecc")) {
		return xctRgWriteLoop(c4, xctBaseIds(a0), 16, s, nil), a0
	} else {
		return xctRgPut(c4, site, nil, s, san, "i64vec"), xctPtrAv(site, "i64vec")
	}
}

// CT summary of the Keccak builtins (`bytes-keccak-f1600`, `-absorb`, `-sponge`, the 4-way `bytes-keccak-f1600-4x`
// and `bytes-keccak-xof4x`) and the SHA-2 builtins
// (`bytes-sha512`, `bytes-sha384`, `sha256`): the string pointer, its length, rate, domain byte and output length must be public
// (they fix every loop bound, block count and allocation); the compression reads every message byte with data-
// independent control flow, so the message content taint joins into the content of the fresh result.
func xctRtKeccak(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	na := func() any {
		if (alEqual(name, "rt_b_bytes_keccak_f1600") ||
			alEqual(name, "rt_b_bytes_sha512") ||
			alEqual(name, "rt_b_sha256") ||
			alEqual(name, "rt_b_bytes_sha384") ||
			alEqual(name, "rt_b_bytes_sha1") ||
			alEqual(name, "rt_b_bytes_hmac_sha256_init") ||
			alEqual(name, "rt_b_bytes_sha256_midstate") ||
			alEqual(name, "rt_b_bytes_keccak_f1600_4x")) {
			return 1
		} else if alEqual(name, "rt_b_bytes_keccak_absorb") {
			return 3
		} else {
			return 4
		}
	}()
	c1 := xctNeedPub(c, a0, alCat("string pointer passed to ", name), where)
	c2 := func() any {
		if (na < 3) {
			return c1
		} else {
			return xctNeedPub(
				xctNeedPub(c1, xctArg(args, 1), alCat("rate passed to ", name), where),
				xctArg(args, 2),
				alCat("domain byte passed to ", name),
				where,
			)
		}
	}()
	c3 := func() any { if (na < 4) { return c2 }; return xctNeedPub(c2, xctArg(args, 3), alCat("output length passed to ", name), where) }()
	ms, _ := xctRgReadMeta(c3, xctBaseIds(a0))
	cs, _ := xctRgReadLoop(c3, xctBaseIds(a0), 16, nil, true)
	return xctRgPut(
		func() any { if alTruthy(ms) { return xctViol(c3, alCat(where, ": secret message length passed to ", name)) }; return c3 }(),
		site,
		nil,
		cs,
		nil,
		"str",
	), xctWithLn(xctPtrAv(site, "str"), xctHashLn(name, xctArg(args, 3)))
}

// CT summary of `hmac-sha256`, `bytes-hmac-sha1` and `bytes-hmac-sha256-mac`: both string pointers and lengths must
// be public (they select the key/state path and fix the block count and padding); the hash compression is
// data-independent, so key/midstate and message content join into the fixed-size digest (32 or 20 bytes).
func xctRtHmac(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	k := xctBaseIds(xctArg(args, 0))
	m := xctBaseIds(xctArg(args, 1))
	c1 := xctNeedPub(
		xctNeedPub(c, xctArg(args, 0), alCat("key pointer passed to ", name), where),
		xctArg(args, 1),
		alCat("message pointer passed to ", name),
		where,
	)
	ks, _ := xctRgReadMeta(c1, k)
	ms, _ := xctRgReadMeta(c1, m)
	kc, _ := xctRgReadLoop(c1, k, 16, nil, true)
	mc, _ := xctRgReadLoop(c1, m, 16, nil, true)
	c2 := func() any { if alTruthy(ks) { return xctViol(c1, alCat(where, ": secret key length passed to ", name)) }; return c1 }()
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret message length passed to ", name)) }; return c2 }()
	dlen := func() any { if alEqual(name, "rt_b_bytes_hmac_sha1") { return 20 }; return 32 }()
	return xctRgPut(c3, site, nil, alOr(kc, func() any { return mc }), nil, "str"), xctWithLn(xctPtrAv(site, "str"), alPut(map[any]any{}, dlen, true))
}

// CT summary of `bytes-sha256-from-midstate`: all three string pointers/lengths, prefix-bytes, and out-len must be
// public (they fix block counts, padding, and allocation); compression is data-independent, so content taints of
// st32, hdr, and msg join into the fresh out-len-byte digest string. Each string's region list is read independently
// so an unknown (nil) region on one operand never collapses into another operand's known public region.
func xctRtSha256Mid(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	a3 := xctArg(args, 3)
	a4 := xctArg(args, 4)
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("midstate pointer passed to ", name), where),
			a1,
			alCat("header pointer passed to ", name),
			where,
		),
		a2,
		alCat("message pointer passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(c1, a3, alCat("prefix length passed to ", name), where),
		a4,
		alCat("output length passed to ", name),
		where,
	)
	i0 := xctBaseIds(a0)
	i1 := xctBaseIds(a1)
	i2 := xctBaseIds(a2)
	ln := func() any {
		if (alTruthy(xctKnownP(a4)) &&
			((xctKo(a4) & 7) == 0) &&
			(alShr(xctKo(a4), 3) >= 1) &&
			(alShr(xctKo(a4), 3) <= 32)) {
			return alPut(map[any]any{}, alShr(xctKo(a4), 3), true)
		} else {
			return nil
		}
	}()
	ms0, _ := xctRgReadMeta(c2, i0)
	ms1, _ := xctRgReadMeta(c2, i1)
	ms2, _ := xctRgReadMeta(c2, i2)
	cs0, _ := xctRgReadLoop(c2, i0, 16, nil, true)
	cs1, _ := xctRgReadLoop(c2, i1, 16, nil, true)
	cs2, _ := xctRgReadLoop(c2, i2, 16, nil, true)
	ms := alOr(ms0, func() any { return alOr(ms1, func() any { return ms2 }) })
	cs := alOr(cs0, func() any { return alOr(cs1, func() any { return cs2 }) })
	return xctRgPut(
		func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret string length passed to ", name)) }; return c2 }(),
		site,
		nil,
		cs,
		nil,
		"str",
	), xctWithLn(xctPtrAv(site, "str"), ln)
}

// CT summary of `bytes-blake2b` and `bytes-blake2b-param`: all string pointers/lengths and `out-len` must be public
// (they fix the block count, padding and allocation); the 12-round compression is data-independent, so content taints
// of data, key (and salt/personal for `-param`) join into the fresh digest string.
func xctRtBlake2b(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	p5 := alEqual(name, "rt_b_bytes_blake2b_param")
	a3 := func() any { if alTruthy(p5) { return xctArg(args, 3) }; return nil }()
	a4 := func() any { if alTruthy(p5) { return xctArg(args, 4) }; return nil }()
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("data pointer passed to ", name), where),
			a1,
			alCat("output length passed to ", name),
			where,
		),
		a2,
		alCat("key pointer passed to ", name),
		where,
	)
	c2 := func() any {
		if (!alTruthy(p5)) {
			return c1
		} else {
			return xctNeedPub(
				xctNeedPub(c1, a3, alCat("salt pointer passed to ", name), where),
				a4,
				alCat("personal pointer passed to ", name),
				where,
			)
		}
	}()
	ids0 := xctBaseIds(a0)
	ids2 := xctBaseIds(a2)
	ids := func() any { if alTruthy(p5) { return append(ids0, append(ids2, append(xctBaseIds(a3), xctBaseIds(a4)))) }; return append(ids0, ids2) }()
	ln := func() any {
		if (alTruthy(xctKnownP(a1)) &&
			((xctKo(a1) & 7) == 0) &&
			(alShr(xctKo(a1), 3) >= 1) &&
			(alShr(xctKo(a1), 3) <= 64)) {
			return alPut(map[any]any{}, alShr(xctKo(a1), 3), true)
		} else {
			return nil
		}
	}()
	ms, _ := xctRgReadMeta(c2, ids)
	cs, _ := xctRgReadLoop(c2, ids, 16, nil, true)
	return xctRgPut(
		func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret string length passed to ", name)) }; return c2 }(),
		site,
		nil,
		cs,
		nil,
		"str",
	), xctWithLn(xctPtrAv(site, "str"), ln)
}

// CT summary of the AEAD and AES-ECB builtins (`bytes-aes128-ecb-block`, `bytes-aes{128,256}-gcm-{seal,open}{,-iv}`,
// `bytes-chacha20-poly1305-{seal,open}`): all input string pointers and lengths must be public (they determine key/IV
// length checks, GHASH/CTR/Poly1305 block counts and allocation sizes); all byte processing is constant-time, so input
// content taints join into the fresh result string. `open` returns `str | nil` (declassified auth verdict, unknown tag
// bits so callers may branch on `(null pt)` while the plaintext bytes remain secret-tainted).
func xctRtAead(c XaiCfgMap, kind string, name string, args []any, site string, where string) (any, any) {
	ecb := alEqual(kind, "aead-ecb")
	cbc := alEqual(kind, "aead-cbcmac")
	ctr := alEqual(kind, "aead-ctr")
	opn := alEqual(kind, "aead-open")
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := func() any { if alTruthy(ecb) { return nil }; return xctArg(args, 2) }()
	a3 := func() any { if (alTruthy(ecb) || alTruthy(cbc) || alTruthy(ctr)) { return nil }; return xctArg(args, 3) }()
	c1 := xctNeedPub(
		xctNeedPub(c, a0, alCat("key pointer passed to ", name), where),
		a1,
		alCat(func() any { if alTruthy(ecb) { return "block" }; return "nonce/iv" }(), " pointer passed to ", name),
		where,
	)
	c2 := func() any {
		if alTruthy(ecb) {
			return c1
		} else if (alTruthy(cbc) || alTruthy(ctr)) {
			return xctNeedPub(c1, a2, alCat("data pointer passed to ", name), where)
		} else {
			return xctNeedPub(
				xctNeedPub(c1, a2, alCat("aad pointer passed to ", name), where),
				a3,
				alCat(func() any { if alTruthy(opn) { return "ciphertext" }; return "plaintext" }(), " pointer passed to ", name),
				where,
			)
		}
	}()
	ids0 := append(xctBaseIds(a0), xctBaseIds(a1))
	ids := func() any {
		if alTruthy(ecb) {
			return ids0
		} else if (alTruthy(cbc) || alTruthy(ctr)) {
			return append(ids0, xctBaseIds(a2))
		} else {
			return append(ids0, append(xctBaseIds(a2), xctBaseIds(a3)))
		}
	}()
	ln := func() any {
		if (alTruthy(ecb) || alTruthy(cbc)) {
			return alPut(map[any]any{}, 16, true)
		} else if alTruthy(ctr) {
			return xctLn(a2)
		} else if ((!alTruthy(opn)) && (!(xctLn(a3) == nil))) {
			return xavListFold(
				func(m any, n int64) any {
					return alPut(m, alWrap((n + 16)), true)
				},
				map[any]any{},
				mapKeys(xctLn(a3)),
			)
		} else {
			return nil
		}
	}()
	ms, _ := xctRgReadMeta(c2, ids)
	cs, _ := xctRgReadLoop(c2, ids, 16, nil, true)
	c3 := xctRgPut(
		func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret string length passed to ", name)) }; return c2 }(),
		site,
		nil,
		cs,
		nil,
		"str",
	)
	ret := func() any { if alTruthy(opn) { return xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, site, true), nil), 2) }; return xctWithLn(xctPtrAv(site, "str"), ln) }()
	return c3, ret
}

// True when v is statically known to be the exact tagged `nil` sentinel (word 7, non-pointer).
func xctExactNilP(v any) bool {
	return (alTruthy(xctKnownP(v)) && (xctKo(v) == 7) && (xctRs(v) == nil))
}

// CT summary of `i32-vec-argon2-fill-block`: vector pointers, offsets, and xor flag must be public; joins input
// content taints (skipping exact `nil` zero-block sentinels) and returns an `i64vec`-kinded result with public length.
func xctRtArgon2Fill(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	a3 := xctArg(args, 3)
	a4 := xctArg(args, 4)
	a5 := xctArg(args, 5)
	a6 := func() any { if (alLen(args) < 7) { return xctTop() }; return xctArg(args, 6) }()
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("dst pointer passed to ", name), where),
			a1,
			alCat("dst offset passed to ", name),
			where,
		),
		a2,
		alCat("prev pointer passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(
				xctNeedPub(c1, a3, alCat("prev offset passed to ", name), where),
				a4,
				alCat("ref pointer passed to ", name),
				where,
			),
			a5,
			alCat("ref offset passed to ", name),
			where,
		),
		a6,
		alCat("xor flag passed to ", name),
		where,
	)
	dids := xctBaseIds(a0)
	pids := func() any { if alTruthy(xctExactNilP(a2)) { return nil }; return xctBaseIds(a2) }()
	rids := func() any { if alTruthy(xctExactNilP(a4)) { return nil }; return xctBaseIds(a4) }()
	ids := append(dids, append(pids, rids))
	fb := xavStrStartsWithP(name, "rt_fbip_")
	s, _ := xctRgReadLoop(c2, ids, 16, nil, true)
	ms := xctRgMetaSecP(c2, ids, nil)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret length or metadata passed to ", name)) }; return c2 }()
	c4 := func() any { if alTruthy(fb) { return xctRgWriteLoop(c3, dids, 16, s, nil) }; return c3 }()
	c5 := xctRgPut(c4, site, nil, s, nil, "i64vec")
	rs := func() any { if alTruthy(fb) { return xctRsUnion(alPut(map[any]any{}, site, true), xctMemRs(a0)) }; return alPut(map[any]any{}, site, true) }()
	return c5, xctWithRs(xctPtrAv(site, "i64vec"), rs, nil)
}

// CT summary of `secret-slot-aead-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): dst/src/nonce/aad pointers,
// alg, handle, lengths and src-len must all be public; secret SecretSlot key + src/aad/nonce content taint dst bytes
// (with `open-into` returning a declassified `u8-vec | nil` verdict while keeping plaintext bytes secret-tainted).
func xctRtSslotAeadInto(c XaiCfgMap, opn bool, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	a3 := xctArg(args, 3)
	a4 := xctArg(args, 4)
	a5 := xctArg(args, 5)
	a6 := func() any { if (alLen(args) < 7) { return xctTop() }; return xctArg(args, 6) }()
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("dst pointer passed to ", name), where),
			a1,
			alCat("alg passed to ", name),
			where,
		),
		a2,
		alCat("secret-slot handle passed to ", name),
		where,
	)
	c2 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(
				xctNeedPub(c1, a3, alCat("nonce pointer passed to ", name), where),
				a4,
				alCat("aad pointer passed to ", name),
				where,
			),
			a5,
			alCat("src pointer passed to ", name),
			where,
		),
		a6,
		alCat("src-len passed to ", name),
		where,
	)
	dids := xctBaseIds(a0)
	ids := append(dids, append(xctBaseIds(a3), append(xctBaseIds(a4), xctBaseIds(a5))))
	fb := xavStrStartsWithP(name, "rt_fbip_")
	ms := xctRgMetaSecP(c2, ids, nil)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret length or metadata passed to ", name)) }; return c2 }()
	c4 := func() any { if alTruthy(fb) { return xctRgWriteLoop(c3, dids, 16, true, nil) }; return c3 }()
	c5 := xctRgPut(c4, site, nil, true, nil, "obj")
	rs := func() any { if alTruthy(fb) { return xctRsUnion(alPut(map[any]any{}, site, true), xctMemRs(a0)) }; return alPut(map[any]any{}, site, true) }()
	ret := func() any { if alTruthy(opn) { return xctWithPo(xctMk(nil, 0, 0, nil, nil, rs, nil), 5) }; return xctWithRs(xctPtrAv(site, "obj"), rs, nil) }()
	return c5, ret
}

// CT summary of `secret-slot-quic-1rtt-{seal,open}-into` (`rt_b_` copy, `rt_fbip_` in place): all buffer pointers,
// suite, handle, packet numbers, offsets, lengths, and container metadata must be public; SecretSlot key + input bytes
// taint output bytes (`open-into` returns a declassified `u8-vec | nil` verdict while keeping plaintext secret-tainted).
func xctRtSslotQuic(c XaiCfgMap, opn bool, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	a3 := xctArg(args, 3)
	a4 := xctArg(args, 4)
	a5 := xctArg(args, 5)
	a6 := func() any { if (alLen(args) < 7) { return xctTop() }; return xctArg(args, 6) }()
	a7 := func() any {
		if alTruthy(opn) {
			return xctPub()
		} else if (alLen(args) < 8) {
			return xctTop()
		} else {
			return xctArg(args, 7)
		}
	}()
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("dst pointer passed to ", name), where),
			a1,
			alCat("suite passed to ", name),
			where,
		),
		a2,
		alCat("secret-slot handle passed to ", name),
		where,
	)
	c2 := func() any {
		if alTruthy(opn) {
			return xctNeedPub(
				xctNeedPub(
					xctNeedPub(
						xctNeedPub(c1, a3, alCat("largest-pn passed to ", name), where),
						a4,
						alCat("pn-off passed to ", name),
						where,
					),
					a5,
					alCat("pkt pointer passed to ", name),
					where,
				),
				a6,
				alCat("pkt-len passed to ", name),
				where,
			)
		} else {
			return xctNeedPub(
				xctNeedPub(
					xctNeedPub(
						xctNeedPub(
							xctNeedPub(c1, a3, alCat("pn passed to ", name), where),
							a4,
							alCat("pn-off passed to ", name),
							where,
						),
						a5,
						alCat("pn-len passed to ", name),
						where,
					),
					a6,
					alCat("pt pointer passed to ", name),
					where,
				),
				a7,
				alCat("pt-len passed to ", name),
				where,
			)
		}
	}()
	dids := xctBaseIds(a0)
	sids := xctBaseIds(func() any { if alTruthy(opn) { return a5 }; return a6 }())
	ids := append(dids, sids)
	fb := xavStrStartsWithP(name, "rt_fbip_")
	ms := xctRgMetaSecP(c2, ids, nil)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret length or metadata passed to ", name)) }; return c2 }()
	c4 := func() any { if alTruthy(fb) { return xctRgWriteLoop(c3, dids, 16, true, nil) }; return c3 }()
	c5 := xctRgPut(c4, site, nil, true, nil, "i64vec")
	rs := func() any { if alTruthy(fb) { return xctRsUnion(alPut(map[any]any{}, site, true), xctMemRs(a0)) }; return alPut(map[any]any{}, site, true) }()
	ret := func() any { if alTruthy(opn) { return xctWithPo(xctMk(nil, 0, 0, nil, nil, rs, nil), 5) }; return xctWithRs(xctPtrAv(site, "i64vec"), rs, nil) }()
	return c5, ret
}

// CT summary of `secret-slot-tls13-{seal,open}`: suite, handle, seq, ict (for seal), and body/rec pointer & length
// must be public; SecretSlot traffic key taints output bytes (`open` returns a declassified `str | nil` verdict).
func xctRtSslotTls13(c XaiCfgMap, opn bool, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	a3 := xctArg(args, 3)
	strA := func() any { if alTruthy(opn) { return a3 }; return xctArg(args, 4) }()
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("suite passed to ", name), where),
			a1,
			alCat("secret-slot handle passed to ", name),
			where,
		),
		a2,
		alCat("seq passed to ", name),
		where,
	)
	c2 := func() any {
		if alTruthy(opn) {
			return xctNeedPub(c1, a3, alCat("record pointer passed to ", name), where)
		} else {
			return xctNeedPub(
				xctNeedPub(c1, a3, alCat("content-type passed to ", name), where),
				strA,
				alCat("body pointer passed to ", name),
				where,
			)
		}
	}()
	sids := xctBaseIds(strA)
	ms, _ := xctRgReadMeta(c2, sids)
	c3 := func() any { if alTruthy(ms) { return xctViol(c2, alCat(where, ": secret length passed to ", name)) }; return c2 }()
	bsite := alCat(site, "_b")
	c4 := func() any {
		if alTruthy(opn) {
			cb := xctRgPut(c3, bsite, true, true, nil, "str")
			cp := xctRgPut(cb, site, nil, true, nil, "obj")
			fm := alPut(alPut(map[any]any{}, 8, xctMk(true, 0, 0, nil, true, nil, nil)), 16, xctWithRs(xctPtrAv(bsite, "str"), alPut(map[any]any{}, bsite, true), nil))
			return xctFldInit(cp, site, fm)
		} else {
			return xctRgPut(c3, site, nil, true, nil, "str")
		}
	}()
	rs := alPut(map[any]any{}, site, true)
	ret := func() any { if alTruthy(opn) { return xctWithPo(xctMk(nil, 0, 0, nil, nil, rs, nil), 1) }; return xctWithRs(xctPtrAv(site, "str"), rs, nil) }()
	return c4, ret
}

// CT summary of `bytes-modexp-ct`: all three string pointers (`base`, `exp`, `mod`) and their lengths must be public
// (lengths fix the limb count, fixed-window iterations, and allocation); Montgomery exponentiation with constant-time
// linear table gather is data-independent, so content taints of base, exp, and mod join into the fresh len(mod)-byte result.
func xctRtModexp(c XaiCfgMap, name string, args []any, site string, where string) (any, any) {
	a0 := xctArg(args, 0)
	a1 := xctArg(args, 1)
	a2 := xctArg(args, 2)
	c1 := xctNeedPub(
		xctNeedPub(
			xctNeedPub(c, a0, alCat("base pointer passed to ", name), where),
			a1,
			alCat("exponent pointer passed to ", name),
			where,
		),
		a2,
		alCat("modulus pointer passed to ", name),
		where,
	)
	ids := append(xctBaseIds(a0), append(xctBaseIds(a1), xctBaseIds(a2)))
	ms, _ := xctRgReadMeta(c1, ids)
	cs, _ := xctRgReadLoop(c1, ids, 16, nil, true)
	return xctRgPut(
		func() any { if alTruthy(ms) { return xctViol(c1, alCat(where, ": secret string length passed to ", name)) }; return c1 }(),
		site,
		nil,
		cs,
		nil,
		"str",
	), xctWithLn(xctPtrAv(site, "str"), xctLn(a2))
}

// Length set of a SHA-1, SHA-2 or sponge digest: 64, 48, 32 or 20 bytes, or the sponge's known positive output length (else nil).
func xctHashLn(name string, a3 any) any {
	if alEqual(name, "rt_b_bytes_sha1") {
		return alPut(map[any]any{}, 20, true)
	} else if alEqual(name, "rt_b_bytes_hmac_sha256_init") {
		return alPut(map[any]any{}, 64, true)
	} else if (alEqual(name, "rt_b_sha256") || alEqual(name, "rt_b_bytes_sha256_midstate")) {
		return alPut(map[any]any{}, 32, true)
	} else if alEqual(name, "rt_b_bytes_sha512") {
		return alPut(map[any]any{}, 64, true)
	} else if alEqual(name, "rt_b_bytes_sha384") {
		return alPut(map[any]any{}, 48, true)
	} else if (alEqual(name, "rt_b_bytes_keccak_sponge") &&
		alTruthy(xctKnownP(a3)) &&
		((xctKo(a3) & 7) == 0) &&
		(xctKo(a3) > 0)) {
		return alPut(map[any]any{}, alShr(xctKo(a3), 3), true)
	} else {
		return nil
	}
}

// Apply a runtime helper call: (values c result handled-p); result nil means the helper never returns.
// Helpers without a summary fail closed when any input (or anything it points to) is secret.
func xctRtApply(c XaiCfgMap, name string, args []any, site string, where string) any {
	kind := xctRtKind(name)
	if (kind == nil) {
		return alValues(c, xctTop(), nil)
	} else if alEqual(kind, "abort") {
		return alValues(c, nil, true)
	} else if (alEqual(kind, "len") || alEqual(kind, "at") || alEqual(kind, "bytes")) {
		c2, r := xctRtRead(c, kind, name, args, where)
		return alValues(c2, r, true)
	} else if alEqual(kind, "meta0") {
		return alValues(xctNeedPub(c, xctArg(args, 0), alCat("pointer passed to ", name), where), xctMk(nil, 65534, 0, true, true, nil, nil), true)
	} else if alEqual(kind, "mulhi") {
		return alValues(xctNeedFixnum(xctNeedFixnum(c, xctArg(args, 0), name, where), xctArg(args, 1), name, where), xctFixnumAv(alOr(xctS(xctArg(args, 0)), func() any { return xctS(xctArg(args, 1)) })), true)
	} else if alEqual(kind, "unbox") {
		return xctRtUnbox(c, xctArg(args, 0), name, where)
	} else if alEqual(kind, "box") {
		return xctRtBox(c, xctArg(args, 0), name, where)
	} else if alEqual(kind, "hw-probe") {
		if (!(alTruthy(alGet(c, "rt-mode")))) {
			return alValues(xctViol(
				c,
				alCat(where, ": privileged HW probe ", name, " forbidden outside --ct-rt (fail closed)"),
			), xctTop(), nil)
		} else {
			return alValues(xctNeedPub(c, xctArg(args, 0), alCat("argument passed to ", name), where), xctPub(), true)
		}
	} else if (alEqual(kind, "zc-gcm-hw") || alEqual(kind, "zc-cc-hw")) {
		if (!(alTruthy(alGet(c, "rt-mode")))) {
			return alValues(xctViol(
				c,
				alCat(where, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)"),
			), xctSec(), nil)
		} else {
			c2, r := xctRtZcAeadHw(c, alEqual(kind, "zc-gcm-hw"), name, args, where)
			return alValues(c2, r, true)
		}
	} else if alEqual(kind, "zc-shani") {
		if (!(alTruthy(alGet(c, "rt-mode")))) {
			return alValues(xctViol(
				c,
				alCat(where, ": privileged HW crypto leaf ", name, " forbidden outside --ct-rt (fail closed)"),
			), xctSec(), nil)
		} else {
			c2, r := xctRtZcShani(c, name, args, where)
			return alValues(c2, r, true)
		}
	} else if (alEqual(kind, "zc-ffi-hash") || alEqual(kind, "zc-ffi-aead")) {
		c2, r := xctRtZcFfi(c, name, args, where)
		return alValues(c2, r, true)
	} else {
		c2, r := xctRtWrite(c, kind, name, args, site, where)
		return alValues(c2, r, true)
	}
}

// Parse "fn:i,j,..." into (values ok-p fn-name index-list kind-overrides err). Each index may carry a kind
// suffix declaring the parameter's type precondition: s = string with secret bytes, v = i64-vec with secret
// elements, n = i64-vec with secret fixnum-range elements, x = secret fixnum, or a struct field list ("[...]" boxed,
// "r[...]" raw i64, see xct-parse-struct); without a suffix the kind comes from the AIR-L parameter facts (unknown =
// secret value and content, fail closed).
func xctParseSpec(spec string) (any, any, any, any, any) {
	k := xctLastColon(spec, alWrap((alLen(spec) - 1)))
	if (k < 1) {
		return nil, nil, nil, nil, alCat("invalid --ct-check spec (expected <fn>:<i,j,...>): ", spec)
	} else {
		r := xctParseIdxList(alSub(spec, alWrap((k + 1)), alLen(spec)), 0, 0, nil, nil, map[any]any{})
		if alEq(r, alSym("bad")) {
			return nil, nil, nil, nil, alCat("invalid secret parameter index list in --ct-check spec: ", spec)
		} else {
			return true, alSub(spec, 0, k), alHead(r), alTail(r), nil
		}
	}
}

// Index of the last ':' in s at or before i, or -1.
func xctLastColon(s string, i int64) int64 {
	if (i < 0) {
		return -1
	} else if (alAt(s, i) == 58) {
		return i
	} else {
		return xctLastColon(s, alWrap((i - 1)))
	}
}

// Kind named by a spec suffix byte, or nil (`p` = borrowed secret raw buffer, `P` = borrowed public raw buffer).
func xctSuffixKind(b int64) any {
	if (b == 115) {
		return "str"
	} else if (b == 118) {
		return "i64vec"
	} else if (b == 110) {
		return "i64fix"
	} else if (b == 120) {
		return "fix"
	} else if (b == 112) {
		return "rawbuf-s"
	} else if (b == 80) {
		return "rawbuf-p"
	} else {
		return nil
	}
}

// Parse a comma-separated list of decimal indices with optional kind suffixes (empty allowed); returns
// (indices . overrides) or 'bad.
func xctParseIdxList(s string, i int64, acc int64, have bool, out []any, ovr XctAmap) any {
	if (i >= alLen(s)) {
		if alTruthy(have) {
			return alCons(reverse(alCons(acc, out)), ovr)
		} else if (out == nil) {
			return alCons(nil, ovr)
		} else {
			return alSym("bad")
		}
	} else if (alAt(s, i) == 44) {
		if alTruthy(have) {
			return xctParseIdxList(s, alWrap((i + 1)), 0, nil, alCons(acc, out), ovr)
		} else {
			return alSym("bad")
		}
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57) && (acc < 100000)) {
		return xctParseIdxList(
			s,
			alWrap((i + 1)),
			alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48)))),
			true,
			out,
			ovr,
		)
	} else if (alTruthy(have) &&
		(!(xctSuffixKind(alAt(s, i)) == nil)) &&
		((alWrap((i + 1)) == alLen(s)) || (alAt(s, alWrap((i + 1))) == 44))) {
		return xctParseIdxList(s, alWrap((i + 1)), acc, have, out, alPut(ovr, acc, xctSuffixKind(alAt(s, i))))
	} else if (alTruthy(have) && alTruthy(xctStructOpenP(s, i))) {
		r := xctParseStruct(s, i)
		if (pairp(r) && ((alTail(r) == alLen(s)) || (alAt(s, alTail(r)) == 44))) {
			return xctParseIdxList(s, alTail(r), acc, have, out, alPut(ovr, acc, alHead(r)))
		} else {
			return alSym("bad")
		}
	} else {
		return alSym("bad")
	}
}

// True when a struct field list opens at i: "[" (boxed struct), "r[" (raw Alien struct), or "c[" (raw C-ABI struct).
func xctStructOpenP(s string, i int64) bool {
	return ((i < alLen(s)) &&
		((alAt(s, i) == 91) ||
			(((alAt(s, i) == 114) || (alAt(s, i) == 99)) &&
				(alWrap((i + 1)) < alLen(s)) &&
				(alAt(s, alWrap((i + 1))) == 91))))
}

// Parse a struct parameter spec at i into ((list mode fields) . next-index) or 'bad, with mode nil (boxed Alien),
// t (raw Alien `r[...]`), or `'c` (raw C-ABI `c[...]`).
func xctParseStruct(s string, i int64) any {
	mode := func() any {
		if (alAt(s, i) == 99) {
			return alSym("c")
		} else if (alAt(s, i) == 114) {
			return true
		} else {
			return nil
		}
	}()
	return xctParseFields(
		s,
		func() any { if (mode == nil) { return alWrap((i + 1)) }; return alWrap((i + 2)) }(),
		mode,
		nil,
	)
}

// Index just past the decimal digit run of s starting at i.
func xctDigitsEnd(s string, i int64) int64 {
	if ((i < alLen(s)) && (alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		return xctDigitsEnd(s, alWrap((i + 1)))
	} else {
		return i
	}
}

// Decimal value of the digits s[i..e).
func xctDigitsVal(s string, i int64, e int64, acc int64) int64 {
	if (i >= e) {
		return acc
	} else {
		return xctDigitsVal(s, alWrap((i + 1)), e, alWrap((alWrap((acc * 10)) + alWrap((alAt(s, i) - 48)))))
	}
}

// Field-list loop of xct-parse-struct (fields accumulated in reverse).
func xctParseFields(s string, i int64, mode any, acc []any) any {
	cP := alEq(mode, alSym("c"))
	rawP := alEq(mode, true)
	if (i >= alLen(s)) {
		return alSym("bad")
	} else if (alAt(s, i) == 93) {
		return alCons([]any{mode, reverse(acc)}, alWrap((i + 1)))
	} else if (alAt(s, i) == 46) {
		return xctParseFields(s, alWrap((i + 1)), mode, acc)
	} else if ((alAt(s, i) >= 48) && (alAt(s, i) <= 57)) {
		e := xctDigitsEnd(s, i)
		if (alWrap((e - i)) > 6) {
			return alSym("bad")
		} else {
			return xctParseFields(s, e, mode, alCons(xctDigitsVal(s, i, e, 0), acc))
		}
	} else if ((!alTruthy(rawP)) && alTruthy(xctStructOpenP(s, i)) && ((!alTruthy(cP)) || (alAt(s, i) == 99))) {
		r := xctParseStruct(s, i)
		if pairp(r) {
			return xctParseFields(s, alTail(r), mode, alCons(alHead(r), acc))
		} else {
			return alSym("bad")
		}
	} else if alTruthy(xavListAnyP(
		func(b int64) bool {
			return (b == alAt(s, i))
		},
		func() any {
			if alTruthy(cP) {
				return []any{112, 120, 98, 66}
			} else if alTruthy(rawP) {
				return []any{112, 120}
			} else {
				return []any{112, 120, 80, 115, 83, 118, 86, 110}
			}
		}(),
	)) {
		return xctParseFields(s, alWrap((i + 1)), mode, alCons(alSub(s, i, alWrap((i + 1))), acc))
	} else {
		return alSym("bad")
	}
}

// True when the function name matches the requested name exactly or after a module "/" prefix.
func xctNameMatchP(fname string, want string) bool {
	return (alEqual(fname, want) || alTruthy(xavStrEndsWithP(fname, alCat("/", want))))
}

// Kind of an AIR parameter form: "raw" for unboxed scalars, "fix", "str", "i64vec", or "val" when unknown.
func xctParamKind(p any) string {
	ty := func() any { if (pairp(p) && pairp(alTail(p))) { return xavAirTypeStr(nth(1, p)) }; return "val" }()
	fs := func() any { if (pairp(p) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) { return nth(2, p) }; return nil }()
	if (!(alEqual(ty, "val"))) {
		return "raw"
	} else if alTruthy(xctFactsHasP(fs, "fix")) {
		return "fix"
	} else if alTruthy(xctFactsKindP(fs, "string")) {
		return "str"
	} else if (alTruthy(xctFactsKindP(fs, "i64-vec")) ||
		alTruthy(xctFactsKindP(fs, "i32-vec")) ||
		alTruthy(xctFactsKindP(fs, "u8-vec"))) {
		return "i64vec"
	} else {
		return "val"
	}
}

// True when an AIR facts list contains the bare fact key.
func xctFactsHasP(fs any, key string) bool {
	return (pairp(fs) &&
		alTruthy(xavListAnyP(
			func(f any) bool {
				return alEqual(xavAirId(f), key)
			},
			fs,
		)))
}

// True when an AIR facts list contains (kind k).
func xctFactsKindP(fs any, k string) bool {
	return (pairp(fs) &&
		alTruthy(xavListAnyP(
			func(f any) bool {
				return (pairp(f) &&
					alEqual(xavAirId(alHead(f)), "kind") &&
					pairp(alTail(f)) &&
					alEqual(xavAirId(nth(1, f)), k))
			},
			fs,
		)))
}

// Maps keyed by registers, stack offsets, parameter indices or instruction indices.
type XctAmap = map[any]any

// Initial abstract argument i of the entry function: (values c av). Secret pointers keep a public address and
// length but secret content; secret scalars and unknown-kind values are fully secret.
func xctEntryArg(c XaiCfgMap, kind any, i int64, secret bool) any {
	return xctEntryAv(c, kind, alCat("arg", alStr(i)), secret)
}

// Initial abstract value of an entry value of the given kind rooted at region id: (values c av). A struct spec
// (list raw-p fields) builds a field-tracked region whose header, length and type-symbol words are public.
func xctEntryAv(c XaiCfgMap, kind any, id string, secret bool) any {
	if pairp(kind) {
		return xctEntryStruct(c, kind, id)
	} else if alEqual(kind, "raw") {
		return alValues(c, func() any { if alTruthy(secret) { return xctSec() }; return xctPub() }())
	} else if alEqual(kind, "fix") {
		return alValues(c, xctMk(secret, 7, 0, nil, nil, nil, nil))
	} else if alEqual(kind, "str") {
		return alValues(xctRgPut(c, id, nil, secret, nil, "str"), xctPtrAv(id, "str"))
	} else if alEqual(kind, "i64vec") {
		return alValues(xctRgPut(c, id, nil, secret, nil, "i64vec"), xctPtrAv(id, "i64vec"))
	} else if alEqual(kind, "i64fix") {
		return alValues(xctRgPut(c, id, nil, secret, true, "i64vec"), xctPtrAv(id, "i64vec"))
	} else if alEqual(kind, "rawbuf-s") {
		return alValues(xctRgPut(c, id, true, true, nil, "obj"), xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil), 0))
	} else if alEqual(kind, "rawbuf-p") {
		return alValues(xctRgPut(c, id, nil, nil, nil, "obj"), xctWithPo(xctMk(nil, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil), 0))
	} else {
		return alValues(xctRgPut(c, id, secret, secret, nil, "obj"), xctMk(secret, 0, 0, nil, nil, alPut(map[any]any{}, id, true), nil))
	}
}

// Entry struct region id for spec (list mode fields): mode `'c` builds a raw C-ABI struct (`xct-entry-c-struct`),
// mode `t` builds a raw Alien struct, and mode `nil` builds a boxed Alien struct.
func xctEntryStruct(c XaiCfgMap, spec any, id string) (any, any) {
	if alEq(nth(0, spec), alSym("c")) {
		return xctEntryCStruct(c, nth(1, spec), id)
	} else {
		rawP := nth(0, spec)
		n := xavListLen(nth(1, spec))
		hdr := func() any { if alTruthy(rawP) { return (alWrap(alShl(alWrap((16 + alWrap((8 * n)))), 8)) | 152) }; return (alWrap(alShl(alWrap((24 + alWrap((8 * n)))), 8)) | 104) }()
		m0 := alPut(alPut(map[any]any{}, 0, xctConst(hdr)), 8, func() any { if alTruthy(rawP) { return xctPtrAv("const", "obj") }; return xctConst(alWrap((n + 1))) }())
		m1 := func() any { if alTruthy(rawP) { return m0 }; return alPut(m0, 16, xctPtrAv("const", "obj")) }()
		c2, m := xctEntryFields(
	c,
	nth(1, spec),
	id,
	rawP,
	func() any { if alTruthy(rawP) { return 16 }; return 24 }(),
	0,
	m1,
)
		return xctFldInit(alPut(xctRgPut(c2, id, nil, true, nil, "obj"), "sspec", true), id, m), xctWithPo(xctMk(nil, 2, 5, nil, nil, alPut(map[any]any{}, id, true), nil), 5)
	}
}

// Build the slots of the struct fields from byte offset off: (values c slots).
func xctEntryFields(c XaiCfgMap, fs []any, id string, rawP bool, off int64, k int64, m XctAmap) (any, any) {
	if (fs == nil) {
		return c, m
	} else {
		c2, v := xctEntryField(c, alHead(fs), alCat(id, ".", alStr(k)), rawP)
		return xctEntryFields(c2, alTail(fs), id, rawP, alWrap((off + 8)), alWrap((k + 1)), alPut(m, off, v))
	}
}

// Abstract value of one struct field spec (raw fields are untagged i64 words in fixnum range, boxed scalars tagged
// fixnums): (values c av).
func xctEntryField(c XaiCfgMap, f any, id string, rawP bool) any {
	if pairp(f) {
		return xctEntryStruct(c, f, id)
	} else if numberp(f) {
		return alValues(c, func() any { if alTruthy(rawP) { return xctConst(f) }; return xctHconstInt(f) }())
	} else if alEqual(f, "p") {
		return alValues(c, func() any { if alTruthy(rawP) { return xctMk(nil, 0, 0, nil, true, nil, nil) }; return xctFixnumAv(nil) }())
	} else if alEqual(f, "x") {
		return alValues(c, func() any { if alTruthy(rawP) { return xctMk(true, 0, 0, nil, true, nil, nil) }; return xctFixnumAv(true) }())
	} else if alEqual(f, "P") {
		return xctEntryAv(c, "val", id, nil)
	} else if alEqual(f, "n") {
		return xctEntryAv(c, "i64fix", id, true)
	} else {
		return xctEntryAv(
			c,
			func() any { if (alEqual(f, "s") || alEqual(f, "S")) { return "str" }; return "i64vec" }(),
			id,
			(alEqual(f, "s") || alEqual(f, "v")),
		)
	}
}

// Build the entry argument list for parameter kinds against the secret index list: (values c avs).
func xctEntryArgsLoop(c XaiCfgMap, kinds XaiStrList, i int64, idxs []any, ovr XctAmap, acc []any) (any, any) {
	if (kinds == nil) {
		return c, reverse(acc)
	} else {
		c2, av := xctEntryArg(
	c,
	alMapGetOr(ovr, i, alHead(kinds)),
	i,
	xavListAnyP(
		func(j any) bool {
			return (j == i)
		},
		idxs,
	),
)
		return xctEntryArgsLoop(c2, alTail(kinds), alWrap((i + 1)), idxs, ovr, alCons(av, acc))
	}
}

// Fresh analysis context map shared by both levels.
func xctNewCtx(declass []any) XaiCfgMap {
	c := map[any]any{}
	c_2 := alPut(c, "store", map[any]any{})
	c_3 := alPut(c_2, "sver", 0)
	c_4 := alPut(c_3, "viol", nil)
	c_5 := alPut(c_4, "vseen", map[any]any{})
	c_6 := alPut(c_5, "check", nil)
	c_7 := alPut(c_6, "memo", map[any]any{})
	c_8 := alPut(c_7, "rdone", map[any]any{})
	c_9 := alPut(c_8, "inprog", map[any]any{})
	c_10 := alPut(c_9, "nctx", map[any]any{})
	c_11 := alPut(c_10, "mchg", nil)
	c_12 := alPut(c_11, "dhdr", map[any]any{})
	c_13 := alPut(c_12, "fld", map[any]any{})
	return alNarrow[XaiCfgMap](alPut(c_13, "declass", xavBuildSetLoop(declass, map[any]any{})))
}

// True when fname is named by a --ct-declassify entry (exact or module-suffix match).
func xctDeclassP(c XaiCfgMap, fname string) bool {
	return xavListAnyP(
		func(d string) bool {
			return xctNameMatchP(fname, d)
		},
		mapKeys(alGet(c, "declass")),
	)
}

// Parse the instruction forms of a block body into (values ok insts term err), the last form being the terminator.
func xctParseBody(forms any, acc []any) any {
	if (forms == nil) {
		return alValues(nil, nil, nil, "block has no terminator")
	} else if (!pairp(forms)) {
		return alValues(nil, nil, nil, "malformed block body")
	} else if (pairp(alHead(forms)) && alEqual(xavAirId(alHead(alHead(forms))), "attrs")) {
		return xctParseBody(alTail(forms), acc)
	} else {
		ok, p, err := xavAirParseInst(alHead(forms))
		if (ok == nil) {
			return alValues(nil, nil, nil, err)
		} else if (alTail(forms) == nil) {
			if alTruthy(xavAirTermOpP(nth(1, p))) {
				return alValues(true, reverse(acc), p, nil)
			} else {
				return alValues(nil, nil, nil, "block does not end in a terminator")
			}
		} else {
			return xctParseBody(alTail(forms), alCons(p, acc))
		}
	}
}

// Parse one (block name (params) body...) form into (vec name param-names insts term) or an error string.
func xctParseBlock(b any) any {
	if (!(pairp(b) && alEqual(xavAirId(alHead(b)), "block") && (xavListLen(b) >= 4))) {
		return "malformed AIR block"
	} else {
		okp, ps, errp := xavAirParseParamsLoop(nth(2, b), nil)
		if (okp == nil) {
			return errp
		} else {
			ok, insts, term, err := xctParseBody(alTail(alTail(alTail(b))), nil)
			if (ok == nil) {
				return alCat("block ", alStr(nth(1, b)), ": ", err)
			} else {
				return []any{xavAirId(nth(1, b)), xctCars(ps, nil), insts, term}
			}
		}
	}
}

// Parse a (func name (params) -> (rets) [attrs] blocks...) form into (vec name params blocks blkmap) or an error.
func xctParseFunc(f any) any {
	bforms := xavListFold(
		func(acc []any, x any) []any {
			if (pairp(x) && alEqual(xavAirId(alHead(x)), "block")) {
				return alCons(x, acc)
			} else {
				return acc
			}
		},
		nil,
		alTail(alTail(alTail(f))),
	)
	return xctParseBlocksLoop(reverse(bforms), nil, map[any]any{}, xavAirId(nth(1, f)), nth(2, f))
}

// Parse block forms in order into a function record.
func xctParseBlocksLoop(bs []any, acc []any, bm XaiCfgMap, name string, params any) any {
	if (bs == nil) {
		if (acc == nil) {
			return alCat(name, ": function has no blocks")
		} else if alTruthy(xctSsaErr(reverse(acc))) {
			return alCat(name, ": ", xctSsaErr(reverse(acc)))
		} else {
			return []any{name, params, reverse(acc), bm}
		}
	} else {
		b := xctParseBlock(alHead(bs))
		if stringp(b) {
			return alCat(name, ": ", b)
		} else {
			return xctParseBlocksLoop(alTail(bs), alCons(b, acc), alPut(bm, alAt(b, 0), b), name, params)
		}
	}
}

// SSA precondition of the persistent identity map: every block parameter and instruction destination is defined
// once, and no name contains "@" or ":" (reserved for synthesized "root@+k" identities and map key prefixes).
// Returns the first error string, or nil.
func xctSsaErr(blocks []any) any {
	return xctSsaNamesErr(
		xavListFold(
			func(acc []any, b any) []any {
				return xavListFold(
					func(l []any, ins any) []any {
						return append(xctCars(nth(0, ins), nil), l)
					},
					append(alAt(b, 1), acc),
					alAt(b, 2),
				)
			},
			nil,
			blocks,
		),
		map[any]any{},
	)
}

// First duplicate or reserved-character name of names (seen holds the names already defined), or nil.
func xctSsaNamesErr(names []any, seen XctAmap) any {
	if (names == nil) {
		return nil
	} else {
		nm := alStr(alHead(names))
		if alHas(seen, nm) {
			return alCat("duplicate SSA definition of '", nm, "' (CT check needs SSA)")
		} else if ((stringFind(nm, "@", 0) >= 0) || (stringFind(nm, ":", 0) >= 0)) {
			return alCat("value name '", nm, "' contains a reserved character (@ or :)")
		} else {
			return xctSsaNamesErr(alTail(names), alPut(seen, nm, true))
		}
	}
}

// Index the funcs of an (air-module ...) form by name: (values ok fns-map ordered-names err).
func xctIndexFuncs(forms any, m XaiCfgMap, names []any) any {
	if (forms == nil) {
		return alValues(true, m, reverse(names), nil)
	} else if (!pairp(forms)) {
		return alValues(nil, nil, nil, "malformed AIR module")
	} else if (pairp(alHead(forms)) &&
		alEqual(xavAirId(alHead(alHead(forms))), "func") &&
		(xavListLen(alHead(forms)) >= 3)) {
		nm := xavAirId(nth(1, alHead(forms)))
		return xctIndexFuncs(alTail(forms), alPut(m, nm, alHead(forms)), alCons(nm, names))
	} else {
		return xctIndexFuncs(alTail(forms), m, names)
	}
}

// Resolve a requested function name against the ordered names: (values name-or-nil err).
func xctResolveName(names []any, want string) any {
	hits := xavListFold(
		func(acc []any, n any) []any {
			if alTruthy(xctNameMatchP(n, want)) {
				return alCons(n, acc)
			} else {
				return acc
			}
		},
		nil,
		names,
	)
	if (hits == nil) {
		return alValues(nil, alCat("function not found: ", want))
	} else if alTruthy(xavListAnyP(
		func(n any) bool {
			return alEqual(n, want)
		},
		hits,
	)) {
		return alValues(want, nil)
	} else if (alTail(hits) == nil) {
		return alValues(alHead(hits), nil)
	} else {
		return alValues(nil, alCat("ambiguous function name ", want, ": ", alStr(hits)))
	}
}

// Abstract value of an operand in the current block: SSA names read the value map (nil = not yet computed).
func xctOpnd(c XaiCfgMap, x any) any {
	if symbolp(x) {
		if ((x == nil) || alEq(x, true)) {
			return xctPtrAv("const", "obj")
		} else {
			return xctTag0Refine(c, alStr(x), alGet(alGet(c, "vals"), alStr(x)))
		}
	} else if (pairp(x) && alEqual(xavAirId(alHead(x)), "i") && pairp(alTail(x))) {
		return xctConst(nth(1, x))
	} else if (pairp(x) && alEqual(xavAirId(alHead(x)), "f")) {
		return xctPub()
	} else if numberp(x) {
		return xctConst(x)
	} else {
		return xctPub()
	}
}

// Value of SSA name n refined by dominating "t0:n" (tag-0 fixnum word), "fx:n" (0 <= n < 2^60), and "ub:n"
// (0 <= n < 2^16) branch facts for public pure scalars. Secret values and pointers are never narrowed by range facts.
func xctTag0Refine(c XaiCfgMap, n string, v any) any {
	if (v == nil) {
		return v
	} else {
		f := alGet(c, "facts")
		vn := alMapGetOr(alGet(c, "loc"), n, n)
		v1 := func() any {
			if alHas(f, alCat("t0:", n)) {
				r := xctMk(xctS(v), (xctKz(v) | 7), (xctKo(v) & 65528), xctHz(v), xctFx(v), xctRs(v), xctSo(v))
				return xctWithPo(func() any { if alTruthy(xctNn(v)) { return xctWithNn(r) }; return r }(), xctPo(v))
			} else {
				return v
			}
		}()
		v2 := func() any {
			if ((!alTruthy(xctS(v1))) &&
				alTruthy(xctScalarP(v1)) &&
				(alHas(f, alCat("fx:", n)) || alHas(f, alCat("fx:", vn)))) {
				return xctWithNn(alPut(v1, 4, true))
			} else {
				return v1
			}
		}()
		if ((!alTruthy(xctS(v2))) &&
			alTruthy(xctNn(v2)) &&
			alTruthy(xctScalarP(v2)) &&
			(alHas(f, alCat("ub:", n)) || alHas(f, alCat("ub:", vn)))) {
			return xctWithNn(xctMk(nil, xctKz(v2), xctKo(v2), true, true, nil, nil))
		} else {
			return v2
		}
	}
}

// Identity of an operand: its block-local alias (an "al:" cdefs entry valid only under this block's abstract state),
// else its SSA-wide alias recorded by xct-loc-alias, else its own name.
func xctVn(c XaiCfgMap, x any) any {
	if (symbolp(x) && (!(x == nil)) && (!(alEq(x, true)))) {
		return alMapGetOr(alGet(c, "cdefs"), alCat("al:", alStr(x)), alMapGetOr(alGet(c, "loc"), alStr(x), alStr(x)))
	} else {
		return nil
	}
}

// True when operand x's identity is block-local (derived from the current abstract state, not from SSA structure).
func xctVnLocalP(c XaiCfgMap, x any) bool {
	return (symbolp(x) && (!(x == nil)) && alHas(alGet(c, "cdefs"), alCat("al:", alStr(x))))
}

// Join av into SSA value name, flagging a change.
func xctDef(c XaiCfgMap, name string, av any) XaiCfgMap {
	old := alGet(alGet(c, "vals"), name)
	nv := xctJoin(old, av)
	if ((!(old == nil)) && alTruthy(xctSameP(old, nv))) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "vals", alPut(alGet(c, "vals"), name, nv)), "chg", true))
	}
}

// Define every destination of an instruction with the same abstract value.
func xctDefDsts(c XaiCfgMap, dsts []any, av any) XaiCfgMap {
	if ((dsts == nil) || (av == nil)) {
		return c
	} else {
		return xctDefDsts(xctDef(c, alHead(alHead(dsts)), av), alTail(dsts), av)
	}
}

// Record an identity fact name == vn: SSA-wide in "loc" (it persists across blocks and fixpoint passes, so it may
// only follow from SSA structure), or block-local in "cdefs" when local-p (it depends on the current abstract state).
func xctLocAlias(c XaiCfgMap, name string, vn any, localP bool) XaiCfgMap {
	if (vn == nil) {
		return c
	} else if alTruthy(localP) {
		return alNarrow[XaiCfgMap](alPut(c, "cdefs", alPut(alGet(c, "cdefs"), alCat("al:", name), vn)))
	} else {
		return alNarrow[XaiCfgMap](alPut(c, "loc", alPut(alGet(c, "loc"), name, vn)))
	}
}

// Location string for violation messages.
func xctWhere(c XaiCfgMap) string {
	return alCat("[A] ", alGet(c, "fn"), ": block ", alGet(c, "blk"))
}

// True when all operand values are computed.
func xctAllP(avs []any) bool {
	return xavListAllP(
		func(v any) bool {
			return (!(v == nil))
		},
		avs,
	)
}

// Operand values of a list of operand forms.
func xctOpnds(c XaiCfgMap, xs []any) []any {
	return reverse(
		xavListFold(
			func(acc []any, x any) []any {
				return alCons(xctOpnd(c, x), acc)
			},
			nil,
			xs,
		),
	)
}

// The cars of a list of pairs, in order.
func xctCars(xs []any, acc []any) []any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xctCars(alTail(xs), alCons(alHead(alHead(xs)), acc))
	}
}

// Last element of a list (nil when empty).
func xctLast(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xctLast(alTail(xs))
	}
}

// The integer of an (i N) operand, or nil.
func xctImm(x any) any {
	if (pairp(x) &&
		alEqual(xavAirId(alHead(x)), "i") &&
		pairp(alTail(x)) &&
		alTruthy(xctFixP(nth(1, x)))) {
		return nth(1, x)
	} else {
		return nil
	}
}

// The type name of a (type T) operand, or "i64".
func xctTypeOf(x any) string {
	if (pairp(x) && alEqual(xavAirId(alHead(x)), "type") && pairp(alTail(x))) {
		return xavAirTypeStr(nth(1, x))
	} else {
		return "i64"
	}
}

// Loaded value for type ty with region taint s and content range flag fx. Signed sub-64-bit loads (i8/i16/i32)
// sign-extend into 64-bit registers (fx = t, no hz/nn); f32/f64 loads carry arbitrary float bits (no zext/fx).
func xctLoaded(ty string, s any, fx any) any {
	w := xctTyWidth(ty)
	if (alEqual(ty, "val") || alEqual(ty, "ptr")) {
		return xctMk(s, 0, 0, nil, nil, xctUnkRs(), nil)
	} else if (alEqual(ty, "f32") || alEqual(ty, "f64")) {
		return xctMk(s, 0, 0, nil, nil, nil, nil)
	} else if (alEqual(ty, "i8") || alEqual(ty, "i16") || alEqual(ty, "i32")) {
		return xctMk(s, 0, 0, nil, true, nil, nil)
	} else if (w < 64) {
		return xctZext(xctMk(s, 0, 0, nil, nil, nil, nil), w)
	} else if (alEqual(ty, "i64") || alEqual(ty, "u64")) {
		return xctMk(s, 0, 0, nil, fx, nil, nil)
	} else {
		return xctMk(s, 0, 0, nil, nil, nil, nil)
	}
}

// Operand forms of a memory op as (base idx scale disp val) following xa_irv_air.aln: l.load* / l.store* are
// ((type T) base off [val]) with off an immediate or a dynamic SSA offset, l.loadx is ((type T) base idx scale
// [disp]), l.storex is ((type T) base idx scale [disp] val) and l.store.wb is ([(type val)] base off val).
func xctMemShape(op string, args []any) []any {
	typed := (pairp(alHead(args)) && alEqual(xavAirId(alHead(alHead(args))), "type"))
	rem := func() any { if (alEqual(op, "l.store.wb") && (!alTruthy(typed))) { return args }; return alTail(args) }()
	n := xavListLen(rem)
	if alEqual(op, "l.loadx") {
		return []any{nth(0, rem), nth(1, rem), nth(2, rem), nth(3, rem), nil}
	} else if alEqual(op, "l.storex") {
		return []any{
			nth(0, rem),
			nth(1, rem),
			nth(2, rem),
			func() any { if (n > 4) { return nth(3, rem) }; return nil }(),
			nth(alWrap((n - 1)), rem),
		}
	} else {
		return []any{nth(0, rem), nil, nil, nth(1, rem), nth(2, rem)}
	}
}

// Displacement of a memory operand: 0 when absent, the immediate, or nil for a dynamic offset (unknown position).
func xctDispOf(x any) any {
	if (x == nil) {
		return 0
	} else if alTruthy(xctImm(x)) {
		return xctImm(x)
	} else {
		return nil
	}
}

// Abstract value of a memory op's dynamic offset/displacement operand (public constant when absent or immediate).
func xctDispAv(c XaiCfgMap, x any) any {
	if ((x == nil) || alTruthy(xctImm(x))) {
		return xctConst(0)
	} else {
		return xctOpnd(c, x)
	}
}

// Address sink checks shared by loads and stores: secret base, index or dynamic offset leak the address.
func xctAddrCheck(c XaiCfgMap, op string, base any, idx any, dav any) XaiCfgMap {
	c1 := func() any { if alTruthy(xctS(base)) { return xctViol(c, alCat(xctWhere(c), ": secret base address in ", op)) }; return c }()
	c2 := func() any { if alTruthy(xctS(idx)) { return xctViol(c1, alCat(xctWhere(c), ": secret index in ", op, " (secret table lookup)")) }; return c1 }()
	if alTruthy(xctS(dav)) {
		return xctViol(c2, alCat(xctWhere(c), ": secret address offset in ", op, " (secret table lookup)"))
	} else {
		return c2
	}
}

// Known fixnum byte scale of l.loadx/l.storex (immediate or fully-known constant SSA value), or nil when dynamic.
func xctIdxScale(scOp any, scav any) any {
	ki := xctImm(scOp)
	if (!(ki == nil)) {
		return ki
	} else if ((!(scav == nil)) && alTruthy(xctKnownP(scav))) {
		return xctKo(scav)
	} else {
		return nil
	}
}

// True when non-negative index idx (proven by nn0) scaled by byte multiplier sc cannot wrap signed 64-bit arithmetic:
// scale 0 or 1 never wraps; larger positive scales require a pure scalar with a proven upper bound below 2^63 / sc.
func xctScaledIdxNnP(idx any, nn0 bool, sc any) bool {
	if ((!alTruthy(nn0)) || (!alTruthy(fixnump(sc))) || (sc < 0)) {
		return nil
	} else if (sc <= 1) {
		return true
	} else if (!alTruthy(xctScalarP(idx))) {
		return nil
	} else if (alTruthy(xctHz(idx)) && (sc <= 65536)) {
		return true
	} else if (alTruthy(xctSm(idx)) && (sc <= 32)) {
		return true
	} else if (alTruthy(xctFx(idx)) && (sc <= 8)) {
		return true
	} else {
		return nil
	}
}

// Transfer and sink checks for l.load / l.loadx and their ordered variants.
func xctEvalLoad(c XaiCfgMap, op string, dsts []any, args []any) any {
	sh := xctMemShape(op, args)
	indexed := alEqual(op, "l.loadx")
	ty := xctTypeOf(nth(0, args))
	base := xctOpnd(c, nth(0, sh))
	idx := func() any { if alTruthy(indexed) { return xctOpnd(c, nth(1, sh)) }; return xctConst(0) }()
	scav := func() any { if alTruthy(indexed) { return xctOpnd(c, nth(2, sh)) }; return xctConst(1) }()
	dav := xctDispAv(c, nth(3, sh))
	if (!(alTruthy(xctAllP([]any{base, idx, scav, dav})))) {
		return c
	} else {
		c2a := xctAddrCheck(c, op, base, idx, dav)
		c2 := func() any { if (alTruthy(indexed) && alTruthy(xctS(scav))) { return xctViol(c2a, alCat(xctWhere(c2a), ": secret scale in ", op, " (secret table lookup)")) }; return c2a }()
		idxNn := alAnd(
			indexed,
			func() any {
				return xctScaledIdxNnP(idx, xctIdxNnP(c, nth(1, sh), idx), xctIdxScale(nth(2, sh), scav))
			},
		)
		orel := xctOrelW(
			xctObjrel(base, xctDispOf(nth(3, sh)), indexed, idxNn),
			alShr(alWrap((xctTyWidth(ty) + 7)), 3),
		)
		s, fx := xctRgReadWord(
	c2,
	xctBaseIds(base),
	orel,
	func() any { if alTruthy(indexed) { return 0 }; return alShr(alWrap((xctTyWidth(ty) + 7)), 3) }(),
)
		v := xctLoaded(ty, s, fx)
		fv := func() any { if (alTruthy(indexed) || (!alTruthy(xctWordTyP(ty)))) { return nil }; return xctFldLoad(c2, xctBaseIds(base), orel, 8) }()
		return xctDefDsts(
			c2,
			dsts,
			func() any {
				if (!(fv == nil)) {
					return fv
				} else if ((!alTruthy(indexed)) &&
					(alEqual(ty, "i64") || alEqual(ty, "u64")) &&
					alTruthy(xctMetaLoadP(c2, base, orel, 8))) {
					return xctMetaAv(v, orel)
				} else {
					return v
				}
			}(),
		)
	}
}

// True for the integer and pointer word types whose loads may read an exact field slot back.
func xctWordTyP(ty string) bool {
	return (alEqual(ty, "i64") || alEqual(ty, "u64") || alEqual(ty, "val") || alEqual(ty, "ptr"))
}

// True when an index operand (or its block-local alias) is proven non-negative by its value or a dominating bounds check.
func xctIdxNnP(c XaiCfgMap, x any, idx any) bool {
	vn := xctVn(c, x)
	return (alTruthy(xctNn(idx)) ||
		(symbolp(x) && (!(x == nil)) && alHas(alGet(c, "facts"), alStr(x))) ||
		((!(vn == nil)) && (alHas(alGet(c, "facts"), vn) || alTruthy(xctOffNnP(c, vn)))))
}

// Transfer and sink checks for l.store / l.storex / l.store.wb and ordered variants.
func xctEvalStore(c XaiCfgMap, op string, args []any) any {
	sh := xctMemShape(op, args)
	indexed := alEqual(op, "l.storex")
	ty := func() any { if alEqual(op, "l.store.wb") { return "val" }; return xctTypeOf(nth(0, args)) }()
	base := xctOpnd(c, nth(0, sh))
	idx := func() any { if alTruthy(indexed) { return xctOpnd(c, nth(1, sh)) }; return xctConst(0) }()
	scav := func() any { if alTruthy(indexed) { return xctOpnd(c, nth(2, sh)) }; return xctConst(1) }()
	dav := xctDispAv(c, nth(3, sh))
	val := func() any { if (nth(4, sh) == nil) { return nil }; return xctOpnd(c, nth(4, sh)) }()
	if (nth(4, sh) == nil) {
		return xctViol(c, alCat(xctWhere(c), ": malformed ", op, " (no stored value)"))
	} else if (!(alTruthy(xctAllP([]any{base, idx, scav, dav, val})))) {
		return c
	} else {
		c2a := xctAddrCheck(c, op, base, idx, dav)
		c2 := func() any { if (alTruthy(indexed) && alTruthy(xctS(scav))) { return xctViol(c2a, alCat(xctWhere(c2a), ": secret scale in ", op, " (secret table lookup)")) }; return c2a }()
		fx := alAnd(alEqual(ty, "i64"), func() any { return xctFx(val) })
		w := alShr(alWrap((xctTyWidth(ty) + 7)), 3)
		idxNn := alAnd(
			indexed,
			func() any {
				return xctScaledIdxNnP(idx, xctIdxNnP(c, nth(1, sh), idx), xctIdxScale(nth(2, sh), scav))
			},
		)
		orel := xctOrelW(xctObjrel(base, xctDispOf(nth(3, sh)), indexed, idxNn), w)
		return xctHeapStore(
			c2,
			xctBaseIds(base),
			orel,
			func() any { if (alTruthy(indexed) || (!alTruthy(xctWordTyP(ty)))) { return 0 }; return w }(),
			val,
			xctStoreTaint(c2, val),
			fx,
		)
	}
}

// True when v is secret or a pointer to anything secret: the taint of the data a store exposes, which the thread
// control block sinks check (a frame address is public there only as the multi-value marker, xcb-tc-store-check).
func xctReachTaint(c XaiCfgMap, v any) bool {
	return ((!(xctS(v) == nil)) || ((!(xctRs(v) == nil)) && alTruthy(xctReachSecretP(c, v))))
}

// Taint a store joins into the target regions: xct-reach-taint, or secret for a stack address or a pointer that may
// reach the thread control block (pointees of stored pointers are not tracked, and a partial, indexed or raw reload
// drops a frame offset or the "tcb" attribution, after which xor with another pointer re-attributes it, so loads and
// stores through the reloaded pointer must stay secret; compiled code stores neither into the heap or a global).
func xctStoreTaint(c XaiCfgMap, v any) bool {
	return (alTruthy(xctReachTaint(c, v)) ||
		(!(xctSo(v) == nil)) ||
		((!(xctRs(v) == nil)) && alHas(xctRs(v), "tcb")))
}

// Shift transfer: 64-bit constants (count reduced mod 64 per AIR/ISA semantics) keep known bits and the
// block-local shl/sar identity, plus non-wrapping public pure-scalar shl-3 metadata for UB back-propagation.
// Narrow results can sign-extend, so keep only their taint. Secret variable counts remain sinks.
func xctEvalShift(c XaiCfgMap, op string, dst string, args []any) any {
	a := xctOpnd(c, nth(0, args))
	ki := xctImm(nth(1, args))
	k := func() any { if (ki == nil) { return nil }; return (ki & 63) }()
	cnt := xctOpnd(c, nth(1, args))
	narrow := (xctTyWidth(alMapGetOr(alGet(c, "tys"), dst, "i64")) < 64)
	if (!(alTruthy(xctAllP([]any{a, cnt})))) {
		return c
	} else if (k == nil) {
		r0 := xctData([]any{a, cnt})
		r := func() any { if ((!alTruthy(narrow)) && alEqual(op, "l.sar") && alTruthy(xctFx(a))) { return alPut(r0, 4, true) }; return r0 }()
		return xctDef(
			func() any { if alTruthy(xctS(cnt)) { return xctViol(c, alCat(xctWhere(c), ": secret variable shift count in ", op)) }; return c }(),
			dst,
			r,
		)
	} else if alTruthy(narrow) {
		return xctDef(c, dst, xctData([]any{a, cnt}))
	} else if alEqual(op, "l.shl") {
		x0 := nth(0, args)
		c1 := func() any { if ((k == 3) && alTruthy(xctFx(a))) { return alPut(c, "cdefs", alPut(alGet(c, "cdefs"), alCat("sh3:", dst), xctVn(c, x0))) }; return c }()
		c2 := func() any {
			if ((k == 3) &&
				symbolp(x0) &&
				(!(x0 == nil)) &&
				(!(alEq(x0, true))) &&
				(!alTruthy(xctS(a))) &&
				alTruthy(xctScalarP(a)) &&
				alTruthy(xctNn(a)) &&
				alTruthy(xctFx(a))) {
				return alPut(c1, "cdefs", alPut(alGet(c1, "cdefs"), alCat("sh3u:", dst), []any{alStr(x0), xctVn(c, x0)}))
			} else {
				return c1
			}
		}()
		return xctDef(c2, dst, xctShlK(a, k))
	} else {
		src := xctVn(c, nth(0, args))
		orig := func() any { if (alEqual(op, "l.sar") && (k == 3) && (!(src == nil))) { return alGet(alGet(c, "cdefs"), alCat("sh3:", src)) }; return nil }()
		c1 := func() any { if (orig == nil) { return c }; return xctLocAlias(c, dst, orig, true) }()
		return xctDef(c1, dst, xctShrK(a, k, alEqual(op, "l.sar")))
	}
}

// Abstract sum a + b for 64-bit pure scalars, non-negative when one operand (or its block-local alias) is non-negative
// and below a constant (a "ub:" branch fact) and the other is a known constant below 2^16: their sum cannot wrap.
func xctAddNn(c XaiCfgMap, xa any, a any, xb any, b any) any {
	r := xctAddsub(a, b, nil)
	ubP := func(x any, v any) bool {
		vn := xctVn(c, x)
		return (alTruthy(xctNn(v)) &&
			(!alTruthy(xctS(v))) &&
			((symbolp(x) && (!(x == nil)) && alHas(alGet(c, "facts"), alCat("ub:", alStr(x)))) ||
				((!(vn == nil)) && alHas(alGet(c, "facts"), alCat("ub:", vn)))))
	}
	if (alTruthy(xctScalarP(a)) &&
		alTruthy(xctScalarP(b)) &&
		((alTruthy(ubP(xa, a)) && alTruthy(xctKnownP(b)) && alTruthy(xctNn(b))) ||
			(alTruthy(ubP(xb, b)) && alTruthy(xctKnownP(a)) && alTruthy(xctNn(a))))) {
		return xctWithNn(r)
	} else {
		return r
	}
}

// Record dst = x + k (k negated for sub, offsets of offsets folded) for a constant k as the identity "root@+k", with
// "o:root@+k" -> (root . k), so recomputed offsets of one SSA value share facts (both sides wrap identically).
func xctOffAlias(c XaiCfgMap, dst string, x any, y any, subP bool) XaiCfgMap {
	k := xctImm(y)
	vn := xctVn(c, x)
	o := func() any { if (vn == nil) { return nil }; return alGet(alGet(c, "loc"), alCat("o:", vn)) }()
	k2 := func() any { if (k == nil) { return 0 }; return alWrap((func() any { if (o == nil) { return 0 }; return alTail(o) }() + func() any { if alTruthy(subP) { return alWrap((0 - k)) }; return k }())) }()
	if ((k == nil) || (vn == nil) || (k2 > 4294967296) || (k2 < -4294967296)) {
		return c
	} else if (k2 == 0) {
		return xctLocAlias(
			c,
			dst,
			func() any { if (o == nil) { return vn }; return alHead(o) }(),
			xctVnLocalP(c, x),
		)
	} else {
		root := func() any { if (o == nil) { return vn }; return alHead(o) }()
		nv := alCat(root, "@+", alStr(k2))
		c1 := xctLocAlias(c, dst, nv, xctVnLocalP(c, x))
		return alNarrow[XaiCfgMap](alPut(c1, "loc", alPut(alGet(c1, "loc"), alCat("o:", nv), alCons(root, k2))))
	}
}

// True when identity vn = root + k lies between two offsets of root proven non-negative, root + lo and root + hi with
// lo <= k <= hi: a = root + lo and a + (hi - lo) are both in [0, 2^63) with hi - lo < 2^33, so a + (k - lo) is too.
func xctOffNnP(c XaiCfgMap, vn string) bool {
	loc := alGet(c, "loc")
	o := alGet(loc, alCat("o:", vn))
	root := func() any { if (o == nil) { return vn }; return alHead(o) }()
	k := func() any { if (o == nil) { return 0 }; return alTail(o) }()
	lh := xavListFold(
		func(acc []any, fk string) []any {
			fv := alMapGetOr(loc, fk, fk)
			fo := alGet(loc, alCat("o:", fv))
			kk := func() any {
				if (!(fo == nil)) {
					if alEqual(alHead(fo), root) {
						return alTail(fo)
					} else {
						return nil
					}
				} else if alEqual(fv, root) {
					return 0
				} else {
					return nil
				}
			}()
			if (kk == nil) {
				return acc
			} else {
				return []any{
					alOr(alHead(acc), func() any { return (kk <= k) }),
					alOr(nth(1, acc), func() any { return (kk >= k) }),
				}
			}
		},
		[]any{nil, nil},
		mapKeys(alGet(c, "facts")),
	)
	return (alTruthy(alHead(lh)) && alTruthy(nth(1, lh)))
}

// Binary arithmetic/logic transfer (add, sub, mul, and, or, xor; divisions and dynamic rotr32 counts are sinks on secrets).
// Sub-64-bit integer results wrap and sign-extend to destination width, so fail closed on narrow widths.
func xctEvalBinop(c XaiCfgMap, op string, dst string, args []any) any {
	a := xctOpnd(c, nth(0, args))
	b := xctOpnd(c, nth(1, args))
	narrow := (xctTyWidth(alMapGetOr(alGet(c, "tys"), dst, "i64")) < 64)
	if (!(alTruthy(xctAllP([]any{a, b})))) {
		return c
	} else if (alEqual(op, "l.add") || alEqual(op, "l.ptr.add")) {
		if alTruthy(narrow) {
			return xctDef(c, dst, xctData([]any{a, b}))
		} else {
			return xctDef(
				xctOffAlias(c, dst, nth(0, args), nth(1, args), nil),
				dst,
				xctAddNn(c, nth(0, args), a, nth(1, args), b),
			)
		}
	} else if alEqual(op, "l.sub") {
		if alTruthy(narrow) {
			return xctDef(c, dst, xctData([]any{a, b}))
		} else {
			return xctDef(xctOffAlias(c, dst, nth(0, args), nth(1, args), true), dst, xctAddsub(a, b, true))
		}
	} else if alEqual(op, "l.mul") {
		return xctDef(
			c,
			dst,
			func() any { if alTruthy(narrow) { return xctData([]any{a, b}) }; return xctMul(a, b) }(),
		)
	} else if alEqual(op, "l.and") {
		if alTruthy(narrow) {
			return xctDef(c, dst, xctData([]any{a, b}))
		} else {
			return xctDef(
				func() any { if (symbolp(nth(0, args)) && (!(nth(0, args) == nil)) && alTruthy(xctKnownP(b)) && (xctKo(b) == 7)) { return alPut(c, "cdefs", alPut(alGet(c, "cdefs"), alCat("t7:", dst), alStr(nth(0, args)))) }; return c }(),
				dst,
				xctAnd(a, b),
			)
		}
	} else if alEqual(op, "l.or") {
		return xctDef(
			c,
			dst,
			func() any { if alTruthy(narrow) { return xctData([]any{a, b}) }; return xctOr(a, b) }(),
		)
	} else if alEqual(op, "l.xor") {
		return xctDef(
			c,
			dst,
			func() any { if alTruthy(narrow) { return xctData([]any{a, b}) }; return xctXor(a, b) }(),
		)
	} else if (alEqual(op, "l.rotr32") && (xctImm(nth(1, args)) == nil) && alTruthy(xctS(b))) {
		return xctDef(
			xctViol(c, alCat(xctWhere(c), ": secret variable shift count in ", op)),
			dst,
			xctData([]any{a, b}),
		)
	} else if (alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem")) {
		return xctDef(
			func() any { if (alTruthy(xctS(a)) || alTruthy(xctS(b))) { return xctViol(c, alCat(xctWhere(c), ": secret operand to variable-latency ", op)) }; return c }(),
			dst,
			xctData([]any{a, b}),
		)
	} else {
		return xctDef(c, dst, xctData([]any{a, b}))
	}
}

// Comparison transfer with block-local identity (the fixnum range check (sar (shl x 3) 3) == x is decided).
func xctEvalCmp(c XaiCfgMap, op string, dst string, args []any) any {
	a := xctOpnd(c, nth(0, args))
	b := xctOpnd(c, nth(1, args))
	va := xctVn(c, nth(0, args))
	vb := xctVn(c, nth(1, args))
	if (!(alTruthy(xctAllP([]any{a, b})))) {
		return c
	} else {
		same := ((!(va == nil)) && alEqual(va, vb))
		c1 := func() any { if (symbolp(nth(0, args)) && (!(nth(0, args) == nil))) { return alPut(c, "cdefs", alPut(alGet(c, "cdefs"), dst, []any{alSub(op, 2, alLen(op)), alStr(nth(0, args)), b, va, a})) }; return c }()
		return xctDef(c1, dst, xctBoolAv(xctCmpDecide(alSub(op, 2, alLen(op)), a, b, same), a, b))
	}
}

// Copy-like and conversion transfers (val.bits, fix.word, refine, addr, bitcast, tag, zext/sext/trunc, unary ops).
// Sub-64-bit l.trunc, narrow l.not, narrow l.bitcast, and non-widening narrow l.zext sign-extend, so fail closed.
// l.fix.word without tag0 lowers to and -8 (clearing low 3 bits without aliasing), and l.tag lowers as p + tg.
func xctEvalUnop(c XaiCfgMap, op string, dst string, args []any, cls any) any {
	if (args == nil) {
		return xctViol(c, alCat(xctWhere(c), ": malformed ", op, " (no operand)"))
	} else {
		lastP := (alEqual(op, "l.zext") ||
			alEqual(op, "l.sext") ||
			alEqual(op, "l.trunc") ||
			alEqual(op, "l.bitcast"))
		srcOp := func() any { if alTruthy(lastP) { return xctLast(args) }; return alHead(args) }()
		a := xctOpnd(c, srcOp)
		dty := alMapGetOr(alGet(c, "tys"), dst, "i64")
		dw := xctTyWidth(dty)
		narrow := (dw < 64)
		if (a == nil) {
			return c
		} else if (alEqual(op, "l.val.bits") ||
			alEqual(op, "h.refine") ||
			alEqual(op, "l.i64.to.ptr") ||
			alEqual(op, "l.ptr.to.i64")) {
			return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a)
		} else if alEqual(op, "l.fix.word") {
			if (alTruthy(xctFixnumP(a)) || alTruthy(xavAirClausesHasAttrP(cls, "tag0"))) {
				return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a)
			} else {
				pa := xctPo(a)
				npo := func() any { if (numberp(pa) && (pa >= 0)) { return alWrap((pa - (pa & 7))) }; return nil }()
				r := xctMk(xctS(a), (xctKz(a) | 7), (xctKo(a) & 65528), xctHz(a), xctFx(a), xctMemRs(a), nil)
				return xctDef(
					c,
					dst,
					xctWithPo(func() any { if alTruthy(xctNn(a)) { return xctWithNn(r) }; return r }(), npo),
				)
			}
		} else if alEqual(op, "l.addr") {
			pa := xctPo(a)
			npo := func() any { if (numberp(pa) && (pa >= 0)) { return alWrap((pa - (pa & 7))) }; return nil }()
			r := xctMk(xctS(a), (xctKz(a) | 7), (xctKo(a) & 65528), xctHz(a), xctFx(a), xctMemRs(a), nil)
			return xctDef(
				c,
				dst,
				xctWithPo(func() any { if alTruthy(xctNn(a)) { return xctWithNn(r) }; return r }(), npo),
			)
		} else if alEqual(op, "l.bitcast") {
			tw := func() any { if (pairp(alTail(args)) && pairp(alHead(args))) { return xctTyWidth(xctTypeOf(alHead(args))) }; return 64 }()
			if (alTruthy(narrow) || (tw < 64) || alEqual(dty, "f64") || alEqual(dty, "f32")) {
				return xctDef(c, dst, xctData([]any{a}))
			} else {
				return xctDef(xctLocAlias(c, dst, xctVn(c, srcOp), xctVnLocalP(c, srcOp)), dst, a)
			}
		} else if alEqual(op, "l.tag") {
			tg := func() any { if (xavListLen(args) == 2) { return xctImm(nth(1, args)) }; return nil }()
			if ((tg == nil) || (tg < 1) || (tg > 6)) {
				return xctDef(
					xctViol(c, alCat(xctWhere(c), ": invalid l.tag immediate (expected tag in 1..6, fail closed)")),
					dst,
					xctTop(),
				)
			} else if ((xctKz(a) & 7) == 7) {
				return xctDef(
					c,
					dst,
					xctWithPo(
						xctMk(
							xctS(a),
							((xctKz(a) & 65528) | (tg ^ 7)),
							((xctKo(a) & 65528) | tg),
							xctHz(a),
							nil,
							xctMemRs(a),
							nil,
						),
						xctPoAdd(xctPo(a), tg),
					),
				)
			} else {
				r := xctAddsub(a, xctConst(tg), nil)
				return xctDef(c, dst, xctWithRs(r, xctMemRs(r), nil))
			}
		} else if alEqual(op, "l.zext") {
			sw := xctTyWidth(alMapGetOr(alGet(c, "tys"), alStr(srcOp), "i64"))
			return xctDef(
				c,
				dst,
				func() any { if (alTruthy(narrow) && (sw >= dw)) { return xctData([]any{a}) }; return xctZext(a, sw) }(),
			)
		} else if alEqual(op, "l.trunc") {
			return xctDef(c, dst, xctData([]any{a}))
		} else if alEqual(op, "l.not") {
			return xctDef(
				c,
				dst,
				func() any { if alTruthy(narrow) { return xctData([]any{a}) }; return xctNot(a) }(),
			)
		} else {
			return xctDef(c, dst, xctData([]any{a}))
		}
	}
}

// l.select is the constant-time conditional move: the result joins both arms and the condition taint.
func xctEvalSelect(c XaiCfgMap, dst string, args []any) any {
	cc := xctOpnd(c, nth(0, args))
	a := xctOpnd(c, nth(1, args))
	b := xctOpnd(c, nth(2, args))
	if (!(alTruthy(xctAllP([]any{cc, a, b})))) {
		return c
	} else if (xctB1Decide(cc) == 1) {
		return xctDef(c, dst, a)
	} else if (xctB1Decide(cc) == 0) {
		return xctDef(c, dst, b)
	} else {
		j := xctJoin(a, b)
		return xctDef(c, dst, xctWithS(j, alOr(xctS(j), func() any { return xctS(cc) })))
	}
}

// Allocation transfer: a public size gives a fresh region per site (header taint joined region-wide and into slot 0);
// a secret size is a sink.
func xctEvalAlloc(c XaiCfgMap, op string, dst string, args []any) any {
	sz := xctOpnd(c, nth(0, args))
	site := alCat(alGet(c, "fn"), "@", dst)
	if (sz == nil) {
		return c
	} else {
		c1 := func() any { if alTruthy(xctS(sz)) { return xctViol(c, alCat(xctWhere(c), ": secret allocation size in ", op)) }; return c }()
		if alEqual(op, "l.alloc.fill") {
			return xctEvalAllocFill(c1, dst, site, args)
		} else {
			hdr := xctOpnd(c1, nth(1, args))
			if (hdr == nil) {
				return c1
			} else {
				return xctDef(
					xctFldPut(
						xctFldInit(xctRgPut(c1, site, xctStoreTaint(c1, hdr), nil, nil, "obj"), site, map[any]any{}),
						site,
						0,
						hdr,
					),
					dst,
					xctWithPo(xctMk(nil, 7, 0, nil, nil, alPut(map[any]any{}, site, true), nil), 0),
				)
			}
		}
	}
}

// l.alloc.fill N HDR v: the header word carries HDR's taint and every content word holds v.
func xctEvalAllocFill(c XaiCfgMap, dst string, site string, args []any) XaiCfgMap {
	hdr := xctOpnd(c, nth(1, args))
	v := xctOpnd(c, nth(2, args))
	if (!(alTruthy(xctAllP([]any{hdr, v})))) {
		return c
	} else {
		return xctDef(
			xctRgPut(c, site, xctS(hdr), xctStoreTaint(c, v), nil, "obj"),
			dst,
			xctWithPo(xctMk(nil, 7, 0, nil, nil, alPut(map[any]any{}, site, true), nil), 0),
		)
	}
}

// Floating-point and conversion ops: data flow on public operands, a sink on secret ones (variable latency).
func xctEvalFloat(c XaiCfgMap, op string, dsts []any, args []any) any {
	avs := xctOpnds(
		c,
		xavListFold(
			func(acc []any, x any) []any {
				if (pairp(x) && alEqual(xavAirId(alHead(x)), "type")) {
					return acc
				} else {
					return alCons(x, acc)
				}
			},
			nil,
			args,
		),
	)
	if (!alTruthy(xctAllP(avs))) {
		return c
	} else {
		r := xctData(avs)
		return xctDefDsts(
			func() any { if alTruthy(xctS(r)) { return xctViol(c, alCat(xctWhere(c), ": secret operand to floating-point ", op)) }; return c }(),
			dsts,
			r,
		)
	}
}

// Op-name predicates used by the instruction dispatcher.
func xctLoadOpP(op string) bool {
	return (alEqual(op, "l.load") ||
		alEqual(op, "l.loadx") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.vol") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc"))
}

// Store ops handled by xct-eval-store.
func xctStoreOpP(op string) bool {
	return (alEqual(op, "l.store") ||
		alEqual(op, "l.storex") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "l.store.rel") ||
		alEqual(op, "l.store.sc"))
}

// Comparison ops handled by xct-eval-cmp.
func xctCmpOpP(op string) bool {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// Floating-point ops handled by xct-eval-float.
func xctFloatOpP(op string) bool {
	return (alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.fma") ||
		alEqual(op, "l.fmsub") ||
		alEqual(op, "l.fmin") ||
		alEqual(op, "l.fmax") ||
		alEqual(op, "l.fcmp") ||
		alEqual(op, "l.cvt.i64.f64") ||
		alEqual(op, "l.cvt.f64.i64") ||
		alEqual(op, "l.cvt.f32.f64") ||
		alEqual(op, "l.cvt.f64.f32"))
}

// Data-flow-only unary ops handled by xct-eval-unop.
func xctUnopP(op string) bool {
	return (alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.refine") ||
		alEqual(op, "l.addr") ||
		alEqual(op, "l.bitcast") ||
		alEqual(op, "l.i64.to.ptr") ||
		alEqual(op, "l.ptr.to.i64") ||
		alEqual(op, "l.tag") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.popcnt") ||
		alEqual(op, "l.clz") ||
		alEqual(op, "l.ctz") ||
		alEqual(op, "l.bswap"))
}

// Binary ops handled by xct-eval-binop.
func xctBinopP(op string) bool {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.sdiv") ||
		alEqual(op, "l.udiv") ||
		alEqual(op, "l.srem") ||
		alEqual(op, "l.urem") ||
		alEqual(op, "l.mulh") ||
		alEqual(op, "l.umulh") ||
		alEqual(op, "l.rotr32") ||
		alEqual(op, "l.ptr.add") ||
		alEqual(op, "l.add.ovf") ||
		alEqual(op, "l.sub.ovf") ||
		alEqual(op, "l.mul.ovf") ||
		alEqual(op, "l.add.c") ||
		alEqual(op, "l.sub.c"))
}

// h.const transfer: a fixnum literal n is the public tagged word 8n (a public tagged fixnum with unknown high bits
// when 8n leaves the 61-bit range), a BigInt literal is a public pointer of unknown tag, and data/symbols/t/nil are
// public pointers into constant data.
func xctEvalHconst(c XaiCfgMap, dst string, args []any) any {
	x := alHead(args)
	return xctDef(
		c,
		dst,
		func() any {
			if (pairp(x) && alEqual(xavAirId(alHead(x)), "i")) {
				return xctHconstInt(nth(1, x))
			} else if (pairp(x) && alEqual(xavAirId(alHead(x)), "str")) {
				return xctPtrAv("cstr", "str")
			} else {
				return xctPtrAv("const", "obj")
			}
		}(),
	)
}

// Abstract value of the h.const integer literal n (the tagged word 8n of a fixnum, else a BigInt pointer).
func xctHconstInt(n any) any {
	if (!alTruthy(xctFixP(n))) {
		return xctPtrAv("const", "obj")
	} else if alTruthy(xctFixP((n * 8))) {
		return xctConst((n * 8))
	} else {
		return xctMk(nil, 7, 0, nil, nil, nil, nil)
	}
}

// Evaluate one parsed AIR-L instruction (list dsts op args clauses); unmodeled ops fail closed.
func xctEvalInst(c XaiCfgMap, ins any) XaiCfgMap {
	dsts := nth(0, ins)
	op := nth(1, ins)
	args := nth(2, ins)
	dst := func() any { if (dsts == nil) { return "" }; return alHead(alHead(dsts)) }()
	c_2 := func() any { if (dsts == nil) { return c }; return alPut(c, "tys", alPut(alGet(c, "tys"), dst, alTail(alHead(dsts)))) }()
	if alEqual(op, "h.const") {
		return xctEvalHconst(c_2, dst, args)
	} else if alTruthy(xctLoadOpP(op)) {
		return xctEvalLoad(c_2, op, dsts, args)
	} else if alTruthy(xctStoreOpP(op)) {
		return xctEvalStore(c_2, op, args)
	} else if (alEqual(op, "l.shl") || alEqual(op, "l.shr") || alEqual(op, "l.sar")) {
		return xctEvalShift(c_2, op, dst, args)
	} else if alTruthy(xctBinopP(op)) {
		if (xavListLen(dsts) > 1) {
			return xctEvalMulti(c_2, op, dsts, args)
		} else {
			return xctEvalBinop(c_2, op, dst, args)
		}
	} else if alTruthy(xctCmpOpP(op)) {
		return xctEvalCmp(c_2, op, dst, args)
	} else if alTruthy(xctUnopP(op)) {
		return xctEvalUnop(c_2, op, dst, args, nth(3, ins))
	} else if alEqual(op, "l.select") {
		return xctEvalSelect(c_2, dst, args)
	} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
		return xctEvalAlloc(c_2, op, dst, args)
	} else if alEqual(op, "l.alloca") {
		return xctEvalAlloca(c_2, dst, args)
	} else if alEqual(op, "v.load") {
		return xctEvalVload(c_2, dsts, args)
	} else if alEqual(op, "v.store") {
		return xctEvalVstore(c_2, args)
	} else if alEqual(op, "call.ext.raw") {
		return xctEvalExtRaw(c_2, dsts, args)
	} else if alTruthy(xctFloatOpP(op)) {
		return xctEvalFloat(c_2, op, dsts, args)
	} else if alEqual(op, "l.tc.load") {
		return xctDefDsts(
			c_2,
			dsts,
			func() any { if alTruthy(alGet(c_2, "unkst")) { return xctTop() }; return xctPub() }(),
		)
	} else if (alEqual(op, "l.cycles") || alEqual(op, "l.cpu.has")) {
		return xctDefDsts(c_2, dsts, xctPub())
	} else if (alEqual(op, "l.fence") || alEqual(op, "l.spin-hint")) {
		return c_2
	} else if alEqual(op, "l.tc.store") {
		return xctEvalTcstore(c_2, args)
	} else if (alEqual(op, "l.memcpy") || alEqual(op, "l.memset")) {
		return xctEvalMem(c_2, op, args)
	} else if alEqual(op, "l.sym.addr") {
		return xctDef(c_2, dst, xctPtrAv(alCat("g:", alStr(xctSymName(alHead(args)))), "obj"))
	} else if (alEqual(op, "call") || alEqual(op, "call.rt")) {
		return xctEvalCall(c_2, op, dsts, args)
	} else {
		return xctViol(c_2, alCat(xctWhere(c_2), ": unmodeled AIR-L opcode ", op, " (fail closed)"))
	}
}

// True when multiplying signed 61-bit fixnum a by small non-negative constant b (0..8) cannot overflow signed i64.
func xctFixMulNoOvfP(a any, b any) bool {
	return (alTruthy(xctFx(a)) && alTruthy(xctKnownP(b)) && (xctKo(b) >= 0) && (xctKo(b) <= 8))
}

// Multi-destination arithmetic (overflow/carry pairs): l.mul.ovf of a proven fixnum by 0..8 cannot overflow signed i64
// (the RT-4 i64-vec lane tag check `l.mul.ovf lane 8`), so its overflow flag is public 0; other pairs join taint.
func xctEvalMulti(c XaiCfgMap, op string, dsts []any, args []any) any {
	avs := xctOpnds(c, args)
	if (!alTruthy(xctAllP(avs))) {
		return c
	} else if (alEqual(op, "l.mul.ovf") &&
		(xavListLen(dsts) == 2) &&
		(xavListLen(avs) == 2) &&
		(alTruthy(xctFixMulNoOvfP(nth(0, avs), nth(1, avs))) ||
			alTruthy(xctFixMulNoOvfP(nth(1, avs), nth(0, avs))))) {
		a := nth(0, avs)
		b := nth(1, avs)
		prod := func() any {
			if (alTruthy(xctKnownP(b)) && (xctKo(b) == 8)) {
				return xctShlK(a, 3)
			} else if (alTruthy(xctKnownP(a)) && (xctKo(a) == 8)) {
				return xctShlK(b, 3)
			} else {
				return xctMul(a, b)
			}
		}()
		c1 := xctDef(c, alHead(nth(0, dsts)), prod)
		return xctDef(c1, alHead(nth(1, dsts)), xctConst(0))
	} else {
		return xctDefDsts(c, dsts, xctData(avs))
	}
}

// A secret store (or pointer to secret data) into the thread control block would make later runtime decisions secret: fail closed.
func xctEvalTcstore(c XaiCfgMap, args []any) any {
	v := xctOpnd(c, xctLast(args))
	if ((!(v == nil)) && alTruthy(xctStoreTaint(c, v))) {
		return xctViol(c, alCat(xctWhere(c), ": secret store into the thread control block"))
	} else {
		return c
	}
}

// memcpy/memset: a secret length or pointer is a sink; contents flow into the destination regions.
func xctEvalMem(c XaiCfgMap, op string, args []any) any {
	d := xctOpnd(c, nth(0, args))
	sv := xctOpnd(c, nth(1, args))
	n := xctOpnd(c, nth(2, args))
	if (!(alTruthy(xctAllP([]any{d, sv, n})))) {
		return c
	} else {
		c1 := func() any { if (alTruthy(xctS(d)) || alTruthy(xctS(n)) || (alEqual(op, "l.memcpy") && alTruthy(xctS(sv)))) { return xctViol(c, alCat(xctWhere(c), ": secret pointer or length in ", op)) }; return c }()
		s := func() any {
			if alEqual(op, "l.memcpy") {
				rs, _ := xctRgReadLoop(c1, xctBaseIds(sv), nil, nil, true)
				return rs
			} else {
				return xctS(sv)
			}
		}()
		return xctRgWriteLoop(c1, xctBaseIds(d), nil, s, nil)
	}
}

// Name string of a (sym NAME) operand, or nil.
func xctSymName(x any) any {
	if (pairp(x) && alEqual(xavAirId(alHead(x)), "sym") && pairp(alTail(x))) {
		return xavAirId(nth(1, x))
	} else {
		return nil
	}
}

// Call transfer: module functions are analyzed in context, runtime helpers use audited summaries; returns c.
func xctEvalCall(c XaiCfgMap, op string, dsts []any, args []any) any {
	c2, r := xctDoCall(
	c,
	op,
	args,
	func() any { if (dsts == nil) { return "" }; return alHead(alHead(dsts)) }(),
)
	return xctDefDsts(c2, dsts, r)
}

// Shared call logic for call/call.rt/tailcall/tailcall.rt: (values c result) with result nil when it never returns.
// A helper without a CT summary may still write public values through any pointer it reaches (an argument, or one
// stored in memory, such as `rt_b_vec_set`), so it drops every field slot: no exact slot value outlives the call.
func xctDoCall(c XaiCfgMap, op string, args []any, dst string) any {
	name := xctSymName(alHead(args))
	avs := xctOpnds(c, alTail(args))
	where := xctWhere(c)
	if (!alTruthy(xctAllP(avs))) {
		return alValues(c, nil)
	} else if (name == nil) {
		return alValues(xctViol(c, alCat(where, ": indirect call (unaudited control transfer)")), xctTop())
	} else if ((alEqual(op, "call") ||
			alEqual(op, "tailcall") ||
			(alTruthy(alGet(c, "rt-mode")) && (alEqual(op, "call.rt") || alEqual(op, "tailcall.rt")))) &&
		alHas(alGet(c, "fns"), name)) {
		return xctCallFn(c, name, avs)
	} else if alEqual(name, "rt_x64_wr_slow") {
		return alValues(xctViol(
			c,
			alCat(where, ": direct AIR call to MIR-only private leaf rt_x64_wr_slow (fail closed)"),
		), xctTop())
	} else {
		c2, r, handled := xctRtApply(c, name, avs, alCat(alGet(c, "fn"), "@", dst), where)
		if alTruthy(handled) {
			return alValues(c2, r)
		} else if alTruthy(xavListAnyP(
			func(v any) bool {
				return xctReachSecretP(c2, v)
			},
			avs,
		)) {
			return alValues(xctViol(c2, alCat(where, ": call to non-CT-summarized function ", name, " with secret input")), r)
		} else {
			return alValues(xavListFold(
				func(acc XaiCfgMap, id string) XaiCfgMap {
					return xctFldKill(acc, id)
				},
				c2,
				mapKeys(alGet(c2, "fld")),
			), r)
		}
	}
}

// Bind block parameters of bname to the edge arguments and mark the block reached (skipped while an argument is
// not yet computed). A branch fact about a target parameter (a loop header testing its own parameter) describes the
// value being replaced, so it is dropped: only xct-param-nn, judged on the outgoing argument, reaches the parameter.
func xctEdge(c XaiCfgMap, bname string, argforms []any, extra []any) XaiCfgMap {
	b := alGet(alAt(alGet(c, "pf"), 3), bname)
	avs := xctOpnds(c, argforms)
	if (b == nil) {
		return xctViol(c, alCat(xctWhere(c), ": edge to unknown block ", bname))
	} else if (!alTruthy(xctAllP(avs))) {
		return c
	} else if (!(xavListLen(avs) == xavListLen(alAt(b, 1)))) {
		return xctViol(c, alCat(xctWhere(c), ": block argument count mismatch for ", bname))
	} else {
		ps := xavListFold(
			func(acc XctAmap, p any) XctAmap {
				return alNarrow[XctAmap](alPut(acc, p, true))
			},
			map[any]any{},
			alAt(b, 1),
		)
		cx := alPut(c, "facts", xavListFold(
			func(acc XctAmap, n any) XctAmap {
				return alNarrow[XctAmap](alPut(acc, n, true))
			},
			alGet(c, "facts"),
			extra,
		))
		nn := xctParamNn(cx, alAt(b, 1), argforms, avs, nil)
		ex := xavListFold(
			func(acc []any, k string) []any {
				if alTruthy(xctFactRedefP(ps, k)) {
					return acc
				} else {
					return alCons(k, acc)
				}
			},
			nil,
			extra,
		)
		c1 := xctBindParams(xctEdgeFacts(c, bname, append(ex, nn), ps), alAt(b, 1), avs)
		reach := alGet(c1, "reach")
		if alHas(reach, bname) {
			return c1
		} else {
			return alNarrow[XaiCfgMap](alPut(alPut(c1, "reach", alPut(reach, bname, true)), "chg", true))
		}
	}
}

// Target parameters whose edge argument is proven non-negative (by value, fact or bracketing offsets).
func xctParamNn(c XaiCfgMap, ps []any, args []any, avs []any, acc []any) []any {
	if ((ps == nil) || (args == nil)) {
		return acc
	} else {
		return xctParamNn(
			c,
			alTail(ps),
			alTail(args),
			alTail(avs),
			func() any { if alTruthy(xctIdxNnP(c, alHead(args), alHead(avs))) { return alCons(alHead(ps), acc) }; return acc }(),
		)
	}
}

// Flow the current block's non-negativity facts, minus facts about the target's parameters ps (they are rebound), plus
// the edge's extra facts into target bname: the target's entry facts are the intersection over all incoming edges
// (absent = not yet reached).
func xctEdgeFacts(c XaiCfgMap, bname string, extra []any, ps XctAmap) XaiCfgMap {
	kept := xavListFold(
		func(acc XctAmap, k string) XctAmap {
			if alTruthy(xctFactRedefP(ps, k)) {
				return acc
			} else {
				return alNarrow[XctAmap](alPut(acc, k, true))
			}
		},
		map[any]any{},
		mapKeys(alGet(c, "facts")),
	)
	out := xavListFold(
		func(acc XctAmap, n any) XctAmap {
			return alNarrow[XctAmap](alPut(acc, n, true))
		},
		kept,
		extra,
	)
	old := alGet(alGet(c, "bfacts"), bname)
	nf := func() any {
		if (old == nil) {
			return out
		} else {
			return xavListFold(
				func(acc XctAmap, k any) XctAmap {
					if alHas(out, k) {
						return alNarrow[XctAmap](alPut(acc, k, true))
					} else {
						return acc
					}
				},
				map[any]any{},
				mapKeys(old),
			)
		}
	}()
	if ((!(old == nil)) && (xavListLen(mapKeys(old)) == xavListLen(mapKeys(nf)))) {
		return c
	} else {
		return alNarrow[XaiCfgMap](alPut(alPut(c, "bfacts", alPut(alGet(c, "bfacts"), bname, nf)), "chg", true))
	}
}

// Join each argument into its block parameter.
func xctBindParams(c XaiCfgMap, ps []any, avs []any) XaiCfgMap {
	if (ps == nil) {
		return c
	} else {
		return xctBindParams(xctDef(c, alHead(ps), alHead(avs)), alTail(ps), alTail(avs))
	}
}

// True when block bname only materializes constants and returns them (directly or via jumps, depth-bounded):
// a secret branch into such tails only selects the declassified return value.
func xctResultTailP(c XaiCfgMap, bname string, depth int64) bool {
	b := alGet(alAt(alGet(c, "pf"), 3), bname)
	return ((!(b == nil)) &&
		(depth < 4) &&
		alTruthy(xavListAllP(
			func(ins any) bool {
				return alEqual(nth(1, ins), "h.const")
			},
			alAt(b, 2),
		)) &&
		alTruthy(func() any {
			tm := alAt(b, 3)
			if alEqual(nth(1, tm), "ret") {
				return true
			} else if alEqual(nth(1, tm), "jump") {
				return xctResultTailP(c, xavAirId(alHead(nth(2, tm))), alWrap((depth + 1)))
			} else {
				return nil
			}
		}()))
}

// br terminator: a known condition prunes the dead edge; an unknown secret condition is a sink unless the function's
// result is declassified and both targets are pure result-selection tails.
func xctEvalBr(c XaiCfgMap, args []any) XaiCfgMap {
	cv := xctOpnd(c, nth(0, args))
	ok1, r1, _ := xavAirParseBlkRef(nth(1, args))
	ok2, r2, _ := xavAirParseBlkRef(nth(2, args))
	if ((ok1 == nil) || (ok2 == nil)) {
		return xctViol(c, alCat(xctWhere(c), ": malformed br"))
	} else if (cv == nil) {
		return c
	} else {
		d := xctB1Decide(cv)
		sel := alAnd(
			xctDeclassP(c, alGet(c, "fn")),
			func() any {
				return alAnd(xctResultTailP(c, alHead(r1), 0), func() any { return xctResultTailP(c, alHead(r2), 0) })
			},
		)
		c1 := func() any { if ((d < 0) && alTruthy(xctS(cv)) && (!alTruthy(sel))) { return xctViol(c, alCat(xctWhere(c), ": secret branch condition (br ", alStr(nth(0, args)), ")")) }; return c }()
		fs := xctBrFacts(c, nth(0, args))
		c2 := func() any { if (d == 0) { return c1 }; return xctEdge(c1, alHead(r1), alTail(r1), alHead(fs)) }()
		if (d == 1) {
			return c2
		} else {
			return xctEdge(c2, alHead(r2), alTail(r2), alTail(fs))
		}
	}
}

// Extra "ub:" facts back-propagated from a block-local non-wrapping 64-bit shift y = x << 3 when y <= K < 2^16:
// 0 <= x < 2^60 implies 0 <= 8*x = y < 2^16, so 0 <= x < 2^13 < 2^16.
func xctSh3UbFacts(c XaiCfgMap, nm string, va any) []any {
	cdefs := alGet(c, "cdefs")
	sh := alOr(
		alGet(cdefs, alCat("sh3u:", nm)),
		func() any {
			return func() any { if (va == nil) { return nil }; return alGet(cdefs, alCat("sh3u:", va)) }()
		},
	)
	if (sh == nil) {
		return nil
	} else {
		xnm := nth(0, sh)
		xvn := nth(1, sh)
		ov := xctTag0Refine(c, xnm, alGet(alGet(c, "vals"), xnm))
		if ((!(ov == nil)) &&
			(!alTruthy(xctS(ov))) &&
			alTruthy(xctScalarP(ov)) &&
			alTruthy(xctNn(ov)) &&
			alTruthy(xctFx(ov))) {
			if ((!(xvn == nil)) && (!(alEqual(xvn, xnm)))) {
				vv := xctTag0Refine(c, xvn, alGet(alGet(c, "vals"), xvn))
				if ((vv == nil) ||
					((!alTruthy(xctS(vv))) &&
						alTruthy(xctScalarP(vv)) &&
						alTruthy(xctNn(vv)) &&
						alTruthy(xctFx(vv)))) {
					return []any{alCat("ub:", xnm), alCat("ub:", xvn)}
				} else {
					return []any{alCat("ub:", xnm)}
				}
			} else {
				return []any{alCat("ub:", xnm)}
			}
		} else {
			panic("non-exhaustive")
		}
	}
}

// Facts a br on a compare establishes: (then-names . else-names). x <u n or x <=u n with n non-negative proves x
// non-negative on the edge where the comparison holds; a signed public pure-scalar compare x < K or x <= K (or the
// failing edge of x >= K or x > K) against a public scalar K in [0, 2^16) records "ub:x" (plus "ub:orig" when x is a
// block-local non-wrapping 64-bit orig << 3) and the other edge proves x non-negative; the true edge of a tag test
// t == 0 with t = (l.and x (i 7)) in the same block records "t0:x" (x is a tagged fixnum word there).
func xctBrFacts(c XaiCfgMap, condX any) struct{ Head []any; Tail []any } {
	d := func() any { if (symbolp(condX) && (!(condX == nil)) && alHas(alGet(c, "bdefs"), alStr(condX))) { return alGet(alGet(c, "cdefs"), alStr(condX)) }; return nil }()
	if (d == nil) {
		return struct{ Head []any; Tail []any }{Head: nil, Tail: nil}
	} else {
		nm := nth(1, d)
		b := nth(2, d)
		va := nth(3, d)
		a := nth(4, d)
		both := func(pfx string) []any {
			if ((!(va == nil)) && (!(alEqual(va, nm)))) {
				return []any{alCat(pfx, nm), alCat(pfx, va)}
			} else {
				return []any{alCat(pfx, nm)}
			}
		}
		ubs := func() []any {
			return append(both("ub:"), xctSh3UbFacts(c, nm, va))
		}
		ufx := func() []any {
			if ((!alTruthy(xctS(b))) &&
				alTruthy(xctScalarP(b)) &&
				alTruthy(xctFx(b)) &&
				(!alTruthy(xctS(a))) &&
				alTruthy(xctScalarP(a))) {
				return append(both(""), both("fx:"))
			} else {
				return both("")
			}
		}
		if (alEqual(alHead(d), "eq") &&
			alTruthy(xctKnownP(b)) &&
			(xctKo(b) == 0) &&
			alHas(alGet(c, "cdefs"), alCat("t7:", nm))) {
			return struct{ Head []any; Tail []any }{Head: []any{alCat("t0:", alGet(alGet(c, "cdefs"), alCat("t7:", nm)))}, Tail: nil}
		} else if (!alTruthy(xctNn(b))) {
			return struct{ Head []any; Tail []any }{Head: nil, Tail: nil}
		} else if (alEqual(alHead(d), "ult") || alEqual(alHead(d), "ule")) {
			return struct{ Head []any; Tail []any }{Head: ufx(), Tail: nil}
		} else if (alEqual(alHead(d), "uge") || alEqual(alHead(d), "ugt")) {
			return struct{ Head []any; Tail []any }{Head: nil, Tail: ufx()}
		} else if (!((alTruthy(xctKnownP(b)) || alTruthy(xctHz(b))) &&
			(!alTruthy(xctS(b))) &&
			alTruthy(xctScalarP(b)) &&
			(!alTruthy(xctS(a))) &&
			alTruthy(xctScalarP(a)))) {
			return struct{ Head []any; Tail []any }{Head: nil, Tail: nil}
		} else if (alEqual(alHead(d), "lt") || alEqual(alHead(d), "le")) {
			return struct{ Head []any; Tail []any }{Head: ubs(), Tail: both("")}
		} else if (alEqual(alHead(d), "ge") || alEqual(alHead(d), "gt")) {
			return struct{ Head []any; Tail []any }{Head: both(""), Tail: ubs()}
		} else {
			return struct{ Head []any; Tail []any }{Head: nil, Tail: nil}
		}
	}
}

// switch terminator: a secret scrutinee is a sink (jump table index); every arm is reachable.
func xctEvalSwitch(c XaiCfgMap, term any) XaiCfgMap {
	v := xctOpnd(c, nth(0, nth(2, term)))
	ok, tgts, _, err := xavAirTermInfo(term)
	if (ok == nil) {
		return xctViol(c, alCat(xctWhere(c), ": malformed switch: ", err))
	} else if (v == nil) {
		return c
	} else {
		return xavListFold(
			func(acc XaiCfgMap, tg any) XaiCfgMap {
				return xctEdge(acc, alHead(tg), alTail(tg), nil)
			},
			func() any { if alTruthy(xctS(v)) { return xctViol(c, alCat(xctWhere(c), ": secret switch scrutinee (jump table index)")) }; return c }(),
			tgts,
		)
	}
}

// Join a returned value into the function result.
func xctAddRet(c XaiCfgMap, r any) XaiCfgMap {
	if (r == nil) {
		return c
	} else {
		old := alGet(c, "ret")
		nv := xctJoin(old, r)
		if ((!(old == nil)) && alTruthy(xctSameP(old, nv))) {
			return c
		} else {
			return alNarrow[XaiCfgMap](alPut(alPut(c, "ret", nv), "chg", true))
		}
	}
}

// Evaluate a block terminator.
func xctEvalTerm(c XaiCfgMap, term any) XaiCfgMap {
	op := nth(1, term)
	args := nth(2, term)
	if alEqual(op, "jump") {
		return xctEdge(c, xavAirId(alHead(args)), alTail(args), nil)
	} else if alEqual(op, "br") {
		return xctEvalBr(c, args)
	} else if alEqual(op, "switch") {
		return xctEvalSwitch(c, term)
	} else if alEqual(op, "ret") {
		avs := xctOpnds(c, args)
		if alTruthy(xctAllP(avs)) {
			return xctAddRet(
				c,
				func() any {
					if (avs == nil) {
						return xctConst(0)
					} else {
						return xavListFold(
							func(acc any, v any) any {
								return xctJoin(acc, v)
							},
							nil,
							avs,
						)
					}
				}(),
			)
		} else {
			return c
		}
	} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.rt")) {
		c2, r := xctDoCall(
	c,
	func() any { if alEqual(op, "tailcall") { return "call" }; return "call.rt" }(),
	args,
	"tail",
)
		return xctAddRet(c2, r)
	} else if alEqual(op, "trap") {
		if alTruthy(xavListAnyP(
			func(v any) bool {
				return ((!(v == nil)) && alTruthy(xctS(v)))
			},
			xctOpnds(c, alTail(args)),
		)) {
			return xctViol(c, alCat(xctWhere(c), ": secret payload passed to trap"))
		} else {
			return c
		}
	} else if alEqual(op, "unreachable") {
		return c
	} else {
		return xctViol(c, alCat(xctWhere(c), ": unmodeled terminator ", op, " (fail closed)"))
	}
}

// True when fact key k ("x", "ub:x", "t0:x", "fx:x", optionally with an "@+k" offset) is about a value defs redefines.
func xctFactRedefP(defs XctAmap, k string) bool {
	k1 := func() any {
		if (alTruthy(xavStrStartsWithP(k, "ub:")) ||
			alTruthy(xavStrStartsWithP(k, "t0:")) ||
			alTruthy(xavStrStartsWithP(k, "fx:"))) {
			return alSub(k, 3, alLen(k))
		} else {
			return k
		}
	}()
	atI := stringFind(k1, "@+", 0)
	return (alHas(defs, k) || alHas(defs, k1) || ((atI >= 0) && alHas(defs, alSub(k1, 0, atI))))
}

// Evaluate one block: instructions in order with the entry facts minus facts about values the block redefines
// (including "x@+k" offsets of them), then the terminator. Identities are SSA facts, so they persist across blocks.
func xctRunBlock(c XaiCfgMap, b any) XaiCfgMap {
	defs := xavListFold(
		func(acc XctAmap, ins any) XctAmap {
			return xavListFold(
				func(a2 XctAmap, d any) XctAmap {
					return alNarrow[XctAmap](alPut(a2, alHead(d), true))
				},
				acc,
				nth(0, ins),
			)
		},
		map[any]any{},
		alAt(b, 2),
	)
	inf := alMapGetOr(alGet(c, "bfacts"), alAt(b, 0), map[any]any{})
	facts := xavListFold(
		func(acc XctAmap, k string) XctAmap {
			if alTruthy(xctFactRedefP(defs, k)) {
				return acc
			} else {
				return alNarrow[XctAmap](alPut(acc, k, true))
			}
		},
		map[any]any{},
		mapKeys(inf),
	)
	c1 := alPut(alPut(alPut(alPut(c, "blk", alAt(b, 0)), "bdefs", defs), "facts", facts), "cdefs", map[any]any{})
	return xctEvalTerm(
		xavListFold(
			func(acc XaiCfgMap, ins any) XaiCfgMap {
				return xctEvalInst(acc, ins)
			},
			c1,
			alAt(b, 2),
		),
		alAt(b, 3),
	)
}

// One round-robin pass over the reached blocks; a store change also counts as a change.
func xctPass(c XaiCfgMap) XaiCfgMap {
	sv := alMapGetOr(c, "sver", 0)
	c1 := xavListFold(
		func(acc XaiCfgMap, b any) XaiCfgMap {
			if alHas(alGet(acc, "reach"), alAt(b, 0)) {
				return xctRunBlock(acc, b)
			} else {
				return acc
			}
		},
		alPut(c, "chg", nil),
		alAt(alGet(c, "pf"), 2),
	)
	if (sv == alMapGetOr(c1, "sver", 0)) {
		return c1
	} else {
		return alNarrow[XaiCfgMap](alPut(c1, "chg", true))
	}
}

// Iterate passes to the monotone fixpoint (bounded; failing to converge is a violation).
func xctFixLoop(c XaiCfgMap, n int64) XaiCfgMap {
	c1 := xctPass(c)
	if (!(alTruthy(alGet(c1, "chg")))) {
		return c1
	} else if (n > 400) {
		return xctViol(
			alPut(c1, "check", true),
			alCat("[A] ", alGet(c, "fn"), ": taint fixpoint did not converge (fail closed)"),
		)
	} else {
		return xctFixLoop(c1, alWrap((n + 1)))
	}
}

// Keys of the per-function analysis frame saved around nested calls.
func xctFrameKeys() XaiStrList {
	return []any{
		"fn",
		"blk",
		"vals",
		"reach",
		"ret",
		"chg",
		"loc",
		"tys",
		"pf",
		"check",
		"bfacts",
		"facts",
		"bdefs",
		"cdefs",
	}
}

// Copy the frame keys from src into dst.
func xctCopyKeys(dst XaiCfgMap, src XaiCfgMap, ks XaiStrList) XaiCfgMap {
	if (ks == nil) {
		return dst
	} else {
		return xctCopyKeys(alPut(dst, alHead(ks), alGet(src, alHead(ks))), src, alTail(ks))
	}
}

// Analyze parsed function pf for argument values avs to its fixpoint plus one checking pass: (values c ret).
func xctRunFn(c XaiCfgMap, pf any, avs []any) (any, any) {
	entry := alHead(alAt(pf, 2))
	c0 := xctCopyKeys(map[any]any{}, c, xctFrameKeys())
	c1 := alPut(alPut(alPut(alPut(alPut(c, "fn", alAt(pf, 0)), "pf", pf), "ret", nil), "loc", map[any]any{}), "tys", map[any]any{})
	c2 := alPut(alPut(alPut(alPut(c1, "vals", map[any]any{}), "reach", alPut(map[any]any{}, alAt(entry, 0), true)), "check", nil), "bfacts", alPut(map[any]any{}, alAt(entry, 0), map[any]any{}))
	if (!(xavListLen(avs) == xavListLen(alAt(entry, 1)))) {
		return xctCopyKeys(
			xctViol(alPut(c2, "check", true), alCat("[A] ", alAt(pf, 0), ": argument count mismatch")),
			c0,
			xctFrameKeys(),
		), xctTop()
	} else {
		c3 := xctFixLoop(xctBindParams(c2, alAt(entry, 1), avs), 0)
		c4 := xctPass(alPut(c3, "check", true))
		r := alGet(c4, "ret")
		return xctCopyKeys(c4, c0, xctFrameKeys()), r
	}
}

// Parsed record of module function name (cached); an unparsable body yields its error string.
func xctGetParsed(c XaiCfgMap, name string) (any, any) {
	hit := alGet(alGet(c, "pfs"), name)
	if (!(hit == nil)) {
		return c, hit
	} else {
		pf := xctParseFunc(alGet(alGet(c, "fns"), name))
		return alPut(c, "pfs", alPut(alGet(c, "pfs"), name, pf)), pf
	}
}

// Widen call-context arguments (keep only tag bits, and an object position only when it is an exact tag offset 0..7)
// once a function has many contexts, bounding recursion: the widened values range over a finite set.
func xctWiden(v any) any {
	p := xctPo(v)
	r := xctMk(xctS(v), (xctKz(v) & 7), (xctKo(v) & 7), xctHz(v), xctFx(v), xctRs(v), xctSo(v))
	return xctWithPo(
		func() any { if alTruthy(xctNn(v)) { return xctWithNn(r) }; return r }(),
		func() any { if (numberp(p) && (p >= 0) && (p < 8)) { return p }; return nil }(),
	)
}

// Serialize an argument list into a context key suffix.
func xctSerList(avs []any) string {
	return xavListFold(
		func(acc string, v any) string {
			return alCat(acc, ",", xctSer(v))
		},
		"",
		avs,
	)
}

// Interprocedural call of module function name: per-round memoized by context; a context already on the call
// stack (recursion) uses the previous round's summary, and the round loop iterates until summaries are stable.
func xctCallFn(c XaiCfgMap, name string, avs0 []any) any {
	n := alMapGetOr(alGet(c, "nctx"), name, 0)
	avs := func() any {
		if (n >= 16) {
			return reverse(
				xavListFold(
					func(acc []any, v any) []any {
						return alCons(xctWiden(v), acc)
					},
					nil,
					avs0,
				),
			)
		} else {
			return avs0
		}
	}()
	key := alCat(name, "|", xctSerList(avs))
	if (alHas(alGet(c, "rdone"), key) || alHas(alGet(c, "inprog"), key)) {
		return alValues(c, alGet(alGet(c, "memo"), key))
	} else {
		c1, pf := xctGetParsed(
	alPut(alPut(c, "nctx", alPut(alGet(c, "nctx"), name, alWrap((n + 1)))), "inprog", alPut(alGet(c, "inprog"), key, true)),
	name,
)
		if stringp(pf) {
			return alValues(alPut(xctViol(alPut(c1, "check", true), alCat("[A] unparsable AIR-L function ", pf)), "check", alGet(c1, "check")), xctTop())
		} else {
			c2, r := xctRunFn(c1, pf, avs)
			old := alGet(alGet(c2, "memo"), key)
			c3 := func() any { if (alHas(alGet(c2, "memo"), key) && alEqual(xctSer(old), xctSer(r))) { return c2 }; return alPut(c2, "mchg", true) }()
			return alValues(alPut(alPut(alPut(c3, "memo", alPut(alGet(c3, "memo"), key, r)), "rdone", alPut(alGet(c3, "rdone"), key, true)), "inprog", alDel(alGet(c3, "inprog"), key)), r)
		}
	}
}

// Run analysis rounds from the entry until the region store and all call summaries are stable (bounded).
func xctRounds(c XaiCfgMap, name string, avs []any, n int64) XaiCfgMap {
	sv := alMapGetOr(c, "sver", 0)
	c1 := alPut(alPut(alPut(alPut(alPut(alPut(c, "viol", nil), "vseen", map[any]any{}), "rdone", map[any]any{}), "mchg", nil), "inprog", map[any]any{}), "nctx", map[any]any{})
	c2, r := xctCallFn(c1, name, avs)
	if ((!(alTruthy(alGet(c2, "mchg")))) && (sv == alMapGetOr(c2, "sver", 0))) {
		return xctNoretCheck(c2, alCat("[A] ", name), r)
	} else if (n > 40) {
		return alNarrow[XaiCfgMap](alPut(c2, "viol", alCons(alCat("[A] ", name, ": interprocedural taint rounds did not converge (fail closed)"), alGet(c2, "viol"))))
	} else {
		return xctRounds(c2, name, avs, alWrap((n + 1)))
	}
}

// A struct parameter spec whose field list does not match the struct layout makes the struct's own shape checks
// trap on every path, so an entry that never returns under such a spec fails closed instead of passing vacuously.
func xctNoretCheck(c XaiCfgMap, who string, r any) XaiCfgMap {
	if (alTruthy(alGet(c, "sspec")) && (r == nil)) {
		return alNarrow[XaiCfgMap](alPut(c, "viol", alCons(alCat(who, ": never returns under the struct parameter spec (field list does not match the struct layout?) (fail closed)"), alGet(c, "viol"))))
	} else {
		return c
	}
}

// Level A entry point with explicit `rt-mode` (opt-in privileged runtime checking):
// returns `(values ok-p message violations resolved-name)`.
func xctCheckAirOpts(lmod any, want string, idxs []any, ovr XctAmap, declass []any, rtMode bool) (any, any, any, any) {
	ok, fns, names, err := xctIndexFuncs(
	func() any { if pairp(lmod) { return alTail(lmod) }; return nil }(),
	map[any]any{},
	nil,
)
	if (ok == nil) {
		return nil, err, nil, nil
	} else {
		name, rerr := xctResolveName(names, want)
		if (name == nil) {
			return nil, rerr, nil, nil
		} else {
			f := alGet(fns, name)
			kinds := reverse(
				xavListFold(
					func(acc []any, p any) []any {
						return alCons(xctParamKind(p), acc)
					},
					nil,
					nth(2, f),
				),
			)
			bad := xavListAnyP(
				func(i any) bool {
					return (i >= xavListLen(kinds))
				},
				idxs,
			)
			if alTruthy(bad) {
				return nil, alCat(name, ": secret parameter index out of range (arity ", alStr(xavListLen(kinds)), ")"), nil, name
			} else {
				c0, avs := xctEntryArgsLoop(
	alPut(alPut(alPut(xctNewCtx(declass), "rt-mode", rtMode), "fns", fns), "pfs", map[any]any{}),
	kinds,
	0,
	idxs,
	ovr,
	nil,
)
				viols := reverse(alGet(xctRounds(c0, name, avs, 0), "viol"))
				return (viols == nil), func() any { if (viols == nil) { return "OK" }; return alHead(viols) }(), viols, name
			}
		}
	}
}

// Level A entry point: check function want of AIR-L module lmod with secret parameter indices idxs.
// Returns (values ok-p message violations resolved-name).
func xctCheckAir(lmod any, want string, idxs []any, ovr XctAmap, declass []any) any {
	return xctCheckAirOpts(lmod, want, idxs, ovr, declass, nil)
}

