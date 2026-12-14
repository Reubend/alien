// [Alien pure view (go) | 171 fns, 0 structs | 0 effectful]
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

// Prescan `xs` for `(150 224 0)` MV-marker clears and absence of `h.catch.enter` (`(71 208 _)`) or raw TC-base
// loads (`(70 _ 0)` which could indirectly alias `gs:[224]` through memory ops).
func xaBeX64MvPrescan(xs any, cnt any) any {
	if (xs == nil) {
		return (cnt >= 1)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 71) && (nth(1, ins) == 208)) || ((op == 70) && (nth(2, ins) == 0))) {
			return nil
		} else if ((op == 150) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0)) {
			return xaBeX64MvPrescan(alTail(xs), alWrap((cnt + 1)))
		} else {
			return xaBeX64MvPrescan(alTail(xs), cnt)
		}
	}
}

// True for direct calls whose entry cannot inspect the caller's `gs:[224]` MV marker: direct user functions
// `"xfn_*"` plus an explicit fail-closed allowlist of live non-MV arithmetic/allocation/collection `rt_*` helpers.
func xaBeX64MvUserCallP(tgt any) any {
	return alAnd(
		stringp(tgt),
		func() any {
			return alOr(
				stringEqAt(tgt, 0, "xfn_"),
				func() any {
					return alOr(
						xaBeX64PeepRtSvP(tgt),
						func() any {
							return func() any {
								__xar_case_k := tgt
								switch __xar_case_k {
								case "rt_cmp_i", "rt_alloc", "rt_alloc_clo", "rt_f64_box", "rt_f64_box_slow", "rt_f64_unbox", "rt_f64_from_i64_u", "rt_i64_to_val", "rt_u64_to_val", "rt_val_to_i64", "rt_rem_slot", "rt_b_map_has", "rt_b_lt", "rt_b_gt", "rt_b_le", "rt_b_ge", "rt_b_num_eq", "rt_b_add", "rt_b_sub", "rt_b_mul", "rt_b_vec_set", "rt_b_vec_len", "rt_b_append", "rt_b_assoc", "rt_b_member":
									return true
								default:
									return nil
								}
							}()
						},
					)
				},
			)
		},
	)
}

// Classify a direct call as forcing the marker live, killing it, or passing through its liveness.
// local
func xaBeX64MvCallEffect(tgt any, svM any) any {
	if (!alTruthy(xaBeX64MvUserCallP(tgt))) {
		return alSym("live")
	} else if (alTruthy(xaBeX64PeepRtSvP(tgt)) || ((!(svM == nil)) && alHas(svM, tgt))) {
		return alSym("dead")
	} else {
		return alSym("pass")
	}
}

// Backward 1-bit `gs:[224]` MV-marker liveness transfer across one instruction (using `sv-m` so known single-value
// calls that unconditionally clear `gs:[224]` before returning also kill earlier redundant clears).
func xaBeX64MvStep(ins any, live any, lblToBid any, liveInM any, svM any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case 150:
		if ((nth(1, ins) == 224) && alEqual(nth(2, ins), 0)) {
			return nil
		} else {
			return live
		}
	case 71:
		if (nth(1, ins) == 224) {
			return nil
		} else {
			return live
		}
	case 70:
		if (nth(2, ins) == 224) {
			return true
		} else {
			return live
		}
	case 21, 59, 60:
		return true
	case 9:
		__xar_case_k_2 := xaBeX64MvCallEffect(alHead(alTail(ins)), svM)
		switch __xar_case_k_2 {
		case alSym("live"):
			return true
		case alSym("dead"):
			return nil
		default:
			return live
		}
	case 7, 8:
		tbid := alGet(lblToBid, nth(1, ins))
		if (tbid == nil) {
			return true
		} else {
			return (!(alGet(liveInM, tbid) == nil))
		}
	case 5, 6:
		tbid := alGet(lblToBid, nth(2, ins))
		return alOr(
			live,
			func() any {
				return func() any { if (tbid == nil) { return true }; return (!(alGet(liveInM, tbid) == nil)) }()
			},
		)
	default:
		return live
	}
}

// Summarize MV live-in as true or the OR of a list of successor block ids (nil means false).
// Writes discard the downstream expression; reads and unknown exits replace it with true.
// local
func xaBeX64MvBlkDeps(revInsts any, deps any, lblToBid any, svM any) any {
	if (revInsts == nil) {
		return deps
	} else {
		ins := alHead(revInsts)
		deps1 := func() any {
			__xar_case_k := alHead(ins)
			switch __xar_case_k {
			case 150:
				if ((alHead(alTail(ins)) == 224) && alEqual(nth(2, ins), 0)) {
					return nil
				} else {
					return deps
				}
			case 71:
				if (alHead(alTail(ins)) == 224) {
					return nil
				} else {
					return deps
				}
			case 70:
				if (nth(2, ins) == 224) {
					return true
				} else {
					return deps
				}
			case 21, 59, 60:
				return true
			case 9:
				__xar_case_k_2 := xaBeX64MvCallEffect(alHead(alTail(ins)), svM)
				switch __xar_case_k_2 {
				case alSym("live"):
					return true
				case alSym("dead"):
					return nil
				default:
					return deps
				}
			case 7, 8:
				bid := alGet(lblToBid, alHead(alTail(ins)))
				if (bid == nil) {
					return true
				} else {
					return []any{bid}
				}
			case 5, 6:
				if alEq(deps, true) {
					return true
				} else {
					bid := alGet(lblToBid, nth(2, ins))
					if (bid == nil) {
						return true
					} else {
						return alCons(bid, deps)
					}
				}
			default:
				return deps
			}
		}()
		return xaBeX64MvBlkDeps(alTail(revInsts), deps1, lblToBid, svM)
	}
}

// Decode MV block dependencies once rather than interpreting the whole IR on every sweep.
// local
func xaBeX64MvDepsVec(blks any, i any, nb any, lblToBid any, svM any, acc any) any {
	if (i < 0) {
		return xaAirListToVec(acc)
	} else {
		blk := alVecRef(blks, i)
		next := alWrap((i + 1))
		ft := func() any { if (alTruthy(alVecRef(blk, 3)) && (next < nb)) { return []any{next} }; return nil }()
		deps := xaBeX64MvBlkDeps(alVecRef(blk, 2), ft, lblToBid, svM)
		return xaBeX64MvDepsVec(blks, alWrap((i - 1)), nb, lblToBid, svM, alCons(deps, acc))
	}
}

// Evaluate the summary on the current sweep's live-in values.
// local
func xaBeX64MvDepsLiveP(deps any, liveInM any) any {
	if alEq(deps, true) {
		return true
	} else if (deps == nil) {
		return nil
	} else if alTruthy(alGet(liveInM, alHead(deps))) {
		return true
	} else {
		return xaBeX64MvDepsLiveP(alTail(deps), liveInM)
	}
}

// Iterate MV-marker liveness backwards with the original 24-sweep fail-closed cap.
// local
func xaBeX64MvSolve(depVec any, i any, last any, liveInM any, iter any, chg any) any {
	if (i < 0) {
		if (!alTruthy(chg)) {
			return liveInM
		} else if (iter >= 23) {
			return nil
		} else {
			return xaBeX64MvSolve(depVec, last, last, liveInM, alWrap((iter + 1)), nil)
		}
	} else {
		oldIn := (!(alGet(liveInM, i) == nil))
		newIn := xaBeX64MvDepsLiveP(alVecRef(depVec, i), liveInM)
		if alEq(newIn, oldIn) {
			return xaBeX64MvSolve(depVec, alWrap((i - 1)), last, liveInM, iter, chg)
		} else {
			return xaBeX64MvSolve(depVec, alWrap((i - 1)), last, alPut(liveInM, i, newIn), iter, true)
		}
	}
}

// Rewrite one block's reversed instructions dropping dead `(150 224 0)` clears whose `gs:[224]` is overwritten
// before any read, non-user call, or function exit.
func xaBeX64MvRwBlk(revInsts any, live any, lblToBid any, liveInM any, svM any, out any) any {
	if (revInsts == nil) {
		return out
	} else {
		ins := alHead(revInsts)
		op := alHead(ins)
		if ((!alTruthy(live)) && (op == 150) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0)) {
			return xaBeX64MvRwBlk(alTail(revInsts), live, lblToBid, liveInM, svM, out)
		} else {
			return xaBeX64MvRwBlk(
				alTail(revInsts),
				xaBeX64MvStep(ins, live, lblToBid, liveInM, svM),
				lblToBid,
				liveInM,
				svM,
				alCons(ins, out),
			)
		}
	}
}

// Prepend the rewritten reversed blocks directly onto their final suffix.
// local
func xaBeX64MvEmitBlks(blks any, i any, nb any, lblToBid any, liveInM any, svM any, out any) any {
	if (i < 0) {
		return out
	} else {
		blk := alVecRef(blks, i)
		ftP := alVecRef(blk, 3)
		ftIn := alAnd(
			ftP,
			func() any {
				return ((alWrap((i + 1)) < nb) && (!(alGet(liveInM, alWrap((i + 1))) == nil)))
			},
		)
		rw := xaBeX64MvRwBlk(alVecRef(blk, 2), ftIn, lblToBid, liveInM, svM, out)
		return xaBeX64MvEmitBlks(
			blks,
			alWrap((i - 1)),
			nb,
			lblToBid,
			liveInM,
			svM,
			xaAppendFast(alVecRef(blk, 1), rw),
		)
	}
}

// Forward straight-line scan from just after an MV-marker clear: t when `gs:[224]` is certainly read on the only path
// (a marker load, a function exit or a live call) before any write, branch, or end of code; nil when undecided.
func xaBeX64MvScanLiveP(xs any, svM any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 150:
			if ((nth(1, ins) == 224) && alEqual(nth(2, ins), 0)) {
				return nil
			} else {
				return xaBeX64MvScanLiveP(alTail(xs), svM)
			}
		case 71:
			if (nth(1, ins) == 224) {
				return nil
			} else {
				return xaBeX64MvScanLiveP(alTail(xs), svM)
			}
		case 70:
			if (nth(2, ins) == 224) {
				return true
			} else {
				return xaBeX64MvScanLiveP(alTail(xs), svM)
			}
		case 21, 59, 60:
			return true
		case 9:
			__xar_case_k_2 := xaBeX64MvCallEffect(alHead(alTail(ins)), svM)
			switch __xar_case_k_2 {
			case alSym("live"):
				return true
			case alSym("dead"):
				return nil
			default:
				return xaBeX64MvScanLiveP(alTail(xs), svM)
			}
		case 5, 6, 7, 8:
			return nil
		default:
			return xaBeX64MvScanLiveP(alTail(xs), svM)
		}
	}
}

// True when every `(150 224 0)` clear of `xs` is followed on its single straight-line path by a certain marker read,
// so `xa-be-x64-dead-mv-clear` could drop none of them and its CFG solve can be skipped.
func xaBeX64MvAllLiveP(xs any, svM any) any {
	if (xs == nil) {
		return true
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return ((alHead(ins) == 150) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0))
	}()) {
		if alTruthy(xaBeX64MvScanLiveP(alTail(xs), svM)) {
			return xaBeX64MvAllLiveP(alTail(xs), svM)
		} else {
			return nil
		}
	} else {
		return xaBeX64MvAllLiveP(alTail(xs), svM)
	}
}

// True when the backward marker liveness `live-in-m` leaves some `(150 224 0)` clear of a block dead, i.e. exactly when
// `xa-be-x64-mv-emit-blks` would drop an instruction (the same transfer as `xa-be-x64-mv-rw-blk`, without rebuilding).
func xaBeX64MvAnyDeadP(blks any, i any, nb any, lblToBid any, liveInM any, svM any) any {
	if (i < 0) {
		return nil
	} else {
		blk := alVecRef(blks, i)
		ftIn := alAnd(
			alVecRef(blk, 3),
			func() any {
				return ((alWrap((i + 1)) < nb) && (!(alGet(liveInM, alWrap((i + 1))) == nil)))
			},
		)
		if alTruthy(xaBeX64MvDeadInBlkP(alVecRef(blk, 2), ftIn, lblToBid, liveInM, svM)) {
			return true
		} else {
			return xaBeX64MvAnyDeadP(blks, alWrap((i - 1)), nb, lblToBid, liveInM, svM)
		}
	}
}

// True when walking one block's reversed instructions backwards from liveness `live` meets a clear while dead.
func xaBeX64MvDeadInBlkP(revInsts any, live any, lblToBid any, liveInM any, svM any) any {
	if (revInsts == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(revInsts)
		return ((!alTruthy(live)) && (alHead(ins) == 150) && (nth(1, ins) == 224) && alEqual(nth(2, ins), 0))
	}()) {
		return true
	} else {
		return xaBeX64MvDeadInBlkP(
			alTail(revInsts),
			xaBeX64MvStep(alHead(revInsts), live, lblToBid, liveInM, svM),
			lblToBid,
			liveInM,
			svM,
		)
	}
}

// Eliminate dead `(150 224 0)` (`mov gs:[224], 0`) MV-marker clears in framed, catch-free functions whenever every
// path overwrites `gs:[224]` before any MV read, runtime/indirect call, tailcall, or return. Returns `ir` itself when no
// clear can go (every clear provably read on its straight-line path, or none dead after the CFG solve).
func xaBeX64DeadMvClear(ir any, fr any, svM any) any {
	if ((ir == nil) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		(!(alTruthy(xaBeX64MvPrescan(ir, 0)))) ||
		alTruthy(xaBeX64MvAllLiveP(ir, svM))) {
		return ir
	} else {
		sp := xaBeX64LvSplit(ir, nil, nil, 0, nil, nil, nil, nil, nil, map[any]any{})
		blksRaw := nth(0, sp)
		lblToBid := nth(1, sp)
		if (blksRaw == nil) {
			return ir
		} else {
			blks := xaAirListToVec(blksRaw)
			nb := alLen(blks)
			last := alWrap((nb - 1))
			deps := xaBeX64MvDepsVec(blks, last, nb, lblToBid, svM, nil)
			liveInM := xaBeX64MvSolve(deps, last, last, map[any]any{}, 0, nil)
			if ((liveInM == nil) || (!(alTruthy(xaBeX64MvAnyDeadP(blks, last, nb, lblToBid, liveInM, svM))))) {
				return ir
			} else {
				return xaBeX64MvEmitBlks(blks, last, nb, lblToBid, liveInM, svM, nil)
			}
		}
	}
}

// Run the full x86-64 peephole pipeline with explicit `mv-ret-p` multi-return liveness seeding: exact jump-table label
// seeding, forward-edge/cold-stub merges, 17-bit GPR+flag liveness with module `sv-m`, stub hoisting, runtime tail calls,
// dead MV-marker clear, scalar XMM peepholes and dead slot-store removal.
func xaBeX64PeepholeSvEx(irList any, fr any, hasJtblP any, hasFpGetP any, cmodIn any, cmodOut any, coldFirst any, callArityM any, svM any, mvRetP any) any {
	if (irList == nil) {
		return irList
	} else {
		ref0 := func() any {
			if (alTruthy(hasJtblP) && (!(cmodOut == nil))) {
				return xaBeX64PeepCollectDataLbls(
					xaCmodXcmdata(cmodOut),
					func() any { if (cmodIn == nil) { return nil }; return xaCmodXcmdata(cmodIn) }(),
					map[any]any{},
				)
			} else {
				return map[any]any{}
			}
		}()
		li := xaBeX64PeepLabelInfoR2(irList, ref0, map[any]any{}, map[any]any{}, ref0, map[any]any{}, nil)
		refM := alCons(nth(0, li), nth(1, li))
		cfgM := []any{nth(2, li), nth(3, li), ref0, svM, hasJtblP}
		safeSlotMin := func() any {
			if alTruthy(hasFpGetP) {
				return 0
			} else if (xaBeX64FrAllocaBase(fr) < 0) {
				return xaBeX64FrTmp3(fr)
			} else {
				return -1000000000
			}
		}()
		ir0 := xaBeX64FwdConstSlots(irList, alHead(refM), fr, safeSlotMin, hasFpGetP)
		p1 := xaBeX64PeepRunEx(ir0, refM, safeSlotMin, nil, nil, nil, nil, nil, nil, cfgM, map[any]any{}, nil)
		pre := xaBeX64LlPrescan(p1, 2, nil, map[any]any{})
		lc := func() any { if alTruthy(nth(1, pre)) { return xaBeX64LeaCse(p1, alHead(refM), nil, nil) }; return p1 }()
		rot := xaBeX64LoopLayout(lc, alHead(refM), coldFirst, nth(0, pre), nth(2, pre))
		ref2 := xaBeX64CollectRefLbls(alHead(rot), ref0)
		p2 := xaBeX64LivenessOptR3(
			alHead(rot),
			ref2,
			coldFirst,
			callArityM,
			func() any { if alTruthy(hasFpGetP) { return nil }; return safeSlotMin }(),
			mvRetP,
		)
		p2o := xaBeX64OvfUndo(p2, callArityM, mvRetP)
		p3 := xaBeX64PostLvBrClean(p2o, ref0, coldFirst, xaBeX64FrCountedP(fr))
		p3h := xaBeX64SteadyPeep(p3, fr, hasFpGetP, callArityM, safeSlotMin, cmodOut)
		p4 := xaBeX64DeadMvClear(p3h, fr, svM)
		p4x := xaBeX64FwdImmOvfStores(xaBeX64XsPeep(p4, fr, hasFpGetP, safeSlotMin), safeSlotMin)
		p4n := xaBeX64DropNoopTmpsave(p4x, fr, safeSlotMin, hasFpGetP)
		return xaBeX64DeadSlotStores(p4n, fr, safeSlotMin, hasFpGetP)
	}
}

// Backwards-compatible 9-argument peephole entry point (`mv-ret-p` inferred from TC ops only).
func xaBeX64PeepholeSv(irList any, fr any, hasJtblP any, hasFpGetP any, cmodIn any, cmodOut any, coldFirst any, callArityM any, svM any) any {
	return xaBeX64PeepholeSvEx(
		irList,
		fr,
		hasJtblP,
		hasFpGetP,
		cmodIn,
		cmodOut,
		coldFirst,
		callArityM,
		svM,
		nil,
	)
}

// Backwards-compatible 8-argument peephole entry point without module-wide `sv-m`.
func xaBeX64PeepholeEx(irList any, fr any, hasJtblP any, hasFpGetP any, cmodIn any, cmodOut any, coldFirst any, callArityM any) any {
	return xaBeX64PeepholeSv(irList, fr, hasJtblP, hasFpGetP, cmodIn, cmodOut, coldFirst, callArityM, nil)
}

// Run the x86 peephole with label and frame-slot facts gathered for this function.
func xaBeX64Peephole(irList any, fr any, hasJtblP any, hasFpGetP any) any {
	return xaBeX64PeepholeEx(irList, fr, hasJtblP, hasFpGetP, nil, nil, nil, nil)
}

// Check whether any instruction in `ir` addresses `[rbp + disp]` with `disp < limit` (O(1) jump-table dispatch).
func xaBeX64InsRbpBelowP(ins any, limit any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		__xar_case_k := alHead(ins)
		switch __xar_case_k {
		case 2, 14, 38, 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 135, 143, 245, 261, 171:
			return (alEqual(nth(2, ins), 5) && numberp(nth(3, ins)) && (nth(3, ins) < limit))
		case 3, 39, 72, 73, 74, 96, 98, 107, 115, 122, 128, 136, 142, 144, 151:
			return (alEqual(nth(1, ins), 5) && numberp(nth(2, ins)) && (nth(2, ins) < limit))
		case 148, 40, 42, 44, 187, 196, 197, 210, 120, 246, 247:
			return (alEqual(nth(2, ins), 5) || alEqual(nth(3, ins), 5))
		case 41, 43, 45, 188, 190, 211, 248:
			return (alEqual(nth(1, ins), 5) || alEqual(nth(2, ins), 5))
		default:
			return nil
		}
	}
}

// Return true if any instruction in an x86-64 IR list accesses `[rbp + disp]` below `limit`.
func xaBeX64IrUsesRbpBelowP(ir any, limit any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeX64InsRbpBelowP(alHead(ir), limit)) {
		return true
	} else {
		return xaBeX64IrUsesRbpBelowP(alTail(ir), limit)
	}
}

// Rewrite (or drop when 0) the prologue `sub rsp, old-sub` instruction before the first body block label.
func xaBeX64PatchPrologueSub(xs any, oldSub any, newSub any, seenPro any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(seenPro) && (op == 12) && (nth(1, ins) == 4) && (nth(2, ins) == oldSub)) {
			if (newSub > 0) {
				return xaRevPrepend(acc, alCons([]any{12, 4, newSub}, alTail(xs)))
			} else {
				return xaRevPrepend(acc, alTail(xs))
			}
		} else if (alTruthy(seenPro) && (op == 0)) {
			return xaRevPrepend(acc, xs)
		} else {
			return xaBeX64PatchPrologueSub(
				alTail(xs),
				oldSub,
				newSub,
				alOr(seenPro, func() any { return ((op == 1) && (nth(1, ins) == 5) && (nth(2, ins) == 4)) }),
				alCons(ins, acc),
			)
		}
	}
}

// Shrink a framed function's prologue `sub rsp` when scratch slots below `pos-after-prof` were never referenced.
func xaBeX64TrimFrame(irList any, fr any) any {
	posProf := xaBeX64FrPosAfterProf(fr)
	topUsed := xaBeX64FrTopUsed(fr)
	if (alTruthy(xaBeX64FrFramelessP(fr)) ||
		(xaBeX64FrAllocaBase(fr) < 0) ||
		(xaBeX64FrTier2OutBytes(fr) > 0) ||
		(posProf == nil) ||
		(topUsed == nil)) {
		return irList
	} else {
		oldRawSub := xaBeX64FrRawSub(fr)
		newTot := xaBeX64AlignUp(posProf, 16)
		newRawSub := alWrap((newTot - topUsed))
		if ((newRawSub >= 0) &&
			(newRawSub < oldRawSub) &&
			(!(alTruthy(xaBeX64IrUsesRbpBelowP(irList, alWrap((0 - posProf))))))) {
			return xaBeX64PatchPrologueSub(irList, oldRawSub, newRawSub, nil, nil)
		} else {
			return irList
		}
	}
}

// Build `(list cs-pairs cs-off-m cs-mask)` from `saved-raw-offs` (`((reg-name . off) ...)`).
func xaBeX64RcsBuildSaved(rawOffs any, pairs any, offM any, mask any) any {
	if (rawOffs == nil) {
		return []any{reverse(pairs), offM, mask}
	} else {
		p := alHead(rawOffs)
		gid := xaBeX64GprId(alHead(p))
		off := alTail(p)
		return xaBeX64RcsBuildSaved(
			alTail(rawOffs),
			alCons(alCons(gid, off), pairs),
			alPut(offM, off, gid),
			(mask | alWrap(alShl(1, gid))),
		)
	}
}

// Verify every reference to a saved-callee slot `[rbp+off]` is strictly its canonical save/restore and check for
// disqualifying instructions (`lea [rbp-...]`, `syscall`, `cpuid`, `xgetbv`, `jmp-r`); returns `(cons ok-p has-call-p)`.
func xaBeX64RcsCheck(xs any, csOffM any, hasCall any) any {
	if (xs == nil) {
		return alCons(true, hasCall)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 53, 60, 103, 104, 227, 228, 229, 230, 231, 232, 233, 234, 235, 236, 237:
			return alCons(nil, nil)
		case 9, 59:
			return xaBeX64RcsCheck(alTail(xs), csOffM, true)
		case 3:
			if ((nth(1, ins) == 5) && alHas(csOffM, nth(2, ins))) {
				if (nth(3, ins) == alGet(csOffM, nth(2, ins))) {
					return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
				} else {
					return alCons(nil, nil)
				}
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 2:
			if ((nth(2, ins) == 5) && alHas(csOffM, nth(3, ins))) {
				if (nth(1, ins) == alGet(csOffM, nth(3, ins))) {
					return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
				} else {
					return alCons(nil, nil)
				}
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 14, 148:
			if ((nth(2, ins) == 5) &&
				(func() any { if (op == 14) { return nth(3, ins) }; return nth(5, ins) }() < 0)) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 38, 135, 143, 245, 261:
			if ((nth(2, ins) == 5) && alHas(csOffM, nth(3, ins))) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 39, 136, 142, 144:
			if ((nth(1, ins) == 5) && alHas(csOffM, nth(2, ins))) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 40, 42, 44, 187, 196, 197, 120, 246, 247:
			if (nth(2, ins) == 5) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 41, 43, 45, 188, 190, 248, 72, 73, 74:
			if (nth(1, ins) == 5) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 210:
			if ((nth(2, ins) == 5) || (nth(3, ins) == 5)) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		case 211:
			if ((nth(1, ins) == 5) || (nth(2, ins) == 5)) {
				return alCons(nil, nil)
			} else {
				return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		default:
			return xaBeX64RcsCheck(alTail(xs), csOffM, hasCall)
		}
	}
}

// Strip canonical callee-saved saves/restores for slots in `off-m` from IR (used for interference analysis).
func xaBeX64RcsMaskSr(xs any, offM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 3) && (nth(1, ins) == 5) && alHas(offM, nth(2, ins))) ||
			((op == 2) && (nth(2, ins) == 5) && alHas(offM, nth(3, ins)))) {
			return xaBeX64RcsMaskSr(alTail(xs), offM, acc)
		} else {
			return xaBeX64RcsMaskSr(alTail(xs), offM, alCons(ins, acc))
		}
	}
}

// Return the 16-bit mask of GPRs written or implicitly clobbered by `ins` (65535 on unmodeled ops).
// Local jumps `(7|8 lbl)` with `lbl` in `lbl-to-bid` clobber nothing; external tailcalls clobber caller-saved regs.
func xaBeX64RcsDefMask(ins any, lblToBid any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 3, 5, 6, 10, 13, 17, 18, 20, 21, 22, 28, 263, 39, 41, 43, 45, 188, 190, 248, 51, 191, 71, 75, 186, 79, 81, 82, 83, 85, 86, 87, 88, 89, 90, 91, 92, 94, 95, 96, 97, 98, 99, 100, 101, 102, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 121, 122, 123, 124, 125, 126, 127, 128, 129, 130, 131, 133, 134, 136, 142, 144, 150, 151, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 171, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 196, 197, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 210, 211, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
		return 0
	case 7, 8:
		if ((!(lblToBid == nil)) && (!(alGet(lblToBid, nth(1, ins)) == nil))) {
			return 0
		} else {
			return 4039
		}
	case 9, 59:
		return 4039
	case 1, 2, 4, 11, 12, 14, 15, 16, 19, 23, 24, 25, 26, 27, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 40, 42, 44, 187, 245, 246, 247, 56, 61, 62, 69, 70, 77, 78, 189, 80, 84, 93, 120, 132, 135, 137, 183, 138, 207, 139, 141, 143, 148, 163, 261:
		return alWrap(alShl(1, nth(1, ins)))
	case 76, 140, 145:
		return alWrap(alShl(1, nth(2, ins)))
	case 72, 73:
		return alWrap(alShl(1, nth(3, ins)))
	case 74:
		return 1
	case 52:
		return 4
	case 54, 55:
		return 194
	case 243, 244:
		return 131
	case 57, 58, 67:
		return (2 | alWrap(alShl(1, nth(1, ins))))
	case 63, 64, 65, 66, 238, 68:
		return 5
	default:
		return 65535
	}
}

// Update interference bitmasks for every callee-saved GPR in `cs-list` at one instruction with `def-m`, `live`, `nlive`.
func xaBeX64RcsUpdInterf(csList any, defM any, live any, nlive any, interf any) any {
	if (csList == nil) {
		return interf
	} else {
		cs := alHead(alHead(csList))
		csb := alWrap(alShl(1, cs))
		touch := ((!((defM & csb) == 0)) || (!((live & csb) == 0)) || (!((nlive & csb) == 0)))
		return xaBeX64RcsUpdInterf(
			alTail(csList),
			defM,
			live,
			nlive,
			func() any {
				if alTruthy(touch) {
					cur := alGet(interf, cs)
					return alPut(interf, cs, (func() any { if (cur == nil) { return 0 }; return cur }() | ((defM | (live | nlive)) & 65535)))
				} else {
					return interf
				}
			}(),
		)
	}
}

// Walk one block's reversed instructions backward accumulating exact GPR interference for `cs-list`.
func xaBeX64RcsInterfBlk(revInsts any, live any, csList any, lblToBid any, liveInM any, callArityM any, retMask any, interf any) any {
	if (revInsts == nil) {
		return interf
	} else {
		ins := alHead(revInsts)
		rem := alTail(revInsts)
		if ((alHead(ins) == 141) &&
			pairp(rem) &&
			(alHead(alHead(rem)) == 140) &&
			(nth(2, alHead(rem)) == nth(1, ins))) {
			r := nth(1, ins)
			db := alWrap(alShl(1, r))
			nlive := ((live & (131071 ^ db)) | 65536)
			i1 := xaBeX64RcsUpdInterf(csList, db, live, nlive, interf)
			return xaBeX64RcsInterfBlk(alTail(rem), nlive, csList, lblToBid, liveInM, callArityM, retMask, i1)
		} else {
			nlive := xaBeX64LvStep(ins, live, lblToBid, liveInM, callArityM, retMask)
			defM := xaBeX64RcsDefMask(ins, lblToBid)
			i1 := xaBeX64RcsUpdInterf(csList, defM, live, nlive, interf)
			return xaBeX64RcsInterfBlk(rem, nlive, csList, lblToBid, liveInM, callArityM, retMask, i1)
		}
	}
}

