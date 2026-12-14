// [Alien pure view (go) | 190 fns, 0 structs | 0 effectful]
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

// Extract a 1..4-instruction straight-line stub body followed by `(7 tgt)`, returning `(cons body tgt)` or nil.
func xaBeX64StubBody(xs any, k any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 7) && (k > 0)) {
			return alCons(reverse(acc), nth(1, ins))
		} else if ((k >= 4) ||
			(op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 51) ||
			(op == 191) ||
			(op == 59) ||
			(op == 60) ||
			(op == 75) ||
			(op == 186)) {
			return nil
		} else {
			return xaBeX64StubBody(alTail(xs), alWrap((k + 1)), alCons(ins, acc))
		}
	}
}

// Find possible hoistable stubs before allocating the full reference and fallthrough tables.
// A stub must follow a terminator, cannot alias the next label, and ends in a local direct jump.
// local
func xaBeX64StubCandidates(xs any, prevTerm any, keepLbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := alHead(alTail(ins))
			sb := func() any { if (alTruthy(prevTerm) && alTruthy(xaBeX64PeepLocalLblP(l)) && (!(alEqual(l, keepLbl)))) { return xaBeX64StubBody(rest, 0, nil) }; return nil }()
			dst := func() any { if alTruthy(sb) { return alTail(sb) }; return nil }()
			return xaBeX64StubCandidates(
				rest,
				nil,
				keepLbl,
				func() any {
					if (alTruthy(sb) &&
						alTruthy(xaBeX64PeepLocalLblP(dst)) &&
						(!(alEqual(l, dst))) &&
						(!(alEqual(dst, keepLbl)))) {
						return alCons(alCons(l, sb), acc)
					} else {
						return acc
					}
				}(),
			)
		case 7, 8, 21, 60:
			return xaBeX64StubCandidates(rest, true, keepLbl, acc)
		default:
			return xaBeX64StubCandidates(rest, nil, keepLbl, acc)
		}
	}
}

// Select stubs with one destination predecessor and neither fallthrough nor address-taken aliases.
// Process them in source order so conflicting candidates keep the original winner.
// local
func xaBeX64StubCollect(cands any, refCnt any, fallM any, badM any, dropM any, redirM any, spliceM any, usedM any) any {
	if (cands == nil) {
		return []any{dropM, redirM, spliceM}
	} else {
		entry := alHead(cands)
		ls := alHead(entry)
		sb := alTail(entry)
		lt := alTail(sb)
		sc := alGet(refCnt, ls)
		if ((!(sc == nil)) &&
			(sc >= 1) &&
			alEqual(alGet(refCnt, lt), 1) &&
			(!(alHas(fallM, ls))) &&
			(!(alHas(badM, ls))) &&
			(!(alHas(usedM, ls))) &&
			(!(alHas(fallM, lt))) &&
			(!(alHas(badM, lt))) &&
			(!(alHas(usedM, lt)))) {
			return xaBeX64StubCollect(
				alTail(cands),
				refCnt,
				fallM,
				badM,
				alPut(dropM, ls, true),
				alPut(redirM, ls, lt),
				alPut(spliceM, lt, alHead(sb)),
				alPut(alPut(usedM, ls, true), lt, true),
			)
		} else {
			return xaBeX64StubCollect(alTail(cands), refCnt, fallM, badM, dropM, redirM, spliceM, usedM)
		}
	}
}

// Skip a dropped stub's instructions up through its terminating `(7 tgt)`.
func xaBeX64StubSkip(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 7) {
		return alTail(xs)
	} else {
		return xaBeX64StubSkip(alTail(xs))
	}
}

// Apply single-predecessor stub hoisting: drop hoisted stubs, redirect branches to `L_tgt`, and splice body at `L_tgt`.
func xaBeX64StubRewrite(xs any, dropM any, redirM any, spliceM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) && alHas(dropM, nth(1, ins))) {
			return xaBeX64StubRewrite(xaBeX64StubSkip(alTail(xs)), dropM, redirM, spliceM, acc)
		} else if ((op == 0) && alHas(spliceM, nth(1, ins))) {
			return xaBeX64StubRewrite(
				alTail(xs),
				dropM,
				redirM,
				spliceM,
				xaRevPrepend(alGet(spliceM, nth(1, ins)), alCons(ins, acc)),
			)
		} else if (((op == 5) || (op == 6)) && alHas(redirM, nth(2, ins))) {
			return xaBeX64StubRewrite(
				alTail(xs),
				dropM,
				redirM,
				spliceM,
				alCons([]any{op, nth(1, ins), alGet(redirM, nth(2, ins))}, acc),
			)
		} else if (((op == 7) || (op == 8)) && alHas(redirM, nth(1, ins))) {
			return xaBeX64StubRewrite(
				alTail(xs),
				dropM,
				redirM,
				spliceM,
				alCons([]any{op, alGet(redirM, nth(1, ins))}, acc),
			)
		} else {
			return xaBeX64StubRewrite(alTail(xs), dropM, redirM, spliceM, alCons(ins, acc))
		}
	}
}

// Collect branch/address references and the only label shapes that may need CFG cleanup.
// Keep candidate trampolines until all RIP-relative references are known, including forward ones.
// local
func xaBeX64DdbIndex(xs any, afterTerm any, allM any, addrM any, dead any, tramps any) any {
	if (xs == nil) {
		return []any{allM, addrM, dead, tramps}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := nth(1, ins)
			if alTruthy(xaBeX64PeepLocalLblP(l)) {
				next := func() any { if (rest == nil) { return nil }; return alHead(rest) }()
				dst := func() any { if (pairp(next) && (alHead(next) == 7)) { return nth(1, next) }; return nil }()
				return xaBeX64DdbIndex(
					rest,
					afterTerm,
					allM,
					addrM,
					func() any { if (alTruthy(afterTerm) && (!(alHas(allM, l)))) { return alCons(l, dead) }; return dead }(),
					func() any { if ((!(dst == nil)) && alTruthy(xaBeX64PeepLocalLblP(dst)) && (!(alEqual(l, dst)))) { return alPut(tramps, l, dst) }; return tramps }(),
				)
			} else {
				return xaBeX64DdbIndex(rest, nil, allM, addrM, dead, tramps)
			}
		case 5, 6, 7, 8, 15, 16, 17, 47:
			l := func() any { if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { return nth(2, ins) }; return nth(1, ins) }()
			locP := xaBeX64PeepLocalLblP(l)
			all1 := func() any { if (alTruthy(locP) && (!(alHas(allM, l)))) { return alPut(allM, l, true) }; return allM }()
			addr1 := func() any {
				if (alTruthy(locP) &&
					((op == 15) || (op == 16) || (op == 17) || (op == 47)) &&
					(!(alHas(addrM, l)))) {
					return alPut(addrM, l, true)
				} else {
					return addrM
				}
			}()
			dead1 := func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }()
			return xaBeX64DdbIndex(rest, ((op == 7) || (op == 8)), all1, addr1, dead1, tramps)
		case 21, 60, 75:
			return xaBeX64DdbIndex(
				rest,
				true,
				allM,
				addrM,
				func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }(),
				tramps,
			)
		case 51, 191:
			return xaBeX64DdbIndex(rest, afterTerm, allM, addrM, dead, tramps)
		default:
			return xaBeX64DdbIndex(
				rest,
				nil,
				allM,
				addrM,
				func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }(),
				tramps,
			)
		}
	}
}

// xa-be-x64-ddb-index with each referenced fixnum label of `lo..hi` marked in slot `l - lo` of `sb` (filled in place)
// instead of `all-m`, which keeps every other referenced label; returns `(list all-m addr-m dead tramps sb)`.
// local
// !unique: sb: !i64-vec
func xaBeX64DdbIndexBs(xs any, afterTerm any, allM any, sb []int64, lo int64, hi int64, addrM any, dead any, tramps any) any {
	if (xs == nil) {
		return []any{allM, addrM, dead, tramps, sb}
	} else {
		ins := alHead(xs)
		rest := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 0:
			l := nth(1, ins)
			if alTruthy(xaBeX64PeepLocalLblP(l)) {
				next := func() any { if (rest == nil) { return nil }; return alHead(rest) }()
				dst := func() any { if (pairp(next) && (alHead(next) == 7)) { return nth(1, next) }; return nil }()
				dead1 := func() any {
					if (alTruthy(afterTerm) &&
						(!(alTruthy(func() any { if (numberp(l) && (l >= lo) && (l <= hi)) { return (alVecRef(sb, alWrap((l - lo))) == 1) }; return alHas(allM, l) }())))) {
						return alCons(l, dead)
					} else {
						return dead
					}
				}()
				return xaBeX64DdbIndexBs(
					rest,
					afterTerm,
					allM,
					sb,
					lo,
					hi,
					addrM,
					dead1,
					func() any { if ((!(dst == nil)) && alTruthy(xaBeX64PeepLocalLblP(dst)) && (!(alEqual(l, dst)))) { return alPut(tramps, l, dst) }; return tramps }(),
				)
			} else {
				return xaBeX64DdbIndexBs(rest, nil, allM, sb, lo, hi, addrM, dead, tramps)
			}
		case 5, 6, 7, 8, 15, 16, 17, 47:
			l := func() any { if ((op == 5) || (op == 6) || (op == 15) || (op == 16)) { return nth(2, ins) }; return nth(1, ins) }()
			termP := ((op == 7) || (op == 8))
			dead1 := func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }()
			addrM1 := func() any { if ((op == 15) || (op == 16) || (op == 17) || (op == 47)) { return func() any { if (alTruthy(xaBeX64PeepLocalLblP(l)) && (!(alHas(addrM, l)))) { return alPut(addrM, l, true) }; return addrM }() }; return addrM }()
			if (numberp(l) && (l >= lo) && (l <= hi)) {
				return xaBeX64DdbIndexBs(
					rest,
					termP,
					allM,
					i64VecSet(sb, alWrap((l - lo)), 1),
					lo,
					hi,
					addrM1,
					dead1,
					tramps,
				)
			} else {
				return xaBeX64DdbIndexBs(
					rest,
					termP,
					func() any { if (alTruthy(xaBeX64PeepLocalLblP(l)) && (!(alHas(allM, l)))) { return alPut(allM, l, true) }; return allM }(),
					sb,
					lo,
					hi,
					addrM1,
					dead1,
					tramps,
				)
			}
		case 21, 60, 75:
			return xaBeX64DdbIndexBs(
				rest,
				true,
				allM,
				sb,
				lo,
				hi,
				addrM,
				func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }(),
				tramps,
			)
		case 51, 191:
			return xaBeX64DdbIndexBs(rest, afterTerm, allM, sb, lo, hi, addrM, dead, tramps)
		default:
			return xaBeX64DdbIndexBs(
				rest,
				nil,
				allM,
				sb,
				lo,
				hi,
				addrM,
				func() any { if (alTruthy(afterTerm) && ((dead == nil) || (!(alEq(alHead(dead), alSym("unlabeled-dead")))))) { return alCons(alSym("unlabeled-dead"), dead) }; return dead }(),
				tramps,
			)
		}
	}
}

// Marks the fixnum labels of `ks` within `lo..hi` in `sb` (the jump-table seed labels of xa-be-x64-ddb-index-bs).
// local
// !unique: sb: !i64-vec, -> !i64-vec
func xaBeX64DdbSeedBits(ks any, sb []int64, lo int64, hi int64) []int64 {
	if (ks == nil) {
		return sb
	} else if alTruthy(func() any {
		k := alHead(ks)
		return (numberp(k) && (k >= lo) && (k <= hi))
	}()) {
		return xaBeX64DdbSeedBits(alTail(ks), i64VecSet(sb, alWrap((alHead(ks) - lo)), 1), lo, hi)
	} else {
		return xaBeX64DdbSeedBits(alTail(ks), sb, lo, hi)
	}
}

// xa-be-x64-ddb-unreferenced-p over the referenced set of xa-be-x64-ddb-index-bs (`sb` for `lo..hi`, else `refs`).
func xaBeX64DdbUnreferencedBsP(candidates any, refs any, sb any, lo any, hi any) any {
	if (candidates == nil) {
		return nil
	} else if alTruthy(func() any {
		c := alHead(candidates)
		return (!(alTruthy(func() any { if (numberp(c) && (c >= lo) && (c <= hi)) { return (alVecRef(sb, alWrap((c - lo))) == 1) }; return alHas(refs, c) }())))
	}()) {
		return true
	} else {
		return xaBeX64DdbUnreferencedBsP(alTail(candidates), refs, sb, lo, hi)
	}
}

// If every candidate is referenced, no local block can trigger dead-block reachability.
// local
func xaBeX64DdbUnreferencedP(candidates any, refs any) any {
	if (candidates == nil) {
		return nil
	} else if (!(alHas(refs, alHead(candidates)))) {
		return true
	} else {
		return xaBeX64DdbUnreferencedP(alTail(candidates), refs)
	}
}

// True if any label in `lbls` is non-local or present in `root-m` (jump-table target or address-taken handler).
func xaBeX64DdbRootLblsP(lbls any, rootM any) any {
	if (lbls == nil) {
		return nil
	} else if alTruthy(func() any {
		l := nth(1, alHead(lbls))
		return ((!alTruthy(xaBeX64PeepLocalLblP(l))) || alHas(rootM, l))
	}()) {
		return true
	} else {
		return xaBeX64DdbRootLblsP(alTail(lbls), rootM)
	}
}

// Seed BFS worklist and reachable `!map` with entry block 0 plus all non-local/data-ref/address-taken root blocks,
// then run `xa-be-x64-ddb-bfs` directly to keep `reach` uniquely owned (`!map`).
// !unique: reach: !map
func xaBeX64DdbSeed(blks any, i any, nb any, rootM any, l2b any, work any, reach map[any]any) any {
	if (i >= nb) {
		return xaBeX64DdbBfs(blks, nb, l2b, work, reach)
	} else if ((i == 0) || alTruthy(xaBeX64DdbRootLblsP(alAt(alVecRef(blks, i), 1), rootM))) {
		return xaBeX64DdbSeed(blks, alWrap((i + 1)), nb, rootM, l2b, alCons(i, work), alPut(reach, i, true))
	} else {
		return xaBeX64DdbSeed(blks, alWrap((i + 1)), nb, rootM, l2b, work, reach)
	}
}

// Iterative BFS over local CFG edges computing the exact `!map` of reachable block ids.
// !unique: reach: !map
func xaBeX64DdbBfs(blks any, nb any, l2b any, work any, reach map[any]any) any {
	if (work == nil) {
		return reach
	} else {
		bid := alHead(work)
		b := alVecRef(blks, bid)
		return xaBeX64DdbBfsIns(alAt(b, 2), alAt(b, 3), alWrap((bid + 1)), blks, nb, l2b, alTail(work), reach)
	}
}

// Walks one block's reversed instructions pushing unseen local branch/jump targets onto BFS `work` and `!map` `reach`.
// local
// !unique: reach: !map
func xaBeX64DdbBfsIns(revIns any, ftP any, ftId any, blks any, nb any, l2b any, work any, reach map[any]any) any {
	if (revIns == nil) {
		if (alTruthy(ftP) && (ftId < nb) && (!(alHas(reach, ftId)))) {
			return xaBeX64DdbBfs(blks, nb, l2b, alCons(ftId, work), alPut(reach, ftId, true))
		} else {
			return xaBeX64DdbBfs(blks, nb, l2b, work, reach)
		}
	} else {
		ins := alHead(revIns)
		op := alHead(ins)
		tgt := func() any {
			if ((op == 5) || (op == 6)) {
				return nth(2, ins)
			} else if ((op == 7) || (op == 8)) {
				return nth(1, ins)
			} else {
				return nil
			}
		}()
		tbid := func() any { if (tgt == nil) { return nil }; return alGet(l2b, tgt) }()
		if ((!(tbid == nil)) && (!(alHas(reach, tbid)))) {
			return xaBeX64DdbBfsIns(
				alTail(revIns),
				ftP,
				ftId,
				blks,
				nb,
				l2b,
				alCons(tbid, work),
				alPut(reach, tbid, true),
			)
		} else {
			return xaBeX64DdbBfsIns(alTail(revIns), ftP, ftId, blks, nb, l2b, work, reach)
		}
	}
}

// Emit reachable blocks back into a flat x86-64 IR list, keeping any bare `(51)` alignment directive
// that `lv-split` separated immediately before a reachable block header.
func xaBeX64DdbEmit(blks any, i any, nb any, reach any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else if alHas(reach, i) {
		b := alVecRef(blks, i)
		__th_1 := acc
		__th_2 := xaRevPrepend(alAt(b, 1), __th_1)
		__th_3 := xaRevPrepend(reverse(alAt(b, 2)), __th_2)
		return xaBeX64DdbEmit(blks, alWrap((i + 1)), nb, reach, __th_3)
	} else if ((alWrap((i + 1)) < nb) &&
		alHas(reach, alWrap((i + 1))) &&
		alTruthy(func() any {
			b := alVecRef(blks, i)
			return ((alAt(b, 1) == nil) &&
				(alEqual(alAt(b, 2), []any{[]any{51}}) || alEqual(alAt(b, 2), []any{[]any{191}})))
		}())) {
		return xaBeX64DdbEmit(
			blks,
			alWrap((i + 1)),
			nb,
			reach,
			alCons(alHead(alAt(alVecRef(blks, i), 2)), acc),
		)
	} else {
		return xaBeX64DdbEmit(blks, alWrap((i + 1)), nb, reach, acc)
	}
}

// Exclude address-taken trampoline labels and caller-supplied roots from threading.
// local
func xaBeX64DdbPruneTramps(labels any, rootM any, tramps any) any {
	if (labels == nil) {
		return tramps
	} else {
		l := alHead(labels)
		return xaBeX64DdbPruneTramps(
			alTail(labels),
			rootM,
			func() any { if alHas(rootM, l) { return alDel(tramps, l) }; return tramps }(),
		)
	}
}

// Resolve local trampoline chain `L -> tramp-m[L] -> ...` with bounded fuel (safe on cycles).
func xaBeX64DdbResolve(lbl any, trampM any, fuel any) any {
	if ((fuel <= 0) || (!(alHas(trampM, lbl)))) {
		return lbl
	} else {
		nxt := alGet(trampM, lbl)
		if alEqual(nxt, lbl) {
			return lbl
		} else {
			return xaBeX64DdbResolve(nxt, trampM, alWrap((fuel - 1)))
		}
	}
}

// Rewrite `(5/6 cc L)` and `(7/8 L)` through `tramp-m`, returning `(cons rewritten-ir changed-p)`.
func xaBeX64DdbApplyTramps(xs any, trampM any, chg any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), chg)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alHas(trampM, nth(2, ins))) {
			nt := xaBeX64DdbResolve(nth(2, ins), trampM, 8)
			if alEqual(nt, nth(2, ins)) {
				return xaBeX64DdbApplyTramps(alTail(xs), trampM, chg, alCons(ins, acc))
			} else {
				return xaBeX64DdbApplyTramps(alTail(xs), trampM, true, alCons([]any{op, nth(1, ins), nt}, acc))
			}
		} else if (((op == 7) || (op == 8)) && alHas(trampM, nth(1, ins))) {
			nt := xaBeX64DdbResolve(nth(1, ins), trampM, 8)
			if alEqual(nt, nth(1, ins)) {
				return xaBeX64DdbApplyTramps(alTail(xs), trampM, chg, alCons(ins, acc))
			} else {
				return xaBeX64DdbApplyTramps(alTail(xs), trampM, true, alCons([]any{op, nt}, acc))
			}
		} else {
			return xaBeX64DdbApplyTramps(alTail(xs), trampM, chg, alCons(ins, acc))
		}
	}
}

// Thread empty local trampolines and remove unreachable local basic blocks (such as 0-indegree trampolines or dead
// exits left after branch folding, jump threading, shrink-wrapping, or external-tailcall rewrites) so ACR CFG
// verification sees no orphan roots and `xa-peephole-o2` leaves no dead trampoline blocks behind.
func xaBeX64DropDeadBlks(ir any, ref0 any) any {
	if (ir == nil) {
		return ir
	} else {
		r0 := func() any { if (ref0 == nil) { return map[any]any{} }; return ref0 }()
		rg := xaBeX64PeepDefLblSpan(ir, 0, 0, nil)
		bsP := ((!(rg == nil)) && (alWrap((alTail(rg) - alHead(rg))) <= 65535))
		lo := func() any { if alTruthy(bsP) { return alHead(rg) }; return 0 }()
		hi := func() any { if alTruthy(bsP) { return alTail(rg) }; return -1 }()
		idx := func() any {
			if alTruthy(bsP) {
				return xaBeX64DdbIndexBs(
					ir,
					nil,
					r0,
					xaBeX64DdbSeedBits(
						func() any { if (alLen(r0) == 0) { return nil }; return mapKeys(r0) }(),
						i64VecMake(alWrap((alWrap((hi - lo)) + 1)), 0),
						lo,
						hi,
					),
					lo,
					hi,
					r0,
					nil,
					map[any]any{},
				)
			} else {
				return xaBeX64DdbIndex(ir, nil, r0, r0, nil, map[any]any{})
			}
		}()
		tm0 := nth(3, idx)
		tm := func() any { if (alLen(tm0) == 0) { return tm0 }; return xaBeX64DdbPruneTramps(mapKeys(tm0), nth(1, idx), tm0) }()
		tr := func() any { if (alLen(tm) == 0) { return alCons(ir, nil) }; return xaBeX64DdbApplyTramps(ir, tm, nil, nil) }()
		ir1 := alHead(tr)
		if (!(alTruthy(alTail(tr)) ||
			alTruthy(func() any { if alTruthy(bsP) { return xaBeX64DdbUnreferencedBsP(nth(2, idx), nth(0, idx), nth(4, idx), lo, hi) }; return xaBeX64DdbUnreferencedP(nth(2, idx), nth(0, idx)) }()))) {
			return ir1
		} else {
			sp := xaBeX64LvSplit(ir1, nil, nil, 0, nil, nil, nil, nil, nil, map[any]any{})
			blksRaw := nth(0, sp)
			l2b := nth(1, sp)
			if (blksRaw == nil) {
				return ir1
			} else {
				blks := xaAirListToVec(blksRaw)
				nb := alLen(blks)
				reach := xaBeX64DdbSeed(blks, 0, nb, nth(1, idx), l2b, nil, map[any]any{})
				if (alLen(reach) == nb) {
					return ir1
				} else {
					return xaBeX64DdbEmit(blks, 0, nb, reach, nil)
				}
			}
		}
	}
}

// Hoist single-predecessor cold edge stubs into their unique target blocks and collapse exposed fallthrough branches.
func xaBeX64PostLvBrClean(ir any, ref0 any, coldFirst any, countedP any) any {
	keepLbl := func() any { if (pairp(coldFirst) && (alHead(coldFirst) == 0)) { return nth(1, coldFirst) }; return nil }()
	bc1 := xaBeX64BrClean(ir)
	ir1 := alHead(bc1)
	cands := func() any { if alTruthy(alTail(bc1)) { return xaBeX64StubCandidates(ir1, nil, keepLbl, nil) }; return nil }()
	ir2 := func() any {
		if (cands == nil) {
			return ir1
		} else {
			sc := xaBeX64StubScan(ir1, nil, map[any]any{}, map[any]any{}, ref0)
			col := xaBeX64StubCollect(
				cands,
				nth(0, sc),
				nth(1, sc),
				nth(2, sc),
				map[any]any{},
				map[any]any{},
				map[any]any{},
				map[any]any{},
			)
			if (alLen(nth(0, col)) == 0) {
				return ir1
			} else {
				return alHead(xaBeX64BrClean(xaBeX64StubRewrite(ir1, nth(0, col), nth(1, col), nth(2, col), nil)))
			}
		}
	}()
	return xaBeX64DropDeadBlks(
		ir2,
		func() any { if (keepLbl == nil) { return ref0 }; return alPut(func() any { if (ref0 == nil) { return map[any]any{} }; return ref0 }(), keepLbl, true) }(),
	)
}

// Mark an 8-byte aligned range `[off .. off + n - 8]` in `used-m` for dead stack-slot store analysis.
func xaBeX64DssMarkSpan(off any, n any, usedM any) any {
	if (n <= 0) {
		return usedM
	} else {
		return xaBeX64DssMarkSpan(
			alWrap((off + 8)),
			alWrap((n - 8)),
			func() any { if alHas(usedM, off) { return usedM }; return alPut(usedM, off, true) }(),
		)
	}
}

// Mark the `[rbp - 8q]` save slot of one no-heap-regs header field `q` (`2..6`, `0` = none) in `used-m`.
// local
func xaBeX64DssNhrQ(q any, usedM any) any {
	if ((q >= 2) && (q <= 6)) {
		return alPut(usedM, alWrap((0 - alWrap(alShl(q, 3)))), true)
	} else {
		return usedM
	}
}

// Mark the `r12`/`r13` save slots a `push-i` no-heap-regs header `0x5A5A5A00 | (q12 << 4) | q13` declares: on an error
// trap rt_restore_heap_regs reloads `r12`/`r13` from them, so their saves stay live after the epilogue reload is folded.
// local
func xaBeX64DssNhrMark(h any, usedM any) any {
	if (numberp(h) && ((h & -256) == 1515870720)) {
		return xaBeX64DssNhrQ((h & 15), xaBeX64DssNhrQ((alShr(h, 4) & 15), usedM))
	} else {
		return usedM
	}
}

