// [Alien pure view (go) | 180 fns, 0 structs | 10 effectful]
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

// Compile each AIR-L function through the x86-64 backend as the shipped build does (peephole, normalize), returning
// the reversed list of per-function instruction chunks.
func xaAirLeanCodeLoop(funcs any, fnLblMap any, dataMap any, cmod any, acc any) any {
	if (funcs == nil) {
		return acc
	} else {
		afn := alHead(funcs)
		res := xaBeX64CompileFnOpts(afn, fnLblMap, dataMap, cmod, nil, true)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			newCmod := nth(1, payload)
			opt := xaPeepholeForMod(nth(0, payload), newCmod)
			return xaAirLeanCodeLoop(alTail(funcs), fnLblMap, dataMap, newCmod, alCons(xaNormInsts(opt), acc))
		}
	}
}

// Concatenate reversed per-function chunks into one forward instruction stream.
func xaAirLeanConcatRev(chunks any, acc any) any {
	if (chunks == nil) {
		return acc
	} else {
		return xaAirLeanConcatRev(alTail(chunks), xaAppendFast(alHead(chunks), acc))
	}
}

// Record every string operand of insts as a referenced name and every `(0 lbl)` as a defined label, returning
// `(refs . defs)` sets (non-label strings such as condition codes are harmless extra references).
func xaAirLeanLabelSets(insts any, refs any, defs any) any {
	if (insts == nil) {
		return alCons(refs, defs)
	} else {
		ins := alHead(insts)
		if ((alHead(ins) == 0) && stringp(nth(1, ins))) {
			return xaAirLeanLabelSets(alTail(insts), refs, xaSbPut(nth(1, ins), true, defs))
		} else {
			return xaAirLeanLabelSets(alTail(insts), xaAirLeanStrOps(alTail(ins), refs), defs)
		}
	}
}

// Add the string operands of one instruction to the reference set.
func xaAirLeanStrOps(ops any, refs any) any {
	if (ops == nil) {
		return refs
	} else if stringp(alHead(ops)) {
		return xaAirLeanStrOps(alTail(ops), xaSbPut(alHead(ops), true, refs))
	} else {
		return xaAirLeanStrOps(alTail(ops), refs)
	}
}

// Seed the label table with a distinct 16-byte-spaced address past the code region for every referenced name the
// stream does not define (runtime routines, data and runtime-template labels), so external branches stay rel32.
func xaAirLeanSeedExt(names any, defs any, va any, tbl any) any {
	if (names == nil) {
		return tbl
	} else if alTruthy(xaSbHasP(alHead(names), defs)) {
		return xaAirLeanSeedExt(alTail(names), defs, va, tbl)
	} else {
		return xaAirLeanSeedExt(alTail(names), defs, alWrap((va + 16)), xaLblPut(alHead(names), va, tbl))
	}
}

// Lower forms through the shaken `air-m4b` x86-64 pipeline (`-O1` or `-O2`), relax the user code exactly like the
// ELF writer, and render every MIR instruction as a Lean 4 `RawEncCheck` obligation (`.invalidOp` fails closed for
// any opcode the model does not cover).
// !caps: (!jit !io !try)
func xaDumpAirLeanCore(forms any, o2 any) any {
	cmod0 := xaAirPrepCmodOpts(forms, "all", true, nil, true, o2, nil, nil, true)
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	dataMap := xaAirBuildDataMapLoop(xaAirModData(hmod), map[any]any{})
	lmod := xaAirOptCompileHmod(nil, hmod)
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0)
	code := xaAirLeanConcatRev(xaAirLeanCodeLoop(lfuncs, fnLblMap, dataMap, cmod0b, nil), nil)
	sets := xaAirLeanLabelSets(code, map[any]any{}, map[any]any{})
	seed := xaAirLeanSeedExt(mapKeys(alHead(sets)), alTail(sets), 71303168, nil)
	rel := xaRelaxCodeChunk(code, xaElfCodeOff(), 4194304, seed)
	tbl := nth(1, rel)
	__th_1 := nil
	__th_2 := xaLeanCollectIrRaw(nth(2, rel), xaElfCodeOff(), 4194304, tbl, __th_1)
	__th_3 := reverse(__th_2)
	return xaLeanFormatLiveIr(__th_3)
}

// Compile forms through AIR at `-O1` and write the generated Lean 4 live-IR verification module to `out-path`.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirLeanTo(forms any, outPath any) any {
	src := xaDumpAirLeanCore(forms, nil)
	_ = writeFile(outPath, src)
	return "OK"
}

// Compile forms through AIR at `-O2` and write the generated Lean 4 live-IR verification module to `out-path`.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirLeanO2To(forms any, outPath any) any {
	src := xaDumpAirLeanCore(forms, true)
	_ = writeFile(outPath, src)
	return "OK"
}

// Sequentially compile AIR-L functions with hoisted GC and no-heap-regs facts, peephole-optimize, and stream into `sst`.
// local
func xaAirCompileFnsTgtFactsLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, sst any, target any, nogcFns any, nhrCtx any) any {
	if (funcs == nil) {
		return alCons(cmod, sst)
	} else {
		afn := alHead(funcs)
		res := xaBeX64CompileFnWithFactsNhr(
			afn,
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			(!(xaCmodSandboxP(cmod) == nil)),
			target,
			nil,
			nogcFns,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newCmod := nth(1, payload)
			opt := xaPeepholeForMod(irList, newCmod)
			nsst := xaStreamAddFnIr(opt, 4194304, sst)
			return xaAirCompileFnsTgtFactsLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				newCmod,
				fastRaP,
				nsst,
				target,
				nogcFns,
				nhrCtx,
			)
		}
	}
}

// Sequentially compile AIR-L functions through the x86-64 AIR backend, peephole-optimize, and stream into `sst`.
func xaAirCompileFnsTgtLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, sst any, target any) any {
	return xaAirCompileFnsTgtFactsLoop(
		funcs,
		fnLblMap,
		dataMap,
		cmod,
		fastRaP,
		sst,
		target,
		xaBeX64ComputeNogcFns(funcs),
		xaBeX64MkNhrCtx(funcs, target),
	)
}

// Sequentially compile AIR-L functions using the default x86-64 RA target.
func xaAirCompileFnsLoop(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, sst any) any {
	return xaAirCompileFnsTgtLoop(funcs, fnLblMap, dataMap, cmod, fastRaP, sst, xaAirRaTargetX64())
}

// Worker inner loop compiling one slice of AIR-L functions into a chunk-relative x86-64 byte stream and label list.
func xaAirParCompileChunkLoop(funcs any, fnLblMap any, dataMap any, mod any, fastRaP any, sst any, sdefs any, target any, nogcFns any, nhrCtx any) any {
	if (funcs == nil) {
		return []any{mod, sst, sdefs}
	} else {
		afn := alHead(funcs)
		res := xaBeX64CompileFnWithFactsNhr(
			afn,
			fnLblMap,
			dataMap,
			mod,
			fastRaP,
			(!(xaCmodSandboxP(mod) == nil)),
			target,
			nil,
			nogcFns,
			nhrCtx,
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newMod := nth(1, payload)
			opt := func() any { if alTruthy(xaCmodSandboxP(newMod)) { return xaPeepholeForMod(irList, newMod) }; return xaPeepholeO2(irList) }()
			streamed := xaParStreamFn(opt, sst, sdefs)
			nsst := alHead(streamed)
			nsdefs := alTail(streamed)
			return xaAirParCompileChunkLoop(
				alTail(funcs),
				fnLblMap,
				dataMap,
				xaParResetCode(newMod),
				fastRaP,
				nsst,
				nsdefs,
				target,
				nogcFns,
				nhrCtx,
			)
		}
	}
}

// Parallel x86-64 AIR codegen worker producing a 16-byte-aligned packed `i64-vec` chunk, relocations, and interned literals.
func xaAirParCompileChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	mod1b := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	fastRaP := nth(5, task)
	facts := nth(6, task)
	nogcFns := func() any { if pairp(facts) { return alHead(facts) }; return nil }()
	nhrCtx := func() any { if pairp(facts) { return alTail(facts) }; return alSym("local") }()
	m0 := xaCmodUpd(
		mod1b,
		_code,
		nil,
		_cold,
		nil,
		_id,
		baseId,
		_lams,
		nil,
		_symord,
		nil,
		_strord,
		nil,
		_bigord,
		nil,
		_quos,
		nil,
		_data,
		nil,
		_dbg,
		xaDwsDbgWorker(xaCmodXcmdbg(mod1b), baseId),
	)
	target := xaAirRaTargetX64()
	res := xaAirParCompileChunkLoop(
		chunkFuncs,
		fnLblMap,
		dataMap,
		m0,
		fastRaP,
		xaStreamNew(0, nil),
		nil,
		target,
		nogcFns,
		nhrCtx,
	)
	mf := alHead(res)
	csst := nth(1, res)
	sdefs := nth(2, res)
	cpos0 := alHead(csst)
	cpad := func() any { if alTruthy(xaCmodO2P(mf)) { return xaAlign32Pad(cpos0) }; return 0 }()
	cpos := alWrap((cpos0 + cpad))
	cacc := xaPushNops(cpad, nth(2, csst))
	packed := xaParPackCacc(cacc, 0, nil, nil)
	return []any{
		cpos,
		nth(0, packed),
		nth(1, packed),
		nth(2, packed),
		sdefs,
		xaCmodXcmcold(mf),
		xaCmodXcmsymord(mf),
		xaCmodXcmstrord(mf),
		xaCmodXcmbigord(mf),
		xaCmodXcmquos(mf),
		xaCmodXcmdata(mf),
		xaCmodXcmdbg(mf),
	}
}

// Deterministic round-robin bucket distributor for balanced parallel compilation chunks
func xaAirRrDealLoop(items any, k any, nworkers any, bmap any) any {
	if (items == nil) {
		return bmap
	} else {
		cur := xaSbGetVal(k, bmap)
		nbmap := xaSbPut(k, alCons(alHead(items), cur), bmap)
		nk := alWrap((k + 1))
		nk2 := func() any { if (nk >= nworkers) { return 0 }; return nk }()
		return xaAirRrDealLoop(alTail(items), nk2, nworkers, nbmap)
	}
}

// Pack round-robin dealt worker buckets into a vector of parallel compile tasks with disjoint label-ID ranges.
func xaAirRrBuildChunksLoop(bmap any, k any, nworkers any, id0 any, idStep any, a1 any, a2 any, a3 any, a4 any, a5 any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		task := []any{(id0 + ((k + 1) * idStep)), reverse(xaSbGetVal(k, bmap)), a1, a2, a3, a4, a5}
		return xaAirRrBuildChunksLoop(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			idStep,
			a1,
			a2,
			a3,
			a4,
			a5,
			alCons(task, acc),
		)
	}
}

// Split a worklist round-robin across `nworkers` parallel compile tasks with non-overlapping label-ID blocks.
func xaAirSplitChunksRr(items any, nworkers any, id0 any, idStep any, a1 any, a2 any, a3 any, a4 any, a5 any) any {
	bmap := xaAirRrDealLoop(items, 0, nworkers, map[any]any{})
	return xaAirRrBuildChunksLoop(bmap, 0, nworkers, id0, idStep, a1, a2, a3, a4, a5, nil)
}

// Drop bulky `funs`, `tops`, and `typtbl` payloads from `cmod` before cloning it to parallel workers (when profiling is off).
func xaAirStripCmodWorker(cmodp any, prof any) any {
	if (prof == nil) {
		m1 := xaCmodUpd(cmodp, _funs, nil, _tops, nil)
		if (xaCmodTyptbl(m1) == nil) {
			return m1
		} else {
			return xaCmodSetTyptbl(m1, nil)
		}
	} else {
		return cmodp
	}
}

// Compile AIR-L functions via 8-way `pmap-vec` parallelism when `>= 48` non-sandbox functions exist, else sequentially.
func xaAirParCompileFns(funcs any, modData any, labels any, dataMap any, cmod any, fastRaP any, sst0 any) any {
	nAirFns := xaListLen(funcs)
	fnLblMap := xaBeX64FpxLabelMap(labels)
	if ((nAirFns >= 48) && (xaCmodSandboxP(cmod) == nil)) {
		cmodp := xaCmodPreregQuoteDm(dataMap, xaAirPreinternDataLoop(modData, cmod))
		cmodw := xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp))
		nworkers := 8
		id0 := xaCmodXcmid(cmodp)
		tgt0 := xaAirRaTargetX64()
		facts := alCons(xaBeX64ComputeNogcFns(funcs), xaBeX64MkNhrCtx(funcs, tgt0))
		tasks := xaAirSplitChunksRr(funcs, nworkers, id0, 10000000, cmodw, fnLblMap, dataMap, fastRaP, facts)
		resVec := pmapVec(xaAirParCompileChunk, tasks)
		pos0 := alHead(sst0)
		pad0 := xaAlign32Pad(pos0)
		pos0a := alWrap((pos0 + pad0))
		acc0a := xaPushNops(pad0, nth(2, sst0))
		return xaParMergeChunksOpts(
			resVec,
			0,
			cmodp,
			4194304,
			pos0a,
			nth(1, sst0),
			acc0a,
			xaCmodXcmcold(cmodp),
			xaCmodXcmsyms(cmodp),
			xaCmodXcmsymord(cmodp),
			xaCmodXcmstrs(cmodp),
			xaCmodXcmstrord(cmodp),
			xaCmodXcmbigs(cmodp),
			xaCmodXcmbigord(cmodp),
			xaCmodXcmquos(cmodp),
			xaCmodXcmdata(cmodp),
			true,
		)
	} else {
		return xaAirCompileFnsLoop(funcs, fnLblMap, dataMap, cmod, fastRaP, sst0)
	}
}

// Compile one native runtime routine on the live path, keeping the module data it emits. It compiles against an empty
// data list, then stacks its items on `mod`'s, so FP pool reuse stays routine-local and matches its runtime template.
func xaAirParRtCompileOne(form any, targetS any, sigs any, fnLblMap any, dataMap any, mod any, target any, fpre any) any {
	afn := xaBeX64LegalizeFpx(xaAirRtLowerRoutineSigs(form, targetS, sigs), fpre, true)
	oldData := xaCmodXcmdata(mod)
	wide := xaBeX64WideAbiSite(afn)
	res := func() any {
		if alTruthy(wide) {
			return xaAirErr(alCat("x64 runtime 256-bit vector crosses a function boundary: ", wide))
		} else {
			return xaBeX64CompileFnLegalized(
				afn,
				fnLblMap,
				dataMap,
				xaCmodUpd(mod, _data, nil),
				nil,
				(!(xaCmodSandboxP(mod) == nil)),
				target,
				nil,
				nil,
				nil,
				alSym("local"),
				nil,
			)
		}
	}()
	if alTruthy(xaAirErrP(res)) {
		panic(alTail(res))
	} else {
		payload := alTail(res)
		fnMod := nth(1, payload)
		newMod := xaCmodUpd(fnMod, _data, xaAppendFast(xaCmodXcmdata(fnMod), oldData))
		ir := alHead(payload)
		opt := func() any { if alTruthy(xaCmodSandboxP(newMod)) { return xaPeepholeForMod(ir, newMod) }; return xaPeepholeO2(ir) }()
		return []any{opt, xaParResetCode(newMod), afn}
	}
}

// Emit one runtime chunk in the original round-robin order, linking the preassembled template of each routine that
// has one (index from `xa-air-m4b-tmpl-index`). Both paths start routines with alignment directives on a 16-byte
// boundary, so a single template layout reproduces the live bytes at any chunk position.
func xaAirParRtLowerCompileLoop(rforms any, targetS any, sigs any, bcloTbl any, fnLblMap any, dataMap any, mod any, sst any, sdefs any, target any, bacc any, tmpl any) any {
	return xaAirParRtLowerCompileLoopFpre(
		rforms,
		targetS,
		sigs,
		bcloTbl,
		fnLblMap,
		dataMap,
		mod,
		sst,
		sdefs,
		target,
		bacc,
		tmpl,
		xaAirRtFpreTable(),
	)
}

// Share one precondition table across all routines in the worker rather than deriving it from a shard.
// local
func xaAirParRtLowerCompileLoopFpre(rforms any, targetS any, sigs any, bcloTbl any, fnLblMap any, dataMap any, mod any, sst any, sdefs any, target any, bacc any, tmpl any, fpre any) any {
	if (rforms == nil) {
		return []any{mod, sst, sdefs, reverse(bacc)}
	} else {
		form := alHead(rforms)
		start := func() any { if alTruthy(tmpl) { return xaAirM4bTmplFind(tmpl, xaAirRtRoutineName(form), mod) }; return nil }()
		if (start == nil) {
			res := xaAirParRtCompileOne(form, targetS, sigs, fnLblMap, dataMap, mod, target, fpre)
			opt := alHead(res)
			sst1 := xaAirM4bTmplAlignAk(sst, xaAirM4bTmplAlignKind(opt), mod)
			nsst := xaStreamAddFnIr(opt, 0, sst1)
			nsdefs := xaParCollectStrDefs(opt, nth(1, nsst), sdefs)
			nbacc := func() any { if (bcloTbl == nil) { return bacc }; return alCons(xaAirRtFnBcloList(nth(2, res), bcloTbl), bacc) }()
			return xaAirParRtLowerCompileLoopFpre(
				alTail(rforms),
				targetS,
				sigs,
				bcloTbl,
				fnLblMap,
				dataMap,
				nth(1, res),
				nsst,
				nsdefs,
				target,
				nbacc,
				tmpl,
				fpre,
			)
		} else {
			res := xaAirM4bTmplLink(tmpl, start, mod, sst, sdefs)
			return xaAirParRtLowerCompileLoopFpre(
				alTail(rforms),
				targetS,
				sigs,
				bcloTbl,
				fnLblMap,
				dataMap,
				alHead(res),
				nth(1, res),
				nth(2, res),
				target,
				func() any { if (bcloTbl == nil) { return bacc }; return alCons(nth(3, res), bacc) }(),
				tmpl,
				fpre,
			)
		}
	}
}

// Parallel worker fusing runtime routine lowering with x86-64 codegen; returns the `xa-air-par-compile-chunk`
// record plus a 12th element: the chunk's per-routine builtin-closure label lists (nil when not collected).
func xaAirParRtLowerCompileChunk(task any) any {
	baseId := nth(0, task)
	chunkRforms := nth(1, task)
	mod1b := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	sigs := nth(5, task)
	opts := nth(6, task)
	m0 := xaCmodUpd(
		mod1b,
		_code,
		nil,
		_cold,
		nil,
		_id,
		baseId,
		_lams,
		nil,
		_symord,
		nil,
		_strord,
		nil,
		_bigord,
		nil,
		_quos,
		nil,
		_data,
		nil,
	)
	target := xaAirRaTargetX64()
	res := xaAirParRtLowerCompileLoopFpre(
		chunkRforms,
		nth(0, opts),
		sigs,
		nth(1, opts),
		fnLblMap,
		dataMap,
		m0,
		xaStreamNew(0, nil),
		nil,
		target,
		nil,
		nth(2, opts),
		nth(3, opts),
	)
	mf := nth(0, res)
	csst := nth(1, res)
	cpos0 := alHead(csst)
	cpad := xaAlign32Pad(cpos0)
	cpos := alWrap((cpos0 + cpad))
	cacc := xaPushNops(cpad, nth(2, csst))
	packed := xaParPackCacc(cacc, 0, nil, nil)
	return []any{
		cpos,
		nth(0, packed),
		nth(1, packed),
		nth(2, packed),
		nth(2, res),
		xaCmodXcmcold(mf),
		xaCmodXcmsymord(mf),
		xaCmodXcmstrord(mf),
		xaCmodXcmbigord(mf),
		xaCmodXcmquos(mf),
		xaCmodXcmdata(mf),
		nth(3, res),
	}
}

// Re-interleaves the per-chunk lists (element 11 of each round-robin worker result) back into module order.
func xaAirRrUnchunkLoop(cvecs any, j any, n any, nworkers any, acc any) any {
	if (j >= n) {
		return reverse(acc)
	} else {
		return xaAirRrUnchunkLoop(
			cvecs,
			alWrap((j + 1)),
			n,
			nworkers,
			alCons(alAt(alAt(cvecs, alMod(j, nworkers)), alDiv(j, nworkers)), acc),
		)
	}
}

// Collects element 11 of every worker result as a vector per chunk (index = round-robin position).
func xaAirRrChunkVecsLoop(resVec any, idx any, acc any) any {
	if (idx >= alLen(resVec)) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirRrChunkVecsLoop(
			resVec,
			alWrap((idx + 1)),
			alCons(xaAirListToVec(nth(11, alAt(resVec, idx))), acc),
		)
	}
}

// Scan forward to the next space delimiter (byte 32) or `end` without calling `string-find`.
func xaCompTmplSkipToSp(s any, i any, end any) any {
	if ((i >= end) || (alAt(s, i) == 32)) {
		return i
	} else {
		return xaCompTmplSkipToSp(s, alWrap((i + 1)), end)
	}
}

// Split line 0 of the template table into a label dictionary vector using inline byte scanning.
func xaCompTmplWords(s any, i any, end any, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else {
		j := xaCompTmplSkipToSp(s, i, end)
		return xaCompTmplWords(s, alWrap((j + 1)), end, alCons(alSub(s, i, j), acc))
	}
}

// Decode the final 0..7 bytes `[i, j)` of a template base64 code run, enforcing identical corruption checks.
func xaCompTmplRunTail(lut any, s any, i any, j any, acc any) any {
	nc := alWrap((j - i))
	if (nc == 0) {
		return alCons(0, acc)
	} else {
		nb := alShr(alWrap((nc * 3)), 2)
		w := xaAirM4bTmplWpart(lut, s, i, j, 0, 0)
		if ((nb == alShr(alWrap((alWrap((nc - 1)) * 3)), 2)) || (w >= alWrap(alShl(1, alWrap((nb * 8)))))) {
			return xaAirM4bTmplCorrupt()
		} else {
			return alCons(nb, alCons((alWrap(alShl(nb, 56)) | w), acc))
		}
	}
}

// Single-pass base64 code-run decoder consuming 8 chars per step directly from `s` without pre-scanning for space.
func xaCompTmplRunDirect(lut any, s any, i any, end any, pos any, acc any) any {
	if (alWrap((i + 8)) <= end) {
		v0 := alAt(lut, alAt(s, i))
		v1 := alAt(lut, alAt(s, alWrap((i + 1))))
		v2 := alAt(lut, alAt(s, alWrap((i + 2))))
		v3 := alAt(lut, alAt(s, alWrap((i + 3))))
		v4 := alAt(lut, alAt(s, alWrap((i + 4))))
		v5 := alAt(lut, alAt(s, alWrap((i + 5))))
		v6 := alAt(lut, alAt(s, alWrap((i + 6))))
		v7 := alAt(lut, alAt(s, alWrap((i + 7))))
		if ((v0 | (v1 | (v2 | (v3 | (v4 | (v5 | (v6 | v7))))))) <= 63) {
			w := (432345564227567616 | (v0 | (alWrap(alShl(v1, 6)) | (alWrap(alShl(v2, 12)) | (alWrap(alShl(v3, 18)) | (alWrap(alShl(v4, 24)) | (alWrap(alShl(v5, 30)) | (alWrap(alShl(v6, 36)) | alWrap(alShl(v7, 42))))))))))
			return xaCompTmplRunDirect(lut, s, alWrap((i + 8)), end, alWrap((pos + 6)), alCons(w, acc))
		} else {
			j := xaCompTmplSkipToSp(s, i, alWrap((i + 8)))
			rt := xaCompTmplRunTail(lut, s, i, j, acc)
			return []any{alWrap((j + 1)), alWrap((pos + alHead(rt))), alTail(rt)}
		}
	} else {
		j := xaCompTmplSkipToSp(s, i, end)
		rt := xaCompTmplRunTail(lut, s, i, j, acc)
		return []any{alWrap((j + 1)), alWrap((pos + alHead(rt))), alTail(rt)}
	}
}

// Decode line 1 reusable pool pieces in a single pass per piece into `(byte-len . fwd-words-list)` entries.
func xaCompTmplPieces(lut any, s any, i any, end any, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else {
		r := xaCompTmplRunDirect(lut, s, i, end, 0, nil)
		return xaCompTmplPieces(lut, s, nth(0, r), end, alCons(alCons(nth(1, r), reverse(nth(2, r))), acc))
	}
}

// Fast two-character base64 dictionary/pool index decoder with inline LUT checks.
// local
func xaCompTmplIdx2(lut any, s any, i any) any {
	a := alAt(lut, alAt(s, i))
	b := alAt(lut, alAt(s, alWrap((i + 1))))
	if ((a | b) > 63) {
		return xaAirM4bTmplCorrupt()
	} else {
		return (a | alWrap(alShl(b, 6)))
	}
}

