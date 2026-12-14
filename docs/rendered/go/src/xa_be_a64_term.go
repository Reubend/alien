// [Alien pure view (go) | 117 fns, 0 structs | 0 effectful]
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
func alBigInt(s string) any { panic("Alien integer literal " + s + " exceeds the Go view's 64-bit range") }

// Collect `(dst-param-loc . src-arg-loc)` parallel-copy pairs for variable arguments on a CFG edge.
func xaBeA64BrefVarPairs(bparams any, argOps any, vmap any, locMap any, vrepM any, acc any) any {
	if ((bparams == nil) || (argOps == nil)) {
		return reverse(acc)
	} else {
		p := alHead(bparams)
		aop := alHead(argOps)
		if (!(alEq(xaAirVOpTag(aop), alSym("var")))) {
			return xaBeA64BrefVarPairs(alTail(bparams), alTail(argOps), vmap, locMap, vrepM, acc)
		} else {
			dvid := xaAirRaVmapGet(vmap, xaAirVParamName(p))
			svid := xaAirRaVmapGet(vmap, xaAirVOpArg1(aop))
			if ((dvid == nil) || (svid == nil)) {
				return xaBeA64BrefVarPairs(alTail(bparams), alTail(argOps), vmap, locMap, vrepM, acc)
			} else {
				dl := xaBeA64RaLoc(locMap, dvid)
				sl := xaBeA64RaLoc(locMap, svid)
				if ((dl == nil) || (sl == nil)) {
					return xaBeA64BrefVarPairs(alTail(bparams), alTail(argOps), vmap, locMap, vrepM, acc)
				} else {
					return xaBeA64BrefVarPairs(
						alTail(bparams),
						alTail(argOps),
						vmap,
						locMap,
						vrepM,
						alCons(alCons(xaAirRaParcopyTagLoc(dvid, dl, vrepM), xaAirRaParcopyTagLoc(svid, sl, vrepM)), acc),
					)
				}
			}
		}
	}
}

// Resolve variable SSA block-argument transfers on a CFG edge into cycle-free moves using `x16` as cycle temp.
func xaBeA64BrefEdgeMovs(bref any, airFn any, ctx any) any {
	bname := xaAirVOpArg1(bref)
	bargs := xaAirVOpArg2(bref)
	if (bargs == nil) {
		return nil
	} else {
		dstBid := alGet(alAt(ctx, 7), bname)
		dblk := xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid)
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		vrepM := xaBeA64FrVrepM(alAt(ctx, 4))
		pairs := xaBeA64BrefVarPairs(xaAirBlkParams(dblk), bargs, vmap, locMap, vrepM, nil)
		if (pairs == nil) {
			return nil
		} else {
			movs := xaBeA64ResolveParcopyFast(pairs)
			if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
				panic(alCat("A64 edge parcopy error: ", nth(1, movs)))
			} else {
				return movs
			}
		}
	}
}

// Materialize constant block arguments into target block-parameter locations on an outgoing edge.
func xaBeA64ConstEdgeArgs(bparams any, argOps any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if ((bparams == nil) || (argOps == nil)) {
		return st
	} else {
		p := alHead(bparams)
		op := alHead(argOps)
		return xaBeA64ConstEdgeArgs(
			alTail(bparams),
			alTail(argOps),
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				if alEq(xaAirVOpTag(op), alSym("var")) {
					return st
				} else {
					dXloc := xaBeA64VregLoc(xaAirVParamName(p), locMap, vmap, fr)
					boxP := alEqual(alStr(xaAirVParamType(p)), "val")
					return xaBeA64MoveOpToXloc(dXloc, op, locMap, vmap, fr, boxP, dataMap, st)
				}
			}(),
		)
	}
}

// Return true if a block reference carries any non-variable (constant) edge argument.
func xaBeA64EdgeHasConstP(argOps any) any {
	if (argOps == nil) {
		return nil
	} else if (!(alEq(xaAirVOpTag(alHead(argOps)), alSym("var")))) {
		return true
	} else {
		return xaBeA64EdgeHasConstP(alTail(argOps))
	}
}

// Emit pre-resolved variable parcopies followed by constant edge argument materializations.
func xaBeA64EmitEdgeCopiesMovs(movs any, bref any, airFn any, ctx any, st any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	bmap := alAt(ctx, 7)
	bname := xaAirVOpArg1(bref)
	dstBid := alGet(bmap, bname)
	bparams := xaAirBlkParams(xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid))
	__th_1 := st
	__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
	return xaBeA64ConstEdgeArgs(bparams, xaAirVOpArg2(bref), locMap, vmap, fr, dataMap, __th_2)
}

// Resolve and emit all SSA block-argument transfers for one outgoing CFG edge.
func xaBeA64EmitEdgeCopies(srcBid any, bref any, airFn any, ctx any, st any) any {
	return xaBeA64EmitEdgeCopiesMovs(xaBeA64BrefEdgeMovs(bref, airFn, ctx), bref, airFn, ctx, st)
}

// Emit edge copies for a block reference and branch to it unless it falls through to `next-bid`.
func xaBeA64EmitJumpToBref(srcBid any, bref0 any, nextBid any, airFn any, ctx any, st any) any {
	bjoinM := alAt(ctx, 9)
	bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeA64ResolveBref(bref0, bjoinM, 6) }()
	bmap := alAt(ctx, 7)
	blkLblMap := alAt(ctx, 6)
	dstBid := alGet(bmap, xaAirVOpArg1(bref))
	dstLbl := xaBeA64BlockLabel(blkLblMap, dstBid)
	st1 := xaBeA64EmitEdgeCopies(srcBid, bref, airFn, ctx, st)
	if ((!(nextBid == nil)) && (dstBid == nextBid)) {
		return st1
	} else {
		return xaBeA64Emit([]any{alSym("b"), dstLbl}, st1)
	}
}

// Materialize typed immediate operands (GPR with optional boxing, or f32/f64 FPR) into target registers.
func xaBeA64LoadImmTypedArgs(items any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (items == nil) {
		return st
	} else {
		it := alHead(items)
		rname := nth(0, it)
		op := nth(1, it)
		boxP := nth(2, it)
		rk := nth(3, it)
		gid := xaBeA64GprId(rname)
		if (gid >= 0) {
			return xaBeA64LoadImmTypedArgs(
				alTail(items),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64LoadOpGpr(op, gid, locMap, vmap, fr, boxP, dataMap, st),
			)
		} else {
			fid := xaBeA64FprId(rname)
			return xaBeA64LoadImmTypedArgs(
				alTail(items),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64LoadOpFprTyped(op, alStr(rk), fid, locMap, vmap, fr, dataMap, st),
			)
		}
	}
}

// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
func xaBeA64PartitionRetArgs(args any, rets any, valtbl any, gacc any, facc any) any {
	if (args == nil) {
		return alCons(reverse(gacc), reverse(facc))
	} else {
		op := alHead(args)
		rty := func() any { if pairp(rets) { return alHead(rets) }; return xaAirVOpType(op, valtbl) }()
		nrets := func() any { if pairp(rets) { return alTail(rets) }; return nil }()
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (rty == nil) { return "val" }; return rty }()))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return xaBeA64PartitionRetArgs(alTail(args), nrets, valtbl, gacc, alCons(alCons(op, rty), facc))
		} else {
			return xaBeA64PartitionRetArgs(alTail(args), nrets, valtbl, alCons(alCons(op, rty), gacc), facc)
		}
	}
}

// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
func xaBeA64TypedRegPairs(items any, regs any, rkSimdP any, vmap any, locMap any, regAcc any, immAcc any) any {
	if ((items == nil) || (regs == nil)) {
		return alCons(reverse(regAcc), reverse(immAcc))
	} else {
		it := alHead(items)
		op := alHead(it)
		ty := alTail(it)
		boxP := alEqual(alStr(ty), "val")
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (ty == nil) { return "val" }; return ty }()))
		itemSimdP := alAnd(rkSimdP, func() any { return alEq(rk, alSym("simd")) })
		rname := alHead(regs)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			loc0 := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
			loc := func() any { if (alTruthy(itemSimdP) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
			return xaBeA64TypedRegPairs(
				alTail(items),
				alTail(regs),
				rkSimdP,
				vmap,
				locMap,
				alCons(alCons(rname, loc), regAcc),
				immAcc,
			)
		} else {
			return xaBeA64TypedRegPairs(
				alTail(items),
				alTail(regs),
				rkSimdP,
				vmap,
				locMap,
				regAcc,
				alCons([]any{rname, op, boxP, ty}, immAcc),
			)
		}
	}
}

// Store multi-value GPR return values at indices 8..11 into thread-context mv-roots (`[x28 + 232..256]`).
func xaBeA64StoreMvExtraTyped(items any, idx any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (items == nil) {
		return st
	} else if (idx < 8) {
		return xaBeA64StoreMvExtraTyped(alTail(items), alWrap((idx + 1)), locMap, vmap, fr, dataMap, st)
	} else if (!alTruthy(xaBeA64MvOffOkP(idx))) {
		panic(alCat("A64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else {
		it := alHead(items)
		op := alHead(it)
		boxP := alEqual(alStr(alTail(it)), "val")
		tcOff := alWrap((232 + alWrap((8 * alWrap((idx - 8))))))
		return xaBeA64StoreMvExtraTyped(
			alTail(items),
			alWrap((idx + 1)),
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(op, 16, locMap, vmap, fr, boxP, dataMap, __th_1)
				return xaBeA64EmitStoreOff(alSym("x"), 16, 28, tcOff, 17, __th_2)
			}(),
		)
	}
}

// Lower `ret`: populate `d0..d7` and `x0..x7` (setting `[x28+216]`/`[x28+224]` for MV returns
// or sharing a single framed epilogue when multiple single-GPR 0-FP returns exist), run profiler exit + epilogue, and emit `ret`.
func xaBeA64EmitRet(bid any, args any, airFn any, ctx any, st any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	valtbl := xaAirFnValtbl(airFn)
	part := xaBeA64PartitionRetArgs(args, xaAirFnRets(airFn), valtbl, nil, nil)
	gprItems := alHead(part)
	fpItems := alTail(part)
	_fpChk := func() any { if alTruthy(xaBeA64FpRetCountOkP(xaListLen(fpItems))) { return nil }; return func() any { panic(alCat("A64 ret FP overflow: max 8 FP/SIMD return regs, got ", alStr(xaListLen(fpItems)))) }() }()
	tfp := []any{"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"}
	fpSp := func() any { if (fpItems == nil) { return alCons(nil, nil) }; return xaBeA64TypedRegPairs(fpItems, tfp, true, vmap, locMap, nil, nil) }()
	fpMovs := func() any { if (alHead(fpSp) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(fpSp), "x16") }()
	stFp := func() any {
		if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) {
			panic(alCat("A64 ret FP parcopy error: ", nth(1, fpMovs)))
		} else {
			__th_1 := st
			__th_2 := xaBeA64EmitParcopyMovs(fpMovs, fr, __th_1)
			return xaBeA64LoadImmTypedArgs(alTail(fpSp), locMap, vmap, fr, dataMap, __th_2)
		}
	}()
	ng := xaListLen(gprItems)
	noTcP := alAnd((alLen(ctx) > 14), func() any { return alAt(ctx, 14) })
	rawMvP := xaAirIntFnRawMvP(airFn)
	_rmvChk := func() any { if (alTruthy(rawMvP) && ((ng > 8) || (alWrap((ng + xaListLen(fpItems))) > 8))) { return func() any { panic(alCat("A64 raw-mv ret overflow: ng=", alStr(ng))) }() }; return nil }()
	epiInfo := func() any { if ((!alTruthy(rawMvP)) && (fpItems == nil) && (ng <= 1) && (alLen(ctx) > 12)) { return alAt(ctx, 12) }; return nil }()
	if (ng == 0) {
		s0 := xaBeA64Emit([]any{alSym("movz"), 0, 7, 0}, stFp)
		if ((!(epiInfo == nil)) && (!(bid == nth(0, epiInfo))) && alHas(nth(2, epiInfo), bid)) {
			return xaBeA64Emit([]any{alSym("b"), nth(1, epiInfo)}, s0)
		} else {
			s1 := func() any { if ((!(epiInfo == nil)) && (bid == nth(0, epiInfo))) { return xaBeA64Emit([]any{alSym("lbl"), nth(1, epiInfo)}, s0) }; return s0 }()
			s2 := func() any { if (alTruthy(noTcP) || alTruthy(rawMvP)) { return s1 }; return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, s1) }()
			__th_1 := s2
			__th_2 := xaBeA64EmitProfExit(fr, __th_1)
			__th_3 := xaBeA64EmitEpilogue(fr, __th_2)
			return xaBeA64Emit([]any{alSym("ret")}, __th_3)
		}
	} else if (ng == 1) {
		it0 := alHead(gprItems)
		a0 := alHead(it0)
		box0 := alEqual(alStr(alTail(it0)), "val")
		s0 := xaBeA64LoadOpGpr(a0, 0, locMap, vmap, fr, box0, dataMap, stFp)
		if ((!(epiInfo == nil)) && (!(bid == nth(0, epiInfo))) && alHas(nth(2, epiInfo), bid)) {
			return xaBeA64Emit([]any{alSym("b"), nth(1, epiInfo)}, s0)
		} else {
			s1 := func() any { if ((!(epiInfo == nil)) && (bid == nth(0, epiInfo))) { return xaBeA64Emit([]any{alSym("lbl"), nth(1, epiInfo)}, s0) }; return s0 }()
			s2 := func() any { if (alTruthy(noTcP) || alTruthy(rawMvP)) { return s1 }; return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, s1) }()
			__th_1 := s2
			__th_2 := xaBeA64EmitProfExit(fr, __th_1)
			__th_3 := xaBeA64EmitEpilogue(fr, __th_2)
			return xaBeA64Emit([]any{alSym("ret")}, __th_3)
		}
	} else {
		st1 := func() any { if alTruthy(rawMvP) { return stFp }; return xaBeA64StoreMvExtraTyped(gprItems, 0, locMap, vmap, fr, dataMap, stFp) }()
		tret := []any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"}
		mvPairs := xaBeA64TypedRegPairs(gprItems, tret, nil, vmap, locMap, nil, nil)
		regPairs := alHead(mvPairs)
		immItems := alTail(mvPairs)
		movs := func() any { if (regPairs == nil) { return nil }; return xaAirRaResolveParcopy(regPairs, "x16") }()
		st2 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("A64 ret MV parcopy error: ", nth(1, movs))) }() }; return xaBeA64EmitParcopyMovs(movs, fr, st1) }()
		st3 := xaBeA64LoadImmTypedArgs(immItems, locMap, vmap, fr, dataMap, st2)
		framelessP := xaBeA64FrFramelessP(fr)
		st4 := func() any {
			if (alTruthy(noTcP) || alTruthy(rawMvP)) {
				return st3
			} else if alTruthy(framelessP) {
				__th_1 := st3
				__th_2 := xaBeA64EmitImm64(16, ng, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 216}, __th_2)
				return xaBeA64Emit([]any{alSym("str-x"), 29, 28, 224}, __th_3)
			} else {
				__th_1 := st3
				__th_2 := xaBeA64EmitImm64(16, ng, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 216}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 29, 0}, __th_3)
				return xaBeA64Emit([]any{alSym("str-x"), 16, 28, 224}, __th_4)
			}
		}()
		__th_1 := st4
		__th_2 := xaBeA64EmitProfExit(fr, __th_1)
		__th_3 := xaBeA64EmitEpilogue(fr, __th_2)
		return xaBeA64Emit([]any{alSym("ret")}, __th_3)
	}
}

// Store extra multi-value `h.catch-ret` operands (indices 8..11) into `[x28 + 232..256]`.
func xaBeA64StoreMvExtra(args any, idx any, boxP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else if (idx < 8) {
		return xaBeA64StoreMvExtra(alTail(args), alWrap((idx + 1)), boxP, locMap, vmap, fr, dataMap, st)
	} else if (!alTruthy(xaBeA64MvOffOkP(idx))) {
		panic(alCat("A64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else {
		tcOff := alWrap((232 + alWrap((8 * alWrap((idx - 8))))))
		return xaBeA64StoreMvExtra(
			alTail(args),
			alWrap((idx + 1)),
			boxP,
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(alHead(args), 16, locMap, vmap, fr, boxP, dataMap, __th_1)
				return xaBeA64EmitStoreOff(alSym("x"), 16, 28, tcOff, 17, __th_2)
			}(),
		)
	}
}

// Split operands for MV `h.catch-ret` or `l.sys` into fixed-register parcopy pairs and immediate items.
func xaBeA64MvRegPairsTyped(args any, regs any, boxP any, locMap any, vmap any, regAcc any, immAcc any) any {
	if ((args == nil) || (regs == nil)) {
		return alCons(reverse(regAcc), reverse(immAcc))
	} else {
		op := alHead(args)
		rname := alHead(regs)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			loc := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
			return xaBeA64MvRegPairsTyped(
				alTail(args),
				alTail(regs),
				boxP,
				locMap,
				vmap,
				alCons(alCons(rname, loc), regAcc),
				immAcc,
			)
		} else {
			return xaBeA64MvRegPairsTyped(
				alTail(args),
				alTail(regs),
				boxP,
				locMap,
				vmap,
				regAcc,
				alCons([]any{rname, op, boxP, "val"}, immAcc),
			)
		}
	}
}

// Forward an active multi-value return across a frame-retaining tailcall by updating `[x28+224]`
// from `x29` to caller's saved `fp` (`[x29]`) before running epilogue and `ret`.
func xaBeA64EmitMvFwdEpilogue(fr any, st any) any {
	lskipR := xaBeA64NewLbl(".Lmvfw_", st)
	lskip := alHead(lskipR)
	__th_1 := alTail(lskipR)
	__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 224}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 29}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("bcond"), "ne", lskip}, __th_3)
	__th_5 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 29, 0}, __th_4)
	__th_6 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 224}, __th_5)
	__th_7 := xaBeA64Emit([]any{alSym("lbl"), lskip}, __th_6)
	__th_8 := xaBeA64EmitProfExit(fr, __th_7)
	__th_9 := xaBeA64EmitEpilogue(fr, __th_8)
	return xaBeA64Emit([]any{alSym("ret")}, __th_9)
}

// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its AArch64 `rt_tail_guard` descriptor code (0..21), or nil.
func xaBeA64RetguardCode(attrs any) any {
	a := xaAirVGetAttr(attrs, "ret-guard")
	if (a == nil) {
		return nil
	} else {
		k := alTail(a)
		if alEqual(k, "any") {
			return 0
		} else if alEqual(k, "fix") {
			return 1
		} else if alEqual(k, "f64") {
			return 2
		} else if (alEqual(k, "string") || alEqual(k, "str")) {
			return 3
		} else if (alEqual(k, "symbol") || alEqual(k, "sym")) {
			return 4
		} else if alEqual(k, "pair") {
			return 5
		} else if alEqual(k, "list") {
			return 6
		} else if alEqual(k, "vec") {
			return 7
		} else if alEqual(k, "map") {
			return 8
		} else if (alEqual(k, "closure") || alEqual(k, "clo") || alEqual(k, "fn")) {
			return 9
		} else if alEqual(k, "slice") {
			return 10
		} else if alEqual(k, "pid") {
			return 11
		} else if alEqual(k, "i64-vec") {
			return 12
		} else if alEqual(k, "f64-vec") {
			return 13
		} else if alEqual(k, "f32-vec") {
			return 14
		} else if alEqual(k, "i32-vec") {
			return 15
		} else if alEqual(k, "u8-vec") {
			return 16
		} else if alEqual(k, "number") {
			return 17
		} else if alEqual(k, "bigint") {
			return 18
		} else if alEqual(k, "future") {
			return 19
		} else if alEqual(k, "raw-f64-struct") {
			return 20
		} else if alEqual(k, "raw-i64-struct") {
			return 21
		} else if alEqual(k, "ext-bytes") {
			return 22
		} else if alEqual(k, "mut-bytes") {
			return 23
		} else {
			return nil
		}
	}
}

// Lower `tailcall.clo`: inline tag-4/arity check + true tail `br x16` (or `rt_tail_guard`) for matching closures,
// falling back to GC-staged `rt_call_clo` + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
func xaBeA64EmitTailcallClo(args any, attrs any, airFn any, ctx any, st any) any {
	opClo := alHead(args)
	cargs := alTail(args)
	argc := xaListLen(cargs)
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	valtbl := xaAirFnValtbl(airFn)
	tg := xaBeA64RetguardCode(attrs)
	lslowR := xaBeA64NewLbl(".Ltcslw_", st)
	lslow := alHead(lslowR)
	st1a := func() any {
		__th_1 := alTail(lslowR)
		__th_2 := xaBeA64LoadOpGpr(opClo, 16, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("and-bm"), 17, 16, 0, 2}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("cmp-i"), 17, 4}, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("bcond"), "ne", lslow}, __th_4)
		return xaBeA64Emit([]any{alSym("ldur-x"), 17, 16, 12}, __th_5)
	}()
	st1 := func() any {
		if (argc == 0) {
			return xaBeA64Emit([]any{alSym("cbnz"), 17, lslow}, st1a)
		} else if (argc <= 4095) {
			__th_1 := st1a
			__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), 17, argc}, __th_1)
			return xaBeA64Emit([]any{alSym("bcond"), "ne", lslow}, __th_2)
		} else {
			__th_1 := st1a
			__th_2 := xaBeA64EmitImm64(16, argc, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-r"), 17, 16}, __th_2)
			return xaBeA64Emit([]any{alSym("bcond"), "ne", lslow}, __th_3)
		}
	}()
	cloPair := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return []any{alCons("x9", xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))))} }; return nil }()
	st2 := xaBeA64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st1)
	st3 := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return st2 }; return xaBeA64LoadOpGpr(opClo, 9, locMap, vmap, fr, nil, dataMap, st2) }()
	st4a := func() any {
		__th_1 := st3
		__th_2 := xaBeA64EmitProfExit(fr, __th_1)
		return xaBeA64EmitEpilogue(fr, __th_2)
	}()
	st4 := func() any {
		if (tg == nil) {
			__th_1 := st4a
			__th_2 := xaBeA64Emit([]any{alSym("ldur-x"), 16, 9, 4}, __th_1)
			return xaBeA64Emit([]any{alSym("br"), 16}, __th_2)
		} else {
			__th_1 := st4a
			__th_2 := xaBeA64Emit([]any{alSym("ldur-x"), 10, 9, 4}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("movz"), 11, tg, 0}, __th_2)
			return xaBeA64Emit([]any{alSym("b"), "rt_tail_guard"}, __th_3)
		}
	}()
	st5 := func() any {
		__th_1 := st4
		__th_2 := xaBeA64Emit([]any{alSym("lbl"), lslow}, __th_1)
		__th_3 := xaBeA64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, __th_2)
		__th_4 := xaBeA64LoadOpGpr(opClo, 0, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeA64EmitImm64(1, argc, __th_4)
		__th_6 := xaBeA64EmitArgvPtr(2, argc, fr, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, __th_6)
		__th_8 := xaBeA64Emit([]any{alSym("bl"), "rt_call_clo"}, __th_7)
		return xaBeA64ScrubStageSlots(argc, fr, __th_8)
	}()
	if (tg == nil) {
		return xaBeA64EmitMvFwdEpilogue(fr, st5)
	} else {
		__th_1 := st5
		__th_2 := xaBeA64Emit([]any{alSym("movz"), 11, tg, 0}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("bl"), "rt_tail_guard_chk"}, __th_2)
		__th_4 := xaBeA64EmitProfExit(fr, __th_3)
		__th_5 := xaBeA64EmitEpilogue(fr, __th_4)
		return xaBeA64Emit([]any{alSym("ret")}, __th_5)
	}
}

