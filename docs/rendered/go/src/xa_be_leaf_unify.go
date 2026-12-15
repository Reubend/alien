// [Alien pure view (go) | 213 fns, 0 structs | 0 effectful]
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

// Apply one script step `(round rule a b)` to ref through its checked applier, returning the new ref or 'fail. A step
// of a later round first discards the cached analysis, so every round re-proves on a fresh post-fixpoint.
func xaBeLeafUbStep(ref any, step any) any {
	rnd := nth(0, step)
	rule := nth(1, step)
	a := nth(2, step)
	b := nth(3, step)
	ref0 := func() any {
		r0 := func() any { if (rnd > alGet(ref, "round")) { return xaBeLeafRwDirty(alPut(ref, "round", rnd)) }; return ref }()
		if (alEq(rule, alSym("r6")) || (alGet(r0, "r6-an") == nil)) {
			return r0
		} else {
			return alPut(alPut(r0, "r6-an", nil), "r6-tch", nil)
		}
	}()
	if (rnd < alGet(ref, "round")) {
		return alSym("fail")
	} else if alEq(rule, alSym("r0")) {
		return xaBeLeafRwR0(ref0, a)
	} else if alEq(rule, alSym("r1")) {
		return xaBeLeafRwR1(ref0, a)
	} else if alEq(rule, alSym("r1b")) {
		return xaBeLeafRwR1b(ref0, a)
	} else if alEq(rule, alSym("r1bt")) {
		return xaBeLeafRwR1bt(ref0, a)
	} else if alEq(rule, alSym("r2")) {
		return xaBeLeafRwR2(ref0, a)
	} else if alEq(rule, alSym("r2z")) {
		return xaBeLeafRwR2z(ref0, a)
	} else if alEq(rule, alSym("r3")) {
		return xaBeLeafRwR3(ref0, a)
	} else if alEq(rule, alSym("r3w")) {
		return xaBeLeafRwR3w(ref0, a)
	} else if alEq(rule, alSym("r5")) {
		return xaBeLeafRwR5(ref0, a)
	} else if alEq(rule, alSym("r5u")) {
		return xaBeLeafRwR5u(ref0, a)
	} else if alEq(rule, alSym("r5u64")) {
		return xaBeLeafRwR5u64(ref0)
	} else if alEq(rule, alSym("r5u64a")) {
		return xaBeLeafRwR5u64a(ref0)
	} else if alEq(rule, alSym("r5f")) {
		return xaBeLeafRwR5f(ref0)
	} else if alEq(rule, alSym("r5s")) {
		return xaBeLeafRwR5s(ref0, a)
	} else if alEq(rule, alSym("r6")) {
		return xaBeLeafRwR6(ref0, a)
	} else if alEq(rule, alSym("r6final")) {
		return xaBeLeafRwR6Final(ref0)
	} else if alEq(rule, alSym("r7")) {
		return xaBeLeafRwR7(ref0, a)
	} else if alEq(rule, alSym("r7b")) {
		return xaBeLeafRwR7b(ref0)
	} else if alEq(rule, alSym("r8")) {
		return xaBeLeafRwR8(ref0, a)
	} else if alEq(rule, alSym("r8nc")) {
		return xaBeLeafRwR8nc(ref0, a)
	} else if alEq(rule, alSym("r9g")) {
		return xaBeLeafRwR9g(ref0, a)
	} else if alEq(rule, alSym("r9")) {
		return xaBeLeafRwR9(ref0, a)
	} else if alEq(rule, alSym("r10")) {
		return xaBeLeafRwR10(ref0, a)
	} else if alEq(rule, alSym("r10p")) {
		return xaBeLeafRwR10p(ref0, a, b)
	} else if alEq(rule, alSym("r10s")) {
		return xaBeLeafRwR10s(ref0, a)
	} else if alEq(rule, alSym("r10m")) {
		return xaBeLeafRwR10m(ref0, a)
	} else if alEq(rule, alSym("r11u")) {
		return xaBeLeafRwR11U64(ref0, a)
	} else if alEq(rule, alSym("r11b")) {
		return xaBeLeafRwR11Bool(ref0, a)
	} else if alEq(rule, alSym("r11bj")) {
		return xaBeLeafRwR11BoolJoint(ref0)
	} else if alEq(rule, alSym("r11f")) {
		return xaBeLeafRwR11F64(ref0)
	} else if alEq(rule, alSym("r11p")) {
		return xaBeLeafRwR11Ptr(ref0, a)
	} else if alEq(rule, alSym("r12")) {
		return xaBeLeafRwR12Opt(ref0, a, nil)
	} else if alEq(rule, alSym("r12g")) {
		return xaBeLeafRwR12Opt(ref0, a, true)
	} else if alEq(rule, alSym("r12w")) {
		return xaBeLeafRwDirty(ref0)
	} else if alEq(rule, alSym("r13")) {
		return xaBeLeafRwR13(ref0, a)
	} else if alEq(rule, alSym("r14")) {
		return xaBeLeafRwR14(ref0, a)
	} else {
		return alSym("fail")
	}
}

// Search state `(ref script-rev applied-p budget)`: try step while budget > 0; on success record it.
func xaBeLeafUbTry(s any, step any) any {
	rem := nth(3, s)
	if (rem <= 0) {
		return s
	} else {
		r := xaBeLeafUbStep(nth(0, s), step)
		if alEq(r, alSym("fail")) {
			return []any{nth(0, s), nth(1, s), nth(2, s), alWrap((rem - 1))}
		} else {
			return []any{r, alCons(step, nth(1, s)), true, alWrap((rem - 1))}
		}
	}
}

// Try `(rnd rule x)` for every x of xs, stopping early if the global work budget is exhausted.
func xaBeLeafUbTryEach(s any, rnd any, rule any, xs any) any {
	if ((xs == nil) || (nth(3, s) <= 0)) {
		return s
	} else {
		return xaBeLeafUbTryEach(xaBeLeafUbTry(s, []any{rnd, rule, alHead(xs)}), rnd, rule, alTail(xs))
	}
}

// xa-be-leaf-ub-try-each that also stops once the clone exceeds the post-unbox block cap: each checked R6 return adds
// blocks and no later finish pass removes any, so such a clone can only decline and further analysis is wasted.
func xaBeLeafUbTryEachCapped(s any, rnd any, rule any, xs any) any {
	if ((xs == nil) ||
		(nth(3, s) <= 0) ||
		(xaListLen(alGet(nth(0, s), "order")) > xaBeLeafUbMaxBlks())) {
		return s
	} else {
		return xaBeLeafUbTryEachCapped(xaBeLeafUbTry(s, []any{rnd, rule, alHead(xs)}), rnd, rule, alTail(xs))
	}
}

// Blocks of ref carrying `cold` with at least two incoming references (Step 3b candidates; O(N) via `pc`).
func xaBeLeafUbSharedCold(ref any, ns any) any {
	return xaBeLeafUbSharedColdAcc(ref, ns, xaBeLeafRwPredCounts(ref), nil)
}

func xaBeLeafUbSharedColdAcc(ref any, ns any, pc any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if (alHas(pc, alHead(ns)) &&
		(alGet(pc, alHead(ns)) >= 2) &&
		alTruthy(xaBeLeafRwColdP(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return xaBeLeafUbSharedColdAcc(ref, alTail(ns), pc, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbSharedColdAcc(ref, alTail(ns), pc, acc)
	}
}

// Names of blocks of ref ending in `br` / `ret`, and of cold-or-trap blocks.
func xaBeLeafUbBlksByTop(ref any, ns any, top any) any {
	return xaBeLeafUbBlksByTopAcc(ref, ns, top, nil)
}

func xaBeLeafUbBlksByTopAcc(ref any, ns any, top any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if alEqual(xaBeLeafRwTop(xaBeLeafRwBlk(ref, alHead(ns))), top) {
		return xaBeLeafUbBlksByTopAcc(ref, alTail(ns), top, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbBlksByTopAcc(ref, alTail(ns), top, acc)
	}
}

// True when `ref` has at least one static 64-bit BigInt constant in `[-2^63, 2^64 - 1]` (candidate for `R5u64a`).
func xaBeLeafUbHasU64BigP(ref any) any {
	return xaBeLeafUbHasU64BigKs(alGet(ref, "bigs"), mapKeys(alGet(ref, "bigs")))
}

func xaBeLeafUbHasU64BigKs(bm any, ks any) any {
	if (ks == nil) {
		return nil
	} else if alTruthy(func() any {
		bv := alGet(bm, alHead(ks))
		return (numberp(bv) && (bv >= -9223372036854775808) && (bv <= alBigInt("18446744073709551615")))
	}()) {
		return true
	} else {
		return xaBeLeafUbHasU64BigKs(bm, alTail(ks))
	}
}

// True when block `b` contains a fresh `l.alloc`, static 64-bit BigInt constant, or 64-bit arithmetic fallback on a
// BigInt/u64 carrier that `R5s`/`R5u64a` may lower once ordinary cold fallbacks and error arms are pruned first.
func xaBeLeafUbDeferR8U64P(ref any, b any) any {
	return xaBeLeafUbDeferIsP(ref, xaBeLeafRbInsts(b), xaBeLeafUbHasU64BigP(ref))
}

func xaBeLeafUbDeferIsP(ref any, is any, hasBigs any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(func() any {
		i := alHead(is)
		op := xaBeLeafRwOp(i)
		rs := xaBeLeafRwRtSym(i)
		a0 := func() any { if alEqual(op, "h.const") { return xaBeLeafRwArg(i, 0) }; return nil }()
		return alOr(
			alEqual(op, "l.alloc"),
			func() any {
				return alAnd(
					hasBigs,
					func() any {
						return alOr(
							alAnd(
								pairp(a0),
								func() any {
									return alAnd(
										alEq(alHead(a0), alSym("imm-data")),
										func() any {
											return func() any {
												bv := alGet(alGet(ref, "bigs"), alStr(nth(1, a0)))
												return (numberp(bv) && (bv >= -9223372036854775808) && (bv <= alBigInt("18446744073709551615")))
											}()
										},
									)
								},
							),
							func() any {
								return alAnd(
									xaBeX64LeafInP(rs, []any{"rt_div2", "rt_sub2", "rt_mul2", "rt_add2"}),
									func() any {
										return alAnd(
											(xaListLen(xaAirInstArgs(i)) == 3),
											func() any {
												return alOr(
													xaBeLeafRwR5u64aBig(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 1))),
													func() any {
														return xaBeLeafRwR5u64aBig(ref, xaBeLeafRwVname(xaBeLeafRwArg(i, 2)))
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
	}()) {
		return true
	} else {
		return xaBeLeafUbDeferIsP(ref, alTail(is), hasBigs)
	}
}

func xaBeLeafUbBailCandsTch(ref any, ns any, tch any, acc any) any {
	all := xaBeLeafUbBailCandsRaw(ref, ns, tch, nil)
	nonDef := xaBeLeafUbR8ncNondef(ref, all, nil)
	if pairp(nonDef) {
		return alCons(true, nonDef)
	} else {
		return alCons(nil, nil)
	}
}

func xaBeLeafUbBailCandsRaw(ref any, ns any, tch any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if alTruthy(func() any {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		return alAnd(
			(!(alHas(tch, alHead(ns)))),
			func() any {
				return alAnd(
					(!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))),
					func() any {
						return alAnd(
							alOr(xaBeLeafRwColdP(b), func() any { return alEqual(xaBeLeafRwTop(b), "trap") }),
							func() any {
								return xaBeLeafRwR8BodyOkP(ref, b)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafUbBailCandsRaw(ref, alTail(ns), tch, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbBailCandsRaw(ref, alTail(ns), tch, acc)
	}
}

// Iterate R8 bailouts within the current round, refreshing conservative `tch` (reusing cached `an`, zero extra
// `iv-analyze` calls) whenever bailing cold blocks remove outgoing edges that un-touch downstream cold blocks;
// yields back to the next round once non-deferred cold blocks finish and only deferred BigInt/alloc blocks remain.
func xaBeLeafUbBailStep(s any, r any) any {
	return xaBeLeafUbBailFix(s, r, 64, nil)
}

func xaBeLeafUbBailFix(s any, r any, fuel any, didNondef any) any {
	if ((fuel <= 0) || (nth(3, s) <= 0)) {
		return s
	} else {
		ref0 := func() any { if alTruthy(alGet(nth(0, s), "tch-stale")) { return alPut(alPut(nth(0, s), "tch", nil), "tch-stale", nil) }; return nth(0, s) }()
		rt := xaBeLeafRwTouchedRes(ref0)
		ref1 := alHead(rt)
		tch := alTail(rt)
		cr := xaBeLeafUbBailCandsTch(ref1, alGet(ref1, "order"), tch, nil)
		ndP := alHead(cr)
		cs := alTail(cr)
		if ((cs == nil) || (alTruthy(didNondef) && (!alTruthy(ndP)))) {
			return []any{ref1, nth(1, s), nth(2, s), nth(3, s)}
		} else {
			s1 := xaBeLeafUbTryEach([]any{ref1, nth(1, s), nil, nth(3, s)}, r, alSym("r8"), cs)
			s2 := []any{nth(0, s1), nth(1, s1), alOr(nth(2, s), func() any { return nth(2, s1) }), nth(3, s1)}
			over := (xaBeLeafUbCountBails(nth(0, s2), alGet(nth(0, s2), "order"), 0) >= 96)
			if ((!(alTruthy(nth(2, s1)))) || alTruthy(over) || (!(alTruthy(alGet(nth(0, s2), "tch-stale"))))) {
				return s2
			} else {
				return xaBeLeafUbBailFix(s2, r, alWrap((fuel - 1)), alOr(didNondef, func() any { return ndP }))
			}
		}
	}
}

// O(N) candidate pre-filters for R3, R3w, R5u, R7b, R5f (avoiding full-graph failed applier scans per round).
func xaBeLeafUbHasRtsymP(ref any, ns any, syms any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbIsRtsymP(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), syms)) {
		return true
	} else {
		return xaBeLeafUbHasRtsymP(ref, alTail(ns), syms)
	}
}

func xaBeLeafUbIsRtsymP(is any, syms any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(xaBeLeafRwRtSym(alHead(is)), syms)) {
		return true
	} else {
		return xaBeLeafUbIsRtsymP(alTail(is), syms)
	}
}

func xaBeLeafUbR3Cands(ref any) any {
	if (!(alTruthy(xaBeLeafUbHasRtsymP(ref, alGet(ref, "order"), []any{"rt_ffi_read_i64", "rt_ffi_read_u64_be"})))) {
		return nil
	} else {
		return xaBeLeafUbR3CandsAcc(ref, alGet(ref, "order"), xaBeLeafRwPredCounts(ref), nil)
	}
}

func xaBeLeafUbR3CandsAcc(ref any, ns any, pc any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if (alHas(pc, alHead(ns)) &&
		(alGet(pc, alHead(ns)) == 2) &&
		(xaListLen(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns)))) == 1)) {
		return xaBeLeafUbR3CandsAcc(ref, alTail(ns), pc, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbR3CandsAcc(ref, alTail(ns), pc, acc)
	}
}

func xaBeLeafUbR3wCands(ref any) any {
	if (!(alTruthy(xaBeLeafUbHasRtsymP(ref, alGet(ref, "order"), []any{"rt_ffi_write_i64", "rt_ffi_write_u64_be"})))) {
		return nil
	} else {
		return xaBeLeafUbR3wCandsAcc(ref, alGet(ref, "order"), xaBeLeafRwPredCounts(ref), nil)
	}
}

func xaBeLeafUbR3wCandsAcc(ref any, ns any, pc any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else if (alHas(pc, alHead(ns)) &&
		((alGet(pc, alHead(ns)) == 2) || (alGet(pc, alHead(ns)) == 3)) &&
		(xaListLen(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns)))) <= 1)) {
		return xaBeLeafUbR3wCandsAcc(ref, alTail(ns), pc, alCons(alHead(ns), acc))
	} else {
		return xaBeLeafUbR3wCandsAcc(ref, alTail(ns), pc, acc)
	}
}

func xaBeLeafUbR5uCands(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbR5uCands(
			ref,
			alTail(ns),
			xaBeLeafUbR5uIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

func xaBeLeafUbR5uIs(is any, acc any) any {
	if (is == nil) {
		return acc
	} else if (alTruthy(xaBeLeafRwU64BoxSymP(xaBeLeafRwRtSym(alHead(is)))) &&
		alEqual(xaBeLeafRwDty(alHead(is)), "val")) {
		return xaBeLeafUbR5uIs(alTail(is), alCons(xaBeLeafRwD0(alHead(is)), acc))
	} else {
		return xaBeLeafUbR5uIs(alTail(is), acc)
	}
}

func xaBeLeafUbHasBoolSeedP(ref any) any {
	return alOr(
		(mapp(alGet(ref, "vb")) && (alLen(alGet(ref, "vb")) > 0)),
		func() any {
			return xaBeLeafUbHasBconstNs(ref, alGet(ref, "order"))
		},
	)
}

func xaBeLeafUbHasBconstNs(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbHasBconstIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafUbHasBconstNs(ref, alTail(ns))
	}
}

func xaBeLeafUbHasBconstIs(is any) any {
	if (is == nil) {
		return nil
	} else if (alEqual(xaBeLeafRwOp(alHead(is)), "h.const") &&
		(alEqual(xaBeLeafRwArg(alHead(is), 0), []any{alSym("imm-t")}) ||
			alEqual(xaBeLeafRwArg(alHead(is), 0), []any{alSym("imm-nil")}))) {
		return true
	} else {
		return xaBeLeafUbHasBconstIs(alTail(is))
	}
}

func xaBeLeafUbHasF64BoxP(ref any) any {
	return xaBeLeafUbHasFboxNs(ref, alGet(ref, "order"))
}

func xaBeLeafUbHasFboxNs(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbHasFboxIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafUbHasFboxNs(ref, alTail(ns))
	}
}

func xaBeLeafUbHasFboxIs(is any) any {
	if (is == nil) {
		return nil
	} else if (alEqual(xaBeLeafRwRtSym(alHead(is)), "rt_f64_box") ||
		(alEqual(xaBeLeafRwOp(alHead(is)), "l.alloc") &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(is), 0), 16)) &&
			alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(alHead(is), 1), 4312)))) {
		return true
	} else {
		return xaBeLeafUbHasFboxIs(alTail(is))
	}
}

// Destinations of every `val` select (R7 candidates) and every division (R9 candidates).
func xaBeLeafUbInstsWhere(ref any, ns any, ops any, ty any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbInstsWhere(
			ref,
			alTail(ns),
			ops,
			ty,
			xaBeLeafUbIw(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), ops, ty, acc),
		)
	}
}

func xaBeLeafUbIw(is any, ops any, ty any, acc any) any {
	if (is == nil) {
		return acc
	} else if (alTruthy(member(xaBeLeafRwOp(alHead(is)), ops)) &&
		((ty == nil) || alEqual(xaBeLeafRwDty(alHead(is)), ty))) {
		return xaBeLeafUbIw(alTail(is), ops, ty, alCons(xaBeLeafRwD0(alHead(is)), acc))
	} else {
		return xaBeLeafUbIw(alTail(is), ops, ty, acc)
	}
}

// Unused parameters `(blk . j)` of non-entry blocks (R10p all-edge prune candidates), highest index first, via O(1) `uc`.
func xaBeLeafUbDeadParams(ref any, ns any, acc any) any {
	return xaBeLeafUbDeadParamsUc(ref, ns, xaBeLeafRwUseCounts(ref), acc)
}

func xaBeLeafUbDeadParamsUc(ref any, ns any, uc any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xaBeLeafUbDeadParamsUc(
			ref,
			alTail(ns),
			uc,
			xaBeLeafUbDp(uc, alHead(ns), xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns))), 0, acc),
		)
	}
}

func xaBeLeafUbDp(uc any, bn any, ps any, j any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (!(alHas(uc, alHead(alHead(ps))))) {
		return xaBeLeafUbDp(uc, bn, alTail(ps), alWrap((j + 1)), alCons(alCons(bn, j), acc))
	} else {
		return xaBeLeafUbDp(uc, bn, alTail(ps), alWrap((j + 1)), acc)
	}
}

func xaBeLeafUbTryDps(s any, rnd any, dps any) any {
	if ((dps == nil) || (nth(3, s) <= 0)) {
		return s
	} else {
		return xaBeLeafUbTryDps(
			xaBeLeafUbTry(s, []any{rnd, alSym("r10p"), alHead(alHead(dps)), alTail(alHead(dps))}),
			rnd,
			alTail(dps),
		)
	}
}

// Collect dead pure instruction destination names in reverse order using the incremental `uc` map.
func xaBeLeafUbDeadDsts(ref any) any {
	return xaBeLeafUbDdBlks(ref, alGet(ref, "order"), xaBeLeafRwUseCounts(ref), nil)
}

func xaBeLeafUbDdBlks(ref any, ns any, uc any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		return xaBeLeafUbDdBlks(
			ref,
			alTail(ns),
			uc,
			xaBeLeafUbDdIs(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), uc, acc),
		)
	}
}