// Map each routine name in shard `shard` to its packed start, skipping `*` -O2 variant lines when `o2-p` is nil.
// local
func xaCompTmplRecords(lut any, s any, i any, n any, dict any, shard any, o2P any, acc any, acc2 any) any {
	if (i >= n) {
		return alCons(acc, acc2)
	} else {
		eol := stringFind(s, "\n", i)
		o2 := (alAt(s, i) == 42)
		if (alTruthy(o2) && (!alTruthy(o2P))) {
			if (eol < alWrap((i + 4))) {
				return xaAirM4bTmplCorrupt()
			} else {
				return xaCompTmplRecords(lut, s, alWrap((eol + 1)), n, dict, shard, o2P, acc, acc2)
			}
		} else {
			st := func() any { if alTruthy(o2) { return alWrap((i + 1)) }; return i }()
			if (eol < alWrap((st + 3))) {
				return xaAirM4bTmplCorrupt()
			} else {
				name := alAt(dict, xaCompTmplIdx2(lut, s, st))
				start := alWrap((alWrap(alShl(st, 4)) + shard))
				if alTruthy(o2) {
					return xaCompTmplRecords(lut, s, alWrap((eol + 1)), n, dict, shard, o2P, acc, alPut(acc2, name, start))
				} else {
					return xaCompTmplRecords(lut, s, alWrap((eol + 1)), n, dict, shard, o2P, alPut(acc, name, start), acc2)
				}
			}
		}
	}
}

// Fast template shard decoder supporting optional -O2 skipping (`o2-p`) and deferred pool decoding (`lazy-p`).
// local
func xaCompTmplShardOpts(lut any, text any, shard any, o1 any, o2 any, fpre any, o2P any, lazyP any) any {
	n := alLen(text)
	if (n == 0) {
		return []any{[]any{text, []any{}, []any{}, -1}, o1, o2, fpre}
	} else {
		e1 := stringFind(text, "\n", 0)
		e2 := func() any { if (e1 < 0) { return -1 }; return stringFind(text, "\n", alWrap((e1 + 1))) }()
		if ((e2 < 0) || (!(alAt(text, alWrap((n - 1))) == 10))) {
			return xaAirM4bTmplCorrupt()
		} else {
			lk := xaAirM4bTmplLinkAt(text, alWrap((e2 + 1)), n)
			r0 := func() any { if (lk < 0) { return alWrap((e2 + 1)) }; return alWrap((stringFind(text, "\n", lk) + 1)) }()
			dict := xaCompTmplWords(text, 0, e1, nil)
			features := xaAirM4bTmplReadFpre(text, r0, n, fpre)
			recs := xaCompTmplRecords(lut, text, alHead(features), n, dict, shard, o2P, o1, o2)
			pcs := func() any { if alTruthy(lazyP) { return alCons(alWrap((e1 + 1)), e2) }; return xaCompTmplPieces(lut, text, alWrap((e1 + 1)), e2, nil) }()
			return []any{[]any{text, dict, pcs, lk}, alHead(recs), alTail(recs), alTail(features)}
		}
	}
}

// Fast template shard decoder with the same record and feature metadata as the reference decoder.
func xaCompTmplShard(lut any, text any, shard any, o1 any, o2 any, fpre any) any {
	return xaCompTmplShardOpts(lut, text, shard, o1, o2, fpre, true, nil)
}

// Parse shard tables in order using `o2-p` and `lazy-p` flags.
// local
func xaCompTmplIndexOpts(lut any, texts any, shard any, subs any, o1 any, o2 any, fpre any, o2P any, lazyP any) any {
	if (texts == nil) {
		return []any{xaAirListToVec(reverse(subs)), nil, nil, o1, lut, o2, fpre}
	} else if (shard >= xaAirM4bTmplMaxShards()) {
		return xaAirM4bTmplCorrupt()
	} else {
		r := xaCompTmplShardOpts(lut, alHead(texts), shard, o1, o2, fpre, o2P, lazyP)
		return xaCompTmplIndexOpts(
			lut,
			alTail(texts),
			alWrap((shard + 1)),
			alCons(alHead(r), subs),
			nth(1, r),
			nth(2, r),
			nth(3, r),
			o2P,
			lazyP,
		)
	}
}

// Parse the shard tables in order with the single-pass decoders, numbering them as the record starts encode them.
func xaCompTmplIndexLoop(lut any, texts any, shard any, subs any, o1 any, o2 any, fpre any) any {
	return xaCompTmplIndexOpts(lut, texts, shard, subs, o1, o2, fpre, true, nil)
}

// Fast drop-in replacement for `xa-air-m4b-tmpl-index`, including the computed feature precondition set.
func xaCompTmplIndex(texts any) any {
	return xaCompTmplIndexOpts(
		xaAirM4bTmplLut(255, nil),
		texts,
		0,
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		true,
		nil,
	)
}

// Lazy template index skipping -O2 variant indexing when `o2-p` is nil and deferring pool decoding until link time.
func xaCompTmplIndexFast(texts any, o2P any) any {
	return xaCompTmplIndexOpts(
		xaAirM4bTmplLut(255, nil),
		texts,
		0,
		nil,
		map[any]any{},
		map[any]any{},
		map[any]any{},
		o2P,
		true,
	)
}

// Collect `#XX` pool piece indices referenced in one template record `[i, end)` into `need` (or `'all` on malformed token).
// local
func xaCompTmplScanRecPieces(lut any, s any, i any, end any, need any) any {
	if (alEq(need, alSym("all")) || (i >= end)) {
		return need
	} else {
		p := stringFind(s, " #", i)
		if ((p < 0) || (p >= end)) {
			return need
		} else {
			j := alWrap((p + 4))
			if ((j <= end) && ((j == end) || (alAt(s, j) == 32))) {
				a := alAt(lut, alAt(s, alWrap((p + 2))))
				b := alAt(lut, alAt(s, alWrap((p + 3))))
				if ((a | b) > 63) {
					return alSym("all")
				} else {
					return xaCompTmplScanRecPieces(lut, s, j, end, alPut(need, (a | alWrap(alShl(b, 6))), true))
				}
			} else {
				return alSym("all")
			}
		}
	}
}

// Scan all selected routine starts to build `shard -> piece-idx-set` of pool pieces actually referenced by this link.
// local
func xaCompTmplScanStartsPieces(starts any, subs any, lut any, needM any) any {
	if (starts == nil) {
		return needM
	} else {
		st := alHead(starts)
		sh := (st & 15)
		sub := alAt(subs, sh)
		pcs := alAt(sub, 2)
		if vecp(pcs) {
			return xaCompTmplScanStartsPieces(alTail(starts), subs, lut, needM)
		} else {
			s := alAt(sub, 0)
			off := alShr(st, 4)
			end := stringFind(s, "\n", off)
			cur0 := alGet(needM, sh)
			cur := func() any { if (cur0 == nil) { return map[any]any{} }; return cur0 }()
			nxt := xaCompTmplScanRecPieces(lut, s, off, end, cur)
			return xaCompTmplScanStartsPieces(alTail(starts), subs, lut, alPut(needM, sh, nxt))
		}
	}
}

// Decode only pool pieces whose indices appear in `need` (or all when `need` is `'all`), skipping unused tokens in place.
// local
func xaCompTmplPiecesSel(lut any, s any, i any, end any, need any, idx any, acc any) any {
	if (i >= end) {
		return xaAirListToVec(reverse(acc))
	} else if (alEq(need, alSym("all")) || alHas(need, idx)) {
		r := xaCompTmplRunDirect(lut, s, i, end, 0, nil)
		return xaCompTmplPiecesSel(
			lut,
			s,
			nth(0, r),
			end,
			need,
			alWrap((idx + 1)),
			alCons(alCons(nth(1, r), reverse(nth(2, r))), acc),
		)
	} else {
		j := xaCompTmplSkipToSp(s, i, end)
		return xaCompTmplPiecesSel(lut, s, alWrap((j + 1)), end, need, alWrap((idx + 1)), alCons(nil, acc))
	}
}

// Materialize deferred pool vectors across shards `k..n-1`, decoding only pieces needed by `need-m` (or all pieces when `need-m` is `'all`).
// local
func xaCompTmplMatSubs(subs any, k any, n any, lut any, needM any, acc any) any {
	if (k >= n) {
		return xaAirListToVec(reverse(acc))
	} else {
		sub := alAt(subs, k)
		pcs := alAt(sub, 2)
		if vecp(pcs) {
			return xaCompTmplMatSubs(subs, alWrap((k + 1)), n, lut, needM, alCons(sub, acc))
		} else {
			need := func() any { if alEq(needM, alSym("all")) { return alSym("all") }; return alGet(needM, k) }()
			pv := func() any { if ((need == nil) || ((!(alEq(need, alSym("all")))) && (alLen(need) == 0))) { return []any{} }; return xaCompTmplPiecesSel(lut, alAt(sub, 0), alHead(pcs), alTail(pcs), need, 0, nil) }()
			return xaCompTmplMatSubs(
				subs,
				alWrap((k + 1)),
				n,
				lut,
				needM,
				alCons([]any{alAt(sub, 0), alAt(sub, 1), pv, alAt(sub, 3)}, acc),
			)
		}
	}
}

// Materialize every deferred pool shard eagerly so fallback paths calling `xa-air-m4b-tmpl-code` always see pool vectors.
// local
func xaCompTmplMaterializeAll(index any) any {
	subs := alAt(index, 0)
	n := alLen(subs)
	lut := alAt(index, 4)
	if ((n > 0) && vecp(alAt(alAt(subs, 0), 2))) {
		return index
	} else {
		return []any{
			xaCompTmplMatSubs(subs, 0, n, lut, alSym("all"), nil),
			alAt(index, 1),
			alAt(index, 2),
			alAt(index, 3),
			lut,
			alAt(index, 5),
			alAt(index, 6),
		}
	}
}

// Materialize only the pool pieces referenced by `starts` into `index`, returning `index` unchanged when already eager.
func xaCompTmplMaterializePieces(index any, starts any) any {
	subs := alAt(index, 0)
	n := alLen(subs)
	lut := alAt(index, 4)
	needM := xaCompTmplScanStartsPieces(starts, subs, lut, map[any]any{})
	if (alLen(needM) == 0) {
		if ((n > 0) && vecp(alAt(alAt(subs, 0), 2))) {
			return index
		} else {
			return []any{
				xaCompTmplMatSubs(subs, 0, n, lut, needM, nil),
				alAt(index, 1),
				alAt(index, 2),
				alAt(index, 3),
				lut,
				alAt(index, 5),
				alAt(index, 6),
			}
		}
	} else {
		return []any{
			xaCompTmplMatSubs(subs, 0, n, lut, needM, nil),
			alAt(index, 1),
			alAt(index, 2),
			alAt(index, 3),
			lut,
			alAt(index, 5),
			alAt(index, 6),
		}
	}
}

