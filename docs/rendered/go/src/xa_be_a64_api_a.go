// [Alien pure view (go) | 163 fns, 0 structs | 0 effectful]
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

// Emit prologue, entry parameter setup, and lowered hot+cold blocks into one AArch64 IR list.
func xaBeA64BlkHasFpGetP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		op := xaAirInstOp(xaAirVInstAt(insts, i))
		return (alEq(op, alSym("l.fp.get")) || alEqual(op, "l.fp.get"))
	}()) {
		return true
	} else {
		return xaBeA64BlkHasFpGetP(insts, alWrap((i + 1)), n)
	}
}

// Scan all blocks of a function to report `(has-switch-p . has-fp-get-p)`.
func xaBeA64FnHasJtblOrFpP(blks any, i any, n any, hasSw any, hasFp any) any {
	if (i >= n) {
		return alCons(hasSw, hasFp)
	} else {
		blk := xaAirVBlkAt(blks, i)
		tm := xaAirBlkTerm(blk)
		sw1 := alOr(
			hasSw,
			func() any {
				return ((!(tm == nil)) && alEqual(xaBeA64OpStr(xaAirTermOp(tm)), "switch"))
			},
		)
		insts := xaAirBlkInsts(blk)
		fp1 := alOr(hasFp, func() any { return xaBeA64BlkHasFpGetP(insts, 0, xaAirVNinsts(insts)) })
		return xaBeA64FnHasJtblOrFpP(blks, alWrap((i + 1)), n, sw1, fp1)
	}
}

// Check whether an AArch64 IR instruction accesses frame-pointer (`x29`) offsets below `limit` (or computes dynamic `x29` offsets).
func xaBeA64InsFpBelowP(ins any, limit any) any {
	if (!pairp(ins)) {
		return nil
	} else {
		op := alHead(ins)
		if (alEq(op, alSym("ldur-x")) ||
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
			alEq(op, alSym("stur-q"))) {
			return alAnd(
				alEqual(nth(2, ins), 29),
				func() any {
					return alAnd(xaBeA64ChkFxP(nth(3, ins)), func() any { return (nth(3, ins) < limit) })
				},
			)
		} else if (alEq(op, alSym("stp-off")) ||
			alEq(op, alSym("ldp-off")) ||
			alEq(op, alSym("stp-d-off")) ||
			alEq(op, alSym("ldp-d-off"))) {
			return alAnd(
				alEqual(nth(3, ins), 29),
				func() any {
					return alAnd(xaBeA64ChkFxP(nth(4, ins)), func() any { return (alWrap((nth(4, ins) * 8)) < limit) })
				},
			)
		} else if (alEq(op, alSym("stp-q-off")) || alEq(op, alSym("ldp-q-off"))) {
			return alAnd(
				alEqual(nth(3, ins), 29),
				func() any {
					return alAnd(xaBeA64ChkFxP(nth(4, ins)), func() any { return (alWrap((nth(4, ins) * 16)) < limit) })
				},
			)
		} else if alEq(op, alSym("sub-i")) {
			return alAnd(
				alEqual(nth(2, ins), 29),
				func() any {
					return alAnd(xaBeA64ChkFxP(nth(3, ins)), func() any { return (alWrap((0 - nth(3, ins))) < limit) })
				},
			)
		} else if alEq(op, alSym("sub-i12")) {
			return alEqual(nth(2, ins), 29)
		} else if (alEq(op, alSym("sub-r")) ||
			alEq(op, alSym("add-r")) ||
			alEq(op, alSym("add-r-lsl")) ||
			alEq(op, alSym("add-r-lsr")) ||
			alEq(op, alSym("add-r-asr")) ||
			alEq(op, alSym("sub-r-lsl")) ||
			alEq(op, alSym("sub-r-lsr")) ||
			alEq(op, alSym("sub-r-asr")) ||
			alEq(op, alSym("ldr-rx")) ||
			alEq(op, alSym("ldr-rw")) ||
			alEq(op, alSym("ldrsw-rx")) ||
			alEq(op, alSym("ldr-rh")) ||
			alEq(op, alSym("ldrsh-rx")) ||
			alEq(op, alSym("ldr-rb")) ||
			alEq(op, alSym("ldrsb-rx")) ||
			alEq(op, alSym("str-rx")) ||
			alEq(op, alSym("str-rw")) ||
			alEq(op, alSym("str-rh")) ||
			alEq(op, alSym("str-rb")) ||
			alEq(op, alSym("ldr-rd")) ||
			alEq(op, alSym("ldr-rs")) ||
			alEq(op, alSym("ldr-rq")) ||
			alEq(op, alSym("str-rd")) ||
			alEq(op, alSym("str-rs")) ||
			alEq(op, alSym("str-rq"))) {
			return (alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29))
		} else {
			return nil
		}
	}
}

// Return true if any instruction in an AArch64 IR list accesses frame-pointer (`x29`) offsets below `limit`.
func xaBeA64IrUsesFpBelowP(ir any, limit any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(xaBeA64InsFpBelowP(alHead(ir), limit)) {
		return true
	} else {
		return xaBeA64IrUsesFpBelowP(alTail(ir), limit)
	}
}

// Rewrite (or drop when 0) the prologue `sub sp, sp, old-tot` instruction before the first body block label.
func xaBeA64PatchPrologueSubSp(xs any, oldTot any, newTot any, seenFp any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alTruthy(seenFp) &&
			alEq(op, alSym("sub-i")) &&
			alEqual(nth(1, ins), 31) &&
			alEqual(nth(2, ins), 31) &&
			alEqual(nth(3, ins), oldTot)) {
			if (newTot > 0) {
				return xaRevPrepend(acc, alCons([]any{alSym("sub-i"), 31, 31, newTot}, alTail(xs)))
			} else {
				return xaRevPrepend(acc, alTail(xs))
			}
		} else if (alTruthy(seenFp) && alEq(op, alSym("lbl"))) {
			return xaRevPrepend(acc, xs)
		} else {
			return xaBeA64PatchPrologueSubSp(
				alTail(xs),
				oldTot,
				newTot,
				alOr(
					seenFp,
					func() any {
						return (alEq(op, alSym("mov-rr")) && alEqual(nth(1, ins), 29) && alEqual(nth(2, ins), 31))
					},
				),
				alCons(ins, acc),
			)
		}
	}
}

// Shrink a framed function's prologue `sub sp` when scratch slots below `pos-after-prof` were never referenced.
func xaBeA64TrimFrame(irList any, fr any) any {
	posProf := xaBeA64FrPosAfterProf(fr)
	oldTot := xaBeA64FrTotBelow(fr)
	if (alTruthy(xaBeA64FrFramelessP(fr)) ||
		(xaBeA64FrAllocaBase(fr) < 0) ||
		(xaBeA64FrTier2OutBytes(fr) > 0) ||
		(posProf == nil) ||
		(oldTot > 4095)) {
		return irList
	} else {
		newTot := xaBeA64AlignUp(posProf, 16)
		if ((newTot >= 16) &&
			(newTot < oldTot) &&
			(!(alTruthy(xaBeA64IrUsesFpBelowP(irList, alWrap((0 - posProf))))))) {
			return xaBeA64PatchPrologueSubSp(irList, oldTot, newTot, nil, nil)
		} else {
			return irList
		}
	}
}

// Merge a callee's 8-bit GPR argument mask into `call-use-m` via bitwise OR.
func xaBeA64CallUsePut(cm any, lbl any, mask any) any {
	old := alGet(cm, lbl)
	return alPut(cm, lbl, func() any { if (old == nil) { return mask }; return (old | mask) }())
}

// Fast GPR argument counter avoiding `norm-rep`/`rep-kind` on common `"val"`/`"i64"`/`"ptr"` operands.
func xaBeA64CountGprArgsFast(args any, g any, valtbl any) any {
	if ((args == nil) || (g >= 8)) {
		return g
	} else {
		oty := xaAirVOpType(alHead(args), valtbl)
		if ((oty == nil) ||
			alEqual(oty, "val") ||
			alEqual(oty, "i64") ||
			alEqual(oty, "ptr") ||
			(!alTruthy(xaBeA64RepFpSimdP(xaAirRaNormRep(oty))))) {
			return xaBeA64CountGprArgsFast(alTail(args), alWrap((g + 1)), valtbl)
		} else {
			return xaBeA64CountGprArgsFast(alTail(args), g, valtbl)
		}
	}
}

// Compute the 8-bit GPR argument register mask `((1 << min(g, 8)) - 1)` for a call's argument operands.
func xaBeA64ArgsGprMask(args any, valtbl any) any {
	return alWrap((alWrap(alShl(1, xaBeA64CountGprArgsFast(args, 0, valtbl))) - 1))
}

// Single-pass per-block scanner collecting vreg use counts, frame staging/call/fp flags, and exact callee GPR masks.
func xaBeA64ScanBlkAll(insts any, i any, n any, valtbl any, fnLblMap any, mx any, hc any, hfp any, umap any, cmap any) any {
	if (i >= n) {
		return []any{mx, hc, hfp, umap, cmap}
	} else {
		ins := xaAirVInstAt(insts, i)
		args := xaAirInstArgs(ins)
		umap1 := xaBeA64CountOpsWl(args, umap)
		op := xaBeA64OpStr(xaAirInstOp(ins))
		c0 := func() any { if (alLen(op) > 0) { return alAt(op, 0) }; return 0 }()
		if (c0 == 108) {
			c2 := func() any { if (alLen(op) > 2) { return alAt(op, 2) }; return 0 }()
			if ((c2 == 97) && alEqual(op, "l.alloc")) {
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					mx,
					true,
					hfp,
					umap1,
					xaBeA64CallUsePut(cmap, "rt_alloc", 1),
				)
			} else if ((c2 == 97) && alEqual(op, "l.alloc.fill")) {
				cm1 := xaBeA64CallUsePut(xaBeA64CallUsePut(cmap, "rt_alloc", 1), "rt_rem_slot", 3)
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					xaBeA64Max2(mx, 1),
					true,
					hfp,
					umap1,
					cm1,
				)
			} else if ((c2 == 115) && alEqual(op, "l.store.wb")) {
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					mx,
					true,
					hfp,
					umap1,
					xaBeA64CallUsePut(cmap, "rt_rem_slot", 3),
				)
			} else if ((c2 == 109) && alEqual(op, "l.memset")) {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, true, hfp, umap1, cmap)
			} else if ((c2 == 102) && alEqual(op, "l.fp.get")) {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, true, umap1, cmap)
			} else {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, hfp, umap1, cmap)
			}
		} else if (c0 == 99) {
			if (alEqual(op, "call") || alEqual(op, "call.u")) {
				flbl := xaBeA64FnLbl(xaAirVCalleeName(args), fnLblMap)
				cm1 := xaBeA64CallUsePut(cmap, flbl, xaBeA64ArgsGprMask(alTail(args), valtbl))
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, true, hfp, umap1, cm1)
			} else if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw")) {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, true, hfp, umap1, cmap)
			} else if alEqual(op, "call.rt") {
				rtName := xaAirVCalleeName(args)
				varP := alAnd(stringp(rtName), func() any { return xaBeA64RtVariadicP(rtName) })
				need := func() any { if alTruthy(varP) { return xaBeA64Max2(0, alWrap((xaListLen(args) - 1))) }; return 0 }()
				cm1 := func() any {
					if stringp(rtName) {
						return xaBeA64CallUsePut(
							cmap,
							rtName,
							func() any { if alTruthy(varP) { return 3 }; return xaBeA64ArgsGprMask(alTail(args), valtbl) }(),
						)
					} else {
						return cmap
					}
				}()
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					xaBeA64Max2(mx, need),
					true,
					hfp,
					umap1,
					cm1,
				)
			} else if alEqual(op, "call.clo") {
				need := xaBeA64Max2(0, alWrap((xaListLen(args) - 1)))
				cm1 := xaBeA64CallUsePut(cmap, "rt_call_clo", 7)
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					xaBeA64Max2(mx, need),
					true,
					hfp,
					umap1,
					cm1,
				)
			} else {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, hfp, umap1, cmap)
			}
		} else if (c0 == 104) {
			if alEqual(op, "h.mv.call") {
				need := xaBeA64Max2(0, alWrap((xaListLen(args) - 1)))
				cm1 := xaBeA64CallUsePut(cmap, "rt_call_clo", 7)
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					xaBeA64Max2(mx, need),
					true,
					hfp,
					umap1,
					cm1,
				)
			} else if alEqual(op, "h.arena.enter") {
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					mx,
					true,
					hfp,
					umap1,
					xaBeA64CallUsePut(cmap, "rt_arena_enter", 0),
				)
			} else if alEqual(op, "h.arena.exit") {
				mvP := (xaListLen(xaAirInstDsts(ins)) > 1)
				need := func() any { if alTruthy(mvP) { return xaListLen(args) }; return 0 }()
				cm1 := xaBeA64CallUsePut(
					cmap,
					func() any { if alTruthy(mvP) { return "rt_arena_exit_mv" }; return "rt_arena_exit" }(),
					func() any { if alTruthy(mvP) { return 0 }; return 1 }(),
				)
				return xaBeA64ScanBlkAll(
					insts,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					xaBeA64Max2(mx, need),
					true,
					hfp,
					umap1,
					cm1,
				)
			} else if alEqual(op, "h.clo.new") {
				na := xaListLen(args)
				if (na > 1) {
					cm1 := xaBeA64CallUsePut(xaBeA64CallUsePut(cmap, "rt_alloc_clo", 15), "rt_rem_slot", 3)
					return xaBeA64ScanBlkAll(
						insts,
						alWrap((i + 1)),
						n,
						valtbl,
						fnLblMap,
						xaBeA64Max2(mx, na),
						true,
						hfp,
						umap1,
						cm1,
					)
				} else {
					return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, hfp, umap1, cmap)
				}
			} else if alEqual(op, "h.catch.enter") {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, true, hfp, umap1, cmap)
			} else {
				return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, hfp, umap1, cmap)
			}
		} else {
			return xaBeA64ScanBlkAll(insts, alWrap((i + 1)), n, valtbl, fnLblMap, mx, hc, hfp, umap1, cmap)
		}
	}
}

// Single-pass function scanner returning `(list (list max-stage has-call has-sw has-fp) use-cnt-m call-use-m)`.
func xaBeA64ScanFnAll(blks any, i any, n any, valtbl any, fnLblMap any, mx any, hc any, hsw any, hfp any, umap any, cmap any) any {
	if (i >= n) {
		return []any{[]any{mx, hc, hsw, hfp}, umap, cmap}
	} else {
		blk := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(blk)
		r1 := xaBeA64ScanBlkAll(insts, 0, xaAirVNinsts(insts), valtbl, fnLblMap, mx, hc, hfp, umap, cmap)
		mx1 := nth(0, r1)
		hc1 := nth(1, r1)
		hfp1 := nth(2, r1)
		um1 := nth(3, r1)
		cm1 := nth(4, r1)
		term := xaAirBlkTerm(blk)
		if (term == nil) {
			return xaBeA64ScanFnAll(blks, alWrap((i + 1)), n, valtbl, fnLblMap, mx1, hc1, hsw, hfp1, um1, cm1)
		} else {
			targs := xaAirTermArgs(term)
			um2 := xaBeA64CountOpsWl(targs, um1)
			tmOp := xaBeA64OpStr(xaAirTermOp(term))
			tc0 := func() any { if (alLen(tmOp) > 0) { return alAt(tmOp, 0) }; return 0 }()
			if (tc0 == 116) {
				if (alEqual(tmOp, "tailcall") || alEqual(tmOp, "tailcall.u")) {
					flbl := xaBeA64FnLbl(xaAirVCalleeName(targs), fnLblMap)
					cm2 := xaBeA64CallUsePut(cm1, flbl, xaBeA64ArgsGprMask(alTail(targs), valtbl))
					return xaBeA64ScanFnAll(blks, alWrap((i + 1)), n, valtbl, fnLblMap, mx1, hc1, hsw, hfp1, um2, cm2)
				} else if alEqual(tmOp, "tailcall.clo") {
					tneed := xaBeA64Max2(0, alWrap((xaListLen(targs) - 1)))
					cm2 := xaBeA64CallUsePut(cm1, "rt_call_clo", 7)
					return xaBeA64ScanFnAll(
						blks,
						alWrap((i + 1)),
						n,
						valtbl,
						fnLblMap,
						xaBeA64Max2(mx1, tneed),
						true,
						hsw,
						hfp1,
						um2,
						cm2,
					)
				} else if alEqual(tmOp, "tailcall.rt") {
					rtName := xaAirVCalleeName(targs)
					varP := alAnd(stringp(rtName), func() any { return xaBeA64RtVariadicP(rtName) })
					tneed := func() any { if alTruthy(varP) { return xaBeA64Max2(0, alWrap((xaListLen(targs) - 1))) }; return 0 }()
					cm2 := func() any {
						if stringp(rtName) {
							return xaBeA64CallUsePut(
								cm1,
								rtName,
								func() any { if alTruthy(varP) { return 3 }; return xaBeA64ArgsGprMask(alTail(targs), valtbl) }(),
							)
						} else {
							return cm1
						}
					}()
					return xaBeA64ScanFnAll(
						blks,
						alWrap((i + 1)),
						n,
						valtbl,
						fnLblMap,
						xaBeA64Max2(mx1, tneed),
						true,
						hsw,
						hfp1,
						um2,
						cm2,
					)
				} else if alEqual(tmOp, "trap") {
					userP := (pairp(targs) && alEqual(xaBeA64OpStr(xaAirVOpArg1(alHead(targs))), "user"))
					tneed := func() any { if alTruthy(userP) { return xaBeA64Max2(0, alWrap((xaListLen(targs) - 1))) }; return 0 }()
					cm2 := func() any { if alTruthy(userP) { return xaBeA64CallUsePut(cm1, "rt_b_error", 3) }; return cm1 }()
					return xaBeA64ScanFnAll(
						blks,
						alWrap((i + 1)),
						n,
						valtbl,
						fnLblMap,
						xaBeA64Max2(mx1, tneed),
						alOr(hc1, func() any { return userP }),
						hsw,
						hfp1,
						um2,
						cm2,
					)
				} else {
					return xaBeA64ScanFnAll(blks, alWrap((i + 1)), n, valtbl, fnLblMap, mx1, hc1, hsw, hfp1, um2, cm1)
				}
			} else if ((tc0 == 115) && alEqual(tmOp, "switch")) {
				return xaBeA64ScanFnAll(blks, alWrap((i + 1)), n, valtbl, fnLblMap, mx1, hc1, true, hfp1, um2, cm1)
			} else if ((tc0 == 104) && alEqual(tmOp, "h.catch-ret")) {
				return xaBeA64ScanFnAll(
					blks,
					alWrap((i + 1)),
					n,
					valtbl,
					fnLblMap,
					mx1,
					true,
					hsw,
					hfp1,
					um2,
					xaBeA64CallUsePut(cm1, "rt_arena_unwind_to", 3),
				)
			} else {
				return xaBeA64ScanFnAll(blks, alWrap((i + 1)), n, valtbl, fnLblMap, mx1, hc1, hsw, hfp1, um2, cm1)
			}
		}
	}
}

// Scan `ir` for every `[x29, #off]` stack slot read and candidate non-GC store offsets; returns `'bail` if `x29` escapes.
func xaBeA64DssScan(xs any, gcFloor any, safeSlotMin any, usedM any, cands any) any {
	if (xs == nil) {
		return alCons(usedM, cands)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("ldur-x"), alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"):
			if alEqual(nth(2, ins), 29) {
				off := nth(3, ins)
				return xaBeA64DssScan(
					alTail(xs),
					gcFloor,
					safeSlotMin,
					alPut(alPut(usedM, off, true), (off & -8), true),
					cands,
				)
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("ldur-q"):
			if alEqual(nth(2, ins), 29) {
				off := nth(3, ins)
				return xaBeA64DssScan(
					alTail(xs),
					gcFloor,
					safeSlotMin,
					alPut(alPut(usedM, off, true), alWrap((off + 8)), true),
					cands,
				)
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("ldp-off"), alSym("ldp-d-off"):
			if alEqual(nth(3, ins), 29) {
				off := alWrap((nth(4, ins) * 8))
				return xaBeA64DssScan(
					alTail(xs),
					gcFloor,
					safeSlotMin,
					alPut(alPut(usedM, off, true), alWrap((off + 8)), true),
					cands,
				)
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("ldp-q-off"):
			if alEqual(nth(3, ins), 29) {
				off := alWrap((nth(4, ins) * 16))
				return xaBeA64DssScan(
					alTail(xs),
					gcFloor,
					safeSlotMin,
					alPut(alPut(alPut(alPut(usedM, off, true), alWrap((off + 8)), true), alWrap((off + 16)), true), alWrap((off + 24)), true),
					cands,
				)
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("stur-x"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"):
			if (alEqual(nth(2, ins), 29) && (nth(3, ins) < gcFloor) && (nth(3, ins) >= safeSlotMin)) {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, alCons(nth(3, ins), cands))
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("stur-q"):
			if (alEqual(nth(2, ins), 29) &&
				(alWrap((nth(3, ins) + 8)) < gcFloor) &&
				(nth(3, ins) >= safeSlotMin)) {
				return xaBeA64DssScan(
					alTail(xs),
					gcFloor,
					safeSlotMin,
					usedM,
					alCons(alCons(alSym("q"), nth(3, ins)), cands),
				)
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
			if alEqual(nth(2, ins), 29) {
				return alSym("bail")
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
			if (alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29)) {
				return alSym("bail")
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		case alSym("mov-rr"):
			if (alEqual(nth(2, ins), 29) && (!(alEqual(nth(1, ins), 31)))) {
				return alSym("bail")
			} else {
				return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
			}
		default:
			return xaBeA64DssScan(alTail(xs), gcFloor, safeSlotMin, usedM, cands)
		}
	}
}

// Check whether any candidate non-GC store offset recorded by `dss-scan` is absent from `used-m`.
func xaBeA64DssAnyDeadP(cands any, usedM any) any {
	if (cands == nil) {
		return nil
	} else {
		c := alHead(cands)
		if pairp(c) {
			off := alTail(c)
			if ((!(alHas(usedM, off))) && (!(alHas(usedM, alWrap((off + 8)))))) {
				return true
			} else {
				return xaBeA64DssAnyDeadP(alTail(cands), usedM)
			}
		} else if ((!(alHas(usedM, c))) && (!(alHas(usedM, (c & -8))))) {
			return true
		} else {
			return xaBeA64DssAnyDeadP(alTail(cands), usedM)
		}
	}
}

// Filter out single-slot stores to non-GC raw/scratch stack slots (`off < gc-floor`, `off >= safe-slot-min`) with zero reads.
func xaBeA64DssFilter(xs any, gcFloor any, safeSlotMin any, usedM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) ||
				alEq(op, alSym("stur-w")) ||
				alEq(op, alSym("stur-h")) ||
				alEq(op, alSym("stur-b")) ||
				alEq(op, alSym("stur-d")) ||
				alEq(op, alSym("stur-s"))) &&
			alEqual(nth(2, ins), 29)) {
			off := nth(3, ins)
			if ((off < gcFloor) &&
				(off >= safeSlotMin) &&
				(!(alHas(usedM, off))) &&
				(!(alHas(usedM, (off & -8))))) {
				return xaBeA64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, acc)
			} else {
				return xaBeA64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, alCons(ins, acc))
			}
		} else if (alEq(op, alSym("stur-q")) && alEqual(nth(2, ins), 29)) {
			off := nth(3, ins)
			if ((off < gcFloor) &&
				(alWrap((off + 8)) < gcFloor) &&
				(off >= safeSlotMin) &&
				(!(alHas(usedM, off))) &&
				(!(alHas(usedM, alWrap((off + 8)))))) {
				return xaBeA64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, acc)
			} else {
				return xaBeA64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, alCons(ins, acc))
			}
		} else {
			return xaBeA64DssFilter(alTail(xs), gcFloor, safeSlotMin, usedM, alCons(ins, acc))
		}
	}
}

// Eliminate dead writes to unread non-GC raw/scratch stack slots below `gc-floor` (zero IR allocation when none exist).
func xaBeA64DeadSlotStores(ir any, fr any, safeSlotMin any, hasFpGetP any) any {
	gcFloor := func() any { if alTruthy(xaBeA64FrCountedP(fr)) { return alWrap((-8 - alWrap((8 * xaBeA64FrNTot(fr))))) }; return -8 }()
	if ((ir == nil) ||
		alTruthy(hasFpGetP) ||
		alTruthy(xaBeA64FrFramelessP(fr)) ||
		(safeSlotMin >= gcFloor) ||
		(alWrap((0 - xaBeA64FrTotBelow(fr))) >= gcFloor)) {
		return ir
	} else {
		sc := xaBeA64DssScan(ir, gcFloor, safeSlotMin, map[any]any{}, nil)
		if (alEq(sc, alSym("bail")) ||
			(alTail(sc) == nil) ||
			(!(alTruthy(xaBeA64DssAnyDeadP(alTail(sc), alHead(sc)))))) {
			return ir
		} else {
			return xaBeA64DssFilter(ir, gcFloor, safeSlotMin, alHead(sc), nil)
		}
	}
}

// Build `(list cs-pairs cs-off-m cs-mask)` for callee-saved GPRs in `x19..x25` with canonical offsets in `[-248, -8]`.
func xaBeA64RcsBuildSaved(rawOffs any, pairs any, offM any, mask any) any {
	if (rawOffs == nil) {
		return []any{reverse(pairs), offM, mask}
	} else {
		p := alHead(rawOffs)
		gid := xaBeA64GprId(alHead(p))
		off := alTail(p)
		if ((gid >= 19) && (gid <= 25) && (off >= -248) && (off <= -8) && ((off & 7) == 0)) {
			return xaBeA64RcsBuildSaved(
				alTail(rawOffs),
				alCons(alCons(gid, off), pairs),
				alPut(offM, off, gid),
				(mask | alWrap(alShl(1, gid))),
			)
		} else {
			return xaBeA64RcsBuildSaved(alTail(rawOffs), pairs, offM, mask)
		}
	}
}

// Verify `op` is handled by `xa-be-a64-rcs-subst-ins` so remapping never misses a GPR operand.
func xaBeA64RcsKnownOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("bl"), alSym("blr"), alSym("br"), alSym("ret"), alSym("nop"), alSym("brk"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"), alSym("wfi"), alSym("yield"), alSym("clrex"), alSym("movz"), alSym("movk"), alSym("movn"), alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("madd"), alSym("msub"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("cset"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("adr-str-x"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-x"), alSym("stlxr-x"), alSym("ldaxr-w"), alSym("stlxr-w"), alSym("ldaxr-h"), alSym("stlxr-h"), alSym("ldaxr-b"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-dx"), alSym("fmov-xd"), alSym("scvtf-dx"), alSym("fcvtzs-xd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fmov-xs"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return true
	default:
		return nil
	}
}

