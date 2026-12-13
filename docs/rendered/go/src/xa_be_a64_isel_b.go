// [Alien pure view (go) | 105 fns, 0 structs | 2 effectful]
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

// Materialize `sp + off` into GPR rd (using `add rd, sp, #0` for off 0 since `mov` from sp needs the add form).
func xaBeA64EmitSpAddr(rd any, off any, st any) any {
	if (off == 0) {
		return xaBeA64Emit([]any{alSym("add-i"), rd, 31, 0}, st)
	} else {
		return xaBeA64EmitAddOff(rd, 31, off, 17, st)
	}
}

// Normalize an FFI type token (symbol/string/c-fn AST) to a lowercase string or the c-fn AST itself.
func xaBeA64FfiNormTy(ty any) any {
	if symbolp(ty) {
		return stringDowncase(alStr(ty))
	} else if stringp(ty) {
		return stringDowncase(ty)
	} else {
		return ty
	}
}

// Extract the FFI type from a `(name . ty)` (extern/export) or `(name ty)` (callback descriptor) parameter entry.
func xaBeA64FfiParamTy(p any) any {
	if (!pairp(p)) {
		return xaBeA64FfiNormTy(p)
	} else if alTruthy(xaFfiCFnTyP(p)) {
		return p
	} else if alTruthy(xaFfiCFnTyP(alTail(p))) {
		return alTail(p)
	} else if pairp(alTail(p)) {
		return xaBeA64FfiNormTy(alHead(alTail(p)))
	} else {
		return xaBeA64FfiNormTy(alTail(p))
	}
}

// Convert FFI parameter entries of either shape to canonical `(name . ty)` pairs for `xa-ffi-classify-args`.
func xaBeA64FfiCanonParamsLoop(ps any, idx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return alStr(alHead(p)) }; return alCat("a", alStr(idx)) }()
		return xaBeA64FfiCanonParamsLoop(
			alTail(ps),
			alWrap((idx + 1)),
			alCons(alCons(nm, xaBeA64FfiParamTy(p)), acc),
		)
	}
}

// Look up an `extern-c` declaration matching `c-name` inside `exts`, returning its param list or nil.
func xaBeA64FindExternParams(cName any, exts any) any {
	if (exts == nil) {
		return nil
	} else if alEqual(xaFfiExtCSym(alHead(exts)), cName) {
		return xaFfiExtParams(alHead(exts))
	} else {
		return xaBeA64FindExternParams(cName, alTail(exts))
	}
}

// Build a list of FFI type descriptors for `cargs` from `extern-c` metadata or AIR operand types.
func xaBeA64ExtArgTysLoop(cargs any, extPs any, valtbl any, acc any) any {
	if (cargs == nil) {
		return reverse(acc)
	} else {
		op := alHead(cargs)
		ty := func() any {
			if pairp(extPs) {
				return xaBeA64FfiParamTy(alHead(extPs))
			} else {
				oty := xaAirVOpType(op, valtbl)
				if (oty == nil) {
					return "i64"
				} else {
					return oty
				}
			}
		}()
		nextPs := func() any { if pairp(extPs) { return alTail(extPs) }; return nil }()
		return xaBeA64ExtArgTysLoop(alTail(cargs), nextPs, valtbl, alCons(ty, acc))
	}
}

// Classify AArch64 FFI arguments via `xa-ffi-classify-args`, failing closed on unexpected shapes.
func xaBeA64ClassifyArgs(params any, tgtDesc any, nfixed any) any {
	if (params == nil) {
		return nil
	} else {
		td := func() any { if (tgtDesc == nil) { return xaTgtLookup("aarch64-linux") }; return tgtDesc }()
		res := xaFfiClassifyArgs(xaBeA64FfiCanonParamsLoop(params, 0, nil), td, nfixed)
		if (pairp(res) && (xaListLen(res) == xaListLen(params))) {
			return res
		} else {
			panic("xa-be-a64-classify-args: xa-ffi-classify-args returned invalid classification")
		}
	}
}

// Compute the maximum byte offset + slot size across all stack-classified AArch64 C-ABI arguments.
func xaBeA64StackArgBytesLoop(clsList any, appleP any, mx any) any {
	if (clsList == nil) {
		return mx
	} else {
		e := alHead(clsList)
		if alEqual(nth(1, e), "stack") {
			end := alWrap((nth(2, e) + func() any { if alTruthy(appleP) { return nth(3, e) }; return 8 }()))
			return xaBeA64StackArgBytesLoop(
				alTail(clsList),
				appleP,
				func() any { if (end > mx) { return end }; return mx }(),
			)
		} else {
			return xaBeA64StackArgBytesLoop(alTail(clsList), appleP, mx)
		}
	}
}

// Store all stack-spilled `call.ext`/`call.ext.raw` arguments at `[sp + slot]` using scratch x16/x17/d30.
func xaBeA64EmitExtStackArgsLoop(clsList any, cargs any, argTys any, appleP any, nfixed any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if (clsList == nil) {
		return st
	} else {
		e := alHead(clsList)
		idx := nth(0, e)
		cls := nth(1, e)
		off := nth(2, e)
		sz := nth(3, e)
		if (!(alEqual(cls, "stack"))) {
			return xaBeA64EmitExtStackArgsLoop(
				alTail(clsList),
				cargs,
				argTys,
				appleP,
				nfixed,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			op := nth(idx, cargs)
			fty := nth(idx, argTys)
			varP := alAnd(appleP, func() any { return ((nfixed > 0) && (idx >= nfixed)) })
			st1 := func() any {
				if alEqual(fty, "f64") {
					__th_1 := st
					__th_2 := xaBeA64LoadOpFpr(op, 30, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64EmitStoreOff(alSym("d"), 30, 31, off, 17, __th_2)
				} else if alEqual(fty, "f32") {
					if alTruthy(varP) {
						__th_1 := st
						__th_2 := xaBeA64LoadOpFprTyped(op, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
						__th_3 := xaBeA64Emit([]any{alSym("fcvt-ds"), 30, 30}, __th_2)
						return xaBeA64EmitStoreOff(alSym("d"), 30, 31, off, 17, __th_3)
					} else {
						__th_1 := st
						__th_2 := xaBeA64LoadOpFprTyped(op, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
						return xaBeA64EmitStoreOff(alSym("s"), 30, 31, off, 17, __th_2)
					}
				} else {
					wk := func() any {
						if (!alTruthy(appleP)) {
							return alSym("x")
						} else if (sz == 1) {
							return alSym("b")
						} else if (sz == 4) {
							return alSym("w")
						} else {
							return alSym("x")
						}
					}()
					__th_1 := st
					__th_2 := xaBeA64LoadOpGpr(op, 16, locMap, vmap, fr, nil, dataMap, __th_1)
					return xaBeA64EmitStoreOff(wk, 16, 31, off, 17, __th_2)
				}
			}()
			return xaBeA64EmitExtStackArgsLoop(
				alTail(clsList),
				cargs,
				argTys,
				appleP,
				nfixed,
				locMap,
				vmap,
				fr,
				dataMap,
				st1,
			)
		}
	}
}

// Partition register-classified C-ABI arguments into parcopy register pairs and immediate loads.
func xaBeA64ExtRegPairsLoop(clsList any, cargs any, vmap any, locMap any, regPairs any, immRegs any) any {
	if (clsList == nil) {
		return alCons(reverse(regPairs), reverse(immRegs))
	} else {
		e := alHead(clsList)
		idx := nth(0, e)
		cls := nth(1, e)
		slot := nth(2, e)
		if (alEqual(cls, "gpr") || alEqual(cls, "fpr")) {
			op := nth(idx, cargs)
			tag := xaAirVOpTag(op)
			dstReg := func() any { if alEqual(cls, "fpr") { return nth(slot, []any{"d0", "d1", "d2", "d3", "d4", "d5", "d6", "d7"}) }; return nth(slot, []any{"x0", "x1", "x2", "x3", "x4", "x5", "x6", "x7"}) }()
			if alEq(tag, alSym("var")) {
				loc0 := xaBeA64RaLoc(locMap, xaAirRaVmapGet(vmap, xaAirVOpArg1(op)))
				return xaBeA64ExtRegPairsLoop(
					alTail(clsList),
					cargs,
					vmap,
					locMap,
					alCons(alCons(dstReg, loc0), regPairs),
					immRegs,
				)
			} else {
				return xaBeA64ExtRegPairsLoop(
					alTail(clsList),
					cargs,
					vmap,
					locMap,
					regPairs,
					alCons(alCons(dstReg, op), immRegs),
				)
			}
		} else {
			return xaBeA64ExtRegPairsLoop(alTail(clsList), cargs, vmap, locMap, regPairs, immRegs)
		}
	}
}

// Load register-classified C-ABI arguments into `x0..x7` / `d0..d7` via parallel copy.
func xaBeA64EmitExtRegArgs(clsList any, cargs any, locMap any, vmap any, fr any, dataMap any, st any) any {
	pr := xaBeA64ExtRegPairsLoop(clsList, cargs, vmap, locMap, nil, nil)
	regPairs := alHead(pr)
	immRegs := alTail(pr)
	movs := xaBeA64ResolveParcopyFast(regPairs)
	if (pairp(movs) && alEq(alHead(movs), alSym("err"))) {
		panic(alCat("A64 call.ext parcopy error: ", nth(1, movs)))
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitParcopyMovs(movs, fr, __th_1)
		return xaBeA64LoadImmCallArgs(immRegs, locMap, vmap, fr, dataMap, __th_2)
	}
}

// Lower `call.ext` (raw-p=nil) or `call.ext.raw` (raw-p=t) with 0..16 Linux/Apple stack args and one combined 16B-aligned frame.
// Never touches x18; `call.ext.raw` performs zero x28/x27/x26/TC[70056] access.
func xaBeA64EmitCallExt(rawP any, dsts any, args any, locMap any, vmap any, fr any, valtbl any, dataMap any, cmodC any, tgtDesc any, st any) any {
	cName := xaAirVCalleeName(args)
	nfixed := xaAirVOpArg1(nth(1, args))
	cargs := alTail(alTail(args))
	argc := xaListLen(cargs)
	appleP := alAnd((!(tgtDesc == nil)), func() any { return xaTgtAppleP(tgtDesc) })
	ffi := func() any { if (cmodC == nil) { return nil }; return xaCmodFfi(cmodC) }()
	exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
	extPs0 := func() any { if alTruthy(rawP) { return nil }; return xaBeA64FindExternParams(cName, exts) }()
	extPs := func() any { if ((!(extPs0 == nil)) && (xaListLen(extPs0) == argc)) { return extPs0 }; return nil }()
	argTys := xaBeA64ExtArgTysLoop(cargs, extPs, valtbl, nil)
	clsList := xaBeA64ClassifyArgs(argTys, tgtDesc, nfixed)
	rawSpill := xaBeA64StackArgBytesLoop(clsList, appleP, 0)
	spillBytes := func() any { if (rawSpill > 0) { return xaBeA64AlignUp(rawSpill, 16) }; return 0 }()
	fpSegBytes := func() any { if alTruthy(rawP) { return 0 }; return 16 }()
	totalFrame := alWrap((spillBytes + fpSegBytes))
	st1 := func() any { if (totalFrame > 0) { return xaBeA64EmitAddOff(31, 31, alWrap((0 - totalFrame)), 17, st) }; return st }()
	st2 := func() any {
		if alTruthy(rawP) {
			return st1
		} else if (spillBytes <= 504) {
			__th_1 := st1
			__th_2 := xaBeA64Emit([]any{alSym("add-i12"), 17, 28, 17}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 17, 424}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("stp-off"), 16, 29, 31, alDiv(spillBytes, 8)}, __th_3)
			__th_5 := xaBeA64EmitSpAddr(16, spillBytes, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("str-x"), 16, 17, 424}, __th_5)
			return xaBeA64Emit([]any{alSym("stp-off"), 27, 26, 17, 48}, __th_6)
		} else {
			__th_1 := st1
			__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 28, 70056, 17, __th_1)
			__th_3 := xaBeA64EmitStoreOff(alSym("x"), 16, 31, spillBytes, 17, __th_2)
			__th_4 := xaBeA64EmitStoreOff(alSym("x"), 29, 31, alWrap((spillBytes + 8)), 17, __th_3)
			__th_5 := xaBeA64EmitSpAddr(16, spillBytes, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("add-i12"), 17, 28, 17}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("str-x"), 16, 17, 424}, __th_6)
			return xaBeA64Emit([]any{alSym("stp-off"), 27, 26, 17, 48}, __th_7)
		}
	}()
	st3 := func() any {
		__th_1 := st2
		__th_2 := xaBeA64EmitExtStackArgsLoop(
			clsList,
			cargs,
			argTys,
			appleP,
			nfixed,
			locMap,
			vmap,
			fr,
			dataMap,
			__th_1,
		)
		__th_3 := xaBeA64EmitExtRegArgs(clsList, cargs, locMap, vmap, fr, dataMap, __th_2)
		return xaBeA64Emit([]any{alSym("bl"), cName}, __th_3)
	}()
	st4 := func() any {
		if alTruthy(rawP) {
			return st3
		} else if (spillBytes <= 32760) {
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("add-i12"), 17, 28, 17}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldp-off"), 27, 26, 17, 48}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 31, spillBytes}, __th_3)
			return xaBeA64Emit([]any{alSym("str-x"), 16, 17, 424}, __th_4)
		} else {
			__th_1 := st3
			__th_2 := xaBeA64Emit([]any{alSym("add-i12"), 17, 28, 17}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldp-off"), 27, 26, 17, 48}, __th_2)
			__th_4 := xaBeA64EmitLoadOff(alSym("x"), 16, 31, spillBytes, 17, __th_3)
			return xaBeA64EmitStoreOff(alSym("x"), 16, 28, 70056, 17, __th_4)
		}
	}()
	st5 := func() any { if (totalFrame > 0) { return xaBeA64EmitAddOff(31, 31, totalFrame, 17, st4) }; return st4 }()
	if (dsts == nil) {
		return st5
	} else {
		d0 := alHead(dsts)
		dty := xaAirVDstType(d0)
		xloc := xaBeA64VregLoc(xaAirVDstName(d0), locMap, vmap, fr)
		if (alEqual(dty, "f64") || alEqual(dty, "f32")) {
			return xaBeA64StoreFpr(xloc, 0, fr, st5)
		} else {
			return xaBeA64StoreGpr(xloc, 0, st5)
		}
	}
}

// Write tagged nil into RA-scheduled dead GC slots before arena exit to avoid evacuating dead arena objects.
func xaBeA64EmitScrubList(locs any, fr any, st any) any {
	if (locs == nil) {
		return st
	} else {
		xloc := xaBeA64ResolveLoc(alHead(locs), fr)
		return xaBeA64EmitScrubList(
			alTail(locs),
			fr,
			xaBeA64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, st),
		)
	}
}

// Look up the GC locations scheduled for scrubbing at an arena-exit instruction position.
func xaBeA64FindScrubLocs(aePos any, plan any) any {
	if (plan == nil) {
		return nil
	} else if (nth(0, alHead(plan)) == aePos) {
		return nth(1, alHead(plan))
	} else {
		return xaBeA64FindScrubLocs(aePos, alTail(plan))
	}
}

// Copy evacuated multi-value results from GC staging slots into `h.arena.exit` destinations.
func xaBeA64MoveStageToDsts(dsts any, idx any, argc any, fr any, locMap any, vmap any, st any) any {
	if (dsts == nil) {
		return st
	} else {
		d := alHead(dsts)
		xloc := xaBeA64VregLoc(xaAirVDstName(d), locMap, vmap, fr)
		st1 := func() any { if (idx < argc) { return xaBeA64MovXloc(xloc, alCons(alSym("mem"), xaBeA64StageSlotOff(fr, idx)), fr, st) }; return xaBeA64StoreConstXloc(xloc, []any{alSym("imm-nil")}, nil, nil, st) }()
		return xaBeA64MoveStageToDsts(alTail(dsts), alWrap((idx + 1)), argc, fr, locMap, vmap, st1)
	}
}

// Lower `h.arena.exit`: scrub dead arena slots and call `rt_arena_exit` (single) or stage + `rt_arena_exit_mv` (multi).
func xaBeA64EmitArenaExit(dsts any, args any, ipos any, raRes any, locMap any, vmap any, fr any, dataMap any, st any) any {
	nd := xaListLen(dsts)
	slocs := xaBeA64FindScrubLocs(ipos, xaAirRaResScrubPlan(raRes))
	if (nd <= 1) {
		st1 := func() any { if pairp(args) { return xaBeA64LoadOpGpr(alHead(args), 0, locMap, vmap, fr, nil, dataMap, st) }; return xaBeA64Emit([]any{alSym("movz"), 0, 7, 0}, st) }()
		st2 := xaBeA64EmitScrubList(slocs, fr, st1)
		st3 := xaBeA64Emit([]any{alSym("bl"), "rt_arena_exit"}, st2)
		if (nd == 1) {
			return xaBeA64StoreGpr(xaBeA64VregLoc(xaAirVDstName(alHead(dsts)), locMap, vmap, fr), 0, st3)
		} else {
			return st3
		}
	} else {
		argc := xaListLen(args)
		__th_1 := st
		__th_2 := xaBeA64StageArgsLoop(args, 0, xaBeA64FrStageStart(fr), locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeA64EmitScrubList(slocs, fr, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("bl"), "rt_arena_exit_mv"}, __th_3)
		__th_5 := xaBeA64MoveStageToDsts(dsts, 0, argc, fr, locMap, vmap, __th_4)
		return xaBeA64ScrubStageSlots(argc, fr, __th_5)
	}
}

// Lower `h.catch.enter`: push a 32-byte catch frame (prev, x29, sp, handler-pc) onto the
// thread-context catch stack (`[x28 + 208]`) with overflow trap to `rt_err_catch_depth`.
func xaBeA64EmitCatchEnter(args any, blkLblMap any, bmap any, st any) any {
	bref := alHead(args)
	hbid := alGet(bmap, xaAirVOpArg1(bref))
	hlbl := xaBeA64BlockLabel(blkLblMap, hbid)
	lzR := xaBeA64NewLbl(".Lctz_", st)
	lzer := alHead(lzR)
	lpR := xaBeA64NewLbl(".Lctp_", alTail(lzR))
	lpush := alHead(lpR)
	leR := xaBeA64NewLbl(".Lcte_", alTail(lpR))
	lerr := alHead(leR)
	__th_1 := alTail(leR)
	__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 1, 28, 208}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("cbz"), 1, lzer}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("add-i"), 2, 1, 32}, __th_3)
	__th_5 := xaBeA64EmitAddOff(0, 28, 63392, 17, __th_4)
	__th_6 := xaBeA64Emit([]any{alSym("cmp-r"), 2, 0}, __th_5)
	__th_7 := xaBeA64Emit([]any{alSym("bcond"), "cs", lerr}, __th_6)
	__th_8 := xaBeA64EmitCold([]any{alSym("lbl"), lerr}, __th_7)
	__th_9 := xaBeA64EmitCold([]any{alSym("bl"), "rt_err_catch_depth"}, __th_8)
	__th_10 := xaBeA64EmitCold([]any{alSym("brk"), 0}, __th_9)
	__th_11 := xaBeA64Emit([]any{alSym("b"), lpush}, __th_10)
	__th_12 := xaBeA64Emit([]any{alSym("lbl"), lzer}, __th_11)
	__th_13 := xaBeA64EmitAddOff(2, 28, 8704, 17, __th_12)
	__th_14 := xaBeA64Emit([]any{alSym("lbl"), lpush}, __th_13)
	__th_15 := xaBeA64Emit([]any{alSym("stp-off"), 1, 29, 2, 0}, __th_14)
	__th_16 := xaBeA64Emit([]any{alSym("mov-rr"), 0, 31}, __th_15)
	__th_17 := xaBeA64Emit([]any{alSym("adr-lbl"), 16, hlbl}, __th_16)
	__th_18 := xaBeA64Emit([]any{alSym("stp-off"), 0, 16, 2, 2}, __th_17)
	return xaBeA64Emit([]any{alSym("str-x"), 2, 28, 208}, __th_18)
}

// Scalar FP & Conversions
// Lower 3-address scalar FP binary ops (`l.fadd/fsub/fmul/fdiv`), promoting f32 through f64 to match x64 semantics.
func xaBeA64EmitFprBinop(ffOp any, dstXloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any, ety any, f32P any) any {
	dx := xaBeA64OpFprId(dstXloc)
	aXloc := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr) }; return nil }()
	bXloc := func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr) }; return nil }()
	ax := func() any { if (aXloc == nil) { return -1 }; return xaBeA64OpFprId(aXloc) }()
	bx := func() any { if (bXloc == nil) { return -1 }; return xaBeA64OpFprId(bXloc) }()
	rD := func() any { if (dx >= 0) { return dx }; return 30 }()
	sameAb := ((ax >= 0) && (bx >= 0) && (ax == bx) && alEq(xaAirVOpTag(opA), alSym("var")))
	ra := func() any {
		if ((ax >= 0) && (!alTruthy(f32P))) {
			return ax
		} else if (rD == 30) {
			return 31
		} else {
			return 30
		}
	}()
	s0 := func() any { if ((ax >= 0) && (!alTruthy(f32P))) { return st }; return xaBeA64LoadOpFprTyped(opA, ety, ra, locMap, vmap, fr, dataMap, st) }()
	rb := func() any {
		if alTruthy(sameAb) {
			return ra
		} else if ((bx >= 0) && (!alTruthy(f32P))) {
			return bx
		} else {
			if (ra == 31) {
				return 30
			} else {
				return 31
			}
		}
	}()
	s1 := func() any { if (alTruthy(sameAb) || ((bx >= 0) && (!alTruthy(f32P)))) { return s0 }; return xaBeA64LoadOpFprTyped(opB, ety, rb, locMap, vmap, fr, dataMap, s0) }()
	s2 := func() any {
		if alTruthy(f32P) {
			s1a := xaBeA64Emit([]any{alSym("fcvt-ds"), ra, ra}, s1)
			s1b := func() any { if alTruthy(sameAb) { return s1a }; return xaBeA64Emit([]any{alSym("fcvt-ds"), rb, rb}, s1a) }()
			__th_1 := s1b
			__th_2 := xaBeA64Emit([]any{ffOp, rD, ra, rb}, __th_1)
			return xaBeA64Emit([]any{alSym("fcvt-sd"), rD, rD}, __th_2)
		} else {
			return xaBeA64Emit([]any{ffOp, rD, ra, rb}, s1)
		}
	}()
	return xaBeA64StoreFpr(dstXloc, rD, fr, s2)
}

// Find the allocated FPR of an AIR operand, or report that it needs materialization.
func xaBeA64OpFprReg(op any, locMap any, vmap any, fr any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
	} else {
		return -1
	}
}

// Feed allocated operands directly to FMADD or FMSUB (`sub-p` selects `fmsub-*`). Use d30/d31 for
// missing inputs and borrow a third register only when all inputs and the result lack registers.
func xaBeA64EmitFmaOp(subP any, dstXloc any, d0Ty any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	f32P := alEqual(alStr(d0Ty), "f32")
	ety := func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()
	opc := func() any {
		if (alTruthy(subP) && alTruthy(f32P)) {
			return alSym("fmsub-s")
		} else if alTruthy(subP) {
			return alSym("fmsub-d")
		} else if alTruthy(f32P) {
			return alSym("fmadd-s")
		} else {
			return alSym("fmadd-d")
		}
	}()
	dx := xaBeA64OpFprId(dstXloc)
	ax := xaBeA64OpFprReg(opA, locMap, vmap, fr)
	bx := xaBeA64OpFprReg(opB, locMap, vmap, fr)
	cx := xaBeA64OpFprReg(opC, locMap, vmap, fr)
	rD := func() any { if (dx >= 0) { return dx }; return 30 }()
	ra := func() any { if (ax >= 0) { return ax }; return 30 }()
	rb := func() any {
		if (bx >= 0) {
			return bx
		} else if (ax < 0) {
			return 31
		} else {
			return 30
		}
	}()
	borrowP := ((cx < 0) && (ax < 0) && (bx < 0) && (dx < 0))
	rc := func() any {
		if (cx >= 0) {
			return cx
		} else if ((ax >= 0) && (bx >= 0)) {
			return 30
		} else if ((ax >= 0) || (bx >= 0)) {
			return 31
		} else if alTruthy(borrowP) {
			return xaBeA64PickFprTemp([]any{30, 31})
		} else {
			return dx
		}
	}()
	tmp1 := xaBeA64FrTmp1(fr)
	s0 := func() any { if alTruthy(borrowP) { return xaBeA64FprSaveSt(fr, 29, tmp1, rc, st) }; return st }()
	s1 := func() any { if (ax < 0) { return xaBeA64LoadOpFprTyped(opA, ety, ra, locMap, vmap, fr, dataMap, s0) }; return s0 }()
	s2 := func() any { if (bx < 0) { return xaBeA64LoadOpFprTyped(opB, ety, rb, locMap, vmap, fr, dataMap, s1) }; return s1 }()
	s3 := func() any { if (cx < 0) { return xaBeA64LoadOpFprTyped(opC, ety, rc, locMap, vmap, fr, dataMap, s2) }; return s2 }()
	s4 := xaBeA64Emit([]any{opc, rD, ra, rb, rc}, s3)
	s5 := func() any { if alTruthy(borrowP) { return xaBeA64FprRestSt(fr, rc, 29, tmp1, s4) }; return s4 }()
	return xaBeA64StoreFpr(dstXloc, rD, fr, s5)
}