// Accumulate exact GPR interference across all blocks `0..nb-1`.
func xaBeX64RcsInterfBlks(blks any, i any, nb any, csList any, lblToBid any, liveInM any, callArityM any, retMask any, interf any) any {
	if (i >= nb) {
		return interf
	} else {
		blk := alVecRef(blks, i)
		ftP := alAt(blk, 3)
		ftRaw := func() any { if (alTruthy(ftP) && (alWrap((i + 1)) < nb)) { return xaBeX64LvGet(liveInM, alWrap((i + 1))) }; return nil }()
		liveOut := func() any { if (ftRaw == nil) { return 0 }; return ftRaw }()
		i1 := xaBeX64RcsInterfBlk(
			alAt(blk, 2),
			liveOut,
			csList,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
			interf,
		)
		return xaBeX64RcsInterfBlks(
			blks,
			alWrap((i + 1)),
			nb,
			csList,
			lblToBid,
			liveInM,
			callArityM,
			retMask,
			i1,
		)
	}
}

// Greedily assign free caller-saved GPRs from `(10 0 1 2 6 7 8 9)` to non-interfering callee-saved GPRs in `cs-list`.
func xaBeX64RcsAssign(csList any, interf any, usedT any, remapM any, dropOffM any) any {
	if (csList == nil) {
		return alCons(remapM, dropOffM)
	} else {
		p := alHead(csList)
		cs := alHead(p)
		off := alTail(p)
		im0 := alGet(interf, cs)
		im := (func() any { if (im0 == nil) { return 0 }; return im0 }() | usedT)
		tReg := xaBeX64LvPickFreeSc(-1, im, []any{10, 0, 1, 2, 6, 7, 8, 9})
		if (tReg < 0) {
			return xaBeX64RcsAssign(alTail(csList), interf, usedT, remapM, dropOffM)
		} else {
			return xaBeX64RcsAssign(
				alTail(csList),
				interf,
				(usedT | alWrap(alShl(1, tReg))),
				alPut(remapM, cs, tReg),
				alPut(dropOffM, off, cs),
			)
		}
	}
}

// Lookup remapped GPR id for `r` in `remap-m`, returning `r` when unmapped.
func xaBeX64RcsR(r any, remapM any) any {
	h := alGet(remapM, r)
	if (h == nil) {
		return r
	} else {
		return h
	}
}

// Substitute all GPR operands of `ins` according to `remap-m` (returns `'drop` on self-move `(1 r r)`).
func xaBeX64RcsSubstIns(ins any, remapM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 9, 20, 21, 46, 47, 48, 49, 50, 51, 191, 52, 53, 54, 55, 243, 244, 68, 75, 186, 82, 83, 85, 86, 87, 88, 89, 90, 91, 94, 99, 100, 101, 102, 103, 104, 105, 108, 109, 110, 112, 113, 116, 117, 118, 119, 123, 124, 125, 129, 130, 131, 133, 150, 152, 153, 154, 155, 156, 157, 158, 159, 160, 161, 162, 164, 165, 166, 167, 168, 169, 170, 172, 173, 174, 175, 176, 179, 180, 181, 184, 185, 192, 193, 194, 195, 198, 199, 200, 201, 202, 203, 204, 205, 206, 208, 209, 212, 213, 214, 215, 216, 217, 218, 219, 220, 221, 222, 223, 224, 225, 226, 262, 264, 265:
		return ins
	case 1:
		d := xaBeX64RcsR(nth(1, ins), remapM)
		s := xaBeX64RcsR(nth(2, ins), remapM)
		if (d == s) {
			return alSym("drop")
		} else {
			return []any{1, d, s}
		}
	case 18, 19, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 238, 67, 138, 207, 141:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM)}
	case 4, 10, 11, 12, 13, 15, 16, 31, 32, 33, 34, 35, 36, 70, 80, 84, 93, 132, 137, 183:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM), nth(2, ins)}
	case 17, 71, 79, 92:
		return []any{op, nth(1, ins), xaBeX64RcsR(nth(2, ins), remapM)}
	case 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 189, 139, 163:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM), xaBeX64RcsR(nth(2, ins), remapM)}
	case 2, 14, 38, 77, 135, 143, 245, 261:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM), xaBeX64RcsR(nth(2, ins), remapM), nth(3, ins)}
	case 3, 39, 72, 73, 74, 136, 144:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM), nth(2, ins), xaBeX64RcsR(nth(3, ins), remapM)}
	case 142:
		return []any{142, xaBeX64RcsR(nth(1, ins), remapM), nth(2, ins), nth(3, ins)}
	case 76:
		return []any{76, nth(1, ins), xaBeX64RcsR(nth(2, ins), remapM), xaBeX64RcsR(nth(3, ins), remapM)}
	case 140:
		return []any{140, nth(1, ins), xaBeX64RcsR(nth(2, ins), remapM)}
	case 145:
		return []any{145, nth(1, ins), xaBeX64RcsR(nth(2, ins), remapM), xaBeX64RcsR(nth(3, ins), remapM)}
	case 148:
		return []any{
			148,
			xaBeX64RcsR(nth(1, ins), remapM),
			xaBeX64RcsR(nth(2, ins), remapM),
			xaBeX64RcsR(nth(3, ins), remapM),
			nth(4, ins),
			nth(5, ins),
		}
	case 40, 42, 44, 187, 120, 246, 247:
		t4 := alTail(alTail(alTail(alTail(ins))))
		if pairp(t4) {
			return []any{
				op,
				xaBeX64RcsR(nth(1, ins), remapM),
				xaBeX64RcsR(nth(2, ins), remapM),
				xaBeX64RcsR(nth(3, ins), remapM),
				alHead(t4),
			}
		} else {
			return []any{
				op,
				xaBeX64RcsR(nth(1, ins), remapM),
				xaBeX64RcsR(nth(2, ins), remapM),
				xaBeX64RcsR(nth(3, ins), remapM),
			}
		}
	case 41, 43, 45, 188, 248:
		t4 := alTail(alTail(alTail(alTail(ins))))
		if pairp(t4) {
			return []any{
				op,
				xaBeX64RcsR(nth(1, ins), remapM),
				xaBeX64RcsR(nth(2, ins), remapM),
				xaBeX64RcsR(nth(3, ins), remapM),
				alHead(t4),
			}
		} else {
			return []any{
				op,
				xaBeX64RcsR(nth(1, ins), remapM),
				xaBeX64RcsR(nth(2, ins), remapM),
				xaBeX64RcsR(nth(3, ins), remapM),
			}
		}
	case 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 171:
		return []any{op, nth(1, ins), xaBeX64RcsR(nth(2, ins), remapM), nth(3, ins)}
	case 196, 197:
		return []any{
			op,
			nth(1, ins),
			xaBeX64RcsR(nth(2, ins), remapM),
			xaBeX64RcsR(nth(3, ins), remapM),
			nth(4, ins),
			nth(5, ins),
		}
	case 210:
		return []any{
			op,
			nth(1, ins),
			xaBeX64RcsR(nth(2, ins), remapM),
			xaBeX64RcsR(nth(3, ins), remapM),
			nth(4, ins),
			nth(5, ins),
			nth(6, ins),
		}
	case 211:
		return []any{
			op,
			xaBeX64RcsR(nth(1, ins), remapM),
			xaBeX64RcsR(nth(2, ins), remapM),
			nth(3, ins),
			nth(4, ins),
			nth(5, ins),
			nth(6, ins),
		}
	case 96, 98, 107, 115, 122, 128, 151:
		return []any{op, xaBeX64RcsR(nth(1, ins), remapM), nth(2, ins), nth(3, ins)}
	case 190:
		return []any{
			190,
			xaBeX64RcsR(nth(1, ins), remapM),
			xaBeX64RcsR(nth(2, ins), remapM),
			xaBeX64RcsR(nth(3, ins), remapM),
			nth(4, ins),
			nth(5, ins),
		}
	default:
		return ins
	}
}

// Rewrite IR applying `remap-m` and dropping saves/restores for slots in `drop-off-m`.
func xaBeX64RcsRewrite(xs any, remapM any, dropOffM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (((op == 3) && (nth(1, ins) == 5) && alHas(dropOffM, nth(2, ins))) ||
			((op == 2) && (nth(2, ins) == 5) && alHas(dropOffM, nth(3, ins)))) {
			return xaBeX64RcsRewrite(alTail(xs), remapM, dropOffM, acc)
		} else {
			rw := xaBeX64RcsSubstIns(ins, remapM)
			return xaBeX64RcsRewrite(
				alTail(xs),
				remapM,
				dropOffM,
				func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
			)
		}
	}
}

// Check whether an uncounted leaf IR list uses `rbp` (5) or `rsp` (4) ONLY in canonical frame setup/teardown
// and the entry stack guard `(22 4 11)`.
func xaBeX64RcsCanStripFrameP(xs any, seenPro any) any {
	if (xs == nil) {
		return seenPro
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((!alTruthy(seenPro)) && alTruthy(xaBeX64Tier2InP(xs))) {
			return nil
		} else if alEqual(ins, []any{22, 4, 11}) {
			return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
		} else if ((!alTruthy(seenPro)) &&
			alEqual(ins, []any{18, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{1, 5, 4}) &&
			pairp(alTail(alTail(xs))) &&
			alEqual(nth(2, xs), []any{20, 0})) {
			after3 := alTail(alTail(alTail(xs)))
			if (pairp(after3) && (alHead(alHead(after3)) == 12) && (nth(1, alHead(after3)) == 4)) {
				return xaBeX64RcsCanStripFrameP(alTail(after3), true)
			} else {
				return xaBeX64RcsCanStripFrameP(after3, true)
			}
		} else if (alTruthy(seenPro) &&
			alEqual(ins, []any{1, 4, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{19, 5})) {
			return xaBeX64RcsCanStripFrameP(alTail(alTail(xs)), true)
		} else {
			u := xaBeX64LvScRwMask(ins, 0)
			if ((op == 0) ||
				(op == 5) ||
				(op == 6) ||
				(op == 7) ||
				(op == 8) ||
				(op == 21) ||
				(op == 51) ||
				(op == 191) ||
				(op == 52) ||
				(op == 54) ||
				(op == 55) ||
				(op == 243) ||
				(op == 244) ||
				(op == 68) ||
				(op == 75) ||
				(op == 186) ||
				(op == 82) ||
				(op == 83) ||
				(op == 85) ||
				(op == 86) ||
				(op == 87) ||
				(op == 88) ||
				(op == 89) ||
				(op == 90) ||
				(op == 91) ||
				(op == 94) ||
				(op == 99) ||
				(op == 100) ||
				(op == 101) ||
				(op == 102) ||
				(op == 116) ||
				(op == 117) ||
				(op == 118) ||
				(op == 119) ||
				(op == 152) ||
				(op == 168) ||
				(op == 179) ||
				(op == 180) ||
				(op == 181) ||
				(op == 184) ||
				(op == 185) ||
				(op == 192) ||
				(op == 193) ||
				(op == 194) ||
				(op == 195) ||
				((op >= 198) && (op <= 206)) ||
				(op == 208) ||
				(op == 209) ||
				((op >= 212) && (op <= 226)) ||
				(op == 262) ||
				(op == 264) ||
				(op == 265)) {
				return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
			} else if ((op == 57) ||
				(op == 58) ||
				(op == 63) ||
				(op == 64) ||
				(op == 65) ||
				(op == 66) ||
				(op == 238) ||
				(op == 67) ||
				(op == 80) ||
				(op == 84) ||
				(op == 93) ||
				(op == 96) ||
				(op == 98) ||
				(op == 115) ||
				(op == 137) ||
				(op == 183) ||
				(op == 138) ||
				(op == 207) ||
				(op == 151)) {
				if ((nth(1, ins) == 4) || (nth(1, ins) == 5)) {
					return nil
				} else {
					return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
				}
			} else if ((op == 79) || (op == 81) || (op == 92) || (op == 95) || (op == 97) || (op == 114)) {
				if ((nth(2, ins) == 4) || (nth(2, ins) == 5)) {
					return nil
				} else {
					return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
				}
			} else if ((op == 69) || (op == 78) || (op == 189) || (op == 139)) {
				if ((nth(1, ins) == 4) || (nth(1, ins) == 5) || (nth(2, ins) == 4) || (nth(2, ins) == 5)) {
					return nil
				} else {
					return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
				}
			} else if ((u >= 0) && ((u & 48) == 0)) {
				return xaBeX64RcsCanStripFrameP(alTail(xs), seenPro)
			} else {
				return nil
			}
		}
	}
}

// Strip canonical uncounted frame setup `(18 5) (1 5 4) (20 0) [(12 4 N)]` and epilogues `(1 4 5) (19 5)`.
func xaBeX64RcsStripFrame(xs any, seenPro any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((!alTruthy(seenPro)) &&
			alEqual(ins, []any{18, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{1, 5, 4}) &&
			pairp(alTail(alTail(xs))) &&
			alEqual(nth(2, xs), []any{20, 0})) {
			after3 := alTail(alTail(alTail(xs)))
			if (pairp(after3) && (alHead(alHead(after3)) == 12) && (nth(1, alHead(after3)) == 4)) {
				return xaBeX64RcsStripFrame(alTail(after3), true, acc)
			} else {
				return xaBeX64RcsStripFrame(after3, true, acc)
			}
		} else if (alTruthy(seenPro) &&
			alEqual(ins, []any{1, 4, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{19, 5})) {
			return xaBeX64RcsStripFrame(alTail(alTail(xs)), true, acc)
		} else {
			return xaBeX64RcsStripFrame(alTail(xs), seenPro, alCons(ins, acc))
		}
	}
}

// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (65535).
func xaBeX64RcsBanEntryLive(csList any, entryIn any, interf any) any {
	if (csList == nil) {
		return interf
	} else {
		cs := alHead(alHead(csList))
		return xaBeX64RcsBanEntryLive(
			alTail(csList),
			entryIn,
			func() any { if (!((entryIn & alWrap(alShl(1, cs))) == 0)) { return alPut(interf, cs, 65535) }; return interf }(),
		)
	}
}

// Filter `saved-raw-offs` down to entries whose save slot was not dropped by `drop-off-m`.
// local
func xaBeX64RcsKeptRawOffs(pairs any, dropOffM any, acc any) any {
	if (pairs == nil) {
		return reverse(acc)
	} else {
		p := alHead(pairs)
		return xaBeX64RcsKeptRawOffs(
			alTail(pairs),
			dropOffM,
			func() any { if alHas(dropOffM, alTail(p)) { return acc }; return alCons(p, acc) }(),
		)
	}
}

// Replace the uncounted prologue's `(20 old-hdr)` immediately after `(18 5) (1 5 4)` with `(20 new-hdr)`.
// local
func xaBeX64RcsPatchHdr(xs any, oldHdr any, newHdr any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (alEqual(alHead(xs), []any{18, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{1, 5, 4}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{20, oldHdr})) {
		return xaRevPrepend(
			alCons([]any{20, newHdr}, alCons([]any{1, 5, 4}, alCons([]any{18, 5}, acc))),
			alTail(alTail(alTail(xs))),
		)
	} else {
		return xaBeX64RcsPatchHdr(alTail(xs), oldHdr, newHdr, alCons(alHead(xs), acc))
	}
}

// Post-liveness callee-saved register remapper for uncounted framed functions: uses exact 17-bit interference (with
// explicit `mv-ret-p` keeping `rdx`/`rcx`/`r8` live at `ret` for `raw-mv` and multi-return `no-tc` functions) to remap
// callee-saved GPRs into free caller-saved GPRs, drops their saves/restores (updating any no-heap-regs header tag),
// and recovers a 100% frameless leaf whenever all callee-saved regs, calls, and frame accesses vanish.
func xaBeX64RemapCalleeSavedEx(ir0 any, fr any, cloSelfVids any, hasFpGetP any, callArityM any, mvRetP any) any {
	if ((ir0 == nil) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		alTruthy(xaBeX64FrCountedP(fr)) ||
		(!(xaBeX64FrProfFid(fr) == nil)) ||
		alTruthy(xaBeX64FrHasSimd(fr)) ||
		(xaBeX64FrAllocaBase(fr) < 0) ||
		alTruthy(hasFpGetP)) {
		return ir0
	} else if (xaBeX64FrSavedRawOffs(fr) == nil) {
		ir := xaBeX64TcOvfLeafFwd(ir0)
		if alTruthy(xaBeX64RcsCanStripFrameP(ir, nil)) {
			return xaBeX64RcsStripFrame(ir, nil, nil)
		} else {
			return ir
		}
	} else {
		ir := xaBeX64TcOvfLeafFwd(ir0)
		sraw := xaBeX64FrSavedRawOffs(fr)
		sb := xaBeX64RcsBuildSaved(sraw, nil, map[any]any{}, 0)
		csList := nth(0, sb)
		csOffM := nth(1, sb)
		csMask := nth(2, sb)
		chk := xaBeX64RcsCheck(ir, csOffM, nil)
		if (!alTruthy(alHead(chk))) {
			return ir
		} else {
			hasCall := alTail(chk)
			irM := xaBeX64RcsMaskSr(ir, csOffM, nil)
			sp := xaBeX64LvSplit(irM, nil, nil, 0, nil, nil, nil, mvRetP, nil, map[any]any{})
			blksRaw := nth(0, sp)
			lblToBid := nth(1, sp)
			retMask := (func() any { if alTruthy(nth(2, sp)) { return 61759 }; return 61497 }() & (131071 ^ csMask))
			if (blksRaw == nil) {
				return ir
			} else {
				blks := xaBeX64LvPrepBlks(blksRaw, lblToBid, callArityM, retMask, nil)
				nb := alLen(blks)
				liveInM := xaBeX64LvSolve(blks, nb)
				if (liveInM == nil) {
					return ir
				} else {
					entryIn0 := xaBeX64LvGet(liveInM, 0)
					entryIn := (func() any { if (entryIn0 == nil) { return 0 }; return entryIn0 }() | func() any { if pairp(cloSelfVids) { return 1024 }; return 0 }())
					initInterf := xaBeX64RcsBanEntryLive(csList, entryIn, map[any]any{})
					i0 := xaBeX64RcsInterfBlks(blks, 0, nb, csList, lblToBid, liveInM, callArityM, retMask, initInterf)
					asgn := xaBeX64RcsAssign(
						csList,
						i0,
						func() any { if pairp(cloSelfVids) { return 1024 }; return 0 }(),
						map[any]any{},
						map[any]any{},
					)
					remapM := alHead(asgn)
					dropOffM := alTail(asgn)
					if (alLen(remapM) == 0) {
						return ir
					} else {
						irRw0 := xaBeX64RcsRewrite(ir, remapM, dropOffM, nil)
						oldHdr := xaBeX64NhrHdrTag(sraw)
						newHdr := func() any { if (oldHdr == 0) { return 0 }; return xaBeX64NhrHdrTag(xaBeX64RcsKeptRawOffs(sraw, dropOffM, nil)) }()
						irRw := func() any { if (oldHdr == newHdr) { return irRw0 }; return xaBeX64RcsPatchHdr(irRw0, oldHdr, newHdr, nil) }()
						if ((!alTruthy(hasCall)) &&
							(alLen(dropOffM) == xaListLen(csList)) &&
							alTruthy(xaBeX64RcsCanStripFrameP(irRw, nil))) {
							return xaBeX64RcsStripFrame(irRw, nil, nil)
						} else {
							return irRw
						}
					}
				}
			}
		}
	}
}

// Backwards-compatible 5-argument callee-saved remapper entry point (`mv-ret-p` inferred from TC ops only).
func xaBeX64RemapCalleeSaved(ir any, fr any, cloSelfVids any, hasFpGetP any, callArityM any) any {
	return xaBeX64RemapCalleeSavedEx(ir, fr, cloSelfVids, hasFpGetP, callArityM, nil)
}

// Return `(cons rmask wmask)` of GPRs read/written by a pure/load/cmp instruction allowed in shrink-wrap hoisted
// prefixes or clean early-exit bodies, or nil on disallowed ops (calls, stores, push/pop, branches, or unmodeled ops).
func xaBeX64SwPureInfo(ins any, allowGsiP any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 1:
		return alCons(alWrap(alShl(1, nth(2, ins))), alWrap(alShl(1, nth(1, ins))))
	case 4, 15, 16, 70:
		return alCons(0, alWrap(alShl(1, nth(1, ins))))
	case 10, 13:
		return alCons(alWrap(alShl(1, nth(1, ins))), 0)
	case 22, 28, 263:
		return alCons((alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins)))), 0)
	case 11, 12, 31, 32, 33, 34, 35, 36, 61, 62, 137, 183, 138, 207, 141:
		b := alWrap(alShl(1, nth(1, ins)))
		return alCons(b, b)
	case 23, 24, 25, 26, 37:
		db := alWrap(alShl(1, nth(1, ins)))
		return alCons((db | alWrap(alShl(1, nth(2, ins)))), db)
	case 27, 163:
		d := nth(1, ins)
		s := nth(2, ins)
		if (d == s) {
			return alCons(0, alWrap(alShl(1, d)))
		} else {
			return alCons((alWrap(alShl(1, d)) | alWrap(alShl(1, s))), alWrap(alShl(1, d)))
		}
	case 56, 69, 77, 78, 189, 139:
		return alCons(alWrap(alShl(1, nth(2, ins))), alWrap(alShl(1, nth(1, ins))))
	case 2, 14, 38, 135, 143, 245, 261:
		return alCons(alWrap(alShl(1, nth(2, ins))), alWrap(alShl(1, nth(1, ins))))
	case 40, 42, 44, 187, 120, 148, 246, 247:
		return alCons((alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))), alWrap(alShl(1, nth(1, ins))))
	case 76:
		db := alWrap(alShl(1, nth(2, ins)))
		return alCons((db | alWrap(alShl(1, nth(3, ins)))), db)
	case 140:
		b := alWrap(alShl(1, nth(2, ins)))
		return alCons(b, b)
	case 145:
		return alCons(alWrap(alShl(1, nth(3, ins))), alWrap(alShl(1, nth(2, ins))))
	case 150:
		if alTruthy(allowGsiP) {
			return alCons(0, 0)
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Return the bitmask of GPRs read or written by a pure/load/cmp instruction allowed in shrink-wrap hoisted prefixes
// or clean early-exit bodies (returns -1 on disallowed ops such as calls, stores, push/pop, or branches).
func xaBeX64SwPureRw(ins any, allowGsiP any) any {
	pi := xaBeX64SwPureInfo(ins, allowGsiP)
	if (pi == nil) {
		return -1
	} else {
		return (alHead(pi) | alTail(pi))
	}
}

// True when `r` is a callee-saved GPR (`rbx`=3, `r12`=12, `r13`=13, `r14`=14, `r15`=15) eligible for entry-copy sinking.
func xaBeX64SwCsRegP(r any) any {
	return ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15))
}

// True when `r` is a caller-saved GPR (`rax,rcx,rdx,rsi,rdi,r8,r9,r10`, never `rsp`/`rbp`/`r11`/`r12`/`r13`) safe as
// a sunk entry-copy source (none has low 3 bits == 4, so SIB substitution is always legal).
func xaBeX64SwCallerSrcP(r any) any {
	return ((r == 0) || (r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9) || (r == 10))
}

// Verify every callee-saved GPR in `{3, 12, 13, 14, 15}` read by `rmask` has an active entry copy in `cs-copy-m`.
func xaBeX64SwCsReadsOkP(rmask any, csCopyM any) any {
	return ((((rmask & 8) == 0) || alHas(csCopyM, 3)) &&
		(((rmask & 4096) == 0) || alHas(csCopyM, 12)) &&
		(((rmask & 8192) == 0) || alHas(csCopyM, 13)) &&
		(((rmask & 16384) == 0) || alHas(csCopyM, 14)) &&
		(((rmask & 32768) == 0) || alHas(csCopyM, 15)))
}

// Verify no callee-saved GPR read by `rmask` maps via `cs-copy-m` to a source register already overwritten in `written`.
func xaBeX64SwCsSrcsUnclobP(rmask any, csCopyM any, written any) any {
	return ((((rmask & 8) == 0) || ((written & alWrap(alShl(1, alGet(csCopyM, 3)))) == 0)) &&
		(((rmask & 4096) == 0) || ((written & alWrap(alShl(1, alGet(csCopyM, 12)))) == 0)) &&
		(((rmask & 8192) == 0) || ((written & alWrap(alShl(1, alGet(csCopyM, 13)))) == 0)) &&
		(((rmask & 16384) == 0) || ((written & alWrap(alShl(1, alGet(csCopyM, 14)))) == 0)) &&
		(((rmask & 32768) == 0) || ((written & alWrap(alShl(1, alGet(csCopyM, 15)))) == 0)))
}

// Forward-substitute `cs-copy-m` into a straight-line pure body, checking `forbid-wm` and source clobbers;
// returns `(list t rewritten-body written-mask)` or `(list nil nil 0)`.
func xaBeX64SwSubstBody(body any, csCopyM any, written any, forbidWm any, allowGsiP any, acc any) any {
	if (body == nil) {
		return []any{true, reverse(acc), written}
	} else {
		ins := alHead(body)
		pi := xaBeX64SwPureInfo(ins, allowGsiP)
		if (pi == nil) {
			return []any{nil, nil, 0}
		} else {
			rm := alHead(pi)
			wm := alTail(pi)
			if ((!((rm & 48) == 0)) ||
				(!((wm & forbidWm) == 0)) ||
				(!(alTruthy(xaBeX64SwCsReadsOkP(rm, csCopyM)))) ||
				(!(alTruthy(xaBeX64SwCsSrcsUnclobP(rm, csCopyM, written))))) {
				return []any{nil, nil, 0}
			} else {
				rw := func() any { if (alLen(csCopyM) == 0) { return ins }; return xaBeX64RcsSubstIns(ins, csCopyM) }()
				if alEq(rw, alSym("drop")) {
					return xaBeX64SwSubstBody(alTail(body), csCopyM, written, forbidWm, allowGsiP, acc)
				} else {
					return xaBeX64SwSubstBody(alTail(body), csCopyM, (written | wm), forbidWm, allowGsiP, alCons(rw, acc))
				}
			}
		}
	}
}

// Index the first occurrence of each local label for split-exit checks. IR tails are shared, not copied.
// local
func xaBeX64SwLocalTails(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins)))) {
			lbl := nth(1, ins)
			return xaBeX64SwLocalTails(
				alTail(xs),
				func() any { if alHas(m, lbl) { return m }; return alPut(m, lbl, alTail(xs)) }(),
			)
		} else {
			return xaBeX64SwLocalTails(alTail(xs), m)
		}
	}
}