// Verify every reference to a candidate callee-saved slot is strictly its canonical save/restore and check for
// catch-handler `adr-lbl`, escaping `x29`, syscalls, or unknown ops; returns `(cons ok-p has-real-call-p)`.
func xaBeA64RcsCheck(xs any, csOffM any, hasCall any) any {
	if (xs == nil) {
		return alCons(true, hasCall)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (!alTruthy(xaBeA64RcsKnownOpP(op))) {
			return alCons(nil, nil)
		} else {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("adr-lbl"):
				if alTruthy(xaBeA64PeepLocalLblP(nth(2, ins))) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("blr"):
				return xaBeA64RcsCheck(alTail(xs), csOffM, true)
			case alSym("bl"):
				isTrap := alAnd(
					xaBeA64PeepNoreturnTrapP(nth(1, ins)),
					func() any {
						return (pairp(alTail(xs)) && alEq(alHead(alHead(alTail(xs))), alSym("brk")))
					},
				)
				return xaBeA64RcsCheck(alTail(xs), csOffM, alOr(hasCall, func() any { return (!alTruthy(isTrap)) }))
			case alSym("stp-pre"):
				if alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				} else {
					return alCons(nil, nil)
				}
			case alSym("ldp-post"):
				if alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				} else {
					return alCons(nil, nil)
				}
			case alSym("stur-x"), alSym("ldur-x"):
				if (alEqual(nth(2, ins), 29) && alHas(csOffM, nth(3, ins))) {
					if alEqual(nth(1, ins), alGet(csOffM, nth(3, ins))) {
						return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
					} else {
						return alCons(nil, nil)
					}
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("stp-off"), alSym("ldp-off"):
				if alEqual(nth(3, ins), 29) {
					o1 := alWrap((nth(4, ins) * 8))
					o2 := alWrap((o1 + 8))
					ok1 := ((!(alHas(csOffM, o1))) || alEqual(nth(1, ins), alGet(csOffM, o1)))
					ok2 := ((!(alHas(csOffM, o2))) || alEqual(nth(2, ins), alGet(csOffM, o2)))
					if (alTruthy(ok1) && alTruthy(ok2)) {
						return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
					} else {
						return alCons(nil, nil)
					}
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("ldur-w"), alSym("ldursw-x"), alSym("ldur-h"), alSym("ldursh-x"), alSym("ldur-b"), alSym("ldursb-x"), alSym("ldur-d"), alSym("ldur-s"), alSym("stur-w"), alSym("stur-h"), alSym("stur-b"), alSym("stur-d"), alSym("stur-s"):
				if (alEqual(nth(2, ins), 29) && alHas(csOffM, (nth(3, ins) & -8))) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("ldur-q"), alSym("stur-q"):
				if (alEqual(nth(2, ins), 29) &&
					(alHas(csOffM, nth(3, ins)) || alHas(csOffM, alWrap((nth(3, ins) + 8))))) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("stp-d-off"), alSym("ldp-d-off"):
				if (alEqual(nth(3, ins), 29) &&
					alTruthy(func() any {
						o1 := alWrap((nth(4, ins) * 8))
						return (alHas(csOffM, o1) || alHas(csOffM, alWrap((o1 + 8))))
					}())) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("stp-q-off"), alSym("ldp-q-off"):
				if (alEqual(nth(3, ins), 29) &&
					alTruthy(func() any {
						o1 := alWrap((nth(4, ins) * 16))
						return (alHas(csOffM, o1) ||
							alHas(csOffM, alWrap((o1 + 8))) ||
							alHas(csOffM, alWrap((o1 + 16))) ||
							alHas(csOffM, alWrap((o1 + 24))))
					}())) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
				if alEqual(nth(2, ins), 29) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
				if (alEqual(nth(2, ins), 29) || alEqual(nth(3, ins), 29)) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			case alSym("mov-rr"):
				if (alEqual(nth(2, ins), 29) && (!(alEqual(nth(1, ins), 31)))) {
					return alCons(nil, nil)
				} else {
					return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
				}
			default:
				return xaBeA64RcsCheck(alTail(xs), csOffM, hasCall)
			}
		}
	}
}

// Strip canonical saves/restores for candidate slots in `off-m`, splitting mixed `stp-off`/`ldp-off` pairs.
func xaBeA64RcsMaskSr(xs any, offM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("ldur-x"))) &&
			alEqual(nth(2, ins), 29) &&
			alHas(offM, nth(3, ins))) {
			return xaBeA64RcsMaskSr(alTail(xs), offM, acc)
		} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("ldp-off"))) && alEqual(nth(3, ins), 29)) {
			o1 := alWrap((nth(4, ins) * 8))
			o2 := alWrap((o1 + 8))
			h1 := alHas(offM, o1)
			h2 := alHas(offM, o2)
			sop := func() any { if alEq(op, alSym("stp-off")) { return alSym("stur-x") }; return alSym("ldur-x") }()
			if (alTruthy(h1) && alTruthy(h2)) {
				return xaBeA64RcsMaskSr(alTail(xs), offM, acc)
			} else if alTruthy(h1) {
				return xaBeA64RcsMaskSr(alTail(xs), offM, alCons([]any{sop, nth(2, ins), 29, o2}, acc))
			} else if alTruthy(h2) {
				return xaBeA64RcsMaskSr(alTail(xs), offM, alCons([]any{sop, nth(1, ins), 29, o1}, acc))
			} else {
				return xaBeA64RcsMaskSr(alTail(xs), offM, alCons(ins, acc))
			}
		} else {
			return xaBeA64RcsMaskSr(alTail(xs), offM, alCons(ins, acc))
		}
	}
}

// Partition masked IR into basic blocks for callee-saved interference liveness (excluding `cs-mask` from `ret` exits).
// When `raw-mv-p` is true, `(ret)` keeps `x1..x7` live even after `(str-x 31 28 224)`.
func xaBeA64RcsSplitBlksEx(xs any, bid any, curRev any, curNonlbl any, seenClr any, buse any, bdef any, csMask any, callUseM any, rawMvP any, lblM any, acc any) any {
	if (xs == nil) {
		acc1 := func() any { if (curRev == nil) { return acc }; return alCons([]any{bid, curRev, buse, bdef, nil, 536870911, nil}, acc) }()
		return alCons(acc1, lblM)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			l := nth(1, ins)
			if alTruthy(curNonlbl) {
				nbid := alWrap((bid + 1))
				return xaBeA64RcsSplitBlksEx(
					r1,
					nbid,
					[]any{ins},
					nil,
					nil,
					0,
					0,
					csMask,
					callUseM,
					rawMvP,
					alPut(lblM, l, nbid),
					alCons([]any{bid, curRev, buse, bdef, nil, 0, true}, acc),
				)
			} else {
				return xaBeA64RcsSplitBlksEx(
					r1,
					bid,
					alCons(ins, curRev),
					nil,
					seenClr,
					buse,
					bdef,
					csMask,
					callUseM,
					rawMvP,
					alPut(lblM, l, bid),
					acc,
				)
			}
		case alSym("b"), alSym("b-far"):
			return xaBeA64RcsSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, []any{nth(1, ins)}, 0, nil}, acc),
			)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, callUseM)
			buse1 := (buse | ((ud & 536870911) & (536870911 ^ bdef)))
			tgt := func() any {
				if (alEq(op, alSym("tbz")) ||
					alEq(op, alSym("tbz-far")) ||
					alEq(op, alSym("tbnz")) ||
					alEq(op, alSym("tbnz-far"))) {
					return nth(3, ins)
				} else {
					return nth(2, ins)
				}
			}()
			return xaBeA64RcsSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse1, bdef, []any{tgt}, 0, true}, acc),
			)
		case alSym("ret"):
			ex := (func() any { if (alTruthy(seenClr) && (!alTruthy(rawMvP))) { return 536346625 }; return 536346879 }() & (536870911 ^ csMask))
			return xaBeA64RcsSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, nil, ex, nil}, acc),
			)
		case alSym("brk"):
			return xaBeA64RcsSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse, bdef, nil, 0, nil}, acc),
			)
		case alSym("br"):
			u := xaBeA64PeepGbit(nth(1, ins))
			buse1 := (buse | (u & (536870911 ^ bdef)))
			return xaBeA64RcsSplitBlksEx(
				r1,
				alWrap((bid + 1)),
				nil,
				nil,
				nil,
				0,
				0,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				alCons([]any{bid, alCons(ins, curRev), buse1, bdef, nil, 536870911, nil}, acc),
			)
		default:
			ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, callUseM)
			u := (ud & 536870911)
			d := alShr(ud, 29)
			buse1 := (buse | (u & (536870911 ^ bdef)))
			bdef1 := (bdef | d)
			sc1 := func() any {
				if (alEq(op, alSym("str-x")) && alEqual(nth(2, ins), 28) && alEqual(nth(3, ins), 224)) {
					return alEqual(nth(1, ins), 31)
				} else if (alEq(op, alSym("bl")) || alEq(op, alSym("blr"))) {
					return nil
				} else {
					return seenClr
				}
			}()
			return xaBeA64RcsSplitBlksEx(
				r1,
				bid,
				alCons(ins, curRev),
				true,
				sc1,
				buse1,
				bdef1,
				csMask,
				callUseM,
				rawMvP,
				lblM,
				acc,
			)
		}
	}
}

// Legacy wrapper for `xa-be-a64-rcs-split-blks-ex` (`raw-mv-p = nil`).
func xaBeA64RcsSplitBlks(xs any, bid any, curRev any, curNonlbl any, seenClr any, buse any, bdef any, csMask any, callUseM any, lblM any, acc any) any {
	return xaBeA64RcsSplitBlksEx(
		xs,
		bid,
		curRev,
		curNonlbl,
		seenClr,
		buse,
		bdef,
		csMask,
		callUseM,
		nil,
		lblM,
		acc,
	)
}

// Compute block `live-out` for callee-saved interference (masking out `cs-mask` on external tailcall exits).
func xaBeA64RcsBlkLiveOut(succLbls any, exitLive any, ftP any, nextBid any, lblM any, linM any, csMask any, callUseM any) any {
	m0 := func() any {
		if alTruthy(ftP) {
			v := alGet(linM, nextBid)
			return (exitLive | func() any { if (v == nil) { return 0 }; return v }())
		} else {
			return exitLive
		}
	}()
	if (succLbls == nil) {
		return m0
	} else {
		l := alHead(succLbls)
		tbid := alGet(lblM, l)
		if (!(tbid == nil)) {
			v := alGet(linM, tbid)
			return (m0 | func() any { if (v == nil) { return 0 }; return v }())
		} else if alTruthy(xaBeA64PeepNoreturnTrapP(l)) {
			return (m0 | 469762049)
		} else if ((!(callUseM == nil)) && alHas(callUseM, l)) {
			v := alGet(callUseM, l)
			return (m0 | ((536346624 | func() any { if pairp(v) { return alHead(v) }; return v }()) & (536870911 ^ csMask)))
		} else {
			return (m0 | (536870911 & (536870911 ^ csMask)))
		}
	}
}

// Perform one backward sweep updating `lin-m` for callee-saved interference liveness.
func xaBeA64RcsLiveSweep(revBlks any, lblM any, linM any, csMask any, callUseM any, changed any) any {
	if (revBlks == nil) {
		return alCons(changed, linM)
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		bu := nth(2, blk)
		bd := nth(3, blk)
		lout := xaBeA64RcsBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((bid + 1)),
			lblM,
			linM,
			csMask,
			callUseM,
		)
		nlin := ((lout & (536870911 ^ bd)) | bu)
		old := alGet(linM, bid)
		if ((!(old == nil)) && (old == nlin)) {
			return xaBeA64RcsLiveSweep(alTail(revBlks), lblM, linM, csMask, callUseM, changed)
		} else {
			return xaBeA64RcsLiveSweep(alTail(revBlks), lblM, alPut(linM, bid, nlin), csMask, callUseM, true)
		}
	}
}

// Solve exact 29-bit liveness for callee-saved remapping; returns nil if fixed point exceeds `iters`.
func xaBeA64RcsLiveSolve(revBlks any, lblM any, linM any, csMask any, callUseM any, iters any) any {
	if (iters <= 0) {
		return nil
	} else {
		r := xaBeA64RcsLiveSweep(revBlks, lblM, linM, csMask, callUseM, nil)
		if (!alTruthy(alHead(r))) {
			return alTail(r)
		} else {
			return xaBeA64RcsLiveSolve(revBlks, lblM, alTail(r), csMask, callUseM, alWrap((iters - 1)))
		}
	}
}

// Mark any callee-saved GPR unexpectedly live at function entry as non-remappable (`536870911`).
func xaBeA64RcsBanEntryLive(csList any, entryIn any, interf any) any {
	if (csList == nil) {
		return interf
	} else {
		cs := alHead(alHead(csList))
		return xaBeA64RcsBanEntryLive(
			alTail(csList),
			entryIn,
			func() any { if (!((entryIn & alWrap(alShl(1, cs))) == 0)) { return alPut(interf, cs, 536870911) }; return interf }(),
		)
	}
}

// Update 29-bit GPR interference masks for each candidate `cs` at one instruction (allowing clean `mov-rr` coalescing).
func xaBeA64RcsUpdInterf(csList any, ins any, defM any, useM any, live any, nlive any, interf any) any {
	if (csList == nil) {
		return interf
	} else {
		cs := alHead(alHead(csList))
		csb := alWrap(alShl(1, cs))
		coalP := (alEq(alHead(ins), alSym("mov-rr")) &&
			alEqual(nth(1, ins), cs) &&
			(!(alEqual(nth(2, ins), cs))) &&
			((live & xaBeA64PeepGbit(nth(2, ins))) == 0))
		addM := func() any {
			if alTruthy(coalP) {
				return (defM | live)
			} else if (!(((defM | (live | nlive)) & csb) == 0)) {
				return (defM | (useM | (live | nlive)))
			} else {
				return 0
			}
		}()
		return xaBeA64RcsUpdInterf(
			alTail(csList),
			ins,
			defM,
			useM,
			live,
			nlive,
			func() any {
				if (addM == 0) {
					return interf
				} else {
					cur := alGet(interf, cs)
					return alPut(interf, cs, (func() any { if (cur == nil) { return 0 }; return cur }() | addM))
				}
			}(),
		)
	}
}

// Walk one block's reversed instructions backward accumulating exact 29-bit GPR interference for `cs-list`.
func xaBeA64RcsInterfBlk(revInsns any, live any, csList any, callUseM any, interf any) any {
	if (revInsns == nil) {
		return interf
	} else {
		ins := alHead(revInsns)
		ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, callUseM)
		useM := (ud & 536870911)
		defM0 := alShr(ud, 29)
		defM := func() any { if alEq(alHead(ins), alSym("movk")) { return (defM0 | xaBeA64PeepGbit(nth(1, ins))) }; return defM0 }()
		nlive := ((live & (536870911 ^ defM0)) | useM)
		i1 := xaBeA64RcsUpdInterf(csList, ins, defM, useM, live, nlive, interf)
		return xaBeA64RcsInterfBlk(alTail(revInsns), nlive, csList, callUseM, i1)
	}
}

// Accumulate exact 29-bit GPR interference across all blocks in `rev-blks`.
func xaBeA64RcsInterfBlks(revBlks any, lblM any, linM any, csList any, csMask any, callUseM any, interf any) any {
	if (revBlks == nil) {
		return interf
	} else {
		blk := alHead(revBlks)
		bid := nth(0, blk)
		lout := xaBeA64RcsBlkLiveOut(
			nth(4, blk),
			nth(5, blk),
			nth(6, blk),
			alWrap((bid + 1)),
			lblM,
			linM,
			csMask,
			callUseM,
		)
		i1 := xaBeA64RcsInterfBlk(nth(1, blk), lout, csList, callUseM, interf)
		return xaBeA64RcsInterfBlks(alTail(revBlks), lblM, linM, csList, csMask, callUseM, i1)
	}
}

// Pick the first candidate caller-saved GPR whose bit is clear in interference mask `im`, or -1.
func xaBeA64RcsPickFree(im any, cands any) any {
	if (cands == nil) {
		return -1
	} else if ((im & alWrap(alShl(1, alHead(cands)))) == 0) {
		return alHead(cands)
	} else {
		return xaBeA64RcsPickFree(im, alTail(cands))
	}
}

// Greedily assign distinct free caller-saved GPRs from `x9..x15, x8..x0` to non-interfering callee-saved GPRs.
func xaBeA64RcsAssign(csList any, interf any, usedT any, remapM any, dropOffM any) any {
	if (csList == nil) {
		return alCons(remapM, dropOffM)
	} else {
		p := alHead(csList)
		cs := alHead(p)
		off := alTail(p)
		im0 := alGet(interf, cs)
		im := (func() any { if (im0 == nil) { return 0 }; return im0 }() | usedT)
		tReg := xaBeA64RcsPickFree(im, []any{9, 10, 11, 12, 13, 14, 15, 8, 7, 6, 5, 4, 3, 2, 1, 0})
		if (tReg < 0) {
			return xaBeA64RcsAssign(alTail(csList), interf, usedT, remapM, dropOffM)
		} else {
			return xaBeA64RcsAssign(
				alTail(csList),
				interf,
				(usedT | alWrap(alShl(1, tReg))),
				alPut(remapM, cs, tReg),
				alPut(dropOffM, off, cs),
			)
		}
	}
}

// Lookup remapped GPR id for `r` in `remap-m`, returning `r` unchanged when unmapped.
func xaBeA64RcsR(r any, remapM any) any {
	h := alGet(remapM, r)
	if (h == nil) {
		return r
	} else {
		return h
	}
}

// Substitute every GPR operand of `ins` according to `remap-m` (returns `'drop` on self-move `(mov-rr r r)`).
func xaBeA64RcsSubstIns(ins any, remapM any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("bl"), alSym("ret"), alSym("nop"), alSym("brk"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-sy"), alSym("isb"), alSym("yield"), alSym("clrex"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-elt"):
		return ins
	case alSym("mov-rr"):
		d := xaBeA64RcsR(nth(1, ins), remapM)
		s := xaBeA64RcsR(nth(2, ins), remapM)
		if (d == s) {
			return alSym("drop")
		} else {
			return []any{alSym("mov-rr"), d, s}
		}
	case alSym("blr"), alSym("br"):
		return []any{op, xaBeA64RcsR(nth(1, ins), remapM)}
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("cset"), alSym("adr-lbl"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"):
		return []any{op, xaBeA64RcsR(nth(1, ins), remapM), nth(2, ins)}
	case alSym("ccmp-i"):
		return []any{alSym("ccmp-i"), xaBeA64RcsR(nth(1, ins), remapM), nth(2, ins), nth(3, ins), nth(4, ins)}
	case alSym("movz"), alSym("movk"), alSym("movn"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("adr-lbl-add"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return []any{op, xaBeA64RcsR(nth(1, ins), remapM), nth(2, ins), nth(3, ins)}
	case alSym("adr-ldr-x"):
		return []any{alSym("adr-ldr-x"), xaBeA64RcsR(nth(1, ins), remapM), nth(2, ins)}
	case alSym("adr-str-x"):
		return []any{
			alSym("adr-str-x"),
			xaBeA64RcsR(nth(1, ins), remapM),
			xaBeA64RcsR(nth(2, ins), remapM),
			nth(3, ins),
		}
	case alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("tst-r"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return []any{op, xaBeA64RcsR(nth(1, ins), remapM), xaBeA64RcsR(nth(2, ins), remapM)}
	case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
		return []any{op, nth(1, ins), xaBeA64RcsR(nth(2, ins), remapM)}
	case alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("ror-i32"), alSym("ror-i64"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"):
		return []any{op, xaBeA64RcsR(nth(1, ins), remapM), xaBeA64RcsR(nth(2, ins), remapM), nth(3, ins)}
	case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"):
		return []any{op, nth(1, ins), xaBeA64RcsR(nth(2, ins), remapM), nth(3, ins)}
	case alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"):
		return []any{
			op,
			xaBeA64RcsR(nth(1, ins), remapM),
			xaBeA64RcsR(nth(2, ins), remapM),
			nth(3, ins),
			nth(4, ins),
		}
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-ext"), alSym("sub-ext"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("crc32cb"), alSym("crc32ch"), alSym("crc32cw"), alSym("crc32cx"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return []any{
			op,
			xaBeA64RcsR(nth(1, ins), remapM),
			xaBeA64RcsR(nth(2, ins), remapM),
			xaBeA64RcsR(nth(3, ins), remapM),
		}
	case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-off"), alSym("ldp-off"):
		return []any{
			op,
			xaBeA64RcsR(nth(1, ins), remapM),
			xaBeA64RcsR(nth(2, ins), remapM),
			xaBeA64RcsR(nth(3, ins), remapM),
			nth(4, ins),
		}
	case alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return []any{
			op,
			nth(1, ins),
			xaBeA64RcsR(nth(2, ins), remapM),
			xaBeA64RcsR(nth(3, ins), remapM),
			nth(4, ins),
		}
	case alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
		return []any{op, nth(1, ins), nth(2, ins), xaBeA64RcsR(nth(3, ins), remapM), nth(4, ins)}
	case alSym("v-dup-gpr"):
		return []any{alSym("v-dup-gpr"), nth(1, ins), nth(2, ins), xaBeA64RcsR(nth(3, ins), remapM)}
	case alSym("madd"), alSym("msub"):
		return []any{
			op,
			xaBeA64RcsR(nth(1, ins), remapM),
			xaBeA64RcsR(nth(2, ins), remapM),
			xaBeA64RcsR(nth(3, ins), remapM),
			xaBeA64RcsR(nth(4, ins), remapM),
		}
	default:
		return ins
	}
}

// Rewrite IR applying `remap-m`, dropping saves/restores in `drop-off-m`, and splitting mixed `stp-off`/`ldp-off` pairs.
func xaBeA64RcsRewrite(xs any, remapM any, dropOffM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("stur-x")) || alEq(op, alSym("ldur-x"))) &&
			alEqual(nth(2, ins), 29) &&
			alHas(dropOffM, nth(3, ins))) {
			return xaBeA64RcsRewrite(alTail(xs), remapM, dropOffM, acc)
		} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("ldp-off"))) && alEqual(nth(3, ins), 29)) {
			o1 := alWrap((nth(4, ins) * 8))
			o2 := alWrap((o1 + 8))
			h1 := alHas(dropOffM, o1)
			h2 := alHas(dropOffM, o2)
			sop := func() any { if alEq(op, alSym("stp-off")) { return alSym("stur-x") }; return alSym("ldur-x") }()
			if (alTruthy(h1) && alTruthy(h2)) {
				return xaBeA64RcsRewrite(alTail(xs), remapM, dropOffM, acc)
			} else if alTruthy(h1) {
				return xaBeA64RcsRewrite(
					alTail(xs),
					remapM,
					dropOffM,
					alCons(xaBeA64RcsSubstIns([]any{sop, nth(2, ins), 29, o2}, remapM), acc),
				)
			} else if alTruthy(h2) {
				return xaBeA64RcsRewrite(
					alTail(xs),
					remapM,
					dropOffM,
					alCons(xaBeA64RcsSubstIns([]any{sop, nth(1, ins), 29, o1}, remapM), acc),
				)
			} else {
				return xaBeA64RcsRewrite(alTail(xs), remapM, dropOffM, alCons(xaBeA64RcsSubstIns(ins, remapM), acc))
			}
		} else {
			rw := xaBeA64RcsSubstIns(ins, remapM)
			return xaBeA64RcsRewrite(
				alTail(xs),
				remapM,
				dropOffM,
				func() any { if alEq(rw, alSym("drop")) { return acc }; return alCons(rw, acc) }(),
			)
		}
	}
}

// Return true if `ins` touches `x29`, `x30`, or `sp` (31 in a stack-pointer slot, allowing `xzr` in value slots).
func xaBeA64RcsUsesFpSpLrP(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("lbl"), alSym("b"), alSym("b-far"), alSym("bcond"), alSym("bcond-far"), alSym("bl"), alSym("ret"), alSym("nop"), alSym("brk"), alSym("dmb-oshld"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-ish"), alSym("dsb-ish"), alSym("dsb-sy"), alSym("isb"), alSym("yield"), alSym("clrex"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-fcvtl-h"), alSym("v-fcvtl2-h"), alSym("v-fcvtn-h"), alSym("v-fcvtn2-h"), alSym("cnt-8b"), alSym("addv-8b"), alSym("v-mov"), alSym("v-fcvtl"), alSym("v-fcvtl2"), alSym("v-sxtl"), alSym("v-addp-d"), alSym("v-faddp-d"), alSym("v-dup-s"), alSym("v-dup-d"), alSym("v-movi0"), alSym("fmov-di"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-rev32"), alSym("v-sha1c"), alSym("v-sha1p"), alSym("v-sha1m"), alSym("v-sha1su0"), alSym("v-sha1h"), alSym("v-sha1su1"), alSym("v-sha256h"), alSym("v-sha256h2"), alSym("v-sha256su0"), alSym("v-sha256su1"), alSym("v-smull-h8"), alSym("v-smull2-h8"), alSym("v-smull-s4"), alSym("v-smull2-s4"), alSym("v-addp-s4"), alSym("v-saddlp-s4"), alSym("v-sdot-s4"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-elt"):
		return nil
	case alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"):
		return ((nth(1, ins) >= 29) || (nth(2, ins) >= 29))
	case alSym("add-ext"), alSym("sub-ext"):
		return ((nth(1, ins) >= 29) || (nth(2, ins) >= 29) || (nth(3, ins) == 29) || (nth(3, ins) == 30))
	case alSym("cmp-sp"), alSym("stp-pre"), alSym("ldp-post"):
		return true
	case alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("ldar-x"), alSym("stlr-x"), alSym("ldar-w"), alSym("stlr-w"), alSym("ldar-h"), alSym("stlr-h"), alSym("ldar-b"), alSym("stlr-b"), alSym("ldaxr-x"), alSym("ldaxr-w"), alSym("ldaxr-h"), alSym("ldaxr-b"):
		return ((nth(1, ins) == 29) || (nth(1, ins) == 30) || (nth(2, ins) >= 29))
	case alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"):
		return (nth(2, ins) >= 29)
	case alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"):
		return ((nth(1, ins) == 29) || (nth(1, ins) == 30) || (nth(2, ins) >= 29) || (nth(3, ins) >= 29))
	case alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
		return ((nth(2, ins) >= 29) || (nth(3, ins) >= 29))
	case alSym("stp-off"), alSym("ldp-off"), alSym("casal-x"), alSym("casal-w"), alSym("casal-h"), alSym("casal-b"), alSym("ldaddal-x"), alSym("ldaddal-w"), alSym("ldaddal-h"), alSym("ldaddal-b"), alSym("swpal-x"), alSym("swpal-w"), alSym("swpal-h"), alSym("swpal-b"), alSym("ldsetal-x"), alSym("ldsetal-w"), alSym("ldclral-x"), alSym("ldclral-w"):
		return ((nth(1, ins) == 29) ||
			(nth(1, ins) == 30) ||
			(nth(2, ins) == 29) ||
			(nth(2, ins) == 30) ||
			(nth(3, ins) >= 29))
	case alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
		return (nth(3, ins) >= 29)
	case alSym("movz"), alSym("movk"), alSym("movn"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"), alSym("cset"), alSym("cbz"), alSym("cbnz"), alSym("cbz-far"), alSym("cbnz-far"), alSym("tbz"), alSym("tbnz"), alSym("tbz-far"), alSym("tbnz-far"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("br"), alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"), alSym("v-umov-b"), alSym("v-umov-h"), alSym("v-umov-s"), alSym("v-umov-d"), alSym("v-smov-b"), alSym("v-smov-h"), alSym("v-smov-s"):
		return ((nth(1, ins) == 29) || (nth(1, ins) == 30))
	case alSym("blr"):
		return true
	case alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("adr-str-x"):
		return ((nth(1, ins) == 29) || (nth(1, ins) == 30) || (nth(2, ins) == 29) || (nth(2, ins) == 30))
	case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
		return ((nth(2, ins) == 29) || (nth(2, ins) == 30))
	case alSym("v-dup-gpr"):
		return ((nth(3, ins) == 29) || (nth(3, ins) == 30))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("sdiv"), alSym("udiv"), alSym("udiv32"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("stlxr-x"), alSym("stlxr-w"), alSym("stlxr-h"), alSym("stlxr-b"):
		return ((nth(1, ins) == 29) ||
			(nth(1, ins) == 30) ||
			(nth(2, ins) == 29) ||
			(nth(2, ins) == 30) ||
			(nth(3, ins) == 29) ||
			(nth(3, ins) == 30))
	case alSym("madd"), alSym("msub"):
		return ((nth(1, ins) == 29) ||
			(nth(1, ins) == 30) ||
			(nth(2, ins) == 29) ||
			(nth(2, ins) == 30) ||
			(nth(3, ins) == 29) ||
			(nth(3, ins) == 30) ||
			(nth(4, ins) == 29) ||
			(nth(4, ins) == 30))
	default:
		return true
	}
}