// Feed allocated operands directly to FMADD (`a * b + c`).
func xaBeA64EmitFma(dstXloc any, d0Ty any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	return xaBeA64EmitFmaOp(nil, dstXloc, d0Ty, opA, opB, opC, locMap, vmap, fr, dataMap, st)
}

// Convert directly from an allocated FP source, materializing only spilled or immediate operands.
func xaBeA64EmitFcvt(opc any, ety any, dst any, op any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeA64OpFprId(dst)
	rd := func() any { if (dx >= 0) { return dx }; return 30 }()
	sx := xaBeA64OpFprReg(op, locMap, vmap, fr)
	rs := func() any { if (sx >= 0) { return sx }; return rd }()
	s0 := func() any { if (sx >= 0) { return st }; return xaBeA64LoadOpFprTyped(op, ety, rs, locMap, vmap, fr, dataMap, st) }()
	return xaBeA64StoreFpr(dst, rd, fr, xaBeA64Emit([]any{opc, rd, rs}, s0))
}

// Widen the low 16 input bits with baseline FCVT, which preserves a NaN's sign and quieted payload.
// local
func xaBeA64EmitF16Widen(dst any, op any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeA64OpFprId(dst)
	rd := func() any { if (dx >= 0) { return dx }; return 30 }()
	sx := xaBeA64OpGprReg(op, locMap, vmap, fr)
	rs := func() any { if (sx >= 0) { return sx }; return 16 }()
	s0 := func() any { if (sx >= 0) { return st }; return xaBeA64LoadOpGpr(op, rs, locMap, vmap, fr, nil, dataMap, st) }()
	__th_1 := s0
	__th_2 := xaBeA64Emit([]any{alSym("fmov-sx"), rd, rs}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("fcvt-sh"), rd, rd}, __th_2)
	return xaBeA64StoreFpr(dst, rd, fr, __th_3)
}

// Narrow with one IEEE rounding, replacing every unordered input with the positive canonical half NaN.
// local
func xaBeA64EmitF16Narrow(dst any, op any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeA64OpGprId(dst)
	rd := func() any { if (dx >= 0) { return dx }; return 16 }()
	rc := func() any { if (rd == 17) { return 16 }; return 17 }()
	sx := xaBeA64OpFprReg(op, locMap, vmap, fr)
	rs := func() any { if (sx >= 0) { return sx }; return 30 }()
	s0 := func() any { if (sx >= 0) { return st }; return xaBeA64LoadOpFprTyped(op, "f32", rs, locMap, vmap, fr, dataMap, st) }()
	__th_1 := s0
	__th_2 := xaBeA64Emit([]any{alSym("fcmp-s"), rs, rs}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("fcvt-hs"), 30, rs}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("v-umov-h"), rd, 30, 0}, __th_3)
	__th_5 := xaBeA64Emit([]any{alSym("movz"), rc, 32256, 0}, __th_4)
	__th_6 := xaBeA64Emit([]any{alSym("csel"), rd, rc, rd, "vs"}, __th_5)
	return xaBeA64StoreGpr(dst, rd, __th_6)
}

// Emit `fcmp-d` (promoting f32 operands via `fcvt-ds`) into NZCV flags and return the normalized predicate.
func xaBeA64EmitFcmpFlags(args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hasPred := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym")))
	pred0 := func() any { if alTruthy(hasPred) { return stringDowncase(xaAirVOpArg1(alHead(args))) }; return "eq" }()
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
	rem := func() any { if alTruthy(hasPred) { return alTail(args) }; return args }()
	opA := nth(0, rem)
	opB := nth(1, rem)
	f32P := alOr(
		xaAirVTypeIsP(xaAirVOpType(opA, valtbl), "f32"),
		func() any {
			return xaAirVTypeIsP(xaAirVOpType(opB, valtbl), "f32")
		},
	)
	ax := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
	bx := func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
	la := func() any { if ((ax >= 0) && (!alTruthy(f32P))) { return ax }; return 30 }()
	rb := func() any { if ((bx >= 0) && (!alTruthy(f32P))) { return bx }; return 31 }()
	s0 := func() any {
		if (la == 30) {
			return xaBeA64LoadOpFprTyped(
				opA,
				func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
				30,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			return st
		}
	}()
	s0b := func() any { if alTruthy(f32P) { return xaBeA64Emit([]any{alSym("fcvt-ds"), 30, 30}, s0) }; return s0 }()
	s1 := func() any {
		if (rb == 31) {
			return xaBeA64LoadOpFprTyped(
				opB,
				func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
				31,
				locMap,
				vmap,
				fr,
				dataMap,
				s0b,
			)
		} else {
			return s0b
		}
	}()
	__th_1 := func() any { if alTruthy(f32P) { return xaBeA64Emit([]any{alSym("fcvt-ds"), 31, 31}, s1) }; return s1 }()
	__th_2 := xaBeA64Emit([]any{alSym("fcmp-d"), la, rb}, __th_1)
	return alCons(pred, __th_2)
}

// Map IEEE-754 float predicates representable by a single ARMv8 condition code after `fcmp-d` (all except `ueq`/`one`).
func xaBeA64FcmpSingleCc(pred any) any {
	if (alEqual(pred, "oeq") || alEqual(pred, "eq")) {
		return "eq"
	} else if (alEqual(pred, "une") || alEqual(pred, "ne")) {
		return "ne"
	} else if (alEqual(pred, "olt") || alEqual(pred, "lt")) {
		return "mi"
	} else if (alEqual(pred, "ole") || alEqual(pred, "le")) {
		return "ls"
	} else if (alEqual(pred, "ogt") || alEqual(pred, "gt")) {
		return "gt"
	} else if (alEqual(pred, "oge") || alEqual(pred, "ge")) {
		return "ge"
	} else if alEqual(pred, "ult") {
		return "lt"
	} else if alEqual(pred, "ule") {
		return "le"
	} else if alEqual(pred, "ugt") {
		return "hi"
	} else if alEqual(pred, "uge") {
		return "pl"
	} else if alEqual(pred, "ord") {
		return "vc"
	} else if alEqual(pred, "uno") {
		return "vs"
	} else {
		return nil
	}
}

// Materialize an IEEE-754 floating-point comparison to 0/1 via `cset` (combining two `cset`s for `ueq`/`one`).
func xaBeA64EmitFcmp(dstXloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	res := xaBeA64EmitFcmpFlags(args, valtbl, locMap, vmap, fr, dataMap, st)
	pred := alHead(res)
	s0 := alTail(res)
	dg := xaBeA64OpGprId(dstXloc)
	rD := func() any { if (dg >= 0) { return dg }; return 16 }()
	cc1 := xaBeA64FcmpSingleCc(pred)
	s1 := func() any {
		if (!(cc1 == nil)) {
			return xaBeA64Emit([]any{alSym("cset"), rD, cc1}, s0)
		} else if alEqual(pred, "ueq") {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("cset"), 17, "eq"}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cset"), rD, "vs"}, __th_2)
			return xaBeA64Emit([]any{alSym("orr-r"), rD, rD, 17}, __th_3)
		} else {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("cset"), 17, "mi"}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cset"), rD, "gt"}, __th_2)
			return xaBeA64Emit([]any{alSym("orr-r"), rD, rD, 17}, __th_3)
		}
	}()
	return xaBeA64StoreGpr(dstXloc, rD, s1)
}

// Parse leading decimal digits from `s` starting at `i` until `.` or end of string.
// local
func xaBeA64ParseMajorLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaBeA64ParseMajorLoop(s, alWrap((i + 1)), n, alWrap((alWrap((acc * 10)) + alWrap((c - 48)))))
		} else {
			return acc
		}
	}
}

// Extract the major version integer from a packed `major<<16|...` minos int or `"major.minor..."` string (default 17).
func xaBeA64MinosMajor(v any) any {
	if (v == nil) {
		return 17
	} else if numberp(v) {
		if (v > 0) {
			return alShr(v, 16)
		} else {
			return 17
		}
	} else if (stringp(v) && (alLen(v) > 0)) {
		return xaBeA64ParseMajorLoop(v, 0, alLen(v), 0)
	} else {
		return 17
	}
}

// Return `mt-opts` with slot 6 (`a64-lse-mode`: `'on` or `'off`) set when `lse-mode` is non-nil; else `mo` unchanged.
func xaBeA64MtOptsWithLse(mo any, lseMode any) any {
	if (lseMode == nil) {
		return mo
	} else {
		strictC := func() any { if pairp(mo) { return xaNthSafe(7, mo) }; return nil }()
		dpMode := func() any { if pairp(mo) { return xaNthSafe(8, mo) }; return nil }()
		base := []any{
			func() any { if pairp(mo) { return xaNthSafe(0, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(1, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(2, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(3, mo) }; return "" }(),
			func() any { if pairp(mo) { return xaNthSafe(4, mo) }; return 0 }(),
			func() any { if pairp(mo) { return xaNthSafe(5, mo) }; return 0 }(),
			func() any { if alEq(lseMode, alSym("off")) { return alSym("off") }; return alSym("on") }(),
		}
		if (!(dpMode == nil)) {
			return xaAppendFast(base, []any{strictC, dpMode})
		} else if (strictC == nil) {
			return base
		} else {
			return xaAppendFast(base, []any{strictC})
		}
	}
}

// Return `mt-opts` with slot 8 (`a64-dotprod-mode`: `'on` or `'off`) set when `dp-mode` is non-nil; else `mo`.
func xaBeA64MtOptsWithDotprod(mo any, dpMode any) any {
	if (dpMode == nil) {
		return mo
	} else {
		return []any{
			func() any { if pairp(mo) { return xaNthSafe(0, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(1, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(2, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(3, mo) }; return "" }(),
			func() any { if pairp(mo) { return xaNthSafe(4, mo) }; return 0 }(),
			func() any { if pairp(mo) { return xaNthSafe(5, mo) }; return 0 }(),
			func() any { if pairp(mo) { return xaNthSafe(6, mo) }; return nil }(),
			func() any { if pairp(mo) { return xaNthSafe(7, mo) }; return nil }(),
			func() any { if alEq(dpMode, alSym("off")) { return alSym("off") }; return alSym("on") }(),
		}
	}
}

// Return `cmod` with ARMv8.2-A `+dotprod` override (`'on`/`'off`) stored in `mt-opts` slot 8 when `dp-mode` is non-nil.
func xaBeA64CmodWithDotprod(cmod any, dpMode any) any {
	if ((dpMode == nil) || (cmod == nil)) {
		return cmod
	} else {
		cf := xaCmodCflags(cmod)
		mo1 := xaBeA64MtOptsWithDotprod(xaCmodMtOpts(cmod), dpMode)
		return xaCmodSetCflags(cmod, xaCflagsWithMt(cf, mo1))
	}
}

// Return `cmod` with ARMv8.1-A LSE override (`'on`/`'off`) stored in `mt-opts` slot 6 when `lse-mode` is non-nil.
func xaBeA64CmodWithLse(cmod any, lseMode any) any {
	if ((lseMode == nil) || (cmod == nil)) {
		return cmod
	} else {
		cf := xaCmodCflags(cmod)
		mo1 := xaBeA64MtOptsWithLse(xaCmodMtOpts(cmod), lseMode)
		return xaCmodSetCflags(cmod, xaCflagsWithMt(cf, mo1))
	}
}

// Return true when `cmod` should emit ARMv8.1-A LSE atomics (explicit `--a64-lse`/`--no-a64-lse`, else auto on
// Darwin, iOS-sim, and iOS with `minos >= 16`; iOS `< 16` and Linux/Android default to ARMv8.0 LL/SC).
func xaBeA64UseLseP(cmod any) any {
	if (cmod == nil) {
		return nil
	} else {
		mo := xaCmodMtOpts(cmod)
		mode := func() any { if pairp(mo) { return xaNthSafe(6, mo) }; return nil }()
		if alEq(mode, alSym("off")) {
			return nil
		} else if (!(mode == nil)) {
			return true
		} else {
			td := xaCmodTargetDesc(cmod)
			if (td == nil) {
				return nil
			} else {
				os := xaTgtOs(td)
				if (alEqual(os, "darwin") || alEqual(os, "ios-sim")) {
					return true
				} else if alEqual(os, "ios") {
					return (xaBeA64MinosMajor(func() any { if pairp(mo) { return xaNthSafe(4, mo) }; return nil }()) >= 16)
				} else {
					return nil
				}
			}
		}
	}
}

// Scan argv tail after `--` for `--a64-lse` (`'on`) / `--no-a64-lse` (`'off`), skipping value-taking object flags;
// last flag wins, else `nil`.
func xaBeA64CliLseAfterDdP(argv any, seenDd any, mode any) any {
	if (!pairp(argv)) {
		return mode
	} else {
		a := alHead(argv)
		rest := alTail(argv)
		if (!alTruthy(seenDd)) {
			return xaBeA64CliLseAfterDdP(rest, alEqual(a, "--"), mode)
		} else if alEqual(a, "--a64-lse") {
			return xaBeA64CliLseAfterDdP(rest, true, alSym("on"))
		} else if alEqual(a, "--no-a64-lse") {
			return xaBeA64CliLseAfterDdP(rest, true, alSym("off"))
		} else if alTruthy(xaFfiCliObjValFlagP(a)) {
			if pairp(rest) {
				return xaBeA64CliLseAfterDdP(alTail(rest), true, mode)
			} else {
				return mode
			}
		} else {
			return xaBeA64CliLseAfterDdP(rest, true, mode)
		}
	}
}

// Return `'on`, `'off`, or `nil` based on `--a64-lse` / `--no-a64-lse` after `--` in compiler process argv.
// !caps: (!io !try)
func xaBeA64CliLseP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && pairp(alVecRef(r, 1))) {
		return xaBeA64CliLseAfterDdP(alTail(alVecRef(r, 1)), nil, nil)
	} else {
		return nil
	}
}

// Scan argv tail after `--` for `--a64-dotprod` (`'on`) / `--no-a64-dotprod` (`'off`), skipping value flags.
// local
func xaBeA64CliDpAfterDdP(argv any, seenDd any, mode any) any {
	if (!pairp(argv)) {
		return mode
	} else {
		a := alHead(argv)
		rest := alTail(argv)
		if (!alTruthy(seenDd)) {
			return xaBeA64CliDpAfterDdP(rest, alEqual(a, "--"), mode)
		} else if alEqual(a, "--a64-dotprod") {
			return xaBeA64CliDpAfterDdP(rest, true, alSym("on"))
		} else if alEqual(a, "--no-a64-dotprod") {
			return xaBeA64CliDpAfterDdP(rest, true, alSym("off"))
		} else if alTruthy(xaFfiCliObjValFlagP(a)) {
			if pairp(rest) {
				return xaBeA64CliDpAfterDdP(alTail(rest), true, mode)
			} else {
				return mode
			}
		} else {
			return xaBeA64CliDpAfterDdP(rest, true, mode)
		}
	}
}

// Return `'on`, `'off`, or `nil` based on `--a64-dotprod` / `--no-a64-dotprod` after `--` in compiler process argv.
// !caps: (!io !try)
func xaBeA64CliDotprodP() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alVecRef(r, 0), alSym("ok")) && pairp(alVecRef(r, 1))) {
		return xaBeA64CliDpAfterDdP(alTail(alVecRef(r, 1)), nil, nil)
	} else {
		return nil
	}
}

// Return true when AArch64 ARMv8.2-A `+dotprod` `sdot` should be emitted (pure: OFF by default on every AArch64
// target, including Apple iOS/macOS, enabled only when explicit `--a64-dotprod` sets `mt-opts` slot 8).
func xaBeA64UseDotprodP(cmod any) any {
	if (cmod == nil) {
		return nil
	} else {
		mo := xaCmodMtOpts(cmod)
		mode := func() any { if pairp(mo) { return xaNthSafe(8, mo) }; return nil }()
		return ((!(mode == nil)) && (!(alEq(mode, alSym("off")))))
	}
}

// Select the width-specific ARMv8.1-A LSE opcode for `kind` (`"cas"`, `"xadd"`, or `"xchg"`) and `mty`.
// local
func xaBeA64LseOp(kind any, mty any) any {
	if alEqual(kind, "cas") {
		if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
			return alSym("casal-b")
		} else if alEqual(mty, "i16") {
			return alSym("casal-h")
		} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
			return alSym("casal-w")
		} else {
			return alSym("casal-x")
		}
	} else if alEqual(kind, "xadd") {
		if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
			return alSym("ldaddal-b")
		} else if alEqual(mty, "i16") {
			return alSym("ldaddal-h")
		} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
			return alSym("ldaddal-w")
		} else {
			return alSym("ldaddal-x")
		}
	} else {
		if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
			return alSym("swpal-b")
		} else if alEqual(mty, "i16") {
			return alSym("swpal-h")
		} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
			return alSym("swpal-w")
		} else {
			return alSym("swpal-x")
		}
	}
}

// Lower atomic `cas`, `xadd`, or `xchg` via single-instruction ARMv8.1-A LSE (`casal`/`ldaddal`/`swpal`).
// local
func xaBeA64EmitAtomicLse(kind any, mty any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	opBase := nth(0, args)
	opOff := nth(1, args)
	isCas := alEqual(kind, "cas")
	opOld := func() any { if alTruthy(isCas) { return nth(2, args) }; return nil }()
	opVal := func() any { if alTruthy(isCas) { return nth(3, args) }; return nth(2, args) }()
	d0Xloc := func() any { if pairp(dsts) { return xaBeA64VregLoc(xaAirVDstName(nth(0, dsts)), locMap, vmap, fr) }; return nil }()
	d1Xloc := func() any { if (alTruthy(isCas) && (xaListLen(dsts) >= 2)) { return xaBeA64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr) }; return nil }()
	bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
	og := func() any { if alEq(xaAirVOpTag(opOff), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
	oldg := func() any { if (alTruthy(isCas) && alEq(xaAirVOpTag(opOld), alSym("var"))) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr)) }; return -1 }()
	vg := func() any { if alEq(xaAirVOpTag(opVal), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) }; return -1 }()
	f0 := func() any { if (bg >= 0) { return []any{bg} }; return nil }()
	f1 := func() any { if (og >= 0) { return alCons(og, f0) }; return f0 }()
	f2 := func() any { if (oldg >= 0) { return alCons(oldg, f1) }; return f1 }()
	forbIn := func() any { if (vg >= 0) { return alCons(vg, f2) }; return f2 }()
	t0 := xaBeA64PickGprTemp(forbIn)
	t1 := xaBeA64PickGprTemp(alCons(t0, forbIn))
	t2 := xaBeA64PickGprTemp(alCons(t1, alCons(t0, forbIn)))
	tmp0 := xaBeA64FrTmp0(fr)
	tmp1 := xaBeA64FrTmp1(fr)
	tmp2 := xaBeA64FrTmp2(fr)
	tmp3 := xaBeA64FrTmp3(fr)
	lseOp := xaBeA64LseOp(kind, mty)
	s0 := func() any {
		__th_1 := st
		__th_2 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp0, 17, __th_1)
		__th_3 := xaBeA64EmitStoreOff(alSym("x"), t1, 29, tmp1, 17, __th_2)
		return xaBeA64EmitStoreOff(alSym("x"), t2, 29, tmp2, 17, __th_3)
	}()
	s1 := func() any {
		if alEqual(mty, "f32") {
			__th_1 := s0
			__th_2 := xaBeA64LoadOpFprTyped(opVal, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64Emit([]any{alSym("fmov-xs"), t0, 30}, __th_2)
		} else if alEqual(mty, "f64") {
			__th_1 := s0
			__th_2 := xaBeA64LoadOpFpr(opVal, 30, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64Emit([]any{alSym("fmov-xd"), t0, 30}, __th_2)
		} else {
			return xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, s0)
		}
	}()
	s1b := func() any {
		if alEqual(mty, "b1") {
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), t0, 0}, __th_1)
			return xaBeA64Emit([]any{alSym("cset"), t0, "ne"}, __th_2)
		} else {
			return s1
		}
	}()
	s2 := func() any {
		if alTruthy(isCas) {
			stO := func() any {
				if alEqual(mty, "f32") {
					__th_1 := s1b
					__th_2 := xaBeA64LoadOpFprTyped(opOld, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64Emit([]any{alSym("fmov-xs"), t1, 30}, __th_2)
				} else if alEqual(mty, "f64") {
					__th_1 := s1b
					__th_2 := xaBeA64LoadOpFpr(opOld, 30, locMap, vmap, fr, dataMap, __th_1)
					return xaBeA64Emit([]any{alSym("fmov-xd"), t1, 30}, __th_2)
				} else {
					return xaBeA64LoadOpGpr(opOld, t1, locMap, vmap, fr, nil, dataMap, s1b)
				}
			}()
			if alEqual(mty, "b1") {
				__th_1 := stO
				__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), t1, 0}, __th_1)
				return xaBeA64Emit([]any{alSym("cset"), t1, "ne"}, __th_2)
			} else if alEqual(mty, "i8") {
				return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 7}, stO)
			} else if alEqual(mty, "i16") {
				return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 15}, stO)
			} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
				return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 31}, stO)
			} else {
				return stO
			}
		} else {
			return s1b
		}
	}()
	s3 := xaBeA64EmitAddrAdd(t2, opBase, opOff, locMap, vmap, fr, dataMap, s2)
	s4 := func() any {
		if alTruthy(isCas) {
			__th_1 := s3
			__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), 16, t1}, __th_1)
			__th_3 := xaBeA64Emit([]any{lseOp, 16, t0, t2}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("cmp-r"), 16, t1}, __th_3)
			return xaBeA64Emit([]any{alSym("cset"), 17, "eq"}, __th_4)
		} else {
			return xaBeA64Emit([]any{lseOp, t0, 16, t2}, s3)
		}
	}()
	s5a := func() any {
		__th_1 := s4
		__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), t2, 16}, __th_1)
		return xaBeA64EmitStoreOff(alSym("x"), t2, 29, tmp3, 16, __th_2)
	}()
	s5b := func() any {
		if alTruthy(isCas) {
			__th_1 := s5a
			__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), t2, 17}, __th_1)
			__th_3 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp0, 17, __th_2)
			return xaBeA64EmitStoreOff(alSym("x"), t2, 29, tmp0, 17, __th_3)
		} else {
			return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp0, 17, s5a)
		}
	}()
	s5 := func() any {
		__th_1 := s5b
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), t1, 29, tmp1, 17, __th_1)
		return xaBeA64EmitLoadOff(alSym("x"), t2, 29, tmp2, 17, __th_2)
	}()
	s6 := func() any {
		if (d0Xloc == nil) {
			return s5
		} else {
			sr := xaBeA64EmitLoadOff(alSym("x"), 16, 29, tmp3, 17, s5)
			if alEqual(mty, "f32") {
				__th_1 := sr
				__th_2 := xaBeA64Emit([]any{alSym("fmov-sx"), 30, 16}, __th_1)
				return xaBeA64StoreFpr(d0Xloc, 30, fr, __th_2)
			} else if alEqual(mty, "f64") {
				__th_1 := sr
				__th_2 := xaBeA64Emit([]any{alSym("fmov-dx"), 30, 16}, __th_1)
				return xaBeA64StoreFpr(d0Xloc, 30, fr, __th_2)
			} else {
				__th_1 := sr
				__th_2 := xaBeA64WrapRegWidth(16, mty, (!(alEqual(mty, "b1"))), __th_1)
				return xaBeA64StoreGpr(d0Xloc, 16, __th_2)
			}
		}
	}()
	if (d1Xloc == nil) {
		return s6
	} else {
		__th_1 := s6
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, tmp0, 17, __th_1)
		return xaBeA64StoreGpr(d1Xloc, 16, __th_2)
	}
}

