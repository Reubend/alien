// [Alien pure view (go) | 190 fns, 0 structs | 2 effectful]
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

// Keep the scaffolding readiness query until all SIMD128 lowering has moved to this shard.
func xaBeWasmVecReadyP() any {
	return nil
}

// Select the exact fused helper at the AIR precision; subtraction is a distinct operation, not a negation.
// local
func xaBeWasmFmaHelper(f32p any, subP any) any {
	if alTruthy(subP) {
		if alTruthy(f32p) {
			return "rt_fmsub_soft_f32"
		} else {
			return "rt_fmsub_soft_f64"
		}
	} else if alTruthy(f32p) {
		return "rt_fma_soft_f32"
	} else {
		return "rt_fma_soft_f64"
	}
}

// Lower scalar fused add or c - a*b without an intermediate floating-point operation or width change.
func xaBeWasmEmitFma(ins any, subP any, fx any, mc any, acc any) any {
	d := alHead(xaAirInstDsts(ins))
	f32p := alEqual(xaBeWasmTyname(xaAirVDstType(d)), "f32")
	vt := func() any { if alTruthy(f32p) { return 125 }; return 124 }()
	r := xaBeWasmOps(xaAirInstArgs(ins), []any{vt, vt, vt}, fx, mc, acc)
	a := xaObjWasmCall(xaBeWasmFidx(xaBeWasmFmaHelper(f32p, subP), alTail(r)), alHead(r))
	return alCons(xaBeWasmSet(xaAirVDstName(d), vt, fx, a), alTail(r))
}

// Map both FP16 shapes to the same exact bit-conversion ABI.
// local
func xaBeWasmF16Helper(widenP any) any {
	if alTruthy(widenP) {
		return "rt_f16_to_f32"
	} else {
		return "rt_f32_to_f16"
	}
}

// Convert a raw half word or a binary32 value without routing through binary64.
func xaBeWasmEmitF16(ins any, widenP any, fx any, mc any, acc any) any {
	d := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	r := xaBeWasmOp(
		alHead(xaAirInstArgs(ins)),
		func() any { if alTruthy(widenP) { return 126 }; return 125 }(),
		nil,
		fx,
		mc,
		acc,
	)
	a := xaObjWasmCall(xaBeWasmFidx(xaBeWasmF16Helper(widenP), alTail(r)), alHead(r))
	return alCons(xaBeWasmSet(d, func() any { if alTruthy(widenP) { return 125 }; return 126 }(), fx, a), alTail(r))
}

// Push one native-width lane without promoting f32 or altering its bit pattern.
// local
func xaBeWasmLane(op any, code any, k any, fx any, mc any, acc any) any {
	r := xaBeWasmOp(op, 123, nil, fx, mc, acc)
	return alCons(xaObjWasmSimdLane(code, k, alHead(r)), alTail(r))
}

// Rebuild a fused float vector by applying the exact scalar helper independently to each lane.
// local
func xaBeWasmVfmaLanes(args any, f32p any, k any, n any, callIdx any, fx any, mc any, acc any) any {
	if (k >= n) {
		return alCons(acc, mc)
	} else {
		code := func() any { if alTruthy(f32p) { return 31 }; return 33 }()
		ra := xaBeWasmLane(nth(0, args), code, k, fx, mc, acc)
		rb := xaBeWasmLane(nth(1, args), code, k, fx, alTail(ra), alHead(ra))
		rc := xaBeWasmLane(nth(2, args), code, k, fx, alTail(rb), alHead(rb))
		a := xaObjWasmSimdLane(
			func() any { if alTruthy(f32p) { return 32 }; return 34 }(),
			k,
			xaObjWasmCall(callIdx, alHead(rc)),
		)
		return xaBeWasmVfmaLanes(args, f32p, alWrap((k + 1)), n, callIdx, fx, alTail(rc), a)
	}
}

// Lower integer v.fma lanes as a wrapping product and wrapping sum.
// local
func xaBeWasmVfmaInt(args any, ety any, fx any, mc any, acc any) any {
	a := nth(0, args)
	b := nth(1, args)
	r0 := func() any { if alEqual(ety, "i8") { return xaBeWasmEmitVI8mul(a, b, fx, mc, acc) }; return xaBeWasmVpush2(a, b, xaBeWasmVbinCode("v.mul", ety), fx, mc, acc) }()
	r1 := xaBeWasmOp(nth(2, args), 123, nil, fx, alTail(r0), alHead(r0))
	return alCons(xaObjWasmSimd(xaBeWasmVbinCode("v.add", ety), alHead(r1)), alTail(r1))
}

// Select lane-wise exact float fusion or the existing wrapping integer behavior for v.fma.
func xaBeWasmEmitVfma(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	vi := xaBeWasmVinfo(xaBeWasmVopTy(alHead(args), fx))
	ety := alHead(vi)
	r := func() any {
		if alTruthy(xaBeWasmVflP(ety)) {
			f32p := alEqual(ety, "f32")
			idx := xaBeWasmFidx(xaBeWasmFmaHelper(f32p, nil), mc)
			r0 := xaBeWasmOp(alHead(args), 123, nil, fx, mc, acc)
			return xaBeWasmVfmaLanes(args, f32p, 0, nth(1, vi), idx, fx, alTail(r0), alHead(r0))
		} else {
			return xaBeWasmVfmaInt(args, ety, fx, mc, acc)
		}
	}()
	return alCons(xaBeWasmSet(d, 123, fx, alHead(r)), alTail(r))
}

// Widen four unsigned half-word patterns from the selected half of the source vector.
// local
func xaBeWasmVf16Widen(src any, base any, k any, idx any, fx any, mc any, acc any) any {
	if (k >= 4) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmLane(src, 25, alWrap((base + k)), fx, mc, acc)
		a := xaObjWasmSimdLane(32, k, xaObjWasmCall(idx, alCons(173, alHead(r))))
		return xaBeWasmVf16Widen(src, base, alWrap((k + 1)), idx, fx, alTail(r), a)
	}
}

// Round four binary32 lanes and insert the returned half words at the given result offset.
// local
func xaBeWasmVf16Narrow(src any, base any, k any, idx any, fx any, mc any, acc any) any {
	if (k >= 4) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmLane(src, 31, k, fx, mc, acc)
		a := xaObjWasmSimdLane(26, alWrap((base + k)), alCons(167, xaObjWasmCall(idx, alHead(r))))
		return xaBeWasmVf16Narrow(src, base, alWrap((k + 1)), idx, fx, alTail(r), a)
	}
}

// Build the FP16 SIMD result entirely on the operand stack, without raw shadow-stack scratch.
func xaBeWasmEmitVf16(ins any, widenP any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	d := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	idx := xaBeWasmFidx(xaBeWasmF16Helper(widenP), mc)
	a0 := xaObjWasmSimdBytes(12, xaBeWasmVconstRep(0, 8, 2, nil), acc)
	r := func() any {
		if alTruthy(widenP) {
			return xaBeWasmVf16Widen(alHead(args), alWrap((4 * xaAirVOpArg1(nth(1, args)))), 0, idx, fx, mc, a0)
		} else {
			lo := xaBeWasmVf16Narrow(alHead(args), 0, 0, idx, fx, mc, a0)
			return xaBeWasmVf16Narrow(nth(1, args), 4, 0, idx, fx, alTail(lo), alHead(lo))
		}
	}()
	return alCons(xaBeWasmSet(d, 123, fx, alHead(r)), alTail(r))
}

// True when reversed local-type list `lts` contains at least one `v128` (123) local.
func xaBeWasmHasV128LocalP(lts any) any {
	if (lts == nil) {
		return nil
	} else if (alHead(lts) == 123) {
		return true
	} else {
		return xaBeWasmHasV128LocalP(alTail(lts))
	}
}

// Push a signed byte dot's four pair sums from the selected half of both inputs.
// local
func xaBeWasmSdotByteHalf(a any, b any, extend any, fx any, mc any, acc any) any {
	ra := xaBeWasmOp(a, 123, nil, fx, mc, acc)
	rb := xaBeWasmOp(b, 123, nil, fx, alTail(ra), xaObjWasmSimd(extend, alHead(ra)))
	return alCons(xaObjWasmSimd(186, xaObjWasmSimd(extend, alHead(rb))), alTail(rb))
}

// True when any instruction in block `insts` is `v.sdot` (needs `tv0`/`tv1` v128 scratch locals).
// local
func xaBeWasmInstsHasSdotP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alEqual(alStr(xaAirInstOp(xaAirVInstAt(insts, i))), "v.sdot") {
		return true
	} else {
		return xaBeWasmInstsHasSdotP(insts, alWrap((i + 1)), n)
	}
}

// True when any block in `blks` contains a `v.sdot` instruction.
func xaBeWasmFnHasSdotP(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return nil
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		if alTruthy(xaBeWasmInstsHasSdotP(insts, 0, xaAirVNinsts(insts))) {
			return true
		} else {
			return xaBeWasmFnHasSdotP(blks, alWrap((bi + 1)), nb)
		}
	}
}

// Combine cached low/high pair-sum locals (`tv0`, `tv1`) via an `i8x16.shuffle` mask.
// local
func xaBeWasmSdotShufLocals(tv0 any, tv1 any, mask any, acc any) any {
	return xaObjWasmSimdBytes(13, mask, xaObjWasmLocalGet(tv1, xaObjWasmLocalGet(tv0, acc)))
}

// Lower signed dot and add the i32x4 accumulator with wrapping SIMD128 addition; caches each i8 half once in tv0/tv1.
func xaBeWasmEmitVsdot(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	a := nth(1, args)
	b := nth(2, args)
	d0 := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	ety := alHead(xaBeWasmVinfo(xaBeWasmVopTy(a, fx)))
	if alEqual(ety, "i16") {
		r0 := xaBeWasmOp(alHead(args), 123, nil, fx, mc, acc)
		r := xaBeWasmVpush2(a, b, 186, fx, alTail(r0), alHead(r0))
		return alCons(xaBeWasmSet(d0, 123, fx, xaObjWasmSimd(174, alHead(r))), alTail(r))
	} else {
		tv0 := alGet(fx, "tv0")
		tv1 := alGet(fx, "tv1")
		lo := xaBeWasmSdotByteHalf(a, b, 135, fx, mc, acc)
		hi := xaBeWasmSdotByteHalf(a, b, 136, fx, alTail(lo), xaObjWasmLocalSet(tv0, alHead(lo)))
		r0 := xaBeWasmOp(alHead(args), 123, nil, fx, alTail(hi), xaObjWasmLocalSet(tv1, alHead(hi)))
		ev := xaBeWasmSdotShufLocals(
			tv0,
			tv1,
			[]any{0, 1, 2, 3, 8, 9, 10, 11, 16, 17, 18, 19, 24, 25, 26, 27},
			alHead(r0),
		)
		od := xaBeWasmSdotShufLocals(
			tv0,
			tv1,
			[]any{4, 5, 6, 7, 12, 13, 14, 15, 20, 21, 22, 23, 28, 29, 30, 31},
			ev,
		)
		return alCons(xaBeWasmSet(d0, 123, fx, xaObjWasmSimd(174, xaObjWasmSimd(174, od))), alTail(r0))
	}
}

// Lower one zero-argument AIR-L SIMD test body with the ordinary function encoder and memory-check stub.
func xaBeWasmSdotFixtureBytes(src any) any {
	parsed := xaAirParseStr(src)
	m := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	ok := xaAirVerifyModOpts(m, true)
	fns := func() any { if alTruthy(alHead(ok)) { return xaAirModFuncs(m) }; return func() any { panic(xaAirDrvJoinErrs(nth(1, ok), "")) }() }()
	infos := alPut(alPut(alPut(map[any]any{}, "rt_wasm_oob_trap", []any{0}), "rt_wasm_stack_trap", []any{0}), "__wasm_chk16_off", []any{2})
	mc := alPut(alPut(map[any]any{}, "nogc", map[any]any{}), "fns", infos)
	chk := nth(1, xaBeWasmStubBody("__wasm_chk16_off", mc))
	return xaObjWasmEmit(
		[]any{
			alCons(alSym("types"), []any{[]any{nil, []any{126}}, []any{nil, nil}, []any{[]any{126, 126}, []any{127}}}),
			alCons(alSym("imports"), []any{[]any{"host", "trap", 1}, []any{"host", "unused", 1}}),
			alCons(alSym("funcs"), []any{[]any{2, nil, reverse(chk)}, xaBeWasmSimdFn(alHead(fns), 0, 0, mc)}),
			alCons(alSym("memory"), []any{19, 19}),
			alCons(alSym("globals"), xaBeWasmGlobals(1245184, 0, 0, mc)),
			alCons(alSym("exports"), []any{[]any{"check", 0, 3}, []any{"memory", 2, 0}}),
		},
	)
}

// Use the production shaker and emitter for raw SIMD tests that require exact runtime fallbacks.
// local
// !caps: (!io !fs-ro !exec !try !jit)
func xaBeWasmFpxFixtureBytes(src any) any {
	parsed := xaAirParseStr(src)
	raw := func() any { if alTruthy(xaAirErrP(parsed)) { return func() any { panic(alTail(parsed)) }() }; return alTail(parsed) }()
	verified := xaAirM4bRequireVerified(xaAirVerifyModOpts(raw, true))
	td := xaTgtLookup("wasm32-unknown-unknown")
	p := xaObjPrepLmod(
		[]any{
			[]any{alSym("extern-c"), alSym("dummy"), "dummy", nil, alSym("->"), alSym("i64")},
			[]any{alSym("def"), alSym("noop"), nil, alSym("!ffi"), []any{alSym("dummy")}},
		},
		td,
		nil,
		"",
		nil,
		nil,
		"all",
		true,
		nil,
		nil,
		nil,
		nil,
	)
	prepared := nth(1, p)
	m := xaAirMkMod(
		"fixture",
		xaAirModData(prepared),
		xaAppendFast(xaAirModFuncs(raw), xaAirModFuncs(prepared)),
		alCons("privileged", xaAirModAttrs(prepared)),
	)
	return xaBeWasmCompileMod(
		nth(0, p),
		m,
		nth(2, p),
		nth(3, p),
		nth(4, p),
		nil,
		"",
		nil,
		nth(6, p),
		td,
		65536,
	)
}

// Write the signed-dot encoding fixture or a full-runtime FP regression fixture.
// !caps: (!io !fs !exec !try !jit)
func xaBeWasmSdotFixtureCli() any {
	args := xaObjCliAfterDd(sysArgv())
	src := readFile(alHead(args))
	xaObjWriteFile(
		nth(1, args),
		func() any { if alTruthy(nth(2, args)) { return xaBeWasmFpxFixtureBytes(src) }; return xaBeWasmSdotFixtureBytes(src) }(),
	)
	return 0
}

// Resolve and validate wasm32 linear-memory limits and import mode, returning `(list init-pages max-pages import-p)`.
// The maximum must hold the static image plus the startup heap (xa-be-wasm-init-heap-pages), and an imported memory
// owns the `env.memory` import name, which no function import of `imports` may reuse (the module could never link).
// Placed in this shard to keep xa_be_wasm.aln below the 3,000-line file cap.
func xaBeWasmMemPlan(imagePages any, wasi any, imports any, mc any) any {
	rawMax := xaBeWasmO(mc, "max-pages")
	maxPages := func() any { if numberp(rawMax) { return rawMax }; return xaBeWasmMaxPages() }()
	_mchk := func() any { if ((maxPages < 1) || (maxPages > 65536)) { return func() any { panic(alCat("xa-be-wasm: invalid max-pages ", alStr(maxPages), " (expected 1..65536)")) }() }; return true }()
	impMem := (!(xaBeWasmO(mc, "import-memory") == nil))
	_ichk := func() any { if (alTruthy(impMem) && alTruthy(wasi)) { return func() any { panic("xa-be-wasm: --wasm-import-memory is only supported on wasm32-web (wasm32-unknown-unknown)") }() }; return true }()
	_cchk := func() any { if (alTruthy(impMem) && alTruthy(xaBeWasmEnvImportP(imports, "memory"))) { return func() any { panic(alCat("xa-be-wasm: --wasm-import-memory reserves the env.memory import, but extern-c symbol ", "\"memory\" also imports env.memory (rename the extern-c symbol)")) }() }; return true }()
	rawMin := xaBeWasmO(mc, "min-pages")
	minPages := func() any {
		if numberp(rawMin) {
			return rawMin
		} else if (maxPages < 128) {
			return maxPages
		} else {
			return 128
		}
	}()
	_nchk := func() any { if ((minPages < 1) || (minPages > maxPages)) { return func() any { panic(alCat("xa-be-wasm: min-pages (", alStr(minPages), ") exceeds max-pages (", alStr(maxPages), ")")) }() }; return true }()
	initPages := func() any { if (imagePages > minPages) { return imagePages }; return minPages }()
	heapPages := xaBeWasmInitHeapPages(mc)
	needPages := alWrap((imagePages + heapPages))
	if alTruthy(func() any { if (heapPages == 0) { return (imagePages > maxPages) }; return (imagePages >= maxPages) }()) {
		panic(alCat("xa-be-wasm: static image (", alStr(imagePages), " pages) meets or exceeds wasm32 memory maximum (", alStr(maxPages), " pages)"))
	} else if (needPages > maxPages) {
		panic(alCat("xa-be-wasm: wasm32 memory maximum (", alStr(maxPages), " pages) cannot hold the static image (", alStr(imagePages), " pages) plus the runtime startup heap; it needs at least ", alStr(needPages), " pages"))
	} else {
		return []any{initPages, maxPages, impMem}
	}
}

// Whole 64 KiB pages the runtime maps above the static image while it starts (rt_init_main_tc): the --gc-size
// nursery and the 135168-byte symbol table (0 when proven zero-heap & zero-syms).
func xaBeWasmInitHeapPages(mc any) any {
	caps := alGet(mc, "caps")
	if ((!(caps == nil)) && (alGet(caps, "uses-heap") == nil) && (alGet(caps, "uses-syms") == nil)) {
		return 0
	} else {
		nb := xaBeWasmMg(mc, "nursery")
		return alDiv(alWrap((alWrap((func() any { if numberp(nb) { return nb }; return 4194304 }() + 135168)) + 65535)), 65536)
	}
}

// True when an import entry of `imps` (`(module field ...)`) is `env.<field>`.
func xaBeWasmEnvImportP(imps any, field any) any {
	if (imps == nil) {
		return nil
	} else if (alEqual(nth(0, alHead(imps)), "env") && alEqual(nth(1, alHead(imps)), field)) {
		return true
	} else {
		return xaBeWasmEnvImportP(alTail(imps), field)
	}
}

// Scan one forward unresolved Wasm body for direct call/ref targets (`call`/`return_call`/`ref.func`/`tbr`),
// data-label placeholders (`a32`/`a64`), and lazy thunk-slot placeholders (`tslot`).
func xaBeWasmScanRecBody(xs any, oobFidx any, tgs any, refs any, tns any) any {
	if (xs == nil) {
		return []any{tgs, refs, tns}
	} else if pairp(alHead(xs)) {
		h := alHead(alHead(xs))
		if (alEq(h, alSym("a32")) || alEq(h, alSym("a64"))) {
			return xaBeWasmScanRecBody(alTail(xs), oobFidx, tgs, alCons(nth(1, alHead(xs)), refs), tns)
		} else if alEq(h, alSym("tslot")) {
			return xaBeWasmScanRecBody(alTail(xs), oobFidx, tgs, refs, alCons(nth(1, alHead(xs)), tns))
		} else if alEq(h, alSym("tbr")) {
			return xaBeWasmScanRecBody(alTail(xs), oobFidx, alCons(oobFidx, tgs), refs, tns)
		} else {
			return xaBeWasmScanRecBody(alTail(xs), oobFidx, tgs, refs, tns)
		}
	} else if ((alHead(xs) == 16) || (alHead(xs) == 18) || (alHead(xs) == 210)) {
		r := xaObjWasmPpUleb(alTail(xs), 0, 1)
		return xaBeWasmScanRecBody(alTail(r), oobFidx, alCons(alHead(r), tgs), refs, tns)
	} else {
		return xaBeWasmScanRecBody(
			alHead(xaObjWasmPpCopyImm(alHead(xs), alTail(xs), nil)),
			oobFidx,
			tgs,
			refs,
			tns,
		)
	}
}

// Scan all pre-finished records starting at index `idx`, building `(list callmap refmap tslotmap)`.
func xaBeWasmScanRecs(recs any, idx any, oobFidx any, cmap any, rmap any, tmap any) any {
	if (recs == nil) {
		return []any{cmap, rmap, tmap}
	} else {
		sr := xaBeWasmScanRecBody(reverse(nth(4, alHead(recs))), oobFidx, nil, nil, nil)
		return xaBeWasmScanRecs(
			alTail(recs),
			alWrap((idx + 1)),
			oobFidx,
			alPut(cmap, idx, nth(0, sr)),
			alPut(rmap, idx, nth(1, sr)),
			alPut(tmap, idx, nth(2, sr)),
		)
	}
}

// First non-label opcode in a forward data block, or -1 if none.
// local
func xaBeWasmBlkFirstOp(ins any) any {
	if (ins == nil) {
		return -1
	} else if (alHead(alHead(ins)) == 0) {
		return xaBeWasmBlkFirstOp(alTail(ins))
	} else {
		return alHead(alHead(ins))
	}
}

// Finalize one reversed data block with its leading align directives, enforcing align8 before quad/zero payloads.
// local
func xaBeWasmFinalizeBlk(alRev any, bodyRev any) any {
	body := reverse(bodyRev)
	fop := xaBeWasmBlkFirstOp(body)
	if pairp(alRev) {
		return xaAppendFast(reverse(alRev), body)
	} else if ((fop == 46) || (fop == 47) || (fop == 49)) {
		return alCons([]any{50}, body)
	} else {
		return body
	}
}

// True when reversed block body `body` contains any data payload op (anything other than label/align8/align16).
// local
func xaBeWasmBodyHasPayloadP(body any) any {
	if (body == nil) {
		return nil
	} else {
		op := alHead(alHead(body))
		if ((op == 0) || (op == 50) || (op == 51)) {
			return xaBeWasmBodyHasPayloadP(alTail(body))
		} else {
			return true
		}
	}
}

// Split normalized data IR into atomic `(list labels insts)` blocks, keeping `rt_static_roots_start..end` contiguous.
// Fails closed if any data payload appears without a preceding label.
func xaBeWasmSplitDataBlocks(ins any, al any, lbls any, body any, inRoots any, acc any) any {
	if (ins == nil) {
		if (pairp(body) && (lbls == nil)) {
			panic("xa-be-wasm-split-data-blocks: unlabeled data item")
		} else {
			return reverse(func() any { if pairp(lbls) { return alCons([]any{lbls, xaBeWasmFinalizeBlk(al, body)}, acc) }; return acc }())
		}
	} else {
		x := alHead(ins)
		op := alHead(x)
		if alTruthy(inRoots) {
			lbls1 := func() any { if (op == 0) { return alCons(nth(1, x), lbls) }; return lbls }()
			body1 := alCons(x, body)
			if ((op == 0) && alEqual(nth(1, x), "rt_static_roots_end")) {
				return xaBeWasmSplitDataBlocks(
					alTail(ins),
					nil,
					nil,
					nil,
					nil,
					alCons([]any{lbls1, xaBeWasmFinalizeBlk(al, body1)}, acc),
				)
			} else {
				return xaBeWasmSplitDataBlocks(alTail(ins), al, lbls1, body1, true, acc)
			}
		} else if ((op == 50) || (op == 51)) {
			if alTruthy(xaBeWasmBodyHasPayloadP(body)) {
				if (lbls == nil) {
					panic("xa-be-wasm-split-data-blocks: unlabeled data item")
				} else {
					return xaBeWasmSplitDataBlocks(
						alTail(ins),
						[]any{x},
						nil,
						nil,
						nil,
						alCons([]any{lbls, xaBeWasmFinalizeBlk(al, body)}, acc),
					)
				}
			} else if pairp(body) {
				return xaBeWasmSplitDataBlocks(alTail(ins), al, lbls, alCons(x, body), nil, acc)
			} else {
				return xaBeWasmSplitDataBlocks(alTail(ins), alCons(x, al), lbls, body, nil, acc)
			}
		} else if (op == 0) {
			nm := nth(1, x)
			if alEqual(nm, "rt_static_roots_start") {
				if (pairp(body) && (lbls == nil)) {
					panic("xa-be-wasm-split-data-blocks: unlabeled data item")
				} else {
					acc1 := func() any { if pairp(lbls) { return alCons([]any{lbls, xaBeWasmFinalizeBlk(al, body)}, acc) }; return acc }()
					return xaBeWasmSplitDataBlocks(
						alTail(ins),
						func() any { if pairp(body) { return nil }; return al }(),
						[]any{nm},
						[]any{x},
						true,
						acc1,
					)
				}
			} else if alTruthy(xaBeWasmBodyHasPayloadP(body)) {
				if (lbls == nil) {
					panic("xa-be-wasm-split-data-blocks: unlabeled data item")
				} else {
					return xaBeWasmSplitDataBlocks(
						alTail(ins),
						nil,
						[]any{nm},
						[]any{x},
						nil,
						alCons([]any{lbls, xaBeWasmFinalizeBlk(al, body)}, acc),
					)
				}
			} else {
				return xaBeWasmSplitDataBlocks(alTail(ins), al, alCons(nm, lbls), alCons(x, body), nil, acc)
			}
		} else if (lbls == nil) {
			panic(alCat("xa-be-wasm-split-data-blocks: unlabeled data item op ", alStr(op)))
		} else {
			return xaBeWasmSplitDataBlocks(alTail(ins), al, lbls, alCons(x, body), nil, acc)
		}
	}
}