// Scan IR for all read/address-taken `[rbp + off]` slots (including the no-heap-regs header save slots, see
// xa-be-x64-dss-nhr-mark); returns `'bail` if an unaligned negative-rbp access or an `lea` targeting the raw/tmp region
// `[safe-slot-min, gc-floor)` escapes.
func xaBeX64DssScanEx(xs any, gcFloor any, safeSlotMin any, usedM any) any {
	if (xs == nil) {
		return usedM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 20:
			return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, xaBeX64DssNhrMark(nth(1, ins), usedM))
		case 2, 38, 135, 143, 245, 261:
			if (nth(2, ins) == 5) {
				off := nth(3, ins)
				if (off < 0) {
					if (!((off & 7) == 0)) {
						return alSym("bail")
					} else {
						return xaBeX64DssScanEx(
							alTail(xs),
							gcFloor,
							safeSlotMin,
							func() any { if alHas(usedM, off) { return usedM }; return alPut(usedM, off, true) }(),
						)
					}
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 95, 114:
			if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
				if (!((nth(3, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, alPut(usedM, nth(3, ins), true))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 81, 97, 111, 126, 134, 171:
			if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
				if (!((nth(3, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(3, ins), 16, usedM))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 106, 121, 127:
			if ((nth(2, ins) == 5) && (nth(3, ins) < 0)) {
				if (!((nth(3, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(3, ins), 32, usedM))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 98, 151:
			if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
				if (!((nth(2, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(2, ins), 16, usedM))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 107, 122, 128:
			if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
				if (!((nth(2, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, xaBeX64DssMarkSpan(nth(2, ins), 32, usedM))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 39, 136, 144, 96, 115:
			if ((nth(1, ins) == 5) && (nth(2, ins) < 0)) {
				if (!((nth(2, ins) & 7) == 0)) {
					return alSym("bail")
				} else {
					return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, alPut(usedM, nth(2, ins), true))
				}
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 14:
			if ((nth(2, ins) == 5) && (nth(3, ins) < gcFloor) && (nth(3, ins) >= safeSlotMin)) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 148:
			if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 40, 42, 44, 187, 196, 197, 120, 246, 247:
			if (nth(2, ins) == 5) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 41, 43, 45, 188, 190, 248, 72, 73, 74:
			if (nth(1, ins) == 5) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 210:
			if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		case 211:
			if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
				return alSym("bail")
			} else {
				return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
			}
		default:
			return xaBeX64DssScanEx(alTail(xs), gcFloor, safeSlotMin, usedM)
		}
	}
}

// Backwards-compatible 2-argument dead-slot-store scanner (bails on any negative `lea [rbp+off]`).
func xaBeX64DssScan(xs any, usedM any) any {
	return xaBeX64DssScanEx(xs, 0, -1000000000, usedM)
}

// Drop stores `(3 5 off r)` / `(142 5 off imm)` to raw/tmp slots strictly below `gc-floor` that are never read.
func xaBeX64DssFilter(xs any, gcFloor any, safeSlotMin any, usedM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 3) || (op == 142)) &&
			(nth(1, ins) == 5) &&
			alTruthy(func() any {
				off := nth(2, ins)
				return ((off < gcFloor) && (off >= safeSlotMin) && (!(alHas(usedM, off))))
			}())) {
			return xaBeX64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, acc)
		} else {
			return xaBeX64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, alCons(ins, acc))
		}
	}
}

// Collect `nhr` `r12`/`r13` pinned save slots from op `20` (`push-i 0x5A5A5A..`) so intra-block DSE never drops them.
// local
func xaBeX64DssPinScan(xs any, pinM any) any {
	if (xs == nil) {
		return pinM
	} else {
		ins := alHead(xs)
		return xaBeX64DssPinScan(
			alTail(xs),
			func() any { if (alHead(ins) == 20) { return xaBeX64DssNhrMark(nth(1, ins), pinM) }; return pinM }(),
		)
	}
}

// Remove slots in `[off .. off + n - 8]` from `dead-m` (an intervening load of any slot in the span keeps earlier stores live).
// local
func xaBeX64DssDelSpan(off any, n any, deadM any) any {
	if (n <= 0) {
		return deadM
	} else {
		return xaBeX64DssDelSpan(
			alWrap((off + 8)),
			alWrap((n - 8)),
			func() any { if alHas(deadM, off) { return alDel(deadM, off) }; return deadM }(),
		)
	}
}

// Backward straight-line intra-block DSE over safe non-GC spill slots `[safe-slot-min, gc-floor)` (caller already
// verified via `xa-be-x64-dss-scan-ex` != `'bail` that no `rbp` address escapes or unaligned negative-rbp access exists).
// Resets `dead-m` at every control-flow/call/trap/div boundary and excludes `pin-m` (`nhr` trap-reload slots).
// local
func xaBeX64DssIntraRev(rxs any, gcFloor any, safeSlotMin any, pinM any, deadM any, acc any, chg any) any {
	if (rxs == nil) {
		return alCons(acc, chg)
	} else {
		ins := alHead(rxs)
		op := alHead(ins)
		rest := alTail(rxs)
		__xar_case_k := op
		switch __xar_case_k {
		case 3, 142:
			if (nth(1, ins) == 5) {
				off := nth(2, ins)
				if ((off < gcFloor) && (off >= safeSlotMin) && (!(alHas(pinM, off)))) {
					if alHas(deadM, off) {
						return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, acc, true)
					} else {
						return xaBeX64DssIntraRev(
							rest,
							gcFloor,
							safeSlotMin,
							pinM,
							alPut(deadM, off, true),
							alCons(ins, acc),
							chg,
						)
					}
				} else {
					return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, alCons(ins, acc), chg)
				}
			} else {
				return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, alCons(ins, acc), chg)
			}
		case 2, 38, 135, 143, 245, 261, 95, 114:
			d1 := func() any { if ((nth(2, ins) == 5) && alHas(deadM, nth(3, ins))) { return alDel(deadM, nth(3, ins)) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 81, 97, 111, 126, 134, 171:
			d1 := func() any { if (nth(2, ins) == 5) { return xaBeX64DssDelSpan(nth(3, ins), 16, deadM) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 106, 121, 127:
			d1 := func() any { if (nth(2, ins) == 5) { return xaBeX64DssDelSpan(nth(3, ins), 32, deadM) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 98, 151:
			d1 := func() any { if (nth(1, ins) == 5) { return xaBeX64DssDelSpan(nth(2, ins), 16, deadM) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 107, 122, 128:
			d1 := func() any { if (nth(1, ins) == 5) { return xaBeX64DssDelSpan(nth(2, ins), 32, deadM) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 39, 136, 144, 96, 115:
			d1 := func() any { if ((nth(1, ins) == 5) && alHas(deadM, nth(2, ins))) { return alDel(deadM, nth(2, ins)) }; return deadM }()
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, d1, alCons(ins, acc), chg)
		case 0, 5, 6, 7, 8, 9, 15, 20, 21, 51, 53, 54, 55, 59, 60, 63, 64, 65, 66, 67, 68, 71, 72, 73, 74, 75, 186, 191, 238, 243, 244:
			return xaBeX64DssIntraRev(
				rest,
				gcFloor,
				safeSlotMin,
				pinM,
				func() any { if (alLen(deadM) == 0) { return deadM }; return map[any]any{} }(),
				alCons(ins, acc),
				chg,
			)
		default:
			return xaBeX64DssIntraRev(rest, gcFloor, safeSlotMin, pinM, deadM, alCons(ins, acc), chg)
		}
	}
}

// Assigns bit indices `0..k-1` (`k <= 58`, strictly within signed 61-bit fixnum) to all safe, non-pinned, read spill slots.
// local
func xaBeX64DssSlotBits(ks any, gcFloor any, safeSlotMin any, pinM any, idx any, m any) any {
	if (ks == nil) {
		return alCons(idx, m)
	} else if (idx >= 58) {
		return alCons(-1, m)
	} else {
		off := alHead(ks)
		if ((off < gcFloor) && (off >= safeSlotMin) && (!(alHas(pinM, off)))) {
			return xaBeX64DssSlotBits(
				alTail(ks),
				gcFloor,
				safeSlotMin,
				pinM,
				alWrap((idx + 1)),
				alPut(m, off, idx),
			)
		} else {
			return xaBeX64DssSlotBits(alTail(ks), gcFloor, safeSlotMin, pinM, idx, m)
		}
	}
}

// Bitmask of tracked slots in `sm` overlapping `[off .. off + n - 8]`.
// local
func xaBeX64DssSpanMask(off any, n any, sm any, acc int64) int64 {
	if (n <= 0) {
		return acc
	} else {
		b := alGet(sm, off)
		return xaBeX64DssSpanMask(
			alWrap((off + 8)),
			alWrap((n - 8)),
			sm,
			func() any { if (b == nil) { return acc }; return (acc | alWrap(alShl(1, b))) }(),
		)
	}
}

// Bitmask of tracked spill slots READ by instruction `ins` (0 for non-rbp/non-read ops, -1 for `op 60` indirect jmp).
// local
func xaBeX64DssInsReadMask(ins any, sm any) int64 {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 2, 38, 135, 143, 245, 261, 95, 114:
		if (nth(2, ins) == 5) {
			b := alGet(sm, nth(3, ins))
			if (b == nil) {
				return 0
			} else {
				return alWrap(alShl(1, b))
			}
		} else {
			return 0
		}
	case 81, 97, 111, 126, 134, 171:
		if (nth(2, ins) == 5) {
			return xaBeX64DssSpanMask(nth(3, ins), 16, sm, 0)
		} else {
			return 0
		}
	case 106, 121, 127:
		if (nth(2, ins) == 5) {
			return xaBeX64DssSpanMask(nth(3, ins), 32, sm, 0)
		} else {
			return 0
		}
	case 98, 151:
		if (nth(1, ins) == 5) {
			return xaBeX64DssSpanMask(nth(2, ins), 16, sm, 0)
		} else {
			return 0
		}
	case 107, 122, 128:
		if (nth(1, ins) == 5) {
			return xaBeX64DssSpanMask(nth(2, ins), 32, sm, 0)
		} else {
			return 0
		}
	case 39, 136, 144, 96, 115:
		if (nth(1, ins) == 5) {
			b := alGet(sm, nth(2, ins))
			if (b == nil) {
				return 0
			} else {
				return alWrap(alShl(1, b))
			}
		} else {
			return 0
		}
	case 60:
		return -1
	default:
		return 0
	}
}

// Tracked spill-slot bit WRITTEN (killed) by `(3|142 5 off ...)`, or -1.
// local
func xaBeX64DssInsKillBit(ins any, sm any) int64 {
	op := alHead(ins)
	if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
		b := alGet(sm, nth(2, ins))
		if (b == nil) {
			return -1
		} else {
			return b
		}
	} else {
		return -1
	}
}

// Split flat MIR `xs` into basic blocks `(vec rev-insts succ-lbls fall-p)` and map `lbl -> bid`.
// local
func xaBeX64DssSplit(xs any, bid int64, curRev any, lblM any, blks any) any {
	if (xs == nil) {
		blks1 := func() any { if (curRev == nil) { return blks }; return alCons([]any{curRev, nil, nil}, blks) }()
		return alCons(xaAirListToVec(reverse(blks1)), lblM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 0) {
			blks1 := func() any { if (curRev == nil) { return blks }; return alCons([]any{curRev, nil, true}, blks) }()
			nbid := func() any { if (curRev == nil) { return bid }; return alWrap((bid + 1)) }()
			return xaBeX64DssSplit(r1, nbid, []any{ins}, alPut(lblM, nth(1, ins), nbid), blks1)
		} else if ((op == 5) || (op == 6)) {
			return xaBeX64DssSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{alCons(ins, curRev), []any{nth(2, ins)}, true}, blks),
			)
		} else if ((op == 7) || (op == 8)) {
			return xaBeX64DssSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{alCons(ins, curRev), []any{nth(1, ins)}, nil}, blks),
			)
		} else if ((op == 21) || (op == 60)) {
			return xaBeX64DssSplit(
				r1,
				alWrap((bid + 1)),
				nil,
				lblM,
				alCons([]any{alCons(ins, curRev), nil, nil}, blks),
			)
		} else {
			return xaBeX64DssSplit(r1, bid, alCons(ins, curRev), lblM, blks)
		}
	}
}

// Summarize reversed block instructions into `(cons use-mask kill-mask)` (`all-m` on indirect jmp `op 60`).
// local
func xaBeX64DssBlkUk(rins any, sm any, allM int64, u int64, k int64) any {
	if (rins == nil) {
		return alCons(u, k)
	} else {
		ins := alHead(rins)
		rm := xaBeX64DssInsReadMask(ins, sm)
		kb := xaBeX64DssInsKillBit(ins, sm)
		if (rm < 0) {
			return xaBeX64DssBlkUk(alTail(rins), sm, allM, allM, 0)
		} else if (kb >= 0) {
			bm := alWrap(alShl(1, kb))
			return xaBeX64DssBlkUk(alTail(rins), sm, allM, (u & (allM ^ bm)), (k | bm))
		} else if (!(rm == 0)) {
			return xaBeX64DssBlkUk(alTail(rins), sm, allM, (u | rm), (k & (allM ^ rm)))
		} else {
			return xaBeX64DssBlkUk(alTail(rins), sm, allM, u, k)
		}
	}
}

// Compute block summary vector `#(use kill succ-bids)` for every block `0..nb-1`.
// local
func xaBeX64DssPrep(blks []any, b int64, nb int64, lblM any, sm any, allM int64, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		bk := alVecRef(blks, b)
		uk := xaBeX64DssBlkUk(alVecRef(bk, 0), sm, allM, 0, 0)
		sb0 := func() any { if (alTruthy(alVecRef(bk, 2)) && (alWrap((b + 1)) < nb)) { return []any{alWrap((b + 1))} }; return nil }()
		sbs := xaBeX64DssMapSuccs(alVecRef(bk, 1), lblM, sb0)
		return xaBeX64DssPrep(
			blks,
			alWrap((b + 1)),
			nb,
			lblM,
			sm,
			allM,
			alCons([]any{alHead(uk), alTail(uk), sbs}, acc),
		)
	}
}

// local
func xaBeX64DssMapSuccs(lbls any, lblM any, acc any) any {
	if (lbls == nil) {
		return acc
	} else {
		id := alGet(lblM, alHead(lbls))
		return xaBeX64DssMapSuccs(
			alTail(lbls),
			lblM,
			func() any { if (id == nil) { return acc }; return alCons(id, acc) }(),
		)
	}
}

// Union live-in masks of successor block ids `sbs`.
// local
func xaBeX64DssSuccLive(sbs any, lin any, acc int64) int64 {
	if (sbs == nil) {
		return acc
	} else {
		return xaBeX64DssSuccLive(alTail(sbs), lin, (acc | alVecRef(lin, alHead(sbs))))
	}
}

// One backward liveness sweep over `nb-1..0`; returns `(cons lin chg)`.
// local
func xaBeX64DssFpSweep(sum []any, b int64, allM int64, lin any, chg any) any {
	if (b < 0) {
		return alCons(lin, chg)
	} else {
		sb := alVecRef(sum, b)
		lo := xaBeX64DssSuccLive(alVecRef(sb, 2), lin, 0)
		nv := (alVecRef(sb, 0) | (lo & (allM ^ alVecRef(sb, 1))))
		ov := alVecRef(lin, b)
		if (nv == ov) {
			return xaBeX64DssFpSweep(sum, alWrap((b - 1)), allM, lin, chg)
		} else {
			return xaBeX64DssFpSweep(sum, alWrap((b - 1)), allM, i64VecSet(lin, b, nv), true)
		}
	}
}

// Fail closed (`nil`) if backward liveness has not converged within `rounds` iterations.
// local
func xaBeX64DssFp(sum []any, nb int64, allM int64, rounds int64, lin any) any {
	if (rounds <= 0) {
		return nil
	} else {
		r := xaBeX64DssFpSweep(sum, alWrap((nb - 1)), allM, lin, nil)
		if alTruthy(alTail(r)) {
			return xaBeX64DssFp(sum, nb, allM, alWrap((rounds - 1)), alHead(r))
		} else {
			return alHead(r)
		}
	}
}

// Filter one block backward using exact `live` bitmask; returns `(cons fwd-insts chg)`.
// local
func xaBeX64DssFiltBlk(rins any, sm any, allM int64, live int64, acc any, chg any) any {
	if (rins == nil) {
		return alCons(acc, chg)
	} else {
		ins := alHead(rins)
		rm := xaBeX64DssInsReadMask(ins, sm)
		kb := xaBeX64DssInsKillBit(ins, sm)
		if (rm < 0) {
			return xaBeX64DssFiltBlk(alTail(rins), sm, allM, allM, alCons(ins, acc), chg)
		} else if (kb >= 0) {
			bm := alWrap(alShl(1, kb))
			if ((live & bm) == 0) {
				return xaBeX64DssFiltBlk(alTail(rins), sm, allM, live, acc, true)
			} else {
				return xaBeX64DssFiltBlk(alTail(rins), sm, allM, (live & (allM ^ bm)), alCons(ins, acc), chg)
			}
		} else if (!(rm == 0)) {
			return xaBeX64DssFiltBlk(alTail(rins), sm, allM, (live | rm), alCons(ins, acc), chg)
		} else {
			return xaBeX64DssFiltBlk(alTail(rins), sm, allM, live, alCons(ins, acc), chg)
		}
	}
}

// local
func xaBeX64DssRebuild(blks []any, sum []any, b int64, sm any, allM int64, lin any, acc any, chg any) any {
	if (b < 0) {
		return alCons(acc, chg)
	} else {
		lo := xaBeX64DssSuccLive(alVecRef(alVecRef(sum, b), 2), lin, 0)
		r := xaBeX64DssFiltBlk(alVecRef(alVecRef(blks, b), 0), sm, allM, lo, acc, chg)
		return xaBeX64DssRebuild(blks, sum, alWrap((b - 1)), sm, allM, lin, alHead(r), alTail(r))
	}
}

// True when any string operand of `args` is a local label defined in `lbl-m`.
// local
func xaBeX64DssArgsRefLblP(args any, lblM any) any {
	if (args == nil) {
		return nil
	} else if (stringp(alHead(args)) && alHas(lblM, alHead(args))) {
		return true
	} else {
		return xaBeX64DssArgsRefLblP(alTail(args), lblM)
	}
}

// True when any non-label/non-branch instruction in `xs` references a local label in `lbl-m`
// (e.g. `h.catch.enter` taking a handler label via `op 15` or local continuations; indirect jump tables use `op 60`)
// or updates the catch stack (`op 71` `mov gs:[208], r`).
// local
func xaBeX64DssHasAddrLblP(xs any, lblM any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 5) || (op == 6) || (op == 7) || (op == 8)) {
			return xaBeX64DssHasAddrLblP(alTail(xs), lblM)
		} else if (((op == 71) && (nth(1, ins) == 208)) ||
			(((op == 15) || (op == 16)) && alHas(lblM, nth(2, ins))) ||
			(((op == 17) || (op == 47)) && (alHas(lblM, nth(1, ins)) || alHas(lblM, nth(2, ins)))) ||
			alTruthy(xaBeX64DssArgsRefLblP(alTail(ins), lblM))) {
			return true
		} else {
			return xaBeX64DssHasAddrLblP(alTail(xs), lblM)
		}
	}
}

// Run cross-block backward spill-slot DSE when <= 58 tracked slots exist and no local label has its address taken
// (failing closed to intra-block DSE on catch handlers / jump tables / non-convergent CFGs).
// local
func xaBeX64DssCfg(ir any, gcFloor any, safeSlotMin any, usedM any, pinM any) any {
	sb := xaBeX64DssSlotBits(mapKeys(usedM), gcFloor, safeSlotMin, pinM, 0, map[any]any{})
	k := alHead(sb)
	sm := alTail(sb)
	if (k <= 0) {
		r := xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, map[any]any{}, nil, nil)
		if alTruthy(alTail(r)) {
			return alHead(r)
		} else {
			return ir
		}
	} else {
		allM := alWrap((alWrap(alShl(1, k)) - 1))
		sp := xaBeX64DssSplit(ir, 0, nil, map[any]any{}, nil)
		blks := alHead(sp)
		lblM := alTail(sp)
		nb := alLen(blks)
		if alTruthy(xaBeX64DssHasAddrLblP(ir, lblM)) {
			r := xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, map[any]any{}, nil, nil)
			if alTruthy(alTail(r)) {
				return alHead(r)
			} else {
				return ir
			}
		} else {
			sum := xaBeX64DssPrep(blks, 0, nb, lblM, sm, allM, nil)
			lin := xaBeX64DssFp(sum, nb, allM, 32, i64VecMake(nb, 0))
			if (lin == nil) {
				r := xaBeX64DssIntraRev(reverse(ir), gcFloor, safeSlotMin, pinM, map[any]any{}, nil, nil)
				if alTruthy(alTail(r)) {
					return alHead(r)
				} else {
					return ir
				}
			} else {
				res := xaBeX64DssRebuild(blks, sum, alWrap((nb - 1)), sm, allM, lin, nil, nil)
				if alTruthy(alTail(res)) {
					return alHead(res)
				} else {
					return ir
				}
			}
		}
	}
}

// Eliminate dead stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`):
// globally unread slots + cross-block backward liveness DSE (fallback: intra-block when > 58 spill slots or catch/addr label).
func xaBeX64DeadSlotStores(ir any, fr any, safeSlotMin any, hasFpGetP any) any {
	gcFloor := func() any { if alTruthy(xaBeX64FrCountedP(fr)) { return alWrap((-8 - alWrap((8 * xaBeX64FrNTot(fr))))) }; return alWrap((-8 - alWrap((8 * xaListLen(xaBeX64FrSavedRawOffs(fr)))))) }()
	if (alTruthy(hasFpGetP) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		(safeSlotMin >= gcFloor) ||
		(alWrap((0 - xaBeX64FrTotBytes(fr))) >= gcFloor)) {
		return ir
	} else {
		usedM := xaBeX64DssScanEx(ir, gcFloor, safeSlotMin, map[any]any{})
		if alEq(usedM, alSym("bail")) {
			return ir
		} else {
			ir1 := func() any { if alTruthy(xaBeX64DssAnyDeadP(ir, gcFloor, safeSlotMin, usedM)) { return xaBeX64DssFilter(ir, gcFloor, safeSlotMin, usedM, nil) }; return ir }()
			pinM := xaBeX64DssPinScan(ir1, map[any]any{})
			return xaBeX64DssCfg(ir1, gcFloor, safeSlotMin, usedM, pinM)
		}
	}
}

// True when some store of `xs` is one `xa-be-x64-dss-filter` drops (so a function without any keeps its list).
func xaBeX64DssAnyDeadP(xs any, gcFloor any, safeSlotMin any, usedM any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		op := alHead(ins)
		return alAnd(
			((op == 3) || (op == 142)),
			func() any {
				return alAnd(
					(nth(1, ins) == 5),
					func() any {
						return func() any {
							off := nth(2, ins)
							return ((off < gcFloor) && (off >= safeSlotMin) && (!(alHas(usedM, off))))
						}()
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeX64DssAnyDeadP(alTail(xs), gcFloor, safeSlotMin, usedM)
	}
}

// Drop every key `off` of `sm` whose 8-byte slot `[off, off+8)` overlaps `[d, d+w)`.
// local
func xaBeX64NtsKillOv(ks any, d any, w any, sm any) any {
	if (ks == nil) {
		return sm
	} else {
		off := alHead(ks)
		return xaBeX64NtsKillOv(
			alTail(ks),
			d,
			w,
			func() any { if ((d < alWrap((off + 8))) && (off < alWrap((d + w)))) { return alDel(sm, off) }; return sm }(),
		)
	}
}

// Prove which dedicated scratch slots in `safe-m` are never upward-exposed in any block, never aliased by an `rbp`
// escape `< gc-floor`, and never touched by narrow/FP/vector `rbp` ops. Returns the surviving slot map.
// local
func xaBeX64NtsScan(xs any, gcFloor any, safeM any, wrM any) any {
	if ((xs == nil) || (alLen(safeM) == 0)) {
		return safeM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		__xar_case_k := op
		switch __xar_case_k {
		case 0, 7, 8, 21, 60, 75:
			return xaBeX64NtsScan(r1, gcFloor, safeM, map[any]any{})
		case 1:
			if (((nth(2, ins) == 5) && (!(nth(1, ins) == 4))) || ((nth(2, ins) == 4) && (!(nth(1, ins) == 5)))) {
				return map[any]any{}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 3, 142:
			if (nth(1, ins) == 5) {
				d := nth(2, ins)
				if (((d & 7) == 0) && alHas(safeM, d)) {
					return xaBeX64NtsScan(r1, gcFloor, safeM, alPut(wrM, d, true))
				} else {
					return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), d, 8, safeM), wrM)
				}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 2:
			if (nth(2, ins) == 5) {
				d := nth(3, ins)
				if (!((d & 7) == 0)) {
					return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), d, 8, safeM), wrM)
				} else if (alHas(safeM, d) && (!(alHas(wrM, d)))) {
					return xaBeX64NtsScan(r1, gcFloor, alDel(safeM, d), wrM)
				} else {
					return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
				}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 38, 95, 114, 135, 143, 245, 261:
			if (nth(2, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3, ins), 8, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 39, 96, 115, 136, 144:
			if (nth(1, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2, ins), 8, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 81, 97, 111, 126, 134, 171:
			if (nth(2, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3, ins), 16, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 98, 151:
			if (nth(1, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2, ins), 16, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 106, 121, 127:
			if (nth(2, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(3, ins), 32, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 107, 122, 128:
			if (nth(1, ins) == 5) {
				return xaBeX64NtsScan(r1, gcFloor, xaBeX64NtsKillOv(mapKeys(safeM), nth(2, ins), 32, safeM), wrM)
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 14:
			if ((nth(2, ins) == 4) ||
				((nth(2, ins) == 5) && ((!(numberp(nth(3, ins)))) || (nth(3, ins) < gcFloor)))) {
				return map[any]any{}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 148:
			if ((nth(2, ins) == 5) || (nth(3, ins) == 5) || (nth(2, ins) == 4)) {
				return map[any]any{}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 40, 42, 44, 120, 187, 196, 197, 210, 246, 247:
			if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
				return map[any]any{}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		case 41, 43, 45, 72, 73, 74, 188, 190, 211, 248:
			if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
				return map[any]any{}
			} else {
				return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
			}
		default:
			return xaBeX64NtsScan(r1, gcFloor, safeM, wrM)
		}
	}
}

// True when `ins` is a straight-line op inside a no-op `(3 5 off r) ... (2 r 5 off)` bracket that neither writes `r`
// nor reads/writes `[rbp+off]` nor transfers control.
// local
func xaBeX64NtsMidOkP(ins any, off any, r any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 10, 13, 22, 28, 263, 50, 51, 79, 94, 95, 114, 152, 168, 191:
		return true
	case 96, 115:
		return (!(nth(1, ins) == 5))
	case 1, 4, 11, 12, 14, 15, 16, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 61, 62, 69, 70, 77, 78, 120, 135, 137, 138, 139, 141, 143, 148, 163, 183, 187, 189, 207, 245, 246, 247, 261:
		d := nth(1, ins)
		return ((!(d == r)) && (!(d == 5)))
	case 2:
		d := nth(1, ins)
		return ((!(d == r)) && (!(d == 5)) && ((!(nth(2, ins) == 5)) || (!(nth(3, ins) == off))))
	case 76, 140, 145:
		d := nth(2, ins)
		return ((!(d == r)) && (!(d == 5)))
	default:
		return nil
	}
}

// True when `[rbp+off]` (already proven non-live-in to every block) has no read before overwrite/block-end in `xs`.
// local
func xaBeX64NtsAfterDeadP(off any, xs any, fuel any) any {
	if (xs == nil) {
		return true
	} else if (fuel <= 0) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 60) || (op == 75)) {
			return true
		} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5) && (nth(2, ins) == off)) {
			return true
		} else if ((op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
			return nil
		} else {
			return xaBeX64NtsAfterDeadP(off, alTail(xs), alWrap((fuel - 1)))
		}
	}
}

// Match `(3 5 off r); M[0..16]; (2 r 5 off)` where `M` never writes `r` and `off` is dead after the reload.
// local
func xaBeX64NtsMatch(xs any, off any, r any, rem any, revMid any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return ((alHead(ins) == 2) && (nth(1, ins) == r) && (nth(2, ins) == 5) && (nth(3, ins) == off))
	}()) {
		if alTruthy(xaBeX64NtsAfterDeadP(off, alTail(xs), 64)) {
			return alCons(reverse(revMid), alTail(xs))
		} else {
			return nil
		}
	} else if ((rem <= 0) || (!(alTruthy(xaBeX64NtsMidOkP(alHead(xs), off, r))))) {
		return nil
	} else {
		return xaBeX64NtsMatch(alTail(xs), off, r, alWrap((rem - 1)), alCons(alHead(xs), revMid))
	}
}

// Bitmask of GPRs written by `ins` (used to detect whether `r` was already defined earlier in the function).
// local
func xaBeX64NtsDefBit(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 2, 4, 11, 12, 14, 15, 16, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 80, 84, 93, 120, 132, 135, 137, 138, 139, 141, 143, 148, 163, 183, 187, 189, 207, 245, 246, 247, 261:
		d := nth(1, ins)
		if (numberp(d) && (d >= 0) && (d <= 15)) {
			return alWrap(alShl(1, d))
		} else {
			return 0
		}
	case 76, 140, 145:
		d := nth(2, ins)
		if (numberp(d) && (d >= 0) && (d <= 15)) {
			return alWrap(alShl(1, d))
		} else {
			return 0
		}
	case 9, 59:
		return 1
	default:
		return 0
	}
}

// Rewrite `xs`, dropping every matched no-op temp-save/restore bracket over `safe-m` for a register `r` not yet
// defined earlier in the function (preventing fake live-on-entry reads of uninitialized caller-saved GPRs).
// local
func xaBeX64NtsRw(xs any, safeM any, defM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 3) &&
			(nth(1, ins) == 5) &&
			alHas(safeM, nth(2, ins)) &&
			(!(nth(3, ins) == 4)) &&
			(!(nth(3, ins) == 5)) &&
			((defM & alWrap(alShl(1, nth(3, ins)))) == 0)) {
			hit := xaBeX64NtsMatch(alTail(xs), nth(2, ins), nth(3, ins), 16, nil)
			if (hit == nil) {
				return xaBeX64NtsRw(alTail(xs), safeM, defM, alCons(ins, acc))
			} else {
				return xaBeX64NtsRw(alTail(hit), safeM, defM, xaRevPrepend(alHead(hit), acc))
			}
		} else {
			return xaBeX64NtsRw(alTail(xs), safeM, (defM | xaBeX64NtsDefBit(ins)), alCons(ins, acc))
		}
	}
}

// Record aligned scratch slot `off` in `m` when it lies strictly below `gc-floor` and at or above `safe-slot-min`.
// local
func xaBeX64NtsAddSlot(m any, off any, gcFloor any, safeSlotMin any) any {
	if (numberp(off) && (off < gcFloor) && (off >= safeSlotMin) && ((off & 7) == 0)) {
		return alPut(m, off, true)
	} else {
		return m
	}
}

// Eliminate post-liveness no-op scratch-slot save/restore brackets `(3 5 tmp r); M; (2 r 5 tmp)` whose body `M`
// never modifies `r` (e.g. after peephole forwarding + liveness DCE deleted all scratch writes to `r`), so dead
// uninitialized caller-saved GPRs are never falsely kept live-on-entry.
func xaBeX64DropNoopTmpsave(ir any, fr any, safeSlotMin any, hasFpGetP any) any {
	gcFloor := func() any { if alTruthy(xaBeX64FrCountedP(fr)) { return alWrap((-8 - alWrap((8 * xaBeX64FrNTot(fr))))) }; return -8 }()
	if ((ir == nil) ||
		alTruthy(hasFpGetP) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		(safeSlotMin >= gcFloor) ||
		(alWrap((0 - xaBeX64FrTotBytes(fr))) >= gcFloor)) {
		return ir
	} else {
		m0 := xaBeX64NtsAddSlot(map[any]any{}, xaBeX64FrTmp0(fr), gcFloor, safeSlotMin)
		m1 := xaBeX64NtsAddSlot(m0, xaBeX64FrTmp1(fr), gcFloor, safeSlotMin)
		m2 := xaBeX64NtsAddSlot(m1, xaBeX64FrTmp2(fr), gcFloor, safeSlotMin)
		m3 := xaBeX64NtsAddSlot(m2, xaBeX64FrTmp3(fr), gcFloor, safeSlotMin)
		if (alLen(m3) == 0) {
			return ir
		} else {
			safeM := xaBeX64NtsScan(ir, gcFloor, m3, map[any]any{})
			if (alLen(safeM) == 0) {
				return ir
			} else {
				return xaBeX64NtsRw(ir, safeM, 0, nil)
			}
		}
	}
}

// Drop every lea fact `(d . (s . disp))` of alist `lm` that defines or reads register `r`.
func xaBeX64LcseKill(lm any, r any, acc any) any {
	if (lm == nil) {
		return acc
	} else if ((alHead(alHead(lm)) == r) || (alHead(alTail(alHead(lm))) == r)) {
		return xaBeX64LcseKill(alTail(lm), r, acc)
	} else {
		return xaBeX64LcseKill(alTail(lm), r, alCons(alHead(lm), acc))
	}
}

// One pre-scan for the post-forward passes: returns `(list has-align16 lea-cse-worth jmp-targets)`, where
// lea-cse-worth is true once `n` register-based `lea d, [s + disp]` (d != s, the only shape `xa-be-x64-lea-cse`
// drops) have been seen and jmp-targets maps every label an unconditional `(7 L)` targets.
func xaBeX64LlPrescan(xs any, n any, a16 any, jm any) any {
	if (xs == nil) {
		return []any{a16, (n <= 0), jm}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 7) {
			return xaBeX64LlPrescan(alTail(xs), n, a16, alPut(jm, nth(1, ins), true))
		} else if ((op == 51) || (op == 191)) {
			return xaBeX64LlPrescan(alTail(xs), n, true, jm)
		} else if ((op == 14) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5))) {
			return xaBeX64LlPrescan(alTail(xs), alWrap((n - 1)), a16, jm)
		} else {
			return xaBeX64LlPrescan(alTail(xs), n, a16, jm)
		}
	}
}