// Atomic ops (<64b or 64b via ARMv8.1-A LSE when active, else baseline ARMv8.0 ldaxr/stlxr).
func xaBeA64EmitAtomic(kind any, mty any, dsts any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if alTruthy(xaBeA64UseLseP(nth(2, st))) {
		return xaBeA64EmitAtomicLse(kind, mty, dsts, args, locMap, vmap, fr, dataMap, st)
	} else {
		opBase := nth(0, args)
		opOff := nth(1, args)
		isCas := alEqual(kind, "cas")
		isXadd := alEqual(kind, "xadd")
		opOld := func() any { if alTruthy(isCas) { return nth(2, args) }; return nil }()
		opVal := func() any { if alTruthy(isCas) { return nth(3, args) }; return nth(2, args) }()
		d0Xloc := func() any { if pairp(dsts) { return xaBeA64VregLoc(xaAirVDstName(nth(0, dsts)), locMap, vmap, fr) }; return nil }()
		d1Xloc := func() any { if (alTruthy(isCas) && (xaListLen(dsts) >= 2)) { return xaBeA64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr) }; return nil }()
		bg := func() any { if alEq(xaAirVOpTag(opBase), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opBase), locMap, vmap, fr)) }; return -1 }()
		og := func() any { if alEq(xaAirVOpTag(opOff), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOff), locMap, vmap, fr)) }; return -1 }()
		oldg := func() any { if (alTruthy(isCas) && alEq(xaAirVOpTag(opOld), alSym("var"))) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opOld), locMap, vmap, fr)) }; return -1 }()
		vg := func() any { if alEq(xaAirVOpTag(opVal), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opVal), locMap, vmap, fr)) }; return -1 }()
		f0 := func() any { if (bg >= 0) { return []any{bg} }; return nil }()
		f1 := func() any { if (og >= 0) { return alCons(og, f0) }; return f0 }()
		f2 := func() any { if (oldg >= 0) { return alCons(oldg, f1) }; return f1 }()
		forbIn := func() any { if (vg >= 0) { return alCons(vg, f2) }; return f2 }()
		t0 := xaBeA64PickGprTemp(forbIn)
		t1 := xaBeA64PickGprTemp(alCons(t0, forbIn))
		t2 := xaBeA64PickGprTemp(alCons(t1, alCons(t0, forbIn)))
		t3 := xaBeA64PickGprTemp(alCons(t2, alCons(t1, alCons(t0, forbIn))))
		tmp0 := xaBeA64FrTmp0(fr)
		tmp1 := xaBeA64FrTmp1(fr)
		tmp2 := xaBeA64FrTmp2(fr)
		tmp3 := xaBeA64FrTmp3(fr)
		ldaxrOp := func() any {
			if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
				return alSym("ldaxr-b")
			} else if alEqual(mty, "i16") {
				return alSym("ldaxr-h")
			} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
				return alSym("ldaxr-w")
			} else {
				return alSym("ldaxr-x")
			}
		}()
		stlxrOp := func() any {
			if (alEqual(mty, "b1") || alEqual(mty, "i8")) {
				return alSym("stlxr-b")
			} else if alEqual(mty, "i16") {
				return alSym("stlxr-h")
			} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
				return alSym("stlxr-w")
			} else {
				return alSym("stlxr-x")
			}
		}()
		lloopR := xaBeA64NewLbl(".Latlp_", st)
		lloop := alHead(lloopR)
		lfailR := xaBeA64NewLbl(".Latfl_", alTail(lloopR))
		lfail := alHead(lfailR)
		ldoneR := xaBeA64NewLbl(".Latdn_", alTail(lfailR))
		ldone := alHead(ldoneR)
		s0 := func() any {
			__th_1 := alTail(ldoneR)
			__th_2 := xaBeA64Emit([]any{alSym("stp-pre"), t2, t3, 31, -2}, __th_1)
			__th_3 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp0, 17, __th_2)
			return xaBeA64EmitStoreOff(alSym("x"), t1, 29, tmp1, 17, __th_3)
		}()
		s1 := func() any {
			if alEqual(mty, "f32") {
				__th_1 := s0
				__th_2 := xaBeA64LoadOpFprTyped(opVal, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("fmov-xs"), t0, 30}, __th_2)
			} else if alEqual(mty, "f64") {
				__th_1 := s0
				__th_2 := xaBeA64LoadOpFpr(opVal, 30, locMap, vmap, fr, dataMap, __th_1)
				return xaBeA64Emit([]any{alSym("fmov-xd"), t0, 30}, __th_2)
			} else {
				return xaBeA64LoadOpGpr(opVal, t0, locMap, vmap, fr, nil, dataMap, s0)
			}
		}()
		s1b := func() any {
			if alEqual(mty, "b1") {
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), t0, 0}, __th_1)
				return xaBeA64Emit([]any{alSym("cset"), t0, "ne"}, __th_2)
			} else {
				return s1
			}
		}()
		s2 := func() any {
			if alTruthy(isCas) {
				stO := func() any {
					if alEqual(mty, "f32") {
						__th_1 := s1b
						__th_2 := xaBeA64LoadOpFprTyped(opOld, "f32", 30, locMap, vmap, fr, dataMap, __th_1)
						return xaBeA64Emit([]any{alSym("fmov-xs"), t1, 30}, __th_2)
					} else if alEqual(mty, "f64") {
						__th_1 := s1b
						__th_2 := xaBeA64LoadOpFpr(opOld, 30, locMap, vmap, fr, dataMap, __th_1)
						return xaBeA64Emit([]any{alSym("fmov-xd"), t1, 30}, __th_2)
					} else {
						return xaBeA64LoadOpGpr(opOld, t1, locMap, vmap, fr, nil, dataMap, s1b)
					}
				}()
				if alEqual(mty, "b1") {
					__th_1 := stO
					__th_2 := xaBeA64Emit([]any{alSym("cmp-i"), t1, 0}, __th_1)
					return xaBeA64Emit([]any{alSym("cset"), t1, "ne"}, __th_2)
				} else if alEqual(mty, "i8") {
					return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 7}, stO)
				} else if alEqual(mty, "i16") {
					return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 15}, stO)
				} else if (alEqual(mty, "i32") || alEqual(mty, "f32")) {
					return xaBeA64Emit([]any{alSym("and-bm"), t1, t1, 0, 31}, stO)
				} else {
					return stO
				}
			} else {
				return s1b
			}
		}()
		s3 := func() any {
			__th_1 := s2
			__th_2 := xaBeA64EmitAddrAdd(t2, opBase, opOff, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("lbl"), lloop}, __th_2)
			return xaBeA64Emit([]any{ldaxrOp, 16, t2}, __th_3)
		}()
		s4 := func() any {
			if alTruthy(isCas) {
				__th_1 := s3
				__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), 16, t1}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("bcond"), "ne", lfail}, __th_2)
				return xaBeA64Emit([]any{alSym("mov-rr"), 17, t0}, __th_3)
			} else if alTruthy(isXadd) {
				return xaBeA64Emit([]any{alSym("add-r"), 17, 16, t0}, s3)
			} else {
				return xaBeA64Emit([]any{alSym("mov-rr"), 17, t0}, s3)
			}
		}()
		s5 := func() any {
			__th_1 := s4
			__th_2 := xaBeA64Emit([]any{stlxrOp, t3, 17, t2}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cbnz"), t3, lloop}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("movz"), 17, 1, 0}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("b"), ldone}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("lbl"), lfail}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("clrex")}, __th_6)
			__th_8 := xaBeA64Emit([]any{alSym("movz"), 17, 0, 0}, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("lbl"), ldone}, __th_8)
			__th_10 := xaBeA64Emit([]any{alSym("dmb-ish")}, __th_9)
			__th_11 := xaBeA64Emit([]any{alSym("ldp-post"), t2, t3, 31, 2}, __th_10)
			__th_12 := xaBeA64Emit([]any{alSym("mov-rr"), t0, 16}, __th_11)
			__th_13 := xaBeA64Emit([]any{alSym("mov-rr"), t1, 17}, __th_12)
			__th_14 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp3, 17, __th_13)
			__th_15 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp0, 17, __th_14)
			__th_16 := xaBeA64EmitStoreOff(alSym("x"), t1, 29, tmp0, 17, __th_15)
			return xaBeA64EmitLoadOff(alSym("x"), t1, 29, tmp1, 17, __th_16)
		}()
		s6 := func() any {
			if (d0Xloc == nil) {
				return s5
			} else {
				sr := func() any {
					__th_1 := s5
					return xaBeA64EmitLoadOff(alSym("x"), 16, 29, tmp3, 17, __th_1)
				}()
				if alEqual(mty, "f32") {
					__th_1 := sr
					__th_2 := xaBeA64Emit([]any{alSym("fmov-sx"), 30, 16}, __th_1)
					return xaBeA64StoreFpr(d0Xloc, 30, fr, __th_2)
				} else if alEqual(mty, "f64") {
					__th_1 := sr
					__th_2 := xaBeA64Emit([]any{alSym("fmov-dx"), 30, 16}, __th_1)
					return xaBeA64StoreFpr(d0Xloc, 30, fr, __th_2)
				} else {
					__th_1 := sr
					__th_2 := xaBeA64WrapRegWidth(16, mty, (!(alEqual(mty, "b1"))), __th_1)
					return xaBeA64StoreGpr(d0Xloc, 16, __th_2)
				}
			}
		}()
		if (d1Xloc == nil) {
			return s6
		} else {
			__th_1 := s6
			__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, tmp0, 17, __th_1)
			return xaBeA64StoreGpr(d1Xloc, 16, __th_2)
		}
	}
}

// SIMD: AIR-L `v.*` ops lower to AArch64 AdvSIMD (NEON). Vector operands stay in their allocated V registers;
// v30/v31 (never allocated) stage spilled operands and results, x16/x17 are the GPR scratch. Every vector is at
// most 16 bytes (wider ones fail closed in xa-be-a64-v-chk-inst). 4- and 8-byte vectors use the 64-bit
// arrangement (i64/f64 lanes always 2D) and lanes past a vector's own are don't-care. Forms without a NEON
// instruction (i64 multiply, most horizontal reductions) keep the lane-by-lane emulation on [x29+tmp0..tmp2].
// Decode an AIR `(vec elem lanes)` type into `(elem-type lanes elem-bytes total-bytes)`.
func xaBeA64VecInfo(vty any) any {
	if (pairp(vty) && alEq(alHead(vty), alSym("vec"))) {
		ety := alStr(nth(1, vty))
		lanes := nth(2, vty)
		eb := xaAirScalarTypeBytes(ety)
		return []any{ety, lanes, eb, alWrap((lanes * eb))}
	} else {
		return []any{"f64", 2, 8, 16}
	}
}

// NEON arrangement of an AIR vector type: the Q form for vectors over 8 bytes, the 64-bit form otherwise (i64/f64
// lanes are always 2D, whose second lane a narrower vector ignores).
func xaBeA64VArrOf(vty any) any {
	vi := xaBeA64VecInfo(vty)
	eb := nth(2, vi)
	q := (nth(3, vi) > 8)
	if (eb == 1) {
		if alTruthy(q) {
			return alSym("b16")
		} else {
			return alSym("b8")
		}
	} else if (eb == 2) {
		if alTruthy(q) {
			return alSym("h8")
		} else {
			return alSym("h4")
		}
	} else if (eb == 4) {
		if alTruthy(q) {
			return alSym("s4")
		} else {
			return alSym("s2")
		}
	} else {
		return alSym("d2")
	}
}

// Load/store width kind for a vector's bytes (4 -> S, 8 -> D, else Q: the 4/8/16-byte forms the backends share).
func xaBeA64VMemWk(vty any) any {
	tb := nth(3, xaBeA64VecInfo(vty))
	if (tb <= 4) {
		return alSym("s")
	} else if (tb <= 8) {
		return alSym("d")
	} else {
		return alSym("q")
	}
}

// V register holding a vector operand: its allocated register, else `scratch` after loading it. Returns (reg . st).
func xaBeA64VSrc(op any, scratch any, locMap any, vmap any, fr any, dataMap any, st any) any {
	r := xaBeA64OpFprReg(op, locMap, vmap, fr)
	if (r >= 0) {
		return alCons(r, st)
	} else {
		return alCons(scratch, xaBeA64LoadOpFpr(op, scratch, locMap, vmap, fr, dataMap, st))
	}
}

// Register a vector result is computed into: its allocated V register, else `scratch` (see xa-be-a64-v-put).
func xaBeA64VDstReg(d0Xloc any, scratch any) any {
	dx := xaBeA64OpFprId(d0Xloc)
	if (dx >= 0) {
		return dx
	} else {
		return scratch
	}
}

// Move a result computed in V register `reg` to its destination unless it already is that register.
func xaBeA64VPut(d0Xloc any, reg any, fr any, st any) any {
	if (xaBeA64OpFprId(d0Xloc) == reg) {
		return st
	} else {
		return xaBeA64StoreFpr(d0Xloc, reg, fr, st)
	}
}

// GPR id of an AIR operand when it is a GPR-resident variable, else -1.
func xaBeA64OpGprReg(op any, locMap any, vmap any, fr any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr))
	} else {
		return -1
	}
}

// Resolve a `v.load`/`v.store` address: `(base disp nil)` for a GPR base plus an immediate offset, `(base nil off)`
// for a GPR base and GPR offset, else the sum computed into x16 as `(16 0 nil)`. Returns (form . st).
func xaBeA64VAddr(opBase any, opOff any, locMap any, vmap any, fr any, dataMap any, st any) any {
	bg := xaBeA64OpGprReg(opBase, locMap, vmap, fr)
	og := xaBeA64OpGprReg(opOff, locMap, vmap, fr)
	if ((bg >= 0) && alEq(xaAirVOpTag(opOff), alSym("imm-i"))) {
		return alCons([]any{bg, xaAirVOpArg1(opOff), nil}, st)
	} else if ((bg >= 0) && (og >= 0)) {
		return alCons([]any{bg, nil, og}, st)
	} else {
		return alCons([]any{16, 0, nil}, xaBeA64EmitAddrAdd(16, opBase, opOff, locMap, vmap, fr, dataMap, st))
	}
}

// Lower `v.load` of a 4/8/16-byte vector: one LDR S/D/Q from `[base, #disp]` or `[base, off]` into the result
// register (or v30 for a spilled result).
func xaBeA64EmitVLoad(d0Xloc any, d0Ty any, rem any, locMap any, vmap any, fr any, dataMap any, st any) any {
	wk := xaBeA64VMemWk(d0Ty)
	rd := xaBeA64VDstReg(d0Xloc, 30)
	pa := xaBeA64VAddr(nth(0, rem), nth(1, rem), locMap, vmap, fr, dataMap, st)
	ad := alHead(pa)
	return xaBeA64VPut(
		d0Xloc,
		rd,
		fr,
		func() any {
			if (nth(2, ad) == nil) {
				return xaBeA64EmitLoadOff(wk, rd, nth(0, ad), nth(1, ad), 17, alTail(pa))
			} else {
				return xaBeA64Emit(
					[]any{
						func() any {
							__xar_case_k := wk
							switch __xar_case_k {
							case alSym("s"):
								return alSym("ldr-rs")
							case alSym("d"):
								return alSym("ldr-rd")
							default:
								return alSym("ldr-rq")
							}
						}(),
						rd,
						nth(0, ad),
						nth(2, ad),
						0,
					},
					alTail(pa),
				)
			}
		}(),
	)
}

// Lower `v.store` of a 4/8/16-byte vector: one STR S/D/Q of the value's V register (or v30 when spilled).
func xaBeA64EmitVStore(vty any, rem any, locMap any, vmap any, fr any, dataMap any, st any) any {
	wk := xaBeA64VMemWk(vty)
	pv := xaBeA64VSrc(nth(2, rem), 30, locMap, vmap, fr, dataMap, st)
	pa := xaBeA64VAddr(nth(0, rem), nth(1, rem), locMap, vmap, fr, dataMap, alTail(pv))
	ad := alHead(pa)
	if (nth(2, ad) == nil) {
		return xaBeA64EmitStoreOff(wk, alHead(pv), nth(0, ad), nth(1, ad), 17, alTail(pa))
	} else {
		return xaBeA64Emit(
			[]any{
				func() any {
					__xar_case_k := wk
					switch __xar_case_k {
					case alSym("s"):
						return alSym("str-rs")
					case alSym("d"):
						return alSym("str-rd")
					default:
						return alSym("str-rq")
					}
				}(),
				alHead(pv),
				nth(0, ad),
				nth(2, ad),
				0,
			},
			alTail(pa),
		)
	}
}

// Lower `v.broadcast`: MOVI for a zero literal, DUP from the scalar's V register (float lanes) or GPR (integer
// lanes, truncated to the lane width), staging other sources in v31 (f32 literals narrowed) or x16.
// Lower `v.pack` / `v.packh`: pack low (`hi-p=nil`) or high (`hi-p=t`) `f64` lanes into `(vec f64 2)` via NEON `zip1.2d`.
// Stages spilled scalar `f64` operands with 8-byte `ldr d` (never 16-byte over-reading an 8-byte scalar slot!).
func xaBeA64EmitVPack(d0Xloc any, aOp any, bOp any, hiP any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	rd := xaBeA64VDstReg(d0Xloc, 30)
	ax := xaBeA64OpFprReg(aOp, locMap, vmap, fr)
	bx := xaBeA64OpFprReg(bOp, locMap, vmap, fr)
	vecP := alOr(hiP, func() any { return xaAirVVecTypeP(xaAirVOpType(aOp, valtbl)) })
	ra := func() any { if (ax >= 0) { return ax }; return 30 }()
	rb := func() any { if (bx >= 0) { return bx }; return 31 }()
	s0 := func() any {
		if (ax >= 0) {
			return st
		} else if alTruthy(vecP) {
			return alTail(xaBeA64VSrc(aOp, 30, locMap, vmap, fr, dataMap, st))
		} else {
			return xaBeA64LoadOpFprTyped(aOp, "f64", 30, locMap, vmap, fr, dataMap, st)
		}
	}()
	s1 := func() any {
		if (bx >= 0) {
			return s0
		} else if alTruthy(vecP) {
			return alTail(xaBeA64VSrc(bOp, 31, locMap, vmap, fr, dataMap, s0))
		} else {
			return xaBeA64LoadOpFprTyped(bOp, "f64", 31, locMap, vmap, fr, dataMap, s0)
		}
	}()
	s2 := func() any {
		if alTruthy(hiP) {
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{alSym("v-dup-d"), 30, ra, 1}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("v-dup-d"), 31, rb, 1}, __th_2)
			return xaBeA64Emit([]any{alSym("v-zip1-d"), rd, 30, 31}, __th_3)
		} else {
			return xaBeA64Emit([]any{alSym("v-zip1-d"), rd, ra, rb}, s1)
		}
	}()
	return xaBeA64VPut(d0Xloc, rd, fr, s2)
}

// Lower `v.broadcast`: splat a scalar (zero, float, or integer) across every lane of `d0-ty`.
func xaBeA64EmitVBroadcast(d0Xloc any, d0Ty any, srcOp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	ety := nth(0, xaBeA64VecInfo(d0Ty))
	arr := xaBeA64VArrOf(d0Ty)
	tag := xaAirVOpTag(srcOp)
	zeroP := ((alEq(tag, alSym("imm-i")) && alEqual(xaAirVOpArg1(srcOp), 0)) ||
		(alEq(tag, alSym("imm-f")) && alEqual(xaAirVOpArg1(srcOp), "0.0")))
	rd := xaBeA64VDstReg(d0Xloc, 30)
	return xaBeA64VPut(
		d0Xloc,
		rd,
		fr,
		func() any {
			if alTruthy(zeroP) {
				return xaBeA64Emit([]any{alSym("v-movi0"), rd}, st)
			} else if (alEqual(ety, "f64") || alEqual(ety, "f32")) {
				sx := xaBeA64OpFprReg(srcOp, locMap, vmap, fr)
				rs := func() any { if (sx >= 0) { return sx }; return 31 }()
				s0 := func() any { if (sx >= 0) { return st }; return xaBeA64LoadOpFprTyped(srcOp, ety, 31, locMap, vmap, fr, dataMap, st) }()
				return xaBeA64Emit([]any{alSym("v-dup-elt"), arr, rd, rs, 0}, s0)
			} else {
				sg := xaBeA64OpGprReg(srcOp, locMap, vmap, fr)
				rs := func() any { if (sg >= 0) { return sg }; return 16 }()
				s0 := func() any { if (sg >= 0) { return st }; return xaBeA64LoadOpGpr(srcOp, 16, locMap, vmap, fr, nil, dataMap, st) }()
				return xaBeA64Emit([]any{alSym("v-dup-gpr"), arr, rd, rs}, s0)
			}
		}(),
	)
}

// Emit the scalar emulation of one i64 lane of `v.mul` / `v.fma` (a*b, or a*b + c, wrapping) in `tmp0..tmp2`.
func xaBeA64SimdLaneStep(opstr any, off any, tmp0 any, tmp1 any, tmp2 any, t0 any, st any) any {
	dA := alWrap((tmp0 + off))
	s1 := func() any {
		__th_1 := st
		__th_2 := xaBeA64EmitLoadOff(alSym("x"), 16, 29, dA, 17, __th_1)
		__th_3 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, alWrap((tmp1 + off)), 17, __th_2)
		return xaBeA64Emit([]any{alSym("mul"), 16, 16, t0}, __th_3)
	}()
	s2 := func() any {
		if alEqual(opstr, "v.fma") {
			__th_1 := s1
			__th_2 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, alWrap((tmp2 + off)), 17, __th_1)
			return xaBeA64Emit([]any{alSym("add-r"), 16, 16, t0}, __th_2)
		} else {
			return s1
		}
	}()
	return xaBeA64EmitStoreOff(alSym("x"), 16, 29, dA, 17, s2)
}

// Unroll the i64 lane emulation across lanes `0..lanes-1`.
func xaBeA64SimdLaneLoop(opstr any, idx any, lanes any, tmp0 any, tmp1 any, tmp2 any, t0 any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		return xaBeA64SimdLaneLoop(
			opstr,
			alWrap((idx + 1)),
			lanes,
			tmp0,
			tmp1,
			tmp2,
			t0,
			xaBeA64SimdLaneStep(opstr, alWrap((idx * 8)), tmp0, tmp1, tmp2, t0, st),
		)
	}
}

// Lower `v.mul`/`v.fma` on i64 lanes via staged scalar emulation in `tmp0..tmp2` (NEON lacks 64x64->64 `mul.2d`),
// keeping every emitted instruction inside the post-emission A64 mnemonic whitelist.
func xaBeA64EmitVLaneOp(opstr any, d0Xloc any, vty any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeA64VecInfo(vty)
	ety := nth(0, vi)
	chk := func() any { if alEqual(ety, "i64") { return true }; return func() any { panic(alCat("xa_be_a64: no lane emulation for ", opstr, " on ", ety)) }() }()
	tmp0 := xaBeA64FrTmp0(fr)
	tmp1 := xaBeA64FrTmp1(fr)
	tmp2 := xaBeA64FrTmp2(fr)
	tmp3 := xaBeA64FrTmp3(fr)
	t0 := xaBeA64PickGprTemp(nil)
	s0 := func() any {
		__th_1 := st
		__th_2 := xaBeA64LoadOpFpr(opA, 30, locMap, vmap, fr, dataMap, __th_1)
		__th_3 := xaBeA64EmitStoreOff(alSym("q"), 30, 29, tmp0, 17, __th_2)
		__th_4 := xaBeA64LoadOpFpr(opB, 30, locMap, vmap, fr, dataMap, __th_3)
		return xaBeA64EmitStoreOff(alSym("q"), 30, 29, tmp1, 17, __th_4)
	}()
	s1 := func() any {
		if (opC == nil) {
			return s0
		} else {
			__th_1 := s0
			__th_2 := xaBeA64LoadOpFpr(opC, 30, locMap, vmap, fr, dataMap, __th_1)
			return xaBeA64EmitStoreOff(alSym("q"), 30, 29, tmp2, 17, __th_2)
		}
	}()
	s2a := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp3, 17, s1)
	s2b := xaBeA64SimdLaneLoop(opstr, 0, nth(1, vi), tmp0, tmp1, tmp2, t0, s2a)
	s2 := xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp3, 17, s2b)
	dx := xaBeA64OpFprId(d0Xloc)
	if (dx >= 0) {
		return xaBeA64EmitLoadOff(alSym("q"), dx, 29, tmp0, 17, s2)
	} else {
		return xaBeA64MovXloc(d0Xloc, alCons(alSym("mem-simd"), tmp0), fr, s2)
	}
}

// Fails closed (raises) when a `v.*` instruction's result or any operand (variable or `imm-type`) is a vector wider
// than 128 bits: the AArch64 lowering stages vectors through 16-byte temps. Returns t otherwise.
func xaBeA64VChkInst(opstr any, args any, d0Ty any, valtbl any) any {
	if (alTruthy(xaBeA64VWideTyP(d0Ty)) || alTruthy(xaBeA64VWideOpsP(args, valtbl))) {
		panic(alCat("xa_be_a64: ", alCat(opstr, " of a vector wider than 128 bits is x86-64 AVX only")))
	} else {
		return true
	}
}

// Whether an AIR type is a vector wider than 16 bytes.
func xaBeA64VWideTyP(ty any) any {
	return (pairp(ty) && alEq(alHead(ty), alSym("vec")) && (nth(3, xaBeA64VecInfo(ty)) > 16))
}

// Whether any operand is a vector wider than 16 bytes (an `imm-type` payload or a variable's declared type).
func xaBeA64VWideOpsP(ops any, valtbl any) any {
	if (!pairp(ops)) {
		return nil
	} else if alTruthy(func() any {
		op := alHead(ops)
		return alAnd(
			pairp(op),
			func() any {
				return alOr(
					alAnd(
						alEq(xaAirVOpTag(op), alSym("imm-type")),
						func() any {
							return xaBeA64VWideTyP(xaAirVOpArg1(op))
						},
					),
					func() any {
						return alAnd(
							alEq(xaAirVOpTag(op), alSym("var")),
							func() any {
								return xaBeA64VWideTyP(xaAirVOpType(op, valtbl))
							},
						)
					},
				)
			},
		)
	}()) {
		return true
	} else {
		return xaBeA64VWideOpsP(alTail(ops), valtbl)
	}
}

