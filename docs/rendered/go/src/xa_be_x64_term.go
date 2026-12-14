// [Alien pure view (go) | 132 fns, 0 structs | 0 effectful]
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

// Collect (dst-param-loc . src-arg-loc) parallel-copy pairs for variable arguments on a block edge; 32-byte vector
// params move as "ymmN" register pairs (all 256 bits), never through 16-byte slots.
func xaBeX64BrefVarPairs(bparams any, argOps any, vmap any, locMap any, vrepM any, acc any) any {
	if ((bparams == nil) || (argOps == nil)) {
		return reverse(acc)
	} else {
		p := alHead(bparams)
		aop := alHead(argOps)
		dvid := func() any { if alEq(xaAirVOpTag(aop), alSym("var")) { return xaAirRaVmapGet(vmap, xaAirVParamName(p)) }; return nil }()
		svid := func() any { if (dvid == nil) { return nil }; return xaAirRaVmapGet(vmap, xaAirVOpArg1(aop)) }()
		dloc := func() any { if (svid == nil) { return nil }; return alGet(locMap, dvid) }()
		sloc := func() any { if (dloc == nil) { return nil }; return alGet(locMap, svid) }()
		acc1 := func() any {
			if (sloc == nil) {
				return acc
			} else if (xaBeX64VBytes(xaAirVParamType(p)) > 16) {
				return alCons(alCons(xaBeX64YmmLoc(dloc), xaBeX64YmmLoc(sloc)), acc)
			} else {
				return alCons(alCons(xaAirRaParcopyTagLoc(dvid, dloc, vrepM), xaAirRaParcopyTagLoc(svid, sloc, vrepM)), acc)
			}
		}()
		return xaBeX64BrefVarPairs(alTail(bparams), alTail(argOps), vmap, locMap, vrepM, acc1)
	}
}

// Whether any edge-copy pair moves a 256-bit "ymmN" register location.
func xaBeX64PairsHaveYmmP(pairs any) any {
	if (pairs == nil) {
		return nil
	} else if ((xaBeX64YmmId(alHead(alHead(pairs))) >= 0) || (xaBeX64YmmId(alTail(alHead(pairs))) >= 0)) {
		return true
	} else {
		return xaBeX64PairsHaveYmmP(alTail(pairs))
	}
}

// Rename every "xmmN" register location of an edge holding a 256-bit copy to "ymmN" so parallel-copy moves all 256 bits.
func xaBeX64PairsWiden(pairs any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		d := alHead(p)
		s := alTail(p)
		d1 := func() any { if (xaBeX64XmmId(d) >= 0) { return alCat("ymm", alStr(xaBeX64XmmId(d))) }; return d }()
		s1 := func() any { if (xaBeX64XmmId(s) >= 0) { return alCat("ymm", alStr(xaBeX64XmmId(s))) }; return s }()
		return xaBeX64PairsWiden(alTail(pairs), alCons(alCons(d1, s1), acc))
	}
}

// Resolve SSA block-argument variable transfers on an outgoing edge into a cycle-free move list
// (fast-pathing 0/1-move non-SIMD edges to skip YMM widening and full parallel-copy cycle resolution).
func xaBeX64BrefEdgeMovs(bref any, airFn any, ctx any) any {
	bargs := xaAirVOpArg2(bref)
	if (bargs == nil) {
		return nil
	} else {
		fr := alAt(ctx, 4)
		dblk := xaAirVBlkAt(xaAirFnBlocks(airFn), alGet(alAt(ctx, 7), xaAirVOpArg1(bref)))
		pairs0 := xaBeX64BrefVarPairs(
			xaAirBlkParams(dblk),
			bargs,
			alAt(ctx, 3),
			alAt(ctx, 2),
			xaBeX64FrVrepM(fr),
			nil,
		)
		if (pairs0 == nil) {
			return nil
		} else {
			pairs := func() any { if (alTruthy(xaBeX64FrHasSimd(fr)) && alTruthy(xaBeX64PairsHaveYmmP(pairs0))) { return xaBeX64PairsWiden(pairs0, nil) }; return pairs0 }()
			if (alTail(pairs) == nil) {
				d := alHead(alHead(pairs))
				s := alTail(alHead(pairs))
				if alEqual(d, s) {
					return nil
				} else {
					return []any{[]any{alSym("mov"), d, s}}
				}
			} else {
				movs := xaBeX64ResolveParcopyFr(pairs, fr)
				if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
					panic(alCat("Edge parcopy error: ", nth(1, movs)))
				} else {
					return movs
				}
			}
		}
	}
}

// Materialize constant block arguments into their target block-parameter locations on an outgoing edge.
func xaBeX64ConstEdgeArgs(bparams any, argOps any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if ((bparams == nil) || (argOps == nil)) {
		return st
	} else {
		p := alHead(bparams)
		aop := alHead(argOps)
		return xaBeX64ConstEdgeArgs(
			alTail(bparams),
			alTail(argOps),
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				if alEq(xaAirVOpTag(aop), alSym("var")) {
					return st
				} else {
					return xaBeX64MoveOpToXloc(
						xaBeX64VregLoc(xaAirVParamName(p), locMap, vmap, fr),
						aop,
						locMap,
						vmap,
						fr,
						xaAirVTypeIsP(xaAirVParamType(p), "val"),
						dataMap,
						st,
					)
				}
			}(),
		)
	}
}

// Return true if a block reference passes any non-variable (constant) edge argument.
func xaBeX64EdgeHasConstP(argOps any) any {
	if (argOps == nil) {
		return nil
	} else if (!(alEq(xaAirVOpTag(alHead(argOps)), alSym("var")))) {
		return true
	} else {
		return xaBeX64EdgeHasConstP(alTail(argOps))
	}
}

// Check whether branching to a block reference requires emitting any variable/constant edge copies or loop-header GC scrubs.
func xaBeX64BrefHasCopiesP(bref any, airFn any, ctx any) any {
	bargs := xaAirVOpArg2(bref)
	return alOr(
		alAnd(
			(!(bargs == nil)),
			func() any {
				return alOr(
					xaBeX64EdgeHasConstP(bargs),
					func() any {
						return pairp(xaBeX64BrefEdgeMovs(bref, airFn, ctx))
					},
				)
			},
		),
		func() any {
			return pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx))
		},
	)
}

// Emit pre-resolved variable parcopy moves, constant argument materializations, and loop-header dead GC-slot scrubs.
func xaBeX64EmitEdgeCopiesMovs(movs any, bref any, airFn any, ctx any, st any) any {
	bargs := xaAirVOpArg2(bref)
	slocs := xaBeX64BackedgeScrubLocs(bref, airFn, ctx)
	fr := alAt(ctx, 4)
	st1 := func() any { if (movs == nil) { return st }; return xaBeX64EmitParcopyMovs(movs, fr, st) }()
	st2 := func() any {
		if (bargs == nil) {
			return st1
		} else {
			dblk := xaAirVBlkAt(xaAirFnBlocks(airFn), alGet(alAt(ctx, 7), xaAirVOpArg1(bref)))
			return xaBeX64ConstEdgeArgs(
				xaAirBlkParams(dblk),
				bargs,
				alAt(ctx, 2),
				alAt(ctx, 3),
				fr,
				alAt(ctx, 1),
				st1,
			)
		}
	}()
	if (slocs == nil) {
		return st2
	} else {
		return xaBeX64EmitScrubList(slocs, fr, st2)
	}
}

// Resolve and emit all variable/constant SSA block-argument transfers and loop-header GC scrubs for one CFG edge.
func xaBeX64EmitEdgeCopies(srcBid any, bref any, airFn any, ctx any, st any) any {
	return xaBeX64EmitEdgeCopiesMovs(xaBeX64BrefEdgeMovs(bref, airFn, ctx), bref, airFn, ctx, st)
}

// Emit edge copies for a block reference and jump to its label unless it falls through to next-bid.
func xaBeX64EmitJumpToBref(srcBid any, bref0 any, nextBid any, airFn any, ctx any, st any) any {
	bjoinM := alAt(ctx, 9)
	bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeX64ResolveBref(bref0, bjoinM, 6) }()
	dstBid := alGet(alAt(ctx, 7), xaAirVOpArg1(bref))
	st1 := xaBeX64EmitEdgeCopies(srcBid, bref, airFn, ctx, st)
	if ((!(nextBid == nil)) && (dstBid == nextBid)) {
		return st1
	} else {
		return xaBeX64Emit([]any{7, xaBeX64BlockLabel(alAt(ctx, 6), dstBid)}, st1)
	}
}

// Materialize immediate arguments (with per-item boxing and f32/f64 typing) into target GPR/XMM regs.
func xaBeX64LoadImmTypedArgs(items any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (items == nil) {
		return st
	} else {
		it := alHead(items)
		rname := nth(0, it)
		op := nth(1, it)
		boxP := nth(2, it)
		ety := nth(3, it)
		gid := xaBeX64GprId(rname)
		if (gid >= 0) {
			return xaBeX64LoadImmTypedArgs(
				alTail(items),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeX64LoadConstReg(op, gid, boxP, dataMap, st),
			)
		} else {
			xid := xaBeX64XmmId(rname)
			return xaBeX64LoadImmTypedArgs(
				alTail(items),
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeX64LoadOpXmmTyped(op, ety, xid, locMap, vmap, fr, dataMap, st),
			)
		}
	}
}

// Split `ret` operands into GPR return items and FP/SIMD return items while preserving vector types.
// Count GPR return lanes of `rets` (FP/SIMD reps return in XMM regs), matching `xa-be-x64-partition-ret-args`.
func xaBeX64RetGprCount(rets any, n any) any {
	if (rets == nil) {
		return n
	} else {
		r0 := alHead(rets)
		rty := func() any {
			if (r0 == nil) {
				return "val"
			} else if pairp(r0) {
				return r0
			} else {
				return alStr(r0)
			}
		}()
		rk := xaAirRaRepKind(xaAirRaNormRep(rty))
		return xaBeX64RetGprCount(
			alTail(rets),
			func() any { if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) { return n }; return alWrap((n + 1)) }(),
		)
	}
}

func xaBeX64PartitionRetArgs(args any, rets any, valtbl any, gacc any, facc any) any {
	if (args == nil) {
		return alCons(reverse(gacc), reverse(facc))
	} else {
		op := alHead(args)
		rty0 := func() any { if pairp(rets) { return alHead(rets) }; return xaAirVOpType(op, valtbl) }()
		rty := func() any {
			if (rty0 == nil) {
				return nil
			} else if pairp(rty0) {
				return rty0
			} else {
				return alStr(rty0)
			}
		}()
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (rty == nil) { return "val" }; return rty }()))
		fpOrSimd := (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd")))
		item := alCons(op, rty)
		nrets := func() any { if pairp(rets) { return alTail(rets) }; return nil }()
		if alTruthy(fpOrSimd) {
			return xaBeX64PartitionRetArgs(alTail(args), nrets, valtbl, gacc, alCons(item, facc))
		} else {
			return xaBeX64PartitionRetArgs(alTail(args), nrets, valtbl, alCons(item, gacc), facc)
		}
	}
}

// Separate typed operands into register parcopy pairs (for vregs) and immediate load descriptors.
func xaBeX64TypedRegPairs(items any, regs any, rkSimdP any, vmap any, locMap any, regAcc any, immAcc any) any {
	if ((items == nil) || (regs == nil)) {
		return alCons(reverse(regAcc), reverse(immAcc))
	} else {
		it := alHead(items)
		op := alHead(it)
		rty := alTail(it)
		rname := alHead(regs)
		rk := xaAirRaRepKind(xaAirRaNormRep(func() any { if (rty == nil) { return "val" }; return rty }()))
		simdP := alAnd(rkSimdP, func() any { return alEq(rk, alSym("simd")) })
		boxP := alEqual(alStr(rty), "val")
		if alEq(xaAirVOpTag(op), alSym("var")) {
			loc0 := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
			loc := func() any { if (alTruthy(simdP) && alTruthy(xaAirRaRawSlotP(loc0))) { return []any{alSym("simd-slot"), nth(1, loc0)} }; return loc0 }()
			return xaBeX64TypedRegPairs(
				alTail(items),
				alTail(regs),
				rkSimdP,
				vmap,
				locMap,
				alCons(alCons(rname, loc), regAcc),
				immAcc,
			)
		} else {
			return xaBeX64TypedRegPairs(
				alTail(items),
				alTail(regs),
				rkSimdP,
				vmap,
				locMap,
				regAcc,
				alCons([]any{rname, op, boxP, rty}, immAcc),
			)
		}
	}
}

// Store multi-value GPR return values at indices 4..7 into thread-context mv-roots (gs:[232..256]).
func xaBeX64StoreMvExtraTyped(items any, idx any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (items == nil) {
		return st
	} else if (idx < 4) {
		return xaBeX64StoreMvExtraTyped(alTail(items), alWrap((idx + 1)), locMap, vmap, fr, dataMap, st)
	} else if (!alTruthy(xaBeX64MvOffOkP(idx))) {
		panic(alCat("x64 MV return overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else {
		it := alHead(items)
		op := alHead(it)
		boxP := alEqual(alStr(alTail(it)), "val")
		gsOff := alWrap((232 + alWrap((8 * alWrap((idx - 4))))))
		return xaBeX64StoreMvExtraTyped(
			alTail(items),
			alWrap((idx + 1)),
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(op, 11, locMap, vmap, fr, boxP, dataMap, __th_1)
				return xaBeX64Emit([]any{71, gsOff, 11}, __th_2)
			}(),
		)
	}
}

// Check whether an AIR-L function is a host-ABI no-TC routine (explicit `no-tc` attr or `noguard` containing `call.ext.raw`),
// so `ret` omits the `gs:[224] = 0` multi-value marker clear that would fault on host `gs:`.
func xaBeX64InstsHasExtRawP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(xaAirVInstAt(insts, i))), "call.ext.raw") {
		return true
	} else {
		return xaBeX64InstsHasExtRawP(insts, alWrap((i + 1)), n)
	}
}

// Scan blocks of air-fn for any call.ext.raw instruction.
func xaBeX64BlksHasExtRawP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
		if alTruthy(xaBeX64InstsHasExtRawP(insts, 0, xaAirVNinsts(insts))) {
			return true
		} else {
			return xaBeX64BlksHasExtRawP(blks, alWrap((i + 1)), n)
		}
	}
}

// Return true when air-fn executes on host gs: without an Alien TC (suppresses gs:[224] MV clear on ret).
func xaBeX64FnNoTcP(airFn any) any {
	attrs := xaAirFnAttrs(airFn)
	return alOr(
		xaAirVHasAttrP(attrs, "no-tc"),
		func() any {
			return alAnd(
				xaAirVHasAttrP(attrs, "noguard"),
				func() any {
					return func() any {
						blks := xaAirFnBlocks(airFn)
						return xaBeX64BlksHasExtRawP(blks, 0, xaAirVNblks(blks))
					}()
				},
			)
		},
	)
}

// Emit a function `ret` terminator, placing scalar/FP return values in ABI registers and spilling multi-value
// returns >4 into thread-context `mv-roots` (gs:[232..256]).
func xaBeX64EmitRet(args any, airFn any, ctx any, st any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	valtbl := xaAirFnValtbl(airFn)
	noTcP := xaBeX64FnNoTcP(airFn)
	rawMvP := xaAirIntFnRawMvP(airFn)
	win64P := alAnd(
		(alLen(ctx) > 13),
		func() any {
			return alAnd((!(alAt(ctx, 13) == nil)), func() any { return xaTgtWin64AbiP(alAt(ctx, 13)) })
		},
	)
	part := xaBeX64PartitionRetArgs(args, xaAirFnRets(airFn), valtbl, nil, nil)
	gprItems := alHead(part)
	fpItems := alTail(part)
	nf := xaListLen(fpItems)
	ng := xaListLen(gprItems)
	_fpChk := func() any {
		if (alTruthy(rawMvP) &&
			((nf > xaBeX64RawMvFpLimit(win64P)) || (ng > 4) || (alWrap((ng + nf)) > 8))) {
			panic(alCat("x64 raw-mv ret overflow: ng=", alCat(alStr(ng), alCat(" nf=", alStr(nf)))))
		} else if (!alTruthy(xaBeX64FpRetCountOkP(nf))) {
			panic(alCat("x64 ret FP overflow: max 8 FP/SIMD return regs, got ", alStr(nf)))
		} else {
			return nil
		}
	}()
	tfp := []any{"xmm0", "xmm1", "xmm2", "xmm3", "xmm4", "xmm5", "xmm6", "xmm7"}
	fpSp := func() any { if (fpItems == nil) { return alCons(nil, nil) }; return xaBeX64TypedRegPairs(fpItems, tfp, true, vmap, locMap, nil, nil) }()
	fpMovs := func() any { if (alHead(fpSp) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(fpSp), "r11") }()
	stFp := func() any {
		if (pairp(fpMovs) && alEq(alHead(fpMovs), alSym("err"))) {
			panic(alCat("Ret FP parcopy error: ", nth(1, fpMovs)))
		} else {
			__th_1 := st
			__th_2 := xaBeX64EmitParcopyMovs(fpMovs, fr, __th_1)
			return xaBeX64LoadImmTypedArgs(alTail(fpSp), locMap, vmap, fr, dataMap, __th_2)
		}
	}()
	if (ng == 0) {
		st1 := xaBeX64Emit([]any{4, 0, 7}, stFp)
		__th_1 := func() any { if (alTruthy(noTcP) || alTruthy(rawMvP)) { return st1 }; return xaBeX64Emit([]any{150, 224, 0}, st1) }()
		__th_2 := xaBeX64EmitProfExit(fr, __th_1)
		__th_3 := xaBeX64EmitEpilogue(fr, __th_2)
		return xaBeX64Emit([]any{21}, __th_3)
	} else if (ng == 1) {
		it0 := alHead(gprItems)
		a0 := alHead(it0)
		box0 := alEqual(alStr(alTail(it0)), "val")
		st1 := xaBeX64LoadOpGpr(a0, 0, locMap, vmap, fr, box0, dataMap, stFp)
		__th_1 := func() any { if (alTruthy(noTcP) || alTruthy(rawMvP)) { return st1 }; return xaBeX64Emit([]any{150, 224, 0}, st1) }()
		__th_2 := xaBeX64EmitProfExit(fr, __th_1)
		__th_3 := xaBeX64EmitEpilogue(fr, __th_2)
		return xaBeX64Emit([]any{21}, __th_3)
	} else {
		st1 := func() any { if alTruthy(rawMvP) { return stFp }; return xaBeX64StoreMvExtraTyped(gprItems, 0, locMap, vmap, fr, dataMap, stFp) }()
		mvPairs := xaBeX64TypedRegPairs(gprItems, []any{"rax", "rdx", "rcx", "r8"}, nil, vmap, locMap, nil, nil)
		regPairs := alHead(mvPairs)
		immItems := alTail(mvPairs)
		movs := func() any { if (regPairs == nil) { return nil }; return xaAirRaResolveParcopy(regPairs, "r11") }()
		st2 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("Ret MV parcopy error: ", nth(1, movs))) }() }; return xaBeX64EmitParcopyMovs(movs, fr, st1) }()
		st3 := xaBeX64LoadImmTypedArgs(immItems, locMap, vmap, fr, dataMap, st2)
		framelessP := xaBeX64FrFramelessP(fr)
		st4 := func() any {
			if (alTruthy(noTcP) || alTruthy(rawMvP)) {
				return st3
			} else {
				__th_1 := st3
				__th_2 := xaBeX64Emit([]any{4, 11, ng}, __th_1)
				__th_3 := xaBeX64Emit([]any{71, 216, 11}, __th_2)
				__th_4 := xaBeX64Emit(
					func() any { if alTruthy(framelessP) { return []any{14, 11, 4, 8} }; return []any{14, 11, 5, 16} }(),
					__th_3,
				)
				return xaBeX64Emit([]any{71, 224, 11}, __th_4)
			}
		}()
		__th_1 := st4
		__th_2 := xaBeX64EmitProfExit(fr, __th_1)
		__th_3 := xaBeX64EmitEpilogue(fr, __th_2)
		return xaBeX64Emit([]any{21}, __th_3)
	}
}

// Store extra multi-value catch-ret operands (index >= 4) into thread-context mv-roots (gs:[232..256]).
func xaBeX64StoreMvExtra(args any, idx any, boxP any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (args == nil) {
		return st
	} else if (idx < 4) {
		return xaBeX64StoreMvExtra(alTail(args), alWrap((idx + 1)), boxP, locMap, vmap, fr, dataMap, st)
	} else if (!alTruthy(xaBeX64MvOffOkP(idx))) {
		panic(alCat("x64 MV catch-ret overflow: mv-roots max 4 qwords (TC 232..263), got idx ", alStr(idx)))
	} else {
		gsOff := alWrap((232 + alWrap((8 * alWrap((idx - 4))))))
		return xaBeX64StoreMvExtra(
			alTail(args),
			alWrap((idx + 1)),
			boxP,
			locMap,
			vmap,
			fr,
			dataMap,
			func() any {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(alHead(args), 11, locMap, vmap, fr, boxP, dataMap, __th_1)
				return xaBeX64Emit([]any{71, gsOff, 11}, __th_2)
			}(),
		)
	}
}