func xaBeLeafUbDdIs(is any, uc any, acc any) any {
	if (is == nil) {
		return acc
	} else if (alTruthy(xaBeLeafRwPureP(alHead(is))) &&
		alTruthy(xaBeLeafUbDdAllZeroP(xaAirInstDsts(alHead(is)), uc)) &&
		alTruthy(xaBeLeafRwD0(alHead(is)))) {
		return xaBeLeafUbDdIs(alTail(is), uc, alCons(xaBeLeafRwD0(alHead(is)), acc))
	} else {
		return xaBeLeafUbDdIs(alTail(is), uc, acc)
	}
}

func xaBeLeafUbDdAllZeroP(ds any, uc any) any {
	if (ds == nil) {
		return true
	} else if alHas(uc, xaAirVDstName(alHead(ds))) {
		return nil
	} else {
		return xaBeLeafUbDdAllZeroP(alTail(ds), uc)
	}
}

// R10 to a fixpoint over every dead pure instruction: index lookups (`defm`/`uc`/`useb`) are O(1), while
// `xa-be-leaf-rw-del-def` / `xa-be-leaf-rw-rm-inst` scans and rebuilds the block's instruction-list prefix
// (O(I) per deletion, so up to O(I^2) for I dead defs in one block).
func xaBeLeafUbDce(s any, rnd any, fuel any) any {
	ds := func() any { if (nth(3, s) <= 0) { return nil }; return xaBeLeafUbDeadDsts(nth(0, s)) }()
	s1 := func() any { if (ds == nil) { return []any{nth(0, s), nth(1, s), nil, nth(3, s)} }; return xaBeLeafUbTryEach([]any{nth(0, s), nth(1, s), nil, nth(3, s)}, rnd, alSym("r10"), ds) }()
	if ((!(alTruthy(nth(2, s1)))) || (fuel <= 0) || (nth(3, s1) <= 0)) {
		return []any{nth(0, s1), nth(1, s1), alOr(nth(2, s), func() any { return nth(2, s1) }), nth(3, s1)}
	} else {
		return xaBeLeafUbDce([]any{nth(0, s1), nth(1, s1), true, nth(3, s1)}, rnd, alWrap((fuel - 1)))
	}
}

// Phase 0 (Steps 3b, 3a, R11 carriers): split shared cold blocks, try each parameter carrier, the joint `raw-bool`
// and `raw-f64` batches, the I1 sandbox folds (both `br` and loop-versioning `l.zext`), and box-only R5f.
func xaBeLeafUbPhase0(s any) any {
	ref := nth(0, s)
	s1 := xaBeLeafUbTryEach(s, 0, alSym("r0"), xaBeLeafUbSharedCold(ref, alGet(ref, "order")))
	s2 := xaBeLeafUbCarriers(s1, alGet(nth(0, s1), "params"))
	s2b := func() any { if pairp(xaBeLeafRwPendingBool(nth(0, s2), alGet(nth(0, s2), "params"))) { return xaBeLeafUbTry(s2, []any{0, alSym("r11bj")}) }; return s2 }()
	s3 := func() any { if pairp(xaBeLeafRwPendingF64(nth(0, s2b), alGet(nth(0, s2b), "params"))) { return xaBeLeafUbTry(s2b, []any{0, alSym("r11f")}) }; return s2b }()
	s4 := xaBeLeafUbTryEach(
		s3,
		0,
		alSym("r2"),
		xaBeLeafUbBlksByTop(nth(0, s3), alGet(nth(0, s3), "order"), "br"),
	)
	s4z := xaBeLeafUbTryEach(
		s4,
		0,
		alSym("r2z"),
		xaBeLeafUbInstsWhere(nth(0, s4), alGet(nth(0, s4), "order"), []any{"l.zext"}, "i64", nil),
	)
	if alTruthy(xaBeLeafUbHasF64BoxP(nth(0, s4z))) {
		return xaBeLeafUbTry(s4z, []any{0, alSym("r5f")})
	} else {
		return s4z
	}
}

func xaBeLeafUbCarriers(s any, ps any) any {
	if ((ps == nil) || (nth(3, s) <= 0)) {
		return s
	} else {
		pn := alHead(alHead(ps))
		tg := alGet(alGet(nth(0, s), "tags"), pn)
		return xaBeLeafUbCarriers(
			func() any {
				if alEqual(tg, "val-bool-pending") {
					return xaBeLeafUbTry(s, []any{0, alSym("r11b"), pn})
				} else if (alEqual(tg, "tagged-60-unsigned") || alEqual(tg, "tagged-61-signed")) {
					return xaBeLeafUbTry(s, []any{0, alSym("r11u"), pn})
				} else {
					return s
				}
			}(),
			alTail(ps),
		)
	}
}

// Warm the cached analysis of search state s once (so failed `try` steps never discard `an` and re-run `iv-analyze`).
func xaBeLeafUbWarm(s any) any {
	return []any{alHead(xaBeLeafRwAn(nth(0, s))), nth(1, s), nth(2, s), nth(3, s)}
}

// Precompute once per round the set of `br` blocks `tn` that are the SOLE surviving W2 nonzero witness for some
// reachable integer division in `ref` AND whose failing edge targets a cold block eligible for R8 bailout: R1 skips
// folding `tn` in the search so the 1-cycle zero-test survives for R9 and both MIR verifiers. Cost separates into
// `iv-analyze`, W2 index construction (`single-entry-p`/`refs-to` scans `order` on multi-pred joins), and per-division
// classification (`alias-src`, `idom` walks in `xa-be-leaf-iv-dom-p`, and cold-arm body checks).
func xaBeLeafUbKeepW2Map(ref any) any {
	if (!alTruthy(xaBeLeafRwHasDivP(ref))) {
		return map[any]any{}
	} else {
		ra := xaBeLeafRwAn(ref)
		ref1 := alHead(ra)
		an := alTail(ra)
		if alEq(an, alSym("fail")) {
			return map[any]any{}
		} else {
			return xaBeLeafUbKw2Blks(ref1, an, xaBeLeafRwW2Index(ref1, an), alGet(ref1, "order"), map[any]any{})
		}
	}
}

func xaBeLeafUbKw2Blks(ref any, an any, wm any, ns any, km any) any {
	if (ns == nil) {
		return km
	} else {
		return xaBeLeafUbKw2Blks(
			ref,
			an,
			wm,
			alTail(ns),
			xaBeLeafUbKw2Is(ref, an, wm, alHead(ns), xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), km),
		)
	}
}

func xaBeLeafUbKw2Is(ref any, an any, wm any, dbn any, is any, km any) any {
	if (is == nil) {
		return km
	} else {
		i := alHead(is)
		op := xaBeLeafRwOp(i)
		dv := func() any {
			if (alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) &&
				alEqual(xaBeLeafRwDty(i), "i64")) {
				return xaBeLeafRwVname(xaBeLeafRwArg(i, 1))
			} else {
				return nil
			}
		}()
		dv0 := func() any { if alTruthy(dv) { return xaBeLeafRwAliasSrc(ref, dv, 8) }; return nil }()
		sole := func() any { if alTruthy(dv0) { return xaBeLeafRwW2SoleWm(ref, an, wm, dbn, dv0) }; return nil }()
		km1 := func() any { if (alTruthy(sole) && (!(alHas(km, sole))) && alTruthy(xaBeLeafUbKw2ArmOkP(ref, sole))) { return alPut(km, sole, true) }; return km }()
		return xaBeLeafUbKw2Is(ref, an, wm, dbn, alTail(is), km1)
	}
}

