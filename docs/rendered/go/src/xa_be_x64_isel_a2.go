// [Alien pure view (go) | 76 fns, 0 structs | 0 effectful]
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

// Lower indexed `l.loadx` without forced zero-extension via `xa-be-x64-emit-loadx-ex`.
func xaBeX64EmitLoadx(dstXloc any, args any, dty any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeX64EmitLoadxEx(dstXloc, args, dty, nil, locMap, vmap, fr, dataMap, st)
}

// Lower indexed l.storex using direct x86-64 SIB stores (scales 1/4/8) when legal, else clean address calc.
func xaBeX64EmitStorex(args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opIdx := nth(1, rem)
	nrem := xaListLen(rem)
	opVal := alHead(reverse(rem))
	vty := xaAirVOpType(opVal, valtbl)
	mty := alStr(func() any {
		if alTruthy(hasTy) {
			return xaAirVOpArg1(alHead(args))
		} else if (!(vty == nil)) {
			return vty
		} else {
			return "i64"
		}
	}())
	opSc := func() any { if (nrem >= 4) { return nth(2, rem) }; return nil }()
	opDisp := func() any { if (nrem >= 5) { return nth(3, rem) }; return nil }()
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vXloc := func() any { if alTruthy(vVarP) { return xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr) }; return nil }()
	vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(vXloc) }; return -1 }()
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	ig := func() any { if alEq(xaAirVOpTag(opIdx), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opIdx), locMap, vmap, fr)) }; return -1 }()
	scVal := xaBeX64ImmScale(opSc)
	dispVal := xaBeX64SibDispVal(opDisp)
	sibBoth := xaBeX64SibRegsOkP(bg, ig)
	sibLoadIdx := ((!alTruthy(sibBoth)) && (bg >= 0) && (!(bg == 11)) && (ig < 0) && (vg >= 0) && (!(vg == 11)))
	sibLoadBase := ((!alTruthy(sibBoth)) &&
		(bg < 0) &&
		(ig >= 0) &&
		(!(ig == 11)) &&
		(!((ig & 7) == 4)) &&
		(vg >= 0) &&
		(!(vg == 11)))
	sibOk := alAnd(
		(!(dispVal == nil)),
		func() any {
			return alOr(sibBoth, func() any { return alOr(sibLoadIdx, func() any { return sibLoadBase }) })
		},
	)
	sibOp := func() any {
		if (alTruthy(sibOk) &&
			(scVal == 8) &&
			(alEqual(mty, "i64") || alEqual(mty, "val") || alEqual(mty, "ptr"))) {
			return 45
		} else if (alTruthy(sibOk) && (scVal == 1) && alTruthy(xaBeX64W64P(mty))) {
			return 188
		} else if (alTruthy(sibOk) && (scVal == 4) && alEqual(mty, "i32")) {
			return 43
		} else if (alTruthy(sibOk) && (scVal == 1) && alEqual(mty, "i32")) {
			return 248
		} else if (alTruthy(sibOk) && (scVal == 1) && alEqual(mty, "i8")) {
			return 41
		} else {
			return 0
		}
	}()
	if (sibOp > 0) {
		if alTruthy(sibLoadIdx) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opIdx, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{sibOp, bg, 11, vg} }; return []any{sibOp, bg, 11, vg, dispVal} }(),
				__th_2,
			)
		} else if alTruthy(sibLoadBase) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opBase, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{sibOp, 11, ig, vg} }; return []any{sibOp, 11, ig, vg, dispVal} }(),
				__th_2,
			)
		} else if (vg >= 0) {
			return xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{sibOp, bg, ig, vg} }; return []any{sibOp, bg, ig, vg, dispVal} }(),
				st,
			)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit(
				func() any { if (dispVal == 0) { return []any{sibOp, bg, ig, 11} }; return []any{sibOp, bg, ig, 11, dispVal} }(),
				__th_2,
			)
		}
	} else if ((alEqual(mty, "f64") || alEqual(mty, "f32")) &&
		alTruthy(vVarP) &&
		(vg < 0) &&
		alTruthy(sibBoth) &&
		(!(dispVal == nil)) &&
		alTruthy(xaBeX64LeaScaleP(scVal))) {
		return xaBeX64StoreToMem(
			mty,
			11,
			dispVal,
			opVal,
			nil,
			locMap,
			vmap,
			fr,
			dataMap,
			xaBeX64EmitLeaScaled(bg, ig, scVal, st),
		)
	} else if ((alEqual(mty, "f64") || alEqual(mty, "f32")) && alTruthy(vVarP) && (vg < 0)) {
		__th_1 := st
		__th_2 := xaBeX64EmitIdxAddrClean(11, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_1)
		return xaBeX64StoreToMem(mty, 11, 0, opVal, nil, locMap, vmap, fr, dataMap, __th_2)
	} else if ((vg >= 0) &&
		(!(vg == 11)) &&
		alTruthy(sibBoth) &&
		(!(dispVal == nil)) &&
		alTruthy(xaBeX64LeaScaleP(scVal)) &&
		(alEqual(mty, "i64") ||
			alEqual(mty, "val") ||
			alEqual(mty, "ptr") ||
			alEqual(mty, "i32") ||
			alEqual(mty, "i16"))) {
		return xaBeX64StoreToMem(
			mty,
			11,
			dispVal,
			opVal,
			nil,
			locMap,
			vmap,
			fr,
			dataMap,
			xaBeX64EmitLeaScaled(bg, ig, scVal, st),
		)
	} else {
		areg := xaBeX64PickGprTemp(func() any { if (vg >= 0) { return []any{vg} }; return nil }())
		tmp0 := xaBeX64FrTmp0(fr)
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, areg}, __th_1)
		__th_3 := xaBeX64EmitIdxAddrClean(areg, opBase, opIdx, opSc, opDisp, locMap, vmap, fr, dataMap, __th_2)
		__th_4 := xaBeX64StoreToMem(mty, areg, 0, opVal, nil, locMap, vmap, fr, dataMap, __th_3)
		return xaBeX64Emit([]any{2, areg, 5, tmp0}, __th_4)
	}
}

// Lower l.store.wb: store the value, fast-skip fixnums/nil and nursery-only writes with no
// active arena, and call rt_rem_slot only for old-gen or arena-active heap pointer writes.
func xaBeX64EmitStoreWb(args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opBase := nth(0, rem)
	opOff := nth(1, rem)
	opVal := nth(2, rem)
	vVarP := alEq(xaAirVOpTag(opVal), alSym("var"))
	vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) }; return -1 }()
	tmp0 := xaBeX64FrTmp0(fr)
	lskipR := xaBeX64NewLbl(".Lwbs_", st)
	lskip := alHead(lskipR)
	lcallR := xaBeX64NewLbl(".Lwbc_", alTail(lskipR))
	lcall := alHead(lcallR)
	st0 := alTail(lcallR)
	st1 := func() any {
		if (vg == 7) {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{3, 5, tmp0, 7}, __th_1)
			__th_3 := xaBeX64EmitAddrAdd(7, opBase, opOff, locMap, vmap, fr, dataMap, __th_2)
			return xaBeX64Emit([]any{2, 6, 5, tmp0}, __th_3)
		} else {
			__th_1 := st0
			__th_2 := xaBeX64EmitAddrAdd(7, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64LoadOpGpr(opVal, 6, locMap, vmap, fr, nil, dataMap, __th_2)
		}
	}()
	__th_1 := st1
	__th_2 := xaBeX64Emit([]any{3, 7, 0, 6}, __th_1)
	__th_3 := xaBeX64Emit([]any{1, 0, 6}, __th_2)
	__th_4 := xaBeX64Emit([]any{31, 0, 7}, __th_3)
	__th_5 := xaBeX64Emit([]any{5, "e", lskip}, __th_4)
	__th_6 := xaBeX64Emit([]any{10, 0, 7}, __th_5)
	__th_7 := xaBeX64Emit([]any{5, "e", lskip}, __th_6)
	__th_8 := xaBeX64Emit([]any{70, 10, 16}, __th_7)
	__th_9 := xaBeX64Emit([]any{1, 11, 7}, __th_8)
	__th_10 := xaBeX64Emit([]any{24, 11, 10}, __th_9)
	__th_11 := xaBeX64Emit([]any{70, 10, 32}, __th_10)
	__th_12 := xaBeX64Emit([]any{22, 11, 10}, __th_11)
	__th_13 := xaBeX64Emit([]any{5, "ae", lcall}, __th_12)
	__th_14 := xaBeX64Emit([]any{70, 10, 65496}, __th_13)
	__th_15 := xaBeX64Emit([]any{28, 10, 10}, __th_14)
	__th_16 := xaBeX64Emit([]any{5, "ne", lcall}, __th_15)
	__th_17 := xaBeX64Emit([]any{0, lskip}, __th_16)
	__th_18 := xaBeX64EmitCold([]any{0, lcall}, __th_17)
	__th_19 := xaBeX64EmitCold([]any{9, "rt_rem_slot"}, __th_18)
	return xaBeX64EmitCold([]any{7, lskip}, __th_19)
}

// Indexes the RA cold-safepoint save plan by linear instruction position.
func xaBeX64SavePlanMap(plan any, m any) any {
	if (plan == nil) {
		return m
	} else {
		return xaBeX64SavePlanMap(alTail(plan), alPut(m, alHead(alHead(plan)), alTail(alHead(plan))))
	}
}

// Save pairs `((reg save-loc rk) ...)` the RA planned for the cold safepoint at linear position `ipos`, or nil.
func xaBeX64CspSaves(ctx any, ipos any) any {
	if (alLen(ctx) > 11) {
		return alGet(alAt(ctx, 11), ipos)
	} else {
		return nil
	}
}

// Highest raw save slot index in the pairs of one save-plan position, at least `mx`.
func xaBeX64PairsMaxRaw(pairs any, mx any) any {
	if (pairs == nil) {
		return mx
	} else if alTruthy(xaAirRaRawSlotP(nth(1, alHead(pairs)))) {
		return xaBeX64PairsMaxRaw(alTail(pairs), xaBeX64Max2(mx, nth(1, nth(1, alHead(pairs)))))
	} else {
		return xaBeX64PairsMaxRaw(alTail(pairs), mx)
	}
}

// Highest raw save slot index of a cold-safepoint save plan, at least `mx` (the frame must lay those slots out).
func xaBeX64PlanMaxRaw(plan any, mx any) any {
	if (plan == nil) {
		return mx
	} else {
		return xaBeX64PlanMaxRaw(alTail(plan), xaBeX64PairsMaxRaw(alTail(alHead(plan)), mx))
	}
}

// Emit, on the cold path before the slow call's argument setup, the stores of every register a cold safepoint must
// preserve into its save slot (GPRs by mov, FP values by movsd).
func xaBeX64EmitCspSavesCold(saves any, fr any, st any) any {
	return xaBeX64EmitCspSavesIn(true, saves, fr, st)
}

// Emit, on the cold path right after the slow call, the reloads of the saved registers; each GC save slot is then
// reset to nil so no stale root outlives the call.
func xaBeX64EmitCspRestoresCold(saves any, fr any, st any) any {
	return xaBeX64EmitCspRestoresIn(true, saves, fr, st)
}

// Emit `ins` onto the out-of-line cold stream when `cold-p`, else inline.
func xaBeX64EmitIn(coldP any, ins any, st any) any {
	if alTruthy(coldP) {
		return xaBeX64EmitCold(ins, st)
	} else {
		return xaBeX64Emit(ins, st)
	}
}

// Emit the save-slot stores of a cold safepoint's live caller-saved registers (GPRs by mov, FP values by movsd), on
// the cold stream when `cold-p` (an `l.alloc` slow path) or inline (a call that is itself in a cold block).
func xaBeX64EmitCspSavesIn(coldP any, saves any, fr any, st any) any {
	if (saves == nil) {
		return st
	} else {
		sv := alHead(saves)
		rx := xaBeX64ResolveLoc(nth(0, sv), fr)
		sx := xaBeX64ResolveLoc(nth(1, sv), fr)
		return xaBeX64EmitCspSavesIn(
			coldP,
			alTail(saves),
			fr,
			xaBeX64EmitIn(
				coldP,
				func() any { if alEq(alHead(rx), alSym("xmm")) { return []any{96, 5, alTail(sx), alTail(rx)} }; return []any{3, 5, alTail(sx), alTail(rx)} }(),
				st,
			),
		)
	}
}

// Emit the reloads of a cold safepoint's saved registers after its call, resetting each GC save slot to nil so no
// stale root outlives the call; cold stream or inline as in `xa-be-x64-emit-csp-saves-in`.
func xaBeX64EmitCspRestoresIn(coldP any, saves any, fr any, st any) any {
	if (saves == nil) {
		return st
	} else {
		sv := alHead(saves)
		rx := xaBeX64ResolveLoc(nth(0, sv), fr)
		sx := xaBeX64ResolveLoc(nth(1, sv), fr)
		st1 := xaBeX64EmitIn(
			coldP,
			func() any { if alEq(alHead(rx), alSym("xmm")) { return []any{95, alTail(rx), 5, alTail(sx)} }; return []any{2, alTail(rx), 5, alTail(sx)} }(),
			st,
		)
		return xaBeX64EmitCspRestoresIn(
			coldP,
			alTail(saves),
			fr,
			func() any { if alTruthy(xaAirRaGcSlotP(nth(1, sv))) { return xaBeX64EmitIn(coldP, []any{142, 5, alTail(sx), 7}, st1) }; return st1 }(),
		)
	}
}

// Lower a `c` op (`call*`). A call in a cold block is a cold safepoint: the caller-saved registers live across it
// (the RA save plan at `ipos`) are stored before its argument setup and reloaded after its results are received.
func xaBeX64LowerInstOpC(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any, c2 any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, hasD0 any, d0 any, d0Ty any, d0Xloc any) any {
	saves := xaBeX64CspSaves(ctx, ipos)
	st0 := xaBeX64EmitCspSavesIn(nil, saves, fr, st)
	return xaBeX64EmitCspRestoresIn(
		nil,
		saves,
		fr,
		func() any { if ((alEqual(opstr, "call") || alEqual(opstr, "call.u")) && (!(xaAirIntAbiAttr(ins) == nil))) { return xaBeX64LowerAbiCall(ins, ctx, st0, args, dsts, dataMap, locMap, vmap, fr, valtbl) }; return xaBeX64LowerCallOp(ins, ctx, st0, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl) }(),
	)
}

// True when `nm` is one of the x86-64 software vector-scratch helpers returning its caller-supplied frame pointer in rax.
// local
func xaBeX64FpxVecScratchRtP(nm any) any {
	return (alEqual(nm, "rt_fma_soft_v2f64") ||
		alEqual(nm, "rt_fma_soft_v4f32") ||
		alEqual(nm, "rt_f16_narrow_v") ||
		alEqual(nm, "rt_f16_widen_v"))
}