// Split a framed function IR into `(list pre-pro pro-rev rest spill-reg-mask)` for early-exit shrink-wrapping,
// absorbing up to 2 initial entry-param spills `(3 5 off caller-reg)` right after the prologue; returns nil on mismatch.
func xaBeX64SwSplitPro(xs any, phase any, preAcc any, proAcc any, nsp any, spillM any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := phase
		switch __xar_case_k {
		case 0:
			if ((op == 0) ||
				alEqual(ins, []any{70, 11, 504}) ||
				alEqual(ins, []any{22, 4, 11}) ||
				alEqual(ins, []any{5, "be", "rt_sb_stack_err"})) {
				return xaBeX64SwSplitPro(alTail(xs), 0, alCons(ins, preAcc), proAcc, nsp, spillM)
			} else if alEqual(ins, []any{18, 5}) {
				return xaBeX64SwSplitPro(alTail(xs), 1, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else {
				return nil
			}
		case 1:
			if alEqual(ins, []any{1, 5, 4}) {
				return xaBeX64SwSplitPro(alTail(xs), 2, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else {
				return nil
			}
		case 2:
			if ((op == 20) && numberp(nth(1, ins))) {
				return xaBeX64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else {
				return nil
			}
		case 3:
			if (((op == 18) &&
					alTruthy(func() any {
						r := nth(1, ins)
						return ((r == 3) || (r == 14) || (r == 15))
					}())) ||
				alEqual(ins, []any{20, 7})) {
				return xaBeX64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else if ((op == 12) && (nth(1, ins) == 4)) {
				return xaBeX64SwSplitPro(alTail(xs), 4, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else {
				return xaBeX64SwSplitPro(xs, 4, preAcc, proAcc, nsp, spillM)
			}
		case 4:
			if ((op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < -8) &&
				alTruthy(xaBeX64SwCsRegP(nth(3, ins)))) {
				return xaBeX64SwSplitPro(alTail(xs), 4, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && alEqual(nth(3, ins), 7)) {
				return xaBeX64SwSplitPro(alTail(xs), 4, preAcc, alCons(ins, proAcc), nsp, spillM)
			} else {
				return xaBeX64SwSplitPro(xs, 5, preAcc, proAcc, nsp, spillM)
			}
		case 5:
			if ((nsp < 2) &&
				(op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < -8) &&
				alTruthy(func() any {
					r := nth(3, ins)
					return ((r == 0) || (r == 1) || (r == 2) || (r == 6) || (r == 7) || (r == 8) || (r == 9))
				}())) {
				return xaBeX64SwSplitPro(
					alTail(xs),
					5,
					preAcc,
					alCons(ins, proAcc),
					alWrap((nsp + 1)),
					(spillM | alWrap(alShl(1, nth(3, ins)))),
				)
			} else {
				return []any{reverse(preAcc), reverse(proAcc), xs, spillM}
			}
		default:
			return nil
		}
	}
}

// Parse a clean epilogue tail `[0..5 callee restores]; (1 4 5); (19 5); (21) | (7 ext-lbl)`, returning the terminator or nil.
func xaBeX64SwParseEpi(xs any, nrest any) any {
	if (xs == nil) {
		return nil
	} else if ((nrest < 5) &&
		(alHead(alHead(xs)) == 2) &&
		(nth(2, alHead(xs)) == 5) &&
		(nth(3, alHead(xs)) < 0) &&
		alTruthy(xaBeX64SwCsRegP(nth(1, alHead(xs))))) {
		return xaBeX64SwParseEpi(alTail(xs), alWrap((nrest + 1)))
	} else if (alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{19, 5}) &&
		pairp(alTail(alTail(xs)))) {
		tm := nth(2, xs)
		top := alHead(tm)
		if (top == 21) {
			return tm
		} else if ((top == 7) && (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, tm)))))) {
			return tm
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Parse a clean early-exit block body (0..6 pure ops + clean epilogue), returning `(cons body term)` or nil.
// When `allow-empty-tail-p` is nil, reject empty-body external tailcalls `(7 ext)` so downstream `xa-peep-opt`
// never threads `(5 cc L); L: (7 ext)` into a cross-function `jcc` disallowed by `alien-ir-verify`.
func xaBeX64SwParseExitBody(xs any, k any, acc any, allowEmptyTailP any) any {
	epi := xaBeX64SwParseEpi(xs, 0)
	if (!(epi == nil)) {
		if ((acc == nil) && (alHead(epi) == 7) && (!alTruthy(allowEmptyTailP))) {
			return nil
		} else {
			return alCons(reverse(acc), epi)
		}
	} else if ((xs == nil) || (k >= 6)) {
		return nil
	} else {
		ins := alHead(xs)
		rw := xaBeX64SwPureRw(ins, true)
		dm := xaBeX64RcsDefMask(ins, nil)
		if ((rw >= 0) && ((rw & 48) == 0) && ((dm & 61496) == 0)) {
			return xaBeX64SwParseExitBody(alTail(xs), alWrap((k + 1)), alCons(ins, acc), allowEmptyTailP)
		} else {
			return nil
		}
	}
}

// Parse the bounded 1-hop split shape before looking up its continuation. The caller still checks incoming RFLAGS.
// Returns `(list 'split chk-body cc2 L_framed eb)` or nil.
func xaBeX64SwParseSplitExit(xs any, k any, acc any, allowEmptyTailP any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 5) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) {
			eb := xaBeX64SwParseExitBody(alTail(xs), 0, nil, allowEmptyTailP)
			if (eb == nil) {
				return nil
			} else {
				return []any{alSym("split"), reverse(acc), nth(1, ins), nth(2, ins), eb}
			}
		} else if (k >= 3) {
			return nil
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) && ((alHead(pi) & 48) == 0) && ((alTail(pi) & 61496) == 0)) {
				return xaBeX64SwParseSplitExit(alTail(xs), alWrap((k + 1)), alCons(ins, acc), allowEmptyTailP)
			} else {
				return nil
			}
		}
	}
}

// Collect candidate local `jcc` target labels reachable in the pure straight-line entry prefix (sinking entry copies
// `mov cs, caller` into `cs-copy-m`), as a fast O(1) filter before scanning exit blocks.
func xaBeX64SwPrefixCands(xs any, csCopyM any, forbidWm any, written any, candM any) any {
	if (xs == nil) {
		return candM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 5) {
			tgt := nth(2, ins)
			if alTruthy(xaBeX64PeepLocalLblP(tgt)) {
				return xaBeX64SwPrefixCands(
					alTail(xs),
					csCopyM,
					forbidWm,
					written,
					alPut(func() any { if (candM == nil) { return map[any]any{} }; return candM }(), tgt, true),
				)
			} else {
				return candM
			}
		} else if ((op == 1) &&
			alTruthy(xaBeX64SwCsRegP(nth(1, ins))) &&
			alTruthy(xaBeX64SwCallerSrcP(nth(2, ins))) &&
			(!(alHas(csCopyM, nth(1, ins)))) &&
			((written & alWrap(alShl(1, nth(2, ins)))) == 0)) {
			return xaBeX64SwPrefixCands(
				alTail(xs),
				alPut(csCopyM, nth(1, ins), nth(2, ins)),
				(forbidWm | alWrap(alShl(1, nth(2, ins)))),
				written,
				candM,
			)
		} else if ((op == 3) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) < -8) &&
			alTruthy(xaBeX64SwCallerSrcP(nth(3, ins))) &&
			((written & alWrap(alShl(1, nth(3, ins)))) == 0)) {
			return xaBeX64SwPrefixCands(
				alTail(xs),
				csCopyM,
				(forbidWm | alWrap(alShl(1, nth(3, ins)))),
				written,
				candM,
			)
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) &&
				((alHead(pi) & 48) == 0) &&
				((alTail(pi) & forbidWm) == 0) &&
				alTruthy(xaBeX64SwCsReadsOkP(alHead(pi), csCopyM))) {
				return xaBeX64SwPrefixCands(alTail(xs), csCopyM, forbidWm, (written | alTail(pi)), candM)
			} else {
				return candM
			}
		}
	}
}

// True when `xs` is a cold straight-line noreturn trap body ending in `(9 noreturn-rt) (75)` within `k` ops
// and `r11` is dead on entry (never read before overwritten, so `.Lswp_` stack-guard writes to `r11` are safe).
func xaBeX64SwTrapBodyP(xs any, k any, r11DefP any) any {
	if ((xs == nil) || (k < 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 9) {
			return alAnd(
				xaBeX64GcdNoreturnLblP(nth(1, ins)),
				func() any {
					return (pairp(alTail(xs)) && alEqual(alHead(alTail(xs)), []any{75}))
				},
			)
		} else if ((op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 18) ||
			(op == 19) ||
			(op == 20) ||
			(op == 21) ||
			(op == 53) ||
			(op == 59) ||
			(op == 60)) {
			return nil
		} else if alTruthy(r11DefP) {
			return xaBeX64SwTrapBodyP(alTail(xs), alWrap((k - 1)), true)
		} else if ((((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == 11)) ||
			(((op == 1) ||
					(op == 2) ||
					(op == 14) ||
					(op == 38) ||
					(op == 135) ||
					(op == 143) ||
					(op == 245) ||
					(op == 261)) &&
				(nth(1, ins) == 11) &&
				(!(nth(2, ins) == 11))) ||
			((op == 163) && (nth(1, ins) == 11) && (nth(2, ins) == 11))) {
			return xaBeX64SwTrapBodyP(alTail(xs), alWrap((k - 1)), true)
		} else {
			gm := xaBeX64CcwInsGprMask(ins)
			if ((gm >= 0) && ((gm & 2048) == 0)) {
				return xaBeX64SwTrapBodyP(alTail(xs), alWrap((k - 1)), nil)
			} else {
				return nil
			}
		}
	}
}

// Collect clean direct, 1-hop split, or cold noreturn trap targets for prefix shrink-wrapping (SysV-only caller).
func xaBeX64SwCollectExits(xs any, fullRest any, candM any, allowEmptyTailP any, allowSplitP any, forbidM any, win64P any, tails any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 0) && alHas(candM, nth(1, ins))) {
			eb := xaBeX64SwParseExitBody(alTail(xs), 0, nil, allowEmptyTailP)
			if (!(eb == nil)) {
				return xaBeX64SwCollectExits(
					alTail(xs),
					fullRest,
					candM,
					allowEmptyTailP,
					allowSplitP,
					forbidM,
					win64P,
					tails,
					alPut(m, nth(1, ins), alCons(alSym("direct"), eb)),
				)
			} else {
				split := func() any { if alTruthy(allowSplitP) { return xaBeX64SwParseSplitExit(alTail(xs), 0, nil, allowEmptyTailP) }; return nil }()
				if (split == nil) {
					index := func() any { if (tails == nil) { return xaBeX64SwLocalTails(fullRest, map[any]any{}) }; return tails }()
					lcfg := xaBeX64SwParseLeafCfg(nth(1, ins), index, forbidM, win64P)
					m1 := func() any {
						if (!(lcfg == nil)) {
							return alPut(m, nth(1, ins), lcfg)
						} else if (alTruthy(allowSplitP) &&
							alTruthy(xaBeX64SwTrapBodyP(alTail(xs), 16, nil)) &&
							alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(xs), nil, 16))) {
							return alPut(m, nth(1, ins), alSym("trap"))
						} else {
							return m
						}
					}()
					return xaBeX64SwCollectExits(
						alTail(xs),
						fullRest,
						candM,
						allowEmptyTailP,
						allowSplitP,
						forbidM,
						win64P,
						index,
						m1,
					)
				} else {
					index := func() any { if (tails == nil) { return xaBeX64SwLocalTails(fullRest, map[any]any{}) }; return tails }()
					target := alGet(index, nth(3, split))
					m1 := func() any { if alTruthy(xaBeX64PeepFlagsDeadNextP(target, nil, 16)) { return alPut(m, nth(1, ins), split) }; return m }()
					return xaBeX64SwCollectExits(
						alTail(xs),
						fullRest,
						candM,
						allowEmptyTailP,
						allowSplitP,
						forbidM,
						win64P,
						index,
						m1,
					)
				}
			}
		} else {
			return xaBeX64SwCollectExits(
				alTail(xs),
				fullRest,
				candM,
				allowEmptyTailP,
				allowSplitP,
				forbidM,
				win64P,
				tails,
				m,
			)
		}
	}
}

// Build a validated frameless exit stub spec for `spec` under active `cs-copy-m`, `forbid-wm`, `sunk-movs`, and
// `allow-empty-tail-p` (re-checking emptiness after `'drop` self-move elision so `xa-peephole-o2` never threads a
// cross-function `jcc` disallowed by `alien-ir-verify`), or nil.
func xaBeX64SwBuildStub(spec any, csCopyM any, forbidWm any, sunkMovs any, allowEmptyTailP any) any {
	if alEq(alHead(spec), alSym("leaf-cfg")) {
		return spec
	} else if alEq(alHead(spec), alSym("direct")) {
		eb := alTail(spec)
		term := alTail(eb)
		sb := xaBeX64SwSubstBody(alHead(eb), csCopyM, 0, 61496, true, nil)
		if (alTruthy(nth(0, sb)) &&
			(alTruthy(allowEmptyTailP) || (!(alHead(term) == 7)) || pairp(nth(1, sb)))) {
			return []any{alSym("direct"), nth(1, sb), term}
		} else {
			return nil
		}
	} else {
		chkBody := nth(1, spec)
		cc2 := nth(2, spec)
		lfrm := nth(3, spec)
		eb := nth(4, spec)
		term := alTail(eb)
		sb1 := xaBeX64SwSubstBody(chkBody, csCopyM, 0, forbidWm, nil, nil)
		if (!(alTruthy(nth(0, sb1)))) {
			return nil
		} else {
			sb2 := xaBeX64SwSubstBody(alHead(eb), csCopyM, nth(2, sb1), 61496, true, nil)
			if (alTruthy(nth(0, sb2)) &&
				(alTruthy(allowEmptyTailP) || (!(alHead(term) == 7)) || pairp(nth(1, sb2)))) {
				return []any{alSym("split"), nth(1, sb1), cc2, lfrm, nth(1, sb2), term, reverse(sunkMovs), csCopyM}
			} else {
				return nil
			}
		}
	}
}

// Scan the straight-line entry prefix of `rest` for the longest hoistable sequence ending at a validated early-exit
// `jcc` where RFLAGS is dead before entering the prologue; sinks `mov cs, caller` copies into `sunk-movs`.
func xaBeX64SwScanPrefix(xs any, cleanExits any, csCopyM any, sunkMovs any, forbidWm any, written any, allowEt any, pfxAcc any, best any) any {
	if (xs == nil) {
		return best
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if (op == 5) {
			lex := nth(2, ins)
			spec := func() any { if alHas(cleanExits, lex) { return alGet(cleanExits, lex) }; return nil }()
			if alEq(spec, alSym("trap")) {
				return xaBeX64SwScanPrefix(
					r1,
					cleanExits,
					csCopyM,
					sunkMovs,
					forbidWm,
					written,
					allowEt,
					alCons([]any{alSym("sw-trap"), nth(1, ins), lex, reverse(sunkMovs)}, pfxAcc),
					best,
				)
			} else if (spec == nil) {
				return best
			} else {
				built := xaBeX64SwBuildStub(spec, csCopyM, forbidWm, sunkMovs, allowEt)
				if (built == nil) {
					return best
				} else {
					pfx1 := alCons([]any{alSym("sw-br"), nth(1, ins), lex, built}, pfxAcc)
					nbest := func() any { if alTruthy(xaBeX64PeepFlagsDeadNextP(r1, nil, 16)) { return []any{pfx1, r1, reverse(sunkMovs)} }; return best }()
					return xaBeX64SwScanPrefix(r1, cleanExits, csCopyM, sunkMovs, forbidWm, written, allowEt, pfx1, nbest)
				}
			}
		} else if ((op == 1) &&
			alTruthy(xaBeX64SwCsRegP(nth(1, ins))) &&
			alTruthy(xaBeX64SwCallerSrcP(nth(2, ins))) &&
			(!(alHas(csCopyM, nth(1, ins)))) &&
			((written & alWrap(alShl(1, nth(2, ins)))) == 0)) {
			return xaBeX64SwScanPrefix(
				r1,
				cleanExits,
				alPut(csCopyM, nth(1, ins), nth(2, ins)),
				alCons(ins, sunkMovs),
				(forbidWm | alWrap(alShl(1, nth(2, ins)))),
				written,
				allowEt,
				pfxAcc,
				best,
			)
		} else if ((op == 3) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) < -8) &&
			alTruthy(xaBeX64SwCallerSrcP(nth(3, ins))) &&
			((written & alWrap(alShl(1, nth(3, ins)))) == 0)) {
			return xaBeX64SwScanPrefix(
				r1,
				cleanExits,
				csCopyM,
				alCons(ins, sunkMovs),
				(forbidWm | alWrap(alShl(1, nth(3, ins)))),
				written,
				allowEt,
				pfxAcc,
				best,
			)
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) &&
				((alHead(pi) & 48) == 0) &&
				((alTail(pi) & forbidWm) == 0) &&
				alTruthy(xaBeX64SwCsReadsOkP(alHead(pi), csCopyM))) {
				rw := func() any { if (alLen(csCopyM) == 0) { return ins }; return xaBeX64RcsSubstIns(ins, csCopyM) }()
				return xaBeX64SwScanPrefix(
					r1,
					cleanExits,
					csCopyM,
					sunkMovs,
					forbidWm,
					(written | alTail(pi)),
					allowEt,
					func() any { if alEq(rw, alSym("drop")) { return pfxAcc }; return alCons(rw, pfxAcc) }(),
					best,
				)
			} else {
				return best
			}
		}
	}
}

// Map a SysV GPR argument register id (`rdi=7,rsi=6,rdx=2,rcx=1,r8=8,r9=9`) to its 0..5 GPR parameter index, or -1.
func xaBeX64SwArgRegIdx(r any) any {
	__xar_case_k := r
	switch __xar_case_k {
	case 7:
		return 0
	case 6:
		return 1
	case 2:
		return 2
	case 1:
		return 3
	case 8:
		return 4
	case 9:
		return 5
	default:
		return -1
	}
}

// Build map `gidx -> bool` indicating whether the `gidx`-th GPR parameter of `params` has GC-tagged AIR type `"val"`.
func xaBeX64SwValParamMap(params any, gidx any, m any) any {
	if (params == nil) {
		return m
	} else {
		pty := xaAirVParamType(alHead(params))
		rk := xaAirRaRepKind(xaAirRaNormRep(pty))
		if (alEq(rk, alSym("fp")) || alEq(rk, alSym("simd"))) {
			return xaBeX64SwValParamMap(alTail(params), gidx, m)
		} else {
			return xaBeX64SwValParamMap(
				alTail(params),
				alWrap((gidx + 1)),
				alPut(m, gidx, alEqual(alStr(pty), "val")),
			)
		}
	}
}

// Collect distinct GC-tagged `"val"` incoming argument registers from `cs-map` (returning nil if any value is not
// a distinct SysV GPR `"val"` parameter).
func xaBeX64SwSaveArgs(ks any, csMap any, vpM any, seen any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		ar := alGet(csMap, alHead(ks))
		gi := xaBeX64SwArgRegIdx(ar)
		if ((gi >= 0) && alEq(alGet(vpM, gi), true) && (!(alHas(seen, ar)))) {
			return xaBeX64SwSaveArgs(alTail(ks), csMap, vpM, alPut(seen, ar, true), alCons(ar, acc))
		} else {
			return nil
		}
	}
}

// Compute the 16-bit register bitmask for a list of hardware GPR ids.
func xaBeX64SwArgsMask(rs any, m any) any {
	if (rs == nil) {
		return m
	} else {
		return xaBeX64SwArgsMask(alTail(rs), (m | alWrap(alShl(1, alHead(rs)))))
	}
}

// Extract the first `push-i N` (`op 20`) header value from prologue `pro`, or -1.
func xaBeX64SwProHdr(pro any) any {
	if (pro == nil) {
		return -1
	} else if (alHead(alHead(pro)) == 20) {
		return nth(1, alHead(pro))
	} else {
		return xaBeX64SwProHdr(alTail(pro))
	}
}

// Find label `(0 lbl)` in `xs` starting at index `idx`, returning `(cons idx-after-lbl tail-after-lbl)` or nil.
func xaBeX64SwFindLbl(xs any, lbl any, idx any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 0) && alEqual(nth(1, alHead(xs)), lbl)) {
		return alCons(alWrap((idx + 1)), alTail(xs))
	} else {
		return xaBeX64SwFindLbl(alTail(xs), lbl, alWrap((idx + 1)))
	}
}

// Return true if any call instruction in block `insts` has >1 live destination vregs (actually receiving MV lanes).
func xaBeX64BlkHasMvDstP(insts any, i any, n any, useCntM any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		if (alTruthy(xaAirVAnyCallOpP(xaAirInstOp(ins))) &&
			alTruthy(func() any {
				dsts := xaAirInstDsts(ins)
				return (xaListLen(func() any { if (useCntM == nil) { return dsts }; return xaBeX64MvLiveDsts(dsts, useCntM) }()) > 1)
			}())) {
			return true
		} else {
			return xaBeX64BlkHasMvDstP(insts, alWrap((i + 1)), n, useCntM)
		}
	}
}

// Return true if any block in `air-l-fn` has a call with >1 live destination vregs (multi-value receive).
func xaBeX64FnHasMvCallLoop(blks any, i any, n any, useCntM any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, i))
		return xaBeX64BlkHasMvDstP(insts, 0, xaAirVNinsts(insts), useCntM)
	}()) {
		return true
	} else {
		return xaBeX64FnHasMvCallLoop(blks, alWrap((i + 1)), n, useCntM)
	}
}

// Return true if IR list `xs` reads the `gs:[224]` MV marker (`(70 _ 224)`).
func xaBeX64IrReadsMvP(xs any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 70) && (nth(2, alHead(xs)) == 224)) {
		return true
	} else {
		return xaBeX64IrReadsMvP(alTail(xs))
	}
}

// True for direct callees safe to outline in a `.Lswm_` mini-frame: either proven single-value via `sv-m`/`rt-sv-p`
// (excluding `rt_cmp`), or a standard SysV non-`rt_cmp` `mv-user-call-p` callee when `no-mv-rx-p` proves the caller
// never consumes secondary MV return lanes (`rdx`/`rcx`/`r8`/`gs:[224]`) so `.Lswp_` arg reloads cannot clobber them.
func xaBeX64SwFcCalleeOkP(tgt any, svM any, noMvRxP any) any {
	return alAnd(
		(!(alEqual(tgt, "rt_cmp"))),
		func() any {
			return alOr(
				((!(svM == nil)) && alHas(svM, tgt)),
				func() any {
					return alOr(
						xaBeX64PeepRtSvP(tgt),
						func() any {
							return alAnd(noMvRxP, func() any { return xaBeX64MvUserCallP(tgt) })
						},
					)
				},
			)
		},
	)
}

// Parse `0..4` setup moves before `(9 callee)`, substituting `cs-map` and rejecting flag-reading ops (`76`/`140`)
// or cross-move write-before-read hazards; returns `(list setup-rw callee idx-after-call tail-after-call)` or nil.
func xaBeX64SwFcSetup(xs any, idx any, k any, csMap any, svM any, noMvRxP any, writtenM any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 9) && alTruthy(xaBeX64SwFcCalleeOkP(nth(1, ins), svM, noMvRxP))) {
			return []any{reverse(acc), nth(1, ins), alWrap((idx + 1)), alTail(xs)}
		} else if ((k >= 4) || (op == 76) || (op == 140)) {
			return nil
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) &&
				((alHead(pi) & 48) == 0) &&
				((alTail(pi) & 61496) == 0) &&
				alTruthy(xaBeX64SwCsReadsOkP(alHead(pi), csMap))) {
				rw := xaBeX64RcsSubstIns(ins, csMap)
				if alEq(rw, alSym("drop")) {
					return xaBeX64SwFcSetup(
						alTail(xs),
						alWrap((idx + 1)),
						alWrap((k + 1)),
						csMap,
						svM,
						noMvRxP,
						writtenM,
						acc,
					)
				} else {
					rpi := xaBeX64SwPureInfo(rw, nil)
					if ((!(rpi == nil)) && ((alHead(rpi) & writtenM) == 0)) {
						return xaBeX64SwFcSetup(
							alTail(xs),
							alWrap((idx + 1)),
							alWrap((k + 1)),
							csMap,
							svM,
							noMvRxP,
							(writtenM | alTail(rpi)),
							alCons(rw, acc),
						)
					} else {
						return nil
					}
				}
			} else {
				return nil
			}
		}
	}
}

// Parse `1..4` post-call check ops (touching no callee-saved/rsp/rbp regs and writing none of `save-args-m`) ending
// at `(5 cc_ret L_ret)`, returning `(list check-ops cc-ret lret slow-idx tail-after-jcc)` or nil.
func xaBeX64SwFcCheck(xs any, idx any, k any, saveArgsM any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 5) &&
			(k > 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(2, ins))) &&
			alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(xs), nil, 12))) {
			return []any{reverse(acc), nth(1, ins), nth(2, ins), alWrap((idx + 1)), alTail(xs)}
		} else if (k >= 4) {
			return nil
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) &&
				(((alHead(pi) | alTail(pi)) & 61496) == 0) &&
				((alTail(pi) & saveArgsM) == 0)) {
				return xaBeX64SwFcCheck(alTail(xs), alWrap((idx + 1)), alWrap((k + 1)), saveArgsM, alCons(ins, acc))
			} else {
				return nil
			}
		}
	}
}