// Advance past optional canonical `sub sp` instructions `(sub-i|sub-i12 31 31 _)` right after `(mov-rr 29 31)`.
func xaBeA64RcsSkipSubsp(xs any) any {
	if (pairp(xs) &&
		alEq(alHead(alHead(xs)), alSym("sub-i12")) &&
		alEqual(nth(1, alHead(xs)), 31) &&
		alEqual(nth(2, alHead(xs)), 31)) {
		r1 := alTail(xs)
		if (pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("sub-i")) &&
			alEqual(nth(1, alHead(r1)), 31) &&
			alEqual(nth(2, alHead(r1)), 31)) {
			return alTail(r1)
		} else {
			return r1
		}
	} else if (pairp(xs) &&
		alEq(alHead(alHead(xs)), alSym("sub-i")) &&
		alEqual(nth(1, alHead(xs)), 31) &&
		alEqual(nth(2, alHead(xs)), 31)) {
		return alTail(xs)
	} else {
		return xs
	}
}

// Check whether an uncounted leaf IR list uses `x29`/`x30`/`sp` ONLY in canonical prologue/epilogue and entry stack guard.
func xaBeA64RcsCanStripFrameP(xs any, seenPro any) any {
	if (xs == nil) {
		return seenPro
	} else {
		ins := alHead(xs)
		if ((!alTruthy(seenPro)) && alTruthy(xaBeA64Tier2InP(xs))) {
			return nil
		} else if alEqual(ins, []any{alSym("cmp-sp"), 31, 16}) {
			return xaBeA64RcsCanStripFrameP(alTail(xs), seenPro)
		} else if ((!alTruthy(seenPro)) &&
			alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("mov-rr"), 29, 31})) {
			afterSp := xaBeA64RcsSkipSubsp(alTail(alTail(xs)))
			if (pairp(afterSp) && alEqual(alHead(afterSp), []any{alSym("stur-x"), 31, 29, -8})) {
				return xaBeA64RcsCanStripFrameP(alTail(afterSp), true)
			} else {
				return nil
			}
		} else if (alTruthy(seenPro) &&
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			return xaBeA64RcsCanStripFrameP(alTail(alTail(xs)), true)
		} else if alEq(alHead(ins), alSym("bl")) {
			if (alTruthy(xaBeA64PeepNoreturnTrapP(nth(1, ins))) &&
				pairp(alTail(xs)) &&
				alEq(alHead(alHead(alTail(xs))), alSym("brk"))) {
				return xaBeA64RcsCanStripFrameP(alTail(xs), seenPro)
			} else {
				return nil
			}
		} else if alTruthy(xaBeA64RcsUsesFpSpLrP(ins)) {
			return nil
		} else {
			return xaBeA64RcsCanStripFrameP(alTail(xs), seenPro)
		}
	}
}

// Strip canonical uncounted prologue/epilogues, adding minimal `(stp-pre 29 30 31 -2) (mov-rr 29 31)` before any cold trap `bl`.
func xaBeA64RcsStripFrame(xs any, seenPro any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if ((!alTruthy(seenPro)) &&
			alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("mov-rr"), 29, 31})) {
			afterSp := xaBeA64RcsSkipSubsp(alTail(alTail(xs)))
			return xaBeA64RcsStripFrame(alTail(afterSp), true, acc)
		} else if (alTruthy(seenPro) &&
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			return xaBeA64RcsStripFrame(alTail(alTail(xs)), true, acc)
		} else if alEq(alHead(ins), alSym("bl")) {
			return xaBeA64RcsStripFrame(
				alTail(xs),
				seenPro,
				alCons(ins, alCons([]any{alSym("mov-rr"), 29, 31}, alCons([]any{alSym("stp-pre"), 29, 30, 31, -2}, acc))),
			)
		} else {
			return xaBeA64RcsStripFrame(alTail(xs), seenPro, alCons(ins, acc))
		}
	}
}

// True when `lbl` is a known noreturn runtime error/trap target that never returns to clobber `[x28 + 512..]`.
// local
func xaBeA64TcOvfNoreturnP(lbl any) any {
	return (stringp(lbl) &&
		(!(alEqual(lbl, "rt_err_i64_msg"))) &&
		(((alLen(lbl) > 7) && alEqual(alSub(lbl, 0, 7), "rt_err_")) ||
			alEqual(lbl, "rt_prim_oob") ||
			alEqual(lbl, "rt_prim_oob_val") ||
			alEqual(lbl, "rt_div_zero") ||
			alEqual(lbl, "rt_fx_ovf") ||
			alEqual(lbl, "rt_sb_cap_err") ||
			alEqual(lbl, "rt_sb_stack_err") ||
			alEqual(lbl, "rt_sandbox_fuel_err") ||
			alEqual(lbl, "rt_gc_oom") ||
			alEqual(lbl, "rt_fatal_str") ||
			alEqual(lbl, "rt_b_error")))
}

// True when `ins` touches `x28` (reg 28) outside safe `[x28 + off]` loads, `[x28 + off<512]` stores, or noreturn `bl`.
// local
func xaBeA64TcOvfBadX28P(op any, ins any) any {
	if alEq(op, alSym("bl")) {
		return nil
	} else if alEq(op, alSym("ldr-x")) {
		return alEqual(nth(1, ins), 28)
	} else if alEq(op, alSym("str-x")) {
		return (alEqual(nth(1, ins), 28) || (alEqual(nth(2, ins), 28) && (nth(3, ins) >= 512)))
	} else {
		ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, nil)
		u := (ud & 536870911)
		d := alShr(ud, 29)
		return ((!((u & 268435456) == 0)) || (!((d & 268435456) == 0)))
	}
}

// Build local CFG adjacency map `lbl -> succ-lbls` for AArch64 IR acyclicity checking.
// local
func xaBeA64TcOvfCfgBuild(xs any, curLbl any, defs any, succsM any) any {
	if (xs == nil) {
		return succsM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"):
			nlbl := nth(1, ins)
			sm1 := func() any { if (curLbl == nil) { return succsM }; return alPut(succsM, curLbl, alCons(nlbl, alGet(succsM, curLbl))) }()
			return xaBeA64TcOvfCfgBuild(r1, nlbl, defs, sm1)
		case alSym("b"), alSym("b-far"):
			tgt := nth(1, ins)
			sm1 := func() any { if ((!(curLbl == nil)) && alHas(defs, tgt)) { return alPut(succsM, curLbl, alCons(tgt, alGet(succsM, curLbl))) }; return succsM }()
			return xaBeA64TcOvfCfgBuild(r1, nil, defs, sm1)
		case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"):
			tgt := func() any {
				if (alEq(op, alSym("tbz")) ||
					alEq(op, alSym("tbz-far")) ||
					alEq(op, alSym("tbnz")) ||
					alEq(op, alSym("tbnz-far"))) {
					return nth(3, ins)
				} else {
					return nth(2, ins)
				}
			}()
			sm1 := func() any { if ((!(curLbl == nil)) && alHas(defs, tgt)) { return alPut(succsM, curLbl, alCons(tgt, alGet(succsM, curLbl))) }; return succsM }()
			return xaBeA64TcOvfCfgBuild(r1, curLbl, defs, sm1)
		case alSym("ret"), alSym("brk"), alSym("bl"):
			return xaBeA64TcOvfCfgBuild(r1, nil, defs, succsM)
		default:
			return xaBeA64TcOvfCfgBuild(r1, curLbl, defs, succsM)
		}
	}
}

// Whole-function fail-closed safety scan for AArch64 acyclic call-free direct-TC overflow-arg reads.
// local
func xaBeA64TcOvfScan(xs any, defs any, refLbls any, wrCnt any, badSlot any, hasOvf any) any {
	if (xs == nil) {
		if alTruthy(hasOvf) {
			return []any{defs, refLbls, wrCnt, badSlot}
		} else {
			return nil
		}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("blr")) || alEq(op, alSym("br")) || alEq(op, alSym("svc"))) {
			return nil
		} else if (alEq(op, alSym("bl")) && (!(alTruthy(xaBeA64TcOvfNoreturnP(nth(1, ins)))))) {
			return nil
		} else if alTruthy(xaBeA64TcOvfBadX28P(op, ins)) {
			return nil
		} else if alEq(op, alSym("lbl")) {
			return xaBeA64TcOvfScan(r1, alPut(defs, nth(1, ins), true), refLbls, wrCnt, badSlot, hasOvf)
		} else if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
			tgt := nth(1, ins)
			if ((!stringp(tgt)) ||
				alTruthy(xaBeA64TcOvfNoreturnP(tgt)) ||
				((alLen(tgt) > 0) && alEqual(alSub(tgt, 0, 1), "."))) {
				return xaBeA64TcOvfScan(r1, defs, alPut(refLbls, tgt, true), wrCnt, badSlot, hasOvf)
			} else {
				return nil
			}
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbnz-far"))) {
			tgt := func() any {
				if (alEq(op, alSym("tbz")) ||
					alEq(op, alSym("tbz-far")) ||
					alEq(op, alSym("tbnz")) ||
					alEq(op, alSym("tbnz-far"))) {
					return nth(3, ins)
				} else {
					return nth(2, ins)
				}
			}()
			return xaBeA64TcOvfScan(r1, defs, alPut(refLbls, tgt, true), wrCnt, badSlot, hasOvf)
		} else if (alEq(op, alSym("ldr-x")) && alEqual(nth(2, ins), 28) && (nth(3, ins) >= 512)) {
			return xaBeA64TcOvfScan(r1, defs, refLbls, wrCnt, badSlot, true)
		} else if (alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) ||
			alEqual(ins, []any{alSym("mov-rr"), 29, 31}) ||
			alEqual(ins, []any{alSym("mov-rr"), 31, 29}) ||
			alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) ||
			alEqual(ins, []any{alSym("cmp-sp"), 31, 16}) ||
			((alEq(op, alSym("sub-i")) || alEq(op, alSym("sub-i12"))) &&
				alEqual(nth(1, ins), 31) &&
				alEqual(nth(2, ins), 31))) {
			return xaBeA64TcOvfScan(r1, defs, refLbls, wrCnt, badSlot, hasOvf)
		} else if ((alEq(op, alSym("stp-off")) || alEq(op, alSym("ldp-off"))) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0)) {
			d0 := alWrap((nth(4, ins) * 8))
			bs1 := alPut(alPut(badSlot, d0, true), alWrap((d0 + 8)), true)
			return xaBeA64TcOvfScan(r1, defs, refLbls, wrCnt, bs1, hasOvf)
		} else if (alEq(op, alSym("stur-x")) && alEqual(nth(2, ins), 29) && (nth(3, ins) < 0)) {
			disp := nth(3, ins)
			if (alEqual(nth(1, ins), 29) || (!((disp & 7) == 0))) {
				return nil
			} else {
				prev := alGet(wrCnt, disp)
				return xaBeA64TcOvfScan(
					r1,
					defs,
					refLbls,
					alPut(wrCnt, disp, func() any { if (prev == nil) { return 1 }; return alWrap((prev + 1)) }()),
					badSlot,
					hasOvf,
				)
			}
		} else if (alEq(op, alSym("ldur-x")) && alEqual(nth(2, ins), 29) && (nth(3, ins) < 0)) {
			if (alEqual(nth(1, ins), 29) || (!((nth(3, ins) & 7) == 0))) {
				return nil
			} else {
				return xaBeA64TcOvfScan(r1, defs, refLbls, wrCnt, badSlot, hasOvf)
			}
		} else if (alEq(op, alSym("sub-i")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) > 256) &&
			(nth(3, ins) <= 4095) &&
			((nth(3, ins) & 7) == 0) &&
			(!(alEqual(nth(1, ins), 29))) &&
			pairp(r1)) {
			areg := nth(1, ins)
			disp := alWrap((0 - nth(3, ins)))
			nx := alHead(r1)
			nop := alHead(nx)
			if (alEq(nop, alSym("str-x")) &&
				alEqual(areg, 17) &&
				alEqual(nth(2, nx), 17) &&
				alEqual(nth(3, nx), 0) &&
				(!(alEqual(nth(1, nx), 17))) &&
				(!(alEqual(nth(1, nx), 29))) &&
				(!(alEqual(nth(1, nx), 28)))) {
				prev := alGet(wrCnt, disp)
				return xaBeA64TcOvfScan(
					alTail(r1),
					defs,
					refLbls,
					alPut(wrCnt, disp, func() any { if (prev == nil) { return 1 }; return alWrap((prev + 1)) }()),
					badSlot,
					hasOvf,
				)
			} else if (alEq(nop, alSym("ldr-x")) &&
				alEqual(nth(2, nx), areg) &&
				alEqual(nth(3, nx), 0) &&
				(alEqual(areg, 17) || alEqual(areg, nth(1, nx))) &&
				(!(alEqual(nth(1, nx), 29))) &&
				(!(alEqual(nth(1, nx), 28)))) {
				return xaBeA64TcOvfScan(alTail(r1), defs, refLbls, wrCnt, badSlot, hasOvf)
			} else {
				return nil
			}
		} else if alTruthy(xaBeA64RcsUsesFpSpLrP(ins)) {
			return nil
		} else {
			return xaBeA64TcOvfScan(r1, defs, refLbls, wrCnt, badSlot, hasOvf)
		}
	}
}

// Walk the straight-line entry dominator prefix to map single-write `[x29+disp]` overflow spill slots to `[x28+off]`.
// local
func xaBeA64TcOvfFindSlots(xs any, refLbls any, wrCnt any, badSlot any, regM any, slotM any) any {
	if (xs == nil) {
		return slotM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk"))) {
			return slotM
		} else if (alEq(op, alSym("lbl")) && alHas(refLbls, nth(1, ins))) {
			return slotM
		} else if (alEq(op, alSym("ldr-x")) && alEqual(nth(2, ins), 28) && (nth(3, ins) >= 512)) {
			return xaBeA64TcOvfFindSlots(r1, refLbls, wrCnt, badSlot, alPut(regM, nth(1, ins), nth(3, ins)), slotM)
		} else if (alEq(op, alSym("ldur-x")) && alEqual(nth(2, ins), 29) && alHas(slotM, nth(3, ins))) {
			return xaBeA64TcOvfFindSlots(
				r1,
				refLbls,
				wrCnt,
				badSlot,
				alPut(regM, nth(1, ins), alGet(slotM, nth(3, ins))),
				slotM,
			)
		} else if alEq(op, alSym("mov-rr")) {
			dst := nth(1, ins)
			src := nth(2, ins)
			rm1 := func() any { if alHas(regM, src) { return alPut(regM, dst, alGet(regM, src)) }; return alDel(regM, dst) }()
			return xaBeA64TcOvfFindSlots(r1, refLbls, wrCnt, badSlot, rm1, slotM)
		} else if (alEq(op, alSym("stur-x")) && alEqual(nth(2, ins), 29) && (nth(3, ins) < 0)) {
			disp := nth(3, ins)
			src := nth(1, ins)
			sm1 := func() any { if ((!(alHas(badSlot, disp))) && alEqual(alGet(wrCnt, disp), 1) && alHas(regM, src)) { return alPut(slotM, disp, alGet(regM, src)) }; return slotM }()
			return xaBeA64TcOvfFindSlots(r1, refLbls, wrCnt, badSlot, regM, sm1)
		} else if (alEq(op, alSym("sub-i")) &&
			alEqual(nth(1, ins), 17) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) > 256) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("str-x")) &&
			alEqual(nth(2, alHead(r1)), 17) &&
			alEqual(nth(3, alHead(r1)), 0)) {
			disp := alWrap((0 - nth(3, ins)))
			src := nth(1, alHead(r1))
			sm1 := func() any { if ((!(alHas(badSlot, disp))) && alEqual(alGet(wrCnt, disp), 1) && alHas(regM, src)) { return alPut(slotM, disp, alGet(regM, src)) }; return slotM }()
			return xaBeA64TcOvfFindSlots(alTail(r1), refLbls, wrCnt, badSlot, alDel(regM, 17), sm1)
		} else {
			ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, nil)
			d := alShr(ud, 29)
			if (d == 0) {
				return xaBeA64TcOvfFindSlots(r1, refLbls, wrCnt, badSlot, regM, slotM)
			} else {
				rm1 := func() any {
					if (numberp(nth(1, ins)) &&
						(nth(1, ins) >= 0) &&
						(nth(1, ins) <= 30) &&
						(d == alWrap(alShl(1, nth(1, ins))))) {
						return alDel(regM, nth(1, ins))
					} else {
						return map[any]any{}
					}
				}()
				return xaBeA64TcOvfFindSlots(r1, refLbls, wrCnt, badSlot, rm1, slotM)
			}
		}
	}
}

// True when scratch `x16` is overwritten or dead before any read in `xs` (straight-line check).
// local
func xaBeA64X16DeadAtP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if (alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far"))) {
			return true
		} else if (alEq(op, alSym("ldr-x")) && alEqual(nth(1, ins), 16) && (!(alEqual(nth(2, ins), 16)))) {
			return true
		} else if (alEq(op, alSym("str-x")) && alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 28)) {
			return xaBeA64X16DeadAtP(alTail(xs))
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbz-far")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("cbnz-far")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbz-far")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("tbnz-far")) ||
			alEq(op, alSym("bl"))) {
			return nil
		} else {
			ud := xaBeA64PeepLiveUd(ins, 469766143, 469762049, nil)
			u := (ud & 536870911)
			d := alShr(ud, 29)
			if (!((u & 65536) == 0)) {
				return nil
			} else if (!((d & 65536) == 0)) {
				return true
			} else {
				return xaBeA64X16DeadAtP(alTail(xs))
			}
		}
	}
}

// Drop single-write `[x28+512..] -> [x29+disp]` entry copies and rewrite every `[x29+disp]` read directly to `ldr-x rd, [x28, #off]`.
// local
func xaBeA64TcOvfRewrite(xs any, slotM any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		r1 := alTail(xs)
		if (alEq(op, alSym("ldr-x")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), 28) &&
			(nth(3, ins) >= 512) &&
			pairp(r1) &&
			alTruthy(func() any {
				n1 := alHead(r1)
				return (alEq(alHead(n1), alSym("stur-x")) &&
					alEqual(nth(1, n1), 16) &&
					alEqual(nth(2, n1), 29) &&
					alHas(slotM, nth(3, n1)))
			}()) &&
			alTruthy(xaBeA64X16DeadAtP(alTail(r1)))) {
			return xaBeA64TcOvfRewrite(alTail(r1), slotM, acc)
		} else if (alEq(op, alSym("ldr-x")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), 28) &&
			(nth(3, ins) >= 512) &&
			pairp(r1) &&
			pairp(alTail(r1)) &&
			alTruthy(func() any {
				n1 := alHead(r1)
				n2 := alHead(alTail(r1))
				return (alEq(alHead(n1), alSym("sub-i")) &&
					alEqual(nth(1, n1), 17) &&
					alEqual(nth(2, n1), 29) &&
					alHas(slotM, alWrap((0 - nth(3, n1)))) &&
					alEq(alHead(n2), alSym("str-x")) &&
					alEqual(nth(1, n2), 16) &&
					alEqual(nth(2, n2), 17) &&
					alEqual(nth(3, n2), 0))
			}()) &&
			alTruthy(xaBeA64X16DeadAtP(alTail(alTail(r1))))) {
			return xaBeA64TcOvfRewrite(alTail(alTail(r1)), slotM, acc)
		} else if (alEq(op, alSym("stur-x")) && alEqual(nth(2, ins), 29) && alHas(slotM, nth(3, ins))) {
			return xaBeA64TcOvfRewrite(r1, slotM, acc)
		} else if (alEq(op, alSym("sub-i")) &&
			alEqual(nth(1, ins), 17) &&
			alEqual(nth(2, ins), 29) &&
			alHas(slotM, alWrap((0 - nth(3, ins)))) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("str-x")) &&
			alEqual(nth(2, alHead(r1)), 17) &&
			alEqual(nth(3, alHead(r1)), 0)) {
			return xaBeA64TcOvfRewrite(alTail(r1), slotM, acc)
		} else if (alEq(op, alSym("ldur-x")) && alEqual(nth(2, ins), 29) && alHas(slotM, nth(3, ins))) {
			return xaBeA64TcOvfRewrite(
				r1,
				slotM,
				alCons([]any{alSym("ldr-x"), nth(1, ins), 28, alGet(slotM, nth(3, ins))}, acc),
			)
		} else if (alEq(op, alSym("sub-i")) &&
			alEqual(nth(2, ins), 29) &&
			alHas(slotM, alWrap((0 - nth(3, ins)))) &&
			pairp(r1) &&
			alEq(alHead(alHead(r1)), alSym("ldr-x")) &&
			alEqual(nth(2, alHead(r1)), nth(1, ins)) &&
			alEqual(nth(3, alHead(r1)), 0)) {
			return xaBeA64TcOvfRewrite(
				alTail(r1),
				slotM,
				alCons([]any{alSym("ldr-x"), nth(1, alHead(r1)), 28, alGet(slotM, alWrap((0 - nth(3, ins))))}, acc),
			)
		} else {
			return xaBeA64TcOvfRewrite(r1, slotM, alCons(ins, acc))
		}
	}
}

// Eliminate eager `[x28+512..] -> [x29-k]` prologue copies in acyclic call-free uncounted AArch64 leaves.
func xaBeA64TcOvfLeafFwd(ir any) any {
	if (ir == nil) {
		return ir
	} else {
		sc := xaBeA64TcOvfScan(ir, map[any]any{}, map[any]any{}, map[any]any{}, map[any]any{}, nil)
		if (sc == nil) {
			return ir
		} else {
			defs := nth(0, sc)
			succsM := xaBeA64TcOvfCfgBuild(ir, nil, defs, map[any]any{})
			if (!(alTruthy(xaBeX64TcOvfAcyclicP(mapKeys(defs), map[any]any{}, succsM)))) {
				return ir
			} else {
				slotM := xaBeA64TcOvfFindSlots(ir, nth(1, sc), nth(2, sc), nth(3, sc), map[any]any{}, map[any]any{})
				if (alLen(slotM) == 0) {
					return ir
				} else {
					return xaBeA64TcOvfRewrite(ir, slotM, nil)
				}
			}
		}
	}
}

// True when AArch64 IR `xs` has no `[x28+224]` loads or non-xzr stores, so `sv-nomv` stripping is 100% safe.
// local
func xaBeA64SvNomvSafeP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((alEq(op, alSym("ldr-x")) || alEq(op, alSym("ldur-x"))) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224)) {
			return nil
		} else if ((alEq(op, alSym("ldp-off")) || alEq(op, alSym("stp-off"))) &&
			alEqual(nth(3, ins), 28) &&
			(alEqual(nth(4, ins), 27) || alEqual(nth(4, ins), 28))) {
			return nil
		} else if ((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) &&
			alEqual(nth(2, ins), 28) &&
			alEqual(nth(3, ins), 224) &&
			(!(alEqual(nth(1, ins), 31)))) {
			return nil
		} else {
			return xaBeA64SvNomvSafeP(alTail(xs))
		}
	}
}

// Drop `(str-x 31 28 224)` clears from a verified `"sv-nomv"` AArch64 function.
// local
func xaBeA64SvNomvDrop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{alSym("str-x"), 31, 28, 224}) {
		return xaBeA64SvNomvDrop(alTail(xs), acc)
	} else {
		return xaBeA64SvNomvDrop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Fail-closed elision of `(str-x 31 28 224)` on AArch64 functions tagged `"sv-nomv"` or `"sv-nomv-a64"`.
func xaBeA64StripSvNomv(ir any, airFn any) any {
	attrs := xaAirFnAttrs(airFn)
	if (pairp(ir) &&
		(alTruthy(xaAirVHasAttrP(attrs, "sv-nomv")) || alTruthy(xaAirVHasAttrP(attrs, "sv-nomv-a64"))) &&
		alTruthy(xaBeA64SvNomvSafeP(ir))) {
		return xaBeA64SvNomvDrop(ir, nil)
	} else {
		return ir
	}
}

// True when `fn` omits return `mv_count = 0` clears (`raw-mv`, `sv-nomv`, or `sv-nomv-a64`), so it must not enter `sv-m`.
func xaAirFnNoSvClearP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	return alOr(
		xaAirIntFnRawMvP(fn),
		func() any {
			return alOr(
				xaAirVHasAttrP(attrs, "sv-nomv"),
				func() any {
					return xaAirVHasAttrP(attrs, "sv-nomv-a64")
				},
			)
		},
	)
}

// True when x86-64 IR `xs` has no `gs:[224]` reads/writes, `h.catch.enter`, or raw TC-base loads.
// local
func xaBeX64SvNomvSafeP(xs any) any {
	if (xs == nil) {
		return true
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if ((op == 70) && ((nth(2, ins) == 224) || (nth(2, ins) == 0))) {
			return nil
		} else if ((op == 71) && ((nth(1, ins) == 224) || (nth(1, ins) == 208))) {
			return nil
		} else {
			return xaBeX64SvNomvSafeP(alTail(xs))
		}
	}
}

// Drop `(150 224 0)` clears from a verified `"sv-nomv"` x86-64 function.
// local
func xaBeX64SvNomvDrop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(xs), []any{150, 224, 0}) {
		return xaBeX64SvNomvDrop(alTail(xs), acc)
	} else {
		return xaBeX64SvNomvDrop(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Fail-closed elision of `(150 224 0)` on x86-64 functions tagged `"sv-nomv"`.
func xaBeX64StripSvNomv(ir any, airFn any) any {
	if (pairp(ir) &&
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(airFn), "sv-nomv")) &&
		alTruthy(xaBeX64SvNomvSafeP(ir))) {
		return xaBeX64SvNomvDrop(ir, nil)
	} else {
		return ir
	}
}

// Mark every `'imm-sym` operand inside `ops` (recursing into `blk-ref`/`sw-arm`) as escaped in `bad-m`.
// local
func xaAirIpaSvnmEscOps(ops any, badM any) any {
	if (ops == nil) {
		return badM
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return alHead(op) }; return nil }()
		if alEq(tag, alSym("imm-sym")) {
			return xaAirIpaSvnmEscOps(alTail(ops), alPut(badM, alStr(nth(1, op)), true))
		} else if alEq(tag, alSym("blk-ref")) {
			return xaAirIpaSvnmEscOps(xaAppendFast(nth(2, op), alTail(ops)), badM)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaAirIpaSvnmEscOps(alCons(nth(2, op), alTail(ops)), badM)
		} else {
			return xaAirIpaSvnmEscOps(alTail(ops), badM)
		}
	}
}

