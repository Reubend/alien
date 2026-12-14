// [Alien pure view (go) | 106 fns, 0 structs | 0 effectful]
// effects: pmap=1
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

// Counts the number of active arena frames currently nested on a LIFO region stack.
func xaAirVStackArenaDepth(rstk any, acc any) any {
	if (rstk == nil) {
		return acc
	} else if alEq(alHead(rstk), alSym("arena")) {
		return xaAirVStackArenaDepth(alTail(rstk), alWrap((acc + 1)))
	} else {
		return xaAirVStackArenaDepth(alTail(rstk), acc)
	}
}

// Returns the innermost active (catch hid blk idx) frame on a LIFO region stack, or nil.
func xaAirVStackCatchFrame(rstk any) any {
	if (rstk == nil) {
		return nil
	} else if (pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) {
		return alHead(rstk)
	} else {
		return xaAirVStackCatchFrame(alTail(rstk))
	}
}

// Returns the arena nesting depth strictly below the innermost active catch frame on `rstk`.
func xaAirVStackCatchArenaDepth(rstk any) any {
	if (rstk == nil) {
		return 0
	} else if (pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) {
		return xaAirVStackArenaDepth(alTail(rstk), 0)
	} else {
		return xaAirVStackCatchArenaDepth(alTail(rstk))
	}
}

// Rejects handler uses of SSA values defined in the same block at or after the h.catch.enter site.
func xaAirVCheckLateCatchVars(vars any, ceBlk any, ceIdx any, valtbl any, fnName any, blkName any, src any, errs any) any {
	if (vars == nil) {
		return errs
	} else {
		vn := alHead(vars)
		ve := xaAirVValEntry(vn, valtbl)
		if (ve == nil) {
			return xaAirVCheckLateCatchVars(alTail(vars), ceBlk, ceIdx, valtbl, fnName, blkName, src, errs)
		} else {
			defBlk := nth(3, ve)
			defIdx := nth(4, ve)
			if ((defBlk == ceBlk) && (defIdx >= ceIdx)) {
				return xaAirVCheckLateCatchVars(
					alTail(vars),
					ceBlk,
					ceIdx,
					valtbl,
					fnName,
					blkName,
					src,
					xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						alCat("Catch handler uses value ", alCat(alStr(vn), " defined after h.catch.enter")),
					),
				)
			} else {
				return xaAirVCheckLateCatchVars(alTail(vars), ceBlk, ceIdx, valtbl, fnName, blkName, src, errs)
			}
		}
	}
}

// Audits all instruction and terminator uses in a handler block for post-h.catch.enter definitions.
func xaAirVCheckLateHandlerBlk(hblk any, ceBlk any, ceIdx any, valtbl any, fnName any, errs any) any {
	bname := xaAirBlkName(hblk)
	insts := xaAirBlkInsts(hblk)
	n := xaAirVNinsts(insts)
	e1 := xaAirVCheckLateHandlerInsts(insts, 0, n, ceBlk, ceIdx, valtbl, fnName, bname, errs)
	term := xaAirBlkTerm(hblk)
	if (term == nil) {
		return e1
	} else {
		return xaAirVCheckLateCatchVars(
			xaAirVTermVars(term),
			ceBlk,
			ceIdx,
			valtbl,
			fnName,
			bname,
			xaAirTermSrc(term),
			e1,
		)
	}
}

// Checks all instructions in a handler-reachable block for illegal late-catch variable uses.
func xaAirVCheckLateHandlerInsts(insts any, i any, n any, ceBlk any, ceIdx any, valtbl any, fnName any, blkName any, errs any) any {
	if (i >= n) {
		return errs
	} else {
		inst := xaAirVInstAt(insts, i)
		return xaAirVCheckLateHandlerInsts(
			insts,
			alWrap((i + 1)),
			n,
			ceBlk,
			ceIdx,
			valtbl,
			fnName,
			blkName,
			xaAirVCheckLateCatchVars(
				xaAirVInstVars(inst),
				ceBlk,
				ceIdx,
				valtbl,
				fnName,
				blkName,
				xaAirInstSrc(inst),
				errs,
			),
		)
	}
}

// Enqueues unvisited successor blocks onto a traversal worklist while updating the visited set.
func xaAirVPushUnvisited(succs any, wl any, visited any) any {
	if (succs == nil) {
		return alCons(wl, visited)
	} else {
		s := alHead(succs)
		if alTruthy(xaSbHasP(s, visited)) {
			return xaAirVPushUnvisited(alTail(succs), wl, visited)
		} else {
			return xaAirVPushUnvisited(alTail(succs), alCons(s, wl), xaSbPut(s, true, visited))
		}
	}
}

// Worklist traversal checking all blocks reachable from a catch handler for post-h.catch.enter uses.
func xaAirVCheckLateHandlerWl(wl any, visited any, ceBlk any, ceIdx any, blocks any, succsM any, valtbl any, fnName any, errs any) any {
	if (wl == nil) {
		return errs
	} else {
		bid := alHead(wl)
		rem := alTail(wl)
		blk := xaAirVBlkAt(blocks, bid)
		e1 := xaAirVCheckLateHandlerBlk(blk, ceBlk, ceIdx, valtbl, fnName, errs)
		succs := xaSbGetVal(bid, succsM)
		pr := xaAirVPushUnvisited(succs, rem, visited)
		return xaAirVCheckLateHandlerWl(
			alHead(pr),
			alTail(pr),
			ceBlk,
			ceIdx,
			blocks,
			succsM,
			valtbl,
			fnName,
			e1,
		)
	}
}

// Initiates handler reachability checking (excluding re-entry to the catch block) for late variable uses.
func xaAirVCheckLateHandlerReach(hid any, ceBlk any, ceIdx any, blocks any, succsM any, valtbl any, fnName any, errs any) any {
	if (hid == ceBlk) {
		return errs
	} else {
		vis := xaSbPut(hid, true, xaSbPut(ceBlk, true, map[any]any{}))
		return xaAirVCheckLateHandlerWl([]any{hid}, vis, ceBlk, ceIdx, blocks, succsM, valtbl, fnName, errs)
	}
}

// Abstractly executes catch/arena enter and exit ops on the LIFO region stack, flagging non-LIFO mismatches.
func xaAirVStepRegionInsts(insts any, i any, n any, b any, rstk any, blocks any, blkidx any, succsM any, valtbl any, fnName any, blkName any, errs any, handlerTargets any) any {
	if (i >= n) {
		return []any{rstk, errs, reverse(handlerTargets)}
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		src := xaAirInstSrc(inst)
		if ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter")) {
			hes := xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, nil)
			hid := func() any { if pairp(hes) { return alHead(alHead(hes)) }; return nil }()
			e1 := func() any {
				if (hid == nil) {
					return errs
				} else if (succsM == nil) {
					return xaAirVCheckLateHandlerBlk(xaAirVBlkAt(blocks, hid), b, i, valtbl, fnName, errs)
				} else {
					return xaAirVCheckLateHandlerReach(hid, b, i, blocks, succsM, valtbl, fnName, errs)
				}
			}()
			nht := func() any { if (hid == nil) { return handlerTargets }; return alCons([]any{hid, rstk}, handlerTargets) }()
			nr := alCons([]any{alSym("catch"), hid, b, i}, rstk)
			return xaAirVStepRegionInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				nr,
				blocks,
				blkidx,
				succsM,
				valtbl,
				fnName,
				blkName,
				e1,
				nht,
			)
		} else if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) {
			if ((rstk == nil) || (!(pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))))) {
				return xaAirVStepRegionInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					rstk,
					blocks,
					blkidx,
					succsM,
					valtbl,
					fnName,
					blkName,
					xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						"h.catch.exit without matching active catch frame (non-LIFO)",
					),
					handlerTargets,
				)
			} else {
				return xaAirVStepRegionInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					alTail(rstk),
					blocks,
					blkidx,
					succsM,
					valtbl,
					fnName,
					blkName,
					errs,
					handlerTargets,
				)
			}
		} else if ((!((flags & 32) == 0)) || alEqual(opstr, "h.arena.enter")) {
			return xaAirVStepRegionInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				alCons(alSym("arena"), rstk),
				blocks,
				blkidx,
				succsM,
				valtbl,
				fnName,
				blkName,
				errs,
				handlerTargets,
			)
		} else if ((!((flags & 64) == 0)) || alEqual(opstr, "h.arena.exit")) {
			if ((rstk == nil) || (!(alEq(alHead(rstk), alSym("arena"))))) {
				return xaAirVStepRegionInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					rstk,
					blocks,
					blkidx,
					succsM,
					valtbl,
					fnName,
					blkName,
					xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						"h.arena.exit without matching active arena frame (non-LIFO)",
					),
					handlerTargets,
				)
			} else {
				return xaAirVStepRegionInsts(
					insts,
					alWrap((i + 1)),
					n,
					b,
					alTail(rstk),
					blocks,
					blkidx,
					succsM,
					valtbl,
					fnName,
					blkName,
					errs,
					handlerTargets,
				)
			}
		} else {
			return xaAirVStepRegionInsts(
				insts,
				alWrap((i + 1)),
				n,
				b,
				rstk,
				blocks,
				blkidx,
				succsM,
				valtbl,
				fnName,
				blkName,
				errs,
				handlerTargets,
			)
		}
	}
}

// Propagates an exit region stack to successor blocks and flags stack mismatches at CFG merge points.
func xaAirVPropRstackTargets(targets any, rstk any, blocks any, rstackM any, wl any, inWl any, fnName any, src any, errs any) any {
	if (targets == nil) {
		return []any{rstackM, wl, inWl, errs}
	} else {
		tb := alHead(targets)
		rh := xaSbGet(tb, rstackM)
		if (rh == nil) {
			wp := xaAirVWlPush(tb, wl, inWl)
			return xaAirVPropRstackTargets(
				alTail(targets),
				rstk,
				blocks,
				xaSbPut(tb, rstk, rstackM),
				alHead(wp),
				alTail(wp),
				fnName,
				src,
				errs,
			)
		} else if alEqual(alTail(rh), rstk) {
			return xaAirVPropRstackTargets(alTail(targets), rstk, blocks, rstackM, wl, inWl, fnName, src, errs)
		} else {
			tbname := xaAirBlkName(xaAirVBlkAt(blocks, tb))
			return xaAirVPropRstackTargets(
				alTail(targets),
				rstk,
				blocks,
				rstackM,
				wl,
				inWl,
				fnName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					tbname,
					src,
					alCat("Region stack mismatch at merge block ", alStr(tbname)),
				),
			)
		}
	}
}

// Propagates the pre-catch region stack to each h.catch.enter handler target.
func xaAirVPropRstackHandlers(hlist any, blocks any, rstackM any, wl any, inWl any, fnName any, errs any) any {
	if (hlist == nil) {
		return []any{rstackM, wl, inWl, errs}
	} else {
		h := alHead(hlist)
		res := xaAirVPropRstackTargets(
			[]any{alHead(h)},
			nth(1, h),
			blocks,
			rstackM,
			wl,
			inWl,
			fnName,
			nil,
			errs,
		)
		return xaAirVPropRstackHandlers(
			alTail(hlist),
			blocks,
			alHead(res),
			nth(1, res),
			nth(2, res),
			fnName,
			nth(3, res),
		)
	}
}

// Worklist pass verifying consistent LIFO catch/arena stacks across reachable blocks and empty stacks on exit.
func xaAirVRegionDepthLoop(wl any, inWl any, blocks any, blkidx any, succsM any, valtbl any, rstackM any, fnName any, errs any) any {
	if (wl == nil) {
		return alCons(rstackM, errs)
	} else {
		b := alHead(wl)
		remWl := alTail(wl)
		remIwl := xaAirVSetDel(b, inWl)
		rh := xaSbGet(b, rstackM)
		rstk := alTail(rh)
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		sres := xaAirVStepRegionInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			b,
			rstk,
			blocks,
			blkidx,
			succsM,
			valtbl,
			fnName,
			bname,
			errs,
			nil,
		)
		orstk := alHead(sres)
		e1 := nth(1, sres)
		htargets := nth(2, sres)
		term := xaAirBlkTerm(blk)
		e2 := func() any {
			if (term == nil) {
				return e1
			} else {
				top := alStr(xaAirTermOp(term))
				tsrc := xaAirTermSrc(term)
				if alEqual(top, "ret") {
					if (orstk == nil) {
						return e1
					} else {
						return xaAirVPushErr(e1, fnName, bname, tsrc, "ret with non-empty catch/arena region stack")
					}
				} else if alTruthy(xaAirVTailcallOpP(top)) {
					if (orstk == nil) {
						return e1
					} else {
						return xaAirVPushErr(e1, fnName, bname, tsrc, alCat(top, " illegal inside catch/arena region"))
					}
				} else {
					return e1
				}
			}
		}()
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		tsuccs := xaAirVEdgesToSuccs(tedges, nil)
		pres1 := xaAirVPropRstackTargets(
			tsuccs,
			orstk,
			blocks,
			rstackM,
			remWl,
			remIwl,
			fnName,
			func() any { if (term == nil) { return nil }; return xaAirTermSrc(term) }(),
			e2,
		)
		pres2 := xaAirVPropRstackHandlers(
			htargets,
			blocks,
			alHead(pres1),
			nth(1, pres1),
			nth(2, pres1),
			fnName,
			nth(3, pres1),
		)
		return xaAirVRegionDepthLoop(
			nth(1, pres2),
			nth(2, pres2),
			blocks,
			blkidx,
			succsM,
			valtbl,
			alHead(pres2),
			fnName,
			nth(3, pres2),
		)
	}
}

// Moves arena-allocated SSA values deeper than the new arena depth from live avals into the killed set.
func xaAirVKillArenaAbove(vnames any, avals any, killed any, newAd any) any {
	if (vnames == nil) {
		return alCons(avals, killed)
	} else {
		vn := alHead(vnames)
		ad := xaSbGetVal(vn, avals)
		if ((!(ad == nil)) && (ad > newAd)) {
			return xaAirVKillArenaAbove(alTail(vnames), xaAirVSetDel(vn, avals), xaSbPut(vn, true, killed), newAd)
		} else {
			return xaAirVKillArenaAbove(alTail(vnames), avals, killed, newAd)
		}
	}
}

// Records newly defined val destinations at the current arena depth and clears them from the killed set.
func xaAirVAddArenaDsts(dsts any, ad any, avals any, killed any) any {
	if (dsts == nil) {
		return alCons(avals, killed)
	} else {
		d := alHead(dsts)
		nm := xaAirVDstName(d)
		ty := xaAirVDstType(d)
		k2 := xaAirVSetDel(nm, killed)
		a2 := func() any { if ((ad > 0) && alTruthy(xaAirVTypeIsP(ty, "val"))) { return xaSbPut(nm, ad, avals) }; return avals }()
		return xaAirVAddArenaDsts(alTail(dsts), ad, a2, k2)
	}
}

// Reports verifier errors whenever an instruction or terminator references an arena val killed by h.arena.exit.
func xaAirVCheckKilledVars(vars any, killed any, emitP any, fnName any, blkName any, src any, errs any) any {
	if ((emitP == nil) || (vars == nil)) {
		return errs
	} else {
		vn := alHead(vars)
		if (!(alTruthy(xaSbHasP(vn, killed)))) {
			return xaAirVCheckKilledVars(alTail(vars), killed, emitP, fnName, blkName, src, errs)
		} else {
			return xaAirVCheckKilledVars(
				alTail(vars),
				killed,
				emitP,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Use of killed arena val ", alCat(alStr(vn), " after h.arena.exit")),
				),
			)
		}
	}
}