// Direct-streaming template label decoder inserting `(label -> vbase + pos + off)` straight into `gtbl`
// (preserving first-definition precedence identically to `xa-par-shift-defs`).
// local
func xaCompTmplDefsDirect(lut any, s any, i any, end any, dict any, labels any, vbase any, pos any, gtbl any) any {
	if ((i >= end) || (!(alAt(s, i) == 33))) {
		return alCons(i, gtbl)
	} else if (alWrap((i + 3)) > end) {
		return xaAirM4bTmplCorrupt()
	} else {
		j := xaCompTmplSkipToSp(s, alWrap((i + 3)), end)
		g := alAt(dict, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
		label := func() any {
			if (labels == nil) {
				return g
			} else {
				h := xaSbGetVal(g, labels)
				if (h == nil) {
					return g
				} else {
					return h
				}
			}
		}()
		addr := alWrap((vbase + alWrap((pos + xaAirM4bTmplNum(s, alWrap((i + 3)), j)))))
		gtbl1 := func() any { if (xaLblGetVal(label, gtbl) == nil) { return xaLblPut(label, addr, gtbl) }; return gtbl }()
		return xaCompTmplDefsDirect(lut, s, alWrap((j + 1)), end, dict, labels, vbase, pos, gtbl1)
	}
}

// Direct-streaming template code decoder emitting relocations `(label . vbase + next)` and packed bytes straight onto `acc`.
// local
func xaCompTmplCodeDirect(lut any, s any, i any, end any, sdict any, pieces any, vbase any, pos any, labels any, acc any) any {
	if (i >= end) {
		return alCons(pos, acc)
	} else {
		c := alAt(s, i)
		if (c == 64) {
			j := alWrap((i + 3))
			if ((j <= end) && ((j == end) || (alAt(s, j) == 32))) {
				g := alAt(sdict, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
				label := func() any {
					if (labels == nil) {
						return g
					} else {
						h := xaSbGetVal(g, labels)
						if (h == nil) {
							return g
						} else {
							return h
						}
					}
				}()
				next := alWrap((pos + 4))
				return xaCompTmplCodeDirect(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sdict,
					pieces,
					vbase,
					next,
					labels,
					alCons(alCons(label, alWrap((vbase + next))), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else if (c == 35) {
			j := alWrap((i + 3))
			if ((j <= end) && ((j == end) || (alAt(s, j) == 32))) {
				piece := alAt(pieces, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
				return xaCompTmplCodeDirect(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sdict,
					pieces,
					vbase,
					alWrap((pos + alHead(piece))),
					labels,
					xaRevPrepend(alTail(piece), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else {
			r := xaCompTmplRunDirect(lut, s, i, end, pos, acc)
			return xaCompTmplCodeDirect(lut, s, nth(0, r), end, sdict, pieces, vbase, nth(1, r), labels, nth(2, r))
		}
	}
}

// Direct-streaming template linker writing labels into `gtbl` and code directly onto `acc` (zero `xa-par-pack-cacc`).
// local
func xaCompTmplLinkDirect(index any, start any, curId any, mod any, vbase any, pos any, acc any, gtbl any) any {
	sub := alAt(alAt(index, 0), (start & 15))
	s := alAt(sub, 0)
	dict := alAt(sub, 1)
	pieces := alAt(sub, 2)
	lut := alAt(index, 4)
	off := alShr(start, 4)
	end := stringFind(s, "\n", off)
	h := alWrap((off + 3))
	hend := xaCompTmplSkipToSp(s, h, end)
	kind := alAt(s, h)
	i0 := xaAirM4bTmplSkipDeps(s, alWrap((hend + 1)), end)
	c0 := func() any { if (i0 < end) { return alAt(s, i0) }; return 0 }()
	hasEv := ((c0 == 36) || (c0 == 39) || (c0 == 38))
	ev := func() any { if alTruthy(hasEv) { return xaAirM4bTmplEvents(lut, s, i0, end, dict, 1, xaAirM4bCmodSetId(mod, curId), nil) }; return nil }()
	i1 := func() any { if alTruthy(hasEv) { return alHead(ev) }; return i0 }()
	m0 := func() any { if alTruthy(hasEv) { return nth(1, ev) }; return mod }()
	id1 := func() any { if alTruthy(hasEv) { return xaCmodXcmid(m0) }; return curId }()
	labels := func() any { if alTruthy(hasEv) { return nth(2, ev) }; return nil }()
	nextId := func() any { if alTruthy(hasEv) { return nth(3, ev) }; return 1 }()
	hasBc := ((i1 < end) && (alAt(s, i1) == 37))
	bc := func() any { if alTruthy(hasBc) { return xaAirM4bTmplBclos(lut, s, i1, end, dict, nil) }; return nil }()
	i2 := func() any { if alTruthy(hasBc) { return alHead(bc) }; return i1 }()
	bclos := func() any { if alTruthy(hasBc) { return alTail(bc) }; return nil }()
	pad := xaAirM4bRtAlignPad(kind, mod, pos)
	pos1 := alWrap((pos + pad))
	acc1 := func() any { if (pad == 0) { return acc }; return xaPushNopsRaw(pad, acc) }()
	df := xaCompTmplDefsDirect(lut, s, i2, end, dict, labels, vbase, pos1, gtbl)
	i3 := alHead(df)
	hasDt := ((i3 < end) && (alAt(s, i3) == 46))
	dt := func() any { if alTruthy(hasDt) { return xaAirM4bTmplData(lut, s, i3, end, dict, labels, m0) }; return nil }()
	i4 := func() any { if alTruthy(hasDt) { return alHead(dt) }; return i3 }()
	m1 := func() any { if alTruthy(hasDt) { return alTail(dt) }; return m0 }()
	code := xaCompTmplCodeDirect(lut, s, i4, end, dict, pieces, vbase, pos1, labels, acc1)
	gap := alWrap((xaAirM4bTmplNum(s, alWrap((h + 1)), hend) - nextId))
	if (gap < 0) {
		return xaAirM4bTmplCorrupt()
	} else {
		return []any{alWrap((id1 + gap)), m1, alHead(code), alTail(code), alTail(df), bclos}
	}
}

// Link one bucket of template start offsets straight into `(pos acc gtbl)` without intermediate packing.
// local
func xaCompRtStreamChunkLoop(starts any, curId any, mod any, vbase any, pos any, acc any, gtbl any, collectBcP any, bacc any, tmpl any) any {
	if (starts == nil) {
		return []any{
			mod,
			pos,
			acc,
			gtbl,
			func() any { if alTruthy(collectBcP) { return xaAirListToVec(reverse(bacc)) }; return nil }(),
		}
	} else {
		res := xaCompTmplLinkDirect(tmpl, alHead(starts), curId, mod, vbase, pos, acc, gtbl)
		return xaCompRtStreamChunkLoop(
			alTail(starts),
			nth(0, res),
			nth(1, res),
			vbase,
			nth(2, res),
			nth(3, res),
			nth(4, res),
			collectBcP,
			func() any { if alTruthy(collectBcP) { return alCons(nth(5, res), bacc) }; return bacc }(),
			tmpl,
		)
	}
}

// Stream all `nworkers` round-robin template buckets directly into `(cmodp sst0)` in exact chunk order `0..nworkers-1`,
// preserving bit-identical 16-byte chunk padding, label IDs, and module metadata with zero `xa-par-pack-cacc` copies.
// local
func xaCompRtStreamBuckets(bmap any, k any, nworkers any, id0 any, cmodp any, cmodEmpty any, tmpl any, vbase any, pos any, gtbl any, acc any, cold any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any, collectBcP any, bvecs any) any {
	if (k >= nworkers) {
		mod2 := xaCmodUpd(
			cmodp,
			_code,
			nil,
			_cold,
			cold,
			_id,
			(id0 + ((nworkers + 1) * 10000000)),
			_lams,
			nil,
			_syms,
			syms,
			_symord,
			symord,
			_strs,
			strs,
			_strord,
			strord,
			_bigs,
			bigs,
			_bigord,
			bigord,
			_quos,
			quos,
			_data,
			data,
		)
		return []any{
			mod2,
			[]any{pos, gtbl, acc},
			func() any { if alTruthy(collectBcP) { return xaAirListToVec(reverse(bvecs)) }; return nil }(),
		}
	} else {
		baseId := (id0 + ((k + 1) * 10000000))
		st := reverse(xaSbGetVal(k, bmap))
		r := xaCompRtStreamChunkLoop(
			st,
			baseId,
			xaAirM4bCmodSetId(cmodEmpty, baseId),
			vbase,
			pos,
			acc,
			gtbl,
			collectBcP,
			nil,
			tmpl,
		)
		mf := nth(0, r)
		pos1 := nth(1, r)
		cpad := xaAlign32Pad(pos1)
		pos2 := alWrap((pos1 + cpad))
		acc2 := xaPushNops(cpad, nth(2, r))
		csyms := xaCmodXcmsymord(mf)
		cstrs := xaCmodXcmstrord(mf)
		cbigs := xaCmodXcmbigord(mf)
		return xaCompRtStreamBuckets(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			cmodp,
			cmodEmpty,
			tmpl,
			vbase,
			pos2,
			nth(3, r),
			acc2,
			xaAppendFast(xaCmodXcmcold(mf), cold),
			func() any { if (csyms == nil) { return syms }; return xaParMergeInternMap(csyms, syms) }(),
			xaAppendFast(csyms, symord),
			func() any { if (cstrs == nil) { return strs }; return xaParMergeInternMap(cstrs, strs) }(),
			xaAppendFast(cstrs, strord),
			func() any { if (cbigs == nil) { return bigs }; return xaParMergeInternMap(cbigs, bigs) }(),
			xaAppendFast(cbigs, bigord),
			xaAppendFast(xaCmodXcmquos(mf), quos),
			xaAppendFast(xaCmodXcmdata(mf), data),
			collectBcP,
			func() any { if alTruthy(collectBcP) { return alCons(nth(4, r), bvecs) }; return bvecs }(),
		)
	}
}

// Fast template string-label definition decoder appending `(label . addr)` directly to `sdefs` (workers do not use `gtbl`).
func xaCompTmplDefs(lut any, s any, i any, end any, dict any, labels any, pos any, sdefs any) any {
	if ((i >= end) || (!(alAt(s, i) == 33))) {
		return alCons(i, sdefs)
	} else if (alWrap((i + 3)) > end) {
		return xaAirM4bTmplCorrupt()
	} else {
		j := xaCompTmplSkipToSp(s, alWrap((i + 3)), end)
		g := alAt(dict, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
		label := func() any {
			if (labels == nil) {
				return g
			} else {
				h := xaSbGetVal(g, labels)
				if (h == nil) {
					return g
				} else {
					return h
				}
			}
		}()
		addr := alWrap((pos + xaAirM4bTmplNum(s, alWrap((i + 3)), j)))
		return xaCompTmplDefs(
			lut,
			s,
			alWrap((j + 1)),
			end,
			dict,
			labels,
			pos,
			alCons(alCons(label, addr), sdefs),
		)
	}
}

// Fast template code decoder handling fixed-width `@XX`/`#XX` tokens and single-pass base64 runs with zero `string-find` calls.
func xaCompTmplCode(lut any, s any, i any, end any, sdict any, pieces any, pos any, labels any, acc any) any {
	if (i >= end) {
		return alCons(pos, acc)
	} else {
		c := alAt(s, i)
		if (c == 64) {
			j := alWrap((i + 3))
			if ((j <= end) && ((j == end) || (alAt(s, j) == 32))) {
				g := alAt(sdict, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
				label := func() any {
					if (labels == nil) {
						return g
					} else {
						h := xaSbGetVal(g, labels)
						if (h == nil) {
							return g
						} else {
							return h
						}
					}
				}()
				next := alWrap((pos + 4))
				return xaCompTmplCode(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sdict,
					pieces,
					next,
					labels,
					alCons(alCons(label, next), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else if (c == 35) {
			j := alWrap((i + 3))
			if ((j <= end) && ((j == end) || (alAt(s, j) == 32))) {
				piece := alAt(pieces, xaCompTmplIdx2(lut, s, alWrap((i + 1))))
				return xaCompTmplCode(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sdict,
					pieces,
					alWrap((pos + alHead(piece))),
					labels,
					xaRevPrepend(alTail(piece), acc),
				)
			} else {
				return xaAirM4bTmplCorrupt()
			}
		} else {
			r := xaCompTmplRunDirect(lut, s, i, end, pos, acc)
			return xaCompTmplCode(lut, s, nth(0, r), end, sdict, pieces, nth(1, r), labels, nth(2, r))
		}
	}
}

// Fast bit-identical template linker for RT chunks, threading `cur-id`, `pos`, and `acc` directly without dead `gtbl` updates.
func xaCompTmplLinkFast(index any, start any, curId any, mod any, pos any, acc any, sdefs any) any {
	sub := alAt(alAt(index, 0), (start & 15))
	s := alAt(sub, 0)
	dict := alAt(sub, 1)
	pieces := alAt(sub, 2)
	lut := alAt(index, 4)
	off := alShr(start, 4)
	end := stringFind(s, "\n", off)
	h := alWrap((off + 3))
	hend := xaCompTmplSkipToSp(s, h, end)
	kind := alAt(s, h)
	i0 := xaAirM4bTmplSkipDeps(s, alWrap((hend + 1)), end)
	c0 := func() any { if (i0 < end) { return alAt(s, i0) }; return 0 }()
	hasEv := ((c0 == 36) || (c0 == 39) || (c0 == 38))
	ev := func() any { if alTruthy(hasEv) { return xaAirM4bTmplEvents(lut, s, i0, end, dict, 1, xaAirM4bCmodSetId(mod, curId), nil) }; return nil }()
	i1 := func() any { if alTruthy(hasEv) { return alHead(ev) }; return i0 }()
	m0 := func() any { if alTruthy(hasEv) { return nth(1, ev) }; return mod }()
	id1 := func() any { if alTruthy(hasEv) { return xaCmodXcmid(m0) }; return curId }()
	labels := func() any { if alTruthy(hasEv) { return nth(2, ev) }; return nil }()
	nextId := func() any { if alTruthy(hasEv) { return nth(3, ev) }; return 1 }()
	hasBc := ((i1 < end) && (alAt(s, i1) == 37))
	bc := func() any { if alTruthy(hasBc) { return xaAirM4bTmplBclos(lut, s, i1, end, dict, nil) }; return nil }()
	i2 := func() any { if alTruthy(hasBc) { return alHead(bc) }; return i1 }()
	bclos := func() any { if alTruthy(hasBc) { return alTail(bc) }; return nil }()
	pad := xaAirM4bRtAlignPad(kind, mod, pos)
	pos1 := alWrap((pos + pad))
	acc1 := func() any { if (pad == 0) { return acc }; return xaPushNopsRaw(pad, acc) }()
	df := xaCompTmplDefs(lut, s, i2, end, dict, labels, pos1, sdefs)
	i3 := alHead(df)
	hasDt := ((i3 < end) && (alAt(s, i3) == 46))
	dt := func() any { if alTruthy(hasDt) { return xaAirM4bTmplData(lut, s, i3, end, dict, labels, m0) }; return nil }()
	i4 := func() any { if alTruthy(hasDt) { return alHead(dt) }; return i3 }()
	m1 := func() any { if alTruthy(hasDt) { return alTail(dt) }; return m0 }()
	code := xaCompTmplCode(lut, s, i4, end, dict, pieces, pos1, labels, acc1)
	gap := alWrap((xaAirM4bTmplNum(s, alWrap((h + 1)), hend) - nextId))
	if (gap < 0) {
		return xaAirM4bTmplCorrupt()
	} else {
		return []any{alWrap((id1 + gap)), m1, alHead(code), alTail(code), alTail(df), bclos}
	}
}

// Insert every alternate entry-point symbol from an `(entry name ...)` attribute into `acc`.
func xaCompRtRegEntryKeyNames(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaCompRtRegEntryKeyNames(alTail(names), xaSbPut(alStr(alHead(names)), true, acc))
	}
}

// Record alternate `(entry name ...)` labels from routine attributes as `name -> t` keys without allocating descriptor tuples.
func xaCompRtRegAliasKeys(attrs any, acc any) any {
	if (attrs == nil) {
		return acc
	} else {
		it := alHead(attrs)
		if (pairp(it) && alEqual(alStr(alHead(it)), "entry")) {
			return xaCompRtRegAliasKeys(alTail(attrs), xaCompRtRegEntryKeyNames(alTail(it), acc))
		} else {
			return xaCompRtRegAliasKeys(alTail(attrs), acc)
		}
	}
}

// Single-pass walk over `xa-air-rt-full-merged-forms` extracting `(data rforms key-map)` without scanning `sigs` or arities.
func xaCompRtFullFastLoop(forms any, dataRev any, rformsRev any, keyM any) any {
	if (forms == nil) {
		return []any{reverse(dataRev), reverse(rformsRev), xaAirRtAddTrampLbls(keyM)}
	} else {
		f := alHead(forms)
		if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "data")) {
			dr := xaAirParseData(f)
			if alTruthy(xaAirErrP(dr)) {
				panic(alTail(dr))
			} else {
				return xaCompRtFullFastLoop(alTail(forms), alCons(alTail(dr), dataRev), rformsRev, keyM)
			}
		} else if (pairp(f) && alEqual(xaAirRtKwStr(alHead(f)), "routine")) {
			hdr := xaAirRtParseRoutineHdr(f)
			nm := nth(0, hdr)
			km1 := xaCompRtRegAliasKeys(nth(3, hdr), xaSbPut(nm, true, keyM))
			return xaCompRtFullFastLoop(alTail(forms), dataRev, alCons(f, rformsRev), km1)
		} else {
			panic("xa-air-rt: unknown module form")
		}
	}
}

// Fast replacement for `xa-air-rt-full-raw-and-lbl-map` returning `(data rforms nil key-map)` in one pass (sigs lazy).
func xaCompRtFullFast() any {
	r := xaCompRtFullFastLoop(xaAirRtFullMergedForms(), nil, nil, map[any]any{})
	return []any{nth(0, r), nth(1, r), nil, nth(2, r)}
}

// Resolve every routine (a raw form, or the name a template-selected runtime carries) to its template byte offset;
// returns nil if any routine lacks a template.
func xaCompRtTmplStarts(rforms any, tmpl any, mod any, acc any) any {
	if (rforms == nil) {
		return reverse(acc)
	} else {
		f := alHead(rforms)
		st := xaAirM4bTmplFind(
			tmpl,
			func() any { if stringp(f) { return f }; return xaAirRtRoutineName(f) }(),
			mod,
		)
		if (st == nil) {
			return nil
		} else {
			return xaCompRtTmplStarts(alTail(rforms), tmpl, mod, alCons(st, acc))
		}
	}
}

// Link one slice of pre-resolved template start offsets into `(mod (pos nil acc) sdefs bclos)` without dead `gtbl` work.
func xaCompRtTmplChunkLoop(starts any, curId any, mod any, pos any, acc any, sdefs any, collectBcP any, bacc any, tmpl any) any {
	if (starts == nil) {
		return []any{
			xaAirM4bCmodSetId(mod, curId),
			[]any{pos, nil, acc},
			sdefs,
			func() any { if alTruthy(collectBcP) { return reverse(bacc) }; return nil }(),
		}
	} else {
		res := xaCompTmplLinkFast(tmpl, alHead(starts), curId, mod, pos, acc, sdefs)
		return xaCompRtTmplChunkLoop(
			alTail(starts),
			nth(0, res),
			nth(1, res),
			nth(2, res),
			nth(3, res),
			nth(4, res),
			collectBcP,
			func() any { if alTruthy(collectBcP) { return alCons(nth(5, res), bacc) }; return bacc }(),
			tmpl,
		)
	}
}

// Lean parallel worker linking a chunk of pre-resolved runtime template offsets into a packed 12-element chunk record.
func xaCompRtParTmplChunk(task any) any {
	baseId := nth(0, task)
	chunkStarts := nth(1, task)
	mod1b := nth(2, task)
	tmpl := nth(3, task)
	collectBcP := nth(4, task)
	m0 := xaCmodUpd(
		mod1b,
		_code,
		nil,
		_cold,
		nil,
		_id,
		baseId,
		_lams,
		nil,
		_symord,
		nil,
		_strord,
		nil,
		_bigord,
		nil,
		_quos,
		nil,
		_data,
		nil,
	)
	res := xaCompRtTmplChunkLoop(chunkStarts, baseId, m0, 0, nil, nil, collectBcP, nil, tmpl)
	mf := nth(0, res)
	csst := nth(1, res)
	cpos0 := alHead(csst)
	cpad := xaAlign32Pad(cpos0)
	cpos := alWrap((cpos0 + cpad))
	cacc := xaPushNops(cpad, nth(2, csst))
	packed := xaParPackCacc(cacc, 0, nil, nil)
	return []any{
		cpos,
		nth(0, packed),
		nth(1, packed),
		nth(2, packed),
		nth(2, res),
		xaCmodXcmcold(mf),
		xaCmodXcmsymord(mf),
		xaCmodXcmstrord(mf),
		xaCmodXcmbigord(mf),
		xaCmodXcmquos(mf),
		xaCmodXcmdata(mf),
		nth(3, res),
	}
}

// Filter raw `(data lbl kind payload)` forms against `visited` (and optional `pal-m`), parsing only live records.
// local
func xaCompRtLiveFromForms(forms any, palM any, visited any, checkFfiP any, acc any, em any) any {
	if (forms == nil) {
		return alCons(acc, em)
	} else {
		f := alHead(forms)
		lbl := func() any { if (pairp(f) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
		if (stringp(lbl) &&
			alHas(visited, lbl) &&
			((palM == nil) || (!(alHas(palM, lbl)))) &&
			((!alTruthy(checkFfiP)) ||
				(!alTruthy(xaAirRtPalFfiStrP(lbl))) ||
				alHas(visited, "rt_ffi_trap_msg"))) {
			dr := xaAirParseData(f)
			if alTruthy(xaAirErrP(dr)) {
				panic(alTail(dr))
			} else {
				return xaCompRtLiveFromForms(
					alTail(forms),
					palM,
					visited,
					checkFfiP,
					alCons(alTail(dr), acc),
					alPut(em, lbl, true),
				)
			}
		} else {
			return xaCompRtLiveFromForms(alTail(forms), palM, visited, checkFfiP, acc, em)
		}
	}
}

// Append a parsed `(lbl kind payload)` record onto `(acc . em)` when `lbl` is live in `visited`.
// local
func xaCompRtAddRaw(lbl any, payload any, visited any, acc any, em any) any {
	if alHas(visited, lbl) {
		dr := xaAirParseData([]any{alSym("data"), lbl, "raw", payload})
		if alTruthy(xaAirErrP(dr)) {
			panic(alTail(dr))
		} else {
			return alCons(alCons(alTail(dr), acc), alPut(em, lbl, true))
		}
	} else {
		return alCons(acc, em)
	}
}

// Scan `visited` keys once to collect `rt_d_*` labels and compute a bitmask of active optional runtime data groups.
// local
func xaCompRtScanVisited(ks any, gmask any, rtds any) any {
	if (ks == nil) {
		return alCons(gmask, rtds)
	} else {
		k := alHead(ks)
		if (!stringp(k)) {
			return xaCompRtScanVisited(alTail(ks), gmask, rtds)
		} else if alEqual(k, "rt_ffi_trap_msg") {
			return xaCompRtScanVisited(alTail(ks), (gmask | 32), rtds)
		} else if alTruthy(stringEqAt(k, 0, "rt_d_")) {
			m1 := func() any {
				if (alTruthy(stringEqAt(k, 5, "w1n_")) ||
					alTruthy(stringEqAt(k, 5, "ryu_")) ||
					alEqual(k, "rt_d_digits100") ||
					alEqual(k, "rt_d_f64_pow10") ||
					alEqual(k, "rt_d_zero_str") ||
					alEqual(k, "rt_d_nan") ||
					alEqual(k, "rt_d_inf") ||
					alEqual(k, "rt_d_neg_inf") ||
					alEqual(k, "rt_d_pos_zero") ||
					alEqual(k, "rt_d_neg_zero") ||
					alEqual(k, "rt_d_msg_f64_int") ||
					alEqual(k, "rt_d_msg_bits_f64")) {
					return (gmask | 1)
				} else if alTruthy(stringEqAt(k, 5, "w1s_")) {
					return (gmask | 2)
				} else if alTruthy(stringEqAt(k, 5, "w1f_")) {
					return (gmask | 4)
				} else if alTruthy(stringEqAt(k, 5, "w1u_")) {
					return (gmask | 8)
				} else if alTruthy(stringEqAt(k, 5, "w2p_")) {
					return (gmask | 16)
				} else {
					return gmask
				}
			}()
			return xaCompRtScanVisited(alTail(ks), m1, alCons(k, rtds))
		} else {
			return xaCompRtScanVisited(alTail(ks), gmask, rtds)
		}
	}
}

// Materialize only the live `w1n` numeric runtime data records in exact `xa-air-rt-w1n-data` order.
// local
func xaCompRtLiveW1n(visited any, acc any, em any) any {
	s0 := xaCompRtLiveFromForms(
		[]any{
			[]any{
				alSym("data"),
				"rt_d_msg_f64_int",
				"string",
				"f64->int: value is NaN, infinite, or outside the 64-bit integer range\n",
			},
			[]any{
				alSym("data"),
				"rt_d_msg_bits_f64",
				"string",
				"bits->f64 expects an integer from 0 to 18446744073709551615\n",
			},
			[]any{alSym("data"), "rt_d_nan", "string", "nan"},
			[]any{alSym("data"), "rt_d_inf", "string", "inf"},
			[]any{alSym("data"), "rt_d_neg_inf", "string", "-inf"},
			[]any{alSym("data"), "rt_d_pos_zero", "string", "0.0"},
			[]any{alSym("data"), "rt_d_neg_zero", "string", "-0.0"},
			[]any{alSym("data"), "rt_d_zero_str", "string", "0"},
			[]any{alSym("data"), "rt_d_w1n_sb_mem", "string", "Sandbox memory limit exceeded"},
			[]any{
				alSym("data"),
				"rt_d_digits100",
				"string",
				"00010203040506070809101112131415161718192021222324252627282930313233343536373839404142434445464748495051525354555657585960616263646566676869707172737475767778798081828384858687888990919293949596979899",
			},
		},
		nil,
		visited,
		nil,
		acc,
		em,
	)
	s1 := func() any {
		if alHas(visited, "rt_d_w1n_i100_strs") {
			return xaCompRtAddRaw(
				"rt_d_w1n_i100_strs",
				xaAirRtW1nI100StrsRev(99, nil),
				visited,
				alHead(s0),
				alTail(s0),
			)
		} else {
			return s0
		}
	}()
	s2 := func() any {
		if alHas(visited, "rt_d_f64_pow10") {
			return xaCompRtAddRaw(
				"rt_d_f64_pow10",
				xaAirRtW1nU64sBytes(xaAirRtW1nF64Pow10List(), nil),
				visited,
				alHead(s1),
				alTail(s1),
			)
		} else {
			return s1
		}
	}()
	s3 := func() any {
		if alHas(visited, "rt_d_w1n_ryu_hot_pos") {
			return xaCompRtAddRaw(
				"rt_d_w1n_ryu_hot_pos",
				xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0, 1, 1, nil, nil), nil),
				visited,
				alHead(s2),
				alTail(s2),
			)
		} else {
			return s2
		}
	}()
	s4 := func() any {
		if alHas(visited, "rt_d_w1n_ryu_hot_inv") {
			return xaCompRtAddRaw(
				"rt_d_w1n_ryu_hot_inv",
				xaAirRtW1nU64sBytes(xaAirRtW1nRyuHot(0, 1, 1, true, nil), nil),
				visited,
				alHead(s3),
				alTail(s3),
			)
		} else {
			return s3
		}
	}()
	s5 := func() any {
		if alHas(visited, "rt_d_ryu_pow10_u64") {
			return xaCompRtAddRaw(
				"rt_d_ryu_pow10_u64",
				xaAirRtW1nU64sBytes(xaAirRtW1nPow10U64List(), nil),
				visited,
				alHead(s4),
				alTail(s4),
			)
		} else {
			return s4
		}
	}()
	s6 := func() any {
		if alHas(visited, "rt_d_w1n_p5div") {
			return xaCompRtAddRaw(
				"rt_d_w1n_p5div",
				xaAirRtW1nU64sBytes(xaAirRtW1nP5divList(0, 1, 1, nil), nil),
				visited,
				alHead(s5),
				alTail(s5),
			)
		} else {
			return s5
		}
	}()
	s7 := func() any {
		if alHas(visited, "rt_d_ryu_p5") {
			return xaCompRtAddRaw(
				"rt_d_ryu_p5",
				xaAirRtW1nU64sBytes(xaAirRtW1nP5ListLoop(26, 1, nil), nil),
				visited,
				alHead(s6),
				alTail(s6),
			)
		} else {
			return s6
		}
	}()
	s8 := func() any {
		if alHas(visited, "rt_d_ryu_bsp") {
			return xaCompRtAddRaw(
				"rt_d_ryu_bsp",
				xaAirRtW1nU64sBytes(xaAirRtW1nRyuBspList(), nil),
				visited,
				alHead(s7),
				alTail(s7),
			)
		} else {
			return s7
		}
	}()
	s9 := func() any {
		if alHas(visited, "rt_d_ryu_binv") {
			return xaCompRtAddRaw(
				"rt_d_ryu_binv",
				xaAirRtW1nU64sBytes(xaAirRtW1nRyuBinvList(), nil),
				visited,
				alHead(s8),
				alTail(s8),
			)
		} else {
			return s8
		}
	}()
	s10 := func() any {
		if alHas(visited, "rt_d_ryu_csp") {
			return xaCompRtAddRaw(
				"rt_d_ryu_csp",
				xaAirRtW1nU64sBytes(xaAirRtW1nRyuCspList(), nil),
				visited,
				alHead(s9),
				alTail(s9),
			)
		} else {
			return s9
		}
	}()
	if alHas(visited, "rt_d_ryu_cinv") {
		return xaCompRtAddRaw(
			"rt_d_ryu_cinv",
			xaAirRtW1nU64sBytes(xaAirRtW1nRyuCinvList(), nil),
			visited,
			alHead(s10),
			alTail(s10),
		)
	} else {
		return s10
	}
}

// Materialize only the live `w1d` primary raw tables in exact `xa-air-rt-w1d-data` order.
// local
func xaCompRtLiveW1dRaws(visited any, acc any, em any) any {
	s0 := func() any {
		if alHas(visited, "rt_d_empty_map_raw") {
			return xaCompRtAddRaw(
				"rt_d_empty_map_raw",
				[]any{168, 24, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 7, 0, 0, 0, 0, 0, 0, 0},
				visited,
				acc,
				em,
			)
		} else {
			return alCons(acc, em)
		}
	}()
	s1 := func() any {
		if alHas(visited, "rt_d_byte_strs") {
			return xaCompRtAddRaw(
				"rt_d_byte_strs",
				xaAirRtW1dByteStrsRev(255, nil),
				visited,
				alHead(s0),
				alTail(s0),
			)
		} else {
			return s0
		}
	}()
	s2 := func() any {
		if alHas(visited, "rt_d_sha_h0") {
			return xaCompRtAddRaw(
				"rt_d_sha_h0",
				xaAirRtW1dU32sToLe(
					[]any{
						1779033703,
						3144134277,
						1013904242,
						2773480762,
						1359893119,
						2600822924,
						528734635,
						1541459225,
					},
				),
				visited,
				alHead(s1),
				alTail(s1),
			)
		} else {
			return s1
		}
	}()
	s3 := func() any {
		if alHas(visited, "rt_d_sha_k") {
			return xaCompRtAddRaw(
				"rt_d_sha_k",
				xaAirRtW1dU32sToLe(xaRtActShaKList()),
				visited,
				alHead(s2),
				alTail(s2),
			)
		} else {
			return s2
		}
	}()
	s4 := func() any {
		if alHas(visited, "rt_d_sha_k64") {
			return xaCompRtAddRaw(
				"rt_d_sha_k64",
				xaAirRtW1dU32sToU64Le(xaRtActShaKList()),
				visited,
				alHead(s3),
				alTail(s3),
			)
		} else {
			return s3
		}
	}()
	s5 := func() any {
		if alHas(visited, "rt_d_lut_ws") {
			return xaCompRtAddRaw(
				"rt_d_lut_ws",
				xaAirRtW1dLut256Rev(255, []any{9, 10, 13, 32}, nil),
				visited,
				alHead(s4),
				alTail(s4),
			)
		} else {
			return s4
		}
	}()
	s6 := func() any {
		if alHas(visited, "rt_d_lut_delim") {
			return xaCompRtAddRaw(
				"rt_d_lut_delim",
				xaAirRtW1dLut256Rev(255, []any{9, 10, 13, 32, 34, 39, 40, 41, 44, 59, 96}, nil),
				visited,
				alHead(s5),
				alTail(s5),
			)
		} else {
			return s5
		}
	}()
	s7 := func() any {
		if alHas(visited, "rt_d_simd_ws") {
			return xaCompRtAddRaw(
				"rt_d_simd_ws",
				xaAirRtW1dSplats32Rev([]any{32, 13, 10, 9}, nil),
				visited,
				alHead(s6),
				alTail(s6),
			)
		} else {
			return s6
		}
	}()
	s8 := func() any { if alHas(visited, "rt_d_simd_hmask") { return xaCompRtAddRaw("rt_d_simd_hmask", xaAirRtW1dHmaskRev(32, nil), visited, alHead(s7), alTail(s7)) }; return s7 }()
	s9 := func() any {
		if alHas(visited, "rt_d_simd_delim") {
			return xaCompRtAddRaw(
				"rt_d_simd_delim",
				xaAirRtW1dSplats32Rev([]any{96, 59, 44, 41, 40, 39, 34, 32, 13, 10, 9}, nil),
				visited,
				alHead(s8),
				alTail(s8),
			)
		} else {
			return s8
		}
	}()
	s10 := func() any {
		if alHas(visited, "rt_d_simd_atom_k") {
			return xaCompRtAddRaw(
				"rt_d_simd_atom_k",
				xaAirRtW1dSplats32Rev([]any{96, 59, 211}, nil),
				visited,
				alHead(s9),
				alTail(s9),
			)
		} else {
			return s9
		}
	}()
	s11 := func() any {
		if alHas(visited, "rt_d_bit32") {
			return xaCompRtAddRaw(
				"rt_d_bit32",
				xaAirRtW1dU32sToLe(
					[]any{
						1,
						2,
						4,
						8,
						16,
						32,
						64,
						128,
						256,
						512,
						1024,
						2048,
						4096,
						8192,
						16384,
						32768,
						65536,
						131072,
						262144,
						524288,
						1048576,
						2097152,
						4194304,
						8388608,
						16777216,
						33554432,
						67108864,
						134217728,
						268435456,
						536870912,
						1073741824,
						2147483648,
					},
				),
				visited,
				alHead(s10),
				alTail(s10),
			)
		} else {
			return s10
		}
	}()
	s12 := func() any {
		if alHas(visited, "rt_d_hmac_consts") {
			return xaCompRtAddRaw(
				"rt_d_hmac_consts",
				[]any{
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					54,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					92,
					128,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					0,
					3,
					0,
				},
				visited,
				alHead(s11),
				alTail(s11),
			)
		} else {
			return s11
		}
	}()
	s13 := func() any { if alHas(visited, "rt_d_crc32c_s8") { return xaCompRtAddRaw("rt_d_crc32c_s8", xaAirRtW1dCrc32cS8Bytes(), visited, alHead(s12), alTail(s12)) }; return s12 }()
	if alHas(visited, "rt_d_mask8_idx") {
		return xaCompRtAddRaw("rt_d_mask8_idx", xaAirRtW1dMask8Bytes(), visited, alHead(s13), alTail(s13))
	} else {
		return s13
	}
}

// Materialize only the live `w1d` crypto/html sub-group data records in exact `xa-air-rt-w1d-data` order.
// local
func xaCompRtLiveW1dSubs(visited any, acc any, em any) any {
	s0 := func() any { if alHas(visited, "rt_d_simd_html") { return xaCompRtLiveFromForms(xaAirRtW1dHtmlData(), nil, visited, nil, acc, em) }; return alCons(acc, em) }()
	s1 := xaCompRtLiveFromForms(
		[]any{
			[]any{alSym("data"), "rt_d_aead_hw_flags", "raw", []any{0, 0, 0, 0, 0, 0, 0, 0}},
			[]any{alSym("data"), "rt_d_aead_bad_key", "string", "AEAD: invalid key length\n"},
			[]any{alSym("data"), "rt_d_aead_bad_nonce", "string", "AEAD: invalid nonce length\n"},
			[]any{alSym("data"), "rt_d_aead_bad_blk", "string", "AES-128-ECB: block must be 16 bytes\n"},
			[]any{alSym("data"), "rt_d_aes256_ecb_bad_key", "string", "AES-256-ECB: key must be 32 bytes\n"},
			[]any{
				alSym("data"),
				"rt_d_aes256_ecb_bad_blk",
				"string",
				"AES-256-ECB: block must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_dec_bad_key",
				"string",
				"AES-128-ECB-decrypt: key must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_dec_bad_blk",
				"string",
				"AES-128-ECB-decrypt: block must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes256_dec_bad_key",
				"string",
				"AES-256-ECB-decrypt: key must be 32 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes256_dec_bad_blk",
				"string",
				"AES-256-ECB-decrypt: block must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_cbc_bad_key",
				"string",
				"AES-128-CBC-MAC: key must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_cbc_bad_iv",
				"string",
				"AES-128-CBC-MAC: iv must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_cbc_bad_blks",
				"string",
				"AES-128-CBC-MAC: blocks length must be a multiple of 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_ctr_bad_key",
				"string",
				"AES-128-CTR32BE: key must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes128_ctr_bad_iv",
				"string",
				"AES-128-CTR32BE: iv must be 16 bytes\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aead_too_long",
				"string",
				"AEAD: plaintext exceeds the per-nonce length limit\n",
			},
			[]any{
				alSym("data"),
				"rt_d_aes_rcon",
				"raw",
				[]any{1, 2, 4, 8, 16, 32, 64, 128, 27, 54, 0, 0, 0, 0, 0, 0},
			},
		},
		nil,
		visited,
		nil,
		alHead(s0),
		alTail(s0),
	)
	s2 := func() any {
		if (alHas(visited, "rt_d_keccak_rc") ||
			alHas(visited, "rt_d_keccak_bad") ||
			alHas(visited, "rt_d_pqc_hw_flags")) {
			return xaCompRtLiveFromForms(xaAirRtW1dKeccakData(), nil, visited, nil, alHead(s1), alTail(s1))
		} else {
			return s1
		}
	}()
	s3 := func() any {
		if (alHas(visited, "rt_d_mldsa_zeta") ||
			alHas(visited, "rt_d_mlkem_zeta") ||
			alHas(visited, "rt_d_pq_ntt_aux") ||
			alHas(visited, "rt_d_pq_mul_zeta") ||
			alHas(visited, "rt_d_pq_ntt_bad") ||
			alHas(visited, "rt_d_pq_mul_bad")) {
			return xaCompRtLiveFromForms(xaAirRtW1dPqData(), nil, visited, nil, alHead(s2), alTail(s2))
		} else {
			return s2
		}
	}()
	s4 := func() any {
		if (alHas(visited, "rt_d_sha512_k") ||
			alHas(visited, "rt_d_sha512_iv") ||
			alHas(visited, "rt_d_sha384_iv") ||
			alHas(visited, "rt_d_sha512_hw_flags")) {
			return xaCompRtLiveFromForms(xaAirRtW1dSha512Data(), nil, visited, nil, alHead(s3), alTail(s3))
		} else {
			return s3
		}
	}()
	s5 := func() any { if (alHas(visited, "rt_d_ecc_hw_flags") || alHas(visited, "rt_d_ecc_bad")) { return xaCompRtLiveFromForms(xaAirRtW1dEccData(), nil, visited, nil, alHead(s4), alTail(s4)) }; return s4 }()
	s6 := func() any { if (alHas(visited, "rt_d_blake2b_iv") || alHas(visited, "rt_d_blake2b_bad")) { return xaCompRtLiveFromForms(xaAirRtW1dBlake2bData(), nil, visited, nil, alHead(s5), alTail(s5)) }; return s5 }()
	s7 := func() any { if alHas(visited, "rt_d_sha1_iv") { return xaCompRtLiveFromForms(xaAirRtW1dSha1Data(), nil, visited, nil, alHead(s6), alTail(s6)) }; return s6 }()
	s8 := func() any { if alHas(visited, "rt_d_hmac_sha256_bad_st") { return xaCompRtLiveFromForms(xaAirRtW1dHmacData(), nil, visited, nil, alHead(s7), alTail(s7)) }; return s7 }()
	s9 := func() any { if (alHas(visited, "rt_d_modexp_hw_flags") || alHas(visited, "rt_d_modexp_bad")) { return xaCompRtLiveFromForms(xaAirRtW1dModexpData(), nil, visited, nil, alHead(s8), alTail(s8)) }; return s8 }()
	if (alHas(visited, "rt_d_sslot_hdr") || alHas(visited, "rt_d_sslot_bad")) {
		return xaCompRtLiveFromForms(xaAirRtW1dSivData(), nil, visited, nil, alHead(s9), alTail(s9))
	} else {
		return s9
	}
}

// Materialize only the live `w1d` data records in exact `xa-air-rt-w1d-data` order.
// local
func xaCompRtLiveW1d(visited any, acc any, em any) any {
	s0 := xaCompRtLiveW1dRaws(visited, acc, em)
	s1 := xaCompRtLiveFromForms(
		[]any{
			[]any{alSym("data"), "rt_d_msg_not_map", "string", "Expected map\n"},
			[]any{alSym("data"), "rt_d_msg_not_slice", "string", "Expected slice\n"},
			[]any{alSym("data"), "rt_d_msg_depth", "string", "Maximum recursion depth exceeded\n"},
			[]any{
				alSym("data"),
				"rt_d_msg_i32_rng",
				"string",
				"i32 element out of range (expected -2147483648..2147483647)\n",
			},
			[]any{alSym("data"), "rt_d_msg_u8_rng", "string", "u8 element out of range (expected 0..255)\n"},
			[]any{alSym("data"), "rt_d_msg_f32add_len", "string", "f32-vec-add length mismatch\n"},
			[]any{alSym("data"), "rt_d_msg_i32add_len", "string", "i32-vec-add length mismatch\n"},
			[]any{alSym("data"), "rt_d_msg_nul", "string", "Path contains interior NUL byte\n"},
			[]any{
				alSym("data"),
				"rt_d_msg_map_odd",
				"string",
				"map expects even number of key/value arguments\n",
			},
			[]any{alSym("data"), "rt_d_fmt_map_pfx", "string", "#<map:"},
			[]any{alSym("data"), "rt_d_fmt_pid_pfx", "string", "#<pid:"},
			[]any{alSym("data"), "rt_d_fmt_fut", "string", "#<future>"},
			[]any{alSym("data"), "rt_d_fmt_f64v_pfx", "string", "#<f64-vec:"},
			[]any{alSym("data"), "rt_d_fmt_i64v_pfx", "string", "#<i64-vec:"},
			[]any{alSym("data"), "rt_d_fmt_f32v_pfx", "string", "#<f32-vec:"},
			[]any{alSym("data"), "rt_d_fmt_i32v_pfx", "string", "#<i32-vec:"},
			[]any{alSym("data"), "rt_d_fmt_u8v_pfx", "string", "#<u8-vec:"},
			[]any{alSym("data"), "rt_d_ef_strbuf", "string", "strbuf: expected builder, got "},
			[]any{alSym("data"), "rt_d_fmt_gt", "string", ">"},
			[]any{alSym("data"), "rt_d_fmt_squote", "string", "'"},
			[]any{alSym("data"), "rt_d_fmt_dotch", "string", "."},
			[]any{alSym("data"), "rt_d_fmt_bar", "string", "|"},
			[]any{alSym("data"), "rt_d_fmt_esc_nl", "string", "\\n"},
			[]any{alSym("data"), "rt_d_fmt_esc_tab", "string", "\\t"},
			[]any{alSym("data"), "rt_d_fmt_esc_cr", "string", "\\r"},
			[]any{alSym("data"), "rt_d_w1d_io", "string", "File I/O error\n"},
		},
		nil,
		visited,
		nil,
		alHead(s0),
		alTail(s0),
	)
	return xaCompRtLiveW1dSubs(visited, alHead(s1), alTail(s1))
}

// Verify every visited `rt_d_*` label (excluding static-dropped PAL labels) was accounted for by the lazy selector.
// local
func xaCompRtRtdsCompleteP(rtds any, em any, hasFfiP any) any {
	if (rtds == nil) {
		return true
	} else {
		lbl := alHead(rtds)
		if (alHas(em, lbl) ||
			alEqual(lbl, "rt_d_sym_t") ||
			alTruthy(stringEqAt(lbl, 0, "rt_d_lib_")) ||
			((!alTruthy(hasFfiP)) && alTruthy(xaAirRtPalFfiStrP(lbl)))) {
			return xaCompRtRtdsCompleteP(alTail(rtds), em, hasFfiP)
		} else {
			return nil
		}
	}
}

// Lazily materialize live static x86-64 portable data records in exact merged order, skipping dead Ryu/PQ/AEAD/CRC/PAL
// table generators and falling back automatically to the full walk if any unrecognized `rt_d_*` label appears.
func xaCompRtLiveDataSelect(visited any) any {
	sc := xaCompRtScanVisited(mapKeys(visited), 0, nil)
	gm := alHead(sc)
	rtds := alTail(sc)
	s0 := xaCompRtLiveFromForms(xaAirRtCoreData(), nil, visited, nil, nil, map[any]any{})
	s1 := func() any { if ((gm & 1) == 0) { return s0 }; return xaCompRtLiveW1n(visited, alHead(s0), alTail(s0)) }()
	s2 := xaCompRtLiveW1d(visited, alHead(s1), alTail(s1))
	s3 := func() any { if ((gm & 2) == 0) { return s2 }; return xaCompRtLiveFromForms(xaAirRtW1sData(), nil, visited, nil, alHead(s2), alTail(s2)) }()
	s4 := func() any { if ((gm & 4) == 0) { return s3 }; return xaCompRtLiveFromForms(xaAirRtW1fData(), nil, visited, nil, alHead(s3), alTail(s3)) }()
	s5 := func() any { if ((gm & 8) == 0) { return s4 }; return xaCompRtLiveFromForms(xaAirRtW1uData(), nil, visited, nil, alHead(s4), alTail(s4)) }()
	s6 := xaCompRtLiveFromForms(xaAirRtW2sData(), nil, visited, nil, alHead(s5), alTail(s5))
	s7 := func() any { if ((gm & 16) == 0) { return s6 }; return xaCompRtLiveFromForms(xaAirRtW2pData(), nil, visited, nil, alHead(s6), alTail(s6)) }()
	hasFfiP := (!((gm & 32) == 0))
	s8 := func() any {
		if alTruthy(hasFfiP) {
			pal := xaAirRtPalData()
			palM := xaAirM4bStaticPalLabels(pal)
			return xaCompRtLiveFromForms(pal, palM, visited, true, alHead(s7), alTail(s7))
		} else {
			return s7
		}
	}()
	if alTruthy(xaCompRtRtdsCompleteP(rtds, alTail(s8), hasFfiP)) {
		return reverse(alHead(s8))
	} else {
		pal := xaAirRtPalData()
		return xaAirRtLiveDataForms(xaAirRtFullDataFormsPal(pal), xaAirM4bStaticPalLabels(pal), visited, nil)
	}
}

// Build a vector of lean template-only RT worker tasks from round-robin buckets of start offsets.
func xaCompRtBuildTmplTasks(bmap any, k any, nworkers any, id0 any, idStep any, cmodw any, tmpl any, collectBcP any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		task := []any{(id0 + ((k + 1) * idStep)), reverse(xaSbGetVal(k, bmap)), cmodw, tmpl, collectBcP}
		return xaCompRtBuildTmplTasks(
			bmap,
			alWrap((k + 1)),
			nworkers,
			id0,
			idStep,
			cmodw,
			tmpl,
			collectBcP,
			alCons(task, acc),
		)
	}
}

// Lower raw runtime routines and compile them like `xa-air-par-compile-fns` (identical code, IDs and chunking),
// preferring fast template-only workers when every routine hits the template table and falling back lazily otherwise.
// `rforms` holds raw forms or, from the template-only selection, routine names (mapped back to forms before lowering).
// Returns (cmod sst per-routine-bclo-lists-in-module-order); the lists are nil when `bclo-tbl` is nil.
func xaAirParLowerCompileRt(rforms any, targetS any, sigs any, bcloTbl any, modData any, fnLblMap any, dataMap any, cmod any, sst0 any, tmpl any) any {
	n := xaListLen(rforms)
	if ((n >= 1) && (xaCmodSandboxP(cmod) == nil)) {
		cmodp := xaAirPreinternDataLoop(modData, cmod)
		nworkers := func() any { if (n >= 48) { return 8 }; return 1 }()
		id0 := xaCmodXcmid(cmodp)
		starts := xaCompRtTmplStarts(rforms, tmpl, cmodp, nil)
		if (!(starts == nil)) {
			tmpl1 := xaCompTmplMaterializePieces(tmpl, starts)
			bmap := xaAirRrDealLoop(starts, 0, nworkers, map[any]any{})
			pos0 := alHead(sst0)
			pad0 := xaAlign32Pad(pos0)
			pos0a := alWrap((pos0 + pad0))
			acc0a := xaPushNops(pad0, nth(2, sst0))
			cmodEmpty := xaCmodUpd(
				cmodp,
				_code,
				nil,
				_cold,
				nil,
				_lams,
				nil,
				_symord,
				nil,
				_strord,
				nil,
				_bigord,
				nil,
				_quos,
				nil,
				_data,
				nil,
			)
			collectBcP := (!(bcloTbl == nil))
			sr := xaCompRtStreamBuckets(
				bmap,
				0,
				nworkers,
				id0,
				cmodp,
				cmodEmpty,
				tmpl1,
				4194304,
				pos0a,
				nth(1, sst0),
				acc0a,
				xaCmodXcmcold(cmodp),
				xaCmodXcmsyms(cmodp),
				xaCmodXcmsymord(cmodp),
				xaCmodXcmstrs(cmodp),
				xaCmodXcmstrord(cmodp),
				xaCmodXcmbigs(cmodp),
				xaCmodXcmbigord(cmodp),
				xaCmodXcmquos(cmodp),
				xaCmodXcmdata(cmodp),
				collectBcP,
				nil,
			)
			return []any{
				nth(0, sr),
				nth(1, sr),
				func() any { if alTruthy(collectBcP) { return xaAirRrUnchunkLoop(nth(2, sr), 0, n, nworkers, nil) }; return nil }(),
			}
		} else {
			cmodw := xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp))
			tmplFull := func() any { if (tmpl == nil) { return nil }; return xaCompTmplMaterializeAll(tmpl) }()
			fullForms := xaAirRtFullMergedForms()
			sigs1 := func() any { if (sigs == nil) { return xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs()) }; return sigs }()
			flm1 := func() any { if (sigs == nil) { return xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, map[any]any{})) }; return fnLblMap }()
			dm1 := func() any { if (dataMap == nil) { return xaBeX64BuildDataMapLoop(modData, map[any]any{}) }; return dataMap }()
			tasks := xaAirSplitChunksRr(
				xaAirRtNamedForms(rforms),
				nworkers,
				id0,
				10000000,
				cmodw,
				flm1,
				dm1,
				sigs1,
				[]any{targetS, bcloTbl, tmplFull, xaAirRtFpreTable()},
			)
			resVec := func() any { if (nworkers == 1) { return []any{xaAirParRtLowerCompileChunk(alAt(tasks, 0))} }; return pmapVec(xaAirParRtLowerCompileChunk, tasks) }()
			pos0 := alHead(sst0)
			pad0 := xaAlign32Pad(pos0)
			pos0a := alWrap((pos0 + pad0))
			acc0a := xaPushNops(pad0, nth(2, sst0))
			mpr := xaParMergeChunksOpts(
				resVec,
				0,
				cmodp,
				4194304,
				pos0a,
				nth(1, sst0),
				acc0a,
				xaCmodXcmcold(cmodp),
				xaCmodXcmsyms(cmodp),
				xaCmodXcmsymord(cmodp),
				xaCmodXcmstrs(cmodp),
				xaCmodXcmstrord(cmodp),
				xaCmodXcmbigs(cmodp),
				xaCmodXcmbigord(cmodp),
				xaCmodXcmquos(cmodp),
				xaCmodXcmdata(cmodp),
				true,
			)
			return []any{
				alHead(mpr),
				alTail(mpr),
				func() any { if (bcloTbl == nil) { return nil }; return xaAirRrUnchunkLoop(xaAirRrChunkVecsLoop(resVec, 0, nil), 0, n, nworkers, nil) }(),
			}
		}
	} else {
		fullForms := func() any { if (sigs == nil) { return xaAirRtFullMergedForms() }; return nil }()
		sigs1 := func() any { if (sigs == nil) { return xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs()) }; return sigs }()
		flm1 := func() any { if (sigs == nil) { return xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, map[any]any{})) }; return fnLblMap }()
		dm1 := func() any { if (dataMap == nil) { return xaBeX64BuildDataMapLoop(modData, map[any]any{}) }; return dataMap }()
		res := xaAirParRtLowerCompileLoop(
			xaAirRtNamedForms(rforms),
			targetS,
			sigs1,
			bcloTbl,
			flm1,
			dm1,
			cmod,
			sst0,
			nil,
			xaAirRaTargetX64(),
			nil,
			nil,
		)
		return []any{alHead(res), nth(1, res), nth(3, res)}
	}
}

// Run AIR-H opt, optional AIR-H verification, H-to-L lowering, and AIR-L opt over one chunk of functions.
func xaAirParVhlList(fns any, dataKinds any, vctx any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		afn1 := xaAirOptHFnDk(alHead(fns), dataKinds)
		_vr1 := func() any {
			if (vctx == nil) {
				return nil
			} else {
				vr := xaAirVVerifyFnOpts(afn1, nth(0, vctx), nth(1, vctx), nth(2, vctx), nil)
				if (alHead(vr) == nil) {
					panic(xaAirDrvJoinErrs(nth(1, vr), ""))
				} else {
					return nil
				}
			}
		}()
		afn2 := xaAirH2lFnWithData(afn1, dataKinds)
		afn3 := xaAirOptLFn(afn2)
		return xaAirParVhlList(alTail(fns), dataKinds, vctx, alCons(afn3, acc))
	}
}

// Partition `items` evenly across `nworkers` tasks with disjoint base IDs for `pmap-vec` execution.
func xaAirSplitChunksLoop(items any, k any, nworkers any, q any, r any, id0 any, idStep any, a1 any, a2 any, a3 any, a4 any, a5 any, acc any) any {
	if (k >= nworkers) {
		return xaAirListToVec(reverse(acc))
	} else {
		ck := (q + func() any { if (k < r) { return 1 }; return 0 }())
		pr := xaTakeDrop(items, ck, nil)
		task := []any{(id0 + ((k + 1) * idStep)), alHead(pr), a1, a2, a3, a4, a5}
		return xaAirSplitChunksLoop(
			alTail(pr),
			(k + 1),
			nworkers,
			q,
			r,
			id0,
			idStep,
			a1,
			a2,
			a3,
			a4,
			a5,
			alCons(task, acc),
		)
	}
}

// Parallel worker lowering one slice of scanned top-level definitions into AIR-H functions and module data.
func xaAirParLowerChunk(task any) any {
	baseDid := nth(0, task)
	chunkDefs := nth(1, task)
	fnSigs := nth(2, task)
	topFn := nth(3, task)
	pureCloP := nth(4, task)
	st0 := xaAirLMkSt(fnSigs, map[any]any{}, nil, baseDid)
	st0a := xaAirLStSetOpts(st0, pureCloP, nil, nil, topFn)
	return xaAirLLowerDefsLoop(chunkDefs, st0a, nil)
}

// Merge parallel lowering worker results into flat `(funcs . data)` lists, propagating any worker error.
func xaAirMergeLowerChunks(resVec any, idx any, faccRev any, daccRev any) any {
	if (idx >= alLen(resVec)) {
		return alCons(reverse(faccRev), reverse(daccRev))
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			panic(alTail(cr))
		} else {
			payload := alTail(cr)
			return xaAirMergeLowerChunks(
				resVec,
				alWrap((idx + 1)),
				xaRevPrepend(alHead(payload), faccRev),
				xaRevPrepend(alTail(payload), daccRev),
			)
		}
	}
}

// Predicate recognizing the synthetic `top-fn` or its non-user-defined lifted lambdas so they emit after `xa_init_program`.
func xaAirTopFnP(fname any, topFn any, funs any) any {
	return alOr(
		alEqual(fname, topFn),
		func() any {
			return alAnd(
				(xaSbGet(fname, funs) == nil),
				func() any {
					return func() any {
						pfx := alCat("__air_lam_", alCat(topFn, "_"))
						pl := alLen(pfx)
						return ((alLen(fname) >= pl) && alEqual(alSub(fname, 0, pl), pfx))
					}()
				},
			)
		},
	)
}

// Partition lowered AIR functions into `(non-top . top)` lists so top-level init code sits past `xa_init_program`.
func xaAirSplitTopFn(funcs any, topFn any, funs any, nonAcc any, topAcc any) any {
	if (funcs == nil) {
		return alCons(reverse(nonAcc), reverse(topAcc))
	} else {
		afn := alHead(funcs)
		if (alTruthy(xaAirTopFnP(xaAirFnName(afn), topFn, funs)) ||
			alEqual(xaAirFnBtOwner(afn, funs), topFn)) {
			return xaAirSplitTopFn(alTail(funcs), topFn, funs, nonAcc, alCons(afn, topAcc))
		} else {
			return xaAirSplitTopFn(alTail(funcs), topFn, funs, alCons(afn, nonAcc), topAcc)
		}
	}
}

// Partition scanned user def records into `(non-top . top)` for fused parallel AIR compilation.
func xaAirSplitTopDefs(defs any, topFn any, nonAcc any, topAcc any) any {
	if (defs == nil) {
		return alCons(reverse(nonAcc), reverse(topAcc))
	} else {
		d := alHead(defs)
		if alEqual(nth(0, d), topFn) {
			return xaAirSplitTopDefs(alTail(defs), topFn, nonAcc, alCons(d, topAcc))
		} else {
			return xaAirSplitTopDefs(alTail(defs), topFn, alCons(d, nonAcc), topAcc)
		}
	}
}

// Compile separated top-init AIR functions to peepholed x86-64 IR while accumulating their interned constants in `cmod`.
func xaAirCompileTopIrs(funcs any, fnLblMap any, dataMap any, cmod any, fastRaP any, acc any) any {
	if (funcs == nil) {
		return alCons(cmod, reverse(acc))
	} else {
		res := xaBeX64CompileFnOpts(
			alHead(funcs),
			fnLblMap,
			dataMap,
			cmod,
			fastRaP,
			(!(xaCmodSandboxP(cmod) == nil)),
		)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			irList := nth(0, payload)
			newCmod := nth(1, payload)
			return xaAirCompileTopIrs(
				alTail(funcs),
				fnLblMap,
				dataMap,
				xaCmodUpd(newCmod, _code, nil),
				fastRaP,
				alCons(xaPeepholeForMod(irList, newCmod), acc),
			)
		}
	}
}

// Stream a list of compiled x86-64 IR functions into the ELF stream state `sst`.
func xaAirStreamIrs(irs any, sst any) any {
	if (irs == nil) {
		return sst
	} else {
		return xaAirStreamIrs(alTail(irs), xaStreamAddFnIr(alHead(irs), 4194304, sst))
	}
}

// Merge a fused worker chunk's interned symbols, strings, bigints, quotes, and cold/data items into `mod`.
func xaAirMergeChunkCmod(cres any, mod any) any {
	csyms := nth(6, cres)
	cstrs := nth(7, cres)
	cbigs := nth(8, cres)
	return xaCmodUpd(
		mod,
		_code,
		nil,
		_cold,
		xaAppendFast(nth(5, cres), xaCmodXcmcold(mod)),
		_id,
		(xaCmodXcmid(mod) + 10000000),
		_syms,
		xaParMergeInternMap(csyms, xaCmodXcmsyms(mod)),
		_symord,
		xaAppendFast(csyms, xaCmodXcmsymord(mod)),
		_strs,
		xaParMergeInternMap(cstrs, xaCmodXcmstrs(mod)),
		_strord,
		xaAppendFast(cstrs, xaCmodXcmstrord(mod)),
		_bigs,
		xaParMergeInternMap(cbigs, xaCmodXcmbigs(mod)),
		_bigord,
		xaAppendFast(cbigs, xaCmodXcmbigord(mod)),
		_quos,
		xaAppendFast(nth(9, cres), xaCmodXcmquos(mod)),
		_data,
		xaAppendFast(nth(10, cres), xaCmodXcmdata(mod)),
		_dbg,
		xaDwsMergeDbg(
			xaCmodXcmdbg(mod),
			func() any { if (xaListLen(cres) > 11) { return nth(11, cres) }; return nil }(),
		),
	)
}

// Append a compiled worker chunk's aligned machine bytes and shifted symbol definitions onto `sst`.
func xaAirAppendChunkCode(cres any, vbase any, sst any) any {
	pos0 := alHead(sst)
	pad0 := xaAlign32Pad(pos0)
	pos0a := alWrap((pos0 + pad0))
	acc0a := xaPushNops(pad0, nth(2, sst))
	cpos := nth(0, cres)
	plen := nth(1, cres)
	pvec := nth(2, cres)
	rels := nth(3, cres)
	sdefs := nth(4, cres)
	cvbase := alWrap((vbase + pos0a))
	gtbl1 := xaParShiftDefs(sdefs, cvbase, nth(1, sst))
	acc1 := func() any { if (plen == 0) { return acc0a }; return alCons([]any{pvec, plen, rels, cvbase}, acc0a) }()
	return []any{alWrap((pos0a + cpos)), gtbl1, acc1}
}

// Compile forms through the AIR AArch64 backend with full flags plus `--profile`, `--check-contracts`, and `--trace`.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfFullProf(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any) any {
	return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn)
}

