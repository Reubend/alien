// [Alien pure view (go) | 234 fns, 0 structs | 0 effectful]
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
func alVecFromList(xs any) []any {
	if s, ok := xs.([]any); ok {
		out := make([]any, len(s))
		copy(out, s)
		return out
	}
	var out []any
	for p, ok := xs.(AlPair); ok; p, ok = xs.(AlPair) {
		out = append(out, p.Head)
		xs = p.Tail
	}
	return out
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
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

// Extracts all vreg IDs from a MIR operand list for per-block use/def scanning.
func xaAirRaLivOpndsVids(opnds any, acc any) any {
	if (opnds == nil) {
		return acc
	} else {
		return xaAirRaLivOpndsVids(alTail(opnds), alCons(alVecRef(alHead(opnds), 1), acc))
	}
}

// Records upward-exposed uses directly from MIR use operands without allocating an intermediate vid list.
func xaAirRaLivScanUseOpnds(opnds any, defM any, useM any, useAcc any) any {
	if (opnds == nil) {
		return alCons(useM, useAcc)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!(alHas(defM, v))) && (!(alHas(useM, v)))) {
			return xaAirRaLivScanUseOpnds(alTail(opnds), defM, alPut(useM, v, true), alCons(v, useAcc))
		} else {
			return xaAirRaLivScanUseOpnds(alTail(opnds), defM, useM, useAcc)
		}
	}
}

// Records block definitions directly from MIR def operands without allocating an intermediate vid list.
func xaAirRaLivScanDefOpnds(opnds any, defM any, defAcc any) any {
	if (opnds == nil) {
		return alCons(defM, defAcc)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if (!(alHas(defM, v))) {
			return xaAirRaLivScanDefOpnds(alTail(opnds), alPut(defM, v, true), alCons(v, defAcc))
		} else {
			return xaAirRaLivScanDefOpnds(alTail(opnds), defM, defAcc)
		}
	}
}

// Computes a block's sorted `(use-set . def-set)` summary by scanning its MIR instructions forward.
func xaAirRaLivBlkUdInsts(minsts any, i any, n any, useM any, defM any, useAcc any, defAcc any) any {
	if (i >= n) {
		return alCons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc))
	} else {
		mi := alVecRef(minsts, i)
		r1 := xaAirRaLivScanUseOpnds(alVecRef(mi, 1), defM, useM, useAcc)
		r2 := xaAirRaLivScanDefOpnds(alVecRef(mi, 2), defM, defAcc)
		return xaAirRaLivBlkUdInsts(minsts, alWrap((i + 1)), n, alHead(r1), alHead(r2), alTail(r1), alTail(r2))
	}
}

// Prepends the use operands of `opnds` not defined earlier in the block (`defs`, a plain list) to `acc`.
func xaAirRaLivSmallUses(opnds any, defs any, acc any) any {
	if (opnds == nil) {
		return acc
	} else {
		v := alVecRef(alHead(opnds), 1)
		return xaAirRaLivSmallUses(
			alTail(opnds),
			defs,
			func() any { if alTruthy(xaAirLDualHasIxP(v, defs)) { return acc }; return alCons(v, acc) }(),
		)
	}
}

// Small-block form of xa-air-ra-liv-blk-ud-insts with plain lists for the def set (a short block's linear membership
// test beats map updates); the final sorted sets are identical.
func xaAirRaLivSmallUdInsts(minsts any, i any, n any, useAcc any, defAcc any) any {
	if (i >= n) {
		return alCons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc))
	} else {
		mi := alVecRef(minsts, i)
		return xaAirRaLivSmallUdInsts(
			minsts,
			alWrap((i + 1)),
			n,
			xaAirRaLivSmallUses(alVecRef(mi, 1), defAcc, useAcc),
			xaAirRaLivOpndsVids(alVecRef(mi, 2), defAcc),
		)
	}
}

// Bitset form of xa-air-ra-liv-scan-use-opnds over vreg ids `0..lim-1` (`use-s` / `def-s`: block sets, see
// xa-air-ra-bset-has); returns `(use-s . use-acc)`, or nil at an operand id that is not a fixnum in range.
func xaAirRaLivBsScanUses(opnds any, lim any, defS any, useS any, useAcc any) any {
	if (opnds == nil) {
		return alCons(useS, useAcc)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= lim)) {
			return nil
		} else if (alTruthy(xaAirRaBsetHas(defS, v)) || alTruthy(xaAirRaBsetHas(useS, v))) {
			return xaAirRaLivBsScanUses(alTail(opnds), lim, defS, useS, useAcc)
		} else {
			return xaAirRaLivBsScanUses(alTail(opnds), lim, defS, xaAirRaBsetAdd(useS, v), alCons(v, useAcc))
		}
	}
}

// Bitset form of xa-air-ra-liv-scan-def-opnds; returns `(def-s . def-acc)`, or nil at an out-of-range operand id.
func xaAirRaLivBsScanDefs(opnds any, lim any, defS any, defAcc any) any {
	if (opnds == nil) {
		return alCons(defS, defAcc)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= lim)) {
			return nil
		} else if alTruthy(xaAirRaBsetHas(defS, v)) {
			return xaAirRaLivBsScanDefs(alTail(opnds), lim, defS, defAcc)
		} else {
			return xaAirRaLivBsScanDefs(alTail(opnds), lim, xaAirRaBsetAdd(defS, v), alCons(v, defAcc))
		}
	}
}

// Bitset form of xa-air-ra-liv-blk-ud-insts (a set update copies lim/32 words instead of a map path); nil when an
// operand id falls outside `0..lim-1`.
func xaAirRaLivBsUdInsts(minsts any, i any, n any, lim any, useS any, defS any, useAcc any, defAcc any) any {
	if (i >= n) {
		return alCons(xaAirRaIsetFromList(useAcc), xaAirRaIsetFromList(defAcc))
	} else {
		mi := alVecRef(minsts, i)
		r1 := xaAirRaLivBsScanUses(alVecRef(mi, 1), lim, defS, useS, useAcc)
		if (r1 == nil) {
			return nil
		} else {
			r2 := xaAirRaLivBsScanDefs(alVecRef(mi, 2), lim, defS, defAcc)
			if (r2 == nil) {
				return nil
			} else {
				return xaAirRaLivBsUdInsts(
					minsts,
					alWrap((i + 1)),
					n,
					lim,
					alHead(r1),
					alHead(r2),
					alTail(r1),
					alTail(r2),
				)
			}
		}
	}
}

// A block's sorted `(use-set . def-set)`: lists for blocks of at most 12 instructions, beyond them block sets over the
// vreg ids `0..lim-1` when `lim` is positive and every operand id is in range, else maps.
func xaAirRaLivBlkUd(minsts any, lim any) any {
	n := alLen(minsts)
	if (n <= 12) {
		return xaAirRaLivSmallUdInsts(minsts, 0, n, nil, nil)
	} else {
		r := func() any { if (lim > 0) { return xaAirRaLivBsUdInsts(minsts, 0, n, lim, xaAirRaBsetNew(lim), xaAirRaBsetNew(lim), nil, nil) }; return nil }()
		if (r == nil) {
			return xaAirRaLivBlkUdInsts(minsts, 0, n, map[any]any{}, map[any]any{}, nil, nil)
		} else {
			return r
		}
	}
}

// Collects source vreg IDs read by outgoing SSA edge copies on a single CFG edge.
func xaAirRaLivEcSrcs(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		return xaAirRaLivEcSrcs(alTail(pairs), alCons(alTail(alHead(pairs)), acc))
	}
}

// Value of integer key `k` in association list `al`, or nil.
func xaAirRaAlistGetInt(k any, al any) any {
	if (al == nil) {
		return nil
	} else if (alHead(alHead(al)) == k) {
		return alTail(alHead(al))
	} else {
		return xaAirRaAlistGetInt(k, alTail(al))
	}
}

// Association list `al` with integer key `k` bound to `v` (an existing binding is replaced where it stands).
func xaAirRaAlistPutInt(k any, v any, al any, acc any) any {
	if (al == nil) {
		return alCons(alCons(k, v), reverse(acc))
	} else if (alHead(alHead(al)) == k) {
		return xaRevPrepend(acc, alCons(alCons(k, v), alTail(al)))
	} else {
		return xaAirRaAlistPutInt(k, v, alTail(al), alCons(alHead(al), acc))
	}
}

// Builds a per-successor association list of sorted edge-copy source vreg sets for a block (a block has few
// successors, so a list beats a map).
func xaAirRaLivEcMapLoop(ecs any, ecMap any) any {
	if (ecs == nil) {
		return ecMap
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		srcs := xaAirRaIsetFromList(xaAirRaLivEcSrcs(nth(1, e), nil))
		prev := xaAirRaAlistGetInt(sbid, ecMap)
		merged := func() any { if (prev == nil) { return srcs }; return xaAirRaIsetUnion(prev, srcs) }()
		return xaAirRaLivEcMapLoop(alTail(ecs), xaAirRaAlistPutInt(sbid, merged, ecMap, nil))
	}
}

// Total length of the successor lists of blocks `i..n-1`: an upper bound on the predecessor entries.
func xaAirRaLpNsucc(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirRaLpNsucc(
			blks,
			alWrap((i + 1)),
			n,
			alWrap((acc + xaListLen(alVecRef(alVecRef(blks, i), 5)))),
		)
	}
}

// Counts block `b1 - 1` once in `pv[s]` for each in-range successor `s` of `succs`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLpCountSuccs(succs any, b1 any, n any, pv []int64) []int64 {
	if (succs == nil) {
		return pv
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n) && (!(alVecRef(pv, alWrap((n + s))) == b1))) {
			return xaAirRaLpCountSuccs(
				alTail(succs),
				b1,
				n,
				i64VecSet(i64VecSet(pv, s, alWrap((alVecRef(pv, s) + 1))), alWrap((n + s)), b1),
			)
		} else {
			return xaAirRaLpCountSuccs(alTail(succs), b1, n, pv)
		}
	}
}

// Predecessor counts from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLpCount(blks any, i any, n any, pv []int64) []int64 {
	if (i >= n) {
		return pv
	} else {
		return xaAirRaLpCount(
			blks,
			alWrap((i + 1)),
			n,
			xaAirRaLpCountSuccs(alVecRef(alVecRef(blks, i), 5), alWrap((i + 1)), n, pv),
		)
	}
}

// Replaces the counts of blocks `i..n-1` by their first entry index (`acc`: the running total), clearing the scratch.
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLpStarts(pv []int64, i any, n any, acc any) []int64 {
	if (i >= n) {
		return pv
	} else {
		c := alVecRef(pv, i)
		return xaAirRaLpStarts(
			i64VecSet(i64VecSet(pv, i, acc), alWrap((n + i)), 0),
			alWrap((i + 1)),
			n,
			alWrap((acc + c)),
		)
	}
}

// Appends block `b1 - 1` to the entries of each in-range successor `s` of `succs` (`pv[s]`: its next free entry).
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLpFillSuccs(succs any, b1 any, n any, pv []int64) []int64 {
	if (succs == nil) {
		return pv
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n) && (!(alVecRef(pv, alWrap((n + s))) == b1))) {
			k := alVecRef(pv, s)
			return xaAirRaLpFillSuccs(
				alTail(succs),
				b1,
				n,
				i64VecSet(
					i64VecSet(i64VecSet(pv, alWrap((alWrap((2 * n)) + k)), alWrap((b1 - 1))), s, alWrap((k + 1))),
					alWrap((n + s)),
					b1,
				),
			)
		} else {
			return xaAirRaLpFillSuccs(alTail(succs), b1, n, pv)
		}
	}
}

// Fills the predecessor entries from the successor lists of blocks `i..n-1`.
// local
// !unique: pv: !i64-vec, -> !i64-vec
func xaAirRaLpFill(blks any, i any, n any, pv []int64) []int64 {
	if (i >= n) {
		return pv
	} else {
		return xaAirRaLpFill(
			blks,
			alWrap((i + 1)),
			n,
			xaAirRaLpFillSuccs(alVecRef(alVecRef(blks, i), 5), alWrap((i + 1)), n, pv),
		)
	}
}

// Prepends `(s . b)` for each in-range successor `s` of `succs` (block `b`) not already listed earlier in `succs`
// (`seen`: the successors emitted for `b` so far).
func xaAirRaLpEdgesSuccs(succs any, b any, n any, seen any, acc any) any {
	if (succs == nil) {
		return acc
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n) && (!(alTruthy(xaAirLDualHasIxP(s, seen))))) {
			return xaAirRaLpEdgesSuccs(alTail(succs), b, n, alCons(s, seen), alCons(alCons(s, b), acc))
		} else {
			return xaAirRaLpEdgesSuccs(alTail(succs), b, n, seen, acc)
		}
	}
}

// The `(succ . pred)` CFG edges of blocks `i..n-1` in ascending predecessor order (reversed in `acc` until done).
func xaAirRaLpEdges(blks any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirRaLpEdges(
			blks,
			alWrap((i + 1)),
			n,
			xaAirRaLpEdgesSuccs(alVecRef(alVecRef(blks, i), 5), i, n, nil, acc),
		)
	}
}

// Predecessors of the edges `es` (sorted by successor), in order, consed onto `tail`.
func xaAirRaLpDat(es any, acc any, tail any) any {
	if (es == nil) {
		return xaRevPrepend(acc, tail)
	} else {
		return xaAirRaLpDat(alTail(es), alCons(alTail(alHead(es)), acc), tail)
	}
}

// Entry end offsets of blocks `s..n-1` from the edges `es` sorted by successor (`k`: the running end, `acc`: the reversed
// ends so far), consed onto `tail`.
func xaAirRaLpEnds(es any, s any, n any, k any, acc any, tail any) any {
	if (s >= n) {
		return xaRevPrepend(acc, tail)
	} else if (pairp(es) && (alHead(alHead(es)) == s)) {
		return xaAirRaLpEnds(alTail(es), s, n, alWrap((k + 1)), acc, tail)
	} else {
		return xaAirRaLpEnds(es, alWrap((s + 1)), n, k, alCons(k, acc), tail)
	}
}

// Predecessor table of the `n` blocks of `blks` (see the section comment).
func xaAirRaLivPredsPv(blks any, n any) any {
	nsucc := xaAirRaLpNsucc(blks, 0, n, 0)
	if ((nsucc > 6) && (alWrap((alWrap((2 * n)) + nsucc)) <= 4000)) {
		return xaAirRaLpFill(
			blks,
			0,
			n,
			xaAirRaLpStarts(
				xaAirRaLpCount(blks, 0, n, i64VecMake(alWrap((alWrap((2 * n)) + nsucc)), 0)),
				0,
				n,
				0,
			),
		)
	} else {
		es := xaAirRaSortCar(xaAirRaLpEdges(blks, 0, n, nil))
		return alVecFromList(xaAirRaLpEnds(es, 0, n, 0, nil, xaAirRaPaRep(0, n, xaAirRaLpDat(es, nil, nil))))
	}
}

// Index (relative to `2 * nblks`) of the first predecessor entry of block `b` in table `pv`.
func xaAirRaLpStart(pv any, b any) any {
	if (b == 0) {
		return 0
	} else {
		return alVecRef(pv, alWrap((b - 1)))
	}
}

// In-place fill of a fresh block-set word vector with the blocks of `bs` (the word form of xa-air-ra-bset-add).
// local
// !unique: w: !i64-vec, -> !i64-vec
func xaAirRaBsetFill(bs any, w []int64) []int64 {
	if (bs == nil) {
		return w
	} else {
		b := alHead(bs)
		k := alShr(b, 5)
		return xaAirRaBsetFill(alTail(bs), i64VecSet(w, k, (alVecRef(w, k) | alWrap(alShl(1, (b & 31))))))
	}
}

// Persistent block-indexed arrays of the general liveness solver: a vector of 32-slot chunk vectors, so an update
// copies one chunk and the chunk vector instead of a map path. `n` nil entries, all chunks sharing one empty chunk.
func xaAirRaPaNew(n any) any {
	return xaAirListToVec(xaAirRaPaRep(xaAirListToVec(xaAirW13bNNils(32, nil)), alShr(alWrap((n + 31)), 5), nil))
}

// `k` copies of `x` consed onto `acc`.
func xaAirRaPaRep(x any, k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaAirRaPaRep(x, alWrap((k - 1)), alCons(x, acc))
	}
}

// Entry `i` of persistent array `pa`.
func xaAirRaPaRef(pa any, i any) any {
	return alVecRef(alVecRef(pa, alShr(i, 5)), (i & 31))
}

// Persistent array `pa` with entry `i` set to `v`.
func xaAirRaPaSet(pa any, i any, v any) any {
	c := alShr(i, 5)
	return vecSet(pa, c, vecSet(alVecRef(pa, c), (i & 31), v))
}

// Block-indexed vector of the entries `[i, n)` of persistent array `pa`.
func xaAirRaPaToVec(pa any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRaPaToVec(pa, alWrap((i + 1)), n, alCons(xaAirRaPaRef(pa, i), acc))
	}
}

// Precomputes per-block use, def, param and edge-copy tables before the general liveness worklist (`lim`: the vreg id
// bound of the block-set use/def scan, 0 for maps).
func xaAirRaLivPrecomputeLoop(blks any, i any, nblks any, lim any, useAcc any, defAcc any, paramAcc any, ecAcc any) any {
	if (i >= nblks) {
		return []any{
			xaAirListToVec(reverse(useAcc)),
			xaAirListToVec(reverse(defAcc)),
			xaAirListToVec(reverse(paramAcc)),
			xaAirListToVec(reverse(ecAcc)),
		}
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		ud := xaAirRaLivBlkUd(minsts, lim)
		pIset := xaAirRaIsetFromList(alVecRef(blk, 3))
		ecMap := xaAirRaLivEcMapLoop(alVecRef(blk, 6), nil)
		return xaAirRaLivPrecomputeLoop(
			blks,
			alWrap((i + 1)),
			nblks,
			lim,
			alCons(alHead(ud), useAcc),
			alCons(alTail(ud), defAcc),
			alCons(pIset, paramAcc),
			alCons(ecMap, ecAcc),
		)
	}
}

// Initial queued-block set of the liveness worklists holding the blocks of `bs`: a fixnum bitmask for at most 60
// blocks, else a block-set word vector (xa-air-ra-bset-has).
func xaAirRaLivWlInit(bs any, nblks any) any {
	if (nblks <= 60) {
		return xaAirRaBmFromListLoop(bs, 0)
	} else {
		return xaAirRaBsetFill(bs, i64VecMake(alWrap((alShr(nblks, 5) + 1)), 0))
	}
}

// Enqueues the predecessor entries `pv[base + k]` (`k` in [k, e)) not already in the queued-block set `in-wl`; returns
// `(cons q in-wl)`.
func xaAirRaLivQPushPv(pv any, base any, k any, e any, q any, inWl any) any {
	if (k >= e) {
		return alCons(q, inWl)
	} else {
		b := alVecRef(pv, alWrap((base + k)))
		if alTruthy(xaAirRaBsetHas(inWl, b)) {
			return xaAirRaLivQPushPv(pv, base, alWrap((k + 1)), e, q, inWl)
		} else {
			return xaAirRaLivQPushPv(pv, base, alWrap((k + 1)), e, xaAirRaQPush(b, q), xaAirRaBsetAdd(inWl, b))
		}
	}
}

// Evaluates `live-out(B) = U_{S in succs(B)} ((live-in(S) \ params(S)) U ec-srcs(B->S))` on sorted integer sets
// (`live-in`: a persistent array, xa-air-ra-pa-ref).
func xaAirRaLivComputeOut(succs any, nblks any, liveIn any, paramVec any, ecMap any, acc any) any {
	if (succs == nil) {
		return acc
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < nblks)) {
			sIn := xaAirRaPaRef(liveIn, s)
			ecSrcs := xaAirRaAlistGetInt(s, ecMap)
			acc1 := func() any { if (sIn == nil) { return acc }; return xaAirRaIsetUnionDiff(acc, sIn, alVecRef(paramVec, s)) }()
			return xaAirRaLivComputeOut(
				alTail(succs),
				nblks,
				liveIn,
				paramVec,
				ecMap,
				func() any { if (ecSrcs == nil) { return acc1 }; return xaAirRaIsetUnion(acc1, ecSrcs) }(),
			)
		} else {
			return xaAirRaLivComputeOut(alTail(succs), nblks, liveIn, paramVec, ecMap, acc)
		}
	}
}

// Backward chaotic worklist computing sorted-set `live-in`/`live-out` fixpoints (persistent arrays) with an iteration
// cap against DoS; predecessors come from the table `pv`, queued blocks are the block set `in-wl`.
func xaAirRaLivWlLoop(q any, inWl any, blks any, nblks any, useVec any, defVec any, paramVec any, ecVec any, pv any, liveIn any, liveOut any, iters any, maxIters any) any {
	if alTruthy(xaAirRaQEmptyP(q)) {
		return []any{liveIn, liveOut, iters, nil}
	} else if ((maxIters > 0) && (iters >= maxIters)) {
		return []any{liveIn, liveOut, iters, true}
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		inWl1 := xaAirRaBsetDel(inWl, bid)
		blk := alVecRef(blks, bid)
		newOut := xaAirRaLivComputeOut(alVecRef(blk, 5), nblks, liveIn, paramVec, alVecRef(ecVec, bid), nil)
		oldIn := xaAirRaPaRef(liveIn, bid)
		oldOut := xaAirRaPaRef(liveOut, bid)
		outSame := xaAirRaIsetEqP(oldOut, newOut)
		keepIn := alAnd(outSame, func() any { return (!(oldIn == nil)) })
		newIn := func() any { if alTruthy(keepIn) { return oldIn }; return xaAirRaIsetUnionDiff(alVecRef(useVec, bid), newOut, alVecRef(defVec, bid)) }()
		liveOut1 := func() any { if alTruthy(outSame) { return liveOut }; return xaAirRaPaSet(liveOut, bid, newOut) }()
		if (alTruthy(keepIn) || alTruthy(xaAirRaIsetEqP(oldIn, newIn))) {
			return xaAirRaLivWlLoop(
				q1,
				inWl1,
				blks,
				nblks,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				liveIn,
				liveOut1,
				alWrap((iters + 1)),
				maxIters,
			)
		} else {
			pr := xaAirRaLivQPushPv(
				pv,
				alWrap((2 * nblks)),
				xaAirRaLpStart(pv, bid),
				alVecRef(pv, bid),
				q1,
				inWl1,
			)
			return xaAirRaLivWlLoop(
				alHead(pr),
				alTail(pr),
				blks,
				nblks,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				xaAirRaPaSet(liveIn, bid, newIn),
				liveOut1,
				alWrap((iters + 1)),
				maxIters,
			)
		}
	}
}

// Accumulates upward-exposed uses into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
func xaAirRaLivBmScanUses(opnds any, defBm any, useBm any) any {
	if (opnds == nil) {
		return useBm
	} else if (useBm < 0) {
		return -1
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 60)) {
			return -1
		} else {
			bit := alWrap(alShl(1, v))
			if ((defBm & bit) == 0) {
				return xaAirRaLivBmScanUses(alTail(opnds), defBm, (useBm | bit))
			} else {
				return xaAirRaLivBmScanUses(alTail(opnds), defBm, useBm)
			}
		}
	}
}

// Accumulates block definitions into a 60-bit bitmask, returning `-1` on out-of-range vreg IDs.
func xaAirRaLivBmScanDefs(opnds any, defBm any) any {
	if (opnds == nil) {
		return defBm
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 60)) {
			return -1
		} else {
			return xaAirRaLivBmScanDefs(alTail(opnds), (defBm | alWrap(alShl(1, v))))
		}
	}
}

// Scans one block's instructions into `(use-bm def-bm has-arena)` bitmasks, returning `nil` if any vreg ID >= 60.
func xaAirRaLivBmBlkUdInsts(minsts any, i any, n any, useBm any, defBm any, hasA any) any {
	if (i >= n) {
		return []any{useBm, defBm, hasA}
	} else {
		mi := alVecRef(minsts, i)
		ha := alOr(hasA, func() any { return (!((alVecRef(mi, 4) & 16) == 0)) })
		ubm := xaAirRaLivBmScanUses(alVecRef(mi, 1), defBm, useBm)
		if (ubm < 0) {
			return nil
		} else {
			dbm := xaAirRaLivBmScanDefs(alVecRef(mi, 2), defBm)
			if (dbm < 0) {
				return nil
			} else {
				return xaAirRaLivBmBlkUdInsts(minsts, alWrap((i + 1)), n, ubm, dbm, ha)
			}
		}
	}
}

// Encodes outgoing edge-copy source vregs into a 60-bit bitmask for the fast liveness path.
func xaAirRaLivBmEcSrcs(pairs any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		v := alTail(alHead(pairs))
		if ((!numberp(v)) || (v < 0) || (v >= 60)) {
			return -1
		} else {
			return xaAirRaLivBmEcSrcs(alTail(pairs), (acc | alWrap(alShl(1, v))))
		}
	}
}

// Builds a per-successor association list of edge-copy source bitmasks (`(vec)` when the block has no edge copies),
// returning `nil` if fallback to general sets is needed.
func xaAirRaLivBmEcMapLoop(ecs any, ecMap any) any {
	if (ecs == nil) {
		if (ecMap == nil) {
			return []any{}
		} else {
			return ecMap
		}
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		srcs := xaAirRaLivBmEcSrcs(nth(1, e), 0)
		if (srcs < 0) {
			return nil
		} else {
			prev := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(sbid, ecMap) }()
			merged := func() any { if (prev == nil) { return srcs }; return (prev | srcs) }()
			return xaAirRaLivBmEcMapLoop(
				alTail(ecs),
				xaAirRaAlistPutInt(
					sbid,
					merged,
					func() any { if vecp(ecMap) { return nil }; return ecMap }(),
					nil,
				),
			)
		}
	}
}

// Precomputes bitmask use/def/param/edge-copy tables and arena presence for small-vreg functions; returns
// `(use-vec def-vec param-vec ec-vec has-arena)` or nil when an id needs the general solver.
func xaAirRaLivBmPrecomputeLoop(blks any, i any, nblks any, useAcc any, defAcc any, paramAcc any, ecAcc any, hasA any) any {
	if (i >= nblks) {
		return []any{
			xaAirListToVec(reverse(useAcc)),
			xaAirListToVec(reverse(defAcc)),
			xaAirListToVec(reverse(paramAcc)),
			xaAirListToVec(reverse(ecAcc)),
			hasA,
		}
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		ud := xaAirRaLivBmBlkUdInsts(minsts, 0, alLen(minsts), 0, 0, hasA)
		if (ud == nil) {
			return nil
		} else {
			pBm := xaAirRaBmFromListLoop(alVecRef(blk, 3), 0)
			if (pBm < 0) {
				return nil
			} else {
				ecMap := xaAirRaLivBmEcMapLoop(alVecRef(blk, 6), nil)
				if (ecMap == nil) {
					return nil
				} else {
					return xaAirRaLivBmPrecomputeLoop(
						blks,
						alWrap((i + 1)),
						nblks,
						alCons(nth(0, ud), useAcc),
						alCons(nth(1, ud), defAcc),
						alCons(pBm, paramAcc),
						alCons(ecMap, ecAcc),
						nth(2, ud),
					)
				}
			}
		}
	}
}