// Partition operands for MV catch-ret or l.sys into fixed-register parcopy pairs and immediate items.
func xaBeX64MvRegPairsTyped(args any, regs any, boxP any, locMap any, vmap any, regAcc any, immAcc any) any {
	if ((args == nil) || (regs == nil)) {
		return alCons(reverse(regAcc), reverse(immAcc))
	} else {
		op := alHead(args)
		rname := alHead(regs)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			loc := alGet(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
			return xaBeX64MvRegPairsTyped(
				alTail(args),
				alTail(regs),
				boxP,
				locMap,
				vmap,
				alCons(alCons(rname, loc), regAcc),
				immAcc,
			)
		} else {
			return xaBeX64MvRegPairsTyped(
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

// Forward an active multi-value return across a frame-retaining tailcall by re-stamping
// gs:[224] with the caller's expected rsp before running epilogue and `ret`.
func xaBeX64EmitMvFwdEpilogue(fr any, st any) any {
	lskipR := xaBeX64NewLbl(".Lmvfw_", st)
	lskip := alHead(lskipR)
	__th_1 := alTail(lskipR)
	__th_2 := xaBeX64Emit([]any{70, 9, 224}, __th_1)
	__th_3 := xaBeX64Emit([]any{22, 9, 4}, __th_2)
	__th_4 := xaBeX64Emit([]any{5, "ne", lskip}, __th_3)
	__th_5 := xaBeX64Emit([]any{14, 9, 5, 16}, __th_4)
	__th_6 := xaBeX64Emit([]any{71, 224, 9}, __th_5)
	__th_7 := xaBeX64Emit([]any{0, lskip}, __th_6)
	__th_8 := xaBeX64EmitProfExit(fr, __th_7)
	__th_9 := xaBeX64EmitEpilogue(fr, __th_8)
	return xaBeX64Emit([]any{21}, __th_9)
}

// Map an AIR tailcall `(attr ret-guard <kind>)` attribute to its x86-64 `rt_tail_guard` descriptor code (0..23), or nil.
func xaBeX64RetguardCode(attrs any) any {
	a := xaAirVGetAttr(attrs, "ret-guard")
	if (a == nil) {
		return nil
	} else {
		__xar_case_k := alTail(a)
		switch __xar_case_k {
		case "any":
			return 0
		case "fix":
			return 1
		case "f64":
			return 2
		case "string", "str":
			return 3
		case "symbol", "sym":
			return 4
		case "pair":
			return 5
		case "list":
			return 6
		case "vec":
			return 7
		case "map":
			return 8
		case "closure", "clo", "fn":
			return 9
		case "slice":
			return 10
		case "pid":
			return 11
		case "i64-vec":
			return 12
		case "f64-vec":
			return 13
		case "f32-vec":
			return 14
		case "i32-vec":
			return 15
		case "u8-vec":
			return 16
		case "number":
			return 17
		case "bigint":
			return 18
		case "future":
			return 19
		case "raw-f64-struct":
			return 20
		case "raw-i64-struct":
			return 21
		case "ext-bytes":
			return 22
		case "mut-bytes":
			return 23
		default:
			return nil
		}
	}
}

// Lower tailcall.clo: inline tag-4/arity check + true tail jump (or rt_tail_guard) for matching closures,
// falling back to GC-staged rt_call_clo + MV-forwarding or ret-guard epilogue for variadic or mismatched calls.
func xaBeX64EmitTailcallClo(args any, attrs any, airFn any, ctx any, st any) any {
	opClo := alHead(args)
	cargs := alTail(args)
	argc := xaListLen(cargs)
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	valtbl := xaAirFnValtbl(airFn)
	tg := xaBeX64RetguardCode(attrs)
	lslowR := xaBeX64NewLbl(".Ltcslw_", st)
	lslow := alHead(lslowR)
	st0 := alTail(lslowR)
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
	st4a := func() any {
		__th_1 := st3
		__th_2 := xaBeX64EmitProfExit(fr, __th_1)
		__th_3 := xaBeX64EmitEpilogue(fr, __th_2)
		return xaBeX64Emit([]any{2, 11, 10, 4}, __th_3)
	}()
	st4 := func() any {
		if (tg == nil) {
			return xaBeX64Emit([]any{60, 11}, st4a)
		} else {
			__th_1 := st4a
			__th_2 := xaBeX64Emit([]any{4, 0, tg}, __th_1)
			return xaBeX64Emit([]any{7, "rt_tail_guard"}, __th_2)
		}
	}()
	st5 := func() any {
		__th_1 := st4
		__th_2 := xaBeX64Emit([]any{0, lslow}, __th_1)
		__th_3 := xaBeX64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, __th_2)
		__th_4 := xaBeX64LoadOpGpr(opClo, 7, locMap, vmap, fr, nil, dataMap, __th_3)
		__th_5 := xaBeX64Emit([]any{4, 6, argc}, __th_4)
		__th_6 := xaBeX64Emit(
			func() any { if (argc == 0) { return []any{4, 2, 0} }; return []any{14, 2, 5, xaBeX64StageArgvOff(fr, argc)} }(),
			__th_5,
		)
		__th_7 := xaBeX64Emit([]any{4, 11, 0}, __th_6)
		__th_8 := xaBeX64Emit([]any{71, 224, 11}, __th_7)
		__th_9 := xaBeX64Emit([]any{9, "rt_call_clo"}, __th_8)
		return xaBeX64ScrubStageSlots(argc, fr, __th_9)
	}()
	if (tg == nil) {
		return xaBeX64EmitMvFwdEpilogue(fr, st5)
	} else {
		__th_1 := st5
		__th_2 := xaBeX64Emit([]any{4, 11, tg}, __th_1)
		__th_3 := xaBeX64Emit([]any{9, "rt_tail_guard_chk"}, __th_2)
		__th_4 := xaBeX64EmitProfExit(fr, __th_3)
		__th_5 := xaBeX64EmitEpilogue(fr, __th_4)
		return xaBeX64Emit([]any{21}, __th_5)
	}
}

// Lower a sparse `switch` terminator as a linear chain of compare-and-branch arm checks.
func xaBeX64EmitSwitchArms(srcBid any, opScrut any, scrutValP any, arms any, defBref any, nextBid any, airFn any, ctx any, st any) any {
	if (arms == nil) {
		return xaBeX64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st)
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref := xaAirVOpArg2(arm)
		bname := xaAirVOpArg1(bref)
		dstBid := alGet(alAt(ctx, 7), bname)
		dstLbl := xaBeX64BlockLabel(alAt(ctx, 6), dstBid)
		fr := alAt(ctx, 4)
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		dataMap := alAt(ctx, 1)
		keyOp := func() any {
			if stringp(key) {
				return []any{alSym("imm-sym"), key}
			} else if alTruthy(scrutValP) {
				return []any{alSym("imm-i"), key}
			} else {
				return []any{alSym("imm-i"), key}
			}
		}()
		sg := func() any { if alEq(xaAirVOpTag(opScrut), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr)) }; return -1 }()
		movs := xaBeX64BrefEdgeMovs(bref, airFn, ctx)
		hasEc := alOr(
			xaBeX64EdgeHasConstP(xaAirVOpArg2(bref)),
			func() any {
				return (pairp(movs) || pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx)))
			},
		)
		stCmp := func() any {
			if ((sg >= 0) &&
				numberp(key) &&
				alTruthy(func() any {
					kval := func() any { if alTruthy(scrutValP) { return func() any { if alTruthy(xaBeX64FixnumFits(key)) { return (key * 8) }; return nil }() }; return key }()
					return alAnd((!(kval == nil)), func() any { return xaBeX64I32Fits(kval) })
				}())) {
				kval := func() any { if alTruthy(scrutValP) { return (key * 8) }; return key }()
				return xaBeX64Emit([]any{10, sg, kval}, st)
			} else if (sg >= 0) {
				__th_1 := st
				__th_2 := xaBeX64LoadConstReg(keyOp, 11, scrutValP, dataMap, __th_1)
				return xaBeX64Emit([]any{22, sg, 11}, __th_2)
			} else {
				t0 := xaBeX64PickGprTemp(nil)
				tmp0 := xaBeX64FrTmp0(fr)
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
				__th_3 := xaBeX64LoadOpGpr(opScrut, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeX64LoadConstReg(keyOp, 11, scrutValP, dataMap, __th_3)
				__th_5 := xaBeX64Emit([]any{22, t0, 11}, __th_4)
				return xaBeX64Emit([]any{2, t0, 5, tmp0}, __th_5)
			}
		}()
		if (!alTruthy(hasEc)) {
			return xaBeX64EmitSwitchArms(
				srcBid,
				opScrut,
				scrutValP,
				alTail(arms),
				defBref,
				nextBid,
				airFn,
				ctx,
				xaBeX64Emit([]any{5, "e", dstLbl}, stCmp),
			)
		} else {
			lnxtR := xaBeX64NewLbl(".Lswn_", stCmp)
			lnxt := alHead(lnxtR)
			st2 := func() any {
				__th_1 := alTail(lnxtR)
				__th_2 := xaBeX64Emit([]any{5, "ne", lnxt}, __th_1)
				__th_3 := xaBeX64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, __th_2)
				__th_4 := xaBeX64Emit([]any{7, dstLbl}, __th_3)
				return xaBeX64Emit([]any{0, lnxt}, __th_4)
			}()
			return xaBeX64EmitSwitchArms(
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

// Collect the block ids a switch's arms reach directly (resolved through bjoin-m): the first arm per key whose edge
// needs no constant or move copies, matching xa-be-x64-jtbl-prep-arms; returns (cons seen-keys target-set).
func xaBeX64JtblCollectArms(arms any, bmap any, bjoinM any, airFn any, ctx0 any, seen any, acc any) any {
	if (arms == nil) {
		return alCons(seen, acc)
	} else {
		key := xaAirVOpArg1(alHead(arms))
		bref0 := xaAirVOpArg2(alHead(arms))
		bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeX64ResolveBref(bref0, bjoinM, 6) }()
		bid := alGet(bmap, xaAirVOpArg1(bref))
		directP := ((!(alHas(seen, key))) && (!(alTruthy(xaBeX64BrefHasCopiesP(bref, airFn, ctx0)))))
		return xaBeX64JtblCollectArms(
			alTail(arms),
			bmap,
			bjoinM,
			airFn,
			ctx0,
			alPut(seen, key, true),
			func() any { if ((!alTruthy(directP)) || (bid == nil) || alHas(acc, bid)) { return acc }; return alPut(acc, bid, true) }(),
		)
	}
}

// Scan blocks for jump-table switch terminators and allocate one global `xjta_b_*` label per unique target block
// (starting with `xjta_` so `alien-ir-verify` resolves it as a jump-table target) with zero trampoline jumps.
func xaBeX64AllocJtblBlkLblsLoop(bids any, lblM any, cmod any) any {
	if (bids == nil) {
		return alCons(lblM, cmod)
	} else {
		bid := alHead(bids)
		lp := xaCmodNextId(cmod)
		cm1 := alTail(lp)
		jbl := xaObjSym("xjta_b_", alHead(lp), cm1)
		return xaBeX64AllocJtblBlkLblsLoop(alTail(bids), alPut(lblM, bid, jbl), cm1)
	}
}

// Scan emitted blocks of `air-fn` for the blocks dense switch jump tables reference directly in .data (copy-free arms
// and copy-free defaults of gapped tables only, so no alias is emitted unreferenced).
func xaBeX64ScanJtblTargets(ord any, blks any, valtbl any, bmap any, bjoinM any, airFn any, ctx0 any, acc any) any {
	if (ord == nil) {
		return acc
	} else {
		blk := xaAirVBlkAt(blks, alHead(ord))
		tm := xaAirBlkTerm(blk)
		if ((!(tm == nil)) &&
			alTruthy(func() any {
				top := xaAirTermOp(tm)
				return (alEq(top, alSym("switch")) || alEqual(alStr(top), "switch"))
			}())) {
			jinfo := xaBeX64SwitchJtblInfoFn(airFn, xaAirTermArgs(tm), valtbl)
			if (jinfo == nil) {
				return xaBeX64ScanJtblTargets(alTail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc)
			} else {
				ar := xaBeX64JtblCollectArms(nth(4, jinfo), bmap, bjoinM, airFn, ctx0, map[any]any{}, acc)
				seen := alHead(ar)
				acc1 := alTail(ar)
				hasGap := (alLen(seen) < nth(3, jinfo))
				dbref0 := nth(5, jinfo)
				dbref := func() any { if (bjoinM == nil) { return dbref0 }; return xaBeX64ResolveBref(dbref0, bjoinM, 6) }()
				dbid := alGet(bmap, xaAirVOpArg1(dbref))
				acc2 := func() any {
					if ((!alTruthy(hasGap)) ||
						(dbid == nil) ||
						alHas(acc1, dbid) ||
						alTruthy(xaBeX64BrefHasCopiesP(dbref, airFn, ctx0))) {
						return acc1
					} else {
						return alPut(acc1, dbid, true)
					}
				}()
				return xaBeX64ScanJtblTargets(alTail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc2)
			}
		} else {
			return xaBeX64ScanJtblTargets(alTail(ord), blks, valtbl, bmap, bjoinM, airFn, ctx0, acc)
		}
	}
}

// Allocate global `xjta_b_*` entry alias labels for exactly the blocks a dense jump table references directly in .data.
// `ctx0` is the emission context without its alias map, enough to compute edge copies.
func xaBeX64AllocJtblBlkLbls(airFn any, emitOrd any, bmap any, bjoinM any, ctx0 any, cmod any) any {
	blks := xaAirFnBlocks(airFn)
	tset := xaBeX64ScanJtblTargets(
		emitOrd,
		blks,
		xaAirFnValtbl(airFn),
		bmap,
		bjoinM,
		airFn,
		ctx0,
		map[any]any{},
	)
	if (alLen(tset) == 0) {
		return alCons(nil, cmod)
	} else {
		return xaBeX64AllocJtblBlkLblsLoop(mapKeys(tset), map[any]any{}, cmod)
	}
}

// Assign jump-table targets for each distinct switch key (keeping first arm on duplicates):
// copy-free arms point straight to the target block's global `xjta_b_*` alias with zero trampoline.
func xaBeX64JtblPrepArms(srcBid any, arms any, kmap any, tramps any, airFn any, ctx any, st any) any {
	if (arms == nil) {
		return []any{kmap, reverse(tramps), st}
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref0 := xaAirVOpArg2(arm)
		if alHas(kmap, key) {
			return xaBeX64JtblPrepArms(srcBid, alTail(arms), kmap, tramps, airFn, ctx, st)
		} else {
			bjoinM := alAt(ctx, 9)
			bref := func() any { if (bjoinM == nil) { return bref0 }; return xaBeX64ResolveBref(bref0, bjoinM, 6) }()
			bname := xaAirVOpArg1(bref)
			dstBid := alGet(alAt(ctx, 7), bname)
			dstLbl := xaBeX64BlockLabel(alAt(ctx, 6), dstBid)
			jbl := func() any { if ((alLen(ctx) > 12) && (!(alAt(ctx, 12) == nil))) { return alGet(alAt(ctx, 12), dstBid) }; return nil }()
			movs := xaBeX64BrefEdgeMovs(bref, airFn, ctx)
			hasEc := alOr(
				xaBeX64EdgeHasConstP(xaAirVOpArg2(bref)),
				func() any {
					return (pairp(movs) || pairp(xaBeX64BackedgeScrubLocs(bref, airFn, ctx)))
				},
			)
			if ((!alTruthy(hasEc)) && (!(jbl == nil))) {
				return xaBeX64JtblPrepArms(srcBid, alTail(arms), alPut(kmap, key, jbl), tramps, airFn, ctx, st)
			} else {
				lp := xaBeX64NewDataLbl("xjta_", st)
				tlbl := alHead(lp)
				return xaBeX64JtblPrepArms(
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

// Emit contiguous 8-byte label relocation entries in .data for a dense switch jump table.
func xaBeX64EmitJtblData(cur any, lim any, kmap any, defTarget any, cm any) any {
	if (cur >= lim) {
		return cm
	} else {
		hit := alGet(kmap, cur)
		return xaBeX64EmitJtblData(
			(cur + 1),
			lim,
			kmap,
			defTarget,
			xaCmodEmitData([]any{47, func() any { if (hit == nil) { return defTarget }; return hit }()}, cm),
		)
	}
}

// Emit per-arm jump-table landing pads that execute SSA edge copies before jumping to the target block.
func xaBeX64EmitJtblTramps(srcBid any, tramps any, airFn any, ctx any, st any) any {
	if (tramps == nil) {
		return st
	} else {
		tr := alHead(tramps)
		tlbl := nth(0, tr)
		bref := nth(1, tr)
		dstLbl := nth(2, tr)
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{0, tlbl}, __th_1)
			__th_3 := xaBeX64EmitEdgeCopies(srcBid, bref, airFn, ctx, __th_2)
			return xaBeX64Emit([]any{7, dstLbl}, __th_3)
		}()
		return xaBeX64EmitJtblTramps(srcBid, alTail(tramps), airFn, ctx, st1)
	}
}

// Lower a dense integer `switch` into an O(1) bounds-checked jump table (handling fixnum tag check/untag
// for val scrutinees, indirect `jmp r11`, direct copy-free targets, and safe temp restoration).
func xaBeX64EmitSwitchJtbl(srcBid any, info any, nextBid any, airFn any, ctx any, st any) any {
	opScrut := nth(0, info)
	scrutValP := nth(1, info)
	mn := nth(2, info)
	span := nth(3, info)
	arms := nth(4, info)
	defBref0 := nth(5, info)
	bjoinM := alAt(ctx, 9)
	defBref := func() any { if (bjoinM == nil) { return defBref0 }; return xaBeX64ResolveBref(defBref0, bjoinM, 6) }()
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	bmap := alAt(ctx, 7)
	blkLblMap := alAt(ctx, 6)
	defBid := alGet(bmap, xaAirVOpArg1(defBref))
	defLbl := xaBeX64BlockLabel(blkLblMap, defBid)
	defJbl := func() any { if ((alLen(ctx) > 12) && (!(alAt(ctx, 12) == nil))) { return alGet(alAt(ctx, 12), defBid) }; return nil }()
	defHasEc := xaBeX64BrefHasCopiesP(defBref, airFn, ctx)
	sg := func() any { if alEq(xaAirVOpTag(opScrut), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opScrut), locMap, vmap, fr)) }; return -1 }()
	directRegP := ((mn == 0) && (!alTruthy(scrutValP)) && (sg >= 0) && (!(sg == 11)) && (!((sg & 7) == 4)))
	dlR := func() any { if alTruthy(directRegP) { return alCons(nil, st) }; return xaBeX64NewLbl(".Lswdr_", st) }()
	defEntry := alHead(dlR)
	pr := xaBeX64JtblPrepArms(srcBid, arms, map[any]any{}, nil, airFn, ctx, alTail(dlR))
	kmap := nth(0, pr)
	tramps := nth(1, pr)
	st1 := nth(2, pr)
	hasGap := (alLen(kmap) < span)
	directDefP := func() any { if alTruthy(hasGap) { return ((!alTruthy(defHasEc)) && (!(defJbl == nil))) }; return (!alTruthy(defHasEc)) }()
	dtR := func() any {
		if alTruthy(directDefP) {
			return alCons(func() any { if alTruthy(hasGap) { return defJbl }; return defLbl }(), st1)
		} else if alTruthy(hasGap) {
			return xaBeX64NewDataLbl("xjtd_", st1)
		} else {
			return xaBeX64NewLbl(".Lswd_", st1)
		}
	}()
	defTarget := alHead(dtR)
	jlp := xaBeX64NewDataLbl("xjtbl_", alTail(dtR))
	jtblLbl := alHead(jlp)
	st2 := alTail(jlp)
	cm1 := func() any {
		__th_1 := nth(2, st2)
		__th_2 := xaCmodEmitData([]any{50}, __th_1)
		__th_3 := xaCmodEmitData([]any{0, jtblLbl}, __th_2)
		return xaBeX64EmitJtblData(mn, (mn + span), kmap, defTarget, __th_3)
	}()
	st3 := []any{nth(0, st2), nth(1, st2), cm1}
	if alTruthy(directRegP) {
		st4 := func() any {
			if alTruthy(xaBeX64SwitchMaskedP(airFn, srcBid, xaAirVOpArg1(opScrut), span)) {
				return st3
			} else {
				return xaBeX64EmitSeq(
					[]any{
						[]any{10, sg, span},
						[]any{5, "ae", func() any { if alTruthy(directDefP) { return defLbl }; return defTarget }()},
					},
					st3,
				)
			}
		}()
		st5 := xaBeX64EmitJtblTramps(
			srcBid,
			tramps,
			airFn,
			ctx,
			xaBeX64EmitSeq([]any{[]any{15, 11, jtblLbl}, []any{44, 11, 11, sg}, []any{60, 11}}, st4),
		)
		if alTruthy(directDefP) {
			return st5
		} else {
			return xaBeX64EmitJumpToBref(
				srcBid,
				defBref,
				nextBid,
				airFn,
				ctx,
				xaBeX64Emit([]any{0, defTarget}, st5),
			)
		}
	} else {
		return xaBeX64EmitSwitchJtblTmp(
			srcBid,
			opScrut,
			scrutValP,
			mn,
			span,
			defBref,
			defEntry,
			defTarget,
			directDefP,
			jtblLbl,
			tramps,
			nextBid,
			airFn,
			ctx,
			st3,
		)
	}
}

// General jump-table dispatch: loads the scrutinee into a saved temp, untags/rebases it, bounds-checks against the
// span and restores the temp on both the table and default paths.
func xaBeX64EmitSwitchJtblTmp(srcBid any, opScrut any, scrutValP any, mn any, span any, defBref any, defEntry any, defTarget any, directDefP any, jtblLbl any, tramps any, nextBid any, airFn any, ctx any, st3 any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	dataMap := alAt(ctx, 1)
	t0 := xaBeX64PickGprTemp(nil)
	tmp0 := xaBeX64FrTmp0(fr)
	st4 := func() any {
		__th_1 := st3
		__th_2 := xaBeX64Emit([]any{3, 5, tmp0, t0}, __th_1)
		return xaBeX64LoadOpGpr(opScrut, t0, locMap, vmap, fr, nil, dataMap, __th_2)
	}()
	st5 := func() any {
		if alTruthy(scrutValP) {
			__th_1 := st4
			__th_2 := xaBeX64Emit([]any{13, t0, 7}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "ne", defEntry}, __th_2)
			return xaBeX64Emit([]any{36, t0, 3}, __th_3)
		} else {
			return st4
		}
	}()
	st6 := func() any {
		if (mn == 0) {
			return st5
		} else if alTruthy(xaBeX64I32Fits(mn)) {
			return xaBeX64Emit([]any{12, t0, mn}, st5)
		} else {
			__th_1 := st5
			__th_2 := xaBeX64Emit([]any{4, 11, mn}, __th_1)
			return xaBeX64Emit([]any{24, t0, 11}, __th_2)
		}
	}()
	st7 := func() any {
		__th_1 := st6
		__th_2 := xaBeX64EmitSeq(
			[]any{
				[]any{10, t0, span},
				[]any{5, "ae", defEntry},
				[]any{15, 11, jtblLbl},
				[]any{44, 11, 11, t0},
				[]any{2, t0, 5, tmp0},
				[]any{60, 11},
			},
			__th_1,
		)
		__th_3 := xaBeX64EmitJtblTramps(srcBid, tramps, airFn, ctx, __th_2)
		return xaBeX64EmitSeq([]any{[]any{0, defEntry}, []any{2, t0, 5, tmp0}}, __th_3)
	}()
	st8 := func() any { if alTruthy(directDefP) { return st7 }; return xaBeX64Emit([]any{0, defTarget}, st7) }()
	return xaBeX64EmitJumpToBref(srcBid, defBref, nextBid, airFn, ctx, st8)
}

// True when switch scrutinee `nm` is defined in block `bid` by `l.and` with a constant mask in [0, span), so the
// table index is always in range and its bounds check is redundant.
func xaBeX64SwitchMaskedP(airFn any, bid any, nm any, span any) any {
	insts := xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(airFn), bid))
	return xaBeX64SwitchMaskedLoop(insts, alWrap((xaAirVNinsts(insts) - 1)), nm, span)
}

// Scans a block backwards for the definition of `nm` (see xa-be-x64-switch-masked-p). Narrow results are kept
// sign-extended in their 64-bit register, so the mask must also clear the type's sign bit (i8 needs a mask below
// 128; i16/i32/i64 are covered by span <= 256); other result types never qualify.
func xaBeX64SwitchMaskedLoop(insts any, i any, nm any, span any) any {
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
			return xaBeX64SwitchMaskedLoop(insts, alWrap((i - 1)), nm, span)
		}
	}
}

// Return the logical inverse of an x86-64 condition code (e.g. "e" <-> "ne", "l" <-> "ge").
func xaBeX64InvertCc(cc any) any {
	__xar_case_k := cc
	switch __xar_case_k {
	case "e":
		return "ne"
	case "ne":
		return "e"
	case "l":
		return "ge"
	case "ge":
		return "l"
	case "le":
		return "g"
	case "g":
		return "le"
	case "b":
		return "ae"
	case "ae":
		return "b"
	case "be":
		return "a"
	case "a":
		return "be"
	case "o":
		return "no"
	case "no":
		return "o"
	case "s":
		return "ns"
	case "ns":
		return "s"
	default:
		panic(alCat("x64: cannot invert condition code ", alStr(cc)))
	}
}

// Emit a cold out-of-line edge-copy stub into `cold-acc` and return the updated codegen state.
func xaBeX64EmitColdEdgeStub(lbl any, movs any, bref any, tgtLbl any, airFn any, ctx any, st any) any {
	sc0 := []any{alCons([]any{0, lbl}, nth(1, st)), nth(0, st), nth(2, st)}
	sc1 := xaBeX64EmitEdgeCopiesMovs(movs, bref, airFn, ctx, sc0)
	sc2 := xaBeX64Emit([]any{7, tgtLbl}, sc1)
	return []any{nth(1, sc2), nth(0, sc2), nth(2, sc2)}
}

// True when block `bid` is a loop header (`"loop-header"` attr), so edge copies targeting it stay inline.
// local
func xaBeX64BlkLhP(airFn any, bid any) any {
	if (bid < 0) {
		return nil
	} else {
		battrs := xaAirBlkAttrs(xaAirVBlkAt(xaAirFnBlocks(airFn), bid))
		return alAnd(pairp(battrs), func() any { return xaAirVHasAttrP(battrs, "loop-header") })
	}
}

// Emit a conditional branch from live RFLAGS with fallthrough optimization and out-of-line cold edge-copy stubs
// whenever the copy-free arm falls straight through to `next-bid` (keeping hot loop back-edge copies inline).
func xaBeX64EmitCcBr(cc any, bid any, tbref0 any, fbref0 any, nextBid any, airFn any, ctx any, st any) any {
	blkLblMap := alAt(ctx, 6)
	bmap := alAt(ctx, 7)
	bjoinM := alAt(ctx, 9)
	tbref := func() any { if (bjoinM == nil) { return tbref0 }; return xaBeX64ResolveBref(tbref0, bjoinM, 6) }()
	fbref := func() any { if (bjoinM == nil) { return fbref0 }; return xaBeX64ResolveBref(fbref0, bjoinM, 6) }()
	tbid := alGet(bmap, xaAirVOpArg1(tbref))
	fbid := alGet(bmap, xaAirVOpArg1(fbref))
	tlbl := xaBeX64BlockLabel(blkLblMap, tbid)
	flbl := xaBeX64BlockLabel(blkLblMap, fbid)
	tmovs := xaBeX64BrefEdgeMovs(tbref, airFn, ctx)
	fmovs := xaBeX64BrefEdgeMovs(fbref, airFn, ctx)
	tecP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(tbref)),
		func() any {
			return (pairp(tmovs) || pairp(xaBeX64BackedgeScrubLocs(tbref, airFn, ctx)))
		},
	)
	fecP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(fbref)),
		func() any {
			return (pairp(fmovs) || pairp(xaBeX64BackedgeScrubLocs(fbref, airFn, ctx)))
		},
	)
	tLh := alOr((tbid == bid), func() any { return xaBeX64BlkLhP(airFn, tbid) })
	fLh := alOr((fbid == bid), func() any { return xaBeX64BlkLhP(airFn, fbid) })
	invCc := xaBeX64InvertCc(cc)
	if ((!alTruthy(tecP)) && (!alTruthy(fecP))) {
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return xaBeX64Emit([]any{5, cc, tlbl}, st)
		} else if ((!(nextBid == nil)) && (tbid == nextBid)) {
			return xaBeX64Emit([]any{5, invCc, flbl}, st)
		} else {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{5, cc, tlbl}, __th_1)
			return xaBeX64Emit([]any{7, flbl}, __th_2)
		}
	} else if (alTruthy(tecP) && (!alTruthy(fecP))) {
		if ((!(nextBid == nil)) &&
			(fbid == nextBid) &&
			(!(tbid == fbid)) &&
			((!alTruthy(tLh)) || alTruthy(fLh))) {
			ltR := xaBeX64NewLbl(".Lbte_", st)
			lt := alHead(ltR)
			st1 := xaBeX64Emit([]any{5, cc, lt}, alTail(ltR))
			return xaBeX64EmitColdEdgeStub(lt, tmovs, tbref, tlbl, airFn, ctx, st1)
		} else {
			st1 := func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{5, invCc, flbl}, __th_1)
				return xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
			}()
			if ((!(nextBid == nil)) && (tbid == nextBid)) {
				return st1
			} else {
				return xaBeX64Emit([]any{7, tlbl}, st1)
			}
		}
	} else if ((!alTruthy(tecP)) && alTruthy(fecP)) {
		if ((!(nextBid == nil)) &&
			(tbid == nextBid) &&
			(!(tbid == fbid)) &&
			((!alTruthy(fLh)) || alTruthy(tLh))) {
			lfR := xaBeX64NewLbl(".Lbfe_", st)
			lf := alHead(lfR)
			st1 := xaBeX64Emit([]any{5, invCc, lf}, alTail(lfR))
			return xaBeX64EmitColdEdgeStub(lf, fmovs, fbref, flbl, airFn, ctx, st1)
		} else {
			st1 := func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{5, cc, tlbl}, __th_1)
				return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2)
			}()
			if ((!(nextBid == nil)) && (fbid == nextBid)) {
				return st1
			} else {
				return xaBeX64Emit([]any{7, flbl}, st1)
			}
		}
	} else {
		lfR := xaBeX64NewLbl(".Lbrf_", st)
		lf := alHead(lfR)
		st1 := func() any {
			__th_1 := alTail(lfR)
			__th_2 := xaBeX64Emit([]any{5, invCc, lf}, __th_1)
			__th_3 := xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
			__th_4 := xaBeX64Emit([]any{7, tlbl}, __th_3)
			__th_5 := xaBeX64Emit([]any{0, lf}, __th_4)
			return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_5)
		}()
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return st1
		} else {
			return xaBeX64Emit([]any{7, flbl}, st1)
		}
	}
}