// Forward redundant-`lea` elimination over the peepholed IR: `lea d, [s + disp]` is dropped when d already holds
// exactly s + disp (the same lea executed earlier on every path, with neither d nor s written since). Facts survive
// fallthrough-only labels and the fallthrough of a jcc, and are dropped at referenced labels, unconditional
// transfers, calls and any instruction whose GPR writes are not known exactly.
func xaBeX64LeaCse(xs any, ref any, lm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 1) || (op == 2) || (op == 4)) {
			return xaBeX64LeaCse(
				r1,
				ref,
				func() any { if (lm == nil) { return lm }; return xaBeX64LcseKill(lm, nth(1, ins), nil) }(),
				alCons(ins, acc),
			)
		} else if (op == 3) {
			return xaBeX64LeaCse(r1, ref, lm, alCons(ins, acc))
		} else if (op == 0) {
			return xaBeX64LeaCse(
				r1,
				ref,
				func() any { if (alHas(ref, nth(1, ins)) || (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))))) { return nil }; return lm }(),
				alCons(ins, acc),
			)
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 5, 6, 10, 13, 22, 28, 263, 51, 191, 91:
				return true
			default:
				return nil
			}
		}()) {
			return xaBeX64LeaCse(r1, ref, lm, alCons(ins, acc))
		} else if (op == 14) {
			d := nth(1, ins)
			b := nth(2, ins)
			disp := nth(3, ins)
			if ((!(d == b)) &&
				(!(b == 4)) &&
				(!(b == 5)) &&
				alTruthy(func() any {
					h := xaBeX64PeepAlGet(d, lm)
					return (pairp(h) && (alHead(h) == b) && alEqual(alTail(h), disp))
				}())) {
				return xaBeX64LeaCse(r1, ref, lm, acc)
			} else if ((d == b) || (b == 4) || (b == 5) || (d == 4) || (d == 5)) {
				return xaBeX64LeaCse(r1, ref, xaBeX64LcseKill(lm, d, nil), alCons(ins, acc))
			} else {
				return xaBeX64LeaCse(
					r1,
					ref,
					alCons(alCons(d, alCons(b, disp)), xaBeX64LcseKill(lm, d, nil)),
					alCons(ins, acc),
				)
			}
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 39, 41, 43, 45, 188, 190, 248, 71, 96, 98, 107, 115, 122, 128, 136, 142, 144, 150, 151:
				return true
			default:
				return nil
			}
		}()) {
			return xaBeX64LeaCse(r1, ref, lm, alCons(ins, acc))
		} else if (alTruthy(xaBeX64PeepSingleGprDefP(op)) || (op == 163)) {
			return xaBeX64LeaCse(
				r1,
				ref,
				func() any { if (lm == nil) { return lm }; return xaBeX64LcseKill(lm, nth(1, ins), nil) }(),
				alCons(ins, acc),
			)
		} else if ((op == 76) || (op == 140) || (op == 145)) {
			return xaBeX64LeaCse(
				r1,
				ref,
				func() any { if (lm == nil) { return lm }; return xaBeX64LcseKill(lm, nth(2, ins), nil) }(),
				alCons(ins, acc),
			)
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 79, 81, 82, 83, 85, 86, 87, 88, 89, 90, 92, 94, 95, 97, 99, 100, 101, 102, 105, 106, 108, 109, 110, 111, 112, 113, 114, 116, 117, 118, 119, 121, 123, 124, 125, 126, 127, 129, 130, 131, 133, 134, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
				return true
			default:
				return nil
			}
		}()) {
			return xaBeX64LeaCse(r1, ref, lm, alCons(ins, acc))
		} else {
			return xaBeX64LeaCse(r1, ref, nil, alCons(ins, acc))
		}
	}
}

// True for the condition codes `xa-be-x64-invert-cc` accepts (integer and overflow/sign flags; never parity).
func xaBeX64InvertibleCcP(cc any) any {
	return (stringp(cc) &&
		(alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "l") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "le") ||
			alEqual(cc, "g") ||
			alEqual(cc, "b") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "be") ||
			alEqual(cc, "a") ||
			alEqual(cc, "o") ||
			alEqual(cc, "no") ||
			alEqual(cc, "s") ||
			alEqual(cc, "ns")))
}

// True for straight-line ops a moved or duplicated loop test or return block may contain: anything but a label,
// branch, call, return, pause, syscall, data or alignment directive.
func xaBeX64RotPlainOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 21, 46, 47, 48, 49, 50, 51, 191, 53, 59, 60, 75, 186:
		return nil
	default:
		return true
	}
}

// Parse a loop-header test right after its label: 1..12 straight-line instructions, one `(5 cc E)` exit with an
// invertible integer cc to a local label, then the body's local label `(0 B1)`. Returns
// `(list rev-code cc E B1 rest)` (rest follows the `(0 B1)`), or nil.
func xaBeX64RotHdr(xs any, k any, acc any) any {
	if ((xs == nil) || (k > 12)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 5) &&
			(k > 0) &&
			alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) &&
			pairp(alTail(xs)) &&
			(alHead(alHead(alTail(xs))) == 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(alTail(xs))))) &&
			(!(alEqual(nth(1, alHead(alTail(xs))), nth(2, ins))))) {
			return []any{acc, nth(1, ins), nth(2, ins), nth(1, alHead(alTail(xs))), alTail(alTail(xs))}
		} else if alTruthy(xaBeX64RotPlainOpP(op)) {
			return xaBeX64RotHdr(alTail(xs), alWrap((k + 1)), alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Scan the hot remainder `xs` (stopping at `cold-first`) for the LAST unconditional back edge `(7 h)`, counting
// calls before it. Returns `(list idx calls-before)` for that jump, or nil when there is none.
func xaBeX64RotLastBack(xs any, h any, coldFirst any, i any, calls any, best any) any {
	if ((xs == nil) ||
		(pairp(coldFirst) &&
			alEq(alHead(alHead(xs)), alHead(coldFirst)) &&
			alEqual(alHead(xs), coldFirst))) {
		return best
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 7) && alEqual(nth(1, ins), h)) {
			return xaBeX64RotLastBack(alTail(xs), h, coldFirst, alWrap((i + 1)), calls, []any{i, calls})
		} else if ((op == 9) || (op == 59)) {
			return xaBeX64RotLastBack(alTail(xs), h, coldFirst, alWrap((i + 1)), alWrap((calls + 1)), best)
		} else {
			return xaBeX64RotLastBack(alTail(xs), h, coldFirst, alWrap((i + 1)), calls, best)
		}
	}
}

// Split `xs` after `n` elements, returning `(cons reversed-prefix suffix)`.
func xaBeX64RotSplit(xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return alCons(acc, xs)
	} else {
		return xaBeX64RotSplit(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// True when the last emitted instruction `(car acc)` can fall through into what follows it.
func xaBeX64RotFallsP(acc any) any {
	if (acc == nil) {
		return true
	} else {
		op := alHead(alHead(acc))
		return (!((op == 7) || (op == 8) || (op == 21) || (op == 60)))
	}
}

// Turn the reversed loop body `rev` into forward order, replacing every other latch `(7 h)` by the inverted test copy
// `test; j!cc B1; jmp E` (`rtest` is the reversed test code), so no iteration pays a jump to the bottom test plus the
// jump back.
func xaBeX64RotLatches(rev any, h any, rtest any, invCc any, b1 any, eLbl any, acc any) any {
	if (rev == nil) {
		return acc
	} else if ((alHead(alHead(rev)) == 7) && alEqual(nth(1, alHead(rev)), h)) {
		return xaBeX64RotLatches(
			alTail(rev),
			h,
			rtest,
			invCc,
			b1,
			eLbl,
			xaRevPrepend(rtest, alCons([]any{5, invCc, b1}, alCons([]any{7, eLbl}, acc))),
		)
	} else {
		return xaBeX64RotLatches(alTail(rev), h, rtest, invCc, b1, eLbl, alCons(alHead(rev), acc))
	}
}

// Rotate aligned loops of the forward-peepholed IR (before liveness) so their exit test sits at the bottom:
//   [P] (51) H: test; jcc E; B1: body; jmp H          ->  [P] [jmp H] (51) B1: body; H: test; j!cc B1; jmp E
// Every CFG edge is kept (H's exit and fallthrough edges become the inverted jcc and the explicit jmp E; the old
// fallthrough into H becomes jmp H), so the back-edge jmp disappears from every iteration and the 16-byte padding
// now follows an unconditional jump instead of executing on loop entry. Other latches `jmp H` inside the body get
// their own copy of a test of at most 6 instructions (`test; j!cc B1; jmp E`). Loops whose body (up to the last back
// edge) contains a call are not rotated and lose their alignment padding, which only costs NOPs there. Only the hot
// region (before `cold-first`) is searched for back edges. Returns `(cons ir referenced-label-map)`.
func xaBeX64RotateLoops(xs any, ref any, coldFirst any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), ref)
	} else if ((alHead(alHead(xs)) == 51) &&
		pairp(alTail(xs)) &&
		(alHead(alHead(alTail(xs))) == 0) &&
		alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(alTail(xs)))))) {
		h := nth(1, alHead(alTail(xs)))
		hdr := xaBeX64RotHdr(alTail(alTail(xs)), 0, nil)
		scanFrom := func() any { if (hdr == nil) { return alTail(alTail(xs)) }; return nth(4, hdr) }()
		lb := xaBeX64RotLastBack(scanFrom, h, coldFirst, 0, 0, nil)
		if ((!(lb == nil)) && (nth(1, lb) > 0)) {
			return xaBeX64RotateLoops(alTail(xs), ref, coldFirst, acc)
		} else if ((hdr == nil) || (lb == nil)) {
			return xaBeX64RotateLoops(alTail(xs), ref, coldFirst, alCons(alHead(xs), acc))
		} else {
			cc := nth(1, hdr)
			eLbl := nth(2, hdr)
			b1 := nth(3, hdr)
			sp := xaBeX64RotSplit(nth(4, hdr), nth(0, lb), nil)
			tail := alTail(alTail(sp))
			acc1 := func() any { if alTruthy(xaBeX64RotFallsP(acc)) { return alCons([]any{7, h}, acc) }; return acc }()
			acc2 := alCons([]any{0, b1}, alCons([]any{51}, acc1))
			inv := xaBeX64InvertCc(cc)
			body := func() any { if alTruthy(xaBeX64ListLongerP(nth(0, hdr), 6)) { return reverse(alHead(sp)) }; return xaBeX64RotLatches(alHead(sp), h, nth(0, hdr), inv, b1, eLbl, nil) }()
			moved := alCons([]any{0, h}, xaRevPrepend(nth(0, hdr), alCons([]any{5, inv, b1}, alCons([]any{7, eLbl}, tail))))
			return xaBeX64RotateLoops(xaAppendFast(body, moved), alPut(ref, b1, true), coldFirst, acc2)
		}
	} else {
		return xaBeX64RotateLoops(alTail(xs), ref, coldFirst, alCons(alHead(xs), acc))
	}
}

// True when list `xs` has more than `n` elements (stops after n + 1).
func xaBeX64ListLongerP(xs any, n any) any {
	if (xs == nil) {
		return nil
	} else if (n <= 0) {
		return true
	} else {
		return xaBeX64ListLongerP(alTail(xs), alWrap((n - 1)))
	}
}

// True when inverted loop body starting at `xs` reaches back-edge `(7 h)` within `k` ops without calls or indirect jumps.
// local
func xaBeX64TightB1P(xs any, h any, k any) any {
	if ((xs == nil) || (k <= 0)) {
		return nil
	} else if ((alHead(alHead(xs)) == 7) && alEqual(nth(1, alHead(xs)), h)) {
		return true
	} else if alTruthy(func() any {
		op := alHead(alHead(xs))
		return ((op == 9) || (op == 59) || (op == 60))
	}()) {
		return nil
	} else {
		return xaBeX64TightB1P(alTail(xs), h, alWrap((k - 1)))
	}
}

// Replace each hot back-edge `jmp H` to a collected unaligned loop header by a copy of H's test that branches back
// into the body: `H-test; j!cc B1; jmp E` (loop inversion by duplication), aligning tight `B1` bodies to 16 bytes.
func xaBeX64DupBackEdges(xs any, hdrs any, seen any, coldFirst any, inCold any, acc any, ref any) any {
	if (xs == nil) {
		return alCons(reverse(acc), ref)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		cold1 := alOr(
			inCold,
			func() any {
				return (pairp(coldFirst) && alEq(alHead(ins), alHead(coldFirst)) && alEqual(ins, coldFirst))
			},
		)
		if alTruthy(cold1) {
			return alCons(xaRevPrepend(acc, xs), ref)
		} else if ((op == 0) && alHas(hdrs, nth(1, ins))) {
			lbl := nth(1, ins)
			b1 := nth(3, alGet(hdrs, lbl))
			a32 := (pairp(acc) && (alHead(alHead(acc)) == 191))
			s0 := alPut(seen, lbl, true)
			s1 := func() any { if (alHas(s0, alSym("no-align")) || alEq(alGet(s0, b1), true)) { return s0 }; return alPut(s0, b1, alCons(func() any { if alTruthy(a32) { return alSym("b1-32") }; return alSym("b1") }(), lbl)) }()
			return xaBeX64DupBackEdges(
				alTail(xs),
				hdrs,
				s1,
				coldFirst,
				cold1,
				alCons(ins, func() any { if alTruthy(a32) { return alTail(acc) }; return acc }()),
				ref,
			)
		} else if ((op == 0) &&
			pairp(alGet(seen, nth(1, ins))) &&
			(alEq(alHead(alGet(seen, nth(1, ins))), alSym("b1")) ||
				alEq(alHead(alGet(seen, nth(1, ins))), alSym("b1-32"))) &&
			(!(pairp(acc) && ((alHead(alHead(acc)) == 51) || (alHead(alHead(acc)) == 191)))) &&
			alTruthy(xaBeX64TightB1P(alTail(xs), alTail(alGet(seen, nth(1, ins))), 64))) {
			return xaBeX64DupBackEdges(
				alTail(xs),
				hdrs,
				seen,
				coldFirst,
				cold1,
				alCons(ins, alCons(func() any { if alEq(alHead(alGet(seen, nth(1, ins))), alSym("b1-32")) { return []any{191} }; return []any{51} }(), acc)),
				ref,
			)
		} else if ((op == 7) && (!alTruthy(cold1)) && alEq(alGet(seen, nth(1, ins)), true)) {
			h := alGet(hdrs, nth(1, ins))
			b1 := nth(3, h)
			acc1 := alCons([]any{7, nth(2, h)}, alCons([]any{5, xaBeX64InvertCc(nth(1, h)), b1}, xaAppendFast(nth(0, h), acc)))
			return xaBeX64DupBackEdges(alTail(xs), hdrs, seen, coldFirst, cold1, acc1, alPut(ref, b1, true))
		} else {
			return xaBeX64DupBackEdges(alTail(xs), hdrs, seen, coldFirst, cold1, alCons(ins, acc), ref)
		}
	}
}

// One walk collecting both halves of the layout pass's label survey: `label -> (list rev-code cc E B1)` for unaligned
// loop-header candidates (a local label some `jmp` targets, per `jm`, whose block is a 1..6 instruction straight-line
// test, one invertible `jcc E`, then the body label B1) and `label -> code` for every local label whose block is a
// small return block (a local label followed by at most 4 straight-line instructions and `ret`, the `ret`
// included). Headers stop at `cold-first` (rotation never moves cold code); return
// blocks span the whole list and are collected for all local labels, not only the jmp-targeted ones, because header
// duplication grows the jump-target set with the header exits and must not pay a second traversal to see them.
// Back-edge duplication only rewrites `jmp H` edges, which `xa-be-x64-ret-body` already refuses, so no return block
// it collected here changes and none appears. Returns `(hdrs . rets)`.
// local
func xaBeX64HdrRetScan(xs any, coldFirst any, prevOp int64, inCold any, jm any, hdrs any, rets any) any {
	if (xs == nil) {
		return alCons(hdrs, rets)
	} else {
		ins := alHead(xs)
		cold1 := alOr(
			inCold,
			func() any {
				return (pairp(coldFirst) && alEq(alHead(ins), alHead(coldFirst)) && alEqual(ins, coldFirst))
			},
		)
		if ((alHead(ins) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			lbl := nth(1, ins)
			tgtP := alHas(jm, lbl)
			hdr := func() any { if (alTruthy(cold1) || (prevOp == 51) || (!alTruthy(tgtP))) { return nil }; return xaBeX64RotHdr(alTail(xs), 0, nil) }()
			body := xaBeX64RetBody(alTail(xs), 0, nil)
			return xaBeX64HdrRetScan(
				alTail(xs),
				coldFirst,
				0,
				cold1,
				jm,
				func() any { if ((!(hdr == nil)) && (!(alTruthy(xaBeX64ListLongerP(nth(0, hdr), 6))))) { return alPut(hdrs, lbl, []any{nth(0, hdr), nth(1, hdr), nth(2, hdr), nth(3, hdr)}) }; return hdrs }(),
				func() any { if (body == nil) { return rets }; return alPut(rets, lbl, body) }(),
			)
		} else {
			return xaBeX64HdrRetScan(alTail(xs), coldFirst, alHead(ins), cold1, jm, hdrs, rets)
		}
	}
}

// Keep only the surveyed return blocks whose label some `jmp` targets (per `jm`): the set xa-be-x64-dup-ret-jumps
// may copy, so no edge is lost by duplicating a block that only ends a function path.
// local
func xaBeX64RetsForTgts(ks any, rets any, jm any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		return xaBeX64RetsForTgts(
			alTail(ks),
			rets,
			jm,
			func() any { if alHas(jm, k) { return alPut(m, k, alGet(rets, k)) }; return m }(),
		)
	}
}

// Return the forward code of a return block body (up to and including `ret`, at most 4 plain instructions), or nil.
func xaBeX64RetBody(xs any, k any, acc any) any {
	if ((xs == nil) || (k > 4)) {
		return nil
	} else if (alHead(alHead(xs)) == 21) {
		return reverse(alCons(alHead(xs), acc))
	} else if alTruthy(xaBeX64RotPlainOpP(alHead(alHead(xs)))) {
		return xaBeX64RetBody(alTail(xs), alWrap((k + 1)), alCons(alHead(xs), acc))
	} else {
		return nil
	}
}

// Replace hot `jmp L` to a small return block by a copy of that block (saving the jump on every such exit).
func xaBeX64DupRetJumps(xs any, rets any, coldFirst any, inCold any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		cold1 := alOr(
			inCold,
			func() any {
				return (pairp(coldFirst) && alEq(alHead(ins), alHead(coldFirst)) && alEqual(ins, coldFirst))
			},
		)
		if alTruthy(cold1) {
			return xaRevPrepend(acc, xs)
		} else if ((alHead(ins) == 7) && alHas(rets, nth(1, ins))) {
			return xaBeX64DupRetJumps(
				alTail(xs),
				rets,
				coldFirst,
				cold1,
				xaRevPrepend(alGet(rets, nth(1, ins)), acc),
			)
		} else {
			return xaBeX64DupRetJumps(alTail(xs), rets, coldFirst, cold1, alCons(ins, acc))
		}
	}
}

// Collect local jump/address references for liveness label stripping. Global labels are never stripped.
func xaBeX64CollectRefLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 5, 6, 15, 16, 180:
			lbl := nth(2, ins)
			return xaBeX64CollectRefLbls(
				alTail(xs),
				func() any { if alTruthy(xaBeX64PeepLocalLblP(lbl)) { return alPut(m, lbl, true) }; return m }(),
			)
		case 7, 8, 17, 47:
			lbl := alHead(alTail(ins))
			return xaBeX64CollectRefLbls(
				alTail(xs),
				func() any { if alTruthy(xaBeX64PeepLocalLblP(lbl)) { return alPut(m, lbl, true) }; return m }(),
			)
		default:
			return xaBeX64CollectRefLbls(alTail(xs), m)
		}
	}
}

// Collect the labels targeted by an unconditional `(7 L)` into map `m`.
func xaBeX64JmpTgts(xs any, m any) any {
	if (xs == nil) {
		return m
	} else if (alHead(alHead(xs)) == 7) {
		return xaBeX64JmpTgts(alTail(xs), alPut(m, nth(1, alHead(xs)), true))
	} else {
		return xaBeX64JmpTgts(alTail(xs), m)
	}
}

// Add the exit label E of every collected header (`label -> (list rev-code cc E B1)`) to map `m`.
func xaBeX64HdrExits(ks any, hdrs any, m any) any {
	if (ks == nil) {
		return m
	} else {
		return xaBeX64HdrExits(alTail(ks), hdrs, alPut(m, nth(2, alGet(hdrs, alHead(ks))), true))
	}
}

// Loop layout and exit cleanup between the forward passes and liveness: rotate aligned loops, invert small unaligned
// loops by duplicating their test at each back edge, then copy small return blocks over the jumps that reach them.
// `jm0` maps the `jmp` targets of `xs`. Returns `(cons ir referenced-label-map)`; the IR is the input list itself
// (`eq`) when nothing applied.
func xaBeX64LoopLayout(xs any, ref any, coldFirst any, has51P any, jm0 any) any {
	rot := func() any { if alTruthy(has51P) { return xaBeX64RotateLoops(xs, ref, coldFirst, nil) }; return alCons(xs, ref) }()
	jm := func() any { if alTruthy(has51P) { return xaBeX64JmpTgts(alHead(rot), map[any]any{}) }; return jm0 }()
	hr := func() any { if (alLen(jm) == 0) { return alCons(jm, jm) }; return xaBeX64HdrRetScan(alHead(rot), coldFirst, 0, nil, jm, map[any]any{}, map[any]any{}) }()
	hdrs := alHead(hr)
	rets0 := alTail(hr)
	noHdr := (alLen(hdrs) == 0)
	dup := func() any {
		if alTruthy(noHdr) {
			return rot
		} else {
			return xaBeX64DupBackEdges(
				alHead(rot),
				hdrs,
				func() any {
					if ((!alTruthy(has51P)) ||
						(pairp(xs) &&
							(alHead(alHead(xs)) == 0) &&
							stringp(nth(1, alHead(xs))) &&
							alTruthy(stringEqAt(nth(1, alHead(xs)), 0, "rt_")))) {
						return alPut(map[any]any{}, alSym("no-align"), true)
					} else {
						return map[any]any{}
					}
				}(),
				coldFirst,
				nil,
				nil,
				alTail(rot),
			)
		}
	}()
	jm2 := func() any { if alTruthy(noHdr) { return jm }; return xaBeX64HdrExits(mapKeys(hdrs), hdrs, jm) }()
	rets := func() any { if (alLen(jm2) == 0) { return jm2 }; return xaBeX64RetsForTgts(mapKeys(rets0), rets0, jm2, map[any]any{}) }()
	if (alLen(rets) == 0) {
		return dup
	} else {
		return alCons(xaBeX64DupRetJumps(alHead(dup), rets, coldFirst, nil, nil), alTail(dup))
	}
}

// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) written by `ins`, or `61448` (all five) for unlisted ops.
// Returning direct calls (op 9) preserve `saved-cs` in uncounted frames (`r12`/`r13` only enter `saved-cs` in NHR).
// local
func xaBeX64FcsWriteCsMask(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 3, 5, 6, 7, 8, 9, 10, 13, 17, 18, 20, 21, 22, 28, 263, 39, 41, 43, 45, 50, 51, 52, 63, 64, 65, 66, 238, 71, 75, 79, 81, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 94, 95, 96, 97, 98, 99, 100, 101, 102, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 136, 142, 144, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 178, 179, 180, 181, 184, 185, 186, 188, 190, 191, 192, 248, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
		return 0
	case 1, 2, 4, 11, 12, 14, 15, 16, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 57, 58, 61, 62, 67, 69, 70, 77, 78, 80, 84, 93, 120, 132, 135, 137, 138, 207, 139, 141, 143, 148, 163, 177, 183, 187, 189, 245, 246, 247, 261:
		r := nth(1, ins)
		if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
			return alWrap(alShl(1, r))
		} else {
			return 0
		}
	case 76, 140, 145:
		r := nth(2, ins)
		if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
			return alWrap(alShl(1, r))
		} else {
			return 0
		}
	case 72, 73, 74:
		r := nth(3, ins)
		if ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) {
			return alWrap(alShl(1, r))
		} else {
			return 0
		}
	default:
		return 61448
	}
}

// Skip leading entry labels and match canonical uncounted prologue; returns `(list rev-prefix saves tail)` or nil.
func xaBeX64FcsSplitPro(xs any, acc any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 0) {
		return xaBeX64FcsSplitPro(alTail(xs), alCons(alHead(xs), acc))
	} else if (alEqual(alHead(xs), []any{18, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{1, 5, 4}) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alHead(alTail(alTail(xs)))) &&
		(alHead(alHead(alTail(alTail(xs)))) == 20)) {
		a1 := alCons(alHead(alTail(alTail(xs))), alCons(alHead(alTail(xs)), alCons(alHead(xs), acc)))
		r0 := alTail(alTail(alTail(xs)))
		hasSub := (pairp(r0) && pairp(alHead(r0)) && (alHead(alHead(r0)) == 12) && (nth(1, alHead(r0)) == 4))
		a2 := func() any { if alTruthy(hasSub) { return alCons(alHead(r0), a1) }; return a1 }()
		r1 := func() any { if alTruthy(hasSub) { return alTail(r0) }; return r0 }()
		return xaBeX64FcsMatchSaves(r1, map[any]any{}, nil, a2)
	} else {
		return nil
	}
}

// Match consecutive callee-saved prologue stores `(3 5 off cs)` into `(list rev-prefix saves tail)`.
// local
func xaBeX64FcsMatchSaves(xs any, seen any, saves any, acc any) any {
	if (pairp(xs) &&
		pairp(alHead(xs)) &&
		(alHead(alHead(xs)) == 3) &&
		(nth(1, alHead(xs)) == 5) &&
		(nth(2, alHead(xs)) < -8) &&
		alTruthy(func() any {
			r := nth(3, alHead(xs))
			return (((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15)) && (!(alHas(seen, r))))
		}())) {
		off := nth(2, alHead(xs))
		r := nth(3, alHead(xs))
		return xaBeX64FcsMatchSaves(
			alTail(xs),
			alPut(seen, r, true),
			alCons(alCons(off, r), saves),
			alCons(alHead(xs), acc),
		)
	} else if (saves == nil) {
		return nil
	} else {
		return []any{acc, reverse(saves), xs}
	}
}

// Walk consecutive entry `(3 5 off src)` spills, `(1 dst src)` moves, and unreferenced entry labels recording origins
// and chronological `cs-ord` (so duplicate coalescing always keeps the earliest-defined callee-saved register).
// local
func xaBeX64FcsScanEntry(xs any, refLbls any, savedCs any, savedOffs any, safeMin any, valM any, slotM any, csM any, csOrd any, acc any) any {
	if (xs == nil) {
		return []any{acc, slotM, csM, xs, reverse(csOrd)}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) && (!(alHas(refLbls, nth(1, ins))))) {
			return xaBeX64FcsScanEntry(
				alTail(xs),
				refLbls,
				savedCs,
				savedOffs,
				safeMin,
				valM,
				slotM,
				csM,
				csOrd,
				alCons(ins, acc),
			)
		} else if ((op == 3) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) < -8) &&
			(nth(2, ins) >= safeMin) &&
			(!(alHas(savedOffs, nth(2, ins)))) &&
			(!(nth(3, ins) == 4)) &&
			(!(nth(3, ins) == 5))) {
			off := nth(2, ins)
			src := nth(3, ins)
			orig := func() any { if alHas(valM, src) { return alGet(valM, src) }; return src }()
			sm1 := alPut(slotM, off, func() any { if alHas(slotM, off) { return -1 }; return orig }())
			return xaBeX64FcsScanEntry(
				alTail(xs),
				refLbls,
				savedCs,
				savedOffs,
				safeMin,
				valM,
				sm1,
				csM,
				csOrd,
				alCons(ins, acc),
			)
		} else if ((op == 1) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5))) {
			dst := nth(1, ins)
			src := nth(2, ins)
			orig := func() any { if alHas(valM, src) { return alGet(valM, src) }; return src }()
			vm1 := alPut(valM, dst, orig)
			isCs := alHas(savedCs, dst)
			cm1 := func() any { if alTruthy(isCs) { return alPut(csM, dst, func() any { if alHas(csM, dst) { return -1 }; return orig }()) }; return csM }()
			co1 := func() any { if (alTruthy(isCs) && (!(alHas(csM, dst)))) { return alCons(dst, csOrd) }; return csOrd }()
			return xaBeX64FcsScanEntry(
				alTail(xs),
				refLbls,
				savedCs,
				savedOffs,
				safeMin,
				vm1,
				slotM,
				cm1,
				co1,
				alCons(ins, acc),
			)
		} else {
			return []any{acc, slotM, csM, xs, reverse(csOrd)}
		}
	}
}

// Build initial `off -> cs` candidate map from entry spills and callee-saved moves sharing an entry origin.
// local
func xaBeX64FcsBuildCands(offs any, slotM any, csKs any, csM any, acc any) any {
	if (offs == nil) {
		return acc
	} else {
		off := alHead(offs)
		orig := alGet(slotM, off)
		hit := func() any { if (orig < 0) { return -1 }; return xaBeX64FcsFindCs(csKs, csM, orig) }()
		return xaBeX64FcsBuildCands(
			alTail(offs),
			slotM,
			csKs,
			csM,
			func() any { if (hit >= 0) { return alPut(acc, off, hit) }; return acc }(),
		)
	}
}

// Find a callee-saved register in `cs-ks` whose entry origin equals `orig`, or -1.
// local
func xaBeX64FcsFindCs(ks any, csM any, orig any) any {
	if (ks == nil) {
		return -1
	} else if (alGet(csM, alHead(ks)) == orig) {
		return alHead(ks)
	} else {
		return xaBeX64FcsFindCs(alTail(ks), csM, orig)
	}
}