// Initial bitmask-solver state: `2W*n + n + W` zeros with the queued flags of `bs` set when `wl` is -1.
// local
// !unique: -> !i64-vec
func xaAirRaLivStNew(bs any, wl any, w any, n any) []int64 {
	var st []int64 = i64VecMake(alWrap((alWrap((alWrap((alWrap((2 * w)) * n)) + n)) + w)), 0) // !unique
	if (wl < 0) {
		return xaAirRaLivStFlags(bs, alWrap((alWrap((2 * w)) * n)), st)
	} else {
		return st
	}
}

// Sets the queued flags (base slot `base`) of the blocks of `bs`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivStFlags(bs any, base any, st []int64) []int64 {
	if (bs == nil) {
		return st
	} else {
		return xaAirRaLivStFlags(alTail(bs), base, i64VecSet(st, alWrap((base + alHead(bs))), 1))
	}
}

// Initial queued set `wl` of a bitmask solver: the fixnum mask of `bs` for at most 60 blocks, else -1 (flags in `st`).
func xaAirRaLivStWl(bs any, nblks any) any {
	if (nblks <= 60) {
		b0 := xaAirRaBmFromListLoop(bs, 0)
		if (b0 < 0) {
			return -1
		} else {
			return b0
		}
	} else {
		return -1
	}
}

// 60-bit live-out of a block: ORs `(live-in(S) & ~params(S)) | ec-srcs(B->S)` over its successors `succs` into the
// scratch slot `st[3n]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBmOut(succs any, n any, paramVec any, ecMap any, acc any, st []int64) []int64 {
	if (succs == nil) {
		return i64VecSet(st, alWrap((3 * n)), acc)
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n)) {
			ec0 := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(s, ecMap) }()
			edgeLive := (xaAirRaBmAndnot(alVecRef(st, s), alVecRef(paramVec, s)) | func() any { if (ec0 == nil) { return 0 }; return ec0 }())
			return xaAirRaLivBmOut(alTail(succs), n, paramVec, ecMap, (acc | edgeLive), st)
		} else {
			return xaAirRaLivBmOut(alTail(succs), n, paramVec, ecMap, acc, st)
		}
	}
}

// 60-bit worklist (see the section comment): one state read per successor and at most two writes per work item.
// local
// !unique: st: !i64-vec
func xaAirRaLivBmWlLoop(q any, wl any, k any, e any, blks any, n any, useVec any, defVec any, paramVec any, ecVec any, pv any, st []int64, iters any, maxIters any) any {
	if (k < e) {
		b := alVecRef(pv, alWrap((alWrap((2 * n)) + k)))
		if (wl >= 0) {
			bit := alWrap(alShl(1, b))
			if ((wl & bit) == 0) {
				return xaAirRaLivBmWlLoop(
					xaAirRaQPush(b, q),
					(wl | bit),
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			} else {
				return xaAirRaLivBmWlLoop(
					q,
					wl,
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			}
		} else if (alVecRef(st, alWrap((alWrap((2 * n)) + b))) == 0) {
			return xaAirRaLivBmWlLoop(
				xaAirRaQPush(b, q),
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				i64VecSet(st, alWrap((alWrap((2 * n)) + b)), 1),
				iters,
				maxIters,
			)
		} else {
			return xaAirRaLivBmWlLoop(
				q,
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st,
				iters,
				maxIters,
			)
		}
	} else if alTruthy(xaAirRaQEmptyP(q)) {
		return []any{st, iters, nil}
	} else if ((maxIters > 0) && (iters >= maxIters)) {
		return []any{st, iters, true}
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		var st1 []int64 = func() any { if (wl < 0) { return i64VecSet(st, alWrap((alWrap((2 * n)) + bid)), 0) }; return st }() // !unique
		var st2 []int64 = xaAirRaLivBmOut(alVecRef(alVecRef(blks, bid), 5), n, paramVec, alVecRef(ecVec, bid), 0, st1) // !unique
		newOut := alVecRef(st2, alWrap((3 * n)))
		newIn := (alVecRef(useVec, bid) | xaAirRaBmAndnot(newOut, alVecRef(defVec, bid)))
		sameIn := (newIn == alVecRef(st2, bid))
		var st3 []int64 = func() any { if (alTruthy(sameIn) && (newOut == alVecRef(st2, alWrap((n + bid))))) { return st2 }; return i64VecSet(i64VecSet(st2, bid, newIn), alWrap((n + bid)), newOut) }() // !unique
		wl1 := func() any { if (wl < 0) { return wl }; return xaAirRaBmAndnot(wl, alWrap(alShl(1, bid))) }()
		if alTruthy(sameIn) {
			return xaAirRaLivBmWlLoop(
				q1,
				wl1,
				0,
				0,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st3,
				alWrap((iters + 1)),
				maxIters,
			)
		} else {
			return xaAirRaLivBmWlLoop(
				q1,
				wl1,
				xaAirRaLpStart(pv, bid),
				alVecRef(pv, bid),
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st3,
				alWrap((iters + 1)),
				maxIters,
			)
		}
	}
}

// Decodes the live-in and live-out masks of blocks [i, n) of a 60-bit solver state `st` in one pass.
func xaAirRaLivBmDecode(i any, n any, st any, ins any, outs any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(ins)), xaAirListToVec(reverse(outs)))
	} else {
		return xaAirRaLivBmDecode(
			alWrap((i + 1)),
			n,
			st,
			alCons(xaAirRaBmToList(alVecRef(st, i)), ins),
			alCons(xaAirRaBmToList(alVecRef(st, alWrap((n + i)))), outs),
		)
	}
}

// General unbounded-vreg backward liveness solver using sorted integer sets and a bounded FIFO worklist.
func xaAirRaLivenessGeneral(mfn any, order any, maxIters any) any {
	blks := alVecRef(mfn, 3)
	nblks := alLen(blks)
	vregs := alVecRef(mfn, 2)
	nv := alLen(vregs)
	lim := func() any { if ((nv <= 1024) && alTruthy(xaAirRaLivVregsLimOkP(vregs, 0, nv, nv))) { return nv }; return 0 }()
	pre := xaAirRaLivPrecomputeLoop(blks, 0, nblks, lim, nil, nil, nil, nil)
	initFront := reverse(order)
	effMax := func() any { if (numberp(maxIters) && (maxIters > 0)) { return maxIters }; return alWrap((nblks * 32)) }()
	res := xaAirRaLivWlLoop(
		alCons(initFront, nil),
		xaAirRaLivWlInit(initFront, nblks),
		blks,
		nblks,
		nth(0, pre),
		nth(1, pre),
		nth(2, pre),
		nth(3, pre),
		xaAirRaLivPredsPv(blks, nblks),
		xaAirRaPaNew(nblks),
		xaAirRaPaNew(nblks),
		0,
		effMax,
	)
	return []any{
		xaAirRaPaToVec(nth(0, res), 0, nblks, nil),
		xaAirRaPaToVec(nth(1, res), 0, nblks, nil),
		nth(2, res),
		nth(3, res),
		true,
	}
}

// Checks whether all vregs carry valid IDs in `0..lim-1` so a fixed-width bitmask liveness solver applies.
func xaAirRaLivVregsLimOkP(vregs any, i any, n any, lim any) any {
	if (i >= n) {
		return true
	} else {
		vid := alVecRef(alVecRef(vregs, i), 0)
		if (numberp(vid) && (vid >= 0) && (vid < lim)) {
			return xaAirRaLivVregsLimOkP(vregs, alWrap((i + 1)), n, lim)
		} else {
			return nil
		}
	}
}

// 2-word (120-bit) bitmask liveness helpers for functions with 61..120 vregs.
// Scans instruction use operands into a 2-word `(lo . hi)` use bitmask, skipping vregs already defined in the block.
func xaAirRaLivBm2ScanUses(opnds any, d0 any, d1 any, u0 any, u1 any) any {
	if (opnds == nil) {
		return alCons(u0, u1)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 120)) {
			return nil
		} else if (v < 60) {
			bit := alWrap(alShl(1, v))
			return xaAirRaLivBm2ScanUses(
				alTail(opnds),
				d0,
				d1,
				func() any { if ((d0 & bit) == 0) { return (u0 | bit) }; return u0 }(),
				u1,
			)
		} else {
			bit := alWrap(alShl(1, alWrap((v - 60))))
			return xaAirRaLivBm2ScanUses(
				alTail(opnds),
				d0,
				d1,
				u0,
				func() any { if ((d1 & bit) == 0) { return (u1 | bit) }; return u1 }(),
			)
		}
	}
}

// Scans instruction def operands into a 2-word `(lo . hi)` def bitmask.
func xaAirRaLivBm2ScanDefs(opnds any, d0 any, d1 any) any {
	if (opnds == nil) {
		return alCons(d0, d1)
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 120)) {
			return nil
		} else if (v < 60) {
			return xaAirRaLivBm2ScanDefs(alTail(opnds), (d0 | alWrap(alShl(1, v))), d1)
		} else {
			return xaAirRaLivBm2ScanDefs(alTail(opnds), d0, (d1 | alWrap(alShl(1, alWrap((v - 60))))))
		}
	}
}

// Computes 2-word `(use-pair def-pair has-arena)` for one block's instructions.
func xaAirRaLivBm2BlkUd(minsts any, i any, n any, u0 any, u1 any, d0 any, d1 any, hasA any) any {
	if (i >= n) {
		return []any{alCons(u0, u1), alCons(d0, d1), hasA}
	} else {
		mi := alVecRef(minsts, i)
		ha := alOr(hasA, func() any { return (!((alVecRef(mi, 4) & 16) == 0)) })
		ur := xaAirRaLivBm2ScanUses(alVecRef(mi, 1), d0, d1, u0, u1)
		if (ur == nil) {
			return nil
		} else {
			dr := xaAirRaLivBm2ScanDefs(alVecRef(mi, 2), d0, d1)
			if (dr == nil) {
				return nil
			} else {
				return xaAirRaLivBm2BlkUd(
					minsts,
					alWrap((i + 1)),
					n,
					alHead(ur),
					alTail(ur),
					alHead(dr),
					alTail(dr),
					ha,
				)
			}
		}
	}
}

// Encodes a list of vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
func xaAirRaBm2FromList(xs any, w0 any, w1 any) any {
	if (xs == nil) {
		return alCons(w0, w1)
	} else {
		v := alHead(xs)
		if ((!numberp(v)) || (v < 0) || (v >= 120)) {
			return nil
		} else if (v < 60) {
			return xaAirRaBm2FromList(alTail(xs), (w0 | alWrap(alShl(1, v))), w1)
		} else {
			return xaAirRaBm2FromList(alTail(xs), w0, (w1 | alWrap(alShl(1, alWrap((v - 60))))))
		}
	}
}

// Encodes edge-copy source vreg IDs in `0..119` into a 2-word `(lo . hi)` bitmask, or nil on out-of-range.
func xaAirRaLivBm2EcSrcs(pairs any, w0 any, w1 any) any {
	if (pairs == nil) {
		return alCons(w0, w1)
	} else {
		v := alTail(alHead(pairs))
		if ((!numberp(v)) || (v < 0) || (v >= 120)) {
			return nil
		} else if (v < 60) {
			return xaAirRaLivBm2EcSrcs(alTail(pairs), (w0 | alWrap(alShl(1, v))), w1)
		} else {
			return xaAirRaLivBm2EcSrcs(alTail(pairs), w0, (w1 | alWrap(alShl(1, alWrap((v - 60))))))
		}
	}
}

// Builds a per-successor assoc list of 2-word edge-copy source bitmasks, or nil if out-of-range.
func xaAirRaLivBm2EcMap(ecs any, ecMap any) any {
	if (ecs == nil) {
		if (ecMap == nil) {
			return []any{}
		} else {
			return ecMap
		}
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		srcs := xaAirRaLivBm2EcSrcs(nth(1, e), 0, 0)
		if (srcs == nil) {
			return nil
		} else {
			prev := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(sbid, ecMap) }()
			merged := func() any { if (prev == nil) { return srcs }; return alCons((alHead(prev) | alHead(srcs)), (alTail(prev) | alTail(srcs))) }()
			return xaAirRaLivBm2EcMap(
				alTail(ecs),
				xaAirRaAlistPutInt(
					sbid,
					merged,
					func() any { if vecp(ecMap) { return nil }; return ecMap }(),
					nil,
				),
			)
		}
	}
}

// Precomputes 2-word bitmask tables and arena presence across all blocks; returns
// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
func xaAirRaLivBm2Precompute(blks any, i any, nblks any, useAcc any, defAcc any, paramAcc any, ecAcc any, hasA any) any {
	if (i >= nblks) {
		return []any{
			xaAirListToVec(reverse(useAcc)),
			xaAirListToVec(reverse(defAcc)),
			xaAirListToVec(reverse(paramAcc)),
			xaAirListToVec(reverse(ecAcc)),
			hasA,
		}
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		ud := xaAirRaLivBm2BlkUd(minsts, 0, alLen(minsts), 0, 0, 0, 0, hasA)
		if (ud == nil) {
			return nil
		} else {
			pBm := xaAirRaBm2FromList(alVecRef(blk, 3), 0, 0)
			if (pBm == nil) {
				return nil
			} else {
				ecMap := xaAirRaLivBm2EcMap(alVecRef(blk, 6), nil)
				if (ecMap == nil) {
					return nil
				} else {
					return xaAirRaLivBm2Precompute(
						blks,
						alWrap((i + 1)),
						nblks,
						alCons(nth(0, ud), useAcc),
						alCons(nth(1, ud), defAcc),
						alCons(pBm, paramAcc),
						alCons(ecMap, ecAcc),
						nth(2, ud),
					)
				}
			}
		}
	}
}

// 120-bit live-out of a block over its successors `succs` (live-in words `st[2s]`, `st[2s+1]`) into the scratch
// slots `st[5n]`, `st[5n+1]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBm2Out(succs any, n any, paramVec any, ecMap any, a0 any, a1 any, st []int64) []int64 {
	if (succs == nil) {
		return i64VecSet(i64VecSet(st, alWrap((5 * n)), a0), alWrap((alWrap((5 * n)) + 1)), a1)
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n)) {
			sp := alVecRef(paramVec, s)
			ec := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(s, ecMap) }()
			e0 := (xaAirRaBmAndnot(alVecRef(st, alWrap((2 * s))), alHead(sp)) | func() any { if (ec == nil) { return 0 }; return alHead(ec) }())
			e1 := (xaAirRaBmAndnot(alVecRef(st, alWrap((alWrap((2 * s)) + 1))), alTail(sp)) | func() any { if (ec == nil) { return 0 }; return alTail(ec) }())
			return xaAirRaLivBm2Out(alTail(succs), n, paramVec, ecMap, (a0 | e0), (a1 | e1), st)
		} else {
			return xaAirRaLivBm2Out(alTail(succs), n, paramVec, ecMap, a0, a1, st)
		}
	}
}

// 120-bit worklist (see the bitmask solver section comment, W = 2).
// local
// !unique: st: !i64-vec
func xaAirRaLivBm2WlLoop(q any, wl any, k any, e any, blks any, n any, useVec any, defVec any, paramVec any, ecVec any, pv any, st []int64, iters any, maxIters any) any {
	if (k < e) {
		b := alVecRef(pv, alWrap((alWrap((2 * n)) + k)))
		if (wl >= 0) {
			bit := alWrap(alShl(1, b))
			if ((wl & bit) == 0) {
				return xaAirRaLivBm2WlLoop(
					xaAirRaQPush(b, q),
					(wl | bit),
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			} else {
				return xaAirRaLivBm2WlLoop(
					q,
					wl,
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			}
		} else if (alVecRef(st, alWrap((alWrap((4 * n)) + b))) == 0) {
			return xaAirRaLivBm2WlLoop(
				xaAirRaQPush(b, q),
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				i64VecSet(st, alWrap((alWrap((4 * n)) + b)), 1),
				iters,
				maxIters,
			)
		} else {
			return xaAirRaLivBm2WlLoop(
				q,
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st,
				iters,
				maxIters,
			)
		}
	} else if alTruthy(xaAirRaQEmptyP(q)) {
		return []any{st, iters, nil}
	} else if ((maxIters > 0) && (iters >= maxIters)) {
		return []any{st, iters, true}
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		var st1 []int64 = func() any { if (wl < 0) { return i64VecSet(st, alWrap((alWrap((4 * n)) + bid)), 0) }; return st }() // !unique
		var st2 []int64 = xaAirRaLivBm2Out(alVecRef(alVecRef(blks, bid), 5), n, paramVec, alVecRef(ecVec, bid), 0, 0, st1) // !unique
		no0 := alVecRef(st2, alWrap((5 * n)))
		no1 := alVecRef(st2, alWrap((alWrap((5 * n)) + 1)))
		uv := alVecRef(useVec, bid)
		dv := alVecRef(defVec, bid)
		ni0 := (alHead(uv) | xaAirRaBmAndnot(no0, alHead(dv)))
		ni1 := (alTail(uv) | xaAirRaBmAndnot(no1, alTail(dv)))
		ib := alWrap((2 * bid))
		ob := alWrap((alWrap((2 * n)) + ib))
		inSame := ((ni0 == alVecRef(st2, ib)) && (ni1 == alVecRef(st2, alWrap((ib + 1)))))
		outSame := ((no0 == alVecRef(st2, ob)) && (no1 == alVecRef(st2, alWrap((ob + 1)))))
		var st3 []int64 = func() any { if alTruthy(outSame) { return st2 }; return i64VecSet(i64VecSet(st2, ob, no0), alWrap((ob + 1)), no1) }() // !unique
		var st4 []int64 = func() any { if alTruthy(inSame) { return st3 }; return i64VecSet(i64VecSet(st3, ib, ni0), alWrap((ib + 1)), ni1) }() // !unique
		wl1 := func() any { if (wl < 0) { return wl }; return xaAirRaBmAndnot(wl, alWrap(alShl(1, bid))) }()
		if alTruthy(inSame) {
			return xaAirRaLivBm2WlLoop(
				q1,
				wl1,
				0,
				0,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st4,
				alWrap((iters + 1)),
				maxIters,
			)
		} else {
			return xaAirRaLivBm2WlLoop(
				q1,
				wl1,
				xaAirRaLpStart(pv, bid),
				alVecRef(pv, bid),
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st4,
				alWrap((iters + 1)),
				maxIters,
			)
		}
	}
}

// Decodes the 2-word sets of blocks [i, n) at word base `base` of a 120-bit solver state `st` into canonical
// ascending integer-set lists (a block vector).
func xaAirRaLivBm2Decode(st any, base any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		k := alWrap((base + alWrap((2 * i))))
		return xaAirRaLivBm2Decode(
			st,
			base,
			alWrap((i + 1)),
			n,
			alCons(reverse(
				xaAirRaBmToListRev(
					alVecRef(st, alWrap((k + 1))),
					60,
					xaAirRaBmToListRev(alVecRef(st, k), 0, nil),
				),
			), acc),
		)
	}
}

// 4-word (240-bit) bitmask liveness helpers for functions with 121..240 vregs (zero inner loops).
// Scans use operands into a 4-word `(vec u0 u1 u2 u3)` bitmask, skipping vregs already defined in the block.
func xaAirRaLivBm4ScanUses(opnds any, d0 any, d1 any, d2 any, d3 any, u0 any, u1 any, u2 any, u3 any) any {
	if (opnds == nil) {
		return []any{u0, u1, u2, u3}
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 240)) {
			return nil
		} else if (v < 120) {
			if (v < 60) {
				bit := alWrap(alShl(1, v))
				return xaAirRaLivBm4ScanUses(
					alTail(opnds),
					d0,
					d1,
					d2,
					d3,
					func() any { if ((d0 & bit) == 0) { return (u0 | bit) }; return u0 }(),
					u1,
					u2,
					u3,
				)
			} else {
				bit := alWrap(alShl(1, alWrap((v - 60))))
				return xaAirRaLivBm4ScanUses(
					alTail(opnds),
					d0,
					d1,
					d2,
					d3,
					u0,
					func() any { if ((d1 & bit) == 0) { return (u1 | bit) }; return u1 }(),
					u2,
					u3,
				)
			}
		} else if (v < 180) {
			bit := alWrap(alShl(1, alWrap((v - 120))))
			return xaAirRaLivBm4ScanUses(
				alTail(opnds),
				d0,
				d1,
				d2,
				d3,
				u0,
				u1,
				func() any { if ((d2 & bit) == 0) { return (u2 | bit) }; return u2 }(),
				u3,
			)
		} else {
			bit := alWrap(alShl(1, alWrap((v - 180))))
			return xaAirRaLivBm4ScanUses(
				alTail(opnds),
				d0,
				d1,
				d2,
				d3,
				u0,
				u1,
				u2,
				func() any { if ((d3 & bit) == 0) { return (u3 | bit) }; return u3 }(),
			)
		}
	}
}

// Scans def operands into a 4-word `(vec d0 d1 d2 d3)` bitmask.
func xaAirRaLivBm4ScanDefs(opnds any, d0 any, d1 any, d2 any, d3 any) any {
	if (opnds == nil) {
		return []any{d0, d1, d2, d3}
	} else {
		v := alVecRef(alHead(opnds), 1)
		if ((!numberp(v)) || (v < 0) || (v >= 240)) {
			return nil
		} else if (v < 120) {
			if (v < 60) {
				return xaAirRaLivBm4ScanDefs(alTail(opnds), (d0 | alWrap(alShl(1, v))), d1, d2, d3)
			} else {
				return xaAirRaLivBm4ScanDefs(alTail(opnds), d0, (d1 | alWrap(alShl(1, alWrap((v - 60))))), d2, d3)
			}
		} else if (v < 180) {
			return xaAirRaLivBm4ScanDefs(alTail(opnds), d0, d1, (d2 | alWrap(alShl(1, alWrap((v - 120))))), d3)
		} else {
			return xaAirRaLivBm4ScanDefs(alTail(opnds), d0, d1, d2, (d3 | alWrap(alShl(1, alWrap((v - 180))))))
		}
	}
}

// Computes 4-word `(use-vec def-vec has-arena)` for one block's instructions.
func xaAirRaLivBm4BlkUd(minsts any, i any, n any, u0 any, u1 any, u2 any, u3 any, d0 any, d1 any, d2 any, d3 any, hasA any) any {
	if (i >= n) {
		return []any{[]any{u0, u1, u2, u3}, []any{d0, d1, d2, d3}, hasA}
	} else {
		mi := alVecRef(minsts, i)
		ha := alOr(hasA, func() any { return (!((alVecRef(mi, 4) & 16) == 0)) })
		ur := xaAirRaLivBm4ScanUses(alVecRef(mi, 1), d0, d1, d2, d3, u0, u1, u2, u3)
		if (ur == nil) {
			return nil
		} else {
			dr := xaAirRaLivBm4ScanDefs(alVecRef(mi, 2), d0, d1, d2, d3)
			if (dr == nil) {
				return nil
			} else {
				return xaAirRaLivBm4BlkUd(
					minsts,
					alWrap((i + 1)),
					n,
					alVecRef(ur, 0),
					alVecRef(ur, 1),
					alVecRef(ur, 2),
					alVecRef(ur, 3),
					alVecRef(dr, 0),
					alVecRef(dr, 1),
					alVecRef(dr, 2),
					alVecRef(dr, 3),
					ha,
				)
			}
		}
	}
}

// Encodes integer IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
func xaAirRaBm4FromList(xs any, w0 any, w1 any, w2 any, w3 any) any {
	if (xs == nil) {
		return []any{w0, w1, w2, w3}
	} else {
		v := alHead(xs)
		if ((!numberp(v)) || (v < 0) || (v >= 240)) {
			return nil
		} else if (v < 120) {
			if (v < 60) {
				return xaAirRaBm4FromList(alTail(xs), (w0 | alWrap(alShl(1, v))), w1, w2, w3)
			} else {
				return xaAirRaBm4FromList(alTail(xs), w0, (w1 | alWrap(alShl(1, alWrap((v - 60))))), w2, w3)
			}
		} else if (v < 180) {
			return xaAirRaBm4FromList(alTail(xs), w0, w1, (w2 | alWrap(alShl(1, alWrap((v - 120))))), w3)
		} else {
			return xaAirRaBm4FromList(alTail(xs), w0, w1, w2, (w3 | alWrap(alShl(1, alWrap((v - 180))))))
		}
	}
}

// Encodes edge-copy source vreg IDs in `0..239` into a 4-word vector bitmask, or nil on out-of-range.
func xaAirRaLivBm4EcSrcs(pairs any, w0 any, w1 any, w2 any, w3 any) any {
	if (pairs == nil) {
		return []any{w0, w1, w2, w3}
	} else {
		v := alTail(alHead(pairs))
		if ((!numberp(v)) || (v < 0) || (v >= 240)) {
			return nil
		} else if (v < 120) {
			if (v < 60) {
				return xaAirRaLivBm4EcSrcs(alTail(pairs), (w0 | alWrap(alShl(1, v))), w1, w2, w3)
			} else {
				return xaAirRaLivBm4EcSrcs(alTail(pairs), w0, (w1 | alWrap(alShl(1, alWrap((v - 60))))), w2, w3)
			}
		} else if (v < 180) {
			return xaAirRaLivBm4EcSrcs(alTail(pairs), w0, w1, (w2 | alWrap(alShl(1, alWrap((v - 120))))), w3)
		} else {
			return xaAirRaLivBm4EcSrcs(alTail(pairs), w0, w1, w2, (w3 | alWrap(alShl(1, alWrap((v - 180))))))
		}
	}
}

// Builds a per-successor assoc list of 4-word edge-copy source bitmasks, or nil if out-of-range.
func xaAirRaLivBm4EcMap(ecs any, ecMap any) any {
	if (ecs == nil) {
		if (ecMap == nil) {
			return []any{}
		} else {
			return ecMap
		}
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		srcs := xaAirRaLivBm4EcSrcs(nth(1, e), 0, 0, 0, 0)
		if (srcs == nil) {
			return nil
		} else {
			prev := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(sbid, ecMap) }()
			merged := func() any {
				if (prev == nil) {
					return srcs
				} else {
					return []any{
						(alVecRef(prev, 0) | alVecRef(srcs, 0)),
						(alVecRef(prev, 1) | alVecRef(srcs, 1)),
						(alVecRef(prev, 2) | alVecRef(srcs, 2)),
						(alVecRef(prev, 3) | alVecRef(srcs, 3)),
					}
				}
			}()
			return xaAirRaLivBm4EcMap(
				alTail(ecs),
				xaAirRaAlistPutInt(
					sbid,
					merged,
					func() any { if vecp(ecMap) { return nil }; return ecMap }(),
					nil,
				),
			)
		}
	}
}