// Steps arena-lifetime tracking across a block, killing values on h.arena.exit and collecting handler snapshots.
func xaAirVStepArenaInsts(insts any, i any, n any, rstk any, avals any, killed any, orderedVars any, blkidx any, emitP any, fnName any, blkName any, errs any, handlerOuts any) any {
	if (i >= n) {
		return []any{rstk, avals, killed, errs, handlerOuts}
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		dsts := xaAirInstDsts(inst)
		src := xaAirInstSrc(inst)
		ad := xaAirVStackArenaDepth(rstk, 0)
		e1 := xaAirVCheckKilledVars(xaAirVInstVars(inst), killed, emitP, fnName, blkName, src, errs)
		cf := xaAirVStackCatchFrame(rstk)
		nh1 := func() any {
			if ((!(cf == nil)) && (!(nth(1, cf) == nil)) && alTruthy(xaAirVAnyCallOpP(opstr))) {
				hid := nth(1, cf)
				hAd := xaAirVStackCatchArenaDepth(rstk)
				akeys := func() any { if ((avals == nil) || (alLen(avals) == 0)) { return nil }; return mapKeys(avals) }()
				kres := xaAirVKillArenaAbove(akeys, avals, killed, hAd)
				return alCons([]any{[]any{[]any{hid, nil, true}}, alHead(kres), alTail(kres)}, handlerOuts)
			} else {
				return handlerOuts
			}
		}()
		if ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter")) {
			hedges := xaAirVInstHandlerEdgesArgs(xaAirInstArgs(inst), blkidx, nil)
			akeys := func() any { if ((avals == nil) || (alLen(avals) == 0)) { return nil }; return mapKeys(avals) }()
			res := xaAirVKillArenaAbove(akeys, avals, killed, ad)
			hout := []any{hedges, alHead(res), alTail(res)}
			dk := xaAirVAddArenaDsts(dsts, ad, avals, killed)
			hid := func() any { if pairp(hedges) { return alHead(alHead(hedges)) }; return nil }()
			nr := alCons([]any{alSym("catch"), hid, 0, 0}, rstk)
			return xaAirVStepArenaInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				alHead(dk),
				alTail(dk),
				orderedVars,
				blkidx,
				emitP,
				fnName,
				blkName,
				e1,
				alCons(hout, nh1),
			)
		} else if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) {
			nr := func() any { if (pairp(rstk) && pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) { return alTail(rstk) }; return rstk }()
			nad := xaAirVStackArenaDepth(nr, 0)
			dk := xaAirVAddArenaDsts(dsts, nad, avals, killed)
			return xaAirVStepArenaInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				alHead(dk),
				alTail(dk),
				orderedVars,
				blkidx,
				emitP,
				fnName,
				blkName,
				e1,
				nh1,
			)
		} else if ((!((flags & 32) == 0)) || alEqual(opstr, "h.arena.enter")) {
			nr := alCons(alSym("arena"), rstk)
			nad := alWrap((ad + 1))
			dk := xaAirVAddArenaDsts(dsts, nad, avals, killed)
			return xaAirVStepArenaInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				alHead(dk),
				alTail(dk),
				orderedVars,
				blkidx,
				emitP,
				fnName,
				blkName,
				e1,
				nh1,
			)
		} else if ((!((flags & 64) == 0)) || alEqual(opstr, "h.arena.exit")) {
			nr := func() any { if (pairp(rstk) && alEq(alHead(rstk), alSym("arena"))) { return alTail(rstk) }; return rstk }()
			nad := xaAirVStackArenaDepth(nr, 0)
			akeys := func() any { if ((avals == nil) || (alLen(avals) == 0)) { return nil }; return mapKeys(avals) }()
			kres := xaAirVKillArenaAbove(akeys, avals, killed, nad)
			dk := xaAirVAddArenaDsts(dsts, nad, alHead(kres), alTail(kres))
			return xaAirVStepArenaInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				alHead(dk),
				alTail(dk),
				orderedVars,
				blkidx,
				emitP,
				fnName,
				blkName,
				e1,
				nh1,
			)
		} else {
			dk := xaAirVAddArenaDsts(dsts, ad, avals, killed)
			return xaAirVStepArenaInsts(
				insts,
				alWrap((i + 1)),
				n,
				rstk,
				alHead(dk),
				alTail(dk),
				orderedVars,
				blkidx,
				emitP,
				fnName,
				blkName,
				e1,
				nh1,
			)
		}
	}
}

// Joins two arena-depth maps at a merge point by taking the maximum (deepest) arena depth per value.
func xaAirVMergeArenaValsLoop(keys any, m1 any, m2 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		v1 := xaSbGetVal(k, m1)
		v2 := xaSbGetVal(k, m2)
		if ((v1 == nil) && (v2 == nil)) {
			return xaAirVMergeArenaValsLoop(alTail(keys), m1, m2, acc)
		} else if (v1 == nil) {
			return xaAirVMergeArenaValsLoop(alTail(keys), m1, m2, xaSbPut(k, v2, acc))
		} else if (v2 == nil) {
			return xaAirVMergeArenaValsLoop(alTail(keys), m1, m2, xaSbPut(k, v1, acc))
		} else {
			v := func() any { if (v1 >= v2) { return v1 }; return v2 }()
			return xaAirVMergeArenaValsLoop(alTail(keys), m1, m2, xaSbPut(k, v, acc))
		}
	}
}

// Checks key-by-key depth equality between two arena-value depth maps of equal size.
func xaAirVArenaValsEqLoop(keys any, m1 any, m2 any) any {
	if (keys == nil) {
		return true
	} else {
		k := alHead(keys)
		v1 := xaSbGetVal(k, m1)
		v2 := xaSbGetVal(k, m2)
		if ((v1 == nil) && (v2 == nil)) {
			return xaAirVArenaValsEqLoop(alTail(keys), m1, m2)
		} else if ((v1 == nil) || (v2 == nil)) {
			return nil
		} else if (v1 == v2) {
			return xaAirVArenaValsEqLoop(alTail(keys), m1, m2)
		} else {
			return nil
		}
	}
}

// Tests whether two arena-value depth maps are identical for dataflow fixpoint convergence.
func xaAirVArenaValsEqP(m1 any, m2 any, orderedVars any) any {
	n1 := func() any { if (m1 == nil) { return 0 }; return alLen(m1) }()
	n2 := func() any { if (m2 == nil) { return 0 }; return alLen(m2) }()
	if (!(n1 == n2)) {
		return nil
	} else if (n1 == 0) {
		return true
	} else {
		return xaAirVArenaValsEqLoop(mapKeys(m1), m1, m2)
	}
}

// Transfers arena-depth and killed status from edge arguments to a successor block's parameters.
func xaAirVArenaEdgeParams(argOps any, params any, tbAd any, aout any, kout any, aacc any, kacc any) any {
	if ((argOps == nil) || (params == nil)) {
		return alCons(aacc, kacc)
	} else {
		aop := alHead(argOps)
		bp := alHead(params)
		bnm := xaAirVParamName(bp)
		bty := xaAirVParamType(bp)
		if alEq(xaAirVOpTag(aop), alSym("var")) {
			anm := xaAirVOpArg1(aop)
			k2 := func() any { if (!(alTruthy(xaSbHasP(anm, kout)))) { return kacc }; return xaSbPut(bnm, true, kacc) }()
			ad := xaSbGetVal(anm, aout)
			a2 := func() any { if (alTruthy(xaAirVTypeIsP(bty, "val")) && (!(ad == nil))) { return xaSbPut(bnm, ad, aacc) }; return aacc }()
			return xaAirVArenaEdgeParams(alTail(argOps), alTail(params), tbAd, aout, kout, a2, k2)
		} else {
			return xaAirVArenaEdgeParams(alTail(argOps), alTail(params), tbAd, aout, kout, aacc, kacc)
		}
	}
}

// Propagates arena-value and killed sets across outgoing CFG edges, enqueuing successors on changes.
func xaAirVPropArenaEdges(edges any, aout any, kout any, blocks any, rstackM any, ainM any, kinM any, wl any, inWl any, orderedVars any) any {
	if (edges == nil) {
		return []any{ainM, kinM, wl, inWl}
	} else {
		ed := alHead(edges)
		tb := alHead(ed)
		argOps := nth(1, ed)
		tblk := xaAirVBlkAt(blocks, tb)
		tparams := xaAirBlkParams(tblk)
		rh := xaSbGet(tb, rstackM)
		tbAd := func() any { if (rh == nil) { return 0 }; return xaAirVStackArenaDepth(alTail(rh), 0) }()
		aclean := xaAirVSetDelParams(tparams, aout)
		kclean := xaAirVSetDelParams(tparams, kout)
		ep := xaAirVArenaEdgeParams(argOps, tparams, tbAd, aout, kout, aclean, kclean)
		edgeA := alHead(ep)
		edgeK := alTail(ep)
		oldAh := xaSbGet(tb, ainM)
		oldKh := xaSbGet(tb, kinM)
		seenP := (!(oldAh == nil))
		newA := func() any {
			if (seenP == nil) {
				return edgeA
			} else if ((alTail(oldAh) == nil) || (alLen(alTail(oldAh)) == 0)) {
				return edgeA
			} else if ((edgeA == nil) || (alLen(edgeA) == 0)) {
				return alTail(oldAh)
			} else {
				return xaAirVMergeArenaValsLoop(mapKeys(edgeA), alTail(oldAh), edgeA, alTail(oldAh))
			}
		}()
		newK := func() any { if (seenP == nil) { return edgeK }; return xaAirVSetUnion(alTail(oldKh), edgeK, orderedVars) }()
		changed := alOr(
			(seenP == nil),
			func() any {
				return alOr(
					(!(alTruthy(xaAirVArenaValsEqP(alTail(oldAh), newA, orderedVars)))),
					func() any {
						return xaAirVSetGrewP(alTail(oldKh), newK)
					},
				)
			},
		)
		wp := func() any { if alTruthy(changed) { return xaAirVWlPush(tb, wl, inWl) }; return alCons(wl, inWl) }()
		return xaAirVPropArenaEdges(
			alTail(edges),
			aout,
			kout,
			blocks,
			rstackM,
			xaSbPut(tb, newA, ainM),
			xaSbPut(tb, newK, kinM),
			alHead(wp),
			alTail(wp),
			orderedVars,
		)
	}
}

// Propagates mid-block catch/call arena snapshots to handler targets during arena dataflow.
func xaAirVPropArenaHandlers(houts any, blocks any, rstackM any, ainM any, kinM any, wl any, inWl any, orderedVars any) any {
	if (houts == nil) {
		return []any{ainM, kinM, wl, inWl}
	} else {
		ho := alHead(houts)
		res := xaAirVPropArenaEdges(
			alHead(ho),
			nth(1, ho),
			nth(2, ho),
			blocks,
			rstackM,
			ainM,
			kinM,
			wl,
			inWl,
			orderedVars,
		)
		return xaAirVPropArenaHandlers(
			alTail(houts),
			blocks,
			rstackM,
			alHead(res),
			nth(1, res),
			nth(2, res),
			nth(3, res),
			orderedVars,
		)
	}
}

// Forward fixpoint dataflow computing may-be-arena-allocated and may-be-killed value sets across blocks.
func xaAirVArenaDfLoop(wl any, inWl any, blocks any, blkidx any, rstackM any, ainM any, kinM any, orderedVars any) any {
	if (wl == nil) {
		return alCons(ainM, kinM)
	} else {
		b := alHead(wl)
		remWl := alTail(wl)
		remIwl := xaAirVSetDel(b, inWl)
		rh := xaSbGet(b, rstackM)
		if (rh == nil) {
			return xaAirVArenaDfLoop(remWl, remIwl, blocks, blkidx, rstackM, ainM, kinM, orderedVars)
		} else {
			rstk := alTail(rh)
			blk := xaAirVBlkAt(blocks, b)
			insts := xaAirBlkInsts(blk)
			ai := func() any {
				h := xaSbGet(b, ainM)
				if (h == nil) {
					return map[any]any{}
				} else {
					return alTail(h)
				}
			}()
			ki := func() any {
				h := xaSbGet(b, kinM)
				if (h == nil) {
					return map[any]any{}
				} else {
					return alTail(h)
				}
			}()
			sres := xaAirVStepArenaInsts(
				insts,
				0,
				xaAirVNinsts(insts),
				rstk,
				ai,
				ki,
				orderedVars,
				blkidx,
				nil,
				nil,
				nil,
				nil,
				nil,
			)
			orstk := alHead(sres)
			aout := nth(1, sres)
			kout := nth(2, sres)
			houts0 := nth(4, sres)
			term := xaAirBlkTerm(blk)
			cf := xaAirVStackCatchFrame(orstk)
			houts := func() any {
				if ((!(term == nil)) &&
					(!(cf == nil)) &&
					(!(nth(1, cf) == nil)) &&
					alEqual(alStr(xaAirTermOp(term)), "h.catch-ret")) {
					hid := nth(1, cf)
					hAd := xaAirVStackCatchArenaDepth(orstk)
					akeys := func() any { if ((aout == nil) || (alLen(aout) == 0)) { return nil }; return mapKeys(aout) }()
					kres := xaAirVKillArenaAbove(akeys, aout, kout, hAd)
					return alCons([]any{[]any{[]any{hid, nil, true}}, alHead(kres), alTail(kres)}, houts0)
				} else {
					return houts0
				}
			}()
			tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
			p1 := xaAirVPropArenaEdges(
				tedges,
				aout,
				kout,
				blocks,
				rstackM,
				ainM,
				kinM,
				remWl,
				remIwl,
				orderedVars,
			)
			p2 := xaAirVPropArenaHandlers(
				houts,
				blocks,
				rstackM,
				alHead(p1),
				nth(1, p1),
				nth(2, p1),
				nth(3, p1),
				orderedVars,
			)
			return xaAirVArenaDfLoop(
				nth(2, p2),
				nth(3, p2),
				blocks,
				blkidx,
				rstackM,
				alHead(p2),
				nth(1, p2),
				orderedVars,
			)
		}
	}
}

// Emits final use-after-h.arena.exit diagnostics across all blocks using the converged arena dataflow result.
func xaAirVArenaEmitBlks(blocks any, b any, nb any, rstackM any, ainM any, kinM any, orderedVars any, blkidx any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		rh := xaSbGet(b, rstackM)
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		ai := func() any {
			h := xaSbGet(b, ainM)
			if (h == nil) {
				return map[any]any{}
			} else {
				return alTail(h)
			}
		}()
		ki := func() any {
			h := xaSbGet(b, kinM)
			if (h == nil) {
				return map[any]any{}
			} else {
				return alTail(h)
			}
		}()
		sres := xaAirVStepArenaInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			rstk,
			ai,
			ki,
			orderedVars,
			blkidx,
			true,
			fnName,
			bname,
			errs,
			nil,
		)
		kout := nth(2, sres)
		e1 := nth(3, sres)
		term := xaAirBlkTerm(blk)
		e2 := func() any { if (term == nil) { return e1 }; return xaAirVCheckKilledVars(xaAirVTermVars(term), kout, true, fnName, bname, xaAirTermSrc(term), e1) }()
		return xaAirVArenaEmitBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			rstackM,
			ainM,
			kinM,
			orderedVars,
			blkidx,
			fnName,
			e2,
		)
	}
}