// Lower a sparse `switch` terminator as a linear chain of `cmp` + `b.eq` arm checks.
func xaBeA64EmitSwitchArms(srcBid any, opScrut any, scrutValP any, arms any, defBref any, nextBid any, airFn any, ctx any, st any) any {
	if (arms == nil) {
		return xaBeA64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st)
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref := xaAirVOpArg2(arm)
		bname := xaAirVOpArg1(bref)
		dstBid := alGet(alAt(ctx, 7), bname)
		dstLbl := xaBeA64BlockLabel(alAt(ctx, 6), dstBid)
		fr := alAt(ctx, 4)
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		dataMap := alAt(ctx, 1)
		keyOp := func() any {
			if stringp(key) {
				return []any{alSym("imm-sym"), key}
			} else {
				return []any{alSym("imm-i"), key}
			}
		}()
		sg := func() any { if alEq(xaAirVOpTag(opScrut), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr)) }; return -1 }()
		movs := xaBeA64BrefEdgeMovs(bref, airFn, ctx)
		hasEc := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref)), func() any { return pairp(movs) })
		stCmp := func() any {
			if ((sg >= 0) &&
				numberp(key) &&
				alTruthy(func() any {
					kval := func() any { if alTruthy(scrutValP) { return func() any { if alTruthy(xaBeA64FixnumFits(key)) { return (key * 8) }; return nil }() }; return key }()
					return ((!(kval == nil)) && (kval >= 0) && (kval <= 4095))
				}())) {
				return xaBeA64Emit(
					[]any{
						alSym("cmp-i"),
						sg,
						func() any { if alTruthy(scrutValP) { return (key * 8) }; return key }(),
					},
					st,
				)
			} else if (sg >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadConstReg(keyOp, 16, scrutValP, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("cmp-r"), sg, 16}, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(opScrut, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64LoadConstReg(keyOp, 16, scrutValP, dataMap, __th_2)
				return xaBeA64Emit([]any{alSym("cmp-r"), 17, 16}, __th_3)
			}
		}()
		if (!alTruthy(hasEc)) {
			return xaBeA64EmitSwitchArms(
				srcBid,
				opScrut,
				scrutValP,
				alTail(arms),
				defBref,
				nextBid,
				airFn,
				ctx,
				xaBeA64Emit([]any{alSym("bcond"), "eq", dstLbl}, stCmp),
			)
		} else {
			lnxtR := xaBeA64NewLbl(".Lswn_", stCmp)
			lnxt := alHead(lnxtR)
			st2 := func() any {
				__th_1 := alTail(lnxtR)
				__th_2 := xaBeA64Emit([]any{alSym("bcond"), "ne", lnxt}, __th_1)
				__th_3 := xaBeA64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("b"), dstLbl}, __th_3)
				return xaBeA64Emit([]any{alSym("lbl"), lnxt}, __th_4)
			}()
			return xaBeA64EmitSwitchArms(
				srcBid,
				opScrut,
				scrutValP,
				alTail(arms),
				defBref,
				nextBid,
				airFn,
				ctx,
				st2,
			)
		}
	}
}

// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant sign-safe mask in [0, span),
// so the jump-table index is always in range and its bounds check is redundant.
func xaBeA64SwitchMaskedP(airFn any, bid any, nm any, span any) any {
	insts := xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(airFn), bid))
	return xaBeA64SwitchMaskedLoop(insts, alWrap((xaAirVNinsts(insts) - 1)), nm, span)
}

// Scans a block backwards for the definition of `nm` (see xa-be-a64-switch-masked-p). Narrow results stay
// sign-extended in their 64-bit register, so i8 masks must clear bit 7 (< 128); other integer types need < span.
func xaBeA64SwitchMaskedLoop(insts any, i any, nm any, span any) any {
	if (i < 0) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		dsts := xaAirInstDsts(ins)
		if (pairp(dsts) && alEqual(xaAirVDstName(alHead(dsts)), nm)) {
			args := xaAirInstArgs(ins)
			a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
			m := func() any { if (pairp(a1) && alEq(xaAirVOpTag(a1), alSym("imm-i"))) { return xaAirVOpArg1(a1) }; return nil }()
			dty := alStr(xaAirVDstType(alHead(dsts)))
			lim := func() any {
				if (alEqual(dty, "i64") || alEqual(dty, "i32") || alEqual(dty, "i16")) {
					return span
				} else if alEqual(dty, "i8") {
					if (span < 128) {
						return span
					} else {
						return 128
					}
				} else {
					return 0
				}
			}()
			return (alEqual(alStr(xaAirInstOp(ins)), "l.and") && numberp(m) && (m >= 0) && (m < lim))
		} else {
			return xaBeA64SwitchMaskedLoop(insts, alWrap((i - 1)), nm, span)
		}
	}
}

// Assign direct block labels (when edge-copy-free) or trampoline labels for each distinct jump-table switch key.
func xaBeA64JtblPrepArms(srcBid any, arms any, kmap any, tramps any, airFn any, ctx any, st any) any {
	if (arms == nil) {
		return []any{kmap, reverse(tramps), st}
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref0 := xaAirVOpArg2(arm)
		bjoinM := alAt(ctx, 9)
		bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeA64ResolveBref(bref0, bjoinM, 6) }()
		if alHas(kmap, key) {
			return xaBeA64JtblPrepArms(srcBid, alTail(arms), kmap, tramps, airFn, ctx, st)
		} else {
			bname := xaAirVOpArg1(bref)
			dstBid := alGet(alAt(ctx, 7), bname)
			dstLbl := xaBeA64BlockLabel(alAt(ctx, 6), dstBid)
			movs := xaBeA64BrefEdgeMovs(bref, airFn, ctx)
			hasEc := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(bref)), func() any { return pairp(movs) })
			directLbl := func() any { if ((!alTruthy(hasEc)) && (alLen(ctx) > 11) && (!(alAt(ctx, 11) == nil))) { return alGet(alAt(ctx, 11), dstBid) }; return nil }()
			if (!(directLbl == nil)) {
				return xaBeA64JtblPrepArms(srcBid, alTail(arms), alPut(kmap, key, directLbl), tramps, airFn, ctx, st)
			} else {
				lp := xaBeA64NewDataLbl("xjta_", st)
				tlbl := alHead(lp)
				return xaBeA64JtblPrepArms(
					srcBid,
					alTail(arms),
					alPut(kmap, key, tlbl),
					alCons([]any{tlbl, bref, dstLbl}, tramps),
					airFn,
					ctx,
					alTail(lp),
				)
			}
		}
	}
}

// Emit contiguous 8-byte label address entries in `.data` for a dense switch jump table.
func xaBeA64EmitJtblData(cur any, lim any, kmap any, defTarget any, cm any) any {
	if (cur >= lim) {
		return cm
	} else {
		hit := alGet(kmap, cur)
		return xaBeA64EmitJtblData(
			(cur + 1),
			lim,
			kmap,
			defTarget,
			xaCmodEmitData([]any{47, func() any { if (hit == nil) { return defTarget }; return hit }()}, cm),
		)
	}
}

// Emit per-arm jump-table landing pads that run SSA edge copies before branching to the target block.
func xaBeA64EmitJtblTramps(srcBid any, tramps any, airFn any, ctx any, st any) any {
	if (tramps == nil) {
		return st
	} else {
		tr := alHead(tramps)
		tlbl := nth(0, tr)
		bref := nth(1, tr)
		dstLbl := nth(2, tr)
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("lbl"), tlbl}, __th_1)
			__th_3 := xaBeA64EmitEdgeCopies(srcBid, bref, airFn, ctx, __th_2)
			return xaBeA64Emit([]any{alSym("b"), dstLbl}, __th_3)
		}()
		return xaBeA64EmitJtblTramps(srcBid, alTail(tramps), airFn, ctx, st1)
	}
}

// Lower a dense integer `switch` into an O(1) jump table (`adr-lbl`, `ldr-rx [x16, idx, lsl #3]`, `br x16`)
// using direct register indexing, masked bounds elision, and zero-trampoline direct block labels where possible.
func xaBeA64EmitSwitchJtbl(srcBid any, info any, nextBid any, airFn any, ctx any, st any) any {
	opScrut := nth(0, info)
	scrutValP := nth(1, info)
	mn := nth(2, info)
	span := nth(3, info)
	arms := nth(4, info)
	bjoinM := alAt(ctx, 9)
	defBref := func() any { if (bjoinM == nil) { return nth(5, info) }; return xaBeA64ResolveBref(nth(5, info), bjoinM, 6) }()
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	defBid := alGet(alAt(ctx, 7), xaAirVOpArg1(defBref))
	defLocalLbl := xaBeA64BlockLabel(alAt(ctx, 6), defBid)
	defMovs := xaBeA64BrefEdgeMovs(defBref, airFn, ctx)
	defHasEc := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(defBref)), func() any { return pairp(defMovs) })
	directDefLbl := func() any { if ((!alTruthy(defHasEc)) && (alLen(ctx) > 11) && (!(alAt(ctx, 11) == nil))) { return alGet(alAt(ctx, 11), defBid) }; return nil }()
	dtR := func() any { if (!(directDefLbl == nil)) { return alCons(directDefLbl, st) }; return xaBeA64NewDataLbl("xjtd_", st) }()
	defTarget := alHead(dtR)
	defBrLbl := func() any { if (!(directDefLbl == nil)) { return defLocalLbl }; return defTarget }()
	pr := xaBeA64JtblPrepArms(srcBid, arms, map[any]any{}, nil, airFn, ctx, alTail(dtR))
	kmap := nth(0, pr)
	tramps := nth(1, pr)
	st1 := nth(2, pr)
	jlp := xaBeA64NewDataLbl("xjtbl_", st1)
	jtblLbl := alHead(jlp)
	st2 := alTail(jlp)
	cm1 := func() any {
		__th_1 := nth(2, st2)
		__th_2 := xaCmodEmitData([]any{50}, __th_1)
		__th_3 := xaCmodEmitData([]any{0, jtblLbl}, __th_2)
		return xaBeA64EmitJtblData(mn, (mn + span), kmap, defTarget, __th_3)
	}()
	st3 := []any{nth(0, st2), nth(1, st2), cm1}
	sg := func() any { if alEq(xaAirVOpTag(opScrut), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr)) }; return -1 }()
	st4 := func() any {
		if ((mn == 0) &&
			(!alTruthy(scrutValP)) &&
			(sg >= 0) &&
			(sg < 31) &&
			(!(sg == 16)) &&
			(!(sg == 17))) {
			sChk := func() any {
				if alTruthy(xaBeA64SwitchMaskedP(airFn, srcBid, xaAirVOpArg1(opScrut), span)) {
					return st3
				} else {
					__th_1 := st3
					__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), sg, span}, __th_1)
					return xaBeA64Emit([]any{alSym("bcond"), "cs", defBrLbl}, __th_2)
				}
			}()
			__th_1 := sChk
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, jtblLbl}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldr-rx"), 16, 16, sg, 1}, __th_2)
			return xaBeA64Emit([]any{alSym("br"), 16}, __th_3)
		} else {
			sLd := xaBeA64LoadOpGpr(opScrut, 17, locMap, vmap, fr, nil, dataMap, st3)
			sUn := func() any {
				if alTruthy(scrutValP) {
					__th_1 := sLd
					__th_2 := xaBeA64Emit([]any{alSym("tst-bm"), 17, 0, 2}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("bcond"), "ne", defBrLbl}, __th_2)
					return xaBeA64Emit([]any{alSym("sbfm"), 17, 17, 3, 63}, __th_3)
				} else {
					return sLd
				}
			}()
			sRb := func() any { if alEqual(mn, 0) { return sUn }; return xaBeA64EmitAddOff(17, 17, (0 - mn), 16, sUn) }()
			__th_1 := sRb
			__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), 17, span}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("bcond"), "cs", defBrLbl}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, jtblLbl}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("ldr-rx"), 16, 16, 17, 1}, __th_4)
			return xaBeA64Emit([]any{alSym("br"), 16}, __th_5)
		}
	}()
	st5 := xaBeA64EmitJtblTramps(srcBid, tramps, airFn, ctx, st4)
	if (!(directDefLbl == nil)) {
		return st5
	} else {
		__th_1 := st5
		__th_2 := xaBeA64Emit([]any{alSym("lbl"), defTarget}, __th_1)
		return xaBeA64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, __th_2)
	}
}

// Construct a `bcond`, `cbz`/`cbnz`, or `tbz`/`tbnz` branch instruction depending on `zreg`.
func xaBeA64MkCondBr(cc any, zreg any, lbl any) any {
	if (zreg == nil) {
		return []any{alSym("bcond"), cc, lbl}
	} else if pairp(zreg) {
		return []any{
			func() any { if alEqual(cc, "eq") { return alSym("tbz") }; return alSym("tbnz") }(),
			alHead(zreg),
			alTail(zreg),
			lbl,
		}
	} else {
		return []any{
			func() any { if alEqual(cc, "eq") { return alSym("cbz") }; return alSym("cbnz") }(),
			zreg,
			lbl,
		}
	}
}

// Emit a conditional branch (`bcond`/`cbz`/`tbz`) with fallthrough optimization and minimal edge-copy blocks.
func xaBeA64EmitCondBrCore(cc any, zreg any, bid any, tbref0 any, fbref0 any, nextBid any, airFn any, ctx any, st any) any {
	blkLblMap := alAt(ctx, 6)
	bmap := alAt(ctx, 7)
	bjoinM := alAt(ctx, 9)
	tbref := func() any { if (bjoinM == nil) { return tbref0 }; return xaBeA64ResolveBref(tbref0, bjoinM, 6) }()
	fbref := func() any { if (bjoinM == nil) { return fbref0 }; return xaBeA64ResolveBref(fbref0, bjoinM, 6) }()
	tbid := alGet(bmap, xaAirVOpArg1(tbref))
	fbid := alGet(bmap, xaAirVOpArg1(fbref))
	tlbl := xaBeA64BlockLabel(blkLblMap, tbid)
	flbl := xaBeA64BlockLabel(blkLblMap, fbid)
	tmovs := xaBeA64BrefEdgeMovs(tbref, airFn, ctx)
	fmovs := xaBeA64BrefEdgeMovs(fbref, airFn, ctx)
	tecP := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(tbref)), func() any { return pairp(tmovs) })
	fecP := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(fbref)), func() any { return pairp(fmovs) })
	invCc := xaBeA64InvertCc(cc)
	if ((!alTruthy(tecP)) && (!alTruthy(fecP))) {
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), st)
		} else if ((!(nextBid == nil)) && (tbid == nextBid)) {
			return xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, flbl), st)
		} else {
			__th_1 := st
			__th_2 := xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), __th_1)
			return xaBeA64Emit([]any{alSym("b"), flbl}, __th_2)
		}
	} else if (alTruthy(tecP) && (!alTruthy(fecP))) {
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, flbl), __th_1)
			return xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
		}()
		if ((!(nextBid == nil)) && (tbid == nextBid)) {
			return st1
		} else {
			return xaBeA64Emit([]any{alSym("b"), tlbl}, st1)
		}
	} else if ((!alTruthy(tecP)) && alTruthy(fecP)) {
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit(xaBeA64MkCondBr(cc, zreg, tlbl), __th_1)
			return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2)
		}()
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return st1
		} else {
			return xaBeA64Emit([]any{alSym("b"), flbl}, st1)
		}
	} else {
		lfR := xaBeA64NewLbl(".Lbrf_", st)
		lf := alHead(lfR)
		st1 := func() any {
			__th_1 := alTail(lfR)
			__th_2 := xaBeA64Emit(xaBeA64MkCondBr(invCc, zreg, lf), __th_1)
			__th_3 := xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("b"), tlbl}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("lbl"), lf}, __th_4)
			return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_5)
		}()
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return st1
		} else {
			return xaBeA64Emit([]any{alSym("b"), flbl}, st1)
		}
	}
}

// Emit a flag-based conditional branch (`bcond`) with edge copies and fallthrough handling.
func xaBeA64EmitCcBr(cc any, bid any, tbref any, fbref any, nextBid any, airFn any, ctx any, st any) any {
	return xaBeA64EmitCondBrCore(cc, nil, bid, tbref, fbref, nextBid, airFn, ctx, st)
}

// Emit a zero-test (`cbz`/`cbnz`) or bit-test (`tbz`/`tbnz`) conditional branch with edge copies.
func xaBeA64EmitZBr(cc any, zreg any, bid any, tbref any, fbref any, nextBid any, airFn any, ctx any, st any) any {
	return xaBeA64EmitCondBrCore(cc, zreg, bid, tbref, fbref, nextBid, airFn, ctx, st)
}

// Emit the 2-branch NZCV sequence required for compound AArch64 float predicates (`ueq`, `one`) after `fcmp-d`.
func xaBeA64EmitFcmp2Br(pred any, bid any, tbref0 any, fbref0 any, nextBid any, airFn any, ctx any, st any) any {
	blkLblMap := alAt(ctx, 6)
	bmap := alAt(ctx, 7)
	bjoinM := alAt(ctx, 9)
	tbref := func() any { if (bjoinM == nil) { return tbref0 }; return xaBeA64ResolveBref(tbref0, bjoinM, 6) }()
	fbref := func() any { if (bjoinM == nil) { return fbref0 }; return xaBeA64ResolveBref(fbref0, bjoinM, 6) }()
	tbid := alGet(bmap, xaAirVOpArg1(tbref))
	fbid := alGet(bmap, xaAirVOpArg1(fbref))
	tlbl := xaBeA64BlockLabel(blkLblMap, tbid)
	flbl := xaBeA64BlockLabel(blkLblMap, fbid)
	tmovs := xaBeA64BrefEdgeMovs(tbref, airFn, ctx)
	fmovs := xaBeA64BrefEdgeMovs(fbref, airFn, ctx)
	tecP := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(tbref)), func() any { return pairp(tmovs) })
	fecP := alOr(xaBeA64EdgeHasConstP(xaAirVOpArg2(fbref)), func() any { return pairp(fmovs) })
	trR := func() any { if alTruthy(tecP) { return xaBeA64NewLbl(".Lft_", st) }; return alCons(tlbl, st) }()
	tEdge := alHead(trR)
	frR := func() any { if alTruthy(fecP) { return xaBeA64NewLbl(".Lff_", alTail(trR)) }; return alCons(flbl, alTail(trR)) }()
	fEdge := alHead(frR)
	s0 := alTail(frR)
	s1 := func() any {
		if alEqual(pred, "ueq") {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("bcond"), "eq", tEdge}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("bcond"), "vs", tEdge}, __th_2)
			return xaBeA64Emit([]any{alSym("b"), fEdge}, __th_3)
		} else {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("bcond"), "mi", tEdge}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("bcond"), "gt", tEdge}, __th_2)
			return xaBeA64Emit([]any{alSym("b"), fEdge}, __th_3)
		}
	}()
	s2 := func() any {
		if alTruthy(tecP) {
			st1 := func() any {
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("lbl"), tEdge}, __th_1)
				return xaBeA64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
			}()
			if ((!(nextBid == nil)) && (tbid == nextBid) && (!alTruthy(fecP))) {
				return st1
			} else {
				return xaBeA64Emit([]any{alSym("b"), tlbl}, st1)
			}
		} else {
			return s1
		}
	}()
	if alTruthy(fecP) {
		st2 := func() any {
			__th_1 := s2
			__th_2 := xaBeA64Emit([]any{alSym("lbl"), fEdge}, __th_1)
			return xaBeA64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2)
		}()
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return st2
		} else {
			return xaBeA64Emit([]any{alSym("b"), flbl}, st2)
		}
	} else {
		return s2
	}
}

// Count vreg uses inside a `blk-ref` or `sw-arm` argument list without worklist consing.
// local
func xaBeA64CountBargs(ops any, m any) any {
	if (ops == nil) {
		return m
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			vn := xaAirVOpArg1(op)
			cnt := alGet(m, vn)
			return xaBeA64CountBargs(
				alTail(ops),
				alPut(m, vn, func() any { if (cnt == nil) { return 1 }; return alWrap((cnt + 1)) }()),
			)
		} else {
			return xaBeA64CountBargs(alTail(ops), m)
		}
	}
}

// Direct traversal counting vreg uses across operands, block refs, and switch arms.
func xaBeA64CountOpsWl(wl any, m any) any {
	if (wl == nil) {
		return m
	} else {
		op := alHead(wl)
		rest := alTail(wl)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("var")) {
			vn := xaAirVOpArg1(op)
			cnt := alGet(m, vn)
			return xaBeA64CountOpsWl(
				rest,
				alPut(m, vn, func() any { if (cnt == nil) { return 1 }; return alWrap((cnt + 1)) }()),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			return xaBeA64CountOpsWl(rest, xaBeA64CountBargs(xaAirVOpArg2(op), m))
		} else if alEq(tag, alSym("sw-arm")) {
			return xaBeA64CountOpsWl(rest, xaBeA64CountBargs(xaAirVOpArg2(xaAirVOpArg2(op)), m))
		} else {
			return xaBeA64CountOpsWl(rest, m)
		}
	}
}

// Accumulate vreg use counts across all instructions in a block.
func xaBeA64CountInstsUses(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaBeA64CountInstsUses(insts, alWrap((i + 1)), n, xaBeA64CountOpsWl(xaAirInstArgs(ins), m))
	}
}

// Compute per-vreg use counts across a function to enable `tbz`/`tst`/`cbz`/compare+branch fusion.
func xaBeA64CountFnUsesBlks(blks any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		m1 := xaBeA64CountInstsUses(insts, 0, xaAirVNinsts(insts), m)
		tm := xaAirBlkTerm(blk)
		m2 := func() any { if (tm == nil) { return m1 }; return xaBeA64CountOpsWl(xaAirTermArgs(tm), m1) }()
		return xaBeA64CountFnUsesBlks(blks, alWrap((i + 1)), n, m2)
	}
}

// Find the bit index `k` of a power-of-two unsigned integer, or nil if not a single set bit.
func xaBeA64Pow2BitLoop(u any, k any) any {
	if (k >= 64) {
		return nil
	} else if alEqual(u, 1) {
		return k
	} else if (alMod(u, 2) == 1) {
		return nil
	} else {
		return xaBeA64Pow2BitLoop(alDiv(u, 2), alWrap((k + 1)))
	}
}