func xaBeLeafUbKw2ArmOkP(ref any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	ta := func() any { if (alTruthy(b) && alEqual(xaBeLeafRwTop(b), "br")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
	ci := func() any { if alTruthy(ta) { return xaBeLeafRwDinst(ref, xaBeLeafRwVname(alHead(ta))) }; return nil }()
	cm := xaBeLeafRwW2Cmp(ci)
	fsl := func() any { if alTruthy(cm) { return func() any { if (alTail(cm) == 1) { return 2 }; return 1 }() }; return nil }()
	fb := func() any { if alTruthy(fsl) { return xaBeLeafRwBlk(ref, nth(1, nth(fsl, ta))) }; return nil }()
	return alAnd(
		fb,
		func() any {
			return alAnd(
				xaBeLeafRwColdP(fb),
				func() any {
					return alOr(
						xaBeLeafRwBailTermP(xaBeLeafRbTerm(fb)),
						func() any {
							return xaBeLeafRwR8BodyOkP(ref, fb)
						},
					)
				},
			)
		},
	)
}

// Non-entry blocks with non-empty params and pred-count == 1 (R10s single-predecessor param elimination candidates).
func xaBeLeafUbSpBlks(ref any) any {
	return xaBeLeafUbSpLoop(ref, alTail(alGet(ref, "order")), xaBeLeafRwPredCounts(ref), nil)
}

func xaBeLeafUbSpLoop(ref any, ns any, pc any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		hit := (pairp(xaBeLeafRbParams(b)) && alHas(pc, bn) && (alGet(pc, bn) == 1))
		return xaBeLeafUbSpLoop(
			ref,
			alTail(ns),
			pc,
			func() any { if alTruthy(hit) { return alCons(bn, acc) }; return acc }(),
		)
	}
}

// One Step 3e round r: fold proven-constant branches (prune), fold constant-BigInt comparisons (R1b), collapse wide
// reads and wide writes, return boxes and fixnum-range u64/i64 boxes, booleans (single select and closed networks),
// fresh f64 boxes, fresh non-escaping pair/struct SRA (R5s), single-pred param elim (R10s), delete dead code, then
// rewrite every cold/trap block strictly inside PRE to `(trap "leaf_bail")`.
func xaBeLeafUbRound(s any, r any) any {
	s0 := xaBeLeafUbWarm([]any{xaBeLeafRwDirty(alPut(nth(0, s), "round", r)), nth(1, s), nil, nth(3, s)})
	km := xaBeLeafUbKeepW2Map(nth(0, s0))
	s1 := xaBeLeafUbTryEach(
		s0,
		r,
		alSym("r1"),
		xaBeLeafRwUnseen(xaBeLeafUbBlksByTop(nth(0, s0), alGet(nth(0, s0), "order"), "br"), km, nil),
	)
	hasSa := ((alLen(alGet(nth(0, s1), "bigs")) > 0) ||
		pairp(xaBeLeafUbInstsWhere(nth(0, s1), alGet(nth(0, s1), "order"), []any{"l.alloc"}, "ptr", nil)))
	s1s := func() any { if alTruthy(hasSa) { return xaBeLeafUbTryEach(s1, r, alSym("r10s"), xaBeLeafUbSpBlks(nth(0, s1))) }; return s1 }()
	s1a := xaBeLeafUbTryEach(
		s1s,
		r,
		alSym("r5s"),
		xaBeLeafUbInstsWhere(nth(0, s1s), alGet(nth(0, s1s), "order"), []any{"l.alloc"}, "ptr", nil),
	)
	s1u := func() any { if (alLen(alGet(nth(0, s1a), "bigs")) > 0) { return xaBeLeafUbTry(s1a, []any{r, alSym("r5u64a")}) }; return s1a }()
	s1b := func() any {
		if (alLen(alGet(nth(0, s1u), "bigs")) > 0) {
			return xaBeLeafUbTryEach(
				s1u,
				r,
				alSym("r1b"),
				xaBeLeafUbBlksByTop(nth(0, s1u), alGet(nth(0, s1u), "order"), "br"),
			)
		} else {
			return s1u
		}
	}()
	s1bt := func() any {
		if ((!(alTruthy(nth(2, s1u)))) && (alLen(alGet(nth(0, s1b), "bigs")) > 0)) {
			return xaBeLeafUbTryEach(
				s1b,
				r,
				alSym("r1bt"),
				xaBeLeafUbBlksByTop(nth(0, s1b), alGet(nth(0, s1b), "order"), "br"),
			)
		} else {
			return s1b
		}
	}()
	s2 := xaBeLeafUbTryEach(s1bt, r, alSym("r3"), xaBeLeafUbR3Cands(nth(0, s1bt)))
	s2w := xaBeLeafUbTryEach(s2, r, alSym("r3w"), xaBeLeafUbR3wCands(nth(0, s2)))
	s3 := func() any {
		if alEqual(alGet(nth(0, s2w), "cret"), "u64") {
			return xaBeLeafUbTryEach(
				s2w,
				r,
				alSym("r5"),
				xaBeLeafUbBlksByTop(nth(0, s2w), alGet(nth(0, s2w), "order"), "ret"),
			)
		} else {
			return s2w
		}
	}()
	s3u := xaBeLeafUbTryEach(
		s3,
		r,
		alSym("r5u"),
		xaBeLeafUbR5uCands(nth(0, s3), alGet(nth(0, s3), "order"), nil),
	)
	s3u64 := func() any { if pairp(xaBeLeafUbR5uCands(nth(0, s3u), alGet(nth(0, s3u), "order"), nil)) { return xaBeLeafUbTry(s3u, []any{r, alSym("r5u64")}) }; return s3u }()
	s4 := xaBeLeafUbTryEach(
		s3u64,
		r,
		alSym("r7"),
		xaBeLeafUbInstsWhere(
			nth(0, s3u64),
			alGet(nth(0, s3u64), "order"),
			[]any{"l.select"},
			"val",
			nil,
		),
	)
	s4b := func() any { if alTruthy(xaBeLeafUbHasBoolSeedP(nth(0, s4))) { return xaBeLeafUbTry(s4, []any{r, alSym("r7b")}) }; return s4 }()
	s5 := func() any { if alTruthy(xaBeLeafUbHasF64BoxP(nth(0, s4b))) { return xaBeLeafUbTry(s4b, []any{r, alSym("r5f")}) }; return s4b }()
	s6 := xaBeLeafUbDce(s5, r, 128)
	s7 := xaBeLeafUbTryDps(
		s6,
		r,
		xaBeLeafUbDeadParams(nth(0, s6), alTail(alGet(nth(0, s6), "order")), nil),
	)
	s8 := func() any { if (alTruthy(hasSa) && alTruthy(nth(2, s7))) { return s7 }; return xaBeLeafUbBailStep(s7, r) }()
	return s8
}

// Candidate jump blocks whose target has incoming pred-count == 1 (bottom-up over block order).
func xaBeLeafUbMergeCands(ref any) any {
	return xaBeLeafUbMcLoop(ref, alGet(ref, "order"), xaBeLeafRwPredCounts(ref), nil)
}

func xaBeLeafUbMcLoop(ref any, ns any, pc any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		ta := func() any { if ((!alTruthy(xaBeLeafRwColdP(b))) && alEqual(xaBeLeafRwTop(b), "jump")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		tgt := func() any { if (pairp(ta) && pairp(alHead(ta)) && alEq(alHead(alHead(ta)), alSym("blk-ref"))) { return nth(1, alHead(ta)) }; return nil }()
		hit := alAnd(
			tgt,
			func() any {
				return ((!(alEqual(tgt, bn))) &&
					(!(alEqual(tgt, alHead(alGet(ref, "order"))))) &&
					alHas(pc, tgt) &&
					(alGet(pc, tgt) == 1))
			},
		)
		return xaBeLeafUbMcLoop(
			ref,
			alTail(ns),
			pc,
			func() any { if alTruthy(hit) { return alCons(bn, acc) }; return acc }(),
		)
	}
}

// Collapse single-predecessor straight-line jump chains to a fixpoint (only runs when block count > 96).
func xaBeLeafUbMerge(s any, rnd any, fuel any) any {
	cs := func() any { if (nth(3, s) <= 0) { return nil }; return xaBeLeafUbMergeCands(nth(0, s)) }()
	s1 := func() any { if (cs == nil) { return []any{nth(0, s), nth(1, s), nil, nth(3, s)} }; return xaBeLeafUbTryEach([]any{nth(0, s), nth(1, s), nil, nth(3, s)}, rnd, alSym("r10m"), cs) }()
	if ((!(alTruthy(nth(2, s1)))) || (fuel <= 1) || (nth(3, s1) <= 0)) {
		return []any{nth(0, s1), nth(1, s1), alOr(nth(2, s), func() any { return nth(2, s1) }), nth(3, s1)}
	} else {
		return xaBeLeafUbMerge([]any{nth(0, s1), nth(1, s1), true, nth(3, s1)}, rnd, alWrap((fuel - 1)))
	}
}

// Count `(trap "leaf_bail")` blocks in ref (used for the >= 96 batch-end cutoff heuristic).
func xaBeLeafUbCountBails(ref any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else if alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return xaBeLeafUbCountBails(ref, alTail(ns), alWrap((acc + 1)))
	} else {
		return xaBeLeafUbCountBails(ref, alTail(ns), acc)
	}
}

// O(N) estimate of post-R10m block count: total blocks minus non-cold non-entry non-trap single-pred jump targets.
func xaBeLeafUbIrredCount(ref any) any {
	ns := alGet(ref, "order")
	return xaBeLeafUbIcLoop(ref, ns, alHead(ns), xaBeLeafRwPredCounts(ref), xaListLen(ns))
}

func xaBeLeafUbIcLoop(ref any, ns any, entry any, pc any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		ta := func() any { if ((!alTruthy(xaBeLeafRwColdP(b))) && alEqual(xaBeLeafRwTop(b), "jump")) { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		tgt := func() any { if (pairp(ta) && pairp(alHead(ta)) && alEq(alHead(alHead(ta)), alSym("blk-ref"))) { return nth(1, alHead(ta)) }; return nil }()
		tb := func() any {
			if (alTruthy(tgt) &&
				(!(alEqual(tgt, bn))) &&
				(!(alEqual(tgt, entry))) &&
				alHas(pc, tgt) &&
				(alGet(pc, tgt) == 1)) {
				return xaBeLeafRwBlk(ref, tgt)
			} else {
				return nil
			}
		}()
		mOk := alAnd(
			tb,
			func() any {
				return ((!alTruthy(xaBeLeafRwColdP(tb))) && (!(alEqual(xaBeLeafRwTop(tb), "trap"))))
			},
		)
		return xaBeLeafUbIcLoop(
			ref,
			alTail(ns),
			entry,
			pc,
			func() any { if alTruthy(mOk) { return alWrap((acc - 1)) }; return acc }(),
		)
	}
}

// Iterate Step 3e rounds until fixpoint, round cap `cap`, applier-attempt budget exhaustion, >= 96 `leaf_bail`
// batch-end cutoff heuristic (not a proof of permanence since later CFG pruning can remove a bailout), or
// non-convergence (`r >= 3`, post-merge estimate > `max-blks`, and < 25% reduction of excess above `max-blks`).
// Collapses straight-line jump chains via R10m after round 1 when block count > 96. The `1024 + 12 * (blks + insts)`
// cap bounds applier attempts, not total work per attempt (R1 and R8 still prune via a CFG walk per successful step).
func xaBeLeafUbRounds(s any, r any, cap_2 any, prevIr any) any {
	s1 := xaBeLeafUbRound(s, r)
	s2 := func() any {
		if ((r <= 8) &&
			alTruthy(nth(2, s1)) &&
			(nth(3, s1) > 0) &&
			(xaListLen(alGet(nth(0, s1), "order")) > 96)) {
			return xaBeLeafUbMerge(s1, r, 16)
		} else {
			return s1
		}
	}()
	ref2 := nth(0, s2)
	curIr := xaBeLeafUbIrredCount(ref2)
	maxb := xaBeLeafUbMaxBlks()
	overBail := (xaBeLeafUbCountBails(ref2, alGet(ref2, "order"), 0) >= 96)
	stalled := ((r >= 3) &&
		(curIr > maxb) &&
		(alWrap((4 * alWrap((prevIr - curIr)))) < alWrap((prevIr - maxb))))
	if (alTruthy(overBail) || alTruthy(stalled)) {
		return alCons([]any{ref2, nth(1, s2), nth(2, s2), 0}, r)
	} else if ((!(alTruthy(nth(2, s2)))) || (r >= cap_2) || (nth(3, s2) <= 0)) {
		return alCons(s2, r)
	} else {
		return xaBeLeafUbRounds(s2, alWrap((r + 1)), cap_2, curIr)
	}
}

// Step 3d tail and Step 3e division work in the final round f: per-`ret` conversions, the uniform return type, the
// untagging passes (R11p, R12, R13), guarded W2 injection (`R9g`) for un-witnessed divisions at `touched == false`,
// `u32` stripping / witnessed `nz`, and dead-code removal.
func xaBeLeafUbFinish(s any, f any, usedNc any) any {
	sm := func() any { if ((nth(3, s) > 0) && (xaListLen(alGet(nth(0, s), "order")) > xaBeLeafUbMaxBlks())) { return xaBeLeafUbMerge(s, f, 16) }; return s }()
	s0 := xaBeLeafUbWarm([]any{xaBeLeafRwDirty(alPut(nth(0, sm), "round", f)), nth(1, sm), nil, nth(3, sm)})
	s0r := []any{xaBeLeafRwR6Seed(nth(0, s0)), nth(1, s0), nth(2, s0), nth(3, s0)}
	s1 := xaBeLeafUbTryEachCapped(
		s0r,
		f,
		alSym("r6"),
		xaBeLeafUbBlksByTop(nth(0, s0r), alGet(nth(0, s0r), "order"), "ret"),
	)
	s2 := xaBeLeafUbTry(s1, []any{f, alSym("r6final")})
	if alTruthy(alGet(nth(0, s2), "no-untag")) {
		return xaBeLeafUbFinishTail(s2, f)
	} else if alTruthy(alGet(nth(0, s2), "no-loopraw")) {
		return xaBeLeafUbFinishPick(s2, xaBeLeafUbUntag(s2, f, nil), f, usedNc)
	} else {
		return xaBeLeafUbFinishLoopraw(s2, f, usedNc)
	}
}

// Final-round completion with the two untagging variants: the base variant (R11p, R12, R13) completed through
// `xa-be-leaf-ub-finish-pick`, and the loop-raw variant (R11p, R14 raw loop carriers, R12g generalized distribution,
// R13), carried past R14 only when R14 applied and completed only when its live cost could still win. The loop-raw
// completion is kept only when it passes every completion check with no more bailout blocks and a loop-weighted
// instruction cost (`xa-be-leaf-ub-cost`) lower by at least one loop instruction (16); otherwise the base result
// stands, so code the new rules cannot clearly improve is unchanged. A kept loop-raw state carries the base state rb as
// a fifth element, the base-variant result the drivers compare it against at machine level.
func xaBeLeafUbFinishLoopraw(s2 any, f any, usedNc any) any {
	s1p := xaBeLeafUbUntagR11p(s2, f)
	if alTruthy(xaBeLeafUbUntagIdleP(s2, s1p)) {
		return xaBeLeafUbFinishTail(s2, f)
	} else {
		return xaBeLeafUbFinishVariants(s2, s1p, f, usedNc)
	}
}

// True when no untagging pass can fire on s2 (R11p applied nothing in s1p, and there are no R12, R13 or R14
// candidates), so both variants would complete exactly as the tail on s2 (a search-side shortcut; the replay replays
// the recorded steps).
func xaBeLeafUbUntagIdleP(s2 any, s1p any) any {
	ref := nth(0, s1p)
	return (alEq(nth(1, s1p), nth(1, s2)) &&
		(xaBeLeafUbR12Cands(ref, alGet(ref, "order"), nil, nil) == nil) &&
		(xaBeLeafUbIv8Cands(ref, alTail(alGet(ref, "order")), nil) == nil) &&
		((!alTruthy(xaBeLeafUbBackEdgeP(ref))) ||
			(xaBeLeafUbR14Cands(ref, alTail(alGet(ref, "order")), nil) == nil)))
}

// True when some block reference targets a block at or before its source in block order (every CFG cycle has one).
func xaBeLeafUbBackEdgeP(ref any) any {
	return xaBeLeafUbBackEdgeNs(
		ref,
		alGet(ref, "order"),
		xaBeLeafUbPosMap(alGet(ref, "order"), 0, map[any]any{}),
	)
}

func xaBeLeafUbPosMap(ns any, k any, m any) any {
	if (ns == nil) {
		return m
	} else {
		return xaBeLeafUbPosMap(alTail(ns), alWrap((k + 1)), alPut(m, alHead(ns), k))
	}
}

func xaBeLeafUbBackEdgeNs(ref any, ns any, pos any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbBackRs(
		xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns)))),
		alGet(pos, alHead(ns)),
		pos,
	)) {
		return true
	} else {
		return xaBeLeafUbBackEdgeNs(ref, alTail(ns), pos)
	}
}

func xaBeLeafUbBackRs(rs any, k any, pos any) any {
	if (rs == nil) {
		return nil
	} else if (alHas(pos, nth(1, alHead(rs))) && (alGet(pos, nth(1, alHead(rs))) <= k)) {
		return true
	} else {
		return xaBeLeafUbBackRs(alTail(rs), k, pos)
	}
}

// Both untagging variants after the shared R11p state s1p (see `xa-be-leaf-ub-finish-loopraw`).
func xaBeLeafUbFinishVariants(s2 any, s1p any, f any, usedNc any) any {
	rb := xaBeLeafUbFinishPick(s2, xaBeLeafUbUntagRest(s1p, s2, f, nil), f, usedNc)
	sa := xaBeLeafUbUntagRest(s1p, s2, f, true)
	if ((!(alTruthy(xaBeLeafUbRuleInP(nth(1, sa), alSym("r14"))))) ||
		(alWrap((xaBeLeafUbLiveCost(nth(0, sa)) + 16)) > xaBeLeafUbCost(nth(0, rb)))) {
		return rb
	} else {
		ra := xaBeLeafUbFinishTail(sa, f)
		if (alTruthy(xaBeLeafUbFinishOkP(ra, usedNc)) &&
			(xaBeLeafUbCountBails(nth(0, ra), alGet(nth(0, ra), "order"), 0) <= xaBeLeafUbCountBails(nth(0, rb), alGet(nth(0, rb), "order"), 0)) &&
			(alWrap((xaBeLeafUbCost(nth(0, ra)) + 16)) <= xaBeLeafUbCost(nth(0, rb)))) {
			return []any{nth(0, ra), nth(1, ra), nth(2, ra), nth(3, ra), rb}
		} else {
			return rb
		}
	}
}

// Loop-weighted static instruction cost of ref: every code-emitting instruction counts 1, or 16 inside a block on a
// CFG cycle (the dynamic count a loop-carried rewrite saves dominates the entry and exit code it adds).
func xaBeLeafUbCost(ref any) any {
	return xaBeLeafUbCostNs(ref, alGet(ref, "order"), 0)
}

func xaBeLeafUbCostNs(ref any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		k := xaBeLeafUbRealInsts(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), 0)
		return xaBeLeafUbCostNs(
			ref,
			alTail(ns),
			alWrap((acc + func() any { if alTruthy(xaBeLeafUbCyclicP(ref, alHead(ns))) { return alWrap((16 * k)) }; return k }())),
		)
	}
}

// Loop-weighted cost of the instructions of ref whose results are read (or that have no result), an estimate of the
// cost after dead-code removal used to skip completing a loop-raw variant that cannot win.
func xaBeLeafUbLiveCost(ref any) any {
	return xaBeLeafUbLiveCostNs(ref, alGet(ref, "order"), 0)
}

func xaBeLeafUbLiveCostNs(ref any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		k := xaBeLeafUbLiveInsts(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), 0)
		return xaBeLeafUbLiveCostNs(
			ref,
			alTail(ns),
			alWrap((acc + func() any { if alTruthy(xaBeLeafUbCyclicP(ref, alHead(ns))) { return alWrap((16 * k)) }; return k }())),
		)
	}
}

func xaBeLeafUbLiveInsts(ref any, is any, n any) any {
	if (is == nil) {
		return n
	} else if (alTruthy(xaBeX64LeafInP(
			xaBeLeafRwOp(alHead(is)),
			[]any{"l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"},
		)) ||
		(alTruthy(xaBeLeafRwD0(alHead(is))) &&
			alTruthy(xaBeLeafRwPureP(alHead(is))) &&
			(xaBeLeafRwNuses(ref, xaBeLeafRwD0(alHead(is))) == 0))) {
		return xaBeLeafUbLiveInsts(ref, alTail(is), n)
	} else {
		return xaBeLeafUbLiveInsts(ref, alTail(is), alWrap((n + 1)))
	}
}

// Number of instructions of is that emit machine code (`l.val.bits`, `l.fix.word`, `l.i64.to.ptr` and `h.const` are
// representation views or folded immediates and cost nothing).
func xaBeLeafUbRealInsts(is any, n any) any {
	if (is == nil) {
		return n
	} else if alTruthy(xaBeX64LeafInP(
		xaBeLeafRwOp(alHead(is)),
		[]any{"l.val.bits", "l.fix.word", "l.i64.to.ptr", "h.const"},
	)) {
		return xaBeLeafUbRealInsts(alTail(is), n)
	} else {
		return xaBeLeafUbRealInsts(alTail(is), alWrap((n + 1)))
	}
}

// True when block bn reaches itself through CFG successors (a visited-set walk).
func xaBeLeafUbCyclicP(ref any, bn any) any {
	return xaBeLeafUbReachP(ref, bn, xaBeLeafUbSuccs(ref, bn), map[any]any{})
}

func xaBeLeafUbReachP(ref any, target any, work any, seen any) any {
	if (work == nil) {
		return nil
	} else if alEqual(alHead(work), target) {
		return true
	} else if alHas(seen, alHead(work)) {
		return xaBeLeafUbReachP(ref, target, alTail(work), seen)
	} else {
		return xaBeLeafUbReachP(
			ref,
			target,
			xaAppendFast(xaBeLeafUbSuccs(ref, alHead(work)), alTail(work)),
			alPut(seen, alHead(work), true),
		)
	}
}

func xaBeLeafUbSuccs(ref any, bn any) any {
	return xaBeLeafUbSuccNames(xaBeLeafIvTermRefs(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, bn))), nil)
}

func xaBeLeafUbSuccNames(rs any, acc any) any {
	if (rs == nil) {
		return acc
	} else {
		return xaBeLeafUbSuccNames(alTail(rs), alCons(nth(1, alHead(rs)), acc))
	}
}

// Completion of the final round from the pre-untag state s2 and its untagged successor s2u: the tail on s2u when no
// untagging step applied or its result passes every completion check, else the tail on s2 (the result without
// untagging, so untagging never turns a qualifying clone into a decline). When the untagged result is Tier 2 through
// an R9g bailout, the result without untagging wins if it has no bailout at all (a strictly better tier).
func xaBeLeafUbFinishPick(s2 any, s2u any, f any, usedNc any) any {
	r := xaBeLeafUbFinishTail(s2u, f)
	if alEq(nth(1, s2u), nth(1, s2)) {
		return r
	} else if (!(alTruthy(xaBeLeafUbFinishOkP(r, usedNc)))) {
		return xaBeLeafUbFinishTail(s2, f)
	} else if alTruthy(xaBeLeafUbR9gBailP(r)) {
		return xaBeLeafUbFinishBetter(s2, r, f, usedNc)
	} else {
		return r
	}
}

