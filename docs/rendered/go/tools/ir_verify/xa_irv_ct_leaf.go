// [Alien pure view (go) | 145 fns, 0 structs | 5 effectful]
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

// Public value with unsigned upper bound ub (-1 = unbounded; bounds past 2^32 widen to unbounded).
func xclPv(ub int64) int64 {
	if ((ub < 0) || (ub > 4294967296)) {
		return 1
	} else {
		return alWrap((1 + alWrap((8 * alWrap((ub + 1))))))
	}
}

// Kind of an abstract value.
func xclK(v int64) int64 {
	return (v & 7)
}

// Upper bound of a public value, -1 when unbounded or not a public scalar.
func xclUb(v int64) int64 {
	if (xclK(v) == 1) {
		return alWrap((alShr(v, 3) - 1))
	} else {
		return -1
	}
}

// Stack pointer value with offset range [lo, hi] (X when out of range).
func xclSpv(lo int64, hi int64) int64 {
	if ((lo < -1000000) || (hi > 1000000) || (lo > hi)) {
		return 4
	} else {
		return alWrap((5 + alWrap((8 * alWrap((alWrap((lo + 2097152)) + alWrap((4194304 * alWrap((hi + 2097152))))))))))
	}
}

// Lowest offset of a stack pointer value.
func xclSplo(v int64) int64 {
	return alWrap(((alShr(v, 3) & 4194303) - 2097152))
}

// Highest offset of a stack pointer value.
func xclSphi(v int64) int64 {
	return alWrap((alShr(v, 25) - 2097152))
}

// True for stack pointer kinds (X or SP).
func xclStkP(v int64) bool {
	return ((xclK(v) == 4) || (xclK(v) == 5))
}

// Smaller / larger of two integers.
func xclMin(a int64, b int64) int64 {
	if (a < b) {
		return a
	} else {
		return b
	}
}

func xclMax(a int64, b int64) int64 {
	if (a > b) {
		return a
	} else {
		return b
	}
}

// Least upper bound of two abstract values.
func xclJoin(a int64, b int64) int64 {
	if (a == b) {
		return a
	} else if ((a == 2) || (b == 2)) {
		return 2
	} else if ((xclK(a) == 5) && (xclK(b) == 5)) {
		return xclSpv(xclMin(xclSplo(a), xclSplo(b)), xclMax(xclSphi(a), xclSphi(b)))
	} else if (alTruthy(xclStkP(a)) || alTruthy(xclStkP(b)) || (a == 7) || (b == 7)) {
		return 4
	} else if (alTruthy(xclGlobalP(a)) && alTruthy(xclGlobalP(b))) {
		return 27
	} else if ((a == 0) || (b == 0) || (xclK(a) == 3) || (xclK(b) == 3)) {
		return 0
	} else if ((xclK(a) == 6) && (xclK(b) == 6)) {
		return 6
	} else if ((a == 14) && (xclK(b) == 1)) {
		return xclJoin(xclPv(1), b)
	} else if ((b == 14) && (xclK(a) == 1)) {
		return xclJoin(a, xclPv(1))
	} else if ((xclK(a) == 1) && (xclK(b) == 1)) {
		if ((xclUb(a) < 0) || (xclUb(b) < 0)) {
			return 1
		} else {
			return xclPv(xclMax(xclUb(a), xclUb(b)))
		}
	} else {
		return 1
	}
}

// Join with widening: a growing stack range becomes X and a growing public bound becomes unbounded.
func xclWiden(old int64, new_2 int64) int64 {
	j := xclJoin(old, new_2)
	if (j == old) {
		return old
	} else if (xclK(j) == 5) {
		return 4
	} else if (xclK(j) == 1) {
		return 1
	} else {
		return j
	}
}

// Result of an arithmetic instruction over value v: stack pointers and wide-pointer upper sentinel (7) become X (4),
// context/global/TCB provenance (`k == 3` or `M = 0`) becomes M (0: loads as secret, forbids secret stores).
func xclNorm(v int64) int64 {
	if (v == 2) {
		return 2
	} else if (alTruthy(xclStkP(v)) || (v == 7)) {
		return 4
	} else if ((v == 0) || (xclK(v) == 3)) {
		return 0
	} else {
		return 1
	}
}

// Value of register key k.
func xclRv(st any, k int64) int64 {
	return alVecRef(alAt(st, 0), k)
}

// State with register key k set to v.
func xclSet(st any, k int64, v int64) any {
	return []any{i64VecSet(alAt(st, 0), k, v), alAt(st, 1)}
}

// Value of frame cell c (never-written cells are secret fail-closed).
func xclCget(st any, c int64) int64 {
	return alNarrow[int64](alMapGetOr(alAt(st, 1), c, 2))
}

// State with frame cell c set to v.
func xclCput(st any, c int64, v int64) any {
	return []any{alAt(st, 0), alPut(alAt(st, 1), c, v)}
}

// Frame cell holding byte offset off (relative to the entry stack pointer).
func xclCkey(off int64) int64 {
	return alShr(alWrap((off + 1048576)), 2)
}

// Byte offset of the first byte of frame cell c.
func xclCoff(c int64) int64 {
	return alWrap((alWrap((c * 4)) - 1048576))
}

// Entry state: every register public, the stack pointer at offset 0, argument registers from `args` (key . value).
// Slots 85 (`gs-tcb-active` = 0) and 86 (`active-catch-idx` = -1) track slow-shim %gs and catch-handler state.
func xclInitSt(spk int64, args any) any {
	st := xclSet([]any{i64VecMake(87, 1), map[any]any{}}, spk, xclSpv(0, 0))
	return xclSet(xclSet(xclSet(xclSet(xclSetArgs(st, args), 81, -1), 84, 0), 85, 0), 86, -1)
}

// State with every (key . value) of args written.
func xclSetArgs(st any, args any) any {
	if (args == nil) {
		return st
	} else {
		return xclSetArgs(xclSet(st, alHead(alHead(args)), alTail(alHead(args))), alTail(args))
	}
}

// Pointwise join (widening when w) of frame cells over keys ks.
// Enforce lattice: public < absent (unwritten -> secret on read) < 2 (secret-written -> must wipe on ret).
func xclCjoinKeys(ks any, acc any, a any, b any, w bool) any {
	if (ks == nil) {
		return acc
	} else {
		c := alHead(ks)
		ha := alHas(a, c)
		hb := alHas(b, c)
		if (alTruthy(ha) && alTruthy(hb)) {
			x := alGet(a, c)
			y := alGet(b, c)
			return xclCjoinKeys(
				alTail(ks),
				alPut(acc, c, func() any { if alTruthy(w) { return xclWiden(x, y) }; return xclJoin(x, y) }()),
				a,
				b,
				w,
			)
		} else if ((alTruthy(ha) && (alGet(a, c) == 2)) || (alTruthy(hb) && (alGet(b, c) == 2))) {
			return xclCjoinKeys(alTail(ks), alPut(acc, c, 2), a, b, w)
		} else {
			return xclCjoinKeys(alTail(ks), acc, a, b, w)
		}
	}
}

// Pointwise join of register keys i..80 into the i64-vec acc.
func xclRjoin(acc any, ra any, rb any, i int64, w bool) any {
	if (i > 80) {
		return acc
	} else {
		x := alVecRef(ra, i)
		y := alVecRef(rb, i)
		v := func() any {
			if (x == y) {
				return x
			} else if alTruthy(w) {
				return xclWiden(x, y)
			} else {
				return xclJoin(x, y)
			}
		}()
		return xclRjoin(
			func() any { if (v == x) { return acc }; return i64VecSet(acc, i, v) }(),
			ra,
			rb,
			alWrap((i + 1)),
			w,
		)
	}
}

// Join of two states (widening when w); the compare tuple (81..83) survives only when all three slots match.
func xclSjoin(a any, b any, w bool) any {
	ra := alAt(a, 0)
	rb := alAt(b, 0)
	r0 := xclRjoin(ra, ra, rb, 0, w)
	cmpOk := ((alVecRef(ra, 81) == alVecRef(rb, 81)) &&
		(alVecRef(ra, 82) == alVecRef(rb, 82)) &&
		(alVecRef(ra, 83) == alVecRef(rb, 83)))
	r1 := func() any { if alTruthy(cmpOk) { return r0 }; return i64VecSet(i64VecSet(i64VecSet(r0, 81, -1), 82, -1), 83, 0) }()
	va := alVecRef(ra, 84)
	vb := alVecRef(rb, 84)
	r2 := func() any { if (va >= vb) { return r1 }; return i64VecSet(r1, 84, vb) }()
	ga := alVecRef(ra, 85)
	gb := alVecRef(rb, 85)
	r3 := i64VecSet(r2, 85, xclMin(ga, gb))
	ca := alVecRef(ra, 86)
	cb := alVecRef(rb, 86)
	r4 := i64VecSet(r3, 86, func() any { if (ca == cb) { return ca }; return -1 }())
	cs := xclCjoinKeys(
		mapKeys(alAt(b, 1)),
		xclCjoinKeys(mapKeys(alAt(a, 1)), map[any]any{}, alAt(a, 1), alAt(b, 1), w),
		alAt(a, 1),
		alAt(b, 1),
		w,
	)
	return []any{r4, cs}
}

// True when register vectors agree on keys i..86.
func xclReq(ra any, rb any, i int64) bool {
	if (i > 86) {
		return true
	} else if (alVecRef(ra, i) == alVecRef(rb, i)) {
		return xclReq(ra, rb, alWrap((i + 1)))
	} else {
		return nil
	}
}

// True when every cell of map a has the same value in b (-1 sentinel keeps absent distinct from public 1).
func xclCeq(ks any, a any, b any) bool {
	if (ks == nil) {
		return true
	} else if (alMapGetOr(a, alHead(ks), -1) == alMapGetOr(b, alHead(ks), -1)) {
		return xclCeq(alTail(ks), a, b)
	} else {
		return nil
	}
}

// State equality.
func xclSeq(a any, b any) bool {
	return (alTruthy(xclReq(alAt(a, 0), alAt(b, 0), 0)) &&
		alTruthy(xclCeq(mapKeys(alAt(a, 1)), alAt(a, 1), alAt(b, 1))) &&
		alTruthy(xclCeq(mapKeys(alAt(b, 1)), alAt(b, 1), alAt(a, 1))))
}

// Classify the address of mem: (vec kind lo hi) with kind 0 = stack bytes [lo, hi] (first-byte offsets), 1 = stack
// at an unknown offset, 2 = context field lo, 3 = public pointer, 4 = pc-relative global, 5 = secret address.
func xclEa(st any, mem any) any {
	b := alAt(mem, 0)
	x := alAt(mem, 1)
	d := alAt(mem, 2)
	bv := func() any { if (b >= 0) { return xclRv(st, b) }; return 1 }()
	xv := func() any { if (x >= 0) { return xclRv(st, x) }; return xclPv(0) }()
	if ((bv == 2) || (xv == 2)) {
		return []any{5, 0, 0}
	} else if ((b == -2) || ((b == -1) && (x == -1))) {
		return []any{4, 0, 0}
	} else if alTruthy(xclStkP(xv)) {
		return []any{1, 0, 0}
	} else if (xclK(bv) == 5) {
		u := xclUb(xv)
		if ((u < 0) || (u > 1000000) || (alWrap((xclSphi(bv) - xclSplo(bv))) > 1000000)) {
			return []any{1, 0, 0}
		} else {
			return []any{
				0,
				alWrap((xclSplo(bv) + d)),
				alWrap((alWrap((xclSphi(bv) + d)) + alWrap((u * alAt(mem, 5))))),
			}
		}
	} else if (bv == 4) {
		return []any{1, 0, 0}
	} else if ((bv == 0) || (xv == 0) || (bv == 43) || ((xclK(bv) == 3) && (x >= 0)) || (xclK(xv) == 3)) {
		return []any{6, 0, 0}
	} else if ((xclK(bv) == 3) && (x < 0)) {
		return []any{2, d, bv}
	} else {
		return []any{3, 0, 0}
	}
}

// Join of cells c..ce starting from acc.
func xclCjoinRange(st any, c int64, ce int64, acc int64) int64 {
	if (c > ce) {
		return acc
	} else {
		return xclCjoinRange(st, alWrap((c + 1)), ce, xclJoin(acc, xclCget(st, c)))
	}
}

// Join of every recorded frame cell starting from acc.
func xclCallJoin(st any, ks any, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		return xclCallJoin(st, alTail(ks), xclJoin(acc, xclCget(st, alHead(ks))))
	}
}

// Value loaded from address class ea with width w (pubm: every public pointer reads public data).
// SP(lo, hi) and C survive only across an exact 4-byte-aligned 8-byte reload whose upper cell holds the
// wide-pointer sentinel 7; all other loads normalize SP -> X and C/7 -> P.
func xclLoad(st any, ea any, w int64, pubm bool) int64 {
	return xclLoadEx(st, ea, w, pubm, 0)
}

// Policy-aware variant of `xcl-load`: enforces exact provenance subkinds for slow trampolines (`pk == 6`) and
// AArch64 TC save/restore helpers (`pk == 7`) without changing HW leaf (`pk 0..3`) behavior (`sub == 3`).
func xclLoadEx(st any, ea any, w int64, pubm bool, pk int64) int64 {
	k := alAt(ea, 0)
	if (k == 0) {
		lo := alAt(ea, 1)
		exact := (lo == alAt(ea, 2))
		al := ((lo & 3) == 0)
		c0 := xclCkey(lo)
		ce := xclCkey(alWrap((alAt(ea, 2) + alWrap((w - 1)))))
		v0 := xclCget(st, c0)
		if (alTruthy(exact) &&
			alTruthy(al) &&
			(w == 8) &&
			((xclK(v0) == 3) || (xclK(v0) == 5) || (xclK(v0) == 6)) &&
			(xclCget(st, alWrap((c0 + 1))) == 7)) {
			return v0
		} else {
			v := xclCjoinRange(st, alWrap((c0 + 1)), ce, v0)
			if (v == 2) {
				return 2
			} else if ((xclK(v) == 1) && (xclUb(v) >= 0)) {
				if (c0 == ce) {
					return v
				} else if (alTruthy(exact) &&
					alTruthy(al) &&
					(w <= 8) &&
					(xclCjoinRange(st, alWrap((c0 + 2)), ce, xclCget(st, alWrap((c0 + 1)))) == xclPv(0))) {
					return v0
				} else {
					return 1
				}
			} else {
				return xclNorm(v)
			}
		}
	} else if (k == 1) {
		return 2
	} else if (k == 2) {
		d := alAt(ea, 1)
		sub := alAt(ea, 2)
		if (sub == 3) {
			return 1
		} else if (sub == 11) {
			if (d == 0) {
				return 11
			} else if (d == 208) {
				return 19
			} else if (d == 344) {
				return alNarrow[int64](alMapGetOr(alAt(st, 1), -1, 1))
			} else if (d == 352) {
				return alNarrow[int64](alMapGetOr(alAt(st, 1), -2, 1))
			} else if (d == 360) {
				return 27
			} else if (d == 70032) {
				return 43
			} else {
				return 1
			}
		} else if (sub == 51) {
			return 1
		} else if alTruthy(xclGlobalP(sub)) {
			return 1
		} else if ((sub == 35) && (pk == 7) && (d >= 0) && (alWrap((d + w)) <= 120)) {
			if (d == 0) {
				return 19
			} else if (d == 48) {
				return 27
			} else {
				return 1
			}
		} else {
			return 2
		}
	} else if ((k == 4) || alTruthy(pubm)) {
		return 1
	} else {
		return 2
	}
}

// Part of a store of v that lands in the cell at byte o: SP(lo, hi), C subkinds, and NZ/EXACT1 stay only on exact
// 4-byte-aligned 8-byte stores (low cell holds v, upper cell holds sentinel 7); bounds below 2^32 stay on the first
// cell with P(0) above; unaligned or mismatched-width stores normalize SP -> X and C/bounds -> P.
func xclCellV(v int64, o int64, lo int64, w int64) int64 {
	k := xclK(v)
	if (k == 6) {
		if ((w == 8) && ((lo & 3) == 0)) {
			if (o == lo) {
				return v
			} else {
				return 7
			}
		} else {
			return 1
		}
	} else if ((k == 3) || (k == 5)) {
		if ((w == 8) && ((lo & 3) == 0)) {
			if (o == lo) {
				return v
			} else {
				return 7
			}
		} else {
			return xclNorm(v)
		}
	} else if ((w > 4) && (!((lo & 3) == 0))) {
		if (v == xclPv(0)) {
			return v
		} else {
			return xclNorm(v)
		}
	} else if ((w <= 4) || (!(k == 1)) || (xclUb(v) < 0)) {
		return v
	} else if (xclUb(v) >= 4294967296) {
		return 1
	} else if (o == lo) {
		return v
	} else {
		return xclPv(0)
	}
}

// Store v over bytes [lo, hi + w): cells fully covered by an exact (lo = hi) store take v; weak stores join into
// already-written cells and record only secrets into previously unwritten cells (preserving unwritten-read secrecy).
func xclCstore(st any, c int64, ce int64, lo int64, end int64, v int64, strong bool) any {
	if (c > ce) {
		return st
	} else {
		o := xclCoff(c)
		full := alAnd(strong, func() any { return ((o >= lo) && (alWrap((o + 4)) <= end)) })
		cv := xclCellV(v, o, lo, alWrap((end - lo)))
		nv := xclNorm(v)
		st1 := func() any {
			if alTruthy(full) {
				return xclCput(st, c, cv)
			} else if alHas(alAt(st, 1), c) {
				return xclCput(st, c, xclJoin(xclCget(st, c), nv))
			} else if (nv == 2) {
				return xclCput(st, c, 2)
			} else {
				return st
			}
		}()
		return xclCstore(st1, alWrap((c + 1)), ce, lo, end, v, strong)
	}
}

// Join v into every frame cell from the stack pointer value sp up to the entry stack pointer and every recorded cell.
func xclSmear(st any, sp int64, v int64) any {
	lo := func() any { if (xclK(sp) == 5) { return xclSplo(sp) }; return 0 }()
	st1 := xclCstore(st, xclCkey(lo), alWrap((xclCkey(0) - 1)), lo, 0, v, nil)
	return xclSmearKeys(st1, mapKeys(alAt(st1, 1)), v)
}

// Join v into every cell of ks.
func xclSmearKeys(st any, ks any, v int64) any {
	if (ks == nil) {
		return st
	} else {
		return xclSmearKeys(xclCput(st, alHead(ks), xclJoin(xclCget(st, alHead(ks)), v)), alTail(ks), v)
	}
}

// Store v of width w at address class ea: (pair state error-or-nil).
func xclStore(st any, ea any, w int64, v int64, sp int64) any {
	return xclStoreEx(st, ea, w, v, sp, 0)
}