// Emit a direct vector load of width `tb <= 16` from `[r11 + 0]` into `d-xloc` (XMM reg or SIMD spill slot).
// local
func xaBeX64FpxEmitVloadR11(dXloc any, tb any, fr any, st any) any {
	dx := xaBeX64OpXmmId(dXloc)
	tx := func() any { if (dx >= 0) { return dx }; return xaBeX64PickXmmTemp(fr, nil) }()
	tmp0 := xaBeX64FrTmp0(fr)
	s0 := func() any { if (dx < 0) { return xaBeX64EmitXmmTmpSaveOp(fr, 98, tmp0, tx, st) }; return st }()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeX64Emit(
			func() any {
				if (tb <= 4) {
					return []any{114, tx, 11, 0}
				} else if (tb <= 8) {
					return []any{95, tx, 11, 0}
				} else {
					return []any{97, tx, 11, 0}
				}
			}(),
			__th_1,
		)
		return xaBeX64StoreXmm(dXloc, tx, fr, __th_2)
	}()
	if (dx < 0) {
		return xaBeX64EmitXmmTmpRestOp(fr, 97, tx, tmp0, s1)
	} else {
		return s1
	}
}

// Scan 1..3 consecutive `(v.store (imm-type sty) (var p-nm) (imm-i off) arg)` instructions starting at `k`,
// returning `(cons next-idx (reverse entries))` where each entry is `(list sty off arg)`, or nil.
// local
func xaBeX64FpxScanVstores(insts any, k any, n any, pNm any, effOff any, acc any) any {
	if ((k >= n) || (xaListLen(acc) >= 3)) {
		if pairp(acc) {
			return alCons(k, reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := xaAirVInstAt(insts, k)
		as := xaAirInstArgs(ins)
		if (alEqual(alStr(xaAirInstOp(ins)), "v.store") &&
			(xaListLen(as) == 4) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("imm-type")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), pNm) &&
			alEq(xaAirVOpTag(nth(2, as)), alSym("imm-i")) &&
			alTruthy(xaBeX64I32Fits(alWrap((effOff + xaAirVOpArg1(nth(2, as))))))) {
			return xaBeX64FpxScanVstores(
				insts,
				alWrap((k + 1)),
				n,
				pNm,
				effOff,
				alCons([]any{xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(2, as)), nth(3, as)}, acc),
			)
		} else if pairp(acc) {
			return alCons(k, reverse(acc))
		} else {
			return nil
		}
	}
}

// Emit direct `[rbp + eff-off + off]` vector stores for `entries` from `xa-be-x64-fpx-scan-vstores` without materializing `p`.
// local
func xaBeX64FpxEmitVstores(entries any, effOff any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (entries == nil) {
		return st
	} else {
		e := alHead(entries)
		tb := nth(3, xaBeX64VecInfo(nth(0, e)))
		disp := alWrap((effOff + nth(1, e)))
		arg := nth(2, e)
		sop := func() any {
			if (tb <= 4) {
				return 115
			} else if (tb <= 8) {
				return 96
			} else {
				return 98
			}
		}()
		sx := func() any { if alEq(xaAirVOpTag(arg), alSym("var")) { return xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVOpArg1(arg), locMap, vmap, fr)) }; return -1 }()
		st1 := func() any {
			if (sx >= 0) {
				return xaBeX64Emit([]any{sop, 5, disp, sx}, st)
			} else {
				tx := xaBeX64PickXmmTemp(fr, nil)
				tmp0 := xaBeX64FrTmp0(fr)
				__th_1 := st
				__th_2 := xaBeX64EmitXmmTmpSaveOp(fr, 98, tmp0, tx, __th_1)
				__th_3 := xaBeX64LoadOpXmm(arg, tx, locMap, vmap, fr, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{sop, 5, disp, tx}, __th_3)
				return xaBeX64EmitXmmTmpRestOp(fr, 97, tx, tmp0, __th_4)
			}
		}()
		return xaBeX64FpxEmitVstores(alTail(entries), effOff, locMap, vmap, fr, dataMap, st1)
	}
}

// Fuse the whole `xa-be-x64-fpx-scratch` sequence (`l.alloca -> 1..3 v.store -> l.ptr.to.i64 -> call.rt -> l.i64.to.ptr -> v.load`)
// directly against `[rbp + eff-off]` and scratch `r11`, so no frame-derived address is ever spilled under GPR pressure.
func xaBeX64TryFpxAllocaCall(insts any, i any, n any, bstart any, airFn any, ctx any, st any) any {
	if (alWrap((i + 5)) >= n) {
		return nil
	} else {
		fr := alAt(ctx, 4)
		uses := alAt(ctx, 8)
		ins0 := xaAirVInstAt(insts, i)
		d0 := xaAirInstDsts(ins0)
		pNm := func() any { if (pairp(d0) && (alTail(d0) == nil)) { return xaAirVDstName(alHead(d0)) }; return nil }()
		aoff := func() any { if (pNm == nil) { return nil }; return alGet(xaBeX64FrAllocaMap(fr), alStr(pNm)) }()
		effOff := func() any { if (aoff == nil) { return nil }; return (xaBeX64FrAllocaBase(fr) + aoff) }()
		if (!((!(effOff == nil)) && alTruthy(xaBeX64I32Fits(effOff)))) {
			return nil
		} else {
			vs := xaBeX64FpxScanVstores(insts, alWrap((i + 1)), n, pNm, effOff, nil)
			if ((vs == nil) ||
				(alWrap((alHead(vs) + 3)) >= n) ||
				(!(alEqual(xaBeX64UseCnt(uses, pNm), alWrap((1 + xaListLen(alTail(vs)))))))) {
				return nil
			} else {
				pi := alHead(vs)
				ci := alWrap((pi + 1))
				i2i := xaAirVInstAt(insts, pi)
				d1 := xaAirInstDsts(i2i)
				a1 := xaAirInstArgs(i2i)
				ic := xaAirVInstAt(insts, ci)
				ip := xaAirVInstAt(insts, alWrap((ci + 1)))
				il := xaAirVInstAt(insts, alWrap((ci + 2)))
				ac := xaAirInstArgs(ic)
				dc := xaAirInstDsts(ic)
				ap := xaAirInstArgs(ip)
				dp := xaAirInstDsts(ip)
				al := xaAirInstArgs(il)
				dl := xaAirInstDsts(il)
				rtName := func() any { if (alEqual(alStr(xaAirInstOp(ic)), "call.rt") && pairp(ac)) { return xaAirVCalleeName(ac) }; return nil }()
				cargs := func() any { if pairp(ac) { return alTail(ac) }; return nil }()
				if (!(alEqual(alStr(xaAirInstOp(i2i)), "l.ptr.to.i64") &&
					pairp(d1) &&
					(alTail(d1) == nil) &&
					pairp(a1) &&
					(alTail(a1) == nil) &&
					alEq(xaAirVOpTag(alHead(a1)), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(a1)), pNm) &&
					alEqual(xaBeX64UseCnt(uses, xaAirVDstName(alHead(d1))), 1) &&
					alTruthy(xaBeX64FpxVecScratchRtP(rtName)) &&
					pairp(cargs) &&
					(xaListLen(cargs) <= 2) &&
					alEq(xaAirVOpTag(alHead(cargs)), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(cargs)), xaAirVDstName(alHead(d1))) &&
					pairp(dc) &&
					(alTail(dc) == nil) &&
					alEqual(alStr(xaAirInstOp(ip)), "l.i64.to.ptr") &&
					pairp(dp) &&
					(alTail(dp) == nil) &&
					pairp(ap) &&
					(alTail(ap) == nil) &&
					alEq(xaAirVOpTag(alHead(ap)), alSym("var")) &&
					alEqual(xaAirVOpArg1(alHead(ap)), xaAirVDstName(alHead(dc))) &&
					alEqual(alStr(xaAirInstOp(il)), "v.load") &&
					pairp(dl) &&
					(alTail(dl) == nil) &&
					(xaListLen(al) == 3) &&
					alEq(xaAirVOpTag(nth(1, al)), alSym("var")) &&
					alEqual(xaAirVOpArg1(nth(1, al)), xaAirVDstName(alHead(dp))) &&
					alEq(xaAirVOpTag(nth(2, al)), alSym("imm-i")) &&
					alEqual(xaAirVOpArg1(nth(2, al)), 0) &&
					alEqual(xaBeX64UseCnt(uses, xaAirVDstName(alHead(dc))), 1) &&
					alEqual(xaBeX64UseCnt(uses, xaAirVDstName(alHead(dp))), 1))) {
					return nil
				} else {
					dlTy := xaAirVDstType(alHead(dl))
					tb := nth(3, xaBeX64VecInfo(dlTy))
					if (tb > 16) {
						return nil
					} else {
						dataMap := alAt(ctx, 1)
						locMap := alAt(ctx, 2)
						vmap := alAt(ctx, 3)
						ipos := alWrap((bstart + alWrap((2 * alWrap((ci + 1))))))
						saves := xaBeX64CspSaves(ctx, ipos)
						dlXloc := xaBeX64VregLoc(xaAirVDstName(alHead(dl)), locMap, vmap, fr)
						st1 := func() any {
							__th_1 := st
							__th_2 := xaBeX64FpxEmitVstores(alTail(vs), effOff, locMap, vmap, fr, dataMap, __th_1)
							return xaBeX64EmitCspSavesIn(nil, saves, fr, __th_2)
						}()
						st2 := func() any { if pairp(alTail(cargs)) { return xaBeX64LoadOpGpr(nth(1, cargs), 6, locMap, vmap, fr, nil, dataMap, st1) }; return st1 }()
						st3 := func() any {
							__th_1 := st2
							__th_2 := xaBeX64Emit([]any{14, 7, 5, effOff}, __th_1)
							__th_3 := xaBeX64Emit([]any{9, rtName}, __th_2)
							__th_4 := xaBeX64Emit([]any{1, 11, 0}, __th_3)
							__th_5 := xaBeX64EmitCspRestoresIn(nil, saves, fr, __th_4)
							return xaBeX64FpxEmitVloadR11(dlXloc, tb, fr, __th_5)
						}()
						return alCons(alWrap((alWrap((ci + 3)) - i)), st3)
					}
				}
			}
		}
	}
}

// Fuse `call.rt <vec-scratch> -> q; l.i64.to.ptr q -> qp; v.load vty qp 0 -> dst` so the returned frame buffer address
// stays in scratch `r11` across cold-safepoint restores instead of spilling a frame-derived address into a stack slot.
func xaBeX64TryFpxScratchCall(insts any, i any, n any, bstart any, airFn any, ctx any, st any) any {
	if (alWrap((i + 2)) >= n) {
		return nil
	} else {
		ins0 := xaAirVInstAt(insts, i)
		ins1 := xaAirVInstAt(insts, alWrap((i + 1)))
		ins2 := xaAirVInstAt(insts, alWrap((i + 2)))
		a0 := xaAirInstArgs(ins0)
		d0 := xaAirInstDsts(ins0)
		a1 := xaAirInstArgs(ins1)
		d1 := xaAirInstDsts(ins1)
		a2 := xaAirInstArgs(ins2)
		d2 := xaAirInstDsts(ins2)
		rtName := func() any { if pairp(a0) { return xaAirVCalleeName(a0) }; return nil }()
		if (!(alTruthy(xaBeX64FpxVecScratchRtP(rtName)) &&
			pairp(d0) &&
			(alTail(d0) == nil) &&
			alEqual(alStr(xaAirInstOp(ins1)), "l.i64.to.ptr") &&
			pairp(d1) &&
			(alTail(d1) == nil) &&
			pairp(a1) &&
			(alTail(a1) == nil) &&
			alEq(xaAirVOpTag(alHead(a1)), alSym("var")) &&
			alEqual(xaAirVOpArg1(alHead(a1)), xaAirVDstName(alHead(d0))) &&
			alEqual(alStr(xaAirInstOp(ins2)), "v.load") &&
			pairp(d2) &&
			(alTail(d2) == nil) &&
			(xaListLen(a2) == 3) &&
			alEq(xaAirVOpTag(nth(1, a2)), alSym("var")) &&
			alEqual(xaAirVOpArg1(nth(1, a2)), xaAirVDstName(alHead(d1))) &&
			alEq(xaAirVOpTag(nth(2, a2)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(2, a2)), 0) &&
			alEqual(xaBeX64UseCnt(alAt(ctx, 8), xaAirVDstName(alHead(d0))), 1) &&
			alEqual(xaBeX64UseCnt(alAt(ctx, 8), xaAirVDstName(alHead(d1))), 1))) {
			return nil
		} else {
			d2Ty := xaAirVDstType(alHead(d2))
			tb := nth(3, xaBeX64VecInfo(d2Ty))
			if (tb > 16) {
				return nil
			} else {
				dataMap := alAt(ctx, 1)
				locMap := alAt(ctx, 2)
				vmap := alAt(ctx, 3)
				fr := alAt(ctx, 4)
				valtbl := xaAirFnValtbl(airFn)
				ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
				saves := xaBeX64CspSaves(ctx, ipos)
				d2Xloc := xaBeX64VregLoc(xaAirVDstName(alHead(d2)), locMap, vmap, fr)
				st1 := func() any {
					__th_1 := st
					__th_2 := xaBeX64EmitCspSavesIn(nil, saves, fr, __th_1)
					__th_3 := xaBeX64EmitFixedArgsSetup(alTail(a0), nil, valtbl, locMap, vmap, fr, dataMap, __th_2)
					__th_4 := xaBeX64Emit([]any{9, rtName}, __th_3)
					__th_5 := xaBeX64Emit([]any{1, 11, 0}, __th_4)
					__th_6 := xaBeX64EmitCspRestoresIn(nil, saves, fr, __th_5)
					return xaBeX64FpxEmitVloadR11(d2Xloc, tb, fr, __th_6)
				}()
				return alCons(3, st1)
			}
		}
	}
}

// Store a newly allocated object's 64-bit header word at `[r-dst + 0]`, using an immediate store when it fits in i32.
func xaBeX64EmitAllocHdr(rDst any, hdr any, st any) any {
	if alTruthy(xaBeX64I32Fits(hdr)) {
		return xaBeX64Emit([]any{142, rDst, 0, hdr}, st)
	} else {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{4, 11, hdr}, __th_1)
		return xaBeX64Emit([]any{3, rDst, 0, 11}, __th_2)
	}
}