// Detect a 1-call fast-return continuation at `lcont` in `rem`: `setup; call callee; check; jcc L_ret; L_slow`
// where `L_ret` is a clean return epilogue touching no callee-saved regs. Returns `(list setup callee check cc-ret ret-body slow-idx)` or nil.
func xaBeX64SwParseFastCall(rem any, lcont any, csMap any, svM any, noMvRxP any, saveArgsM any) any {
	found := xaBeX64SwFindLbl(rem, lcont, 0)
	if (found == nil) {
		return nil
	} else {
		su := xaBeX64SwFcSetup(alTail(found), alHead(found), 0, csMap, svM, noMvRxP, 0, nil)
		if (su == nil) {
			return nil
		} else {
			ck := xaBeX64SwFcCheck(nth(3, su), nth(2, su), 0, saveArgsM, nil)
			if (ck == nil) {
				return nil
			} else {
				retFound := xaBeX64SwFindLbl(rem, nth(2, ck), 0)
				if (retFound == nil) {
					return nil
				} else {
					eb := xaBeX64SwParseExitBody(alTail(retFound), 0, nil, nil)
					if ((!(eb == nil)) && (alHead(alTail(eb)) == 21)) {
						sb := xaBeX64SwSubstBody(alHead(eb), map[any]any{}, 0, 61496, true, nil)
						if alTruthy(nth(0, sb)) {
							return []any{nth(0, su), nth(1, su), nth(0, ck), nth(1, ck), nth(1, sb), nth(3, ck)}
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

// Push each incoming `"val"` argument register in `args` onto the counted mini-frame stack.
func xaBeX64SwPushArgs(args any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		return xaBeX64SwPushArgs(alTail(args), alCons([]any{18, alHead(args)}, acc))
	}
}

// Collect caller-reg bitmask spilled by sunk `(3 5 off caller)` entries in `xs` for mini-frame safety.
// local
func xaBeX64SwSunkSpillM(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		x := alHead(xs)
		return xaBeX64SwSunkSpillM(
			alTail(xs),
			func() any { if (alHead(x) == 3) { return (m | alWrap(alShl(1, nth(3, x)))) }; return m }(),
		)
	}
}

// Reload each saved argument register in `args` from mini-frame slots `[rbp-16], [rbp-24], ...` on the slow path.
func xaBeX64SwReloadArgs(args any, idx any, acc any) any {
	if (args == nil) {
		return acc
	} else {
		return xaBeX64SwReloadArgs(
			alTail(args),
			alWrap((idx + 1)),
			alCons([]any{2, alHead(args), 5, alWrap((-16 - alWrap((8 * idx))))}, acc),
		)
	}
}

// Splice injected `.Lsws_` labels from `inj-m` (`idx -> lbl`) into `xs` starting at instruction index `idx`.
func xaBeX64SwInjectLbls(xs any, idx any, injM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		lbl := alGet(injM, idx)
		return xaBeX64SwInjectLbls(
			alTail(xs),
			alWrap((idx + 1)),
			injM,
			alCons(alHead(xs), func() any { if (lbl == nil) { return acc }; return alCons([]any{0, lbl}, acc) }()),
		)
	}
}

// Check mini-frame eligibility for a `'split` stub's `cs-copy-m`, returning the ordered list of `"val"` argument
// registers to save in `.Lswm_` or nil when ineligible.
func xaBeX64SwMiniSaveArgs(csCopyM any, airLFn any, fr any, pro any, spillM any) any {
	if ((!(airLFn == nil)) &&
		alTruthy(xaBeX64FrCountedP(fr)) &&
		(alLen(csCopyM) > 0) &&
		(alLen(csCopyM) == xaListLen(xaBeX64FrSavedRoots(fr)))) {
		vpM := xaBeX64SwValParamMap(xaAirFnParams(airLFn), 0, map[any]any{})
		sa := xaBeX64SwSaveArgs(mapKeys(csCopyM), csCopyM, vpM, map[any]any{}, nil)
		ka := func() any { if (sa == nil) { return 0 }; return xaListLen(sa) }()
		nt := xaBeX64FrNTot(fr)
		ph := xaBeX64SwProHdr(pro)
		if ((ka > 0) &&
			((spillM & (65535 ^ xaBeX64SwArgsMask(sa, 0))) == 0) &&
			(((ka == nt) && (ph == nt)) || ((ka < nt) && (ph >= 0) && (ph < nt)))) {
			return sa
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Drop redundant `(150 224 0)` clears from a mini-frame fast return whose SV callee already zeroed `gs:[224]`.
// local
func xaBeX64SwDropMvclr(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{150, 224, 0}) {
		return xaBeX64SwDropMvclr(alTail(xs), acc)
	} else {
		return xaBeX64SwDropMvclr(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Materialize hoisted prefix `sw-br`/`sw-trap` entries into frameless `.Lsw_` exit stubs and deduplicated `.Lswp_`
// prologue bridges (outlining eligible single-value 1-call fast-return split continuations into `.Lswm_` mini-frames).
func xaBeX64SwRewritePfx(xs any, pro any, rem any, airLFn any, fr any, spillM any, svM any, useCntM any, stubLblM any, injM any, cmod any, pfxAcc any, stubsAcc any) any {
	if (xs == nil) {
		return []any{reverse(pfxAcc), reverse(stubsAcc), injM, cmod}
	} else {
		ins := alHead(xs)
		if alEq(alHead(ins), alSym("sw-trap")) {
			cc := nth(1, ins)
			ltrap := nth(2, ins)
			smovs := nth(3, ins)
			tkey := alCons(ltrap, xaListLen(smovs))
			if alHas(stubLblM, tkey) {
				return xaBeX64SwRewritePfx(
					alTail(xs),
					pro,
					rem,
					airLFn,
					fr,
					spillM,
					svM,
					useCntM,
					stubLblM,
					injM,
					cmod,
					alCons([]any{5, cc, alGet(stubLblM, tkey)}, pfxAcc),
					stubsAcc,
				)
			} else {
				lp := xaCmodLabel(".Lswp_", cmod)
				plbl := alHead(lp)
				cmod1 := alTail(lp)
				st1 := alCons([]any{7, ltrap}, xaRevPrepend(smovs, xaRevPrepend(pro, alCons([]any{0, plbl}, stubsAcc))))
				return xaBeX64SwRewritePfx(
					alTail(xs),
					pro,
					rem,
					airLFn,
					fr,
					spillM,
					svM,
					useCntM,
					alPut(stubLblM, tkey, plbl),
					injM,
					cmod1,
					alCons([]any{5, cc, plbl}, pfxAcc),
					st1,
				)
			}
		} else if alEq(alHead(ins), alSym("sw-br")) {
			cc := nth(1, ins)
			lex := nth(2, ins)
			built := nth(3, ins)
			if (alEq(alHead(built), alSym("direct")) &&
				alHas(stubLblM, lex) &&
				alEqual(alTail(alGet(stubLblM, lex)), built)) {
				return xaBeX64SwRewritePfx(
					alTail(xs),
					pro,
					rem,
					airLFn,
					fr,
					spillM,
					svM,
					useCntM,
					stubLblM,
					injM,
					cmod,
					alCons([]any{5, cc, alHead(alGet(stubLblM, lex))}, pfxAcc),
					stubsAcc,
				)
			} else {
				lp := xaCmodLabel(".Lsw_", cmod)
				slbl := alHead(lp)
				cmod1 := alTail(lp)
				if alEq(alHead(built), alSym("leaf-cfg")) {
					er := xaBeX64SwEmitLeafCfg(built, slbl, cmod1, stubsAcc)
					return xaBeX64SwRewritePfx(
						alTail(xs),
						pro,
						rem,
						airLFn,
						fr,
						spillM,
						svM,
						useCntM,
						stubLblM,
						injM,
						alTail(er),
						alCons([]any{5, cc, slbl}, pfxAcc),
						alHead(er),
					)
				} else if alEq(alHead(built), alSym("direct")) {
					st1 := alCons(nth(2, built), xaRevPrepend(nth(1, built), alCons([]any{0, slbl}, stubsAcc)))
					return xaBeX64SwRewritePfx(
						alTail(xs),
						pro,
						rem,
						airLFn,
						fr,
						spillM,
						svM,
						useCntM,
						alPut(stubLblM, lex, alCons(slbl, built)),
						injM,
						cmod1,
						alCons([]any{5, cc, slbl}, pfxAcc),
						st1,
					)
				} else {
					csCopyM := nth(7, built)
					saveArgs := xaBeX64SwMiniSaveArgs(csCopyM, airLFn, fr, pro, xaBeX64SwSunkSpillM(nth(6, built), spillM))
					noMvRxP := alAnd(
						pairp(saveArgs),
						func() any {
							return alAnd(
								(!(airLFn == nil)),
								func() any {
									return alAnd(
										func() any {
											blks := xaAirFnBlocks(airLFn)
											return (!(alTruthy(xaBeX64FnHasMvCallLoop(blks, 0, xaAirVNblks(blks), useCntM))))
										}(),
										func() any {
											return (!alTruthy(xaBeX64IrReadsMvP(rem)))
										},
									)
								},
							)
						},
					)
					fc := func() any {
						if pairp(saveArgs) {
							return xaBeX64SwParseFastCall(
								rem,
								nth(3, built),
								csCopyM,
								svM,
								noMvRxP,
								xaBeX64SwArgsMask(saveArgs, 0),
							)
						} else {
							return nil
						}
					}()
					if (!(fc == nil)) {
						kArgs := xaListLen(saveArgs)
						lmP := xaCmodLabel(".Lswm_", cmod1)
						mlbl := alHead(lmP)
						lp2 := xaCmodLabel(".Lswp_", alTail(lmP))
						plbl := alHead(lp2)
						slowI := nth(5, fc)
						hasSi := alHas(injM, slowI)
						lsP := func() any { if alTruthy(hasSi) { return alCons(alGet(injM, slowI), alTail(lp2)) }; return xaCmodLabel(".Lsws_", alTail(lp2)) }()
						slbl2 := alHead(lsP)
						cmod2 := alTail(lsP)
						inj1 := func() any { if alTruthy(hasSi) { return injM }; return alPut(injM, slowI, slbl2) }()
						st1 := alCons(nth(5, built), xaRevPrepend(
							nth(4, built),
							alCons([]any{5, nth(2, built), mlbl}, xaRevPrepend(nth(1, built), alCons([]any{0, slbl}, stubsAcc))),
						))
						a0 := alCons([]any{20, kArgs}, alCons([]any{1, 5, 4}, alCons([]any{18, 5}, alCons([]any{0, mlbl}, st1))))
						a1 := xaBeX64SwPushArgs(saveArgs, a0)
						a2 := func() any { if ((kArgs & 1) == 0) { return alCons([]any{12, 4, 8}, a1) }; return a1 }()
						a3 := alCons([]any{9, nth(1, fc)}, xaRevPrepend(nth(0, fc), a2))
						a4 := alCons([]any{5, xaBeX64InvertCc(nth(3, fc)), plbl}, xaRevPrepend(nth(2, fc), a3))
						fcSvP := alOr(
							xaBeX64PeepRtSvP(nth(1, fc)),
							func() any {
								return ((!(svM == nil)) && alHas(svM, nth(1, fc)))
							},
						)
						retBody := func() any { if alTruthy(fcSvP) { return xaBeX64SwDropMvclr(nth(4, fc), nil) }; return nth(4, fc) }()
						a5 := alCons([]any{21}, alCons([]any{19, 5}, alCons([]any{1, 4, 5}, xaRevPrepend(retBody, a4))))
						a6 := xaBeX64SwReloadArgs(saveArgs, 0, alCons([]any{0, plbl}, a5))
						a7 := alCons([]any{7, slbl2}, xaRevPrepend(nth(6, built), xaRevPrepend(pro, alCons([]any{19, 5}, alCons([]any{1, 4, 5}, a6)))))
						return xaBeX64SwRewritePfx(
							alTail(xs),
							pro,
							rem,
							airLFn,
							fr,
							spillM,
							svM,
							useCntM,
							stubLblM,
							inj1,
							cmod2,
							alCons([]any{5, cc, slbl}, pfxAcc),
							a7,
						)
					} else {
						lp2 := xaCmodLabel(".Lswp_", cmod1)
						plbl := alHead(lp2)
						cmod2 := alTail(lp2)
						st1 := alCons(nth(5, built), xaRevPrepend(
							nth(4, built),
							alCons([]any{5, nth(2, built), plbl}, xaRevPrepend(nth(1, built), alCons([]any{0, slbl}, stubsAcc))),
						))
						st2 := alCons([]any{7, nth(3, built)}, xaRevPrepend(nth(6, built), xaRevPrepend(pro, alCons([]any{0, plbl}, st1))))
						return xaBeX64SwRewritePfx(
							alTail(xs),
							pro,
							rem,
							airLFn,
							fr,
							spillM,
							svM,
							useCntM,
							stubLblM,
							injM,
							cmod2,
							alCons([]any{5, cc, slbl}, pfxAcc),
							st2,
						)
					}
				}
			}
		} else {
			return xaBeX64SwRewritePfx(
				alTail(xs),
				pro,
				rem,
				airLFn,
				fr,
				spillM,
				svM,
				useCntM,
				stubLblM,
				injM,
				cmod,
				alCons(ins, pfxAcc),
				stubsAcc,
			)
		}
	}
}

// Pure-read entry loop shrink-wrapping (`xa-be-x64-sw-readloop-ret`): clones a small caller-saved read-only entry loop
// (like `List` `tail-tak`'s `is-shorter-than`) before `pre-pro` + `pro` so early-return calls execute 100% framelessly
// while preserving the original framed loop for self-tail-recursion.
// local
func xaBeX64SwRlPeelCs(xs any, csM any, sunk any, forbidWm any) any {
	if (xs == nil) {
		return []any{csM, reverse(sunk), forbidWm, xs}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 1) &&
			alTruthy(xaBeX64SwCsRegP(nth(1, ins))) &&
			alTruthy(xaBeX64SwCallerSrcP(nth(2, ins))) &&
			(!(alHas(csM, nth(1, ins)))) &&
			((forbidWm & alWrap(alShl(1, nth(2, ins)))) == 0)) {
			return xaBeX64SwRlPeelCs(
				alTail(xs),
				alPut(csM, nth(1, ins), nth(2, ins)),
				alCons(ins, sunk),
				(forbidWm | alWrap(alShl(1, nth(2, ins)))),
			)
		} else {
			return []any{csM, reverse(sunk), forbidWm, xs}
		}
	}
}

// Scan up to `left` pure read-only instructions after `cs-m` copies until `(7 L_ret)` immediately followed by `(0 L_slow)`.
// Returns `(list body-fwd in-lbls-map ret-lbl slow-lbl tail-from-slow)` or nil.
// local
func xaBeX64SwRlScan(xs any, csM any, forbidWm any, left any, inLbls any, acc any) any {
	if ((xs == nil) || (left <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 7) &&
			pairp(alTail(xs)) &&
			(alHead(alHead(alTail(xs))) == 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, alHead(alTail(xs)))))) {
			return []any{reverse(alCons(ins, acc)), inLbls, nth(1, ins), nth(1, alHead(alTail(xs))), alTail(xs)}
		} else if (op == 0) {
			if (!(alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))))) {
				return nil
			} else {
				return xaBeX64SwRlScan(
					alTail(xs),
					csM,
					forbidWm,
					alWrap((left - 1)),
					alPut(inLbls, nth(1, ins), true),
					alCons(ins, acc),
				)
			}
		} else if ((op == 51) || (op == 5) || (op == 7)) {
			if ((!(op == 51)) &&
				(!(alTruthy(xaBeX64PeepLocalLblP(func() any { if (op == 5) { return nth(2, ins) }; return nth(1, ins) }()))))) {
				return nil
			} else {
				return xaBeX64SwRlScan(alTail(xs), csM, forbidWm, alWrap((left - 1)), inLbls, alCons(ins, acc))
			}
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) &&
				((alHead(pi) & 48) == 0) &&
				((alTail(pi) & forbidWm) == 0) &&
				alTruthy(xaBeX64SwCsReadsOkP(alHead(pi), csM))) {
				rw := xaBeX64RcsSubstIns(ins, csM)
				return xaBeX64SwRlScan(
					alTail(xs),
					csM,
					forbidWm,
					alWrap((left - 1)),
					inLbls,
					func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
				)
			} else {
				return nil
			}
		}
	}
}

// Validate branch/jump targets in `body` (every target in `in-lbls`, `ret-lbl`, or `slow-lbl`; at least 1 back-edge).
// local
func xaBeX64SwRlTgtsOk(xs any, inLbls any, retLbl any, slowLbl any, seenLbls any, hasBack any) any {
	if (xs == nil) {
		return hasBack
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			return xaBeX64SwRlTgtsOk(
				alTail(xs),
				inLbls,
				retLbl,
				slowLbl,
				alPut(seenLbls, nth(1, ins), true),
				hasBack,
			)
		} else if ((op == 5) || (op == 7)) {
			tgt := func() any { if (op == 5) { return nth(2, ins) }; return nth(1, ins) }()
			if alHas(inLbls, tgt) {
				return xaBeX64SwRlTgtsOk(
					alTail(xs),
					inLbls,
					retLbl,
					slowLbl,
					seenLbls,
					alOr(hasBack, func() any { return alHas(seenLbls, tgt) }),
				)
			} else if (alEqual(tgt, retLbl) || alEqual(tgt, slowLbl)) {
				return xaBeX64SwRlTgtsOk(alTail(xs), inLbls, retLbl, slowLbl, seenLbls, hasBack)
			} else {
				return nil
			}
		} else {
			return xaBeX64SwRlTgtsOk(alTail(xs), inLbls, retLbl, slowLbl, seenLbls, hasBack)
		}
	}
}

// Allocate fresh `.Lswl_` clone labels for all labels in `ks`.
// local
func xaBeX64SwRlFreshLbls(ks any, m any, cmod any) any {
	if (ks == nil) {
		return alCons(m, cmod)
	} else {
		lp := xaCmodLabel(".Lswl_", cmod)
		return xaBeX64SwRlFreshLbls(alTail(ks), alPut(m, alHead(ks), alHead(lp)), alTail(lp))
	}
}

// Rename labels in cloned loop body (`in-lbls -> lmap`, `ret-lbl -> rlbl`, `slow-lbl -> slbl`).
// local
func xaBeX64SwRlRen(xs any, lmap any, retLbl any, rlbl any, slowLbl any, slbl any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		ni := func() any {
			if (op == 0) {
				return []any{0, alGet(lmap, nth(1, ins))}
			} else if (op == 5) {
				t0 := nth(2, ins)
				return []any{
					5,
					nth(1, ins),
					func() any {
						if alHas(lmap, t0) {
							return alGet(lmap, t0)
						} else if alEqual(t0, retLbl) {
							return rlbl
						} else {
							return slbl
						}
					}(),
				}
			} else if (op == 7) {
				t0 := nth(1, ins)
				return []any{
					7,
					func() any {
						if alHas(lmap, t0) {
							return alGet(lmap, t0)
						} else if alEqual(t0, retLbl) {
							return rlbl
						} else {
							return slbl
						}
					}(),
				}
			} else {
				return ins
			}
		}()
		return xaBeX64SwRlRen(alTail(xs), lmap, retLbl, rlbl, slowLbl, slbl, alCons(ni, acc))
	}
}

// True when `xs` (a cold trap block tail) consists solely of 1..2 0-arg `rt_err_*`/`rt_prim_*` calls ending in `pause` (75).
// local
func xaBeX64SwColdErrTrapP(xs any, calls any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 75) && (calls >= 1)) {
			return true
		} else if ((op == 9) &&
			(calls < 2) &&
			stringp(nth(1, ins)) &&
			(!(alEqual(nth(1, ins), "rt_err_i64_msg"))) &&
			(alTruthy(stringEqAt(nth(1, ins), 0, "rt_err_")) ||
				alTruthy(stringEqAt(nth(1, ins), 0, "rt_prim_")))) {
			return xaBeX64SwColdErrTrapP(alTail(xs), alWrap((calls + 1)))
		} else {
			return nil
		}
	}
}

// Pure-read entry loop shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
// the cloned frameless loop so stack checks always execute before any load, while hoisting `pro` (frame setup +
// callee-saved spills) off early-returning leaf calls.
// local
func xaBeX64SwReadloopRet(ir any, prePro any, pro any, rest any, fr any, spillM any, cmod any) any {
	if ((cmod == nil) || alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) {
		return alCons(ir, cmod)
	} else {
		forbid0 := (61496 | spillM)
		pr := xaBeX64SwRlPeelCs(rest, map[any]any{}, nil, forbid0)
		csM := nth(0, pr)
		sunk := nth(1, pr)
		forbid1 := nth(2, pr)
		afterCs := nth(3, pr)
		if (alLen(csM) == 0) {
			return alCons(ir, cmod)
		} else {
			sc := xaBeX64SwRlScan(afterCs, csM, forbid1, 24, map[any]any{}, nil)
			if (sc == nil) {
				return alCons(ir, cmod)
			} else {
				body := nth(0, sc)
				inLbls := nth(1, sc)
				retLbl := nth(2, sc)
				slowLbl := nth(3, sc)
				tailSlow := nth(4, sc)
				if (alHas(inLbls, retLbl) ||
					alHas(inLbls, slowLbl) ||
					alEqual(retLbl, slowLbl) ||
					(!(alTruthy(xaBeX64SwRlTgtsOk(body, inLbls, retLbl, slowLbl, map[any]any{}, nil)))) ||
					(!(alTruthy(xaBeX64PeepFlagsDeadNextP(alTail(tailSlow), nil, 16))))) {
					return alCons(ir, cmod)
				} else {
					candM := alPut(map[any]any{}, retLbl, true)
					ex := xaBeX64SwCollectExits(rest, rest, candM, nil, nil, forbid1, true, nil, map[any]any{})
					spec := alGet(ex, retLbl)
					built := func() any { if ((!(spec == nil)) && alEq(alHead(spec), alSym("direct"))) { return xaBeX64SwBuildStub(spec, csM, forbid1, sunk, nil) }; return nil }()
					if ((built == nil) || (!(alHead(nth(2, built)) == 21))) {
						return alCons(ir, cmod)
					} else {
						fl := xaBeX64SwRlFreshLbls(mapKeys(inLbls), map[any]any{}, cmod)
						lpr := xaCmodLabel(".Lswr_", alTail(fl))
						rlbl := alHead(lpr)
						lps := xaCmodLabel(".Lsws_", alTail(lpr))
						slbl := alHead(lps)
						cmod2 := alTail(lps)
						cloned := xaBeX64SwRlRen(body, alHead(fl), retLbl, rlbl, slowLbl, slbl, nil)
						rstub := alCons([]any{0, rlbl}, xaAppendFast(nth(1, built), []any{nth(2, built)}))
						slowEnt := alCons([]any{0, slbl}, xaAppendFast(pro, xaAppendFast(sunk, []any{[]any{7, slowLbl}})))
						ir1 := xaAppendFast(prePro, xaAppendFast(cloned, xaAppendFast(rstub, xaAppendFast(slowEnt, afterCs))))
						return alCons(ir1, cmod2)
					}
				}
			}
		}
	}
}

// Collect branch target labels from `xs` (up to `left` insts) into `m`.
// local
func xaBeX64SwSrCands(xs any, left any, m any) any {
	if ((xs == nil) || (left <= 0)) {
		return m
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		return xaBeX64SwSrCands(
			alTail(xs),
			alWrap((left - 1)),
			func() any { if ((op == 5) && alTruthy(xaBeX64PeepLocalLblP(nth(2, ins)))) { return alPut(m, nth(2, ins), true) }; return m }(),
		)
	}
}

// Scan `xs` trying each `(5 cc L_ret)` whose `L_ret` is in `ex` as `'direct`. Cold error-trap branches `(5 cc L_trap)`
// are allowed ONLY strictly BEFORE any `mov-mr32` store (`not seen-st`), so no observable store precedes any trap.
// local
func xaBeX64SwSrFind(xs any, forbidWm any, ex any, refM any, tails any, seenSt any, left any, acc any) any {
	if ((xs == nil) || (left <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		if ((op == 0) && alTruthy(xaBeX64PeepLocalLblP(nth(1, ins))) && (!(alHas(refM, nth(1, ins))))) {
			return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, seenSt, alWrap((left - 1)), acc)
		} else if (op == 5) {
			tgt := nth(2, ins)
			sp := alGet(ex, tgt)
			if (pairp(sp) &&
				alEq(alHead(sp), alSym("direct")) &&
				alTruthy(xaBeX64PeepFlagsDeadNextP(r1, nil, 16))) {
				return []any{reverse(acc), nth(1, ins), tgt, sp, r1}
			} else if ((!alTruthy(seenSt)) &&
				alTruthy(xaBeX64PeepLocalLblP(tgt)) &&
				alHas(tails, tgt) &&
				alTruthy(xaBeX64SwColdErrTrapP(alGet(tails, tgt), 0))) {
				return xaBeX64SwSrFind(
					r1,
					forbidWm,
					ex,
					refM,
					tails,
					seenSt,
					alWrap((left - 1)),
					alCons([]any{alSym("sw-tr"), nth(1, ins), tgt}, acc),
				)
			} else {
				return nil
			}
		} else if ((op == 136) &&
			(!(nth(1, ins) == 4)) &&
			(!(nth(1, ins) == 5)) &&
			((alWrap(alShl(1, nth(1, ins))) & 61496) == 0) &&
			((alWrap(alShl(1, nth(3, ins))) & 61496) == 0)) {
			return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, true, alWrap((left - 1)), alCons(ins, acc))
		} else {
			pi := xaBeX64SwPureInfo(ins, nil)
			if ((!(pi == nil)) && ((alHead(pi) & 61496) == 0) && ((alTail(pi) & forbidWm) == 0)) {
				return xaBeX64SwSrFind(r1, forbidWm, ex, refM, tails, seenSt, alWrap((left - 1)), alCons(ins, acc))
			} else {
				return nil
			}
		}
	}
}

// Rewrite `'sw-tr` cold error-trap branches in hoisted prefix to fresh `.Lswt_` stubs running `pro + (7 L_trap)`.
// local
func xaBeX64SwSrRwTraps(xs any, pro any, cmod any, pfxAcc any, stAcc any) any {
	if (xs == nil) {
		return []any{reverse(pfxAcc), stAcc, cmod}
	} else {
		ins := alHead(xs)
		if alEq(alHead(ins), alSym("sw-tr")) {
			lp := xaCmodLabel(".Lswt_", cmod)
			tlbl := alHead(lp)
			cmod1 := alTail(lp)
			stub := alCons([]any{0, tlbl}, xaAppendFast(pro, []any{[]any{7, nth(2, ins)}}))
			return xaBeX64SwSrRwTraps(
				alTail(xs),
				pro,
				cmod1,
				alCons([]any{5, nth(1, ins), tlbl}, pfxAcc),
				xaAppendFast(stAcc, stub),
			)
		} else {
			return xaBeX64SwSrRwTraps(alTail(xs), pro, cmod, alCons(ins, pfxAcc), stAcc)
		}
	}
}

// Store-prefix early-return shrink-wrapping: keeps `pre-pro` (entry labels + `%gs:0x1f8` stack guard) strictly BEFORE
// `pfx` so no memory access or store ever executes ahead of stack checking, and allows no trap after a store.
// local
func xaBeX64SwStoreRet(ir any, prePro any, pro any, rest any, fr any, spillM any, cmod any) any {
	if ((cmod == nil) || alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) {
		return alCons(ir, cmod)
	} else {
		forbid := (61496 | spillM)
		cands := xaBeX64SwSrCands(rest, 16, map[any]any{})
		if (alLen(cands) == 0) {
			return alCons(ir, cmod)
		} else {
			refM := xaBeX64CollectRefLbls(rest, map[any]any{})
			tails := xaBeX64SwLocalTails(rest, map[any]any{})
			ex := xaBeX64SwCollectExits(rest, rest, cands, nil, nil, forbid, true, nil, map[any]any{})
			hit := xaBeX64SwSrFind(rest, forbid, ex, refM, tails, nil, 16, nil)
			if (hit == nil) {
				return alCons(ir, cmod)
			} else {
				built := xaBeX64SwBuildStub(nth(3, hit), map[any]any{}, forbid, nil, nil)
				if ((built == nil) || (!(alHead(nth(2, built)) == 21))) {
					return alCons(ir, cmod)
				} else {
					rw := xaBeX64SwSrRwTraps(nth(0, hit), pro, cmod, nil, nil)
					lps := xaCmodLabel(".Lsws_", nth(2, rw))
					slbl := alHead(lps)
					cmod2 := alTail(lps)
					invCc := xaBeX64InvertCc(nth(1, hit))
					rfall := xaAppendFast(nth(1, built), []any{nth(2, built)})
					pfx := xaAppendFast(nth(0, rw), alCons([]any{5, invCc, slbl}, rfall))
					tail := alCons([]any{0, slbl}, xaAppendFast(pro, xaAppendFast(nth(4, hit), nth(1, rw))))
					ir1 := xaAppendFast(prePro, xaAppendFast(pfx, tail))
					return alCons(ir1, cmod2)
				}
			}
		}
	}
}

// Fallback shrink-wrap: try fallthrough early-return, then store-prefix early-return, then pure-read entry loop shrink-wrapping.
// local
func xaBeX64SwFallback(ir any, prePro any, pro any, rest any, fr any, spillM any, cmod any) any {
	r1 := xaBeX64SwFallthroughRet(ir, prePro, pro, rest, fr, spillM, cmod)
	if (!(alEq(alHead(r1), ir))) {
		return r1
	} else {
		r2 := xaBeX64SwStoreRet(ir, prePro, pro, rest, fr, spillM, cmod)
		if (!(alEq(alHead(r2), ir))) {
			return r2
		} else {
			return xaBeX64SwReadloopRet(ir, prePro, pro, rest, fr, spillM, cmod)
		}
	}
}

// Rotation pin: `(t t t t t)` for header-loaded slot kept, exit-only store sunk, and `mov`/`lea rbp` escapes fail closed.
func xaBeX64LrSelftest() any {
	a := []any{
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 32},
		[]any{3, 5, -24, 7},
		[]any{4, 6, 10},
		[]any{4, 0, 0},
		[]any{0, 1},
		[]any{2, 2, 5, -24},
		[]any{11, 2, 1},
		[]any{3, 5, -24, 2},
		[]any{22, 2, 6},
		[]any{5, "ge", 2},
		[]any{11, 0, 1},
		[]any{7, 1},
		[]any{0, 2},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	b := []any{
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 32},
		[]any{4, 6, 10},
		[]any{4, 0, 0},
		[]any{0, 1},
		[]any{1, 2, 7},
		[]any{11, 2, 1},
		[]any{3, 5, -24, 2},
		[]any{22, 2, 6},
		[]any{5, "ge", 2},
		[]any{11, 0, 1},
		[]any{11, 7, 1},
		[]any{7, 1},
		[]any{0, 2},
		[]any{2, 0, 5, -24},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	c := []any{
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 32},
		[]any{1, 10, 5},
		[]any{4, 6, 10},
		[]any{4, 0, 0},
		[]any{0, 1},
		[]any{3, 5, -24, 7},
		[]any{22, 7, 6},
		[]any{5, "ge", 2},
		[]any{2, 8, 10, -24},
		[]any{23, 0, 8},
		[]any{11, 7, 1},
		[]any{7, 1},
		[]any{0, 2},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	d := []any{
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 0},
		[]any{12, 4, 32},
		[]any{14, 10, 5, -8},
		[]any{4, 6, 10},
		[]any{4, 0, 0},
		[]any{0, 1},
		[]any{3, 5, -24, 7},
		[]any{22, 7, 6},
		[]any{5, "ge", 2},
		[]any{2, 8, 10, -16},
		[]any{23, 0, 8},
		[]any{11, 7, 1},
		[]any{7, 1},
		[]any{0, 2},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	ra := xaBeX64LivenessOptR3(a, xaBeX64CollectRefLbls(a, map[any]any{}), nil, nil, -1000000000, nil)
	rb := xaBeX64LivenessOptR3(b, xaBeX64CollectRefLbls(b, map[any]any{}), nil, nil, -1000000000, nil)
	rc := xaBeX64LivenessOptR3(c, xaBeX64CollectRefLbls(c, map[any]any{}), nil, nil, -1000000000, nil)
	rd := xaBeX64LivenessOptR3(d, xaBeX64CollectRefLbls(d, map[any]any{}), nil, nil, -1000000000, nil)
	return []any{
		(member([]any{0, ".Llrx_1"}, ra) == nil),
		(!(member(
			[]any{5, "l", ".Llrb_1"},
			member([]any{3, 5, -24, 2}, alTail(member([]any{3, 5, -24, 2}, ra))),
		) == nil)),
		alEqual(alHead(alTail(member([]any{0, ".Llrx_1"}, rb))), []any{3, 5, -24, 2}),
		(member([]any{0, ".Llrx_1"}, rc) == nil),
		(member([]any{0, ".Llrx_1"}, rd) == nil),
	}
}

// Early-exit prologue shrink-wrapping with optional single-value 1-call fast-return mini-frame outlining: hoist
// straight-line pure entry checks and direct or 1-hop split early-exit branches above `push rbp`, outlining eligible
// single-value 1-call fast-return continuations with a minimal zero-callee-save counted GC frame.
func xaBeX64ShrinkWrapEx(ir any, airLFn any, fr any, fnLbl any, noguardP any, svM any, useCntM any, cmod any) any {
	return xaBeX64Avx2VecWrap(
		func() any {
			if ((ir == nil) ||
				alTruthy(xaBeX64FrFramelessP(fr)) ||
				(!(xaBeX64FrProfFid(fr) == nil)) ||
				(xaBeX64FrAllocaBase(fr) < 0) ||
				alTruthy(xaCmodSandboxP(cmod))) {
				return alCons(ir, cmod)
			} else {
				sp := xaBeX64SwSplitPro(ir, 0, nil, nil, 0, 0)
				if (sp == nil) {
					return alCons(ir, cmod)
				} else {
					prePro := nth(0, sp)
					pro := nth(1, sp)
					rest := nth(2, sp)
					spillM := nth(3, sp)
					forbidWm := (61496 | spillM)
					candM := xaBeX64SwPrefixCands(rest, map[any]any{}, forbidWm, 0, nil)
					if ((candM == nil) || ((!(cmod == nil)) && alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod))))) {
						return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod)
					} else {
						allowEt := alAnd(
							noguardP,
							func() any {
								return (stringp(fnLbl) &&
									(alLen(fnLbl) >= 3) &&
									(alAt(fnLbl, 0) == 114) &&
									(alAt(fnLbl, 1) == 116) &&
									(alAt(fnLbl, 2) == 95))
							},
						)
						allowSplit := (xaListLen(pro) <= 16)
						cleanExits := xaBeX64SwCollectExits(rest, rest, candM, allowEt, allowSplit, forbidWm, nil, nil, map[any]any{})
						if (alLen(cleanExits) == 0) {
							return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod)
						} else {
							cut := xaBeX64SwScanPrefix(rest, cleanExits, map[any]any{}, nil, forbidWm, 0, allowEt, nil, nil)
							if (cut == nil) {
								return xaBeX64SwFallback(ir, prePro, pro, rest, fr, spillM, cmod)
							} else {
								rem := nth(1, cut)
								sunkMovs := nth(2, cut)
								rw := xaBeX64SwRewritePfx(
									reverse(nth(0, cut)),
									pro,
									rem,
									airLFn,
									fr,
									spillM,
									svM,
									useCntM,
									map[any]any{},
									map[any]any{},
									cmod,
									nil,
									nil,
								)
								pfxRw := nth(0, rw)
								stubs := nth(1, rw)
								injM := nth(2, rw)
								cmod1 := nth(3, rw)
								rem1 := func() any { if (alLen(injM) == 0) { return rem }; return xaBeX64SwInjectLbls(rem, 0, injM, nil) }()
								bodyTail := func() any { if (stubs == nil) { return rem1 }; return xaAppendFast(rem1, stubs) }()
								proTail := func() any { if (sunkMovs == nil) { return bodyTail }; return xaAppendFast(sunkMovs, bodyTail) }()
								ir1 := xaAppendFast(prePro, xaAppendFast(pfxRw, xaAppendFast(pro, proTail)))
								return alCons(ir1, cmod1)
							}
						}
					}
				}
			}
		}(),
		airLFn,
		fr,
	)
}

// Backwards-compatible 5-argument entry point for early-exit prologue shrink-wrapping.
func xaBeX64ShrinkWrap(ir any, fr any, fnLbl any, noguardP any, cmod any) any {
	return xaBeX64ShrinkWrapEx(ir, nil, fr, fnLbl, noguardP, nil, nil, cmod)
}

// Collect the label set of the maximal trailing all-cold suffix of `ord` (non-entry `(attrs cold)` blocks only;
// excludes `bjoin-m` boolean-join blocks so hot paths like `numberp` fixnum joins stay frameless under `cold-call-wrap`).
func xaBeX64ColdLblSet(ord any, blks any, bjoinM any, blkLblMap any, m any) any {
	if (ord == nil) {
		return m
	} else {
		bid := alHead(ord)
		blk := xaAirVBlkAt(blks, bid)
		coldP := alAnd(
			(!(bid == 0)),
			func() any {
				return alAnd(
					pairp(xaAirBlkAttrs(blk)),
					func() any {
						return xaAirVHasAttrP(xaAirBlkAttrs(blk), "cold")
					},
				)
			},
		)
		return xaBeX64ColdLblSet(
			alTail(ord),
			blks,
			bjoinM,
			blkLblMap,
			func() any { if alTruthy(coldP) { return alPut(func() any { if (m == nil) { return map[any]any{} }; return m }(), xaBeX64BlockLabel(blkLblMap, bid), true) }; return nil }(),
		)
	}
}