// Compile forms through the AIR AArch64 backend into an AArch64 ELF64 binary with full option flags.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfFull(forms any, capsStr any, shk any, pure any, o2 any) any {
	return xaBeA64BuildElfFromAir(forms, capsStr, shk, pure, o2)
}

// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed AArch64 ELF64 binary.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfO0(forms any) any {
	return xaBeA64BuildElfFromCmod(
		xaAirPrepCmodOpts(forms, "all", true, nil, true, nil, nil, nil, true),
		alSym("o0"),
	)
}

// Compile forms through the AIR AArch64 backend into a packed AArch64 ELF64 binary.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfPacked(forms any) any {
	return xaBeA64CompileElfPacked(forms)
}

// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed AArch64 ELF64 binary with actor stash ops admitted.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfEval(forms any) any {
	return xaBeA64CompileElfEval(forms)
}

// Compile forms at `-O2` through the AIR AArch64 backend into a packed shaken AArch64 ELF64 binary.
// !caps: (!jit !io !try)
func xaCompileAirA64ToElfO2(forms any) any {
	return xaCompileAirA64ToElfFull(forms, "all", true, true, true)
}

// Compile forms through the AIR AArch64 backend and serialize the ELF64 binary to hex (string or chunk list).
// !caps: (!jit !io !try)
func xaCompileAirA64ToElf(forms any) any {
	packed := xaCompileAirA64ToElfPacked(forms)
	return xaChunksToHexSafe(alTail(packed))
}