// Return the bit position `0..63` if an integer constant is a single power of two (eligible for `tbz`/`tbnz`), else nil.
func xaBeA64Pow2Bit(val any) any {
	if ((!numberp(val)) || f64p(val)) {
		return nil
	} else {
		u := alMod(val, alBigInt("18446744073709551616"))
		if (u <= 0) {
			return nil
		} else {
			return xaBeA64Pow2BitLoop(u, 0)
		}
	}
}

// Map an AIR integer type (`i8`/`i16`/`i32`/`i64`) to its bit width for masking and bit-test fusion guards.
func xaBeA64TypeBitWidth(ty any) any {
	s := alStr(ty)
	if alEqual(s, "i8") {
		return 8
	} else if alEqual(s, "i16") {
		return 16
	} else if alEqual(s, "i32") {
		return 32
	} else {
		return 64
	}
}

// Pattern-match `m = l.and x, (1<<k); c = l.eq/ne m, (0|1<<k); br c` for 3-op fusion into a single `tbz`/`tbnz`.
func xaBeA64BrefVarCountLoop(cname any, ops any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		return xaBeA64BrefVarCountLoop(
			cname,
			alTail(ops),
			func() any { if (alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), cname)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
func xaBeA64BrefSubstSafeLoop(cname any, bparams any, ops any) any {
	if ((bparams == nil) || (ops == nil)) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(ops)), cname) &&
		alTruthy(xaAirVTypeIsP(xaAirVParamType(alHead(bparams)), "val"))) {
		return nil
	} else {
		return xaBeA64BrefSubstSafeLoop(cname, alTail(bparams), alTail(ops))
	}
}

// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
func xaBeA64BrefSubstSafeP(cname any, bref any, airFn any, bmap any) any {
	bname := xaAirVOpArg1(bref)
	bargs := xaAirVOpArg2(bref)
	if (bargs == nil) {
		return true
	} else {
		dstBid := alGet(bmap, bname)
		dblk := xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid)
		return xaBeA64BrefSubstSafeLoop(cname, xaAirBlkParams(dblk), bargs)
	}
}

// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
func xaBeA64BrefSubstArgs(cname any, immVal any, ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		return xaBeA64BrefSubstArgs(
			cname,
			immVal,
			alTail(ops),
			alCons(func() any { if (alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), cname)) { return []any{alSym("imm-i"), immVal} }; return op }(), acc),
		)
	}
}

// Check whether `cname` appears anywhere in a block reference's argument list without allocating.
// local
func xaBeA64BrefHasVarP(cname any, ops any) any {
	if (ops == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(ops)), cname)) {
		return true
	} else {
		return xaBeA64BrefHasVarP(cname, alTail(ops))
	}
}

// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
func xaBeA64BrefSubst(cname any, immVal any, bref any) any {
	bargs := xaAirVOpArg2(bref)
	if ((bargs == nil) || (!(alTruthy(xaBeA64BrefHasVarP(cname, bargs))))) {
		return bref
	} else {
		return []any{alSym("blk-ref"), xaAirVOpArg1(bref), xaBeA64BrefSubstArgs(cname, immVal, bargs, nil)}
	}
}

// Verify that condition variable `cname` is consumed only by this `br` (plus type-safe edge-arg uses that can be substituted).
func xaBeA64BrCondOnlyInTermP(cname any, targs any, useCntM any, airFn any, bmap any, fromBjoinP any) any {
	uc := xaBeA64UseCntGet(useCntM, cname)
	tbref := nth(1, targs)
	fbref := nth(2, targs)
	nt := func() any { if alTruthy(fromBjoinP) { return 0 }; return xaBeA64BrefVarCountLoop(cname, xaAirVOpArg2(tbref), 0) }()
	nf := func() any { if alTruthy(fromBjoinP) { return 0 }; return xaBeA64BrefVarCountLoop(cname, xaAirVOpArg2(fbref), 0) }()
	ne := alWrap((nt + nf))
	return alAnd(
		(!(uc == nil)),
		func() any {
			return alAnd(
				(uc == alWrap((1 + ne))),
				func() any {
					return alOr(
						(ne == 0),
						func() any {
							return alAnd(
								(!(airFn == nil)),
								func() any {
									return alAnd(
										xaBeA64BrefSubstSafeP(cname, tbref, airFn, bmap),
										func() any {
											return xaBeA64BrefSubstSafeP(cname, fbref, airFn, bmap)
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

// Pattern-match `l.and x, (1 << bit)` + `l.eq`/`l.ne 0|mask` + `br` for fusion into AArch64 `tbz`/`tbnz`, or nil.
func xaBeA64MatchTbzBrEx(insts any, ni any, term any, useCntM any, airFn any, bmap any, fromBjoinP any) any {
	if ((ni < 2) || (term == nil) || (!(alEqual(xaBeA64OpStr(xaAirTermOp(term)), "br")))) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return nil
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
			lop := xaBeA64OpStr(xaAirInstOp(lastIns))
			ldsts := xaAirInstDsts(lastIns)
			if ((!(alEqual(lop, "l.eq") || alEqual(lop, "l.ne"))) ||
				(!pairp(ldsts)) ||
				(!(alTail(ldsts) == nil)) ||
				(!(alEqual(xaAirVDstName(alHead(ldsts)), cname))) ||
				(!(alTruthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP))))) {
				return nil
			} else {
				prevIns := xaAirVInstAt(insts, alWrap((ni - 2)))
				pop := xaBeA64OpStr(xaAirInstOp(prevIns))
				pdsts := xaAirInstDsts(prevIns)
				if ((!(alEqual(pop, "l.and"))) || (!pairp(pdsts)) || (!(alTail(pdsts) == nil))) {
					return nil
				} else {
					mname := xaAirVDstName(alHead(pdsts))
					muc := xaBeA64UseCntGet(useCntM, mname)
					largs := xaAirInstArgs(lastIns)
					la0 := nth(0, largs)
					la1 := nth(1, largs)
					cmpVal := func() any {
						if (alEq(xaAirVOpTag(la0), alSym("var")) &&
							alEqual(xaAirVOpArg1(la0), mname) &&
							alEq(xaAirVOpTag(la1), alSym("imm-i"))) {
							return xaAirVOpArg1(la1)
						} else if (alEq(xaAirVOpTag(la1), alSym("var")) &&
							alEqual(xaAirVOpArg1(la1), mname) &&
							alEq(xaAirVOpTag(la0), alSym("imm-i"))) {
							return xaAirVOpArg1(la0)
						} else {
							return nil
						}
					}()
					if ((muc == nil) || (!(muc == 1)) || (cmpVal == nil) || (!numberp(cmpVal)) || f64p(cmpVal)) {
						return nil
					} else {
						pargs := xaAirInstArgs(prevIns)
						pa0 := nth(0, pargs)
						pa1 := nth(1, pargs)
						b0 := func() any { if alEq(xaAirVOpTag(pa1), alSym("imm-i")) { return xaBeA64Pow2Bit(xaAirVOpArg1(pa1)) }; return nil }()
						b1 := func() any { if ((b0 == nil) && alEq(xaAirVOpTag(pa0), alSym("imm-i"))) { return xaBeA64Pow2Bit(xaAirVOpArg1(pa0)) }; return nil }()
						bit := func() any { if (!(b0 == nil)) { return b0 }; return b1 }()
						maskVal := func() any {
							if (!(b0 == nil)) {
								return xaAirVOpArg1(pa1)
							} else if (!(b1 == nil)) {
								return xaAirVOpArg1(pa0)
							} else {
								return nil
							}
						}()
						srcOp := func() any { if (!(b0 == nil)) { return pa0 }; return pa1 }()
						bw := xaBeA64TypeBitWidth(xaAirVDstType(alHead(pdsts)))
						if ((bit == nil) || (bit >= bw)) {
							return nil
						} else {
							wmod := func() any {
								__xar_case_k := bw
								switch __xar_case_k {
								case 8:
									return 256
								case 16:
									return 65536
								case 32:
									return 4294967296
								default:
									return alBigInt("18446744073709551616")
								}
							}()
							ucmp := alMod(cmpVal, wmod)
							umsk := alMod(maskVal, wmod)
							if alEqual(ucmp, 0) {
								return []any{func() any { if alEqual(lop, "l.eq") { return "eq" }; return "ne" }(), srcOp, bit}
							} else if alEqual(ucmp, umsk) {
								return []any{func() any { if alEqual(lop, "l.eq") { return "ne" }; return "eq" }(), srcOp, bit}
							} else {
								return nil
							}
						}
					}
				}
			}
		}
	}
}

// Match a `tbz`/`tbnz`-fusible bit test and branch without edge-argument substitution context.
func xaBeA64MatchTbzBr(insts any, ni any, term any, useCntM any) any {
	return xaBeA64MatchTbzBrEx(insts, ni, term, useCntM, nil, nil, nil)
}

// Lower a matched single-bit mask+compare+branch directly into `tbz`/`tbnz`.
func xaBeA64LowerTbzBr(cc any, srcOp any, bit any, bid any, term any, nextBid any, airFn any, ctx any, st any) any {
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeA64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeA64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	sg := func() any { if alEq(xaAirVOpTag(srcOp), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr)) }; return -1 }()
	treg := func() any { if (sg >= 0) { return sg }; return 16 }()
	st1 := func() any { if (sg >= 0) { return st }; return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st) }()
	return xaBeA64EmitZBr(cc, alCons(treg, bit), bid, tbref, fbref, nextBid, airFn, ctx, st1)
}

// Pattern-match `m = l.and x, mask; c = l.eq/ne m, 0; br c` for fusion into `tst-bm`/`tst-r` + `bcond`.
func xaBeA64MatchTstBrEx(insts any, ni any, term any, useCntM any, ctx any, airFn any, fromBjoinP any) any {
	if ((ni < 2) || (term == nil) || (!(alEqual(xaBeA64OpStr(xaAirTermOp(term)), "br")))) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return nil
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
			lop := xaBeA64OpStr(xaAirInstOp(lastIns))
			ldsts := xaAirInstDsts(lastIns)
			if ((!(alEqual(lop, "l.eq") || alEqual(lop, "l.ne"))) ||
				(!pairp(ldsts)) ||
				(!(alTail(ldsts) == nil)) ||
				(!(alEqual(xaAirVDstName(alHead(ldsts)), cname))) ||
				(!(alTruthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, alAt(ctx, 7), fromBjoinP))))) {
				return nil
			} else {
				prevIns := xaAirVInstAt(insts, alWrap((ni - 2)))
				pop := xaBeA64OpStr(xaAirInstOp(prevIns))
				pdsts := xaAirInstDsts(prevIns)
				if ((!(alEqual(pop, "l.and"))) || (!pairp(pdsts)) || (!(alTail(pdsts) == nil))) {
					return nil
				} else {
					mname := xaAirVDstName(alHead(pdsts))
					muc := xaBeA64UseCntGet(useCntM, mname)
					largs := xaAirInstArgs(lastIns)
					la0 := nth(0, largs)
					la1 := nth(1, largs)
					zP := ((alEq(xaAirVOpTag(la0), alSym("var")) &&
							alEqual(xaAirVOpArg1(la0), mname) &&
							alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(la1), 0)) ||
						(alEq(xaAirVOpTag(la1), alSym("var")) &&
							alEqual(xaAirVOpArg1(la1), mname) &&
							alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
							alEqual(xaAirVOpArg1(la0), 0)))
					if ((muc == nil) || (!(muc == 1)) || (!alTruthy(zP))) {
						return nil
					} else {
						pargs := xaAirInstArgs(prevIns)
						pa0 := nth(0, pargs)
						pa1 := nth(1, pargs)
						cc := func() any { if alEqual(lop, "l.eq") { return "eq" }; return "ne" }()
						bw := xaBeA64TypeBitWidth(xaAirVDstType(alHead(pdsts)))
						wmod := func() any {
							__xar_case_k := bw
							switch __xar_case_k {
							case 8:
								return 256
							case 16:
								return 65536
							case 32:
								return 4294967296
							default:
								return alBigInt("18446744073709551616")
							}
						}()
						i1P := (alEq(xaAirVOpTag(pa1), alSym("imm-i")) &&
							numberp(xaAirVOpArg1(pa1)) &&
							(!f64p(xaAirVOpArg1(pa1))))
						i0P := ((!alTruthy(i1P)) &&
							alEq(xaAirVOpTag(pa0), alSym("imm-i")) &&
							numberp(xaAirVOpArg1(pa0)) &&
							(!f64p(xaAirVOpArg1(pa0))))
						srcOp := func() any {
							if alTruthy(i1P) {
								return pa0
							} else if alTruthy(i0P) {
								return pa1
							} else {
								return nil
							}
						}()
						rawMask := func() any {
							if alTruthy(i1P) {
								return xaAirVOpArg1(pa1)
							} else if alTruthy(i0P) {
								return xaAirVOpArg1(pa0)
							} else {
								return nil
							}
						}()
						umsk := func() any { if (rawMask == nil) { return nil }; return alMod(rawMask, wmod) }()
						bm := func() any { if ((umsk == nil) || alEqual(umsk, 0)) { return nil }; return xaBeA64EncodeBitmask(umsk) }()
						if (!(bm == nil)) {
							return []any{alSym("bm"), cc, srcOp, bm}
						} else if (bw == 64) {
							locMap := alAt(ctx, 2)
							vmap := alAt(ctx, 3)
							fr := alAt(ctx, 4)
							g0 := func() any { if alEq(xaAirVOpTag(pa0), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(pa0), locMap, vmap, fr)) }; return -1 }()
							g1 := func() any { if alEq(xaAirVOpTag(pa1), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(pa1), locMap, vmap, fr)) }; return -1 }()
							if ((g0 >= 0) || (g1 >= 0) || alTruthy(i0P) || alTruthy(i1P)) {
								return []any{alSym("rr"), cc, pa0, pa1, g0, g1}
							} else {
								return nil
							}
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// Match a `tst-bm`/`tst-r`-fusible mask test and branch without edge-argument substitution context.
func xaBeA64MatchTstBr(insts any, ni any, term any, useCntM any, ctx any) any {
	return xaBeA64MatchTstBrEx(insts, ni, term, useCntM, ctx, nil, nil)
}

// Lower a matched bitmask-test+branch into `tst-bm`/`tst-bm0`/`tst-r` followed by conditional branch.
func xaBeA64LowerTstBr(m any, bid any, term any, nextBid any, airFn any, ctx any, st any) any {
	kind := nth(0, m)
	cc := nth(1, m)
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeA64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeA64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	if alEq(kind, alSym("bm")) {
		srcOp := nth(2, m)
		bm := nth(3, m)
		sg := func() any { if alEq(xaAirVOpTag(srcOp), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr)) }; return -1 }()
		r0 := func() any { if (sg >= 0) { return sg }; return 16 }()
		st1 := func() any { if (sg >= 0) { return st }; return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st) }()
		top := func() any { if (nth(0, bm) == 1) { return alSym("tst-bm") }; return alSym("tst-bm0") }()
		st2 := xaBeA64Emit([]any{top, r0, nth(1, bm), nth(2, bm)}, st1)
		return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st2)
	} else {
		pa0 := nth(2, m)
		pa1 := nth(3, m)
		g0 := nth(4, m)
		g1 := nth(5, m)
		if (g0 >= 0) {
			r1 := func() any { if (g1 >= 0) { return g1 }; return 17 }()
			__th_1 := func() any { if (g1 >= 0) { return st }; return xaBeA64LoadOpGpr(pa1, 17, locMap, vmap, fr, nil, dataMap, st) }()
			__th_2 := xaBeA64Emit([]any{alSym("tst-r"), g0, r1}, __th_1)
			return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_2)
		} else if (g1 >= 0) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(pa0, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("tst-r"), 16, g1}, __th_2)
			return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_3)
		} else if alEq(xaAirVOpTag(pa1), alSym("imm-i")) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(pa0, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64LoadOpGpr(pa1, 17, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("tst-r"), 16, 17}, __th_3)
			return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_4)
		} else {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(pa1, 16, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64LoadOpGpr(pa0, 17, locMap, vmap, fr, nil, dataMap, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("tst-r"), 16, 17}, __th_3)
			return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_4)
		}
	}
}

// Check if a block's `br` consumes a single-use flag from the immediately preceding cmp/fcmp/ovf instruction.
func xaBeA64FusibleBrPEx(insts any, ni any, term any, useCntM any, airFn any, bmap any, fromBjoinP any) any {
	if ((ni <= 0) || (term == nil) || (!(alEqual(xaBeA64OpStr(xaAirTermOp(term)), "br")))) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return nil
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
			lop := xaBeA64OpStr(xaAirInstOp(lastIns))
			ldsts := xaAirInstDsts(lastIns)
			if (alTruthy(xaBeA64CmpOpP(lop)) || alEqual(lop, "l.fcmp")) {
				return alAnd(
					pairp(ldsts),
					func() any {
						return alAnd(
							(alTail(ldsts) == nil),
							func() any {
								return alAnd(
									alEqual(xaAirVDstName(alHead(ldsts)), cname),
									func() any {
										return xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP)
									},
								)
							},
						)
					},
				)
			} else if (alEqual(lop, "l.add.ovf") ||
				alEqual(lop, "l.sub.ovf") ||
				alEqual(lop, "l.mul.ovf") ||
				alEqual(lop, "l.add.c") ||
				alEqual(lop, "l.sub.c")) {
				return alAnd(
					pairp(ldsts),
					func() any {
						return alAnd(
							pairp(alTail(ldsts)),
							func() any {
								return alAnd(
									alEqual(xaAirVDstName(nth(1, ldsts)), cname),
									func() any {
										return xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, bmap, fromBjoinP)
									},
								)
							},
						)
					},
				)
			} else {
				return nil
			}
		}
	}
}

// Check whether a block's `br` is fusible with the preceding compare/ovf instruction without edge-arg substitution.
func xaBeA64FusibleBrP(insts any, ni any, term any, useCntM any) any {
	return xaBeA64FusibleBrPEx(insts, ni, term, useCntM, nil, nil, nil)
}

// Return the non-zero operand when a comparison tests against immediate 0 (eligible for `cbz`/`cbnz` fusion).
func xaBeA64CmpZeroArg(opA any, opB any) any {
	if (alEq(xaAirVOpTag(opB), alSym("imm-i")) && alEqual(xaAirVOpArg1(opB), 0)) {
		return opA
	} else if (alEq(xaAirVOpTag(opA), alSym("imm-i")) && alEqual(xaAirVOpArg1(opA), 0)) {
		return opB
	} else {
		return nil
	}
}

// Match 3-op `s = l.shl/l.shr/l.sar x, k; c = l.<cmp> y, s (or s, y); br c` for 1-insn shifted `cmp-r-<sh>` + `bcond`.
func xaBeA64MatchShiftCmpBrEx(insts any, ni any, term any, useCntM any, ctx any, airFn any, fromBjoinP any) any {
	if ((ni < 2) || (term == nil) || (!(alEqual(xaBeA64OpStr(xaAirTermOp(term)), "br")))) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return nil
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
			lop := xaBeA64OpStr(xaAirInstOp(lastIns))
			ldsts := xaAirInstDsts(lastIns)
			if ((!alTruthy(xaBeA64CmpOpP(lop))) ||
				(!pairp(ldsts)) ||
				(!(alTail(ldsts) == nil)) ||
				(!(alEqual(xaAirVDstName(alHead(ldsts)), cname))) ||
				(!(alTruthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, alAt(ctx, 7), fromBjoinP))))) {
				return nil
			} else {
				prevIns := xaAirVInstAt(insts, alWrap((ni - 2)))
				pop := xaBeA64OpStr(xaAirInstOp(prevIns))
				pdsts := xaAirInstDsts(prevIns)
				if ((!(alEqual(pop, "l.shl") || alEqual(pop, "l.shr") || alEqual(pop, "l.sar"))) ||
					(!pairp(pdsts)) ||
					(!(alTail(pdsts) == nil)) ||
					(!alTruthy(xaBeA64Ty64P(xaAirVDstType(alHead(pdsts)))))) {
					return nil
				} else {
					sname := xaAirVDstName(alHead(pdsts))
					suc := xaBeA64UseCntGet(useCntM, sname)
					pargs := xaAirInstArgs(prevIns)
					shOp := nth(1, pargs)
					if ((suc == nil) ||
						(!(suc == 1)) ||
						(!(alEq(xaAirVOpTag(shOp), alSym("imm-i")))) ||
						(!numberp(xaAirVOpArg1(shOp))) ||
						f64p(xaAirVOpArg1(shOp))) {
						return nil
					} else {
						cnt := alMod(xaAirVOpArg1(shOp), 64)
						largs := xaAirInstArgs(lastIns)
						la0 := nth(0, largs)
						la1 := nth(1, largs)
						rhsM := (alEq(xaAirVOpTag(la1), alSym("var")) && alEqual(xaAirVOpArg1(la1), sname))
						lhsM := ((!alTruthy(rhsM)) && alEq(xaAirVOpTag(la0), alSym("var")) && alEqual(xaAirVOpArg1(la0), sname))
						if ((cnt == 0) || (!(alTruthy(rhsM) || alTruthy(lhsM)))) {
							return nil
						} else {
							otherOp := func() any { if alTruthy(rhsM) { return la0 }; return la1 }()
							srcOp := nth(0, pargs)
							cc0 := xaBeA64CmpOpCc(lop)
							cc := func() any { if alTruthy(lhsM) { return xaBeA64SwapCc(cc0) }; return cc0 }()
							if ((cc == nil) || (!(alEq(xaAirVOpTag(otherOp), alSym("var"))))) {
								return nil
							} else {
								locMap := alAt(ctx, 2)
								vmap := alAt(ctx, 3)
								fr := alAt(ctx, 4)
								og := xaBeA64OpGprReg(otherOp, locMap, vmap, fr)
								sg := xaBeA64OpGprReg(srcOp, locMap, vmap, fr)
								if ((og < 0) && (sg < 0)) {
									return nil
								} else {
									cop := func() any {
										if alEqual(pop, "l.shl") {
											return alSym("cmp-r-lsl")
										} else if alEqual(pop, "l.shr") {
											return alSym("cmp-r-lsr")
										} else {
											return alSym("cmp-r-asr")
										}
									}()
									return []any{cop, cc, otherOp, og, srcOp, sg, cnt}
								}
							}
						}
					}
				}
			}
		}
	}
}