// Policy-aware variant of `xcl-store`: slow trampolines (`pk == 6`) may save `SP` (rbp/rsp/x29/sp) into TCB (`k == 2`),
// remembering TCB_TRAP_FP (344) / TCB_TRAP_SP (352) for catch-handler frame reload, and split `st[84]` on exact
// Policy-aware variant of `xcl-store`: enforces strict provenance separation on TCB (`11`), TCB_HI (`51`),
// write-only CATCH_REC (`19`), read-only GLOBAL (`27`), and bounded TC_SAVE_BUF (`35`), clears stale trap FP/SP
// (`-1`/`-2`) on non-SP stores, and splits `st[84]` ONLY on exact literal `EXACT1 (14)` (never `P(1)`).
func xclStoreEx(st any, ea any, w int64, v int64, sp int64, pk int64) any {
	k := alAt(ea, 0)
	vk := xclK(v)
	if (k == 0) {
		lo := alAt(ea, 1)
		end := alWrap((alAt(ea, 2) + w))
		if (end > 0) {
			return alCons(st, "stack store above the entry stack pointer")
		} else {
			exact := (lo == alAt(ea, 2))
			isFlag1 := alAnd(
				(pk == 6),
				func() any {
					return alAnd(exact, func() any { return ((w == 8) && (v == 14) && (xclRv(st, 84) == 0)) })
				},
			)
			st1 := xclCstore(st, xclCkey(lo), xclCkey(alWrap((end - 1))), lo, end, v, exact)
			return alCons(func() any { if alTruthy(isFlag1) { return xclSet(st1, 84, 2) }; return st1 }(), nil)
		}
	} else if (k == 1) {
		return alCons(xclSmear(st, sp, v), func() any { if (v == 2) { return "secret stored to the stack at an unbounded offset" }; return nil }())
	} else if ((k == 2) && (!(alAt(ea, 2) == 3))) {
		d := alAt(ea, 1)
		sub := alAt(ea, 2)
		pubSc := ((vk == 1) || (vk == 6))
		if (v == 2) {
			return alCons(st, "secret stored into TCB/context memory")
		} else if (sub == 11) {
			if (d == 0) {
				return alCons(st, "TCB self-pointer [TCB+0] is read-only")
			} else if (d == 208) {
				if ((v == 19) || (v == xclPv(0))) {
					return alCons(st, nil)
				} else {
					return alCons(st, "invalid non-CATCH_REC value stored to TCB catch-stack head [TCB+208]")
				}
			} else if ((d == 344) || (d == 352)) {
				ck := func() any { if (d == 344) { return -1 }; return -2 }()
				if ((w == 8) && (vk == 5)) {
					return alCons(xclCput(st, ck, v), nil)
				} else if alTruthy(pubSc) {
					return alCons(xclCput(st, ck, 1), nil)
				} else {
					return alCons(st, "invalid value stored to TCB trap FP/SP")
				}
			} else if (d == 360) {
				if alTruthy(xclGlobalP(v)) {
					ci := xclGlobalCi(v)
					return alCons(func() any { if (ci >= 0) { return xclSet(st, 86, ci) }; return st }(), nil)
				} else if alTruthy(pubSc) {
					return alCons(st, nil)
				} else {
					return alCons(st, "invalid value stored to TCB trap IP [TCB+360]")
				}
			} else if (d == 70032) {
				if ((v == 43) || alTruthy(pubSc)) {
					return alCons(st, nil)
				} else {
					return alCons(st, "invalid value stored to TCB saved gs_base")
				}
			} else if alTruthy(pubSc) {
				return alCons(st, nil)
			} else {
				return alCons(st, "pointer/SP value stored to scalar TCB slot")
			}
		} else if (sub == 51) {
			if alTruthy(pubSc) {
				return alCons(st, nil)
			} else {
				return alCons(st, "non-scalar value stored to shifted TCB slot")
			}
		} else if (sub == 19) {
			if ((d == 0) && ((v == 19) || (v == xclPv(0)))) {
				return alCons(st, nil)
			} else if (((d == 8) || (d == 16)) && (vk == 5)) {
				return alCons(st, nil)
			} else if ((d == 24) && alTruthy(xclGlobalP(v))) {
				return alCons(st, nil)
			} else {
				return alCons(st, "invalid offset or value stored to CATCH_REC")
			}
		} else if ((sub == 35) && (pk == 7)) {
			if ((d < 0) || (alWrap((d + w)) > 120)) {
				return alCons(st, "TC save buffer store outside [0, 120)")
			} else if ((d == 0) && ((v == 19) || alTruthy(pubSc))) {
				return alCons(st, nil)
			} else if ((d == 48) && (alTruthy(xclGlobalP(v)) || alTruthy(pubSc))) {
				return alCons(st, nil)
			} else if alTruthy(pubSc) {
				return alCons(st, nil)
			} else {
				return alCons(st, "invalid value stored to TC save buffer")
			}
		} else if alTruthy(xclGlobalP(sub)) {
			return alCons(st, "plain store to GLOBAL memory forbidden")
		} else {
			return alCons(st, "store through disallowed context subkind")
		}
	} else if alTruthy(xclStkP(v)) {
		return alCons(st, "stack pointer stored outside the frame")
	} else if ((v == 2) && (k == 2)) {
		return alCons(st, "secret stored into the public context struct")
	} else if ((v == 2) && (k == 4)) {
		return alCons(st, "secret stored to pc-relative global memory")
	} else if ((v == 2) && (k == 6)) {
		return alCons(st, "secret stored through a pointer that may alias context or global memory")
	} else if (((vk == 3) || (v == 0)) && ((k == 2) || (k == 4) || (k == 6))) {
		return alCons(st, "context/global pointer stored into public-read memory")
	} else if (k == 5) {
		return alCons(st, "secret-indexed memory access")
	} else {
		return alCons(st, nil)
	}
}

// Join of the values of register keys ks starting from acc (-1 = no value yet).
func xclJkeys(st any, ks any, acc int64) int64 {
	if (ks == nil) {
		return acc
	} else {
		return xclJkeys(
			st,
			alTail(ks),
			func() any {
				v := xclRv(st, alHead(ks))
				if (acc == -1) {
					return v
				} else {
					return xclJoin(acc, v)
				}
			}(),
		)
	}
}

// Write v to every key of ks (the flags key fk records only public/secret) and refresh the compare slots.
func xclWkeys(st any, ks any, v int64, fk int64) any {
	if (ks == nil) {
		return st
	} else {
		k := alHead(ks)
		st1 := xclSet(
			st,
			k,
			func() any { if (k == fk) { return func() any { if (v == 2) { return 2 }; return 1 }() }; return v }(),
		)
		a := xclRv(st1, 81)
		return xclWkeys(
			func() any { if ((a >= 0) && (!(k == fk)) && ((k == a) || (k == xclRv(st1, 82)))) { return xclSet(st1, 81, -1) }; return st1 }(),
			alTail(ks),
			v,
			fk,
		)
	}
}

// Record the compare facts of ins (a b imm) or clear them when ins writes the flags without a compare.
func xclCmpSlots(st any, ins any, fk int64) any {
	c := alAt(ins, 10)
	if (!(c == nil)) {
		return xclSet(xclSet(xclSet(st, 81, alAt(c, 0)), 82, alAt(c, 1)), 83, alAt(c, 2))
	} else if alTruthy(member(fk, alAt(ins, 2))) {
		return xclSet(st, 81, -1)
	} else {
		return st
	}
}

// Finish an instruction: write v to its destinations, zero its zero-destinations, store to memory when it writes
// memory, refresh compare facts. Returns (pair state errors).
func xclFinish(st any, ins any, v int64, av any, errs any) any {
	fk := alAt(av, 1)
	pk := func() any { if (alLen(av) > 4) { return alAt(alAt(av, 4), 0) }; return 0 }()
	st1 := xclWkeys(st, alAt(ins, 2), v, fk)
	st2 := xclWkeys(
		st1,
		func() any { if (alAt(ins, 8) == nil) { return nil }; return alAt(ins, 8) }(),
		1,
		fk,
	)
	mem := alAt(ins, 4)
	r := func() any { if ((!(mem == nil)) && (alAt(mem, 4) >= 2)) { return xclStoreEx(st2, xclEa(st, mem), alAt(mem, 3), v, xclRv(st, alAt(av, 0)), pk) }; return alCons(st2, nil) }()
	return alCons(xclCmpSlots(alHead(r), ins, fk), func() any { if (alTail(r) == nil) { return errs }; return alCons(alTail(r), errs) }())
}

// Value read through the load operand of ins (or `none` when it has none), failing closed on secret-indexed
// addresses and (for secret-bearing leaves, pubm=nil) stack loads at or above the entry stack pointer
// (except exact incoming caller stack-arg slots on 12-arg AEAD C-ABI shims).
func xclMload(st any, ins any, pubm bool) struct{ Head int64; Tail any } {
	return xclMloadEx(st, ins, pubm, nil, "")
}

// Policy-aware variant of `xcl-mload`.
func xclMloadEx(st any, ins any, pubm bool, pol any, arch string) struct{ Head int64; Tail any } {
	mem := alAt(ins, 4)
	if ((mem == nil) || (alAt(mem, 4) == 2)) {
		return struct{ Head int64; Tail any }{Head: -1, Tail: nil}
	} else {
		ea := xclEa(st, mem)
		pk := func() any { if (pol == nil) { return 0 }; return alAt(pol, 0) }()
		if (alAt(ea, 0) == 5) {
			return struct{ Head int64; Tail any }{Head: 2, Tail: "secret-indexed memory access"}
		} else if ((alAt(ea, 0) == 2) && (alAt(ea, 2) == 19) && (!(alAt(mem, 4) == 0))) {
			return struct{ Head int64; Tail any }{Head: 2, Tail: "load from write-only CATCH_REC"}
		} else if ((alAt(ea, 0) == 2) &&
			(alAt(ea, 2) == 35) &&
			((!(pk == 7)) || (alAt(ea, 1) < 0) || (alWrap((alAt(ea, 1) + alAt(mem, 3))) > 120))) {
			return struct{ Head int64; Tail any }{Head: 2, Tail: "TC save buffer load outside [0, 120)"}
		} else if ((!alTruthy(pubm)) && (alAt(ea, 0) == 0) && (alWrap((alAt(ea, 2) + alAt(mem, 3))) > 0)) {
			if ((!(pol == nil)) &&
				(alAt(ea, 1) == alAt(ea, 2)) &&
				alTruthy(xclShimStackArgOkP(arch, pol, alAt(ea, 1), alWrap((alAt(ea, 2) + alAt(mem, 3)))))) {
				return struct{ Head int64; Tail any }{Head: 1, Tail: nil}
			} else {
				return struct{ Head int64; Tail any }{Head: 2, Tail: "stack load above the entry stack pointer"}
			}
		} else {
			return struct{ Head int64; Tail any }{Head: func() any { if alTruthy(pubm) { return 1 }; return xclLoadEx(st, ea, alAt(mem, 3), pubm, pk) }(), Tail: nil}
		}
	}
}

// Store-address check for stores whose value is computed later: a secret base/index is an error.
func xclSaddrErr(st any, ins any) any {
	mem := alAt(ins, 4)
	if ((!(mem == nil)) && (alAt(mem, 4) == 2) && (alAt(xclEa(st, mem), 0) == 5)) {
		return "secret-indexed memory access"
	} else {
		return nil
	}
}

// Value of an add-immediate: stack offsets shift, context/global pointers downgrade to M (0) for HW leaves
// (or stay C for slow trampolines/TC helpers `pk >= 6` so TCB+imm accesses remain classified as TCB).
func xclAddiV(v int64, imm int64) int64 {
	return xclAddiVEx(v, imm, 0)
}

// Policy-aware variant of `xcl-addi-v` with strict provenance transitions for TCB/CATCH_REC/GLOBAL/TCB_HI.
func xclAddiVEx(v int64, imm int64, pk int64) int64 {
	if (xclK(v) == 5) {
		return xclSpv(alWrap((xclSplo(v) + imm)), alWrap((xclSphi(v) + imm)))
	} else if (v == 2) {
		return 2
	} else if alTruthy(xclStkP(v)) {
		return 4
	} else if ((pk >= 6) && (v == 11)) {
		if ((imm == 8704) || (imm == 66624)) {
			return 19
		} else if (imm >= 4096) {
			return 51
		} else {
			return 0
		}
	} else if ((pk == 6) && (v == 51)) {
		if ((imm == 512) || (imm == 1088)) {
			return 19
		} else if (imm >= 0) {
			return 51
		} else {
			return 0
		}
	} else if ((pk == 6) && (v == 19) && (imm == 32)) {
		return 19
	} else if ((pk >= 4) && alTruthy(xclGlobalP(v)) && (imm >= 0) && (imm < 4096)) {
		return v
	} else if ((xclK(v) == 3) || (v == 0)) {
		return 0
	} else if ((imm >= 0) && (xclUb(v) >= 0)) {
		return xclPv(alWrap((xclUb(v) + imm)))
	} else {
		return 1
	}
}

// Value of a register add a + b: a stack pointer plus a bounded public index widens its range.
func xclAdd2V(a int64, b int64) int64 {
	if ((a == 2) || (b == 2)) {
		return 2
	} else if ((xclK(a) == 5) && (xclUb(b) >= 0)) {
		return xclSpv(xclSplo(a), alWrap((xclSphi(a) + xclUb(b))))
	} else if ((xclK(b) == 5) && (xclUb(a) >= 0)) {
		return xclSpv(xclSplo(b), alWrap((xclSphi(b) + xclUb(a))))
	} else if ((xclUb(a) >= 0) && (xclUb(b) >= 0)) {
		return xclPv(alWrap((xclUb(a) + xclUb(b))))
	} else {
		return xclNorm(xclJoin(a, b))
	}
}

// Value of `lea` of mem (materialized RIP-relative or context-derived addresses become M = 0 via xcl-norm/join;
// for shims `pk >= 4`, RIP-relative becomes GLOBAL (27), and `[TCB + 0x2200/0x10440]` / `[CATCH_REC + 32]` become CATCH_REC (19)).
func xclLeaV(st any, mem any) int64 {
	return xclLeaVEx(st, mem, 0)
}

// Policy-aware variant of `xcl-lea-v`.
func xclLeaVEx(st any, mem any, pk int64) int64 {
	b := alAt(mem, 0)
	x := alAt(mem, 1)
	d := alAt(mem, 2)
	bv := func() any { if (b >= 0) { return xclRv(st, b) }; return 1 }()
	xv := func() any { if (x >= 0) { return xclRv(st, x) }; return xclPv(0) }()
	if ((bv == 2) || (xv == 2)) {
		return 2
	} else if ((pk >= 4) && (b == -2)) {
		return 27
	} else if (b == -2) {
		return 0
	} else if ((pk == 6) && (bv == 11) && (x < 0)) {
		if ((d == 8704) || (d == 66624)) {
			return 19
		} else if (d >= 4096) {
			return 51
		} else {
			return 0
		}
	} else if ((pk == 6) && (bv == 19) && (x < 0) && (d == 32)) {
		return 19
	} else if ((xclK(bv) == 5) && (xclUb(xv) >= 0)) {
		return xclSpv(
			alWrap((xclSplo(bv) + d)),
			alWrap((alWrap((xclSphi(bv) + d)) + alWrap((xclUb(xv) * alAt(mem, 5))))),
		)
	} else {
		return xclNorm(xclJoin(bv, xv))
	}
}

// Push/pop/stos transfer: (pair state errors).
func xclStepStack(st any, ins any, op int64, av any) any {
	spk := alAt(av, 0)
	sp := xclRv(st, spk)
	if ((op < 10) && (!((xclK(sp) == 5) && (xclSplo(sp) == xclSphi(sp))))) {
		return alCons(st, []any{"push/pop with an untracked stack pointer"})
	} else if (op == 8) {
		o := alWrap((xclSplo(sp) - 8))
		return xclFinish(
			xclSet(st, spk, xclSpv(o, o)),
			[]any{0, 0, nil, nil, []any{spk, -1, 0, 8, 2, 1}, -1, "", nil, nil, 0, nil, 0},
			xclRv(st, alHead(alAt(ins, 3))),
			av,
			nil,
		)
	} else if (op == 9) {
		o := xclSplo(sp)
		return alCons(xclSet(
			xclSet(
				xclSet(st, spk, xclSpv(alWrap((o + 8)), alWrap((o + 8)))),
				alHead(alAt(ins, 2)),
				xclLoad(st, []any{0, o, o}, 8, nil),
			),
			81,
			-1,
		), nil)
	} else {
		dv := xclRv(st, 7)
		cv := xclRv(st, 1)
		if ((dv == 2) || (cv == 2)) {
			return alCons(st, []any{"secret-indexed memory access"})
		} else {
			r := xclStore(
				st,
				func() any {
					if alTruthy(xclStkP(dv)) {
						return []any{1, 0, 0}
					} else if (dv == 0) {
						return []any{6, 0, 0}
					} else if (dv == 3) {
						return []any{2, 0, 0}
					} else {
						return []any{3, 0, 0}
					}
				}(),
				1,
				xclRv(st, 0),
				xclRv(st, spk),
			)
			return alCons(xclSet(xclSet(xclSet(alHead(r), 7, xclNorm(dv)), 1, xclPv(0)), 81, -1), func() any { if (alTail(r) == nil) { return nil }; return []any{alTail(r)} }())
		}
	}
}

// AArch64 has no red zone: tracked stack accesses must fit in the currently allocated frame
// (except exact incoming caller stack-arg reads on 12-arg AEAD C-ABI shims).
func xclA64FrameErr(st any, ins any, av any) any {
	mem := alAt(ins, 4)
	if ((mem == nil) || (!(alAt(av, 0) == 31))) {
		return nil
	} else {
		ea := xclEa(st, mem)
		k := alAt(ea, 0)
		sp := xclRv(st, 31)
		pol := func() any { if (alLen(av) > 4) { return alAt(av, 4) }; return nil }()
		if (k == 1) {
			return "unbounded offset in AArch64 stack access"
		} else if ((k == 0) &&
			(alAt(mem, 4) == 1) &&
			(!(pol == nil)) &&
			(alAt(ea, 1) == alAt(ea, 2)) &&
			alTruthy(xclShimStackArgOkP("aarch64", pol, alAt(ea, 1), alWrap((alAt(ea, 2) + alAt(mem, 3)))))) {
			return nil
		} else if ((k == 0) &&
			((!(xclK(sp) == 5)) ||
				(alAt(ea, 1) < xclSphi(sp)) ||
				(alWrap((alAt(ea, 2) + alAt(mem, 3))) > 0))) {
			return "stack access outside the allocated frame"
		} else {
			return nil
		}
	}
}