// Precomputes 4-word bitmask tables and arena presence across all blocks; returns
// `(use-vec def-vec param-vec ec-vec has-arena)` or nil.
func xaAirRaLivBm4Precompute(blks any, i any, nblks any, useAcc any, defAcc any, paramAcc any, ecAcc any, hasA any) any {
	if (i >= nblks) {
		return []any{
			xaAirListToVec(reverse(useAcc)),
			xaAirListToVec(reverse(defAcc)),
			xaAirListToVec(reverse(paramAcc)),
			xaAirListToVec(reverse(ecAcc)),
			hasA,
		}
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		ud := xaAirRaLivBm4BlkUd(minsts, 0, alLen(minsts), 0, 0, 0, 0, 0, 0, 0, 0, hasA)
		if (ud == nil) {
			return nil
		} else {
			pBm := xaAirRaBm4FromList(alVecRef(blk, 3), 0, 0, 0, 0)
			if (pBm == nil) {
				return nil
			} else {
				ecMap := xaAirRaLivBm4EcMap(alVecRef(blk, 6), nil)
				if (ecMap == nil) {
					return nil
				} else {
					return xaAirRaLivBm4Precompute(
						blks,
						alWrap((i + 1)),
						nblks,
						alCons(nth(0, ud), useAcc),
						alCons(nth(1, ud), defAcc),
						alCons(pBm, paramAcc),
						alCons(ecMap, ecAcc),
						nth(2, ud),
					)
				}
			}
		}
	}
}

// 240-bit live-out of a block over its successors `succs` (live-in words `st[4s..4s+3]`) into the scratch slots
// `st[9n..9n+3]`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBm4Out(succs any, n any, paramVec any, ecMap any, a0 any, a1 any, a2 any, a3 any, st []int64) []int64 {
	if (succs == nil) {
		x := alWrap((9 * n))
		return i64VecSet(
			i64VecSet(i64VecSet(i64VecSet(st, x, a0), alWrap((x + 1)), a1), alWrap((x + 2)), a2),
			alWrap((x + 3)),
			a3,
		)
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n)) {
			sp := alVecRef(paramVec, s)
			ec := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(s, ecMap) }()
			b := alWrap((4 * s))
			e0 := (xaAirRaBmAndnot(alVecRef(st, b), alVecRef(sp, 0)) | func() any { if (ec == nil) { return 0 }; return alVecRef(ec, 0) }())
			e1 := (xaAirRaBmAndnot(alVecRef(st, alWrap((b + 1))), alVecRef(sp, 1)) | func() any { if (ec == nil) { return 0 }; return alVecRef(ec, 1) }())
			e2 := (xaAirRaBmAndnot(alVecRef(st, alWrap((b + 2))), alVecRef(sp, 2)) | func() any { if (ec == nil) { return 0 }; return alVecRef(ec, 2) }())
			e3 := (xaAirRaBmAndnot(alVecRef(st, alWrap((b + 3))), alVecRef(sp, 3)) | func() any { if (ec == nil) { return 0 }; return alVecRef(ec, 3) }())
			return xaAirRaLivBm4Out(
				alTail(succs),
				n,
				paramVec,
				ecMap,
				(a0 | e0),
				(a1 | e1),
				(a2 | e2),
				(a3 | e3),
				st,
			)
		} else {
			return xaAirRaLivBm4Out(alTail(succs), n, paramVec, ecMap, a0, a1, a2, a3, st)
		}
	}
}

// 240-bit worklist (see the bitmask solver section comment, W = 4).
// local
// !unique: st: !i64-vec
func xaAirRaLivBm4WlLoop(q any, wl any, k any, e any, blks any, n any, useVec any, defVec any, paramVec any, ecVec any, pv any, st []int64, iters any, maxIters any) any {
	if (k < e) {
		b := alVecRef(pv, alWrap((alWrap((2 * n)) + k)))
		if (wl >= 0) {
			bit := alWrap(alShl(1, b))
			if ((wl & bit) == 0) {
				return xaAirRaLivBm4WlLoop(
					xaAirRaQPush(b, q),
					(wl | bit),
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			} else {
				return xaAirRaLivBm4WlLoop(
					q,
					wl,
					alWrap((k + 1)),
					e,
					blks,
					n,
					useVec,
					defVec,
					paramVec,
					ecVec,
					pv,
					st,
					iters,
					maxIters,
				)
			}
		} else if (alVecRef(st, alWrap((alWrap((8 * n)) + b))) == 0) {
			return xaAirRaLivBm4WlLoop(
				xaAirRaQPush(b, q),
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				i64VecSet(st, alWrap((alWrap((8 * n)) + b)), 1),
				iters,
				maxIters,
			)
		} else {
			return xaAirRaLivBm4WlLoop(
				q,
				wl,
				alWrap((k + 1)),
				e,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st,
				iters,
				maxIters,
			)
		}
	} else if alTruthy(xaAirRaQEmptyP(q)) {
		return []any{st, iters, nil}
	} else if ((maxIters > 0) && (iters >= maxIters)) {
		return []any{st, iters, true}
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		var st1 []int64 = func() any { if (wl < 0) { return i64VecSet(st, alWrap((alWrap((8 * n)) + bid)), 0) }; return st }() // !unique
		var st2 []int64 = xaAirRaLivBm4Out(
			alVecRef(alVecRef(blks, bid), 5),
			n,
			paramVec,
			alVecRef(ecVec, bid),
			0,
			0,
			0,
			0,
			st1,
		) // !unique
		x := alWrap((9 * n))
		no0 := alVecRef(st2, x)
		no1 := alVecRef(st2, alWrap((x + 1)))
		no2 := alVecRef(st2, alWrap((x + 2)))
		no3 := alVecRef(st2, alWrap((x + 3)))
		uv := alVecRef(useVec, bid)
		dv := alVecRef(defVec, bid)
		ni0 := (alVecRef(uv, 0) | xaAirRaBmAndnot(no0, alVecRef(dv, 0)))
		ni1 := (alVecRef(uv, 1) | xaAirRaBmAndnot(no1, alVecRef(dv, 1)))
		ni2 := (alVecRef(uv, 2) | xaAirRaBmAndnot(no2, alVecRef(dv, 2)))
		ni3 := (alVecRef(uv, 3) | xaAirRaBmAndnot(no3, alVecRef(dv, 3)))
		ib := alWrap((4 * bid))
		ob := alWrap((alWrap((4 * n)) + ib))
		inSame := ((ni0 == alVecRef(st2, ib)) &&
			(ni1 == alVecRef(st2, alWrap((ib + 1)))) &&
			(ni2 == alVecRef(st2, alWrap((ib + 2)))) &&
			(ni3 == alVecRef(st2, alWrap((ib + 3)))))
		outSame := ((no0 == alVecRef(st2, ob)) &&
			(no1 == alVecRef(st2, alWrap((ob + 1)))) &&
			(no2 == alVecRef(st2, alWrap((ob + 2)))) &&
			(no3 == alVecRef(st2, alWrap((ob + 3)))))
		var st3 []int64 = func() any {
			if alTruthy(outSame) {
				return st2
			} else {
				return i64VecSet(
					i64VecSet(i64VecSet(i64VecSet(st2, ob, no0), alWrap((ob + 1)), no1), alWrap((ob + 2)), no2),
					alWrap((ob + 3)),
					no3,
				)
			}
		}() // !unique
		var st4 []int64 = func() any {
			if alTruthy(inSame) {
				return st3
			} else {
				return i64VecSet(
					i64VecSet(i64VecSet(i64VecSet(st3, ib, ni0), alWrap((ib + 1)), ni1), alWrap((ib + 2)), ni2),
					alWrap((ib + 3)),
					ni3,
				)
			}
		}() // !unique
		wl1 := func() any { if (wl < 0) { return wl }; return xaAirRaBmAndnot(wl, alWrap(alShl(1, bid))) }()
		if alTruthy(inSame) {
			return xaAirRaLivBm4WlLoop(
				q1,
				wl1,
				0,
				0,
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st4,
				alWrap((iters + 1)),
				maxIters,
			)
		} else {
			return xaAirRaLivBm4WlLoop(
				q1,
				wl1,
				xaAirRaLpStart(pv, bid),
				alVecRef(pv, bid),
				blks,
				n,
				useVec,
				defVec,
				paramVec,
				ecVec,
				pv,
				st4,
				alWrap((iters + 1)),
				maxIters,
			)
		}
	}
}

// Decodes the 4-word sets of blocks [i, n) at word base `base` of a 240-bit solver state `st` into canonical
// ascending integer-set lists (a block vector).
func xaAirRaLivBm4Decode(st any, base any, i any, n any, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		k := alWrap((base + alWrap((4 * i))))
		return xaAirRaLivBm4Decode(
			st,
			base,
			alWrap((i + 1)),
			n,
			alCons(reverse(
				xaAirRaBmToListRev(
					alVecRef(st, alWrap((k + 3))),
					180,
					xaAirRaBmToListRev(
						alVecRef(st, alWrap((k + 2))),
						120,
						xaAirRaBmToListRev(
							alVecRef(st, alWrap((k + 1))),
							60,
							xaAirRaBmToListRev(alVecRef(st, k), 0, nil),
						),
					),
				),
			), acc),
		)
	}
}

// General-solver liveness of `mfn` reporting the arena presence `has-a` found by a bitmask precompute (the fallback of
// the bitmask solvers for functions whose state vector would exceed the in-place size cap).
func xaAirRaLivenessGeneralHa(mfn any, order any, maxIters any, hasA any) any {
	g := xaAirRaLivenessGeneral(mfn, order, maxIters)
	return []any{nth(0, g), nth(1, g), nth(2, g), nth(3, g), hasA}
}

// Stage-0 macro expanding one fixed-width (W = 2/4 words) bitmask liveness branch with zero indirection.
// macro
func xaAirRaLivBmDispatch(w any, maxBlks any, preFn any, wlFn any, decFn any) any {
	pre := alQuasiquote(alSym("pre#"))
	front := alQuasiquote(alSym("front#"))
	wl := alQuasiquote(alSym("wl#"))
	eff := alQuasiquote(alSym("eff#"))
	res := alQuasiquote(alSym("res#"))
	st := alQuasiquote(alSym("st#"))
	return alQuasiquote(alList(alSym("let"), alList(alList(alUnquote(pre), alList(alUnquote(preFn), alSym("blks"), 0, alSym("nblks"), nil, nil, nil, nil, nil))), alList(alSym("cond"), alList(alList(alSym("null"), alUnquote(pre)), alList(alSym("xa-air-ra-liveness-general"), alSym("mfn"), alSym("order"), alSym("max-iters"))), alList(alList(alSym("fx>"), alSym("nblks"), alUnquote(maxBlks)), alList(alSym("xa-air-ra-liveness-general-ha"), alSym("mfn"), alSym("order"), alSym("max-iters"), alList(alSym("nth"), 4, alUnquote(pre)))), alList(true, alList(alSym("let*"), alList(alList(alUnquote(front), alList(alSym("reverse"), alSym("order"))), alList(alUnquote(wl), alList(alSym("xa-air-ra-liv-st-wl"), alUnquote(front), alSym("nblks"))), alList(alUnquote(eff), alList(alSym("if"), alList(alSym("and"), alList(alSym("numberp"), alSym("max-iters")), alList(alSym("fx>"), alSym("max-iters"), 0)), alSym("max-iters"), alList(alSym("fx*"), alSym("nblks"), 32))), alList(alUnquote(res), alList(alUnquote(wlFn), alList(alSym("cons"), alUnquote(front), nil), alUnquote(wl), 0, 0, alSym("blks"), alSym("nblks"), alList(alSym("nth"), 0, alUnquote(pre)), alList(alSym("nth"), 1, alUnquote(pre)), alList(alSym("nth"), 2, alUnquote(pre)), alList(alSym("nth"), 3, alUnquote(pre)), alList(alSym("xa-air-ra-liv-preds-pv"), alSym("blks"), alSym("nblks")), alList(alSym("xa-air-ra-liv-st-new"), alUnquote(front), alUnquote(wl), alUnquote(w), alSym("nblks")), 0, alUnquote(eff))), alList(alUnquote(st), alList(alSym("nth"), 0, alUnquote(res)))), alList(alSym("list"), alList(alUnquote(decFn), alUnquote(st), 0, 0, alSym("nblks"), nil), alList(alUnquote(decFn), alUnquote(st), alList(alSym("fx*"), alUnquote(w), alSym("nblks")), 0, alSym("nblks"), nil), alList(alSym("nth"), 1, alUnquote(res)), alList(alSym("nth"), 2, alUnquote(res)), alList(alSym("nth"), 4, alUnquote(pre))))))))
}

// Sets bit `v` in `(nw+1)`-word `!i64-vec` `bv` (slot `nw` marks out-of-range); returns updated `bv`.
// local
// !unique: bv: !i64-vec, -> !i64-vec
func xaAirRaBmnSet(bv []int64, v any, nw int64, lim int64) []int64 {
	if ((!numberp(v)) || (v < 0) || (v >= lim)) {
		return i64VecSet(bv, nw, 1)
	} else {
		w := alWrap(alDiv(v, 60))
		b := alWrap((v - alWrap((w * 60))))
		return i64VecSet(bv, w, (alVecRef(bv, w) | alWrap(alShl(1, b))))
	}
}

// Fused single-function `!i64-vec` block use/def scanner (keeps both `uv` and `dv` uniquely owned without borrows).
// local
// !unique: uv: !i64-vec, dv: !i64-vec
func xaAirRaLivBmnBlkUd(minsts any, i int64, n int64, nw int64, lim int64, uops any, dops any, uv []int64, dv []int64, hasA any) any {
	if pairp(uops) {
		v := alVecRef(alHead(uops), 1)
		if ((!numberp(v)) || (v < 0) || (v >= lim)) {
			return xaAirRaLivBmnBlkUd(minsts, i, n, nw, lim, alTail(uops), dops, i64VecSet(uv, nw, 1), dv, hasA)
		} else {
			w := alWrap(alDiv(v, 60))
			bit := alWrap(alShl(1, alWrap((v - alWrap((w * 60))))))
			return xaAirRaLivBmnBlkUd(
				minsts,
				i,
				n,
				nw,
				lim,
				alTail(uops),
				dops,
				func() any { if ((alVecRef(dv, w) & bit) == 0) { return i64VecSet(uv, w, (alVecRef(uv, w) | bit)) }; return uv }(),
				dv,
				hasA,
			)
		}
	} else if pairp(dops) {
		return xaAirRaLivBmnBlkUd(
			minsts,
			i,
			n,
			nw,
			lim,
			nil,
			alTail(dops),
			uv,
			xaAirRaBmnSet(dv, alVecRef(alHead(dops), 1), nw, lim),
			hasA,
		)
	} else if (i >= n) {
		if ((alVecRef(uv, nw) == 0) && (alVecRef(dv, nw) == 0)) {
			return []any{uv, dv, hasA}
		} else {
			return nil
		}
	} else {
		mi := alVecRef(minsts, i)
		return xaAirRaLivBmnBlkUd(
			minsts,
			alWrap((i + 1)),
			n,
			nw,
			lim,
			alVecRef(mi, 1),
			alVecRef(mi, 2),
			uv,
			dv,
			alOr(hasA, func() any { return (!((alVecRef(mi, 4) & 16) == 0)) }),
		)
	}
}

// Encodes vreg list `xs` into an `(nw+1)`-word `!i64-vec` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
func xaAirRaBmnFromList(xs any, nw int64, lim int64, bv []int64) []int64 {
	if (xs == nil) {
		return bv
	} else {
		return xaAirRaBmnFromList(alTail(xs), nw, lim, xaAirRaBmnSet(bv, alHead(xs), nw, lim))
	}
}

// Encodes edge-copy source vreg IDs into `(nw+1)`-word `!i64-vec` `bv` (slot `nw` flags OOB).
// local
// !unique: bv: !i64-vec, -> !i64-vec
func xaAirRaLivBmnEcSrcs(pairs any, nw int64, lim int64, bv []int64) []int64 {
	if (pairs == nil) {
		return bv
	} else {
		return xaAirRaLivBmnEcSrcs(alTail(pairs), nw, lim, xaAirRaBmnSet(bv, alTail(alHead(pairs)), nw, lim))
	}
}

// Bitwise-ORs `nw` words of `b` into `!i64-vec` `a`.
// local
// !unique: a: !i64-vec, -> !i64-vec
func xaAirRaBmnOrInto(w int64, nw int64, a []int64, b any) []int64 {
	if (w >= nw) {
		return a
	} else {
		return xaAirRaBmnOrInto(alWrap((w + 1)), nw, i64VecSet(a, w, (alVecRef(a, w) | alVecRef(b, w))), b)
	}
}

// Builds a per-successor assoc list of `nw`-word edge-copy source `i64-vec`s, or nil on out-of-range.
// local
func xaAirRaLivBmnEcMap(ecs any, nw int64, lim int64, ecMap any) any {
	if (ecs == nil) {
		if (ecMap == nil) {
			return []any{}
		} else {
			return ecMap
		}
	} else {
		e := alHead(ecs)
		sbid := nth(0, e)
		var srcs []int64 = xaAirRaLivBmnEcSrcs(nth(1, e), nw, lim, i64VecMake(alWrap((nw + 1)), 0)) // !unique
		if (!(alVecRef(srcs, nw) == 0)) {
			return nil
		} else {
			prev := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(sbid, ecMap) }()
			merged := func() any { if (prev == nil) { return srcs }; return xaAirRaBmnOrInto(0, nw, srcs, prev) }()
			return xaAirRaLivBmnEcMap(
				alTail(ecs),
				nw,
				lim,
				xaAirRaAlistPutInt(
					sbid,
					merged,
					func() any { if vecp(ecMap) { return nil }; return ecMap }(),
					nil,
				),
			)
		}
	}
}

// Precomputes `nw`-word bitmask tables and arena presence across all blocks.
// local
func xaAirRaLivBmnPre(blks any, i int64, nblks int64, nw int64, lim int64, useAcc any, defAcc any, paramAcc any, ecAcc any, hasA any) any {
	if (i >= nblks) {
		return []any{
			xaAirListToVec(reverse(useAcc)),
			xaAirListToVec(reverse(defAcc)),
			xaAirListToVec(reverse(paramAcc)),
			xaAirListToVec(reverse(ecAcc)),
			hasA,
		}
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		ud := xaAirRaLivBmnBlkUd(
			minsts,
			0,
			alLen(minsts),
			nw,
			lim,
			nil,
			nil,
			i64VecMake(alWrap((nw + 1)), 0),
			i64VecMake(alWrap((nw + 1)), 0),
			hasA,
		)
		if (ud == nil) {
			return nil
		} else {
			pBm := xaAirRaBmnFromList(alVecRef(blk, 3), nw, lim, i64VecMake(alWrap((nw + 1)), 0))
			if (!(alVecRef(pBm, nw) == 0)) {
				return nil
			} else {
				ecMap := xaAirRaLivBmnEcMap(alVecRef(blk, 6), nw, lim, nil)
				if (ecMap == nil) {
					return nil
				} else {
					return xaAirRaLivBmnPre(
						blks,
						alWrap((i + 1)),
						nblks,
						nw,
						lim,
						alCons(nth(0, ud), useAcc),
						alCons(nth(1, ud), defAcc),
						alCons(pBm, paramAcc),
						alCons(ecMap, ecAcc),
						nth(2, ud),
					)
				}
			}
		}
	}
}

// Zeros `nw` scratch words starting at `scr` in `!i64-vec` `st`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBmnZero(j int64, nw int64, scr int64, st []int64) []int64 {
	if (j >= nw) {
		return st
	} else {
		return xaAirRaLivBmnZero(alWrap((j + 1)), nw, scr, i64VecSet(st, alWrap((scr + j)), 0))
	}
}

// ORs one successor's `(live-in(s) & ~param(s)) | ec(b->s)` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBmnOrSucc(j int64, nw int64, sbase int64, scr int64, sp any, ec any, st []int64) []int64 {
	if (j >= nw) {
		return st
	} else {
		e := (xaAirRaBmAndnot(alVecRef(st, alWrap((sbase + j))), alVecRef(sp, j)) | func() any { if (ec == nil) { return 0 }; return alVecRef(ec, j) }())
		cur := alVecRef(st, alWrap((scr + j)))
		nv := (cur | e)
		return xaAirRaLivBmnOrSucc(
			alWrap((j + 1)),
			nw,
			sbase,
			scr,
			sp,
			ec,
			func() any { if (nv == cur) { return st }; return i64VecSet(st, alWrap((scr + j)), nv) }(),
		)
	}
}

// Accumulates `nw`-word live-out over successors `succs` into scratch `[scr, scr + nw)`.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBmnOut(succs any, n int64, nw int64, scr int64, paramVec any, ecMap any, st []int64) []int64 {
	if (succs == nil) {
		return st
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < n)) {
			sp := alVecRef(paramVec, s)
			ec := func() any { if vecp(ecMap) { return nil }; return xaAirRaAlistGetInt(s, ecMap) }()
			return xaAirRaLivBmnOut(
				alTail(succs),
				n,
				nw,
				scr,
				paramVec,
				ecMap,
				xaAirRaLivBmnOrSucc(0, nw, alWrap((nw * s)), scr, sp, ec, st),
			)
		} else {
			return xaAirRaLivBmnOut(alTail(succs), n, nw, scr, paramVec, ecMap, st)
		}
	}
}

// Commits scratch live-out and recomputes live-in for block `bid`, setting `st[scr]` to 1 iff live-in changed.
// local
// !unique: st: !i64-vec, -> !i64-vec
func xaAirRaLivBmnCommit(j int64, nw int64, ib int64, ob int64, scr int64, uv any, dv any, chg int64, st []int64) []int64 {
	if (j >= nw) {
		return i64VecSet(st, scr, chg)
	} else {
		no := alVecRef(st, alWrap((scr + j)))
		ni := (alVecRef(uv, j) | xaAirRaBmAndnot(no, alVecRef(dv, j)))
		oi := alVecRef(st, alWrap((ib + j)))
		oo := alVecRef(st, alWrap((ob + j)))
		var st1 []int64 = func() any { if (no == oo) { return st }; return i64VecSet(st, alWrap((ob + j)), no) }() // !unique
		var st2 []int64 = func() any { if (ni == oi) { return st1 }; return i64VecSet(st1, alWrap((ib + j)), ni) }() // !unique
		return xaAirRaLivBmnCommit(
			alWrap((j + 1)),
			nw,
			ib,
			ob,
			scr,
			uv,
			dv,
			func() any { if (ni == oi) { return chg }; return 1 }(),
			st2,
		)
	}
}

// General `nw`-word FIFO worklist liveness solver (same termination/truncation contract as 60/120/240-bit solvers).
// local
// !unique: st: !i64-vec
func xaAirRaLivBmnWl(q any, wl any, k int64, e int64, cx any, st []int64, iters int64) any {
	blks := alVecRef(cx, 0)
	n := alVecRef(cx, 1)
	nw := alVecRef(cx, 2)
	fbase := alVecRef(cx, 3)
	scr := alVecRef(cx, 4)
	pv := alVecRef(cx, 9)
	maxIters := alVecRef(cx, 10)
	if (k < e) {
		b := alVecRef(pv, alWrap((alWrap((2 * n)) + k)))
		if (wl >= 0) {
			bit := alWrap(alShl(1, b))
			if ((wl & bit) == 0) {
				return xaAirRaLivBmnWl(xaAirRaQPush(b, q), (wl | bit), alWrap((k + 1)), e, cx, st, iters)
			} else {
				return xaAirRaLivBmnWl(q, wl, alWrap((k + 1)), e, cx, st, iters)
			}
		} else if (alVecRef(st, alWrap((fbase + b))) == 0) {
			return xaAirRaLivBmnWl(
				xaAirRaQPush(b, q),
				wl,
				alWrap((k + 1)),
				e,
				cx,
				i64VecSet(st, alWrap((fbase + b)), 1),
				iters,
			)
		} else {
			return xaAirRaLivBmnWl(q, wl, alWrap((k + 1)), e, cx, st, iters)
		}
	} else if alTruthy(xaAirRaQEmptyP(q)) {
		return []any{st, iters, nil}
	} else if ((maxIters > 0) && (iters >= maxIters)) {
		return []any{st, iters, true}
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		var st1 []int64 = func() any { if (wl < 0) { return i64VecSet(st, alWrap((fbase + bid)), 0) }; return st }() // !unique
		var st2 []int64 = xaAirRaLivBmnOut(
			alVecRef(alVecRef(blks, bid), 5),
			n,
			nw,
			scr,
			alVecRef(cx, 7),
			alVecRef(alVecRef(cx, 8), bid),
			xaAirRaLivBmnZero(0, nw, scr, st1),
		) // !unique
		ib := alWrap((nw * bid))
		ob := alWrap((alWrap((nw * n)) + ib))
		var st3 []int64 = xaAirRaLivBmnCommit(
			0,
			nw,
			ib,
			ob,
			scr,
			alVecRef(alVecRef(cx, 5), bid),
			alVecRef(alVecRef(cx, 6), bid),
			0,
			st2,
		) // !unique
		chg := alVecRef(st3, scr)
		wl1 := func() any { if (wl < 0) { return wl }; return xaAirRaBmAndnot(wl, alWrap(alShl(1, bid))) }()
		if (chg == 0) {
			return xaAirRaLivBmnWl(q1, wl1, 0, 0, cx, st3, alWrap((iters + 1)))
		} else {
			return xaAirRaLivBmnWl(
				q1,
				wl1,
				xaAirRaLpStart(pv, bid),
				alVecRef(pv, bid),
				cx,
				st3,
				alWrap((iters + 1)),
			)
		}
	}
}

// Decodes `nw` words at `[k, k + nw)` into a reversed ascending integer list.
// local
func xaAirRaLivBmnDecWords(st any, k int64, w int64, nw int64, acc any) any {
	if (w >= nw) {
		return acc
	} else {
		return xaAirRaLivBmnDecWords(
			st,
			k,
			alWrap((w + 1)),
			nw,
			xaAirRaBmToListRev(alVecRef(st, alWrap((k + w))), alWrap((60 * w)), acc),
		)
	}
}

// Decodes `nw`-word sets of blocks `[i, n)` at word base `base` into canonical ascending integer-set lists.
// local
func xaAirRaLivBmnDecode(st any, base int64, nw int64, i int64, n int64, acc any) any {
	if (i >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRaLivBmnDecode(
			st,
			base,
			nw,
			alWrap((i + 1)),
			n,
			alCons(reverse(xaAirRaLivBmnDecWords(st, alWrap((base + alWrap((nw * i)))), 0, nw, nil)), acc),
		)
	}
}

// General `nw`-word bitmask liveness driver for `240 < nv <= 2400` when state size fits within 4000 slots.
// local
func xaAirRaLivenessBmn(mfn any, blks any, nblks int64, nw int64, order any, maxIters any) any {
	lim := alWrap((60 * nw))
	pre := xaAirRaLivBmnPre(blks, 0, nblks, nw, lim, nil, nil, nil, nil, nil)
	if (pre == nil) {
		return xaAirRaLivenessGeneral(mfn, order, maxIters)
	} else {
		front := reverse(order)
		wl := xaAirRaLivStWl(front, nblks)
		eff := func() any { if (numberp(maxIters) && (maxIters > 0)) { return maxIters }; return alWrap((nblks * 32)) }()
		fbase := alWrap((alWrap((2 * nw)) * nblks))
		cx := []any{
			blks,
			nblks,
			nw,
			fbase,
			alWrap((fbase + nblks)),
			nth(0, pre),
			nth(1, pre),
			nth(2, pre),
			nth(3, pre),
			xaAirRaLivPredsPv(blks, nblks),
			eff,
		}
		res := xaAirRaLivBmnWl(alCons(front, nil), wl, 0, 0, cx, xaAirRaLivStNew(front, wl, nw, nblks), 0)
		st := nth(0, res)
		return []any{
			xaAirRaLivBmnDecode(st, 0, nw, 0, nblks, nil),
			xaAirRaLivBmnDecode(st, alWrap((nw * nblks)), nw, 0, nblks, nil),
			nth(1, res),
			nth(2, res),
			nth(4, pre),
		}
	}
}