// True when `blks[i..n)` contains zero `h.catch.enter` ops and only single-value `ret` / direct `tailcall` exits.
// local
func xaAirIpaSvnmBodyOkP(blks any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else {
		blk := alVecRef(blks, i)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		if (!(alTruthy(xaAirIpaSvnmInstsOkP(insts, 0, alLen(insts))))) {
			return nil
		} else {
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if (alEqual(top, "tailcall.clo") || alEqual(top, "tailcall.rt") || alEqual(top, "h.catch-ret")) {
				return nil
			} else if (alEqual(top, "ret") && (xaListLen(xaAirTermArgs(tm)) > 1)) {
				return nil
			} else {
				return xaAirIpaSvnmBodyOkP(blks, alWrap((i + 1)), n)
			}
		}
	}
}

// True when `insts[i..n)` contains no `h.catch.enter` instruction.
// local
func xaAirIpaSvnmInstsOkP(insts any, i int64, n int64) any {
	if (i >= n) {
		return true
	} else if alEqual(alStr(xaAirInstOp(alVecRef(insts, i))), "h.catch.enter") {
		return nil
	} else {
		return xaAirIpaSvnmInstsOkP(insts, alWrap((i + 1)), n)
	}
}

// True when `fn` is a strictly module-private single-value candidate for `"sv-nomv"` elision.
// local
func xaAirIpaSvnmCandP(fn any) any {
	attrs := xaAirFnAttrs(fn)
	blks := xaAirFnBlocks(fn)
	return alAnd(
		alOr(
			xaAirVHasAttrP(attrs, "mod-local"),
			func() any {
				return (!(xaAirVGetAttr(attrs, "ipa-owner") == nil))
			},
		),
		func() any {
			return alAnd(
				(!(alTruthy(xaAirVHasAttrP(attrs, "entry")))),
				func() any {
					return alAnd(
						(!(alTruthy(xaAirVHasAttrP(attrs, "ffi-export")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaAirVHasAttrP(attrs, "no-tc")))),
								func() any {
									return alAnd(
										(!(alTruthy(xaAirVHasAttrP(attrs, "raw-mv")))),
										func() any {
											return alAnd(
												(!(alTruthy(xaAirVHasAttrP(attrs, "var-results")))),
												func() any {
													return alAnd(
														(!(alTruthy(xaAirVHasAttrP(attrs, "isr")))),
														func() any {
															return alAnd(
																(!(alTruthy(xaAirVHasAttrP(attrs, "noguard")))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xaAirVHasAttrP(attrs, "sv-nomv")))),
																		func() any {
																			return alAnd(
																				(!(alTruthy(xaAirVHasAttrP(attrs, "sv-nomv-a64")))),
																				func() any {
																					return alAnd(
																						(xaListLen(xaAirFnRets(fn)) <= 1),
																						func() any {
																							return xaAirIpaSvnmBodyOkP(blks, 0, alLen(blks))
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
}

// Scan instructions of one block for direct calls, MV call sites, and non-callee symbol escapes.
// local
func xaAirIpaSvnmScanInsts(insts any, i int64, n int64, cnm any, badM any, allC any) any {
	if (i >= n) {
		return alCons(badM, allC)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		attrs := xaAirInstAttrs(ins)
		if ((alEqual(op, "call") || alEqual(op, "call.u")) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			tgt := alStr(xaAirVOpArg1(alHead(args)))
			mvP := alOr(
				(xaListLen(xaAirInstDsts(ins)) > 1),
				func() any {
					return alOr(xaAirVHasAttrP(attrs, "ret-guard"), func() any { return xaAirVHasAttrP(attrs, "abi") })
				},
			)
			bm1 := xaAirIpaSvnmEscOps(
				alTail(args),
				func() any { if alTruthy(mvP) { return alPut(badM, tgt, true) }; return badM }(),
			)
			ac1 := alPut(allC, tgt, alCons(cnm, alGet(allC, tgt)))
			return xaAirIpaSvnmScanInsts(insts, alWrap((i + 1)), n, cnm, bm1, ac1)
		} else {
			return xaAirIpaSvnmScanInsts(insts, alWrap((i + 1)), n, cnm, xaAirIpaSvnmEscOps(args, badM), allC)
		}
	}
}

// Scan all blocks of `caller` recording escapes/MV sites in `bad-m`, all callers in `all-c`, and tail-callers in `tc-c`.
// local
func xaAirIpaSvnmScanBlks(blks any, i int64, n int64, cnm any, badM any, allC any, tcC any) any {
	if (i >= n) {
		return []any{badM, allC, tcC}
	} else {
		blk := alVecRef(blks, i)
		insts := xaAirBlkInsts(blk)
		ir := xaAirIpaSvnmScanInsts(insts, 0, alLen(insts), cnm, badM, allC)
		bm1 := alHead(ir)
		ac1 := alTail(ir)
		tm := xaAirBlkTerm(blk)
		if (tm == nil) {
			return xaAirIpaSvnmScanBlks(blks, alWrap((i + 1)), n, cnm, bm1, ac1, tcC)
		} else {
			top := alStr(xaAirTermOp(tm))
			targs := xaAirTermArgs(tm)
			tattrs := xaAirTermAttrs(tm)
			if ((alEqual(top, "tailcall") || alEqual(top, "tailcall.u")) &&
				pairp(targs) &&
				alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
				tgt := alStr(xaAirVOpArg1(alHead(targs)))
				badTc := alOr(xaAirVHasAttrP(tattrs, "ret-guard"), func() any { return xaAirVHasAttrP(tattrs, "abi") })
				bm2 := xaAirIpaSvnmEscOps(
					alTail(targs),
					func() any { if alTruthy(badTc) { return alPut(bm1, tgt, true) }; return bm1 }(),
				)
				ac2 := alPut(ac1, tgt, alCons(cnm, alGet(ac1, tgt)))
				tc2 := alPut(tcC, tgt, alCons(cnm, alGet(tcC, tgt)))
				return xaAirIpaSvnmScanBlks(blks, alWrap((i + 1)), n, cnm, bm2, ac2, tc2)
			} else {
				return xaAirIpaSvnmScanBlks(blks, alWrap((i + 1)), n, cnm, xaAirIpaSvnmEscOps(targs, bm1), ac1, tcC)
			}
		}
	}
}

// Scan all module functions to collect `(bad-m all-c tc-c)` for `"sv-nomv"` analysis.
// local
func xaAirIpaSvnmScanFns(fns any, badM any, allC any, tcC any) any {
	if (fns == nil) {
		return []any{badM, allC, tcC}
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		r := xaAirIpaSvnmScanBlks(blks, 0, alLen(blks), xaAirFnName(fn), badM, allC, tcC)
		return xaAirIpaSvnmScanFns(alTail(fns), nth(0, r), nth(1, r), nth(2, r))
	}
}

// True when every caller name in `cs` is present in `ok-m`.
// local
func xaAirIpaSvnmAllInP(cs any, okM any) any {
	if (cs == nil) {
		return true
	} else if (!(alHas(okM, alHead(cs)))) {
		return nil
	} else {
		return xaAirIpaSvnmAllInP(alTail(cs), okM)
	}
}

// One greatest-fixpoint pruning sweep over candidate names `ks` (`x64-p` enforces caller closure for non-IPA fns).
// local
func xaAirIpaSvnmPrunePass(ks any, okM any, ipaM any, allC any, tcC any, x64P any, keep any, chg any) any {
	if (ks == nil) {
		return []any{okM, keep, chg}
	} else {
		nm := alHead(ks)
		if (alTruthy(xaAirIpaSvnmAllInP(alGet(tcC, nm), okM)) &&
			((!alTruthy(x64P)) || alHas(ipaM, nm) || alTruthy(xaAirIpaSvnmAllInP(alGet(allC, nm), okM)))) {
			return xaAirIpaSvnmPrunePass(alTail(ks), okM, ipaM, allC, tcC, x64P, alCons(nm, keep), chg)
		} else {
			return xaAirIpaSvnmPrunePass(alTail(ks), alDel(okM, nm), ipaM, allC, tcC, x64P, keep, true)
		}
	}
}

// Iterate greatest-fixpoint pruning until `ok-m` stabilizes.
// local
func xaAirIpaSvnmFixpoint(ks any, okM any, ipaM any, allC any, tcC any, x64P any) any {
	r := xaAirIpaSvnmPrunePass(ks, okM, ipaM, allC, tcC, x64P, nil, nil)
	if alTruthy(nth(2, r)) {
		return xaAirIpaSvnmFixpoint(nth(1, r), nth(0, r), ipaM, allC, tcC, x64P)
	} else {
		return nth(0, r)
	}
}

// Seed initial `(ok-m ipa-m ks)` from candidate functions not in `bad-m`.
// local
func xaAirIpaSvnmSeed(fns any, badM any, okM any, ipaM any, ks any) any {
	if (fns == nil) {
		return []any{okM, ipaM, ks}
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		if ((!(alHas(badM, nm))) && alTruthy(xaAirIpaSvnmCandP(fn))) {
			isIpa := (!(xaAirVGetAttr(xaAirFnAttrs(fn), "ipa-owner") == nil))
			return xaAirIpaSvnmSeed(
				alTail(fns),
				badM,
				alPut(okM, nm, true),
				func() any { if alTruthy(isIpa) { return alPut(ipaM, nm, true) }; return ipaM }(),
				alCons(nm, ks),
			)
		} else {
			return xaAirIpaSvnmSeed(alTail(fns), badM, okM, ipaM, ks)
		}
	}
}

// Attach `"sv-nomv"` (both backends) or `"sv-nomv-a64"` (AArch64 only) to functions surviving in `ok-m` / `a64-m`.
// local
func xaAirIpaSvnmApply(fns any, okM any, a64M any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		tag := func() any {
			if alHas(okM, nm) {
				return "sv-nomv"
			} else if alHas(a64M, nm) {
				return "sv-nomv-a64"
			} else {
				return nil
			}
		}()
		if (!(tag == nil)) {
			return xaAirIpaSvnmApply(
				alTail(fns),
				okM,
				a64M,
				alCons(xaAirMkFn(
					nm,
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					xaAirFnBlocks(fn),
					xaAirFnValtbl(fn),
					xaAirFnValord(fn),
					xaAirFnBlkidx(fn),
					alCons(tag, xaAirFnAttrs(fn)),
				), acc),
			)
		} else {
			return xaAirIpaSvnmApply(alTail(fns), okM, a64M, alCons(fn, acc))
		}
	}
}

// Whole-program conservative `"sv-nomv"` tagging: marks module-private non-escaping single-value functions
// provably never observed by any multi-value call site so backends may elide return `mv_count = 0` clears.
func xaAirIpaMarkSvNomv(funcs any) any {
	sc := xaAirIpaSvnmScanFns(funcs, map[any]any{}, map[any]any{}, map[any]any{})
	sd := xaAirIpaSvnmSeed(funcs, nth(0, sc), map[any]any{}, map[any]any{}, nil)
	if (nth(2, sd) == nil) {
		return funcs
	} else {
		a64M := xaAirIpaSvnmFixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), nil)
		ok0 := xaAirIpaSvnmFixpoint(nth(2, sd), nth(0, sd), nth(1, sd), nth(1, sc), nth(2, sc), true)
		okM := xaAirIpaSvnmX64Clean(funcs, a64M, ok0)
		if ((alLen(okM) == 0) && (alLen(a64M) == 0)) {
			return funcs
		} else {
			return xaAirIpaSvnmApply(funcs, okM, a64M, nil)
		}
	}
}

// Post-liveness AArch64 callee-saved GPR remapper (`x19..x25` in uncounted frames, `x23..x25` raw saves in counted frames):
// remaps non-interfering callee-saved GPRs into free caller-saved `x9..x15`/`x8..x0`, drops their saves/restores,
// and recovers a 100% frameless leaf when all callee saves, calls, and frame accesses are eliminated.
// When `raw-mv-p` is true, keeps `x1..x7` interfering with `(ret)` even after `(str-x 31 28 224)`.
func xaBeA64RemapCalleeSavedEx(ir0 any, fr any, cloSelfVids any, hasFpGetP any, callUseM any, rawMvP any) any {
	if ((ir0 == nil) ||
		alTruthy(xaBeA64FrFramelessP(fr)) ||
		(!(xaBeA64FrProfFid(fr) == nil)) ||
		alTruthy(xaBeA64FrHasSimd(fr)) ||
		(xaBeA64FrAllocaBase(fr) < 0) ||
		alTruthy(hasFpGetP)) {
		return ir0
	} else {
		countedP := xaBeA64FrCountedP(fr)
		ir := func() any { if alTruthy(countedP) { return ir0 }; return xaBeA64TcOvfLeafFwd(ir0) }()
		cands := func() any { if alTruthy(countedP) { return xaBeA64FrSavedRawsave(fr) }; return xaAppendFast(xaBeA64FrSavedRawOffs(fr), xaBeA64FrSavedRawsave(fr)) }()
		if (cands == nil) {
			if ((!alTruthy(countedP)) &&
				(xaBeA64FrSavedFpsave(fr) == nil) &&
				alTruthy(xaBeA64RcsCanStripFrameP(ir, nil))) {
				return xaBeA64RcsStripFrame(ir, nil, nil)
			} else {
				return ir
			}
		} else {
			sb := xaBeA64RcsBuildSaved(cands, nil, map[any]any{}, 0)
			csList := nth(0, sb)
			csOffM := nth(1, sb)
			csMask := nth(2, sb)
			if (csList == nil) {
				return ir
			} else {
				chk := xaBeA64RcsCheck(ir, csOffM, nil)
				if (!alTruthy(alHead(chk))) {
					return ir
				} else {
					hasCall := alTail(chk)
					irM := xaBeA64RcsMaskSr(ir, csOffM, nil)
					sp := xaBeA64RcsSplitBlksEx(irM, 0, nil, nil, nil, 0, 0, csMask, callUseM, rawMvP, map[any]any{}, nil)
					revBlks := alHead(sp)
					lblM := alTail(sp)
					if (revBlks == nil) {
						return ir
					} else {
						linM := xaBeA64RcsLiveSolve(revBlks, lblM, map[any]any{}, csMask, callUseM, 12)
						if (linM == nil) {
							return ir
						} else {
							entryIn0 := alGet(linM, 0)
							entryIn := (func() any { if (entryIn0 == nil) { return 0 }; return entryIn0 }() | func() any { if pairp(cloSelfVids) { return 512 }; return 0 }())
							initI := xaBeA64RcsBanEntryLive(csList, entryIn, map[any]any{})
							i0 := xaBeA64RcsInterfBlks(revBlks, lblM, linM, csList, csMask, callUseM, initI)
							asgn := xaBeA64RcsAssign(
								csList,
								i0,
								func() any { if pairp(cloSelfVids) { return 512 }; return 0 }(),
								map[any]any{},
								map[any]any{},
							)
							remapM := alHead(asgn)
							dropOffM := alTail(asgn)
							if (alLen(remapM) == 0) {
								return ir
							} else {
								irRw := xaBeA64RcsRewrite(ir, remapM, dropOffM, nil)
								if ((!alTruthy(countedP)) &&
									(xaBeA64FrSavedFpsave(fr) == nil) &&
									(!alTruthy(hasCall)) &&
									(alLen(dropOffM) == xaListLen(csList)) &&
									alTruthy(xaBeA64RcsCanStripFrameP(irRw, nil))) {
									return xaBeA64RcsStripFrame(irRw, nil, nil)
								} else {
									return irRw
								}
							}
						}
					}
				}
			}
		}
	}
}

// Legacy wrapper for `xa-be-a64-remap-callee-saved-ex` (`raw-mv-p = nil`).
func xaBeA64RemapCalleeSaved(ir any, fr any, cloSelfVids any, hasFpGetP any, callUseM any) any {
	return xaBeA64RemapCalleeSavedEx(ir, fr, cloSelfVids, hasFpGetP, callUseM, nil)
}

// Recognize a v31 pair store used only immediately after the canonical prologue's nil broadcast.
func xaBeA64SwNilQuadP(ins any) any {
	return (alEq(alHead(ins), alSym("stp-q-off")) &&
		alEqual(nth(1, ins), 31) &&
		alEqual(nth(2, ins), 31) &&
		alEqual(nth(3, ins), 29) &&
		(nth(4, ins) < 0))
}

// Verify a contiguous `(movk 16 ...)` tail terminates in a prologue `[x29, #-off]` store of `x16`.
// Verify that a prologue `movz`/`movk x16` (or `movz x17, #7`) feeds an immediate frame store or vector nil broadcast.
func xaBeA64SwX16ProStoreP(xs any) any {
	if (xs == nil) {
		return nil
	} else {
		nx := alHead(xs)
		nop := alHead(nx)
		if (alEq(nop, alSym("movk")) && alEqual(nth(1, nx), 16)) {
			return xaBeA64SwX16ProStoreP(alTail(xs))
		} else if (alEq(nop, alSym("movz")) &&
			alEqual(nth(1, nx), 17) &&
			alEqual(nth(2, nx), 7) &&
			alEqual(nth(3, nx), 0)) {
			return xaBeA64SwX16ProStoreP(alTail(xs))
		} else if (alEq(nop, alSym("stur-x")) &&
			(alEqual(nth(1, nx), 16) || alEqual(nth(1, nx), 17)) &&
			alEqual(nth(2, nx), 29) &&
			(nth(3, nx) < 0)) {
			return true
		} else if (alEq(nop, alSym("stp-off")) &&
			alEqual(nth(3, nx), 29) &&
			(nth(4, nx) < 0) &&
			(alEqual(nth(1, nx), 16) ||
				alEqual(nth(2, nx), 16) ||
				alEqual(nth(1, nx), 17) ||
				alEqual(nth(2, nx), 17))) {
			return true
		} else if ((alEqual(nx, []any{alSym("v-dup-gpr"), alSym("d2"), 31, 16}) ||
				alEqual(nx, []any{alSym("v-dup-gpr"), alSym("d2"), 31, 17})) &&
			pairp(alTail(xs)) &&
			alTruthy(xaBeA64SwNilQuadP(nth(1, xs)))) {
			return true
		} else {
			return nil
		}
	}
}

// Absorb a contiguous run of vector nil stores into the same prologue as its broadcast.
func xaBeA64SwTakeNilQuads(xs any, acc any) any {
	if (pairp(xs) && alTruthy(xaBeA64SwNilQuadP(alHead(xs)))) {
		return xaBeA64SwTakeNilQuads(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return alCons(acc, xs)
	}
}

// Split a framed AArch64 function into `(list pre-pro pro rest spill-m)` for early-exit prologue shrink-wrapping,
// absorbing canonical `stp/mov x29, sp/sub sp/header/callee saves/nil inits` and up to 4 initial entry-param spills.
func xaBeA64SwSplitPro(xs any, phase any, preAcc any, proAcc any, seenHdr any, proHas16 any, nsp any, spillM any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		__xar_case_k := phase
		switch __xar_case_k {
		case 0:
			if (alEq(op, alSym("lbl")) ||
				alEqual(ins, []any{alSym("ldr-x"), 16, 28, 504}) ||
				alEqual(ins, []any{alSym("cmp-sp"), 31, 16}) ||
				alEqual(ins, []any{alSym("bcond"), "ls", "rt_sb_stack_err"})) {
				return xaBeA64SwSplitPro(alTail(xs), 0, alCons(ins, preAcc), proAcc, seenHdr, nil, nsp, spillM)
			} else if alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) {
				return xaBeA64SwSplitPro(alTail(xs), 1, preAcc, alCons(ins, proAcc), seenHdr, nil, nsp, spillM)
			} else {
				return nil
			}
		case 1:
			if alEqual(ins, []any{alSym("mov-rr"), 29, 31}) {
				return xaBeA64SwSplitPro(alTail(xs), 2, preAcc, alCons(ins, proAcc), seenHdr, nil, nsp, spillM)
			} else {
				return nil
			}
		case 2:
			if (alEq(op, alSym("sub-i")) && alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 31)) {
				return xaBeA64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), seenHdr, nil, nsp, spillM)
			} else if (alEq(op, alSym("sub-i12")) && alEqual(nth(1, ins), 31) && alEqual(nth(2, ins), 31)) {
				r1 := alTail(xs)
				if (pairp(r1) &&
					alEq(alHead(alHead(r1)), alSym("sub-i")) &&
					alEqual(nth(1, alHead(r1)), 31) &&
					alEqual(nth(2, alHead(r1)), 31)) {
					return xaBeA64SwSplitPro(
						alTail(r1),
						3,
						preAcc,
						alCons(alHead(r1), alCons(ins, proAcc)),
						seenHdr,
						nil,
						nsp,
						spillM,
					)
				} else {
					return xaBeA64SwSplitPro(r1, 3, preAcc, alCons(ins, proAcc), seenHdr, nil, nsp, spillM)
				}
			} else if (alEq(op, alSym("movz")) &&
				alEqual(nth(1, ins), 16) &&
				pairp(alTail(xs)) &&
				alEqual(alHead(alTail(xs)), []any{alSym("sub-ext"), 31, 31, 16})) {
				return xaBeA64SwSplitPro(
					alTail(alTail(xs)),
					3,
					preAcc,
					alCons(alHead(alTail(xs)), alCons(ins, proAcc)),
					seenHdr,
					true,
					nsp,
					spillM,
				)
			} else {
				return xaBeA64SwSplitPro(xs, 3, preAcc, proAcc, seenHdr, nil, nsp, spillM)
			}
		case 3:
			if (alEq(op, alSym("stur-x")) &&
				alEqual(nth(2, ins), 29) &&
				(nth(3, ins) < 0) &&
				alTruthy(func() any {
					r := nth(1, ins)
					return alOr(
						(r == 31),
						func() any {
							return alOr(
								alAnd(proHas16, func() any { return ((r == 16) || (r == 17)) }),
								func() any {
									return ((r >= 19) && (r <= 25))
								},
							)
						},
					)
				}())) {
				return xaBeA64SwSplitPro(
					alTail(xs),
					3,
					preAcc,
					alCons(ins, proAcc),
					alOr(seenHdr, func() any { return alEqual(nth(3, ins), -8) }),
					proHas16,
					nsp,
					spillM,
				)
			} else if (alEq(op, alSym("stp-off")) &&
				alEqual(nth(3, ins), 29) &&
				(nth(4, ins) < 0) &&
				alTruthy(func() any {
					r1 := nth(1, ins)
					r2 := nth(2, ins)
					return alAnd(
						alOr(
							(r1 == 31),
							func() any {
								return alOr(
									alAnd(proHas16, func() any { return ((r1 == 16) || (r1 == 17)) }),
									func() any {
										return ((r1 >= 19) && (r1 <= 25))
									},
								)
							},
						),
						func() any {
							return alOr(
								(r2 == 31),
								func() any {
									return alOr(
										alAnd(proHas16, func() any { return ((r2 == 16) || (r2 == 17)) }),
										func() any {
											return ((r2 >= 19) && (r2 <= 25))
										},
									)
								},
							)
						},
					)
				}())) {
				return xaBeA64SwSplitPro(
					alTail(xs),
					3,
					preAcc,
					alCons(ins, proAcc),
					alOr(seenHdr, func() any { return alEqual(nth(4, ins), -2) }),
					proHas16,
					nsp,
					spillM,
				)
			} else if (alEq(op, alSym("stur-d")) &&
				alEqual(nth(2, ins), 29) &&
				(nth(3, ins) < 0) &&
				(nth(1, ins) >= 8) &&
				(nth(1, ins) <= 15)) {
				return xaBeA64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), seenHdr, proHas16, nsp, spillM)
			} else if (alEq(op, alSym("stp-d-off")) &&
				alEqual(nth(3, ins), 29) &&
				(nth(4, ins) < 0) &&
				(nth(1, ins) >= 8) &&
				(nth(1, ins) <= 15) &&
				(nth(2, ins) >= 8) &&
				(nth(2, ins) <= 15)) {
				return xaBeA64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), seenHdr, proHas16, nsp, spillM)
			} else if (alTruthy(seenHdr) &&
				alTruthy(proHas16) &&
				(alEqual(ins, []any{alSym("v-dup-gpr"), alSym("d2"), 31, 16}) ||
					alEqual(ins, []any{alSym("v-dup-gpr"), alSym("d2"), 31, 17})) &&
				pairp(alTail(xs)) &&
				alTruthy(xaBeA64SwNilQuadP(nth(1, xs)))) {
				run := xaBeA64SwTakeNilQuads(alTail(xs), alCons(ins, proAcc))
				return xaBeA64SwSplitPro(alTail(run), 3, preAcc, alHead(run), seenHdr, proHas16, nsp, spillM)
			} else if (((alEqual(nth(1, ins), 16) &&
						(alEq(op, alSym("movz")) ||
							(alEq(op, alSym("movk")) &&
								pairp(proAcc) &&
								(alEq(alHead(alHead(proAcc)), alSym("movz")) || alEq(alHead(alHead(proAcc)), alSym("movk"))) &&
								alEqual(nth(1, alHead(proAcc)), 16)))) ||
					((!alTruthy(seenHdr)) &&
						alTruthy(proHas16) &&
						alEq(op, alSym("movz")) &&
						alEqual(nth(1, ins), 17) &&
						alEqual(nth(2, ins), 7) &&
						alEqual(nth(3, ins), 0))) &&
				alTruthy(xaBeA64SwX16ProStoreP(alTail(xs)))) {
				return xaBeA64SwSplitPro(alTail(xs), 3, preAcc, alCons(ins, proAcc), seenHdr, true, nsp, spillM)
			} else if alTruthy(seenHdr) {
				return xaBeA64SwSplitPro(xs, 4, preAcc, proAcc, seenHdr, proHas16, nsp, spillM)
			} else {
				return nil
			}
		case 4:
			if ((nsp < 4) &&
				alEq(op, alSym("stur-x")) &&
				alEqual(nth(2, ins), 29) &&
				(nth(3, ins) < -8) &&
				(nth(1, ins) >= 0) &&
				(nth(1, ins) <= 8)) {
				return xaBeA64SwSplitPro(
					alTail(xs),
					4,
					preAcc,
					alCons(ins, proAcc),
					seenHdr,
					proHas16,
					alWrap((nsp + 1)),
					(spillM | alWrap(alShl(1, nth(1, ins)))),
				)
			} else {
				return []any{reverse(preAcc), reverse(proAcc), xs, spillM}
			}
		default:
			return nil
		}
	}
}

// Return `(cons rmask wmask)` for a pure GPR/load/cmp instruction safe to hoist before prologue or run in an exit stub,
// else nil (rejecting calls, stores, branches, labels, FP ops, and any `x29`/`x30`/`sp` use).
func xaBeA64SwPureInfo(ins any) any {
	if alTruthy(xaBeA64RcsUsesFpSpLrP(ins)) {
		return nil
	} else {
		op := alHead(ins)
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"), alSym("movn"), alSym("cset"), alSym("adr-ldr-x"):
			return alCons(0, xaBeA64PeepGbit(nth(1, ins)))
		case alSym("adr-lbl"), alSym("adr-lbl-add"):
			if alTruthy(xaBeA64PeepLocalLblP(nth(2, ins))) {
				return nil
			} else {
				return alCons(0, xaBeA64PeepGbit(nth(1, ins)))
			}
		case alSym("movk"):
			b := xaBeA64PeepGbit(nth(1, ins))
			return alCons(b, b)
		case alSym("mov-rr"), alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"):
			return alCons(xaBeA64PeepGbit(nth(2, ins)), xaBeA64PeepGbit(nth(1, ins)))
		case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
			return alCons((xaBeA64PeepGbit(nth(2, ins)) | xaBeA64PeepGbit(nth(3, ins))), xaBeA64PeepGbit(nth(1, ins)))
		case alSym("madd"), alSym("msub"):
			return alCons((xaBeA64PeepGbit(nth(2, ins)) | (xaBeA64PeepGbit(nth(3, ins)) | xaBeA64PeepGbit(nth(4, ins)))), xaBeA64PeepGbit(nth(1, ins)))
		case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"):
			return alCons(xaBeA64PeepGbit(nth(1, ins)), 0)
		case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
			return alCons((xaBeA64PeepGbit(nth(1, ins)) | xaBeA64PeepGbit(nth(2, ins))), 0)
		case alSym("ldp-off"):
			return alCons(xaBeA64PeepGbit(nth(3, ins)), (xaBeA64PeepGbit(nth(1, ins)) | xaBeA64PeepGbit(nth(2, ins))))
		default:
			return nil
		}
	}
}

// Return true for integer local labels or in-function jump-table target labels (`xjtb_*`).
func xaBeA64SwInFnLblP(l any) any {
	return alOr(
		xaBeA64PeepLocalLblP(l),
		func() any {
			return (stringp(l) && (alLen(l) >= 5) && alEqual(alSub(l, 0, 5), "xjtb_"))
		},
	)
}

// Extract `(list op read-reg tgt)` for an in-function conditional branch (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`), else nil.
func xaBeA64SwBrInfo(ins any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("bcond"):
		t1 := nth(2, ins)
		if alTruthy(xaBeA64SwInFnLblP(t1)) {
			return []any{op, -1, t1}
		} else {
			return nil
		}
	case alSym("cbz"), alSym("cbnz"):
		r := nth(1, ins)
		t1 := nth(2, ins)
		if ((r >= 0) && (r < 29) && alTruthy(xaBeA64SwInFnLblP(t1))) {
			return []any{op, r, t1}
		} else {
			return nil
		}
	case alSym("tbz"), alSym("tbnz"):
		r := nth(1, ins)
		t1 := nth(3, ins)
		if ((r >= 0) && (r < 29) && alTruthy(xaBeA64SwInFnLblP(t1))) {
			return []any{op, r, t1}
		} else {
			return nil
		}
	default:
		return nil
	}
}

// Map source GPR `r` through active shrink-wrap rename map `ren-m`, falling back to `cs-copy-m`, else unchanged.
func xaBeA64SwMapSrc(r any, csCopyM any, renM any) any {
	if ((!(renM == nil)) && alHas(renM, r)) {
		return alGet(renM, r)
	} else if ((!(csCopyM == nil)) && alHas(csCopyM, r)) {
		return alGet(csCopyM, r)
	} else {
		return r
	}
}

// Substitute source GPRs in a pure or conditional-branch instruction via `(cs-copy-m, ren-m)` and optionally override
// its destination GPR with `dst-ov` (`>= 0`). Returns `'drop` for a no-op `mov-rr d d`.
func xaBeA64SwSubstR6(ins any, csCopyM any, renM any, dstOv any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("movz"), alSym("movn"), alSym("cset"), alSym("adr-ldr-x"), alSym("adr-lbl"), alSym("adr-lbl-add"):
		if (dstOv >= 0) {
			return alCons(op, alCons(dstOv, alTail(alTail(ins))))
		} else {
			return ins
		}
	case alSym("mov-rr"):
		d := func() any { if (dstOv >= 0) { return dstOv }; return nth(1, ins) }()
		s := xaBeA64SwMapSrc(nth(2, ins), csCopyM, renM)
		if (d == s) {
			return alSym("drop")
		} else {
			return []any{alSym("mov-rr"), d, s}
		}
	case alSym("mvn-r"), alSym("neg-r"), alSym("clz"), alSym("rbit"), alSym("rev"), alSym("rev32"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("ubfm"), alSym("sbfm"), alSym("ldr-x"), alSym("ldur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldrsb-x"), alSym("ldursb-x"):
		return alCons(op, alCons(func() any { if (dstOv >= 0) { return dstOv }; return nth(1, ins) }(), alCons(xaBeA64SwMapSrc(nth(2, ins), csCopyM, renM), alTail(alTail(alTail(ins))))))
	case alSym("add-r"), alSym("sub-r"), alSym("adds-r"), alSym("subs-r"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r"), alSym("bic-r"), alSym("orr-r"), alSym("eor-r"), alSym("orn-r"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("mul"), alSym("smulh"), alSym("umulh"), alSym("lslv"), alSym("lsrv"), alSym("asrv"), alSym("rorv"), alSym("rorv32"), alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"):
		return alCons(op, alCons(func() any { if (dstOv >= 0) { return dstOv }; return nth(1, ins) }(), alCons(xaBeA64SwMapSrc(nth(2, ins), csCopyM, renM), alCons(xaBeA64SwMapSrc(nth(3, ins), csCopyM, renM), alTail(alTail(alTail(alTail(ins))))))))
	case alSym("madd"), alSym("msub"):
		return []any{
			op,
			func() any { if (dstOv >= 0) { return dstOv }; return nth(1, ins) }(),
			xaBeA64SwMapSrc(nth(2, ins), csCopyM, renM),
			xaBeA64SwMapSrc(nth(3, ins), csCopyM, renM),
			xaBeA64SwMapSrc(nth(4, ins), csCopyM, renM),
		}
	case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("cbz"), alSym("cbnz"), alSym("tbz"), alSym("tbnz"):
		return alCons(op, alCons(xaBeA64SwMapSrc(nth(1, ins), csCopyM, renM), alTail(alTail(ins))))
	case alSym("cmp-r"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"):
		return alCons(op, alCons(xaBeA64SwMapSrc(nth(1, ins), csCopyM, renM), alCons(xaBeA64SwMapSrc(nth(2, ins), csCopyM, renM), alTail(alTail(alTail(ins))))))
	case alSym("ldp-off"):
		return []any{
			alSym("ldp-off"),
			nth(1, ins),
			nth(2, ins),
			xaBeA64SwMapSrc(nth(3, ins), csCopyM, renM),
			nth(4, ins),
		}
	default:
		return ins
	}
}

// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a mapping in `cs-copy-m` or `ren-m`.
func xaBeA64SwCsReadsOkR6(rmask any, csCopyM any, renM any, r any) any {
	if (r > 25) {
		return true
	} else if ((!((rmask & alWrap(alShl(1, r))) == 0)) &&
		(!(alHas(csCopyM, r))) &&
		((renM == nil) || (!(alHas(renM, r))))) {
		return nil
	} else {
		return xaBeA64SwCsReadsOkR6(rmask, csCopyM, renM, alWrap((r + 1)))
	}
}

// Check that every bit set in `rmask` within `x19..x25` (`66584576`) has a sunk copy in `cs-copy-m`.
func xaBeA64SwCsReadsOkP(rmask any, csCopyM any, r any) any {
	return xaBeA64SwCsReadsOkR6(rmask, csCopyM, nil, r)
}

// Pick the first free guaranteed-dead entry scratch GPR from `pool` (`10..15, 8`) not set in `used-m`.
func xaBeA64SwPickRen(pool any, usedM any) any {
	if (pool == nil) {
		return -1
	} else if ((usedM & alWrap(alShl(1, alHead(pool)))) == 0) {
		return alHead(pool)
	} else {
		return xaBeA64SwPickRen(alTail(pool), usedM)
	}
}

// Build `(mov-rr orig-d temp-r)` restore moves for every renamed entry in `ren-m` (for framed transitions after `sunk-movs`).
func xaBeA64SwRenRestores(ks any, renM any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		d := alHead(ks)
		return xaBeA64SwRenRestores(alTail(ks), renM, alCons([]any{alSym("mov-rr"), d, alGet(renM, d)}, acc))
	}
}

// Normalize a shrink-wrap `def1617` state (`nil` -> 0, `t` -> 1, or 2-bit mask `0..3`: bit 0 = `x16`, bit 1 = `x17`).
// local
func xaBeA64SwD1617(d any) any {
	if numberp(d) {
		return d
	} else if (d == nil) {
		return 0
	} else {
		return 1
	}
}

// Check whether an instruction with read mask `rm` reads `x16` or `x17` before it has been defined in `d1617`.
// local
func xaBeA64SwRaw1617P(rm any, d1617 any) any {
	dm := xaBeA64SwD1617(d1617)
	return ((((dm & 1) == 0) && (!((rm & 65536) == 0))) || (((dm & 2) == 0) && (!((rm & 131072) == 0))))
}

// Check whether branch read register `rr` reads `x16` or `x17` before it has been defined in `d1617`.
// local
func xaBeA64SwBrRaw1617P(rr any, d1617 any) any {
	dm := xaBeA64SwD1617(d1617)
	return ((((dm & 1) == 0) && (rr == 16)) || (((dm & 2) == 0) && (rr == 17)))
}

// Advance 2-bit `def1617` mask after a pure instruction reading `rm` and writing `wm`.
// local
func xaBeA64SwNextD1617(d1617 any, rm any, wm any) any {
	dm := xaBeA64SwD1617(d1617)
	b16 := func() any { if (((rm & 65536) == 0) && (!((wm & 65536) == 0))) { return 1 }; return 0 }()
	b17 := func() any { if (((rm & 131072) == 0) && (!((wm & 131072) == 0))) { return 2 }; return 0 }()
	return (dm | (b16 | b17))
}

// Fast O(1) prefix scan collecting candidate local early-exit branch targets (including across renamable pure ops
// and at most one post-branch join label), stopping on any `pro -> pfx` RAW read of `x16` or `x17`.
func xaBeA64SwPrefixCands(xs any, csCopyM any, defCsM any, forbidWm any, def1617 any, seenBr any, seenJoin any, candM any) any {
	if (xs == nil) {
		return candM
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		bi := xaBeA64SwBrInfo(ins)
		if ((!alTruthy(seenJoin)) && alEq(op, alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			return xaBeA64SwPrefixCands(alTail(xs), csCopyM, defCsM, forbidWm, def1617, seenBr, true, candM)
		} else if (!(bi == nil)) {
			rr := nth(1, bi)
			if (alTruthy(xaBeA64SwBrRaw1617P(rr, def1617)) ||
				((rr >= 19) && (rr <= 25) && (!(alHas(csCopyM, rr))) && (!(alHas(defCsM, rr))))) {
				return candM
			} else {
				return xaBeA64SwPrefixCands(
					alTail(xs),
					csCopyM,
					defCsM,
					forbidWm,
					def1617,
					true,
					seenJoin,
					alPut(func() any { if (candM == nil) { return map[any]any{} }; return candM }(), nth(2, bi), true),
				)
			}
		} else if ((!alTruthy(seenBr)) &&
			(!alTruthy(seenJoin)) &&
			alEq(op, alSym("mov-rr")) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 7) &&
			(!(alHas(csCopyM, nth(1, ins))))) {
			return xaBeA64SwPrefixCands(
				alTail(xs),
				alPut(csCopyM, nth(1, ins), nth(2, ins)),
				defCsM,
				(forbidWm | alWrap(alShl(1, nth(2, ins)))),
				def1617,
				nil,
				nil,
				candM,
			)
		} else {
			pi := xaBeA64SwPureInfo(ins)
			if ((!(pi == nil)) &&
				(!(alTruthy(xaBeA64SwRaw1617P(alHead(pi), def1617)))) &&
				alTruthy(xaBeA64SwCsReadsOkR6(alHead(pi), csCopyM, defCsM, 19))) {
				wm := alTail(pi)
				d1617 := xaBeA64SwNextD1617(def1617, alHead(pi), wm)
				okW := (((wm & forbidWm) == 0) ||
					((!(alEq(op, alSym("movk")))) &&
						(!(alEq(op, alSym("ldp-off")))) &&
						(nth(1, ins) >= 0) &&
						(nth(1, ins) <= 25) &&
						(!(alHas(csCopyM, nth(1, ins))))))
				dcs1 := func() any { if (alTruthy(okW) && (!(wm == 0)) && (nth(1, ins) >= 19) && (nth(1, ins) <= 25)) { return alPut(defCsM, nth(1, ins), true) }; return defCsM }()
				if alTruthy(okW) {
					return xaBeA64SwPrefixCands(alTail(xs), csCopyM, dcs1, forbidWm, d1617, seenBr, seenJoin, candM)
				} else {
					return candM
				}
			} else {
				return candM
			}
		}
	}
}

// Parse a clean framed epilogue tail (optional inner `lbl`, optional `str xzr, [x28,#224]`, 0..8 callee restores,
// `mov sp, x29; ldp x29, x30; ret | b ext`, or 1-hop `b L_epi`); returns `(list kind arg mvclr has-inner)` or nil.
func xaBeA64SwParseEpi(xs any, nrest any, mvclr any, hasInner any, epiLblM any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alEq(op, alSym("lbl")) {
			return xaBeA64SwParseEpi(alTail(xs), nrest, mvclr, true, epiLblM)
		} else if ((!alTruthy(mvclr)) && (nrest == 0) && alEqual(ins, []any{alSym("str-x"), 31, 28, 224})) {
			return xaBeA64SwParseEpi(alTail(xs), nrest, true, hasInner, epiLblM)
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldur-x")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25)) {
			return xaBeA64SwParseEpi(alTail(xs), alWrap((nrest + 1)), mvclr, hasInner, epiLblM)
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldp-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 19) &&
			(nth(2, ins) <= 25)) {
			return xaBeA64SwParseEpi(alTail(xs), alWrap((nrest + 1)), mvclr, hasInner, epiLblM)
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldur-d")) &&
			alEqual(nth(2, ins), 29) &&
			(nth(3, ins) < 0) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15)) {
			return xaBeA64SwParseEpi(alTail(xs), alWrap((nrest + 1)), mvclr, hasInner, epiLblM)
		} else if ((nrest < 8) &&
			alEq(op, alSym("ldp-d-off")) &&
			alEqual(nth(3, ins), 29) &&
			(nth(4, ins) < 0) &&
			(nth(1, ins) >= 8) &&
			(nth(1, ins) <= 15) &&
			(nth(2, ins) >= 8) &&
			(nth(2, ins) <= 15)) {
			return xaBeA64SwParseEpi(alTail(xs), alWrap((nrest + 1)), mvclr, hasInner, epiLblM)
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(alTail(xs)) &&
			alEqual(nth(1, xs), []any{alSym("ldp-post"), 29, 30, 31, 2}) &&
			pairp(alTail(alTail(xs)))) {
			tm := nth(2, xs)
			top := alHead(tm)
			if alEq(top, alSym("ret")) {
				return []any{alSym("ret"), nil, mvclr, hasInner}
			} else if (alEq(top, alSym("b")) && (!alTruthy(mvclr)) && (!(alTruthy(xaBeA64PeepLocalLblP(nth(1, tm)))))) {
				return []any{alSym("tail"), nth(1, tm), nil, hasInner}
			} else {
				return nil
			}
		} else if ((nrest == 0) && alEq(op, alSym("b")) && (!(epiLblM == nil)) && alHas(epiLblM, nth(1, ins))) {
			return []any{
				alSym("ret"),
				nil,
				alOr(mvclr, func() any { return alGet(epiLblM, nth(1, ins)) }),
				hasInner,
			}
		} else {
			return nil
		}
	}
}