// Emit fast bump-pointer allocation (r12/r13) for constant 8B-aligned sizes, supporting
// batched nursery checks (alloc-batch-total / alloc-batch-member) and cold rt_alloc fallback.
func xaBeX64EmitAllocConstFast(dstXloc any, n any, ntot any, hdr any, batchMemberP any, saves any, fr any, st any) any {
	dg := xaBeX64OpGprId(dstXloc)
	rDst := func() any { if (dg >= 0) { return dg }; return 0 }()
	if alTruthy(batchMemberP) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{1, rDst, 12}, __th_1)
		__th_3 := xaBeX64Emit([]any{11, 12, n}, __th_2)
		__th_4 := xaBeX64EmitAllocHdr(rDst, hdr, __th_3)
		return xaBeX64StoreGpr(dstXloc, rDst, __th_4)
	} else {
		lslowR := xaBeX64NewLbl(".Lalslow_", st)
		lslow := alHead(lslowR)
		ldoneR := xaBeX64NewLbl(".Laldon_", alTail(lslowR))
		ldone := alHead(ldoneR)
		st0 := alTail(ldoneR)
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{14, 11, 12, ntot}, __th_1)
			__th_3 := xaBeX64Emit([]any{22, 11, 13}, __th_2)
			__th_4 := xaBeX64Emit([]any{5, "a", lslow}, __th_3)
			__th_5 := xaBeX64Emit([]any{1, rDst, 12}, __th_4)
			return xaBeX64Emit(
				func() any { if (ntot == n) { return []any{1, 12, 11} }; return []any{11, 12, n} }(),
				__th_5,
			)
		}()
		st2 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64EmitCold([]any{0, lslow}, __th_1)
			__th_3 := xaBeX64EmitCspSavesCold(saves, fr, __th_2)
			__th_4 := xaBeX64EmitCold([]any{4, 7, ntot}, __th_3)
			__th_5 := xaBeX64EmitCold([]any{9, "rt_alloc"}, __th_4)
			return xaBeX64EmitCspRestoresCold(saves, fr, __th_5)
		}()
		st3 := func() any { if (ntot > n) { return xaBeX64EmitCold([]any{14, 12, 0, n}, st2) }; return st2 }()
		st4 := func() any { if (rDst == 0) { return st3 }; return xaBeX64EmitCold([]any{1, rDst, 0}, st3) }()
		st5 := func() any {
			__th_1 := st4
			__th_2 := xaBeX64EmitCold([]any{7, ldone}, __th_1)
			__th_3 := xaBeX64Emit([]any{0, ldone}, __th_2)
			return xaBeX64EmitAllocHdr(rDst, hdr, __th_3)
		}()
		return xaBeX64StoreGpr(dstXloc, rDst, st5)
	}
}

// Lower l.alloc and l.alloc.fill: fast const bump path or dynamic size validation/alignment,
// cold rt_alloc slow path, fill loop, and conditional old-gen/arena write-barrier recording.
func xaBeX64EmitAlloc(dstXloc any, args any, attrs any, fillP any, valtbl any, locMap any, vmap any, fr any, dataMap any, saves any, st any) any {
	opSz := nth(0, args)
	opHdr := nth(1, args)
	szImmP := alAnd(
		alEq(xaAirVOpTag(opSz), alSym("imm-i")),
		func() any {
			return xaBeX64I32Fits(xaAirVOpArg1(opSz))
		},
	)
	immRawSz := func() any { if alTruthy(szImmP) { return xaAirVOpArg1(opSz) }; return 0 }()
	immOob := alAnd(szImmP, func() any { return ((immRawSz < 0) || (immRawSz > 536870912)) })
	immEffSz := func() any {
		if (alTruthy(szImmP) && (!alTruthy(immOob))) {
			a := xaBeX64AlignUp(immRawSz, 8)
			if (a < 8) {
				return 8
			} else {
				return a
			}
		} else {
			return 0
		}
	}()
	constFastP := alAnd(
		(!alTruthy(fillP)),
		func() any {
			return alAnd(
				szImmP,
				func() any {
					return ((!alTruthy(immOob)) &&
						(immRawSz > 0) &&
						(alMod(immRawSz, 8) == 0) &&
						alEq(xaAirVOpTag(opHdr), alSym("imm-i")))
				},
			)
		},
	)
	if alTruthy(constFastP) {
		batchMemberP := xaBeX64AttrFlagP(attrs, "alloc-batch-member")
		btH := xaAirVGetAttr(attrs, "alloc-batch-total")
		ntot := func() any { if ((!(btH == nil)) && numberp(alTail(btH)) && (alTail(btH) >= immEffSz) && (alTail(btH) <= 32768)) { return alTail(btH) }; return immEffSz }()
		return xaBeX64EmitAllocConstFast(
			dstXloc,
			immEffSz,
			ntot,
			xaAirVOpArg1(opHdr),
			batchMemberP,
			saves,
			fr,
			st,
		)
	} else {
		opFill := func() any { if alTruthy(fillP) { return nth(2, args) }; return nil }()
		valFillP := alAnd(
			fillP,
			func() any {
				return func() any {
					ft := xaAirVOpTag(opFill)
					if alEq(ft, alSym("var")) {
						fty := xaAirVOpType(opFill, valtbl)
						return ((fty == nil) || alEqual(alStr(fty), "val"))
					} else {
						return (alEq(ft, alSym("imm-nil")) ||
							alEq(ft, alSym("imm-t")) ||
							alEq(ft, alSym("imm-sym")) ||
							alEq(ft, alSym("imm-str")) ||
							alEq(ft, alSym("imm-data")) ||
							alEq(ft, alSym("imm-quote")))
					}
				}()
			},
		)
		lslowR := xaBeX64NewLbl(".Lalslow_", st)
		lslow := alHead(lslowR)
		ldoneR := xaBeX64NewLbl(".Laldon_", alTail(lslowR))
		ldone := alHead(ldoneR)
		st0 := alTail(ldoneR)
		tmp0 := xaBeX64FrTmp0(fr)
		tmp1 := xaBeX64FrTmp1(fr)
		tmp2 := xaBeX64FrTmp2(fr)
		tmp3 := xaBeX64FrTmp3(fr)
		fillStageOff := xaBeX64StageSlotOff(fr, 0)
		fillSlot := func() any { if alTruthy(valFillP) { return fillStageOff }; return tmp2 }()
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64LoadOpGpr(opSz, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{3, 5, tmp0, 11}, __th_2)
			__th_4 := xaBeX64LoadOpGpr(opHdr, 11, locMap, vmap, fr, nil, dataMap, __th_3)
			return xaBeX64Emit([]any{3, 5, tmp1, 11}, __th_4)
		}()
		st2a := func() any {
			if alTruthy(fillP) {
				__th_1 := st1
				__th_2 := xaBeX64LoadOpGpr(opFill, 11, locMap, vmap, fr, valFillP, dataMap, __th_1)
				return xaBeX64Emit([]any{3, 5, fillSlot, 11}, __th_2)
			} else {
				return st1
			}
		}()
		st2 := func() any {
			__th_1 := st2a
			__th_2 := xaBeX64Emit([]any{2, 0, 5, tmp0}, __th_1)
			return xaBeX64Emit([]any{2, 1, 5, tmp1}, __th_2)
		}()
		st3 := func() any {
			if alTruthy(immOob) {
				return xaBeX64Emit([]any{7, lslow}, st2)
			} else if alTruthy(szImmP) {
				__th_1 := st2
				__th_2 := xaBeX64Emit([]any{4, 11, immEffSz}, __th_1)
				__th_3 := xaBeX64Emit([]any{3, 5, tmp0, 11}, __th_2)
				return xaBeX64Emit([]any{14, 11, 12, immEffSz}, __th_3)
			} else {
				lnzR := xaBeX64NewLbl(".Laln0_", st2)
				lnz := alHead(lnzR)
				__th_1 := alTail(lnzR)
				__th_2 := xaBeX64Emit([]any{10, 0, 536870912}, __th_1)
				__th_3 := xaBeX64Emit([]any{5, "a", lslow}, __th_2)
				__th_4 := xaBeX64Emit([]any{10, 0, 0}, __th_3)
				__th_5 := xaBeX64Emit([]any{5, "g", lnz}, __th_4)
				__th_6 := xaBeX64Emit([]any{4, 0, 8}, __th_5)
				__th_7 := xaBeX64Emit([]any{0, lnz}, __th_6)
				__th_8 := xaBeX64Emit([]any{11, 0, 7}, __th_7)
				__th_9 := xaBeX64Emit([]any{31, 0, -8}, __th_8)
				__th_10 := xaBeX64Emit([]any{3, 5, tmp0, 0}, __th_9)
				__th_11 := xaBeX64Emit([]any{1, 11, 12}, __th_10)
				return xaBeX64Emit([]any{23, 11, 0}, __th_11)
			}
		}()
		st4 := func() any {
			if alTruthy(immOob) {
				return st3
			} else {
				__th_1 := st3
				__th_2 := xaBeX64Emit([]any{22, 11, 13}, __th_1)
				__th_3 := xaBeX64Emit([]any{5, "a", lslow}, __th_2)
				__th_4 := xaBeX64Emit([]any{1, 0, 12}, __th_3)
				__th_5 := xaBeX64Emit([]any{1, 12, 11}, __th_4)
				return xaBeX64Emit([]any{3, 0, 0, 1}, __th_5)
			}
		}()
		st5 := func() any {
			__th_1 := st4
			__th_2 := xaBeX64EmitCold([]any{0, lslow}, __th_1)
			__th_3 := xaBeX64EmitCspSavesCold(saves, fr, __th_2)
			__th_4 := xaBeX64EmitCold([]any{2, 7, 5, tmp0}, __th_3)
			__th_5 := xaBeX64EmitCold([]any{9, "rt_alloc"}, __th_4)
			__th_6 := xaBeX64EmitCspRestoresCold(saves, fr, __th_5)
			__th_7 := xaBeX64EmitCold([]any{2, 1, 5, tmp1}, __th_6)
			__th_8 := xaBeX64EmitCold([]any{3, 0, 0, 1}, __th_7)
			return xaBeX64EmitCold([]any{7, ldone}, __th_8)
		}()
		st6 := xaBeX64Emit([]any{0, ldone}, st5)
		if (!alTruthy(fillP)) {
			return xaBeX64StoreGpr(dstXloc, 0, st6)
		} else {
			return xaBeX64EmitAllocFillPost(
				dstXloc,
				opHdr,
				valFillP,
				tmp0,
				tmp1,
				tmp2,
				tmp3,
				fillSlot,
				fillStageOff,
				st6,
			)
		}
	}
}

// Fill the freshly-bumped object's body [rax+8 .. rax+size-8] from `fill-slot`, then (when fill is a heap val)
// emit an rt_rem_slot write-barrier loop so an old-gen or arena-rooted allocation remains sound.
func xaBeX64EmitAllocFillPost(dstXloc any, opHdr any, valFillP any, tmp0 any, tmp1 any, tmp2 any, tmp3 any, fillSlot any, fillStageOff any, st6 any) any {
	lloopR := xaBeX64NewLbl(".Lalfill_", st6)
	lloop := alHead(lloopR)
	lfendR := xaBeX64NewLbl(".Lalfdn_", alTail(lloopR))
	lfend := alHead(lfendR)
	st7 := func() any {
		__th_1 := alTail(lfendR)
		__th_2 := xaBeX64Emit([]any{2, 1, 5, tmp0}, __th_1)
		__th_3 := xaBeX64Emit([]any{2, 2, 5, fillSlot}, __th_2)
		__th_4 := xaBeX64Emit([]any{14, 8, 0, 8}, __th_3)
		__th_5 := xaBeX64Emit([]any{1, 9, 0}, __th_4)
		__th_6 := xaBeX64Emit([]any{23, 9, 1}, __th_5)
		__th_7 := xaBeX64Emit([]any{0, lloop}, __th_6)
		__th_8 := xaBeX64Emit([]any{22, 8, 9}, __th_7)
		__th_9 := xaBeX64Emit([]any{5, "ae", lfend}, __th_8)
		__th_10 := xaBeX64Emit([]any{3, 8, 0, 2}, __th_9)
		__th_11 := xaBeX64Emit([]any{11, 8, 8}, __th_10)
		__th_12 := xaBeX64Emit([]any{7, lloop}, __th_11)
		return xaBeX64Emit([]any{0, lfend}, __th_12)
	}()
	if ((!alTruthy(valFillP)) ||
		(alEq(xaAirVOpTag(opHdr), alSym("imm-i")) &&
			(!(alTruthy(xaAirVHdrKindHasValP(alMod(xaAirVOpArg1(opHdr), 256))))))) {
		return xaBeX64StoreGpr(dstXloc, 0, st7)
	} else {
		return xaBeX64EmitAllocFillWb(dstXloc, opHdr, tmp1, tmp2, tmp3, fillStageOff, st7)
	}
}

// When the fill value is a heap val and the allocation is old-gen (rt_alloc_large) or arena-rooted,
// walk the filled slots emitting rt_rem_slot write barriers to keep remembered sets sound.
func xaBeX64EmitAllocFillWb(dstXloc any, opHdr any, tmp1 any, tmp2 any, tmp3 any, fillStageOff any, st7 any) any {
	lwbR := xaBeX64NewLbl(".Lalwb_", st7)
	lwb := alHead(lwbR)
	lwbnR := xaBeX64NewLbl(".Lalwbn_", alTail(lwbR))
	lwbn := alHead(lwbnR)
	lwbdnR := xaBeX64NewLbl(".Lalwbdn_", alTail(lwbnR))
	lwbdn := alHead(lwbdnR)
	lskipR := xaBeX64NewLbl(".Lalwbsk_", alTail(lwbdnR))
	lskip := alHead(lskipR)
	wbStart := func() any { if (alEq(xaAirVOpTag(opHdr), alSym("imm-i")) && (alMod(xaAirVOpArg1(opHdr), 256) == 104)) { return 16 }; return 8 }()
	st8 := func() any {
		__th_1 := alTail(lskipR)
		__th_2 := xaBeX64Emit([]any{1, 11, 2}, __th_1)
		__th_3 := xaBeX64Emit([]any{31, 11, 7}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "e", lskip}, __th_3)
		__th_5 := xaBeX64Emit([]any{10, 11, 7}, __th_4)
		__th_6 := xaBeX64Emit([]any{5, "e", lskip}, __th_5)
		__th_7 := xaBeX64Emit([]any{70, 8, 16}, __th_6)
		__th_8 := xaBeX64Emit([]any{1, 11, 0}, __th_7)
		__th_9 := xaBeX64Emit([]any{24, 11, 8}, __th_8)
		__th_10 := xaBeX64Emit([]any{70, 8, 32}, __th_9)
		__th_11 := xaBeX64Emit([]any{22, 11, 8}, __th_10)
		__th_12 := xaBeX64Emit([]any{5, "ae", lwb}, __th_11)
		__th_13 := xaBeX64Emit([]any{70, 11, 65496}, __th_12)
		__th_14 := xaBeX64Emit([]any{28, 11, 11}, __th_13)
		__th_15 := xaBeX64Emit([]any{5, "ne", lwb}, __th_14)
		__th_16 := xaBeX64Emit([]any{7, lskip}, __th_15)
		__th_17 := xaBeX64Emit([]any{0, lwb}, __th_16)
		__th_18 := xaBeX64Emit([]any{3, 5, tmp1, 0}, __th_17)
		__th_19 := xaBeX64Emit([]any{14, 8, 0, wbStart}, __th_18)
		__th_20 := xaBeX64Emit([]any{3, 5, tmp2, 8}, __th_19)
		__th_21 := xaBeX64Emit([]any{3, 5, tmp3, 9}, __th_20)
		__th_22 := xaBeX64Emit([]any{0, lwbn}, __th_21)
		__th_23 := xaBeX64Emit([]any{2, 8, 5, tmp2}, __th_22)
		__th_24 := xaBeX64Emit([]any{2, 9, 5, tmp3}, __th_23)
		__th_25 := xaBeX64Emit([]any{22, 8, 9}, __th_24)
		__th_26 := xaBeX64Emit([]any{5, "ae", lwbdn}, __th_25)
		__th_27 := xaBeX64Emit([]any{1, 7, 8}, __th_26)
		__th_28 := xaBeX64Emit([]any{2, 6, 5, fillStageOff}, __th_27)
		__th_29 := xaBeX64Emit([]any{9, "rt_rem_slot"}, __th_28)
		__th_30 := xaBeX64Emit([]any{2, 8, 5, tmp2}, __th_29)
		__th_31 := xaBeX64Emit([]any{11, 8, 8}, __th_30)
		__th_32 := xaBeX64Emit([]any{3, 5, tmp2, 8}, __th_31)
		__th_33 := xaBeX64Emit([]any{7, lwbn}, __th_32)
		__th_34 := xaBeX64Emit([]any{0, lwbdn}, __th_33)
		__th_35 := xaBeX64Emit([]any{2, 0, 5, tmp1}, __th_34)
		__th_36 := xaBeX64Emit([]any{0, lskip}, __th_35)
		__th_37 := xaBeX64Emit([]any{4, 11, 7}, __th_36)
		return xaBeX64Emit([]any{3, 5, fillStageOff, 11}, __th_37)
	}()
	return xaBeX64StoreGpr(dstXloc, 0, st8)
}