// True when any label in `lbls` is present in `ref`.
// local
func xaBeWasmBlkLiveP(lbls any, ref any) any {
	if (lbls == nil) {
		return nil
	} else if (!(alGet(ref, alHead(lbls)) == nil)) {
		return true
	} else {
		return xaBeWasmBlkLiveP(alTail(lbls), ref)
	}
}

// Collect quad-label references from every block in `blks` that is currently live in `ref`.
// local
func xaBeWasmFilterBlksRefs(blks any, ref any) any {
	if (blks == nil) {
		return ref
	} else {
		b := alHead(blks)
		return xaBeWasmFilterBlksRefs(
			alTail(blks),
			func() any { if alTruthy(xaBeWasmBlkLiveP(alHead(b), ref)) { return xaBeWasmCollectDataRefs(nth(1, b), ref) }; return ref }(),
		)
	}
}

// Flatten instructions of all live blocks in `blks` in original emission order.
func xaBeWasmFlattenLiveBlks(blks any, ref any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		return xaBeWasmFlattenLiveBlks(
			alTail(blks),
			ref,
			func() any { if alTruthy(xaBeWasmBlkLiveP(alHead(b), ref)) { return xaRevPrepend(nth(1, b), acc) }; return acc }(),
		)
	}
}

// Insert every string in `xs` into label-set map `m`.
// local
func xaBeWasmPutLbls(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xaBeWasmPutLbls(alTail(xs), alPut(m, alHead(xs), true))
	}
}

// Add all data-label references of reachable function indices `ks` from `rmap` into `ref`.
// local
func xaBeWasmAddFidxRefs(ks any, rmap any, ref any) any {
	if (ks == nil) {
		return ref
	} else {
		return xaBeWasmAddFidxRefs(alTail(ks), rmap, xaBeWasmPutLbls(alGet(rmap, alHead(ks)), ref))
	}
}

// Compute least-fixpoint data reachability across `rt-blks`, `raw-blks`, `fnclos`, and `strs`.
// local
func xaBeWasmDataFix(mod any, funord any, strord any, rtBlks any, rawBlks any, ref any) any {
	ref1 := xaBeWasmFilterBlksRefs(rtBlks, ref)
	ref2 := xaBeWasmFilterBlksRefs(rawBlks, ref1)
	usedClos := xaBeWasmUsedFnclos(funord, mod, ref2, nil)
	usedStrs := xaBeWasmUsedStrs(strord, mod, ref2, nil)
	ref3 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataFnclos(usedClos, mod, nil))), ref2)
	ref4 := xaBeWasmCollectDataRefs(xaNormInsts(reverse(xaEmitDataStrs(usedStrs, mod, nil))), ref3)
	if (alLen(ref4) > alLen(ref)) {
		return xaBeWasmDataFix(mod, funord, strord, rtBlks, rawBlks, ref4)
	} else {
		return []any{ref4, usedStrs, usedClos}
	}
}

// Collect all lazy thunk-slot function names referenced by reachable function indices `ks` via `tmap`.
// local
func xaBeWasmAddFidxThunks(ks any, tmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaBeWasmAddFidxThunks(alTail(ks), tmap, xaRevPrepend(alGet(tmap, alHead(ks)), acc))
	}
}

// Scan closure-thunk bodies for newly reached function names `fnms`, threading `(list seen-th ord-rev tgs refs)`.
// local
func xaBeWasmScanThunksList(fnms any, mc3 any, oobFidx any, seenTh any, ordRev any, tgs any, refs any) any {
	if (fnms == nil) {
		return []any{seenTh, ordRev, tgs, refs}
	} else {
		fnm := alHead(fnms)
		if ((fnm == nil) || (!(alGet(seenTh, fnm) == nil))) {
			return xaBeWasmScanThunksList(alTail(fnms), mc3, oobFidx, seenTh, ordRev, tgs, refs)
		} else {
			sr := xaBeWasmScanRecBody(reverse(xaBeWasmThunkBody(fnm, mc3)), oobFidx, tgs, refs, nil)
			return xaBeWasmScanThunksList(
				xaAppendFast(nth(2, sr), alTail(fnms)),
				mc3,
				oobFidx,
				alPut(seenTh, fnm, true),
				alCons(fnm, ordRev),
				nth(0, sr),
				nth(1, sr),
			)
		}
	}
}

// Map reachable data labels `ks` that name code labels to their AIR function names onto `acc`.
// local
func xaBeWasmCodeLblsToFnms(ks any, mc3 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		fnm := xaBeWasmCodeLblName(alHead(ks), mc3)
		return xaBeWasmCodeLblsToFnms(
			alTail(ks),
			mc3,
			func() any { if (fnm == nil) { return acc }; return alCons(fnm, acc) }(),
		)
	}
}

// Filter `tgs` to function indices not yet present in `seen`.
// local
func xaBeWasmUnseenTgs(tgs any, seen any, acc any) any {
	if (tgs == nil) {
		return acc
	} else if (!(alGet(seen, alHead(tgs)) == nil)) {
		return xaBeWasmUnseenTgs(alTail(tgs), seen, acc)
	} else {
		return xaBeWasmUnseenTgs(alTail(tgs), seen, alCons(alHead(tgs), acc))
	}
}

// Iterate joint function + data + lazy closure-thunk reachability to a fixed point.
// local
func xaBeWasmJointLoop(roots any, seen any, seenTh any, ordRev any, ref any, cmap any, rmap any, tmap any, mod any, funord any, strord any, rtBlks any, rawBlks any, mc3 any, oobFidx any) any {
	seen1 := xaObjWasmPpReach(roots, cmap, seen)
	ks := mapKeys(seen1)
	ref1 := xaBeWasmAddFidxRefs(ks, rmap, ref)
	df := xaBeWasmDataFix(mod, funord, strord, rtBlks, rawBlks, ref1)
	ref2 := nth(0, df)
	thCands := xaBeWasmCodeLblsToFnms(mapKeys(ref2), mc3, xaBeWasmAddFidxThunks(ks, tmap, nil))
	tr := xaBeWasmScanThunksList(thCands, mc3, oobFidx, seenTh, ordRev, nil, nil)
	seenTh2 := nth(0, tr)
	ordRev2 := nth(1, tr)
	newTgs := xaBeWasmUnseenTgs(nth(2, tr), seen1, nil)
	ref3 := xaBeWasmPutLbls(nth(3, tr), ref2)
	if (pairp(newTgs) || (alLen(ref3) > alLen(ref2)) || (alLen(seenTh2) > alLen(seenTh))) {
		return xaBeWasmJointLoop(
			newTgs,
			seen1,
			seenTh2,
			ordRev2,
			ref3,
			cmap,
			rmap,
			tmap,
			mod,
			funord,
			strord,
			rtBlks,
			rawBlks,
			mc3,
			oobFidx,
		)
	} else {
		return []any{seen1, ref3, nth(1, df), nth(2, df), reverse(ordRev2)}
	}
}

// Allocate final closure table slots 1..N in deterministic order for all surviving reached thunks.
// local
func xaBeWasmAllocThunks(fnms any, mc any) any {
	if (fnms == nil) {
		return mc
	} else {
		return xaBeWasmAllocThunks(alTail(fnms), alTail(xaBeWasmThunkSlot(alHead(fnms), mc)))
	}
}

// Filter public export names to functions whose static closure label is already live in `ref-final`.
// local
func xaBeWasmFilterLiveExports(names any, mod any, refFinal any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fname := alHead(names)
		frec := alTail(xaSbGet(fname, xaCmodXcmfuns(mod)))
		clbl := xaCloLblOf(alHead(frec), fname, mod)
		return xaBeWasmFilterLiveExports(
			alTail(names),
			mod,
			refFinal,
			func() any { if (!(alGet(refFinal, clbl) == nil)) { return alCons(fname, acc) }; return acc }(),
		)
	}
}

// Emit zero-initialized 8-byte slots for `xsym_*` / `xq_*` so the active data segment skips the zero run.
// local
func xaBeWasmEmitZeroSlots(ents any, pfx any, mod any, acc any) any {
	if (ents == nil) {
		return acc
	} else {
		return xaBeWasmEmitZeroSlots(
			alTail(ents),
			pfx,
			mod,
			xaAsm(acc, label(xaObjSym(pfx, alHead(alHead(ents)), mod)), quadData(0)),
		)
	}
}

// Emit a packed byte blob of `(u32-le len, raw bytes)` entries for startup symbol or BigInt loops.
// local
func xaBeWasmEmitPackedBlob(ents any, acc any) any {
	if (ents == nil) {
		return acc
	} else {
		s := alTail(alHead(ents))
		n := alLen(s)
		b0 := (n & 255)
		b1 := (alShr(n, 8) & 255)
		b2 := (alShr(n, 16) & 255)
		b3 := (alShr(n, 24) & 255)
		hdr := bytesConcat([]any{bytesByte(b0), bytesByte(b1), bytesByte(b2), bytesByte(b3)})
		return xaBeWasmEmitPackedBlob(alTail(ents), alCons([]any{48, s}, alCons([]any{48, hdr}, acc)))
	}
}

// Build the globals/slots/blobs prefix `d7` for live BigInts, quotes, symbols, static-quote DAGs, and mutable globals.
// local
func xaBeWasmBuildD7(mod any, lbigs any, lquos any, lsyms any, qbss any, qdata any) any {
	d0a := func() any {
		__th_1 := xaAsm(nil, label("xa_user_globals_start"), label("xa_const_globals_start"))
		__th_2 := xaAsmLbl("xa_wasm_big_slots_start", __th_1)
		__th_3 := xaBeWasmEmitZeroSlots(lbigs, "xbig_", mod, __th_2)
		__th_4 := xaBeWasmEmitZeroSlots(lquos, "xq_", mod, __th_3)
		__th_5 := xaAsmLbl("xa_wasm_sym_slots_start", __th_4)
		return xaBeWasmEmitZeroSlots(lsyms, "xsym_", mod, __th_5)
	}()
	d0b := func() any { if (qbss == nil) { return d0a }; return xaAppendFast(qbss, d0a) }()
	d0 := func() any {
		__th_1 := d0b
		__th_2 := xaAsmLbl("xa_const_globals_end", __th_1)
		__th_3 := xaAsmLbl("xa_mut_globals_start", __th_2)
		__th_4 := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod)), mod, __th_3)
		__th_5 := xaAsmLbl("xa_mut_globals_end", __th_4)
		return xaAsmLbl("xa_user_globals_end", __th_5)
	}()
	d1 := func() any { if (lsyms == nil) { return d0 }; return alCons([]any{50}, xaBeWasmEmitPackedBlob(lsyms, xaAsm(d0, label("xa_wasm_sym_blob")))) }()
	d2 := func() any { if (lbigs == nil) { return d1 }; return alCons([]any{50}, xaBeWasmEmitPackedBlob(lbigs, xaAsm(d1, label("xa_wasm_big_blob")))) }()
	if (qdata == nil) {
		return d2
	} else {
		return xaAppendFast(qdata, d2)
	}
}

// Build `xa_exports_table` (only for live static closures) and `xa_prof_table` strictly when referenced in `ref-final`.
// local
func xaBeWasmBuildTailRev(mod any, refFinal any) any {
	t0 := func() any {
		if (alGet(refFinal, "xa_exports_table") == nil) {
			return nil
		} else {
			__th_1 := xaAsm(nil, label("xa_exports_table"))
			__th_2 := xaEmitDataExportsBody(
				xaBeWasmFilterLiveExports(xaExportNamesFor(mod), mod, refFinal, nil),
				mod,
				__th_1,
			)
			return xaEmitExportsTermOnto(__th_2)
		}
	}()
	if (alGet(refFinal, "xa_prof_table") == nil) {
		return t0
	} else {
		return xaEmitDataProfTable(mod, t0)
	}
}

// True when data label `nm` belongs to a strictly immutable, read-only static constant family safe to deduplicate.
// local
func xaBeWasmImmLblP(nm any) any {
	return alAnd(
		stringp(nm),
		func() any {
			return alOr(
				stringEqAt(nm, 0, "xstr_"),
				func() any {
					return alOr(
						stringEqAt(nm, 0, "xsymn_"),
						func() any {
							return alOr(
								stringEqAt(nm, 0, "xbign_"),
								func() any {
									return alOr(
										stringEqAt(nm, 0, "xen_"),
										func() any {
											return alOr(
												stringEqAt(nm, 0, "xbw_df64_"),
												func() any {
													return alOr(stringEqAt(nm, 0, "xbw_qsf64_"), func() any { return stringEqAt(nm, 0, "xbw_dtv_") })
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

// Collect pure payload ops (`46`/`48`/`49`) immediately following an immutable label, returning `(list ok? payload rest)`.
// local
func xaBeWasmDedupTake(xs any, acc any) any {
	if (xs == nil) {
		return []any{(!(acc == nil)), reverse(acc), nil}
	} else {
		op := alHead(alHead(xs))
		if ((op == 0) || (op == 50) || (op == 51)) {
			return []any{(!(acc == nil)), reverse(acc), xs}
		} else if ((op == 46) || (op == 48) || (op == 49)) {
			return xaBeWasmDedupTake(alTail(xs), alCons(alHead(xs), acc))
		} else {
			return []any{nil, nil, xs}
		}
	}
}

// Deduplicate identical immutable static data blobs in normalized forward data IR `xs`, returning `(cons new-xs aliases)`.
func xaBeWasmDedupLoop(xs any, pendAl any, seen any, aliases any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), aliases)
	} else {
		x := alHead(xs)
		op := alHead(x)
		if ((op == 50) || (op == 51)) {
			return xaBeWasmDedupLoop(alTail(xs), op, seen, aliases, alCons(x, acc))
		} else if ((op == 0) && alTruthy(xaBeWasmImmLblP(nth(1, x)))) {
			lbl := nth(1, x)
			tk := xaBeWasmDedupTake(alTail(xs), nil)
			if (!(alTruthy(nth(0, tk)))) {
				return xaBeWasmDedupLoop(alTail(xs), 0, seen, aliases, alCons(x, acc))
			} else {
				al := func() any {
					if (pendAl > 0) {
						return pendAl
					} else if alTruthy(stringEqAt(lbl, 0, "xstr_")) {
						return 50
					} else {
						return 0
					}
				}()
				key := formatSexp(alCons(al, nth(1, tk)))
				canon := alGet(seen, key)
				if (canon == nil) {
					return xaBeWasmDedupLoop(
						nth(2, tk),
						0,
						alPut(seen, key, lbl),
						aliases,
						xaRevPrepend(nth(1, tk), alCons(x, acc)),
					)
				} else {
					return xaBeWasmDedupLoop(nth(2, tk), 0, seen, alPut(aliases, lbl, canon), acc)
				}
			}
		} else {
			return xaBeWasmDedupLoop(alTail(xs), 0, seen, aliases, alCons(x, acc))
		}
	}
}

// Bind deduplicated alias labels in `aliases` to their canonical label addresses in `amap`.
// local
func xaBeWasmApplyAliases(ks any, aliases any, amap any) any {
	if (ks == nil) {
		return amap
	} else {
		lbl := alHead(ks)
		a := alGet(amap, alGet(aliases, lbl))
		return xaBeWasmApplyAliases(
			alTail(ks),
			aliases,
			func() any { if (a == nil) { return amap }; return alPut(amap, lbl, a) }(),
		)
	}
}

// Jointly shake wasm32 functions, runtime `.data`, pooled raw data, static closures, and interned strings.
// Deduplicates identical immutable static data blobs and returns `(list segs amap ffi-base ffi-limit mmap-base mc4 live-seen)`.
func xaBeWasmLayoutDataShaken(preRecs any, nimp any, exportFidxs any, bcloRefs any, mc3 any) any {
	mod := alGet(mc3, "cmod")
	oobFidx := xaBeWasmFidx("rt_wasm_oob_trap", mc3)
	sr := xaBeWasmScanRecs(preRecs, nimp, oobFidx, map[any]any{}, map[any]any{}, map[any]any{})
	rtBlks := xaBeWasmSplitDataBlocks(xaNormInsts(xaBeWasmRtData(bcloRefs)), nil, nil, nil, nil, nil)
	owndata := xaBeWasmOwnData()
	d7 := xaBeWasmBuildD7(
		mod,
		alGet(mc3, "live-bigs"),
		alGet(mc3, "live-quos"),
		alGet(mc3, "live-syms"),
		alGet(mc3, "qs-bss"),
		alGet(mc3, "qs-data"),
	)
	rawBlks := xaBeWasmSplitDataBlocks(
		xaNormInsts(xaAirPoolRawData(xaCmodXcmdata(mod))),
		nil,
		nil,
		nil,
		nil,
		nil,
	)
	baseRef := func() any {
		__th_1 := alPut(alPut(alPut(map[any]any{}, "rt_static_roots_start", true), "rt_str_empty", true), "rt_semi_size", true)
		__th_2 := xaBeWasmCollectDataRefs(owndata, __th_1)
		return xaBeWasmCollectDataRefs(xaNormInsts(reverse(d7)), __th_2)
	}()
	jf := xaBeWasmJointLoop(
		exportFidxs,
		map[any]any{},
		map[any]any{},
		nil,
		baseRef,
		nth(0, sr),
		nth(1, sr),
		nth(2, sr),
		mod,
		xaCmodXcmfunord(mod),
		reverse(xaCmodXcmstrord(mod)),
		rtBlks,
		rawBlks,
		mc3,
		oobFidx,
	)
	liveSeen := nth(0, jf)
	refFinal := nth(1, jf)
	mc3b := xaBeWasmAllocThunks(nth(4, jf), mc3)
	tailRev := xaBeWasmBuildTailRev(mod, refFinal)
	rtdata := xaBeWasmFlattenLiveBlks(rtBlks, refFinal, nil)
	rawKept := xaBeWasmFlattenLiveBlks(rawBlks, refFinal, nil)
	ownKept := func() any { if alTruthy(alGet(mc3b, "mcu-nogc")) { return xaBeWasmShakeOwnData(owndata, refFinal, pairp(alGet(mc3b, "thunk-ord")), nil) }; return owndata }()
	udata := func() any {
		__th_1 := d7
		__th_2 := xaEmitDataStrs(nth(2, jf), mod, __th_1)
		__th_3 := xaRevPrepend(rawKept, __th_2)
		__th_4 := xaEmitDataFnclos(nth(3, jf), mod, __th_3)
		__th_5 := xaRevPrepend(reverse(tailRev), __th_4)
		__th_6 := reverse(__th_5)
		return xaNormInsts(__th_6)
	}()
	dataRaw := xaAppendFast(rtdata, xaAppendFast(udata, ownKept))
	dd := xaBeWasmDedupLoop(dataRaw, 0, map[any]any{}, map[any]any{}, nil)
	dataAll := alHead(dd)
	daliases := alTail(dd)
	base := xaBeWasmDataBase(mc3b)
	p1 := xaBeWasmDataPass1(dataAll, base, map[any]any{})
	ffiBase := xaBeWasmAlign(
		func() any { if alTruthy(alGet(mc3b, "mcu-nogc")) { return alWrap((alHead(p1) + 4096)) }; return alHead(p1) }(),
		65536,
	)
	ffiLimit := (ffiBase + xaBeWasmFfiSize(mc3b))
	mmapBase := ffiLimit
	amap0 := xaBeWasmApplyAliases(mapKeys(daliases), daliases, alTail(p1))
	amap := func() any {
		__th_1 := amap0
		__th_2 := xaBeWasmMput("rt_wasm_scratch_cells", xaBeWasmScratch(mc3b), __th_1)
		__th_3 := xaBeWasmMput("rt_wasm_mmap_base", mmapBase, __th_2)
		__th_4 := xaBeWasmMput("rt_wasm_ffi_base", ffiBase, __th_3)
		return xaBeWasmMput("rt_wasm_ffi_limit", ffiLimit, __th_4)
	}()
	p2 := xaBeWasmDataPass2(dataAll, base, amap, mc3b, nil)
	segs := xaBeWasmSegments(reverse(alHead(p2)), base)
	return []any{segs, amap, ffiBase, ffiLimit, mmapBase, alTail(p2), liveSeen}
}

// Map every user function label (flbl and clbl) in `fn-lbl-map` back to its AIR function name.
// local
func xaBeWasmUfnLblRev(flm any, ks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		nm := alHead(ks)
		h := alGet(flm, nm)
		if (h == nil) {
			return xaBeWasmUfnLblRev(flm, alTail(ks), m)
		} else {
			m1 := func() any { if stringp(nth(0, h)) { return alPut(m, nth(0, h), nm) }; return m }()
			m2 := func() any { if stringp(nth(1, h)) { return alPut(m1, nth(1, h), nm) }; return m1 }()
			return xaBeWasmUfnLblRev(flm, alTail(ks), m2)
		}
	}
}

// Resolve an AIR callee or label string `s` to a user function name in `ufn-set`, or nil.
// local
func xaBeWasmUfnResolve(s any, ufnSet any, lblRev any) any {
	if (!stringp(s)) {
		return nil
	} else if (!(alGet(ufnSet, s) == nil)) {
		return s
	} else {
		hit := alGet(lblRev, s)
		if (stringp(hit) && (!(alGet(ufnSet, hit) == nil))) {
			return hit
		} else {
			return nil
		}
	}
}

// Collect user function names referenced by instructions `i..n-1` of a block.
// local
func xaBeWasmUfnScanInsts(insts any, i any, n any, ufnSet any, lblRev any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		cand := func() any {
			if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "h.clo.new")) {
				return xaAirVCalleeName(args)
			} else if alEqual(op, "l.sym.addr") {
				return alStr(xaAirVOpArg1(alHead(args)))
			} else {
				return nil
			}
		}()
		hit := func() any { if (cand == nil) { return nil }; return xaBeWasmUfnResolve(cand, ufnSet, lblRev) }()
		return xaBeWasmUfnScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			ufnSet,
			lblRev,
			func() any { if (hit == nil) { return acc }; return alCons(hit, acc) }(),
		)
	}
}

// Collect user function names referenced by blocks `bi..nb-1` (instructions and terminators).
// local
func xaBeWasmUfnScanBlks(blks any, bi any, nb any, ufnSet any, lblRev any, acc any) any {
	if (bi >= nb) {
		return acc
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		a1 := xaBeWasmUfnScanInsts(insts, 0, xaAirVNinsts(insts), ufnSet, lblRev, acc)
		tm := xaAirBlkTerm(b)
		op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		hit := func() any { if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) { return xaBeWasmUfnResolve(xaAirVCalleeName(xaAirTermArgs(tm)), ufnSet, lblRev) }; return nil }()
		return xaBeWasmUfnScanBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			ufnSet,
			lblRev,
			func() any { if (hit == nil) { return a1 }; return alCons(hit, a1) }(),
		)
	}
}

// Worklist DFS marking every user function transitively reachable from `wl`.
// local
func xaBeWasmUfnReach(wl any, seen any, fnMap any, ufnSet any, lblRev any) any {
	if (wl == nil) {
		return seen
	} else if (!(alGet(seen, alHead(wl)) == nil)) {
		return xaBeWasmUfnReach(alTail(wl), seen, fnMap, ufnSet, lblRev)
	} else {
		nm := alHead(wl)
		f := alGet(fnMap, nm)
		blks := func() any { if (f == nil) { return nil }; return xaAirFnBlocks(f) }()
		refs := func() any { if (blks == nil) { return nil }; return xaBeWasmUfnScanBlks(blks, 0, xaAirVNblks(blks), ufnSet, lblRev, nil) }()
		return xaBeWasmUfnReach(xaRevPrepend(refs, alTail(wl)), alPut(seen, nm, true), fnMap, ufnSet, lblRev)
	}
}

// Index AIR functions by name into `(cons name->fn name->t)`.
// local
func xaBeWasmIndexFns(fns any, fnM any, setM any) any {
	if (fns == nil) {
		return alCons(fnM, setM)
	} else {
		f := alHead(fns)
		nm := xaAirFnName(f)
		return xaBeWasmIndexFns(alTail(fns), alPut(fnM, nm, f), alPut(setM, nm, true))
	}
}

// Collect export-c Alien target names into root list `acc`.
// local
func xaBeWasmExpTargets(exps any, acc any) any {
	if (exps == nil) {
		return acc
	} else {
		return xaBeWasmExpTargets(alTail(exps), alCons(xaFfiExpAlienFn(alHead(exps)), acc))
	}
}

// Filter AIR functions to those marked in `seen`, preserving module order.
// local
func xaBeWasmFilterAirFns(fns any, seen any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		f := alHead(fns)
		return xaBeWasmFilterAirFns(
			alTail(fns),
			seen,
			func() any { if (alGet(seen, xaAirFnName(f)) == nil) { return acc }; return alCons(f, acc) }(),
		)
	}
}

// Collect callback Alien target names from `cbs` into root list `acc`.
// local
func xaBeWasmCbTargets(cbs any, acc any) any {
	if (cbs == nil) {
		return acc
	} else {
		return xaBeWasmCbTargets(alTail(cbs), alCons(nth(1, alHead(cbs)), acc))
	}
}

// Map every live AIR function name in `kept` to its function code label `flbl` via `fn-lbl-map`.
// local
func xaObjKeptFlbls(kept any, flm any, m any) any {
	if (kept == nil) {
		return m
	} else {
		nm := xaAirFnName(alHead(kept))
		h := alGet(flm, nm)
		return xaObjKeptFlbls(
			alTail(kept),
			flm,
			func() any { if (pairp(h) && stringp(nth(0, h))) { return alPut(m, nth(0, h), true) }; return m }(),
		)
	}
}

// Shake dead user AIR functions from entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` and `ffi-callback`
// targets) before codegen & runtime lowering. Returns `(list shaken-lmod kept-fn-map kept-flbl-map)`.
func xaObjShakeUserLmodPair(lmod any, cmod any, topFn any, fnLblMap any, libP any, exps any, cbs any) any {
	ufns := xaAirModFuncs(lmod)
	idx := xaBeWasmIndexFns(ufns, map[any]any{}, map[any]any{})
	fnM := alHead(idx)
	ufnSet := alTail(idx)
	lblRev := xaBeWasmUfnLblRev(fnLblMap, mapKeys(fnLblMap), map[any]any{})
	r0 := xaBeWasmCbTargets(cbs, xaBeWasmExpTargets(exps, nil))
	r1 := func() any { if (stringp(topFn) && (!(alGet(ufnSet, topFn) == nil))) { return alCons(topFn, r0) }; return r0 }()
	r2 := func() any {
		if alTruthy(libP) {
			return r1
		} else {
			ra := func() any { if (!(alGet(ufnSet, "xa-cli-main") == nil)) { return alCons("xa-cli-main", r1) }; return r1 }()
			if (!(alGet(ufnSet, "main") == nil)) {
				return alCons("main", ra)
			} else {
				return ra
			}
		}
	}()
	seen := xaBeWasmUfnReach(r2, map[any]any{}, fnM, ufnSet, lblRev)
	kept := xaBeWasmFilterAirFns(ufns, seen, nil)
	kflbls := xaObjKeptFlbls(kept, fnLblMap, map[any]any{})
	return []any{
		xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), kept, xaAirModAttrs(lmod)),
		seen,
		kflbls,
	}
}