// Collect local shared-epilogue labels (`L -> mvclr-p`) starting immediately with a canonical framed `ret` epilogue.
func xaBeA64SwCollectEpiLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			ep := xaBeA64SwParseEpi(alTail(xs), 0, nil, nil, nil)
			return xaBeA64SwCollectEpiLbls(
				alTail(xs),
				func() any { if ((!(ep == nil)) && alEq(nth(0, ep), alSym("ret"))) { return alPut(m, nth(1, ins), nth(2, ep)) }; return m }(),
			)
		} else {
			return xaBeA64SwCollectEpiLbls(alTail(xs), m)
		}
	}
}

// Parse a clean early-exit block body (0..6 pure ops + epilogue `ret`/`tail`, or 0..3 pure ops + noreturn trap `bl; brk`).
// Returns `(list kind body arg mvclr has-inner)` or nil.
func xaBeA64SwParseExitBody(xs any, k any, acc any, epiLblM any) any {
	epi := xaBeA64SwParseEpi(xs, 0, nil, nil, epiLblM)
	if (!(epi == nil)) {
		return []any{nth(0, epi), reverse(acc), nth(1, epi), nth(2, epi), nth(3, epi)}
	} else if (xs == nil) {
		return nil
	} else if ((k <= 3) &&
		alEq(alHead(alHead(xs)), alSym("bl")) &&
		alTruthy(xaBeA64PeepNoreturnTrapP(nth(1, alHead(xs)))) &&
		pairp(alTail(xs)) &&
		alEq(alHead(alHead(alTail(xs))), alSym("brk"))) {
		return []any{alSym("trap"), reverse(acc), nth(1, alHead(xs)), nil, nil}
	} else if (k >= 6) {
		return nil
	} else {
		ins := alHead(xs)
		pi := xaBeA64SwPureInfo(ins)
		if ((!(pi == nil)) && ((alTail(pi) & 536608768) == 0)) {
			return xaBeA64SwParseExitBody(alTail(xs), alWrap((k + 1)), alCons(ins, acc), epiLblM)
		} else {
			return nil
		}
	}
}

// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (direct `bl` never reads `x16`/`x17`).
func xaBeA64SwScratchDeadBlP(xs any, r any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepKillsGprP(ins, r)) {
			return true
		} else if (alEq(op, alSym("ret")) || alEq(op, alSym("bl"))) {
			return true
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("blr"))) {
			return nil
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, r)) {
			return xaBeA64SwScratchDeadBlP(alTail(xs), r, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Verify local label `tgt` appears in `xs` and scratch `r` (`x16`/`x17`) is dead immediately after `(lbl tgt)`.
func xaBeA64SwLblScratchDeadP(xs any, tgt any, r any) any {
	if (xs == nil) {
		return nil
	} else if (alEq(alHead(alHead(xs)), alSym("lbl")) && alEqual(nth(1, alHead(xs)), tgt)) {
		return xaBeA64SwScratchDeadBlP(alTail(xs), r, 12)
	} else {
		return xaBeA64SwLblScratchDeadP(alTail(xs), tgt, r)
	}
}

// Parse a 1-hop split early-exit block (`0..3` pure ops + conditional branch to local `L_framed` where `x16`/`x17` are
// dead + clean `ret`/`tail` exit), returning `(list 'split chk-body br-ins lfrm eb)` or nil.
func xaBeA64SwParseSplitExit(xs any, k any, acc any, epiLblM any, fullRest any) any {
	if (xs == nil) {
		return nil
	} else {
		ins := alHead(xs)
		bi := xaBeA64SwBrInfo(ins)
		if (!(bi == nil)) {
			lfrm := nth(2, bi)
			if (alTruthy(xaBeA64PeepLocalLblP(lfrm)) &&
				alTruthy(xaBeA64SwLblScratchDeadP(fullRest, lfrm, 16)) &&
				alTruthy(xaBeA64SwLblScratchDeadP(fullRest, lfrm, 17))) {
				eb := xaBeA64SwParseExitBody(alTail(xs), 0, nil, epiLblM)
				if ((!(eb == nil)) && (alEq(nth(0, eb), alSym("ret")) || alEq(nth(0, eb), alSym("tail")))) {
					return []any{alSym("split"), reverse(acc), ins, lfrm, eb}
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (k >= 3) {
			return nil
		} else {
			pi := xaBeA64SwPureInfo(ins)
			if ((!(pi == nil)) && ((alTail(pi) & 536608768) == 0)) {
				return xaBeA64SwParseSplitExit(alTail(xs), alWrap((k + 1)), alCons(ins, acc), epiLblM, fullRest)
			} else {
				return nil
			}
		}
	}
}

// Collect all clean direct `'ret`/`'tail` exit blocks across `xs` into map `lbl -> eb` for 2-way/inverted split matching.
func xaBeA64SwCollectAllExits(xs any, epiLblM any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("lbl")) && alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			eb := xaBeA64SwParseExitBody(alTail(xs), 0, nil, epiLblM)
			return xaBeA64SwCollectAllExits(
				alTail(xs),
				epiLblM,
				func() any { if ((!(eb == nil)) && (alEq(nth(0, eb), alSym("ret")) || alEq(nth(0, eb), alSym("tail")))) { return alPut(m, nth(1, ins), eb) }; return m }(),
			)
		} else {
			return xaBeA64SwCollectAllExits(alTail(xs), epiLblM, m)
		}
	}
}

// Parse a pure 2-way all-exit block (`1..2` pure guard-and-branch steps targeting clean `'ret`/`'tail` exits in
// `all-exit-m`, followed by a clean `'ret`/`'tail` fallthrough, tolerating a leading label before the fallthrough).
func xaBeA64SwParseExit2(xs any, k any, curAcc any, steps any, nsteps any, allExitM any, epiLblM any) any {
	if (xs == nil) {
		return nil
	} else {
		xsFt := func() any { if ((nsteps > 0) && alEq(alHead(alHead(xs)), alSym("lbl"))) { return alTail(xs) }; return xs }()
		ft := func() any { if (nsteps > 0) { return xaBeA64SwParseExitBody(xsFt, 0, nil, epiLblM) }; return nil }()
		if ((!(ft == nil)) && (alEq(nth(0, ft), alSym("ret")) || alEq(nth(0, ft), alSym("tail")))) {
			return []any{alSym("exit2"), reverse(steps), ft}
		} else {
			ins := alHead(xs)
			bi := xaBeA64SwBrInfo(ins)
			if ((!(bi == nil)) && (nsteps < 2) && alHas(allExitM, nth(2, bi))) {
				return xaBeA64SwParseExit2(
					alTail(xs),
					0,
					nil,
					alCons([]any{reverse(curAcc), ins, alGet(allExitM, nth(2, bi))}, steps),
					alWrap((nsteps + 1)),
					allExitM,
					epiLblM,
				)
			} else if (k >= 2) {
				return nil
			} else {
				pi := xaBeA64SwPureInfo(ins)
				if ((!(pi == nil)) && (alTail(pi) == 0)) {
					return xaBeA64SwParseExit2(
						alTail(xs),
						alWrap((k + 1)),
						alCons(ins, curAcc),
						steps,
						nsteps,
						allExitM,
						epiLblM,
					)
				} else {
					return nil
				}
			}
		}
	}
}

// Collect pure 2-way all-exit blocks into `all-exit-m` (second pass after direct exits).
func xaBeA64SwCollectExit2s(xs any, allExitM any, epiLblM any, m any) any {
	if (xs == nil) {
		return m
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("lbl")) &&
			alTruthy(xaBeA64PeepLocalLblP(nth(1, ins))) &&
			(!(alHas(allExitM, nth(1, ins))))) {
			e2 := xaBeA64SwParseExit2(alTail(xs), 0, nil, nil, 0, allExitM, epiLblM)
			return xaBeA64SwCollectExit2s(
				alTail(xs),
				allExitM,
				epiLblM,
				func() any { if (e2 == nil) { return m }; return alPut(m, nth(1, ins), e2) }(),
			)
		} else {
			return xaBeA64SwCollectExit2s(alTail(xs), allExitM, epiLblM, m)
		}
	}
}

// Parse an inverted split early-exit block at local `lbl` (where `x16`/`x17` and NZCV flags are dead at `lbl`):
// `1..3` flag-only (`wm == 0`) guard checks branching to clean exits in `ex2-m`, with fallthrough entering `<pro>; b lbl`.
func xaBeA64SwParseInvSplit(lbl any, xs any, k any, curAcc any, steps any, nsteps any, ex2M any) any {
	if ((nsteps == 0) && (k == 0) && (!(alTruthy(xaBeA64PeepFlagsDeadBlkP(xs, nil, 8))))) {
		return nil
	} else if (xs == nil) {
		if ((nsteps > 0) && (curAcc == nil)) {
			return []any{alSym("inv-split"), lbl, reverse(steps)}
		} else {
			return nil
		}
	} else if (nsteps >= 3) {
		return []any{alSym("inv-split"), lbl, reverse(steps)}
	} else {
		ins := alHead(xs)
		bi := xaBeA64SwBrInfo(ins)
		if ((!(bi == nil)) && alHas(ex2M, nth(2, bi))) {
			return xaBeA64SwParseInvSplit(
				lbl,
				alTail(xs),
				0,
				nil,
				alCons([]any{reverse(curAcc), ins, alGet(ex2M, nth(2, bi))}, steps),
				alWrap((nsteps + 1)),
				ex2M,
			)
		} else if ((k < 2) &&
			alTruthy(func() any {
				pi := xaBeA64SwPureInfo(ins)
				return ((!(pi == nil)) && (alTail(pi) == 0))
			}())) {
			return xaBeA64SwParseInvSplit(
				lbl,
				alTail(xs),
				alWrap((k + 1)),
				alCons(ins, curAcc),
				steps,
				nsteps,
				ex2M,
			)
		} else if (nsteps > 0) {
			return []any{alSym("inv-split"), lbl, reverse(steps)}
		} else {
			return nil
		}
	}
}

// Single-pass scan over `rest` collecting clean direct, 1-hop split, 2-way, or inverted-split exit specs for `cand-m`.
func xaBeA64SwScanExits(xs any, fullRest any, candM any, epiLblM any, ex2M any, allowSplitP any, x16Ok any, x17Ok any, prevTerm any, cleanM any, refM any, fallM any) any {
	if (xs == nil) {
		return []any{cleanM, refM, fallM}
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		refLbl := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("b"), alSym("b-far"), alSym("u64-lbl"), alSym("addr"):
				return nth(1, ins)
			case alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("adr-lbl"), alSym("adr-lbl-add"), alSym("adr-ldr-x"):
				return nth(2, ins)
			case alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("adr-str-x"):
				return nth(3, ins)
			default:
				return nil
			}
		}()
		refM1 := func() any {
			if ((!(refLbl == nil)) && alHas(candM, refLbl)) {
				c := alGet(refM, refLbl)
				return alPut(refM, refLbl, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }())
			} else {
				return refM
			}
		}()
		isTerm := (alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("ret")) ||
			alEq(op, alSym("brk")) ||
			alEq(op, alSym("br")))
		if (alEq(op, alSym("lbl")) && alHas(candM, nth(1, ins))) {
			l := nth(1, ins)
			eb0 := xaBeA64SwParseExitBody(alTail(xs), 0, nil, epiLblM)
			eb := func() any {
				if (!(eb0 == nil)) {
					return eb0
				} else if (alTruthy(allowSplitP) && alHas(ex2M, l)) {
					return alGet(ex2M, l)
				} else if alTruthy(allowSplitP) {
					sp1 := xaBeA64SwParseSplitExit(alTail(xs), 0, nil, epiLblM, fullRest)
					if (!(sp1 == nil)) {
						return sp1
					} else if (alTruthy(xaBeA64PeepLocalLblP(l)) &&
						(alTruthy(x16Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, l, 16))) &&
						(alTruthy(x17Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, l, 17)))) {
						return xaBeA64SwParseInvSplit(l, alTail(xs), 0, nil, nil, 0, ex2M)
					} else {
						return nil
					}
				} else {
					return nil
				}
			}()
			cm1 := func() any { if (eb == nil) { return cleanM }; return alPut(cleanM, l, eb) }()
			fm1 := func() any { if alTruthy(prevTerm) { return fallM }; return alPut(fallM, l, true) }()
			return xaBeA64SwScanExits(
				alTail(xs),
				fullRest,
				candM,
				epiLblM,
				ex2M,
				allowSplitP,
				x16Ok,
				x17Ok,
				nil,
				cm1,
				refM1,
				fm1,
			)
		} else {
			return xaBeA64SwScanExits(
				alTail(xs),
				fullRest,
				candM,
				epiLblM,
				ex2M,
				allowSplitP,
				x16Ok,
				x17Ok,
				func() any { if alEq(op, alSym("lbl")) { return nil }; return isTerm }(),
				cleanM,
				refM1,
				fallM,
			)
		}
	}
}