// Match an epilogue restore suffix (0..6 restores matching `save-m` followed by `mov rsp,rbp; pop rbp; ret`).
// local
func xaBeX64FcsEpiTail(xs any, saveM any, n any) any {
	if (n > 6) {
		return nil
	} else if (pairp(xs) &&
		alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{19, 5}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(alHead(alTail(alTail(xs))), []any{21})) {
		return alTail(alTail(alTail(xs)))
	} else if (pairp(xs) &&
		(alHead(alHead(xs)) == 2) &&
		(nth(2, alHead(xs)) == 5) &&
		alTruthy(func() any {
			r := nth(1, alHead(xs))
			off := nth(3, alHead(xs))
			return (alHas(saveM, r) && (alGet(saveM, r) == off))
		}())) {
		return xaBeX64FcsEpiTail(alTail(xs), saveM, alWrap((n + 1)))
	} else {
		return nil
	}
}

// Drop every `off -> cs` entry in `cands` whose slot overlaps `[d, d+sz)` or whose register bit is in `wmask`.
// local
func xaBeX64FcsPrune(ks any, cands any, d any, sz any, wmask any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		off := alHead(ks)
		cs := alGet(cands, off)
		slotHit := ((!(d == nil)) && (alWrap((d + sz)) > off) && (d < alWrap((off + 8))))
		regHit := (!((wmask & alWrap(alShl(1, cs))) == 0))
		return xaBeX64FcsPrune(
			alTail(ks),
			cands,
			d,
			sz,
			wmask,
			func() any { if (alTruthy(slotHit) || alTruthy(regHit)) { return acc }; return alPut(acc, off, cs) }(),
		)
	}
}

// Validate `cands` over the entire post-entry body, dropping any candidate whose slot or callee-saved reg is written.
// local
func xaBeX64FcsValidate(xs any, cands any, saveM any) any {
	if ((xs == nil) || (alLen(cands) == 0)) {
		return cands
	} else if (!(xaBeX64FcsEpiTail(xs, saveM, 0) == nil)) {
		return xaBeX64FcsValidate(xaBeX64FcsEpiTail(xs, saveM, 0), cands, saveM)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 14) && (nth(2, ins) == 5)) {
			return map[any]any{}
		} else if ((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
			return map[any]any{}
		} else if (((op == 41) ||
				(op == 43) ||
				(op == 45) ||
				(op == 188) ||
				(op == 190) ||
				(op == 211) ||
				(op == 248)) &&
			((nth(1, ins) == 5) || (nth(2, ins) == 5))) {
			return map[any]any{}
		} else {
			stBp := alAnd(
				func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case 3, 39, 136, 144, 142, 72, 73, 74, 96, 98, 115, 151, 107, 122, 128:
						return true
					default:
						return nil
					}
				}(),
				func() any {
					return (nth(1, ins) == 5)
				},
			)
			d := func() any { if alTruthy(stBp) { return nth(2, ins) }; return nil }()
			sz := func() any {
				if (!alTruthy(stBp)) {
					return 0
				} else if ((op == 107) || (op == 122) || (op == 128)) {
					return 32
				} else if ((op == 98) || (op == 151)) {
					return 16
				} else {
					return 8
				}
			}()
			wm := xaBeX64FcsWriteCsMask(ins)
			c1 := func() any { if (alTruthy(stBp) || (!(wm == 0))) { return xaBeX64FcsPrune(mapKeys(cands), cands, d, sz, wm, map[any]any{}) }; return cands }()
			return xaBeX64FcsValidate(alTail(xs), c1, saveM)
		}
	}
}

// Rewrite `(2 dst 5 off)` reloads in `xs` to `(1 dst cs)` for each proven invariant `off -> cs` in `cands`.
// local
func xaBeX64FcsRewrite(xs any, cands any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 2) && (nth(2, ins) == 5) && alHas(cands, nth(3, ins))) {
			return xaBeX64FcsRewrite(
				alTail(xs),
				cands,
				alCons([]any{1, nth(1, ins), alGet(cands, nth(3, ins))}, acc),
			)
		} else {
			return xaBeX64FcsRewrite(alTail(xs), cands, alCons(ins, acc))
		}
	}
}

// Build maps `saved-cs` (`cs -> off`) and `saved-offs` (`off -> t`) from prologue `saves`.
func xaBeX64FcsSaveMaps(saves any, csm any, offm any) any {
	if (saves == nil) {
		return alCons(csm, offm)
	} else {
		return xaBeX64FcsSaveMaps(
			alTail(saves),
			alPut(csm, alTail(alHead(saves)), alHead(alHead(saves))),
			alPut(offm, alHead(alHead(saves)), true),
		)
	}
}

// Build `cs1 -> cs2` duplicate map for pairs of invariant entry callee-saved registers sharing the same origin.
// local
func xaBeX64FcsBuildDupCs(ks any, csM any, seen any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		cs := alHead(ks)
		orig := alGet(csM, cs)
		if (orig < 0) {
			return xaBeX64FcsBuildDupCs(alTail(ks), csM, seen, acc)
		} else if alHas(seen, orig) {
			return xaBeX64FcsBuildDupCs(alTail(ks), csM, seen, alPut(acc, cs, alGet(seen, orig)))
		} else {
			return xaBeX64FcsBuildDupCs(alTail(ks), csM, alPut(seen, orig, cs), acc)
		}
	}
}

// Substitute every register occurrence of key `cs1` -> `cs2` in `dup-m` across straight-line/body instruction `ins`.
// local
func xaBeX64FcsSubstReg(r any, dupM any) any {
	if (numberp(r) && alHas(dupM, r)) {
		return alGet(dupM, r)
	} else {
		return r
	}
}

// Substitute register operands of `ins` using `dup-m` (returns `(cons ok new-ins)`; `ok=nil` on unmodeled op).
// Passthrough ops (`0 5 6 7 8 9 20 21 50 51 52 75 150 186 191`) have zero callee-saved GPR operands per xa_ir_asm_enc;
// `18` (`push r`) and `19` (`pop r`) intentionally bail out via `else`.
// local
func xaBeX64FcsSubstIns(ins any, dupM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 20, 21, 50, 51, 52, 75, 150, 186, 191:
		return alCons(true, ins)
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 139, 189, 163:
		return alCons(true, []any{op, xaBeX64FcsSubstReg(nth(1, ins), dupM), xaBeX64FcsSubstReg(nth(2, ins), dupM)})
	case 2, 14, 38, 135, 143, 245, 261:
		return alCons(true, []any{
			op,
			xaBeX64FcsSubstReg(nth(1, ins), dupM),
			xaBeX64FcsSubstReg(nth(2, ins), dupM),
			nth(3, ins),
		})
	case 3, 39, 136, 144, 72, 73, 74:
		return alCons(true, []any{
			op,
			xaBeX64FcsSubstReg(nth(1, ins), dupM),
			nth(2, ins),
			xaBeX64FcsSubstReg(nth(3, ins), dupM),
		})
	case 4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 137, 183:
		return alCons(true, []any{op, xaBeX64FcsSubstReg(nth(1, ins), dupM), nth(2, ins)})
	case 57, 58, 61, 62, 63, 64, 65, 66, 238, 67, 138, 207, 141:
		return alCons(true, []any{op, xaBeX64FcsSubstReg(nth(1, ins), dupM)})
	case 142:
		return alCons(true, []any{op, xaBeX64FcsSubstReg(nth(1, ins), dupM), nth(2, ins), nth(3, ins)})
	case 15, 16, 70:
		return alCons(true, []any{op, xaBeX64FcsSubstReg(nth(1, ins), dupM), nth(2, ins)})
	case 17, 71:
		return alCons(true, []any{op, nth(1, ins), xaBeX64FcsSubstReg(nth(2, ins), dupM)})
	case 40, 42, 44, 120, 187, 41, 43, 45, 188, 246, 247, 248:
		a1 := xaBeX64FcsSubstReg(nth(1, ins), dupM)
		a2 := xaBeX64FcsSubstReg(nth(2, ins), dupM)
		a3 := xaBeX64FcsSubstReg(nth(3, ins), dupM)
		return alCons(true, func() any { if pairp(alTail(alTail(alTail(alTail(ins))))) { return []any{op, a1, a2, a3, nth(4, ins)} }; return []any{op, a1, a2, a3} }())
	case 148, 190:
		return alCons(true, []any{
			op,
			xaBeX64FcsSubstReg(nth(1, ins), dupM),
			xaBeX64FcsSubstReg(nth(2, ins), dupM),
			xaBeX64FcsSubstReg(nth(3, ins), dupM),
			nth(4, ins),
			nth(5, ins),
		})
	case 76, 145:
		return alCons(true, []any{
			op,
			nth(1, ins),
			xaBeX64FcsSubstReg(nth(2, ins), dupM),
			xaBeX64FcsSubstReg(nth(3, ins), dupM),
		})
	case 77:
		return alCons(true, []any{
			op,
			xaBeX64FcsSubstReg(nth(1, ins), dupM),
			xaBeX64FcsSubstReg(nth(2, ins), dupM),
			nth(3, ins),
		})
	case 140:
		return alCons(true, []any{op, nth(1, ins), xaBeX64FcsSubstReg(nth(2, ins), dupM)})
	default:
		return alCons(nil, ins)
	}
}

// Prune any `cs1 -> cs2` pair from `dup-m` where either `cs1` or `cs2` is written in `xs` (outside epilogues).
// local
func xaBeX64FcsValDup(xs any, dupM any, saveM any) any {
	if ((xs == nil) || (alLen(dupM) == 0)) {
		return dupM
	} else if (!(xaBeX64FcsEpiTail(xs, saveM, 0) == nil)) {
		return xaBeX64FcsValDup(xaBeX64FcsEpiTail(xs, saveM, 0), dupM, saveM)
	} else {
		ins := alHead(xs)
		wm := xaBeX64FcsWriteCsMask(ins)
		d1 := func() any { if (wm == 0) { return dupM }; return xaBeX64FcsPruneDup(mapKeys(dupM), dupM, wm, map[any]any{}) }()
		return xaBeX64FcsValDup(alTail(xs), d1, saveM)
	}
}

// Filter `dup-m` dropping any `cs1 -> cs2` where either `cs1` or `cs2` appears in `wmask`.
// local
func xaBeX64FcsPruneDup(ks any, dupM any, wmask any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		c1 := alHead(ks)
		c2 := alGet(dupM, c1)
		return xaBeX64FcsPruneDup(
			alTail(ks),
			dupM,
			wmask,
			func() any { if (((wmask & alWrap(alShl(1, c1))) == 0) && ((wmask & alWrap(alShl(1, c2))) == 0)) { return alPut(acc, c1, c2) }; return acc }(),
		)
	}
}

// Rewrite body `xs` substituting `dup-m` (leaving epilogues intact); returns rewritten list or nil on unmodeled op.
// local
func xaBeX64FcsRewriteDup(xs any, dupM any, saveM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (!(xaBeX64FcsEpiTail(xs, saveM, 0) == nil)) {
		et := xaBeX64FcsEpiTail(xs, saveM, 0)
		return xaBeX64FcsRewriteDup(et, dupM, saveM, xaBeX64FcsPushUntil(xs, et, acc))
	} else {
		sr := xaBeX64FcsSubstIns(alHead(xs), dupM)
		if (alHead(sr) == nil) {
			return nil
		} else {
			return xaBeX64FcsRewriteDup(alTail(xs), dupM, saveM, alCons(alTail(sr), acc))
		}
	}
}

// Push elements of `xs` onto `acc` until `eq` to `stop`.
// local
func xaBeX64FcsPushUntil(xs any, stop any, acc any) any {
	if ((xs == nil) || alEq(xs, stop)) {
		return acc
	} else {
		return xaBeX64FcsPushUntil(alTail(xs), stop, alCons(alHead(xs), acc))
	}
}

// Drop entry `(1 cs1 src)` moves in reversed post-prologue `rev-ent` for eliminated duplicate regs in `dup-m`,
// and substitute `cs1 -> cs2` in any remaining entry move/spill reading `cs1`.
// local
func xaBeX64FcsDropDupEntry(revEnt any, dupM any, acc any) any {
	if (revEnt == nil) {
		return acc
	} else {
		ins := alHead(revEnt)
		op := alHead(ins)
		if ((op == 1) && alHas(dupM, nth(1, ins))) {
			return xaBeX64FcsDropDupEntry(alTail(revEnt), dupM, acc)
		} else if (op == 1) {
			return xaBeX64FcsDropDupEntry(
				alTail(revEnt),
				dupM,
				alCons([]any{1, nth(1, ins), xaBeX64FcsSubstReg(nth(2, ins), dupM)}, acc),
			)
		} else if (op == 3) {
			return xaBeX64FcsDropDupEntry(
				alTail(revEnt),
				dupM,
				alCons([]any{3, nth(1, ins), nth(2, ins), xaBeX64FcsSubstReg(nth(3, ins), dupM)}, acc),
			)
		} else {
			return xaBeX64FcsDropDupEntry(alTail(revEnt), dupM, alCons(ins, acc))
		}
	}
}

// Forward function-invariant entry spill slots `[rbp+off]` to callee-saved registers holding the same entry value,
// and coalesce duplicate invariant entry callee-saved registers (`cs1 -> cs2`) so `trim-framed-cs` can drop `cs1`.
// Runs only on uncounted framed functions (`counted-p == nil` strictly implies `n-tot == 0`, zero GC-rooted slots per
// `xa-be-x64-build-frame-opts`) without `l.fp.get`, before forward peephole copy propagation.
func xaBeX64FwdConstSlots(irList any, refLbls any, fr any, safeSlotMin any, hasFpGetP any) any {
	if ((irList == nil) ||
		alTruthy(hasFpGetP) ||
		alTruthy(xaBeX64FrCountedP(fr)) ||
		(!(xaBeX64FrNTot(fr) == 0)) ||
		alTruthy(xaBeX64FrFramelessP(fr))) {
		return irList
	} else {
		sp := xaBeX64FcsSplitPro(irList, nil)
		if (sp == nil) {
			return irList
		} else {
			sms := xaBeX64FcsSaveMaps(nth(1, sp), map[any]any{}, map[any]any{})
			er := xaBeX64FcsScanEntry(
				nth(2, sp),
				refLbls,
				alHead(sms),
				alTail(sms),
				safeSlotMin,
				map[any]any{},
				map[any]any{},
				map[any]any{},
				nil,
				nil,
			)
			csOrd := nth(4, er)
			c0 := xaBeX64FcsBuildCands(mapKeys(nth(1, er)), nth(1, er), csOrd, nth(2, er), map[any]any{})
			c1 := func() any { if (alLen(c0) == 0) { return c0 }; return xaBeX64FcsValidate(nth(3, er), c0, alHead(sms)) }()
			b1 := func() any { if (alLen(c1) == 0) { return nth(3, er) }; return xaBeX64FcsRewrite(nth(3, er), c1, nil) }()
			d0 := xaBeX64FcsBuildDupCs(csOrd, nth(2, er), map[any]any{}, map[any]any{})
			d1 := func() any { if (alLen(d0) == 0) { return d0 }; return xaBeX64FcsValDup(b1, d0, alHead(sms)) }()
			b2 := func() any { if (alLen(d1) == 0) { return nil }; return xaBeX64FcsRewriteDup(b1, d1, alHead(sms), nil) }()
			if (!(b2 == nil)) {
				return xaRevPrepend(nth(0, sp), xaAppendFast(xaBeX64FcsDropDupEntry(nth(0, er), d1, nil), b2))
			} else if (alLen(c1) > 0) {
				return xaRevPrepend(nth(0, sp), xaRevPrepend(nth(0, er), b1))
			} else {
				return irList
			}
		}
	}
}

// True when `(0 lbl)` is followed within `fuel` call-free instructions by a backward branch to `lbl` (tight inner loop).
func xaBeX64PpTightLoopP(lbl any, xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) && alEqual(nth(2, ins), lbl)) {
			return true
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), lbl)) {
			return true
		} else if ((op == 9) || (op == 21) || (op == 59) || (op == 60)) {
			return nil
		} else {
			return xaBeX64PpTightLoopP(lbl, alTail(xs), alWrap((fuel - 1)))
		}
	}
}

// Bit contribution of a GPR read of `r` for CRF `cs -> r11` analysis: bit 0 = reads `cs`, bit 3 = reads `r11`.
// local
func xaBeX64CrfRd(r any, cs any) any {
	if (r == cs) {
		return 1
	} else if (r == 11) {
		return 8
	} else {
		return 0
	}
}

// Bit contribution of an unconditional 64-bit write of `r` (write + kill): bits 1..2 for `cs`, bits 4..5 for `r11`.
// local
func xaBeX64CrfWk(r any, cs any) any {
	if (r == cs) {
		return 6
	} else if (r == 11) {
		return 48
	} else {
		return 0
	}
}

// Bit contribution of a partial or conditional write of `r` (write, no kill): bit 1 for `cs`, bit 4 for `r11`.
// local
func xaBeX64CrfWr(r any, cs any) any {
	if (r == cs) {
		return 2
	} else if (r == 11) {
		return 16
	} else {
		return 0
	}
}

// Classify `ins` with respect to `(cs, r11)` for CRF demotion: bits 0..2 = read/write/kill `cs`,
// bits 3..5 = read/write/kill `r11`, bit 6 = returning call, or `-1` on any unmodeled or disallowed op.
// local
func xaBeX64CrfRw11(ins any, cs any, saveOff any) any {
	op := alHead(ins)
	if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == saveOff) && (nth(3, ins) == cs)) {
		return 0
	} else if ((op == 2) && (nth(1, ins) == cs) && (nth(2, ins) == 5) && (nth(3, ins) == saveOff)) {
		return 0
	} else if (alEqual(ins, []any{18, 5}) || alEqual(ins, []any{19, 5}) || (op == 20)) {
		return 0
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case 0, 5, 6, 7, 8, 21, 50, 51, 52, 75, 186, 191:
			return 0
		case 9:
			tgt := nth(1, ins)
			if alTruthy(xaBeX64NoreturnRtP(tgt)) {
				return 0
			} else if (alEqual(tgt, "rt_tail_guard") || alEqual(tgt, "rt_tail_guard_chk")) {
				return -1
			} else {
				return 112
			}
		case 27, 163:
			d := nth(1, ins)
			s := nth(2, ins)
			if (d == s) {
				return xaBeX64CrfWk(d, cs)
			} else {
				return (xaBeX64CrfWk(d, cs) | (xaBeX64CrfRd(d, cs) | xaBeX64CrfRd(s, cs)))
			}
		case 4, 15, 16:
			return xaBeX64CrfWk(nth(1, ins), cs)
		case 1, 2, 14, 38, 56, 69, 77, 135, 143, 245, 261, 189:
			return (xaBeX64CrfWk(nth(1, ins), cs) | xaBeX64CrfRd(nth(2, ins), cs))
		case 78, 139:
			return (xaBeX64CrfWr(nth(1, ins), cs) | (xaBeX64CrfRd(nth(1, ins), cs) | xaBeX64CrfRd(nth(2, ins), cs)))
		case 40, 42, 44, 120, 148, 187, 246, 247:
			return (xaBeX64CrfWk(nth(1, ins), cs) | (xaBeX64CrfRd(nth(2, ins), cs) | xaBeX64CrfRd(nth(3, ins), cs)))
		case 23, 24, 25, 26, 29, 30, 37:
			return (xaBeX64CrfWk(nth(1, ins), cs) | (xaBeX64CrfRd(nth(1, ins), cs) | xaBeX64CrfRd(nth(2, ins), cs)))
		case 11, 12, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 67, 137, 138, 207, 141, 183:
			return (xaBeX64CrfWk(nth(1, ins), cs) | xaBeX64CrfRd(nth(1, ins), cs))
		case 10, 13, 63, 64, 65, 66, 238, 142:
			return xaBeX64CrfRd(nth(1, ins), cs)
		case 22, 28, 263:
			return (xaBeX64CrfRd(nth(1, ins), cs) | xaBeX64CrfRd(nth(2, ins), cs))
		case 3, 39, 136, 144, 74:
			return (xaBeX64CrfRd(nth(1, ins), cs) | xaBeX64CrfRd(nth(3, ins), cs))
		case 41, 43, 45, 188, 190, 248:
			return (xaBeX64CrfRd(nth(1, ins), cs) | (xaBeX64CrfRd(nth(2, ins), cs) | xaBeX64CrfRd(nth(3, ins), cs)))
		case 17:
			if (nth(2, ins) == cs) {
				return -1
			} else {
				return xaBeX64CrfRd(nth(2, ins), cs)
			}
		case 72, 73:
			return (xaBeX64CrfRd(nth(1, ins), cs) | (xaBeX64CrfRd(nth(3, ins), cs) | xaBeX64CrfWk(nth(3, ins), cs)))
		case 76:
			return (xaBeX64CrfWr(nth(2, ins), cs) | (xaBeX64CrfRd(nth(2, ins), cs) | xaBeX64CrfRd(nth(3, ins), cs)))
		case 140:
			return (xaBeX64CrfWr(nth(2, ins), cs) | xaBeX64CrfRd(nth(2, ins), cs))
		case 145:
			return (xaBeX64CrfWk(nth(2, ins), cs) | xaBeX64CrfRd(nth(3, ins), cs))
		default:
			return -1
		}
	}
}

// Build `lbl -> index` map for instruction vector `v`; returns nil if any label is duplicated.
// local
func xaBeX64CrfLblIdx(v any, i any, n any, lblM any) any {
	if (i >= n) {
		return lblM
	} else {
		ins := alVecRef(v, i)
		if (alHead(ins) == 0) {
			lbl := nth(1, ins)
			if alHas(lblM, lbl) {
				return nil
			} else {
				return xaBeX64CrfLblIdx(v, alWrap((i + 1)), n, alPut(lblM, lbl, i))
			}
		} else {
			return xaBeX64CrfLblIdx(v, alWrap((i + 1)), n, lblM)
		}
	}
}

// Populate per-instruction `(cs, r11)` rw masks in `rw`; returns nil on any unmodeled op or same-ins `cs`+`r11` touch.
// local
// !unique: rw: !i64-vec
func xaBeX64CrfFillRw(v any, i any, n any, cs any, saveOff any, rw []int64) any {
	if (i >= n) {
		return rw
	} else {
		m := xaBeX64CrfRw11(alVecRef(v, i), cs, saveOff)
		if ((m < 0) || ((!((m & 7) == 0)) && (!((m & 56) == 0)))) {
			return nil
		} else {
			return xaBeX64CrfFillRw(v, alWrap((i + 1)), n, cs, saveOff, i64VecSet(rw, i, m))
		}
	}
}

// Compute 2-bit live-out mask `(bit0=cs, bit1=r11)` after instruction `i` in `v`, or `-1` on invalid control flow.
// local
func xaBeX64CrfLiveOut(v any, i any, n any, lblM any, liveIn any) any {
	ins := alVecRef(v, i)
	op := alHead(ins)
	next := alWrap((i + 1))
	if (op == 21) {
		return 0
	} else if ((op == 9) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
		return 0
	} else if ((op == 7) || (op == 8)) {
		tgt := nth(1, ins)
		if alHas(lblM, tgt) {
			return alVecRef(liveIn, alGet(lblM, tgt))
		} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
			return 0
		} else {
			return -1
		}
	} else if ((op == 5) || (op == 6)) {
		tgt := nth(2, ins)
		tIn := func() any {
			if alHas(lblM, tgt) {
				return alVecRef(liveIn, alGet(lblM, tgt))
			} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
				return 0
			} else {
				return -1
			}
		}()
		if ((tIn < 0) || (next >= n)) {
			return -1
		} else {
			return (alVecRef(liveIn, next) | tIn)
		}
	} else if (next < n) {
		return alVecRef(liveIn, next)
	} else if (op == 75) {
		return 0
	} else {
		return -1
	}
}

// Backward fixed-point liveness sweep for `(cs, r11)` across `v[n-1..0]`; returns converged `live-in` or nil.
// local
// !unique: liveIn: !i64-vec
func xaBeX64CrfLvSweep(v any, i any, n any, lblM any, rw any, liveIn []int64, iter any, chg any) any {
	if (i < 0) {
		if (!alTruthy(chg)) {
			return liveIn
		} else if (iter >= alWrap((n + 4))) {
			return nil
		} else {
			return xaBeX64CrfLvSweep(v, alWrap((n - 1)), n, lblM, rw, liveIn, alWrap((iter + 1)), nil)
		}
	} else {
		ins := alVecRef(v, i)
		op := alHead(ins)
		next := alWrap((i + 1))
		out := func() any {
			if (op == 21) {
				return 0
			} else if ((op == 9) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				return 0
			} else if ((op == 7) || (op == 8)) {
				tgt := nth(1, ins)
				if alHas(lblM, tgt) {
					return alVecRef(liveIn, alGet(lblM, tgt))
				} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
					return 0
				} else {
					return -1
				}
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				tIn := func() any {
					if alHas(lblM, tgt) {
						return alVecRef(liveIn, alGet(lblM, tgt))
					} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
						return 0
					} else {
						return -1
					}
				}()
				if ((tIn < 0) || (next >= n)) {
					return -1
				} else {
					return (alVecRef(liveIn, next) | tIn)
				}
			} else if (next < n) {
				return alVecRef(liveIn, next)
			} else if (op == 75) {
				return 0
			} else {
				return -1
			}
		}()
		if (out < 0) {
			return nil
		} else {
			m := alVecRef(rw, i)
			rd := (func() any { if (!((m & 1) == 0)) { return 1 }; return 0 }() | func() any { if (!((m & 8) == 0)) { return 2 }; return 0 }())
			kl := (func() any { if (!((m & 4) == 0)) { return 1 }; return 0 }() | func() any { if (!((m & 32) == 0)) { return 2 }; return 0 }())
			nin := ((out & (kl ^ 3)) | rd)
			old := alVecRef(liveIn, i)
			if (nin == old) {
				return xaBeX64CrfLvSweep(v, alWrap((i - 1)), n, lblM, rw, liveIn, iter, chg)
			} else {
				return xaBeX64CrfLvSweep(v, alWrap((i - 1)), n, lblM, rw, i64VecSet(liveIn, i, nin), iter, true)
			}
		}
	}
}

// Verify zero interference between `cs` and `r11` (and zero returning calls with `cs` live-out) across `v[i..n)`.
// local
func xaBeX64CrfNoConflictP(v any, i any, n any, lblM any, rw any, liveIn any) any {
	if (i >= n) {
		return true
	} else {
		in := alVecRef(liveIn, i)
		out := xaBeX64CrfLiveOut(v, i, n, lblM, liveIn)
		m := alVecRef(rw, i)
		if ((out < 0) ||
			(in == 3) ||
			(out == 3) ||
			((!((m & 2) == 0)) && (!((out & 2) == 0))) ||
			((!((m & 16) == 0)) && (!((out & 1) == 0))) ||
			((!((m & 64) == 0)) && (!((out & 1) == 0)))) {
			return nil
		} else {
			return xaBeX64CrfNoConflictP(v, alWrap((i + 1)), n, lblM, rw, liveIn)
		}
	}
}

// Rewrite every body occurrence of `cs` to `r11` (11), keeping prologue save `(3 5 save-off cs)`, epilogue restore
// `(2 cs 5 save-off)`, and frame push/pop `(18 5)` / `(19 5)` intact for `xa-be-x64-crf-rewrite`.
// local
func xaBeX64CrfSubstAll(xs any, cs any, saveOff any, dupM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == saveOff) && (nth(3, ins) == cs)) ||
			((op == 2) && (nth(1, ins) == cs) && (nth(2, ins) == 5) && (nth(3, ins) == saveOff)) ||
			alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{19, 5})) {
			return xaBeX64CrfSubstAll(alTail(xs), cs, saveOff, dupM, alCons(ins, acc))
		} else {
			sr := xaBeX64FcsSubstIns(ins, dupM)
			if alTruthy(alHead(sr)) {
				return xaBeX64CrfSubstAll(alTail(xs), cs, saveOff, dupM, alCons(alTail(sr), acc))
			} else {
				return nil
			}
		}
	}
}

// True when RFLAGS is dead (overwritten before any flag-reading op) in straight-line `xs` (up to `fuel` ops).
func xaBeX64PpFlagsDeadP(xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 9) ||
			(op == 21) ||
			(op == 10) ||
			(op == 11) ||
			(op == 12) ||
			(op == 13) ||
			(op == 22) ||
			(op == 23) ||
			(op == 24) ||
			(op == 25) ||
			(op == 26) ||
			(op == 27) ||
			(op == 28) ||
			(op == 31) ||
			(op == 32) ||
			(op == 33) ||
			(op == 163)) {
			return true
		} else if ((op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 76) ||
			(op == 140) ||
			(op == 29) ||
			(op == 30) ||
			(op == 263)) {
			return nil
		} else if ((op == 0) ||
			(op == 1) ||
			(op == 2) ||
			(op == 3) ||
			(op == 4) ||
			(op == 14) ||
			(op == 38) ||
			(op == 39) ||
			(op == 40) ||
			(op == 41) ||
			(op == 42) ||
			(op == 43) ||
			(op == 44) ||
			(op == 45) ||
			(op == 51) ||
			(op == 186) ||
			(op == 191) ||
			(op == 135) ||
			(op == 136) ||
			(op == 137) ||
			(op == 142) ||
			(op == 143) ||
			(op == 144) ||
			(op == 148) ||
			(op == 183) ||
			(op == 187) ||
			(op == 188) ||
			(op == 245) ||
			(op == 246) ||
			(op == 247) ||
			(op == 248) ||
			(op == 261)) {
			return xaBeX64PpFlagsDeadP(alTail(xs), alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Scan a framed `no-tc`+`noguard` body collecting callee-saved regs referenced outside exact save/restore slots.
// local
func xaBeX64FramedUsedCs(xs any, saveM any, used any) any {
	if (xs == nil) {
		return used
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 2) &&
			(nth(2, ins) == 5) &&
			alHas(saveM, nth(1, ins)) &&
			(alGet(saveM, nth(1, ins)) == nth(3, ins))) {
			return xaBeX64FramedUsedCs(alTail(xs), saveM, used)
		} else if (alEqual(ins, []any{1, 4, 5}) || alEqual(ins, []any{19, 5}) || alEqual(ins, []any{18, 5})) {
			return xaBeX64FramedUsedCs(alTail(xs), saveM, used)
		} else {
			return xaBeX64FramedUsedCs(alTail(xs), saveM, (used | xaBeX64CrfInsCsMask(ins)))
		}
	}
}