// Emit an 8-byte-aligned tagged static heap string object (header tag 16) for M4b runtime diagnostic messages.
func xaAirM4bDataTstr(lbl any, sval any, acc any) any {
	slen := alLen(sval)
	rawlen := (17 + slen)
	pad8 := xaAlign8Pad(rawlen)
	aligned := (rawlen + pad8)
	hdr := ((aligned * 256) + 16)
	zpad := (1 + pad8)
	return xaAsm(acc, align8(), label(lbl), quadData(hdr), quadData(slen), ascii(sval), zeroBytes(zpad))
}

// Emit static builtin closure objects (`rt_clo_*`) referenced by the program or runtime in M4b `.data`.
func xaAirM4bDataBclos(refs any, tbl any, acc any) any {
	if (refs == nil) {
		return acc
	} else {
		clbl := alHead(refs)
		hit := xaSbGet(clbl, tbl)
		if (hit == nil) {
			return xaAirM4bDataBclos(alTail(refs), tbl, acc)
		} else {
			spec := alTail(hit)
			flbl := nth(0, spec)
			arity := nth(1, spec)
			return xaAirM4bDataBclos(alTail(refs), tbl, xaRtDataBclo(clbl, flbl, arity, acc))
		}
	}
}

// Emit a labeled 128-byte statically initialized default ExtBytesRegistry (abi_version=1, va_cap=512 MiB).
// local
func xaAirM4bDataEbReg(acc any) any {
	return xaAsm(
		acc,
		align8(),
		label("rt_ext_bytes_default_reg"),
		ascii("TYBTXE2R"),
		quadData(549755813889),
		quadData(0),
		quadData(1),
		quadData(1),
		quadData(536870912),
		quadData(0),
		zeroBytes(24),
		quadData(1),
		zeroBytes(40),
	)
}

// Emit a labeled zero-initialized byte block of size `n` in M4b `.data`.
func xaAirM4bDataZ(lbl any, n any, acc any) any {
	return xaAsm(acc, label(lbl), zeroBytes(n))
}

// True when the kept runtime routine set `rt-names` retains any SHA-256 routine that calls `rt_sha256_blocks_shani`.
func xaAirM4bRtShaniNeededP(rtNames any) any {
	return ((!(xaSbHasP("rt_w1d_sha256_block", rtNames) == nil)) ||
		(!(xaSbHasP("rt_w1d_sha_update", rtNames) == nil)) ||
		(!(xaSbHasP("rt_sha256_raw", rtNames) == nil)) ||
		(!(xaSbHasP("rt_hmac_sha256_raw", rtNames) == nil)) ||
		(!(xaSbHasP("rt_w1d_hmac_sha256_init_raw", rtNames) == nil)) ||
		(!(xaSbHasP("rt_w1d_hmac_sha256_mac_raw", rtNames) == nil)) ||
		(!(xaSbHasP("rt_w1d_sha256_midstate_raw", rtNames) == nil)) ||
		(!(xaSbHasP("rt_w1d_sha256_from_mid_raw", rtNames) == nil)))
}

// Emit all mutable runtime global scalars, spinlocks, actor/pool/networking state, and CLI option slots for M4b.
func xaAirM4bRtDataScalars(acc any) any {
	__th_1 := acc
	__th_2 := xaRtDataQ("rt_cli_argc", 0, __th_1)
	__th_3 := xaRtDataQ("rt_cli_argv", 0, __th_2)
	__th_4 := xaRtDataQ("rt_cli_envp", 0, __th_3)
	__th_5 := xaRtDataQ("rt_main_stk_limit", 0, __th_4)
	__th_6 := xaRtDataQ("rt_const_frozen", 0, __th_5)
	__th_7 := xaRtDataQ("rt_perm_lock", 0, __th_6)
	__th_8 := xaRtDataQ("rt_perm_ptr", 0, __th_7)
	__th_9 := xaRtDataQ("rt_perm_end", 0, __th_8)
	__th_10 := xaRtDataQ("rt_sym_lock", 0, __th_9)
	__th_11 := xaRtDataQ("rt_hash_seed", 0, __th_10)
	__th_12 := xaRtDataQ("rt_semi_size", 33554432, __th_11)
	__th_13 := xaRtDataQ("rt_multicore_active", 0, __th_12)
	__th_14 := xaRtDataQ("rt_weak_swept", 0, __th_13)
	__th_15 := xaRtDataQ("rt_node_id", 0, __th_14)
	__th_16 := xaRtDataQ("rt_next_local_id", 2, __th_15)
	__th_17 := xaRtDataQ("rt_ffi_handle_next_gen", 0, __th_16)
	__th_18 := xaRtDataQ("rt_actor_lock", 0, __th_17)
	__th_19 := xaRtDataQ("rt_mon_fl_lock", 0, __th_18)
	__th_20 := xaRtDataQ("rt_mon_freelist", 0, __th_19)
	__th_21 := xaRtDataQ("rt_msg_slab_lock", 0, __th_20)
	__th_22 := xaRtDataQ("rt_msg_slab_head", 0, __th_21)
	__th_23 := xaRtDataQ("rt_msg_slab_cnt", 0, __th_22)
	__th_24 := xaRtDataQ("rt_xf_blk_lock", 0, __th_23)
	__th_25 := xaAirM4bDataZ("rt_xf_blk_head", 40, __th_24)
	__th_26 := xaAirM4bDataZ("rt_xf_blk_cnt", 40, __th_25)
	__th_27 := xaRtDataQ("rt_dead_thr_lock", 0, __th_26)
	__th_28 := xaRtDataQ("rt_dead_thr_head", 0, __th_27)
	__th_29 := xaRtDataQ("rt_pool_lock", 0, __th_28)
	__th_30 := xaRtDataQ("rt_pool_inited", 0, __th_29)
	__th_31 := xaRtDataQ("rt_pool_nworkers", 0, __th_30)
	__th_32 := xaRtDataQ("rt_pool_wake_seq", 0, __th_31)
	__th_33 := xaRtDataQ("rt_pool_l0_lock", 0, __th_32)
	__th_34 := xaRtDataQ("rt_pool_l0_job", 0, __th_33)
	__th_35 := xaRtDataQ("rt_pool_l0_gen", 0, __th_34)
	__th_36 := xaRtDataQ("rt_pool_l0_done", 0, __th_35)
	__th_37 := xaRtDataQ("rt_pool_l0_scratch", 0, __th_36)
	__th_38 := xaRtDataQ("rt_pool_l1_lock", 0, __th_37)
	__th_39 := xaRtDataQ("rt_pool_l1_job", 0, __th_38)
	__th_40 := xaRtDataQ("rt_pool_l1_done", 0, __th_39)
	__th_41 := xaRtDataQ("rt_pool_l1_helpers", 0, __th_40)
	__th_42 := xaRtDataQ("rt_pool_fut_lock", 0, __th_41)
	__th_43 := xaRtDataQ("rt_pool_fut_ring", 0, __th_42)
	__th_44 := xaRtDataQ("rt_pool_fut_head", 0, __th_43)
	__th_45 := xaRtDataQ("rt_pool_fut_tail", 0, __th_44)
	__th_46 := xaRtDataQ("rt_peer_lock", 0, __th_45)
	__th_47 := xaRtDataQ("rt_listen_fd", -1, __th_46)
	__th_48 := xaAirM4bDataEbReg(__th_47)
	__th_49 := xaRtDataQ("rt_ext_bytes_reg_ptr", 0, __th_48)
	__th_50 := xaRtDataQ("rt_ext_bytes_state", 0, __th_49)
	__th_51 := xaRtDataQ("rt_mut_bytes_gen", 0, __th_50)
	__th_52 := xaRtDataQ("rt_listen_port", 0, __th_51)
	__th_53 := xaRtDataQ("rt_tcp_conn_cnt", 0, __th_52)
	__th_54 := xaRtDataQ("rt_remote_pend", 0, __th_53)
	__th_55 := xaRtDataQ("rt_cpend_next", 0, __th_54)
	__th_56 := xaRtDataQ("rt_hs_next", 0, __th_55)
	__th_57 := xaRtDataQ("rt_ux_fd_lock", 0, __th_56)
	__th_58 := xaRtDataQ("rt_ux_fd_generation", 0, __th_57)
	__th_59 := xaRtDataQ("rt_shm_generation", 0, __th_58)
	__th_60 := xaRtDataQ("rt_proc_lock", 0, __th_59)
	__th_61 := xaRtDataQ("rt_proc_generation", 0, __th_60)
	__th_62 := xaRtDataQ("rt_rl_stdin_poison", 0, __th_61)
	__th_63 := xaRtDataQ("rt_media_hw_flags", 0, __th_62)
	__th_64 := xaRtDataQ("rt_opt_sbworker", 0, __th_63)
	__th_65 := xaRtDataQ("m4b_opt_call_cstr", 0, __th_64)
	__th_66 := xaRtDataQ("m4b_opt_out_cstr", 0, __th_65)
	__th_67 := xaRtDataQ("m4b_opt_outelf_cstr", 0, __th_66)
	__th_68 := xaRtDataQ("m4b_opt_outelfhex_cstr", 0, __th_67)
	__th_69 := xaRtDataQ("m4b_opt_jit_cstr", 0, __th_68)
	__th_70 := xaRtDataQ("m4b_opt_bench", 0, __th_69)
	__th_71 := xaRtDataQ("m4b_opt_gcstats", 0, __th_70)
	__th_72 := xaRtDataQ("m4b_opt_raw", 0, __th_71)
	__th_73 := xaRtDataQ("m4b_opt_fmtprog", 0, __th_72)
	__th_74 := xaRtDataQ("m4b_opt_profile", 0, __th_73)
	__th_75 := xaRtDataQ("m4b_opt_profjson", 0, __th_74)
	__th_76 := xaRtDataQ("m4b_opt_compd", 0, __th_75)
	__th_77 := xaRtDataQ("m4b_opt_rinit", 0, __th_76)
	__th_78 := xaRtDataQ("m4b_opt_rstep", 0, __th_77)
	__th_79 := xaRtDataQ("m4b_opt_rreply", 0, __th_78)
	__th_80 := xaRtDataQ("m4b_opt_tsep", 0, __th_79)
	__th_81 := xaRtDataQ("m4b_opt_sfile", 0, __th_80)
	__th_82 := xaAirM4bRtDataFpxFlags(__th_81)
	__th_83 := xaRtDataQ("rt_has_sha_ni", 0, __th_82)
	__th_84 := xaRtDataQ("rt_has_sse42", 0, __th_83)
	__th_85 := xaRtDataQ("rt_nur_rsv_base", 0, __th_84)
	__th_86 := xaRtDataQ("rt_nur_rsv_end", 0, __th_85)
	return xaRtDataQ("rt_arena_epoch_gen", 0, __th_86)
}

// Pack byte-addressed CLI C strings without inter-string padding; tagged diagnostics still self-align.
func xaAirM4bRtDataCstrs(acc any) any {
	__th_1 := acc
	__th_2 := xaRtDataPackedCstr("m4b_str_t_raw", "t", __th_1)
	__th_3 := xaRtDataPackedCstr("m4b_str_ok_raw", "ok", __th_2)
	__th_4 := xaRtDataPackedCstr("m4b_str_err_raw", "err", __th_3)
	__th_5 := xaRtDataPackedCstr("m4b_cstr_xa_cli_main", "xa-cli-main", __th_4)
	__th_6 := xaRtDataPackedCstr(
		"m4b_msg_init_oom",
		"Out of memory: cannot map the GC heap (try a smaller --gc-size)\n",
		__th_5,
	)
	__th_7 := xaRtDataPackedCstr("m4b_fl_dashdash", "--", __th_6)
	__th_8 := xaRtDataPackedCstr("m4b_fl_gcsize", "--gc-size", __th_7)
	__th_9 := xaRtDataPackedCstr("m4b_fl_gcthresh", "--gc-thresh", __th_8)
	__th_10 := xaRtDataPackedCstr("m4b_fl_gcs", "-s", __th_9)
	__th_11 := xaRtDataPackedCstr("m4b_fl_sbworker", "--sandbox-worker", __th_10)
	__th_12 := xaRtDataPackedCstr("m4b_fl_call", "--call", __th_11)
	__th_13 := xaRtDataPackedCstr("m4b_fl_arg", "--arg", __th_12)
	__th_14 := xaRtDataPackedCstr("m4b_fl_intarg", "--int-arg", __th_13)
	__th_15 := xaRtDataPackedCstr("m4b_fl_args", "--args", __th_14)
	__th_16 := xaRtDataPackedCstr("m4b_fl_filearg", "--file-arg", __th_15)
	__th_17 := xaRtDataPackedCstr("m4b_fl_filearg2", "--file-arg2", __th_16)
	__th_18 := xaRtDataPackedCstr("m4b_fl_alnfilearg", "--aln-file-arg", __th_17)
	__th_19 := xaRtDataPackedCstr("m4b_fl_alnmanifest", "--aln-manifest", __th_18)
	__th_20 := xaRtDataPackedCstr("m4b_fl_out", "--out", __th_19)
	__th_21 := xaRtDataPackedCstr("m4b_fl_outelf", "--out-elf", __th_20)
	__th_22 := xaRtDataPackedCstr("m4b_fl_outelfhex", "--out-elf-hex", __th_21)
	__th_23 := xaRtDataPackedCstr("m4b_fl_jitaln", "--jit-aln", __th_22)
	__th_24 := xaRtDataPackedCstr("m4b_fl_bench", "--bench", __th_23)
	__th_25 := xaRtDataPackedCstr("m4b_fl_gcstats", "--gc-stats", __th_24)
	__th_26 := xaRtDataPackedCstr("m4b_fl_raw", "--raw", __th_25)
	__th_27 := xaRtDataPackedCstr("m4b_fl_fmtprog", "--format-program", __th_26)
	__th_28 := xaRtDataPackedCstr("m4b_fl_profile", "--profile", __th_27)
	__th_29 := xaRtDataPackedCstr("m4b_fl_profjson", "--profile-json", __th_28)
	__th_30 := xaRtDataPackedCstr("m4b_fl_compd", "--compile-daemon", __th_29)
	__th_31 := xaRtDataPackedCstr("m4b_fl_rinit", "--repl-init", __th_30)
	__th_32 := xaRtDataPackedCstr("m4b_fl_rstep", "--repl-step", __th_31)
	__th_33 := xaRtDataPackedCstr("m4b_fl_rreply", "--repl-reply", __th_32)
	__th_34 := xaRtDataPackedCstr("m4b_fl_tsep", "--turn-sep", __th_33)
	__th_35 := xaRtDataPackedCstr("m4b_fl_sfile", "--script-file", __th_34)
	__th_36 := xaRtDataPackedCstr("m4b_env_no_shani", "ALIEN_NO_SHA_NI=", __th_35)
	__th_37 := xaRtDataPackedCstr("m4b_env_force_no_fma3", "ALIEN_FORCE_NO_FMA3=1", __th_36)
	__th_38 := xaRtDataPackedCstr("m4b_env_force_no_f16c", "ALIEN_FORCE_NO_F16C=1", __th_37)
	__th_39 := xaRtDataPackedCstr("m4b_env_no_avx2", "ALIEN_NO_AVX2=1", __th_38)
	__th_40 := xaRtDataPackedCstr("m4b_env_no_sse41", "ALIEN_NO_SSE41=1", __th_39)
	__th_41 := xaRtDataPackedCstr("m4b_env_no_avx512", "ALIEN_NO_AVX512=1", __th_40)
	__th_42 := xaAirM4bDataTstr("m4b_msg_bad_try", "xa-try expects a 0-arg function\n", __th_41)
	__th_43 := xaAirM4bDataTstr("m4b_msg_sb_try", "xa-try is not available inside a sandbox", __th_42)
	__th_44 := xaAirM4bDataTstr("m4b_msg_bad_ret", "return-val outside catch-return\n", __th_43)
	__th_45 := xaAirM4bDataTstr("m4b_msg_bad_call", "Unknown exported function\n", __th_44)
	__th_46 := xaAirM4bDataTstr("m4b_msg_bad_cli", "Invalid CLI option\n", __th_45)
	__th_47 := xaAirM4bDataTstr("m4b_msg_nl", "\n", __th_46)
	__th_48 := xaAirM4bDataTstr("m4b_msg_dot", ".", __th_47)
	__th_49 := xaAirM4bDataTstr("m4b_msg_bench_pfx", "BENCH_MS=", __th_48)
	__th_50 := xaAirM4bDataTstr("m4b_msg_gc_pfx", "GC_COLLECTIONS=", __th_49)
	__th_51 := xaAirM4bDataTstr("m4b_msg_gc_peak", " PEAK_LIVE=", __th_50)
	__th_52 := xaAirM4bDataTstr("m4b_msg_gc_alloc", " ALLOC_BYTES=", __th_51)
	__th_53 := xaAirM4bDataTstr("m4b_msg_gc_minor", " MINOR=", __th_52)
	__th_54 := xaAirM4bDataTstr("m4b_msg_gc_major", " MAJOR=", __th_53)
	return xaAirM4bDataTstr("m4b_msg_gc_wswept", " WEAK_SWEPT=", __th_54)
}

// Reserve adjacent, independently addressable, file-backed feature flag words.
// local
func xaAirM4bRtDataFpxFlags(acc any) any {
	__th_1 := acc
	__th_2 := xaRtDataQ("rt_has_avx2_fma", 0, __th_1)
	__th_3 := xaRtDataQ("rt_has_f16c", 0, __th_2)
	__th_4 := xaRtDataQ("rt_has_sse41", 0, __th_3)
	return xaRtDataQ("rt_has_avx512vl_dq", 0, __th_4)
}