// Verify no register read by `rmask` maps through `(cs-copy-m, ren-m)` to a physical register already overwritten in `written`.
func xaBeA64SwSrcsUnclobR6(rmask any, csCopyM any, renM any, written any, r any) any {
	if (r > 25) {
		return true
	} else if (!((rmask & alWrap(alShl(1, r))) == 0)) {
		pr := xaBeA64SwMapSrc(r, csCopyM, renM)
		if ((!(pr == r)) && (!((written & alWrap(alShl(1, pr))) == 0))) {
			return nil
		} else {
			return xaBeA64SwSrcsUnclobR6(rmask, csCopyM, renM, written, alWrap((r + 1)))
		}
	} else {
		return xaBeA64SwSrcsUnclobR6(rmask, csCopyM, renM, written, alWrap((r + 1)))
	}
}

// Compute the 29-bit mask of all active physical scratch temp registers (`tr`) currently held in `ren-m`.
func xaBeA64SwRenTrMask(ks any, renM any, mask any) any {
	if (ks == nil) {
		return mask
	} else {
		return xaBeA64SwRenTrMask(alTail(ks), renM, (mask | alWrap(alShl(1, alGet(renM, alHead(ks))))))
	}
}

// Emit `(mov-rr d tr)` restores for every remaining renamed ABI arg/return reg (`x0` when `only-x0-p`, else `x0..x7`).
func xaBeA64SwExitRenRestores(ks any, renM any, onlyX0P any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		d := alHead(ks)
		if alTruthy(func() any { if alTruthy(onlyX0P) { return (d == 0) }; return ((d >= 0) && (d <= 7)) }()) {
			return xaBeA64SwExitRenRestores(
				alTail(ks),
				renM,
				onlyX0P,
				alCons([]any{alSym("mov-rr"), d, alGet(renM, d)}, acc),
			)
		} else {
			return xaBeA64SwExitRenRestores(alTail(ks), renM, onlyX0P, acc)
		}
	}
}

// Remove overwritten destination register(s) of `ins` from `ren-m` when `wm != 0`.
func xaBeA64SwRenDelDst(ins any, wm any, renM any) any {
	if ((wm == 0) || (renM == nil) || (alLen(renM) == 0)) {
		return renM
	} else if alEq(alHead(ins), alSym("ldp-off")) {
		r0 := func() any { if alHas(renM, nth(1, ins)) { return alDel(renM, nth(1, ins)) }; return renM }()
		if alHas(r0, nth(2, ins)) {
			return alDel(r0, nth(2, ins))
		} else {
			return r0
		}
	} else if alHas(renM, nth(1, ins)) {
		return alDel(renM, nth(1, ins))
	} else {
		return renM
	}
}

// Forward-substitute `(cs-copy-m, ren-m)` into a pure body while enforcing `forbid-wm` and `def1617`,
// returning `(list ok-p rewritten-body written-mask def1617-out ren-m-out)`.
func xaBeA64SwSubstBodyR6(body any, csCopyM any, renM any, written any, forbidWm any, def1617 any, acc any) any {
	if (body == nil) {
		return []any{true, reverse(acc), written, xaBeA64SwD1617(def1617), renM}
	} else {
		ins := alHead(body)
		pi := xaBeA64SwPureInfo(ins)
		if (pi == nil) {
			return []any{nil, nil, 0, 0, renM}
		} else {
			rm := alHead(pi)
			wm := alTail(pi)
			if (!((wm & forbidWm) == 0)) {
				return []any{nil, nil, 0, 0, renM}
			} else if (alEq(alHead(ins), alSym("movk")) && (!(renM == nil)) && alHas(renM, nth(1, ins))) {
				return []any{nil, nil, 0, 0, renM}
			} else if alTruthy(xaBeA64SwRaw1617P(rm, def1617)) {
				return []any{nil, nil, 0, 0, renM}
			} else if (!(alTruthy(xaBeA64SwCsReadsOkR6(rm, csCopyM, renM, 19)))) {
				return []any{nil, nil, 0, 0, renM}
			} else if (!(alTruthy(xaBeA64SwSrcsUnclobR6(rm, csCopyM, renM, written, 0)))) {
				return []any{nil, nil, 0, 0, renM}
			} else {
				rw := xaBeA64SwSubstR6(ins, csCopyM, renM, -1)
				rm1 := xaBeA64SwRenDelDst(ins, wm, renM)
				d1617 := xaBeA64SwNextD1617(def1617, rm, wm)
				if alEq(rw, alSym("drop")) {
					return xaBeA64SwSubstBodyR6(alTail(body), csCopyM, rm1, written, forbidWm, d1617, acc)
				} else {
					return xaBeA64SwSubstBodyR6(
						alTail(body),
						csCopyM,
						rm1,
						(written | wm),
						forbidWm,
						d1617,
						alCons(rw, acc),
					)
				}
			}
		}
	}
}

// Forward-substitute `cs-copy-m` into a pure body while enforcing `forbid-wm` and `def1617` (compatibility wrapper).
func xaBeA64SwSubstBodyEx(body any, csCopyM any, written any, forbidWm any, def1617 any, acc any) any {
	r := xaBeA64SwSubstBodyR6(body, csCopyM, nil, written, forbidWm, def1617, acc)
	return []any{nth(0, r), nth(1, r), nth(2, r), nth(3, r)}
}

// Forward-substitute `(cs-copy-m, ren-m)` into a clean exit body.
func xaBeA64SwSubstExitBody(body any, csCopyM any, written any, def1617 any, acc any) any {
	r := xaBeA64SwSubstBodyR6(body, csCopyM, nil, written, 536608768, def1617, acc)
	return alCons(nth(0, r), nth(1, r))
}

// Verify no `cs` register in `19..25` read by `rmask` maps to a source register already overwritten in `written`.
func xaBeA64SwCsSrcsUnclobP(rmask any, csCopyM any, written any, r any) any {
	return xaBeA64SwSrcsUnclobR6(rmask, csCopyM, nil, written, r)
}

// Build a flat direct exit stub instruction list for `'ret`/`'tail`/`'trap` under `(cs-copy-m, ren-m, written, def1617)`.
// Protects live renamed temp registers in `ren-m` and restores any remaining renamed `x0..x7` before exiting.
func xaBeA64SwBuildDirectStub(eb any, csCopyM any, renM any, written any, def1617 any) any {
	trMask := func() any { if ((renM == nil) || (alLen(renM) == 0)) { return 0 }; return xaBeA64SwRenTrMask(mapKeys(renM), renM, 0) }()
	sb := xaBeA64SwSubstBodyR6(nth(1, eb), csCopyM, renM, written, (536608768 | trMask), def1617, nil)
	if (!(alTruthy(nth(0, sb)))) {
		return nil
	} else {
		kind := nth(0, eb)
		arg := nth(2, eb)
		mvclr := nth(3, eb)
		rmAfter := nth(4, sb)
		exRest := func() any {
			if ((rmAfter == nil) || (alLen(rmAfter) == 0)) {
				return nil
			} else {
				return xaBeA64SwExitRenRestores(
					mapKeys(rmAfter),
					rmAfter,
					alAnd(alEq(kind, alSym("ret")), func() any { return mvclr }),
					nil,
				)
			}
		}()
		body := func() any { if (exRest == nil) { return nth(1, sb) }; return xaAppendFast(nth(1, sb), exRest) }()
		__xar_case_k := kind
		switch __xar_case_k {
		case alSym("ret"):
			return xaAppendFast(
				body,
				func() any { if alTruthy(mvclr) { return []any{[]any{alSym("str-x"), 31, 28, 224}, []any{alSym("ret")}} }; return []any{[]any{alSym("ret")}} }(),
			)
		case alSym("tail"):
			return xaAppendFast(body, []any{[]any{alSym("b"), arg}})
		case alSym("trap"):
			return xaAppendFast(
				body,
				[]any{
					[]any{alSym("stp-pre"), 29, 30, 31, -2},
					[]any{alSym("mov-rr"), 29, 31},
					[]any{alSym("bl"), arg},
					[]any{alSym("brk"), 0},
				},
			)
		default:
			return nil
		}
	}
}

// Validate and substitute flat `steps` (each targeting a direct exit) under `(cs-copy-m, ren-m, def1617)`.
func xaBeA64SwBuildFlatSteps(steps any, csCopyM any, renM any, def1617 any, acc any) any {
	if (steps == nil) {
		return reverse(acc)
	} else {
		st := alHead(steps)
		chk := nth(0, st)
		brIns := nth(1, st)
		teb := nth(2, st)
		sb := xaBeA64SwSubstBodyR6(chk, csCopyM, renM, 0, 536870911, def1617, nil)
		if (!(alTruthy(nth(0, sb)))) {
			return nil
		} else {
			bi := xaBeA64SwBrInfo(brIns)
			rr := nth(1, bi)
			brOk := func() any {
				if (rr < 0) {
					return true
				} else if alTruthy(xaBeA64SwBrRaw1617P(rr, def1617)) {
					return nil
				} else if ((rr >= 19) && (rr <= 25)) {
					return (alHas(csCopyM, rr) || alHas(renM, rr))
				} else {
					return true
				}
			}()
			if (!alTruthy(brOk)) {
				return nil
			} else {
				brRw := xaBeA64SwSubstR6(brIns, csCopyM, renM, -1)
				tstub := xaBeA64SwBuildDirectStub(teb, csCopyM, renM, 0, def1617)
				if (tstub == nil) {
					return nil
				} else {
					return xaBeA64SwBuildFlatSteps(
						alTail(steps),
						csCopyM,
						renM,
						def1617,
						alCons([]any{nth(1, sb), brRw, tstub}, acc),
					)
				}
			}
		}
	}
}

// Validate and substitute `steps` of an `'inv-split` spec (targeting direct or `'exit2` exits) under `(cs-copy-m, ren-m, def1617)`.
func xaBeA64SwBuildSteps(steps any, csCopyM any, renM any, def1617 any, acc any) any {
	if (steps == nil) {
		return reverse(acc)
	} else {
		st := alHead(steps)
		chk := nth(0, st)
		brIns := nth(1, st)
		teb := nth(2, st)
		sb := xaBeA64SwSubstBodyR6(chk, csCopyM, renM, 0, 536870911, def1617, nil)
		if (!(alTruthy(nth(0, sb)))) {
			return nil
		} else {
			bi := xaBeA64SwBrInfo(brIns)
			rr := nth(1, bi)
			brOk := func() any {
				if (rr < 0) {
					return true
				} else if alTruthy(xaBeA64SwBrRaw1617P(rr, def1617)) {
					return nil
				} else if ((rr >= 19) && (rr <= 25)) {
					return (alHas(csCopyM, rr) || alHas(renM, rr))
				} else {
					return true
				}
			}()
			if (!alTruthy(brOk)) {
				return nil
			} else {
				brRw := xaBeA64SwSubstR6(brIns, csCopyM, renM, -1)
				tstub := func() any {
					if alEq(nth(0, teb), alSym("exit2")) {
						s2 := xaBeA64SwBuildFlatSteps(nth(1, teb), csCopyM, renM, def1617, nil)
						f2 := xaBeA64SwBuildDirectStub(nth(2, teb), csCopyM, renM, 0, def1617)
						if ((s2 == nil) || (f2 == nil)) {
							return nil
						} else {
							return []any{alSym("exit2"), s2, f2}
						}
					} else {
						return xaBeA64SwBuildDirectStub(teb, csCopyM, renM, 0, def1617)
					}
				}()
				if (tstub == nil) {
					return nil
				} else {
					return xaBeA64SwBuildSteps(
						alTail(steps),
						csCopyM,
						renM,
						def1617,
						alCons([]any{nth(1, sb), brRw, tstub}, acc),
					)
				}
			}
		}
	}
}

// Materialize a frameless exit stub (flat list, `'split`, `'exit2`, or `'inv-split`) under `(cs-copy-m, ren-m, forbid-wm, restore-movs, def1617)`.
func xaBeA64SwBuildStubR6(eb any, csCopyM any, renM any, forbidWm any, restoreMovs any, def1617 any) any {
	kind := nth(0, eb)
	if alEq(kind, alSym("split")) {
		chkBody := nth(1, eb)
		brIns := nth(2, eb)
		lfrm := nth(3, eb)
		innerEb := nth(4, eb)
		sb1 := xaBeA64SwSubstBodyR6(chkBody, csCopyM, renM, 0, forbidWm, def1617, nil)
		if (!(alTruthy(nth(0, sb1)))) {
			return nil
		} else {
			chkRw := nth(1, sb1)
			w1 := nth(2, sb1)
			d1617 := nth(3, sb1)
			rm1 := nth(4, sb1)
			bi := xaBeA64SwBrInfo(brIns)
			rr := nth(1, bi)
			brOk := func() any {
				if (rr < 0) {
					return true
				} else if alTruthy(xaBeA64SwBrRaw1617P(rr, d1617)) {
					return nil
				} else if ((rr >= 19) && (rr <= 25)) {
					return ((alHas(csCopyM, rr) || alHas(rm1, rr)) &&
						((w1 & alWrap(alShl(1, xaBeA64SwMapSrc(rr, csCopyM, rm1)))) == 0))
				} else {
					return true
				}
			}()
			if (!alTruthy(brOk)) {
				return nil
			} else {
				brRw := xaBeA64SwSubstR6(brIns, csCopyM, rm1, -1)
				istub := xaBeA64SwBuildDirectStub(innerEb, csCopyM, rm1, w1, d1617)
				if (istub == nil) {
					return nil
				} else {
					return []any{alSym("split"), chkRw, brRw, lfrm, istub, restoreMovs}
				}
			}
		}
	} else if alEq(kind, alSym("exit2")) {
		sts := xaBeA64SwBuildFlatSteps(nth(1, eb), csCopyM, renM, def1617, nil)
		ft := xaBeA64SwBuildDirectStub(nth(2, eb), csCopyM, renM, 0, def1617)
		if ((sts == nil) || (ft == nil)) {
			return nil
		} else {
			return []any{alSym("exit2"), sts, ft}
		}
	} else if alEq(kind, alSym("inv-split")) {
		sts := xaBeA64SwBuildSteps(nth(2, eb), csCopyM, renM, def1617, nil)
		if (sts == nil) {
			return nil
		} else {
			return []any{alSym("inv-split"), nth(1, eb), sts, restoreMovs}
		}
	} else {
		return xaBeA64SwBuildDirectStub(eb, csCopyM, renM, 0, def1617)
	}
}

// Materialize a frameless exit stub (compatibility wrapper without rename map).
func xaBeA64SwBuildStub(eb any, csCopyM any, forbidWm any, sunkMovs any, def1617 any) any {
	return xaBeA64SwBuildStubR6(eb, csCopyM, nil, forbidWm, reverse(sunkMovs), def1617)
}

// Strictly single-block proof that scratch `r` (`x16`/`x17`) is overwritten before being read in `xs` (never crosses labels/branches).
func xaBeA64SwScratchDeadP(xs any, r any, fuel any) any {
	if ((xs == nil) || (fuel <= 0)) {
		return nil
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		if alTruthy(xaBeA64PeepKillsGprP(ins, r)) {
			return true
		} else if alEq(op, alSym("ret")) {
			return true
		} else if (alEq(op, alSym("lbl")) ||
			alEq(op, alSym("b")) ||
			alEq(op, alSym("b-far")) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("bcond-far")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")) ||
			alEq(op, alSym("br")) ||
			alEq(op, alSym("bl")) ||
			alEq(op, alSym("blr"))) {
			return nil
		} else if alTruthy(xaBeA64PeepNotReadsGprP(ins, r)) {
			return xaBeA64SwScratchDeadP(alTail(xs), r, alWrap((fuel - 1)))
		} else {
			return nil
		}
	}
}

// Scan the entry prefix of `rest` for the longest hoistable cut with at least one `'ret`/`'tail`/`'split`/`'exit2`/`'inv-split`
// exit, supporting guaranteed-dead scratch temp renaming (`x10..x15, x8`), up to 2 framed-target prefix branches,
// and crossing at most one cold-branch join `(lbl L_join)` after `nfr >= 1` (keeping `(lbl L_join)` intact in framed body).
// `st` is `(vec full-rest clean-m allow-fr x16-ok x17-ok pro-len)`.
func xaBeA64SwScanPrefixR6(xs any, st any, csCopyM any, renM any, sunkMovs any, forbidWm any, written any, dirty1617 any, def1617 any, nfr any, joinLbl any, joinRev any, pfxAcc any, hasReal any, best any) any {
	if (xs == nil) {
		return best
	} else {
		fullRest := alAt(st, 0)
		cleanM := alAt(st, 1)
		allowFr := alAt(st, 2)
		x16Ok := alAt(st, 3)
		x17Ok := alAt(st, 4)
		proLen := alAt(st, 5)
		ins := alHead(xs)
		r1 := alTail(xs)
		op := alHead(ins)
		bi := xaBeA64SwBrInfo(ins)
		jrev1 := func() any { if (joinLbl == nil) { return nil }; return alCons(ins, joinRev) }()
		if (((nfr >= 1) || (alTruthy(allowFr) && (proLen >= 6))) &&
			(joinLbl == nil) &&
			alEq(op, alSym("lbl")) &&
			alTruthy(xaBeA64PeepLocalLblP(nth(1, ins)))) {
			return xaBeA64SwScanPrefixR6(
				r1,
				st,
				csCopyM,
				renM,
				sunkMovs,
				forbidWm,
				written,
				dirty1617,
				def1617,
				nfr,
				nth(1, ins),
				[]any{ins},
				pfxAcc,
				hasReal,
				best,
			)
		} else if (!(bi == nil)) {
			rr := nth(1, bi)
			tgt := nth(2, bi)
			eb := alGet(cleanM, tgt)
			rrOk := ((!(alTruthy(xaBeA64SwBrRaw1617P(rr, def1617)))) &&
				((rr < 19) || (rr > 25) || alHas(csCopyM, rr) || alHas(renM, rr)))
			renMovs := func() any { if (alLen(renM) == 0) { return nil }; return xaBeA64SwRenRestores(mapKeys(renM), renM, nil) }()
			restores := xaAppendFast(reverse(sunkMovs), renMovs)
			if (!alTruthy(rrOk)) {
				return best
			} else if ((!(eb == nil)) && ((proLen >= 6) || ((nfr == 0) && (alLen(renM) == 0)))) {
				stub := xaBeA64SwBuildStubR6(eb, csCopyM, renM, forbidWm, restores, def1617)
				if (stub == nil) {
					return best
				} else {
					brRw := xaBeA64SwSubstR6(ins, csCopyM, renM, -1)
					pfx1 := alCons([]any{alSym("sw-br"), brRw, tgt, stub}, pfxAcc)
					hr1 := alOr(hasReal, func() any { return (!(alEq(nth(0, eb), alSym("trap")))) })
					ok1617 := alAnd(
						alOr(
							((dirty1617 & 1) == 0),
							func() any {
								return alOr(
									xaBeA64SwScratchDeadP(r1, 16, 10),
									func() any {
										return xaBeA64PeepX16DeadTailP(r1, x16Ok, 12)
									},
								)
							},
						),
						func() any {
							return alOr(((dirty1617 & 2) == 0), func() any { return xaBeA64SwScratchDeadP(r1, 17, 10) })
						},
					)
					nbest := func() any {
						if (alTruthy(hr1) &&
							alTruthy(ok1617) &&
							((joinLbl == nil) || (nfr >= 1) || (xaListLen(jrev1) <= 12))) {
							return []any{
								pfx1,
								restores,
								r1,
								joinLbl,
								func() any { if (joinLbl == nil) { return nil }; return reverse(jrev1) }(),
							}
						} else {
							return best
						}
					}()
					return xaBeA64SwScanPrefixR6(
						r1,
						st,
						csCopyM,
						renM,
						sunkMovs,
						forbidWm,
						written,
						dirty1617,
						def1617,
						nfr,
						joinLbl,
						jrev1,
						pfx1,
						hr1,
						nbest,
					)
				}
			} else if (alTruthy(allowFr) &&
				(proLen >= 6) &&
				(nfr < 2) &&
				alTruthy(xaBeA64PeepLocalLblP(tgt)) &&
				(alTruthy(x16Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 16))) &&
				(alTruthy(x17Ok) || alTruthy(xaBeA64SwLblScratchDeadP(fullRest, tgt, 17)))) {
				brRw := xaBeA64SwSubstR6(ins, csCopyM, renM, -1)
				pfx1 := alCons([]any{alSym("sw-br"), brRw, tgt, []any{alSym("framed"), tgt, restores}}, pfxAcc)
				return xaBeA64SwScanPrefixR6(
					r1,
					st,
					csCopyM,
					renM,
					sunkMovs,
					forbidWm,
					written,
					dirty1617,
					def1617,
					alWrap((nfr + 1)),
					joinLbl,
					jrev1,
					pfx1,
					hasReal,
					best,
				)
			} else {
				return best
			}
		} else if ((nfr == 0) &&
			(joinLbl == nil) &&
			alEq(op, alSym("mov-rr")) &&
			(nth(1, ins) >= 19) &&
			(nth(1, ins) <= 25) &&
			(nth(2, ins) >= 0) &&
			(nth(2, ins) <= 7) &&
			(!(alHas(csCopyM, nth(1, ins)))) &&
			(!(alHas(renM, nth(1, ins)))) &&
			(!(alHas(renM, nth(2, ins)))) &&
			((written & alWrap(alShl(1, nth(2, ins)))) == 0)) {
			return xaBeA64SwScanPrefixR6(
				r1,
				st,
				alPut(csCopyM, nth(1, ins), nth(2, ins)),
				renM,
				alCons(ins, sunkMovs),
				(forbidWm | alWrap(alShl(1, nth(2, ins)))),
				written,
				dirty1617,
				def1617,
				nfr,
				joinLbl,
				jrev1,
				pfxAcc,
				hasReal,
				best,
			)
		} else {
			pi := xaBeA64SwPureInfo(ins)
			if ((pi == nil) ||
				alTruthy(xaBeA64SwRaw1617P(alHead(pi), def1617)) ||
				(!((alHead(pi) & (64768 & (536870911 ^ written))) == 0)) ||
				(!(alTruthy(xaBeA64SwCsReadsOkR6(alHead(pi), csCopyM, renM, 19))))) {
				return best
			} else {
				rm := alHead(pi)
				wm := alTail(pi)
				if ((wm & forbidWm) == 0) {
					rw := xaBeA64SwSubstR6(ins, csCopyM, renM, -1)
					rm1 := xaBeA64SwRenDelDst(ins, wm, renM)
					d16 := func() any { if (!((wm & 65536) == 0)) { return 1 }; return 0 }()
					d17 := func() any { if (!((wm & 131072) == 0)) { return 2 }; return 0 }()
					nd := (dirty1617 | (d16 | d17))
					def1617n := xaBeA64SwNextD1617(def1617, rm, wm)
					return xaBeA64SwScanPrefixR6(
						r1,
						st,
						csCopyM,
						rm1,
						sunkMovs,
						forbidWm,
						(written | wm),
						nd,
						def1617n,
						nfr,
						joinLbl,
						jrev1,
						func() any { if alEq(rw, alSym("drop")) { return pfxAcc }; return alCons(rw, pfxAcc) }(),
						hasReal,
						best,
					)
				} else if ((proLen >= 6) &&
					(!(alEq(op, alSym("movk")))) &&
					(!(alEq(op, alSym("ldp-off")))) &&
					alTruthy(func() any {
						d := nth(1, ins)
						return ((((d >= 0) && (d <= 7)) || ((d >= 19) && (d <= 25))) && (!(alHas(csCopyM, d))))
					}())) {
					d := nth(1, ins)
					tr := func() any { if alHas(renM, d) { return alGet(renM, d) }; return xaBeA64SwPickRen([]any{10, 11, 12, 13, 14, 15, 8}, (written | forbidWm)) }()
					if (tr < 0) {
						return best
					} else {
						rw := xaBeA64SwSubstR6(ins, csCopyM, renM, tr)
						tbit := alWrap(alShl(1, tr))
						return xaBeA64SwScanPrefixR6(
							r1,
							st,
							csCopyM,
							alPut(renM, d, tr),
							sunkMovs,
							(forbidWm | tbit),
							(written | tbit),
							dirty1617,
							def1617,
							nfr,
							joinLbl,
							jrev1,
							func() any { if alEq(rw, alSym("drop")) { return pfxAcc }; return alCons(rw, pfxAcc) }(),
							hasReal,
							best,
						)
					}
				} else {
					return best
				}
			}
		}
	}
}

// Emit flat guard-branch steps `(list chk-rw br-rw direct-stub)` for an `'exit2` block (strictly tail-recursive).
func xaBeA64SwEmitFlatSteps(steps any, cmod any, bodyAcc any, stubsAcc any) any {
	if (steps == nil) {
		return []any{bodyAcc, stubsAcc, cmod}
	} else {
		st := alHead(steps)
		lp := xaCmodLabel(".Lsw_", cmod)
		tlbl := alHead(lp)
		sa1 := xaRevPrepend(nth(2, st), alCons([]any{alSym("lbl"), tlbl}, stubsAcc))
		return xaBeA64SwEmitFlatSteps(
			alTail(steps),
			alTail(lp),
			alCons(xaBeA64SwRetargetBr(nth(1, st), tlbl), xaRevPrepend(nth(0, st), bodyAcc)),
			sa1,
		)
	}
}

// Emit guard-branch steps `(list chk-rw br-rw target-stub)` for `'exit2` / `'inv-split` with stub deduplication.
func xaBeA64SwEmitSteps(steps any, pro any, cmod any, seenM any, bodyAcc any, stubsAcc any) any {
	if (steps == nil) {
		return []any{bodyAcc, stubsAcc, cmod}
	} else {
		st := alHead(steps)
		chk := nth(0, st)
		brIns := nth(1, st)
		tstub := nth(2, st)
		if alHas(seenM, tstub) {
			return xaBeA64SwEmitSteps(
				alTail(steps),
				pro,
				cmod,
				seenM,
				alCons(xaBeA64SwRetargetBr(brIns, alGet(seenM, tstub)), xaRevPrepend(chk, bodyAcc)),
				stubsAcc,
			)
		} else {
			lp := xaCmodLabel(".Lsw_", cmod)
			tlbl := alHead(lp)
			cmod1 := alTail(lp)
			seen1 := alPut(seenM, tstub, tlbl)
			if (pairp(tstub) && alEq(alHead(tstub), alSym("exit2"))) {
				sub := xaBeA64SwEmitFlatSteps(nth(1, tstub), cmod1, []any{[]any{alSym("lbl"), tlbl}}, stubsAcc)
				st1 := xaRevPrepend(nth(2, tstub), nth(0, sub))
				sa1 := xaAppendFast(st1, nth(1, sub))
				return xaBeA64SwEmitSteps(
					alTail(steps),
					pro,
					nth(2, sub),
					seen1,
					alCons(xaBeA64SwRetargetBr(brIns, tlbl), xaRevPrepend(chk, bodyAcc)),
					sa1,
				)
			} else {
				sa1 := xaRevPrepend(tstub, alCons([]any{alSym("lbl"), tlbl}, stubsAcc))
				return xaBeA64SwEmitSteps(
					alTail(steps),
					pro,
					cmod1,
					seen1,
					alCons(xaBeA64SwRetargetBr(brIns, tlbl), xaRevPrepend(chk, bodyAcc)),
					sa1,
				)
			}
		}
	}
}