// Collect local labels whose entire block is a bare external tailcall `(0 L) (7 ext)` (which `xa-peephole-o2` would
// otherwise thread from `(5 cc L)` into an illegal cross-function `jcc`).
func xaBeX64ExtTailLbls(xs any, m any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return m
	} else {
		i0 := alHead(xs)
		i1 := alHead(alTail(xs))
		if ((alHead(i0) == 0) &&
			alTruthy(xaBeX64PeepLocalLblP(nth(1, i0))) &&
			(alHead(i1) == 7) &&
			(!(alTruthy(xaBeX64PeepLocalLblP(nth(1, i1))))) &&
			(!(alEqual(nth(1, i1), "rt_tail_guard"))) &&
			(!(alEqual(nth(1, i1), "rt_tail_guard_chk")))) {
			return xaBeX64ExtTailLbls(alTail(xs), alPut(m, nth(1, i0), nth(1, i1)))
		} else {
			return xaBeX64ExtTailLbls(alTail(xs), m)
		}
	}
}

// Scan up to `k` straight-line instructions ending in `(21)` (`ret`), returning `(cons body rest)` or nil.
func xaBeX64ScanShortRet(xs any, k any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 21) {
			return alCons(reverse(alCons(ins, acc)), alTail(xs))
		} else if ((k <= 0) ||
			(op == 0) ||
			(op == 5) ||
			(op == 6) ||
			(op == 7) ||
			(op == 8) ||
			(op == 9) ||
			(op == 59) ||
			(op == 60) ||
			(op == 75) ||
			(op == 186)) {
			return nil
		} else {
			return xaBeX64ScanShortRet(alTail(xs), alWrap((k - 1)), alCons(ins, acc))
		}
	}
}

// Rewrite `(5 cc L_tail); <short-ret>` where `L_tail` is a bare external tailcall `(7 ext)` into
// `(5 inv-cc L_ret); (7 ext); (0 L_ret); <short-ret>` so downstream jump threading never emits cross-function `jcc`.
func xaBeX64FixExtJccLoop(xs any, tailM any, cmod any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), cmod)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 5) && alHas(tailM, nth(2, ins))) {
			sr := xaBeX64ScanShortRet(alTail(xs), 6, nil)
			if (sr == nil) {
				return xaBeX64FixExtJccLoop(alTail(xs), tailM, cmod, alCons(ins, acc))
			} else {
				lp := xaCmodLabel(".Lxt_", cmod)
				rlbl := alHead(lp)
				cmod1 := alTail(lp)
				ext := alGet(tailM, nth(2, ins))
				inv := xaBeX64InvertCc(nth(1, ins))
				acc1 := xaRevPrepend(
					alHead(sr),
					alCons([]any{0, rlbl}, alCons([]any{7, ext}, alCons([]any{5, inv, rlbl}, acc))),
				)
				return xaBeX64FixExtJccLoop(alTail(sr), tailM, cmod1, acc1)
			}
		} else {
			return xaBeX64FixExtJccLoop(alTail(xs), tailM, cmod, alCons(ins, acc))
		}
	}
}

// Collect local labels targeted by a conditional jump `(5/6 cc L)` in `xs` that are in `tail-m`.
func xaBeX64ExtJccUsed(xs any, tailM any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaBeX64ExtJccUsed(
			alTail(xs),
			tailM,
			func() any { if (((alHead(ins) == 5) || (alHead(ins) == 6)) && alHas(tailM, nth(2, ins))) { return alPut(m, nth(2, ins), true) }; return m }(),
		)
	}
}

// Insert `(163 11 11)` (`xor r11d, r11d`, zero-latency 3B scratch zero) at any remaining bare `(0 L) (7 ext)` block
// targeted by a `jcc` so downstream `xa-peephole-o2` never threads `jcc L` into an illegal cross-function `jcc ext`.
func xaBeX64GuardExtTails(xs any, guardM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaBeX64GuardExtTails(
			alTail(xs),
			guardM,
			func() any { if ((alHead(ins) == 0) && alHas(guardM, nth(1, ins))) { return alCons([]any{163, 11, 11}, alCons(ins, acc)) }; return alCons(ins, acc) }(),
		)
	}
}

// Eliminate `(5 cc L)` branches to empty external-tailcall labels in frameless (or remapper-stripped) functions.
func xaBeX64FixExtJcc(ir any, fr any, cmod any, strippedP any) any {
	if (!(alTruthy(strippedP) || alTruthy(xaBeX64FrFramelessP(fr)))) {
		return alCons(ir, cmod)
	} else {
		tm := xaBeX64ExtTailLbls(ir, map[any]any{})
		if (alLen(tm) == 0) {
			return alCons(ir, cmod)
		} else {
			r1 := xaBeX64FixExtJccLoop(ir, tm, cmod, nil)
			ir1 := alHead(r1)
			gm := xaBeX64ExtJccUsed(ir1, tm, map[any]any{})
			return alCons(func() any { if (alLen(gm) == 0) { return ir1 }; return xaBeX64GuardExtTails(ir1, gm, nil) }(), alTail(r1))
		}
	}
}

// Map SysV GPR parameter count `0..6` to its 16-bit incoming argument register mask (`rdi,rsi,rdx,rcx,r8,r9`).
func xaBeX64CcwEntryMask(gcnt any) any {
	__xar_case_k := gcnt
	switch __xar_case_k {
	case 0:
		return 0
	case 1:
		return 128
	case 2:
		return 192
	case 3:
		return 196
	case 4:
		return 198
	case 5:
		return 454
	default:
		return 966
	}
}

// True when a cold-suffix block `xs` has zero calls, touches neither `rsp` nor `rbp` (except canonical epilogue
// ops/cs-restores), and ends with an unconditional transfer before the next label (so it stays frameless in `hot-ir`).
// local
func xaBeX64CcwBlkCallfreeP(xs any, lastOp any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 0) {
			return ((lastOp == 7) || (lastOp == 8) || (lastOp == 21) || (lastOp == 60))
		} else if ((op == 21) ||
			alEqual(ins, []any{1, 4, 5}) ||
			alEqual(ins, []any{19, 5}) ||
			((op == 2) &&
				(nth(2, ins) == 5) &&
				alTruthy(func() any {
					d := nth(1, ins)
					return ((d == 3) || (d == 12) || (d == 13) || (d == 14) || (d == 15))
				}()))) {
			return xaBeX64CcwBlkCallfreeP(alTail(xs), op)
		} else {
			gm := xaBeX64CcwInsGprMask(ins)
			if ((gm >= 0) && ((gm & 48) == 0)) {
				return xaBeX64CcwBlkCallfreeP(alTail(xs), op)
			} else {
				return nil
			}
		}
	}
}

// Split at the first frame-needing cold boundary only if the hot prefix contains no calls and cannot fall through.
func xaBeX64CcwSplitColdLoop(xs any, coldM any, seenCold any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case 9, 59:
			return nil
		case 0:
			sc := alOr(seenCold, func() any { return alHas(coldM, nth(1, ins)) })
			if (alTruthy(sc) && (!(alTruthy(xaBeX64CcwBlkCallfreeP(alTail(xs), -1))))) {
				return alAnd(
					pairp(acc),
					func() any {
						return func() any {
							__xar_case_k_2 := alHead(alHead(acc))
							switch __xar_case_k_2 {
							case 7, 8, 21, 60, 75:
								return alCons(reverse(acc), xs)
							default:
								return nil
							}
						}()
					},
				)
			} else {
				return xaBeX64CcwSplitColdLoop(alTail(xs), coldM, sc, alCons(ins, acc))
			}
		default:
			return xaBeX64CcwSplitColdLoop(alTail(xs), coldM, seenCold, alCons(ins, acc))
		}
	}
}

// Backwards-compatible 3-arg wrapper for `xa-be-x64-ccw-split-cold-loop`.
func xaBeX64CcwSplitCold(xs any, coldM any, acc any) any {
	return xaBeX64CcwSplitColdLoop(xs, coldM, nil, acc)
}

// Split `hot-ir` into `(list pre-pro pro-frame hot-body cs-offs)` where `pro-frame` is strictly the stack frame
// setup (counted with `n-tot == |cs-offs|` or uncounted with raw saves) and `cs-offs` is `((cs . rbp-off) ...)`.
func xaBeX64CcwSplitPro(xs any, phase any, preAcc any, proAcc any, nHdr any, csOffs any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := phase
		switch __xar_case_k {
		case 0:
			if ((op == 0) ||
				alEqual(ins, []any{70, 11, 504}) ||
				alEqual(ins, []any{22, 4, 11}) ||
				alEqual(ins, []any{5, "be", "rt_sb_stack_err"})) {
				return xaBeX64CcwSplitPro(alTail(xs), 0, alCons(ins, preAcc), proAcc, nHdr, csOffs)
			} else if alEqual(ins, []any{18, 5}) {
				return xaBeX64CcwSplitPro(alTail(xs), 1, preAcc, alCons(ins, proAcc), nHdr, csOffs)
			} else {
				return nil
			}
		case 1:
			if alEqual(ins, []any{1, 5, 4}) {
				return xaBeX64CcwSplitPro(alTail(xs), 2, preAcc, alCons(ins, proAcc), nHdr, csOffs)
			} else {
				return nil
			}
		case 2:
			if ((op == 20) && numberp(nth(1, ins)) && (nth(1, ins) >= 0)) {
				return xaBeX64CcwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), nth(1, ins), csOffs)
			} else {
				return nil
			}
		case 3:
			if ((op == 18) &&
				alTruthy(func() any {
					r := nth(1, ins)
					return ((r == 3) || (r == 14) || (r == 15))
				}())) {
				off := alWrap((-16 - alWrap((8 * xaListLen(csOffs)))))
				return xaBeX64CcwSplitPro(
					alTail(xs),
					3,
					preAcc,
					alCons(ins, proAcc),
					nHdr,
					alCons(alCons(nth(1, ins), off), csOffs),
				)
			} else if alEqual(ins, []any{20, 7}) {
				return nil
			} else if ((op == 12) && (nth(1, ins) == 4)) {
				return xaBeX64CcwSplitPro(alTail(xs), 4, preAcc, alCons(ins, proAcc), nHdr, csOffs)
			} else {
				return xaBeX64CcwSplitPro(xs, 4, preAcc, proAcc, nHdr, csOffs)
			}
		case 4:
			if ((nHdr == 0) &&
				(op == 3) &&
				(nth(1, ins) == 5) &&
				(nth(2, ins) < -8) &&
				alTruthy(func() any {
					r := nth(3, ins)
					return ((r == 3) || (r == 14) || (r == 15))
				}())) {
				return xaBeX64CcwSplitPro(
					alTail(xs),
					4,
					preAcc,
					alCons(ins, proAcc),
					nHdr,
					alCons(alCons(nth(3, ins), nth(2, ins)), csOffs),
				)
			} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) < -8) && alEqual(nth(3, ins), 7)) {
				return nil
			} else {
				csFwd := reverse(csOffs)
				if ((nHdr == 0) || (nHdr == xaListLen(csFwd))) {
					return []any{reverse(preAcc), reverse(proAcc), xs, csFwd}
				} else {
					return nil
				}
			}
		default:
			return nil
		}
	}
}

// Prepend `n` nil-slot pushes `(20 7)` onto `acc`.
// local
func xaBeX64CcwPushNils(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeX64CcwPushNils(alWrap((n - 1)), alCons([]any{20, 7}, acc))
	}
}

// Restore a `gcd`-shortened cold prologue `(20 k-cs) ... (12 4 sub)` to full `(20 n-tot) ... (20 7)*extra [(12 4 ns)]`
// so `.Lhc_` never sets MIR running-count bit 1024 and `.Lch_` merges cleanly back into frameless hot blocks.
// local
func xaBeX64CcwUnrollGcdPro(xs any, nTot any, extra any, acc any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 20) {
			return xaBeX64CcwUnrollGcdPro(alTail(xs), nTot, extra, alCons([]any{20, nTot}, acc))
		} else if ((op == 12) && (nth(1, ins) == 4) && (alTail(xs) == nil)) {
			ns := alWrap((nth(2, ins) - alWrap((8 * extra))))
			if (ns < 0) {
				return nil
			} else {
				a1 := xaBeX64CcwPushNils(extra, acc)
				return reverse(func() any { if (ns > 0) { return alCons([]any{12, 4, ns}, a1) }; return a1 }())
			}
		} else {
			return xaBeX64CcwUnrollGcdPro(alTail(xs), nTot, extra, alCons(ins, acc))
		}
	}
}

// Collect all label definitions `(0 lbl)` in `xs` into map `m`.
func xaBeX64CcwCollectLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		return xaBeX64CcwCollectLbls(
			alTail(xs),
			func() any { if (alHead(ins) == 0) { return alPut(m, nth(1, ins), true) }; return m }(),
		)
	}
}

// Build a lookup map of callee-saved GPR ids present in `cs-offs`.
func xaBeX64CcwCsSet(csOffs any, m any) any {
	if (csOffs == nil) {
		return m
	} else {
		return xaBeX64CcwCsSet(alTail(csOffs), alPut(m, alHead(alHead(csOffs)), true))
	}
}

// Peel leading `(1 cs arg)` entry-parameter copies from `hot-body`, returning `(cons entry-copy-m rest)`.
func xaBeX64CcwPeelEntryCopies(xs any, csSet any, copyM any) any {
	if (xs == nil) {
		return alCons(copyM, xs)
	} else {
		ins := alHead(xs)
		if ((alHead(ins) == 1) &&
			alHas(csSet, nth(1, ins)) &&
			(!(alHas(copyM, nth(1, ins)))) &&
			alTruthy(func() any {
				s := nth(2, ins)
				return ((s == 0) || (s == 1) || (s == 2) || (s == 6) || (s == 7) || (s == 8) || (s == 9))
			}())) {
			return xaBeX64CcwPeelEntryCopies(alTail(xs), csSet, alPut(copyM, nth(1, ins), nth(2, ins)))
		} else {
			return alCons(copyM, xs)
		}
	}
}

// Verify `cold-ir` contains at least one `call` and no nested frame ops, catch/MV ops, or indirect jumps.
func xaBeX64CcwCheckCold(xs any, hasCall any) any {
	if (xs == nil) {
		return hasCall
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 9) {
			return xaBeX64CcwCheckCold(alTail(xs), true)
		} else if ((op == 53) ||
			(op == 59) ||
			(op == 60) ||
			(op == 103) ||
			(op == 104) ||
			alEqual(ins, []any{18, 5}) ||
			alEqual(ins, []any{1, 5, 4}) ||
			((op == 71) && ((nth(1, ins) == 208) || (nth(1, ins) == 224))) ||
			((op == 70) && (nth(2, ins) == 224))) {
			return nil
		} else {
			return xaBeX64CcwCheckCold(alTail(xs), hasCall)
		}
	}
}

// Match a canonical epilogue `[restore each (cs . off) in cs-offs]; (1 4 5); (19 5); (21)` at the head of `xs`,
// returning `(cons t tail-after-ret)` or nil on mismatch (wrapping in a pair so an empty tail `nil` is truthy).
func xaBeX64CcwMatchEpi(xs any, csOffs any) any {
	if pairp(csOffs) {
		if (pairp(xs) && alEqual(alHead(xs), []any{2, alHead(alHead(csOffs)), 5, alTail(alHead(csOffs))})) {
			return xaBeX64CcwMatchEpi(alTail(xs), alTail(csOffs))
		} else {
			return nil
		}
	} else if (pairp(xs) &&
		alEqual(alHead(xs), []any{1, 4, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(nth(1, xs), []any{19, 5}) &&
		pairp(alTail(alTail(xs))) &&
		alEqual(nth(2, xs), []any{21})) {
		return alCons(true, alTail(alTail(alTail(xs))))
	} else {
		return nil
	}
}

// Return the 16-bit bitmask of GPRs read or written by a non-call, non-frame instruction, or -1 if disallowed.
func xaBeX64CcwInsGprMask(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 5, 6, 7, 8, 51, 191, 150:
		return 0
	case 4, 10, 11, 12, 13, 15, 16, 31, 32, 33, 34, 35, 36, 61, 62, 70, 137, 183, 138, 207, 141:
		return alWrap(alShl(1, nth(1, ins)))
	case 17, 71, 79, 92, 140:
		return alWrap(alShl(1, nth(2, ins)))
	case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 77, 78, 189, 139, 163:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 2, 14, 38, 135, 143, 245, 261:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(2, ins))))
	case 3, 39, 136, 144:
		return (alWrap(alShl(1, nth(1, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 142:
		return alWrap(alShl(1, nth(1, ins)))
	case 76, 145:
		return (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins))))
	case 40, 42, 44, 187, 120, 148, 246, 247:
		return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	case 41, 43, 45, 188, 190, 248:
		return (alWrap(alShl(1, nth(1, ins))) | (alWrap(alShl(1, nth(2, ins))) | alWrap(alShl(1, nth(3, ins)))))
	default:
		return -1
	}
}

// Validate `hot-body` (after entry param copies): zero calls, only canonical epilogue `ret` exits, only aligned 8B
// raw `[rbp-off]` slots below `gc-floor`, and collect `(list used-mask raw-slot-map hc-tgt-map)` or nil on bail.
func xaBeX64CcwScanHot(xs any, csOffs any, gcFloor any, coldLbls any, hotLbls any, usedM any, rawM any, hcM any) any {
	if (xs == nil) {
		return []any{usedM, rawM, hcM}
	} else {
		epiRes := xaBeX64CcwMatchEpi(xs, csOffs)
		if (!(epiRes == nil)) {
			return xaBeX64CcwScanHot(alTail(epiRes), csOffs, gcFloor, coldLbls, hotLbls, (usedM | 1), rawM, hcM)
		} else {
			ins := alHead(xs)
			op := alHead(ins)
			if ((op == 9) ||
				(op == 21) ||
				(op == 59) ||
				(op == 60) ||
				(op == 75) ||
				(op == 186) ||
				((op == 71) && ((nth(1, ins) == 208) || (nth(1, ins) == 224))) ||
				((op == 70) && (nth(2, ins) == 224))) {
				return nil
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if alHas(coldLbls, tgt) {
					return xaBeX64CcwScanHot(
						alTail(xs),
						csOffs,
						gcFloor,
						coldLbls,
						hotLbls,
						usedM,
						rawM,
						alPut(hcM, tgt, true),
					)
				} else if alHas(hotLbls, tgt) {
					return xaBeX64CcwScanHot(alTail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, hcM)
				} else {
					return nil
				}
			} else if ((op == 7) || (op == 8)) {
				tgt := nth(1, ins)
				if alHas(coldLbls, tgt) {
					return xaBeX64CcwScanHot(
						alTail(xs),
						csOffs,
						gcFloor,
						coldLbls,
						hotLbls,
						usedM,
						rawM,
						alPut(hcM, tgt, true),
					)
				} else if alHas(hotLbls, tgt) {
					return xaBeX64CcwScanHot(alTail(xs), csOffs, gcFloor, coldLbls, hotLbls, usedM, rawM, hcM)
				} else {
					return nil
				}
			} else if ((op == 2) && (nth(2, ins) == 5)) {
				r := nth(1, ins)
				off := nth(3, ins)
				if ((off < gcFloor) && ((off & 7) == 0) && (!(r == 4)) && (!(r == 5))) {
					return xaBeX64CcwScanHot(
						alTail(xs),
						csOffs,
						gcFloor,
						coldLbls,
						hotLbls,
						(usedM | alWrap(alShl(1, r))),
						alPut(rawM, off, true),
						hcM,
					)
				} else {
					return nil
				}
			} else if ((op == 3) && (nth(1, ins) == 5)) {
				off := nth(2, ins)
				r := nth(3, ins)
				if ((off < gcFloor) && ((off & 7) == 0) && (!(r == 4)) && (!(r == 5))) {
					return xaBeX64CcwScanHot(
						alTail(xs),
						csOffs,
						gcFloor,
						coldLbls,
						hotLbls,
						(usedM | alWrap(alShl(1, r))),
						alPut(rawM, off, true),
						hcM,
					)
				} else {
					return nil
				}
			} else if ((op == 142) && (nth(1, ins) == 5)) {
				off := nth(2, ins)
				if ((off < gcFloor) && ((off & 7) == 0)) {
					return xaBeX64CcwScanHot(
						alTail(xs),
						csOffs,
						gcFloor,
						coldLbls,
						hotLbls,
						usedM,
						alPut(rawM, off, true),
						hcM,
					)
				} else {
					return nil
				}
			} else {
				gm := xaBeX64CcwInsGprMask(ins)
				if ((gm < 0) || (!((gm & 48) == 0))) {
					return nil
				} else {
					return xaBeX64CcwScanHot(alTail(xs), csOffs, gcFloor, coldLbls, hotLbls, (usedM | gm), rawM, hcM)
				}
			}
		}
	}
}

// Assign free caller-saved GPRs to every saved callee-saved register in `cs-offs` (reusing untouched entry-copy
// argument registers first so entry moves disappear completely); returns `(list cs-remap taken-m)` or nil.
func xaBeX64CcwAssignCs(csOffs any, entryCopyM any, usedM any, entryArgM any, takenM any, csRemap any) any {
	if (csOffs == nil) {
		return []any{csRemap, takenM}
	} else {
		cs := alHead(alHead(csOffs))
		pref := alGet(entryCopyM, cs)
		prefOk := ((!(pref == nil)) && (((usedM | takenM) & alWrap(alShl(1, pref))) == 0))
		pick := func() any { if alTruthy(prefOk) { return pref }; return xaBeX64LvPickFreeSc(-1, (usedM | (entryArgM | takenM)), []any{10, 8, 9, 7, 6, 2, 1}) }()
		if (pick < 0) {
			return nil
		} else {
			return xaBeX64CcwAssignCs(
				alTail(csOffs),
				entryCopyM,
				usedM,
				entryArgM,
				(takenM | alWrap(alShl(1, pick))),
				alPut(csRemap, cs, pick),
			)
		}
	}
}

// Assign free caller-saved GPRs to every raw `[rbp-off]` slot in `raw-offs`; returns `raw-remap` (`off -> reg`) or nil.
func xaBeX64CcwAssignRaw(rawOffs any, usedM any, entryArgM any, takenM any, rawRemap any) any {
	if (rawOffs == nil) {
		return rawRemap
	} else {
		off := alHead(rawOffs)
		pick := xaBeX64LvPickFreeSc(-1, (usedM | (entryArgM | takenM)), []any{8, 9, 10, 7, 6, 2, 1})
		if (pick < 0) {
			return nil
		} else {
			return xaBeX64CcwAssignRaw(
				alTail(rawOffs),
				usedM,
				entryArgM,
				(takenM | alWrap(alShl(1, pick))),
				alPut(rawRemap, off, pick),
			)
		}
	}
}

// Check that every cold target in `hc-m` is flags-dead on entry (safe after `pro-frame`'s `sub rsp`).
func xaBeX64CcwColdFdeadOkP(xs any, hcM any) any {
	if (xs == nil) {
		return true
	} else if ((alHead(alHead(xs)) == 0) && alHas(hcM, nth(1, alHead(xs)))) {
		return alAnd(
			xaBeX64PeepFlagsDeadNextP(alTail(xs), nil, 12),
			func() any {
				return xaBeX64CcwColdFdeadOkP(alTail(xs), hcM)
			},
		)
	} else {
		return xaBeX64CcwColdFdeadOkP(alTail(xs), hcM)
	}
}

// Allocate `.Lhc_` hot-to-cold bridge labels for every target label in `tgts`.
func xaBeX64CcwAllocHc(tgts any, m any, cmod any) any {
	if (tgts == nil) {
		return alCons(m, cmod)
	} else {
		lp := xaCmodLabel(".Lhc_", cmod)
		return xaBeX64CcwAllocHc(alTail(tgts), alPut(m, alHead(tgts), alHead(lp)), alTail(lp))
	}
}

// Return true when `r11` (bit 2048) is provably dead on entry to `xs` (checked conservatively via straight-line
// kills/exits and `lv-in` at branch/label targets).
func xaBeX64CcwR11DeadP(xs any, lvL2b any, lvIn any, fuel any) any {
	if ((fuel <= 0) || (xs == nil)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (op == 21) {
			return true
		} else if ((op == 0) || (op == 7) || (op == 8)) {
			bid := alGet(lvL2b, nth(1, ins))
			return ((!(bid == nil)) && ((xaBeX64LvGet(lvIn, bid) & 2048) == 0))
		} else if ((op == 5) || (op == 6)) {
			bid := alGet(lvL2b, nth(2, ins))
			return alAnd(
				(!(bid == nil)),
				func() any {
					return alAnd(
						((xaBeX64LvGet(lvIn, bid) & 2048) == 0),
						func() any {
							return xaBeX64CcwR11DeadP(alTail(xs), lvL2b, lvIn, alWrap((fuel - 1)))
						},
					)
				},
			)
		} else if (((op == 4) || (op == 15) || (op == 16) || (op == 70)) && (nth(1, ins) == 11)) {
			return true
		} else if (((op == 1) ||
				(op == 2) ||
				(op == 14) ||
				(op == 38) ||
				(op == 135) ||
				(op == 143) ||
				(op == 245) ||
				(op == 261)) &&
			(nth(1, ins) == 11) &&
			(!(nth(2, ins) == 11))) {
			return true
		} else if ((op == 163) && (nth(1, ins) == 11) && (nth(2, ins) == 11)) {
			return true
		} else {
			gm := xaBeX64CcwInsGprMask(ins)
			if ((gm >= 0) && ((gm & 2048) == 0)) {
				return xaBeX64CcwR11DeadP(alTail(xs), lvL2b, lvIn, alWrap((fuel - 1)))
			} else {
				return nil
			}
		}
	}
}

// Compute the union of `lv-in` register bitmasks across all cold entry labels in `tgts` (65535 if any is missing).
func xaBeX64CcwColdLiveU(tgts any, lvL2b any, lvIn any, acc any) any {
	if (tgts == nil) {
		return acc
	} else {
		bid := alGet(lvL2b, alHead(tgts))
		if (bid == nil) {
			return 65535
		} else {
			return xaBeX64CcwColdLiveU(alTail(tgts), lvL2b, lvIn, (acc | xaBeX64LvGet(lvIn, bid)))
		}
	}
}

// Compute the 16-bit mask of all hot caller-saved registers assigned in map `m`.
func xaBeX64CcwValsMask(ks any, m any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeX64CcwValsMask(alTail(ks), m, (acc | alWrap(alShl(1, alGet(m, alHead(ks))))))
	}
}

// Rewrite `hot-body` to run 100% frameless: drop canonical epilogues, remap `cs -> hot[cs]`, promote raw slots to
// their assigned caller-saved GPRs (folding `(2 11 5 off) (10 11 imm)` into `(10 hot[off] imm)` when `r11` is dead),
// and redirect cold branches to `.Lhc_` bridges.
func xaBeX64CcwRwHot(xs any, csOffs any, csRemap any, rawRemap any, hcLblM any, lvL2b any, lvIn any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		epiRes := xaBeX64CcwMatchEpi(xs, csOffs)
		if (!(epiRes == nil)) {
			return xaBeX64CcwRwHot(
				alTail(epiRes),
				csOffs,
				csRemap,
				rawRemap,
				hcLblM,
				lvL2b,
				lvIn,
				alCons([]any{21}, acc),
			)
		} else {
			ins := alHead(xs)
			op := alHead(ins)
			if (((op == 5) || (op == 6)) && alHas(hcLblM, nth(2, ins))) {
				return xaBeX64CcwRwHot(
					alTail(xs),
					csOffs,
					csRemap,
					rawRemap,
					hcLblM,
					lvL2b,
					lvIn,
					alCons([]any{op, nth(1, ins), alGet(hcLblM, nth(2, ins))}, acc),
				)
			} else if (((op == 7) || (op == 8)) && alHas(hcLblM, nth(1, ins))) {
				return xaBeX64CcwRwHot(
					alTail(xs),
					csOffs,
					csRemap,
					rawRemap,
					hcLblM,
					lvL2b,
					lvIn,
					alCons([]any{op, alGet(hcLblM, nth(1, ins))}, acc),
				)
			} else if ((op == 3) && (nth(1, ins) == 5) && alHas(rawRemap, nth(2, ins))) {
				hr := alGet(rawRemap, nth(2, ins))
				sr := xaBeX64RcsR(nth(3, ins), csRemap)
				return xaBeX64CcwRwHot(
					alTail(xs),
					csOffs,
					csRemap,
					rawRemap,
					hcLblM,
					lvL2b,
					lvIn,
					func() any { if (hr == sr) { return acc }; return alCons([]any{1, hr, sr}, acc) }(),
				)
			} else if ((op == 142) && (nth(1, ins) == 5) && alHas(rawRemap, nth(2, ins))) {
				return xaBeX64CcwRwHot(
					alTail(xs),
					csOffs,
					csRemap,
					rawRemap,
					hcLblM,
					lvL2b,
					lvIn,
					alCons([]any{4, alGet(rawRemap, nth(2, ins)), nth(3, ins)}, acc),
				)
			} else if ((op == 2) && (nth(2, ins) == 5) && alHas(rawRemap, nth(3, ins))) {
				dr := xaBeX64RcsR(nth(1, ins), csRemap)
				hr := alGet(rawRemap, nth(3, ins))
				if ((dr == 11) &&
					pairp(alTail(xs)) &&
					(alHead(alHead(alTail(xs))) == 10) &&
					(nth(1, alHead(alTail(xs))) == 11) &&
					alTruthy(xaBeX64CcwR11DeadP(alTail(alTail(xs)), lvL2b, lvIn, 16))) {
					return xaBeX64CcwRwHot(
						alTail(alTail(xs)),
						csOffs,
						csRemap,
						rawRemap,
						hcLblM,
						lvL2b,
						lvIn,
						alCons([]any{10, hr, nth(2, alHead(alTail(xs)))}, acc),
					)
				} else {
					return xaBeX64CcwRwHot(
						alTail(xs),
						csOffs,
						csRemap,
						rawRemap,
						hcLblM,
						lvL2b,
						lvIn,
						func() any { if (dr == hr) { return acc }; return alCons([]any{1, dr, hr}, acc) }(),
					)
				}
			} else {
				rw := xaBeX64RcsSubstIns(ins, csRemap)
				return xaBeX64CcwRwHot(
					alTail(xs),
					csOffs,
					csRemap,
					rawRemap,
					hcLblM,
					lvL2b,
					lvIn,
					func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
				)
			}
		}
	}
}