// NEON mnemonic for a lane-wise `v.add`/`v.mul`/`v.div`/`v.cmpeq`/`v.fma`/`v.or` on element type `ety`, or nil
// where NEON has no instruction (64-bit integer multiply), which keeps the lane emulation.
func xaBeA64VNeonMn(opstr any, ety any) any {
	fl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
	if alEqual(opstr, "v.add") {
		if alTruthy(fl) {
			return alSym("v-fadd")
		} else {
			return alSym("v-add")
		}
	} else if alEqual(opstr, "v.sub") {
		if alTruthy(fl) {
			return alSym("v-fsub")
		} else {
			return alSym("v-sub")
		}
	} else if alEqual(opstr, "v.mul") {
		if alTruthy(fl) {
			return alSym("v-fmul")
		} else if alEqual(ety, "i64") {
			return nil
		} else {
			return alSym("v-mul")
		}
	} else if alEqual(opstr, "v.div") {
		if alTruthy(fl) {
			return alSym("v-fdiv")
		} else {
			return nil
		}
	} else if alEqual(opstr, "v.min") {
		if (alTruthy(fl) || alEqual(ety, "i64")) {
			return nil
		} else {
			return alSym("v-smin")
		}
	} else if alEqual(opstr, "v.max") {
		if (alTruthy(fl) || alEqual(ety, "i64")) {
			return nil
		} else {
			return alSym("v-smax")
		}
	} else if alEqual(opstr, "v.cmpeq") {
		if alTruthy(fl) {
			return alSym("v-fcmeq")
		} else {
			return alSym("v-cmeq")
		}
	} else if alEqual(opstr, "v.cmpgt") {
		if alTruthy(fl) {
			return alSym("v-fcmgt")
		} else {
			return alSym("v-cmgt")
		}
	} else if alEqual(opstr, "v.fma") {
		if alTruthy(fl) {
			return alSym("v-fmla")
		} else if alEqual(ety, "i64") {
			return nil
		} else {
			return alSym("v-mla")
		}
	} else if alEqual(opstr, "v.or") {
		return alSym("v-orr")
	} else if alEqual(opstr, "v.and") {
		return alSym("v-and")
	} else if alEqual(opstr, "v.xor") {
		return alSym("v-eor")
	} else {
		return nil
	}
}

// Arrangement operand of a lane-wise NEON op: bytes (b8/b16) for the bitwise ORR, else the vector's lanes.
func xaBeA64VOpArr(opstr any, vty any) any {
	if (alEqual(opstr, "v.or") || alEqual(opstr, "v.and") || alEqual(opstr, "v.xor")) {
		if (nth(3, xaBeA64VecInfo(vty)) > 8) {
			return alSym("b16")
		} else {
			return alSym("b8")
		}
	} else {
		return xaBeA64VArrOf(vty)
	}
}

// Lower `v.min`/`v.max` on f32/f64/i64 lanes via NEON `fcmgt`/`cmgt` + `bsl` so float NaN and -0.0/+0.0 match
// scalar `(if (< a b) a b)` / `(if (> a b) a b)` and x86-64 SSE `minps`/`minpd`/`maxps`/`maxpd` bit-for-bit.
func xaBeA64EmitVNeonMinmax(minP any, vty any, d0Xloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vi := xaBeA64VecInfo(vty)
	ety := nth(0, vi)
	fl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
	cmpMn := func() any { if alTruthy(fl) { return alSym("v-fcmgt") }; return alSym("v-cmgt") }()
	arr := xaBeA64VArrOf(vty)
	barr := func() any { if (nth(3, vi) > 8) { return alSym("b16") }; return alSym("b8") }()
	pa := xaBeA64VSrc(opA, 30, locMap, vmap, fr, dataMap, st)
	pb := xaBeA64VSrc(opB, 31, locMap, vmap, fr, dataMap, alTail(pa))
	ra := alHead(pa)
	rb := alHead(pb)
	dx := xaBeA64OpFprId(d0Xloc)
	borrow := (((dx < 0) || (dx == ra) || (dx == rb)) &&
		((ra == 30) || (rb == 30)) &&
		((ra == 31) || (rb == 31)))
	rm := func() any {
		if ((dx >= 0) && (!(dx == ra)) && (!(dx == rb))) {
			return dx
		} else if ((!(ra == 30)) && (!(rb == 30))) {
			return 30
		} else if ((!(ra == 31)) && (!(rb == 31))) {
			return 31
		} else {
			return xaBeA64PickFprTemp([]any{dx, 30, 31})
		}
	}()
	s0 := func() any {
		if alTruthy(borrow) {
			__th_1 := alTail(pb)
			__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
			return xaBeA64Emit([]any{alSym("str-q"), rm, 31, 0}, __th_2)
		} else {
			return alTail(pb)
		}
	}()
	s1 := func() any {
		__th_1 := s0
		__th_2 := xaBeA64Emit(
			func() any { if alTruthy(minP) { return []any{cmpMn, arr, rm, rb, ra} }; return []any{cmpMn, arr, rm, ra, rb} }(),
			__th_1,
		)
		__th_3 := xaBeA64Emit([]any{alSym("v-bsl"), barr, rm, ra, rb}, __th_2)
		return xaBeA64VPut(d0Xloc, rm, fr, __th_3)
	}()
	if alTruthy(borrow) {
		__th_1 := s1
		__th_2 := xaBeA64Emit([]any{alSym("ldr-q"), rm, 31, 0}, __th_1)
		return xaBeA64Emit([]any{alSym("add-i"), 31, 31, 16}, __th_2)
	} else {
		return s1
	}
}

// Lower `v.add`/`v.mul`/`v.cmpeq`/`v.or` as one NEON instruction vD = vA op vB (float lanes keep the a op b order,
// so NaN-payload selection matches the scalar FADD/FMUL path); spilled operands stage in v30/v31.
func xaBeA64EmitVNeonBin(mn any, arr any, d0Xloc any, opA any, opB any, locMap any, vmap any, fr any, dataMap any, st any) any {
	pa := xaBeA64VSrc(opA, 30, locMap, vmap, fr, dataMap, st)
	pb := xaBeA64VSrc(opB, 31, locMap, vmap, fr, dataMap, alTail(pa))
	rd := xaBeA64VDstReg(d0Xloc, 30)
	return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([]any{mn, arr, rd, alHead(pa), alHead(pb)}, alTail(pb)))
}

// Lower `v.sqrt` as one NEON FSQRT vD = sqrt(vA) (the result register is write-only, so any aliasing is exact); a
// spilled operand stages in v30.
func xaBeA64EmitVNeonUn(mn any, arr any, d0Xloc any, opA any, locMap any, vmap any, fr any, dataMap any, st any) any {
	pa := xaBeA64VSrc(opA, 30, locMap, vmap, fr, dataMap, st)
	rd := xaBeA64VDstReg(d0Xloc, 30)
	return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([]any{mn, arr, rd, alHead(pa)}, alTail(pa)))
}

// Widen the products and reduce adjacent lanes without overflowing an i16 intermediate.
// local
func xaBeA64VsdotPartials(byteP any, r0 any, r1 any, ra any, rb any, st any) any {
	s0 := xaBeA64Emit(
		[]any{
			func() any { if alTruthy(byteP) { return alSym("v-smull-h8") }; return alSym("v-smull-s4") }(),
			r0,
			ra,
			rb,
		},
		st,
	)
	s1 := xaBeA64Emit(
		[]any{
			func() any { if alTruthy(byteP) { return alSym("v-smull2-h8") }; return alSym("v-smull2-s4") }(),
			r1,
			ra,
			rb,
		},
		s0,
	)
	s2 := func() any {
		if alTruthy(byteP) {
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{alSym("v-saddlp-s4"), r0, r0}, __th_1)
			return xaBeA64Emit([]any{alSym("v-saddlp-s4"), r1, r1}, __th_2)
		} else {
			return s1
		}
	}()
	return xaBeA64Emit([]any{alSym("v-addp-s4"), r0, r0, r1}, s2)
}

// Lower signed byte dot using ARMv8.2-A `+dotprod` `sdot vD.4s, vA.16b, vB.16b` in place when possible.
// local
func xaBeA64EmitVsdotDp(dst any, acc any, a any, b any, locMap any, vmap any, fr any, dataMap any, st any) any {
	pa := xaBeA64VSrc(a, 30, locMap, vmap, fr, dataMap, st)
	pb := xaBeA64VSrc(b, 31, locMap, vmap, fr, dataMap, alTail(pa))
	ra := alHead(pa)
	rb := alHead(pb)
	dx := xaBeA64OpFprId(dst)
	cx := xaBeA64OpFprReg(acc, locMap, vmap, fr)
	inDst := ((dx >= 0) && ((dx == cx) || ((!(dx == ra)) && (!(dx == rb)))))
	freeSc := func() any {
		if ((!(ra == 30)) && (!(rb == 30))) {
			return 30
		} else if ((!(ra == 31)) && (!(rb == 31))) {
			return 31
		} else {
			return -1
		}
	}()
	borrow := ((!alTruthy(inDst)) && (freeSc < 0))
	rc := func() any {
		if alTruthy(inDst) {
			return dx
		} else if (freeSc >= 0) {
			return freeSc
		} else {
			return xaBeA64PickFprTemp([]any{dx, cx, ra, rb, 30, 31})
		}
	}()
	s0 := func() any {
		if alTruthy(borrow) {
			__th_1 := alTail(pb)
			__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
			return xaBeA64Emit([]any{alSym("str-q"), rc, 31, 0}, __th_2)
		} else {
			return alTail(pb)
		}
	}()
	s1 := func() any {
		if (cx == rc) {
			return s0
		} else if (cx >= 0) {
			return xaBeA64Emit([]any{alSym("v-mov"), rc, cx}, s0)
		} else {
			return xaBeA64LoadOpFpr(acc, rc, locMap, vmap, fr, dataMap, s0)
		}
	}()
	s2 := xaBeA64Emit([]any{alSym("v-sdot-s4"), rc, ra, rb}, s1)
	s3 := func() any { if alTruthy(inDst) { return s2 }; return xaBeA64VPut(dst, rc, fr, s2) }()
	if alTruthy(borrow) {
		__th_1 := s3
		__th_2 := xaBeA64Emit([]any{alSym("ldr-q"), rc, 31, 0}, __th_1)
		return xaBeA64Emit([]any{alSym("add-i"), 31, 31, 16}, __th_2)
	} else {
		return s3
	}
}

// Lower signed byte or halfword dots: uses ARMv8.2-A `sdot` when `+dotprod` is enabled, else baseline NEON.
// local
func xaBeA64EmitVsdot(dst any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	acc := alHead(args)
	a := nth(1, args)
	b := nth(2, args)
	byteP := alEqual(nth(0, xaBeA64VecInfo(xaAirVOpType(a, valtbl))), "i8")
	if (alTruthy(byteP) && alTruthy(xaBeA64UseDotprodP(nth(2, st)))) {
		return xaBeA64EmitVsdotDp(dst, acc, a, b, locMap, vmap, fr, dataMap, st)
	} else {
		pa := xaBeA64VSrc(a, 30, locMap, vmap, fr, dataMap, st)
		pb := xaBeA64VSrc(b, 31, locMap, vmap, fr, dataMap, alTail(pa))
		rd := xaBeA64VDstReg(dst, 30)
		avoid := []any{rd, alHead(pa), alHead(pb), xaBeA64OpFprReg(acc, locMap, vmap, fr)}
		r0 := xaBeA64PickFprTemp(avoid)
		r1 := xaBeA64PickFprTemp(alCons(r0, avoid))
		s0 := func() any {
			__th_1 := alTail(pb)
			__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 32}, __th_1)
			return xaBeA64Emit([]any{alSym("stp-q-off"), r0, r1, 31, 0}, __th_2)
		}()
		s1 := xaBeA64VsdotPartials(byteP, r0, r1, alHead(pa), alHead(pb), s0)
		pc := xaBeA64VSrc(acc, 31, locMap, vmap, fr, dataMap, s1)
		__th_1 := alTail(pc)
		__th_2 := xaBeA64Emit([]any{alSym("v-add"), alSym("s4"), rd, r0, alHead(pc)}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldp-q-off"), r0, r1, 31, 0}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("add-i"), 31, 31, 32}, __th_3)
		return xaBeA64VPut(dst, rd, fr, __th_4)
	}
}

// Lower `v.fma` (a*b + c: FMLA single-rounding for float lanes, MLA wrapping for integer lanes) accumulating into
// c's value: in place when the result shares c's register, else in the result register when it aliases neither
// multiplicand, else in v31. A spilled multiplicand loads into v30; when both are spilled the second borrows a
// caller-saved V register saved below sp.
func xaBeA64EmitVNeonFma(mn any, arr any, d0Xloc any, opA any, opB any, opC any, locMap any, vmap any, fr any, dataMap any, st any) any {
	dx := xaBeA64OpFprId(d0Xloc)
	ax := xaBeA64OpFprReg(opA, locMap, vmap, fr)
	bx := xaBeA64OpFprReg(opB, locMap, vmap, fr)
	cx := xaBeA64OpFprReg(opC, locMap, vmap, fr)
	acc := func() any { if ((dx >= 0) && ((dx == cx) || ((!(dx == ax)) && (!(dx == bx))))) { return dx }; return 31 }()
	s0 := func() any {
		if (cx == acc) {
			return st
		} else if (cx >= 0) {
			return xaBeA64Emit([]any{alSym("v-mov"), acc, cx}, st)
		} else {
			return xaBeA64LoadOpFpr(opC, acc, locMap, vmap, fr, dataMap, st)
		}
	}()
	ra := func() any { if (ax >= 0) { return ax }; return 30 }()
	s1 := func() any { if (ax >= 0) { return s0 }; return xaBeA64LoadOpFpr(opA, 30, locMap, vmap, fr, dataMap, s0) }()
	sameAb := ((ax < 0) && (bx < 0) && alEqual(opA, opB))
	borrow := ((ax < 0) && (bx < 0) && (!alTruthy(sameAb)))
	tf := func() any { if alTruthy(borrow) { return xaBeA64PickFprTemp([]any{cx, dx, acc, 30, 31}) }; return -1 }()
	rb := func() any {
		if (bx >= 0) {
			return bx
		} else if (ax < 0) {
			if alTruthy(sameAb) {
				return 30
			} else {
				return tf
			}
		} else {
			return 30
		}
	}()
	s2 := func() any {
		if ((bx >= 0) || alTruthy(sameAb)) {
			return s1
		} else if alTruthy(borrow) {
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("str-q"), tf, 31, 0}, __th_2)
			return xaBeA64LoadOpFpr(opB, tf, locMap, vmap, fr, dataMap, __th_3)
		} else {
			return xaBeA64LoadOpFpr(opB, 30, locMap, vmap, fr, dataMap, s1)
		}
	}()
	s3 := xaBeA64Emit([]any{mn, arr, acc, ra, rb}, s2)
	s4 := func() any {
		if alTruthy(borrow) {
			__th_1 := s3
			__th_2 := xaBeA64Emit([]any{alSym("ldr-q"), tf, 31, 0}, __th_1)
			return xaBeA64Emit([]any{alSym("add-i"), 31, 31, 16}, __th_2)
		} else {
			return s3
		}
	}()
	return xaBeA64VPut(d0Xloc, acc, fr, s4)
}

// Widen the selected half with baseline NEON, including exact subnormals and quieted NaN payloads.
// local
func xaBeA64EmitVf16Widen(dst any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	hiP := (xaAirVOpArg1(nth(1, args)) == 1)
	ps := xaBeA64VSrc(alHead(args), 30, locMap, vmap, fr, dataMap, st)
	rd := xaBeA64VDstReg(dst, 30)
	return xaBeA64VPut(
		dst,
		rd,
		fr,
		xaBeA64Emit(
			[]any{
				func() any { if alTruthy(hiP) { return alSym("v-fcvtl2-h") }; return alSym("v-fcvtl-h") }(),
				rd,
				alHead(ps),
			},
			alTail(ps),
		),
	)
}

// After IEEE half conversion, a lane is NaN iff its sign-cleared bits exceed +infinity.
// Classifying the packed result handles both halves with one mask and preserves signed zero and infinity.
// local
func xaBeA64Vf16NarrowNan(rc any, st any) any {
	__th_1 := st
	__th_2 := xaBeA64Emit([]any{alSym("movz"), 16, 32767, 0}, __th_1)
	__th_3 := xaBeA64Emit([]any{alSym("v-dup-gpr"), alSym("h8"), 31, 16}, __th_2)
	__th_4 := xaBeA64Emit([]any{alSym("v-and"), alSym("b16"), 31, 30, 31}, __th_3)
	__th_5 := xaBeA64Emit([]any{alSym("movz"), 16, 31744, 0}, __th_4)
	__th_6 := xaBeA64Emit([]any{alSym("v-dup-gpr"), alSym("h8"), rc, 16}, __th_5)
	__th_7 := xaBeA64Emit([]any{alSym("v-cmgt"), alSym("h8"), 31, 31, rc}, __th_6)
	__th_8 := xaBeA64Emit([]any{alSym("movz"), 16, 32256, 0}, __th_7)
	__th_9 := xaBeA64Emit([]any{alSym("v-dup-gpr"), alSym("h8"), rc, 16}, __th_8)
	return xaBeA64Emit([]any{alSym("v-bsl"), alSym("b16"), 31, rc, 30}, __th_9)
}

// Pack into v30 before touching the allocated destination (which may alias either input).
// For a spilled destination borrow and restore one full V register for the NaN mask constants.
// local
func xaBeA64EmitVf16Narrow(dst any, args any, locMap any, vmap any, fr any, dataMap any, st any) any {
	lo := xaBeA64VSrc(alHead(args), 30, locMap, vmap, fr, dataMap, st)
	hi := xaBeA64VSrc(nth(1, args), 31, locMap, vmap, fr, dataMap, alTail(lo))
	dx := xaBeA64OpFprId(dst)
	spillP := (dx < 0)
	rc := func() any { if alTruthy(spillP) { return xaBeA64PickFprTemp([]any{30, 31}) }; return dx }()
	s0 := func() any {
		__th_1 := alTail(hi)
		__th_2 := xaBeA64Emit([]any{alSym("v-fcvtn-h"), 30, alHead(lo)}, __th_1)
		return xaBeA64Emit([]any{alSym("v-fcvtn2-h"), 30, alHead(hi)}, __th_2)
	}()
	s1 := func() any {
		if alTruthy(spillP) {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("sub-i"), 31, 31, 16}, __th_1)
			return xaBeA64Emit([]any{alSym("str-q"), rc, 31, 0}, __th_2)
		} else {
			return s0
		}
	}()
	s2 := xaBeA64Vf16NarrowNan(rc, s1)
	s3 := func() any {
		if alTruthy(spillP) {
			__th_1 := s2
			__th_2 := xaBeA64Emit([]any{alSym("ldr-q"), rc, 31, 0}, __th_1)
			return xaBeA64Emit([]any{alSym("add-i"), 31, 31, 16}, __th_2)
		} else {
			return s2
		}
	}()
	return xaBeA64VPut(dst, 31, fr, s3)
}

// Lower `v.widen` of the low lanes: f32 -> f64 exactly with FCVTL, i32 -> i64 sign-extended with SXTL.
func xaBeA64EmitVWiden(d0Xloc any, d0Ty any, srcOp any, locMap any, vmap any, fr any, dataMap any, st any) any {
	fl := alEqual(nth(0, xaBeA64VecInfo(d0Ty)), "f64")
	ps := xaBeA64VSrc(srcOp, 30, locMap, vmap, fr, dataMap, st)
	rd := xaBeA64VDstReg(d0Xloc, 30)
	return xaBeA64VPut(
		d0Xloc,
		rd,
		fr,
		xaBeA64Emit(
			[]any{
				func() any { if alTruthy(fl) { return alSym("v-fcvtl") }; return alSym("v-sxtl") }(),
				rd,
				alHead(ps),
			},
			alTail(ps),
		),
	)
}