// Replace the branch target label in a conditional branch instruction (`bcond`/`cbz`/`cbnz`/`tbz`/`tbnz`).
func xaBeA64SwRetargetBr(brIns any, newLbl any) any {
	__xar_case_k := alHead(brIns)
	switch __xar_case_k {
	case alSym("bcond"), alSym("cbz"), alSym("cbnz"):
		return []any{alHead(brIns), nth(1, brIns), newLbl}
	case alSym("tbz"), alSym("tbnz"):
		return []any{alHead(brIns), nth(1, brIns), nth(2, brIns), newLbl}
	default:
		return brIns
	}
}

// Return the 128-bit half vector type for a 32-byte vector type `(vec E 2*N)`, or nil for any other type.
// local
func xaBeA64W256HalfTy(ty any) any {
	if (pairp(ty) && alEq(alHead(ty), alSym("vec"))) {
		vi := xaBeA64VecInfo(ty)
		n := nth(1, vi)
		if ((nth(3, vi) == 32) && (n >= 2) && ((n & 1) == 0)) {
			return []any{alSym("vec"), nth(0, vi), alShr(n, 1)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// True when `op` is a binary vector opcode legalized lane-wise by splitting into two 128-bit NEON ops.
// local
func xaBeA64W256BinP(op any) any {
	return (alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.xor") ||
		alEqual(op, "v.or") ||
		alEqual(op, "v.and") ||
		alEqual(op, "v.min") ||
		alEqual(op, "v.max"))
}

// True when no block parameter in `ps` carries a vector type wider than 16 bytes.
// local
func xaBeA64W256ParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaBeA64VWideTyP(nth(1, alHead(ps)))) {
		return nil
	} else {
		return xaBeA64W256ParamsOkP(alTail(ps))
	}
}

// True when all operands `ops` (flattened through `blk-ref` and `sw-arm`) are non-wide (`<= 16B` type).
// local
func xaBeA64W256OpsNarrowP(ops any, valtbl any) any {
	if (!pairp(ops)) {
		return true
	} else {
		op := alHead(ops)
		tag := func() any { if pairp(op) { return xaAirVOpTag(op) }; return nil }()
		if (alEq(tag, alSym("imm-type")) && alTruthy(xaBeA64VWideTyP(xaAirVOpArg1(op)))) {
			return nil
		} else if (alEq(tag, alSym("var")) && alTruthy(xaBeA64VWideTyP(xaAirVOpType(op, valtbl)))) {
			return nil
		} else if alEq(tag, alSym("blk-ref")) {
			return xaBeA64W256OpsNarrowP(append(nth(2, op), alTail(ops)), valtbl)
		} else if alEq(tag, alSym("sw-arm")) {
			return xaBeA64W256OpsNarrowP(alCons(nth(2, op), alTail(ops)), valtbl)
		} else {
			return xaBeA64W256OpsNarrowP(alTail(ops), valtbl)
		}
	}
}

// True when operand `op` is a variable whose declared type in `valtbl` equals `ty`.
// local
func xaBeA64W256VarTyP(op any, ty any, valtbl any) any {
	return alAnd(
		pairp(op),
		func() any {
			return alAnd(
				alEq(xaAirVOpTag(op), alSym("var")),
				func() any {
					return xaAirTypeEqP(xaAirVOpType(op, valtbl), ty)
				},
			)
		},
	)
}

// True when instruction `ins` either uses no wide vector or is a legalizable 32-byte vector instruction.
// local
func xaBeA64W256InstOkP(ins any, valtbl any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alHead(ds) }; return nil }()
	dty := func() any { if (d0 == nil) { return nil }; return xaAirVDstType(d0) }()
	hasW := alOr(xaBeA64VWideTyP(dty), func() any { return xaBeA64VWideOpsP(args, valtbl) })
	if alEqual(op, "v.zeroupper") {
		return ((ds == nil) && (args == nil))
	} else if (!alTruthy(hasW)) {
		return true
	} else if alEqual(op, "v.broadcast") {
		hty := xaBeA64W256HalfTy(dty)
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasT) { return alTail(args) }; return args }()
		return ((!(hty == nil)) && (xaListLen(rem) == 1) && (!(alTruthy(xaBeA64VWideOpsP(rem, valtbl)))))
	} else if alEqual(op, "v.load") {
		hty := xaBeA64W256HalfTy(dty)
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasT) { return alTail(args) }; return args }()
		return ((!(hty == nil)) && (xaListLen(rem) == 2) && (!(alTruthy(xaBeA64VWideOpsP(rem, valtbl)))))
	} else if alEqual(op, "v.store") {
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasT) { return alTail(args) }; return args }()
		vty := func() any {
			if alTruthy(hasT) {
				return xaAirVOpArg1(alHead(args))
			} else if (xaListLen(rem) >= 3) {
				return xaAirVOpType(nth(2, rem), valtbl)
			} else {
				return nil
			}
		}()
		return alAnd(
			(ds == nil),
			func() any {
				return alAnd(
					(!(xaBeA64W256HalfTy(vty) == nil)),
					func() any {
						return alAnd(
							(xaListLen(rem) == 3),
							func() any {
								return alAnd(
									xaBeA64W256VarTyP(nth(2, rem), vty, valtbl),
									func() any {
										return (!(alTruthy(xaBeA64VWideOpsP([]any{nth(0, rem), nth(1, rem)}, valtbl))))
									},
								)
							},
						)
					},
				)
			},
		)
	} else if alEqual(op, "v.sqrt") {
		return alAnd(
			(!(xaBeA64W256HalfTy(dty) == nil)),
			func() any {
				return alAnd(
					(xaListLen(args) == 1),
					func() any {
						return xaBeA64W256VarTyP(nth(0, args), dty, valtbl)
					},
				)
			},
		)
	} else if alTruthy(xaBeA64W256BinP(op)) {
		return alAnd(
			(!(xaBeA64W256HalfTy(dty) == nil)),
			func() any {
				return alAnd(
					(xaListLen(args) == 2),
					func() any {
						return alAnd(
							xaBeA64W256VarTyP(nth(0, args), dty, valtbl),
							func() any {
								return xaBeA64W256VarTyP(nth(1, args), dty, valtbl)
							},
						)
					},
				)
			},
		)
	} else if alEqual(op, "v.fma") {
		return alAnd(
			(!(xaBeA64W256HalfTy(dty) == nil)),
			func() any {
				return alAnd(
					(xaListLen(args) == 3),
					func() any {
						return alAnd(
							xaBeA64W256VarTyP(nth(0, args), dty, valtbl),
							func() any {
								return alAnd(
									xaBeA64W256VarTyP(nth(1, args), dty, valtbl),
									func() any {
										return xaBeA64W256VarTyP(nth(2, args), dty, valtbl)
									},
								)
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

// Validate instructions `insts[i..n)` of one block for 256->2x128 legalization.
// local
func xaBeA64W256InstsOkP(insts any, i int64, n int64, valtbl any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaBeA64W256InstOkP(alVecRef(insts, i), valtbl)) {
		return xaBeA64W256InstsOkP(insts, alWrap((i + 1)), n, valtbl)
	} else {
		return nil
	}
}

// Validate all blocks `blocks[b..nb)` have narrow params/terminators and only legalizable 32-byte vector ops.
// local
func xaBeA64W256BlksOkP(blocks any, b int64, nb int64, valtbl any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		if (alTruthy(xaBeA64W256ParamsOkP(xaAirBlkParams(blk))) &&
			alTruthy(xaBeA64W256InstsOkP(insts, 0, alLen(insts), valtbl)) &&
			((term == nil) || alTruthy(xaBeA64W256OpsNarrowP(xaAirTermArgs(term), valtbl)))) {
			return xaBeA64W256BlksOkP(blocks, alWrap((b + 1)), nb, valtbl)
		} else {
			return nil
		}
	}
}

// Return the upper-bound operand `lim` of the last `l.le` comparison in vector header `blk`, or nil.
// local
func xaBeA64W256HdrLim(insts any, i int64, n int64, found any) any {
	if (i >= n) {
		return found
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		return xaBeA64W256HdrLim(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (alEqual(op, "l.le") && (xaListLen(args) == 2)) { return nth(1, args) }; return found }(),
		)
	}
}

// True when two parameter lists have the exact same length and element-wise types.
// local
func xaBeA64W256PtysEqP(p1 any, p2 any) any {
	if ((p1 == nil) && (p2 == nil)) {
		return true
	} else if ((p1 == nil) || (p2 == nil)) {
		return nil
	} else if alTruthy(xaAirTypeEqP(nth(1, alHead(p1)), nth(1, alHead(p2)))) {
		return xaBeA64W256PtysEqP(alTail(p1), alTail(p2))
	} else {
		return nil
	}
}

// True when `vz` holds at most one `v.zeroupper` instruction and no other instruction.
// local
func xaBeA64W256VzInstsP(insts any) any {
	n := alLen(insts)
	return ((n == 0) ||
		((n == 1) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(alVecRef(insts, 0))), "v.zeroupper")))
}

// Extract the single target `(name . args)` of a `jump` terminator, or nil.
// local
func xaBeA64W256JmpRef(blk any) any {
	term := xaAirBlkTerm(blk)
	args := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	if ((!(term == nil)) &&
		alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "jump") &&
		(xaListLen(args) == 1) &&
		alTruthy(xaAirOptLoopRefP(alHead(args)))) {
		return alCons(nth(1, alHead(args)), nth(2, alHead(args)))
	} else {
		return nil
	}
}

// True when `h2i`'s predecessors in `preds-m` are strictly `b` and at most `h2`'s single loop body `b2i`.
// local
func xaBeA64W256H2PredsOkP(h2i int64, b int64, blocks any, blkidx any, predsM any) any {
	h2 := alVecRef(blocks, h2i)
	t2 := xaAirBlkTerm(h2)
	a2 := func() any { if (t2 == nil) { return nil }; return xaAirTermArgs(t2) }()
	b2i := func() any {
		if ((!(t2 == nil)) &&
			alEqual(xaAirOptLicmOpstr(xaAirTermOp(t2)), "br") &&
			(xaListLen(a2) == 3) &&
			alTruthy(xaAirOptLoopRefP(nth(1, a2)))) {
			return alGet(blkidx, nth(1, nth(1, a2)))
		} else {
			return nil
		}
	}()
	ps := alGet(predsM, h2i)
	return (alEqual(ps, []any{b}) ||
		(numberp(b2i) && (alEqual(ps, []any{b, b2i}) || alEqual(ps, []any{b2i, b}))))
}

// Position index of operand `op` in header-parameter variable list `vars`, or -1 when absent.
// local
func xaBeA64W256VarIdx(op any, vars any, k int64) any {
	if (vars == nil) {
		return -1
	} else if alEqual(op, alHead(vars)) {
		return k
	} else {
		return xaBeA64W256VarIdx(op, alTail(vars), alWrap((k + 1)))
	}
}

// True when exit argument lists `as4` and `as2` pass the same header-parameter slots (position-by-position)
// or the same outside invariant operands to their shared remainder block.
// local
func xaBeA64W256ExitsMatchP(as4 any, as2 any, h4vs any, h2vs any) any {
	if ((as4 == nil) && (as2 == nil)) {
		return true
	} else if ((as4 == nil) || (as2 == nil)) {
		return nil
	} else {
		p4 := xaBeA64W256VarIdx(alHead(as4), h4vs, 0)
		p2 := xaBeA64W256VarIdx(alHead(as2), h2vs, 0)
		if alTruthy(func() any { if ((p4 >= 0) || (p2 >= 0)) { return (p4 == p2) }; return alEqual(alHead(as4), alHead(as2)) }()) {
			return xaBeA64W256ExitsMatchP(alTail(as4), alTail(as2), h4vs, h2vs)
		} else {
			return nil
		}
	}
}

// Build renaming map `old-param-name -> (var new-param-name)` across parallel parameter lists `ps1` and `ps2`.
// local
func xaBeA64W256ParamVren(ps1 any, ps2 any, m any) any {
	if ((ps1 == nil) || (ps2 == nil)) {
		return m
	} else {
		return xaBeA64W256ParamVren(
			alTail(ps1),
			alTail(ps2),
			alPut(m, xaAirVParamName(alHead(ps1)), []any{alSym("var"), xaAirVParamName(alHead(ps2))}),
		)
	}
}

// True when `h4`'s parameter facts cover `h2`'s parameter facts (modulo `h2 -> h4` parameter renaming).
// local
func xaBeA64W256PfactsOkP(p4s any, p2s any, vren any) any {
	if ((p4s == nil) && (p2s == nil)) {
		return true
	} else if ((p4s == nil) || (p2s == nil)) {
		return nil
	} else {
		f4 := xaAirVParamFacts(alHead(p4s))
		f2 := xaAirOptBwRenFacts(xaAirVParamFacts(alHead(p2s)), vren, nil)
		if alTruthy(xaAirOptLicmFactsSubP(f2, f4)) {
			return xaBeA64W256PfactsOkP(alTail(p4s), alTail(p2s), vren)
		} else {
			return nil
		}
	}
}

// Remove `"lv-avx2"` from block attribute list `attrs`, preserving any other attributes.
// local
func xaBeA64W256DropAvx2Attr(attrs any, acc any) any {
	if (attrs == nil) {
		return reverse(acc)
	} else if alEqual(alHead(attrs), "lv-avx2") {
		return xaBeA64W256DropAvx2Attr(alTail(attrs), acc)
	} else {
		return xaBeA64W256DropAvx2Attr(alTail(attrs), alCons(alHead(attrs), acc))
	}
}

// Validate one `lv-avx2` select block `b` (either preheader-based `p4`/`p2` or CFG-threaded directly to `h4`/`h2`):
// returns `(list b ent4 p2i h2i vzi h0nm hv h4vars mode)` (`mode`: `'direct`, `'pre2`, or `'hdr2`) or nil.
// local
func xaBeA64W256OneSel(b int64, blocks any, blkidx any, predsM any) any {
	blk := alVecRef(blocks, b)
	term := xaAirBlkTerm(blk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	ok0 := alAnd(
		(!(term == nil)),
		func() any {
			return alAnd(
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(term)), "br"),
				func() any {
					return alAnd(
						(xaListLen(targs) == 3),
						func() any {
							return alAnd(xaAirOptLoopRefP(nth(1, targs)), func() any { return xaAirOptLoopRefP(nth(2, targs)) })
						},
					)
				},
			)
		},
	)
	t1i := func() any { if alTruthy(ok0) { return alGet(blkidx, nth(1, nth(1, targs))) }; return nil }()
	t2i := func() any { if alTruthy(ok0) { return alGet(blkidx, nth(1, nth(2, targs))) }; return nil }()
	if (!(numberp(t1i) && numberp(t2i) && (!(t1i == t2i)))) {
		return nil
	} else {
		a1 := nth(2, nth(1, targs))
		a2 := nth(2, nth(2, targs))
		b1 := alVecRef(blocks, t1i)
		b2 := alVecRef(blocks, t2i)
		preP := ((a1 == nil) &&
			(a2 == nil) &&
			(xaAirBlkParams(b1) == nil) &&
			(xaAirBlkParams(b2) == nil) &&
			alEqual(alGet(predsM, t2i), []any{b}))
		j4 := func() any { if alTruthy(preP) { return xaBeA64W256JmpRef(b1) }; return nil }()
		j2 := func() any { if alTruthy(preP) { return xaBeA64W256JmpRef(b2) }; return nil }()
		thrP := alAnd(
			(!alTruthy(preP)),
			func() any {
				return alAnd(
					xaAirOptLicmTagP(xaAirBlkAttrs(b1), "loop-header"),
					func() any {
						return alAnd(
							xaAirOptLicmTagP(xaAirBlkAttrs(b2), "loop-header"),
							func() any {
								return xaBeA64W256H2PredsOkP(t2i, b, blocks, blkidx, predsM)
							},
						)
					},
				)
			},
		)
		h4i := func() any {
			if (!(j4 == nil)) {
				return alGet(blkidx, alHead(j4))
			} else if alTruthy(thrP) {
				return t1i
			} else {
				return nil
			}
		}()
		h2i := func() any {
			if (!(j2 == nil)) {
				return alGet(blkidx, alHead(j2))
			} else if alTruthy(thrP) {
				return t2i
			} else {
				return nil
			}
		}()
		e4 := func() any {
			if (!(j4 == nil)) {
				return alTail(j4)
			} else if alTruthy(thrP) {
				return a1
			} else {
				return nil
			}
		}()
		e2 := func() any {
			if (!(j2 == nil)) {
				return alTail(j2)
			} else if alTruthy(thrP) {
				return a2
			} else {
				return nil
			}
		}()
		h4 := func() any { if (numberp(h4i) && numberp(h2i) && (!(h4i == h2i))) { return alVecRef(blocks, h4i) }; return nil }()
		h2 := func() any { if (h4 == nil) { return nil }; return alVecRef(blocks, h2i) }()
		ht := func() any { if (h4 == nil) { return nil }; return xaAirBlkTerm(h4) }()
		ha := func() any { if (ht == nil) { return nil }; return xaAirTermArgs(ht) }()
		ht2 := func() any { if (h2 == nil) { return nil }; return xaAirBlkTerm(h2) }()
		ha2 := func() any { if (ht2 == nil) { return nil }; return xaAirTermArgs(ht2) }()
		ex2 := func() any {
			if ((!(ht2 == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(ht2)), "br") &&
				(xaListLen(ha2) == 3) &&
				alTruthy(xaAirOptLoopRefP(nth(2, ha2)))) {
				return nth(2, ha2)
			} else {
				return nil
			}
		}()
		vzi := func() any {
			if ((!(ht == nil)) &&
				alEqual(xaAirOptLicmOpstr(xaAirTermOp(ht)), "br") &&
				(xaListLen(ha) == 3) &&
				alTruthy(xaAirOptLoopRefP(nth(2, ha))) &&
				(nth(2, nth(2, ha)) == nil)) {
				return alGet(blkidx, nth(1, nth(2, ha)))
			} else {
				return nil
			}
		}()
		vz := func() any { if (numberp(vzi) && alEqual(alGet(predsM, vzi), []any{h4i})) { return alVecRef(blocks, vzi) }; return nil }()
		jvz := func() any {
			if ((!(vz == nil)) &&
				(xaAirBlkParams(vz) == nil) &&
				alTruthy(xaBeA64W256VzInstsP(xaAirBlkInsts(vz)))) {
				return xaBeA64W256JmpRef(vz)
			} else {
				return nil
			}
		}()
		if ((h2 == nil) || (jvz == nil)) {
			return nil
		} else {
			lim4 := xaBeA64W256HdrLim(xaAirBlkInsts(h4), 0, alLen(xaAirBlkInsts(h4)), nil)
			lim2 := xaBeA64W256HdrLim(xaAirBlkInsts(h2), 0, alLen(xaAirBlkInsts(h2)), nil)
			sameLim := ((!(lim4 == nil)) && alEqual(lim4, lim2))
			h4ps := xaAirBlkParams(h4)
			h2ps := xaAirBlkParams(h2)
			h4vs := xaAirOptLoopParamVars(h4ps, nil)
			h2vs := xaAirOptLoopParamVars(h2ps, nil)
			exOk := alAnd(
				(!(ex2 == nil)),
				func() any {
					return alAnd(
						alEqual(alHead(jvz), nth(1, ex2)),
						func() any {
							return xaBeA64W256ExitsMatchP(alTail(jvz), nth(2, ex2), h4vs, h2vs)
						},
					)
				},
			)
			chainOk := alAnd(
				exOk,
				func() any {
					return alAnd(
						alEqual(e4, e2),
						func() any {
							return alAnd(
								xaBeA64W256PtysEqP(h4ps, h2ps),
								func() any {
									return xaBeA64W256PfactsOkP(h4ps, h2ps, xaBeA64W256ParamVren(h2ps, h4ps, map[any]any{}))
								},
							)
						},
					)
				},
			)
			ent4 := nth(1, targs)
			if alTruthy(sameLim) {
				return []any{
					b,
					ent4,
					func() any { if alTruthy(preP) { return t2i }; return -1 }(),
					h2i,
					vzi,
					alHead(jvz),
					alTail(jvz),
					h4vs,
					alSym("direct"),
				}
			} else if alTruthy(chainOk) {
				return []any{
					b,
					ent4,
					func() any { if alTruthy(preP) { return t2i }; return -1 }(),
					h2i,
					vzi,
					alHead(jvz),
					alTail(jvz),
					h4vs,
					func() any { if alTruthy(preP) { return alSym("pre2") }; return alSym("hdr2") }(),
				}
			} else {
				return nil
			}
		}
	}
}

// Collect validated `lv-avx2` select plans across `blocks[b..nb)`, returning `'bad` on any malformed select.
// local
func xaBeA64W256Sels(blocks any, blkidx any, predsM any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else if alTruthy(xaAirOptLicmTagP(xaAirBlkAttrs(alVecRef(blocks, b)), "lv-avx2")) {
		s := xaBeA64W256OneSel(b, blocks, blkidx, predsM)
		if (s == nil) {
			return alSym("bad")
		} else {
			return xaBeA64W256Sels(blocks, blkidx, predsM, alWrap((b + 1)), nb, alCons(s, acc))
		}
	} else {
		return xaBeA64W256Sels(blocks, blkidx, predsM, alWrap((b + 1)), nb, acc)
	}
}

// Apply the CFG updates for each validated select plan into `bmap` (id -> blk), returning `(bmap . taken)`.
// local
func xaBeA64W256ApplyCfg(sels any, blocks any, valtbl any, bmap any, taken any) any {
	if (sels == nil) {
		return alCons(bmap, taken)
	} else {
		s := alHead(sels)
		b := nth(0, s)
		ent4 := nth(1, s)
		p2i := nth(2, s)
		h2i := nth(3, s)
		vzi := nth(4, s)
		h0nm := nth(5, s)
		hv := nth(6, s)
		h4vs := nth(7, s)
		mode := nth(8, s)
		sblk := alVecRef(blocks, b)
		h2blk := alVecRef(blocks, h2i)
		h2nm := xaAirBlkName(h2blk)
		vzblk := alVecRef(blocks, vzi)
		nsblk := xaAirMkBlk(
			xaAirBlkId(sblk),
			xaAirBlkName(sblk),
			xaAirBlkParams(sblk),
			xaAirBlkInsts(sblk),
			xaAirOptLoopJump(ent4),
			xaBeA64W256DropAvx2Attr(xaAirBlkAttrs(sblk), nil),
		)
		vref := func() any {
			if alEq(mode, alSym("pre2")) {
				return []any{alSym("blk-ref"), xaAirBlkName(alVecRef(blocks, p2i)), h4vs}
			} else if alEq(mode, alSym("hdr2")) {
				return []any{alSym("blk-ref"), h2nm, h4vs}
			} else {
				return []any{alSym("blk-ref"), h0nm, hv}
			}
		}()
		nvz := xaAirMkBlk(
			xaAirBlkId(vzblk),
			xaAirBlkName(vzblk),
			nil,
			[]any{},
			xaAirOptLoopJump(vref),
			xaAirBlkAttrs(vzblk),
		)
		bm1 := alPut(alPut(bmap, b, nsblk), vzi, nvz)
		if (!(alEq(mode, alSym("pre2")))) {
			return xaBeA64W256ApplyCfg(alTail(sels), blocks, valtbl, bm1, taken)
		} else {
			p2blk := alVecRef(blocks, p2i)
			h2ps := xaAirBlkParams(h2blk)
			rn := xaBeA64W256FreshParams(h2ps, valtbl, taken, nil)
			p2ps := alHead(rn)
			p2vs := xaAirOptLoopParamVars(p2ps, nil)
			np2 := xaAirMkBlk(
				xaAirBlkId(p2blk),
				xaAirBlkName(p2blk),
				p2ps,
				xaAirBlkInsts(p2blk),
				xaAirOptLoopJump([]any{alSym("blk-ref"), h2nm, p2vs}),
				xaAirBlkAttrs(p2blk),
			)
			return xaBeA64W256ApplyCfg(alTail(sels), blocks, valtbl, alPut(bm1, p2i, np2), alTail(rn))
		}
	}
}

// Allocate fresh parameter names matching parameter list `ps`, renaming intra-list `len-of` facts: returns `(new-params . taken)`.
// local
func xaBeA64W256FreshParams(ps any, valtbl any, taken any, acc any) any {
	r := xaBeA64W256FreshNames(ps, valtbl, taken, map[any]any{}, nil)
	vren := nth(0, r)
	rps := xaAirOptBwRenDefs(ps, vren, nil)
	return alCons(rps, nth(1, r))
}

// Allocate one fresh `a64w_p_*` name per param in `ps`, populating `vren` (`old -> (var new)`): returns `(vren taken)`.
// local
func xaBeA64W256FreshNames(ps any, valtbl any, taken any, vren any, acc any) any {
	if (ps == nil) {
		return []any{vren, taken}
	} else {
		p := alHead(ps)
		nm := xaAirOptLicmFresh("a64w_p", "_", 0, valtbl, taken)
		return xaBeA64W256FreshNames(
			alTail(ps),
			valtbl,
			alPut(taken, nm, true),
			alPut(vren, xaAirVParamName(p), []any{alSym("var"), nm}),
			alCons(nm, acc),
		)
	}
}

// Emit or reuse `off + 16` for a paired 128-bit load/store: returns `(list off2 insts-rev offm taken)`.
// local
func xaBeA64W256Off16(off any, valtbl any, instsRev any, offm any, taken any) any {
	if (pairp(off) && alEq(xaAirVOpTag(off), alSym("imm-i"))) {
		return []any{[]any{alSym("imm-i"), alWrap((xaAirVOpArg1(off) + 16))}, instsRev, offm, taken}
	} else if alHas(offm, alStr(off)) {
		return []any{alGet(offm, alStr(off)), instsRev, offm, taken}
	} else {
		nm := xaAirOptLicmFresh("a64w_o", "_", 0, valtbl, taken)
		op := []any{alSym("var"), nm}
		ins := xaAirMkInst(
			[]any{[]any{nm, "i64"}},
			"l.add",
			[]any{off, []any{alSym("imm-i"), 16}},
			nil,
			nil,
			nil,
		)
		return []any{op, alCons(ins, instsRev), alPut(offm, alStr(off), op), alPut(taken, nm, true)}
	}
}

// Lookup wide variable pair `(lo . hi)` in `wmap` for operand `op`, or nil if missing.
// local
func xaBeA64W256Get(op any, wmap any) any {
	if (pairp(op) && alEq(xaAirVOpTag(op), alSym("var")) && alHas(wmap, xaAirVOpArg1(op))) {
		return alGet(wmap, xaAirVOpArg1(op))
	} else {
		return nil
	}
}