// Compute the 16-bit mask of all callee-saved registers present in `cs-offs`.
func xaBeX64CcwCsMask(csOffs any, acc any) any {
	if (csOffs == nil) {
		return acc
	} else {
		return xaBeX64CcwCsMask(alTail(csOffs), (acc | alWrap(alShl(1, alHead(alHead(csOffs))))))
	}
}

// Return `(cons must-dm may-dm)` for one instruction masked to `cs-all-m` (conditional or unmodeled ops update may-only).
func xaBeX64CcwInsCsDef(ins any, csAllM any) any {
	op := alHead(ins)
	if ((op == 76) || (op == 140) || (op == 145)) {
		return alCons(0, (alWrap(alShl(1, nth(2, ins))) & csAllM))
	} else {
		dm := xaBeX64RcsDefMask(ins, nil)
		if (dm == 65535) {
			return alCons(0, csAllM)
		} else {
			m := (dm & csAllM)
			return alCons(m, m)
		}
	}
}

// Propagate one `(must, may)` state into a target label map entry, returning `(list reach-m must-m may-m chg)`.
func xaBeX64CcwDefEdge(lbl any, curMust any, curMay any, reachM any, mustM any, mayM any, chg any) any {
	if (!(alHas(reachM, lbl))) {
		return []any{alPut(reachM, lbl, true), alPut(mustM, lbl, curMust), alPut(mayM, lbl, curMay), true}
	} else {
		om := alGet(mustM, lbl)
		oy := alGet(mayM, lbl)
		nm := (om & curMust)
		ny := (oy | curMay)
		if ((nm == om) && (ny == oy)) {
			return []any{reachM, mustM, mayM, chg}
		} else {
			return []any{reachM, alPut(mustM, lbl, nm), alPut(mayM, lbl, ny), true}
		}
	}
}

// Seed `reach-m`/`must-m`/`may-m` for cold-to-hot return labels in `ch-ks` (each `.Lch_` restores all GC roots).
func xaBeX64CcwDefSeedCh(chKs any, csAllM any, reachM any, mustM any, mayM any) any {
	if (chKs == nil) {
		return []any{reachM, mustM, mayM}
	} else {
		lh := alHead(chKs)
		return xaBeX64CcwDefSeedCh(
			alTail(chKs),
			csAllM,
			alPut(reachM, lh, true),
			alPut(mustM, lh, csAllM),
			alPut(mayM, lh, csAllM),
		)
	}
}

// Run one forward pass over `hot-body` propagating must-def and may-def masks across hot labels and `.Lhc_` edges.
func xaBeX64CcwDefPass(xs any, csOffs any, csAllM any, coldLbls any, hotLbls any, reachM any, mustM any, mayM any, hcR any, hcM any, hcY any, reached any, curM any, curY any, chg any) any {
	if (xs == nil) {
		return []any{reachM, mustM, mayM, hcR, hcM, hcY, chg}
	} else {
		epiRes := xaBeX64CcwMatchEpi(xs, csOffs)
		if (!(epiRes == nil)) {
			return xaBeX64CcwDefPass(
				alTail(epiRes),
				csOffs,
				csAllM,
				coldLbls,
				hotLbls,
				reachM,
				mustM,
				mayM,
				hcR,
				hcM,
				hcY,
				nil,
				0,
				0,
				chg,
			)
		} else {
			ins := alHead(xs)
			op := alHead(ins)
			if (op == 0) {
				lbl := nth(1, ins)
				u := func() any { if alTruthy(reached) { return xaBeX64CcwDefEdge(lbl, curM, curY, reachM, mustM, mayM, chg) }; return []any{reachM, mustM, mayM, chg} }()
				r1 := nth(0, u)
				m1 := nth(1, u)
				y1 := nth(2, u)
				c1 := nth(3, u)
				nr := alHas(r1, lbl)
				return xaBeX64CcwDefPass(
					alTail(xs),
					csOffs,
					csAllM,
					coldLbls,
					hotLbls,
					r1,
					m1,
					y1,
					hcR,
					hcM,
					hcY,
					nr,
					func() any { if alTruthy(nr) { return alGet(m1, lbl) }; return 0 }(),
					func() any { if alTruthy(nr) { return alGet(y1, lbl) }; return 0 }(),
					c1,
				)
			} else if (!alTruthy(reached)) {
				return xaBeX64CcwDefPass(
					alTail(xs),
					csOffs,
					csAllM,
					coldLbls,
					hotLbls,
					reachM,
					mustM,
					mayM,
					hcR,
					hcM,
					hcY,
					nil,
					0,
					0,
					chg,
				)
			} else if ((op == 5) || (op == 6)) {
				tgt := nth(2, ins)
				if alHas(coldLbls, tgt) {
					u := xaBeX64CcwDefEdge(tgt, curM, curY, hcR, hcM, hcY, chg)
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						reachM,
						mustM,
						mayM,
						nth(0, u),
						nth(1, u),
						nth(2, u),
						true,
						curM,
						curY,
						nth(3, u),
					)
				} else if alHas(hotLbls, tgt) {
					u := xaBeX64CcwDefEdge(tgt, curM, curY, reachM, mustM, mayM, chg)
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						nth(0, u),
						nth(1, u),
						nth(2, u),
						hcR,
						hcM,
						hcY,
						true,
						curM,
						curY,
						nth(3, u),
					)
				} else {
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						reachM,
						mustM,
						mayM,
						hcR,
						hcM,
						hcY,
						true,
						curM,
						curY,
						chg,
					)
				}
			} else if ((op == 7) || (op == 8)) {
				tgt := nth(1, ins)
				if alHas(coldLbls, tgt) {
					u := xaBeX64CcwDefEdge(tgt, curM, curY, hcR, hcM, hcY, chg)
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						reachM,
						mustM,
						mayM,
						nth(0, u),
						nth(1, u),
						nth(2, u),
						nil,
						0,
						0,
						nth(3, u),
					)
				} else if alHas(hotLbls, tgt) {
					u := xaBeX64CcwDefEdge(tgt, curM, curY, reachM, mustM, mayM, chg)
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						nth(0, u),
						nth(1, u),
						nth(2, u),
						hcR,
						hcM,
						hcY,
						nil,
						0,
						0,
						nth(3, u),
					)
				} else {
					return xaBeX64CcwDefPass(
						alTail(xs),
						csOffs,
						csAllM,
						coldLbls,
						hotLbls,
						reachM,
						mustM,
						mayM,
						hcR,
						hcM,
						hcY,
						nil,
						0,
						0,
						chg,
					)
				}
			} else if ((op == 21) || (op == 60) || (op == 75)) {
				return xaBeX64CcwDefPass(
					alTail(xs),
					csOffs,
					csAllM,
					coldLbls,
					hotLbls,
					reachM,
					mustM,
					mayM,
					hcR,
					hcM,
					hcY,
					nil,
					0,
					0,
					chg,
				)
			} else {
				d := xaBeX64CcwInsCsDef(ins, csAllM)
				return xaBeX64CcwDefPass(
					alTail(xs),
					csOffs,
					csAllM,
					coldLbls,
					hotLbls,
					reachM,
					mustM,
					mayM,
					hcR,
					hcM,
					hcY,
					true,
					(curM | alHead(d)),
					(curY | alTail(d)),
					chg,
				)
			}
		}
	}
}

// Iterate the forward must-def/may-def pass on `hot-body` to fixpoint (bounded by `fuel`); returns `(list hc-r hc-m hc-y)` or nil.
func xaBeX64CcwDefFix(hotBody any, csOffs any, csAllM any, coldLbls any, hotLbls any, reachM any, mustM any, mayM any, hcR any, hcM any, hcY any, fuel any) any {
	if (fuel <= 0) {
		return nil
	} else {
		r := xaBeX64CcwDefPass(
			hotBody,
			csOffs,
			csAllM,
			coldLbls,
			hotLbls,
			reachM,
			mustM,
			mayM,
			hcR,
			hcM,
			hcY,
			true,
			0,
			0,
			nil,
		)
		if alTruthy(nth(6, r)) {
			return xaBeX64CcwDefFix(
				hotBody,
				csOffs,
				csAllM,
				coldLbls,
				hotLbls,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
				nth(4, r),
				nth(5, r),
				alWrap((fuel - 1)),
			)
		} else {
			return []any{nth(3, r), nth(4, r), nth(5, r)}
		}
	}
}

// Verify no `.Lhc_` bridge has a live `cs` root that is only partially defined across incoming hot paths (`may && !must`).
func xaBeX64CcwHcDefsOkP(tgts any, csAllM any, lblToBid any, liveInM any, hcR any, hcM any, hcY any) any {
	if (tgts == nil) {
		return true
	} else {
		lc := alHead(tgts)
		bid := alGet(lblToBid, lc)
		lr0 := func() any { if (bid == nil) { return nil }; return xaBeX64LvGet(liveInM, bid) }()
		liveLc := func() any { if (lr0 == nil) { return 65535 }; return lr0 }()
		mustLc := func() any { if alHas(hcR, lc) { return alGet(hcM, lc) }; return 0 }()
		mayLc := func() any { if alHas(hcR, lc) { return alGet(hcY, lc) }; return 0 }()
		partial := ((liveLc & csAllM) & (mayLc & (mustLc ^ 65535)))
		if (partial == 0) {
			return xaBeX64CcwHcDefsOkP(alTail(tgts), csAllM, lblToBid, liveInM, hcR, hcM, hcY)
		} else {
			return nil
		}
	}
}

// Emit `.Lhc_` hot-to-cold bridge stubs: run `pro-frame`, populate live and definitely-defined `cs` roots from `hot[cs]`
// (or tagged nil 7 when dead or never written on hot paths into `Lc` for GC safety), spill promoted raw regs, and jump to `Lc`.
func xaBeX64CcwHcCsMoves(csOffs any, csRemap any, liveLc any, mustLc any, acc any) any {
	if (csOffs == nil) {
		return acc
	} else {
		cs := alHead(alHead(csOffs))
		bit := alWrap(alShl(1, cs))
		copyP := ((!((liveLc & bit) == 0)) && (!((mustLc & bit) == 0)))
		return xaBeX64CcwHcCsMoves(
			alTail(csOffs),
			csRemap,
			liveLc,
			mustLc,
			alCons(func() any { if alTruthy(copyP) { return []any{1, cs, alGet(csRemap, cs)} }; return []any{4, cs, 7} }(), acc),
		)
	}
}

// Emit raw-slot spill stores `(3 5 off hot[off])` inside a `.Lhc_` bridge stub.
func xaBeX64CcwHcRawMoves(rawOffs any, rawRemap any, acc any) any {
	if (rawOffs == nil) {
		return acc
	} else {
		off := alHead(rawOffs)
		return xaBeX64CcwHcRawMoves(
			alTail(rawOffs),
			rawRemap,
			alCons([]any{3, 5, off, alGet(rawRemap, off)}, acc),
		)
	}
}

// Build all `.Lhc_` hot-to-cold bridge stubs for targets in `tgts`.
func xaBeX64CcwBuildHc(tgts any, proFrame any, csOffs any, csRemap any, rawOffs any, rawRemap any, hcLblM any, lblToBid any, liveInM any, hcR any, hcM any, acc any) any {
	if (tgts == nil) {
		return reverse(acc)
	} else {
		lc := alHead(tgts)
		bid := alGet(lblToBid, lc)
		lr0 := func() any { if (bid == nil) { return nil }; return xaBeX64LvGet(liveInM, bid) }()
		a3 := xaBeX64CcwHcRawMoves(
			rawOffs,
			rawRemap,
			xaBeX64CcwHcCsMoves(
				csOffs,
				csRemap,
				func() any { if (lr0 == nil) { return 65535 }; return lr0 }(),
				func() any { if alHas(hcR, lc) { return alGet(hcM, lc) }; return 0 }(),
				xaRevPrepend(proFrame, alCons([]any{0, alGet(hcLblM, lc)}, acc)),
			),
		)
		return xaBeX64CcwBuildHc(
			alTail(tgts),
			proFrame,
			csOffs,
			csRemap,
			rawOffs,
			rawRemap,
			hcLblM,
			lblToBid,
			liveInM,
			hcR,
			hcM,
			alCons([]any{7, lc}, a3),
		)
	}
}

// Rewrite `cold-ir` redirecting every jump/jcc targeting a hot label `Lh` to a shared `.Lch_` return-to-hot bridge.
func xaBeX64CcwRwCold(xs any, hotLbls any, chM any, cmod any, acc any) any {
	if (xs == nil) {
		return []any{reverse(acc), chM, cmod}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		jccP := ((op == 5) || (op == 6))
		lh := func() any {
			if alTruthy(jccP) {
				return nth(2, ins)
			} else if ((op == 7) || (op == 8)) {
				return nth(1, ins)
			} else {
				return nil
			}
		}()
		if ((!(lh == nil)) && alHas(hotLbls, lh)) {
			hasP := alHas(chM, lh)
			lp := func() any { if alTruthy(hasP) { return alCons(alGet(chM, lh), cmod) }; return xaCmodLabel(".Lch_", cmod) }()
			blbl := alHead(lp)
			return xaBeX64CcwRwCold(
				alTail(xs),
				hotLbls,
				func() any { if alTruthy(hasP) { return chM }; return alPut(chM, lh, blbl) }(),
				alTail(lp),
				alCons(func() any { if alTruthy(jccP) { return []any{op, nth(1, ins), blbl} }; return []any{op, blbl} }(), acc),
			)
		} else {
			return xaBeX64CcwRwCold(alTail(xs), hotLbls, chM, cmod, alCons(ins, acc))
		}
	}
}

// Emit cold-to-hot moves `(1 hot[cs] cs)` inside a `.Lch_` bridge stub (flag-free).
func xaBeX64CcwChCsMoves(csOffs any, csRemap any, acc any) any {
	if (csOffs == nil) {
		return acc
	} else {
		cs := alHead(alHead(csOffs))
		return xaBeX64CcwChCsMoves(alTail(csOffs), csRemap, alCons([]any{1, alGet(csRemap, cs), cs}, acc))
	}
}

// Emit cold-to-hot raw slot reloads `(2 hot[off] 5 off)` inside a `.Lch_` bridge stub (flag-free).
func xaBeX64CcwChRawMoves(rawOffs any, rawRemap any, acc any) any {
	if (rawOffs == nil) {
		return acc
	} else {
		off := alHead(rawOffs)
		return xaBeX64CcwChRawMoves(
			alTail(rawOffs),
			rawRemap,
			alCons([]any{2, alGet(rawRemap, off), 5, off}, acc),
		)
	}
}

// Emit canonical callee-saved restores `(2 cs 5 save-off)` inside a `.Lch_` bridge stub (flag-free).
func xaBeX64CcwChRestores(csOffs any, acc any) any {
	if (csOffs == nil) {
		return acc
	} else {
		p := alHead(csOffs)
		return xaBeX64CcwChRestores(alTail(csOffs), alCons([]any{2, alHead(p), 5, alTail(p)}, acc))
	}
}

// Build all `.Lch_` cold-to-hot return bridge stubs (100% flag-preserving: moves + restores + mov rsp,rbp + pop rbp).
func xaBeX64CcwBuildCh(lhs any, chM any, csOffs any, csRemap any, rawOffs any, rawRemap any, acc any) any {
	if (lhs == nil) {
		return reverse(acc)
	} else {
		lh := alHead(lhs)
		blbl := alGet(chM, lh)
		a4 := xaBeX64CcwChRestores(
			csOffs,
			xaBeX64CcwChRawMoves(
				rawOffs,
				rawRemap,
				xaBeX64CcwChCsMoves(csOffs, csRemap, alCons([]any{0, blbl}, acc)),
			),
		)
		return xaBeX64CcwBuildCh(
			alTail(lhs),
			chM,
			csOffs,
			csRemap,
			rawOffs,
			rawRemap,
			alCons([]any{7, lh}, alCons([]any{19, 5}, alCons([]any{1, 4, 5}, a4))),
		)
	}
}

// Drop running-count `[rbp-8]` header stores `(142 5 -8 _)` from `cold-ir` once `.Lhc_` pushes full `n-tot`.
// local
func xaBeX64CcwStripHdrSt(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaBeX64CcwStripHdrSt(
			alTail(xs),
			func() any { if ((alHead(ins) == 142) && (nth(1, ins) == 5) && (nth(2, ins) == -8)) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Verify fail-closed that cold-only extra GC slots `[gc-floor .. extra-hi)` in `cold-ir` are never read before
// being written in the same straight-line cold block and that every cold `call` has `[rbp-8]` updated to cover them.
func xaBeX64CcwColdGcsOkP(xs any, gcFloor any, extraHi any, wrM any, maxK any, curHdr any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 0) || (op == 7) || (op == 8) || (op == 21) || (op == 75)) {
			return xaBeX64CcwColdGcsOkP(alTail(xs), gcFloor, extraHi, map[any]any{}, 0, 0)
		} else if ((op == 142) && (nth(1, ins) == 5) && (nth(2, ins) == -8) && numberp(nth(3, ins))) {
			return xaBeX64CcwColdGcsOkP(alTail(xs), gcFloor, extraHi, wrM, maxK, nth(3, ins))
		} else if ((op == 3) && (nth(1, ins) == 5) && (nth(2, ins) == -8)) {
			return nil
		} else if (((op == 3) || (op == 142)) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) >= gcFloor) &&
			(nth(2, ins) < extraHi)) {
			off := nth(2, ins)
			k := alWrap((alWrap(alDiv(alWrap((0 - off)), 8)) - 1))
			return xaBeX64CcwColdGcsOkP(
				alTail(xs),
				gcFloor,
				extraHi,
				alPut(wrM, off, true),
				func() any { if (k > maxK) { return k }; return maxK }(),
				curHdr,
			)
		} else if (((op == 2) || (op == 38) || (op == 135) || (op == 143) || (op == 245) || (op == 261)) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) >= gcFloor) &&
			(nth(3, ins) < extraHi)) {
			if alHas(wrM, nth(3, ins)) {
				return xaBeX64CcwColdGcsOkP(alTail(xs), gcFloor, extraHi, wrM, maxK, curHdr)
			} else {
				return nil
			}
		} else if ((op == 9) && (maxK > 0) && (curHdr < maxK)) {
			return nil
		} else if alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 14:
				return ((nth(2, ins) == 5) && (nth(3, ins) >= gcFloor) && (nth(3, ins) < extraHi))
			case 39, 72, 73, 74, 96, 98, 115, 136, 144, 151:
				return (nth(1, ins) == 5)
			case 81, 95, 97, 114:
				return (nth(2, ins) == 5)
			case 40, 42, 44, 120, 148, 187, 196, 197, 210:
				return ((nth(2, ins) == 5) || (nth(3, ins) == 5))
			case 41, 43, 45, 188, 190, 211:
				return ((nth(1, ins) == 5) || (nth(2, ins) == 5))
			default:
				return nil
			}
		}()) {
			return nil
		} else {
			return xaBeX64CcwColdGcsOkP(alTail(xs), gcFloor, extraHi, wrM, maxK, curHdr)
		}
	}
}

// Cold-call frameless hot-path shrink-wrapping: for functions whose `call` instructions live exclusively in the
// out-of-line cold suffix (`gcd-cold-m`), remap callee-saved roots and raw slots in the call-free hot path into free
// caller-saved GPRs, run the hot path 100% frameless, and construct/tear down the canonical counted/uncounted frame
// strictly on hot<->cold bridge edges (supporting zero-CS and cold-safepoint GC save-slot frames).
func xaBeX64ColdCallWrap(ir any, airLFn any, fr any, gcdColdM any, cloSelfVids any, hasJtblP any, hasFpGetP any, callArityM any, cmod any) any {
	if ((ir == nil) ||
		alTruthy(xaBeX64FrFramelessP(fr)) ||
		(gcdColdM == nil) ||
		(alLen(gcdColdM) == 0) ||
		alTruthy(hasJtblP) ||
		alTruthy(hasFpGetP) ||
		(!(xaBeX64FrProfFid(fr) == nil)) ||
		alTruthy(xaBeX64FrHasSimd(fr)) ||
		(xaBeX64FrAllocaBase(fr) < 0) ||
		pairp(cloSelfVids) ||
		((!(airLFn == nil)) &&
			alTruthy(func() any {
				rg := xaBeX64RetGprCount(xaAirFnRets(airLFn), 0)
				return ((rg >= 2) &&
					(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airLFn), "raw-mv")) &&
						(rg <= 4) &&
						(xaBeX64FrSavedRoots(fr) == nil))))
			}())) ||
		((!(cmod == nil)) && alTruthy(xaTgtWin64AbiP(xaCmodTargetDesc(cmod)))) ||
		alTruthy(xaCmodSandboxP(cmod))) {
		return alCons(ir, cmod)
	} else {
		pk := xaBeX64CountParamsKinds(xaAirFnParams(airLFn), 0, 0)
		gcnt := alHead(pk)
		sc := func() any { if (gcnt <= 6) { return xaBeX64CcwSplitCold(ir, gcdColdM, nil) }; return nil }()
		if (sc == nil) {
			return alCons(ir, cmod)
		} else {
			hotIr := alHead(sc)
			coldIr := alTail(sc)
			if (!(alTruthy(xaBeX64CcwCheckCold(coldIr, nil)))) {
				return alCons(ir, cmod)
			} else {
				sp := xaBeX64CcwSplitPro(hotIr, 0, nil, nil, 0, nil)
				if (sp == nil) {
					return alCons(ir, cmod)
				} else {
					prePro := nth(0, sp)
					proFrame := nth(1, sp)
					hotBody := nth(2, sp)
					csOffs := nth(3, sp)
					kCs := xaListLen(csOffs)
					nTot := xaBeX64FrNTot(fr)
					unrollP := alAnd(xaBeX64FrCountedP(fr), func() any { return (nTot > kCs) })
					proUse := func() any { if alTruthy(unrollP) { return xaBeX64CcwUnrollGcdPro(proFrame, nTot, alWrap((nTot - kCs)), nil) }; return proFrame }()
					gcFloor := func() any { if alTruthy(xaBeX64FrCountedP(fr)) { return alWrap((-8 - alWrap((8 * nTot)))) }; return alWrap((-8 - alWrap((8 * kCs)))) }()
					extraGcOk := alAnd(
						(!(proUse == nil)),
						func() any {
							return alOr(
								(!alTruthy(unrollP)),
								func() any {
									return xaBeX64CcwColdGcsOkP(coldIr, gcFloor, alWrap((-8 - alWrap((8 * kCs)))), map[any]any{}, 0, 0)
								},
							)
						},
					)
					csSet := xaBeX64CcwCsSet(csOffs, map[any]any{})
					ec := xaBeX64CcwPeelEntryCopies(hotBody, csSet, map[any]any{})
					entryCopyM := alHead(ec)
					hotAfterEc := alTail(ec)
					hotLbls := xaBeX64CcwCollectLbls(hotBody, map[any]any{})
					coldLbls := xaBeX64CcwCollectLbls(coldIr, map[any]any{})
					hs := func() any {
						if alTruthy(extraGcOk) {
							return xaBeX64CcwScanHot(
								hotAfterEc,
								csOffs,
								gcFloor,
								coldLbls,
								hotLbls,
								0,
								map[any]any{},
								map[any]any{},
							)
						} else {
							return nil
						}
					}()
					if ((hs == nil) || (alLen(nth(2, hs)) == 0)) {
						return alCons(ir, cmod)
					} else {
						usedM0 := nth(0, hs)
						rawM := nth(1, hs)
						hcM := nth(2, hs)
						rg := func() any { if (airLFn == nil) { return 0 }; return xaBeX64RetGprCount(xaAirFnRets(airLFn), 0) }()
						usedM := (usedM0 | func() any {
							if (rg >= 4) {
								return 262
							} else if (rg == 3) {
								return 6
							} else if (rg == 2) {
								return 4
							} else {
								return 0
							}
						}())
						entryArgM := xaBeX64CcwEntryMask(gcnt)
						ca := xaBeX64CcwAssignCs(csOffs, entryCopyM, usedM, entryArgM, 0, map[any]any{})
						if (ca == nil) {
							return alCons(ir, cmod)
						} else {
							csRemap := nth(0, ca)
							takenM := nth(1, ca)
							rawOffs := mapKeys(rawM)
							rawRemap := xaBeX64CcwAssignRaw(rawOffs, usedM, entryArgM, takenM, map[any]any{})
							if ((rawRemap == nil) || (!(alTruthy(xaBeX64CcwColdFdeadOkP(coldIr, hcM))))) {
								return alCons(ir, cmod)
							} else {
								lvSp := xaBeX64LvSplit(ir, nil, nil, 0, nil, nil, nil, nil, nil, map[any]any{})
								lvBlksRaw := nth(0, lvSp)
								lvL2b := nth(1, lvSp)
								lvRmask := func() any {
									if (alTruthy(nth(2, lvSp)) ||
										((!(airLFn == nil)) && (xaBeX64RetGprCount(xaAirFnRets(airLFn), 0) >= 2))) {
										return 61759
									} else {
										return 61497
									}
								}()
								lvBlks := func() any { if (lvBlksRaw == nil) { return nil }; return xaBeX64LvPrepBlks(lvBlksRaw, lvL2b, callArityM, lvRmask, nil) }()
								lvIn := func() any { if (lvBlks == nil) { return nil }; return xaBeX64LvSolve(lvBlks, alLen(lvBlks)) }()
								if (lvIn == nil) {
									return alCons(ir, cmod)
								} else {
									hcTgts := mapKeys(hcM)
									allHotM := (takenM | xaBeX64CcwValsMask(rawOffs, rawRemap, 0))
									coldLu := xaBeX64CcwColdLiveU(hcTgts, lvL2b, lvIn, 0)
									if (!((coldLu & (allHotM & entryArgM)) == 0)) {
										return alCons(ir, cmod)
									} else {
										ha := xaBeX64CcwAllocHc(hcTgts, map[any]any{}, cmod)
										hcLblM := alHead(ha)
										cmod1 := alTail(ha)
										cr := xaBeX64CcwRwCold(coldIr, hotLbls, map[any]any{}, cmod1, nil)
										coldRw0 := nth(0, cr)
										chM := nth(1, cr)
										cmod2 := nth(2, cr)
										coldRw := func() any { if alTruthy(unrollP) { return xaBeX64CcwStripHdrSt(coldRw0, nil) }; return coldRw0 }()
										csAllM := xaBeX64CcwCsMask(csOffs, 0)
										seedCh := xaBeX64CcwDefSeedCh(mapKeys(chM), csAllM, map[any]any{}, map[any]any{}, map[any]any{})
										hdefs := xaBeX64CcwDefFix(
											hotBody,
											csOffs,
											csAllM,
											coldLbls,
											hotLbls,
											nth(0, seedCh),
											nth(1, seedCh),
											nth(2, seedCh),
											map[any]any{},
											map[any]any{},
											map[any]any{},
											16,
										)
										if ((hdefs == nil) ||
											(!(alTruthy(xaBeX64CcwHcDefsOkP(hcTgts, csAllM, lvL2b, lvIn, nth(0, hdefs), nth(1, hdefs), nth(2, hdefs)))))) {
											return alCons(ir, cmod)
										} else {
											hotRw := xaBeX64CcwRwHot(hotBody, csOffs, csRemap, rawRemap, hcLblM, lvL2b, lvIn, nil)
											hcBr := xaBeX64CcwBuildHc(
												hcTgts,
												proUse,
												csOffs,
												csRemap,
												rawOffs,
												rawRemap,
												hcLblM,
												lvL2b,
												lvIn,
												nth(0, hdefs),
												nth(1, hdefs),
												nil,
											)
											chBr := xaBeX64CcwBuildCh(mapKeys(chM), chM, csOffs, csRemap, rawOffs, rawRemap, nil)
											outIr := xaAppendFast(prePro, xaAppendFast(hotRw, xaAppendFast(hcBr, xaAppendFast(coldRw, chBr))))
											return alCons(outIr, cmod2)
										}
									}
								}
							}
						}
					}
				}
			}
		}
	}
}

// True when GPR `r` is one of the five x86-64 callee-saved registers (rbx, r12..r15) in a `no-tc` function.
// local
func xaBeX64CrfCsP(r any) any {
	return ((r == 3) || (r == 12) || (r == 13) || (r == 14) || (r == 15))
}

// Match consecutive prologue callee-saved stores `(3 5 off r)` (distinct cs regs, off < -8); returns `(saves . rest)`.
// local
func xaBeX64CrfMatchSaves(xs any, seen any, acc any) any {
	if (pairp(xs) &&
		pairp(alHead(xs)) &&
		(alHead(alHead(xs)) == 3) &&
		(nth(1, alHead(xs)) == 5) &&
		(nth(2, alHead(xs)) < -8) &&
		alTruthy(xaBeX64CrfCsP(nth(3, alHead(xs)))) &&
		(!(alHas(seen, nth(3, alHead(xs)))))) {
		off := nth(2, alHead(xs))
		r := nth(3, alHead(xs))
		return xaBeX64CrfMatchSaves(alTail(xs), alPut(seen, r, true), alCons(alCons(off, r), acc))
	} else {
		return alCons(reverse(acc), xs)
	}
}

// Match canonical uncounted prologue `(18 5) (1 5 4) (20 hdr) [(12 4 sub-k)] [(3 5 off r)...]`; returns `(saves . rest)` or nil.
// local
func xaBeX64CrfMatchPro(xs any) any {
	if (pairp(xs) &&
		alEqual(alHead(xs), []any{18, 5}) &&
		pairp(alTail(xs)) &&
		alEqual(alHead(alTail(xs)), []any{1, 5, 4}) &&
		pairp(alTail(alTail(xs))) &&
		pairp(alHead(alTail(alTail(xs)))) &&
		(alHead(alHead(alTail(alTail(xs)))) == 20)) {
		r0 := alTail(alTail(alTail(xs)))
		r1 := func() any { if (pairp(r0) && pairp(alHead(r0)) && (alHead(alHead(r0)) == 12) && (nth(1, alHead(r0)) == 4)) { return alTail(r0) }; return r0 }()
		return xaBeX64CrfMatchSaves(r1, map[any]any{}, nil)
	} else {
		return nil
	}
}