// Lower `v.extract` of lane k (scalar) or of the k-th 4/8/16-byte part (vector): from a V register by SMOV/UMOV
// (integer lanes sign-extended like the scalar loads) or a scalar DUP / register copy; from a spill slot by one load.
func xaBeA64EmitVExtract(d0Xloc any, d0Ty any, srcOp any, k any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	sty := xaAirVOpType(srcOp, valtbl)
	svi := xaBeA64VecInfo(sty)
	ety := nth(0, svi)
	eb := nth(2, svi)
	vecP := (pairp(d0Ty) && alEq(alHead(d0Ty), alSym("vec")))
	db := func() any { if alTruthy(vecP) { return nth(3, xaBeA64VecInfo(d0Ty)) }; return eb }()
	fpP := alOr(vecP, func() any { return (alEqual(ety, "f64") || alEqual(ety, "f32")) })
	chk := func() any { if ((!alTruthy(fpP)) || (db == 4) || (db == 8) || (db == 16)) { return true }; return func() any { panic(alCat("xa_be_a64: v.extract of a ", alCat(alStr(db), "-byte part is unsupported"))) }() }()
	sx := xaBeA64OpFprReg(srcOp, locMap, vmap, fr)
	sxl := func() any { if alEq(xaAirVOpTag(srcOp), alSym("var")) { return xaBeA64VregLoc(xaAirVOpArg1(srcOp), locMap, vmap, fr) }; return nil }()
	moff := func() any {
		if ((sx < 0) &&
			pairp(sxl) &&
			(alEq(alHead(sxl), alSym("mem-simd")) || alEq(alHead(sxl), alSym("mem-16tmp")))) {
			return alTail(sxl)
		} else {
			return nil
		}
	}()
	if ((!(moff == nil)) && alTruthy(fpP)) {
		rd := xaBeA64VDstReg(d0Xloc, 30)
		return xaBeA64VPut(
			d0Xloc,
			rd,
			fr,
			xaBeA64EmitLoadOff(
				func() any {
					if (db == 16) {
						return alSym("q")
					} else if (db == 8) {
						return alSym("d")
					} else {
						return alSym("s")
					}
				}(),
				rd,
				29,
				alWrap((moff + alWrap((k * db)))),
				17,
				st,
			),
		)
	} else if (!(moff == nil)) {
		dg := xaBeA64OpGprId(d0Xloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		__th_1 := st
		__th_2 := xaBeA64EmitLoadOff(
			func() any {
				if (eb == 1) {
					return alSym("sb")
				} else if (eb == 2) {
					return alSym("sh")
				} else if (eb == 4) {
					return alSym("sw")
				} else {
					return alSym("x")
				}
			}(),
			rd,
			29,
			alWrap((moff + alWrap((k * eb)))),
			17,
			__th_1,
		)
		return xaBeA64StoreGpr(d0Xloc, rd, __th_2)
	} else if alTruthy(fpP) {
		ps := xaBeA64VSrc(srcOp, 30, locMap, vmap, fr, dataMap, st)
		rs := alHead(ps)
		rd := xaBeA64VDstReg(d0Xloc, 31)
		return xaBeA64VPut(
			d0Xloc,
			rd,
			fr,
			func() any {
				if (db == 16) {
					if (rd == rs) {
						return alTail(ps)
					} else {
						return xaBeA64Emit([]any{alSym("v-mov"), rd, rs}, alTail(ps))
					}
				} else if (db == 8) {
					return xaBeA64Emit([]any{alSym("v-dup-d"), rd, rs, k}, alTail(ps))
				} else {
					return xaBeA64Emit([]any{alSym("v-dup-s"), rd, rs, k}, alTail(ps))
				}
			}(),
		)
	} else {
		ps := xaBeA64VSrc(srcOp, 30, locMap, vmap, fr, dataMap, st)
		dg := xaBeA64OpGprId(d0Xloc)
		rd := func() any { if (dg >= 0) { return dg }; return 16 }()
		mn := func() any {
			if (eb == 1) {
				return alSym("v-smov-b")
			} else if (eb == 2) {
				return alSym("v-smov-h")
			} else if (eb == 4) {
				return alSym("v-smov-s")
			} else {
				return alSym("v-umov-d")
			}
		}()
		__th_1 := alTail(ps)
		__th_2 := xaBeA64Emit([]any{mn, rd, alHead(ps), k}, __th_1)
		return xaBeA64StoreGpr(d0Xloc, rd, __th_2)
	}
}

// Fold movemask bits in v31: each step merges adjacent s-byte lanes (each holding s/eb mask bits in its low bits)
// into 2s-byte lanes with USRA by 8s - s/eb, until each 64-bit lane holds its lanes' bits in its low byte.
func xaBeA64VMaskFoldLoop(s any, eb any, q any, st any) any {
	if (s >= 8) {
		return st
	} else {
		s2 := alWrap((s * 2))
		arr := func() any {
			if (s2 == 8) {
				return alSym("d2")
			} else if (s2 == 4) {
				if alTruthy(q) {
					return alSym("s4")
				} else {
					return alSym("s2")
				}
			} else {
				if alTruthy(q) {
					return alSym("h8")
				} else {
					return alSym("h4")
				}
			}
		}()
		return xaBeA64VMaskFoldLoop(
			s2,
			eb,
			q,
			xaBeA64Emit([]any{alSym("v-usra"), arr, 31, 31, alWrap((alWrap((8 * s)) - alDiv(s, eb)))}, st),
		)
	}
}

// Lower `v.movemask` (lane sign bits packed into the low bits of a GPR): USHR isolates each sign bit, USRA folds
// lane pairs, then the low bytes of the two 64-bit halves are joined (masked to the vector's lane count).
func xaBeA64EmitVMovemask(d0Xloc any, srcOp any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	vty := xaAirVOpType(srcOp, valtbl)
	vi := xaBeA64VecInfo(vty)
	lanes := nth(1, vi)
	eb := nth(2, vi)
	q := (nth(3, vi) > 8)
	half := alDiv(8, eb)
	all := func() any { if alTruthy(q) { return alWrap((2 * half)) }; return half }()
	ps := xaBeA64VSrc(srcOp, 30, locMap, vmap, fr, dataMap, st)
	dg := xaBeA64OpGprId(d0Xloc)
	rd := func() any { if (dg >= 0) { return dg }; return 16 }()
	s0 := func() any {
		__th_1 := alTail(ps)
		__th_2 := xaBeA64Emit(
			[]any{alSym("v-ushr"), xaBeA64VArrOf(vty), 31, alHead(ps), alWrap((alWrap((8 * eb)) - 1))},
			__th_1,
		)
		__th_3 := xaBeA64VMaskFoldLoop(eb, eb, q, __th_2)
		return xaBeA64Emit([]any{alSym("v-umov-b"), rd, 31, 0}, __th_3)
	}()
	s1 := func() any {
		if alTruthy(q) {
			__th_1 := s0
			__th_2 := xaBeA64Emit([]any{alSym("v-umov-b"), 17, 31, 8}, __th_1)
			return xaBeA64Emit([]any{alSym("add-r-lsl"), rd, rd, 17, half}, __th_2)
		} else {
			return s0
		}
	}()
	s2 := func() any {
		if (lanes < all) {
			return xaBeA64EmitBitm(
				alSym("and-bm"),
				alSym("and-r"),
				rd,
				rd,
				alWrap((alWrap(alShl(1, lanes)) - 1)),
				17,
				s1,
			)
		} else {
			return s1
		}
	}()
	return xaBeA64StoreGpr(d0Xloc, rd, s2)
}

// Lower `v.reduce` with an across-lanes NEON form where it computes the lane fold's exact value: integer add
// (ADDV; ADDP for i64x2) and signed min/max (SMINV/SMAXV), sign-extended by SMOV; f64x2 add (FADDP); f32x4 add in
// f64 (FCVTL halves, sequential lane order, one final rounding). Returns nil for every other form.
func xaBeA64EmitVNeonReduce(d0Xloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	a0 := alHead(args)
	hasRop := (pairp(args) && alEq(xaAirVOpTag(a0), alSym("imm-sym")))
	rop := func() any { if alTruthy(hasRop) { return stringDowncase(xaAirVOpArg1(a0)) }; return "add" }()
	rem := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
	hasTy := (pairp(rem) && alEq(xaAirVOpTag(alHead(rem)), alSym("imm-type")))
	srcOp := func() any { if alTruthy(hasTy) { return nth(1, rem) }; return alHead(rem) }()
	vty := xaAirVOpType(srcOp, valtbl)
	vi := xaBeA64VecInfo(vty)
	ety := nth(0, vi)
	eb := nth(2, vi)
	tb := nth(3, vi)
	intP := (!(alEqual(ety, "f64") || alEqual(ety, "f32")))
	across := alAnd(intP, func() any { return ((eb < 8) && ((tb == 16) || ((tb == 8) && (eb < 4)))) })
	kind := func() any {
		if (alTruthy(across) && alEqual(rop, "add")) {
			return alSym("v-addv")
		} else if (alTruthy(across) && alEqual(rop, "min")) {
			return alSym("v-sminv")
		} else if (alTruthy(across) && alEqual(rop, "max")) {
			return alSym("v-smaxv")
		} else if (alEqual(ety, "i64") && (tb == 16) && alEqual(rop, "add")) {
			return alSym("i64-add")
		} else if (alEqual(ety, "i64") &&
			(tb == 16) &&
			(alEqual(rop, "mul") ||
				alEqual(rop, "and") ||
				alEqual(rop, "or") ||
				alEqual(rop, "xor") ||
				alEqual(rop, "min") ||
				alEqual(rop, "max"))) {
			return alSym("i64-lane2")
		} else if (alEqual(ety, "f64") && (tb == 16) && alEqual(rop, "add")) {
			return alSym("f64-add")
		} else if (alEqual(ety, "f64") && (tb == 16) && alEqual(rop, "mul")) {
			return alSym("f64-mul")
		} else if (alEqual(ety, "f32") && (tb == 16) && alEqual(rop, "add")) {
			return alSym("f32-add")
		} else {
			return nil
		}
	}()
	if (kind == nil) {
		return nil
	} else {
		ps := xaBeA64VSrc(srcOp, 30, locMap, vmap, fr, dataMap, st)
		rs := alHead(ps)
		s0 := alTail(ps)
		if (alEq(kind, alSym("v-addv")) ||
			alEq(kind, alSym("v-sminv")) ||
			alEq(kind, alSym("v-smaxv")) ||
			alEq(kind, alSym("i64-add"))) {
			dg := xaBeA64OpGprId(d0Xloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			s1 := func() any {
				if alEq(kind, alSym("i64-add")) {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("v-addp-d"), 31, rs}, __th_1)
					return xaBeA64Emit([]any{alSym("v-umov-d"), rd, 31, 0}, __th_2)
				} else {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{kind, xaBeA64VArrOf(vty), 31, rs}, __th_1)
					return xaBeA64Emit(
						[]any{
							func() any {
								if (eb == 1) {
									return alSym("v-smov-b")
								} else if (eb == 2) {
									return alSym("v-smov-h")
								} else {
									return alSym("v-smov-s")
								}
							}(),
							rd,
							31,
							0,
						},
						__th_2,
					)
				}
			}()
			return xaBeA64StoreGpr(d0Xloc, rd, s1)
		} else if alEq(kind, alSym("i64-lane2")) {
			dg := xaBeA64OpGprId(d0Xloc)
			rd := func() any { if (dg >= 0) { return dg }; return 16 }()
			r1 := func() any { if (rd == 16) { return 17 }; return 16 }()
			s1 := func() any {
				__th_1 := s0
				__th_2 := xaBeA64Emit([]any{alSym("v-umov-d"), rd, rs, 0}, __th_1)
				return xaBeA64Emit([]any{alSym("v-umov-d"), r1, rs, 1}, __th_2)
			}()
			s2 := func() any {
				if alEqual(rop, "mul") {
					return xaBeA64Emit([]any{alSym("mul"), rd, rd, r1}, s1)
				} else if alEqual(rop, "and") {
					return xaBeA64Emit([]any{alSym("and-r"), rd, rd, r1}, s1)
				} else if alEqual(rop, "or") {
					return xaBeA64Emit([]any{alSym("orr-r"), rd, rd, r1}, s1)
				} else if alEqual(rop, "xor") {
					return xaBeA64Emit([]any{alSym("eor-r"), rd, rd, r1}, s1)
				} else if alEqual(rop, "min") {
					__th_1 := s1
					__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), r1, rd}, __th_1)
					return xaBeA64Emit([]any{alSym("csel"), rd, r1, rd, "lt"}, __th_2)
				} else {
					__th_1 := s1
					__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), r1, rd}, __th_1)
					return xaBeA64Emit([]any{alSym("csel"), rd, r1, rd, "gt"}, __th_2)
				}
			}()
			return xaBeA64StoreGpr(d0Xloc, rd, s2)
		} else if alEq(kind, alSym("f64-add")) {
			rd := xaBeA64VDstReg(d0Xloc, 31)
			return xaBeA64VPut(d0Xloc, rd, fr, xaBeA64Emit([]any{alSym("v-faddp-d"), rd, rs}, s0))
		} else if alEq(kind, alSym("f64-mul")) {
			rd := xaBeA64VDstReg(d0Xloc, 31)
			return xaBeA64VPut(
				d0Xloc,
				rd,
				fr,
				func() any {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("v-dup-d"), 31, rs, 1}, __th_1)
					return xaBeA64Emit([]any{alSym("fmul-d"), rd, rs, 31}, __th_2)
				}(),
			)
		} else {
			rd := xaBeA64VDstReg(d0Xloc, 31)
			return xaBeA64VPut(
				d0Xloc,
				rd,
				fr,
				func() any {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("v-fcvtl"), 31, rs}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("v-faddp-d"), 31, 31}, __th_2)
					__th_4 := xaBeA64Emit([]any{alSym("v-fcvtl2"), 30, rs}, __th_3)
					__th_5 := xaBeA64Emit([]any{alSym("fadd-d"), 31, 31, 30}, __th_4)
					__th_6 := xaBeA64Emit([]any{alSym("v-dup-d"), 30, 30, 1}, __th_5)
					__th_7 := xaBeA64Emit([]any{alSym("fadd-d"), 31, 31, 30}, __th_6)
					return xaBeA64Emit([]any{alSym("fcvt-sd"), rd, 31}, __th_7)
				}(),
			)
		}
	}
}

// Emit one horizontal float reduction step (add, mul, or NaN-propagating min/max) on FPR accumulators.
func xaBeA64SimdRedFloatStep(rop any, ety any, dX any, tf any, st any) any {
	f32P := alEqual(ety, "f32")
	s0 := func() any {
		if alTruthy(f32P) {
			__th_1 := st
			__th_2 := xaBeA64EmitLoadOff(alSym("s"), 31, 29, dX, 17, __th_1)
			return xaBeA64Emit([]any{alSym("fcvt-ds"), 31, 31}, __th_2)
		} else {
			return xaBeA64EmitLoadOff(alSym("d"), 31, 29, dX, 17, st)
		}
	}()
	if alEqual(rop, "mul") {
		return xaBeA64Emit([]any{alSym("fmul-d"), tf, tf, 31}, s0)
	} else if (alEqual(rop, "min") || alEqual(rop, "max")) {
		lskR := xaBeA64NewLbl(".Lvrfs_", s0)
		lsk := alHead(lskR)
		lcpR := xaBeA64NewLbl(".Lvrfc_", alTail(lskR))
		lcp := alHead(lcpR)
		cc := func() any { if alEqual(rop, "min") { return "le" }; return "ge" }()
		__th_1 := alTail(lcpR)
		__th_2 := xaBeA64Emit([]any{alSym("fcmp-d"), tf, tf}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("bcond"), "vs", lsk}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("fcmp-d"), 31, 31}, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("bcond"), "vs", lcp}, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("fcmp-d"), tf, 31}, __th_5)
		__th_7 := xaBeA64Emit([]any{alSym("bcond"), cc, lsk}, __th_6)
		__th_8 := xaBeA64Emit([]any{alSym("lbl"), lcp}, __th_7)
		__th_9 := xaBeA64Emit([]any{alSym("fmov-dd"), tf, 31}, __th_8)
		return xaBeA64Emit([]any{alSym("lbl"), lsk}, __th_9)
	} else {
		return xaBeA64Emit([]any{alSym("fadd-d"), tf, tf, 31}, s0)
	}
}

// Unroll horizontal floating-point vector reduction across lanes `1..lanes-1`.
func xaBeA64SimdRedFloatLoop(rop any, ety any, idx any, lanes any, eb any, tmp0 any, tf any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		return xaBeA64SimdRedFloatLoop(
			rop,
			ety,
			alWrap((idx + 1)),
			lanes,
			eb,
			tmp0,
			tf,
			xaBeA64SimdRedFloatStep(rop, ety, alWrap((tmp0 + alWrap((idx * eb)))), tf, st),
		)
	}
}

// Unroll horizontal integer vector reduction (add/mul/and/or/xor/signed min/max) across lanes `1..lanes-1`.
func xaBeA64SimdRedIntLoop(rop any, ety any, idx any, lanes any, eb any, tmp0 any, rAcc any, st any) any {
	if (idx >= lanes) {
		return st
	} else {
		dX := alWrap((tmp0 + alWrap((idx * eb))))
		signedP := (alEqual(rop, "min") || alEqual(rop, "max"))
		wk := func() any {
			if alEqual(ety, "i8") {
				if alTruthy(signedP) {
					return alSym("sb")
				} else {
					return alSym("b")
				}
			} else if alEqual(ety, "i16") {
				if alTruthy(signedP) {
					return alSym("sh")
				} else {
					return alSym("h")
				}
			} else if alEqual(ety, "i32") {
				if alTruthy(signedP) {
					return alSym("sw")
				} else {
					return alSym("w")
				}
			} else {
				return alSym("x")
			}
		}()
		s1 := xaBeA64EmitLoadOff(wk, 16, 29, dX, 17, st)
		s2 := func() any {
			if alEqual(rop, "mul") {
				return xaBeA64Emit([]any{alSym("mul"), rAcc, rAcc, 16}, s1)
			} else if alEqual(rop, "and") {
				return xaBeA64Emit([]any{alSym("and-r"), rAcc, rAcc, 16}, s1)
			} else if alEqual(rop, "or") {
				return xaBeA64Emit([]any{alSym("orr-r"), rAcc, rAcc, 16}, s1)
			} else if alEqual(rop, "xor") {
				return xaBeA64Emit([]any{alSym("eor-r"), rAcc, rAcc, 16}, s1)
			} else if alEqual(rop, "min") {
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), 16, rAcc}, __th_1)
				return xaBeA64Emit([]any{alSym("csel"), rAcc, 16, rAcc, "lt"}, __th_2)
			} else if alEqual(rop, "max") {
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("cmp-r"), 16, rAcc}, __th_1)
				return xaBeA64Emit([]any{alSym("csel"), rAcc, 16, rAcc, "gt"}, __th_2)
			} else {
				return xaBeA64Emit([]any{alSym("add-r"), rAcc, rAcc, 16}, s1)
			}
		}()
		return xaBeA64SimdRedIntLoop(rop, ety, alWrap((idx + 1)), lanes, eb, tmp0, rAcc, s2)
	}
}

// Lower `v.reduce` by spilling the vector to `tmp0` and folding all lanes into a scalar GPR or FPR.
func xaBeA64EmitVReduce(d0Xloc any, args any, valtbl any, locMap any, vmap any, fr any, dataMap any, st any) any {
	a0 := alHead(args)
	hasRop := (pairp(args) && alEq(xaAirVOpTag(a0), alSym("imm-sym")))
	rop := func() any { if alTruthy(hasRop) { return stringDowncase(xaAirVOpArg1(a0)) }; return "add" }()
	rem := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
	hasTy := (pairp(rem) && alEq(xaAirVOpTag(alHead(rem)), alSym("imm-type")))
	srcOp := func() any { if alTruthy(hasTy) { return nth(1, rem) }; return alHead(rem) }()
	vty := xaAirVOpType(srcOp, valtbl)
	vi := xaBeA64VecInfo(vty)
	ety := nth(0, vi)
	lanes := nth(1, vi)
	eb := nth(2, vi)
	isFl := (alEqual(ety, "f64") || alEqual(ety, "f32"))
	tmp0 := xaBeA64FrTmp0(fr)
	tmp1 := xaBeA64FrTmp1(fr)
	if alTruthy(isFl) {
		dx := xaBeA64OpFprId(d0Xloc)
		tf := func() any { if (dx >= 0) { return dx }; return 30 }()
		s0 := func() any {
			__th_1 := st
			__th_2 := xaBeA64LoadOpFpr(srcOp, 30, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeA64EmitStoreOff(alSym("q"), 30, 29, tmp0, 17, __th_2)
			return xaBeA64EmitLoadOff(
				func() any { if alEqual(ety, "f32") { return alSym("s") }; return alSym("d") }(),
				tf,
				29,
				tmp0,
				17,
				__th_3,
			)
		}()
		s1 := func() any { if alEqual(ety, "f32") { return xaBeA64Emit([]any{alSym("fcvt-ds"), tf, tf}, s0) }; return s0 }()
		s2 := xaBeA64SimdRedFloatLoop(rop, ety, 1, lanes, eb, tmp0, tf, s1)
		s3 := func() any { if alEqual(ety, "f32") { return xaBeA64Emit([]any{alSym("fcvt-sd"), tf, tf}, s2) }; return s2 }()
		return xaBeA64StoreFpr(d0Xloc, tf, fr, s3)
	} else {
		dg := xaBeA64OpGprId(d0Xloc)
		rD := func() any { if (dg >= 0) { return dg }; return xaBeA64PickGprTemp(nil) }()
		signedP := (alEqual(rop, "min") || alEqual(rop, "max"))
		wk := func() any {
			if alEqual(ety, "i8") {
				if alTruthy(signedP) {
					return alSym("sb")
				} else {
					return alSym("b")
				}
			} else if alEqual(ety, "i16") {
				if alTruthy(signedP) {
					return alSym("sh")
				} else {
					return alSym("h")
				}
			} else if alEqual(ety, "i32") {
				if alTruthy(signedP) {
					return alSym("sw")
				} else {
					return alSym("w")
				}
			} else {
				return alSym("x")
			}
		}()
		s0 := func() any { if (dg < 0) { return xaBeA64EmitStoreOff(alSym("x"), rD, 29, tmp1, 17, st) }; return st }()
		s1 := func() any {
			__th_1 := s0
			__th_2 := xaBeA64LoadOpFpr(srcOp, 30, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeA64EmitStoreOff(alSym("q"), 30, 29, tmp0, 17, __th_2)
			return xaBeA64EmitLoadOff(wk, rD, 29, tmp0, 17, __th_3)
		}()
		s2 := xaBeA64SimdRedIntLoop(rop, ety, 1, lanes, eb, tmp0, rD, s1)
		s3 := xaBeA64WrapRegWidth(rD, ety, true, s2)
		s4 := xaBeA64StoreGpr(d0Xloc, rD, s3)
		if (dg < 0) {
			return xaBeA64EmitLoadOff(alSym("x"), rD, 29, tmp1, 17, s4)
		} else {
			return s4
		}
	}
}

// Linux AArch64 (asm-generic/unistd.h) syscall table
func xaBeA64SysNum(sname any) any {
	if alEqual(sname, "getcwd") {
		return 17
	} else if alEqual(sname, "dup") {
		return 23
	} else if alEqual(sname, "dup3") {
		return 24
	} else if alEqual(sname, "fcntl") {
		return 25
	} else if alEqual(sname, "ioctl") {
		return 29
	} else if alEqual(sname, "flock") {
		return 32
	} else if alEqual(sname, "mkdirat") {
		return 34
	} else if alEqual(sname, "unlinkat") {
		return 35
	} else if alEqual(sname, "renameat") {
		return 38
	} else if alEqual(sname, "ftruncate") {
		return 46
	} else if alEqual(sname, "fallocate") {
		return 47
	} else if alEqual(sname, "chdir") {
		return 49
	} else if alEqual(sname, "fchmod") {
		return 52
	} else if alEqual(sname, "fchmodat") {
		return 53
	} else if alEqual(sname, "openat") {
		return 56
	} else if alEqual(sname, "close") {
		return 57
	} else if alEqual(sname, "pipe2") {
		return 59
	} else if alEqual(sname, "getdents64") {
		return 61
	} else if alEqual(sname, "lseek") {
		return 62
	} else if alEqual(sname, "read") {
		return 63
	} else if alEqual(sname, "write") {
		return 64
	} else if alEqual(sname, "readv") {
		return 65
	} else if alEqual(sname, "writev") {
		return 66
	} else if alEqual(sname, "pread64") {
		return 67
	} else if alEqual(sname, "pwrite64") {
		return 68
	} else if alEqual(sname, "ppoll") {
		return 73
	} else if alEqual(sname, "readlinkat") {
		return 78
	} else if alEqual(sname, "newfstatat") {
		return 79
	} else if alEqual(sname, "fstat") {
		return 80
	} else if alEqual(sname, "fsync") {
		return 82
	} else if alEqual(sname, "fdatasync") {
		return 83
	} else if alEqual(sname, "io_uring_setup") {
		return 425
	} else if alEqual(sname, "io_uring_enter") {
		return 426
	} else if alEqual(sname, "exit") {
		return 93
	} else if alEqual(sname, "exit_group") {
		return 94
	} else if alEqual(sname, "futex") {
		return 98
	} else if alEqual(sname, "nanosleep") {
		return 101
	} else if alEqual(sname, "clock_gettime") {
		return 113
	} else if alEqual(sname, "sched_yield") {
		return 124
	} else if alEqual(sname, "kill") {
		return 129
	} else if alEqual(sname, "rt_sigaction") {
		return 134
	} else if alEqual(sname, "setpgid") {
		return 154
	} else if alEqual(sname, "waitid") {
		return 95
	} else if alEqual(sname, "getrlimit") {
		return 163
	} else if alEqual(sname, "umask") {
		return 166
	} else if alEqual(sname, "prctl") {
		return 167
	} else if alEqual(sname, "getpid") {
		return 172
	} else if alEqual(sname, "getppid") {
		return 173
	} else if alEqual(sname, "getuid") {
		return 174
	} else if alEqual(sname, "geteuid") {
		return 175
	} else if alEqual(sname, "getgid") {
		return 176
	} else if alEqual(sname, "getegid") {
		return 177
	} else if alEqual(sname, "gettid") {
		return 178
	} else if alEqual(sname, "socket") {
		return 198
	} else if alEqual(sname, "bind") {
		return 200
	} else if alEqual(sname, "listen") {
		return 201
	} else if alEqual(sname, "accept") {
		return 202
	} else if alEqual(sname, "connect") {
		return 203
	} else if alEqual(sname, "sendto") {
		return 206
	} else if alEqual(sname, "recvfrom") {
		return 207
	} else if alEqual(sname, "setsockopt") {
		return 208
	} else if alEqual(sname, "getsockopt") {
		return 209
	} else if alEqual(sname, "shutdown") {
		return 210
	} else if alEqual(sname, "brk") {
		return 214
	} else if alEqual(sname, "munmap") {
		return 215
	} else if alEqual(sname, "madvise") {
		return 233
	} else if alEqual(sname, "mlock") {
		return 228
	} else if alEqual(sname, "clone") {
		return 220
	} else if alEqual(sname, "execve") {
		return 221
	} else if alEqual(sname, "mmap") {
		return 222
	} else if alEqual(sname, "mprotect") {
		return 226
	} else if alEqual(sname, "accept4") {
		return 242
	} else if alEqual(sname, "wait4") {
		return 260
	} else if alEqual(sname, "prlimit64") {
		return 261
	} else if alEqual(sname, "renameat2") {
		return 276
	} else if alEqual(sname, "seccomp") {
		return 277
	} else if alEqual(sname, "getrandom") {
		return 278
	} else if alEqual(sname, "statx") {
		return 291
	} else if alEqual(sname, "close_range") {
		return 436
	} else {
		return nil
	}
}

// Test whether an AIR opcode name is one of the 10 integer comparison ops (`l.eq`..`l.uge`).
func xaBeA64CmpOpP(opstr any) any {
	n := alLen(opstr)
	if ((n < 4) || (n > 5) || (!(alAt(opstr, 0) == 108))) {
		return nil
	} else {
		__xar_case_k := alAt(opstr, 2)
		switch __xar_case_k {
		case 101:
			return alEqual(opstr, "l.eq")
		case 110:
			return alEqual(opstr, "l.ne")
		case 108:
			return (alEqual(opstr, "l.lt") || alEqual(opstr, "l.le"))
		case 103:
			return (alEqual(opstr, "l.gt") || alEqual(opstr, "l.ge"))
		case 117:
			return (alEqual(opstr, "l.ult") ||
				alEqual(opstr, "l.ule") ||
				alEqual(opstr, "l.ugt") ||
				alEqual(opstr, "l.uge"))
		default:
			return nil
		}
	}
}

// Map an AIR integer comparison opcode to its ARMv8 condition code (`eq/ne/lt/le/gt/ge/cc/ls/hi/cs`).
func xaBeA64CmpOpCc(opstr any) any {
	if alEqual(opstr, "l.eq") {
		return "eq"
	} else if alEqual(opstr, "l.ne") {
		return "ne"
	} else if alEqual(opstr, "l.lt") {
		return "lt"
	} else if alEqual(opstr, "l.le") {
		return "le"
	} else if alEqual(opstr, "l.gt") {
		return "gt"
	} else if alEqual(opstr, "l.ge") {
		return "ge"
	} else if alEqual(opstr, "l.ult") {
		return "cc"
	} else if alEqual(opstr, "l.ule") {
		return "ls"
	} else if alEqual(opstr, "l.ugt") {
		return "hi"
	} else {
		return "cs"
	}
}

// Emit 2-insn `movz/movn` + `csinc`/`csneg`/`csinv` for related 1-insn constant select arms (`c` vs `c+1`, `-c`, `~c`), or nil.
// local
func xaBeA64TrySelectImmPair(dg any, cc any, tImm any, fImm any, st any) any {
	if ((tImm == nil) || (fImm == nil) || (dg >= 29) || (xaBeA64CcCode(cc) >= 14)) {
		return nil
	} else {
		tOk := ((tImm >= -65536) && (tImm <= 65535))
		fOk := ((fImm >= -65536) && (fImm <= 65535))
		if (alTruthy(tOk) && alEqual(fImm, (tImm + 1))) {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(dg, tImm, __th_1)
			return xaBeA64Emit([]any{alSym("csinc"), dg, dg, dg, cc}, __th_2)
		} else if (alTruthy(fOk) && alEqual(tImm, (fImm + 1))) {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(dg, fImm, __th_1)
			return xaBeA64Emit([]any{alSym("csinc"), dg, dg, dg, xaBeA64InvertCc(cc)}, __th_2)
		} else if (alTruthy(tOk) && alEqual(fImm, (0 - tImm))) {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(dg, tImm, __th_1)
			return xaBeA64Emit([]any{alSym("csneg"), dg, dg, dg, cc}, __th_2)
		} else if (alTruthy(tOk) && alEqual(fImm, (-1 - tImm))) {
			__th_1 := st
			__th_2 := xaBeA64EmitImm64(dg, tImm, __th_1)
			return xaBeA64Emit([]any{alSym("csinv"), dg, dg, dg, cc}, __th_2)
		} else {
			return nil
		}
	}
}

// Emit branchless conditional select (`cset`, `csinc`, `csinv`, `csneg`, or `csel`) into GPR `dg` after NZCV flags are set.
func xaBeA64EmitSelectCsel(dg any, cc any, kt any, kf any, opT any, opF any, locMap any, vmap any, fr any, dataMap any, st any) any {
	tImm := func() any {
		if (alEq(xaAirVOpTag(opT), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(opT)) &&
			(!f64p(xaAirVOpArg1(opT)))) {
			return xaAirVOpArg1(opT)
		} else {
			return nil
		}
	}()
	fImm := func() any {
		if (alEq(xaAirVOpTag(opF), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(opF)) &&
			(!f64p(xaAirVOpArg1(opF)))) {
			return xaAirVOpArg1(opF)
		} else {
			return nil
		}
	}()
	if alEqual(opT, opF) {
		return xaBeA64LoadOpGpr(opT, dg, locMap, vmap, fr, nil, dataMap, st)
	} else if (alEqual(tImm, 1) && alEqual(fImm, 0)) {
		return xaBeA64Emit([]any{alSym("cset"), dg, cc}, st)
	} else if (alEqual(tImm, 0) && alEqual(fImm, 1)) {
		return xaBeA64Emit([]any{alSym("cset"), dg, xaBeA64InvertCc(cc)}, st)
	} else if (alEqual(tImm, -1) && alEqual(fImm, 0)) {
		return xaBeA64Emit([]any{alSym("csinv"), dg, 31, 31, xaBeA64InvertCc(cc)}, st)
	} else if (alEqual(tImm, 0) && alEqual(fImm, -1)) {
		return xaBeA64Emit([]any{alSym("csinv"), dg, 31, 31, cc}, st)
	} else if (alEqual(tImm, 1) && alEq(alHead(kf), alSym("gpr"))) {
		return xaBeA64Emit([]any{alSym("csinc"), dg, alTail(kf), 31, xaBeA64InvertCc(cc)}, st)
	} else if (alEqual(fImm, 1) && alEq(alHead(kt), alSym("gpr"))) {
		return xaBeA64Emit([]any{alSym("csinc"), dg, alTail(kt), 31, cc}, st)
	} else if (alEqual(tImm, -1) && alEq(alHead(kf), alSym("gpr"))) {
		return xaBeA64Emit([]any{alSym("csinv"), dg, alTail(kf), 31, xaBeA64InvertCc(cc)}, st)
	} else if (alEqual(fImm, -1) && alEq(alHead(kt), alSym("gpr"))) {
		return xaBeA64Emit([]any{alSym("csinv"), dg, alTail(kt), 31, cc}, st)
	} else {
		ip := xaBeA64TrySelectImmPair(dg, cc, tImm, fImm, st)
		if (!(ip == nil)) {
			return ip
		} else {
			rt := func() any {
				if alEq(alHead(kt), alSym("gpr")) {
					return alTail(kt)
				} else if alEq(alHead(kt), alSym("zero")) {
					return 31
				} else {
					return 16
				}
			}()
			rf := func() any {
				if alEq(alHead(kf), alSym("gpr")) {
					return alTail(kf)
				} else if alEq(alHead(kf), alSym("zero")) {
					return 31
				} else {
					return 17
				}
			}()
			st2 := func() any {
				if alEq(alHead(kf), alSym("mem")) {
					sF := xaBeA64LoadOpGpr(opF, 17, locMap, vmap, fr, nil, dataMap, st)
					if (rt == 16) {
						return xaBeA64LoadOpGpr(opT, 16, locMap, vmap, fr, nil, dataMap, sF)
					} else {
						return sF
					}
				} else {
					sT := func() any { if (rt == 16) { return xaBeA64LoadOpGpr(opT, 16, locMap, vmap, fr, nil, dataMap, st) }; return st }()
					if (rf == 17) {
						return xaBeA64LoadOpGpr(opF, 17, locMap, vmap, fr, nil, dataMap, sT)
					} else {
						return sT
					}
				}
			}()
			if (rt == rf) {
				if (rt == 31) {
					return xaBeA64Emit([]any{alSym("movz"), dg, 0, 0}, st2)
				} else if (dg == rt) {
					return st2
				} else {
					return xaBeA64Emit([]any{alSym("mov-rr"), dg, rt}, st2)
				}
			} else {
				return xaBeA64Emit([]any{alSym("csel"), dg, rt, rf, cc}, st2)
			}
		}
	}
}

// Emit branchless `fcsel-d` selecting between two f64 operands into FPR `dx` after NZCV flags are set (flag-preserving loads).
func xaBeA64EmitSelectFcsel(dx any, cc any, opT any, opF any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if alEqual(opT, opF) {
		return xaBeA64LoadOpFpr(opT, dx, locMap, vmap, fr, dataMap, st)
	} else {
		tx := func() any { if alEq(xaAirVOpTag(opT), alSym("var")) { return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opT), locMap, vmap, fr)) }; return -1 }()
		fx_2 := func() any { if alEq(xaAirVOpTag(opF), alSym("var")) { return xaBeA64OpFprId(xaBeA64VregLoc(xaAirVOpArg1(opF), locMap, vmap, fr)) }; return -1 }()
		rt := func() any { if (tx >= 0) { return tx }; return 30 }()
		rf := func() any { if (fx_2 >= 0) { return fx_2 }; return 31 }()
		st1 := func() any { if (tx >= 0) { return st }; return xaBeA64LoadOpFpr(opT, 30, locMap, vmap, fr, dataMap, st) }()
		st2 := func() any { if (fx_2 >= 0) { return st1 }; return xaBeA64LoadOpFpr(opF, 31, locMap, vmap, fr, dataMap, st1) }()
		if (rt == rf) {
			if (dx == rt) {
				return st2
			} else {
				return xaBeA64Emit([]any{alSym("fmov-dd"), dx, rt}, st2)
			}
		} else {
			return xaBeA64Emit([]any{alSym("fcsel-d"), dx, rt, rf, cc}, st2)
		}
	}
}