// Top-level liveness entry point dispatching to 60-bit, 120-bit, 240-bit, or general W-word bitmask solvers before
// falling back to sorted integer sets; returns `(live-in live-out iters truncated-p has-arena-p)`.
func xaAirRaLiveness(mfn any, order any, maxIters any) any {
	blks := alVecRef(mfn, 3)
	nblks := alLen(blks)
	vregs := alVecRef(mfn, 2)
	nv := alLen(vregs)
	if (nblks == 0) {
		return []any{[]any{}, []any{}, 0, nil, nil}
	} else if ((nv <= 60) && alTruthy(xaAirRaLivVregsLimOkP(vregs, 0, nv, 60))) {
		pre := xaAirRaLivBmPrecomputeLoop(blks, 0, nblks, nil, nil, nil, nil, nil)
		if (pre == nil) {
			return xaAirRaLivenessGeneral(mfn, order, maxIters)
		} else if (nblks > 1333) {
			return xaAirRaLivenessGeneralHa(mfn, order, maxIters, nth(4, pre))
		} else {
			initFront := reverse(order)
			wl := xaAirRaLivStWl(initFront, nblks)
			effMax := func() any { if (numberp(maxIters) && (maxIters > 0)) { return maxIters }; return alWrap((nblks * 32)) }()
			res := xaAirRaLivBmWlLoop(
				alCons(initFront, nil),
				wl,
				0,
				0,
				blks,
				nblks,
				nth(0, pre),
				nth(1, pre),
				nth(2, pre),
				nth(3, pre),
				xaAirRaLivPredsPv(blks, nblks),
				xaAirRaLivStNew(initFront, wl, 1, nblks),
				0,
				effMax,
			)
			sets := xaAirRaLivBmDecode(0, nblks, nth(0, res), nil, nil)
			return []any{alHead(sets), alTail(sets), nth(1, res), nth(2, res), nth(4, pre)}
		}
	} else if ((nv <= 120) && alTruthy(xaAirRaLivVregsLimOkP(vregs, 0, nv, 120))) {
		return xaAirRaLivBmDispatch(2, 799, xaAirRaLivBm2Precompute, xaAirRaLivBm2WlLoop, xaAirRaLivBm2Decode)
	} else if ((nv <= 240) && alTruthy(xaAirRaLivVregsLimOkP(vregs, 0, nv, 240))) {
		return xaAirRaLivBmDispatch(4, 443, xaAirRaLivBm4Precompute, xaAirRaLivBm4WlLoop, xaAirRaLivBm4Decode)
	} else if ((nv <= 2400) &&
		alTruthy(func() any {
			nw := alWrap(alDiv(alWrap((nv + 59)), 60))
			return alAnd(
				(alWrap((alWrap((alWrap((alWrap((2 * nw)) * nblks)) + nblks)) + nw)) <= 4000),
				func() any {
					return xaAirRaLivVregsLimOkP(vregs, 0, nv, alWrap((60 * nw)))
				},
			)
		}())) {
		return xaAirRaLivenessBmn(mfn, blks, nblks, alWrap(alDiv(alWrap((nv + 59)), 60)), order, maxIters)
	} else {
		return xaAirRaLivenessGeneral(mfn, order, maxIters)
	}
}

// Accessor for the virtual register ID of a live interval.
func xaAirRaIvVid(iv any) any {
	return alVecRef(iv, 0)
}

// Accessor for the first linear program position where the interval is live (`-1` if unreferenced).
func xaAirRaIvStart(iv any) any {
	return alVecRef(iv, 2)
}

// Accessor for crossed call, safepoint and clobber positions. Checked intervals carry a list; allocator records
// carry nil, `crossed` or `csp` (includes a cold safepoint); `span` means only the linear span is known.
func xaAirRaIvXp(iv any) any {
	if (alLen(iv) > 11) {
		return alVecRef(iv, 11)
	} else {
		return alSym("span")
	}
}

// Accessor for the vregs edge-copied into this interval's block parameter (its copy sources), or nil.
func xaAirRaIvEin(iv any) any {
	if (alLen(iv) > 12) {
		return alVecRef(iv, 12)
	} else {
		return nil
	}
}

// Accessor for the block parameters this interval's vreg is edge-copied into, or nil.
func xaAirRaIvEout(iv any) any {
	if (alLen(iv) > 13) {
		return alVecRef(iv, 13)
	} else {
		return nil
	}
}

// Accessor for the exact live ranges `((lo . hi) ...)` (ascending, disjoint, closed), or the single span range when the
// record carries none (single-block and fast-allocator intervals).
func xaAirRaIvRanges(iv any) any {
	rs := func() any { if (alLen(iv) > 14) { return alVecRef(iv, 14) }; return nil }()
	if (rs == nil) {
		return []any{alCons(alVecRef(iv, 2), alVecRef(iv, 3))}
	} else {
		return rs
	}
}

// Accessor for the copy-class root: the single-def vreg whose bits this pure re-typing copy holds, or nil.
func xaAirRaIvCroot(iv any) any {
	if (alLen(iv) > 15) {
		return alVecRef(iv, 15)
	} else {
		return nil
	}
}

// Secondary tie of an interval (x86-64 commutative ops): the second operand, whose register the destination takes
// when the first operand's is busy (the backend then operates on it in place), or nil.
func xaAirRaIvTied2(iv any) any {
	if (alLen(iv) > 17) {
		return alVecRef(iv, 17)
	} else {
		return nil
	}
}

// Copy-class identity of an interval: its class root when it is a pure copy, else its own vreg ID.
func xaAirRaIvClass(iv any) any {
	r := xaAirRaIvCroot(iv)
	if (r == nil) {
		return alVecRef(iv, 0)
	} else {
		return r
	}
}

// Accessor for the list of all built live intervals inside an `ra-ivinfo` bundle.
func xaAirRaIvinfoIvs(info any) any {
	return alVecRef(info, 1)
}

// Accessor for the list of `(start . end)` hardware condition-flag live ranges.
func xaAirRaIvinfoFlagRanges(info any) any {
	return alVecRef(info, 2)
}

// Accessor for the ordered list of linear safepoint instruction positions.
func xaAirRaIvinfoSafepoints(info any) any {
	return alVecRef(info, 3)
}

// Accessor for the ordered list of linear non-tail call instruction positions.
func xaAirRaIvinfoCalls(info any) any {
	return alVecRef(info, 4)
}

// Accessor for explicit `(pos . reg-list)` clobber records collected during interval numbering.
func xaAirRaIvinfoClobbers(info any) any {
	return alVecRef(info, 5)
}

// Accessor for `(ae-pos res-vids closing-rid)` descriptors driving arena-exit root scrubbing.
func xaAirRaIvinfoArenaExits(info any) any {
	return alVecRef(info, 6)
}

// Accessor for the map from block ID to `(blk-start . blk-end)` linear position bounds.
func xaAirRaIvinfoBlkSpans(info any) any {
	return alVecRef(info, 7)
}

// Accessor for linear positions where a MIR op illegally clobbers live hardware flags.
func xaAirRaIvinfoFlagClobs(info any) any {
	return alVecRef(info, 9)
}

// Accessor for the ascending cold-safepoint positions (nil for bundles built before the full interval walk).
func xaAirRaIvinfoCsps(info any) any {
	if (alLen(info) > 10) {
		return alVecRef(info, 10)
	} else {
		return nil
	}
}

// Accessor for the soft fixed-operand uses `(reg pos . vid)` of non-call instructions, latest first (nil for bundles
// built without the interval walk).
func xaAirRaIvinfoSoft(info any) any {
	if (alLen(info) > 11) {
		return alVecRef(info, 11)
	} else {
		return nil
	}
}

// Accessor for the clobber structure built with the intervals for a target (records in compact crossing form with
// clobber masks), or nil for the checker's bundles.
func xaAirRaIvinfoClobMap(info any) any {
	if (alLen(info) > 12) {
		return alVecRef(info, 12)
	} else {
		return nil
	}
}

// Assign unique deterministic integer region IDs (1, 2, ...) to each arena-enter site (bid . idx)
// Packs a `(bid, inst-idx)` arena-enter coordinate into a unique integer map key.
func xaAirRaArenaIdKey(bid any, idx any) any {
	return alWrap((alWrap((bid * 65536)) + idx))
}

// Scans one block's instructions and assigns sequential positive region IDs to each `h.arena.enter` site.
func xaAirRaAssignArenaIdsInsts(minsts any, i any, n any, bid any, nextRid any, idMap any) any {
	if (i >= n) {
		return alCons(nextRid, idMap)
	} else {
		fl := alVecRef(alVecRef(minsts, i), 4)
		if (!((fl & 16) == 0)) {
			return xaAirRaAssignArenaIdsInsts(
				minsts,
				alWrap((i + 1)),
				n,
				bid,
				alWrap((nextRid + 1)),
				alPut(idMap, xaAirRaArenaIdKey(bid, i), nextRid),
			)
		} else {
			return xaAirRaAssignArenaIdsInsts(minsts, alWrap((i + 1)), n, bid, nextRid, idMap)
		}
	}
}

// Assigns deterministic integer arena region IDs across all blocks of a MIR function.
func xaAirRaAssignArenaIdsBlks(blks any, i any, n any, nextRid any, idMap any) any {
	if (i >= n) {
		return idMap
	} else {
		blk := alVecRef(blks, i)
		minsts := alVecRef(blk, 4)
		r := xaAirRaAssignArenaIdsInsts(minsts, 0, alLen(minsts), i, nextRid, idMap)
		return xaAirRaAssignArenaIdsBlks(blks, alWrap((i + 1)), n, alHead(r), alTail(r))
	}
}

// Forward CFG propagation of explicit arena region stack (list of enclosing rid ints, innermost at car).
// Steps enclosing arena and catch stacks through a block's instructions, snapshotting `(hid astk cstk)` at each
// `h.catch.enter` site (`ce-rem`: ascending `(inst-idx . handler-bid)`); returns `(vec astk cstk snapshots)`.
func xaAirRaArenaBlkStep(minsts any, i any, n any, bid any, idMap any, astk any, cstk any, ceRem any, hAcc any) any {
	if (i >= n) {
		return []any{astk, cstk, reverse(hAcc)}
	} else {
		fl := xaAirRaMinstFlags(alVecRef(minsts, i))
		ceHit := (pairp(ceRem) && (alHead(alHead(ceRem)) == i))
		ceNext := func() any { if alTruthy(ceHit) { return alTail(ceRem) }; return ceRem }()
		hAcc1 := func() any { if alTruthy(ceHit) { return alCons([]any{alTail(alHead(ceRem)), astk, cstk}, hAcc) }; return hAcc }()
		cstk1 := func() any {
			if alTruthy(ceHit) {
				return alCons(alTail(alHead(ceRem)), cstk)
			} else if (!((fl & 128) == 0)) {
				if pairp(cstk) {
					return alTail(cstk)
				} else {
					return nil
				}
			} else {
				return cstk
			}
		}()
		astk1 := func() any {
			if (!((fl & 16) == 0)) {
				rid0 := alGet(idMap, xaAirRaArenaIdKey(bid, i))
				rid := func() any { if (rid0 == nil) { return 1 }; return rid0 }()
				return alCons(rid, astk)
			} else if (!((fl & 32) == 0)) {
				if pairp(astk) {
					return alTail(astk)
				} else {
					return nil
				}
			} else {
				return astk
			}
		}()
		return xaAirRaArenaBlkStep(minsts, alWrap((i + 1)), n, bid, idMap, astk1, cstk1, ceNext, hAcc1)
	}
}

// Propagates handler entry arena and catch stacks captured at `h.catch.enter` sites to unvisited handlers.
func xaAirRaArenaPropHandlers(hEdges any, nblks any, arenaIn any, cstkIn any, q any, vis any) any {
	if (hEdges == nil) {
		return []any{arenaIn, cstkIn, q, vis}
	} else {
		he := alHead(hEdges)
		s := nth(0, he)
		hAstk := nth(1, he)
		hCstk := nth(2, he)
		if ((s >= 0) && (s < nblks) && (!(alHas(vis, s)))) {
			return xaAirRaArenaPropHandlers(
				alTail(hEdges),
				nblks,
				alPut(arenaIn, s, hAstk),
				alPut(cstkIn, s, hCstk),
				xaAirRaQPush(s, q),
				alPut(vis, s, true),
			)
		} else {
			return xaAirRaArenaPropHandlers(alTail(hEdges), nblks, arenaIn, cstkIn, q, vis)
		}
	}
}

// Propagates a block's exit arena and catch stacks to unvisited normal CFG successors on the BFS queue. Its
// abnormal catch edges are not among them: their handlers enter with the snapshot of their own `h.catch.enter`.
func xaAirRaArenaPropSuccs(succs any, outAstk any, outCstk any, nblks any, arenaIn any, cstkIn any, q any, vis any) any {
	if (succs == nil) {
		return []any{arenaIn, cstkIn, q, vis}
	} else {
		s := alHead(succs)
		if ((s >= 0) && (s < nblks) && (!(alHas(vis, s)))) {
			return xaAirRaArenaPropSuccs(
				alTail(succs),
				outAstk,
				outCstk,
				nblks,
				alPut(arenaIn, s, outAstk),
				alPut(cstkIn, s, outCstk),
				xaAirRaQPush(s, q),
				alPut(vis, s, true),
			)
		} else {
			return xaAirRaArenaPropSuccs(alTail(succs), outAstk, outCstk, nblks, arenaIn, cstkIn, q, vis)
		}
	}
}

// Forward CFG BFS computing each reachable block's entry arena region stack and active catch stack.
func xaAirRaArenaWlLoop(q any, vis any, blks any, nblks any, idMap any, arenaIn any, cstkIn any) any {
	if alTruthy(xaAirRaQEmptyP(q)) {
		return alCons(arenaIn, cstkIn)
	} else {
		pop := xaAirRaQPop(q)
		bid := alHead(pop)
		q1 := alTail(pop)
		blk := alVecRef(blks, bid)
		inAstk := alGet(arenaIn, bid)
		inCstk := alGet(cstkIn, bid)
		minsts := xaAirRaMblkMinsts(blk)
		step := xaAirRaArenaBlkStep(
			minsts,
			0,
			alLen(minsts),
			bid,
			idMap,
			inAstk,
			inCstk,
			xaAirRaMblkCatchEnters(blk),
			nil,
		)
		r1 := xaAirRaArenaPropHandlers(alVecRef(step, 2), nblks, arenaIn, cstkIn, q1, vis)
		res := xaAirRaArenaPropSuccs(
			xaAirRaMblkNormSuccs(blk),
			alVecRef(step, 0),
			alVecRef(step, 1),
			nblks,
			alVecRef(r1, 0),
			alVecRef(r1, 1),
			alVecRef(r1, 2),
			alVecRef(r1, 3),
		)
		return xaAirRaArenaWlLoop(
			alVecRef(res, 2),
			alVecRef(res, 3),
			blks,
			nblks,
			idMap,
			alVecRef(res, 0),
			alVecRef(res, 1),
		)
	}
}

// True when two arena region stacks are the same list of region ids.
func xaAirRaArenaStkEqP(a any, b any) any {
	if (a == nil) {
		return (b == nil)
	} else if (b == nil) {
		return nil
	} else if (!(alHead(a) == alHead(b))) {
		return nil
	} else {
		return xaAirRaArenaStkEqP(alTail(a), alTail(b))
	}
}

// True when target block `s` is in range and was either never reached by the forward pass or reached with a
// different region stack than `stk`, leaving its entry region undetermined.
func xaAirRaArenaSnapConflictP(s any, stk any, nblks any, arenaIn any) any {
	return ((s >= 0) &&
		(s < nblks) &&
		((!(alHas(arenaIn, s))) || (!(alTruthy(xaAirRaArenaStkEqP(alGet(arenaIn, s), stk))))))
}

// Returns the first handler block id whose `h.catch.enter` snapshot disagrees with its recorded entry stack, or nil.
func xaAirRaArenaHsnapConflictBlk(hsnaps any, nblks any, arenaIn any) any {
	if (hsnaps == nil) {
		return nil
	} else {
		he := alHead(hsnaps)
		s := nth(0, he)
		if alTruthy(xaAirRaArenaSnapConflictP(s, nth(1, he), nblks, arenaIn)) {
			return s
		} else {
			return xaAirRaArenaHsnapConflictBlk(alTail(hsnaps), nblks, arenaIn)
		}
	}
}

// Returns the first normal successor block id whose recorded entry stack is missing or disagrees with `stk`, or nil.
// A jump, branch or back edge into a handler is checked like any other edge; an abnormal catch edge is not in the
// list, since its unwind leaves from inside the block and xa-air-ra-arena-hsnap-conflict-blk settles its snapshot.
func xaAirRaArenaSuccConflictBlk(succs any, stk any, nblks any, arenaIn any) any {
	if (succs == nil) {
		return nil
	} else {
		s := alHead(succs)
		if ((s < 0) || (s >= nblks)) {
			return xaAirRaArenaSuccConflictBlk(alTail(succs), stk, nblks, arenaIn)
		} else if ((!(alHas(arenaIn, s))) || (!(alTruthy(xaAirRaArenaStkEqP(alGet(arenaIn, s), stk))))) {
			return s
		} else {
			return xaAirRaArenaSuccConflictBlk(alTail(succs), stk, nblks, arenaIn)
		}
	}
}

// Returns the target block id of the first merge reached with two different arena region stacks, else nil.
// Checks `h.catch.enter` snapshots and normal edges (xa-air-ra-mblk-norm-succs) strictly over reached blocks, so an
// unreachable `h.catch.enter` exempts nothing and no normal edge into a handler is skipped.
func xaAirRaArenaConflictBlk(blks any, i any, nblks any, idMap any, arenaIn any, cstkIn any) any {
	if (i >= nblks) {
		return nil
	} else if (!(alHas(arenaIn, i))) {
		return xaAirRaArenaConflictBlk(blks, alWrap((i + 1)), nblks, idMap, arenaIn, cstkIn)
	} else {
		blk := alVecRef(blks, i)
		minsts := xaAirRaMblkMinsts(blk)
		step := xaAirRaArenaBlkStep(
			minsts,
			0,
			alLen(minsts),
			i,
			idMap,
			alGet(arenaIn, i),
			alGet(cstkIn, i),
			xaAirRaMblkCatchEnters(blk),
			nil,
		)
		hc := xaAirRaArenaHsnapConflictBlk(alVecRef(step, 2), nblks, arenaIn)
		if (!(hc == nil)) {
			return hc
		} else {
			sc := xaAirRaArenaSuccConflictBlk(xaAirRaMblkNormSuccs(blk), alVecRef(step, 0), nblks, arenaIn)
			if (!(sc == nil)) {
				return sc
			} else {
				return xaAirRaArenaConflictBlk(blks, alWrap((i + 1)), nblks, idMap, arenaIn, cstkIn)
			}
		}
	}
}

// Runs the forward region pass over a MIR block vector and returns `(id-map arena-in conflict-bid cstk-in)` without
// refusing anything, so the allocator can raise the refusal while self-tests and checkers inspect conflicts cleanly.
func xaAirRaArenaCfgProbe(blks any) any {
	nblks := alLen(blks)
	if (nblks == 0) {
		return []any{map[any]any{}, map[any]any{}, nil, map[any]any{}}
	} else {
		idMap := xaAirRaAssignArenaIdsBlks(blks, 0, nblks, 1, map[any]any{})
		if (alLen(idMap) == 0) {
			return []any{idMap, map[any]any{}, nil, map[any]any{}}
		} else {
			initQ := xaAirRaQPush(0, alCons(nil, nil))
			initVis := alPut(map[any]any{}, 0, true)
			wl := xaAirRaArenaWlLoop(
				initQ,
				initVis,
				blks,
				nblks,
				idMap,
				alPut(map[any]any{}, 0, nil),
				alPut(map[any]any{}, 0, nil),
			)
			arenaIn := alHead(wl)
			cstkIn := alTail(wl)
			return []any{idMap, arenaIn, xaAirRaArenaConflictBlk(blks, 0, nblks, idMap, arenaIn, cstkIn), cstkIn}
		}
	}
}

// Builds the `(id-map . arena-in)` arena region context needed to tag arena-born vregs and exit sites, raising
// when an edge disagrees about its target's stack. Guessing the first stack seen leaves dead roots of the other
// region rooted into rewound memory, and widening every region into one lets the fast allocator zero live values.
func xaAirRaComputeArenaCfg(blks any, order any) any {
	pr := xaAirRaArenaCfgProbe(blks)
	bid := nth(2, pr)
	if (bid == nil) {
		return alCons(nth(0, pr), nth(1, pr))
	} else {
		panic(alCat("air-ra: ambiguous arena region stack at block ", alCat(alStr(bid), alCat(" (", alCat(alStr(xaAirRaMblkName(alVecRef(blks, bid))), "): it is reached with two different enclosing with-arena regions")))))
	}
}

// Marks non-parameter vregs live-in to any catch handler block as must-spill so unwinding restores them safely.
func xaAirRaComputeMustSpillLoop(blks any, ord any, liveIn any, m any) any {
	if (ord == nil) {
		return m
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		if alTruthy(alVecRef(blk, 7)) {
			lin := alVecRef(liveIn, bid)
			ps := xaAirRaIsetFromList(alVecRef(blk, 3))
			nonp := xaAirRaIsetDiff(lin, ps)
			return xaAirRaComputeMustSpillLoop(blks, alTail(ord), liveIn, xaAirRaWlSetLoop(nonp, m))
		} else {
			return xaAirRaComputeMustSpillLoop(blks, alTail(ord), liveIn, m)
		}
	}
}

// Widens a vreg's `[start, end]` linear span to include `pos`, initializing it if first seen.
func xaAirRaIvExtendSpan(vid int64, pos int64, spans XaAirRaSpanMap) XaAirRaSpanMap {
	sp := alGet(spans, vid)
	if (sp == nil) {
		return alNarrow[XaAirRaSpanMap](alPut(spans, vid, alCons(pos, pos)))
	} else {
		s0 := alHead(sp)
		e0 := alTail(sp)
		if ((pos >= s0) && (pos <= e0)) {
			return spans
		} else {
			return alNarrow[XaAirRaSpanMap](alPut(spans, vid, alCons(xaAirRaMin2(s0, pos), xaAirRaMax2(e0, pos))))
		}
	}
}

// Records a vreg's span start at its first sighting; the forward interval walk visits positions in non-decreasing
// order, so the first sighting is the minimum (span ends are found by the reverse pass `xa-air-ra-iv-rev-blks`).
func xaAirRaIvNoteStart(vid int64, pos int64, starts XaAirRaIntMap) XaAirRaIntMap {
	if alHas(starts, vid) {
		return starts
	} else {
		return alNarrow[XaAirRaIntMap](alPut(starts, vid, pos))
	}
}

// Start update for an early-clobber def at `ipos`: the only event that can sit below an already-recorded start,
// namely a normal def (`ipos+1`) of the same vreg listed earlier in the same instruction; keeps the minimum.
func xaAirRaIvNoteStartMin(vid any, pos any, starts any) any {
	cur := alGet(starts, vid)
	if ((cur == nil) || (pos < cur)) {
		return alPut(starts, vid, pos)
	} else {
		return starts
	}
}

// Records span starts for every vreg ID in a list (such as block live-in or live-out sets) at `pos`.
func xaAirRaIvNoteStartVids(vids XaAirRaIset, pos int64, starts XaAirRaIntMap) XaAirRaIntMap {
	if (vids == nil) {
		return starts
	} else {
		return xaAirRaIvNoteStartVids(alTail(vids), pos, xaAirRaIvNoteStart(alHead(vids), pos, starts))
	}
}

// Records span starts (when `st-p`) for an instruction's use operands at `ipos` and prepends a `(vid . reg)` event
// to `fixed-ev` per fixed-register use (the first one per vreg in program order becomes its preference).
func xaAirRaIvExtendUses(uses any, ipos any, stP any, spans any, fixedEv any) any {
	if (uses == nil) {
		return alCons(spans, fixedEv)
	} else {
		u := alHead(uses)
		vid := alVecRef(u, 1)
		con := alVecRef(u, 2)
		sp1 := func() any { if alTruthy(stP) { return xaAirRaIvNoteStart(vid, ipos, spans) }; return spans }()
		fe1 := func() any { if (pairp(con) && alEq(alHead(con), alSym("fixed"))) { return alCons(alCons(vid, nth(1, con)), fixedEv) }; return fixedEv }()
		return xaAirRaIvExtendUses(alTail(uses), ipos, stP, sp1, fe1)
	}
}

// Records span starts (when `st-p`) for def operands (at `ipos` for early-clobber, `ipos+1` otherwise), fixed and
// tied hint events (`(vid . reg)`, `(vid . src)`), and arena metadata.
func xaAirRaIvExtendDefs(defs any, uses any, ipos any, curRid any, stP any, spans any, fixedEv any, tiedEv any, arenaM any) any {
	if (defs == nil) {
		return []any{spans, fixedEv, tiedEv, arenaM}
	} else {
		d := alHead(defs)
		vid := alVecRef(d, 1)
		con := alVecRef(d, 2)
		dpos := func() any { if alEq(con, alSym("early")) { return ipos }; return alWrap((ipos + 1)) }()
		sp1 := func() any {
			if (!alTruthy(stP)) {
				return spans
			} else if alEq(con, alSym("early")) {
				return xaAirRaIvNoteStartMin(vid, dpos, spans)
			} else {
				return xaAirRaIvNoteStart(vid, dpos, spans)
			}
		}()
		fm1 := func() any { if (pairp(con) && alEq(alHead(con), alSym("fixed"))) { return alCons(alCons(vid, nth(1, con)), fixedEv) }; return fixedEv }()
		tm1 := func() any {
			if (pairp(con) && alEq(alHead(con), alSym("tied")) && pairp(alTail(con))) {
				uidx := nth(1, con)
				if (numberp(uidx) && (uidx >= 0) && (uidx < xaListLen(uses))) {
					return alCons(alCons(vid, alVecRef(nth(uidx, uses), 1)), tiedEv)
				} else {
					return tiedEv
				}
			} else {
				return tiedEv
			}
		}()
		am1 := func() any { if (!(curRid == nil)) { return alPut(arenaM, vid, curRid) }; return arenaM }()
		return xaAirRaIvExtendDefs(alTail(defs), uses, ipos, curRid, stP, sp1, fm1, tm1, am1)
	}
}

// Tags a block's formal parameter vregs with the innermost enclosing arena region ID active on block entry.
func xaAirRaIvMarkVidsArena(vids any, rid any, arenaM any) any {
	if ((vids == nil) || (rid == nil)) {
		return arenaM
	} else {
		return xaAirRaIvMarkVidsArena(alTail(vids), rid, alPut(arenaM, alHead(vids), rid))
	}
}