// Emit the 2-branch RFLAGS sequence required for compound IEEE-754 predicates (oeq, une, ord, uno) after ucomisd.
func xaBeX64EmitFcmp2Br(pred any, bid any, tbref0 any, fbref0 any, nextBid any, airFn any, ctx any, st any) any {
	blkLblMap := alAt(ctx, 6)
	bmap := alAt(ctx, 7)
	bjoinM := alAt(ctx, 9)
	tbref := func() any { if (bjoinM == nil) { return tbref0 }; return xaBeX64ResolveBref(tbref0, bjoinM, 6) }()
	fbref := func() any { if (bjoinM == nil) { return fbref0 }; return xaBeX64ResolveBref(fbref0, bjoinM, 6) }()
	tbid := alGet(bmap, xaAirVOpArg1(tbref))
	fbid := alGet(bmap, xaAirVOpArg1(fbref))
	tlbl := xaBeX64BlockLabel(blkLblMap, tbid)
	flbl := xaBeX64BlockLabel(blkLblMap, fbid)
	tmovs := xaBeX64BrefEdgeMovs(tbref, airFn, ctx)
	fmovs := xaBeX64BrefEdgeMovs(fbref, airFn, ctx)
	tecP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(tbref)),
		func() any {
			return (pairp(tmovs) || pairp(xaBeX64BackedgeScrubLocs(tbref, airFn, ctx)))
		},
	)
	fecP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(fbref)),
		func() any {
			return (pairp(fmovs) || pairp(xaBeX64BackedgeScrubLocs(fbref, airFn, ctx)))
		},
	)
	trR := func() any { if alTruthy(tecP) { return xaBeX64NewLbl(".Lft_", st) }; return alCons(tlbl, st) }()
	tEdge := alHead(trR)
	frR := func() any { if alTruthy(fecP) { return xaBeX64NewLbl(".Lff_", alTail(trR)) }; return alCons(flbl, alTail(trR)) }()
	fEdge := alHead(frR)
	s0 := alTail(frR)
	s1 := func() any {
		if (alEqual(pred, "oeq") || alEqual(pred, "eq")) {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{5, "b", fEdge}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "e", tEdge}, __th_2)
			return xaBeX64Emit([]any{7, fEdge}, __th_3)
		} else if (alEqual(pred, "une") || alEqual(pred, "ne")) {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{5, "ne", tEdge}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "b", tEdge}, __th_2)
			return xaBeX64Emit([]any{7, fEdge}, __th_3)
		} else if alEqual(pred, "ord") {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{5, "ne", tEdge}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "ae", tEdge}, __th_2)
			return xaBeX64Emit([]any{7, fEdge}, __th_3)
		} else {
			__th_1 := s0
			__th_2 := xaBeX64Emit([]any{5, "ne", fEdge}, __th_1)
			__th_3 := xaBeX64Emit([]any{5, "b", tEdge}, __th_2)
			return xaBeX64Emit([]any{7, fEdge}, __th_3)
		}
	}()
	s2 := func() any {
		if alTruthy(tecP) {
			st1 := func() any {
				__th_1 := s1
				__th_2 := xaBeX64Emit([]any{0, tEdge}, __th_1)
				return xaBeX64EmitEdgeCopiesMovs(tmovs, tbref, airFn, ctx, __th_2)
			}()
			if ((!(nextBid == nil)) && (tbid == nextBid) && (!alTruthy(fecP))) {
				return st1
			} else {
				return xaBeX64Emit([]any{7, tlbl}, st1)
			}
		} else {
			return s1
		}
	}()
	if alTruthy(fecP) {
		st2 := func() any {
			__th_1 := s2
			__th_2 := xaBeX64Emit([]any{0, fEdge}, __th_1)
			return xaBeX64EmitEdgeCopiesMovs(fmovs, fbref, airFn, ctx, __th_2)
		}()
		if ((!(nextBid == nil)) && (fbid == nextBid)) {
			return st2
		} else {
			return xaBeX64Emit([]any{7, flbl}, st2)
		}
	} else {
		return s2
	}
}

// Count vreg uses inside a `blk-ref` or `sw-arm` without allocating a worklist.
// local
// !unique: m: !map, -> !map
func xaBeX64CountBargs(ops any, m map[any]any) map[any]any {
	if (ops == nil) {
		return m
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			vn := xaAirVOpArg1(op)
			c := alGet(m, vn)
			return xaBeX64CountBargs(
				alTail(ops),
				alPut(m, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else {
			return xaBeX64CountBargs(alTail(ops), m)
		}
	}
}

// Direct traversal counting vreg occurrences across operands, block refs, and switch arms.
// local
// !unique: m: !map, -> !map
func xaBeX64CountOpsWl(wl any, m map[any]any) map[any]any {
	if (wl == nil) {
		return m
	} else {
		op := alHead(wl)
		rest := alTail(wl)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("var")) {
			vn := xaAirVOpArg1(op)
			c := alGet(m, vn)
			return xaBeX64CountOpsWl(
				rest,
				alPut(m, vn, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
			)
		} else if alEq(tag, alSym("blk-ref")) {
			bargs := xaAirVOpArg2(op)
			return xaBeX64CountOpsWl(
				rest,
				func() any { if (bargs == nil) { return m }; return xaBeX64CountBargs(bargs, m) }(),
			)
		} else if alEq(tag, alSym("sw-arm")) {
			bargs := xaAirVOpArg2(xaAirVOpArg2(op))
			return xaBeX64CountOpsWl(
				rest,
				func() any { if (bargs == nil) { return m }; return xaBeX64CountBargs(bargs, m) }(),
			)
		} else {
			return xaBeX64CountOpsWl(rest, m)
		}
	}
}

// Accumulate vreg use counts across all instructions in a block.
// local
// !unique: m: !map, -> !map
func xaBeX64CountInstsUses(insts any, i any, n any, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaBeX64CountInstsUses(insts, alWrap((i + 1)), n, xaBeX64CountOpsWl(xaAirInstArgs(ins), m))
	}
}

// Compute per-vreg use counts across a whole function to identify single-use compare/ovf flags for branch fusion.
// local
// !unique: m: !map
func xaBeX64CountFnUsesBlks(blks any, i any, n any, m map[any]any) map[any]any {
	if (i >= n) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		var m1 map[any]any = xaBeX64CountInstsUses(insts, 0, xaAirVNinsts(insts), m) // !unique
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaBeX64CountFnUsesBlks(blks, alWrap((i + 1)), n, m1)
		} else {
			return xaBeX64CountFnUsesBlks(blks, alWrap((i + 1)), n, xaBeX64CountOpsWl(xaAirTermArgs(tm), m1))
		}
	}
}

// Use count of AIR variable `name` (nil when unused) in a use-count table: `(vec vmap counts)` from
// `xa-be-x64-count-fn-uses` (counts: an i64-vec indexed by vreg id), or a name -> count map.
func xaBeX64UseCnt(ucm any, name any) any {
	if vecp(ucm) {
		vid := xaAirRaVmapGet(alVecRef(ucm, 0), name)
		if (vid == nil) {
			return nil
		} else {
			c := alVecRef(alVecRef(ucm, 1), vid)
			if (c == 0) {
				return nil
			} else {
				return c
			}
		}
	} else {
		return alGet(ucm, name)
	}
}

// Counts one use of variable `vn` in slot `vid` of `cv`, or flags slot `nv` for a name without a vreg id.
// local
// !unique: cv: !i64-vec, -> !i64-vec
func xaBeX64UcntOne(vn any, vmap any, nv int64, cv []int64) []int64 {
	vid := xaAirRaVmapGet(vmap, vn)
	if (numberp(vid) && (vid >= 0) && (vid < nv)) {
		return i64VecSet(cv, vid, alWrap((alVecRef(cv, vid) + 1)))
	} else {
		return i64VecSet(cv, nv, 1)
	}
}

// xa-be-x64-count-bargs over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
func xaBeX64UcntBargs(ops any, vmap any, nv int64, cv []int64) []int64 {
	if (ops == nil) {
		return cv
	} else {
		op := alHead(ops)
		if alEq(xaAirVOpTag(op), alSym("var")) {
			return xaBeX64UcntBargs(alTail(ops), vmap, nv, xaBeX64UcntOne(xaAirVOpArg1(op), vmap, nv, cv))
		} else {
			return xaBeX64UcntBargs(alTail(ops), vmap, nv, cv)
		}
	}
}

// xa-be-x64-count-ops-wl over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
func xaBeX64UcntOps(wl any, vmap any, nv int64, cv []int64) []int64 {
	if (wl == nil) {
		return cv
	} else {
		op := alHead(wl)
		rest := alTail(wl)
		tag := xaAirVOpTag(op)
		if alEq(tag, alSym("var")) {
			return xaBeX64UcntOps(rest, vmap, nv, xaBeX64UcntOne(xaAirVOpArg1(op), vmap, nv, cv))
		} else if alEq(tag, alSym("blk-ref")) {
			bargs := xaAirVOpArg2(op)
			return xaBeX64UcntOps(
				rest,
				vmap,
				nv,
				func() any { if (bargs == nil) { return cv }; return xaBeX64UcntBargs(bargs, vmap, nv, cv) }(),
			)
		} else if alEq(tag, alSym("sw-arm")) {
			bargs := xaAirVOpArg2(xaAirVOpArg2(op))
			return xaBeX64UcntOps(
				rest,
				vmap,
				nv,
				func() any { if (bargs == nil) { return cv }; return xaBeX64UcntBargs(bargs, vmap, nv, cv) }(),
			)
		} else {
			return xaBeX64UcntOps(rest, vmap, nv, cv)
		}
	}
}

// xa-be-x64-count-insts-uses over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
func xaBeX64UcntInsts(insts any, i any, n any, vmap any, nv int64, cv []int64) []int64 {
	if (i >= n) {
		return cv
	} else {
		ins := xaAirVInstAt(insts, i)
		return xaBeX64UcntInsts(
			insts,
			alWrap((i + 1)),
			n,
			vmap,
			nv,
			xaBeX64UcntOps(xaAirInstArgs(ins), vmap, nv, cv),
		)
	}
}

// xa-be-x64-count-fn-uses-blks over vreg-id slots.
// local
// !unique: cv: !i64-vec, -> !i64-vec
func xaBeX64UcntBlks(blks any, i any, n any, vmap any, nv int64, cv []int64) []int64 {
	if (i >= n) {
		return cv
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		var cv1 []int64 = xaBeX64UcntInsts(insts, 0, xaAirVNinsts(insts), vmap, nv, cv) // !unique
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaBeX64UcntBlks(blks, alWrap((i + 1)), n, vmap, nv, cv1)
		} else {
			return xaBeX64UcntBlks(
				blks,
				alWrap((i + 1)),
				n,
				vmap,
				nv,
				xaBeX64UcntOps(xaAirTermArgs(tm), vmap, nv, cv1),
			)
		}
	}
}

// Use counts of a function's AIR variables for xa-be-x64-use-cnt: one slot per vreg id of an `nv + 1` slot i64-vec
// filled in place (no allocation, so it stays young) when it fits the dense-table cap and every used name has a vreg
// id (slot `nv` flags one that does not), else the name -> count map of xa-be-x64-count-fn-uses-blks.
func xaBeX64CountFnUses(blks any, nblks any, vmap any, nv any) any {
	if ((nv <= 0) || (nv >= xaBeX64LiveVidsCap())) {
		return xaBeX64CountFnUsesBlks(blks, 0, nblks, map[any]any{})
	} else {
		cv := xaBeX64UcntBlks(blks, 0, nblks, vmap, nv, i64VecMake(alWrap((nv + 1)), 0))
		if (alVecRef(cv, nv) == 0) {
			return []any{vmap, cv}
		} else {
			return xaBeX64CountFnUsesBlks(blks, 0, nblks, map[any]any{})
		}
	}
}

// Count occurrences of variable `cname` in a block-reference argument list.
func xaBeX64BrefVarCountLoop(cname any, ops any, acc any) any {
	if (ops == nil) {
		return acc
	} else {
		op := alHead(ops)
		return xaBeX64BrefVarCountLoop(
			cname,
			alTail(ops),
			func() any { if (alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), cname)) { return alWrap((acc + 1)) }; return acc }(),
		)
	}
}

// Check that substituting an integer constant for `cname` in edge arguments never feeds a `val`-typed block parameter.
func xaBeX64BrefSubstSafeLoop(cname any, bparams any, ops any) any {
	if ((bparams == nil) || (ops == nil)) {
		return true
	} else if (alEq(xaAirVOpTag(alHead(ops)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(ops)), cname) &&
		alTruthy(xaAirVTypeIsP(xaAirVParamType(alHead(bparams)), "val"))) {
		return nil
	} else {
		return xaBeX64BrefSubstSafeLoop(cname, alTail(bparams), alTail(ops))
	}
}

// Check whether replacing condition variable `cname` with a boolean immediate in `bref` is type-safe for its target block.
func xaBeX64BrefSubstSafeP(cname any, bref any, airFn any, bmap any) any {
	bname := xaAirVOpArg1(bref)
	bargs := xaAirVOpArg2(bref)
	if (bargs == nil) {
		return true
	} else {
		dstBid := alGet(bmap, bname)
		dblk := xaAirVBlkAt(xaAirFnBlocks(airFn), dstBid)
		return xaBeX64BrefSubstSafeLoop(cname, xaAirBlkParams(dblk), bargs)
	}
}

// Replace every variable reference to `cname` in an edge argument list with `(imm-i imm-val)`.
func xaBeX64BrefSubstArgs(cname any, immVal any, ops any, acc any) any {
	if (ops == nil) {
		return reverse(acc)
	} else {
		op := alHead(ops)
		return xaBeX64BrefSubstArgs(
			cname,
			immVal,
			alTail(ops),
			alCons(func() any { if (alEq(xaAirVOpTag(op), alSym("var")) && alEqual(xaAirVOpArg1(op), cname)) { return []any{alSym("imm-i"), immVal} }; return op }(), acc),
		)
	}
}

// Substitute known branch condition value `imm-val` for `cname` inside a block reference's arguments.
func xaBeX64BrefSubst(cname any, immVal any, bref any) any {
	bargs := xaAirVOpArg2(bref)
	if (bargs == nil) {
		return bref
	} else {
		return []any{alSym("blk-ref"), xaAirVOpArg1(bref), xaBeX64BrefSubstArgs(cname, immVal, bargs, nil)}
	}
}

// Low-bit mask m = 2^n - 1 (1 <= m <= 127) whose `test` stays the compact imm8 form, as a predicate.
func xaBeX64LowMaskP(m any) any {
	__xar_case_k := m
	switch __xar_case_k {
	case 1, 3, 7, 15, 31, 63, 127:
		return true
	default:
		return nil
	}
}

// Recognize a single-use `t = l.and x m` (64-bit, low-bit mask m, x a vreg) compared by `l.eq`/`l.ne` against a
// nonzero k with k <= m. `(x & m) == k` holds exactly when `((x - k) & m) == 0`, so the tag check lowers to
// `lea s, [x - k]; test s, m` (one instruction less than `mov`/`and`/`cmp`, and `x` stays intact for copy
// propagation). Returns `(list 'lea cc x-op k m t-name)` or nil.
func xaBeX64AndTagInfo(prevIns any, lastIns any, useCntM any) any {
	pop0 := xaAirInstOp(prevIns)
	pop := func() any { if stringp(pop0) { return pop0 }; return alStr(pop0) }()
	largs := func() any { if alEqual(pop, "l.and") { return xaAirInstArgs(lastIns) }; return nil }()
	la0 := nth(0, largs)
	la1 := nth(1, largs)
	tk := func() any {
		if (largs == nil) {
			return nil
		} else if (alEq(xaAirVOpTag(la0), alSym("var")) && alEq(xaAirVOpTag(la1), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(la0), xaAirVOpArg1(la1))
		} else if (alEq(xaAirVOpTag(la1), alSym("var")) && alEq(xaAirVOpTag(la0), alSym("imm-i"))) {
			return alCons(xaAirVOpArg1(la1), xaAirVOpArg1(la0))
		} else {
			return nil
		}
	}()
	pdsts := func() any { if (tk == nil) { return nil }; return xaAirInstDsts(prevIns) }()
	if ((tk == nil) ||
		(!numberp(alTail(tk))) ||
		(!(alEqual(xaBeX64UseCnt(useCntM, alHead(tk)), 1))) ||
		(!(pairp(pdsts) &&
			(alTail(pdsts) == nil) &&
			alEqual(xaAirVDstName(alHead(pdsts)), alHead(tk)) &&
			alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(pdsts)))))))) {
		return nil
	} else {
		k := alTail(tk)
		pargs := xaAirInstArgs(prevIns)
		p0 := nth(0, pargs)
		p1 := nth(1, pargs)
		xm := func() any {
			if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("imm-i"))) {
				return alCons(p0, xaAirVOpArg1(p1))
			} else if (alEq(xaAirVOpTag(p1), alSym("var")) && alEq(xaAirVOpTag(p0), alSym("imm-i"))) {
				return alCons(p1, xaAirVOpArg1(p0))
			} else {
				return nil
			}
		}()
		if ((!(xm == nil)) &&
			numberp(alTail(xm)) &&
			alTruthy(xaBeX64LowMaskP(alTail(xm))) &&
			(k >= 1) &&
			(k <= alTail(xm))) {
			return []any{
				alSym("lea"),
				func() any { if alEqual(alStr(xaAirInstOp(lastIns)), "l.eq") { return "e" }; return "ne" }(),
				alHead(xm),
				k,
				alTail(xm),
				alHead(tk),
			}
		} else {
			return nil
		}
	}
}

// Check if (l.and ...) + (l.eq/l.ne t 0) can fuse into a single x86 test + jcc; a compare against a nonzero
// constant falls back to the `lea`+`test` form of `xa-be-x64-and-tag-info`.
func xaBeX64AndTestInfo(prevIns any, lastIns any, useCntM any, locMap any, vmap any, fr any) any {
	lop0 := xaAirInstOp(lastIns)
	lop := func() any { if stringp(lop0) { return lop0 }; return alStr(lop0) }()
	if (!(alEqual(lop, "l.eq") || alEqual(lop, "l.ne"))) {
		return nil
	} else {
		largs := xaAirInstArgs(lastIns)
		la0 := nth(0, largs)
		la1 := nth(1, largs)
		tname := func() any {
			if (alEq(xaAirVOpTag(la0), alSym("var")) &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la1), 0)) {
				return xaAirVOpArg1(la0)
			} else if (alEq(xaAirVOpTag(la1), alSym("var")) &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la0), 0)) {
				return xaAirVOpArg1(la1)
			} else {
				return nil
			}
		}()
		pop0 := xaAirInstOp(prevIns)
		pop := func() any { if stringp(pop0) { return pop0 }; return alStr(pop0) }()
		if ((tname == nil) || (!(alEqual(xaBeX64UseCnt(useCntM, tname), 1))) || (!(alEqual(pop, "l.and")))) {
			if (tname == nil) {
				return xaBeX64AndTagInfo(prevIns, lastIns, useCntM)
			} else {
				return nil
			}
		} else {
			pdsts := xaAirInstDsts(prevIns)
			if (!(pairp(pdsts) &&
				(alTail(pdsts) == nil) &&
				alEqual(xaAirVDstName(alHead(pdsts)), tname) &&
				alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(pdsts))))))) {
				return nil
			} else {
				pargs := xaAirInstArgs(prevIns)
				p0 := nth(0, pargs)
				p1 := nth(1, pargs)
				cc := func() any { if alEqual(lop, "l.eq") { return "e" }; return "ne" }()
				if (alEq(xaAirVOpTag(p1), alSym("imm-i")) && alTruthy(xaBeX64I32Fits(xaAirVOpArg1(p1)))) {
					return []any{alSym("imm"), cc, p0, xaAirVOpArg1(p1)}
				} else if (alEq(xaAirVOpTag(p0), alSym("imm-i")) && alTruthy(xaBeX64I32Fits(xaAirVOpArg1(p0)))) {
					return []any{alSym("imm"), cc, p1, xaAirVOpArg1(p0)}
				} else if (alEq(xaAirVOpTag(p1), alSym("imm-i")) && alEq(xaAirVOpTag(p0), alSym("var")) && (!(fr == nil))) {
					g0 := xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p0), locMap, vmap, fr))
					if (g0 >= 0) {
						return []any{alSym("imm64"), cc, g0, xaAirVOpArg1(p1)}
					} else {
						return nil
					}
				} else if (alEq(xaAirVOpTag(p0), alSym("imm-i")) && alEq(xaAirVOpTag(p1), alSym("var")) && (!(fr == nil))) {
					g1 := xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p1), locMap, vmap, fr))
					if (g1 >= 0) {
						return []any{alSym("imm64"), cc, g1, xaAirVOpArg1(p0)}
					} else {
						return nil
					}
				} else if (alEq(xaAirVOpTag(p0), alSym("var")) && alEq(xaAirVOpTag(p1), alSym("var"))) {
					g0 := xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p0), locMap, vmap, fr))
					g1 := xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(p1), locMap, vmap, fr))
					if ((g0 >= 0) && (g1 >= 0)) {
						return []any{alSym("rr"), cc, g0, g1}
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

// Returns 0 (not fusible), 1 (1-insn cmp/fcmp/ovf+br), 2 (2-insn l.and + l.eq/ne 0 + br) or 3 (2-insn inline TC-window
// probe `call.rt rt_w1d_vec_writable|rt_w1d_in_nursery` + l.eq/ne 0 + br, `xa-be-x64-wr-test-info`).
// When from-bjoin-p is true, tbref/fbref came from a bool-join block J (not exclusively this block),
// so edge-arg substitution is disallowed and uc == 1 is required strictly.
func xaBeX64FusibleBrKind(insts any, ni any, term any, useCntM any, airFn any, ctx any, fromBjoinP any) any {
	if ((ni <= 0) ||
		(term == nil) ||
		alTruthy(func() any {
			top := xaAirTermOp(term)
			return (!(alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "br")))
		}())) {
		return 0
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return 0
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			uc := xaBeX64UseCnt(useCntM, cname)
			tbref := nth(1, targs)
			fbref := nth(2, targs)
			ntUses := func() any { if alTruthy(fromBjoinP) { return 0 }; return xaBeX64BrefVarCountLoop(cname, xaAirVOpArg2(tbref), 0) }()
			nfUses := func() any { if alTruthy(fromBjoinP) { return 0 }; return xaBeX64BrefVarCountLoop(cname, xaAirVOpArg2(fbref), 0) }()
			nEdge := alWrap((ntUses + nfUses))
			if ((uc == nil) || (!(uc == alWrap((1 + nEdge))))) {
				return 0
			} else if ((nEdge > 0) &&
				((!(alTruthy(xaBeX64BrefSubstSafeP(cname, tbref, airFn, alAt(ctx, 7))))) ||
					(!(alTruthy(xaBeX64BrefSubstSafeP(cname, fbref, airFn, alAt(ctx, 7))))))) {
				return 0
			} else {
				lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
				lop0 := xaAirInstOp(lastIns)
				lop := func() any { if stringp(lop0) { return lop0 }; return alStr(lop0) }()
				ldsts := xaAirInstDsts(lastIns)
				if ((ni >= 2) &&
					(alEqual(lop, "l.ne") || alEqual(lop, "l.eq")) &&
					(!(alEqual(xaAirVOpArg1(tbref), xaAirVOpArg1(fbref)))) &&
					pairp(ldsts) &&
					(alTail(ldsts) == nil) &&
					alEqual(xaAirVDstName(alHead(ldsts)), cname) &&
					(!(xaBeX64WrTestInfo(xaAirVInstAt(insts, alWrap((ni - 2))), lastIns, useCntM) == nil))) {
					return 3
				} else if (alTruthy(xaBeX64CmpOpP(lop)) || alEqual(lop, "l.fcmp")) {
					if (pairp(ldsts) && (alTail(ldsts) == nil) && alEqual(xaAirVDstName(alHead(ldsts)), cname)) {
						if ((ni >= 2) &&
							(!(xaBeX64AndTestInfo(
								xaAirVInstAt(insts, alWrap((ni - 2))),
								lastIns,
								useCntM,
								alAt(ctx, 2),
								alAt(ctx, 3),
								alAt(ctx, 4),
							) == nil))) {
							return 2
						} else {
							return 1
						}
					} else {
						return 0
					}
				} else if (alEqual(lop, "l.add.ovf") ||
					alEqual(lop, "l.sub.ovf") ||
					alEqual(lop, "l.mul.ovf") ||
					alEqual(lop, "l.add.c") ||
					alEqual(lop, "l.sub.c")) {
					if (pairp(ldsts) && pairp(alTail(ldsts)) && alEqual(xaAirVDstName(nth(1, ldsts)), cname)) {
						return 1
					} else {
						return 0
					}
				} else if alEqual(lop, "l.cas") {
					if (pairp(ldsts) &&
						pairp(alTail(ldsts)) &&
						alEqual(xaAirVDstName(nth(1, ldsts)), cname) &&
						alTruthy(xaBeX64Cas64P(lastIns))) {
						return 1
					} else {
						return 0
					}
				} else {
					return 0
				}
			}
		}
	}
}

