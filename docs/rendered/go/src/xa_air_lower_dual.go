// [Alien pure view (go) | 253 fns, 0 structs | 0 effectful]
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

// Single-pass `let` binding splitter for `xa-air-l-cw-ev-form`: returns `(names . rhss)` or `'bad` on malformed binding.
func xaAirLCwLetSplit(bs any, nacc any, racc any) any {
	if (bs == nil) {
		return alCons(reverse(nacc), reverse(racc))
	} else if (!pairp(bs)) {
		return alSym("bad")
	} else {
		p := xaAirLLetBindName(alHead(bs))
		if (p == nil) {
			return alSym("bad")
		} else {
			return xaAirLCwLetSplit(alTail(bs), alCons(alHead(p), nacc), alCons(nth(1, p), racc))
		}
	}
}

// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`) against symbol-keyed local scope `vm`.
func xaAirLCwCondDefaultP(tst any, vm any, fnSigs any) any {
	if alEq(tst, true) {
		return ((!(alHas(vm, true))) && (!(alTruthy(xaSbHasP("t", fnSigs)))))
	} else if alEq(tst, alSym("else")) {
		return ((!(alHas(vm, alSym("else")))) && (!(alTruthy(xaSbHasP("else", fnSigs)))))
	} else if alEq(tst, alSym("otherwise")) {
		return ((!(alHas(vm, alSym("otherwise")))) && (!(alTruthy(xaSbHasP("otherwise", fnSigs)))))
	} else {
		return nil
	}
}

// Filter caller list `ks` to names present in `dm` so non-`dm` callers recorded by `xa-air-l-cwh-walk-ext` never enter `xa-air-l-cw-fix-loop`.
// local
func xaAirLCwhOnlyDm(ks any, dm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirLCwhOnlyDm(
			alTail(ks),
			dm,
			func() any { if alTruthy(xaSbHasP(alHead(ks), dm)) { return alCons(alHead(ks), acc) }; return acc }(),
		)
	}
}

// Worklist fixpoint body of `xa-air-l-cw-fix` after optional initial queue ordering.
func xaAirLCwFixLoop(q any, qs any, dm any, ctx any, fuel any, logs any) any {
	if (q == nil) {
		return alCons(ctx, logs)
	} else if (fuel <= 0) {
		return alCons(xaAirLCwCtxSet(ctx, 4, xaAirLCwNoneKinds(mapKeys(alVecRef(ctx, 4)), alVecRef(ctx, 4))), nil)
	} else {
		nm := alHead(q)
		qs1 := alDel(qs, nm)
		de := xaSbGetVal(nm, dm)
		if (de == nil) {
			return xaAirLCwFixLoop(alTail(q), qs1, dm, ctx, fuel, logs)
		} else {
			r := xaAirLCwWalkDefSq(
				alHead(de),
				alTail(de),
				xaAirLCwCtxSet(xaAirLCwCtxSet(ctx, 6, nm), 7, []any{alSym("log")}),
			)
			ctx1 := xaAirLCwCtxSet(alTail(r), 7, nil)
			nlogs := xaSbPut(nm, alCons(alHead(r), reverse(alTail(alVecRef(alTail(r), 7)))), logs)
			old := xaSbGetVal(nm, alVecRef(ctx1, 4))
			nk := xaAirLCwJoin(old, alHead(r))
			if alEqual(nk, old) {
				return xaAirLCwFixLoop(alTail(q), qs1, dm, ctx1, alWrap((fuel - 1)), nlogs)
			} else {
				ctx2 := xaAirLCwCtxSet(ctx1, 4, xaSbPut(nm, nk, alVecRef(ctx1, 4)))
				cs := xaSbGetVal(nm, alVecRef(ctx2, 5))
				ks := func() any { if (cs == nil) { return nil }; return xaAirLCwhOnlyDm(mapKeys(cs), dm, nil) }()
				eq1 := xaAirLCwEnqueue(
					func() any {
						if (alTruthy(xaSbHasP(nm, cs)) &&
							(!alTruthy(xaAirLCwMvP(nk))) &&
							alTruthy(xaAirLCwTailSelfP(nm, nth(4, alHead(de))))) {
							return xaAirLCwDropName(ks, nm, nil)
						} else {
							return ks
						}
					}(),
					alTail(q),
					qs1,
				)
				return xaAirLCwFixLoop(alHead(eq1), alTail(eq1), dm, ctx2, alWrap((fuel - 1)), nlogs)
			}
		}
	}
}

// Collect uniquely-named non-`dm` definitions (e.g. return-guarded defs) into `(ext-dm . ext-ord)` so `xa-air-l-cwh-solve-fast`
// caches their call/escape event logs and `dm`-callee edges, avoiding repeated full AST walks across `iter-inc` rounds.
// local
// !unique: em: !map, dups: !map
func xaAirLCwhExtDefs(defs any, sqs any, dm any, em map[any]any, dups map[any]any, ord any) any {
	if (defs == nil) {
		return alCons(em, reverse(ord))
	} else {
		d := alHead(defs)
		sq := alHead(sqs)
		nm := nth(0, d)
		if ((!stringp(nm)) || alTruthy(xaSbHasP(nm, dm)) || alHas(dups, nm)) {
			return xaAirLCwhExtDefs(alTail(defs), alTail(sqs), dm, em, dups, ord)
		} else if alHas(em, nm) {
			return xaAirLCwhExtDefs(alTail(defs), alTail(sqs), dm, alDel(em, nm), alPut(dups, nm, true), ord)
		} else {
			return xaAirLCwhExtDefs(
				alTail(defs),
				alTail(sqs),
				dm,
				alPut(em, nm, alCons(d, sq)),
				dups,
				alCons(nm, ord),
			)
		}
	}
}

// Walk non-`dm` definitions `names` once with logging enabled (`cur-fn` set when `rec-callers` is true so `dm` callees
// record their non-`dm` callers), returning `(ctx . ext-logs)`.
// local
func xaAirLCwhWalkExt(names any, extDm any, ctx any, extLogs any, recCallers any) any {
	if (names == nil) {
		return alCons(ctx, extLogs)
	} else {
		nm := alHead(names)
		de := xaSbGetVal(nm, extDm)
		if (de == nil) {
			return xaAirLCwhWalkExt(alTail(names), extDm, ctx, extLogs, recCallers)
		} else {
			c0 := xaAirLCwCtxSet(
				xaAirLCwCtxSet(ctx, 6, func() any { if alTruthy(recCallers) { return nm }; return nil }()),
				7,
				[]any{alSym("log")},
			)
			r := xaAirLCwWalkDefSq(alHead(de), alTail(de), c0)
			ctx1 := xaAirLCwCtxSet(xaAirLCwCtxSet(alTail(r), 7, nil), 6, nil)
			nlogs := xaSbPut(nm, alCons(alHead(r), reverse(alTail(alVecRef(alTail(r), 7)))), extLogs)
			return xaAirLCwhWalkExt(alTail(names), extDm, ctx1, nlogs, recCallers)
		}
	}
}

// Replay cached event logs from both `logs` (`dm`) and `ext-logs` (`ext-dm`) in exact definition order, falling back to
// `xa-air-l-cw-walk-def-sq` only for uncached or duplicate-named definitions.
// local
func xaAirLCwScanLogged2(defs any, sqs any, dm any, extDm any, logs any, extLogs any, ctx any, bks any) any {
	if (defs == nil) {
		return alCons(ctx, bks)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		lg := func() any { if stringp(nm) { return xaSbGetVal(nm, logs) }; return nil }()
		de := func() any { if (lg == nil) { return nil }; return xaSbGetVal(nm, dm) }()
		elg := func() any {
			if (pairp(de) && alEq(alHead(de), d)) {
				return nil
			} else if stringp(nm) {
				return xaSbGetVal(nm, extLogs)
			} else {
				return nil
			}
		}()
		ede := func() any { if (elg == nil) { return nil }; return xaSbGetVal(nm, extDm) }()
		r := func() any {
			if (pairp(de) && alEq(alHead(de), d)) {
				return alCons(alHead(lg), xaAirLCwReplay(alTail(lg), ctx))
			} else if (pairp(ede) && alEq(alHead(ede), d)) {
				return alCons(alHead(elg), xaAirLCwReplay(alTail(elg), ctx))
			} else {
				return xaAirLCwWalkDefSq(d, alHead(sqs), ctx)
			}
		}()
		return xaAirLCwScanLogged2(
			alTail(defs),
			alTail(sqs),
			dm,
			extDm,
			logs,
			extLogs,
			alTail(r),
			func() any { if stringp(nm) { return xaSbPut(nm, alHead(r), bks) }; return bks }(),
		)
	}
}

// Backward BFS over `callers0` restricted to `dm` from `hyps` keys, returning `(aff-list . aff-set)`.
// local
// !unique: seen: !map
func xaAirLCwhAffBfs(wl any, q any, callers any, dm any, seen map[any]any, acc any) any {
	if (wl == nil) {
		if (q == nil) {
			return alCons(acc, seen)
		} else {
			return xaAirLCwhAffBfs(reverse(q), nil, callers, dm, seen, acc)
		}
	} else {
		cs := xaSbGetVal(alHead(wl), callers)
		ks := func() any { if (cs == nil) { return nil }; return mapKeys(cs) }()
		return xaAirLCwhAffBfsAdd(ks, alTail(wl), q, callers, dm, seen, acc)
	}
}

// Enqueue unseen `dm` callers `ks` onto the backward BFS frontier.
// local
// !unique: seen: !map
func xaAirLCwhAffBfsAdd(ks any, wl any, q any, callers any, dm any, seen map[any]any, acc any) any {
	if (ks == nil) {
		return xaAirLCwhAffBfs(wl, q, callers, dm, seen, acc)
	} else {
		c := alHead(ks)
		if (alTruthy(xaSbHasP(c, dm)) && (!(alHas(seen, c)))) {
			return xaAirLCwhAffBfsAdd(
				alTail(ks),
				wl,
				alCons(c, q),
				callers,
				dm,
				alPut(seen, c, true),
				alCons(c, acc),
			)
		} else {
			return xaAirLCwhAffBfsAdd(alTail(ks), wl, q, callers, dm, seen, acc)
		}
	}
}

// Seed backward BFS with hypothesis targets in `dm`.
// local
// !unique: seen: !map
func xaAirLCwhAffSeed(ks any, callers any, dm any, wl any, seen map[any]any) any {
	if (ks == nil) {
		return xaAirLCwhAffBfs(wl, nil, callers, dm, seen, wl)
	} else {
		nm := alHead(ks)
		if (alTruthy(xaSbHasP(nm, dm)) && (!(alHas(seen, nm)))) {
			return xaAirLCwhAffSeed(alTail(ks), callers, dm, alCons(nm, wl), alPut(seen, nm, true))
		} else {
			return xaAirLCwhAffSeed(alTail(ks), callers, dm, wl, seen)
		}
	}
}

// Reset return kinds of affected `dm` names `xs` to `'bot`.
// local
func xaAirLCwhResetRk(xs any, rk any) any {
	if (xs == nil) {
		return rk
	} else {
		return xaAirLCwhResetRk(alTail(xs), xaSbPut(alHead(xs), alSym("bot"), rk))
	}
}

// Mark every `ext-dm` name in `ks` inside `dirty` and prepend unseen ones to `ord`.
// local
func xaAirLCwhMarkExt(ks any, extDm any, dirty any, ord any) any {
	if (ks == nil) {
		return alCons(dirty, ord)
	} else {
		nm := alHead(ks)
		if (alTruthy(xaSbHasP(nm, extDm)) && (!(alHas(dirty, nm)))) {
			return xaAirLCwhMarkExt(alTail(ks), extDm, alPut(dirty, nm, true), alCons(nm, ord))
		} else {
			return xaAirLCwhMarkExt(alTail(ks), extDm, dirty, ord)
		}
	}
}

// Mark every `ext-dm` direct caller of an `aff` function whose inferred return kind changed between `rk0` and `rk1`.
// local
func xaAirLCwhDirtyExtCallers(aff any, rk0 any, rk1 any, callers0 any, extDm any, dirty any, ord any) any {
	if (aff == nil) {
		return ord
	} else {
		nm := alHead(aff)
		if alEqual(xaSbGetVal(nm, rk1), xaSbGetVal(nm, rk0)) {
			return xaAirLCwhDirtyExtCallers(alTail(aff), rk0, rk1, callers0, extDm, dirty, ord)
		} else {
			cs := xaSbGetVal(nm, callers0)
			r := func() any { if (cs == nil) { return alCons(dirty, ord) }; return xaAirLCwhMarkExt(mapKeys(cs), extDm, dirty, ord) }()
			return xaAirLCwhDirtyExtCallers(alTail(aff), rk0, rk1, callers0, extDm, alHead(r), alTail(r))
		}
	}
}

// Base closed-world walk caching both `dm` logs and non-`dm` (`ext-dm`) logs + callers for incremental rounds.
// local
func xaAirLCwhPassRaw(defs any, sqs any, ir any, ext any, cands any, fnSigs any, elig any) any {
	dm := alHead(ir)
	names := alTail(ir)
	extDm := alHead(ext)
	extOrd := alTail(ext)
	bottoms := xaAirLCwBotKinds(names, map[any]any{})
	eh := alCons(elig, map[any]any{})
	ctx0 := []any{
		cands,
		fnSigs,
		map[any]any{},
		map[any]any{},
		bottoms,
		map[any]any{},
		nil,
		nil,
		map[any]any{},
		map[any]any{},
		eh,
		map[any]any{},
		map[any]any{},
	}
	fx_2 := xaAirLCwFix(
		names,
		bottoms,
		dm,
		ctx0,
		alWrap((alWrap((8 * xaListLen(names))) + 64)),
		map[any]any{},
	)
	ctx1 := alHead(fx_2)
	logs0 := alTail(fx_2)
	if (logs0 == nil) {
		sctx := []any{
			cands,
			fnSigs,
			xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
			map[any]any{},
			alVecRef(ctx1, 4),
			map[any]any{},
			nil,
			nil,
			alVecRef(ctx1, 8),
			alVecRef(ctx1, 9),
			eh,
			map[any]any{},
			map[any]any{},
		}
		sr := xaAirLCwScanDefs(defs, sqs, sctx, map[any]any{})
		return []any{sr, ctx1, nil, nil}
	} else {
		er := xaAirLCwhWalkExt(extOrd, extDm, ctx1, map[any]any{}, true)
		ctx2 := alHead(er)
		extLogs0 := alTail(er)
		sctx := []any{
			cands,
			fnSigs,
			xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
			map[any]any{},
			alVecRef(ctx2, 4),
			map[any]any{},
			nil,
			nil,
			alVecRef(ctx2, 8),
			alVecRef(ctx2, 9),
			eh,
			map[any]any{},
			map[any]any{},
		}
		sr := xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs0, extLogs0, sctx, map[any]any{})
		return []any{sr, ctx2, logs0, extLogs0}
	}
}

// Incremental closed-world walk under `hyps`: re-walks only affected `dm` defs and dirty `ext-dm` defs (those in `hyps`
// or directly calling a `dm` function whose return kind changed), replaying all other cached logs in exact `defs` order.
// local
func xaAirLCwhPassInc(defs any, sqs any, ir any, ext any, cands any, fnSigs any, elig any, hyps any, base any) any {
	logs0 := nth(2, base)
	if (logs0 == nil) {
		return xaCwhPass(defs, sqs, ir, cands, fnSigs, elig, hyps)
	} else {
		dm := alHead(ir)
		names := alTail(ir)
		extDm := alHead(ext)
		extLogs0 := nth(3, base)
		ctxB := nth(1, base)
		rk0 := alVecRef(ctxB, 4)
		callers0 := alVecRef(ctxB, 5)
		bcache0 := alVecRef(ctxB, 8)
		rcache0 := alVecRef(ctxB, 9)
		aff := xaAirLCwhAffSeed(mapKeys(hyps), callers0, dm, nil, map[any]any{})
		affList := alHead(aff)
		affSet := alTail(aff)
		eh := alCons(elig, hyps)
		d0 := xaAirLCwhMarkExt(mapKeys(hyps), extDm, map[any]any{}, nil)
		if (affList == nil) {
			c0 := []any{
				cands,
				fnSigs,
				map[any]any{},
				map[any]any{},
				rk0,
				map[any]any{},
				nil,
				nil,
				bcache0,
				rcache0,
				eh,
				map[any]any{},
				map[any]any{},
			}
			er := func() any { if (alTail(d0) == nil) { return alCons(c0, extLogs0) }; return xaAirLCwhWalkExt(alTail(d0), extDm, c0, extLogs0, nil) }()
			c1 := alHead(er)
			sctx := []any{
				cands,
				fnSigs,
				xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
				map[any]any{},
				rk0,
				map[any]any{},
				nil,
				nil,
				alVecRef(c1, 8),
				alVecRef(c1, 9),
				eh,
				map[any]any{},
				map[any]any{},
			}
			return xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs0, alTail(er), sctx, map[any]any{})
		} else {
			rkSeed := xaAirLCwhResetRk(affList, rk0)
			ctx0 := []any{
				cands,
				fnSigs,
				map[any]any{},
				map[any]any{},
				rkSeed,
				callers0,
				nil,
				nil,
				bcache0,
				rcache0,
				eh,
				map[any]any{},
				map[any]any{},
			}
			fx_2 := xaAirLCwFix(affList, affSet, dm, ctx0, alWrap((alWrap((8 * xaListLen(names))) + 64)), logs0)
			ctx1 := alHead(fx_2)
			logs1 := alTail(fx_2)
			if (logs1 == nil) {
				sctx := []any{
					cands,
					fnSigs,
					xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
					map[any]any{},
					alVecRef(ctx1, 4),
					map[any]any{},
					nil,
					nil,
					alVecRef(ctx1, 8),
					alVecRef(ctx1, 9),
					eh,
					map[any]any{},
					map[any]any{},
				}
				return xaAirLCwScanDefs(defs, sqs, sctx, map[any]any{})
			} else {
				rk1 := alVecRef(ctx1, 4)
				dord := xaAirLCwhDirtyExtCallers(affList, rk0, rk1, callers0, extDm, alHead(d0), alTail(d0))
				er := func() any { if (dord == nil) { return alCons(ctx1, extLogs0) }; return xaAirLCwhWalkExt(dord, extDm, ctx1, extLogs0, nil) }()
				ctx2 := alHead(er)
				sctx := []any{
					cands,
					fnSigs,
					xaAirLCwInitProofs(mapKeys(cands), cands, map[any]any{}),
					map[any]any{},
					rk1,
					map[any]any{},
					nil,
					nil,
					alVecRef(ctx2, 8),
					alVecRef(ctx2, 9),
					eh,
					map[any]any{},
					map[any]any{},
				}
				return xaAirLCwScanLogged2(defs, sqs, dm, extDm, logs1, alTail(er), sctx, map[any]any{})
			}
		}
	}
}

// Incremental hypothesis solver loop using cached `ext-dm` logs.
// local
func xaAirLCwhIterFast(defs any, sqs any, ir any, ext any, cands any, fnSigs any, elig any, hyps any, sr0 any, b0 any, round any) any {
	sr := xaAirLCwhPassInc(defs, sqs, ir, ext, cands, fnSigs, elig, hyps, b0)
	pr := xaCwhPrune(mapKeys(hyps), hyps, alVecRef(alHead(sr), 11), alVecRef(alHead(sr), 3), nil)
	if (!alTruthy(alTail(pr))) {
		return sr
	} else if ((round >= 4) || (alLen(alHead(pr)) == 0)) {
		return sr0
	} else {
		return xaAirLCwhIterFast(
			defs,
			sqs,
			ir,
			ext,
			cands,
			fnSigs,
			elig,
			alHead(pr),
			sr0,
			b0,
			alWrap((round + 1)),
		)
	}
}

// Fast drop-in replacement for `xa-cwh-solve` caching both `dm` and return-guarded `ext-dm` event logs.
func xaAirLCwhSolveFast(defs any, sqs any, cands any, fnSigs any, elig any) any {
	ir := xaAirLCwInferDefs(defs, sqs, map[any]any{}, nil)
	ext := xaAirLCwhExtDefs(defs, sqs, alHead(ir), map[any]any{}, map[any]any{}, nil)
	b0 := xaAirLCwhPassRaw(defs, sqs, ir, ext, cands, fnSigs, elig)
	sr0 := nth(0, b0)
	seeds := xaCwhSeeds(defs, sqs, elig, alHead(sr0), map[any]any{})
	if (alLen(seeds) == 0) {
		return sr0
	} else {
		return xaAirLCwhIterFast(defs, sqs, ir, ext, cands, fnSigs, elig, seeds, sr0, b0, 0)
	}
}

// Filter `defs` to only definitions whose name is present in `pm`.
func xaAirLRccFilterDefs(defs any, pm any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		return xaAirLRccFilterDefs(
			alTail(defs),
			pm,
			func() any { if (stringp(nm) && alTruthy(xaSbHasP(nm, pm))) { return alCons(d, acc) }; return acc }(),
		)
	}
}

// Attach `(ptys . rty)` to the signature of every function with a raw parameter or return using `fn-sigs` arities directly.
func xaAirLRccAttachDirect(names any, pm any, rset any, fnSigs any) any {
	if (names == nil) {
		return fnSigs
	} else {
		nm := alHead(names)
		sig := xaSbGetVal(nm, fnSigs)
		if ((!pairp(sig)) || (xaListLen(sig) < 5)) {
			return xaAirLRccAttachDirect(alTail(names), pm, rset, fnSigs)
		} else {
			ptys0 := xaSbGetVal(nm, pm)
			ptys := func() any { if (ptys0 == nil) { return xaAirLNVals(nth(0, sig), nil) }; return ptys0 }()
			rty := func() any { if alTruthy(xaSbHasP(nm, rset)) { return "f64" }; return "val" }()
			return xaAirLRccAttachDirect(
				alTail(names),
				pm,
				rset,
				xaSbPut(
					nm,
					[]any{nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), alCons(ptys, rty)},
					fnSigs,
				),
			)
		}
	}
}

// True when dual entries may be built: not for an `.xao` unit (other units call its names directly), `--lib`,
// the sandbox (its step budget counts calls), `--profile` (counters are kept per name) or `--check-contracts`.
func xaAirLDualOnP(cmod any) any {
	op := xaCmodXcmobjpfx(cmod)
	lp := xaCmodLibPrefix(cmod)
	return (((op == nil) || alEqual(alLen(op), 0)) &&
		((lp == nil) || alEqual(alLen(lp), 0)) &&
		(xaCmodXcmprof(cmod) == nil) &&
		(!alTruthy(xaCmodSandboxP(cmod))) &&
		(!alTruthy(xaCmodContractsP(cmod))))
}

// True when W13-B closed-world `raw-mv` / `raw-f64-v2` promotion is enabled for `cmod`: off for `.xao`, `--lib`,
// JIT host builds, `--trace`, `--no-typecheck`, `--profile*`, `--check-contracts` and sandboxed builds.
func xaAirW13bModeOnP(cmod any) any {
	return alAnd(
		xaAirLDualOnP(cmod),
		func() any {
			return ((xaCmodTraceFn(cmod) == nil) &&
				(!alTruthy(xaCmodNoTypecheckP(cmod))) &&
				(!alTruthy(xaAirM4bPreJitP(cmod))))
		},
	)
}

// Name of the raw worker of dual-entry function `nm`.
func xaAirLDualWname(nm any) any {
	return alCat("__air_lam_", alCat(nm, "_f64"))
}

// Worker the signature `sig` of a dual-entry function sends direct calls to (slots 6..7 `'dual W`), else nil.
func xaAirLDualTarget(sig any) any {
	if alEq(xaAirLNthOrNil(sig, 6), alSym("dual")) {
		return xaAirLNthOrNil(sig, 7)
	} else {
		return nil
	}
}

// Lambda-lifting root of definition `fname`: a dual-entry worker lifts its lambdas as its wrapper's own, so they get
// the wrapper's labels and backtrace name.
func xaAirLDualRoot(fname any, fnSigs any) any {
	o := func() any { if stringp(fname) { return xaAirLamOwner(fname) }; return nil }()
	if (stringp(o) && alEqual(xaAirLDualTarget(xaSbGetVal(o, fnSigs)), fname)) {
		return o
	} else {
		return fname
	}
}