// Checks unreachable blocks in isolation for non-LIFO region ops and ret/tailcall with open regions.
func xaAirVCheckUnreachRegions(blocks any, b any, nb any, rstackM any, blkidx any, succsM any, valtbl any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else if alTruthy(xaSbHasP(b, rstackM)) {
		return xaAirVCheckUnreachRegions(
			blocks,
			alWrap((b + 1)),
			nb,
			rstackM,
			blkidx,
			succsM,
			valtbl,
			fnName,
			errs,
		)
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		sres := xaAirVStepRegionInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			b,
			nil,
			blocks,
			blkidx,
			succsM,
			valtbl,
			fnName,
			bname,
			errs,
			nil,
		)
		orstk := alHead(sres)
		e1 := nth(1, sres)
		term := xaAirBlkTerm(blk)
		e2 := func() any {
			if (term == nil) {
				return e1
			} else {
				top := alStr(xaAirTermOp(term))
				tsrc := xaAirTermSrc(term)
				if (alEqual(top, "ret") && (!(orstk == nil))) {
					return xaAirVPushErr(e1, fnName, bname, tsrc, "ret with non-empty catch/arena region stack")
				} else if (alTruthy(xaAirVTailcallOpP(top)) && (!(orstk == nil))) {
					return xaAirVPushErr(e1, fnName, bname, tsrc, alCat(top, " illegal inside catch/arena region"))
				} else {
					return e1
				}
			}
		}()
		return xaAirVCheckUnreachRegions(
			blocks,
			alWrap((b + 1)),
			nb,
			rstackM,
			blkidx,
			succsM,
			valtbl,
			fnName,
			e2,
		)
	}
}

// Orchestrates LIFO catch/arena stack verification and (when arena ops exist) arena lifetime kill checking.
func xaAirVCheckRegionsCfg(fn any, orderedVars any, checkArenaP any, succsM any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	blkidx := xaAirFnBlkidx(fn)
	valtbl := xaAirFnValtbl(fn)
	fnName := xaAirFnName(fn)
	dres := xaAirVRegionDepthLoop(
		[]any{0},
		xaSbPut(0, true, map[any]any{}),
		blocks,
		blkidx,
		succsM,
		valtbl,
		xaSbPut(0, nil, map[any]any{}),
		fnName,
		errs,
	)
	rstackM := alHead(dres)
	e1 := alTail(dres)
	e2 := xaAirVCheckUnreachRegions(blocks, 0, nb, rstackM, blkidx, succsM, valtbl, fnName, e1)
	if (checkArenaP == nil) {
		return alCons(rstackM, e2)
	} else {
		ares := xaAirVArenaDfLoop(
			[]any{0},
			xaSbPut(0, true, map[any]any{}),
			blocks,
			blkidx,
			rstackM,
			xaSbPut(0, map[any]any{}, map[any]any{}),
			xaSbPut(0, map[any]any{}, map[any]any{}),
			orderedVars,
		)
		return alCons(rstackM, xaAirVArenaEmitBlks(
			blocks,
			0,
			nb,
			rstackM,
			alHead(ares),
			alTail(ares),
			orderedVars,
			blkidx,
			fnName,
			e2,
		))
	}
}

// Builds the CFG and runs region verification with optional arena-kill checking.
func xaAirVCheckRegionsExt(fn any, orderedVars any, checkArenaP any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	blkidx := xaAirFnBlkidx(fn)
	cfg := xaAirVBuildCfgLoop(
		blocks,
		0,
		nb,
		blkidx,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
		map[any]any{},
	)
	return xaAirVCheckRegionsCfg(fn, orderedVars, checkArenaP, nth(1, cfg), errs)
}

// Runs full catch/arena region and arena-kill verification on a function.
func xaAirVCheckRegions(fn any, orderedVars any, errs any) any {
	return xaAirVCheckRegionsExt(fn, orderedVars, true, errs)
}

// Tests whether any var operand in an argument list is present in a taint or tracking map.
func xaAirVArgsAnyInMapP(args any, m any) any {
	if (args == nil) {
		return nil
	} else {
		a := alHead(args)
		if (alEq(xaAirVOpTag(a), alSym("var")) && alTruthy(xaSbHasP(xaAirVOpArg1(a), m))) {
			return true
		} else {
			return xaAirVArgsAnyInMapP(alTail(args), m)
		}
	}
}

// Tests whether an instruction introduces or propagates a raw heap ptr (l.addr/l.alloc or tainted ptr input).
func xaAirVInstDefinesHeapPtrP(inst any, hptrs any) any {
	dsts := xaAirInstDsts(inst)
	opstr := alStr(xaAirInstOp(inst))
	if (dsts == nil) {
		return nil
	} else if (alEqual(opstr, "l.addr") || alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")) {
		return true
	} else if alTruthy(xaAirVTypeIsP(xaAirVDstType(alHead(dsts)), "ptr")) {
		return xaAirVArgsAnyInMapP(xaAirInstArgs(inst), hptrs)
	} else {
		return nil
	}
}

// Scans a block's instructions to taint newly defined heap-derived ptr SSA values.
func xaAirVHeapPtrInsts(insts any, i any, n any, m any, changed any) any {
	if (i >= n) {
		return alCons(m, changed)
	} else {
		inst := xaAirVInstAt(insts, i)
		dsts := xaAirInstDsts(inst)
		if (pairp(dsts) && alTruthy(xaAirVInstDefinesHeapPtrP(inst, m))) {
			dnm := xaAirVDstName(alHead(dsts))
			if (!(alTruthy(xaSbHasP(dnm, m)))) {
				return xaAirVHeapPtrInsts(insts, alWrap((i + 1)), n, xaSbPut(dnm, true, m), true)
			} else {
				return xaAirVHeapPtrInsts(insts, alWrap((i + 1)), n, m, changed)
			}
		} else {
			return xaAirVHeapPtrInsts(insts, alWrap((i + 1)), n, m, changed)
		}
	}
}

// Propagates heap-pointer taint from CFG edge arguments into successor block parameters.
func xaAirVHeapPtrEdgeParams(argOps any, params any, hptrs any, changed any) any {
	if ((argOps == nil) || (params == nil)) {
		return alCons(hptrs, changed)
	} else {
		aop := alHead(argOps)
		pname := xaAirVParamName(alHead(params))
		if (alEq(xaAirVOpTag(aop), alSym("var")) &&
			alTruthy(xaSbHasP(xaAirVOpArg1(aop), hptrs)) &&
			(!(alTruthy(xaSbHasP(pname, hptrs))))) {
			return xaAirVHeapPtrEdgeParams(alTail(argOps), alTail(params), xaSbPut(pname, true, hptrs), true)
		} else {
			return xaAirVHeapPtrEdgeParams(alTail(argOps), alTail(params), hptrs, changed)
		}
	}
}

// Propagates heap-pointer taint along all outgoing CFG edges of a block.
func xaAirVHeapPtrPropEdges(edges any, blocks any, hptrs any, changed any) any {
	if (edges == nil) {
		return alCons(hptrs, changed)
	} else {
		ed := alHead(edges)
		tb := alHead(ed)
		tparams := xaAirBlkParams(xaAirVBlkAt(blocks, tb))
		res := xaAirVHeapPtrEdgeParams(nth(1, ed), tparams, hptrs, changed)
		return xaAirVHeapPtrPropEdges(alTail(edges), blocks, alHead(res), alTail(res))
	}
}

// Iterates heap-pointer taint propagation over all blocks and edges until fixpoint.
func xaAirVHeapPtrFixpoint(blocks any, b any, nb any, edgesM any, hptrs any, changed any) any {
	if (b >= nb) {
		if (changed == nil) {
			return hptrs
		} else {
			return xaAirVHeapPtrFixpoint(blocks, 0, nb, edgesM, hptrs, nil)
		}
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		r1 := xaAirVHeapPtrInsts(insts, 0, xaAirVNinsts(insts), hptrs, changed)
		edges := xaSbGetVal(b, edgesM)
		r2 := xaAirVHeapPtrPropEdges(edges, blocks, alHead(r1), alTail(r1))
		return xaAirVHeapPtrFixpoint(blocks, alWrap((b + 1)), nb, edgesM, alHead(r2), alTail(r2))
	}
}

// Computes the set of all SSA ptr values that may point into the GC-managed heap.
func xaAirVComputeHeapPtrs(blocks any, edgesM any) any {
	return xaAirVHeapPtrFixpoint(blocks, 0, xaAirVNblks(blocks), edgesM, map[any]any{}, nil)
}

// Lists low-level store/atomic opcodes that bypass the GC write barrier and require a young base for val stores.
func xaAirVWbOpP(opstr any) any {
	return (alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.storex") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xchg") ||
		alEqual(opstr, "v.store"))
}

// Extracts the stored value operand(s) from a barrier-less store, l.xchg, or l.cas instruction.
func xaAirVWbValOps(opstr any, args any) any {
	hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
	rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
	if (alEqual(opstr, "l.store") ||
		alEqual(opstr, "l.store.vol") ||
		alEqual(opstr, "l.store.rel") ||
		alEqual(opstr, "l.store.sc") ||
		alEqual(opstr, "l.xchg")) {
		if (pairp(rem) && pairp(alTail(alTail(rem)))) {
			return []any{nth(2, rem)}
		} else {
			return nil
		}
	} else if alEqual(opstr, "l.cas") {
		if (pairp(rem) && pairp(alTail(alTail(alTail(rem))))) {
			return []any{nth(2, rem), nth(3, rem)}
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.storex") || alEqual(opstr, "v.store")) {
		if pairp(rem) {
			return []any{alHead(reverse(rem))}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Tests whether any operand in a list has GC-managed val type.
func xaAirVAnyOpIsValP(ops any, valtbl any) any {
	if (ops == nil) {
		return nil
	} else if alTruthy(xaAirVTypeIsP(xaAirVOpType(alHead(ops), valtbl), "val")) {
		return true
	} else {
		return xaAirVAnyOpIsValP(alTail(ops), valtbl)
	}
}

// Rejects barrier-less val stores into a val or heap-ptr base not provably young (requiring l.store.wb).
func xaAirVCheckWbInst(inst any, valtbl any, hptrs any, yset any, emitP any, fnName any, blkName any, errs any) any {
	if (emitP == nil) {
		return errs
	} else {
		opstr := alStr(xaAirInstOp(inst))
		if (xaAirVWbOpP(opstr) == nil) {
			return errs
		} else {
			args := xaAirInstArgs(inst)
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			mty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return nil }()
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			baseOp := func() any { if pairp(rem) { return alHead(rem) }; return nil }()
			valOps := xaAirVWbValOps(opstr, args)
			isValStore := alOr(xaAirVTypeIsP(mty, "val"), func() any { return xaAirVAnyOpIsValP(valOps, valtbl) })
			if ((isValStore == nil) || (!(alEq(xaAirVOpTag(baseOp), alSym("var"))))) {
				return errs
			} else {
				bname := xaAirVOpArg1(baseOp)
				bty := xaAirVValType(bname, valtbl)
				needsYoung := alOr(xaAirVTypeIsP(bty, "val"), func() any { return xaSbHasP(bname, hptrs) })
				if (alTruthy(needsYoung) && (!(alTruthy(xaSbHasP(bname, yset))))) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						xaAirInstSrc(inst),
						xaCat4(
							"Plain ",
							opstr,
							" of val into non-young base ",
							alCat(alStr(bname), " (requires l.store.wb)"),
						),
					)
				} else {
					return errs
				}
			}
		}
	}
}

// Tests whether an h.refine operand list attempts to assert the young fact.
func xaAirVArgsHaveYoungFactP(args any) any {
	if (args == nil) {
		return nil
	} else {
		a := alHead(args)
		if (alEq(xaAirVOpTag(a), alSym("imm-fact")) && alEqual(alStr(xaAirVOpArg1(a)), "young")) {
			return true
		} else {
			return xaAirVArgsHaveYoungFactP(alTail(args))
		}
	}
}

// Rejects destinations carrying a young fact not backed by the verifier's recomputed young set.
func xaAirVCheckYoungDsts(dsts any, opstr any, args any, valtbl any, instFacts any, yset any, emitP any, fnName any, blkName any, src any, errs any) any {
	if ((emitP == nil) || (dsts == nil)) {
		return errs
	} else {
		dname := xaAirVDstName(alHead(dsts))
		vfacts := xaAirVValFacts(dname, valtbl)
		hasY := alOr(
			xaAirVHasFactP(vfacts, "young"),
			func() any {
				return alOr(
					xaAirVHasFactP(instFacts, "young"),
					func() any {
						return alAnd(alEqual(opstr, "h.refine"), func() any { return xaAirVArgsHaveYoungFactP(args) })
					},
				)
			},
		)
		if (alTruthy(hasY) && (!(alTruthy(xaSbHasP(dname, yset))))) {
			return xaAirVCheckYoungDsts(
				alTail(dsts),
				opstr,
				args,
				valtbl,
				instFacts,
				yset,
				emitP,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Value ", alCat(alStr(dname), " carries young fact but is not provably young")),
				),
			)
		} else {
			return xaAirVCheckYoungDsts(
				alTail(dsts),
				opstr,
				args,
				valtbl,
				instFacts,
				yset,
				emitP,
				fnName,
				blkName,
				src,
				errs,
			)
		}
	}
}

// Recomputes provably young values through a block, killing at safepoints/arenas and birthing on small l.alloc.
func xaAirVStepYoungInsts(insts any, i any, n any, yset any, valtbl any, hptrs any, fnMap any, privP any, emitP any, fnName any, blkName any, errs any) any {
	if (i >= n) {
		return alCons(yset, errs)
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		args := xaAirInstArgs(inst)
		dsts := xaAirInstDsts(inst)
		ifacts := xaAirInstFacts(inst)
		src := xaAirInstSrc(inst)
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		e1 := func() any { if alTruthy(privP) { return errs }; return xaAirVCheckWbInst(inst, valtbl, hptrs, yset, emitP, fnName, blkName, errs) }()
		killsY := alOr(
			xaAirVSafepointOpP(inst, opstr, flags, fnMap, privP),
			func() any {
				return ((!((flags & 96) == 0)) || alEqual(opstr, "h.arena.enter") || alEqual(opstr, "h.arena.exit"))
			},
		)
		y1 := func() any { if alTruthy(killsY) { return map[any]any{} }; return yset }()
		y2 := func() any {
			if (alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")) {
				if (pairp(dsts) && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-i"))) {
					sz := xaAirVOpArg1(alHead(args))
					if ((sz > 0) && (sz <= xaAirYoungMax()) && (alMod(sz, 8) == 0)) {
						return xaSbPut(xaAirVDstName(alHead(dsts)), true, y1)
					} else {
						return y1
					}
				} else {
					return y1
				}
			} else if alEqual(opstr, "l.tag") {
				if (pairp(dsts) &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
					alTruthy(xaSbHasP(xaAirVOpArg1(alHead(args)), y1))) {
					return xaSbPut(xaAirVDstName(alHead(dsts)), true, y1)
				} else {
					return y1
				}
			} else {
				return xaAirVSetDelDsts(dsts, y1)
			}
		}()
		e2 := xaAirVCheckYoungDsts(dsts, opstr, args, valtbl, ifacts, y2, emitP, fnName, blkName, src, e1)
		return xaAirVStepYoungInsts(
			insts,
			alWrap((i + 1)),
			n,
			y2,
			valtbl,
			hptrs,
			fnMap,
			privP,
			emitP,
			fnName,
			blkName,
			e2,
		)
	}
}