// Populate a newly allocated closure's captured environment slots via rt_rem_slot write barriers.
func xaBeX64EmitFillCloEnv(envs any, idx any, fr any, st any) any {
	if (envs == nil) {
		return st
	} else {
		cloOff := xaBeX64StageSlotOff(fr, 0)
		envOff := xaBeX64StageSlotOff(fr, alWrap((idx + 1)))
		slotOff := alWrap((36 + alWrap((8 * idx))))
		return xaBeX64EmitFillCloEnv(
			alTail(envs),
			alWrap((idx + 1)),
			fr,
			func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{2, 7, 5, cloOff}, __th_1)
				__th_3 := xaBeX64Emit([]any{14, 7, 7, slotOff}, __th_2)
				__th_4 := xaBeX64Emit([]any{2, 6, 5, envOff}, __th_3)
				return xaBeX64Emit([]any{9, "rt_rem_slot"}, __th_4)
			}(),
		)
	}
}

// Store argument operands sequentially into GC-rooted staging slots before a safepoint call.
func xaBeX64StageArgsLoop(args any, idx any, baseSlot any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else {
		off := xaBeX64GcSlotOff(alWrap((baseSlot + idx)))
		return xaBeX64StageArgsLoop(
			alTail(args),
			alWrap((idx + 1)),
			baseSlot,
			locMap,
			vmap,
			fr,
			dataMap,
			xaBeX64MoveOpToXloc(alCons(alSym("mem"), off), alHead(args), locMap, vmap, fr, nil, dataMap, st),
		)
	}
}

// Stage arguments `a0..a{k-1}` in reverse GC-slot order so [argv_ptr + 8*j] is ascending!
func xaBeX64StageArgvLoop(args any, j any, argc any, fr any, locMap any, vmap any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else {
		off := xaBeX64GcSlotOff(alWrap((xaBeX64FrStageStart(fr) + alWrap((alWrap((argc - 1)) - j)))))
		return xaBeX64StageArgvLoop(
			alTail(args),
			alWrap((j + 1)),
			argc,
			fr,
			locMap,
			vmap,
			dataMap,
			xaBeX64MoveOpToXloc(alCons(alSym("mem"), off), alHead(args), locMap, vmap, fr, nil, dataMap, st),
		)
	}
}

// Overwrite used GC staging slots with tagged nil (7) after a call so dead pointers are not retained.
func xaBeX64ScrubStageSlots(cnt any, fr any, st any) any {
	if (cnt <= 0) {
		return st
	} else if (cnt == 1) {
		return xaBeX64Emit([]any{142, 5, xaBeX64StageSlotOff(fr, 0), 7}, st)
	} else {
		st1 := xaBeX64Emit([]any{4, 11, 7}, st)
		return xaBeX64ScrubStageSlotsLoop(0, cnt, fr, st1)
	}
}

// Tail-recursive loop storing tagged nil (r11=7) into each staged GC slot.
func xaBeX64ScrubStageSlotsLoop(idx any, cnt any, fr any, st any) any {
	if (idx >= cnt) {
		return st
	} else {
		off := xaBeX64StageSlotOff(fr, idx)
		return xaBeX64ScrubStageSlotsLoop(alWrap((idx + 1)), cnt, fr, xaBeX64Emit([]any{3, 5, off, 11}, st))
	}
}

// Lower h.clo.new: load static closure pointer (tag 4) when 0 captures, else stage captures,
// allocate via rt_alloc_clo, fill env slots with write barriers, and scrub staging slots.
func xaBeX64EmitCloNew(dstXloc any, args any, fnLblMap any, locMap any, vmap any, fr any, dataMap any, st any) any {
	fname := xaAirVCalleeName(args)
	envs := alTail(args)
	nenv := xaListLen(envs)
	if (nenv == 0) {
		clbl := xaBeX64CloLbl(fname, fnLblMap)
		if (clbl == nil) {
			panic(alCat("Unknown builtin closure: ", fname))
		} else {
			rD := func() any { if (xaBeX64OpGprId(dstXloc) >= 0) { return xaBeX64OpGprId(dstXloc) }; return 11 }()
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{15, rD, clbl}, __th_1)
			__th_3 := xaBeX64Emit([]any{11, rD, 4}, __th_2)
			return xaBeX64StoreGpr(dstXloc, rD, __th_3)
		}
	} else {
		flbl := xaBeX64FnLbl(fname, fnLblMap)
		fh := func() any { if (fnLblMap == nil) { return nil }; return alGet(fnLblMap, fname) }()
		arity := func() any { if (fh == nil) { return 0 }; return nth(2, fh) }()
		cloOff := xaBeX64StageSlotOff(fr, 0)
		st1 := xaBeX64StageArgsLoop(envs, 1, xaBeX64FrStageStart(fr), locMap, vmap, fr, dataMap, st)
		__th_1 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{15, 7, flbl}, __th_1)
			__th_3 := xaBeX64Emit([]any{4, 6, arity}, __th_2)
			__th_4 := xaBeX64Emit([]any{4, 2, nenv}, __th_3)
			__th_5 := xaBeX64Emit([]any{4, 1, 7}, __th_4)
			__th_6 := xaBeX64Emit([]any{9, "rt_alloc_clo"}, __th_5)
			return xaBeX64Emit([]any{3, 5, cloOff, 0}, __th_6)
		}()
		__th_2 := xaBeX64EmitFillCloEnv(envs, 0, fr, __th_1)
		__th_3 := xaBeX64LoadGpr(alCons(alSym("mem"), cloOff), 0, __th_2)
		__th_4 := xaBeX64ScrubStageSlots(alWrap((1 + nenv)), fr, __th_3)
		return xaBeX64StoreGpr(dstXloc, 0, __th_4)
	}
}

// Direct fixed-arg call setup (a0..a5 -> rdi..r9, xmm0..xmm7, overflow -> gs:[512..])
func xaBeX64SplitCallArgs(args any, gidx any, fidx any, eidx any, vmap any, valtbl any, locMap any, regPairs any, immRegs any, extras any) any {
	if (args == nil) {
		if (eidx > 1024) {
			panic(alCat("x64 call extra-args overflow: max 1024 qwords, got ", alStr(eidx)))
		} else {
			return []any{reverse(regPairs), reverse(immRegs), reverse(extras), eidx}
		}
	} else {
		op := alHead(args)
		tag := xaAirVOpTag(op)
		oty := xaAirVOpType(op, valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "val" }; return oty }()))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		simdP := alEq(rk, alSym("simd"))
		targs := []any{"rdi", "rsi", "rdx", "rcx", "r8", "r9"}
		tfp := []any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"}
		if alTruthy(fpOrSimd) {
			if alTruthy(xaAirIntFpArgRegP(nil, fidx)) {
				dstReg := nth(fidx, tfp)
				if alEq(tag, alSym("var")) {
					loc0 := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
					loc := func() any { if (alTruthy(simdP) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
					return xaBeX64SplitCallArgs(
						alTail(args),
						gidx,
						alWrap((fidx + 1)),
						eidx,
						vmap,
						valtbl,
						locMap,
						alCons(alCons(dstReg, loc), regPairs),
						immRegs,
						extras,
					)
				} else {
					return xaBeX64SplitCallArgs(
						alTail(args),
						gidx,
						alWrap((fidx + 1)),
						eidx,
						vmap,
						valtbl,
						locMap,
						regPairs,
						alCons(alCons(dstReg, op), immRegs),
						extras,
					)
				}
			} else if (!(alTruthy(xaBeX64ExtraArgSlotOkP(eidx, rk)))) {
				panic(alCat("x64 call extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeX64SplitCallArgs(
					alTail(args),
					gidx,
					alWrap((fidx + 1)),
					alWrap((eidx + func() any { if alTruthy(simdP) { return 2 }; return 1 }())),
					vmap,
					valtbl,
					locMap,
					regPairs,
					immRegs,
					alCons([]any{eidx, rk, op}, extras),
				)
			}
		} else if (gidx < 6) {
			dstReg := nth(gidx, targs)
			if alEq(tag, alSym("var")) {
				loc := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeX64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					eidx,
					vmap,
					valtbl,
					locMap,
					alCons(alCons(dstReg, loc), regPairs),
					immRegs,
					extras,
				)
			} else {
				return xaBeX64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					eidx,
					vmap,
					valtbl,
					locMap,
					regPairs,
					alCons(alCons(dstReg, op), immRegs),
					extras,
				)
			}
		} else {
			if (!(alTruthy(xaBeX64ExtraArgSlotOkP(eidx, alSym("gpr"))))) {
				panic(alCat("x64 call extra-args overflow at slot ", alStr(eidx)))
			} else {
				return xaBeX64SplitCallArgs(
					alTail(args),
					alWrap((gidx + 1)),
					fidx,
					alWrap((eidx + 1)),
					vmap,
					valtbl,
					locMap,
					regPairs,
					immRegs,
					alCons([]any{eidx, alSym("gpr"), op}, extras),
				)
			}
		}
	}
}

// Spill >6 GPR / >8 XMM call arguments into gs:[512..] and publish the qword count in gs:[200].
func xaBeX64StoreExtraCallArgs(extras any, nQwords any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (extras == nil) {
		return st
	} else {
		__th_1 := st
		__th_2 := xaBeX64StoreExtraCallArgsLoop(extras, 0, 0, locMap, vmap, fr, dataMap, __th_1)
		return xaBeX64Emit([]any{150, 200, nQwords}, __th_2)
	}
}

// Store each overflow call argument into its gs:[512 + 8*idx] slot without clobbering saved t0.
func xaBeX64StoreExtraCallArgsLoop(extras any, t0 any, tmp0 any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (extras == nil) {
		return st
	} else {
		it := alHead(extras)
		eidx := nth(0, it)
		rk := nth(1, it)
		_chk := func() any { if alTruthy(xaBeX64ExtraArgSlotOkP(eidx, rk)) { return nil }; return func() any { panic(alCat("x64 call extra-args overflow at slot ", alStr(eidx))) }() }()
		op := nth(2, it)
		off := alWrap((512 + alWrap((8 * eidx))))
		st1 := func() any {
			if alEq(rk, alSym("simd")) {
				tx := xaBeX64PickXmmTemp(fr, nil)
				tmp1 := xaBeX64FrTmp1(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{98, 5, tmp1, tx}, __th_1)
				__th_3 := xaBeX64LoadOpXmm(op, tx, locMap, vmap, fr, dataMap, __th_2)
				__th_4 := xaBeX64Emit([]any{70, 11, 0}, __th_3)
				__th_5 := xaBeX64Emit([]any{98, 11, off, tx}, __th_4)
				return xaBeX64Emit([]any{97, tx, 5, tmp1}, __th_5)
			} else if alEq(rk, alSym("fp")) {
				vVarP := alEq(xaAirVOpTag(op), alSym("var"))
				vxloc := func() any { if alTruthy(vVarP) { return xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr) }; return nil }()
				vx := func() any { if alTruthy(vVarP) { return xaBeX64OpXmmId(vxloc) }; return -1 }()
				if (vx >= 0) {
					__th_1 := st
					__th_2 := xaBeX64Emit([]any{80, 11, vx}, __th_1)
					return xaBeX64Emit([]any{71, off, 11}, __th_2)
				} else {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64Emit([]any{71, off, 11}, __th_2)
				}
			} else {
				vVarP := alEq(xaAirVOpTag(op), alSym("var"))
				vg := func() any { if alTruthy(vVarP) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)) }; return -1 }()
				if (vg >= 0) {
					return xaBeX64Emit([]any{71, off, vg}, st)
				} else {
					imm32 := xaBeX64ConstI32IfOk(op, nil, dataMap)
					if (!(imm32 == nil)) {
						return xaBeX64Emit([]any{150, off, imm32}, st)
					} else {
						__th_1 := st
						__th_2 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, nil, dataMap, __th_1)
						return xaBeX64Emit([]any{71, off, 11}, __th_2)
					}
				}
			}
		}()
		return xaBeX64StoreExtraCallArgsLoop(alTail(extras), t0, tmp0, locMap, vmap, fr, dataMap, st1)
	}
}

// Materialize immediate GPR and XMM call arguments after register-to-register parcopies complete.
func xaBeX64LoadImmCallArgs(immRegs any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (immRegs == nil) {
		return st
	} else {
		it := alHead(immRegs)
		rname := alHead(it)
		op := alTail(it)
		gid := xaBeX64GprId(rname)
		if (gid >= 0) {
			return xaBeX64LoadImmCallArgs(
				alTail(immRegs),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeX64LoadConstReg(op, gid, nil, dataMap, st),
			)
		} else {
			xid := xaBeX64XmmId(rname)
			return xaBeX64LoadImmCallArgs(
				alTail(immRegs),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeX64LoadOpXmm(op, xid, locMap, vmap, fr, dataMap, st),
			)
		}
	}
}