// Emit `m4b_detect_avx512vl_dq()`: sets `rt_has_avx512vl_dq` to 1 when `rt_has_avx2_fma != 0`, OSXSAVE+XGETBV(0)
// enables XMM/YMM/opmask/ZMM state (`0xE6`), CPUID.7.0:EBX has AVX512F+DQ+VL, and `ALIEN_NO_AVX512=1` is absent.
func xaRtDetectAvx512Onto(acc any) any {
	return xaAsm(
		acc,
		label("m4b_detect_avx512vl_dq"),
		movRrip(0, "rt_has_avx2_fma"),
		cmpRi(0, 0),
		jccS("e", ".Lm4b_a512_dn"),
		push(3),
		xorRr(1, 1),
		xgetbv(),
		andRi(0, 230),
		cmpRi(0, 230),
		jccS("ne", ".Lm4b_a512_pop"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		shrRi(3, 16),
		andRi(3, 32771),
		cmpRi(3, 32771),
		jccS("ne", ".Lm4b_a512_pop"),
		pop(3),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jccS("e", ".Lm4b_a512_ok"),
		label(".Lm4b_a512_lp"),
		movRm(7, 8, 0),
		cmpRi(7, 0),
		jccS("e", ".Lm4b_a512_ok"),
		addRi(8, 8),
		leaRip(6, "m4b_env_no_avx512"),
		call("m4b_cstr_eq"),
		cmpRi(0, 0),
		jccS("e", ".Lm4b_a512_lp"),
		ret(),
		label(".Lm4b_a512_pop"),
		pop(3),
		ret(),
		label(".Lm4b_a512_ok"),
		movRi(0, 1),
		movRipr("rt_has_avx512vl_dq", 0),
		label(".Lm4b_a512_dn"),
		ret(),
	)
}

// Emit optional startup feature-detector calls encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
func xaRtDetectCallsOnto(detM any, acc any) any {
	m := func() any {
		if alEq(detM, true) {
			return 3
		} else if numberp(detM) {
			return detM
		} else {
			return 0
		}
	}()
	a1 := func() any { if (!((m & 1) == 0)) { return xaAsm(acc, call("m4b_detect_sse41")) }; return acc }()
	if (!((m & 2) == 0)) {
		return xaAsm(a1, call("m4b_detect_avx512vl_dq"))
	} else {
		return a1
	}
}

// Emit optional startup feature-detector helper bodies encoded in `det-m` (bit 0 = SSE4.1, bit 1 = AVX-512VL+DQ; `t` -> 3).
func xaRtDetectDefsOnto(detM any, acc any) any {
	m := func() any {
		if alEq(detM, true) {
			return 3
		} else if numberp(detM) {
			return detM
		} else {
			return 0
		}
	}()
	a1 := func() any { if (!((m & 1) == 0)) { return xaRtDetectSse41Onto(acc) }; return acc }()
	if (!((m & 2) == 0)) {
		return xaRtDetectAvx512Onto(a1)
	} else {
		return a1
	}
}

// Emit `m4b_detect_sse41()`: sets `rt_has_sse41` to 1 when CPUID.1:ECX bit 19 (SSE4.1) is set and
// `ALIEN_NO_SSE41=1` is absent from `rt_cli_envp`, else leaves 0 (SSE2 fallback). Preserves rbx.
func xaRtDetectSse41Onto(acc any) any {
	return xaAsm(
		acc,
		label("m4b_detect_sse41"),
		push(3),
		movRi(0, 1),
		cpuid(),
		pop(3),
		testRi(1, 524288),
		jccS("e", ".Lm4b_s41_dn"),
		movRrip(8, "rt_cli_envp"),
		cmpRi(8, 0),
		jccS("e", ".Lm4b_s41_ok"),
		label(".Lm4b_s41_lp"),
		movRm(7, 8, 0),
		cmpRi(7, 0),
		jccS("e", ".Lm4b_s41_ok"),
		addRi(8, 8),
		leaRip(6, "m4b_env_no_sse41"),
		call("m4b_cstr_eq"),
		cmpRi(0, 0),
		jccS("e", ".Lm4b_s41_lp"),
		ret(),
		label(".Lm4b_s41_ok"),
		movRi(0, 1),
		movRipr("rt_has_sse41", 0),
		label(".Lm4b_s41_dn"),
		ret(),
	)
}

// Emit `rt_x64_detect_sse41()`: probe CPUID.1:ECX bit 19 (SSE4.1) for C-hosted `--out-obj`/`--lib` binaries, plus
// `rt_x64_detect_sha_ni()`: store 1 into `rt_has_sha_ni` when SSSE3 + SSE4.1 (CPUID.1:ECX bits 9, 19) and SHA
// (CPUID.7.0:EBX bit 29) are all set, the static-ELF `m4b_detect_cpu_features` test. Both preserve rbx.
func xaRtX64DetectSse41Onto(acc any) any {
	return xaAsm(
		acc,
		label("rt_x64_detect_sse41"),
		push(3),
		movRi(0, 0),
		cpuid(),
		cmpRi(0, 1),
		jcc("b", ".Lrt_det_sse41_done"),
		movRi(0, 1),
		cpuid(),
		testRi(1, 524288),
		jcc("e", ".Lrt_det_sse41_done"),
		movRi(0, 1),
		movRipr("rt_has_sse41", 0),
		label(".Lrt_det_sse41_done"),
		pop(3),
		ret(),
		label("rt_x64_detect_sha_ni"),
		push(3),
		movRi(0, 0),
		cpuid(),
		cmpRi(0, 7),
		jcc("b", ".Lrt_det_shani_done"),
		movRi(0, 1),
		cpuid(),
		andRi(1, 524800),
		cmpRi(1, 524800),
		jcc("ne", ".Lrt_det_shani_done"),
		movRi(0, 7),
		xorRr(1, 1),
		cpuid(),
		testRi(3, 536870912),
		jcc("e", ".Lrt_det_shani_done"),
		movRi(0, 1),
		movRipr("rt_has_sha_ni", 0),
		label(".Lrt_det_shani_done"),
		pop(3),
		ret(),
	)
}

// Emit NUL-terminated symbol-name C-strings (`rt_js_<idx>`) for the M4b W^X JIT symbol table.
func xaAirM4bRtJsymStrs(syms any, idx any, acc any) any {
	if (syms == nil) {
		return acc
	} else {
		return xaAirM4bRtJsymStrs(
			alTail(syms),
			(idx + 1),
			xaRtDataCstr(alCat("rt_js_", alStr(idx)), alHead(syms), acc),
		)
	}
}

// Emit `(name-ptr, symbol-addr)` entries terminated by `(0, 0)` for `rt_jit_symtab`.
func xaAirM4bRtJsymEnts(syms any, idx any, acc any) any {
	if (syms == nil) {
		return xaAsm(acc, quadData(0), quadData(0))
	} else {
		lbl := alCat("rt_js_", alStr(idx))
		return xaAsm(acc, quadLabel(lbl), quadLabel(alHead(syms)), xaAirM4bRtJsymEnts(alTail(syms), (idx + 1)))
	}
}

// Emit the `rt_jit_symtab` lookup table: an `__xa_arch_x64_air` sentinel entry (routing `xa-jit-compile` to the
// AIR x86-64 JIT) then `(name-ptr, addr)` entries for every linkable M4b runtime symbol.
func xaAirM4bRtSymtabOnto(jitSyms any, acc any) any {
	if (jitSyms == nil) {
		return xaAsm(acc, align8(), label("rt_jit_symtab"), quadData(0), quadData(0))
	} else {
		acc1 := xaAsm(acc, label("rt_js_arch"), ascii("__xa_arch_x64_air"), zeroBytes(1), align8())
		__th_1 := acc1
		__th_2 := xaAirM4bRtJsymStrs(jitSyms, 0, __th_1)
		__th_3 := xaAsmLbl("rt_jit_symtab", __th_2)
		__th_4 := xaOp1("quad-label", "rt_js_arch", __th_3)
		__th_5 := xaOp1("quad-data", 1, __th_4)
		return xaAirM4bRtJsymEnts(jitSyms, 0, __th_5)
	}
}

// Emit a bare label pseudo-instruction `(0 nm)` onto an IR accumulator (pipeline helper).
func xaAsmLbl(nm any, acc any) any {
	return alCons([]any{0, nm}, acc)
}

// Record all string-named label definitions from an IR data list into an assembler label table.
func xaAirM4bCollectDataLbls(xs any, tbl any) any {
	if (xs == nil) {
		return tbl
	} else {
		f := alHead(xs)
		if (pairp(f) && alEqual(alHead(f), 0) && stringp(nth(1, f))) {
			return xaAirM4bCollectDataLbls(alTail(xs), xaLblPut(nth(1, f), true, tbl))
		} else {
			return xaAirM4bCollectDataLbls(alTail(xs), tbl)
		}
	}
}

// Collect target label names from a packed chunk's deferred relocation list `rels` into map `m`.
// local
func xaAirM4bCollectRelsLbls(rels any, m any) any {
	if (rels == nil) {
		return m
	} else {
		lbl := alHead(alTail(alHead(rels)))
		return xaAirM4bCollectRelsLbls(
			alTail(rels),
			func() any { if stringp(lbl) { return xaSbPut(lbl, true, m) }; return m }(),
		)
	}
}

// Collect all label names referenced by streaming x86-64 code accumulator `codeacc` into map `m`.
func xaAirM4bCollectCodeaccLbls(codeacc any, m any) any {
	if (codeacc == nil) {
		return m
	} else {
		el := alHead(codeacc)
		if pairp(el) {
			lbl := alHead(el)
			return xaAirM4bCollectCodeaccLbls(
				alTail(codeacc),
				func() any { if stringp(lbl) { return xaSbPut(lbl, true, m) }; return m }(),
			)
		} else if vecp(el) {
			return xaAirM4bCollectCodeaccLbls(alTail(codeacc), xaAirM4bCollectRelsLbls(alAt(el, 2), m))
		} else {
			return xaAirM4bCollectCodeaccLbls(alTail(codeacc), m)
		}
	}
}

// Collect all label names referenced by user data quad-label entries in `udata` into map `m`.
func xaAirM4bCollectUdataLbls(udata any, m any) any {
	if (udata == nil) {
		return m
	} else {
		it := alHead(udata)
		if (pairp(it) &&
			(alEqual(alHead(it), 47) || alEqual(alHead(it), "quad-label")) &&
			stringp(nth(1, it))) {
			return xaAirM4bCollectUdataLbls(alTail(udata), xaSbPut(nth(1, it), true, m))
		} else {
			return xaAirM4bCollectUdataLbls(alTail(udata), m)
		}
	}
}

// True when runtime `.data` label `nm` must be retained for `live-lbls` (referenced, zero-file-byte BSS buffer,
// `rt_clo_*`, or `rt_jit_symtab`).
// local
func xaAirM4bRtDataKeepLblP(nm any, liveLbls any) any {
	return alOr(
		xaSbHasP(nm, liveLbls),
		func() any {
			return alOr(
				xaRtBssBufferP(nm),
				func() any {
					return (alEqual(nm, "rt_jit_symtab") || ((alLen(nm) >= 7) && alEqual(alSub(nm, 0, 7), "rt_clo_")))
				},
			)
		},
	)
}

// Merge an incoming alignment directive `it` onto `pend-align`, keeping the stricter alignment (`51` > `50`).
// local
func xaAirM4bMergeAlign(pendAlign any, it any) any {
	if ((!(pendAlign == nil)) && alEqual(alHead(pendAlign), 51)) {
		return pendAlign
	} else {
		return it
	}
}

// Shake canonical M4b runtime `.data` directives `xs` against referenced label map `live-lbls`, always preserving
// the GC root range (`rt_static_roots_start..rt_static_roots_end`), the 416-byte `--gc-size` anchor block
// (`rt_cli_argc..rt_peer_lock`), `rt_clo_*` closures, and `rt_jit_symtab`.
// local
func xaAirM4bShakeRtDataLoop(xs any, liveLbls any, pin any, keep any, pendAlign any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		op := func() any { if pairp(it) { return alHead(it) }; return nil }()
		if (alEqual(op, 50) || alEqual(op, 51)) {
			if (!(pin == nil)) {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, pin, keep, nil, alCons(it, acc))
			} else {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, nil, keep, xaAirM4bMergeAlign(pendAlign, it), acc)
			}
		} else if alEqual(op, 0) {
			nm := nth(1, it)
			accA := func() any { if (pendAlign == nil) { return acc }; return alCons(pendAlign, acc) }()
			if alEq(pin, alSym("roots")) {
				if alEqual(nm, "rt_static_roots_end") {
					return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, nil, nil, nil, alCons(it, accA))
				} else {
					return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
				}
			} else if alEq(pin, alSym("semi")) {
				if alEqual(nm, "rt_peer_lock") {
					return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
				} else {
					return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
				}
			} else if alEqual(nm, "rt_static_roots_start") {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, alSym("roots"), true, nil, alCons(it, accA))
			} else if alEqual(nm, "rt_cli_argc") {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, alSym("semi"), true, nil, alCons(it, accA))
			} else if alTruthy(xaAirM4bRtDataKeepLblP(nm, liveLbls)) {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, nil, true, nil, alCons(it, accA))
			} else {
				return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, nil, nil, nil, acc)
			}
		} else if alTruthy(keep) {
			return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, pin, true, pendAlign, alCons(it, acc))
		} else {
			return xaAirM4bShakeRtDataLoop(alTail(xs), liveLbls, pin, nil, pendAlign, acc)
		}
	}
}

// Assemble the complete M4b runtime `.data` section using a pre-built `bclo-tbl` (avoids rebuilding the closure table).
func xaAirM4bRtDataOptsTbl(bcloRefs any, jitSyms any, bcloTbl any) any {
	__th_1 := xaAsm(
		nil,
		align8(),
		label("rt_static_roots_start"),
		label("rt_val_t"),
		quadData(7),
		label("rt_val_empty_str"),
		quadData(7),
		label("rt_user_cli_list"),
		quadData(7),
		label("rt_cli_call_args"),
		quadData(7),
		label("rt_ffi_state_root"),
		quadData(7),
		label("rt_static_roots_end"),
		label("rt_str_empty"),
		quadData(6160),
		quadData(0),
		quadData(0),
		label("m4b_bench_ts0"),
		zeroBytes(16),
		label("m4b_bench_ts1"),
		zeroBytes(16),
		label("rt_sym_buckets"),
		zeroBytes(8),
		label("rt_actor_buckets"),
		zeroBytes(8192),
		label("rt_pool_l0_inline_job"),
		zeroBytes(2112),
		label("rt_pool_l1_inline_job"),
		zeroBytes(320),
		label("rt_peer_buckets"),
		zeroBytes(2048),
		label("rt_conn_pend"),
		zeroBytes(2048),
		label("rt_hs_slots"),
		zeroBytes(256),
		label("rt_unix_fd_tab"),
		zeroBytes(32768),
		label("rt_shm_tab"),
		zeroBytes(2048),
		label("rt_proc_tab"),
		zeroBytes(2048),
		label("rt_mmap_tab"),
		zeroBytes(8208),
		label("rt_uring_tab"),
		zeroBytes(8208),
		label("rt_slab_pool"),
		zeroBytes(536),
		align16(),
		label("m4b_shani_shuf"),
		xaRtActEmitU32sOnto([]any{66051, 67438087, 134810123, 202182159}),
		align16(),
		label("m4b_shani_k32"),
		xaRtActEmitU32sOnto(xaRtActShaKList()),
		align8(),
	)
	__th_2 := xaAirM4bRtDataScalars(__th_1)
	__th_3 := xaAirM4bRtDataCstrs(__th_2)
	__th_4 := xaAirM4bDataBclos(
		bcloRefs,
		func() any { if (bcloTbl == nil) { return xaAirRtBcloTable() }; return bcloTbl }(),
		__th_3,
	)
	__th_5 := xaAirM4bRtSymtabOnto(jitSyms, __th_4)
	return reverse(__th_5)
}

// Assemble the complete M4b runtime `.data` section: GC root ranges, hash buckets, scalars, strings, builtin closures, and JIT symtab.
func xaAirM4bRtDataOpts(bcloRefs any, jitSyms any) any {
	return xaAirM4bRtDataOptsTbl(bcloRefs, jitSyms, nil)
}

// Assemble M4b runtime `.data` shaken directly by `live-lbls` using a pre-built `bclo-tbl`.
func xaAirM4bRtDataShakenTbl(bcloRefs any, jitSyms any, liveLbls any, bcloTbl any) any {
	base := xaAirM4bRtDataOptsTbl(bcloRefs, jitSyms, bcloTbl)
	if ((!(jitSyms == nil)) || (liveLbls == nil)) {
		return base
	} else {
		return xaAirM4bShakeRtDataLoop(base, liveLbls, nil, nil, nil, nil)
	}
}

// Assemble M4b runtime `.data` shaken directly by referenced label map `live-lbls` (full unshaken layout for JIT
// hosts or when `live-lbls` is nil). Both the ELF linker and `xa-m4b-verify-grounding` feed identical label sets.
func xaAirM4bRtDataShaken(bcloRefs any, jitSyms any, liveLbls any) any {
	return xaAirM4bRtDataShakenTbl(bcloRefs, jitSyms, liveLbls, nil)
}

// Emit the PAL-only `.data` globals (tracked perm slabs, --lib lifecycle and library-thread state, pool worker
// handle table, init error buffer) appended only to relocatable x86-64-linux objects: static zero-libc ELF binaries
// never reference them, and the 8 KiB Darwin futex table is never needed on Linux.
func xaAirM4bRtDataPal() any {
	return reverse(
		func() any {
			__th_1 := xaAsm(nil, align8())
			__th_2 := xaRtDataQ("rt_perm_chunk_head", 0, __th_1)
			__th_3 := xaRtDataQ("rt_lib_lifecycle_lock", 0, __th_2)
			__th_4 := xaRtDataQ("rt_lib_init_state", 0, __th_3)
			__th_5 := xaRtDataQ("rt_lib_err_active", 0, __th_4)
			__th_6 := xaRtDataQ("rt_lib_init_owner", 0, __th_5)
			__th_7 := xaRtDataQ("rt_lib_tc_count", 0, __th_6)
			__th_8 := xaRtDataQ("rt_lib_tc_key", 0, __th_7)
			__th_9 := xaRtDataQ("rt_lib_thr_live", 0, __th_8)
			__th_10 := xaRtDataQ("rt_lib_stopping", 0, __th_9)
			__th_11 := xaRtDataQ("rt_pool_stop", 0, __th_10)
			__th_12 := xaRtDataQ("rt_lib_orphan_msgs", 0, __th_11)
			__th_13 := xaRtDataQ("rt_has_fsgsbase", 0, __th_12)
			__th_14 := xaAirM4bDataZ("rt_lib_pool_thr", 128, __th_13)
			return xaAirM4bDataZ("rt_lib_init_errbuf", 256, __th_14)
		}(),
	)
}

// PAL-only `.data` globals of a relocatable x86-64 object for target descriptor td: xa-air-m4b-rt-data-pal plus, on
// Windows, the 8 KiB rt_pal_futex_table that holds all Win32 PAL state (SRW locks, condition variables, fd table).
func xaAirM4bRtDataPalFor(td any) any {
	if ((!(td == nil)) && alTruthy(xaAirRtTargetWindowsP(td))) {
		return xaAppendFast(
			xaAirM4bRtDataPal(),
			reverse(xaAirM4bDataZ("rt_pal_futex_table", 8192, xaAsm(nil, align8()))),
		)
	} else {
		return xaAirM4bRtDataPal()
	}
}

// Advance offset over one normalized data directive, returning the new byte offset.
// local
func xaM4bDataDirNext(ins any, pos any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0:
		return pos
	case 46, 47:
		return alWrap((pos + 8))
	case 48:
		return alWrap((pos + alLen(alHead(alTail(ins)))))
	case 49:
		return alWrap((pos + alHead(alTail(ins))))
	case 50:
		return alWrap((pos + xaAlign8Pad(pos)))
	default:
		if numberp(op) {
			return alWrap((pos + xaInstSize(ins, pos)))
		} else {
			return pos
		}
	}
}

// Walk normalized file-backed data directives and collect (sym start-va size) entries in reverse order.
// local
func xaM4bDataObjsWalk(insts any, pos any, vaddr any, curSym any, curStart any, acc any) any {
	if (insts == nil) {
		if (curSym == nil) {
			return acc
		} else {
			return alCons([]any{curSym, alWrap((vaddr + curStart)), alWrap((pos - curStart))}, acc)
		}
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		if alEq(op, 0) {
			acc1 := func() any { if (curSym == nil) { return acc }; return alCons([]any{curSym, alWrap((vaddr + curStart)), alWrap((pos - curStart))}, acc) }()
			return xaM4bDataObjsWalk(alTail(insts), pos, vaddr, nth(1, ins), pos, acc1)
		} else {
			return xaM4bDataObjsWalk(alTail(insts), xaM4bDataDirNext(ins, pos), vaddr, curSym, curStart, acc)
		}
	}
}

// Collect (sym base-va size) entries for relocated runtime BSS buffers from xa-rt-bss-split's (lbl . off) list.
// local
func xaM4bRtBssObjs(lbls any, base any, tot any, acc any) any {
	if (lbls == nil) {
		return acc
	} else {
		e := alHead(lbls)
		nxt := alTail(lbls)
		off := alTail(e)
		end := func() any { if (nxt == nil) { return tot }; return alTail(alHead(nxt)) }()
		return xaM4bRtBssObjs(
			nxt,
			base,
			tot,
			alCons([]any{alHead(e), alWrap((base + off)), alWrap((end - off))}, acc),
		)
	}
}

// Derive the complete static RW (data-objs ...) list in VA coordinates: file-backed runtime+user objects, user BSS
// (`xa_bss_base`), and every relocated runtime and user BSS buffer (e.g. `rt_mmap_tab`, `xa_qs_cells`).
func xaM4bDataObjsFromParts(rtdata any, udata any, bsssize any, datavaddr any) any {
	rtSplit := xaRtBssSplit(rtdata, 0, 49)
	uSplit := xaRtBssSplit(udata, 0, 49)
	prd := xaPass1Data(alHead(rtSplit), 0, datavaddr, map[any]any{})
	rtdsz := alHead(alTail(prd))
	pud := xaPass1Data(alHead(uSplit), rtdsz, datavaddr, alTail(alTail(prd)))
	datasz := alHead(alTail(pud))
	bssbase := alWrap((datasz + xaAlign8Pad(datasz)))
	bssend := alWrap((bssbase + bsssize))
	rtBssSize := alHead(alTail(rtSplit))
	rtBssBase := func() any { if (rtBssSize == 0) { return bssend }; return alWrap((bssend + xaAlign16Pad(bssend))) }()
	uBssSize := alHead(alTail(uSplit))
	uBssBase := func() any {
		e := alWrap((rtBssBase + rtBssSize))
		if (uBssSize == 0) {
			return e
		} else {
			return alWrap((e + xaAlign16Pad(e)))
		}
	}()
	__th_1 := xaM4bDataObjsWalk(alHead(prd), 0, datavaddr, nil, 0, nil)
	__th_2 := xaM4bDataObjsWalk(alHead(pud), rtdsz, datavaddr, nil, rtdsz, __th_1)
	__th_3 := alCons([]any{"xa_bss_base", alWrap((datavaddr + bssbase)), bsssize}, __th_2)
	__th_4 := xaM4bRtBssObjs(alTail(alTail(rtSplit)), alWrap((datavaddr + rtBssBase)), rtBssSize, __th_3)
	__th_5 := xaM4bRtBssObjs(alTail(alTail(uSplit)), alWrap((datavaddr + uBssBase)), uBssSize, __th_4)
	return reverse(__th_5)
}

// Read a little-endian 64-bit unsigned word from byte string `s` at `off`.
// local
func xaM4bU64At(s any, off any, i any, acc any) any {
	if (i == 8) {
		return acc
	} else {
		return xaM4bU64At(
			s,
			off,
			alWrap((i + 1)),
			(acc + (alAt(s, alWrap((off + i))) * alWrap(alShl(1, alWrap((8 * i)))))),
		)
	}
}

// Find the tiled code item `(name kind start end ...)` whose `[start, end)` contains `va`, or nil.
// local
func xaM4bFindItemVa(itemsV any, lo any, hi any, va any) any {
	if (lo >= hi) {
		return nil
	} else {
		mid := alShr(alWrap((lo + hi)), 1)
		it := alVecRef(itemsV, mid)
		st := nth(2, it)
		en := nth(3, it)
		if (va < st) {
			return xaM4bFindItemVa(itemsV, lo, mid, va)
		} else if (va >= en) {
			return xaM4bFindItemVa(itemsV, alWrap((mid + 1)), hi, va)
		} else {
			return it
		}
	}
}

// Scan every 8-byte-aligned file-backed RW data word for pointers into `[vbase + 192, vbase + code-end)`.
// local
func xaM4bScanDrefsLoop(elf any, dataOff any, dataVaddr any, j any, end any, itemsV any, nitems any, vbase any, codeEnd any, acc any) any {
	if (j >= end) {
		return reverse(acc)
	} else {
		w := xaM4bU64At(elf, alWrap((dataOff + j)), 0, 0)
		if ((w >= alWrap((vbase + 192))) && (w < alWrap((vbase + codeEnd)))) {
			it := xaM4bFindItemVa(itemsV, 0, nitems, w)
			return xaM4bScanDrefsLoop(
				elf,
				dataOff,
				dataVaddr,
				alWrap((j + 8)),
				end,
				itemsV,
				nitems,
				vbase,
				codeEnd,
				func() any { if (it == nil) { return acc }; return alCons([]any{alWrap((dataVaddr + j)), nth(0, it), w}, acc) }(),
			)
		} else {
			return xaM4bScanDrefsLoop(
				elf,
				dataOff,
				dataVaddr,
				alWrap((j + 8)),
				end,
				itemsV,
				nitems,
				vbase,
				codeEnd,
				acc,
			)
		}
	}
}

// Collect top-level non-dot labels from an x86-64 IR list into a list of `(name . kind)` pairs.
func xaM4bIrTopLabels(ir any, kind any, seen any, acc any) any {
	if (ir == nil) {
		return alCons(seen, acc)
	} else {
		ins := alHead(ir)
		op := alHead(ins)
		if ((alEq(op, 0) || alEq(op, alSym("label"))) &&
			pairp(alTail(ins)) &&
			stringp(nth(1, ins)) &&
			(alLen(nth(1, ins)) > 0) &&
			(!(alAt(nth(1, ins), 0) == 46)) &&
			(!(alHas(seen, nth(1, ins))))) {
			return xaM4bIrTopLabels(
				alTail(ir),
				kind,
				alPut(seen, nth(1, ins), true),
				alCons(alCons(nth(1, ins), kind), acc),
			)
		} else {
			return xaM4bIrTopLabels(alTail(ir), kind, seen, acc)
		}
	}
}

// Tail-recursively insert `x` into ascending `start-va` list `sorted`, prepending reversed prefix `pre`.
// local
func xaM4bInsItem(x any, sorted any, pre any) any {
	if (sorted == nil) {
		return xaRevPrepend(pre, []any{x})
	} else if (nth(2, x) <= nth(2, alHead(sorted))) {
		return xaRevPrepend(pre, alCons(x, sorted))
	} else {
		return xaM4bInsItem(x, alTail(sorted), alCons(alHead(sorted), pre))
	}
}

// Sort a list of `(name kind start-va extra)` entries by ascending `start-va`.
// local
func xaM4bSortItems(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaM4bSortItems(alTail(xs), xaM4bInsItem(alHead(xs), acc, nil))
	}
}

// 32-bit unsigned right-rotate of `x` by `n` bits.
// local
func xaM4bRotr32(x any, n any) any {
	return ((alShr(x, n) | alWrap(alShl(x, alWrap((32 - n))))) & 4294967295)
}

// Read one byte of the FIPS 180-4 SHA-256 padded message `s` (length `n`, total padded length `tot`) at index `i`.
// local
func xaM4bShaPadByte(s any, n any, tot any, i any) any {
	if (i < n) {
		return alAt(s, i)
	} else if (i == n) {
		return 128
	} else if (i < alWrap((tot - 8))) {
		return 0
	} else {
		return (alShr(alWrap((n * 8)), alWrap((alWrap((alWrap((tot - 1)) - i)) * 8))) & 255)
	}
}

// Read big-endian u32 word `j` (0..15) of the 64-byte block starting at `blk` in padded `s`.
// local
func xaM4bShaBlkW(s any, n any, tot any, blk any, j any) any {
	p := alWrap((blk + alWrap((j * 4))))
	return (alWrap(alShl(xaM4bShaPadByte(s, n, tot, p), 24)) | (alWrap(alShl(xaM4bShaPadByte(s, n, tot, alWrap((p + 1))), 16)) | (alWrap(alShl(xaM4bShaPadByte(s, n, tot, alWrap((p + 2))), 8)) | xaM4bShaPadByte(s, n, tot, alWrap((p + 3))))))
}

// Expand the 64-word SHA-256 message schedule `w` (vector of 64 u32s) for block at `blk`.
// local
func xaM4bShaSched(s any, n any, tot any, blk any, w any, i any) any {
	if (i >= 64) {
		return w
	} else if (i < 16) {
		return xaM4bShaSched(s, n, tot, blk, vecSet(w, i, xaM4bShaBlkW(s, n, tot, blk, i)), alWrap((i + 1)))
	} else {
		w15 := alVecRef(w, alWrap((i - 15)))
		w2 := alVecRef(w, alWrap((i - 2)))
		s0 := (xaM4bRotr32(w15, 7) ^ (xaM4bRotr32(w15, 18) ^ alShr(w15, 3)))
		s1 := (xaM4bRotr32(w2, 17) ^ (xaM4bRotr32(w2, 19) ^ alShr(w2, 10)))
		nv := (alWrap((alWrap((alVecRef(w, alWrap((i - 16))) + s0)) + alWrap((alVecRef(w, alWrap((i - 7))) + s1)))) & 4294967295)
		return xaM4bShaSched(s, n, tot, blk, vecSet(w, i, nv), alWrap((i + 1)))
	}
}

// Run the 64 SHA-256 compression rounds on `(a b c d e f g h)` using schedule `w` and constants `kv`.
// local
func xaM4bShaRounds(i any, w any, kv any, a any, b any, c any, d any, e any, f any, g any, h any) any {
	if (i >= 64) {
		return []any{a, b, c, d, e, f, g, h}
	} else {
		s1 := (xaM4bRotr32(e, 6) ^ (xaM4bRotr32(e, 11) ^ xaM4bRotr32(e, 25)))
		ch := ((e & f) ^ (((e ^ 4294967295) & 4294967295) & g))
		t1 := (alWrap((alWrap((alWrap((h + s1)) + ch)) + alWrap((alVecRef(kv, i) + alVecRef(w, i))))) & 4294967295)
		s0 := (xaM4bRotr32(a, 2) ^ (xaM4bRotr32(a, 13) ^ xaM4bRotr32(a, 22)))
		maj := ((a & b) ^ ((a & c) ^ (b & c)))
		t2 := (alWrap((s0 + maj)) & 4294967295)
		return xaM4bShaRounds(
			alWrap((i + 1)),
			w,
			kv,
			(alWrap((t1 + t2)) & 4294967295),
			a,
			b,
			c,
			(alWrap((d + t1)) & 4294967295),
			e,
			f,
			g,
		)
	}
}