// Propagates provably young membership from CFG edge arguments to successor block parameters.
func xaAirVYoungEdgeParams(argOps any, params any, yout any, m any) any {
	if ((argOps == nil) || (params == nil)) {
		return m
	} else {
		aop := alHead(argOps)
		pname := xaAirVParamName(alHead(params))
		if (alEq(xaAirVOpTag(aop), alSym("var")) && alTruthy(xaSbHasP(xaAirVOpArg1(aop), yout))) {
			return xaAirVYoungEdgeParams(alTail(argOps), alTail(params), yout, xaSbPut(pname, true, m))
		} else {
			return xaAirVYoungEdgeParams(alTail(argOps), alTail(params), yout, m)
		}
	}
}

// Computes the must-be-young set at block entry by intersecting incoming edges (emptying on handler edges).
func xaAirVYoungMeetIn(inEdges any, bparams any, youtM any, orderedVars any, acc any, hasAny any) any {
	if (inEdges == nil) {
		if alTruthy(hasAny) {
			return acc
		} else {
			return map[any]any{}
		}
	} else {
		ed := alHead(inEdges)
		pred := alHead(ed)
		argOps := nth(1, ed)
		handlerP := nth(2, ed)
		ph := xaSbGet(pred, youtM)
		if (ph == nil) {
			return xaAirVYoungMeetIn(alTail(inEdges), bparams, youtM, orderedVars, acc, hasAny)
		} else if alTruthy(handlerP) {
			return map[any]any{}
		} else {
			py := alTail(ph)
			cleanPy := xaAirVSetDelParams(bparams, py)
			edgeY := xaAirVYoungEdgeParams(argOps, bparams, py, cleanPy)
			if (hasAny == nil) {
				return xaAirVYoungMeetIn(alTail(inEdges), bparams, youtM, orderedVars, edgeY, true)
			} else {
				return xaAirVYoungMeetIn(
					alTail(inEdges),
					bparams,
					youtM,
					orderedVars,
					xaAirVSetInter(acc, edgeY, orderedVars),
					true,
				)
			}
		}
	}
}

// Tests whether a block's instruction sequence contains any non-tail call instruction.
func xaAirVBlkHasCatchCallP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		opstr := alStr(xaAirInstOp(xaAirVInstAt(insts, i)))
		if alTruthy(xaAirVAnyCallOpP(opstr)) {
			return true
		} else {
			return xaAirVBlkHasCatchCallP(insts, alWrap((i + 1)), n)
		}
	}
}

// Forward must-analysis worklist computing provably young entry and exit sets across reachable blocks.
func xaAirVYoungDfLoop(wl any, inWl any, blocks any, succsM any, inEdgesM any, yinM any, youtM any, valtbl any, hptrs any, fnMap any, privP any, orderedVars any) any {
	if (wl == nil) {
		return alCons(yinM, youtM)
	} else {
		b := alHead(wl)
		remWl := alTail(wl)
		remIwl := xaAirVSetDel(b, inWl)
		blk := xaAirVBlkAt(blocks, b)
		bparams := xaAirBlkParams(blk)
		newYin := func() any {
			if (b == 0) {
				return map[any]any{}
			} else {
				ies := xaSbGetVal(b, inEdgesM)
				return xaAirVYoungMeetIn(ies, bparams, youtM, orderedVars, nil, nil)
			}
		}()
		oldYinH := xaSbGet(b, yinM)
		oldYoutH := xaSbGet(b, youtM)
		needRun := ((oldYoutH == nil) ||
			(oldYinH == nil) ||
			(!(alTruthy(xaAirVSetEqP(alTail(oldYinH), newYin, orderedVars)))))
		if (needRun == nil) {
			return xaAirVYoungDfLoop(
				remWl,
				remIwl,
				blocks,
				succsM,
				inEdgesM,
				yinM,
				youtM,
				valtbl,
				hptrs,
				fnMap,
				privP,
				orderedVars,
			)
		} else {
			insts := xaAirBlkInsts(blk)
			sres := xaAirVStepYoungInsts(
				insts,
				0,
				xaAirVNinsts(insts),
				newYin,
				valtbl,
				hptrs,
				fnMap,
				privP,
				nil,
				nil,
				nil,
				nil,
			)
			newYout := alHead(sres)
			succs := xaSbGetVal(b, succsM)
			wp := func() any { if ((oldYoutH == nil) || (!(alTruthy(xaAirVSetEqP(alTail(oldYoutH), newYout, orderedVars))))) { return xaAirVWlPushList(succs, remWl, remIwl) }; return alCons(remWl, remIwl) }()
			return xaAirVYoungDfLoop(
				alHead(wp),
				alTail(wp),
				blocks,
				succsM,
				inEdgesM,
				xaSbPut(b, newYin, yinM),
				xaSbPut(b, newYout, youtM),
				valtbl,
				hptrs,
				fnMap,
				privP,
				orderedVars,
			)
		}
	}
}

// Rejects block parameters carrying a young fact that does not hold on all incoming paths.
func xaAirVCheckYoungBlkParams(params any, yin any, valtbl any, fnName any, blkName any, errs any) any {
	if (params == nil) {
		return errs
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		pfacts := xaAirVParamFacts(p)
		vfacts := xaAirVValFacts(nm, valtbl)
		hasY := alOr(xaAirVHasFactP(pfacts, "young"), func() any { return xaAirVHasFactP(vfacts, "young") })
		if (alTruthy(hasY) && (!(alTruthy(xaSbHasP(nm, yin))))) {
			return xaAirVCheckYoungBlkParams(
				alTail(params),
				yin,
				valtbl,
				fnName,
				blkName,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					nil,
					alCat("Parameter ", alCat(alStr(nm), " carries young fact but is not provably young on all paths")),
				),
			)
		} else {
			return xaAirVCheckYoungBlkParams(alTail(params), yin, valtbl, fnName, blkName, errs)
		}
	}
}

// Emits young-fact and write-barrier violations across all blocks using converged young entry sets.
func xaAirVYoungEmitBlks(blocks any, b any, nb any, rpoNum any, yinM any, valtbl any, hptrs any, fnMap any, privP any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		yin := func() any {
			if (!(alTruthy(xaSbHasP(b, rpoNum)))) {
				return map[any]any{}
			} else {
				h := xaSbGet(b, yinM)
				if (h == nil) {
					return map[any]any{}
				} else {
					return alTail(h)
				}
			}
		}()
		e1 := xaAirVCheckYoungBlkParams(xaAirBlkParams(blk), yin, valtbl, fnName, bname, errs)
		insts := xaAirBlkInsts(blk)
		sres := xaAirVStepYoungInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			yin,
			valtbl,
			hptrs,
			fnMap,
			privP,
			true,
			fnName,
			bname,
			e1,
		)
		return xaAirVYoungEmitBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			rpoNum,
			yinM,
			valtbl,
			hptrs,
			fnMap,
			privP,
			fnName,
			alTail(sres),
		)
	}
}

// Runs the young recomputation dataflow pass and checks young facts and write-barrier invariants.
func xaAirVCheckYoungAndWb(fn any, rpo any, rpoNum any, succsM any, inEdgesM any, hptrs any, fnMap any, privP any, orderedVars any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	valtbl := xaAirFnValtbl(fn)
	fnName := xaAirFnName(fn)
	winit := xaAirVWlInitLoop(rpo, nil, map[any]any{})
	dfres := xaAirVYoungDfLoop(
		alHead(winit),
		alTail(winit),
		blocks,
		succsM,
		inEdgesM,
		map[any]any{},
		map[any]any{},
		valtbl,
		hptrs,
		fnMap,
		privP,
		orderedVars,
	)
	return xaAirVYoungEmitBlks(
		blocks,
		0,
		nb,
		rpoNum,
		alHead(dfres),
		valtbl,
		hptrs,
		fnMap,
		privP,
		fnName,
		errs,
	)
}

// Reports Rule P1 violations when an instruction or terminator reads a raw ptr poisoned by a safepoint.
func xaAirVCheckP1Vars(vars any, poisoned any, emitP any, fnName any, blkName any, src any, errs any) any {
	if ((emitP == nil) || (vars == nil)) {
		return errs
	} else {
		vn := alHead(vars)
		if (!(alTruthy(xaSbHasP(vn, poisoned)))) {
			return xaAirVCheckP1Vars(alTail(vars), poisoned, emitP, fnName, blkName, src, errs)
		} else {
			return xaAirVCheckP1Vars(
				alTail(vars),
				poisoned,
				emitP,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Rule P1 violation: ptr ", alCat(alStr(vn), " used after a safepoint")),
				),
			)
		}
	}
}

// Reports Rule P1 violations when a live heap ptr is passed to a safepointing external or closure call.
func xaAirVCheckP1CallPtrs(vars any, defd any, emitP any, opstr any, fnName any, blkName any, src any, errs any) any {
	if ((emitP == nil) || (vars == nil)) {
		return errs
	} else {
		vn := alHead(vars)
		if (!(alTruthy(xaSbHasP(vn, defd)))) {
			return xaAirVCheckP1CallPtrs(alTail(vars), defd, emitP, opstr, fnName, blkName, src, errs)
		} else {
			return xaAirVCheckP1CallPtrs(
				alTail(vars),
				defd,
				emitP,
				opstr,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4("Rule P1 violation: live heap ptr ", alStr(vn), " passed to safepointing ", opstr),
				),
			)
		}
	}
}

// Marks all currently live ptr variables in defd as poisoned upon crossing a GC safepoint.
func xaAirVPoisonAll(keys any, defd any, poisoned any) any {
	if (keys == nil) {
		return poisoned
	} else {
		k := alHead(keys)
		if (!(alTruthy(xaSbHasP(k, defd)))) {
			return xaAirVPoisonAll(alTail(keys), defd, poisoned)
		} else {
			return xaAirVPoisonAll(alTail(keys), defd, xaSbPut(k, true, poisoned))
		}
	}
}

// Records newly defined ptr-typed instruction destinations into the live defd set.
func xaAirVAddPtrDsts(dsts any, defd any) any {
	if (dsts == nil) {
		return defd
	} else {
		d := alHead(dsts)
		nd := func() any { if alTruthy(xaAirVTypeIsP(xaAirVDstType(d), "ptr")) { return xaSbPut(xaAirVDstName(d), true, defd) }; return defd }()
		return xaAirVAddPtrDsts(alTail(dsts), nd)
	}
}

// Propagates safepoint poisoning to ptr destinations derived from already-poisoned operands.
func xaAirVPoisonPtrDsts(dsts any, poisoned any) any {
	if (dsts == nil) {
		return poisoned
	} else {
		d := alHead(dsts)
		np := func() any { if alTruthy(xaAirVTypeIsP(xaAirVDstType(d), "ptr")) { return xaSbPut(xaAirVDstName(d), true, poisoned) }; return poisoned }()
		return xaAirVPoisonPtrDsts(alTail(dsts), np)
	}
}

// Rule P1 pseudo-root standing for every memory word that may hold a stored raw ptr: a safepoint poisons it like a
// live SSA ptr, and a ptr reloaded from memory afterwards inherits that poison ("(mem)" is never an AIR SSA name).
func xaAirVP1MemKey() any {
	return "(mem)"
}

// True when a store or atomic writes a live SSA ptr (a member of `defd`) into memory.
func xaAirVP1StoresPtrP(opstr any, args any, defd any) any {
	return alAnd(
		xaAirVPtrMemStoreOpP(opstr),
		func() any {
			return func() any {
				v := xaAirVLastArg(args)
				return alAnd(alEq(xaAirVOpTag(v), alSym("var")), func() any { return xaSbHasP(xaAirVOpArg1(v), defd) })
			}()
		},
	)
}

// True iff every block in vector `blks[i..n)` already holds vector-form instructions.
// local
func xaAirVP1BlksVecP(blks any, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if (!(vecp(xaAirBlkInsts(alVecRef(blks, i))))) {
		return nil
	} else {
		return xaAirVP1BlksVecP(blks, alWrap((i + 1)), n)
	}
}

// Normalizes list-form blocks and per-block instruction lists into flat vectors for dense P1 checking.
// local
func xaAirVP1Norm(src any, i int64, n int64, acc any) []any {
	if alTruthy(func() any { if vecp(src) { return (i >= n) }; return (src == nil) }()) {
		return xaAirListToVec(reverse(acc))
	} else {
		blk := func() any { if vecp(src) { return alVecRef(src, i) }; return alHead(src) }()
		is := xaAirBlkInsts(blk)
		nb := func() any {
			if vecp(is) {
				return blk
			} else {
				return xaAirMkBlk(
					xaAirBlkId(blk),
					xaAirBlkName(blk),
					xaAirBlkParams(blk),
					xaAirListToVec(is),
					xaAirBlkTerm(blk),
					xaAirBlkAttrs(blk),
				)
			}
		}()
		return xaAirVP1Norm(
			func() any { if vecp(src) { return src }; return alTail(src) }(),
			alWrap((i + 1)),
			n,
			alCons(nb, acc),
		)
	}
}

// Runs Rule P1 verification on `fn` using dense bitsets (normalizing list-form AIR fixtures once if needed).
func xaAirVP1Run(fn any, rpoNum any, rstackM any, fnMap any, privP any, errs any) any {
	raw := xaAirFnBlocks(fn)
	blocks := func() any {
		if vecp(raw) {
			if alTruthy(xaAirVP1BlksVecP(raw, 0, alLen(raw))) {
				return raw
			} else {
				return xaAirVP1Norm(raw, 0, alLen(raw), nil)
			}
		} else if (raw == nil) {
			return []any{}
		} else {
			return xaAirVP1Norm(raw, 0, 0, nil)
		}
	}()
	nb := alLen(blocks)
	valtbl := xaAirFnValtbl(fn)
	if (nb <= 0) {
		return errs
	} else {
		c1 := xaAirVP1ColAll(
			xaAirFnParams(fn),
			blocks,
			0,
			nb,
			nil,
			nil,
			0,
			nil,
			0,
			nil,
			valtbl,
			map[any]any{},
			1,
			nil,
		)
		if (!(alTruthy(nth(2, c1)))) {
			return errs
		} else {
			pmap := nth(0, c1)
			nbits := nth(1, c1)
			nw := alWrap((alWrap(alDiv(alWrap((nbits - 1)), 58)) + 1))
			zbs := func() any { if (nw == 1) { return 0 }; return i64VecMake(nw, 0) }()
			b0d0 := xaAirVP1BsSeed(xaAirFnParams(fn), valtbl, pmap, zbs, nw)
			b0d := xaAirVP1BsSeed(xaAirBlkParams(alVecRef(blocks, 0)), valtbl, pmap, b0d0, nw)
			ctx := []any{pmap, nw, zbs, blocks, xaAirFnBlkidx(fn), fnMap, privP, rstackM, xaAirFnName(fn)}
			df := xaAirVP1BsDf(
				[]any{0},
				ctx,
				vecSet(xaAirMkVecFill(nb, zbs), 0, b0d),
				xaAirMkVecFill(nb, zbs),
				i64VecSet(i64VecMake(nb, 0), 0, 1),
				i64VecSet(i64VecMake(nb, 0), 0, 1),
			)
			return xaAirVP1BsEmit(blocks, 0, nb, rpoNum, nth(0, df), nth(1, df), nth(2, df), ctx, errs)
		}
	}
}