// Set up all arguments for a fixed-arity direct call: overflow args to gs:[512..],
// cycle-free register parcopy into rdi..r9 / xmm0..xmm7, then immediate loads.
func xaBeX64EmitFixedArgsSetup(args any, extraPairs any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	sp := xaBeX64SplitCallArgs(args, 0, 0, 0, vmap, valtbl, locMap, nil, nil, nil)
	regPairs := xaAppendFast(nth(0, sp), extraPairs)
	immRegs := nth(1, sp)
	extras := nth(2, sp)
	nQwords := nth(3, sp)
	st1 := xaBeX64StoreExtraCallArgs(extras, nQwords, locMap, vmap, fr, dataMap, st)
	movs := func() any { if (regPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(regPairs, fr) }()
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("Call parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st1
		__th_2 := xaBeX64EmitParcopyMovs(movs, fr, __th_1)
		return xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
	}
}

// Receive 1 or multiple return values into dsts
// Map multi-value return index 0..3 to its x86-64 return GPR (rax, rdx, rcx, r8).
func xaBeX64MvRegForIdx(i any) any {
	__xar_case_k := i
	switch __xar_case_k {
	case 0:
		return "rax"
	case 1:
		return "rdx"
	case 2:
		return "rcx"
	case 3:
		return "r8"
	default:
		return nil
	}
}

// Fill live excess multi-value destination slots with tagged nil when a callee returned a single value.
func xaBeX64EmitRecvFillNilXlocs(xlocs any, lives any, st any) any {
	if ((xlocs == nil) || (lives == nil)) {
		return st
	} else {
		return xaBeX64EmitRecvFillNilXlocs(
			alTail(xlocs),
			alTail(lives),
			func() any { if alTruthy(alHead(lives)) { return xaBeX64StoreConstXloc(alHead(xlocs), []any{alSym("imm-nil")}, nil, nil, st) }; return st }(),
		)
	}
}

// Build parallel-copy pairs moving secondary return values (rdx, rcx, r8) into live destinations.
func xaBeX64MvBuildParcopy123(rawLocs any, lives any, idx any, acc any) any {
	if ((rawLocs == nil) || (lives == nil) || (idx >= 4)) {
		return reverse(acc)
	} else if alTruthy(alHead(lives)) {
		return xaBeX64MvBuildParcopy123(
			alTail(rawLocs),
			alTail(lives),
			alWrap((idx + 1)),
			alCons(alCons(alHead(rawLocs), xaBeX64MvRegForIdx(idx)), acc),
		)
	} else {
		return xaBeX64MvBuildParcopy123(alTail(rawLocs), alTail(lives), alWrap((idx + 1)), acc)
	}
}

// Bounds-check multi-value return index >=4 against the 4-qword thread-context mv-roots area (TC 232..263).
func xaBeX64MvOffOkP(idx any) any {
	return (alWrap((232 + alWrap((8 * alWrap((idx - 4)))))) < 264)
}

// Verify FP/SIMD return count fits within the 8 XMM return registers (xmm0..xmm7).
func xaBeX64FpRetCountOkP(n any) any {
	return (n <= 8)
}

// Receive multi-value return slots 4..7 from gs:[232..256], clamping missing values to nil via mv-count.
func xaBeX64EmitRecvMvExtra4plus(xlocs any, lives any, idx any, fr any, st any) any {
	if ((xlocs == nil) || (lives == nil)) {
		return st
	} else if (!alTruthy(xaBeX64MvOffOkP(idx))) {
		panic(alCat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else if (!alTruthy(alHead(lives))) {
		return xaBeX64EmitRecvMvExtra4plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), fr, st)
	} else {
		xloc := alHead(xlocs)
		tmp1 := xaBeX64FrTmp1(fr)
		gsOff := alWrap((232 + alWrap((8 * alWrap((idx - 4))))))
		lnilR := xaBeX64NewLbl(".Lmv4n_", st)
		lnil := alHead(lnilR)
		ldoneR := xaBeX64NewLbl(".Lmv4d_", alTail(lnilR))
		ldone := alHead(ldoneR)
		st1 := func() any {
			__th_1 := alTail(ldoneR)
			__th_2 := xaBeX64Emit([]any{2, 11, 5, tmp1}, __th_1)
			__th_3 := xaBeX64Emit([]any{10, 11, idx}, __th_2)
			return xaBeX64Emit([]any{5, "le", lnil}, __th_3)
		}()
		st2 := func() any {
			if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeX64Emit([]any{70, alTail(xloc), gsOff}, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{70, 11, gsOff}, __th_1)
				return xaBeX64StoreGpr(xloc, 11, __th_2)
			}
		}()
		st3 := func() any {
			__th_1 := st2
			__th_2 := xaBeX64Emit([]any{7, ldone}, __th_1)
			__th_3 := xaBeX64Emit([]any{0, lnil}, __th_2)
			__th_4 := xaBeX64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, __th_3)
			return xaBeX64Emit([]any{0, ldone}, __th_4)
		}()
		return xaBeX64EmitRecvMvExtra4plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), fr, st3)
	}
}

// Advance past the first n elements of a list (used to slice return destinations 4+).
func xaBeX64DropFirstN(xs any, n any) any {
	if ((xs == nil) || (n <= 0)) {
		return xs
	} else {
		return xaBeX64DropFirstN(alTail(xs), alWrap((n - 1)))
	}
}

// Cycle-free multi-value GPR receiver (shared by call return & catch handler entry!):
// Expects raw RA locations (`ra-locs`), resolved x64 locations (`xlocs`), and `live-flags` (len >= 2).
func xaBeX64EmitMvGprRecvCore(raLocs any, xlocs any, liveFlags any, fr any, skipClearMarkerP any, st any) any {
	n := xaListLen(xlocs)
	lsngR := xaBeX64NewLbl(".Lmvsng_", st)
	lsng := alHead(lsngR)
	ldoneR := xaBeX64NewLbl(".Lmvdon_", alTail(lsngR))
	ldone := alHead(ldoneR)
	xloc0 := alHead(xlocs)
	live0 := alHead(liveFlags)
	tmp0 := xaBeX64FrTmp0(fr)
	tmp1 := xaBeX64FrTmp1(fr)
	pairs123 := xaBeX64MvBuildParcopy123(alTail(raLocs), alTail(liveFlags), 1, nil)
	movs123 := func() any { if (pairs123 == nil) { return nil }; return xaAirRaResolveParcopy(pairs123, "r11") }()
	st0 := alTail(ldoneR)
	st1 := func() any {
		__th_1 := st0
		__th_2 := xaBeX64Emit([]any{70, 11, 224}, __th_1)
		__th_3 := xaBeX64Emit([]any{22, 11, 4}, __th_2)
		__th_4 := xaBeX64Emit([]any{5, "ne", lsng}, __th_3)
		__th_5 := xaBeX64Emit([]any{3, 5, tmp0, 0}, __th_4)
		__th_6 := xaBeX64Emit([]any{70, 11, 216}, __th_5)
		__th_7 := xaBeX64Emit([]any{3, 5, tmp1, 11}, __th_6)
		__th_8 := xaBeX64Emit([]any{4, 0, 7}, __th_7)
		__th_9 := xaBeX64Emit([]any{10, 11, 1}, __th_8)
		return xaBeX64Emit([]any{76, "le", 2, 0}, __th_9)
	}()
	st2 := func() any {
		if (n >= 3) {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{10, 11, 2}, __th_1)
			return xaBeX64Emit([]any{76, "le", 1, 0}, __th_2)
		} else {
			return st1
		}
	}()
	st3 := func() any {
		if (n >= 4) {
			__th_1 := st2
			__th_2 := xaBeX64Emit([]any{10, 11, 3}, __th_1)
			return xaBeX64Emit([]any{76, "le", 8, 0}, __th_2)
		} else {
			return st2
		}
	}()
	st4 := func() any { if (pairp(movs123) && alEq(alHead(movs123), alSym("err"))) { return func() any { panic(alCat("MV recv parcopy error: ", nth(1, movs123))) }() }; return xaBeX64EmitParcopyMovs(movs123, fr, st3) }()
	rest4 := xaBeX64DropFirstN(xlocs, 4)
	rest4L := xaBeX64DropFirstN(liveFlags, 4)
	st4b := xaBeX64EmitRecvMvExtra4plus(rest4, rest4L, 4, fr, st4)
	st4c := func() any {
		if alTruthy(live0) {
			__th_1 := st4b
			__th_2 := xaBeX64Emit([]any{2, 11, 5, tmp0}, __th_1)
			return xaBeX64StoreGpr(xloc0, 11, __th_2)
		} else {
			return st4b
		}
	}()
	st4d := func() any {
		__th_1 := st4c
		__th_2 := xaBeX64Emit([]any{7, ldone}, __th_1)
		return xaBeX64Emit([]any{0, lsng}, __th_2)
	}()
	st4e := func() any { if alTruthy(live0) { return xaBeX64StoreGpr(xloc0, 0, st4d) }; return st4d }()
	st5 := func() any {
		__th_1 := st4e
		__th_2 := xaBeX64EmitRecvFillNilXlocs(alTail(xlocs), alTail(liveFlags), __th_1)
		return xaBeX64Emit([]any{0, ldone}, __th_2)
	}()
	if alTruthy(skipClearMarkerP) {
		return st5
	} else {
		__th_1 := st5
		__th_2 := xaBeX64Emit([]any{4, 11, 0}, __th_1)
		return xaBeX64Emit([]any{71, 224, 11}, __th_2)
	}
}

// Check whether a named AIR vreg has a live RA interval (used to skip storing dead results).
func xaBeX64VnameLiveP(vname any, vmap any, liveM any) any {
	vid := xaAirRaVmapGet(vmap, vname)
	return alAnd((!(vid == nil)), func() any { return xaBeX64LiveVidP(liveM, vid) })
}

// Partition call return destinations into GPR return lanes and xmm0..xmm7 FP/SIMD parcopy pairs.
func xaBeX64SplitRecvDsts(dsts any, locMap any, vmap any, fr any, fidx any, gprRa any, gprXl any, gprLive any, fpPairs any) any {
	if (dsts == nil) {
		return []any{reverse(gprRa), reverse(gprXl), reverse(gprLive), reverse(fpPairs)}
	} else {
		d := alHead(dsts)
		dname := xaAirVDstName(d)
		dty := xaAirVDstType(d)
		rk := xaAirRaRepKind(xaAirRaNormRep(dty))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		vid := xaAirRaVmapGet(vmap, dname)
		liveP := xaBeX64LiveVidP(xaBeX64FrLiveM(fr), vid)
		loc0 := alGet(locMap, vid)
		loc := func() any { if (alEq(rk, alSym("simd")) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
		tfp := []any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"}
		if alTruthy(fpOrSimd) {
			if (!(alTruthy(xaBeX64FpRetCountOkP(alWrap((fidx + 1)))))) {
				panic(alCat("x64 recv FP overflow: max 8 FP/SIMD return regs, got idx ", alStr(fidx)))
			} else {
				np := func() any { if alTruthy(liveP) { return alCons(alCons(loc, nth(fidx, tfp)), fpPairs) }; return fpPairs }()
				return xaBeX64SplitRecvDsts(
					alTail(dsts),
					locMap,
					vmap,
					fr,
					alWrap((fidx + 1)),
					gprRa,
					gprXl,
					gprLive,
					np,
				)
			}
		} else {
			return xaBeX64SplitRecvDsts(
				alTail(dsts),
				locMap,
				vmap,
				fr,
				fidx,
				alCons(loc, gprRa),
				alCons(xaBeX64ResolveLoc(loc, fr), gprXl),
				alCons(liveP, gprLive),
				fpPairs,
			)
		}
	}
}

// Lower single- or multi-value call return reception across both XMM and GPR/TC return lanes.
func xaBeX64EmitRecvResults(dsts any, locMap any, vmap any, fr any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		sp := xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0, nil, nil, nil, nil)
		gprRa := nth(0, sp)
		gprXl := nth(1, sp)
		gprLive := nth(2, sp)
		fpPairs := nth(3, sp)
		fpMovs := func() any { if (fpPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(fpPairs, fr) }()
		st1 := func() any { if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) { return func() any { panic(alCat("Recv FP parcopy error: ", nth(1, fpMovs))) }() }; return xaBeX64EmitParcopyMovs(fpMovs, fr, st) }()
		ng := xaListLen(gprXl)
		if (ng == 0) {
			return st1
		} else if (ng == 1) {
			if alTruthy(alHead(gprLive)) {
				return xaBeX64StoreGpr(alHead(gprXl), 0, st1)
			} else {
				return st1
			}
		} else {
			return xaBeX64EmitMvGprRecvCore(gprRa, gprXl, gprLive, fr, nil, st1)
		}
	}
}

// True when no destination in `dsts` has a use (operand of any instruction, terminator or edge copy).
func xaBeX64DstsUnusedP(dsts any, useCntM any) any {
	if (dsts == nil) {
		return true
	} else if (!(xaBeX64UseCnt(useCntM, xaAirVDstName(alHead(dsts))) == nil)) {
		return nil
	} else {
		return xaBeX64DstsUnusedP(alTail(dsts), useCntM)
	}
}

// Destinations a call must receive: a multi-result call whose results after the first are never used receives only
// its first result (no MV-marker pre-clear, check or nil fill); `xa-be-x64-mv-post-clear` then clears the marker.
func xaBeX64MvLiveDsts(dsts any, useCntM any) any {
	if (pairp(dsts) && pairp(alTail(dsts)) && alTruthy(xaBeX64DstsUnusedP(alTail(dsts), useCntM))) {
		return []any{alHead(dsts)}
	} else {
		return dsts
	}
}

// After a call whose unused extra results were dropped, clear gs:[224] so no MV marker the callee published
// outlives the call site (the same final marker state as the full MV receive sequence).
func xaBeX64MvPostClear(dsts any, rdsts any, st any) any {
	if (xaListLen(dsts) > xaListLen(rdsts)) {
		return xaBeX64Emit([]any{150, 224, 0}, st)
	} else {
		return st
	}
}

// Receive an `mv-exact` call's results (xa-air-l-exact-mv-loop): rax/rdx/rcx/r8 by one parallel copy, 4..7 from
// gs:[232..256], no marker/count check or nil fill; then clear the marker as after any MV receive.
func xaBeX64EmitRecvExact(dsts any, locMap any, vmap any, fr any, st any) any {
	sp := xaBeX64SplitRecvDsts(dsts, locMap, vmap, fr, 0, nil, nil, nil, nil)
	gprRa := nth(0, sp)
	gprXl := nth(1, sp)
	gprLive := nth(2, sp)
	fpPairs := nth(3, sp)
	fpMovs := func() any { if (fpPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(fpPairs, fr) }()
	st1 := func() any { if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) { return func() any { panic(alCat("Recv FP parcopy error: ", nth(1, fpMovs))) }() }; return xaBeX64EmitParcopyMovs(fpMovs, fr, st) }()
	pairs := xaBeX64MvBuildParcopy123(gprRa, gprLive, 0, nil)
	movs := func() any { if (pairs == nil) { return nil }; return xaAirRaResolveParcopy(pairs, "r11") }()
	__th_1 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("MV exact recv parcopy error: ", nth(1, movs))) }() }; return xaBeX64EmitParcopyMovs(movs, fr, st1) }()
	__th_2 := xaBeX64EmitRecvExact4plus(xaBeX64DropFirstN(gprXl, 4), xaBeX64DropFirstN(gprLive, 4), 4, __th_1)
	return xaBeX64Emit([]any{150, 224, 0}, __th_2)
}