// Check if a block's `br` consumes a single-use flag produced by the immediately preceding cmp/fcmp/ovf/cas op.
func xaBeX64FusibleBrP(insts any, ni any, term any, useCntM any) any {
	if ((ni <= 0) ||
		(term == nil) ||
		alTruthy(func() any {
			top := xaAirTermOp(term)
			return (!(alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "br")))
		}())) {
		return nil
	} else {
		targs := xaAirTermArgs(term)
		if ((targs == nil) || (!(alEq(xaAirVOpTag(alHead(targs)), alSym("var"))))) {
			return nil
		} else {
			cname := xaAirVOpArg1(alHead(targs))
			uc := xaBeX64UseCnt(useCntM, cname)
			if ((uc == nil) || (!(uc == 1))) {
				return nil
			} else {
				lastIns := xaAirVInstAt(insts, alWrap((ni - 1)))
				lop0 := xaAirInstOp(lastIns)
				lop := func() any { if stringp(lop0) { return lop0 }; return alStr(lop0) }()
				ldsts := xaAirInstDsts(lastIns)
				if (alTruthy(xaBeX64CmpOpP(lop)) || alEqual(lop, "l.fcmp")) {
					return (pairp(ldsts) && (alTail(ldsts) == nil) && alEqual(xaAirVDstName(alHead(ldsts)), cname))
				} else if (alEqual(lop, "l.add.ovf") ||
					alEqual(lop, "l.sub.ovf") ||
					alEqual(lop, "l.mul.ovf") ||
					alEqual(lop, "l.add.c") ||
					alEqual(lop, "l.sub.c")) {
					return (pairp(ldsts) && pairp(alTail(ldsts)) && alEqual(xaAirVDstName(nth(1, ldsts)), cname))
				} else if alEqual(lop, "l.cas") {
					return alAnd(
						pairp(ldsts),
						func() any {
							return alAnd(
								pairp(alTail(ldsts)),
								func() any {
									return alAnd(
										alEqual(xaAirVDstName(nth(1, ldsts)), cname),
										func() any {
											return xaBeX64Cas64P(lastIns)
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
}

// Lower a fused `l.and` + `l.eq`/`l.ne 0` + `br` sequence directly into x86-64 `test` and conditional jump.
func xaBeX64LowerFusedAndBr(bid any, prevIns any, lastIns any, term any, nextBid any, airFn any, ctx any, st any) any {
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeX64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeX64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	tinfo := xaBeX64AndTestInfo(prevIns, lastIns, alAt(ctx, 8), locMap, vmap, fr)
	kind := nth(0, tinfo)
	cc := nth(1, tinfo)
	st1 := func() any {
		if alEq(kind, alSym("lea")) {
			opX := nth(2, tinfo)
			k := nth(3, tinfo)
			mask := nth(4, tinfo)
			sg0 := xaBeX64OpGprId(xaBeX64VregLoc(nth(5, tinfo), locMap, vmap, fr))
			xg := xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opX), locMap, vmap, fr))
			sg := func() any { if ((sg0 >= 0) && (!(sg0 == 4)) && (!(sg0 == 5)) && (!(sg0 == xg))) { return sg0 }; return 11 }()
			if ((xg >= 0) && (!(xg == 4))) {
				__th_1 := st
				__th_2 := xaBeX64Emit([]any{14, sg, xg, alWrap((0 - k))}, __th_1)
				return xaBeX64Emit([]any{13, sg, mask}, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opX, sg, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeX64Emit([]any{14, sg, sg, alWrap((0 - k))}, __th_2)
				return xaBeX64Emit([]any{13, sg, mask}, __th_3)
			}
		} else if alEq(kind, alSym("imm")) {
			opX := nth(2, tinfo)
			mask := nth(3, tinfo)
			xg := func() any { if alEq(xaAirVOpTag(opX), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opX), locMap, vmap, fr)) }; return -1 }()
			if (xg >= 0) {
				return xaBeX64Emit([]any{13, xg, mask}, st)
			} else {
				__th_1 := st
				__th_2 := xaBeX64LoadOpGpr(opX, 11, locMap, vmap, fr, nil, dataMap, __th_1)
				return xaBeX64Emit([]any{13, 11, mask}, __th_2)
			}
		} else if alEq(kind, alSym("imm64")) {
			__th_1 := st
			__th_2 := xaBeX64Emit([]any{4, 11, nth(3, tinfo)}, __th_1)
			return xaBeX64Emit([]any{28, nth(2, tinfo), 11}, __th_2)
		} else {
			return xaBeX64Emit([]any{28, nth(2, tinfo), nth(3, tinfo)}, st)
		}
	}()
	return xaBeX64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st1)
}

// Recognize the inline TC-window probe `w = call.rt rt_w1d_vec_writable|rt_w1d_in_nursery(obj)` (single use) tested
// by `l.ne w 0` / `l.eq w 0` (either operand order) as the last two instructions of a block, so its `br` lowers to
// direct jumps (`xa-be-x64-lower-fused-wr-br`). Returns `(list vw-p eq-p obj-op)` or nil.
func xaBeX64WrTestInfo(prevIns any, lastIns any, useCntM any) any {
	lop0 := xaAirInstOp(lastIns)
	lop := func() any { if stringp(lop0) { return lop0 }; return alStr(lop0) }()
	pop0 := xaAirInstOp(prevIns)
	pop := func() any { if stringp(pop0) { return pop0 }; return alStr(pop0) }()
	if (!((alEqual(lop, "l.eq") || alEqual(lop, "l.ne")) && alEqual(pop, "call.rt"))) {
		return nil
	} else {
		largs := xaAirInstArgs(lastIns)
		la0 := nth(0, largs)
		la1 := nth(1, largs)
		wname := func() any {
			if (alEq(xaAirVOpTag(la0), alSym("var")) &&
				alEq(xaAirVOpTag(la1), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la1), 0)) {
				return xaAirVOpArg1(la0)
			} else if (alEq(xaAirVOpTag(la1), alSym("var")) &&
				alEq(xaAirVOpTag(la0), alSym("imm-i")) &&
				alEqual(xaAirVOpArg1(la0), 0)) {
				return xaAirVOpArg1(la1)
			} else {
				return nil
			}
		}()
		pargs := xaAirInstArgs(prevIns)
		pdsts := xaAirInstDsts(prevIns)
		rtn := xaAirVCalleeName(pargs)
		if ((!(wname == nil)) &&
			(xaListLen(largs) == 2) &&
			(alEqual(rtn, "rt_w1d_vec_writable") || alEqual(rtn, "rt_w1d_in_nursery")) &&
			(xaListLen(pargs) == 2) &&
			pairp(pdsts) &&
			(alTail(pdsts) == nil) &&
			alEqual(xaAirVDstName(alHead(pdsts)), wname) &&
			alEqual(xaBeX64UseCnt(useCntM, wname), 1)) {
			return []any{alEqual(rtn, "rt_w1d_vec_writable"), alEqual(lop, "l.eq"), nth(1, pargs)}
		} else {
			return nil
		}
	}
}

// Lower a fused TC-window probe + `l.eq`/`l.ne 0` + `br` (fusible kind 3) as direct jumps: the probe's miss edge
// (an out-of-line copy stub when the edge carries block arguments) and its writable edge (copies inline after the hot
// nursery window), so neither the probe's 0/1 result nor the b1 compare is materialized.
func xaBeX64LowerFusedWrBr(bid any, prevIns any, lastIns any, term any, nextBid any, airFn any, ctx any, st any) any {
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref0 := xaBeX64BrefSubst(cname, 1, nth(1, targs))
	fbref0 := xaBeX64BrefSubst(cname, 0, nth(2, targs))
	info := xaBeX64WrTestInfo(prevIns, lastIns, alAt(ctx, 8))
	eqP := nth(1, info)
	bjoinM := alAt(ctx, 9)
	wbref1 := func() any { if alTruthy(eqP) { return fbref0 }; return tbref0 }()
	nbref1 := func() any { if alTruthy(eqP) { return tbref0 }; return fbref0 }()
	wbref := func() any { if (bjoinM == nil) { return wbref1 }; return xaBeX64ResolveBref(wbref1, bjoinM, 6) }()
	nbref := func() any { if (bjoinM == nil) { return nbref1 }; return xaBeX64ResolveBref(nbref1, bjoinM, 6) }()
	wbid := alGet(alAt(ctx, 7), xaAirVOpArg1(wbref))
	nbid := alGet(alAt(ctx, 7), xaAirVOpArg1(nbref))
	wlbl := xaBeX64BlockLabel(alAt(ctx, 6), wbid)
	nlbl := xaBeX64BlockLabel(alAt(ctx, 6), nbid)
	wmovs := xaBeX64BrefEdgeMovs(wbref, airFn, ctx)
	nmovs := xaBeX64BrefEdgeMovs(nbref, airFn, ctx)
	wecP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(wbref)),
		func() any {
			return (pairp(wmovs) || pairp(xaBeX64BackedgeScrubLocs(wbref, airFn, ctx)))
		},
	)
	necP := alOr(
		xaBeX64EdgeHasConstP(xaAirVOpArg2(nbref)),
		func() any {
			return (pairp(nmovs) || pairp(xaBeX64BackedgeScrubLocs(nbref, airFn, ctx)))
		},
	)
	nr := func() any { if alTruthy(necP) { return xaBeX64NewLbl(".Lvwn_", st) }; return alCons(nlbl, st) }()
	st1 := func() any { if alTruthy(necP) { return xaBeX64EmitColdEdgeStub(alHead(nr), nmovs, nbref, nlbl, airFn, ctx, alTail(nr)) }; return alTail(nr) }()
	wr := func() any { if alTruthy(wecP) { return xaBeX64NewLbl(".Lvww_", st1) }; return alCons(wlbl, st1) }()
	wNextP := ((!(nextBid == nil)) && (wbid == nextBid))
	st2 := xaBeX64EmitWrProbeBr(
		nth(0, info),
		nth(2, info),
		alHead(wr),
		alHead(nr),
		alOr(wecP, func() any { return wNextP }),
		alAt(ctx, 2),
		alAt(ctx, 3),
		alAt(ctx, 4),
		alAt(ctx, 1),
		alTail(wr),
	)
	if alTruthy(wecP) {
		st3 := func() any {
			__th_1 := st2
			__th_2 := xaBeX64Emit([]any{0, alHead(wr)}, __th_1)
			return xaBeX64EmitEdgeCopiesMovs(wmovs, wbref, airFn, ctx, __th_2)
		}()
		if alTruthy(wNextP) {
			return st3
		} else {
			return xaBeX64Emit([]any{7, wlbl}, st3)
		}
	} else {
		return st2
	}
}

// Lower a fused compare/fcmp/ovf + `br` pair directly from RFLAGS without materializing a b1 boolean.
func xaBeX64LowerFusedBr(bid any, lastIns any, term any, nextBid any, airFn any, ctx any, st any) any {
	lop0 := xaAirInstOp(lastIns)
	lop := func() any { if stringp(lop0) { return lop0 }; return alStr(lop0) }()
	largs := xaAirInstArgs(lastIns)
	ldsts := xaAirInstDsts(lastIns)
	targs := xaAirTermArgs(term)
	cname := xaAirVOpArg1(alHead(targs))
	tbref := xaBeX64BrefSubst(cname, 1, nth(1, targs))
	fbref := xaBeX64BrefSubst(cname, 0, nth(2, targs))
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	valtbl := xaAirFnValtbl(airFn)
	if alTruthy(xaBeX64CmpOpP(lop)) {
		cc0 := xaBeX64CmpOpCc(lop)
		cres := xaBeX64EmitCmpFlagsCc(cc0, nil, nth(0, largs), nth(1, largs), locMap, vmap, fr, dataMap, st)
		return xaBeX64EmitCcBr(alHead(cres), bid, tbref, fbref, nextBid, airFn, ctx, alTail(cres))
	} else if alEqual(lop, "l.fcmp") {
		fres := xaBeX64EmitFcmpFlags(largs, valtbl, locMap, vmap, fr, dataMap, st)
		pred := alHead(fres)
		st1 := alTail(fres)
		if (alEqual(pred, "oeq") ||
			alEqual(pred, "eq") ||
			alEqual(pred, "une") ||
			alEqual(pred, "ne") ||
			alEqual(pred, "ord") ||
			alEqual(pred, "uno")) {
			return xaBeX64EmitFcmp2Br(pred, bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if alEqual(pred, "ueq") {
			return xaBeX64EmitCcBr("e", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if alEqual(pred, "one") {
			return xaBeX64EmitCcBr("ne", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if (alEqual(pred, "ult") || alEqual(pred, "ugt")) {
			return xaBeX64EmitCcBr("b", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if (alEqual(pred, "ule") || alEqual(pred, "uge")) {
			return xaBeX64EmitCcBr("be", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else if (alEqual(pred, "ole") || alEqual(pred, "le") || alEqual(pred, "oge") || alEqual(pred, "ge")) {
			return xaBeX64EmitCcBr("ae", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		} else {
			return xaBeX64EmitCcBr("a", bid, tbref, fbref, nextBid, airFn, ctx, st1)
		}
	} else if alEqual(lop, "l.cas") {
		hasTy := (pairp(largs) && alEq(xaAirVOpTag(alHead(largs)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasTy) { return alTail(largs) }; return largs }()
		d0Xloc := xaBeX64VregLoc(xaAirVDstName(alHead(ldsts)), locMap, vmap, fr)
		st1 := xaBeX64EmitCas64Core(
			d0Xloc,
			nth(0, rem),
			nth(1, rem),
			nth(2, rem),
			nth(3, rem),
			locMap,
			vmap,
			fr,
			dataMap,
			st,
		)
		return xaBeX64EmitCcBr("e", bid, tbref, fbref, nextBid, airFn, ctx, st1)
	} else {
		d0Xloc := xaBeX64VregLoc(xaAirVDstName(alHead(ldsts)), locMap, vmap, fr)
		rrOp := func() any {
			if (alEqual(lop, "l.add.ovf") || alEqual(lop, "l.add.c")) {
				return 23
			} else if (alEqual(lop, "l.sub.ovf") || alEqual(lop, "l.sub.c")) {
				return 24
			} else {
				return 37
			}
		}()
		cc := func() any { if (alEqual(lop, "l.add.c") || alEqual(lop, "l.sub.c")) { return "b" }; return "o" }()
		st1 := xaBeX64EmitAluOvfCore(
			rrOp,
			cc,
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
		return xaBeX64EmitCcBr(cc, bid, tbref, fbref, nextBid, airFn, ctx, st1)
	}
}

// Return true if any block in `blks` carries the `"handler"` attribute (local `xa-try` catch landing pad).
func xaBeX64FnHasHandlerP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blks, i)), "handler")) {
		return true
	} else {
		return xaBeX64FnHasHandlerP(blks, alWrap((i + 1)), n)
	}
}

// Nil-fill counted GC spill slots `s .. lim - 1` inside a cold noreturn `(trap user ...)` block after staging
// its `argv` so `xa-gcd-run` kills those slots locally instead of nil-filling them in the hot function prologue.
func xaBeX64EmitNilGcRange(s any, lim any, st any) any {
	if (s >= lim) {
		return st
	} else {
		return xaBeX64EmitNilGcRange(
			alWrap((s + 1)),
			lim,
			xaBeX64Emit([]any{142, 5, xaBeX64GcSlotOff(s), 7}, st),
		)
	}
}

// Emit an x86-64 inline trap call, establishing an rbp frame first when frameless so backtraces include the leaf.
func xaBeX64EmitTrapCall(lbl any, fr any, st any) any {
	st1 := func() any { if alTruthy(xaBeX64FrFramelessP(fr)) { return xaBeX64EmitSeq([]any{[]any{18, 5}, []any{1, 5, 4}}, st) }; return st }()
	return xaBeX64EmitSeq([]any{[]any{9, lbl}, []any{75}}, st1)
}

// Emit a cold-path x86-64 trap call with a minimal rbp frame when frameless so backtraces preserve the trapping leaf.
func xaBeX64EmitTrapCallCold(lbl any, fr any, st any) any {
	st1 := func() any { if alTruthy(xaBeX64FrFramelessP(fr)) { return xaBeX64EmitCold([]any{1, 5, 4}, xaBeX64EmitCold([]any{18, 5}, st)) }; return st }()
	return xaBeX64EmitCold([]any{75}, xaBeX64EmitCold([]any{9, lbl}, st1))
}

// Map an AIR trap kind (type, bounds, div0, arity, overflow, cap, stack, fuel, oom, etc.) to its runtime trap symbol.
func xaBeX64TrapLabel(kind any) any {
	__xar_case_k := kind
	switch __xar_case_k {
	case "type":
		return "rt_err_type"
	case "pair":
		return "rt_err_pair"
	case "int":
		return "rt_err_not_num"
	case "i64":
		return "rt_err_i64_val"
	case "bounds":
		return "rt_prim_oob"
	case "div0":
		return "rt_div_zero"
	case "arity":
		return "rt_err_arity"
	case "overflow":
		return "rt_err_i64raw_ovf"
	case "cap":
		return "rt_sb_cap_err"
	case "stack":
		return "rt_sb_stack_err"
	case "fuel":
		return "rt_sandbox_fuel_err"
	case "oom":
		return "rt_gc_oom"
	default:
		return "rt_err_type"
	}
}

// Lower all AIR block terminators (jump, br, switch, ret, tailcall/*, h.catch-ret with arena unwind, trap, unreachable).
func xaBeX64LowerTerm(bid any, term any, nextBid any, airFn any, ctx any, st any) any {
	if (term == nil) {
		return st
	} else {
		op0 := xaAirTermOp(term)
		opstr := func() any { if stringp(op0) { return op0 }; return alStr(op0) }()
		args := xaAirTermArgs(term)
		fnLblMap := alAt(ctx, 0)
		dataMap := alAt(ctx, 1)
		locMap := alAt(ctx, 2)
		vmap := alAt(ctx, 3)
		fr := alAt(ctx, 4)
		raRes := alAt(ctx, 5)
		blkLblMap := alAt(ctx, 6)
		bmap := alAt(ctx, 7)
		valtbl := xaAirFnValtbl(airFn)
		pcs := xaAirRaResParcopies(raRes)
		if alEqual(opstr, "jump") {
			return xaBeX64EmitJumpToBref(bid, alHead(args), nextBid, airFn, ctx, st)
		} else if alEqual(opstr, "br") {
			opC := nth(0, args)
			tbref := nth(1, args)
			fbref := nth(2, args)
			cg := func() any { if alEq(xaAirVOpTag(opC), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr)) }; return -1 }()
			stTst := func() any {
				if (cg >= 0) {
					return xaBeX64Emit([]any{28, cg, cg}, st)
				} else {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opC, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64Emit([]any{28, 11, 11}, __th_2)
				}
			}()
			return xaBeX64EmitCcBr("ne", bid, tbref, fbref, nextBid, airFn, ctx, stTst)
		} else if alEqual(opstr, "switch") {
			jinfo := xaBeX64SwitchJtblInfoFn(airFn, args, valtbl)
			if (!(jinfo == nil)) {
				return xaBeX64EmitSwitchJtbl(bid, jinfo, nextBid, airFn, ctx, st)
			} else {
				opScrut := alHead(args)
				sty := xaAirVOpType(opScrut, valtbl)
				scrutValP := xaAirVTypeIsP(sty, "val")
				revRest := reverse(alTail(args))
				defBref := alHead(revRest)
				arms := reverse(alTail(revRest))
				return xaBeX64EmitSwitchArms(bid, opScrut, scrutValP, arms, defBref, nextBid, airFn, ctx, st)
			}
		} else if alEqual(opstr, "ret") {
			return xaBeX64EmitRet(args, airFn, ctx, st)
		} else if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
			cname := xaAirVCalleeName(args)
			flbl := xaBeX64FnLbl(cname, fnLblMap)
			tg := xaBeX64RetguardCode(xaAirTermAttrs(term))
			td := func() any { if (alLen(ctx) > 13) { return alVecRef(ctx, 13) }; return nil }()
			st0 := func() any {
				if (!(xaAirIntAbiAttr(term) == nil)) {
					return xaBeX64EmitAbiArgsSetup(
						term,
						alTail(args),
						nil,
						valtbl,
						locMap,
						vmap,
						fr,
						dataMap,
						td,
						true,
						st,
					)
				} else {
					return xaBeX64EmitFixedArgsSetup(alTail(args), nil, valtbl, locMap, vmap, fr, dataMap, st)
				}
			}()
			st1 := func() any {
				__th_1 := st0
				__th_2 := xaBeX64EmitProfExit(fr, __th_1)
				return xaBeX64EmitEpilogue(fr, __th_2)
			}()
			if (tg == nil) {
				return xaBeX64Emit([]any{7, flbl}, st1)
			} else {
				__th_1 := st1
				__th_2 := xaBeX64Emit([]any{15, 11, flbl}, __th_1)
				__th_3 := xaBeX64Emit([]any{4, 0, tg}, __th_2)
				return xaBeX64Emit([]any{7, "rt_tail_guard"}, __th_3)
			}
		} else if alEqual(opstr, "tailcall.clo") {
			return xaBeX64EmitTailcallClo(args, xaAirTermAttrs(term), airFn, ctx, st)
		} else if alEqual(opstr, "tailcall.rt") {
			return xaBeX64LowerTermTailcallRt(args, term, valtbl, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "h.catch-ret") {
			return xaBeX64LowerTermCatchRet(args, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "trap") {
			return xaBeX64LowerTermTrap(args, airFn, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "unreachable") {
			return xaBeX64EmitTrapCall("rt_err_type", fr, st)
		} else {
			panic(alCat("Unknown AIR terminator: ", opstr))
		}
	}
}

// Lower a `tailcall.rt` terminator (variadic RT ABI via (argc, argv_ptr) or SysV fixed-arg ABI).
func xaBeX64LowerTermTailcallRt(args any, term any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	rtName := xaAirVCalleeName(args)
	cargs := alTail(args)
	varP := xaBeX64RtVariadicP(rtName)
	tg := xaBeX64RetguardCode(xaAirTermAttrs(term))
	if alTruthy(varP) {
		argc := xaListLen(cargs)
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64StageArgvLoop(cargs, 0, argc, fr, locMap, vmap, dataMap, __th_1)
			__th_3 := xaBeX64Emit([]any{4, 7, argc}, __th_2)
			__th_4 := xaBeX64Emit(
				func() any { if (argc == 0) { return []any{4, 6, 0} }; return []any{14, 6, 5, xaBeX64StageArgvOff(fr, argc)} }(),
				__th_3,
			)
			__th_5 := xaBeX64Emit([]any{150, 224, 0}, __th_4)
			__th_6 := xaBeX64Emit([]any{9, rtName}, __th_5)
			return xaBeX64ScrubStageSlots(argc, fr, __th_6)
		}()
		if (tg == nil) {
			return xaBeX64EmitMvFwdEpilogue(fr, st1)
		} else {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{4, 11, tg}, __th_1)
			__th_3 := xaBeX64Emit([]any{9, "rt_tail_guard_chk"}, __th_2)
			__th_4 := xaBeX64EmitProfExit(fr, __th_3)
			__th_5 := xaBeX64EmitEpilogue(fr, __th_4)
			return xaBeX64Emit([]any{21}, __th_5)
		}
	} else {
		st1 := func() any {
			__th_1 := st
			__th_2 := xaBeX64EmitFixedArgsSetup(cargs, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeX64EmitProfExit(fr, __th_2)
			return xaBeX64EmitEpilogue(fr, __th_3)
		}()
		if (tg == nil) {
			return xaBeX64Emit([]any{7, rtName}, st1)
		} else {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{15, 11, rtName}, __th_1)
			__th_3 := xaBeX64Emit([]any{4, 0, tg}, __th_2)
			return xaBeX64Emit([]any{7, "rt_tail_guard"}, __th_3)
		}
	}
}

// Emit a list of x86-64 IR instructions sequentially into codegen state `st`.
// local
func xaBeX64EmitSeq(xs any, st any) any {
	if (xs == nil) {
		return st
	} else {
		return xaBeX64EmitSeq(alTail(xs), xaBeX64Emit(alHead(xs), st))
	}
}

// Lower an `h.catch-ret` terminator unwinding active arenas and returning 0/1/N values to the handler.
func xaBeX64LowerTermCatchRet(args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	m := xaListLen(args)
	if (m == 0) {
		return xaBeX64EmitSeq([]any{[]any{150, 224, 0}, []any{4, 7, 7}, []any{7, "rt_unwind_return"}}, st)
	} else if (m == 1) {
		__th_1 := st
		__th_2 := xaBeX64Emit([]any{150, 224, 0}, __th_1)
		__th_3 := xaBeX64LoadOpGpr(alHead(args), 7, locMap, vmap, fr, true, dataMap, __th_2)
		return xaBeX64Emit([]any{7, "rt_unwind_return"}, __th_3)
	} else {
		lnoaR := xaBeX64NewLbl(".Lcrna_", st)
		lnoa := alHead(lnoaR)
		st1 := xaBeX64StoreMvExtra(args, 0, true, locMap, vmap, fr, dataMap, alTail(lnoaR))
		mvPairs := xaBeX64MvRegPairsTyped(args, []any{"rdi", "rdx", "rcx", "r8"}, true, locMap, vmap, nil, nil)
		movs := func() any { if (alHead(mvPairs) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(mvPairs), "r11") }()
		__th_1 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("catch-ret parcopy err: ", nth(1, movs))) }() }; return xaBeX64EmitParcopyMovs(movs, fr, st1) }()
		__th_2 := xaBeX64LoadImmTypedArgs(alTail(mvPairs), locMap, vmap, fr, dataMap, __th_1)
		return xaBeX64EmitSeq(
			[]any{
				[]any{70, 9, 208},
				[]any{10, 9, 0},
				[]any{5, "e", "rt_unwind_return"},
				[]any{70, 0, 65496},
				[]any{10, 0, 0},
				[]any{5, "e", lnoa},
				[]any{18, 7},
				[]any{18, 2},
				[]any{18, 1},
				[]any{18, 8},
				[]any{18, 9},
				[]any{1, 10, 4},
				[]any{31, 4, -16},
				[]any{18, 10},
				[]any{12, 4, 8},
				[]any{2, 7, 9, 8},
				[]any{1, 6, 9},
				[]any{9, "rt_arena_unwind_to"},
				[]any{11, 4, 8},
				[]any{19, 10},
				[]any{1, 4, 10},
				[]any{19, 9},
				[]any{19, 8},
				[]any{19, 1},
				[]any{19, 2},
				[]any{19, 7},
				[]any{0, lnoa},
				[]any{4, 11, m},
				[]any{71, 216, 11},
				[]any{2, 10, 9, 16},
				[]any{71, 224, 10},
				[]any{2, 10, 9, 0},
				[]any{71, 208, 10},
				[]any{2, 5, 9, 8},
				[]any{2, 4, 9, 16},
				[]any{2, 11, 9, 24},
				[]any{1, 0, 7},
				[]any{60, 11},
			},
			__th_2,
		)
	}
}

// Lower a `trap` terminator (user `error` w/ argv, typed `i64`-guard trap w/ bad value, or unary rt_err_* trap).
func xaBeX64LowerTermTrap(args any, airFn any, locMap any, vmap any, fr any, dataMap any, st any) any {
	kind := alStr(xaAirVOpArg1(alHead(args)))
	if alEqual(kind, "leaf_bail") {
		return xaBeX64LeafBailLower(dataMap, st)
	} else if alEqual(kind, "user") {
		targs := alTail(args)
		argc := xaListLen(targs)
		st1 := xaBeX64StageArgvLoop(targs, 0, argc, fr, locMap, vmap, dataMap, st)
		st2 := func() any {
			if ((argc > 0) &&
				alTruthy(xaBeX64FrCountedP(fr)) &&
				alTruthy(xaCmodO2P(nth(2, st1))) &&
				(xaBeX64FrNTot(fr) <= 50) &&
				alTruthy(func() any {
					fblks := xaAirFnBlocks(airFn)
					return (!(alTruthy(xaBeX64FnHasHandlerP(fblks, 0, xaAirVNblks(fblks)))))
				}())) {
				return xaBeX64EmitNilGcRange(xaListLen(xaBeX64FrSavedRoots(fr)), xaBeX64FrStageStart(fr), st1)
			} else {
				return st1
			}
		}()
		__th_1 := st2
		__th_2 := xaBeX64Emit([]any{4, 7, argc}, __th_1)
		__th_3 := xaBeX64Emit(
			func() any { if (argc == 0) { return []any{4, 6, 0} }; return []any{14, 6, 5, xaBeX64StageArgvOff(fr, argc)} }(),
			__th_2,
		)
		return xaBeX64EmitTrapCall("rt_b_error", fr, __th_3)
	} else if (alEqual(kind, "i64") && pairp(alTail(args))) {
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(nth(1, args), 7, locMap, vmap, fr, nil, dataMap, __th_1)
		__th_3 := xaBeX64Emit([]any{1, 6, 7}, __th_2)
		return xaBeX64EmitTrapCall(xaBeX64TrapLabel(kind), fr, __th_3)
	} else {
		return xaBeX64EmitTrapCall(xaBeX64TrapLabel(kind), fr, st)
	}
}

// Gather RA locations, resolved x64 operands, and liveness flags for a catch handler block's parameters.
func xaBeX64CollectHandlerParams(params any, locMap any, vmap any, fr any, raAcc any, xlAcc any, liveAcc any) any {
	if (params == nil) {
		return []any{reverse(raAcc), reverse(xlAcc), reverse(liveAcc)}
	} else {
		pname := xaAirVParamName(alHead(params))
		vid := xaAirRaVmapGet(vmap, pname)
		liveP := xaBeX64LiveVidP(xaBeX64FrLiveM(fr), vid)
		raloc := alGet(locMap, vid)
		xloc := xaBeX64ResolveLoc(raloc, fr)
		return xaBeX64CollectHandlerParams(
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

// Emit catch-handler landing-pad prologue: restore callee-saved roots, scrub non-payload caller-saved regs
// (TC catch pointers and dead thrower regs), and receive caught payloads while clearing the MV marker.
func xaBeX64EmitHandlerEntry(blk any, ctx any, st any) any {
	fr := alAt(ctx, 4)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	params := xaAirBlkParams(blk)
	np := xaListLen(params)
	st0 := xaBeX64RestoreRootsCounted(xaBeX64FrSavedRoots(fr), 0, st)
	st1 := xaBeX64EmitSeq(
		[]any{[]any{163, 6, 6}, []any{163, 7, 7}, []any{163, 9, 9}, []any{163, 10, 10}},
		st0,
	)
	if (np == 0) {
		return xaBeX64EmitSeq(
			[]any{[]any{163, 1, 1}, []any{163, 2, 2}, []any{163, 8, 8}, []any{150, 224, 0}},
			st1,
		)
	} else if (np == 1) {
		p0 := alHead(params)
		pname := xaAirVParamName(p0)
		live0 := xaBeX64VnameLiveP(pname, vmap, xaBeX64FrLiveM(fr))
		st1b := xaBeX64EmitSeq([]any{[]any{163, 1, 1}, []any{163, 2, 2}, []any{163, 8, 8}}, st1)
		st2 := func() any { if alTruthy(live0) { return xaBeX64StoreGpr(xaBeX64VregLoc(pname, locMap, vmap, fr), 0, st1b) }; return st1b }()
		return xaBeX64Emit([]any{150, 224, 0}, st2)
	} else {
		hp := xaBeX64CollectHandlerParams(params, locMap, vmap, fr, nil, nil, nil)
		st2 := xaBeX64EmitMvGprRecvCore(nth(0, hp), nth(1, hp), nth(2, hp), fr, nil, st1)
		return xaBeX64ScrubUnusedMvRegs(nth(1, hp), nth(2, hp), 0, st2)
	}
}

// Classify a narrow l.load*/l.loadx plus the single-use l.zext/l.sext of its result as one fused load: 'zext (emit
// the zero-extending load) or 'sext (the plain movsx/movsxd load already sign-extends to 64 bits), else nil.
func xaBeX64FusibleLoadExtKind(ins0 any, ins1 any, useCntM any) any {
	op1Raw := xaAirInstOp(ins1)
	op1 := func() any { if stringp(op1Raw) { return op1Raw }; return alStr(op1Raw) }()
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
		op0Raw := xaAirInstOp(ins0)
		op0 := func() any { if stringp(op0Raw) { return op0Raw }; return alStr(op0Raw) }()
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
				if (alEqual(xaBeX64UseCnt(useCntM, vname), 1) &&
					alEq(xaAirVOpTag(src1), alSym("var")) &&
					alEqual(xaAirVOpArg1(src1), vname) &&
					alTruthy(func() any {
						if alEq(ek, alSym("zext")) {
							return ((alEqual(mty0, "i8") && alEqual(dty0, "i8") && (alEqual(dty1, "i64") || alEqual(dty1, "i32"))) ||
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

// Fuse a single-use integer comparison immediately feeding `l.select` into direct `cmp` + `cmovcc`,
// avoiding `setcc` + `movzx` + `test` materialization while respecting operand aliasing and flag safety.
func xaBeX64TryCmpSelect(ins0 any, ins1 any, ctx any, st any) any {
	op1Raw := xaAirInstOp(ins1)
	op1 := func() any { if stringp(op1Raw) { return op1Raw }; return alStr(op1Raw) }()
	if (!(alEqual(op1, "l.select"))) {
		return nil
	} else {
		op0Raw := xaAirInstOp(ins0)
		op0 := func() any { if stringp(op0Raw) { return op0Raw }; return alStr(op0Raw) }()
		if (!alTruthy(xaBeX64CmpOpP(op0))) {
			return nil
		} else {
			d0s := xaAirInstDsts(ins0)
			d1s := xaAirInstDsts(ins1)
			a1s := xaAirInstArgs(ins1)
			if (!(pairp(d0s) &&
				(alTail(d0s) == nil) &&
				pairp(d1s) &&
				(alTail(d1s) == nil) &&
				pairp(a1s) &&
				alEq(xaAirVOpTag(alHead(a1s)), alSym("var")))) {
				return nil
			} else {
				cname := xaAirVDstName(alHead(d0s))
				if (!(alEqual(xaAirVOpArg1(alHead(a1s)), cname) && alEqual(xaBeX64UseCnt(alAt(ctx, 8), cname), 1))) {
					return nil
				} else {
					dataMap := alAt(ctx, 1)
					locMap := alAt(ctx, 2)
					vmap := alAt(ctx, 3)
					fr := alAt(ctx, 4)
					dstXloc := xaBeX64VregLoc(xaAirVDstName(alHead(d1s)), locMap, vmap, fr)
					dg := xaBeX64OpGprId(dstXloc)
					opT := nth(1, a1s)
					opF := nth(2, a1s)
					if (!((dg >= 0) &&
						alTruthy(xaBeX64SelArmOkP(opT, locMap, vmap, fr)) &&
						alTruthy(xaBeX64SelArmOkP(opF, locMap, vmap, fr)))) {
						return nil
					} else {
						a0s := xaAirInstArgs(ins0)
						opA := nth(0, a0s)
						opB := nth(1, a0s)
						ag := xaBeX64SelOpGpr(opA, locMap, vmap, fr)
						bg := xaBeX64SelOpGpr(opB, locMap, vmap, fr)
						tg := xaBeX64SelOpGpr(opT, locMap, vmap, fr)
						fg := xaBeX64SelOpGpr(opF, locMap, vmap, fr)
						safeT := alOr((tg >= 0), func() any { return xaBeX64ConstFlagsSafeP(opT) })
						safeF := alOr((fg >= 0), func() any { return xaBeX64ConstFlagsSafeP(opF) })
						cc0 := xaBeX64CmpOpCc(op0)
						dgFree := ((!(dg == ag)) && (!(dg == bg)))
						if ((dg == tg) && (dg == fg)) {
							return st
						} else if ((dg == tg) && alTruthy(safeF)) {
							cres := xaBeX64EmitCmpFlagsCc(cc0, []any{dg}, opA, opB, locMap, vmap, fr, dataMap, st)
							inv := xaBeX64InvertCc(alHead(cres))
							s1 := func() any { if (fg >= 0) { return alTail(cres) }; return xaBeX64LoadConstReg(opF, 11, nil, dataMap, alTail(cres)) }()
							return xaBeX64Emit([]any{76, inv, dg, func() any { if (fg >= 0) { return fg }; return 11 }()}, s1)
						} else if ((dg == fg) && alTruthy(safeT)) {
							cres := xaBeX64EmitCmpFlagsCc(cc0, []any{dg}, opA, opB, locMap, vmap, fr, dataMap, st)
							eff := alHead(cres)
							s1 := func() any { if (tg >= 0) { return alTail(cres) }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, alTail(cres)) }()
							return xaBeX64Emit([]any{76, eff, dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, s1)
						} else if (alTruthy(dgFree) && alTruthy(safeT)) {
							s0 := xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, st)
							forb := func() any { if (tg >= 0) { return []any{dg, tg} }; return []any{dg} }()
							cres := xaBeX64EmitCmpFlagsCc(cc0, forb, opA, opB, locMap, vmap, fr, dataMap, s0)
							eff := alHead(cres)
							s1 := func() any { if (tg >= 0) { return alTail(cres) }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, alTail(cres)) }()
							return xaBeX64Emit([]any{76, eff, dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, s1)
						} else if (alTruthy(dgFree) && alTruthy(safeF)) {
							s0 := xaBeX64EmitSelLoadGpr(opT, dg, tg, dataMap, st)
							forb := func() any { if (fg >= 0) { return []any{dg, fg} }; return []any{dg} }()
							cres := xaBeX64EmitCmpFlagsCc(cc0, forb, opA, opB, locMap, vmap, fr, dataMap, s0)
							inv := xaBeX64InvertCc(alHead(cres))
							s1 := func() any { if (fg >= 0) { return alTail(cres) }; return xaBeX64LoadConstReg(opF, 11, nil, dataMap, alTail(cres)) }()
							return xaBeX64Emit([]any{76, inv, dg, func() any { if (fg >= 0) { return fg }; return 11 }()}, s1)
						} else if (alTruthy(safeT) && alTruthy(safeF)) {
							cres := xaBeX64EmitCmpFlagsCc(cc0, nil, opA, opB, locMap, vmap, fr, dataMap, st)
							eff := alHead(cres)
							s1 := xaBeX64EmitSelLoadGpr(opF, dg, fg, dataMap, alTail(cres))
							s2 := func() any { if (tg >= 0) { return s1 }; return xaBeX64LoadConstReg(opT, 11, nil, dataMap, s1) }()
							return xaBeX64Emit([]any{76, eff, dg, func() any { if (tg >= 0) { return tg }; return 11 }()}, s2)
						} else {
							return nil
						}
					}
				}
			}
		}
	}
}

// Fuse `(l.shl idx k)` (k in 1..3) + `(l.add|l.ptr.add base s)` [+ `(l.load|l.store p disp)` [+ `l.zext`]]
// into a single SIB `lea-sib` or indexed SIB load/store, and `(l.add|l.ptr.add base idx)` + i8 load/store into SIB.
// Returns `(cons consumed-count new-st)` on match, else nil.
// local
func xaBeX64TryShlAddMem(insts any, i any, n any, airFn any, ctx any, st any, ins0 any, shlP any) any {
	d0s := xaAirInstDsts(ins0)
	useCntM := alAt(ctx, 8)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	if (alTruthy(shlP) &&
		pairp(d0s) &&
		(alTail(d0s) == nil) &&
		alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d0s)))))) {
		sname := xaAirVDstName(alHead(d0s))
		a0s := xaAirInstArgs(ins0)
		opIdx := nth(0, a0s)
		opK := nth(1, a0s)
		k := func() any { if alEq(xaAirVOpTag(opK), alSym("imm-i")) { return xaAirVOpArg1(opK) }; return -1 }()
		ig := xaBeX64SelOpGpr(opIdx, locMap, vmap, fr)
		if (!(numberp(k) &&
			(k >= 1) &&
			(k <= 3) &&
			(ig >= 0) &&
			(!((ig & 7) == 4)) &&
			alEqual(xaBeX64UseCnt(useCntM, sname), 1))) {
			return nil
		} else {
			ins1 := xaAirVInstAt(insts, alWrap((i + 1)))
			op1Raw := xaAirInstOp(ins1)
			op1 := func() any { if stringp(op1Raw) { return op1Raw }; return alStr(op1Raw) }()
			d1s := xaAirInstDsts(ins1)
			if (!((alEqual(op1, "l.add") || alEqual(op1, "l.ptr.add")) &&
				pairp(d1s) &&
				(alTail(d1s) == nil) &&
				alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d1s))))))) {
				return nil
			} else {
				a1s := xaAirInstArgs(ins1)
				x0 := nth(0, a1s)
				x1 := nth(1, a1s)
				opBase := func() any {
					if (alEq(xaAirVOpTag(x1), alSym("var")) && alEqual(xaAirVOpArg1(x1), sname)) {
						return x0
					} else if (alEq(xaAirVOpTag(x0), alSym("var")) && alEqual(xaAirVOpArg1(x0), sname)) {
						return x1
					} else {
						return nil
					}
				}()
				bg := func() any { if (opBase == nil) { return -1 }; return xaBeX64SelOpGpr(opBase, locMap, vmap, fr) }()
				pname := xaAirVDstName(alHead(d1s))
				if (bg < 0) {
					return nil
				} else {
					mem3 := func() any {
						if ((alWrap((i + 2)) < n) &&
							alEqual(xaBeX64UseCnt(useCntM, pname), 1) &&
							alTruthy(xaBeX64SibRegsOkP(bg, ig)) &&
							((k == 3) || (k == 2))) {
							return xaBeX64TrySibMemTail(insts, alWrap((i + 2)), n, pname, bg, ig, k, airFn, ctx, st)
						} else {
							return nil
						}
					}()
					if (!(mem3 == nil)) {
						return alCons(alWrap((2 + alHead(mem3))), alTail(mem3))
					} else {
						pXloc := xaBeX64VregLoc(pname, locMap, vmap, fr)
						dg := xaBeX64OpGprId(pXloc)
						rd := func() any { if (dg >= 0) { return dg }; return 11 }()
						return alCons(2, func() any {
							__th_1 := st
							__th_2 := xaBeX64Emit([]any{148, rd, bg, ig, k, 0}, __th_1)
							return xaBeX64StoreGpr(pXloc, rd, __th_2)
						}())
					}
				}
			}
		}
	} else if ((!alTruthy(shlP)) &&
		pairp(d0s) &&
		(alTail(d0s) == nil) &&
		alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d0s)))))) {
		pname := xaAirVDstName(alHead(d0s))
		a0s := xaAirInstArgs(ins0)
		g0 := xaBeX64SelOpGpr(nth(0, a0s), locMap, vmap, fr)
		g1 := xaBeX64SelOpGpr(nth(1, a0s), locMap, vmap, fr)
		if (!(alEqual(xaBeX64UseCnt(useCntM, pname), 1) &&
			(alTruthy(xaBeX64SibRegsOkP(g0, g1)) || alTruthy(xaBeX64SibRegsOkP(g1, g0))))) {
			return nil
		} else {
			swapP := (!(alTruthy(xaBeX64SibRegsOkP(g0, g1))))
			sb := func() any { if alTruthy(swapP) { return g1 }; return g0 }()
			si := func() any { if alTruthy(swapP) { return g0 }; return g1 }()
			mem2 := xaBeX64TrySibMemTail(insts, alWrap((i + 1)), n, pname, sb, si, 0, airFn, ctx, st)
			if (mem2 == nil) {
				return nil
			} else {
				return alCons(alWrap((1 + alHead(mem2))), alTail(mem2))
			}
		}
	} else {
		return nil
	}
}