// True when no operand of `opnds` carries a pair constraint (`(fixed r)` / `(tied k)`), so the interval walk has no
// hint to record for them.
func xaAirRaOpndsPlainP(opnds any) any {
	if (opnds == nil) {
		return true
	} else if pairp(alVecRef(alHead(opnds), 2)) {
		return nil
	} else {
		return xaAirRaOpndsPlainP(alTail(opnds))
	}
}

// Prepends `(reg pos . vid)` for every fixed-register use among `uses` at `ipos` (soft fixed-operand clobbers of a
// non-call instruction, see xa-air-ra-clob-map-with-soft).
func xaAirRaWalkSoftUses(uses any, ipos any, acc any) any {
	if (uses == nil) {
		return acc
	} else {
		u := alHead(uses)
		con := alVecRef(u, 2)
		return xaAirRaWalkSoftUses(
			alTail(uses),
			ipos,
			func() any { if (pairp(con) && alEq(alHead(con), alSym("fixed"))) { return alCons(alCons(nth(1, con), alCons(ipos, alVecRef(u, 1))), acc) }; return acc }(),
		)
	}
}

// Linearly numbers one block's instructions (2 slots per inst) while tracking spans, fixed/tied hint events (newest
// first), flag ranges/clobbers, safepoints, calls, arena exits, and (fused into the same pass) cold-safepoint positions
// `csp-acc`, soft fixed-operand uses `soft-acc`, defined vregs `dlist` and the candidate pure copies `cand-l`.
// local
func xaAirRaIvWalkInsts(minsts []any, i int64, n int64, blkStart int64, bid int64, idMap any, astk any, stP any, spans any, fixedEv any, tiedEv any, arenaM any, cand any, flagOpen any, frAcc any, spAcc any, callAcc any, clobAcc any, aeAcc any, fclobAcc any, cspAcc any, softAcc any, dlist any, candL any, x64P any, coldP any, tied2Ev any) any {
	if (i >= n) {
		blkEnd := alWrap((blkStart + alWrap((2 * alWrap((n + 1))))))
		frAcc1 := func() any { if (flagOpen == nil) { return frAcc }; return alCons(alCons(flagOpen, blkEnd), frAcc) }()
		return []any{
			blkEnd,
			spans,
			fixedEv,
			tiedEv,
			arenaM,
			frAcc1,
			spAcc,
			callAcc,
			clobAcc,
			aeAcc,
			fclobAcc,
			cand,
			cspAcc,
			softAcc,
			dlist,
			candL,
			tied2Ev,
		}
	} else {
		mi := alVecRef(minsts, i)
		clobs := alVecRef(mi, 3)
		fl := alVecRef(mi, 4)
		if ((fl == 0) && (clobs == nil) && (astk == nil)) {
			ipos := alWrap((blkStart + alWrap((2 * alWrap((i + 1))))))
			uses := alVecRef(mi, 1)
			defs := alVecRef(mi, 2)
			ur := func() any {
				if ((uses == nil) ||
					((!alTruthy(stP)) &&
						alTruthy(func() any { if (alTail(uses) == nil) { return (!(pairp(alVecRef(alHead(uses), 2)))) }; return xaAirRaOpndsPlainP(uses) }()))) {
					return nil
				} else {
					return xaAirRaIvExtendUses(uses, ipos, stP, spans, fixedEv)
				}
			}()
			sp1 := func() any { if (ur == nil) { return spans }; return alHead(ur) }()
			fm1 := func() any { if ((ur == nil) || alTruthy(coldP)) { return fixedEv }; return alTail(ur) }()
			dr := func() any {
				if ((defs == nil) ||
					((!alTruthy(stP)) &&
						alTruthy(func() any { if (alTail(defs) == nil) { return (!(pairp(alVecRef(alHead(defs), 2)))) }; return xaAirRaOpndsPlainP(defs) }()))) {
					return nil
				} else {
					return xaAirRaIvExtendDefs(defs, uses, ipos, nil, stP, sp1, fm1, tiedEv, arenaM)
				}
			}()
			oneDef := (pairp(defs) && (alTail(defs) == nil))
			ohk := func() any { if (alTruthy(oneDef) && pairp(uses)) { return xaAirRaOpHintKind(alVecRef(mi, 0), x64P, (alTail(uses) == nil)) }; return 0 }()
			copyP := (ohk == 4)
			hk0 := func() any { if alTruthy(copyP) { return 0 }; return ohk }()
			hk := func() any {
				if (hk0 == 0) {
					return 0
				} else if (!(pairp(alVecRef(alHead(defs), 2)))) {
					return hk0
				} else if ((hk0 == 2) && pairp(alTail(uses))) {
					return 2
				} else {
					return 0
				}
			}()
			tm1 := func() any { if (dr == nil) { return tiedEv }; return alVecRef(dr, 2) }()
			tm2 := func() any { if (alTruthy(copyP) || (hk == 1) || (hk == 3)) { return xaAirRaIvCopyHint(uses, defs, tm1) }; return tm1 }()
			t2e := func() any {
				if ((hk >= 2) &&
					pairp(alTail(uses)) &&
					(!(alVecRef(alHead(uses), 1) == alVecRef(alHead(alTail(uses)), 1)))) {
					return alCons(alCons(alVecRef(alHead(defs), 1), alVecRef(alHead(alTail(uses)), 1)), tied2Ev)
				} else {
					return tied2Ev
				}
			}()
			candNewP := alAnd(copyP, func() any { return (!(alVecRef(alHead(defs), 1) == alVecRef(alHead(uses), 1))) })
			return xaAirRaIvWalkInsts(
				minsts,
				alWrap((i + 1)),
				n,
				blkStart,
				bid,
				idMap,
				astk,
				stP,
				func() any { if (dr == nil) { return sp1 }; return alVecRef(dr, 0) }(),
				func() any { if (dr == nil) { return fm1 }; return alVecRef(dr, 1) }(),
				tm2,
				func() any { if (dr == nil) { return arenaM }; return alVecRef(dr, 3) }(),
				func() any { if alTruthy(candNewP) { return alPut(cand, alVecRef(alHead(defs), 1), alVecRef(alHead(uses), 1)) }; return cand }(),
				flagOpen,
				frAcc,
				spAcc,
				callAcc,
				clobAcc,
				aeAcc,
				fclobAcc,
				cspAcc,
				func() any { if (ur == nil) { return softAcc }; return xaAirRaWalkSoftUses(uses, ipos, softAcc) }(),
				func() any {
					if (defs == nil) {
						return dlist
					} else if alTruthy(oneDef) {
						return alCons(alVecRef(alHead(defs), 1), dlist)
					} else {
						return xaAirRaLivOpndsVids(defs, dlist)
					}
				}(),
				func() any { if alTruthy(candNewP) { return alCons(alVecRef(alHead(defs), 1), candL) }; return candL }(),
				x64P,
				coldP,
				t2e,
			)
		} else {
			return xaAirRaIvWalkInstFull(
				minsts,
				i,
				n,
				blkStart,
				bid,
				idMap,
				astk,
				stP,
				spans,
				fixedEv,
				tiedEv,
				arenaM,
				cand,
				flagOpen,
				frAcc,
				spAcc,
				callAcc,
				clobAcc,
				aeAcc,
				fclobAcc,
				cspAcc,
				softAcc,
				dlist,
				candL,
				x64P,
				coldP,
				tied2Ev,
			)
		}
	}
}

// Slow path of xa-air-ra-iv-walk-insts for an instruction with flags, clobbers or an open arena: also tracks calls,
// safepoints, flag ranges, flag clobbers, arena regions and arena exits, then continues the walk at the next instruction.
// local
func xaAirRaIvWalkInstFull(minsts []any, i int64, n int64, blkStart int64, bid int64, idMap any, astk any, stP any, spans any, fixedEv any, tiedEv any, arenaM any, cand any, flagOpen any, frAcc any, spAcc any, callAcc any, clobAcc any, aeAcc any, fclobAcc any, cspAcc any, softAcc any, dlist any, candL any, x64P any, coldP any, tied2Ev any) any {
	mi := alVecRef(minsts, i)
	clobs := alVecRef(mi, 3)
	fl := alVecRef(mi, 4)
	ipos := alWrap((blkStart + alWrap((2 * alWrap((i + 1))))))
	uses := alVecRef(mi, 1)
	defs := alVecRef(mi, 2)
	tcallP := func() any { if ((fl & 3) == 0) { return nil }; return xaAirVTailcallOpP(alVecRef(mi, 0)) }()
	spP := ((!alTruthy(tcallP)) && (!((fl & 1) == 0)) && ((fl & 256) == 0))
	rcallP := ((!alTruthy(tcallP)) && (!((fl & 2) == 0)))
	callP := alAnd(rcallP, func() any { return ((fl & 256) == 0) })
	fdefP := (!((fl & 4) == 0))
	fuseP := (!((fl & 8) == 0))
	aenterP := (!((fl & 16) == 0))
	aexitP := (!((fl & 32) == 0))
	fclobAcc1 := func() any {
		if ((!(flagOpen == nil)) &&
			(!alTruthy(fuseP)) &&
			(alTruthy(fdefP) ||
				alTruthy(rcallP) ||
				(pairp(clobs) && alTruthy(xaAirRaInListP("flags", clobs))))) {
			return alCons(ipos, fclobAcc)
		} else {
			return fclobAcc
		}
	}()
	frAcc1 := func() any { if (alTruthy(fuseP) && (!(flagOpen == nil))) { return alCons(alCons(flagOpen, ipos), frAcc) }; return frAcc }()
	flagOpen1 := func() any {
		if alTruthy(fdefP) {
			return ipos
		} else if alTruthy(fuseP) {
			return nil
		} else {
			return flagOpen
		}
	}()
	closingRid := func() any { if (alTruthy(aexitP) && pairp(astk)) { return alHead(astk) }; return nil }()
	astkAfterExit := func() any { if (alTruthy(aexitP) && pairp(astk)) { return alTail(astk) }; return astk }()
	defRid := func() any { if pairp(astkAfterExit) { return alHead(astkAfterExit) }; return nil }()
	ur := func() any {
		if ((uses == nil) ||
			((!alTruthy(stP)) &&
				((alTruthy(coldP) && (!((fl & 2) == 0))) ||
					alTruthy(func() any { if (alTail(uses) == nil) { return (!(pairp(alVecRef(alHead(uses), 2)))) }; return xaAirRaOpndsPlainP(uses) }())))) {
			return nil
		} else {
			return xaAirRaIvExtendUses(uses, ipos, stP, spans, fixedEv)
		}
	}()
	sp1 := func() any { if (ur == nil) { return spans }; return alHead(ur) }()
	fm1 := func() any { if ((ur == nil) || alTruthy(coldP)) { return fixedEv }; return alTail(ur) }()
	dr := func() any {
		if ((defs == nil) ||
			((!alTruthy(stP)) &&
				(defRid == nil) &&
				alTruthy(func() any { if (alTail(defs) == nil) { return (!(pairp(alVecRef(alHead(defs), 2)))) }; return xaAirRaOpndsPlainP(defs) }()))) {
			return nil
		} else {
			return xaAirRaIvExtendDefs(defs, uses, ipos, defRid, stP, sp1, fm1, tiedEv, arenaM)
		}
	}()
	oneDef := (pairp(defs) && (alTail(defs) == nil))
	ohk := func() any { if (alTruthy(oneDef) && pairp(uses)) { return xaAirRaOpHintKind(alVecRef(mi, 0), x64P, (alTail(uses) == nil)) }; return 0 }()
	copyP := (ohk == 4)
	hk0 := func() any { if alTruthy(copyP) { return 0 }; return ohk }()
	hk := func() any {
		if (hk0 == 0) {
			return 0
		} else if (!(pairp(alVecRef(alHead(defs), 2)))) {
			return hk0
		} else if ((hk0 == 2) && pairp(alTail(uses))) {
			return 2
		} else {
			return 0
		}
	}()
	sp2 := func() any { if (dr == nil) { return sp1 }; return alVecRef(dr, 0) }()
	fm2 := func() any { if (dr == nil) { return fm1 }; return alVecRef(dr, 1) }()
	tm1 := func() any { if (dr == nil) { return tiedEv }; return alVecRef(dr, 2) }()
	tm2 := func() any { if (alTruthy(copyP) || (hk == 1) || (hk == 3)) { return xaAirRaIvCopyHint(uses, defs, tm1) }; return tm1 }()
	t2e := func() any {
		if ((hk >= 2) &&
			pairp(alTail(uses)) &&
			(!(alVecRef(alHead(uses), 1) == alVecRef(alHead(alTail(uses)), 1)))) {
			return alCons(alCons(alVecRef(alHead(defs), 1), alVecRef(alHead(alTail(uses)), 1)), tied2Ev)
		} else {
			return tied2Ev
		}
	}()
	candNewP := alAnd(copyP, func() any { return (!(alVecRef(alHead(defs), 1) == alVecRef(alHead(uses), 1))) })
	cand1 := func() any { if alTruthy(candNewP) { return alPut(cand, alVecRef(alHead(defs), 1), alVecRef(alHead(uses), 1)) }; return cand }()
	am2 := func() any { if (dr == nil) { return arenaM }; return alVecRef(dr, 3) }()
	astkNext := func() any {
		if alTruthy(aenterP) {
			rid0 := alGet(idMap, xaAirRaArenaIdKey(bid, i))
			rid := func() any { if (rid0 == nil) { return 1 }; return rid0 }()
			return alCons(rid, astkAfterExit)
		} else {
			return astkAfterExit
		}
	}()
	spAcc1 := func() any { if alTruthy(spP) { return alCons(ipos, spAcc) }; return spAcc }()
	callAcc1 := func() any { if alTruthy(callP) { return alCons(ipos, callAcc) }; return callAcc }()
	clobAcc1 := func() any { if (clobs == nil) { return clobAcc }; return alCons(alCons(ipos, clobs), clobAcc) }()
	aeAcc1 := func() any { if alTruthy(aexitP) { return alCons([]any{ipos, xaAirRaLivOpndsVids(defs, nil), closingRid}, aeAcc) }; return aeAcc }()
	cspAcc1 := func() any { if ((fl & 256) == 0) { return cspAcc }; return alCons(ipos, cspAcc) }()
	softAcc1 := func() any { if ((!((fl & 2) == 0)) || (ur == nil)) { return softAcc }; return xaAirRaWalkSoftUses(uses, ipos, softAcc) }()
	dlist1 := func() any {
		if (defs == nil) {
			return dlist
		} else if alTruthy(oneDef) {
			return alCons(alVecRef(alHead(defs), 1), dlist)
		} else {
			return xaAirRaLivOpndsVids(defs, dlist)
		}
	}()
	return xaAirRaIvWalkInsts(
		minsts,
		alWrap((i + 1)),
		n,
		blkStart,
		bid,
		idMap,
		astkNext,
		stP,
		sp2,
		fm2,
		tm2,
		am2,
		cand1,
		flagOpen1,
		frAcc1,
		spAcc1,
		callAcc1,
		clobAcc1,
		aeAcc1,
		fclobAcc1,
		cspAcc1,
		softAcc1,
		dlist1,
		func() any { if alTruthy(candNewP) { return alCons(alVecRef(alHead(defs), 1), candL) }; return candL }(),
		x64P,
		coldP,
		t2e,
	)
}

// Fused single-dispatch hint classification for a single-def instruction: 4 for pure re-typing copies (when 1 use),
// 1 for `l.fix.word` (a move or an in-place tag mask on both targets) and x86-64 unary in-place ops, the AArch64
// preferences of xa-air-ra-a64-hint-kind, 2 for x86-64 commutative ALU ops, 3 for x86-64 l.mul, else 0.
func xaAirRaOpHintKind(op any, x64P any, oneUseP any) any {
	n := alLen(op)
	if ((n < 4) || (!(alAt(op, 0) == 108)) || (!(alAt(op, 1) == 46))) {
		return 0
	} else {
		c := alAt(op, 2)
		if (alTruthy(oneUseP) &&
			(n >= 10) &&
			(((c == 118) && (alEqual(op, "l.val.bits") || alEqual(op, "l.val.from.i64"))) ||
				((c == 102) && alEqual(op, "l.fix.word.t0")) ||
				((c == 105) && alEqual(op, "l.i64.to.ptr")) ||
				((c == 112) && alEqual(op, "l.ptr.to.i64")))) {
			return 4
		} else if (alTruthy(oneUseP) && (c == 102) && alEqual(op, "l.fix.word")) {
			return 1
		} else if (!alTruthy(x64P)) {
			return xaAirRaA64HintKind(op, c)
		} else if (c == 97) {
			if (alEqual(op, "l.add") || alEqual(op, "l.and")) {
				return 2
			} else {
				return 0
			}
		} else if (c == 111) {
			if alEqual(op, "l.or") {
				return 2
			} else {
				return 0
			}
		} else if (c == 120) {
			if alEqual(op, "l.xor") {
				return 2
			} else {
				return 0
			}
		} else if (c == 109) {
			if alEqual(op, "l.mul") {
				return 3
			} else {
				return 0
			}
		} else if (c == 110) {
			if (alEqual(op, "l.not") || alEqual(op, "l.neg")) {
				return 1
			} else {
				return 0
			}
		} else if (c == 98) {
			if alEqual(op, "l.bswap") {
				return 1
			} else {
				return 0
			}
		} else {
			return 0
		}
	}
}

// Returns true for AIR-L ops that only re-type a register (the backend lowers them to a move or nothing).
func xaAirRaCopyOpP(op any) any {
	return ((alLen(op) >= 10) &&
		(alAt(op, 0) == 108) &&
		(alEqual(op, "l.i64.to.ptr") ||
			alEqual(op, "l.ptr.to.i64") ||
			alEqual(op, "l.val.bits") ||
			alEqual(op, "l.val.from.i64") ||
			alEqual(op, "l.fix.word.t0")))
}

// Records a coalescing preference for a re-typing op with one def and one use: the def prefers the source's
// register, which linear scan can reuse when the source's interval ends at this instruction (no move). Prepends a
// `(dv uv)` event, which applies only while the def has no tied hint yet (see xa-air-ra-ev-tied).
func xaAirRaIvCopyHint(uses any, defs any, tiedEv any) any {
	dv := alVecRef(alHead(defs), 1)
	uv := alVecRef(alHead(uses), 1)
	if (numberp(dv) && numberp(uv) && (uv >= 0)) {
		return alCons(alCons(dv, []any{uv}), tiedEv)
	} else {
		return tiedEv
	}
}

// Walks blocks in RPO order to assign linear positions and accumulate span starts (when `st-p`), instruction
// metadata, the candidate pure copies `cand` (`d -> u`, see xa-air-ra-cc-roots; `cand-l` lists their defs), cold
// safepoints, soft fixed-operand uses, the defined vregs (parameters included) for copy-class def counting and, for
// x86-64 (`x64-p`), two-address hints (secondary ties in `tied2-ev`).
func xaAirRaIvWalkBlks(ord any, blks any, liveIn any, liveOut any, idMap any, arenaIn any, curPos any, stP any, spans any, fixedEv any, tiedEv any, arenaM any, cand any, frAcc any, spAcc any, callAcc any, clobAcc any, aeAcc any, fclobAcc any, blkSpans any, cspAcc any, softAcc any, dlist any, candL any, x64P any, tied2Ev any) any {
	if (ord == nil) {
		return []any{
			spans,
			fixedEv,
			tiedEv,
			arenaM,
			reverse(frAcc),
			reverse(spAcc),
			reverse(callAcc),
			reverse(clobAcc),
			reverse(aeAcc),
			reverse(fclobAcc),
			blkSpans,
			cand,
			reverse(cspAcc),
			softAcc,
			dlist,
			candL,
			curPos,
			tied2Ev,
		}
	} else {
		bid := alHead(ord)
		blk := alVecRef(blks, bid)
		blkStart := curPos
		params := alVecRef(blk, 3)
		minsts := alVecRef(blk, 4)
		astk := func() any { if (alLen(arenaIn) == 0) { return nil }; return alGet(arenaIn, bid) }()
		inRid := func() any { if pairp(astk) { return alHead(astk) }; return nil }()
		sp1 := func() any {
			if alTruthy(stP) {
				return xaAirRaIvNoteStartVids(
					params,
					blkStart,
					xaAirRaIvNoteStartVids(alVecRef(liveIn, bid), blkStart, spans),
				)
			} else {
				return spans
			}
		}()
		am0 := xaAirRaIvMarkVidsArena(params, inRid, arenaM)
		wres := xaAirRaIvWalkInsts(
			minsts,
			0,
			alLen(minsts),
			blkStart,
			bid,
			idMap,
			astk,
			stP,
			sp1,
			fixedEv,
			tiedEv,
			am0,
			cand,
			nil,
			frAcc,
			spAcc,
			callAcc,
			clobAcc,
			aeAcc,
			fclobAcc,
			cspAcc,
			softAcc,
			xaRevPrepend(params, dlist),
			candL,
			x64P,
			alVecRef(blk, 2),
			tied2Ev,
		)
		blkEnd := alVecRef(wres, 0)
		sp2 := func() any { if alTruthy(stP) { return xaAirRaIvNoteStartVids(alVecRef(liveOut, bid), blkEnd, alVecRef(wres, 1)) }; return alVecRef(wres, 1) }()
		bs1 := alPut(blkSpans, bid, alCons(blkStart, blkEnd))
		return xaAirRaIvWalkBlks(
			alTail(ord),
			blks,
			liveIn,
			liveOut,
			idMap,
			arenaIn,
			blkEnd,
			stP,
			sp2,
			alVecRef(wres, 2),
			alVecRef(wres, 3),
			alVecRef(wres, 4),
			alVecRef(wres, 11),
			alVecRef(wres, 5),
			alVecRef(wres, 6),
			alVecRef(wres, 7),
			alVecRef(wres, 8),
			alVecRef(wres, 9),
			alVecRef(wres, 10),
			bs1,
			alVecRef(wres, 12),
			alVecRef(wres, 13),
			alVecRef(wres, 14),
			alVecRef(wres, 15),
			x64P,
			alVecRef(wres, 16),
		)
	}
}

// Records a vreg's final `(start . end)` span at its first sighting in the reverse walk (= its last forward position).
func xaAirRaIvNoteEnd(vid any, pos any, starts any, spans any) any {
	if alHas(spans, vid) {
		return spans
	} else {
		return alPut(spans, vid, alCons(alGet(starts, vid), pos))
	}
}

// Reverse-walk span ends for every vreg ID in a list at `pos`.
func xaAirRaIvNoteEndVids(vids any, pos any, starts any, spans any) any {
	if (vids == nil) {
		return spans
	} else {
		return xaAirRaIvNoteEndVids(
			alTail(vids),
			pos,
			starts,
			xaAirRaIvNoteEnd(alHead(vids), pos, starts, spans),
		)
	}
}

// Reverse-walk span ends for MIR operands sitting at `pos` (instruction uses).
func xaAirRaIvNoteEndUses(uses any, pos any, starts any, spans any) any {
	if (uses == nil) {
		return spans
	} else {
		return xaAirRaIvNoteEndUses(
			alTail(uses),
			pos,
			starts,
			xaAirRaIvNoteEnd(alVecRef(alHead(uses), 1), pos, starts, spans),
		)
	}
}

// Reverse-walk end update for a normal def at `ipos+1`: the only event that can sit above an already-recorded end,
// namely an early-clobber def (`ipos`) of the same vreg listed earlier in the same instruction; keeps the maximum.
func xaAirRaIvNoteEndMax(vid any, pos any, starts any, spans any) any {
	cur := alGet(spans, vid)
	if (cur == nil) {
		return alPut(spans, vid, alCons(alGet(starts, vid), pos))
	} else if (alTail(cur) < pos) {
		return alPut(spans, vid, alCons(alHead(cur), pos))
	} else {
		return spans
	}
}

// Reverse-walk span ends for def operands (`ipos` for early-clobber, `ipos+1` otherwise).
func xaAirRaIvNoteEndDefs(defs any, ipos any, starts any, spans any) any {
	if (defs == nil) {
		return spans
	} else {
		d := alHead(defs)
		return xaAirRaIvNoteEndDefs(
			alTail(defs),
			ipos,
			starts,
			func() any { if alEq(alVecRef(d, 2), alSym("early")) { return xaAirRaIvNoteEnd(alVecRef(d, 1), ipos, starts, spans) }; return xaAirRaIvNoteEndMax(alVecRef(d, 1), alWrap((ipos + 1)), starts, spans) }(),
		)
	}
}

// Visits one block's instructions last-to-first (defs before uses) recording span ends.
func xaAirRaIvRevInsts(minsts any, i any, blkStart any, starts any, spans any) any {
	if (i < 0) {
		return spans
	} else {
		ipos := alWrap((blkStart + alWrap((2 * alWrap((i + 1))))))
		mi := alVecRef(minsts, i)
		s1 := xaAirRaIvNoteEndDefs(alVecRef(mi, 2), ipos, starts, spans)
		return xaAirRaIvRevInsts(
			minsts,
			alWrap((i - 1)),
			blkStart,
			starts,
			xaAirRaIvNoteEndUses(alVecRef(mi, 1), ipos, starts, s1),
		)
	}
}

// Reverse of the forward interval walk over `rord` (reversed block order): live-out, instructions, params
// (`blk-start+1`), live-in; yields each vreg's `(min . max)` position span with one map insert per vreg.
func xaAirRaIvRevBlks(rord any, blks any, liveIn any, liveOut any, blkSpans any, starts any, spans any) any {
	if (rord == nil) {
		return spans
	} else {
		bid := alHead(rord)
		blk := alVecRef(blks, bid)
		bs := alGet(blkSpans, bid)
		blkStart := alHead(bs)
		minsts := alVecRef(blk, 4)
		s1 := xaAirRaIvNoteEndVids(alVecRef(liveOut, bid), alTail(bs), starts, spans)
		s2 := xaAirRaIvRevInsts(minsts, alWrap((alLen(minsts) - 1)), blkStart, starts, s1)
		s3 := xaAirRaIvNoteEndVids(alVecRef(blk, 3), alWrap((blkStart + 1)), starts, s2)
		return xaAirRaIvRevBlks(
			alTail(rord),
			blks,
			liveIn,
			liveOut,
			blkSpans,
			starts,
			xaAirRaIvNoteEndVids(alVecRef(liveIn, bid), blkStart, starts, s3),
		)
	}
}

// Sorted, deduplicated positions of every instruction that is a call, a safepoint or declares register clobbers.
func xaAirRaXpPositions(spList any, callList any, clobList any) any {
	return xaAirRaIsetUnion(
		xaAirRaIsetUnion(xaAirRaEnsureIset(spList), xaAirRaEnsureIset(callList)),
		xaAirRaEnsureIset(xaAirWproofTermIdxs(clobList, nil)),
	)
}