// Main per-instruction lowering dispatcher
// Classify a `l.select` arm (`gpr`, `zero` for XZR, `dmem`, `mem`, or `imm`) to choose branchless `csel` vs branch.
func xaBeA64SelArmKind(op any, locMap any, vmap any, fr any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		xloc := xaBeA64VregLoc(xaAirVOpArg1(op), locMap, vmap, fr)
		if alEq(alHead(xloc), alSym("gpr")) {
			return alCons(alSym("gpr"), alTail(xloc))
		} else if (alEq(alHead(xloc), alSym("mem")) && alTruthy(xaBeA64OffDirectP(alTail(xloc), 8))) {
			return alCons(alSym("dmem"), nil)
		} else {
			return alCons(alSym("mem"), nil)
		}
	} else if (alEq(xaAirVOpTag(op), alSym("imm-i")) && alEqual(xaAirVOpArg1(op), 0)) {
		return alCons(alSym("zero"), 31)
	} else {
		return alCons(alSym("imm"), nil)
	}
}

// Emit a load-all-before-store copy for constant `l.memcpy` <= 32B (using only x0..x3/x16/x17 already clobbered by
// `l.memcpy` for cross-target overlap consistency), and unrolled 16B/8B/4B/2B/1B chunks for 33..64B.
func xaBeA64EmitMemcpyUnroll(off any, rem any, st any) any {
	if (rem <= 0) {
		return st
	} else if (rem == 1) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldr-b"), 16, 1, off}, __th_1)
		return xaBeA64Emit([]any{alSym("str-b"), 16, 0, off}, __th_2)
	} else if (rem == 2) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldur-h"), 16, 1, off}, __th_1)
		return xaBeA64Emit([]any{alSym("stur-h"), 16, 0, off}, __th_2)
	} else if (rem == 3) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldur-h"), 16, 1, off}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldur-b"), 17, 1, alWrap((off + 2))}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("stur-h"), 16, 0, off}, __th_3)
		return xaBeA64Emit([]any{alSym("stur-b"), 17, 0, alWrap((off + 2))}, __th_4)
	} else if (rem == 4) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldur-w"), 16, 1, off}, __th_1)
		return xaBeA64Emit([]any{alSym("stur-w"), 16, 0, off}, __th_2)
	} else if (rem <= 7) {
		t4 := alWrap((off + alWrap((rem - 4))))
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldur-w"), 16, 1, off}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldur-w"), 17, 1, t4}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("stur-w"), 16, 0, off}, __th_3)
		return xaBeA64Emit([]any{alSym("stur-w"), 17, 0, t4}, __th_4)
	} else if (rem == 8) {
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 1, off}, __th_1)
		return xaBeA64Emit([]any{alSym("str-x"), 16, 0, off}, __th_2)
	} else if (rem <= 15) {
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldur-x"), 16, 1, off}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldur-x"), 17, 1, t8}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("stur-x"), 16, 0, off}, __th_3)
		return xaBeA64Emit([]any{alSym("stur-x"), 17, 0, t8}, __th_4)
	} else if (rem == 16) {
		q := alDiv(off, 8)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 16, 17, 1, q}, __th_1)
		return xaBeA64Emit([]any{alSym("stp-off"), 16, 17, 0, q}, __th_2)
	} else if (rem <= 24) {
		q := alDiv(off, 8)
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 16, 17, 1, q}, __th_1)
		__th_3 := xaBeA64Emit(
			func() any { if (rem == 24) { return []any{alSym("ldr-x"), 2, 1, t8} }; return []any{alSym("ldur-x"), 2, 1, t8} }(),
			__th_2,
		)
		__th_4 := xaBeA64Emit([]any{alSym("stp-off"), 16, 17, 0, q}, __th_3)
		return xaBeA64Emit(
			func() any { if (rem == 24) { return []any{alSym("str-x"), 2, 0, t8} }; return []any{alSym("stur-x"), 2, 0, t8} }(),
			__th_4,
		)
	} else if (rem == 32) {
		q := alDiv(off, 8)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 16, 17, 1, q}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldp-off"), 2, 3, 1, alWrap((q + 2))}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("stp-off"), 16, 17, 0, q}, __th_3)
		return xaBeA64Emit([]any{alSym("stp-off"), 2, 3, 0, alWrap((q + 2))}, __th_4)
	} else if (rem <= 31) {
		q := alDiv(off, 8)
		t8 := alWrap((off + alWrap((rem - 8))))
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 16, 17, 1, q}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 2, 1, alWrap((off + 16))}, __th_2)
		__th_4 := xaBeA64Emit([]any{alSym("ldur-x"), 3, 1, t8}, __th_3)
		__th_5 := xaBeA64Emit([]any{alSym("stp-off"), 16, 17, 0, q}, __th_4)
		__th_6 := xaBeA64Emit([]any{alSym("str-x"), 2, 0, alWrap((off + 16))}, __th_5)
		return xaBeA64Emit([]any{alSym("stur-x"), 3, 0, t8}, __th_6)
	} else {
		q := alDiv(off, 8)
		__th_1 := st
		__th_2 := xaBeA64Emit([]any{alSym("ldp-off"), 16, 17, 1, q}, __th_1)
		__th_3 := xaBeA64Emit([]any{alSym("stp-off"), 16, 17, 0, q}, __th_2)
		return xaBeA64EmitMemcpyUnroll(alWrap((off + 16)), alWrap((rem - 16)), __th_3)
	}
}

// Fold an immediate integer truncation to Alien's canonical signed sub-64-bit / b1 representation.
func xaBeA64FoldTruncImm(v any, wty any) any {
	if alEqual(wty, "i8") {
		b := (v & 255)
		if (b >= 128) {
			return alWrap((b - 256))
		} else {
			return b
		}
	} else if alEqual(wty, "i16") {
		h := (v & 65535)
		if (h >= 32768) {
			return alWrap((h - 65536))
		} else {
			return h
		}
	} else if alEqual(wty, "i32") {
		w := (v & 4294967295)
		if (w >= 2147483648) {
			return alWrap((w - 4294967296))
		} else {
			return w
		}
	} else if alEqual(wty, "b1") {
		return (v & 1)
	} else {
		return v
	}
}

// Main per-instruction AArch64 lowering dispatcher for callers without a pre-decoded opcode.
func xaBeA64LowerInst(ins any, ipos any, airFn any, ctx any, st any) any {
	opstr := xaBeA64OpStr(xaAirInstOp(ins))
	c0 := func() any { if (alLen(opstr) > 0) { return alAt(opstr, 0) }; return 0 }()
	return xaBeA64LowerInstOp(ins, ipos, airFn, ctx, st, opstr, c0)
}

// Select the private pre-RA packed negative product, preserving the scalar operand and NaN order.
// local
func xaBeA64LowerFmls(ins any, ctx any, st any) any {
	d := alHead(xaAirInstDsts(ins))
	args := xaAirInstArgs(ins)
	lm := alAt(ctx, 2)
	vm := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	dst := xaBeA64VregLoc(xaAirVDstName(d), lm, vm, fr)
	return xaBeA64EmitVNeonFma(
		alSym("v-fmls"),
		xaBeA64VArrOf(xaAirVDstType(d)),
		dst,
		alHead(args),
		nth(1, args),
		nth(2, args),
		lm,
		vm,
		fr,
		alAt(ctx, 1),
		st,
	)
}

// Dispatch private packed subtraction separately from portable AIR-L operations.
func xaBeA64LowerInstOp(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any) any {
	if alEqual(opstr, "v.a64.fmls") {
		return xaBeA64LowerFmls(ins, ctx, st)
	} else {
		return xaBeA64LowerInstPortable(ins, ipos, airFn, ctx, st, opstr, c0)
	}
}