// True when finished state r holds a `(trap "leaf_bail")` block and its script an R9g step (untagging may have cost a
// division witness, so the clone without untagging can be Tier 1 where r is Tier 2).
func xaBeLeafUbR9gBailP(r any) any {
	return alAnd(
		xaBeLeafUbRuleInP(nth(1, r), alSym("r9g")),
		func() any {
			return (xaBeLeafUbCountBails(nth(0, r), alGet(nth(0, r), "order"), 0) > 0)
		},
	)
}

// The completion without untagging when it passes every check with no bailout block (a strictly better tier than the
// untagged r), else r.
func xaBeLeafUbFinishBetter(s2 any, r any, f any, usedNc any) any {
	r0 := xaBeLeafUbFinishTail(s2, f)
	if (alTruthy(xaBeLeafUbFinishOkP(r0, usedNc)) &&
		(xaBeLeafUbCountBails(nth(0, r0), alGet(nth(0, r0), "order"), 0) == 0)) {
		return r0
	} else {
		return r
	}
}

// Final-round tail after the untagging passes: guarded W2 injection (`R9g`) and witnessed `nz` / `u32` stripping
// (`R9`) on the final untagged IR, then dead-code and dead-parameter removal.
func xaBeLeafUbFinishTail(s2 any, f any) any {
	s2g := xaBeLeafUbTryEach(
		xaBeLeafUbWarm(s2),
		f,
		alSym("r9g"),
		xaBeLeafUbInstsWhere(
			nth(0, s2),
			alGet(nth(0, s2), "order"),
			[]any{"l.sdiv", "l.srem", "l.udiv", "l.urem"},
			nil,
			nil,
		),
	)
	s2w := xaBeLeafUbWarm(s2g)
	s3 := xaBeLeafUbTryEach(
		s2w,
		f,
		alSym("r9"),
		xaBeLeafUbInstsWhere(
			nth(0, s2w),
			alGet(nth(0, s2w), "order"),
			[]any{"l.sdiv", "l.srem", "l.udiv", "l.urem"},
			nil,
			nil,
		),
	)
	s4 := xaBeLeafUbDce(s3, f, 128)
	return xaBeLeafUbTryDps(
		s4,
		f,
		xaBeLeafUbDeadParams(nth(0, s4), alTail(alGet(nth(0, s4), "order")), nil),
	)
}

// True when finished search state s passes the completion checks of `xa-be-leaf-ub-search-data` (budget left, block
// cap, R8nc profitability when used-nc, re-derived final obligations, clone size cap).
func xaBeLeafUbFinishOkP(s any, usedNc any) any {
	ref := nth(0, s)
	return alAnd(
		(nth(3, s) > 0),
		func() any {
			return alAnd(
				(xaListLen(alGet(ref, "order")) <= xaBeLeafUbMaxBlks()),
				func() any {
					return alAnd(
						alOr((!alTruthy(usedNc)), func() any { return xaBeLeafUbR8ncProfitableP(ref) }),
						func() any {
							return alAnd(xaBeLeafUbFinalOkP(ref), func() any { return xaBeLeafUbSizeOkP(xaBeLeafUbMkUnpriv(ref)) })
						},
					)
				},
			)
		},
	)
}

// Untagging passes of the final round f, after R6final and before R9g/R9 so division witnesses are computed on the
// untagged IR: R11p raw `c-ptr` carriers, R12 shift-pair cancellation to a fixpoint, R13 scaled induction-variable
// descale. They draw on their own attempt counter (the global budget is restored afterwards), and
// `xa-be-leaf-ub-finish` falls back to the tail without them when the untagged completion fails any check, so they
// never turn a qualifying clone into a decline.
func xaBeLeafUbUntag(s any, f any, g any) any {
	return xaBeLeafUbUntagRest(xaBeLeafUbUntagR11p(s, f), s, f, g)
}

// The R11p transactions of the untagging passes (shared by both variants of `xa-be-leaf-ub-finish-loopraw`).
func xaBeLeafUbUntagR11p(s any, f any) any {
	return xaBeLeafUbTryEach(
		s,
		f,
		alSym("r11p"),
		xaBeLeafUbPtrParams(nth(0, s), alGet(nth(0, s), "params"), nil),
	)
}

// The untagging passes after R11p (state s1p) on the pre-untag state s. The loop-raw variant (g) stops right after
// R14 when R14 applied nothing: its caller then discards it.
func xaBeLeafUbUntagRest(s1p any, s any, f any, g any) any {
	c14 := func() any { if (alTruthy(g) && alTruthy(xaBeLeafUbBackEdgeP(nth(0, s1p)))) { return xaBeLeafUbR14Cands(nth(0, s1p), alTail(alGet(nth(0, s1p), "order")), nil) }; return nil }()
	s1 := func() any { if (c14 == nil) { return s1p }; return xaBeLeafUbTryEach(s1p, f, alSym("r14"), c14) }()
	if (alTruthy(g) && (!(alTruthy(xaBeLeafUbRuleInP(nth(1, s1), alSym("r14")))))) {
		return []any{nth(0, s1), nth(1, s1), nth(2, s1), nth(3, s)}
	} else {
		s2 := xaBeLeafUbR12Fix(s1, f, func() any { if alTruthy(g) { return 8 }; return 4 }(), g)
		c13 := xaBeLeafUbIv8Cands(nth(0, s2), alTail(alGet(nth(0, s2), "order")), nil)
		s3 := func() any { if (c13 == nil) { return s2 }; return xaBeLeafUbTryEachW(s2, f, alSym("r13"), c13) }()
		return []any{nth(0, s3), nth(1, s3), nth(2, s3), nth(3, s)}
	}
}

// `xa-be-leaf-ub-try-each` that warms the cached analysis before every attempt (a no-op unless the previous success
// dirtied it), so a failed attempt never discards a freshly computed analysis and the next one recomputes it. The
// analysis is computed on the same program state the validator's replay computes it on (failed attempts change
// nothing), so search and replay decide identically.
func xaBeLeafUbTryEachW(s any, rnd any, rule any, xs any) any {
	if ((xs == nil) || (nth(3, s) <= 0)) {
		return s
	} else {
		return xaBeLeafUbTryEachW(
			xaBeLeafUbTry(xaBeLeafUbWarm(s), []any{rnd, rule, alHead(xs)}),
			rnd,
			rule,
			alTail(xs),
		)
	}
}

// `val` parameters of non-entry blocks (R14 seeds), block order.
func xaBeLeafUbR14Cands(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbR14Cands(
			ref,
			alTail(ns),
			xaBeLeafUbR14Ps(xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

func xaBeLeafUbR14Ps(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alEqual(alStr(xaAirVParamType(alHead(ps))), "val") {
		return xaBeLeafUbR14Ps(alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafUbR14Ps(alTail(ps), acc)
	}
}

// Function parameters still carrying `tagged-56-ptr` (R11p candidates), in parameter order.
func xaBeLeafUbPtrParams(ref any, ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if alEqual(alGet(alGet(ref, "tags"), alHead(alHead(ps))), "tagged-56-ptr") {
		return xaBeLeafUbPtrParams(ref, alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafUbPtrParams(ref, alTail(ps), acc)
	}
}

// `i64` parameters of non-entry blocks read by some `(l.sar p (i 3))` (R13 seeds), block order.
func xaBeLeafUbIv8Cands(ref any, ns any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbIv8Cands(
			ref,
			alTail(ns),
			xaBeLeafUbIv8Ps(ref, xaBeLeafRbParams(xaBeLeafRwBlk(ref, alHead(ns))), acc),
		)
	}
}

func xaBeLeafUbIv8Ps(ref any, ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if (alEqual(alStr(xaAirVParamType(alHead(ps))), "i64") &&
		alTruthy(xaBeLeafUbSar3SiteP(xaBeLeafRwSites(ref, alHead(alHead(ps))), alHead(alHead(ps))))) {
		return xaBeLeafUbIv8Ps(ref, alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafUbIv8Ps(ref, alTail(ps), acc)
	}
}

func xaBeLeafUbSar3SiteP(ss any, n any) any {
	if (ss == nil) {
		return nil
	} else if (alEq(nth(1, alHead(ss)), alSym("inst")) &&
		alEqual(xaBeLeafRwOp(nth(2, alHead(ss))), "l.sar") &&
		alTruthy(xaBeLeafRwVarP(xaBeLeafRwArg(nth(2, alHead(ss)), 0), n)) &&
		alTruthy(xaBeLeafRwImmP(xaBeLeafRwArg(nth(2, alHead(ss)), 1), 3))) {
		return true
	} else {
		return xaBeLeafUbSar3SiteP(alTail(ss), n)
	}
}

// True when some operand of os is an `l.sar` or `l.shr` result (an R12 mask-arm candidate).
func xaBeLeafUbR12ShrReadP(ref any, os any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(func() any {
		y := xaBeLeafRwVname(alHead(os))
		return alAnd(
			y,
			func() any {
				return alOr(xaBeLeafRwDop(ref, y, "l.sar"), func() any { return xaBeLeafRwDop(ref, y, "l.shr") })
			},
		)
	}()) {
		return true
	} else {
		return xaBeLeafUbR12ShrReadP(ref, alTail(os))
	}
}

// R12 passes to a fixpoint (at most fuel passes), each over the candidates of the current ref; an R12g pass starts with
// an explicit `R12w` analysis refresh (a script step, so the replay refreshes at the same point), because R12g's
// distributions keep the cached analysis within a pass, and a g fixpoint that ends with an R12g step after its last
// `R12w` (stopped by fuel or budget, or by a pass with no candidates) closes with one more `R12w`, budget or not, so the
// later rules never read an analysis older than the last R12g step.
func xaBeLeafUbR12Fix(s any, rnd any, fuel any, g any) any {
	cs := func() any { if (nth(3, s) <= 0) { return nil }; return xaBeLeafUbR12Cands(nth(0, s), alGet(nth(0, s), "order"), nil, g) }()
	s0 := func() any { if (alTruthy(g) && alTruthy(cs)) { return xaBeLeafUbTry([]any{nth(0, s), nth(1, s), nil, nth(3, s)}, []any{rnd, alSym("r12w")}) }; return []any{nth(0, s), nth(1, s), nil, nth(3, s)} }()
	s1 := func() any {
		if (cs == nil) {
			return s0
		} else {
			return xaBeLeafUbTryEachW(
				[]any{nth(0, s0), nth(1, s0), nil, nth(3, s0)},
				rnd,
				func() any { if alTruthy(g) { return alSym("r12g") }; return alSym("r12") }(),
				cs,
			)
		}
	}()
	if ((!(alTruthy(nth(2, s1)))) || (fuel <= 1) || (nth(3, s1) <= 0)) {
		s2 := func() any { if (alTruthy(g) && alTruthy(xaBeLeafUbR12wPendingP(nth(1, s1)))) { return xaBeLeafUbR12wClose(s1, rnd) }; return s1 }()
		return []any{nth(0, s2), nth(1, s2), alOr(nth(2, s), func() any { return nth(2, s1) }), nth(3, s2)}
	} else {
		return xaBeLeafUbR12Fix([]any{nth(0, s1), nth(1, s1), true, nth(3, s1)}, rnd, alWrap((fuel - 1)), g)
	}
}

// True when script sc (newest step first) has an R12g step after its last R12w step: the cached analysis predates it.
func xaBeLeafUbR12wPendingP(sc any) any {
	if (sc == nil) {
		return nil
	} else if alEq(nth(1, alHead(sc)), alSym("r12w")) {
		return nil
	} else if alEq(nth(1, alHead(sc)), alSym("r12g")) {
		return true
	} else {
		return xaBeLeafUbR12wPendingP(alTail(sc))
	}
}

// Close an R12g fixpoint with an `R12w` refresh step regardless of the remaining budget, through the shared step
// dispatcher (R12w only marks the analysis dirty and cannot fail; the replay applies it at the same point).
func xaBeLeafUbR12wClose(s any, rnd any) any {
	step := []any{rnd, alSym("r12w")}
	return []any{xaBeLeafUbStep(nth(0, s), step), alCons(step, nth(1, s)), nth(2, s), nth(3, s)}
}

// Destinations of `l.sar`/`l.shr`/`l.add`/`l.sub`/compare instructions reading a `(l.shl x (i a))` word and of `l.shl` instructions
// reading a `(l.sar x (i a))` word, `a <= 3` (R12 candidates), block order.
func xaBeLeafUbR12Cands(ref any, ns any, acc any, g any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbR12Cands(
			ref,
			alTail(ns),
			xaBeLeafUbR12Is(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))), acc, g),
			g,
		)
	}
}

func xaBeLeafUbR12Is(ref any, is any, acc any, g any) any {
	if (is == nil) {
		return acc
	} else if alTruthy(func() any {
		op := xaBeLeafRwOp(alHead(is))
		return alAnd(
			xaBeLeafRwD0(alHead(is)),
			func() any {
				return alOr(
					alAnd(
						alOr(
							alEqual(op, "l.sar"),
							func() any {
								return alOr(
									alEqual(op, "l.shr"),
									func() any {
										return alOr(
											alEqual(op, "l.add"),
											func() any {
												return alOr(
													alEqual(op, "l.sub"),
													func() any {
														return alOr(
															xaBeLeafIvCmpOpP(op),
															func() any {
																return alAnd(g, func() any { return xaBeX64LeafInP(op, []any{"l.and", "l.or", "l.xor"}) })
															},
														)
													},
												)
											},
										)
									},
								)
							},
						),
						func() any {
							return xaBeLeafUbR12ReadsP(ref, xaAirInstArgs(alHead(is)))
						},
					),
					func() any {
						return alOr(
							alAnd(
								g,
								func() any {
									return alAnd(
										alEqual(op, "l.and"),
										func() any {
											return xaBeLeafUbR12ShrReadP(ref, xaAirInstArgs(alHead(is)))
										},
									)
								},
							),
							func() any {
								return alAnd(
									alEqual(op, "l.shl"),
									func() any {
										return xaBeLeafRwSarSrc(ref, xaBeLeafRwVname(xaBeLeafRwArg(alHead(is), 0)))
									},
								)
							},
						)
					},
				)
			},
		)
	}()) {
		return xaBeLeafUbR12Is(ref, alTail(is), alCons(xaBeLeafRwD0(alHead(is)), acc), g)
	} else {
		return xaBeLeafUbR12Is(ref, alTail(is), acc, g)
	}
}

func xaBeLeafUbR12ReadsP(ref any, os any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwShlSrc(ref, xaBeLeafRwVname(alHead(os)))) {
		return true
	} else {
		return xaBeLeafUbR12ReadsP(ref, alTail(os))
	}
}

// Audited AIR-L allowlist of unified leaf clones (Section 3.3): pure scalar ops, scalar FP, `ffi`-capable foreign
// memory ops, carry/overflow, and division (destination `i64`). Every other opcode fails closed.
func xaBeLeafUbOpOkP(op any) any {
	return alOr(
		xaBeX64LeafAirOpOkP(op),
		func() any {
			return xaBeX64LeafInP(
				op,
				[]any{
					"l.fadd",
					"l.fsub",
					"l.fmul",
					"l.fdiv",
					"l.fsqrt",
					"l.ffloor",
					"l.fceil",
					"l.ftrunc",
					"l.fmin",
					"l.fmax",
					"l.fcmp",
					"l.cvt.f64.i64",
					"l.bitcast",
					"l.i64.to.ptr",
					"l.load",
					"l.loadx",
					"l.store",
					"l.storex",
					"l.memcpy",
					"l.cvt.f64.f32",
					"l.cvt.f32.f64",
					"l.umulh",
					"l.mulh",
					"l.add.c",
					"l.sub.c",
					"l.add.ovf",
					"l.sub.ovf",
					"l.mul.ovf",
					"l.sdiv",
					"l.srem",
					"l.udiv",
					"l.urem",
				},
			)
		},
	)
}

// True when operand o names a `ptr-raw` value (produced by `l.i64.to.ptr`).
func xaBeLeafUbPtrP(ref any, o any) any {
	return (!(xaBeLeafRwDop(ref, xaBeLeafRwVname(o), "l.i64.to.ptr") == nil))
}