// Split one instruction `ins` into 128-bit NEON equivalents: returns `(list insts-rev wmap offm taken)` or nil.
// local
func xaBeA64W256SplitOne(ins any, valtbl any, instsRev any, wmap any, offm any, taken any) any {
	op := xaAirOptLicmOpstr(xaAirInstOp(ins))
	ds := xaAirInstDsts(ins)
	args := xaAirInstArgs(ins)
	d0 := func() any { if pairp(ds) { return alHead(ds) }; return nil }()
	dnm := func() any { if (d0 == nil) { return "" }; return xaAirVDstName(d0) }()
	dty := func() any { if (d0 == nil) { return nil }; return xaAirVDstType(d0) }()
	hasW := alOr(xaBeA64VWideTyP(dty), func() any { return xaBeA64VWideOpsP(args, valtbl) })
	if alEqual(op, "v.zeroupper") {
		return []any{instsRev, wmap, offm, taken}
	} else if (!alTruthy(hasW)) {
		return []any{alCons(ins, instsRev), wmap, offm, taken}
	} else if alEqual(op, "v.broadcast") {
		hty := xaBeA64W256HalfTy(dty)
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		src := func() any { if alTruthy(hasT) { return nth(1, args) }; return alHead(args) }()
		n0 := xaAirOptLicmFresh("a64w_b", "_", 0, valtbl, taken)
		i0 := xaAirMkInst(
			[]any{[]any{n0, hty}},
			"v.broadcast",
			[]any{[]any{alSym("imm-type"), hty}, src},
			nil,
			nil,
			nil,
		)
		v0 := []any{alSym("var"), n0}
		return []any{alCons(i0, instsRev), alPut(wmap, dnm, alCons(v0, v0)), offm, alPut(taken, n0, true)}
	} else if alEqual(op, "v.load") {
		hty := xaBeA64W256HalfTy(dty)
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasT) { return alTail(args) }; return args }()
		base := nth(0, rem)
		off := nth(1, rem)
		o16 := xaBeA64W256Off16(off, valtbl, instsRev, offm, taken)
		n0 := xaAirOptLicmFresh("a64w_l", "_", 0, valtbl, nth(3, o16))
		t1 := alPut(nth(3, o16), n0, true)
		n1 := xaAirOptLicmFresh("a64w_h", "_", 0, valtbl, t1)
		i0 := xaAirMkInst(
			[]any{[]any{n0, hty}},
			"v.load",
			[]any{[]any{alSym("imm-type"), hty}, base, off},
			nil,
			nil,
			nil,
		)
		i1 := xaAirMkInst(
			[]any{[]any{n1, hty}},
			"v.load",
			[]any{[]any{alSym("imm-type"), hty}, base, nth(0, o16)},
			nil,
			nil,
			nil,
		)
		return []any{
			alCons(i1, alCons(i0, nth(1, o16))),
			alPut(wmap, dnm, alCons([]any{alSym("var"), n0}, []any{alSym("var"), n1})),
			nth(2, o16),
			alPut(t1, n1, true),
		}
	} else if alEqual(op, "v.store") {
		hasT := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
		rem := func() any { if alTruthy(hasT) { return alTail(args) }; return args }()
		vty := func() any { if alTruthy(hasT) { return xaAirVOpArg1(alHead(args)) }; return xaAirVOpType(nth(2, rem), valtbl) }()
		hty := xaBeA64W256HalfTy(vty)
		vh := xaBeA64W256Get(nth(2, rem), wmap)
		if (vh == nil) {
			return nil
		} else {
			base := nth(0, rem)
			off := nth(1, rem)
			o16 := xaBeA64W256Off16(off, valtbl, instsRev, offm, taken)
			i0 := xaAirMkInst(
				nil,
				"v.store",
				[]any{[]any{alSym("imm-type"), hty}, base, off, alHead(vh)},
				nil,
				nil,
				nil,
			)
			i1 := xaAirMkInst(
				nil,
				"v.store",
				[]any{[]any{alSym("imm-type"), hty}, base, nth(0, o16), alTail(vh)},
				nil,
				nil,
				nil,
			)
			return []any{alCons(i1, alCons(i0, nth(1, o16))), wmap, nth(2, o16), nth(3, o16)}
		}
	} else {
		return xaBeA64W256SplitAlu(op, dnm, dty, args, valtbl, instsRev, wmap, offm, taken)
	}
}

// Split a wide unary (`v.sqrt`), binary (`v.add`..`v.max`), or ternary (`v.fma`) op into two 128-bit NEON ops.
// local
func xaBeA64W256SplitAlu(op any, dnm any, dty any, args any, valtbl any, instsRev any, wmap any, offm any, taken any) any {
	hty := xaBeA64W256HalfTy(dty)
	a := xaBeA64W256Get(nth(0, args), wmap)
	b := func() any { if (xaListLen(args) >= 2) { return xaBeA64W256Get(nth(1, args), wmap) }; return nil }()
	c := func() any { if (xaListLen(args) >= 3) { return xaBeA64W256Get(nth(2, args), wmap) }; return nil }()
	ok := func() any {
		if alEqual(op, "v.sqrt") {
			return (!(a == nil))
		} else if alEqual(op, "v.fma") {
			return ((!(a == nil)) && (!(b == nil)) && (!(c == nil)))
		} else {
			return ((!(a == nil)) && (!(b == nil)))
		}
	}()
	if ((hty == nil) || (!alTruthy(ok))) {
		return nil
	} else {
		n0 := xaAirOptLicmFresh("a64w_l", "_", 0, valtbl, taken)
		t1 := alPut(taken, n0, true)
		n1 := xaAirOptLicmFresh("a64w_h", "_", 0, valtbl, t1)
		a0 := func() any {
			if alEqual(op, "v.sqrt") {
				return []any{alHead(a)}
			} else if alEqual(op, "v.fma") {
				return []any{alHead(a), alHead(b), alHead(c)}
			} else {
				return []any{alHead(a), alHead(b)}
			}
		}()
		a1 := func() any {
			if alEqual(op, "v.sqrt") {
				return []any{alTail(a)}
			} else if alEqual(op, "v.fma") {
				return []any{alTail(a), alTail(b), alTail(c)}
			} else {
				return []any{alTail(a), alTail(b)}
			}
		}()
		i0 := xaAirMkInst([]any{[]any{n0, hty}}, op, a0, nil, nil, nil)
		i1 := xaAirMkInst([]any{[]any{n1, hty}}, op, a1, nil, nil, nil)
		return []any{
			alCons(i1, alCons(i0, instsRev)),
			alPut(wmap, dnm, alCons([]any{alSym("var"), n0}, []any{alSym("var"), n1})),
			offm,
			alPut(t1, n1, true),
		}
	}
}

// Split instructions `insts[i..n)` of one block: returns `(list new-insts-vec wmap taken)` or nil.
// local
func xaBeA64W256SplitInsts(insts any, i int64, n int64, valtbl any, acc any, wmap any, offm any, taken any) any {
	if (i >= n) {
		return []any{xaAirListToVec(reverse(acc)), wmap, taken}
	} else {
		r := xaBeA64W256SplitOne(alVecRef(insts, i), valtbl, acc, wmap, offm, taken)
		if (r == nil) {
			return nil
		} else {
			return xaBeA64W256SplitInsts(
				insts,
				alWrap((i + 1)),
				n,
				valtbl,
				nth(0, r),
				nth(1, r),
				nth(2, r),
				nth(3, r),
			)
		}
	}
}

// Walk RPO block ids `rpo`, splitting all 256-bit instructions in each block into `bmap`: returns `bmap` or nil.
// local
func xaBeA64W256WalkRpo(rpo any, blocks any, valtbl any, bmap any, wmap any, taken any) any {
	if (rpo == nil) {
		return bmap
	} else {
		bid := alHead(rpo)
		blk := func() any { if alHas(bmap, bid) { return alGet(bmap, bid) }; return alVecRef(blocks, bid) }()
		insts := xaAirBlkInsts(blk)
		sr := xaBeA64W256SplitInsts(insts, 0, alLen(insts), valtbl, nil, wmap, map[any]any{}, taken)
		if (sr == nil) {
			return nil
		} else {
			nb := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				nth(0, sr),
				xaAirBlkTerm(blk),
				xaAirBlkAttrs(blk),
			)
			return xaBeA64W256WalkRpo(alTail(rpo), blocks, valtbl, alPut(bmap, bid, nb), nth(1, sr), nth(2, sr))
		}
	}
}

// Materialize updated blocks `0..nb-1` from `bmap` (falling back to original `blocks`) as a list.
// local
func xaBeA64W256OutBlks(blocks any, bmap any, b int64, nb int64, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		return xaBeA64W256OutBlks(
			blocks,
			bmap,
			alWrap((b + 1)),
			nb,
			alCons(func() any { if alHas(bmap, b) { return alGet(bmap, b) }; return alVecRef(blocks, b) }(), acc),
		)
	}
}

// True when any block in `blocks[b..nb)` still defines or uses a vector type wider than 16 bytes.
// local
func xaBeA64W256AnyWideP(blocks any, b int64, nb int64, valtbl any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		if ((!alTruthy(xaBeA64W256ParamsOkP(xaAirBlkParams(blk)))) ||
			alTruthy(xaBeA64W256InstsAnyWideP(insts, 0, alLen(insts), valtbl))) {
			return true
		} else {
			return xaBeA64W256AnyWideP(blocks, alWrap((b + 1)), nb, valtbl)
		}
	}
}

// True when any instruction in `insts[i..n)` still defines or uses a vector type wider than 16 bytes.
// local
func xaBeA64W256InstsAnyWideP(insts any, i int64, n int64, valtbl any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dty := func() any { if pairp(ds) { return xaAirVDstType(alHead(ds)) }; return nil }()
		if (alTruthy(xaBeA64VWideTyP(dty)) || alTruthy(xaBeA64VWideOpsP(xaAirInstArgs(ins), valtbl))) {
			return true
		} else {
			return xaBeA64W256InstsAnyWideP(insts, alWrap((i + 1)), n, valtbl)
		}
	}
}

// Legalize dual-width `lv-avx2` 256-bit vector arms in `fn` into unconditional 2x128-bit NEON loops (chaining to the
// 128-bit tail arm when `lim4 < lim2`), or fall back to `xa-air-opt-lv-avx2-strip-fn` on any unsupported shape.
func xaBeA64NeonW256Fn(fn any) any {
	if (!alTruthy(xaAirOptLvAvx2P(fn))) {
		return fn
	} else {
		blocks := xaAirFnBlocks(fn)
		nb := alLen(blocks)
		blkidx := xaAirFnBlkidx(fn)
		valtbl := xaAirFnValtbl(fn)
		pri := func() any { if (blkidx == nil) { return nil }; return xaAirOptBlksPri(blocks, blkidx) }()
		sels := func() any { if ((!(pri == nil)) && alTruthy(xaBeA64W256BlksOkP(blocks, 0, nb, valtbl))) { return xaBeA64W256Sels(blocks, blkidx, nth(0, pri), 0, nb, nil) }; return alSym("bad") }()
		if (alEq(sels, alSym("bad")) || (sels == nil)) {
			return xaAirOptLvAvx2StripFn(fn)
		} else {
			rw := xaAirOptLvAvx2Names(blocks, 0, nb, map[any]any{})
			cfg := xaBeA64W256ApplyCfg(sels, blocks, valtbl, map[any]any{}, map[any]any{})
			bm2 := xaBeA64W256WalkRpo(nth(1, pri), blocks, valtbl, alHead(cfg), map[any]any{}, alTail(cfg))
			if (bm2 == nil) {
				return xaAirOptLvAvx2StripFn(fn)
			} else {
				f1 := xaAirOptLCfgDce(xaAirOptRebuildFn(fn, xaAirListToVec(xaBeA64W256OutBlks(blocks, bm2, 0, nb, nil))))
				b1 := xaAirFnBlocks(f1)
				n1 := alLen(b1)
				f2 := xaAirOptRebuildFn(
					f1,
					xaAirListToVec(xaAirOptLoopDceBlks(b1, 0, n1, rw, xaAirPwfUses(b1, 0, n1, map[any]any{}), nil)),
				)
				b2 := xaAirFnBlocks(f2)
				if (alTruthy(xaAirOptLoopAttrAnyP(b2, 0, alLen(b2), "lv-avx2")) ||
					alTruthy(xaBeA64W256AnyWideP(b2, 0, alLen(b2), xaAirFnValtbl(f2)))) {
					return xaAirOptLvAvx2StripFn(fn)
				} else {
					return f2
				}
			}
		}
	}
}

// True when `ty` is `(vec f32 4)`.
// local
func xaBeA64FqVf32P(ty any) any {
	return (pairp(ty) &&
		alEq(alHead(ty), alSym("vec")) &&
		alEqual(alStr(nth(1, ty)), "f32") &&
		alEqual(nth(2, ty), 4))
}

// True when `op` is a scalar `f32` producer whose result cannot be an unquieted sNaN.
// local
func xaBeA64FqSf32QuietP(op any) any {
	return (alEqual(op, "l.cvt.f32.f64") ||
		alEqual(op, "l.fadd") ||
		alEqual(op, "l.fsub") ||
		alEqual(op, "l.fmul") ||
		alEqual(op, "l.fdiv") ||
		alEqual(op, "l.fsqrt") ||
		alEqual(op, "l.ffloor") ||
		alEqual(op, "l.fceil") ||
		alEqual(op, "l.ftrunc") ||
		alEqual(op, "l.fma"))
}

// True when `op` is a `(vec f32 4)` op whose result cannot hold an unquieted sNaN.
// local
func xaBeA64FqVf32QuietP(op any) any {
	return (alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.sqrt") ||
		alEqual(op, "v.fma"))
}

// True when `op` is a `(vec f32 4)` binary op whose 2nd operand must be quieted for ARMv8 sNaN-priority parity.
// local
func xaBeA64FqBinP(op any) any {
	return (alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.min") ||
		alEqual(op, "v.max"))
}

// Scan `insts[i..n)` collecting quiet scalar `f32` names in `sqm` and quiet `(vec f32 4)` names in `vqm`.
// local
func xaBeA64FqScanInsts(insts any, i int64, n int64, sqm any, vqm any) any {
	if (i >= n) {
		return alCons(sqm, vqm)
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		d0 := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return alHead(ds) }; return nil }()
		op := func() any { if (d0 == nil) { return "" }; return xaAirOptLicmOpstr(xaAirInstOp(ins)) }()
		dnm := func() any { if (d0 == nil) { return "" }; return nth(0, d0) }()
		dty := func() any { if (d0 == nil) { return nil }; return xaAirVDstType(d0) }()
		args := xaAirInstArgs(ins)
		s1 := func() any { if (alEqual(dty, "f32") && alTruthy(xaBeA64FqSf32QuietP(op))) { return alPut(sqm, dnm, true) }; return sqm }()
		v1 := func() any {
			if (!alTruthy(xaBeA64FqVf32P(dty))) {
				return vqm
			} else if alTruthy(xaBeA64FqVf32QuietP(op)) {
				return alPut(vqm, dnm, true)
			} else if (alEqual(op, "v.broadcast") && pairp(args)) {
				src := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return nth(1, args) }; return alHead(args) }()
				if (pairp(src) &&
					(alEq(xaAirVOpTag(src), alSym("imm-f")) ||
						(alEq(xaAirVOpTag(src), alSym("var")) && alHas(s1, nth(1, src))))) {
					return alPut(vqm, dnm, true)
				} else {
					return vqm
				}
			} else {
				return vqm
			}
		}()
		return xaBeA64FqScanInsts(insts, alWrap((i + 1)), n, s1, v1)
	}
}

// Scan all blocks `blocks[b..nb)` in order to build `(sqm . vqm)` of guaranteed-quiet `f32`/`(vec f32 4)` defs.
// local
func xaBeA64FqScanBlks(blocks any, b int64, nb int64, sqm any, vqm any) any {
	if (b >= nb) {
		return vqm
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		r := xaBeA64FqScanInsts(insts, 0, alLen(insts), sqm, vqm)
		return xaBeA64FqScanBlks(blocks, alWrap((b + 1)), nb, alHead(r), alTail(r))
	}
}

// True when operand `a` is already guaranteed quiet in `vqm`.
// local
func xaBeA64FqOpQuietP(a any, vqm any) any {
	return (pairp(a) && alEq(xaAirVOpTag(a), alSym("var")) && alHas(vqm, nth(1, a)))
}

// True when any instruction in `insts[i..n)` needs an `f32` operand quieted under `vqm`.
// local
func xaBeA64FqNeedInstsP(insts any, i int64, n int64, vqm any) any {
	if (i >= n) {
		return nil
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dty := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstType(alHead(ds)) }; return nil }()
		op := func() any { if alTruthy(xaBeA64FqVf32P(dty)) { return xaAirOptLicmOpstr(xaAirInstOp(ins)) }; return "" }()
		args := xaAirInstArgs(ins)
		hit := alOr(
			alAnd(
				xaBeA64FqBinP(op),
				func() any {
					return ((xaListLen(args) == 2) && (!(alTruthy(xaBeA64FqOpQuietP(nth(1, args), vqm)))))
				},
			),
			func() any {
				return (alEqual(op, "v.fma") &&
					(xaListLen(args) == 3) &&
					((!(alTruthy(xaBeA64FqOpQuietP(nth(1, args), vqm)))) ||
						(!(alTruthy(xaBeA64FqOpQuietP(nth(2, args), vqm))))))
			},
		)
		if alTruthy(hit) {
			return true
		} else {
			return xaBeA64FqNeedInstsP(insts, alWrap((i + 1)), n, vqm)
		}
	}
}

// Collect block ids in `blocks[b..nb)` that need `f32` operand quieting under `vqm`.
// local
func xaBeA64FqNeedBlks(blocks any, b int64, nb int64, vqm any, acc any) any {
	if (b >= nb) {
		return reverse(acc)
	} else {
		insts := xaAirBlkInsts(alVecRef(blocks, b))
		return xaBeA64FqNeedBlks(
			blocks,
			alWrap((b + 1)),
			nb,
			vqm,
			func() any { if alTruthy(xaBeA64FqNeedInstsP(insts, 0, alLen(insts), vqm)) { return alCons(b, acc) }; return acc }(),
		)
	}
}

// Filter predecessor id `drop` out of predecessor list `ps`.
// local
func xaBeA64FqDropPred(ps any, drop int64, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if (alHead(ps) == drop) {
		return xaBeA64FqDropPred(alTail(ps), drop, acc)
	} else {
		return xaBeA64FqDropPred(alTail(ps), drop, alCons(alHead(ps), acc))
	}
}

// Dominating call-free preheader id for loop body `b`, or `b` itself when `b` has no unique outside preheader.
// local
func xaBeA64FqPreId(b int64, predsM any) any {
	ps := alGet(predsM, b)
	if (pairp(ps) && (alTail(ps) == nil) && (!(alHead(ps) == b)) && (!(alHead(ps) == 0))) {
		out := xaBeA64FqDropPred(alGet(predsM, alHead(ps)), b, nil)
		if (pairp(out) && (alTail(out) == nil) && (!(alHead(out) == b)) && (!(alHead(out) == alHead(ps)))) {
			return alHead(out)
		} else {
			return b
		}
	} else {
		return b
	}
}

// Build the 3 instructions materializing `(vec f32 4)` `-0.0f` broadcast: returns `(list var-op insts-list taken)`.
// local
func xaBeA64FqMkNz(valtbl any, taken any) any {
	n0 := xaAirOptLicmFresh("fq_nz", "_", 0, valtbl, taken)
	t0 := alPut(taken, n0, true)
	n1 := xaAirOptLicmFresh("fq_nf", "_", 0, valtbl, t0)
	t1 := alPut(t0, n1, true)
	n2 := xaAirOptLicmFresh("fq_vnz", "_", 0, valtbl, t1)
	t2 := alPut(t1, n2, true)
	vty := []any{alSym("vec"), "f32", 4}
	i0 := xaAirMkInst(
		[]any{[]any{n0, "f64"}},
		"l.bitcast",
		[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("imm-i"), -9223372036854775808}},
		nil,
		nil,
		nil,
	)
	i1 := xaAirMkInst(
		[]any{[]any{n1, "f32"}},
		"l.cvt.f32.f64",
		[]any{[]any{alSym("var"), n0}},
		nil,
		nil,
		nil,
	)
	i2 := xaAirMkInst(
		[]any{[]any{n2, vty}},
		"v.broadcast",
		[]any{[]any{alSym("imm-type"), vty}, []any{alSym("var"), n1}},
		nil,
		nil,
		nil,
	)
	return []any{[]any{alSym("var"), n2}, []any{i0, i1, i2}, t2}
}

// Quiet one `(vec f32 4)` operand `a` via `(v.add a vnz)` memoized in `bqm`: returns `(list opnd insts-rev bqm taken)`.
// local
func xaBeA64FqQuietOne(a any, vnz any, vqm any, valtbl any, acc any, bqm any, taken any) any {
	if alTruthy(xaBeA64FqOpQuietP(a, vqm)) {
		return []any{a, acc, bqm, taken}
	} else if (pairp(a) && alEq(xaAirVOpTag(a), alSym("var")) && alHas(bqm, nth(1, a))) {
		return []any{alGet(bqm, nth(1, a)), acc, bqm, taken}
	} else {
		nm := xaAirOptLicmFresh("fq_v", "_", 0, valtbl, taken)
		vo := []any{alSym("var"), nm}
		ins := xaAirMkInst(
			[]any{[]any{nm, []any{alSym("vec"), "f32", 4}}},
			"v.add",
			[]any{a, vnz},
			nil,
			nil,
			nil,
		)
		bqm1 := func() any { if (pairp(a) && alEq(xaAirVOpTag(a), alSym("var"))) { return alPut(bqm, nth(1, a), vo) }; return bqm }()
		return []any{vo, alCons(ins, acc), bqm1, alPut(taken, nm, true)}
	}
}

// Rewrite instructions `insts[i..n)` of one block using `-0.0f` vector `vnz`: returns `(list new-insts-list taken)`.
// local
func xaBeA64FqRwInsts(insts any, i int64, n int64, vnz any, vqm any, valtbl any, acc any, bqm any, taken any) any {
	if (i >= n) {
		return []any{reverse(acc), taken}
	} else {
		ins := alVecRef(insts, i)
		ds := xaAirInstDsts(ins)
		dty := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstType(alHead(ds)) }; return nil }()
		op := func() any { if alTruthy(xaBeA64FqVf32P(dty)) { return xaAirOptLicmOpstr(xaAirInstOp(ins)) }; return "" }()
		args := xaAirInstArgs(ins)
		if (alTruthy(xaBeA64FqBinP(op)) &&
			(xaListLen(args) == 2) &&
			(!(alTruthy(xaBeA64FqOpQuietP(nth(1, args), vqm))))) {
			q1 := xaBeA64FqQuietOne(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken)
			ni := xaAirMkInst(
				ds,
				op,
				[]any{nth(0, args), nth(0, q1)},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaBeA64FqRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				vnz,
				vqm,
				valtbl,
				alCons(ni, nth(1, q1)),
				nth(2, q1),
				nth(3, q1),
			)
		} else if (alEqual(op, "v.fma") &&
			(xaListLen(args) == 3) &&
			((!(alTruthy(xaBeA64FqOpQuietP(nth(1, args), vqm)))) ||
				(!(alTruthy(xaBeA64FqOpQuietP(nth(2, args), vqm)))))) {
			q1 := xaBeA64FqQuietOne(nth(1, args), vnz, vqm, valtbl, acc, bqm, taken)
			q2 := xaBeA64FqQuietOne(nth(2, args), vnz, vqm, valtbl, nth(1, q1), nth(2, q1), nth(3, q1))
			ni := xaAirMkInst(
				ds,
				op,
				[]any{nth(0, args), nth(0, q1), nth(0, q2)},
				xaAirInstFacts(ins),
				xaAirInstSrc(ins),
				xaAirInstAttrs(ins),
			)
			return xaBeA64FqRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				vnz,
				vqm,
				valtbl,
				alCons(ni, nth(1, q2)),
				nth(2, q2),
				nth(3, q2),
			)
		} else {
			return xaBeA64FqRwInsts(insts, alWrap((i + 1)), n, vnz, vqm, valtbl, alCons(ins, acc), bqm, taken)
		}
	}
}

// Apply `f32` operand quieting across all needed block ids `bids`, hoisting `-0.0f` into preheaders when possible.
// local
func xaBeA64FqApply(bids any, blocks any, predsM any, vqm any, valtbl any, bmap any, pnz any, taken any) any {
	if (bids == nil) {
		return bmap
	} else {
		bid := alHead(bids)
		pid := xaBeA64FqPreId(bid, predsM)
		have := alHas(pnz, pid)
		mk := func() any { if alTruthy(have) { return nil }; return xaBeA64FqMkNz(valtbl, taken) }()
		vnz := func() any { if alTruthy(have) { return alGet(pnz, pid) }; return nth(0, mk) }()
		t1 := func() any { if alTruthy(have) { return taken }; return nth(2, mk) }()
		pnz1 := func() any { if alTruthy(have) { return pnz }; return alPut(pnz, pid, vnz) }()
		bm1 := func() any {
			if (alTruthy(have) || (pid == bid)) {
				return bmap
			} else {
				pb := func() any { if alHas(bmap, pid) { return alGet(bmap, pid) }; return alVecRef(blocks, pid) }()
				pis := xaAirOptVecToRevList(xaAirBlkInsts(pb), 0, alLen(xaAirBlkInsts(pb)), nil)
				npi := xaAirListToVec(append(reverse(pis), nth(1, mk)))
				return alPut(bmap, pid, xaAirMkBlk(
					xaAirBlkId(pb),
					xaAirBlkName(pb),
					xaAirBlkParams(pb),
					npi,
					xaAirBlkTerm(pb),
					xaAirBlkAttrs(pb),
				))
			}
		}()
		blk := func() any { if alHas(bm1, bid) { return alGet(bm1, bid) }; return alVecRef(blocks, bid) }()
		insts := xaAirBlkInsts(blk)
		rw := xaBeA64FqRwInsts(insts, 0, alLen(insts), vnz, vqm, valtbl, nil, map[any]any{}, t1)
		outL := func() any { if ((!alTruthy(have)) && (pid == bid)) { return append(nth(1, mk), nth(0, rw)) }; return nth(0, rw) }()
		nb := xaAirMkBlk(
			xaAirBlkId(blk),
			xaAirBlkName(blk),
			xaAirBlkParams(blk),
			xaAirListToVec(outL),
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		)
		return xaBeA64FqApply(alTail(bids), blocks, predsM, vqm, valtbl, alPut(bm1, bid, nb), pnz1, nth(1, rw))
	}
}

// AArch64-only pre-RA pass quieting non-quiet `(vec f32 4)` second/third operands (`v.add`/`v.sub`/`v.mul`/`v.min`/
// `v.max`/`v.fma`) so `(qNaN, sNaN)` matches scalar widened `fcvt d, s` NaN priority bit-for-bit.
func xaBeA64NeonF32QuietFn(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := alLen(blocks)
	vqm := xaBeA64FqScanBlks(blocks, 0, nb, map[any]any{}, map[any]any{})
	bids := xaBeA64FqNeedBlks(blocks, 0, nb, vqm, nil)
	if (bids == nil) {
		return fn
	} else {
		blkidx := xaAirFnBlkidx(fn)
		pri := func() any { if (blkidx == nil) { return nil }; return xaAirOptBlksPri(blocks, blkidx) }()
		predsM := func() any { if (pri == nil) { return map[any]any{} }; return nth(0, pri) }()
		bmap := xaBeA64FqApply(
			bids,
			blocks,
			predsM,
			vqm,
			xaAirFnValtbl(fn),
			map[any]any{},
			map[any]any{},
			map[any]any{},
		)
		return xaAirOptRebuildFn(fn, xaAirListToVec(xaBeA64W256OutBlks(blocks, bmap, 0, nb, nil)))
	}
}