// Transfer of one non-branch instruction under arch info av (vec spk fk vkeys pubm [pol arch]): (pair state errors).
func xclStep(st any, ins any, av any) any {
	op := alAt(ins, 1)
	fk := alAt(av, 1)
	pubm := alAt(av, 3)
	pol := func() any { if (alLen(av) > 4) { return alAt(av, 4) }; return nil }()
	pk := func() any { if (pol == nil) { return 0 }; return alAt(pol, 0) }()
	arch := func() any { if (alLen(av) > 5) { return alAt(av, 5) }; return "" }()
	ml := xclMloadEx(st, ins, pubm, pol, arch)
	lv := alHead(ml)
	tcErr := xclShimTcRegErr(arch, pk, ins)
	err := alOr(
		tcErr,
		func() any {
			return alOr(
				xclA64FrameErr(st, ins, av),
				func() any {
					return alOr(alTail(ml), func() any { return xclSaddrErr(st, ins) })
				},
			)
		},
	)
	e0 := func() any { if (err == nil) { return nil }; return []any{err} }()
	sv := xclJkeys(st, alAt(ins, 3), func() any { if (lv == -1) { return -1 }; return lv }())
	gv := func() any { if (sv == -1) { return 1 }; return sv }()
	if (op == 14) {
		return alCons(st, nil)
	} else if (op >= 8) {
		if (op <= 10) {
			return xclStepStack(st, ins, op, av)
		} else if (op == 11) {
			return xclFinish(st, ins, xclAddiVEx(xclRv(st, alHead(alAt(ins, 3))), alAt(ins, 9), pk), av, e0)
		} else if (op == 12) {
			lv_2 := xclLeaVEx(st, alAt(ins, 4), pk)
			return xclFinish(
				st,
				ins,
				func() any { if (alAt(ins, 3) == nil) { return lv_2 }; return xclJoin(xclJkeys(st, alAt(ins, 3), -1), lv_2) }(),
				av,
				e0,
			)
		} else if (op == 13) {
			return xclFinish(
				st,
				ins,
				xclNorm(gv),
				av,
				func() any { if (gv == 2) { return alCons("bit scan of a secret operand", e0) }; return e0 }(),
			)
		} else if (op == 16) {
			return xclFinish(
				st,
				ins,
				func() any { if (xclK(gv) == 1) { return xclPv(alAt(ins, 9)) }; return xclNorm(gv) }(),
				av,
				e0,
			)
		} else if (op == 17) {
			return xclFinish(
				st,
				ins,
				xclNorm(gv),
				av,
				func() any { if (xclRv(st, alAt(ins, 9)) == 2) { return alCons("secret variable shift count", e0) }; return e0 }(),
			)
		} else {
			return xclFinish(
				st,
				ins,
				xclAdd2V(xclRv(st, alHead(alAt(ins, 3))), xclRv(st, nth(1, alAt(ins, 3)))),
				av,
				e0,
			)
		}
	} else if (op == 2) {
		return xclFinish(
			st,
			ins,
			func() any { if ((pk == 6) && (alAt(ins, 9) == 1)) { return 14 }; return xclPv(alAt(ins, 9)) }(),
			av,
			e0,
		)
	} else if (op == 1) {
		return xclFinish(
			st,
			ins,
			func() any {
				v := func() any { if (lv == -1) { return xclRv(st, alHead(alAt(ins, 3))) }; return lv }()
				if ((xclK(v) == 6) && (!(pk == 6))) {
					return 1
				} else {
					return v
				}
			}(),
			av,
			e0,
		)
	} else {
		return xclFinish(st, ins, xclNorm(gv), av, e0)
	}
}

// Refine the last unsigned compare a < b / a <= b on a branch edge (taken = t): class 1 jb/lo, 2 jae/hs, 3 jbe/ls,
// 4 ja/hi.
func xclRefine(st any, ins any, taken bool) any {
	cls := alAt(ins, 9)
	a := xclRv(st, 81)
	lt := func() any { if alTruthy(taken) { return (cls == 1) }; return (cls == 2) }()
	le := func() any { if alTruthy(taken) { return (cls == 3) }; return (cls == 4) }()
	if ((a < 0) || (!(alTruthy(lt) || alTruthy(le))) || (!(xclK(xclRv(st, a)) == 1))) {
		return st
	} else {
		b := xclRv(st, 82)
		bound := func() any { if (b < 0) { return xclRv(st, 83) }; return xclUb(xclRv(st, b)) }()
		nb := func() any { if alTruthy(lt) { return alWrap((bound - 1)) }; return bound }()
		ua := xclUb(xclRv(st, a))
		if (bound < 0) {
			return st
		} else {
			return xclSet(
				st,
				a,
				xclPv(func() any { if (ua < 0) { return xclMax(nb, 0) }; return xclMin(ua, xclMax(nb, 0)) }()),
			)
		}
	}
}

// Record error msg at instruction i under category key k: a later message of the same instruction and category
// (from a larger fixpoint state) replaces the earlier one.
func xclErrK(cx any, i int64, k string, msg string) any {
	ins := alGet(alGet(cx, "ins"), i)
	key := alCat(alStr(i), ":", k)
	m := alCat("+0x", xclHex(func() any { if (ins == nil) { return alGet(cx, "size") }; return alAt(ins, 11) }()), func() any { if (ins == nil) { return "" }; return alCat(" ", alAt(ins, 6)) }(), ": ", msg)
	if alHas(alGet(cx, "eset"), key) {
		return alPut(cx, "eset", alPut(alGet(cx, "eset"), key, m))
	} else {
		return alPut(alPut(cx, "eset", alPut(alGet(cx, "eset"), key, m)), "errs", alCons(key, alGet(cx, "errs")))
	}
}

// Record error msg at instruction i (deduplicated by message).
func xclErr(cx any, i int64, msg string) any {
	return xclErrK(cx, i, msg, msg)
}

// Record every message of errs at instruction i.
func xclErrs(cx any, i int64, errs any) any {
	if (errs == nil) {
		return cx
	} else {
		return xclErrs(xclErr(cx, i, alHead(errs)), i, alTail(errs))
	}
}

// Join st into the state of leader j0 with st's verdict count (widening after 64 visits) and queue that key when it
// changed; a nil st (infeasible edge) is dropped.
func xclProp(cx any, j0 int64, st any) any {
	if (st == nil) {
		return cx
	} else {
		j := alWrap((alWrap((j0 * 8)) + xclRv(st, 84)))
		sts := alGet(cx, "st")
		old := alGet(sts, j)
		vis := alWrap((1 + alMapGetOr(alGet(cx, "vis"), j, 0)))
		cx1 := alPut(cx, "vis", alPut(alGet(cx, "vis"), j, vis))
		if (old == nil) {
			return alPut(alPut(cx1, "st", alPut(sts, j, st)), "wl", alCons(j, alGet(cx1, "wl")))
		} else {
			nw := xclSjoin(old, st, (vis > 64))
			if alTruthy(xclSeq(nw, old)) {
				return cx1
			} else {
				return alPut(alPut(cx1, "st", alPut(sts, j, nw)), "wl", alCons(j, alGet(cx1, "wl")))
			}
		}
	}
}

// Check that no branch can enter a verdict sequence after its first instruction.
func xclVerdictLinear(lo int64, hi int64, leaders any) any {
	return alOr(
		(lo > hi),
		func() any {
			return alAnd(
				(!(alHas(leaders, lo))),
				func() any {
					return xclVerdictLinear(alWrap((lo + 1)), hi, leaders)
				},
			)
		},
	)
}