// Match a trailing non-atomic `l.load`/`l.load.imm` (plus optional `l.zext`) or `l.store` consuming pointer `pname`
// computed as `bg + ig*(1<<k)` (k in {0,2,3}) and emit one direct x86-64 SIB memory op.
func xaBeX64TrySibMemTail(insts any, mIdx any, n any, pname any, bg any, ig any, k any, airFn any, ctx any, st any) any {
	ins := xaAirVInstAt(insts, mIdx)
	opRaw := xaAirInstOp(ins)
	op := func() any { if stringp(opRaw) { return opRaw }; return alStr(opRaw) }()
	args := xaAirInstArgs(ins)
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	opB := func() any { if pairp(rem) { return nth(0, rem) }; return nil }()
	opOff := func() any { if (pairp(rem) && pairp(alTail(rem))) { return nth(1, rem) }; return nil }()
	disp := func() any {
		if ((!(opOff == nil)) &&
			alEq(xaAirVOpTag(opOff), alSym("imm-i")) &&
			alTruthy(xaBeX64I32Fits(xaAirVOpArg1(opOff)))) {
			return xaAirVOpArg1(opOff)
		} else {
			return nil
		}
	}()
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	if (!((!(opB == nil)) &&
		alEq(xaAirVOpTag(opB), alSym("var")) &&
		alEqual(xaAirVOpArg1(opB), pname) &&
		(!(disp == nil)) &&
		(!((bg == 5) && (disp < 0))))) {
		return nil
	} else if (alEqual(op, "l.load") || alEqual(op, "l.load.imm")) {
		dsts := xaAirInstDsts(ins)
		d0 := alHead(dsts)
		dty := alStr(xaAirVDstType(d0))
		mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return dty }()
		if (((k == 3) || (k == 0)) && alTruthy(xaBeX64W64P(mty)) && alTruthy(xaBeX64W64P(dty))) {
			dx := xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)
			dg := xaBeX64OpGprId(dx)
			rd := func() any { if (dg >= 0) { return dg }; return 11 }()
			lop := func() any { if (k == 3) { return 44 }; return 187 }()
			return alCons(1, func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit(
					func() any { if (disp == 0) { return []any{lop, rd, bg, ig} }; return []any{lop, rd, bg, ig, disp} }(),
					__th_1,
				)
				return xaBeX64StoreGpr(dx, rd, __th_2)
			}())
		} else if ((alEqual(mty, "f64") || alEqual(mty, "f32")) &&
			alEqual(mty, dty) &&
			(xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)) >= 0)) {
			return alCons(1, xaBeX64Emit(
				[]any{
					func() any { if alEqual(mty, "f64") { return 196 }; return 197 }(),
					xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)),
					bg,
					ig,
					disp,
					k,
				},
				st,
			))
		} else if ((k == 2) && alEqual(mty, "i32") && alEqual(dty, "i32")) {
			ek := func() any { if (alWrap((mIdx + 1)) < n) { return xaBeX64FusibleLoadExtKind(ins, xaAirVInstAt(insts, alWrap((mIdx + 1))), alAt(ctx, 8)) }; return nil }()
			dIns := func() any { if (ek == nil) { return ins }; return xaAirVInstAt(insts, alWrap((mIdx + 1))) }()
			dx := xaBeX64VregLoc(xaAirVDstName(alHead(xaAirInstDsts(dIns))), locMap, vmap, fr)
			dg := xaBeX64OpGprId(dx)
			rd := func() any { if (dg >= 0) { return dg }; return 11 }()
			opc := func() any { if alEq(ek, alSym("zext")) { return 42 }; return 120 }()
			return alCons(func() any { if (ek == nil) { return 1 }; return 2 }(), func() any {
				__th_1 := st
				__th_2 := xaBeX64Emit(
					func() any { if (disp == 0) { return []any{opc, rd, bg, ig} }; return []any{opc, rd, bg, ig, disp} }(),
					__th_1,
				)
				return xaBeX64StoreGpr(dx, rd, __th_2)
			}())
		} else if ((k == 0) && alEqual(mty, "i8") && alEqual(dty, "i8")) {
			ek := func() any { if (alWrap((mIdx + 1)) < n) { return xaBeX64FusibleLoadExtKind(ins, xaAirVInstAt(insts, alWrap((mIdx + 1))), alAt(ctx, 8)) }; return nil }()
			dIns := func() any { if (ek == nil) { return ins }; return xaAirVInstAt(insts, alWrap((mIdx + 1))) }()
			dx := xaBeX64VregLoc(xaAirVDstName(alHead(xaAirInstDsts(dIns))), locMap, vmap, fr)
			dg := xaBeX64OpGprId(dx)
			rd := func() any { if (dg >= 0) { return dg }; return 11 }()
			st1 := xaBeX64Emit(
				func() any { if (disp == 0) { return []any{40, rd, bg, ig} }; return []any{40, rd, bg, ig, disp} }(),
				st,
			)
			return alCons(func() any { if (ek == nil) { return 1 }; return 2 }(), xaBeX64StoreGpr(
				dx,
				rd,
				func() any { if alEq(ek, alSym("zext")) { return st1 }; return xaBeX64WrapRegWidth(rd, "i8", true, st1) }(),
			))
		} else {
			return nil
		}
	} else if alEqual(op, "l.store") {
		opVal := nth(2, rem)
		vty := xaAirVOpType(opVal, xaAirFnValtbl(airFn))
		mty := alStr(func() any {
			if alTruthy(hasTy) {
				return xaAirVOpArg1(alHead(args))
			} else if (!(vty == nil)) {
				return vty
			} else {
				return "i64"
			}
		}())
		sop := func() any {
			if ((k == 3) && alTruthy(xaBeX64W64P(mty))) {
				return 45
			} else if ((k == 0) && alTruthy(xaBeX64W64P(mty))) {
				return 188
			} else if ((k == 2) && alEqual(mty, "i32")) {
				return 43
			} else if ((k == 0) && alEqual(mty, "i8")) {
				return 41
			} else {
				return 0
			}
		}()
		if (sop == 0) {
			return nil
		} else {
			vg := xaBeX64SelOpGpr(opVal, locMap, vmap, fr)
			if (vg >= 0) {
				return alCons(1, xaBeX64Emit(
					func() any { if (disp == 0) { return []any{sop, bg, ig, vg} }; return []any{sop, bg, ig, vg, disp} }(),
					st,
				))
			} else {
				return alCons(1, func() any {
					__th_1 := st
					__th_2 := xaBeX64LoadOpGpr(opVal, 11, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeX64Emit(
						func() any { if (disp == 0) { return []any{sop, bg, ig, 11} }; return []any{sop, bg, ig, 11, disp} }(),
						__th_2,
					)
				}())
			}
		}
	} else {
		return nil
	}
}

// Emit one widening 64x64->128-bit `mul` (63) or `imul` (64) using commutativity to avoid copies into rax/r11,
// storing the low 64 bits (rax) to `d-lo-xloc` when non-nil and the high 64 bits (rdx) to `d-hi-xloc`.
func xaBeX64EmitMulWide(mulOp any, opA any, opB any, dLoXloc any, dHiXloc any, locMap any, vmap any, fr any, dataMap any, st any) any {
	ag := xaBeX64SelOpGpr(opA, locMap, vmap, fr)
	bg := xaBeX64SelOpGpr(opB, locMap, vmap, fr)
	st1 := func() any {
		if ((ag == 0) && (bg >= 0)) {
			return xaBeX64Emit([]any{mulOp, bg}, st)
		} else if ((bg == 0) && (ag >= 0)) {
			return xaBeX64Emit([]any{mulOp, ag}, st)
		} else if ((bg >= 0) && (!(bg == 0))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opA, 0, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{mulOp, bg}, __th_2)
		} else if ((ag >= 0) && (!(ag == 0))) {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opB, 0, locMap, vmap, fr, nil, dataMap, __th_1)
			return xaBeX64Emit([]any{mulOp, ag}, __th_2)
		} else {
			__th_1 := st
			__th_2 := xaBeX64LoadOpGpr(opB, 11, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeX64LoadOpGpr(opA, 0, locMap, vmap, fr, nil, dataMap, __th_2)
			return xaBeX64Emit([]any{mulOp, 11}, __th_3)
		}
	}()
	if (dLoXloc == nil) {
		return xaBeX64StoreGpr(dHiXloc, 2, st1)
	} else {
		lg := xaBeX64OpGprId(dLoXloc)
		hg := xaBeX64OpGprId(dHiXloc)
		if ((lg == 2) && (hg == 0)) {
			__th_1 := st1
			__th_2 := xaBeX64Emit([]any{1, 11, 0}, __th_1)
			__th_3 := xaBeX64Emit([]any{1, 0, 2}, __th_2)
			return xaBeX64Emit([]any{1, 2, 11}, __th_3)
		} else if (lg == 2) {
			__th_1 := st1
			__th_2 := xaBeX64StoreGpr(dHiXloc, 2, __th_1)
			return xaBeX64StoreGpr(dLoXloc, 0, __th_2)
		} else {
			__th_1 := st1
			__th_2 := xaBeX64StoreGpr(dLoXloc, 0, __th_1)
			return xaBeX64StoreGpr(dHiXloc, 2, __th_2)
		}
	}
}

// Fuse adjacent `(l.mul a b)` and `(l.umulh|l.mulh a b)` (in either instruction or operand order) into one widening
// `mul`/`imul` instruction producing both low (rax) and high (rdx) 64-bit products; returns updated state or nil.
func xaBeX64TryMulMulh(ins0 any, ins1 any, ctx any, st any) any {
	op0Raw := xaAirInstOp(ins0)
	op0 := func() any { if stringp(op0Raw) { return op0Raw }; return alStr(op0Raw) }()
	op1Raw := xaAirInstOp(ins1)
	op1 := func() any { if stringp(op1Raw) { return op1Raw }; return alStr(op1Raw) }()
	fwdP := (alEqual(op0, "l.mul") && (alEqual(op1, "l.umulh") || alEqual(op1, "l.mulh")))
	revP := ((!alTruthy(fwdP)) &&
		alEqual(op1, "l.mul") &&
		(alEqual(op0, "l.umulh") || alEqual(op0, "l.mulh")))
	if (!(alTruthy(fwdP) || alTruthy(revP))) {
		return nil
	} else {
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		if (!(pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(d1s) &&
			(alTail(d1s) == nil) &&
			alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d0s))))) &&
			alTruthy(xaBeX64W64P(alStr(xaAirVDstType(alHead(d1s))))))) {
			return nil
		} else {
			a0s := xaAirInstArgs(ins0)
			a1s := xaAirInstArgs(ins1)
			x0 := nth(0, a0s)
			y0 := nth(1, a0s)
			x1 := nth(0, a1s)
			y1 := nth(1, a1s)
			sameArgs := ((alEqual(x0, x1) && alEqual(y0, y1)) || (alEqual(x0, y1) && alEqual(y0, x1)))
			if (!alTruthy(sameArgs)) {
				return nil
			} else {
				dataMap := alAt(ctx, 1)
				locMap := alAt(ctx, 2)
				vmap := alAt(ctx, 3)
				fr := alAt(ctx, 4)
				loD := func() any { if alTruthy(fwdP) { return alHead(d0s) }; return alHead(d1s) }()
				hiD := func() any { if alTruthy(fwdP) { return alHead(d1s) }; return alHead(d0s) }()
				loXloc := xaBeX64VregLoc(xaAirVDstName(loD), locMap, vmap, fr)
				hiXloc := xaBeX64VregLoc(xaAirVDstName(hiD), locMap, vmap, fr)
				if alEqual(loXloc, hiXloc) {
					panic("xa-be-x64-try-mul-mulh: fused lo/hi share location")
				} else {
					mulOp := func() any { if alEqual(func() any { if alTruthy(fwdP) { return op1 }; return op0 }(), "l.umulh") { return 63 }; return 64 }()
					return xaBeX64EmitMulWide(mulOp, x0, y0, loXloc, hiXloc, locMap, vmap, fr, dataMap, st)
				}
			}
		}
	}
}