// Transfers live and poisoned ptr status from CFG edge arguments to successor block parameters.
func xaAirVP1EdgeParams(argOps any, params any, dout any, pout any, dacc any, pacc any) any {
	if ((argOps == nil) || (params == nil)) {
		return alCons(dacc, pacc)
	} else {
		aop := alHead(argOps)
		pname := xaAirVParamName(alHead(params))
		if alEq(xaAirVOpTag(aop), alSym("var")) {
			anm := xaAirVOpArg1(aop)
			d2 := func() any { if (!(alTruthy(xaSbHasP(anm, dout)))) { return dacc }; return xaSbPut(pname, true, dacc) }()
			p2 := func() any { if (!(alTruthy(xaSbHasP(anm, pout)))) { return pacc }; return xaSbPut(pname, true, pacc) }()
			return xaAirVP1EdgeParams(alTail(argOps), alTail(params), dout, pout, d2, p2)
		} else {
			return xaAirVP1EdgeParams(alTail(argOps), alTail(params), dout, pout, dacc, pacc)
		}
	}
}

// Propagates Rule P1 defd and poisoned sets along outgoing CFG edges, enqueuing successors on growth.
func xaAirVP1PropEdges(edges any, dout any, pout any, blocks any, dinM any, pinM any, wl any, inWl any, orderedVars any) any {
	if (edges == nil) {
		return []any{dinM, pinM, wl, inWl}
	} else {
		ed := alHead(edges)
		tb := alHead(ed)
		argOps := nth(1, ed)
		tblk := xaAirVBlkAt(blocks, tb)
		tparams := xaAirBlkParams(tblk)
		dclean := xaAirVSetDelParams(tparams, dout)
		pclean := xaAirVSetDelParams(tparams, pout)
		ep := xaAirVP1EdgeParams(argOps, tparams, dout, pout, dclean, pclean)
		edgeD := alHead(ep)
		edgeP := alTail(ep)
		oldDh := xaSbGet(tb, dinM)
		oldPh := xaSbGet(tb, pinM)
		seenP := (!(oldDh == nil))
		newD := func() any { if (seenP == nil) { return edgeD }; return xaAirVSetUnion(alTail(oldDh), edgeD, orderedVars) }()
		newP := func() any { if (seenP == nil) { return edgeP }; return xaAirVSetUnion(alTail(oldPh), edgeP, orderedVars) }()
		changed := alOr(
			(seenP == nil),
			func() any {
				return alOr(
					xaAirVSetGrewP(alTail(oldDh), newD),
					func() any {
						return xaAirVSetGrewP(alTail(oldPh), newP)
					},
				)
			},
		)
		wp := func() any { if alTruthy(changed) { return xaAirVWlPush(tb, wl, inWl) }; return alCons(wl, inWl) }()
		return xaAirVP1PropEdges(
			alTail(edges),
			dout,
			pout,
			blocks,
			xaSbPut(tb, newD, dinM),
			xaSbPut(tb, newP, pinM),
			alHead(wp),
			alTail(wp),
			orderedVars,
		)
	}
}

// Propagates mid-block catch/call Rule P1 states (with live ptrs poisoned) to handler targets.
func xaAirVP1PropHandlers(hstates any, blkidx any, blocks any, dinM any, pinM any, wl any, inWl any, orderedVars any) any {
	if (hstates == nil) {
		return []any{dinM, pinM, wl, inWl}
	} else {
		hs := alHead(hstates)
		raw := alHead(hs)
		hedges := func() any { if (pairp(raw) && pairp(alHead(raw)) && numberp(alHead(alHead(raw)))) { return raw }; return xaAirVInstHandlerEdgesArgs(raw, blkidx, nil) }()
		res := xaAirVP1PropEdges(hedges, nth(1, hs), nth(2, hs), blocks, dinM, pinM, wl, inWl, orderedVars)
		return xaAirVP1PropHandlers(
			alTail(hstates),
			blkidx,
			blocks,
			alHead(res),
			nth(1, res),
			nth(2, res),
			nth(3, res),
			orderedVars,
		)
	}
}

// Determines whether a tailcall terminator may trigger GC, honoring callee effects and privileged nogc.
func xaAirVTailcallSafepointP(term any, fnMap any, privP any) any {
	opstr := alStr(xaAirTermOp(term))
	args := xaAirTermArgs(term)
	attrs := xaAirTermAttrs(term)
	if (alEqual(opstr, "tailcall") || alEqual(opstr, "tailcall.u")) {
		cname := xaAirVCalleeName(args)
		if (cname == nil) {
			return true
		} else {
			callee := xaSbGetVal(cname, fnMap)
			if (callee == nil) {
				return true
			} else {
				ceff := xaAirFnEffects(callee)
				if (ceff == nil) {
					return nil
				} else {
					return (!((ceff & 28) == 0))
				}
			}
		}
	} else if alEqual(opstr, "tailcall.clo") {
		return true
	} else if alEqual(opstr, "tailcall.rt") {
		ng := xaAirVGetAttr(attrs, "nogc")
		aeres := xaAirVAttrEffMask(attrs, 0, nil)
		if (alTruthy(privP) && (!(ng == nil)) && (!(alTail(ng) == nil)) && ((alTail(aeres) & 28) == 0)) {
			return nil
		} else {
			return true
		}
	} else {
		return nil
	}
}

// Maps a numeric heap header kind byte (8, 16, 24, 32, 48, or default) to its 3-bit runtime pointer tag.
func xaAirVHdrKindTag(kind any) any {
	if (kind == 8) {
		return 1
	} else if (kind == 16) {
		return 2
	} else if (kind == 24) {
		return 3
	} else if (kind == 32) {
		return 4
	} else if (kind == 48) {
		return 6
	} else {
		return 5
	}
}

// Validates that an allocation header's low kind byte matches a defined heap object kind.
func xaAirVHdrKindValidP(kind any) any {
	return ((kind == 8) ||
		(kind == 16) ||
		(kind == 24) ||
		(kind == 32) ||
		(kind == 40) ||
		(kind == 48) ||
		(kind == 56) ||
		(kind == 72) ||
		(kind == 88) ||
		(kind == 104) ||
		(kind == 120) ||
		(kind == 136) ||
		(kind == 152) ||
		(kind == 168) ||
		(kind == 176) ||
		(kind == 184) ||
		(kind == 200) ||
		(kind == 216) ||
		(kind == 208) ||
		(kind == 232) ||
		(kind == 248))
}

// Identifies heap object header kinds that contain at least one GC-traced `val` field.
func xaAirVHdrKindHasValP(kind any) any {
	return ((kind == 8) ||
		(kind == 24) ||
		(kind == 32) ||
		(kind == 40) ||
		(kind == 104) ||
		(kind == 120) ||
		(kind == 152) ||
		(kind == 168) ||
		(kind == 176) ||
		(kind == 200) ||
		(kind == 232))
}

// Validates that an allocation byte size satisfies the exact or minimum size rule for a heap header kind.
func xaAirVHdrKindSizeOkP(kind any, sz any) any {
	if (kind == 8) {
		return (sz == 24)
	} else if ((kind == 40) || (kind == 72) || (kind == 216)) {
		return (sz == 16)
	} else if ((kind == 168) || (kind == 176)) {
		return (sz == 24)
	} else if ((kind == 24) || (kind == 200)) {
		return (sz == 32)
	} else if (kind == 48) {
		return (sz >= 24)
	} else if (kind == 32) {
		return (sz >= 40)
	} else if (kind == 208) {
		return (sz >= 56)
	} else if ((kind == 16) ||
		(kind == 56) ||
		(kind == 88) ||
		(kind == 104) ||
		(kind == 120) ||
		(kind == 136) ||
		(kind == 152) ||
		(kind == 184) ||
		(kind == 232) ||
		(kind == 248)) {
		return (sz >= 16)
	} else {
		return nil
	}
}

// Identifies internal runtime header kinds whose allocation is restricted to privileged modules.
func xaAirVHdrKindPrivAllocP(kind any) any {
	return ((kind == 24) ||
		(kind == 32) ||
		(kind == 168) ||
		(kind == 176) ||
		(kind == 200) ||
		(kind == 208) ||
		(kind == 232))
}

// Identifies header kinds with non-`val` payload fields that cannot be initialized solely via `l.alloc.fill`.
func xaAirVHdrKindNoFillP(kind any) any {
	return alOr(xaAirVHdrKindPrivAllocP(kind), func() any { return ((kind == 120) || (kind == 152)) })
}

// Checks whether a byte range `[off, off + width)` overlaps any GC-traced `val` field for a header kind and size.
func xaAirVHdrRangeHitsValP(kind any, hsz any, off any, width any) any {
	end := (off + width)
	if (kind == 8) {
		return ((off < 24) && (end > 8))
	} else if ((kind == 24) ||
		(kind == 40) ||
		(kind == 120) ||
		(kind == 152) ||
		(kind == 176) ||
		(kind == 200)) {
		return ((off < 16) && (end > 8))
	} else if (kind == 168) {
		return ((off < 24) && (end > 16))
	} else if (kind == 32) {
		return ((off < hsz) && (end > 32))
	} else if ((kind == 104) || (kind == 232)) {
		return ((off < hsz) && (end > 16))
	} else {
		return nil
	}
}