// The AArch64 ChaCha verdict must test both tag words from ctx+56. Pin the contiguous six-word sequence
// (tag pointer load, two tag loads, two XORs, ORR); the only variable encoding is the CBZ target.
func xclCcVerdict(cx any, i int64, ins any, st any, key int64) any {
	sig := alGet(cx, "cc-verdict")
	off := alWrap((alAt(ins, 11) - 24))
	return alOr(
		(sig == nil),
		func() any {
			return alAnd(
				(off >= 0),
				func() any {
					return alAnd(
						(key == 8),
						func() any {
							return alAnd(
								(alAt(ins, 9) == 10),
								func() any {
									return alAnd(
										(xclRv(st, 15) == 3),
										func() any {
											return alAnd(
												xclVerdictLinear(alWrap((i - 5)), i, alGet(cx, "lead")),
												func() any {
													return stringEqAt(alGet(cx, "code"), alWrap((alGet(cx, "base") + off)), sig)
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

// Check that a conditional branch tests public data, or directly tests a declared OR fold / vptest verdict.
// Both x86-64 (jz/jnz only) and AArch64 (cbz/cbnz only) require a zero test with no edge bypassing the fold.
func xclCondChk(cx any, i int64, ins any, st any, prev any) any {
	fk := alAt(alGet(cx, "av"), 1)
	key := func() any { if (alAt(ins, 1) == 3) { return fk }; return alHead(alAt(ins, 3)) }()
	if (!(xclRv(st, key) == 2)) {
		return alCons(cx, nil)
	} else if ((!(prev == nil)) &&
		alTruthy(alAt(prev, 7)) &&
		alTruthy(member(key, alAt(prev, 2))) &&
		(alAt(alGet(cx, "pol"), 1) > 0) &&
		alTruthy(func() any {
			if alEqual(alGet(cx, "arch"), "aarch64") {
				return alAnd(
					member(alAt(ins, 9), []any{10, 11}),
					func() any {
						return (!(alHas(alGet(cx, "lead"), i)))
					},
				)
			} else {
				return alAnd(member(alAt(ins, 9), []any{5, 6}), func() any { return (!(alHas(alGet(cx, "lead"), i))) })
			}
		}()) &&
		alTruthy(xclCcVerdict(cx, i, ins, st, key))) {
		return alCons(alPut(cx, "vd", alPut(alGet(cx, "vd"), i, true)), true)
	} else {
		return alCons(xclErr(cx, i, "conditional branch on secret data"), nil)
	}
}

// Conditional branch at i: count a verdict on this path (failing when one path takes more than the declared number,
// e.g. a verdict inside an early-exit compare loop), then propagate both refined edges (or check external shim edge).
func xclWalkCbr(cx any, i int64, ins any, st any, prev any) any {
	r := xclCondChk(cx, i, ins, st, prev)
	cx1 := alHead(r)
	st1 := func() any { if alTruthy(alTail(r)) { return xclSet(st, 84, alWrap((1 + xclRv(st, 84)))) }; return st }()
	mx := alAt(alGet(cx, "pol"), 1)
	tgt := alAt(ins, 5)
	if (alTruthy(alTail(r)) && (xclRv(st1, 84) > mx)) {
		return xclErr(
			cx1,
			i,
			alCat("verdict branch inside a loop or taken more than the declared ", alStr(mx), " time(s) on one path"),
		)
	} else {
		stT := xclZref(xclRefine(st1, ins, true), ins, true)
		stF := xclZref(xclRefine(st1, ins, nil), ins, nil)
		cx2 := func() any {
			if (tgt == -2) {
				if (stT == nil) {
					return cx1
				} else {
					return xclRetExt(cx1, i, stT)
				}
			} else if (tgt == -3) {
				return cx1
			} else {
				return xclProp(cx1, tgt, stT)
			}
		}()
		return xclProp(cx2, alWrap((i + 1)), stF)
	}
}

// Zero/nonzero refinement of a public register on a cbz/cbnz edge (slot 9: 10..13) or x86-64 `test r, r; je/jne`
// edge (slot 9: 5 je, 6 jne with compare slot `st[83] == -2`): nil when the edge is infeasible.
func xclZref(st any, ins any, taken bool) any {
	cls := alAt(ins, 9)
	if (((cls == 5) || (cls == 6)) &&
		(xclRv(st, 81) >= 0) &&
		(xclRv(st, 82) == -1) &&
		(xclRv(st, 83) == -2)) {
		r := xclRv(st, 81)
		v := xclRv(st, r)
		zero := func() any { if (cls == 5) { return taken }; return (!alTruthy(taken)) }()
		if (alTruthy(zero) && (xclK(v) == 6)) {
			return nil
		} else if ((!alTruthy(zero)) && (xclUb(v) == 0)) {
			return nil
		} else {
			return st
		}
	} else if ((cls < 10) || (cls > 13)) {
		return st
	} else {
		r := alHead(alAt(ins, 3))
		v := xclRv(st, r)
		zero := func() any { if ((cls & 1) == 0) { return taken }; return (!alTruthy(taken)) }()
		if (alTruthy(zero) && (cls >= 12)) {
			return st
		} else if (alTruthy(zero) && (xclK(v) == 6)) {
			return nil
		} else if (alTruthy(zero) && (xclK(v) == 1)) {
			return xclSet(st, r, xclPv(0))
		} else if alTruthy(zero) {
			return st
		} else if (xclUb(v) == 0) {
			return nil
		} else if (v == 1) {
			return xclSet(st, r, 6)
		} else {
			return st
		}
	}
}

// Register name of key k for diagnostics.
func xclKname(cx any, k int64) string {
	if alEqual(alGet(cx, "arch"), "aarch64") {
		if (k >= 32) {
			return alCat("v", alStr(alWrap((k - 32))))
		} else {
			return alCat("x", alStr(k))
		}
	} else if (k < 16) {
		return alCat("r", alStr(k))
	} else if (k < 48) {
		return alCat("xmm", alStr(alWrap((k - 16))))
	} else {
		return alCat("ymm", alStr(alWrap((k - 48))), ".hi")
	}
}

// Secret-holding keys among ks.
func xclSecKeys(st any, ks any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		return xclSecKeys(
			st,
			alTail(ks),
			func() any { if (xclRv(st, alHead(ks)) == 2) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// ECC arithmetic leaves (`pk == 3`) and AArch64 TC helpers (`pk == 7`) must leave GPRs and flags free of secrets.
func xclRetEcc(cx any, i int64, st any) any {
	pk := alAt(alGet(cx, "pol"), 0)
	if (pk == 3) {
		lim := func() any { if alEqual(alGet(cx, "arch"), "aarch64") { return 31 }; return 16 }()
		ks := xclSecKeys(st, xclRange(0, lim, []any{80}), nil)
		if (ks == nil) {
			return cx
		} else {
			return xclErrK(cx, i, "gpr", "missing zeroization: secret left in ECC registers or flags at ret")
		}
	} else if (pk == 7) {
		ks := xclSecKeys(st, []any{16, 17, 80}, nil)
		if (ks == nil) {
			return cx
		} else {
			return xclErrK(
				cx,
				i,
				"gpr",
				"missing zeroization: secret left in TC helper scratch registers or flags at ret",
			)
		}
	} else {
		return cx
	}
}

// External transfer check (tail-jump `tgt == -2` or `alien_<op>` fallthrough): enforces `xcl-ret` plus zero secrets
// in ALL GPRs and flags so a shim can never pass a secret scalar into a public-arg entry point or `rt_zc_*`.
func xclRetExt(cx any, i int64, st any) any {
	cx1 := xclRet(cx, i, st)
	lim := func() any { if alEqual(alGet(cx, "arch"), "aarch64") { return 31 }; return 16 }()
	ks := xclSecKeys(st, xclRange(0, lim, []any{80}), nil)
	if (ks == nil) {
		return cx1
	} else {
		return xclErrK(cx1, i, "ext-gpr", "secret left in GPR or flags across external shim transfer")
	}
}

// Check stack balance, AArch64 link register taint, and the register and frame wipe requirements at each return.
func xclRet(cx any, i int64, st any) any {
	av := alGet(cx, "av")
	sp := xclRv(st, alAt(av, 0))
	cx0 := func() any { if (sp == xclSpv(0, 0)) { return cx }; return xclErr(cx, i, "unbalanced stack pointer at ret") }()
	cx1 := func() any { if (alEqual(alGet(cx, "arch"), "aarch64") && (xclRv(st, 30) == 2)) { return xclErr(cx0, i, "secret link register x30 at ret") }; return cx0 }()
	cx1_2 := xclRetEcc(cx1, i, st)
	vs := xclSecKeys(st, append(alGet(cx, "wipe-gprs"), alAt(av, 2)), nil)
	cx2 := func() any {
		if (vs == nil) {
			return cx1_2
		} else {
			return xclErrK(
				cx1_2,
				i,
				"vec",
				alCat("missing zeroization: secret left in ", stringJoin(
					xclMapl(
						func(k any) any {
							return xclKname(cx, k)
						},
						vs,
					),
					",",
				), " at ret"),
			)
		}
	}()
	cs := xclSecKeysC(st, mapKeys(alAt(st, 1)), nil)
	if (cs == nil) {
		return cx2
	} else {
		return xclErrK(
			cx2,
			i,
			"stack",
			alCat("missing zeroization: ", alStr(xavListLen(cs)), " stack cells hold secret data at ret (", xclCellSpan(cs), ")"),
		)
	}
}

// Secret frame cells among ks.
func xclSecKeysC(st any, ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xclSecKeysC(
			st,
			alTail(ks),
			func() any { if (xclCget(st, alHead(ks)) == 2) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// "entry_sp-0x..+0x.." span of cells cs.
func xclCellSpan(cs any) string {
	lo := xclLmin(cs, alHead(cs))
	hi := alWrap((0 - xclLmin(
		xclMapl(
			func(c any) any {
				return alWrap((0 - c))
			},
			cs,
		),
		alWrap((0 - alHead(cs))),
	)))
	return alCat("entry_sp-0x", xclHex(alWrap((0 - xclCoff(lo)))), " .. entry_sp-0x", xclHex(alWrap((0 - xclCoff(hi)))))
}

// Walk from instruction i with state st (prev = previous instruction of this walk).
func xclWalk(cx any, i int64, st any, prev any) any {
	if (i >= alGet(cx, "n")) {
		if alTruthy(xclShimFallthroughOkP(cx)) {
			return xclRetExt(cx, i, st)
		} else {
			return xclErr(cx, i, "execution falls off the end of the leaf")
		}
	} else {
		ins := alGet(alGet(cx, "ins"), i)
		op := alAt(ins, 1)
		pk := alAt(alGet(cx, "pol"), 0)
		arch := alGet(cx, "arch")
		tcE := xclShimTcRegErr(arch, pk, ins)
		thE := xclShimTcHelperErr(pk, ins)
		cx0 := alPut(cx, "seen", alPut(alGet(cx, "seen"), i, true))
		cx1 := func() any { if (tcE == nil) { return cx0 }; return xclErr(cx0, i, tcE) }()
		cx_2 := func() any { if (thE == nil) { return cx1 }; return xclErr(cx1, i, thE) }()
		if (op == 7) {
			return xclErr(cx_2, i, alCat("forbidden or unmodeled instruction: ", alAt(ins, 6)))
		} else if (op == 6) {
			return xclRet(cx_2, i, st)
		} else if (op == 5) {
			tgt := alAt(ins, 5)
			if (tgt == -2) {
				return xclRetExt(cx_2, i, st)
			} else if (tgt == -3) {
				return cx_2
			} else {
				return xclProp(cx_2, tgt, st)
			}
		} else if ((op == 3) || (op == 4)) {
			return xclWalkCbr(cx_2, i, ins, st, prev)
		} else {
			r := func() any {
				if (op == 18) {
					return xclShimStepCall(st, ins, cx_2)
				} else if (op >= 19) {
					return xclShimStepOp(st, ins, i, cx_2)
				} else {
					return xclStep(st, ins, alGet(cx_2, "av"))
				}
			}()
			cm := alGet(cx_2, "catch-map")
			ci := func() any { if (cm == nil) { return nil }; return alGet(cm, i) }()
			stNxt := func() any { if ((op == 12) && (!(ci == nil)) && pairp(alAt(ins, 2))) { return xclSet(alHead(r), alHead(alAt(ins, 2)), xclGlobalWithCi(ci)) }; return alHead(r) }()
			cx1_2 := xclErrs(cx_2, i, alTail(r))
			cx2 := func() any { if (op == 18) { return xclShimPropCatch(cx1_2, i, ins, stNxt) }; return cx1_2 }()
			j := alWrap((i + 1))
			if alHas(alGet(cx2, "lead"), j) {
				return xclProp(cx2, j, stNxt)
			} else {
				return xclWalk(cx2, j, stNxt, ins)
			}
		}
	}
}

// Run the worklist to a fixpoint (fails closed after `fuel` walks).
func xclFix(cx any, fuel int64) any {
	wl := alGet(cx, "wl")
	if (wl == nil) {
		return cx
	} else if (fuel <= 0) {
		return xclErr(alPut(cx, "wl", nil), 0, "taint fixpoint did not converge")
	} else {
		cx1 := alPut(cx, "wl", alTail(wl))
		return xclFix(
			xclWalk(cx1, alShr(alHead(wl), 3), alGet(alGet(cx1, "st"), alHead(wl)), nil),
			alWrap((fuel - 1)),
		)
	}
}

// Instruction record constructor.
func xclIns(n int64, op int64, dsts any, srcs any, mem any, tgt int64, txt string) any {
	return []any{n, op, dsts, srcs, mem, tgt, txt, nil, nil, 0, nil, 0}
}

// Forbidden / undecodable instruction of length n.
func xclBad(n int64, txt string) any {
	return xclIns(n, 7, nil, nil, nil, -1, txt)
}

// Public-constant instruction writing keys ds with constant imm (-1 = unknown).
func xclPub(n int64, ds any, imm int64, txt string) any {
	return vecSet(xclIns(n, 2, ds, nil, nil, -1, txt), 9, imm)
}

// Mem operand with width w and direction dir.
func xclMemw(m any, w int64, dir int64) any {
	return []any{alAt(m, 0), alAt(m, 1), alAt(m, 2), w, dir, alAt(m, 5)}
}

// Decode loop: records (map idx -> ins), offsets (map off -> idx), errors; stops at the first undecodable byte.
func xclDecLoop(code string, p int64, end int64, base int64, addr int64, arch string, i int64, im any, om any, errs any) any {
	if (p >= end) {
		return []any{im, om, i, errs}
	} else {
		ins0 := func() any { if alEqual(arch, "aarch64") { return xclA64Dec(code, p, end, alWrap((addr + alWrap((p - base))))) }; return xclX86Dec(code, p, end, alWrap((addr + alWrap((p - base))))) }()
		n := alAt(ins0, 0)
		off := alWrap((p - base))
		ins := vecSet(ins0, 11, off)
		e := func() any {
			if ((n <= 0) || (alWrap((p + n)) > end)) {
				return alCat("+0x", xclHex(off), ": truncated or undecodable instruction bytes")
			} else if (alAt(ins, 1) == 7) {
				return alCat("+0x", xclHex(off), " ", alAt(ins, 6), ": forbidden or unmodeled instruction")
			} else {
				return nil
			}
		}()
		if ((n <= 0) || (alWrap((p + n)) > end)) {
			return []any{im, om, i, alCons(e, errs)}
		} else {
			return xclDecLoop(
				code,
				alWrap((p + n)),
				end,
				base,
				addr,
				arch,
				alWrap((i + 1)),
				alPut(im, i, ins),
				alPut(om, off, i),
				func() any { if (e == nil) { return errs }; return alCons(e, errs) }(),
			)
		}
	}
}

// Resolve branch targets (absolute addresses -> instruction indices) and the leader set: (vec im lead errs).
// For C-ABI shims (`pk >= 4`), also validates exact-allowlisted external branches and direct `call`/`bl` targets.
func xclResolve(im any, om any, n int64, addr int64, i int64, lead any, errs any) any {
	return xclResolveEx(im, om, n, addr, i, lead, errs, "", []any{2, 0}, nil)
}

// Policy- and symbol-aware branch/call resolver.
func xclResolveEx(im any, om any, n int64, addr int64, i int64, lead any, errs any, arch string, pol any, asym any) any {
	if (i >= n) {
		return []any{im, lead, errs}
	} else {
		ins := alGet(im, i)
		op := alAt(ins, 1)
		pk := alAt(pol, 0)
		br := ((op == 3) || (op == 4) || (op == 5))
		ti := func() any { if alTruthy(br) { return alGet(om, alWrap((alAt(ins, 5) - addr))) }; return nil }()
		lead1 := func() any { if (alTruthy(br) || (op == 6)) { return alPut(lead, alWrap((i + 1)), true) }; return lead }()
		if ((pk < 4) && (op >= 19)) {
			return xclResolveEx(
				im,
				om,
				n,
				addr,
				alWrap((i + 1)),
				lead1,
				alCons(alCat("+0x", xclHex(alAt(ins, 11)), " ", alAt(ins, 6), ": forbidden or unmodeled instruction"), errs),
				arch,
				pol,
				asym,
			)
		} else if (op == 18) {
			tnm := func() any { if (asym == nil) { return nil }; return alGet(asym, alAt(ins, 5)) }()
			ck := func() any { if (pk >= 4) { return xclShimCallKind(arch, pol, tnm) }; return nil }()
			if (ck == nil) {
				return xclResolveEx(
					im,
					om,
					n,
					addr,
					alWrap((i + 1)),
					lead1,
					alCons(alCat("+0x", xclHex(alAt(ins, 11)), " ", alAt(ins, 6), func() any { if (pk < 4) { return " (leaves must not call out): forbidden or unmodeled instruction" }; return alCat(": unallowlisted call target ", func() any { if (tnm == nil) { return alCat("0x", xclHex(alAt(ins, 5))) }; return tnm }()) }()), errs),
					arch,
					pol,
					asym,
				)
			} else {
				return xclResolveEx(
					alPut(im, i, vecSet(ins, 10, ck)),
					om,
					n,
					addr,
					alWrap((i + 1)),
					lead1,
					errs,
					arch,
					pol,
					asym,
				)
			}
		} else if (!alTruthy(br)) {
			return xclResolveEx(im, om, n, addr, alWrap((i + 1)), lead1, errs, arch, pol, asym)
		} else if (ti == nil) {
			tnm := func() any { if (asym == nil) { return nil }; return alGet(asym, alAt(ins, 5)) }()
			ek := func() any { if (pk >= 4) { return xclShimExtBranchKind(pol, op, tnm) }; return -1 }()
			if (ek < -1) {
				return xclResolveEx(
					alPut(im, i, vecSet(ins, 5, ek)),
					om,
					n,
					addr,
					alWrap((i + 1)),
					lead1,
					errs,
					arch,
					pol,
					asym,
				)
			} else {
				return xclResolveEx(
					im,
					om,
					n,
					addr,
					alWrap((i + 1)),
					lead1,
					alCons(alCat("+0x", xclHex(alAt(ins, 11)), " ", alAt(ins, 6), ": branch target outside the leaf or inside an instruction"), errs),
					arch,
					pol,
					asym,
				)
			}
		} else {
			return xclResolveEx(
				alPut(im, i, vecSet(ins, 5, ti)),
				om,
				n,
				addr,
				alWrap((i + 1)),
				alPut(lead1, ti, true),
				errs,
				arch,
				pol,
				asym,
			)
		}
	}
}

// The x86-64 ECC arithmetic leaves share the stricter register scrub policy and allow no verdict branches.
func xclX64EccLeaves() any {
	return []any{
		"rt_fe25519_mul_hw",
		"rt_fe25519_sq_hw",
		"rt_fe25519_add_hw",
		"rt_fe25519_sub_hw",
		"rt_p256_mont_mul_hw",
		"rt_p256_mont_sq_hw",
		"rt_p256_add_hw",
		"rt_p256_sub_hw",
		"rt_p256_dbl_hw",
		"rt_p256_madd_hw",
		"rt_fe25519_ed_dbl_hw",
		"rt_fe25519_ed_add_hw",
		"rt_ecc_lookup_hw",
		"rt_p384_mont_mul_hw",
		"rt_p384_mont_sq_hw",
		"rt_p384_add_hw",
		"rt_p384_sub_hw",
		"rt_p384_lookup_hw",
		"rt_mont_mul_hw",
		"rt_mont_sqr_hw",
		"rt_mont_gather_hw",
		"rt_mont_rmodn_hw",
	}
}

// Policy of a known leaf: (vec kind max-verdicts [strict-cc or GPR wipe list]), or nil for unknown symbols. Kind 0 is a
// probe (public inputs only), 1 is a context pointer in the first argument, 2 is pointer arguments, and 3 is
// pointer arguments with the ECC register and flag scrub.
func xclPolicy(arch string, name string) any {
	tbl := func() any {
		if alEqual(arch, "aarch64") {
			return []any{
				[]any{"rt_aead_hw_probe", 0, 0},
				[]any{"rt_sha512_hw_probe", 0, 0},
				[]any{"rt_pqc_hw_probe", 0, 0},
				[]any{"rt_aead_aes128_ecb_hw", 1, 0, []any{1, 2, 3, 4, 9}},
				[]any{"rt_aead_aes_ecb_hw", 1, 0, []any{1, 2, 3, 4, 5, 6, 7, 8, 9}},
				[]any{"rt_aead_aes128_cbcmac_hw", 1, 0, []any{1, 2, 3, 4, 9}},
				[]any{"rt_aead_aes128_ctr_hw", 1, 0, []any{1, 2, 3, 4, 9, 13, 14}},
				[]any{"rt_aead_aes128_gcm_hw", 1, 1},
				[]any{"rt_aead_aes256_gcm_hw", 1, 1},
				[]any{"rt_aead_chacha20_avx2", 1, 1, alSym("strict-cc")},
				[]any{"rt_sha512_blocks_hw", 2, 0},
				[]any{"rt_keccak1x_hw", 2, 0},
				[]any{"rt_sha256_blocks_shani", 2, 0},
				[]any{"rt_sha1_blocks_shani", 2, 0},
				[]any{"rt_ntt_a64", 2, 0},
				[]any{"rt_pqmul_a64", 2, 0},
			}
		} else {
			return []any{
				[]any{"rt_aead_hw_probe", 0, 0},
				[]any{"rt_sha512_hw_probe", 0, 0},
				[]any{"rt_pqc_hw_probe", 0, 0},
				[]any{"rt_aead_aes128_ecb_hw", 1, 0},
				[]any{"rt_aead_aes_ecb_hw", 1, 0},
				[]any{"rt_aead_aes128_cbcmac_hw", 1, 0},
				[]any{"rt_aead_aes128_ctr_hw", 1, 0},
				[]any{"rt_aead_aes128_gcm_hw", 1, 1},
				[]any{"rt_aead_aes256_gcm_hw", 1, 1},
				[]any{"rt_aead_chacha20_avx2", 1, 1},
				[]any{"rt_aead_chacha20_avx512", 1, 1},
				[]any{"rt_aead_aes256_gcm_siv_hw", 1, 1},
				[]any{"rt_argon2_fill_block_avx512", 2, 0},
				[]any{"rt_argon2_fill_block_avx2", 2, 0},
				[]any{"rt_sha512_blocks_hw", 2, 0},
				[]any{"rt_sha512_blocks_avx512", 2, 0},
				[]any{"rt_keccak1x_hw", 2, 0},
				[]any{"rt_keccak1x_avx512", 2, 0},
				[]any{"rt_keccak1x_absorb_avx512", 2, 0},
				[]any{"rt_keccak4x_hw", 2, 0},
				[]any{"rt_ntt_avx2", 2, 4},
				[]any{"rt_pqmul_avx2", 2, 2},
				[]any{"rt_sha256_blocks_shani", 2, 0},
				[]any{"rt_sha1_blocks_shani", 2, 0},
			}
		}
	}()
	if (alEqual(arch, "x86-64") &&
		(alEqual(name, "rt_ecc_hw_probe") || alEqual(name, "rt_modexp_hw_probe"))) {
		return []any{0, 0}
	} else if (alEqual(arch, "x86-64") && alTruthy(member(name, xclX64EccLeaves()))) {
		return []any{3, 0}
	} else {
		p := xclPolicyFind(tbl, name)
		if (p == nil) {
			return xclShimPolicy(arch, name)
		} else {
			return p
		}
	}
}

// Linear lookup in a policy table.
func xclPolicyFind(tbl any, name string) any {
	if (tbl == nil) {
		return nil
	} else if alEqual(caar(tbl), name) {
		row := cdar(tbl)
		if (alTail(alTail(row)) == nil) {
			return []any{alHead(row), nth(1, row)}
		} else {
			return []any{alHead(row), nth(1, row), nth(2, row)}
		}
	} else {
		return xclPolicyFind(alTail(tbl), name)
	}
}

// Every known leaf (and C-ABI crypto shim) name of arch.
func xclKnownLeaves(arch string) any {
	return xavAppendFast(
		func() any {
			if alEqual(arch, "aarch64") {
				return []any{
					"rt_aead_hw_probe",
					"rt_sha512_hw_probe",
					"rt_pqc_hw_probe",
					"rt_aead_aes128_ecb_hw",
					"rt_aead_aes_ecb_hw",
					"rt_aead_aes128_cbcmac_hw",
					"rt_aead_aes128_ctr_hw",
					"rt_aead_aes128_gcm_hw",
					"rt_aead_aes256_gcm_hw",
					"rt_aead_chacha20_avx2",
					"rt_sha512_blocks_hw",
					"rt_keccak1x_hw",
					"rt_sha256_blocks_shani",
					"rt_sha1_blocks_shani",
					"rt_ntt_a64",
					"rt_pqmul_a64",
				}
			} else {
				return xavAppendFast(
					[]any{
						"rt_aead_hw_probe",
						"rt_sha512_hw_probe",
						"rt_pqc_hw_probe",
						"rt_aead_aes128_ecb_hw",
						"rt_aead_aes_ecb_hw",
						"rt_aead_aes128_cbcmac_hw",
						"rt_aead_aes128_ctr_hw",
						"rt_aead_aes128_gcm_hw",
						"rt_aead_aes256_gcm_hw",
						"rt_aead_chacha20_avx2",
						"rt_aead_chacha20_avx512",
						"rt_aead_aes256_gcm_siv_hw",
						"rt_argon2_fill_block_avx512",
						"rt_argon2_fill_block_avx2",
						"rt_sha512_blocks_hw",
						"rt_sha512_blocks_avx512",
						"rt_keccak1x_hw",
						"rt_keccak1x_avx512",
						"rt_keccak1x_absorb_avx512",
						"rt_keccak4x_hw",
						"rt_ntt_avx2",
						"rt_pqmul_avx2",
						"rt_sha256_blocks_shani",
						"rt_sha1_blocks_shani",
						"rt_ecc_hw_probe",
						"rt_modexp_hw_probe",
					},
					xclX64EccLeaves(),
				)
			}
		}(),
		xclShimKnownNames(arch),
	)
}

// Arch info (vec sp-key flags-key vector-keys pubm [pol arch]) for policy kind pk.
func xclAv(arch string, pk int64) any {
	if alEqual(arch, "aarch64") {
		return []any{31, 80, xclRange(32, 64, nil), (pk == 0)}
	} else {
		return []any{4, 80, xclRange(16, 80, nil), (pk == 0)}
	}
}

// Policy-carrying variant of `xcl-av` used inside `xcl-audit-ex`.
// local
func xclAvPol(arch string, pol any) any {
	pk := alAt(pol, 0)
	if alEqual(arch, "aarch64") {
		return []any{31, 80, xclRange(32, 64, nil), (pk == 0), pol, arch}
	} else {
		return []any{4, 80, xclRange(16, 80, nil), (pk == 0), pol, arch}
	}
}

// List of (f x) for every x of xs.
func xclMapl(f any, xs any) any {
	return xclMaplLoop(f, xs, nil)
}

// Accumulating loop of `xcl-mapl`.
func xclMaplLoop(f any, xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xclMaplLoop(f, alTail(xs), alCons(f(alHead(xs)), acc))
	}
}

// Minimum of the integers xs and m.
func xclLmin(xs any, m int64) int64 {
	if (xs == nil) {
		return m
	} else {
		return xclLmin(alTail(xs), xclMin(m, alHead(xs)))
	}
}

// Print every string of xs indented.
// !caps: !io
func xclPrintAll(xs any) any {
	if (xs == nil) {
		return 0
	} else {
		print(alCat("  ", alHead(xs)))
		return xclPrintAll(alTail(xs))
	}
}

// Integers lo..hi-1.
func xclRange(lo int64, hi int64, acc any) any {
	if (lo >= hi) {
		return reverse(acc)
	} else {
		return xclRange(alWrap((lo + 1)), hi, alCons(lo, acc))
	}
}

// Fail closed on instructions that no path reaches (other than nop padding): they may be inline data.
func xclUnreached(cx any, i int64, n int64, acc any) any {
	if (i < n) {
		return xclUnreached(
			cx,
			alWrap((i + 1)),
			n,
			func() any { if (alHas(alGet(cx, "seen"), i) || (alAt(alGet(alGet(cx, "ins"), i), 1) == 14)) { return acc }; return alCons(i, acc) }(),
		)
	} else if (acc == nil) {
		return cx
	} else {
		return xclErr(
			cx,
			alHead(reverse(acc)),
			alCat(alStr(xavListLen(acc)), " unreachable non-padding instruction(s) (possible inline data)"),
		)
	}
}

// Context map from a flat key/value list.
func xclCxNew(kv any, m any) any {
	if (kv == nil) {
		return m
	} else {
		return xclCxNew(alTail(alTail(kv)), alPut(m, alHead(kv), alHead(alTail(kv))))
	}
}

// Insert every leader index of `xs` into leader map `m`.
// local
func xclAddLeaders(m any, xs any) any {
	if (xs == nil) {
		return m
	} else {
		return xclAddLeaders(alPut(m, alHead(xs), true), alTail(xs))
	}
}

// Audit the leaf bytes code[p, p + size) at address addr: (vec ok-p errors n-insns n-verdicts).
func xclAudit(code string, p int64, size int64, addr int64, arch string, sym string, pol any) any {
	return xclAuditEx(code, p, size, addr, arch, sym, pol, nil, nil)
}

// Symbol- and relocation-aware leaf/shim audit: `asym` maps address -> ELF symbol name, `relas` carries `.rela.text`.
func xclAuditEx(code string, p int64, size int64, addr int64, arch string, sym string, pol any, asym any, relas any) any {
	d := xclDecLoop(code, p, alWrap((p + size)), p, addr, arch, 0, map[any]any{}, map[any]any{}, nil)
	n := alAt(d, 2)
	pk := alAt(pol, 0)
	r := xclResolveEx(
		alAt(d, 0),
		alAt(d, 1),
		n,
		addr,
		0,
		alPut(map[any]any{}, 0, true),
		alAt(d, 3),
		arch,
		pol,
		asym,
	)
	rc := xclShimCheckRelas(relas, alAt(r, 0), alAt(d, 1), n, addr, size, arch, pk, asym)
	rErrs := xavAppendFast(alAt(rc, 2), alAt(r, 2))
	lead := xclAddLeaders(alAt(r, 1), alAt(rc, 1))
	av := xclAvPol(arch, pol)
	ctxk := func() any { if alEqual(arch, "aarch64") { return 0 }; return 7 }()
	initRegs := func() any {
		if (pk == 1) {
			return []any{alCons(ctxk, 3)}
		} else if (pk == 7) {
			return []any{alCons(28, 11), alCons(9, 35)}
		} else if (alEqual(arch, "x86-64") &&
			(alEqual(sym, "rt_p256_madd_hw") ||
				alEqual(sym, "rt_fe25519_ed_add_hw") ||
				alEqual(sym, "rt_mont_gather_hw") ||
				alEqual(sym, "rt_p384_lookup_hw"))) {
			return []any{alCons(2, 2)}
		} else if (alEqual(arch, "x86-64") && alEqual(sym, "rt_ecc_lookup_hw")) {
			return []any{alCons(8, 2)}
		} else {
			return nil
		}
	}()
	st0 := xclInitSt(alAt(av, 0), initRegs)
	extra := func() any { if ((pk < 4) && (alLen(pol) > 2)) { return alAt(pol, 2) }; return nil }()
	strictCc := alEq(extra, alSym("strict-cc"))
	ccSig := func() any { if alTruthy(strictCc) { return xclUnhex("ee1d40f9 c60140f9 c70540f9 080106ca 290107ca 080109aa", 0, nil) }; return nil }()
	cx0 := xclCxNew(
		[]any{
			"cc-verdict",
			ccSig,
			"wipe-gprs",
			func() any { if alTruthy(strictCc) { return nil }; return extra }(),
			"code",
			code,
			"base",
			p,
			"addr",
			addr,
			"asym",
			asym,
			"catch-map",
			alAt(rc, 0),
			"ins",
			alAt(r, 0),
			"n",
			n,
			"lead",
			lead,
			"st",
			alPut(map[any]any{}, 0, st0),
			"vis",
			map[any]any{},
			"wl",
			[]any{0},
			"errs",
			nil,
			"eset",
			map[any]any{},
			"vd",
			map[any]any{},
			"seen",
			map[any]any{},
			"pol",
			pol,
			"av",
			av,
			"arch",
			arch,
			"sym",
			sym,
			"size",
			size,
		},
		map[any]any{},
	)
	cx := func() any { if ((n == 0) || (!(rErrs == nil))) { return cx0 }; return xclFix(cx0, 400000) }()
	cx_2 := func() any { if ((n == 0) || (!(rErrs == nil))) { return cx }; return xclUnreached(cx, 0, n, nil) }()
	nv := xavListLen(mapKeys(alGet(cx_2, "vd")))
	errs := xclMapl(
		func(e any) any {
			return alCat(sym, e)
		},
		xavAppendFast(
			reverse(rErrs),
			xclMapl(
				func(k any) any {
					return alGet(alGet(cx_2, "eset"), k)
				},
				reverse(alGet(cx_2, "errs")),
			),
		),
	)
	errs2 := func() any {
		if (n == 0) {
			return alCons(alCat(sym, ": empty leaf"), errs)
		} else if (nv > alAt(pol, 1)) {
			return alCons(alCat(sym, ": ", alStr(nv), " verdict branches exceed the declared ", alStr(alAt(pol, 1))), errs)
		} else {
			return errs
		}
	}()
	return []any{(errs2 == nil), errs2, n, nv}
}

// Signed 8-bit and 32-bit immediates at byte q.
func xclS8(code string, q int64) int64 {
	b := alAt(code, q)
	if (b >= 128) {
		return alWrap((b - 256))
	} else {
		return b
	}
}

func xclS32(code string, q int64) int64 {
	u := bytesU32At(code, q)
	if (u >= 2147483648) {
		return alWrap((u - 4294967296))
	} else {
		return u
	}
}

// ModRM displacement tail: (vec nbytes mod reg rmreg mem) with mem (vec base index disp 0 0 scale).
func xclDisp(code string, p int64, end int64, md int64, rg int64, base int64, idx int64, sc int64, nb int64) any {
	if (md == 0) {
		return []any{nb, md, rg, -1, []any{base, idx, 0, 0, 0, sc}}
	} else if (md == 1) {
		if (p >= end) {
			return nil
		} else {
			return []any{alWrap((nb + 1)), md, rg, -1, []any{base, idx, xclS8(code, p), 0, 0, sc}}
		}
	} else {
		if (alWrap((p + 4)) > end) {
			return nil
		} else {
			return []any{alWrap((nb + 4)), md, rg, -1, []any{base, idx, xclS32(code, p), 0, 0, sc}}
		}
	}
}

// SIB byte at p.
func xclSib(code string, p int64, end int64, md int64, rg int64, bx int64, xx int64) any {
	if (p >= end) {
		return nil
	} else {
		s := alAt(code, p)
		sc := alWrap(alShl(1, alShr(s, 6)))
		ix := ((alShr(s, 3) & 7) | xx)
		bs := (s & 7)
		idx := func() any { if (ix == 4) { return -1 }; return ix }()
		if ((md == 0) && (bs == 5)) {
			if (alWrap((p + 5)) > end) {
				return nil
			} else {
				return []any{6, 0, rg, -1, []any{-1, idx, xclS32(code, alWrap((p + 1))), 0, 0, sc}}
			}
		} else {
			return xclDisp(code, alWrap((p + 1)), end, md, rg, (bs | bx), idx, sc, 2)
		}
	}
}

// ModRM (+ SIB + displacement) at q under REX bits rex: (vec nbytes mod reg rmreg mem), nil when truncated.
func xclModrm(code string, q int64, end int64, rex int64) any {
	if (q >= end) {
		return nil
	} else {
		m := alAt(code, q)
		md := alShr(m, 6)
		rg := ((alShr(m, 3) & 7) | func() any { if ((rex & 4) == 0) { return 0 }; return 8 }())
		rm := (m & 7)
		bx := func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()
		xx := func() any { if ((rex & 2) == 0) { return 0 }; return 8 }()
		if (md == 3) {
			return []any{1, 3, rg, (rm | bx), nil}
		} else if (rm == 4) {
			return xclSib(code, alWrap((q + 1)), end, md, rg, bx, xx)
		} else if ((md == 0) && (rm == 5)) {
			if (alWrap((q + 5)) > end) {
				return nil
			} else {
				return []any{5, 0, rg, -1, []any{-2, -1, xclS32(code, alWrap((q + 1))), 0, 0, 1}}
			}
		} else {
			return xclDisp(code, alWrap((q + 1)), end, md, rg, (rm | bx), -1, 1, 1)
		}
	}
}

// Byte register key: without any REX prefix, 4..7 name ah..bh (parts of rax..rbx).
func xclB8(r int64, rex int64) int64 {
	if ((rex == 0) && (r >= 4) && (r < 8)) {
		return alWrap((r - 4))
	} else {
		return r
	}
}

// GPR operand width from prefixes.
func xclOw(pf int64, rex int64) int64 {
	if (!((rex & 8) == 0)) {
		return 8
	} else if (!((pf & 1) == 0)) {
		return 2
	} else {
		return 4
	}
}

// Instruction over ModRM operand E (register keys ekl in register form): E is read when er and written when ew,
// plus destination keys ds and source keys ss.
func xclEop(n int64, op int64, mr any, ekl any, w int64, er any, ew any, ds any, ss any, txt string) any {
	if (alAt(mr, 1) == 3) {
		return xclIns(
			n,
			op,
			func() any { if alTruthy(ew) { return xavAppendFast(ekl, ds) }; return ds }(),
			func() any { if alTruthy(er) { return xavAppendFast(ekl, ss) }; return ss }(),
			nil,
			-1,
			txt,
		)
	} else {
		return xclIns(
			n,
			op,
			ds,
			ss,
			xclMemw(
				alAt(mr, 4),
				w,
				func() any {
					if (alTruthy(er) && alTruthy(ew)) {
						return 3
					} else if alTruthy(ew) {
						return 2
					} else {
						return 1
					}
				}(),
			),
			-1,
			txt,
		)
	}
}

// Base and index register keys of mem (pc-relative and absent ones dropped).
func xclMregs(m any) any {
	return xavAppendFast(
		func() any { if (alAt(m, 0) >= 0) { return []any{alAt(m, 0)} }; return nil }(),
		func() any { if (alAt(m, 1) >= 0) { return []any{alAt(m, 1)} }; return nil }(),
	)
}

// Mark ins as a verdict-capable OR fold / vptest.
func xclVd(ins any) any {
	return vecSet(ins, 7, true)
}

// Condition class of x86 condition code cc for compare refinement (1..4) and verdict zero-test (5=jz, 6=jnz).
func xclX86Cls(cc int64) int64 {
	if (cc == 2) {
		return 1
	} else if (cc == 3) {
		return 2
	} else if (cc == 6) {
		return 3
	} else if (cc == 7) {
		return 4
	} else if (cc == 4) {
		return 5
	} else if (cc == 5) {
		return 6
	} else {
		return 0
	}
}

// Conditional branch record.
func xclJcc(n int64, tgt int64, cls int64, txt string) any {
	return vecSet(xclIns(n, 3, nil, []any{80}, nil, tgt, txt), 9, cls)
}

// Prefix scanner: pf bits 1 = 66, 2 = F2, 4 = F3, 8 = GS (0x65), 16 = LOCK (0xF0); rex = 256 | REX byte.
func xclX86Pfx(code string, p0 int64, q int64, end int64, addr int64, pf int64, rex int64) any {
	if ((q >= end) || (alWrap((q - p0)) > 14)) {
		return xclBad(0, "truncated")
	} else {
		b := alAt(code, q)
		if (b == 102) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, (pf | 1), 0)
		} else if (b == 242) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, (pf | 2), 0)
		} else if (b == 243) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, (pf | 4), 0)
		} else if (b == 101) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, (pf | 8), 0)
		} else if (b == 240) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, (pf | 16), 0)
		} else if ((b >= 64) && (b <= 79)) {
			return xclX86Pfx(code, p0, alWrap((q + 1)), end, addr, pf, (256 | b))
		} else if (!((pf & 8) == 0)) {
			return xclX86GsDec(code, p0, q, end, pf, rex, b)
		} else if (!((pf & 16) == 0)) {
			return xclX86LockDec(code, p0, q, end, pf, rex)
		} else if ((b == 196) || (b == 197)) {
			if ((!(pf == 0)) || (!(rex == 0))) {
				return xclBad(1, "prefixed VEX")
			} else {
				return xclX86Vex(code, p0, q, end)
			}
		} else if (b == 98) {
			if ((!(pf == 0)) || (!(rex == 0))) {
				return xclBad(1, "prefixed EVEX")
			} else {
				return xclX86Evex(code, p0, q, end)
			}
		} else if (b == 15) {
			return xclX860f(code, p0, alWrap((q + 1)), end, addr, pf, rex)
		} else {
			return xclX861b(code, p0, q, end, addr, pf, rex, b)
		}
	}
}

// Decode one x86-64 instruction at p (virtual address addr).
func xclX86Dec(code string, p int64, end int64, addr int64) any {
	return xclX86Pfx(code, p, p, end, addr, 0, 0)
}

// Integer ALU source keys: adc / sbb (k = 2, 3) also read the flags.
func xclAluSs(k int64, ss any) any {
	if ((k == 2) || (k == 3)) {
		return alCons(80, ss)
	} else {
		return ss
	}
}

// Mnemonic of ALU group index k.
func xclAluName(k int64) string {
	return nth(k, []any{"add", "or", "adc", "sbb", "and", "sub", "xor", "cmp"})
}

// ALU opcodes 00..3D (forms E,G / G,E / AL|eAX,imm).
func xclX86Alu(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	k := alShr(b, 3)
	form := (b & 7)
	byte_2 := ((form & 1) == 0)
	nm := xclAluName(k)
	if (form >= 4) {
		isz := func() any {
			if alTruthy(byte_2) {
				return 1
			} else if (xclOw(pf, rex) == 2) {
				return 2
			} else {
				return 4
			}
		}()
		n := alWrap((alWrap((q - p0)) + alWrap((1 + isz))))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else if (k == 7) {
			return xclIns(n, 0, []any{80}, []any{0}, nil, -1, nm)
		} else {
			return xclIns(n, 0, []any{0, 80}, xclAluSs(k, []any{0}), nil, -1, nm)
		}
	} else {
		mr := xclModrm(code, alWrap((q + 1)), end, rex)
		if (mr == nil) {
			return xclBad(0, "truncated")
		} else {
			n := alWrap((alWrap((q - p0)) + alWrap((1 + alAt(mr, 0)))))
			w := func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }()
			gk := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 2), rex) }; return alAt(mr, 2) }()
			ek := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()
			edst := (form < 2)
			r3 := (alAt(mr, 1) == 3)
			if (alTruthy(r3) && ((k == 5) || (k == 6)) && (gk == ek) && (w >= 4)) {
				return xclPub(n, []any{ek, 80}, 0, nm)
			} else if (alTruthy(r3) && (k == 0) && (w == 8)) {
				return xclIns(
					n,
					15,
					[]any{func() any { if alTruthy(edst) { return ek }; return gk }(), 80},
					[]any{ek, gk},
					nil,
					-1,
					nm,
				)
			} else if (k == 7) {
				ins := xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{80}, []any{gk}, nm)
				if (alTruthy(r3) && (w == 8)) {
					return vecSet(
						ins,
						10,
						[]any{
							func() any { if alTruthy(edst) { return ek }; return gk }(),
							func() any { if alTruthy(edst) { return gk }; return ek }(),
							0,
						},
					)
				} else {
					return ins
				}
			} else {
				ins := func() any { if alTruthy(edst) { return xclEop(n, 0, mr, []any{ek}, w, true, true, []any{80}, xclAluSs(k, []any{gk}), nm) }; return xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{gk, 80}, xclAluSs(k, []any{gk}), nm) }()
				if (alTruthy(r3) && (k == 1) && (w == 8) && (!(gk == ek))) {
					return xclVd(ins)
				} else {
					return ins
				}
			}
		}
	}
}

// Group 1 (80, 81, 83): ALU E, imm; add/sub of a register is an add-immediate (tracks stack offsets and bounds).
func xclX86Grp1(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if ((mr == nil) || (b == 130)) {
		return xclBad(0, "truncated or invalid group 1")
	} else {
		byte_2 := (b == 128)
		isz := func() any {
			if (b == 129) {
				if (xclOw(pf, rex) == 2) {
					return 2
				} else {
					return 4
				}
			} else {
				return 1
			}
		}()
		ip := alWrap((alWrap((q + 1)) + alAt(mr, 0)))
		n := alWrap((alWrap((ip - p0)) + isz))
		imm := func() any {
			if (alWrap((ip + isz)) > end) {
				return 0
			} else if (isz == 4) {
				return xclS32(code, ip)
			} else if (isz == 1) {
				return xclS8(code, ip)
			} else {
				u := bytesU16At(code, ip)
				if (u >= 32768) {
					return alWrap((u - 65536))
				} else {
					return u
				}
			}
		}()
		k := (alAt(mr, 2) & 7)
		w := func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }()
		r3 := (alAt(mr, 1) == 3)
		ek := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()
		nm := xclAluName(k)
		if (alWrap((ip + isz)) > end) {
			return xclBad(0, "truncated")
		} else if (k == 7) {
			ins := xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{80}, nil, nm)
			if (alTruthy(r3) && (w == 8) && (imm >= 0)) {
				return vecSet(ins, 10, []any{ek, -1, imm})
			} else {
				return ins
			}
		} else if (alTruthy(r3) && (w == 8) && ((k == 0) || (k == 5))) {
			return vecSet(
				xclIns(n, 11, []any{ek, 80}, []any{ek}, nil, -1, nm),
				9,
				func() any { if (k == 5) { return alWrap((0 - imm)) }; return imm }(),
			)
		} else {
			return xclEop(n, 0, mr, []any{ek}, w, true, true, []any{80}, xclAluSs(k, nil), nm)
		}
	}
}