// Merges position kinds: bit 0 is a safepoint, bit 1 a call, bit 2 a cold safepoint, and bit 3 any crossing.
// The last bit preserves explicit-clobber-only positions in the compact interval record.
func xaAirRaXpKinds(ips any, sps any, calls any, csps any, acc any) any {
	if (ips == nil) {
		return reverse(acc)
	} else {
		p := alHead(ips)
		s1 := xaMachoAdvInts(sps, p)
		c1 := xaMachoAdvInts(calls, p)
		k1 := xaMachoAdvInts(csps, p)
		return xaAirRaXpKinds(
			alTail(ips),
			s1,
			c1,
			k1,
			alCons(((func() any { if (pairp(s1) && (alHead(s1) == p)) { return 9 }; return 8 }() | func() any { if (pairp(c1) && (alHead(c1) == p)) { return 2 }; return 0 }()) | func() any { if (pairp(k1) && (alHead(k1) == p)) { return 4 }; return 0 }()), acc),
		)
	}
}

// Collects the positions ipv[k..] below `hi`, OR-ing their kind bits; returns `(bits . positions-reversed)`.
func xaAirRaXpRangeScan(hi any, ipv any, kv any, k any, n any, bits any, acc any) any {
	if ((k >= n) || (alVecRef(ipv, k) >= hi)) {
		return alCons(bits, acc)
	} else {
		return xaAirRaXpRangeScan(
			hi,
			ipv,
			kv,
			alWrap((k + 1)),
			n,
			(bits | alVecRef(kv, k)),
			alCons(alVecRef(ipv, k), acc),
		)
	}
}

// Crossing scan of one vreg over its ascending live ranges `rs`: the interesting positions strictly inside a range.
// Returns `(kind-bits . positions)`, positions ascending.
func xaAirRaXpRanges(rs any, ipv any, kv any, n any, bits any, acc any) any {
	if (rs == nil) {
		return alCons(bits, reverse(acc))
	} else {
		r := xaAirRaXpRangeScan(
			alTail(alHead(rs)),
			ipv,
			kv,
			xaAirRaVecFirstGt(ipv, alHead(alHead(rs)), 0, n),
			n,
			bits,
			acc,
		)
		return xaAirRaXpRanges(alTail(rs), ipv, kv, n, alHead(r), alTail(r))
	}
}

// Builds the crossing context `(vec ipv kv)` (interesting positions and their kind bits) from the interval walk
// results, or nil when the function has no call, safepoint or clobbering instruction. Cold-safepoint positions
// (`csp-list`) get kind bit 4.
func xaAirRaXpContext(spList any, callList any, clobList any, cspList any) any {
	sps := xaAirRaEnsureIset(spList)
	calls := xaAirRaEnsureIset(callList)
	csps := xaAirRaEnsureIset(cspList)
	ips := xaAirRaIsetUnion(xaAirRaXpPositions(sps, calls, clobList), csps)
	if (ips == nil) {
		return nil
	} else {
		return []any{xaAirListToVec(ips), xaAirListToVec(xaAirRaXpKinds(ips, sps, calls, csps, nil))}
	}
}

// Linear positions of the cold-safepoint instructions (MIR flag 256: GC and caller-saved clobbers only on an
// out-of-line slow path whose live caller-saved registers the backend saves per the RA save plan), ascending.
func xaAirRaCspPositions(ord any, blks any, blkSpans any, acc any) any {
	if (ord == nil) {
		return reverse(acc)
	} else {
		bid := alHead(ord)
		bs := alGet(blkSpans, bid)
		minsts := alVecRef(alVecRef(blks, bid), 4)
		return xaAirRaCspPositions(
			alTail(ord),
			blks,
			blkSpans,
			func() any { if (bs == nil) { return acc }; return xaAirRaCspInsts(minsts, 0, alLen(minsts), alHead(bs), acc) }(),
		)
	}
}

// Prepends the positions of one block's cold-safepoint instructions (reversed accumulation).
func xaAirRaCspInsts(minsts any, i any, n any, blkStart any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaAirRaCspInsts(
			minsts,
			alWrap((i + 1)),
			n,
			blkStart,
			func() any { if ((alVecRef(alVecRef(minsts, i), 4) & 256) == 0) { return acc }; return alCons(alWrap((blkStart + alWrap((2 * alWrap((i + 1)))))), acc) }(),
		)
	}
}

// Whether `val` spills may take GC slots: only when the frame is counted anyway, exactly the frame finalizer's test
// minus its own GC-slot term. Cold safepoints are left out: a GC-capable one already sets the MIR has-safepoint flag,
// and a nogc one keeps the frame uncounted, so a GC-slot spill there would force a counted frame on an `r12`/`r13`
// unlocked no-heap-regs function.
func xaAirRaAllowGcSpillP(mfn any, catchP any, sps any) any {
	return alOr(
		(!(alVecRef(mfn, 4) == nil)),
		func() any {
			return alOr(
				alAnd(catchP, func() any { return (!(alVecRef(mfn, 5) == nil)) }),
				func() any {
					return (!(sps == nil))
				},
			)
		},
	)
}

// Prepends the partner events of one edge-copy list (`(dst . src)` to `ein`, `(src . dst)` to `eout`; self-copies
// skipped).
func xaAirRaEcPartnerPairs(pairs any, ein any, eout any) any {
	if (pairs == nil) {
		return alCons(ein, eout)
	} else {
		d := alHead(alHead(pairs))
		sv := alTail(alHead(pairs))
		if (d == sv) {
			return xaAirRaEcPartnerPairs(alTail(pairs), ein, eout)
		} else {
			return xaAirRaEcPartnerPairs(alTail(pairs), alCons(alCons(d, sv), ein), alCons(alCons(sv, d), eout))
		}
	}
}

// Prepends the partner events of every pair of one block's outgoing edge-copy lists.
func xaAirRaEcPartnerEcs(ecs any, ein any, eout any) any {
	if (ecs == nil) {
		return alCons(ein, eout)
	} else {
		r := xaAirRaEcPartnerPairs(nth(1, alHead(ecs)), ein, eout)
		return xaAirRaEcPartnerEcs(alTail(ecs), alHead(r), alTail(r))
	}
}

// Edge-copy partner events over the block order, each list sorted by vid (program order kept per vid): `(ein . eout)`
// with `(param . vreg copied into it)` and `(vreg . param it is copied into)` events (copy-coalescing hints for linear
// scan, folded per vreg by xa-air-ra-ev-uniq).
func xaAirRaEcPartnerMaps(ord any, blks any, ein any, eout any) any {
	if (ord == nil) {
		return alCons(xaAirRaSortCar(reverse(ein)), xaAirRaSortCar(reverse(eout)))
	} else {
		r := xaAirRaEcPartnerEcs(alVecRef(alVecRef(blks, alHead(ord)), 6), ein, eout)
		return xaAirRaEcPartnerMaps(alTail(ord), blks, alHead(r), alTail(r))
	}
}

// Prepends range [lo, hi] to the ascending ranges `rest` (all after it), merging when the first one starts at hi+1.
func xaAirRaRngAdd(lo any, hi any, rest any) any {
	if (pairp(rest) && (alWrap((hi + 1)) >= alHead(alHead(rest)))) {
		return alCons(alCons(lo, xaAirRaMax2(hi, alTail(alHead(rest)))), alTail(rest))
	} else {
		return alCons(alCons(lo, hi), rest)
	}
}

// Opens a run of `vid` ending at `hi` (its last position in the current block).
func xaAirRaRngOpen(vid any, hi any, rng any) any {
	ent := alGet(rng, vid)
	if (ent == nil) {
		return alPut(rng, vid, []any{true, hi, nil, hi})
	} else if alTruthy(alVecRef(ent, 0)) {
		return rng
	} else {
		return alPut(rng, vid, []any{true, hi, alVecRef(ent, 2), alVecRef(ent, 3)})
	}
}

// Closes `vid`'s open run at `lo`; with no open run, adds [lo, hi0] (a dead def or parameter) unless already covered.
func xaAirRaRngClose(vid any, lo any, hi0 any, rng any) any {
	ent := alGet(rng, vid)
	if (ent == nil) {
		return alPut(rng, vid, []any{nil, 0, []any{alCons(lo, hi0)}, hi0})
	} else if alTruthy(alVecRef(ent, 0)) {
		return alPut(rng, vid, []any{nil, 0, xaAirRaRngAdd(lo, alVecRef(ent, 1), alVecRef(ent, 2)), alVecRef(ent, 3)})
	} else if (pairp(alVecRef(ent, 2)) &&
		(alHead(alHead(alVecRef(ent, 2))) <= lo) &&
		(hi0 <= alTail(alHead(alVecRef(ent, 2))))) {
		return rng
	} else {
		return alPut(rng, vid, []any{nil, 0, xaAirRaRngAdd(lo, hi0, alVecRef(ent, 2)), alVecRef(ent, 3)})
	}
}

// Removes key `k` from a small association list `al` (preserving order of remaining entries).
func xaAirRaAlistDelInt(k any, al any, acc any) any {
	if (al == nil) {
		return reverse(acc)
	} else if (alHead(alHead(al)) == k) {
		return xaRevPrepend(acc, alTail(al))
	} else {
		return xaAirRaAlistDelInt(k, alTail(al), alCons(alHead(al), acc))
	}
}

// Looks up `vid` in hybrid block-local map `lm` (nil, small assoc list, or map).
func xaAirRaLmGet(lm any, vid any) any {
	if (lm == nil) {
		return nil
	} else if pairp(lm) {
		return xaAirRaAlistGetInt(vid, lm)
	} else {
		return alGet(lm, vid)
	}
}

// Inserts absent `vid -> pos` into hybrid block-local map `lm` (promoting to map past 16 entries).
func xaAirRaLmPut(lm any, nlm any, vid any, pos any) any {
	if ((lm == nil) || pairp(lm)) {
		if (nlm < 16) {
			return alCons(alCons(vid, pos), lm)
		} else {
			return alPut(xaBeLeafUtAlMap(lm, map[any]any{}), vid, pos)
		}
	} else {
		return alPut(lm, vid, pos)
	}
}

// Deletes `vid` from hybrid block-local map `lm`.
func xaAirRaLmDel(lm any, vid any) any {
	if (lm == nil) {
		return nil
	} else if pairp(lm) {
		return xaAirRaAlistDelInt(vid, lm, nil)
	} else {
		return alDel(lm, vid)
	}
}

// Returns all keys currently held in hybrid block-local map `lm`.
func xaAirRaLmKeys(lm any) any {
	if (lm == nil) {
		return nil
	} else if pairp(lm) {
		return xaFfiCstrSavedRegs(lm, nil)
	} else {
		return mapKeys(lm)
	}
}

// Backward walk over one block, closing defs before opening uses at each instruction. Keep both
// operand cursors to load each MIR instruction once. `i` counts instructions not yet loaded.
// local
func xaAirRaRnglInsts(minsts []any, i int64, defs any, uses any, ipos int64, rng any, lm any, nlm any, lout any) any {
	if pairp(defs) {
		d := alHead(defs)
		vid := alVecRef(d, 1)
		p := func() any { if alEq(alVecRef(d, 2), alSym("early")) { return ipos }; return alWrap((ipos + 1)) }()
		h := func() any { if (nlm == 0) { return nil }; return xaAirRaLmGet(lm, vid) }()
		if (h == nil) {
			return xaAirRaRnglInsts(
				minsts,
				i,
				alTail(defs),
				uses,
				ipos,
				xaAirRaRngClose(vid, p, p, rng),
				lm,
				nlm,
				lout,
			)
		} else {
			return xaAirRaRnglInsts(
				minsts,
				i,
				alTail(defs),
				uses,
				ipos,
				rng,
				xaAirRaLmDel(lm, vid),
				alWrap((nlm - 1)),
				alCons(alCons(vid, alCons(p, h)), lout),
			)
		}
	} else if pairp(uses) {
		vid := alVecRef(alHead(uses), 1)
		if ((nlm > 0) && (!(xaAirRaLmGet(lm, vid) == nil))) {
			return xaAirRaRnglInsts(minsts, i, nil, alTail(uses), ipos, rng, lm, nlm, lout)
		} else {
			ent := alGet(rng, vid)
			if ((!(ent == nil)) && alTruthy(alVecRef(ent, 0))) {
				return xaAirRaRnglInsts(minsts, i, nil, alTail(uses), ipos, rng, lm, nlm, lout)
			} else {
				return xaAirRaRnglInsts(
					minsts,
					i,
					nil,
					alTail(uses),
					ipos,
					rng,
					xaAirRaLmPut(lm, nlm, vid, ipos),
					alWrap((nlm + 1)),
					lout,
				)
			}
		}
	} else if (i <= 0) {
		return []any{rng, lm, nlm, lout}
	} else {
		j := alWrap((i - 1))
		mi := alVecRef(minsts, j)
		return xaAirRaRnglInsts(
			minsts,
			j,
			alVecRef(mi, 2),
			alVecRef(mi, 1),
			alWrap((ipos - 2)),
			rng,
			lm,
			nlm,
			lout,
		)
	}
}

// Closes the runs of the block parameters `ps` at block start `bs` (a never-sighted one covers [bs, bs+1]); returns
// `(vec rng lm nlm lout)`.
func xaAirRaRnglParams(ps any, bs any, rng any, lm any, nlm any, lout any) any {
	if (ps == nil) {
		return []any{rng, lm, nlm, lout}
	} else {
		v := alHead(ps)
		h := func() any { if (nlm == 0) { return nil }; return xaAirRaLmGet(lm, v) }()
		if (h == nil) {
			return xaAirRaRnglParams(alTail(ps), bs, xaAirRaRngClose(v, bs, alWrap((bs + 1)), rng), lm, nlm, lout)
		} else {
			return xaAirRaRnglParams(
				alTail(ps),
				bs,
				rng,
				xaAirRaLmDel(lm, v),
				alWrap((nlm - 1)),
				alCons(alCons(v, alCons(bs, h)), lout),
			)
		}
	}
}

// Moves the local run of `vid` opened at `h` into `rng` (it continues into the previous block).
func xaAirRaRnglTransfer(vid any, h any, rng any) any {
	ent := alGet(rng, vid)
	if (ent == nil) {
		return alPut(rng, vid, []any{true, h, nil, h})
	} else {
		return alPut(rng, vid, []any{true, h, alVecRef(ent, 2), xaAirRaMax2(h, alVecRef(ent, 3))})
	}
}

// Closes at `bs` the runs of the live-in vregs `a` that are not live out of the previous block (local runs emit a
// segment; parameters are already closed); returns `(vec rng lout nloc)`, `nloc` counting the local runs closed.
func xaAirRaRnglCloseIns(a any, bs any, params any, rng any, lm any, lout any, nloc any) any {
	if (a == nil) {
		return []any{rng, lout, nloc}
	} else {
		v := alHead(a)
		h := func() any { if (lm == nil) { return nil }; return xaAirRaLmGet(lm, v) }()
		if (!(h == nil)) {
			return xaAirRaRnglCloseIns(
				alTail(a),
				bs,
				params,
				rng,
				lm,
				alCons(alCons(v, alCons(bs, h)), lout),
				alWrap((nloc + 1)),
			)
		} else if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params))) {
			return xaAirRaRnglCloseIns(alTail(a), bs, params, rng, lm, lout, nloc)
		} else {
			return xaAirRaRnglCloseIns(alTail(a), bs, params, xaAirRaRngClose(v, bs, bs, rng), lm, lout, nloc)
		}
	}
}

// Opens runs for every vreg of `vids` at `hi`.
func xaAirRaRngOpenVids(vids any, hi any, rng any) any {
	if (vids == nil) {
		return rng
	} else {
		return xaAirRaRngOpenVids(alTail(vids), hi, xaAirRaRngOpen(alHead(vids), hi, rng))
	}
}

// Fast-path block boundary when `lm` is empty and the block has no parameters (zero `lm` or `params` checks).
func xaAirRaRnglBoundaryFast(a any, b any, bs any, hi any, rng any) any {
	if (a == nil) {
		return xaAirRaRngOpenVids(b, hi, rng)
	} else if (b == nil) {
		return xaAirRaRnglCloseInsFast(a, bs, rng)
	} else if (alHead(a) == alHead(b)) {
		return xaAirRaRnglBoundaryFast(alTail(a), alTail(b), bs, hi, rng)
	} else if (alHead(a) < alHead(b)) {
		return xaAirRaRnglBoundaryFast(alTail(a), b, bs, hi, xaAirRaRngClose(alHead(a), bs, bs, rng))
	} else {
		return xaAirRaRnglBoundaryFast(a, alTail(b), bs, hi, xaAirRaRngOpen(alHead(b), hi, rng))
	}
}

// Fast-path close of live-in vregs `a` at `bs` when `lm` and `params` are both empty.
func xaAirRaRnglCloseInsFast(a any, bs any, rng any) any {
	if (a == nil) {
		return rng
	} else {
		return xaAirRaRnglCloseInsFast(alTail(a), bs, xaAirRaRngClose(alHead(a), bs, bs, rng))
	}
}

// Block boundary at `bs`: merges the sorted live-in set `a` of the block starting there (local runs `lm`) with the
// sorted live-out set `b` of the block before it (ending at `hi` + 1). A run in both stays open (a local one moves into
// `rng`), one only live-in closes at `bs`, a vreg only live-out opens a run at `hi`. Returns `(vec rng lout nloc)`.
func xaAirRaRnglBoundary(a any, b any, bs any, hi any, params any, rng any, lm any, lout any, nloc any) any {
	if (a == nil) {
		return []any{xaAirRaRngOpenVids(b, hi, rng), lout, nloc}
	} else if (b == nil) {
		return xaAirRaRnglCloseIns(a, bs, params, rng, lm, lout, nloc)
	} else if (alHead(a) == alHead(b)) {
		v := alHead(a)
		h := func() any { if (lm == nil) { return nil }; return xaAirRaLmGet(lm, v) }()
		if (!(h == nil)) {
			return xaAirRaRnglBoundary(
				alTail(a),
				alTail(b),
				bs,
				hi,
				params,
				xaAirRaRnglTransfer(v, h, rng),
				lm,
				lout,
				alWrap((nloc + 1)),
			)
		} else if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params))) {
			return xaAirRaRnglBoundary(
				alTail(a),
				alTail(b),
				bs,
				hi,
				params,
				xaAirRaRngOpen(v, hi, rng),
				lm,
				lout,
				nloc,
			)
		} else {
			return xaAirRaRnglBoundary(alTail(a), alTail(b), bs, hi, params, rng, lm, lout, nloc)
		}
	} else if (alHead(a) < alHead(b)) {
		v := alHead(a)
		h := func() any { if (lm == nil) { return nil }; return xaAirRaLmGet(lm, v) }()
		if (!(h == nil)) {
			return xaAirRaRnglBoundary(
				alTail(a),
				b,
				bs,
				hi,
				params,
				rng,
				lm,
				alCons(alCons(v, alCons(bs, h)), lout),
				alWrap((nloc + 1)),
			)
		} else if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params))) {
			return xaAirRaRnglBoundary(alTail(a), b, bs, hi, params, rng, lm, lout, nloc)
		} else {
			return xaAirRaRnglBoundary(
				alTail(a),
				b,
				bs,
				hi,
				params,
				xaAirRaRngClose(v, bs, bs, rng),
				lm,
				lout,
				nloc,
			)
		}
	} else {
		return xaAirRaRnglBoundary(
			a,
			alTail(b),
			bs,
			hi,
			params,
			xaAirRaRngOpen(alHead(b), hi, rng),
			lm,
			lout,
			nloc,
		)
	}
}

// Local runs of `ks` (keys of `lm`) not in the sorted live-in set `ins` (only with inconsistent liveness): they stay
// open into the previous block (moved into `rng`), or close at position 0 after the entry block (`entry-p`, segments).
func xaAirRaRnglLeftovers(ks any, ins any, lm any, entryP any, rng any, lout any) any {
	if (ks == nil) {
		return alCons(rng, lout)
	} else if alTruthy(xaAirLDualHasIxP(alHead(ks), ins)) {
		return xaAirRaRnglLeftovers(alTail(ks), ins, lm, entryP, rng, lout)
	} else if alTruthy(entryP) {
		return xaAirRaRnglLeftovers(
			alTail(ks),
			ins,
			lm,
			entryP,
			rng,
			alCons(alCons(alHead(ks), alCons(0, xaAirRaLmGet(lm, alHead(ks)))), lout),
		)
	} else {
		return xaAirRaRnglLeftovers(
			alTail(ks),
			ins,
			lm,
			entryP,
			xaAirRaRnglTransfer(alHead(ks), xaAirRaLmGet(lm, alHead(ks)), rng),
			lout,
		)
	}
}

// Walks `rord`, the reversed linear block order (instructions, parameters, then the boundary with the block before),
// threading the range map `rng` and the local segments `lout`; returns `(rng . lout)`.
func xaAirRaRngBlks(rord any, blks any, liveIn any, liveOut any, blkSpans any, rng any, lout any) any {
	if (rord == nil) {
		return alCons(rng, lout)
	} else {
		bid := alHead(rord)
		bs := alHead(alGet(blkSpans, bid))
		blk := alVecRef(blks, bid)
		minsts := alVecRef(blk, 4)
		n := alLen(minsts)
		params := alVecRef(blk, 3)
		r1 := func() any {
			if (n == 0) {
				return []any{rng, nil, 0, lout}
			} else {
				return xaAirRaRnglInsts(
					minsts,
					n,
					nil,
					nil,
					alWrap((bs + alWrap((2 * alWrap((n + 1)))))),
					rng,
					nil,
					0,
					lout,
				)
			}
		}()
		r2 := func() any {
			if (params == nil) {
				return r1
			} else {
				return xaAirRaRnglParams(
					params,
					bs,
					alVecRef(r1, 0),
					alVecRef(r1, 1),
					alVecRef(r1, 2),
					alVecRef(r1, 3),
				)
			}
		}()
		rng2 := alVecRef(r2, 0)
		lm := alVecRef(r2, 1)
		nlm := alVecRef(r2, 2)
		lout2 := alVecRef(r2, 3)
		ins := alVecRef(liveIn, bid)
		nxt := alTail(rord)
		if ((nlm == 0) && (params == nil)) {
			rng3 := func() any { if (nxt == nil) { return xaAirRaRnglCloseInsFast(ins, bs, rng2) }; return xaAirRaRnglBoundaryFast(ins, alVecRef(liveOut, alHead(nxt)), bs, alWrap((bs - 1)), rng2) }()
			return xaAirRaRngBlks(nxt, blks, liveIn, liveOut, blkSpans, rng3, lout2)
		} else {
			r3 := func() any {
				if (nxt == nil) {
					return xaAirRaRnglCloseIns(ins, bs, params, rng2, lm, lout2, 0)
				} else {
					return xaAirRaRnglBoundary(
						ins,
						alVecRef(liveOut, alHead(nxt)),
						bs,
						alWrap((bs - 1)),
						params,
						rng2,
						lm,
						lout2,
						0,
					)
				}
			}()
			r4 := func() any { if (alVecRef(r3, 2) < nlm) { return xaAirRaRnglLeftovers(xaAirRaLmKeys(lm), ins, lm, (nxt == nil), alVecRef(r3, 0), alVecRef(r3, 1)) }; return alCons(alVecRef(r3, 0), alVecRef(r3, 1)) }()
			return xaAirRaRngBlks(nxt, blks, liveIn, liveOut, blkSpans, alHead(r4), alTail(r4))
		}
	}
}

// Live ranges of a multi-block function (see the section comment): `(rng . segs)`, the range map of the runs crossing
// a block boundary and the block-local segments `(vid lo . hi)` sorted by vid (ascending positions per vid).
func xaAirRaRngBuild(rord any, blks any, liveIn any, liveOut any, blkSpans any) any {
	b0 := alHead(rord)
	r := xaAirRaRngBlks(
		rord,
		blks,
		liveIn,
		liveOut,
		blkSpans,
		xaAirRaRngOpenVids(
			alVecRef(liveOut, b0),
			alWrap((alTail(alGet(blkSpans, b0)) - 1)),
			map[any]any{},
		),
		nil,
	)
	return alCons(alHead(r), xaAirRaSortCar(alTail(r)))
}

// Opens runs in `rh` for every vreg of `vids` at `hi`, initializing `emax` (`rh[nv+v]`) if not yet higher.
// local
// !unique: rh: !i64-vec, -> !i64-vec
func xaAirRaRngdOpenVids(vids any, hi int64, nv int64, rh []int64) []int64 {
	if (vids == nil) {
		return rh
	} else {
		v := alHead(vids)
		if (alVecRef(rh, v) >= 0) {
			return xaAirRaRngdOpenVids(alTail(vids), hi, nv, rh)
		} else {
			var rh1 []int64 = i64VecSet(rh, v, hi) // !unique
			ek := alWrap((nv + v))
			return xaAirRaRngdOpenVids(
				alTail(vids),
				hi,
				nv,
				func() any { if (alVecRef(rh1, ek) < hi) { return i64VecSet(rh1, ek, hi) }; return rh1 }(),
			)
		}
	}
}

// Closes live-in vregs `a` at `bs` (entry boundary, skipping `params` already closed by `xa-air-ra-rngd-params`).
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdCloseIns(a any, bs int64, params any, nv int64, nxt any, ctx any, rh []int64, rr []any) any {
	if (a == nil) {
		return xaAirRaRngdBlks(nxt, nv, ctx, rh, rr)
	} else {
		v := alHead(a)
		if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params))) {
			return xaAirRaRngdCloseIns(alTail(a), bs, params, nv, nxt, ctx, rh, rr)
		} else {
			oh := alVecRef(rh, v)
			if (oh >= 0) {
				return xaAirRaRngdCloseIns(
					alTail(a),
					bs,
					params,
					nv,
					nxt,
					ctx,
					i64VecSet(rh, v, -1),
					vecSet(rr, v, xaAirRaRngAdd(bs, oh, alVecRef(rr, v))),
				)
			} else {
				rs := alVecRef(rr, v)
				if (pairp(rs) && (alHead(alHead(rs)) <= bs) && (bs <= alTail(alHead(rs)))) {
					return xaAirRaRngdCloseIns(alTail(a), bs, params, nv, nxt, ctx, rh, rr)
				} else {
					ek := alWrap((nv + v))
					return xaAirRaRngdCloseIns(
						alTail(a),
						bs,
						params,
						nv,
						nxt,
						ctx,
						func() any { if (alVecRef(rh, ek) < bs) { return i64VecSet(rh, ek, bs) }; return rh }(),
						vecSet(rr, v, xaAirRaRngAdd(bs, bs, rs)),
					)
				}
			}
		}
	}
}

