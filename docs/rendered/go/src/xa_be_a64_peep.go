// [Alien pure view (go) | 239 fns, 0 structs | 0 effectful]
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
func alMapFold[A any, K comparable, V any](fn func(A, K, V) A, init A, m map[K]V) A {
	acc := init
	for k, v := range m {
		acc = fn(acc, k, v)
	}
	return acc
}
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

// Encode an f64 bit pattern as the 8-bit VFP immediate of `fmov Dd, #imm`, or return -1 when it is not representable
// (the low 48 bits must be zero and the exponent must be `!b:bbbbbbbb:cd`).
func xaBeA64FmovImm8(bits any) any {
	cs := xaBeA64U64Chunks(bits)
	w3 := nth(3, cs)
	if (!((nth(0, cs) == 0) && (nth(1, cs) == 0) && (nth(2, cs) == 0))) {
		return -1
	} else {
		b := (alShr(w3, 13) & 1)
		mid := (alShr(w3, 6) & 255)
		nb := (alShr(w3, 14) & 1)
		if ((mid == func() any { if (b == 1) { return 255 }; return 0 }()) && (nb == alWrap((1 - b)))) {
			return (alWrap(alShl(alShr(w3, 15), 7)) | (alWrap(alShl(b, 6)) | (alWrap(alShl((alShr(w3, 4) & 3), 4)) | (w3 & 15))))
		} else {
			return -1
		}
	}
}

// Decode the raw IEEE-754 bit pattern of an `imm-f` AIR operand payload (special names, `#x` hex, or decimal).
func xaBeA64ImmFBits(a1 any) any {
	spbits := xaBeA64FloatSpecialBits(a1)
	if (!(spbits == nil)) {
		return spbits
	} else if alTruthy(xaAirHexImmP(a1)) {
		return xaBeA64ParseHexI64(a1)
	} else {
		return xaBeA64F64ToBits(f64(a1))
	}
}

// Scan reversed cmod data list `xs` (up to `lim` items) for an immutable 8B `xba_dfk_` pool entry matching `bits`.
// local
func xaBeA64FindF64PoolLbl(xs any, bits any, lim any) any {
	if ((xs == nil) || (lim <= 0)) {
		return nil
	} else {
		d0 := alHead(xs)
		r1 := alTail(xs)
		if (pairp(d0) &&
			alEq(alHead(d0), 46) &&
			alEqual(alHead(alTail(d0)), bits) &&
			pairp(r1) &&
			pairp(alHead(r1)) &&
			alEq(alHead(alHead(r1)), 0) &&
			stringp(alHead(alTail(alHead(r1)))) &&
			alTruthy(func() any {
				p := stringFind(alHead(alTail(alHead(r1))), "xba_dfk_", 0)
				return (numberp(p) && (p >= 0))
			}()) &&
			pairp(alTail(r1)) &&
			alEqual(alHead(alTail(r1)), []any{50})) {
			return alHead(alTail(alHead(r1)))
		} else {
			return xaBeA64FindF64PoolLbl(r1, bits, alWrap((lim - 1)))
		}
	}
}

// Materialize f64 bits into FPR `freg` with the shortest sequence: `movi` for +0.0, one `fmov #imm8`, a deduplicated
// data-pool `adrp`+`add`+`ldr d` through GPR `tmp` when move-wide needs >= 3 insns, else move-wide + `fmov`.
func xaBeA64EmitF64BitsFpr(bits any, freg any, tmp any, st any) any {
	imm8 := xaBeA64FmovImm8(bits)
	if alEqual(bits, 0) {
		return xaBeA64Emit([]any{alSym("v-movi0"), freg}, st)
	} else if (imm8 >= 0) {
		return xaBeA64Emit([]any{alSym("fmov-di"), freg, imm8}, st)
	} else if (xaListLen(xaBeA64EmitImm64Onto(tmp, bits, nil)) >= 3) {
		hit := xaBeA64FindF64PoolLbl(xaCmodXcmdata(nth(2, st)), bits, 512)
		if (!(hit == nil)) {
			__th_1 := st
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), tmp, hit}, __th_1)
			return xaBeA64EmitLoadOff(alSym("d"), freg, tmp, 0, 17, __th_2)
		} else {
			lp := xaBeA64NewDataLbl("xba_dfk_", st)
			lbl := alHead(lp)
			st1 := alTail(lp)
			cm1 := func() any {
				__th_1 := nth(2, st1)
				__th_2 := xaCmodEmitData([]any{50}, __th_1)
				__th_3 := xaCmodEmitData([]any{0, lbl}, __th_2)
				return xaCmodEmitData([]any{46, bits}, __th_3)
			}()
			__th_1 := []any{nth(0, st1), nth(1, st1), cm1}
			__th_2 := xaBeA64Emit([]any{alSym("adr-lbl"), tmp, lbl}, __th_1)
			return xaBeA64EmitLoadOff(alSym("d"), freg, tmp, 0, 17, __th_2)
		}
	} else {
		__th_1 := st
		__th_2 := xaBeA64EmitImm64(tmp, bits, __th_1)
		return xaBeA64Emit([]any{alSym("fmov-dx"), freg, tmp}, __th_2)
	}
}

// Load a constant AIR operand into FPR `freg`: `imm-f` payloads use `xa-be-a64-emit-f64-bits-fpr`, every other constant
// keeps the GPR staging through `tmp` + `fmov`.
func xaBeA64LoadConstFpr(op any, freg any, tmp any, dataMap any, st any) any {
	if alEq(xaAirVOpTag(op), alSym("imm-f")) {
		return xaBeA64EmitF64BitsFpr(xaBeA64ImmFBits(xaAirVOpArg1(op)), freg, tmp, st)
	} else {
		__th_1 := st
		__th_2 := xaBeA64LoadConstReg(op, tmp, nil, dataMap, __th_1)
		return xaBeA64Emit([]any{alSym("fmov-dx"), freg, tmp}, __th_2)
	}
}

// True when `l.bitcast` of constant `op` into f64 location `xloc` can use the FPR constant forms: the destination is an
// FPR and the operand is raw integer bits (`imm-i`) or an `imm-f` literal.
func xaBeA64F64ImmToFprP(xloc any, op any) any {
	tag := xaAirVOpTag(op)
	a1 := xaAirVOpArg1(op)
	return ((xaBeA64OpFprId(xloc) >= 0) &&
		((alEq(tag, alSym("imm-i")) && numberp(a1) && (!f64p(a1))) || alEq(tag, alSym("imm-f"))))
}

// Materialize the constant f64 operand `op` straight into the FPR named by `xloc` (staging through `x16` if needed).
func xaBeA64EmitF64ImmToFpr(xloc any, op any, st any) any {
	a1 := xaAirVOpArg1(op)
	bits := func() any { if alEq(xaAirVOpTag(op), alSym("imm-f")) { return xaBeA64ImmFBits(a1) }; return a1 }()
	return xaBeA64EmitF64BitsFpr(bits, xaBeA64OpFprId(xloc), 16, st)
}

// Audited runtime leaves allowed inside NHR code: GC-free per `xa-be-a64-rt-nogc-p`, never arena entry/exit, never the
// variadic argv-staging ABI, and none of the helpers that read `hp`/`hl` or touch GC metadata.
func xaBeA64RtNhrP(callee any) any {
	return alAnd(
		stringp(callee),
		func() any {
			return alAnd(
				xaBeA64RtNogcP(callee),
				func() any {
					return ((!(alTruthy(stringEqAt(callee, 0, "rt_arena_")))) &&
						(!alTruthy(xaBeA64RtVariadicP(callee))) &&
						(!(alEqual(callee, "rt_rem_slot"))) &&
						(!(alEqual(callee, "rt_b_recv_stash_put"))) &&
						(!(alEqual(callee, "rt_ffi_memset"))) &&
						(!(alEqual(callee, "rt_fatal_str"))) &&
						(!(alEqual(callee, "rt_w1d_in_nursery"))) &&
						(!(alEqual(callee, "rt_w1d_vec_writable"))) &&
						(!(alEqual(callee, "rt_w1d_hash_seed"))) &&
						(!(alEqual(callee, "rt_w1d_strbuf_writable"))) &&
						(!(alEqual(callee, "rt_b_fx_add"))) &&
						(!(alEqual(callee, "rt_b_fx_sub"))) &&
						(!(alEqual(callee, "rt_b_fx_mul"))) &&
						(!(alEqual(callee, "rt_b_fx_div"))) &&
						(!(alEqual(callee, "rt_b_fx_mod"))))
				},
			)
		},
	)
}

// True for AIR-L `l.*` opcodes that may appear in NHR code (rejects allocation, GC polls, write barriers, syscalls,
// frame/heap/limit register access, thread-context slots and any `l.arena*` op).
func xaBeA64NhrLOpOkP(op any) any {
	return (!(alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "l.gc.poll") ||
		alEqual(op, "l.sys") ||
		alEqual(op, "l.store.wb") ||
		alEqual(op, "l.fp.get") ||
		alEqual(op, "l.hp.get") ||
		alEqual(op, "l.hp.set") ||
		alEqual(op, "l.hl.get") ||
		alEqual(op, "l.hl.set") ||
		alEqual(op, "l.tc.load") ||
		alEqual(op, "l.tc.store") ||
		alTruthy(stringEqAt(op, 0, "l.arena"))))
}

// Classify one call for NHR analysis: `deps` (t = none yet, list = module callees) or nil when the call is not provable.
func xaBeA64NhrCallDeps(op any, args any, attrs any, deps any) any {
	callee := xaAirVCalleeName(args)
	if ((callee == nil) || (pairp(attrs) && alTruthy(xaAirVHasAttrP(attrs, "safepoint")))) {
		return nil
	} else if alTruthy(xaAirVCallOpP(op)) {
		return alCons(callee, func() any { if alEq(deps, true) { return nil }; return deps }())
	} else if alTruthy(xaBeA64RtNhrP(callee)) {
		return deps
	} else {
		return nil
	}
}

// Scan one block's instructions for NHR eligibility, threading the dependency state (nil stops the scan).
func xaBeA64NhrInstDeps(insts any, i any, n any, deps any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		d1 := func() any {
			if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "call.rt")) {
				return xaBeA64NhrCallDeps(op, xaAirInstArgs(ins), xaAirInstAttrs(ins), deps)
			} else if (alEqual(op, "h.const") || alEqual(op, "h.refine")) {
				return deps
			} else if alTruthy(stringEqAt(op, 0, "v.")) {
				return deps
			} else if (alTruthy(stringEqAt(op, 0, "l.")) && alTruthy(xaBeA64NhrLOpOkP(op))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeA64NhrInstDeps(insts, alWrap((i + 1)), n, d1)
	}
}

// Scan every block (handler blocks and user traps disqualify; tail calls count as call-graph edges).
func xaBeA64NhrBlkDeps(blocks any, i any, n any, deps any) any {
	if ((deps == nil) || (i >= n)) {
		return deps
	} else {
		blk := xaAirVBlkAt(blocks, i)
		tm := xaAirBlkTerm(blk)
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		d1 := func() any {
			if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) {
				return nil
			} else if (alTruthy(xaAirVCallOpP(op)) || alEqual(op, "tailcall.rt")) {
				return xaBeA64NhrCallDeps(op, args, xaAirTermAttrs(tm), deps)
			} else if (alEqual(op, "ret") ||
				alEqual(op, "jump") ||
				alEqual(op, "br") ||
				alEqual(op, "switch") ||
				alEqual(op, "unreachable")) {
				return deps
			} else if (alEqual(op, "trap") && pairp(args) && (!(alEqual(alStr(xaAirVOpArg1(alHead(args))), "user")))) {
				return deps
			} else {
				return nil
			}
		}()
		return xaBeA64NhrBlkDeps(
			blocks,
			alWrap((i + 1)),
			n,
			xaBeA64NhrInstDeps(xaAirBlkInsts(blk), 0, xaAirVNinsts(xaAirBlkInsts(blk)), d1),
		)
	}
}

// Dependency state of one AIR-L function: t (leaf-like), a callee name list, or nil (not NHR).
func xaBeA64NhrFnDeps(fn any) any {
	blocks := xaAirFnBlocks(fn)
	return xaBeA64NhrBlkDeps(blocks, 0, xaAirVNblks(blocks), true)
}

// Collect optimistic NHR candidates and their call-graph edges for greatest-fixpoint pruning.
func xaBeA64NhrInit(funcs any, candidates any, edges any) any {
	if (funcs == nil) {
		return alCons(candidates, edges)
	} else {
		fn := alHead(funcs)
		nm := xaAirFnName(fn)
		deps := xaBeA64NhrFnDeps(fn)
		return xaBeA64NhrInit(
			alTail(funcs),
			func() any { if alTruthy(deps) { return alPut(candidates, nm, true) }; return candidates }(),
			func() any { if pairp(deps) { return alCons(alCons(nm, deps), edges) }; return edges }(),
		)
	}
}

// Prove transitive NHR over `funcs` (closed recursive cycles survive, calls leaving the set are pruned); returns the
// name map or nil when no function qualifies.
func xaBeA64ComputeNhrFns(funcs any) any {
	init := xaBeA64NhrInit(funcs, map[any]any{}, nil)
	m := xaBeA64SvFixpoint(alTail(init), alHead(init))
	if (alLen(m) == 0) {
		return nil
	} else {
		return m
	}
}

// True when every callee in `deps` is `self-nm` (self-recursion is the only call-graph edge a local check can close).
func xaBeA64NhrAllSelfP(deps any, selfNm any) any {
	if (deps == nil) {
		return true
	} else if alEqual(alHead(deps), selfNm) {
		return xaBeA64NhrAllSelfP(alTail(deps), selfNm)
	} else {
		return nil
	}
}

// Single-function NHR check used without module facts: leaf, NHR-runtime-only, or purely self-recursive functions.
func xaBeA64FnLocalNhrP(airFn any) any {
	deps := xaBeA64NhrFnDeps(airFn)
	if (deps == nil) {
		return nil
	} else if alEq(deps, true) {
		return true
	} else {
		return xaBeA64NhrAllSelfP(deps, xaAirFnName(airFn))
	}
}

// Resolve the NHR callee map for compiling `air-fn`: nil when disabled (fast RA, sandbox), a module map as given, or for
// `'local` the singleton self map when the function passes the local check.
func xaBeA64NhrResolve(nhr any, airFn any, cmod any, fastRaP any) any {
	if ((nhr == nil) || alTruthy(fastRaP) || alTruthy(xaCmodSandboxP(cmod))) {
		return nil
	} else if alEq(nhr, alSym("local")) {
		if alTruthy(xaBeA64FnLocalNhrP(airFn)) {
			return alPut(map[any]any{}, xaAirFnName(airFn), true)
		} else {
			return nil
		}
	} else {
		return nhr
	}
}

// Module NHR map for user code compiled into `cmod` (nil for sandboxed modules, which keep every call a safepoint).
func xaBeA64UserNhrFns(funcs any, cmod any) any {
	if alTruthy(xaCmodSandboxP(cmod)) {
		return nil
	} else {
		return xaBeA64ComputeNhrFns(funcs)
	}
}

// Append no-heap-regs facts `nhr` as element 8 of each packed worker task list in vector `tasks` (unchanged when nil).
func xaBeA64ParTasksAddNhr(tasks any, i any, n any, nhr any) any {
	if ((nhr == nil) || (i >= n)) {
		return tasks
	} else {
		return xaBeA64ParTasksAddNhr(
			alPut(tasks, i, xaAppendFast(alVecRef(tasks, i), []any{nhr})),
			alWrap((i + 1)),
			n,
			nhr,
		)
	}
}

// Clear the safepoint bit of a direct `call`/`call.u` MIR instruction whose callee is in `nhr-m` (no GC can run in the
// callee, so live roots need no GC-visible home across it); every other instruction is returned unchanged.
func xaBeA64NhrDemoteCall(mi any, ins any, op any, c0 any, nhrM any) any {
	if ((nhrM == nil) ||
		(!(c0 == 99)) ||
		((xaAirRaMinstFlags(mi) & 1) == 0) ||
		(!(alEqual(op, "call") || alEqual(op, "call.u")))) {
		return mi
	} else {
		attrs := xaAirInstAttrs(ins)
		callee := xaAirVCalleeName(xaAirInstArgs(ins))
		if ((!(callee == nil)) &&
			alHas(nhrM, callee) &&
			(!(pairp(attrs) && alTruthy(xaAirVHasAttrP(attrs, "safepoint"))))) {
			return alPut(mi, 4, alWrap((xaAirRaMinstFlags(mi) - 1)))
		} else {
			return mi
		}
	}
}

// True when `ins` neither reads nor writes NZCV nor touches GPR `r`, so a `cset r` may move across it.
func xaBeA64PeepCsetNeutralP(ins any, r any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("movz"), alSym("movn"), alSym("movk"), alSym("adr-ldr-x"), alSym("adr-lbl"), alSym("adr-lbl-add"):
		return (!(alEqual(nth(1, ins), r)))
	case alSym("mov-rr"), alSym("add-i"), alSym("sub-i"), alSym("neg-r"), alSym("mvn-r"):
		return ((!(alEqual(nth(1, ins), r))) && (!(alEqual(nth(2, ins), r))))
	default:
		return nil
	}
}

// Scan up to `fuel` neutral insns after `cset r`; returns `(mids-rev . rest)` when `rest` starts with `cmp-i r 0`.
func xaBeA64PeepCsetSinkScan(xs any, r any, fuel any, midsRev any) any {
	if (xs == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		return (alEq(alHead(ins), alSym("cmp-i")) && alEqual(nth(1, ins), r) && alEqual(nth(2, ins), 0))
	}()) {
		if (midsRev == nil) {
			return nil
		} else {
			return alCons(midsRev, xs)
		}
	} else if (fuel <= 0) {
		return nil
	} else if alTruthy(xaBeA64PeepCsetNeutralP(alHead(xs), r)) {
		return xaBeA64PeepCsetSinkScan(alTail(xs), r, alWrap((fuel - 1)), alCons(alHead(xs), midsRev))
	} else {
		return nil
	}
}

// Forward loop sinking each `cset r cc` past flag/`r`-neutral moves so it lands next to its `cmp-i r 0` test.
func xaBeA64PeepPreLoop(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		if (alEq(alHead(ins), alSym("cset")) && pairp(alTail(xs))) {
			m := xaBeA64PeepCsetSinkScan(alTail(xs), nth(1, ins), 4, nil)
			if (m == nil) {
				return xaBeA64PeepPreLoop(alTail(xs), alCons(ins, acc))
			} else {
				return xaBeA64PeepPreLoop(alTail(m), alCons(ins, xaAppendFast(alHead(m), acc)))
			}
		} else {
			return xaBeA64PeepPreLoop(alTail(xs), alCons(ins, acc))
		}
	}
}

// True when `xs` contains an instruction with opcode `op` (zero-alloc prescan).
func xaBeA64PeepHasOpP(xs any, op any) any {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(alHead(xs)), op) {
		return true
	} else {
		return xaBeA64PeepHasOpP(alTail(xs), op)
	}
}

// Pre-peephole pass: sinks `cset` next to its `cmp-i #0` so the backward fusion folds `cset; cmp; csel/b.cc` (bool
// boxing of `fcmp` results). Returns `ir` itself when it contains no `cset`.
func xaBeA64PeepPre(ir any) any {
	if alTruthy(xaBeA64PeepHasOpP(ir, alSym("cset"))) {
		return xaBeA64PeepPreLoop(ir, nil)
	} else {
		return ir
	}
}

// True for the frame base registers whose slots are thread-private and never device memory (`x29`, `sp`).
func xaBeA64PeepFrameBaseP(b any) any {
	return (alEqual(b, 29) || alEqual(b, 31))
}

// Rewrite for `str/stur xR, [fb, off]; ldr/ldur xR2, [fb, off]`: `'drop` (R2 = R), a `mov-rr R2 R`, or nil (no match).
func xaBeA64PeepStLdRep(ins any, ins1 any) any {
	op := alHead(ins)
	op1 := alHead(ins1)
	if ((alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) &&
		(alEq(op1, alSym("ldr-x")) || alEq(op1, alSym("ldur-x"))) &&
		alTruthy(xaBeA64PeepFrameBaseP(nth(2, ins))) &&
		alEqual(nth(2, ins), nth(2, ins1)) &&
		alEqual(nth(3, ins), nth(3, ins1)) &&
		numberp(nth(1, ins)) &&
		numberp(nth(1, ins1)) &&
		(nth(1, ins) < 29) &&
		(nth(1, ins1) < 29)) {
		if (nth(1, ins) == nth(1, ins1)) {
			return alSym("drop")
		} else {
			return []any{alSym("mov-rr"), nth(1, ins1), nth(1, ins)}
		}
	} else {
		return nil
	}
}

// True when `mov-rr d s` is dead because the very next instruction overwrites all of `d` without reading it.
func xaBeA64PeepDeadMovP(ins any, ins1 any) any {
	d := nth(1, ins)
	s := nth(2, ins)
	return alAnd(
		numberp(d),
		func() any {
			return alAnd(
				numberp(s),
				func() any {
					return alAnd(
						(d < 29),
						func() any {
							return alAnd((s < 31), func() any { return xaBeA64PeepKillsGprP(ins1, d) })
						},
					)
				},
			)
		},
	)
}

// Rewrite `cmp-i r 0; bcond cc L` (`eq`/`ne`/`lt`/`ge`/`ls`/`hi`) to `cbz`/`cbnz`/`tbnz #63`/`tbz #63` when flags are dead.
func xaBeA64PeepCmp0Br(ins any, ins1 any, rest any, flagM any) any {
	if (alEq(alHead(ins), alSym("cmp-i")) &&
		alEqual(nth(2, ins), 0) &&
		numberp(nth(1, ins)) &&
		(nth(1, ins) < 31) &&
		alEq(alHead(ins1), alSym("bcond"))) {
		r := nth(1, ins)
		cc := nth(1, ins1)
		tgt := nth(2, ins1)
		br := func() any {
			if (alEqual(cc, "eq") || alEqual(cc, "e") || alEqual(cc, "ls") || alEqual(cc, "be")) {
				return []any{alSym("cbz"), r, tgt}
			} else if (alEqual(cc, "ne") || alEqual(cc, "hi") || alEqual(cc, "a")) {
				return []any{alSym("cbnz"), r, tgt}
			} else if (alEqual(cc, "lt") || alEqual(cc, "l") || alEqual(cc, "mi")) {
				return []any{alSym("tbnz"), r, 63, tgt}
			} else if (alEqual(cc, "ge") || alEqual(cc, "pl")) {
				return []any{alSym("tbz"), r, 63, tgt}
			} else {
				return nil
			}
		}()
		if ((!(br == nil)) && alTruthy(xaBeA64PeepFlagsDeadBothP(rest, tgt, flagM))) {
			return br
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Map a non-flag-setting add/sub opcode to its flag-setting `adds`/`subs` counterpart, or nil.
// local
func xaBeA64PeepToAlus(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("add-i"):
		return alSym("adds-i")
	case alSym("sub-i"):
		return alSym("subs-i")
	case alSym("add-i12"):
		return alSym("adds-i12")
	case alSym("sub-i12"):
		return alSym("subs-i12")
	case alSym("add-r"):
		return alSym("adds-r")
	case alSym("sub-r"):
		return alSym("subs-r")
	default:
		return nil
	}
}

// True when ARMv8 condition `cc` depends strictly on Z and/or N flags (never C or V), exact for `adds`/`subs` vs `cmp #0`.
// local
func xaBeA64PeepZnCcP(cc any) any {
	return (alEqual(cc, "eq") ||
		alEqual(cc, "e") ||
		alEqual(cc, "ne") ||
		alEqual(cc, "mi") ||
		alEqual(cc, "pl"))
}

// Try folding `(add/sub d rn x); (cmp-i d 0); <Z/N-only cset/csel/csinc/csinv/csneg or b.mi/b.pl>` into `adds`/`subs`.
// local
func xaBeA64PeepFoldAlus(ins any, ins1 any, rest any, flagM any) any {
	sop := xaBeA64PeepToAlus(alHead(ins))
	if ((sop == nil) ||
		(!pairp(rest)) ||
		(!(alEq(alHead(ins1), alSym("cmp-i")))) ||
		(!(alEqual(nth(2, ins1), 0)))) {
		return nil
	} else {
		d := nth(1, ins)
		rn := nth(2, ins)
		ins2 := alHead(rest)
		op2 := alHead(ins2)
		if ((!numberp(d)) ||
			(d < 0) ||
			(d >= 31) ||
			(!numberp(rn)) ||
			(rn < 0) ||
			(rn >= 31) ||
			((alEq(alHead(ins), alSym("add-r")) || alEq(alHead(ins), alSym("sub-r"))) &&
				((!(numberp(nth(3, ins)))) || (nth(3, ins) >= 31))) ||
			(!(alEqual(nth(1, ins1), d)))) {
			return nil
		} else if (alEq(op2, alSym("bcond")) &&
			(alEqual(nth(1, ins2), "mi") || alEqual(nth(1, ins2), "pl")) &&
			alTruthy(xaBeA64PeepFlagsDeadBothP(alTail(rest), nth(2, ins2), flagM))) {
			return alCons(alCons(sop, alTail(ins)), rest)
		} else if ((alEq(op2, alSym("cset")) ||
				alEq(op2, alSym("csel")) ||
				alEq(op2, alSym("csinc")) ||
				alEq(op2, alSym("csinv")) ||
				alEq(op2, alSym("csneg"))) &&
			alTruthy(xaBeA64PeepZnCcP(func() any { if alEq(op2, alSym("cset")) { return nth(2, ins2) }; return nth(4, ins2) }())) &&
			alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, 16))) {
			return alCons(alCons(sop, alTail(ins)), rest)
		} else {
			return nil
		}
	}
}

// Emit 1-insn single-bit extract `(and-bm dst rn 0 0)` (bit 0) or `(ubfm dst rn bit bit)` (bits 1..63).
// local
func xaBeA64PeepBitExtract(dst any, rn any, bit any) any {
	if (bit == 0) {
		return []any{alSym("and-bm"), dst, rn, 0, 0}
	} else {
		return []any{alSym("ubfm"), dst, rn, bit, bit}
	}
}

// Fold single-bit `and-bm d rn immr 0; cmp-i d 0; (b.eq/ne | cset ne)` when `d` and flags are dead, or return nil.
// On the `bcond` arm, require `d == 16` and `x16-ok-p` so `d` is proven dead across both fallthrough and branch target.
// local
func xaBeA64PeepFoldAndBit(ins any, ins1 any, rest any, flagM any, x16OkP any) any {
	if (!(alEq(alHead(ins), alSym("and-bm")) &&
		alEqual(nth(4, ins), 0) &&
		(nth(1, ins) < 31) &&
		(nth(2, ins) < 31) &&
		alEq(alHead(ins1), alSym("cmp-i")) &&
		alEqual(nth(1, ins1), nth(1, ins)) &&
		alEqual(nth(2, ins1), 0) &&
		pairp(rest))) {
		return nil
	} else {
		d := nth(1, ins)
		rn := nth(2, ins)
		bit := (alWrap((64 - nth(3, ins))) & 63)
		ins2 := alHead(rest)
		op2 := alHead(ins2)
		tail := alTail(rest)
		if (alEq(op2, alSym("bcond")) &&
			(alEqual(nth(1, ins2), "eq") || alEqual(nth(1, ins2), "e") || alEqual(nth(1, ins2), "ne")) &&
			alTruthy(xaBeA64PeepFlagsDeadBothP(tail, nth(2, ins2), flagM)) &&
			(d == 16) &&
			alTruthy(x16OkP) &&
			alTruthy(xaBeA64PeepGprDeadInP(tail, 16, 8))) {
			return alCons([]any{
				func() any { if alEqual(nth(1, ins2), "ne") { return alSym("tbnz") }; return alSym("tbz") }(),
				rn,
				bit,
				nth(2, ins2),
			}, tail)
		} else if (alEq(op2, alSym("cset")) &&
			alEqual(nth(2, ins2), "ne") &&
			(nth(1, ins2) < 31) &&
			(alEqual(nth(1, ins2), d) || alTruthy(xaBeA64PeepGprDeadInP(tail, d, 8))) &&
			alTruthy(xaBeA64PeepFlagsDeadNextP(tail, flagM, 16))) {
			return alCons(xaBeA64PeepBitExtract(nth(1, ins2), rn, bit), tail)
		} else {
			return nil
		}
	}
}

// Advance intra-block GPR copy-equivalence alist `copy-m` across one emitted post-RA instruction.
// local
func xaBeA64PeepPostCpStep(ins any, copyM any) any {
	op := alHead(ins)
	if alEq(op, alSym("mov-rr")) {
		d := nth(1, ins)
		s := nth(2, ins)
		if ((d < 31) && (s < 31)) {
			return alCons(alCons(d, s), func() any { if (copyM == nil) { return nil }; return xaBeA64PeepAlDelCopy(d, copyM, nil) }())
		} else {
			return nil
		}
	} else if (copyM == nil) {
		return nil
	} else if alEq(op, alSym("stp-pre")) {
		rn := nth(3, ins)
		if (rn < 31) {
			return xaBeA64PeepAlDelCopy(rn, copyM, nil)
		} else {
			return copyM
		}
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("cmp-r"), alSym("cmp-sp"), alSym("cmp-r-asr63"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("ccmp-i"), alSym("tst-bm"), alSym("tst-bm0"), alSym("tst-r"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("bcond"), alSym("bcond-far"), alSym("cbz"), alSym("cbz-far"), alSym("cbnz"), alSym("cbnz-far"), alSym("tbz"), alSym("tbz-far"), alSym("tbnz"), alSym("tbnz-far"), alSym("str-x"), alSym("stur-x"), alSym("str-w"), alSym("stur-w"), alSym("str-h"), alSym("stur-h"), alSym("str-b"), alSym("stur-b"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("str-d"), alSym("stur-d"), alSym("str-s"), alSym("stur-s"), alSym("str-q"), alSym("stur-q"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"), alSym("ldr-d"), alSym("ldur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("stp-off"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"), alSym("fcmp-d"), alSym("fcmp-s"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fmov-di"), alSym("fmov-dx"), alSym("scvtf-dx"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fmov-ss"), alSym("fmov-sx"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"), alSym("v-mov"), alSym("v-movi0"), alSym("v-add"), alSym("v-sub"), alSym("v-mul"), alSym("v-mla"), alSym("v-smin"), alSym("v-smax"), alSym("v-cmeq"), alSym("v-cmgt"), alSym("v-fadd"), alSym("v-fsub"), alSym("v-fmul"), alSym("v-fdiv"), alSym("v-fsqrt"), alSym("v-fmla"), alSym("v-fmls"), alSym("v-fcmeq"), alSym("v-fcmgt"), alSym("v-orr"), alSym("v-and"), alSym("v-eor"), alSym("v-bsl"), alSym("v-ushr"), alSym("v-usra"), alSym("v-addv"), alSym("v-sminv"), alSym("v-smaxv"), alSym("v-dup-gpr"), alSym("v-dup-elt"), alSym("nop"), alSym("yield"), alSym("clrex"), alSym("dmb-ish"), alSym("dmb-osh"), alSym("dmb-ishld"), alSym("dmb-oshld"), alSym("dsb-ish"), alSym("dsb-ishst"), alSym("dsb-sy"), alSym("isb"):
			return true
		default:
			return nil
		}
	}()) {
		return copyM
	} else if alEq(op, alSym("ldp-off")) {
		cm1 := xaBeA64PeepAlDelCopy(nth(1, ins), copyM, nil)
		if (cm1 == nil) {
			return nil
		} else {
			return xaBeA64PeepAlDelCopy(nth(2, ins), cm1, nil)
		}
	} else if alEq(op, alSym("adr-str-x")) {
		return xaBeA64PeepAlDelCopy(nth(2, ins), copyM, nil)
	} else if alTruthy(xaBeA64PeepSingleGprDefP(op)) {
		d := nth(1, ins)
		if (d < 31) {
			return xaBeA64PeepAlDelCopy(d, copyM, nil)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Unscale narrow-load tagged-shift roundtrip `(load32/16/8 d ...); (ubfm d d 61 60); (add-i/sub-i d d 8*K); (sbfm d d 3 63)`
// into `(load d ...); (add-i/sub-i d d K)` (exact: 32-bit/narrow values cannot overflow bit 63 under `lsl #3 + imm12`).
// local
func xaBeA64PeepUnscaleNarrow(ins any, rest any) any {
	op := alHead(ins)
	if (!(alTruthy(func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldrsw-rx"), alSym("ldr-w"), alSym("ldur-w"), alSym("ldr-rw"), alSym("ldr-h"), alSym("ldur-h"), alSym("ldr-rh"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldrsh-rx"), alSym("ldr-b"), alSym("ldur-b"), alSym("ldr-rb"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldrsb-rx"):
				return true
			default:
				return nil
			}
		}()) &&
		pairp(rest) &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest))))) {
		return nil
	} else {
		d := nth(1, ins)
		i1 := nth(0, rest)
		i2 := nth(1, rest)
		i3 := nth(2, rest)
		if (numberp(d) &&
			(d < 29) &&
			alEqual(i1, []any{alSym("ubfm"), d, d, 61, 60}) &&
			(alEq(alHead(i2), alSym("add-i")) || alEq(alHead(i2), alSym("sub-i"))) &&
			alEqual(nth(1, i2), d) &&
			alEqual(nth(2, i2), d) &&
			numberp(nth(3, i2)) &&
			((nth(3, i2) & 7) == 0) &&
			alEqual(i3, []any{alSym("sbfm"), d, d, 3, 63})) {
			k := alShr(nth(3, i2), 3)
			tail := alTail(alTail(alTail(rest)))
			if (k == 0) {
				return alCons(ins, tail)
			} else {
				return alCons(ins, alCons([]any{alHead(i2), d, d, k}, tail))
			}
		} else {
			return nil
		}
	}
}