// Shake dead user AIR functions from Wasm32 entry roots (`main`/`xa-cli-main`, `top-fn`, `export-c` targets) before
// runtime lowering so dead user modules never pull in runtime routines, symbols, or quotes.
func xaBeWasmShakeUserLmod(lmod any, cmod any, topFn any, fnLblMap any, libP any, exps any) any {
	ufns := xaAirModFuncs(lmod)
	idx := xaBeWasmIndexFns(ufns, map[any]any{}, map[any]any{})
	fnM := alHead(idx)
	ufnSet := alTail(idx)
	lblRev := xaBeWasmUfnLblRev(fnLblMap, mapKeys(fnLblMap), map[any]any{})
	r0 := xaBeWasmExpTargets(exps, nil)
	r1 := func() any { if ((!(xaCmodXcmtops(cmod) == nil)) && stringp(topFn) && (!(alGet(ufnSet, topFn) == nil))) { return alCons(topFn, r0) }; return r0 }()
	r2 := func() any {
		if alTruthy(libP) {
			return r1
		} else if (!(alGet(ufnSet, "xa-cli-main") == nil)) {
			return alCons("xa-cli-main", r1)
		} else if (!(alGet(ufnSet, "main") == nil)) {
			return alCons("main", r1)
		} else {
			return r1
		}
	}()
	seen := xaBeWasmUfnReach(r2, map[any]any{}, fnM, ufnSet, lblRev)
	kept := xaBeWasmFilterAirFns(ufns, seen, nil)
	return xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), kept, xaAirModAttrs(lmod))
}

// True when string `s` contains substring `needle`.
// local
func xaBeWasmStrHasP(s any, needle any) any {
	return (stringp(s) && (stringFind(s, needle, 0) >= 0))
}

// Mark all optional subtypes conservatively present (used when a dynamic allocation header is seen).
// local
func xaBeWasmCapsAllSubtypes(m any) any {
	__th_1 := m
	__th_2 := xaBeWasmMput("uses-heap", true, __th_1)
	__th_3 := xaBeWasmMput("has-f64", true, __th_2)
	__th_4 := xaBeWasmMput("has-f32v", true, __th_3)
	__th_5 := xaBeWasmMput("has-f64v", true, __th_4)
	__th_6 := xaBeWasmMput("has-i32v", true, __th_5)
	__th_7 := xaBeWasmMput("has-i64v", true, __th_6)
	__th_8 := xaBeWasmMput("has-u8v", true, __th_7)
	__th_9 := xaBeWasmMput("has-f64s", true, __th_8)
	__th_10 := xaBeWasmMput("has-i64s", true, __th_9)
	__th_11 := xaBeWasmMput("has-slice", true, __th_10)
	__th_12 := xaBeWasmMput("has-map", true, __th_11)
	__th_13 := xaBeWasmMput("has-vec", true, __th_12)
	__th_14 := xaBeWasmMput("has-big", true, __th_13)
	__th_15 := xaBeWasmMput("has-pid", true, __th_14)
	__th_16 := xaBeWasmMput("has-ext-bytes", true, __th_15)
	return xaBeWasmMput("has-mut-bytes", true, __th_16)
}

// Update capability flags from an immediate `l.alloc` / `l.alloc.fill` header word.
// local
func xaBeWasmCapsAllocHdr(opH any, m any) any {
	if (!(alEq(xaAirVOpTag(opH), alSym("imm-i")))) {
		return xaBeWasmCapsAllSubtypes(m)
	} else {
		sub := (xaAirVOpArg1(opH) & 248)
		if (sub == 24) {
			return alPut(alPut(m, "uses-heap", true), "uses-syms", true)
		} else if (sub == 48) {
			return alPut(alPut(m, "uses-heap", true), "has-big", true)
		} else if (sub == 56) {
			return alPut(alPut(m, "uses-heap", true), "has-f64v", true)
		} else if (sub == 72) {
			return alPut(alPut(m, "uses-heap", true), "has-pid", true)
		} else if (sub == 88) {
			return alPut(alPut(m, "uses-heap", true), "has-f32v", true)
		} else if (sub == 104) {
			return alPut(alPut(m, "uses-heap", true), "has-vec", true)
		} else if (sub == 120) {
			return alPut(alPut(alPut(m, "uses-heap", true), "has-f64s", true), "has-f64", true)
		} else if (sub == 136) {
			return alPut(alPut(m, "uses-heap", true), "has-i64v", true)
		} else if (sub == 64) {
			return alPut(alPut(m, "uses-heap", true), "has-ext-bytes", true)
		} else if (sub == 96) {
			return alPut(alPut(m, "uses-heap", true), "has-mut-bytes", true)
		} else if (sub == 152) {
			return alPut(alPut(m, "uses-heap", true), "has-i64s", true)
		} else if (sub == 168) {
			return alPut(alPut(m, "uses-heap", true), "has-map", true)
		} else if (sub == 184) {
			return alPut(alPut(m, "uses-heap", true), "has-i32v", true)
		} else if (sub == 200) {
			return alPut(alPut(m, "uses-heap", true), "has-slice", true)
		} else if (sub == 216) {
			return alPut(alPut(m, "uses-heap", true), "has-f64", true)
		} else if (sub == 248) {
			return alPut(alPut(m, "uses-heap", true), "has-u8v", true)
		} else {
			return alPut(m, "uses-heap", true)
		}
	}
}

// Update capability flags from a runtime callee or builtin-closure target name `nm`.
// local
func xaBeWasmCapsRtName(nm any, m any) any {
	if ((!stringp(nm)) || (!(alTruthy(stringEqAt(nm, 0, "rt_"))))) {
		return m
	} else {
		m0 := func() any {
			if (alTruthy(xaBeWasmRtNogcP(nm)) ||
				alTruthy(stringEqAt(nm, 0, "rt_err_")) ||
				alEqual(nm, "rt_fatal_str") ||
				alEqual(nm, "rt_div_zero") ||
				alEqual(nm, "rt_prim_oob") ||
				alEqual(nm, "rt_sb_stack_err")) {
				return m
			} else {
				return alPut(m, "uses-heap", true)
			}
		}()
		m1 := func() any {
			if (alEqual(nm, "rt_intern_buf") ||
				alEqual(nm, "rt_intern_buf_ptr") ||
				alEqual(nm, "rt_b_string_to_symbol") ||
				alEqual(nm, "rt_b_sym") ||
				alEqual(nm, "rt_str_range_to_sym") ||
				alEqual(nm, "rt_b_slice_to_symbol") ||
				alTruthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
				alEqual(nm, "rt_b_format_program") ||
				alTruthy(xaBeWasmStrHasP(nm, "wire_dec"))) {
				return alPut(m0, "uses-syms", true)
			} else {
				return m0
			}
		}()
		m2 := func() any {
			if (alTruthy(stringEqAt(nm, 0, "rt_arena_")) ||
				alEqual(nm, "rt_b_pmap_vec") ||
				alEqual(nm, "rt_b_pfold") ||
				alEqual(nm, "rt_b_par_run") ||
				alEqual(nm, "rt_b_future") ||
				alEqual(nm, "rt_b_force")) {
				return alPut(m1, "uses-arena", true)
			} else {
				return m1
			}
		}()
		m3 := func() any { if (alTruthy(xaBeWasmStrHasP(nm, "ffi_cleanup")) || alTruthy(xaBeWasmStrHasP(nm, "val_to_cstr"))) { return alPut(m2, "uses-ffi-cleanup", true) }; return m2 }()
		m4 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "f64")) ||
				alTruthy(xaBeWasmStrHasP(nm, "f32")) ||
				alTruthy(xaBeWasmStrHasP(nm, "f16")) ||
				alEqual(nm, "rt_b_sys_wall_seconds") ||
				alTruthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
				alTruthy(xaBeWasmStrHasP(nm, "wire_dec"))) {
				return alPut(m3, "has-f64", true)
			} else {
				return m3
			}
		}()
		m5 := func() any { if (alTruthy(xaBeWasmStrHasP(nm, "f32_vec")) || alTruthy(xaBeWasmStrHasP(nm, "ext_bytes_f32"))) { return alPut(m4, "has-f32v", true) }; return m4 }()
		m6 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "f64_vec")) ||
				alTruthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_dot_batch")) ||
				alTruthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_beam_search")) ||
				alEqual(nm, "rt_b_f32_vec_dot_batch") ||
				alEqual(nm, "rt_b_f32_vec_dot_rows")) {
				return alPut(m5, "has-f64v", true)
			} else {
				return m5
			}
		}()
		m7 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "i32_vec")) ||
				alTruthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_dot_batch"))) {
				return alPut(m6, "has-i32v", true)
			} else {
				return m6
			}
		}()
		m8 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "i64_vec")) ||
				alTruthy(xaBeWasmStrHasP(nm, "ext_bytes_f32_beam_search"))) {
				return alPut(m7, "has-i64v", true)
			} else {
				return m7
			}
		}()
		m9 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "u8_vec")) ||
				alEqual(nm, "rt_b_bytes_from_tvec") ||
				alEqual(nm, "rt_b_fd_pread_u8")) {
				return alPut(m8, "has-u8v", true)
			} else {
				return m8
			}
		}()
		m10 := func() any { if alTruthy(xaBeWasmStrHasP(nm, "slice")) { return alPut(m9, "has-slice", true) }; return m9 }()
		m10b := func() any { if alTruthy(xaBeWasmStrHasP(nm, "ext_bytes")) { return alPut(m10, "has-ext-bytes", true) }; return m10 }()
		m10c := func() any { if alTruthy(xaBeWasmStrHasP(nm, "mut_bytes")) { return alPut(m10b, "has-mut-bytes", true) }; return m10b }()
		m11 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "_map")) ||
				alEqual(nm, "rt_b_make_map") ||
				alTruthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
				alTruthy(xaBeWasmStrHasP(nm, "wire_dec"))) {
				return alPut(m10c, "has-map", true)
			} else {
				return m10c
			}
		}()
		m12 := func() any {
			if (alTruthy(xaBeWasmStrHasP(nm, "_vec")) ||
				alTruthy(xaBeWasmStrHasP(nm, "vecx")) ||
				alTruthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
				alTruthy(xaBeWasmStrHasP(nm, "wire_dec"))) {
				return alPut(m11, "has-vec", true)
			} else {
				return m11
			}
		}()
		m12b := func() any { if (alEqual(nm, "rt_b_spawn") || alEqual(nm, "rt_b_self") || alEqual(nm, "rt_b_make_pid")) { return alPut(m12, "has-pid", true) }; return m12 }()
		m13 := func() any { if alTruthy(xaBeWasmStrHasP(nm, "wire_dec")) { return xaBeWasmCapsAllSubtypes(m12b) }; return m12b }()
		if (alTruthy(xaBeWasmStrHasP(nm, "big")) ||
			alEqual(nm, "rt_cstr_to_num") ||
			alEqual(nm, "rt_i64_to_val") ||
			alEqual(nm, "rt_u64_to_val") ||
			alEqual(nm, "rt_w1d_u64_to_val") ||
			alEqual(nm, "rt_w1d_i64_to_val") ||
			alEqual(nm, "rt_w1d_i128_to_val") ||
			alTruthy(xaBeWasmStrHasP(nm, "rt_b_u64")) ||
			alEqual(nm, "rt_w1d_raws_at") ||
			alEqual(nm, "rt_add2") ||
			alEqual(nm, "rt_sub2") ||
			alEqual(nm, "rt_mul2") ||
			alEqual(nm, "rt_div2") ||
			alEqual(nm, "rt_mod2") ||
			alEqual(nm, "rt_add2_fold") ||
			alEqual(nm, "rt_sub2_fold") ||
			alEqual(nm, "rt_mul2_fold") ||
			alEqual(nm, "rt_neg") ||
			alEqual(nm, "rt_b_add") ||
			alEqual(nm, "rt_b_sub") ||
			alEqual(nm, "rt_b_mul") ||
			alEqual(nm, "rt_b_int") ||
			alEqual(nm, "rt_b_string_to_number") ||
			alEqual(nm, "rt_b_f64_to_int") ||
			alEqual(nm, "rt_b_f64_to_bits") ||
			alEqual(nm, "rt_b_sys_time_ns") ||
			alEqual(nm, "rt_b_bytes_u64_at") ||
			alEqual(nm, "rt_b_bytes_i64_at") ||
			alEqual(nm, "rt_b_bytes_xxh64") ||
			alEqual(nm, "rt_b_i32_vec_sum") ||
			alEqual(nm, "rt_b_i32_vec_dot") ||
			alEqual(nm, "rt_vref_i64s") ||
			alEqual(nm, "rt_ext_bytes_u64_at") ||
			alEqual(nm, "rt_ext_bytes_i64_at") ||
			alTruthy(xaBeWasmStrHasP(nm, "parse_lisp")) ||
			alTruthy(xaBeWasmStrHasP(nm, "wire_dec")) ||
			alEqual(nm, "rt_ffi_i64_to_val") ||
			alEqual(nm, "rt_ffi_u64_to_val") ||
			alEqual(nm, "rt_ffi_read_i64") ||
			alEqual(nm, "rt_ffi_read_u64_be") ||
			alTruthy(xaBeWasmStrHasP(nm, "i64_vec"))) {
			return alPut(m13, "has-big", true)
		} else {
			return m13
		}
	}
}

// Push vector elements `0..i` of `v` onto worklist `wl`.
// local
func xaBeWasmCapsPushVec(v any, i any, wl any) any {
	if (i < 0) {
		return wl
	} else {
		return xaBeWasmCapsPushVec(v, alWrap((i - 1)), alCons(alVecRef(v, i), wl))
	}
}

// Push map keys and values of `mp` onto worklist `wl`.
// local
func xaBeWasmCapsPushMap(ks any, mp any, wl any) any {
	if (ks == nil) {
		return wl
	} else {
		k := alHead(ks)
		return xaBeWasmCapsPushMap(alTail(ks), mp, alCons(k, alCons(alGet(mp, k), wl)))
	}
}

// Recursively scan quoted/data constant payloads on worklist `wl` for floats, BigInts, symbols, vecs, and maps.
// local
func xaBeWasmCapsScanQval(wl any, m any) any {
	if (wl == nil) {
		return m
	} else {
		x := alHead(wl)
		rem := alTail(wl)
		if (x == nil) {
			return xaBeWasmCapsScanQval(rem, m)
		} else if f64p(x) {
			return xaBeWasmCapsScanQval(rem, alPut(m, "has-f64", true))
		} else if numberp(x) {
			return xaBeWasmCapsScanQval(
				rem,
				func() any { if alTruthy(xaBeA64FixnumFits(x)) { return m }; return alPut(alPut(m, "has-big", true), "uses-heap", true) }(),
			)
		} else if symbolp(x) {
			return xaBeWasmCapsScanQval(
				rem,
				func() any { if alEqual(stringDowncase(alStr(x)), "t") { return m }; return alPut(alPut(m, "uses-syms", true), "uses-heap", true) }(),
			)
		} else if (pairp(x) && alEq(alHead(x), alSym("__xa_vec_lit"))) {
			return xaBeWasmCapsScanQval(
				alCons(alTail(x), rem),
				alPut(alPut(m, "has-vec", true), "uses-heap", true),
			)
		} else if (pairp(x) && alEq(alHead(x), alSym("__xa_map_lit"))) {
			return xaBeWasmCapsScanQval(
				alCons(alTail(x), rem),
				alPut(alPut(m, "has-map", true), "uses-heap", true),
			)
		} else if pairp(x) {
			return xaBeWasmCapsScanQval(alCons(alHead(x), alCons(alTail(x), rem)), alPut(m, "uses-heap", true))
		} else if vecp(x) {
			return xaBeWasmCapsScanQval(
				xaBeWasmCapsPushVec(x, alWrap((alLen(x) - 1)), rem),
				alPut(alPut(alPut(m, "has-vec", true), "uses-syms", true), "uses-heap", true),
			)
		} else if mapp(x) {
			return xaBeWasmCapsScanQval(
				xaBeWasmCapsPushMap(mapKeys(x), x, rem),
				alPut(alPut(alPut(m, "has-map", true), "uses-syms", true), "uses-heap", true),
			)
		} else {
			return xaBeWasmCapsScanQval(rem, m)
		}
	}
}

// Update capability flags from an `imm-data` label looked up in `dm` (scanning vector/map/pair payloads recursively).
// local
func xaBeWasmCapsDataLbl(lbl any, dm any, m any) any {
	e := func() any { if (dm == nil) { return nil }; return alGet(dm, lbl) }()
	if (e == nil) {
		return m
	} else {
		kd := nth(0, e)
		pl := nth(1, e)
		if alEqual(kd, "symbol") {
			return alPut(alPut(m, "uses-syms", true), "uses-heap", true)
		} else if alEqual(kd, "bigint") {
			return alPut(alPut(m, "has-big", true), "uses-heap", true)
		} else if alEqual(kd, "f64") {
			return alPut(m, "has-f64", true)
		} else if alEqual(kd, "u8-vec") {
			return alPut(m, "has-u8v", true)
		} else if alEqual(kd, "i32-vec") {
			return alPut(m, "has-i32v", true)
		} else if alEqual(kd, "i64-vec") {
			return alPut(m, "has-i64v", true)
		} else if alEqual(kd, "map") {
			return xaBeWasmCapsScanQval(
				[]any{pl},
				alPut(alPut(alPut(m, "has-map", true), "uses-syms", true), "uses-heap", true),
			)
		} else if alEqual(kd, "vec") {
			return xaBeWasmCapsScanQval(
				[]any{pl},
				alPut(alPut(alPut(m, "has-vec", true), "uses-syms", true), "uses-heap", true),
			)
		} else if alEqual(kd, "pair") {
			return xaBeWasmCapsScanQval([]any{pl}, alPut(m, "uses-heap", true))
		} else {
			return m
		}
	}
}

// Update capability flags from one operand list `ops` (`const-p` true only for `h.const` where `imm-sym`/`imm-i` are values).
// local
func xaBeWasmCapsOps(ops any, dm any, constP any, m any) any {
	if (ops == nil) {
		return m
	} else {
		op := alHead(ops)
		tg := xaAirVOpTag(op)
		a1 := xaAirVOpArg1(op)
		m1 := func() any {
			if (alTruthy(constP) && alEq(tg, alSym("imm-sym"))) {
				if alEqual(stringDowncase(alStr(a1)), "t") {
					return m
				} else {
					return alPut(alPut(m, "uses-syms", true), "uses-heap", true)
				}
			} else if alEq(tg, alSym("imm-f")) {
				return alPut(m, "has-f64", true)
			} else if (alTruthy(constP) &&
				alEq(tg, alSym("imm-i")) &&
				numberp(a1) &&
				(!f64p(a1)) &&
				(!alTruthy(xaBeA64FixnumFits(a1)))) {
				return alPut(alPut(m, "has-big", true), "uses-heap", true)
			} else if alEq(tg, alSym("imm-data")) {
				return xaBeWasmCapsDataLbl(a1, dm, m)
			} else {
				return m
			}
		}()
		return xaBeWasmCapsOps(alTail(ops), dm, constP, m1)
	}
}