// Match exact epilogue restore sequence for `saves` followed by `(1 4 5) (19 5) (21)`; returns tail starting at `(21)` or nil.
// local
func xaBeX64CrfMatchEpi(xs any, saves any) any {
	if (saves == nil) {
		if (pairp(xs) &&
			alEqual(alHead(xs), []any{1, 4, 5}) &&
			pairp(alTail(xs)) &&
			alEqual(alHead(alTail(xs)), []any{19, 5}) &&
			pairp(alTail(alTail(xs))) &&
			alEqual(alHead(alTail(alTail(xs))), []any{21})) {
			return alTail(alTail(xs))
		} else {
			return nil
		}
	} else {
		sv := alHead(saves)
		if (pairp(xs) &&
			pairp(alHead(xs)) &&
			(alHead(alHead(xs)) == 2) &&
			(nth(1, alHead(xs)) == alTail(sv)) &&
			(nth(2, alHead(xs)) == 5) &&
			(nth(3, alHead(xs)) == alHead(sv))) {
			return xaBeX64CrfMatchEpi(alTail(xs), alTail(saves))
		} else {
			return xaBeX64CrfMatchEpi(xs, alTail(saves))
		}
	}
}

// True when any integer register operand of `ins` touches `rsp` (4) or `rbp` (5), or the op is stack/indirect/syscall
// or an unlisted 0-operand instruction (e.g. `cpuid` 103, `rep movs` 54/55).
// local
func xaBeX64CrfBadInsP(ins any) any {
	op := alHead(ins)
	if ((op == 0) ||
		(op == 5) ||
		(op == 6) ||
		(op == 7) ||
		(op == 8) ||
		(op == 9) ||
		(op == 21) ||
		(op == 50) ||
		(op == 51) ||
		(op == 52) ||
		(op == 75) ||
		(op == 150) ||
		(op == 186) ||
		(op == 191)) {
		return nil
	} else if ((op == 18) ||
		(op == 19) ||
		(op == 20) ||
		(op == 53) ||
		(op == 54) ||
		(op == 55) ||
		(op == 243) ||
		(op == 244) ||
		(op == 59) ||
		(op == 60) ||
		(op == 103) ||
		(alTail(ins) == nil)) {
		return true
	} else {
		return xaBeX64CrfAnySpbpP(alTail(ins), op, 1)
	}
}

// True when any GPR-typed operand position of `ins` (starting at 1-based position `p`) is 4 (`rsp`) or 5 (`rbp`).
// local
func xaBeX64CrfAnySpbpP(args any, op any, p any) any {
	if (args == nil) {
		return nil
	} else {
		a := alHead(args)
		isReg := alAnd(
			numberp(a),
			func() any {
				return func() any {
					__xar_case_k := op
					switch __xar_case_k {
					case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 139, 189, 163:
						return ((p == 1) || (p == 2))
					case 2, 14, 38, 135, 143, 245, 261:
						return ((p == 1) || (p == 2))
					case 3, 39, 136, 144, 72, 73, 74:
						return ((p == 1) || (p == 3))
					case 4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 63, 64, 65, 66, 238, 67, 70, 137, 138, 207, 141, 142, 183:
						return (p == 1)
					case 15, 16, 17:
						if (op == 17) {
							return (p == 2)
						} else {
							return (p == 1)
						}
					case 40, 42, 44, 120, 148, 187, 190, 246, 247:
						return ((p == 1) || (p == 2) || (p == 3))
					case 41, 43, 45, 188, 248:
						return ((p == 1) || (p == 2) || (p == 3))
					case 76, 145:
						return ((p == 2) || (p == 3))
					case 77:
						return ((p == 1) || (p == 2))
					case 71, 140:
						return (p == 2)
					default:
						return true
					}
				}()
			},
		)
		if (alTruthy(isReg) && ((a == 4) || (a == 5))) {
			return true
		} else {
			return xaBeX64CrfAnySpbpP(alTail(args), op, alWrap((p + 1)))
		}
	}
}

// Collect all defined labels in `xs` into a map so non-local tail jumps can be rejected.
// local
func xaBeX64CrfLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else if (alHead(alHead(xs)) == 0) {
		return xaBeX64CrfLbls(alTail(xs), alPut(m, nth(1, alHead(xs)), true))
	} else {
		return xaBeX64CrfLbls(alTail(xs), m)
	}
}

// Bitmask of callee-saved GPRs (`rbx=3, r12..r15`) referenced by `ins`, or all 5 (`61448`) for unlisted ops
// (including any unlisted 0-operand op such as `103` `cpuid`, which implicitly clobbers `rbx`).
func xaBeX64CrfInsCsMask(ins any) any {
	op := alHead(ins)
	if ((op == 0) ||
		(op == 5) ||
		(op == 6) ||
		(op == 7) ||
		(op == 8) ||
		(op == 9) ||
		(op == 21) ||
		(op == 50) ||
		(op == 51) ||
		(op == 52) ||
		(op == 75) ||
		(op == 150) ||
		(op == 186) ||
		(op == 191)) {
		return 0
	} else if (alTail(ins) == nil) {
		return 61448
	} else {
		return xaBeX64CrfArgsCsMask(alTail(ins), op, 1, 0)
	}
}

// Accumulates callee-saved GPR bits across known GPR operand positions of `op`; returns `61448` if `op` is unlisted.
// local
func xaBeX64CrfArgsCsMask(args any, op any, p any, mask any) any {
	if (args == nil) {
		return mask
	} else {
		a := alHead(args)
		kind := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 1, 22, 23, 24, 25, 26, 27, 28, 263, 29, 30, 37, 56, 69, 78, 139, 189, 163:
				if ((p == 1) || (p == 2)) {
					return 1
				} else {
					return 0
				}
			case 2, 14, 38, 135, 143, 245, 261:
				if ((p == 1) || (p == 2)) {
					return 1
				} else {
					return 0
				}
			case 3, 39, 136, 144, 72, 73, 74:
				if ((p == 1) || (p == 3)) {
					return 1
				} else {
					return 0
				}
			case 4, 10, 11, 12, 13, 31, 32, 33, 34, 35, 36, 57, 58, 61, 62, 63, 64, 65, 66, 238, 67, 70, 137, 138, 207, 141, 142, 183:
				if (p == 1) {
					return 1
				} else {
					return 0
				}
			case 15, 16, 17:
				if alTruthy(func() any { if (op == 17) { return (p == 2) }; return (p == 1) }()) {
					return 1
				} else {
					return 0
				}
			case 40, 42, 44, 120, 148, 187, 190, 246, 247:
				if ((p == 1) || (p == 2) || (p == 3)) {
					return 1
				} else {
					return 0
				}
			case 41, 43, 45, 188, 248:
				if ((p == 1) || (p == 2) || (p == 3)) {
					return 1
				} else {
					return 0
				}
			case 76, 145:
				if ((p == 2) || (p == 3)) {
					return 1
				} else {
					return 0
				}
			case 77:
				if ((p == 1) || (p == 2)) {
					return 1
				} else {
					return 0
				}
			case 71, 140:
				if (p == 2) {
					return 1
				} else {
					return 0
				}
			default:
				return 2
			}
		}()
		if (kind == 2) {
			return 61448
		} else if ((kind == 1) && numberp(a) && alTruthy(xaBeX64CrfCsP(a))) {
			return xaBeX64CrfArgsCsMask(alTail(args), op, alWrap((p + 1)), (mask | alWrap(alShl(1, a))))
		} else {
			return xaBeX64CrfArgsCsMask(alTail(args), op, alWrap((p + 1)), mask)
		}
	}
}

// Keeps only callee-saved entries `(off . r)` from `saves` whose bit `r` is set in `used-cs`.
// local
func xaBeX64CrfFilterSaves(saves any, usedCs any, acc any) any {
	if (saves == nil) {
		return reverse(acc)
	} else {
		sv := alHead(saves)
		return xaBeX64CrfFilterSaves(
			alTail(saves),
			usedCs,
			func() any { if (!((usedCs & alWrap(alShl(1, alTail(sv)))) == 0)) { return alCons(sv, acc) }; return acc }(),
		)
	}
}

// True when `saves` keeps either pinned heap register (`r12` or `r13`), which R4 requires inside a framed header.
// local
func xaBeX64CrfHasHeapP(saves any) any {
	if (saves == nil) {
		return nil
	} else if ((alTail(alHead(saves)) == 12) || (alTail(alHead(saves)) == 13)) {
		return true
	} else {
		return xaBeX64CrfHasHeapP(alTail(saves))
	}
}

// Scan `xs` validating single-prologue, zero spill/rbp/rsp usage, exact epilogues, and tracking calls, trap jumps
// and actually-used callee-saved GPRs. Returns `(list saves has-ret-call has-trap-call has-trap-jmp used-cs)` or nil.
// local
func xaBeX64CrfScan(xs any, lbls any, proSaves any, hasRetCall any, hasTrapCall any, hasTrapJmp any, usedCs any) any {
	if (xs == nil) {
		if (proSaves == nil) {
			return nil
		} else {
			return []any{alHead(proSaves), hasRetCall, hasTrapCall, hasTrapJmp, usedCs}
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((proSaves == nil) &&
			alEqual(ins, []any{70, 11, 504}) &&
			pairp(alTail(xs)) &&
			alEqual(alHead(alTail(xs)), []any{22, 4, 11}) &&
			pairp(alTail(alTail(xs))) &&
			alEqual(alHead(alTail(alTail(xs))), []any{5, "be", "rt_sb_stack_err"})) {
			return xaBeX64CrfScan(
				alTail(alTail(alTail(xs))),
				lbls,
				proSaves,
				hasRetCall,
				hasTrapCall,
				hasTrapJmp,
				usedCs,
			)
		} else if ((proSaves == nil) && alEqual(ins, []any{18, 5})) {
			pm := xaBeX64CrfMatchPro(xs)
			if (pm == nil) {
				return nil
			} else {
				return xaBeX64CrfScan(alTail(pm), lbls, []any{alHead(pm)}, hasRetCall, hasTrapCall, hasTrapJmp, usedCs)
			}
		} else if ((!(proSaves == nil)) &&
			alTruthy(func() any {
				em := xaBeX64CrfMatchEpi(xs, alHead(proSaves))
				return (!(em == nil))
			}())) {
			return xaBeX64CrfScan(
				alTail(xaBeX64CrfMatchEpi(xs, alHead(proSaves))),
				lbls,
				proSaves,
				hasRetCall,
				hasTrapCall,
				hasTrapJmp,
				usedCs,
			)
		} else if (op == 9) {
			if alTruthy(xaBeX64NoreturnRtP(nth(1, ins))) {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, hasRetCall, true, hasTrapJmp, usedCs)
			} else {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, true, hasTrapCall, hasTrapJmp, usedCs)
			}
		} else if ((op == 5) || (op == 6)) {
			tgt := nth(2, ins)
			if alHas(lbls, tgt) {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs)
			} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, hasRetCall, hasTrapCall, true, usedCs)
			} else {
				return nil
			}
		} else if ((op == 7) || (op == 8)) {
			tgt := nth(1, ins)
			if alHas(lbls, tgt) {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, hasRetCall, hasTrapCall, hasTrapJmp, usedCs)
			} else if alTruthy(xaBeX64NoreturnRtP(tgt)) {
				return xaBeX64CrfScan(alTail(xs), lbls, proSaves, hasRetCall, hasTrapCall, true, usedCs)
			} else {
				return nil
			}
		} else if alTruthy(xaBeX64CrfBadInsP(ins)) {
			return nil
		} else {
			return xaBeX64CrfScan(
				alTail(xs),
				lbls,
				proSaves,
				hasRetCall,
				hasTrapCall,
				hasTrapJmp,
				(usedCs | xaBeX64CrfInsCsMask(ins)),
			)
		}
	}
}

// Build reversed push prologue / pop epilogue lists for `saves` and 8-byte alignment pad `pad8`.
// local
func xaBeX64CrfPushRev(saves any, pad8 any, acc any) any {
	if (saves == nil) {
		if alTruthy(pad8) {
			return alCons([]any{12, 4, 8}, acc)
		} else {
			return acc
		}
	} else {
		return xaBeX64CrfPushRev(alTail(saves), pad8, alCons([]any{18, alTail(alHead(saves))}, acc))
	}
}

// Build reversed pop epilogue list (in reverse LIFO order) for `saves` and 8-byte alignment pad `pad8`.
// local
func xaBeX64CrfPopRev(saves any, pad8 any) any {
	return xaBeX64CrfPopLoop(
		reverse(saves),
		func() any { if alTruthy(pad8) { return []any{[]any{11, 4, 8}} }; return nil }(),
	)
}

// Loop helper appending `(19 r)` onto reversed epilogue accumulator `acc`.
// local
func xaBeX64CrfPopLoop(rsaves any, acc any) any {
	if (rsaves == nil) {
		return acc
	} else {
		return xaBeX64CrfPopLoop(alTail(rsaves), alCons([]any{19, alTail(alHead(rsaves))}, acc))
	}
}

// True when every returning call in `xs` is a direct non-runtime `(9 tgt)` tail call immediately before a matched epilogue.
// Rejects indirect call/jump/syscall opcodes (`59`/`60`/`53`) explicitly so `tail-opt` never disagrees with `has-ret-call`.
// local
func xaBeX64CrfAllTailP(xs any, saves any) any {
	if (xs == nil) {
		return true
	} else {
		op := alHead(alHead(xs))
		if ((op == 59) || (op == 60) || (op == 53)) {
			return nil
		} else if ((op == 9) && (!(alTruthy(xaBeX64NoreturnRtP(nth(1, alHead(xs))))))) {
			tgt := nth(1, alHead(xs))
			return alAnd(
				stringp(tgt),
				func() any {
					return alAnd(
						(!((alLen(tgt) >= 3) && alTruthy(stringEqAt(tgt, 0, "rt_")))),
						func() any {
							return alAnd(
								(!(xaBeX64CrfMatchEpi(alTail(xs), saves) == nil)),
								func() any {
									return xaBeX64CrfAllTailP(alTail(xaBeX64CrfMatchEpi(alTail(xs), saves)), saves)
								},
							)
						},
					)
				},
			)
		} else {
			return xaBeX64CrfAllTailP(alTail(xs), saves)
		}
	}
}

// Rewrite the validated IR replacing the rbp prologue and every matched epilogue with push/pop / sub-rsp.
// When `pad-traps` is true (zero returning calls, even push count), emit `(12 4 8)` immediately before each cold
// noreturn trap `call` so SysV 16-byte stack alignment holds at every call with zero hot-path overhead.
// When `tail-opt` is true (`kept == nil` and every returning call is a tail call), emit `(7 tgt)` with no stack pad.
// local
func xaBeX64CrfRewrite(xs any, saves any, proRev any, epiRev any, padTraps any, tailOpt any, donePro any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((!alTruthy(donePro)) && alEqual(alHead(xs), []any{18, 5})) {
		pm := xaBeX64CrfMatchPro(xs)
		return xaBeX64CrfRewrite(
			alTail(pm),
			saves,
			proRev,
			epiRev,
			padTraps,
			tailOpt,
			true,
			append(proRev, acc),
		)
	} else if (alTruthy(tailOpt) &&
		(alHead(alHead(xs)) == 9) &&
		(!(alTruthy(xaBeX64NoreturnRtP(nth(1, alHead(xs))))))) {
		em := xaBeX64CrfMatchEpi(alTail(xs), saves)
		return xaBeX64CrfRewrite(
			alTail(em),
			saves,
			proRev,
			epiRev,
			padTraps,
			tailOpt,
			donePro,
			alCons([]any{7, nth(1, alHead(xs))}, acc),
		)
	} else if alTruthy(func() any {
		em := xaBeX64CrfMatchEpi(xs, saves)
		return (!(em == nil))
	}()) {
		em := xaBeX64CrfMatchEpi(xs, saves)
		return xaBeX64CrfRewrite(
			alTail(em),
			saves,
			proRev,
			epiRev,
			padTraps,
			tailOpt,
			donePro,
			alCons([]any{21}, append(epiRev, acc)),
		)
	} else if (alTruthy(padTraps) &&
		(alHead(alHead(xs)) == 9) &&
		alTruthy(xaBeX64NoreturnRtP(nth(1, alHead(xs))))) {
		return xaBeX64CrfRewrite(
			alTail(xs),
			saves,
			proRev,
			epiRev,
			padTraps,
			tailOpt,
			donePro,
			alCons(alHead(xs), alCons([]any{12, 4, 8}, acc)),
		)
	} else {
		return xaBeX64CrfRewrite(
			alTail(xs),
			saves,
			proRev,
			epiRev,
			padTraps,
			tailOpt,
			donePro,
			alCons(alHead(xs), acc),
		)
	}
}

// Build a map from label -> remaining instruction tail for O(1) dead-register checks at branch targets.
func xaBeX64PpLblTails(xs any, m any) any {
	if (xs == nil) {
		return m
	} else if (alHead(alHead(xs)) == 0) {
		return xaBeX64PpLblTails(alTail(xs), alPut(m, nth(1, alHead(xs)), alTail(xs)))
	} else {
		return xaBeX64PpLblTails(alTail(xs), m)
	}
}

// Post-liveness `tzcnt` coalescing: `(189 d s) (1 r d) ...` -> `(189 r s) ...` once `p2` drops dead shift copies.
// local
func xaBeX64PpTzcntCoal(d any, s any, r any, rest any, fuel int64, singleRetP any, acc any) any {
	if ((rest == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(rest)
		op := alHead(ins)
		if ((op == 21) &&
			(!(d == 0)) &&
			(!(d == 3)) &&
			(!(d == 4)) &&
			(!(d == 5)) &&
			(!(d == 12)) &&
			(!(d == 13)) &&
			(!(d == 14)) &&
			(!(d == 15)) &&
			(alTruthy(singleRetP) || ((!(d == 1)) && (!(d == 2)) && (!(d == 8))))) {
			return xaRevPrepend(alCons(ins, acc), alTail(rest))
		} else if ((op == 4) && (!(alHead(alTail(ins)) == r))) {
			if (alHead(alTail(ins)) == d) {
				return xaRevPrepend(acc, rest)
			} else {
				return xaBeX64PpTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
			}
		} else if (((op == 34) || (op == 35) || (op == 36)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			return xaBeX64PpTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if (((op == 57) || (op == 58) || (op == 67)) &&
			(!(d == 1)) &&
			(!(r == 1)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			return xaBeX64PpTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if (((op == 23) || (op == 24) || (op == 25) || (op == 26) || (op == 27)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(alHead(alTail(ins)) == d))) {
			s2 := func() any { if (nth(2, ins) == d) { return r }; return nth(2, ins) }()
			return xaBeX64PpTzcntCoal(
				d,
				s,
				r,
				alTail(rest),
				alWrap((fuel - 1)),
				singleRetP,
				alCons([]any{op, alHead(alTail(ins)), s2}, acc),
			)
		} else if (((op == 188) || (op == 45)) && (!(nth(1, ins) == d)) && (!(nth(2, ins) == d))) {
			sv := func() any { if (nth(3, ins) == d) { return r }; return nth(3, ins) }()
			nins := func() any { if pairp(alTail(alTail(alTail(alTail(ins))))) { return []any{op, nth(1, ins), nth(2, ins), sv, nth(4, ins)} }; return []any{op, nth(1, ins), nth(2, ins), sv} }()
			return xaBeX64PpTzcntCoal(d, s, r, alTail(rest), alWrap((fuel - 1)), singleRetP, alCons(nins, acc))
		} else if ((op == 148) && (!(alHead(alTail(ins)) == r)) && (!(alHead(alTail(ins)) == d))) {
			b := func() any { if (nth(2, ins) == d) { return r }; return nth(2, ins) }()
			ix := func() any { if (nth(3, ins) == d) { return r }; return nth(3, ins) }()
			if (ix == 4) {
				return nil
			} else {
				return xaBeX64PpTzcntCoal(
					d,
					s,
					r,
					alTail(rest),
					alWrap((fuel - 1)),
					singleRetP,
					alCons([]any{148, alHead(alTail(ins)), b, ix, nth(4, ins), nth(5, ins)}, acc),
				)
			}
		} else {
			return nil
		}
	}
}

// True when `xs` only uses `rcx` (1) as shift count in `(57/58/67 r)` before `rcx` dies (no other reads of `rcx` or flags).
// local
func xaBeX64PpRcxShiftOnlyP(xs any, ltM any, fuel int64, singleRetP any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 57) || (op == 58) || (op == 67)) {
			return alAnd(
				(!(alHead(alTail(ins)) == 1)),
				func() any {
					return xaBeX64PpConstRetP(1, alTail(xs), 8, singleRetP)
				},
			)
		} else if ((op == 10) || (op == 12) || (op == 11) || (op == 4)) {
			return alAnd(
				(!(alHead(alTail(ins)) == 1)),
				func() any {
					return xaBeX64PpRcxShiftOnlyP(alTail(xs), ltM, alWrap((fuel - 1)), singleRetP)
				},
			)
		} else if (op == 22) {
			return alAnd(
				(!(alHead(alTail(ins)) == 1)),
				func() any {
					return alAnd(
						(!(nth(2, ins) == 1)),
						func() any {
							return xaBeX64PpRcxShiftOnlyP(alTail(xs), ltM, alWrap((fuel - 1)), singleRetP)
						},
					)
				},
			)
		} else if ((op == 5) || (op == 6)) {
			return alAnd(
				xaBeX64PpDeadAtLblP(1, nth(2, ins), ltM, singleRetP),
				func() any {
					return xaBeX64PpRcxShiftOnlyP(alTail(xs), ltM, alWrap((fuel - 1)), singleRetP)
				},
			)
		} else {
			return nil
		}
	}
}

// Skip a short prefix of instructions that do not touch GPR `r` (stopping at `(0 L)` labels, indirect transfers, or returns)
// before an equality compare on `r`. Returns `(cons rev-prefix tail)` or nil.
// local
func xaBeX64PpSkipIndep(r any, xs any, ltM any, fuel int64, singleRetP any, acc any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 10) && (alHead(alTail(ins)) == r)) {
			return alCons(acc, xs)
		} else if ((op == 51) || (op == 191)) {
			return xaBeX64PpSkipIndep(r, alTail(xs), ltM, alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if (((op == 5) || (op == 6)) && alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, ins), ltM, singleRetP))) {
			return xaBeX64PpSkipIndep(r, alTail(xs), ltM, alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if (((op == 1) ||
				(op == 2) ||
				(op == 14) ||
				(op == 22) ||
				(op == 26) ||
				(op == 28) ||
				(op == 263) ||
				(op == 38) ||
				(op == 135) ||
				(op == 143) ||
				(op == 245) ||
				(op == 261)) &&
			(!(alHead(alTail(ins)) == r)) &&
			(!(nth(2, ins) == r))) {
			return xaBeX64PpSkipIndep(r, alTail(xs), ltM, alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if (((op == 4) || (op == 10) || (op == 31) || (op == 141)) && (!(alHead(alTail(ins)) == r))) {
			return xaBeX64PpSkipIndep(r, alTail(xs), ltM, alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else if ((op == 140) && (!(nth(2, ins) == r))) {
			return xaBeX64PpSkipIndep(r, alTail(xs), ltM, alWrap((fuel - 1)), singleRetP, alCons(ins, acc))
		} else {
			return nil
		}
	}
}

// Fold `(143 r b d) (31 r 65535)` (`movswq` + `and 0xffff`) when `r` is only tested for zero (`e`/`ne` -> macro-fused
// `test r, r`) or compared for equality against 16-bit constants (`0..65535` -> signed `sext16` compare without `and`).
// Returns `(cons emitted-rev rest)` or nil.
// local
func xaBeX64PpTryU16Mask(ins any, r1 any, ltM any, singleRetP any) any {
	r := alHead(alTail(ins))
	if ((r == 4) ||
		(r == 5) ||
		(r1 == nil) ||
		(!(alHead(alHead(r1)) == 31)) ||
		(!(alHead(alTail(alHead(r1))) == r)) ||
		(!(alEqual(nth(2, alHead(r1)), 65535))) ||
		(alTail(r1) == nil)) {
		return nil
	} else {
		r2 := alTail(r1)
		i2 := alHead(r2)
		op2 := alHead(i2)
		if (((op2 == 5) || (op2 == 6)) &&
			(alEqual(alHead(alTail(i2)), "e") || alEqual(alHead(alTail(i2)), "ne")) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(r2), 16)) &&
			alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, i2)), 16)) &&
			alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, i2), ltM, singleRetP)) &&
			alTruthy(xaBeX64PpOverwritesSoonSrP(r, alTail(r2), ltM, 24, singleRetP))) {
			return alCons([]any{i2, []any{28, r, r}, ins}, alTail(r2))
		} else if (((op2 == 144) || (op2 == 39)) &&
			(nth(3, i2) == r) &&
			(!(nth(1, i2) == r)) &&
			alTruthy(xaBeX64PpOverwritesSoonSrP(r, alTail(r2), ltM, 40, singleRetP)) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(r2), 16))) {
			return alCons([]any{i2, ins}, alTail(r2))
		} else {
			sk := func() any { if alTruthy(xaBeX64PpFlagsDeadP(r2, 16)) { return xaBeX64PpSkipIndep(r, r2, ltM, 24, singleRetP, nil) }; return nil }()
			if (sk == nil) {
				return nil
			} else {
				preRev := alHead(sk)
				c2 := alTail(sk)
				ci := alHead(c2)
				if (!((alHead(ci) == 10) &&
					(alHead(alTail(ci)) == r) &&
					numberp(nth(2, ci)) &&
					(nth(2, ci) >= 0) &&
					(nth(2, ci) <= 65535) &&
					pairp(alTail(c2)) &&
					((alHead(alHead(alTail(c2))) == 5) || (alHead(alHead(alTail(c2))) == 6)) &&
					(alEqual(alHead(alTail(alHead(alTail(c2)))), "e") ||
						alEqual(alHead(alTail(alHead(alTail(c2)))), "ne")) &&
					alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, alHead(alTail(c2))), ltM, singleRetP)) &&
					alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, alHead(alTail(c2)))), 16)))) {
					return nil
				} else {
					k1 := nth(2, ci)
					sk1 := func() any { if (k1 >= 32768) { return (k1 - 65536) }; return k1 }()
					j1 := alHead(alTail(c2))
					r3 := alTail(alTail(c2))
					mid := xaAppendFast(preRev, []any{ins})
					if (alTruthy(xaBeX64PpOverwritesSoonSrP(r, r3, ltM, 8, singleRetP)) &&
						alTruthy(xaBeX64PpFlagsDeadP(r3, 16))) {
						return alCons(alCons(j1, alCons([]any{10, r, sk1}, mid)), r3)
					} else if (pairp(r3) &&
						(alHead(alHead(r3)) == 10) &&
						(alHead(alTail(alHead(r3))) == r) &&
						numberp(nth(2, alHead(r3))) &&
						(nth(2, alHead(r3)) >= 0) &&
						(nth(2, alHead(r3)) <= 65535) &&
						pairp(alTail(r3)) &&
						((alHead(alHead(alTail(r3))) == 5) || (alHead(alHead(alTail(r3))) == 6)) &&
						(alEqual(alHead(alTail(alHead(alTail(r3)))), "e") ||
							alEqual(alHead(alTail(alHead(alTail(r3)))), "ne")) &&
						alTruthy(xaBeX64PpDeadAtTgtP(r, nth(2, alHead(alTail(r3))), ltM, singleRetP)) &&
						alTruthy(xaBeX64PpFlagsDeadP(alGet(ltM, nth(2, alHead(alTail(r3)))), 16)) &&
						alTruthy(xaBeX64PpFlagsDeadP(alTail(alTail(r3)), 16)) &&
						alTruthy(xaBeX64PpOverwritesSoonSrP(r, alTail(alTail(r3)), ltM, 16, singleRetP))) {
						k2 := nth(2, alHead(r3))
						sk2 := func() any { if (k2 >= 32768) { return (k2 - 65536) }; return k2 }()
						j2 := alHead(alTail(r3))
						return alCons(alCons(j2, alCons([]any{10, r, sk2}, alCons(j1, alCons([]any{10, r, sk1}, mid)))), alTail(alTail(r3)))
					} else {
						return nil
					}
				}
			}
		}
	}
}