// Extracts the destination base-pointer operand from bulk, indexed, vector, or atomic write ops, or nil.
func xaAirVWriteBaseOp(opstr any, args any) any {
	if (alEqual(opstr, "l.memset") || alEqual(opstr, "l.memcpy")) {
		if pairp(args) {
			return alHead(args)
		} else {
			return nil
		}
	} else if (alEqual(opstr, "l.storex") ||
		alEqual(opstr, "v.store") ||
		alEqual(opstr, "l.cas") ||
		alEqual(opstr, "l.xadd") ||
		alEqual(opstr, "l.xchg")) {
		rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
		if pairp(rem) {
			return alHead(rem)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Generates an 8-byte-stepped list of field byte offsets up to a size limit for init checking.
func xaAirVSeqOffs(off any, lim any, acc any) any {
	if (off >= lim) {
		return reverse(acc)
	} else {
		return xaAirVSeqOffs(alWrap((off + 8)), lim, alCons(off, acc))
	}
}

// Computes required val field offsets to initialize before l.tag (or fill-only for large variable objects).
func xaAirVReqInitOffsets(hdr any) any {
	if ((hdr == nil) || (!numberp(hdr)) || (hdr < 0) || (!(alMod(hdr, 8) == 0))) {
		return nil
	} else {
		kind := alMod(hdr, 256)
		sz := alDiv((hdr - alMod(hdr, 256)), 256)
		if (kind == 8) {
			return []any{8, 16}
		} else if (kind == 24) {
			return []any{8}
		} else if (kind == 40) {
			return []any{8}
		} else if (kind == 120) {
			return []any{8}
		} else if (kind == 152) {
			return []any{8}
		} else if (kind == 168) {
			return []any{16}
		} else if (kind == 176) {
			return []any{8}
		} else if (kind == 200) {
			return []any{8}
		} else if (kind == 32) {
			if (sz > 4096) {
				return []any{alSym("fill-only")}
			} else if (sz >= 40) {
				return xaAirVSeqOffs(32, sz, nil)
			} else {
				return nil
			}
		} else if ((kind == 104) || (kind == 232)) {
			if (sz > 4096) {
				return []any{alSym("fill-only")}
			} else if (sz >= 24) {
				return xaAirVSeqOffs(16, sz, nil)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Verifies that every required val field offset of an l.alloc pointer was initialized before l.tag.
func xaAirVCheckReqOffs(req any, wmap any, anyP any, pname any, fnName any, blkName any, src any, errs any) any {
	if (alTruthy(anyP) || (req == nil)) {
		return errs
	} else if alEq(alHead(req), alSym("fill-only")) {
		return xaAirVPushErr(
			errs,
			fnName,
			blkName,
			src,
			alCat("Large variable-size val allocation ", alCat(alStr(pname), " requires l.alloc.fill before l.tag")),
		)
	} else {
		off := alHead(req)
		if (!(alTruthy(xaSbHasP(off, wmap)))) {
			return xaAirVCheckReqOffs(
				alTail(req),
				wmap,
				anyP,
				pname,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					xaCat4(
						"l.alloc ptr ",
						alStr(pname),
						" missing val l.store init at offset ",
						xaCat3(alStr(off), " before l.tag", ""),
					),
				),
			)
		} else {
			return xaAirVCheckReqOffs(alTail(req), wmap, anyP, pname, fnName, blkName, src, errs)
		}
	}
}

// Emits diagnostics for any l.alloc pointers left untagged at a safepoint, catch edge, or exit.
func xaAirVEmitUntaggedErrs(keys any, untagged any, msgSfx any, fnName any, blkName any, src any, errs any) any {
	if (keys == nil) {
		return errs
	} else {
		k := alHead(keys)
		if (!(alTruthy(xaSbHasP(k, untagged)))) {
			return xaAirVEmitUntaggedErrs(alTail(keys), untagged, msgSfx, fnName, blkName, src, errs)
		} else {
			return xaAirVEmitUntaggedErrs(
				alTail(keys),
				untagged,
				msgSfx,
				fnName,
				blkName,
				src,
				xaAirVPushErr(errs, fnName, blkName, src, xaCat3("l.alloc result ", alStr(k), msgSfx)),
			)
		}
	}
}

// Validates constant l.alloc/l.alloc.fill size alignment, header kind validity, and header/size agreement.
func xaAirVCheckAllocImmArgs(opstr any, args any, valtbl any, dataMap any, privP any, fnName any, blkName any, src any, errs any) any {
	a0 := func() any { if pairp(args) { return nth(0, args) }; return nil }()
	a1 := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
	a2 := func() any { if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return nth(2, args) }; return nil }()
	isFill := alEqual(opstr, "l.alloc.fill")
	fillValP := alAnd(isFill, func() any { return xaAirVOpIsValP(a2, valtbl, dataMap) })
	hasSz := alEq(xaAirVOpTag(a0), alSym("imm-i"))
	sz := func() any { if alTruthy(hasSz) { return xaAirVOpArg1(a0) }; return nil }()
	e1 := func() any {
		if (alTruthy(hasSz) && ((sz < 8) || (!(alMod(sz, 8) == 0)))) {
			return xaAirVPushErr(
				errs,
				fnName,
				blkName,
				src,
				alCat(opstr, " constant size must be >= 8 and 8-byte aligned"),
			)
		} else {
			return errs
		}
	}()
	hasHdr := alEq(xaAirVOpTag(a1), alSym("imm-i"))
	hdr := func() any { if alTruthy(hasHdr) { return xaAirVOpArg1(a1) }; return nil }()
	if (hasHdr == nil) {
		if (privP == nil) {
			return xaAirVPushErr(
				e1,
				fnName,
				blkName,
				src,
				alCat(opstr, " requires constant header in unprivileged mode"),
			)
		} else {
			return e1
		}
	} else if ((hdr < 0) || (!(alMod(hdr, 8) == 0))) {
		return xaAirVPushErr(
			e1,
			fnName,
			blkName,
			src,
			alCat(opstr, " constant header must be >= 0 and multiple of 8"),
		)
	} else {
		kind := alMod(hdr, 256)
		hsz := alDiv((hdr - kind), 256)
		ea := func() any {
			if alTruthy(xaAirVHdrKindValidP(kind)) {
				return e1
			} else {
				return xaAirVPushErr(
					e1,
					fnName,
					blkName,
					src,
					alCat(opstr, alCat(" unknown header kind ", alStr(kind))),
				)
			}
		}()
		ea2 := func() any {
			if (alTruthy(xaAirVHdrKindValidP(kind)) && (!(alTruthy(xaAirVHdrKindSizeOkP(kind, hsz))))) {
				return xaAirVPushErr(
					ea,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " header kind ", alStr(kind), alCat(" invalid size ", alStr(hsz))),
				)
			} else {
				return ea
			}
		}()
		eb := func() any {
			if (alTruthy(hasSz) && (!(hsz == sz))) {
				return xaAirVPushErr(
					ea2,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " header size ", alStr(hsz), alCat(" does not match alloc size ", alStr(sz))),
				)
			} else if ((hasSz == nil) && (privP == nil)) {
				return xaAirVPushErr(
					ea2,
					fnName,
					blkName,
					src,
					alCat(opstr, " with constant header requires matching constant size"),
				)
			} else {
				return ea2
			}
		}()
		ec := func() any {
			if ((privP == nil) && alTruthy(xaAirVHdrKindPrivAllocP(kind))) {
				return xaAirVPushErr(
					eb,
					fnName,
					blkName,
					src,
					xaCat4(opstr, " on header kind ", alStr(kind), " requires privileged module"),
				)
			} else if ((privP == nil) && alTruthy(isFill) && alTruthy(xaAirVHdrKindNoFillP(kind))) {
				return xaAirVPushErr(
					eb,
					fnName,
					blkName,
					src,
					alCat("l.alloc.fill not allowed on mixed-layout header kind ", alStr(kind)),
				)
			} else {
				return eb
			}
		}()
		if (alTruthy(isFill) &&
			(!alTruthy(fillValP)) &&
			(alTruthy(xaAirVHdrKindHasValP(kind)) || (!(xaAirVReqInitOffsets(hdr) == nil)))) {
			return xaAirVPushErr(
				ec,
				fnName,
				blkName,
				src,
				alCat("l.alloc.fill on GC-scanned header kind ", alCat(alStr(kind), " requires tagged val fill operand")),
			)
		} else if ((privP == nil) &&
			alTruthy(isFill) &&
			alTruthy(fillValP) &&
			(!alTruthy(xaAirVHdrKindHasValP(kind)))) {
			return xaAirVPushErr(
				ec,
				fnName,
				blkName,
				src,
				alCat("l.alloc.fill with tagged val fill not allowed on raw header kind ", alStr(kind)),
			)
		} else {
			return ec
		}
	}
}

// Validates writes to an untagged unprivileged allocation before `l.tag`, blocking header/OOB/raw-into-val stores.
func xaAirVCheckUntaggedStore(opstr any, args any, st any, valtbl any, dataMap any, privP any, fnName any, blkName any, src any, emitP any, errs any) any {
	mops := xaAirVMemOperands(args)
	mty := nth(0, mops)
	offOp := nth(2, mops)
	valOp := nth(3, mops)
	vty := xaAirVOpType(valOp, valtbl)
	valStoreOk := alAnd(
		alOr(
			alEqual(opstr, "l.store.wb"),
			func() any {
				return alOr((mty == nil), func() any { return xaAirVTypeIsP(mty, "val") })
			},
		),
		func() any {
			return xaAirVOpIsValP(valOp, valtbl, dataMap)
		},
	)
	hdr := alHead(st)
	wmap := nth(1, st)
	pref := nth(2, st)
	hasHdr := (numberp(hdr) && (hdr >= 0) && (alMod(hdr, 8) == 0))
	kind := func() any { if alTruthy(hasHdr) { return alMod(hdr, 256) }; return -1 }()
	hsz := func() any { if alTruthy(hasHdr) { return alDiv((hdr - kind), 256) }; return 0 }()
	tb := func() any {
		if (!(mty == nil)) {
			return xaAirTypeBytes(mty)
		} else if (!(vty == nil)) {
			return xaAirTypeBytes(vty)
		} else {
			return 8
		}
	}()
	sw := func() any { if (tb > 0) { return tb }; return 8 }()
	if (!(alEq(xaAirVOpTag(offOp), alSym("imm-i")))) {
		e1 := func() any {
			if (alTruthy(emitP) && (privP == nil)) {
				return xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat(opstr, " to untagged l.alloc ptr requires constant offset"),
				)
			} else {
				return errs
			}
		}()
		return alCons(st, e1)
	} else {
		off := xaAirVOpArg1(offOp)
		if ((privP == nil) && alTruthy(hasHdr) && ((off < 8) || ((off + sw) > hsz))) {
			e1 := func() any {
				if alTruthy(emitP) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat4(opstr, " to untagged l.alloc ptr offset ", alStr(off), " out of payload bounds"),
					)
				} else {
					return errs
				}
			}()
			return alCons(st, e1)
		} else if (alTruthy(hasHdr) && alTruthy(xaAirVHdrRangeHitsValP(kind, hsz, off, sw))) {
			if (alTruthy(valStoreOk) && (sw == 8) && (alMod(off, 8) == 0)) {
				return alCons([]any{hdr, xaSbPut(off, true, wmap), pref}, errs)
			} else {
				e1 := func() any {
					if (alTruthy(emitP) && (privP == nil)) {
						return xaAirVPushErr(
							errs,
							fnName,
							blkName,
							src,
							xaCat4(
								opstr,
								" non-val or unaligned write to GC-scanned offset ",
								alStr(off),
								" of untagged l.alloc ptr",
							),
						)
					} else {
						return errs
					}
				}()
				return alCons([]any{hdr, xaAirVSetDel(off, wmap), pref}, e1)
			}
		} else if ((privP == nil) && alTruthy(hasHdr) && (kind == 104) && (off < 16)) {
			if ((off == 8) &&
				(sw == 8) &&
				alTruthy(xaAirVTypeIsP(vty, "i64")) &&
				alEq(xaAirVOpTag(valOp), alSym("imm-i")) &&
				(xaAirVOpArg1(valOp) >= 0) &&
				(xaAirVOpArg1(valOp) <= alDiv((hsz - 16), 8))) {
				return alCons([]any{hdr, xaSbPut(alSym("vec-len-ok"), true, wmap), pref}, errs)
			} else {
				e1 := func() any {
					if alTruthy(emitP) {
						return xaAirVPushErr(
							errs,
							fnName,
							blkName,
							src,
							alCat(opstr, " to untagged vec length at offset 8 must be constant i64 in 0..(sz-16)/8"),
						)
					} else {
						return errs
					}
				}()
				return alCons([]any{hdr, xaAirVSetDel(alSym("vec-len-ok"), wmap), pref}, e1)
			}
		} else if alTruthy(valStoreOk) {
			return alCons([]any{hdr, xaSbPut(off, true, wmap), pref}, errs)
		} else {
			return alCons(st, errs)
		}
	}
}

// Steps through one block tracking untagged `l.alloc` pointers and checking pre-`l.tag` init and safepoint safety.
func xaAirVStepAllocInsts(insts any, i any, n any, rstk any, untagged any, valtbl any, dataMap any, fnMap any, privP any, orderedVars any, emitP any, fnName any, blkName any, errs any) any {
	if (i >= n) {
		return []any{rstk, untagged, errs}
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		args := xaAirInstArgs(inst)
		dsts := xaAirInstDsts(inst)
		src := xaAirInstSrc(inst)
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		spP := xaAirVIsSafepointP(inst, fnMap, privP)
		if (alEqual(opstr, "l.alloc") || alEqual(opstr, "l.alloc.fill")) {
			e0 := func() any { if alTruthy(emitP) { return xaAirVCheckAllocImmArgs(opstr, args, valtbl, dataMap, privP, fnName, blkName, src, errs) }; return errs }()
			e1 := func() any {
				if (alTruthy(emitP) && (alLen(untagged) > 0)) {
					return xaAirVEmitUntaggedErrs(
						orderedVars,
						untagged,
						" not tagged with l.tag before safepoint",
						fnName,
						blkName,
						src,
						e0,
					)
				} else {
					return e0
				}
			}()
			u1 := func() any { if alTruthy(spP) { return map[any]any{} }; return untagged }()
			hdr := func() any { if (pairp(args) && pairp(alTail(args)) && alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) { return xaAirVOpArg1(nth(1, args)) }; return nil }()
			prefilled := alAnd(
				alEqual(opstr, "l.alloc.fill"),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(
								pairp(alTail(args)),
								func() any {
									return alAnd(
										pairp(alTail(alTail(args))),
										func() any {
											return xaAirVOpIsValP(nth(2, args), valtbl, dataMap)
										},
									)
								},
							)
						},
					)
				},
			)
			u2 := func() any { if pairp(dsts) { return xaSbPut(xaAirVDstName(alHead(dsts)), []any{hdr, map[any]any{}, prefilled}, u1) }; return u1 }()
			return xaAirVStepAllocInsts(
				insts,
				alWrap((i + 1)),
				n,
				rstk,
				u2,
				valtbl,
				dataMap,
				fnMap,
				privP,
				orderedVars,
				emitP,
				fnName,
				blkName,
				e1,
			)
		} else if (alEqual(opstr, "l.store") ||
			alEqual(opstr, "l.store.vol") ||
			alEqual(opstr, "l.store.rel") ||
			alEqual(opstr, "l.store.sc") ||
			alEqual(opstr, "l.store.wb")) {
			mops := xaAirVMemOperands(args)
			baseOp := nth(1, mops)
			bnm := func() any { if alEq(xaAirVOpTag(baseOp), alSym("var")) { return xaAirVOpArg1(baseOp) }; return nil }()
			st := func() any { if (bnm == nil) { return nil }; return xaSbGetVal(bnm, untagged) }()
			if (st == nil) {
				return xaAirVStepAllocInsts(
					insts,
					alWrap((i + 1)),
					n,
					rstk,
					untagged,
					valtbl,
					dataMap,
					fnMap,
					privP,
					orderedVars,
					emitP,
					fnName,
					blkName,
					errs,
				)
			} else {
				sr := xaAirVCheckUntaggedStore(
					opstr,
					args,
					st,
					valtbl,
					dataMap,
					privP,
					fnName,
					blkName,
					src,
					emitP,
					errs,
				)
				u1 := xaSbPut(bnm, alHead(sr), untagged)
				return xaAirVStepAllocInsts(
					insts,
					alWrap((i + 1)),
					n,
					rstk,
					u1,
					valtbl,
					dataMap,
					fnMap,
					privP,
					orderedVars,
					emitP,
					fnName,
					blkName,
					alTail(sr),
				)
			}
		} else if alEqual(opstr, "l.tag") {
			pOp := func() any { if pairp(args) { return alHead(args) }; return nil }()
			tOp := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
			pname := func() any { if alEq(xaAirVOpTag(pOp), alSym("var")) { return xaAirVOpArg1(pOp) }; return nil }()
			st := func() any { if (pname == nil) { return nil }; return xaSbGetVal(pname, untagged) }()
			e1 := func() any {
				if ((emitP == nil) || (st == nil)) {
					return errs
				} else {
					hdr := alHead(st)
					eTag := func() any {
						if (numberp(hdr) && (hdr >= 0) && (alMod(hdr, 8) == 0) && alEq(xaAirVOpTag(tOp), alSym("imm-i"))) {
							kind := alMod(hdr, 256)
							expTg := xaAirVHdrKindTag(kind)
							gotTg := xaAirVOpArg1(tOp)
							if (gotTg == expTg) {
								return errs
							} else {
								return xaAirVPushErr(
									errs,
									fnName,
									blkName,
									src,
									xaCat5(
										"l.tag tag ",
										alStr(gotTg),
										" does not match header kind ",
										alStr(kind),
										alCat(" (expected ", alCat(alStr(expTg), ")")),
									),
								)
							}
						} else {
							return errs
						}
					}()
					eVlen := func() any {
						if ((privP == nil) &&
							numberp(hdr) &&
							(hdr >= 0) &&
							(alMod(hdr, 8) == 0) &&
							(alMod(hdr, 256) == 104) &&
							(!(alTruthy(xaSbHasP(alSym("vec-len-ok"), nth(1, st)))))) {
							return xaAirVPushErr(
								eTag,
								fnName,
								blkName,
								src,
								alCat("vec allocation ", alCat(alStr(pname), " missing valid i64 length store at offset 8 before l.tag")),
							)
						} else {
							return eTag
						}
					}()
					req := func() any { if alTruthy(nth(2, st)) { return nil }; return xaAirVReqInitOffsets(hdr) }()
					return xaAirVCheckReqOffs(req, nth(1, st), nth(2, st), pname, fnName, blkName, src, eVlen)
				}
			}()
			u1 := func() any { if (pname == nil) { return untagged }; return xaAirVSetDel(pname, untagged) }()
			return xaAirVStepAllocInsts(
				insts,
				alWrap((i + 1)),
				n,
				rstk,
				u1,
				valtbl,
				dataMap,
				fnMap,
				privP,
				orderedVars,
				emitP,
				fnName,
				blkName,
				e1,
			)
		} else {
			wbase := func() any { if (alTruthy(emitP) && (privP == nil)) { return xaAirVWriteBaseOp(opstr, args) }; return nil }()
			e0 := func() any {
				if ((!(wbase == nil)) &&
					alEq(xaAirVOpTag(wbase), alSym("var")) &&
					alTruthy(xaSbHasP(xaAirVOpArg1(wbase), untagged))) {
					return xaAirVPushErr(
						errs,
						fnName,
						blkName,
						src,
						xaCat3("Illegal ", opstr, " on untagged l.alloc ptr before l.tag"),
					)
				} else {
					return errs
				}
			}()
			isCe := ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter"))
			inCatch := (!(xaAirVStackCatchFrame(rstk) == nil))
			isCatchCall := alAnd(inCatch, func() any { return xaAirVAnyCallOpP(opstr) })
			e1 := func() any {
				if (alTruthy(emitP) &&
					(alTruthy(spP) || alTruthy(isCe) || alTruthy(isCatchCall)) &&
					(alLen(untagged) > 0)) {
					return xaAirVEmitUntaggedErrs(
						orderedVars,
						untagged,
						func() any { if (alTruthy(isCe) || alTruthy(isCatchCall)) { return " not tagged with l.tag before catch handler edge" }; return " not tagged with l.tag before safepoint" }(),
						fnName,
						blkName,
						src,
						e0,
					)
				} else {
					return e0
				}
			}()
			nr := func() any {
				if alTruthy(isCe) {
					return alCons([]any{alSym("catch"), nil, 0, 0}, rstk)
				} else if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) {
					if (pairp(rstk) && pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) {
						return alTail(rstk)
					} else {
						return rstk
					}
				} else if ((!((flags & 32) == 0)) || alEqual(opstr, "h.arena.enter")) {
					return alCons(alSym("arena"), rstk)
				} else if ((!((flags & 64) == 0)) || alEqual(opstr, "h.arena.exit")) {
					if (pairp(rstk) && alEq(alHead(rstk), alSym("arena"))) {
						return alTail(rstk)
					} else {
						return rstk
					}
				} else {
					return rstk
				}
			}()
			u1 := func() any { if alTruthy(spP) { return map[any]any{} }; return xaAirVSetDelDsts(dsts, untagged) }()
			return xaAirVStepAllocInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				u1,
				valtbl,
				dataMap,
				fnMap,
				privP,
				orderedVars,
				emitP,
				fnName,
				blkName,
				e1,
			)
		}
	}
}