// Scan instructions `i..n-1` of a user AIR block updating capability flags `m`.
// local
func xaBeWasmCapsInsts(insts any, i any, n any, dm any, m any) any {
	if (i >= n) {
		return m
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		m1 := xaBeWasmCapsOps(args, dm, alEqual(op, "h.const"), m)
		m2 := func() any {
			if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				return xaBeWasmCapsRtName(xaAirVCalleeName(args), m1)
			} else if (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill")) {
				return xaBeWasmCapsAllocHdr(nth(1, args), m1)
			} else if alEqual(op, "h.clo.new") {
				m1b := func() any { if (xaListLen(args) > 1) { return alPut(m1, "uses-heap", true) }; return m1 }()
				bi := xaBuiltinInfo(xaAirVCalleeName(args))
				if (bi == nil) {
					return m1b
				} else {
					return xaBeWasmCapsRtName(nth(1, bi), m1b)
				}
			} else if (alEqual(op, "h.arena.enter") || alEqual(op, "h.arena.exit")) {
				return alPut(alPut(m1, "uses-arena", true), "uses-heap", true)
			} else if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
				return alPut(m1, "uses-heap", true)
			} else {
				return m1
			}
		}()
		return xaBeWasmCapsInsts(insts, alWrap((i + 1)), n, dm, m2)
	}
}

// Scan all blocks and terminators of one user AIR function updating capability flags `m`.
// local
func xaBeWasmCapsBlks(blks any, bi any, nb any, dm any, m any) any {
	if (bi >= nb) {
		return m
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		m1 := xaBeWasmCapsInsts(insts, 0, xaAirVNinsts(insts), dm, m)
		tm := xaAirBlkTerm(b)
		op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		args := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		m2 := xaBeWasmCapsOps(args, dm, nil, m1)
		m3 := func() any { if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) { return xaBeWasmCapsRtName(xaAirVCalleeName(args), m2) }; return m2 }()
		return xaBeWasmCapsBlks(blks, alWrap((bi + 1)), nb, dm, m3)
	}
}

// Scan all user functions `fns` for capability flags.
// local
func xaBeWasmCapsFns(fns any, dm any, m any) any {
	if (fns == nil) {
		return m
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		return xaBeWasmCapsFns(alTail(fns), dm, xaBeWasmCapsBlks(blks, 0, xaAirVNblks(blks), dm, m))
	}
}

// Update capability flags from export-c parameter types (which allocate strings/f64/BigInts on entry).
// local
func xaBeWasmCapsExpParams(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		ty := alStr(alTail(alHead(ps)))
		m1 := func() any {
			if (alEqual(ty, "f64") || alEqual(ty, "f32")) {
				return alPut(alPut(m, "has-f64", true), "uses-heap", true)
			} else if (alEqual(ty, "i64") || alEqual(ty, "u64") || alEqual(ty, "int")) {
				return alPut(alPut(m, "has-big", true), "uses-heap", true)
			} else if (alEqual(ty, "c-str") || alEqual(ty, "c-bytes")) {
				return alPut(m, "uses-heap", true)
			} else if alEqual(ty, "c-mut-bytes") {
				return alPut(alPut(alPut(m, "uses-heap", true), "uses-ffi-cleanup", true), "has-mut-bytes", true)
			} else {
				return m
			}
		}()
		return xaBeWasmCapsExpParams(alTail(ps), m1)
	}
}

// Update capability flags across all export-c descriptors `exps`.
// local
func xaBeWasmCapsExps(exps any, m any) any {
	if (exps == nil) {
		return m
	} else {
		return xaBeWasmCapsExps(alTail(exps), xaBeWasmCapsExpParams(xaFfiExpParams(alHead(exps)), m))
	}
}

// Update capability flags from all referenced builtin-closure target names `flbls`.
// local
func xaBeWasmCapsFlbls(flbls any, m any) any {
	if (flbls == nil) {
		return m
	} else {
		return xaBeWasmCapsFlbls(alTail(flbls), xaBeWasmCapsRtName(alHead(flbls), m))
	}
}

// Update capability flags from extern-c return types (host imports returning f64/f32/i64/u64 can introduce floats/BigInts).
// local
func xaBeWasmCapsExts(exts any, m any) any {
	if (exts == nil) {
		return m
	} else {
		rt := alStr(xaFfiExtRet(alHead(exts)))
		m1 := func() any {
			if (alEqual(rt, "f64") || alEqual(rt, "f32")) {
				return alPut(alPut(m, "has-f64", true), "uses-heap", true)
			} else if (alEqual(rt, "i64") || alEqual(rt, "u64") || alEqual(rt, "int")) {
				return alPut(alPut(m, "has-big", true), "uses-heap", true)
			} else {
				return m
			}
		}()
		return xaBeWasmCapsExts(alTail(exts), m1)
	}
}

// Compute closed-world capability and constructible-subtype flags for a shaken wasm32 user module.
func xaBeWasmAnalyzeCaps(lmod any, dm any, exps any, exts any, bcloFlbls any) any {
	m0 := func() any { if pairp(exts) { return xaBeWasmCapsExts(exts, alPut(map[any]any{}, "uses-ffi-cleanup", true)) }; return map[any]any{} }()
	m1 := xaBeWasmCapsExps(exps, m0)
	m2 := xaBeWasmCapsFlbls(bcloFlbls, m1)
	m3 := xaBeWasmCapsFns(xaAirModFuncs(lmod), dm, m2)
	if alTruthy(alGet(m3, "uses-syms")) {
		return alPut(m3, "uses-heap", true)
	} else {
		return m3
	}
}

// Scan compiled record bodies for referenced `xsym_*`, `xbig_*`, and `xq_*` data labels into set `m`.
// local
func xaBeWasmRecDataLbls(rev any, m any) any {
	if (rev == nil) {
		return m
	} else {
		x := alHead(rev)
		return xaBeWasmRecDataLbls(
			alTail(rev),
			func() any { if (pairp(x) && (alEq(alHead(x), alSym("a32")) || alEq(alHead(x), alSym("a64")))) { return alPut(m, nth(1, x), true) }; return m }(),
		)
	}
}

// Collect referenced data labels across a list of compiled function records.
// local
func xaBeWasmRecsDataLbls(recs any, m any) any {
	if (recs == nil) {
		return m
	} else {
		return xaBeWasmRecsDataLbls(alTail(recs), xaBeWasmRecDataLbls(nth(4, alHead(recs)), m))
	}
}

// Filter `(id . val)` entries to those whose `<pfx><id>` label appears in `ref`.
// local
func xaBeWasmFilterIdEnts(ents any, pfx any, mod any, ref any, acc any) any {
	if (ents == nil) {
		return reverse(acc)
	} else {
		ent := alHead(ents)
		lbl := xaObjSym(pfx, alHead(ent), mod)
		return xaBeWasmFilterIdEnts(
			alTail(ents),
			pfx,
			mod,
			ref,
			func() any { if (alGet(ref, lbl) == nil) { return acc }; return alCons(ent, acc) }(),
		)
	}
}

// Collect symbol and BigInt labels needed by quoted literal `qv` onto set `ref`.
// local
func xaBeWasmQuoteRefs(qv any, mod any, ref any) any {
	if (qv == nil) {
		return ref
	} else if symbolp(qv) {
		low := stringDowncase(alStr(qv))
		if alEqual(low, "t") {
			return ref
		} else {
			hit := xaSbGet(low, xaCmodXcmsyms(mod))
			if (hit == nil) {
				return ref
			} else {
				return alPut(ref, xaObjSym("xsym_", alTail(hit), mod), true)
			}
		}
	} else if (numberp(qv) && (!f64p(qv)) && (!alTruthy(xaBeA64FixnumFits(qv)))) {
		hit := xaSbGet(alStr(qv), xaCmodXcmbigs(mod))
		if (hit == nil) {
			return ref
		} else {
			return alPut(ref, xaObjSym("xbig_", alTail(hit), mod), true)
		}
	} else if pairp(qv) {
		return xaBeWasmQuoteRefsList(qv, mod, ref)
	} else {
		return ref
	}
}

// Collect symbol and BigInt labels across a quoted list spine (including dotted tails).
// local
func xaBeWasmQuoteRefsList(xs any, mod any, ref any) any {
	if (xs == nil) {
		return ref
	} else if pairp(xs) {
		return xaBeWasmQuoteRefsList(alTail(xs), mod, xaBeWasmQuoteRefs(alHead(xs), mod, ref))
	} else {
		return xaBeWasmQuoteRefs(xs, mod, ref)
	}
}

// Collect symbol and BigInt labels across all live quotes `quos`.
// local
func xaBeWasmQuotesRefs(quos any, mod any, ref any) any {
	if (quos == nil) {
		return ref
	} else {
		return xaBeWasmQuotesRefs(alTail(quos), mod, xaBeWasmQuoteRefs(alTail(alHead(quos)), mod, ref))
	}
}

// Generate compact `xa_init_program`: loops over packed symbol/BigInt blobs and initializes only live quotes/tops.
// Records `(live-syms live-bigs live-quos has-init)` in `mc3`; returns `(cons record mc3)`.
func xaBeWasmGenInitProgramDiet(topFn any, recs any, mc0 any) any {
	ref0 := xaBeWasmRecsDataLbls(recs, map[any]any{})
	cm0 := alGet(mc0, "cmod")
	lquos := xaBeWasmFilterIdEnts(reverse(xaCmodXcmquos(cm0)), "xq_", cm0, ref0, nil)
	mc := xaBeWasmQInternAll(lquos, mc0)
	cm := alGet(mc, "cmod")
	ref1 := xaBeWasmQuotesRefs(lquos, cm, ref0)
	lsyms := xaBeWasmFilterIdEnts(reverse(xaCmodXcmsymord(cm)), "xsym_", cm, ref1, nil)
	lbigs := xaBeWasmFilterIdEnts(reverse(xaCmodXcmbigord(cm)), "xbig_", cm, ref1, nil)
	hasTop := ((!(xaCmodXcmtops(cm) == nil)) && (!(xaBeWasmFnInfo(topFn, mc) == nil)))
	nsyms := xaListLen(lsyms)
	nbigs := xaListLen(lbigs)
	emptyP := ((nsyms == 0) && (nbigs == 0) && (lquos == nil) && (!alTruthy(hasTop)))
	if alTruthy(emptyP) {
		return alCons([]any{"xa_init_program", nil, nil, nil, nil}, func() any {
			__th_1 := mc
			__th_2 := xaBeWasmMput("live-syms", nil, __th_1)
			__th_3 := xaBeWasmMput("live-bigs", nil, __th_2)
			__th_4 := xaBeWasmMput("live-quos", nil, __th_3)
			return xaBeWasmMput("has-init", nil, __th_4)
		}())
	} else {
		qsr := xaBeWasmQsBuild(lquos, mc)
		equos := nth(0, qsr)
		qbss := nth(1, qsr)
		qdata := nth(2, qsr)
		qnc := nth(3, qsr)
		qnr := nth(4, qsr)
		mc1 := nth(5, qsr)
		needQ := pairp(equos)
		nslots := func() any { if alTruthy(needQ) { return xaBeWasmQNeedSlots(equos) }; return 0 }()
		_chk := func() any { if alTruthy(needQ) { return xaBeWasmQCheckCap(nslots, mc1) }; return true }()
		fx := func() any { if alTruthy(needQ) { return xaBeWasmGenFx(0, nslots) }; return nil }()
		a0 := func() any { if alTruthy(needQ) { return xaBeWasmPro(fx, mc1, nil) }; return nil }()
		a1 := func() any {
			if (nsyms == 0) {
				return a0
			} else {
				__th_1 := a0
				__th_2 := xaBeWasmAddr64("xa_wasm_sym_slots_start", 0, __th_1)
				__th_3 := xaObjWasmI64Const(nsyms, __th_2)
				__th_4 := xaBeWasmAddr64("xa_wasm_sym_blob", 0, __th_3)
				return xaObjWasmCall(xaBeWasmFidx("rt_init_syms_wasm", mc1), __th_4)
			}
		}()
		a2 := func() any {
			if (nbigs == 0) {
				return a1
			} else {
				__th_1 := a1
				__th_2 := xaBeWasmAddr64("xa_wasm_big_slots_start", 0, __th_1)
				__th_3 := xaObjWasmI64Const(nbigs, __th_2)
				__th_4 := xaBeWasmAddr64("xa_wasm_big_blob", 0, __th_3)
				return xaObjWasmCall(xaBeWasmFidx("rt_init_bigs_wasm", mc1), __th_4)
			}
		}()
		a2q := func() any {
			if (qnc == 0) {
				return a2
			} else {
				__th_1 := a2
				__th_2 := xaBeWasmAddr32("xa_qs_cells", 0, __th_1)
				__th_3 := xaBeWasmAddr32("xqp_all", 0, __th_2)
				__th_4 := xaObjWasmI32Const(qnc, __th_3)
				__th_5 := xaBeWasmAddr32("xa_qs_src", 0, __th_4)
				__th_6 := xaBeWasmAddr32("xa_qs_roots", 0, __th_5)
				__th_7 := xaObjWasmI32Const(qnr, __th_6)
				return xaObjWasmCall(xaBeWasmFidx("rt_wasm_qs_unpack", mc1), __th_7)
			}
		}()
		r3 := func() any { if alTruthy(needQ) { return xaBeWasmInitQuotes(equos, fx, mc1, a2q) }; return alCons(a2q, mc1) }()
		mc3 := alTail(r3)
		a4 := func() any {
			if alTruthy(hasTop) {
				a := xaObjWasmCall(xaBeWasmFidx(topFn, mc3), alHead(r3))
				info := xaBeWasmFnInfo(topFn, mc3)
				if (xaBeWasmInfoRvt(info) == nil) {
					return a
				} else {
					return xaObjWasmDrop(xaBeWasmCallLegacy(info, a))
				}
			} else {
				return alHead(r3)
			}
		}()
		a5 := func() any { if alTruthy(needQ) { return xaBeWasmEpi(fx, mc3, a4) }; return a4 }()
		return alCons([]any{
			"xa_init_program",
			nil,
			nil,
			func() any { if alTruthy(needQ) { return xaBeWasmGenLocals() }; return nil }(),
			a5,
		}, func() any {
			__th_1 := mc3
			__th_2 := xaBeWasmMput("live-syms", lsyms, __th_1)
			__th_3 := xaBeWasmMput("live-bigs", lbigs, __th_2)
			__th_4 := xaBeWasmMput("live-quos", lquos, __th_3)
			__th_5 := xaBeWasmMput("qs-bss", qbss, __th_4)
			__th_6 := xaBeWasmMput("qs-data", qdata, __th_5)
			return xaBeWasmMput("has-init", true, __th_6)
		}())
	}
}

// Wrap integer `v` to signed two's-complement width of AIR type `ty` (`0`/`1` for `b1`), or nil for other types.
// local
func xaBeWasmPconstWrap(v any, ty any) any {
	if alEqual(ty, "b1") {
		if (alMod(v, 2) == 0) {
			return 0
		} else {
			return 1
		}
	} else if alEqual(ty, "i8") {
		u := alMod(v, 256)
		if (u >= 128) {
			return (u - 256)
		} else {
			return u
		}
	} else if alEqual(ty, "i16") {
		u := alMod(v, 65536)
		if (u >= 32768) {
			return (u - 65536)
		} else {
			return u
		}
	} else if alEqual(ty, "i32") {
		u := alMod(v, 4294967296)
		if (u >= 2147483648) {
			return (u - 4294967296)
		} else {
			return u
		}
	} else if (alEqual(ty, "i64") || alEqual(ty, "ptr") || alEqual(ty, "val")) {
		return xaObjWasmNormI64(v)
	} else {
		return nil
	}
}

// AIR type name of operand `op` using function value table `valtbl`.
// local
func xaBeWasmPconstOpty(op any, valtbl any) any {
	if alEq(xaAirVOpTag(op), alSym("var")) {
		return xaBeWasmVty(xaAirVOpArg1(op), valtbl)
	} else {
		return xaBeWasmTyname(xaAirVOpType(op, nil))
	}
}

// Look up signed 64-bit integer constant value of operand `op` under known-constant map `cm`, or nil.
// local
func xaBeWasmPconstOf(op any, cm any) any {
	tg := xaAirVOpTag(op)
	if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(op)
		if numberp(v) {
			return xaObjWasmNormI64(v)
		} else {
			return nil
		}
	} else if alEq(tg, alSym("var")) {
		return alGet(cm, xaAirVOpArg1(op))
	} else {
		return nil
	}
}

// Constant-fold binary integer ALU (width-wrapped) and full signed i64 compare ops under Wasm32/AIR semantics.
// local
func xaBeWasmPconstBin(op any, ins any, args any, cm any) any {
	a := xaBeWasmPconstOf(nth(0, args), cm)
	b := xaBeWasmPconstOf(nth(1, args), cm)
	dt := xaBeWasmTyname(xaAirVDstType(alHead(xaAirInstDsts(ins))))
	cmpP := (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge"))
	if (alEqual(op, "l.and") && ((numberp(a) && (a == 0)) || (numberp(b) && (b == 0)))) {
		return 0
	} else if (alEqual(op, "l.or") &&
		alEqual(dt, "b1") &&
		((numberp(a) && (!(xaObjWasmNormI32(a) == 0))) || (numberp(b) && (!(xaObjWasmNormI32(b) == 0))))) {
		return 1
	} else if ((!numberp(a)) || (!numberp(b))) {
		return nil
	} else if alTruthy(cmpP) {
		wa := xaObjWasmNormI64(a)
		wb := xaObjWasmNormI64(b)
		if alEqual(op, "l.eq") {
			if (wa == wb) {
				return 1
			} else {
				return 0
			}
		} else if alEqual(op, "l.ne") {
			if (!(wa == wb)) {
				return 1
			} else {
				return 0
			}
		} else if alEqual(op, "l.lt") {
			if (wa < wb) {
				return 1
			} else {
				return 0
			}
		} else if alEqual(op, "l.le") {
			if (wa <= wb) {
				return 1
			} else {
				return 0
			}
		} else if alEqual(op, "l.gt") {
			if (wa > wb) {
				return 1
			} else {
				return 0
			}
		} else {
			if (wa >= wb) {
				return 1
			} else {
				return 0
			}
		}
	} else if alEqual(dt, "b1") {
		ba := xaObjWasmNormI32(a)
		bb := xaObjWasmNormI32(b)
		if alEqual(op, "l.and") {
			return xaObjWasmNormI32((ba & bb))
		} else if alEqual(op, "l.or") {
			return xaObjWasmNormI32((ba | bb))
		} else if alEqual(op, "l.xor") {
			return xaObjWasmNormI32((ba ^ bb))
		} else {
			return nil
		}
	} else {
		wa := xaBeWasmPconstWrap(a, dt)
		wb := xaBeWasmPconstWrap(b, dt)
		if ((wa == nil) || (wb == nil)) {
			return nil
		} else if alEqual(op, "l.add") {
			return xaBeWasmPconstWrap((wa + wb), dt)
		} else if alEqual(op, "l.sub") {
			return xaBeWasmPconstWrap((wa - wb), dt)
		} else if (alEqual(op, "l.and") && alTruthy(xaBeA64FixnumFits(wa)) && alTruthy(xaBeA64FixnumFits(wb))) {
			return xaBeWasmPconstWrap((wa & wb), dt)
		} else if (alEqual(op, "l.or") && alTruthy(xaBeA64FixnumFits(wa)) && alTruthy(xaBeA64FixnumFits(wb))) {
			return xaBeWasmPconstWrap((wa | wb), dt)
		} else if (alEqual(op, "l.xor") && alTruthy(xaBeA64FixnumFits(wa)) && alTruthy(xaBeA64FixnumFits(wb))) {
			return xaBeWasmPconstWrap((wa ^ wb), dt)
		} else {
			return nil
		}
	}
}

// Evaluate a constant-foldable Wasm32 instruction under `cm` (TC[base]=4096, TC[sandbox]=0, cpu.has=0); returns int or nil.
// local
func xaBeWasmPconstInst(ins any, cm any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if alEqual(op, "l.tc.load") {
		ty := xaBeWasmImmType(args)
		rem := func() any { if (ty == nil) { return args }; return alTail(args) }()
		sn := xaAirVTcSlotName(alHead(rem))
		if pairp(alTail(rem)) {
			return nil
		} else if alEqual(sn, "base") {
			return 4096
		} else if alEqual(sn, "sandbox") {
			return 0
		} else {
			return nil
		}
	} else if alEqual(op, "l.cpu.has") {
		return 0
	} else if (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc")) {
		ty := xaBeWasmImmType(args)
		rem := func() any { if (ty == nil) { return args }; return alTail(args) }()
		ba := xaBeWasmPconstOf(nth(0, rem), cm)
		oa := func() any { if pairp(alTail(rem)) { return xaBeWasmPconstOf(nth(1, rem), cm) }; return 0 }()
		if (numberp(ba) && numberp(oa) && (xaObjWasmNormI64((ba + oa)) == 4416)) {
			return 0
		} else {
			return nil
		}
	} else if (alEqual(op, "l.i64.to.ptr") || alEqual(op, "l.ptr.to.i64") || alEqual(op, "h.refine")) {
		return xaBeWasmPconstOf(alHead(args), cm)
	} else if (alEqual(op, "l.zext") || alEqual(op, "l.sext") || alEqual(op, "l.trunc")) {
		ty := xaBeWasmImmType(args)
		src := func() any { if (ty == nil) { return alHead(args) }; return nth(1, args) }()
		v := xaBeWasmPconstOf(src, cm)
		dt := xaBeWasmTyname(xaAirVDstType(alHead(xaAirInstDsts(ins))))
		sty := xaBeWasmPconstOpty(src, valtbl)
		if (!numberp(v)) {
			return nil
		} else if (v == 0) {
			return 0
		} else if (alEqual(op, "l.sext") && alEqual(sty, "b1")) {
			if (v == 1) {
				return -1
			} else {
				return nil
			}
		} else if (v == 1) {
			return xaBeWasmPconstWrap(1, dt)
		} else {
			return nil
		}
	} else if alEqual(op, "l.not") {
		d := alHead(xaAirInstDsts(ins))
		dt := xaBeWasmTyname(xaAirVDstType(d))
		v := xaBeWasmPconstOf(alHead(args), cm)
		if (alEqual(dt, "b1") && numberp(v)) {
			if (v == 0) {
				return 1
			} else {
				return 0
			}
		} else {
			return nil
		}
	} else if alEqual(op, "l.select") {
		c := xaBeWasmPconstOf(nth(0, args), cm)
		if numberp(c) {
			v := xaBeWasmPconstOf(func() any { if (c == 0) { return nth(2, args) }; return nth(1, args) }(), cm)
			if numberp(v) {
				return xaBeWasmPconstWrap(v, xaBeWasmTyname(xaAirVDstType(alHead(xaAirInstDsts(ins)))))
			} else {
				return nil
			}
		} else {
			return nil
		}
	} else if (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge")) {
		return xaBeWasmPconstBin(op, ins, args, cm)
	} else {
		return nil
	}
}

// Scan instructions `i..n-1` of a block, recording constant results into `cm`.
// local
func xaBeWasmPconstInsts(insts any, i any, n any, cm any, valtbl any) any {
	if (i >= n) {
		return cm
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		v := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaBeWasmPconstInst(ins, cm, valtbl) }; return nil }()
		return xaBeWasmPconstInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (v == nil) { return cm }; return alPut(cm, xaAirVDstName(alHead(ds)), v) }(),
			valtbl,
		)
	}
}

// Collect known Wasm32 constants across all blocks of a function (instruction defs only, never block params).
// local
func xaBeWasmPconstBlks(blks any, bi any, nb any, cm any, valtbl any) any {
	if (bi >= nb) {
		return cm
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		return xaBeWasmPconstBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			xaBeWasmPconstInsts(insts, 0, xaAirVNinsts(insts), cm, valtbl),
			valtbl,
		)
	}
}