// Shift group 2 (C0, C1, D0..D3): E <- shift(E) (D2/D3 count in cl); flags are read because a zero count keeps them.
func xclX86Grp2(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		byte_2 := ((b == 192) || (b == 208) || (b == 210))
		isz := func() any { if (b < 194) { return 1 }; return 0 }()
		n := alWrap((alWrap((q - p0)) + alWrap((1 + alWrap((alAt(mr, 0) + isz))))))
		ek := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else {
			ins := xclEop(
				n,
				func() any { if (b >= 210) { return 17 }; return 0 }(),
				mr,
				[]any{ek},
				func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }(),
				true,
				true,
				[]any{80},
				func() any { if (b >= 210) { return []any{1, 80} }; return []any{80} }(),
				"shift",
			)
			if (b >= 210) {
				return vecSet(ins, 9, 1)
			} else {
				return ins
			}
		}
	}
}

// Group 3 (F6, F7): test imm / not / neg / mul / imul; div and idiv are forbidden (variable latency).
func xclX86Grp3(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		byte_2 := (b == 246)
		k := (alAt(mr, 2) & 7)
		isz := func() any {
			if (k < 2) {
				if alTruthy(byte_2) {
					return 1
				} else if (xclOw(pf, rex) == 2) {
					return 2
				} else {
					return 4
				}
			} else {
				return 0
			}
		}()
		n := alWrap((alWrap((q - p0)) + alWrap((1 + alWrap((alAt(mr, 0) + isz))))))
		w := func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }()
		ek := []any{func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()}
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else if (k < 2) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{80}, nil, "test")
		} else if (k == 2) {
			return xclEop(n, 0, mr, ek, w, true, true, nil, nil, "not")
		} else if (k == 3) {
			return xclEop(n, 0, mr, ek, w, true, true, []any{80}, nil, "neg")
		} else if (k < 6) {
			return xclEop(
				n,
				0,
				mr,
				ek,
				w,
				true,
				nil,
				func() any { if alTruthy(byte_2) { return []any{0, 80} }; return []any{0, 2, 80} }(),
				func() any { if (w == 2) { return []any{0, 2} }; return []any{0} }(),
				"mul",
			)
		} else {
			return xclBad(
				n,
				func() any { if (k == 6) { return "div (variable-latency divide)" }; return "idiv (variable-latency divide)" }(),
			)
		}
	}
}