// Fuse `(= (t T) (l.trunc (type T) src))` + `(l.store (type T) base off (var t))` (non-volatile only) when `t` has
// 1 use, `T` is `i8`/`i16`/`i32`, and `src` lives in a GPR (never clobbered by `emit-store` address materialization).
// local
func xaBeX64TryTruncStore(ins any, ins1 any, ctx any, st any) any {
	op0 := alStr(xaAirInstOp(ins))
	op1 := alStr(xaAirInstOp(ins1))
	if (!(alEqual(op0, "l.trunc") && alEqual(op1, "l.store"))) {
		return nil
	} else {
		d0s := xaAirInstDsts(ins)
		a0 := xaAirInstArgs(ins)
		a1 := xaAirInstArgs(ins1)
		if (!(pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(a0) &&
			pairp(alTail(a0)) &&
			alEq(xaAirVOpTag(alHead(a0)), alSym("imm-type")) &&
			pairp(a1) &&
			pairp(alTail(a1)) &&
			pairp(alTail(alTail(a1))) &&
			pairp(alTail(alTail(alTail(a1)))) &&
			alEq(xaAirVOpTag(alHead(a1)), alSym("imm-type")))) {
			return nil
		} else {
			tn := xaAirVDstName(alHead(d0s))
			tty := alStr(xaAirVOpArg1(alHead(a0)))
			src := nth(1, a0)
			sty := alStr(xaAirVOpArg1(alHead(a1)))
			base := nth(1, a1)
			off := nth(2, a1)
			val := nth(3, a1)
			uc := xaBeX64UseCnt(alAt(ctx, 8), tn)
			sg := func() any { if alEq(xaAirVOpTag(src), alSym("var")) { return xaBeX64OpGprId(xaBeX64VregLoc(xaAirVOpArg1(src), alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4))) }; return -1 }()
			if (alEqual(tty, sty) &&
				(alEqual(tty, "i8") || alEqual(tty, "i16") || alEqual(tty, "i32")) &&
				(sg >= 0) &&
				(!(sg == 11)) &&
				(uc == 1) &&
				alEq(xaAirVOpTag(val), alSym("var")) &&
				alEqual(xaAirVOpArg1(val), tn) &&
				(!(alEq(xaAirVOpTag(base), alSym("var")) && alEqual(xaAirVOpArg1(base), tn))) &&
				(!(alEq(xaAirVOpTag(off), alSym("var")) && alEqual(xaAirVOpArg1(off), tn)))) {
				return xaBeX64EmitStore(
					[]any{alHead(a1), base, off, src},
					nil,
					alAt(ctx, 2),
					alAt(ctx, 3),
					alAt(ctx, 4),
					alAt(ctx, 1),
					st,
				)
			} else {
				return nil
			}
		}
	}
}

// Sequentially lower a block's non-fused instructions, threading RA instruction positions for arena scrubbing.
// Fast-paths multi-instruction fusion checks by opcode prefix byte so ordinary instructions pay O(1) dispatch.
func xaBeX64LowerBlkInsts(insts any, i any, n any, bstart any, airFn any, ctx any, st0 any) any {
	if (i >= n) {
		return xaDwsX64CkptEnd(insts, n, st0)
	} else {
		st := xaDwsX64CkptAt(insts, i, st0)
		ins := xaAirVInstAt(insts, i)
		op0Raw := xaAirInstOp(ins)
		opstr := func() any { if stringp(op0Raw) { return op0Raw }; return alStr(op0Raw) }()
		oplen := alLen(opstr)
		c0 := func() any { if (oplen > 0) { return alAt(opstr, 0) }; return 0 }()
		c2 := func() any { if (oplen > 2) { return alAt(opstr, 2) }; return 0 }()
		rmw := xaBeX64RmwEntry(ctx, ins)
		hasNext := ((alWrap((i + 1)) < n) &&
			(!(alTruthy(xaBeX64RmwNearP(ctx, insts, alWrap((i + 1)), alWrap((i + 4)), n)))))
		ins1 := func() any { if alTruthy(hasNext) { return xaAirVInstAt(insts, alWrap((i + 1))) }; return nil }()
		vfused := func() any { if (alTruthy(hasNext) && (c0 == 118)) { return xaBeX64TryVloadWiden(ins, ins1, ctx, st) }; return nil }()
		rot := func() any { if (alTruthy(hasNext) && (c0 == 108) && (c2 == 115)) { return xaBeX64TryRotate(insts, i, n, airFn, ctx, st) }; return nil }()
		adc := func() any { if (alTruthy(hasNext) && (c0 == 108) && (c2 == 97) && alEqual(opstr, "l.add.c")) { return xaBeX64TryAddcAdc(insts, i, n, ctx, st) }; return nil }()
		lek := func() any { if (alTruthy(hasNext) && (c0 == 108) && (c2 == 108)) { return xaBeX64FusibleLoadExtKind(ins, ins1, alAt(ctx, 8)) }; return nil }()
		tsSt := func() any { if (alTruthy(hasNext) && (c0 == 108) && (c2 == 116)) { return xaBeX64TryTruncStore(ins, ins1, ctx, st) }; return nil }()
		if alEq(rmw, alSym("skip")) {
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st)
		} else if (!(rmw == nil)) {
			return xaBeX64LowerBlkInsts(
				insts,
				alWrap((i + 1)),
				n,
				bstart,
				airFn,
				ctx,
				xaBeX64EmitRmw(rmw, ctx, st),
			)
		} else if (!(rot == nil)) {
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 3)), n, bstart, airFn, ctx, rot)
		} else if (!(adc == nil)) {
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 4)), n, bstart, airFn, ctx, adc)
		} else if (!(vfused == nil)) {
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, vfused)
		} else if (!(tsSt == nil)) {
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, tsSt)
		} else if (!(lek == nil)) {
			zd0 := alHead(xaAirInstDsts(ins1))
			zextP := alEq(lek, alSym("zext"))
			zd0Xloc := xaBeX64VregLoc(xaAirVDstName(zd0), alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4))
			dty0 := xaAirVDstType(alHead(xaAirInstDsts(ins)))
			st1 := func() any {
				if alEqual(opstr, "l.loadx") {
					return xaBeX64EmitLoadxEx(
						zd0Xloc,
						xaAirInstArgs(ins),
						dty0,
						zextP,
						alAt(ctx, 2),
						alAt(ctx, 3),
						alAt(ctx, 4),
						alAt(ctx, 1),
						st,
					)
				} else {
					return xaBeX64EmitLoadEx(
						zd0Xloc,
						xaAirInstArgs(ins),
						dty0,
						(alEqual(opstr, "l.load.acq") || alEqual(opstr, "l.load.sc")),
						zextP,
						alAt(ctx, 2),
						alAt(ctx, 3),
						alAt(ctx, 4),
						alAt(ctx, 1),
						st,
					)
				}
			}()
			return xaBeX64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, st1)
		} else {
			mmSt := func() any { if ((alWrap((i + 1)) < n) && (c0 == 108) && ((c2 == 109) || (c2 == 117))) { return xaBeX64TryMulMulh(ins, xaAirVInstAt(insts, alWrap((i + 1))), ctx, st) }; return nil }()
			if (!(mmSt == nil)) {
				return xaBeX64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, mmSt)
			} else {
				csSt := func() any {
					if (alTruthy(hasNext) &&
						(c0 == 108) &&
						((c2 == 101) || (c2 == 110) || (c2 == 108) || (c2 == 103) || (c2 == 117))) {
						return xaBeX64TryCmpSelect(ins, ins1, ctx, st)
					} else {
						return nil
					}
				}()
				if (!(csSt == nil)) {
					return xaBeX64LowerBlkInsts(insts, alWrap((i + 2)), n, bstart, airFn, ctx, csSt)
				} else {
					shlP := ((c2 == 115) && alEqual(opstr, "l.shl"))
					sam := func() any {
						if (alTruthy(hasNext) &&
							(c0 == 108) &&
							(alTruthy(shlP) ||
								((c2 == 97) && alEqual(opstr, "l.add")) ||
								((c2 == 112) && alEqual(opstr, "l.ptr.add")))) {
							return xaBeX64TryShlAddMem(insts, i, n, airFn, ctx, st, ins, shlP)
						} else if (alTruthy(hasNext) && (c0 == 108) && (c2 == 97) && alEqual(opstr, "l.alloca")) {
							return xaBeX64TryFpxAllocaCall(insts, i, n, bstart, airFn, ctx, st)
						} else if (alTruthy(hasNext) && (c0 == 99) && alEqual(opstr, "call.rt")) {
							return xaBeX64TryFpxScratchCall(insts, i, n, bstart, airFn, ctx, st)
						} else {
							return nil
						}
					}()
					if (!(sam == nil)) {
						return xaBeX64LowerBlkInsts(insts, alWrap((i + alHead(sam))), n, bstart, airFn, ctx, alTail(sam))
					} else {
						ipos := alWrap((bstart + alWrap((2 * alWrap((i + 1))))))
						st1 := func() any { if ((c0 == 108) && (c2 == 102) && (alEqual(opstr, "l.fma") || alEqual(opstr, "l.fmsub"))) { return xaBeX64LowerFmaOp(ins, opstr, ctx, st) }; return xaBeX64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0, c2) }()
						return xaBeX64LowerBlkInsts(insts, alWrap((i + 1)), n, bstart, airFn, ctx, st1)
					}
				}
			}
		}
	}
}

// Lower the 64-bit rotate idiom at index i (`xa-air-rotl-match`, both shift halves used only by the combine) as
// one `ror r64, 64-k` in the destination's register (r11 when it is spilled). Returns the new state, or nil. The
// rotate writes d two instructions early, which is safe: only x and the dead halves end their lives in the window.
func xaBeX64TryRotate(insts any, i any, n any, airFn any, ctx any, st any) any {
	m := xaAirRotlMatch(insts, i, n, xaAirFnValtbl(airFn))
	if ((m == nil) ||
		(!(alEqual(xaBeX64UseCnt(alAt(ctx, 8), nth(3, m)), 1))) ||
		(!(alEqual(xaBeX64UseCnt(alAt(ctx, 8), nth(4, m)), 1)))) {
		return nil
	} else {
		dXloc := xaBeX64VregLoc(nth(2, m), alAt(ctx, 2), alAt(ctx, 3), alAt(ctx, 4))
		dg := xaBeX64OpGprId(dXloc)
		rd := func() any { if (dg >= 0) { return dg }; return 11 }()
		__th_1 := st
		__th_2 := xaBeX64LoadOpGpr(
			[]any{alSym("var"), alHead(m)},
			rd,
			alAt(ctx, 2),
			alAt(ctx, 3),
			alAt(ctx, 4),
			nil,
			alAt(ctx, 1),
			__th_1,
		)
		__th_3 := xaBeX64Emit([]any{183, rd, alWrap((64 - nth(1, m)))}, __th_2)
		return xaBeX64StoreGpr(dXloc, rd, __th_3)
	}
}

// Fuse `t = v.load (vec f32 4)|(vec i32 4) base off` with a following `v.widen` to 32 bytes of t (t's only use)
// into one widening load (vcvtps2pd / vpmovsxdq ymm, m128). Returns the new codegen state,
// or nil when the pair does not match or an operand is not register-resident (both are then lowered separately).
func xaBeX64TryVloadWiden(ins0 any, ins1 any, ctx any, st any) any {
	if (!(alEqual(alStr(xaAirInstOp(ins0)), "v.load") && alEqual(alStr(xaAirInstOp(ins1)), "v.widen"))) {
		return nil
	} else {
		d0s := xaAirInstDsts(ins0)
		d1s := xaAirInstDsts(ins1)
		a0 := xaAirInstArgs(ins0)
		a1 := xaAirInstArgs(ins1)
		rem0 := func() any { if (pairp(a0) && alEq(xaAirVOpTag(alHead(a0)), alSym("imm-type"))) { return alTail(a0) }; return a0 }()
		src1 := func() any { if (pairp(a1) && alEq(xaAirVOpTag(alHead(a1)), alSym("imm-type"))) { return nth(1, a1) }; return alHead(a1) }()
		if (!(pairp(d0s) &&
			(alTail(d0s) == nil) &&
			pairp(d1s) &&
			(alTail(d1s) == nil) &&
			pairp(src1) &&
			alEq(xaAirVOpTag(src1), alSym("var")) &&
			alEqual(xaAirVOpArg1(src1), xaAirVDstName(alHead(d0s))) &&
			alEqual(xaBeX64UseCnt(alAt(ctx, 8), xaAirVDstName(alHead(d0s))), 1) &&
			(xaBeX64VBytes(xaAirVDstType(alHead(d0s))) == 16) &&
			(xaBeX64VBytes(xaAirVDstType(alHead(d1s))) == 32))) {
			return nil
		} else {
			locMap := alAt(ctx, 2)
			vmap := alAt(ctx, 3)
			fr := alAt(ctx, 4)
			opc := func() any { if alEqual(nth(0, xaBeX64VecInfo(xaAirVDstType(alHead(d1s)))), "f64") { return 134 }; return 171 }()
			dx := xaBeX64OpXmmId(xaBeX64VregLoc(xaAirVDstName(alHead(d1s)), locMap, vmap, fr))
			ad := func() any { if (dx < 0) { return nil }; return xaBeX64VAddr(nth(0, rem0), nth(1, rem0), alTail(alTail(rem0)), locMap, vmap, fr, st) }()
			if (ad == nil) {
				return nil
			} else {
				return xaBeX64Emit([]any{opc, dx, nth(0, ad), nth(1, ad)}, nth(2, ad))
			}
		}
	}
}

// Detect pure boolean-join trampoline blocks J(p) -> (br p T F) [with optional 1-insn b1-normalize/eq0/ne0]
// Soundness: p (and optional q) have total function use-cnt == 1, so neither T nor F nor any block reads p/q.
func xaBeX64BoolJoinInfo(blk any, bid any, useCntM any) any {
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
				(!(alEqual(alStr(xaAirTermOp(tm)), "br")))) {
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
					(!(alEqual(xaBeX64UseCnt(useCntM, pname), 1))) ||
					alEqual(xaAirVOpArg1(tbref), bname) ||
					alEqual(xaAirVOpArg1(fbref), bname)) {
					return nil
				} else {
					cname := xaAirVOpArg1(tc)
					if ((ni == 0) && alEqual(cname, pname)) {
						return []any{tbref, fbref}
					} else if (ni == 1) {
						ins0 := xaAirVInstAt(insts, 0)
						op0Raw := xaAirInstOp(ins0)
						op0 := func() any { if stringp(op0Raw) { return op0Raw }; return alStr(op0Raw) }()
						d0s := xaAirInstDsts(ins0)
						a0s := xaAirInstArgs(ins0)
						if (!(pairp(d0s) &&
							(alTail(d0s) == nil) &&
							alEqual(xaAirVDstName(alHead(d0s)), cname) &&
							alEqual(xaBeX64UseCnt(useCntM, cname), 1))) {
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
func xaBeX64BuildBoolJoins(blks any, i any, n any, useCntM any, m any) any {
	if (i >= n) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		info := xaBeX64BoolJoinInfo(blk, i, useCntM)
		return xaBeX64BuildBoolJoins(
			blks,
			alWrap((i + 1)),
			n,
			useCntM,
			func() any { if (info == nil) { return m }; return alPut(m, xaAirBlkName(blk), info) }(),
		)
	}
}

// Thread a block reference with a constant integer argument through boolean-join blocks up to `hops` steps.
func xaBeX64ResolveBref(bref any, bjoinM any, hops any) any {
	if ((hops <= 0) || (bjoinM == nil)) {
		return bref
	} else {
		bname := xaAirVOpArg1(bref)
		bargs := xaAirVOpArg2(bref)
		ent := func() any { if (pairp(bargs) && (alTail(bargs) == nil)) { return alGet(bjoinM, bname) }; return nil }()
		if ((!(ent == nil)) && alEq(xaAirVOpTag(alHead(bargs)), alSym("imm-i"))) {
			nxt := func() any { if alEqual(xaAirVOpArg1(alHead(bargs)), 0) { return nth(1, ent) }; return nth(0, ent) }()
			return xaBeX64ResolveBref(nxt, bjoinM, alWrap((hops - 1)))
		} else {
			return bref
		}
	}
}

// Rewrite a `jump` into a boolean-join block into a direct `br` (for var arg) or threaded `jump` (for const arg).
func xaBeX64NormTermBjoin(term any, bjoinM any) any {
	if ((term == nil) ||
		(bjoinM == nil) ||
		alTruthy(func() any {
			top := xaAirTermOp(term)
			return (!(alEqual(func() any { if stringp(top) { return top }; return alStr(top) }(), "jump")))
		}())) {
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
					alSym("br"),
					[]any{
						a0,
						xaBeX64ResolveBref(nth(0, ent), bjoinM, 5),
						xaBeX64ResolveBref(nth(1, ent), bjoinM, 5),
					},
					nil,
					nil,
				)
			} else if alEq(xaAirVOpTag(a0), alSym("imm-i")) {
				return xaAirMkTerm(alSym("jump"), []any{xaBeX64ResolveBref(bref, bjoinM, 6)}, nil, nil)
			} else {
				return term
			}
		}
	}
}

// Emit all blocks in hot-before-cold order with 16B loop-header alignment, sandbox loop-header fuel ticks, handler
// entries, and cmp+br fusion.
func xaBeX64LowerBlksLoop(ord any, airFn any, ctx any, st any) any {
	if (ord == nil) {
		return st
	} else {
		bid := alHead(ord)
		nextBid := func() any { if pairp(alTail(ord)) { return alHead(alTail(ord)) }; return nil }()
		blk := xaAirVBlkAt(xaAirFnBlocks(airFn), bid)
		blbl := xaBeX64BlockLabel(alAt(ctx, 6), bid)
		ivinfo := xaAirRaResIvinfo(alAt(ctx, 5))
		bsh := alGet(xaAirRaIvinfoBlkSpans(ivinfo), bid)
		bstart := func() any { if (bsh == nil) { return 0 }; return alHead(bsh) }()
		battrs := xaAirBlkAttrs(blk)
		alignM := alAt(ctx, 10)
		alignRecord := func() any { if (alignM == nil) { return nil }; return alGet(alignM, bid) }()
		lhAlignP := alOr(
			alEq(alignRecord, alSym("body")),
			func() any {
				return alAnd(
					(alignRecord == nil),
					func() any {
						return alAnd(
							(!(bid == 0)),
							func() any {
								return alAnd(pairp(battrs), func() any { return xaAirVHasAttrP(battrs, "loop-header") })
							},
						)
					},
				)
			},
		)
		stAl := func() any {
			if alTruthy(lhAlignP) {
				return xaBeX64Emit(
					[]any{func() any { if alTruthy(xaAirVHasAttrP(battrs, "lv-bce-fh")) { return 191 }; return 51 }()},
					st,
				)
			} else {
				return st
			}
		}()
		st0a := xaBeX64Emit([]any{0, blbl}, stAl)
		jbl := func() any { if ((alLen(ctx) > 12) && (!(alAt(ctx, 12) == nil))) { return alGet(alAt(ctx, 12), bid) }; return nil }()
		st0 := func() any { if (jbl == nil) { return st0a }; return xaBeX64Emit([]any{0, jbl}, st0a) }()
		lhTickP := alAnd(
			xaCmodSandboxP(nth(2, st0)),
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
		st0b := func() any { if alTruthy(lhTickP) { return xaBeX64EmitSbFuelLoop(xaBeX64FrFramelessP(alAt(ctx, 4)), st0) }; return st0 }()
		handlerP := alAnd(pairp(battrs), func() any { return xaAirVHasAttrP(battrs, "handler") })
		st1 := func() any { if alTruthy(handlerP) { return xaBeX64EmitHandlerEntry(blk, ctx, st0b) }; return st0b }()
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		origTerm := xaAirBlkTerm(blk)
		term := xaBeX64NormTermBjoin(origTerm, alAt(ctx, 9))
		fromBjoinP := (!(alEq(term, origTerm)))
		fkind := xaBeX64FusibleBrKind(insts, ni, term, alAt(ctx, 8), airFn, ctx, fromBjoinP)
		emitN := func() any {
			if ((fkind == 2) || (fkind == 3)) {
				return alWrap((ni - 2))
			} else if (fkind == 1) {
				return alWrap((ni - 1))
			} else {
				return ni
			}
		}()
		st2 := xaBeX64LowerBlkInsts(insts, 0, emitN, bstart, airFn, ctx, st1)
		st3 := func() any {
			if (fkind == 3) {
				return xaBeX64LowerFusedWrBr(
					bid,
					xaAirVInstAt(insts, alWrap((ni - 2))),
					xaAirVInstAt(insts, alWrap((ni - 1))),
					term,
					nextBid,
					airFn,
					ctx,
					st2,
				)
			} else if (fkind == 2) {
				return xaBeX64LowerFusedAndBr(
					bid,
					xaAirVInstAt(insts, alWrap((ni - 2))),
					xaAirVInstAt(insts, alWrap((ni - 1))),
					term,
					nextBid,
					airFn,
					ctx,
					st2,
				)
			} else if (fkind == 1) {
				return xaBeX64LowerFusedBr(bid, xaAirVInstAt(insts, alWrap((ni - 1))), term, nextBid, airFn, ctx, st2)
			} else {
				return xaBeX64LowerTerm(bid, term, nextBid, airFn, ctx, st2)
			}
		}()
		return xaBeX64LowerBlksLoop(alTail(ord), airFn, ctx, st3)
	}
}

// True when `blk` is a pure negative-error-code stub (`ret -k` or `jump target(-k)` with `k < 0`, either direct
// or via a single constant-form `l.add -k 0`), which should be deferred after hot blocks so happy paths fall through.
// local
func xaBeX64NegErrStubP(blk any) any {
	attrs := xaAirBlkAttrs(blk)
	tm := xaAirBlkTerm(blk)
	insts := xaAirBlkInsts(blk)
	ni := xaAirVNinsts(insts)
	if ((tm == nil) ||
		pairp(xaAirBlkParams(blk)) ||
		(ni > 1) ||
		(pairp(attrs) &&
			(alTruthy(xaAirVHasAttrP(attrs, "handler")) || alTruthy(xaAirVHasAttrP(attrs, "loop-header"))))) {
		return nil
	} else {
		cvar := func() any {
			if (ni == 0) {
				return nil
			} else {
				ins := xaAirVInstAt(insts, 0)
				ds := xaAirInstDsts(ins)
				ia := xaAirInstArgs(ins)
				if (alEqual(alStr(xaAirInstOp(ins)), "l.add") &&
					pairp(ds) &&
					(alTail(ds) == nil) &&
					pairp(ia) &&
					pairp(alTail(ia)) &&
					(alTail(alTail(ia)) == nil) &&
					alEq(xaAirVOpTag(alHead(ia)), alSym("imm-i")) &&
					alEqual(nth(1, ia), []any{alSym("imm-i"), 0}) &&
					numberp(xaAirVOpArg1(alHead(ia))) &&
					(!f64p(xaAirVOpArg1(alHead(ia)))) &&
					(xaAirVOpArg1(alHead(ia)) < 0)) {
					return xaAirVDstName(alHead(ds))
				} else {
					return alSym("bad")
				}
			}
		}()
		top := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if alEq(cvar, alSym("bad")) {
			return nil
		} else {
			opnd := func() any {
				if (alEqual(top, "ret") && pairp(args) && (alTail(args) == nil)) {
					return alHead(args)
				} else if (alEqual(top, "jump") &&
					pairp(args) &&
					(alTail(args) == nil) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref")) &&
					pairp(xaAirVOpArg2(alHead(args))) &&
					(alTail(xaAirVOpArg2(alHead(args))) == nil)) {
					return alHead(xaAirVOpArg2(alHead(args)))
				} else {
					return nil
				}
			}()
			if (opnd == nil) {
				return nil
			} else if (ni == 0) {
				return alAnd(
					alEq(xaAirVOpTag(opnd), alSym("imm-i")),
					func() any {
						return func() any {
							k := xaAirVOpArg1(opnd)
							return (numberp(k) && (!f64p(k)) && (k < 0))
						}()
					},
				)
			} else {
				return (alEq(xaAirVOpTag(opnd), alSym("var")) && alEqual(xaAirVOpArg1(opnd), cvar))
			}
		}
	}
}

// True when `blk` is explicitly `cold`, a `bjoin-m` block, or a pure negative-error stub.
// local
func xaBeX64BaseColdP(bid any, blk any, bjoinM any) any {
	return alAnd(
		(!(bid == 0)),
		func() any {
			return alOr(
				alAnd(
					pairp(xaAirBlkAttrs(blk)),
					func() any {
						return alOr(
							xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold"),
							func() any {
								return xaAirVHasAttrP(xaAirBlkAttrs(blk), "pwf-cold")
							},
						)
					},
				),
				func() any {
					return alOr(
						((!(bjoinM == nil)) && alHas(bjoinM, xaAirBlkName(blk))),
						func() any {
							return xaBeX64NegErrStubP(blk)
						},
					)
				},
			)
		},
	)
}

// Builds a `blk-name -> t` set of cold blocks: base cold blocks plus small non-loop blocks whose every outgoing
// edge targets an already-cold block (2-step fixpoint catches collapsed `len < 0` trap/error-only slow paths).
// local
func xaBeX64ColdOrdSet(blks any, n int64, bjoinM any) any {
	m0 := xaBeX64ColdOrdSeed(blks, 0, n, bjoinM, map[any]any{})
	m1 := xaBeX64ColdOrdGrow(blks, 0, n, m0, m0)
	return xaBeX64ColdOrdGrow(blks, 0, n, m1, m1)
}

// Seeds base cold block names into map `m`.
// local
func xaBeX64ColdOrdSeed(blks any, i int64, n int64, bjoinM any, m any) any {
	if (i >= n) {
		return m
	} else {
		blk := xaAirVBlkAt(blks, i)
		return xaBeX64ColdOrdSeed(
			blks,
			alWrap((i + 1)),
			n,
			bjoinM,
			func() any { if alTruthy(xaBeX64BaseColdP(i, blk, bjoinM)) { return alPut(m, xaAirBlkName(blk), true) }; return m }(),
		)
	}
}

// True when every `blk-ref` target of terminator `tm` (`jump` or `br`) is already in cold map `cm`.
// local
func xaBeX64TermAllColdP(tm any, cm any) any {
	if (tm == nil) {
		return nil
	} else {
		top := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if (alEqual(top, "jump") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("blk-ref"))) {
			return alHas(cm, xaAirVOpArg1(alHead(args)))
		} else if (alEqual(top, "br") &&
			pairp(args) &&
			pairp(alTail(args)) &&
			pairp(alTail(alTail(args))) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("blk-ref")) &&
			alEq(xaAirVOpTag(nth(2, args)), alSym("blk-ref"))) {
			return (alHas(cm, xaAirVOpArg1(nth(1, args))) && alHas(cm, xaAirVOpArg1(nth(2, args))))
		} else {
			return nil
		}
	}
}