// Fold constant `br` terminators to `jump` across blocks `bi..nb-1`; returns `(cons blocks-rev folded-p)`.
// local
func xaBeWasmPruneFoldBlks(blks any, bi any, nb any, cm any, acc any, folded any) any {
	if (bi >= nb) {
		return alCons(acc, folded)
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "br")) {
			args := xaAirTermArgs(tm)
			cv := xaBeWasmPconstOf(nth(0, args), cm)
			if numberp(cv) {
				tgt := func() any { if (cv == 0) { return nth(2, args) }; return nth(1, args) }()
				ntm := xaAirMkTerm("jump", []any{tgt}, nil, xaAirTermAttrs(tm))
				nb1 := xaAirMkBlk(
					xaAirBlkId(b),
					xaAirBlkName(b),
					xaAirBlkParams(b),
					xaAirBlkInsts(b),
					ntm,
					xaAirBlkAttrs(b),
				)
				return xaBeWasmPruneFoldBlks(blks, alWrap((bi + 1)), nb, cm, alCons(nb1, acc), true)
			} else {
				return xaBeWasmPruneFoldBlks(blks, alWrap((bi + 1)), nb, cm, alCons(b, acc), folded)
			}
		} else {
			return xaBeWasmPruneFoldBlks(blks, alWrap((bi + 1)), nb, cm, alCons(b, acc), folded)
		}
	}
}

// Index block list by block name.
// local
func xaBeWasmPruneBlkMap(blks any, m any) any {
	if (blks == nil) {
		return m
	} else {
		return xaBeWasmPruneBlkMap(alTail(blks), alPut(m, xaAirBlkName(alHead(blks)), alHead(blks)))
	}
}

// BFS marking every block name reachable from `wl`.
// local
func xaBeWasmPruneReach(wl any, seen any, bmap any) any {
	if (wl == nil) {
		return seen
	} else if (!(alGet(seen, alHead(wl)) == nil)) {
		return xaBeWasmPruneReach(alTail(wl), seen, bmap)
	} else {
		b := alGet(bmap, alHead(wl))
		succs := func() any { if (b == nil) { return nil }; return xaBeWasmTermSuccs(xaAirBlkTerm(b)) }()
		return xaBeWasmPruneReach(xaRevPrepend(succs, alTail(wl)), alPut(seen, alHead(wl), true), bmap)
	}
}

// Filter block list to those present in `seen`, preserving original order.
// local
func xaBeWasmPruneKeepBlks(blks any, seen any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		return xaBeWasmPruneKeepBlks(
			alTail(blks),
			seen,
			func() any { if (alGet(seen, xaAirBlkName(b)) == nil) { return acc }; return alCons(b, acc) }(),
		)
	}
}

// True when an instruction is pure and safe to delete if its single result has zero uses.
// local
func xaBeWasmPruneDceOpP(ins any, cm any, valtbl any) any {
	op := alStr(xaAirInstOp(ins))
	if (alEqual(op, "l.tc.load") ||
		alEqual(op, "l.cpu.has") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.i64.to.ptr") ||
		alEqual(op, "l.ptr.to.i64") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.val.from.i64") ||
		alEqual(op, "h.refine") ||
		alEqual(op, "h.const")) {
		return true
	} else if (alEqual(op, "l.load") ||
		alEqual(op, "l.load.imm") ||
		alEqual(op, "l.load.acq") ||
		alEqual(op, "l.load.sc")) {
		return (!(xaBeWasmPconstInst(ins, cm, valtbl) == nil))
	} else {
		return nil
	}
}

// Drop dead pure instructions in one block whose single destination has zero uses in `uses`.
// local
func xaBeWasmPruneDceInsts(insts any, i any, n any, uses any, cm any, valtbl any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dropP := alAnd(
			pairp(ds),
			func() any {
				return alAnd(
					(alTail(ds) == nil),
					func() any {
						return alAnd(
							(alGet(uses, xaAirVDstName(alHead(ds))) == nil),
							func() any {
								return xaBeWasmPruneDceOpP(ins, cm, valtbl)
							},
						)
					},
				)
			},
		)
		return xaBeWasmPruneDceInsts(
			insts,
			alWrap((i + 1)),
			n,
			uses,
			cm,
			valtbl,
			func() any { if alTruthy(dropP) { return acc }; return alCons(ins, acc) }(),
		)
	}
}

// Run one DCE sweep across block list `blks`.
// local
func xaBeWasmPruneDcePass(blks any, uses any, cm any, valtbl any, acc any) any {
	if (blks == nil) {
		return reverse(acc)
	} else {
		b := alHead(blks)
		insts := xaAirBlkInsts(b)
		ni := xaBeWasmPruneDceInsts(insts, 0, xaAirVNinsts(insts), uses, cm, valtbl, nil)
		nb1 := xaAirMkBlk(
			xaAirBlkId(b),
			xaAirBlkName(b),
			xaAirBlkParams(b),
			xaAirListToVec(ni),
			xaAirBlkTerm(b),
			xaAirBlkAttrs(b),
		)
		return xaBeWasmPruneDcePass(alTail(blks), uses, cm, valtbl, alCons(nb1, acc))
	}
}

// Prune Wasm32 dead sandbox (`TC[320] == 0`) and CPU-feature (`l.cpu.has == 0`) branches and unreachable blocks.
func xaBeWasmPruneFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	valtbl := xaAirFnValtbl(fn)
	if (nb <= 0) {
		return fn
	} else {
		cm := xaBeWasmPconstBlks(blks, 0, nb, map[any]any{}, valtbl)
		fr := func() any { if (alLen(cm) == 0) { return alCons(nil, nil) }; return xaBeWasmPruneFoldBlks(blks, 0, nb, cm, nil, nil) }()
		if (!alTruthy(alTail(fr))) {
			return fn
		} else {
			blks1 := reverse(alHead(fr))
			bmap := xaBeWasmPruneBlkMap(blks1, map[any]any{})
			seen := xaBeWasmPruneReach([]any{xaAirBlkName(alHead(blks1))}, map[any]any{}, bmap)
			kept := xaBeWasmPruneKeepBlks(blks1, seen, nil)
			v1 := xaAirListToVec(kept)
			u1 := xaBeWasmKconstUses(v1, 0, xaAirVNblks(v1), map[any]any{})
			k2 := xaBeWasmPruneDcePass(kept, u1, cm, valtbl, nil)
			v2 := xaAirListToVec(k2)
			u2 := xaBeWasmKconstUses(v2, 0, xaAirVNblks(v2), map[any]any{})
			k3 := xaBeWasmPruneDcePass(k2, u2, cm, valtbl, nil)
			return xaAirMkFn(
				xaAirFnName(fn),
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				xaAirFnEffects(fn),
				xaAirFnCaps(fn),
				xaAirListToVec(k3),
				valtbl,
				xaAirFnValord(fn),
				xaAirFnBlkidx(fn),
				xaAirFnAttrs(fn),
			)
		}
	}
}

// True when `ins` is a zero-temp, pure, non-trapping single-result op safe to tree inline at its sole same-block use.
// local
func xaBeWasmTreeableOpP(op any) any {
	return xaBeWasmStrCase(
		op,
		"l.add"(
			"l.sub",
			"l.mul",
			"l.and",
			"l.or",
			"l.xor",
			"l.eq",
			"l.ne",
			"l.lt",
			"l.le",
			"l.gt",
			"l.ge",
			"l.ult",
			"l.ule",
			"l.ugt",
			"l.uge",
			"l.shl",
			"l.shr",
			"l.sar",
			"l.not",
			"l.neg",
			"l.clz",
			"l.ctz",
			"l.popcnt",
			"l.zext",
			"l.sext",
			"l.trunc",
			"l.bitcast",
			"l.fadd",
			"l.fsub",
			"l.fmul",
			"l.fdiv",
			"l.fsqrt",
			"l.ffloor",
			"l.fceil",
			"l.ftrunc",
			"l.cvt.f64.i64",
			"l.cvt.f32.f64",
			"l.cvt.f64.f32",
			"l.tag",
			"l.addr",
			"l.fix.word",
			"l.val.bits",
			"l.ptr.to.i64",
			"l.i64.to.ptr",
			"l.val.from.i64",
			"h.refine",
			"l.select",
			"l.rotr32",
			"l.alloca",
			"l.sym.addr",
			"v.add",
			"v.sub",
			"v.mul",
			"v.div",
			"v.sqrt",
			"v.min",
			"v.max",
			"v.and",
			"v.or",
			"v.xor",
			"v.cmpeq",
			"v.cmpgt",
		)(true),
		else_(nil),
	)
}

// Exclude multi-eval SIMD expansions (`v.mul` on `i8`, `v.min`/`v.max` on `i64`) from expression treeing.
// local
func xaBeWasmTreeableInstP(op any, dty any) any {
	return alAnd(
		xaBeWasmTreeableOpP(op),
		func() any {
			return ((!(alEqual(op, "v.mul") && pairp(dty) && alEqual(alStr(nth(1, dty)), "i8"))) &&
				(!((alEqual(op, "v.min") || alEqual(op, "v.max")) &&
					pairp(dty) &&
					alEqual(alStr(nth(1, dty)), "i64"))))
		},
	)
}

// True when an instruction is a safepoint barrier for expression treeing.
// local
func xaBeWasmTreeBarrierP(op any) any {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "h.arena.enter") ||
		alEqual(op, "h.arena.exit"))
}

// True when an instruction evaluates operands AFTER an embedded safepoint (bump epoch before recording its uses).
// local
func xaBeWasmTreePreBarrierP(op any) any {
	return (alEqual(op, "l.alloc") ||
		alEqual(op, "l.alloc.fill") ||
		alEqual(op, "h.clo.new") ||
		alEqual(op, "h.arena.exit"))
}

// Record variable uses `vs` occurring in block `bi` at safepoint epoch `ep` onto `(list ucnt ublk uep)`.
// local
func xaBeWasmTreeRecUses(vs any, bi any, ep any, st any) any {
	if (vs == nil) {
		return st
	} else {
		v := alHead(vs)
		uc := nth(0, st)
		c := alGet(uc, v)
		return xaBeWasmTreeRecUses(
			alTail(vs),
			bi,
			ep,
			[]any{
				alPut(uc, v, func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
				alPut(nth(1, st), v, bi),
				alPut(nth(2, st), v, ep),
			},
		)
	}
}

// True when lowering evaluates `op`'s operands multiple times (disqualifying their producers from expression treeing).
// local
func xaBeWasmTreeMultievalP(op any) any {
	return (alEqual(op, "v.fma") ||
		alEqual(op, "v.f16.widen") ||
		alEqual(op, "v.f16.narrow") ||
		alEqual(op, "v.sdot") ||
		alEqual(op, "v.reduce") ||
		alEqual(op, "l.fmin") ||
		alEqual(op, "l.fmax"))
}

// Scan instructions `i..n-1` of block `bi`, recording treeable defs and safepoint-epoch uses.
// local
func xaBeWasmTreeScanInsts(insts any, i any, n any, bi any, ep any, ust any, dst any) any {
	if (i >= n) {
		return []any{ep, ust, dst}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		ep0 := func() any { if alTruthy(xaBeWasmTreePreBarrierP(op)) { return alWrap((ep + 1)) }; return ep }()
		avs := xaBeWasmOpsVars(xaAirInstArgs(ins), nil)
		ust0 := xaBeWasmTreeRecUses(avs, bi, ep0, ust)
		ust1 := func() any { if alTruthy(xaBeWasmTreeMultievalP(op)) { return xaBeWasmTreeRecUses(avs, bi, ep0, ust0) }; return ust0 }()
		ep1 := func() any { if alTruthy(xaBeWasmTreeBarrierP(op)) { return alWrap((ep0 + 1)) }; return ep0 }()
		ds := xaAirInstDsts(ins)
		dst1 := func() any {
			if (pairp(ds) &&
				(alTail(ds) == nil) &&
				alTruthy(xaBeWasmTreeableInstP(op, xaAirVDstType(alHead(ds)))) &&
				(!(alEqual(op, "l.fix.word") &&
					(!(xaAirVGetAttr(xaAirInstAttrs(ins), "tag0") == nil)) &&
					(!(alTruthy(xaBeA64AttrFlagP(xaAirInstAttrs(ins), "tag0"))))))) {
				nm := xaAirVDstName(alHead(ds))
				return []any{alPut(nth(0, dst), nm, bi), alPut(nth(1, dst), nm, ep1), alPut(nth(2, dst), nm, ins)}
			} else {
				return dst
			}
		}()
		return xaBeWasmTreeScanInsts(insts, alWrap((i + 1)), n, bi, ep1, ust1, dst1)
	}
}

// Scan all blocks for single-use same-block same-epoch treeable expressions.
// local
func xaBeWasmTreeScanBlks(blks any, bi any, nb any, ust any, dst any) any {
	if (bi >= nb) {
		return alCons(ust, dst)
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		r := xaBeWasmTreeScanInsts(insts, 0, xaAirVNinsts(insts), bi, 0, ust, dst)
		tm := xaAirBlkTerm(b)
		ep := nth(0, r)
		ust1 := func() any {
			if (tm == nil) {
				return nth(1, r)
			} else {
				op := alStr(xaAirTermOp(tm))
				args := xaAirTermArgs(tm)
				u0 := xaBeWasmTreeRecUses(xaBeWasmOpsVars(args, nil), bi, ep, nth(1, r))
				if (alEqual(op, "switch") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
					return xaBeWasmTreeRecUses([]any{xaAirVOpArg1(alHead(args))}, bi, ep, u0)
				} else {
					return u0
				}
			}
		}()
		return xaBeWasmTreeScanBlks(blks, alWrap((bi + 1)), nb, ust1, nth(2, r))
	}
}

// Filter candidate defs `ks` to valid treed instructions `(name -> ins)`.
// local
func xaBeWasmTreeSelect(ks any, ucnt any, ublk any, uep any, dblk any, dep any, dins any, kc any, srm any, slots any, out any) any {
	if (ks == nil) {
		return out
	} else {
		k := alHead(ks)
		ok := (alEqual(alGet(ucnt, k), 1) &&
			alEqual(alGet(dblk, k), alGet(ublk, k)) &&
			alEqual(alGet(dep, k), alGet(uep, k)) &&
			(alGet(kc, k) == nil) &&
			(alGet(srm, k) == nil) &&
			(alGet(slots, k) == nil))
		return xaBeWasmTreeSelect(
			alTail(ks),
			ucnt,
			ublk,
			uep,
			dblk,
			dep,
			dins,
			kc,
			srm,
			slots,
			func() any { if alTruthy(ok) { return alPut(out, k, alGet(dins, k)) }; return out }(),
		)
	}
}

// Build intra-block single-use pure expression tree map `(ssa-name -> inst)` for `xa-be-wasm-mk-fx`.
func xaBeWasmBuildTrees(blks any, nb any, kc any, srm any, slots any) any {
	sc := xaBeWasmTreeScanBlks(
		blks,
		0,
		nb,
		[]any{map[any]any{}, map[any]any{}, map[any]any{}},
		[]any{map[any]any{}, map[any]any{}, map[any]any{}},
	)
	ust := alHead(sc)
	dst := alTail(sc)
	return xaBeWasmTreeSelect(
		mapKeys(nth(2, dst)),
		nth(0, ust),
		nth(1, ust),
		nth(2, ust),
		nth(0, dst),
		nth(1, dst),
		nth(2, dst),
		kc,
		srm,
		slots,
		map[any]any{},
	)
}

// Return the treed defining instruction of SSA name `nm`, or nil.
func xaBeWasmTreeOf(nm any, fx any) any {
	tm := alGet(fx, "tree")
	if (tm == nil) {
		return nil
	} else {
		return alGet(tm, nm)
	}
}

// Match a treed `l.shl`/`l.shr` half of a 64-bit rotate (`(list kind x k)` with `1 <= k <= 63`), else nil.
// local
func xaBeWasmRotHalf(opnd any, fx any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		tr := xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx)
		if (tr == nil) {
			return nil
		} else {
			op := alStr(xaAirInstOp(tr))
			args := xaAirInstArgs(tr)
			ds := xaAirInstDsts(tr)
			if ((alEqual(op, "l.shl") || alEqual(op, "l.shr")) &&
				pairp(ds) &&
				alEqual(xaBeWasmTyname(xaAirVDstType(alHead(ds))), "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
				numberp(xaAirVOpArg1(nth(1, args))) &&
				(xaAirVOpArg1(nth(1, args)) >= 1) &&
				(xaAirVOpArg1(nth(1, args)) <= 63)) {
				return []any{
					func() any { if alEqual(op, "l.shl") { return alSym("shl") }; return alSym("shr") }(),
					alHead(args),
					xaAirVOpArg1(nth(1, args)),
				}
			} else {
				return nil
			}
		}
	}
}

// Match `(l.or|l.xor|l.add (l.shl x k) (l.shr x (64-k)))` over treed shift halves, returning `(x . k)` or nil.
// local
func xaBeWasmRotlPair(op64 any, a0 any, a1 any, fx any) any {
	if (!((op64 == 132) || (op64 == 133) || (op64 == 124))) {
		return nil
	} else {
		h0 := xaBeWasmRotHalf(a0, fx)
		h1 := func() any { if (h0 == nil) { return nil }; return xaBeWasmRotHalf(a1, fx) }()
		if ((!(h1 == nil)) &&
			(!(alEq(alHead(h0), alHead(h1)))) &&
			alEqual(nth(1, h0), nth(1, h1)) &&
			(alWrap((nth(2, h0) + nth(2, h1))) == 64)) {
			return alCons(nth(1, h0), nth(2, func() any { if alEq(alHead(h0), alSym("shl")) { return h0 }; return h1 }()))
		} else {
			return nil
		}
	}
}

// Tail-recursively verify every leaf in worklist `wl` is a treed `l.zext (imm-type "i64") b1` over `l.and`.
// local
func xaBeWasmZextB1WlP(wl any, fx any, rem any) any {
	if (wl == nil) {
		return true
	} else if (rem <= 0) {
		return nil
	} else {
		opnd := alHead(wl)
		rest := alTail(wl)
		if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
			return nil
		} else {
			tr := xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx)
			if (tr == nil) {
				return nil
			} else {
				op := alStr(xaAirInstOp(tr))
				as := xaAirInstArgs(tr)
				if (alEqual(op, "l.zext") && (xaListLen(as) == 2) && alEqual(xaBeWasmOpty(nth(1, as), fx), "b1")) {
					return xaBeWasmZextB1WlP(rest, fx, alWrap((rem - 1)))
				} else if (alEqual(op, "l.and") && (xaListLen(as) == 2)) {
					return xaBeWasmZextB1WlP(alCons(nth(0, as), alCons(nth(1, as), rest)), fx, alWrap((rem - 1)))
				} else {
					return nil
				}
			}
		}
	}
}

// Tail-recursively flatten treed `l.zext b1` / `l.and` conjunction into its `b1` leaf operands (left-to-right).
// local
func xaBeWasmZextB1Leaves(wl any, fx any, acc any) any {
	if (wl == nil) {
		return reverse(acc)
	} else {
		opnd := alHead(wl)
		rest := alTail(wl)
		tr := xaBeWasmTreeOf(xaAirVOpArg1(opnd), fx)
		op := alStr(xaAirInstOp(tr))
		as := xaAirInstArgs(tr)
		if alEqual(op, "l.zext") {
			return xaBeWasmZextB1Leaves(rest, fx, alCons(nth(1, as), acc))
		} else {
			return xaBeWasmZextB1Leaves(alCons(nth(0, as), alCons(nth(1, as), rest)), fx, acc)
		}
	}
}

// Emit `b1` leaf operands combined with `i32.and` onto `acc`, leaving an `i32` 0/1 result on stack.
// local
func xaBeWasmEmitB1AndI32(bs any, firstP any, fx any, mc any, acc any) any {
	if (bs == nil) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmOp(alHead(bs), 127, nil, fx, mc, acc)
		a1 := func() any { if alTruthy(firstP) { return alHead(r) }; return alCons(113, alHead(r)) }()
		return xaBeWasmEmitB1AndI32(alTail(bs), nil, fx, alTail(r), a1)
	}
}

// Push a binary integer ALU expression onto the Wasm stack (peepholes `i64.rotl`, `i32.and` of `zext b1`, `& 0xffffffff`, `+ 0`, `- 0`).
func xaBeWasmPushAlu(ins any, op64 any, op32 any, fx any, mc any, acc any) any {
	d := alHead(xaAirInstDsts(ins))
	dt := xaBeWasmTyname(xaAirVDstType(d))
	b1p := alEqual(dt, "b1")
	args := xaAirInstArgs(ins)
	a0 := nth(0, args)
	a1 := nth(1, args)
	rot := func() any { if alEqual(dt, "i64") { return xaBeWasmRotlPair(op64, a0, a1, fx) }; return nil }()
	if alTruthy(b1p) {
		r := xaBeWasmOp2(args, 127, fx, mc, acc)
		return []any{alCons(op32, alHead(r)), alTail(r), 127}
	} else if (!(rot == nil)) {
		r := xaBeWasmOp(alHead(rot), 126, nil, fx, mc, acc)
		return []any{alCons(137, xaObjWasmI64Const(alTail(rot), alHead(r))), alTail(r), 126}
	} else if (alEqual(dt, "i64") && (op64 == 131) && alTruthy(xaBeWasmZextB1WlP([]any{a0, a1}, fx, 16))) {
		bs := xaBeWasmZextB1Leaves([]any{a0, a1}, fx, nil)
		r := xaBeWasmEmitB1AndI32(bs, true, fx, mc, acc)
		return []any{alCons(173, alHead(r)), alTail(r), 126}
	} else if ((op64 == 131) && alEq(xaAirVOpTag(a1), alSym("imm-i")) && (xaAirVOpArg1(a1) == 4294967295)) {
		r := xaBeWasmOp(a0, 126, nil, fx, mc, acc)
		return []any{xaBeWasmWrap(dt, alCons(173, alCons(167, alHead(r)))), alTail(r), 126}
	} else if ((op64 == 131) && alEq(xaAirVOpTag(a0), alSym("imm-i")) && (xaAirVOpArg1(a0) == 4294967295)) {
		r := xaBeWasmOp(a1, 126, nil, fx, mc, acc)
		return []any{xaBeWasmWrap(dt, alCons(173, alCons(167, alHead(r)))), alTail(r), 126}
	} else if (alEqual(dt, "i64") &&
		((op64 == 124) || (op64 == 125)) &&
		alEq(xaAirVOpTag(a1), alSym("imm-i")) &&
		(xaAirVOpArg1(a1) == 0)) {
		r := xaBeWasmOp(a0, 126, nil, fx, mc, acc)
		return []any{alHead(r), alTail(r), 126}
	} else if (alEqual(dt, "i64") &&
		(op64 == 124) &&
		alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
		(xaAirVOpArg1(a0) == 0)) {
		r := xaBeWasmOp(a1, 126, nil, fx, mc, acc)
		return []any{alHead(r), alTail(r), 126}
	} else {
		r := xaBeWasmOp2(args, 126, fx, mc, acc)
		return []any{xaBeWasmWrap(dt, alCons(op64, alHead(r))), alTail(r), 126}
	}
}