// Groups 4/5 (FE, FF): inc / dec / push; call and jmp through registers or memory are forbidden.
func xclX86Grp5(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		k := (alAt(mr, 2) & 7)
		n := alWrap((alWrap((q - p0)) + alWrap((1 + alAt(mr, 0)))))
		byte_2 := (b == 254)
		ek := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()
		if (k < 2) {
			return xclEop(
				n,
				0,
				mr,
				[]any{ek},
				func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }(),
				true,
				true,
				[]any{80},
				[]any{80},
				func() any { if (k == 0) { return "inc" }; return "dec" }(),
			)
		} else if ((k == 6) && (!alTruthy(byte_2)) && (alAt(mr, 1) == 3)) {
			if (xclOw(pf, rex) == 2) {
				return xclBad(n, "16-bit push")
			} else {
				return xclIns(n, 8, nil, []any{ek}, nil, -1, "push")
			}
		} else {
			return xclBad(n, "indirect call/jmp or unmodeled group 5")
		}
	}
}

// MOV / LEA / TEST forms with a ModRM operand (84, 85, 88..8B, 8D, C6, C7).
func xclX86Movs(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		byte_2 := ((b == 132) || (b == 136) || (b == 138) || (b == 198))
		w := func() any { if alTruthy(byte_2) { return 1 }; return xclOw(pf, rex) }()
		gk := func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 2), rex) }; return alAt(mr, 2) }()
		ek := []any{func() any { if alTruthy(byte_2) { return xclB8(alAt(mr, 3), rex) }; return alAt(mr, 3) }()}
		isz := func() any {
			if (b == 198) {
				return 1
			} else if (b == 199) {
				if (xclOw(pf, rex) == 2) {
					return 2
				} else {
					return 4
				}
			} else {
				return 0
			}
		}()
		ip := alWrap((alWrap((q + 1)) + alAt(mr, 0)))
		n := alWrap((alWrap((ip - p0)) + isz))
		if (alWrap((ip + isz)) > end) {
			return xclBad(0, "truncated")
		} else if (b < 134) {
			ins := xclEop(n, 0, mr, ek, w, true, nil, []any{80}, []any{gk}, "test")
			if ((alAt(mr, 1) == 3) && (w == 8) && (gk == alHead(ek))) {
				return vecSet(ins, 10, []any{gk, -1, -2})
			} else {
				return ins
			}
		} else if ((b < 138) && (w < 4)) {
			return xclEop(n, 0, mr, ek, w, true, true, nil, []any{gk}, "mov")
		} else if ((b < 138) && (w == 8)) {
			return xclEop(n, 1, mr, ek, w, nil, true, nil, []any{gk}, "mov")
		} else if (b < 138) {
			return xclEop(n, 0, mr, ek, w, nil, true, nil, []any{gk}, "mov")
		} else if ((b < 140) && (w < 4)) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{gk}, []any{gk}, "mov")
		} else if ((b < 140) && (w == 8)) {
			return xclEop(n, 1, mr, ek, w, true, nil, []any{gk}, nil, "mov")
		} else if (b < 140) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{gk}, nil, "mov")
		} else if (b == 141) {
			if (alAt(mr, 1) == 3) {
				return xclBad(n, "lea with a register operand")
			} else if ((w == 8) || (alAt(alAt(mr, 4), 0) == -2)) {
				return xclIns(
					n,
					12,
					[]any{gk},
					func() any { if (w == 2) { return []any{gk} }; return nil }(),
					xclMemw(alAt(mr, 4), 0, 0),
					-1,
					"lea",
				)
			} else if (w == 2) {
				return xclIns(n, 0, []any{gk}, alCons(gk, xclMregs(alAt(mr, 4))), nil, -1, "lea")
			} else {
				return xclIns(n, 0, []any{gk}, xclMregs(alAt(mr, 4)), nil, -1, "lea")
			}
		} else if (!((alAt(mr, 2) & 7) == 0)) {
			return xclBad(n, "unmodeled C6/C7")
		} else if ((alAt(mr, 1) == 3) && (w < 4)) {
			return xclIns(n, 0, ek, ek, nil, -1, "mov")
		} else if (alAt(mr, 1) == 3) {
			return xclPub(n, ek, xclS32(code, ip), "mov")
		} else {
			return vecSet(
				xclEop(n, 2, mr, ek, w, nil, true, nil, nil, "mov"),
				9,
				func() any {
					if (isz == 1) {
						return alAt(code, ip)
					} else if (isz == 2) {
						return bytesU16At(code, ip)
					} else if (w == 4) {
						return bytesU32At(code, ip)
					} else {
						return xclS32(code, ip)
					}
				}(),
			)
		}
	}
}

// One-byte opcode map.
func xclX861b(code string, p0 int64, q int64, end int64, addr int64, pf int64, rex int64, b int64) any {
	bx := func() any { if ((rex & 1) == 0) { return 0 }; return 8 }()
	n1 := alWrap((alWrap((q - p0)) + 1))
	if ((b < 64) && ((b & 7) < 6)) {
		return xclX86Alu(code, p0, q, end, pf, rex, b)
	} else if ((b >= 80) && (b < 88)) {
		if (xclOw(pf, rex) == 2) {
			return xclBad(n1, "16-bit push")
		} else {
			return xclIns(n1, 8, nil, []any{(alWrap((b - 80)) | bx)}, nil, -1, "push")
		}
	} else if ((b >= 88) && (b < 96)) {
		if (xclOw(pf, rex) == 2) {
			return xclBad(n1, "16-bit pop")
		} else {
			return xclIns(n1, 9, []any{(alWrap((b - 88)) | bx)}, nil, nil, -1, "pop")
		}
	} else if (b == 106) {
		if (xclOw(pf, rex) == 2) {
			return xclBad(n1, "16-bit push imm8")
		} else if (alWrap((q + 1)) >= end) {
			return xclBad(0, "truncated")
		} else {
			return vecSet(
				xclIns(alWrap((n1 + 1)), 19, nil, nil, nil, -1, "push imm8"),
				9,
				xclS8(code, alWrap((q + 1))),
			)
		}
	} else if ((!((pf & 1) == 0)) &&
		(((b >= 112) && (b < 128)) || (b == 195) || (b == 232) || (b == 233) || (b == 235))) {
		return xclBad(n1, "operand-size prefixed near branch or return (vendor-dependent width)")
	} else if ((b >= 112) && (b < 128)) {
		if (alWrap((q + 1)) >= end) {
			return xclBad(0, "truncated")
		} else {
			return xclJcc(
				alWrap((n1 + 1)),
				alWrap((alWrap((addr + alWrap((n1 + 1)))) + xclS8(code, alWrap((q + 1))))),
				xclX86Cls(alWrap((b - 112))),
				"jcc",
			)
		}
	} else if ((b >= 128) && (b <= 131)) {
		return xclX86Grp1(code, p0, q, end, pf, rex, b)
	} else if ((b == 132) ||
		(b == 133) ||
		((b >= 136) && (b <= 139)) ||
		(b == 141) ||
		(b == 198) ||
		(b == 199)) {
		return xclX86Movs(code, p0, q, end, pf, rex, b)
	} else if ((b == 144) && (bx == 0)) {
		return xclIns(n1, 14, nil, nil, nil, -1, "nop")
	} else if ((b == 46) &&
		(pf == 1) &&
		(rex == 0) &&
		(alWrap((q + 9)) <= end) &&
		(alAt(code, alWrap((q + 1))) == 15) &&
		(alAt(code, alWrap((q + 2))) == 31) &&
		(alAt(code, alWrap((q + 3))) == 132) &&
		(alAt(code, alWrap((q + 4))) == 0) &&
		(alAt(code, alWrap((q + 5))) == 0) &&
		(alAt(code, alWrap((q + 6))) == 0) &&
		(alAt(code, alWrap((q + 7))) == 0) &&
		(alAt(code, alWrap((q + 8))) == 0)) {
		return xclIns(alWrap((n1 + 8)), 14, nil, nil, nil, -1, "nop")
	} else if (b == 168) {
		if (alWrap((q + 1)) >= end) {
			return xclBad(0, "truncated")
		} else {
			return xclIns(alWrap((n1 + 1)), 0, []any{80}, []any{0}, nil, -1, "test")
		}
	} else if (b == 169) {
		n := alWrap((n1 + func() any { if (xclOw(pf, rex) == 2) { return 2 }; return 4 }()))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else {
			return xclIns(n, 0, []any{80}, []any{0}, nil, -1, "test")
		}
	} else if (((b == 170) || (b == 171)) && ((pf & 4) == 0)) {
		return xclBad(n1, "stos without rep (unmodeled)")
	} else if ((b == 170) || (b == 171)) {
		return xclIns(n1, 10, []any{7, 1}, []any{0, 7, 1}, nil, -1, "rep stos")
	} else if ((b >= 176) && (b < 184)) {
		if (alWrap((q + 1)) >= end) {
			return xclBad(0, "truncated")
		} else {
			r := []any{xclB8((alWrap((b - 176)) | bx), rex)}
			return xclIns(alWrap((n1 + 1)), 0, r, r, nil, -1, "mov")
		}
	} else if ((b >= 184) && (b < 192)) {
		isz := func() any {
			if (!((rex & 8) == 0)) {
				return 8
			} else if (!((pf & 1) == 0)) {
				return 2
			} else {
				return 4
			}
		}()
		n := alWrap((n1 + isz))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else if (isz == 2) {
			r := []any{(alWrap((b - 184)) | bx)}
			return xclIns(n, 0, r, r, nil, -1, "mov")
		} else {
			return xclPub(
				n,
				[]any{(alWrap((b - 184)) | bx)},
				func() any { if (isz == 4) { return bytesU32At(code, alWrap((q + 1))) }; return -1 }(),
				"mov",
			)
		}
	} else if ((b == 192) || (b == 193) || ((b >= 208) && (b <= 211))) {
		return xclX86Grp2(code, p0, q, end, pf, rex, b)
	} else if (b == 195) {
		return xclIns(n1, 6, nil, nil, nil, -1, "ret")
	} else if ((b == 233) || (b == 235)) {
		n := alWrap((n1 + func() any { if (b == 233) { return 4 }; return 1 }()))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else {
			return xclIns(
				n,
				5,
				nil,
				nil,
				nil,
				alWrap((alWrap((addr + n)) + func() any { if (b == 233) { return xclS32(code, alWrap((q + 1))) }; return xclS8(code, alWrap((q + 1))) }())),
				"jmp",
			)
		}
	} else if ((b == 246) || (b == 247)) {
		return xclX86Grp3(code, p0, q, end, pf, rex, b)
	} else if ((b == 254) || (b == 255)) {
		return xclX86Grp5(code, p0, q, end, pf, rex, b)
	} else if (b == 232) {
		n := alWrap((n1 + 4))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else {
			return xclIns(
				n,
				18,
				nil,
				nil,
				nil,
				alWrap((alWrap((addr + n)) + xclS32(code, alWrap((q + 1))))),
				"call",
			)
		}
	} else {
		return xclBad(n1, alCat("unknown opcode 0x", xclHex(b)))
	}
}

// Two-byte opcode map (q = byte after 0F).
func xclX860f(code string, p0 int64, q int64, end int64, addr int64, pf int64, rex int64) any {
	if (q >= end) {
		return xclBad(0, "truncated")
	} else {
		b := alAt(code, q)
		n1 := alWrap((alWrap((q - p0)) + 1))
		if (b == 5) {
			return xclIns(n1, 21, []any{0, 1, 11, 80}, []any{0, 7, 6, 2, 10, 8, 9}, nil, -1, "syscall")
		} else if ((b == 174) &&
			(pf == 4) &&
			(alWrap((q + 1)) < end) &&
			alTruthy(func() any {
				mb := alAt(code, alWrap((q + 1)))
				return ((mb >= 192) && (((alShr(mb, 3) & 7) == 1) || ((alShr(mb, 3) & 7) == 3)))
			}())) {
			mb := alAt(code, alWrap((q + 1)))
			rg := (alShr(mb, 3) & 7)
			rm := ((mb & 7) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }())
			if (rg == 1) {
				return xclIns(alWrap((n1 + 1)), 21, []any{rm}, nil, nil, -1, "rdgsbase")
			} else {
				return xclIns(alWrap((n1 + 1)), 21, nil, []any{rm}, nil, -1, "wrgsbase")
			}
		} else if (b == 31) {
			mr := xclModrm(code, alWrap((q + 1)), end, rex)
			if ((mr == nil) || (!((alAt(mr, 2) & 7) == 0))) {
				return xclBad(n1, "unmodeled 0x0f 0x1f")
			} else {
				return xclIns(alWrap((n1 + alAt(mr, 0))), 14, nil, nil, nil, -1, "nop")
			}
		} else if (b == 56) {
			return xclX860f38(code, p0, alWrap((q + 1)), end, pf, rex)
		} else if (b == 58) {
			return xclX860f3a(code, p0, alWrap((q + 1)), end, pf, rex)
		} else if (b == 162) {
			return xclIns(n1, 0, []any{0, 1, 2, 3}, []any{0, 1}, nil, -1, "cpuid")
		} else if ((b == 1) && (alWrap((q + 1)) < end) && (alAt(code, alWrap((q + 1))) == 208)) {
			return xclIns(alWrap((n1 + 1)), 0, []any{0, 2}, []any{1}, nil, -1, "xgetbv")
		} else if ((b >= 128) && (b < 144) && (!((pf & 1) == 0))) {
			return xclBad(n1, "operand-size prefixed near branch or return (vendor-dependent width)")
		} else if ((b >= 128) && (b < 144)) {
			if (alWrap((q + 5)) > end) {
				return xclBad(0, "truncated")
			} else {
				return xclJcc(
					alWrap((n1 + 4)),
					alWrap((alWrap((addr + alWrap((n1 + 4)))) + xclS32(code, alWrap((q + 1))))),
					xclX86Cls(alWrap((b - 128))),
					"jcc",
				)
			}
		} else if ((b >= 200) && (b < 208)) {
			r := (alWrap((b - 200)) | func() any { if ((rex & 1) == 0) { return 0 }; return 8 }())
			return xclIns(n1, 0, []any{r}, []any{r}, nil, -1, "bswap")
		} else {
			return xclX86Gpr0f(code, p0, q, end, pf, rex, b)
		}
	}
}

// Two-byte map GPR forms with ModRM (nop, cmov, setcc, imul, movzx/movsx, bsf/bsr/tzcnt/lzcnt, popcnt), else SSE.
func xclX86Gpr0f(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		n := alWrap((alWrap((q - p0)) + alWrap((1 + alAt(mr, 0)))))
		w := xclOw(pf, rex)
		gk := alAt(mr, 2)
		ek := []any{alAt(mr, 3)}
		bk := []any{xclB8(alAt(mr, 3), rex)}
		gs := func() any { if (w == 2) { return []any{gk} }; return nil }()
		if ((b == 31) && ((gk & 7) == 0)) {
			return xclIns(n, 14, nil, nil, nil, -1, "nop")
		} else if ((b >= 64) && (b < 80)) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{gk}, []any{gk, 80}, "cmov")
		} else if ((b >= 144) && (b < 160)) {
			return xclEop(n, 0, mr, bk, 1, true, true, nil, []any{80}, "setcc")
		} else if (b == 175) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{gk, 80}, []any{gk}, "imul")
		} else if ((b == 182) || (b == 190)) {
			return xclEop(n, 0, mr, bk, 1, true, nil, []any{gk}, gs, "movzx")
		} else if ((b == 183) || (b == 191)) {
			return xclEop(n, 0, mr, ek, 2, true, nil, []any{gk}, gs, "movzx")
		} else if ((b == 188) || (b == 189)) {
			return xclEop(n, 13, mr, ek, w, true, nil, []any{gk, 80}, []any{gk}, "bit scan")
		} else if ((b == 184) && (pf == 4)) {
			return xclEop(n, 0, mr, ek, w, true, nil, []any{gk, 80}, gs, "popcnt")
		} else {
			return xclX86Sse(code, p0, q, end, pf, rex, b)
		}
	}
}

// Legacy SSE operation at opcode byte q (ModRM at q + 1) in mode 0 = G op= E, 1 = G <- E, 2 = E <- G, 3 = flags,
// 4 = shift E by imm; eg / gg select GPR (else xmm) operands; isz immediate bytes; xs extra sources.
func xclXop(code string, p0 int64, q int64, end int64, rex int64, mode int64, w int64, isz int64, txt string, eg bool, gg bool, xs any) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated")
	} else {
		n := alWrap((alWrap((q - p0)) + alWrap((1 + alWrap((alAt(mr, 0) + isz))))))
		gk := func() any { if alTruthy(gg) { return alAt(mr, 2) }; return alWrap((16 + alAt(mr, 2))) }()
		ek := func() any { if alTruthy(eg) { return alAt(mr, 3) }; return alWrap((16 + alAt(mr, 3))) }()
		r3 := (alAt(mr, 1) == 3)
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else if (mode == 0) {
			return xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{gk}, alCons(gk, xs), txt)
		} else if (mode == 1) {
			return xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{gk}, xs, txt)
		} else if (mode == 2) {
			return xclEop(n, 0, mr, []any{ek}, w, nil, true, nil, []any{gk}, txt)
		} else if (mode == 3) {
			ins := xclEop(n, 0, mr, []any{ek}, w, true, nil, []any{80}, []any{gk}, txt)
			if (alTruthy(r3) && (gk == ek)) {
				return xclVd(ins)
			} else {
				return ins
			}
		} else if alTruthy(r3) {
			return xclIns(n, 0, []any{ek}, []any{ek}, nil, -1, txt)
		} else {
			return xclBad(n, "shift with a memory operand")
		}
	}
}

// True when the ModRM at q + 1 is a register form whose reg and rm fields name the same register.
func xclSameRr(code string, q int64, end int64) bool {
	return ((alWrap((q + 1)) < end) &&
		alTruthy(func() any {
			m := alAt(code, alWrap((q + 1)))
			return ((alShr(m, 6) == 3) && ((alShr(m, 3) & 7) == (m & 7)))
		}()))
}