// Lower a matched shift + compare + branch into one shifted `cmp-r-lsl`/`lsr`/`asr` followed by `bcond`.
func xaBeA64LowerShiftCmpBr(m any, bid any, term any, nextBid any, airFn any, ctx any, st any) any {
	cop := nth(0, m)
	cc := nth(1, m)
	otherOp := nth(2, m)
	og := nth(3, m)
	srcOp := nth(4, m)
	sg := nth(5, m)
	cnt := nth(6, m)
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeA64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeA64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	rn := func() any { if (og >= 0) { return og }; return 16 }()
	rm := func() any { if (sg >= 0) { return sg }; return 16 }()
	__th_1 := func() any {
		if (og < 0) {
			return xaBeA64LoadOpGpr(otherOp, 16, locMap, vmap, fr, nil, dataMap, st)
		} else if (sg < 0) {
			return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st)
		} else {
			return st
		}
	}()
	__th_2 := xaBeA64Emit([]any{cop, rn, rm, cnt}, __th_1)
	return xaBeA64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, __th_2)
}

// Lower a fused compare/fcmp/ovf + `br` pair using `cbz`/`cbnz`, sign-bit `tbz`/`tbnz #63`, or direct NZCV `bcond` without `cset`.
func xaBeA64LowerFusedBr(bid any, lastIns any, term any, nextBid any, airFn any, ctx any, st any) any {
	lop := xaBeA64OpStr(xaAirInstOp(lastIns))
	largs := xaAirInstArgs(lastIns)
	ldsts := xaAirInstDsts(lastIns)
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeA64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeA64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	valtbl := xaAirFnValtbl(airFn)
	if alTruthy(xaBeA64CmpOpP(lop)) {
		la0 := nth(0, largs)
		la1 := nth(1, largs)
		zarg := func() any {
			if (alEqual(lop, "l.eq") || alEqual(lop, "l.ne")) {
				za := xaBeA64CmpZeroArg(la0, la1)
				if (za == nil) {
					return nil
				} else {
					return alCons(xaBeA64CmpOpCc(lop), za)
				}
			} else if (alEqual(lop, "l.ule") &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la1), 0)) {
				return alCons("eq", la0)
			} else if (alEqual(lop, "l.ugt") &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la1), 0)) {
				return alCons("ne", la0)
			} else if (alEqual(lop, "l.uge") &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la0), 0)) {
				return alCons("eq", la1)
			} else if (alEqual(lop, "l.ult") &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la0), 0)) {
				return alCons("ne", la1)
			} else {
				return nil
			}
		}()
		sinfo := func() any {
			if (!(zarg == nil)) {
				return nil
			} else if ((alEqual(lop, "l.lt") || alEqual(lop, "l.ge")) &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la1), 0)) {
				return alCons(func() any { if alEqual(lop, "l.lt") { return "ne" }; return "eq" }(), la0)
			} else if ((alEqual(lop, "l.gt") || alEqual(lop, "l.le")) &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la0), 0)) {
				return alCons(func() any { if alEqual(lop, "l.gt") { return "ne" }; return "eq" }(), la1)
			} else {
				return nil
			}
		}()
		uinfo := func() any {
			if ((!(zarg == nil)) || (!(sinfo == nil))) {
				return nil
			} else if ((alEqual(lop, "l.ugt") || alEqual(lop, "l.ule")) &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(alStr(xaAirVOpType(la0, valtbl)), "i64")) {
				k := xaAirVOpArg1(la1)
				if alEqual(k, 4294967295) {
					return []any{func() any { if alEqual(lop, "l.ugt") { return "ne" }; return "eq" }(), la0, 32}
				} else if alEqual(k, 65535) {
					return []any{func() any { if alEqual(lop, "l.ugt") { return "ne" }; return "eq" }(), la0, 16}
				} else if alEqual(k, 255) {
					return []any{func() any { if alEqual(lop, "l.ugt") { return "ne" }; return "eq" }(), la0, 8}
				} else {
					return nil
				}
			} else if ((alEqual(lop, "l.ult") || alEqual(lop, "l.uge")) &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(alStr(xaAirVOpType(la1, valtbl)), "i64")) {
				k := xaAirVOpArg1(la0)
				if alEqual(k, 4294967295) {
					return []any{func() any { if alEqual(lop, "l.ult") { return "ne" }; return "eq" }(), la1, 32}
				} else if alEqual(k, 65535) {
					return []any{func() any { if alEqual(lop, "l.ult") { return "ne" }; return "eq" }(), la1, 16}
				} else if alEqual(k, 255) {
					return []any{func() any { if alEqual(lop, "l.ult") { return "ne" }; return "eq" }(), la1, 8}
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (!(zarg == nil)) {
			zcc := alHead(zarg)
			zop := alTail(zarg)
			zg := func() any { if alEq(xaAirVOpTag(zop), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(zop), locMap, vmap, fr)) }; return -1 }()
			zreg := func() any { if (zg >= 0) { return zg }; return 16 }()
			st1 := func() any { if (zg >= 0) { return st }; return xaBeA64LoadOpGpr(zop, 16, locMap, vmap, fr, nil, dataMap, st) }()
			return xaBeA64EmitZBr(zcc, zreg, bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if (!(sinfo == nil)) {
			sarg := alTail(sinfo)
			sg := func() any { if alEq(xaAirVOpTag(sarg), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(sarg), locMap, vmap, fr)) }; return -1 }()
			sreg := func() any { if (sg >= 0) { return sg }; return 16 }()
			st1 := func() any { if (sg >= 0) { return st }; return xaBeA64LoadOpGpr(sarg, 16, locMap, vmap, fr, nil, dataMap, st) }()
			return xaBeA64EmitZBr(alHead(sinfo), alCons(sreg, 63), bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if (!(uinfo == nil)) {
			ucc := nth(0, uinfo)
			uop := nth(1, uinfo)
			ush := nth(2, uinfo)
			ug := func() any { if alEq(xaAirVOpTag(uop), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(uop), locMap, vmap, fr)) }; return -1 }()
			ureg := func() any { if (ug >= 0) { return ug }; return 16 }()
			st1 := func() any {
				__th_1 := func() any { if (ug >= 0) { return st }; return xaBeA64LoadOpGpr(uop, 16, locMap, vmap, fr, nil, dataMap, st) }()
				return xaBeA64Emit([]any{alSym("ubfm"), 16, ureg, ush, 63}, __th_1)
			}()
			return xaBeA64EmitZBr(ucc, 16, bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else {
			cres := xaBeA64EmitCmpFlagsCc(xaBeA64CmpOpCc(lop), nil, la0, la1, locMap, vmap, fr, dataMap, st)
			return xaBeA64EmitCcBr(alHead(cres), bid, tbref, fbref, nextBid, airFn, ctx, alTail(cres))
		}
	} else if alEqual(lop, "l.fcmp") {
		fres := xaBeA64EmitFcmpFlags(largs, valtbl, locMap, vmap, fr, dataMap, st)
		pred := alHead(fres)
		st1 := alTail(fres)
		cc1 := xaBeA64FcmpSingleCc(pred)
		if (!(cc1 == nil)) {
			return xaBeA64EmitCcBr(cc1, bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else {
			return xaBeA64EmitFcmp2Br(pred, bid, tbref, fbref, nextBid, airFn, ctx, st1)
		}
	} else {
		d0Xloc := xaBeA64VregLoc(xaAirVDstName(alHead(ldsts)), locMap, vmap, fr)
		kind := func() any {
			if alEqual(lop, "l.add.ovf") {
				return alSym("add-ovf")
			} else if alEqual(lop, "l.sub.ovf") {
				return alSym("sub-ovf")
			} else if alEqual(lop, "l.add.c") {
				return alSym("add-c")
			} else if alEqual(lop, "l.sub.c") {
				return alSym("sub-c")
			} else {
				return alSym("mul-ovf")
			}
		}()
		res := xaBeA64EmitAluOvfCore(
			kind,
			d0Xloc,
			nil,
			nil,
			nth(0, largs),
			nth(1, largs),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
		if alEqual(alHead(res), "never") {
			return xaBeA64EmitJumpToBref(bid, fbref, nextBid, airFn, ctx, alTail(res))
		} else {
			return xaBeA64EmitCcBr(alHead(res), bid, tbref, fbref, nextBid, airFn, ctx, alTail(res))
		}
	}
}

// Emit an inline trap call on AArch64, setting up an x29/x30 frame first when the enclosing function is frameless.
func xaBeA64EmitTrapCall(lbl any, fr any, st any) any {
	st1 := func() any {
		if alTruthy(xaBeA64FrFramelessP(fr)) {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("stp-pre"), 29, 30, 31, -2}, __th_1)
			return xaBeA64Emit([]any{alSym("mov-rr"), 29, 31}, __th_2)
		} else {
			return st
		}
	}()
	__th_1 := st1
	__th_2 := xaBeA64Emit([]any{alSym("bl"), lbl}, __th_1)
	return xaBeA64Emit([]any{alSym("brk"), 0}, __th_2)
}

// Emit a cold-path AArch64 trap call with a minimal frame when frameless so backtraces include the trapping leaf.
func xaBeA64EmitTrapCallCold(lbl any, fr any, st any) any {
	st1 := func() any {
		if alTruthy(xaBeA64FrFramelessP(fr)) {
			__th_1 := st
			__th_2 := xaBeA64EmitCold([]any{alSym("stp-pre"), 29, 30, 31, -2}, __th_1)
			return xaBeA64EmitCold([]any{alSym("mov-rr"), 29, 31}, __th_2)
		} else {
			return st
		}
	}()
	__th_1 := st1
	__th_2 := xaBeA64EmitCold([]any{alSym("bl"), lbl}, __th_1)
	return xaBeA64EmitCold([]any{alSym("brk"), 0}, __th_2)
}

// Map an AIR trap kind (`type`, `bounds`, `div0`, `arity`, `overflow`, `cap`, `stack`, `fuel`, `oom`, etc.) to its runtime label.
func xaBeA64TrapLabel(kind any) any {
	if alEqual(kind, "type") {
		return "rt_err_type"
	} else if alEqual(kind, "pair") {
		return "rt_err_pair"
	} else if alEqual(kind, "int") {
		return "rt_err_not_num"
	} else if alEqual(kind, "i64") {
		return "rt_err_i64_val"
	} else if alEqual(kind, "bounds") {
		return "rt_prim_oob"
	} else if alEqual(kind, "div0") {
		return "rt_div_zero"
	} else if alEqual(kind, "arity") {
		return "rt_err_arity"
	} else if alEqual(kind, "overflow") {
		return "rt_err_i64raw_ovf"
	} else if alEqual(kind, "cap") {
		return "rt_sb_cap_err"
	} else if alEqual(kind, "stack") {
		return "rt_sb_stack_err"
	} else if alEqual(kind, "fuel") {
		return "rt_sandbox_fuel_err"
	} else if alEqual(kind, "oom") {
		return "rt_gc_oom"
	} else {
		return "rt_err_type"
	}
}

// Lower all AIR block terminators (`jump`, `br` via `cbz`/`cbnz`, `switch`, `ret`, `tailcall/*`,
// `h.catch-ret` with arena unwind, `trap`, and `unreachable`).
func xaBeA64LowerTerm(bid any, term any, nextBid any, airFn any, ctx any, st any) any {
	if (term == nil) {
		return st
	} else {
		opstr := xaBeA64OpStr(xaAirTermOp(term))
		args := xaAirTermArgs(term)
		fnLblMap := alAt(ctx, 0)
		dataMap := alAt(ctx, 1)
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		fr := alAt(ctx, 4)
		valtbl := xaAirFnValtbl(airFn)
		if alEqual(opstr, "jump") {
			return xaBeA64EmitJumpToBref(bid, alHead(args), nextBid, airFn, ctx, st)
		} else if alEqual(opstr, "br") {
			opC := nth(0, args)
			tbref := nth(1, args)
			fbref := nth(2, args)
			cg := func() any { if alEq(xaAirVOpTag(opC), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr)) }; return -1 }()
			zreg := func() any { if (cg >= 0) { return cg }; return 16 }()
			stTst := func() any { if (cg >= 0) { return st }; return xaBeA64LoadOpGpr(opC, 16, locMap, vmap, fr, nil, dataMap, st) }()
			return xaBeA64EmitZBr("ne", zreg, bid, tbref, fbref, nextBid, airFn, ctx, stTst)
		} else if alEqual(opstr, "ret") {
			return xaBeA64EmitRet(bid, args, airFn, ctx, st)
		} else if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
			cname := xaAirVCalleeName(args)
			flbl := xaBeA64FnLbl(cname, fnLblMap)
			tg := xaBeA64RetguardCode(xaAirTermAttrs(term))
			lay := xaAirIntCallLayout(term, xaAirRaTargetA64())
			st0 := func() any { if (lay == nil) { return xaBeA64EmitFixedArgsSetup(alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, st) }; return xaBeA64EmitAbiArgsSetup(lay, alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, true, st) }()
			st1 := func() any {
				__th_1 := st0
				__th_2 := xaBeA64EmitProfExit(fr, __th_1)
				return xaBeA64EmitEpilogue(fr, __th_2)
			}()
			if (tg == nil) {
				return xaBeA64Emit([]any{alSym("b"), flbl}, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 10, flbl}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("movz"), 11, tg, 0}, __th_2)
				return xaBeA64Emit([]any{alSym("b"), "rt_tail_guard"}, __th_3)
			}
		} else if alEqual(opstr, "switch") {
			jinfo := xaBeA64SwitchJtblInfoFn(airFn, args, valtbl)
			if (!(jinfo == nil)) {
				return xaBeA64EmitSwitchJtbl(bid, jinfo, nextBid, airFn, ctx, st)
			} else {
				opScrut := alHead(args)
				sty := xaAirVOpType(opScrut, valtbl)
				scrutValP := xaAirVTypeIsP(sty, "val")
				revRest := reverse(alTail(args))
				defBref := alHead(revRest)
				arms := reverse(alTail(revRest))
				return xaBeA64EmitSwitchArms(bid, opScrut, scrutValP, arms, defBref, nextBid, airFn, ctx, st)
			}
		} else if alEqual(opstr, "tailcall.clo") {
			return xaBeA64EmitTailcallClo(args, xaAirTermAttrs(term), airFn, ctx, st)
		} else if alEqual(opstr, "tailcall.rt") {
			rtName := xaAirVCalleeName(args)
			cargs := alTail(args)
			varP := xaBeA64RtVariadicP(rtName)
			tg := xaBeA64RetguardCode(xaAirTermAttrs(term))
			if alTruthy(varP) {
				argc := xaListLen(cargs)
				st1 := func() any {
					__th_1 := st
					__th_2 := xaBeA64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, __th_1)
					__th_3 := xaBeA64EmitImm64(0, argc, __th_2)
					__th_4 := xaBeA64EmitArgvPtr(1, argc, fr, __th_3)
					__th_5 := xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, __th_4)
					__th_6 := xaBeA64Emit([]any{alSym("bl"), rtName}, __th_5)
					return xaBeA64ScrubStageSlots(argc, fr, __th_6)
				}()
				if (tg == nil) {
					return xaBeA64EmitMvFwdEpilogue(fr, st1)
				} else {
					__th_1 := st1
					__th_2 := xaBeA64Emit([]any{alSym("movz"), 11, tg, 0}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("bl"), "rt_tail_guard_chk"}, __th_2)
					__th_4 := xaBeA64EmitProfExit(fr, __th_3)
					__th_5 := xaBeA64EmitEpilogue(fr, __th_4)
					return xaBeA64Emit([]any{alSym("ret")}, __th_5)
				}
			} else {
				st1 := func() any {
					__th_1 := st
					__th_2 := xaBeA64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
					__th_3 := xaBeA64EmitProfExit(fr, __th_2)
					return xaBeA64EmitEpilogue(fr, __th_3)
				}()
				if (tg == nil) {
					return xaBeA64Emit([]any{alSym("b"), rtName}, st1)
				} else {
					__th_1 := st1
					__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), 10, rtName}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("movz"), 11, tg, 0}, __th_2)
					return xaBeA64Emit([]any{alSym("b"), "rt_tail_guard"}, __th_3)
				}
			}
		} else {
			return xaBeA64LowerTermG2(st, opstr, args, dataMap, locMap, vmap, fr)
		}
	}
}

// Dispatch group 2 of `xa-be-a64-lower-term` covering the `(equal opstr "h.catch-ret")` through `(equal opstr "unreachable")` arms, split out to
// respect the function size cap; it also holds the original fallback.
// local
func xaBeA64LowerTermG2(st any, opstr any, args any, dataMap any, locMap any, vmap any, fr any) any {
	if alEqual(opstr, "h.catch-ret") {
		m := xaListLen(args)
		if (m == 0) {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("movz"), 0, 7, 0}, __th_2)
			return xaBeA64Emit([]any{alSym("b"), "rt_unwind_return"}, __th_3)
		} else if (m == 1) {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, __th_1)
			__th_3 := xaBeA64LoadOpGpr(alHead(args), 0, locMap, vmap, fr, true, dataMap, __th_2)
			return xaBeA64Emit([]any{alSym("b"), "rt_unwind_return"}, __th_3)
		} else {
			lnoaR := xaBeA64NewLbl(".Lcrna_", st)
			lnoa := alHead(lnoaR)
			st1 := xaBeA64StoreMvExtra(args, 0, true, locMap, vmap, fr, dataMap, alTail(lnoaR))
			tret := []any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"}
			mvPairs := xaBeA64MvRegPairsTyped(args, tret, true, locMap, vmap, nil, nil)
			movs := func() any { if (alHead(mvPairs) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(mvPairs), "x16") }()
			__th_1 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("A64 catch-ret parcopy err: ", nth(1, movs))) }() }; return xaBeA64EmitParcopyMovs(movs, fr, st1) }()
			__th_2 := xaBeA64LoadImmTypedArgs(alTail(mvPairs), locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 9, 28, 208}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cbz"), 9, "rt_unwind_return"}, __th_3)
			__th_5 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, 65496, 17, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("cbz"), 16, lnoa}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("stp-pre"), 0, 1, 31, -2}, __th_6)
			__th_8 := xaBeA64Emit([]any{alSym("stp-pre"), 2, 3, 31, -2}, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("stp-pre"), 4, 5, 31, -2}, __th_8)
			__th_10 := xaBeA64Emit([]any{alSym("stp-pre"), 6, 7, 31, -2}, __th_9)
			__th_11 := xaBeA64Emit([]any{alSym("stp-pre"), 9, 30, 31, -2}, __th_10)
			__th_12 := xaBeA64Emit([]any{alSym("ldr-x"), 0, 9, 8}, __th_11)
			__th_13 := xaBeA64Emit([]any{alSym("mov-rr"), 1, 9}, __th_12)
			__th_14 := xaBeA64Emit([]any{alSym("bl"), "rt_arena_unwind_to"}, __th_13)
			__th_15 := xaBeA64Emit([]any{alSym("ldp-post"), 9, 30, 31, 2}, __th_14)
			__th_16 := xaBeA64Emit([]any{alSym("ldp-post"), 6, 7, 31, 2}, __th_15)
			__th_17 := xaBeA64Emit([]any{alSym("ldp-post"), 4, 5, 31, 2}, __th_16)
			__th_18 := xaBeA64Emit([]any{alSym("ldp-post"), 2, 3, 31, 2}, __th_17)
			__th_19 := xaBeA64Emit([]any{alSym("ldp-post"), 0, 1, 31, 2}, __th_18)
			__th_20 := xaBeA64Emit([]any{alSym("lbl"), lnoa}, __th_19)
			__th_21 := xaBeA64EmitImm64(16, m, __th_20)
			__th_22 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 216}, __th_21)
			__th_23 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 9, 8}, __th_22)
			__th_24 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 224}, __th_23)
			__th_25 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 9, 0}, __th_24)
			__th_26 := xaBeA64Emit([]any{alSym("str-x"), 16, 28, 208}, __th_25)
			__th_27 := xaBeA64Emit([]any{alSym("ldr-x"), 29, 9, 8}, __th_26)
			__th_28 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 9, 16}, __th_27)
			__th_29 := xaBeA64Emit([]any{alSym("mov-rr"), 31, 16}, __th_28)
			__th_30 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 9, 24}, __th_29)
			return xaBeA64Emit([]any{alSym("br"), 16}, __th_30)
		}
	} else if alEqual(opstr, "trap") {
		kind := xaBeA64OpStr(xaAirVOpArg1(alHead(args)))
		if alEqual(kind, "leaf_bail") {
			return xaBeA64LeafBailLower(dataMap, st)
		} else if alEqual(kind, "user") {
			targs := alTail(args)
			argc := xaListLen(targs)
			__th_1 := st
			__th_2 := xaBeA64StageArgvLoop(targs, 0, argc, fr, locMap, vmap, dataMap, __th_1)
			__th_3 := xaBeA64EmitImm64(0, argc, __th_2)
			__th_4 := xaBeA64EmitArgvPtr(1, argc, fr, __th_3)
			return xaBeA64EmitTrapCall("rt_b_error", fr, __th_4)
		} else if (alEqual(kind, "i64") && pairp(alTail(args))) {
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(nth(1, args), 0, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeA64EmitTrapCall(xaBeA64TrapLabel(kind), fr, __th_2)
		} else {
			return xaBeA64EmitTrapCall(xaBeA64TrapLabel(kind), fr, st)
		}
	} else if alEqual(opstr, "unreachable") {
		return xaBeA64EmitTrapCall("rt_err_type", fr, st)
	} else {
		panic(alCat("Unknown AIR terminator in xa_be_a64: ", opstr))
	}
}

// Gather RA locations, resolved AArch64 operands, and liveness flags for a catch handler block's parameters.
func xaBeA64CollectHandlerParams(params any, locMap any, vmap any, fr any, raAcc any, xlAcc any, liveAcc any) any {
	if (params == nil) {
		return []any{reverse(raAcc), reverse(xlAcc), reverse(liveAcc)}
	} else {
		pname := xaAirVParamName(alHead(params))
		vid := xaAirRaVmapGet(vmap, pname)
		liveP := alHas(xaBeA64FrLiveM(fr), vid)
		raloc := xaBeA64RaLoc(locMap, vid)
		xloc := xaBeA64ResolveLoc(raloc, fr)
		return xaBeA64CollectHandlerParams(
			alTail(params),
			locMap,
			vmap,
			fr,
			alCons(raloc, raAcc),
			alCons(xloc, xlAcc),
			alCons(liveP, liveAcc),
		)
	}
}

// Emit catch-handler landing-pad entry: restore all callee-saved GC/raw/FP registers and receive
// single- or multi-value caught payloads while clearing `[x28 + 224]`.
func xaBeA64EmitHandlerEntry(blk any, ctx any, st any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	params := xaAirBlkParams(blk)
	np := xaListLen(params)
	gprPairs := xaAppendFast(
		func() any { if alTruthy(xaBeA64FrCountedP(fr)) { return xaBeA64RootRegOffs(xaBeA64FrSavedRoots(fr), 0, nil) }; return xaBeA64FrSavedRawOffs(fr) }(),
		xaBeA64FrSavedRawsave(fr),
	)
	st1 := func() any {
		__th_1 := st
		__th_2 := xaBeA64RestoreRawPairs(alSym("x"), gprPairs, __th_1)
		return xaBeA64RestoreRawPairs(alSym("d"), xaBeA64FrSavedFpsave(fr), __th_2)
	}()
	if (np == 0) {
		return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st1)
	} else if (np == 1) {
		p0 := alHead(params)
		pname := xaAirVParamName(p0)
		live0 := xaBeA64VnameLiveP(pname, vmap, xaBeA64FrLiveM(fr))
		st2 := func() any { if alTruthy(live0) { return xaBeA64StoreGpr(xaBeA64VregLoc(pname, locMap, vmap, fr), 0, st1) }; return st1 }()
		return xaBeA64Emit([]any{alSym("str-x"), 31, 28, 224}, st2)
	} else {
		hp := xaBeA64CollectHandlerParams(params, locMap, vmap, fr, nil, nil, nil)
		return xaBeA64EmitMvGprRecvCore(nth(0, hp), nth(1, hp), nth(2, hp), fr, nil, st1)
	}
}