// Per-instruction obligation: allowlisted op; `h.const` only an in-range fixnum `val`; foreign memory on `ptr-raw`
// bases with an admitted width; `l.memcpy` length `0 <= k <= 64`; `l.i64.to.ptr` carrying `("cap" "ffi")`; no residual
// `"u32"` on a division; overflow/division destinations `i64`.
func xaBeLeafUbInstOkP(ref any, i any) any {
	op := xaBeLeafRwOp(i)
	a0 := xaBeLeafRwArg(i, 0)
	as := xaAirInstArgs(i)
	return alAnd(
		xaBeLeafUbOpOkP(op),
		func() any {
			return func() any {
				if alEqual(op, "h.const") {
					return alAnd(
						alEqual(xaBeLeafRwDty(i), "val"),
						func() any {
							return alAnd(
								pairp(a0),
								func() any {
									return alAnd(alEq(alHead(a0), alSym("imm-i")), func() any { return xaBeLeafIvFixP(nth(1, a0)) })
								},
							)
						},
					)
				} else if (alEqual(op, "l.load") ||
					alEqual(op, "l.loadx") ||
					alEqual(op, "l.store") ||
					alEqual(op, "l.storex")) {
					return alAnd(
						pairp(a0),
						func() any {
							return alAnd(
								alEq(alHead(a0), alSym("imm-type")),
								func() any {
									return alAnd(
										member(alStr(nth(1, a0)), []any{"i8", "i16", "i32", "i64", "f32", "f64"}),
										func() any {
											return xaBeLeafUbPtrP(ref, xaBeLeafRwArg(i, 1))
										},
									)
								},
							)
						},
					)
				} else if alEqual(op, "l.memcpy") {
					return alAnd(
						(xaListLen(as) == 3),
						func() any {
							return alAnd(
								xaBeLeafUbPtrP(ref, nth(0, as)),
								func() any {
									return alAnd(
										xaBeLeafUbPtrP(ref, nth(1, as)),
										func() any {
											return (pairp(nth(2, as)) &&
												alEq(alHead(nth(2, as)), alSym("imm-i")) &&
												(nth(1, nth(2, as)) >= 0) &&
												(nth(1, nth(2, as)) <= 64))
										},
									)
								},
							)
						},
					)
				} else if alEqual(op, "l.i64.to.ptr") {
					c := xaAirVGetAttr(xaAirInstAttrs(i), "cap")
					return alAnd(c, func() any { return alEqual(alStr(alTail(c)), "ffi") })
				} else if alTruthy(xaBeX64LeafInP(op, []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) {
					return (alEqual(xaBeLeafRwDty(i), "i64") && (xaAirVGetAttr(xaAirInstAttrs(i), "u32") == nil))
				} else {
					return true
				}
			}()
		},
	)
}

// Every instruction of every block satisfies its obligation.
func xaBeLeafUbInstsOkP(ref any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafUbIsOkP(ref, xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return xaBeLeafUbInstsOkP(ref, alTail(ns))
	} else {
		return nil
	}
}

func xaBeLeafUbIsOkP(ref any, is any) any {
	if (is == nil) {
		return true
	} else if alTruthy(xaBeLeafUbInstOkP(ref, alHead(is))) {
		return xaBeLeafUbIsOkP(ref, alTail(is))
	} else {
		return nil
	}
}

// Terminator obligation: `jump`, `br`, `switch`, `ret`, or `(trap "leaf_bail")` with zero extra operands at
// `touched-effect == false` (Step 3f: no surviving `call.rt`/`tailcall`/other trap anywhere).
func xaBeLeafUbTermsOkP(ref any, ns any, tch any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(func() any {
		b := xaBeLeafRwBlk(ref, alHead(ns))
		op := xaBeLeafRwTop(b)
		return alOr(
			member(op, []any{"jump", "br", "switch", "ret"}),
			func() any {
				return alAnd(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)), func() any { return (!(alHas(tch, alHead(ns)))) })
			},
		)
	}()) {
		return xaBeLeafUbTermsOkP(ref, alTail(ns), tch)
	} else {
		return nil
	}
}

// Closed-sort obligation for every `val` value (instruction destinations and block/function parameters): it must be
// `val-fx` (re-derived `Z` at its definition); any `val` with no sort (nil, BigInt, heap, boxes) declines.
func xaBeLeafUbValsFxP(ref any, an any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafUbBlkValsFxP(ref, an, alHead(ns))) {
		return xaBeLeafUbValsFxP(ref, an, alTail(ns))
	} else {
		return nil
	}
}

func xaBeLeafUbBlkValsFxP(ref any, an any, bn any) any {
	b := xaBeLeafRwBlk(ref, bn)
	return alAnd(
		xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValNames(xaBeLeafRbParams(b), nil)),
		func() any {
			return xaBeLeafUbNamesFxP(an, bn, xaBeLeafUbValDsts(xaBeLeafRbInsts(b), nil))
		},
	)
}

func xaBeLeafUbValNames(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alEqual(alStr(xaAirVParamType(alHead(ps))), "val") {
		return xaBeLeafUbValNames(alTail(ps), alCons(alHead(alHead(ps)), acc))
	} else {
		return xaBeLeafUbValNames(alTail(ps), acc)
	}
}

func xaBeLeafUbValDsts(is any, acc any) any {
	if (is == nil) {
		return acc
	} else {
		return xaBeLeafUbValDsts(alTail(is), xaBeLeafUbValNames(xaAirInstDsts(alHead(is)), acc))
	}
}

func xaBeLeafUbNamesFxP(an any, bn any, ns any) any {
	if (ns == nil) {
		return true
	} else if alTruthy(xaBeLeafIvZ(xaBeLeafRwAv(an, bn, []any{alSym("var"), alHead(ns)}))) {
		return xaBeLeafUbNamesFxP(an, bn, alTail(ns))
	} else {
		return nil
	}
}

// Representation tags are final and agree with the parameter carriers: `val` for `tagged-*`/`raw-i32`/`raw-u32`,
// `i64` for `raw-u64-mod`/`raw-bool`/`raw-ptr56`, `f64` for `raw-f64`.
func xaBeLeafUbTagsOkP(ref any, ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(func() any {
		tg := alGet(alGet(ref, "tags"), alHead(alHead(ps)))
		ty := alStr(xaAirVParamType(alHead(ps)))
		if alTruthy(member(
			tg,
			[]any{"tagged-61-signed", "tagged-60-unsigned", "tagged-56-ptr", "raw-i32", "raw-u32"},
		)) {
			return alEqual(ty, "val")
		} else if alTruthy(member(tg, []any{"raw-u64-mod", "raw-bool", "raw-ptr56"})) {
			return alEqual(ty, "i64")
		} else if alEqual(tg, "raw-f64") {
			return alEqual(ty, "f64")
		} else {
			return nil
		}
	}()) {
		return xaBeLeafUbTagsOkP(ref, alTail(ps))
	} else {
		return nil
	}
}

// True when ref contains a `(trap "leaf_bail")`.
func xaBeLeafUbHasBailP(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafUbHasBailP(ref, alTail(ns))
	}
}

// True when some instruction of ref is `l.i64.to.ptr`.
func xaBeLeafUbHasI2pP(ref any) any {
	return pairp(xaBeLeafUbInstsWhere(ref, alGet(ref, "order"), []any{"l.i64.to.ptr"}, nil, nil))
}