// Legacy SSE two-byte map (pxor/pand/por/padd*/punpck*, movdqa/movdqu, pshufd, shifts, movd/movq, movups/movaps).
func xclX86Sse(code string, p0 int64, q int64, end int64, pf int64, rex int64, b int64) any {
	wq := func() any { if ((rex & 8) == 0) { return 4 }; return 8 }()
	rb := ((rex & 4) == alWrap(alShl((rex & 1), 2)))
	if ((pf == 1) &&
		alTruthy(member(b, []any{239})) &&
		alTruthy(xclSameRr(code, q, end)) &&
		alTruthy(rb)) {
		return xclPub(
			alWrap((alWrap((q - p0)) + 2)),
			[]any{alWrap((16 + ((alShr(alAt(code, alWrap((q + 1))), 3) & 7) | func() any { if ((rex & 4) == 0) { return 0 }; return 8 }())))},
			0,
			"pxor",
		)
	} else if ((pf == 1) &&
		alTruthy(member(
			b,
			[]any{212, 219, 223, 235, 239, 254, 250, 251, 108, 109, 98, 106, 97, 105, 244, 118, 102},
		))) {
		return xclXop(code, p0, q, end, rex, 0, 16, 0, "sse", nil, nil, nil)
	} else if (((pf == 1) || (pf == 4)) && (b == 111)) {
		return xclXop(code, p0, q, end, rex, 1, 16, 0, "movdqu", nil, nil, nil)
	} else if (((pf == 1) || (pf == 4)) && (b == 127)) {
		return xclXop(code, p0, q, end, rex, 2, 16, 0, "movdqu", nil, nil, nil)
	} else if ((!(pf == 0)) && (b == 112)) {
		return xclXop(code, p0, q, end, rex, 1, 16, 1, "pshufd", nil, nil, nil)
	} else if ((pf == 1) && ((b == 113) || (b == 114) || (b == 115))) {
		return xclXop(code, p0, q, end, rex, 4, 16, 1, "psh", nil, nil, nil)
	} else if ((pf == 1) && (b == 110)) {
		return xclXop(code, p0, q, end, rex, 1, wq, 0, "movd", true, nil, nil)
	} else if ((pf == 1) && (b == 126)) {
		return xclXop(code, p0, q, end, rex, 2, wq, 0, "movd", true, nil, nil)
	} else if ((pf == 4) && (b == 126)) {
		return xclXop(code, p0, q, end, rex, 1, 8, 0, "movq", nil, nil, nil)
	} else if ((pf == 1) && (b == 214)) {
		return xclXop(code, p0, q, end, rex, 2, 8, 0, "movq", nil, nil, nil)
	} else if ((pf == 0) && ((b == 16) || (b == 40))) {
		return xclXop(code, p0, q, end, rex, 1, 16, 0, "movups", nil, nil, nil)
	} else if ((pf == 0) && ((b == 17) || (b == 41))) {
		return xclXop(code, p0, q, end, rex, 2, 16, 0, "movups", nil, nil, nil)
	} else {
		return xclBad(alWrap((alWrap((q - p0)) + 1)), alCat("unknown opcode 0x0f 0x", xclHex(b)))
	}
}

// ADX preserves every flag except its own carry bit. The shared flags key joins all flags, so it is both read
// and written, even when the two explicit operands are public.
func xclX86Adx(code string, p0 int64, q int64, end int64, pf int64, rex int64) any {
	mr := xclModrm(code, alWrap((q + 1)), end, rex)
	if (mr == nil) {
		return xclBad(0, "truncated ADX operand")
	} else {
		g := alAt(mr, 2)
		n := alWrap((alWrap((alWrap((q - p0)) + 1)) + alAt(mr, 0)))
		return xclEop(
			n,
			0,
			mr,
			[]any{alAt(mr, 3)},
			func() any { if ((rex & 8) == 0) { return 4 }; return 8 }(),
			true,
			nil,
			[]any{g, 80},
			[]any{g, 80},
			func() any { if (pf == 1) { return "adcx" }; return "adox" }(),
		)
	}
}

// Three-byte map 0F 38 (ADX, pshufb, aesenc*, aesimc, ptest, sha1nexte/msg1/msg2, sha256rnds2/msg1/msg2).
func xclX860f38(code string, p0 int64, q int64, end int64, pf int64, rex int64) any {
	if (q >= end) {
		return xclBad(0, "truncated")
	} else {
		b := alAt(code, q)
		if ((b == 246) && ((pf == 1) || (pf == 4))) {
			return xclX86Adx(code, p0, q, end, pf, rex)
		} else if ((pf == 1) && alTruthy(member(b, []any{0, 220, 221, 222, 223, 4, 11, 28, 29, 30}))) {
			return xclXop(code, p0, q, end, rex, 0, 16, 0, "sse38", nil, nil, nil)
		} else if ((pf == 1) && (b == 219)) {
			return xclXop(code, p0, q, end, rex, 1, 16, 0, "aesimc", nil, nil, nil)
		} else if ((pf == 1) && (b == 23)) {
			return xclXop(code, p0, q, end, rex, 3, 16, 0, "ptest", nil, nil, nil)
		} else if ((pf == 0) && ((b == 200) || (b == 201) || (b == 202))) {
			return xclXop(code, p0, q, end, rex, 0, 16, 0, "sha1", nil, nil, nil)
		} else if ((pf == 0) && (b == 203)) {
			return xclXop(code, p0, q, end, rex, 0, 16, 0, "sha256rnds2", nil, nil, []any{16})
		} else if ((pf == 0) && ((b == 204) || (b == 205))) {
			return xclXop(code, p0, q, end, rex, 0, 16, 0, "sha256msg", nil, nil, nil)
		} else {
			return xclBad(alWrap((alWrap((q - p0)) + 1)), alCat("unknown opcode 0x0f 0x38 0x", xclHex(b)))
		}
	}
}

// Three-byte map 0F 3A (palignr, pclmulqdq, aeskeygenassist, pblendw, sha1rnds4).
func xclX860f3a(code string, p0 int64, q int64, end int64, pf int64, rex int64) any {
	if (q >= end) {
		return xclBad(0, "truncated")
	} else {
		b := alAt(code, q)
		if ((pf == 1) && alTruthy(member(b, []any{15, 68, 14}))) {
			return xclXop(code, p0, q, end, rex, 0, 16, 1, "sse3a", nil, nil, nil)
		} else if ((pf == 1) && (b == 223)) {
			return xclXop(code, p0, q, end, rex, 1, 16, 1, "aeskeygenassist", nil, nil, nil)
		} else if ((pf == 0) && (b == 204)) {
			return xclXop(code, p0, q, end, rex, 0, 16, 1, "sha1rnds4", nil, nil, nil)
		} else {
			return xclBad(alWrap((alWrap((q - p0)) + 1)), alCat("unknown opcode 0x0f 0x3a 0x", xclHex(b)))
		}
	}
}

// VEX prefix (C4 / C5 at q): decode the fields and dispatch the opcode.
func xclX86Vex(code string, p0 int64, q int64, end int64) any {
	three := (alAt(code, q) == 196)
	if (alWrap((q + func() any { if alTruthy(three) { return 4 }; return 3 }())) >= end) {
		return xclBad(0, "truncated")
	} else {
		b1 := alAt(code, alWrap((q + 1)))
		b2 := func() any { if alTruthy(three) { return alAt(code, alWrap((q + 2))) }; return b1 }()
		r := func() any { if ((b1 & 128) == 0) { return 4 }; return 0 }()
		x := func() any { if (alTruthy(three) && ((b1 & 64) == 0)) { return 2 }; return 0 }()
		bb := func() any { if (alTruthy(three) && ((b1 & 32) == 0)) { return 1 }; return 0 }()
		mm := func() any { if alTruthy(three) { return (b1 & 31) }; return 1 }()
		w := func() any { if (alTruthy(three) && (b2 >= 128)) { return 8 }; return 0 }()
		vvvv := ((alShr(b2, 3) & 15) ^ 15)
		l := (alShr(b2, 2) & 1)
		pp := (b2 & 3)
		return xclVexOp(
			code,
			p0,
			alWrap((q + func() any { if alTruthy(three) { return 3 }; return 2 }())),
			end,
			(320 | (w | (r | (x | bb)))),
			mm,
			pp,
			l,
			vvvv,
		)
	}
}

// Vector operand keys of register n (both halves when l = 1).
func xclVk(n int64, l int64) any {
	if (l == 1) {
		return []any{alWrap((16 + n)), alWrap((48 + n))}
	} else {
		return []any{alWrap((16 + n))}
	}
}

// VEX operand form of (map, pp, opcode): 1 rvm, 2 rm, 3 vmi (shift imm), 4 mr (store / extract), 5 vptest,
// 6 rorx, 7 andn, 8 mulx, 9 vmovd/q xmm <- gpr, 10 vmovd/q gpr <- xmm; 0 unmodeled.
func xclVexForm(mm int64, pp int64, o int64) int64 {
	if ((mm == 1) && (pp == 1)) {
		if alTruthy(member(
			o,
			[]any{
				212,
				219,
				223,
				235,
				239,
				254,
				250,
				251,
				108,
				109,
				98,
				106,
				97,
				105,
				244,
				118,
				102,
				252,
				213,
				214,
			},
		)) {
			if (o == 214) {
				return 4
			} else {
				return 1
			}
		} else if ((o == 111) || (o == 112)) {
			return 2
		} else if alTruthy(member(o, []any{113, 114, 115})) {
			return 3
		} else if (o == 127) {
			return 4
		} else if (o == 110) {
			return 9
		} else if (o == 126) {
			return 10
		} else {
			return 0
		}
	} else if ((mm == 1) && (pp == 2)) {
		if ((o == 111) || (o == 126)) {
			return 2
		} else if (o == 127) {
			return 4
		} else {
			return 0
		}
	} else if ((mm == 1) && (pp == 0)) {
		if (o == 87) {
			return 1
		} else if ((o == 16) || (o == 40)) {
			return 2
		} else if ((o == 17) || (o == 41)) {
			return 4
		} else {
			return 0
		}
	} else if ((mm == 2) && (pp == 1)) {
		if alTruthy(member(
			o,
			[]any{0, 220, 221, 222, 223, 40, 64, 54, 69, 70, 71, 11, 43, 57, 59, 61, 63, 62, 4, 28, 29, 30},
		)) {
			return 1
		} else if alTruthy(member(o, []any{88, 89, 90, 37, 24, 25, 32, 33, 35, 36})) {
			return 2
		} else if (o == 23) {
			return 5
		} else {
			return 0
		}
	} else if ((mm == 2) && (pp == 0) && (o == 242)) {
		return 7
	} else if ((mm == 2) && (pp == 3) && (o == 246)) {
		return 8
	} else if ((mm == 3) && (pp == 1)) {
		if alTruthy(member(o, []any{15, 68, 70, 56, 2, 14, 0, 1})) {
			if (o <= 1) {
				return 2
			} else {
				return 1
			}
		} else if (o == 57) {
			return 4
		} else {
			return 0
		}
	} else if ((mm == 3) && (pp == 3) && (o == 240)) {
		return 6
	} else {
		return 0
	}
}

// VEX instruction at opcode byte q (rexlike carries W/R/X/B), length-checked.
func xclVexOp(code string, p0 int64, q int64, end int64, rx int64, mm int64, pp int64, l int64, v int64) any {
	o := alAt(code, q)
	n1 := alWrap((alWrap((q - p0)) + 1))
	if ((mm == 1) && (o == 119)) {
		return xclPub(
			n1,
			func() any { if (l == 1) { return xclRange(16, 32, reverse(xclRange(48, 64, nil))) }; return xclRange(48, 64, nil) }(),
			0,
			func() any { if (l == 1) { return "vzeroall" }; return "vzeroupper" }(),
		)
	} else {
		f := xclVexForm(mm, pp, o)
		mr := xclModrm(code, alWrap((q + 1)), end, rx)
		if ((f == 0) || (mr == nil) || ((f == 8) && (!(l == 0)))) {
			return xclBad(n1, alCat("unmodeled VEX opcode map ", alStr(mm), " 0x", xclHex(o)))
		} else {
			isz := func() any { if ((mm == 3) || ((mm == 1) && (o >= 112) && (o <= 115))) { return 1 }; return 0 }()
			n := alWrap((n1 + alWrap((alAt(mr, 0) + isz))))
			if (alWrap((p0 + n)) > end) {
				return xclBad(0, "truncated")
			} else {
				return xclVexBuild(
					n,
					f,
					mr,
					o,
					l,
					v,
					func() any { if ((rx & 8) == 0) { return 4 }; return 8 }(),
					((f == 1) && (mm == 1) && ((o == 239) || (o == 87))),
				)
			}
		}
	}
}

// Build the record of a decoded VEX instruction of form f (see `xcl-vex-form`).
func xclVexBuild(n int64, f int64, mr any, o int64, l int64, v int64, wq int64, zp bool) any {
	g := alAt(mr, 2)
	e := alAt(mr, 3)
	r3 := (alAt(mr, 1) == 3)
	vw := func() any { if (l == 1) { return 32 }; return 16 }()
	zd := func() any { if (l == 1) { return nil }; return []any{alWrap((48 + g))} }()
	ek := func() any { if alTruthy(r3) { return xclVk(e, l) }; return nil }()
	if (alTruthy(zp) && alTruthy(r3) && (v == e)) {
		return xclPub(n, []any{alWrap((16 + g)), alWrap((48 + g))}, 0, "vpxor")
	} else if (f == 1) {
		return vecSet(xclEop(n, 0, mr, ek, vw, true, nil, xclVk(g, l), xclVk(v, l), "vex"), 8, zd)
	} else if (f == 2) {
		return vecSet(
			xclEop(
				n,
				0,
				mr,
				ek,
				func() any { if (o == 126) { return 8 }; return vw }(),
				true,
				nil,
				xclVk(g, l),
				nil,
				"vex",
			),
			8,
			zd,
		)
	} else if (f == 3) {
		if alTruthy(r3) {
			return vecSet(
				xclIns(n, 0, xclVk(v, l), ek, nil, -1, "vshift"),
				8,
				func() any { if (l == 1) { return nil }; return []any{alWrap((48 + v))} }(),
			)
		} else {
			return xclBad(n, "vex shift with memory")
		}
	} else if (f == 4) {
		if (o == 57) {
			return vecSet(
				xclEop(
					n,
					0,
					mr,
					func() any { if alTruthy(r3) { return []any{alWrap((16 + e))} }; return nil }(),
					16,
					nil,
					true,
					nil,
					xclVk(g, 1),
					"vextracti128",
				),
				8,
				func() any { if alTruthy(r3) { return []any{alWrap((48 + e))} }; return nil }(),
			)
		} else {
			return vecSet(
				xclEop(
					n,
					0,
					mr,
					ek,
					func() any { if (o == 214) { return 8 }; return vw }(),
					nil,
					true,
					nil,
					xclVk(g, l),
					"vmov",
				),
				8,
				func() any { if (alTruthy(r3) && (l == 0)) { return []any{alWrap((48 + e))} }; return nil }(),
			)
		}
	} else if (f == 5) {
		ins := xclEop(n, 0, mr, ek, vw, true, nil, []any{80}, xclVk(g, l), "vptest")
		if (alTruthy(r3) && (g == e)) {
			return xclVd(ins)
		} else {
			return ins
		}
	} else if (f == 6) {
		return xclEop(n, 0, mr, []any{e}, wq, true, nil, []any{g}, nil, "rorx")
	} else if (f == 7) {
		return xclEop(n, 0, mr, []any{e}, wq, true, nil, []any{g, 80}, []any{v}, "andn")
	} else if (f == 8) {
		return xclEop(n, 0, mr, []any{e}, wq, true, nil, []any{g, v}, []any{2}, "mulx")
	} else if (f == 9) {
		return vecSet(
			xclEop(n, 0, mr, []any{e}, wq, true, nil, []any{alWrap((16 + g))}, nil, "vmovd"),
			8,
			[]any{alWrap((48 + g))},
		)
	} else {
		return xclEop(n, 0, mr, []any{e}, wq, nil, true, nil, []any{alWrap((16 + g))}, "vmovd")
	}
}

// EVEX (62 at q): unmasked, no broadcast / rounding, L'L <= 2 (xmm, ymm, zmm) and registers 0..31; the high key of a
// vector register covers all of its bits above 127. Only the opcodes of `xcl-evex-form` are modeled (fail closed).
func xclX86Evex(code string, p0 int64, q int64, end int64) any {
	if (alWrap((q + 5)) >= end) {
		return xclBad(0, "truncated")
	} else {
		e0 := alAt(code, alWrap((q + 1)))
		e1 := alAt(code, alWrap((q + 2)))
		e2 := alAt(code, alWrap((q + 3)))
		w := alShr(e1, 7)
		ll := (alShr(e2, 5) & 3)
		v := (((alShr(e1, 3) & 15) ^ 15) | func() any { if ((e2 & 8) == 0) { return 16 }; return 0 }())
		rx := (320 | (alWrap(alShl(w, 3)) | (func() any { if ((e0 & 128) == 0) { return 4 }; return 0 }() | (func() any { if ((e0 & 64) == 0) { return 2 }; return 0 }() | func() any { if ((e0 & 32) == 0) { return 1 }; return 0 }()))))
		if ((!((e0 & 12) == 0)) || ((e1 & 4) == 0) || (!((e2 & 151) == 0)) || (ll > 2)) {
			return xclBad(
				alWrap((alWrap((q - p0)) + 5)),
				"unmodeled EVEX instruction (masking, broadcast, rounding or reserved bits)",
			)
		} else {
			return xclEvexOp(code, p0, alWrap((q + 4)), end, rx, (e0 & 3), (e1 & 3), ll, v, e0)
		}
	}
}

// EVEX operand form of (map, pp, opcode, w) as in `xcl-vex-form` (1 rvm, 2 rm, 3 vmi shift, 4 mr) and the memory operand
// size for vector length ll: (pair form size), form 0 = unmodeled. Full-vector operands have size 16 << ll; the
// 128 / 256-bit broadcast, insert and extract forms have their fixed tuple size, and W-sensitive T1S forms validate W.
func xclEvexForm(mm int64, pp int64, o int64, ll int64, w int64) struct{ Head int64; Tail int64 } {
	fv := alWrap(alShl(16, ll))
	w1 := (!(w == 0))
	if ((mm == 1) && (pp == 1)) {
		if alTruthy(member(o, []any{239, 254, 212, 219, 235, 223, 108, 109, 98, 106, 244, 250, 251})) {
			return struct{ Head int64; Tail int64 }{Head: 1, Tail: fv}
		} else if ((o == 111) || (o == 112)) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: fv}
		} else if alTruthy(member(o, []any{113, 114, 115})) {
			return struct{ Head int64; Tail int64 }{Head: 3, Tail: fv}
		} else if (o == 127) {
			return struct{ Head int64; Tail int64 }{Head: 4, Tail: fv}
		} else if ((o == 214) && (ll == 0) && alTruthy(w1)) {
			return struct{ Head int64; Tail int64 }{Head: 4, Tail: 8}
		} else if ((o == 110) && (ll == 0)) {
			return struct{ Head int64; Tail int64 }{Head: 9, Tail: func() any { if alTruthy(w1) { return 8 }; return 4 }()}
		} else if ((o == 126) && (ll == 0)) {
			return struct{ Head int64; Tail int64 }{Head: 10, Tail: func() any { if alTruthy(w1) { return 8 }; return 4 }()}
		} else {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		}
	} else if ((mm == 1) && (pp == 2)) {
		if (o == 111) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: fv}
		} else if ((o == 126) && (ll == 0) && alTruthy(w1)) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: 8}
		} else if (o == 127) {
			return struct{ Head int64; Tail int64 }{Head: 4, Tail: fv}
		} else {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		}
	} else if ((mm == 2) && (pp == 1)) {
		if alTruthy(member(o, []any{0, 220, 221, 222, 223, 64, 180, 181})) {
			return struct{ Head int64; Tail int64 }{Head: 1, Tail: fv}
		} else if ((o == 88) && (!alTruthy(w1))) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: 4}
		} else if ((o == 89) && alTruthy(w1)) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: 8}
		} else if ((o == 90) && (ll > 0)) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: 16}
		} else {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		}
	} else if ((mm == 3) && (pp == 1)) {
		if alTruthy(member(o, []any{68, 37, 67, 3, 15})) {
			return struct{ Head int64; Tail int64 }{Head: 1, Tail: fv}
		} else if ((o == 0) && (ll > 0) && alTruthy(w1)) {
			return struct{ Head int64; Tail int64 }{Head: 2, Tail: fv}
		} else if (o == 56) {
			return struct{ Head int64; Tail int64 }{Head: 1, Tail: 16}
		} else if (o == 58) {
			return struct{ Head int64; Tail int64 }{Head: 1, Tail: 32}
		} else if (o == 57) {
			return struct{ Head int64; Tail int64 }{Head: 4, Tail: 16}
		} else if (o == 59) {
			return struct{ Head int64; Tail int64 }{Head: 4, Tail: 32}
		} else {
			return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
		}
	} else {
		return struct{ Head int64; Tail int64 }{Head: 0, Tail: 0}
	}
}