// Merges sorted live-in `a` and predecessor live-out `b` at block boundary `bs` (previous block ends at `hi = bs - 1`).
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdBoundary(a any, b any, bs int64, hi int64, params any, nv int64, nxt any, ctx any, rh []int64, rr []any) any {
	if (a == nil) {
		return xaAirRaRngdBlks(nxt, nv, ctx, xaAirRaRngdOpenVids(b, hi, nv, rh), rr)
	} else if (b == nil) {
		return xaAirRaRngdCloseIns(a, bs, params, nv, nxt, ctx, rh, rr)
	} else if (alHead(a) == alHead(b)) {
		v := alHead(a)
		if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params)) && (alVecRef(rh, v) < 0)) {
			var rh1 []int64 = i64VecSet(rh, v, hi) // !unique
			ek := alWrap((nv + v))
			return xaAirRaRngdBoundary(
				alTail(a),
				alTail(b),
				bs,
				hi,
				params,
				nv,
				nxt,
				ctx,
				func() any { if (alVecRef(rh1, ek) < hi) { return i64VecSet(rh1, ek, hi) }; return rh1 }(),
				rr,
			)
		} else {
			return xaAirRaRngdBoundary(alTail(a), alTail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
		}
	} else if (alHead(a) < alHead(b)) {
		v := alHead(a)
		if ((!(params == nil)) && alTruthy(xaAirLDualHasIxP(v, params))) {
			return xaAirRaRngdBoundary(alTail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
		} else {
			oh := alVecRef(rh, v)
			if (oh >= 0) {
				return xaAirRaRngdBoundary(
					alTail(a),
					b,
					bs,
					hi,
					params,
					nv,
					nxt,
					ctx,
					i64VecSet(rh, v, -1),
					vecSet(rr, v, xaAirRaRngAdd(bs, oh, alVecRef(rr, v))),
				)
			} else {
				rs := alVecRef(rr, v)
				if (pairp(rs) && (alHead(alHead(rs)) <= bs) && (bs <= alTail(alHead(rs)))) {
					return xaAirRaRngdBoundary(alTail(a), b, bs, hi, params, nv, nxt, ctx, rh, rr)
				} else {
					ek := alWrap((nv + v))
					return xaAirRaRngdBoundary(
						alTail(a),
						b,
						bs,
						hi,
						params,
						nv,
						nxt,
						ctx,
						func() any { if (alVecRef(rh, ek) < bs) { return i64VecSet(rh, ek, bs) }; return rh }(),
						vecSet(rr, v, xaAirRaRngAdd(bs, bs, rs)),
					)
				}
			}
		}
	} else {
		v := alHead(b)
		if (alVecRef(rh, v) >= 0) {
			return xaAirRaRngdBoundary(a, alTail(b), bs, hi, params, nv, nxt, ctx, rh, rr)
		} else {
			var rh1 []int64 = i64VecSet(rh, v, hi) // !unique
			ek := alWrap((nv + v))
			return xaAirRaRngdBoundary(
				a,
				alTail(b),
				bs,
				hi,
				params,
				nv,
				nxt,
				ctx,
				func() any { if (alVecRef(rh1, ek) < hi) { return i64VecSet(rh1, ek, hi) }; return rh1 }(),
				rr,
			)
		}
	}
}

// Dispatches to entry close-ins or inter-block boundary after closing block parameters.
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdAfterParams(nv int64, bctx any, ctx any, rh []int64, rr []any) any {
	bs := alVecRef(bctx, 0)
	params := alVecRef(bctx, 1)
	nxt := alVecRef(bctx, 2)
	ins := alVecRef(alVecRef(ctx, 1), alVecRef(bctx, 3))
	if (nxt == nil) {
		return xaAirRaRngdCloseIns(ins, bs, params, nv, nxt, ctx, rh, rr)
	} else {
		return xaAirRaRngdBoundary(
			ins,
			alVecRef(alVecRef(ctx, 2), alHead(nxt)),
			bs,
			alWrap((bs - 1)),
			params,
			nv,
			nxt,
			ctx,
			rh,
			rr,
		)
	}
}

// Closes block parameters `ps` at `[bs, bs+1]` in `rh`/`rr` and continues to the block boundary.
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdParams(ps any, bs int64, nv int64, bctx any, ctx any, rh []int64, rr []any) any {
	if (ps == nil) {
		return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr)
	} else {
		v := alHead(ps)
		oh := alVecRef(rh, v)
		if (oh >= 0) {
			return xaAirRaRngdParams(
				alTail(ps),
				bs,
				nv,
				bctx,
				ctx,
				i64VecSet(rh, v, -1),
				vecSet(rr, v, xaAirRaRngAdd(bs, oh, alVecRef(rr, v))),
			)
		} else {
			rs := alVecRef(rr, v)
			hi0 := alWrap((bs + 1))
			if (pairp(rs) && (alHead(alHead(rs)) <= bs) && (hi0 <= alTail(alHead(rs)))) {
				return xaAirRaRngdParams(alTail(ps), bs, nv, bctx, ctx, rh, rr)
			} else {
				ek := alWrap((nv + v))
				return xaAirRaRngdParams(
					alTail(ps),
					bs,
					nv,
					bctx,
					ctx,
					func() any { if (alVecRef(rh, ek) < hi0) { return i64VecSet(rh, ek, hi0) }; return rh }(),
					vecSet(rr, v, xaAirRaRngAdd(bs, hi0, rs)),
				)
			}
		}
	}
}

// Walks one block's instructions backward, updating `rh` and `rr` directly in place (zero HAMT or local-map churn).
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdInsts(minsts []any, i int64, defs any, uses any, ipos int64, nv int64, bctx any, ctx any, rh []int64, rr []any) any {
	if pairp(defs) {
		d := alHead(defs)
		vid := alVecRef(d, 1)
		p := func() any { if alEq(alVecRef(d, 2), alSym("early")) { return ipos }; return alWrap((ipos + 1)) }()
		oh := alVecRef(rh, vid)
		if (oh >= 0) {
			return xaAirRaRngdInsts(
				minsts,
				i,
				alTail(defs),
				uses,
				ipos,
				nv,
				bctx,
				ctx,
				i64VecSet(rh, vid, -1),
				vecSet(rr, vid, xaAirRaRngAdd(p, oh, alVecRef(rr, vid))),
			)
		} else {
			rs := alVecRef(rr, vid)
			if (pairp(rs) && (alHead(alHead(rs)) <= p) && (p <= alTail(alHead(rs)))) {
				return xaAirRaRngdInsts(minsts, i, alTail(defs), uses, ipos, nv, bctx, ctx, rh, rr)
			} else {
				ek := alWrap((nv + vid))
				return xaAirRaRngdInsts(
					minsts,
					i,
					alTail(defs),
					uses,
					ipos,
					nv,
					bctx,
					ctx,
					func() any { if (alVecRef(rh, ek) < p) { return i64VecSet(rh, ek, p) }; return rh }(),
					vecSet(rr, vid, xaAirRaRngAdd(p, p, rs)),
				)
			}
		}
	} else if pairp(uses) {
		vid := alVecRef(alHead(uses), 1)
		if (alVecRef(rh, vid) >= 0) {
			return xaAirRaRngdInsts(minsts, i, nil, alTail(uses), ipos, nv, bctx, ctx, rh, rr)
		} else {
			var rh1 []int64 = i64VecSet(rh, vid, ipos) // !unique
			ek := alWrap((nv + vid))
			return xaAirRaRngdInsts(
				minsts,
				i,
				nil,
				alTail(uses),
				ipos,
				nv,
				bctx,
				ctx,
				func() any { if (alVecRef(rh1, ek) < ipos) { return i64VecSet(rh1, ek, ipos) }; return rh1 }(),
				rr,
			)
		}
	} else if (i <= 0) {
		params := alVecRef(bctx, 1)
		if (params == nil) {
			return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr)
		} else {
			return xaAirRaRngdParams(params, alVecRef(bctx, 0), nv, bctx, ctx, rh, rr)
		}
	} else {
		j := alWrap((i - 1))
		mi := alVecRef(minsts, j)
		return xaAirRaRngdInsts(
			minsts,
			j,
			alVecRef(mi, 2),
			alVecRef(mi, 1),
			alWrap((ipos - 2)),
			nv,
			bctx,
			ctx,
			rh,
			rr,
		)
	}
}

// Walks reversed block order `rord` threading in-place `rh` (`!i64-vec`) and `rr` (`!vec`); returns `(vec 'dense nv rh rr)`.
// local
// !unique: rh: !i64-vec, rr: !vec
func xaAirRaRngdBlks(rord any, nv int64, ctx any, rh []int64, rr []any) any {
	if (rord == nil) {
		return []any{alSym("dense"), nv, rh, rr}
	} else {
		bid := alHead(rord)
		nxt := alTail(rord)
		bs := alHead(alGet(alVecRef(ctx, 3), bid))
		blk := alVecRef(alVecRef(ctx, 0), bid)
		minsts := alVecRef(blk, 4)
		n := alLen(minsts)
		params := alVecRef(blk, 3)
		bctx := []any{bs, params, nxt, bid}
		if (n > 0) {
			return xaAirRaRngdInsts(
				minsts,
				n,
				nil,
				nil,
				alWrap((bs + alWrap((2 * alWrap((n + 1)))))),
				nv,
				bctx,
				ctx,
				rh,
				rr,
			)
		} else if (params == nil) {
			return xaAirRaRngdAfterParams(nv, bctx, ctx, rh, rr)
		} else {
			return xaAirRaRngdParams(params, bs, nv, bctx, ctx, rh, rr)
		}
	}
}

// Dense live-range builder for functions with `nv <= 4000` dense vreg IDs: returns `((vec 'dense nv rh rr) . nil)`.
func xaAirRaRngdBuild(rord any, blks any, liveIn any, liveOut any, blkSpans any, nv any) any {
	b0 := alHead(rord)
	ctx := []any{blks, liveIn, liveOut, blkSpans}
	var rh0 []int64 = xaAirRaRngdOpenVids(
		alVecRef(liveOut, b0),
		alWrap((alTail(alGet(blkSpans, b0)) - 1)),
		nv,
		i64VecMake(alWrap((2 * nv)), -1),
	) // !unique
	return alCons(xaAirRaRngdBlks(rord, nv, ctx, rh0, alApply(vec, xaAirW13bNNils(nv, nil))), nil)
}

// Dense equivalent of `xa-air-ra-rng-join` reading directly from `(vec 'dense nv rh rr)` in O(1).
func xaAirRaRngJoinDense(dr any, vid any) any {
	nv := alVecRef(dr, 1)
	rh := alVecRef(dr, 2)
	em := alVecRef(rh, alWrap((nv + vid)))
	if (em < 0) {
		return nil
	} else {
		oh := alVecRef(rh, vid)
		rs := alVecRef(alVecRef(dr, 3), vid)
		return alCons(func() any { if (oh >= 0) { return xaAirRaRngAdd(0, oh, rs) }; return rs }(), em)
	}
}

// Union of two ascending range lists, merging overlapping or adjacent (hi + 1 >= lo) ranges.
func xaAirRaRngUnion(a any, b any, acc any) any {
	if ((a == nil) && (b == nil)) {
		return reverse(acc)
	} else {
		takeA := ((b == nil) || (pairp(a) && (alHead(alHead(a)) <= alHead(alHead(b)))))
		r := func() any { if alTruthy(takeA) { return alHead(a) }; return alHead(b) }()
		return xaAirRaRngUnion(
			func() any { if alTruthy(takeA) { return alTail(a) }; return a }(),
			func() any { if alTruthy(takeA) { return b }; return alTail(b) }(),
			func() any { if (pairp(acc) && (alWrap((alTail(alHead(acc)) + 1)) >= alHead(r))) { return alCons(alCons(alHead(alHead(acc)), xaAirRaMax2(alTail(alHead(acc)), alTail(r))), alTail(acc)) }; return alCons(r, acc) }(),
		)
	}
}

// The leading local segments of `vid` in `segs` as an ascending range list (in reverse in `acc` until done).
func xaAirRaLsegTake(segs any, vid any, acc any) any {
	if (pairp(segs) && (alHead(alHead(segs)) == vid)) {
		return xaAirRaLsegTake(alTail(segs), vid, alCons(alTail(alHead(segs)), acc))
	} else {
		return reverse(acc)
	}
}

// Largest end of the ranges `rs`, at least `m`.
func xaAirRaRangesMaxHi(rs any, m any) any {
	if (rs == nil) {
		return m
	} else {
		return xaAirRaRangesMaxHi(alTail(rs), xaAirRaMax2(m, alTail(alHead(rs))))
	}
}

// Ranges and last position `(rs . emax)` of a vreg from its range map entry `rent` (or nil) and its block-local
// segments `locs` (an ascending range list, or nil).
func xaAirRaRngJoin(rent any, locs any) any {
	if (locs == nil) {
		if (rent == nil) {
			return nil
		} else {
			return alCons(xaAirRaRngFinal(rent), alVecRef(rent, 3))
		}
	} else if (rent == nil) {
		if (alTail(locs) == nil) {
			return alCons(locs, alTail(alHead(locs)))
		} else {
			u := xaAirRaRngUnion(locs, nil, nil)
			return alCons(u, xaAirRaRangesMaxHi(u, -1))
		}
	} else {
		return alCons(xaAirRaRngUnion(xaAirRaRngFinal(rent), locs, nil), xaAirRaRangesMaxHi(locs, alVecRef(rent, 3)))
	}
}

// Final ascending ranges of a range map entry (a still-open run closes at position 0).
func xaAirRaRngFinal(ent any) any {
	if alTruthy(alVecRef(ent, 0)) {
		return xaAirRaRngAdd(0, alVecRef(ent, 1), alVecRef(ent, 2))
	} else {
		return alVecRef(ent, 2)
	}
}

// True when some range of `rs` holds position `p` strictly inside it (the vreg is live across an instruction at `p`).
func xaAirRaRangesAcrossP(rs any, p any) any {
	if (rs == nil) {
		return nil
	} else if (alHead(alHead(rs)) >= p) {
		return nil
	} else if (alTail(alHead(rs)) > p) {
		return true
	} else {
		return xaAirRaRangesAcrossP(alTail(rs), p)
	}
}

// Initializes zero counts for both ends of every candidate copy in `ds` so `cc-count-list` uses one lookup per def.
func xaAirRaCcWant(ds any, cand any, m any) any {
	if (ds == nil) {
		return m
	} else {
		return xaAirRaCcWant(alTail(ds), cand, alPut(alPut(m, alHead(ds), 0), alGet(cand, alHead(ds)), 0))
	}
}

// Definition counts of the tracked vregs (pre-seeded to 0 in `cnt`) among the defined vregs `dlist`.
func xaAirRaCcCountList(dlist any, cnt any) any {
	if (dlist == nil) {
		return cnt
	} else {
		v := alHead(dlist)
		c := alGet(cnt, v)
		return xaAirRaCcCountList(
			alTail(dlist),
			func() any { if (c == nil) { return cnt }; return alPut(cnt, v, alWrap((c + 1))) }(),
		)
	}
}

// Definition count of tracked vreg `v` in `cnt`, a map or a dense i64-vec (-1 for an untracked id); nil if untracked.
func xaAirRaCcCnt(cnt any, v any) any {
	if i64Vecp(cnt) {
		c := alVecRef(cnt, v)
		if (c < 0) {
			return nil
		} else {
			return c
		}
	} else {
		return alGet(cnt, v)
	}
}

// True when candidate `d` is a qualifying pure copy: it and its source are each defined exactly once.
func xaAirRaCcValidP(d any, cand any, cnt any) any {
	u := alGet(cand, d)
	return ((!(u == nil)) && alEqual(xaAirRaCcCnt(cnt, d), 1) && alEqual(xaAirRaCcCnt(cnt, u), 1))
}

// Class root of qualifying copy `v`: follows copy sources while they qualify, at most `k` hops (the checker's
// xa-air-ra-chk-cc-follow bound); nil when the chain is longer, which leaves the copy a class of its own.
func xaAirRaCcFollow(v any, cand any, cnt any, k any) any {
	if (!(alTruthy(xaAirRaCcValidP(v, cand, cnt)))) {
		return v
	} else if (k <= 0) {
		return nil
	} else {
		return xaAirRaCcFollow(alGet(cand, v), cand, cnt, alWrap((k - 1)))
	}
}

// Prepends root events `(d . root)` for the qualifying copies among `ds` (copies whose root lies more than 64 hops away
// get none).
func xaAirRaCcRootsLoop(ds any, cand any, cnt any, acc any) any {
	if (ds == nil) {
		return acc
	} else if alTruthy(xaAirRaCcValidP(alHead(ds), cand, cnt)) {
		r := xaAirRaCcFollow(alHead(ds), cand, cnt, 64)
		return xaAirRaCcRootsLoop(
			alTail(ds),
			cand,
			cnt,
			func() any { if (r == nil) { return acc }; return alCons(alCons(alHead(ds), r), acc) }(),
		)
	} else {
		return xaAirRaCcRootsLoop(alTail(ds), cand, cnt, acc)
	}
}

// True when every candidate copy def of `ds` and its source (`cand`) is a fixnum vreg id in `0..n-1`, so the
// definition counts fit a dense vector.
func xaAirRaCcdOkP(ds any, cand any, n any) any {
	if (ds == nil) {
		return true
	} else {
		d := alHead(ds)
		u := alGet(cand, alHead(ds))
		if (numberp(d) && (d >= 0) && (d < n) && numberp(u) && (u >= 0) && (u < n)) {
			return xaAirRaCcdOkP(alTail(ds), cand, n)
		} else {
			return nil
		}
	}
}

// Dense xa-air-ra-cc-want: seeds the counts of both ends of every candidate copy of `ds` to 0 (untracked ids hold -1).
// local
// !unique: cnt: !i64-vec, -> !i64-vec
func xaAirRaCcdWant(ds any, cand any, cnt []int64) []int64 {
	if (ds == nil) {
		return cnt
	} else {
		return xaAirRaCcdWant(
			alTail(ds),
			cand,
			i64VecSet(i64VecSet(cnt, alHead(ds), 0), alGet(cand, alHead(ds)), 0),
		)
	}
}

// Dense xa-air-ra-cc-count-list: counts the definitions in `dlist` of the tracked vreg ids below `n`, in place.
// local
// !unique: cnt: !i64-vec, -> !i64-vec
func xaAirRaCcdCount(dlist any, n any, cnt []int64) []int64 {
	if (dlist == nil) {
		return cnt
	} else {
		v := alHead(dlist)
		if (numberp(v) && (v >= 0) && (v < n) && (alVecRef(cnt, v) >= 0)) {
			return xaAirRaCcdCount(alTail(dlist), n, i64VecSet(cnt, v, alWrap((alVecRef(cnt, v) + 1))))
		} else {
			return xaAirRaCcdCount(alTail(dlist), n, cnt)
		}
	}
}

// Materializes only the single-definition copy links. Subsequent walks need no map lookups or count checks.
// local
// !unique: links: !i64-vec, -> !i64-vec
func xaAirRaCcdLinks(ds any, cand any, cnt []int64, links []int64) []int64 {
	if (ds == nil) {
		return links
	} else {
		d := alHead(ds)
		u := alGet(cand, d)
		return xaAirRaCcdLinks(
			alTail(ds),
			cand,
			cnt,
			func() any { if ((alVecRef(cnt, d) == 1) && (alVecRef(cnt, u) == 1)) { return i64VecSet(links, d, u) }; return links }(),
		)
	}
}

// Same 64-hop cutoff as the checker, including cycles and exactly-64-hop paths to a terminal root.
// local
func xaAirRaCcdFollow(v int64, links []int64, k int64) int64 {
	u := alVecRef(links, v)
	if (u < 0) {
		return v
	} else if (k <= 0) {
		return -1
	} else {
		return xaAirRaCcdFollow(u, links, alWrap((k - 1)))
	}
}

// Looks up qualifying copy roots in the dense link table; emits events in the same order as the sparse walk.
// local
func xaAirRaCcdRoots(ds any, links []int64, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		d := alHead(ds)
		u := alVecRef(links, d)
		r := func() any { if (u < 0) { return -1 }; return xaAirRaCcdFollow(u, links, 63) }()
		return xaAirRaCcdRoots(
			alTail(ds),
			links,
			func() any { if (r < 0) { return acc }; return alCons(alCons(d, r), acc) }(),
		)
	}
}

// Unsorted dense copy-class root events of the candidate copies `ds` (sources in `cand`, defined vregs `defs`, ids
// below `n`); the entry point the dense-vs-sparse parity self-test uses to reach the private dense walkers.
func xaAirRaCcdDenseRoots(cand any, ds any, defs any, n any) any {
	cnt := xaAirRaCcdCount(defs, n, xaAirRaCcdWant(ds, cand, i64VecMake(n, -1)))
	return xaAirRaCcdRoots(ds, xaAirRaCcdLinks(ds, cand, cnt, i64VecMake(n, -1)), nil)
}

// Copy-class roots as vid-sorted `(vid . root)` events from the candidate copies `cand` (`d -> u`: a copy op with one
// def and one use, collected by the interval walk with their defs in `cand-l`). Use dense tables only for in-range IDs
// and sufficiently many candidates to amortize initialization; preserve the sparse walk for all other cases.
func xaAirRaCcRoots(cand any, candL any, dlist any, n any) any {
	if (candL == nil) {
		return nil
	} else {
		return xaAirRaSortCar(
			func() any {
				if ((n <= 4000) && alTruthy(xaAirRaCcdOkP(candL, cand, n))) {
					cnt := xaAirRaCcdCount(dlist, n, xaAirRaCcdWant(candL, cand, i64VecMake(n, -1)))
					if pairp(alTail(alTail(alTail(alTail(candL))))) {
						return xaAirRaCcdRoots(candL, xaAirRaCcdLinks(candL, cand, cnt, i64VecMake(n, -1)), nil)
					} else {
						return xaAirRaCcRootsLoop(candL, cand, cnt, nil)
					}
				} else {
					return xaAirRaCcRootsLoop(
						candL,
						cand,
						xaAirRaCcCountList(dlist, xaAirRaCcWant(candL, cand, map[any]any{})),
						nil,
					)
				}
			}(),
		)
	}
}

// Next sparse-table level from `v`: `w[i] = v[i] | v[i + half]` for i in [0, n - half).
func xaAirRaStLevel(v any, half any, i any, n any, acc any) any {
	if (alWrap((i + half)) >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRaStLevel(
			v,
			half,
			alWrap((i + 1)),
			n,
			alCons((alVecRef(v, i) | alVecRef(v, alWrap((i + half)))), acc),
		)
	}
}

// Remaining levels from `prev` (level j-1, `half` = 2^(j-1)) while the next one is non-empty.
func xaAirRaStBuildLoop(prev any, half any, acc any) any {
	if (half >= alLen(prev)) {
		return reverse(acc)
	} else {
		w := xaAirRaStLevel(prev, half, 0, alLen(prev), nil)
		return xaAirRaStBuildLoop(w, alWrap((half * 2)), alCons(w, acc))
	}
}

// Range-OR sparse table of fixnum vector `v`: a vector of levels, level j holding the OR of each window of 2^j elements.
func xaAirRaStBuild(v any) any {
	return xaAirListToVec(xaAirRaStBuildLoop(v, 1, []any{v}))
}

// floor(log2 n) for n >= 1.
func xaAirRaIlog2(n any, acc any) any {
	if (n <= 1) {
		return acc
	} else {
		return xaAirRaIlog2(alShr(n, 1), alWrap((acc + 1)))
	}
}

// OR of the table's base elements [lo, hi) (lo < hi) from two overlapping power-of-two windows,
// fast-pathing lengths 1 and 2 without computing ilog2.
func xaAirRaStQuery(st any, lo any, hi any) any {
	d := alWrap((hi - lo))
	if (d == 1) {
		return alVecRef(alVecRef(st, 0), lo)
	} else if (d == 2) {
		lv0 := alVecRef(st, 0)
		return (alVecRef(lv0, lo) | alVecRef(lv0, alWrap((lo + 1))))
	} else {
		j := xaAirRaIlog2(d, 0)
		lv := alVecRef(st, j)
		return (alVecRef(lv, lo) | alVecRef(lv, alWrap((hi - alWrap(alShl(1, j))))))
	}
}

// Packs kind bits (low 4 bits) and clobber register mask (bits 4..) per interesting position into one 61-bit fixnum.
func xaAirRaXqPackedVals(ipv any, kv any, k any, n any, cspV any, posMask any, caller any, acc any) any {
	if (k >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		p := alVecRef(ipv, k)
		m0 := func() any { if alTruthy(xaAirRaVecHasP(cspV, p)) { return caller }; return 0 }()
		pm := func() any { if (posMask == nil) { return nil }; return alGet(posMask, p) }()
		mk := func() any { if (pm == nil) { return m0 }; return (m0 | pm) }()
		return xaAirRaXqPackedVals(
			ipv,
			kv,
			alWrap((k + 1)),
			n,
			cspV,
			posMask,
			caller,
			alCons((alWrap(alShl(mk, 4)) | alVecRef(kv, k)), acc),
		)
	}
}

// Clobber masks of the interesting positions `ipv[k..n)`: every caller-saved register at a call or default safepoint
// (`csp-v`), plus the registers explicitly clobbered there (`pos-mask`, nil when none).
func xaAirRaXqPosMasks(ipv any, k any, n any, cspV any, posMask any, caller any, acc any) any {
	if (k >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		p := alVecRef(ipv, k)
		m0 := func() any { if alTruthy(xaAirRaVecHasP(cspV, p)) { return caller }; return 0 }()
		pm := func() any { if (posMask == nil) { return nil }; return alGet(posMask, p) }()
		return xaAirRaXqPosMasks(
			ipv,
			alWrap((k + 1)),
			n,
			cspV,
			posMask,
			caller,
			alCons(func() any { if (pm == nil) { return m0 }; return (m0 | pm) }(), acc),
		)
	}
}

// Fills the next-position table in place for positions `p..maxp`: `nv[p]` is the index of the first interesting
// position of `ipv` above `p`.
// local
// !unique: nv: !i64-vec, -> !i64-vec
func xaAirRaXqNextFill(nv []int64, ipv any, n any, k any, p any, maxp any) []int64 {
	if (p > maxp) {
		return nv
	} else if ((k < n) && (alVecRef(ipv, k) <= p)) {
		return xaAirRaXqNextFill(nv, ipv, n, alWrap((k + 1)), p, maxp)
	} else {
		return xaAirRaXqNextFill(i64VecSet(nv, p, k), ipv, n, k, alWrap((p + 1)), maxp)
	}
}

// Compact crossing context `(vec ipv n table-a table-b nil next-v)`, `next-v` an i64-vec: when the target has <= 56
// numbered registers (both x86-64 and AArch64), packs `(mask << 4) | kind` into one sparse table (`table-b = nil`) to
// halve build/query work.
func xaAirRaXqContext(xpc any, clobMap any, target any, maxp any) any {
	ipv := alVecRef(xpc, 0)
	kv := alVecRef(xpc, 1)
	n := alLen(ipv)
	expM := alVecRef(clobMap, 2)
	posMask := func() any { if (alLen(expM) == 0) { return nil }; return xaAirRaLxPosMasks(mapKeys(expM), expM, xaAirRaTgtRegIdxMap(target), map[any]any{}) }()
	cspV := alVecRef(clobMap, 1)
	caller := xaAirRaTgtCallerMask(target)
	nextV := xaAirRaXqNextFill(
		i64VecMake(func() any { if (maxp < 0) { return 0 }; return alWrap((maxp + 1)) }(), 0),
		ipv,
		n,
		0,
		0,
		maxp,
	)
	if (alLen(xaAirRaTgtRegNames(target)) <= 56) {
		return []any{
			ipv,
			n,
			xaAirRaStBuild(xaAirRaXqPackedVals(ipv, kv, 0, n, cspV, posMask, caller, nil)),
			nil,
			nil,
			nextV,
		}
	} else {
		return []any{
			ipv,
			n,
			xaAirRaStBuild(kv),
			xaAirRaStBuild(xaAirRaXqPosMasks(ipv, 0, n, cspV, posMask, caller, nil)),
			nil,
			nextV,
		}
	}
}