// Re-derived final obligations on ref (shared by the unboxer and the validator): the final post-fixpoint exists,
// tags and carriers agree, every instruction and terminator is admitted (Step 3f), every `val` is `val-fx`, the
// return type is the uniform type, and `(caps ffi)` covers every `l.i64.to.ptr`.
func xaBeLeafUbFinalOkP(ref any) any {
	ra := xaBeLeafRwAn(ref)
	ref1 := alHead(ra)
	an := alTail(ra)
	ns := alGet(ref1, "order")
	return alAnd(
		(!(alEq(an, alSym("fail")))),
		func() any {
			return alAnd(
				xaBeLeafUbTagsOkP(ref1, alGet(ref1, "params")),
				func() any {
					return alAnd(
						alEqual(alGet(ref1, "rets"), []any{xaBeLeafRwUniformRet(alGet(ref1, "cret"))}),
						func() any {
							return alAnd(
								xaBeLeafUbInstsOkP(ref1, ns),
								func() any {
									return alAnd(
										xaBeLeafUbTermsOkP(ref1, ns, xaBeLeafRwTouched(ref1)),
										func() any {
											return alAnd(
												xaBeLeafUbValsFxP(ref1, an, ns),
												func() any {
													return alOr(
														(!alTruthy(xaBeLeafUbHasI2pP(ref1))),
														func() any {
															return xaAirCapAllowedP(
																xaAirCapBit("ffi"),
																func() any {
																	c := alGet(ref1, "caps")
																	if (c == nil) {
																		return 0
																	} else {
																		return c
																	}
																}(),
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

// Used effect mask of AIR function f (body ops plus the loop `div` bit, as `xa-air-v-check-caps-and-effects`).
func xaBeLeafUbUsedEff(f any) any {
	blks := xaAirFnBlocks(f)
	res := xaAirVCapsEffBlks(
		blks,
		0,
		xaAirVNblks(blks),
		nil,
		xaAirFnCaps(f),
		map[any]any{},
		xaAirFnName(f),
		0,
		nil,
	)
	cfg := xaBeLeafIvCfg(f)
	rpo := func() any { if alEq(cfg, alSym("fail")) { return nil }; return xaBeLeafIvRpo(cfg) }()
	pos := xaBeLeafIvRpoPos(rpo, 0, map[any]any{})
	loopP := alAnd((!(alEq(cfg, alSym("fail")))), func() any { return xaBeLeafUbRetreatP(cfg, rpo, pos) })
	return (alHead(res) | func() any { if (alTruthy(loopP) && (xaAirVHasAttrP(xaAirFnAttrs(f), "total") == nil)) { return 64 }; return 0 }())
}

func xaBeLeafUbRetreatP(cfg any, rpo any, pos any) any {
	if (rpo == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbRetreatRs(xaBeLeafIvSuccs(cfg, alHead(rpo)), alHead(rpo), pos)) {
		return true
	} else {
		return xaBeLeafUbRetreatP(cfg, alTail(rpo), pos)
	}
}

func xaBeLeafUbRetreatRs(rs any, b any, pos any) any {
	if (rs == nil) {
		return nil
	} else if (alGet(pos, nth(1, alHead(rs))) <= alGet(pos, b)) {
		return true
	} else {
		return xaBeLeafUbRetreatRs(alTail(rs), b, pos)
	}
}

// Build the unprivileged clone function from ref: recomputed `used-eff`, caps verbatim, fn-pre attributes, and NO
// `"no-tc"` / `"noguard"`.
func xaBeLeafUbMkUnpriv(ref any) any {
	f0 := xaBeLeafRwToFn(ref)
	ue := xaBeLeafUbUsedEff(f0)
	return xaAirMkFn(
		xaAirFnName(f0),
		xaAirFnParams(f0),
		xaAirFnRets(f0),
		ue,
		xaAirFnCaps(f0),
		xaAirFnBlocks(f0),
		xaAirFnValtbl(f0),
		xaAirFnValord(f0),
		xaAirFnBlkidx(f0),
		xaAirFnAttrs(f0),
	)
}

// Comparable form of an instruction: destinations, op, operands, attributes (facts and source spans excluded).
func xaBeLeafUbInstKey(i any) any {
	return []any{xaAirInstDsts(i), alStr(xaAirInstOp(i)), xaAirInstArgs(i), xaAirInstAttrs(i)}
}

func xaBeLeafUbTermKey(tm any) any {
	return []any{alStr(xaAirTermOp(tm)), xaAirTermArgs(tm)}
}

func xaBeLeafUbInstsKey(is any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeLeafUbInstsKey(is, alWrap((i + 1)), n, alCons(xaBeLeafUbInstKey(xaAirVInstAt(is, i)), acc))
	}
}

func xaBeLeafUbBlkKey(b any) any {
	return []any{
		xaAirBlkName(b),
		xaAirBlkParams(b),
		xaBeLeafUbInstsKey(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nil),
		xaBeLeafUbTermKey(xaAirBlkTerm(b)),
		xaAirBlkAttrs(b),
	}
}

func xaBeLeafUbBlksKey(bs any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaBeLeafUbBlksKey(bs, alWrap((i + 1)), n, alCons(xaBeLeafUbBlkKey(xaAirVBlkAt(bs, i)), acc))
	}
}

// Exact equality of two AIR functions in name, parameters, return types, function attributes, `used-eff`, caps, and
// every block (labels, block parameters, ordered instructions with operands and attributes, terminators).
func xaBeLeafUbFnEqualP(a any, b any) any {
	return alAnd(
		alEqual(alStr(xaAirFnName(a)), alStr(xaAirFnName(b))),
		func() any {
			return alAnd(
				alEqual(xaAirFnParams(a), xaAirFnParams(b)),
				func() any {
					return alAnd(
						alEqual(xaAirFnRets(a), xaAirFnRets(b)),
						func() any {
							return alAnd(
								alEqual(xaAirFnAttrs(a), xaAirFnAttrs(b)),
								func() any {
									return alAnd(
										alEqual(xaAirFnEffects(a), xaAirFnEffects(b)),
										func() any {
											return alAnd(
												alEqual(xaAirFnCaps(a), xaAirFnCaps(b)),
												func() any {
													return func() any {
														ba := xaAirFnBlocks(a)
														bb := xaAirFnBlocks(b)
														return ((xaAirVNblks(ba) == xaAirVNblks(bb)) &&
															alEqual(xaBeLeafUbBlksKey(ba, 0, xaAirVNblks(ba), nil), xaBeLeafUbBlksKey(bb, 0, xaAirVNblks(bb), nil)))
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
}

// Effect trace of a block: in-order `(op . dst)` of its allocation, memory, TC, call, division, and FP instructions.
func xaBeLeafUbEffects(is any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(is, i)
		return xaBeLeafUbEffects(
			is,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(xaBeLeafRwEffectOpP(xaBeLeafRwOp(ins))) { return alCons(alCons(xaBeLeafRwOp(ins), xaBeLeafRwD0(ins)), acc) }; return acc }(),
		)
	}
}

// Suffix non-nil destination names of effect list es with sfx (preserving destination-less stores verbatim).
func xaBeLeafUbEffSfx(es any, sfx any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbEffSfx(
			alTail(es),
			sfx,
			alCons(alCons(alHead(alHead(es)), func() any { if alTruthy(alTail(alHead(es))) { return alCat(alTail(alHead(es)), sfx) }; return nil }()), acc),
		)
	}
}

// Seed expected effect map `bn -> effects(bn)` from fn-pre blocks.
func xaBeLeafUbEffInit(bs any, i any, n any, em any) any {
	if (i >= n) {
		return em
	} else {
		b := xaAirVBlkAt(bs, i)
		return xaBeLeafUbEffInit(
			bs,
			alWrap((i + 1)),
			n,
			alPut(em, xaAirBlkName(b), xaBeLeafUbEffects(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nil)),
		)
	}
}

// Duplicate origin effect trace into each R0 split copy with its suffix.
func xaBeLeafUbEffR0(orig any, copies any, base any, em any) any {
	if (copies == nil) {
		return em
	} else {
		c := alHead(copies)
		sfx := alSub(c, alLen(orig), alLen(c))
		return xaBeLeafUbEffR0(orig, alTail(copies), base, alPut(em, c, xaBeLeafUbEffSfx(base, sfx, nil)))
	}
}

// Replay chronological (oldest-first) log entries onto `(em . r8)` in O((|log| + total_split_copies) * max_blk_eff)
// (plus constant work per entry/copy when traces are empty; each `R0` entry fans out across all split copies in that
// entry, and the 4096-inst pre-unbox cap bounds input instructions rather than total copied trace volume): tracks exact
// ordered effects per block across R0 splits, R8 bailouts, R10m merges, fresh R6 blocks, and 4-tuple deletions;
// returns 'fail if any merge or deletion misses a block/effect.
func xaBeLeafUbEffReplay(es any, em any, r8 any) any {
	if (es == nil) {
		return alCons(em, r8)
	} else {
		e := alHead(es)
		tag := func() any { if pairp(e) { return nth(0, e) }; return nil }()
		if (alEq(tag, alSym("r0")) && pairp(nth(2, e))) {
			if (!(alHas(em, nth(1, e)))) {
				return alSym("fail")
			} else {
				return xaBeLeafUbEffReplay(
					alTail(es),
					alDel(xaBeLeafUbEffR0(nth(1, e), nth(2, e), alGet(em, nth(1, e)), em), nth(1, e)),
					r8,
				)
			}
		} else if ((alEq(tag, alSym("r0")) && alEq(nth(2, e), alSym("bail"))) || alEq(tag, alSym("r6ok"))) {
			return xaBeLeafUbEffReplay(alTail(es), alPut(em, nth(1, e), nil), r8)
		} else if alEq(tag, alSym("r8")) {
			return xaBeLeafUbEffReplay(alTail(es), alPut(em, nth(1, e), nil), alPut(r8, nth(1, e), true))
		} else if alEq(tag, alSym("r10m")) {
			if ((!(alHas(em, nth(1, e)))) || (!(alHas(em, nth(2, e))))) {
				return alSym("fail")
			} else {
				return xaBeLeafUbEffReplay(
					alTail(es),
					alDel(alPut(em, nth(1, e), xaAppendFast(alGet(em, nth(1, e)), alGet(em, nth(2, e)))), nth(2, e)),
					r8,
				)
			}
		} else if alEq(tag, alSym("r5u64add")) {
			bn := func() any { if pairp(alTail(e)) { return nth(1, e) }; return nil }()
			if (!((xaListLen(e) == 5) &&
				(alEqual(nth(3, e), "l.urem") || alEqual(nth(3, e), "l.udiv")) &&
				alEq(nth(4, e), alSym("add")) &&
				alHas(em, bn))) {
				return alSym("fail")
			} else {
				return xaBeLeafUbEffReplay(
					alTail(es),
					alPut(em, bn, xaAppendFast(alGet(em, bn), []any{alCons(nth(3, e), nth(2, e))})),
					r8,
				)
			}
		} else if alEq(tag, alSym("r9g")) {
			dbn := nth(1, e)
			okn := nth(2, e)
			bln := nth(3, e)
			dn := nth(4, e)
			sp := func() any { if (alHas(em, dbn) && (!(alHas(em, okn))) && (!(alHas(em, bln)))) { return xaBeLeafUbEffSplit(alGet(em, dbn), dn, nil) }; return nil }()
			if (sp == nil) {
				return alSym("fail")
			} else {
				return xaBeLeafUbEffReplay(
					alTail(es),
					alPut(alPut(alPut(em, dbn, alHead(sp)), okn, alTail(sp)), bln, nil),
					alPut(r8, bln, true),
				)
			}
		} else if (pairp(e) && (xaListLen(e) == 4) && alTruthy(xaBeLeafRwEffectOpP(nth(3, e)))) {
			bn := nth(1, e)
			it := alCons(nth(3, e), nth(2, e))
			if ((!(alHas(em, bn))) || (!(alTruthy(member(it, alGet(em, bn)))))) {
				return alSym("fail")
			} else {
				return xaBeLeafUbEffReplay(alTail(es), alPut(em, bn, xaBeLeafRwListRm(alGet(em, bn), it)), r8)
			}
		} else {
			return xaBeLeafUbEffReplay(alTail(es), em, r8)
		}
	}
}

// Complete, ordered effect accounting (Section 3.4 (b)), checked independently of the appliers: replays the log
// chronologically over `fn-pre`'s per-block effect traces (handling R0 splits, R8 bailouts, R10m merges, and every
// logged footprint deletion) and requires every surviving clone block to match its exact ordered effect list.
func xaBeLeafUbEffectsOkP(fnPre any, lfn any, log any) any {
	pb := xaAirFnBlocks(fnPre)
	em0 := xaBeLeafUbEffInit(pb, 0, xaAirVNblks(pb), map[any]any{})
	rep := xaBeLeafUbEffReplay(reverse(log), em0, map[any]any{})
	lb := xaAirFnBlocks(lfn)
	if alEq(rep, alSym("fail")) {
		return nil
	} else {
		return xaBeLeafUbEffectsChk(alHead(rep), alTail(rep), lb, 0, xaAirVNblks(lb))
	}
}

func xaBeLeafUbBlkIndex(bs any, i any, m any) any {
	if (i >= xaAirVNblks(bs)) {
		return m
	} else {
		return xaBeLeafUbBlkIndex(
			bs,
			alWrap((i + 1)),
			alPut(m, xaAirBlkName(xaAirVBlkAt(bs, i)), xaAirVBlkAt(bs, i)),
		)
	}
}

func xaBeLeafUbEffectsChk(em any, r8 any, lb any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(lb, i)
		bn := xaAirBlkName(b)
		le := xaBeLeafUbEffects(xaAirBlkInsts(b), 0, xaAirVNinsts(xaAirBlkInsts(b)), nil)
		return alAnd(
			alHas(em, bn),
			func() any {
				return alAnd(
					alEqual(alGet(em, bn), le),
					func() any {
						return alAnd(
							alOr((!(alHas(r8, bn))), func() any { return xaBeLeafRwBailTermP(xaAirBlkTerm(b)) }),
							func() any {
								return xaBeLeafUbEffectsChk(em, r8, lb, alWrap((i + 1)), n)
							},
						)
					},
				)
			},
		)
	}
}

// Split effect list `es` at the first `(op . dn)` entry: returns `(pre . post)` or nil.
func xaBeLeafUbEffSplit(es any, dn any, pre any) any {
	if (es == nil) {
		return nil
	} else if alEqual(alTail(alHead(es)), dn) {
		return alCons(reverse(pre), es)
	} else {
		return xaBeLeafUbEffSplit(alTail(es), dn, alCons(alHead(es), pre))
	}
}

// Single O(|log|) pass building `(mm rm r0s r8m)` maps for O(N + |log|) exit accounting.
func xaBeLeafUbExitMaps(es any, mm any, rm any, r0s any, r8m any) any {
	if (es == nil) {
		return []any{mm, rm, r0s, r8m}
	} else {
		e := alHead(es)
		tag := func() any { if pairp(e) { return nth(0, e) }; return nil }()
		if alEq(tag, alSym("r10m")) {
			return xaBeLeafUbExitMaps(alTail(es), alPut(mm, nth(2, e), nth(1, e)), rm, r0s, r8m)
		} else if alEq(tag, alSym("r9g")) {
			return xaBeLeafUbExitMaps(
				alTail(es),
				alPut(mm, nth(1, e), nth(2, e)),
				rm,
				r0s,
				alPut(r8m, nth(3, e), true),
			)
		} else if alEq(tag, alSym("prune")) {
			return xaBeLeafUbExitMaps(alTail(es), mm, alPut(rm, nth(1, e), true), r0s, r8m)
		} else if (alEq(tag, alSym("r0")) && pairp(nth(2, e))) {
			return xaBeLeafUbExitMaps(alTail(es), mm, alPut(rm, nth(1, e), true), alPut(r0s, nth(1, e), true), r8m)
		} else if alEq(tag, alSym("r8")) {
			return xaBeLeafUbExitMaps(alTail(es), mm, rm, r0s, alPut(r8m, nth(1, e), true))
		} else {
			return xaBeLeafUbExitMaps(alTail(es), mm, rm, r0s, r8m)
		}
	}
}

// Follow R10m owner chain with path-compression memoization (`(owner . memo1)`), bounded at 1024 hops.
func xaBeLeafUbOwnerMemo(mm any, memo any, bn any) any {
	if alHas(memo, bn) {
		return alCons(alGet(memo, bn), memo)
	} else {
		return xaBeLeafUbOwnerWalk(mm, memo, bn, nil, 1024)
	}
}

func xaBeLeafUbOwnerWalk(mm any, memo any, cur any, trail any, fuel any) any {
	if alHas(memo, cur) {
		return alCons(alGet(memo, cur), xaBeLeafUbMemoFill(memo, trail, alGet(memo, cur)))
	} else if (fuel <= 0) {
		return alCons(cur, memo)
	} else if (!(alHas(mm, cur))) {
		return alCons(cur, xaBeLeafUbMemoFill(memo, alCons(cur, trail), cur))
	} else {
		return xaBeLeafUbOwnerWalk(mm, memo, alGet(mm, cur), alCons(cur, trail), alWrap((fuel - 1)))
	}
}

func xaBeLeafUbMemoFill(memo any, trail any, root any) any {
	if (trail == nil) {
		return memo
	} else {
		return xaBeLeafUbMemoFill(alPut(memo, alHead(trail), root), alTail(trail), root)
	}
}

// Exit accounting (Section 3.4 (b)), O(N + |log|): every `ret` / `trap` exit block of fn-pre appears in the clone
// in the same (or R10m-merged owning) block (`ret` stays `ret` or becomes R6 `br`; `trap` becomes R8
// `(trap "leaf_bail")`), or the log proves its block removed; non-exit blocks skip owner walks.
func xaBeLeafUbExitsOkP(fnPre any, lfn any, log any) any {
	ems := xaBeLeafUbExitMaps(reverse(log), map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{})
	return xaBeLeafUbExitsBlks(
		xaAirFnBlocks(fnPre),
		0,
		xaBeLeafUbBlkIndex(xaAirFnBlocks(lfn), 0, map[any]any{}),
		nth(0, ems),
		nth(1, ems),
		nth(2, ems),
		nth(3, ems),
		map[any]any{},
	)
}

func xaBeLeafUbExitsBlks(bs any, i any, lm any, mm any, rm any, r0s any, r8m any, memo any) any {
	if (i >= xaAirVNblks(bs)) {
		return true
	} else {
		b := xaAirVBlkAt(bs, i)
		op := alStr(xaAirTermOp(xaAirBlkTerm(b)))
		if (!(alEqual(op, "ret") || alEqual(op, "trap"))) {
			return xaBeLeafUbExitsBlks(bs, alWrap((i + 1)), lm, mm, rm, r0s, r8m, memo)
		} else {
			bn := xaAirBlkName(b)
			om := xaBeLeafUbOwnerMemo(mm, memo, bn)
			ow := alHead(om)
			memo1 := alTail(om)
			c := func() any { if alHas(lm, ow) { return alGet(lm, ow) }; return nil }()
			cop := func() any { if alTruthy(c) { return alStr(xaAirTermOp(xaAirBlkTerm(c))) }; return "" }()
			return alAnd(
				func() any {
					if (c == nil) {
						return (alHas(rm, bn) || alHas(rm, ow) || alHas(r0s, bn))
					} else if alEqual(op, "ret") {
						return alOr(
							alEqual(cop, "ret"),
							func() any {
								return alOr(
									alEqual(cop, "br"),
									func() any {
										return alAnd(xaBeLeafRwBailTermP(xaAirBlkTerm(c)), func() any { return alHas(r8m, ow) })
									},
								)
							},
						)
					} else {
						return alAnd(
							xaBeLeafRwBailTermP(xaAirBlkTerm(c)),
							func() any {
								return alOr(alHas(r8m, ow), func() any { return xaBeLeafRwBailTermP(xaAirBlkTerm(b)) })
							},
						)
					}
				}(),
				func() any {
					return xaBeLeafUbExitsBlks(bs, alWrap((i + 1)), lm, mm, rm, r0s, r8m, memo1)
				},
			)
		}
	}
}

// Replay script steps from ref, returning the final ref or 'fail at the first step that fails to re-prove.
func xaBeLeafUbReplay(ref any, steps any) any {
	if (steps == nil) {
		return ref
	} else {
		r := xaBeLeafUbStep(ref, alHead(steps))
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbReplay(r, alTail(steps))
		}
	}
}

// Build packed module static-data descriptor `#(leaf-mod-data v-data-map bigs-map)` from `(xa-air-mod-data lmod)`
// for pre-unbox AIR verification and R1b constant-BigInt folding (unprivileged only; malformed data returns nil).
func xaBeLeafModDataPack(modData any) any {
	if (modData == nil) {
		return nil
	} else {
		vr := xaAirVBuildDataMapOpts(modData, map[any]any{}, nil, nil)
		if (!(alTail(vr) == nil)) {
			return nil
		} else {
			return []any{alSym("leaf-mod-data"), alHead(vr), xaBeLeafModBigs(modData, map[any]any{})}
		}
	}
}

func xaBeLeafModBigs(ds any, m any) any {
	if (ds == nil) {
		return m
	} else {
		d := alHead(ds)
		lbl := alStr(nth(0, d))
		kind := alStr(nth(1, d))
		pl := func() any { if (pairp(alTail(d)) && pairp(alTail(alTail(d)))) { return nth(2, d) }; return nil }()
		return xaBeLeafModBigs(
			alTail(ds),
			func() any { if (alEqual(kind, "bigint") && numberp(pl) && (!f64p(pl)) && (!alTruthy(xaBeLeafIvFixP(pl)))) { return alPut(m, lbl, pl) }; return m }(),
		)
	}
}

func xaBeLeafMdVdm(md any) any {
	if (vecp(md) && (alLen(md) == 3) && alEq(alVecRef(md, 0), alSym("leaf-mod-data"))) {
		return alVecRef(md, 1)
	} else {
		return map[any]any{}
	}
}

func xaBeLeafMdBigs(md any) any {
	if (vecp(md) && (alLen(md) == 3) && alEq(alVecRef(md, 0), alSym("leaf-mod-data"))) {
		return alVecRef(md, 2)
	} else {
		return map[any]any{}
	}
}

// Extract packed module data from leaf index `idx` (under symbol key `'xa-leaf-mod-data`), or nil.
func xaBeLeafIdxModData(idx any) any {
	if (mapp(idx) && alHas(idx, alSym("xa-leaf-mod-data"))) {
		return alGet(idx, alSym("xa-leaf-mod-data"))
	} else {
		return nil
	}
}

// Translation validator with optional packed module data `mdata`, returning final replay state `ref` or nil.
func xaBeLeafUbVerifyFnRefData(fnPre any, lfnUnpriv any, cps any, cret any, script any, mdata any) any {
	return xaBeLeafUbVerifyFnRefFrom(fnPre, lfnUnpriv, cps, cret, script, mdata, nil)
}

// The same, with pre `(k . ref-k)` (or nil) the replay of script's first k steps from fn-pre, computed once and shared by
// two scripts with that common prefix (replay is a pure function of the steps, so replaying the rest from ref-k is
// the replay of the whole script).
func xaBeLeafUbVerifyFnRefFrom(fnPre any, lfnUnpriv any, cps any, cret any, script any, mdata any, pre any) any {
	ref := func() any {
		if (!(alTruthy(xaBeLeafUbPreSizeOkP(fnPre)) && alTruthy(xaBeLeafUbSizeOkP(lfnUnpriv)))) {
			return alSym("fail")
		} else if pairp(pre) {
			if alEq(alTail(pre), alSym("fail")) {
				return alSym("fail")
			} else {
				return xaBeLeafUbReplay(alTail(pre), xaBeLeafUbDrop(script, alHead(pre)))
			}
		} else {
			return xaBeLeafUbReplay(xaBeLeafRwOfFnEx(fnPre, cps, cret, xaBeLeafMdBigs(mdata)), script)
		}
	}()
	if ((!(alEq(ref, alSym("fail")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(lfnUnpriv), "noguard")))) &&
		alTruthy(xaBeLeafUbFinalOkP(ref)) &&
		alTruthy(func() any {
			rf := xaBeLeafUbMkUnpriv(ref)
			de := func() any {
				e := xaAirFnEffects(fnPre)
				if (e == nil) {
					return 0
				} else {
					return e
				}
			}()
			allow := (de | func() any { if alTruthy(xaBeLeafUbHasBailP(ref, alGet(ref, "order"))) { return 288 }; return 0 }())
			ue := xaAirFnEffects(rf)
			return alAnd(
				((ue & allow) == ue),
				func() any {
					return alAnd(
						xaBeLeafUbFnEqualP(rf, lfnUnpriv),
						func() any {
							return alAnd(
								xaBeLeafUbEffectsOkP(fnPre, lfnUnpriv, alGet(ref, "log")),
								func() any {
									return xaBeLeafUbExitsOkP(fnPre, lfnUnpriv, alGet(ref, "log"))
								},
							)
						},
					)
				},
			)
		}())) {
		return ref
	} else {
		return nil
	}
}

// Per-division witness table of clone f in AIR order (blocks, then instructions): one record `(name kind . val)` per AIR
// division keyed by its SSA destination name (the identity the selector tags its MIR division with in a clone context),
// with the validator's re-derived R9 witness `('w1 . u)` / `('w2 . sar-p)` from replay map nz, or `('none . nil)` for a
// division without one (Section 3.4: the validator passes the MIR verifier, per division, the witness kind and the
// expected copy-chain shape).
func xaBeLeafUbWits(f any, nz any) any {
	return xaBeLeafUbWitsB(
		xaAirFnBlocks(f),
		0,
		func() any { if (nz == nil) { return map[any]any{} }; return nz }(),
		nil,
	)
}

func xaBeLeafUbWitsB(bs any, i any, nz any, acc any) any {
	if (i >= xaAirVNblks(bs)) {
		return reverse(acc)
	} else {
		return xaBeLeafUbWitsB(
			bs,
			alWrap((i + 1)),
			nz,
			xaBeLeafUbWitsIs(xaAirBlkInsts(xaAirVBlkAt(bs, i)), 0, nz, acc),
		)
	}
}

func xaBeLeafUbWitsIs(is any, k any, nz any, acc any) any {
	if (k >= xaAirVNinsts(is)) {
		return acc
	} else {
		ins := xaAirVInstAt(is, k)
		d := xaBeLeafRwD0(ins)
		return xaBeLeafUbWitsIs(
			is,
			alWrap((k + 1)),
			nz,
			func() any { if alTruthy(xaBeX64LeafInP(xaBeLeafRwOp(ins), []any{"l.sdiv", "l.srem", "l.udiv", "l.urem"})) { return alCons(alCons(d, func() any { if (alTruthy(d) && alHas(nz, d) && pairp(alGet(nz, d))) { return alGet(nz, d) }; return alCons(alSym("none"), nil) }()), acc) }; return acc }(),
		)
	}
}

// Verify an AIR function unprivileged through `xa-air-v-verify-fn-opts2` with data-map `dm` and `allow-leaf-bail-p`.
func xaBeLeafUbVerifyAirDmP(f any, dm any, allowLeafBailP any) any {
	return alHead(xaAirVVerifyFnOpts2(
		f,
		nil,
		alPut(map[any]any{}, xaAirFnName(f), f),
		func() any { if mapp(dm) { return dm }; return map[any]any{} }(),
		nil,
		allowLeafBailP,
	))
}

// Verify an AIR function unprivileged against empty data-map (soundness backstop guaranteeing zero `imm-data` survives
// in `lfn-unpriv`; cold/dead static data in `fn-pre` pruned by R1/R8 or deleted by R10 is permitted before search).
func xaBeLeafUbVerifyAirP(f any, allowLeafBailP any) any {
	return xaBeLeafUbVerifyAirDmP(f, map[any]any{}, allowLeafBailP)
}

// Pre-unbox admission caps (paired with O(1) incremental def/use/pred index lookups, O(V + E) worklist touched
// propagation after NON_PRE seed classification, indexed W2 witness lookup, and a `1024 + 12 * (blks + insts)`
// applier-attempt cap; the cap bounds attempts, not per-attempt work such as R1/R8 CFG pruning) and tight post-unbox
// emitted-clone caps (Section 6.3, enforced on `lfn-unpriv` after dead cold-block pruning, DCE, and R10m merging).
func xaBeLeafUbPreMaxBlks() any {
	return 768
}

func xaBeLeafUbPreMaxInsts() any {
	return 4096
}

func xaBeLeafUbMaxBlks() any {
	return 384
}

func xaBeLeafUbMaxInsts() any {
	return 3072
}

func xaBeLeafUbNinsts(bs any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeLeafUbNinsts(
			bs,
			alWrap((i + 1)),
			n,
			alWrap((acc + xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(bs, i))))),
		)
	}
}

func xaBeLeafUbPreSizeOkP(f any) any {
	bs := xaAirFnBlocks(f)
	nb := xaAirVNblks(bs)
	return ((nb <= xaBeLeafUbPreMaxBlks()) && (xaBeLeafUbNinsts(bs, 0, nb, 0) <= xaBeLeafUbPreMaxInsts()))
}

func xaBeLeafUbSizeOkP(f any) any {
	bs := xaAirFnBlocks(f)
	nb := xaAirVNblks(bs)
	return ((nb <= xaBeLeafUbMaxBlks()) && (xaBeLeafUbNinsts(bs, 0, nb, 0) <= xaBeLeafUbMaxInsts()))
}

// True when every C parameter type and the C return type are in the unified leaf signature gate (Section 3.1).
func xaBeLeafUbSigP(cps any, cret any) any {
	return alAnd(
		xaBeX64LeafInP(cret, []any{"i64", "int", "u64", "i32", "u32", "bool", "void", "f64"}),
		func() any {
			return xaBeLeafUbCpsOkP(cps)
		},
	)
}

func xaBeLeafUbCpsOkP(cps any) any {
	if (cps == nil) {
		return true
	} else if alTruthy(xaBeX64LeafInP(
		xaBeX64ParamFty(alHead(cps)),
		[]any{"i64", "int", "u64", "c-ptr", "i32", "u32", "bool", "f64"},
	)) {
		return xaBeLeafUbCpsOkP(alTail(cps))
	} else {
		return nil
	}
}

// Collect non-entry `touched == false` blocks still holding an irreducible instruction, non-bail trap, or a NON_PRE
// instruction (such as an un-witnessed slow-path division) that strictly dominates a remaining irreducible block.
// Deepest non-entry `touched == false` strict dominator of any `touched == true` irreducible block in `ibs` (avoids
// bailing a live fast-path `l.alloc` when a sibling slow arm holds `touched == true` irreducible code).
func xaBeLeafUbR8ncIdomScan(ref any, an any, ns any, tch any, ibs any, best any) any {
	if (ns == nil) {
		if alTruthy(best) {
			return []any{best}
		} else {
			return nil
		}
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		bi := xaBeLeafIvBidx(an, bn)
		hit := alAnd(
			bi,
			func() any {
				return alAnd(
					(!(alHas(tch, bn))),
					func() any {
						return alAnd(
							(!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))),
							func() any {
								return xaBeLeafUbDomAnyTchP(ref, an, alGet(an, "idom"), bi, tch, ibs)
							},
						)
					},
				)
			},
		)
		return xaBeLeafUbR8ncIdomScan(
			ref,
			an,
			alTail(ns),
			tch,
			ibs,
			func() any { if alTruthy(hit) { return bn }; return best }(),
		)
	}
}

func xaBeLeafUbDomAnyTchP(ref any, an any, idom any, bi any, tch any, ibs any) any {
	if (ibs == nil) {
		return nil
	} else {
		ti := alHead(ibs)
		tn := xaAirBlkName(xaAirVBlkAt(alGet(alGet(an, "cfg"), "blks"), ti))
		if (alHas(tch, tn) && (!(bi == ti)) && alTruthy(xaBeLeafIvDomP(idom, bi, ti))) {
			return true
		} else {
			return xaBeLeafUbDomAnyTchP(ref, an, idom, bi, tch, alTail(ibs))
		}
	}
}

func xaBeLeafUbR8ncCands(ref any) any {
	rt := xaBeLeafRwTouchedRes(ref)
	ref1 := alHead(rt)
	tch := alTail(rt)
	ord := alGet(ref1, "order")
	direct0 := func() any { if pairp(ord) { return xaBeLeafUbR8ncScan(ref1, alTail(ord), tch, nil) }; return nil }()
	nonDef := xaBeLeafUbR8ncNondef(ref1, direct0, nil)
	if pairp(nonDef) {
		return alCons(ref1, nonDef)
	} else {
		ra := xaBeLeafRwAn(ref1)
		ref2 := alHead(ra)
		an := alTail(ra)
		ibs := func() any { if alEq(an, alSym("fail")) { return nil }; return xaBeLeafUbIrredBidxs(ref2, an, alTail(ord), nil) }()
		doms := func() any { if (ibs == nil) { return nil }; return xaBeLeafUbR8ncDomScan(ref2, an, alTail(ord), tch, ibs, nil) }()
		idoms := func() any { if (pairp(doms) || (ibs == nil)) { return nil }; return xaBeLeafUbR8ncIdomScan(ref2, an, alTail(ord), tch, ibs, nil) }()
		if pairp(doms) {
			return alCons(ref2, doms)
		} else if pairp(idoms) {
			return alCons(ref2, idoms)
		} else if pairp(direct0) {
			return alCons(ref2, []any{alHead(reverse(direct0))})
		} else {
			return alCons(ref2, nil)
		}
	}
}

func xaBeLeafUbR8ncNondef(ref any, bs any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		b := xaBeLeafRwBlk(ref, alHead(bs))
		return xaBeLeafUbR8ncNondef(
			ref,
			alTail(bs),
			func() any { if (alTruthy(b) && alTruthy(xaBeLeafUbDeferR8U64P(ref, b))) { return acc }; return alCons(alHead(bs), acc) }(),
		)
	}
}

func xaBeLeafUbR8ncScan(ref any, ns any, tch any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		hit := alAnd(
			(!(alHas(tch, bn))),
			func() any {
				return alAnd(
					(!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))),
					func() any {
						return xaBeLeafRwHasIrredP(ref, b)
					},
				)
			},
		)
		return xaBeLeafUbR8ncScan(
			ref,
			alTail(ns),
			tch,
			func() any { if alTruthy(hit) { return alCons(bn, acc) }; return acc }(),
		)
	}
}

func xaBeLeafUbIrredBidxs(ref any, an any, ns any, acc any) any {
	if (ns == nil) {
		return acc
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		bi := xaBeLeafIvBidx(an, bn)
		return xaBeLeafUbIrredBidxs(
			ref,
			an,
			alTail(ns),
			func() any { if (alTruthy(bi) && alTruthy(xaBeLeafRwHasIrredP(ref, b))) { return alCons(bi, acc) }; return acc }(),
		)
	}
}

func xaBeLeafUbDomAnyP(idom any, bi any, ibs any) any {
	if (ibs == nil) {
		return nil
	} else if ((!(bi == alHead(ibs))) && alTruthy(xaBeLeafIvDomP(idom, bi, alHead(ibs)))) {
		return true
	} else {
		return xaBeLeafUbDomAnyP(idom, bi, alTail(ibs))
	}
}

func xaBeLeafUbR8ncDomScan(ref any, an any, ns any, tch any, ibs any, acc any) any {
	if (ns == nil) {
		return reverse(acc)
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		bi := xaBeLeafIvBidx(an, bn)
		hit := alAnd(
			bi,
			func() any {
				return alAnd(
					(!(alHas(tch, bn))),
					func() any {
						return alAnd(
							(!alTruthy(xaBeLeafRwBailTermP(xaBeLeafRbTerm(b)))),
							func() any {
								return alAnd(
									xaBeLeafRwNonpreBlkAtP(ref, an, bn, b),
									func() any {
										return xaBeLeafUbDomAnyP(alGet(an, "idom"), bi, ibs)
									},
								)
							},
						)
					},
				)
			},
		)
		return xaBeLeafUbR8ncDomScan(
			ref,
			an,
			alTail(ns),
			tch,
			ibs,
			func() any { if alTruthy(hit) { return alCons(bn, acc) }; return acc }(),
		)
	}
}

// Late `R8nc` phase (up to `fuel` iterations): only runs after standard rounds stall with irreducible ops remaining;
// bails irreducible `touched == false` slow arms and re-runs standard rounds to simplify newly single-pred joins.
func xaBeLeafUbR8ncPhase(s any, r any, cap_2 any, fuel any, usedP any) any {
	ref := nth(0, s)
	if ((fuel <= 0) ||
		(nth(3, s) <= 0) ||
		(xaListLen(alGet(ref, "order")) > 320) ||
		alTruthy(xaBeLeafUbInstsOkP(ref, alGet(ref, "order")))) {
		return []any{s, r, usedP}
	} else {
		rc := xaBeLeafUbR8ncCands(ref)
		s0 := []any{alHead(rc), nth(1, s), nil, nth(3, s)}
		cs := alTail(rc)
		if (cs == nil) {
			return []any{s0, r, usedP}
		} else {
			r1 := alWrap((r + 1))
			s1 := xaBeLeafUbTryEach(s0, r1, alSym("r8nc"), cs)
			if (!(alTruthy(nth(2, s1)))) {
				return []any{s1, r1, usedP}
			} else {
				rr := xaBeLeafUbRounds(s1, alWrap((r1 + 1)), alWrap((r1 + 16)), xaBeLeafUbIrredCount(nth(0, s1)))
				return xaBeLeafUbR8ncPhase(alHead(rr), alTail(rr), cap_2, alWrap((fuel - 1)), true)
			}
		}
	}
}

// Search-only profitability gate for `R8nc`-assisted clones: rejects degenerate error-only stubs that ONLY return
// negative error constants/phis with zero foreign memory ops and zero non-negative fast-path returns.
func xaBeLeafUbR8ncProfitableP(ref any) any {
	return alOr(
		xaBeLeafUbHasMemOpP(ref, alGet(ref, "order")),
		func() any {
			return func() any {
				ra := xaBeLeafRwAn(ref)
				an := alTail(ra)
				return alAnd(
					(!(alEq(an, alSym("fail")))),
					func() any {
						return xaBeLeafUbHasGoodRetP(alHead(ra), an, alGet(ref, "order"), nil)
					},
				)
			}()
		},
	)
}

func xaBeLeafUbHasMemOpP(ref any, ns any) any {
	if (ns == nil) {
		return nil
	} else if alTruthy(xaBeLeafUbIsMemP(xaBeLeafRbInsts(xaBeLeafRwBlk(ref, alHead(ns))))) {
		return true
	} else {
		return xaBeLeafUbHasMemOpP(ref, alTail(ns))
	}
}

func xaBeLeafUbIsMemP(is any) any {
	if (is == nil) {
		return nil
	} else if alTruthy(xaBeX64LeafInP(
		xaBeLeafRwOp(alHead(is)),
		[]any{"l.load", "l.loadx", "l.store", "l.storex", "l.memcpy"},
	)) {
		return true
	} else {
		return xaBeLeafUbIsMemP(alTail(is))
	}
}

func xaBeLeafUbHasGoodRetP(ref any, an any, ns any, seenNonneg any) any {
	if (ns == nil) {
		return (xaListLen(seenNonneg) >= 2)
	} else {
		bn := alHead(ns)
		b := xaBeLeafRwBlk(ref, bn)
		ta := func() any { if alEqual(xaBeLeafRwTop(b), "ret") { return xaAirTermArgs(xaBeLeafRbTerm(b)) }; return nil }()
		o := func() any { if pairp(ta) { return alHead(ta) }; return nil }()
		if (o == nil) {
			return xaBeLeafUbHasGoodRetP(ref, an, alTail(ns), seenNonneg)
		} else if (pairp(o) && alEq(alHead(o), alSym("var"))) {
			if (xaBeLeafIvHi(xaBeLeafRwAv(an, bn, o)) >= 0) {
				return true
			} else {
				return xaBeLeafUbHasGoodRetP(ref, an, alTail(ns), seenNonneg)
			}
		} else if (pairp(o) && alEq(alHead(o), alSym("imm-i")) && numberp(nth(1, o)) && (nth(1, o) >= 0)) {
			return xaBeLeafUbHasGoodRetP(
				ref,
				an,
				alTail(ns),
				func() any { if alTruthy(member(nth(1, o), seenNonneg)) { return seenNonneg }; return alCons(nth(1, o), seenNonneg) }(),
			)
		} else {
			return xaBeLeafUbHasGoodRetP(ref, an, alTail(ns), seenNonneg)
		}
	}
}

// Run the unboxer search on fn-pre with optional packed module data `mdata`: `(lfn-unpriv script ref)` or nil.
func xaBeLeafUbSearchData(fnPre any, cps any, cret any, mdata any) any {
	return xaBeLeafUbSearchDataOpt(fnPre, cps, cret, mdata, true)
}

// The unboxer search with the untagging passes enabled only when untag-p: t tries both untagging variants, 'base
// only the base variant (R11p, R12, R13, no loop-raw R14 / R12g), nil none.
func xaBeLeafUbSearchDataOpt(fnPre any, cps any, cret any, mdata any, untagP any) any {
	bs := xaAirFnBlocks(fnPre)
	nb0 := xaAirVNblks(bs)
	ni0 := xaBeLeafUbNinsts(bs, 0, nb0, 0)
	budget := alWrap((1024 + alWrap((12 * alWrap((nb0 + ni0))))))
	ref0 := alPut(alPut(xaBeLeafRwOfFnEx(fnPre, cps, cret, xaBeLeafMdBigs(mdata)), "no-untag", (!alTruthy(untagP))), "no-loopraw", alEq(untagP, alSym("base")))
	s0 := xaBeLeafUbPhase0([]any{ref0, nil, nil, budget})
	cap_2 := xaBeLeafIvMin(64, alWrap((xaListLen(alGet(nth(0, s0), "order")) + 8)))
	rr0 := xaBeLeafUbRounds(s0, 1, cap_2, xaBeLeafUbIrredCount(nth(0, s0)))
	nc := func() any {
		if ((nth(3, alHead(rr0)) > 0) &&
			(!(alTruthy(xaBeLeafUbInstsOkP(nth(0, alHead(rr0)), alGet(nth(0, alHead(rr0)), "order")))))) {
			return xaBeLeafUbR8ncPhase(alHead(rr0), alTail(rr0), cap_2, 8, nil)
		} else {
			return []any{alHead(rr0), alTail(rr0), nil}
		}
	}()
	sNc := nth(0, nc)
	rNc := nth(1, nc)
	usedNc := nth(2, nc)
	sm := func() any { if ((nth(3, sNc) > 0) && (xaListLen(alGet(nth(0, sNc), "order")) > xaBeLeafUbMaxBlks())) { return xaBeLeafUbMerge(sNc, alWrap((rNc + 1)), 16) }; return sNc }()
	s1 := func() any { if ((nth(3, sm) <= 0) || (xaListLen(alGet(nth(0, sm), "order")) > xaBeLeafUbMaxBlks())) { return sm }; return xaBeLeafUbFinish(sm, alWrap((rNc + 2)), usedNc) }()
	out := xaBeLeafUbSearchOut(s1, usedNc)
	if (alTruthy(out) && alTruthy(xaBeLeafUbRuleInP(nth(1, out), alSym("r14"))) && (xaListLen(s1) > 4)) {
		return []any{nth(0, out), nth(1, out), nth(2, out), xaBeLeafUbSearchOut(nth(4, s1), usedNc)}
	} else {
		return out
	}
}

// Final checks of a finished search state: `(u script ref)` or nil.
func xaBeLeafUbSearchOut(s1 any, usedNc any) any {
	ref := nth(0, s1)
	if ((nth(3, s1) > 0) &&
		(xaListLen(alGet(ref, "order")) <= xaBeLeafUbMaxBlks()) &&
		((!alTruthy(usedNc)) || alTruthy(xaBeLeafUbR8ncProfitableP(ref))) &&
		alTruthy(xaBeLeafUbFinalOkP(ref))) {
		u := xaBeLeafUbMkUnpriv(ref)
		if alTruthy(xaBeLeafUbSizeOkP(u)) {
			return []any{u, reverse(nth(1, s1)), ref}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Unified AIR-L leaf pipeline (Section 3.1 Steps 2-4) with optional packed module data `mdata`:
// returns `(lfn lfn-unpriv script tags wits)` with `lfn = lfn-unpriv + ("no-tc" "noguard")` and the tags and per-division
// witnesses re-derived by the validator's replay, or nil to decline cleanly.
func xaBeLeafUnifyData(fn any, cps any, cret any, mdata any) any {
	return xaBeLeafUnifyDataOpt(fn, cps, cret, mdata, true)
}

// The unified pipeline with the untagging passes enabled only when untag-p (t, 'base or nil, as in
// `xa-be-leaf-ub-search-data-opt`). A search whose clone the unprivileged verifier or the replay rejects is redone
// with the base variant when it carried a loop-raw R14 step, and otherwise without untagging (the drivers likewise
// retry when an untagged clone declines in the backend), so untagging never costs an export its leaf.
func xaBeLeafUnifyDataOpt(fn any, cps any, cret any, mdata any, untagP any) any {
	if ((!(alTruthy(xaBeLeafUbSigP(cps, cret)))) ||
		(!(xaListLen(xaAirFnParams(fn)) == xaListLen(cps))) ||
		(!alTruthy(xaBeLeafUbPreSizeOkP(fn))) ||
		(!(alTruthy(xaBeLeafUbVerifyAirDmP(fn, xaBeLeafMdVdm(mdata), nil))))) {
		return nil
	} else {
		sr := xaBeLeafUbSearchDataOpt(fn, cps, cret, mdata, untagP)
		pre := func() any { if (alTruthy(sr) && pairp(nth(3, sr))) { return xaBeLeafUbSharedPre(fn, cps, cret, mdata, nth(1, sr), nth(1, nth(3, sr))) }; return nil }()
		r := func() any { if alTruthy(sr) { return xaBeLeafUnifyCheck(fn, sr, cps, cret, mdata, pre) }; return nil }()
		if pairp(r) {
			if alTruthy(nth(3, sr)) {
				return xaAppendFast(r, []any{xaBeLeafUnifyCheck(fn, nth(3, sr), cps, cret, mdata, pre)})
			} else {
				return r
			}
		} else if alEq(r, alSym("bad")) {
			return nil
		} else if (alTruthy(sr) && alEq(untagP, true) && alTruthy(xaBeLeafUbRuleInP(nth(1, sr), alSym("r14")))) {
			return xaBeLeafUnifyDataOpt(fn, cps, cret, mdata, alSym("base"))
		} else if (alTruthy(sr) && alTruthy(untagP) && alTruthy(xaBeLeafUbUntagScriptP(nth(1, sr)))) {
			return xaBeLeafUnifyDataOpt(fn, cps, cret, mdata, nil)
		} else {
			return nil
		}
	}
}

// Shared prefix replay `(k . ref-k)` of scripts a and b: k their common prefix length and ref-k the replay of those
// steps from fn ('fail when the prefix fails), so the loop-raw and base results each replay only their own suffix.
func xaBeLeafUbSharedPre(fn any, cps any, cret any, mdata any, a any, b any) any {
	k := xaBeLeafUbCommonLen(a, b, 0)
	return alCons(k, xaBeLeafUbReplayN(xaBeLeafRwOfFnEx(fn, cps, cret, xaBeLeafMdBigs(mdata)), a, k))
}

// Length of the common prefix of step lists a and b.
func xaBeLeafUbCommonLen(a any, b any, k any) any {
	if (pairp(a) && pairp(b) && alEqual(alHead(a), alHead(b))) {
		return xaBeLeafUbCommonLen(alTail(a), alTail(b), alWrap((k + 1)))
	} else {
		return k
	}
}

// Replay the first n steps of steps on ref: the resulting ref, or 'fail.
func xaBeLeafUbReplayN(ref any, steps any, n any) any {
	if ((n <= 0) || (steps == nil)) {
		return ref
	} else {
		r := xaBeLeafUbStep(ref, alHead(steps))
		if alEq(r, alSym("fail")) {
			return alSym("fail")
		} else {
			return xaBeLeafUbReplayN(r, alTail(steps), alWrap((n - 1)))
		}
	}
}

// steps without its first n elements.
func xaBeLeafUbDrop(steps any, n any) any {
	if ((n <= 0) || (steps == nil)) {
		return steps
	} else {
		return xaBeLeafUbDrop(alTail(steps), alWrap((n - 1)))
	}
}

// Verify and replay one search result sr `(u script ref ...)`: `(lfn u script tags wits)`, nil when the unprivileged
// verifier or the replay rejects it, or 'bad when only the final attribute check fails. pre is the shared prefix
// replay of `xa-be-leaf-ub-verify-fn-ref-from` (or nil).
func xaBeLeafUnifyCheck(fn any, sr any, cps any, cret any, mdata any, pre any) any {
	vref := func() any { if (alTruthy(sr) && alTruthy(xaBeLeafUbVerifyAirP(nth(0, sr), true))) { return xaBeLeafUbVerifyFnRefFrom(fn, nth(0, sr), cps, cret, nth(1, sr), mdata, pre) }; return nil }()
	if (vref == nil) {
		return nil
	} else {
		u := nth(0, sr)
		lfn := xaAirMkFn(
			xaAirFnName(u),
			xaAirFnParams(u),
			xaAirFnRets(u),
			xaAirFnEffects(u),
			xaAirFnCaps(u),
			xaAirFnBlocks(u),
			xaAirFnValtbl(u),
			xaAirFnValord(u),
			xaAirFnBlkidx(u),
			xaAppendFast(xaAirFnAttrs(u), []any{"no-tc", "noguard"}),
		)
		if alTruthy(xaBeLeafUbAttrsDeltaP(lfn, u)) {
			return []any{lfn, u, nth(1, sr), alGet(vref, "tags"), xaBeLeafUbWits(u, alGet(vref, "nz"))}
		} else {
			return alSym("bad")
		}
	}
}

func xaBeLeafUnify(fn any, cps any, cret any) any {
	return xaBeLeafUnifyData(fn, cps, cret, nil)
}

// `lfn` differs from `lfn-unpriv` in exactly the two function attributes `"no-tc"` and `"noguard"` and nothing else.
func xaBeLeafUbAttrsDeltaP(lfn any, u any) any {
	return (alEqual(xaAirFnAttrs(lfn), xaAppendFast(xaAirFnAttrs(u), []any{"no-tc", "noguard"})) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(u), "no-tc")))) &&
		(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(u), "noguard")))) &&
		alEqual(xaAirFnParams(lfn), xaAirFnParams(u)) &&
		alEqual(xaAirFnRets(lfn), xaAirFnRets(u)) &&
		alEq(xaAirFnBlocks(lfn), xaAirFnBlocks(u)) &&
		alEqual(xaAirFnEffects(lfn), xaAirFnEffects(u)) &&
		alEqual(xaAirFnCaps(lfn), xaAirFnCaps(u)))
}

// True when AIR function f contains a `(trap "leaf_bail")` terminator.
func xaBeLeafFnHasBailP(f any) any {
	return xaBeLeafFnBailBlks(xaAirFnBlocks(f), 0)
}

func xaBeLeafFnBailBlks(bs any, i any) any {
	if (i >= xaAirVNblks(bs)) {
		return nil
	} else if alTruthy(xaBeLeafRwBailTermP(xaAirBlkTerm(xaAirVBlkAt(bs, i)))) {
		return true
	} else {
		return xaBeLeafFnBailBlks(bs, alWrap((i + 1)))
	}
}

// Representation tags of the C parameters in order, from the unified result's tag map.
func xaBeLeafUbTagList(fps any, m any) any {
	return xaBeLeafUbTagListAcc(fps, m, nil)
}

func xaBeLeafUbTagListAcc(fps any, m any, acc any) any {
	if (fps == nil) {
		return reverse(acc)
	} else {
		return xaBeLeafUbTagListAcc(alTail(fps), m, alCons(alGet(m, xaAirVParamName(alHead(fps))), acc))
	}
}

// Backend entry: the unified clone `(lfn . tags)` (tags in C parameter order) of export fn, or nil. These f64 entries
// compile one clone with no machine-level variant choice, so they use the base untagging variant.
func xaBeLeafUnboxAirTags(fn any, params any, retTy any) any {
	r := xaBeLeafUnifyDataOpt(fn, params, retTy, nil, alSym("base"))
	if (r == nil) {
		return nil
	} else {
		return alCons(nth(0, r), xaBeLeafUbTagList(xaAirFnParams(fn), nth(3, r)))
	}
}

// Unified AIR-L leaf pipeline with optional Wave 4A-2 helper splicing (Section 3.1 Step 2) and module static data:
// when fn contains direct module-local calls/tailcalls, splices the acyclic helper DAG from fn-map into `fn-pre`
// first, then runs Step 3-4.
func xaBeLeafUnifyModData(fn any, fnMap any, cps any, cret any, mdata any) any {
	return xaBeLeafUnifyModDataOpt(fn, fnMap, cps, cret, mdata, true)
}

// The same with the untagging passes enabled only when untag-p.
func xaBeLeafUnifyModDataOpt(fn any, fnMap any, cps any, cret any, mdata any, untagP any) any {
	fnPre := xaBeLeafSpliceHelpers(fn, fnMap)
	if (fnPre == nil) {
		return nil
	} else {
		return xaBeLeafUnifyDataOpt(fnPre, cps, cret, mdata, untagP)
	}
}

// Backend entry of the unified clone drivers with optional helper splicing and module static data: `(lfn tags wits)` or nil.
func xaBeLeafUnboxAirWitsModData(fn any, fnMap any, params any, retTy any, mdata any) any {
	return xaBeLeafUnboxAirWitsModDataOpt(fn, fnMap, params, retTy, mdata, true)
}

// The same with the untagging passes enabled only when untag-p: `(lfn tags wits retry)`, retry non-nil when the
// replayed script applied an untagging step (R11p, R12, R13), so a backend decline of this clone is retried without
// them (a clone that qualifies is never compiled twice); retry is 'r9g when the script also has a guarded W2 injection
// (R9g), the one way untagging can add a bailout and so turn a Tier-1 clone into a Tier-2 one, and 'loopraw when it
// has a loop-raw R14 step, so the driver also compiles the base variant and keeps the better machine code.
func xaBeLeafUnboxAirWitsModDataOpt(fn any, fnMap any, params any, retTy any, mdata any, untagP any) any {
	r := xaBeLeafUnifyModDataOpt(fn, fnMap, params, retTy, mdata, untagP)
	return xaBeLeafUnboxWitsOf(fn, r)
}

// Driver view `(lfn tags wits retry [base])` of a unified result r (nil passes through); base is the driver view of the
// base-variant result r carries as its sixth element, when present.
func xaBeLeafUnboxWitsOf(fn any, r any) any {
	if (r == nil) {
		return nil
	} else {
		return xaAppendFast(
			xaBeLeafUnboxWits1(fn, r),
			func() any { if pairp(nth(5, r)) { return []any{xaBeLeafUnboxWits1(fn, nth(5, r))} }; return nil }(),
		)
	}
}

// Driver view `(lfn tags wits retry)` of one unified result r.
func xaBeLeafUnboxWits1(fn any, r any) any {
	return []any{
		nth(0, r),
		xaBeLeafUbTagList(xaAirFnParams(fn), nth(3, r)),
		nth(4, r),
		func() any {
			if (!(alTruthy(xaBeLeafUbUntagScriptP(nth(2, r))))) {
				return nil
			} else if alTruthy(xaBeLeafUbRuleInP(nth(2, r), alSym("r14"))) {
				return alSym("loopraw")
			} else if alTruthy(xaBeLeafUbRuleInP(nth(2, r), alSym("r9g"))) {
				return alSym("r9g")
			} else {
				return true
			}
		}(),
	}
}

// Retry marker of a driver attempt on driver view u: `('loopraw . base-view)` for a loop-raw clone (base-view the
// precomputed base-variant view, or nil to recompute it), else u's retry (nil, t or 'r9g).
func xaBeLeafURetry(u any) any {
	if (!pairp(u)) {
		return nil
	} else if alEq(nth(3, u), alSym("loopraw")) {
		return alCons(alSym("loopraw"), nth(4, u))
	} else {
		return nth(3, u)
	}
}

// True when retry marker m names a loop-raw clone.
func xaBeLeafLooprawRetryP(m any) any {
	return (pairp(m) && alEq(alHead(m), alSym("loopraw")))
}

// Machine-level choice between a loop-raw clone a and the base-variant clone b (each `#(leaf-clone fast desc tier
// ...)`, or a non-vector for a decline): a only when it is a clone of no higher tier whose fast body has a strictly
// lower loop-weighted machine cost (`xa-be-leaf-mc-cost`), so the loop-raw variant never makes an export worse.
// Target td with the test-only `"leaf-force-loopraw"` tag keeps any loop-raw clone a (live tests of rejected clones).
func xaBeLeafPickLooprawTd(a any, b any, td any) any {
	if (vecp(a) && pairp(td) && alTruthy(xaTgtImplHasP(nth(7, td), "leaf-force-loopraw"))) {
		return a
	} else {
		return xaBeLeafPickLoopraw(a, b)
	}
}

func xaBeLeafPickLoopraw(a any, b any) any {
	if (!vecp(a)) {
		return b
	} else if (!vecp(b)) {
		return a
	} else if ((alVecRef(a, 3) <= alVecRef(b, 3)) &&
		(xaBeLeafMcCost(alVecRef(a, 1)) < xaBeLeafMcCost(alVecRef(b, 1)))) {
		return a
	} else {
		return b
	}
}

// Loop-weighted machine cost of a fast body (x86-64 or AArch64 instruction list): every instruction counts 1 and 16
// inside a loop, a span from a label to a later branch back to it (labels are `(0 name)` or `(lbl name)` items).
func xaBeLeafMcCost(is any) any {
	v := xaAirListToVec(is)
	return xaBeLeafMcCostAt(v, 0, alLen(v), xaBeLeafMcLoops(v, 0, alLen(v), map[any]any{}, nil), 0)
}

// True when instruction x is a label item.
func xaBeLeafMcLblP(x any) any {
	return (pairp(x) &&
		(alEqual(alHead(x), 0) || alEq(alHead(x), alSym("lbl"))) &&
		pairp(alTail(x)) &&
		stringp(nth(1, x)))
}

// Loop spans `(start . end)` of v: a non-label item at i whose last operand names a label already seen at j < i.
func xaBeLeafMcLoops(v any, i any, n any, seen any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		x := alVecRef(v, i)
		lp := xaBeLeafMcLblP(x)
		tl := func() any { if (pairp(x) && (!alTruthy(lp))) { return xaBeLeafMcLast(x) }; return nil }()
		j := func() any { if stringp(tl) { return alGet(seen, tl) }; return nil }()
		return xaBeLeafMcLoops(
			v,
			alWrap((i + 1)),
			n,
			func() any { if alTruthy(lp) { return alPut(seen, nth(1, x), i) }; return seen }(),
			func() any { if (j == nil) { return acc }; return alCons(alCons(j, i), acc) }(),
		)
	}
}

// Last element of list x.
func xaBeLeafMcLast(x any) any {
	if (alTail(x) == nil) {
		return alHead(x)
	} else {
		return xaBeLeafMcLast(alTail(x))
	}
}

// Sum of item costs of v from i: labels 0, items inside a loop span 16, others 1.
func xaBeLeafMcCostAt(v any, i any, n any, spans any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaBeLeafMcCostAt(
			v,
			alWrap((i + 1)),
			n,
			spans,
			alWrap((acc + func() any {
				if alTruthy(xaBeLeafMcLblP(alVecRef(v, i))) {
					return 0
				} else if alTruthy(xaBeLeafMcInSpanP(i, spans)) {
					return 16
				} else {
					return 1
				}
			}())),
		)
	}
}

// True when position i lies in one of spans.
func xaBeLeafMcInSpanP(i any, spans any) any {
	if (spans == nil) {
		return nil
	} else if ((i >= alHead(alHead(spans))) && (i <= alTail(alHead(spans)))) {
		return true
	} else {
		return xaBeLeafMcInSpanP(i, alTail(spans))
	}
}

// True when script sc holds a step of rule.
func xaBeLeafUbRuleInP(sc any, rule any) any {
	if (sc == nil) {
		return nil
	} else if alEq(nth(1, alHead(sc)), rule) {
		return true
	} else {
		return xaBeLeafUbRuleInP(alTail(sc), rule)
	}
}

// True when script sc holds an R11p, R12 or R13 step.
func xaBeLeafUbUntagScriptP(sc any) any {
	if (sc == nil) {
		return nil
	} else if alTruthy(member(
		nth(1, alHead(sc)),
		[]any{alSym("r11p"), alSym("r12"), alSym("r12g"), alSym("r13"), alSym("r14")},
	)) {
		return true
	} else {
		return xaBeLeafUbUntagScriptP(alTail(sc))
	}
}

// True when tags only use the representations the shared legacy (freestanding) leaf entries pack identically.
func xaBeLeafLegacyTagsP(tags any) any {
	if (tags == nil) {
		return true
	} else if alTruthy(member(
		alHead(tags),
		[]any{"tagged-61-signed", "tagged-60-unsigned", "raw-i32", "raw-u32", "raw-f64"},
	)) {
		return xaBeLeafLegacyTagsP(alTail(tags))
	} else {
		return nil
	}
}

// Entry-packing view of C parameters under representation tags: `raw-u64-mod` -> "leaf-raw64" (no check, raw
// register), `raw-bool` -> "leaf-rawbool" (`zext(low8 != 0)`), `tagged-56-ptr` -> "leaf-ptr56" (`x >> 56 == 0`, `shl 3`),
// `raw-ptr56` -> "leaf-rawptr56" (`x >> 56 == 0`, raw register); every other parameter keeps its C type.
func xaBeLeafEntryParams(params any, tags any) any {
	return xaBeLeafEntryParamsAcc(params, tags, nil)
}

func xaBeLeafEntryParamsAcc(params any, tags any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		tg := func() any { if pairp(tags) { return alHead(tags) }; return nil }()
		nm := func() any { if pairp(alHead(params)) { return alHead(alHead(params)) }; return "p" }()
		return xaBeLeafEntryParamsAcc(
			alTail(params),
			func() any { if pairp(tags) { return alTail(tags) }; return nil }(),
			alCons(func() any {
				if alEqual(tg, "raw-u64-mod") {
					return alCons(nm, "leaf-raw64")
				} else if alEqual(tg, "raw-bool") {
					return alCons(nm, "leaf-rawbool")
				} else if alEqual(tg, "tagged-56-ptr") {
					return alCons(nm, "leaf-ptr56")
				} else if alEqual(tg, "raw-ptr56") {
					return alCons(nm, "leaf-rawptr56")
				} else {
					return alHead(params)
				}
			}(), acc),
		)
	}
}

// True when entry-packed parameter type fty holds a tagged fixnum after packing.
func xaBeLeafTaggedFtyP(fty any) any {
	return alOr(xaBeX64LeafIntFtyP(fty), func() any { return alEqual(fty, "leaf-ptr56") })
}

// MIR return-conversion selector of a unified clone: none (`"raw"`) for the uniform `i64`, `"f64"` for `f64`.
func xaBeLeafCloneRetTy(lfn any) any {
	if alEqual(xaAirFnRets(lfn), []any{"f64"}) {
		return "f64"
	} else {
		return "raw"
	}
}