// Load exact-MV results 4..7 from the thread-context mv-roots area gs:[232..256] into their live destinations.
func xaBeX64EmitRecvExact4plus(xlocs any, lives any, idx any, st any) any {
	if ((xlocs == nil) || (lives == nil)) {
		return st
	} else if (!alTruthy(xaBeX64MvOffOkP(idx))) {
		panic(alCat("x64 MV recv overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else if (!alTruthy(alHead(lives))) {
		return xaBeX64EmitRecvExact4plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), st)
	} else {
		xloc := alHead(xlocs)
		gsOff := alWrap((232 + alWrap((8 * alWrap((idx - 4))))))
		st1 := func() any {
			if alEq(alHead(xloc), alSym("gpr")) {
				return xaBeX64Emit([]any{70, alTail(xloc), gsOff}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{70, 11, gsOff}, __th_1)
				return xaBeX64StoreGpr(xloc, 11, __th_2)
			}
		}()
		return xaBeX64EmitRecvExact4plus(alTail(xlocs), alTail(lives), alWrap((idx + 1)), st1)
	}
}

// Return true when all closure-call arguments are GPR/val (eligible for the inline direct-call fast path).
func xaBeX64ArgsAllGprP(args any, valtbl any) any {
	if (args == nil) {
		return true
	} else {
		oty := xaAirVOpType(alHead(args), valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "val" }; return oty }()))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return nil
		} else {
			return xaBeX64ArgsAllGprP(alTail(args), valtbl)
		}
	}
}

// Lower call.clo / h.mv.call: inline tag-4 + arity check with direct indirect call for <=6 GPR args,
// falling back to GC-staged argv + rt_call_clo for variadic, mismatched, or multi-value calls.
func xaBeX64EmitCallClo(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	opClo := alHead(args)
	cargs := alTail(args)
	argc := xaListLen(cargs)
	if ((argc <= 6) && (xaListLen(dsts) <= 1) && alTruthy(xaBeX64ArgsAllGprP(cargs, valtbl))) {
		lslowR := xaBeX64NewLbl(".Lccslw_", st)
		lslow := alHead(lslowR)
		ldoneR := xaBeX64NewLbl(".Lccdn_", alTail(lslowR))
		ldone := alHead(ldoneR)
		st0 := alTail(ldoneR)
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64LoadOpGpr(opClo, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{31, 11, 7}, __th_2)
			__th_4 := xaBeX64Emit([]any{10, 11, 4}, __th_3)
			__th_5 := xaBeX64Emit([]any{5, "ne", lslow}, __th_4)
			__th_6 := xaBeX64LoadOpGpr(opClo, 11, locMap, vmap, fr, nil, dataMap, __th_5)
			__th_7 := xaBeX64Emit([]any{2, 11, 11, 12}, __th_6)
			__th_8 := xaBeX64Emit([]any{10, 11, argc}, __th_7)
			return xaBeX64Emit([]any{5, "ne", lslow}, __th_8)
		}()
		cloPair := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return []any{alCons("r10", alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(opClo))))} }; return nil }()
		st2 := xaBeX64EmitFixedArgsSetup(cargs, cloPair, valtbl, locMap, vmap, fr, dataMap, st1)
		st3 := func() any { if alEq(xaAirVOpTag(opClo), alSym("var")) { return st2 }; return xaBeX64LoadOpGpr(opClo, 10, locMap, vmap, fr, nil, dataMap, st2) }()
		st4 := func() any {
			__th_1 := st3
			__th_2 := xaBeX64Emit([]any{2, 11, 10, 4}, __th_1)
			__th_3 := xaBeX64Emit([]any{59, 11}, __th_2)
			return xaBeX64Emit([]any{0, ldone}, __th_3)
		}()
		st5a := xaBeX64StageArgvLoop(
			cargs,
			0,
			argc,
			fr,
			locMap,
			vmap,
			dataMap,
			[]any{alCons([]any{0, lslow}, nth(1, st4)), nth(0, st4), nth(2, st4)},
		)
		st5b := func() any {
			__th_1 := st5a
			__th_2 := xaBeX64LoadOpGpr(opClo, 7, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{4, 6, argc}, __th_2)
			__th_4 := xaBeX64Emit(
				func() any { if (argc == 0) { return []any{4, 2, 0} }; return []any{14, 2, 5, xaBeX64StageArgvOff(fr, argc)} }(),
				__th_3,
			)
			__th_5 := xaBeX64Emit([]any{9, "rt_call_clo"}, __th_4)
			__th_6 := xaBeX64ScrubStageSlots(argc, fr, __th_5)
			return xaBeX64Emit([]any{7, ldone}, __th_6)
		}()
		st5 := []any{nth(1, st5b), nth(0, st5b), nth(2, st5b)}
		return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, st5)
	} else {
		st0 := func() any { if (xaListLen(dsts) > 1) { return xaBeX64Emit([]any{150, 224, 0}, st) }; return st }()
		st1 := xaBeX64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, st0)
		st2 := xaBeX64LoadOpGpr(opClo, 7, locMap, vmap, fr, nil, dataMap, st1)
		__th_1 := func() any {
			__th_1 := st2
			__th_2 := xaBeX64Emit([]any{4, 6, argc}, __th_1)
			__th_3 := xaBeX64Emit(
				func() any { if (argc == 0) { return []any{4, 2, 0} }; return []any{14, 2, 5, xaBeX64StageArgvOff(fr, argc)} }(),
				__th_2,
			)
			return xaBeX64Emit([]any{9, "rt_call_clo"}, __th_3)
		}()
		__th_2 := xaBeX64ScrubStageSlots(argc, fr, __th_1)
		return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, __th_2)
	}
}

// Nursery-window half of the inline TC-window probes: `ro >=u gs:[16]` (nursery-start) and `ro >=u gs:[65488]`
// (arena-base) else jump to `lmiss`, then `cmp ro, r13` (the pinned nursery end) taking `j<last-cc> last-lbl`. Reads
// only clean TC slots and clobbers r10 and RFLAGS.
// local
func xaBeX64EmitNurseryWin(ro any, lmiss any, lastCc any, lastLbl any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{70, 10, 16}, __th_1)
	__th_3 := xaBeX64Emit([]any{22, ro, 10}, __th_2)
	__th_4 := xaBeX64Emit([]any{5, "b", lmiss}, __th_3)
	__th_5 := xaBeX64Emit([]any{70, 10, 65488}, __th_4)
	__th_6 := xaBeX64Emit([]any{22, ro, 10}, __th_5)
	__th_7 := xaBeX64Emit([]any{5, "b", lmiss}, __th_6)
	__th_8 := xaBeX64Emit([]any{22, ro, 13}, __th_7)
	return xaBeX64Emit([]any{5, lastCc, lastLbl}, __th_8)
}

// Out-of-line slow half of x86-64 `rt_w1d_vec_writable`: calls shared leaf `rt_x64_wr_slow(r10=obj) -> r10=0|1`
// (checks no-arena, sandbox 0|3, writable old space, or exclusive non-frozen leaf slab; clobbers r10/r11/RFLAGS).
// local
func xaBeX64EmitOldWin(ro any, lno any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{1, 10, ro}, __th_1)
	__th_3 := xaBeX64Emit([]any{9, "rt_x64_wr_slow"}, __th_2)
	__th_4 := xaBeX64Emit([]any{28, 10, 10}, __th_3)
	return xaBeX64Emit([]any{5, "e", lno}, __th_4)
}

// Lower call.rt using either GC-staged (argc, argv) for variadic runtime entries or fixed SysV setup.
// Inline x86-64 fast path for `call.rt rt_w1d_in_nursery(obj) -> i64`: tests
// `obj >=u gs:[16]` (nursery-start), `obj >=u gs:[65488]` (arena-base), and
// `obj <u r13` (pinned heap limit == nursery-end) using only clean TC slots
// (`xav-tc-clean-p`) and scratch regs r10/r11 (zero call, zero XMM/GPR spills).
// local
func xaBeX64EmitInNursery(d0 any, opObj any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dloc := xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)
	dg := xaBeX64OpGprId(dloc)
	rd := func() any { if (dg >= 0) { return dg }; return 11 }()
	lnoR := xaBeX64NewLbl(".Linn_", st)
	lno := alHead(lnoR)
	ldnR := xaBeX64NewLbl(".Lind_", alTail(lnoR))
	ldn := alHead(ldnR)
	__th_1 := alTail(ldnR)
	__th_2 := xaBeX64LoadOpGpr(opObj, 11, locMap, vmap, fr, nil, dataMap, __th_1)
	__th_3 := xaBeX64EmitNurseryWin(11, lno, "ae", lno, __th_2)
	__th_4 := xaBeX64Emit([]any{4, rd, 1}, __th_3)
	__th_5 := xaBeX64Emit([]any{7, ldn}, __th_4)
	__th_6 := xaBeX64Emit([]any{0, lno}, __th_5)
	__th_7 := xaBeX64Emit([]any{4, rd, 0}, __th_6)
	__th_8 := xaBeX64Emit([]any{0, ldn}, __th_7)
	return xaBeX64StoreGpr(dloc, rd, __th_8)
}

// Inline x86-64 fast path for `call.rt rt_w1d_vec_writable(obj) -> i64`: accepts nursery
// (`obj >=u gs:[16] && obj >=u gs:[65488] && obj <u r13`) OR thread-local old space
// (`gs:[65488] == 0 && gs:[65496] == 0 && gs:[320] == 0 && gs:[40] <=u obj <u gs:[56]`).
// local
func xaBeX64EmitVecWritable(d0 any, opObj any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dloc := xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)
	dg := xaBeX64OpGprId(dloc)
	rd := func() any { if (dg >= 0) { return dg }; return 11 }()
	loldR := xaBeX64NewLbl(".Lvw_o_", st)
	lold := alHead(loldR)
	lnoR := xaBeX64NewLbl(".Lvw_n_", alTail(loldR))
	lno := alHead(lnoR)
	ldnR := xaBeX64NewLbl(".Lvw_d_", alTail(lnoR))
	ldn := alHead(ldnR)
	__th_1 := alTail(ldnR)
	__th_2 := xaBeX64LoadOpGpr(opObj, 11, locMap, vmap, fr, nil, dataMap, __th_1)
	__th_3 := xaBeX64EmitNurseryWin(11, lold, "ae", lold, __th_2)
	__th_4 := xaBeX64Emit([]any{4, rd, 1}, __th_3)
	__th_5 := xaBeX64Emit([]any{7, ldn}, __th_4)
	__th_6 := xaBeX64Emit([]any{0, lold}, __th_5)
	__th_7 := xaBeX64EmitOldWin(11, lno, __th_6)
	__th_8 := xaBeX64Emit([]any{4, rd, 1}, __th_7)
	__th_9 := xaBeX64Emit([]any{7, ldn}, __th_8)
	__th_10 := xaBeX64Emit([]any{0, lno}, __th_9)
	__th_11 := xaBeX64Emit([]any{4, rd, 0}, __th_10)
	__th_12 := xaBeX64Emit([]any{0, ldn}, __th_11)
	return xaBeX64StoreGpr(dloc, rd, __th_12)
}

// Branch-fused form of the two probes above (`vw-p`: `rt_w1d_vec_writable`, else `rt_w1d_in_nursery`) for a
// `br` on `w != 0`: jumps straight to the writable edge `wlbl` and the miss edge `nlbl` with no 0/1 result, `test` or
// `jz`. A nursery hit takes one forward `jb wlbl` over the inline old-space half (which falls through to the writable
// edge when `w-fall-p`); the in-nursery probe falls through on a hit instead. Kept inline so a frameless leaf never
// needs a cold-section frame bridge. The object address is read from its own GPR when it has one (else loaded into
// r11); only r10, r11 and RFLAGS are clobbered.
func xaBeX64EmitWrProbeBr(vwP any, opObj any, wlbl any, nlbl any, wFallP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	g := func() any { if alEq(xaAirVOpTag(opObj), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opObj), locMap, vmap, fr)) }; return -1 }()
	ro := func() any { if ((g >= 0) && (!(g == 4)) && (!(g == 10))) { return g }; return 11 }()
	st0 := func() any { if (ro == 11) { return xaBeX64LoadOpGpr(opObj, 11, locMap, vmap, fr, nil, dataMap, st) }; return st }()
	loldR := func() any { if alTruthy(vwP) { return xaBeX64NewLbl(".Lvwo_", st0) }; return alCons(nlbl, st0) }()
	lold := alHead(loldR)
	st1 := func() any {
		if alTruthy(vwP) {
			__th_1 := alTail(loldR)
			__th_2 := xaBeX64EmitNurseryWin(ro, lold, "b", wlbl, __th_1)
			__th_3 := xaBeX64Emit([]any{0, lold}, __th_2)
			return xaBeX64EmitOldWin(ro, nlbl, __th_3)
		} else {
			return xaBeX64EmitNurseryWin(ro, nlbl, "ae", nlbl, alTail(loldR))
		}
	}()
	if alTruthy(wFallP) {
		return st1
	} else {
		return xaBeX64Emit([]any{7, wlbl}, st1)
	}
}