// Rewrite a callee-saved reg `cs` to `r11` (11) across `xs` when exact CFG liveness proves `cs` is never live on
// entry, never live across a returning call, and never interferes with `r11`. Returns rewritten `xs` or nil.
// local
func xaBeX64CrfDemoteOne(xs any, cs any, saveOff any, _ltM any, _acc any) any {
	v := xaAirListToVec(xs)
	n := alLen(v)
	lblM := func() any { if (n <= 0) { return nil }; return xaBeX64CrfLblIdx(v, 0, n, map[any]any{}) }()
	rw := func() any { if (lblM == nil) { return nil }; return xaBeX64CrfFillRw(v, 0, n, cs, saveOff, i64VecMake(n, 0)) }()
	liveIn := func() any { if (rw == nil) { return nil }; return xaBeX64CrfLvSweep(v, alWrap((n - 1)), n, lblM, rw, i64VecMake(n, 0), 0, nil) }()
	if ((!(liveIn == nil)) &&
		(alVecRef(liveIn, 0) == 0) &&
		alTruthy(xaBeX64CrfNoConflictP(v, 0, n, lblM, rw, liveIn))) {
		return xaBeX64CrfSubstAll(xs, cs, saveOff, alPut(map[any]any{}, cs, 11), nil)
	} else {
		return nil
	}
}

// Try to demote each callee-saved reg in `kept` to `r11` (eliminating `push`/`pop`); returns `(cons new-ir new-kept)`.
func xaBeX64CrfDemoteLoop(ir any, kept any, ltM any, accKept any) any {
	if (kept == nil) {
		return alCons(ir, reverse(accKept))
	} else {
		sv := alHead(kept)
		dem := xaBeX64CrfDemoteOne(ir, alTail(sv), alHead(sv), ltM, nil)
		if (dem == nil) {
			return xaBeX64CrfDemoteLoop(ir, alTail(kept), ltM, alCons(sv, accKept))
		} else {
			return xaBeX64CrfDemoteLoop(dem, alTail(kept), ltM, accKept)
		}
	}
}

// Drop unused callee-saved saves/restores from a framed `no-tc`+`noguard` function and update its `(20 hdr)` tag.
// local
func xaBeX64FramedStripCs(xs any, dropM any, newHdr any, donePro any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((!alTruthy(donePro)) && (op == 20)) {
			return xaBeX64FramedStripCs(alTail(xs), dropM, newHdr, true, alCons([]any{20, newHdr}, acc))
		} else if ((op == 3) &&
			(nth(1, ins) == 5) &&
			alHas(dropM, nth(3, ins)) &&
			(alGet(dropM, nth(3, ins)) == nth(2, ins))) {
			return xaBeX64FramedStripCs(alTail(xs), dropM, newHdr, donePro, acc)
		} else if ((op == 2) &&
			(nth(2, ins) == 5) &&
			alHas(dropM, nth(1, ins)) &&
			(alGet(dropM, nth(1, ins)) == nth(3, ins))) {
			return xaBeX64FramedStripCs(alTail(xs), dropM, newHdr, donePro, acc)
		} else {
			return xaBeX64FramedStripCs(alTail(xs), dropM, newHdr, donePro, alCons(ins, acc))
		}
	}
}

// Build `cs -> off` map for unused saves (absent from `used-cs`) and `kept` `(reg-name . off)` pairs for hdr tag.
// Names all 5 callee-saved GPRs (`rbx`, `r12`..`r15`) and returns nil if any kept register or `r12`/`r13` slot is unsupported.
// local
func xaBeX64FramedSplitCs(saves any, usedCs any, dropM any, kept any) any {
	if (saves == nil) {
		return alCons(dropM, reverse(kept))
	} else {
		sv := alHead(saves)
		off := alHead(sv)
		r := alTail(sv)
		if ((usedCs & alWrap(alShl(1, r))) == 0) {
			return xaBeX64FramedSplitCs(alTail(saves), usedCs, alPut(dropM, r, off), kept)
		} else {
			rn := func() any {
				if (r == 3) {
					return "rbx"
				} else if (r == 12) {
					return "r12"
				} else if (r == 13) {
					return "r13"
				} else if (r == 14) {
					return "r14"
				} else if (r == 15) {
					return "r15"
				} else {
					return nil
				}
			}()
			q := alShr(alWrap((0 - off)), 3)
			if ((rn == nil) || (((r == 12) || (r == 13)) && ((!((off & 7) == 0)) || (q < 2) || (q > 6)))) {
				return nil
			} else {
				return xaBeX64FramedSplitCs(alTail(saves), usedCs, dropM, alCons(alCons(rn, off), kept))
			}
		}
	}
}

// Trim unused callee-saved saves/restores in a framed `no-tc`+`noguard` function (when `crf` could not fire).
func xaBeX64TrimFramedCs(ir any) any {
	sp := xaBeX64FcsSplitPro(ir, nil)
	if (sp == nil) {
		return ir
	} else {
		saves := nth(1, sp)
		sm := alHead(xaBeX64FcsSaveMaps(saves, map[any]any{}, map[any]any{}))
		used := xaBeX64FramedUsedCs(nth(2, sp), sm, 0)
		sd := xaBeX64FramedSplitCs(saves, used, map[any]any{}, nil)
		if ((sd == nil) || (alLen(alHead(sd)) == 0)) {
			return ir
		} else {
			return xaBeX64FramedStripCs(ir, alHead(sd), xaBeX64NhrHdrTag(alTail(sd)), nil, nil)
		}
	}
}

// True when GPR `r` (non-callee-saved caller reg) is dead at label `lbl`: the target returns a constant
// (`mov r0, imm` / `xor r0, r0`) after optional callee-saved pops (`19`), `add rsp` (`11 4`), or rbp epilogue.
func xaBeX64PpDeadAtLblP(r any, lbl any, ltM any, singleRetP any) any {
	tail := alGet(ltM, lbl)
	if ((tail == nil) ||
		(r == 3) ||
		(r == 4) ||
		(r == 5) ||
		(r == 12) ||
		(r == 13) ||
		(r == 14) ||
		(r == 15)) {
		return nil
	} else {
		return xaBeX64PpConstRetP(r, tail, 12, singleRetP)
	}
}

// True when GPR `r` is a caller-saved scratch register never used as a SysV argument (only rax=0, r10=10, r11=11).
// local
func xaBeX64PpNonArgP(r any) any {
	return ((r == 0) || (r == 10) || (r == 11))
}

// Walk up to `fuel` instructions at a target checking that `r` is never read before `ret` or an overwrite of `r`.
func xaBeX64PpConstRetP(r any, xs any, fuel int64, singleRetP any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 21) {
			if alTruthy(singleRetP) {
				return (!(r == 0))
			} else {
				return ((r == 10) || (r == 11))
			}
		} else if (((op == 7) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
			return xaBeX64PpNonArgP(r)
		} else if ((op == 4) && (alHead(alTail(ins)) == r)) {
			return true
		} else if (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == r) && (nth(2, ins) == r)) {
			return true
		} else if ((op == 4) || (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == nth(2, ins)))) {
			return xaBeX64PpConstRetP(r, alTail(xs), alWrap((fuel - 1)), singleRetP)
		} else if ((op == 2) && (nth(2, ins) == 5) && (!(alHead(alTail(ins)) == r))) {
			return xaBeX64PpConstRetP(r, alTail(xs), alWrap((fuel - 1)), singleRetP)
		} else if ((op == 33) && (!(alHead(alTail(ins)) == r))) {
			return xaBeX64PpConstRetP(r, alTail(xs), alWrap((fuel - 1)), singleRetP)
		} else if ((op == 190) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r)) && (!(nth(3, ins) == r))) {
			return xaBeX64PpConstRetP(r, alTail(xs), alWrap((fuel - 1)), singleRetP)
		} else if (alEqual(ins, []any{1, 4, 5}) || (op == 19) || ((op == 11) && (alHead(alTail(ins)) == 4))) {
			return xaBeX64PpConstRetP(r, alTail(xs), alWrap((fuel - 1)), singleRetP)
		} else {
			return nil
		}
	}
}

// True when the first non-label instruction at label `lbl` in `lt-m` immediately overwrites GPR `a` without reading it.
func xaBeX64PpLblOverwritesP(a any, lbl any, ltM any) any {
	return xaBeX64PpFirstOwP(a, alGet(ltM, lbl), 4)
}

// Walk up to `fuel` leading labels/NOPs checking if the first real instruction overwrites `a` without reading `a`.
// Single-base `[base+disp]` ops (`2, 14, 135`) check `base=(nth 2)`; indexed ops (`40, 42, 44, 120, 148, 187`) check both `base` and `idx`.
// local
func xaBeX64PpFirstOwP(a any, xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 51) || (op == 191)) {
			return xaBeX64PpFirstOwP(a, alTail(xs), alWrap((fuel - 1)))
		} else if ((op == 4) && (alHead(alTail(ins)) == a)) {
			return true
		} else if (((op == 27) || (op == 163)) && (alHead(alTail(ins)) == a) && (nth(2, ins) == a)) {
			return true
		} else if (((op == 1) ||
				(op == 2) ||
				(op == 14) ||
				(op == 38) ||
				(op == 135) ||
				(op == 143) ||
				(op == 245) ||
				(op == 261)) &&
			(alHead(alTail(ins)) == a) &&
			(!(nth(2, ins) == a))) {
			return true
		} else if (((op == 40) ||
				(op == 42) ||
				(op == 44) ||
				(op == 120) ||
				(op == 148) ||
				(op == 187) ||
				(op == 246) ||
				(op == 247)) &&
			(alHead(alTail(ins)) == a) &&
			(!(nth(2, ins) == a)) &&
			(!(nth(3, ins) == a))) {
			return true
		} else {
			return nil
		}
	}
}

// Tail-recursive worklist proving GPR `a` is overwritten before any read along every `(xs . fuel)` branch path.
// At `ret` (21) `r10`/`r11` are always dead; volatile non-return GPRs (`rcx,rdx,r8,r9`) are dead only when `single-ret-p` is true.
// local
func xaBeX64PpOwWork(a any, work any, ltM any, singleRetP any) any {
	if (work == nil) {
		return true
	} else {
		item := alHead(work)
		xs := alHead(item)
		fuel := alTail(item)
		restW := alTail(work)
		if ((xs == nil) || (fuel <= 0)) {
			return nil
		} else {
			ins := alHead(xs)
			op := alHead(ins)
			if ((op == 0) || (op == 51) || (op == 191) || (op == 186)) {
				return xaBeX64PpOwWork(a, alCons(alCons(alTail(xs), alWrap((fuel - 1))), restW), ltM, singleRetP)
			} else if (op == 21) {
				if ((a == 10) ||
					(a == 11) ||
					(alTruthy(singleRetP) && ((a == 1) || (a == 2) || (a == 8) || (a == 9)))) {
					return xaBeX64PpOwWork(a, restW, ltM, singleRetP)
				} else {
					return nil
				}
			} else if (((op == 7) || (op == 9)) && alTruthy(xaBeX64NoreturnRtP(nth(1, ins)))) {
				if alTruthy(xaBeX64PpNonArgP(a)) {
					return xaBeX64PpOwWork(a, restW, ltM, singleRetP)
				} else {
					return nil
				}
			} else if (((op == 7) || (op == 8)) && alHas(ltM, nth(1, ins))) {
				return xaBeX64PpOwWork(
					a,
					alCons(alCons(alGet(ltM, nth(1, ins)), alWrap((fuel - 1))), restW),
					ltM,
					singleRetP,
				)
			} else if ((((op == 1) ||
						(op == 2) ||
						(op == 14) ||
						(op == 38) ||
						(op == 135) ||
						(op == 143) ||
						(op == 245) ||
						(op == 261)) &&
					(alHead(alTail(ins)) == a) &&
					(!(nth(2, ins) == a))) ||
				(((op == 40) ||
						(op == 42) ||
						(op == 44) ||
						(op == 120) ||
						(op == 148) ||
						(op == 187) ||
						(op == 246) ||
						(op == 247)) &&
					(alHead(alTail(ins)) == a) &&
					(!(nth(2, ins) == a)) &&
					(!(nth(3, ins) == a))) ||
				((op == 4) && (alHead(alTail(ins)) == a)) ||
				(((op == 27) || (op == 163)) && (alHead(alTail(ins)) == a) && (nth(2, ins) == a))) {
				return xaBeX64PpOwWork(a, restW, ltM, singleRetP)
			} else if ((((op == 1) ||
						(op == 2) ||
						(op == 14) ||
						(op == 38) ||
						(op == 135) ||
						(op == 143) ||
						(op == 245) ||
						(op == 261)) &&
					(!(alHead(alTail(ins)) == a)) &&
					(!(nth(2, ins) == a))) ||
				(((op == 40) ||
						(op == 42) ||
						(op == 44) ||
						(op == 120) ||
						(op == 148) ||
						(op == 187) ||
						(op == 246) ||
						(op == 247)) &&
					(!(alHead(alTail(ins)) == a)) &&
					(!(nth(2, ins) == a)) &&
					(!(nth(3, ins) == a))) ||
				(((op == 4) ||
						(op == 10) ||
						(op == 11) ||
						(op == 12) ||
						(op == 13) ||
						(op == 31) ||
						(op == 32) ||
						(op == 33) ||
						(op == 34) ||
						(op == 35) ||
						(op == 36) ||
						(op == 61) ||
						(op == 62) ||
						(op == 137) ||
						(op == 138) ||
						(op == 207) ||
						(op == 141) ||
						(op == 142) ||
						(op == 183)) &&
					(!(alHead(alTail(ins)) == a))) ||
				((op == 140) && (!(nth(2, ins) == a))) ||
				(((op == 22) ||
						(op == 25) ||
						(op == 26) ||
						(op == 27) ||
						(op == 23) ||
						(op == 24) ||
						(op == 28) ||
						(op == 163) ||
						(op == 263)) &&
					(!(alHead(alTail(ins)) == a)) &&
					(!(nth(2, ins) == a))) ||
				(((op == 3) || (op == 39) || (op == 136) || (op == 144)) &&
					(!(alHead(alTail(ins)) == a)) &&
					(!(nth(3, ins) == a))) ||
				(((op == 188) || (op == 190) || (op == 248)) &&
					(!(nth(1, ins) == a)) &&
					(!(nth(2, ins) == a)) &&
					(!(nth(3, ins) == a))) ||
				((op == 77) && (!(alHead(alTail(ins)) == a)) && (!(nth(2, ins) == a)))) {
				return xaBeX64PpOwWork(a, alCons(alCons(alTail(xs), alWrap((fuel - 1))), restW), ltM, singleRetP)
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if (alTruthy(xaBeX64PpDeadAtLblP(a, tgt, ltM, singleRetP)) ||
					alTruthy(xaBeX64PpLblOverwritesP(a, tgt, ltM))) {
					return xaBeX64PpOwWork(a, alCons(alCons(alTail(xs), alWrap((fuel - 1))), restW), ltM, singleRetP)
				} else if ((fuel > 12) && alHas(ltM, tgt)) {
					return xaBeX64PpOwWork(
						a,
						alCons(alCons(alTail(xs), alWrap((fuel - 1))), alCons(alCons(alGet(ltM, tgt), alWrap((fuel - 12))), restW)),
						ltM,
						singleRetP,
					)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}
	}
}

// True when `xs` overwrites GPR `a` without reading it (conservative: only `r10`/`r11` dead at `ret`).
func xaBeX64PpOverwritesSoonP(a any, xs any, ltM any, fuel int64) any {
	return xaBeX64PpOwWork(a, []any{alCons(xs, fuel)}, ltM, nil)
}

// Single-return-aware variant: treats volatile non-return GPRs (`rcx,rdx,r8,r9`) as dead at `ret` only when `single-ret-p` is true.
func xaBeX64PpOverwritesSoonSrP(a any, xs any, ltM any, fuel int64, singleRetP any) any {
	return xaBeX64PpOwWork(a, []any{alCons(xs, fuel)}, ltM, singleRetP)
}

// True when `r` is dead at branch target `lbl` (either returning a constant or overwritten before any read).
func xaBeX64PpDeadAtTgtP(r any, lbl any, ltM any, singleRetP any) any {
	return alOr(
		xaBeX64PpDeadAtLblP(r, lbl, ltM, singleRetP),
		func() any {
			return alOr(
				xaBeX64PpLblOverwritesP(r, lbl, ltM),
				func() any {
					return xaBeX64PpOverwritesSoonSrP(r, alGet(ltM, lbl), ltM, 36, singleRetP)
				},
			)
		},
	)
}

// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 16B constant pool entry matching `(lo, hi)`
// whose label carries prefix `pfx` (`"xbx_dfk_"` or `"xbx_vb16_"`), returning the existing label or nil.
// local
func xaBeX64FindFpPoolLbl(xs any, lo any, hi any, pfx any, lim any) any {
	if ((xs == nil) || (lim <= 0)) {
		return nil
	} else {
		d0 := alHead(xs)
		r1 := alTail(xs)
		if (pairp(d0) &&
			alEq(alHead(d0), 46) &&
			alEqual(alHead(alTail(d0)), hi) &&
			pairp(r1) &&
			pairp(alHead(r1)) &&
			alEq(alHead(alHead(r1)), 46) &&
			alEqual(alHead(alTail(alHead(r1))), lo)) {
			r2 := alTail(r1)
			if (pairp(r2) &&
				pairp(alHead(r2)) &&
				alEq(alHead(alHead(r2)), 0) &&
				stringp(alHead(alTail(alHead(r2)))) &&
				alTruthy(func() any {
					p := stringFind(alHead(alTail(alHead(r2))), pfx, 0)
					return (numberp(p) && (p >= 0))
				}()) &&
				pairp(alTail(r2)) &&
				alEqual(alHead(alTail(r2)), []any{50})) {
				return alHead(alTail(alHead(r2)))
			} else {
				return xaBeX64FindFpPoolLbl(r1, lo, hi, pfx, alWrap((lim - 1)))
			}
		} else {
			return xaBeX64FindFpPoolLbl(r1, lo, hi, pfx, alWrap((lim - 1)))
		}
	}
}

// Load a deduplicated 16-byte static data constant `(lo, hi)` into `xreg` via RIP-relative `movdqu` (op 180),
// reusing any matching `pfx` pool slot already emitted in `cmod`.
func xaBeX64EmitPoolV16Load(lo any, hi any, pfx any, xreg any, st any) any {
	hit := xaBeX64FindFpPoolLbl(xaCmodXcmdata(nth(2, st)), lo, hi, pfx, 512)
	if (!(hit == nil)) {
		return xaBeX64Emit([]any{180, xreg, hit}, st)
	} else {
		lp := xaBeX64NewDataLbl(pfx, st)
		lbl := alHead(lp)
		st1 := alTail(lp)
		cm1 := func() any {
			__th_1 := nth(2, st1)
			__th_2 := xaCmodEmitData([]any{50}, __th_1)
			__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
			__th_4 := xaCmodEmitData([]any{46, lo}, __th_3)
			return xaCmodEmitData([]any{46, hi}, __th_4)
		}()
		return xaBeX64Emit([]any{180, xreg, lbl}, []any{nth(0, st1), nth(1, st1), cm1})
	}
}

// Materialize 64-bit IEEE-754 bits into `xreg`: `pxor` for +0.0 (never -0.0), else deduplicated RIP-relative `movdqu`.
func xaBeX64EmitF64BitsXmm(bits any, xreg any, st any) any {
	if alEqual(bits, 0) {
		return xaBeX64Emit([]any{168, xreg, xreg}, st)
	} else {
		return xaBeX64EmitPoolV16Load(bits, 0, "xbx_dfk_", xreg, st)
	}
}

// Load an AIR operand into `xreg`, pooling `imm-f` constants via `xa-be-x64-emit-f64-bits-xmm` and narrowing to f32
// via `cvtsd2ss` when `ety` is `"f32"` (skipping `cvtsd2ss` for +0.0).
func xaBeX64LoadOpXmmPooled(op any, ety any, xreg any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-f")) {
		bits := xaBeA64ImmFBits(xaAirVOpArg1(op))
		if alEqual(bits, 0) {
			return xaBeX64Emit([]any{168, xreg, xreg}, st)
		} else {
			st1 := xaBeX64EmitPoolV16Load(bits, 0, "xbx_dfk_", xreg, st)
			if alEqual(ety, "f32") {
				return xaBeX64Emit([]any{117, xreg, xreg}, st1)
			} else {
				return st1
			}
		}
	} else {
		st1 := xaBeX64LoadOpXmm(op, xreg, locMap, vmap, fr, dataMap, st)
		if (alEqual(ety, "f32") && (!(alEq(xaAirVOpTag(op), alSym("var"))))) {
			return xaBeX64Emit([]any{117, xreg, xreg}, st1)
		} else {
			return st1
		}
	}
}

// True when `ins` is a non-rbp SIB indexed load whose base or index register equals `r`.
// local
func xaBeX64DclSibLoadP(ins any, r any) any {
	return alAnd(
		pairp(ins),
		func() any {
			return alAnd(
				func() any {
					__xar_case_k := alHead(ins)
					switch __xar_case_k {
					case 40, 42, 44, 120, 187, 246, 247:
						return true
					default:
						return nil
					}
				}(),
				func() any {
					return func() any {
						b := nth(2, ins)
						ix := nth(3, ins)
						return ((!(b == 5)) && (!(ix == 5)) && ((b == r) || (ix == r)))
					}()
				},
			)
		},
	)
}

// True when `tgt` is safe as the inverted `(5 !cc tgt)` target from a cold stub's `(5/6 cc L); (7 tgt)`:
// either a local label or a non-tail-guard `rt_*` runtime trap (never an external `xfn_*` function or `rt_tail_guard*`).
// local
func xaBeX64DclErrTgtOkP(tgt any) any {
	return alOr(
		xaBeX64PeepLocalLblP(tgt),
		func() any {
			return alAnd(
				stringp(tgt),
				func() any {
					return alAnd(
						(alLen(tgt) >= 4),
						func() any {
							return alAnd(
								stringEqAt(tgt, 0, "rt_"),
								func() any {
									return ((!(alEqual(tgt, "rt_tail_guard"))) && (!(alEqual(tgt, "rt_tail_guard_chk"))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// Scan IR to collect `(1 r s); (0 L); <sib-load(r)>` candidates where every jump to `L` is a backward `(7 L)` or
// invertible `(5/6 cc L); (7 L_err)` (from an out-of-line cold stub placed after `L`, preserving `cold-first`).
// local
func xaBeX64DclScan(xs any, coldFirst any, seenM any, badM any, cjmpM any, candM any) any {
	if (xs == nil) {
		return []any{badM, cjmpM, candM}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 60) || (op == 46)) {
			return nil
		} else if (op == 0) {
			return xaBeX64DclScan(r1, coldFirst, alPut(seenM, alHead(alTail(ins)), true), badM, cjmpM, candM)
		} else if (op == 7) {
			tgt := alHead(alTail(ins))
			if (alTruthy(xaBeX64PeepLocalLblP(tgt)) && alHas(seenM, tgt)) {
				return xaBeX64DclScan(
					r1,
					coldFirst,
					seenM,
					badM,
					alPut(cjmpM, tgt, alWrap((func() any { if alHas(cjmpM, tgt) { return alGet(cjmpM, tgt) }; return 0 }() + 1))),
					candM,
				)
			} else {
				return xaBeX64DclScan(r1, coldFirst, seenM, alPut(badM, tgt, true), cjmpM, candM)
			}
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			if (alTruthy(xaBeX64PeepLocalLblP(tgt)) &&
				alHas(seenM, tgt) &&
				alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
				pairp(r1) &&
				(alHead(alHead(r1)) == 7) &&
				alTruthy(xaBeX64DclErrTgtOkP(alHead(alTail(alHead(r1)))))) {
				return xaBeX64DclScan(
					alTail(r1),
					coldFirst,
					seenM,
					alPut(badM, alHead(alTail(alHead(r1))), true),
					alPut(cjmpM, tgt, alWrap((func() any { if alHas(cjmpM, tgt) { return alGet(cjmpM, tgt) }; return 0 }() + 1))),
					candM,
				)
			} else {
				return xaBeX64DclScan(r1, coldFirst, seenM, alPut(badM, tgt, true), cjmpM, candM)
			}
		} else if ((op == 15) || (op == 16)) {
			return xaBeX64DclScan(r1, coldFirst, seenM, alPut(badM, nth(2, ins), true), cjmpM, candM)
		} else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
			return xaBeX64DclScan(r1, coldFirst, seenM, alPut(badM, alHead(alTail(ins)), true), cjmpM, candM)
		} else if ((op == 1) && pairp(r1) && (alHead(alHead(r1)) == 0) && pairp(alTail(r1))) {
			r := nth(1, ins)
			s := nth(2, ins)
			lbl := alHead(alTail(alHead(r1)))
			ld := alHead(alTail(r1))
			if ((!(r == s)) &&
				(!(r == 4)) &&
				(!(r == 5)) &&
				(!(s == 4)) &&
				(!(s == 5)) &&
				alTruthy(xaBeX64PeepLocalLblP(lbl)) &&
				(!(alEqual(alHead(r1), coldFirst))) &&
				(!(alEqual(lbl, coldFirst))) &&
				alTruthy(xaBeX64DclSibLoadP(ld, r))) {
				return xaBeX64DclScan(
					r1,
					coldFirst,
					seenM,
					func() any { if alHas(candM, lbl) { return alPut(badM, lbl, true) }; return badM }(),
					cjmpM,
					alPut(candM, lbl, ld),
				)
			} else {
				return xaBeX64DclScan(r1, coldFirst, seenM, badM, cjmpM, candM)
			}
		} else {
			return xaBeX64DclScan(r1, coldFirst, seenM, badM, cjmpM, candM)
		}
	}
}

// Build `lbl -> (ld . fresh-lbl)` map using module-unique `.Ldcl_<lbl>` names for 1..2 backward stub returns.
// local
func xaBeX64DclKeep(ks any, badM any, cjmpM any, candM any, keepM any) any {
	if (ks == nil) {
		return keepM
	} else {
		lbl := alHead(ks)
		cnt := func() any { if alHas(cjmpM, lbl) { return alGet(cjmpM, lbl) }; return 0 }()
		if ((!(alHas(badM, lbl))) && (cnt >= 1) && (cnt <= 2)) {
			return xaBeX64DclKeep(
				alTail(ks),
				badM,
				cjmpM,
				candM,
				alPut(keepM, lbl, alCons(alGet(candM, lbl), alCat(".Ldcl_", alStr(lbl)))),
			)
		} else {
			return xaBeX64DclKeep(alTail(ks), badM, cjmpM, candM, keepM)
		}
	}
}

// Rewrite `(0 L); ld` to `ld; (0 L_new)`, `(7 L)` to `ld; (7 L_new)`, and `(5/6 cc L); (7 L_err)` to
// `(5 !cc L_err); ld; (7 L_new)`, widening short branches (6 -> 5, 8 -> 7) so added bytes stay within rel32 range.
// local
func xaBeX64DclRw(xs any, keepM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) &&
			alHas(keepM, alHead(alTail(ins))) &&
			pairp(r1) &&
			alEqual(alHead(r1), alHead(alGet(keepM, alHead(alTail(ins)))))) {
			ent := alGet(keepM, alHead(alTail(ins)))
			return xaBeX64DclRw(alTail(r1), keepM, alCons([]any{0, alTail(ent)}, alCons(alHead(ent), acc)))
		} else if ((op == 7) && alHas(keepM, alHead(alTail(ins)))) {
			ent := alGet(keepM, alHead(alTail(ins)))
			return xaBeX64DclRw(r1, keepM, alCons([]any{7, alTail(ent)}, alCons(alHead(ent), acc)))
		} else if (((op == 5) || (op == 6)) &&
			alHas(keepM, nth(2, ins)) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 7)) {
			ent := alGet(keepM, nth(2, ins))
			inv := []any{5, xaBeX64InvertCc(nth(1, ins)), alHead(alTail(alHead(r1)))}
			return xaBeX64DclRw(
				alTail(r1),
				keepM,
				alCons([]any{7, alTail(ent)}, alCons(alHead(ent), alCons(inv, acc))),
			)
		} else if (op == 6) {
			return xaBeX64DclRw(r1, keepM, alCons([]any{5, nth(1, ins), nth(2, ins)}, acc))
		} else if (op == 8) {
			return xaBeX64DclRw(r1, keepM, alCons([]any{7, alHead(alTail(ins))}, acc))
		} else {
			return xaBeX64DclRw(r1, keepM, alCons(ins, acc))
		}
	}
}

// Update `ref-m` by replacing each duplicated cold-join label with its fresh post-load label.
// local
func xaBeX64DclRefs(ks any, keepM any, refM any) any {
	if ((ks == nil) || (!mapp(refM))) {
		return refM
	} else {
		lbl := alHead(ks)
		return xaBeX64DclRefs(alTail(ks), keepM, alPut(alDel(refM, lbl), alTail(alGet(keepM, lbl)), true))
	}
}

// Duplicate a single hot-path SIB load into 1..2 cold stub return edges so hot `(1 r s); (0 L); ld(r)` fuses to `ld(s)`.
// Returns `(new-ir . new-ref-m)`.
func xaBeX64LvDupColdLoad(irList any, refM any, coldFirst any) any {
	if ((irList == nil) || (refM == nil)) {
		return alCons(irList, refM)
	} else {
		sc := xaBeX64DclScan(irList, coldFirst, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
		if ((sc == nil) || (alLen(alVecRef(sc, 2)) == 0)) {
			return alCons(irList, refM)
		} else {
			km := xaBeX64DclKeep(
				mapKeys(alVecRef(sc, 2)),
				alVecRef(sc, 0),
				alVecRef(sc, 1),
				alVecRef(sc, 2),
				map[any]any{},
			)
			if (alLen(km) == 0) {
				return alCons(irList, refM)
			} else {
				return alCons(xaBeX64DclRw(irList, km, nil), xaBeX64DclRefs(mapKeys(km), km, refM))
			}
		}
	}
}

// Return `(gc-lo . init-bad-m)` from the function prologue (`push rbp; mov rbp, rsp; push N`), seeding `init-bad-m`
// with NHR `r12`/`r13` save slots for `0x5A5A5A__` headers, or nil (fail-closed) when no canonical prologue is found.
// local
func xaBeX64LvProGcLo(xs any, lim any) any {
	if ((xs == nil) || (lim <= 0)) {
		return nil
	} else if (alEqual(alHead(xs), []any{18, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{1, 5, 4}) &&
		pairp(alTail(alTail(xs))) &&
		(alHead(nth(2, xs)) == 20) &&
		numberp(alHead(alTail(nth(2, xs))))) {
		n := alHead(alTail(nth(2, xs)))
		if ((n >= 1515870720) && (n <= 1515870975)) {
			return alCons(-8, xaBeX64DssNhrMark(n, map[any]any{}))
		} else if ((n >= 0) && (n <= 100000)) {
			return alCons(alWrap((-8 - alWrap((8 * n)))), map[any]any{})
		} else {
			return nil
		}
	} else {
		return xaBeX64LvProGcLo(alTail(xs), alWrap((lim - 1)))
	}
}

// Mark every 8-byte aligned offset overlapping `[off, off + w - 1]` in `bad-m`.
// local
func xaBeX64LvMarkBadSpan(off any, w any, badM any) any {
	lo := (off & -8)
	hi := (alWrap((off + alWrap((w - 1)))) & -8)
	return xaBeX64LvMarkBadLoop(lo, hi, badM)
}

// Tail-recursive range-fill helper for `xa-be-x64-lv-mark-bad-span`.
// local
func xaBeX64LvMarkBadLoop(cur any, hi any, badM any) any {
	if (cur > hi) {
		return badM
	} else {
		return xaBeX64LvMarkBadLoop(alWrap((cur + 8)), hi, alPut(badM, cur, true))
	}
}

// Prescan `xs` for strictly block-local 1-to-1 store->single-load raw stack slots (`off < gc-lo`, `off >= safe-min`).
// Fails closed (returns nil) if `rbp` escapes into `[safe-min, gc-lo)` via `lea`, the frame header is written, or an
// unknown op touches `rbp`. Same-block aligned 8-byte `movsd` (`96`/`95`) scratch uses on `tmp0..tmp3` stay block-local
// without poisoning GPR emergency-scratch elimination on that slot.
// local
func xaBeX64LvLsScan(xs any, gcLo any, safeMin any, defdM any, readM any, badM any) any {
	if (xs == nil) {
		return xaBeX64LvLsFilter(mapKeys(readM), badM, map[any]any{})
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 59) ||
			(op == 60)) {
			return xaBeX64LvLsScan(r1, gcLo, safeMin, map[any]any{}, readM, badM)
		} else if ((op == 3) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if ((off <= -1) && (off >= -15)) {
				return nil
			} else if ((off < gcLo) && (off >= safeMin) && ((off & 7) == 0) && (!(alHas(badM, off)))) {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alPut(defdM, off, alSym("gpr")), readM, badM)
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8, badM))
			}
		} else if ((op == 2) && (nth(2, ins) == 5)) {
			off := nth(3, ins)
			if ((off < gcLo) &&
				(off >= safeMin) &&
				((off & 7) == 0) &&
				alEq(alGet(defdM, off), alSym("gpr")) &&
				(!(alHas(badM, off)))) {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alDel(defdM, off), alPut(readM, off, true), badM)
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alDel(defdM, off), readM, xaBeX64LvMarkBadSpan(off, 8, badM))
			}
		} else if ((op == 96) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if ((off <= -1) && (off >= -15)) {
				return nil
			} else if ((off < gcLo) && (off >= safeMin) && ((off & 7) == 0) && (!(alHas(badM, off)))) {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alPut(defdM, off, alSym("xmm")), readM, badM)
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8, badM))
			}
		} else if ((op == 95) && (nth(2, ins) == 5)) {
			off := nth(3, ins)
			if ((off < gcLo) &&
				(off >= safeMin) &&
				((off & 7) == 0) &&
				alEq(alGet(defdM, off), alSym("xmm")) &&
				(!(alHas(badM, off)))) {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alDel(defdM, off), readM, badM)
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, alDel(defdM, off), readM, xaBeX64LvMarkBadSpan(off, 8, badM))
			}
		} else if ((op == 14) && (nth(2, ins) == 5)) {
			off := nth(3, ins)
			if ((off >= gcLo) || (off < safeMin)) {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM)
			} else {
				return nil
			}
		} else if ((op == 148) && ((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
			return nil
		} else if (alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			alEqual(ins, []any{1, 4, 5})) {
			return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM)
		} else if (((op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) && (nth(2, ins) == 5)) {
			return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(nth(3, ins), 8, badM))
		} else if (((op == 39) || (op == 136) || (op == 142) || (op == 144)) && (nth(1, ins) == 5)) {
			off := nth(2, ins)
			if ((off <= -1) && (off >= -15)) {
				return nil
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 8, badM))
			}
		} else if (((op == 81) ||
				(op == 97) ||
				(op == 106) ||
				(op == 111) ||
				(op == 114) ||
				(op == 121) ||
				(op == 126) ||
				(op == 127) ||
				(op == 134) ||
				(op == 171)) &&
			(nth(2, ins) == 5)) {
			return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(nth(3, ins), 32, badM))
		} else if (((op == 98) || (op == 107) || (op == 115) || (op == 122) || (op == 128) || (op == 151)) &&
			(nth(1, ins) == 5)) {
			off := nth(2, ins)
			if ((off <= -1) && (off >= -39)) {
				return nil
			} else {
				return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, xaBeX64LvMarkBadSpan(off, 32, badM))
			}
		} else if (((op == 40) ||
				(op == 42) ||
				(op == 44) ||
				(op == 120) ||
				(op == 187) ||
				(op == 246) ||
				(op == 247) ||
				(op == 196) ||
				(op == 197) ||
				(op == 210)) &&
			((nth(2, ins) == 5) || (nth(3, ins) == 5))) {
			return nil
		} else if (((op == 41) ||
				(op == 43) ||
				(op == 45) ||
				(op == 188) ||
				(op == 190) ||
				(op == 211) ||
				(op == 248)) &&
			((nth(1, ins) == 5) || (nth(2, ins) == 5))) {
			return nil
		} else if ((!((xaBeX64LvStep(ins, 0, nil, nil, nil, 0) & 32) == 0)) ||
			((xaBeX64LvStep(ins, 131071, nil, nil, nil, 65535) & 32) == 0)) {
			return nil
		} else {
			return xaBeX64LvLsScan(r1, gcLo, safeMin, defdM, readM, badM)
		}
	}
}