// True when definition `d` is a dual-entry candidate: visible outside its module, neither the entry, a main
// definition nor a runtime hook, with an `f64` parameter guard or a single `f64` return guard, string parameter names,
// a worker name free both as a definition and as a parameter (the wrapper's call of the worker would reach the
// parameter), no local binding of an f64 builtin name (xa-air-l-dual-shadow-p), and not an -O2 inlinable struct field
// accessor (7c inlines those instead).
func xaAirLDualCandP(d any, locals any, exports any, fnSigs any, cmod any, tfn any) any {
	nm := nth(0, d)
	rg := nth(7, d)
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd(
				(nth(5, d) == nil),
				func() any {
					return alAnd(
						(!(alEqual(nm, tfn))),
						func() any {
							return alAnd(
								alOr((!(alTruthy(xaSbGetVal(nm, locals)))), func() any { return xaSbHasP(nm, exports) }),
								func() any {
									return alAnd(
										(!alTruthy(xaAirLCwHookNameP(nm))),
										func() any {
											return alAnd(
												alOr(
													xaAirLDualF64P(nth(6, d)),
													func() any {
														return (alEqual(nth(2, d), 1) && pairp(rg) && (alTail(rg) == nil) && alEqual(alHead(rg), "f64"))
													},
												),
												func() any {
													return alAnd(
														xaAirLDualNamesP(nth(9, d), xaListLen(nth(1, d))),
														func() any {
															return ((!(alTruthy(xaSbHasP(xaAirLDualWname(nm), fnSigs)))) &&
																(!(alTruthy(xaSbHasP(
																	xaAirLDualWname(nm),
																	xaAirLDualBindNames(nth(9, d), xaAirLDualBindNames(nth(1, d), map[any]any{})),
																)))) &&
																(!alTruthy(xaAirLDualShadowP(d))) &&
																(!(alTruthy(xaCmodO2P(cmod)) &&
																	(!(xaCmodTyptbl(cmod) == nil)) &&
																	(!(xaAirLSaccEntry(d, fnSigs, cmod) == nil)))))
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

// True when `d` binds the name of an f64 builtin the unboxed convention reads as an unboxed use
// (xa-air-l-rcc-f64-op-class) as a parameter, a `let`/`let*`/`bind`/`mv-let`/`lambda` binder or a `match` pattern
// variable: a call of that local would get a raw parameter re-boxed, a new object in place of the caller's.
func xaAirLDualShadowP(d any) any {
	return alOr(
		xaAirLDualBindersOpP(nth(9, d)),
		func() any {
			return alOr(
				xaAirLDualBindersOpP(nth(1, d)),
				func() any {
					return xaAirLDualShadowScan(func() any { if pairp(nth(4, d)) { return nth(4, d) }; return nil }())
				},
			)
		},
	)
}

// True when a symbol or string anywhere in the worklist `stk` (a `match` pattern, deep) names an f64 builtin.
func xaAirLDualOpNamesP(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaAirLDualOpNamesP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if alTruthy(xaAirLDualOpNameP(alHead(stk))) {
		return true
	} else {
		return xaAirLDualOpNamesP(alTail(stk))
	}
}

// True when binder `b` (a string or symbol) names an f64 builtin the unboxed convention reads as an unboxed use.
func xaAirLDualOpNameP(b any) any {
	h := func() any {
		if stringp(b) {
			return xaBiName(b)
		} else if (symbolp(b) && (!(b == nil))) {
			return xaBiName(alStr(b))
		} else {
			return nil
		}
	}()
	return (stringp(h) &&
		((xaAirLRccF64OpClass(h, nil) > 0) ||
			alEqual(h, "f64-vec-set") ||
			alEqual(h, "f32-vec-set") ||
			alEqual(h, "ffi-write-f64") ||
			alEqual(h, "ffi-write-f32")))
}

// True when a form of the worklist `stk` binds an f64 builtin name (xa-air-l-dual-shadow-p).
func xaAirLDualShadowScan(stk any) any {
	if (stk == nil) {
		return nil
	} else if (!pairp(alHead(stk))) {
		return xaAirLDualShadowScan(alTail(stk))
	} else {
		e := alHead(stk)
		h := func() any { if (symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return "" }()
		if ((alEqual(h, "let") ||
				alEqual(h, "let*") ||
				alEqual(h, "bind") ||
				alEqual(h, "mv-let") ||
				alEqual(h, "lambda")) &&
			pairp(alTail(e)) &&
			alTruthy(xaAirLDualBindersOpP(nth(1, e)))) {
			return true
		} else if (alEqual(h, "match") &&
			alTruthy(xaAirLDualPatternsOpP(func() any { if pairp(alTail(e)) { return alTail(alTail(e)) }; return nil }()))) {
			return true
		} else {
			return xaAirLDualShadowScan(xaAirLDualPushAll(e, alTail(stk)))
		}
	}
}

// True when a binder list `bs` (names, `(name init)` or `((name type) init)` forms) names an f64 builtin.
func xaAirLDualBindersOpP(bs any) any {
	if (!pairp(bs)) {
		return xaAirLDualOpNameP(bs)
	} else if alTruthy(xaAirLDualOpNameP(
		func() any {
			if (!pairp(alHead(bs))) {
				return alHead(bs)
			} else if pairp(alHead(alHead(bs))) {
				return alHead(alHead(alHead(bs)))
			} else {
				return alHead(alHead(bs))
			}
		}(),
	)) {
		return true
	} else {
		return xaAirLDualBindersOpP(alTail(bs))
	}
}

// True when the pattern of a `match` clause of `cls` holds an f64 builtin name (a pattern variable).
func xaAirLDualPatternsOpP(cls any) any {
	if (!pairp(cls)) {
		return nil
	} else if (pairp(alHead(cls)) && alTruthy(xaAirLDualOpNamesP([]any{alHead(alHead(cls))}))) {
		return true
	} else {
		return xaAirLDualPatternsOpP(alTail(cls))
	}
}

// Worklist `stk` plus the elements of the (possibly improper) list `xs`.
func xaAirLDualPushAll(xs any, stk any) any {
	if pairp(xs) {
		return xaAirLDualPushAll(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return stk
	}
}

// True when a guard list holds an `f64` scalar guard.
func xaAirLDualF64P(gs any) any {
	if (!pairp(gs)) {
		return nil
	} else if alEqual(alHead(gs), "f64") {
		return true
	} else {
		return xaAirLDualF64P(alTail(gs))
	}
}

// True when `names` is a list of exactly `n` strings.
func xaAirLDualNamesP(names any, n any) any {
	if (names == nil) {
		return (n == 0)
	} else if ((!pairp(names)) || (!stringp(alHead(names)))) {
		return nil
	} else {
		return xaAirLDualNamesP(alTail(names), alWrap((n - 1)))
	}
}

// Dual-entry candidates of `defs` (none in `cands`, the closed-world candidates), each mapped to its guard kinds as
// xa-air-l-cw-cands maps a candidate. When W13-B closed-world promotion is active and `cands` is non-empty, records
// a `"__w13b_cw__"` sentinel carrying `cands` so `xa-air-l-dual-finish` always runs (skipped by `xa-air-l-dual-merge`).
func xaAirLDualCands(defs any, locals any, exports any, fnSigs any, cmod any, tfn any, cands any, acc any) any {
	if (defs == nil) {
		if (alTruthy(xaAirW13bModeOnP(cmod)) && (alLen(cands) > 0)) {
			return xaSbPut("__w13b_cw__", cands, acc)
		} else {
			return acc
		}
	} else {
		d := alHead(defs)
		return xaAirLDualCands(
			alTail(defs),
			locals,
			exports,
			fnSigs,
			cmod,
			tfn,
			cands,
			func() any {
				if (stringp(nth(0, d)) &&
					(!(alTruthy(xaSbHasP(nth(0, d), cands)))) &&
					(!(alTruthy(xaSbHasP(nth(0, d), acc)))) &&
					alTruthy(xaAirLDualCandP(d, locals, exports, fnSigs, cmod, tfn))) {
					return xaSbPut(nth(0, d), xaAirLCwGuards(d), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Map `m` with the entries of `src` named by `ks` added (skipping the `"__w13b_cw__"` sentinel).
func xaAirLDualMerge(ks any, src any, m any) any {
	if (ks == nil) {
		return m
	} else if alEqual(alHead(ks), "__w13b_cw__") {
		return xaAirLDualMerge(alTail(ks), src, m)
	} else {
		return xaAirLDualMerge(alTail(ks), src, xaSbPut(alHead(ks), xaSbGetVal(alHead(ks), src), m))
	}
}

// Set `acc` plus each key of `ks` that set `b` holds (`in-p` true) or lacks (`in-p` nil).
func xaAirLDualFilter(ks any, b any, inP any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirLDualFilter(
			alTail(ks),
			b,
			inP,
			func() any { if alEq((!(alTruthy(xaSbHasP(alHead(ks), b)))), (!alTruthy(inP))) { return xaSbPut(alHead(ks), true, acc) }; return acc }(),
		)
	}
}

// Closed-world context `ctx` with escaped set (slot 3) `esc`, boxed-return set (slot 13) `noraw` and set (slot 14)
// `skip` of the functions only ever entered from outside (xa-air-l-rcc-tail-map).
func xaAirLDualCtx(ctx any, esc any, noraw any, skip any) any {
	return []any{
		alVecRef(ctx, 0),
		alVecRef(ctx, 1),
		alVecRef(ctx, 2),
		esc,
		alVecRef(ctx, 4),
		alVecRef(ctx, 5),
		alVecRef(ctx, 6),
		alVecRef(ctx, 7),
		alVecRef(ctx, 8),
		alVecRef(ctx, 9),
		alVecRef(ctx, 10),
		alVecRef(ctx, 11),
		alVecRef(ctx, 12),
		noraw,
		skip,
	}
}

// True when context `ctx` keeps dual-entry candidate `nm` boxed-return (used as a value, or not always fresh).
func xaAirLDualNorawP(nm any, ctx any) any {
	return alAnd((alLen(ctx) > 13), func() any { return xaSbHasP(nm, alVecRef(ctx, 13)) })
}

// The set of functions only ever entered from outside that context `ctx` carries (slot 14), else nil.
func xaAirLDualSkip(ctx any) any {
	if (alLen(ctx) > 14) {
		return alVecRef(ctx, 14)
	} else {
		return nil
	}
}

// Closed-world W13-B worker name for non-escaped `def-` function `nm` (`_rmv`, `_rmv6` on Win64, or `_cwv2`).
func xaAirW13bCwWname(nm any, sfx any) any {
	return alCat("__air_lam_", alCat(nm, sfx))
}

// Collect closed-world `def-` functions in `cands0` (not in `esc`, not in `duals`, free worker name) eligible for
// W13-B `raw-mv` (`2 <= retcnt <= 8`) or `raw-f64-v2` (`> 8` raw f64 params on non-Win64), returning `nm -> wname`.
func xaAirW13bCwWorkers(defs any, cands0 any, esc any, duals any, fs any, win64P any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		rc := nth(2, d)
		rcc := func() any { if stringp(nm) { return xaAirLRccOf(nm, fs) }; return nil }()
		nf64 := func() any { if (pairp(rcc) && pairp(alHead(rcc))) { return xaAirLDualCountF64(alHead(rcc), 0) }; return 0 }()
		rmvP := (numberp(rc) && (rc >= 2) && (rc <= 8))
		v2P := ((!alTruthy(win64P)) && (nf64 > 8))
		sfx := func() any {
			if (alTruthy(rmvP) && alTruthy(win64P)) {
				return "_rmv6"
			} else if alTruthy(rmvP) {
				return "_rmv"
			} else if alTruthy(v2P) {
				return "_cwv2"
			} else {
				return nil
			}
		}()
		wn := func() any { if (sfx == nil) { return nil }; return xaAirW13bCwWname(nm, sfx) }()
		ok := alAnd(
			(!(wn == nil)),
			func() any {
				return alAnd(
					stringp(nm),
					func() any {
						return alAnd(
							xaSbHasP(nm, cands0),
							func() any {
								return ((!(alTruthy(xaSbHasP(nm, esc)))) &&
									(!(alTruthy(xaSbHasP(nm, duals)))) &&
									(!(alTruthy(xaSbHasP(wn, fs)))) &&
									(!(alTruthy(xaSbHasP(wn, xaAirLDualBindNames(nth(9, d), xaAirLDualBindNames(nth(1, d), map[any]any{})))))))
							},
						)
					},
				)
			},
		)
		return xaAirW13bCwWorkers(
			alTail(defs),
			cands0,
			esc,
			duals,
			fs,
			win64P,
			func() any { if alTruthy(ok) { return xaSbPut(nm, wn, acc) }; return acc }(),
		)
	}
}

// Tag a worker function's `fn-sigs` entry with internal `'w13b-worker` marker and `kind` (never set on user fns).
func xaAirW13bMarkWorkerSig(sig any, kind any) any {
	return []any{
		nth(0, sig),
		nth(1, sig),
		nth(2, sig),
		nth(3, sig),
		nth(4, sig),
		nth(5, sig),
		alSym("w13b-worker"),
		kind,
	}
}

// Attach `"closed-world"` attribute to a lowered AIR-H function ONLY when its `fn-sigs` entry was marked by
// `xa-air-w13b-cw-sigs` or `xa-air-l-dual-sigs-opts` (prevents arbitrary user functions named `__air_lam_*` from promoting).
func xaAirW13bDefAttrs(fname any, fnsigs any, attrs any) any {
	sig := xaSbGetVal(fname, fnsigs)
	if (pairp(sig) && (xaListLen(sig) > 7) && alEq(nth(6, sig), alSym("w13b-worker"))) {
		return alCons("closed-world", attrs)
	} else {
		return attrs
	}
}

// Redirect `fn-sigs` entries for closed-world `def-` workers `ks` (`nm -> wn`) via `'dual wn` (no boxed wrapper).
func xaAirW13bCwSigs(ks any, cwm any, fs any) any {
	if (ks == nil) {
		return fs
	} else {
		nm := alHead(ks)
		wn := xaSbGetVal(nm, cwm)
		sig := xaSbGetVal(nm, fs)
		kind := func() any {
			if alTruthy(xaAirW13bEndsWithP(wn, "_rmv6")) {
				return alSym("rmv6")
			} else if alTruthy(xaAirW13bEndsWithP(wn, "_rmv")) {
				return alSym("rmv")
			} else {
				return alSym("cwv2")
			}
		}()
		return xaAirW13bCwSigs(
			alTail(ks),
			cwm,
			xaSbPut(
				nm,
				[]any{nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), nil, alSym("dual"), wn},
				xaSbPut(wn, xaAirW13bMarkWorkerSig(sig, kind), fs),
			),
		)
	}
}

// Build a list of `n` `nil` forms for an unreachable closed-world `def-` stub body.
func xaAirW13bNNils(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaAirW13bNNils(alWrap((n - 1)), alCons(nil, acc))
	}
}

// Tiny unreachable stub for a closed-world `def-` redirected to its worker `wn` (keeps `xfn_<fid>` defined for
// static `fnclos` entries without calling `wn`).
func xaAirW13bCwStub(d any) any {
	rc := nth(2, d)
	body := func() any { if (numberp(rc) && (rc >= 2)) { return []any{alCons(alSym("values"), xaAirW13bNNils(rc, nil))} }; return []any{nil} }()
	return xaDwsDefKeep(
		d,
		[]any{nth(0, d), nth(1, d), rc, 0, body, nil, nil, nil, nth(8, d), nth(9, d), nil, nil},
	)
}

// Emit the unreachable stub + closed-world worker `wn` for every definition in `rdefs` whose name is in `cwm`.
func xaAirW13bCwRenameDefs(rdefs any, cwm any, acc any) any {
	if (rdefs == nil) {
		return reverse(acc)
	} else {
		nd := alHead(rdefs)
		nm := nth(0, nd)
		wn := func() any { if stringp(nm) { return xaSbGetVal(nm, cwm) }; return nil }()
		return xaAirW13bCwRenameDefs(
			alTail(rdefs),
			cwm,
			func() any { if (wn == nil) { return alCons(nd, acc) }; return alCons(alCons(wn, alTail(nd)), alCons(xaAirW13bCwStub(nd), acc)) }(),
		)
	}
}

// Representations and rewritten definitions for the closed-world scan result `sr` (`(ctx . body-kinds)`) with the
// dual-entry candidates of `dset` that have a direct call live (one only ever entered from outside gains nothing and,
// when fresh, constrains no raw return, xa-air-l-rcc-tail-map), each one given a raw position split into its wrapper
// and worker. A possibly shared definition that a candidate reaches through tail calls (`tr`) keeps a boxed return, as
// the boxed candidate's tail call forces without dual entries. `sqs` are the definitions' setq sets
// (xa-cwh-apply-defs). Returns `(fn-sigs defs)`.
func xaAirLDualFinish(defs any, sqs any, sr any, dset any, fnSigs any, cmod any, tfn any) any {
	cands0 := xaSbGetVal("__w13b_cw__", dset)
	dset0 := func() any { if (cands0 == nil) { return dset }; return alDel(dset, "__w13b_cw__") }()
	ctx := alHead(sr)
	esc := alVecRef(ctx, 3)
	rel := xaAirLDualRelevant(defs, mapKeys(dset0))
	sh := xaAirLDualSharedSet(rel)
	tr := xaAirLDualTailReach(
		mapKeys(dset0),
		xaAirLDualTailCallees(rel, fnSigs, map[any]any{}),
		map[any]any{},
	)
	eu := xaAirLDualFilter(mapKeys(dset0), esc, nil, esc)
	live := xaAirLDualFilter(mapKeys(dset0), alVecRef(ctx, 12), true, map[any]any{})
	outer := xaAirLDualFilter(
		mapKeys(xaAirLDualFilter(mapKeys(dset0), alVecRef(ctx, 12), nil, map[any]any{})),
		esc,
		nil,
		map[any]any{},
	)
	fs0 := xaAirLRccApply(
		defs,
		xaAirLDualCtx(
			ctx,
			xaAirLDualFilter(mapKeys(eu), live, nil, map[any]any{}),
			xaAirLDualFilter(
				mapKeys(tr),
				sh,
				true,
				xaAirLDualFilter(
					mapKeys(live),
					sh,
					true,
					xaAirLDualFilter(mapKeys(esc), live, true, map[any]any{}),
				),
			),
			xaAirLDualFilter(mapKeys(outer), sh, nil, map[any]any{}),
		),
		xaAirLDualFpCap(cmod),
		fnSigs,
	)
	fs := xaAirLDualDemoteT2Tails(defs, fs0, xaAirLDualT1Cap(cmod))
	duals := xaAirLDualChosen(mapKeys(live), fs, map[any]any{})
	wctx := xaAirLDualCtx(
		ctx,
		xaAirLDualFilter(mapKeys(eu), duals, nil, map[any]any{}),
		map[any]any{},
		map[any]any{},
	)
	rdefs := xaCwhApplyDefs(
		xaAirLCwRewriteDefs(defs, wctx, alTail(sr), cmod, tfn, nil),
		sqs,
		alVecRef(ctx, 10),
		nil,
	)
	win64P := xaTgtWin64AbiP(xaCmodTargetDesc(cmod))
	w13bP := xaAirW13bModeOnP(cmod)
	cwm := func() any { if ((!(cands0 == nil)) && alTruthy(w13bP)) { return xaAirW13bCwWorkers(defs, cands0, esc, duals, fs, win64P, map[any]any{}) }; return map[any]any{} }()
	fs1 := func() any { if (alLen(duals) == 0) { return fs }; return xaAirLDualSigsOpts(mapKeys(duals), fs, w13bP) }()
	defs1 := func() any { if (alLen(duals) == 0) { return rdefs }; return xaAirLDualSplit(defs, rdefs, duals, cmod, nil) }()
	fs2 := func() any { if (alLen(cwm) == 0) { return fs1 }; return xaAirW13bCwSigs(mapKeys(cwm), cwm, fs1) }()
	defs2 := func() any { if (alLen(cwm) == 0) { return defs1 }; return xaAirW13bCwRenameDefs(defs1, cwm, nil) }()
	return []any{fs2, defs2}
}

// Map of each string definition name of `defs` to the set of definitions its body tail-calls (xa-air-l-rcc-tails).
func xaAirLDualTailCallees(defs any, fnSigs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		nm := nth(0, alHead(defs))
		return xaAirLDualTailCallees(
			alTail(defs),
			fnSigs,
			func() any {
				if stringp(nm) {
					return xaSbPut(
						nm,
						xaAirLRccTails(xaAirLRccPushLast(nth(4, alHead(defs)), nil), fnSigs, map[any]any{}),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Set `seen` plus the names of worklist `ks` and, transitively, the definitions they tail-call (`tm`,
// xa-air-l-dual-tail-callees).
func xaAirLDualTailReach(ks any, tm any, seen any) any {
	if (ks == nil) {
		return seen
	} else if alTruthy(xaSbHasP(alHead(ks), seen)) {
		return xaAirLDualTailReach(alTail(ks), tm, seen)
	} else {
		cs := xaSbGetVal(alHead(ks), tm)
		return xaAirLDualTailReach(
			func() any { if (cs == nil) { return alTail(ks) }; return xaAppendFast(mapKeys(cs), alTail(ks)) }(),
			tm,
			xaSbPut(alHead(ks), true, seen),
		)
	}
}

// The names among `ks` that the representation table `fs` gives a raw parameter or return, as a set.
func xaAirLDualChosen(ks any, fs any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirLDualChosen(
			alTail(ks),
			fs,
			func() any { if (xaAirLRccOf(alHead(ks), fs) == nil) { return acc }; return xaSbPut(alHead(ks), true, acc) }(),
		)
	}
}

// Signatures with each dual-entry function `nm` of `ks` boxed again, its slots 6..7 (`'dual W`) sending direct calls
// to the worker `W`, which carries `nm`'s representation (marked `'w13b-worker` only when `w13b-p` is true).
func xaAirLDualSigsOpts(ks any, fs any, w13bP any) any {
	if (ks == nil) {
		return fs
	} else {
		nm := alHead(ks)
		sig := xaSbGetVal(nm, fs)
		w := xaAirLDualWname(nm)
		return xaAirLDualSigsOpts(
			alTail(ks),
			xaSbPut(
				nm,
				[]any{nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), nil, alSym("dual"), w},
				xaSbPut(
					w,
					func() any { if alTruthy(w13bP) { return xaAirW13bMarkWorkerSig(sig, alSym("dual")) }; return sig }(),
					fs,
				),
			),
			w13bP,
		)
	}
}

// Definitions `rdefs` (rewritten from `defs`, in order) with each dual-entry function replaced by its wrapper and then
// its worker, so the worker's code directly follows the wrapper's; the worker passes the shared W13-C guard-elision hook.
func xaAirLDualSplit(defs any, rdefs any, duals any, cmod any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else {
		d := alHead(defs)
		nd := alHead(rdefs)
		return xaAirLDualSplit(
			alTail(defs),
			alTail(rdefs),
			duals,
			cmod,
			func() any { if (stringp(nth(0, d)) && alTruthy(xaSbHasP(nth(0, d), duals))) { return alCons(xaAirLWorkerDropGuards(alCons(xaAirLDualWname(nth(0, d)), alTail(nd))), alCons(xaAirLDualWrapper(d, cmod), acc)) }; return alCons(nd, acc) }(),
		)
	}
}

// Boxed wrapper of dual-entry definition `d`: its parameters and scalar guards, its struct guards (field 12) around one
// call of the worker, and no return guard (the worker's result is checked or proven; a raw one is boxed here).
func xaAirLDualWrapper(d any, cmod any) any {
	call := []any{alCons(alSym(xaAirLDualWname(nth(0, d))), xaAirLDualSyms(nth(9, d), nil))}
	sgi := func() any { if (xaListLen(d) > 12) { return nth(12, d) }; return nil }()
	body := func() any { if (sgi == nil) { return call }; return xaAirLCwRewrapBody([]any{call, nth(1, sgi), nth(2, sgi), nth(3, sgi), nth(4, sgi)}, nil, cmod) }()
	return xaDwsDefKeep(
		d,
		[]any{
			nth(0, d),
			nth(1, d),
			nth(2, d),
			nth(3, d),
			body,
			nil,
			nth(6, d),
			nil,
			nth(8, d),
			nth(9, d),
			nil,
			nil,
		},
	)
}

// Symbols of parameter names, in order.
func xaAirLDualSyms(names any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaAirLDualSyms(alTail(names), alCons(alSym(alHead(names)), acc))
	}
}

// Set of the definitions of `defs` whose result may be an existing object (class not empty): the least fixpoint of the
// classes, so a cycle of definitions with fresh leaves stays fresh. When the fuel runs out every definition counts.
func xaAirLDualSharedSet(defs any) any {
	dn := xaAirLDualDefSet(defs, map[any]any{})
	lk := xaAirLDualLeakMap(defs, dn, map[any]any{})
	cls := xaAirLDualClassFix(defs, dn, lk, map[any]any{}, alWrap((alWrap((2 * xaListLen(defs))) + 4)))
	return xaAirLDualFilter(mapKeys(cls), cls, true, map[any]any{})
}

// The definitions of `defs` whose classes those of the definitions named `ks` can depend on: those and, transitively,
// every definition whose name occurs in their bodies.
func xaAirLDualRelevant(defs any, ks any) any {
	dm := xaAirLDualBodyMap(defs, map[any]any{})
	return xaAirLDualKeepDefs(defs, xaAirLDualReach(ks, dm, map[any]any{}), nil)
}

// Map of each string definition name of `defs` to the list of its bodies (a name may be defined twice).
func xaAirLDualBodyMap(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else if stringp(nth(0, alHead(defs))) {
		return xaAirLDualBodyMap(
			alTail(defs),
			xaSbPut(
				nth(0, alHead(defs)),
				alCons(nth(4, alHead(defs)), xaSbGetVal(nth(0, alHead(defs)), acc)),
				acc,
			),
		)
	} else {
		return xaAirLDualBodyMap(alTail(defs), acc)
	}
}

// Set `seen` plus the names of worklist `ks` and, transitively, every definition name of `dm` in their bodies.
func xaAirLDualReach(ks any, dm any, seen any) any {
	if (ks == nil) {
		return seen
	} else if (alTruthy(xaSbHasP(alHead(ks), seen)) || (!(alTruthy(xaSbHasP(alHead(ks), dm))))) {
		return xaAirLDualReach(alTail(ks), dm, seen)
	} else {
		return xaAirLDualReach(
			xaAirLDualNamesIn(xaSbGetVal(alHead(ks), dm), dm, seen, alTail(ks)),
			dm,
			xaSbPut(alHead(ks), true, seen),
		)
	}
}

// Worklist `ks` plus each definition name of `dm` not yet `seen` that occurs anywhere in the forms of worklist `stk`.
func xaAirLDualNamesIn(stk any, dm any, seen any, ks any) any {
	if (stk == nil) {
		return ks
	} else if pairp(alHead(stk)) {
		return xaAirLDualNamesIn(xaAirLDualPushAll(alHead(stk), alTail(stk)), dm, seen, ks)
	} else if (symbolp(alHead(stk)) && (!(alHead(stk) == nil))) {
		n := alStr(alHead(stk))
		return xaAirLDualNamesIn(
			alTail(stk),
			dm,
			seen,
			func() any { if (alTruthy(xaSbHasP(n, dm)) && (!(alTruthy(xaSbHasP(n, seen))))) { return alCons(n, ks) }; return ks }(),
		)
	} else {
		return xaAirLDualNamesIn(alTail(stk), dm, seen, ks)
	}
}

// The definitions of `defs` named in set `keep`, in order.
func xaAirLDualKeepDefs(defs any, keep any, acc any) any {
	if (defs == nil) {
		return reverse(acc)
	} else if (stringp(nth(0, alHead(defs))) && alTruthy(xaSbHasP(nth(0, alHead(defs)), keep))) {
		return xaAirLDualKeepDefs(alTail(defs), keep, alCons(alHead(defs), acc))
	} else {
		return xaAirLDualKeepDefs(alTail(defs), keep, acc)
	}
}

// Set of the string names of `defs`.
func xaAirLDualDefSet(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else if stringp(nth(0, alHead(defs))) {
		return xaAirLDualDefSet(alTail(defs), xaSbPut(nth(0, alHead(defs)), true, acc))
	} else {
		return xaAirLDualDefSet(alTail(defs), acc)
	}
}

// Iterate xa-air-l-dual-class-round over `defs` (names `dn`, leaky parameters `lk`) until no class `cls` (name ->
// non-empty index list or `'all`) grows.
func xaAirLDualClassFix(defs any, dn any, lk any, cls any, fuel any) any {
	r := xaAirLDualClassRound(defs, dn, lk, cls, nil)
	if (alTail(r) == nil) {
		return alHead(r)
	} else if (fuel <= 0) {
		return xaAirLDualAllMap(mapKeys(dn), map[any]any{})
	} else {
		return xaAirLDualClassFix(defs, dn, lk, alHead(r), alWrap((fuel - 1)))
	}
}

// Map of every name of `ks` to `'all`.
func xaAirLDualAllMap(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirLDualAllMap(alTail(ks), xaSbPut(alHead(ks), alSym("all"), acc))
	}
}

// One round: reclass each definition of `defs` from the classes `cls` (`'all` for one that binds an f64 builtin name,
// which the use counts of xa-air-l-dual-clear-p would misread). Returns `(cls . changed)`.
func xaAirLDualClassRound(defs any, dn any, lk any, cls any, changed any) any {
	if (defs == nil) {
		return alCons(cls, changed)
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		old := func() any { if stringp(nm) { return xaSbGetVal(nm, cls) }; return nil }()
		new_2 := func() any {
			if ((!stringp(nm)) || alEq(old, alSym("all"))) {
				return old
			} else if ((!(alEqual(nth(3, d), 0))) || alTruthy(xaAirLDualShadowP(d))) {
				return alSym("all")
			} else {
				return xaAirLDualUnleaked(xaAirLDualClassP(xaAirLDualTailItems(d), dn, cls, old), xaSbGetVal(nm, lk))
			}
		}()
		grew := (!(alEqual(new_2, old)))
		return xaAirLDualClassRound(
			alTail(defs),
			dn,
			lk,
			func() any { if alTruthy(grew) { return xaSbPut(nm, new_2, cls) }; return cls }(),
			alOr(changed, func() any { return grew }),
		)
	}
}

// Class `c`, or `'all` when it may hand back a parameter of `leaky` (indices, xa-air-l-dual-leak-map).
func xaAirLDualUnleaked(c any, leaky any) any {
	if (pairp(c) && alTruthy(xaAirLDualAnyIxP(c, leaky))) {
		return alSym("all")
	} else {
		return c
	}
}

// True when an index of list `xs` is in list `ys`.
func xaAirLDualAnyIxP(xs any, ys any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(xaAirLDualHasIxP(alHead(xs), ys)) {
		return true
	} else {
		return xaAirLDualAnyIxP(alTail(xs), ys)
	}
}

// Map of each string definition name of `defs` to the indices of the parameters its body may keep or pass on (a use
// that is neither a tail result, an unboxed f64 operand nor an argument of a tail call of a definition of `dn`).
func xaAirLDualLeakMap(defs any, dn any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		d := alHead(defs)
		nm := nth(0, d)
		return xaAirLDualLeakMap(
			alTail(defs),
			dn,
			func() any {
				if stringp(nm) {
					return xaSbPut(
						nm,
						xaAirLDualLeaky(
							nth(9, d),
							func() any { if pairp(nth(4, d)) { return nth(4, d) }; return nil }(),
							dn,
							0,
							xaSbGetVal(nm, acc),
						),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Indices from `i` of the names of `names` with another use in the forms `body` (xa-air-l-dual-leak-map), onto `acc`.
func xaAirLDualLeaky(names any, body any, dn any, i any, acc any) any {
	if (!pairp(names)) {
		return acc
	} else {
		return xaAirLDualLeaky(
			alTail(names),
			body,
			dn,
			alWrap((i + 1)),
			func() any {
				if (stringp(alHead(names)) &&
					(!(xaAirLDualOcc(body, alHead(names), 0) == alWrap((xaAirLDualSafe(body, alHead(names), dn, 0) + alWrap((xaAirLDualTailc(xaAirLDualPushLast(body, nil), alHead(names), 0) + xaAirLDualTailargs(xaAirLDualPushLast(body, nil), alHead(names), dn, 0)))))))) {
					return alCons(i, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Arguments that are the symbol named `n` of the calls of definitions of `dn` in the tail positions of worklist `stk`
// that end the function (not a `cond` test or an `and`/`or` operand before the last), onto `acc`: such a call hands
// the argument back only as its callee's class says.
func xaAirLDualTailargs(stk any, n any, dn any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		h := func() any { if (pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return "" }()
		args := func() any { if pairp(e) { return alTail(e) }; return nil }()
		if (!pairp(e)) {
			return xaAirLDualTailargs(rem, n, dn, acc)
		} else if alEqual(h, "if") {
			return xaAirLDualTailargs(
				xaAirLDualPushAll(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				dn,
				acc,
			)
		} else if alEqual(h, "cond") {
			return xaAirLDualTailargs(xaAirLDualBodyLasts(args, rem), n, dn, acc)
		} else if alEqual(h, "case") {
			return xaAirLDualTailargs(
				xaAirLDualBodyLasts(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				dn,
				acc,
			)
		} else if (alEqual(h, "progn") || alEqual(h, "and") || alEqual(h, "or")) {
			return xaAirLDualTailargs(xaAirLDualPushLast(args, rem), n, dn, acc)
		} else if (alEqual(h, "when") || alEqual(h, "unless") || alEqual(h, "let") || alEqual(h, "let*")) {
			return xaAirLDualTailargs(
				xaAirLDualPushLast(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				dn,
				acc,
			)
		} else if (alEqual(h, "mv-let") || alEqual(h, "bind")) {
			return xaAirLDualTailargs(
				xaAirLDualPushLast(
					func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }(),
					rem,
				),
				n,
				dn,
				acc,
			)
		} else if alTruthy(xaSbHasP(h, dn)) {
			return xaAirLDualTailargs(rem, n, dn, xaAirLDualOccArgs(args, n, acc))
		} else {
			return xaAirLDualTailargs(rem, n, dn, acc)
		}
	}
}

// Worklist `stk` plus the last form of each clause of `cls` that has a body (a test-only `cond` clause has none).
func xaAirLDualBodyLasts(cls any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if (pairp(alHead(cls)) && pairp(alTail(alHead(cls)))) {
		return xaAirLDualBodyLasts(alTail(cls), alCons(alHead(reverse(alHead(cls))), stk))
	} else {
		return xaAirLDualBodyLasts(alTail(cls), stk)
	}
}

// Worklist `((form . bound))` of definition `d`: its last body form, with each parameter bound to `(index . guard)`.
func xaAirLDualTailItems(d any) any {
	if pairp(nth(4, d)) {
		return []any{alCons(alHead(reverse(nth(4, d))), xaAirLDualParamGuards(nth(9, d), nth(6, d), 0, xaAirLDualBindNames(nth(1, d), map[any]any{})))}
	} else {
		return nil
	}
}

// Map `acc` plus each parameter name of `names` (from index `i`) bound to `(i . guard)` (guard `t` when it has none).
func xaAirLDualParamGuards(names any, gs any, i any, acc any) any {
	if (!pairp(names)) {
		return acc
	} else {
		return xaAirLDualParamGuards(
			alTail(names),
			func() any { if pairp(gs) { return alTail(gs) }; return nil }(),
			alWrap((i + 1)),
			func() any {
				if stringp(alHead(names)) {
					return xaSbPut(
						alHead(names),
						alCons(i, func() any { if (pairp(gs) && stringp(alHead(gs))) { return alHead(gs) }; return true }()),
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Map `acc` plus the binder names of `xs` (strings, symbols, `(name init)` or `((name type) init)` forms) bound to `t`.
func xaAirLDualBindNames(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaAirLDualBindNames(alTail(xs), xaAirLDualBindOne(alHead(xs), acc))
	}
}

// Map `acc` plus the name binder `b` introduces.
func xaAirLDualBindOne(b any, acc any) any {
	if stringp(b) {
		return xaSbPut(b, true, acc)
	} else if (symbolp(b) && (!(b == nil))) {
		return xaSbPut(alStr(b), true, acc)
	} else if pairp(b) {
		return xaAirLDualBindOne(alHead(b), acc)
	} else {
		return acc
	}
}

// Class of the values the worklist `stk` of `(form . bound)` items may return, joined onto `acc` (an index list, or
// `'all`), given the definition names `dn` and the classes `cls`; `bound` maps the names in scope (a parameter to
// `(index . guard)`, a clear `let` local to `('let init . bound)` (xa-air-l-dual-let-binds), any other binder to `t`),
// which also shadow call heads.
func xaAirLDualClassP(stk any, dn any, cls any, acc any) any {
	if ((stk == nil) || alEq(acc, alSym("all"))) {
		return acc
	} else {
		e := alHead(alHead(stk))
		bd := alTail(alHead(stk))
		hd := func() any { if (pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return nil }()
		bn := func() any { if (hd == nil) { return nil }; return xaBiName(hd) }()
		if (numberp(e) || f64p(e)) {
			return alSym("all")
		} else if symbolp(e) {
			v := func() any { if (e == nil) { return nil }; return xaSbGetVal(alStr(e), bd) }()
			if (pairp(v) && numberp(alHead(v))) {
				return xaAirLDualClassP(alTail(stk), dn, cls, xaAirLDualAddIx(alHead(v), acc))
			} else if (pairp(v) && alEq(alHead(v), alSym("let"))) {
				return xaAirLDualClassP(alCons(alTail(v), alTail(stk)), dn, cls, acc)
			} else {
				return alSym("all")
			}
		} else if ((hd == nil) || alTruthy(xaSbHasP(hd, bd))) {
			return alSym("all")
		} else if alTruthy(xaSbHasP(hd, dn)) {
			c := xaSbGetVal(hd, cls)
			if alEq(c, alSym("all")) {
				return alSym("all")
			} else {
				return xaAirLDualClassP(xaAirLDualArgItems(c, alTail(e), bd, alTail(stk)), dn, cls, acc)
			}
		} else if alTruthy(xaAirLDualFreshOpP(bn)) {
			return xaAirLDualClassP(alTail(stk), dn, cls, acc)
		} else if alEqual(bn, "f64") {
			return xaAirLDualClassP(
				func() any { if alTruthy(xaAirLDualIntP(xaAirLNthOrNil(e, 1), bd, dn)) { return alTail(stk) }; return alCons(alCons(xaAirLNthOrNil(e, 1), bd), alTail(stk)) }(),
				dn,
				cls,
				acc,
			)
		} else {
			ks := xaAirLDualTails(e, bn, bd, dn)
			if alEq(ks, alSym("bad")) {
				return alSym("all")
			} else {
				return xaAirLDualClassP(xaAppendFast(ks, alTail(stk)), dn, cls, acc)
			}
		}
	}
}

// Index list `acc` with `i` added.
func xaAirLDualAddIx(i any, acc any) any {
	if alTruthy(xaAirLDualHasIxP(i, acc)) {
		return acc
	} else {
		return alCons(i, acc)
	}
}

// True when index `i` is in list `xs`.
func xaAirLDualHasIxP(i any, xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(xs) == i) {
		return true
	} else {
		return xaAirLDualHasIxP(i, alTail(xs))
	}
}

// Worklist `stk` plus an item for each argument of `args` at an index of `ix` (a callee may hand those back).
func xaAirLDualArgItems(ix any, args any, bd any, stk any) any {
	if (ix == nil) {
		return stk
	} else {
		return xaAirLDualArgItems(
			alTail(ix),
			args,
			bd,
			alCons(alCons(xaAirLNthOrNil(args, alHead(ix)), bd), stk),
		)
	}
}

// True for a builtin whose every result is a newly boxed float, or that never returns (`error`).
func xaAirLDualFreshOpP(bn any) any {
	return (stringp(bn) &&
		(alEqual(bn, "f64+") ||
			alEqual(bn, "f64-") ||
			alEqual(bn, "f64*") ||
			alEqual(bn, "f64/") ||
			alEqual(bn, "f64sqrt") ||
			alEqual(bn, "f64-floor") ||
			alEqual(bn, "f64-ceil") ||
			alEqual(bn, "f64-trunc") ||
			alEqual(bn, "f64-vec-ref") ||
			alEqual(bn, "f32-vec-ref") ||
			alEqual(bn, "f64-vec-dot") ||
			alEqual(bn, "f32-vec-dot") ||
			alEqual(bn, "f32-vec-dot-at") ||
			alEqual(bn, "f64-vec-sum") ||
			alEqual(bn, "f32-vec-sum") ||
			alEqual(bn, "ext-bytes-f32-dot-at") ||
			alEqual(bn, "ext-bytes-f32-l2-at") ||
			alEqual(bn, "__xa_raw_f64_ref") ||
			alEqual(bn, "bits->f64") ||
			alEqual(bn, "bytes-f64-at") ||
			alEqual(bn, "ffi-read-f64") ||
			alEqual(bn, "ffi-read-f32") ||
			alEqual(bn, "ffi-f64-dot-ptr") ||
			alEqual(bn, "error")))
}

// True when `x` is never a float (so `(f64 x)` boxes a new one rather than returning `x`): an integer literal, a
// parameter guarded as an integer, or a fixnum builtin call (no local or user definition `dn` of that name).
func xaAirLDualIntP(x any, bd any, dn any) any {
	if numberp(x) {
		return true
	} else if symbolp(x) {
		v := func() any { if (x == nil) { return nil }; return xaSbGetVal(alStr(x), bd) }()
		return (pairp(v) &&
			numberp(alHead(v)) &&
			(alEqual(alTail(v), "i64") || alEqual(alTail(v), "fix") || alEqual(alTail(v), "int")))
	} else if (pairp(x) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		(!(alTruthy(xaSbHasP(alStr(alHead(x)), bd)))) &&
		(alTruthy(xaBiAliasP(alStr(alHead(x)))) || (!(alTruthy(xaSbHasP(alStr(alHead(x)), dn)))))) {
		h := xaBiName(alStr(alHead(x)))
		return (alEqual(h, "fx+") ||
			alEqual(h, "fx-") ||
			alEqual(h, "fx*") ||
			alEqual(h, "fx/") ||
			alEqual(h, "fxmod") ||
			alEqual(h, "len"))
	} else {
		return nil
	}
}

// Worklist items for the values form `e` (builtin head name `bn`, bound names `bd`, definition names `dn`) may return,
// or `'bad` for a form this walk does not follow.
func xaAirLDualTails(e any, bn any, bd any, dn any) any {
	if alEqual(bn, "if") {
		if (xaListLen(e) == 4) {
			return []any{alCons(nth(2, e), bd), alCons(nth(3, e), bd)}
		} else {
			return alSym("bad")
		}
	} else if alEqual(bn, "cond") {
		return xaAirLDualClauseTails(alTail(e), bd, true, nil)
	} else if alEqual(bn, "case") {
		return xaAirLDualClauseTails(
			func() any { if pairp(alTail(e)) { return alTail(alTail(e)) }; return nil }(),
			bd,
			nil,
			nil,
		)
	} else if alEqual(bn, "progn") {
		return xaAirLDualLast(alTail(e), bd)
	} else if (alEqual(bn, "when") || alEqual(bn, "unless")) {
		return xaAirLDualLast(
			func() any { if pairp(alTail(e)) { return alTail(alTail(e)) }; return nil }(),
			bd,
		)
	} else if (alEqual(bn, "let") || alEqual(bn, "let*")) {
		body := func() any { if pairp(alTail(e)) { return alTail(alTail(e)) }; return nil }()
		return xaAirLDualLast(body, xaAirLDualLetBinds(nth(1, e), body, alEqual(bn, "let*"), bd, bd, dn))
	} else if (alEqual(bn, "mv-let") || alEqual(bn, "bind")) {
		return xaAirLDualLast(
			func() any { if (xaListLen(e) >= 3) { return alTail(alTail(alTail(e))) }; return nil }(),
			xaAirLDualBindNames(nth(1, e), bd),
		)
	} else if (alEqual(bn, "and") || alEqual(bn, "or")) {
		return xaAirLDualItems(alTail(e), bd, nil)
	} else if alEqual(bn, "->>") {
		if (!pairp(alTail(e))) {
			return alSym("bad")
		} else if (alTail(alTail(e)) == nil) {
			return []any{alCons(nth(1, e), bd)}
		} else {
			s := alHead(reverse(e))
			return []any{alCons(func() any { if symbolp(s) { return []any{s} }; return s }(), bd)}
		}
	} else {
		return alSym("bad")
	}
}

// Items for the last forms of `cond` (`test-p`: a clause without a body yields its test) or `case` clauses `cls`.
func xaAirLDualClauseTails(cls any, bd any, testP any, acc any) any {
	if (cls == nil) {
		return acc
	} else if ((!pairp(alHead(cls))) || ((!alTruthy(testP)) && (!pairp(alTail(alHead(cls)))))) {
		return alSym("bad")
	} else {
		return xaAirLDualClauseTails(
			alTail(cls),
			bd,
			testP,
			alCons(alCons(alHead(reverse(alHead(cls))), bd), acc),
		)
	}
}

// One item for the last form of body `forms`, or `'bad` when it is empty.
func xaAirLDualLast(forms any, bd any) any {
	if pairp(forms) {
		return []any{alCons(alHead(reverse(forms)), bd)}
	} else {
		return alSym("bad")
	}
}

// Items for every form of `xs` (each operand of `and`/`or` may be its value).
func xaAirLDualItems(xs any, bd any, acc any) any {
	if pairp(xs) {
		return xaAirLDualItems(alTail(xs), bd, alCons(alCons(alHead(xs), bd), acc))
	} else {
		return acc
	}
}

// Bound map for the body `body` of a `let` (or, with `star`, a `let*`) with binders `bs`, extending `bd` (`bd0` is the
// map outside the form): a binder clear in its scope (xa-air-l-dual-clear-p) maps to `('let init . bound)`, so a
// result through it is its initial form's, any other to `t`.
func xaAirLDualLetBinds(bs any, body any, star any, bd0 any, bd any, dn any) any {
	if (!pairp(bs)) {
		return bd
	} else {
		b := alHead(bs)
		n := xaAirLDualBinderName(b)
		v := func() any {
			if (stringp(n) &&
				pairp(b) &&
				pairp(alTail(b)) &&
				(alTail(alTail(b)) == nil) &&
				alTruthy(xaAirLDualClearP(n, xaAppendFast(alTail(bs), body), body, dn))) {
				return alCons(alSym("let"), alCons(nth(1, b), func() any { if alTruthy(star) { return bd }; return bd0 }()))
			} else {
				return true
			}
		}()
		return xaAirLDualLetBinds(
			alTail(bs),
			body,
			star,
			bd0,
			func() any { if stringp(n) { return xaSbPut(n, v, bd) }; return bd }(),
			dn,
		)
	}
}

// Name a binder (`name`, `(name init)` or `((name type) init)`) introduces, or nil.
func xaAirLDualBinderName(b any) any {
	if stringp(b) {
		return b
	} else if (symbolp(b) && (!(b == nil))) {
		return alStr(b)
	} else if pairp(b) {
		return xaAirLDualBinderName(alHead(b))
	} else {
		return nil
	}
}

// True when every occurrence of the variable named `n` in the forms `scope` (the later binders and the body) is a
// tail result of `body` or a direct operand of an unboxed f64 builtin, so its object can leave only as the result. Any
// other use, a rebinding included, counts against it.
func xaAirLDualClearP(n any, scope any, body any, dn any) any {
	return (xaAirLDualOcc(scope, n, 0) == alWrap((xaAirLDualSafe(scope, n, dn, 0) + xaAirLDualTailc(xaAirLDualPushLast(body, nil), n, 0))))
}

// Occurrences of the symbol named `n` anywhere in the forms of worklist `stk`, onto `acc`.
func xaAirLDualOcc(stk any, n any, acc any) any {
	if (stk == nil) {
		return acc
	} else if pairp(alHead(stk)) {
		return xaAirLDualOcc(xaAirLDualPushAll(alHead(stk), alTail(stk)), n, acc)
	} else if alTruthy(xaAirLDualSymIsP(alHead(stk), n)) {
		return xaAirLDualOcc(alTail(stk), n, alWrap((acc + 1)))
	} else {
		return xaAirLDualOcc(alTail(stk), n, acc)
	}
}

// Occurrences of the symbol named `n` in the forms of worklist `stk` as a direct operand of an f64 builtin that the
// unboxed convention consumes unboxed (xa-air-l-rcc-f64-op-class) and that neither keeps nor returns it.
func xaAirLDualSafe(stk any, n any, dn any, acc any) any {
	if (stk == nil) {
		return acc
	} else if (!pairp(alHead(stk))) {
		return xaAirLDualSafe(alTail(stk), n, dn, acc)
	} else {
		e := alHead(stk)
		hd := func() any { if (symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return nil }()
		k := func() any { if (stringp(hd) && (!(alTruthy(xaSbHasP(hd, dn)))) && (xaAirLRccF64OpClass(xaBiName(hd), nil) > 0)) { return xaAirLDualOccArgs(alTail(e), n, 0) }; return 0 }()
		return xaAirLDualSafe(xaAirLDualPushAll(e, alTail(stk)), n, dn, alWrap((acc + k)))
	}
}

// Elements of `xs` that are the symbol named `n`, onto `acc`.
func xaAirLDualOccArgs(xs any, n any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaAirLDualOccArgs(
			alTail(xs),
			n,
			func() any { if alTruthy(xaAirLDualSymIsP(alHead(xs), n)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// True when `x` is the symbol named `n`.
func xaAirLDualSymIsP(x any, n any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(alStr(x), n))
}

// Tail results of the forms of worklist `stk` that are the symbol named `n`, onto `acc` (the tail positions of
// xa-air-l-dual-tails).
func xaAirLDualTailc(stk any, n any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		h := func() any { if (pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return alStr(alHead(e)) }; return "" }()
		args := func() any { if pairp(e) { return alTail(e) }; return nil }()
		if (!pairp(e)) {
			return xaAirLDualTailc(
				rem,
				n,
				func() any { if alTruthy(xaAirLDualSymIsP(e, n)) { return alWrap((acc + 1)) }; return acc }(),
			)
		} else if alEqual(h, "if") {
			return xaAirLDualTailc(
				xaAirLDualPushAll(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				acc,
			)
		} else if alEqual(h, "cond") {
			return xaAirLDualTailc(xaAirLDualClauseLasts(args, rem), n, acc)
		} else if alEqual(h, "case") {
			return xaAirLDualTailc(
				xaAirLDualClauseLasts(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				acc,
			)
		} else if alEqual(h, "progn") {
			return xaAirLDualTailc(xaAirLDualPushLast(args, rem), n, acc)
		} else if (alEqual(h, "when") || alEqual(h, "unless") || alEqual(h, "let") || alEqual(h, "let*")) {
			return xaAirLDualTailc(
				xaAirLDualPushLast(func() any { if pairp(args) { return alTail(args) }; return nil }(), rem),
				n,
				acc,
			)
		} else if (alEqual(h, "mv-let") || alEqual(h, "bind")) {
			return xaAirLDualTailc(
				xaAirLDualPushLast(
					func() any { if (pairp(args) && pairp(alTail(args))) { return alTail(alTail(args)) }; return nil }(),
					rem,
				),
				n,
				acc,
			)
		} else if (alEqual(h, "and") || alEqual(h, "or")) {
			return xaAirLDualTailc(xaAirLDualPushAll(args, rem), n, acc)
		} else if (alEqual(h, "->>") && pairp(args) && (alTail(args) == nil)) {
			return xaAirLDualTailc(alCons(alHead(args), rem), n, acc)
		} else {
			return xaAirLDualTailc(rem, n, acc)
		}
	}
}

// Worklist `stk` plus the last form of each clause of `cls` (its test when it has no body).
func xaAirLDualClauseLasts(cls any, stk any) any {
	if (!pairp(cls)) {
		return stk
	} else if pairp(alHead(cls)) {
		return xaAirLDualClauseLasts(alTail(cls), alCons(alHead(reverse(alHead(cls))), stk))
	} else {
		return xaAirLDualClauseLasts(alTail(cls), stk)
	}
}

// Worklist `stk` plus the last form of `forms`.
func xaAirLDualPushLast(forms any, stk any) any {
	if pairp(forms) {
		return alCons(alHead(reverse(forms)), stk)
	} else {
		return stk
	}
}

// Raw `f64` parameter budget for dual-entry analysis: 6 on Win64, 32 (Tier 1 + Tier 2) when W13-B is active, else 8.
func xaAirLDualFpCap(cmod any) any {
	if alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))) {
		return 6
	} else if alTruthy(xaAirW13bModeOnP(cmod)) {
		return 32
	} else {
		return 8
	}
}

// Tier-1 FP register ceiling (non-self tailcalls demote Tier-2 callees to this limit): 6 Win64, 16 AArch64, 15 SysV.
func xaAirLDualT1Cap(cmod any) any {
	td := xaCmodTargetDesc(cmod)
	if alTruthy(xaTgtWin64AbiP(td)) {
		return 6
	} else if ((!(td == nil)) && alTruthy(xaTgtA64P(td))) {
		return 16
	} else {
		return 15
	}
}

// Collect `!map` of definitions whose `rcc` carries more than `t1-cap` raw `f64` parameters.
// local
// !unique: acc: !map, -> !map
func xaAirLDualT2Cands(defs any, fs any, t1Cap int64, acc map[any]any) map[any]any {
	if (defs == nil) {
		return acc
	} else {
		nm := nth(0, alHead(defs))
		rcc := func() any { if stringp(nm) { return xaAirLRccOf(nm, fs) }; return nil }()
		return xaAirLDualT2Cands(
			alTail(defs),
			fs,
			t1Cap,
			func() any { if (pairp(rcc) && pairp(alHead(rcc)) && (xaAirLDualCountF64(alHead(rcc), 0) > t1Cap)) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Build per-function `!map` from `defs` and `sqs` (`fname -> (or sq t)`) so `xa-air-l-lower-def` skips re-scanning `body`.
// !unique: acc: !map, -> !map
func xaAirLCwSetqMap(defs any, sqs any, acc map[any]any) map[any]any {
	if ((defs == nil) || (sqs == nil)) {
		return acc
	} else {
		nm := nth(0, alHead(defs))
		sq := alHead(sqs)
		return xaAirLCwSetqMap(
			alTail(defs),
			alTail(sqs),
			func() any { if stringp(nm) { return alPut(acc, nm, func() any { if (sq == nil) { return true }; return sq }()) }; return acc }(),
		)
	}
}

// Push pair elements of a (possibly improper) list onto a worklist, skipping atoms with zero allocation.
func xaAirLRccPushItems(e any, stk any) any {
	if pairp(e) {
		return xaAirLRccPushItems(
			alTail(e),
			func() any { if pairp(alHead(e)) { return alCons(alHead(e), stk) }; return stk }(),
		)
	} else {
		return stk
	}
}

// Possibly-tail positions of an expression list body: push its last proper element without reversing.
func xaAirLRccPushLast(body any, stk any) any {
	if (!pairp(body)) {
		return stk
	} else if pairp(alTail(body)) {
		return xaAirLRccPushLast(alTail(body), stk)
	} else {
		return alCons(alHead(body), stk)
	}
}

// Demote Tier-2 (`> t1-cap`) raw `f64` parameters on any callee reached by a non-self tail call in `defs`.
func xaAirLDualDemoteT2Tails(defs any, fs any, t1Cap any) any {
	cands := xaAirLDualT2Cands(defs, fs, t1Cap, map[any]any{})
	if (alLen(cands) == 0) {
		return fs
	} else {
		tmap := xaAirLRccTailMap(defs, cands, nil, map[any]any{})
		ks := mapKeys(tmap)
		return xaAirLDualDemoteT2Loop(ks, tmap, t1Cap, fs)
	}
}

// Helper loop for xa-air-l-dual-demote-t2-tails: cap raw `f64` params of non-self tail-called callees at `t1-cap`.
func xaAirLDualDemoteT2Loop(ks any, tmap any, t1Cap any, fs any) any {
	if (ks == nil) {
		return fs
	} else {
		nm := alHead(ks)
		callers := xaSbGetVal(nm, tmap)
		nonSelf := alAnd((!(callers == nil)), func() any { return xaAirLDualHasOtherKeyP(mapKeys(callers), nm) })
		rcc := func() any { if alTruthy(nonSelf) { return xaAirLRccOf(nm, fs) }; return nil }()
		if (pairp(rcc) && pairp(alHead(rcc)) && (xaAirLDualCountF64(alHead(rcc), 0) > t1Cap)) {
			sig := xaSbGetVal(nm, fs)
			nptys := xaAirLRccCapPtys(alHead(rcc), t1Cap, nil)
			nrcc := alCons(nptys, alTail(rcc))
			nsig := []any{nth(0, sig), nth(1, sig), nth(2, sig), nth(3, sig), nth(4, sig), nrcc}
			return xaAirLDualDemoteT2Loop(alTail(ks), tmap, t1Cap, xaSbPut(nm, nsig, fs))
		} else {
			return xaAirLDualDemoteT2Loop(alTail(ks), tmap, t1Cap, fs)
		}
	}
}

// True when list `ks` contains a name other than `self`.
func xaAirLDualHasOtherKeyP(ks any, self any) any {
	if (ks == nil) {
		return nil
	} else if (!(alEqual(alHead(ks), self))) {
		return true
	} else {
		return xaAirLDualHasOtherKeyP(alTail(ks), self)
	}
}

// Count `"f64"` entries in representation list `ptys`.
func xaAirLDualCountF64(ptys any, acc any) any {
	if (ptys == nil) {
		return acc
	} else if alEqual(alHead(ptys), "f64") {
		return xaAirLDualCountF64(alTail(ptys), alWrap((acc + 1)))
	} else {
		return xaAirLDualCountF64(alTail(ptys), acc)
	}
}

// Audited cold-block noreturn error routines eligible for B3 box-at-sink (never store or return their argument).
func xaAirDualB3Sinks() any {
	return []any{
		"rt_err_expects",
		"rt_err_len_type",
		"rt_err_i64_val",
		"rt_err_type",
		"rt_err_not_num",
		"rt_err_not_str",
		"rt_err_not_vec",
		"rt_err_pair",
		"rt_err_arity",
		"rt_err_notfn",
		"rt_err_i64raw_ovf",
	}
}

// True when `name` is in the audited B3 cold-sink table.
func xaAirDualB3SinkP(name any) any {
	return xaAirDualStrMemP(name, xaAirDualB3Sinks())
}

// True when string `s` appears in string list `xs`.
func xaAirDualStrMemP(s any, xs any) any {
	if (xs == nil) {
		return nil
	} else if alEqual(s, alHead(xs)) {
		return true
	} else {
		return xaAirDualStrMemP(s, alTail(xs))
	}
}

// True when single convention atom `x` (symbol or string) equals `tag`.
func xaAirIntConvAtomP(x any, tag any) any {
	if symbolp(x) {
		return alEqual(alStr(x), tag)
	} else if stringp(x) {
		return alEqual(x, tag)
	} else {
		return nil
	}
}

// True when convention descriptor `conv` (symbol, string, or list of them) includes `tag`.
func xaAirIntConvHasP(conv any, tag any) any {
	if (conv == nil) {
		return nil
	} else if pairp(conv) {
		if alTruthy(xaAirIntConvAtomP(alHead(conv), tag)) {
			return true
		} else {
			return xaAirIntConvHasP(alTail(conv), tag)
		}
	} else {
		return xaAirIntConvAtomP(conv, tag)
	}
}

// True when RA target `target` is AArch64.
func xaAirIntA64P(target any) any {
	return (vecp(target) && alEqual(xaAirRaTgtName(target), "aarch64"))
}

// True when RA target `target` is Windows x64 (`xmm0..xmm5` only).
func xaAirIntWin64P(target any) any {
	return (vecp(target) &&
		alEqual(xaAirRaTgtName(target), "x86-64") &&
		(xaListLen(xaAirRaTgtFp(target)) <= 6))
}

// True when any representation in `reps` is SIMD (disqualifies scalar `raw-f64-v2` layout).
func xaAirIntHasSimdP(reps any) any {
	if (reps == nil) {
		return nil
	} else if alEq(xaAirRaRepKind(xaAirRaNormRep(alHead(reps))), alSym("simd")) {
		return true
	} else {
		return xaAirIntHasSimdP(alTail(reps))
	}
}

// GPR argument registers the direct conventions fill before TC `extra-args` (8 on AArch64, 6 on x86-64).
func xaAirIntGprArgCount(target any) any {
	if alTruthy(xaAirIntA64P(target)) {
		return 8
	} else {
		return 6
	}
}

// FP argument registers the legacy conventions fill before TC `extra-args`: the first 8 FP registers of `target`, or
// all of them when it has fewer (6 on Win64).
func xaAirIntFpArgCount(target any) any {
	n := xaListLen(xaAirRaTgtFp(target))
	if (n < 8) {
		return n
	} else {
		return 8
	}
}

// FP argument register count under `raw-f64-v2`: 16 on AArch64 (`d0..d7, d16..d23`), 15 on x86-64 SysV
// (`xmm0..xmm14`), 6 on Win64.
func xaAirIntFpV2Count(target any) any {
	if alTruthy(xaAirIntWin64P(target)) {
		return 6
	} else if alTruthy(xaAirIntA64P(target)) {
		return 16
	} else {
		n := xaListLen(xaAirRaTgtFp(target))
		if (n < 15) {
			return n
		} else {
			return 15
		}
	}
}

// Argument entries `(gpr I)`, `(fp REG)` or `(extra E RK)` of the ordered reps `reps` under legacy conventions.
func xaAirIntArgEntries(reps any, target any, gidx any, fidx any, eidx any, acc any) any {
	if (reps == nil) {
		return acc
	} else {
		rk := xaAirRaRepKind(xaAirRaNormRep(alHead(reps)))
		fpP := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		if (alTruthy(fpP) && (fidx < xaAirIntFpArgCount(target))) {
			return xaAirIntArgEntries(
				alTail(reps),
				target,
				gidx,
				alWrap((fidx + 1)),
				eidx,
				alCons([]any{alSym("fp"), nth(fidx, xaAirRaTgtFp(target))}, acc),
			)
		} else if alTruthy(fpP) {
			return xaAirIntArgEntries(
				alTail(reps),
				target,
				gidx,
				alWrap((fidx + 1)),
				alWrap((eidx + func() any { if alEq(rk, alSym("simd")) { return 2 }; return 1 }())),
				alCons([]any{alSym("extra"), eidx, rk}, acc),
			)
		} else if (gidx < xaAirIntGprArgCount(target)) {
			return xaAirIntArgEntries(
				alTail(reps),
				target,
				alWrap((gidx + 1)),
				fidx,
				eidx,
				alCons([]any{alSym("gpr"), gidx}, acc),
			)
		} else {
			return xaAirIntArgEntries(
				alTail(reps),
				target,
				alWrap((gidx + 1)),
				fidx,
				alWrap((eidx + 1)),
				alCons([]any{alSym("extra"), eidx, alSym("gpr")}, acc),
			)
		}
	}
}

// Argument entries under `raw-f64-v2`: Tier-1 FP regs up to `fcap`, Tier-2 `(tier2 J)` for `fcap..31`, `(boxed)` >= 32.
func xaAirIntArgEntriesV2(reps any, target any, fcap any, gcap any, gidx any, fidx any, t2idx any, eidx any, acc any) any {
	if (reps == nil) {
		return alCons(acc, t2idx)
	} else {
		rk := xaAirRaRepKind(xaAirRaNormRep(alHead(reps)))
		fpP := alEq(rk, alSym("fp"))
		if (alTruthy(fpP) && (fidx < fcap)) {
			return xaAirIntArgEntriesV2(
				alTail(reps),
				target,
				fcap,
				gcap,
				gidx,
				alWrap((fidx + 1)),
				t2idx,
				eidx,
				alCons([]any{alSym("fp"), nth(fidx, xaAirRaTgtFp(target))}, acc),
			)
		} else if (alTruthy(fpP) && (fidx < 32)) {
			return xaAirIntArgEntriesV2(
				alTail(reps),
				target,
				fcap,
				gcap,
				gidx,
				alWrap((fidx + 1)),
				alWrap((t2idx + 1)),
				eidx,
				alCons([]any{alSym("tier2"), t2idx}, acc),
			)
		} else if alTruthy(fpP) {
			return xaAirIntArgEntriesV2(
				alTail(reps),
				target,
				fcap,
				gcap,
				gidx,
				alWrap((fidx + 1)),
				t2idx,
				eidx,
				alCons([]any{alSym("boxed")}, acc),
			)
		} else if (gidx < gcap) {
			return xaAirIntArgEntriesV2(
				alTail(reps),
				target,
				fcap,
				gcap,
				alWrap((gidx + 1)),
				fidx,
				t2idx,
				eidx,
				alCons([]any{alSym("gpr"), gidx}, acc),
			)
		} else {
			return xaAirIntArgEntriesV2(
				alTail(reps),
				target,
				fcap,
				gcap,
				alWrap((gidx + 1)),
				fidx,
				t2idx,
				alWrap((eidx + 1)),
				alCons([]any{alSym("extra"), eidx, alSym("gpr")}, acc),
			)
		}
	}
}

// Result entries `(gpr R)`, `(fp REG)`, `(mv-root K)` or overflow markers of ordered result reps `reps`.
func xaAirIntRetEntriesEx(reps any, target any, rawMvP any, fretCap any, gidx any, fidx any, acc any) any {
	if (reps == nil) {
		return acc
	} else {
		rk := xaAirRaRepKind(xaAirRaNormRep(alHead(reps)))
		fpP := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		trets := xaAirRaTgtRets(target)
		if alTruthy(fpP) {
			return xaAirIntRetEntriesEx(
				alTail(reps),
				target,
				rawMvP,
				fretCap,
				gidx,
				alWrap((fidx + 1)),
				alCons(func() any { if (fidx < fretCap) { return []any{alSym("fp"), nth(fidx, xaAirRaTgtFp(target))} }; return []any{alSym("fp-overflow"), fidx} }(), acc),
			)
		} else if (gidx < xaListLen(trets)) {
			return xaAirIntRetEntriesEx(
				alTail(reps),
				target,
				rawMvP,
				fretCap,
				alWrap((gidx + 1)),
				fidx,
				alCons([]any{alSym("gpr"), nth(gidx, trets)}, acc),
			)
		} else if alTruthy(rawMvP) {
			return xaAirIntRetEntriesEx(
				alTail(reps),
				target,
				rawMvP,
				fretCap,
				alWrap((gidx + 1)),
				fidx,
				alCons([]any{alSym("gpr-overflow"), gidx}, acc),
			)
		} else {
			return xaAirIntRetEntriesEx(
				alTail(reps),
				target,
				rawMvP,
				fretCap,
				alWrap((gidx + 1)),
				fidx,
				alCons([]any{alSym("mv-root"), alWrap((gidx - xaListLen(trets)))}, acc),
			)
		}
	}
}

// Legacy wrapper for xa-air-int-ret-entries-ex.
func xaAirIntRetEntries(reps any, target any, gidx any, fidx any, acc any) any {
	return xaAirIntRetEntriesEx(reps, target, nil, xaAirIntFpArgCount(target), gidx, fidx, acc)
}

// Layout `(args-vec rets-vec (n-fp-reg m-tier2 n-fp-ret))` of a signature under convention `conv` (`legacy`,
// `raw-f64-v2`, `raw-mv`, or a list of conventions). SIMD params or Win64 keep legacy argument layout.
func xaAirIntArgLayout(target any, conv any, preps any, rreps any) any {
	v2Req := xaAirIntConvHasP(conv, "raw-f64-v2")
	v2P := alAnd(
		v2Req,
		func() any {
			return ((!alTruthy(xaAirIntWin64P(target))) && (!alTruthy(xaAirIntHasSimdP(preps))))
		},
	)
	rmvP := xaAirIntConvHasP(conv, "raw-mv")
	fcap := func() any { if alTruthy(v2P) { return xaAirIntFpV2Count(target) }; return xaAirIntFpArgCount(target) }()
	fretCap := xaAirIntFpArgCount(target)
	ares := func() any { if alTruthy(v2P) { return xaAirIntArgEntriesV2(preps, target, fcap, xaAirIntGprArgCount(target), 0, 0, 0, 0, nil) }; return alCons(xaAirIntArgEntries(preps, target, 0, 0, 0, nil), 0) }()
	arents := xaAirListToVec(reverse(alHead(ares)))
	mT2 := alTail(ares)
	rrents := xaAirListToVec(reverse(xaAirIntRetEntriesEx(rreps, target, rmvP, fretCap, 0, 0, nil)))
	return []any{arents, rrents, []any{fcap, mT2, fretCap}}
}

// Argument entry of position `pos` in layout `lay`.
func xaAirIntArgSlot(lay any, pos any) any {
	return alVecRef(nth(0, lay), pos)
}

// Result entry of position `pos` in layout `lay`.
func xaAirIntRetSlot(lay any, pos any) any {
	return alVecRef(nth(1, lay), pos)
}

// Number of Tier-2 outgoing/incoming stack slots in layout `lay` (0 when nil or legacy).
func xaAirIntTier2Count(lay any) any {
	if (lay == nil) {
		return 0
	} else {
		return nth(1, nth(2, lay))
	}
}

// 16-byte aligned stack area in bytes for `m` Tier-2 8-byte slots (0 when `m <= 0`).
func xaAirIntTier2Bytes(m any) any {
	if (m <= 0) {
		return 0
	} else {
		return alWrap((alWrap(alDiv(alWrap((alWrap((m * 8)) + 15)), 16)) * 16))
	}
}

// True when the `fidx`-th FP/SIMD-class argument travels in an FP register under layout `lay` (nil: today's rule).
func xaAirIntFpArgRegP(lay any, fidx any) bool {
	return (fidx < func() any { if (lay == nil) { return 8 }; return nth(0, nth(2, lay)) }())
}

// True when the `fidx`-th FP/SIMD-class result returns in an FP register under layout `lay` (nil: today's rule).
func xaAirIntFpRetRegP(lay any, fidx any) bool {
	return (fidx < func() any { if (lay == nil) { return 8 }; return nth(2, nth(2, lay)) }())
}

// Extract the `(convs (params ...) (rets ...))` payload of an instruction or terminator's `(attr abi ...)` clause.
func xaAirIntAbiAttr(ins any) any {
	tag := func() any {
		if vecp(ins) {
			return alVecRef(ins, 0)
		} else if pairp(ins) {
			return alHead(ins)
		} else {
			return nil
		}
	}()
	if (tag == nil) {
		return nil
	} else {
		attrs := func() any {
			if alEq(tag, alSym("air-inst")) {
				return xaAirInstAttrs(ins)
			} else if alEq(tag, alSym("air-term")) {
				return xaAirTermAttrs(ins)
			} else {
				return nil
			}
		}()
		av := func() any { if (attrs == nil) { return nil }; return xaAirVGetAttr(attrs, "abi") }()
		if (pairp(av) && pairp(alTail(av))) {
			return alTail(av)
		} else {
			return nil
		}
	}
}

// True when call instruction `ins` carries a `raw-mv` ABI clause.
func xaAirIntCallRawMvP(ins any) any {
	abi := xaAirIntAbiAttr(ins)
	return alAnd(pairp(abi), func() any { return xaAirIntConvHasP(nth(0, abi), "raw-mv") })
}

// True when AIR function `air-fn` carries the `raw-mv` attribute.
func xaAirIntFnRawMvP(airFn any) any {
	return alAnd(
		pairp(airFn),
		func() any {
			return alAnd(
				alEq(alHead(airFn), alSym("air-fn")),
				func() any {
					return xaAirVHasAttrP(xaAirFnAttrs(airFn), "raw-mv")
				},
			)
		},
	)
}

// True when AIR function `air-fn` carries the `raw-f64-v2` attribute.
func xaAirIntFnV2P(airFn any) any {
	return alAnd(
		pairp(airFn),
		func() any {
			return alAnd(
				alEq(alHead(airFn), alSym("air-fn")),
				func() any {
					return xaAirVHasAttrP(xaAirFnAttrs(airFn), "raw-f64-v2")
				},
			)
		},
	)
}

// Layout a call-side consumer derives from the call instruction `ins` alone (its `(attr abi ...)` clause), or nil
// for today's legacy convention.
func xaAirIntCallLayout(ins any, target any) any {
	abi := xaAirIntAbiAttr(ins)
	if ((abi == nil) || (!vecp(target))) {
		return nil
	} else {
		convs := nth(0, abi)
		preps := func() any { if (pairp(nth(1, abi)) && alEq(alHead(nth(1, abi)), alSym("params"))) { return alTail(nth(1, abi)) }; return nil }()
		rreps := func() any { if (pairp(nth(2, abi)) && alEq(alHead(nth(2, abi)), alSym("rets"))) { return alTail(nth(2, abi)) }; return nil }()
		return xaAirIntArgLayout(target, convs, preps, rreps)
	}
}

// Declared types of the AIR parameters `params` (untyped ones as "val"), onto `acc` (reversed).
func xaAirIntParamTypes(params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		pty := xaAirVParamType(alHead(params))
		return xaAirIntParamTypes(
			alTail(params),
			alCons(func() any { if (pty == nil) { return "val" }; return pty }(), acc),
		)
	}
}

// Representations of the entry-block parameter vreg ids `params` in `vregs` (unknown ones as "val"), onto `acc`.
func xaAirIntMfnParamReps(vregs any, params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		rep := xaAirRaVidRep(vregs, alHead(params))
		return xaAirIntMfnParamReps(
			vregs,
			alTail(params),
			alCons(func() any { if (rep == nil) { return "val" }; return rep }(), acc),
		)
	}
}

// Convention list derived from an AIR function's attributes (`raw-f64-v2` and/or `raw-mv`, or `'legacy`).
func xaAirIntFnConv(attrs any) any {
	c0 := func() any { if alTruthy(xaAirVHasAttrP(attrs, "raw-mv")) { return []any{alSym("raw-mv")} }; return nil }()
	c1 := func() any { if alTruthy(xaAirVHasAttrP(attrs, "raw-f64-v2")) { return alCons(alSym("raw-f64-v2"), c0) }; return c0 }()
	if (c1 == nil) {
		return alSym("legacy")
	} else {
		return c1
	}
}

// Layout of the own signature of `fn` (an AIR function: parameters and results; an RA `ra-mfn`: its entry-block
// parameters and function attributes from slot 6) under `target`, read by entry, return and RA-preference consumers;
// nil without a function or target.
func xaAirIntFnLayout(fn any, target any) any {
	if (!vecp(target)) {
		return nil
	} else if (pairp(fn) && alEq(alHead(fn), alSym("air-fn"))) {
		return xaAirIntArgLayout(
			target,
			xaAirIntFnConv(xaAirFnAttrs(fn)),
			reverse(xaAirIntParamTypes(xaAirFnParams(fn), nil)),
			xaAirFnRets(fn),
		)
	} else if (vecp(fn) && (alLen(fn) > 3) && alEq(alVecRef(fn, 0), alSym("ra-mfn"))) {
		blks := alVecRef(fn, 3)
		preps := func() any { if (alLen(blks) > 0) { return reverse(xaAirIntMfnParamReps(alVecRef(fn, 2), alVecRef(alVecRef(blks, 0), 3), nil)) }; return nil }()
		attrs := func() any { if (alLen(fn) > 6) { return alVecRef(fn, 6) }; return nil }()
		conv := xaAirIntFnConv(attrs)
		return xaAirIntArgLayout(target, conv, preps, nil)
	} else {
		return nil
	}
}

// Layout a block terminator `tm` (op `tm-op`) passes its operands under: the function's own layout `fn-lay` for `ret`,
// the call layout for `tailcall` / `tailcall.u`, else nil (today's convention).
func xaAirIntTermLayout(tm any, tmOp any, fnLay any, target any) any {
	if alEqual(tmOp, "ret") {
		return fnLay
	} else if (alEqual(tmOp, "tailcall") || alEqual(tmOp, "tailcall.u")) {
		return xaAirIntCallLayout(tm, target)
	} else {
		return nil
	}
}

// Format ordered `(POS REP CLASS LOC)` rows for parameter or result vector `svec` and rep list `reps`.
func xaAirDualDescRows(reps any, svec any, pos any, acc any) any {
	if ((reps == nil) || (pos >= alLen(svec))) {
		return reverse(acc)
	} else {
		slot := alVecRef(svec, pos)
		cls := alHead(slot)
		loc := func() any {
			if alEq(cls, alSym("extra")) {
				return []any{nth(1, slot), nth(2, slot)}
			} else if pairp(alTail(slot)) {
				return nth(1, slot)
			} else {
				return nil
			}
		}()
		return xaAirDualDescRows(
			alTail(reps),
			svec,
			alWrap((pos + 1)),
			alCons([]any{pos, alStr(alHead(reps)), cls, loc}, acc),
		)
	}
}

// Stage-0 32-bit FNV-1a hash of string `s` starting from seed `h` (used for deterministic 16-hex worker-sym aliases).
func xaAirDualFnv32(s any, i any, n any, h any) any {
	if (i >= n) {
		return h
	} else {
		return xaAirDualFnv32(s, alWrap((i + 1)), n, (((h ^ alAt(s, i)) * 16777619) & 4294967295))
	}
}

// Format unsigned 32-bit integer `v` as 8 lowercase hex characters.
func xaAirDualHex8(v any, i any, acc any) any {
	if (i >= 8) {
		return acc
	} else {
		d := (alShr(v, alWrap((alWrap((7 - i)) * 4))) & 15)
		ch := alSub("0123456789abcdef", d, alWrap((d + 1)))
		return xaAirDualHex8(v, alWrap((i + 1)), alCat(acc, ch))
	}
}

// Extract `(dropped-guards ...)` list recorded by `xa-air-l-worker-drop-guards` on `attrs`, or nil if none.
func xaAirDualDroppedGuards(attrs any) any {
	if (!pairp(attrs)) {
		return nil
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), "dropped-guards")) {
		return alTail(alHead(attrs))
	} else {
		return xaAirDualDroppedGuards(alTail(attrs))
	}
}

// Extract explicit `(worker-sym "...")` attribute from `attrs`, or nil.
func xaAirDualAttrWsym(attrs any) any {
	if (!pairp(attrs)) {
		return nil
	} else if (pairp(alHead(attrs)) &&
		pairp(alTail(alHead(attrs))) &&
		alEqual(alStr(alHead(alHead(attrs))), "worker-sym") &&
		stringp(nth(1, alHead(attrs)))) {
		return nth(1, alHead(attrs))
	} else {
		return xaAirDualAttrWsym(alTail(attrs))
	}
}

// Derive hidden global worker alias `__air_w_<h16>_<name>` from worker function `fn`, target `tgt`, reps and dropped
// guard set (uses explicit `(worker-sym ...)` attr when already attached).
func xaAirDualWorkerSym(fn any, target any, preps any, rreps any, dropped any) any {
	ex := xaAirDualAttrWsym(xaAirFnAttrs(fn))
	if stringp(ex) {
		return ex
	} else {
		nm := xaAirFnName(fn)
		base := func() any {
			if ((alLen(nm) >= 14) &&
				alTruthy(stringEqAt(nm, 0, "__air_lam_")) &&
				alTruthy(stringEqAt(nm, alWrap((alLen(nm) - 4)), "_f64"))) {
				return alSub(nm, 10, alWrap((alLen(nm) - 4)))
			} else {
				return nm
			}
		}()
		tstr := func() any { if (pairp(target) && (xaListLen(target) > 0)) { return alStr(alHead(target)) }; return "x64" }()
		canon := xaStdFormatSexp([]any{tstr, base, preps, rreps, dropped})
		n := alLen(canon)
		h1 := xaAirDualFnv32(canon, 0, n, 2166136261)
		h2 := xaAirDualFnv32(canon, 0, n, 3735928559)
		h16 := alCat(xaAirDualHex8(h1, 0, ""), xaAirDualHex8(h2, 0, ""))
		return alCat("__air_w_", alCat(h16, alCat("_", base)))
	}
}

// Build exact Section 7.4 emitter-produced `(abi-desc "<worker-sym>" (params (POS REP CLASS LOC) ...) (rets ...)
// (dropped-guards (I FACT) ...))` records for finalized internal `"closed-world"` workers of verified `lmod`.
func xaAirDualAbiDescRecords(fns any, target any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		isW := alAnd(
			pairp(fn),
			func() any {
				return alAnd(
					alEq(alHead(fn), alSym("air-fn")),
					func() any {
						return alAnd(
							xaAirVHasAttrP(xaAirFnAttrs(fn), "closed-world"),
							func() any {
								return (alLen(xaAirFnBlocks(fn)) > 0)
							},
						)
					},
				)
			},
		)
		if (!alTruthy(isW)) {
			return xaAirDualAbiDescRecords(alTail(fns), target, acc)
		} else {
			lay := xaAirIntFnLayout(fn, target)
			preps := reverse(xaAirIntParamTypes(xaAirFnParams(fn), nil))
			rreps := xaAirFnRets(fn)
			prows := xaAirDualDescRows(preps, nth(0, lay), 0, nil)
			rrows := xaAirDualDescRows(rreps, nth(1, lay), 0, nil)
			dropped := xaAirDualDroppedGuards(xaAirFnAttrs(fn))
			wsym := xaAirDualWorkerSym(fn, target, preps, rreps, dropped)
			rec := []any{
				alSym("abi-desc"),
				wsym,
				alCons(alSym("params"), prows),
				alCons(alSym("rets"), rrows),
				alCons(alSym("dropped-guards"), dropped),
			}
			return xaAirDualAbiDescRecords(alTail(fns), target, alCons(rec, acc))
		}
	}
}

// Extract the serialized `abi-desc` payload string from an XAO1 text object (XAO7 stays unmodified until W13-Z), or nil.
func xaAirDualAbiDescExtract(xao7P any, obj any) any {
	if ((!stringp(obj)) || alTruthy(xao7P)) {
		return nil
	} else {
		p := stringFind(obj, "\n;; ABI-DESC ", 0)
		if ((p == nil) || (p < 0)) {
			return nil
		} else {
			s := alWrap((p + 13))
			e := stringFind(obj, "\n", s)
			if ((e == nil) || (e < 0)) {
				return alSub(obj, s, alLen(obj))
			} else {
				return alSub(obj, s, e)
			}
		}
	}
}

// XAO object `obj` (XAO1 text or XAO7 bytes per `xao7-p`) of module `cmod` extended with one `(abi-desc ...)` record per
// finalized, verified `"closed-world"` worker of AIR-L module `lmod`; XAO7 is left unmodified until W13-Z adds the named
// section to `xal-xao7-sec-names` so `xal-decode-xao2` / `alien-link` always see valid XAO7 headers.
func xaAirDualAbiDesc(cmod any, lmod any, xao7P any, obj any) any {
	if (alTruthy(xao7P) ||
		(lmod == nil) ||
		(!(pairp(lmod) && alEq(alHead(lmod), alSym("air-mod")))) ||
		(!stringp(obj))) {
		return obj
	} else {
		td := func() any { if (cmod == nil) { return nil }; return xaCmodTargetDesc(cmod) }()
		tgt := func() any { if ((!(td == nil)) && alTruthy(xaTgtA64P(td))) { return xaAirRaTargetA64() }; return xaAirRaTargetForX64Td(td) }()
		recs := xaAirDualAbiDescRecords(xaAirModFuncs(lmod), tgt, nil)
		if (recs == nil) {
			return obj
		} else {
			vok := ((!alTruthy(xaAirErrP(xaAirVerifyMod(lmod)))) && (xaAirW13bVerifyAbiMod(lmod) == nil))
			if (!alTruthy(vok)) {
				return obj
			} else {
				return alCat(obj, alCat("\n;; ABI-DESC ", alCat(xaStdFormatSexp(recs), "\n")))
			}
		}
	}
}

// Safe map lookup returning nil when key `k` is absent from map `m`.
func xaAirW13bMget(m any, k any) any {
	if ((!(m == nil)) && alHas(m, k)) {
		return alGet(m, k)
	} else {
		return nil
	}
}

// True when function `fn` has an attribute that disqualifies closed-world `raw-mv` / `raw-f64-v2` promotion.
func xaAirW13bFnEscAttrP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	return alOr(
		xaAirVHasAttrP(attrs, "entry"),
		func() any {
			return alOr(
				xaAirVHasAttrP(attrs, "ffi-export"),
				func() any {
					return alOr(
						xaAirVHasAttrP(attrs, "prof"),
						func() any {
							return alOr(
								xaAirVHasAttrP(attrs, "prof-id"),
								func() any {
									return alOr(
										xaAirVHasAttrP(attrs, "no-tc"),
										func() any {
											return alOr(xaAirVHasAttrP(attrs, "isr"), func() any { return xaAirVHasAttrP(attrs, "abi-entry") })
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

// Record any symbol operands referencing module functions in a flat operand list `ops` into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
func xaAirW13bEscFlatU(ops any, fm any, esc map[any]any) map[any]any {
	if (ops == nil) {
		return esc
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(op))
			return xaAirW13bEscFlatU(
				alTail(ops),
				fm,
				func() any { if alHas(fm, s) { return alPut(esc, s, true) }; return esc }(),
			)
		} else {
			return xaAirW13bEscFlatU(alTail(ops), fm, esc)
		}
	}
}

// Record any symbol operands referencing module functions in `ops` (including `blk-ref`/`sw-arm` args) into `!map` `esc`.
// local
// !unique: esc: !map, -> !map
func xaAirW13bEscOpsU(ops any, fm any, esc map[any]any) map[any]any {
	if (ops == nil) {
		return esc
	} else {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(op))
			return xaAirW13bEscOpsU(
				alTail(ops),
				fm,
				func() any { if alHas(fm, s) { return alPut(esc, s, true) }; return esc }(),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirW13bEscOpsU(alTail(ops), fm, xaAirW13bEscFlatU(xaAirVOpArg2(op), fm, esc))
		} else if (alEq(tag, alSym("sw-arm")) && alEq(xaAirVOpTag(xaAirVOpArg2(op)), alSym("blk-ref"))) {
			return xaAirW13bEscOpsU(alTail(ops), fm, xaAirW13bEscFlatU(xaAirVOpArg2(xaAirVOpArg2(op)), fm, esc))
		} else {
			return xaAirW13bEscOpsU(alTail(ops), fm, esc)
		}
	}
}

// Fused in-place `!map` module/block/instruction scanner for W13-B (zero per-instruction state-list allocations).
// local
// !unique: esc: !map, nstail: !map, tedges: !map, badMv: !map
func xaAirW13bScanU(funcs any, blks any, b int64, nb int64, insts any, i int64, ni int64, fname any, fm any, esc map[any]any, nstail map[any]any, tedges map[any]any, badMv map[any]any) any {
	if (i < ni) {
		ins := alVecRef(insts, i)
		isv := vecp(ins)
		op0 := func() any { if alTruthy(isv) { return alVecRef(ins, 2) }; return xaAirInstOp(ins) }()
		op := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := func() any { if alTruthy(isv) { return alVecRef(ins, 3) }; return xaAirInstArgs(ins) }()
		isDir := (alEqual(op, "call") || alEqual(op, "call.u"))
		cname := func() any { if (alTruthy(isDir) && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		var esc1 map[any]any = xaAirW13bEscOpsU(
			func() any { if alTruthy(isDir) { return func() any { if pairp(args) { return alTail(args) }; return nil }() }; return args }(),
			fm,
			esc,
		) // !unique
		callee := func() any { if (cname == nil) { return nil }; return alGet(fm, cname) }()
		var esc2 map[any]any = func() any { if ((!(callee == nil)) && (!(xaListLen(alTail(args)) == xaListLen(xaAirFnParams(callee))))) { return alPut(esc1, cname, true) }; return esc1 }() // !unique
		var bad1 map[any]any = func() any {
			if (!(callee == nil)) {
				crets := xaAirFnRets(callee)
				if (pairp(crets) &&
					pairp(alTail(crets)) &&
					(!(alTruthy(xaAirW13bDstsMatchP(
						func() any { if alTruthy(isv) { return alVecRef(ins, 1) }; return xaAirInstDsts(ins) }(),
						crets,
					))))) {
					return alPut(badMv, cname, true)
				} else {
					return badMv
				}
			} else {
				return badMv
			}
		}() // !unique
		return xaAirW13bScanU(
			funcs,
			blks,
			b,
			nb,
			insts,
			alWrap((i + 1)),
			ni,
			fname,
			fm,
			esc2,
			nstail,
			tedges,
			bad1,
		)
	} else if (b < nb) {
		blk := alVecRef(blks, b)
		tm := xaAirBlkTerm(blk)
		top0 := xaAirTermOp(tm)
		top := func() any { if stringp(top0) { return top0 }; return alStr(top0) }()
		targs := xaAirTermArgs(tm)
		isTc := (alEqual(top, "tailcall") || alEqual(top, "tailcall.u"))
		cname := func() any { if (alTruthy(isTc) && pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(targs))) }; return nil }()
		var esc1 map[any]any = xaAirW13bEscOpsU(
			func() any { if alTruthy(isTc) { return func() any { if pairp(targs) { return alTail(targs) }; return nil }() }; return targs }(),
			fm,
			esc,
		) // !unique
		callee := func() any { if (cname == nil) { return nil }; return alGet(fm, cname) }()
		var esc2 map[any]any = func() any { if ((!(callee == nil)) && (!(xaListLen(alTail(targs)) == xaListLen(xaAirFnParams(callee))))) { return alPut(esc1, cname, true) }; return esc1 }() // !unique
		nsP := ((!(cname == nil)) && (!(alEqual(cname, fname))))
		var nst1 map[any]any = func() any { if alTruthy(nsP) { return alPut(nstail, cname, true) }; return nstail }() // !unique
		var ted1 map[any]any = func() any {
			if alTruthy(nsP) {
				return alPut(tedges, fname, alCons(cname, alGet(tedges, fname)))
			} else if (alEqual(top, "tailcall.clo") || alEqual(top, "tailcall.rt")) {
				return alPut(tedges, fname, alCons(alSym("non-direct"), alGet(tedges, fname)))
			} else {
				return tedges
			}
		}() // !unique
		hasCatch := alOr(
			xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler"),
			func() any {
				return (alEqual(top, "h.catch.enter") || alEqual(top, "h.catch-ret"))
			},
		)
		var bad1 map[any]any = func() any { if alTruthy(hasCatch) { return alPut(badMv, fname, true) }; return badMv }() // !unique
		nb1 := alWrap((b + 1))
		if (nb1 < nb) {
			iv := xaAirBlkInsts(alVecRef(blks, nb1))
			return xaAirW13bScanU(funcs, blks, nb1, nb, iv, 0, alLen(iv), fname, fm, esc2, nst1, ted1, bad1)
		} else {
			return xaAirW13bScanU(funcs, blks, nb1, nb, nil, 0, 0, fname, fm, esc2, nst1, ted1, bad1)
		}
	} else if (funcs == nil) {
		return []any{esc, nstail, tedges, badMv}
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		var esc0 map[any]any = func() any { if alTruthy(xaAirW13bFnEscAttrP(fn)) { return alPut(esc, nm, true) }; return esc }() // !unique
		nblks := xaAirFnBlocks(fn)
		nnb := alLen(nblks)
		if (nnb > 0) {
			iv := xaAirBlkInsts(alVecRef(nblks, 0))
			return xaAirW13bScanU(
				alTail(funcs),
				nblks,
				0,
				nnb,
				iv,
				0,
				alLen(iv),
				nm,
				fm,
				esc0,
				nstail,
				tedges,
				badMv,
			)
		} else {
			return xaAirW13bScanU(alTail(funcs), nblks, 0, 0, nil, 0, 0, nm, fm, esc0, nstail, tedges, badMv)
		}
	}
}

// True when destination bindings `dsts` match return rep list `crets` in exact length and type order.
func xaAirW13bDstsMatchP(dsts any, crets any) any {
	if ((dsts == nil) && (crets == nil)) {
		return true
	} else if ((dsts == nil) || (crets == nil)) {
		return nil
	} else if alEqual(alStr(xaAirVDstType(alHead(dsts))), alStr(alHead(crets))) {
		return xaAirW13bDstsMatchP(alTail(dsts), alTail(crets))
	} else {
		return nil
	}
}

// Scan all functions of module `funcs` into `(esc nstail tedges bad-mv)`.
func xaAirW13bScanMod(funcs any, fm any, st any) any {
	e0 := nth(0, st)
	n0 := nth(1, st)
	t0 := nth(2, st)
	b0 := nth(3, st)
	var esc map[any]any = func() any { if (alLen(e0) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(e0), e0, map[any]any{}) }() // !unique
	var nst map[any]any = func() any { if (alLen(n0) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(n0), n0, map[any]any{}) }() // !unique
	var ted map[any]any = func() any { if (alLen(t0) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(t0), t0, map[any]any{}) }() // !unique
	var bad map[any]any = func() any { if (alLen(b0) == 0) { return map[any]any{} }; return xaAirCopyToUmap(mapKeys(b0), b0, map[any]any{}) }() // !unique
	return xaAirW13bScanU(funcs, nil, 0, 0, nil, 0, 0, "", fm, esc, nst, ted, bad)
}

// True when `pname` is used ONLY as the operand of `h.f64.unbox` across all blocks of `fn` (and has >= 1 such use).
func xaAirW13bParamOnlyUnboxP(blks any, b any, nb any, pname any, seen any) any {
	if (b >= nb) {
		return seen
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		r := xaAirW13bInstsOnlyUnboxP(insts, 0, alLen(insts), pname, seen)
		if alEq(r, alSym("bad")) {
			return nil
		} else if alTruthy(xaAirW13bOpsHasVarP(xaAirTermArgs(xaAirBlkTerm(blk)), pname)) {
			return nil
		} else {
			return xaAirW13bParamOnlyUnboxP(blks, alWrap((b + 1)), nb, pname, r)
		}
	}
}

// Helper for xa-air-w13b-param-only-unbox-p over one block's instructions; returns `'bad`, `t`, or `nil`.
func xaAirW13bInstsOnlyUnboxP(insts any, i any, n any, pname any, seen any) any {
	if (i >= n) {
		return seen
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (!(alTruthy(xaAirW13bOpsHasVarP(args, pname)))) {
			return xaAirW13bInstsOnlyUnboxP(insts, alWrap((i + 1)), n, pname, seen)
		} else if (alEqual(op, "h.f64.unbox") &&
			(xaListLen(args) == 1) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(args)), pname)) {
			return xaAirW13bInstsOnlyUnboxP(insts, alWrap((i + 1)), n, pname, true)
		} else {
			return alSym("bad")
		}
	}
}

// True when any flat operand in `ops` references SSA variable `vname`.
func xaAirW13bFlatOpsHasVarP(ops any, vname any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(ops)), vname)) {
		return true
	} else {
		return xaAirW13bFlatOpsHasVarP(alTail(ops), vname)
	}
}

// True when any operand (including `blk-ref` and `sw-arm` arg lists) in `ops` references SSA variable `vname`.
func xaAirW13bOpsHasVarP(ops any, vname any) any {
	if (ops == nil) {
		return nil
	} else {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if (alEq(tag, alSym("var")) && alEqual(xaAirVOpArg1(op), vname)) {
			return true
		} else if (alEq(tag, alSym("blk-ref")) && alTruthy(xaAirW13bFlatOpsHasVarP(xaAirVOpArg2(op), vname))) {
			return true
		} else if (alEq(tag, alSym("sw-arm")) &&
			alEq(xaAirVOpTag(xaAirVOpArg2(op)), alSym("blk-ref")) &&
			alTruthy(xaAirW13bFlatOpsHasVarP(xaAirVOpArg2(xaAirVOpArg2(op)), vname))) {
			return true
		} else {
			return xaAirW13bOpsHasVarP(alTail(ops), vname)
		}
	}
}

// True when entry parameter `p` carries a proven `(kind f64)` fact (so unboxing at callers never traps speculatively).
func xaAirW13bParamF64FactP(p any) any {
	kf := xaAirVGetFact(xaAirVParamFacts(p), "kind")
	return (pairp(kf) && alEqual(alStr(alTail(kf)), "f64"))
}

// Select parameter indices of `fn` to promote from `"val"` to `"f64"` (up to `budget` new f64 params), returning
// `(idx-map . total-f64)` where `idx-map` maps promoted param index -> param name.
func xaAirW13bPickF64Promos(params any, idx any, blks any, nb any, budget any, acc any, cnt any) any {
	if ((params == nil) || (budget <= 0)) {
		return alCons(acc, cnt)
	} else {
		p := alHead(params)
		pnm := xaAirVParamName(p)
		pty := alStr(xaAirVParamType(p))
		if (alEqual(pty, "val") &&
			alTruthy(xaAirW13bParamF64FactP(p)) &&
			alTruthy(xaAirW13bParamOnlyUnboxP(blks, 0, nb, pnm, nil))) {
			return xaAirW13bPickF64Promos(
				alTail(params),
				alWrap((idx + 1)),
				blks,
				nb,
				alWrap((budget - 1)),
				alPut(acc, idx, pnm),
				alWrap((cnt + 1)),
			)
		} else {
			return xaAirW13bPickF64Promos(alTail(params), alWrap((idx + 1)), blks, nb, budget, acc, cnt)
		}
	}
}

// Count GPR (`val`/`i64`) and FP (`f64`) return lanes of `rreps`, returning `(ok ng nf)`.
func xaAirW13bRetCounts(rreps any, ng any, nf any) any {
	if (rreps == nil) {
		return []any{true, ng, nf}
	} else {
		r := alStr(alHead(rreps))
		if (alEqual(r, "val") || alEqual(r, "i64")) {
			return xaAirW13bRetCounts(alTail(rreps), alWrap((ng + 1)), nf)
		} else if alEqual(r, "f64") {
			return xaAirW13bRetCounts(alTail(rreps), ng, alWrap((nf + 1)))
		} else {
			return []any{nil, 0, 0}
		}
	}
}

// True when string `nm` ends with suffix `sfx`.
func xaAirW13bEndsWithP(nm any, sfx any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alAnd(
				(alLen(nm) >= alLen(sfx)),
				func() any {
					return stringEqAt(nm, alWrap((alLen(nm) - alLen(sfx))), sfx)
				},
			)
		},
	)
}

// Closed-world worker kind of `fn`: accepts internal `"closed-world"` workers (set ONLY by `xa-air-w13b-cw-sigs` /
// `xa-air-l-dual-sigs-opts`) and module-internal IPA clones (`ipa-owner`), classifying `'rmv6`/`'rmv`/`'cwv2`/`'dual`/`'ipa`.
func xaAirW13bWorkerKind(fn any) any {
	attrs := xaAirFnAttrs(fn)
	ioa := xaAirVGetAttr(attrs, "ipa-owner")
	io := func() any { if (pairp(ioa) && stringp(alTail(ioa))) { return alTail(ioa) }; return nil }()
	if alTruthy(xaAirVHasAttrP(attrs, "closed-world")) {
		nm := xaAirFnName(fn)
		if alTruthy(xaAirW13bEndsWithP(nm, "_rmv6")) {
			return alSym("rmv6")
		} else if alTruthy(xaAirW13bEndsWithP(nm, "_rmv")) {
			return alSym("rmv")
		} else if alTruthy(xaAirW13bEndsWithP(nm, "_cwv2")) {
			return alSym("cwv2")
		} else if alTruthy(xaAirW13bEndsWithP(nm, "_f64")) {
			return alSym("dual")
		} else {
			return alSym("rmv")
		}
	} else if stringp(io) {
		if alTruthy(xaAirW13bEndsWithP(io, "_rmv6")) {
			return alSym("rmv6")
		} else if alTruthy(xaAirW13bEndsWithP(io, "_rmv")) {
			return alSym("rmv")
		} else {
			return alSym("ipa")
		}
	} else {
		return nil
	}
}

// True when fact list `facts` contains a `(fix)` or fixnum-range `(range lo hi)` proof.
func xaAirW13bFactsFixP(facts any) any {
	if (!pairp(facts)) {
		return nil
	} else if (pairp(alHead(facts)) &&
		(alEqual(alStr(alHead(alHead(facts))), "fix") ||
			(alEqual(alStr(alHead(alHead(facts))), "range") &&
				pairp(alTail(alHead(facts))) &&
				pairp(alTail(alTail(alHead(facts)))) &&
				numberp(nth(1, alHead(facts))) &&
				numberp(nth(2, alHead(facts))) &&
				(nth(1, alHead(facts)) >= -1152921504606846976) &&
				(nth(2, alHead(facts)) <= 1152921504606846975)))) {
		return true
	} else {
		return xaAirW13bFactsFixP(alTail(facts))
	}
}

// True when AIR op `op` produces a proven fixed-width `i64` representation.
func xaAirW13bI64OpP(op any) any {
	return alOr(
		alAnd((alLen(op) >= 2), func() any { return stringEqAt(op, 0, "l.") }),
		func() any {
			return (alEqual(op, "h.fix.unbox") || alEqual(op, "h.i64.unbox"))
		},
	)
}

// Collect proven `i64` SSA variable names across function `fn` (typed `i64` params, `fix`/`range` facts, or `l.*` ops).
func xaAirW13bProvenI64Set(fn any) any {
	m0 := xaAirW13bProvenI64Params(xaAirFnParams(fn), map[any]any{})
	blks := xaAirFnBlocks(fn)
	return xaAirW13bProvenI64Blks(blks, 0, alLen(blks), m0)
}

// Seed proven `i64` set from typed `i64` function parameters.
func xaAirW13bProvenI64Params(ps any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		p := alHead(ps)
		ty := alStr(xaAirVParamType(p))
		return xaAirW13bProvenI64Params(
			alTail(ps),
			func() any { if alEqual(ty, "i64") { return alPut(acc, xaAirVParamName(p), true) }; return acc }(),
		)
	}
}

// Scan blocks of `fn` to record proven `i64` SSA defs.
func xaAirW13bProvenI64Blks(blks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blks, b)
		acc1 := xaAirW13bProvenI64Params(xaAirBlkParams(blk), acc)
		insts := xaAirBlkInsts(blk)
		return xaAirW13bProvenI64Blks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirW13bProvenI64Insts(insts, 0, alLen(insts), acc1),
		)
	}
}

// Scan one block's instructions for proven `i64` defs (`fix`/`range` fact or fixed-width `l.*` op).
func xaAirW13bProvenI64Insts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		ok := alOr(xaAirW13bI64OpP(op), func() any { return xaAirW13bFactsFixP(xaAirInstFacts(ins)) })
		return xaAirW13bProvenI64Insts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (alTruthy(ok) && pairp(dsts) && alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64")) { return alPut(acc, xaAirVDstName(alHead(dsts)), true) }; return acc }(),
		)
	}
}

// True when every `ret` in `fn` has proven representations for all `"i64"` lanes (Section 6.1).
func xaAirW13bRetLanesProvenP(fn any, rreps any) any {
	pi64 := xaAirW13bProvenI64Set(fn)
	blks := xaAirFnBlocks(fn)
	return xaAirW13bRetBlksProvenP(blks, 0, alLen(blks), rreps, pi64)
}

// Check every `ret` terminator in `blks` against `rreps` and proven-`i64` set `pi64`.
func xaAirW13bRetBlksProvenP(blks any, b any, nb any, rreps any, pi64 any) any {
	if (b >= nb) {
		return true
	} else {
		tm := xaAirBlkTerm(alVecRef(blks, b))
		top := alStr(xaAirTermOp(tm))
		if (alEqual(top, "ret") && (!(alTruthy(xaAirW13bRetOpsProvenP(xaAirTermArgs(tm), rreps, pi64))))) {
			return nil
		} else {
			return xaAirW13bRetBlksProvenP(blks, alWrap((b + 1)), nb, rreps, pi64)
		}
	}
}

// Check that each `"i64"` operand in `ops` is an integer immediate or in `pi64`.
func xaAirW13bRetOpsProvenP(ops any, rreps any, pi64 any) any {
	if ((ops == nil) && (rreps == nil)) {
		return true
	} else if ((ops == nil) || (rreps == nil)) {
		return nil
	} else if alEqual(alStr(alHead(rreps)), "i64") {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if (alEq(tag, alSym("imm-i")) || (alEq(tag, alSym("var")) && alHas(pi64, xaAirVOpArg1(op)))) {
			return xaAirW13bRetOpsProvenP(alTail(ops), alTail(rreps), pi64)
		} else {
			return nil
		}
	} else {
		return xaAirW13bRetOpsProvenP(alTail(ops), alTail(rreps), pi64)
	}
}

// Build initial `v2-set` (`nm -> promo-idx-map` or `t`) and `rmv-set` (`nm -> rreps`) across `funcs`.
// Strictly enforces Section 6.1: only closed-world `def-` workers (`_rmv`, `_rmv6`, `_cwv2`) and dual-entry `_f64`
// workers (for `raw-f64-v2` only) are eligible; `closed` is required for `nf64 > 8`; `i64` lanes require proof;
// `fp-lim` is target-aware via `xa-be-x64-raw-mv-fp-limit`.
func xaAirW13bClassifyFns(funcs any, esc any, nstail any, badMv any, v2m any, rmvm any) any {
	if (funcs == nil) {
		return alCons(v2m, rmvm)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		wk := xaAirW13bWorkerKind(fn)
		params := xaAirFnParams(fn)
		preps := reverse(xaAirIntParamTypes(params, nil))
		rreps := xaAirFnRets(fn)
		nf64 := xaAirLDualCountF64(preps, 0)
		noSimd := (!alTruthy(xaAirIntHasSimdP(preps)))
		closed := ((!(wk == nil)) && (!(alHas(esc, nm))))
		win64P := alEq(wk, alSym("rmv6"))
		v2Entry := func() any {
			if ((!alTruthy(closed)) || alTruthy(win64P) || (!alTruthy(noSimd))) {
				return nil
			} else if (nf64 > 8) {
				return true
			} else if ((nf64 == 8) && (!(alEq(wk, alSym("ipa"))))) {
				blks := xaAirFnBlocks(fn)
				cap_2 := func() any { if alHas(nstail, nm) { return 15 }; return 32 }()
				pr := xaAirW13bPickF64Promos(params, 0, blks, alLen(blks), alWrap((cap_2 - 8)), map[any]any{}, 0)
				if (alTail(pr) > 0) {
					return alHead(pr)
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		rc := xaAirW13bRetCounts(rreps, 0, 0)
		k := xaListLen(rreps)
		fpLim := xaBeX64RawMvFpLimit(win64P)
		rmvOk := alAnd(
			closed,
			func() any {
				return alAnd(
					(alEq(wk, alSym("rmv")) || alEq(wk, alSym("rmv6"))),
					func() any {
						return alAnd(
							(!(alHas(badMv, nm))),
							func() any {
								return alAnd(
									(k >= 2),
									func() any {
										return alAnd(
											(k <= 8),
											func() any {
												return alAnd(
													nth(0, rc),
													func() any {
														return alAnd(
															(nth(1, rc) <= 4),
															func() any {
																return alAnd((nth(2, rc) <= fpLim), func() any { return xaAirW13bRetLanesProvenP(fn, rreps) })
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
		return xaAirW13bClassifyFns(
			alTail(funcs),
			esc,
			nstail,
			badMv,
			func() any { if (v2Entry == nil) { return v2m }; return alPut(v2m, nm, v2Entry) }(),
			func() any { if alTruthy(rmvOk) { return alPut(rmvm, nm, rreps) }; return rmvm }(),
		)
	}
}

// Greatest fixpoint for `raw-mv` tail-edge consistency: demote any function whose tail callee or tail caller is not
// `raw-mv` with the exact same return rep vector.
func xaAirW13bRmvFix(rmvm any, tedges any, fuel any) any {
	if ((fuel <= 0) || (alLen(rmvm) == 0)) {
		return rmvm
	} else {
		r := xaAirW13bRmvPass(mapKeys(tedges), rmvm, tedges, rmvm, nil)
		if alTruthy(alTail(r)) {
			return xaAirW13bRmvFix(alHead(r), tedges, alWrap((fuel - 1)))
		} else {
			return alHead(r)
		}
	}
}

// One pass of xa-air-w13b-rmv-fix over tail-edge callers `ks`.
func xaAirW13bRmvPass(ks any, rmv0 any, tedges any, rmvm any, chg any) any {
	if (ks == nil) {
		return alCons(rmvm, chg)
	} else {
		caller := alHead(ks)
		callees := alGet(tedges, caller)
		r := xaAirW13bRmvCheckEdges(caller, callees, rmvm, chg)
		return xaAirW13bRmvPass(alTail(ks), rmv0, tedges, alHead(r), alTail(r))
	}
}

// Check all tailcall callees of `caller` against `rmvm`, demoting mismatched caller or callee.
func xaAirW13bRmvCheckEdges(caller any, callees any, rmvm any, chg any) any {
	if (callees == nil) {
		return alCons(rmvm, chg)
	} else {
		callee := alHead(callees)
		cIn := alHas(rmvm, caller)
		gIn := (stringp(callee) && alHas(rmvm, callee))
		matchP := alAnd(
			cIn,
			func() any {
				return alAnd(gIn, func() any { return alEqual(alGet(rmvm, caller), alGet(rmvm, callee)) })
			},
		)
		if ((!alTruthy(cIn)) && (!alTruthy(gIn))) {
			return xaAirW13bRmvCheckEdges(caller, alTail(callees), rmvm, chg)
		} else if alTruthy(matchP) {
			return xaAirW13bRmvCheckEdges(caller, alTail(callees), rmvm, chg)
		} else {
			m1 := func() any { if alTruthy(cIn) { return alDel(rmvm, caller) }; return rmvm }()
			m2 := func() any { if alTruthy(gIn) { return alDel(m1, callee) }; return m1 }()
			return xaAirW13bRmvCheckEdges(caller, alTail(callees), m2, true)
		}
	}
}

// Replace promoted `"val"` param types with `"f64"` in param list `params` according to index map `pm`.
func xaAirW13bRewriteParams(params any, idx any, pm any, acc any) any {
	if (params == nil) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xaAirW13bRewriteParams(
			alTail(params),
			alWrap((idx + 1)),
			pm,
			alCons(func() any { if alHas(pm, idx) { return []any{xaAirVParamName(p), "f64"} }; return p }(), acc),
		)
	}
}

// Substitute SSA var names in a flat operand list `ops` using string map `sub`.
func xaAirW13bSubstFlatOps(ops any, sub any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		return xaAirW13bSubstFlatOps(
			alTail(ops),
			sub,
			alCons(func() any { if (alEq(xaAirVOpTag(op), alSym("var")) && alHas(sub, xaAirVOpArg1(op))) { return []any{alSym("var"), alGet(sub, xaAirVOpArg1(op))} }; return op }(), acc),
		)
	}
}

// Substitute SSA var names in operand list `ops` (including `blk-ref` and `sw-arm` arg lists) using string map `sub`.
func xaAirW13bSubstOps(ops any, sub any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		tag := xaAirVOpTag(op)
		if (alEq(tag, alSym("var")) && alHas(sub, xaAirVOpArg1(op))) {
			return xaAirW13bSubstOps(
				alTail(ops),
				sub,
				alCons([]any{alSym("var"), alGet(sub, xaAirVOpArg1(op))}, acc),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirW13bSubstOps(
				alTail(ops),
				sub,
				alCons([]any{alSym("blk-ref"), xaAirVOpArg1(op), xaAirW13bSubstFlatOps(xaAirVOpArg2(op), sub, nil)}, acc),
			)
		} else if (alEq(tag, alSym("sw-arm")) && alEq(xaAirVOpTag(xaAirVOpArg2(op)), alSym("blk-ref"))) {
			br := xaAirVOpArg2(op)
			return xaAirW13bSubstOps(
				alTail(ops),
				sub,
				alCons([]any{
					alSym("sw-arm"),
					xaAirVOpArg1(op),
					[]any{alSym("blk-ref"), xaAirVOpArg1(br), xaAirW13bSubstFlatOps(xaAirVOpArg2(br), sub, nil)},
				}, acc),
			)
		} else {
			return xaAirW13bSubstOps(alTail(ops), sub, alCons(op, acc))
		}
	}
}

// Build a name set of promoted parameters from index map `pm` (`idx -> pnm`).
func xaAirW13bPromoNameSet(ks any, pm any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirW13bPromoNameSet(alTail(ks), pm, alPut(acc, alGet(pm, alHead(ks)), true))
	}
}

// Collect `unbox-dst -> param-name` substitution map for promoted parameters in `blks`.
func xaAirW13bCollectUnboxSub(blks any, b any, nb any, pset any, sub any) any {
	if (b >= nb) {
		return sub
	} else {
		insts := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirW13bCollectUnboxSub(
			blks,
			alWrap((b + 1)),
			nb,
			pset,
			xaAirW13bCollectUnboxInsts(insts, 0, alLen(insts), pset, sub),
		)
	}
}

// Helper for xa-air-w13b-collect-unbox-sub over one block's instructions.
func xaAirW13bCollectUnboxInsts(insts any, i any, n any, pset any, sub any) any {
	if (i >= n) {
		return sub
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		if (alEqual(op, "h.f64.unbox") &&
			(xaListLen(args) == 1) &&
			pairp(dsts) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alHas(pset, xaAirVOpArg1(alHead(args)))) {
			return xaAirW13bCollectUnboxInsts(
				insts,
				alWrap((i + 1)),
				n,
				pset,
				alPut(sub, xaAirVDstName(alHead(dsts)), xaAirVOpArg1(alHead(args))),
			)
		} else {
			return xaAirW13bCollectUnboxInsts(insts, alWrap((i + 1)), n, pset, sub)
		}
	}
}

// Update or add an attribute `(k v)` in attribute list `attrs`.
func xaAirW13bPutAttr(attrs any, k any, v any, acc any) any {
	if (attrs == nil) {
		return reverse(alCons([]any{k, v}, acc))
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), k)) {
		return xaAppendFast(reverse(acc), alCons([]any{k, v}, alTail(attrs)))
	} else {
		return xaAirW13bPutAttr(alTail(attrs), k, v, alCons(alHead(attrs), acc))
	}
}

// Drop any attribute `(k ...)` from attribute list `attrs`.
func xaAirW13bDropAttr(attrs any, k any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if (pairp(alHead(attrs)) && alEqual(alStr(alHead(alHead(attrs))), k)) {
		return xaAirW13bDropAttr(alTail(attrs), k, acc)
	} else {
		return xaAirW13bDropAttr(alTail(attrs), k, alCons(alHead(attrs), acc))
	}
}

// Drop bare symbol/string flag `flag` from function attributes `attrs`.
func xaAirW13bDropFlag(attrs any, flag any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if ((!pairp(alHead(attrs))) && alEqual(alStr(alHead(attrs)), flag)) {
		return xaAirW13bDropFlag(alTail(attrs), flag, acc)
	} else {
		return xaAirW13bDropFlag(alTail(attrs), flag, alCons(alHead(attrs), acc))
	}
}

// True when any function in `funcs` already carries `raw-f64-v2` or `raw-mv` (so a demotion round must strip stale tags).
func xaAirW13bAnyTaggedP(funcs any) any {
	if (funcs == nil) {
		return nil
	} else if alTruthy(func() any {
		attrs := xaAirFnAttrs(alHead(funcs))
		return alOr(xaAirVHasAttrP(attrs, "raw-f64-v2"), func() any { return xaAirVHasAttrP(attrs, "raw-mv") })
	}()) {
		return true
	} else {
		return xaAirW13bAnyTaggedP(alTail(funcs))
	}
}

// Add bare symbol/string flag `flag` to function attributes `attrs` if not already present.
func xaAirW13bAddFlag(attrs any, flag any) any {
	if alTruthy(xaAirVHasAttrP(attrs, flag)) {
		return attrs
	} else {
		return alCons(flag, attrs)
	}
}

// Verify call-vs-callee `(attr abi ...)` consistency across an AIR-L module `lmod`, returning nil or an error string.
func xaAirW13bVerifyAbiMod(lmod any) any {
	if (!(pairp(lmod) && alEq(alHead(lmod), alSym("air-mod")))) {
		return nil
	} else {
		fns := xaAirModFuncs(lmod)
		fm := xaAirSroaFnMap(fns, map[any]any{})
		return xaAirW13bVerifyAbiFns(fns, fm)
	}
}

// Check every function in `fns` for call-vs-callee `(attr abi ...)` agreement against `fm`.
func xaAirW13bVerifyAbiFns(fns any, fm any) any {
	if (fns == nil) {
		return nil
	} else {
		fn := alHead(fns)
		blks0 := xaAirFnBlocks(fn)
		blks := func() any {
			if vecp(blks0) {
				return blks0
			} else if pairp(blks0) {
				return xaAirListToVec(blks0)
			} else {
				return []any{}
			}
		}()
		err := xaAirW13bVerifyAbiBlks(blks, 0, alLen(blks), fm)
		if (!(err == nil)) {
			return err
		} else {
			return xaAirW13bVerifyAbiFns(alTail(fns), fm)
		}
	}
}

// Check all blocks of one function for `(attr abi ...)` agreement.
func xaAirW13bVerifyAbiBlks(blks any, b any, nb any, fm any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		insts0 := xaAirBlkInsts(blk)
		insts := func() any {
			if vecp(insts0) {
				return insts0
			} else if pairp(insts0) {
				return xaAirListToVec(insts0)
			} else {
				return []any{}
			}
		}()
		e1 := xaAirW13bVerifyAbiInsts(insts, 0, alLen(insts), fm)
		if (!(e1 == nil)) {
			return e1
		} else {
			tm := xaAirBlkTerm(blk)
			top := func() any { if (!(tm == nil)) { return alStr(xaAirTermOp(tm)) }; return "" }()
			e2 := func() any { if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) { return xaAirW13bVerifyAbiSite(tm, xaAirTermArgs(tm), nil, fm) }; return nil }()
			if (!(e2 == nil)) {
				return e2
			} else {
				return xaAirW13bVerifyAbiBlks(blks, alWrap((b + 1)), nb, fm)
			}
		}
	}
}

// Check all instructions of one block for `(attr abi ...)` agreement.
func xaAirW13bVerifyAbiInsts(insts any, i any, n any, fm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		e := func() any { if (alEqual(op, "call") || alEqual(op, "call.u")) { return xaAirW13bVerifyAbiSite(ins, xaAirInstArgs(ins), xaAirInstDsts(ins), fm) }; return nil }()
		if (!(e == nil)) {
			return e
		} else {
			return xaAirW13bVerifyAbiInsts(insts, alWrap((i + 1)), n, fm)
		}
	}
}

// True when string/symbol rep lists `a` and `b` have identical lengths and element names.
func xaAirW13bRepsEqP(a any, b any) any {
	if ((a == nil) && (b == nil)) {
		return true
	} else if ((a == nil) || (b == nil)) {
		return nil
	} else if alEqual(alStr(alHead(a)), alStr(alHead(b))) {
		return xaAirW13bRepsEqP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// Verify one call or tailcall site `site` against its in-module callee's header in `fm`.
func xaAirW13bVerifyAbiSite(site any, args any, dsts any, fm any) any {
	if (!(pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))) {
		return nil
	} else {
		cname := alStr(xaAirVOpArg1(alHead(args)))
		if (!(alHas(fm, cname))) {
			return nil
		} else {
			callee := alGet(fm, cname)
			fconv := xaAirIntFnConv(xaAirFnAttrs(callee))
			needP := (!(alEq(fconv, alSym("legacy"))))
			abi := xaAirIntAbiAttr(site)
			if (alTruthy(needP) && (abi == nil)) {
				return alCat("missing (abi ...) clause on call to ", cname)
			} else if ((!alTruthy(needP)) && (!(abi == nil))) {
				return alCat("unexpected (abi ...) clause on call to legacy callee ", cname)
			} else if (abi == nil) {
				return nil
			} else if (!(pairp(abi) &&
				pairp(alTail(abi)) &&
				pairp(alTail(alTail(abi))) &&
				(alTail(alTail(alTail(abi))) == nil) &&
				pairp(nth(1, abi)) &&
				alEq(alHead(nth(1, abi)), alSym("params")) &&
				pairp(nth(2, abi)) &&
				alEq(alHead(nth(2, abi)), alSym("rets")))) {
				return alCat("malformed (abi ...) clause on call to ", cname)
			} else {
				cV2 := xaAirIntConvHasP(nth(0, abi), "raw-f64-v2")
				cRmv := xaAirIntConvHasP(nth(0, abi), "raw-mv")
				fV2 := xaAirIntConvHasP(fconv, "raw-f64-v2")
				fRmv := xaAirIntConvHasP(fconv, "raw-mv")
				cpreps := reverse(xaAirIntParamTypes(xaAirFnParams(callee), nil))
				crreps := xaAirFnRets(callee)
				if ((!(alEq(cV2, fV2))) || (!(alEq(cRmv, fRmv)))) {
					return alCat("CONVS mismatch on call to ", cname)
				} else if (!(alTruthy(xaAirW13bRepsEqP(alTail(nth(1, abi)), cpreps)))) {
					return alCat("(abi ...) param reps mismatch on call to ", cname)
				} else if (!(alTruthy(xaAirW13bRepsEqP(alTail(nth(2, abi)), crreps)))) {
					return alCat("(abi ...) ret reps mismatch on call to ", cname)
				} else if (alTruthy(fRmv) && (!(dsts == nil)) && (!(alTruthy(xaAirW13bDstsMatchP(dsts, crreps))))) {
					return alCat("raw-mv destination reps mismatch on call to ", cname)
				} else {
					return nil
				}
			}
		}
	}
}

// Allocate a fresh `__w13b_u_<n>` SSA name absent from `vt`, returning `(name . next-uid)`.
func xaAirW13bFreshUnbox(vt any, uid any) any {
	nm := alCat("__w13b_u_", alStr(uid))
	if ((!(vt == nil)) && alHas(vt, nm)) {
		return xaAirW13bFreshUnbox(vt, alWrap((uid + 1)))
	} else {
		return alCons(nm, alWrap((uid + 1)))
	}
}

// Unbox promoted call arguments `cargs` at positions in index map `pm`, returning `(pre-insts-rev new-cargs next-uid)`.
// Variables in `pset` were promoted to `"f64"` in this pass and are already unboxed even though `vt` predates promotion.
func xaAirW13bUnboxCallArgs(cargs any, idx any, pm any, pset any, vt any, uid any, pre any, acc any) any {
	if (cargs == nil) {
		return []any{pre, reverse(acc), uid}
	} else {
		arg := alHead(cargs)
		if (!(alHas(pm, idx))) {
			return xaAirW13bUnboxCallArgs(
				alTail(cargs),
				alWrap((idx + 1)),
				pm,
				pset,
				vt,
				uid,
				pre,
				alCons(arg, acc),
			)
		} else {
			alreadyF64 := (alEqual(alStr(xaAirVOpType(arg, vt)), "f64") ||
				(alEq(xaAirVOpTag(arg), alSym("var")) && alHas(pset, xaAirVOpArg1(arg))))
			if alTruthy(alreadyF64) {
				return xaAirW13bUnboxCallArgs(
					alTail(cargs),
					alWrap((idx + 1)),
					pm,
					pset,
					vt,
					uid,
					pre,
					alCons(arg, acc),
				)
			} else {
				fr := xaAirW13bFreshUnbox(vt, uid)
				unm := alHead(fr)
				uins := xaAirMkInst([]any{[]any{unm, "f64"}}, "h.f64.unbox", []any{arg}, nil, nil, nil)
				return xaAirW13bUnboxCallArgs(
					alTail(cargs),
					alWrap((idx + 1)),
					pm,
					pset,
					vt,
					alTail(fr),
					alCons(uins, pre),
					alCons([]any{alSym("var"), unm}, acc),
				)
			}
		}
	}
}

// Rewrite one block's instructions: drop promoted-param unboxes, substitute `sub`, unbox promoted call args, and
// attach (or clear stale) `(attr abi ...)` on direct calls targeting `abi-m` callees.
func xaAirW13bRwInsts(insts any, i any, n any, pset any, sub any, promoM any, abiM any, vt any, uid any, acc any) any {
	if (i >= n) {
		return alCons(xaAirListToVec(reverse(acc)), uid)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args0 := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		if (alEqual(op, "h.f64.unbox") &&
			(xaListLen(args0) == 1) &&
			alEq(xaAirVOpTag(alHead(args0)), alSym("var")) &&
			alHas(pset, xaAirVOpArg1(alHead(args0)))) {
			return xaAirW13bRwInsts(insts, alWrap((i + 1)), n, pset, sub, promoM, abiM, vt, uid, acc)
		} else {
			args1 := func() any { if (alLen(sub) == 0) { return args0 }; return xaAirW13bSubstOps(args0, sub, nil) }()
			isCall := (alEqual(op, "call") || alEqual(op, "call.u"))
			cname := func() any { if (alTruthy(isCall) && pairp(args1) && alEq(xaAirVOpTag(alHead(args1)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args1))) }; return nil }()
			pm := func() any { if (cname == nil) { return nil }; return xaAirW13bMget(promoM, cname) }()
			abiv := func() any { if (cname == nil) { return nil }; return xaAirW13bMget(abiM, cname) }()
			ur := func() any { if ((!(pm == nil)) && (!(alEq(pm, true)))) { return xaAirW13bUnboxCallArgs(alTail(args1), 0, pm, pset, vt, uid, nil, nil) }; return []any{nil, func() any { if pairp(args1) { return alTail(args1) }; return nil }(), uid} }()
			args2 := func() any { if ((!(pm == nil)) && (!(alEq(pm, true)))) { return alCons(alHead(args1), nth(1, ur)) }; return args1 }()
			attrs0 := xaAirInstAttrs(ins)
			attrs1 := func() any {
				if (!(abiv == nil)) {
					return xaAirW13bPutAttr(attrs0, "abi", abiv, nil)
				} else if (alTruthy(isCall) && (!(xaAirVGetAttr(attrs0, "abi") == nil))) {
					return xaAirW13bDropAttr(attrs0, "abi", nil)
				} else {
					return attrs0
				}
			}()
			nins := xaAirMkInst(dsts, xaAirInstOp(ins), args2, xaAirInstFacts(ins), xaAirInstSrc(ins), attrs1)
			acc1 := func() any { if (nth(0, ur) == nil) { return acc }; return xaAppendFast(nth(0, ur), acc) }()
			return xaAirW13bRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				pset,
				sub,
				promoM,
				abiM,
				vt,
				nth(2, ur),
				alCons(nins, acc1),
			)
		}
	}
}

// Convert vector `v` from index `i` to `n` into a list.
func xaAirW13bVecToList(v any, i any, n any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		return xaAirW13bVecToList(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), acc))
	}
}

// Rewrite all blocks of function `fn` for W13-B promotion and `(attr abi ...)` call tagging.
func xaAirW13bRwBlks(blks any, b any, nb any, pset any, sub any, pmSelf any, promoM any, abiM any, vt any, uid any, acc any) any {
	if (b >= nb) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		bparams := func() any { if ((b == 0) && (!(pmSelf == nil)) && (!(alEq(pmSelf, true)))) { return xaAirW13bRewriteParams(xaAirBlkParams(blk), 0, pmSelf, nil) }; return xaAirBlkParams(blk) }()
		ir := xaAirW13bRwInsts(insts, 0, alLen(insts), pset, sub, promoM, abiM, vt, uid, nil)
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		targs0 := xaAirTermArgs(tm)
		targs1 := func() any { if (alLen(sub) == 0) { return targs0 }; return xaAirW13bSubstOps(targs0, sub, nil) }()
		isTc := (alEqual(top, "tailcall") || alEqual(top, "tailcall.u"))
		cname := func() any { if (alTruthy(isTc) && pairp(targs1) && alEq(xaAirVOpTag(alHead(targs1)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(targs1))) }; return nil }()
		pm := func() any { if (cname == nil) { return nil }; return xaAirW13bMget(promoM, cname) }()
		abiv := func() any { if (cname == nil) { return nil }; return xaAirW13bMget(abiM, cname) }()
		ur := func() any { if ((!(pm == nil)) && (!(alEq(pm, true)))) { return xaAirW13bUnboxCallArgs(alTail(targs1), 0, pm, pset, vt, alTail(ir), nil, nil) }; return []any{nil, func() any { if pairp(targs1) { return alTail(targs1) }; return nil }(), alTail(ir)} }()
		targs2 := func() any { if ((!(pm == nil)) && (!(alEq(pm, true)))) { return alCons(alHead(targs1), nth(1, ur)) }; return targs1 }()
		tattrs0 := xaAirTermAttrs(tm)
		tattrs1 := func() any {
			if (!(abiv == nil)) {
				return xaAirW13bPutAttr(tattrs0, "abi", abiv, nil)
			} else if (alTruthy(isTc) && (!(xaAirVGetAttr(tattrs0, "abi") == nil))) {
				return xaAirW13bDropAttr(tattrs0, "abi", nil)
			} else {
				return tattrs0
			}
		}()
		ntm := xaAirMkTerm(xaAirTermOp(tm), targs2, xaAirTermSrc(tm), tattrs1)
		ninsts := func() any { if (nth(0, ur) == nil) { return alHead(ir) }; return xaAirListToVec(xaAppendFast(xaAirW13bVecToList(alHead(ir), 0, alLen(alHead(ir)), nil), reverse(nth(0, ur)))) }()
		nblk := xaAirMkBlk(xaAirBlkId(blk), xaAirBlkName(blk), bparams, ninsts, ntm, xaAirBlkAttrs(blk))
		return xaAirW13bRwBlks(
			blks,
			alWrap((b + 1)),
			nb,
			pset,
			sub,
			pmSelf,
			promoM,
			abiM,
			vt,
			nth(2, ur),
			alCons(nblk, acc),
		)
	}
}

// Build `abi-m` (`callee-name -> (convs (params ...) (rets ...))`) from finalized `v2m` and `rmvm`.
func xaAirW13bBuildAbiMap(funcs any, v2m any, rmvm any, acc any) any {
	if (funcs == nil) {
		return acc
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		v2e := xaAirW13bMget(v2m, nm)
		rmve := xaAirW13bMget(rmvm, nm)
		if ((v2e == nil) && (rmve == nil)) {
			return xaAirW13bBuildAbiMap(alTail(funcs), v2m, rmvm, acc)
		} else {
			params := func() any { if ((!(v2e == nil)) && (!(alEq(v2e, true)))) { return xaAirW13bRewriteParams(xaAirFnParams(fn), 0, v2e, nil) }; return xaAirFnParams(fn) }()
			preps := reverse(xaAirIntParamTypes(params, nil))
			rreps := xaAirFnRets(fn)
			c0 := func() any { if (rmve == nil) { return nil }; return []any{alSym("raw-mv")} }()
			convs := func() any { if (v2e == nil) { return c0 }; return alCons(alSym("raw-f64-v2"), c0) }()
			abiv := []any{convs, alCons(alSym("params"), preps), alCons(alSym("rets"), rreps)}
			return xaAirW13bBuildAbiMap(alTail(funcs), v2m, rmvm, alPut(acc, nm, abiv))
		}
	}
}

// Rewrite every function in `funcs` with W13-B attributes, promoted f64 params, and call-site `(attr abi ...)` clauses.
func xaAirW13bRwFns(funcs any, v2m any, rmvm any, abiM any, acc any) any {
	if (funcs == nil) {
		return reverse(acc)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		v2e := xaAirW13bMget(v2m, nm)
		rmve := xaAirW13bMget(rmvm, nm)
		blks := xaAirFnBlocks(fn)
		pset := func() any { if ((!(v2e == nil)) && (!(alEq(v2e, true)))) { return xaAirW13bPromoNameSet(mapKeys(v2e), v2e, map[any]any{}) }; return map[any]any{} }()
		sub := func() any { if (alLen(pset) == 0) { return map[any]any{} }; return xaAirW13bCollectUnboxSub(blks, 0, alLen(blks), pset, map[any]any{}) }()
		nblks := xaAirW13bRwBlks(blks, 0, alLen(blks), pset, sub, v2e, v2m, abiM, xaAirFnValtbl(fn), 0, nil)
		nparams := func() any { if ((!(v2e == nil)) && (!(alEq(v2e, true)))) { return xaAirW13bRewriteParams(xaAirFnParams(fn), 0, v2e, nil) }; return xaAirFnParams(fn) }()
		a0 := xaAirFnAttrs(fn)
		a1 := func() any {
			if (!(v2e == nil)) {
				return xaAirW13bAddFlag(a0, "raw-f64-v2")
			} else if alTruthy(xaAirVHasAttrP(a0, "raw-f64-v2")) {
				return xaAirW13bDropFlag(a0, "raw-f64-v2", nil)
			} else {
				return a0
			}
		}()
		a2 := func() any {
			if (!(rmve == nil)) {
				return xaAirW13bAddFlag(xaAirW13bAddFlag(a1, "closed-world"), "raw-mv")
			} else if alTruthy(xaAirVHasAttrP(a1, "raw-mv")) {
				return xaAirW13bDropFlag(a1, "raw-mv", nil)
			} else {
				return a1
			}
		}()
		fn1 := xaAirMkFn(
			nm,
			nparams,
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			nblks,
			xaAirFnValtbl(fn),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			a2,
		)
		fn2 := xaAirOptRebuildFn(fn1, nblks)
		return xaAirW13bRwFns(alTail(funcs), v2m, rmvm, abiM, alCons(fn2, acc))
	}
}

// Module-wide AIR-H W13-B promotion pass: promotes closed-world `>8 f64` (`raw-f64-v2`, Tier 1/Tier 2) and
// direct-only multi-value (`raw-mv`) functions, and attaches `(attr abi ...)` to every direct call targeting them.
func xaAirW13bPromoteMod(funcs any, dataKinds any) any {
	if (funcs == nil) {
		return funcs
	} else {
		fm := xaAirSroaFnMap(funcs, map[any]any{})
		sc := xaAirW13bScanMod(funcs, fm, []any{map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}})
		cl := xaAirW13bClassifyFns(funcs, nth(0, sc), nth(1, sc), nth(3, sc), map[any]any{}, map[any]any{})
		v2m := alHead(cl)
		rmvm := xaAirW13bRmvFix(alTail(cl), nth(2, sc), alWrap((alLen(alTail(cl)) + 2)))
		if ((alLen(v2m) == 0) && (alLen(rmvm) == 0) && (!alTruthy(xaAirW13bAnyTaggedP(funcs)))) {
			return funcs
		} else {
			abiM := xaAirW13bBuildAbiMap(funcs, v2m, rmvm, map[any]any{})
			return xaAirW13bRwFns(funcs, v2m, rmvm, abiM, nil)
		}
	}
}

// Audit one runtime AIR function `fn` for B3 cold-sink eligibility from its actual AIR-L body:
// (1) returns `()` (noreturn error routine), (2) never stores any parameter (or alias) into heap memory via
// `l.store` / `l.store.wb`, (3) never returns a parameter via `ret`.
func xaAirW13bAuditSinkFn(fn any) any {
	if (!(pairp(fn) && alEq(alHead(fn), alSym("air-fn")) && (xaAirFnRets(fn) == nil))) {
		return nil
	} else {
		pnames := xaAirW13bParamNameSet(xaAirFnParams(fn), map[any]any{})
		blks := xaAirFnBlocks(fn)
		return xaAirW13bAuditSinkBlks(blks, 0, alLen(blks), pnames)
	}
}

// Collect parameter names of `params` into a map.
func xaAirW13bParamNameSet(params any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		return xaAirW13bParamNameSet(alTail(params), alPut(acc, alStr(xaAirVParamName(alHead(params))), true))
	}
}

// Check all blocks of a candidate B3 sink AIR function: no heap store of a param/alias, no non-empty `ret`.
func xaAirW13bAuditSinkBlks(blks any, b any, nb any, pset any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := alStr(xaAirTermOp(tm))
		if (alEqual(top, "ret") && pairp(xaAirTermArgs(tm))) {
			return nil
		} else if (!(alTruthy(xaAirW13bAuditSinkInsts(insts, 0, alLen(insts), pset)))) {
			return nil
		} else {
			return xaAirW13bAuditSinkBlks(blks, alWrap((b + 1)), nb, pset)
		}
	}
}

// Check one block's instructions for heap stores of any variable in `pset` (propagating aliases).
func xaAirW13bAuditSinkInsts(insts any, i any, n any, pset any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		isStore := (alEqual(op, "l.store") || alEqual(op, "l.store.wb"))
		valOp := func() any { if (alTruthy(isStore) && pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return nth(alWrap((xaListLen(args) - 1)), args) }; return nil }()
		badStore := ((!(valOp == nil)) &&
			alEq(xaAirVOpTag(valOp), alSym("var")) &&
			alHas(pset, alStr(xaAirVOpArg1(valOp))))
		isAlias := ((alEqual(op, "l.bitcast") || alEqual(op, "l.val.bits") || alEqual(op, "h.refine")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
			alHas(pset, alStr(xaAirVOpArg1(alHead(args)))))
		pset1 := func() any { if (alTruthy(isAlias) && pairp(dsts)) { return alPut(pset, alStr(xaAirVDstName(alHead(dsts))), true) }; return pset }()
		if alTruthy(badStore) {
			return nil
		} else {
			return xaAirW13bAuditSinkInsts(insts, alWrap((i + 1)), n, pset1)
		}
	}
}

// Audit every routine in `sinks` against its real AIR-L body in `rt-fm`, returning list of failing names.
func xaAirW13bAuditSinkList(sinks any, rtFm any, errs any) any {
	if (sinks == nil) {
		return errs
	} else {
		s := alHead(sinks)
		fn := func() any { if alHas(rtFm, s) { return alGet(rtFm, s) }; return nil }()
		return xaAirW13bAuditSinkList(
			alTail(sinks),
			rtFm,
			func() any { if ((!(fn == nil)) && alTruthy(xaAirW13bAuditSinkFn(fn))) { return errs }; return alCons(alCat("b3-sink-air-audit-failed:", s), errs) }(),
		)
	}
}

// SSA variable name of operand `o`, or nil.
// local
func xaAirVsumVar(o any) any {
	if (pairp(o) && alEq(xaAirVOpTag(o), alSym("var"))) {
		return xaAirVOpArg1(o)
	} else {
		return nil
	}
}

// Integer immediate value of operand `o` (non-f64), or nil.
// local
func xaAirVsumImm(o any) any {
	if (pairp(o) &&
		alEq(xaAirVOpTag(o), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(o)) &&
		(!f64p(xaAirVOpArg1(o)))) {
		return xaAirVOpArg1(o)
	} else {
		return nil
	}
}

// `(var . imm)` for commutative `(l.and v k)` / `(l.and k v)` instruction `ins`, else nil.
// local
func xaAirVsumAndVk(ins any) any {
	if (!(alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.and"))) {
		return nil
	} else {
		as := xaAirInstArgs(ins)
		v0 := func() any { if (xaListLen(as) == 2) { return xaAirVsumVar(nth(0, as)) }; return nil }()
		v1 := func() any { if (xaListLen(as) == 2) { return xaAirVsumVar(nth(1, as)) }; return nil }()
		k0 := func() any { if (xaListLen(as) == 2) { return xaAirVsumImm(nth(0, as)) }; return nil }()
		k1 := func() any { if (xaListLen(as) == 2) { return xaAirVsumImm(nth(1, as)) }; return nil }()
		if ((!(v0 == nil)) && (!(k1 == nil))) {
			return alCons(v0, k1)
		} else if ((!(v1 == nil)) && (!(k0 == nil))) {
			return alCons(v1, k0)
		} else {
			return nil
		}
	}
}

// Header subtag (`hdr & 248`) of a heap-object kind string, or -1 for tag-only/unknown kinds.
// local
func xaAirLicmKindSubtag(k any) any {
	if alEqual(k, "f64-vec") {
		return 56
	} else if alEqual(k, "f32-vec") {
		return 88
	} else if alEqual(k, "i64-vec") {
		return 136
	} else if alEqual(k, "i32-vec") {
		return 184
	} else if alEqual(k, "u8-vec") {
		return 248
	} else if alEqual(k, "map") {
		return 168
	} else if alEqual(k, "strbuf") {
		return 208
	} else {
		return -1
	}
}

// True when `c` tests `(l.eq (l.and (l.val.bits vn) 7) want-tag)` (or subtag `(l.load i64 vn' -5) & 248 == want-sub`).
// local
func xaAirLicmGuardProvesP(c any, vn any, wantTag any, wantSub any, blocks any, valtbl any) any {
	site := func() any { if alTruthy(xaAirOptLicmVarP(c)) { return xaAirOptLicmSite(nth(1, c), valtbl, blocks) }; return nil }()
	ins := func() any { if pairp(site) { return nth(1, site) }; return nil }()
	as := func() any { if ((!(ins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.eq")) { return xaAirInstArgs(ins) }; return nil }()
	want := func() any { if (wantSub >= 0) { return wantSub }; return wantTag }()
	x := func() any {
		if (!(xaListLen(as) == 2)) {
			return nil
		} else if alEqual(xaAirVsumImm(nth(1, as)), want) {
			return nth(0, as)
		} else if alEqual(xaAirVsumImm(nth(0, as)), want) {
			return nth(1, as)
		} else {
			return nil
		}
	}()
	asite := func() any { if alTruthy(xaAirOptLicmVarP(x)) { return xaAirOptLicmSite(nth(1, x), valtbl, blocks) }; return nil }()
	ains := func() any { if pairp(asite) { return nth(1, asite) }; return nil }()
	avk := func() any { if (ains == nil) { return nil }; return xaAirVsumAndVk(ains) }()
	ssite := func() any {
		if ((!(avk == nil)) &&
			alEqual(alTail(avk), func() any { if (wantSub >= 0) { return 248 }; return 7 }())) {
			return xaAirOptLicmSite(alHead(avk), valtbl, blocks)
		} else {
			return nil
		}
	}()
	sins := func() any { if pairp(ssite) { return nth(1, ssite) }; return nil }()
	sop := func() any { if (sins == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(sins)) }()
	sas := func() any { if (sins == nil) { return nil }; return xaAirInstArgs(sins) }()
	if (sins == nil) {
		return nil
	} else if (wantSub < 0) {
		return (alEqual(sop, "l.val.bits") && alEqual(xaAirVsumVar(alHead(sas)), vn))
	} else if (alEqual(sop, "l.load") &&
		(xaListLen(sas) == 3) &&
		alEqual(xaAirVsumImm(nth(2, sas)), -5) &&
		(!(xaAirVsumVar(nth(1, sas)) == nil))) {
		lv := xaAirVsumVar(nth(1, sas))
		rs := func() any { if alEqual(lv, vn) { return nil }; return xaAirOptLicmSite(lv, valtbl, blocks) }()
		ri := func() any { if pairp(rs) { return nth(1, rs) }; return nil }()
		return (alEqual(lv, vn) ||
			((!(ri == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirInstOp(ri)), "h.refine") &&
				alEqual(xaAirVsumVar(alHead(xaAirInstArgs(ri))), vn)))
	} else {
		return nil
	}
}

// True when a strict dominator of block `b` proved tag/subtag fact `(want-tag, want-sub)` on `vn` along a sole-pred chain.
// local
func xaAirLicmDomGuardP(vn any, wantTag int64, wantSub int64, b int64, blocks any, blkidx any, predsM any, idom any, valtbl any, n int64) any {
	p := func() any { if (idom == nil) { return nil }; return alGet(idom, b) }()
	tm := func() any { if ((p == nil) || (p == b) || (n <= 0)) { return nil }; return xaAirBlkTerm(alVecRef(blocks, p)) }()
	as := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (tm == nil) {
		return nil
	} else if (alEqual(xaAirOptLicmOpstr(xaAirTermOp(tm)), "br") &&
		(xaListLen(as) == 3) &&
		pairp(nth(1, as)) &&
		alEq(alHead(nth(1, as)), alSym("blk-ref")) &&
		alEqual(alGet(blkidx, nth(1, nth(1, as))), b) &&
		(!(alEqual(alGet(blkidx, nth(1, nth(2, as))), b))) &&
		alEqual(alGet(predsM, b), []any{p}) &&
		alTruthy(xaAirLicmGuardProvesP(nth(0, as), vn, wantTag, wantSub, blocks, valtbl))) {
		return true
	} else {
		return xaAirLicmDomGuardP(
			vn,
			wantTag,
			wantSub,
			p,
			blocks,
			blkidx,
			predsM,
			idom,
			valtbl,
			alWrap((n - 1)),
		)
	}
}

// True when every fact in `need` is proven for preheader variable `vn` at `pre` by its own facts or a strict
// dominating tag/subtag guard (never uses the header-parameter `pre-jump` shortcut).
// local
func xaAirOptLicmFactsProvedAtPreP(need any, vn any, pre any, blocks any, blkidx any, predsM any, idom any, valtbl any) any {
	have := xaAirOptLicmFactsOf(vn, valtbl)
	if alTruthy(xaAirOptLicmFactsSubP(need, have)) {
		return true
	} else if ((idom == nil) || (!numberp(pre))) {
		return nil
	} else {
		return xaAirLicmFactsDomAllP(need, have, vn, pre, blocks, blkidx, predsM, idom, valtbl)
	}
}

// True when every fact in `need` holds for a loop-invariant header parameter's preheader value `vn` at `pre`.
func xaAirOptLicmFactsAtPreP(need any, vn any, pre any, blocks any, blkidx any, predsM any, idom any, valtbl any) any {
	if alTruthy(xaAirOptLicmFactsProvedAtPreP(need, vn, pre, blocks, blkidx, predsM, idom, valtbl)) {
		return true
	} else if ((!(idom == nil)) &&
		numberp(pre) &&
		alTruthy(xaAirOptLicmPreJumpP(pre, blocks)) &&
		(!(alTruthy(xaAirOptLicmTagP(need, "len-of"))))) {
		return true
	} else {
		return nil
	}
}

// Check each fact of `need` against `have` or a strict dominating guard above `pre`.
// local
func xaAirLicmFactsDomAllP(need any, have any, vn any, pre int64, blocks any, blkidx any, predsM any, idom any, valtbl any) any {
	if (need == nil) {
		return true
	} else {
		f := alHead(need)
		ok := func() any {
			if alTruthy(xaAirOptListHasEqP(have, f)) {
				return true
			} else if (alEqual(f, "fix") || alEqual(f, []any{"tag", 0})) {
				return xaAirLicmDomGuardP(vn, 0, -1, pre, blocks, blkidx, predsM, idom, valtbl, 32)
			} else if (pairp(f) && alEqual(alHead(f), "kind") && pairp(alTail(f))) {
				k := nth(1, f)
				if alEqual(k, "string") {
					return xaAirLicmDomGuardP(vn, 2, -1, pre, blocks, blkidx, predsM, idom, valtbl, 32)
				} else {
					st := xaAirLicmKindSubtag(k)
					return alAnd(
						(st >= 0),
						func() any {
							return xaAirLicmDomGuardP(vn, -1, st, pre, blocks, blkidx, predsM, idom, valtbl, 32)
						},
					)
				}
			} else {
				return nil
			}
		}()
		if alTruthy(ok) {
			return xaAirLicmFactsDomAllP(alTail(need), have, vn, pre, blocks, blkidx, predsM, idom, valtbl)
		} else {
			return nil
		}
	}
}

// Proven container kind required by pure read-only vector-sum runtime callee `rtn`, else nil.
// local
func xaAirVsumRtKind(rtn any) any {
	if alEqual(rtn, "rt_b_i64_vec_sum") {
		return "i64-vec"
	} else if alEqual(rtn, "rt_b_i32_vec_sum") {
		return "i32-vec"
	} else if (alEqual(rtn, "rt_b_f64_vec_sum") || alEqual(rtn, "rt_b_f64_vec_sum_u")) {
		return "f64-vec"
	} else if alEqual(rtn, "rt_b_f32_vec_sum") {
		return "f32-vec"
	} else if alEqual(rtn, "rt_b_u8_vec_sum") {
		return "u8-vec"
	} else {
		return nil
	}
}

// True when instruction `ins` is a 1-arg pure vector-sum `call.rt` returning a single value.
// local
func xaAirVsumInstP(ins any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	as := xaAirInstArgs(ins)
	ds := xaAirInstDsts(ins)
	return alAnd(
		alEqual(op, "call.rt"),
		func() any {
			return alAnd(
				(xaListLen(as) == 2),
				func() any {
					return alAnd(
						pairp(ds),
						func() any {
							return alAnd(
								(alTail(ds) == nil),
								func() any {
									return alAnd(
										xaAirOptLicmVarP(nth(1, as)),
										func() any {
											return (!(xaAirVsumRtKind(xaAirVCalleeName(as)) == nil))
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

// Cheap pre-screen: true when any block of `blocks[b..nb)` contains a pure vector-sum `call.rt`.
// local
func xaAirVsumAnyP(blocks []any, b int64, nb int64, i int64) any {
	if (b >= nb) {
		return nil
	} else if (i >= alLen(xaAirBlkInsts(alVecRef(blocks, b)))) {
		return xaAirVsumAnyP(blocks, alWrap((b + 1)), nb, 0)
	} else if alTruthy(xaAirVsumInstP(alVecRef(xaAirBlkInsts(alVecRef(blocks, b)), i))) {
		return true
	} else {
		return xaAirVsumAnyP(blocks, b, nb, alWrap((i + 1)))
	}
}

// True when every instruction in `bids` is read-only (no store/alloc/barrier/write-call; allows `vsum` & `hash_seed`).
// local
func xaAirVsumRoLoopP(bids any, blocks []any) any {
	if (bids == nil) {
		return true
	} else {
		blk := alVecRef(blocks, alHead(bids))
		is := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		ti := func() any { if (tm == nil) { return nil }; return xaAirOpInfo(xaAirOptLicmOpstr(xaAirTermOp(tm))) }()
		return alAnd(
			(!(ti == nil)),
			func() any {
				return alAnd(
					(nth(4, ti) == 0),
					func() any {
						return alAnd(
							xaAirVsumRoInstsP(is, 0, alLen(is)),
							func() any {
								return xaAirVsumRoLoopP(alTail(bids), blocks)
							},
						)
					},
				)
			},
		)
	}
}

// Instruction loop backing `xa-air-vsum-ro-loop-p`.
// local
func xaAirVsumRoInstsP(is []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(is, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		info := xaAirOpInfo(op)
		ok := func() any {
			if alTruthy(xaAirVsumInstP(ins)) {
				return true
			} else if (alEqual(op, "call.rt") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), "rt_w1d_hash_seed")) {
				return true
			} else if ((info == nil) || alTruthy(stringEqAt(op, 0, "call")) || (!((nth(5, info) & 1022) == 0))) {
				return nil
			} else {
				return ((nth(4, info) & 478) == 0)
			}
		}()
		if alTruthy(ok) {
			return xaAirVsumRoInstsP(is, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when every instruction in `is[i..n)` is pure and non-trapping (effect mask 0).
// local
func xaAirVsumPureInstsP(is []any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else if alTruthy(func() any {
		inf := xaAirOpInfo(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(is, i))))
		return ((!(inf == nil)) && (nth(4, inf) == 0) && (nth(5, inf) == 0))
	}()) {
		return xaAirVsumPureInstsP(is, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// First hoistable `vsum` instruction index in `is[i..n)` ahead of any effectful op, else -1.
// local
func xaAirVsumFindIdx(is []any, i int64, n int64, ps any, body any, entryP any, pre any, blocks any, blkidx any, predsM any, idom any, valtbl any) int64 {
	if (i >= n) {
		return -1
	} else {
		ins := alVecRef(is, i)
		inf := xaAirOpInfo(xaAirOptLicmOpstr(xaAirInstOp(ins)))
		if alTruthy(xaAirVsumInstP(ins)) {
			vn := nth(1, nth(1, xaAirInstArgs(ins)))
			knd := xaAirVsumRtKind(xaAirVCalleeName(xaAirInstArgs(ins)))
			mo := func() any { if alHas(ps, vn) { return alGet(ps, vn) }; return []any{alSym("var"), vn} }()
			mv := func() any { if alTruthy(xaAirOptLicmVarP(mo)) { return nth(1, mo) }; return nil }()
			db := func() any {
				if (mv == nil) {
					return nil
				} else {
					s := xaAirOptLicmSite(mv, valtbl, blocks)
					if pairp(s) {
						return nth(0, s)
					} else {
						return nil
					}
				}
			}()
			ok := func() any {
				if alTruthy(entryP) {
					return alAnd(
						(!(mv == nil)),
						func() any {
							return alAnd(
								alHas(ps, vn),
								func() any {
									return xaAirOptLicmFactsSubP([]any{[]any{"kind", knd}}, xaAirOptLicmFactsOf(mv, valtbl))
								},
							)
						},
					)
				} else {
					return alAnd(
						(!(mv == nil)),
						func() any {
							return alAnd(
								numberp(db),
								func() any {
									return alAnd(
										(!(alHas(body, db))),
										func() any {
											return xaAirOptLicmFactsProvedAtPreP(
												[]any{[]any{"kind", knd}},
												mv,
												pre,
												blocks,
												blkidx,
												predsM,
												idom,
												valtbl,
											)
										},
									)
								},
							)
						},
					)
				}
			}()
			if alTruthy(ok) {
				return i
			} else {
				return -1
			}
		} else if ((!(inf == nil)) && (nth(4, inf) == 0) && (nth(5, inf) == 0)) {
			return xaAirVsumFindIdx(
				is,
				alWrap((i + 1)),
				n,
				ps,
				body,
				entryP,
				pre,
				blocks,
				blkidx,
				predsM,
				idom,
				valtbl,
			)
		} else {
			return -1
		}
	}
}

// Clone pure instructions `is[i..n)` with fresh names (`pfx`), updating substitution `sm`: `(rev-insts . sm)`.
// local
func xaAirVsumCloneInsts(is []any, i int64, n int64, pfx any, valtbl any, sm any, acc any) any {
	if (i >= n) {
		return alCons(reverse(acc), sm)
	} else {
		ins := xaAirOptSubstInst(alVecRef(is, i), sm)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if pairp(ds) { return alHead(ds) }; return nil }()
		nn := func() any { if (d0 == nil) { return nil }; return xaAirOptLicmFresh(nth(0, d0), pfx, 0, valtbl, sm) }()
		nins := func() any {
			if (d0 == nil) {
				return ins
			} else {
				return xaAirMkInst(
					[]any{[]any{nn, nth(1, d0)}},
					xaAirInstOp(ins),
					xaAirInstArgs(ins),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
			}
		}()
		return xaAirVsumCloneInsts(
			is,
			alWrap((i + 1)),
			n,
			pfx,
			valtbl,
			func() any { if (d0 == nil) { return sm }; return alPut(sm, nth(0, d0), []any{alSym("var"), nn}) }(),
			alCons(nins, acc),
		)
	}
}

// Parameter substitution map binding header `params` to `eargs`.
// local
func xaAirVsumBindMap(params any, eargs any, sm any) any {
	if ((params == nil) || (eargs == nil)) {
		return sm
	} else {
		return xaAirVsumBindMap(
			alTail(params),
			alTail(eargs),
			alPut(sm, nth(0, alHead(params)), alHead(eargs)),
		)
	}
}

// Rewrite terminator `tm` replacing target block name `old-nm` with `(blk-ref new-nm nil)`.
// local
func xaAirVsumRetargetTerm(tm any, oldNm any, newNm any) any {
	return xaAirMkTerm(
		xaAirTermOp(tm),
		xaAirVsumRetargetOps(xaAirTermArgs(tm), oldNm, newNm, nil),
		xaAirTermSrc(tm),
		xaAirTermAttrs(tm),
	)
}

// Operand list helper for `xa-air-vsum-retarget-term` (retargets both direct `blk-ref` and `sw-arm` targets).
// local
func xaAirVsumRetargetOps(ops any, oldNm any, newNm any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		o := alHead(ops)
		o2 := func() any {
			if (pairp(o) && alEq(alHead(o), alSym("blk-ref")) && alEqual(nth(1, o), oldNm)) {
				return []any{alSym("blk-ref"), newNm, nil}
			} else if (pairp(o) &&
				alEq(alHead(o), alSym("sw-arm")) &&
				pairp(nth(2, o)) &&
				alEq(alHead(nth(2, o)), alSym("blk-ref")) &&
				alEqual(nth(1, nth(2, o)), oldNm)) {
				return []any{alSym("sw-arm"), nth(1, o), []any{alSym("blk-ref"), newNm, nil}}
			} else {
				return o
			}
		}()
		return xaAirVsumRetargetOps(alTail(ops), oldNm, newNm, alCons(o2, acc))
	}
}

// Attempt zero-speculation guarded preheader hoisting of one pure `*_vec_sum` call in natural loop `h`.
// local
func xaAirVsumTryLoop(fn any, h any, hm any, predsM any, rn any, rpo any, idom any, blocks any, blkidx any, valtbl any) any {
	body := xaAirOptLicmBodyWl(alGet(hm, h), alPut(map[any]any{}, h, true), predsM, rn)
	bids := xaAirOptLicmBodyOrder(rpo, body, nil)
	outs := xaAirOptLicmOutsidePreds(alGet(predsM, h), body, nil)
	entryP := ((h == 0) && (outs == nil))
	pre := func() any {
		if alTruthy(entryP) {
			return alSym("entry")
		} else if ((!(h == 0)) && pairp(outs) && (alTail(outs) == nil)) {
			return alHead(outs)
		} else {
			return nil
		}
	}()
	hblk := alVecRef(blocks, h)
	hnm := xaAirBlkName(hblk)
	htm := xaAirBlkTerm(hblk)
	htas := func() any { if (htm == nil) { return nil }; return xaAirTermArgs(htm) }()
	preArgs := func() any { if numberp(pre) { return xaAirOptLicmEdgeArgs([]any{pre}, blocks, hnm, nil) }; return nil }()
	brOk := alAnd(
		alOr(entryP, func() any { return (numberp(pre) && (xaListLen(preArgs) == 1)) }),
		func() any {
			return alAnd(
				(!(htm == nil)),
				func() any {
					return alAnd(
						alEqual(xaAirOptLicmOpstr(xaAirTermOp(htm)), "br"),
						func() any {
							return alAnd(
								(xaListLen(htas) == 3),
								func() any {
									return alAnd(
										(nth(2, nth(1, htas)) == nil),
										func() any {
											return alAnd(
												(nth(2, nth(2, htas)) == nil),
												func() any {
													return alAnd(
														xaAirVsumPureInstsP(xaAirBlkInsts(hblk), 0, alLen(xaAirBlkInsts(hblk))),
														func() any {
															return xaAirVsumRoLoopP(bids, blocks)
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
	t1 := func() any { if alTruthy(brOk) { return alGet(blkidx, nth(1, nth(1, htas))) }; return nil }()
	t2 := func() any { if alTruthy(brOk) { return alGet(blkidx, nth(1, nth(2, htas))) }; return nil }()
	t1Exit := (numberp(t1) && (!(alHas(body, t1))) && numberp(t2) && alHas(body, t2))
	t2Exit := (numberp(t2) && (!(alHas(body, t2))) && numberp(t1) && alHas(body, t1))
	eid := func() any {
		if alTruthy(t1Exit) {
			return t1
		} else if alTruthy(t2Exit) {
			return t2
		} else {
			return nil
		}
	}()
	bid := func() any {
		if alTruthy(t1Exit) {
			return t2
		} else if alTruthy(t2Exit) {
			return t1
		} else {
			return nil
		}
	}()
	if ((eid == nil) ||
		(bid == nil) ||
		(!(alEqual(alGet(predsM, bid), []any{h}))) ||
		pairp(xaAirBlkParams(alVecRef(blocks, bid))) ||
		pairp(xaAirBlkParams(alVecRef(blocks, eid)))) {
		return nil
	} else {
		eblk := alVecRef(blocks, eid)
		etm := xaAirBlkTerm(eblk)
		eop := func() any { if (etm == nil) { return "" }; return xaAirOptLicmOpstr(xaAirTermOp(etm)) }()
		bblk := alVecRef(blocks, bid)
		bis := xaAirBlkInsts(bblk)
		ps := xaAirOptLicmInvParams(
			xaAirBlkParams(hblk),
			0,
			xaAirOptLicmEdgeArgs(alGet(hm, h), blocks, hnm, nil),
			preArgs,
			entryP,
			pre,
			blocks,
			blkidx,
			predsM,
			idom,
			valtbl,
			map[any]any{},
		)
		exitOk := (alEqual(eop, "ret") ||
			(alEqual(eop, "jump") &&
				(alLen(xaAirOptLoopOutUses(
					blocks,
					0,
					alLen(blocks),
					alPut(body, eid, true),
					xaAirOptLoopDefs([]any{h, eid}, blocks, map[any]any{}),
					map[any]any{},
				)) == 0)))
		vidx := func() any {
			if (alTruthy(exitOk) &&
				(alLen(xaAirBlkInsts(eblk)) <= 4) &&
				alTruthy(xaAirVsumPureInstsP(xaAirBlkInsts(eblk), 0, alLen(xaAirBlkInsts(eblk))))) {
				return xaAirVsumFindIdx(
					bis,
					0,
					alLen(bis),
					ps,
					body,
					entryP,
					pre,
					blocks,
					blkidx,
					predsM,
					idom,
					valtbl,
				)
			} else {
				return -1
			}
		}()
		if (vidx < 0) {
			return nil
		} else {
			vins := alVecRef(bis, vidx)
			rdst := nth(0, alHead(xaAirInstDsts(vins)))
			vn := nth(1, nth(1, xaAirInstArgs(vins)))
			vpre := func() any { if alHas(ps, vn) { return alGet(ps, vn) }; return []any{alSym("var"), vn} }()
			if (alLen(xaAirOptLoopOutUses(
				blocks,
				0,
				alLen(blocks),
				body,
				alPut(map[any]any{}, rdst, true),
				map[any]any{},
			)) > 0) {
				return nil
			} else if alTruthy(entryP) {
				return xaAirOptLicmVsumFn(
					xaAirOptRebuildFn(
						fn,
						xaAirListToVec(
							xaAirOptLicmEntryPre(
								xaAirOptLicmVecToList(blocks, alWrap((alLen(blocks) - 1)), nil),
								nil,
								blkidx,
								valtbl,
							),
						),
					),
				)
			} else {
				pgNm := xaAirOptLicmFreshBlk("vsum_g", 0, blkidx)
				peNm := xaAirOptLicmFreshBlk("vsum_e", 0, alPut(blkidx, pgNm, -1))
				phNm := xaAirOptLicmFreshBlk("vsum_h", 0, alPut(alPut(blkidx, pgNm, -1), peNm, -1))
				sm0 := xaAirVsumBindMap(xaAirBlkParams(hblk), alHead(preArgs), map[any]any{})
				ch := xaAirVsumCloneInsts(xaAirBlkInsts(hblk), 0, alLen(xaAirBlkInsts(hblk)), "_vg", valtbl, sm0, nil)
				ce := xaAirVsumCloneInsts(
					xaAirBlkInsts(eblk),
					0,
					alLen(xaAirBlkInsts(eblk)),
					"_ve",
					valtbl,
					alTail(ch),
					nil,
				)
				cg := xaAirOptSubstOp(nth(0, htas), alTail(ch))
				pgBlk := xaAirMkBlk(
					-1,
					pgNm,
					nil,
					xaAirListToVec(alHead(ch)),
					xaAirMkTerm(
						"br",
						[]any{
							cg,
							[]any{alSym("blk-ref"), func() any { if alTruthy(t1Exit) { return peNm }; return phNm }(), nil},
							[]any{alSym("blk-ref"), func() any { if alTruthy(t1Exit) { return phNm }; return peNm }(), nil},
						},
						nil,
						nil,
					),
					nil,
				)
				peBlk := xaAirMkBlk(-1, peNm, nil, xaAirListToVec(alHead(ce)), xaAirOptSubstTerm(etm, alTail(ce)), nil)
				hvins := xaAirMkInst(
					xaAirInstDsts(vins),
					"call.rt",
					[]any{nth(0, xaAirInstArgs(vins)), vpre},
					xaAirInstFacts(vins),
					xaAirInstSrc(vins),
					xaAirInstAttrs(vins),
				)
				phBlk := xaAirMkBlk(
					-1,
					phNm,
					nil,
					xaAirListToVec([]any{hvins}),
					xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), hnm, alHead(preArgs)}}, nil, nil),
					nil,
				)
				pblk := alVecRef(blocks, pre)
				pblk2 := xaAirMkBlk(
					xaAirBlkId(pblk),
					xaAirBlkName(pblk),
					xaAirBlkParams(pblk),
					xaAirBlkInsts(pblk),
					xaAirVsumRetargetTerm(xaAirBlkTerm(pblk), hnm, pgNm),
					xaAirBlkAttrs(pblk),
				)
				bblk2 := xaAirMkBlk(
					xaAirBlkId(bblk),
					xaAirBlkName(bblk),
					nil,
					xaAirOptLicmDropInsts(bis, 0, alLen(bis), alPut(map[any]any{}, rdst, true), nil, nil),
					xaAirBlkTerm(bblk),
					xaAirBlkAttrs(bblk),
				)
				rm := alPut(alPut(map[any]any{}, pre, pblk2), bid, bblk2)
				return xaAirOptRebuildFn(
					fn,
					xaAirListToVec(xaAirOptLoopBlkList(blocks, 0, alLen(blocks), rm, []any{pgBlk, peBlk, phBlk}, nil)),
				)
			}
		}
	}
}

// Hoist pure loop-invariant `*_vec_sum` calls out of read-only counted loops via zero-speculation guarded preheaders.
func xaAirOptLicmVsumFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	blkidx := xaAirFnBlkidx(fn)
	if ((nb <= 2) ||
		(blkidx == nil) ||
		(!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		(!(alTruthy(xaAirVsumAnyP(blocks, 0, nb, 0))))) {
		return fn
	} else {
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		hm := xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, map[any]any{})
		if (alLen(hm) == 0) {
			return fn
		} else {
			return xaAirVsumTryHdrs(
				xaAirOptLicmHeaders(rpo, hm, nil),
				fn,
				hm,
				predsM,
				xaAirOptBuildRpoNum(rpo, 0, map[any]any{}),
				rpo,
				idom,
				blocks,
				blkidx,
				xaAirFnValtbl(fn),
			)
		}
	}
}

// Try each natural loop header for `xa-air-opt-licm-vsum-fn`, returning after the first hoist (or original `fn`).
// local
func xaAirVsumTryHdrs(hdrs any, fn any, hm any, predsM any, rn any, rpo any, idom any, blocks any, blkidx any, valtbl any) any {
	if (hdrs == nil) {
		return fn
	} else {
		r := xaAirVsumTryLoop(fn, alHead(hdrs), hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl)
		if (!(r == nil)) {
			return r
		} else {
			return xaAirVsumTryHdrs(alTail(hdrs), fn, hm, predsM, rn, rpo, idom, blocks, blkidx, valtbl)
		}
	}
}

// True when `vname` is passed on `lp`'s preheader edge into a header param whose facts prove packed-vector (`off=3`)
// or string (`off=6`).
// local
func xaAirOptLoopPreKindP(vname any, off int64, hps any, pas any, valtbl any) any {
	if ((hps == nil) || (pas == nil)) {
		return nil
	} else if (alEqual(alHead(pas), []any{alSym("var"), vname}) &&
		alTruthy(func() any {
			f := xaAirOptLicmFactsOf(nth(0, alHead(hps)), valtbl)
			if (off == 3) {
				return xaAirOptLicmPvecKindP(f)
			} else {
				return xaAirOptLoopKindP(f, "string")
			}
		}())) {
		return true
	} else {
		return xaAirOptLoopPreKindP(vname, off, alTail(hps), alTail(pas), valtbl)
	}
}

// True when a strict dominator of block `db` proves any packed-vector subtag (56/88/136/184/248) on `vname`.
// local
func xaAirLicmDomPvecP(vname any, db int64, blocks any, blkidx any, predsM any, idom any, valtbl any) any {
	return alOr(
		xaAirLicmDomGuardP(vname, -1, 248, db, blocks, blkidx, predsM, idom, valtbl, 32),
		func() any {
			return alOr(
				xaAirLicmDomGuardP(vname, -1, 136, db, blocks, blkidx, predsM, idom, valtbl, 32),
				func() any {
					return alOr(
						xaAirLicmDomGuardP(vname, -1, 56, db, blocks, blkidx, predsM, idom, valtbl, 32),
						func() any {
							return alOr(
								xaAirLicmDomGuardP(vname, -1, 184, db, blocks, blkidx, predsM, idom, valtbl, 32),
								func() any {
									return xaAirLicmDomGuardP(vname, -1, 88, db, blocks, blkidx, predsM, idom, valtbl, 32)
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when `(l.load (type i64) V (i off))` defining `vn` reads a packed-vector (`off=3`) or string (`off=6`) length
// hoisted out of `lp` onto a preheader value whose kind is proved by a dominating guard or `lp`'s header param facts.
func xaAirOptLoopHoistedLenP(vn any, op any, args any, lp any, fx_2 any) any {
	if (!(alEqual(op, "l.load") &&
		(xaListLen(args) == 3) &&
		pairp(nth(0, args)) &&
		alEq(alHead(nth(0, args)), alSym("imm-type")) &&
		alEqual(alStr(nth(1, nth(0, args))), "i64") &&
		alTruthy(xaAirOptLicmVarP(nth(1, args))))) {
		return nil
	} else {
		off := xaAirOptLoopImm(nth(2, args))
		vname := nth(1, nth(1, args))
		db := xaAirOptLoopDblk(vn, fx_2)
		if (!(numberp(db) && (alEqual(off, 3) || alEqual(off, 6)))) {
			return nil
		} else {
			blocks := alVecRef(fx_2, 0)
			blkidx := alVecRef(fx_2, 1)
			valtbl := alVecRef(fx_2, 2)
			predsM := alVecRef(fx_2, 3)
			idom := alVecRef(fx_2, 5)
			hps := xaAirBlkParams(alVecRef(blocks, alVecRef(lp, 0)))
			pas := alVecRef(lp, 7)
			return alOr(
				alAnd(pairp(pas), func() any { return xaAirOptLoopPreKindP(vname, off, hps, pas, valtbl) }),
				func() any {
					return func() any { if alEqual(off, 3) { return xaAirLicmDomPvecP(vname, db, blocks, blkidx, predsM, idom, valtbl) }; return xaAirLicmDomGuardP(vname, 2, -1, db, blocks, blkidx, predsM, idom, valtbl, 32) }()
				},
			)
		}
	}
}

// Collect reverse CFG adjacency `preds-m` (`tid -> list of pred bids`).
// local
func xaAirR2uAddPreds(ops any, b int64, blkidx any, pm any) any {
	if (ops == nil) {
		return pm
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("blk-ref")) {
			tid := alGet(blkidx, xaAirVOpArg1(a))
			return xaAirR2uAddPreds(
				alTail(ops),
				b,
				blkidx,
				func() any { if (tid == nil) { return pm }; return alPut(pm, tid, alCons(b, alGet(pm, tid))) }(),
			)
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			tid := func() any { if alEq(xaAirVOpTag(br), alSym("blk-ref")) { return alGet(blkidx, xaAirVOpArg1(br)) }; return nil }()
			return xaAirR2uAddPreds(
				alTail(ops),
				b,
				blkidx,
				func() any { if (tid == nil) { return pm }; return alPut(pm, tid, alCons(b, alGet(pm, tid))) }(),
			)
		} else {
			return xaAirR2uAddPreds(alTail(ops), b, blkidx, pm)
		}
	}
}

func xaAirR2uPreds(blocks []any, b int64, nb int64, blkidx any, pm any) any {
	if (b >= nb) {
		return pm
	} else {
		tm := xaAirBlkTerm(alVecRef(blocks, b))
		return xaAirR2uPreds(
			blocks,
			alWrap((b + 1)),
			nb,
			blkidx,
			func() any { if (tm == nil) { return pm }; return xaAirR2uAddPreds(xaAirTermArgs(tm), b, blkidx, pm) }(),
		)
	}
}

// Backward BFS from `wl` (latches) stopping at `hbid` to collect natural loop body `lset`.
func xaAirR2uBfs(wl any, hbid int64, predsM any, idom any, nb int64, lset any) any {
	if (wl == nil) {
		return lset
	} else {
		x := alHead(wl)
		if ((x == hbid) || alHas(lset, x)) {
			return xaAirR2uBfs(alTail(wl), hbid, predsM, idom, nb, lset)
		} else if (!(alTruthy(xaAirR1DomP(hbid, x, idom, nb)))) {
			return nil
		} else {
			return xaAirR2uBfs(
				xaRevPrepend(alGet(predsM, x), alTail(wl)),
				hbid,
				predsM,
				idom,
				nb,
				alPut(lset, x, true),
			)
		}
	}
}

// Verify loop body `lset` blocks are clean (`nogc`, no handlers/regions/switches/inst-tgts), count insts & nested headers.
// local
func xaAirR2uBodyOkInsts(insts []any, i int64, n int64, coldTrapP any, defset any) any {
	if (i >= n) {
		return defset
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (alEqual(op, "l.alloc") ||
			alEqual(op, "l.alloc.clo") ||
			alEqual(op, "call.ind") ||
			(alEqual(op, "call.rt") && (!alTruthy(coldTrapP))) ||
			alEqual(op, "h.case") ||
			alEqual(op, "h.arena.enter") ||
			alEqual(op, "h.arena.exit") ||
			alEqual(op, "h.catch.enter") ||
			alEqual(op, "h.catch.exit")) {
			return nil
		} else {
			return xaAirR2uBodyOkInsts(
				insts,
				alWrap((i + 1)),
				n,
				coldTrapP,
				xaAirOptLoopDset(xaAirInstDsts(ins), defset),
			)
		}
	}
}

// Include dominated non-loop `ret`/`trap`/`unreachable` leaf exit blocks (whose preds are all in `lset` and not header-exit `hexit`) in `lset`.
func xaAirR2uAddExits(blocks []any, b int64, nb int64, hbid int64, hexit int64, predsM any, idom any, lset any) any {
	if (b >= nb) {
		return lset
	} else if (alHas(lset, b) || (b == hexit) || (!(alTruthy(xaAirR1DomP(hbid, b, idom, nb))))) {
		return xaAirR2uAddExits(blocks, alWrap((b + 1)), nb, hbid, hexit, predsM, idom, lset)
	} else {
		blk := alVecRef(blocks, b)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ps := alGet(predsM, b)
		ok := (pairp(ps) &&
			(!(alTruthy(xaAirR2uHasExtP(ps, lset)))) &&
			(!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			(alLen(xaAirBlkInsts(blk)) <= 6) &&
			(alEqual(top, "ret") || alEqual(top, "trap") || alEqual(top, "unreachable")))
		return xaAirR2uAddExits(
			blocks,
			alWrap((b + 1)),
			nb,
			hbid,
			hexit,
			predsM,
			idom,
			func() any { if alTruthy(ok) { return alPut(lset, b, true) }; return lset }(),
		)
	}
}

func xaAirR2uCheckBody(bids any, hbid int64, blocks any, predsM any, lset any, instTgts any, nins int64, ninner int64, defset any) any {
	if (bids == nil) {
		return []any{nins, ninner, defset}
	} else {
		b := alHead(bids)
		blk := alVecRef(blocks, b)
		at := xaAirBlkAttrs(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		psIn := func() any { if (b == hbid) { return nil }; return alGet(predsM, b) }()
		extIn := xaAirR2uHasExtP(psIn, lset)
		coldTrapP := (alEqual(top, "trap") || alEqual(top, "unreachable"))
		if (alTruthy(extIn) ||
			alTruthy(xaAirVHasAttrP(at, "handler")) ||
			alHas(instTgts, alStr(xaAirBlkName(blk))) ||
			alEqual(top, "switch") ||
			alEqual(top, "tailcall.ind") ||
			alEqual(top, "tailcall.rt")) {
			return nil
		} else {
			iv := xaAirBlkInsts(blk)
			ni := alLen(iv)
			ds1 := xaAirR2uBodyOkInsts(iv, 0, ni, coldTrapP, xaAirOptLoopDset(xaAirBlkParams(blk), defset))
			if (ds1 == nil) {
				return nil
			} else {
				return xaAirR2uCheckBody(
					alTail(bids),
					hbid,
					blocks,
					predsM,
					lset,
					instTgts,
					alWrap((nins + ni)),
					func() any { if ((!(b == hbid)) && alTruthy(xaAirVHasAttrP(at, "loop-header"))) { return alWrap((ninner + 1)) }; return ninner }(),
					ds1,
				)
			}
		}
	}
}

// local
func xaAirR2uHasExtP(ps any, lset any) any {
	if (ps == nil) {
		return nil
	} else if (!(alHas(lset, alHead(ps)))) {
		return true
	} else {
		return xaAirR2uHasExtP(alTail(ps), lset)
	}
}

// True when no block outside `lset` uses any SSA variable in `defset`.
// local
func xaAirR2uNoEscBargs(ops any, defset any) any {
	if (ops == nil) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alHas(defset, xaAirVOpArg1(alHead(ops)))) {
		return nil
	} else {
		return xaAirR2uNoEscBargs(alTail(ops), defset)
	}
}

func xaAirR2uNoEscOps(ops any, defset any) any {
	if (ops == nil) {
		return true
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("var")) {
			if alHas(defset, xaAirVOpArg1(a)) {
				return nil
			} else {
				return xaAirR2uNoEscOps(alTail(ops), defset)
			}
		} else if alEq(tg, alSym("blk-ref")) {
			if alTruthy(xaAirR2uNoEscBargs(xaAirVOpArg2(a), defset)) {
				return xaAirR2uNoEscOps(alTail(ops), defset)
			} else {
				return nil
			}
		} else if alEq(tg, alSym("sw-arm")) {
			br := xaAirVOpArg2(a)
			if (alEq(xaAirVOpTag(br), alSym("blk-ref")) &&
				(!(alTruthy(xaAirR2uNoEscBargs(xaAirVOpArg2(br), defset))))) {
				return nil
			} else {
				return xaAirR2uNoEscOps(alTail(ops), defset)
			}
		} else {
			return xaAirR2uNoEscOps(alTail(ops), defset)
		}
	}
}

// local
func xaAirR2uNoEscInsts(insts []any, i int64, n int64, defset any) any {
	if (i >= n) {
		return true
	} else if (!(alTruthy(xaAirR2uNoEscOps(xaAirInstArgs(alVecRef(insts, i)), defset)))) {
		return nil
	} else {
		return xaAirR2uNoEscInsts(insts, alWrap((i + 1)), n, defset)
	}
}

func xaAirR2uNoEsc(blocks []any, b int64, nb int64, lset any, defset any) any {
	if (b >= nb) {
		return true
	} else if alHas(lset, b) {
		return xaAirR2uNoEsc(blocks, alWrap((b + 1)), nb, lset, defset)
	} else {
		blk := alVecRef(blocks, b)
		iv := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (alTruthy(xaAirR2uNoEscInsts(iv, 0, alLen(iv), defset)) &&
			((tm == nil) || alTruthy(xaAirR2uNoEscOps(xaAirTermArgs(tm), defset)))) {
			return xaAirR2uNoEsc(blocks, alWrap((b + 1)), nb, lset, defset)
		} else {
			return nil
		}
	}
}

// Resolve constant initial `i64` (raw) or tagged `val` (`* 8`) value for `opnd`, returning `(cons is-val val-bits)` or nil.
// local
func xaAirR2uInitConst(opnd any, isVal any, defM any, vt any) any {
	if ((!alTruthy(isVal)) &&
		alEq(xaAirVOpTag(opnd), alSym("imm-i")) &&
		alTruthy(xaAirS3FixnumP(xaAirVOpArg1(opnd))) &&
		(xaAirVOpArg1(opnd) >= -1000000000000) &&
		(xaAirVOpArg1(opnd) <= 1000000000000)) {
		return alCons(nil, xaAirVOpArg1(opnd))
	} else if ((!alTruthy(isVal)) && alEq(xaAirVOpTag(opnd), alSym("var"))) {
		ins := alGet(defM, xaAirVOpArg1(opnd))
		if ((!(ins == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.sar") &&
			(xaListLen(xaAirInstArgs(ins)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ins))), alSym("imm-i")) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ins))), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(0, xaAirInstArgs(ins))))) &&
			(xaAirVOpArg1(nth(0, xaAirInstArgs(ins))) >= -1000000000000) &&
			(xaAirVOpArg1(nth(0, xaAirInstArgs(ins))) <= 1000000000000) &&
			alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(ins))), 3)) {
			return alCons(nil, alShr(xaAirVOpArg1(nth(0, xaAirInstArgs(ins))), 3))
		} else {
			return nil
		}
	} else if (alTruthy(isVal) && alEq(xaAirVOpTag(opnd), alSym("var"))) {
		vn := xaAirVOpArg1(opnd)
		ins := alGet(defM, vn)
		fs := xaAirVValFacts(vn, vt)
		rg := func() any { if alTruthy(xaAirOptTagsHasP(fs, "fix")) { return xaAirOptBwRangeFact(fs) }; return nil }()
		if ((!(ins == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "h.const") &&
			pairp(xaAirInstArgs(ins)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(xaAirInstArgs(ins))))) &&
			(xaAirVOpArg1(alHead(xaAirInstArgs(ins))) >= -100000000000) &&
			(xaAirVOpArg1(alHead(xaAirInstArgs(ins))) <= 100000000000)) {
			return alCons(true, (xaAirVOpArg1(alHead(xaAirInstArgs(ins))) * 8))
		} else if ((!(ins == nil)) &&
			alEqual(alStr(xaAirInstOp(ins)), "l.fix.word") &&
			pairp(xaAirInstArgs(ins)) &&
			alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins))), alSym("imm-i")) &&
			alTruthy(xaAirS3FixnumP(xaAirVOpArg1(alHead(xaAirInstArgs(ins))))) &&
			(xaAirVOpArg1(alHead(xaAirInstArgs(ins))) >= -1000000000000) &&
			(xaAirVOpArg1(alHead(xaAirInstArgs(ins))) <= 1000000000000)) {
			return alCons(true, xaAirVOpArg1(alHead(xaAirInstArgs(ins))))
		} else if ((!(rg == nil)) &&
			alEqual(alHead(rg), alTail(rg)) &&
			alTruthy(xaAirS3FixnumP(alHead(rg))) &&
			(alHead(rg) >= -1000000000) &&
			(alHead(rg) <= 1000000000)) {
			return alCons(alSym("range"), (alHead(rg) * 8))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match step `arg = iv-bits + K` (raw, wrapped in `l.fix.word`, or `(l.sar (l.add/l.sub (l.shl iv-bits 3) 8*K) 3)`).
// local
func xaAirR2uStepOf(arg any, isVal any, ivBits any, defM any) any {
	if (!(alEq(xaAirVOpTag(arg), alSym("var")))) {
		return nil
	} else {
		v0 := xaAirVOpArg1(arg)
		ins0 := alGet(defM, v0)
		v1 := func() any {
			if (alTruthy(isVal) &&
				(!(ins0 == nil)) &&
				alEqual(alStr(xaAirInstOp(ins0)), "l.fix.word") &&
				pairp(xaAirInstArgs(ins0)) &&
				alEq(xaAirVOpTag(alHead(xaAirInstArgs(ins0))), alSym("var"))) {
				return xaAirVOpArg1(alHead(xaAirInstArgs(ins0)))
			} else if alTruthy(isVal) {
				return nil
			} else {
				return v0
			}
		}()
		ins1 := func() any { if (v1 == nil) { return nil }; return alGet(defM, v1) }()
		if (ins1 == nil) {
			return nil
		} else if (alEqual(alStr(xaAirInstOp(ins1)), "l.add") || alEqual(alStr(xaAirInstOp(ins1)), "l.sub")) {
			as := xaAirInstArgs(ins1)
			isSub := alEqual(alStr(xaAirInstOp(ins1)), "l.sub")
			if ((xaListLen(as) == 2) &&
				alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
				alEqual(xaAirVOpArg1(nth(0, as)), ivBits) &&
				alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, as))))) {
				k := xaAirVOpArg1(nth(1, as))
				if alTruthy(isSub) {
					return alWrap((0 - k))
				} else {
					return k
				}
			} else {
				return nil
			}
		} else if ((!alTruthy(isVal)) &&
			alEqual(alStr(xaAirInstOp(ins1)), "l.sar") &&
			(xaListLen(xaAirInstArgs(ins1)) == 2) &&
			alEq(xaAirVOpTag(nth(0, xaAirInstArgs(ins1))), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, xaAirInstArgs(ins1))), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, xaAirInstArgs(ins1))), 3)) {
			a0 := alGet(defM, xaAirVOpArg1(nth(0, xaAirInstArgs(ins1))))
			aop := func() any { if (a0 == nil) { return "" }; return alStr(xaAirInstOp(a0)) }()
			aas := func() any { if (a0 == nil) { return nil }; return xaAirInstArgs(a0) }()
			if ((alEqual(aop, "l.add") || alEqual(aop, "l.sub")) &&
				(xaListLen(aas) == 2) &&
				alEq(xaAirVOpTag(nth(0, aas)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, aas)), alSym("imm-i")) &&
				alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, aas)))) &&
				((xaAirVOpArg1(nth(1, aas)) & 7) == 0)) {
				sh := alGet(defM, xaAirVOpArg1(nth(0, aas)))
				shas := func() any { if ((!(sh == nil)) && alEqual(alStr(xaAirInstOp(sh)), "l.shl")) { return xaAirInstArgs(sh) }; return nil }()
				if ((xaListLen(shas) == 2) &&
					alEq(xaAirVOpTag(nth(0, shas)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(0, shas)), ivBits) &&
					alEq(xaAirVOpTag(nth(1, shas)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(1, shas)), 3)) {
					k := alShr(xaAirVOpArg1(nth(1, aas)), 3)
					if alEqual(aop, "l.sub") {
						return alWrap((0 - k))
					} else {
						return k
					}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Verify every back-edge to `hname` passes the exact same constant step `K != 0` at param `pos`.
// local
func xaAirR2uAllSteps(eds any, preBid int64, isVal any, ivBits any, defM any, stp any) any {
	if (eds == nil) {
		return stp
	} else {
		eb := alHead(alHead(eds))
		ea := alTail(alHead(eds))
		if (eb == preBid) {
			return xaAirR2uAllSteps(alTail(eds), preBid, isVal, ivBits, defM, stp)
		} else {
			k := xaAirR2uStepOf(ea, isVal, ivBits, defM)
			if ((k == nil) || (k == 0)) {
				return nil
			} else if (stp == nil) {
				return xaAirR2uAllSteps(alTail(eds), preBid, isVal, ivBits, defM, k)
			} else if (k == stp) {
				return xaAirR2uAllSteps(alTail(eds), preBid, isVal, ivBits, defM, stp)
			} else {
				return nil
			}
		}
	}
}

// Evaluate exact trip count `T` (`2 <= T <= max-t`) by direct bounded simulation (100% immune to off-by-one/overflow).
// local
func xaAirR2uSimTrip(cur int64, step int64, op any, lim int64, exitOnTrue any, k int64, maxT int64) int64 {
	cmp := func() any {
		if alEqual(op, "l.ge") {
			return (cur >= lim)
		} else if alEqual(op, "l.gt") {
			return (cur > lim)
		} else if alEqual(op, "l.le") {
			return (cur <= lim)
		} else if alEqual(op, "l.lt") {
			return (cur < lim)
		} else {
			return nil
		}
	}()
	exits := func() any { if alTruthy(exitOnTrue) { return cmp }; return (!alTruthy(cmp)) }()
	if alTruthy(exits) {
		if (k >= 1) {
			return k
		} else {
			return -1
		}
	} else if (k >= maxT) {
		return -1
	} else if ((cur < -1000000000000) ||
		(cur > 1000000000000) ||
		(step < -1000000000000) ||
		(step > 1000000000000)) {
		return -1
	} else {
		return xaAirR2uSimTrip((cur + step), step, op, lim, exitOnTrue, alWrap((k + 1)), maxT)
	}
}

func xaAirR2uPartPreds(ps any, hbid int64, idom any, nb int64, exts any, lats any) any {
	if (ps == nil) {
		return alCons(exts, lats)
	} else {
		p := alHead(ps)
		if alTruthy(xaAirR1DomP(hbid, p, idom, nb)) {
			return xaAirR2uPartPreds(alTail(ps), hbid, idom, nb, exts, alCons(p, lats))
		} else {
			return xaAirR2uPartPreds(alTail(ps), hbid, idom, nb, alCons(p, exts), lats)
		}
	}
}

func xaAirR2uMatchIv(fn any, blocks any, hbid int64, preBid int64, lbids any, lset any, defset any, maxT int64, defM any, vt any) any {
	hblk := alVecRef(blocks, hbid)
	hname := alStr(xaAirBlkName(hblk))
	htm := xaAirBlkTerm(hblk)
	htas := func() any { if (htm == nil) { return nil }; return xaAirTermArgs(htm) }()
	blkidx := xaAirFnBlkidx(fn)
	if ((htm == nil) ||
		(!(alEqual(alStr(xaAirTermOp(htm)), "br"))) ||
		(xaListLen(htas) < 3) ||
		(!(alEq(xaAirVOpTag(nth(0, htas)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(1, htas)), alSym("blk-ref")))) ||
		(!(alEq(xaAirVOpTag(nth(2, htas)), alSym("blk-ref"))))) {
		return nil
	} else {
		tbid := alGet(blkidx, xaAirVOpArg1(nth(1, htas)))
		fbid := alGet(blkidx, xaAirVOpArg1(nth(2, htas)))
		tIn := ((!(tbid == nil)) && alHas(lset, tbid))
		fIn := ((!(fbid == nil)) && alHas(lset, fbid))
		cins := alGet(defM, xaAirVOpArg1(nth(0, htas)))
		cop := func() any { if (cins == nil) { return "" }; return alStr(xaAirInstOp(cins)) }()
		cas := func() any { if (cins == nil) { return nil }; return xaAirInstArgs(cins) }()
		if (alEq(tIn, fIn) ||
			(!(alEqual(cop, "l.ge") || alEqual(cop, "l.gt") || alEqual(cop, "l.le") || alEqual(cop, "l.lt"))) ||
			(!(xaListLen(cas) == 2)) ||
			(!(alEq(xaAirVOpTag(nth(0, cas)), alSym("var")))) ||
			(!(alEq(xaAirVOpTag(nth(1, cas)), alSym("imm-i")))) ||
			(!(alTruthy(xaAirS3FixnumP(xaAirVOpArg1(nth(1, cas))))))) {
			return nil
		} else {
			ivBits := xaAirVOpArg1(nth(0, cas))
			lim := xaAirVOpArg1(nth(1, cas))
			exitOnTrue := (!alTruthy(tIn))
			hps := xaAirBlkParams(hblk)
			posIv := xaAirR2uFindIvParam(hps, 0, ivBits, xaAirBlkInsts(hblk))
			if (posIv == nil) {
				return nil
			} else {
				pos := alHead(posIv)
				isVal := alTail(posIv)
				eds := xaAirUivInEdges(blocks, 0, alLen(blocks), hname, pos, nil)
				pOp := xaAirR2uEdgeFor(eds, preBid)
				ic := func() any { if (pOp == nil) { return nil }; return xaAirR2uInitConst(pOp, isVal, defM, vt) }()
				stp := func() any { if (ic == nil) { return nil }; return xaAirR2uAllSteps(eds, preBid, isVal, ivBits, defM, nil) }()
				trip := func() any { if (stp == nil) { return -1 }; return xaAirR2uSimTrip(alTail(ic), stp, cop, lim, exitOnTrue, 0, maxT) }()
				if (trip < 1) {
					return nil
				} else {
					return xaAirR2uEmit(
						fn,
						blocks,
						hbid,
						preBid,
						lbids,
						lset,
						defset,
						trip,
						pos,
						ic,
						stp,
						ivBits,
						exitOnTrue,
						func() any { if alTruthy(exitOnTrue) { return tbid }; return fbid }(),
						vt,
					)
				}
			}
		}
	}
}

// local
func xaAirR2uEdgeFor(eds any, bid int64) any {
	if (eds == nil) {
		return nil
	} else if (alHead(alHead(eds)) == bid) {
		return alTail(alHead(eds))
	} else {
		return xaAirR2uEdgeFor(alTail(eds), bid)
	}
}

// local
func xaAirR2uFindIvParam(ps any, i int64, ivBits any, hinsts any) any {
	if (ps == nil) {
		return nil
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pt := alStr(xaAirVParamType(p))
		if (alEqual(pt, "i64") && alEqual(pn, ivBits)) {
			return alCons(i, nil)
		} else if (alEqual(pt, "val") && alEqual(xaAirUivFindVbits(hinsts, 0, alLen(hinsts), pn), ivBits)) {
			return alCons(i, true)
		} else {
			return xaAirR2uFindIvParam(alTail(ps), alWrap((i + 1)), ivBits, hinsts)
		}
	}
}

// local
func xaAirR2uScanFn(fn any, b int64, nb int64, predsM any, idom any, instTgts any, defM any, vt any) any {
	if (b >= nb) {
		return nil
	} else {
		r := xaAirR2uTryHeader(fn, xaAirFnBlocks(fn), b, predsM, idom, instTgts, defM, vt)
		if (r == nil) {
			return xaAirR2uScanFn(fn, alWrap((b + 1)), nb, predsM, idom, instTgts, defM, vt)
		} else {
			return r
		}
	}
}

func xaAirR2uRounds(fn any, rem int64) any {
	if (rem <= 0) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		if (nb < 3) {
			return fn
		} else {
			blkidx := xaAirFnBlkidx(fn)
			vt := xaAirFnValtbl(fn)
			idom := nth(2, xaAirOptBlksPri(blocks, blkidx))
			predsM := xaAirR2uPreds(blocks, 0, nb, blkidx, map[any]any{})
			instTgts := xaAirDbpInstTgtsBlks(blocks, 0, nb, map[any]any{})
			defM := nth(
				0,
				xaAirR1ScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}),
			)
			r := xaAirR2uScanFn(fn, 1, nb, predsM, idom, instTgts, defM, vt)
			if (r == nil) {
				return fn
			} else {
				return xaAirR2uRounds(r, alWrap((rem - 1)))
			}
		}
	}
}