// Dispatch one portable AIR-L instruction on its pre-decoded opcode and leading byte.
// local
func xaBeA64LowerInstPortable(ins any, ipos any, airFn any, ctx any, st any, opstr any, c0 any) any {
	args := xaAirInstArgs(ins)
	dsts := xaAirInstDsts(ins)
	fnLblMap := alAt(ctx, 0)
	dataMap := alAt(ctx, 1)
	locMap := alAt(ctx, 2)
	vmap := alAt(ctx, 3)
	fr := alAt(ctx, 4)
	raRes := alAt(ctx, 5)
	blkLblMap := alAt(ctx, 6)
	bmap := alAt(ctx, 7)
	valtbl := xaAirFnValtbl(airFn)
	hasD0 := pairp(dsts)
	d0 := func() any { if alTruthy(hasD0) { return alHead(dsts) }; return nil }()
	d0Ty := func() any { if alTruthy(hasD0) { return xaAirVDstType(d0) }; return "val" }()
	d0Xloc := func() any { if alTruthy(hasD0) { return xaBeA64VregLoc(xaAirVDstName(d0), locMap, vmap, fr) }; return nil }()
	if (c0 == 108) {
		return xaBeA64LowerInstOpLow(
			ins,
			ipos,
			ctx,
			st,
			opstr,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			d0,
			d0Ty,
			d0Xloc,
		)
	} else if (c0 == 99) {
		return xaBeA64LowerInstOpC(ins, ctx, st, opstr, args, dsts, valtbl)
	} else if (c0 == 104) {
		if alEqual(opstr, "h.const") {
			return xaBeA64StoreConstXloc(d0Xloc, alHead(args), true, dataMap, st)
		} else if alEqual(opstr, "h.refine") {
			return xaBeA64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
		} else if alEqual(opstr, "h.mv.call") {
			return xaBeA64EmitCallCloEx(dsts, args, locMap, vmap, fr, valtbl, dataMap, alAt(ctx, 8), st)
		} else if alEqual(opstr, "h.clo.new") {
			return xaBeA64EmitCloNew(d0Xloc, args, fnLblMap, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "h.arena.enter") {
			return xaBeA64Emit([]any{alSym("bl"), "rt_arena_enter"}, st)
		} else if alEqual(opstr, "h.arena.exit") {
			return xaBeA64EmitArenaExit(dsts, args, ipos, raRes, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "h.catch.enter") {
			return xaBeA64EmitCatchEnter(args, blkLblMap, bmap, st)
		} else if alEqual(opstr, "h.catch.exit") {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 28, 208}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 16, 0}, __th_2)
			return xaBeA64Emit([]any{alSym("str-x"), 16, 28, 208}, __th_3)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	} else if (c0 == 118) {
		if (!(alTruthy(xaBeA64VChkInst(opstr, args, d0Ty, valtbl)))) {
			return st
		} else if alEqual(opstr, "v.load") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			return xaBeA64EmitVLoad(d0Xloc, d0Ty, rem, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.store") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			vty := func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return xaAirVOpType(nth(2, rem), valtbl) }()
			return xaBeA64EmitVStore(vty, rem, locMap, vmap, fr, dataMap, st)
		} else if (alEqual(opstr, "v.add") ||
			alEqual(opstr, "v.sub") ||
			alEqual(opstr, "v.mul") ||
			alEqual(opstr, "v.min") ||
			alEqual(opstr, "v.max") ||
			alEqual(opstr, "v.cmpeq") ||
			alEqual(opstr, "v.cmpgt") ||
			alEqual(opstr, "v.or") ||
			alEqual(opstr, "v.and") ||
			alEqual(opstr, "v.xor") ||
			alEqual(opstr, "v.div")) {
			opA := nth(0, args)
			opB := nth(1, args)
			vty := xaAirVOpType(opA, valtbl)
			mn := xaBeA64VNeonMn(opstr, nth(0, xaBeA64VecInfo(vty)))
			if (!(mn == nil)) {
				return xaBeA64EmitVNeonBin(
					mn,
					xaBeA64VOpArr(opstr, vty),
					d0Xloc,
					opA,
					opB,
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				)
			} else if (alEqual(opstr, "v.min") || alEqual(opstr, "v.max")) {
				return xaBeA64EmitVNeonMinmax(
					alEqual(opstr, "v.min"),
					vty,
					d0Xloc,
					opA,
					opB,
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				)
			} else {
				return xaBeA64EmitVLaneOp(opstr, d0Xloc, vty, opA, opB, nil, locMap, vmap, fr, dataMap, st)
			}
		} else if alEqual(opstr, "v.sqrt") {
			return xaBeA64EmitVNeonUn(
				alSym("v-fsqrt"),
				xaBeA64VArrOf(d0Ty),
				d0Xloc,
				alHead(args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "v.sdot") {
			return xaBeA64EmitVsdot(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.f16.widen") {
			return xaBeA64EmitVf16Widen(d0Xloc, args, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.f16.narrow") {
			return xaBeA64EmitVf16Narrow(d0Xloc, args, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.fma") {
			opA := nth(0, args)
			opB := nth(1, args)
			opC := nth(2, args)
			vty := xaAirVOpType(opA, valtbl)
			mn := xaBeA64VNeonMn(opstr, nth(0, xaBeA64VecInfo(vty)))
			if (mn == nil) {
				return xaBeA64EmitVLaneOp(opstr, d0Xloc, vty, opA, opB, opC, locMap, vmap, fr, dataMap, st)
			} else {
				return xaBeA64EmitVNeonFma(
					mn,
					xaBeA64VArrOf(vty),
					d0Xloc,
					opA,
					opB,
					opC,
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				)
			}
		} else if alEqual(opstr, "v.movemask") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			return xaBeA64EmitVMovemask(d0Xloc, srcOp, valtbl, locMap, vmap, fr, dataMap, st)
		} else if (alEqual(opstr, "v.pack") || alEqual(opstr, "v.packh")) {
			rem := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return alTail(args) }; return args }()
			return xaBeA64EmitVPack(
				d0Xloc,
				nth(0, rem),
				nth(1, rem),
				alEqual(opstr, "v.packh"),
				valtbl,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "v.broadcast") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			return xaBeA64EmitVBroadcast(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.reduce") {
			r := xaBeA64EmitVNeonReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
			if (r == nil) {
				return xaBeA64EmitVReduce(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
			} else {
				return r
			}
		} else if alEqual(opstr, "v.widen") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			return xaBeA64EmitVWiden(d0Xloc, d0Ty, srcOp, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "v.extract") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			return xaBeA64EmitVExtract(
				d0Xloc,
				d0Ty,
				nth(0, rem),
				xaAirVOpArg1(nth(1, rem)),
				valtbl,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "v.zeroupper") {
			return st
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	} else {
		panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
	}
}

// Lower the `l.*` low-level AIR-L opcodes, dispatching on the opcode's third byte (groups chain through `-g2`..`-g6`).
// local
func xaBeA64LowerInstOpLow(ins any, ipos any, ctx any, st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, d0 any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 108:
		if alEqual(opstr, "l.load") {
			return xaBeA64EmitLoad(d0Xloc, args, d0Ty, nil, locMap, vmap, fr, dataMap, st)
		} else if (alEqual(opstr, "l.load.imm") ||
			alEqual(opstr, "l.load.vol") ||
			alEqual(opstr, "l.load.acq") ||
			alEqual(opstr, "l.load.sc")) {
			return xaBeA64EmitLoad(
				d0Xloc,
				args,
				d0Ty,
				(alEqual(opstr, "l.load.acq") || alEqual(opstr, "l.load.sc")),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.loadx") {
			return xaBeA64EmitLoadx(d0Xloc, args, d0Ty, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.lt") {
			return xaBeA64EmitCmpB1("lt", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.le") {
			return xaBeA64EmitCmpB1("le", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 115:
		if (alEqual(opstr, "l.store") || alEqual(opstr, "l.store.vol")) {
			return xaBeA64EmitStore(args, nil, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.sub") {
			return xaBeA64EmitAluGpr(
				alSym("sub-r"),
				alSym("sub"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				d0Ty,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if (alEqual(opstr, "l.store.rel") || alEqual(opstr, "l.store.sc")) {
			return xaBeA64EmitStore(args, true, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.storex") {
			return xaBeA64EmitStorex(args, valtbl, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.store.wb") {
			return xaBeA64EmitStoreWb(args, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.shl") {
			return xaBeA64EmitShift(
				"shl",
				alStr(d0Ty),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.shr") {
			return xaBeA64EmitShift(
				"shr",
				alStr(d0Ty),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.sar") {
			return xaBeA64EmitShift(
				"sar",
				alStr(d0Ty),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if (alEqual(opstr, "l.sdiv") || alEqual(opstr, "l.srem")) {
			return xaBeA64LeafTagDiv(
				dataMap,
				d0,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				st,
				xaBeA64EmitDivrem(
					opstr,
					d0Ty,
					d0Xloc,
					nth(0, args),
					nth(1, args),
					xaAirInstAttrs(ins),
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				),
			)
		} else if alEqual(opstr, "l.sext") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			sty := alStr(xaAirVOpType(srcOp, valtbl))
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64WrapRegWidth(rD, sty, true, __th_2)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
		} else if (alEqual(opstr, "l.sub.ovf") || alEqual(opstr, "l.sub.c")) {
			d1Xloc := xaBeA64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
			return alTail(xaBeA64EmitAluOvfCore(
				func() any { if alEqual(opstr, "l.sub.ovf") { return alSym("sub-ovf") }; return alSym("sub-c") }(),
				d0Xloc,
				d1Xloc,
				true,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			))
		} else if alEqual(opstr, "l.select") {
			opC := nth(0, args)
			opT := nth(1, args)
			opF := nth(2, args)
			dg := xaBeA64OpGprId(d0Xloc)
			dx := xaBeA64OpFprId(d0Xloc)
			gprOk := (!alTruthy(xaBeA64RepFpSimdP(xaAirRaNormRep(d0Ty))))
			kt := func() any { if alTruthy(gprOk) { return xaBeA64SelArmKind(opT, locMap, vmap, fr) }; return nil }()
			kf := func() any { if alTruthy(gprOk) { return xaBeA64SelArmKind(opF, locMap, vmap, fr) }; return nil }()
			if alEqual(opT, opF) {
				return xaBeA64MoveOpToXloc(d0Xloc, opT, locMap, vmap, fr, nil, dataMap, st)
			} else if (alTruthy(gprOk) && (!(alEq(alHead(kt), alSym("mem")) && alEq(alHead(kf), alSym("mem"))))) {
				cg := func() any { if alEq(xaAirVOpTag(opC), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr)) }; return -1 }()
				st1 := func() any {
					if (cg >= 0) {
						return xaBeA64Emit([]any{alSym("cmp-i"), cg, 0}, st)
					} else {
						__th_1 := st
						__th_2 := xaBeA64LoadOpGpr(opC, 16, locMap, vmap, fr, nil, dataMap, __th_1)
						return xaBeA64Emit([]any{alSym("cmp-i"), 16, 0}, __th_2)
					}
				}()
				rD := func() any { if (dg >= 0) { return dg }; return 16 }()
				st2 := xaBeA64EmitSelectCsel(rD, "ne", kt, kf, opT, opF, locMap, vmap, fr, dataMap, st1)
				if (dg >= 0) {
					return st2
				} else {
					return xaBeA64StoreGpr(d0Xloc, 16, st2)
				}
			} else if ((dx >= 0) && alEqual(alStr(d0Ty), "f64")) {
				cg := func() any { if alEq(xaAirVOpTag(opC), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opC), locMap, vmap, fr)) }; return -1 }()
				st1 := func() any {
					if (cg >= 0) {
						return xaBeA64Emit([]any{alSym("cmp-i"), cg, 0}, st)
					} else {
						__th_1 := st
						__th_2 := xaBeA64LoadOpGpr(opC, 16, locMap, vmap, fr, nil, dataMap, __th_1)
						return xaBeA64Emit([]any{alSym("cmp-i"), 16, 0}, __th_2)
					}
				}()
				return xaBeA64EmitSelectFcsel(dx, "ne", opT, opF, locMap, vmap, fr, dataMap, st1)
			} else {
				lfR := xaBeA64NewLbl(".Lself_", st)
				lf := alHead(lfR)
				ldnR := xaBeA64NewLbl(".Lseldn_", alTail(lfR))
				ldn := alHead(ldnR)
				__th_1 := alTail(ldnR)
				__th_2 := xaBeA64LoadOpGpr(opC, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("cbz"), 16, lf}, __th_2)
				__th_4 := xaBeA64MoveOpToXloc(d0Xloc, opT, locMap, vmap, fr, nil, dataMap, __th_3)
				__th_5 := xaBeA64Emit([]any{alSym("b"), ldn}, __th_4)
				__th_6 := xaBeA64Emit([]any{alSym("lbl"), lf}, __th_5)
				__th_7 := xaBeA64MoveOpToXloc(d0Xloc, opF, locMap, vmap, fr, nil, dataMap, __th_6)
				return xaBeA64Emit([]any{alSym("lbl"), ldn}, __th_7)
			}
		} else if alEqual(opstr, "l.sym.addr") {
			lbl := alStr(xaAirVOpArg1(nth(0, args)))
			dg := xaBeA64OpGprId(d0Xloc)
			rD := func() any { if (dg >= 0) { return dg }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), rD, lbl}, __th_1)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
		} else if alEqual(opstr, "l.sys") {
			cmodC := func() any { if (alLen(ctx) > 13) { return alAt(ctx, 13) }; return nil }()
			td := func() any { if (cmodC == nil) { return nil }; return xaCmodTargetDesc(cmodC) }()
			if ((!(td == nil)) && alTruthy(xaTgtAppleP(td))) {
				panic("Apple targets forbid raw Linux l.sys/svc instruction")
			} else {
				sysRegs := []any{"x8", "x0", "x1", "x2", "x3", "x4", "x5"}
				a0 := alHead(args)
				sysArgs := func() any {
					if alEq(xaAirVOpTag(a0), alSym("imm-sym")) {
						sname := stringDowncase(xaAirVOpArg1(a0))
						snum := xaBeA64SysNum(sname)
						if (snum == nil) {
							panic(alCat("Unknown Linux AArch64 syscall name in l.sys: ", sname))
						} else {
							return alCons([]any{alSym("imm-i"), snum}, alTail(args))
						}
					} else {
						return args
					}
				}()
				sp := xaBeA64MvRegPairsTyped(sysArgs, sysRegs, nil, locMap, vmap, nil, nil)
				movs := func() any { if (alHead(sp) == nil) { return nil }; return xaAirRaResolveParcopy(alHead(sp), "x16") }()
				__th_1 := func() any { if (pairp(movs) && alEq(alHead(movs), alSym("err"))) { return func() any { panic(alCat("A64 syscall parcopy error: ", nth(1, movs))) }() }; return xaBeA64EmitParcopyMovs(movs, fr, st) }()
				__th_2 := xaBeA64LoadImmTypedArgs(alTail(sp), locMap, vmap, fr, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("svc"), 0}, __th_2)
				return xaBeA64StoreGpr(d0Xloc, 0, __th_3)
			}
		} else if alEqual(opstr, "l.spin-hint") {
			return xaBeA64Emit([]any{alSym("yield")}, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		return xaBeA64LowerInstOpG2(
			ins,
			ipos,
			ctx,
			st,
			opstr,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			d0,
			d0Ty,
			d0Xloc,
		)
	}
}

// Dispatch group 2 of `xa-be-a64-lower-inst-op-low` covering the `97` through `112` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g3`.
// local
func xaBeA64LowerInstOpG2(ins any, ipos any, ctx any, st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, d0 any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 97:
		if alEqual(opstr, "l.add") {
			return xaBeA64EmitAluGpr(
				alSym("add-r"),
				alSym("add"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				d0Ty,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.and") {
			return xaBeA64EmitAluGpr(
				alSym("and-r"),
				alSym("and"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				d0Ty,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.alloc") {
			return xaBeA64EmitAlloc(
				d0Xloc,
				args,
				xaAirInstAttrs(ins),
				nil,
				valtbl,
				locMap,
				vmap,
				fr,
				dataMap,
				xaBeA64CspSaves(ctx, ipos),
				st,
			)
		} else if alEqual(opstr, "l.alloc.fill") {
			return xaBeA64EmitAlloc(
				d0Xloc,
				args,
				xaAirInstAttrs(ins),
				true,
				valtbl,
				locMap,
				vmap,
				fr,
				dataMap,
				nil,
				st,
			)
		} else if alEqual(opstr, "l.addr") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(nth(0, args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64EmitBitm(alSym("and-bm"), alSym("and-r"), rD, rD, -8, 17, __th_2)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
		} else if alEqual(opstr, "l.alloca") {
			dname := alStr(xaAirVDstName(d0))
			aoff := alGet(xaBeA64FrAllocaMap(fr), dname)
			if (aoff == nil) {
				panic(alCat("Missing A64 alloca frame slot for: ", dname))
			} else {
				effOff := (xaBeA64FrAllocaBase(fr) + aoff)
				dg := xaBeA64OpGprId(d0Xloc)
				rD := func() any { if (dg >= 0) { return dg }; return 16 }()
				st1 := xaBeA64EmitAddOff(rD, 29, effOff, 17, st)
				return xaBeA64StoreGpr(d0Xloc, rD, st1)
			}
		} else if (alEqual(opstr, "l.add.ovf") || alEqual(opstr, "l.add.c")) {
			d1Xloc := xaBeA64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
			return alTail(xaBeA64EmitAluOvfCore(
				func() any { if alEqual(opstr, "l.add.ovf") { return alSym("add-ovf") }; return alSym("add-c") }(),
				d0Xloc,
				d1Xloc,
				true,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			))
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 101:
		if alEqual(opstr, "l.eq") {
			return xaBeA64EmitCmpB1("eq", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 110:
		if alEqual(opstr, "l.ne") {
			return xaBeA64EmitCmpB1("ne", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.not") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("mvn-r"), rD, rD}, __th_2)
			__th_4 := xaBeA64WrapRegWidth(rD, alStr(d0Ty), true, __th_3)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_4)
		} else if alEqual(opstr, "l.neg") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("neg-r"), rD, rD}, __th_2)
			__th_4 := xaBeA64WrapRegWidth(rD, alStr(d0Ty), true, __th_3)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_4)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 103:
		if alEqual(opstr, "l.gt") {
			return xaBeA64EmitCmpB1("gt", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.ge") {
			return xaBeA64EmitCmpB1("ge", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 117:
		if alEqual(opstr, "l.ult") {
			return xaBeA64EmitCmpB1("cc", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.ule") {
			return xaBeA64EmitCmpB1("ls", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.ugt") {
			return xaBeA64EmitCmpB1("hi", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.uge") {
			return xaBeA64EmitCmpB1("cs", d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if (alEqual(opstr, "l.udiv") || alEqual(opstr, "l.urem")) {
			return xaBeA64LeafTagDiv(
				dataMap,
				d0,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				st,
				xaBeA64EmitDivrem(
					opstr,
					d0Ty,
					d0Xloc,
					nth(0, args),
					nth(1, args),
					xaAirInstAttrs(ins),
					locMap,
					vmap,
					fr,
					dataMap,
					st,
				),
			)
		} else if alEqual(opstr, "l.umulh") {
			opA := nth(0, args)
			opB := nth(1, args)
			dg := xaBeA64OpGprId(d0Xloc)
			ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
			bg := func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
			rD := func() any { if (dg >= 0) { return dg }; return 16 }()
			ra := func() any { if (ag >= 0) { return ag }; return 16 }()
			rb := func() any { if (bg >= 0) { return bg }; return 17 }()
			st1 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, st) }()
			st2 := func() any { if (bg >= 0) { return st1 }; return xaBeA64LoadOpGpr(opB, 17, locMap, vmap, fr, nil, dataMap, st1) }()
			__th_1 := st2
			__th_2 := xaBeA64Emit([]any{alSym("umulh"), rD, ra, rb}, __th_1)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 118:
		if (alEqual(opstr, "l.val.bits") || alEqual(opstr, "l.val.from.i64")) {
			return xaBeA64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 112:
		if alEqual(opstr, "l.ptr.add") {
			return xaBeA64EmitAluGpr(
				alSym("add-r"),
				alSym("add"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				"i64",
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.ptr.to.i64") {
			return xaBeA64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
		} else if alEqual(opstr, "l.popcnt") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			dty := alStr(d0Ty)
			s0 := xaBeA64LoadOpGpr(alHead(args), 16, locMap, vmap, fr, nil, dataMap, st)
			s1 := func() any {
				if alEqual(dty, "i8") {
					return xaBeA64Emit([]any{alSym("and-bm"), 16, 16, 0, 7}, s0)
				} else if alEqual(dty, "i16") {
					return xaBeA64Emit([]any{alSym("and-bm"), 16, 16, 0, 15}, s0)
				} else if alEqual(dty, "i32") {
					return xaBeA64Emit([]any{alSym("and-bm"), 16, 16, 0, 31}, s0)
				} else {
					return s0
				}
			}()
			__th_1 := s1
			__th_2 := xaBeA64Emit([]any{alSym("fmov-dx"), 31, 16}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cnt-8b"), 31, 31}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("addv-8b"), 31, 31}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("fmov-xd"), rD, 31}, __th_4)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_5)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		return xaBeA64LowerInstOpG3(
			ins,
			st,
			opstr,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			d0Ty,
			d0Xloc,
		)
	}
}

// Dispatch group 3 of `xa-be-a64-lower-inst-op-low` covering the `116` through `104` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g4`.
// local
func xaBeA64LowerInstOpG3(ins any, st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 116:
		if alEqual(opstr, "l.tag") {
			tg := xaAirVOpArg1(nth(1, args))
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64LoadOpGpr(nth(0, args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
			__th_3 := xaBeA64EmitAddOff(rD, rD, tg, 17, __th_2)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
		} else if alEqual(opstr, "l.trunc") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			wty := alStr(d0Ty)
			if (alEq(xaAirVOpTag(srcOp), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(srcOp)) &&
				(!f64p(xaAirVOpArg1(srcOp))) &&
				alTruthy(xaBeA64FixnumFits(xaAirVOpArg1(srcOp)))) {
				return xaBeA64StoreConstXloc(
					d0Xloc,
					[]any{alSym("imm-i"), xaBeA64FoldTruncImm(xaAirVOpArg1(srcOp), wty)},
					nil,
					dataMap,
					st,
				)
			} else {
				rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64WrapRegWidth(rD, wty, true, __th_2)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
			}
		} else if alEqual(opstr, "l.tc.load") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			sname := xaAirVTcSlotName(alHead(rem))
			sinfo := xaAirTcSlotInfo(sname)
			off := nth(0, sinfo)
			hasIdx := (xaListLen(rem) >= 2)
			opIdx := func() any { if alTruthy(hasIdx) { return nth(1, rem) }; return nil }()
			idxImm := alAnd(hasIdx, func() any { return alEq(xaAirVOpTag(opIdx), alSym("imm-i")) })
			effOff := func() any { if alTruthy(idxImm) { return (off + (8 * xaAirVOpArg1(opIdx))) }; return off }()
			mty := func() any { if alTruthy(xaAirVFloatTypeP(d0Ty)) { return "f64" }; return "i64" }()
			if ((!alTruthy(hasIdx)) || alTruthy(idxImm)) {
				return xaBeA64LoadFromMem(d0Xloc, mty, 28, effOff, fr, st)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(opIdx, 16, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("add-r-lsl"), 16, 28, 16, 3}, __th_2)
				return xaBeA64LoadFromMem(d0Xloc, mty, 16, off, fr, __th_3)
			}
		} else if alEqual(opstr, "l.tc.store") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			sname := xaAirVTcSlotName(alHead(rem))
			sinfo := xaAirTcSlotInfo(sname)
			off := nth(0, sinfo)
			nrem := xaListLen(rem)
			mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return "i64" }()
			if (nrem == 2) {
				return xaBeA64StoreToMem(mty, 28, off, nth(1, rem), nil, locMap, vmap, fr, dataMap, st)
			} else {
				opIdx := nth(1, rem)
				opV := nth(2, rem)
				if alEq(xaAirVOpTag(opIdx), alSym("imm-i")) {
					return xaBeA64StoreToMem(
						mty,
						28,
						(off + (8 * xaAirVOpArg1(opIdx))),
						opV,
						nil,
						locMap,
						vmap,
						fr,
						dataMap,
						st,
					)
				} else {
					__th_1 := st
					__th_2 := xaBeA64LoadOpGpr(opIdx, 16, locMap, vmap, fr, nil, dataMap, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("add-r-lsl"), 16, 28, 16, 3}, __th_2)
					return xaBeA64StoreToMem(mty, 16, off, opV, nil, locMap, vmap, fr, dataMap, __th_3)
				}
			}
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 105:
		if alEqual(opstr, "l.i64.to.ptr") {
			return xaBeA64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
		} else if alEqual(opstr, "l.isa") {
			return xaBeA64LowerIsa(ins, dsts, args, locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.icache.flush") {
			ldcR := xaBeA64NewLbl(".La_icdc_", st)
			ldc := alHead(ldcR)
			ldcdR := xaBeA64NewLbl(".La_icdcd_", alTail(ldcR))
			ldcd := alHead(ldcdR)
			licR := xaBeA64NewLbl(".La_icic_", alTail(ldcdR))
			lic := alHead(licR)
			licdR := xaBeA64NewLbl(".La_icicd_", alTail(licR))
			licd := alHead(licdR)
			ldnR := xaBeA64NewLbl(".La_icdn_", alTail(licdR))
			ldn := alHead(ldnR)
			__th_1 := alTail(ldnR)
			__th_2 := xaBeA64Emit([]any{alSym("stp-pre"), 9, 10, 31, -4}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("stp-off"), 11, 12, 31, 2}, __th_2)
			__th_4 := xaBeA64LoadOpGpr(nth(0, args), 16, locMap, vmap, fr, nil, dataMap, __th_3)
			__th_5 := xaBeA64LoadOpGpr(nth(1, args), 10, locMap, vmap, fr, nil, dataMap, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("mov-rr"), 9, 16}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("cmp-i"), 10, 0}, __th_6)
			__th_8 := xaBeA64Emit([]any{alSym("bcond"), "le", ldn}, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("add-r"), 10, 9, 10}, __th_8)
			__th_10 := xaBeA64Emit([]any{alSym("mrs-ctr-el0"), 11}, __th_9)
			__th_11 := xaBeA64Emit([]any{alSym("ubfm"), 12, 11, 16, 19}, __th_10)
			__th_12 := xaBeA64Emit([]any{alSym("movz"), 16, 4, 0}, __th_11)
			__th_13 := xaBeA64Emit([]any{alSym("lslv"), 12, 16, 12}, __th_12)
			__th_14 := xaBeA64Emit([]any{alSym("sub-i"), 16, 12, 1}, __th_13)
			__th_15 := xaBeA64Emit([]any{alSym("mvn-r"), 16, 16}, __th_14)
			__th_16 := xaBeA64Emit([]any{alSym("and-r"), 16, 9, 16}, __th_15)
			__th_17 := xaBeA64Emit([]any{alSym("lbl"), ldc}, __th_16)
			__th_18 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 10}, __th_17)
			__th_19 := xaBeA64Emit([]any{alSym("bcond"), "cs", ldcd}, __th_18)
			__th_20 := xaBeA64Emit([]any{alSym("dc-cvau"), 16}, __th_19)
			__th_21 := xaBeA64Emit([]any{alSym("add-r"), 16, 16, 12}, __th_20)
			__th_22 := xaBeA64Emit([]any{alSym("b"), ldc}, __th_21)
			__th_23 := xaBeA64Emit([]any{alSym("lbl"), ldcd}, __th_22)
			__th_24 := xaBeA64Emit([]any{alSym("dsb-ish")}, __th_23)
			__th_25 := xaBeA64Emit([]any{alSym("and-bm"), 12, 11, 0, 3}, __th_24)
			__th_26 := xaBeA64Emit([]any{alSym("movz"), 16, 4, 0}, __th_25)
			__th_27 := xaBeA64Emit([]any{alSym("lslv"), 12, 16, 12}, __th_26)
			__th_28 := xaBeA64Emit([]any{alSym("sub-i"), 16, 12, 1}, __th_27)
			__th_29 := xaBeA64Emit([]any{alSym("mvn-r"), 16, 16}, __th_28)
			__th_30 := xaBeA64Emit([]any{alSym("and-r"), 16, 9, 16}, __th_29)
			__th_31 := xaBeA64Emit([]any{alSym("lbl"), lic}, __th_30)
			__th_32 := xaBeA64Emit([]any{alSym("cmp-r"), 16, 10}, __th_31)
			__th_33 := xaBeA64Emit([]any{alSym("bcond"), "cs", licd}, __th_32)
			__th_34 := xaBeA64Emit([]any{alSym("ic-ivau"), 16}, __th_33)
			__th_35 := xaBeA64Emit([]any{alSym("add-r"), 16, 16, 12}, __th_34)
			__th_36 := xaBeA64Emit([]any{alSym("b"), lic}, __th_35)
			__th_37 := xaBeA64Emit([]any{alSym("lbl"), licd}, __th_36)
			__th_38 := xaBeA64Emit([]any{alSym("dsb-ish")}, __th_37)
			__th_39 := xaBeA64Emit([]any{alSym("isb")}, __th_38)
			__th_40 := xaBeA64Emit([]any{alSym("lbl"), ldn}, __th_39)
			__th_41 := xaBeA64Emit([]any{alSym("ldp-off"), 11, 12, 31, 2}, __th_40)
			return xaBeA64Emit([]any{alSym("ldp-post"), 9, 10, 31, 4}, __th_41)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 104:
		if alEqual(opstr, "l.hp.get") {
			return xaBeA64StoreGpr(d0Xloc, 27, st)
		} else if alEqual(opstr, "l.hp.set") {
			return xaBeA64LoadOpGpr(alHead(args), 27, locMap, vmap, fr, nil, dataMap, st)
		} else if alEqual(opstr, "l.hl.get") {
			return xaBeA64StoreGpr(d0Xloc, 26, st)
		} else if alEqual(opstr, "l.hl.set") {
			return xaBeA64LoadOpGpr(alHead(args), 26, locMap, vmap, fr, nil, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		return xaBeA64LowerInstOpG4(
			ins,
			st,
			opstr,
			args,
			dsts,
			dataMap,
			locMap,
			vmap,
			fr,
			valtbl,
			d0Ty,
			d0Xloc,
		)
	}
}

// Dispatch group 4 of `xa-be-a64-lower-inst-op-low` covering the `102` through `122` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g5`.
// local
func xaBeA64LowerInstOpG4(ins any, st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 102:
		if alEqual(opstr, "l.fix.word") {
			if alTruthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0")) {
				return xaBeA64MoveOpToXloc(d0Xloc, alHead(args), locMap, vmap, fr, nil, dataMap, st)
			} else {
				rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64EmitBitm(alSym("and-bm"), alSym("and-r"), rD, rD, -8, 17, __th_2)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
			}
		} else if alEqual(opstr, "l.fp.get") {
			return xaBeA64StoreGpr(d0Xloc, 29, st)
		} else if (alEqual(opstr, "l.fadd") ||
			alEqual(opstr, "l.fsub") ||
			alEqual(opstr, "l.fmul") ||
			alEqual(opstr, "l.fdiv")) {
			f32P := alEqual(alStr(d0Ty), "f32")
			fop := func() any {
				if alEqual(opstr, "l.fadd") {
					return alSym("fadd-d")
				} else if alEqual(opstr, "l.fsub") {
					return alSym("fsub-d")
				} else if alEqual(opstr, "l.fmul") {
					return alSym("fmul-d")
				} else {
					return alSym("fdiv-d")
				}
			}()
			return xaBeA64EmitFprBinop(
				fop,
				d0Xloc,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
				func() any { if alTruthy(f32P) { return "f32" }; return "f64" }(),
				f32P,
			)
		} else if alEqual(opstr, "l.fsqrt") {
			f32P := alEqual(alStr(d0Ty), "f32")
			ety := func() any { if alTruthy(f32P) { return "f32" }; return "f64" }()
			dx := xaBeA64OpFprId(d0Xloc)
			tx := func() any { if (dx >= 0) { return dx }; return 30 }()
			s0 := xaBeA64LoadOpFprTyped(alHead(args), ety, tx, locMap, vmap, fr, dataMap, st)
			s1 := func() any {
				if alTruthy(f32P) {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("fcvt-ds"), tx, tx}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("fsqrt-d"), tx, tx}, __th_2)
					return xaBeA64Emit([]any{alSym("fcvt-sd"), tx, tx}, __th_3)
				} else {
					return xaBeA64Emit([]any{alSym("fsqrt-d"), tx, tx}, s0)
				}
			}()
			return xaBeA64StoreFpr(d0Xloc, tx, fr, s1)
		} else if (alEqual(opstr, "l.ffloor") || alEqual(opstr, "l.fceil") || alEqual(opstr, "l.ftrunc")) {
			aop := func() any {
				if alEqual(opstr, "l.ffloor") {
					return alSym("frintm-d")
				} else if alEqual(opstr, "l.fceil") {
					return alSym("frintp-d")
				} else {
					return alSym("frintz-d")
				}
			}()
			dx := xaBeA64OpFprId(d0Xloc)
			tx := func() any { if (dx >= 0) { return dx }; return 30 }()
			s0 := xaBeA64LoadOpFprTyped(alHead(args), "f64", tx, locMap, vmap, fr, dataMap, st)
			s1 := xaBeA64Emit([]any{aop, tx, tx}, s0)
			return xaBeA64StoreFpr(d0Xloc, tx, fr, s1)
		} else if alEqual(opstr, "l.fma") {
			return xaBeA64EmitFma(
				d0Xloc,
				d0Ty,
				nth(0, args),
				nth(1, args),
				nth(2, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.fmsub") {
			return xaBeA64EmitFmaOp(
				true,
				d0Xloc,
				d0Ty,
				nth(0, args),
				nth(1, args),
				nth(2, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.f16.widen") {
			return xaBeA64EmitF16Widen(d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.f16.narrow") {
			return xaBeA64EmitF16Narrow(d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.fcmp") {
			return xaBeA64EmitFcmp(d0Xloc, args, valtbl, locMap, vmap, fr, dataMap, st)
		} else if (alEqual(opstr, "l.fmin") || alEqual(opstr, "l.fmax")) {
			return xaBeA64EmitFminmax(opstr, d0Xloc, nth(0, args), nth(1, args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.fence") {
			ioOrd := xaAirVIoFenceOrd(args, xaAirInstAttrs(ins))
			if alEqual(ioOrd, "io-acq") {
				return xaBeA64Emit([]any{alSym("dmb-oshld")}, st)
			} else if alEqual(ioOrd, "io-rel") {
				return xaBeA64Emit([]any{alSym("dmb-osh")}, st)
			} else if alEqual(ioOrd, "io-seq") {
				return xaBeA64Emit([]any{alSym("dsb-sy")}, st)
			} else {
				ord := func() any {
					h := xaAirVGetAttr(xaAirInstAttrs(ins), "ord")
					if (h == nil) {
						return "sc"
					} else {
						return alStr(alTail(h))
					}
				}()
				if (alEqual(ord, "sc") || alEqual(ord, "acqrel")) {
					return xaBeA64Emit([]any{alSym("dmb-ish")}, st)
				} else {
					return st
				}
			}
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 122:
		if alEqual(opstr, "l.zext") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			sty := alStr(xaAirVOpType(srcOp, valtbl))
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			st1 := xaBeA64LoadOpGpr(srcOp, rD, locMap, vmap, fr, nil, dataMap, st)
			__th_1 := func() any {
				if (!(alEqual(sty, "b1"))) {
					return xaBeA64WrapRegWidth(rD, sty, nil, st1)
				} else if alTruthy(xaAirOptLCmpResultP(srcOp, valtbl)) {
					return st1
				} else {
					return xaBeA64Emit([]any{alSym("and-bm"), rD, rD, 0, 0}, st1)
				}
			}()
			__th_2 := xaBeA64WrapRegWidth(rD, alStr(d0Ty), true, __th_1)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		return xaBeA64LowerInstOpG5(st, opstr, args, dsts, dataMap, locMap, vmap, fr, valtbl, d0Ty, d0Xloc)
	}
}

// Dispatch group 5 of `xa-be-a64-lower-inst-op-low` covering the `109` through `120` arms, split out to
// respect the function size cap; unmatched keys fall through to `xa-be-a64-lower-inst-op-g6`.
// local
func xaBeA64LowerInstOpG5(st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, valtbl any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 109:
		if alEqual(opstr, "l.mul") {
			return xaBeA64EmitAluGpr(
				alSym("mul"),
				alSym("mul"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				alStr(d0Ty),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if alEqual(opstr, "l.mul.ovf") {
			d1Xloc := xaBeA64VregLoc(xaAirVDstName(nth(1, dsts)), locMap, vmap, fr)
			return alTail(xaBeA64EmitAluOvfCore(
				alSym("mul-ovf"),
				d0Xloc,
				d1Xloc,
				true,
				nth(0, args),
				nth(1, args),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			))
		} else if alEqual(opstr, "l.mulh") {
			opA := nth(0, args)
			opB := nth(1, args)
			dg := xaBeA64OpGprId(d0Xloc)
			ag := func() any { if alEq(xaAirVOpTag(opA), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opA), locMap, vmap, fr)) }; return -1 }()
			bg := func() any { if alEq(xaAirVOpTag(opB), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(opB), locMap, vmap, fr)) }; return -1 }()
			rD := func() any { if (dg >= 0) { return dg }; return 16 }()
			ra := func() any { if (ag >= 0) { return ag }; return 16 }()
			rb := func() any { if (bg >= 0) { return bg }; return 17 }()
			st1 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(opA, 16, locMap, vmap, fr, nil, dataMap, st) }()
			st2 := func() any { if (bg >= 0) { return st1 }; return xaBeA64LoadOpGpr(opB, 17, locMap, vmap, fr, nil, dataMap, st1) }()
			__th_1 := st2
			__th_2 := xaBeA64Emit([]any{alSym("smulh"), rD, ra, rb}, __th_1)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
		} else if alEqual(opstr, "l.memcpy") {
			opLen := nth(2, args)
			immP := (alEq(xaAirVOpTag(opLen), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(opLen)) &&
				(!f64p(xaAirVOpArg1(opLen))))
			immN := func() any { if alTruthy(immP) { return xaAirVOpArg1(opLen) }; return -1 }()
			if (alTruthy(immP) && (immN <= 0)) {
				return st
			} else if (alTruthy(immP) && (immN <= 64)) {
				__th_1 := st
				__th_2 := xaBeA64EmitFixedArgsSetup(
					[]any{nth(0, args), nth(1, args)},
					nil,
					valtbl,
					locMap,
					vmap,
					fr,
					dataMap,
					__th_1,
				)
				return xaBeA64EmitMemcpyUnroll(0, immN, __th_2)
			} else {
				l8R := xaBeA64NewLbl(".Lmcp8_", st)
				l8 := alHead(l8R)
				ltR := xaBeA64NewLbl(".Lmcpt_", alTail(l8R))
				lt := alHead(ltR)
				ltlR := xaBeA64NewLbl(".Lmcptl_", alTail(ltR))
				ltl := alHead(ltlR)
				ldnR := xaBeA64NewLbl(".Lmcdn_", alTail(ltlR))
				ldn := alHead(ldnR)
				__th_1 := alTail(ldnR)
				__th_2 := xaBeA64EmitFixedArgsSetup(args, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 0}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("bcond"), "le", ldn}, __th_3)
				__th_5 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 8}, __th_4)
				__th_6 := xaBeA64Emit([]any{alSym("bcond"), "lo", lt}, __th_5)
				__th_7 := xaBeA64Emit([]any{alSym("lbl"), l8}, __th_6)
				__th_8 := xaBeA64Emit([]any{alSym("ldr-x"), 16, 1, 0}, __th_7)
				__th_9 := xaBeA64Emit([]any{alSym("str-x"), 16, 0, 0}, __th_8)
				__th_10 := xaBeA64Emit([]any{alSym("add-i"), 1, 1, 8}, __th_9)
				__th_11 := xaBeA64Emit([]any{alSym("add-i"), 0, 0, 8}, __th_10)
				__th_12 := xaBeA64Emit([]any{alSym("sub-i"), 2, 2, 8}, __th_11)
				__th_13 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 8}, __th_12)
				__th_14 := xaBeA64Emit([]any{alSym("bcond"), "cs", l8}, __th_13)
				__th_15 := xaBeA64Emit([]any{alSym("lbl"), lt}, __th_14)
				__th_16 := xaBeA64Emit([]any{alSym("cbz"), 2, ldn}, __th_15)
				__th_17 := xaBeA64Emit([]any{alSym("lbl"), ltl}, __th_16)
				__th_18 := xaBeA64Emit([]any{alSym("ldr-b"), 16, 1, 0}, __th_17)
				__th_19 := xaBeA64Emit([]any{alSym("str-b"), 16, 0, 0}, __th_18)
				__th_20 := xaBeA64Emit([]any{alSym("add-i"), 1, 1, 1}, __th_19)
				__th_21 := xaBeA64Emit([]any{alSym("add-i"), 0, 0, 1}, __th_20)
				__th_22 := xaBeA64Emit([]any{alSym("subs-i"), 2, 2, 1}, __th_21)
				__th_23 := xaBeA64Emit([]any{alSym("bcond"), "ne", ltl}, __th_22)
				return xaBeA64Emit([]any{alSym("lbl"), ldn}, __th_23)
			}
		} else if alEqual(opstr, "l.memset") {
			l8R := xaBeA64NewLbl(".Lmset8_", st)
			l8 := alHead(l8R)
			ltR := xaBeA64NewLbl(".Lmsett_", alTail(l8R))
			lt := alHead(ltR)
			ltlR := xaBeA64NewLbl(".Lmsettl_", alTail(ltR))
			ltl := alHead(ltlR)
			ldnR := xaBeA64NewLbl(".Lmsdn_", alTail(ltlR))
			ldn := alHead(ldnR)
			__th_1 := alTail(ldnR)
			__th_2 := xaBeA64EmitFixedArgsSetup(args, nil, valtbl, locMap, vmap, fr, dataMap, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 0}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("bcond"), "le", ldn}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 8}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("bcond"), "lo", lt}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("and-bm"), 1, 1, 0, 7}, __th_6)
			__th_8 := xaBeA64EmitImm64(16, 72340172838076673, __th_7)
			__th_9 := xaBeA64Emit([]any{alSym("mul"), 3, 1, 16}, __th_8)
			__th_10 := xaBeA64Emit([]any{alSym("lbl"), l8}, __th_9)
			__th_11 := xaBeA64Emit([]any{alSym("str-x"), 3, 0, 0}, __th_10)
			__th_12 := xaBeA64Emit([]any{alSym("add-i"), 0, 0, 8}, __th_11)
			__th_13 := xaBeA64Emit([]any{alSym("sub-i"), 2, 2, 8}, __th_12)
			__th_14 := xaBeA64Emit([]any{alSym("cmp-i"), 2, 8}, __th_13)
			__th_15 := xaBeA64Emit([]any{alSym("bcond"), "cs", l8}, __th_14)
			__th_16 := xaBeA64Emit([]any{alSym("lbl"), lt}, __th_15)
			__th_17 := xaBeA64Emit([]any{alSym("cbz"), 2, ldn}, __th_16)
			__th_18 := xaBeA64Emit([]any{alSym("lbl"), ltl}, __th_17)
			__th_19 := xaBeA64Emit([]any{alSym("str-b"), 1, 0, 0}, __th_18)
			__th_20 := xaBeA64Emit([]any{alSym("add-i"), 0, 0, 1}, __th_19)
			__th_21 := xaBeA64Emit([]any{alSym("subs-i"), 2, 2, 1}, __th_20)
			__th_22 := xaBeA64Emit([]any{alSym("bcond"), "ne", ltl}, __th_21)
			return xaBeA64Emit([]any{alSym("lbl"), ldn}, __th_22)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 111:
		if alEqual(opstr, "l.or") {
			return xaBeA64EmitAluGpr(
				alSym("orr-r"),
				alSym("or"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				alStr(d0Ty),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 120:
		if alEqual(opstr, "l.xor") {
			return xaBeA64EmitAluGpr(
				alSym("eor-r"),
				alSym("xor"),
				d0Xloc,
				nth(0, args),
				nth(1, args),
				alStr(d0Ty),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else if (alEqual(opstr, "l.xchg") || alEqual(opstr, "l.xadd")) {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return alStr(d0Ty) }()
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			return xaBeA64EmitAtomic(
				func() any { if alEqual(opstr, "l.xadd") { return "xadd" }; return "xchg" }(),
				mty,
				dsts,
				rem,
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		return xaBeA64LowerInstOpG6(st, opstr, args, dsts, dataMap, locMap, vmap, fr, d0Ty, d0Xloc)
	}
}

// Dispatch group 6 of `xa-be-a64-lower-inst-op-low` covering the `99` through `114` arms, split out to
// respect the function size cap; it also holds the original fallback.
// local
func xaBeA64LowerInstOpG6(st any, opstr any, args any, dsts any, dataMap any, locMap any, vmap any, fr any, d0Ty any, d0Xloc any) any {
	__xar_case_k := func() any { if (alLen(opstr) > 2) { return alAt(opstr, 2) }; return 0 }()
	switch __xar_case_k {
	case 99:
		if alEqual(opstr, "l.clo.self") {
			return st
		} else if alEqual(opstr, "l.cvt.i64.f64") {
			dg := xaBeA64OpGprId(d0Xloc)
			rD := func() any { if (dg >= 0) { return dg }; return 17 }()
			sx := xaBeA64OpFprReg(alHead(args), locMap, vmap, fr)
			rs := func() any { if (sx >= 0) { return sx }; return 30 }()
			__th_1 := func() any { if (sx >= 0) { return st }; return xaBeA64LoadOpFpr(alHead(args), 30, locMap, vmap, fr, dataMap, st) }()
			__th_2 := xaBeA64Emit([]any{alSym("fcvtzs-xd"), rD, rs}, __th_1)
			__th_3 := xaBeA64Emit([]any{alSym("movz"), 16, 32768, 3}, __th_2)
			__th_4 := xaBeA64Emit([]any{alSym("adds-i"), 31, rD, 1}, __th_3)
			__th_5 := xaBeA64Emit([]any{alSym("csel"), rD, 16, rD, "vs"}, __th_4)
			__th_6 := xaBeA64Emit([]any{alSym("fcmp-d"), rs, rs}, __th_5)
			__th_7 := xaBeA64Emit([]any{alSym("csel"), rD, 16, rD, "vs"}, __th_6)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_7)
		} else if alEqual(opstr, "l.cvt.f64.i64") {
			dx := xaBeA64OpFprId(d0Xloc)
			tx := func() any { if (dx >= 0) { return dx }; return 30 }()
			ag := xaBeA64OpGprReg(alHead(args), locMap, vmap, fr)
			ra := func() any { if (ag >= 0) { return ag }; return 16 }()
			__th_1 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(alHead(args), 16, locMap, vmap, fr, nil, dataMap, st) }()
			__th_2 := xaBeA64Emit([]any{alSym("scvtf-dx"), tx, ra}, __th_1)
			return xaBeA64StoreFpr(d0Xloc, tx, fr, __th_2)
		} else if alEqual(opstr, "l.cvt.f32.f64") {
			return xaBeA64EmitFcvt(alSym("fcvt-sd"), "f64", d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.cvt.f64.f32") {
			return xaBeA64EmitFcvt(alSym("fcvt-ds"), "f32", d0Xloc, alHead(args), locMap, vmap, fr, dataMap, st)
		} else if alEqual(opstr, "l.ctz") {
			a0 := alHead(args)
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			ag := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(a0), locMap, vmap, fr)) }; return -1 }()
			if (ag >= 0) {
				__th_1 := st
				__th_2 := xaBeA64Emit([]any{alSym("rbit"), rD, ag}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("clz"), rD, rD}, __th_2)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(a0, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("rbit"), rD, rD}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("clz"), rD, rD}, __th_3)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_4)
			}
		} else if alEqual(opstr, "l.clz") {
			a0 := alHead(args)
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			ag := func() any { if alEq(xaAirVOpTag(a0), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(a0), locMap, vmap, fr)) }; return -1 }()
			if (ag >= 0) {
				__th_1 := st
				__th_2 := xaBeA64Emit([]any{alSym("clz"), rD, ag}, __th_1)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
			} else {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(a0, rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("clz"), rD, rD}, __th_2)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
			}
		} else if alEqual(opstr, "l.cycles") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("mrs-cntvct"), rD}, __th_1)
			return xaBeA64StoreGpr(d0Xloc, rD, __th_2)
		} else if alEqual(opstr, "l.cpu.has") {
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			raw := func() any { if ((!(a0 == nil)) && stringp(xaAirVOpArg1(a0))) { return stringDowncase(xaAirVOpArg1(a0)) }; return "" }()
			v := func() any { if (alEqual(raw, "asimd") || alEqual(raw, "neon") || alEqual(raw, "fp")) { return 1 }; return 0 }()
			return xaBeA64StoreConstXloc(d0Xloc, []any{alSym("imm-i"), v}, nil, nil, st)
		} else if alEqual(opstr, "l.cas") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			mty := func() any { if alTruthy(hasTy) { return alStr(xaAirVOpArg1(alHead(args))) }; return alStr(d0Ty) }()
			rem := func() any { if alTruthy(hasTy) { return alTail(args) }; return args }()
			return xaBeA64EmitAtomic("cas", mty, dsts, rem, locMap, vmap, fr, dataMap, st)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 98:
		if alEqual(opstr, "l.bitcast") {
			hasTy := (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")))
			srcOp := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
			dty := alStr(d0Ty)
			if (alEqual(dty, "f32") && alEq(xaAirVOpTag(srcOp), alSym("imm-f"))) {
				dx := xaBeA64OpFprId(d0Xloc)
				tx := func() any { if (dx >= 0) { return dx }; return 30 }()
				__th_1 := st
				__th_2 := xaBeA64LoadOpFprTyped(srcOp, "f32", tx, locMap, vmap, fr, dataMap, __th_1)
				return xaBeA64StoreFpr(d0Xloc, tx, fr, __th_2)
			} else if (alEqual(dty, "f64") && alTruthy(xaBeA64F64ImmToFprP(d0Xloc, srcOp))) {
				return xaBeA64EmitF64ImmToFpr(d0Xloc, srcOp, st)
			} else if alEqual(dty, "i32") {
				s1 := xaBeA64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, nil, dataMap, st)
				dg := xaBeA64OpGprId(d0Xloc)
				if (dg >= 0) {
					return xaBeA64WrapRegWidth(dg, "i32", true, s1)
				} else {
					__th_1 := s1
					__th_2 := xaBeA64LoadGpr(d0Xloc, 16, __th_1)
					__th_3 := xaBeA64WrapRegWidth(16, "i32", true, __th_2)
					return xaBeA64StoreGpr(d0Xloc, 16, __th_3)
				}
			} else {
				return xaBeA64MoveOpToXloc(d0Xloc, srcOp, locMap, vmap, fr, nil, dataMap, st)
			}
		} else if alEqual(opstr, "l.bswap") {
			rD := func() any { if (xaBeA64OpGprId(d0Xloc) >= 0) { return xaBeA64OpGprId(d0Xloc) }; return 16 }()
			dty := alStr(d0Ty)
			s0 := xaBeA64LoadOpGpr(alHead(args), rD, locMap, vmap, fr, nil, dataMap, st)
			s1 := func() any {
				if alEqual(dty, "i8") {
					return xaBeA64WrapRegWidth(rD, "i8", true, s0)
				} else if alEqual(dty, "i16") {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("rev"), rD, rD}, __th_1)
					__th_3 := xaBeA64Emit([]any{alSym("ubfm"), rD, rD, 48, 63}, __th_2)
					return xaBeA64WrapRegWidth(rD, "i16", true, __th_3)
				} else if alEqual(dty, "i32") {
					__th_1 := s0
					__th_2 := xaBeA64Emit([]any{alSym("rev32"), rD, rD}, __th_1)
					return xaBeA64WrapRegWidth(rD, "i32", true, __th_2)
				} else {
					return xaBeA64Emit([]any{alSym("rev"), rD, rD}, s0)
				}
			}()
			return xaBeA64StoreGpr(d0Xloc, rD, s1)
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	case 114:
		if alEqual(opstr, "l.rotr32") {
			dg := xaBeA64OpGprId(d0Xloc)
			rD := func() any { if (dg >= 0) { return dg }; return 16 }()
			wrapTy := func() any { if alEqual(alStr(d0Ty), "i32") { return "i32" }; return "i64" }()
			if alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(nth(0, args), rD, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("ror-i32"), rD, rD, alMod(xaAirVOpArg1(nth(1, args)), 32)}, __th_2)
				__th_4 := xaBeA64WrapRegWidth(rD, wrapTy, true, __th_3)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_4)
			} else {
				ag := func() any { if alEq(xaAirVOpTag(nth(0, args)), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(nth(0, args)), locMap, vmap, fr)) }; return -1 }()
				bg := func() any { if alEq(xaAirVOpTag(nth(1, args)), alSym("var")) { return xaBeA64OpGprId(xaBeA64VregLoc(xaAirVOpArg1(nth(1, args)), locMap, vmap, fr)) }; return -1 }()
				ra := func() any { if (ag >= 0) { return ag }; return 16 }()
				rb := func() any { if (bg >= 0) { return bg }; return 17 }()
				s0 := func() any { if (ag < 0) { return xaBeA64LoadOpGpr(nth(0, args), ra, locMap, vmap, fr, nil, dataMap, st) }; return st }()
				s1 := func() any { if (bg < 0) { return xaBeA64LoadOpGpr(nth(1, args), rb, locMap, vmap, fr, nil, dataMap, s0) }; return s0 }()
				__th_1 := s1
				__th_2 := xaBeA64Emit([]any{alSym("rorv32"), rD, ra, rb}, __th_1)
				__th_3 := xaBeA64WrapRegWidth(rD, wrapTy, true, __th_2)
				return xaBeA64StoreGpr(d0Xloc, rD, __th_3)
			}
		} else {
			panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
		}
	default:
		panic(alCat("Unsupported AIR-L instruction in xa_be_a64: ", opstr))
	}
}