// Match a single 16-byte `v.load`/`v.store` whose offset is affine in `iv-nm` (`(l.add iv k)`), recording its
// instruction key in `nth 5` (`skip`) so `xa-be-wasm-emit-vmem` emits an unchecked `v128.load`/`v128.store`.
func xaBeWasmLhMatchV128(ins any, ii any, bi any, isBody any, ivNm any, defs any, hpm any, invMap any, valtbl any, aff any, sar3 any, cands any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	v128Ok := func() any {
		if alEqual(op, "v.load") {
			return alAnd(
				pairp(xaAirInstDsts(ins)),
				func() any {
					return xaBeWasmV128TyP(xaAirVDstType(alHead(xaAirInstDsts(ins))))
				},
			)
		} else {
			return alAnd(
				(xaListLen(args) >= 4),
				func() any {
					return xaBeWasmV128TyP(xaAirVOpType(nth(3, args), valtbl))
				},
			)
		}
	}()
	if ((!alTruthy(v128Ok)) || (xaListLen(args) < 3)) {
		return nil
	} else {
		bop := nth(1, args)
		oop := nth(2, args)
		if (!(alEq(xaAirVOpTag(bop), alSym("var")) && alEq(xaAirVOpTag(oop), alSym("var")))) {
			return nil
		} else {
			bsym := xaAirVOpArg1(bop)
			bnm := alStr(bsym)
			onm := alStr(xaAirVOpArg1(oop))
			m0 := xaBeWasmLhMatchIdx(onm, 1, 0, ivNm, aff, sar3)
			if ((!(m0 == nil)) && alTruthy(xaBeWasmLhInvP(bnm, defs, hpm, invMap))) {
				sh := alHead(m0)
				k := alTail(m0)
				e := (k + 16)
				key := alWrap((alWrap((bi * 4294967296)) + ii))
				ck := alCat(bnm, alCat(bytesByte(0), alCat("1:", alStr(sh))))
				prev := alGet(cands, ck)
				ent := func() any {
					if (prev == nil) {
						return []any{bsym, 1, sh, k, e, []any{key}, isBody, nil}
					} else {
						return []any{
							bsym,
							1,
							sh,
							func() any { if (k < nth(3, prev)) { return k }; return nth(3, prev) }(),
							func() any { if (e > nth(4, prev)) { return e }; return nth(4, prev) }(),
							alCons(key, nth(5, prev)),
							alOr(nth(6, prev), func() any { return isBody }),
							nth(7, prev),
						}
					}
				}()
				return alPut(cands, ck, ent)
			} else {
				return nil
			}
		}
	}
}

// True when scalar-only FFI type `ty` is an unboxed integer/bool (never calls `rt_ffi_box_f64` heap allocator).
// local
func xaBeWasmMcuIntTyP(ty any) any {
	s := alStr(ty)
	return (alEqual(s, "i64") ||
		alEqual(s, "int") ||
		alEqual(s, "u64") ||
		alEqual(s, "i32") ||
		alEqual(s, "u32") ||
		alEqual(s, "bool"))
}

// True when every runtime FFI marshaler possibly called by `xa-be-wasm-gen-export-mcu` is itself proven `nogc` (zero heap allocation).
func xaBeWasmMcuMarshalsNogcP(nogc any, mc any) any {
	return (((xaBeWasmFnInfo("rt_ffi_i64_to_val", mc) == nil) ||
			(!(alGet(nogc, "rt_ffi_i64_to_val") == nil))) &&
		((xaBeWasmFnInfo("rt_ffi_u64_to_val", mc) == nil) ||
			(!(alGet(nogc, "rt_ffi_u64_to_val") == nil))) &&
		((xaBeWasmFnInfo("rt_ffi_bool_to_val", mc) == nil) ||
			(!(alGet(nogc, "rt_ffi_bool_to_val") == nil))) &&
		((xaBeWasmFnInfo("rt_ffi_val_to_i64", mc) == nil) ||
			(!(alGet(nogc, "rt_ffi_val_to_i64") == nil))))
}

// True when export `d` has only non-allocating integer/bool params and scalar/void return.
func xaBeWasmExpNogcIntP(d any) any {
	rt := alStr(xaFfiExpRet(d))
	return alAnd(
		xaBeWasmMcuIntParamsOkP(xaFfiExpParams(d)),
		func() any {
			return alOr(alEqual(rt, "void"), func() any { return xaBeWasmMcuScalarTyP(rt) })
		},
	)
}

// local
func xaBeWasmMcuIntParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaBeWasmMcuIntTyP(alTail(alHead(ps)))) {
		return xaBeWasmMcuIntParamsOkP(alTail(ps))
	} else {
		return nil
	}
}

// True when scalar-only FFI type `ty` needs no host-memory exchange pointer (`alien_wasm_alloc`).
// local
func xaBeWasmMcuScalarTyP(ty any) any {
	s := alStr(ty)
	return alOr(xaBeWasmMcuIntTyP(s), func() any { return (alEqual(s, "f64") || alEqual(s, "f32")) })
}

// True when every export parameter in `ps` is pure scalar (no `c-ptr`, `c-str`, `c-bytes`).
// local
func xaBeWasmMcuParamsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xaBeWasmMcuScalarTyP(alTail(alHead(ps)))) {
		return xaBeWasmMcuParamsOkP(alTail(ps))
	} else {
		return nil
	}
}

// True when every export in `exps` uses only scalar params and scalar/void return.
func xaBeWasmExpsScalarOnlyP(exps any) any {
	if (exps == nil) {
		return true
	} else {
		d := alHead(exps)
		rt := alStr(xaFfiExpRet(d))
		if (alTruthy(xaBeWasmMcuParamsOkP(xaFfiExpParams(d))) &&
			(alEqual(rt, "void") || alTruthy(xaBeWasmMcuScalarTyP(rt)))) {
			return xaBeWasmExpsScalarOnlyP(alTail(exps))
		} else {
			return nil
		}
	}
}

// Verify all instructions `i..n-1` of a block never touch a TC slot >= 4096 nor `rt_wasm_ffi_*`.
// local
func xaBeWasmMcuInstsOkP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if alEqual(op, "l.tc.addr") {
			return nil
		} else if (alEqual(op, "l.tc.load") || alEqual(op, "l.tc.store")) {
			a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
			sinfo := func() any { if ((!(a0 == nil)) && alEq(xaAirVOpTag(a0), alSym("imm-sym"))) { return xaAirTcSlotInfo(alStr(xaAirVOpArg1(a0))) }; return nil }()
			if (pairp(sinfo) &&
				numberp(nth(0, sinfo)) &&
				(nth(0, sinfo) >= 0) &&
				(alWrap((nth(0, sinfo) + 8)) <= 4096)) {
				return xaBeWasmMcuInstsOkP(insts, alWrap((i + 1)), n)
			} else {
				return nil
			}
		} else if ((alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) &&
			alTruthy(func() any {
				cn := xaAirVCalleeName(args)
				return (stringp(cn) &&
					(alEqual(cn, "rt_wasm_ffi_alloc") ||
						alEqual(cn, "rt_wasm_ffi_free") ||
						alEqual(cn, "rt_wasm_ffi_grow") ||
						alEqual(cn, "rt_wasm_ffi_take")))
			}())) {
			return nil
		} else {
			return xaBeWasmMcuInstsOkP(insts, alWrap((i + 1)), n)
		}
	}
}

// Verify all blocks `bi..nb-1` of a function obey the compact 4 KiB TC & zero-FFI-alloc invariant.
// local
func xaBeWasmMcuBlksOkP(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return true
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		if alTruthy(xaBeWasmMcuInstsOkP(insts, 0, xaAirVNinsts(insts))) {
			return xaBeWasmMcuBlksOkP(blks, alWrap((bi + 1)), nb)
		} else {
			return nil
		}
	}
}

// Verify every AIR-L function in `fns` never touches TC offset >= 4096 nor `rt_wasm_ffi_*`.
func xaBeWasmFnsNoHighTcP(fns any) any {
	if (fns == nil) {
		return true
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		if alTruthy(xaBeWasmMcuBlksOkP(blks, 0, xaAirVNblks(blks))) {
			return xaBeWasmFnsNoHighTcP(alTail(fns))
		} else {
			return nil
		}
	}
}