// Intersects two initialized-offset maps so only offsets written on all incoming paths stay proven.
func xaAirVAllocMergeWmapLoop(offs any, w1 any, w2 any, acc any) any {
	if (offs == nil) {
		return acc
	} else {
		off := alHead(offs)
		if (alTruthy(xaSbHasP(off, w1)) && alTruthy(xaSbHasP(off, w2))) {
			return xaAirVAllocMergeWmapLoop(alTail(offs), w1, w2, xaSbPut(off, true, acc))
		} else {
			return xaAirVAllocMergeWmapLoop(alTail(offs), w1, w2, acc)
		}
	}
}

// Tests equality between two initialized-offset sets for allocation dataflow convergence.
func xaAirVAllocWmapEqP(w1 any, w2 any) any {
	n1 := alLen(w1)
	n2 := alLen(w2)
	if (!(n1 == n2)) {
		return nil
	} else if (n1 == 0) {
		return true
	} else {
		return (alLen(xaAirVAllocMergeWmapLoop(mapKeys(w1), w1, w2, map[any]any{})) == n1)
	}
}

// Merges two (hdr wmap prefilled) tracking records for the same untagged allocation at a CFG join.
func xaAirVAllocMergeOne(st1 any, st2 any) any {
	hdr := func() any { if alEqual(alHead(st1), alHead(st2)) { return alHead(st1) }; return nil }()
	w1 := nth(1, st1)
	w2 := nth(1, st2)
	w := xaAirVAllocMergeWmapLoop(mapKeys(w1), w1, w2, map[any]any{})
	anyp := alAnd(nth(2, st1), func() any { return nth(2, st2) })
	return []any{hdr, w, anyp}
}

// Joins two untagged-allocation maps at a merge point, combining records for shared pointers.
func xaAirVAllocMergeLoop(keys any, u1 any, u2 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		s1 := xaSbGetVal(k, u1)
		s2 := xaSbGetVal(k, u2)
		if ((s1 == nil) && (s2 == nil)) {
			return xaAirVAllocMergeLoop(alTail(keys), u1, u2, acc)
		} else if (s1 == nil) {
			return xaAirVAllocMergeLoop(alTail(keys), u1, u2, xaSbPut(k, s2, acc))
		} else if (s2 == nil) {
			return xaAirVAllocMergeLoop(alTail(keys), u1, u2, xaSbPut(k, s1, acc))
		} else {
			return xaAirVAllocMergeLoop(alTail(keys), u1, u2, xaSbPut(k, xaAirVAllocMergeOne(s1, s2), acc))
		}
	}
}

// Checks key-by-key equality between two untagged-allocation tracking maps of equal size.
func xaAirVAllocEqLoop(keys any, u1 any, u2 any) any {
	if (keys == nil) {
		return true
	} else {
		k := alHead(keys)
		s1 := xaSbGetVal(k, u1)
		s2 := xaSbGetVal(k, u2)
		if ((s1 == nil) && (s2 == nil)) {
			return xaAirVAllocEqLoop(alTail(keys), u1, u2)
		} else if ((s1 == nil) || (s2 == nil)) {
			return nil
		} else {
			if (alEqual(alHead(s1), alHead(s2)) &&
				alEqual(nth(2, s1), nth(2, s2)) &&
				alTruthy(xaAirVAllocWmapEqP(nth(1, s1), nth(1, s2)))) {
				return xaAirVAllocEqLoop(alTail(keys), u1, u2)
			} else {
				return nil
			}
		}
	}
}

// Tests whether two untagged-allocation maps are identical for fixpoint termination.
func xaAirVAllocEqP(u1 any, u2 any, orderedVars any) any {
	n1 := func() any { if (u1 == nil) { return 0 }; return alLen(u1) }()
	n2 := func() any { if (u2 == nil) { return 0 }; return alLen(u2) }()
	if (!(n1 == n2)) {
		return nil
	} else if (n1 == 0) {
		return true
	} else {
		return xaAirVAllocEqLoop(mapKeys(u1), u1, u2)
	}
}

// Transfers untagged-allocation tracking state from CFG edge arguments into successor block parameters.
func xaAirVAllocEdgeParams(argOps any, params any, uout any, acc any) any {
	if ((argOps == nil) || (params == nil)) {
		return acc
	} else {
		aop := alHead(argOps)
		pname := xaAirVParamName(alHead(params))
		if alEq(xaAirVOpTag(aop), alSym("var")) {
			st := xaSbGetVal(xaAirVOpArg1(aop), uout)
			if (st == nil) {
				return xaAirVAllocEdgeParams(alTail(argOps), alTail(params), uout, acc)
			} else {
				return xaAirVAllocEdgeParams(alTail(argOps), alTail(params), uout, xaSbPut(pname, st, acc))
			}
		} else {
			return xaAirVAllocEdgeParams(alTail(argOps), alTail(params), uout, acc)
		}
	}
}

// Propagates untagged-allocation tracking across outgoing CFG edges, enqueuing successors on changes.
func xaAirVAllocPropEdges(edges any, uout any, blocks any, uinM any, wl any, inWl any, orderedVars any) any {
	if (edges == nil) {
		return []any{uinM, wl, inWl}
	} else {
		ed := alHead(edges)
		tb := alHead(ed)
		argOps := nth(1, ed)
		tparams := xaAirBlkParams(xaAirVBlkAt(blocks, tb))
		uclean := xaAirVSetDelParams(tparams, uout)
		edgeU := xaAirVAllocEdgeParams(argOps, tparams, uout, uclean)
		oldH := xaSbGet(tb, uinM)
		newU := func() any {
			if (oldH == nil) {
				return edgeU
			} else if ((alTail(oldH) == nil) || (alLen(alTail(oldH)) == 0)) {
				return edgeU
			} else if ((edgeU == nil) || (alLen(edgeU) == 0)) {
				return alTail(oldH)
			} else {
				return xaAirVAllocMergeLoop(mapKeys(edgeU), alTail(oldH), edgeU, alTail(oldH))
			}
		}()
		changed := ((oldH == nil) || (!(alTruthy(xaAirVAllocEqP(alTail(oldH), newU, orderedVars)))))
		wp := func() any { if alTruthy(changed) { return xaAirVWlPush(tb, wl, inWl) }; return alCons(wl, inWl) }()
		return xaAirVAllocPropEdges(
			alTail(edges),
			uout,
			blocks,
			xaSbPut(tb, newU, uinM),
			alHead(wp),
			alTail(wp),
			orderedVars,
		)
	}
}

// Forward fixpoint dataflow tracking untagged l.alloc pointers and initialized offsets across blocks.
func xaAirVAllocDfLoop(wl any, inWl any, blocks any, blkidx any, rstackM any, uinM any, valtbl any, dataMap any, fnMap any, privP any, orderedVars any) any {
	if (wl == nil) {
		return uinM
	} else {
		b := alHead(wl)
		remWl := alTail(wl)
		remIwl := xaAirVSetDel(b, inWl)
		rh := xaSbGet(b, rstackM)
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		ui := func() any {
			h := xaSbGet(b, uinM)
			if (h == nil) {
				return map[any]any{}
			} else {
				return alTail(h)
			}
		}()
		sres := xaAirVStepAllocInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			rstk,
			ui,
			valtbl,
			dataMap,
			fnMap,
			privP,
			orderedVars,
			nil,
			nil,
			nil,
			nil,
		)
		uout := nth(1, sres)
		term := xaAirBlkTerm(blk)
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		r1 := xaAirVAllocPropEdges(tedges, uout, blocks, uinM, remWl, remIwl, orderedVars)
		return xaAirVAllocDfLoop(
			nth(1, r1),
			nth(2, r1),
			blocks,
			blkidx,
			rstackM,
			alHead(r1),
			valtbl,
			dataMap,
			fnMap,
			privP,
			orderedVars,
		)
	}
}

// Identifies function-exiting terminators (ret, trap, h.catch-ret, tailcalls) where untagged allocs are forbidden.
func xaAirVAllocExitTermP(top any) any {
	return alOr(
		alEqual(top, "ret"),
		func() any {
			return alOr(
				alEqual(top, "trap"),
				func() any {
					return alOr(alEqual(top, "h.catch-ret"), func() any { return xaAirVTailcallOpP(top) })
				},
			)
		},
	)
}

// Emits final allocation-initialization and untagged-pointer diagnostics across all blocks.
func xaAirVAllocEmitBlks(blocks any, b any, nb any, rpoNum any, rstackM any, uinM any, valtbl any, dataMap any, fnMap any, privP any, orderedVars any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		rh := xaSbGet(b, rstackM)
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		ui := func() any {
			if (!(alTruthy(xaSbHasP(b, rpoNum)))) {
				return map[any]any{}
			} else {
				h := xaSbGet(b, uinM)
				if (h == nil) {
					return map[any]any{}
				} else {
					return alTail(h)
				}
			}
		}()
		sres := xaAirVStepAllocInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			rstk,
			ui,
			valtbl,
			dataMap,
			fnMap,
			privP,
			orderedVars,
			true,
			fnName,
			bname,
			errs,
		)
		uout := nth(1, sres)
		e1 := nth(2, sres)
		term := xaAirBlkTerm(blk)
		if ((!(term == nil)) &&
			alTruthy(xaAirVAllocExitTermP(alStr(xaAirTermOp(term)))) &&
			(alLen(uout) > 0)) {
			return xaAirVAllocEmitBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				rpoNum,
				rstackM,
				uinM,
				valtbl,
				dataMap,
				fnMap,
				privP,
				orderedVars,
				fnName,
				xaAirVEmitUntaggedErrs(
					orderedVars,
					uout,
					alCat(" not tagged with l.tag before ", alStr(xaAirTermOp(term))),
					fnName,
					bname,
					xaAirTermSrc(term),
					e1,
				),
			)
		} else {
			return xaAirVAllocEmitBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				rpoNum,
				rstackM,
				uinM,
				valtbl,
				dataMap,
				fnMap,
				privP,
				orderedVars,
				fnName,
				e1,
			)
		}
	}
}

// Seeds the entry block's Rule P1 live-pointer set with any ptr-typed function or entry-block parameters.
func xaAirVSeedPtrParams(params any, valtbl any, acc any) any {
	if (params == nil) {
		return acc
	} else {
		p := alHead(params)
		nm := xaAirVParamName(p)
		ty := xaAirVParamType(p)
		vty := xaAirVValType(nm, valtbl)
		nacc := func() any { if (alTruthy(xaAirVTypeIsP(ty, "ptr")) || alTruthy(xaAirVTypeIsP(vty, "ptr"))) { return xaSbPut(nm, true, acc) }; return acc }()
		return xaAirVSeedPtrParams(alTail(params), valtbl, nacc)
	}
}

// Runs Rule P1 safepoint checking and/or l.alloc -> init -> l.tag verification as gated by flags.
func xaAirVCheckP1AndAllocExt(fn any, rpoNum any, rstackM any, dataMap any, fnMap any, privP any, orderedVars any, doP1 any, doAlloc any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	blkidx := xaAirFnBlkidx(fn)
	valtbl := xaAirFnValtbl(fn)
	fnName := xaAirFnName(fn)
	e1 := func() any { if (doP1 == nil) { return errs }; return xaAirVP1Run(fn, rpoNum, rstackM, fnMap, privP, errs) }()
	if (doAlloc == nil) {
		return e1
	} else {
		uinM := xaAirVAllocDfLoop(
			[]any{0},
			xaSbPut(0, true, map[any]any{}),
			blocks,
			blkidx,
			rstackM,
			xaSbPut(0, map[any]any{}, map[any]any{}),
			valtbl,
			dataMap,
			fnMap,
			privP,
			orderedVars,
		)
		return xaAirVAllocEmitBlks(
			blocks,
			0,
			nb,
			rpoNum,
			rstackM,
			uinM,
			valtbl,
			dataMap,
			fnMap,
			privP,
			orderedVars,
			fnName,
			e1,
		)
	}
}

// Runs both Rule P1 and allocation-lifecycle verification unconditionally on a function.
func xaAirVCheckP1AndAlloc(fn any, rpoNum any, rstackM any, fnMap any, privP any, orderedVars any, errs any) any {
	return xaAirVCheckP1AndAllocExt(
		fn,
		rpoNum,
		rstackM,
		map[any]any{},
		fnMap,
		privP,
		orderedVars,
		true,
		true,
		errs,
	)
}

// Tests whether an SSA variable or its h.refine root has been consumed by an in-place reuse op.
func xaAirVVarConsumedP(vn any, consumed any, valtbl any, blocks any) any {
	root := xaAirVRefineRoot(vn, valtbl, blocks, map[any]any{}, 0)
	return alOr(xaSbHasP(vn, consumed), func() any { return xaSbHasP(root, consumed) })
}

// Emits diagnostics when an instruction or terminator reads a value already consumed by a reuse op.
func xaAirVCheckConsumedVars(vars any, consumed any, valtbl any, blocks any, emitP any, fnName any, blkName any, src any, errs any) any {
	if ((emitP == nil) || (vars == nil)) {
		return errs
	} else {
		vn := alHead(vars)
		if (xaAirVVarConsumedP(vn, consumed, valtbl, blocks) == nil) {
			return xaAirVCheckConsumedVars(
				alTail(vars),
				consumed,
				valtbl,
				blocks,
				emitP,
				fnName,
				blkName,
				src,
				errs,
			)
		} else {
			return xaAirVCheckConsumedVars(
				alTail(vars),
				consumed,
				valtbl,
				blocks,
				emitP,
				fnName,
				blkName,
				src,
				xaAirVPushErr(
					errs,
					fnName,
					blkName,
					src,
					alCat("Use of consumed value ", alCat(alStr(vn), " after reuse op")),
				),
			)
		}
	}
}

// Increments root SSA use counts for each variable operand after resolving through h.refine chains.
func xaAirVIncUseVars(vars any, valtbl any, blocks any, usesM any) any {
	if (vars == nil) {
		return usesM
	} else {
		root := xaAirVRefineRoot(alHead(vars), valtbl, blocks, map[any]any{}, 0)
		cur := xaSbGetVal(root, usesM)
		nuses := xaSbPut(root, func() any { if (cur == nil) { return 1 }; return alWrap((cur + 1)) }(), usesM)
		return xaAirVIncUseVars(alTail(vars), valtbl, blocks, nuses)
	}
}

// Tallies non-h.refine root SSA uses across all instructions in a block for single-use uniqueness checks.
func xaAirVCountUsesInsts(insts any, i any, n any, valtbl any, blocks any, usesM any) any {
	if (i >= n) {
		return usesM
	} else {
		inst := xaAirVInstAt(insts, i)
		opstr := alStr(xaAirInstOp(inst))
		nuses := func() any { if alEqual(opstr, "h.refine") { return usesM }; return xaAirVIncUseVars(xaAirVInstVars(inst), valtbl, blocks, usesM) }()
		return xaAirVCountUsesInsts(insts, alWrap((i + 1)), n, valtbl, blocks, nuses)
	}
}