// Queries the packed `(mask << 4) | kind` sparse table over ascending live ranges, accumulating OR in `acc`.
func xaAirRaXqRangesPacked(rs any, nv any, pt any, acc any) any {
	if (rs == nil) {
		if (acc == 0) {
			return nil
		} else {
			return alCons((acc & 15), alShr(acc, 4))
		}
	} else {
		r0 := alHead(rs)
		lo := alHead(r0)
		hi := alTail(r0)
		if (alWrap((hi - lo)) < 2) {
			return xaAirRaXqRangesPacked(alTail(rs), nv, pt, acc)
		} else {
			k0 := alVecRef(nv, lo)
			k1 := alVecRef(nv, alWrap((hi - 1)))
			return xaAirRaXqRangesPacked(
				alTail(rs),
				nv,
				pt,
				func() any { if (k0 < k1) { return (acc | xaAirRaStQuery(pt, k0, k1)) }; return acc }(),
			)
		}
	}
}

// Queries the kinds and clobber mask strictly inside the live ranges; returns `(bits . mask)` or nil.
// When `mt` is nil, `kt` is a single packed `(mask << 4) | kind` sparse table.
func xaAirRaXqRanges(rs any, nv any, kt any, mt any, bits any, mask any) any {
	if (mt == nil) {
		if (pairp(rs) && (alTail(rs) == nil)) {
			r0 := alHead(rs)
			lo := alHead(r0)
			hi := alTail(r0)
			if (alWrap((hi - lo)) < 2) {
				return nil
			} else {
				k0 := alVecRef(nv, lo)
				k1 := alVecRef(nv, alWrap((hi - 1)))
				if (k0 < k1) {
					pv := xaAirRaStQuery(kt, k0, k1)
					if (pv == 0) {
						return nil
					} else {
						return alCons((pv & 15), alShr(pv, 4))
					}
				} else {
					return nil
				}
			}
		} else {
			return xaAirRaXqRangesPacked(rs, nv, kt, 0)
		}
	} else if (rs == nil) {
		if (bits == 0) {
			return nil
		} else {
			return alCons(bits, mask)
		}
	} else {
		lo := alHead(alHead(rs))
		hi := alTail(alHead(rs))
		if (alWrap((hi - lo)) < 2) {
			return xaAirRaXqRanges(alTail(rs), nv, kt, mt, bits, mask)
		} else {
			k0 := alVecRef(nv, lo)
			k1 := alVecRef(nv, alWrap((hi - 1)))
			if (k0 < k1) {
				return xaAirRaXqRanges(
					alTail(rs),
					nv,
					kt,
					mt,
					(bits | xaAirRaStQuery(kt, k0, k1)),
					(mask | xaAirRaStQuery(mt, k0, k1)),
				)
			} else {
				return xaAirRaXqRanges(alTail(rs), nv, kt, mt, bits, mask)
			}
		}
	}
}

// Cold-safepoint positions of the sorted vector `cv` strictly inside the ascending ranges `rs`, ascending.
func xaAirRaXqCsps(rs any, cv any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else {
		return xaAirRaXqCsps(
			alTail(rs),
			cv,
			xaAirRaXqCspsScan(
				cv,
				xaAirRaVecFirstGt(cv, alHead(alHead(rs)), 0, alLen(cv)),
				alTail(alHead(rs)),
				acc,
			),
		)
	}
}

// Prepends the positions `cv[k..]` below `hi`.
func xaAirRaXqCspsScan(cv any, k any, hi any, acc any) any {
	if ((k >= alLen(cv)) || (alVecRef(cv, k) >= hi)) {
		return acc
	} else {
		return xaAirRaXqCspsScan(cv, alWrap((k + 1)), hi, alCons(alVecRef(cv, k), acc))
	}
}

// True when the interval is live across some call, safepoint or clobbering instruction (compact, list or span form).
func xaAirRaIvCrossesAnyP(iv any) any {
	return (!(xaAirRaIvXp(iv) == nil))
}

// Folds vid-sorted hint events into a map `vid -> hint` (`kind`: 'first, 'tied, 'uniq or 'segs; the fallback for vregs
// whose ids are not their indices).
func xaAirRaEvToMap(evs any, kind any, m any) any {
	if (evs == nil) {
		return m
	} else {
		vid := alHead(alHead(evs))
		v := func() any {
			if alEq(kind, alSym("tied")) {
				return xaAirRaEvTied(evs, vid, nil)
			} else if alEq(kind, alSym("uniq")) {
				return xaAirRaEvUniq(evs, vid, nil)
			} else if alEq(kind, alSym("segs")) {
				return xaAirRaLsegTake(evs, vid, nil)
			} else {
				return xaAirRaEvFirst(evs, vid)
			}
		}()
		return xaAirRaEvToMap(
			xaAirRaEvDropEq(evs, vid),
			kind,
			func() any { if (v == nil) { return m }; return alPut(m, vid, v) }(),
		)
	}
}

// Materializes the final list of interval records with hole-aware safepoint/call crossing flags and crossed positions
// (compact form with a clobber mask when `xq-mode` is set: `xq` the compact context, or nil without interesting
// positions; such records also carry the secondary tie in slot 17). The fixed/tied/edge-copy/copy-root/secondary-tie
// hints `fe te ie oe ce t2e` and the local range segments `le` are vid-sorted event lists zipped in vreg order while
// `zip-p` (returning 'restart at the first vreg whose id is not its index), else maps of the folded hints.
// local
func xaAirRaIvBuildListLoop(vregs []any, i int64, n int64, spans any, arenaM any, mustSpillM any, xpc any, rng any, hasArena any, hasMs any, xqMode any, xq any, zipP any, fe any, te any, ie any, oe any, ce any, le any, t2e any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		vr := alVecRef(vregs, i)
		vid := alVecRef(vr, 0)
		rep := alVecRef(vr, 2)
		lP := alAnd(zipP, func() any { return (pairp(le) && (alHead(alHead(le)) == vid)) })
		locs := func() any {
			if alTruthy(lP) {
				return xaAirRaLsegTake(le, vid, nil)
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(le, vid)
			}
		}()
		rj := func() any {
			if (rng == nil) {
				return nil
			} else if vecp(rng) {
				return xaAirRaRngJoinDense(rng, vid)
			} else {
				return xaAirRaRngJoin(alGet(rng, vid), locs)
			}
		}()
		rr := func() any { if (rj == nil) { return nil }; return alHead(rj) }()
		sph := func() any { if (rng == nil) { return alGet(spans, vid) }; return nil }()
		s := func() any {
			if pairp(rr) {
				return alHead(alHead(rr))
			} else if (sph == nil) {
				return -1
			} else {
				return alHead(sph)
			}
		}()
		e := func() any {
			if pairp(rr) {
				return alTail(rj)
			} else if (sph == nil) {
				return -1
			} else {
				return alTail(sph)
			}
		}()
		rs := func() any {
			if pairp(rr) {
				return rr
			} else if (s < 0) {
				return nil
			} else {
				return []any{alCons(s, e)}
			}
		}()
		xr := func() any {
			if alTruthy(xqMode) {
				if ((xq == nil) || (s < 0)) {
					return nil
				} else {
					return xaAirRaXqRanges(rs, alVecRef(xq, 5), alVecRef(xq, 2), alVecRef(xq, 3), 0, 0)
				}
			} else if ((xpc == nil) || (s < 0)) {
				return alCons(0, nil)
			} else {
				ipv := alVecRef(xpc, 0)
				return xaAirRaXpRanges(rs, ipv, alVecRef(xpc, 1), alLen(ipv), 0, nil)
			}
		}()
		kbits := func() any { if (xr == nil) { return 0 }; return alHead(xr) }()
		crossSp := (!((kbits & 1) == 0))
		crossCall := ((!((kbits & 2) == 0)) || ((!((kbits & 4) == 0)) && alEq(xaAirRaRepKind(rep), alSym("simd"))))
		xp := func() any {
			if alTruthy(xqMode) {
				if (xr == nil) {
					return nil
				} else if ((kbits & 4) == 0) {
					return alSym("crossed")
				} else {
					return alSym("csp")
				}
			} else {
				return alTail(xr)
			}
		}()
		fP := alAnd(zipP, func() any { return (pairp(fe) && (alHead(alHead(fe)) == vid)) })
		tP := alAnd(zipP, func() any { return (pairp(te) && (alHead(alHead(te)) == vid)) })
		iP := alAnd(zipP, func() any { return (pairp(ie) && (alHead(alHead(ie)) == vid)) })
		oP := alAnd(zipP, func() any { return (pairp(oe) && (alHead(alHead(oe)) == vid)) })
		cP := alAnd(zipP, func() any { return (pairp(ce) && (alHead(alHead(ce)) == vid)) })
		fh := func() any {
			if alTruthy(fP) {
				return alTail(alHead(fe))
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(fe, vid)
			}
		}()
		th := func() any {
			if alTruthy(tP) {
				return xaAirRaEvTied(te, vid, nil)
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(te, vid)
			}
		}()
		ah := func() any { if alTruthy(hasArena) { return alGet(arenaM, vid) }; return nil }()
		msh := func() any { if alTruthy(hasMs) { return alHas(mustSpillM, vid) }; return nil }()
		ein := func() any {
			if alTruthy(iP) {
				return xaAirRaEvUniq(ie, vid, nil)
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(ie, vid)
			}
		}()
		eout := func() any {
			if alTruthy(oP) {
				return xaAirRaEvUniq(oe, vid, nil)
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(oe, vid)
			}
		}()
		cr := func() any {
			if alTruthy(cP) {
				return alTail(alHead(ce))
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(ce, vid)
			}
		}()
		t2P := alAnd(zipP, func() any { return (pairp(t2e) && (alHead(alHead(t2e)) == vid)) })
		t2 := func() any {
			if alTruthy(t2P) {
				return alTail(alHead(t2e))
			} else if alTruthy(zipP) {
				return nil
			} else {
				return alGet(t2e, vid)
			}
		}()
		if (alTruthy(zipP) && (!(vid == i))) {
			return alSym("restart")
		} else {
			return xaAirRaIvBuildListLoop(
				vregs,
				alWrap((i + 1)),
				n,
				spans,
				arenaM,
				mustSpillM,
				xpc,
				rng,
				hasArena,
				hasMs,
				xqMode,
				xq,
				zipP,
				func() any { if alTruthy(fP) { return xaAirRaEvDropEq(alTail(fe), vid) }; return fe }(),
				func() any { if alTruthy(tP) { return xaAirRaEvDropEq(alTail(te), vid) }; return te }(),
				func() any { if alTruthy(iP) { return xaAirRaEvDropEq(alTail(ie), vid) }; return ie }(),
				func() any { if alTruthy(oP) { return xaAirRaEvDropEq(alTail(oe), vid) }; return oe }(),
				func() any { if alTruthy(cP) { return xaAirRaEvDropEq(alTail(ce), vid) }; return ce }(),
				func() any { if alTruthy(lP) { return xaAirRaEvDropEq(alTail(le), vid) }; return le }(),
				func() any { if alTruthy(t2P) { return xaAirRaEvDropEq(alTail(t2e), vid) }; return t2e }(),
				alCons(func() any {
					if alTruthy(xqMode) {
						return []any{
							vid,
							rep,
							s,
							e,
							crossSp,
							crossCall,
							fh,
							th,
							ah,
							msh,
							nil,
							xp,
							ein,
							eout,
							rs,
							cr,
							func() any { if (xr == nil) { return 0 }; return alTail(xr) }(),
							t2,
						}
					} else {
						return []any{vid, rep, s, e, crossSp, crossCall, fh, th, ah, msh, nil, xp, ein, eout, rs, cr}
					}
				}(), acc),
			)
		}
	}
}

// Builds full `ra-ivinfo` (intervals, flag ranges, safepoints, calls, clobbers, arena exits), with a fast single-block bypass.
func xaAirRaBuildIntervalsCore(mfn any, order any, liveIn any, liveOut any, singleBlkP any) any {
	return xaAirRaBuildIntervalsTgt(mfn, order, liveIn, liveOut, singleBlkP, nil)
}

// xa-air-ra-build-intervals-core for the allocator of `target` (nil: the checker's explicit records): the records get
// the compact crossing form with clobber masks and the bundle carries the clobber structure (slot 12).
// When `has-arena-p` is nil, skips the whole-function arena-CFG scan.
func xaAirRaBuildIntervalsTgtOpt(mfn any, order any, liveIn any, liveOut any, singleBlkP any, target any, hasArenaP any) any {
	vregs := alVecRef(mfn, 2)
	nv := alLen(vregs)
	blks := alVecRef(mfn, 3)
	acfg := func() any {
		if (!alTruthy(hasArenaP)) {
			return alCons(map[any]any{}, map[any]any{})
		} else if alTruthy(singleBlkP) {
			minsts0 := alVecRef(alVecRef(blks, 0), 4)
			return alCons(alTail(xaAirRaAssignArenaIdsInsts(minsts0, 0, alLen(minsts0), 0, 1, map[any]any{})), map[any]any{})
		} else {
			return xaAirRaComputeArenaCfg(blks, order)
		}
	}()
	idMap := alHead(acfg)
	arenaIn := alTail(acfg)
	mustSpillM := func() any { if (alTruthy(singleBlkP) || (alVecRef(mfn, 5) == nil)) { return map[any]any{} }; return xaAirRaComputeMustSpillLoop(blks, order, liveIn, map[any]any{}) }()
	x64P := ((!(target == nil)) && alEqual(xaAirRaTgtName(target), "x86-64"))
	wres := xaAirRaIvWalkBlks(
		order,
		blks,
		liveIn,
		liveOut,
		idMap,
		arenaIn,
		0,
		singleBlkP,
		map[any]any{},
		nil,
		nil,
		map[any]any{},
		map[any]any{},
		nil,
		nil,
		nil,
		nil,
		nil,
		nil,
		map[any]any{},
		nil,
		nil,
		nil,
		nil,
		x64P,
		nil,
	)
	arenaM := alVecRef(wres, 3)
	frList := alVecRef(wres, 4)
	spList := alVecRef(wres, 5)
	callList := alVecRef(wres, 6)
	clobList := alVecRef(wres, 7)
	aeList := alVecRef(wres, 8)
	fclobList := alVecRef(wres, 9)
	blkSpans := alVecRef(wres, 10)
	rngs := func() any {
		if alTruthy(singleBlkP) {
			return nil
		} else if ((!(target == nil)) &&
			(nv > 0) &&
			(nv <= 4000) &&
			alTruthy(xaAirRaLivVregsLimOkP(vregs, 0, nv, nv))) {
			return xaAirRaRngdBuild(reverse(order), blks, liveIn, liveOut, blkSpans, nv)
		} else {
			return xaAirRaRngBuild(reverse(order), blks, liveIn, liveOut, blkSpans)
		}
	}()
	rng := func() any { if alTruthy(singleBlkP) { return nil }; return alHead(rngs) }()
	segs := func() any { if alTruthy(singleBlkP) { return nil }; return alTail(rngs) }()
	spans1 := func() any {
		if alTruthy(singleBlkP) {
			return xaAirRaIvRevBlks(
				reverse(order),
				blks,
				liveIn,
				liveOut,
				blkSpans,
				alVecRef(wres, 0),
				map[any]any{},
			)
		} else {
			return nil
		}
	}()
	cspList := alVecRef(wres, 12)
	xpc := xaAirRaXpContext(spList, callList, clobList, cspList)
	clobMap := func() any { if (target == nil) { return nil }; return xaAirRaBuildClobMap(target, spList, callList, clobList) }()
	xq := func() any { if ((target == nil) || (xpc == nil)) { return nil }; return xaAirRaXqContext(xpc, clobMap, target, alVecRef(wres, 16)) }()
	ecp := func() any { if alTruthy(singleBlkP) { return alCons(nil, nil) }; return xaAirRaEcPartnerMaps(order, blks, nil, nil) }()
	fixedEv := xaAirRaSortCar(reverse(alVecRef(wres, 1)))
	tiedEv := xaAirRaSortCar(reverse(alVecRef(wres, 2)))
	tied2Ev := xaAirRaSortCar(reverse(alVecRef(wres, 17)))
	croots := xaAirRaCcRoots(alVecRef(wres, 11), alVecRef(wres, 15), alVecRef(wres, 14), nv)
	hasArena := (alLen(arenaM) > 0)
	hasMs := (alLen(mustSpillM) > 0)
	ivs0 := xaAirRaIvBuildListLoop(
		vregs,
		0,
		nv,
		spans1,
		arenaM,
		mustSpillM,
		xpc,
		rng,
		hasArena,
		hasMs,
		(!(target == nil)),
		xq,
		true,
		fixedEv,
		tiedEv,
		alHead(ecp),
		alTail(ecp),
		croots,
		segs,
		tied2Ev,
		nil,
	)
	ivs := func() any {
		if alEq(ivs0, alSym("restart")) {
			return xaAirRaIvBuildListLoop(
				vregs,
				0,
				nv,
				spans1,
				arenaM,
				mustSpillM,
				xpc,
				rng,
				hasArena,
				hasMs,
				(!(target == nil)),
				xq,
				nil,
				xaAirRaEvToMap(fixedEv, alSym("first"), map[any]any{}),
				xaAirRaEvToMap(tiedEv, alSym("tied"), map[any]any{}),
				xaAirRaEvToMap(alHead(ecp), alSym("uniq"), map[any]any{}),
				xaAirRaEvToMap(alTail(ecp), alSym("uniq"), map[any]any{}),
				xaAirRaEvToMap(croots, alSym("first"), map[any]any{}),
				xaAirRaEvToMap(segs, alSym("segs"), map[any]any{}),
				xaAirRaEvToMap(tied2Ev, alSym("first"), map[any]any{}),
				nil,
			)
		} else {
			return ivs0
		}
	}()
	return []any{
		alSym("ra-ivinfo"),
		ivs,
		frList,
		spList,
		callList,
		clobList,
		aeList,
		blkSpans,
		mustSpillM,
		fclobList,
		cspList,
		alVecRef(wres, 13),
		clobMap,
	}
}

// Compatibility wrapper for `xa-air-ra-build-intervals-tgt-opt` with arena scanning enabled.
func xaAirRaBuildIntervalsTgt(mfn any, order any, liveIn any, liveOut any, singleBlkP any, target any) any {
	return xaAirRaBuildIntervalsTgtOpt(mfn, order, liveIn, liveOut, singleBlkP, target, true)
}

// Multi-block interval-construction entry point wrapping `xa-air-ra-build-intervals-core`.
func xaAirRaBuildIntervals(mfn any, order any, liveIn any, liveOut any) any {
	return xaAirRaBuildIntervalsCore(mfn, order, liveIn, liveOut, nil)
}

// Active positions of ascending ranges `rs` within [from-s, lim], ignoring cold-tail positions past `lim` for hot values.
// local
func xaAirRaRangesLenLim(rs any, fromS int64, lim int64, acc int64) int64 {
	if (rs == nil) {
		return acc
	} else {
		r := alHead(rs)
		lo0 := alHead(r)
		hi0 := alTail(r)
		if (lo0 > lim) {
			return acc
		} else if (hi0 < fromS) {
			return xaAirRaRangesLenLim(alTail(rs), fromS, lim, acc)
		} else {
			lo := func() any { if (lo0 < fromS) { return fromS }; return lo0 }()
			hi := func() any { if (hi0 > lim) { return lim }; return hi0 }()
			return xaAirRaRangesLenLim(alTail(rs), fromS, lim, alWrap((acc + alWrap((alWrap((hi - lo)) + 1)))))
		}
	}
}

// Hot active register-time of `rs` from `from-s` onward: clamps at `hot-end` for hot intervals, full length for cold ones.
func xaAirRaRangesLenHot(rs any, fromS int64, hotEnd int64) int64 {
	if ((hotEnd >= 0) && (fromS <= hotEnd)) {
		return xaAirRaRangesLenLim(rs, fromS, hotEnd, 0)
	} else {
		return xaAirRaRangesLenFrom(rs, fromS, 0)
	}
}

// Collects all unexpired occupancy records in `occ` whose live ranges intersect `rs`.
func xaAirRaLxConflicts(occ any, rs any, s int64, acc any) any {
	if (occ == nil) {
		return acc
	} else if ((alHead(alHead(occ)) >= s) && alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs))) {
		return xaAirRaLxConflicts(alTail(occ), rs, s, alCons(alHead(occ), acc))
	} else {
		return xaAirRaLxConflicts(alTail(occ), rs, s, acc)
	}
}

// Sums weight, hot active length from `s`, max span end, and `ptr`/safepoint-crossing flag across conflicts in `occ`.
// local
func xaAirRaEvictManyLoop(occ any, rs any, s int64, hotEnd int64, weightM any, wsum int64, lsum int64, mend int64, keep any) any {
	if (occ == nil) {
		return []any{wsum, lsum, mend, keep}
	} else if ((alHead(alHead(occ)) >= s) && alTruthy(xaAirRaRangesMeetP(alHead(alTail(alHead(occ))), rs))) {
		ent := alHead(occ)
		other := alTail(alTail(ent))
		w := xaAirRaIvWeight(alVecRef(other, 0), weightM)
		rl := xaAirRaRangesLenHot(alHead(alTail(ent)), s, hotEnd)
		k1 := alOr(
			keep,
			func() any {
				return alOr(
					alAnd((alLen(other) > 4), func() any { return alVecRef(other, 4) }),
					func() any {
						return (alEqual(alVecRef(other, 1), "ptr") ||
							(!(alEq(xaAirRaRepKind(alVecRef(other, 1)), alSym("raw-int")))))
					},
				)
			},
		)
		return xaAirRaEvictManyLoop(
			alTail(occ),
			rs,
			s,
			hotEnd,
			weightM,
			alWrap((wsum + w)),
			alWrap((lsum + rl)),
			xaAirRaMax2(mend, alHead(ent)),
			k1,
		)
	} else {
		return xaAirRaEvictManyLoop(alTail(occ), rs, s, hotEnd, weightM, wsum, lsum, mend, keep)
	}
}

// Multi-occupant eviction score for `occ` (only called on `'many` conflicts); returns `(density . max-end)` or nil.
func xaAirRaEvictMany(occ any, rs any, s int64, hotEnd int64, ivD int64, ivW int64, weightM any) any {
	sm := xaAirRaEvictManyLoop(occ, rs, s, hotEnd, weightM, 0, 0, -1, nil)
	ws := alVecRef(sm, 0)
	ow := xaAirRaDensityLen(ws, alVecRef(sm, 1))
	if (((ws < 100) && (ivW >= 100) && (!(alTruthy(alVecRef(sm, 3))))) || ((ws < ivW) && (ow < ivD))) {
		return alCons(ow, alVecRef(sm, 2))
	} else {
		return nil
	}
}

// Fallback step of `xa-air-ra-lx-find-evict` checking `'many` conflicts before advancing to `(cdr cands)`.
// local
func xaAirRaLxFindEvictRest(ent any, i any, cands any, active any, rs any, s any, cm any, hotEnd any, ivLen any, ivD any, ivW any, weightM any, best any, bestW any, bestEnd any) any {
	sc := func() any { if alEq(ent, alSym("many")) { return xaAirRaEvictMany(alVecRef(active, i), rs, s, hotEnd, ivD, ivW, weightM) }; return nil }()
	if ((!(sc == nil)) &&
		((best < 0) || (alHead(sc) < bestW) || ((alHead(sc) == bestW) && (alTail(sc) > bestEnd)))) {
		return xaAirRaLxFindEvict(
			alTail(cands),
			active,
			rs,
			s,
			cm,
			hotEnd,
			ivLen,
			ivD,
			ivW,
			weightM,
			i,
			alHead(sc),
			alTail(sc),
		)
	} else {
		return xaAirRaLxFindEvict(
			alTail(cands),
			active,
			rs,
			s,
			cm,
			hotEnd,
			ivLen,
			ivD,
			ivW,
			weightM,
			best,
			bestW,
			bestEnd,
		)
	}
}

// Removes all conflicting occupancy records `confs` from `loc-map` and `occ` and prepends their intervals to `spills`.
func xaAirRaLxEvictDrop(confs any, locMap any, occ any, spills any) any {
	if (confs == nil) {
		return []any{locMap, occ, spills}
	} else {
		ent := alHead(confs)
		other := alTail(alTail(ent))
		return xaAirRaLxEvictDrop(
			alTail(confs),
			alDel(locMap, alVecRef(other, 0)),
			xaAirRaOccDrop(occ, ent, nil),
			alCons(other, spills),
		)
	}
}

// Attempts to relocate an un-coalesced lone occupant of fixed register `fi` into a free caller-saved or already-used
// register (zero new callee saves); returns `(list fi ent r)` or nil.
func xaAirRaLxRelocFixed(fi int64, rs any, s int64, cx any, active any, pm any, used int64) any {
	ent := xaAirRaLxConflict(alVecRef(active, fi), rs, s, nil)
	if (!pairp(ent)) {
		return nil
	} else {
		v := alTail(alTail(ent))
		if ((alVecRef(v, 2) <= 0) ||
			(!(alVecRef(v, 6) == nil)) ||
			(!(xaAirRaIvEin(v) == nil)) ||
			(!(xaAirRaIvEout(v) == nil)) ||
			(!(xaAirRaIvCroot(v) == nil))) {
			return nil
		} else {
			code := xaAirRaLxCandCode(v, alVecRef(cx, 3))
			if (code == nil) {
				return nil
			} else {
				vc := alVecRef(alVecRef(cx, 6), code)
				vrs := alHead(alTail(ent))
				vcm := func() any { if ((code == 1) && alHas(alVecRef(cx, 13), xaAirRaIvClass(v))) { return (xaAirRaLxClobMask(v, cx) | alVecRef(alVecRef(cx, 7), 0)) }; return xaAirRaLxClobMask(v, cx) }()
				r := xaAirRaLxRelocPick(vc, fi, v, vrs, vcm, active, pm, (used | alVecRef(cx, 10)), true)
				if (r >= 0) {
					return []any{fi, ent, r}
				} else {
					return nil
				}
			}
		}
	}
}

// Runs post-scan edge-copy recoalescing when eviction did not run, using only already-used registers.
func xaAirRaLxRecoalOnly(sortedIvs any, cx any, st any) any {
	n := alLen(alVecRef(cx, 4))
	occ := xaAirRaLxRefillOcc(
		sortedIvs,
		alVecRef(st, 0),
		alVecRef(cx, 5),
		xaAirListToVec(xaAirW13bNNils(n, nil)),
	)
	lm1 := xaAirRaLxRecoalLoop(sortedIvs, cx, alVecRef(st, 0), occ, alVecRef(st, 4))
	return []any{lm1, alVecRef(st, 1), alVecRef(st, 2), alVecRef(st, 3), alVecRef(st, 4), alVecRef(st, 5)}
}

// Prepends the intervals of untried refill pairs to the remaining-spill list `rem`.
func xaAirRaLxRefillRest(pairs any, rem any) any {
	if (pairs == nil) {
		return rem
	} else {
		return xaAirRaLxRefillRest(alTail(pairs), alCons(alTail(alHead(pairs)), rem))
	}
}