// Pre-RT MCU candidate gate: explicit `--wasm-embedded` `--lib` module (keeps ordinary `--wasm-compact` FFI arena intact)
// with zero heap/syms/arena/ffi-cleanup/imports and scalar-only exports.
func xaBeWasmMcuCandP(td any, libP any, caps any, exps any, exts any, bcloFlbls any, ufns any) any {
	wo := nth(8, td)
	return alAnd(
		libP,
		func() any {
			return alAnd(
				pairp(exps),
				func() any {
					return alAnd(
						(!(wo == nil)),
						func() any {
							return alAnd(
								(!(alGet(wo, "compact") == nil)),
								func() any {
									return alAnd(
										(!(alGet(wo, "no-eh") == nil)),
										func() any {
											return alAnd(
												(!(alGet(wo, "no-simd") == nil)),
												func() any {
													return alAnd(
														(!(alGet(wo, "no-tail-call") == nil)),
														func() any {
															return alAnd(
																(!(alGet(wo, "strip") == nil)),
																func() any {
																	return alAnd(
																		alEqual(alGet(wo, "min-pages"), 1),
																		func() any {
																			return alAnd(
																				(alGet(wo, "stack-kib") == nil),
																				func() any {
																					return alAnd(
																						(alGet(caps, "uses-heap") == nil),
																						func() any {
																							return alAnd(
																								(alGet(caps, "uses-syms") == nil),
																								func() any {
																									return alAnd(
																										(alGet(caps, "uses-arena") == nil),
																										func() any {
																											return alAnd(
																												(alGet(caps, "uses-ffi-cleanup") == nil),
																												func() any {
																													return alAnd(
																														(exts == nil),
																														func() any {
																															return alAnd(
																																(bcloFlbls == nil),
																																func() any {
																																	return alAnd(xaBeWasmExpsScalarOnlyP(exps), func() any { return xaBeWasmFnsNoHighTcP(ufns) })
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

// Context-aware lowest shadow-stack address (8 KiB in 1-page MCU zero-GC mode, 135168 otherwise).
func xaBeWasmShadowLoMc(mc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return 8192
	} else {
		return xaBeWasmShadowLo()
	}
}

// Context-aware soft shadow-stack limit (12 KiB in 1-page MCU zero-GC mode, 200704 otherwise).
func xaBeWasmShadowSoftMc(mc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return 12288
	} else {
		return xaBeWasmShadowSoft()
	}
}

// Inline 61-bit fixnum tagging for scalar MCU export-c params (zero call on the hot path; exact `rt_ffi_*` slow path on overflow).
// local
func xaBeWasmMcuFfiInFast(i any, ty any, mc any, acc any) any {
	s := alStr(ty)
	if (alEqual(s, "i64") || alEqual(s, "int")) {
		return xaBeWasmAsm(
			acc,
			lget(i),
			i64(1152921504606846976),
			op(124),
			i64(61),
			op(136),
			op(80),
			if_(126),
			lget(i),
			i64(3),
			op(134),
			else_(),
			lget(i),
			callFn("rt_ffi_i64_to_val", mc),
			end(),
		)
	} else if alEqual(s, "u64") {
		return xaBeWasmAsm(
			acc,
			lget(i),
			i64(60),
			op(136),
			op(80),
			if_(126),
			lget(i),
			i64(3),
			op(134),
			else_(),
			lget(i),
			callFn("rt_ffi_u64_to_val", mc),
			end(),
		)
	} else if alEqual(s, "i32") {
		return xaBeWasmAsm(acc, lget(i), op(172), i64(3), op(134))
	} else if alEqual(s, "u32") {
		return xaBeWasmAsm(acc, lget(i), op(173), i64(3), op(134))
	} else {
		return xaBeWasmFfiIn(ty, mc, xaObjWasmLocalGet(i, acc))
	}
}

// Directly marshal scalar export-c params `i..` onto the Wasm operand stack (no shadow-stack frame, for nogc MCU exports).
func xaBeWasmMcuExpParams(ps any, i any, mc any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		return xaBeWasmMcuExpParams(
			alTail(ps),
			alWrap((i + 1)),
			mc,
			xaBeWasmMcuFfiInFast(i, alTail(alHead(ps)), mc, acc),
		)
	}
}

// Inline fixnum return unboxing for `i64`/`int` MCU exports using scratch i64 local `rloc` (falls back to `rt_ffi_val_to_i64`).
// local
func xaBeWasmMcuFfiOutFast(ret any, rloc any, mc any, acc any) any {
	s := alStr(ret)
	if (alEqual(s, "i64") || alEqual(s, "int")) {
		return xaBeWasmAsm(
			acc,
			ltee(rloc),
			i64(7),
			op(131),
			op(80),
			if_(126),
			lget(rloc),
			i64(3),
			op(135),
			else_(),
			lget(rloc),
			callFn("rt_ffi_val_to_i64", mc),
			end(),
		)
	} else {
		return xaBeWasmFfiOut(ret, mc, acc)
	}
}

// Refresh bounds-check globals during `__wasm_rt_init` in 1-page MCU mode so hot exports skip `memory.size`.
func xaBeWasmInitSyncMemlim(mc any, acc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return xaBeWasmAsm(acc, callFn("rt_wasm_sync_memlim", mc))
	} else {
		return acc
	}
}

// Emit a compact zero-frame export-c wrapper for `mcu-nogc` + `--wasm-no-eh` when `afn` is `nogc`.
// Uses a single cold-path branch for init/reset/lasterr-clear and inline 61-bit fixnum marshaling (zero runtime calls on hot path).
func xaBeWasmGenExportMcu(csym any, pvts any, rvt any, ps any, info any, ret any, mc any) any {
	wlm := alGet(mc, "wleaf-map")
	wle := func() any { if ((!(wlm == nil)) && (alGet(alGet(mc, "caps"), "has-big") == nil)) { return alGet(wlm, csym) }; return nil }()
	if (!(wle == nil)) {
		return xaBeWasmGenExportLeaf(csym, pvts, rvt, ps, wle, ret, mc)
	} else {
		rloc := xaListLen(pvts)
		needRloc := func() any {
			s := alStr(ret)
			return (alEqual(s, "i64") || alEqual(s, "int"))
		}()
		call0 := xaObjWasmCall(nth(0, info), xaBeWasmMcuExpParams(ps, 0, mc, nil))
		call := func() any { if (xaBeWasmInfoRvt(info) == nil) { return xaObjWasmI64Const(7, call0) }; return xaBeWasmConv(xaBeWasmInfoRvt(info), 126, xaBeWasmCallLegacy(info, call0)) }()
		wo := alGet(mc, "wo")
		fixed1P := ((!(wo == nil)) && alEqual(alGet(wo, "max-pages"), 1))
		le := xaBeWasmLasterr(mc)
		scr24 := (xaBeWasmScratch(mc) + 24)
		a0 := xaBeWasmAsm(
			nil,
			gget(xaBeWasmGInited()),
			i32(2),
			op(115),
			gget(xaBeWasmGAct()),
			op(114),
			gget(xaBeWasmGLeafErr()),
			i64(0),
			op(82),
			op(114),
			i32(le),
			mem(45, 0, 0),
			op(114),
			i32(scr24),
			mem(40, 2, 0),
			op(114),
			if_(64),
			gget(xaBeWasmGAct()),
			if_(64),
			callFn("rt_wasm_reset_state", mc),
			end(),
			i32(1),
			gset(xaBeWasmGAct()),
			gget(xaBeWasmGInited()),
			i32(2),
			op(72),
			if_(64),
			callFn("__wasm_rt_init", mc),
			end(),
			i32(le),
			i32(0),
			mem(58, 0, 0),
			i32(scr24),
			i32(0),
			mem(54, 2, 0),
			i32(2),
			gset(xaBeWasmGInited()),
			i64(0),
			gset(xaBeWasmGLeafErr()),
			end(),
			i32(1),
			gset(xaBeWasmGAct()),
		)
		a1 := func() any { if alTruthy(fixed1P) { return a0 }; return xaBeWasmAsm(a0, callFn("rt_wasm_sync_memlim", mc)) }()
		a2 := xaBeWasmAsm(a1, xaBeWasmAccAppend(call), xaBeWasmMcuFfiOutFast(ret, rloc, mc), xaBeWasmLeave())
		return []any{
			csym,
			pvts,
			func() any { if (rvt == nil) { return nil }; return []any{rvt} }(),
			func() any { if alTruthy(needRloc) { return []any{126} }; return nil }(),
			a2,
		}
	}
}

// Match one pure 1-inst `l.lt`/`l.eq`/`l.ne` decision node on `scrut` (`i64`) in `blk`.
// Returns `(list kind scrut key tref eref)` where `kind` is `'lt` or `'eq`, or nil.
// local
func xaBeWasmDtMatchBlk(blk any, b any, scrut any, fdef any, valtbl any, singleP any) any {
	insts := xaAirBlkInsts(blk)
	ni := alLen(insts)
	tm := xaAirBlkTerm(blk)
	top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
	if (!(alEqual(top, "br") &&
		(xaListLen(ta) == 3) &&
		alEq(xaAirVOpTag(nth(0, ta)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, ta)), alSym("blk-ref")) &&
		alEq(xaAirVOpTag(nth(2, ta)), alSym("blk-ref")) &&
		alTruthy(func() any { if alTruthy(singleP) { return (ni == 1) }; return (ni >= 1) }()))) {
		return nil
	} else {
		cn := xaAirVOpArg1(nth(0, ta))
		ci := func() any { if alTruthy(singleP) { return alVecRef(insts, 0) }; return alGet(fdef, cn) }()
		ds := func() any { if (ci == nil) { return nil }; return xaAirInstDsts(ci) }()
		dstOk := ((!alTruthy(singleP)) ||
			(pairp(ds) && (alTail(ds) == nil) && alEqual(xaAirVDstName(alHead(ds)), cn)))
		cop := func() any { if ((ci == nil) || (!alTruthy(dstOk))) { return "" }; return alStr(xaAirInstOp(ci)) }()
		as := func() any { if ((ci == nil) || (!alTruthy(dstOk))) { return nil }; return xaAirInstArgs(ci) }()
		if (alEqual(cop, "l.lt") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			((scrut == nil) || alEqual(xaAirVOpArg1(nth(0, as)), scrut)) &&
			alTruthy(xaAirOptLAfS60P(xaAirVOpArg1(nth(1, as)))) &&
			alEqual(alStr(xaAirVOpType(nth(0, as), valtbl)), "i64") &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil)) {
			return []any{alSym("lt"), xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)), nth(1, ta), nth(2, ta)}
		} else if ((alEqual(cop, "l.eq") || alEqual(cop, "l.ne")) &&
			(xaListLen(as) == 2) &&
			(nth(2, nth(1, ta)) == nil) &&
			(nth(2, nth(2, ta)) == nil)) {
			vi := xaAirOptLAfVarImm(as)
			if ((!(vi == nil)) &&
				((scrut == nil) || alEqual(alHead(vi), scrut)) &&
				alTruthy(xaAirOptLAfS60P(alTail(vi))) &&
				alEqual(alStr(xaAirVOpType([]any{alSym("var"), alHead(vi)}, valtbl)), "i64")) {
				if alEqual(cop, "l.eq") {
					return []any{alSym("eq"), alHead(vi), alTail(vi), nth(1, ta), nth(2, ta)}
				} else {
					return []any{alSym("eq"), alHead(vi), alTail(vi), nth(2, ta), nth(1, ta)}
				}
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Tail-recursively walk internal single-pred decision-tree blocks `wl` (items `(list nid lo hi)`) on `scrut`,
// enforcing that every `l.eq` arm key lies strictly within the `[lo, hi]` interval implied by dominating `l.lt` edges.
// local
func xaBeWasmDtWalk(wl any, scrut any, blks any, blkidx any, ic any, fdef any, vt any, ublk any, dref any, arms any, keys any, seen any) any {
	if (wl == nil) {
		if (dref == nil) {
			return nil
		} else {
			return []any{arms, dref, seen}
		}
	} else {
		it := alHead(wl)
		rest := alTail(wl)
		nid := nth(0, it)
		lo := nth(1, it)
		hi := nth(2, it)
		if ((nid == 0) ||
			alHas(seen, nid) ||
			(!(alGet(ic, nid) == 1)) ||
			((!(lo == nil)) && (!(hi == nil)) && (lo > hi))) {
			return nil
		} else {
			blk := alVecRef(blks, nid)
			if (!(xaAirBlkParams(blk) == nil)) {
				return nil
			} else {
				m := xaBeWasmDtMatchBlk(blk, nid, scrut, fdef, vt, true)
				if (m == nil) {
					return nil
				} else {
					ds := xaAirInstDsts(alVecRef(xaAirBlkInsts(blk), 0))
					cn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
					u := func() any { if (cn == nil) { return -1 }; return alGet(ublk, cn) }()
					if (!((u == nil) || (u == nid))) {
						return nil
					} else {
						seen1 := alPut(seen, nid, true)
						if alEq(nth(0, m), alSym("lt")) {
							piv := nth(2, m)
							lid := alGet(blkidx, nth(1, nth(3, m)))
							rid := alGet(blkidx, nth(1, nth(4, m)))
							lHi := func() any { if ((hi == nil) || ((piv - 1) < hi)) { return (piv - 1) }; return hi }()
							rLo := func() any { if ((lo == nil) || (piv > lo)) { return piv }; return lo }()
							if ((lid == nil) || (rid == nil)) {
								return nil
							} else {
								return xaBeWasmDtWalk(
									alCons([]any{lid, lo, lHi}, alCons([]any{rid, rLo, hi}, rest)),
									scrut,
									blks,
									blkidx,
									ic,
									fdef,
									vt,
									ublk,
									dref,
									arms,
									keys,
									seen1,
								)
							}
						} else {
							kv := nth(2, m)
							aref := nth(3, m)
							eref := nth(4, m)
							if (alHas(keys, kv) || ((!(lo == nil)) && (kv < lo)) || ((!(hi == nil)) && (kv > hi))) {
								return nil
							} else {
								arms1 := alCons(alCons(kv, aref), arms)
								keys1 := alPut(keys, kv, true)
								if ((nth(2, eref) == nil) &&
									alTruthy(func() any {
										eid := alGet(blkidx, nth(1, eref))
										return ((!(eid == nil)) &&
											(alGet(ic, eid) == 1) &&
											(!(alHas(seen1, eid))) &&
											(!(xaBeWasmDtMatchBlk(alVecRef(blks, eid), eid, scrut, fdef, vt, true) == nil)))
									}())) {
									return xaBeWasmDtWalk(
										alCons([]any{alGet(blkidx, nth(1, eref)), lo, hi}, rest),
										scrut,
										blks,
										blkidx,
										ic,
										fdef,
										vt,
										ublk,
										dref,
										arms1,
										keys1,
										seen1,
									)
								} else if ((dref == nil) || alEqual(dref, eref)) {
									return xaBeWasmDtWalk(rest, scrut, blks, blkidx, ic, fdef, vt, ublk, eref, arms1, keys1, seen1)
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
}

// Check whether all keys in `arms` are multiples of 8 (and find `lo, hi` bounds).
// local
func xaBeWasmDtKeysInfo(arms any, all8 any, lo any, hi any) any {
	if (arms == nil) {
		return []any{all8, lo, hi}
	} else {
		k := alHead(alHead(arms))
		d8 := alAnd(all8, func() any { return (alMod(k, 8) == 0) })
		return xaBeWasmDtKeysInfo(
			alTail(arms),
			d8,
			func() any { if ((lo == nil) || (k < lo)) { return k }; return lo }(),
			func() any { if ((hi == nil) || (k > hi)) { return k }; return hi }(),
		)
	}
}

// Build `(sw-arm key bref)` list from `(key . bref)` pairs, optionally dividing keys by 8 for `val` switch.
// local
func xaBeWasmDtMkArms(arms any, div8 any, acc any) any {
	if (arms == nil) {
		return reverse(acc)
	} else {
		p := alHead(arms)
		k := func() any { if alTruthy(div8) { return alDiv(alHead(p), 8) }; return alHead(p) }()
		return xaBeWasmDtMkArms(alTail(arms), div8, alCons([]any{alSym("sw-arm"), k, alTail(p)}, acc))
	}
}

// Scan blocks `b..nb-1` for a pure `l.lt`/`l.eq` decision tree convertible to a dense Wasm `switch` (`br_table`).
// local
func xaBeWasmDtScan(blks any, b any, nb any, blkidx any, ic any, fdef any, vt any, ublk any) any {
	if (b >= nb) {
		return nil
	} else {
		blk := alVecRef(blks, b)
		m := xaBeWasmDtMatchBlk(blk, b, nil, fdef, vt, nil)
		if (m == nil) {
			return xaBeWasmDtScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
		} else {
			scrut := nth(1, m)
			wk := func() any {
				if alEq(nth(0, m), alSym("lt")) {
					piv := nth(2, m)
					lid := alGet(blkidx, nth(1, nth(3, m)))
					rid := alGet(blkidx, nth(1, nth(4, m)))
					if ((lid == nil) || (rid == nil)) {
						return nil
					} else {
						return xaBeWasmDtWalk(
							[]any{[]any{lid, nil, (piv - 1)}, []any{rid, piv, nil}},
							scrut,
							blks,
							blkidx,
							ic,
							fdef,
							vt,
							ublk,
							nil,
							nil,
							map[any]any{},
							alPut(map[any]any{}, b, true),
						)
					}
				} else {
					eref := nth(4, m)
					if (!(nth(2, eref) == nil)) {
						return nil
					} else {
						eid := alGet(blkidx, nth(1, eref))
						if (eid == nil) {
							return nil
						} else {
							return xaBeWasmDtWalk(
								[]any{[]any{eid, nil, nil}},
								scrut,
								blks,
								blkidx,
								ic,
								fdef,
								vt,
								ublk,
								nil,
								[]any{alCons(nth(2, m), nth(3, m))},
								alPut(map[any]any{}, nth(2, m), true),
								alPut(map[any]any{}, b, true),
							)
						}
					}
				}
			}()
			if (wk == nil) {
				return xaBeWasmDtScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
			} else {
				arms := nth(0, wk)
				dref := nth(1, wk)
				seen := nth(2, wk)
				narms := xaListLen(arms)
				if ((narms < 4) || (!(alTruthy(xaAirOptLAfTargetsSafeP(arms, dref, seen, blkidx))))) {
					return xaBeWasmDtScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
				} else {
					ki := xaBeWasmDtKeysInfo(arms, true, nil, nil)
					si := alGet(fdef, scrut)
					vScrut := func() any {
						if (alTruthy(nth(0, ki)) &&
							(!(si == nil)) &&
							alEqual(alStr(xaAirInstOp(si)), "l.val.bits") &&
							pairp(xaAirInstArgs(si)) &&
							alEq(xaAirVOpTag(alHead(xaAirInstArgs(si))), alSym("var"))) {
							return alHead(xaAirInstArgs(si))
						} else {
							return nil
						}
					}()
					div8 := (!(vScrut == nil))
					lo := func() any { if alTruthy(div8) { return alDiv(nth(1, ki), 8) }; return nth(1, ki) }()
					hi := func() any { if alTruthy(div8) { return alDiv(nth(2, ki), 8) }; return nth(2, ki) }()
					span := (hi - lo)
					if ((span <= 255) && (span <= alWrap((3 * narms)))) {
						return []any{
							b,
							func() any { if alTruthy(div8) { return vScrut }; return []any{alSym("var"), scrut} }(),
							xaBeWasmDtMkArms(xaAirOptLAfSortArms(arms, nil), div8, nil),
							dref,
						}
					} else {
						return xaBeWasmDtScan(blks, alWrap((b + 1)), nb, blkidx, ic, fdef, vt, ublk)
					}
				}
			}
		}
	}
}

// Convert dense `l.lt`/`l.eq` decision trees in `fn` into O(1) `switch` (`br_table`) for Wasm32.
func xaBeWasmDtreeToSwitchFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := alLen(blks)
	if ((nb < 5) ||
		alTruthy(xaAirOptHasHandlerP(blks, 0, nb)) ||
		alTruthy(xaAirOptLIcHasHcaseP(blks, 0, nb))) {
		return fn
	} else {
		bi := xaAirFnBlkidx(fn)
		vt := xaAirFnValtbl(fn)
		ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
		fdef := xaAirOptLAfFdefBlks(blks, 0, nb, map[any]any{})
		ub := xaAirOptLAfVarUblk(blks, 0, nb, map[any]any{})
		hit := xaBeWasmDtScan(blks, 0, nb, bi, ic, fdef, vt, ub)
		if (hit == nil) {
			return fn
		} else {
			b0 := nth(0, hit)
			blk := alVecRef(blks, b0)
			nterm := xaAirMkTerm(
				"switch",
				alCons(nth(1, hit), xaAppendFast(nth(2, hit), []any{nth(3, hit)})),
				xaAirTermSrc(xaAirBlkTerm(blk)),
				nil,
			)
			nblk := xaAirMkBlk(
				xaAirBlkId(blk),
				xaAirBlkName(blk),
				xaAirBlkParams(blk),
				xaAirBlkInsts(blk),
				nterm,
				xaAirBlkAttrs(blk),
			)
			nb2 := xaAirOptLFdRebuild(blks, 0, nb, alPut(map[any]any{}, b0, nblk), nil)
			return xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFnBi(fn, nb2, bi)))
		}
	}
}

// Peel linear entry fixnum guards off pure-scalar leaf `fn` into a guard-free tagged clone named `cnm`, or nil.
// local
func xaBeWasmPeelTaggedLeaf(fn any, cnm any, params any, retTy any) any {
	if (!((alEqual(retTy, "i64") || alEqual(retTy, "int")) &&
		alTruthy(xaBeX64LeafAirOkP(fn, params, retTy)))) {
		return nil
	} else {
		blks := xaAirFnBlocks(fn)
		nb := alLen(blks)
		bi := xaAirFnBlkidx(fn)
		ic := xaAirOptLIcIncnts(blks, 0, nb, bi, map[any]any{})
		pl := xaBeLeafUtPeel(0, blks, bi, ic, map[any]any{}, 8, nil)
		bodyBid := nth(0, pl)
		aliases := reverse(nth(1, pl))
		rc := xaBeLeafUtReach([]any{bodyBid}, blks, bi, map[any]any{}, nil)
		ord := alTail(rc)
		if ((bodyBid == 0) || (!(alTruthy(xaBeLeafUtCfgOkP(ord, bodyBid, blks))))) {
			return nil
		} else {
			alI := xaBeWasmPeelBitsInsts(aliases, nil)
			nblks := xaBeWasmPeelRebuild(ord, 0, blks, bodyBid, xaAirFnParams(fn), alI, nil)
			fn0 := xaAirMkFn(
				cnm,
				xaAirFnParams(fn),
				xaAirFnRets(fn),
				0,
				0,
				nblks,
				nil,
				nil,
				nil,
				[]any{"loop-opt"},
			)
			fn1 := xaAirOptDceFn(xaAirOptPruneUnreachable(xaAirOptRebuildFn(fn0, nblks)))
			chk := xaAirVerifyModOpts(xaAirMkMod("wlt_chk", nil, []any{fn1}, nil), nil)
			if alTruthy(alHead(chk)) {
				return fn1
			} else {
				return nil
			}
		}
	}
}

// local
func xaBeWasmPeelBitsInsts(aliases any, acc any) any {
	if (aliases == nil) {
		return reverse(acc)
	} else {
		a := alHead(aliases)
		return xaBeWasmPeelBitsInsts(
			alTail(aliases),
			alCons(xaAirMkInst(
				[]any{[]any{alHead(a), "i64"}},
				"l.val.bits",
				[]any{[]any{alSym("var"), alTail(a)}},
				nil,
				nil,
				nil,
			), acc),
		)
	}
}

// local
func xaBeWasmPeelRebuild(ord any, idx any, blks any, bodyBid any, fps any, alI any, acc any) any {
	if (ord == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		b := alHead(ord)
		blk := alVecRef(blks, b)
		isE := (b == bodyBid)
		bi := xaAirBlkInsts(blk)
		ni := func() any { if alTruthy(isE) { return xaAirListToVec(xaAppendFast(alI, reverse(xaAirOptLIcPushVec(bi, 0, alLen(bi), nil)))) }; return bi }()
		nb := xaAirMkBlk(
			idx,
			xaAirBlkName(blk),
			func() any { if alTruthy(isE) { return fps }; return nil }(),
			ni,
			xaAirBlkTerm(blk),
			xaAirBlkAttrs(blk),
		)
		return xaBeWasmPeelRebuild(alTail(ord), alWrap((idx + 1)), blks, bodyBid, fps, nil, alCons(nb, acc))
	}
}

// Map all user functions through `xa-be-wasm-dtree-to-switch-fn`.
// local
func xaBeWasmDtreeFns(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaBeWasmDtreeFns(alTail(fns), alCons(xaBeWasmDtreeToSwitchFn(alHead(fns)), acc))
	}
}

// True when every param type in `ps` is an inline-checkable integer for `xa-be-wasm-gen-export-leaf`.
// local
func xaBeWasmLeafPsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(func() any {
		s := alStr(alTail(alHead(ps)))
		return (alEqual(s, "i64") ||
			alEqual(s, "int") ||
			alEqual(s, "u64") ||
			alEqual(s, "i32") ||
			alEqual(s, "u32"))
	}()) {
		return xaBeWasmLeafPsOkP(alTail(ps))
	} else {
		return nil
	}
}

// Global index of the pure-leaf error/init-state flag (`$g_leaf_err`, i64 with bit 60 set when dirty):
// 0=clean, (1<<60)|1=i64/u64 ovf, (1<<60)|3=lasterr-buf, (1<<60)|4=init-bad.
func xaBeWasmGLeafErr() any {
	return 27
}

// Raw 61-bit overflow string matching `rt_d_msg_i64ovf` (reused at `xstr_<sid>+16` when already interned).
// local
func xaBeWasmMsgI64ovfRaw() any {
	return "i64 overflow: value is outside the 61-bit i64 range (-1152921504606846976 to 1152921504606846975)\n"
}

// Static NUL-terminated overflow message returned by `alien_last_error` when `rt_d_msg_i64ovf` was shaken out.
func xaBeWasmMsgI64ovf() any {
	return alCat("LispError: ", xaBeWasmMsgI64ovfRaw())
}

// Append bytes to the linear-memory `lasterr` buffer, resetting stale length if a zero-call leaf cleared `$g_leaf_err`.
func xaBeWasmLasterrAppendVec(lsrc any, ln any, lt any, mc any, acc any) any {
	scr24 := (xaBeWasmScratch(mc) + 24)
	return xaBeWasmAsm(
		xaBeWasmBufAppend(
			xaBeWasmLasterr(mc),
			4095,
			scr24,
			lsrc,
			ln,
			lt,
			true,
			xaBeWasmAsm(
				acc,
				gget(xaBeWasmGLeafErr()),
				i64(1152921504606846979),
				op(82),
				if_(64),
				i32(scr24),
				i32(0),
				mem(54, 2, 0),
				end(),
			),
		),
		gget(xaBeWasmGInited()),
		i32(2),
		op(70),
		if_(64),
		i32(3),
		gset(xaBeWasmGInited()),
		end(),
		i64(1152921504606846979),
		gset(xaBeWasmGLeafErr()),
	)
}

// Build the Wasm body of `alien_last_error`, preserving the `"LispError: "` prefix on `$g_leaf_err == (1<<60)|1`:
// when both `"LispError: "` and `rt_d_msg_i64ovf` are already interned, stitches them into `lasterr` via `memory.copy`
// (avoiding duplicating the 107 B string); otherwise returns static `rt_wasm_msg_i64ovf` directly.
func xaBeWasmLastErrorBody(mc any) any {
	hasWl := pairp(mapKeys(alGet(mc, "wleaf-map")))
	le := xaBeWasmLasterr(mc)
	cm := alGet(mc, "cmod")
	ovfSid := func() any { if (alTruthy(hasWl) && (!(cm == nil))) { return xaSbGetVal(xaBeWasmMsgI64ovfRaw(), xaCmodXcmstrs(cm)) }; return nil }()
	pfxSid := func() any { if (!(ovfSid == nil)) { return xaSbGetVal("LispError: ", xaCmodXcmstrs(cm)) }; return nil }()
	reuseP := ((!(ovfSid == nil)) && (!(pfxSid == nil)))
	ovfArm := func() any {
		if alTruthy(reuseP) {
			return xaBeWasmAsm(
				nil,
				i32(le),
				xaBeWasmAddr32(xaObjSym("xstr_", pfxSid, cm), 16),
				i32(11),
				mcopy(),
				i32((le + 11)),
				xaBeWasmAddr32(xaObjSym("xstr_", ovfSid, cm), 16),
				i32((alLen(xaBeWasmMsgI64ovfRaw()) + 1)),
				mcopy(),
				i32(le),
			)
		} else {
			return xaBeWasmAddr32("rt_wasm_msg_i64ovf", 0, nil)
		}
	}()
	if alTruthy(hasWl) {
		return xaBeWasmAsm(
			xaAppendFast(
				ovfArm,
				xaBeWasmAsm(nil, gget(xaBeWasmGLeafErr()), i64(1152921504606846977), op(81), if_(127)),
			),
			else_(),
			gget(xaBeWasmGLeafErr()),
			i64(1152921504606846979),
			op(81),
			if_(127),
			i32(le),
			mem(45, 0, 0),
			if_(127),
			i32(le),
			else_(),
			i32(0),
			end(),
			else_(),
			i32(0),
			end(),
			end(),
		)
	} else {
		return xaBeWasmAsm(nil, i32(le), mem(45, 0, 0), if_(127), i32(le), else_(), i32(0), end())
	}
}

// Build the shared outlined cold helper `rt_wasm_leaf_cold(ov: i32)` for non-inlined leaf exports.
// Reports 61-bit overflow via `$g_leaf_err = (1<<60)|1` + `unreachable` so `rt_ffi_i64_to_val` / `rt_d_msg_i64ovf` can shake out.
func xaBeWasmLeafColdBody(mc any) any {
	le := xaBeWasmLasterr(mc)
	scr24 := (xaBeWasmScratch(mc) + 24)
	return xaBeWasmAsm(
		nil,
		gget(xaBeWasmGAct()),
		if_(64),
		callFn("rt_wasm_reset_state", mc),
		end(),
		i32(1),
		gset(xaBeWasmGAct()),
		gget(xaBeWasmGInited()),
		i32(2),
		op(72),
		if_(64),
		callFn("__wasm_rt_init", mc),
		end(),
		i32(le),
		i32(0),
		mem(58, 0, 0),
		i32(scr24),
		i32(0),
		mem(54, 2, 0),
		i32(2),
		gset(xaBeWasmGInited()),
		i64(0),
		gset(xaBeWasmGLeafErr()),
		lget(0),
		if_(64),
		i64(1152921504606846977),
		gset(xaBeWasmGLeafErr()),
		unreach(),
		end(),
		i32(0),
		gset(xaBeWasmGAct()),
	)
}

// Re-fold single-use `(l.add (l.shl x (i k)) x)` (`k in 4..16`) into 1-insn `(l.mul x (i (2^k+1)))` for compact Wasm32 leaves.
// local
func xaBeWasmFoldMul2k1Insts(insts any, i any, n any, shM any, uc any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		as := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) &&
			alEqual(op, "l.shl") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			numberp(xaAirVOpArg1(nth(1, as))) &&
			(xaAirVOpArg1(nth(1, as)) >= 4) &&
			(xaAirVOpArg1(nth(1, as)) <= 16) &&
			alEqual(alGet(uc, dn), 1)) {
			return xaBeWasmFoldMul2k1Insts(
				insts,
				alWrap((i + 1)),
				n,
				alPut(shM, dn, alCons(xaAirVOpArg1(nth(0, as)), xaAirVOpArg1(nth(1, as)))),
				uc,
				alCons(ins, acc),
			)
		} else if ((!(dn == nil)) &&
			alEqual(op, "l.add") &&
			(xaListLen(as) == 2) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("var"))) {
			v0 := xaAirVOpArg1(nth(0, as))
			v1 := xaAirVOpArg1(nth(1, as))
			h0 := alGet(shM, v0)
			h1 := alGet(shM, v1)
			hit := func() any {
				if ((!(h0 == nil)) && alEqual(alHead(h0), v1)) {
					return h0
				} else if ((!(h1 == nil)) && alEqual(alHead(h1), v0)) {
					return h1
				} else {
					return nil
				}
			}()
			if (hit == nil) {
				return xaBeWasmFoldMul2k1Insts(insts, alWrap((i + 1)), n, shM, uc, alCons(ins, acc))
			} else {
				ni := xaAirMkInst(
					ds,
					"l.mul",
					[]any{
						[]any{alSym("var"), alHead(hit)},
						[]any{alSym("imm-i"), alWrap((alWrap(alShl(1, alTail(hit))) + 1))},
					},
					xaAirInstFacts(ins),
					xaAirInstSrc(ins),
					xaAirInstAttrs(ins),
				)
				return xaBeWasmFoldMul2k1Insts(insts, alWrap((i + 1)), n, shM, uc, alCons(ni, acc))
			}
		} else {
			return xaBeWasmFoldMul2k1Insts(insts, alWrap((i + 1)), n, shM, uc, alCons(ins, acc))
		}
	}
}

// local
func xaBeWasmFoldMul2k1Fn(fn any) any {
	blks := xaAirFnBlocks(fn)
	if (!(alLen(blks) == 1)) {
		return fn
	} else {
		blk := alVecRef(blks, 0)
		insts := xaAirBlkInsts(blk)
		n := alLen(insts)
		uc := alTail(xaBeLeafUtScanInsts(insts, 0, n, map[any]any{}, map[any]any{}))
		ni := xaAirListToVec(xaBeWasmFoldMul2k1Insts(insts, 0, n, map[any]any{}, uc, nil))
		nblk := xaAirMkBlk(0, xaAirBlkName(blk), xaAirBlkParams(blk), ni, xaAirBlkTerm(blk), xaAirBlkAttrs(blk))
		nblks := xaAirListToVec([]any{nblk})
		return xaAirOptDceFn(xaAirOptRebuildFn(fn, nblks))
	}
}

// True when every operand in `as` is a pure scalar (`var`, `imm-i`, `type`, or `blk-ref`) with zero data/global refs.
// local
func xaBeWasmPureArgsP(as any) any {
	if (as == nil) {
		return true
	} else if alTruthy(func() any {
		tg := xaAirVOpTag(alHead(as))
		return (alEq(tg, alSym("var")) ||
			alEq(tg, alSym("imm-i")) ||
			alEq(tg, alSym("type")) ||
			alEq(tg, alSym("blk-ref")))
	}()) {
		return xaBeWasmPureArgsP(alTail(as))
	} else {
		return nil
	}
}

// True when AIR-L op `op` is a pure total scalar ALU/compare/select/copy op reading zero memory, globals, or runtime state.
// local
func xaBeWasmPureOpP(op any) any {
	return (alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.mul") ||
		alEqual(op, "l.and") ||
		alEqual(op, "l.or") ||
		alEqual(op, "l.xor") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.sar") ||
		alEqual(op, "l.neg") ||
		alEqual(op, "l.not") ||
		alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge") ||
		alEqual(op, "l.select") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext") ||
		alEqual(op, "l.trunc") ||
		alEqual(op, "l.copy") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.fix.word") ||
		alEqual(op, "h.refine"))
}

// local
func xaBeWasmBlkRtFreeP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		ins := alVecRef(insts, i)
		if (alTruthy(xaBeWasmPureOpP(alStr(xaAirInstOp(ins)))) &&
			alTruthy(xaBeWasmPureArgsP(xaAirInstArgs(ins)))) {
			return xaBeWasmBlkRtFreeP(insts, alWrap((i + 1)), n)
		} else {
			return nil
		}
	}
}

// True when every block in `fn` is a pure total scalar function reading zero memory/globals/rt_val_t/calls (safe pre-init).
// local
func xaBeWasmFnRtFreeP(blks any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		insts := xaAirBlkInsts(blk)
		tm := xaAirBlkTerm(blk)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alTruthy(xaBeWasmBlkRtFreeP(insts, 0, alLen(insts))) &&
			(alEqual(top, "ret") || alEqual(top, "jump") || alEqual(top, "br") || alEqual(top, "switch")) &&
			alTruthy(xaBeWasmPureArgsP(xaAirTermArgs(tm)))) {
			return xaBeWasmFnRtFreeP(blks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

// Build pure-scalar leaf clones for qualifying `export-c` entries; returns `(cons extra-fns wleaf-map)`.
// local
func xaBeWasmCollectLeafClones(exps any, ufns any, extra any, wlm any) any {
	if (exps == nil) {
		return alCons(reverse(extra), wlm)
	} else {
		d := alHead(exps)
		csym := xaFfiExpCSym(d)
		afnNm := alStr(xaFfiExpAlienFn(d))
		ps := xaFfiExpParams(d)
		retTy := alStr(xaFfiExpRet(d))
		fn := func() any { if ((alEqual(retTy, "i64") || alEqual(retTy, "int")) && alTruthy(xaBeWasmLeafPsOkP(ps))) { return xaBeWasmFindFn(afnNm, ufns) }; return nil }()
		if (fn == nil) {
			return xaBeWasmCollectLeafClones(alTail(exps), ufns, extra, wlm)
		} else {
			ut := xaBeLeafUntagAir(fn, ps, retTy)
			if (!(ut == nil)) {
				nnz := xaBeLeafUntagNnzAir(ut)
				ut0 := func() any { if (nnz == nil) { return ut }; return nnz }()
				ut1 := xaBeWasmFoldMul2k1Fn(ut0)
				cnm := alCat("xa__wlu_", csym)
				cfn := xaBeWasmDtreeToSwitchFn(
					xaAirMkFn(
						cnm,
						xaAirFnParams(ut1),
						xaAirFnRets(ut1),
						xaAirFnEffects(ut1),
						xaAirFnCaps(ut1),
						xaAirFnBlocks(ut1),
						xaAirFnValtbl(ut1),
						xaAirFnValord(ut1),
						xaAirFnBlkidx(ut1),
						[]any{"loop-opt"},
					),
				)
				cblks := xaAirFnBlocks(cfn)
				oneBlkP := (alLen(cblks) == 1)
				return xaBeWasmCollectLeafClones(
					alTail(exps),
					ufns,
					alCons(cfn, extra),
					alPut(wlm, csym, []any{alSym("untagged"), cnm, (!(nnz == nil)), oneBlkP, true}),
				)
			} else {
				tl := xaBeWasmPeelTaggedLeaf(fn, alCat("xa__wlt_", csym), ps, retTy)
				if (!(tl == nil)) {
					cfn := xaBeWasmDtreeToSwitchFn(tl)
					cblks := xaAirFnBlocks(cfn)
					rtfP := xaBeWasmFnRtFreeP(cblks, 0, alLen(cblks))
					return xaBeWasmCollectLeafClones(
						alTail(exps),
						ufns,
						alCons(cfn, extra),
						alPut(wlm, csym, []any{alSym("tagged"), alCat("xa__wlt_", csym), nil, nil, rtfP}),
					)
				} else {
					return xaBeWasmCollectLeafClones(alTail(exps), ufns, extra, wlm)
				}
			}
		}
	}
}

// Prepare Wasm32 user module before `spec-f64-mod`: attach pure-leaf export clones + convert decision trees to `switch`.
// Returns `(cons lmod-out wleaf-map)`.
func xaBeWasmPrepLeafMod(lmod any, exps any, td any) any {
	ufns := xaAirModFuncs(lmod)
	wo := func() any { if (td == nil) { return nil }; return nth(8, td) }()
	cl := func() any { if (pairp(exps) && (!(wo == nil)) && (!(alGet(wo, "no-eh") == nil))) { return xaBeWasmCollectLeafClones(exps, ufns, nil, map[any]any{}) }; return alCons(nil, map[any]any{}) }()
	ufns2 := xaAppendFast(xaBeWasmDtreeFns(ufns, nil), alHead(cl))
	return alCons(xaAirMkMod(xaAirModName(lmod), xaAirModData(lmod), ufns2, xaAirModAttrs(lmod)), alTail(cl))
}

// Count `i64`/`int` params in `ps` (used to decide whether to share `1<<60` in one cold local).
// local
func xaBeWasmLeafCntI64(ps any, n any) any {
	if (ps == nil) {
		return n
	} else {
		s := alStr(alTail(alHead(ps)))
		return xaBeWasmLeafCntI64(
			alTail(ps),
			func() any { if (alEqual(s, "i64") || alEqual(s, "int")) { return alWrap((n + 1)) }; return n }(),
		)
	}
}

// Emit fast non-negative 60-bit filter `i32.wrap_i64((a0 | a1 | ...) >>> 60)` across `i64`/`int`/`u64` params.
// local
func xaBeWasmLeafNnOr(ps any, i any, seen any, acc any) any {
	if (ps == nil) {
		if alTruthy(seen) {
			return alCons(true, xaBeWasmAsm(acc, i64(60), op(136), op(167)))
		} else {
			return alCons(nil, acc)
		}
	} else {
		s := alStr(alTail(alHead(ps)))
		if (alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "u64")) {
			a1 := xaObjWasmLocalGet(i, acc)
			return xaBeWasmLeafNnOr(
				alTail(ps),
				alWrap((i + 1)),
				true,
				func() any { if alTruthy(seen) { return alCons(132, a1) }; return a1 }(),
			)
		} else {
			return xaBeWasmLeafNnOr(alTail(ps), alWrap((i + 1)), seen, acc)
		}
	}
}

// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params using `kloc` (`>= 0`) or inline `1<<60`;
// uses direct `i32.wrap_i64` (`op 167`) after `i64.shr_u 61` (zero `i64.eqz; i32.eqz` double negation).
// local
func xaBeWasmLeafI64OrK(ps any, i any, seen any, kloc any, acc any) any {
	if (ps == nil) {
		if alTruthy(seen) {
			return alCons(true, xaBeWasmAsm(acc, i64(61), op(136), op(167)))
		} else {
			return alCons(nil, acc)
		}
	} else {
		s := alStr(alTail(alHead(ps)))
		if (alEqual(s, "i64") || alEqual(s, "int")) {
			a1 := func() any { if (kloc >= 0) { return xaBeWasmAsm(acc, lget(i), lget(kloc), op(124)) }; return xaBeWasmAsm(acc, lget(i), i64(1152921504606846976), op(124)) }()
			return xaBeWasmLeafI64OrK(
				alTail(ps),
				alWrap((i + 1)),
				true,
				kloc,
				func() any { if alTruthy(seen) { return alCons(132, a1) }; return a1 }(),
			)
		} else {
			return xaBeWasmLeafI64OrK(alTail(ps), alWrap((i + 1)), seen, kloc, acc)
		}
	}
}

// Emit combined `i32` 61-bit range-overflow check across `i64`/`int` params onto `acc`; returns `(cons has-chk acc)`.
// local
func xaBeWasmLeafI64Or(ps any, i any, seen any, acc any) any {
	return xaBeWasmLeafI64OrK(ps, i, seen, -1, acc)
}

// local
func xaBeWasmLeafU64Or(ps any, i any, hasI32 any, acc any) any {
	if (ps == nil) {
		return alCons(hasI32, acc)
	} else if alEqual(alStr(alTail(alHead(ps))), "u64") {
		a1 := xaBeWasmAsm(acc, lget(i), i64(60), op(136), op(167))
		return xaBeWasmLeafU64Or(
			alTail(ps),
			alWrap((i + 1)),
			true,
			func() any { if alTruthy(hasI32) { return alCons(114, a1) }; return a1 }(),
		)
	} else {
		return xaBeWasmLeafU64Or(alTail(ps), alWrap((i + 1)), hasI32, acc)
	}
}

// local
func xaBeWasmLeafOvfI32K(ps any, kloc any, acc any) any {
	a0 := func() any { if (kloc >= 0) { return xaBeWasmAsm(acc, i64(1152921504606846976), lset(kloc)) }; return acc }()
	r1 := xaBeWasmLeafI64OrK(ps, 0, nil, kloc, a0)
	return xaBeWasmLeafU64Or(ps, 0, alHead(r1), alTail(r1))
}

// local
func xaBeWasmLeafOvfI32(ps any, acc any) any {
	return xaBeWasmLeafOvfI32K(ps, -1, acc)
}

// Push leaf-export args onto Wasm stack (`untagged`: raw `local.get`; `tagged`: `shl 3` directly, zero range re-check).
// local
func xaBeWasmLeafPushArgs(ps any, i any, untagP any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		s := alStr(alTail(alHead(ps)))
		if alTruthy(untagP) {
			return xaBeWasmLeafPushArgs(alTail(ps), alWrap((i + 1)), true, xaObjWasmLocalGet(i, acc))
		} else if alEqual(s, "i32") {
			return xaBeWasmLeafPushArgs(
				alTail(ps),
				alWrap((i + 1)),
				nil,
				xaBeWasmAsm(acc, lget(i), op(172), i64(3), op(134)),
			)
		} else if alEqual(s, "u32") {
			return xaBeWasmLeafPushArgs(
				alTail(ps),
				alWrap((i + 1)),
				nil,
				xaBeWasmAsm(acc, lget(i), op(173), i64(3), op(134)),
			)
		} else {
			return xaBeWasmLeafPushArgs(
				alTail(ps),
				alWrap((i + 1)),
				nil,
				xaBeWasmAsm(acc, lget(i), i64(3), op(134)),
			)
		}
	}
}

// Index compiled `xa__wlu_*` untagged leaf function records by name for zero-call export-c inlining.
func xaBeWasmIndexWleafRecs(recs any, m any) any {
	if (recs == nil) {
		return m
	} else {
		r := alHead(recs)
		nm := alHead(r)
		return xaBeWasmIndexWleafRecs(
			alTail(recs),
			func() any { if (stringp(nm) && (alLen(nm) >= 8) && alTruthy(stringEqAt(nm, 0, "xa__wlu_"))) { return alPut(m, nm, r) }; return m }(),
		)
	}
}

// Emit fast non-negative 60-bit + `$g_leaf_err` filter `((g_leaf_err | a0 | ...) >>> 60) != 0` as a fused branch predicate.
// local
func xaBeWasmLeafNnG64(ps any, i any, acc any) any {
	if (ps == nil) {
		return xaBeWasmAsm(acc, i64(60), op(136), i64(0), op(82))
	} else {
		s := alStr(alTail(alHead(ps)))
		if (alEqual(s, "i64") || alEqual(s, "int") || alEqual(s, "u64")) {
			return xaBeWasmLeafNnG64(alTail(ps), alWrap((i + 1)), alCons(132, xaObjWasmLocalGet(i, acc)))
		} else {
			return xaBeWasmLeafNnG64(alTail(ps), alWrap((i + 1)), acc)
		}
	}
}

// Emit the shared cold guard body (exact 61-bit range check, error clear, optional `nnz` return 0).
// Safe without a `g_leaf_err == (1<<60)|4` check because callers have `has-init=nil` (init cannot trap).
// local
func xaBeWasmLeafZeroCold(ps any, has64 any, kloc any, nnzP any, acc any) any {
	c1 := func() any {
		if alTruthy(has64) {
			ov := xaBeWasmLeafOvfI32K(ps, kloc, acc)
			return xaBeWasmAsm(
				alTail(ov),
				if_(64),
				i64(1152921504606846977),
				gset(xaBeWasmGLeafErr()),
				unreach(),
				end(),
			)
		} else {
			return acc
		}
	}()
	c2 := xaBeWasmAsm(c1, i64(0), gset(xaBeWasmGLeafErr()))
	if (alTruthy(nnzP) && alTruthy(has64)) {
		nn2 := xaBeWasmLeafNnOr(ps, 0, nil, c2)
		return xaBeWasmAsm(alTail(nn2), if_(64), i64(0), ret(), end())
	} else {
		return c2
	}
}

// Zero-call-guard, zero-memory Wasm32 export-c wrapper for pure-scalar leaves (`has-init=nil`).
// Emits ZERO guard `call`s and ZERO memory ops so V8 TurboFan drops `sub rsp`, stack-limit checks, hot spills, and `memory_base` loads.
// local
func xaBeWasmGenExportLeafZero(csym any, pvts any, rvt any, ps any, cLocs any, bodyRev any, nnzP any, inlP any, untagP any, cinfo any) any {
	ni64 := xaBeWasmLeafCntI64(ps, 0)
	useKloc := (ni64 >= 2)
	kloc := func() any { if alTruthy(useKloc) { return alWrap((xaListLen(pvts) + xaListLen(cLocs))) }; return -1 }()
	st0 := xaObjWasmGlobalGet(xaBeWasmGLeafErr(), nil)
	has64 := alOr((ni64 > 0), func() any { return alHead(xaBeWasmLeafU64Or(ps, 0, nil, nil)) })
	a0 := func() any { if alTruthy(has64) { return xaBeWasmLeafNnG64(ps, 0, st0) }; return xaBeWasmAsm(st0, i64(0), op(82)) }()
	coldEnd := xaObjWasmEnd(xaBeWasmLeafZeroCold(ps, has64, kloc, nnzP, xaObjWasmIf(64, a0)))
	codeRev := func() any {
		if alTruthy(inlP) {
			return xaAppendFast(bodyRev, coldEnd)
		} else {
			call0 := xaObjWasmCall(nth(0, cinfo), xaBeWasmLeafPushArgs(ps, 0, untagP, coldEnd))
			if alTruthy(untagP) {
				return call0
			} else {
				return xaBeWasmAsm(call0, i64(3), op(135))
			}
		}
	}()
	locsOut := func() any { if alTruthy(useKloc) { return xaAppendFast(cLocs, []any{126}) }; return cLocs }()
	return []any{
		csym,
		pvts,
		func() any { if (rvt == nil) { return nil }; return []any{rvt} }(),
		locsOut,
		codeRev,
	}
}

// Ultra-fast zero-frame Wasm32 export-c wrapper for proven pure-scalar leaves (`--wasm-no-eh`, `uses-heap=nil`, `has-big=nil`).
// Uses the zero-call-guard path when `has-init=nil`, else outlines cold init/reset/ovf into `rt_wasm_leaf_cold`.
// local
func xaBeWasmGenExportLeaf(csym any, pvts any, rvt any, ps any, wle any, ret any, mc any) any {
	untagP := alEq(alHead(wle), alSym("untagged"))
	cnm := nth(1, wle)
	nnzP := nth(2, wle)
	rtfP := nth(4, wle)
	cinfo := xaBeWasmFnInfo(cnm, mc)
	wlr := alGet(mc, "wleaf-recs")
	crec := func() any { if (alTruthy(untagP) && (!(wlr == nil))) { return alGet(wlr, cnm) }; return nil }()
	inlP := ((!(crec == nil)) &&
		alEqual(nth(1, crec), pvts) &&
		alEqual(nth(2, crec), func() any { if (rvt == nil) { return nil }; return []any{rvt} }()))
	cLocs := func() any { if alTruthy(inlP) { return nth(3, crec) }; return nil }()
	if (alTruthy(rtfP) && (!(alTruthy(alGet(mc, "has-init"))))) {
		return xaBeWasmGenExportLeafZero(
			csym,
			pvts,
			rvt,
			ps,
			cLocs,
			func() any { if alTruthy(inlP) { return nth(4, crec) }; return nil }(),
			nnzP,
			inlP,
			untagP,
			cinfo,
		)
	} else {
		ovloc := alWrap((xaListLen(pvts) + xaListLen(cLocs)))
		st0 := xaBeWasmAsm(
			nil,
			gget(xaBeWasmGInited()),
			i32(2),
			op(115),
			gget(xaBeWasmGAct()),
			op(114),
			gget(xaBeWasmGLeafErr()),
			i64(0),
			op(82),
			op(114),
		)
		ov := xaBeWasmLeafOvfI32(ps, st0)
		hasOv := alHead(ov)
		a0a := func() any { if alTruthy(hasOv) { return xaBeWasmAsm(alTail(ov), ltee(ovloc), op(114)) }; return alTail(ov) }()
		a0 := func() any { if (alTruthy(nnzP) && alTruthy(hasOv)) { return alCons(114, alTail(xaBeWasmLeafNnOr(ps, 0, nil, a0a))) }; return a0a }()
		cold0a := func() any {
			cIf := xaObjWasmIf(64, a0)
			if alTruthy(hasOv) {
				return xaObjWasmLocalGet(ovloc, cIf)
			} else {
				return xaObjWasmI32Const(0, cIf)
			}
		}()
		cold0 := xaBeWasmAsm(cold0a, callFn("rt_wasm_leaf_cold", mc))
		cold1 := func() any { if (alTruthy(nnzP) && alTruthy(hasOv)) { return xaBeWasmAsm(alTail(xaBeWasmLeafNnOr(ps, 0, nil, cold0)), if_(64), i64(0), ret(), end()) }; return cold0 }()
		cold2 := xaObjWasmEnd(cold1)
		a2 := func() any {
			if alTruthy(inlP) {
				return xaAppendFast(nth(4, crec), cold2)
			} else {
				call0 := xaObjWasmCall(nth(0, cinfo), xaBeWasmLeafPushArgs(ps, 0, untagP, cold2))
				if alTruthy(untagP) {
					return call0
				} else {
					return xaBeWasmAsm(call0, i64(3), op(135))
				}
			}
		}()
		locsOut := func() any { if alTruthy(hasOv) { return xaAppendFast(cLocs, []any{127}) }; return cLocs }()
		return []any{
			csym,
			pvts,
			func() any { if (rvt == nil) { return nil }; return []any{rvt} }(),
			locsOut,
			a2,
		}
	}
}

// Drop unreferenced large static buffers (`rt_wasm_crc32c_tab` 4 KiB, `rt_wasm_tail_argv` 8 KiB, `rt_wasm_msg_i64ovf`) from `owndata`.
// local
func xaBeWasmShakeOwnData(xs any, refFinal any, hasThunks any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		x := alHead(xs)
		if (pairp(x) &&
			(alHead(x) == 0) &&
			alEqual(nth(1, x), "rt_wasm_crc32c_tab") &&
			(!(alHas(refFinal, "rt_wasm_crc32c_tab"))) &&
			pairp(alTail(xs))) {
			return xaBeWasmShakeOwnData(alTail(alTail(xs)), refFinal, hasThunks, acc)
		} else if (pairp(x) &&
			(alHead(x) == 0) &&
			alEqual(nth(1, x), "rt_wasm_tail_argv") &&
			(!alTruthy(hasThunks)) &&
			(!(alHas(refFinal, "rt_wasm_tail_argv"))) &&
			pairp(alTail(xs))) {
			return xaBeWasmShakeOwnData(alTail(alTail(xs)), refFinal, hasThunks, acc)
		} else if (pairp(x) &&
			(alHead(x) == 0) &&
			alEqual(nth(1, x), "rt_wasm_msg_i64ovf") &&
			(!(alHas(refFinal, "rt_wasm_msg_i64ovf"))) &&
			pairp(alTail(xs)) &&
			pairp(alTail(alTail(xs)))) {
			return xaBeWasmShakeOwnData(alTail(alTail(alTail(xs))), refFinal, hasThunks, acc)
		} else {
			return xaBeWasmShakeOwnData(alTail(xs), refFinal, hasThunks, alCons(x, acc))
		}
	}
}

// Initialize the host FFI free-list extent header (omitted in 1-page zero-pointer-FFI MCU mode).
func xaBeWasmInitFfiArena(mc any, acc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return acc
	} else {
		return xaBeWasmAsm(
			acc,
			xaBeWasmAddr32("rt_wasm_ffi_extent", 0),
			xaBeWasmAddr64("rt_wasm_ffi_base", 0),
			mem(55, 3, 0),
			xaBeWasmAddr32("rt_wasm_ffi_base", 0),
			xaBeWasmAddr64("rt_wasm_ffi_limit", 0),
			mem(55, 3, 8),
			xaBeWasmAddr32("rt_wasm_ffi_free_head", 0),
			xaBeWasmAddr64("rt_wasm_ffi_base", 16),
			mem(55, 3, 0),
			xaBeWasmAddr32("rt_wasm_ffi_base", 16),
			i64((xaBeWasmFfiSize(mc) - 16)),
			mem(55, 3, 8),
		)
	}
}

// Save activation state into six i64 locals from sv (skips high-TC arena/ffi/cstr reads in MCU zero-GC mode).
func xaBeWasmSaveState(sv any, mc any, acc any) any {
	if alTruthy(alGet(mc, "mcu-nogc")) {
		return xaBeWasmAsm(
			acc,
			gget(xaBeWasmGSsp()),
			lset(sv),
			gget(xaBeWasmGFp()),
			lset(alWrap((sv + 1))),
			i64(0),
			lset(alWrap((sv + 2))),
			i64(0),
			lset(alWrap((sv + 3))),
			i64(0),
			lset(alWrap((sv + 4))),
			gget(xaBeWasmGImpRec()),
			lset(alWrap((sv + 5))),
		)
	} else {
		return xaBeWasmAsm(
			acc,
			gget(xaBeWasmGSsp()),
			lset(sv),
			gget(xaBeWasmGFp()),
			lset(alWrap((sv + 1))),
			i32(xaBeWasmTcArenaDepth()),
			mem(41, 3, 0),
			lset(alWrap((sv + 2))),
			i32(xaBeWasmTcFfiTop()),
			mem(41, 3, 0),
			lset(alWrap((sv + 3))),
			i32(xaBeWasmTcCstrTop()),
			mem(41, 3, 0),
			lset(alWrap((sv + 4))),
			gget(xaBeWasmGImpRec()),
			lset(alWrap((sv + 5))),
		)
	}
}

// True when a Wasm module satisfies all MCU 1-page zero-heap / zero-FFI-arena constraints.
// local
func xaBeWasmMcuOkP(rtBuilt any, caps any, rfns any, ownFns any) any {
	return alAnd(
		nth(7, rtBuilt),
		func() any {
			return alAnd(
				(alGet(caps, "uses-heap") == nil),
				func() any {
					return alAnd(
						(alGet(caps, "uses-syms") == nil),
						func() any {
							return alAnd(
								(alGet(caps, "uses-arena") == nil),
								func() any {
									return alAnd(
										(alGet(caps, "uses-ffi-cleanup") == nil),
										func() any {
											return xaBeWasmFnsNoHighTcP(xaAppendFast(rfns, ownFns))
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

// Build and verify the Wasm runtime, falling back cleanly to full non-MCU runtime if late MCU verification rejects.
func xaBeWasmBuildRtChecked(td any, lmod2 any, cmod any, dataMap any, bcloFlbls any, bcloRefs0 any, exps any, exts any, caps0 any, libP any) any {
	r0 := xaBeWasmBuildRtMode(
		td,
		lmod2,
		cmod,
		dataMap,
		bcloFlbls,
		bcloRefs0,
		exps,
		exts,
		caps0,
		libP,
		true,
	)
	ok0 := xaBeWasmMcuOkP(r0, nth(5, r0), nth(0, r0), nth(1, r0))
	if (alTruthy(nth(7, r0)) && (!alTruthy(ok0))) {
		return alCons(xaBeWasmBuildRtMode(
			td,
			lmod2,
			cmod,
			dataMap,
			bcloFlbls,
			bcloRefs0,
			exps,
			exts,
			caps0,
			libP,
			nil,
		), nil)
	} else {
		return alCons(r0, ok0)
	}
}

// Return the inter-procedural no-memory-growth set from `mc`, defaulting to empty (conservative) in unit fixtures.
func xaBeWasmMcNogrow(mc any) any {
	g := alGet(mc, "nogrow")
	if (g == nil) {
		return map[any]any{}
	} else {
		return g
	}
}

// True for synthetic/external Wasm runtime helpers guaranteed neither to grow linear memory nor to resync `$memlim*`.
// local
func xaBeWasmRtNogrowP(nm any) any {
	return (alEqual(nm, "rt_wasm_host_write") ||
		alEqual(nm, "rt_wasm_host_read") ||
		alEqual(nm, "rt_wasm_host_exit") ||
		alEqual(nm, "rt_wasm_clock_ns") ||
		alEqual(nm, "rt_wasm_wall_ns") ||
		alEqual(nm, "rt_wasm_oob_trap") ||
		alEqual(nm, "rt_wasm_stack_trap") ||
		alEqual(nm, "rt_w1d_vec_writable") ||
		alEqual(nm, "rt_w1d_in_nursery") ||
		alEqual(nm, "rt_w1d_hash_seed"))
}

// Classify one direct call/tailcall for `xa-be-wasm-nogrow-set`, scanning known runtime bodies instead of trusting `nogc`.
// local
func xaBeWasmGrowCall(nm any, rtP any, known any, gr any, cs any) any {
	if (!stringp(nm)) {
		return alCons(true, cs)
	} else if (!(alGet(known, nm) == nil)) {
		return alCons(gr, alCons(nm, cs))
	} else if (alTruthy(rtP) && alTruthy(xaBeWasmRtNogrowP(nm))) {
		return alCons(gr, cs)
	} else {
		return alCons(true, cs)
	}
}

// Scan instructions `i..n-1` of a block for `xa-be-wasm-nogrow-set` (flagging `l.sys`, `l.store.wb`, `call.ext.raw`, GC).
// local
func xaBeWasmGrowScanInsts(insts any, i any, n any, known any, gr any, cs any) any {
	if (i >= n) {
		return alCons(gr, cs)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		r := func() any {
			if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				return xaBeWasmGrowCall(xaAirVCalleeName(xaAirInstArgs(ins)), alEqual(op, "call.rt"), known, gr, cs)
			} else if (alEqual(op, "l.sys") ||
				alEqual(op, "l.store.wb") ||
				alEqual(op, "call.ext.raw") ||
				alTruthy(xaBeWasmSafepointP(ins, map[any]any{}))) {
				return alCons(true, cs)
			} else {
				return alCons(gr, cs)
			}
		}()
		return xaBeWasmGrowScanInsts(insts, alWrap((i + 1)), n, known, alHead(r), alTail(r))
	}
}

// Classify a terminator for `xa-be-wasm-nogrow-set`.
// local
func xaBeWasmGrowScanTerm(tm any, known any, gr any, cs any) any {
	op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
	if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
		r := xaBeWasmGrowCall(xaAirVCalleeName(xaAirTermArgs(tm)), alEqual(op, "tailcall.rt"), known, gr, cs)
		return alCons(alOr(alHead(r), func() any { return (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil)) }), alTail(r))
	} else if (alEqual(op, "jump") ||
		alEqual(op, "br") ||
		alEqual(op, "br.cond") ||
		alEqual(op, "switch") ||
		alEqual(op, "trap") ||
		alEqual(op, "unreachable")) {
		return alCons(gr, cs)
	} else if (alEqual(op, "ret") || alEqual(op, "ret.u")) {
		return alCons(alOr(gr, func() any { return (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil)) }), cs)
	} else {
		return alCons(true, cs)
	}
}

// Scan blocks `i..n-1` of one AIR function for `xa-be-wasm-nogrow-set`.
// local
func xaBeWasmGrowScanBlks(blks any, i any, n any, known any, gr any, cs any) any {
	if (i >= n) {
		return alCons(gr, cs)
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		r := xaBeWasmGrowScanInsts(insts, 0, xaAirVNinsts(insts), known, gr, cs)
		tr := xaBeWasmGrowScanTerm(xaAirBlkTerm(b), known, alHead(r), alTail(r))
		return xaBeWasmGrowScanBlks(blks, alWrap((i + 1)), n, known, alHead(tr), alTail(tr))
	}
}

// Scan every function for `xa-be-wasm-nogrow-set`, returning `(seed-grow-names . callee->callers)`.
// local
func xaBeWasmGrowSummaries(fns any, known any, seeds any, rev any) any {
	if (fns == nil) {
		return alCons(seeds, rev)
	} else {
		f := alHead(fns)
		nm := xaAirFnName(f)
		blks := xaAirFnBlocks(f)
		r := xaBeWasmGrowScanBlks(blks, 0, xaAirVNblks(blks), known, nil, nil)
		return xaBeWasmGrowSummaries(
			alTail(fns),
			known,
			func() any { if alTruthy(alHead(r)) { return alCons(nm, seeds) }; return seeds }(),
			xaBeWasmGcAddCallers(alTail(r), nm, rev),
		)
	}
}

// Inter-procedural no-memory-growth set (strict subset of `nogc`): excludes functions that can grow linear memory
// (via GC, `l.sys`, `l.store.wb`/`rt_rem_slot`, `call.ext.raw`, or `rt_wasm_memory_grow`) so `$tlim8` and loop hoists stay sound.
func xaBeWasmNogrowSet(fns any) any {
	known := xaBeWasmFnNameSet(fns, map[any]any{})
	sm := xaBeWasmGrowSummaries(fns, known, nil, map[any]any{})
	return xaBeWasmGcComplement(fns, xaBeWasmGcClose(alHead(sm), alTail(sm), map[any]any{}), map[any]any{})
}