// True when block-local raw slot `off` is never read in the remaining block suffix `xs` before overwrite or segment end.
func xaBeX64LvLocalSlotDeadP(xs any, off any) any {
	if (xs == nil) {
		return true
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (((op == 2) || (op == 95)) && (nth(2, x) == 5) && (nth(3, x) == off)) {
			return nil
		} else if (((op == 3) || (op == 96)) && (nth(1, x) == 5) && (nth(2, x) == off)) {
			return true
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 21) ||
			(op == 59) ||
			(op == 60)) {
			return true
		} else {
			return xaBeX64LvLocalSlotDeadP(alTail(xs), off)
		}
	}
}

// Keep only offsets in `ks` absent from `bad-m` (returning nil when none qualify).
// local
func xaBeX64LvLsFilter(ks any, badM any, acc any) any {
	if (ks == nil) {
		if (alLen(acc) == 0) {
			return nil
		} else {
			return acc
		}
	} else {
		return xaBeX64LvLsFilter(
			alTail(ks),
			badM,
			func() any { if alHas(badM, alHead(ks)) { return acc }; return alPut(acc, alHead(ks), true) }(),
		)
	}
}

// Compute the map of strictly block-local 1-to-1 raw scratch slots for `ir-list`, or nil when none exist.
func xaBeX64LvLocalSlots(irList any, safeSlotMin any) any {
	if ((safeSlotMin == nil) || (safeSlotMin >= 0) || (irList == nil)) {
		return nil
	} else {
		pro := xaBeX64LvProGcLo(irList, 16)
		if ((pro == nil) || (alHead(pro) >= 0)) {
			return nil
		} else {
			return xaBeX64LvLsScan(irList, alHead(pro), safeSlotMin, map[any]any{}, map[any]any{}, alTail(pro))
		}
	}
}

// True when `r` is one of the 8 SysV caller-saved scratch GPRs (`rax, rcx, rdx, rsi, rdi, r8, r9, r10`).
// local
func xaBeX64LvCallerGprP(r any) any {
	return ((r == 0) || (r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9) || (r == 10))
}

// True when `ins` unconditionally overwrites `r` without reading `r`'s prior value.
// local
func xaBeX64LvOvwNoReadP(ins any, r any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 4, 16:
		return (nth(1, ins) == r)
	case 1, 2, 14, 38, 56, 135, 143, 189, 245, 261:
		return ((nth(1, ins) == r) && (!(nth(2, ins) == r)))
	case 40, 42, 44, 120, 148, 187, 246, 247:
		return ((nth(1, ins) == r) && (!(nth(2, ins) == r)) && (!(nth(3, ins) == r)))
	case 77:
		return ((nth(1, ins) == r) && (!(nth(2, ins) == r)))
	case 145:
		return ((nth(2, ins) == r) && (!(nth(3, ins) == r)))
	case 163:
		return ((nth(1, ins) == r) && (nth(2, ins) == r))
	default:
		return nil
	}
}

// Return the GPR read/write bitmask of an explicit-operand instruction safe for emergency-scratch register renaming
// away from `[rbp+off]`, or -1 if disallowed. Excludes `op 15` (`lea rip`) to preserve MIR label-escape invariants.
// local
func xaBeX64LvEmgRwMask(ins any, off any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 37, 56, 77, 163, 189:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 4, 10, 11, 12, 16, 31, 32, 33, 34, 35, 36, 61, 62, 141:
		return alWrap(alShl(1, nth(1, ins)))
	case 140:
		return alWrap(alShl(1, nth(2, ins)))
	case 145:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 2, 38, 135, 143, 245, 261:
		if ((nth(2, ins) == 5) && (nth(3, ins) <= alWrap((off + 7))) && (nth(3, ins) >= alWrap((off - 7)))) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
		}
	case 14:
		if (nth(2, ins) == 5) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
		}
	case 3, 39, 136, 144:
		if ((nth(1, ins) == 5) && (nth(2, ins) <= alWrap((off + 7))) && (nth(2, ins) >= alWrap((off - 7)))) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(3, ins))))
		}
	case 142:
		if ((nth(1, ins) == 5) && (nth(2, ins) <= alWrap((off + 7))) && (nth(2, ins) >= alWrap((off - 7)))) {
			return -1
		} else {
			return alWrap(alShl(1, nth(1, ins)))
		}
	case 40, 42, 44, 120, 148, 187, 246, 247:
		if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
		}
	case 41, 43, 45, 188, 248:
		if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
			return -1
		} else {
			return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
		}
	default:
		return -1
	}
}

// Substitute GPR `r` with caller-saved GPR `f` in an instruction approved by `xa-be-x64-lv-emg-rw-mask`.
// local
func xaBeX64LvEmgSubIns(ins any, r any, f any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 4, 10, 11, 12, 15, 16, 31, 32, 33, 34, 35, 36, 61, 62, 141:
		if (nth(1, ins) == r) {
			return alCons(op, alCons(f, alTail(alTail(ins))))
		} else {
			return ins
		}
	case 140:
		if (nth(2, ins) == r) {
			return []any{140, nth(1, ins), f}
		} else {
			return ins
		}
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 37, 56, 163, 189:
		a := nth(1, ins)
		b := nth(2, ins)
		if ((a == r) || (b == r)) {
			return []any{
				op,
				func() any { if (a == r) { return f }; return a }(),
				func() any { if (b == r) { return f }; return b }(),
			}
		} else {
			return ins
		}
	case 2, 14, 38, 77, 135, 143, 245, 261:
		a := nth(1, ins)
		b := nth(2, ins)
		if ((a == r) || (b == r)) {
			return []any{
				op,
				func() any { if (a == r) { return f }; return a }(),
				func() any { if (b == r) { return f }; return b }(),
				nth(3, ins),
			}
		} else {
			return ins
		}
	case 3, 39, 136, 144:
		a := nth(1, ins)
		c := nth(3, ins)
		if ((a == r) || (c == r)) {
			return []any{
				op,
				func() any { if (a == r) { return f }; return a }(),
				nth(2, ins),
				func() any { if (c == r) { return f }; return c }(),
			}
		} else {
			return ins
		}
	case 142:
		if (nth(1, ins) == r) {
			return []any{142, f, nth(2, ins), nth(3, ins)}
		} else {
			return ins
		}
	case 145:
		a := nth(2, ins)
		b := nth(3, ins)
		if ((a == r) || (b == r)) {
			return []any{
				145,
				nth(1, ins),
				func() any { if (a == r) { return f }; return a }(),
				func() any { if (b == r) { return f }; return b }(),
			}
		} else {
			return ins
		}
	case 40, 41, 42, 43, 44, 45, 120, 187, 188, 246, 247, 248:
		a := nth(1, ins)
		b := nth(2, ins)
		c := nth(3, ins)
		if ((a == r) || (b == r) || (c == r)) {
			na := func() any { if (a == r) { return f }; return a }()
			nb := func() any { if (b == r) { return f }; return b }()
			nc := func() any { if (c == r) { return f }; return c }()
			t4 := alTail(alTail(alTail(alTail(ins))))
			if pairp(t4) {
				return []any{op, na, nb, nc, alHead(t4)}
			} else {
				return []any{op, na, nb, nc}
			}
		} else {
			return ins
		}
	case 148:
		a := nth(1, ins)
		b := nth(2, ins)
		c := nth(3, ins)
		if ((a == r) || (b == r) || (c == r)) {
			return []any{
				148,
				func() any { if (a == r) { return f }; return a }(),
				func() any { if (b == r) { return f }; return b }(),
				func() any { if (c == r) { return f }; return c }(),
				nth(4, ins),
				nth(5, ins),
			}
		} else {
			return ins
		}
	default:
		return ins
	}
}

// Map `xa-be-x64-lv-emg-sub-ins` across forward list `xs`, building reversed `acc`.
// local
func xaBeX64LvEmgSubList(xs any, r any, f any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeX64LvEmgSubList(alTail(xs), r, f, alCons(xaBeX64LvEmgSubIns(alHead(xs), r, f), acc))
	}
}

// Union of `xa-be-x64-lv-emg-rw-mask` over `xs`.
// local
func xaBeX64LvEmgRwAll(xs any, off any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaBeX64LvEmgRwAll(alTail(xs), off, (acc | xaBeX64LvEmgRwMask(alHead(xs), off)))
	}
}