func xaBeX64EmitCallRt(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	rtName := xaAirVCalleeName(args)
	cargs := alTail(args)
	varP := xaBeX64RtVariadicP(rtName)
	st0 := func() any { if (xaListLen(dsts) > 1) { return xaBeX64Emit([]any{150, 224, 0}, st) }; return st }()
	if (alEqual(rtName, "rt_w1d_in_nursery") && (xaListLen(cargs) == 1) && (xaListLen(dsts) == 1)) {
		return xaBeX64EmitInNursery(alHead(dsts), alHead(cargs), locMap, vmap, fr, dataMap, st0)
	} else if (alEqual(rtName, "rt_w1d_vec_writable") && (xaListLen(cargs) == 1) && (xaListLen(dsts) == 1)) {
		return xaBeX64EmitVecWritable(alHead(dsts), alHead(cargs), locMap, vmap, fr, dataMap, st0)
	} else if (alEqual(rtName, "rt_w1d_hash_seed") && (cargs == nil) && (xaListLen(dsts) == 1)) {
		dloc := xaBeX64VregLoc(xaAirVDstName(alHead(dsts)), locMap, vmap, fr)
		dg := xaBeX64OpGprId(dloc)
		if (dg >= 0) {
			return xaBeX64Emit([]any{16, dg, "rt_hash_seed"}, st0)
		} else {
			__th_1 := st0
			__th_2 := xaBeX64Emit([]any{16, 11, "rt_hash_seed"}, __th_1)
			return xaBeX64StoreGpr(dloc, 11, __th_2)
		}
	} else if alTruthy(varP) {
		argc := xaListLen(cargs)
		st1 := xaBeX64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, st0)
		__th_1 := func() any {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{4, 7, argc}, __th_1)
			__th_3 := xaBeX64Emit(
				func() any { if (argc == 0) { return []any{4, 6, 0} }; return []any{14, 6, 5, xaBeX64StageArgvOff(fr, argc)} }(),
				__th_2,
			)
			return xaBeX64Emit([]any{9, rtName}, __th_3)
		}()
		__th_2 := xaBeX64ScrubStageSlots(argc, fr, __th_1)
		return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, __th_2)
	} else {
		st1 := func() any {
			__th_1 := st0
			__th_2 := xaBeX64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			return xaBeX64Emit([]any{9, rtName}, __th_2)
		}()
		return xaBeX64EmitRecvResults(dsts, locMap, vmap, fr, st1)
	}
}

// Count GPR and FP arguments for C-ABI call.ext / call.ext.raw, returning (cons ngpr nfp).
func xaBeX64CountCArgs(cargs any, valtbl any, ng any, nf any) any {
	if (cargs == nil) {
		return alCons(ng, nf)
	} else {
		oty := xaAirVOpType(alHead(cargs), valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "i64" }; return oty }()))
		if alEq(rk, alSym("fp")) {
			return xaBeX64CountCArgs(alTail(cargs), valtbl, ng, alWrap((nf + 1)))
		} else {
			return xaBeX64CountCArgs(alTail(cargs), valtbl, alWrap((ng + 1)), nf)
		}
	}
}

// Store the single raw C-ABI return value (rax or xmm0) into optional destination without touching gs:.
func xaBeX64EmitRecvCRet(dsts any, locMap any, vmap any, fr any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		d0 := alHead(dsts)
		dty := xaAirVDstType(d0)
		xloc := xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)
		if (alEqual(dty, "f64") || alEqual(dty, "f32")) {
			return xaBeX64StoreXmm(xloc, 0, fr, st)
		} else {
			return xaBeX64StoreGpr(xloc, 0, st)
		}
	}
}

// Classify outbound C-ABI arguments for x86-64 (SysV or Win64) into (idx class slot size) records.
func xaBeX64ClassifyCArgsLoop(cargs any, valtbl any, win64P any, idx any, gi any, fi any, so any, acc any) any {
	if (cargs == nil) {
		return alCons(reverse(acc), []any{gi, fi, so})
	} else {
		op := alHead(cargs)
		oty := xaAirVOpType(op, valtbl)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (oty == nil) { return "i64" }; return oty }()))
		isFp := alEq(rk, alSym("fp"))
		if alTruthy(win64P) {
			if (idx < 4) {
				return xaBeX64ClassifyCArgsLoop(
					alTail(cargs),
					valtbl,
					true,
					alWrap((idx + 1)),
					func() any { if alTruthy(isFp) { return gi }; return alWrap((gi + 1)) }(),
					func() any { if alTruthy(isFp) { return alWrap((fi + 1)) }; return fi }(),
					so,
					alCons([]any{idx, func() any { if alTruthy(isFp) { return "fpr" }; return "gpr" }(), idx, 8, op, isFp}, acc),
				)
			} else {
				return xaBeX64ClassifyCArgsLoop(
					alTail(cargs),
					valtbl,
					true,
					alWrap((idx + 1)),
					gi,
					fi,
					alWrap((so + 8)),
					alCons([]any{idx, "stack", so, 8, op, isFp}, acc),
				)
			}
		} else if alTruthy(isFp) {
			if (fi < 8) {
				return xaBeX64ClassifyCArgsLoop(
					alTail(cargs),
					valtbl,
					nil,
					alWrap((idx + 1)),
					gi,
					alWrap((fi + 1)),
					so,
					alCons([]any{idx, "fpr", fi, 8, op, true}, acc),
				)
			} else {
				return xaBeX64ClassifyCArgsLoop(
					alTail(cargs),
					valtbl,
					nil,
					alWrap((idx + 1)),
					gi,
					fi,
					alWrap((so + 8)),
					alCons([]any{idx, "stack", so, 8, op, true}, acc),
				)
			}
		} else if (gi < 6) {
			return xaBeX64ClassifyCArgsLoop(
				alTail(cargs),
				valtbl,
				nil,
				alWrap((idx + 1)),
				alWrap((gi + 1)),
				fi,
				so,
				alCons([]any{idx, "gpr", gi, 8, op, nil}, acc),
			)
		} else {
			return xaBeX64ClassifyCArgsLoop(
				alTail(cargs),
				valtbl,
				nil,
				alWrap((idx + 1)),
				gi,
				fi,
				alWrap((so + 8)),
				alCons([]any{idx, "stack", so, 8, op, nil}, acc),
			)
		}
	}
}

// Map x86-64 C-ABI GPR slot index to register name for SysV (rdi..r9) or Win64 (rcx,rdx,r8,r9).
func xaBeX64CGprName(slot any, win64P any) any {
	if alTruthy(win64P) {
		__xar_case_k := slot
		switch __xar_case_k {
		case 0:
			return "rcx"
		case 1:
			return "rdx"
		case 2:
			return "r8"
		default:
			return "r9"
		}
	} else {
		__xar_case_k := slot
		switch __xar_case_k {
		case 0:
			return "rdi"
		case 1:
			return "rsi"
		case 2:
			return "rdx"
		case 3:
			return "rcx"
		case 4:
			return "r8"
		default:
			return "r9"
		}
	}
}

// Map Win64 GPR slot index 0..3 to hardware register number (rcx=1, rdx=2, r8=8, r9=9).
func xaBeX64Win64GprId(slot any) any {
	__xar_case_k := slot
	switch __xar_case_k {
	case 0:
		return 1
	case 1:
		return 2
	case 2:
		return 8
	default:
		return 9
	}
}

// Map FPR slot index 0..7 to XMM register name ("xmm0".."xmm7").
func xaBeX64CFprName(slot any) any {
	__xar_case_k := slot
	switch __xar_case_k {
	case 0:
		return "xmm0"
	case 1:
		return "xmm1"
	case 2:
		return "xmm2"
	case 3:
		return "xmm3"
	case 4:
		return "xmm4"
	case 5:
		return "xmm5"
	case 6:
		return "xmm6"
	default:
		return "xmm7"
	}
}

// Store all stack-classified C-ABI arguments into [rsp + shadow-bytes + stack-off] before reg parcopy.
func xaBeX64StoreCStackArgs(items any, shadowBytes any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (items == nil) {
		return st
	} else {
		it := alHead(items)
		cls := nth(1, it)
		slot := nth(2, it)
		op := nth(4, it)
		isFp := nth(5, it)
		if (!(alEqual(cls, "stack"))) {
			return xaBeX64StoreCStackArgs(alTail(items), shadowBytes, locMap, vmap, fr, dataMap, st)
		} else {
			dstOff := alWrap((shadowBytes + slot))
			st2 := func() any {
				if alTruthy(isFp) {
					if alEq(xaAirVOpTag(op), alSym("var")) {
						xloc := xaBeX64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)
						if (pairp(xloc) && alEq(alHead(xloc), alSym("xmm"))) {
							return xaBeX64Emit([]any{96, 4, dstOff, alTail(xloc)}, st)
						} else {
							s1 := xaBeX64Emit([]any{2, 11, 5, alTail(xloc)}, st)
							return xaBeX64Emit([]any{3, 4, dstOff, 11}, s1)
						}
					} else {
						s1 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, nil, dataMap, st)
						return xaBeX64Emit([]any{3, 4, dstOff, 11}, s1)
					}
				} else {
					s1 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, nil, dataMap, st)
					return xaBeX64Emit([]any{3, 4, dstOff, 11}, s1)
				}
			}()
			return xaBeX64StoreCStackArgs(alTail(items), shadowBytes, locMap, vmap, fr, dataMap, st2)
		}
	}
}

// Split register-classified C-ABI args into parallel-copy pairs and immediate loads.
func xaBeX64SplitCRegArgs(items any, win64P any, vmap any, locMap any, regPairs any, immRegs any) any {
	if (items == nil) {
		return alCons(reverse(regPairs), reverse(immRegs))
	} else {
		it := alHead(items)
		cls := nth(1, it)
		slot := nth(2, it)
		op := nth(4, it)
		if alEqual(cls, "stack") {
			return xaBeX64SplitCRegArgs(alTail(items), win64P, vmap, locMap, regPairs, immRegs)
		} else {
			dname := func() any { if alEqual(cls, "fpr") { return xaBeX64CFprName(slot) }; return xaBeX64CGprName(slot, win64P) }()
			if alEq(xaAirVOpTag(op), alSym("var")) {
				srcLoc := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeX64SplitCRegArgs(
					alTail(items),
					win64P,
					vmap,
					locMap,
					alCons(alCons(dname, srcLoc), regPairs),
					immRegs,
				)
			} else {
				return xaBeX64SplitCRegArgs(
					alTail(items),
					win64P,
					vmap,
					locMap,
					regPairs,
					alCons(alCons(dname, op), immRegs),
				)
			}
		}
	}
}

// Duplicate Win64 variadic float arguments in slots 0..3 into their matching GPR (rcx/rdx/r8/r9).
func xaBeX64Win64DupVarFloats(items any, nfixed any, st any) any {
	if (items == nil) {
		return st
	} else {
		it := alHead(items)
		idx := nth(0, it)
		cls := nth(1, it)
		slot := nth(2, it)
		if ((nfixed > 0) && (idx >= nfixed) && alEqual(cls, "fpr") && (slot < 4)) {
			return xaBeX64Win64DupVarFloats(
				alTail(items),
				nfixed,
				xaBeX64Emit([]any{80, xaBeX64Win64GprId(slot), slot}, st),
			)
		} else {
			return xaBeX64Win64DupVarFloats(alTail(items), nfixed, st)
		}
	}
}

// Emit register C-ABI argument setup (parcopy + immediates + Win64 variadic float duplication).
func xaBeX64EmitCRegArgs(items any, win64P any, nfixed any, locMap any, vmap any, fr any, dataMap any, st any) any {
	sp := xaBeX64SplitCRegArgs(items, win64P, vmap, locMap, nil, nil)
	regPairs := alHead(sp)
	immRegs := alTail(sp)
	movs := func() any { if (regPairs == nil) { return nil }; return xaBeX64ResolveParcopyFr(regPairs, fr) }()
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("C-ABI call parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st
		__th_2 := xaBeX64EmitParcopyMovs(movs, fr, __th_1)
		__th_3 := xaBeX64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
		return xaBeX64Win64DupVarFloats(items, nfixed, __th_3)
	}
}

// Lower call.ext.raw for target descriptor td (SysV 0..16 args or Win64 0..16 args with 32B shadow space).
func xaBeX64EmitCallExtRawTd(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, td any, st any) any {
	cName := xaAirVCalleeName(args)
	nfixed := xaAirVOpArg1(nth(1, args))
	cargs := alTail(alTail(args))
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	clsR := xaBeX64ClassifyCArgsLoop(cargs, valtbl, win64P, 0, 0, 0, 0, nil)
	items := alHead(clsR)
	meta := alTail(clsR)
	ng := nth(0, meta)
	nf := nth(1, meta)
	spillBytes := nth(2, meta)
	if (xaListLen(cargs) > 16) {
		panic(alCat("x64 call.ext.raw exceeds 16-parameter FFI v2 limit: ", cName))
	} else if ((!alTruthy(win64P)) && (spillBytes == 0)) {
		st1 := xaBeX64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, st)
		__th_1 := func() any { if (nfixed > 0) { return xaBeX64Emit([]any{4, 0, nf}, st1) }; return st1 }()
		__th_2 := xaBeX64Emit([]any{9, cName}, __th_1)
		return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, __th_2)
	} else {
		shadowBytes := func() any { if alTruthy(win64P) { return 32 }; return 0 }()
		rawTot := alWrap((shadowBytes + spillBytes))
		tot := func() any { if ((rawTot & 15) == 0) { return rawTot }; return alWrap((rawTot + 8)) }()
		st1 := func() any { if (tot > 0) { return xaBeX64Emit([]any{12, 4, tot}, st) }; return st }()
		st2 := xaBeX64StoreCStackArgs(items, shadowBytes, locMap, vmap, fr, dataMap, st1)
		st3 := xaBeX64EmitCRegArgs(items, win64P, nfixed, locMap, vmap, fr, dataMap, st2)
		st4 := func() any { if ((!alTruthy(win64P)) && (nfixed > 0)) { return xaBeX64Emit([]any{4, 0, nf}, st3) }; return st3 }()
		st5 := xaBeX64Emit([]any{9, cName}, st4)
		st6 := func() any { if (tot > 0) { return xaBeX64Emit([]any{11, 4, tot}, st5) }; return st5 }()
		return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6)
	}
}

// Lower call.ext.raw: pure SysV C-ABI call with zero gs:, hp/hl, or TC[70056] access.
func xaBeX64EmitCallExtRaw(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	return xaBeX64EmitCallExtRawTd(dsts, args, locMap, vmap, fr, valtbl, dataMap, nil, st)
}

// Emit pre-call host gs: swap for SysV call.ext (saving Alien TC at [rsp+fp-off+16] and skipping when host gs is 0
// under standalone --out-obj via [rsp+fp-off+24]); uses wrgsbase when available or clobber-safe arch_prctl otherwise.
// local
func xaBeX64EmitExtGsPre(fpOff any, zeroSkipP any, lpre any, lcall any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64Emit([]any{70, 11, 0}, __th_1)
	__th_3 := xaBeX64Emit([]any{3, 4, alWrap((fpOff + 16)), 11}, __th_2)
	__th_4 := xaBeX64Emit([]any{70, 10, 70032}, __th_3)
	__th_5 := xaBeX64EmitIf(zeroSkipP, []any{3, 4, alWrap((fpOff + 24)), 10}, __th_4)
	__th_6 := xaBeX64EmitIf(zeroSkipP, []any{28, 10, 10}, __th_5)
	__th_7 := xaBeX64EmitIf(zeroSkipP, []any{5, "e", lcall}, __th_6)
	__th_8 := xaBeX64Emit([]any{16, 11, "rt_has_fsgsbase"}, __th_7)
	__th_9 := xaBeX64Emit([]any{10, 11, 0}, __th_8)
	__th_10 := xaBeX64Emit([]any{5, "e", lpre}, __th_9)
	__th_11 := xaBeX64Emit([]any{178, 10}, __th_10)
	__th_12 := xaBeX64Emit([]any{7, lcall}, __th_11)
	__th_13 := xaBeX64Emit([]any{0, lpre}, __th_12)
	__th_14 := xaBeX64Emit([]any{18, 7}, __th_13)
	__th_15 := xaBeX64Emit([]any{18, 6}, __th_14)
	__th_16 := xaBeX64Emit([]any{18, 1}, __th_15)
	__th_17 := xaBeX64Emit([]any{18, 2}, __th_16)
	__th_18 := xaBeX64Emit([]any{4, 0, 158}, __th_17)
	__th_19 := xaBeX64Emit([]any{4, 7, 4097}, __th_18)
	__th_20 := xaBeX64Emit([]any{1, 6, 10}, __th_19)
	__th_21 := xaBeX64Emit([]any{53}, __th_20)
	__th_22 := xaBeX64Emit([]any{19, 2}, __th_21)
	__th_23 := xaBeX64Emit([]any{19, 1}, __th_22)
	__th_24 := xaBeX64Emit([]any{19, 6}, __th_23)
	__th_25 := xaBeX64Emit([]any{19, 7}, __th_24)
	return xaBeX64Emit([]any{0, lcall}, __th_25)
}