// Process all 64-byte padded blocks of `s` into the 8-word SHA-256 state `st`.
// local
func xaM4bShaBlocks(s any, n any, tot any, blk any, kv any, w any, st any) any {
	if (blk >= tot) {
		return st
	} else {
		w1 := xaM4bShaSched(s, n, tot, blk, w, 0)
		r := xaM4bShaRounds(
			0,
			w1,
			kv,
			alVecRef(st, 0),
			alVecRef(st, 1),
			alVecRef(st, 2),
			alVecRef(st, 3),
			alVecRef(st, 4),
			alVecRef(st, 5),
			alVecRef(st, 6),
			alVecRef(st, 7),
		)
		st1 := []any{
			(alWrap((alVecRef(st, 0) + alVecRef(r, 0))) & 4294967295),
			(alWrap((alVecRef(st, 1) + alVecRef(r, 1))) & 4294967295),
			(alWrap((alVecRef(st, 2) + alVecRef(r, 2))) & 4294967295),
			(alWrap((alVecRef(st, 3) + alVecRef(r, 3))) & 4294967295),
			(alWrap((alVecRef(st, 4) + alVecRef(r, 4))) & 4294967295),
			(alWrap((alVecRef(st, 5) + alVecRef(r, 5))) & 4294967295),
			(alWrap((alVecRef(st, 6) + alVecRef(r, 6))) & 4294967295),
			(alWrap((alVecRef(st, 7) + alVecRef(r, 7))) & 4294967295),
		}
		return xaM4bShaBlocks(s, n, tot, alWrap((blk + 64)), kv, w1, st1)
	}
}

// Format one 32-bit unsigned integer `u` as 8 lowercase hex digits.
// local
func xaM4bU32Hex(u any, sh any, acc any) any {
	if (sh < 0) {
		return xaJoinRev(acc)
	} else {
		nib := (alShr(u, sh) & 15)
		dig := "0123456789abcdef"
		return xaM4bU32Hex(u, alWrap((sh - 4)), alCons(alSub(dig, nib, alWrap((nib + 1))), acc))
	}
}

// Format the 8-word SHA-256 state vector `st` into a 64-character lowercase hex digest.
// local
func xaM4bShaStHex(st any, i any, acc any) any {
	if (i >= 8) {
		return xaJoinRev(acc)
	} else {
		return xaM4bShaStHex(st, alWrap((i + 1)), alCons(xaM4bU32Hex(alVecRef(st, i), 28, nil), acc))
	}
}

// Pure Stage-0 FIPS 180-4 SHA-256 lowercase 64-char hex digest of raw bytes `s` for MACH-SHA item binding.
func xaM4bSha256Hex(s any) any {
	n := alLen(s)
	rem := (alWrap((n + 9)) & 63)
	tot := func() any { if (rem == 0) { return alWrap((n + 9)) }; return alWrap((alWrap((n + 9)) + alWrap((64 - rem)))) }()
	kv := xaAirListToVec(xaRtActShaKList())
	st0 := []any{
		1779033703,
		3144134277,
		1013904242,
		2773480762,
		1359893119,
		2600822924,
		528734635,
		1541459225,
	}
	st1 := xaM4bShaBlocks(s, n, tot, 0, kv, xaAirListToVec(xaRtActShaKList()), st0)
	return xaM4bShaStHex(st1, 0, nil)
}

// Assign `[start-va, end-va)` and SHA-256 byte digest to each sorted code item up to `code-end-va`.
// local
func xaM4bFinalizeItems(xs any, elf any, vbase any, codeEndVa any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		it := alHead(xs)
		nxt := alTail(xs)
		st := nth(2, it)
		en := func() any { if (nxt == nil) { return codeEndVa }; return nth(2, alHead(nxt)) }()
		bs := func() any { if (en > st) { return alSub(elf, alWrap((st - vbase)), alWrap((en - vbase))) }; return "" }()
		sh := xaM4bSha256Hex(bs)
		return xaM4bFinalizeItems(
			nxt,
			elf,
			vbase,
			codeEndVa,
			alCons([]any{nth(0, it), nth(1, it), st, en, nth(3, it), sh}, acc),
		)
	}
}

// Classify one rel32 relocation `(lbl . next-va)` into `(kind callee)` and insert into `em` keyed by source item name.
// local
func xaM4bAddRelEdge(lbl any, nextVa any, elf any, vbase any, itemsV any, nitems any, tbl any, em any) any {
	relVa := alWrap((nextVa - 4))
	srcIt := xaM4bFindItemVa(itemsV, 0, nitems, relVa)
	tgtVa := func() any { if (srcIt == nil) { return nil }; return xaLblGetVal(lbl, tbl) }()
	tgtIt := func() any { if numberp(tgtVa) { return xaM4bFindItemVa(itemsV, 0, nitems, tgtVa) }; return nil }()
	if ((srcIt == nil) || (tgtIt == nil)) {
		return em
	} else {
		fo := alWrap((relVa - vbase))
		b1 := func() any { if (fo >= 1) { return alAt(elf, alWrap((fo - 1))) }; return 0 }()
		b2 := func() any { if (fo >= 2) { return alAt(elf, alWrap((fo - 2))) }; return 0 }()
		snm := nth(0, srcIt)
		tnm := nth(0, tgtIt)
		sameP := alEqual(snm, tnm)
		kd := func() any {
			if (b1 == 232) {
				return alSym("call")
			} else if (b1 == 233) {
				if alTruthy(sameP) {
					return nil
				} else {
					return alSym("tail")
				}
			} else if ((b2 == 15) && (b1 >= 128) && (b1 <= 143)) {
				if alTruthy(sameP) {
					return nil
				} else {
					return alSym("cjmp")
				}
			} else {
				return alSym("addr")
			}
		}()
		if (kd == nil) {
			return em
		} else {
			cur := alGet(em, snm)
			ek := alCons(kd, tnm)
			if alTruthy(member(ek, cur)) {
				return em
			} else {
				return alPut(em, snm, alCons(ek, cur))
			}
		}
	}
}

// Walk a chunk vector's relocation list `(idx . (lbl . next-off))` and record code edges in `em`.
// local
func xaM4bChunkEdgesLoop(rels any, cvbase any, elf any, vbase any, itemsV any, nitems any, tbl any, em any) any {
	if (rels == nil) {
		return em
	} else {
		r := alHead(rels)
		el := alTail(r)
		lbl := alHead(el)
		nxt := alWrap((cvbase + alTail(el)))
		return xaM4bChunkEdgesLoop(
			alTail(rels),
			cvbase,
			elf,
			vbase,
			itemsV,
			nitems,
			tbl,
			xaM4bAddRelEdge(lbl, nxt, elf, vbase, itemsV, nitems, tbl, em),
		)
	}
}

// Walk streaming `codeacc` (scalar `(lbl . next-va)` pairs and chunk vectors) to build `item-name -> ((kind . callee) ...)`.
// local
func xaM4bCollectCodeEdges(codeacc any, elf any, vbase any, itemsV any, nitems any, tbl any, em any) any {
	if (codeacc == nil) {
		return em
	} else {
		el := alHead(codeacc)
		if pairp(el) {
			return xaM4bCollectCodeEdges(
				alTail(codeacc),
				elf,
				vbase,
				itemsV,
				nitems,
				tbl,
				xaM4bAddRelEdge(alHead(el), alTail(el), elf, vbase, itemsV, nitems, tbl, em),
			)
		} else if vecp(el) {
			return xaM4bCollectCodeEdges(
				alTail(codeacc),
				elf,
				vbase,
				itemsV,
				nitems,
				tbl,
				xaM4bChunkEdgesLoop(alAt(el, 2), alAt(el, 3), elf, vbase, itemsV, nitems, tbl, em),
			)
		} else {
			return xaM4bCollectCodeEdges(alTail(codeacc), elf, vbase, itemsV, nitems, tbl, em)
		}
	}
}

// Compute max GC slot count from `(142 5 -8 c)` running-count stores in `insts` (0 if none).
// local
func xaM4bIrMaxGcSlots(insts any, mx any) any {
	if (insts == nil) {
		return mx
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			(alHead(ins) == 142) &&
			(nth(1, ins) == 5) &&
			(nth(2, ins) == -8) &&
			numberp(nth(3, ins))) {
			return xaM4bIrMaxGcSlots(
				alTail(insts),
				func() any { if (nth(3, ins) > mx) { return nth(3, ins) }; return mx }(),
			)
		} else {
			return xaM4bIrMaxGcSlots(alTail(insts), mx)
		}
	}
}

// Index extracted jump-table entries `((jtbl-lbl tgt0 tgt1 ...) ...)` into a map keyed by `jtbl-lbl`.
func xaM4bJtblsToMap(jtbls any, m any) any {
	if (jtbls == nil) {
		return m
	} else {
		jt := alHead(jtbls)
		return xaM4bJtblsToMap(alTail(jtbls), alPut(m, alHead(jt), jt))
	}
}

// Collect jump-table metadata entries referenced by `(15 _ jtbl-lbl)` in `insts` (deduplicated, in order).
// local
func xaM4bFnJtbls(insts any, jtblM any, seen any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		ins := alHead(insts)
		if (pairp(ins) &&
			(alHead(ins) == 15) &&
			stringp(nth(2, ins)) &&
			alHas(jtblM, nth(2, ins)) &&
			(!(alHas(seen, nth(2, ins))))) {
			lbl := nth(2, ins)
			return xaM4bFnJtbls(alTail(insts), jtblM, alPut(seen, lbl, true), alCons(alGet(jtblM, lbl), acc))
		} else {
			return xaM4bFnJtbls(alTail(insts), jtblM, seen, acc)
		}
	}
}

// Build `fn-lbl -> normalized-insts` map across streamed `user-irs` for 1-to-1 `lfuncs`-ordered `--image` dumps.
// local
func xaM4bIrsByLbl(irs any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		ninsts := xaNormInsts(alHead(irs))
		flbl := func() any {
			if (pairp(ninsts) &&
				pairp(alHead(ninsts)) &&
				(alHead(alHead(ninsts)) == 0) &&
				stringp(nth(1, alHead(ninsts)))) {
				return nth(1, alHead(ninsts))
			} else {
				return ""
			}
		}()
		return xaM4bIrsByLbl(
			alTail(irs),
			func() any { if alEqual(flbl, "") { return acc }; return alPut(acc, flbl, ninsts) }(),
		)
	}
}

// Tail loop formatting `lfuncs` in AIR-L order using `ir-m` (`fn-lbl -> ninsts`) and `jtbl-m` with `(ev 1 ...)` evidence.
// local
func xaM4bFmtLfuncsMir(lfuncs any, fnLblMap any, irM any, jtblM any, mdata any, acc any) any {
	if (lfuncs == nil) {
		return xaJoinRev(alCons(")\n", acc))
	} else {
		afn := alHead(lfuncs)
		flbl := xaBeX64FnLbl(xaAirFnName(afn), fnLblMap)
		ninsts := func() any { if alHas(irM, flbl) { return alGet(irM, flbl) }; return nil }()
		return xaM4bFmtLfuncsMir(
			alTail(lfuncs),
			fnLblMap,
			irM,
			jtblM,
			mdata,
			func() any {
				if (ninsts == nil) {
					return acc
				} else {
					ngc := xaM4bIrMaxGcSlots(ninsts, 0)
					jts := xaM4bFnJtbls(ninsts, jtblM, map[any]any{}, nil)
					evS := xaBeX64Tier2DumpEvData(afn, ninsts, mdata)
					return alCons(xaCat5(
						"(",
						xaIrSexpEsc(flbl),
						xaCat3(" ", alStr(ngc), " 0 nil\n"),
						xaIrSexpList(ninsts),
						xaCat4(" ", xaDumpAirMirJtblsSexp(jts), evS, ")\n"),
					), acc)
				}
			}(),
		)
	}
}

// Format exact streamed user IR lists `user-irs` in `lfuncs` order as `USER-MIR` entries `(flbl meta-ngc 0 nil ninsts jtbls ev)`.
func xaM4bFmtUserMirIrs(irs any, lfuncs any, fnLblMap any, jtblM any, mdata any, acc any) any {
	return xaM4bFmtLfuncsMir(lfuncs, fnLblMap, xaM4bIrsByLbl(irs, map[any]any{}), jtblM, mdata, acc)
}

// Record one code edge `(kd . tnm)` from `snm` into `em` if `lbl` resolves to a tiled code item in `items-v`.
// local
func xaM4bAddIrEdge(snm any, kd any, lbl any, itemsV any, nitems any, tbl any, em any) any {
	va := func() any { if stringp(lbl) { return xaLblGetVal(lbl, tbl) }; return nil }()
	tit := func() any { if numberp(va) { return xaM4bFindItemVa(itemsV, 0, nitems, va) }; return nil }()
	if (tit == nil) {
		return em
	} else {
		tnm := nth(0, tit)
		sameP := alEqual(snm, tnm)
		k1 := func() any {
			if alEq(kd, alSym("call")) {
				return alSym("call")
			} else if alEq(kd, alSym("tail")) {
				if alTruthy(sameP) {
					return nil
				} else {
					return alSym("tail")
				}
			} else if alEq(kd, alSym("cjmp")) {
				if alTruthy(sameP) {
					return nil
				} else {
					return alSym("cjmp")
				}
			} else {
				return alSym("addr")
			}
		}()
		if (k1 == nil) {
			return em
		} else {
			cur := alGet(em, snm)
			ek := alCons(k1, tnm)
			if alTruthy(member(ek, cur)) {
				return em
			} else {
				return alPut(em, snm, alCons(ek, cur))
			}
		}
	}
}

// Walk normalized MIR instructions of user item `snm` and record all code edges (including backward calls) in `em`.
// local
func xaM4bUserIrEdges(snm any, insts any, itemsV any, nitems any, tbl any, em any) any {
	if (insts == nil) {
		return em
	} else {
		ins := alHead(insts)
		op := alHead(ins)
		em1 := func() any {
			if (op == 9) {
				return xaM4bAddIrEdge(snm, alSym("call"), nth(1, ins), itemsV, nitems, tbl, em)
			} else if ((op == 7) || (op == 8)) {
				return xaM4bAddIrEdge(snm, alSym("tail"), nth(1, ins), itemsV, nitems, tbl, em)
			} else if ((op == 5) || (op == 6)) {
				return xaM4bAddIrEdge(snm, alSym("cjmp"), nth(2, ins), itemsV, nitems, tbl, em)
			} else if (op == 15) {
				return xaM4bAddIrEdge(snm, alSym("addr"), nth(2, ins), itemsV, nitems, tbl, em)
			} else {
				return em
			}
		}()
		return xaM4bUserIrEdges(snm, alTail(insts), itemsV, nitems, tbl, em1)
	}
}

// Walk all streamed user IR lists and record every user item's code edges in `em`.
// local
func xaM4bCollectUserEdges(irs any, itemsV any, nitems any, tbl any, em any) any {
	if (irs == nil) {
		return em
	} else {
		ninsts := xaNormInsts(alHead(irs))
		flbl := func() any {
			if (pairp(ninsts) &&
				pairp(alHead(ninsts)) &&
				(alHead(alHead(ninsts)) == 0) &&
				stringp(nth(1, alHead(ninsts)))) {
				return nth(1, alHead(ninsts))
			} else {
				return ""
			}
		}()
		return xaM4bCollectUserEdges(
			alTail(irs),
			itemsV,
			nitems,
			tbl,
			func() any { if alEqual(flbl, "") { return em }; return xaM4bUserIrEdges(flbl, ninsts, itemsV, nitems, tbl, em) }(),
		)
	}
}

// Scan an `rt` item's bytes `[fo, fe)` for a pre-resolved template self-call `e8 <rel32>` targeting `fo`.
// local
func xaM4bRtHasSelfCallP(elf any, fo any, p any, fe any) any {
	if (alWrap((p + 5)) > fe) {
		return nil
	} else if ((alAt(elf, p) == 232) &&
		alTruthy(func() any {
			u := (alAt(elf, alWrap((p + 1))) | (alWrap(alShl(alAt(elf, alWrap((p + 2))), 8)) | (alWrap(alShl(alAt(elf, alWrap((p + 3))), 16)) | alWrap(alShl(alAt(elf, alWrap((p + 4))), 24)))))
			rel := func() any { if (u >= 2147483648) { return alWrap((u - 4294967296)) }; return u }()
			return (alWrap((alWrap((p + 5)) + rel)) == fo)
		}())) {
		return true
	} else {
		return xaM4bRtHasSelfCallP(elf, fo, alWrap((p + 1)), fe)
	}
}

// Record template-resolved self-call edges `(call . nm)` for every `rt` item in `items`.
// local
func xaM4bCollectRtSelfCalls(items any, elf any, vbase any, em any) any {
	if (items == nil) {
		return em
	} else {
		it := alHead(items)
		nm := nth(0, it)
		kd := nth(1, it)
		fo := alWrap((nth(2, it) - vbase))
		fe := alWrap((nth(3, it) - vbase))
		return xaM4bCollectRtSelfCalls(
			alTail(items),
			elf,
			vbase,
			func() any {
				if (alEq(kd, alSym("rt")) && alTruthy(xaM4bRtHasSelfCallP(elf, fo, fo, fe))) {
					cur := alGet(em, nm)
					ek := alCons(alSym("call"), nm)
					if alTruthy(member(ek, cur)) {
						return em
					} else {
						return alPut(em, nm, alCons(ek, cur))
					}
				} else {
					return em
				}
			}(),
		)
	}
}

// Format `(edges (kind "callee") ...)` for one item.
// local
func xaM4bFmtEdges(es any, acc any) any {
	if (es == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		e := alHead(es)
		return xaM4bFmtEdges(
			alTail(es),
			alCons(xaCat5(" (", alStr(alHead(e)), " \"", xaJsonEscStr(alTail(e)), "\")"), acc),
		)
	}
}

// Format a list of strings as quoted S-expression atoms separated by spaces.
// local
func xaM4bFmtStrs(xs any, acc any) any {
	if (xs == nil) {
		return xaJoinRev(acc)
	} else {
		return xaM4bFmtStrs(alTail(xs), alCons(xaCat3(" \"", xaJsonEscStr(alHead(xs)), "\""), acc))
	}
}

// Format `(data-objs ("sym" base size) ...)` as S-expression text.
// local
func xaM4bFmtDataObjs(objs any, acc any) any {
	if (objs == nil) {
		return xaJoinRev(alCons(")\n", acc))
	} else {
		o := alHead(objs)
		return xaM4bFmtDataObjs(
			alTail(objs),
			alCons(xaCat5(
				" (\"",
				xaJsonEscStr(nth(0, o)),
				"\" ",
				alStr(nth(1, o)),
				xaCat3(" ", alStr(nth(2, o)), ")"),
			), acc),
		)
	}
}

// Format `(drefs (data-va "item" target-va) ...)` as S-expression text.
// local
func xaM4bFmtDrefs(ds any, acc any) any {
	if (ds == nil) {
		return xaJoinRev(alCons(")\n", acc))
	} else {
		d := alHead(ds)
		return xaM4bFmtDrefs(
			alTail(ds),
			alCons(xaCat5(
				" (",
				alStr(nth(0, d)),
				" \"",
				xaJsonEscStr(nth(1, d)),
				xaCat3("\" ", alStr(nth(2, d)), ")"),
			), acc),
		)
	}
}

// Format `(items ...)` entries for stubs, runtime routines, and user functions (with recorded edges for T3).
// local
func xaM4bFmtItems(items any, edgesM any, acc any) any {
	if (items == nil) {
		return xaJoinRev(alCons("  )\n", acc))
	} else {
		it := alHead(items)
		nm := nth(0, it)
		kd := nth(1, it)
		st := nth(2, it)
		en := nth(3, it)
		ex := nth(4, it)
		sh := nth(5, it)
		es := xaM4bFmtEdges(reverse(alGet(edgesM, nm)), []any{" (edges"})
		line := func() any {
			if alEq(kd, alSym("stub")) {
				return xaCat5(
					"    (stub \"",
					xaJsonEscStr(nm),
					"\" tramp ",
					alStr(st),
					xaCat5(" ", alStr(en), " \"", sh, "\")\n"),
				)
			} else if alEq(kd, alSym("rt")) {
				return xaCat5(
					"    (rt \"",
					xaJsonEscStr(nm),
					"\" tmpl ",
					alStr(st),
					xaCat5(
						" ",
						alStr(en),
						func() any { if alTruthy(ex) { return " t \"" }; return " nil \"" }(),
						sh,
						xaCat3("\"", es, ")\n"),
					),
				)
			} else {
				return xaCat5(
					"    (user \"",
					xaJsonEscStr(nm),
					"\" \"",
					xaJsonEscStr(func() any { if stringp(ex) { return ex }; return nm }()),
					xaCat5("\" ", alStr(st), " ", alStr(en), xaCat5(" \"", sh, "\"", es, ")\n")),
				)
			}
		}()
		return xaM4bFmtItems(alTail(items), edgesM, alCons(line, acc))
	}
}

// Format the complete `(rt-air-v1 ...)` section from a linked-image context vector:
// `#('rt-air-ctx elf tbl codeend dataoff datasz dmemsz bclo-refs jit-syms rtdata udata bsssize raw-items core-roots err-roots static-roots codeacc)`.
func xaM4bBuildRtAirV1(ctx any) any {
	vbase := 4194304
	elf := alAt(ctx, 1)
	tbl := alAt(ctx, 2)
	codeend := alAt(ctx, 3)
	dataoff := alAt(ctx, 4)
	datasz := alAt(ctx, 5)
	dmemsz := alAt(ctx, 6)
	bcloRefs := alAt(ctx, 7)
	jitSyms := alAt(ctx, 8)
	rtdata := alAt(ctx, 9)
	udata := alAt(ctx, 10)
	bsssize := alAt(ctx, 11)
	rawItems := alAt(ctx, 12)
	coreRoots := alAt(ctx, 13)
	errRoots := alAt(ctx, 14)
	staticRoots := alAt(ctx, 15)
	codeacc := func() any { if (alLen(ctx) > 16) { return alAt(ctx, 16) }; return nil }()
	userIrs := func() any { if (alLen(ctx) > 17) { return alAt(ctx, 17) }; return nil }()
	initArgs := func() any { if (alLen(ctx) > 18) { return alAt(ctx, 18) }; return nil }()
	datavaddr := alWrap((vbase + dataoff))
	entry := xaLookupLabel("_start", tbl)
	sorted := xaM4bSortItems(rawItems, nil)
	items := xaM4bFinalizeItems(sorted, elf, vbase, alWrap((vbase + codeend)), nil)
	itemsV := xaAirListToVec(items)
	edgesM0 := xaM4bCollectCodeEdges(codeacc, elf, vbase, itemsV, alLen(itemsV), tbl, map[any]any{})
	edgesM1 := xaM4bCollectUserEdges(userIrs, itemsV, alLen(itemsV), tbl, edgesM0)
	edgesM := xaM4bCollectRtSelfCalls(items, elf, vbase, edgesM1)
	dobjs := xaM4bDataObjsFromParts(rtdata, udata, bsssize, datavaddr)
	drefs := xaM4bScanDrefsLoop(
		elf,
		dataoff,
		datavaddr,
		0,
		(datasz & -8),
		itemsV,
		alLen(itemsV),
		vbase,
		codeend,
		nil,
	)
	return xaCat5(
		xaCat5(
			"\n(rt-air-v1\n  (vbase 4194304)\n  (code-end ",
			alStr(codeend),
			")\n  (data-off ",
			alStr(dataoff),
			xaCat5(
				")\n  (data-filesz ",
				alStr(datasz),
				")\n  (data-memsz ",
				alStr(dmemsz),
				xaCat3(")\n  (entry ", alStr(entry), ")\n"),
			),
		),
		xaCat5(
			"  (data-args (",
			xaM4bFmtStrs(bcloRefs, nil),
			") (",
			xaM4bFmtStrs(jitSyms, nil),
			xaCat3("))\n  ", formatSexp(alCons(alSym("init-args"), initArgs)), "\n"),
		),
		xaCat3(
			"  (data-objs",
			xaM4bFmtDataObjs(dobjs, nil),
			xaCat5(
				"  (roots (core",
				xaM4bFmtStrs(coreRoots, nil),
				") (err",
				xaM4bFmtStrs(errRoots, nil),
				xaCat3(") (static", xaM4bFmtStrs(staticRoots, nil), "))\n"),
			),
		),
		xaCat3("  (drefs", xaM4bFmtDrefs(drefs, nil), "  (items\n"),
		xaCat3(xaM4bFmtItems(items, edgesM, nil), ")\n", ""),
	)
}