// Scan up to `steps` straight-line instructions after `(3 5 off r)` for its matching reload `(2 r 5 off)`.
// Returns `(list mid-fwd l-reload tail-o tail-l rw-all)` or nil.
// local
func xaBeX64LvEmgFind(xs any, ls any, off any, r any, steps any, rwAcc any, midRev any) any {
	if ((xs == nil) || (steps <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		if ((alHead(x) == 2) && (nth(1, x) == r) && (nth(2, x) == 5) && (nth(3, x) == off)) {
			if (midRev == nil) {
				return nil
			} else {
				return []any{reverse(midRev), lx, alTail(xs), alTail(ls), rwAcc}
			}
		} else {
			rw := xaBeX64LvEmgRwMask(x, off)
			if (rw < 0) {
				return nil
			} else {
				return xaBeX64LvEmgFind(
					alTail(xs),
					alTail(ls),
					off,
					r,
					alWrap((steps - 1)),
					(rwAcc | rw),
					alCons(x, midRev),
				)
			}
		}
	}
}

// Eliminate a block-local emergency scratch save/restore `(3 5 off r) <mid> (2 r 5 off)` using a dead caller-saved GPR.
// Returns `(list nlive new-out new-lives)` or nil.
func xaBeX64LvElimEmgSc(ins any, out any, outLives any, localSlotM any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	off := nth(2, ins)
	r := nth(3, ins)
	if ((localSlotM == nil) ||
		(!(nth(1, ins) == 5)) ||
		(!alTruthy(xaBeX64LvCallerGprP(r))) ||
		(!(alHas(localSlotM, off)))) {
		return nil
	} else {
		hit := xaBeX64LvEmgFind(out, outLives, off, r, 8, 0, nil)
		if (hit == nil) {
			return nil
		} else {
			mid := nth(0, hit)
			lRel := nth(1, hit)
			tailO := nth(2, hit)
			tailL := nth(3, hit)
			rwAll := nth(4, hit)
			m0 := alHead(mid)
			mTail := alTail(mid)
			busyGen := ((lRel | rwAll) | alWrap(alShl(1, r)))
			rewRev := func() any {
				if ((alHead(m0) == 1) &&
					(nth(1, m0) == r) &&
					(!(nth(2, m0) == r)) &&
					alTruthy(xaBeX64LvCallerGprP(nth(2, m0))) &&
					(((lRel | xaBeX64LvEmgRwAll(mTail, off, 0)) & alWrap(alShl(1, nth(2, m0)))) == 0)) {
					return xaBeX64LvEmgSubList(mTail, r, nth(2, m0), nil)
				} else if ((alHead(m0) == 1) &&
					(nth(1, m0) == r) &&
					(nth(2, m0) == 11) &&
					pairp(mTail) &&
					alTruthy(func() any {
						m1 := alHead(mTail)
						return alAnd(
							func() any {
								__xar_case_k := alHead(m1)
								switch __xar_case_k {
								case 23, 25, 26, 27, 37:
									return true
								default:
									return nil
								}
							}(),
							func() any {
								return alAnd(
									(nth(1, m1) == r),
									func() any {
										return alAnd(
											(!(nth(2, m1) == r)),
											func() any {
												return alAnd(
													(!(nth(2, m1) == 11)),
													func() any {
														return alAnd(
															xaBeX64LvCallerGprP(nth(2, m1)),
															func() any {
																return (((lRel | xaBeX64LvEmgRwAll(alTail(mTail), off, 0)) & alWrap(alShl(1, nth(2, m1)))) == 0)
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
					}())) {
					m1 := alHead(mTail)
					s := nth(2, m1)
					return xaBeX64LvEmgSubList(alTail(mTail), r, s, []any{[]any{alHead(m1), s, 11}})
				} else if alTruthy(xaBeX64LvOvwNoReadP(m0, r)) {
					f := xaBeX64LvPickFreeSc(-1, busyGen, []any{10, 1, 2, 6, 7, 8, 9, 0})
					if (f < 0) {
						return nil
					} else {
						return xaBeX64LvEmgSubList(mid, r, f, nil)
					}
				} else {
					return nil
				}
			}()
			if (rewRev == nil) {
				return nil
			} else {
				return xaBeX64LvPrependRewritten(rewRev, lRel, tailO, tailL, lblToBid, liveInM, callArityM, retMask)
			}
		}
	}
}

// Fold `(4 s imm32)` + `(22/23/24/25/26/27 dst s)` into immediate ALU/cmp, or `(4 s imm32)` + `(3 5 off s)`
// into `(142 5 off imm32)` (`movq $imm32, off(%rbp)`) when `s` is dead in `l0`.
func xaBeX64LvFoldImmAlu(ins any, rem any, o0 any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	s := nth(1, ins)
	imm := nth(2, ins)
	o0Op := alHead(o0)
	nop := func() any {
		__xar_case_k := o0Op
		switch __xar_case_k {
		case 22:
			return 10
		case 23:
			return 11
		case 24:
			return 12
		case 25:
			return 32
		case 26:
			return 31
		case 27:
			return 33
		default:
			return 0
		}
	}()
	if ((nop > 0) &&
		numberp(imm) &&
		alTruthy(xaBeX64I32Fits(imm)) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		(nth(2, o0) == s) &&
		(!(nth(1, o0) == s)) &&
		(!(nth(1, o0) == 4)) &&
		(!(nth(1, o0) == 5)) &&
		((l0 & alWrap(alShl(1, s))) == 0)) {
		nins := []any{nop, nth(1, o0), imm}
		nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
		return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
	} else if ((o0Op == 3) &&
		(nth(1, o0) == 5) &&
		(nth(3, o0) == s) &&
		numberp(imm) &&
		alTruthy(xaBeX64I32Fits(imm)) &&
		(!(s == 4)) &&
		(!(s == 5)) &&
		((l0 & alWrap(alShl(1, s))) == 0)) {
		nins := []any{142, 5, nth(2, o0), imm}
		nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
		return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
	} else {
		return nil
	}
}

// True when `o0` is a narrow store whose value register is `dst` (not base/idx) and width `<= w`.
// local
func xaBeX64LvSextStoreSub(w any, dst any, src any, o0 any) any {
	xop := alHead(o0)
	if (((xop == 39) || ((xop == 144) && (w >= 16)) || ((xop == 136) && (w >= 32))) &&
		(nth(3, o0) == dst) &&
		(!(nth(1, o0) == dst))) {
		return []any{xop, nth(1, o0), nth(2, o0), src}
	} else if (((xop == 41) || (((xop == 43) || (xop == 248)) && (w >= 32))) &&
		(nth(3, o0) == dst) &&
		(!(nth(1, o0) == dst)) &&
		(!(nth(2, o0) == dst))) {
		t4 := alTail(alTail(alTail(alTail(o0))))
		if pairp(t4) {
			return []any{xop, nth(1, o0), nth(2, o0), src, alHead(t4)}
		} else {
			return []any{xop, nth(1, o0), nth(2, o0), src}
		}
	} else {
		return nil
	}
}

// Drop `(145 w dst src)` (`movsx`, including `dst == src`) right before a narrow store consuming `dst` when `dst` dies.
func xaBeX64LvFoldSextStore(ins any, rem any, o0 any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	w := nth(1, ins)
	dst := nth(2, ins)
	src := nth(3, ins)
	if (((w == 8) || (w == 16) || (w == 32)) &&
		(!(dst == 4)) &&
		(!(dst == 5)) &&
		(!(src == 4)) &&
		(!(src == 5)) &&
		((l0 & alWrap(alShl(1, dst))) == 0)) {
		nins := xaBeX64LvSextStoreSub(w, dst, src, o0)
		if (nins == nil) {
			return nil
		} else {
			nlive := xaBeX64LvStep(nins, l0, lblToBid, liveInM, callArityM, retMask)
			return []any{rem, nlive, alCons(nins, alTail(out)), alCons(l0, alTail(outLives))}
		}
	} else {
		return nil
	}
}

// Unscale tagged-shift roundtrips right after a 32-bit or narrower load (`movslq`/`movl`/`movzbl`/`movzwl`):
// `(shl r 3; add/sub r 8*K; sar r 3)` -> `(add/sub r K)`, `(shl r 3; lea d [r+8*K]; sar d 3)` -> `(lea d [r+K])`,
// and `(mov s r; shl s 3; lea d [s+8*K]; sar d 3)` -> `(mov s r; shl s 3; lea d [r+K])`.
func xaBeX64LvUnscaleNarrow(ins any, rem any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := nth(1, ins)
	if ((r == 4) || (r == 5) || (alTail(out) == nil) || (alTail(alTail(out)) == nil)) {
		return nil
	} else {
		o0 := nth(0, out)
		o1 := nth(1, out)
		o2 := nth(2, out)
		l1 := nth(1, outLives)
		l2 := nth(2, outLives)
		if ((alHead(o0) == 34) &&
			(nth(1, o0) == r) &&
			alEqual(nth(2, o0), 3) &&
			((alHead(o1) == 11) || (alHead(o1) == 12)) &&
			(nth(1, o1) == r) &&
			numberp(nth(2, o1)) &&
			((nth(2, o1) & 7) == 0) &&
			(alHead(o2) == 36) &&
			(nth(1, o2) == r) &&
			alEqual(nth(2, o2), 3) &&
			((l2 & 65536) == 0)) {
			k := alShr(nth(2, o1), 3)
			rev := func() any { if (k == 0) { return []any{ins} }; return []any{[]any{alHead(o1), r, k}, ins} }()
			res := xaBeX64LvPrependRewritten(
				rev,
				l2,
				alTail(alTail(alTail(out))),
				alTail(alTail(alTail(outLives))),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		} else if ((alHead(o0) == 34) &&
			(nth(1, o0) == r) &&
			alEqual(nth(2, o0), 3) &&
			(alHead(o1) == 14) &&
			(nth(2, o1) == r) &&
			(!(nth(1, o1) == 4)) &&
			(!(nth(1, o1) == 5)) &&
			numberp(nth(3, o1)) &&
			((nth(3, o1) & 7) == 0) &&
			((nth(1, o1) == r) || ((l1 & alWrap(alShl(1, r))) == 0)) &&
			(alHead(o2) == 36) &&
			(nth(1, o2) == nth(1, o1)) &&
			alEqual(nth(2, o2), 3) &&
			((l2 & 65536) == 0)) {
			d := nth(1, o1)
			k := alShr(nth(3, o1), 3)
			nlea := func() any { if (k == 0) { return func() any { if (d == r) { return nil }; return []any{1, d, r} }() }; return []any{14, d, r, k} }()
			rev := func() any { if (nlea == nil) { return []any{ins} }; return []any{nlea, ins} }()
			res := xaBeX64LvPrependRewritten(
				rev,
				l2,
				alTail(alTail(alTail(out))),
				alTail(alTail(alTail(outLives))),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		} else if (pairp(alTail(alTail(alTail(out)))) &&
			(alHead(o0) == 1) &&
			(nth(2, o0) == r) &&
			(!(nth(1, o0) == r)) &&
			alTruthy(func() any {
				s := nth(1, o0)
				o3 := nth(3, out)
				l3 := nth(3, outLives)
				return ((alHead(o1) == 34) &&
					(nth(1, o1) == s) &&
					alEqual(nth(2, o1), 3) &&
					(alHead(o2) == 14) &&
					(nth(2, o2) == s) &&
					(!(nth(1, o2) == s)) &&
					(!(nth(1, o2) == r)) &&
					(!(nth(1, o2) == 4)) &&
					(!(nth(1, o2) == 5)) &&
					numberp(nth(3, o2)) &&
					((nth(3, o2) & 7) == 0) &&
					(alHead(o3) == 36) &&
					(nth(1, o3) == nth(1, o2)) &&
					alEqual(nth(2, o3), 3) &&
					((l3 & 65536) == 0))
			}())) {
			d := nth(1, o2)
			k := alShr(nth(3, o2), 3)
			l3 := nth(3, outLives)
			nlea := func() any { if (k == 0) { return []any{1, d, r} }; return []any{14, d, r, k} }()
			rev := []any{nlea, o1, o0, ins}
			res := xaBeX64LvPrependRewritten(
				rev,
				l3,
				alTail(alTail(alTail(alTail(out)))),
				alTail(alTail(alTail(alTail(outLives)))),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		} else {
			return nil
		}
	}
}

// True when straight-line op `x` reads no hardware flags and touches no register in `r1-bit` (safe between `shl` pair).
// local
func xaBeX64LvShlMidOkP(x any, r1Bit any) any {
	op := alHead(x)
	return alAnd(
		func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 1, 2, 4, 11, 12, 14, 15, 16, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 56, 120, 135, 143, 145, 148, 163, 187, 189, 245, 246, 247, 261:
				return true
			default:
				return nil
			}
		}(),
		func() any {
			return func() any {
				rw := xaBeX64LvEmgRwMask(x, 1)
				return ((rw >= 0) && ((rw & r1Bit) == 0))
			}()
		},
	)
}

// Scan up to `steps` non-flag-reading ops past `(34 r1 k)` for `(34 r2 k); (25/26/27 d s)` combining `r1` and `r2`.
// local
func xaBeX64LvShlDistScan(r1 any, k any, r1Bit any, xs any, ls any, steps any, midRev any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else {
		x := alHead(xs)
		x1 := alHead(alTail(xs))
		l1 := alHead(alTail(ls))
		if ((alHead(x) == 34) &&
			alEqual(nth(2, x), k) &&
			(!(nth(1, x) == r1)) &&
			(!(nth(1, x) == 4)) &&
			(!(nth(1, x) == 5)) &&
			alTruthy(func() any {
				__xar_case_k := alHead(x1)
				switch __xar_case_k {
				case 25, 26, 27:
					return true
				default:
					return nil
				}
			}()) &&
			alTruthy(func() any {
				r2 := nth(1, x)
				d := nth(1, x1)
				s := nth(2, x1)
				return ((((d == r1) && (s == r2)) || ((d == r2) && (s == r1))) &&
					((l1 & 65536) == 0) &&
					((l1 & alWrap(alShl(1, s))) == 0))
			}())) {
			return []any{
				alCons([]any{34, nth(1, x1), k}, alCons(x1, midRev)),
				l1,
				alTail(alTail(xs)),
				alTail(alTail(ls)),
			}
		} else if (steps <= 0) {
			return nil
		} else if alTruthy(xaBeX64LvShlMidOkP(x, r1Bit)) {
			return xaBeX64LvShlDistScan(
				r1,
				k,
				r1Bit,
				alTail(xs),
				alTail(ls),
				alWrap((steps - 1)),
				alCons(x, midRev),
			)
		} else {
			return nil
		}
	}
}

// Distribute `(shl r1 k) ... (shl r2 k); (or/and/xor d s)` into `... (or/and/xor d s); (shl d k)` when `s` and flags die,
// cascading once on the newly produced `(shl d k)` so 4-way bit-packed trees collapse to a single trailing shift.
func xaBeX64LvFoldShlDist(ins any, rem any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r1 := nth(1, ins)
	k := nth(2, ins)
	if ((!numberp(k)) || (k < 1) || (k > 63) || (r1 == 4) || (r1 == 5)) {
		return nil
	} else {
		hit := xaBeX64LvShlDistScan(r1, k, alWrap(alShl(1, r1)), out, outLives, 12, nil)
		if (hit == nil) {
			return nil
		} else {
			rev0 := nth(0, hit)
			d1 := nth(1, alHead(rev0))
			hit2 := xaBeX64LvShlDistScan(d1, k, alWrap(alShl(1, d1)), nth(2, hit), nth(3, hit), 12, nil)
			res := func() any {
				if (hit2 == nil) {
					return xaBeX64LvPrependRewritten(
						rev0,
						nth(1, hit),
						nth(2, hit),
						nth(3, hit),
						lblToBid,
						liveInM,
						callArityM,
						retMask,
					)
				} else {
					return xaBeX64LvPrependRewritten(
						xaAppendFast(nth(0, hit2), alTail(rev0)),
						nth(1, hit2),
						nth(2, hit2),
						nth(3, hit2),
						lblToBid,
						liveInM,
						callArityM,
						retMask,
					)
				}
			}()
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		}
	}
}

// Rewrite `mov r, s; <rmw r, ...>; <store(r)>` to operate in-place on dead `s`, eliminating the scratch copy.
func xaBeX64LvFoldMovRmwSt(r any, s any, rem any, o0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if ((alTail(out) == nil) || (r == s) || (r == 4) || (r == 5) || (s == 4) || (s == 5)) {
		return nil
	} else {
		o0Op := alHead(o0)
		o1 := nth(1, out)
		l1 := nth(1, outLives)
		rmwOk := alAnd(
			func() any {
				__xar_case_k := o0Op
				switch __xar_case_k {
				case 11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37:
					return true
				default:
					return nil
				}
			}(),
			func() any {
				return ((nth(1, o0) == r) &&
					((!(alTruthy(func() any {
							__xar_case_k := o0Op
							switch __xar_case_k {
							case 23, 24, 25, 26, 27, 37:
								return true
							default:
								return nil
							}
						}()))) ||
						((!(nth(2, o0) == s)) && (!(nth(2, o0) == r)))))
			},
		)
		stRw := func() any {
			if alTruthy(rmwOk) {
				op1 := alHead(o1)
				if (alTruthy(func() any {
						__xar_case_k := op1
						switch __xar_case_k {
						case 3, 39, 136, 144:
							return true
						default:
							return nil
						}
					}()) &&
					(nth(3, o1) == r) &&
					(!(nth(1, o1) == r)) &&
					(!(nth(1, o1) == s))) {
					return []any{op1, nth(1, o1), nth(2, o1), s}
				} else if (alTruthy(func() any {
						__xar_case_k := op1
						switch __xar_case_k {
						case 41, 43, 45, 188, 248:
							return true
						default:
							return nil
						}
					}()) &&
					(nth(3, o1) == r) &&
					(!(nth(1, o1) == r)) &&
					(!(nth(2, o1) == r)) &&
					(!(nth(1, o1) == s)) &&
					(!(nth(2, o1) == s))) {
					t4 := alTail(alTail(alTail(alTail(o1))))
					if pairp(t4) {
						return []any{op1, nth(1, o1), nth(2, o1), s, alHead(t4)}
					} else {
						return []any{op1, nth(1, o1), nth(2, o1), s}
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if ((!(stRw == nil)) && ((l1 & alWrap(alShl(1, r))) == 0) && ((l1 & alWrap(alShl(1, s))) == 0)) {
			no0 := alCons(o0Op, alCons(s, alTail(alTail(o0))))
			res := xaBeX64LvPrependRewritten(
				[]any{stRw, no0},
				l1,
				alTail(alTail(out)),
				alTail(alTail(outLives)),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			return []any{rem, nth(0, res), nth(1, res), nth(2, res)}
		} else {
			return nil
		}
	}
}

// Extra `setcc; movzx` folds: drop redundant `and r, 1` / `mov d, r; and d, 1`, and fuse spilled `mov [rbp+off], r; test r, r; jcc`.
func xaBeX64LvRwSetccExtra(ins any, rem any, o0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := nth(2, ins)
	if (pairp(alTail(out)) &&
		alTruthy(func() any {
			o1 := nth(1, out)
			l1 := nth(1, outLives)
			return ((alHead(o1) == 31) && (nth(1, o1) == r) && alEqual(nth(2, o1), 1) && ((l1 & 65536) == 0))
		}())) {
		l1 := nth(1, outLives)
		lzx := xaBeX64LvStep(o0, l1, lblToBid, liveInM, callArityM, retMask)
		nlive := ((l1 & (131071 ^ alWrap(alShl(1, r)))) | 65536)
		return []any{
			rem,
			nlive,
			alCons(ins, alCons(o0, alTail(alTail(out)))),
			alCons(lzx, alCons(l1, alTail(alTail(outLives)))),
		}
	} else if (pairp(alTail(out)) &&
		pairp(alTail(alTail(out))) &&
		alTruthy(func() any {
			o1 := nth(1, out)
			o2 := nth(2, out)
			l2 := nth(2, outLives)
			return ((alHead(o1) == 1) &&
				(nth(2, o1) == r) &&
				(alHead(o2) == 31) &&
				(nth(1, o2) == nth(1, o1)) &&
				alEqual(nth(2, o2), 1) &&
				((l2 & 65536) == 0))
		}())) {
		o1 := nth(1, out)
		l2 := nth(2, outLives)
		lmv := xaBeX64LvStep(o1, l2, lblToBid, liveInM, callArityM, retMask)
		lzx := xaBeX64LvStep(o0, lmv, lblToBid, liveInM, callArityM, retMask)
		nlive := ((lmv & (131071 ^ alWrap(alShl(1, r)))) | 65536)
		return []any{
			rem,
			nlive,
			alCons(ins, alCons(o0, alCons(o1, alTail(alTail(alTail(out)))))),
			alCons(lzx, alCons(lmv, alCons(l2, alTail(alTail(alTail(outLives)))))),
		}
	} else if (pairp(alTail(out)) &&
		pairp(alTail(alTail(out))) &&
		pairp(alTail(alTail(alTail(out)))) &&
		alTruthy(func() any {
			o1 := nth(1, out)
			o2 := nth(2, out)
			o3 := nth(3, out)
			l3 := nth(3, outLives)
			return alAnd(
				(alHead(o1) == 3),
				func() any {
					return alAnd(
						(nth(1, o1) == 5),
						func() any {
							return alAnd(
								(nth(3, o1) == r),
								func() any {
									return alAnd(
										(((alHead(o2) == 28) && (nth(1, o2) == r) && (nth(2, o2) == r)) ||
											((alHead(o2) == 10) && (nth(1, o2) == r) && alEqual(nth(2, o2), 0))),
										func() any {
											return alAnd(
												((alHead(o3) == 5) || (alHead(o3) == 6)),
												func() any {
													return alAnd(
														(alEqual(nth(1, o3), "e") || alEqual(nth(1, o3), "ne")),
														func() any {
															return alAnd(
																alOr(alEqual(nth(1, o3), "ne"), func() any { return xaBeX64InvertibleCcP(nth(1, ins)) }),
																func() any {
																	return alAnd(
																		((l3 & 65536) == 0),
																		func() any {
																			return xaBeX64LvTgtFlDeadP(nth(2, o3), lblToBid, liveInM)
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
		}())) {
		o1 := nth(1, out)
		o3 := nth(3, out)
		l3 := nth(3, outLives)
		effCc := func() any { if alEqual(nth(1, o3), "e") { return xaBeX64InvertCc(nth(1, ins)) }; return nth(1, ins) }()
		njcc := []any{alHead(o3), effCc, nth(2, o3)}
		lj := xaBeX64LvStep(njcc, l3, lblToBid, liveInM, callArityM, retMask)
		lst := xaBeX64LvStep(o1, lj, lblToBid, liveInM, callArityM, retMask)
		lzx := xaBeX64LvStep(o0, lst, lblToBid, liveInM, callArityM, retMask)
		nlive := ((lst & (131071 ^ alWrap(alShl(1, r)))) | 65536)
		return []any{
			rem,
			nlive,
			alCons(ins, alCons(o0, alCons(o1, alCons(njcc, alTail(alTail(alTail(alTail(out)))))))),
			alCons(lzx, alCons(lst, alCons(lj, alCons(l3, alTail(alTail(alTail(alTail(outLives)))))))),
		}
	} else {
		return nil
	}
}

// Scan up to `steps` straight-line ops after `(3 5 off src)` for its matching block-local load `(2 dst 5 off)`.
// local
func xaBeX64LvPlsFind(xs any, ls any, off any, steps any, rwAcc any, midRev any) any {
	if ((xs == nil) || (steps <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		lx := alHead(ls)
		if ((alHead(x) == 2) &&
			(nth(2, x) == 5) &&
			(nth(3, x) == off) &&
			(!(nth(1, x) == 4)) &&
			(!(nth(1, x) == 5))) {
			return []any{nth(1, x), midRev, lx, alTail(xs), alTail(ls), rwAcc}
		} else {
			rw := xaBeX64LvEmgRwMask(x, off)
			if (rw < 0) {
				return nil
			} else {
				return xaBeX64LvPlsFind(
					alTail(xs),
					alTail(ls),
					off,
					alWrap((steps - 1)),
					(rwAcc | rw),
					alCons(x, midRev),
				)
			}
		}
	}
}

// Promote a strictly block-local 1-to-1 raw stack slot `(3 5 off src) <0..16 ops> (2 dst 5 off)` into a free
// caller-saved GPR (or directly reuse untouched `src`/`dst`), deleting both stack store and stack load.
// local
func xaBeX64LvPromLocalSlot(ins any, out any, outLives any, localSlotM any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	off := nth(2, ins)
	src := nth(3, ins)
	if ((localSlotM == nil) ||
		(!(nth(1, ins) == 5)) ||
		(src == 4) ||
		(src == 5) ||
		(!(alHas(localSlotM, off)))) {
		return nil
	} else {
		hit := xaBeX64LvPlsFind(out, outLives, off, 16, 0, nil)
		if (hit == nil) {
			return nil
		} else {
			dst := nth(0, hit)
			midRev := nth(1, hit)
			lLd := nth(2, hit)
			tailO := nth(3, hit)
			tailL := nth(4, hit)
			rwAll := nth(5, hit)
			f := func() any {
				if ((!(src == 11)) && ((rwAll & alWrap(alShl(1, src))) == 0)) {
					return src
				} else if (alTruthy(xaBeX64LvCallerGprP(dst)) && ((rwAll & alWrap(alShl(1, dst))) == 0)) {
					return dst
				} else {
					return xaBeX64LvPickFreeSc(-1, (lLd | rwAll), []any{10, 8, 9, 7, 6, 2, 1, 0})
				}
			}()
			if (f < 0) {
				return nil
			} else {
				w0 := func() any { if (dst == f) { return midRev }; return alCons([]any{1, dst, f}, midRev) }()
				w1 := func() any { if (f == src) { return w0 }; return xaAppendFast(w0, []any{[]any{1, f, src}}) }()
				return xaBeX64LvPrependRewritten(w1, lLd, tailO, tailL, lblToBid, liveInM, callArityM, retMask)
			}
		}
	}
}

// Scan IR for forward `(140 cc r); (141 r); [(3 5 off r);] (5/6 jcc L_tgt)` where `L_tgt` is a forward no-fallthrough
// single-predecessor block (`pos[L_tgt] > pos[jcc]`, `jcnt == 1`), regardless of `cold-first`.
// local
func xaBeX64SscScan(xs any, idx any, prevNf any, posM any, nfM any, jcntM any, badM any, candM any) any {
	if (xs == nil) {
		return []any{posM, nfM, jcntM, badM, candM}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 60) || (op == 46)) {
			return nil
		} else if (op == 0) {
			lbl := alHead(alTail(ins))
			return xaBeX64SscScan(
				r1,
				alWrap((idx + 1)),
				nil,
				alPut(posM, lbl, idx),
				func() any { if alTruthy(prevNf) { return alPut(nfM, lbl, true) }; return nfM }(),
				jcntM,
				badM,
				candM,
			)
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			return xaBeX64SscScan(
				r1,
				alWrap((idx + 1)),
				nil,
				posM,
				nfM,
				alPut(jcntM, tgt, alWrap((func() any { if alHas(jcntM, tgt) { return alGet(jcntM, tgt) }; return 0 }() + 1))),
				badM,
				candM,
			)
		} else if (op == 7) {
			tgt := alHead(alTail(ins))
			return xaBeX64SscScan(
				r1,
				alWrap((idx + 1)),
				true,
				posM,
				nfM,
				alPut(jcntM, tgt, alWrap((func() any { if alHas(jcntM, tgt) { return alGet(jcntM, tgt) }; return 0 }() + 1))),
				badM,
				candM,
			)
		} else if ((op == 8) || (op == 9) || (op == 17) || (op == 47)) {
			return xaBeX64SscScan(
				r1,
				alWrap((idx + 1)),
				(op == 8),
				posM,
				nfM,
				jcntM,
				alPut(badM, alHead(alTail(ins)), true),
				candM,
			)
		} else if ((op == 15) || (op == 16)) {
			return xaBeX64SscScan(
				r1,
				alWrap((idx + 1)),
				nil,
				posM,
				nfM,
				jcntM,
				alPut(badM, nth(2, ins), true),
				candM,
			)
		} else if ((op == 140) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 141) &&
			(nth(1, alHead(r1)) == nth(2, ins)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5)) &&
			pairp(alTail(r1))) {
			cc := nth(1, ins)
			r := nth(2, ins)
			r2 := alTail(r1)
			x2 := alHead(r2)
			spP := ((alHead(x2) == 3) && (nth(1, x2) == 5) && (nth(3, x2) == r) && pairp(alTail(r2)))
			jins := func() any { if alTruthy(spP) { return alHead(alTail(r2)) }; return x2 }()
			jop := alHead(jins)
			if (((jop == 5) || (jop == 6)) &&
				alTruthy(xaBeX64PeepLocalLblP(nth(2, jins))) &&
				(alEqual(nth(1, jins), cc) ||
					(alTruthy(xaBeX64InvertibleCcP(cc)) && alEqual(nth(1, jins), xaBeX64InvertCc(cc))))) {
				tgt := nth(2, jins)
				tk := func() any { if alEqual(nth(1, jins), cc) { return 1 }; return 0 }()
				ft := alWrap((1 - tk))
				ent := []any{r, ft, tk, func() any { if alTruthy(spP) { return nth(2, x2) }; return nil }(), nil, idx}
				return xaBeX64SscScan(r1, alWrap((idx + 1)), nil, posM, nfM, jcntM, badM, alPut(candM, tgt, ent))
			} else {
				return xaBeX64SscScan(r1, alWrap((idx + 1)), nil, posM, nfM, jcntM, badM, candM)
			}
		} else {
			return xaBeX64SscScan(r1, alWrap((idx + 1)), (op == 21), posM, nfM, jcntM, badM, candM)
		}
	}
}

// Keep only forward targets (`pos[lbl] > jcc-idx`) with `jcnt == 1`, no fallthrough, and not in `bad-m`.
// local
func xaBeX64SscKeep(ks any, posM any, nfM any, jcntM any, badM any, candM any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		lbl := alHead(ks)
		ent := alGet(candM, lbl)
		return xaBeX64SscKeep(
			alTail(ks),
			posM,
			nfM,
			jcntM,
			badM,
			candM,
			func() any {
				if (alHas(nfM, lbl) &&
					alHas(posM, lbl) &&
					(alGet(posM, lbl) > nth(5, ent)) &&
					alEqual(alGet(jcntM, lbl), 1) &&
					(!(alHas(badM, lbl)))) {
					return alPut(acc, lbl, ent)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Fail-closed forward check proving GPR `r` is dead along `xs` (using precomputed `live-in-m` at branch/label boundaries).
// local
func xaBeX64SscDeadAfter(xs any, r any, rbit any, lblToBid any, liveInM any, lim any) any {
	if ((xs == nil) || (lim <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (op == 0) {
			tin := xaBeX64LvTgtIn(alHead(alTail(x)), lblToBid, liveInM)
			if (tin >= 0) {
				return ((tin & rbit) == 0)
			} else {
				return xaBeX64SscDeadAfter(alTail(xs), r, rbit, lblToBid, liveInM, alWrap((lim - 1)))
			}
		} else if ((op == 5) || (op == 6)) {
			tin := xaBeX64LvTgtIn(nth(2, x), lblToBid, liveInM)
			if ((tin >= 0) && ((tin & rbit) == 0)) {
				return xaBeX64SscDeadAfter(alTail(xs), r, rbit, lblToBid, liveInM, alWrap((lim - 1)))
			} else {
				return nil
			}
		} else if (op == 7) {
			tin := xaBeX64LvTgtIn(alHead(alTail(x)), lblToBid, liveInM)
			return ((tin >= 0) && ((tin & rbit) == 0))
		} else if alTruthy(xaBeX64LvOvwNoReadP(x, r)) {
			return true
		} else if ((op == 9) &&
			(r == 11) &&
			(!(alEqual(nth(1, x), "rt_tail_guard"))) &&
			(!(alEqual(nth(1, x), "rt_tail_guard_chk")))) {
			return true
		} else {
			rw := xaBeX64LvEmgRwMask(x, 1)
			if ((rw >= 0) && ((rw & rbit) == 0)) {
				return xaBeX64SscDeadAfter(alTail(xs), r, rbit, lblToBid, liveInM, alWrap((lim - 1)))
			} else {
				return nil
			}
		}
	}
}

// Rewrite `setcc; movzx; [store;] jcc L_tgt` -> `jcc L_tgt; mov r, ft; [store]` (or `movq $ft, [rbp+off]` when
// `r` is proved dead) and prepend `mov r, tk; [store]` (or `movq $tk, [rbp+off]`) at `L_tgt`, widening short
// branches (6 -> 5, 8 -> 7) across the rewritten function so added bytes stay within rel32 range.
// local
func xaBeX64SscRw(xs any, keepM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 6) {
			return xaBeX64SscRw(r1, keepM, alCons([]any{5, nth(1, ins), nth(2, ins)}, acc))
		} else if (op == 8) {
			return xaBeX64SscRw(r1, keepM, alCons([]any{7, alHead(alTail(ins))}, acc))
		} else if ((op == 0) && alHas(keepM, alHead(alTail(ins)))) {
			ent := alGet(keepM, alHead(alTail(ins)))
			r := nth(0, ent)
			tk := nth(2, ent)
			off := nth(3, ent)
			deadR := nth(4, ent)
			if ((!(off == nil)) && alTruthy(deadR)) {
				return xaBeX64SscRw(r1, keepM, alCons([]any{142, 5, off, tk}, alCons(ins, acc)))
			} else if (!(off == nil)) {
				return xaBeX64SscRw(r1, keepM, alCons([]any{3, 5, off, r}, alCons([]any{4, r, tk}, alCons(ins, acc))))
			} else {
				return xaBeX64SscRw(r1, keepM, alCons([]any{4, r, tk}, alCons(ins, acc)))
			}
		} else if ((op == 140) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 141) &&
			(nth(1, alHead(r1)) == nth(2, ins)) &&
			pairp(alTail(r1))) {
			r := nth(2, ins)
			r2 := alTail(r1)
			x2 := alHead(r2)
			spP := ((alHead(x2) == 3) && (nth(1, x2) == 5) && (nth(3, x2) == r) && pairp(alTail(r2)))
			jins0 := func() any { if alTruthy(spP) { return alHead(alTail(r2)) }; return x2 }()
			jins := func() any { if (alHead(jins0) == 6) { return []any{5, nth(1, jins0), nth(2, jins0)} }; return jins0 }()
			after := func() any { if alTruthy(spP) { return alTail(alTail(r2)) }; return alTail(r2) }()
			ent := func() any { if ((alHead(jins0) == 5) || (alHead(jins0) == 6)) { return alGet(keepM, nth(2, jins0)) }; return nil }()
			if ((!(ent == nil)) &&
				(nth(0, ent) == r) &&
				alEqual(nth(3, ent), func() any { if alTruthy(spP) { return nth(2, x2) }; return nil }())) {
				ft := nth(1, ent)
				off := nth(3, ent)
				deadR := nth(4, ent)
				if ((!(off == nil)) && alTruthy(deadR)) {
					return xaBeX64SscRw(after, keepM, alCons([]any{142, 5, off, ft}, alCons(jins, acc)))
				} else if (!(off == nil)) {
					return xaBeX64SscRw(
						after,
						keepM,
						alCons([]any{3, 5, off, r}, alCons([]any{4, r, ft}, alCons(jins, acc))),
					)
				} else {
					return xaBeX64SscRw(after, keepM, alCons([]any{4, r, ft}, alCons(jins, acc)))
				}
			} else {
				return xaBeX64SscRw(r1, keepM, alCons(ins, acc))
			}
		} else {
			return xaBeX64SscRw(r1, keepM, alCons(ins, acc))
		}
	}
}

// Annotate each spilled `keep-m` entry with whether `r` is proved dead after `jcc` on both fallthrough and `L_tgt`.
// local
func xaBeX64SscAnnotate(xs any, km any, lblToBid any, liveInM any) any {
	if (xs == nil) {
		return km
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 140) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 141) &&
			(nth(1, alHead(r1)) == nth(2, ins)) &&
			pairp(alTail(r1))) {
			r := nth(2, ins)
			r2 := alTail(r1)
			x2 := alHead(r2)
			spP := ((alHead(x2) == 3) && (nth(1, x2) == 5) && (nth(3, x2) == r) && pairp(alTail(r2)))
			jins := func() any { if alTruthy(spP) { return alHead(alTail(r2)) }; return x2 }()
			after := func() any { if alTruthy(spP) { return alTail(alTail(r2)) }; return alTail(r2) }()
			tgt := func() any { if ((alHead(jins) == 5) || (alHead(jins) == 6)) { return nth(2, jins) }; return nil }()
			ent := func() any { if (tgt == nil) { return nil }; return alGet(km, tgt) }()
			if (alTruthy(spP) && (!(ent == nil)) && (nth(0, ent) == r) && alEqual(nth(3, ent), nth(2, x2))) {
				rbit := alWrap(alShl(1, r))
				tin := xaBeX64LvTgtIn(tgt, lblToBid, liveInM)
				dr := alAnd(
					(tin >= 0),
					func() any {
						return alAnd(
							((tin & rbit) == 0),
							func() any {
								return xaBeX64SscDeadAfter(after, r, rbit, lblToBid, liveInM, 24)
							},
						)
					},
				)
				return xaBeX64SscAnnotate(
					after,
					alPut(km, tgt, []any{nth(0, ent), nth(1, ent), nth(2, ent), nth(3, ent), dr, nth(5, ent)}),
					lblToBid,
					liveInM,
				)
			} else {
				return xaBeX64SscAnnotate(r1, km, lblToBid, liveInM)
			}
		} else {
			return xaBeX64SscAnnotate(r1, km, lblToBid, liveInM)
		}
	}
}

// Sink `setcc; movzx; [mov [rbp+off], r;] jcc L_tgt` into `jcc L_tgt; mov r, 0/1` (or `movq $0/1, [rbp+off]`
// when `r` is proved dead) + target counterpart, enabling `cmp + jcc` macro-fusion on the hot path.
func xaBeX64LvSinkSetccCold(irList any, coldFirst any, lblToBid any, liveInM any) any {
	if (irList == nil) {
		return irList
	} else {
		sc := xaBeX64SscScan(
			irList,
			0,
			nil,
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		if ((sc == nil) || (alLen(alVecRef(sc, 4)) == 0)) {
			return irList
		} else {
			km0 := xaBeX64SscKeep(
				mapKeys(alVecRef(sc, 4)),
				alVecRef(sc, 0),
				alVecRef(sc, 1),
				alVecRef(sc, 2),
				alVecRef(sc, 3),
				alVecRef(sc, 4),
				map[any]any{},
			)
			if (alLen(km0) == 0) {
				return irList
			} else {
				return xaBeX64SscRw(
					irList,
					func() any { if ((lblToBid == nil) || (liveInM == nil)) { return km0 }; return xaBeX64SscAnnotate(irList, km0, lblToBid, liveInM) }(),
					nil,
				)
			}
		}
	}
}

// Scan up to `steps` non-flag-reading ops past a zeroed reg `r` (`mov r, 0` / `xor r, r`) for `(28 r r); (5 "e"/"ne" L)`
// when `r` is unmodified in between and flags die after the branch. Returns `(list rev-mid post-live tail-out tail-lives)`.
// local
func xaBeX64LvZtestOkP(x any, rBit any) any {
	return alAnd(
		func() any {
			__xar_case_k := alHead(x)
			switch __xar_case_k {
			case 1, 2, 3, 4, 11, 12, 14, 27, 34, 35, 36:
				return true
			default:
				return nil
			}
		}(),
		func() any {
			return func() any {
				rw := xaBeX64LvEmgRwMask(x, 1)
				return ((rw >= 0) && ((rw & rBit) == 0))
			}()
		},
	)
}

// local
func xaBeX64LvZtestScan(r any, rBit any, xs any, ls any, steps int64, midRev any, lblToBid any, liveInM any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else {
		x := alHead(xs)
		x1 := alHead(alTail(xs))
		l1 := alHead(alTail(ls))
		if ((alHead(x) == 28) &&
			(nth(1, x) == r) &&
			(nth(2, x) == r) &&
			((alHead(x1) == 5) || (alHead(x1) == 6)) &&
			(alEqual(nth(1, x1), "ne") ||
				(alEqual(nth(1, x1), "e") && alTruthy(xaBeX64LvTgtFlDeadP(nth(2, x1), lblToBid, liveInM)))) &&
			((l1 & 65536) == 0)) {
			return []any{
				func() any { if alEqual(nth(1, x1), "ne") { return midRev }; return alCons([]any{7, nth(2, x1)}, midRev) }(),
				l1,
				alTail(alTail(xs)),
				alTail(alTail(ls)),
			}
		} else if (steps <= 0) {
			return nil
		} else if alTruthy(xaBeX64LvZtestOkP(x, rBit)) {
			return xaBeX64LvZtestScan(
				r,
				rBit,
				alTail(xs),
				alTail(ls),
				alWrap((steps - 1)),
				alCons(x, midRev),
				lblToBid,
				liveInM,
			)
		} else {
			return nil
		}
	}
}

// local
func xaBeX64LvFoldZeroTest(ins any, rem any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	r := nth(1, ins)
	if ((r == 4) || (r == 5)) {
		return nil
	} else {
		hit := xaBeX64LvZtestScan(r, alWrap(alShl(1, r)), out, outLives, 6, nil, lblToBid, liveInM)
		if (hit == nil) {
			return nil
		} else {
			res := xaBeX64LvPrependRewritten(
				nth(0, hit),
				nth(1, hit),
				nth(2, hit),
				nth(3, hit),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
			)
			nlive := nth(0, res)
			nout := nth(1, res)
			nlives := nth(2, res)
			rLive := (!((nlive & alWrap(alShl(1, r))) == 0))
			dropOk := ((!alTruthy(rLive)) && ((alHead(ins) == 4) || ((nlive & 65536) == 0)))
			if (!alTruthy(dropOk)) {
				nl2 := xaBeX64LvStep(ins, nlive, lblToBid, liveInM, callArityM, retMask)
				return []any{rem, nl2, alCons(ins, nout), alCons(nlive, nlives)}
			} else {
				return []any{rem, nlive, nout, nlives}
			}
		}
	}
}

// Dispatch extra per-opcode backward liveness folds (emergency-scratch elimination, block-local raw slot promotion,
// imm ALU/store, zero-reg test-branch fold, narrow unscaling, distributive `shl`, and dead `movsx` before narrow store).
func xaBeX64LvRwExtra(ins any, op any, rem any, o0 any, o0Op any, l0 any, out any, outLives any, lblToBid any, liveInM any, callArityM any, retMask any, localSlotM any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 3:
		e := xaBeX64LvElimEmgSc(ins, out, outLives, localSlotM, lblToBid, liveInM, callArityM, retMask)
		if (!(e == nil)) {
			return []any{rem, nth(0, e), nth(1, e), nth(2, e)}
		} else {
			p := xaBeX64LvPromLocalSlot(ins, out, outLives, localSlotM, lblToBid, liveInM, callArityM, retMask)
			if (p == nil) {
				return nil
			} else {
				return []any{rem, nth(0, p), nth(1, p), nth(2, p)}
			}
		}
	case 1:
		return xaBeX64LvFoldBtMask(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
	case 4:
		zt := func() any { if alEqual(nth(2, ins), 0) { return xaBeX64LvFoldZeroTest(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask) }; return nil }()
		if (!(zt == nil)) {
			return zt
		} else {
			cb := xaBeX64LvFoldCmovBool(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
			if (!(cb == nil)) {
				return cb
			} else {
				return xaBeX64LvFoldImmAlu(ins, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
			}
		}
	case 27, 163:
		if (nth(1, ins) == nth(2, ins)) {
			return xaBeX64LvFoldZeroTest(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
		} else {
			return nil
		}
	case 38, 40, 42, 120, 135, 245, 246, 247, 261:
		return xaBeX64LvUnscaleNarrow(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
	case 34:
		return xaBeX64LvFoldShlDist(ins, rem, out, outLives, lblToBid, liveInM, callArityM, retMask)
	case 145:
		return xaBeX64LvFoldSextStore(ins, rem, o0, l0, out, outLives, lblToBid, liveInM, callArityM, retMask)
	default:
		return nil
	}
}

// Scan function `xs` once: returns nil if indirect `jmp-r` (60) exists, else `(cons t slot-ok-p)` where `slot-ok-p`
// proves every frame access is an aligned 8-byte `(2/3/142)` slot access with zero `rbp`/`rsp` escapes.
func xaBeX64LrFnOk(xs any, gcLo any, safeMin any, slotOk any) any {
	if (xs == nil) {
		return alCons(true, slotOk)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (op == 60) {
			return nil
		} else if (!alTruthy(slotOk)) {
			return xaBeX64LrFnOk(r1, gcLo, safeMin, nil)
		} else if (((op == 2) || (op == 3) || (op == 142)) &&
			(func() any { if (op == 2) { return nth(2, ins) }; return nth(1, ins) }() == 5) &&
			((op == 142) ||
				alTruthy(xaBeX64LrGprP(func() any { if (op == 2) { return nth(1, ins) }; return nth(3, ins) }())))) {
			off := func() any { if (op == 2) { return nth(3, ins) }; return nth(2, ins) }()
			return xaBeX64LrFnOk(r1, gcLo, safeMin, (((off & 7) == 0) && ((off >= gcLo) || (off >= safeMin))))
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 0, 5, 6, 7, 8, 9, 20, 21, 46, 47, 48, 49, 50, 51, 52, 53, 68, 75, 82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102, 103, 104, 105, 108, 109, 110, 112, 113, 116, 117, 118, 119, 123, 124, 125, 129, 130, 131, 133, 150, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 186, 191, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 227, 228, 229, 230, 231, 232, 233, 234, 237, 239, 240, 241, 242, 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 262, 264, 265:
				return nil
			case 54, 55, 243, 244:
				return true
			case 1:
				return ((!(alEqual(ins, []any{1, 5, 4}))) &&
					(!(alEqual(ins, []any{1, 4, 5}))) &&
					(!(alTruthy(xaBeX64LrGprP(nth(1, ins))) && alTruthy(xaBeX64LrGprP(nth(2, ins))))))
			case 14:
				return (!((alTruthy(xaBeX64LrGprP(nth(1, ins))) && alTruthy(xaBeX64LrGprP(nth(2, ins)))) ||
					((alEqual(ins, []any{14, 11, 4, 8}) || alEqual(ins, []any{14, 11, 5, 16})) &&
						pairp(r1) &&
						alEqual(alHead(r1), []any{71, 224, 11})) ||
					(alEqual(ins, []any{14, 9, 5, 16}) && pairp(r1) && alEqual(alHead(r1), []any{71, 224, 9})) ||
					(alTruthy(xaBeX64LrGprP(nth(1, ins))) &&
						(nth(2, ins) == 5) &&
						(nth(3, ins) >= gcLo) &&
						pairp(r1) &&
						((alHead(alHead(r1)) == 9) ||
							(alEqual(alHead(r1), []any{163, 11, 11}) &&
								pairp(alTail(r1)) &&
								alEqual(alHead(alTail(r1)), []any{71, 224, 11}) &&
								pairp(alTail(alTail(r1))) &&
								(alHead(nth(2, r1)) == 9))))))
			case 18:
				return ((nth(1, ins) == 4) ||
					((nth(1, ins) == 5) && (!(pairp(r1) && alEqual(alHead(r1), []any{1, 5, 4})))))
			case 11, 12:
				return (nth(1, ins) == 5)
			case 19:
				return (nth(1, ins) == 4)
			case 22:
				return ((!(alEqual(ins, []any{22, 4, 11}))) &&
					(!(alEqual(ins, []any{22, 9, 4}))) &&
					(!(alTruthy(xaBeX64LrGprP(nth(1, ins))) && alTruthy(xaBeX64LrGprP(nth(2, ins))))))
			case 4, 10, 13, 15, 16, 31, 32, 33, 34, 35, 36, 57, 58, 59, 61, 62, 63, 64, 65, 66, 67, 70, 80, 84, 93, 96, 98, 107, 115, 122, 128, 132, 137, 138, 141, 142, 151, 177, 178, 183, 207, 235, 236, 238, 260:
				return (!(alTruthy(xaBeX64LrGprP(nth(1, ins)))))
			case 17, 71, 79, 81, 92, 95, 97, 106, 111, 114, 121, 126, 127, 134, 140, 171, 259:
				return (!(alTruthy(xaBeX64LrGprP(nth(2, ins)))))
			case 2, 23, 24, 25, 26, 27, 28, 29, 30, 37, 38, 56, 69, 77, 78, 135, 139, 143, 163, 189, 211, 245, 261:
				return (!(alTruthy(xaBeX64LrGprP(nth(1, ins))) && alTruthy(xaBeX64LrGprP(nth(2, ins)))))
			case 3, 39, 72, 73, 74, 136, 144:
				return (!(alTruthy(xaBeX64LrGprP(nth(1, ins))) && alTruthy(xaBeX64LrGprP(nth(3, ins)))))
			case 76, 145, 196, 197, 210:
				return (!(alTruthy(xaBeX64LrGprP(nth(2, ins))) && alTruthy(xaBeX64LrGprP(nth(3, ins)))))
			case 40, 41, 42, 43, 44, 45, 120, 148, 187, 188, 190, 246, 247, 248:
				return (!(alTruthy(xaBeX64LrGprP(nth(1, ins))) &&
					alTruthy(xaBeX64LrGprP(nth(2, ins))) &&
					alTruthy(xaBeX64LrGprP(nth(3, ins)))))
			default:
				return true
			}
		}()) {
			return xaBeX64LrFnOk(r1, gcLo, safeMin, nil)
		} else {
			return xaBeX64LrFnOk(r1, gcLo, safeMin, slotOk)
		}
	}
}

// True when raw frame slot `[rbp+off]` is never loaded (`op 2`) outside single-block loop `(0 lh)..(5/6 "l" lh)`.
func xaBeX64StSlotOutOk(xs any, lh any, off any, st int64) any {
	if (xs == nil) {
		return (st == 2)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) && alEqual(nth(1, ins), lh)) {
			if (st == 0) {
				return xaBeX64StSlotOutOk(alTail(xs), lh, off, 1)
			} else {
				return nil
			}
		} else if ((st == 1) && ((op == 5) || (op == 6)) && alEqual(nth(1, ins), "l") && alEqual(nth(2, ins), lh)) {
			return xaBeX64StSlotOutOk(alTail(xs), lh, off, 2)
		} else if ((!(st == 1)) && (op == 2) && (nth(2, ins) == 5) && (nth(3, ins) == off)) {
			return nil
		} else {
			return xaBeX64StSlotOutOk(alTail(xs), lh, off, st)
		}
	}
}

// True when GPR `r` is neither `rsp` (4) nor `rbp` (5).
// local
func xaBeX64LrGprP(r any) any {
	return ((!(r == 4)) && (!(r == 5)))
}

// Classify one straight-line loop-header prefix instruction into `(list rmask wmask wflags rslot wslot sink-ok)`, or nil.
// local
func xaBeX64LrInsInfo(ins any, gcLo any, safeMin any, initBad any, slotOk any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 14:
		d := nth(1, ins)
		s := nth(2, ins)
		if (alTruthy(xaBeX64LrGprP(d)) && alTruthy(xaBeX64LrGprP(s))) {
			return []any{alWrap(alShl(1, s)), alWrap(alShl(1, d)), nil, nil, nil, true}
		} else {
			return nil
		}
	case 4:
		d := nth(1, ins)
		if alTruthy(xaBeX64LrGprP(d)) {
			return []any{0, alWrap(alShl(1, d)), nil, nil, nil, true}
		} else {
			return nil
		}
	case 163:
		d := nth(1, ins)
		if ((d == nth(2, ins)) && alTruthy(xaBeX64LrGprP(d))) {
			return []any{0, alWrap(alShl(1, d)), true, nil, nil, true}
		} else {
			return nil
		}
	case 10, 13:
		r := nth(1, ins)
		if alTruthy(xaBeX64LrGprP(r)) {
			return []any{alWrap(alShl(1, r)), 0, true, nil, nil, nil}
		} else {
			return nil
		}
	case 22, 28, 263:
		a := nth(1, ins)
		b := nth(2, ins)
		if (alTruthy(xaBeX64LrGprP(a)) && alTruthy(xaBeX64LrGprP(b))) {
			return []any{(alWrap(alShl(1, a)) | alWrap(alShl(1, b))), 0, true, nil, nil, nil}
		} else {
			return nil
		}
	case 11, 12, 31, 32, 33, 61, 62:
		d := nth(1, ins)
		if alTruthy(xaBeX64LrGprP(d)) {
			return []any{alWrap(alShl(1, d)), alWrap(alShl(1, d)), (!(op == 62)), nil, nil, true}
		} else {
			return nil
		}
	case 34, 35, 36, 183:
		d := nth(1, ins)
		k := nth(2, ins)
		if (alTruthy(xaBeX64LrGprP(d)) && numberp(k)) {
			return []any{alWrap(alShl(1, d)), alWrap(alShl(1, d)), (!((k & 63) == 0)), nil, nil, true}
		} else {
			return nil
		}
	case 23, 24, 25, 26, 27, 37:
		d := nth(1, ins)
		s := nth(2, ins)
		if (alTruthy(xaBeX64LrGprP(d)) && alTruthy(xaBeX64LrGprP(s))) {
			return []any{
				func() any { if ((op == 27) && (d == s)) { return 0 }; return (alWrap(alShl(1, d)) | alWrap(alShl(1, s))) }(),
				alWrap(alShl(1, d)),
				true,
				nil,
				nil,
				true,
			}
		} else {
			return nil
		}
	case 77:
		d := nth(1, ins)
		s := nth(2, ins)
		if (alTruthy(xaBeX64LrGprP(d)) && alTruthy(xaBeX64LrGprP(s))) {
			return []any{alWrap(alShl(1, s)), alWrap(alShl(1, d)), true, nil, nil, true}
		} else {
			return nil
		}
	case 148:
		d := nth(1, ins)
		b := nth(2, ins)
		x := nth(3, ins)
		if (alTruthy(xaBeX64LrGprP(d)) && alTruthy(xaBeX64LrGprP(b)) && alTruthy(xaBeX64LrGprP(x))) {
			return []any{(alWrap(alShl(1, b)) | alWrap(alShl(1, x))), alWrap(alShl(1, d)), nil, nil, nil, true}
		} else {
			return nil
		}
	case 2:
		d := nth(1, ins)
		off := nth(3, ins)
		if (alTruthy(slotOk) &&
			(nth(2, ins) == 5) &&
			alTruthy(xaBeX64LrGprP(d)) &&
			(off < -8) &&
			(off >= safeMin) &&
			((off & 7) == 0)) {
			return []any{0, alWrap(alShl(1, d)), nil, off, nil, true}
		} else {
			return nil
		}
	case 3:
		off := nth(2, ins)
		s := nth(3, ins)
		if (alTruthy(slotOk) &&
			(nth(1, ins) == 5) &&
			alTruthy(xaBeX64LrGprP(s)) &&
			(off < gcLo) &&
			(off >= safeMin) &&
			((off & 7) == 0) &&
			(!(alHas(initBad, off)))) {
			return []any{alWrap(alShl(1, s)), 0, nil, nil, off, true}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Parse top-tested loop prefix up to `(5/6 cc L_exit)` (1..16 allowed prefix ops); returns `(list p-rev jcc rest)` or nil.
// local
func xaBeX64LrParseHdr(xs any, lh any, k any, gcLo any, safeMin any, initBad any, slotOk any, pRev any) any {
	if ((xs == nil) || (k > 16)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 5) || (op == 6)) &&
			(k > 0) &&
			alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) &&
			(!(alEqual(nth(2, ins), lh)))) {
			return []any{pRev, ins, alTail(xs)}
		} else if (!(xaBeX64LrInsInfo(ins, gcLo, safeMin, initBad, slotOk) == nil)) {
			return xaBeX64LrParseHdr(
				alTail(xs),
				lh,
				alWrap((k + 1)),
				gcLo,
				safeMin,
				initBad,
				slotOk,
				alCons(ins, pRev),
			)
		} else {
			return nil
		}
	}
}

// Collect a call-free single-block loop body up to `(7/8 lh)` (1..160 ops), tracking frame slots read-before-write.
// local
func xaBeX64LrScanBody(xs any, lh any, n any, coldFirst any, wslots any, rslots any, acc any) any {
	if ((xs == nil) || (n > 160)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (pairp(coldFirst) && alEqual(ins, coldFirst)) {
			return nil
		} else if (((op == 7) || (op == 8)) && alEqual(nth(1, ins), lh) && (n > 0)) {
			return []any{acc, rslots, alTail(xs)}
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 0, 5, 6, 7, 8, 9, 21, 53, 59, 60, 75:
				return true
			default:
				return nil
			}
		}()) {
			return nil
		} else if (((op == 3) || (op == 142)) && (nth(1, ins) == 5)) {
			return xaBeX64LrScanBody(
				alTail(xs),
				lh,
				alWrap((n + 1)),
				coldFirst,
				alPut(wslots, nth(2, ins), true),
				rslots,
				alCons(ins, acc),
			)
		} else if ((op == 2) && (nth(2, ins) == 5)) {
			off := nth(3, ins)
			return xaBeX64LrScanBody(
				alTail(xs),
				lh,
				alWrap((n + 1)),
				coldFirst,
				wslots,
				func() any { if alHas(wslots, off) { return rslots }; return alPut(rslots, off, true) }(),
				alCons(ins, acc),
			)
		} else {
			return xaBeX64LrScanBody(alTail(xs), lh, alWrap((n + 1)), coldFirst, wslots, rslots, alCons(ins, acc))
		}
	}
}

// Compute exact 17-bit liveness at entry of reversed body `b-rev` starting from `live-out`.
// local
func xaBeX64LrBodyLive(bRev any, live any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if (bRev == nil) {
		return live
	} else {
		return xaBeX64LrBodyLive(
			alTail(bRev),
			xaBeX64LvStep(alHead(bRev), live, lblToBid, liveInM, callArityM, retMask),
			lblToBid,
			liveInM,
			callArityM,
			retMask,
		)
	}
}

// Backward slice of reversed header prefix `p-rev` into `(cons p-loop-fwd p-exit-fwd)` given `(need-m, need-sl)`.
// local
func xaBeX64LrSlice(pRev any, gcLo any, safeMin any, initBad any, slotOk any, needM any, needSl any, kAcc any, eAcc any) any {
	if (pRev == nil) {
		return alCons(kAcc, eAcc)
	} else {
		ins := alHead(pRev)
		inf := xaBeX64LrInsInfo(ins, gcLo, safeMin, initBad, slotOk)
		rm := nth(0, inf)
		wm := nth(1, inf)
		wf := nth(2, inf)
		rs := nth(3, inf)
		ws := nth(4, inf)
		if ((!(alTruthy(nth(5, inf)))) ||
			(!((wm & needM) == 0)) ||
			(alTruthy(wf) && (!((needM & 65536) == 0))) ||
			((!(ws == nil)) && alHas(needSl, ws))) {
			return xaBeX64LrSlice(
				alTail(pRev),
				gcLo,
				safeMin,
				initBad,
				slotOk,
				((needM & (131071 ^ (wm | func() any { if alTruthy(wf) { return 65536 }; return 0 }()))) | rm),
				func() any {
					ns0 := func() any { if (ws == nil) { return needSl }; return alDel(needSl, ws) }()
					if (rs == nil) {
						return ns0
					} else {
						return alPut(ns0, rs, true)
					}
				}(),
				alCons(ins, kAcc),
				eAcc,
			)
		} else {
			return xaBeX64LrSlice(
				alTail(pRev),
				gcLo,
				safeMin,
				initBad,
				slotOk,
				needM,
				needSl,
				kAcc,
				alCons(ins, eAcc),
			)
		}
	}
}

// Fetch symbolic GPR value `r` from `reg-m` (defaulting to `(r <id>)`).
// local
func xaBeX64LrRg(regM any, r any) any {
	if alHas(regM, r) {
		return alGet(regM, r)
	} else {
		return []any{alSym("r"), r}
	}
}

// Fetch symbolic frame-slot value `off` from `slot-m` (defaulting to `(s <off>)`).
// local
func xaBeX64LrSg(slotM any, off any) any {
	if alHas(slotM, off) {
		return alGet(slotM, off)
	} else {
		return []any{alSym("s"), off}
	}
}

// Symbolically execute allowed prefix ops `xs` into `(list reg-m slot-m fl wslots)` for translation validation.
// local
func xaBeX64LrSymRun(xs any, regM any, slotM any, fl any, wsl any) any {
	if (xs == nil) {
		return []any{regM, slotM, fl, wsl}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 1:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), xaBeX64LrRg(regM, nth(2, ins))),
				slotM,
				fl,
				wsl,
			)
		case 4:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), []any{alSym("k"), nth(2, ins)}),
				slotM,
				fl,
				wsl,
			)
		case 163:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), []any{alSym("k"), 0}),
				slotM,
				[]any{alSym("z")},
				wsl,
			)
		case 14:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), []any{14, xaBeX64LrRg(regM, nth(2, ins)), nth(3, ins)}),
				slotM,
				fl,
				wsl,
			)
		case 10, 13:
			return xaBeX64LrSymRun(
				alTail(xs),
				regM,
				slotM,
				[]any{op, xaBeX64LrRg(regM, nth(1, ins)), nth(2, ins)},
				wsl,
			)
		case 22, 28, 263:
			return xaBeX64LrSymRun(
				alTail(xs),
				regM,
				slotM,
				[]any{op, xaBeX64LrRg(regM, nth(1, ins)), xaBeX64LrRg(regM, nth(2, ins))},
				wsl,
			)
		case 11, 12, 31, 32, 33, 34, 35, 36, 183:
			v := []any{op, xaBeX64LrRg(regM, nth(1, ins)), nth(2, ins)}
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), v),
				slotM,
				func() any {
					if ((op >= 34) && ((nth(2, ins) & 63) == 0)) {
						return fl
					} else if (op == 183) {
						return []any{alSym("f"), fl, v}
					} else {
						return v
					}
				}(),
				wsl,
			)
		case 61, 62:
			v := []any{op, xaBeX64LrRg(regM, nth(1, ins))}
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), v),
				slotM,
				func() any { if (op == 61) { return v }; return fl }(),
				wsl,
			)
		case 23, 24, 25, 26, 27, 37:
			d := nth(1, ins)
			s := nth(2, ins)
			v := func() any { if ((op == 27) && (d == s)) { return []any{alSym("k"), 0} }; return []any{op, xaBeX64LrRg(regM, d), xaBeX64LrRg(regM, s)} }()
			return xaBeX64LrSymRun(alTail(xs), alPut(regM, d, v), slotM, v, wsl)
		case 77:
			v := []any{77, xaBeX64LrRg(regM, nth(2, ins)), nth(3, ins)}
			return xaBeX64LrSymRun(alTail(xs), alPut(regM, nth(1, ins), v), slotM, v, wsl)
		case 148:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), []any{
					148,
					xaBeX64LrRg(regM, nth(2, ins)),
					xaBeX64LrRg(regM, nth(3, ins)),
					nth(4, ins),
					nth(5, ins),
				}),
				slotM,
				fl,
				wsl,
			)
		case 2:
			return xaBeX64LrSymRun(
				alTail(xs),
				alPut(regM, nth(1, ins), xaBeX64LrSg(slotM, nth(3, ins))),
				slotM,
				fl,
				wsl,
			)
		case 3:
			off := nth(2, ins)
			return xaBeX64LrSymRun(
				alTail(xs),
				regM,
				alPut(slotM, off, xaBeX64LrRg(regM, nth(3, ins))),
				fl,
				alPut(wsl, off, true),
			)
		default:
			return nil
		}
	}
}

// Verify every GPR bit set in `mask` agrees between symbolic register maps `m1` and `m2`.
// local
func xaBeX64LrRegsEqP(r any, mask any, m1 any, m2 any) any {
	if (r >= 16) {
		return true
	} else if (((mask & alWrap(alShl(1, r))) == 0) || alEqual(xaBeX64LrRg(m1, r), xaBeX64LrRg(m2, r))) {
		return xaBeX64LrRegsEqP(alWrap((r + 1)), mask, m1, m2)
	} else {
		return nil
	}
}

// Verify every frame offset in `offs` agrees between symbolic slot maps `s1` and `s2`.
// local
func xaBeX64LrSlotsEqP(offs any, s1 any, s2 any) any {
	if (offs == nil) {
		return true
	} else if alEqual(xaBeX64LrSg(s1, alHead(offs)), xaBeX64LrSg(s2, alHead(offs))) {
		return xaBeX64LrSlotsEqP(alTail(offs), s1, s2)
	} else {
		return nil
	}
}

// Translation-validate both body path (`P == P_loop`) and exit path (`P == P_loop ++ P_exit`).
// local
func xaBeX64LrValidP(pFwd any, pLoop any, pExit any, liveB any, rslotsB any, liveExit any) any {
	sOrig := xaBeX64LrSymRun(pFwd, map[any]any{}, map[any]any{}, alSym("init-fl"), map[any]any{})
	sLoop := func() any { if (sOrig == nil) { return nil }; return xaBeX64LrSymRun(pLoop, map[any]any{}, map[any]any{}, alSym("init-fl"), map[any]any{}) }()
	sExit := func() any { if (sLoop == nil) { return nil }; return xaBeX64LrSymRun(pExit, nth(0, sLoop), nth(1, sLoop), nth(2, sLoop), nth(3, sLoop)) }()
	return alAnd(
		(!(sExit == nil)),
		func() any {
			return alAnd(
				(!(alEq(nth(2, sOrig), alSym("init-fl")))),
				func() any {
					return alAnd(
						alEqual(nth(2, sOrig), nth(2, sLoop)),
						func() any {
							return alAnd(
								xaBeX64LrRegsEqP(0, (liveB & 65535), nth(0, sOrig), nth(0, sLoop)),
								func() any {
									return alAnd(
										xaBeX64LrSlotsEqP(mapKeys(rslotsB), nth(1, sOrig), nth(1, sLoop)),
										func() any {
											return alAnd(
												xaBeX64LrRegsEqP(0, (liveExit & 65535), nth(0, sOrig), nth(0, sExit)),
												func() any {
													return xaBeX64LrSlotsEqP(mapKeys(nth(3, sOrig)), nth(1, sOrig), nth(1, sExit))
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

// Widen short branches `(6 -> 5, 8 -> 7)` across `xs` when loop inversion adds instructions.
// local
func xaBeX64LrWiden(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		return xaBeX64LrWiden(
			alTail(xs),
			alCons(func() any {
				if (op == 6) {
					return []any{5, nth(1, ins), nth(2, ins)}
				} else if (op == 8) {
					return []any{7, nth(1, ins)}
				} else {
					return ins
				}
			}(), acc),
		)
	}
}

// Add every frame slot the header prefix loads to the body-path slot demand (the next iteration reads it again).
// local
func xaBeX64LrHdrRsl(p any, m any) any {
	if (p == nil) {
		return m
	} else if (alHead(alHead(p)) == 2) {
		return xaBeX64LrHdrRsl(alTail(p), alPut(m, nth(3, alHead(p)), true))
	} else {
		return xaBeX64LrHdrRsl(alTail(p), m)
	}
}

// Walk hot IR before `cold-first` inverting top-tested single-block loops with exit-only prefix sinking.
// local
func xaBeX64LrWalk(xs any, coldFirst any, gcLo any, safeMin any, initBad any, slotOk any, lblToBid any, liveInM any, callArityM any, retMask any, chg any, acc any) any {
	if (xs == nil) {
		if alTruthy(chg) {
			return xaBeX64LrWiden(reverse(acc), nil)
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (pairp(coldFirst) && alEqual(ins, coldFirst)) {
			if alTruthy(chg) {
				return xaBeX64LrWiden(xaRevPrepend(acc, xs), nil)
			} else {
				return nil
			}
		} else if ((op == 0) && numberp(nth(1, ins))) {
			lh := nth(1, ins)
			hdr := xaBeX64LrParseHdr(alTail(xs), lh, 0, gcLo, safeMin, initBad, slotOk, nil)
			bscan := func() any { if (hdr == nil) { return nil }; return xaBeX64LrScanBody(nth(2, hdr), lh, 0, coldFirst, map[any]any{}, map[any]any{}, nil) }()
			hIn := func() any { if (bscan == nil) { return -1 }; return xaBeX64LvTgtIn(lh, lblToBid, liveInM) }()
			eLbl := func() any { if (bscan == nil) { return nil }; return nth(2, nth(1, hdr)) }()
			eIn := func() any { if (bscan == nil) { return -1 }; return xaBeX64LvTgtIn(eLbl, lblToBid, liveInM) }()
			if ((bscan == nil) || (hIn < 0) || (eIn < 0) || (!((eIn & 65536) == 0))) {
				return xaBeX64LrWalk(
					alTail(xs),
					coldFirst,
					gcLo,
					safeMin,
					initBad,
					slotOk,
					lblToBid,
					liveInM,
					callArityM,
					retMask,
					chg,
					alCons(ins, acc),
				)
			} else {
				bRev := nth(0, bscan)
				rslotsB := xaBeX64LrHdrRsl(nth(0, hdr), nth(1, bscan))
				after := nth(2, bscan)
				liveB := xaBeX64LrBodyLive(bRev, hIn, lblToBid, liveInM, callArityM, retMask)
				sl := func() any {
					if (!((liveB & 65536) == 0)) {
						return nil
					} else {
						return xaBeX64LrSlice(
							nth(0, hdr),
							gcLo,
							safeMin,
							initBad,
							slotOk,
							((liveB & 65535) | 65536),
							rslotsB,
							nil,
							nil,
						)
					}
				}()
				pLoop := func() any { if (sl == nil) { return nil }; return alHead(sl) }()
				pExit := func() any { if (sl == nil) { return nil }; return alTail(sl) }()
				blbl := alCat(".Llrb_", alStr(lh))
				xlbl := alCat(".Llrx_", alStr(lh))
				if (!((!(pLoop == nil)) &&
					(!(alTruthy(xaBeX64ListLongerP(pLoop, 6)))) &&
					(!(alHas(lblToBid, blbl))) &&
					(!(alHas(lblToBid, xlbl))) &&
					alTruthy(xaBeX64LrValidP(reverse(nth(0, hdr)), pLoop, pExit, liveB, rslotsB, eIn)))) {
					return xaBeX64LrWalk(
						alTail(xs),
						coldFirst,
						gcLo,
						safeMin,
						initBad,
						slotOk,
						lblToBid,
						liveInM,
						callArityM,
						retMask,
						chg,
						alCons(ins, acc),
					)
				} else {
					cc := nth(1, nth(1, hdr))
					inv := xaBeX64InvertCc(cc)
					hasEx := pairp(pExit)
					a1 := alCons([]any{5, cc, func() any { if alTruthy(hasEx) { return xlbl }; return eLbl }()}, xaRevPrepend(pLoop, alCons(ins, acc)))
					a2 := func() any { if alTruthy(xaBeX64ListLongerP(bRev, 64)) { return a1 }; return alCons([]any{51}, a1) }()
					a3 := alCons([]any{5, inv, blbl}, xaRevPrepend(pLoop, xaAppendFast(bRev, alCons([]any{0, blbl}, a2))))
					a4 := alCons([]any{7, eLbl}, func() any { if alTruthy(hasEx) { return xaRevPrepend(pExit, alCons([]any{0, xlbl}, a3)) }; return a3 }())
					return xaBeX64LrWalk(
						after,
						coldFirst,
						gcLo,
						safeMin,
						initBad,
						slotOk,
						lblToBid,
						liveInM,
						callArityM,
						retMask,
						true,
						a4,
					)
				}
			}
		} else {
			return xaBeX64LrWalk(
				alTail(xs),
				coldFirst,
				gcLo,
				safeMin,
				initBad,
				slotOk,
				lblToBid,
				liveInM,
				callArityM,
				retMask,
				chg,
				alCons(ins, acc),
			)
		}
	}
}

// Sink exit-only instructions out of top-tested single-block loop headers and invert into bottom-tested loops
// with exact symbolic translation validation over both loop-body and exit paths.
func xaBeX64LvSinkRotLoops(irList any, coldFirst any, safeSlotMin any, lblToBid any, liveInM any, callArityM any, retMask any) any {
	if ((irList == nil) || (lblToBid == nil) || (liveInM == nil)) {
		return irList
	} else {
		pro := func() any { if ((!(safeSlotMin == nil)) && (safeSlotMin < 0)) { return xaBeX64LvProGcLo(irList, 16) }; return nil }()
		gcLo := func() any { if (pairp(pro) && (alHead(pro) < 0)) { return alHead(pro) }; return nil }()
		fnOk := xaBeX64LrFnOk(
			irList,
			gcLo,
			func() any { if (safeSlotMin == nil) { return 0 }; return safeSlotMin }(),
			(!(gcLo == nil)),
		)
		if (fnOk == nil) {
			return irList
		} else {
			rw := xaBeX64LrWalk(
				irList,
				coldFirst,
				func() any { if (gcLo == nil) { return 0 }; return gcLo }(),
				func() any { if (safeSlotMin == nil) { return 0 }; return safeSlotMin }(),
				func() any { if (gcLo == nil) { return map[any]any{} }; return alTail(pro) }(),
				alTail(fnOk),
				lblToBid,
				liveInM,
				callArityM,
				retMask,
				nil,
				nil,
			)
			if (rw == nil) {
				return irList
			} else {
				return rw
			}
		}
	}
}