// Propagates coldness backward by one step to small non-loop blocks (`<= 4` insts) whose successors are all cold.
// local
func xaBeX64ColdOrdGrow(blks any, i int64, n int64, cm any, out any) any {
	if (i >= n) {
		return out
	} else {
		blk := xaAirVBlkAt(blks, i)
		bn := xaAirBlkName(blk)
		attrs := xaAirBlkAttrs(blk)
		add := alAnd(
			(i > 0),
			func() any {
				return alAnd(
					(!(alHas(out, bn))),
					func() any {
						return alAnd(
							(xaAirBlkParams(blk) == nil),
							func() any {
								return alAnd(
									(xaAirVNinsts(xaAirBlkInsts(blk)) <= 4),
									func() any {
										return alAnd(
											(!(pairp(attrs) &&
												(alTruthy(xaAirVHasAttrP(attrs, "handler")) || alTruthy(xaAirVHasAttrP(attrs, "loop-header"))))),
											func() any {
												return xaBeX64TermAllColdP(xaAirBlkTerm(blk), cm)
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
		return xaBeX64ColdOrdGrow(
			blks,
			alWrap((i + 1)),
			n,
			cm,
			func() any { if alTruthy(add) { return alPut(out, bn, true) }; return out }(),
		)
	}
}

// Partition the RA block order so non-entry `cold` blocks (and pure error/trap-only stubs) are deferred after hot blocks.
func xaBeX64PartitionColdOrderEx(ord any, blks any, bjoinM any, hotAcc any, coldAcc any) any {
	return xaBeX64PartitionColdLoop(
		ord,
		blks,
		xaBeX64ColdOrdSet(blks, xaAirVNblks(blks), bjoinM),
		hotAcc,
		coldAcc,
	)
}

// Linear split of `ord` against precomputed cold block-name set `cm`.
// local
func xaBeX64PartitionColdLoop(ord any, blks any, cm any, hotAcc any, coldAcc any) any {
	if (ord == nil) {
		return xaAppendFast(reverse(hotAcc), reverse(coldAcc))
	} else {
		bid := alHead(ord)
		blk := xaAirVBlkAt(blks, bid)
		if alHas(cm, xaAirBlkName(blk)) {
			return xaBeX64PartitionColdLoop(alTail(ord), blks, cm, hotAcc, alCons(bid, coldAcc))
		} else {
			return xaBeX64PartitionColdLoop(alTail(ord), blks, cm, alCons(bid, hotAcc), coldAcc)
		}
	}
}

// Partition RA block order with cold blocks deferred and no boolean-join cold overrides.
func xaBeX64PartitionColdOrder(ord any, blks any, hotAcc any, coldAcc any) any {
	return xaBeX64PartitionColdOrderEx(ord, blks, nil, hotAcc, coldAcc)
}

// Reserve one contiguous label range in block order, exactly as advancing xa-cmod-label once per block.
func xaBeX64ReserveBlkLbls(n any, cmod any) any {
	rest := alTail(cmod)
	ids := alTail(rest)
	base := alHead(ids)
	return alCons(base, alCons(alHead(cmod), alCons(alHead(rest), alCons(alWrap((base + n)), alTail(ids)))))
}

// Resolve a block id by addition on the native path; direct emitter fixtures may pass a label map.
func xaBeX64BlockLabel(labels any, bid any) any {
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

// Validate that an IR register operand is an integer hardware register index in 0..15.
func xaBeX64ChkRegP(r any) any {
	return (numberp(r) && (r >= 0) && (r <= 15))
}

// Validate that a condition code string is a legal x86-64 jcc/setcc/cmovcc mnemonic.
func xaBeX64ChkCcP(cc any) any {
	return (stringp(cc) &&
		(alEqual(cc, "o") ||
			alEqual(cc, "no") ||
			alEqual(cc, "b") ||
			alEqual(cc, "ae") ||
			alEqual(cc, "e") ||
			alEqual(cc, "ne") ||
			alEqual(cc, "be") ||
			alEqual(cc, "a") ||
			alEqual(cc, "s") ||
			alEqual(cc, "ns") ||
			alEqual(cc, "l") ||
			alEqual(cc, "ge") ||
			alEqual(cc, "le") ||
			alEqual(cc, "g")))
}

// Validate one emitted x86-64 IR instruction's opcode range, register indices, imm32 bounds,
// shift counts, and SIB index legality (rejecting rsp as SIB index).
func xaBeX64ChkOneInst(ins any, idx any, errs any) any {
	if (!pairp(ins)) {
		return alCons(alCat("non-pair IR instruction at #", alStr(idx)), errs)
	} else {
		op := alHead(ins)
		if (!numberp(op)) {
			return alCons(alCat("non-integer opcode at #", alStr(idx)), errs)
		} else if ((op < 0) || (op > 265) || (op == 146) || (op == 147) || (op == 149) || (op == 182)) {
			return alCons(alCat("opcode out of range 0..265 at #", alStr(idx)), errs)
		} else if (op == 191) {
			if ((alTail(ins) == nil) ||
				((alTail(alTail(ins)) == nil) &&
					numberp(nth(1, ins)) &&
					(!(f64p(nth(1, ins)))) &&
					(nth(1, ins) >= 0) &&
					(nth(1, ins) <= 31))) {
				return errs
			} else {
				return alCons(alCat("invalid align32 padding at #", alStr(idx)), errs)
			}
		} else if (op == 186) {
			kind := nth(1, ins)
			if (pairp(alTail(ins)) &&
				(alTail(alTail(ins)) == nil) &&
				numberp(kind) &&
				(!f64p(kind)) &&
				(kind >= 0) &&
				(kind <= 2)) {
				return errs
			} else {
				return alCons(alCat("invalid fence kind (0..2) at #", alStr(idx)), errs)
			}
		} else if ((op == 177) || (op == 178)) {
			if alTruthy(xaBeX64ChkRegP(nth(1, ins))) {
				return errs
			} else {
				return alCons(alCat("invalid rdgsbase/wrgsbase reg at #", alStr(idx)), errs)
			}
		} else if (op == 0) {
			if (nth(1, ins) == nil) {
				return alCons(alCat("missing label name at #", alStr(idx)), errs)
			} else {
				return errs
			}
		} else if ((op == 7) || (op == 8) || (op == 9)) {
			if (nth(1, ins) == nil) {
				return alCons(alCat("missing jump/call target at #", alStr(idx)), errs)
			} else {
				return errs
			}
		} else if ((op == 5) || (op == 6)) {
			if (alTruthy(xaBeX64ChkCcP(nth(1, ins))) && (!(nth(2, ins) == nil))) {
				return errs
			} else {
				return alCons(alCat("invalid jcc operand at #", alStr(idx)), errs)
			}
		} else if (op == 4) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) && numberp(nth(2, ins))) {
				return errs
			} else {
				return alCons(alCat("invalid mov-ri operand at #", alStr(idx)), errs)
			}
		} else if ((op == 10) || (op == 11) || (op == 12) || (op == 13) || (op == 31) || (op == 32) || (op == 33)) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
				numberp(nth(2, ins)) &&
				alTruthy(xaBeX64I32Fits(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid reg-imm32 operand at #", alStr(idx)), errs)
			}
		} else if ((op == 34) || (op == 35) || (op == 36) || (op == 137) || (op == 183)) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
				numberp(nth(2, ins)) &&
				(nth(2, ins) >= 0) &&
				(nth(2, ins) <= 63)) {
				return errs
			} else {
				return alCons(alCat("invalid shift/rot imm operand at #", alStr(idx)), errs)
			}
		} else if ((op == 15) || (op == 16) || (op == 180)) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) && (!(nth(2, ins) == nil))) {
				return errs
			} else {
				return alCons(alCat("invalid rip load operand at #", alStr(idx)), errs)
			}
		} else if (op == 17) {
			if ((!(nth(1, ins) == nil)) && alTruthy(xaBeX64ChkRegP(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid rip store operand at #", alStr(idx)), errs)
			}
		} else if ((op == 18) ||
			(op == 19) ||
			(op == 57) ||
			(op == 58) ||
			(op == 59) ||
			(op == 60) ||
			(op == 61) ||
			(op == 62) ||
			(op == 63) ||
			(op == 64) ||
			(op == 65) ||
			(op == 66) ||
			(op == 67) ||
			(op == 138) ||
			(op == 207) ||
			(op == 238)) {
			if alTruthy(xaBeX64ChkRegP(nth(1, ins))) {
				return errs
			} else {
				return alCons(alCat("invalid unary/shift reg operand at #", alStr(idx)), errs)
			}
		} else if (op == 20) {
			if (numberp(nth(1, ins)) && alTruthy(xaBeX64I32Fits(nth(1, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid push-i operand at #", alStr(idx)), errs)
			}
		} else if (op == 70) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
				numberp(nth(2, ins)) &&
				alTruthy(xaBeX64I32Fits(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid mov-rgs operand at #", alStr(idx)), errs)
			}
		} else if (op == 71) {
			if (numberp(nth(1, ins)) &&
				alTruthy(xaBeX64I32Fits(nth(1, ins))) &&
				alTruthy(xaBeX64ChkRegP(nth(2, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid mov-gsr operand at #", alStr(idx)), errs)
			}
		} else if (op == 77) {
			if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
				alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
				numberp(nth(3, ins)) &&
				alTruthy(xaBeX64I32Fits(nth(3, ins)))) {
				return errs
			} else {
				return alCons(alCat("invalid imul-rri operand at #", alStr(idx)), errs)
			}
		} else {
			return xaBeX64ChkOneInstExt(ins, op, idx, errs)
		}
	}
}

// Second-tier opcode validation for `xa-be-x64-chk-one-inst` (reg-reg, mem-load/store, setcc, SIB, AVX, cmovcc).
func xaBeX64ChkOneInstExt(ins any, op any, idx any, errs any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 189, 79, 80, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 99, 100, 101, 102, 116, 117, 118, 119, 132, 133, 139, 163, 152, 153, 154, 156, 158, 159, 160, 240, 241, 242, 164, 165, 166, 167, 168, 169, 170, 173, 179, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 214:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) && alTruthy(xaBeX64ChkRegP(nth(2, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid reg operand at #", alStr(idx)), errs)
		}
	case 235, 236:
		if (alTruthy(xaProperListP(ins)) && (xaListLen(ins) == 2) && alTruthy(xaBeX64ChkRegP(nth(1, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid rdrand/rdseed operand at #", alStr(idx)), errs)
		}
	case 227, 228, 229, 230, 231, 232, 233, 234, 237, 243, 244:
		if (alTruthy(xaProperListP(ins)) && (xaListLen(ins) == 1)) {
			return errs
		} else {
			return alCons(alCat("unexpected operand on 0-arg ISA op at #", alStr(idx)), errs)
		}
	case 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226:
		if (alTruthy(xaProperListP(ins)) &&
			(xaListLen(ins) == func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 215, 216, 221, 223, 226:
					return 4
				default:
					return 3
				}
			}()) &&
			(!(f64p(nth(1, ins)))) &&
			alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			((op == 220) || ((!(f64p(nth(2, ins)))) && alTruthy(xaBeX64ChkRegP(nth(2, ins))))) &&
			alTruthy(func() any {
				__xar_case_k_2 := op
				switch __xar_case_k_2 {
				case 215, 216:
					return alAnd((!(f64p(nth(3, ins)))), func() any { return xaBeX64ChkRegP(nth(3, ins)) })
				case 220, 221, 223:
					imm := nth(func() any { if (op == 220) { return 2 }; return 3 }(), ins)
					return (numberp(imm) && (!f64p(imm)) && (imm >= 0) && (imm <= 255))
				case 226:
					return alEqual(nth(3, ins), 0)
				default:
					return true
				}
			}())) {
			return errs
		} else {
			return alCons(alCat("invalid FMA/dot/FP16 operand at #", alStr(idx)), errs)
		}
	case 155, 157, 239, 262:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			numberp(nth(3, ins)) &&
			(!(f64p(nth(3, ins)))) &&
			(nth(3, ins) >= 0) &&
			(nth(3, ins) <= 255)) {
			return errs
		} else {
			return alCons(alCat("invalid xxi imm8 operand at #", alStr(idx)), errs)
		}
	case 261:
		if (alTruthy(xaProperListP(ins)) &&
			(xaListLen(ins) == 4) &&
			(!(f64p(nth(1, ins)))) &&
			alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			(!(f64p(nth(2, ins)))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			numberp(nth(3, ins)) &&
			(!(f64p(nth(3, ins)))) &&
			alTruthy(xaBeX64I32Fits(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid movsxd-rm32 operand at #", alStr(idx)), errs)
		}
	case 2, 14, 38, 81, 95, 97, 114, 135, 143, 245, 106, 111, 121, 126, 127, 134, 171:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			numberp(nth(3, ins))) {
			return errs
		} else {
			return alCons(alCat("invalid mem load operand at #", alStr(idx)), errs)
		}
	case 3, 39, 72, 73, 74, 96, 98, 115, 136, 144, 107, 122, 128, 151:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			numberp(nth(2, ins)) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid mem store operand at #", alStr(idx)), errs)
		}
	case 140:
		if (alTruthy(xaBeX64ChkCcP(nth(1, ins))) && alTruthy(xaBeX64ChkRegP(nth(2, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid setcc operand at #", alStr(idx)), errs)
		}
	case 141:
		if alTruthy(xaBeX64ChkRegP(nth(1, ins))) {
			return errs
		} else {
			return alCons(alCat("invalid movzx-rb operand at #", alStr(idx)), errs)
		}
	case 142:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			numberp(nth(2, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(2, ins))) &&
			numberp(nth(3, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid mov-mi64 operand at #", alStr(idx)), errs)
		}
	case 145:
		wty := nth(1, ins)
		if (numberp(wty) &&
			((wty == 8) || (wty == 16) || (wty == 32)) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid movsx-rr operand at #", alStr(idx)), errs)
		}
	case 148:
		sc := nth(4, ins)
		dp := nth(5, ins)
		if (!(alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins))))) {
			return alCons(alCat("invalid lea-sib reg at #", alStr(idx)), errs)
		} else if (nth(3, ins) == 4) {
			return alCons(alCat("illegal rsp lea-sib index at #", alStr(idx)), errs)
		} else if (!(numberp(sc) && (sc >= 0) && (sc <= 3) && numberp(dp) && alTruthy(xaBeX64I32Fits(dp)))) {
			return alCons(alCat("invalid lea-sib scale/disp at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case 150:
		if (numberp(nth(1, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(1, ins))) &&
			numberp(nth(2, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(2, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid mov-gsi64 operand at #", alStr(idx)), errs)
		}
	case 40, 41, 42, 43, 44, 187, 45, 188, 120, 246, 247, 248:
		idxR := func() any { if ((op == 41) || (op == 43) || (op == 45) || (op == 188) || (op == 248)) { return nth(2, ins) }; return nth(3, ins) }()
		t4 := alTail(alTail(alTail(alTail(ins))))
		if (!(alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins))))) {
			return alCons(alCat("invalid SIB reg at #", alStr(idx)), errs)
		} else if (idxR == 4) {
			return alCons(alCat("illegal rsp SIB index at #", alStr(idx)), errs)
		} else if (pairp(t4) && (!(numberp(alHead(t4)) && alTruthy(xaBeX64I32Fits(alHead(t4)))))) {
			return alCons(alCat("invalid SIB disp at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case 196, 197:
		if (!((xaListLen(ins) == 6) &&
			alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins))) &&
			numberp(nth(4, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(4, ins))) &&
			numberp(nth(5, ins)) &&
			(!(f64p(nth(5, ins)))) &&
			(nth(5, ins) >= 0) &&
			(nth(5, ins) <= 3))) {
			return alCons(alCat("invalid SSE SIB load operand at #", alStr(idx)), errs)
		} else if (nth(3, ins) == 4) {
			return alCons(alCat("illegal rsp SIB index at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case 210, 211:
		if (!((xaListLen(ins) == 7) &&
			alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins))) &&
			numberp(nth(4, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(4, ins))) &&
			numberp(nth(5, ins)) &&
			(!(f64p(nth(5, ins)))) &&
			(nth(5, ins) >= 0) &&
			(nth(5, ins) <= 3) &&
			numberp(nth(6, ins)) &&
			(!(f64p(nth(6, ins)))) &&
			(nth(6, ins) >= 0) &&
			(nth(6, ins) <= 3))) {
			return alCons(alCat("invalid SIB vector move operand at #", alStr(idx)), errs)
		} else if (nth(func() any { if (op == 211) { return 2 }; return 3 }(), ins) == 4) {
			return alCons(alCat("illegal rsp SIB index at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case 190:
		if (!((xaListLen(ins) == 6) &&
			alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins))) &&
			numberp(nth(4, ins)) &&
			alTruthy(xaBeX64I32Fits(nth(4, ins))) &&
			alTruthy(xaBeX64RmwAluP(nth(5, ins))))) {
			return alCons(alCat("invalid SIB read-modify-write operand at #", alStr(idx)), errs)
		} else if (nth(2, ins) == 4) {
			return alCons(alCat("illegal rsp SIB index at #", alStr(idx)), errs)
		} else {
			return errs
		}
	case 108, 109, 110, 113, 123, 124, 125, 129, 130, 131, 161, 162, 172, 174, 175, 176, 212, 213:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid 3-reg AVX operand at #", alStr(idx)), errs)
		}
	case 249, 250, 251, 252, 253, 254, 255, 256, 257, 258, 259, 260, 264, 265:
		if alTruthy(xaBeX64ChkAvx2IntOk(op, ins)) {
			return errs
		} else {
			return alCons(alCat("invalid AVX2 int operand at #", alStr(idx)), errs)
		}
	case 112:
		if (alTruthy(xaBeX64ChkRegP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			numberp(nth(3, ins))) {
			return errs
		} else {
			return alCons(alCat("invalid vextractf128 operand at #", alStr(idx)), errs)
		}
	case 76:
		if (alTruthy(xaBeX64ChkCcP(nth(1, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(2, ins))) &&
			alTruthy(xaBeX64ChkRegP(nth(3, ins)))) {
			return errs
		} else {
			return alCons(alCat("invalid cmovcc at #", alStr(idx)), errs)
		}
	default:
		return errs
	}
}

// Detect an instruction addressing `[rbp - k]` (k > 0); used for frameless retry and post-emission frame checks, so
// its store list must stay in sync with `xa-be-x64-ins-rbp-below-p` (incl. SHA-NI `movdqu-mx`, opcode 151).
func xaBeX64ChkNegRbpP(ins any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 2, 14, 38, 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 135, 143, 245, 261, 171:
			return (alEqual(nth(2, ins), 5) && numberp(nth(3, ins)) && (nth(3, ins) < 0))
		case 3, 39, 72, 73, 74, 96, 98, 107, 115, 122, 128, 136, 142, 144, 151:
			return (alEqual(nth(1, ins), 5) && numberp(nth(2, ins)) && (nth(2, ins) < 0))
		case 148:
			return (alEqual(nth(2, ins), 5) && numberp(nth(5, ins)) && (nth(5, ins) < 0))
		case 40, 42, 44, 187, 196, 197, 210, 120, 246, 247:
			t4 := alTail(alTail(alTail(alTail(ins))))
			return (alEqual(nth(2, ins), 5) && pairp(t4) && numberp(alHead(t4)) && (alHead(t4) < 0))
		case 41, 43, 45, 188, 190, 211, 248:
			t4 := alTail(alTail(alTail(alTail(ins))))
			return (alEqual(nth(1, ins), 5) && pairp(t4) && numberp(alHead(t4)) && (alHead(t4) < 0))
		default:
			return nil
		}
	}
}

// Scan an emitted IR list for any negative `[rbp - k]` access to trigger 2-pass frameless fallback.
func xaBeX64IrUsesNegRbpP(ir any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeX64ChkNegRbpP(alHead(ir))) {
		return true
	} else {
		return xaBeX64IrUsesNegRbpP(alTail(ir))
	}
}

// Check whether `xs` begins with a valid `gs:[504]` stack guard covering `min-frame` bytes (fast 3-inst guard
// only for frames <= 4096 B; frame-sized guard with verified size and matching skip target otherwise).
func xaBeX64ChkGuardAtP(xs any, minFrame any) any {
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
								alEqual(alHead(xs), []any{70, 11, 504}),
								func() any {
									return alOr(
										((minFrame <= 4096) &&
											alEqual(nth(1, xs), []any{22, 4, 11}) &&
											alEqual(nth(2, xs), []any{5, "be", "rt_sb_stack_err"})),
										func() any {
											return alAnd(
												alEqual(nth(1, xs), []any{28, 11, 11}),
												func() any {
													return alAnd(
														pairp(nth(2, xs)),
														func() any {
															return alAnd(
																(alHead(nth(2, xs)) == 5),
																func() any {
																	return alAnd(
																		alEqual(nth(1, nth(2, xs)), "e"),
																		func() any {
																			return alAnd(
																				pairp(alTail(alTail(alTail(xs)))),
																				func() any {
																					return func() any {
																						lok := nth(2, nth(2, xs))
																						r3 := alTail(alTail(alTail(xs)))
																						return alOr(
																							(alEqual(alHead(r3), []any{7, "rt_sb_stack_err"}) &&
																								pairp(alTail(r3)) &&
																								alEqual(nth(1, r3), []any{0, lok})),
																							func() any {
																								return alAnd(
																									pairp(alTail(r3)),
																									func() any {
																										return alAnd(
																											pairp(alTail(alTail(r3))),
																											func() any {
																												return alAnd(
																													pairp(alTail(alTail(alTail(r3)))),
																													func() any {
																														return alAnd(
																															pairp(alTail(alTail(alTail(alTail(r3))))),
																															func() any {
																																return alAnd(
																																	pairp(alHead(r3)),
																																	func() any {
																																		return alAnd(
																																			(alHead(alHead(r3)) == 11),
																																			func() any {
																																				return alAnd(
																																					alEqual(nth(1, alHead(r3)), 11),
																																					func() any {
																																						return alAnd(
																																							func() any {
																																								imm := nth(2, alHead(r3))
																																								return (numberp(imm) && (!f64p(imm)) && (imm > 4096) && (imm >= minFrame))
																																							}(),
																																							func() any {
																																								return (alEqual(nth(1, r3), []any{5, "b", "rt_sb_stack_err"}) &&
																																									alEqual(nth(2, r3), []any{22, 4, 11}) &&
																																									alEqual(nth(3, r3), []any{5, "be", "rt_sb_stack_err"}) &&
																																									alEqual(nth(4, r3), []any{0, lok}))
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
				},
			)
		},
	)
}

// Single-pass IR scanner verifying per-instruction syntax, stack guard presence, frame prologue,
// push-i GC header, negative rbp usage, and local label definitions/references.
func xaBeX64ChkScanLoop(xs any, idx any, hasGuard any, hasPushRbp any, hasMovRbp any, pushIVal any, usesNegRbp any, definedLbls any, refLbls any, errs any, minFrame any) any {
	if (xs == nil) {
		return []any{hasGuard, hasPushRbp, hasMovRbp, pushIVal, definedLbls, refLbls, errs, usesNegRbp}
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		e1 := xaBeX64ChkOneInst(ins, idx, errs)
		hg1 := alOr(hasGuard, func() any { return xaBeX64ChkGuardAtP(xs, minFrame) })
		hpr := alOr(hasPushRbp, func() any { return alEqual(ins, []any{18, 5}) })
		hmr := alOr(hasMovRbp, func() any { return alEqual(ins, []any{1, 5, 4}) })
		unr := alOr(usesNegRbp, func() any { return xaBeX64ChkNegRbpP(ins) })
		piv := func() any { if ((pushIVal == nil) && (op == 20) && pairp(alTail(ins))) { return nth(1, ins) }; return pushIVal }()
		dl1 := func() any { if (op == 0) { return alPut(definedLbls, nth(1, ins), true) }; return definedLbls }()
		rl1 := func() any {
			if ((op == 7) || (op == 8)) {
				return alCons(nth(1, ins), refLbls)
			} else if ((op == 5) || (op == 6)) {
				return alCons(nth(2, ins), refLbls)
			} else {
				return refLbls
			}
		}()
		return xaBeX64ChkScanLoop(
			alTail(xs),
			alWrap((idx + 1)),
			hg1,
			hpr,
			hmr,
			piv,
			unr,
			dl1,
			rl1,
			e1,
			minFrame,
		)
	}
}

// Verify that every numeric local branch target referenced in the IR has a matching label definition.
func xaBeX64ChkLocalRefs(refs any, definedLbls any, errs any) any {
	if (refs == nil) {
		return errs
	} else {
		lbl := alHead(refs)
		if (numberp(lbl) && (!(alHas(definedLbls, lbl)))) {
			return xaBeX64ChkLocalRefs(
				alTail(refs),
				definedLbls,
				alCons(alCat("undefined local numeric label: ", alStr(lbl)), errs),
			)
		} else {
			return xaBeX64ChkLocalRefs(alTail(refs), definedLbls, errs)
		}
	}
}

// Run post-emission structural verification on a compiled x86-64 IR function with an explicit minimum guard size.
func xaBeX64CheckIrFull(x86IrList any, countedP any, nGcSlots any, noguardP any, minFrame any) any {
	body := func() any {
		if (pairp(x86IrList) &&
			pairp(alHead(x86IrList)) &&
			(alEqual(alHead(alHead(x86IrList)), 51) || alEqual(alHead(alHead(x86IrList)), 191))) {
			return alTail(x86IrList)
		} else {
			return x86IrList
		}
	}()
	if ((body == nil) || (!pairp(alHead(body))) || (!(alEqual(alHead(alHead(body)), 0)))) {
		return alCons(nil, []any{"x86-ir-list must start with (0 fn-lbl)"})
	} else {
		sr := xaBeX64ChkScanLoop(body, 0, nil, nil, nil, nil, nil, map[any]any{}, nil, nil, minFrame)
		hasGuard := nth(0, sr)
		hasPush := nth(1, sr)
		hasMov := nth(2, sr)
		pushIVal := nth(3, sr)
		defLbls := nth(4, sr)
		refLbls := nth(5, sr)
		e0 := nth(6, sr)
		usesNegRbp := nth(7, sr)
		e1 := func() any { if (alTruthy(noguardP) || alTruthy(hasGuard)) { return e0 }; return alCons("missing entry stack guard (gs:[504])", e0) }()
		e1b := func() any { if (alTruthy(usesNegRbp) && (!(alTruthy(hasPush) && alTruthy(hasMov)))) { return alCons("frameless function accesses negative [rbp-k] frame offset", e1) }; return e1 }()
		e2 := func() any {
			if alTruthy(countedP) {
				if (!(alTruthy(hasPush) && alTruthy(hasMov))) {
					return alCons("counted frame missing push rbp; mov rbp, rsp", e1b)
				} else if ((pushIVal == nil) || (pushIVal < nGcSlots)) {
					return alCons("counted frame push-i header smaller than n-gc-slots", e1b)
				} else {
					return e1b
				}
			} else {
				return e1b
			}
		}()
		e3 := xaBeX64ChkLocalRefs(refLbls, defLbls, e2)
		finalErrs := reverse(e3)
		return alCons((finalErrs == nil), finalErrs)
	}
}

// Run post-emission structural verification on a compiled x86-64 IR function (entry label,
// stack guard, frameless safety, counted frame header >= n-gc-slots, and resolved local labels).
func xaBeX64CheckIrOpts(x86IrList any, countedP any, nGcSlots any, noguardP any) any {
	return xaBeX64CheckIrFull(x86IrList, countedP, nGcSlots, noguardP, 0)
}

// Value of the first push-i of a function's IR (its counted-frame header), or nil. At -O2 a header below n-gc-slots
// is the xa-gcd-run prologue (running or floor count); the checker then only requires it to cover the saved roots.
func xaBeX64IrFirstPushi(xs any) any {
	if (xs == nil) {
		return nil
	} else if (alHead(alHead(xs)) == 20) {
		return nth(1, alHead(xs))
	} else {
		return xaBeX64IrFirstPushi(alTail(xs))
	}
}

// Run post-emission x86-64 IR verification with stack guard enforcement enabled.
func xaBeX64CheckIr(x86IrList any, countedP any, nGcSlots any) any {
	return xaBeX64CheckIrOpts(x86IrList, countedP, nGcSlots, nil)
}

// True when a 64-bit `[rbp+off]` store is overwritten in straight-line safe code before any read, call, or branch.
// local
func xaBeX64UpDeadRbpStP(off any, xs any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if ((op == 0) || (op == 51) || (op == 191)) {
			return xaBeX64UpDeadRbpStP(off, alTail(xs), alWrap((fuel - 1)))
		} else if (((op == 3) || (op == 142)) && (nth(1, x) == 5)) {
			d := nth(2, x)
			if (d == off) {
				return true
			} else if ((d >= alWrap((off - 7))) && (d <= alWrap((off + 7)))) {
				return nil
			} else {
				return xaBeX64UpDeadRbpStP(off, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) {
			rd := nth(1, x)
			b := nth(2, x)
			d := nth(3, x)
			if ((rd == 4) ||
				(rd == 5) ||
				(b == 4) ||
				((b == 5) && (d >= alWrap((off - 7))) && (d <= alWrap((off + 7))))) {
				return nil
			} else {
				return xaBeX64UpDeadRbpStP(off, alTail(xs), alWrap((fuel - 1)))
			}
		} else if ((op == 14) &&
			(!(nth(1, x) == 4)) &&
			(!(nth(1, x) == 5)) &&
			(!(nth(2, x) == 5)) &&
			(!(nth(2, x) == 4))) {
			return xaBeX64UpDeadRbpStP(off, alTail(xs), alWrap((fuel - 1)))
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 1, 4, 15, 16, 56, 70, 163, 11, 12, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 61, 62, 69, 77, 78, 137, 138, 139, 141, 183, 189, 207:
				return ((!(nth(1, x) == 4)) && (!(nth(1, x) == 5)))
			case 40, 42, 44, 120, 148, 187:
				return ((!(nth(1, x) == 4)) &&
					(!(nth(1, x) == 5)) &&
					(!(nth(2, x) == 4)) &&
					(!(nth(2, x) == 5)) &&
					(!(nth(3, x) == 4)) &&
					(!(nth(3, x) == 5)))
			case 76, 140, 145:
				return ((!(nth(2, x) == 4)) && (!(nth(2, x) == 5)))
			case 10, 13, 22, 28, 263:
				return true
			default:
				return nil
			}
		}()) {
			return xaBeX64UpDeadRbpStP(off, alTail(xs), alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Filter `kslot-m` across a direct call, keeping only `[rbp-8]` frame counts and nil (`7`) GC-slot constants.
// local
func xaBeX64UpKeepCallKs(ks any, acc any) any {
	if (ks == nil) {
		return acc
	} else if ((alHead(alHead(ks)) == -8) || alEqual(alTail(alHead(ks)), 7)) {
		return xaBeX64UpKeepCallKs(alTail(ks), alCons(alHead(ks), acc))
	} else {
		return xaBeX64UpKeepCallKs(alTail(ks), acc)
	}
}

// True when flag-preserving `ins1` (`mov-rr`/`mov-ri`/`lea-rm`) is independent of `cmp`/`test` `ins` inputs.
// local
func xaBeX64UpCmpIndepP(ins any, ins1 any) any {
	op := alHead(ins)
	op1 := alHead(ins1)
	return alAnd(
		((op == 10) || (op == 13) || (op == 22) || (op == 28) || (op == 263)),
		func() any {
			return alAnd(
				((op1 == 1) || (op1 == 4) || (op1 == 14)),
				func() any {
					return func() any {
						d := nth(1, ins1)
						return ((!(d == 4)) &&
							(!(d == 5)) &&
							(!(d == nth(1, ins))) &&
							((op == 10) || (op == 13) || (!(d == nth(2, ins)))))
					}()
				},
			)
		},
	)
}

// Single GPR destination of a frame-preserving op (not writing `rbp` or frame memory), -1 if pure/no-GPR-write, -2 else.
// local
func xaBeX64UpSafeDef(ins any, op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case 5, 6, 10, 13, 22, 28, 263, 50, 51, 191, 150:
		return -1
	case 1, 2, 4, 11, 12, 15, 16, 23, 24, 25, 26, 27, 31, 32, 33, 34, 35, 36, 37, 38, 56, 61, 62, 69, 70, 77, 78, 135, 137, 138, 139, 141, 143, 163, 183, 189, 207, 245, 261:
		d := nth(1, ins)
		if (d == 5) {
			return -2
		} else {
			return d
		}
	case 14:
		d := nth(1, ins)
		if ((d == 5) || (nth(2, ins) == 5)) {
			return -2
		} else {
			return d
		}
	case 40, 42, 44, 120, 148, 187:
		d := nth(1, ins)
		if ((d == 5) || (nth(2, ins) == 5) || (nth(3, ins) == 5)) {
			return -2
		} else {
			return d
		}
	case 76, 140, 145:
		d := nth(2, ins)
		if (d == 5) {
			return -2
		} else {
			return d
		}
	default:
		return -2
	}
}

// Update straight-line constant-slot map `ks` after emitting `ins`, invalidating conservatively on writes to rbp/frame.
// local
func xaBeX64UpNextKs(ins any, op any, smin any, ks any, acc any) any {
	if (smin == 0) {
		return nil
	} else if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 59) || (op == 60)) {
		return nil
	} else if (op == 9) {
		if (ks == nil) {
			return nil
		} else {
			return xaBeX64UpKeepCallKs(ks, nil)
		}
	} else if ((op == 20) && pairp(acc) && alEqual(alHead(acc), []any{1, 5, 4})) {
		return []any{alCons(-8, nth(1, ins))}
	} else if ((op == 3) && (nth(1, ins) == 5)) {
		if (ks == nil) {
			return nil
		} else {
			return xaBeX64PeepAlDelSlotOverlap(nth(2, ins), 8, ks, nil)
		}
	} else if ((op == 142) && (nth(1, ins) == 5)) {
		off := nth(2, ins)
		if ((off == -8) || ((off < -8) && (off >= smin))) {
			return alCons(alCons(off, nth(3, ins)), func() any { if (ks == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(off, 8, ks, nil) }())
		} else {
			return nil
		}
	} else if (xaBeX64UpSafeDef(ins, op) >= -1) {
		return ks
	} else {
		return nil
	}
}

// Update straight-line `[rbp+off] -> reg` cache `sm` after emitting `ins`.
// local
func xaBeX64UpNextSm(ins any, op any, smin any, sm any) any {
	if (smin == 0) {
		return nil
	} else if ((op == 3) && (nth(1, ins) == 5)) {
		off := nth(2, ins)
		r := nth(3, ins)
		sm0 := func() any { if (sm == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(off, 8, sm, nil) }()
		if ((off < -8) && (off >= smin) && (!(r == 4)) && (!(r == 5))) {
			return alCons(alCons(off, r), sm0)
		} else {
			return sm0
		}
	} else if ((op == 142) && (nth(1, ins) == 5)) {
		if (sm == nil) {
			return nil
		} else {
			return xaBeX64PeepAlDelSlotOverlap(nth(2, ins), 8, sm, nil)
		}
	} else if ((op == 2) &&
		(nth(2, ins) == 5) &&
		(nth(3, ins) < -8) &&
		(nth(3, ins) >= smin) &&
		(!(nth(1, ins) == 4)) &&
		(!(nth(1, ins) == 5))) {
		d := nth(1, ins)
		off := nth(3, ins)
		sm0 := func() any { if (sm == nil) { return nil }; return xaBeX64PeepAlDelSlotReg(d, xaBeX64PeepAlDelSlotOverlap(off, 8, sm, nil), nil) }()
		return alCons(alCons(off, d), sm0)
	} else {
		sd := xaBeX64UpSafeDef(ins, op)
		if (sd == -1) {
			return sm
		} else if (sd >= 0) {
			if (sm == nil) {
				return nil
			} else {
				return xaBeX64PeepAlDelSlotReg(sd, sm, nil)
			}
		} else {
			return nil
		}
	}
}

// True when any instruction in `xs` escapes a frame address at or above `esc-lim` (0 rejects any `rbp`/`rsp` escape).
// local
func xaBeX64UpEscRbpP(xs any, escLim any) any {
	if (xs == nil) {
		return nil
	} else {
		x := alHead(xs)
		op := alHead(x)
		if (((op == 14) &&
				((nth(2, x) == 4) ||
					((nth(2, x) == 5) && ((escLim >= 0) || (!(numberp(nth(3, x)))) || (nth(3, x) >= escLim))))) ||
			((op == 148) && ((nth(2, x) == 5) || (nth(3, x) == 5) || (nth(2, x) == 4))) ||
			((op == 1) &&
				(((nth(2, x) == 5) && (!(nth(1, x) == 4))) || ((nth(2, x) == 4) && (!(nth(1, x) == 5)))))) {
			return true
		} else {
			return xaBeX64UpEscRbpP(alTail(xs), escLim)
		}
	}
}

// Final single-pass microarch cleanup: dead `[rbp+off]` stores, dup const slots, slot->reg reload forward, copy-chain
// break, branch-over-jmp inversion, fallthrough jmp deletion, and `cmp`/`test`+`jcc` macro-fusion adjacency.
// local
func xaBeX64UpWalk(xs any, smin any, ks any, sm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((smin < 0) &&
			((op == 142) || (op == 3)) &&
			(nth(1, ins) == 5) &&
			alTruthy(func() any {
				off := nth(2, ins)
				return alAnd(
					(off < -8),
					func() any {
						return alAnd(
							(off >= smin),
							func() any {
								return alAnd(((off & 7) == 0), func() any { return xaBeX64UpDeadRbpStP(off, r1, 16) })
							},
						)
					},
				)
			}())) {
			return xaBeX64UpWalk(
				r1,
				smin,
				func() any { if (ks == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(nth(2, ins), 8, ks, nil) }(),
				func() any { if (sm == nil) { return nil }; return xaBeX64PeepAlDelSlotOverlap(nth(2, ins), 8, sm, nil) }(),
				acc,
			)
		} else if ((smin < 0) &&
			(op == 142) &&
			(nth(1, ins) == 5) &&
			(!(ks == nil)) &&
			alTruthy(func() any {
				off := nth(2, ins)
				return (((off == -8) || ((off < -8) && (off >= smin))) &&
					alEqual(xaBeX64PeepAlGet(off, ks), nth(3, ins)))
			}())) {
			return xaBeX64UpWalk(r1, smin, ks, sm, acc)
		} else if ((smin < 0) &&
			(op == 2) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) < -8) &&
			(nth(3, ins) >= smin) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(((!(ks == nil)) && numberp(xaBeX64PeepAlGet(nth(3, ins), ks))) ||
				((!(sm == nil)) && (!(xaBeX64PeepAlGet(nth(3, ins), sm) == nil))))) {
			d := nth(1, ins)
			off := nth(3, ins)
			kv := func() any { if (ks == nil) { return nil }; return xaBeX64PeepAlGet(off, ks) }()
			sr := func() any { if numberp(kv) { return nil }; return xaBeX64PeepAlGet(off, sm) }()
			if numberp(kv) {
				return xaBeX64UpWalk(
					r1,
					smin,
					ks,
					func() any { if (sm == nil) { return nil }; return xaBeX64PeepAlDelSlotReg(d, sm, nil) }(),
					alCons([]any{4, d, kv}, acc),
				)
			} else if (sr == d) {
				return xaBeX64UpWalk(r1, smin, ks, sm, acc)
			} else {
				return xaBeX64UpWalk(
					r1,
					smin,
					ks,
					func() any { if (sm == nil) { return nil }; return xaBeX64PeepAlDelSlotReg(d, sm, nil) }(),
					alCons([]any{1, d, sr}, acc),
				)
			}
		} else if ((op == 1) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			(!(nth(2, ins) == 4)) &&
			(!(nth(2, ins) == 5)) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 1) &&
			(nth(2, alHead(r1)) == nth(1, ins)) &&
			(!(nth(1, alHead(r1)) == 4)) &&
			(!(nth(1, alHead(r1)) == 5)) &&
			(!(nth(1, alHead(r1)) == nth(2, ins)))) {
			m2 := []any{1, nth(1, alHead(r1)), nth(2, ins)}
			sm1 := xaBeX64UpNextSm(m2, 1, smin, xaBeX64UpNextSm(ins, 1, smin, sm))
			return xaBeX64UpWalk(alTail(r1), smin, ks, sm1, alCons(m2, alCons(ins, acc)))
		} else if (((op == 5) || (op == 6)) &&
			alTruthy(xaBeX64InvertibleCcP(nth(1, ins))) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 7) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(r1)))) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 0) &&
			alEqual(nth(1, alHead(alTail(r1))), nth(2, ins))) {
			return xaBeX64UpWalk(
				alTail(r1),
				smin,
				ks,
				sm,
				alCons([]any{5, xaBeX64InvertCc(nth(1, ins)), nth(1, alHead(r1))}, acc),
			)
		} else if ((op == 7) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 0) &&
			alEqual(nth(1, alHead(r1)), nth(1, ins))) {
			return xaBeX64UpWalk(r1, smin, ks, sm, acc)
		} else if (pairp(r1) &&
			pairp(alTail(r1)) &&
			((alHead(alHead(alTail(r1))) == 5) || (alHead(alHead(alTail(r1))) == 6)) &&
			alTruthy(xaBeX64UpCmpIndepP(ins, alHead(r1)))) {
			ks1 := xaBeX64UpNextKs(alHead(r1), alHead(alHead(r1)), smin, ks, acc)
			sm1 := xaBeX64UpNextSm(alHead(r1), alHead(alHead(r1)), smin, sm)
			return xaBeX64UpWalk(
				alTail(alTail(r1)),
				smin,
				ks1,
				sm1,
				alCons(alHead(alTail(r1)), alCons(ins, alCons(alHead(r1), acc))),
			)
		} else {
			return xaBeX64UpWalk(
				r1,
				smin,
				xaBeX64UpNextKs(ins, op, smin, ks, acc),
				xaBeX64UpNextSm(ins, op, smin, sm),
				alCons(ins, acc),
			)
		}
	}
}

// True when `xs` contains a `(23/24 r _); (5/6 "o" _); (1 _ r)` overflow-copy candidate (0-alloc prescan).
// local
func xaBeX64OvfHasJoP(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil) || (alTail(alTail(xs)) == nil)) {
		return nil
	} else if alTruthy(func() any {
		x := alHead(xs)
		y := alHead(alTail(xs))
		z := nth(2, xs)
		return (((alHead(x) == 23) || (alHead(x) == 24)) &&
			((alHead(y) == 5) || (alHead(y) == 6)) &&
			alEqual(nth(1, y), "o") &&
			(alHead(z) == 1) &&
			(nth(2, z) == nth(1, x)))
	}()) {
		return true
	} else {
		return xaBeX64OvfHasJoP(alTail(xs))
	}
}

// True when caller-saved GPR `r` is proven dead along straight-line `xs` (clobbered, overwritten, or dead in `ret-mask` at `ret`).
// local
func xaBeX64OvfDeadP(r any, xs any, ltM any, callArityM any, retMask any, fuel int64) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rb := alWrap(alShl(1, r))
		if ((op == 0) || (op == 51) || (op == 191)) {
			return xaBeX64OvfDeadP(r, alTail(xs), ltM, callArityM, retMask, alWrap((fuel - 1)))
		} else if (op == 21) {
			return ((retMask & rb) == 0)
		} else if (op == 9) {
			return ((xaBeX64LvCallUseMask(nth(1, ins), callArityM) & rb) == 0)
		} else if (((op == 7) || (op == 8)) && alHas(ltM, nth(1, ins))) {
			return xaBeX64OvfDeadP(r, alGet(ltM, nth(1, ins)), ltM, callArityM, retMask, alWrap((fuel - 1)))
		} else if ((((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == r)) ||
			(((op == 27) || (op == 163)) && (nth(1, ins) == r) && (nth(2, ins) == r)) ||
			(((op == 1) ||
					(op == 2) ||
					(op == 14) ||
					(op == 38) ||
					(op == 135) ||
					(op == 143) ||
					(op == 245) ||
					(op == 261)) &&
				(nth(1, ins) == r) &&
				(!(nth(2, ins) == r)))) {
			return true
		} else if (alEqual(ins, []any{1, 4, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			alEqual(ins, []any{150, 224, 0}) ||
			alTruthy(func() any {
				mw := xaBeX64LvStraightRwMask(ins)
				return ((mw >= 0) && ((mw & rb) == 0))
			}())) {
			return xaBeX64OvfDeadP(r, alTail(xs), ltM, callArityM, retMask, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Match `(1 r a); mid[0..6]; (23/24 r b); (5/6 "o" L_slow); (1 dst r)` where `dst` is `a` (or `b` for `add`) and `r` is
// dead on all exits, returning `(list rev-mid new-alu undo-alu L_slow rest)` or nil.
// local
func xaBeX64OvfMatch(r any, a any, xs any, ltM any, callArityM any, retMask any, fuel int64, mid any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (((op == 23) || (op == 24)) &&
			(nth(1, ins) == r) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			alTruthy(func() any {
				b := nth(2, ins)
				jo := alHead(r1)
				mv := alHead(alTail(r1))
				return alAnd(
					(!(b == r)),
					func() any {
						return alAnd(
							(!(b == a)),
							func() any {
								return alAnd(
									(!(b == 4)),
									func() any {
										return alAnd(
											(!(b == 5)),
											func() any {
												return alAnd(
													((alHead(jo) == 5) || (alHead(jo) == 6)),
													func() any {
														return alAnd(
															alEqual(nth(1, jo), "o"),
															func() any {
																return alAnd(
																	alHas(ltM, nth(2, jo)),
																	func() any {
																		return alAnd(
																			(alHead(mv) == 1),
																			func() any {
																				return alAnd(
																					(nth(2, mv) == r),
																					func() any {
																						return func() any {
																							dst := nth(1, mv)
																							lslow := nth(2, jo)
																							return alAnd(
																								((dst == a) || ((op == 23) && (dst == b))),
																								func() any {
																									return alAnd(
																										xaBeX64OvfDeadP(r, alGet(ltM, lslow), ltM, callArityM, retMask, 16),
																										func() any {
																											return alAnd(
																												xaBeX64PpFlagsDeadP(alGet(ltM, lslow), 16),
																												func() any {
																													return xaBeX64OvfDeadP(r, alTail(alTail(r1)), ltM, callArityM, retMask, 16)
																												},
																											)
																										},
																									)
																								},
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
					},
				)
			}())) {
			b := nth(2, ins)
			jo := alHead(r1)
			dst := nth(1, alHead(alTail(r1)))
			oth := func() any { if (dst == a) { return b }; return a }()
			return []any{
				mid,
				[]any{op, dst, oth},
				[]any{func() any { if (op == 23) { return 24 }; return 23 }(), dst, oth},
				nth(2, jo),
				alTail(alTail(r1)),
			}
		} else if (fuel <= 0) {
			return nil
		} else if (((op == 5) || (op == 6)) &&
			alHas(ltM, nth(2, ins)) &&
			alTruthy(xaBeX64OvfDeadP(r, alGet(ltM, nth(2, ins)), ltM, callArityM, retMask, 16))) {
			return xaBeX64OvfMatch(r, a, r1, ltM, callArityM, retMask, alWrap((fuel - 1)), alCons(ins, mid))
		} else if ((((op == 1) ||
					(op == 4) ||
					(op == 14) ||
					(op == 25) ||
					(op == 26) ||
					(op == 27) ||
					(op == 31) ||
					(op == 32) ||
					(op == 33)) &&
				(!(nth(1, ins) == r)) &&
				(!(nth(1, ins) == a)) &&
				((op == 4) || (op == 31) || (op == 32) || (op == 33) || (!(nth(2, ins) == r)))) ||
			(((op == 10) || (op == 13)) && (!(nth(1, ins) == r))) ||
			(((op == 22) || (op == 28) || (op == 263)) && (!(nth(1, ins) == r)) && (!(nth(2, ins) == r)))) {
			return xaBeX64OvfMatch(r, a, r1, ltM, callArityM, retMask, alWrap((fuel - 1)), alCons(ins, mid))
		} else {
			return nil
		}
	}
}

// Walk `xs` rewriting checked `add`/`sub`+`jo`+`mov` sequences in place with cold 2-insn undo stubs appended at the tail.
// local
func xaBeX64OvfWalk(xs any, ltM any, callArityM any, retMask any, pfx any, nx any, acc any, stubs any) any {
	if (xs == nil) {
		if (stubs == nil) {
			return reverse(acc)
		} else {
			return xaRevPrepend(acc, reverse(stubs))
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 1) &&
			alTruthy(func() any {
				r := nth(1, ins)
				a := nth(2, ins)
				return ((!(r == a)) && ((61496 & alWrap(alShl(1, r))) == 0) && (!(a == 4)) && (!(a == 5)))
			}())) {
			m := xaBeX64OvfMatch(nth(1, ins), nth(2, ins), alTail(xs), ltM, callArityM, retMask, 6, nil)
			if (m == nil) {
				return xaBeX64OvfWalk(alTail(xs), ltM, callArityM, retMask, pfx, nx, alCons(ins, acc), stubs)
			} else {
				ulbl := alCat(pfx, alStr(nx))
				return xaBeX64OvfWalk(
					nth(4, m),
					ltM,
					callArityM,
					retMask,
					pfx,
					alWrap((nx + 1)),
					alCons([]any{5, "o", ulbl}, alCons(nth(1, m), xaAppendFast(nth(0, m), acc))),
					alCons([]any{7, nth(3, m)}, alCons(nth(2, m), alCons([]any{0, ulbl}, stubs))),
				)
			}
		} else {
			return xaBeX64OvfWalk(alTail(xs), ltM, callArityM, retMask, pfx, nx, alCons(ins, acc), stubs)
		}
	}
}

// True when IR `xs` writes or reads TC MV lanes (`gs:[216]`/`gs:[224]`), matching `xa-be-x64-lv-split`.
// local
func xaBeX64OvfHasMvP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 71) && ((nth(1, ins) == 216) || (nth(1, ins) == 224))) ||
			((op == 70) && (nth(2, ins) == 224))) {
			return true
		} else {
			return xaBeX64OvfHasMvP(alTail(xs))
		}
	}
}

// Collapse checked fixnum `add`/`sub` copy-around-overflow (`mov t,a; ...; add/sub t,b; jo L; mov dst,t`) into
// in-place `add/sub dst,other; jo L_undo` with a cold 2-insn exact modular undo stub `(sub/add dst,other; jmp L)`.
func xaBeX64OvfUndo(ir any, callArityM any, mvRetP any) any {
	if ((ir == nil) ||
		(!(alHead(alHead(ir)) == 0)) ||
		(!(stringp(nth(1, alHead(ir))))) ||
		(!alTruthy(xaBeX64OvfHasJoP(ir)))) {
		return ir
	} else {
		rm := func() any { if (alTruthy(mvRetP) || alTruthy(xaBeX64OvfHasMvP(ir))) { return 61759 }; return 61497 }()
		return xaBeX64OvfWalk(
			ir,
			xaBeX64PpLblTails(ir, map[any]any{}),
			callArityM,
			rm,
			alCat(".Lovf_", nth(1, alHead(ir)), "_"),
			0,
			nil,
			nil,
		)
	}
}

// Run final microarchitectural polish over a compiled x86-64 function IR (guarded or raw).
func xaBeX64UarchPost(ir any, fr any, hasFpGetP any) any {
	if (ir == nil) {
		return ir
	} else {
		ct := ((!(xaBeX64FrCountedP(fr) == nil)) && (!(alEqual(xaBeX64FrCountedP(fr), 0))))
		alP := (xaBeX64FrAllocaBase(fr) < 0)
		stTop := func() any { if alTruthy(ct) { return alWrap((-8 - alWrap((8 * xaBeX64FrStageStart(fr))))) }; return 0 }()
		escLim := func() any {
			if alTruthy(hasFpGetP) {
				return 0
			} else if alTruthy(ct) {
				if alTruthy(alP) {
					return xaAirRaMax2(stTop, xaBeX64FrTmp3(fr))
				} else {
					return stTop
				}
			} else if alTruthy(alP) {
				return xaBeX64FrTmp3(fr)
			} else {
				return 0
			}
		}()
		smin := func() any {
			if alTruthy(hasFpGetP) {
				return 0
			} else if (!(alTruthy(xaBeX64UpEscRbpP(ir, 0)))) {
				if alTruthy(alP) {
					return xaBeX64FrTmp3(fr)
				} else {
					return -1000000000
				}
			} else if ((escLim < 0) && (!(alTruthy(xaBeX64UpEscRbpP(ir, escLim))))) {
				return escLim
			} else {
				return 0
			}
		}()
		return xaBeX64UpWalk(ir, smin, nil, nil, nil)
	}
}