// Forward post-RA rewrite loop over final IR: unref-label drop, copy-redundant/self/dead/folded moves, 1-step retarget,
// frame reload forwarding, branch inversion, `cbz`/`cbnz`/`tbz`/`tbnz`, range/swidth/select/adds/mul-add/shift-ALU.
// local
func xaBeA64PeepPostLoopEx(xs any, refM any, flagM any, backM any, x16OkP any, copyM any, acc any, chg any) any {
	if (xs == nil) {
		return alCons(chg, reverse(acc))
	} else {
		ins := alHead(xs)
		op := alHead(ins)
		rest := alTail(xs)
		ins1 := func() any { if pairp(rest) { return alHead(rest) }; return nil }()
		if (alEq(op, alSym("lbl")) &&
			(!(refM == nil)) &&
			alTruthy(xaBeA64PeepLocalLblP(alHead(alTail(ins)))) &&
			(!(alHas(refM, alHead(alTail(ins)))))) {
			return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (alEq(op, alSym("mov-rr")) && alEqual(nth(1, ins), nth(2, ins))) {
			return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (alEq(op, alSym("mov-rr")) &&
			(nth(1, ins) < 31) &&
			(nth(2, ins) < 31) &&
			(!(copyM == nil)) &&
			alTruthy(func() any {
				c1 := xaBeA64PeepAlGet(nth(1, ins), copyM)
				c2 := xaBeA64PeepAlGet(nth(2, ins), copyM)
				return (((!(c1 == nil)) && (c1 == nth(2, ins))) || ((!(c2 == nil)) && (c2 == nth(1, ins))))
			}())) {
			return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (alEq(op, alSym("mov-rr")) && pairp(ins1) && alTruthy(xaBeA64PeepDeadMovP(ins, ins1))) {
			return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (alEq(op, alSym("mov-rr")) &&
			pairp(ins1) &&
			(nth(1, ins) < 31) &&
			(nth(2, ins) < 31) &&
			(!(nth(1, ins) == 29)) &&
			(!(nth(1, ins) == 9)) &&
			(!(nth(1, ins) == nth(2, ins))) &&
			alTruthy(func() any {
				fmo := alOr(
					xaBeA64PeepFoldMovOp(nth(1, ins), nth(2, ins), ins1),
					func() any {
						return xaBeA64PeepFoldMovMem(nth(1, ins), nth(2, ins), ins1, alTail(rest))
					},
				)
				return (!(fmo == nil))
			}())) {
			fmo := alOr(
				xaBeA64PeepFoldMovOp(nth(1, ins), nth(2, ins), ins1),
				func() any {
					return xaBeA64PeepFoldMovMem(nth(1, ins), nth(2, ins), ins1, alTail(rest))
				},
			)
			return xaBeA64PeepPostLoopEx(alCons(fmo, alTail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (ins1 == nil) {
			return xaBeA64PeepPostLoopEx(
				rest,
				refM,
				flagM,
				backM,
				x16OkP,
				xaBeA64PeepPostCpStep(ins, copyM),
				alCons(ins, acc),
				chg,
			)
		} else if (alEq(op, alSym("movz")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), 0) &&
			alEqual(nth(3, ins), 0) &&
			(alEq(alHead(ins1), alSym("str-x")) || alEq(alHead(ins1), alSym("stur-x"))) &&
			alEqual(nth(1, ins1), 16) &&
			(!(alEqual(nth(2, ins1), 16))) &&
			alTruthy(xaBeA64PeepGprDeadInP(alTail(rest), 16, 8))) {
			return xaBeA64PeepPostLoopEx(
				alCons([]any{alHead(ins1), 31, nth(2, ins1), nth(3, ins1)}, alTail(rest)),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if ((alEq(op, alSym("orr-bm")) || alEq(op, alSym("movn"))) &&
			(!(flagM == nil)) &&
			(!(xaBeA64PeepFoldSwidthRange(ins, rest, flagM, x16OkP, nil) == nil))) {
			return xaBeA64PeepPostLoopEx(
				xaBeA64PeepFoldSwidthRange(ins, rest, flagM, x16OkP, nil),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if (alEq(op, alSym("b")) && alTruthy(xaBeA64PeepLeadingLblP(rest, alHead(alTail(ins))))) {
			return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
		} else if (alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz"))) {
			tgt := xaBeA64PeepBrTgt(ins)
			sel := func() any { if (refM == nil) { return nil }; return xaBeA64PeepFoldSelectEx(ins, rest, tgt, refM, backM, flagM, x16OkP) }()
			tbr := func() any { if ((!(sel == nil)) || (flagM == nil)) { return nil }; return xaBeA64PeepFoldTbnz63Range(ins, rest, refM, flagM, nil) }()
			ccmp := func() any { if ((sel == nil) && (tbr == nil) && alEq(op, alSym("bcond")) && (!(flagM == nil))) { return xaBeA64PeepFoldCcmp(ins, rest, flagM, nil) }; return nil }()
			td := func() any { if ((sel == nil) && (tbr == nil) && (ccmp == nil) && (!(refM == nil))) { return xaBeA64PeepFoldTailDiamond(ins, rest, tgt, refM, backM) }; return nil }()
			if (!(sel == nil)) {
				return xaBeA64PeepPostLoopEx(
					xaAppendFast(alHead(sel), alTail(sel)),
					refM,
					flagM,
					backM,
					x16OkP,
					copyM,
					acc,
					true,
				)
			} else if (!(tbr == nil)) {
				return xaBeA64PeepPostLoopEx(tbr, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (!(ccmp == nil)) {
				return xaBeA64PeepPostLoopEx(ccmp, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (!(td == nil)) {
				return xaBeA64PeepPostLoopEx(td, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if alTruthy(xaBeA64PeepLeadingLblP(rest, tgt)) {
				return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (alEq(alHead(ins1), alSym("b")) &&
				alTruthy(xaBeA64PeepLeadingLblP(alTail(rest), tgt)) &&
				(!(xaBeA64PeepInvertBr(ins, alHead(alTail(ins1))) == nil))) {
				inv := xaBeA64PeepInvertBr(ins, alHead(alTail(ins1)))
				return xaBeA64PeepPostLoopEx(alCons(inv, alTail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true)
			} else {
				return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, alCons(ins, acc), chg)
			}
		} else if (alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) {
			rep := xaBeA64PeepStLdRep(ins, ins1)
			if (rep == nil) {
				return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, alCons(ins, acc), chg)
			} else if alEq(rep, alSym("drop")) {
				return xaBeA64PeepPostLoopEx(alTail(rest), refM, flagM, backM, x16OkP, copyM, alCons(ins, acc), true)
			} else {
				return xaBeA64PeepPostLoopEx(
					alCons(rep, alTail(rest)),
					refM,
					flagM,
					backM,
					x16OkP,
					copyM,
					alCons(ins, acc),
					true,
				)
			}
		} else if (alEq(op, alSym("cmp-i")) && (!(flagM == nil))) {
			fz := xaBeA64PeepCmp0Br(ins, ins1, alTail(rest), flagM)
			rng := func() any { if (fz == nil) { return xaBeA64PeepFoldRangeCm(nth(1, ins), nth(2, ins), rest, refM, flagM, x16OkP, nil) }; return nil }()
			c1b := func() any { if ((fz == nil) && (rng == nil)) { return xaBeA64PeepFoldCmp1bit(nth(1, ins), nth(2, ins), rest, flagM, x16OkP, nil) }; return nil }()
			if (!(fz == nil)) {
				return xaBeA64PeepPostLoopEx(alCons(fz, alTail(rest)), refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (!(rng == nil)) {
				return xaBeA64PeepPostLoopEx(rng, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (!(c1b == nil)) {
				return xaBeA64PeepPostLoopEx(c1b, refM, flagM, backM, x16OkP, copyM, acc, true)
			} else if (alEqual(nth(2, ins), 0) &&
				(nth(1, ins) < 31) &&
				alEq(alHead(ins1), alSym("cset")) &&
				(nth(1, ins1) < 31) &&
				(alEqual(nth(2, ins1), "lt") || alEqual(nth(2, ins1), "l") || alEqual(nth(2, ins1), "mi")) &&
				alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, 16))) {
				return xaBeA64PeepPostLoopEx(
					alTail(rest),
					refM,
					flagM,
					backM,
					x16OkP,
					xaBeA64PeepPostCpStep([]any{alSym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63}, copyM),
					alCons([]any{alSym("ubfm"), nth(1, ins1), nth(1, ins), 63, 63}, acc),
					true,
				)
			} else {
				return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, alCons(ins, acc), chg)
			}
		} else if (alEq(op, alSym("csel")) && alEqual(nth(2, ins), nth(3, ins)) && (nth(1, ins) < 29)) {
			d := nth(1, ins)
			s := nth(2, ins)
			return xaBeA64PeepPostLoopEx(
				func() any {
					if (s == 31) {
						return alCons([]any{alSym("movz"), d, 0, 0}, rest)
					} else if (d == s) {
						return rest
					} else {
						return alCons([]any{alSym("mov-rr"), d, s}, rest)
					}
				}(),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if ((alEq(op, alSym("orr-r")) ||
				alEq(op, alSym("and-r")) ||
				alEq(op, alSym("eor-r")) ||
				alEq(op, alSym("sub-r"))) &&
			alEqual(nth(2, ins), nth(3, ins)) &&
			(nth(1, ins) < 29) &&
			(nth(2, ins) < 31)) {
			d := nth(1, ins)
			s := nth(2, ins)
			return xaBeA64PeepPostLoopEx(
				func() any {
					if (alEq(op, alSym("eor-r")) || alEq(op, alSym("sub-r"))) {
						return alCons([]any{alSym("movz"), d, 0, 0}, rest)
					} else if (d == s) {
						return rest
					} else {
						return alCons([]any{alSym("mov-rr"), d, s}, rest)
					}
				}(),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if (alEq(op, alSym("tst-bm")) &&
			alEqual(nth(3, ins), 0) &&
			(nth(1, ins) < 31) &&
			(!(flagM == nil))) {
			bit := (alWrap((64 - nth(2, ins))) & 63)
			if (alEq(alHead(ins1), alSym("bcond")) &&
				(alEqual(nth(1, ins1), "eq") || alEqual(nth(1, ins1), "e") || alEqual(nth(1, ins1), "ne")) &&
				alTruthy(xaBeA64PeepFlagsDeadBothP(alTail(rest), nth(2, ins1), flagM))) {
				return xaBeA64PeepPostLoopEx(
					alCons([]any{
						func() any { if alEqual(nth(1, ins1), "ne") { return alSym("tbnz") }; return alSym("tbz") }(),
						nth(1, ins),
						bit,
						nth(2, ins1),
					}, alTail(rest)),
					refM,
					flagM,
					backM,
					x16OkP,
					copyM,
					acc,
					true,
				)
			} else if (alEq(alHead(ins1), alSym("cset")) &&
				alEqual(nth(2, ins1), "ne") &&
				(nth(1, ins1) < 31) &&
				alTruthy(xaBeA64PeepFlagsDeadNextP(alTail(rest), flagM, 16))) {
				be := xaBeA64PeepBitExtract(nth(1, ins1), nth(1, ins), bit)
				return xaBeA64PeepPostLoopEx(
					alTail(rest),
					refM,
					flagM,
					backM,
					x16OkP,
					xaBeA64PeepPostCpStep(be, copyM),
					alCons(be, acc),
					true,
				)
			} else {
				return xaBeA64PeepPostLoopEx(rest, refM, flagM, backM, x16OkP, copyM, alCons(ins, acc), chg)
			}
		} else if (alEq(op, alSym("and-bm")) &&
			(!(flagM == nil)) &&
			(!(xaBeA64PeepFoldAndBit(ins, ins1, alTail(rest), flagM, x16OkP) == nil))) {
			return xaBeA64PeepPostLoopEx(
				xaBeA64PeepFoldAndBit(ins, ins1, alTail(rest), flagM, x16OkP),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if ((!(flagM == nil)) &&
			(!(xaBeA64PeepToAlus(op) == nil)) &&
			(!(xaBeA64PeepFoldAlus(ins, ins1, alTail(rest), flagM) == nil))) {
			return xaBeA64PeepPostLoopEx(
				xaBeA64PeepFoldAlus(ins, ins1, alTail(rest), flagM),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if (alEq(op, alSym("mul")) && (!(xaBeA64PeepFoldMulAddEx(ins, ins1, alTail(rest)) == nil))) {
			return xaBeA64PeepPostLoopEx(
				alCons(xaBeA64PeepFoldMulAddEx(ins, ins1, alTail(rest)), alTail(rest)),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if ((alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) &&
			(!(xaBeA64PeepFoldShiftAluEx(ins, ins1, alTail(rest)) == nil))) {
			return xaBeA64PeepPostLoopEx(
				alCons(xaBeA64PeepFoldShiftAluEx(ins, ins1, alTail(rest)), alTail(rest)),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if (!(xaBeA64PeepUnscaleNarrow(ins, rest) == nil)) {
			return xaBeA64PeepPostLoopEx(
				xaBeA64PeepUnscaleNarrow(ins, rest),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else if ((!(alEq(op, alSym("movk")))) &&
			alTruthy(xaBeA64PeepSingleGprDefP(op)) &&
			(!(xaBeA64PeepTryRetarget(ins, rest) == nil))) {
			return xaBeA64PeepPostLoopEx(
				alCons(xaBeA64PeepTryRetarget(ins, rest), alTail(rest)),
				refM,
				flagM,
				backM,
				x16OkP,
				copyM,
				acc,
				true,
			)
		} else {
			return xaBeA64PeepPostLoopEx(
				rest,
				refM,
				flagM,
				backM,
				x16OkP,
				xaBeA64PeepPostCpStep(ins, copyM),
				alCons(ins, acc),
				chg,
			)
		}
	}
}

// Backward-compatible wrapper around `xa-be-a64-peep-post-loop-ex`.
func xaBeA64PeepPostLoop(xs any, flagM any, acc any) any {
	return alTail(xaBeA64PeepPostLoopEx(xs, nil, flagM, map[any]any{}, nil, nil, acc, nil))
}

// True when `xs` holds any late branch, compare, bit-test, `adds`/`subs`, `mul-add`, or shift-ALU opportunity.
func xaBeA64PeepHasCmp0BrP(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		ins1 := alHead(alTail(xs))
		op := alHead(ins)
		op1 := alHead(ins1)
		return ((alEq(op, alSym("cmp-i")) && (alEq(op1, alSym("bcond")) || alEq(op1, alSym("cset")))) ||
			(alEq(op, alSym("tst-bm")) &&
				alEqual(nth(3, ins), 0) &&
				(alEq(op1, alSym("bcond")) || alEq(op1, alSym("cset")))) ||
			(alEq(op, alSym("and-bm")) && alEqual(nth(4, ins), 0) && alEq(op1, alSym("cmp-i"))) ||
			((alEq(op, alSym("orr-bm")) || alEq(op, alSym("movn"))) &&
				alEqual(nth(1, ins), 16) &&
				alEq(op1, alSym("cmp-r"))) ||
			((!(xaBeA64PeepToAlus(op) == nil)) && alEq(op1, alSym("cmp-i")) && alEqual(nth(2, ins1), 0)) ||
			(alEq(op, alSym("b")) &&
				alEq(op1, alSym("lbl")) &&
				alEqual(alHead(alTail(ins)), alHead(alTail(ins1)))) ||
			alEq(op, alSym("bcond")) ||
			alEq(op, alSym("cbz")) ||
			alEq(op, alSym("cbnz")) ||
			alEq(op, alSym("tbz")) ||
			alEq(op, alSym("tbnz")))
	}()) {
		return true
	} else {
		return xaBeA64PeepHasCmp0BrP(alTail(xs))
	}
}

// True when `xs` holds a self/dead/foldable move, zero-store, retargetable op, `mul-add`, shift-ALU, or frame reload pair.
func xaBeA64PeepHasMovStP(xs any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(xs)
		ins1 := alHead(alTail(xs))
		op := alHead(ins)
		if alEq(op, alSym("mov-rr")) {
			return true
		} else if (alEq(op, alSym("movz")) &&
			alEqual(nth(1, ins), 16) &&
			alEqual(nth(2, ins), 0) &&
			alEqual(nth(3, ins), 0) &&
			(alEq(alHead(ins1), alSym("str-x")) || alEq(alHead(ins1), alSym("stur-x")))) {
			return true
		} else if (alEq(op, alSym("str-x")) || alEq(op, alSym("stur-x"))) {
			return (!(xaBeA64PeepStLdRep(ins, ins1) == nil))
		} else if alEq(op, alSym("mul")) {
			return (alEq(alHead(ins1), alSym("add-r")) || alEq(alHead(ins1), alSym("sub-r")))
		} else if (alEq(op, alSym("csel")) && alEqual(nth(2, ins), nth(3, ins))) {
			return true
		} else if ((alEq(op, alSym("orr-r")) ||
				alEq(op, alSym("and-r")) ||
				alEq(op, alSym("eor-r")) ||
				alEq(op, alSym("sub-r"))) &&
			alEqual(nth(2, ins), nth(3, ins))) {
			return true
		} else if (alEq(op, alSym("ubfm")) || alEq(op, alSym("sbfm"))) {
			return (!(xaBeA64PeepFoldShiftAluEx(ins, ins1, alTail(alTail(xs))) == nil))
		} else {
			return alAnd(alEq(alHead(ins1), alSym("mov-rr")), func() any { return xaBeA64PeepSingleGprDefP(op) })
		}
	}()) {
		return true
	} else {
		return xaBeA64PeepHasMovStP(alTail(xs))
	}
}

// Run bounded fixpoint (`<= rem` passes, exiting immediately when unchanged) of `xa-be-a64-peep-post-loop-ex`.
// local
func xaBeA64PeepPostFix(ir any, info any, rem any) any {
	if (rem <= 0) {
		return ir
	} else {
		x16Ok := func() any { if (info == nil) { return nil }; return (!(alTruthy(xaBeA64PeepX16UeP(ir, nil)))) }()
		r := xaBeA64PeepPostLoopEx(
			ir,
			func() any { if alTruthy(info) { return nth(0, info) }; return nil }(),
			func() any { if alTruthy(info) { return nth(1, info) }; return nil }(),
			func() any { if alTruthy(info) { return nth(3, info) }; return map[any]any{} }(),
			x16Ok,
			nil,
			nil,
			nil,
		)
		if (!alTruthy(alHead(r))) {
			return ir
		} else {
			ir2 := alTail(r)
			info2 := func() any {
				if ((rem > 1) && alTruthy(xaBeA64PeepHasCmp0BrP(ir2))) {
					return xaBeA64PeepLabelInfoEx(
						ir2,
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
						map[any]any{},
					)
				} else {
					return nil
				}
			}()
			return xaBeA64PeepPostFix(ir2, info2, alWrap((rem - 1)))
		}
	}
}

// Post-RA AArch64 peephole on a finished function IR list, run before LDP/STP pairing so new adjacencies pair:
// deduplicates identical cold `(brk ...)` stubs, runs exact-liveness `cset`/`and-bit` + narrow-load `lsl #3` unscaling,
// then runs a bounded fixpoint (`<= 4` passes) of late peepholes (copy-prop, retargets, reload forwarding, branch
// inversion, `cbz`/`tbz`, `ccmp-i`, `adds`/`subs`, range/swidth/select/mul/shift).
func xaBeA64PeepPost(ir any) any {
	ir0 := xaBeA64PeepDedupTraps(ir)
	liveP := xaBeA64PeepHasPostLiveP(ir0)
	brP := alOr(liveP, func() any { return xaBeA64PeepHasCmp0BrP(ir0) })
	if ((!alTruthy(brP)) && (!alTruthy(xaBeA64PeepHasMovStP(ir0)))) {
		return ir0
	} else {
		info0 := func() any {
			if alTruthy(brP) {
				return xaBeA64PeepLabelInfoEx(
					ir0,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
			} else {
				return nil
			}
		}()
		ir1 := func() any { if alTruthy(liveP) { return xaBeA64PeepPostLiveEx(ir0, nth(0, info0), nth(1, info0)) }; return ir0 }()
		info1 := func() any {
			if alEq(ir1, ir0) {
				return info0
			} else {
				return xaBeA64PeepLabelInfoEx(
					ir1,
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
					map[any]any{},
				)
			}
		}()
		return xaBeA64PeepPostFix(ir1, info1, 4)
	}
}

// True when any integer operand in `args` equals `29` (x29) or `30` (x30), conservatively guarding leaf frame elision.
// local
func xaBeA64PeepArgsHasFpLrP(args any) any {
	if (args == nil) {
		return nil
	} else if (alEqual(alHead(args), 29) || alEqual(alHead(args), 30)) {
		return true
	} else {
		return xaBeA64PeepArgsHasFpLrP(alTail(args))
	}
}

// True when `ins` reads or writes `x29`, `x30`, or `sp` (register `31` in SP-bearing operand positions), or is a call/indirect jump.
// local
func xaBeA64PeepLeafUnsafeP(ins any) any {
	op := alHead(ins)
	if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("lbl"), alSym("b"), alSym("bcond"), alSym("bcond-far"), alSym("ret"), alSym("brk"), alSym("nop"), alSym("dmb-ish"):
			return true
		default:
			return nil
		}
	}()) {
		return nil
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("bl"), alSym("blr"), alSym("svc"), alSym("br"):
			return true
		default:
			return nil
		}
	}()) {
		return true
	} else if alTruthy(xaBeA64ChkNegFpP(ins)) {
		return true
	} else if alTruthy(func() any {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("sub-i"), alSym("add-i"), alSym("sub-i12"), alSym("add-i12"):
			return (alEqual(nth(1, ins), 31) || alEqual(nth(2, ins), 31))
		case alSym("ldr-x"), alSym("ldur-x"), alSym("str-x"), alSym("stur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("str-w"), alSym("stur-w"), alSym("ldr-h"), alSym("ldur-h"), alSym("str-h"), alSym("stur-h"), alSym("ldr-b"), alSym("ldur-b"), alSym("str-b"), alSym("stur-b"), alSym("ldr-d"), alSym("ldur-d"), alSym("str-d"), alSym("stur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("str-s"), alSym("stur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-q"), alSym("stur-q"):
			return alEqual(nth(2, ins), 31)
		case alSym("stp-off"), alSym("ldp-off"), alSym("stp-pre"), alSym("ldp-post"), alSym("stp-d-off"), alSym("ldp-d-off"), alSym("stp-q-off"), alSym("ldp-q-off"):
			return alEqual(nth(3, ins), 31)
		case alSym("mov-rr"):
			return (alEqual(nth(1, ins), 31) || alEqual(nth(2, ins), 31))
		default:
			return nil
		}
	}()) {
		return true
	} else {
		__xar_case_k := op
		switch __xar_case_k {
		case alSym("movz"), alSym("movn"), alSym("movk"), alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12"), alSym("adds-i"), alSym("subs-i"), alSym("adds-i12"), alSym("subs-i12"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"), alSym("ubfm"), alSym("sbfm"), alSym("and-bm"), alSym("and-bm0"), alSym("orr-bm"), alSym("orr-bm0"), alSym("eor-bm"), alSym("eor-bm0"), alSym("tst-bm"), alSym("tst-bm0"), alSym("ror-i32"), alSym("ror-i64"), alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("cmp-r-lsl"), alSym("cmp-r-lsr"), alSym("cmp-r-asr"), alSym("tst-r-lsl"), alSym("tst-r-lsr"), alSym("tst-r-asr"), alSym("tbz"), alSym("tbnz"), alSym("ldr-x"), alSym("ldur-x"), alSym("str-x"), alSym("stur-x"), alSym("ldr-w"), alSym("ldur-w"), alSym("str-w"), alSym("stur-w"), alSym("ldr-h"), alSym("ldur-h"), alSym("str-h"), alSym("stur-h"), alSym("ldr-b"), alSym("ldur-b"), alSym("str-b"), alSym("stur-b"), alSym("ldrsw-x"), alSym("ldursw-x"), alSym("ldrsh-x"), alSym("ldursh-x"), alSym("ldrsb-x"), alSym("ldursb-x"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
			r1 := nth(1, ins)
			r2 := func() any { if pairp(alTail(alTail(ins))) { return nth(2, ins) }; return nil }()
			r3 := func() any { if pairp(alTail(alTail(alTail(ins)))) { return nth(3, ins) }; return nil }()
			return alOr(
				((!(alTruthy(func() any {
						__xar_case_k_2 := op
						switch __xar_case_k_2 {
						case alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
							return true
						default:
							return nil
						}
					}()))) &&
					(alEqual(r1, 29) || alEqual(r1, 30))),
				func() any {
					return alOr(
						((!(alTruthy(func() any {
								__xar_case_k_2 := op
								switch __xar_case_k_2 {
								case alSym("movz"), alSym("movn"), alSym("movk"), alSym("tbz"), alSym("tbnz"), alSym("cmp-i"), alSym("cmn-i"), alSym("cmp-i12"), alSym("cmn-i12"):
									return true
								default:
									return nil
								}
							}()))) &&
							(alEqual(r2, 29) || alEqual(r2, 30))),
						func() any {
							return alAnd(
								func() any {
									__xar_case_k_2 := op
									switch __xar_case_k_2 {
									case alSym("add-r-lsl"), alSym("add-r-lsr"), alSym("add-r-asr"), alSym("sub-r-lsl"), alSym("sub-r-lsr"), alSym("sub-r-asr"), alSym("and-r-lsl"), alSym("and-r-lsr"), alSym("and-r-asr"), alSym("orr-r-lsl"), alSym("orr-r-lsr"), alSym("orr-r-asr"), alSym("eor-r-lsl"), alSym("eor-r-lsr"), alSym("eor-r-asr"), alSym("ldr-rx"), alSym("ldr-rw"), alSym("ldrsw-rx"), alSym("ldr-rh"), alSym("ldrsh-rx"), alSym("ldr-rb"), alSym("ldrsb-rx"), alSym("str-rx"), alSym("str-rw"), alSym("str-rh"), alSym("str-rb"), alSym("ldr-rd"), alSym("ldr-rs"), alSym("ldr-rq"), alSym("str-rd"), alSym("str-rs"), alSym("str-rq"):
										return true
									default:
										return nil
									}
								}(),
								func() any {
									return (alEqual(r3, 29) || alEqual(r3, 30))
								},
							)
						},
					)
				},
			)
		case alSym("fmov-di"), alSym("v-movi0"), alSym("fadd-d"), alSym("fsub-d"), alSym("fmul-d"), alSym("fdiv-d"), alSym("fsqrt-d"), alSym("frintm-d"), alSym("frintp-d"), alSym("frintz-d"), alSym("fmadd-d"), alSym("fmsub-d"), alSym("fcmp-d"), alSym("fcsel-d"), alSym("fmov-dd"), alSym("fadd-s"), alSym("fsub-s"), alSym("fmul-s"), alSym("fdiv-s"), alSym("fsqrt-s"), alSym("fmadd-s"), alSym("fmsub-s"), alSym("fcmp-s"), alSym("fmov-ss"), alSym("fcvt-ds"), alSym("fcvt-sd"), alSym("fcvt-sh"), alSym("fcvt-hs"):
			return nil
		case alSym("ldr-d"), alSym("ldur-d"), alSym("str-d"), alSym("stur-d"), alSym("ldr-s"), alSym("ldur-s"), alSym("str-s"), alSym("stur-s"), alSym("ldr-q"), alSym("ldur-q"), alSym("str-q"), alSym("stur-q"):
			return (alEqual(nth(2, ins), 29) || alEqual(nth(2, ins), 30))
		case alSym("fmov-dx"), alSym("fmov-sx"), alSym("scvtf-dx"):
			return (alEqual(nth(2, ins), 29) || alEqual(nth(2, ins), 30))
		case alSym("fmov-xd"), alSym("fmov-xs"), alSym("fcvtzs-xd"):
			return (alEqual(nth(1, ins), 29) || alEqual(nth(1, ins), 30))
		default:
			return xaBeA64PeepArgsHasFpLrP(alTail(ins))
		}
	}
}

// Scan `xs` for pure zero-call leaf frame elision: exactly one `stp x29,x30; mov x29,sp` prologue (with optional
// empty 16B `sub sp,#16; stur xzr,[x29,#-8]`), matching `ldp x29,x30` epilogue(s), and zero calls or fp/lr/sp uses.
// local
func xaBeA64PureLeafScan(xs any, proCnt any) any {
	if (xs == nil) {
		return (proCnt == 1)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if (alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("mov-rr"), 29, 31})) {
			if (proCnt == 0) {
				r2 := alTail(r1)
				if (pairp(r2) &&
					alEqual(alHead(r2), []any{alSym("sub-i"), 31, 31, 16}) &&
					pairp(alTail(r2)) &&
					alEqual(alHead(alTail(r2)), []any{alSym("stur-x"), 31, 29, -8})) {
					return xaBeA64PureLeafScan(alTail(alTail(r2)), 1)
				} else {
					return xaBeA64PureLeafScan(r2, 1)
				}
			} else {
				return nil
			}
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			if (proCnt == 1) {
				return xaBeA64PureLeafScan(alTail(r1), proCnt)
			} else {
				return nil
			}
		} else if alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) {
			if (proCnt == 1) {
				return xaBeA64PureLeafScan(r1, proCnt)
			} else {
				return nil
			}
		} else if alTruthy(xaBeA64PeepLeafUnsafeP(ins)) {
			return nil
		} else {
			return xaBeA64PureLeafScan(r1, proCnt)
		}
	}
}

// Strip the validated pure zero-call leaf frame (`stp-pre`/`mov-rr 29 31`/optional empty 16B slot and `ldp-post`).
// local
func xaBeA64PureLeafStrip(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		r1 := alTail(xs)
		if (alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("mov-rr"), 29, 31})) {
			r2 := alTail(r1)
			if (pairp(r2) &&
				alEqual(alHead(r2), []any{alSym("sub-i"), 31, 31, 16}) &&
				pairp(alTail(r2)) &&
				alEqual(alHead(alTail(r2)), []any{alSym("stur-x"), 31, 29, -8})) {
				return xaBeA64PureLeafStrip(alTail(alTail(r2)), acc)
			} else {
				return xaBeA64PureLeafStrip(r2, acc)
			}
		} else if (alEqual(ins, []any{alSym("mov-rr"), 31, 29}) &&
			pairp(r1) &&
			alEqual(alHead(r1), []any{alSym("ldp-post"), 29, 30, 31, 2})) {
			return xaBeA64PureLeafStrip(alTail(r1), acc)
		} else if alEqual(ins, []any{alSym("ldp-post"), 29, 30, 31, 2}) {
			return xaBeA64PureLeafStrip(r1, acc)
		} else {
			return xaBeA64PureLeafStrip(r1, alCons(ins, acc))
		}
	}
}

// Fold `(add-i d s 1)` / `(neg-r d s)` / `(mvn-r d s)` + `(csel dst a b cc)` into one `csinc`/`csneg`/`csinv`
// (caller verifies `d == dst` or `d` is dead after `csel`). Returns the fused instruction or nil.
func xaBeA64PeepFoldCselOp(ins any, ins1 any) any {
	op := alHead(ins)
	if (!(alEq(alHead(ins1), alSym("csel")) && (xaBeA64CcCode(nth(4, ins1)) < 14))) {
		return nil
	} else {
		cop := func() any {
			if (alEq(op, alSym("add-i")) && alEqual(nth(3, ins), 1)) {
				return alSym("csinc")
			} else if alEq(op, alSym("neg-r")) {
				return alSym("csneg")
			} else if alEq(op, alSym("mvn-r")) {
				return alSym("csinv")
			} else {
				return nil
			}
		}()
		if ((cop == nil) || (!(nth(1, ins) < 31)) || (!(nth(2, ins) < 31))) {
			return nil
		} else {
			d := nth(1, ins)
			s := nth(2, ins)
			dst := nth(1, ins1)
			a := nth(2, ins1)
			b := nth(3, ins1)
			cc := nth(4, ins1)
			if (alEqual(a, d) && (!(alEqual(b, d))) && (b < 31)) {
				return []any{cop, dst, b, s, xaBeA64InvertCc(cc)}
			} else if (alEqual(b, d) && (!(alEqual(a, d))) && (a < 31)) {
				return []any{cop, dst, a, s, cc}
			} else {
				return nil
			}
		}
	}
}

// Elide unused `x29`/`x30` prologue/epilogue in pure zero-call `no-tc`+`noguard`+non-counted+non-fp-get leaves;
// returns `ir` unchanged whenever any call, trap, or `x29`/`x30`/`sp` use exists (preserving all user backtraces).
func xaBeA64ElidePureLeafFrame(ir any, noTcP any, noguardP any, countedP any, hasFp any) any {
	if (alTruthy(noTcP) &&
		alTruthy(noguardP) &&
		(!alTruthy(countedP)) &&
		(!alTruthy(hasFp)) &&
		(!alTruthy(xaBeA64Tier2InP(ir))) &&
		alTruthy(xaBeA64PureLeafScan(ir, 0))) {
		return xaBeA64PureLeafStrip(ir, nil)
	} else {
		return ir
	}
}

// AIR-L fixture for the NHR analysis: a leaf, a self-recursive fn, a caller of the leaf, an `hp` reader and its caller.
func xaBeA64NhrStSrc() any {
	return "(air-module nhr_st (attrs privileged)\n    (func leaf ((a i64)) -> (i64) (attrs (effects) (caps))\n      (block entry ((a i64)) (= (r i64) (l.add a (i 1))) (ret r)))\n    (func rec ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym rec) a)) (ret r)))\n    (func mid ((a i64)) -> (i64) (attrs (effects trap) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym leaf) a)) (ret r)))\n    (func hpr ((a i64)) -> (i64) (attrs (effects hp) (caps) noguard)\n      (block entry ((a i64)) (= (h i64) (l.hp.get)) (ret h)))\n    (func up ((a i64)) -> (i64) (attrs (effects trap hp) (caps))\n      (block entry ((a i64)) (= (r i64) (call (sym hpr) a)) (ret r))))"
}

// NHR analysis checks: transitive membership, pruning through an `hp` reader, and the local self-recursion check.
func xaBeA64NhrSelftest() any {
	pr := xaAirParseStr(xaBeA64NhrStSrc())
	funcs := func() any { if alTruthy(alHead(pr)) { return xaAirModFuncs(alTail(pr)) }; return nil }()
	m := xaBeA64ComputeNhrFns(funcs)
	byName := xaBeA64NhrStFind(funcs, "rec")
	midFn := xaBeA64NhrStFind(funcs, "mid")
	return alAnd(
		(!(m == nil)),
		func() any {
			return alAnd(
				alHas(m, "leaf"),
				func() any {
					return alAnd(
						alHas(m, "rec"),
						func() any {
							return alAnd(
								alHas(m, "mid"),
								func() any {
									return alAnd(
										(!(alHas(m, "hpr"))),
										func() any {
											return alAnd(
												(!(alHas(m, "up"))),
												func() any {
													return alAnd(
														xaBeA64FnLocalNhrP(byName),
														func() any {
															return alAnd(
																(!alTruthy(xaBeA64FnLocalNhrP(midFn))),
																func() any {
																	return alAnd(
																		xaBeA64RtNhrP("rt_b_len"),
																		func() any {
																			return ((!alTruthy(xaBeA64RtNhrP("rt_arena_enter"))) &&
																				(!alTruthy(xaBeA64RtNhrP("rt_w1d_in_nursery"))) &&
																				(!alTruthy(xaBeA64RtNhrP("rt_alloc"))))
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

// Find the AIR function named `nm` in `funcs` (nil when absent).
func xaBeA64NhrStFind(funcs any, nm any) any {
	if (funcs == nil) {
		return nil
	} else if alEqual(alStr(xaAirFnName(alHead(funcs))), nm) {
		return alHead(funcs)
	} else {
		return xaBeA64NhrStFind(alTail(funcs), nm)
	}
}

// f64 constant checks: VFP imm8 encodability (incl. the 2^-3..31 range edges) and the exact `fmov-di` encoding.
func xaBeA64FconstSelftest() any {
	return ((xaBeA64FmovImm8(xaBeA64F64ToBits(f64(1))) == 112) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(3))) == 8) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(-2.5))) == 132) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.125))) == 64) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(31))) == 63) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(32))) == -1) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.0625))) == -1) &&
		(xaBeA64FmovImm8(0) == -1) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64(0.1))) == -1) &&
		(xaBeA64FmovImm8(xaBeA64F64ToBits(f64("inf"))) == -1) &&
		(xaBeA64FmovImm8(xaBeA64U64ToI64(alBigInt("9223372036854775808"))) == -1) &&
		alEqual(xaBeA64InstWord([]any{alSym("fmov-di"), 1, 112}, 0, nil), 510529537) &&
		alEqual(xaBeA64InstWord([]any{alSym("fmov-di"), 31, 132}, 0, nil), 510693407))
}

// Post-RA peephole checks: self/dead moves, frame reload forwarding (and non-frame refusal), cbz/cbnz fusion only with
// dead flags on both paths, and `cset` sinking that stops at labels and `r` writers.
func xaBeA64PostPeepSelftest() any {
	return (alEqual(xaBeA64PeepPost([]any{[]any{alSym("mov-rr"), 3, 3}, []any{alSym("ret")}}), []any{[]any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost([]any{[]any{alSym("mov-rr"), 4, 5}, []any{alSym("movz"), 4, 1, 0}, []any{alSym("ret")}}), []any{[]any{alSym("movz"), 4, 1, 0}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost([]any{[]any{alSym("mov-rr"), 4, 5}, []any{alSym("add-i"), 4, 4, 1}, []any{alSym("ret")}}), []any{[]any{alSym("add-i"), 4, 5, 1}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost([]any{[]any{alSym("mov-rr"), 4, 5}, []any{alSym("add-i"), 6, 4, 1}, []any{alSym("ret")}}), []any{[]any{alSym("mov-rr"), 4, 5}, []any{alSym("add-i"), 6, 4, 1}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("stur-x"), 5, 29, -24},
				[]any{alSym("ldur-x"), 5, 29, -24},
				[]any{alSym("ret")},
			},
		), []any{[]any{alSym("stur-x"), 5, 29, -24}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost([]any{[]any{alSym("str-x"), 5, 31, 16}, []any{alSym("ldr-x"), 6, 31, 16}, []any{alSym("ret")}}), []any{[]any{alSym("str-x"), 5, 31, 16}, []any{alSym("mov-rr"), 6, 5}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost([]any{[]any{alSym("stur-x"), 5, 0, 8}, []any{alSym("ldur-x"), 6, 0, 8}, []any{alSym("ret")}}), []any{[]any{alSym("stur-x"), 5, 0, 8}, []any{alSym("ldur-x"), 6, 0, 8}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("stur-x"), 5, 29, -8},
				[]any{alSym("ldur-x"), 6, 29, -16},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("stur-x"), 5, 29, -8},
			[]any{alSym("ldur-x"), 6, 29, -16},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "eq", 7},
				[]any{alSym("movz"), 0, 1, 0},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("movz"), 0, 2, 0},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("cbz"), 3, 7},
			[]any{alSym("movz"), 0, 1, 0},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("movz"), 0, 2, 0},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "ne", 7},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("movz"), 0, 2, 0},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("cbnz"), 3, 7},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("movz"), 0, 2, 0},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "eq", 7},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("cset"), 0, "eq"},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("cmp-i"), 3, 0},
			[]any{alSym("bcond"), "eq", 7},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("cset"), 0, "eq"},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "ne", 7},
				[]any{alSym("cset"), 0, "eq"},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("cmp-i"), 3, 0},
			[]any{alSym("bcond"), "ne", 7},
			[]any{alSym("cset"), 0, "eq"},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "lt", 7},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("tbnz"), 3, 63, 7},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("cmp-i"), 3, 0},
				[]any{alSym("bcond"), "gt", 7},
				[]any{alSym("ret")},
				[]any{alSym("lbl"), 7},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("cmp-i"), 3, 0},
			[]any{alSym("bcond"), "gt", 7},
			[]any{alSym("ret")},
			[]any{alSym("lbl"), 7},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("sub-i"), 1, 2, 8},
				[]any{alSym("cmp-i"), 1, 0},
				[]any{alSym("cset"), 0, "eq"},
				[]any{alSym("ret")},
			},
		), []any{[]any{alSym("subs-i"), 1, 2, 8}, []any{alSym("cset"), 0, "eq"}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("sub-i"), 1, 2, 8},
				[]any{alSym("cmp-i"), 1, 0},
				[]any{alSym("cset"), 0, "lt"},
				[]any{alSym("ret")},
			},
		), []any{[]any{alSym("sub-i"), 1, 2, 8}, []any{alSym("ubfm"), 0, 1, 63, 63}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPost(
			[]any{
				[]any{alSym("sub-i"), 1, 2, 8},
				[]any{alSym("cmp-i"), 1, 0},
				[]any{alSym("csel"), 0, 1, 2, "gt"},
				[]any{alSym("ret")},
			},
		), []any{
			[]any{alSym("sub-i"), 1, 2, 8},
			[]any{alSym("cmp-i"), 1, 0},
			[]any{alSym("csel"), 0, 1, 2, "gt"},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPre(
			[]any{
				[]any{alSym("fcmp-d"), 0, 1},
				[]any{alSym("cset"), 0, "mi"},
				[]any{alSym("adr-ldr-x"), 1, "rt_val_t"},
				[]any{alSym("movz"), 2, 7, 0},
				[]any{alSym("cmp-i"), 0, 0},
				[]any{alSym("csel"), 0, 1, 2, "ne"},
			},
		), []any{
			[]any{alSym("fcmp-d"), 0, 1},
			[]any{alSym("adr-ldr-x"), 1, "rt_val_t"},
			[]any{alSym("movz"), 2, 7, 0},
			[]any{alSym("cset"), 0, "mi"},
			[]any{alSym("cmp-i"), 0, 0},
			[]any{alSym("csel"), 0, 1, 2, "ne"},
		}) &&
		alEqual(xaBeA64PeepPre(
			[]any{
				[]any{alSym("cset"), 0, "mi"},
				[]any{alSym("lbl"), 9},
				[]any{alSym("movz"), 2, 7, 0},
				[]any{alSym("cmp-i"), 0, 0},
			},
		), []any{
			[]any{alSym("cset"), 0, "mi"},
			[]any{alSym("lbl"), 9},
			[]any{alSym("movz"), 2, 7, 0},
			[]any{alSym("cmp-i"), 0, 0},
		}) &&
		alEqual(xaBeA64PeepPre([]any{[]any{alSym("cset"), 0, "mi"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("cmp-i"), 0, 0}}), []any{[]any{alSym("cset"), 0, "mi"}, []any{alSym("movz"), 0, 7, 0}, []any{alSym("cmp-i"), 0, 0}}) &&
		alEqual(xaBeA64PeepPre(
			[]any{
				[]any{alSym("cset"), 0, "eq"},
				[]any{alSym("add-i"), 2, 1, 1},
				[]any{alSym("cmp-i"), 0, 0},
				[]any{alSym("csel"), 0, 2, 1, "ne"},
			},
		), []any{
			[]any{alSym("add-i"), 2, 1, 1},
			[]any{alSym("cset"), 0, "eq"},
			[]any{alSym("cmp-i"), 0, 0},
			[]any{alSym("csel"), 0, 2, 1, "ne"},
		}) &&
		alEqual(xaBeA64PeepPre(
			[]any{
				[]any{alSym("cset"), 0, "eq"},
				[]any{alSym("neg-r"), 2, 1},
				[]any{alSym("cmp-i"), 0, 0},
				[]any{alSym("csel"), 0, 2, 1, "ne"},
			},
		), []any{
			[]any{alSym("neg-r"), 2, 1},
			[]any{alSym("cset"), 0, "eq"},
			[]any{alSym("cmp-i"), 0, 0},
			[]any{alSym("csel"), 0, 2, 1, "ne"},
		}) &&
		alEqual(xaBeA64ElidePureLeafFrame(
			[]any{
				[]any{alSym("lbl"), "f"},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("sub-i"), 31, 31, 16},
				[]any{alSym("stur-x"), 31, 29, -8},
				[]any{alSym("add-i"), 0, 0, 1},
				[]any{alSym("mov-rr"), 31, 29},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			},
			true,
			true,
			nil,
			nil,
		), []any{[]any{alSym("lbl"), "f"}, []any{alSym("add-i"), 0, 0, 1}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64ElidePureLeafFrame(
			[]any{
				[]any{alSym("lbl"), "f"},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("bl"), "g"},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			},
			true,
			true,
			nil,
			nil,
		), []any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("bl"), "g"},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64ElidePureLeafFrame(
			[]any{
				[]any{alSym("lbl"), "f"},
				[]any{alSym("stp-pre"), 29, 30, 31, -2},
				[]any{alSym("mov-rr"), 29, 31},
				[]any{alSym("add-i"), 0, 0, 1},
				[]any{alSym("ldp-post"), 29, 30, 31, 2},
				[]any{alSym("ret")},
			},
			nil,
			true,
			nil,
			nil,
		), []any{
			[]any{alSym("lbl"), "f"},
			[]any{alSym("stp-pre"), 29, 30, 31, -2},
			[]any{alSym("mov-rr"), 29, 31},
			[]any{alSym("add-i"), 0, 0, 1},
			[]any{alSym("ldp-post"), 29, 30, 31, 2},
			[]any{alSym("ret")},
		}) &&
		alEqual(xaBeA64PeepPairLdst(
			[]any{
				[]any{alSym("ldur-x"), 1, 29, -16},
				[]any{alSym("ldur-x"), 2, 29, -8},
				[]any{alSym("ret")},
			},
			nil,
		), []any{[]any{alSym("ldp-off"), 1, 2, 29, -2}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPairLdst(
			[]any{[]any{alSym("str-d"), 0, 31, 16}, []any{alSym("str-d"), 1, 31, 24}, []any{alSym("ret")}},
			nil,
		), []any{[]any{alSym("stp-d-off"), 0, 1, 31, 2}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPairLdst(
			[]any{[]any{alSym("ldr-x"), 0, 0, 0}, []any{alSym("ldr-x"), 1, 0, 8}, []any{alSym("ret")}},
			nil,
		), []any{[]any{alSym("ldr-x"), 0, 0, 0}, []any{alSym("ldr-x"), 1, 0, 8}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPairLdst(
			[]any{[]any{alSym("ldr-x"), 1, 0, 0}, []any{alSym("ldr-x"), 1, 0, 8}, []any{alSym("ret")}},
			nil,
		), []any{[]any{alSym("ldr-x"), 1, 0, 0}, []any{alSym("ldr-x"), 1, 0, 8}, []any{alSym("ret")}}) &&
		alEqual(xaBeA64PeepPairLdst(
			[]any{[]any{alSym("ldr-x"), 1, 0, 512}, []any{alSym("ldr-x"), 2, 0, 520}, []any{alSym("ret")}},
			nil,
		), []any{[]any{alSym("ldr-x"), 1, 0, 512}, []any{alSym("ldr-x"), 2, 0, 520}, []any{alSym("ret")}}))
}

// Parse one S-expression IR list on demand so selftest fixtures add zero static-quote cells to compiler startup.
// local
func xaBeA64ParseIr(s any) any {
	return alHead(xaStdParseLisp(s))
}

// Scalar codegen peephole checks: signed-width sbfm range fusion, ccmp-i short-circuit fusion (with live-NZCV refusal),
// cold trap deduplication, framed epilogue merging, dead prologue nil-init folding, narrow-load unscaling, copy-prop,
// orr-r tag-0 propagation, and user-fn-only `adr-ldr-x` CSE + `rt_*` startup safety.
func xaBeA64ScalarPeepSelftest() any {
	return alAnd(
		alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_sw\") (orr-bm 16 31 33 32) (cmp-r 0 16) (bcond \"lt\" 9) (orr-bm 16 31 0 30) (cmp-r 0 16) (bcond \"gt\" 9) (ret) (lbl 9) (brk 0))")), xaBeA64ParseIr("((lbl \"xfn_sw\") (sbfm 16 0 0 31) (cmp-r 0 16) (bcond \"ne\" 9) (ret) (lbl 9) (brk 0))")),
		func() any {
			return alAnd(
				alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")), xaBeA64ParseIr("((cmp-i 0 32) (ccmp-i 0 9 4 \"ne\") (bcond \"eq\" 7) (movz 0 0 0) (ret) (lbl 7) (movz 0 1 0) (ret))")),
				func() any {
					return alAnd(
						alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((tst-bm 0 0 2) (bcond \"ne\" 7) (cbz 1 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")), xaBeA64ParseIr("((tst-bm 0 0 2) (ccmp-i 1 0 4 \"eq\") (bcond \"eq\" 7) (movz 0 1 0) (ret) (lbl 7) (movz 0 0 0) (ret))")),
						func() any {
							return alAnd(
								alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")), xaBeA64ParseIr("((cmp-i 0 32) (bcond \"eq\" 7) (cmp-i 0 9) (bcond \"eq\" 7) (cset 0 \"eq\") (ret) (lbl 7) (ret))")),
								func() any {
									return alAnd(
										alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))")), xaBeA64ParseIr("((cbz 0 10) (cbz 1 10) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0))")),
										func() any {
											return alAnd(
												alEqual(xaBeA64PeepPairLdst(
													xaBeA64ParseIr("((lbl \"xfn_ep\") (stp-off 16 22 29 -6) (mov-rr 19 0) (stur-x 1 29 -48) (cbz 0 20) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret))"),
													nil,
												), xaBeA64ParseIr("((lbl \"xfn_ep\") (stp-off 1 22 29 -6) (mov-rr 19 0) (cbz 0 20) (lbl \".Ltm_xfn_ep_0\") (str-x 31 28 224) (ldp-off 20 19 29 -3) (mov-rr 31 29) (ldp-post 29 30 31 2) (ret) (lbl 20) (movz 0 7 0) (b \".Ltm_xfn_ep_0\"))")),
												func() any {
													return alAnd(
														alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((ldursw-x 8 0 131) (ubfm 8 8 61 60) (cmn-i 8 56) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")), xaBeA64ParseIr("((ldursw-x 8 0 131) (cmn-i 8 7) (bcond \"eq\" 8) (movz 0 0 0) (str-x 31 28 224) (ret) (lbl 8) (movz 0 8 0) (str-x 31 28 224) (ret))")),
														func() any {
															return alAnd(
																alEqual(xaBeA64PeepPost(xaBeA64ParseIr("((mov-rr 19 2) (mov-rr 20 0) (mov-rr 0 20) (mov-rr 2 19) (bl \"g\") (ret))")), xaBeA64ParseIr("((mov-rr 19 2) (mov-rr 20 0) (bl \"g\") (ret))")),
																func() any {
																	return alAnd(
																		func() any {
																			irMul := xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_m\") (orr-r 3 0 1) (tst-bm 3 0 2) (bcond \"ne\" 9) (sbfm 3 0 3 63) (mul 2 3 1) (and-bm 2 2 61 60) (mov-rr 0 2) (ret) (lbl 9) (brk 0))"))
																			irCse := xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_c\") (adr-ldr-x 0 \"rt_val_t\") (adr-ldr-x 1 \"rt_val_t\") (add-r 0 0 1) (ret))"))
																			irRt := xaBeA64Peephole(xaBeA64ParseIr("((lbl \"rt_w2p_intern_t\") (adr-ldr-x 3 \"rt_val_t\") (cbz 3 9) (cmp-i 3 7) (bcond \"ne\" 8) (lbl 9) (movz 0 0 0) (ret) (lbl 8) (mov-rr 0 3) (ret))"))
																			return alAnd(
																				(!(alTruthy(xaBeA64IrHasOpP(irMul, alSym("and-bm"))))),
																				func() any {
																					return alAnd(
																						xaBeA64IrHasExactOpP(irCse, []any{alSym("mov-rr"), 1, 0}),
																						func() any {
																							return alAnd(
																								xaBeA64IrHasOpP(irRt, alSym("cbz")),
																								func() any {
																									return xaBeA64IrHasOpP(irRt, alSym("cmp-i"))
																								},
																							)
																						},
																					)
																				},
																			)
																		}(),
																		func() any {
																			return xaBeA64ScalarPeepAdvSelftest()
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

// Adversarial regression checks covering jump-table/br CFG refusal, per-site live-x16 hoist safety, raw-mv x1 preservation,
// target-live and-bit refusal, address-taken trap label preservation, stale copy-m swidth refusal, MV stp-off seen-clr, and reload copy-m.
// local
func xaBeA64ScalarPeepAdvSelftest() any {
	irJtb := xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_j\") (cbz 2 20) (movz 1 0 0) (lbl 5) (lbl \"xjtb_3\") (add-i 16 0 16) (ldr-rx 6 16 1 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (ret) (lbl 20) (adr-lbl 16 \"xjtbl_9\") (ldr-rx 16 16 3 1) (br 16))"))
	irX16 := xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_x16\") (movz 1 0 0) (lbl 5) (add-i 16 0 16) (ldr-rx 2 16 1 3) (ldr-rx 3 16 4 3) (add-i 16 0 16) (ldr-rx 6 16 7 3) (add-i 1 1 1) (cmp-i 1 10) (bcond \"lt\" 5) (add-r 0 2 3) (add-r 0 0 6) (ret))"))
	irRmv := xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_rmv\") (cmp-r 0 2) (cset 1 \"eq\") (cbz 1 7) (movz 0 1 0) (str-x 31 28 224) (ret) (lbl 7) (movz 0 2 0) (str-x 31 28 224) (ret))"))
	irAb := xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_ab\") (and-bm 16 3 63 0) (cmp-i 16 0) (bcond \"ne\" 7) (movz 16 5 0) (str-x 16 0 8) (ret) (lbl 7) (str-x 16 0 16) (ret))"))
	irDt := xaBeA64PeepPost(xaBeA64ParseIr("((lbl \"xfn_dt\") (adr-lbl 5 8) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 8) (lbl 11) (bl \"rt_prim_oob\") (brk 0) (lbl 12) (movz 0 9 0) (ret))"))
	irSw := xaBeA64Peephole(xaBeA64ParseIr("((lbl \"xfn_swm\") (ldr-x 16 0 8) (mov-rr 17 16) (add-i 6 16 1) (movn 16 65535 0) (cmp-r 17 16) (bcond \"lt\" 9) (movz 16 65535 0) (cmp-r 17 16) (bcond \"gt\" 9) (add-r 0 17 6) (ret) (lbl 9) (brk 0))"))
	irRl := xaBeA64PeepPost(xaBeA64ParseIr("((mov-rr 5 1) (stur-x 2 29 -24) (ldur-x 5 29 -24) (add-r 0 5 2) (mov-rr 5 1) (ret))"))
	irMv := xaBeA64PeepDceRetarget(
		xaBeA64ParseIr("((lbl \"xfn_mv\") (bl \"xfn_h\") (str-x 31 28 224) (movz 1 336 0) (movz 16 2 0) (ldr-x 17 29 0) (stp-off 16 17 28 27) (ret))"),
		map[any]any{},
		nil,
	)
	irFpLdp := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((ldr-x 30 29 8) (str-x 30 29 16) (ldr-x 29 29 0) (ret))"),
		nil,
	)
	irFpInit1 := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldr-x 29 29 0) (stur-x 0 29 -32) (ret))"),
		nil,
	)
	irFpInit2 := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((stp-off 16 16 29 -4) (str-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
		nil,
	)
	irFpInit3 := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldur-x 5 29 -28) (stur-x 0 29 -32) (ret))"),
		nil,
	)
	irFpInit4 := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((stp-off 16 16 29 -4) (ldp-off 29 5 29 -2) (stur-x 0 29 -32) (ret))"),
		nil,
	)
	irNilRef1 := xaBeA64PeepPostLoop(
		xaBeA64ParseIr("((tbz 0 63 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
		map[any]any{},
		nil,
	)
	irNilRef2 := xaBeA64PeepPostLoop(
		xaBeA64ParseIr("((cmp-i 0 5) (bcond \"ge\" 10) (b 20) (lbl 10) (cmp-i 0 100) (bcond \"gt\" 20) (ret) (lbl 20) (ret))"),
		map[any]any{},
		nil,
	)
	irC16 := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((lbl \"xfn_c16\") (ldur-x 16 29 -24) (str-x 16 28 216) (ldur-x 16 29 -16) (str-x 16 28 224) (ret))"),
		nil,
	)
	irOv := xaBeA64PeepPairLdst(
		xaBeA64ParseIr("((lbl \"xfn_ov\") (movz 16 7 0) (stp-off 16 16 29 -4) (ldur-x 1 29 -28) (stur-x 0 29 -32) (ret))"),
		nil,
	)
	irBlr := xaBeA64PeepDedupTraps(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (blr 2) (brk 0) (lbl 11) (blr 2) (brk 0))"))
	irBlx := xaBeA64PeepDedupTraps(xaBeA64ParseIr("((cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"xfn_foo\") (brk 0) (lbl 11) (bl \"xfn_foo\") (brk 0))"))
	irCtu := xaBeA64PeepDedupTraps(xaBeA64ParseIr("((stur-x 2 28 208) (cbz 0 10) (cbz 1 11) (ret) (lbl 10) (bl \"rt_prim_oob\") (brk 0) (lbl 11) (bl \"rt_prim_oob\") (brk 0))"))
	return alAnd(
		xaBeA64IrHasExactOpP(irJtb, []any{alSym("add-i"), 16, 0, 16}),
		func() any {
			return alAnd(
				xaBeA64IrHasExactOpP(irX16, []any{alSym("add-i"), 16, 0, 16}),
				func() any {
					return alAnd(
						xaBeA64IrHasExactOpP(irX16, []any{alSym("ldr-rx"), 3, 16, 4, 3}),
						func() any {
							return alAnd(
								xaBeA64IrHasExactOpP(irRmv, []any{alSym("cset"), 1, "eq"}),
								func() any {
									return alAnd(
										xaBeA64IrHasExactOpP(irAb, []any{alSym("and-bm"), 16, 3, 63, 0}),
										func() any {
											return alAnd(
												xaBeA64IrHasExactOpP(irDt, []any{alSym("lbl"), 11}),
												func() any {
													return alAnd(
														(!(alTruthy(xaBeA64IrHasExactOpP(irSw, []any{alSym("cmp-r"), 16, 16})))),
														func() any {
															return alAnd(
																xaBeA64IrHasExactOpP(irSw, []any{alSym("cmp-r"), 17, 16}),
																func() any {
																	return alAnd(
																		xaBeA64IrHasExactOpP(irRl, []any{alSym("mov-rr"), 5, 2}),
																		func() any {
																			return alAnd(
																				xaBeA64IrHasExactOpP(irRl, []any{alSym("mov-rr"), 5, 1}),
																				func() any {
																					return alAnd(
																						xaBeA64IrHasExactOpP(irMv, []any{alSym("movz"), 1, 336, 0}),
																						func() any {
																							return alAnd(
																								(!(alTruthy(xaBeA64IrHasOpP(irFpLdp, alSym("ldp-off"))))),
																								func() any {
																									return alAnd(
																										xaBeA64IrHasExactOpP(irFpInit1, []any{alSym("stp-off"), 16, 16, 29, -4}),
																										func() any {
																											return alAnd(
																												xaBeA64IrHasExactOpP(irFpInit2, []any{alSym("stp-off"), 16, 16, 29, -4}),
																												func() any {
																													return alAnd(
																														xaBeA64IrHasExactOpP(irFpInit3, []any{alSym("stp-off"), 16, 16, 29, -4}),
																														func() any {
																															return alAnd(
																																xaBeA64IrHasExactOpP(irFpInit4, []any{alSym("stp-off"), 16, 16, 29, -4}),
																																func() any {
																																	return alAnd(
																																		xaBeA64IrHasOpP(irNilRef1, alSym("tbnz")),
																																		func() any {
																																			return alAnd(
																																				xaBeA64IrHasOpP(irNilRef2, alSym("cmp-i")),
																																				func() any {
																																					return alAnd(
																																						(!(alTruthy(xaBeA64IrHasOpP(irC16, alSym("stp-off"))))),
																																						func() any {
																																							return alAnd(
																																								xaBeA64IrHasExactOpP(irOv, []any{alSym("stp-off"), 16, 16, 29, -4}),
																																								func() any {
																																									return alAnd(
																																										xaBeA64IrHasExactOpP(irBlr, []any{alSym("lbl"), 11}),
																																										func() any {
																																											return alAnd(
																																												xaBeA64IrHasExactOpP(irBlx, []any{alSym("lbl"), 11}),
																																												func() any {
																																													return alAnd(
																																														xaBeA64IrHasExactOpP(irCtu, []any{alSym("lbl"), 11}),
																																														func() any {
																																															return ((xaBeA64PeepFoldCselOp([]any{alSym("add-i"), 31, 0, 1}, []any{alSym("csel"), 1, 31, 2, "eq"}) == nil) &&
																																																(xaBeA64PeepFoldCselOp([]any{alSym("neg-r"), 31, 0}, []any{alSym("csel"), 1, 31, 2, "eq"}) == nil) &&
																																																(xaBeA64PeepFoldCselOp([]any{alSym("mvn-r"), 31, 0}, []any{alSym("csel"), 1, 2, 31, "eq"}) == nil))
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

// Combined P9 AArch64 peephole/NHR/f64-constant selftest returning t, or raising with the failing group's name.
func xaBeA64P9PeepSelftest() any {
	if (!alTruthy(xaBeA64FconstSelftest())) {
		panic("a64 P9 f64 constant selftest failed")
	} else if (!alTruthy(xaBeA64PostPeepSelftest())) {
		panic("a64 P9 post-RA peephole selftest failed")
	} else if (!alTruthy(xaBeA64ScalarPeepSelftest())) {
		panic("a64 scalar codegen peephole selftest failed")
	} else if (!alTruthy(xaBeA64NhrSelftest())) {
		panic("a64 P9 NHR selftest failed")
	} else {
		return true
	}
}

// True when 64-bit integer multiply constant `c` lowers to a single ARMv8 ALU/shift instruction (`0`, `±1`, `2^k`, `2^k+1`, `1-2^k`).
// local
func xaBeA64Mul1insnImmP(c any) any {
	if (alEqual(c, 0) || alEqual(c, 1) || alEqual(c, -1)) {
		return true
	} else if ((c >= 2) && (c <= 576460752303423489)) {
		return (((c <= 576460752303423488) && ((c & alWrap((c - 1))) == 0)) ||
			((c > 2) && ((alWrap((c - 1)) & alWrap((c - 2))) == 0)))
	} else if ((c <= -3) && (c >= -576460752303423487)) {
		m := alWrap((1 - c))
		return ((m & alWrap((m - 1))) == 0)
	} else {
		return nil
	}
}

// local
func xaBeA64HcImmWeight(op any, idx any, c any) int64 {
	if ((!numberp(c)) || f64p(c)) {
		return 0
	} else if (alEqual(op, "l.mul") || alEqual(op, "l.umulh") || alEqual(op, "l.mulh")) {
		if (alEqual(op, "l.mul") && alTruthy(xaBeA64Mul1insnImmP(c))) {
			return 0
		} else if ((!(alEqual(op, "l.mul"))) && (!(idx == 1))) {
			return 0
		} else if ((c < 0) || (c > 65535)) {
			return 8
		} else if (c > 1) {
			return 4
		} else {
			return 0
		}
	} else if ((alEqual(op, "l.udiv") || alEqual(op, "l.sdiv")) && (idx == 0)) {
		if ((c < 0) || (c > 65535)) {
			return 6
		} else {
			return 0
		}
	} else if (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne")) {
		if ((c >= 0) && (c <= 4095)) {
			return 0
		} else if ((c >= -4095) && (c < 0) && (!(alEqual(op, "l.sub") && (idx == 0)))) {
			return 0
		} else if ((c < 0) || (c > 65535)) {
			return 6
		} else {
			return 2
		}
	} else if (alEqual(op, "l.and") || alEqual(op, "l.or") || alEqual(op, "l.xor")) {
		if (alEqual(c, 0) || alEqual(c, -1) || (!(xaBeA64EncodeBitmask(c) == nil))) {
			return 0
		} else if ((c < 0) || (c > 65535)) {
			return 6
		} else {
			return 2
		}
	} else {
		return 0
	}
}

// local
func xaBeA64HcAddCnt(c any, w int64, cntM any, ks any) any {
	if (w <= 0) {
		return alCons(cntM, ks)
	} else {
		prev := func() any { if alHas(cntM, c) { return alGet(cntM, c) }; return 0 }()
		nks := func() any { if (prev == 0) { return alCons(c, ks) }; return ks }()
		return alCons(alPut(cntM, c, alWrap((prev + w))), nks)
	}
}

// local
func xaBeA64HcCountInsts(insts []any, i int64, n int64, valtbl any, cntM any, ks any) any {
	if (i >= n) {
		return alCons(cntM, ks)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		i64Ok := (pairp(dsts) &&
			(alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") ||
				(alEqual(alStr(xaAirVDstType(alHead(dsts))), "b1") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64") &&
					alEqual(alStr(xaAirVOpType(nth(1, args), valtbl)), "i64"))))
		if ((!alTruthy(i64Ok)) ||
			(!pairp(args)) ||
			(!pairp(alTail(args))) ||
			(alEqual(op, "l.add") && alEqual(nth(1, args), []any{alSym("imm-i"), 0}))) {
			return xaBeA64HcCountInsts(insts, alWrap((i + 1)), n, valtbl, cntM, ks)
		} else {
			a0 := nth(0, args)
			a1 := nth(1, args)
			r0 := func() any { if alEq(xaAirVOpTag(a0), alSym("imm-i")) { return xaBeA64HcAddCnt(xaAirVOpArg1(a0), xaBeA64HcImmWeight(op, 0, xaAirVOpArg1(a0)), cntM, ks) }; return alCons(cntM, ks) }()
			r1 := func() any {
				if alEq(xaAirVOpTag(a1), alSym("imm-i")) {
					return xaBeA64HcAddCnt(
						xaAirVOpArg1(a1),
						xaBeA64HcImmWeight(op, 1, xaAirVOpArg1(a1)),
						alHead(r0),
						alTail(r0),
					)
				} else {
					return r0
				}
			}()
			return xaBeA64HcCountInsts(insts, alWrap((i + 1)), n, valtbl, alHead(r1), alTail(r1))
		}
	}
}

// local
func xaBeA64HcCountBlks(bids any, bm any, valtbl any, cntM any, ks any) any {
	if (bids == nil) {
		return alCons(cntM, ks)
	} else {
		iv := alGet(bm, alHead(bids))
		r := xaBeA64HcCountInsts(iv, 0, alLen(iv), valtbl, cntM, ks)
		return xaBeA64HcCountBlks(alTail(bids), bm, valtbl, alHead(r), alTail(r))
	}
}

// local
func xaBeA64HcPickBest(ks any, cntM any, taken any, bestK any, bestW int64) any {
	if (ks == nil) {
		return bestK
	} else {
		k := alHead(ks)
		w := alGet(cntM, k)
		if ((!(alHas(taken, k))) && (w > bestW)) {
			return xaBeA64HcPickBest(alTail(ks), cntM, taken, k, w)
		} else {
			return xaBeA64HcPickBest(alTail(ks), cntM, taken, bestK, bestW)
		}
	}
}

// local
func xaBeA64HcPickN(ks any, cntM any, valtbl any, rem int64, id int64, km any, insAcc any) any {
	if (rem <= 0) {
		return []any{km, reverse(insAcc), id}
	} else {
		bk := xaBeA64HcPickBest(ks, cntM, km, nil, 3)
		if (bk == nil) {
			return []any{km, reverse(insAcc), id}
		} else {
			fr := xaAirOptFreshVar("_a64k_", id, valtbl)
			vn := alHead(fr)
			mi := xaAirMkInst(
				[]any{[]any{vn, "i64"}},
				"l.add",
				[]any{[]any{alSym("imm-i"), bk}, []any{alSym("imm-i"), 0}},
				nil,
				nil,
				nil,
			)
			return xaBeA64HcPickN(
				ks,
				cntM,
				valtbl,
				alWrap((rem - 1)),
				alTail(fr),
				alPut(km, bk, vn),
				alCons(mi, insAcc),
			)
		}
	}
}

// local
func xaBeA64HcRwInsts(insts []any, i int64, n int64, valtbl any, km any, acc any, chg any) any {
	if (i >= n) {
		if alTruthy(chg) {
			return xaAirListToVec(reverse(acc))
		} else {
			return nil
		}
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dsts := xaAirInstDsts(ins)
		i64Ok := (pairp(dsts) &&
			(alEqual(alStr(xaAirVDstType(alHead(dsts))), "i64") ||
				(alEqual(alStr(xaAirVDstType(alHead(dsts))), "b1") &&
					pairp(args) &&
					pairp(alTail(args)) &&
					alEqual(alStr(xaAirVOpType(nth(0, args), valtbl)), "i64") &&
					alEqual(alStr(xaAirVOpType(nth(1, args), valtbl)), "i64"))))
		if ((!alTruthy(i64Ok)) ||
			(!pairp(args)) ||
			(!pairp(alTail(args))) ||
			(alEqual(op, "l.add") && alEqual(nth(1, args), []any{alSym("imm-i"), 0}))) {
			return xaBeA64HcRwInsts(insts, alWrap((i + 1)), n, valtbl, km, alCons(ins, acc), chg)
		} else {
			a0 := nth(0, args)
			a1 := nth(1, args)
			h0 := (alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
				(xaBeA64HcImmWeight(op, 0, xaAirVOpArg1(a0)) > 0) &&
				alHas(km, xaAirVOpArg1(a0)))
			h1 := (alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
				(xaBeA64HcImmWeight(op, 1, xaAirVOpArg1(a1)) > 0) &&
				alHas(km, xaAirVOpArg1(a1)))
			if (alTruthy(h0) || alTruthy(h1)) {
				na0 := func() any { if alTruthy(h0) { return []any{alSym("var"), alGet(km, xaAirVOpArg1(a0))} }; return a0 }()
				na1 := func() any { if alTruthy(h1) { return []any{alSym("var"), alGet(km, xaAirVOpArg1(a1))} }; return a1 }()
				nins := xaAirMkInst(
					dsts,
					xaAirInstOp(ins),
					alCons(na0, alCons(na1, alTail(alTail(args)))),
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaBeA64HcRwInsts(insts, alWrap((i + 1)), n, valtbl, km, alCons(nins, acc), true)
			} else {
				return xaBeA64HcRwInsts(insts, alWrap((i + 1)), n, valtbl, km, alCons(ins, acc), chg)
			}
		}
	}
}

// local
func xaBeA64HcRwBlks(bids any, bm any, valtbl any, km any) any {
	if (bids == nil) {
		return bm
	} else {
		b := alHead(bids)
		iv := alGet(bm, b)
		nv := xaBeA64HcRwInsts(iv, 0, alLen(iv), valtbl, km, nil, nil)
		return xaBeA64HcRwBlks(
			alTail(bids),
			func() any { if (nv == nil) { return bm }; return alPut(bm, b, nv) }(),
			valtbl,
			km,
		)
	}
}

// Append hoisted preheader instructions `pins` to `pv`, placing them before a trailing `b1` compare feeding `blk`'s `br`.
// local
func xaBeA64HcAppendPre(pv any, blk any, pins any) any {
	n := alLen(pv)
	tm := xaAirBlkTerm(blk)
	brVar := func() any {
		if ((n > 0) &&
			(!(tm == nil)) &&
			alEqual(alStr(xaAirTermOp(tm)), "br") &&
			pairp(xaAirTermArgs(tm)) &&
			alEq(xaAirVOpTag(alHead(xaAirTermArgs(tm))), alSym("var"))) {
			return xaAirVOpArg1(alHead(xaAirTermArgs(tm)))
		} else {
			return nil
		}
	}()
	last := func() any { if (brVar == nil) { return nil }; return alVecRef(pv, alWrap((n - 1))) }()
	ldsts := func() any { if (last == nil) { return nil }; return xaAirInstDsts(last) }()
	keepLast := ((!(brVar == nil)) &&
		pairp(ldsts) &&
		(alTail(ldsts) == nil) &&
		alEqual(nth(0, alHead(ldsts)), brVar) &&
		alEqual(alStr(nth(1, alHead(ldsts))), "b1"))
	if alTruthy(keepLast) {
		return xaAirOptLicmVecAppend(pv, 0, alWrap((n - 1)), xaAppendFast(pins, []any{last}), nil)
	} else {
		return xaAirOptLicmVecAppend(pv, 0, n, pins, nil)
	}
}

// local
func xaBeA64HcLoops(hdrs any, hm any, predsM any, rn any, rpo any, blocks any, blkidx any, valtbl any, bm any, entryIns any, id int64, chg any) any {
	if (hdrs == nil) {
		return []any{bm, entryIns, id, chg}
	} else {
		h := alHead(hdrs)
		li := xaAirOptLicmLoopInfo(h, hm, predsM, rn, rpo, bm, blocks, blkidx, valtbl)
		bids := nth(1, li)
		pre := nth(2, li)
		if ((pre == nil) || (!(alTruthy(xaAirOptLhLoopSafeP(bids, bm))))) {
			return xaBeA64HcLoops(alTail(hdrs), hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm, entryIns, id, chg)
		} else {
			cr := xaBeA64HcCountBlks(bids, bm, valtbl, map[any]any{}, nil)
			pr := xaBeA64HcPickN(alTail(cr), alHead(cr), valtbl, 6, id, map[any]any{}, nil)
			km := nth(0, pr)
			pins := nth(1, pr)
			id1 := nth(2, pr)
			if (pins == nil) {
				return xaBeA64HcLoops(
					alTail(hdrs),
					hm,
					predsM,
					rn,
					rpo,
					blocks,
					blkidx,
					valtbl,
					bm,
					entryIns,
					id1,
					chg,
				)
			} else {
				bm1 := xaBeA64HcRwBlks(bids, bm, valtbl, km)
				if alEq(pre, alSym("entry")) {
					return xaBeA64HcLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						bm1,
						xaAppendFast(entryIns, pins),
						id1,
						true,
					)
				} else {
					pv := alGet(bm1, pre)
					npv := xaBeA64HcAppendPre(pv, alVecRef(blocks, pre), pins)
					return xaBeA64HcLoops(
						alTail(hdrs),
						hm,
						predsM,
						rn,
						rpo,
						blocks,
						blkidx,
						valtbl,
						alPut(bm1, pre, npv),
						entryIns,
						id1,
						true,
					)
				}
			}
		}
	}
}

// Hoist up to 6 multi-instruction / >12-bit immediates out of call-free natural loops on AArch64.
func xaBeA64HoistLoopConsts(fn any) any {
	blocks := xaAirFnBlocks(fn)
	nb := func() any { if vecp(blocks) { return alLen(blocks) }; return 0 }()
	blkidx := xaAirFnBlkidx(fn)
	if ((nb <= 1) ||
		(blkidx == nil) ||
		alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "isr")) ||
		(!(alTruthy(xaAirOptLicmHasRetreatP(blocks, 0, nb, blkidx)))) ||
		alTruthy(xaAirOptHasHandlerP(blocks, 0, nb)) ||
		alTruthy(xaAirOptRpoHasHcaseP(xaAirOptLicmIota(0, nb, nil), blocks))) {
		return fn
	} else {
		valtbl := xaAirFnValtbl(fn)
		pri := xaAirOptBlksPri(blocks, blkidx)
		predsM := nth(0, pri)
		rpo := nth(1, pri)
		idom := nth(2, pri)
		hm := xaAirOptLicmBackedges(rpo, blocks, blkidx, idom, map[any]any{})
		if (alLen(hm) == 0) {
			return fn
		} else {
			rn := xaAirOptBuildRpoNum(rpo, 0, map[any]any{})
			bm0 := xaAirOptLicmBmInit(blocks, 0, nb, map[any]any{})
			hdrs := xaAirOptLicmHeaders(rpo, hm, nil)
			res := xaBeA64HcLoops(hdrs, hm, predsM, rn, rpo, blocks, blkidx, valtbl, bm0, nil, 0, nil)
			if (!(alTruthy(nth(3, res)))) {
				return fn
			} else {
				blks := xaAirOptLicmBlksFromBm(blocks, 0, nb, nth(0, res), nil)
				blks2 := func() any { if (nth(1, res) == nil) { return blks }; return xaAirOptLicmEntryPre(blks, nth(1, res), blkidx, valtbl) }()
				return xaAirOptRebuildFn(fn, xaAirListToVec(blks2))
			}
		}
	}
}

// Owners of the final IR of a dump compile (`ev-p`): `o0` are the owners of the first list of `irs` (the stripped
// emitted IR), carried through each consecutive pair of `irs` (one post-emission pass's input and output) by
// xa-be-a64-own-step; nil when not `ev-p`.
func xaBeA64OwnChain(evP any, o0 any, irs any) any {
	if (!alTruthy(evP)) {
		return nil
	} else if ((irs == nil) || (alTail(irs) == nil)) {
		return o0
	} else {
		return xaBeA64OwnChain(evP, xaBeA64OwnStep(alHead(irs), o0, alHead(alTail(irs))), alTail(irs))
	}
}

// Owners of the output `out` of one pass from its input `in` (owners `oin`, all lists): the same list keeps them, else
// each output instruction is matched to the input object it is (xa-be-a64-own-match) and the unmatched runs are
// assigned by xa-be-a64-own-runs.
func xaBeA64OwnStep(in any, oin any, out any) any {
	if alEq(in, out) {
		return oin
	} else {
		iv := xaAirListToVec(in)
		ov := xaAirListToVec(oin)
		xv := xaAirListToVec(out)
		m := xaAirListToVec(xaBeA64OwnMatch(xv, 0, alLen(xv), iv, 0, alLen(iv), nil))
		return xaBeA64OwnRuns(
			m,
			0,
			alLen(m),
			xv,
			iv,
			ov,
			-1,
			xaBeA64OwnUsed(m, 0, alLen(m), map[any]any{}),
			nil,
		)
	}
}

// Input index of each output instruction xv[j, n) (input cursor `p`, `ni` input instructions), on `acc` reversed: the
// object `eq` to it ahead of the cursor (128 ahead first, then the rest; the cursor moves past it), else behind the
// cursor (code a pass moved up; the cursor stays), else -1 (a new object).
func xaBeA64OwnMatch(xv any, j any, n any, iv any, p any, ni any, acc any) any {
	if (j >= n) {
		return reverse(acc)
	} else {
		ins := alAt(xv, j)
		w := func() any { if (alWrap((p + 128)) < ni) { return alWrap((p + 128)) }; return ni }()
		q0 := xaBeA64EvFind(ins, iv, p, w)
		q1 := func() any { if (q0 >= 0) { return q0 }; return xaBeA64EvFind(ins, iv, w, ni) }()
		q := func() any { if (q1 >= 0) { return q1 }; return xaBeA64EvFind(ins, iv, 0, p) }()
		return xaBeA64OwnMatch(
			xv,
			alWrap((j + 1)),
			n,
			iv,
			func() any { if (q1 >= 0) { return alWrap((q1 + 1)) }; return p }(),
			ni,
			alCons(q, acc),
		)
	}
}

// Set (map) of the input indices m[j, n) matched by some output instruction (kept or moved code).
func xaBeA64OwnUsed(m any, j any, n any, acc any) any {
	if (j >= n) {
		return acc
	} else if (alAt(m, j) >= 0) {
		return xaBeA64OwnUsed(m, alWrap((j + 1)), n, alPut(acc, alAt(m, j), true))
	} else {
		return xaBeA64OwnUsed(m, alWrap((j + 1)), n, acc)
	}
}

// Owners of the output instructions m[j, n) (`m[j]`: input index or -1; `xv` / `iv` the output / input instructions,
// `ov` the input owners; `pa` the input index of the last forward match; `used` the matched input indices), on `acc`
// reversed. A run of new objects between forward matches `pa` and `qb` replaced the input instructions D of (pa, qb)
// that no output instruction is (code the pass moved elsewhere is not replaced); xa-be-a64-own-new-run assigns them.
func xaBeA64OwnRuns(m any, j any, n any, xv any, iv any, ov any, pa any, used any, acc any) any {
	if (j >= n) {
		return reverse(acc)
	} else if (alAt(m, j) >= 0) {
		return xaBeA64OwnRuns(
			m,
			alWrap((j + 1)),
			n,
			xv,
			iv,
			ov,
			func() any { if (alAt(m, j) > pa) { return alAt(m, j) }; return pa }(),
			used,
			alCons(alAt(ov, alAt(m, j)), acc),
		)
	} else {
		e := xaBeA64OwnRunEnd(m, j, n)
		qb := func() any { if (e < n) { return xaBeA64OwnNextFwd(m, e, n, pa, alLen(ov)) }; return alLen(ov) }()
		dv := xaAirListToVec(xaBeA64OwnUnused(alWrap((qb - 1)), pa, used, nil))
		nd := alLen(dv)
		one := func() any { if (nd > 0) { return xaBeA64OwnUniq(ov, dv, 0, alAt(ov, alAt(dv, 0))) }; return nil }()
		return xaBeA64OwnRuns(
			m,
			e,
			n,
			xv,
			iv,
			ov,
			pa,
			used,
			xaBeA64OwnNewRun(
				xv,
				j,
				j,
				e,
				iv,
				ov,
				dv,
				func() any { if (nd == alWrap((e - j))) { return 0 }; return -1 }(),
				func() any { if ((one == nil) || (alWrap((e - j)) > alWrap((alWrap((2 * nd)) + 2)))) { return nil }; return alHead(one) }(),
				acc,
				(alWrap((e - j)) > alWrap((alWrap((2 * nd)) + 2))),
			),
		)
	}
}

// Owners of the new instructions xv[j, e) replacing the input instructions `dv`, on `acc`: a label is unowned (fill
// gives it the code after it); a multi-instruction fused branch keeps the hot AIR owner of the branch it replaced in
// `dv` (leaving 1-for-1 shrink-wrap retargets and inserted branches nil); a diamond `csel`/`csinc`/`csinv`/`csneg`
// appended after a kept arm instruction (`dv` empty or deleted join labels only) inherits that arm's hot AIR owner so
// it is not attributed to the join block; else position `i` of a one-for-one rewrite (`i >= 0`) of the same opcode
// takes its input's owner, else D's single owner `one`, else xa-be-a64-own-source (`j0`: the run's first new
// instruction; for a run far longer than the code it replaced, `long-p`, only an instruction of an opcode D holds takes
// an owner).
func xaBeA64OwnNewRun(xv any, j0 any, j any, e any, iv any, ov any, dv any, i any, one any, acc any, longP any) any {
	if (j >= e) {
		return acc
	} else {
		ins := alAt(xv, j)
		po := func() any { if pairp(acc) { return alHead(acc) }; return nil }()
		return xaBeA64OwnNewRun(
			xv,
			j0,
			alWrap((j + 1)),
			e,
			iv,
			ov,
			dv,
			func() any { if (i >= 0) { return alWrap((i + 1)) }; return i }(),
			one,
			alCons(func() any {
				if alEq(alHead(ins), alSym("lbl")) {
					return nil
				} else if alTruthy(xaBeA64EvBrP(ins)) {
					if ((!alTruthy(longP)) && (alWrap((e - j0)) == 1) && (alLen(dv) > 1)) {
						return xaBeA64OwnBrOwner(iv, ov, dv, po)
					} else {
						return nil
					}
				} else if ((alWrap((j + 1)) < e) &&
					alTruthy(member(
						alHead(alAt(xv, alWrap((j + 1)))),
						[]any{alSym("cmp-i"), alSym("cmp-r"), alSym("cmn-i"), alSym("tst-bm")},
					)) &&
					pairp(xaBeA64EvDstRegs(ins)) &&
					alTruthy(xaBeA64EvScratchOnlyP(xaBeA64EvDstRegs(ins)))) {
					return nil
				} else if (alTruthy(member(alHead(ins), []any{alSym("csel"), alSym("csinc"), alSym("csinv"), alSym("csneg")})) &&
					alTruthy(xaBeA64OwnAllLblsP(iv, dv, 0)) &&
					vecp(po) &&
					(!(alTruthy(alAt(po, 2)))) &&
					(alAt(po, 0) >= 0)) {
					return po
				} else if ((i >= 0) && alEq(alHead(alAt(iv, alAt(dv, i))), alHead(ins))) {
					return alAt(ov, alAt(dv, i))
				} else if (!(one == nil)) {
					return one
				} else if (alLen(dv) == 0) {
					return nil
				} else if (alTruthy(longP) && (xaBeA64OwnNthOp(alHead(ins), iv, dv, 0, 0) < 0)) {
					return nil
				} else {
					return alAt(ov, xaBeA64OwnSource(ins, iv, dv, xaBeA64OwnOpCount(xv, j0, j, alHead(ins), 0)))
				}
			}(), acc),
			longP,
		)
	}
}

// True when every input instruction in dv[i, ..) is a label (no real instruction was replaced in `(pa, qb)`).
func xaBeA64OwnAllLblsP(iv any, dv any, i any) any {
	if (i >= alLen(dv)) {
		return true
	} else if (!(alEq(alHead(alAt(iv, alAt(dv, i))), alSym("lbl")))) {
		return nil
	} else {
		return xaBeA64OwnAllLblsP(iv, dv, alWrap((i + 1)))
	}
}

// Hot AIR owner of the branch in `dv` that a fused or retargeted branch replaced: prefer the last hot branch in `dv`
// sharing the preceding owner `po`'s block, else the unique block's last hot branch in `dv`, else nil.
func xaBeA64OwnBrOwner(iv any, ov any, dv any, po any) any {
	pblk := func() any { if (vecp(po) && (!(alTruthy(alAt(po, 2)))) && (alAt(po, 0) >= 0)) { return alAt(po, 0) }; return -1 }()
	same := func() any { if (pblk >= 0) { return xaBeA64OwnLastBrBlk(iv, ov, dv, alLen(dv), pblk) }; return nil }()
	if (!(same == nil)) {
		return same
	} else {
		return xaBeA64OwnUniqBr(iv, ov, dv, 0, alLen(dv), nil)
	}
}

// Last hot AIR-owned branch in dv[0, e) whose block id equals `blk`, or nil.
func xaBeA64OwnLastBrBlk(iv any, ov any, dv any, e any, blk any) any {
	if (e <= 0) {
		return nil
	} else {
		k := alAt(dv, alWrap((e - 1)))
		o := alAt(ov, k)
		if (alTruthy(xaBeA64EvBrP(alAt(iv, k))) &&
			vecp(o) &&
			(!(alTruthy(alAt(o, 2)))) &&
			(alAt(o, 0) == blk)) {
			return o
		} else {
			return xaBeA64OwnLastBrBlk(iv, ov, dv, alWrap((e - 1)), blk)
		}
	}
}

// Last hot AIR-owned branch in dv[i, n) when every hot AIR-owned branch in `dv` shares one block (`best`), else nil.
func xaBeA64OwnUniqBr(iv any, ov any, dv any, i any, n any, best any) any {
	if (i >= n) {
		return best
	} else {
		k := alAt(dv, i)
		o := alAt(ov, k)
		if (alTruthy(xaBeA64EvBrP(alAt(iv, k))) &&
			vecp(o) &&
			(!(alTruthy(alAt(o, 2)))) &&
			(alAt(o, 0) >= 0)) {
			if ((best == nil) || (alAt(o, 0) == alAt(best, 0))) {
				return xaBeA64OwnUniqBr(iv, ov, dv, alWrap((i + 1)), n, o)
			} else {
				return nil
			}
		} else {
			return xaBeA64OwnUniqBr(iv, ov, dv, alWrap((i + 1)), n, best)
		}
	}
}

// True when every register name of `rs` is the scratch `x16` or `x17`.
func xaBeA64EvScratchOnlyP(rs any) any {
	if (rs == nil) {
		return true
	} else if alTruthy(member(alHead(rs), []any{"x16", "x17"})) {
		return xaBeA64EvScratchOnlyP(alTail(rs))
	} else {
		return nil
	}
}

// Number of the instructions of xv[j, e) with opcode `op`, plus `k`.
func xaBeA64OwnOpCount(xv any, j any, e any, op any, k any) any {
	if (j >= e) {
		return k
	} else if alEq(alHead(alAt(xv, j)), op) {
		return xaBeA64OwnOpCount(xv, alWrap((j + 1)), e, op, alWrap((k + 1)))
	} else {
		return xaBeA64OwnOpCount(xv, alWrap((j + 1)), e, op, k)
	}
}

// Input indices of (lo, i] that no output instruction matched (`used`), ascending, on `acc`.
func xaBeA64OwnUnused(i any, lo any, used any, acc any) any {
	if (i <= lo) {
		return acc
	} else if alHas(used, i) {
		return xaBeA64OwnUnused(alWrap((i - 1)), lo, used, acc)
	} else {
		return xaBeA64OwnUnused(alWrap((i - 1)), lo, used, alCons(i, acc))
	}
}

// Input index among the non-empty `dv` of the instruction a new instruction `ins` was rewritten from: for a register
// move, the last writing its destination (a move a pass adds restores a register whose value the replaced code
// computed, such as a shrink-wrap restore of a renamed prefix temporary); else the last of the same opcode writing the
// same register (a forwarded reload); else the `nth`
// instruction of the same opcode (`nth`: the earlier new instructions of that opcode in the run; several fused
// computations keep their order), else the last of the same opcode (a fused computation keeps the opcode of the
// instruction computing its value; the moves around it are glue), else the last writing `ins`'s first destination
// register (a pair load of two loads, a fused move), else the first.
func xaBeA64OwnSource(ins any, iv any, dv any, nth any) any {
	ds := xaBeA64EvDstRegs(ins)
	kw := func() any { if (ds == nil) { return -1 }; return xaBeA64OwnLastWrites(alHead(ds), iv, dv, alLen(dv)) }()
	km0 := func() any { if pairp(alTail(alTail(ins))) { return xaBeA64OwnSameTail(ins, iv, dv, alLen(dv)) }; return -1 }()
	km := func() any {
		if (km0 >= 0) {
			return km0
		} else if (pairp(alTail(alTail(alTail(ins)))) &&
			alTruthy(member(
				alHead(ins),
				[]any{
					alSym("add-i"),
					alSym("sub-i"),
					alSym("adds-i"),
					alSym("subs-i"),
					alSym("add-i12"),
					alSym("sub-i12"),
					alSym("ldur-x"),
					alSym("ldr-x"),
					alSym("ldur-w"),
					alSym("ldr-w"),
					alSym("ldur-d"),
					alSym("ldr-d"),
					alSym("ubfm"),
					alSym("sbfm"),
					alSym("and-bm"),
					alSym("orr-bm"),
					alSym("eor-bm"),
					alSym("tst-bm"),
				},
			))) {
			return xaBeA64OwnSameImm(ins, iv, dv, alLen(dv))
		} else {
			return -1
		}
	}()
	k0 := xaBeA64OwnNthOp(alHead(ins), iv, dv, 0, nth)
	k := func() any { if (k0 >= 0) { return k0 }; return xaBeA64OwnLastOp(alHead(ins), iv, dv, alLen(dv)) }()
	if (alTruthy(member(alHead(ins), []any{alSym("mov-rr"), alSym("fmov-dd")})) && (kw >= 0)) {
		return kw
	} else if ((kw >= 0) && alEqual(alAt(iv, kw), ins)) {
		return kw
	} else if (km0 >= 0) {
		return km0
	} else if ((kw >= 0) && alEq(alHead(alAt(iv, kw)), alHead(ins))) {
		return kw
	} else if (km >= 0) {
		return km
	} else if (k >= 0) {
		return k
	} else if (kw >= 0) {
		return kw
	} else {
		return alAt(dv, 0)
	}
}

// Input index of the last of dv[0, e) with the same opcode and identical operands after operand 0 as `ins`, or -1.
func xaBeA64OwnSameTail(ins any, iv any, dv any, e any) any {
	if (e <= 0) {
		return -1
	} else {
		prev := alAt(iv, alAt(dv, alWrap((e - 1))))
		if (alEq(alHead(prev), alHead(ins)) && alEqual(alTail(alTail(prev)), alTail(alTail(ins)))) {
			return alAt(dv, alWrap((e - 1)))
		} else {
			return xaBeA64OwnSameTail(ins, iv, dv, alWrap((e - 1)))
		}
	}
}

// Input index of the last of dv[0, e) with the same opcode and identical immediate tail after dst/src as `ins`, or -1.
func xaBeA64OwnSameImm(ins any, iv any, dv any, e any) any {
	if (e <= 0) {
		return -1
	} else {
		prev := alAt(iv, alAt(dv, alWrap((e - 1))))
		if (alEq(alHead(prev), alHead(ins)) &&
			pairp(alTail(alTail(alTail(prev)))) &&
			alEqual(alTail(alTail(alTail(prev))), alTail(alTail(alTail(ins))))) {
			return alAt(dv, alWrap((e - 1)))
		} else {
			return xaBeA64OwnSameImm(ins, iv, dv, alWrap((e - 1)))
		}
	}
}

// Input index of the `k`-th (from 0) of dv[i, ..) with opcode `op`, or -1.
func xaBeA64OwnNthOp(op any, iv any, dv any, i any, k any) any {
	if (i >= alLen(dv)) {
		return -1
	} else if (!(alEq(alHead(alAt(iv, alAt(dv, i))), op))) {
		return xaBeA64OwnNthOp(op, iv, dv, alWrap((i + 1)), k)
	} else if (k == 0) {
		return alAt(dv, i)
	} else {
		return xaBeA64OwnNthOp(op, iv, dv, alWrap((i + 1)), alWrap((k - 1)))
	}
}

// Input index of the last of dv[0, e) with opcode `op`, or -1.
func xaBeA64OwnLastOp(op any, iv any, dv any, e any) any {
	if (e <= 0) {
		return -1
	} else if alEq(alHead(alAt(iv, alAt(dv, alWrap((e - 1))))), op) {
		return alAt(dv, alWrap((e - 1)))
	} else {
		return xaBeA64OwnLastOp(op, iv, dv, alWrap((e - 1)))
	}
}

// Input index of the last of dv[0, e) writing register `r`, or -1.
func xaBeA64OwnLastWrites(r any, iv any, dv any, e any) any {
	if (e <= 0) {
		return -1
	} else if alTruthy(xaBeA64EvWritesP(alAt(iv, alAt(dv, alWrap((e - 1)))), r)) {
		return alAt(dv, alWrap((e - 1)))
	} else {
		return xaBeA64OwnLastWrites(r, iv, dv, alWrap((e - 1)))
	}
}

// End of the run of -1 entries of m starting at j (below n).
func xaBeA64OwnRunEnd(m any, j any, n any) any {
	if ((j >= n) || (alAt(m, j) >= 0)) {
		return j
	} else {
		return xaBeA64OwnRunEnd(m, alWrap((j + 1)), n)
	}
}

// Input index of the first forward match (greater than `pa`) of m[j, n), else `ni`.
func xaBeA64OwnNextFwd(m any, j any, n any, pa any, ni any) any {
	if (j >= n) {
		return ni
	} else if (alAt(m, j) > pa) {
		return alAt(m, j)
	} else {
		return xaBeA64OwnNextFwd(m, alWrap((j + 1)), n, pa, ni)
	}
}

// `(list o)` when the owner of every input index dv[i, ..) is `equal` to `o`, else nil.
func xaBeA64OwnUniq(ov any, dv any, i any, o any) any {
	if (i >= alLen(dv)) {
		return []any{o}
	} else if alEqual(alAt(ov, alAt(dv, i)), o) {
		return xaBeA64OwnUniq(ov, dv, alWrap((i + 1)), o)
	} else {
		return nil
	}
}

// `(clean . owners)` of a marked emitted IR list: the instructions without markers and, in parallel, the owner of each:
// `pro` before the first marker, else `(vec blk idx cold-p)` (`blk = -1`: the prologue's cold tail code).
func xaBeA64EvSplit(ir any, blk any, idx any, coldP any, seen any, clean any, owners any) any {
	if (ir == nil) {
		return alCons(reverse(clean), reverse(owners))
	} else {
		ins := alHead(ir)
		if (!(alEq(alHead(ins), alSym("air-mark")))) {
			return xaBeA64EvSplit(
				alTail(ir),
				blk,
				idx,
				coldP,
				seen,
				alCons(ins, clean),
				alCons(func() any { if alTruthy(seen) { return []any{blk, idx, coldP} }; return alSym("pro") }(), owners),
			)
		} else if alEq(nth(1, ins), alSym("cold")) {
			return xaBeA64EvSplit(alTail(ir), -1, -1, true, true, clean, owners)
		} else if (nth(1, ins) < 0) {
			return xaBeA64EvSplit(alTail(ir), alWrap((-1 - nth(1, ins))), 0, coldP, true, clean, owners)
		} else {
			return xaBeA64EvSplit(alTail(ir), blk, nth(1, ins), coldP, true, clean, owners)
		}
	}
}

// The emit result `em` (`(ir . cmod)`) with its evidence markers stripped when `ev-p`.
func xaBeA64EvStripEm(evP any, em any) any {
	if alTruthy(evP) {
		return alCons(alHead(xaBeA64EvSplit(alHead(em), -1, -1, nil, nil, nil, nil)), alTail(em))
	} else {
		return em
	}
}

// Compile payload `(ir cmod meta)`, extended for a dump compile (`ev-p`) with the bound evidence text of
// xa-be-a64-csp-bind-ev and the compiled AIR-L function (`(at bind 0)`).
func xaBeA64EvPayload(evP any, irList any, cmod any, meta any, bind any) any {
	if alTruthy(evP) {
		return []any{irList, cmod, meta, xaBeA64CspBindEv(irList, bind, xaCmodXcmdata(cmod)), alAt(bind, 0)}
	} else {
		return []any{irList, cmod, meta}
	}
}

// Index in ev[lo, hi) of the object `eq` to `ins`, or -1.
func xaBeA64EvFind(ins any, ev any, lo any, hi any) any {
	if (lo >= hi) {
		return -1
	} else if alEq(alAt(ev, lo), ins) {
		return lo
	} else {
		return xaBeA64EvFind(ins, ev, alWrap((lo + 1)), hi)
	}
}

// True for an AArch64 MIR op whose operands are all registers and should not be matched by shrink-wrap prefix alignment.
func xaBeA64EvRegOpP(op any) any {
	return member(
		op,
		[]any{
			alSym("mov-rr"),
			alSym("cmp-r"),
			alSym("cmn-r"),
			alSym("tst-r"),
			alSym("smulh"),
			alSym("umulh"),
			alSym("sdiv"),
			alSym("udiv"),
			alSym("madd"),
			alSym("msub"),
			alSym("lslv"),
			alSym("lsrv"),
			alSym("asrv"),
			alSym("rorv"),
			alSym("fmov-dd"),
			alSym("fmov-xd"),
			alSym("fmov-dx"),
			alSym("fadd-d"),
			alSym("fsub-d"),
			alSym("fmul-d"),
			alSym("fdiv-d"),
			alSym("fcmp-d"),
		},
	)
}

// Owners `os` (a list over the final instructions `v`) with a shrink-wrapped prefix re-aligned: the code a pass moved
// ahead of the frame push (between the stack check and the first `stp x29, x30, [sp, #-16]!`) is a register-renamed copy
// of the start of the body, so each of its instructions takes the owner of the next emitted body instruction like it
// (xa-be-a64-ev-same-op, from the first AIR-owned emitted instruction, 8 ahead at most; register moves, branches and
// labels, which a pass may create or retarget, are left to the fill), unmatched ones nil.
func xaBeA64EvSwPrefix(v any, os any, ev any, evo any) any {
	pp := xaBeA64EvPushAt(v, 0, alLen(v))
	b0 := xaBeA64EvFirstOwned(evo, 0, alLen(evo))
	if ((pp <= 4) || (b0 < 0) || alTruthy(xaBeA64EvExitInP(v, 4, pp))) {
		return os
	} else {
		return xaBeA64EvSwLoop(v, os, ev, evo, 0, pp, b0, nil)
	}
}

// True when v[i, e) holds a return, trap or call (then the first frame push is no shrink-wrapped prologue but a cold
// bridge after a frameless body).
func xaBeA64EvExitInP(v any, i any, e any) any {
	if (i >= e) {
		return nil
	} else if alTruthy(member(alHead(alAt(v, i)), []any{alSym("ret"), alSym("brk"), alSym("bl"), alSym("blr")})) {
		return true
	} else {
		return xaBeA64EvExitInP(v, alWrap((i + 1)), e)
	}
}

// Index of the first frame push `(stp-pre 29 30 31 -2)` of v[i, n), or -1.
func xaBeA64EvPushAt(v any, i any, n any) any {
	if (i >= n) {
		return -1
	} else if alEqual(alAt(v, i), []any{alSym("stp-pre"), 29, 30, 31, -2}) {
		return i
	} else {
		return xaBeA64EvPushAt(v, alWrap((i + 1)), n)
	}
}

// Index of the first AIR-owned entry of evo[i, n), or -1.
func xaBeA64EvFirstOwned(evo any, i any, n any) any {
	if (i >= n) {
		return -1
	} else if vecp(alAt(evo, i)) {
		return i
	} else {
		return xaBeA64EvFirstOwned(evo, alWrap((i + 1)), n)
	}
}

// Loop of xa-be-a64-ev-sw-prefix over the owners `os` from final index `j` (prefix end `pp`, emitted cursor `c`).
func xaBeA64EvSwLoop(v any, os any, ev any, evo any, j any, pp any, c any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if ((j < 4) ||
		(j >= pp) ||
		vecp(alHead(os)) ||
		alTruthy(xaBeA64EvBrP(alAt(v, j))) ||
		alEq(alHead(alAt(v, j)), alSym("lbl"))) {
		return xaBeA64EvSwLoop(v, alTail(os), ev, evo, alWrap((j + 1)), pp, c, alCons(alHead(os), acc))
	} else {
		hi := func() any { if (alWrap((c + 12)) < alLen(ev)) { return alWrap((c + 12)) }; return alLen(ev) }()
		k := func() any { if alTruthy(xaBeA64EvRegOpP(alHead(alAt(v, j)))) { return -1 }; return xaBeA64EvSameOp(alAt(v, j), ev, evo, c, hi) }()
		if (k < 0) {
			return xaBeA64EvSwLoop(v, alTail(os), ev, evo, alWrap((j + 1)), pp, c, alCons(alHead(os), acc))
		} else {
			return xaBeA64EvSwLoop(
				v,
				alTail(os),
				ev,
				evo,
				alWrap((j + 1)),
				pp,
				alWrap((k + 1)),
				alCons(alAt(evo, k), acc),
			)
		}
	}
}

// Index of the first AIR-owned emitted instruction of ev[lo, hi) matching `ins` (exact operands after the first, or
// for immediate-bearing ops, identical immediate tail after dst/src so shrink-wrap register renames match in order), or -1.
func xaBeA64EvSameOp(ins any, ev any, evo any, lo any, hi any) any {
	if (lo >= hi) {
		return -1
	} else if (vecp(alAt(evo, lo)) &&
		alEq(alHead(alAt(ev, lo)), alHead(ins)) &&
		(xaListLen(alAt(ev, lo)) == xaListLen(ins)) &&
		((xaListLen(ins) < 3) ||
			alEqual(alTail(alTail(alAt(ev, lo))), alTail(alTail(ins))) ||
			((xaListLen(ins) == 4) &&
				alTruthy(member(
					alHead(ins),
					[]any{
						alSym("add-r"),
						alSym("sub-r"),
						alSym("adds-r"),
						alSym("subs-r"),
						alSym("mul"),
						alSym("and-r"),
						alSym("orr-r"),
						alSym("eor-r"),
					},
				))) ||
			((xaListLen(ins) >= 4) &&
				alTruthy(member(
					alHead(ins),
					[]any{
						alSym("add-i"),
						alSym("sub-i"),
						alSym("adds-i"),
						alSym("subs-i"),
						alSym("ldur-x"),
						alSym("ldr-x"),
						alSym("ldur-w"),
						alSym("ldr-w"),
						alSym("ldur-d"),
						alSym("ldr-d"),
						alSym("ubfm"),
						alSym("sbfm"),
						alSym("and-bm"),
						alSym("orr-bm"),
						alSym("eor-bm"),
						alSym("tst-bm"),
					},
				)) &&
				alEqual(alTail(alTail(alTail(alAt(ev, lo)))), alTail(alTail(alTail(ins))))))) {
		return lo
	} else {
		return xaBeA64EvSameOp(ins, ev, evo, alWrap((lo + 1)), hi)
	}
}

// Order key of an owner (`pos` maps a block id to its emitted position): 0 for the prologue, hot owners by (block
// position, index), every cold owner after every hot one and a duplicate copy `K` keyed apart from them.
func xaBeA64EvKey(o any, pos any) any {
	if (!vecp(o)) {
		return 0
	} else if (alTruthy(xaBeA64EvDupP(o)) && (alAt(o, 3) == 0)) {
		return 3
	} else if alTruthy(xaBeA64EvDupP(o)) {
		return alWrap((alWrap((alAt(o, 3) * 2199023255552)) + xaBeA64EvHotKey(o, pos)))
	} else if (alAt(o, 0) < 0) {
		return 1099511627776
	} else {
		return alWrap((func() any { if alTruthy(alAt(o, 2)) { return 1099511627776 }; return 0 }() + alWrap((alWrap((alWrap((xaBeA64EvPosOf(pos, alAt(o, 0)) + 1)) * 65536)) + alWrap((alAt(o, 1) + 1))))))
	}
}

// Hot order key of the position of owner `o` (xa-be-a64-ev-key of its main owner).
func xaBeA64EvHotKey(o any, pos any) any {
	return alWrap((alWrap((alWrap((xaBeA64EvPosOf(pos, alAt(o, 0)) + 1)) * 65536)) + alWrap((alAt(o, 1) + 1))))
}

// Emitted position of block `bid` in the position map `pos` (0 when absent).
func xaBeA64EvPosOf(pos any, bid any) any {
	p := alGet(pos, bid)
	if (p == nil) {
		return 0
	} else {
		return p
	}
}

// Backward fill of unmatched owners over the reversed owners `rv` and instructions `ri`: each nil takes the owner of
// the next matched instruction (`nx`), unless a label or unconditional terminator sits between them or the unmatched
// instruction is a branch (pass glue ending a block, or a branch a pass retargeted, belongs to the code before it), in
// which case it is left nil for xa-be-a64-ev-fill-fwd. `nl`: a label or terminator boundary was passed.
func xaBeA64EvFill(rv any, ri any, nx any, nl any, acc any) any {
	if (rv == nil) {
		return acc
	} else {
		m := alHead(rv)
		op := alHead(alHead(ri))
		termP := member(op, []any{alSym("ret"), alSym("brk"), alSym("b"), alSym("b-far"), alSym("br")})
		o := func() any {
			if (!(m == nil)) {
				return m
			} else if (alTruthy(nl) || alTruthy(termP) || alTruthy(xaBeA64EvBrP(alHead(ri)))) {
				return nil
			} else {
				return nx
			}
		}()
		nl1 := func() any { if (m == nil) { return alOr(nl, func() any { return alOr(alEq(op, alSym("lbl")), func() any { return termP }) }) }; return alEq(op, alSym("lbl")) }()
		return xaBeA64EvFill(
			alTail(rv),
			alTail(ri),
			func() any { if (m == nil) { return nx }; return m }(),
			nl1,
			alCons(o, acc),
		)
	}
}

// True for a branch or return instruction (it ends the code of its owner).
func xaBeA64EvBrP(ins any) any {
	return member(
		alHead(ins),
		[]any{
			alSym("b"),
			alSym("b-far"),
			alSym("bcond"),
			alSym("bcond-far"),
			alSym("cbz"),
			alSym("cbz-far"),
			alSym("cbnz"),
			alSym("cbnz-far"),
			alSym("tbz"),
			alSym("tbz-far"),
			alSym("tbnz"),
			alSym("tbnz-far"),
			alSym("ret"),
			alSym("br"),
		},
	)
}

// Owners `os` of the final instructions `ir` where a cold run that does not begin with a label continues the previous
// owner (`pv`): out-of-line code a pass placed right after its hot block belongs to that block's range, on `acc`.
func xaBeA64EvColdLbl(ir any, os any, pv any, acc any) any {
	if ((ir == nil) || (os == nil)) {
		return reverse(acc)
	} else {
		o := alHead(os)
		cont := alAnd(
			vecp(o),
			func() any {
				return alAnd(
					alAt(o, 2),
					func() any {
						return ((!(alEqual(o, pv))) && (!(alEq(alHead(alHead(ir)), alSym("lbl")))) && vecp(pv))
					},
				)
			},
		)
		o1 := func() any { if alTruthy(cont) { return pv }; return o }()
		return xaBeA64EvColdLbl(alTail(ir), alTail(os), o1, alCons(o1, acc))
	}
}

// True when an unmatched stub body starting at `ir`/`os` ends in a call-free `ret` (a shrink-wrap early exit stub).
// local
func xaBeA64EvStubRetP(ir any, os any) any {
	if ((ir == nil) || (os == nil) || (!(alHead(os) == nil))) {
		return nil
	} else if alEq(alHead(alHead(ir)), alSym("lbl")) {
		return nil
	} else if alTruthy(member(alHead(alHead(ir)), []any{alSym("bl"), alSym("blr")})) {
		return nil
	} else if alEq(alHead(alHead(ir)), alSym("ret")) {
		return true
	} else if alTruthy(member(alHead(alHead(ir)), []any{alSym("brk"), alSym("b"), alSym("b-far"), alSym("br")})) {
		return nil
	} else {
		return xaBeA64EvStubRetP(alTail(ir), alTail(os))
	}
}

// Owners `os` of the final instructions `ir` where code a pass rebuilt in the cold tail (an unmatched label after the
// cold tail began, up to the next matched instruction) is the cold range of the hot owner of the branch targeting its
// label (`bo`, xa-be-a64-ev-br-owners), else a stub of the prologue's cold owner `(vec -1 -1 t)` (such as the
// shrink-wrap exit stubs); `cold-p`: the cold tail began, `stub`: the current stub owner, on `acc`.
func xaBeA64EvStubs(ir any, os any, coldP any, stub any, acc any, bo any) any {
	if ((ir == nil) || (os == nil)) {
		return reverse(acc)
	} else {
		o := alHead(os)
		lblP := alEq(alHead(alHead(ir)), alSym("lbl"))
		c1 := alOr(coldP, func() any { return alAnd(vecp(o), func() any { return alAt(o, 2) }) })
		bw := func() any { if alTruthy(lblP) { return alGet(bo, nth(1, alHead(ir))) }; return nil }()
		s1 := func() any {
			if (!(o == nil)) {
				return nil
			} else if (alTruthy(c1) && alTruthy(lblP)) {
				if (vecp(bw) &&
					(!(alTruthy(alAt(bw, 2)))) &&
					(alAt(bw, 0) >= 0) &&
					(!(alTruthy(xaBeA64EvStubRetP(alTail(ir), alTail(os)))))) {
					return []any{alAt(bw, 0), alAt(bw, 1), true}
				} else {
					return []any{-1, -1, true}
				}
			} else {
				return stub
			}
		}()
		return xaBeA64EvStubs(
			alTail(ir),
			alTail(os),
			c1,
			s1,
			alCons(func() any { if (vecp(s1) && (o == nil)) { return s1 }; return o }(), acc),
			bo,
		)
	}
}

// Map `label -> owner` of the first branch with an AIR owner targeting each label of the final instructions `ir`.
func xaBeA64EvBrOwners(ir any, os any, m any) any {
	if ((ir == nil) || (os == nil)) {
		return m
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		tg := func() any {
			if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
				return nth(1, ins)
			} else if (alEq(op, alSym("bcond")) ||
				alEq(op, alSym("bcond-far")) ||
				alEq(op, alSym("cbz")) ||
				alEq(op, alSym("cbnz")) ||
				alEq(op, alSym("cbz-far")) ||
				alEq(op, alSym("cbnz-far"))) {
				return nth(2, ins)
			} else if (alEq(op, alSym("tbz")) ||
				alEq(op, alSym("tbnz")) ||
				alEq(op, alSym("tbz-far")) ||
				alEq(op, alSym("tbnz-far"))) {
				return nth(3, ins)
			} else {
				return nil
			}
		}()
		return xaBeA64EvBrOwners(
			alTail(ir),
			alTail(os),
			func() any { if ((!(tg == nil)) && vecp(alHead(os)) && (alGet(m, tg) == nil)) { return alPut(m, tg, alHead(os)) }; return m }(),
		)
	}
}

// Owner vector `ov` with every machine call that no AIR call of its owner matches moved to the nearest earlier AIR call
// of the same block it matches, or (when a stray block stole the run after a previous block's label) to the nearest
// matching AIR call at or after the immediately preceding run's owner, from index `j`.
func xaBeA64EvCallOwn(v any, ov any, afn any, fnLblMap any, j any, n any) any {
	if (j >= n) {
		return ov
	} else {
		m := alAt(v, j)
		o := alAt(ov, j)
		ok := alOr(
			(!(alEq(alHead(m), alSym("bl")) || alEq(alHead(m), alSym("blr")))),
			func() any {
				return alOr(
					(!vecp(o)),
					func() any {
						return alOr(
							alAt(o, 2),
							func() any {
								return alOr(
									(alAt(o, 0) < 0),
									func() any {
										return xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1)), m, nil, fnLblMap)
									},
								)
							},
						)
					},
				)
			},
		)
		i2 := func() any { if alTruthy(ok) { return -1 }; return xaBeA64EvPrevCall(afn, alAt(o, 0), alWrap((alAt(o, 1) - 1)), m, fnLblMap) }()
		rs := func() any { if (i2 >= 0) { return xaBeA64EvRunStart(ov, j, o) }; return -1 }()
		i2Ok := alAnd(
			(i2 >= 0),
			func() any {
				return alOr(
					(rs <= 0),
					func() any {
						return func() any {
							po := alAt(ov, alWrap((rs - 1)))
							return (!(vecp(po) && (!(alTruthy(alAt(po, 2)))) && (alAt(po, 0) == alAt(o, 0)) && (alAt(po, 1) > i2)))
						}()
					},
				)
			},
		)
		pb := func() any { if (alTruthy(ok) || alTruthy(i2Ok)) { return nil }; return xaBeA64EvPrevBlkCall(ov, j, o, afn, m, fnLblMap) }()
		ov1 := func() any {
			if alTruthy(ok) {
				return ov
			} else if alTruthy(i2Ok) {
				return xaBeA64EvReown(ov, j, o, []any{alAt(o, 0), i2, nil})
			} else if pairp(pb) {
				return xaBeA64EvReownStubs(
					v,
					xaBeA64EvReownRange(ov, alHead(pb), j, alTail(pb)),
					alHead(pb),
					j,
					alTail(pb),
					n,
				)
			} else {
				return ov
			}
		}()
		return xaBeA64EvCallOwn(v, ov1, afn, fnLblMap, alWrap((j + 1)), n)
	}
}

// If the run of `o` containing user or `rt_b_*` call `m` at `j` follows (within up to 2 preceding hot runs) a hot owner
// `po` whose block has a matching AIR call at or after `(at po 1)`, return `(rs2 . (vec bid idx nil))` so re-owning
// `[rs2 .. j]` keeps the block contiguous; else nil.
func xaBeA64EvPrevBlkCall(ov any, j any, o any, afn any, m any, fnLblMap any) any {
	if (alEq(alHead(m), alSym("bl")) &&
		stringp(nth(1, m)) &&
		((!(alTruthy(stringEqAt(nth(1, m), 0, "rt_")))) || alTruthy(stringEqAt(nth(1, m), 0, "rt_b_")))) {
		return xaBeA64EvPrevBlkCallK(ov, xaBeA64EvRunStart(ov, j, o), afn, m, fnLblMap, 3)
	} else {
		return nil
	}
}

// Walk back up to `k` preceding runs from `rs` looking for a hot owner whose block has a matching AIR call.
func xaBeA64EvPrevBlkCallK(ov any, rs any, afn any, m any, fnLblMap any, k any) any {
	if ((rs <= 0) || (k <= 0)) {
		return nil
	} else {
		po := alAt(ov, alWrap((rs - 1)))
		if (vecp(po) && (!(alTruthy(alAt(po, 2)))) && (!alTruthy(xaBeA64EvDupP(po))) && (alAt(po, 0) >= 0)) {
			i3 := xaBeA64EvNextCall(afn, alAt(po, 0), alAt(po, 1), m, fnLblMap)
			if (i3 >= 0) {
				return alCons(rs, []any{alAt(po, 0), i3, nil})
			} else {
				return xaBeA64EvPrevBlkCallK(
					ov,
					xaBeA64EvRunStart(ov, alWrap((rs - 1)), po),
					afn,
					m,
					fnLblMap,
					alWrap((k - 1)),
				)
			}
		} else {
			return nil
		}
	}
}

// `ov` with owner `nw` on every index in `[lo, hi]`.
func xaBeA64EvReownRange(ov any, lo any, hi any, nw any) any {
	if (lo > hi) {
		return ov
	} else {
		return xaBeA64EvReownRange(alPut(ov, lo, nw), alWrap((lo + 1)), hi, nw)
	}
}

// After re-owning v[lo, hi] to hot owner `nw`, re-own any cold trap stub whose entry label is targeted by a branch in
// v[lo, hi] to `(vec (at nw 0) (at nw 1) t)` so the stub remains owned by its entering hot range.
func xaBeA64EvReownStubs(v any, ov any, lo any, hi any, nw any, n any) any {
	if (lo > hi) {
		return ov
	} else {
		tg := xaBeA64EvBrTgt(alAt(v, lo))
		return xaBeA64EvReownStubs(
			v,
			func() any { if (tg == nil) { return ov }; return xaBeA64EvReownStubLbl(v, ov, tg, []any{alAt(nw, 0), alAt(nw, 1), true}, 0, n) }(),
			alWrap((lo + 1)),
			hi,
			nw,
			n,
		)
	}
}

// If `(lbl tg)` at index `i` starts a cold run in `ov`, re-own that cold run to `cnw`.
func xaBeA64EvReownStubLbl(v any, ov any, tg any, cnw any, i any, n any) any {
	if (i >= n) {
		return ov
	} else if (alEq(alHead(alAt(v, i)), alSym("lbl")) && alEqual(nth(1, alAt(v, i)), tg)) {
		o := alAt(ov, i)
		if (vecp(o) && alTruthy(alAt(o, 2))) {
			return xaBeA64EvReownRange(ov, i, alWrap((xaBeA64EvSameRun(ov, i, n, o) - 1)), cnw)
		} else {
			return ov
		}
	} else {
		return xaBeA64EvReownStubLbl(v, ov, tg, cnw, alWrap((i + 1)), n)
	}
}

// First index of the contiguous run of owner `o` ending at or after `j`.
func xaBeA64EvRunStart(ov any, j any, o any) any {
	if ((j <= 0) || (!(alEqual(alAt(ov, alWrap((j - 1))), o)))) {
		return j
	} else {
		return xaBeA64EvRunStart(ov, alWrap((j - 1)), o)
	}
}

// Index of the first AIR call at or after `i` in block `bid` matching machine call `m`, or -1.
func xaBeA64EvNextCall(afn any, bid any, i any, m any, fnLblMap any) any {
	ni := xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), bid)))
	if (i >= ni) {
		return -1
	} else if alTruthy(xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, bid, i), m, nil, fnLblMap)) {
		return i
	} else {
		return xaBeA64EvNextCall(afn, bid, alWrap((i + 1)), m, fnLblMap)
	}
}

// Index of the nearest AIR call at or before `i` in block `bid` matching machine call `m`, or -1.
func xaBeA64EvPrevCall(afn any, bid any, i any, m any, fnLblMap any) any {
	if (i < 0) {
		return -1
	} else if alTruthy(xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, bid, i), m, nil, fnLblMap)) {
		return i
	} else {
		return xaBeA64EvPrevCall(afn, bid, alWrap((i - 1)), m, fnLblMap)
	}
}

// `ov` with owner `nw` on index `j` and on every earlier index of the same run (owner `o`).
func xaBeA64EvReown(ov any, j any, o any, nw any) any {
	if ((j < 0) || (!(alEqual(alAt(ov, j), o)))) {
		return ov
	} else {
		return xaBeA64EvReown(alPut(ov, j, nw), alWrap((j - 1)), o, nw)
	}
}

// Map `block label -> bid` of the blocks of the emitted order `ord` (labels `lm`, xa-be-a64-block-label).
func xaBeA64EvBlkLbls(lm any, ord any, m any) any {
	if (ord == nil) {
		return m
	} else {
		return xaBeA64EvBlkLbls(lm, alTail(ord), alPut(m, xaBeA64BlockLabel(lm, alHead(ord)), alHead(ord)))
	}
}

// Owners `os` of the final instructions `ir` with every block label forced to the first instruction of its AIR block
// (a pass may rebuild a label object, but its name keeps the block), on `acc`.
func xaBeA64EvForceLbls(ir any, os any, blM any, acc any) any {
	if ((ir == nil) || (os == nil)) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		bid := func() any { if alEq(alHead(ins), alSym("lbl")) { return alGet(blM, nth(1, ins)) }; return nil }()
		return xaBeA64EvForceLbls(
			alTail(ir),
			alTail(os),
			blM,
			alCons(func() any { if (bid == nil) { return alHead(os) }; return []any{bid, 0, nil} }(), acc),
		)
	}
}

// Owners `os` with every prologue owner after the first AIR owner cleared (prologue code a pass moved into a block, such
// as a cold-call bridge frame, belongs to the code it now precedes), on `acc` (`seen`: an AIR owner was passed).
func xaBeA64EvLatePro(os any, seen any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else {
		o := alHead(os)
		return xaBeA64EvLatePro(
			alTail(os),
			alOr(seen, func() any { return vecp(o) }),
			alCons(func() any { if (alTruthy(seen) && alEq(o, alSym("pro"))) { return nil }; return o }(), acc),
		)
	}
}

// Forward fill of the owners xa-be-a64-ev-fill left nil with the previous owner (`pv`), on `acc`.
func xaBeA64EvFillFwd(os any, pv any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else {
		o := func() any { if (alHead(os) == nil) { return pv }; return alHead(os) }()
		return xaBeA64EvFillFwd(alTail(os), o, alCons(o, acc))
	}
}

// Forward repair of the owners `os` so each block's hot ranges come in instruction order and form one group (cold
// ranges may sit between them or between blocks, one per owner): a prologue owner after the body began, an earlier
// instruction of the current hot block (`hc`), an owner of a closed block or cold owner takes the current owner `cur`
// (`closed`: closed block ids and cold owner keys), on `acc`.
func xaBeA64EvMono(os any, pos any, cur any, hc any, closed any, acc any) any {
	if (os == nil) {
		return reverse(acc)
	} else if alTruthy(xaBeA64EvDupP(alHead(os))) {
		return xaBeA64EvMono(
			alTail(os),
			pos,
			func() any { if vecp(cur) { return []any{-1, -1, nil, 0} }; return cur }(),
			hc,
			func() any { if (vecp(cur) && alTruthy(alAt(cur, 2))) { return alPut(closed, xaBeA64EvKey(cur, pos), true) }; return closed }(),
			alCons(alHead(os), acc),
		)
	} else {
		o := alHead(os)
		ok := func() any {
			if (!vecp(o)) {
				return (!vecp(cur))
			} else if alTruthy(alAt(o, 2)) {
				return ((alAt(o, 0) < 0) || alEqual(o, cur) || (!(alHas(closed, xaBeA64EvKey(o, pos)))))
			} else if (vecp(cur) && alTruthy(alAt(cur, 2))) {
				return nil
			} else if (!vecp(hc)) {
				return (!(alHas(closed, alAt(o, 0))))
			} else if (alAt(o, 0) == alAt(hc, 0)) {
				if alEqual(cur, hc) {
					return (alAt(o, 1) >= alAt(hc, 1))
				} else {
					return (alAt(o, 1) > alAt(hc, 1))
				}
			} else {
				return (!(alHas(closed, alAt(o, 0))))
			}
		}()
		o1 := func() any { if alTruthy(ok) { return o }; return cur }()
		c1 := func() any { if (alTruthy(ok) && vecp(cur) && alTruthy(alAt(cur, 2)) && (!(alEqual(o, cur)))) { return alPut(closed, xaBeA64EvKey(cur, pos), true) }; return closed }()
		c2 := func() any {
			if (alTruthy(ok) &&
				vecp(o) &&
				(!(alTruthy(alAt(o, 2)))) &&
				vecp(hc) &&
				(!(alAt(o, 0) == alAt(hc, 0)))) {
				return alPut(c1, alAt(hc, 0), true)
			} else {
				return c1
			}
		}()
		return xaBeA64EvMono(
			alTail(os),
			pos,
			o1,
			func() any { if (alTruthy(ok) && vecp(o) && (!(alTruthy(alAt(o, 2))))) { return o }; return hc }(),
			c2,
			alCons(o1, acc),
		)
	}
}

// True for a duplicate owner `(vec bid idx nil K)` (copy `K` of a hot instruction's code, xa-be-a64-ev-mark-dups).
func xaBeA64EvDupP(o any) any {
	return (vecp(o) && (alLen(o) == 4))
}

// Owners `os` of the final instructions `ir` with the code a pass copied marked as duplicates: the runs of each hot AIR
// position (maximal stretches of its instructions with no other position's code between, labels aside) are found
// (xa-be-a64-ev-pos-runs); the main run is the one holding a call, else the one best placed among its block's
// neighbours (xa-be-a64-ev-run-score), else the first; every other run without a call becomes copy `K` (`(vec bid
// idx nil K)`, K counting from 1 in machine order).
func xaBeA64EvMarkDups(ir any, os any) any {
	ov := xaAirListToVec(os)
	iv := xaAirListToVec(ir)
	pp := xaBeA64EvSwPush(iv)
	rs := xaBeA64EvPosRuns(iv, ov, 0, alLen(ov), nil, -1, map[any]any{})
	mains := alMapFold(func(m any, k any, runs any) any {
		return alPut(m, k, xaBeA64EvMainRun(iv, ov, xaBeA64EvAfterRuns(runs, pp, runs)))
	}, map[any]any{}, rs)
	return xaBeA64EvDupApply(iv, ov, 0, alLen(ov), rs, mains, map[any]any{}, nil, pp)
}

// Index of the frame push of a shrink-wrapped prefix (the first `stp x29, x30, [sp, #-16]!` past the entry stack check
// that no label precedes: the prefix falls into it), or -1 (a push at the entry, or only trap-stub pushes).
func xaBeA64EvSwPush(iv any) any {
	p := xaBeA64EvPushAt(iv, 0, alLen(iv))
	if alTruthy(xaBeA64EvSwJoinP(iv, p, alLen(iv))) {
		return p
	} else {
		return -1
	}
}

// True when a call, trap or return comes in v[j, n) before any label or branch (the push opens a trap stub or an
// out-of-line call frame, no shrink-wrapped body).
func xaBeA64EvStubAfterP(iv any, j any, n any) any {
	if (j >= n) {
		return true
	} else if alTruthy(member(alHead(alAt(iv, j)), []any{alSym("bl"), alSym("blr"), alSym("brk"), alSym("ret")})) {
		return true
	} else if (alEq(alHead(alAt(iv, j)), alSym("lbl")) || alTruthy(xaBeA64EvBrP(alAt(iv, j)))) {
		return nil
	} else {
		return xaBeA64EvStubAfterP(iv, alWrap((j + 1)), n)
	}
}

// The runs of `runs` starting after the shrink-wrap push `pp` (the loop or body copy is the main one), else `dflt`.
func xaBeA64EvAfterRuns(runs any, pp any, dflt any) any {
	a := xaBeA64EvRunsAfter(runs, pp, nil)
	if ((pp < 0) || (a == nil)) {
		return dflt
	} else {
		return a
	}
}

// The runs of `runs` starting after `pp`, on `acc` (in order).
func xaBeA64EvRunsAfter(runs any, pp any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alHead(alHead(runs)) > pp) {
		return xaBeA64EvRunsAfter(alTail(runs), pp, alCons(alHead(runs), acc))
	} else {
		return xaBeA64EvRunsAfter(alTail(runs), pp, acc)
	}
}

// Hot AIR position key `(bid . idx)` of owner `o`, or nil.
func xaBeA64EvPosKey(o any) any {
	if (vecp(o) && (alLen(o) == 3) && (!(alTruthy(alAt(o, 2)))) && (alAt(o, 0) >= 0)) {
		return alCons(alAt(o, 0), alAt(o, 1))
	} else {
		return nil
	}
}

// Map `key -> ((start . end) ...)` (machine order) of the runs of every hot position over ov[j, n) (`cur` the open
// run's key, `s` its start).
func xaBeA64EvPosRuns(iv any, ov any, j any, n any, cur any, s any, m any) any {
	if (j >= n) {
		return xaBeA64EvRunClose(m, cur, s, n)
	} else {
		k := func() any { if alEq(alHead(alAt(iv, j)), alSym("lbl")) { return alSym("skip") }; return xaBeA64EvPosKey(alAt(ov, j)) }()
		if alEq(k, alSym("skip")) {
			return xaBeA64EvPosRuns(iv, ov, alWrap((j + 1)), n, cur, s, m)
		} else if alEqual(k, cur) {
			return xaBeA64EvPosRuns(iv, ov, alWrap((j + 1)), n, cur, s, m)
		} else {
			return xaBeA64EvPosRuns(iv, ov, alWrap((j + 1)), n, k, j, xaBeA64EvRunClose(m, cur, s, j))
		}
	}
}

// `m` with the run `(s . e)` of key `k` appended (no run when `k` is nil).
func xaBeA64EvRunClose(m any, k any, s any, e any) any {
	if ((k == nil) || (s < 0)) {
		return m
	} else {
		return alPut(m, k, append(func() any { if alHas(m, k) { return alGet(m, k) }; return nil }(), []any{alCons(s, e)}))
	}
}

// Main run of a position among its runs `runs`: the first holding a call, else the first of the highest
// xa-be-a64-ev-run-score.
func xaBeA64EvMainRun(iv any, ov any, runs any) any {
	c := xaBeA64EvCallRun(iv, runs)
	if pairp(c) {
		return c
	} else {
		return xaBeA64EvBestRun(iv, ov, runs, nil, -1)
	}
}

// First run of `runs` holding a call, or nil.
func xaBeA64EvCallRun(iv any, runs any) any {
	if (runs == nil) {
		return nil
	} else if alTruthy(xaBeA64EvHasCallP(iv, alHead(alHead(runs)), alTail(alHead(runs)))) {
		return alHead(runs)
	} else {
		return xaBeA64EvCallRun(iv, alTail(runs))
	}
}

// First run of the highest score in `runs` (best `b` of score `bs` so far).
func xaBeA64EvBestRun(iv any, ov any, runs any, b any, bs any) any {
	if (runs == nil) {
		return b
	} else {
		sc := xaBeA64EvRunScore(iv, ov, alHead(runs))
		if (sc > bs) {
			return xaBeA64EvBestRun(iv, ov, alTail(runs), alHead(runs), sc)
		} else {
			return xaBeA64EvBestRun(iv, ov, alTail(runs), b, bs)
		}
	}
}

// Placement score of the run `r` = `(s . e)` of position `(bid, idx)`: one for the owned instruction before it (labels
// aside) of the same block at a position not after it, one for the one after it of the same block at a position not
// before it.
func xaBeA64EvRunScore(iv any, ov any, r any) any {
	o := alAt(ov, alHead(r))
	p := xaBeA64EvPrevOwned(iv, ov, alWrap((alHead(r) - 1)))
	x := xaBeA64EvNextOwned(iv, ov, alTail(r), alLen(ov))
	return alWrap((func() any { if (vecp(p) && (alAt(p, 0) == alAt(o, 0)) && (alAt(p, 1) <= alAt(o, 1))) { return 1 }; return 0 }() + func() any { if (vecp(x) && (alAt(x, 0) == alAt(o, 0)) && (alAt(x, 1) >= alAt(o, 1))) { return 1 }; return 0 }()))
}

// Owner of the last hot-owned non-label instruction of ov[0, j], or nil.
func xaBeA64EvPrevOwned(iv any, ov any, j any) any {
	if (j < 0) {
		return nil
	} else if ((!(alEq(alHead(alAt(iv, j)), alSym("lbl")))) && pairp(xaBeA64EvPosKey(alAt(ov, j)))) {
		return alAt(ov, j)
	} else {
		return xaBeA64EvPrevOwned(iv, ov, alWrap((j - 1)))
	}
}

// Owner of the first hot-owned non-label instruction of ov[j, n), or nil.
func xaBeA64EvNextOwned(iv any, ov any, j any, n any) any {
	if (j >= n) {
		return nil
	} else if ((!(alEq(alHead(alAt(iv, j)), alSym("lbl")))) && pairp(xaBeA64EvPosKey(alAt(ov, j)))) {
		return alAt(ov, j)
	} else {
		return xaBeA64EvNextOwned(iv, ov, alWrap((j + 1)), n)
	}
}

// Owners ov[j, n) on `acc` reversed with every run of a position other than its main one (`mains`) and without a call
// marked as copy `K` (`kd`: copies so far per position; a label inside a run keeps its owner); the copy of body code a
// shrink-wrapped prefix runs before the frame push at `pp` is a duplicate whatever precedes it.
func xaBeA64EvDupApply(iv any, ov any, j any, n any, rs any, mains any, kd any, acc any, pp any) any {
	if (j >= n) {
		return reverse(acc)
	} else {
		o := alAt(ov, j)
		k := xaBeA64EvPosKey(o)
		r := func() any { if (k == nil) { return nil }; return xaBeA64EvRunOfIdx(alGet(rs, k), j) }()
		pre := ((pp >= 0) && pairp(r) && (alHead(r) < pp))
		cand := alAnd(
			pairp(r),
			func() any {
				return alAnd(
					(!(alEqual(r, alGet(mains, k)))),
					func() any {
						return alAnd(
							(!(alEq(alHead(alAt(iv, j)), alSym("lbl")))),
							func() any {
								return alAnd(
									alOr(
										pre,
										func() any {
											return (!(alTruthy(xaBeA64EvProBeforeP(iv, ov, alWrap((alHead(r) - 1))))))
										},
									),
									func() any {
										return alAnd(
											(!(alTruthy(xaBeA64EvHasCallP(iv, alHead(r), alTail(r))))),
											func() any {
												return xaBeA64EvCopyLikeP(iv, alHead(r), alTail(r), alGet(mains, k))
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
		pz := func() any { if alTruthy(cand) { return xaBeA64EvPrevOwned(iv, ov, alWrap((alHead(r) - 1))) }; return nil }()
		nz := func() any { if alTruthy(cand) { return xaBeA64EvNextOwned(iv, ov, alTail(r), n) }; return nil }()
		lo := func() any {
			if (alTruthy(cand) &&
				(alHead(r) > 0) &&
				alEq(alHead(alAt(iv, alWrap((alHead(r) - 1)))), alSym("lbl"))) {
				return alAt(ov, alWrap((alHead(r) - 1)))
			} else {
				return nil
			}
		}()
		lb := alAnd(
			cand,
			func() any {
				return (vecp(lo) && vecp(nz) && (alAt(lo, 0) == alAt(nz, 0)) && (!alTruthy(xaBeA64EvDupP(nz))))
			},
		)
		stray := alAnd(
			(!alTruthy(pre)),
			func() any {
				return alOr(lb, func() any { return alAnd(cand, func() any { return (vecp(pz) && alEqual(pz, nz)) }) })
			},
		)
		dup := alAnd(cand, func() any { return (!alTruthy(stray)) })
		firstP := alAnd(dup, func() any { return (j == xaBeA64EvRunFirst(iv, alHead(r))) })
		kk := func() any { if alTruthy(dup) { return func() any { if alTruthy(firstP) { return alWrap((func() any { if alHas(kd, k) { return alGet(kd, k) }; return 0 }() + 1)) }; return alGet(kd, k) }() }; return 0 }()
		return xaBeA64EvDupApply(
			iv,
			ov,
			alWrap((j + 1)),
			n,
			rs,
			mains,
			func() any { if alTruthy(firstP) { return alPut(kd, k, kk) }; return kd }(),
			alCons(func() any {
				if alTruthy(dup) {
					return []any{alAt(o, 0), alAt(o, 1), nil, kk}
				} else if alTruthy(stray) {
					if alTruthy(lb) {
						return lo
					} else {
						return pz
					}
				} else {
					return o
				}
			}(), acc),
			pp,
		)
	}
}

// True when the opcodes of v[s, e) but labels, branches and register moves are, in order, those the main run `m` =
// `(ms . me)` starts with, and some computation is copied when the run branches (the shape alien-ir-verify demands of a
// duplicate range: a copy of the start of its position's code; frame pushes or glue a pass attached are no copy).
func xaBeA64EvCopyLikeP(iv any, s any, e any, m any) any {
	d := xaBeA64EvOpsOf(iv, s, e, nil)
	return alAnd(
		pairp(m),
		func() any {
			return alAnd(
				xaBeA64EvOpsPrefixP(reverse(d), reverse(xaBeA64EvOpsOf(iv, alHead(m), alTail(m), nil))),
				func() any {
					return (pairp(d) || (!(alTruthy(xaBeA64EvBrInP(iv, s, e)))))
				},
			)
		},
	)
}

// Opcodes of v[s, e) but labels, branches and register moves, reversed on `acc`.
func xaBeA64EvOpsOf(iv any, s any, e any, acc any) any {
	if (s >= e) {
		return acc
	} else if (alTruthy(member(alHead(alAt(iv, s)), []any{alSym("lbl"), alSym("mov-rr"), alSym("fmov-dd")})) ||
		alTruthy(xaBeA64EvBrP(alAt(iv, s)))) {
		return xaBeA64EvOpsOf(iv, alWrap((s + 1)), e, acc)
	} else {
		return xaBeA64EvOpsOf(iv, alWrap((s + 1)), e, alCons(alHead(alAt(iv, s)), acc))
	}
}

// True when list `a` is a prefix of list `b`.
func xaBeA64EvOpsPrefixP(a any, b any) any {
	if (a == nil) {
		return true
	} else if (b == nil) {
		return nil
	} else if alEq(alHead(a), alHead(b)) {
		return xaBeA64EvOpsPrefixP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// True when v[s, e) holds a branch.
func xaBeA64EvBrInP(iv any, s any, e any) any {
	if (s >= e) {
		return nil
	} else if alTruthy(xaBeA64EvBrP(alAt(iv, s))) {
		return true
	} else {
		return xaBeA64EvBrInP(iv, alWrap((s + 1)), e)
	}
}

// First index of iv[s, e) with opcode `op`, or -1.
func xaBeA64OwnOpIn(iv any, op any, s any, e any) any {
	if (s >= e) {
		return -1
	} else if alEq(alHead(alAt(iv, s)), op) {
		return s
	} else {
		return xaBeA64OwnOpIn(iv, op, alWrap((s + 1)), e)
	}
}

// Owners `ds` (marked by xa-be-a64-ev-mark-dups) with each duplicate extended over the unowned branches right after
// it (`ms`: the owners before marking; no label between: the branches a pass appended to its copy), on `acc` (`pd`: the
// duplicate the open copy continues).
func xaBeA64EvDupExt(ir any, ds any, ms any, pd any, acc any) any {
	if ((ir == nil) || (ds == nil)) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		ext := alAnd(
			(d == nil),
			func() any {
				return alAnd(
					(alHead(ms) == nil),
					func() any {
						return alAnd(vecp(pd), func() any { return xaBeA64EvBrP(alHead(ir)) })
					},
				)
			},
		)
		o := func() any { if alTruthy(ext) { return pd }; return d }()
		return xaBeA64EvDupExt(
			alTail(ir),
			alTail(ds),
			alTail(ms),
			func() any {
				if alTruthy(xaBeA64EvDupP(d)) {
					return d
				} else if alTruthy(ext) {
					return pd
				} else {
					return nil
				}
			}(),
			alCons(o, acc),
		)
	}
}

// The final owners (a list): the baseline tiling `bv` (filled and made monotone without duplicates) with each
// duplicate run of `dv` laid over it where it does not split one position's range of `bv` (the owner of `bv` right
// before it and the next owner after it, labels aside, differ: the copy sits between two positions' code, not inside
// one), from index `j`.
func xaBeA64EvDupOverlay(iv any, bv any, dv any, j any, n any, acc any, pp any) any {
	if (j >= n) {
		return xaAirListToVec(reverse(acc))
	} else if (!(alTruthy(xaBeA64EvDupP(alAt(dv, j))))) {
		return xaBeA64EvDupOverlay(iv, bv, dv, alWrap((j + 1)), n, alCons(alAt(bv, j), acc), pp)
	} else {
		e := xaBeA64EvSameRun(dv, j, n, alAt(dv, j))
		b0 := func() any { if (j > 0) { return alAt(bv, alWrap((j - 1))) }; return nil }()
		b1 := func() any { if (e < n) { return alAt(bv, e) }; return nil }()
		d := alAt(dv, j)
		mf := xaBeA64EvOwnerAt(bv, []any{alAt(d, 0), alAt(d, 1), nil}, 0, n)
		ok := alAnd(
			(!(alEqual(b0, b1))),
			func() any {
				return alAnd(
					(mf >= 0),
					func() any {
						return xaBeA64EvCopyLikeP(iv, j, e, alCons(mf, xaBeA64EvSameRun(bv, mf, n, alAt(bv, mf))))
					},
				)
			},
		)
		return xaBeA64EvDupOverlay(
			iv,
			bv,
			dv,
			e,
			n,
			xaBeA64EvPushRange(func() any { if alTruthy(ok) { return dv }; return bv }(), j, e, acc),
			pp,
		)
	}
}

// Final owners `ov` from index `j` with every duplicate run whose code is no copy of the start of its position's main
// range (xa-be-a64-ev-copy-like-p against the final tiling) given to the code before it (`pv`: the last owner that is no
// duplicate), as a vector.
func xaBeA64EvDupCheck(iv any, ov any, j any, n any, acc any) any {
	if (j >= n) {
		return xaAirListToVec(reverse(acc))
	} else if (!(alTruthy(xaBeA64EvDupP(alAt(ov, j))))) {
		return xaBeA64EvDupCheck(iv, ov, alWrap((j + 1)), n, alCons(alAt(ov, j), acc))
	} else if (alAt(alAt(ov, j), 3) == 0) {
		return xaBeA64EvDupCheck(iv, ov, alWrap((j + 1)), n, alCons(alAt(ov, j), acc))
	} else {
		d := alAt(ov, j)
		e := xaBeA64EvSameRun(ov, j, n, d)
		mf := xaBeA64EvOwnerAt(ov, []any{alAt(d, 0), alAt(d, 1), nil}, 0, n)
		ok := alAnd(
			(mf >= 0),
			func() any {
				return xaBeA64EvCopyLikeP(iv, j, e, alCons(mf, xaBeA64EvSameRun(ov, mf, n, alAt(ov, mf))))
			},
		)
		pv := func() any {
			if (acc == nil) {
				return alSym("pro")
			} else if alTruthy(xaBeA64EvDupP(alHead(acc))) {
				return []any{-1, -1, nil, 0}
			} else {
				return alHead(acc)
			}
		}()
		return xaBeA64EvDupCheck(
			iv,
			ov,
			e,
			n,
			func() any { if alTruthy(ok) { return xaBeA64EvPushRange(ov, j, e, acc) }; return xaBeA64EvReps(alWrap((e - j)), pv, acc) }(),
		)
	}
}

// First index of ov[j, n) owned by `o` (`equal`), or -1.
func xaBeA64EvOwnerAt(ov any, o any, j any, n any) any {
	if (j >= n) {
		return -1
	} else if alEqual(alAt(ov, j), o) {
		return j
	} else {
		return xaBeA64EvOwnerAt(ov, o, alWrap((j + 1)), n)
	}
}

// Final owner vector of the instructions `v` (list `ir`) from the pre-fill owners `os` (`pos`: emitted block
// positions): unowned glue filled, the hot tiling made monotone, copied code marked as duplicates
// (xa-be-a64-ev-mark-dups, laid over the tiling by xa-be-a64-ev-dup-overlay). With a shrink-wrapped prefix (frame push
// at `pp`, prologue region to `re`) the prefix, whose code of a position also met in the body is a duplicate, the
// prologue region `(pro)` and the body are bound apart, the prefix and the body each made monotone on its own.
func xaBeA64EvFinalOwners(v any, ir any, os any, pos any) any {
	n := alLen(v)
	mv := xaAirListToVec(os)
	pp := xaBeA64EvSwPush(v)
	re := func() any { if (pp < 0) { return 0 }; return xaBeA64EvRegionEnd(v, mv, pp, n) }()
	os1 := func() any { if (pp < 0) { return os }; return xaBeA64EvPrefixTwins(v, mv, 0, pp, re, n, nil) }()
	f1l := xaBeA64EvFillFwd(xaBeA64EvFill(reverse(os1), reverse(ir), nil, nil, nil), alSym("pro"), nil)
	f1 := xaAirListToVec(f1l)
	dv := xaAirListToVec(xaBeA64EvDupExt(ir, xaBeA64EvMarkDups(ir, os), os, nil, nil))
	bv := xaAirListToVec(
		xaAppendFast(
			xaBeA64EvNils(re, nil),
			xaBeA64EvColdLbl(
				xaBeA64EvDrop(ir, re),
				xaBeA64EvMono(xaBeA64EvDrop(f1l, re), pos, alSym("pro"), nil, map[any]any{}, nil),
				alSym("pro"),
				nil,
			),
		),
	)
	body := xaBeA64EvDupOverlay(v, bv, dv, re, n, nil, -1)
	ov0 := xaBeA64EvDupCheck(
		v,
		func() any {
			if (pp < 0) {
				return body
			} else {
				return xaAirListToVec(
					xaAppendFast(
						xaBeA64EvMono(
							xaBeA64EvPrefixDups(
								v,
								f1,
								xaAirListToVec(os1),
								0,
								pp,
								xaBeA64EvHotKeys(v, f1, re, n, map[any]any{}),
								xaBeA64EvHotBlks(body, 0, alLen(body), map[any]any{}),
								map[any]any{},
								nil,
							),
							pos,
							alSym("pro"),
							nil,
							map[any]any{},
							nil,
						),
						xaAppendFast(
							xaBeA64EvReps(alWrap((re - pp)), []any{-1, -1, nil, 0}, nil),
							reverse(xaBeA64EvPushRange(body, 0, alLen(body), nil)),
						),
					),
				)
			}
		}(),
		0,
		n,
		nil,
	)
	return xaBeA64EvFixColdOwners(
		v,
		ov0,
		0,
		n,
		xaBeA64EvColdSet(ov0, 0, n, map[any]any{}),
		xaBeA64EvHotBrMap(v, ov0, 0, n, map[any]any{}),
		nil,
	)
}

// Set of `(bid . idx)` keys that currently own a cold range in `ov`.
func xaBeA64EvColdSet(ov any, j any, n any, m any) any {
	if (j >= n) {
		return m
	} else {
		o := alAt(ov, j)
		return xaBeA64EvColdSet(
			ov,
			alWrap((j + 1)),
			n,
			func() any { if (vecp(o) && alTruthy(alAt(o, 2)) && (alAt(o, 0) >= 0)) { return alPut(m, alCons(alAt(o, 0), alAt(o, 1)), true) }; return m }(),
		)
	}
}

// Branch target label of instruction `ins`, or nil.
func xaBeA64EvBrTgt(ins any) any {
	op := alHead(ins)
	if (alEq(op, alSym("b")) || alEq(op, alSym("b-far"))) {
		return nth(1, ins)
	} else if (alEq(op, alSym("bcond")) ||
		alEq(op, alSym("bcond-far")) ||
		alEq(op, alSym("cbz")) ||
		alEq(op, alSym("cbnz")) ||
		alEq(op, alSym("cbz-far")) ||
		alEq(op, alSym("cbnz-far"))) {
		return nth(2, ins)
	} else if (alEq(op, alSym("tbz")) ||
		alEq(op, alSym("tbnz")) ||
		alEq(op, alSym("tbz-far")) ||
		alEq(op, alSym("tbnz-far"))) {
		return nth(3, ins)
	} else {
		return nil
	}
}

// Map `lbl -> list of owners` in `ov` that branch to `lbl` (hot, cold, duplicate, or `pro`), built in one O(N) pass.
func xaBeA64EvHotBrMap(v any, ov any, j any, n any, m any) any {
	if (j >= n) {
		return m
	} else {
		tg := xaBeA64EvBrTgt(alAt(v, j))
		return xaBeA64EvHotBrMap(
			v,
			ov,
			alWrap((j + 1)),
			n,
			func() any { if (tg == nil) { return m }; return alPut(m, tg, alCons(alAt(ov, j), alGet(m, tg))) }(),
		)
	}
}

// True when owner list `os` contains hot AIR owner `(bid, idx)`.
func xaBeA64EvOwnersHasP(os any, bid any, idx any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(func() any {
		o := alHead(os)
		return (vecp(o) &&
			(!(alTruthy(alAt(o, 2)))) &&
			(!alTruthy(xaBeA64EvDupP(o))) &&
			(alAt(o, 0) == bid) &&
			(alAt(o, 1) == idx))
	}()) {
		return true
	} else {
		return xaBeA64EvOwnersHasP(alTail(os), bid, idx)
	}
}

// True when every entrant in `os` belongs to hot or cold `(bid, idx)` (never `pro`, a duplicate, or another AIR owner).
// local
func xaBeA64EvOwnersOnlyP(os any, bid any, idx any) any {
	if (os == nil) {
		return true
	} else if alTruthy(func() any {
		o := alHead(os)
		return (vecp(o) && (!alTruthy(xaBeA64EvDupP(o))) && (alAt(o, 0) == bid) && (alAt(o, 1) == idx))
	}()) {
		return xaBeA64EvOwnersOnlyP(alTail(os), bid, idx)
	} else {
		return nil
	}
}

// First hot AIR owner `(vec bid idx nil)` (`bid >= 0`, not duplicate) in `os`, or nil.
// local
func xaBeA64EvFirstHotOwner(os any) any {
	if (os == nil) {
		return nil
	} else if alTruthy(func() any {
		o := alHead(os)
		return (vecp(o) && (!(alTruthy(alAt(o, 2)))) && (!alTruthy(xaBeA64EvDupP(o))) && (alAt(o, 0) >= 0))
	}()) {
		return alHead(os)
	} else {
		return xaBeA64EvFirstHotOwner(alTail(os))
	}
}

// True when cold range v[j, e) holds no call other than a noreturn trap `bl` immediately followed by `brk`.
// local
func xaBeA64EvStubSafeP(v any, j any, e any) any {
	if (j >= e) {
		return true
	} else if alEq(alHead(alAt(v, j)), alSym("blr")) {
		return nil
	} else if alEq(alHead(alAt(v, j)), alSym("bl")) {
		return alAnd(
			xaBeA64CspEvNoreturnP(nth(1, alAt(v, j))),
			func() any {
				return alAnd(
					(alWrap((j + 1)) < e),
					func() any {
						return alAnd(
							alEq(alHead(alAt(v, alWrap((j + 1)))), alSym("brk")),
							func() any {
								return xaBeA64EvStubSafeP(v, alWrap((j + 1)), e)
							},
						)
					},
				)
			},
		)
	} else {
		return xaBeA64EvStubSafeP(v, alWrap((j + 1)), e)
	}
}

// True when v[j, e) is straight-line (no internal labels, branches, returns, or indirect calls).
// local
func xaBeA64EvStraightP(v any, j any, e any) any {
	if (j >= e) {
		return true
	} else if (alEq(alHead(alAt(v, j)), alSym("lbl")) ||
		alEq(alHead(alAt(v, j)), alSym("blr")) ||
		alTruthy(xaBeA64EvBrP(alAt(v, j)))) {
		return nil
	} else {
		return xaBeA64EvStraightP(v, alWrap((j + 1)), e)
	}
}

// End of a cold sub-run in `ov` starting at `j` with owner `o`, splitting at any `(lbl _)` after `ret`/`brk`/`b`.
// local
func xaBeA64EvColdRunEnd(v any, ov any, k any, lim any, o any) any {
	if ((k >= lim) || (!(alEqual(alAt(ov, k), o)))) {
		return k
	} else if (alEq(alHead(alAt(v, k)), alSym("lbl")) &&
		alTruthy(member(
			alHead(alAt(v, alWrap((k - 1)))),
			[]any{alSym("ret"), alSym("brk"), alSym("b"), alSym("b-far")},
		))) {
		return k
	} else {
		return xaBeA64EvColdRunEnd(v, ov, alWrap((k + 1)), lim, o)
	}
}

// Re-attribute any cold range `[j, e)` in `ov` that fails A-CSP cold-range ownership (its owner no longer branches to
// its entry label, a non-small-trap range is entered from outside its owner, or a call-free `ret` stub was attributed
// to an AIR owner) to the actual entering hot owner or prologue stub `(-1 -1 t)` when stub-safe.
func xaBeA64EvFixColdOwners(v any, ov any, j any, n any, cset any, bmap any, acc any) any {
	if (j >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		o := alAt(ov, j)
		if (!(vecp(o) && alTruthy(alAt(o, 2)) && (alAt(o, 0) >= 0))) {
			return xaBeA64EvFixColdOwners(v, ov, alWrap((j + 1)), n, cset, bmap, alCons(o, acc))
		} else {
			e := xaBeA64EvColdRunEnd(v, ov, alWrap((j + 1)), n, o)
			l0 := alAt(v, j)
			lbl := func() any { if alEq(alHead(l0), alSym("lbl")) { return nth(1, l0) }; return nil }()
			hos := func() any { if (lbl == nil) { return nil }; return alGet(bmap, lbl) }()
			stubOk := xaBeA64EvStubSafeP(v, j, e)
			trapP := alAnd(
				stubOk,
				func() any {
					return ((e > j) && alEq(alHead(alAt(v, alWrap((e - 1)))), alSym("brk")))
				},
			)
			smallTrapP := alAnd(
				trapP,
				func() any {
					return alAnd(
						(alWrap((e - j)) <= 7),
						func() any {
							return xaBeA64EvStraightP(v, alWrap((j + 1)), alWrap((e - 1)))
						},
					)
				},
			)
			retStubP := alAnd(
				stubOk,
				func() any {
					return ((e > j) && alEq(alHead(alAt(v, alWrap((e - 1)))), alSym("ret")))
				},
			)
			ok := alAnd(
				(!alTruthy(retStubP)),
				func() any {
					return alOr(
						(lbl == nil),
						func() any {
							return alAnd(
								xaBeA64EvOwnersHasP(hos, alAt(o, 0), alAt(o, 1)),
								func() any {
									return alOr(smallTrapP, func() any { return xaBeA64EvOwnersOnlyP(hos, alAt(o, 0), alAt(o, 1)) })
								},
							)
						},
					)
				},
			)
			ho := func() any { if (alTruthy(ok) || (hos == nil) || alTruthy(retStubP)) { return nil }; return xaBeA64EvFirstHotOwner(hos) }()
			hoOk := alAnd(
				vecp(ho),
				func() any {
					return alAnd(
						(!(alHas(cset, alCons(alAt(ho, 0), alAt(ho, 1))))),
						func() any {
							return alOr(smallTrapP, func() any { return xaBeA64EvOwnersOnlyP(hos, alAt(ho, 0), alAt(ho, 1)) })
						},
					)
				},
			)
			no := func() any {
				if alTruthy(ok) {
					return o
				} else if alTruthy(hoOk) {
					return []any{alAt(ho, 0), alAt(ho, 1), true}
				} else if (alTruthy(trapP) || alTruthy(retStubP)) {
					return []any{-1, -1, true}
				} else {
					return o
				}
			}()
			cset1 := func() any { if ((!alTruthy(ok)) && vecp(no) && (alAt(no, 0) >= 0)) { return alPut(cset, alCons(alAt(no, 0), alAt(no, 1)), true) }; return cset }()
			return xaBeA64EvFixColdOwners(v, ov, e, n, cset1, bmap, xaBeA64EvReps(alWrap((e - j)), no, acc))
		}
	}
}

// Pre-fill owners `mv` (a vector, as a list) with every unowned instruction of the shrink-wrapped prefix v[0, pp) but
// labels, register moves and branches owned like its structural twin in the body v[re, n)
// (xa-be-a64-ev-twin-p; the first one from the cursor `c` on, else from the body start): the renamed copy of the body
// code a pass hoisted before the frame push.
func xaBeA64EvPrefixTwins(v any, mv any, j any, pp any, re any, n any, acc any) any {
	return xaBeA64EvTwinsLoop(v, mv, j, pp, re, n, re, acc)
}

// Loop of xa-be-a64-ev-prefix-twins from index `j` (body cursor `c`).
func xaBeA64EvTwinsLoop(v any, mv any, j any, pp any, re any, n any, c any, acc any) any {
	if (j >= alLen(mv)) {
		return reverse(acc)
	} else if ((j >= pp) ||
		(!(alAt(mv, j) == nil)) ||
		alTruthy(member(alHead(alAt(v, j)), []any{alSym("lbl"), alSym("mov-rr"), alSym("fmov-dd")})) ||
		alTruthy(xaBeA64EvBrP(alAt(v, j)))) {
		return xaBeA64EvTwinsLoop(v, mv, alWrap((j + 1)), pp, re, n, c, alCons(alAt(mv, j), acc))
	} else {
		q0 := xaBeA64EvTwinAt(v, mv, alAt(v, j), c, n)
		q := func() any { if (q0 >= 0) { return q0 }; return xaBeA64EvTwinAt(v, mv, alAt(v, j), re, c) }()
		if (q < 0) {
			return xaBeA64EvTwinsLoop(v, mv, alWrap((j + 1)), pp, re, n, c, alCons(nil, acc))
		} else {
			return xaBeA64EvTwinsLoop(v, mv, alWrap((j + 1)), pp, re, n, alWrap((q + 1)), alCons(alAt(mv, q), acc))
		}
	}
}

// Index of the first hot-owned instruction of v[c, e) twin to `ins` (xa-be-a64-ev-twin-p), or -1.
func xaBeA64EvTwinAt(v any, mv any, ins any, c any, e any) any {
	if (c >= e) {
		return -1
	} else if (pairp(xaBeA64EvPosKey(alAt(mv, c))) && alTruthy(xaBeA64EvTwinP(alAt(v, c), ins))) {
		return c
	} else {
		return xaBeA64EvTwinAt(v, mv, ins, alWrap((c + 1)), e)
	}
}

// True when instructions `a` and `b` have the same opcode and operand count and agree at every operand up to register
// numbers (fixnums 0..30, a renamed copy); a conditional branch's target is not compared (the copy branches to the
// copy's labels).
func xaBeA64EvTwinP(a any, b any) any {
	return alAnd(
		alEq(alHead(a), alHead(b)),
		func() any {
			return alAnd(
				(xaListLen(a) == xaListLen(b)),
				func() any {
					return func() any {
						if alTruthy(xaBeA64EvBrP(a)) {
							return xaBeA64EvTwinOpsP(
								reverse(alTail(reverse(alTail(a)))),
								reverse(alTail(reverse(alTail(b)))),
								true,
							)
						} else {
							return xaBeA64EvTwinOpsP(alTail(a), alTail(b), true)
						}
					}()
				},
			)
		},
	)
}

// Operand loop of xa-be-a64-ev-twin-p (`eq-p`: an operand agreed exactly so far).
func xaBeA64EvTwinOpsP(a any, b any, eqP any) any {
	if ((a == nil) || (b == nil)) {
		return alAnd((a == nil), func() any { return alAnd((b == nil), func() any { return eqP }) })
	} else if alEqual(alHead(a), alHead(b)) {
		return xaBeA64EvTwinOpsP(alTail(a), alTail(b), true)
	} else if (numberp(alHead(a)) &&
		numberp(alHead(b)) &&
		(alHead(a) >= 0) &&
		(alHead(a) < 31) &&
		(alHead(b) >= 0) &&
		(alHead(b) < 31)) {
		return xaBeA64EvTwinOpsP(alTail(a), alTail(b), eqP)
	} else {
		return nil
	}
}

// `xs` without its first `k` elements.
func xaBeA64EvDrop(xs any, k any) any {
	if ((k <= 0) || (xs == nil)) {
		return xs
	} else {
		return xaBeA64EvDrop(alTail(xs), alWrap((k - 1)))
	}
}

// `k` nils on `acc`.
func xaBeA64EvNils(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeA64EvNils(alWrap((k - 1)), alCons(nil, acc))
	}
}

// `k` copies of `x` on `acc`.
func xaBeA64EvReps(k any, x any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeA64EvReps(alWrap((k - 1)), x, alCons(x, acc))
	}
}

// Set of the hot position keys of the owners ov[j, n) of computing instructions (no label, branch or register move:
// the glue a pass attaches to a position is no copy of its code).
func xaBeA64EvHotKeys(iv any, ov any, j any, n any, m any) any {
	if (j >= n) {
		return m
	} else {
		k := func() any {
			if (alTruthy(member(alHead(alAt(iv, j)), []any{alSym("lbl"), alSym("mov-rr"), alSym("fmov-dd")})) ||
				alTruthy(xaBeA64EvBrP(alAt(iv, j)))) {
				return nil
			} else {
				return xaBeA64EvPosKey(alAt(ov, j))
			}
		}()
		return xaBeA64EvHotKeys(
			iv,
			ov,
			alWrap((j + 1)),
			n,
			func() any { if (k == nil) { return m }; return alPut(m, k, true) }(),
		)
	}
}

// Owners ov[j, e) (filled; `tv` before the fill, the body twins found) of a shrink-wrapped prefix, in order: the code
// of a position the body also holds (`ks`) is a duplicate of it when it is that position's twin (or a branch or label
// continuing such a copy), else code of no AIR owner (`(vec -1 -1 nil 0)`, glue a pass made); a position only the prefix
// runs keeps its owner unless it comes back after other code (`kd`: the ones met), then glue of the code before it.
func xaBeA64EvPrefixDups(iv any, ov any, tv any, j any, e any, ks any, bks any, kd any, acc any) any {
	if (j >= e) {
		return reverse(acc)
	} else {
		o := alAt(ov, j)
		k := xaBeA64EvPosKey(o)
		pv := func() any { if pairp(acc) { return alHead(acc) }; return nil }()
		glueP := alOr(
			alEq(alHead(alAt(iv, j)), alSym("lbl")),
			func() any {
				return alOr(
					xaBeA64EvBrP(alAt(iv, j)),
					func() any {
						return member(alHead(alAt(iv, j)), []any{alSym("mov-rr"), alSym("fmov-dd")})
					},
				)
			},
		)
		pvOk := alAnd(
			glueP,
			func() any {
				return (vecp(pv) && (!(alTruthy(xaBeA64EvDupP(pv)) && (alAt(pv, 3) == 0))))
			},
		)
		o1 := func() any {
			if (pairp(k) && alHas(ks, k)) {
				if alEqual(alAt(tv, j), o) {
					return []any{alAt(o, 0), alAt(o, 1), nil, 1}
				} else if alTruthy(pvOk) {
					return pv
				} else {
					return []any{-1, -1, nil, 0}
				}
			} else if (pairp(k) && alHas(bks, alHead(k))) {
				if alTruthy(pvOk) {
					return pv
				} else {
					return []any{-1, -1, nil, 0}
				}
			} else if (vecp(pv) && ((!vecp(o)) || (pairp(k) && alHas(kd, k) && (!(alEqual(o, pv)))))) {
				return pv
			} else {
				return o
			}
		}()
		return xaBeA64EvPrefixDups(
			iv,
			ov,
			tv,
			alWrap((j + 1)),
			e,
			ks,
			bks,
			func() any { if (pairp(k) && alEqual(o1, o)) { return alPut(kd, k, true) }; return kd }(),
			alCons(o1, acc),
		)
	}
}

// End of the prologue region of the shrink-wrapped frame push at `pp` (the push, the stores and register moves after it
// and the jump into the body; a label, call, conditional branch or other AIR-owned instruction of the pre-fill owners
// `mv` ends it).
func xaBeA64EvRegionEnd(iv any, mv any, j any, n any) any {
	ins := func() any { if (j < n) { return alAt(iv, j) }; return nil }()
	if ((ins == nil) ||
		((!(alEqual(ins, []any{alSym("stp-pre"), 29, 30, 31, -2}))) &&
			(!(alEq(alHead(ins), alSym("mov-rr")))) &&
			(alTruthy(member(alHead(ins), []any{alSym("lbl"), alSym("bl"), alSym("blr")})) ||
				pairp(xaBeA64EvPosKey(alAt(mv, j))) ||
				(alTruthy(xaBeA64EvBrP(ins)) && (!(alEq(alHead(ins), alSym("b")))))))) {
		return j
	} else if alEq(alHead(ins), alSym("b")) {
		return alWrap((j + 1))
	} else {
		return xaBeA64EvRegionEnd(iv, mv, alWrap((j + 1)), n)
	}
}

// End of the run of owners equal to `o` in dv[j, n).
func xaBeA64EvSameRun(dv any, j any, n any, o any) any {
	if ((j >= n) || (!(alEqual(alAt(dv, j), o)))) {
		return j
	} else {
		return xaBeA64EvSameRun(dv, alWrap((j + 1)), n, o)
	}
}

// Owner in `bv` of the nearest non-label instruction from `j` stepping by `d` (-1 or 1), or nil past either end.
func xaBeA64EvNonlblOwner(iv any, bv any, j any, d any) any {
	if ((j < 0) || (j >= alLen(bv))) {
		return nil
	} else if alEq(alHead(alAt(iv, j)), alSym("lbl")) {
		return xaBeA64EvNonlblOwner(iv, bv, alWrap((j + d)), d)
	} else {
		return alAt(bv, j)
	}
}

// `acc` with v[s, e) pushed in order.
func xaBeA64EvPushRange(v any, s any, e any, acc any) any {
	if (s >= e) {
		return acc
	} else {
		return xaBeA64EvPushRange(v, alWrap((s + 1)), e, alCons(alAt(v, s), acc))
	}
}

// True when the last instruction of ov[0, j] with an owner (an unowned label skipped) is owned by the prologue (`pro`,
// nil, or its cold code `(-1 ...)`): code a shrink-wrapped prefix reaches stays in the prologue's code.
func xaBeA64EvProBeforeP(iv any, ov any, j any) any {
	if (j < 0) {
		return true
	} else if (alEq(alHead(alAt(iv, j)), alSym("lbl")) &&
		(!(vecp(alAt(ov, j)))) &&
		(!(alEq(alAt(ov, j), alSym("pro"))))) {
		return xaBeA64EvProBeforeP(iv, ov, alWrap((j - 1)))
	} else {
		o := alAt(ov, j)
		return ((!vecp(o)) || (alAt(o, 0) < 0))
	}
}

// The run `(s . e)` of `runs` holding index `j`, or nil.
func xaBeA64EvRunOfIdx(runs any, j any) any {
	if (runs == nil) {
		return nil
	} else if ((j >= alHead(alHead(runs))) && (j < alTail(alHead(runs)))) {
		return alHead(runs)
	} else {
		return xaBeA64EvRunOfIdx(alTail(runs), j)
	}
}

// First non-label index from `s` (the first instruction a run's copy number is counted at).
func xaBeA64EvRunFirst(iv any, s any) any {
	if ((s >= alLen(iv)) || (!(alEq(alHead(alAt(iv, s)), alSym("lbl"))))) {
		return s
	} else {
		return xaBeA64EvRunFirst(iv, alWrap((s + 1)))
	}
}

// Maximal runs `(owner start end)` of equal owner keys `kv` over the owner vector ov[j, n) from the run opened at `s`.
func xaBeA64EvRuns(ov any, kv any, j any, n any, s any, acc any) any {
	if (j >= n) {
		return reverse(func() any { if (s < n) { return alCons([]any{alAt(ov, s), s, n}, acc) }; return acc }())
	} else if (alAt(kv, j) == alAt(kv, s)) {
		return xaBeA64EvRuns(ov, kv, alWrap((j + 1)), n, s, acc)
	} else {
		return xaBeA64EvRuns(ov, kv, alWrap((j + 1)), n, j, alCons([]any{alAt(ov, s), s, j}, acc))
	}
}

// Map `bid -> emitted position` of the block order `ord` from position `i`.
func xaBeA64EvPosMap(ord any, i any, m any) any {
	if (ord == nil) {
		return m
	} else {
		return xaBeA64EvPosMap(alTail(ord), alWrap((i + 1)), alPut(m, alHead(ord), i))
	}
}

// AIR instruction `idx` of block `bid` of `air-fn` (its terminator when `idx` is the instruction count), or nil.
func xaBeA64EvAirIns(airFn any, bid any, idx any) any {
	blks := xaAirFnBlocks(airFn)
	if ((bid < 0) || (bid >= xaAirVNblks(blks))) {
		return nil
	} else {
		blk := xaAirVBlkAt(blks, bid)
		insts := xaAirBlkInsts(blk)
		ni := xaAirVNinsts(insts)
		if (idx < 0) {
			return nil
		} else if (idx < ni) {
			return xaAirVInstAt(insts, idx)
		} else if (idx == ni) {
			return xaAirBlkTerm(blk)
		} else {
			return nil
		}
	}
}

// True when the machine call `m` (in a cold range when `cold-p`) is the call of AIR call instruction `ins`: the callee
// label for `call` / `call.u`, the runtime label for `call.rt`, `blr` (hot) or `bl rt_call_clo` for `call.clo`, and
// any `bl` / `blr` for `call.ext*`.
func xaBeA64EvCallMatchP(ins any, m any, coldP any, fnLblMap any) any {
	op := func() any { if (ins == nil) { return "" }; return xaBeA64OpStr(xaAirInstOp(ins)) }()
	if (alEqual(op, "call") || alEqual(op, "call.u")) {
		return (alEq(alHead(m), alSym("bl")) &&
			(!alTruthy(coldP)) &&
			alEqual(nth(1, m), xaBeA64FnLbl(xaAirVCalleeName(xaAirInstArgs(ins)), fnLblMap)))
	} else if alEqual(op, "call.rt") {
		return (alEq(alHead(m), alSym("bl")) &&
			(!alTruthy(coldP)) &&
			alEqual(nth(1, m), xaAirVCalleeName(xaAirInstArgs(ins))))
	} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		if alEq(alHead(m), alSym("blr")) {
			return (!alTruthy(coldP))
		} else {
			return alEqual(nth(1, m), "rt_call_clo")
		}
	} else if (alEqual(op, "call.ext") || alEqual(op, "call.ext.raw")) {
		return (!alTruthy(coldP))
	} else {
		return nil
	}
}

// MIR flags of AIR instruction `idx` of block `bid` in the MIR function `mfn`, or 0.
func xaBeA64EvMflags(mfn any, bid any, idx any) any {
	blks := xaAirRaMfnBlks(mfn)
	if ((bid < 0) || (bid >= alLen(blks))) {
		return 0
	} else {
		mis := alVecRef(alVecRef(blks, bid), 4)
		if ((idx < 0) || (idx >= alLen(mis))) {
			return 0
		} else {
			return xaAirRaMinstFlags(alVecRef(mis, idx))
		}
	}
}

// Path name of owner `o` for AIR instruction `ins` (`two-p`: a `call.clo` with a cold slow path).
func xaBeA64EvPath(o any, twoP any) any {
	if (alTruthy(xaBeA64EvDupP(o)) && (alAt(o, 3) == 0)) {
		return "(pro)"
	} else if alTruthy(xaBeA64EvDupP(o)) {
		return alCat("(dup ", alCat(alStr(alAt(o, 3)), ")"))
	} else if alTruthy(alAt(o, 2)) {
		if alTruthy(twoP) {
			return "slow"
		} else {
			return "(rt-cold 0)"
		}
	} else if alTruthy(twoP) {
		return "fast"
	} else {
		return "main"
	}
}

// Owner keys (xa-be-a64-ev-key) of the owner vector ov[j, n), on `acc`, as a vector.
func xaBeA64EvKeys(ov any, pos any, j any, n any, acc any) any {
	if (j >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaBeA64EvKeys(ov, pos, alWrap((j + 1)), n, alCons(xaBeA64EvKey(alAt(ov, j), pos), acc))
	}
}

// True when some cold run of `runs` is owned by AIR instruction `(bid, idx)`.
func xaBeA64EvHasColdP(runs any, bid any, idx any) any {
	if (runs == nil) {
		return nil
	} else if alTruthy(func() any {
		o := alHead(alHead(runs))
		return alAnd(
			vecp(o),
			func() any {
				return alAnd(alAt(o, 2), func() any { return ((alAt(o, 0) == bid) && (alAt(o, 1) == idx)) })
			},
		)
	}()) {
		return true
	} else {
		return xaBeA64EvHasColdP(alTail(runs), bid, idx)
	}
}

// True when AIR instruction `(bid, idx)` of `afn` is a `call.clo` lowered with a cold slow path (`runs`).
func xaBeA64EvTwoP(afn any, runs any, bid any, idx any) any {
	ins := xaBeA64EvAirIns(afn, bid, idx)
	return alAnd(
		(!(ins == nil)),
		func() any {
			return alAnd(
				alEqual(xaBeA64OpStr(xaAirInstOp(ins)), "call.clo"),
				func() any {
					return xaBeA64EvHasColdP(runs, bid, idx)
				},
			)
		},
	)
}

// `(blk idx path start end)` text of one range of owner `o`.
func xaBeA64EvRngText(bid any, idx any, path any, s any, e any) any {
	return xaCat5(
		xaCat4(" (", alStr(bid), " ", alStr(idx)),
		" ",
		path,
		" ",
		xaCat4(alStr(s), " ", alStr(e), ")"),
	)
}

// The imap entries `(owner start end)` in final order: every run, with an empty hot range (owner `(vec bid idx nil)`) at
// its block's next code position for each AIR position without code (`cb`/`ni`: the open hot block and its next
// position; `seen`: blocks opened), every block without code at the end `n`. The prologue region's runs are dropped.
func xaBeA64EvSeq(runs any, afn any, n any, cb any, ni any, seen any, acc any) any {
	if (runs == nil) {
		return xaBeA64EvSeqRest(afn, 0, n, seen, xaBeA64EvClose(afn, cb, ni, n, acc))
	} else {
		r := alHead(runs)
		o := nth(0, r)
		if (!vecp(o)) {
			return xaBeA64EvSeq(alTail(runs), afn, n, cb, ni, seen, acc)
		} else if (alTruthy(alAt(o, 2)) || alTruthy(xaBeA64EvDupP(o))) {
			return xaBeA64EvSeq(alTail(runs), afn, n, cb, ni, seen, alCons(r, acc))
		} else if alEqual(alAt(o, 0), cb) {
			return xaBeA64EvSeq(
				alTail(runs),
				afn,
				n,
				cb,
				alWrap((alAt(o, 1) + 1)),
				seen,
				alCons(r, xaBeA64EvEmpties(cb, ni, alAt(o, 1), nth(1, r), acc)),
			)
		} else {
			a1 := xaBeA64EvClose(afn, cb, ni, nth(1, r), acc)
			return xaBeA64EvSeq(
				alTail(runs),
				afn,
				n,
				alAt(o, 0),
				alWrap((alAt(o, 1) + 1)),
				alPut(seen, alAt(o, 0), true),
				alCons(r, xaBeA64EvEmpties(alAt(o, 0), 0, alAt(o, 1), nth(1, r), a1)),
			)
		}
	}
}

// Empty hot ranges of block `bid` positions [i, k) at `pos`, consed on `acc`.
func xaBeA64EvEmpties(bid any, i any, k any, pos any, acc any) any {
	if (i >= k) {
		return acc
	} else {
		return xaBeA64EvEmpties(bid, alWrap((i + 1)), k, pos, alCons([]any{[]any{bid, i, nil}, pos, pos}, acc))
	}
}

// `acc` with the open block `cb`'s remaining positions from `ni` through its terminator as empty ranges at `pos`.
func xaBeA64EvClose(afn any, cb any, ni any, pos any, acc any) any {
	if ((cb == nil) || (cb < 0)) {
		return acc
	} else {
		return xaBeA64EvEmpties(
			cb,
			ni,
			alWrap((xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), cb))) + 1)),
			pos,
			acc,
		)
	}
}

// `acc` (reversed entries) completed with empty ranges at `n` for every block from `b` not `seen`, in order.
func xaBeA64EvSeqRest(afn any, b any, n any, seen any, acc any) any {
	if (b >= xaAirVNblks(xaAirFnBlocks(afn))) {
		return reverse(acc)
	} else {
		return xaBeA64EvSeqRest(
			afn,
			alWrap((b + 1)),
			n,
			seen,
			func() any { if alHas(seen, b) { return acc }; return xaBeA64EvClose(afn, b, 0, n, acc) }(),
		)
	}
}

// imap range texts of the sequence entries `es`, on `acc`.
func xaBeA64EvSeqText(es any, afn any, runs any, acc any) any {
	if (es == nil) {
		return acc
	} else {
		o := nth(0, alHead(es))
		return xaBeA64EvSeqText(
			alTail(es),
			afn,
			runs,
			alCons(xaBeA64EvRngText(
				alAt(o, 0),
				alAt(o, 1),
				xaBeA64EvPath(o, xaBeA64EvTwoP(afn, runs, alAt(o, 0), alAt(o, 1))),
				nth(1, alHead(es)),
				nth(2, alHead(es)),
			), acc),
		)
	}
}

// Hot runs (`cold-p` nil) or cold runs (`cold-p` t) of `runs` with an AIR owner (prologue runs excluded from hot).
func xaBeA64EvSelRuns(runs any, coldP any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else {
		o := alHead(alHead(runs))
		return xaBeA64EvSelRuns(
			alTail(runs),
			coldP,
			func() any {
				if (vecp(o) &&
					(!alTruthy(xaBeA64EvDupP(o))) &&
					alEq((!(alAt(o, 2) == nil)), coldP) &&
					(alTruthy(coldP) || (alAt(o, 0) >= 0))) {
					return alCons(alHead(runs), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// `(calls ...)` records of v[j, n) on `acc` (text) with the bound AIR calls `(j bid idx path flags)` on `bound`:
// a call matching its owner's AIR call (xa-be-a64-ev-call-match-p, first match per range) gets `(air BLK IDX PATH)`
// and the instruction's MIR safepoint bit, any other call its machine-shape origin (xa-be-a64-csp-ev-origin).
func xaBeA64EvCalls(v any, j any, n any, own any, kv any, afn any, mfn any, runs any, fnLblMap any, used any, acc any, bound any) any {
	if (j >= n) {
		return alCons(reverse(acc), reverse(bound))
	} else {
		m := alAt(v, j)
		o := alAt(own, j)
		if (!(alEq(alHead(m), alSym("bl")) || alEq(alHead(m), alSym("blr")))) {
			return xaBeA64EvCalls(v, alWrap((j + 1)), n, own, kv, afn, mfn, runs, fnLblMap, used, acc, bound)
		} else {
			hit := alAnd(
				vecp(o),
				func() any {
					return alAnd(
						(alAt(o, 0) >= 0),
						func() any {
							return alAnd(
								(!(alHas(used, alAt(kv, j)))),
								func() any {
									return xaBeA64EvCallMatchP(xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1)), m, alAt(o, 2), fnLblMap)
								},
							)
						},
					)
				},
			)
			if alTruthy(hit) {
				fl := xaBeA64EvMflags(mfn, alAt(o, 0), alAt(o, 1))
				path := xaBeA64EvPath(o, xaBeA64EvTwoP(afn, runs, alAt(o, 0), alAt(o, 1)))
				return xaBeA64EvCalls(
					v,
					alWrap((j + 1)),
					n,
					own,
					kv,
					afn,
					mfn,
					runs,
					fnLblMap,
					alPut(used, alAt(kv, j), true),
					alCons(xaCat5(
						xaCat3(" (", alStr(j), " (air "),
						alStr(alAt(o, 0)),
						" ",
						alStr(alAt(o, 1)),
						xaCat5(" ", path, ") ", alStr((fl & 1)), ")"),
					), acc),
					alCons([]any{j, alAt(o, 0), alAt(o, 1), path, fl}, bound),
				)
			} else {
				og := xaBeA64CspEvOrigin(v, j, n)
				return xaBeA64EvCalls(
					v,
					alWrap((j + 1)),
					n,
					own,
					kv,
					afn,
					mfn,
					runs,
					fnLblMap,
					used,
					alCons(alCat(" (", alCat(alStr(j), alCat(" ", alCat(og, func() any { if alTruthy(stringEqAt(og, 0, "(rt trap")) { return " 0)" }; return " 1)" }())))), acc),
					bound,
				)
			}
		}
	}
}

// `(site ...)` texts on `acc`: every recognized cold-safepoint save plan of xa-be-a64-csp-ev-plan (`(rt alloc)` slow
// paths and bridge saves included), and an empty `(site J (plan))` for each bound AIR call converted to a cold
// safepoint (MIR flag 256, `bound`) whose call saves nothing.
func xaBeA64EvSites(v any, sp any, n any, nn any, bound any, acc any) any {
	if (bound == nil) {
		return acc
	} else {
		b := alHead(bound)
		j := nth(0, b)
		return xaBeA64EvSites(
			v,
			sp,
			n,
			nn,
			alTail(bound),
			func() any {
				if ((!((nth(4, b) & 256) == 0)) &&
					(xaBeA64CspEvPlan(
						xaBeA64CspEvSaves(v, sp, xaBeA64CspEvRunStart(v, alWrap((j - 1))), j, nil),
						v,
						sp,
						j,
						xaBeA64CspEvRunStart(v, alWrap((j - 1))),
						n,
						nn,
						nil,
					) == nil)) {
					return alCons(alCat(" (site ", alCat(alStr(j), " (plan))")), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Set of the machine call indices of the bound AIR calls `bound` (`(j bid idx path flags)`) that are no cold safepoint
// (MIR flag 256 clear): their frame stores and loads are spills, never a save plan.
func xaBeA64EvOrdinary(bound any, m any) any {
	if (bound == nil) {
		return m
	} else {
		return xaBeA64EvOrdinary(
			alTail(bound),
			func() any { if ((nth(4, alHead(bound)) & 256) == 0) { return alPut(m, nth(0, alHead(bound)), true) }; return m }(),
		)
	}
}

// Index of the first instruction of v[s, e) writing register `loc` (as xa-be-a64-ev-last-def), or -1.
func xaBeA64EvFirstDef(v any, s any, e any, loc any) any {
	if (s >= e) {
		return -1
	} else if alTruthy(xaBeA64EvWritesP(alAt(v, s), loc)) {
		return s
	} else {
		return xaBeA64EvFirstDef(v, alWrap((s + 1)), e, loc)
	}
}

// Index of the last instruction of v[s, e) writing register `loc` ("xN" / "dN"; "" for any GPR other than x29, x30
// or sp, or any FP register), or -1.
func xaBeA64EvLastDef(v any, s any, e any, loc any) any {
	if (e <= s) {
		return -1
	} else if alTruthy(xaBeA64EvWritesP(alAt(v, alWrap((e - 1))), loc)) {
		return alWrap((e - 1))
	} else {
		return xaBeA64EvLastDef(v, s, alWrap((e - 1)), loc)
	}
}

// xa-be-a64-ev-last-def over an instruction's own range, where a backend call (a `bl` / `blr` in the range of an AIR
// instruction that is no call, such as the `rt_alloc_clo` of an `h.clo.new`) also writes its result `x0`.
func xaBeA64EvLastDefBl(v any, s any, e any, loc any) any {
	if (e <= s) {
		return -1
	} else if alTruthy(xaBeA64EvWritesP(alAt(v, alWrap((e - 1))), loc)) {
		return alWrap((e - 1))
	} else if (alTruthy(member(alHead(alAt(v, alWrap((e - 1)))), []any{alSym("bl"), alSym("blr")})) &&
		(alEqual(loc, "x0") || alEqual(loc, ""))) {
		return alWrap((e - 1))
	} else {
		return xaBeA64EvLastDefBl(v, s, alWrap((e - 1)), loc)
	}
}

// Register name of the RA location of AIR value `nm` (`bind` slots 7 and 8: vmap and locations), or "".
func xaBeA64EvRaReg(bind any, nm any) any {
	vid := xaAirRaVmapGet(alAt(bind, 7), nm)
	loc := func() any { if (vid == nil) { return nil }; return xaBeA64RaLoc(alAt(bind, 8), vid) }()
	if (stringp(loc) &&
		(alLen(loc) >= 2) &&
		(alTruthy(stringEqAt(loc, 0, "x")) || alTruthy(stringEqAt(loc, 0, "d"))) &&
		(xaBeA64GprId(loc) < 29)) {
		return loc
	} else {
		return ""
	}
}

// True when the register allocator gave AIR value `nm` a location (a register or a frame slot; a value fused into its
// user, such as a compare feeding a branch, has none and gets no def anchor).
func xaBeA64EvLocP(bind any, nm any) any {
	vid := xaAirRaVmapGet(alAt(bind, 7), nm)
	return ((!(vid == nil)) && (!(xaBeA64RaLoc(alAt(bind, 8), vid) == nil)))
}

// Def anchor index of result 0 (RA register `loc`) of hot run `h` in `hs`: own range write, else fused `pv` before
// forwarding into `nx` (skipping `nx` when `nx` or its fused successor owns `loc`), else -1.
func xaBeA64EvAnchor(v any, h any, hs any, loc any, afn any, bind any) any {
	s := nth(1, h)
	e := nth(2, h)
	codeP := ((s < e) && (!(alTruthy(xaBeA64EvLblsOnlyP(v, s, e)))))
	j0 := func() any { if alEqual(loc, "") { return -1 }; return xaBeA64EvLastDefBl(v, s, e, loc) }()
	j0a := func() any {
		if ((j0 >= 0) && (alWrap((j0 + 1)) < e)) {
			jn2 := xaBeA64EvLastNonaddr(v, alWrap((j0 + 1)), e)
			if ((jn2 >= 0) &&
				alTruthy(member(
					alHead(alAt(v, jn2)),
					[]any{
						alSym("add-r"),
						alSym("sub-r"),
						alSym("add-i"),
						alSym("sub-i"),
						alSym("mul"),
						alSym("madd"),
						alSym("msub"),
						alSym("and-r"),
						alSym("orr-r"),
						alSym("eor-r"),
					},
				))) {
				return jn2
			} else {
				return j0
			}
		} else {
			return j0
		}
	}()
	nx := func() any { if alTruthy(codeP) { return nil }; return xaBeA64EvNextRun(hs, alAt(nth(0, h), 0), e) }()
	pv0 := func() any { if alTruthy(codeP) { return nil }; return xaBeA64EvPrevRun(hs, alAt(nth(0, h), 0), s, nil) }()
	pv := func() any { if ((!(pv0 == nil)) && (alAt(nth(0, pv0), 1) == alWrap((alAt(nth(0, h), 1) - 1)))) { return pv0 }; return nil }()
	nrl := func() any { if (nx == nil) { return "" }; return xaBeA64EvOwnerReg(afn, bind, nth(0, nx)) }()
	jn := func() any {
		if ((nx == nil) ||
			alEqual(loc, "") ||
			alEqual(nrl, loc) ||
			alTruthy(xaBeA64EvHasCallP(v, nth(1, nx), nth(2, nx))) ||
			(alTruthy(xaBeA64EvFusedNextP(afn, hs, bind, nth(0, nx), nrl, v, nx)) &&
				alEqual(xaBeA64EvOwnerReg(
					afn,
					bind,
					[]any{alAt(nth(0, nx), 0), alWrap((alAt(nth(0, nx), 1) + 1)), alAt(nth(0, nx), 2)},
				), loc))) {
			return -1
		} else {
			return xaBeA64EvFirstDef(v, nth(1, nx), nth(2, nx), loc)
		}
	}()
	jp := func() any { if ((pv == nil) || alEqual(loc, "") || alTruthy(xaBeA64EvHasCallP(v, nth(1, pv), nth(2, pv)))) { return -1 }; return xaBeA64EvLastDef(v, nth(1, pv), nth(2, pv), loc) }()
	if (j0a >= 0) {
		return j0a
	} else if alTruthy(codeP) {
		pp := xaBeA64EvPushAt(v, s, e)
		if (pp > s) {
			return xaBeA64EvSpillDef(v, s, pp)
		} else {
			return xaBeA64EvSpillDef(v, s, e)
		}
	} else if ((jp >= 0) &&
		alTruthy(xaBeA64EvFusedNextP(afn, hs, bind, nth(0, pv), xaBeA64EvOwnerReg(afn, bind, nth(0, pv)), v, pv))) {
		return jp
	} else if (jn >= 0) {
		return jn
	} else {
		return jp
	}
}

// True when v[s, e) holds labels only (a range with no code: the block label of an instruction lowered elsewhere).
func xaBeA64EvLblsOnlyP(v any, s any, e any) any {
	if (s >= e) {
		return true
	} else if (!(alEq(alHead(alAt(v, s)), alSym("lbl")))) {
		return nil
	} else {
		return xaBeA64EvLblsOnlyP(v, alWrap((s + 1)), e)
	}
}

// Anchor of a value without an RA register (a frame slot) in the non-empty range v[s, e): the last write of the
// register the range's last frame store stores (the value's bits on their way to its slot), else the last register
// write that is no frame address computation (`add`/`sub` of x29 into a scratch address register), or -1.
func xaBeA64EvSpillDef(v any, s any, e any) any {
	k := xaBeA64EvLastStore(v, s, e)
	r := func() any {
		if (k < 0) {
			return ""
		} else if alTruthy(member(alHead(alAt(v, k)), []any{alSym("stur-d"), alSym("str-d")})) {
			return alCat("d", alStr(nth(1, alAt(v, k))))
		} else {
			return xaBeA64EvAnchorReg([]any{alSym("ldur-x"), nth(1, alAt(v, k))}, "")
		}
	}()
	j := func() any { if alEqual(r, "") { return -1 }; return xaBeA64EvLastDefBl(v, s, k, r) }()
	if (j >= 0) {
		return j
	} else {
		return xaBeA64EvLastDupLoop(v, s, e, -1)
	}
}

// Index of the last non-nil-scrub 8-byte X or D store of v[s, e), or -1.
func xaBeA64EvLastStore(v any, s any, e any) any {
	if (e <= s) {
		return -1
	} else if (alTruthy(member(
			alHead(alAt(v, alWrap((e - 1)))),
			[]any{alSym("stur-x"), alSym("str-x"), alSym("stur-d"), alSym("str-d")},
		)) &&
		(!(alTruthy(member(alHead(alAt(v, alWrap((e - 1)))), []any{alSym("stur-x"), alSym("str-x")})) &&
			alEqual(nth(1, alAt(v, alWrap((e - 1)))), 16) &&
			alTruthy(func() any {
				d16 := xaBeA64EvLastDefBl(v, s, alWrap((e - 1)), "x16")
				return ((d16 >= 0) && alEqual(alAt(v, d16), []any{alSym("movz"), 16, 7, 0}))
			}())))) {
		return alWrap((e - 1))
	} else {
		return xaBeA64EvLastStore(v, s, alWrap((e - 1)))
	}
}

// Index of the last register write of v[s, e) that is no x29-relative address computation or far-offset scratch
// register restore (`(sub-i/sub-i12 R 29 OFF); (ldr-x R R 0)`), or -1.
func xaBeA64EvLastNonaddr(v any, s any, e any) any {
	j := xaBeA64EvLastDef(v, s, e, "")
	if (j < 0) {
		return -1
	} else if (alTruthy(member(
			alHead(alAt(v, j)),
			[]any{alSym("add-i"), alSym("sub-i"), alSym("add-i12"), alSym("sub-i12")},
		)) &&
		alEqual(nth(2, alAt(v, j)), 29)) {
		return xaBeA64EvLastNonaddr(v, s, j)
	} else if (alEq(alHead(alAt(v, j)), alSym("ldr-x")) &&
		alEqual(nth(1, alAt(v, j)), nth(2, alAt(v, j))) &&
		alEqual(nth(3, alAt(v, j)), 0) &&
		(j > s) &&
		alTruthy(member(alHead(alAt(v, alWrap((j - 1)))), []any{alSym("sub-i"), alSym("sub-i12")})) &&
		alEqual(nth(1, alAt(v, alWrap((j - 1)))), nth(1, alAt(v, j))) &&
		alEqual(nth(2, alAt(v, alWrap((j - 1)))), 29)) {
		return xaBeA64EvLastNonaddr(v, s, alWrap((j - 1)))
	} else if (alEqual(alAt(v, j), []any{alSym("movz"), 16, 7, 0}) && (xaBeA64EvLastDef(v, s, j, "") >= 0)) {
		return xaBeA64EvLastNonaddr(v, s, j)
	} else {
		return j
	}
}

// RA register of the first result of the AIR instruction of owner `o` ("" for none, a terminator or a frame slot).
func xaBeA64EvOwnerReg(afn any, bind any, o any) any {
	ins := xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1))
	ds := func() any { if ((ins == nil) || alTruthy(xaBeA64EvTermP(afn, alAt(o, 0), alAt(o, 1)))) { return nil }; return xaAirInstDsts(ins) }()
	if pairp(ds) {
		return xaBeA64EvRaReg(bind, xaAirVDstName(alHead(ds)))
	} else {
		return ""
	}
}

// The non-empty run of `hs` holding index `j`, or nil.
func xaBeA64EvRunOf(hs any, j any) any {
	if (hs == nil) {
		return nil
	} else if ((j >= nth(1, alHead(hs))) && (j < nth(2, alHead(hs)))) {
		return alHead(hs)
	} else {
		return xaBeA64EvRunOf(alTail(hs), j)
	}
}

// Key of the `claimed` map of an anchor `j` binding RA location `rloc`: the index and the register it writes for it (a
// pair load anchors two values, one per register).
func xaBeA64EvClaimKey(v any, j any, rloc any) any {
	return alCat(alStr(j), alCat(":", xaBeA64EvAnchorReg(alAt(v, j), rloc)))
}

// Index of the last register write of v[s, e) not `claimed` by another value's anchor, or -1.
func xaBeA64EvLastFree(v any, s any, e any, claimed any) any {
	j := xaBeA64EvLastDef(v, s, e, "")
	if (j < 0) {
		return -1
	} else if alHas(claimed, xaBeA64EvClaimKey(v, j, "")) {
		return xaBeA64EvLastFree(v, s, j, claimed)
	} else {
		return j
	}
}

// Last non-empty hot run of block `bid` ending at `s` in `hs` (the code an empty range's lowering merged into), or nil.
func xaBeA64EvPrevRun(hs any, bid any, s any, acc any) any {
	if (hs == nil) {
		return acc
	} else if ((alAt(nth(0, alHead(hs)), 0) == bid) &&
		(nth(2, alHead(hs)) == s) &&
		(nth(1, alHead(hs)) < nth(2, alHead(hs)))) {
		return xaBeA64EvPrevRun(alTail(hs), bid, s, alHead(hs))
	} else {
		return xaBeA64EvPrevRun(alTail(hs), bid, s, acc)
	}
}

// First non-empty hot run of block `bid` starting at `s` in `hs`, or nil.
func xaBeA64EvNextRun(hs any, bid any, s any) any {
	if (hs == nil) {
		return nil
	} else if ((alAt(nth(0, alHead(hs)), 0) == bid) &&
		(nth(1, alHead(hs)) == s) &&
		(nth(1, alHead(hs)) < nth(2, alHead(hs)))) {
		return alHead(hs)
	} else {
		return xaBeA64EvNextRun(alTail(hs), bid, s)
	}
}

// True when `ins` writes register `loc` ("" for any register of xa-be-a64-ev-dst-regs).
func xaBeA64EvWritesP(ins any, loc any) any {
	ds := xaBeA64EvDstRegs(ins)
	return (pairp(ds) && (alEqual(loc, "") || (!(member(loc, ds) == nil))))
}

// Destination register names ("xN" below x29 / "dN") of `ins`: both registers of a pair load, else its single
// destination (xa-be-a64-ev-dst-reg), else nil.
func xaBeA64EvDstRegs(ins any) any {
	__xar_case_k := alHead(ins)
	switch __xar_case_k {
	case alSym("ldp-off"), alSym("ldp-pre"), alSym("ldp-post"):
		return xaBeA64EvGprsBelow29([]any{nth(1, ins), nth(2, ins)}, nil)
	case alSym("ldp-d-off"), alSym("ldp-q-off"):
		return []any{alCat("d", alStr(nth(1, ins))), alCat("d", alStr(nth(2, ins)))}
	default:
		d := xaBeA64EvDstReg(ins)
		if alEqual(d, "") {
			return nil
		} else {
			return []any{d}
		}
	}
}

// Names "xN" of the register numbers `rs` below 29, in order, appended to `acc` reversed.
func xaBeA64EvGprsBelow29(rs any, acc any) any {
	if (rs == nil) {
		return reverse(acc)
	} else if (numberp(alHead(rs)) && (alHead(rs) < 29)) {
		return xaBeA64EvGprsBelow29(alTail(rs), alCons(alCat("x", alStr(alHead(rs))), acc))
	} else {
		return xaBeA64EvGprsBelow29(alTail(rs), acc)
	}
}

// Name of the register an anchor `ins` writes for RA location `rloc`: `rloc` itself when `ins` writes it, else its
// first destination (xa-be-a64-ev-dst-regs; x0 for a call), else "".
func xaBeA64EvAnchorReg(ins any, rloc any) any {
	ds := func() any { if alTruthy(member(alHead(ins), []any{alSym("bl"), alSym("blr")})) { return []any{"x0"} }; return xaBeA64EvDstRegs(ins) }()
	if (ds == nil) {
		return ""
	} else if ((!(alEqual(rloc, ""))) && alTruthy(member(rloc, ds))) {
		return rloc
	} else {
		return alHead(ds)
	}
}

// Destination register name ("xN" / "dN") of a single-destination instruction, or "".
func xaBeA64EvDstReg(ins any) any {
	op := alHead(ins)
	if (alTruthy(xaBeA64PeepSingleGprDefP(op)) && numberp(nth(1, ins)) && (nth(1, ins) < 29)) {
		return alCat("x", alStr(nth(1, ins)))
	} else if alTruthy(member(
		op,
		[]any{
			alSym("fadd-d"),
			alSym("fsub-d"),
			alSym("fmul-d"),
			alSym("fdiv-d"),
			alSym("fsqrt-d"),
			alSym("frintm-d"),
			alSym("frintp-d"),
			alSym("frintz-d"),
			alSym("fmadd-d"),
			alSym("fmsub-d"),
			alSym("fmov-dd"),
			alSym("fmov-dx"),
			alSym("scvtf-dx"),
			alSym("fcsel-d"),
			alSym("ldr-d"),
			alSym("ldur-d"),
			alSym("fmov-di"),
			alSym("fadd-s"),
			alSym("fsub-s"),
			alSym("fmul-s"),
			alSym("fdiv-s"),
			alSym("fsqrt-s"),
			alSym("fmadd-s"),
			alSym("fmsub-s"),
			alSym("fmov-ss"),
			alSym("fmov-sx"),
			alSym("fcvt-ds"),
			alSym("fcvt-sd"),
			alSym("ldr-s"),
			alSym("ldur-s"),
			alSym("ldr-q"),
			alSym("ldur-q"),
			alSym("ldr-rd"),
			alSym("ldr-rs"),
			alSym("ldr-rq"),
			alSym("cnt-8b"),
			alSym("addv-8b"),
			alSym("v-mov"),
			alSym("v-fcvtl"),
			alSym("v-fcvtl2"),
			alSym("v-sxtl"),
			alSym("v-addp-d"),
			alSym("v-faddp-d"),
			alSym("v-dup-s"),
			alSym("v-dup-d"),
			alSym("v-movi0"),
		},
	)) {
		return alCat("d", alStr(nth(1, ins)))
	} else if alTruthy(member(
		op,
		[]any{
			alSym("v-add"),
			alSym("v-sub"),
			alSym("v-mul"),
			alSym("v-mla"),
			alSym("v-smin"),
			alSym("v-smax"),
			alSym("v-cmeq"),
			alSym("v-cmgt"),
			alSym("v-fadd"),
			alSym("v-fsub"),
			alSym("v-fmul"),
			alSym("v-fmla"),
			alSym("v-fcmeq"),
			alSym("v-fcmgt"),
			alSym("v-orr"),
			alSym("v-and"),
			alSym("v-bsl"),
			alSym("v-addv"),
			alSym("v-sminv"),
			alSym("v-smaxv"),
			alSym("v-dup-gpr"),
			alSym("v-ushr"),
			alSym("v-usra"),
			alSym("v-dup-elt"),
			alSym("v-fdiv"),
			alSym("v-fsqrt"),
		},
	)) {
		return alCat("d", alStr(nth(2, ins)))
	} else {
		return ""
	}
}

// True for an AIR call opcode whose result 0 is written by the call instruction itself.
func xaBeA64EvCallOpP(op any) any {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw"))
}

// `((PATH J 0) ...)` anchor texts of the bound calls of AIR instruction `(bid, idx)` in `bound`, on `acc`.
func xaBeA64EvCallAnchors(bound any, bid any, idx any, acc any) any {
	if (bound == nil) {
		return acc
	} else if ((nth(1, alHead(bound)) == bid) && (nth(2, alHead(bound)) == idx)) {
		return xaBeA64EvCallAnchors(
			alTail(bound),
			bid,
			idx,
			alCons(alCat(" (", alCat(nth(3, alHead(bound)), alCat(" ", alCat(alStr(nth(0, alHead(bound))), " 0)")))), acc),
		)
	} else {
		return xaBeA64EvCallAnchors(alTail(bound), bid, idx, acc)
	}
}

// `(def ...)` record texts of the hot runs `hs` on `acc`: result 0 of every AIR instruction with destinations, bound
// for a call to its machine calls (`x0`, or `d0` for an `f64` / `f32` result) and otherwise to the last register
// write of its hot range.
func xaBeA64EvDefs(hs any, v any, afn any, bound any, acc any, bind any) any {
	r0 := xaBeA64EvDefsLoop(hs, hs, v, afn, bound, acc, bind, map[any]any{}, 0)
	return alHead(xaBeA64EvDefsLoop(hs, hs, v, afn, bound, alHead(r0), bind, alTail(r0), 1))
}

// Loop of xa-be-a64-ev-defs over the hot runs `hr` (`hs` all of them): pass 0 binds the instructions with code of their
// own, pass 1 the empty ranges (to a neighbour's unclaimed write), so an own-range write is never taken by a merged
// neighbour; an anchor register already `claimed` (xa-be-a64-ev-claim-key) binds no other value. Returns `(acc . claimed)`.
func xaBeA64EvDefsLoop(hr any, hs any, v any, afn any, bound any, acc any, bind any, claimed any, pass any) any {
	if (hr == nil) {
		return alCons(acc, claimed)
	} else if (!(alEq((nth(1, alHead(hr)) < nth(2, alHead(hr))), (pass == 0)))) {
		return xaBeA64EvDefsLoop(alTail(hr), hs, v, afn, bound, acc, bind, claimed, pass)
	} else {
		o := nth(0, alHead(hr))
		ins := xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1))
		dsts := func() any { if ((ins == nil) || alTruthy(xaBeA64EvTermP(afn, alAt(o, 0), alAt(o, 1)))) { return nil }; return xaAirInstDsts(ins) }()
		op := func() any { if (ins == nil) { return "" }; return xaBeA64OpStr(xaAirInstOp(ins)) }()
		d0 := func() any { if pairp(dsts) { return alHead(dsts) }; return nil }()
		fpP := alAnd(
			(!(d0 == nil)),
			func() any {
				return member(alStr(xaAirVDstType(d0)), []any{"f64", "f32"})
			},
		)
		rloc := func() any { if (d0 == nil) { return "" }; return xaBeA64EvRaReg(bind, xaAirVDstName(d0)) }()
		fpv := func() any {
			if ((pass == 1) &&
				(!(d0 == nil)) &&
				(!alTruthy(xaBeA64EvCallOpP(op))) &&
				(xaBeA64EvCopySrc(ins) == nil)) {
				return xaBeA64EvFusedPrev(afn, hs, bind, o, v)
			} else {
				return -1
			}
		}()
		j0 := func() any {
			if ((d0 == nil) || alTruthy(xaBeA64EvCallOpP(op))) {
				return -1
			} else if ((!(alTruthy(xaBeA64EvLocP(bind, xaAirVDstName(d0))))) &&
				((pass == 1) || alEqual(alStr(xaAirVDstType(d0)), "b1"))) {
				return fpv
			} else if (alEqual(alStr(xaAirVDstType(d0)), "b1") && (nth(1, alHead(hr)) >= nth(2, alHead(hr)))) {
				return -1
			} else if ((pass == 0) && alTruthy(xaBeA64EvFusedNextP(afn, hs, bind, o, rloc, v, alHead(hr)))) {
				return -1
			} else {
				ja := xaBeA64EvAnchor(v, alHead(hr), hs, rloc, afn, bind)
				if (ja >= 0) {
					return ja
				} else {
					return fpv
				}
			}
		}()
		aliasP := ((!(d0 == nil)) &&
			(!(xaBeA64EvCopySrc(ins) == nil)) &&
			(xaBeA64EvLastDef(v, nth(1, alHead(hr)), nth(2, alHead(hr)), "") < 0))
		c0 := ((j0 >= 0) && alHas(claimed, xaBeA64EvClaimKey(v, j0, rloc)))
		jr := func() any { if alTruthy(c0) { return xaBeA64EvRunOf(hs, j0) }; return nil }()
		j := func() any {
			if alTruthy(aliasP) {
				return -1
			} else if (!alTruthy(c0)) {
				return j0
			} else if (jr == nil) {
				return -1
			} else {
				return xaBeA64EvLastFree(v, nth(1, jr), nth(2, jr), claimed)
			}
		}()
		src := func() any { if alTruthy(aliasP) { return xaBeA64EvCopySrc(ins) }; return nil }()
		dsa := func() any {
			if ((d0 == nil) ||
				alTruthy(xaBeA64EvCallOpP(op)) ||
				(!(xaBeA64EvCopySrc(ins) == nil)) ||
				(pass == 1)) {
				return nil
			} else {
				x := alGet(alAt(bind, 11), alCons(alAt(o, 0), alAt(o, 1)))
				if (x == nil) {
					return nil
				} else {
					return x
				}
			}
		}()
		anch0 := func() any {
			if (d0 == nil) {
				return nil
			} else if alTruthy(xaBeA64EvCallOpP(op)) {
				return xaBeA64EvCallAnchors(bound, alAt(o, 0), alAt(o, 1), nil)
			} else if (j >= 0) {
				return []any{alCat(" (main ", alCat(alStr(j), " 0)"))}
			} else if (!(src == nil)) {
				return []any{" (main -1 0)"}
			} else {
				return nil
			}
		}()
		anch := xaAppendFast(xaBeA64EvDupTexts(dsa, nil), anch0)
		loc := func() any {
			if alTruthy(xaBeA64EvCallOpP(op)) {
				if alTruthy(fpP) {
					return "d0"
				} else {
					return "x0"
				}
			} else if (j >= 0) {
				return xaBeA64EvAnchorReg(alAt(v, j), rloc)
			} else if (!(src == nil)) {
				return alCat("=", alStr(src))
			} else if pairp(dsa) {
				return alTail(alHead(dsa))
			} else {
				return ""
			}
		}()
		a1 := func() any { if (anch == nil) { return acc }; return alCons(alCat(" (", alCat(xaIrSexpEsc(alStr(xaAirVDstName(d0))), alCat(" (", alCat(xaJoinRev(anch), alCat(") ", alCat(xaIrSexpEsc(loc), ")")))))), acc) }()
		c1 := func() any { if (j >= 0) { return alPut(claimed, xaBeA64EvClaimKey(v, j, rloc), true) }; return claimed }()
		mv := func() any {
			if (alTruthy(xaBeA64EvCallOpP(op)) && pairp(dsts)) {
				return xaBeA64EvMvDefs(
					alHead(hr),
					v,
					alTail(dsts),
					xaBeA64EvHotCall(bound, alAt(o, 0), alAt(o, 1)),
					bind,
					1,
					func() any { if alTruthy(fpP) { return 0 }; return 1 }(),
					func() any { if alTruthy(fpP) { return 1 }; return 0 }(),
					a1,
					c1,
				)
			} else {
				return alCons(a1, c1)
			}
		}()
		return xaBeA64EvDefsLoop(alTail(hr), hs, v, afn, bound, alHead(mv), bind, alTail(mv), pass)
	}
}

// Anchor texts ` (dup J 0 "REG")` of the duplicate anchors `ds` (`((J . REG) ...)`), on `acc`.
func xaBeA64EvDupTexts(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xaBeA64EvDupTexts(
			alTail(ds),
			alCons(xaCat4(" (dup ", alStr(alHead(alHead(ds))), " 0 ", alCat(xaIrSexpEsc(alTail(alHead(ds))), ")")), acc),
		)
	}
}

// Map `(bid . idx) -> ((J . REG) ...)` of the duplicate runs of the final owners own[j, n) (`(vec bid idx nil K)`,
// K > 0): the last register write of each run that is no x29 address computation (the copy's computed value), REG
// the register it writes; runs of no instruction with a result get none.
func xaBeA64EvDupAnchors(v any, own any, afn any, j any, n any, m any) any {
	if (j >= n) {
		return m
	} else {
		o := alAt(own, j)
		if (alTruthy(xaBeA64EvDupP(o)) && (alAt(o, 3) > 0)) {
			e := xaBeA64EvSameRun(own, j, n, o)
			ins := xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1))
			ds := func() any {
				if ((ins == nil) ||
					alTruthy(xaBeA64EvTermP(afn, alAt(o, 0), alAt(o, 1))) ||
					(!(xaBeA64EvCopySrc(ins) == nil))) {
					return nil
				} else {
					return xaAirInstDsts(ins)
				}
			}()
			ja := func() any { if pairp(ds) { return xaBeA64EvLastDupLoop(v, j, e, -1) }; return -1 }()
			r := func() any { if (ja >= 0) { return xaBeA64EvAnchorReg(alAt(v, ja), "") }; return "" }()
			k := alCons(alAt(o, 0), alAt(o, 1))
			return xaBeA64EvDupAnchors(
				v,
				own,
				afn,
				e,
				n,
				func() any { if ((ja < 0) || alEqual(r, "") || alTruthy(member(r, []any{"x16", "x17"}))) { return m }; return alPut(m, k, alCons(alCons(ja, r), func() any { if alHas(m, k) { return alGet(m, k) }; return nil }())) }(),
			)
		} else {
			return xaBeA64EvDupAnchors(v, own, afn, alWrap((j + 1)), n, m)
		}
	}
}

// `(j . path)` of the hot-path machine call bound to AIR call `(bid, idx)` in `bound` (`(j bid idx path flags)`), or
// `(-1 . "main")`.
func xaBeA64EvHotCall(bound any, bid any, idx any) any {
	if (bound == nil) {
		return alCons(-1, "main")
	} else if alTruthy(func() any {
		b := alHead(bound)
		return ((nth(1, b) == bid) && (nth(2, b) == idx) && (!(alEqual(nth(3, b), "slow"))))
	}()) {
		return alCons(nth(0, alHead(bound)), nth(3, alHead(bound)))
	} else {
		return xaBeA64EvHotCall(alTail(bound), bid, idx)
	}
}

// Index of the first `csel` of v[s, e) selecting register `xk` (the multi-value receive of result `k`), or -1.
func xaBeA64EvRecvCsel(v any, s any, e any, k any) any {
	if (s >= e) {
		return -1
	} else if (alEq(alHead(alAt(v, s)), alSym("csel")) && alEqual(nth(2, alAt(v, s)), k)) {
		return s
	} else {
		return xaBeA64EvRecvCsel(v, alWrap((s + 1)), e, k)
	}
}

// True when `ins` is a multi-value receive `csel` selecting a different ABI result register (`rn != k`).
// local
func xaBeA64EvOtherMvCselP(ins any, k any) any {
	return (pairp(ins) &&
		alEq(alHead(ins), alSym("csel")) &&
		alEqual(nth(3, ins), 16) &&
		alEqual(nth(4, ins), "gt") &&
		(!(alEqual(nth(2, ins), k))))
}

// Emit `(def ...)` anchors for multi-result AIR call `dsts` from hot machine call `hc`: prefers the result's own
// receive `csel`, then its last/first write (excluding another result's receive `csel`), else the call itself.
func xaBeA64EvMvDefs(h any, v any, dsts any, hc any, bind any, i any, g any, f any, acc any, claimed any) any {
	if ((dsts == nil) || (alHead(hc) < 0)) {
		return alCons(acc, claimed)
	} else {
		cj := alHead(hc)
		d := alHead(dsts)
		fpP := member(alStr(xaAirVDstType(d)), []any{"f64", "f32"})
		k := func() any { if alTruthy(fpP) { return f }; return g }()
		abi := alCat(func() any { if alTruthy(fpP) { return "d" }; return "x" }(), alStr(k))
		rloc := xaBeA64EvRaReg(bind, xaAirVDstName(d))
		rl := func() any { if alEqual(rloc, "") { return func() any { if (k < 8) { return abi }; return "" }() }; return rloc }()
		jc := func() any { if (alTruthy(fpP) || (k >= 8)) { return -1 }; return xaBeA64EvRecvCsel(v, alWrap((cj + 1)), nth(2, h), k) }()
		j1a := func() any {
			if (jc >= 0) {
				return jc
			} else if alEqual(rl, "") {
				return -1
			} else {
				return xaBeA64EvLastDef(v, alWrap((cj + 1)), nth(2, h), rl)
			}
		}()
		j1 := func() any { if ((jc < 0) && (j1a >= 0) && alTruthy(xaBeA64EvOtherMvCselP(alAt(v, j1a), k))) { return -1 }; return j1a }()
		ja := func() any { if ((j1 >= 0) || (k >= 8)) { return j1 }; return xaBeA64EvFirstDef(v, alWrap((cj + 1)), nth(2, h), abi) }()
		j := func() any { if ((jc < 0) && (ja >= 0) && alTruthy(xaBeA64EvOtherMvCselP(alAt(v, ja), k))) { return -1 }; return ja }()
		rl_2 := func() any {
			if (jc >= 0) {
				return alCat("x", alStr(nth(1, alAt(v, jc))))
			} else if (j == j1) {
				return rl
			} else {
				return abi
			}
		}()
		txt := func() any {
			if (j >= 0) {
				return xaCat4(alStr(j), alCat(" ", alStr(i)), ")) ", xaIrSexpEsc(rl_2))
			} else if (k < 8) {
				return xaCat4(alStr(cj), alCat(" ", alStr(i)), ")) ", xaIrSexpEsc(abi))
			} else {
				return nil
			}
		}()
		c1 := func() any { if (j >= 0) { return alPut(claimed, xaBeA64EvClaimKey(v, j, rl_2), true) }; return claimed }()
		return xaBeA64EvMvDefs(
			h,
			v,
			alTail(dsts),
			hc,
			bind,
			alWrap((i + 1)),
			func() any { if alTruthy(fpP) { return g }; return alWrap((g + 1)) }(),
			func() any { if alTruthy(fpP) { return alWrap((f + 1)) }; return f }(),
			func() any {
				if (txt == nil) {
					return acc
				} else {
					return alCons(xaCat4(
						" (",
						xaIrSexpEsc(alStr(xaAirVDstName(d))),
						alCat(" ( (", alCat(alTail(hc), " ")),
						alCat(txt, ")"),
					), acc)
				}
			}(),
			c1,
		)
	}
}

// `(def ...)` texts on `acc` of the block parameters of `afn` from block `b` with a register RA location: `(main -2 0)`
// records the register a parameter takes at its block's entry (where the verifier renames each edge argument).
func xaBeA64EvParamDefs(afn any, b any, bind any, acc any) any {
	blks := xaAirFnBlocks(afn)
	if (b >= xaAirVNblks(blks)) {
		return acc
	} else {
		return xaBeA64EvParamDefs(
			afn,
			alWrap((b + 1)),
			bind,
			xaBeA64EvParamDefsLoop(xaAirBlkParams(xaAirVBlkAt(blks, b)), bind, acc),
		)
	}
}

// xa-be-a64-ev-param-defs over one block's parameter list `ps` (records register or GC-slot RA location).
func xaBeA64EvParamDefsLoop(ps any, bind any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		nm := xaAirVParamName(alHead(ps))
		r0 := xaBeA64EvRaReg(bind, nm)
		r := func() any {
			if (!(alEqual(r0, ""))) {
				return r0
			} else {
				vid := xaAirRaVmapGet(alAt(bind, 7), nm)
				loc := func() any { if (vid == nil) { return nil }; return xaBeA64RaLoc(alAt(bind, 8), vid) }()
				if (pairp(loc) &&
					alEq(alHead(loc), alSym("gc-slot")) &&
					numberp(nth(1, loc)) &&
					(nth(1, loc) >= 0)) {
					return alCat("g", alStr(alWrap((-16 - alWrap((8 * nth(1, loc)))))))
				} else if (pairp(loc) &&
					alEq(alHead(loc), alSym("raw-slot")) &&
					numberp(nth(1, loc)) &&
					(nth(1, loc) >= 0)) {
					off := alGet(xaBeA64FrRawMap(alAt(bind, 12)), nth(1, loc))
					if (numberp(off) && (off <= -16) && ((alWrap((0 - off)) & 7) == 0)) {
						return alCat("g", alStr(off))
					} else {
						return ""
					}
				} else {
					return ""
				}
			}
		}()
		return xaBeA64EvParamDefsLoop(
			alTail(ps),
			bind,
			func() any { if alEqual(r, "") { return acc }; return alCons(xaCat4(" (", xaIrSexpEsc(alStr(nm)), " ( (main -2 0)) ", alCat(xaIrSexpEsc(r), ")")), acc) }(),
		)
	}
}

// True when the AIR instruction after owner `o` in its block has an empty hot range among the runs `hs`, is no identity
// copy or call, and its first destination's RA register `rn` is the one `o`'s range `h` computes: `rn` is `o`'s own
// register `rloc`, or the range writes `rn` after its last write of `rloc` (the lowering of `o` emitted the fused
// instruction of its user, such as a shift folded into a shifted-operand `orr` or a multiply into a `madd`, whose
// value is the user's).
func xaBeA64EvFusedNextP(afn any, hs any, bind any, o any, rloc any, v any, h any) any {
	nx := xaBeA64EvAirIns(afn, alAt(o, 0), alWrap((alAt(o, 1) + 1)))
	r := xaBeA64EvRunAt(hs, alAt(o, 0), alWrap((alAt(o, 1) + 1)))
	ds := func() any { if ((nx == nil) || alTruthy(xaBeA64EvTermP(afn, alAt(o, 0), alWrap((alAt(o, 1) + 1))))) { return nil }; return xaAirInstDsts(nx) }()
	rn := func() any { if pairp(ds) { return xaBeA64EvRaReg(bind, xaAirVDstName(alHead(ds))) }; return "" }()
	return alAnd(
		pairp(r),
		func() any {
			return alAnd(
				(nth(1, r) >= nth(2, r)),
				func() any {
					return alAnd(
						pairp(ds),
						func() any {
							return alAnd(
								(xaBeA64EvCopySrc(nx) == nil),
								func() any {
									return alAnd(
										(!(alEqual(alStr(xaAirVDstType(alHead(ds))), "b1"))),
										func() any {
											return alAnd(
												(!alTruthy(xaBeA64EvCallOpP(xaBeA64OpStr(xaAirInstOp(nx))))),
												func() any {
													return alOr(
														((!(alEqual(rn, ""))) && alEqual(rn, rloc)),
														func() any {
															return alOr(
																((!(alEqual(rn, ""))) &&
																	(xaBeA64EvLastDef(v, nth(1, h), nth(2, h), rn) > func() any { if alEqual(rloc, "") { return -1 }; return xaBeA64EvLastDef(v, nth(1, h), nth(2, h), rloc) }())),
																func() any {
																	return func() any {
																		jw := xaBeA64EvLastDef(v, nth(1, h), nth(2, h), "")
																		return ((!(alEqual(rloc, ""))) &&
																			(xaBeA64EvLastDef(v, nth(1, h), nth(2, h), rloc) < 0) &&
																			(jw >= 0) &&
																			(jw == alWrap((nth(2, h) - 1))) &&
																			(!(alTruthy(member(xaBeA64EvAnchorReg(alAt(v, jw), ""), []any{"x16", "x17"})))) &&
																			(!(alTruthy(xaBeA64EvHasCallP(v, nth(1, h), nth(2, h))))) &&
																			(!(alTruthy(xaBeA64EvCallOpP(xaBeA64OpStr(xaAirInstOp(xaBeA64EvAirIns(afn, alAt(o, 0), alAt(o, 1)))))))))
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
}

// True when v[s, e) holds a call.
func xaBeA64EvHasCallP(v any, s any, e any) any {
	if (s >= e) {
		return nil
	} else if alTruthy(member(alHead(alAt(v, s)), []any{alSym("bl"), alSym("blr")})) {
		return true
	} else {
		return xaBeA64EvHasCallP(v, alWrap((s + 1)), e)
	}
}

// Anchor index in the range of the AIR instruction just before owner `o` when `o` (an empty range) is the user that
// instruction's lowering computed (xa-be-a64-ev-fused-next-p): the range's last register write (into `o`'s register,
// or the register its edge argument goes to); else -1.
func xaBeA64EvFusedPrev(afn any, hs any, bind any, o any, v any) any {
	po := func() any { if (alAt(o, 1) > 0) { return []any{alAt(o, 0), alWrap((alAt(o, 1) - 1)), alAt(o, 2)} }; return nil }()
	ph := func() any { if (po == nil) { return nil }; return xaBeA64EvRunAt(hs, alAt(po, 0), alAt(po, 1)) }()
	pi := func() any { if (po == nil) { return nil }; return xaBeA64EvAirIns(afn, alAt(po, 0), alAt(po, 1)) }()
	pd := func() any { if (pi == nil) { return nil }; return xaAirInstDsts(pi) }()
	prl := func() any { if pairp(pd) { return xaBeA64EvRaReg(bind, xaAirVDstName(alHead(pd))) }; return "" }()
	if (pairp(ph) &&
		(nth(1, ph) < nth(2, ph)) &&
		(!(alEqual(prl, ""))) &&
		alTruthy(xaBeA64EvFusedNextP(afn, hs, bind, po, prl, v, ph))) {
		return xaBeA64EvLastDef(v, nth(1, ph), nth(2, ph), "")
	} else {
		return -1
	}
}

// The hot run of AIR position `(bid, idx)` in `hs`, or nil.
func xaBeA64EvRunAt(hs any, bid any, idx any) any {
	if (hs == nil) {
		return nil
	} else if alTruthy(func() any {
		o := nth(0, alHead(hs))
		return (vecp(o) && (alAt(o, 0) == bid) && (alAt(o, 1) == idx))
	}()) {
		return alHead(hs)
	} else {
		return xaBeA64EvRunAt(alTail(hs), bid, idx)
	}
}

// Operand name of a one-operand identity AIR instruction (a bit reinterpretation, move, refinement, or `l.fix.word` of
// a tag-0 word) lowered to no code, whose result therefore shares its operand's register; else nil.
func xaBeA64EvCopySrc(ins any) any {
	op := xaBeA64OpStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	if (pairp(args) &&
		(alTail(args) == nil) &&
		alEq(xaAirVOpTag(a0), alSym("var")) &&
		(alEqual(op, "l.val.bits") ||
			alEqual(op, "l.bits.val") ||
			alEqual(op, "l.bitcast") ||
			alEqual(op, "l.mov") ||
			alEqual(op, "h.refine") ||
			(alEqual(op, "l.fix.word") && alTruthy(xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0"))))) {
		return xaAirVOpArg1(a0)
	} else {
		return nil
	}
}

// True when `(bid, idx)` names the terminator of its block.
func xaBeA64EvTermP(afn any, bid any, idx any) any {
	return (idx == xaAirVNinsts(xaAirBlkInsts(xaAirVBlkAt(xaAirFnBlocks(afn), bid))))
}

// The ` (ev 1 (csp-v1 N PEND (imap (fn NAME) ...) (def ...) (use) (calls ...) (site ...) ...) [(tier2-v1 ...)])`
// element of one dump entry, bound to its compiled AIR-L function (ranges and defs for every function, with or without
// a site: alien-ir-verify checks every AIR-bearing entry against its full binding): `bind` is
// `(vec air-fn mfn ra-res emit-ord fn-lbl-map marked-emitted-ir clean-ir vmap locations block-labels owners dup-anchors)`,
// `owners` the per-pass owners of the final instructions (xa-be-a64-own-chain), `dup-anchors` the slot
// xa-be-a64-ev-defs reads the duplicate anchors from (filled here, xa-be-a64-ev-dup-anchors).
func xaBeA64CspBindEv(irList any, bind any, xcmdata any) any {
	afn := alAt(bind, 0)
	v := xaAirListToVec(irList)
	n := alLen(v)
	sp := xaBeA64EvSplit(alAt(bind, 5), -1, -1, nil, nil, nil, nil)
	ev := xaAirListToVec(alHead(sp))
	pos := xaBeA64EvPosMap(alAt(bind, 3), 0, map[any]any{})
	evo := xaAirListToVec(alTail(sp))
	own0 := xaBeA64EvSwPrefix(v, alAt(bind, 10), ev, evo)
	blM := xaBeA64EvBlkLbls(alAt(bind, 9), alAt(bind, 3), map[any]any{})
	own0a := xaBeA64EvForceLbls(irList, xaBeA64EvLatePro(own0, nil, nil), blM, nil)
	own0b := xaBeA64EvStubs(irList, own0a, nil, nil, nil, xaBeA64EvBrOwners(irList, own0a, map[any]any{}))
	own2 := xaBeA64EvFinalOwners(v, irList, own0b, pos)
	own := xaBeA64EvDupCheck(v, xaBeA64EvCallOwn(v, own2, afn, alAt(bind, 4), 0, n), 0, n, nil)
	kv := xaBeA64EvKeys(own, pos, 0, n, nil)
	runs := xaBeA64EvRuns(own, kv, 0, n, 0, nil)
	fp := xaBeA64CspEvFrame(v)
	cr := xaBeA64EvCalls(
		v,
		0,
		n,
		own,
		kv,
		afn,
		alAt(bind, 1),
		runs,
		alAt(bind, 4),
		map[any]any{},
		nil,
		nil,
	)
	seq := xaBeA64EvSeq(runs, afn, n, nil, 0, map[any]any{}, nil)
	imap := xaBeA64EvSeqText(seq, afn, runs, nil)
	sp_2 := xaBeA64CspEvSpans(v, 0, n, nil, nil, nil)
	sites := xaBeA64EvSites(
		v,
		sp_2,
		n,
		alHead(fp),
		alTail(cr),
		xaBeA64CspEvSites(v, sp_2, 0, n, alHead(fp), nil, xaBeA64EvOrdinary(alTail(cr), map[any]any{})),
	)
	csp := xaCat5(
		xaCat4("(csp-v1 ", alStr(alHead(fp)), " ", alStr(alTail(fp))),
		xaCat4(" (imap (fn ", xaIrSexpEsc(alStr(xaAirFnName(afn))), ")", xaJoinRev(imap)),
		xaCat3(
			") (def",
			xaJoinRev(
				xaBeA64EvParamDefs(
					afn,
					0,
					bind,
					xaBeA64EvDefs(
						xaBeA64EvSelRuns(seq, nil, nil),
						v,
						afn,
						alTail(cr),
						nil,
						alPut(bind, 11, xaBeA64EvDupAnchors(v, own, afn, 0, n, map[any]any{})),
					),
				),
			),
			") (use) (calls",
		),
		xaJoinChunks(alHead(cr)),
		xaCat3(")", xaJoinRev(sites), ")"),
	)
	t2 := xaBeA64Tier2DumpEv(afn, irList)
	ro := func() any { if ((!(alEqual(t2, ""))) && (xaBeA64Tier2OutBytes(afn) > 0)) { return xaBeA64T2FmtRodata(irList, xcmdata) }; return "" }()
	return alCat(" (ev 1 ", alCat(csp, func() any { if alEqual(t2, "") { return ")" }; return alCat(" ", alCat(t2, alCat(ro, ")"))) }()))
}