// Return exact shift count `k` in `1..62` when integer `c` equals `2^k`, else `-1`.
func xaBeA64ImmPow2K62(c any) int64 {
	if ((!numberp(c)) || f64p(c) || (c < 2)) {
		return -1
	} else if (c <= 576460752303423488) {
		return xaBeA64ImmPow2K(c)
	} else if alEqual(c, 1152921504606846976) {
		return 60
	} else if alEqual(c, 2305843009213693952) {
		return 61
	} else if alEqual(c, 4611686018427387904) {
		return 62
	} else {
		return -1
	}
}

// Materialize optional overflow flag `d-flag` from NZCV condition `cc` and return `(cc . st)`.
// local
func xaBeA64MulOvfFinish(cc any, dFlag any, matFlagP any, fg any, st any) any {
	if (!alTruthy(matFlagP)) {
		return alCons(cc, st)
	} else {
		rFlg := func() any { if (fg >= 0) { return fg }; return 16 }()
		return alCons(cc, func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("cset"), rFlg, cc}, __th_1)
			return xaBeA64StoreGpr(dFlag, rFlg, __th_2)
		}())
	}
}

// Emit zero-flag / constant-zero overflow result for `l.mul.ovf` by `0` or `1` without touching `smulh`/`x11`.
// Returns `("never" . st)` when `mat-flag-p` is nil so fused `br` jumps/falls through directly to the non-overflow block.
// local
func xaBeA64MulOvfNoovf(dFlag any, matFlagP any, fg any, st any) any {
	if (!alTruthy(matFlagP)) {
		return alCons("never", st)
	} else {
		rFlg := func() any { if (fg >= 0) { return fg }; return 16 }()
		return alCons("ne", func() any {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("movz"), rFlg, 0, 0}, __th_1)
			return xaBeA64StoreGpr(dFlag, rFlg, __th_2)
		}())
	}
}

// Strength-reduce `l.mul.ovf` by `0`, `1`, `-1` (`negs` + `vs`), or `2^k` (`ubfm` + `cmp-r-asr`), or return nil.
// local
func xaBeA64EmitMulOvfImm(dRes any, dFlag any, matFlagP any, dg any, fg any, lhs any, ag any, c any, locMap any, vmap any, fr any, dataMap any, st any) any {
	if alEqual(c, 0) {
		rRes := func() any { if (dg >= 0) { return dg }; return 16 }()
		s1 := xaBeA64Emit([]any{alSym("movz"), rRes, 0, 0}, st)
		s2 := func() any { if (dg < 0) { return xaBeA64StoreGpr(dRes, rRes, s1) }; return s1 }()
		return xaBeA64MulOvfNoovf(dFlag, matFlagP, fg, s2)
	} else if alEqual(c, 1) {
		s1 := func() any { if (alHead(dRes) == nil) { return st }; return xaBeA64MoveOpToXloc(dRes, lhs, locMap, vmap, fr, nil, dataMap, st) }()
		return xaBeA64MulOvfNoovf(dFlag, matFlagP, fg, s1)
	} else if alEqual(c, -1) {
		ra := func() any { if (ag >= 0) { return ag }; return 16 }()
		rRes := func() any { if (dg >= 0) { return dg }; return 16 }()
		s0 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, 16, locMap, vmap, fr, nil, dataMap, st) }()
		s1 := xaBeA64Emit([]any{alSym("subs-r"), rRes, 31, ra}, s0)
		s2 := func() any { if (dg < 0) { return xaBeA64StoreGpr(dRes, rRes, s1) }; return s1 }()
		return xaBeA64MulOvfFinish("vs", dFlag, matFlagP, fg, s2)
	} else {
		k := xaBeA64ImmPow2K62(c)
		if (k <= 0) {
			return nil
		} else if ((ag >= 0) && (dg >= 0) && (!(dg == ag))) {
			return xaBeA64MulOvfFinish(
				"ne",
				dFlag,
				matFlagP,
				fg,
				func() any {
					__th_1 := st
					__th_2 := xaBeA64Emit([]any{alSym("ubfm"), dg, ag, alWrap((64 - k)), alWrap((63 - k))}, __th_1)
					return xaBeA64Emit([]any{alSym("cmp-r-asr"), ag, dg, k}, __th_2)
				}(),
			)
		} else {
			ra := func() any { if (ag >= 0) { return ag }; return 17 }()
			s0 := func() any { if (ag >= 0) { return st }; return xaBeA64LoadOpGpr(lhs, 17, locMap, vmap, fr, nil, dataMap, st) }()
			s1 := func() any {
				__th_1 := s0
				__th_2 := xaBeA64Emit([]any{alSym("ubfm"), 16, ra, alWrap((64 - k)), alWrap((63 - k))}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("cmp-r-asr"), ra, 16, k}, __th_2)
				return xaBeA64StoreGpr(dRes, 16, __th_3)
			}()
			return xaBeA64MulOvfFinish("ne", dFlag, matFlagP, fg, s1)
		}
	}
}

// Lower `l.mul.ovf` using power-of-2/`±1`/`0` strength reduction and zero-spill `x17`/`x16` scratch when any operand is in a GPR.
func xaBeA64EmitMulOvfCore(dRes any, dFlag any, matFlagP any, dg any, fg any, lhs any, rhs any, ag any, bg any, locMap any, vmap any, fr any, dataMap any, st any) any {
	rImmP := alEq(xaAirVOpTag(rhs), alSym("imm-i"))
	immRes := func() any {
		if alTruthy(rImmP) {
			return xaBeA64EmitMulOvfImm(
				dRes,
				dFlag,
				matFlagP,
				dg,
				fg,
				lhs,
				ag,
				xaAirVOpArg1(rhs),
				locMap,
				vmap,
				fr,
				dataMap,
				st,
			)
		} else {
			return nil
		}
	}()
	if (!(immRes == nil)) {
		return immRes
	} else {
		rRes := func() any { if (dg >= 0) { return dg }; return 17 }()
		sCore := func() any {
			if ((ag >= 0) && (bg >= 0)) {
				__th_1 := st
				__th_2 := xaBeA64Emit([]any{alSym("smulh"), 16, ag, bg}, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("mul"), rRes, ag, bg}, __th_2)
				return xaBeA64Emit([]any{alSym("cmp-r-asr63"), 16, rRes}, __th_3)
			} else if (ag >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(rhs, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("smulh"), 16, ag, 17}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("mul"), rRes, ag, 17}, __th_3)
				return xaBeA64Emit([]any{alSym("cmp-r-asr63"), 16, rRes}, __th_4)
			} else if (bg >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(lhs, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64Emit([]any{alSym("smulh"), 16, 17, bg}, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("mul"), rRes, 17, bg}, __th_3)
				return xaBeA64Emit([]any{alSym("cmp-r-asr63"), 16, rRes}, __th_4)
			} else if (dg >= 0) {
				__th_1 := st
				__th_2 := xaBeA64LoadOpGpr(lhs, 17, locMap, vmap, fr, nil, dataMap, __th_1)
				__th_3 := xaBeA64LoadOpGpr(rhs, 16, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeA64Emit([]any{alSym("mul"), dg, 17, 16}, __th_3)
				__th_5 := xaBeA64Emit([]any{alSym("smulh"), 16, 17, 16}, __th_4)
				return xaBeA64Emit([]any{alSym("cmp-r-asr63"), 16, dg}, __th_5)
			} else {
				t0 := xaBeA64PickGprTemp(nil)
				tmp0 := xaBeA64FrTmp0(fr)
				__th_1 := st
				__th_2 := xaBeA64EmitStoreOff(alSym("x"), t0, 29, tmp0, 17, __th_1)
				__th_3 := xaBeA64LoadOpGpr(lhs, t0, locMap, vmap, fr, nil, dataMap, __th_2)
				__th_4 := xaBeA64LoadOpGpr(rhs, 17, locMap, vmap, fr, nil, dataMap, __th_3)
				__th_5 := xaBeA64Emit([]any{alSym("smulh"), 16, t0, 17}, __th_4)
				__th_6 := xaBeA64Emit([]any{alSym("mul"), 17, t0, 17}, __th_5)
				__th_7 := xaBeA64Emit([]any{alSym("cmp-r-asr63"), 16, 17}, __th_6)
				return xaBeA64EmitLoadOff(alSym("x"), t0, 29, tmp0, 17, __th_7)
			}
		}()
		sSt := func() any {
			if (dg < 0) {
				__th_1 := sCore
				__th_2 := xaBeA64Emit([]any{alSym("mov-rr"), 16, 17}, __th_1)
				return xaBeA64StoreGpr(dRes, 16, __th_2)
			} else {
				return sCore
			}
		}()
		return xaBeA64MulOvfFinish("ne", dFlag, matFlagP, fg, sSt)
	}
}