// Detect a single-parameter boolean-join block that immediately branches on its parameter, returning `(tbref fbref)` or nil.
func xaBeA64BoolJoinInfo(blk any, bid any, useCntM any) any {
	if (bid == 0) {
		return nil
	} else {
		battrs := xaAirBlkAttrs(blk)
		if (pairp(battrs) &&
			(alTruthy(xaAirVHasAttrP(battrs, "handler")) || alTruthy(xaAirVHasAttrP(battrs, "loop-header")))) {
			return nil
		} else {
			params := xaAirBlkParams(blk)
			tm := xaAirBlkTerm(blk)
			if ((params == nil) ||
				pairp(alTail(params)) ||
				(tm == nil) ||
				(!(alEqual(xaBeA64OpStr(xaAirTermOp(tm)), "br")))) {
				return nil
			} else {
				p0 := alHead(params)
				pname := xaAirVParamName(p0)
				pty := xaAirVParamType(p0)
				bname := xaAirBlkName(blk)
				targs := xaAirTermArgs(tm)
				tc := alHead(targs)
				tbref := nth(1, targs)
				fbref := nth(2, targs)
				insts := xaAirBlkInsts(blk)
				ni := xaAirVNinsts(insts)
				if (alTruthy(xaAirVTypeIsP(pty, "val")) ||
					(!(alEq(xaAirVOpTag(tc), alSym("var")))) ||
					(!(alEqual(xaBeA64UseCntGet(useCntM, pname), 1))) ||
					alEqual(xaAirVOpArg1(tbref), bname) ||
					alEqual(xaAirVOpArg1(fbref), bname)) {
					return nil
				} else {
					cname := xaAirVOpArg1(tc)
					if ((ni == 0) && alEqual(cname, pname)) {
						return []any{tbref, fbref}
					} else if (ni == 1) {
						ins0 := xaAirVInstAt(insts, 0)
						op0 := xaBeA64OpStr(xaAirInstOp(ins0))
						d0s := xaAirInstDsts(ins0)
						a0s := xaAirInstArgs(ins0)
						if (!(pairp(d0s) &&
							(alTail(d0s) == nil) &&
							alEqual(xaAirVDstName(alHead(d0s)), cname) &&
							alEqual(xaBeA64UseCntGet(useCntM, cname), 1))) {
							return nil
						} else if ((alEqual(op0, "l.ne") || alEqual(op0, "l.eq")) &&
							alTruthy(func() any {
								x0 := nth(0, a0s)
								x1 := nth(1, a0s)
								return ((alEq(xaAirVOpTag(x0), alSym("var")) &&
										alEqual(xaAirVOpArg1(x0), pname) &&
										alEq(xaAirVOpTag(x1), alSym("imm-i")) &&
										alEqual(xaAirVOpArg1(x1), 0)) ||
									(alEq(xaAirVOpTag(x1), alSym("var")) &&
										alEqual(xaAirVOpArg1(x1), pname) &&
										alEq(xaAirVOpTag(x0), alSym("imm-i")) &&
										alEqual(xaAirVOpArg1(x0), 0)))
							}())) {
							if alEqual(op0, "l.eq") {
								return []any{fbref, tbref}
							} else {
								return []any{tbref, fbref}
							}
						} else if (alTruthy(xaAirVTypeIsP(pty, "b1")) &&
							alEqual(op0, "l.and") &&
							alTruthy(func() any {
								x0 := nth(0, a0s)
								x1 := nth(1, a0s)
								return ((alEq(xaAirVOpTag(x0), alSym("var")) &&
										alEqual(xaAirVOpArg1(x0), pname) &&
										alEq(xaAirVOpTag(x1), alSym("imm-i")) &&
										alEqual(xaAirVOpArg1(x1), 1)) ||
									(alEq(xaAirVOpTag(x1), alSym("var")) &&
										alEqual(xaAirVOpArg1(x1), pname) &&
										alEq(xaAirVOpTag(x0), alSym("imm-i")) &&
										alEqual(xaAirVOpArg1(x0), 1)))
							}())) {
							return []any{tbref, fbref}
						} else if (alTruthy(xaAirVTypeIsP(pty, "b1")) && alEqual(op0, "l.zext")) {
							hasTy := (pairp(a0s) && alEq(xaAirVOpTag(alHead(a0s)), alSym("imm-type")))
							s0 := func() any { if alTruthy(hasTy) { return nth(1, a0s) }; return alHead(a0s) }()
							if (alEq(xaAirVOpTag(s0), alSym("var")) && alEqual(xaAirVOpArg1(s0), pname)) {
								return []any{tbref, fbref}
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
		}
	}
}

// Build a map of single-parameter boolean-join blocks that branch directly on their parameter for jump threading.
func xaBeA64BuildBoolJoins(blks any, i any, n any, useCntM any, m any) any {
	if (i >= n) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		info := xaBeA64BoolJoinInfo(blk, i, useCntM)
		return xaBeA64BuildBoolJoins(
			blks,
			alWrap((i + 1)),
			n,
			useCntM,
			func() any { if (info == nil) { return m }; return alPut(m, xaAirBlkName(blk), info) }(),
		)
	}
}

// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
func xaBeA64ResolveBref(bref any, bjoinM any, hops any) any {
	if ((hops <= 0) || (bjoinM == nil)) {
		return bref
	} else {
		bname := xaAirVOpArg1(bref)
		bargs := xaAirVOpArg2(bref)
		ent := func() any { if (pairp(bargs) && (alTail(bargs) == nil)) { return alGet(bjoinM, bname) }; return nil }()
		if ((!(ent == nil)) && alEq(xaAirVOpTag(alHead(bargs)), alSym("imm-i"))) {
			nxt := func() any { if alEqual(xaAirVOpArg1(alHead(bargs)), 0) { return nth(1, ent) }; return nth(0, ent) }()
			return xaBeA64ResolveBref(nxt, bjoinM, alWrap((hops - 1)))
		} else {
			return bref
		}
	}
}

// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
func xaBeA64NormTermBjoin(term any, bjoinM any) any {
	if ((term == nil) ||
		(bjoinM == nil) ||
		(alLen(bjoinM) == 0) ||
		(!(alEqual(xaBeA64OpStr(xaAirTermOp(term)), "jump")))) {
		return term
	} else {
		bref := alHead(xaAirTermArgs(term))
		bname := xaAirVOpArg1(bref)
		bargs := xaAirVOpArg2(bref)
		ent := func() any { if (pairp(bargs) && (alTail(bargs) == nil)) { return alGet(bjoinM, bname) }; return nil }()
		if (ent == nil) {
			return term
		} else {
			a0 := alHead(bargs)
			if alEq(xaAirVOpTag(a0), alSym("var")) {
				return xaAirMkTerm(
					"br",
					[]any{
						a0,
						xaBeA64ResolveBref(nth(0, ent), bjoinM, 5),
						xaBeA64ResolveBref(nth(1, ent), bjoinM, 5),
					},
					nil,
					nil,
				)
			} else if alEq(xaAirVOpTag(a0), alSym("imm-i")) {
				return xaAirMkTerm("jump", []any{xaBeA64ResolveBref(bref, bjoinM, 6)}, nil, nil)
			} else {
				return term
			}
		}
	}
}

// Classify a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext`/`l.sext` as `'zext`
// (zero-extending load) or `'sext` (sign-extending `ldrsb`/`ldrsh`/`ldrsw` load), else nil.
func xaBeA64FusibleLoadExtKind(ins0 any, ins1 any, useCntM any) any {
	op1 := alStr(xaAirInstOp(ins1))
	ek := func() any {
		if alEqual(op1, "l.zext") {
			return alSym("zext")
		} else if alEqual(op1, "l.sext") {
			return alSym("sext")
		} else {
			return nil
		}
	}()
	if (ek == nil) {
		return nil
	} else {
		op0 := alStr(xaAirInstOp(ins0))
		if (!(alEqual(op0, "l.load") ||
			alEqual(op0, "l.load.imm") ||
			alEqual(op0, "l.load.vol") ||
			alEqual(op0, "l.load.acq") ||
			alEqual(op0, "l.load.sc") ||
			alEqual(op0, "l.loadx"))) {
			return nil
		} else {
			d0s := xaAirInstDsts(ins0)
			d1s := xaAirInstDsts(ins1)
			if (!(pairp(d0s) && (alTail(d0s) == nil) && pairp(d1s) && (alTail(d1s) == nil))) {
				return nil
			} else {
				ld0 := alHead(d0s)
				vname := xaAirVDstName(ld0)
				dty0 := alStr(xaAirVDstType(ld0))
				args0 := xaAirInstArgs(ins0)
				hasTy0 := (pairp(args0) && alEq(xaAirVOpTag(alHead(args0)), alSym("imm-type")))
				mty0 := func() any { if alTruthy(hasTy0) { return alStr(xaAirVOpArg1(alHead(args0))) }; return dty0 }()
				args1 := xaAirInstArgs(ins1)
				hasTy1 := (pairp(args1) && alEq(xaAirVOpTag(alHead(args1)), alSym("imm-type")))
				src1 := func() any { if alTruthy(hasTy1) { return nth(1, args1) }; return alHead(args1) }()
				dty1 := alStr(xaAirVDstType(alHead(d1s)))
				if (alEqual(xaBeA64UseCntGet(useCntM, vname), 1) &&
					alEq(xaAirVOpTag(src1), alSym("var")) &&
					alEqual(xaAirVOpArg1(src1), vname) &&
					alTruthy(func() any {
						if alEq(ek, alSym("zext")) {
							return ((alEqual(mty0, "i8") &&
									alEqual(dty0, "i8") &&
									(alEqual(dty1, "i64") || alEqual(dty1, "i32") || alEqual(dty1, "i16"))) ||
								(alEqual(mty0, "i16") && alEqual(dty0, "i16") && (alEqual(dty1, "i64") || alEqual(dty1, "i32"))) ||
								(alEqual(mty0, "i32") && alEqual(dty0, "i32") && alEqual(dty1, "i64")))
						} else {
							return (alEqual(mty0, dty0) &&
								alEqual(dty1, "i64") &&
								(alEqual(mty0, "i8") || alEqual(mty0, "i16") || alEqual(mty0, "i32")))
						}
					}())) {
					return ek
				} else {
					return nil
				}
			}
		}
	}
}

// Check whether a sub-word `l.load*`/`l.loadx` immediately followed by a single-use `l.zext` can fuse into one zero-extending load.
func xaBeA64FusibleLoadZextP(ins0 any, ins1 any, useCntM any) any {
	return alEq(xaBeA64FusibleLoadExtKind(ins0, ins1, useCntM), alSym("zext"))
}

// Check whether an AIR type string represents a full 64-bit GPR value (`i64`, `val`, or `ptr`).
func xaBeA64Ty64P(ty any) any {
	s := alStr(ty)
	return (alEqual(s, "i64") || alEqual(s, "val") || alEqual(s, "ptr"))
}

// Map a 64-bit ALU op and shift op to the corresponding AArch64 shifted-register mnemonic, or nil.
func xaBeA64ShiftedAluOp(aluOp any, shOp any) any {
	if (alEqual(aluOp, "l.add") || alEqual(aluOp, "l.ptr.add")) {
		if alEqual(shOp, "l.shl") {
			return alSym("add-r-lsl")
		} else if alEqual(shOp, "l.shr") {
			return alSym("add-r-lsr")
		} else {
			return alSym("add-r-asr")
		}
	} else if alEqual(aluOp, "l.sub") {
		if alEqual(shOp, "l.shl") {
			return alSym("sub-r-lsl")
		} else if alEqual(shOp, "l.shr") {
			return alSym("sub-r-lsr")
		} else {
			return alSym("sub-r-asr")
		}
	} else if alEqual(aluOp, "l.and") {
		if alEqual(shOp, "l.shl") {
			return alSym("and-r-lsl")
		} else if alEqual(shOp, "l.shr") {
			return alSym("and-r-lsr")
		} else {
			return alSym("and-r-asr")
		}
	} else if alEqual(aluOp, "l.or") {
		if alEqual(shOp, "l.shl") {
			return alSym("orr-r-lsl")
		} else if alEqual(shOp, "l.shr") {
			return alSym("orr-r-lsr")
		} else {
			return alSym("orr-r-asr")
		}
	} else if alEqual(aluOp, "l.xor") {
		if alEqual(shOp, "l.shl") {
			return alSym("eor-r-lsl")
		} else if alEqual(shOp, "l.shr") {
			return alSym("eor-r-lsr")
		} else {
			return alSym("eor-r-asr")
		}
	} else {
		return nil
	}
}

// Match `c = l.<cmp>/l.fcmp ...; d = l.select c t f` (single-use c, GPR dest, branchless csel eligible).
func xaBeA64MatchCmpSelect(ins0 any, ins1 any, useCntM any, locMap any, vmap any, fr any) any {
	if (!(alEqual(alStr(xaAirInstOp(ins1)), "l.select"))) {
		return nil
	} else {
		op0 := alStr(xaAirInstOp(ins0))
		isIcmp := xaBeA64CmpOpP(op0)
		isFcmp := ((!alTruthy(isIcmp)) && alEqual(op0, "l.fcmp"))
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if (!((alTruthy(isIcmp) || alTruthy(isFcmp)) &&
			pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(d1s) &&
			(alTail(d1s) == nil))) {
			return nil
		} else {
			cname := xaAirVDstName(alHead(d0s))
			a1s := xaAirInstArgs(ins1)
			opC := nth(0, a1s)
			opT := nth(1, a1s)
			opF := nth(2, a1s)
			d1 := alHead(d1s)
			d1Ty := xaAirVDstType(d1)
			d1Xloc := xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr)
			dg := xaBeA64OpGprId(d1Xloc)
			dx := xaBeA64OpFprId(d1Xloc)
			f64P := ((dx >= 0) && alEqual(alStr(d1Ty), "f64"))
			gprP := ((dg >= 0) && (!alTruthy(xaAirVFloatTypeP(d1Ty))))
			if (!(alEqual(xaBeA64UseCntGet(useCntM, cname), 1) &&
				alEq(xaAirVOpTag(opC), alSym("var")) &&
				alEqual(xaAirVOpArg1(opC), cname) &&
				(alTruthy(gprP) || alTruthy(f64P)))) {
				return nil
			} else {
				kt := func() any { if alTruthy(gprP) { return xaBeA64SelArmKind(opT, locMap, vmap, fr) }; return alSym("f64") }()
				kf := func() any { if alTruthy(gprP) { return xaBeA64SelArmKind(opF, locMap, vmap, fr) }; return alSym("f64") }()
				if (alTruthy(gprP) && alEq(alHead(kt), alSym("mem")) && alEq(alHead(kf), alSym("mem"))) {
					return nil
				} else if alTruthy(isIcmp) {
					return []any{
						alSym("icmp"),
						op0,
						func() any { if alTruthy(gprP) { return dg }; return dx }(),
						kt,
						kf,
						opT,
						opF,
					}
				} else {
					fargs := xaAirInstArgs(ins0)
					hasPred := (pairp(fargs) && alEq(xaAirVOpTag(alHead(fargs)), alSym("imm-sym")))
					pred0 := func() any { if alTruthy(hasPred) { return stringDowncase(xaAirVOpArg1(alHead(fargs))) }; return "eq" }()
					pred := func() any {
						if alEqual(pred0, "==") {
							return "eq"
						} else if alEqual(pred0, "!=") {
							return "une"
						} else if alEqual(pred0, "<") {
							return "olt"
						} else if alEqual(pred0, "<=") {
							return "ole"
						} else if alEqual(pred0, ">") {
							return "ogt"
						} else if alEqual(pred0, ">=") {
							return "oge"
						} else {
							return pred0
						}
					}()
					cc1 := xaBeA64FcmpSingleCc(pred)
					if (cc1 == nil) {
						return nil
					} else {
						return []any{
							alSym("fcmp"),
							cc1,
							func() any { if alTruthy(gprP) { return dg }; return dx }(),
							kt,
							kf,
							opT,
							opF,
						}
					}
				}
			}
		}
	}
}

// Lower a fused compare + `l.select` directly into flag-setting compare + branchless `cset`/`csinc`/`csinv`/`csel`/`fcsel-d`.
func xaBeA64EmitFusedCmpSelect(m any, ins0 any, airFn any, ctx any, st any) any {
	kind := nth(0, m)
	dg := nth(2, m)
	kt := nth(3, m)
	kf := nth(4, m)
	opT := nth(5, m)
	opF := nth(6, m)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	valtbl := xaAirFnValtbl(airFn)
	a0s := xaAirInstArgs(ins0)
	cres := func() any {
		if alEq(kind, alSym("icmp")) {
			return xaBeA64EmitCmpFlagsCc(
				xaBeA64CmpOpCc(nth(1, m)),
				nil,
				nth(0, a0s),
				nth(1, a0s),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			fr0 := xaBeA64EmitFcmpFlags(a0s, valtbl, locMap, vmap, fr, dataMap, st)
			return alCons(nth(1, m), alTail(fr0))
		}
	}()
	effCc := alHead(cres)
	st1 := alTail(cres)
	if alEq(kt, alSym("f64")) {
		return xaBeA64EmitSelectFcsel(dg, effCc, opT, opF, locMap, vmap, fr, dataMap, st1)
	} else {
		return xaBeA64EmitSelectCsel(dg, effCc, kt, kf, opT, opF, locMap, vmap, fr, dataMap, st1)
	}
}

// Match 64-bit `l.shr`/`l.sar` by immediate `sh` feeding `l.and` with a low contiguous mask `((1 << w) - 1)` for 1-insn `ubfx`.
func xaBeA64MatchUbfx(ins0 any, ins1 any, useCntM any, locMap any, vmap any, fr any) any {
	if (!(alTruthy(func() any {
			o0 := alStr(xaAirInstOp(ins0))
			return (alEqual(o0, "l.shr") || alEqual(o0, "l.sar"))
		}()) &&
		alEqual(alStr(xaAirInstOp(ins1)), "l.and"))) {
		return nil
	} else {
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if (!(pairp(d0s) && (alTail(d0s) == nil) && pairp(d1s) && (alTail(d1s) == nil))) {
			return nil
		} else {
			d0 := alHead(d0s)
			d1 := alHead(d1s)
			vname := xaAirVDstName(d0)
			a0s := xaAirInstArgs(ins0)
			shOp := nth(1, a0s)
			if (!(alTruthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
				alTruthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
				alEqual(xaBeA64UseCntGet(useCntM, vname), 1) &&
				alEq(xaAirVOpTag(shOp), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(shOp)) &&
				(!f64p(xaAirVOpArg1(shOp))))) {
				return nil
			} else {
				a1s := xaAirInstArgs(ins1)
				x0 := nth(0, a1s)
				x1 := nth(1, a1s)
				mOp := func() any {
					if (alEq(xaAirVOpTag(x0), alSym("var")) &&
						alEqual(xaAirVOpArg1(x0), vname) &&
						alEq(xaAirVOpTag(x1), alSym("imm-i"))) {
						return x1
					} else if (alEq(xaAirVOpTag(x1), alSym("var")) &&
						alEqual(xaAirVOpArg1(x1), vname) &&
						alEq(xaAirVOpTag(x0), alSym("imm-i"))) {
						return x0
					} else {
						return nil
					}
				}()
				if ((mOp == nil) || (!numberp(xaAirVOpArg1(mOp))) || f64p(xaAirVOpArg1(mOp))) {
					return nil
				} else {
					bm := xaBeA64EncodeBitmask(xaAirVOpArg1(mOp))
					sh := alMod(xaAirVOpArg1(shOp), 64)
					if ((!(bm == nil)) && (nth(0, bm) == 1) && (nth(1, bm) == 0) && (alWrap((sh + nth(2, bm))) <= 63)) {
						return []any{
							xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
							nth(0, a0s),
							sh,
							alWrap((sh + nth(2, bm))),
						}
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Logical unsigned right shift of a non-negative 64-bit integer `u` by `k` bits (fast fixnum path when `u` fits).
func xaBeA64U64Shr(u any, k any) any {
	if (k <= 0) {
		return u
	} else if ((u >= 0) && (u <= 1152921504606846975)) {
		return alShr(u, k)
	} else {
		return xaBeA64U64Shr(alDiv((u - alMod(u, 2)), 2), alWrap((k - 1)))
	}
}

// Match 64-bit `l.and` with constant mask feeding `l.shr` by `sh` when `(mask >>> sh)` is a low contiguous bitmask (`ubfx`).
func xaBeA64MatchAndShrUbfx(ins0 any, ins1 any, useCntM any, locMap any, vmap any, fr any) any {
	d0s := xaAirInstDsts(ins0)
	d1s := xaAirInstDsts(ins1)
	if (!(pairp(d0s) && (alTail(d0s) == nil) && pairp(d1s) && (alTail(d1s) == nil))) {
		return nil
	} else {
		d0 := alHead(d0s)
		d1 := alHead(d1s)
		vname := xaAirVDstName(d0)
		a1s := xaAirInstArgs(ins1)
		s0 := nth(0, a1s)
		shOp := nth(1, a1s)
		if (!(alTruthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
			alTruthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
			alEqual(xaBeA64UseCntGet(useCntM, vname), 1) &&
			alEq(xaAirVOpTag(s0), alSym("var")) &&
			alEqual(xaAirVOpArg1(s0), vname) &&
			alEq(xaAirVOpTag(shOp), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(shOp)) &&
			(!f64p(xaAirVOpArg1(shOp))))) {
			return nil
		} else {
			sh := alMod(xaAirVOpArg1(shOp), 64)
			a0s := xaAirInstArgs(ins0)
			x0 := nth(0, a0s)
			x1 := nth(1, a0s)
			m1P := (alEq(xaAirVOpTag(x1), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(x1)) &&
				(!f64p(xaAirVOpArg1(x1))))
			m0P := ((!alTruthy(m1P)) &&
				alEq(xaAirVOpTag(x0), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(x0)) &&
				(!f64p(xaAirVOpArg1(x0))))
			if ((sh == 0) || (!(alTruthy(m1P) || alTruthy(m0P)))) {
				return nil
			} else {
				srcOp := func() any { if alTruthy(m1P) { return x0 }; return x1 }()
				rawM := xaAirVOpArg1(func() any { if alTruthy(m1P) { return x1 }; return x0 }())
				u := alMod(rawM, alBigInt("18446744073709551616"))
				ms := xaBeA64U64Shr(u, sh)
				bm := func() any { if alEqual(ms, 0) { return nil }; return xaBeA64EncodeBitmask(ms) }()
				if ((!(bm == nil)) && (nth(0, bm) == 1) && (nth(1, bm) == 0) && (alWrap((sh + nth(2, bm))) <= 63)) {
					return []any{
						alSym("ubfm"),
						xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
						srcOp,
						sh,
						alWrap((sh + nth(2, bm))),
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Match 64-bit `l.shl` by `k1` feeding `l.sar`/`l.shr` by `k2` (`1 <= k1 <= k2 <= 63`) for 1-insn `sbfx`/`ubfx`.
func xaBeA64MatchShlRshBfx(ins0 any, ins1 any, op1s any, useCntM any, locMap any, vmap any, fr any) any {
	d0s := xaAirInstDsts(ins0)
	d1s := xaAirInstDsts(ins1)
	if (!(pairp(d0s) && (alTail(d0s) == nil) && pairp(d1s) && (alTail(d1s) == nil))) {
		return nil
	} else {
		d0 := alHead(d0s)
		d1 := alHead(d1s)
		vname := xaAirVDstName(d0)
		a0s := xaAirInstArgs(ins0)
		a1s := xaAirInstArgs(ins1)
		k1Op := nth(1, a0s)
		s0 := nth(0, a1s)
		k2Op := nth(1, a1s)
		if (!(alTruthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
			alTruthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
			alEqual(xaBeA64UseCntGet(useCntM, vname), 1) &&
			alEq(xaAirVOpTag(s0), alSym("var")) &&
			alEqual(xaAirVOpArg1(s0), vname) &&
			alEq(xaAirVOpTag(k1Op), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(k1Op)) &&
			(!f64p(xaAirVOpArg1(k1Op))) &&
			alEq(xaAirVOpTag(k2Op), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(k2Op)) &&
			(!f64p(xaAirVOpArg1(k2Op))))) {
			return nil
		} else {
			k1 := alMod(xaAirVOpArg1(k1Op), 64)
			k2 := alMod(xaAirVOpArg1(k2Op), 64)
			if ((k1 >= 1) && (k2 >= k1)) {
				return []any{
					func() any { if (alEq(op1s, alSym("l.sar")) || alEqual(op1s, "l.sar")) { return alSym("sbfm") }; return alSym("ubfm") }(),
					xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
					nth(0, a0s),
					alWrap((k2 - k1)),
					alWrap((63 - k1)),
				}
			} else {
				return nil
			}
		}
	}
}

// Lower a fused bitfield extract (`sbfm`/`ubfm`) directly into one ARMv8 `sbfx`/`ubfx` instruction.
func xaBeA64EmitFusedBfx(m any, ctx any, st any) any {
	op := nth(0, m)
	dstXloc := nth(1, m)
	srcOp := nth(2, m)
	immr := nth(3, m)
	imms := nth(4, m)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	dg := xaBeA64OpGprId(dstXloc)
	rd := func() any { if (dg >= 0) { return dg }; return 16 }()
	sg := xaBeA64OpGprReg(srcOp, locMap, vmap, fr)
	rs := func() any { if (sg >= 0) { return sg }; return 16 }()
	st1 := func() any { if (sg >= 0) { return st }; return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st) }()
	__th_1 := st1
	__th_2 := xaBeA64Emit([]any{op, rd, rs, immr, imms}, __th_1)
	return xaBeA64StoreGpr(dstXloc, rd, __th_2)
}

// Lower a fused `l.shr` + low-bitmask `l.and` directly into a single ARMv8 `ubfx` (`ubfm`) instruction.
func xaBeA64EmitFusedUbfx(m any, ctx any, st any) any {
	return xaBeA64EmitFusedBfx(alCons(alSym("ubfm"), m), ctx, st)
}

// Return true when immediate `op` already encodes directly in one instruction for 64-bit ALU op `op1`.
func xaBeA64AluImm1insnP(op1 any, op any) any {
	if (!(alEq(xaAirVOpTag(op), alSym("imm-i")) &&
		numberp(xaAirVOpArg1(op)) &&
		(!f64p(xaAirVOpArg1(op))))) {
		return nil
	} else {
		v := xaAirVOpArg1(op)
		if (alEqual(op1, "l.add") || alEqual(op1, "l.ptr.add") || alEqual(op1, "l.sub")) {
			return (((v >= -4095) && (v <= 4095)) ||
				((v >= -16773120) &&
					(v <= 16773120) &&
					(alMod(func() any { if (v < 0) { return (0 - v) }; return v }(), 4096) == 0)))
		} else if (alEqual(op1, "l.and") || alEqual(op1, "l.or") || alEqual(op1, "l.xor")) {
			return (!(xaBeA64EncodeBitmask(v) == nil))
		} else {
			return nil
		}
	}
}

// Match 64-bit constant shift (`l.shl`/`l.shr`/`l.sar`) feeding 64-bit `l.add`/`l.sub`/`l.and`/`l.or`/`l.xor`/`l.ptr.add`
// whenever at least one operand is in a GPR and `other-op` is not already a 1-instruction immediate.
func xaBeA64MatchShiftAlu(ins0 any, ins1 any, useCntM any, locMap any, vmap any, fr any) any {
	op0 := alStr(xaAirInstOp(ins0))
	if (!(alEqual(op0, "l.shl") || alEqual(op0, "l.shr") || alEqual(op0, "l.sar"))) {
		return nil
	} else {
		op1 := alStr(xaAirInstOp(ins1))
		mn := xaBeA64ShiftedAluOp(op1, op0)
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if ((mn == nil) || (!(pairp(d0s) && (alTail(d0s) == nil) && pairp(d1s) && (alTail(d1s) == nil)))) {
			return nil
		} else {
			d0 := alHead(d0s)
			d1 := alHead(d1s)
			vname := xaAirVDstName(d0)
			a0s := xaAirInstArgs(ins0)
			shOp := nth(1, a0s)
			if (!(alTruthy(xaBeA64Ty64P(xaAirVDstType(d0))) &&
				alTruthy(xaBeA64Ty64P(xaAirVDstType(d1))) &&
				alEqual(xaBeA64UseCntGet(useCntM, vname), 1) &&
				alEq(xaAirVOpTag(shOp), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(shOp)) &&
				(!f64p(xaAirVOpArg1(shOp))))) {
				return nil
			} else {
				a1s := xaAirInstArgs(ins1)
				x0 := nth(0, a1s)
				x1 := nth(1, a1s)
				rhsMatch := (alEq(xaAirVOpTag(x1), alSym("var")) && alEqual(xaAirVOpArg1(x1), vname))
				lhsMatch := ((!alTruthy(rhsMatch)) &&
					(!(alEqual(op1, "l.sub"))) &&
					alEq(xaAirVOpTag(x0), alSym("var")) &&
					alEqual(xaAirVOpArg1(x0), vname))
				if (!(alTruthy(rhsMatch) || alTruthy(lhsMatch))) {
					return nil
				} else {
					otherOp := func() any { if alTruthy(rhsMatch) { return x0 }; return x1 }()
					srcOp := nth(0, a0s)
					og := xaBeA64OpGprReg(otherOp, locMap, vmap, fr)
					sg := xaBeA64OpGprReg(srcOp, locMap, vmap, fr)
					if (((og < 0) && (sg < 0)) || alTruthy(xaBeA64AluImm1insnP(op1, otherOp))) {
						return nil
					} else {
						return []any{
							mn,
							xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
							otherOp,
							og,
							srcOp,
							sg,
							alMod(xaAirVOpArg1(shOp), 64),
						}
					}
				}
			}
		}
	}
}

// Lower a fused shift + ALU/logical pair into one AArch64 shifted-register instruction.
func xaBeA64EmitFusedShiftAlu(m any, ctx any, st any) any {
	mn := nth(0, m)
	dstXloc := nth(1, m)
	otherOp := nth(2, m)
	og := nth(3, m)
	srcOp := nth(4, m)
	sg := nth(5, m)
	cnt := nth(6, m)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	dg := xaBeA64OpGprId(dstXloc)
	rd := func() any { if (dg >= 0) { return dg }; return 16 }()
	rn := func() any { if (og >= 0) { return og }; return 16 }()
	rm := func() any { if (sg >= 0) { return sg }; return 16 }()
	st1 := func() any {
		if (og < 0) {
			return xaBeA64LoadOpGpr(otherOp, 16, locMap, vmap, fr, nil, dataMap, st)
		} else if (sg < 0) {
			return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st)
		} else {
			return st
		}
	}()
	__th_1 := st1
	__th_2 := xaBeA64Emit([]any{mn, rd, rn, rm, cnt}, __th_1)
	return xaBeA64StoreGpr(dstXloc, rd, __th_2)
}

// Match 64-bit `l.mul` feeding 64-bit `l.add` or `l.sub` (as subtrahend) for single-instruction `madd`/`msub`.
func xaBeA64MatchMulAddsub(ins0 any, ins1 any, useCntM any, locMap any, vmap any, fr any) any {
	if (!(alEqual(xaBeA64OpStr(xaAirInstOp(ins0)), "l.mul"))) {
		return nil
	} else {
		op1 := xaBeA64OpStr(xaAirInstOp(ins1))
		isAdd := alEqual(op1, "l.add")
		isSub := ((!alTruthy(isAdd)) && alEqual(op1, "l.sub"))
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if (!((alTruthy(isAdd) || alTruthy(isSub)) &&
			pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(d1s) &&
			(alTail(d1s) == nil))) {
			return nil
		} else {
			d0 := alHead(d0s)
			d1 := alHead(d1s)
			pname := xaAirVDstName(d0)
			if (!(alEqual(xaBeA64OpStr(xaAirVDstType(d0)), "i64") &&
				alEqual(xaBeA64OpStr(xaAirVDstType(d1)), "i64") &&
				alEqual(xaBeA64UseCntGet(useCntM, pname), 1))) {
				return nil
			} else {
				a1s := xaAirInstArgs(ins1)
				x0 := nth(0, a1s)
				x1 := nth(1, a1s)
				rhsMatch := (alEq(xaAirVOpTag(x1), alSym("var")) && alEqual(xaAirVOpArg1(x1), pname))
				lhsMatch := alAnd(
					isAdd,
					func() any {
						return ((!alTruthy(rhsMatch)) &&
							alEq(xaAirVOpTag(x0), alSym("var")) &&
							alEqual(xaAirVOpArg1(x0), pname))
					},
				)
				if (!(alTruthy(rhsMatch) || alTruthy(lhsMatch))) {
					return nil
				} else {
					a0s := xaAirInstArgs(ins0)
					opA := nth(0, a0s)
					opB := nth(1, a0s)
					opC := func() any { if alTruthy(rhsMatch) { return x0 }; return x1 }()
					ag := xaBeA64OpGprReg(opA, locMap, vmap, fr)
					bg := xaBeA64OpGprReg(opB, locMap, vmap, fr)
					cg := xaBeA64OpGprReg(opC, locMap, vmap, fr)
					ng := alWrap((func() any { if (ag >= 0) { return 1 }; return 0 }() + alWrap((func() any { if (bg >= 0) { return 1 }; return 0 }() + func() any { if (cg >= 0) { return 1 }; return 0 }()))))
					if (ng < 2) {
						return nil
					} else {
						return []any{
							func() any { if alTruthy(isAdd) { return alSym("madd") }; return alSym("msub") }(),
							xaBeA64VregLoc(xaAirVDstName(d1), locMap, vmap, fr),
							opA,
							ag,
							opB,
							bg,
							opC,
							cg,
						}
					}
				}
			}
		}
	}
}

// Lower a fused `l.mul` + `l.add`/`l.sub` pair into 1-insn `add-r-lsl`/`sub-r-lsl` (power-of-two factor) or `madd`/`msub`.
func xaBeA64EmitFusedMulAddsub(m any, ctx any, st any) any {
	mop := nth(0, m)
	dstXloc := nth(1, m)
	opA := nth(2, m)
	ag := nth(3, m)
	opB := nth(4, m)
	bg := nth(5, m)
	opC := nth(6, m)
	cg := nth(7, m)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	dg := xaBeA64OpGprId(dstXloc)
	rd := func() any { if (dg >= 0) { return dg }; return 16 }()
	kb := func() any { if ((ag >= 0) && (cg >= 0) && alEq(xaAirVOpTag(opB), alSym("imm-i"))) { return xaBeA64ImmPow2K(xaAirVOpArg1(opB)) }; return -1 }()
	ka := func() any { if ((kb < 0) && (bg >= 0) && (cg >= 0) && alEq(xaAirVOpTag(opA), alSym("imm-i"))) { return xaBeA64ImmPow2K(xaAirVOpArg1(opA)) }; return -1 }()
	if (kb > 0) {
		__th_1 := st
		__th_2 := xaBeA64Emit(
			[]any{
				func() any { if alEq(mop, alSym("madd")) { return alSym("add-r-lsl") }; return alSym("sub-r-lsl") }(),
				rd,
				cg,
				ag,
				kb,
			},
			__th_1,
		)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	} else if (ka > 0) {
		__th_1 := st
		__th_2 := xaBeA64Emit(
			[]any{
				func() any { if alEq(mop, alSym("madd")) { return alSym("add-r-lsl") }; return alSym("sub-r-lsl") }(),
				rd,
				cg,
				bg,
				ka,
			},
			__th_1,
		)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	} else {
		ra := func() any { if (ag >= 0) { return ag }; return 16 }()
		rb := func() any { if (bg >= 0) { return bg }; return 16 }()
		rc := func() any { if (cg >= 0) { return cg }; return 16 }()
		st1 := func() any {
			if (ag < 0) {
				return xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, st)
			} else if (bg < 0) {
				return xaBeA64LoadOpGpr(opB, 16, locMap, vmap, fr, nil, dataMap, st)
			} else if (cg < 0) {
				return xaBeA64LoadOpGpr(opC, 16, locMap, vmap, fr, nil, dataMap, st)
			} else {
				return st
			}
		}()
		__th_1 := st1
		__th_2 := xaBeA64Emit([]any{mop, rd, ra, rb, rc}, __th_1)
		return xaBeA64StoreGpr(dstXloc, rd, __th_2)
	}
}

// Per-instruction entry of the block lowering loop: the 3-instruction 64-bit rotate idiom first
// (`xa-be-a64-try-rotate`), then the 2-instruction isel fusions of `xa-be-a64-lower-blk-insts-fuse`.
// local
func xaBeA64LowerBlkInstsOp(insts any, i any, n any, bstart any, airFn any, ctx any, st0 any, ins any, op0 any, c0 any) any {
	st := xaBeA64EvMark(ctx, i, xaDwsX64CkptAt(insts, i, st0))
	rot := func() any { if ((c0 == 108) && (alLen(op0) > 2) && (alAt(op0, 2) == 115)) { return xaBeA64TryRotate(insts, i, n, airFn, ctx, st) }; return nil }()
	if (rot == nil) {
		return xaBeA64LowerBlkInstsFuse(insts, i, n, bstart, airFn, ctx, st, ins, op0, c0)
	} else {
		return xaBeA64LowerBlkInsts(insts, alWrap((i + 3)), n, bstart, airFn, ctx, rot)
	}
}

// Sequentially lower a block's non-fused instructions, decoding each opcode string once and gating 2-op isel fusions on leading bytes.
// local
func xaBeA64LowerBlkInstsFuse(insts any, i any, n any, bstart any, airFn any, ctx any, st any, ins any, op0 any, c0 any) any {
	if (i >= n) {
		return st
	} else if (alWrap((i + 1)) < n) {
		ins1 := xaAirVInstAt(insts, alWrap((i + 1)))
		op1 := xaBeA64OpStr(xaAirInstOp(ins1))
		c01 := func() any { if (alLen(op1) > 0) { return alAt(op1, 0) }; return 0 }()
		if ((c0 == 108) && (c01 == 108)) {
			c20 := func() any { if (alLen(op0) > 2) { return alAt(op0, 2) }; return 0 }()
			c21 := func() any { if (alLen(op1) > 2) { return alAt(op1, 2) }; return 0 }()
			useCntM := alAt(ctx, 8)
			locMap := alAt(ctx, 2)
			vmap := alAt(ctx, 3)
			fr := alAt(ctx, 4)
			if ((((c21 == 122) && alEqual(op1, "l.zext")) || ((c21 == 115) && alEqual(op1, "l.sext"))) &&
				(c20 == 108) &&
				(alEqual(op0, "l.load") ||
					alEqual(op0, "l.load.imm") ||
					alEqual(op0, "l.load.vol") ||
					alEqual(op0, "l.load.acq") ||
					alEqual(op0, "l.load.sc") ||
					alEqual(op0, "l.loadx")) &&
				(!(xaBeA64FusibleLoadExtKind(ins, ins1, useCntM) == nil))) {
				zextP := alEqual(op1, "l.zext")
				zd0 := alHead(xaAirInstDsts(ins1))
				zd0Xloc := xaBeA64VregLoc(xaAirVDstName(zd0), locMap, vmap, fr)
				dty0 := xaAirVDstType(alHead(xaAirInstDsts(ins)))
				st1 := func() any {
					if alEqual(op0, "l.loadx") {
						return xaBeA64EmitLoadxEx(zd0Xloc, xaAirInstArgs(ins), dty0, zextP, locMap, vmap, fr, alAt(ctx, 1), st)
					} else {
						return xaBeA64EmitLoadEx(
							zd0Xloc,
							xaAirInstArgs(ins),
							dty0,
							(alEqual(op0, "l.load.acq") || alEqual(op0, "l.load.sc")),
							zextP,
							locMap,
							vmap,
							fr,
							alAt(ctx, 1),
							st,
						)
					}
				}()
				return xaBeA64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, st1)
			} else if ((c21 == 115) && alEqual(op1, "l.select")) {
				csM := xaBeA64MatchCmpSelect(ins, ins1, useCntM, locMap, vmap, fr)
				if (!(csM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedCmpSelect(csM, ins, airFn, ctx, st),
					)
				} else {
					ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
					st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
					return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
				}
			} else if ((c20 == 97) && (c21 == 115) && alEqual(op0, "l.and") && alEqual(op1, "l.shr")) {
				bfM := xaBeA64MatchAndShrUbfx(ins, ins1, useCntM, locMap, vmap, fr)
				if (!(bfM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedBfx(bfM, ctx, st),
					)
				} else {
					ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
					st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
					return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
				}
			} else if ((c20 == 115) &&
				(c21 == 115) &&
				alEqual(op0, "l.shl") &&
				(alEqual(op1, "l.sar") || alEqual(op1, "l.shr"))) {
				bfM := xaBeA64MatchShlRshBfx(ins, ins1, op1, useCntM, locMap, vmap, fr)
				if (!(bfM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedBfx(bfM, ctx, st),
					)
				} else {
					ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
					st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
					return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
				}
			} else if ((c20 == 115) &&
				(c21 == 97) &&
				(alEqual(op0, "l.shr") || alEqual(op0, "l.sar")) &&
				alEqual(op1, "l.and")) {
				ubM := xaBeA64MatchUbfx(ins, ins1, useCntM, locMap, vmap, fr)
				if (!(ubM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedUbfx(ubM, ctx, st),
					)
				} else {
					saM := xaBeA64MatchShiftAlu(ins, ins1, useCntM, locMap, vmap, fr)
					if (!(saM == nil)) {
						return xaBeA64LowerBlkInsts(
							insts,
							alWrap((i + 2)),
							n,
							bstart,
							airFn,
							ctx,
							xaBeA64EmitFusedShiftAlu(saM, ctx, st),
						)
					} else {
						ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
						st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
						return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
					}
				}
			} else if ((c20 == 115) &&
				(alEqual(op0, "l.shl") || alEqual(op0, "l.shr") || alEqual(op0, "l.sar")) &&
				(alEqual(op1, "l.add") ||
					alEqual(op1, "l.ptr.add") ||
					alEqual(op1, "l.sub") ||
					alEqual(op1, "l.and") ||
					alEqual(op1, "l.or") ||
					alEqual(op1, "l.xor"))) {
				saM := xaBeA64MatchShiftAlu(ins, ins1, useCntM, locMap, vmap, fr)
				if (!(saM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedShiftAlu(saM, ctx, st),
					)
				} else {
					ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
					st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
					return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
				}
			} else if ((c20 == 109) && alEqual(op0, "l.mul") && (alEqual(op1, "l.add") || alEqual(op1, "l.sub"))) {
				maM := xaBeA64MatchMulAddsub(ins, ins1, useCntM, locMap, vmap, fr)
				if (!(maM == nil)) {
					return xaBeA64LowerBlkInsts(
						insts,
						alWrap((i + 2)),
						n,
						bstart,
						airFn,
						ctx,
						xaBeA64EmitFusedMulAddsub(maM, ctx, st),
					)
				} else {
					ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
					st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
					return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
				}
			} else {
				ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
				st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
				return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
			}
		} else {
			ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
			st1 := xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
			return xaBeA64LowerBlkInstsOp(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1, ins1, op1, c01)
		}
	} else {
		ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
		return xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, op0, c0)
	}
}

// Sequentially lower a block's non-fused instructions, gating 2-op isel fusions in O(1) on opcode strings.
func xaBeA64LowerBlkInsts(insts any, i any, n any, bstart any, airFn any, ctx any, st any) any {
	if (i >= n) {
		return st
	} else {
		ins := xaAirVInstAt(insts, i)
		op0 := xaBeA64OpStr(xaAirInstOp(ins))
		c0 := func() any { if (alLen(op0) > 0) { return alAt(op0, 0) }; return 0 }()
		return xaBeA64LowerBlkInstsOp(insts, i, n, bstart, airFn, ctx, st, ins, op0, c0)
	}
}

// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
// one `ror xd, xn, #(64-k)` (EXTR) from x's register into the destination's (x16 when spilled). Returns the new
// state, or nil. Writing d two instructions early is safe: only x and the dead halves end their lives in the window.
func xaBeA64TryRotate(insts any, i any, n any, airFn any, ctx any, st any) any {
	m := xaAirRotlMatch(insts, i, n, xaAirFnValtbl(airFn))
	if ((m == nil) ||
		(!(alEqual(xaBeA64UseCntGet(alAt(ctx, 8), nth(3, m)), 1))) ||
		(!(alEqual(xaBeA64UseCntGet(alAt(ctx, 8), nth(4, m)), 1)))) {
		return nil
	} else {
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		fr := alAt(ctx, 4)
		dXloc := xaBeA64VregLoc(nth(2, m), locMap, vmap, fr)
		dg := xaBeA64OpGprId(dXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		xg := xaBeA64OpGprId(xaBeA64VregLoc(alHead(m), locMap, vmap, fr))
		rn := func() any { if (xg >= 0) { return xg }; return rd }()
		st1 := func() any { if (xg >= 0) { return st }; return xaBeA64LoadOpGpr([]any{alSym("var"), alHead(m)}, rd, locMap, vmap, fr, nil, alAt(ctx, 1), st) }()
		__th_1 := st1
		__th_2 := xaBeA64Emit([]any{alSym("ror-i64"), rd, rn, alWrap((64 - nth(1, m)))}, __th_1)
		return xaBeA64StoreGpr(dXloc, rd, __th_2)
	}
}

// Single-dispatch branch-fusion classifier checking `last-ins` and `br-cond-only-in-term-p` at most once per `br` block.
// Returns `(cons 'tbz m)`, `(cons 'tst m)`, `(cons 'shc m)`, `'fuse`, or `nil`.
// local
func xaBeA64MatchBrFusion(insts any, ni any, term any, useCntM any, airFn any, ctx any, fromBjoinP any) any {
	targs := xaAirTermArgs(term)
	if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
		return nil
	} else {
		cname := xaAirVOpArg1(alHead(targs))
		lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
		lop := xaBeA64OpStr(xaAirInstOp(lastIns))
		ldsts := xaAirInstDsts(lastIns)
		if (alTruthy(xaBeA64CmpOpP(lop)) || alEqual(lop, "l.fcmp")) {
			if (!(pairp(ldsts) &&
				(alTail(ldsts) == nil) &&
				alEqual(xaAirVDstName(alHead(ldsts)), cname) &&
				alTruthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, alAt(ctx, 7), fromBjoinP)))) {
				return nil
			} else if ((ni < 2) || alEqual(lop, "l.fcmp")) {
				return alSym("fuse")
			} else {
				prevIns := xaAirVInstAt(insts, alWrap((ni - 2)))
				pop := xaBeA64OpStr(xaAirInstOp(prevIns))
				if (alEqual(pop, "l.and") && (alEqual(lop, "l.eq") || alEqual(lop, "l.ne"))) {
					tbzM := xaBeA64MatchTbzBrEx(insts, ni, term, useCntM, airFn, alAt(ctx, 7), fromBjoinP)
					if (!(tbzM == nil)) {
						return alCons(alSym("tbz"), tbzM)
					} else {
						tstM := xaBeA64MatchTstBrEx(insts, ni, term, useCntM, ctx, airFn, fromBjoinP)
						if (!(tstM == nil)) {
							return alCons(alSym("tst"), tstM)
						} else {
							return alSym("fuse")
						}
					}
				} else if (alEqual(pop, "l.shl") || alEqual(pop, "l.shr") || alEqual(pop, "l.sar")) {
					shcM := xaBeA64MatchShiftCmpBrEx(insts, ni, term, useCntM, ctx, airFn, fromBjoinP)
					if (!(shcM == nil)) {
						return alCons(alSym("shc"), shcM)
					} else {
						return alSym("fuse")
					}
				} else {
					return alSym("fuse")
				}
			}
		} else if (alEqual(lop, "l.add.ovf") ||
			alEqual(lop, "l.sub.ovf") ||
			alEqual(lop, "l.mul.ovf") ||
			alEqual(lop, "l.add.c") ||
			alEqual(lop, "l.sub.c")) {
			if (pairp(ldsts) &&
				pairp(alTail(ldsts)) &&
				alEqual(xaAirVDstName(nth(1, ldsts)), cname) &&
				alTruthy(xaBeA64BrCondOnlyInTermP(cname, targs, useCntM, airFn, alAt(ctx, 7), fromBjoinP))) {
				return alSym("fuse")
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Emit all blocks in hot-before-cold order with sandbox loop-header fuel checks, handler entries, and branch fusion.
func xaBeA64LowerBlksLoop(ord any, airFn any, ctx any, st any) any {
	if (ord == nil) {
		return st
	} else {
		bid := alHead(ord)
		nextBid := func() any { if pairp(alTail(ord)) { return alHead(alTail(ord)) }; return nil }()
		blk := xaAirVBlkAt(xaAirFnBlocks(airFn), bid)
		blbl := xaBeA64BlockLabel(alAt(ctx, 6), bid)
		ivinfo := xaAirRaResIvinfo(alAt(ctx, 5))
		bsh := alGet(xaAirRaIvinfoBlkSpans(ivinfo), bid)
		bstart := func() any { if (bsh == nil) { return 0 }; return alHead(bsh) }()
		st0 := xaBeA64Emit([]any{alSym("lbl"), blbl}, xaBeA64EvMark(ctx, alWrap((-1 - bid)), st))
		jmap := func() any { if (alLen(ctx) > 11) { return alAt(ctx, 11) }; return nil }()
		jlbl := func() any { if (jmap == nil) { return nil }; return alGet(jmap, bid) }()
		st0a := func() any { if (jlbl == nil) { return st0 }; return xaBeA64Emit([]any{alSym("lbl"), jlbl}, st0) }()
		battrs := xaAirBlkAttrs(blk)
		lhTickP := alAnd(
			xaCmodSandboxP(nth(2, st0a)),
			func() any {
				return alAnd(
					pairp(battrs),
					func() any {
						return alAnd(
							xaAirVHasAttrP(battrs, "loop-header"),
							func() any {
								return (!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airFn), "noguard"))))
							},
						)
					},
				)
			},
		)
		st0b := func() any { if alTruthy(lhTickP) { return xaBeA64EmitSbFuel(st0a) }; return st0a }()
		handlerP := alAnd(pairp(battrs), func() any { return xaAirVHasAttrP(battrs, "handler") })
		st1 := func() any { if alTruthy(handlerP) { return xaBeA64EmitHandlerEntry(blk, ctx, st0b) }; return st0b }()
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		origTerm := xaAirBlkTerm(blk)
		bjoinM := alAt(ctx, 9)
		term := func() any { if (bjoinM == nil) { return origTerm }; return xaBeA64NormTermBjoin(origTerm, bjoinM) }()
		fromBjoinP := (!(alEq(term, origTerm)))
		bfus := func() any { if ((ni > 0) && (!(term == nil)) && alEqual(xaBeA64OpStr(xaAirTermOp(term)), "br")) { return xaBeA64MatchBrFusion(insts, ni, term, alAt(ctx, 8), airFn, ctx, fromBjoinP) }; return nil }()
		emitN := func() any {
			if pairp(bfus) {
				return alWrap((ni - 2))
			} else if alEq(bfus, alSym("fuse")) {
				return alWrap((ni - 1))
			} else {
				return ni
			}
		}()
		st2 := xaBeA64EvMark(
			ctx,
			ni,
			xaDwsA64CkptEnd(
				insts,
				emitN,
				term,
				xaBeA64LowerBlkInsts(insts, 0, emitN, bstart, airFn, ctx, st1),
			),
		)
		st3 := func() any {
			if pairp(bfus) {
				fk := alHead(bfus)
				fm := alTail(bfus)
				if alEq(fk, alSym("tbz")) {
					return xaBeA64LowerTbzBr(nth(0, fm), nth(1, fm), nth(2, fm), bid, term, nextBid, airFn, ctx, st2)
				} else if alEq(fk, alSym("tst")) {
					return xaBeA64LowerTstBr(fm, bid, term, nextBid, airFn, ctx, st2)
				} else {
					return xaBeA64LowerShiftCmpBr(fm, bid, term, nextBid, airFn, ctx, st2)
				}
			} else if alEq(bfus, alSym("fuse")) {
				return xaBeA64LowerFusedBr(bid, xaAirVInstAt(insts, alWrap((ni - 1))), term, nextBid, airFn, ctx, st2)
			} else {
				return xaBeA64LowerTerm(bid, term, nextBid, airFn, ctx, st2)
			}
		}()
		return xaBeA64LowerBlksLoop(alTail(ord), airFn, ctx, st3)
	}
}

// `st` with the evidence marker `(air-mark k)` on both code streams when `ctx` records AIR emission ranges for the
// dump evidence (slot 15): `k >= 0` opens instruction `k` of the current block (the terminator is `k = ninsts`),
// `k < 0` opens block `-1 - k`. xa-be-a64-ev-strip removes every marker before the post-emission passes.
func xaBeA64EvMark(ctx any, k any, st any) any {
	if ((alLen(ctx) > 15) && (!(alAt(ctx, 15) == nil))) {
		m := []any{alSym("air-mark"), k}
		return alCons(alCons(m, alHead(st)), alCons(alCons(m, alHead(alTail(st))), alTail(alTail(st))))
	} else {
		return st
	}
}

// Defer non-entry `cold` blocks after hot blocks to improve I-cache locality and keep branches short.
func xaBeA64PartitionColdOrderEx(ord any, blks any, bjoinM any, hotAcc any, coldAcc any) any {
	if (ord == nil) {
		return xaAppendFast(reverse(hotAcc), reverse(coldAcc))
	} else {
		bid := alHead(ord)
		blk := xaAirVBlkAt(blks, bid)
		top := xaAirInstOp(xaAirBlkTerm(blk))
		coldP := alAnd(
			(!(bid == 0)),
			func() any {
				return alOr(
					alAnd(
						pairp(xaAirBlkAttrs(blk)),
						func() any {
							return xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")
						},
					),
					func() any {
						return (alEq(top, alSym("trap")) ||
							alEqual(top, "trap") ||
							alEq(top, alSym("unreachable")) ||
							alEqual(top, "unreachable") ||
							((!(bjoinM == nil)) && alHas(bjoinM, xaAirBlkName(blk))))
					},
				)
			},
		)
		if alTruthy(coldP) {
			return xaBeA64PartitionColdOrderEx(alTail(ord), blks, bjoinM, hotAcc, alCons(bid, coldAcc))
		} else {
			return xaBeA64PartitionColdOrderEx(alTail(ord), blks, bjoinM, alCons(bid, hotAcc), coldAcc)
		}
	}
}

// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
func xaBeA64PartitionColdOrder(ord any, blks any, hotAcc any, coldAcc any) any {
	return xaBeA64PartitionColdOrderEx(ord, blks, nil, hotAcc, coldAcc)
}

// Reserve one contiguous integer label range for `n` blocks, avoiding `n` HAMT insertions.
func xaBeA64ReserveBlkLbls(n any, cmod any) any {
	rest := alTail(cmod)
	ids := alTail(rest)
	base := alHead(ids)
	return alCons(base, alCons(alHead(cmod), alCons(alHead(rest), alCons(alWrap((base + n)), alTail(ids)))))
}

// Resolve a block id by addition on the contiguous native path, falling back to map lookup for direct fixtures.
func xaBeA64BlockLabel(labels any, bid any) any {
	if numberp(labels) {
		if (bid == nil) {
			return nil
		} else {
			return alWrap((labels + bid))
		}
	} else {
		return alGet(labels, bid)
	}
}

// Pre-allocate a unique local label for every block id in the function.
func xaBeA64AllocBlkLbls(i any, n any, lblMap any, cmod any) any {
	if (i >= n) {
		return alCons(lblMap, cmod)
	} else {
		lp := xaCmodLabel(".Lb_", cmod)
		return xaBeA64AllocBlkLbls(alWrap((i + 1)), n, alPut(lblMap, i, alHead(lp)), alTail(lp))
	}
}

// Check that an IR immediate operand is an exact fixnum (rejecting floats and out-of-range BigInts).
func xaBeA64ChkFxP(x any) any {
	return alAnd(
		numberp(x),
		func() any {
			return alAnd((!f64p(x)), func() any { return xaBeA64FixnumFits(x) })
		},
	)
}

// Validate that an IR register operand is an integer in 0..31.
func xaBeA64ChkReg31P(r any) any {
	return alAnd(xaBeA64ChkFxP(r), func() any { return ((r >= 0) && (r <= 31)) })
}

// Validate that an IR GPR operand is in 0..30 (rejecting SP/XZR=31 where disallowed, e.g. `cbz`/`tbz`).
func xaBeA64ChkGpr30P(r any) any {
	return alAnd(xaBeA64ChkFxP(r), func() any { return ((r >= 0) && (r <= 30)) })
}

// Validate that a condition code string is a legal ARMv8 condition mnemonic.
func xaBeA64ChkCcP(cc any) any {
	return (stringp(cc) &&
		(alEqual(cc, "eq") ||
			alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "cs") ||
			alEqual(cc, "hs") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "cc") ||
			alEqual(cc, "lo") ||
			alEqual(cc, "b") ||
			alEqual(cc, "mi") ||
			alEqual(cc, "s") ||
			alEqual(cc, "pl") ||
			alEqual(cc, "ns") ||
			alEqual(cc, "vs") ||
			alEqual(cc, "o") ||
			alEqual(cc, "vc") ||
			alEqual(cc, "no") ||
			alEqual(cc, "hi") ||
			alEqual(cc, "a") ||
			alEqual(cc, "ls") ||
			alEqual(cc, "be") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "lt") ||
			alEqual(cc, "l") ||
			alEqual(cc, "gt") ||
			alEqual(cc, "g") ||
			alEqual(cc, "le") ||
			alEqual(cc, "al")))
}

// Validate one emitted AArch64 IR instruction's mnemonic, register ranges, immediate widths,
// scaled alignment, and ARMv8 constraints (such as `stlxr` status reg != value/base reg).
func xaBeA64ChkOneInst(ins any, idx any, errs any) any {
	if (!pairp(ins)) {
		return alCons(alCat("non-pair A64 IR instruction at #", alStr(idx)), errs)
	} else {
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			if (nth(1, ins) == nil) {
				return alCons(alCat("missing label name at #", alStr(idx)), errs)
			} else {
				return errs
			}
		case alSym("movz"), alSym("movk"), alSym("movn"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
				(nth(2, ins) >= 0) &&
				(nth(2, ins) <= 65535) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 3)) {
				return errs
			} else {
				return alCons(alCat("invalid movw operand at #", alStr(idx)), errs)
			}
		case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("fmov-xd"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("fsqrt-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fmov-xs"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("cnt-8b"), alSym("addv-8b"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("tst-r"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) && alTruthy(xaBeA64ChkReg31P(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid 2-reg operand at #", alStr(idx)), errs)
			}
		case alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
				(!(nth(1, ins) == nth(2, ins))) &&
				(!(nth(1, ins) == nth(3, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid stlxr operand at #", alStr(idx)), errs)
			}
		case alSym("add-r"), alSym("adds-r"), alSym("sub-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su1"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid 3-reg operand at #", alStr(idx)), errs)
			}
		case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
				(nth(4, ins) >= 0) &&
				(nth(4, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid shifted 3-reg operand at #", alStr(idx)), errs)
			}
		case alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid shifted cmp/tst operand at #", alStr(idx)), errs)
			}
		case alSym("msub"), alSym("madd"), alSym("fmadd-d"), alSym("fmadd-s"), alSym("fmsub-d"), alSym("fmsub-s"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(4, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid 4-reg operand at #", alStr(idx)), errs)
			}
		case alSym("add-i"), alSym("add-i12"), alSym("sub-i"), alSym("sub-i12"), alSym("adds-i"), alSym("adds-i12"), alSym("subs-i"), alSym("subs-i12"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 4095)) {
				return errs
			} else {
				return alCons(alCat("invalid imm12 operand at #", alStr(idx)), errs)
			}
		case alSym("cmp-i"), alSym("cmp-i12"), alSym("cmn-i"), alSym("cmn-i12"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
				(nth(2, ins) >= 0) &&
				(nth(2, ins) <= 4095)) {
				return errs
			} else {
				return alCons(alCat("invalid cmp-i operand at #", alStr(idx)), errs)
			}
		case alSym("ccmp-i"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
				(nth(2, ins) >= 0) &&
				(nth(2, ins) <= 31) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 15) &&
				alTruthy(xaBeA64ChkCcP(nth(4, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid ccmp-i operand at #", alStr(idx)), errs)
			}
		case alSym("ror-i32"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 31)) {
				return errs
			} else {
				return alCons(alCat("invalid ror-i32 operand at #", alStr(idx)), errs)
			}
		case alSym("ror-i64"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid ror-i64 operand at #", alStr(idx)), errs)
			}
		case alSym("and-bm"), alSym("orr-bm"), alSym("eor-bm"), alSym("and-bm0"), alSym("orr-bm0"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 63) &&
				alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
				(nth(4, ins) >= 0) &&
				(nth(4, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid bitfield operand at #", alStr(idx)), errs)
			}
		case alSym("tst-bm"), alSym("tst-bm0"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
				(nth(2, ins) >= 0) &&
				(nth(2, ins) <= 63) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid tst-bm operand at #", alStr(idx)), errs)
			}
		case alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("fcsel-d"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
				alTruthy(xaBeA64ChkCcP(nth(4, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid csel operand at #", alStr(idx)), errs)
			}
		case alSym("cset"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) && alTruthy(xaBeA64ChkCcP(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid cset operand at #", alStr(idx)), errs)
			}
		case alSym("ldur-x"), alSym("stur-x"), alSym("ldur-w"), alSym("stur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("stur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("stur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("stur-d"), alSym("ldur-s"), alSym("stur-s"), alSym("ldur-q"), alSym("stur-q"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= -256) &&
				(nth(3, ins) <= 255)) {
				return errs
			} else {
				return alCons(alCat("invalid unscaled mem simm9 operand at #", alStr(idx)), errs)
			}
		case alSym("ldr-x"), alSym("str-x"), alSym("ldr-w"), alSym("str-w"), alSym("ldrsw-x"), alSym("ldr-h"), alSym("str-h"), alSym("ldrsh-x"), alSym("ldr-b"), alSym("str-b"), alSym("ldrsb-x"), alSym("ldr-d"), alSym("str-d"), alSym("ldr-s"), alSym("str-s"), alSym("ldr-q"), alSym("str-q"):
			sc := func() any {
				if (alEq(op, alSym("ldr-x")) ||
					alEq(op, alSym("str-x")) ||
					alEq(op, alSym("ldr-d")) ||
					alEq(op, alSym("str-d"))) {
					return 8
				} else if (alEq(op, alSym("ldr-w")) ||
					alEq(op, alSym("str-w")) ||
					alEq(op, alSym("ldrsw-x")) ||
					alEq(op, alSym("ldr-s")) ||
					alEq(op, alSym("str-s"))) {
					return 4
				} else if (alEq(op, alSym("ldr-h")) || alEq(op, alSym("str-h")) || alEq(op, alSym("ldrsh-x"))) {
					return 2
				} else if (alEq(op, alSym("ldr-q")) || alEq(op, alSym("str-q"))) {
					return 16
				} else {
					return 1
				}
			}()
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
				(nth(3, ins) >= 0) &&
				(nth(3, ins) <= alWrap((4095 * sc))) &&
				(alMod(nth(3, ins), sc) == 0)) {
				return errs
			} else {
				return alCons(alCat("invalid scaled mem operand at #", alStr(idx)), errs)
			}
		case alSym("ldr-rx"), alSym("str-rx"), alSym("ldr-rw"), alSym("str-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("str-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("str-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("str-rd"), alSym("ldr-rs"), alSym("str-rs"), alSym("ldr-rq"), alSym("str-rq"):
			if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
				alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
				alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
				((nth(4, ins) == 0) || (nth(4, ins) == 1))) {
				return errs
			} else {
				return alCons(alCat("invalid reg-offset mem operand at #", alStr(idx)), errs)
			}
		default:
			return xaBeA64ChkOneInstG2(ins, idx, errs, op)
		}
	}
}

// Dispatch group 2 of `xa-be-a64-chk-one-inst` covering the `stp-pre stp-off stp-d-off stp-q-off` through `v-movi0` arms, split out to
// respect the function size cap; it also holds the original fallback.
// local
func xaBeA64ChkOneInstG2(ins any, idx any, errs any, op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("stp-pre"), alSym("stp-off"), alSym("stp-d-off"), alSym("stp-q-off"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
			(nth(4, ins) >= -64) &&
			(nth(4, ins) <= 63)) {
			return errs
		} else {
			return alCons(alCat("invalid stp pair operand at #", alStr(idx)), errs)
		}
	case alSym("ldp-post"), alSym("ldp-off"), alSym("ldp-d-off"), alSym("ldp-q-off"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			(!(alEqual(nth(1, ins), nth(2, ins)))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
			(nth(4, ins) >= -64) &&
			(nth(4, ins) <= 63)) {
			return errs
		} else {
			return alCons(alCat("invalid ldp pair operand at #", alStr(idx)), errs)
		}
	case alSym("b"), alSym("bl"):
		if (nth(1, ins) == nil) {
			return alCons(alCat("missing branch target at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case alSym("bcond"):
		if (alTruthy(xaBeA64ChkCcP(nth(1, ins))) && (!(nth(2, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid bcond operand at #", alStr(idx)), errs)
		}
	case alSym("cbz"), alSym("cbnz"):
		if (alTruthy(xaBeA64ChkGpr30P(nth(1, ins))) && (!(nth(2, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid cbz/cbnz operand at #", alStr(idx)), errs)
		}
	case alSym("tbz"), alSym("tbnz"):
		if (alTruthy(xaBeA64ChkGpr30P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 63) &&
			(!(nth(3, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid tbz/tbnz operand at #", alStr(idx)), errs)
		}
	case alSym("adr-lbl"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) && (!(nth(2, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid adr-lbl operand at #", alStr(idx)), errs)
		}
	case alSym("adr-lbl-add"):
		if (alTruthy(xaBeA64ChkGpr30P(nth(1, ins))) &&
			(!(nth(2, ins) == nil)) &&
			alTruthy(xaBeA64ChkFxP(nth(3, ins))) &&
			(nth(3, ins) >= 0) &&
			(nth(3, ins) <= 7)) {
			return errs
		} else {
			return alCons(alCat("invalid adr-lbl-add operand at #", alStr(idx)), errs)
		}
	case alSym("adr-ldr-x"):
		if (alTruthy(xaBeA64ChkGpr30P(nth(1, ins))) && (!(nth(2, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid adr-ldr-x operand at #", alStr(idx)), errs)
		}
	case alSym("adr-str-x"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkGpr30P(nth(2, ins))) &&
			(!(alEqual(nth(1, ins), nth(2, ins)))) &&
			(!(nth(3, ins) == nil))) {
			return errs
		} else {
			return alCons(alCat("invalid adr-str-x operand at #", alStr(idx)), errs)
		}
	case alSym("br"), alSym("blr"), alSym("msr-tpidr"), alSym("mrs-tpidr"), alSym("mrs-cntvct"), alSym("dc-cvau"), alSym("dc-cvac"), alSym("dc-civac"), alSym("dc-ivac"), alSym("ic-ivau"), alSym("mrs-ctr-el0"):
		if alTruthy(xaBeA64ChkReg31P(nth(1, ins))) {
			return errs
		} else {
			return alCons(alCat("invalid single-reg operand at #", alStr(idx)), errs)
		}
	case alSym("mrs-sysreg"), alSym("msr-sysreg"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 32767)) {
			return errs
		} else {
			return alCons(alCat("invalid sysreg operand at #", alStr(idx)), errs)
		}
	case alSym("ret"), alSym("nop"), alSym("align8"), alSym("align16"), alSym("align32"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"):
		return errs
	case alSym("svc"), alSym("hvc"), alSym("smc"), alSym("brk"):
		if (alTruthy(xaBeA64ChkFxP(nth(1, ins))) && (nth(1, ins) >= 0) && (nth(1, ins) <= 65535)) {
			return errs
		} else {
			return alCons(alCat("invalid svc/brk imm at #", alStr(idx)), errs)
		}
	case alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"):
		if (alTruthy(xaBeA64ChkVArrP(op, nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(4, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON 3-reg operand at #", alStr(idx)), errs)
		}
	case alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-sdot-s4"), alSym("v-zip1-d"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid signed-dot 3-reg operand at #", alStr(idx)), errs)
		}
	case alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-rev32"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256su0"), alSym("v-saddlp-s4"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) && alTruthy(xaBeA64ChkReg31P(nth(2, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON 2-reg operand at #", alStr(idx)), errs)
		}
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-fsqrt"):
		if (alTruthy(xaBeA64ChkVArrP(op, nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON arrangement/register operand at #", alStr(idx)), errs)
		}
	case alSym("v-ushr"), alSym("v-usra"):
		if (alTruthy(xaBeA64ChkVArrP(op, nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(4, ins))) &&
			(nth(4, ins) >= 1) &&
			(nth(4, ins) <= xaBeA64VArrEbits(nth(1, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON shift operand at #", alStr(idx)), errs)
		}
	case alSym("v-dup-elt"):
		if (alTruthy(xaBeA64ChkVArrP(op, nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(3, ins))) &&
			alTruthy(xaBeA64ChkVLaneP(xaBeA64VArrEbits(nth(1, ins)), nth(4, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON dup-element operand at #", alStr(idx)), errs)
		}
	case alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkReg31P(nth(2, ins))) &&
			alTruthy(xaBeA64ChkVLaneP(
				func() any {
					__xar_case_k_2 := op
					switch __xar_case_k_2 {
					case alSym("v-umov-b"), alSym("v-smov-b"):
						return 8
					case alSym("v-umov-h"), alSym("v-smov-h"):
						return 16
					case alSym("v-dup-s"), alSym("v-umov-s"), alSym("v-smov-s"):
						return 32
					default:
						return 64
					}
				}(),
				nth(3, ins),
			))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON lane-move operand at #", alStr(idx)), errs)
		}
	case alSym("v-movi0"):
		if alTruthy(xaBeA64ChkReg31P(nth(1, ins))) {
			return errs
		} else {
			return alCons(alCat("invalid NEON movi operand at #", alStr(idx)), errs)
		}
	case alSym("fmov-di"):
		if (alTruthy(xaBeA64ChkReg31P(nth(1, ins))) &&
			alTruthy(xaBeA64ChkFxP(nth(2, ins))) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 255)) {
			return errs
		} else {
			return alCons(alCat("invalid fmov immediate operand at #", alStr(idx)), errs)
		}
	default:
		return alCons(alCat("unknown A64 mnemonic at #", alStr(idx), ": ", alStr(op)), errs)
	}
}

// Whether `arr` is a NEON arrangement symbol the vector mnemonic `op` accepts (the encodable forms of
// xa-be-a64-inst-word: FP ops s2/s4/d2, MUL/MLA no d2, across-lanes no s2/d2, ORR b8/b16).
func xaBeA64ChkVArrP(op any, arr any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("v-fmls"):
		return (alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fcmeq"), alSym("v-fcmgt"):
		return (alEq(arr, alSym("s2")) || alEq(arr, alSym("s4")) || alEq(arr, alSym("d2")))
	case alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"):
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s4")))
	case alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"):
		return (alEq(arr, alSym("b8")) || alEq(arr, alSym("b16")))
	default:
		return (alEq(arr, alSym("b8")) ||
			alEq(arr, alSym("b16")) ||
			alEq(arr, alSym("h4")) ||
			alEq(arr, alSym("h8")) ||
			alEq(arr, alSym("s2")) ||
			alEq(arr, alSym("s4")) ||
			alEq(arr, alSym("d2")))
	}
}

// Whether `idx` is a valid lane index of a 128-bit register for `ebits`-wide elements (compared directly against
// the last lane, so no product can wrap).
func xaBeA64ChkVLaneP(ebits any, idx any) any {
	return alAnd(
		xaBeA64ChkFxP(idx),
		func() any {
			return ((idx >= 0) &&
				(idx <= func() any {
					__xar_case_k := ebits
					switch __xar_case_k {
					case 8:
						return 15
					case 16:
						return 7
					case 32:
						return 3
					case 64:
						return 1
					default:
						return -1
					}
				}()))
		},
	)
}

// Detect negative `[x29 - k]` frame accesses or `sub x29` instructions (illegal in frameless leaves).
func xaBeA64ChkNegFpP(ins any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		op := alHead(ins)
		return alOr(
			alAnd(
				(alEq(op, alSym("ldur-x")) ||
					alEq(op, alSym("stur-x")) ||
					alEq(op, alSym("ldur-w")) ||
					alEq(op, alSym("stur-w")) ||
					alEq(op, alSym("ldursw-x")) ||
					alEq(op, alSym("ldur-h")) ||
					alEq(op, alSym("stur-h")) ||
					alEq(op, alSym("ldursh-x")) ||
					alEq(op, alSym("ldur-b")) ||
					alEq(op, alSym("stur-b")) ||
					alEq(op, alSym("ldursb-x")) ||
					alEq(op, alSym("ldur-d")) ||
					alEq(op, alSym("stur-d")) ||
					alEq(op, alSym("ldur-s")) ||
					alEq(op, alSym("stur-s")) ||
					alEq(op, alSym("ldur-q")) ||
					alEq(op, alSym("stur-q"))),
				func() any {
					return alAnd(
						alEqual(nth(2, ins), 29),
						func() any {
							return alAnd(xaBeA64ChkFxP(nth(3, ins)), func() any { return (nth(3, ins) < 0) })
						},
					)
				},
			),
			func() any {
				return alOr(
					alAnd(
						(alEq(op, alSym("stp-off")) ||
							alEq(op, alSym("ldp-off")) ||
							alEq(op, alSym("stp-d-off")) ||
							alEq(op, alSym("ldp-d-off")) ||
							alEq(op, alSym("stp-q-off")) ||
							alEq(op, alSym("ldp-q-off"))),
						func() any {
							return alAnd(
								alEqual(nth(3, ins), 29),
								func() any {
									return alAnd(xaBeA64ChkFxP(nth(4, ins)), func() any { return (nth(4, ins) < 0) })
								},
							)
						},
					),
					func() any {
						return ((alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) && alEqual(nth(2, ins), 29))
					},
				)
			},
		)
	}
}

// Scan an emitted AArch64 IR list for negative `x29` frame accesses to trigger 2-pass frameless retry.
func xaBeA64IrUsesNegFpP(ir any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeA64ChkNegFpP(alHead(ir))) {
		return true
	} else {
		return xaBeA64IrUsesNegFpP(alTail(ir))
	}
}

// Track constant `movz`/`movk` values loaded into `x16` so the checker can verify the `[x29 - 8]` GC slot count.
func xaBeA64ChkUpdateX16(ins any, curX16 any) any {
	op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
	if (alEq(op, alSym("movz")) &&
		alEqual(nth(1, ins), 16) &&
		numberp(nth(2, ins)) &&
		(!(f64p(nth(2, ins)))) &&
		numberp(nth(3, ins)) &&
		(!(f64p(nth(3, ins))))) {
		return (nth(2, ins) * func() any {
			__xar_case_k := nth(3, ins)
			switch __xar_case_k {
			case 0:
				return 1
			case 1:
				return 65536
			case 2:
				return 4294967296
			default:
				return 281474976710656
			}
		}())
	} else if (alEq(op, alSym("movk")) &&
		alEqual(nth(1, ins), 16) &&
		numberp(curX16) &&
		(!f64p(curX16)) &&
		numberp(nth(2, ins)) &&
		(!(f64p(nth(2, ins)))) &&
		numberp(nth(3, ins)) &&
		(!(f64p(nth(3, ins))))) {
		return (curX16 + (nth(2, ins) * func() any {
			__xar_case_k := nth(3, ins)
			switch __xar_case_k {
			case 0:
				return 1
			case 1:
				return 65536
			case 2:
				return 4294967296
			default:
				return 281474976710656
			}
		}()))
	} else if (alEq(op, alSym("movn")) && alEqual(nth(1, ins), 16)) {
		return -1
	} else if ((alEq(op, alSym("mov-rr")) ||
			alEq(op, alSym("ldr-x")) ||
			alEq(op, alSym("ldur-x")) ||
			alEq(op, alSym("add-i")) ||
			alEq(op, alSym("sub-i")) ||
			alEq(op, alSym("add-r")) ||
			alEq(op, alSym("sub-r")) ||
			alEq(op, alSym("adr-lbl")) ||
			alEq(op, alSym("adr-lbl-add")) ||
			alEq(op, alSym("adr-ldr-x"))) &&
		alEqual(nth(1, ins), 16)) {
		return nil
	} else if (alEq(op, alSym("adr-str-x")) && alEqual(nth(2, ins), 16)) {
		return nil
	} else {
		return curX16
	}
}

// Compute `acc * 2^k` tail-recursively using exact integer arithmetic for AArch64 immediate decoding.
func xaBeA64ChkPow2(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeA64ChkPow2(alWrap((k - 1)), (acc * 2))
	}
}

// Replicate an `esize`-bit bitmask pattern across a 64-bit unsigned integer starting at bit offset `shift`.
func xaBeA64ChkRepBm(pat any, esize any, shift any, acc any) any {
	if (shift >= 64) {
		return acc
	} else {
		return xaBeA64ChkRepBm(pat, esize, alWrap((shift + esize)), (acc + (pat * xaBeA64ChkPow2(shift, 1))))
	}
}

// Decode an AArch64 logical bitmask immediate `(n-bit immr imms)` into its exact unsigned 64-bit value, or nil if invalid.
func xaBeA64ChkDecodeBm(nBit any, immr any, imms any) any {
	if (!(numberp(immr) &&
		(!f64p(immr)) &&
		(immr >= 0) &&
		(immr <= 63) &&
		numberp(imms) &&
		(!f64p(imms)) &&
		(imms >= 0) &&
		(imms <= 63))) {
		return nil
	} else {
		esize := func() any {
			if (nBit == 1) {
				return 64
			} else if (imms < 32) {
				return 32
			} else if (imms < 48) {
				return 16
			} else if (imms < 56) {
				return 8
			} else if (imms < 60) {
				return 4
			} else if (imms < 62) {
				return 2
			} else {
				return 0
			}
		}()
		mask := alWrap((esize - 1))
		s := (imms & mask)
		r := (immr & mask)
		if ((esize == 0) || (s >= mask)) {
			return nil
		} else {
			ones := (xaBeA64ChkPow2(alWrap((s + 1)), 1) - 1)
			elem := func() any {
				if (r == 0) {
					return ones
				} else {
					pr := xaBeA64ChkPow2(r, 1)
					lo := alMod(ones, pr)
					hi := alDiv((ones - lo), pr)
					return ((lo * xaBeA64ChkPow2(alWrap((esize - r)), 1)) + hi)
				}
			}()
			if (esize == 64) {
				return elem
			} else {
				return xaBeA64ChkRepBm(elem, esize, 0, 0)
			}
		}
	}
}

// Track a constant materialized into `x17` by `movz`/`movk`/`movn`/`orr-bm`/`orr-bm0`, returning the updated unsigned value or nil.
func xaBeA64ChkUpdateX17(ins any, cur any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		op := alHead(ins)
		if (alEq(op, alSym("movz")) &&
			alEqual(nth(1, ins), 17) &&
			numberp(nth(2, ins)) &&
			(!(f64p(nth(2, ins)))) &&
			numberp(nth(3, ins)) &&
			(!(f64p(nth(3, ins))))) {
			return (nth(2, ins) * func() any {
				__xar_case_k := nth(3, ins)
				switch __xar_case_k {
				case 0:
					return 1
				case 1:
					return 65536
				case 2:
					return 4294967296
				default:
					return 281474976710656
				}
			}())
		} else if (alEq(op, alSym("movn")) &&
			alEqual(nth(1, ins), 17) &&
			numberp(nth(2, ins)) &&
			(!(f64p(nth(2, ins)))) &&
			numberp(nth(3, ins)) &&
			(!(f64p(nth(3, ins))))) {
			return (alBigInt("18446744073709551615") - (nth(2, ins) * func() any {
				__xar_case_k := nth(3, ins)
				switch __xar_case_k {
				case 0:
					return 1
				case 1:
					return 65536
				case 2:
					return 4294967296
				default:
					return 281474976710656
				}
			}()))
		} else if (alEq(op, alSym("movk")) &&
			alEqual(nth(1, ins), 17) &&
			(!(cur == nil)) &&
			numberp(nth(2, ins)) &&
			(!(f64p(nth(2, ins)))) &&
			numberp(nth(3, ins)) &&
			(!(f64p(nth(3, ins))))) {
			s := func() any {
				__xar_case_k := nth(3, ins)
				switch __xar_case_k {
				case 0:
					return 1
				case 1:
					return 65536
				case 2:
					return 4294967296
				default:
					return 281474976710656
				}
			}()
			oldLane := alMod(alDiv((cur - alMod(cur, s)), s), 65536)
			return ((cur - (oldLane * s)) + (nth(2, ins) * s))
		} else if (alEq(op, alSym("orr-bm")) && alEqual(nth(1, ins), 17) && alEqual(nth(2, ins), 31)) {
			return xaBeA64ChkDecodeBm(1, nth(3, ins), nth(4, ins))
		} else if (alEq(op, alSym("orr-bm0")) && alEqual(nth(1, ins), 17) && alEqual(nth(2, ins), 31)) {
			return xaBeA64ChkDecodeBm(0, nth(3, ins), nth(4, ins))
		} else {
			return nil
		}
	}
}

// Match the tail of a frame-sized AArch64 entry stack guard (`adds-r 16 16 17; bcond "cs" "rt_sb_stack_err";
// cmp-sp 31 16; bcond "ls" "rt_sb_stack_err"; (lbl lok)`) with `x17 >= max(4097, min-frame)`.
func xaBeA64ChkGuardTailP(xs any, fuel any, lok any, minFrame any, curX17 any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else if (pairp(alTail(xs)) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alTail(alTail(alTail(xs)))) &&
		pairp(alTail(alTail(alTail(alTail(xs))))) &&
		alEqual(alHead(xs), []any{alSym("adds-r"), 16, 16, 17}) &&
		alEqual(nth(1, xs), []any{alSym("bcond"), "cs", "rt_sb_stack_err"}) &&
		alEqual(nth(2, xs), []any{alSym("cmp-sp"), 31, 16}) &&
		alEqual(nth(3, xs), []any{alSym("bcond"), "ls", "rt_sb_stack_err"}) &&
		alEqual(nth(4, xs), []any{alSym("lbl"), lok}) &&
		(!(curX17 == nil)) &&
		(curX17 > 4096) &&
		(curX17 >= minFrame)) {
		return true
	} else {
		nx17 := xaBeA64ChkUpdateX17(alHead(xs), curX17)
		if (nx17 == nil) {
			return nil
		} else {
			return xaBeA64ChkGuardTailP(alTail(xs), alWrap((fuel - 1)), lok, minFrame, nx17)
		}
	}
}

// Check whether `xs` begins with a valid `[x28 + 504]` stack guard covering `min-frame` bytes (fast 3-inst guard
// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
func xaBeA64ChkGuardAtP(xs any, minFrame any) any {
	return alAnd(
		pairp(xs),
		func() any {
			return alAnd(
				pairp(alTail(xs)),
				func() any {
					return alAnd(
						pairp(alTail(alTail(xs))),
						func() any {
							return alAnd(
								alEqual(alHead(xs), []any{alSym("ldr-x"), 16, 28, 504}),
								func() any {
									return alOr(
										((minFrame <= 4096) &&
											alEqual(nth(1, xs), []any{alSym("cmp-sp"), 31, 16}) &&
											alEqual(nth(2, xs), []any{alSym("bcond"), "ls", "rt_sb_stack_err"})),
										func() any {
											return alAnd(
												pairp(nth(1, xs)),
												func() any {
													return alAnd(
														alEq(alHead(nth(1, xs)), alSym("cbz")),
														func() any {
															return alAnd(
																alEqual(nth(1, nth(1, xs)), 16),
																func() any {
																	return xaBeA64ChkGuardTailP(alTail(alTail(xs)), 5, nth(2, nth(1, xs)), minFrame, nil)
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

// Single-pass IR scanner verifying instruction legality, `[x28+504]` stack guard, `stp`/`mov x29, sp` order,
// counted `[x29-8]` header value, negative-fp accesses, and local label definitions/references.
func xaBeA64ChkScanLoop(xs any, idx any, hasGuard any, hasStp any, hasMovfp any, x16Val any, nHdr any, usesNegFp any, definedLbls any, refLbls any, errs any, minFrame any) any {
	if (xs == nil) {
		return []any{hasGuard, hasStp, hasMovfp, nHdr, definedLbls, refLbls, errs, usesNegFp}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return nil }()
		e1 := xaBeA64ChkOneInst(ins, idx, errs)
		hg1 := alOr(hasGuard, func() any { return xaBeA64ChkGuardAtP(xs, minFrame) })
		hstp := alOr(hasStp, func() any { return alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) })
		hmfp := alOr(
			hasMovfp,
			func() any {
				return alAnd(hasStp, func() any { return alEqual(ins, []any{alSym("mov-rr"), 29, 31}) })
			},
		)
		unfp := alOr(usesNegFp, func() any { return xaBeA64ChkNegFpP(ins) })
		nx16 := xaBeA64ChkUpdateX16(ins, x16Val)
		n1 := func() any {
			if (!(nHdr == nil)) {
				return nHdr
			} else if alEqual(ins, []any{alSym("stur-x"), 31, 29, -8}) {
				return 0
			} else if (alEqual(ins, []any{alSym("stur-x"), 16, 29, -8}) && numberp(x16Val)) {
				return x16Val
			} else if (alEq(op, alSym("stp-off")) &&
				alEqual(nth(3, ins), 29) &&
				alEqual(nth(4, ins), -2) &&
				alEqual(nth(2, ins), 31)) {
				return 0
			} else if (alEq(op, alSym("stp-off")) &&
				alEqual(nth(3, ins), 29) &&
				alEqual(nth(4, ins), -2) &&
				alEqual(nth(2, ins), 16) &&
				numberp(x16Val)) {
				return x16Val
			} else {
				return nil
			}
		}()
		dl1 := func() any { if alEq(op, alSym("lbl")) { return alPut(definedLbls, nth(1, ins), true) }; return definedLbls }()
		rl1 := func() any {
			if (alEq(op, alSym("b")) || alEq(op, alSym("bl"))) {
				return alCons(nth(1, ins), refLbls)
			} else if (alEq(op, alSym("bcond")) || alEq(op, alSym("cbz")) || alEq(op, alSym("cbnz"))) {
				return alCons(nth(2, ins), refLbls)
			} else if (alEq(op, alSym("tbz")) || alEq(op, alSym("tbnz"))) {
				return alCons(nth(3, ins), refLbls)
			} else {
				return refLbls
			}
		}()
		return xaBeA64ChkScanLoop(
			alTail(xs),
			alWrap((idx + 1)),
			hg1,
			hstp,
			hmfp,
			nx16,
			n1,
			unfp,
			dl1,
			rl1,
			e1,
			minFrame,
		)
	}
}

// Verify that every numeric or `.La_*` local branch target referenced in the IR is defined.
func xaBeA64ChkLocalRefs(refs any, definedLbls any, errs any) any {
	if (refs == nil) {
		return errs
	} else {
		lbl := alHead(refs)
		if ((numberp(lbl) || (stringp(lbl) && (alLen(lbl) >= 4) && alEqual(alSub(lbl, 0, 4), ".La_"))) &&
			(!(alHas(definedLbls, lbl)))) {
			return xaBeA64ChkLocalRefs(
				alTail(refs),
				definedLbls,
				alCons(alCat("undefined local A64 label: ", alStr(lbl)), errs),
			)
		} else {
			return xaBeA64ChkLocalRefs(alTail(refs), definedLbls, errs)
		}
	}
}

// Run post-emission structural verification on a compiled AArch64 IR function with an explicit minimum guard size.
func xaBeA64CheckIrFull(a64IrList any, countedP any, nGcSlots any, noguardP any, minFrame any) any {
	if ((a64IrList == nil) ||
		(!pairp(alHead(a64IrList))) ||
		(!(alEq(alHead(alHead(a64IrList)), alSym("lbl"))))) {
		return alCons(nil, []any{"a64-ir-list must start with (lbl fn-lbl)"})
	} else {
		sr := xaBeA64ChkScanLoop(
			a64IrList,
			0,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
			map[any]any{},
			nil,
			nil,
			minFrame,
		)
		hasGuard := nth(0, sr)
		hasStp := nth(1, sr)
		hasMovfp := nth(2, sr)
		nHdr := nth(3, sr)
		defLbls := nth(4, sr)
		refLbls := nth(5, sr)
		e0 := nth(6, sr)
		usesNegFp := nth(7, sr)
		e1 := func() any { if (alTruthy(noguardP) || alTruthy(hasGuard)) { return e0 }; return alCons("missing entry stack guard ([x28 + 504])", e0) }()
		e1b := func() any { if (alTruthy(usesNegFp) && (!(alTruthy(hasStp) && alTruthy(hasMovfp)))) { return alCons("frameless function accesses negative [x29 - k] frame offset", e1) }; return e1 }()
		e2 := func() any {
			if alTruthy(countedP) {
				if (!(alTruthy(hasStp) && alTruthy(hasMovfp))) {
					return alCons("counted frame missing stp x29,x30,[sp,#-16]!; mov x29,sp", e1b)
				} else if ((nHdr == nil) || (nHdr < nGcSlots)) {
					return alCons("counted frame [x29-8] header missing or smaller than n-gc-slots", e1b)
				} else {
					return e1b
				}
			} else {
				return e1b
			}
		}()
		e3 := xaBeA64ChkLocalRefs(refLbls, defLbls, e2)
		finalErrs := reverse(e3)
		return alCons((finalErrs == nil), finalErrs)
	}
}

// Run post-emission structural verification on a compiled AArch64 IR function.
func xaBeA64CheckIrOpts(a64IrList any, countedP any, nGcSlots any, noguardP any) any {
	return xaBeA64CheckIrFull(a64IrList, countedP, nGcSlots, noguardP, 0)
}

// Run post-emission AArch64 IR verification with stack-guard checking enabled.
func xaBeA64CheckIr(a64IrList any, countedP any, nGcSlots any) any {
	return xaBeA64CheckIrOpts(a64IrList, countedP, nGcSlots, nil)
}