// Computes total root SSA use counts across all blocks' instructions and terminators in a function.
func xaAirVCountFnUses(blocks any, b any, nb any, valtbl any, usesM any) any {
	if (b >= nb) {
		return usesM
	} else {
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		u1 := xaAirVCountUsesInsts(insts, 0, xaAirVNinsts(insts), valtbl, blocks, usesM)
		term := xaAirBlkTerm(blk)
		u2 := func() any { if (term == nil) { return u1 }; return xaAirVIncUseVars(xaAirVTermVars(term), valtbl, blocks, u1) }()
		return xaAirVCountFnUses(blocks, alWrap((b + 1)), nb, valtbl, u2)
	}
}

// Verifies consuming reuse ops (unique non-constant single-use operand, no same-inst reuse) and tracks consumed roots.
func xaAirVStepConsumeInsts(insts any, i any, n any, rstk any, consumed any, valtbl any, blocks any, blkidx any, usesM any, emitP any, fnName any, blkName any, errs any, houts any) any {
	if (i >= n) {
		return []any{rstk, consumed, errs, houts}
	} else {
		inst := xaAirVInstAt(insts, i)
		op := xaAirInstOp(inst)
		opstr := alStr(op)
		flags := xaAirVOpFlags(xaAirOpInfo(op))
		args := xaAirInstArgs(inst)
		dsts := xaAirInstDsts(inst)
		src := xaAirInstSrc(inst)
		e1 := xaAirVCheckConsumedVars(
			xaAirVInstVars(inst),
			consumed,
			valtbl,
			blocks,
			emitP,
			fnName,
			blkName,
			src,
			errs,
		)
		isCons := xaAirVIsConsumingP(inst)
		cargs := func() any {
			if ((alEqual(opstr, "call.rt") ||
					alEqual(opstr, "tailcall.rt") ||
					alEqual(opstr, "call") ||
					alEqual(opstr, "call.u") ||
					alEqual(opstr, "tailcall")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
				return alTail(args)
			} else {
				return args
			}
		}()
		e2 := func() any {
			if (alTruthy(emitP) && alTruthy(isCons)) {
				if (pairp(cargs) && alEq(xaAirVOpTag(alHead(cargs)), alSym("var"))) {
					xnm := xaAirVOpArg1(alHead(cargs))
					ea := func() any {
						if (alTruthy(xaAirVChainHasFactLoop(xnm, "unique", valtbl, blocks, map[any]any{}, 0)) &&
							(xaAirVValConstOriginLoop(xnm, valtbl, blocks, map[any]any{}, 0) == nil)) {
							return e1
						} else {
							return xaAirVPushErr(
								e1,
								fnName,
								blkName,
								src,
								alCat("Consuming reuse op requires unique non-constant operand on ", alStr(xnm)),
							)
						}
					}()
					restVars := xaAirVCollectVarsWl(alTail(cargs), nil)
					eb := func() any {
						if alTruthy(xaAirVInListP(xnm, restVars)) {
							return xaAirVPushErr(
								ea,
								fnName,
								blkName,
								src,
								alCat("Consumed value ", alCat(alStr(xnm), " reused in same instruction args")),
							)
						} else {
							return ea
						}
					}()
					root := xaAirVRefineRoot(xnm, valtbl, blocks, map[any]any{}, 0)
					uc := func() any {
						u := xaSbGetVal(root, usesM)
						if (u == nil) {
							return 0
						} else {
							return u
						}
					}()
					if (uc > 1) {
						return xaAirVPushErr(
							eb,
							fnName,
							blkName,
							src,
							alCat("Consuming reuse op requires single-use unique operand on ", alCat(alStr(xnm), alCat(" (uses=", alCat(alStr(uc), ")")))),
						)
					} else {
						return eb
					}
				} else {
					return xaAirVPushErr(e1, fnName, blkName, src, "Consuming reuse op requires var as first operand")
				}
			} else {
				return e1
			}
		}()
		c1 := xaAirVSetDelDsts(dsts, consumed)
		c2 := func() any {
			if (alTruthy(isCons) && pairp(cargs) && alEq(xaAirVOpTag(alHead(cargs)), alSym("var"))) {
				xnm := xaAirVOpArg1(alHead(cargs))
				root := xaAirVRefineRoot(xnm, valtbl, blocks, map[any]any{}, 0)
				return xaSbPut(root, true, xaSbPut(xnm, true, c1))
			} else {
				return c1
			}
		}()
		cf := xaAirVStackCatchFrame(rstk)
		nh1 := func() any { if ((!(cf == nil)) && (!(nth(1, cf) == nil)) && alTruthy(xaAirVAnyCallOpP(opstr))) { return alCons([]any{[]any{[]any{nth(1, cf), nil, true}}, c2}, houts) }; return houts }()
		if ((!((flags & 128) == 0)) || alEqual(opstr, "h.catch.enter")) {
			hes := xaAirVInstHandlerEdgesArgs(args, blkidx, nil)
			hid := func() any { if pairp(hes) { return alHead(alHead(hes)) }; return nil }()
			return xaAirVStepConsumeInsts(
				insts,
				alWrap((i + 1)),
				n,
				alCons([]any{alSym("catch"), hid, 0, 0}, rstk),
				c2,
				valtbl,
				blocks,
				blkidx,
				usesM,
				emitP,
				fnName,
				blkName,
				e2,
				alCons([]any{hes, c2}, nh1),
			)
		} else if ((!((flags & 256) == 0)) || alEqual(opstr, "h.catch.exit")) {
			nr := func() any { if (pairp(rstk) && pairp(alHead(rstk)) && alEq(alHead(alHead(rstk)), alSym("catch"))) { return alTail(rstk) }; return rstk }()
			return xaAirVStepConsumeInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				c2,
				valtbl,
				blocks,
				blkidx,
				usesM,
				emitP,
				fnName,
				blkName,
				e2,
				nh1,
			)
		} else if ((!((flags & 32) == 0)) || alEqual(opstr, "h.arena.enter")) {
			return xaAirVStepConsumeInsts(
				insts,
				alWrap((i + 1)),
				n,
				alCons(alSym("arena"), rstk),
				c2,
				valtbl,
				blocks,
				blkidx,
				usesM,
				emitP,
				fnName,
				blkName,
				e2,
				nh1,
			)
		} else if ((!((flags & 64) == 0)) || alEqual(opstr, "h.arena.exit")) {
			nr := func() any { if (pairp(rstk) && alEq(alHead(rstk), alSym("arena"))) { return alTail(rstk) }; return rstk }()
			return xaAirVStepConsumeInsts(
				insts,
				alWrap((i + 1)),
				n,
				nr,
				c2,
				valtbl,
				blocks,
				blkidx,
				usesM,
				emitP,
				fnName,
				blkName,
				e2,
				nh1,
			)
		} else {
			return xaAirVStepConsumeInsts(
				insts,
				alWrap((i + 1)),
				n,
				rstk,
				c2,
				valtbl,
				blocks,
				blkidx,
				usesM,
				emitP,
				fnName,
				blkName,
				e2,
				nh1,
			)
		}
	}
}

// Propagates consumed-value status from CFG edge arguments to successor block parameters.
func xaAirVConsumeEdgeParams(argOps any, params any, cout any, valtbl any, blocks any, acc any) any {
	if ((argOps == nil) || (params == nil)) {
		return acc
	} else {
		aop := alHead(argOps)
		pname := xaAirVParamName(alHead(params))
		if (alEq(xaAirVOpTag(aop), alSym("var")) &&
			alTruthy(xaAirVVarConsumedP(xaAirVOpArg1(aop), cout, valtbl, blocks))) {
			return xaAirVConsumeEdgeParams(
				alTail(argOps),
				alTail(params),
				cout,
				valtbl,
				blocks,
				xaSbPut(pname, true, acc),
			)
		} else {
			return xaAirVConsumeEdgeParams(alTail(argOps), alTail(params), cout, valtbl, blocks, acc)
		}
	}
}

// Propagates the may-be-consumed value set along outgoing CFG edges, enqueuing successors on growth.
func xaAirVConsumeProp(edges any, cout any, blocks any, cinM any, wl any, inWl any, valtbl any, orderedVars any) any {
	if (edges == nil) {
		return []any{cinM, wl, inWl}
	} else {
		ed := alHead(edges)
		tb := alHead(ed)
		argOps := nth(1, ed)
		tparams := xaAirBlkParams(xaAirVBlkAt(blocks, tb))
		cclean := xaAirVSetDelParams(tparams, cout)
		edgeC := xaAirVConsumeEdgeParams(argOps, tparams, cout, valtbl, blocks, cclean)
		oldH := xaSbGet(tb, cinM)
		newC := func() any { if (oldH == nil) { return edgeC }; return xaAirVSetUnion(alTail(oldH), edgeC, orderedVars) }()
		changed := alOr((oldH == nil), func() any { return xaAirVSetGrewP(alTail(oldH), newC) })
		wp := func() any { if alTruthy(changed) { return xaAirVWlPush(tb, wl, inWl) }; return alCons(wl, inWl) }()
		return xaAirVConsumeProp(
			alTail(edges),
			cout,
			blocks,
			xaSbPut(tb, newC, cinM),
			alHead(wp),
			alTail(wp),
			valtbl,
			orderedVars,
		)
	}
}

// Propagates mid-block consumed sets to catch handler targets along exception edges.
func xaAirVConsumePropHandlers(houts any, blocks any, cinM any, wl any, inWl any, valtbl any, orderedVars any) any {
	if (houts == nil) {
		return []any{cinM, wl, inWl}
	} else {
		ho := alHead(houts)
		res := xaAirVConsumeProp(alHead(ho), nth(1, ho), blocks, cinM, wl, inWl, valtbl, orderedVars)
		return xaAirVConsumePropHandlers(
			alTail(houts),
			blocks,
			alHead(res),
			nth(1, res),
			nth(2, res),
			valtbl,
			orderedVars,
		)
	}
}

// Forward fixpoint dataflow computing may-be-consumed SSA values across all reachable blocks.
func xaAirVConsumeDfLoop(wl any, inWl any, blocks any, blkidx any, rstackM any, cinM any, valtbl any, orderedVars any) any {
	if (wl == nil) {
		return cinM
	} else {
		b := alHead(wl)
		remWl := alTail(wl)
		remIwl := xaAirVSetDel(b, inWl)
		rh := xaSbGet(b, rstackM)
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		blk := xaAirVBlkAt(blocks, b)
		insts := xaAirBlkInsts(blk)
		ci := func() any {
			h := xaSbGet(b, cinM)
			if (h == nil) {
				return map[any]any{}
			} else {
				return alTail(h)
			}
		}()
		sres := xaAirVStepConsumeInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			rstk,
			ci,
			valtbl,
			blocks,
			blkidx,
			nil,
			nil,
			nil,
			nil,
			nil,
			nil,
		)
		orstk := alHead(sres)
		cout := nth(1, sres)
		houts0 := nth(3, sres)
		term := xaAirBlkTerm(blk)
		cf := xaAirVStackCatchFrame(orstk)
		houts := func() any {
			if ((!(term == nil)) &&
				(!(cf == nil)) &&
				(!(nth(1, cf) == nil)) &&
				alEqual(alStr(xaAirTermOp(term)), "h.catch-ret")) {
				return alCons([]any{[]any{[]any{nth(1, cf), nil, true}}, cout}, houts0)
			} else {
				return houts0
			}
		}()
		tedges := func() any { if (term == nil) { return nil }; return xaAirVTermEdgesLoop(xaAirTermArgs(term), blkidx, nil) }()
		p1 := xaAirVConsumeProp(tedges, cout, blocks, cinM, remWl, remIwl, valtbl, orderedVars)
		p2 := xaAirVConsumePropHandlers(
			houts,
			blocks,
			alHead(p1),
			nth(1, p1),
			nth(2, p1),
			valtbl,
			orderedVars,
		)
		return xaAirVConsumeDfLoop(
			nth(1, p2),
			nth(2, p2),
			blocks,
			blkidx,
			rstackM,
			alHead(p2),
			valtbl,
			orderedVars,
		)
	}
}

// Emits final use-after-consume and reuse-precondition diagnostics across all blocks.
func xaAirVConsumeEmitBlks(blocks any, b any, nb any, rpoNum any, rstackM any, cinM any, valtbl any, blkidx any, usesM any, fnName any, errs any) any {
	if (b >= nb) {
		return errs
	} else {
		blk := xaAirVBlkAt(blocks, b)
		bname := xaAirBlkName(blk)
		insts := xaAirBlkInsts(blk)
		rh := xaSbGet(b, rstackM)
		rstk := func() any { if (rh == nil) { return nil }; return alTail(rh) }()
		ci := func() any {
			if (!(alTruthy(xaSbHasP(b, rpoNum)))) {
				return map[any]any{}
			} else {
				h := xaSbGet(b, cinM)
				if (h == nil) {
					return map[any]any{}
				} else {
					return alTail(h)
				}
			}
		}()
		sres := xaAirVStepConsumeInsts(
			insts,
			0,
			xaAirVNinsts(insts),
			rstk,
			ci,
			valtbl,
			blocks,
			blkidx,
			usesM,
			true,
			fnName,
			bname,
			errs,
			nil,
		)
		cout := nth(1, sres)
		e1 := nth(2, sres)
		term := xaAirBlkTerm(blk)
		e2 := func() any {
			if (term == nil) {
				return e1
			} else {
				return xaAirVCheckConsumedVars(
					xaAirVTermVars(term),
					cout,
					valtbl,
					blocks,
					true,
					fnName,
					bname,
					xaAirTermSrc(term),
					e1,
				)
			}
		}()
		return xaAirVConsumeEmitBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			rpoNum,
			rstackM,
			cinM,
			valtbl,
			blkidx,
			usesM,
			fnName,
			e2,
		)
	}
}

// Runs consume-on-reuse dataflow and error emission using a precomputed root use-count map.
func xaAirVCheckConsumeUses(fn any, rpoNum any, rstackM any, orderedVars any, usesM any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	blkidx := xaAirFnBlkidx(fn)
	valtbl := xaAirFnValtbl(fn)
	fnName := xaAirFnName(fn)
	cinM := xaAirVConsumeDfLoop(
		[]any{0},
		xaSbPut(0, true, map[any]any{}),
		blocks,
		blkidx,
		rstackM,
		xaSbPut(0, map[any]any{}, map[any]any{}),
		valtbl,
		orderedVars,
	)
	return xaAirVConsumeEmitBlks(blocks, 0, nb, rpoNum, rstackM, cinM, valtbl, blkidx, usesM, fnName, errs)
}

// Counts root SSA uses and runs full consume-on-reuse verification on a function.
func xaAirVCheckConsume(fn any, rpoNum any, rstackM any, orderedVars any, errs any) any {
	blocks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blocks)
	valtbl := xaAirFnValtbl(fn)
	usesM := xaAirVCountFnUses(blocks, 0, nb, valtbl, map[any]any{})
	return xaAirVCheckConsumeUses(fn, rpoNum, rstackM, orderedVars, usesM, errs)
}