// Emit post-call Alien gs: restore from [rsp+fp-off+16] (skipping when [rsp+fp-off+24] is 0 under standalone --out-obj),
// preserving return rax and xmm0 across wrgsbase or arch_prctl.
// local
func xaBeX64EmitExtGsPost(fpOff any, zeroSkipP any, lpost any, ldone any, st any) any {
	__th_1 := st
	__th_2 := xaBeX64EmitIf(zeroSkipP, []any{2, 10, 4, alWrap((fpOff + 24))}, __th_1)
	__th_3 := xaBeX64EmitIf(zeroSkipP, []any{28, 10, 10}, __th_2)
	__th_4 := xaBeX64EmitIf(zeroSkipP, []any{5, "e", ldone}, __th_3)
	__th_5 := xaBeX64Emit([]any{2, 10, 4, alWrap((fpOff + 16))}, __th_4)
	__th_6 := xaBeX64Emit([]any{16, 11, "rt_has_fsgsbase"}, __th_5)
	__th_7 := xaBeX64Emit([]any{10, 11, 0}, __th_6)
	__th_8 := xaBeX64Emit([]any{5, "e", lpost}, __th_7)
	__th_9 := xaBeX64Emit([]any{178, 10}, __th_8)
	__th_10 := xaBeX64Emit([]any{7, ldone}, __th_9)
	__th_11 := xaBeX64Emit([]any{0, lpost}, __th_10)
	__th_12 := xaBeX64Emit([]any{3, 4, alWrap((fpOff + 24)), 0}, __th_11)
	__th_13 := xaBeX64Emit([]any{4, 0, 158}, __th_12)
	__th_14 := xaBeX64Emit([]any{4, 7, 4097}, __th_13)
	__th_15 := xaBeX64Emit([]any{1, 6, 10}, __th_14)
	__th_16 := xaBeX64Emit([]any{53}, __th_15)
	__th_17 := xaBeX64Emit([]any{2, 0, 4, alWrap((fpOff + 24))}, __th_16)
	return xaBeX64Emit([]any{0, ldone}, __th_17)
}

// Lower call.ext for target descriptor td: combined 16B frame (shadow + stack args + FP-segment node),
// bypassing gs: save/restore under tc-r15 (Win64 and Android x86-64). Standalone --out-obj SysV skips both swaps
// while the startup host gs: (TC[70032]) is 0 and swaps whenever it is non-zero, matching xa-be-x64-emit-call-ext.
func xaBeX64EmitCallExtTd(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, td any, st any) any {
	cName := xaAirVCalleeName(args)
	nfixed := xaAirVOpArg1(nth(1, args))
	cargs := alTail(alTail(args))
	win64P := alAnd((!(td == nil)), func() any { return xaTgtWin64AbiP(td) })
	tcR15P := alAnd((!(td == nil)), func() any { return xaTgtTcR15P(td) })
	clsR := xaBeX64ClassifyCArgsLoop(cargs, valtbl, win64P, 0, 0, 0, 0, nil)
	items := alHead(clsR)
	meta := alTail(clsR)
	nf := nth(1, meta)
	spillBytes := nth(2, meta)
	cmod := nth(2, st)
	libP := alAnd((!(cmod == nil)), func() any { return xaCmodLibModeP(cmod) })
	outObjP := alAnd((!(cmod == nil)), func() any { return xaCmodOutObjP(cmod) })
	swapGsP := alAnd(alOr(libP, func() any { return outObjP }), func() any { return (!alTruthy(tcR15P)) })
	zeroSkipP := alAnd(swapGsP, func() any { return (!alTruthy(libP)) })
	if (xaListLen(cargs) > 16) {
		panic(alCat("x64 call.ext exceeds 16-parameter FFI v2 limit: ", cName))
	} else if ((!alTruthy(win64P)) && (!alTruthy(tcR15P)) && (spillBytes == 0)) {
		return xaBeX64EmitCallExt(dsts, args, locMap, vmap, fr, valtbl, dataMap, st)
	} else {
		shadowBytes := func() any { if alTruthy(win64P) { return 32 }; return 0 }()
		fpOff := alWrap((shadowBytes + spillBytes))
		fpSegBytes := func() any { if alTruthy(swapGsP) { return 32 }; return 16 }()
		rawTot := alWrap((fpOff + fpSegBytes))
		tot := func() any { if ((rawTot & 15) == 0) { return rawTot }; return alWrap((rawTot + 8)) }()
		st1 := xaBeX64Emit([]any{12, 4, tot}, st)
		st2 := xaBeX64StoreCStackArgs(items, shadowBytes, locMap, vmap, fr, dataMap, st1)
		st3 := xaBeX64EmitCRegArgs(items, win64P, nfixed, locMap, vmap, fr, dataMap, st2)
		if alTruthy(swapGsP) {
			lpreR := xaBeX64NewLbl(".Lext_prctl_pre_", st3)
			lpre := alHead(lpreR)
			lcallR := xaBeX64NewLbl(".Lext_call_", alTail(lpreR))
			lcall := alHead(lcallR)
			lpostR := xaBeX64NewLbl(".Lext_prctl_post_", alTail(lcallR))
			lpost := alHead(lpostR)
			ldoneR := xaBeX64NewLbl(".Lext_done_", alTail(lpostR))
			ldone := alHead(ldoneR)
			st4 := func() any {
				__th_1 := alTail(ldoneR)
				__th_2 := xaBeX64Emit([]any{70, 11, 70056}, __th_1)
				__th_3 := xaBeX64Emit([]any{3, 4, fpOff, 11}, __th_2)
				__th_4 := xaBeX64Emit([]any{3, 4, alWrap((fpOff + 8)), 5}, __th_3)
				__th_5 := xaBeX64Emit([]any{14, 11, 4, fpOff}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 11}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70016, 12}, __th_6)
				__th_8 := xaBeX64Emit([]any{71, 70024, 13}, __th_7)
				return xaBeX64EmitExtGsPre(fpOff, zeroSkipP, lpre, lcall, __th_8)
			}()
			st5 := func() any { if (nfixed > 0) { return xaBeX64Emit([]any{4, 0, nf}, st4) }; return st4 }()
			st6 := func() any {
				__th_1 := st5
				__th_2 := xaBeX64Emit([]any{9, cName}, __th_1)
				__th_3 := xaBeX64EmitExtGsPost(fpOff, zeroSkipP, lpost, ldone, __th_2)
				__th_4 := xaBeX64Emit([]any{70, 12, 70016}, __th_3)
				__th_5 := xaBeX64Emit([]any{70, 13, 70024}, __th_4)
				__th_6 := xaBeX64Emit([]any{2, 11, 4, fpOff}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70056, 11}, __th_6)
				return xaBeX64Emit([]any{11, 4, tot}, __th_7)
			}()
			return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6)
		} else {
			st4 := func() any {
				__th_1 := st3
				__th_2 := xaBeX64Emit([]any{70, 11, 70056}, __th_1)
				__th_3 := xaBeX64Emit([]any{3, 4, fpOff, 11}, __th_2)
				__th_4 := xaBeX64Emit([]any{3, 4, alWrap((fpOff + 8)), 5}, __th_3)
				__th_5 := xaBeX64Emit([]any{14, 11, 4, fpOff}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 11}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70016, 12}, __th_6)
				return xaBeX64Emit([]any{71, 70024, 13}, __th_7)
			}()
			st5 := func() any { if ((!alTruthy(win64P)) && (nfixed > 0)) { return xaBeX64Emit([]any{4, 0, nf}, st4) }; return st4 }()
			st6 := func() any {
				__th_1 := st5
				__th_2 := xaBeX64Emit([]any{9, cName}, __th_1)
				__th_3 := xaBeX64Emit([]any{70, 12, 70016}, __th_2)
				__th_4 := xaBeX64Emit([]any{70, 13, 70024}, __th_3)
				__th_5 := xaBeX64Emit([]any{2, 11, 4, fpOff}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 11}, __th_5)
				return xaBeX64Emit([]any{11, 4, tot}, __th_6)
			}()
			return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st6)
		}
	}
}

// Lower call.ext: flush hp/hl, chain FP-segment node on stack into TC[70056], swap host gs: in --out-obj/--lib mode,
// call external C symbol with SysV 16B alignment, then restore gs:, hp/hl, and TC[70056]. A standalone --out-obj
// skips both swaps while the host gs saved at startup (TC[70032]) is 0, the glibc default: C code that never set gs
// does not read it, and the two wrgsbase (or arch_prctl syscalls) would otherwise cost every call 35 to 500 ns.
func xaBeX64EmitCallExt(dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, st any) any {
	cName := xaAirVCalleeName(args)
	nfixed := xaAirVOpArg1(nth(1, args))
	cargs := alTail(alTail(args))
	cnts := xaBeX64CountCArgs(cargs, valtbl, 0, 0)
	ng := alHead(cnts)
	nf := alTail(cnts)
	cmod := nth(2, st)
	libP := alAnd((!(cmod == nil)), func() any { return xaCmodLibModeP(cmod) })
	swapGsP := alOr(
		libP,
		func() any {
			return alAnd((!(cmod == nil)), func() any { return xaCmodOutObjP(cmod) })
		},
	)
	zeroSkipP := alAnd(swapGsP, func() any { return (!alTruthy(libP)) })
	if ((ng > 6) || (nf > 8)) {
		panic(alCat("x64 call.ext exceeds v1 register-only C-ABI limit (max 6 GPR, 8 FPR): ", cName))
	} else {
		st1 := xaBeX64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, st)
		if alTruthy(swapGsP) {
			lpreR := xaBeX64NewLbl(".Lext_prctl_pre_", st1)
			lpre := alHead(lpreR)
			lcallR := xaBeX64NewLbl(".Lext_call_", alTail(lpreR))
			lcall := alHead(lcallR)
			lpostR := xaBeX64NewLbl(".Lext_prctl_post_", alTail(lcallR))
			lpost := alHead(lpostR)
			ldoneR := xaBeX64NewLbl(".Lext_done_", alTail(lpostR))
			ldone := alHead(ldoneR)
			st2 := func() any {
				__th_1 := alTail(ldoneR)
				__th_2 := xaBeX64Emit([]any{12, 4, 32}, __th_1)
				__th_3 := xaBeX64Emit([]any{70, 11, 70056}, __th_2)
				__th_4 := xaBeX64Emit([]any{3, 4, 0, 11}, __th_3)
				__th_5 := xaBeX64Emit([]any{3, 4, 8, 5}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 4}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70016, 12}, __th_6)
				__th_8 := xaBeX64Emit([]any{71, 70024, 13}, __th_7)
				return xaBeX64EmitExtGsPre(0, zeroSkipP, lpre, lcall, __th_8)
			}()
			st3 := func() any { if (nfixed > 0) { return xaBeX64Emit([]any{4, 0, nf}, st2) }; return st2 }()
			st4 := func() any {
				__th_1 := st3
				__th_2 := xaBeX64Emit([]any{9, cName}, __th_1)
				__th_3 := xaBeX64EmitExtGsPost(0, zeroSkipP, lpost, ldone, __th_2)
				__th_4 := xaBeX64Emit([]any{70, 12, 70016}, __th_3)
				__th_5 := xaBeX64Emit([]any{70, 13, 70024}, __th_4)
				__th_6 := xaBeX64Emit([]any{2, 11, 4, 0}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70056, 11}, __th_6)
				return xaBeX64Emit([]any{11, 4, 32}, __th_7)
			}()
			return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st4)
		} else {
			st2 := func() any {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{12, 4, 16}, __th_1)
				__th_3 := xaBeX64Emit([]any{70, 11, 70056}, __th_2)
				__th_4 := xaBeX64Emit([]any{3, 4, 0, 11}, __th_3)
				__th_5 := xaBeX64Emit([]any{3, 4, 8, 5}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 4}, __th_5)
				__th_7 := xaBeX64Emit([]any{71, 70016, 12}, __th_6)
				return xaBeX64Emit([]any{71, 70024, 13}, __th_7)
			}()
			st3 := func() any { if (nfixed > 0) { return xaBeX64Emit([]any{4, 0, nf}, st2) }; return st2 }()
			st4 := func() any {
				__th_1 := st3
				__th_2 := xaBeX64Emit([]any{9, cName}, __th_1)
				__th_3 := xaBeX64Emit([]any{70, 12, 70016}, __th_2)
				__th_4 := xaBeX64Emit([]any{70, 13, 70024}, __th_3)
				__th_5 := xaBeX64Emit([]any{2, 11, 4, 0}, __th_4)
				__th_6 := xaBeX64Emit([]any{71, 70056, 11}, __th_5)
				return xaBeX64Emit([]any{11, 4, 16}, __th_6)
			}()
			return xaBeX64EmitRecvCRet(dsts, locMap, vmap, fr, st4)
		}
	}
}

// `l.fmin` / `l.fmax` (exact `(a < b) ? a : b` / `(a > b) ? a : b`, the branchless f64 select the AIR-L pass
// xa-air-opt-l-fminmax-fn fuses) as scalar `minsd` / `maxsd` (MIR 184 / 185) with `a` in the destination: SSE2
// returns the second operand on NaN and on equal (signed-zero) operands, which is that select bit-for-bit. Not
// commutative, so a `b` living in the destination register goes through a temp (xa-be-x64-emit-xmm-binop-ex).
func xaBeX64EmitFminmax(opstr any, d0Xloc any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeX64EmitXmmBinopEx(
		func() any { if alEqual(opstr, "l.fmin") { return 184 }; return 185 }(),
		d0Xloc,
		nth(0, args),
		nth(1, args),
		locMap,
		vmap,
		fr,
		dataMap,
		st,
		"f64",
		nil,
		nil,
	)
}