// Post-liveness raw micro-peepholes:
// (1) `(10 r K) (5 cc L) (12 r K)` -> `(12 r K) (5 cc L)` when `r` is dead at `L` (exact same flags on x86-64);
// (2) `(189 d s) (1 r d)` coalesced to `(189 r s)` after `p2` removes dead shift-result copies;
// (3) `(1 11 a) (1 a b) (24 a 11) (22 a c) (5 cc L)` -> `(1 11 b) (24 11 a) (22 11 c) (5 cc L)` when `a` dies.
// local
func xaBeX64PpRawLoop(xs any, ltM any, align32P any, singleRetP any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if ((op == 10) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 5) || (alHead(alHead(r1)) == 6)) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 12) &&
			alTruthy(func() any {
				r := alHead(alTail(ins))
				k := nth(2, ins)
				j := alHead(r1)
				subi := alHead(alTail(r1))
				return alAnd(
					(alHead(alTail(subi)) == r),
					func() any {
						return alAnd(
							alEqual(nth(2, subi), k),
							func() any {
								return xaBeX64PpDeadAtLblP(r, nth(2, j), ltM, singleRetP)
							},
						)
					},
				)
			}())) {
			return xaBeX64PpRawLoop(
				alTail(alTail(r1)),
				ltM,
				align32P,
				singleRetP,
				alCons(alHead(r1), alCons(alHead(alTail(r1)), acc)),
			)
		} else if ((op == 189) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 1) &&
			(nth(2, alHead(r1)) == alHead(alTail(ins))) &&
			alTruthy(func() any {
				r := alHead(alTail(alHead(r1)))
				d := alHead(alTail(ins))
				return ((!(r == d)) && (!(r == 4)) && (!(r == 5)))
			}())) {
			d := alHead(alTail(ins))
			s := nth(2, ins)
			r := alHead(alTail(alHead(r1)))
			coal := xaBeX64PpTzcntCoal(d, s, r, alTail(r1), 12, singleRetP, nil)
			if (coal == nil) {
				return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, alCons(ins, acc))
			} else {
				acc0 := func() any {
					if ((!(d == s)) &&
						pairp(acc) &&
						(alHead(alHead(acc)) == 163) &&
						(alHead(alTail(alHead(acc))) == d) &&
						(nth(2, alHead(acc)) == d)) {
						return alTail(acc)
					} else {
						return acc
					}
				}()
				acc1 := func() any { if (r == s) { return acc0 }; return alCons([]any{163, r, r}, acc0) }()
				return xaBeX64PpRawLoop(coal, ltM, align32P, singleRetP, alCons([]any{189, r, s}, acc1))
			}
		} else if ((op == 1) &&
			(alHead(alTail(ins)) == 11) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 1) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 24) &&
			pairp(alTail(alTail(r1))) &&
			(alHead(alHead(alTail(alTail(r1)))) == 22) &&
			pairp(alTail(alTail(alTail(r1)))) &&
			((alHead(alHead(alTail(alTail(alTail(r1))))) == 5) ||
				(alHead(alHead(alTail(alTail(alTail(r1))))) == 6)) &&
			alTruthy(func() any {
				a := nth(2, ins)
				b := nth(2, alHead(r1))
				subi := alHead(alTail(r1))
				cmpi := alHead(alTail(alTail(r1)))
				j := alHead(alTail(alTail(alTail(r1))))
				return alAnd(
					(!(a == 11)),
					func() any {
						return alAnd(
							(!(b == 11)),
							func() any {
								return alAnd(
									(!(a == b)),
									func() any {
										return alAnd(
											(alHead(alTail(alHead(r1))) == a),
											func() any {
												return alAnd(
													(alHead(alTail(subi)) == a),
													func() any {
														return alAnd(
															(nth(2, subi) == 11),
															func() any {
																return alAnd(
																	(alHead(alTail(cmpi)) == a),
																	func() any {
																		return alAnd(
																			(!(nth(2, cmpi) == 11)),
																			func() any {
																				return alAnd(
																					(!(nth(2, cmpi) == a)),
																					func() any {
																						return alAnd(
																							xaBeX64PpDeadAtLblP(a, nth(2, j), ltM, singleRetP),
																							func() any {
																								return alAnd(
																									xaBeX64PpDeadAtLblP(11, nth(2, j), ltM, singleRetP),
																									func() any {
																										return alAnd(
																											xaBeX64PpOverwritesSoonSrP(a, alTail(alTail(alTail(alTail(r1)))), ltM, 10, singleRetP),
																											func() any {
																												return xaBeX64PpOverwritesSoonSrP(11, alTail(alTail(alTail(alTail(r1)))), ltM, 10, singleRetP)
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
							},
						)
					},
				)
			}())) {
			a := nth(2, ins)
			b := nth(2, alHead(r1))
			cmpi := alHead(alTail(alTail(r1)))
			j := alHead(alTail(alTail(alTail(r1))))
			rest := alTail(alTail(alTail(alTail(r1))))
			return xaBeX64PpRawLoop(
				rest,
				ltM,
				align32P,
				singleRetP,
				alCons(j, alCons([]any{22, 11, nth(2, cmpi)}, alCons([]any{24, 11, a}, alCons([]any{1, 11, b}, acc)))),
			)
		} else if ((op == 31) &&
			(alHead(alTail(ins)) == 1) &&
			alEqual(nth(2, ins), 63) &&
			pairp(r1) &&
			((alHead(alHead(r1)) == 10) || (alHead(alHead(r1)) == 12) || (alHead(alHead(r1)) == 22)) &&
			alTruthy(xaBeX64PpRcxShiftOnlyP(r1, ltM, 8, singleRetP))) {
			return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, acc)
		} else if ((op == 34) &&
			alTruthy(func() any {
				k := nth(2, ins)
				return ((k >= 1) && (k <= 3))
			}()) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 23) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			(!(nth(2, alHead(r1)) == alHead(alTail(ins)))) &&
			(!(nth(2, alHead(r1)) == 4)) &&
			(!(nth(2, alHead(r1)) == 5)) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 21)) {
			return xaBeX64PpRawLoop(
				alTail(r1),
				ltM,
				align32P,
				singleRetP,
				alCons([]any{148, alHead(alTail(ins)), nth(2, alHead(r1)), alHead(alTail(ins)), nth(2, ins), 0}, acc),
			)
		} else if ((op == 1) &&
			(nth(2, ins) == 11) &&
			(!(alHead(alTail(ins)) == 11)) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 33) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			alEqual(nth(2, alHead(r1)), -1) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 190) &&
			(nth(3, alHead(alTail(r1))) == alHead(alTail(ins))) &&
			(!(nth(1, alHead(alTail(r1))) == alHead(alTail(ins)))) &&
			(!(nth(2, alHead(alTail(r1))) == alHead(alTail(ins)))) &&
			(!(nth(1, alHead(alTail(r1))) == 11)) &&
			(!(nth(2, alHead(alTail(r1))) == 11)) &&
			alTruthy(xaBeX64PpOverwritesSoonSrP(alHead(alTail(ins)), alTail(alTail(r1)), ltM, 8, singleRetP)) &&
			alTruthy(xaBeX64PpOverwritesSoonSrP(11, alTail(alTail(r1)), ltM, 8, singleRetP))) {
			rmw := alHead(alTail(r1))
			aop := nth(5, rmw)
			inv := func() any { if ((aop == 23) || (aop == 24) || (aop == 25) || (aop == 26) || (aop == 27)) { return []any{62, 11} }; return []any{33, 11, -1} }()
			return xaBeX64PpRawLoop(
				alTail(alTail(r1)),
				ltM,
				align32P,
				singleRetP,
				alCons([]any{190, nth(1, rmw), nth(2, rmw), 11, nth(4, rmw), aop}, alCons(inv, acc)),
			)
		} else if ((op == 143) && (!(xaBeX64PpTryU16Mask(ins, r1, ltM, singleRetP) == nil))) {
			m := xaBeX64PpTryU16Mask(ins, r1, ltM, singleRetP)
			return xaBeX64PpRawLoop(alTail(m), ltM, align32P, singleRetP, append(alHead(m), acc))
		} else if ((op == 34) && (!(xaBeX64PpTryShlLea(ins, r1, acc, ltM) == nil))) {
			m := xaBeX64PpTryShlLea(ins, r1, acc, ltM)
			return xaBeX64PpRawLoop(nth(2, m), ltM, align32P, singleRetP, append(nth(0, m), nth(1, m)))
		} else if (alTruthy(align32P) &&
			(op == 51) &&
			pairp(acc) &&
			alTruthy(func() any {
				pop := alHead(alHead(acc))
				return ((pop == 7) || (pop == 8) || (pop == 21) || (pop == 75))
			}()) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 0) &&
			alTruthy(xaBeX64PpTightLoopP(nth(1, alHead(r1)), alTail(r1), 42))) {
			return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, alCons([]any{191}, acc))
		} else if ((op == 3) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) < -8) &&
			(!(nth(3, ins) == 4)) &&
			(!(nth(3, ins) == 5)) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 2) &&
			(nth(2, alHead(r1)) == 5) &&
			(nth(3, alHead(r1)) == nth(2, ins)) &&
			(!(alHead(alTail(alHead(r1))) == 4)) &&
			(!(alHead(alTail(alHead(r1))) == 5))) {
			d := alHead(alTail(alHead(r1)))
			s := nth(3, ins)
			return xaBeX64PpRawLoop(
				alTail(r1),
				ltM,
				align32P,
				singleRetP,
				func() any { if (d == s) { return alCons(ins, acc) }; return alCons([]any{1, d, s}, alCons(ins, acc)) }(),
			)
		} else if ((op == 142) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) < -8) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 2) &&
			(nth(2, alHead(r1)) == 5) &&
			(nth(3, alHead(r1)) == nth(2, ins)) &&
			(!(alHead(alTail(alHead(r1))) == 4)) &&
			(!(alHead(alTail(alHead(r1))) == 5))) {
			d := alHead(alTail(alHead(r1)))
			k := nth(3, ins)
			rep := func() any { if (alEqual(k, 0) && alTruthy(xaBeX64PpFlagsDeadP(alTail(r1), 16))) { return []any{163, d, d} }; return []any{4, d, k} }()
			return xaBeX64PpRawLoop(alTail(r1), ltM, align32P, singleRetP, alCons(rep, alCons(ins, acc)))
		} else if ((op == 4) &&
			numberp(nth(2, ins)) &&
			(nth(2, ins) > 0) &&
			(nth(2, ins) <= 9223372036854775807) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 28) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			(nth(2, alHead(r1)) == alHead(alTail(ins))) &&
			pairp(alTail(r1)) &&
			((alHead(alHead(alTail(r1))) == 5) || (alHead(alHead(alTail(r1))) == 6)) &&
			alTruthy(func() any {
				cc := alHead(alTail(alHead(alTail(r1))))
				return (alEqual(cc, "le") || alEqual(cc, "l") || alEqual(cc, "e") || alEqual(cc, "s"))
			}()) &&
			alTruthy(xaBeX64PpFlagsDeadP(alTail(alTail(r1)), 16))) {
			return xaBeX64PpRawLoop(alTail(alTail(r1)), ltM, align32P, singleRetP, alCons(ins, acc))
		} else if ((op == 2) &&
			(!(alHead(alTail(ins)) == 4)) &&
			(!(alHead(alTail(ins)) == 5)) &&
			(nth(2, ins) == 5) &&
			(nth(3, ins) < -8) &&
			pairp(r1) &&
			(alHead(alHead(r1)) == 12) &&
			(alHead(alTail(alHead(r1))) == alHead(alTail(ins))) &&
			pairp(alTail(r1)) &&
			(alHead(alHead(alTail(r1))) == 3) &&
			(nth(1, alHead(alTail(r1))) == 5) &&
			(nth(3, alHead(alTail(r1))) == alHead(alTail(ins))) &&
			(!(nth(2, alHead(alTail(r1))) == nth(3, ins))) &&
			pairp(alTail(alTail(r1))) &&
			alEqual(alHead(alTail(alTail(r1))), ins) &&
			pairp(alTail(alTail(alTail(r1)))) &&
			(alHead(alHead(alTail(alTail(alTail(r1))))) == 12) &&
			(alHead(alTail(alHead(alTail(alTail(alTail(r1)))))) == alHead(alTail(ins))) &&
			pairp(alTail(alTail(alTail(alTail(r1))))) &&
			(alHead(alHead(alTail(alTail(alTail(alTail(r1)))))) == 3) &&
			(nth(1, alHead(alTail(alTail(alTail(alTail(r1)))))) == 5) &&
			(nth(3, alHead(alTail(alTail(alTail(alTail(r1)))))) == alHead(alTail(ins))) &&
			(!(nth(2, alHead(alTail(alTail(alTail(alTail(r1)))))) == nth(3, ins)))) {
			r := alHead(alTail(ins))
			k1 := nth(2, alHead(r1))
			st1 := alHead(alTail(r1))
			k2 := nth(2, alHead(alTail(alTail(alTail(r1)))))
			st2 := alHead(alTail(alTail(alTail(alTail(r1)))))
			rest2 := alTail(alTail(alTail(alTail(alTail(r1)))))
			dk12 := (k2 - k1)
			has3 := (pairp(rest2) &&
				alEqual(alHead(rest2), ins) &&
				pairp(alTail(rest2)) &&
				(alHead(alHead(alTail(rest2))) == 12) &&
				(alHead(alTail(alHead(alTail(rest2)))) == r) &&
				pairp(alTail(alTail(rest2))) &&
				(alHead(alHead(alTail(alTail(rest2)))) == 3) &&
				(nth(1, alHead(alTail(alTail(rest2)))) == 5) &&
				(nth(3, alHead(alTail(alTail(rest2)))) == r) &&
				(!(nth(2, alHead(alTail(alTail(rest2)))) == nth(3, ins))))
			k3 := func() any { if alTruthy(has3) { return nth(2, alHead(alTail(rest2))) }; return 0 }()
			dk23 := (k3 - k2)
			if (alTruthy(has3) &&
				alTruthy(xaBeX64I32Fits(dk12)) &&
				alTruthy(xaBeX64I32Fits(dk23)) &&
				alTruthy(xaBeX64PpFlagsDeadP(alTail(alTail(alTail(rest2))), 16))) {
				return xaBeX64PpRawLoop(
					alTail(alTail(alTail(rest2))),
					ltM,
					align32P,
					singleRetP,
					alCons(alHead(alTail(alTail(rest2))), alCons([]any{12, r, dk23}, alCons(st2, alCons([]any{12, r, dk12}, alCons(st1, alCons(alHead(r1), alCons(ins, acc))))))),
				)
			} else if (alTruthy(xaBeX64I32Fits(dk12)) && alTruthy(xaBeX64PpFlagsDeadP(rest2, 16))) {
				return xaBeX64PpRawLoop(
					rest2,
					ltM,
					align32P,
					singleRetP,
					alCons(st2, alCons([]any{12, r, dk12}, alCons(st1, alCons(alHead(r1), alCons(ins, acc))))),
				)
			} else {
				return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, alCons(ins, acc))
			}
		} else {
			m := xaBeX64PpTryR2(ins, r1, ltM, singleRetP)
			if (!(m == nil)) {
				return xaBeX64PpRawLoop(alTail(m), ltM, align32P, singleRetP, append(alHead(m), acc))
			} else {
				return xaBeX64PpRawLoop(r1, ltM, align32P, singleRetP, alCons(ins, acc))
			}
		}
	}
}

// Post-liveness fold of `(34 d k)` (k in 1..3) + `(11 d imm)` / `(14 t d imm)` + optional `(2 tmp 5 off)` +
// `(148 dst b idx 0 d2)` into one scaled `lea-sib` when `d` and flags are dead after. Also coalesces an identical
// preceding stack reload `(2 d 5 off)` in `acc` with `(2 tmp 5 off)`. Returns `(list rev-out new-acc rest)`.
// local
func xaBeX64PpTryShlLea(ins any, r1 any, acc any, ltM any) any {
	d := alHead(alTail(ins))
	k := nth(2, ins)
	if ((r1 == nil) ||
		(alTail(r1) == nil) ||
		(!numberp(k)) ||
		(k < 1) ||
		(k > 3) ||
		(d == 4) ||
		(d == 5)) {
		return nil
	} else {
		ins1 := alHead(r1)
		op1 := alHead(ins1)
		if (!(((op1 == 11) && (alHead(alTail(ins1)) == d)) ||
			((op1 == 14) &&
				(nth(2, ins1) == d) &&
				(!(alHead(alTail(ins1)) == 4)) &&
				(!(alHead(alTail(ins1)) == 5))))) {
			return nil
		} else {
			treg := alHead(alTail(ins1))
			imm := func() any { if (op1 == 11) { return nth(2, ins1) }; return nth(3, ins1) }()
			m1 := alHead(alTail(r1))
			skipLd := ((alHead(m1) == 2) &&
				(nth(2, m1) == 5) &&
				(!(alHead(alTail(m1)) == d)) &&
				(!(alHead(alTail(m1)) == treg)) &&
				pairp(alTail(alTail(r1))) &&
				(alHead(alHead(alTail(alTail(r1)))) == 148))
			ins2 := func() any { if alTruthy(skipLd) { return alHead(alTail(alTail(r1))) }; return m1 }()
			r3 := func() any { if alTruthy(skipLd) { return alTail(alTail(alTail(r1))) }; return alTail(alTail(r1)) }()
			if (!((alHead(ins2) == 148) && (nth(4, ins2) == 0))) {
				return nil
			} else {
				dst := nth(1, ins2)
				b := nth(2, ins2)
				i := nth(3, ins2)
				sum := (imm + nth(5, ins2))
				other := func() any {
					if ((i == treg) && (!(b == treg)) && (!(b == d))) {
						return b
					} else if ((b == treg) && (!(i == treg)) && (!(i == d))) {
						return i
					} else {
						return -1
					}
				}()
				sameSlot := alAnd(
					skipLd,
					func() any {
						return (pairp(acc) &&
							(alHead(alHead(acc)) == 2) &&
							(alHead(alTail(alHead(acc))) == d) &&
							(nth(2, alHead(acc)) == 5) &&
							(nth(3, alHead(acc)) == nth(3, m1)) &&
							(!(alHead(alTail(m1)) == 4)) &&
							(!(alHead(alTail(m1)) == 5)))
					},
				)
				if ((other >= 0) &&
					alTruthy(xaBeX64I32Fits(sum)) &&
					(!((other == 5) && (sum < 0))) &&
					((!alTruthy(skipLd)) || ((!(alHead(alTail(m1)) == other)) && (!(alHead(alTail(m1)) == dst)))) &&
					((dst == d) || alTruthy(xaBeX64PpOverwritesSoonP(d, r3, ltM, 8))) &&
					((treg == d) || (dst == treg) || alTruthy(xaBeX64PpOverwritesSoonP(treg, r3, ltM, 8))) &&
					alTruthy(xaBeX64PpFlagsDeadP(r3, 16))) {
					if alTruthy(sameSlot) {
						return []any{[]any{[]any{148, dst, other, alHead(alTail(m1)), k, sum}, m1}, alTail(acc), r3}
					} else {
						nlea := []any{148, dst, other, d, k, sum}
						return []any{
							func() any { if alTruthy(skipLd) { return []any{nlea, m1} }; return []any{nlea} }(),
							acc,
							r3,
						}
					}
				} else {
					return nil
				}
			}
		}
	}
}

// Emit 4-lane scalar fold of already-prepped 256-bit `pipe-y` via `hi-y`/`t-y`/`k-out`, prepended onto reversed `acc`.
func xaBeX64LfEmitFold4(pipeY any, hiY any, tY any, kOut any, fold any, acc any) any {
	a1 := xaRevPrepend(fold, alCons([]any{260, kOut, pipeY}, alCons([]any{258, hiY, pipeY, 1}, acc)))
	a2 := xaRevPrepend(fold, alCons([]any{260, kOut, tY}, alCons([]any{255, tY, pipeY, 238}, a1)))
	a3 := xaRevPrepend(fold, alCons([]any{260, kOut, hiY}, a2))
	return xaRevPrepend(fold, alCons([]any{260, kOut, tY}, alCons([]any{255, tY, hiY, 238}, a3)))
}

// Build 4 forward scalar lane lists loading `[base + u-idx + disp + 32 + 8*j]` followed by `lane0`.
// local
func xaBeX64LfScLanes(dst any, base any, uIdx any, disp any, lane0 any, j int64, acc any) any {
	if (j < 0) {
		return acc
	} else {
		return xaBeX64LfScLanes(
			dst,
			base,
			uIdx,
			disp,
			lane0,
			alWrap((j - 1)),
			alCons(alCons([]any{187, dst, base, uIdx, (disp + alWrap((32 + alWrap((8 * j)))))}, lane0), acc),
		)
	}
}

// True when scalar fold instruction list `xs` contains an integer multiply (`op 37` or `op 77`).
func xaBeX64LfHasMulP(xs any) any {
	if (xs == nil) {
		return nil
	} else if ((alHead(alHead(xs)) == 37) || (alHead(alHead(xs)) == 77)) {
		return true
	} else {
		return xaBeX64LfHasMulP(alTail(xs))
	}
}

// Build 4 forward lane extract+fold lists for prepped Mode-4 vector `py` via `hi`/`ty`/`k-out`.
// local
func xaBeX64LfFoldLanes(py any, hi any, ty any, kOut any, fold any) any {
	return []any{
		alCons([]any{258, hi, py, 1}, alCons([]any{260, kOut, py}, fold)),
		alCons([]any{255, ty, py, 238}, alCons([]any{260, kOut, ty}, fold)),
		alCons([]any{260, kOut, hi}, fold),
		alCons([]any{255, ty, hi, 238}, alCons([]any{260, kOut, ty}, fold)),
	}
}

// Emit one pure-AVX2 Mode-4 pipeline step: load `[base+u-idx+ndisp]` and interleave `prep-fwd` (writing disjoint `pdst`)
// with folding `psrc`.
// local
func xaBeX64LfPipeStep(base any, uIdx any, ndisp any, prepFwd any, psrc any, hi any, ty any, kOut any, fold any, acc any) any {
	return xaBeX64AvxInterleave(
		xaBeX64LfFoldLanes(psrc, hi, ty, kOut, fold),
		prepFwd,
		4,
		alCons([]any{210, 0, base, uIdx, ndisp, 0, 3}, acc),
	)
}

// Build Hybrid Mode 4 (64 B/iter: 1-stage software-pipelined 4-lane AVX2 + 4 interleaved scalar lanes), or nil.
func xaBeX64LfBuildHyb64(lh any, lf any, uIdx any, lim2 any, pins any, n2 any, tdag any, u1 any, origRev any, cmod any) any {
	kind := nth(0, lf)
	cnt := nth(1, lf)
	lim := nth(2, lf)
	idxR := nth(3, lf)
	step := nth(4, lf)
	base := nth(5, lf)
	disp := nth(6, lf)
	invConsts := nth(8, lf)
	kOut := nth(9, lf)
	kTid := nth(10, lf)
	fold := nth(11, lf)
	dst := nth(15, lf)
	lane0 := nth(16, lf)
	pipeY := n2
	hiY := alWrap((n2 + 1))
	tY := alWrap((n2 + 2))
	fys := alTail(xaBeX64AvxFreeList(alWrap((n2 + 3)), nil))
	loc0 := i64VecSet(i64VecMake(alLen(tdag), -1), 0, 0)
	dr := xaBeX64AvxEmitV256Loop(
		1,
		alLen(tdag),
		tdag,
		nil,
		u1,
		i64VecMake(1, 0),
		loc0,
		pins,
		nil,
		nil,
		fys,
		nil,
	)
	if (dr == nil) {
		return nil
	} else {
		prepRev := xaBeX64AvxRetargetY(nth(4, dr), alVecRef(nth(0, dr), kTid), pipeY)
		al := xaBeX64AvxAllocLbls(3, cmod, nil)
		ls := alHead(al)
		cm1 := alTail(al)
		lVec := nth(0, ls)
		lSc := nth(1, ls)
		lDone := nth(2, ls)
		p0 := alCons([]any{5, "ge", lSc}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), []any{[]any{0, lh}}))
		p1 := func() any { if alEq(kind, alSym("jl-r")) { return alCons([]any{5, "o", lSc}, alCons([]any{11, uIdx, step}, alCons([]any{1, uIdx, lim}, p0))) }; return p0 }()
		p2 := alCons([]any{5, "l", lSc}, alCons([]any{10, uIdx, alWrap((4 * step))}, alCons([]any{5, "o", lSc}, alCons([]any{24, uIdx, cnt}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{1, uIdx, lim} }; return []any{4, uIdx, lim} }(), p1)))))
		p2b := func() any { if alEq(kind, alSym("jl-r")) { return alCons([]any{5, "o", lSc}, alCons([]any{12, lim2, alWrap((2 * step))}, alCons([]any{1, lim2, lim}, p2))) }; return p2 }()
		p3 := alCons([]any{5, "e", lSc}, alCons([]any{28, uIdx, uIdx}, alCons([]any{16, uIdx, "rt_has_avx2_fma"}, p2b)))
		p4 := xaBeX64AvxEmitV256Masks(
			pins,
			xaBeX64AvxEmitConsts(invConsts, 0, alVecRef(pins, 0), alVecRef(pins, 1), uIdx, p3),
		)
		p5 := func() any { if (step == 256) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p4)) }; return alCons([]any{1, uIdx, cnt}, p4) }()
		p6 := xaAppendFast(prepRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, p5))
		b0 := alCons([]any{210, 0, base, uIdx, (disp + 64), 0, 3}, alCons([]any{0, lVec}, alCons([]any{191}, p6)))
		b1 := xaBeX64LfEmitFold4(pipeY, hiY, tY, kOut, fold, b0)
		b2 := xaBeX64AvxInterleave(
			xaBeX64LfScLanes(dst, base, uIdx, disp, lane0, 3, nil),
			reverse(prepRev),
			4,
			b1,
		)
		b3 := alCons([]any{5, "l", lVec}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim2} }; return []any{10, cnt, (lim - alWrap((2 * step)))} }(), alCons([]any{11, cnt, alWrap((2 * step))}, alCons([]any{11, uIdx, 64}, b2))))
		e0 := xaBeX64LfEmitFold4(pipeY, hiY, tY, kOut, fold, b3)
		e1 := alCons([]any{11, cnt, step}, alCons([]any{105}, e0))
		e2 := func() any { if (idxR >= 0) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e1)) }; return e1 }()
		e3 := alCons([]any{5, "ge", lDone}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), e2))
		sc := alCons([]any{0, lSc}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), []any{[]any{0, lDone}}))
		return alCons(xaRevPrepend(e3, sc), cm1)
	}
}

// Build pure-AVX2 1-stage ping-pong 64 B/iter Mode-4 loop (`pa`/`pb` disjoint ping-pong, zero extra scalar multiplies), or nil.
func xaBeX64LfBuildPipe64(lh any, lf any, uIdx any, pins any, n2 any, tdag any, u1 any, origRev any, cmod any) any {
	kind := nth(0, lf)
	cnt := nth(1, lf)
	lim := nth(2, lf)
	idxR := nth(3, lf)
	step := nth(4, lf)
	base := nth(5, lf)
	disp := nth(6, lf)
	invConsts := nth(8, lf)
	kOut := nth(9, lf)
	kTid := nth(10, lf)
	fold := nth(11, lf)
	pa := n2
	pb := alWrap((n2 + 1))
	hi := alWrap((n2 + 2))
	ty := alWrap((n2 + 3))
	fys := alTail(xaBeX64AvxFreeList(alWrap((n2 + 4)), nil))
	loc0 := i64VecSet(i64VecMake(alLen(tdag), -1), 0, 0)
	dr := xaBeX64AvxEmitV256Loop(
		1,
		alLen(tdag),
		tdag,
		nil,
		u1,
		i64VecMake(1, 0),
		loc0,
		pins,
		nil,
		nil,
		fys,
		nil,
	)
	if (dr == nil) {
		return nil
	} else {
		resY := alVecRef(nth(0, dr), kTid)
		paRev := xaBeX64AvxRetargetY(nth(4, dr), resY, pa)
		pbRev := xaBeX64AvxRetargetY(nth(4, dr), resY, pb)
		paFwd := reverse(paRev)
		pbFwd := reverse(pbRev)
		al := xaBeX64AvxAllocLbls(3, cmod, nil)
		ls := alHead(al)
		cm1 := alTail(al)
		lVec := nth(0, ls)
		lSc := nth(1, ls)
		lDone := nth(2, ls)
		p0 := alCons([]any{5, "ge", lSc}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), []any{[]any{0, lh}}))
		p1 := func() any { if alEq(kind, alSym("jl-r")) { return alCons([]any{5, "o", lSc}, alCons([]any{11, uIdx, alWrap((2 * step))}, alCons([]any{1, uIdx, lim}, p0))) }; return p0 }()
		p2 := alCons([]any{5, "l", lSc}, alCons([]any{10, uIdx, alWrap((6 * step))}, alCons([]any{5, "o", lSc}, alCons([]any{24, uIdx, cnt}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{1, uIdx, lim} }; return []any{4, uIdx, lim} }(), p1)))))
		p3 := alCons([]any{5, "e", lSc}, alCons([]any{28, uIdx, uIdx}, alCons([]any{16, uIdx, "rt_has_avx2_fma"}, p2)))
		p4 := xaBeX64AvxEmitV256Masks(
			pins,
			xaBeX64AvxEmitConsts(invConsts, 0, alVecRef(pins, 0), alVecRef(pins, 1), uIdx, p3),
		)
		p5 := alCons([]any{11, cnt, alWrap((2 * step))}, func() any { if (step == 256) { return alCons([]any{36, uIdx, 3}, alCons([]any{1, uIdx, cnt}, p4)) }; return alCons([]any{1, uIdx, cnt}, p4) }())
		p6 := xaAppendFast(paRev, alCons([]any{210, 0, base, uIdx, disp, 0, 3}, p5))
		b0 := alCons([]any{0, lVec}, alCons([]any{191}, p6))
		b1 := xaBeX64LfPipeStep(base, uIdx, (disp + 32), pbFwd, pa, hi, ty, kOut, fold, b0)
		b2 := xaBeX64LfPipeStep(base, uIdx, (disp + 64), paFwd, pb, hi, ty, kOut, fold, b1)
		b3 := alCons([]any{5, "l", lVec}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), alCons([]any{11, cnt, alWrap((2 * step))}, alCons([]any{11, uIdx, 64}, b2))))
		e0 := xaBeX64LfEmitFold4(pa, hi, ty, kOut, fold, b3)
		e1 := alCons([]any{12, cnt, step}, alCons([]any{105}, e0))
		e2 := func() any { if (idxR >= 0) { return alCons([]any{36, idxR, 3}, alCons([]any{1, idxR, cnt}, e1)) }; return e1 }()
		e3 := alCons([]any{5, "ge", lDone}, alCons(func() any { if alEq(kind, alSym("jl-r")) { return []any{22, cnt, lim} }; return []any{10, cnt, lim} }(), e2))
		sc := alCons([]any{0, lSc}, xaAppendFast(xaBeX64AvxRetargetSc(origRev, lSc), []any{[]any{0, lDone}}))
		return alCons(xaRevPrepend(e3, sc), cm1)
	}
}