// Add zero-byte label aliases `(orig -> alt-va)` to `tbl` for any compact alternative kept in place of `orig`.
func xaM4bApplyZeroStubLbls(alts any, tbl any) any {
	if (alts == nil) {
		return tbl
	} else {
		edge := alHead(alts)
		orig := alHead(edge)
		alt := alTail(edge)
		va := func() any { if numberp(xaLblGetVal(orig, tbl)) { return nil }; return xaLblGetVal(alt, tbl) }()
		return xaM4bApplyZeroStubLbls(
			alTail(alts),
			func() any { if numberp(va) { return xaLblPut(orig, va, tbl) }; return tbl }(),
		)
	}
}

// Populate label table `tbl` from a list of `(name va)` pairs, rejecting duplicate names.
// local
func xaM4bLblPairsToTbl(ps any, tbl any) any {
	if (ps == nil) {
		return xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), tbl)
	} else {
		p := alHead(ps)
		nm := nth(0, p)
		if numberp(xaLblGetVal(nm, tbl)) {
			panic(alCat("duplicate label in grounding table: ", nm))
		} else {
			return xaM4bLblPairsToTbl(alTail(ps), xaLblPut(nm, nth(1, p), tbl))
		}
	}
}

// Reject raw-byte/data emission ops (`46..50`) or malformed alignment/instruction forms in USER-MIR before re-encoding.
// Allows pure canonical NOP alignment ops `51` (`(51)`) and `191` (`(191)` or `(191 n)` with `0 <= n <= 31`).
// local
func xaM4bUserIrSafeP(insts any) any {
	if (insts == nil) {
		return true
	} else if (!pairp(insts)) {
		return nil
	} else {
		ins := alHead(insts)
		if (!(pairp(ins) && numberp(alHead(ins)))) {
			return nil
		} else {
			op := alHead(ins)
			if ((op >= 46) && (op <= 50)) {
				return nil
			} else if (op == 51) {
				if (alTail(ins) == nil) {
					return xaM4bUserIrSafeP(alTail(insts))
				} else {
					return nil
				}
			} else if (op == 191) {
				if ((alTail(ins) == nil) ||
					(pairp(alTail(ins)) &&
						(alTail(alTail(ins)) == nil) &&
						numberp(nth(1, ins)) &&
						(!(f64p(nth(1, ins)))) &&
						(nth(1, ins) >= 0) &&
						(nth(1, ins) <= 31))) {
					return xaM4bUserIrSafeP(alTail(insts))
				} else {
					return nil
				}
			} else {
				return xaM4bUserIrSafeP(alTail(insts))
			}
		}
	}
}

// Merge local/re-encoded label entries from `src` over `dst` without mutating `dst`.
// local
func xaM4bMergeTblLoop(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		return xaM4bMergeTblLoop(alTail(ks), src, xaLblPut(k, alGet(src, k), dst))
	}
}

// Merge all label bindings in `src` onto `dst`.
// local
func xaM4bMergeTbl(src any, dst any) any {
	return xaM4bMergeTblLoop(mapKeys(src), src, dst)
}

// Re-encode each `(flbl insts)` user function using the trusted encoder at its VA from `tbl`,
// rejecting raw-emission ops and returning `((flbl start-va reenc-len reenc-sha256) ... . ref-m)`.
// local
func xaM4bReencodeUserLoop(ufns any, vbase any, tbl any, refM any, acc any) any {
	if (ufns == nil) {
		return alCons(reverse(acc), refM)
	} else {
		u := alHead(ufns)
		flbl := nth(0, u)
		insts := nth(1, u)
		st := xaLblGetVal(flbl, tbl)
		if (!numberp(st)) {
			panic(alCat("unknown user function label in re-encode: ", flbl))
		} else if (!alTruthy(xaM4bUserIrSafeP(insts))) {
			panic(alCat("forbidden raw-byte/align op in USER-MIR: ", flbl))
		} else {
			pos0 := alWrap((st - vbase))
			st1 := xaStreamAddFnIr(insts, vbase, []any{pos0, map[any]any{}, nil})
			endOff := nth(0, st1)
			tbl1 := xaM4bMergeTbl(nth(1, st1), tbl)
			refM1 := xaAirM4bCollectCodeaccLbls(nth(2, st1), refM)
			chunks := xaStreamResolveLoop(nth(2, st1), tbl1, nil)
			bs := xaChunksToBytes(chunks)
			sh := xaM4bSha256Hex(bs)
			return xaM4bReencodeUserLoop(
				alTail(ufns),
				vbase,
				tbl,
				refM1,
				alCons([]any{flbl, st, alWrap((endOff - pos0)), sh}, acc),
			)
		}
	}
}

// Collect generator event label names (`$ID:STR` -> `xstr_ID`, `'ID:F64` -> `xq_ID`, `&ID:PFX` -> `PFX<id>`) into `ev`.
// local
func xaM4bTmplScanEvents(lut any, s any, i any, end any, dict any, ev any) any {
	c := func() any { if (i < end) { return alAt(s, i) }; return 0 }()
	if (!((c == 36) || (c == 39) || (c == 38))) {
		return alCons(i, ev)
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		colon := stringFind(s, ":", i)
		idS := func() any { if ((colon > i) && (colon < j)) { return alSub(s, alWrap((i + 1)), colon) }; return "" }()
		pfx := func() any {
			if (c == 36) {
				return "xstr_"
			} else if (c == 39) {
				return "xq_"
			} else if (alWrap((j - colon)) == 3) {
				return alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((colon + 1))))
			} else {
				return xaAirM4bTmplCorrupt()
			}
		}()
		return xaM4bTmplScanEvents(lut, s, alWrap((j + 1)), end, dict, alPut(ev, alCat(pfx, idS), true))
	}
}

// Skip all consecutive space-delimited tokens starting with byte `ch` (used for `%` bclos and `.` static data).
// local
func xaM4bTmplSkipKind(s any, i any, end any, ch any) any {
	if ((i >= end) || (!(alAt(s, i) == ch))) {
		return i
	} else {
		return xaM4bTmplSkipKind(s, alWrap((xaAirM4bTmplTokEnd(s, i, end) + 1)), end, ch)
	}
}

// Scan `!LBLOFF` routine-local label definitions into `ltbl` (`lbl -> st + off`).
// local
func xaM4bTmplScanDefs(lut any, s any, i any, end any, dict any, st any, ltbl any) any {
	if ((i >= end) || (!(alAt(s, i) == 33))) {
		return alCons(i, ltbl)
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		lbl := alAt(dict, xaAirM4bTmplIdx(lut, s, alWrap((i + 1))))
		off := xaAirM4bTmplNum(s, alWrap((i + 3)), j)
		return xaM4bTmplScanDefs(lut, s, alWrap((j + 1)), end, dict, st, alPut(ltbl, lbl, alWrap((st + off))))
	}
}

// Re-encode a template record's `CODE` tokens at `st`, resolving local and global `@LBL` rel32s against `ltbl`/`tbl`,
// recording open 4-byte offsets (zeroed in the hash) for event-allocated data labels, and collecting global label refs.
// local
func xaM4bTmplReencCode(lut any, s any, i any, end any, sub any, st any, pos any, ltbl any, ev any, tbl any, refM any, acc any, opens any) any {
	if (i >= end) {
		return []any{pos, acc, opens, refM}
	} else {
		j := xaAirM4bTmplTokEnd(s, i, end)
		c := alAt(s, i)
		if (c == 64) {
			if (!(alWrap((j - i)) == 3)) {
				return xaAirM4bTmplCorrupt()
			} else {
				lbl := alAt(alAt(sub, 1), xaAirM4bTmplIdx(lut, s, alWrap((i + 1))))
				next := alWrap((pos + 4))
				lva := alGet(ltbl, lbl)
				if numberp(lva) {
					rel := alWrap((lva - alWrap((st + next))))
					return xaM4bTmplReencCode(
						lut,
						s,
						alWrap((j + 1)),
						end,
						sub,
						st,
						next,
						ltbl,
						ev,
						tbl,
						refM,
						alCons((288230376151711744 | (rel & 4294967295)), acc),
						opens,
					)
				} else if (!(alHas(ev, lbl))) {
					gva := xaLblGetVal(lbl, tbl)
					if (!numberp(gva)) {
						panic(alCat("unknown label in rt template re-encode: ", lbl))
					} else {
						rel := alWrap((gva - alWrap((st + next))))
						return xaM4bTmplReencCode(
							lut,
							s,
							alWrap((j + 1)),
							end,
							sub,
							st,
							next,
							ltbl,
							ev,
							tbl,
							xaSbPut(lbl, true, refM),
							alCons((288230376151711744 | (rel & 4294967295)), acc),
							opens,
						)
					}
				} else {
					return xaM4bTmplReencCode(
						lut,
						s,
						alWrap((j + 1)),
						end,
						sub,
						st,
						next,
						ltbl,
						ev,
						tbl,
						refM,
						alCons(288230376151711744, acc),
						alCons(pos, opens),
					)
				}
			}
		} else if (c == 35) {
			if (!(alWrap((j - i)) == 3)) {
				return xaAirM4bTmplCorrupt()
			} else {
				piece := alAt(alAt(sub, 2), xaAirM4bTmplIdx(lut, s, alWrap((i + 1))))
				return xaM4bTmplReencCode(
					lut,
					s,
					alWrap((j + 1)),
					end,
					sub,
					st,
					alWrap((pos + alHead(piece))),
					ltbl,
					ev,
					tbl,
					refM,
					xaRevPrepend(alTail(piece), acc),
					opens,
				)
			}
		} else {
			return xaM4bTmplReencCode(
				lut,
				s,
				alWrap((j + 1)),
				end,
				sub,
				st,
				alWrap((pos + xaAirM4bTmplRunLen(i, j))),
				ltbl,
				ev,
				tbl,
				refM,
				xaAirM4bTmplRun(lut, s, i, j, acc),
				opens,
			)
		}
	}
}

// Re-encode one `rt` item `(nm st)` from the trusted x86-64 template shards, returning `((nm len sha256 open-offs) . ref-m)`.
// local
func xaM4bReencodeRtOne(index any, o2P any, nm any, st any, tbl any, refM any) any {
	o1 := xaSbGetVal(nm, alAt(index, 3))
	o2 := func() any { if alTruthy(o2P) { return xaSbGetVal(nm, alAt(index, 5)) }; return nil }()
	start := func() any { if (o2 == nil) { return o1 }; return o2 }()
	if (start == nil) {
		panic(alCat("rt item missing from trusted x86-64 template shards: ", nm))
	} else {
		sub := alAt(alAt(index, 0), (start & 15))
		s := alAt(sub, 0)
		dict := alAt(sub, 1)
		lut := alAt(index, 4)
		off := alShr(start, 4)
		end := stringFind(s, "\n", off)
		hend := xaAirM4bTmplTokEnd(s, alWrap((off + 3)), end)
		i1 := xaAirM4bTmplSkipDeps(s, alWrap((hend + 1)), end)
		evr := xaM4bTmplScanEvents(lut, s, i1, end, dict, map[any]any{})
		i3 := xaM4bTmplSkipKind(s, alHead(evr), end, 37)
		dfr := xaM4bTmplScanDefs(lut, s, i3, end, dict, st, map[any]any{})
		i5 := xaM4bTmplSkipKind(s, alHead(dfr), end, 46)
		cr := xaM4bTmplReencCode(lut, s, i5, end, sub, st, 0, alTail(dfr), alTail(evr), tbl, refM, nil, nil)
		bs := xaChunksToBytes(reverse(nth(1, cr)))
		return alCons([]any{nm, nth(0, cr), xaM4bSha256Hex(bs), reverse(nth(2, cr))}, nth(3, cr))
	}
}

// Re-encode every `rt` item `(nm st)` from the trusted template shards, returning `(entries . ref-m)`.
// local
func xaM4bReencodeRtLoop(rtItems any, index any, o2P any, tbl any, refM any, acc any) any {
	if (rtItems == nil) {
		return alCons(reverse(acc), refM)
	} else {
		it := alHead(rtItems)
		pr := xaM4bReencodeRtOne(index, o2P, nth(0, it), nth(1, it), tbl, refM)
		return xaM4bReencodeRtLoop(alTail(rtItems), index, o2P, tbl, alTail(pr), alCons(alHead(pr), acc))
	}
}

// Build kept runtime routine name set map from `rt-items` (`((nm st) ...)`).
// local
func xaM4bRtKeptMap(rtItems any, m any) any {
	if (rtItems == nil) {
		return m
	} else {
		return xaM4bRtKeptMap(alTail(rtItems), alPut(m, nth(0, alHead(rtItems)), true))
	}
}

// Extract `(stub-name stub-va)` pairs for every top-level label in `ir` from `tbl1`.
// local
func xaM4bCollectStubVas(ir any, tbl1 any, seen any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else {
		ins := alHead(ir)
		if (pairp(ins) && (alHead(ins) == 0) && stringp(nth(1, ins))) {
			nm := nth(1, ins)
			if (alHas(seen, nm) || alTruthy(stringEqAt(nm, 0, "."))) {
				return xaM4bCollectStubVas(alTail(ir), tbl1, seen, acc)
			} else {
				va := xaLblGetVal(nm, tbl1)
				return xaM4bCollectStubVas(
					alTail(ir),
					tbl1,
					alPut(seen, nm, true),
					func() any { if numberp(va) { return alCons([]any{nm, va}, acc) }; return acc }(),
				)
			}
		} else {
			return xaM4bCollectStubVas(alTail(ir), tbl1, seen, acc)
		}
	}
}

// Reconstruct the shaken x86-64 trampoline bitmask directly from `cli-main-p` and defined stub labels in `tbl`.
// local
func xaM4bPinTrampMask(cliMainP any, tbl any) any {
	m0 := func() any { if alTruthy(cliMainP) { return 1 }; return 0 }()
	m1 := func() any { if numberp(xaLblGetVal("rt_gc_entry", tbl)) { return (m0 | 2) }; return m0 }()
	hasTry := numberp(xaLblGetVal("rt_b_xa_try", tbl))
	m2 := func() any {
		if alTruthy(hasTry) {
			return (m1 | 4)
		} else if numberp(xaLblGetVal("rt_catch_barrier", tbl)) {
			return (m1 | 1024)
		} else {
			return m1
		}
	}()
	m3 := func() any { if numberp(xaLblGetVal("rt_clone_thread", tbl)) { return (m2 | 8) }; return m2 }()
	m4 := func() any { if numberp(xaLblGetVal("rt_sb_catch", tbl)) { return (m3 | 16) }; return m3 }()
	m5 := func() any { if numberp(xaLblGetVal("rt_tail_guard", tbl)) { return (m4 | 32) }; return m4 }()
	m6 := func() any { if numberp(xaLblGetVal("rt_call_clo_vec", tbl)) { return (m5 | 64) }; return m5 }()
	m7 := func() any { if numberp(xaLblGetVal("m4b_parse_cli_dashdash", tbl)) { return (m6 | 128) }; return m6 }()
	m8 := func() any { if numberp(xaLblGetVal("rt_sb_longjmp", tbl)) { return (m7 | 256) }; return m7 }()
	m9 := func() any { if numberp(xaLblGetVal("rt_crc32c_hw", tbl)) { return (m8 | 512) }; return m8 }()
	m10 := func() any { if numberp(xaLblGetVal("rt_x64_wr_slow", tbl)) { return (m9 | 2048) }; return m9 }()
	m11 := func() any { if numberp(xaLblGetVal("m4b_detect_sse41", tbl)) { return (m10 | 4096) }; return m10 }()
	if numberp(xaLblGetVal("m4b_detect_avx512vl_dq", tbl)) {
		return (m11 | 8192)
	} else {
		return m11
	}
}

// Regenerate the contiguous trampoline + non-JIT stub prefix from `(xa-elf-code-off)` using the trusted generators
// and resolve against `tbl`, returning `((tramp-len tramp-sha256 stub-vas) . ref-m)`.
// local
func xaM4bPinStubs(cliMainP any, rtItems any, tbl any, vbase any, refM any) any {
	rtKept := xaM4bRtKeptMap(rtItems, map[any]any{})
	trampIr := xaAirM4bTrampolineIrMask(xaM4bPinTrampMask(cliMainP, tbl))
	stubIr := xaAirM4bNonjitStubsIr(rtKept)
	code0 := xaElfCodeOff()
	sst0 := []any{code0, map[any]any{}, nil}
	sst1a := xaStreamAddIr(trampIr, vbase, sst0)
	sst1 := func() any { if (stubIr == nil) { return sst1a }; return xaStreamAddIr(stubIr, vbase, sst1a) }()
	tbl1 := xaM4bMergeTbl(nth(1, sst1), tbl)
	refM1 := xaAirM4bCollectCodeaccLbls(nth(2, sst1), refM)
	chunks := xaStreamResolveLoop(nth(2, sst1), tbl1, nil)
	bs := xaChunksToBytes(chunks)
	s0 := xaM4bCollectStubVas(trampIr, tbl1, map[any]any{}, nil)
	s1 := xaM4bCollectStubVas(stubIr, tbl1, map[any]any{}, nil)
	return alCons([]any{alWrap((nth(0, sst1) - code0)), xaM4bSha256Hex(bs), xaAppendFast(s0, s1)}, refM1)
}

// Convert `(lbl . off)` pairs from `xa-rt-bss-split` into `(lbl off)` lists for S-expression serialization.
// local
func xaM4bBssPairsToLists(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xaM4bBssPairsToLists(alTail(ps), alCons([]any{alHead(alHead(ps)), alTail(alHead(ps))}, acc))
	}
}

// Validate that `ps` is a proper list of `(id . str)` pairs with non-negative integer ids and string values.
// local
func xaM4bInitPairsOkP(ps any) any {
	if (ps == nil) {
		return true
	} else if (!pairp(ps)) {
		return nil
	} else if (pairp(alHead(ps)) &&
		numberp(alHead(alHead(ps))) &&
		(alHead(alHead(ps)) >= 0) &&
		stringp(alTail(alHead(ps)))) {
		return xaM4bInitPairsOkP(alTail(ps))
	} else {
		return nil
	}
}

// Validate that `qs` is a proper list of `(qid . qval)` pairs with non-negative integer ids.
// local
func xaM4bInitQuosOkP(qs any) any {
	if (qs == nil) {
		return true
	} else if (!pairp(qs)) {
		return nil
	} else if (pairp(alHead(qs)) && numberp(alHead(alHead(qs))) && (alHead(alHead(qs)) >= 0)) {
		return xaM4bInitQuosOkP(alTail(qs))
	} else {
		return nil
	}
}

// Build a `str -> id` lookup map from validated `(id . str)` pairs.
// local
func xaM4bInitPairsToMap(ps any, m any) any {
	if (ps == nil) {
		return m
	} else {
		return xaM4bInitPairsToMap(alTail(ps), alPut(m, alTail(alHead(ps)), alHead(alHead(ps))))
	}
}

// True when `ufns` contains a verified user function with label `flbl`.
// local
func xaM4bUfnHasP(ufns any, flbl any) any {
	if (ufns == nil) {
		return nil
	} else if alEqual(nth(0, alHead(ufns)), flbl) {
		return true
	} else {
		return xaM4bUfnHasP(alTail(ufns), flbl)
	}
}

// Regenerate `xa_init_program` bytes from validated `init-args` using the trusted init generator and resolve against `tbl`.
// Returns `((init-va init-len init-sha256) . ref-m)`.
// local
func xaM4bPinInit(initArgs any, ufns any, o2P any, tbl any, vbase any, refM any) any {
	if (!(pairp(initArgs) && (xaListLen(initArgs) == 7))) {
		panic("malformed init-args for xa_init_program regeneration")
	} else {
		xcmid := nth(0, initArgs)
		topFn := nth(1, initArgs)
		hasTop := nth(2, initArgs)
		symord := nth(3, initArgs)
		bigord := nth(4, initArgs)
		strord := nth(5, initArgs)
		quos := nth(6, initArgs)
		initVa := xaLblGetVal("xa_init_program", tbl)
		if (!numberp(initVa)) {
			panic("missing xa_init_program label in grounding table")
		} else if (!(numberp(xcmid) && (xcmid >= 0) && stringp(topFn) && ((hasTop == nil) || alEq(hasTop, true)))) {
			panic("invalid init-args header fields")
		} else if (alTruthy(hasTop) && (!(alTruthy(xaM4bUfnHasP(ufns, alCat("xfn_", topFn)))))) {
			panic(alCat("init-args top-fn is not a verified user function: ", topFn))
		} else if (!(alTruthy(xaM4bInitPairsOkP(symord)) &&
			alTruthy(xaM4bInitPairsOkP(bigord)) &&
			alTruthy(xaM4bInitPairsOkP(strord)) &&
			alTruthy(xaM4bInitQuosOkP(quos)))) {
			panic("malformed init-args literal/quote tables")
		} else {
			cmodInit := makeXaCmod(
				nil,
				nil,
				xcmid,
				map[any]any{},
				nil,
				map[any]any{},
				nil,
				func() any { if alTruthy(hasTop) { return []any{true} }; return nil }(),
				map[any]any{},
				xaM4bInitPairsToMap(symord, map[any]any{}),
				reverse(symord),
				xaM4bInitPairsToMap(strord, map[any]any{}),
				reverse(strord),
				xaM4bInitPairsToMap(bigord, map[any]any{}),
				reverse(bigord),
				reverse(quos),
				nil,
				map[any]any{},
				map[any]any{},
				nil,
				map[any]any{},
				nil,
				"",
				nil,
				o2P,
				nil,
				nil,
			)
			pos0 := alWrap((initVa - vbase))
			res := xaAirM4bCompileInitProgram(cmodInit, topFn, []any{pos0, map[any]any{}, nil})
			sst1 := alTail(res)
			tbl1 := xaM4bMergeTbl(nth(1, sst1), tbl)
			refM1 := xaAirM4bCollectCodeaccLbls(nth(2, sst1), refM)
			chunks := xaStreamResolveLoop(nth(2, sst1), tbl1, nil)
			bs := xaChunksToBytes(chunks)
			return alCons([]any{initVa, alWrap((nth(0, sst1) - pos0)), xaM4bSha256Hex(bs)}, refM1)
		}
	}
}

// Trusted verifier grounding entrypoint: independently rebuilds runtime `data-objs`, file-backed runtime data bytes,
// relocated BSS, trampoline/stub prefix, `xa_init_program`, template-backed `rt` items, roots/fpre, and user `MACH-INSTS`.
func xaM4bVerifyGrounding(req any) any {
	bcloRefs := nth(0, req)
	jitSyms := nth(1, req)
	datavaddr := nth(2, req)
	vbase := nth(3, req)
	lblPairs := nth(4, req)
	ufns := nth(5, req)
	rtItems := nth(6, req)
	opts := nth(7, req)
	initArgs := nth(8, req)
	o2P := nth(0, opts)
	cliMainP := nth(1, opts)
	coreRoots := xaAirRtCompactCoreRoots()
	errRoots := xaAirM4bTmplErrRoots(coreRoots, nil)
	fpreNames := mapKeys(xaBeX64FpxUserTable())
	tbl := xaM4bLblPairsToTbl(lblPairs, map[any]any{})
	stubPr := xaM4bPinStubs(cliMainP, rtItems, tbl, vbase, map[any]any{})
	stubPin := alHead(stubPr)
	index := xaCompTmplIndex(xaAirM4bTmplTexts())
	rtPr := xaM4bReencodeRtLoop(rtItems, index, o2P, tbl, alTail(stubPr), nil)
	rtReenc := alHead(rtPr)
	uPr := xaM4bReencodeUserLoop(ufns, vbase, tbl, alTail(rtPr), nil)
	reenc := alHead(uPr)
	initPr := xaM4bPinInit(initArgs, ufns, o2P, tbl, vbase, alTail(uPr))
	initPin := alHead(initPr)
	liveLbls := alTail(initPr)
	rtdata := xaAirM4bRtDataShaken(bcloRefs, jitSyms, liveLbls)
	rtSplit := xaRtBssSplit(rtdata, 0, 49)
	prd := xaPass1Data(alHead(rtSplit), 0, datavaddr, map[any]any{})
	rtdsz := alHead(alTail(prd))
	rtFbObjs := reverse(xaM4bDataObjsWalk(alHead(prd), 0, datavaddr, nil, 0, nil))
	rtBssSize := alHead(alTail(rtSplit))
	rtBssLbls := xaM4bBssPairsToLists(alTail(alTail(rtSplit)), nil)
	rtFbBytes := xaChunksToBytes(reverse(xaPass2RawLoop(alHead(rtSplit), 0, datavaddr, tbl, nil)))
	rtFbSha := xaM4bSha256Hex(rtFbBytes)
	return []any{
		rtFbObjs,
		rtdsz,
		rtBssSize,
		rtBssLbls,
		coreRoots,
		errRoots,
		fpreNames,
		reenc,
		rtFbSha,
		stubPin,
		rtReenc,
		initPin,
	}
}