// EVEX instruction at opcode byte q: extend ModRM.reg by EVEX.R' and a register rm by EVEX.X (rejecting EVEX.X == 0
// on GPR rm forms 9/10), scale a disp8 by the memory operand size, build through `xcl-vex-build`, then set the exact
// memory width; vpternlog and vpmadd52 also read their destination.
func xclEvexOp(code string, p0 int64, q int64, end int64, rx int64, mm int64, pp int64, ll int64, v int64, e0 int64) any {
	o := alAt(code, q)
	n1 := alWrap((alWrap((q - p0)) + 1))
	fs := xclEvexForm(mm, pp, o, ll, (alShr(rx, 3) & 1))
	f := alHead(fs)
	nm := alTail(fs)
	mr0 := xclModrm(code, alWrap((q + 1)), end, rx)
	if ((f == 0) ||
		(mr0 == nil) ||
		((mm == 2) && (o == 90) && (alAt(mr0, 1) == 3)) ||
		(((f == 9) || (f == 10)) && (alAt(mr0, 1) == 3) && ((e0 & 64) == 0))) {
		return xclBad(n1, alCat("unmodeled EVEX opcode map ", alStr(mm), " 0x", xclHex(o)))
	} else {
		r3 := (alAt(mr0, 1) == 3)
		m0 := alAt(mr0, 4)
		l := func() any { if (ll > 0) { return 1 }; return 0 }()
		g := (alAt(mr0, 2) | func() any { if ((e0 & 16) == 0) { return 16 }; return 0 }())
		e := func() any { if (alTruthy(r3) && (!((f == 9) || (f == 10)))) { return (alAt(mr0, 3) | func() any { if ((e0 & 64) == 0) { return 16 }; return 0 }()) }; return alAt(mr0, 3) }()
		mem := func() any { if ((!alTruthy(r3)) && (alAt(mr0, 1) == 1)) { return vecSet(m0, 2, alWrap((alAt(m0, 2) * nm))) }; return m0 }()
		isz := func() any { if ((mm == 3) || ((mm == 1) && (o >= 112) && (o <= 115))) { return 1 }; return 0 }()
		n := alWrap((n1 + alWrap((alAt(mr0, 0) + isz))))
		if (alWrap((p0 + n)) > end) {
			return xclBad(0, "truncated")
		} else {
			ins := xclVexBuild(
				n,
				f,
				[]any{alAt(mr0, 0), alAt(mr0, 1), g, e, mem},
				o,
				l,
				v,
				4,
				((f == 1) && (mm == 1) && (o == 239)),
			)
			im := alAt(ins, 4)
			ins1 := func() any { if (im == nil) { return ins }; return vecSet(ins, 4, xclMemw(im, nm, alAt(im, 4))) }()
			if (((mm == 3) && (o == 37)) || ((mm == 2) && ((o == 180) || (o == 181)))) {
				return vecSet(ins1, 3, xavAppendFast(xclVk(g, l), alAt(ins1, 3)))
			} else {
				return ins1
			}
		}
	}
}

// Lowercase hexadecimal rendering of a non-negative integer.
func xclHex(n int64) string {
	if (n < 16) {
		return alSub("0123456789abcdef", n, alWrap((n + 1)))
	} else {
		return alCat(xclHex(alShr(n, 4)), xclHex((n & 15)))
	}
}

// Bytes of an even-length hex string (whitespace ignored), nil when malformed.
func xclUnhex(s string, i int64, acc any) any {
	if (i >= alLen(s)) {
		return bytesConcat(reverse(acc))
	} else if alTruthy(xavIsWs(alAt(s, i))) {
		return xclUnhex(s, alWrap((i + 1)), acc)
	} else if ((alWrap((i + 1)) < alLen(s)) &&
		alTruthy(xavIsHexCharP(alAt(s, i))) &&
		alTruthy(xavIsHexCharP(alAt(s, alWrap((i + 1)))))) {
		return xclUnhex(
			s,
			alWrap((i + 2)),
			alCons(bytesByte(alWrap((alWrap((16 * xavHexVal(alAt(s, i)))) + xavHexVal(alAt(s, alWrap((i + 1))))))), acc),
		)
	} else {
		return nil
	}
}

// NUL-terminated string at offset o.
func xclCstr(s string, o int64) string {
	e := stringFind(s, bytesByte(0), o)
	if (e < 0) {
		return ""
	} else {
		return alSub(s, o, e)
	}
}

// Section header field reader: (vec type flags addr off size link) of section i.
func xclShdr(s string, shoff int64, i int64) any {
	h := alWrap((shoff + alWrap((i * 64))))
	return []any{
		bytesU32At(s, alWrap((h + 4))),
		bytesU64At(s, alWrap((h + 8))),
		bytesU64At(s, alWrap((h + 16))),
		bytesU64At(s, alWrap((h + 24))),
		bytesU64At(s, alWrap((h + 32))),
		bytesU32At(s, alWrap((h + 40))),
	}
}

// Index of the first SYMTAB section at or after i, or -1.
func xclFindSymtab(s string, shoff int64, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if (alAt(xclShdr(s, shoff, i), 0) == 2) {
		return i
	} else {
		return xclFindSymtab(s, shoff, alWrap((i + 1)), n)
	}
}

// Verify that virtual range [va, va + sz) maps uniquely into one executable file-backed PT_LOAD at file offset foff
// with no other PT_LOAD overlapping any 4 KiB loader page intersecting [va, va + sz).
func xclPtloadOk(s string, phoff int64, phent int64, phnum int64, i int64, va int64, sz int64, foff int64, hits int64) bool {
	if (i >= phnum) {
		return (hits == 1)
	} else {
		p := alWrap((phoff + alWrap((i * phent))))
		pt := bytesU32At(s, p)
		if (!(pt == 1)) {
			return xclPtloadOk(s, phoff, phent, phnum, alWrap((i + 1)), va, sz, foff, hits)
		} else {
			pf := bytesU32At(s, alWrap((p + 4)))
			po := bytesU64At(s, alWrap((p + 8)))
			pv := bytesU64At(s, alWrap((p + 16)))
			pfsz := bytesU64At(s, alWrap((p + 32)))
			pmsz := bytesU64At(s, alWrap((p + 40)))
			end := alWrap((va + sz))
			pve := alWrap((pv + pmsz))
			pfe := alWrap((po + pfsz))
			vaPg := (va & -4096)
			endPg := (alWrap((end + 4095)) & -4096)
			pvPg := (pv & -4096)
			pvePg := (alWrap((pve + 4095)) & -4096)
			if ((po < 0) ||
				(pv < 0) ||
				(pfsz < 0) ||
				(pmsz < 0) ||
				(pfsz > pmsz) ||
				(pve < pv) ||
				(pfe < po) ||
				(pfe > alLen(s)) ||
				(va < 0) ||
				(end < va) ||
				(endPg < vaPg) ||
				(pvePg < pvPg)) {
				return nil
			} else if ((endPg <= pvPg) || (vaPg >= pvePg)) {
				return xclPtloadOk(s, phoff, phent, phnum, alWrap((i + 1)), va, sz, foff, hits)
			} else if ((!((pf & 1) == 0)) &&
				(va >= 0) &&
				(end >= va) &&
				(va >= pv) &&
				(end <= alWrap((pv + pfsz))) &&
				(alWrap((po + alWrap((va - pv)))) == foff)) {
				return xclPtloadOk(s, phoff, phent, phnum, alWrap((i + 1)), va, sz, foff, alWrap((hits + 1)))
			} else {
				return nil
			}
		}
	}
}

// Collect executable STT_FUNC symbols: map name -> (vec file-offset address size), or 'dup if distinct ranges share a name.
func xclSyms(s string, shoff int64, shnum int64, so int64, stro int64, phoff int64, phent int64, phnum int64, i int64, n int64, acc any) any {
	if (i >= n) {
		return acc
	} else {
		e := alWrap((so + alWrap((i * 24))))
		shndx := bytesU16At(s, alWrap((e + 6)))
		val := bytesU64At(s, alWrap((e + 8)))
		sz := bytesU64At(s, alWrap((e + 16)))
		ok := (((alAt(s, alWrap((e + 4))) & 15) == 2) && (shndx > 0) && (shndx < shnum))
		sh := func() any { if alTruthy(ok) { return xclShdr(s, shoff, shndx) }; return nil }()
		foff := func() any { if alTruthy(ok) { return alWrap((alAt(sh, 3) + alWrap((val - alAt(sh, 2))))) }; return 0 }()
		good := alAnd(
			ok,
			func() any {
				return alAnd(
					(!((alAt(sh, 1) & 4) == 0)),
					func() any {
						return alAnd(
							(sz > 0),
							func() any {
								return alAnd(
									(val >= alAt(sh, 2)),
									func() any {
										return alAnd(
											(alWrap((val + sz)) <= alWrap((alAt(sh, 2) + alAt(sh, 4)))),
											func() any {
												return alAnd(
													(alWrap((foff + sz)) <= alLen(s)),
													func() any {
														return alOr(
															(phnum == 0),
															func() any {
																return xclPtloadOk(s, phoff, phent, phnum, 0, val, sz, foff, 0)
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
		nm := func() any { if alTruthy(ok) { return xclCstr(s, alWrap((stro + bytesU32At(s, e)))) }; return "" }()
		rec := func() any { if alTruthy(good) { return []any{foff, val, sz, shndx} }; return alSym("bad") }()
		prev := func() any { if alTruthy(ok) { return alGet(acc, nm) }; return nil }()
		nextV := func() any {
			if (!alTruthy(good)) {
				return alSym("bad")
			} else if alEq(prev, alSym("bad")) {
				return alSym("bad")
			} else if ((prev == nil) || alEqual(prev, rec)) {
				return rec
			} else {
				return alSym("dup")
			}
		}()
		return xclSyms(
			s,
			shoff,
			shnum,
			so,
			stro,
			phoff,
			phent,
			phnum,
			alWrap((i + 1)),
			n,
			func() any { if (alTruthy(ok) && (alLen(nm) > 0)) { return alPut(acc, nm, nextV) }; return acc }(),
		)
	}
}

// Parse an ELF64 little-endian image: (vec arch syms) or an error string.
func xclElf(s string) any {
	if ((alLen(s) < 64) ||
		(!(alEqual(alSub(s, 0, 4), alCat(bytesByte(127), "ELF")))) ||
		(!(alAt(s, 4) == 2)) ||
		(!(alAt(s, 5) == 1))) {
		return "not an ELF64 little-endian file"
	} else {
		etype := bytesU16At(s, 16)
		mach := bytesU16At(s, 18)
		phoff := bytesU64At(s, 32)
		phent := bytesU16At(s, 54)
		phnum := bytesU16At(s, 56)
		shoff := bytesU64At(s, 40)
		shnum := bytesU16At(s, 60)
		arch := func() any {
			if (mach == 62) {
				return "x86-64"
			} else if (mach == 183) {
				return "aarch64"
			} else {
				return nil
			}
		}()
		if (arch == nil) {
			return "unsupported ELF machine (expected x86-64 or AArch64)"
		} else if ((!(etype == 1)) &&
			((phnum == 0) ||
				(phent < 56) ||
				(phoff < 0) ||
				(alWrap((phnum * phent)) > alWrap((alLen(s) - phoff))))) {
			return "missing or truncated ELF program headers"
		} else if (shnum == 0) {
			return "no section headers and no .symtab (build the binary with -g)"
		} else if (alWrap((shoff + alWrap((shnum * 64)))) > alLen(s)) {
			return "truncated section headers"
		} else {
			si := xclFindSymtab(s, shoff, 0, shnum)
			if (si < 0) {
				return "no .symtab (build the binary with -g)"
			} else {
				sh := xclShdr(s, shoff, si)
				lk := alAt(sh, 5)
				if ((lk >= shnum) || (alWrap((alAt(sh, 3) + alAt(sh, 4))) > alLen(s))) {
					return "corrupt .symtab"
				} else {
					return []any{
						arch,
						xclSyms(
							s,
							shoff,
							shnum,
							alAt(sh, 3),
							alAt(xclShdr(s, shoff, lk), 3),
							phoff,
							phent,
							func() any { if (etype == 1) { return 0 }; return phnum }(),
							0,
							alWrap(alDiv(alAt(sh, 4), 24)),
							map[any]any{},
						),
						xclElfTextRelas(s, shoff, shnum, etype),
					}
				}
			}
		}
	}
}

// Print one leaf verdict line (and its errors); returns ok-p.
// !caps: !io
func xclReport(arch string, sym string, r any, size int64) bool {
	if alTruthy(alAt(r, 0)) {
		print(alCat("CT-LEAF PASS ", arch, " ", sym, ": ", alStr(alAt(r, 2)), " insns, ", alStr(size), " B, ", alStr(alAt(r, 3)), " verdict branch(es)"))
	} else {
		print(alCat("CT-LEAF FAIL ", arch, " ", sym, ": ", alStr(xavListLen(alAt(r, 1))), " violation(s)"))
		xclPrintAll(alAt(r, 1))
	}
	return alAt(r, 0)
}

// Audit each name of names found in syms; missing names fail when required.
// !caps: !io
func xclRunSyms(s string, arch string, syms any, asym any, relas any, names any, req bool, ok bool, cnt int64) struct{ Head bool; Tail int64 } {
	if (names == nil) {
		return struct{ Head bool; Tail int64 }{Head: ok, Tail: cnt}
	} else {
		nm := alHead(names)
		e := alGet(syms, alHead(names))
		if (e == nil) {
			if alTruthy(req) {
				print(alCat("CT-LEAF FAIL ", arch, " ", nm, ": symbol not found"))
				return xclRunSyms(s, arch, syms, asym, relas, alTail(names), req, nil, cnt)
			} else {
				return xclRunSyms(s, arch, syms, asym, relas, alTail(names), req, ok, cnt)
			}
		} else if alEq(e, alSym("dup")) {
			print(alCat("CT-LEAF FAIL ", arch, " ", nm, ": duplicate executable symbol definitions"))
			return xclRunSyms(s, arch, syms, asym, relas, alTail(names), req, nil, alWrap((cnt + 1)))
		} else if alEq(e, alSym("bad")) {
			print(alCat("CT-LEAF FAIL ", arch, " ", nm, ": symbol failed executable PT_LOAD/section validation"))
			return xclRunSyms(s, arch, syms, asym, relas, alTail(names), req, nil, alWrap((cnt + 1)))
		} else {
			pol := func() any {
				p := xclPolicy(arch, nm)
				if (p == nil) {
					return []any{2, 0}
				} else {
					return p
				}
			}()
			r := xclAuditEx(s, alAt(e, 0), alAt(e, 2), alAt(e, 1), arch, nm, pol, asym, relas)
			return xclRunSyms(
				s,
				arch,
				syms,
				asym,
				relas,
				alTail(names),
				req,
				alAnd(xclReport(arch, nm, r, alAt(e, 2)), func() any { return ok }),
				alWrap((cnt + 1)),
			)
		}
	}
}

// --ct-leaf <elf>: audit every known leaf present (and every --leaf name, which must be present). True on success.
// !caps: (!io !fs-ro !try)
func xclRunElf(path string, want any) bool {
	rf := xaTry(
		func() string {
			return readFile(path)
		},
	)
	if (!(vecp(rf) && alEq(alAt(rf, 0), alSym("ok")))) {
		print(alCat("CT-LEAF FAIL ", path, ": read error: ", alStr(func() any { if vecp(rf) { return alAt(rf, 1) }; return rf }())))
		return nil
	} else {
		s := alAt(rf, 1)
		pe := xclElf(s)
		if stringp(pe) {
			print(alCat("CT-LEAF FAIL ", path, ": ", pe))
			return nil
		} else {
			arch := alAt(pe, 0)
			syms := alAt(pe, 1)
			relas := alAt(pe, 2)
			wantSh := func() any { if (vecp(relas) && (alAt(relas, 0) == 1)) { return alAt(relas, 1) }; return -1 }()
			asym := xclAddrSymMapSec(syms, wantSh)
			r := func() any { if (want == nil) { return xclRunSyms(s, arch, syms, asym, relas, xclKnownLeaves(arch), nil, true, 0) }; return xclRunSyms(s, arch, syms, asym, relas, want, true, true, 0) }()
			print(alCat("CT-LEAF SUMMARY ", arch, " ", path, ": ", alStr(alTail(r)), " leaves audited, ", func() any { if alTruthy(alHead(r)) { return "all pass" }; return "FAIL" }()))
			return (alTruthy(alHead(r)) && (alTail(r) > 0))
		}
	}
}

// --ct-leaf-hex <hex>: audit a raw instruction stream for arch under the policy of leaf name nm (default: pointer
// arguments, no verdict branches). True on success.
// !caps: !io
func xclRunHex(hex string, arch string, nm any) bool {
	code := xclUnhex(hex, 0, nil)
	if ((code == nil) || (alLen(code) == 0)) {
		print("CT-LEAF FAIL hex: malformed or empty hex stream")
		return nil
	} else {
		name := func() any { if (nm == nil) { return "hex" }; return nm }()
		pol := func() any {
			p := func() any { if (nm == nil) { return nil }; return xclPolicy(arch, nm) }()
			if (p == nil) {
				return []any{2, 0}
			} else {
				return p
			}
		}()
		return xclReport(arch, name, xclAudit(code, 0, alLen(code), 4194304, arch, name, pol), alLen(code))
	}
}

