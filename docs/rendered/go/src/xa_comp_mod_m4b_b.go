// [Alien pure view (go) | 217 fns, 0 structs | 22 effectful]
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

// Convert total static quote image cell count `qs-cells` into exact `xa_qs_*` prefault helper roots.
// local
func xaAirM4bQsRoots(qsCells any) any {
	if (qsCells <= 0) {
		return nil
	} else if (qsCells >= 65536) {
		return []any{"rt_w2s_qs_prefault", "rt_w2s_qs_pf_kick"}
	} else {
		return []any{"rt_w2s_qs_pf_kick"}
	}
}

// Unpack parallel fused M4b worker results into chunks while merging JIT flags, static quote cell totals, and
// deduplicated runtime refs (including exact bigint/quote initializer roots discovered per chunk).
func xaAirM4bUnpackFusedLoop(rawVec any, idx any, n any, chunksRev any, jitP any, bseen any, bacc any, rseen any, racc any, qsCells any) any {
	if (idx >= n) {
		return []any{xaAirListToVec(reverse(chunksRev)), jitP, reverse(bacc), racc, qsCells}
	} else {
		it := alAt(rawVec, idx)
		pch := nth(0, it)
		cjit := nth(1, it)
		cbclos := nth(2, it)
		crefs := nth(3, it)
		njit := alOr(jitP, func() any { return cjit })
		cquos := nth(9, pch)
		nqs := func() any { if alTruthy(njit) { return qsCells }; return xaAirM4bQsCellsSum(cquos, qsCells) }()
		qrefs0 := func() any { if (alTruthy(njit) || (nth(8, pch) == nil)) { return nil }; return []any{"rt_cstr_to_num"} }()
		qrefs := func() any { if alTruthy(njit) { return nil }; return xaAirRtScanQuosRoots(cquos, nil, qrefs0) }()
		crefs1 := func() any { if (qrefs == nil) { return crefs }; return xaRevPrepend(qrefs, crefs) }()
		br := func() any { if alTruthy(njit) { return alCons(bseen, bacc) }; return xaAirM4bDedupRefsLoop(cbclos, bseen, bacc) }()
		rr := func() any { if alTruthy(njit) { return alCons(rseen, racc) }; return xaAirM4bDedupRefsLoop(crefs1, rseen, racc) }()
		return xaAirM4bUnpackFusedLoop(
			rawVec,
			alWrap((idx + 1)),
			n,
			alCons(pch, chunksRev),
			njit,
			alHead(br),
			alTail(br),
			alHead(rr),
			alTail(rr),
			nqs,
		)
	}
}

// Select the raw (unlowered) portable runtime for an air-m4b x86-64 compile: (data rforms sigs lbl-map), the full
// runtime when the program can JIT (using single-pass fast loading when templates exist), else shaken routines plus kept-name set.
func xaAirM4bSelectRtRaw(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, bcloTbl any) any {
	return xaAirM4bSelectRtRawIndexed(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, bcloTbl, nil)
}

// Use dependency prefixes from the same index used by the linker, falling back to the raw graph for missing records.
// With a complete index (every shard has its link line and every reached routine a record) a non-sandbox compile
// selects, orders and filters the runtime from the tables alone (`xa-air-m4b-select-rt-tmpl`).
func xaAirM4bSelectRtRawIndexed(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, bcloTbl any, index any) any {
	return xaAirM4bSelectRtRawPrep(uRefs, cmod0b, usesJitP, bcloRefs0, hasQuosP, bcloTbl, index, nil, true)
}

// Select the runtime using the fused wave's preparation `prep` when available.
func xaAirM4bSelectRtRawPrep(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, bcloTbl any, index any, prep any, compactP any) any {
	if alTruthy(usesJitP) {
		if alTruthy(xaAirM4bTmplHaveP()) {
			return xaCompRtFullFast()
		} else {
			return xaAirRtFullRawAndLblMap()
		}
	} else {
		cliMainP := xaAirM4bMainExportP(cmod0b)
		ddP := alOr(
			xaAirRtInListP("rt_b_cli_args", uRefs),
			func() any {
				return xaAirRtInListP("rt_clo_cli_args", bcloRefs0)
			},
		)
		bcloFns := xaAirM4bBcloTargetFns(bcloRefs0, bcloTbl, nil)
		initQ := xaAirRtScanQuosRoots(
			xaCmodXcmquos(cmod0b),
			nil,
			func() any { if (xaCmodXcmbigord(cmod0b) == nil) { return nil }; return []any{"rt_cstr_to_num"} }(),
		)
		qExtra := func() any {
			if pairp(hasQuosP) {
				return hasQuosP
			} else if (hasQuosP == nil) {
				return nil
			} else {
				return []any{
					"rt_w2s_qs_prefault",
					"rt_w2s_qs_pf_kick",
					"rt_w2p_alloc_vec_nil",
					"rt_b_cons",
					"rt_b_map_from_pairs",
					"rt_f64_box",
					"rt_cstr_to_num",
				}
			}
		}()
		uAll := xaAppendFast(bcloFns, xaAppendFast(initQ, qExtra))
		er0 := func() any {
			if alTruthy(compactP) {
				sb := xaAirM4bStaticRtRootsCompact(ddP)
				s1 := func() any { if alTruthy(cliMainP) { return sb }; return xaRevPrepend(xaAirM4bGenericCliRoots(), sb) }()
				return xaRevPrepend(uAll, s1)
			} else {
				return xaRevPrepend(
					qExtra,
					alCons("rt_cstr_to_num", alCons("rt_f64_box", alCons("rt_w2p_alloc_vec_nil", xaAirM4bExtraRootsOpts(cmod0b, bcloRefs0, bcloTbl, nil)))),
				)
			}
		}()
		roots := func() any { if alTruthy(cliMainP) { return er0 }; return xaAirM4bUnbackedJitRoots(uRefs, bcloRefs0, er0, compactP) }()
		daemonP := xaAirM4bDaemonExportP(cmod0b)
		allZeroP := alAnd((!alTruthy(cliMainP)), func() any { return xaAirM4bExportsAllZeroP(cmod0b) })
		hasReplP := alAnd((!alTruthy(cliMainP)), func() any { return xaAirM4bExportsHasReplStepP(cmod0b) })
		alts := func() any { if alTruthy(compactP) { return xaAirRtCompactElfAltsExt(uRefs, uAll, roots, daemonP, cmod0b, cliMainP, allZeroP, hasReplP) }; return nil }()
		parP := alOr(xaAirRtRefsUseParP(uRefs), func() any { return xaAirRtRefsUseParP(roots) })
		linkMode := func() any { if alTruthy(compactP) { return alCons(alSym("compact"), alts) }; return true }()
		fast := func() any { if ((index == nil) || alTruthy(xaCmodSandboxP(cmod0b))) { return nil }; return xaAirM4bSelectRtTmplAlts(index, uRefs, roots, bcloTbl, prep, compactP, alts, parP) }()
		if (!(fast == nil)) {
			return fast
		} else {
			r1 := xaAirRtShakenRawFromRefsOpts("x86-64", uRefs, roots, linkMode, index)
			v1 := nth(4, r1)
			if (alTruthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", v1)) &&
				(!(alTruthy(xaSbHasP("rt_sandbox_worker_main", v1))))) {
				return xaAirRtShakenRawFromRefsOpts(
					"x86-64",
					uRefs,
					alCons("rt_sandbox_worker_main", roots),
					linkMode,
					index,
				)
			} else {
				return r1
			}
		}
	}
}

// Template-only runtime selection for a static x86-64 compile with explicit compact alias list `alts`.
// local
func xaAirM4bSelectRtTmplAlts(index any, uRefs any, roots any, bcloTbl any, prep any, compactP any, alts any, parP any) any {
	li := xaAirM4bTmplStandaloneLinkInfoAlts(index, alts)
	if (li == nil) {
		return nil
	} else {
		rnames := alHead(li)
		recs := nth(2, li)
		wl0 := func() any { if alTruthy(compactP) { return xaRevPrepend(xaAirRtCompactCoreRoots(), xaRevPrepend(roots, uRefs)) }; return xaAirM4bTmplErrRoots(rnames, xaRevPrepend(xaAirRtShakeCoreRoots(), xaRevPrepend(roots, uRefs))) }()
		seed := func() any {
			if ((!alTruthy(compactP)) &&
				(!(prep == nil)) &&
				(!(alAt(prep, 4) == nil)) &&
				alEq(compactP, alAt(prep, 7)) &&
				(!alTruthy(parP))) {
				return alAt(prep, 4)
			} else {
				return map[any]any{}
			}
		}()
		v0 := xaAirM4bTmplReach(wl0, seed, recs, alHead(alTail(li)), bcloTbl, index)
		v1 := func() any {
			if ((!(v0 == nil)) &&
				alTruthy(xaSbHasP("rt_b_xa_jit_sandbox_isolated", v0)) &&
				(!(alTruthy(xaSbHasP("rt_sandbox_worker_main", v0))))) {
				return xaAirM4bTmplReach([]any{"rt_sandbox_worker_main"}, v0, recs, alHead(alTail(li)), bcloTbl, index)
			} else {
				return v0
			}
		}()
		kept := func() any { if (v1 == nil) { return nil }; return xaAirM4bTmplKept(rnames, v1, recs, nil) }()
		if (xaListLen(kept) < 2) {
			return nil
		} else if (prep == nil) {
			return []any{xaCompRtLiveDataSelect(v1), kept, nil, nil, v1}
		} else {
			live := xaAirRtLiveDataItems(alAt(prep, 1), v1, nil, nil)
			return []any{alHead(live), kept, nil, nil, v1, []any{alTail(live)}}
		}
	}
}

// Template-only runtime selection for a static x86-64 compile using the default standalone JIT alias set.
func xaAirM4bSelectRtTmpl(index any, uRefs any, roots any, bcloTbl any, prep any, compactP any) any {
	return xaAirM4bSelectRtTmplAlts(
		index,
		uRefs,
		roots,
		bcloTbl,
		prep,
		compactP,
		func() any { if alTruthy(compactP) { return xaAirRtStandaloneJitAlts() }; return nil }(),
		true,
	)
}

// M4b Stage 2 from pre-scanned user runtime refs: shake (or keep whole for JIT hosts) and lower-compile the runtime,
// stream trampolines + compat/stubs from offset 176 (or 272 when `jit-note-p` reserves the AIR JIT ELF note), and
// collect `rt_jit_symtab` entries; returns (cmod sst bclo-refs jit-syms cli-main-p rt-kept).
func xaAirM4bStage2RtFromRefs(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, jitNoteP any, compactP any) any {
	return xaAirM4bStage2RtPrepTbl(
		uRefs,
		cmod0b,
		usesJitP,
		bcloRefs0,
		hasQuosP,
		jitNoteP,
		nil,
		compactP,
		nil,
	)
}

// Link the selected runtime, reusing the fused wave's prepared index, trampolines, roots and data when available.
// A JIT ELF note moves the code offset, so its link must rebuild the trampoline stream.
func xaAirM4bStage2RtPrep(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, jitNoteP any, prep any, compactP any) any {
	return xaAirM4bStage2RtPrepTbl(
		uRefs,
		cmod0b,
		usesJitP,
		bcloRefs0,
		hasQuosP,
		jitNoteP,
		prep,
		compactP,
		nil,
	)
}

// `xa-air-m4b-stage2-rt-prep` reusing a hoisted `bclo-tbl0` and lazily indexing only the needed template variant/pieces.
// local
func xaAirM4bStage2RtPrepTbl(uRefs any, cmod0b any, usesJitP any, bcloRefs0 any, hasQuosP any, jitNoteP any, prep any, compactP any, bcloTbl0 any) any {
	bcloTbl := func() any { if (bcloTbl0 == nil) { return xaAirRtBcloTable() }; return bcloTbl0 }()
	index := func() any { if (prep == nil) { return xaCompTmplIndexFast(xaAirM4bTmplTexts(), xaCmodO2P(cmod0b)) }; return alAt(prep, 5) }()
	raw := xaAirM4bSelectRtRawPrep(
		uRefs,
		cmod0b,
		usesJitP,
		bcloRefs0,
		hasQuosP,
		bcloTbl,
		index,
		prep,
		compactP,
	)
	rtData := nth(0, raw)
	rtRforms := nth(1, raw)
	rtFnLblMap := nth(3, raw)
	rtKept := func() any { if alTruthy(usesJitP) { return nil }; return nth(4, raw) }()
	cliMainP := alAnd((!alTruthy(usesJitP)), func() any { return xaAirM4bMainExportP(cmod0b) })
	trampIr := func() any { if (alTruthy(compactP) && (!alTruthy(usesJitP))) { return xaAirM4bTrampolineIrMask((xaAirM4bTrampMaskFromKept(cliMainP, rtKept, uRefs, bcloRefs0) | func() any { if alTruthy(xaCmodO2P(cmod0b)) { return 8192 }; return 0 }())) }; return xaAirM4bTrampolineIrOpts(cliMainP) }()
	sst1a := xaStreamAddIr(
		trampIr,
		4194304,
		xaStreamNew(
			func() any { if alTruthy(jitNoteP) { return xaElfAirJitCodeOff() }; return xaElfCodeOff() }(),
			nil,
		),
	)
	sst1 := func() any {
		if alTruthy(usesJitP) {
			return xaStreamAddIr(xaAirM4bJitCompatIr(), 4194304, sst1a)
		} else {
			stubs := xaAirM4bNonjitStubsIr(rtKept)
			if (stubs == nil) {
				return sst1a
			} else {
				return xaStreamAddIr(stubs, 4194304, sst1a)
			}
		}
	}()
	rpr := xaAirParLowerCompileRt(
		rtRforms,
		"x86-64",
		nth(2, raw),
		func() any { if alTruthy(usesJitP) { return nil }; return bcloTbl }(),
		rtData,
		rtFnLblMap,
		nil,
		cmod0b,
		sst1,
		index,
	)
	cmod0d := nth(0, rpr)
	sst2a := nth(1, rpr)
	sst2 := func() any {
		if alTruthy(usesJitP) {
			return sst2a
		} else {
			return []any{
				alHead(sst2a),
				xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), nth(1, sst2a)),
				nth(2, sst2a),
			}
		}
	}()
	bcloRefs := func() any {
		if alTruthy(usesJitP) {
			return mapKeys(bcloTbl)
		} else if pairp(nth(5, raw)) {
			return xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromLists(nth(2, rpr), alHead(nth(5, raw))))
		} else {
			return xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromFnLists(nth(2, rpr), rtData, nil, bcloTbl))
		}
	}()
	jitSyms := func() any {
		if alTruthy(usesJitP) {
			rtData0 := xaAirM4bRtDataOptsTbl(bcloRefs, nil, bcloTbl)
			defLbls := xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nth(1, sst2)))
			return xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, xaBeX64FpxUserTable()), defLbls, nil)
		} else {
			return nil
		}
	}()
	return []any{cmod0d, sst2, bcloRefs, jitSyms, cliMainP, rtKept}
}

// Parallel worker lowering one slice of user defs to AIR-H and running H-opt -> H2L -> L-opt for M4b Stage 1.
func xaAirM4bParVhlChunk(task any) any {
	baseDid := nth(0, task)
	chunkDefs := nth(1, task)
	fnSigs := nth(2, task)
	topFn := nth(3, task)
	pureClo := nth(4, task)
	st0 := xaAirLMkSt(fnSigs, map[any]any{}, nil, baseDid)
	st0a := xaAirLStSetOpts(st0, pureClo, nil, nil, topFn)
	lr := xaAirLLowerDefsLoop(chunkDefs, st0a, nil)
	if alTruthy(xaAirErrP(lr)) {
		return lr
	} else {
		hfuncs := alHead(alTail(lr))
		chunkData := alTail(alTail(lr))
		dataKinds := xaAirH2lBuildDataKinds(chunkData, map[any]any{})
		lfuncs := xaAirParVhlList(hfuncs, dataKinds, nil, nil)
		return xaAirOk(alCons(lfuncs, chunkData))
	}
}

// M4b Stage 1: prepare user module, lower & optimize user functions to AIR-L (parallel when large), and detect JIT/bclo usage.
// !caps: (!jit !io !try)
func xaAirM4bStage1User(forms any, capsStr any, shk any, pure any, o2 any) any {
	return xaAirM4bStage1UserMt(forms, capsStr, shk, pure, o2, nil)
}

// `xa-air-m4b-stage1-user` for a multi-target object build (`mt-opts` from xa-mt-opts-mk; nil = stock ELF64).
// !caps: (!jit !io !try)
func xaAirM4bStage1UserMt(forms any, capsStr any, shk any, pure any, o2 any, mtOpts any) any {
	return xaAirM4bStage1UserMtOpts(forms, capsStr, shk, pure, o2, mtOpts, nil)
}

// Prepare lowered user AIR for multi-target callers, checking it against unprivileged rules under sandboxing or a cap grant.
// !caps: (!jit !io !try)
func xaAirM4bStage1UserMtOpts(forms any, capsStr any, shk any, pure any, o2 any, mtOpts any, preemptP any) any {
	return xaAirM4bStage1UserMtFpc(forms, capsStr, shk, pure, o2, mtOpts, preemptP, nil)
}

// `xa-air-m4b-stage1-user-mt-opts` threading an explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
func xaAirM4bStage1UserMtFpc(forms any, capsStr any, shk any, pure any, o2 any, mtOpts any, preemptP any, fpContract any) any {
	cmod00 := func() any {
		if (mtOpts == nil) {
			return xaXaoCmodFpContractMode(
				xaAirPrepCmodOpts(forms, capsStr, shk, nil, pure, o2, nil, nil, true),
				fpContract,
			)
		} else {
			return xaXaoCmodFpContractMode(
				xaAirPrepCmodCore(
					forms,
					capsStr,
					shk,
					nil,
					pure,
					o2,
					nil,
					nil,
					true,
					xaAirCliTcMode(),
					nil,
					nil,
					mtOpts,
				),
				fpContract,
			)
		}
	}()
	cmod0 := func() any { if alTruthy(preemptP) { return xaCmodWithAcrPreempt(cmod00) }; return cmod00 }()
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))))
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	sb := xaCmodSandboxP(cmod0)
	verifyP := alOr(sb, func() any { return (!(xaCmodCaps(cmod0) == nil)) })
	parP := ((sb == nil) && (verifyP == nil) && (nF0 >= 160) && (xaAirWproofModuleProposalsP(cmod0) == nil))
	resPr := func() any {
		if alTruthy(parP) {
			sr := xaAirLScanCmod(cmod0, topFn, nil)
			if alTruthy(xaAirErrP(sr)) {
				panic(alTail(sr))
			} else {
				fnSigs := nth(0, alTail(sr))
				defs := nth(1, alTail(sr))
				pureClo := xaAirLCmodPureCloP(cmod0, true)
				nDefs := xaListLen(defs)
				nworkers := 8
				qd := alDiv(nDefs, nworkers)
				rd := alMod(nDefs, nworkers)
				tasks := xaAirSplitChunksLoop(
					defs,
					0,
					nworkers,
					qd,
					rd,
					0,
					1000000,
					fnSigs,
					topFn,
					pureClo,
					nil,
					nil,
					nil,
				)
				resVec := pmapVec(xaAirM4bParVhlChunk, tasks)
				mpr := xaAirMergeLowerChunks(resVec, 0, nil, nil)
				lfuncs := alHead(mpr)
				modData := alTail(mpr)
				fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
				cmod0b := xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0))
				dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
				lmod := xaAirMkMod("module", modData, lfuncs, []any{"target-independent"})
				return []any{fnLblMap, cmod0b, dataMap, lmod}
			}
		} else {
			lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
			hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
			modData := xaAirModData(hmod)
			dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
			lmod := xaAirOptCompileHmod(nil, hmod)
			lfuncs := xaAirModFuncs(lmod)
			fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
			cmod0b := xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0))
			return []any{fnLblMap, cmod0b, dataMap, lmod}
		}
	}()
	fnLblMap := nth(0, resPr)
	cmod0b := nth(1, resPr)
	dataMap := nth(2, resPr)
	lmod0 := nth(3, resPr)
	bcloRefs0 := xaAirRtCollectBcloRefs(lmod0, cmod0b)
	usesJitP := xaAirM4bModUsesJitP(lmod0, bcloRefs0)
	lmod := func() any { if ((!alTruthy(usesJitP)) && (xaCmodSandboxP(cmod0b) == nil)) { return xaAirOptNoSb2Mod(lmod0) }; return lmod0 }()
	_verify := func() any { if alTruthy(verifyP) { return xaAirM4bVerifyUser(lmod) }; return true }()
	return []any{topFn, fnLblMap, cmod0b, dataMap, lmod, usesJitP, bcloRefs0}
}

// Abort before emission if user AIR violates the module verifier's unprivileged rules.
func xaAirM4bVerifyUser(lmod any) any {
	return xaAirM4bRequireVerified(xaAirVerifyModOpts(lmod, nil))
}

// Convert a verifier failure into a compiler diagnostic before any user code emission.
func xaAirM4bRequireVerified(res any) any {
	if alTruthy(alHead(res)) {
		return true
	} else {
		panic(xaAirDrvJoinErrs(nth(1, res), ""))
	}
}

// Collect exact x86-64 initializer runtime roots required by AIR functions `lfuncs` and module data `mod-data`.
// local
func xaAirM4bModInitRoots(lfuncs any, modData any) any {
	return xaAirRtScanModDataRoots(
		modData,
		true,
		func() any { if alTruthy(xaAirRtScanFnsImmfP(lfuncs)) { return []any{"rt_b_f64"} }; return nil }(),
	)
}

// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` using a pre-built `bclo-tbl`.
// local
func xaAirM4bRtDataForLiveTbl(bcloRefs any, jitSyms any, usesJitP any, sst any, udata any, bcloTbl any) any {
	live := func() any { if alTruthy(usesJitP) { return nil }; return xaAirM4bCollectUdataLbls(udata, xaAirM4bCollectCodeaccLbls(nth(2, sst), map[any]any{})) }()
	return xaAirM4bRtDataShakenTbl(bcloRefs, jitSyms, live, bcloTbl)
}

// Build M4b runtime `.data` shaken directly by all labels referenced by `sst` and `udata` (full layout for JIT hosts).
// local
func xaAirM4bRtDataForLive(bcloRefs any, jitSyms any, usesJitP any, sst any, udata any) any {
	return xaAirM4bRtDataForLiveTbl(bcloRefs, jitSyms, usesJitP, sst, udata, nil)
}

// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note) reusing a hoisted `bclo-tbl`.
// local
func xaAirM4bStage2RtOptsTbl(lmod any, cmod0b any, usesJitP any, bcloRefs0 any, jitNoteP any, bcloTbl any) any {
	lfuncs := func() any { if (alTruthy(usesJitP) || (lmod == nil)) { return nil }; return xaAirModFuncs(lmod) }()
	uRefs := func() any { if (lfuncs == nil) { return nil }; return xaAirRtShakeScanModFns(lfuncs, nil) }()
	qRoots := func() any { if (alTruthy(usesJitP) || (lmod == nil)) { return nil }; return xaAirM4bModInitRoots(lfuncs, xaAirModData(lmod)) }()
	return xaAirM4bStage2RtPrepTbl(
		uRefs,
		cmod0b,
		usesJitP,
		bcloRefs0,
		qRoots,
		jitNoteP,
		nil,
		true,
		bcloTbl,
	)
}

// M4b Stage 2 (`jit-note-p` reserves the AIR JIT ELF note): select full or shaken AIR runtime, emit trampolines +
// compat/stubs, compile RT functions, and collect `rt_jit_symtab`.
func xaAirM4bStage2RtOpts(lmod any, cmod0b any, usesJitP any, bcloRefs0 any, jitNoteP any) any {
	return xaAirM4bStage2RtOptsTbl(lmod, cmod0b, usesJitP, bcloRefs0, jitNoteP, nil)
}

// True iff an M4b x86-64 binary is a JIT-capable compiler host (it links the JIT runtime and exports `xa-jit-compile`),
// so it carries the `M4B_X64_JIT_V01` ELF note that `alien --jit-aln` requires.
// Get the named export's membership without rebuilding the full ordered exports list.
func xaAirM4bJitNoteP(usesJitP any, cmod any) any {
	return alAnd(
		usesJitP,
		func() any {
			return alAnd(
				xaSbHasP("xa-jit-compile", xaCmodXcmfuns(cmod)),
				func() any {
					return alAnd(
						xaStrInListP("xa-jit-compile", xaCmodXcmfunord(cmod)),
						func() any {
							return func() any {
								exports := xaCmodXcmexports(cmod)
								if (exports == nil) {
									return (xaSbGetVal("xa-jit-compile", xaCmodXcmlocals(cmod)) == nil)
								} else {
									return xaStrInListP("xa-jit-compile", exports)
								}
							}()
						},
					)
				},
			)
		},
	)
}

// M4b Stage 3: compile user AIR-L functions in parallel and append `xa_init_program`.
func xaAirM4bStage3Compile(lfuncs any, fnLblMap any, dataMap any, cmod0d any, topFn any, sst2 any) any {
	fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0d), nil, nil)
	fpr := xaAirParCompileFns(alHead(fSp), nil, fnLblMap, dataMap, cmod0d, nil, sst2)
	cmod1 := xaCmodUpd(alHead(fpr), _code, nil)
	sst3 := alTail(fpr)
	tpr := xaAirCompileTopIrs(alTail(fSp), fnLblMap, dataMap, cmod1, nil, nil)
	ipr := xaAirM4bCompileInitProgram(alHead(tpr), topFn, sst3)
	modf := alHead(ipr)
	sstf := xaAirStreamIrs(alTail(tpr), alTail(ipr))
	return alCons(modf, sstf)
}

// Compile forms into a full-featured M4b x86-64 ELF64 binary backed completely by the AIR-compiled runtime, honoring
// `--profile` (per-function fids; the sequential path also disables inlining), `--check-contracts`, and `--trace`.
// It first tries the overlapped pipeline (`xa-air-m4b-overlap-elf`). If that raises anything, the canonical sequential
// pipeline runs instead, outside the trap, so every error (and which error wins) is exactly the canonical one.
// !caps: (!jit !io !try)
func xaCompileAirM4bElfFullProf(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any) any {
	hd := xaAirPrepCmodHead(
		forms,
		capsStr,
		shk,
		prof,
		pure,
		o2,
		contracts,
		traceFn,
		true,
		xaAirCliTcMode(),
		nil,
		nil,
		nil,
	)
	return xaAirM4bElfFromPrep(alAt(hd, 0), alAt(hd, 1), o2, prof)
}

// Verified builds materialize a whole user module and never retry with the unchecked fused pipeline.
// !caps: (!jit !io !try)
func xaAirM4bElfFromPrep(mod1c any, mres0 any, o2 any, prof any) any {
	mod := xaXaoCmodFpContract(mod1c)
	if alTruthy(xaCliVerifyIrP()) {
		return xaAirM4bVerifiedCmodElf(xaAirPrepCmodCanonTail(mod, mres0, o2), prof)
	} else {
		r := xaTry(
			func() any {
				return xaAirM4bOverlapElf(mod, mres0, o2, prof)
			},
		)
		if alEqual(alAt(r, 0), alSym("ok")) {
			return alAt(r, 1)
		} else {
			return xaCompileAirM4bCmodElf(xaAirPrepCmodCanonTail(mod, mres0, o2), prof)
		}
	}
}

// Checked twin of `xa-compile-air-m4b-cmod-elf-chk`: the same `-O2` or `-O1` plan and optimization decisions, then one
// sequential finish that verifies the optimized user AIR and every function's backend IR before emission.
// !caps: (!jit !try)
func xaAirM4bVerifiedCmodElf(cmod any, prof any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	o2 := xaCmodO2P(cmod)
	noInl := xaAirM4bNoInlineP(cmod, prof)
	canOpt := ((!alTruthy(xaCmodSandboxP(cmod))) && (noInl == nil))
	inlineP := alAnd(o2, func() any { return canOpt })
	o1OptP := alAnd(
		(!alTruthy(o2)),
		func() any {
			return alAnd(
				canOpt,
				func() any {
					return ((alWrap((xaListLen(xaCmodXcmfunord(cmod)) + xaListLen(xaCmodXcmtops(cmod)))) <= 4096) &&
						(!alTruthy(xaAirM4bPreJitP(cmod))))
				},
			)
		},
	)
	plan := func() any {
		if alTruthy(inlineP) {
			return xaAirM4bInlinePlan(cmod)
		} else if alTruthy(o1OptP) {
			return xaAirM4bO1InlinePlan(cmod)
		} else {
			return map[any]any{}
		}
	}()
	if (alTruthy(inlineP) && (alLen(plan) > 0)) {
		pk := xaAirM4bO2InlinePick(cmod, plan, topFn)
		return xaAirM4bFinishHmodIr(
			nth(0, pk),
			topFn,
			nil,
			nil,
			true,
			xaAirMkMod("module", nth(2, pk), nth(1, pk), []any{"target-independent"}),
			true,
		)
	} else if (alTruthy(o1OptP) && ((alLen(plan) > 0) || alTruthy(xaAirM4bO1HasRmvP(cmod)))) {
		pk := xaAirM4bO1OptPick(cmod, plan, topFn)
		return xaAirM4bFinishHmodIr(
			nth(0, pk),
			topFn,
			nil,
			nil,
			true,
			xaAirMkMod("module", nth(2, pk), nth(1, pk), []any{"target-independent"}),
			true,
		)
	} else {
		lr := xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
		hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
		return xaAirM4bFinishHmodIr(cmod, topFn, prof, inlineP, noInl, hmod, true)
	}
}

// Overlapped back half of `xa-compile-air-m4b-elf-full-prof`: the pure validating type check (the `-O2` declared-type
// precheck when it applies, else the final pass's generic checker) is deferred into the parallel codegen wave as one
// more task. Every path runs a pending check before returning, and deferring changes no module, so a returned ELF is
// byte-identical to the canonical one; on any raise the caller falls back to the canonical pipeline.
// !caps: (!jit !try)
func xaAirM4bOverlapElf(mod1c any, mres0 any, o2 any, prof any) any {
	chk0 := func() any { if (alTruthy(o2) && alTruthy(xaO2PrecheckAppliesP(mod1c))) { return []any{alSym("o2pre"), mod1c, mres0} }; return nil }()
	tl := xaAirPrepCmodTail(mod1c, mres0, o2, (!(chk0 == nil)), (chk0 == nil))
	chk := func() any { if (chk0 == nil) { return alTail(tl) }; return chk0 }()
	return xaCompileAirM4bCmodElfChk(alHead(tl), prof, chk)
}

// Test whether a lowercased symbol name is one of the four JIT/sandbox builtins requiring the full runtime.
func xaAirM4bJitBiNameP(nm any) any {
	return (alEqual(nm, "xa-jit-call") ||
		alEqual(nm, "xa-jit-sandbox") ||
		alEqual(nm, "xa-jit-sandbox-stats") ||
		alEqual(nm, "xa-jit-sandbox-isolated"))
}

// Check whether any symbol inside an S-expression binder/pattern tree matches a JIT builtin name.
func xaAirM4bSexpHasJitBiP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			if alTruthy(xaAirM4bJitBiNameP(alStr(x))) {
				return true
			} else {
				return xaAirM4bSexpHasJitBiP(rem)
			}
		} else if pairp(x) {
			return xaAirM4bSexpHasJitBiP(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaAirM4bSexpHasJitBiP(rem)
		}
	}
}

// Push each element of a proper or dotted expression list onto the scan worklist `stk`.
func xaAirM4bPushElems(xs any, stk any) any {
	if pairp(xs) {
		return xaAirM4bPushElems(alTail(xs), alCons(alHead(xs), stk))
	} else {
		return stk
	}
}

// Check whether any binder LHS in a `let`/`let*`/`par-let` binding list shadows a JIT builtin name, pushing RHS expressions onto `stk`.
func xaAirM4bScanLetBnds(bnds any, stk any) any {
	if (pairp(bnds) == nil) {
		return alCons(nil, stk)
	} else if pairp(alHead(bnds)) {
		b := alHead(bnds)
		if alTruthy(xaAirM4bSexpHasJitBiP([]any{alHead(b)})) {
			return alCons(true, nil)
		} else {
			return xaAirM4bScanLetBnds(alTail(bnds), xaAirM4bPushElems(alTail(b), stk))
		}
	} else {
		return xaAirM4bScanLetBnds(alTail(bnds), stk)
	}
}

// Check whether any `match` arm pattern shadows a JIT builtin name, pushing arm body expressions onto `stk`.
func xaAirM4bScanMatchArms(arms any, stk any) any {
	if (pairp(arms) == nil) {
		return alCons(nil, stk)
	} else if pairp(alHead(arms)) {
		arm := alHead(arms)
		if alTruthy(xaAirM4bSexpHasJitBiP([]any{alHead(arm)})) {
			return alCons(true, nil)
		} else {
			return xaAirM4bScanMatchArms(alTail(arms), xaAirM4bPushElems(alTail(arm), stk))
		}
	} else {
		return xaAirM4bScanMatchArms(alTail(arms), stk)
	}
}

// Push test and body expressions of every `cond` clause onto `stk` without treating clauses as call forms.
func xaAirM4bPushCondCls(cls any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else if pairp(alHead(cls)) {
		return xaAirM4bPushCondCls(alTail(cls), xaAirM4bPushElems(alHead(cls), stk))
	} else {
		return xaAirM4bPushCondCls(alTail(cls), stk)
	}
}

// Push body expressions of every `case` clause onto `stk`, skipping quoted datum key heads.
func xaAirM4bPushCaseCls(cls any, stk any) any {
	if (pairp(cls) == nil) {
		return stk
	} else if pairp(alHead(cls)) {
		return xaAirM4bPushCaseCls(alTail(cls), xaAirM4bPushElems(alTail(alHead(cls)), stk))
	} else {
		return xaAirM4bPushCaseCls(alTail(cls), stk)
	}
}

// Scan an unquoted expression worklist for unshadowed `(xa-jit-call ...)` / `(xa-jit-sandbox* ...)` calls.
func xaAirM4bExprJitScan(stk any, found any) any {
	if (stk == nil) {
		return found
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaAirM4bExprJitScan(rem, found)
		} else {
			hd := alHead(x)
			tl := alTail(x)
			if (!symbolp(hd)) {
				return xaAirM4bExprJitScan(alCons(hd, xaAirM4bPushElems(tl, rem)), found)
			} else if alEq(hd, alSym("quote")) {
				return xaAirM4bExprJitScan(rem, found)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) && pairp(tl)) {
				br := xaAirM4bScanLetBnds(alHead(tl), xaAirM4bPushElems(alTail(tl), rem))
				if alTruthy(alHead(br)) {
					return nil
				} else {
					return xaAirM4bExprJitScan(alTail(br), found)
				}
			} else if ((alEq(hd, alSym("lambda")) || alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
				pairp(tl)) {
				if alTruthy(xaAirM4bSexpHasJitBiP([]any{alHead(tl)})) {
					return nil
				} else {
					return xaAirM4bExprJitScan(xaAirM4bPushElems(alTail(tl), rem), found)
				}
			} else if (alEq(hd, alSym("match")) && pairp(tl)) {
				mr := xaAirM4bScanMatchArms(alTail(tl), alCons(alHead(tl), rem))
				if alTruthy(alHead(mr)) {
					return nil
				} else {
					return xaAirM4bExprJitScan(alTail(mr), found)
				}
			} else if alEq(hd, alSym("cond")) {
				return xaAirM4bExprJitScan(xaAirM4bPushCondCls(tl, rem), found)
			} else if (alEq(hd, alSym("case")) && pairp(tl)) {
				return xaAirM4bExprJitScan(xaAirM4bPushCaseCls(alTail(tl), alCons(alHead(tl), rem)), found)
			} else {
				hn := alStr(hd)
				if alEqual(hn, "__xa_vec_lit") {
					return xaAirM4bExprJitScan(rem, found)
				} else if ((!(alEqual(hn, "xa-jit-call"))) && alTruthy(xaAirM4bJitBiNameP(hn))) {
					return xaAirM4bExprJitScan(xaAirM4bPushElems(tl, rem), true)
				} else {
					return xaAirM4bExprJitScan(xaAirM4bPushElems(tl, rem), found)
				}
			}
		}
	}
}

// Scan reachable module functions for any unshadowed call to a JIT builtin so full RT linking can overlap user codegen.
func xaAirM4bDefunsJitCallP(names any, funs any) any {
	if (names == nil) {
		return nil
	} else {
		frec := alTail(xaSbGet(alHead(names), funs))
		pnames := xaParamNamesList(nth(2, frec), nil)
		if ((!alTruthy(xaAirM4bSexpHasJitBiP(pnames))) && alTruthy(xaAirM4bExprJitScan(nth(3, frec), nil))) {
			return true
		} else {
			return xaAirM4bDefunsJitCallP(alTail(names), funs)
		}
	}
}

// Conservative zero-false-positive pre-JIT check on `cmod0`: true if a JIT host entrypoint is defined or an unshadowed JIT builtin call exists.
func xaAirM4bPreJitP(cmod0 any) any {
	funs0 := xaCmodXcmfuns(cmod0)
	if ((!(xaSbGet("xa-jit-compile", funs0) == nil)) ||
		(!(xaSbGet("xa-jit-compile-sandbox", funs0) == nil)) ||
		(!(xaSbGet("xa_jit_compile", funs0) == nil)) ||
		(!(xaSbGet("xa_jit_compile_sandbox", funs0) == nil))) {
		return true
	} else if ((!(xaSbGet("xa-jit-call", funs0) == nil)) ||
		(!(xaSbGet("xa-jit-sandbox", funs0) == nil)) ||
		(!(xaSbGet("xa-jit-sandbox-stats", funs0) == nil)) ||
		(!(xaSbGet("xa-jit-sandbox-isolated", funs0) == nil))) {
		return nil
	} else if alTruthy(xaAirM4bExprJitScan(xaCmodXcmtops(cmod0), nil)) {
		return true
	} else {
		return xaAirM4bDefunsJitCallP(xaCmodXcmfunord(cmod0), funs0)
	}
}

// Check whether an AIR operand list contains an `imm-sym` (including nested `blk-ref`/`sw-arm` args) referencing any
// JIT/sandbox runtime routine, closure, or AIR-H sandbox builtin name.
func xaAirM4bOpsJitP(ops any) any {
	if (ops == nil) {
		return nil
	} else {
		o := alHead(ops)
		tg := func() any { if pairp(o) { return alHead(o) }; return nil }()
		if (alEq(tg, alSym("imm-sym")) &&
			alTruthy(func() any {
				s := alStr(nth(1, o))
				return alOr(
					xaAirM4bFullRuntimeRefP(s),
					func() any {
						return (alEqual(s, "xa-jit-sandbox") ||
							alEqual(s, "xa-jit-sandbox-stats") ||
							alEqual(s, "xa-jit-sandbox-isolated"))
					},
				)
			}())) {
			return true
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirM4bOpsJitP(xaAppendFast(nth(2, o), alTail(ops)))
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirM4bOpsJitP(alCons(nth(2, o), alTail(ops)))
		} else {
			return xaAirM4bOpsJitP(alTail(ops))
		}
	}
}

// Check whether any instruction in a block instruction vector references a JIT runtime symbol.
func xaAirM4bInstsJitP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirM4bOpsJitP(xaAirInstArgs(alAt(insts, i)))) {
		return true
	} else {
		return xaAirM4bInstsJitP(insts, alWrap((i + 1)), n)
	}
}

// Check whether any block of a lowered AIR function references a JIT runtime symbol.
func xaAirM4bBlksJitP(blks any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		b := alAt(blks, i)
		ins := xaAirBlkInsts(b)
		if (alTruthy(xaAirM4bInstsJitP(ins, 0, alLen(ins))) ||
			alTruthy(xaAirM4bOpsJitP(xaAirTermArgs(xaAirBlkTerm(b))))) {
			return true
		} else {
			return xaAirM4bBlksJitP(blks, alWrap((i + 1)), n)
		}
	}
}

// Exact JIT-requirement check over already-lowered AIR-H functions (exits on first JIT reference).
func xaAirM4bHfuncsJitP(fns any) any {
	if (fns == nil) {
		return nil
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		if (alTruthy(xaAirRtJitFnNameP(xaAirFnName(fn))) ||
			alTruthy(xaAirM4bBlksJitP(blks, 0, alLen(blks)))) {
			return true
		} else {
			return xaAirM4bHfuncsJitP(alTail(fns))
		}
	}
}

// Parallel fused worker compiling a slice of already-lowered AIR-H functions (H-opt -> H2L -> L-opt -> BE -> stream).
// Supports `hoist-bclo = 'raw` (avoids cloning the 521-entry bclo HAMT across workers) and optional 7th `wopts` flag
// `want-meta` returning `(nm fn-params b0-params)` for post-wave `hrel` validation.
func xaAirM4bParFusedHfuncChunk(task any) any {
	baseId := nth(0, task)
	chunkHfuncs := nth(1, task)
	cmodw := nth(2, task)
	dataKinds := nth(3, task)
	flmIn := nth(4, task)
	fnLblMap := func() any { if ((!(flmIn == nil)) && alHas(flmIn, alSym("xa-fpx-preconditions"))) { return flmIn }; return xaBeX64FpxLabelMap(flmIn) }()
	dataMap := nth(5, task)
	topFn := nth(6, task)
	wopts := nth(7, task)
	initJitP := nth(0, wopts)
	prof := nth(1, wopts)
	wt2 := alTail(alTail(wopts))
	hoistBclo := func() any { if pairp(wt2) { return alHead(wt2) }; return nil }()
	hoistTgt := func() any { if (pairp(wt2) && pairp(alTail(wt2))) { return alHead(alTail(wt2)) }; return nil }()
	kdCtx := func() any { if (pairp(wt2) && pairp(alTail(wt2)) && pairp(alTail(alTail(wt2)))) { return alHead(alTail(alTail(wt2))) }; return nil }()
	wt5 := func() any { if (pairp(wt2) && pairp(alTail(wt2)) && pairp(alTail(alTail(wt2)))) { return alTail(alTail(alTail(wt2))) }; return nil }()
	ptwFacts := func() any { if pairp(wt5) { return alHead(wt5) }; return nil }()
	wantMeta := alAnd(
		pairp(wt5),
		func() any {
			return alAnd(pairp(alTail(wt5)), func() any { return alHead(alTail(wt5)) })
		},
	)
	m0 := xaCmodUpd(
		cmodw,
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
		xaDwsDbgWorker(xaCmodXcmdbg(cmodw), baseId),
	)
	bcloTbl := func() any {
		if alTruthy(initJitP) {
			return map[any]any{}
		} else if (!(hoistBclo == nil)) {
			return hoistBclo
		} else {
			return xaAirRtBcloTable()
		}
	}()
	target := func() any { if (hoistTgt == nil) { return xaAirRaTargetX64() }; return hoistTgt }()
	pctx := func() any { if (prof == nil) { return nil }; return alCons(xaCmodXcmfuns(m0), topFn) }()
	res := xaAirM4bParFusedChunkLoopMeta(
		chunkHfuncs,
		dataKinds,
		fnLblMap,
		dataMap,
		bcloTbl,
		m0,
		xaStreamNew(0, nil),
		nil,
		target,
		initJitP,
		map[any]any{},
		nil,
		map[any]any{},
		nil,
		pctx,
		kdCtx,
		ptwFacts,
		wantMeta,
	)
	mf := nth(0, res)
	csst := nth(1, res)
	sdefs := nth(2, res)
	jit0 := nth(3, res)
	bseen0 := nth(4, res)
	bacc0 := nth(5, res)
	rtRefs := nth(6, res)
	hmeta := nth(7, res)
	mfd := xaCmodXcmdata(mf)
	mfq := xaCmodXcmquos(mf)
	b2 := func() any { if (alTruthy(jit0) || (mfd == nil)) { return alCons(bseen0, bacc0) }; return xaAirM4bScanSexpBclos(mfd, bcloTbl, bseen0, bacc0) }()
	b3 := func() any { if (alTruthy(jit0) || (mfq == nil)) { return b2 }; return xaAirM4bScanSexpBclos(mfq, bcloTbl, alHead(b2), alTail(b2)) }()
	bclos := func() any { if alTruthy(jit0) { return nil }; return reverse(alTail(b3)) }()
	jitF := alOr(jit0, func() any { return xaAirM4bAnyFullRuntimeRefP(bclos) })
	cpos0 := alHead(csst)
	cpad := func() any { if alTruthy(xaCmodO2P(mf)) { return xaAlign32Pad(cpos0) }; return 0 }()
	cpos := alWrap((cpos0 + cpad))
	cacc := xaPushNops(cpad, nth(2, csst))
	packed := xaParPackCacc(cacc, 0, nil, nil)
	pchunk := []any{
		cpos,
		nth(0, packed),
		nth(1, packed),
		nth(2, packed),
		sdefs,
		xaCmodXcmcold(mf),
		xaCmodXcmsymord(mf),
		xaCmodXcmstrord(mf),
		xaCmodXcmbigord(mf),
		mfq,
		mfd,
		xaCmodXcmdbg(mf),
	}
	if alTruthy(wantMeta) {
		return []any{
			pchunk,
			jitF,
			bclos,
			func() any { if alTruthy(jitF) { return nil }; return rtRefs }(),
			hmeta,
		}
	} else {
		return []any{pchunk, jitF, bclos, func() any { if alTruthy(jitF) { return nil }; return rtRefs }()}
	}
}

// Single-worker full-JIT RT compiler running inside the unified `pmap-vec` wave: loads raw RT forms, pre-interns
// RT data, parses the template table, links all routines (with live fallback), packs bytes, and builds JIT sym candidates.
func xaCompRtParFullWorker(task any) any {
	baseId := nth(0, task)
	mod1b := nth(1, task)
	rtFast := xaCompRtFullFast()
	rtData := nth(0, rtFast)
	rtRforms := nth(1, rtFast)
	rtFnLblMap := nth(3, rtFast)
	m0a := xaCmodUpd(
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
	m0 := xaAirPreinternDataLoop(rtData, m0a)
	tmpl := xaCompTmplIndex(xaAirM4bTmplTexts())
	starts := xaCompRtTmplStarts(rtRforms, tmpl, m0, nil)
	res := func() any {
		if (!(starts == nil)) {
			return xaCompRtTmplChunkLoop(starts, xaCmodXcmid(m0), m0, 0, nil, nil, nil, nil, tmpl)
		} else {
			fullForms := xaAirRtFullMergedForms()
			sigs := xaAirRtScanModSigs(fullForms, xaAirRtDefaultSigs())
			fullLblMap := xaAirRtAddTrampLbls(xaAirRtHdrLblLoop(fullForms, map[any]any{}))
			rtDm := xaBeX64BuildDataMapLoop(rtData, map[any]any{})
			target := xaAirRaTargetX64()
			return xaAirParRtLowerCompileLoop(
				rtRforms,
				"x86-64",
				sigs,
				nil,
				fullLblMap,
				rtDm,
				m0,
				xaStreamNew(0, nil),
				nil,
				target,
				nil,
				tmpl,
			)
		}
	}()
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
		xaAirRtJitSymsX64(rtFnLblMap, xaBeX64FpxUserTable()),
	}
}

// Unified single-wave worker dispatching user def chunks, user AIR-H chunks, the full RT worker, and a deferred
// frontend type check (`tychk`, see `xa-air-run-deferred-chk`) in one `pmap-vec`.
func xaAirM4bUnifiedWorker(task any) any {
	tag := alHead(task)
	if alEq(tag, alSym("tychk")) {
		return xaAirRunDeferredChk(alTail(task))
	} else if alEq(tag, alSym("rt-full")) {
		return xaCompRtParFullWorker(alTail(task))
	} else if alEq(tag, alSym("rt")) {
		return xaCompRtParTmplChunk(alTail(task))
	} else if alEq(tag, alSym("hfn")) {
		return alHead(xaAirM4bParFusedHfuncChunk(alTail(task)))
	} else {
		return alHead(xaAirM4bParFusedChunk(alTail(task)))
	}
}

// Pack LPT def chunks into a list of `xa-air-m4b-par-fused-chunk` tasks (tagged with `tag` when non-nil).
func xaAirM4bMkDefTasks(chunks any, k any, id0 any, cmodw any, fnSigs any, fnLblMap0 any, topFn any, wopts any, tag any, acc any) any {
	if (chunks == nil) {
		return reverse(acc)
	} else {
		raw := []any{
			k,
			(id0 + ((k + 1) * 10000000)),
			((k + 1) * 1000000),
			alHead(chunks),
			cmodw,
			fnSigs,
			fnLblMap0,
			topFn,
			wopts,
		}
		item := func() any { if (tag == nil) { return raw }; return alCons(tag, raw) }()
		return xaAirM4bMkDefTasks(
			alTail(chunks),
			alWrap((k + 1)),
			id0,
			cmodw,
			fnSigs,
			fnLblMap0,
			topFn,
			wopts,
			tag,
			alCons(item, acc),
		)
	}
}

// Pack LPT AIR-H function chunks into a list of `xa-air-m4b-par-fused-hfunc-chunk` tasks (tagged with `tag` when non-nil).
func xaAirM4bMkHfnTasks(chunks any, k any, id0 any, cmodw any, dataKinds any, fnLblMap any, dataMap any, topFn any, wopts any, tag any, acc any) any {
	if (chunks == nil) {
		return reverse(acc)
	} else {
		raw := []any{
			(id0 + ((k + 1) * 10000000)),
			alHead(chunks),
			cmodw,
			dataKinds,
			fnLblMap,
			dataMap,
			topFn,
			wopts,
		}
		item := func() any { if (tag == nil) { return raw }; return alCons(tag, raw) }()
		return xaAirM4bMkHfnTasks(
			alTail(chunks),
			alWrap((k + 1)),
			id0,
			cmodw,
			dataKinds,
			fnLblMap,
			dataMap,
			topFn,
			wopts,
			tag,
			alCons(item, acc),
		)
	}
}

// `pmap-vec` worker for a non-JIT fused wave: dispatches deferred type check (`tychk`), runtime prep (`rtprep`),
// `bclo-tbl` construction (`bclotbl`), `ipa-hrel`/`kd-seeds`, order-preserving small-module buckets, and fused chunks.
func xaAirM4bChkWaveWorker(task any) any {
	tag := alHead(task)
	if alEq(tag, alSym("tychk")) {
		return xaAirRunDeferredChk(alTail(task))
	} else if alEq(tag, alSym("rtprep")) {
		return xaAirM4bRtPrep(alTail(task))
	} else if alEq(tag, alSym("bclotbl")) {
		return xaAirRtBcloTable()
	} else if alEq(tag, alSym("hrel")) {
		return xaAirIpaHrelMod(alHead(alTail(task)), alTail(alTail(task)))
	} else if alEq(tag, alSym("kdseeds")) {
		return xaAirOptKdCollectSeeds(alHead(alTail(task)), alTail(alTail(task)))
	} else if alEq(tag, alSym("kdscan")) {
		return xaAirM4bKdScanOnly(alHead(alTail(task)), alTail(alTail(task)))
	} else if alEq(tag, alSym("h2l")) {
		return xaAirM4bParH2lBucket(alTail(task))
	} else if alEq(tag, alSym("hl1")) {
		return xaAirM4bParHl1Bucket(alTail(task))
	} else if alEq(tag, alSym("lpre")) {
		return xaAirM4bParLpreBucket(alTail(task))
	} else if alEq(tag, alSym("lpost")) {
		return xaAirM4bParLpostBucket(alTail(task))
	} else if alEq(tag, alSym("r2post")) {
		return xaAirM4bParR2postBucket(alTail(task))
	} else if alEq(tag, alSym("hfn")) {
		return xaAirM4bParFusedHfuncChunk(alTail(task))
	} else {
		return xaAirM4bParFusedChunk(alTail(task))
	}
}

// Runtime work a shaken static M4b compile needs from no user runtime reference, run as one more task of the fused user
// wave (a worker that finished its chunks takes it while the slowest chunk finishes) instead of on the critical path
// after the wave: the trampoline stream at the static code offset, the parsed non-PAL portable data records with their
// builtin closures, the builtin closures of a module's data and quotes and of AIR data, the template index and the
// template reachability closure of the roots every static ELF keeps (nil without complete templates). Transferring
// them back costs the main thread far less than building them. `task` is (cmodp-or-nil ir-data-or-nil cli-main-p o2-p).
// Returns #(trampoline-sst data-items cmod-bclos data-bclos visited index cli-main-p compact-p).
func xaAirM4bRtPrep(task any) any {
	return xaAirM4bRtPrepIndex(task, xaCompTmplIndex(xaAirM4bTmplTexts()))
}

// `xa-air-m4b-rt-prep` over a given template index (the template generator checks freshly built tables with it).
func xaAirM4bRtPrepIndex(task any, index any) any {
	cmodp := nth(0, task)
	md := nth(1, task)
	cliMainP := nth(2, task)
	bcloTbl := xaAirRtBcloTable()
	pal := xaAirRtPalData()
	compactP := true
	prepAlts := alCons(alCons("rt_sb_unlock_locks", "rt_sb_unlock_locks_nopar"), xaAirRtStandaloneJitAlts())
	li := xaAirM4bTmplStandaloneLinkInfoAlts(index, prepAlts)
	return []any{
		xaStreamAddIr(xaAirM4bTrampolineIrOpts(cliMainP), 4194304, xaStreamNew(xaElfCodeOff(), nil)),
		xaAirRtStaticDataItems(xaAirRtFullDataFormsPal(pal), xaAirM4bStaticPalLabels(pal), bcloTbl, nil),
		func() any { if (cmodp == nil) { return nil }; return xaAirRtCollectBcloRefs(nil, cmodp) }(),
		func() any { if (md == nil) { return nil }; return reverse(alTail(xaAirRtScanSexpBclos(md, bcloTbl, map[any]any{}, nil))) }(),
		func() any {
			if (li == nil) {
				return nil
			} else {
				return xaAirM4bTmplReach(
					xaAirM4bTmplErrRoots(alHead(li), xaRevPrepend(xaAirRtShakeCoreRoots(), xaAirM4bStaticRtRoots())),
					map[any]any{},
					nth(2, li),
					alHead(alTail(li)),
					bcloTbl,
					index,
				)
			}
		}(),
		index,
		cliMainP,
		compactP,
	}
}

// The PAL-only data labels a static x86-64 ELF drops unconditionally (keeping `rt_d_ffi_*` gated by `rt_ffi_trap_msg`).
func xaAirM4bStaticPalLabels(pal any) any {
	if alTruthy(xaAirRtStaticTargetP("x86-64")) {
		return xaAirRtPalNonffiLabelSet(pal, map[any]any{})
	} else {
		return map[any]any{}
	}
}

// Collect `v[i..k)` into a fresh vector, walking `k` down (used to drop the deferred-check slot from wave results).
func xaAirVecFromLoop(v any, i any, k any, acc any) any {
	if (k <= i) {
		return xaAirListToVec(acc)
	} else {
		return xaAirVecFromLoop(v, i, alWrap((k - 1)), alCons(alAt(v, alWrap((k - 1))), acc))
	}
}

// Scan a `cmod`'s data and quote lists for builtin-closure references using a pre-built `bclo-tbl`.
// local
func xaAirM4bCmodBclosTbl(cmod any, bcloTbl any) any {
	d := xaCmodXcmdata(cmod)
	q := xaCmodXcmquos(cmod)
	if ((d == nil) && (q == nil)) {
		return nil
	} else {
		r0 := func() any { if (d == nil) { return alCons(map[any]any{}, nil) }; return xaAirRtScanSexpBclos(d, bcloTbl, map[any]any{}, nil) }()
		r1 := func() any { if (q == nil) { return r0 }; return xaAirRtScanSexpBclos(q, bcloTbl, alHead(r0), alTail(r0)) }()
		return reverse(alTail(r1))
	}
}

// Results of a fused wave `tasks` (`hfn` or `def` chunk tasks) plus optional runtime preparation task `prep`
// and deferred type check `chk`. Places `tychk` (and `rtprep` when present) at the head of the task vector so
// long validation runs overlap from t=0 instead of forming a wave-end straggler. Returns (chunk-results . preparation).
func xaAirM4bPmapFused(tasks any, tag any, chk any, prep any) any {
	n := alLen(tasks)
	if ((prep == nil) && (chk == nil)) {
		return alCons(pmapVec(
			func() any { if alEq(tag, alSym("hfn")) { return xaAirM4bParFusedHfuncChunk }; return xaAirM4bParFusedChunk }(),
			tasks,
		), nil)
	} else if (prep == nil) {
		tlist := alCons(alCons(alSym("tychk"), chk), xaAirM4bTagTasksLoop(tasks, tag, alWrap((n - 1)), nil))
		rv := pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist))
		return alCons(xaAirVecFromLoop(rv, 1, alWrap((n + 1)), nil), nil)
	} else if (chk == nil) {
		tlist := alCons(alCons(alSym("rtprep"), prep), xaAirM4bTagTasksLoop(tasks, tag, alWrap((n - 1)), nil))
		rv := pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist))
		return alCons(xaAirVecFromLoop(rv, 1, alWrap((n + 1)), nil), alAt(rv, 0))
	} else {
		tlist := alCons(alCons(alSym("tychk"), chk), alCons(alCons(alSym("rtprep"), prep), xaAirM4bTagTasksLoop(tasks, tag, alWrap((n - 1)), nil)))
		rv := pmapVec(xaAirM4bChkWaveWorker, xaAirListToVec(tlist))
		return alCons(xaAirVecFromLoop(rv, 2, alWrap((n + 2)), nil), alAt(rv, 1))
	}
}

// Tag every task of `tasks[0..i]` with `tag`, preserving order.
func xaAirM4bTagTasksLoop(tasks any, tag any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaAirM4bTagTasksLoop(tasks, tag, alWrap((i - 1)), alCons(alCons(tag, alAt(tasks, i)), acc))
	}
}

// Execute User chunks, optional Top chunk, and the single full RT worker in ONE `pmap-vec` wave for full-JIT builds,
// hiding all RT loading, template indexing, and linking completely behind user codegen, then emit the deterministic ELF64.
// A pending deferred type check `chk` runs at task index 0 so it never becomes a tail straggler after user chunks.
func xaAirM4bFinishUnifiedJit(cmodp any, topFn any, userTasks any, topTask any, kUser any, idBase any, chk any) any {
	hasTop := (!(topTask == nil))
	rtOff := func() any { if alTruthy(hasTop) { return alWrap((kUser + 1)) }; return kUser }()
	cmodwRt := xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp))
	idRt := (idBase + ((rtOff + 3) * 10000000))
	rtTask := alCons(alSym("rt-full"), []any{idRt, cmodwRt})
	tailTasks := func() any { if alTruthy(hasTop) { return []any{topTask, rtTask} }; return []any{rtTask} }()
	allList := xaAppendFast(userTasks, tailTasks)
	resVec := func() any {
		if (chk == nil) {
			return pmapVec(xaAirM4bUnifiedWorker, xaAirListToVec(allList))
		} else {
			rv := pmapVec(xaAirM4bUnifiedWorker, xaAirListToVec(alCons(alCons(alSym("tychk"), chk), allList)))
			return xaAirVecFromLoop(rv, 1, alLen(rv), nil)
		}
	}()
	jitNoteP := xaAirM4bJitNoteP(true, cmodp)
	sst0 := xaStreamNew(
		func() any { if alTruthy(jitNoteP) { return xaElfAirJitCodeOff() }; return xaElfCodeOff() }(),
		nil,
	)
	sst1a := xaStreamAddIr(xaAirM4bTrampolineIr(), 4194304, sst0)
	sst1 := xaStreamAddIr(xaAirM4bJitCompatIr(), 4194304, sst1a)
	rpos0 := alHead(sst1)
	rpad0 := xaAlign32Pad(rpos0)
	rpr := xaParMergeChunksRange(
		resVec,
		rtOff,
		alWrap((rtOff + 1)),
		cmodp,
		4194304,
		alWrap((rpos0 + rpad0)),
		nth(1, sst1),
		xaPushNops(rpad0, nth(2, sst1)),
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
	cmod0d := alHead(rpr)
	sst2 := alTail(rpr)
	rtJitCands := nth(11, alAt(resVec, rtOff))
	bcloRefs := mapKeys(xaAirRtBcloTable())
	rtData0 := xaAirM4bRtDataOpts(bcloRefs, nil)
	defLbls := xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nth(1, sst2)))
	jitSyms := xaAirRtFilterDefinedSyms(rtJitCands, defLbls, nil)
	upos0 := alHead(sst2)
	upad0 := xaAlign32Pad(upos0)
	fpr := xaParMergeChunksRange(
		resVec,
		0,
		kUser,
		cmod0d,
		4194304,
		alWrap((upos0 + upad0)),
		nth(1, sst2),
		xaPushNops(upad0, nth(2, sst2)),
		xaCmodXcmcold(cmod0d),
		xaCmodXcmsyms(cmod0d),
		xaCmodXcmsymord(cmod0d),
		xaCmodXcmstrs(cmod0d),
		xaCmodXcmstrord(cmod0d),
		xaCmodXcmbigs(cmod0d),
		xaCmodXcmbigord(cmod0d),
		xaCmodXcmquos(cmod0d),
		xaCmodXcmdata(cmod0d),
		true,
	)
	topCres := func() any { if alTruthy(hasTop) { return alAt(resVec, kUser) }; return nil }()
	cmod1a := xaCmodUpd(alHead(fpr), _code, nil)
	cmod1b := func() any { if (topCres == nil) { return cmod1a }; return xaAirMergeChunkCmod(topCres, cmod1a) }()
	cmod1 := xaCmodUpd(cmod1b, _id, (idBase + ((rtOff + 5) * 10000000)))
	sst3 := alTail(fpr)
	iq := xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3)
	ipr := alHead(iq)
	modf := alHead(ipr)
	sstf0 := alTail(ipr)
	sstf := func() any { if (topCres == nil) { return sstf0 }; return xaAirAppendChunkCode(topCres, 4194304, sstf0) }()
	rtdata := xaAirM4bRtDataOpts(bcloRefs, jitSyms)
	udata := xaAirM4bUserDataQs(modf, alTail(iq))
	return xaDwarfFinishElf(
		modf,
		sstf,
		rtdata,
		udata,
		func() any { if alTruthy(jitNoteP) { return alCat("M4B_X64_", "JIT_V01") }; return nil }(),
	)
}

// Compile already-lowered AIR-H functions in a parallel fused pipeline (LPT chunks + single-wave RT overlap when JIT),
// overlapping `bclo-tbl`, deferred `chk`, and (at `-O2`) `ipa-hrel` behind user codegen with exact hit recompilation.
func xaAirM4bFinishHmodPar(cmod0 any, topFn any, prof any, hfuncs any, modData any, chk any) any {
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	dk0 := xaAirH2lBuildDataKinds(modData, map[any]any{})
	hfuncs0 := func() any { if (alTruthy(xaAirM4bRmvAnyP(hfuncs)) && (!alTruthy(xaAirM4bAnyRawMvP(hfuncs)))) { return xaAirW13bPromoteMod(hfuncs, dk0) }; return hfuncs }()
	wcr := xaAirWproofCertifyFnsOpt(hfuncs0, dk0)
	dataKinds := alTail(wcr)
	o2P := xaCmodO2P(cmod0)
	hjit := xaAirM4bHfuncsJitP(hfuncs0)
	cmodDSc := func() any { if alTruthy(hjit) { return alCons(map[any]any{}, nil) }; return xaAirM4bScanSexpBclos(xaCmodXcmdata(cmod0), alSym("raw"), map[any]any{}, nil) }()
	cmodQSc := func() any { if alTruthy(hjit) { return cmodDSc }; return xaAirM4bScanSexpBclos(xaCmodXcmquos(cmod0), alSym("raw"), alHead(cmodDSc), alTail(cmodDSc)) }()
	mdRawSc := func() any { if (alTruthy(hjit) || (modData == nil)) { return cmodQSc }; return xaAirM4bScanSexpBclos(modData, alSym("raw"), alHead(cmodQSc), alTail(cmodQSc)) }()
	preJitP := alOr(hjit, func() any { return xaAirM4bAnyFullRuntimeRefP(alTail(mdRawSc)) })
	specHrelP := nil
	kdCtx := func() any {
		if alTruthy(specHrelP) {
			return xaAirM4bKdScanOnly(alHead(wcr), modData)
		} else if alTruthy(o2P) {
			return xaAirOptKdCollectSeeds(alHead(wcr), modData)
		} else {
			return xaAirM4bKdScanOnly(alHead(wcr), modData)
		}
	}()
	ptw := func() any { if (alTruthy(o2P) && (prof == nil)) { return xaAirPwfPtwParPrep(alHead(wcr), dataKinds, modData, fnLblMap0) }; return []any{alHead(wcr), nil, nil} }()
	regFns := func() any { if (nth(2, ptw) == nil) { return hfuncs0 }; return xaAppendFast(hfuncs0, nth(2, ptw)) }()
	fnLblMap1 := xaAirRegLiftedLamsLoop(regFns, fnLblMap0, 0)
	cmod0b := xaAirEmitLamClos(regFns, fnLblMap1, topFn, cmod0)
	fnLblMap := xaBeX64FpxLabelMap(fnLblMap1)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	cmodp := xaAirPreinternDataLoop(modData, cmod0b)
	fSp := xaAirSplitTopFn(nth(0, ptw), topFn, xaCmodXcmfuns(cmodp), nil, nil)
	lSp := func() any { if (nth(1, ptw) == nil) { return alCons(nil, nil) }; return xaAirSplitTopFn(nth(1, ptw), topFn, xaCmodXcmfuns(cmodp), nil, nil) }()
	uHfns := func() any { if (alHead(lSp) == nil) { return alHead(fSp) }; return xaAppendFast(alHead(fSp), xaAirPwfPtwTag(alHead(lSp), nil)) }()
	topHfns := func() any { if (alTail(lSp) == nil) { return alTail(fSp) }; return xaAppendFast(alTail(fSp), xaAirPwfPtwTag(alTail(lSp), nil)) }()
	cmodw := xaAirM4bWorkerCmod(cmodp, prof)
	id0 := xaCmodXcmid(cmodp)
	nU := xaListLen(uHfns)
	nchunks := xaAirChooseNchunks(nU, preJitP)
	uWeighted := func() any { if alTruthy(xaSbHasP(xaAirWproofTblKey(), dataKinds)) { return xaAirWeightHfnsLoop(uHfns, nil) }; return xaAirWeightHfnsOrigLoop(uHfns, xaAirHfnWeightMap(hfuncs0, map[any]any{}), nil) }()
	uChunks := xaAirLptPartition(uWeighted, nchunks)
	kUser := xaListLen(uChunks)
	target := xaAirRaTargetX64()
	ptwFacts := func() any { if (alHead(lSp) == nil) { return nil }; return alCons(xaBeX64ComputeNogcFns(alHead(lSp)), xaBeX64ComputeNhrFns(alHead(lSp))) }()
	wopts := func() any { if alTruthy(preJitP) { return []any{preJitP, prof, nil, target, kdCtx, ptwFacts} }; return []any{preJitP, prof, alSym("raw"), target, kdCtx, ptwFacts, specHrelP} }()
	if alTruthy(preJitP) {
		uTasks := xaAirM4bMkHfnTasks(
			uChunks,
			0,
			id0,
			cmodw,
			dataKinds,
			fnLblMap,
			dataMap,
			topFn,
			wopts,
			alSym("hfn"),
			nil,
		)
		topTask := func() any {
			if (topHfns == nil) {
				return nil
			} else {
				return alCons(alSym("hfn"), []any{
					(id0 + ((kUser + 1) * 10000000)),
					topHfns,
					cmodw,
					dataKinds,
					fnLblMap,
					dataMap,
					topFn,
					wopts,
				})
			}
		}()
		return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasks, topTask, kUser, id0, chk)
	} else {
		uTasks := xaAirM4bMkHfnTasks(uChunks, 0, id0, cmodw, dataKinds, fnLblMap, dataMap, topFn, wopts, nil, nil)
		hasTop := (!(topHfns == nil))
		allTasks := xaAirListToVec(
			func() any {
				if alTruthy(hasTop) {
					return xaAppendFast(
						uTasks,
						[]any{
							[]any{
								(id0 + ((kUser + 1) * 10000000)),
								topHfns,
								cmodw,
								dataKinds,
								fnLblMap,
								dataMap,
								topFn,
								wopts,
							},
						},
					)
				} else {
					return uTasks
				}
			}(),
		)
		wr := xaAirM4bPmapHfnSpec(
			allTasks,
			chk,
			func() any { if alTruthy(specHrelP) { return alCons(alHead(wcr), modData) }; return nil }(),
			kdCtx,
		)
		rawVec := nth(0, wr)
		bcloTbl := nth(1, wr)
		topRaw := func() any { if alTruthy(hasTop) { return alAt(rawVec, kUser) }; return nil }()
		unp0 := xaAirM4bUnpackFusedLoop(
			rawVec,
			0,
			kUser,
			nil,
			preJitP,
			map[any]any{},
			nil,
			map[any]any{},
			nil,
			0,
		)
		unp := func() any {
			if (topRaw == nil) {
				return unp0
			} else {
				tUnp := xaAirM4bUnpackFusedLoop(
					[]any{topRaw},
					0,
					1,
					nil,
					nth(1, unp0),
					map[any]any{},
					nil,
					map[any]any{},
					nil,
					nth(4, unp0),
				)
				tj := nth(1, tUnp)
				tb := func() any { if alTruthy(tj) { return nil }; return xaAirM4bMergeBclos(nth(2, tUnp), nth(2, unp0)) }()
				tr := func() any { if alTruthy(tj) { return nil }; return xaAppendFast(nth(3, tUnp), nth(3, unp0)) }()
				return []any{nth(0, unp0), tj, tb, tr, nth(4, tUnp)}
			}
		}()
		userResVec := nth(0, unp)
		topCres := func() any { if (topRaw == nil) { return nil }; return nth(0, topRaw) }()
		jitChunks := nth(1, unp)
		chunkBclos := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bFilterBclos(nth(2, unp), bcloTbl, nil) }()
		uRefs := nth(3, unp)
		qsRoots := xaAirM4bQsRoots(nth(4, unp))
		mdBclos := func() any { if (alTruthy(jitChunks) || (modData == nil)) { return nil }; return reverse(alTail(xaAirRtScanSexpBclos(modData, bcloTbl, map[any]any{}, nil))) }()
		cmodBclos := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bCmodBclosTbl(cmodp, bcloTbl) }()
		bcloRefs0 := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bMergeBclos(chunkBclos, xaAirM4bMergeBclos(mdBclos, cmodBclos)) }()
		usesJitP := alOr(jitChunks, func() any { return xaAirM4bAnyFullRuntimeRefP(bcloRefs0) })
		if ((!alTruthy(preJitP)) && alTruthy(usesJitP) && (xaCmodSandboxP(cmodp) == nil)) {
			woptsJ := []any{true, prof, nil, target, kdCtx, ptwFacts}
			uTasksJ := xaAirM4bMkHfnTasks(
				uChunks,
				0,
				id0,
				cmodw,
				dataKinds,
				fnLblMap,
				dataMap,
				topFn,
				woptsJ,
				alSym("hfn"),
				nil,
			)
			topTaskJ := func() any {
				if (topHfns == nil) {
					return nil
				} else {
					return alCons(alSym("hfn"), []any{
						(id0 + ((kUser + 1) * 10000000)),
						topHfns,
						cmodw,
						dataKinds,
						fnLblMap,
						dataMap,
						topFn,
						woptsJ,
					})
				}
			}()
			return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasksJ, topTaskJ, kUser, id0, nil)
		} else {
			jitNoteP := xaAirM4bJitNoteP(usesJitP, cmodp)
			cmodRt0 := xaCmodUpd(cmodp, _id, (id0 + ((kUser + 3) * 10000000)))
			s2 := xaAirM4bStage2RtPrepTbl(
				uRefs,
				cmodRt0,
				usesJitP,
				bcloRefs0,
				qsRoots,
				jitNoteP,
				nil,
				true,
				bcloTbl,
			)
			cmod0d := nth(0, s2)
			sst2 := nth(1, s2)
			bcloRefs := nth(2, s2)
			jitSyms := nth(3, s2)
			pos0 := alHead(sst2)
			pad0 := func() any { if alTruthy(xaCmodO2P(cmod0d)) { return xaAlign32Pad(pos0) }; return 0 }()
			pos0a := alWrap((pos0 + pad0))
			acc0a := xaPushNops(pad0, nth(2, sst2))
			fpr := xaParMergeChunksOpts(
				userResVec,
				0,
				cmod0d,
				4194304,
				pos0a,
				nth(1, sst2),
				acc0a,
				xaCmodXcmcold(cmod0d),
				xaCmodXcmsyms(cmod0d),
				xaCmodXcmsymord(cmod0d),
				xaCmodXcmstrs(cmod0d),
				xaCmodXcmstrord(cmod0d),
				xaCmodXcmbigs(cmod0d),
				xaCmodXcmbigord(cmod0d),
				xaCmodXcmquos(cmod0d),
				xaCmodXcmdata(cmod0d),
				true,
			)
			cmod1a := xaCmodUpd(alHead(fpr), _code, nil)
			cmod1 := func() any { if (topCres == nil) { return cmod1a }; return xaAirMergeChunkCmod(topCres, cmod1a) }()
			sst3 := alTail(fpr)
			iq := xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3)
			ipr := alHead(iq)
			modf := alHead(ipr)
			sstf0 := alTail(ipr)
			sstf := func() any { if (topCres == nil) { return sstf0 }; return xaAirAppendChunkCode(topCres, 4194304, sstf0) }()
			bcloRefsF := func() any { if alTruthy(usesJitP) { return bcloRefs }; return xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl)) }()
			udata := xaAirM4bUserDataQs(modf, alTail(iq))
			rtdata := xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl)
			return xaDwarfFinishElf(
				modf,
				sstf,
				rtdata,
				udata,
				func() any { if alTruthy(jitNoteP) { return alCat("M4B_X64_", "JIT_V01") }; return nil }(),
			)
		}
	}
}

// The candidates of `cands` the private screen picked (plan count >= 1).
// local
func xaAirM4bInlinePrivateCands(names any, cands any, plan any, acc any) any {
	if (names == nil) {
		return acc
	} else if (alGet(plan, alHead(names)) > 0) {
		return xaAirM4bInlinePrivateCands(
			alTail(names),
			cands,
			plan,
			alPut(acc, alHead(names), alGet(cands, alHead(names))),
		)
	} else {
		return xaAirM4bInlinePrivateCands(alTail(names), cands, plan, acc)
	}
}

// The private names (plan entry >= 0) among `names`: only those may be dropped once nothing references them.
// local
func xaAirM4bInlineShakeable(names any, plan any, acc any) any {
	if (names == nil) {
		return acc
	} else if (alGet(plan, alHead(names)) >= 0) {
		return xaAirM4bInlineShakeable(alTail(names), plan, alPut(acc, alHead(names), true))
	} else {
		return xaAirM4bInlineShakeable(alTail(names), plan, acc)
	}
}

// True when a block of `bs` from `i` on is a loop header.
// local
func xaAirM4bBlksLoopP(bs any, i any, n any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(alVecRef(bs, i)), "loop-header")) {
		return true
	} else {
		return xaAirM4bBlksLoopP(bs, alWrap((i + 1)), n)
	}
}

// AIR-H instruction count of `fn`, the thin budget's size measure (blocks cost nothing there: the straight-line blocks
// an inlined site leaves behind are merged or fall through after legalization).
// local
func xaAirM4bFnInsts(fn any) any {
	bs := xaAirFnBlocks(fn)
	return xaAirOptHInlineCountInstsBlks(bs, 0, alLen(bs), 0)
}

// Summed AIR-H instruction count of `fns`.
// local
func xaAirM4bFnsInsts(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirM4bFnsInsts(alTail(fns), alWrap((acc + xaAirM4bFnInsts(alHead(fns)))))
	}
}

// One thin pass over `fns`: rewrite each function whose loop-carrying status equals `loops` with the thin callees `tc`,
// keeping a rewrite only while the summed instruction growth fits `room`. Returns `(fns room changed)`.
// local
func xaAirM4bThinPass(fns any, tc any, thin any, loops any, room any, changed any, acc any) any {
	if (fns == nil) {
		return []any{reverse(acc), room, changed}
	} else {
		fn := alHead(fns)
		bs := xaAirFnBlocks(fn)
		take := ((room > 0) && alEq(loops, xaAirM4bBlksLoopP(bs, 0, alLen(bs))))
		nf := func() any { if alTruthy(take) { return alHead(xaAirM4bInlineAirFns([]any{fn}, tc, thin, nil)) }; return fn }()
		d := func() any { if alEq(nf, fn) { return 0 }; return alWrap((xaAirM4bFnInsts(nf) - xaAirM4bFnInsts(fn))) }()
		ok := ((!(alEq(nf, fn))) && (d <= room))
		return xaAirM4bThinPass(
			alTail(fns),
			tc,
			thin,
			loops,
			func() any { if alTruthy(ok) { return alWrap((room - d)) }; return room }(),
			alOr(changed, func() any { return ok }),
			alCons(func() any { if alTruthy(ok) { return nf }; return fn }(), acc),
		)
	}
}

// Index each function name to its declared AIR return-type list (mirrors `xa-air-opt-h-inline-build-rets-map`).
// local
// !unique: acc: !map, -> !map
func xaAirM4bInlRetsMap(fns any, acc map[any]any) map[any]any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		return xaAirM4bInlRetsMap(alTail(fns), alPut(acc, xaAirFnName(fn), xaAirFnRets(fn)))
	}
}

// Post-inline fold + single-pred CFG simplification on one changed `-O2` `loop-opt` function.
// local
func xaAirM4bInlFoldOne(fn any) any {
	f1 := xaAirOptHFnWithLiterals(fn, nil)
	bs := xaAirFnBlocks(f1)
	nb := alLen(bs)
	if ((nb <= 1) || alTruthy(xaAirOptHasHandlerP(bs, 0, nb))) {
		return f1
	} else {
		sc := xaAirOptLSimpCfgCore(bs, bs, xaAirFnBlkidx(f1), xaAirFnValtbl(f1), nil, nil, true)
		if (nth(2, sc) == nil) {
			return f1
		} else {
			return xaAirOptHFnWithLiterals(xaAirOptRebuildFnBi(f1, nth(0, sc), nth(1, sc)), nil)
		}
	}
}

// Tag each function of `fns` as `(weight . (idx . fn))` for LPT-balanced parallel local inlining.
// local
func xaAirM4bInlWeightIdx(fns any, idx int64, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirM4bInlWeightIdx(
			alTail(fns),
			alWrap((idx + 1)),
			alCons(alCons(xaAirHfnWeight(fn), alCons(idx, fn)), acc),
		)
	}
}

// Pack LPT buckets of `(idx . fn)` pairs into `pmap-vec` tasks sharing `cand-map`, `fix-m`, and `fold-p`.
// local
func xaAirM4bInlMkTasks(buckets any, candMap any, fixM any, foldP any, acc any) any {
	if (buckets == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirM4bInlMkTasks(
			alTail(buckets),
			candMap,
			fixM,
			foldP,
			alCons([]any{alHead(buckets), candMap, fixM, foldP}, acc),
		)
	}
}

// Worker inner loop running `xa-air-opt-h-inline-fn` and optional inter-pass `-O2` fold on one LPT bucket,
// returning only `(idx . new-fn)` entries for functions that actually changed (zero transfer for unchanged functions).
// local
func xaAirM4bInlChunkLoop(items any, candMap any, fixM any, foldP any, edits any) any {
	if (items == nil) {
		return edits
	} else {
		it := alHead(items)
		idx := alHead(it)
		fn := alTail(it)
		f1 := xaAirOptHInlineFn(fn, candMap, fixM)
		if alEq(f1, fn) {
			return xaAirM4bInlChunkLoop(alTail(items), candMap, fixM, foldP, edits)
		} else {
			f2 := func() any { if (alTruthy(foldP) && alTruthy(xaAirIpaLoopOptP(f1))) { return xaAirM4bInlFoldOne(f1) }; return f1 }()
			return xaAirM4bInlChunkLoop(alTail(items), candMap, fixM, foldP, alCons(alCons(idx, f2), edits))
		}
	}
}

// `pmap-vec` worker for one parallel AIR-H local-inlining LPT bucket.
// local
func xaAirM4bInlChunkWorker(task any) any {
	return xaAirM4bInlChunkLoop(nth(0, task), nth(1, task), nth(2, task), nth(3, task), nil)
}

// Insert one bucket's `(idx . new-fn)` edits into `!map` `emap`.
// local
// !unique: emap: !map, -> !map
func xaAirM4bInlPutEdits(edits any, emap map[any]any) map[any]any {
	if (edits == nil) {
		return emap
	} else {
		e := alHead(edits)
		return xaAirM4bInlPutEdits(alTail(edits), alPut(emap, alHead(e), alTail(e)))
	}
}

// Merge all parallel local-inlining worker edit lists in `rv[i..n)` into one `!map`.
// local
// !unique: emap: !map, -> !map
func xaAirM4bInlCollectEdits(rv any, i int64, n int64, emap map[any]any) map[any]any {
	if (i >= n) {
		return emap
	} else {
		return xaAirM4bInlCollectEdits(rv, alWrap((i + 1)), n, xaAirM4bInlPutEdits(alAt(rv, i), emap))
	}
}

// Splice changed functions from `emap` back into `fns` in exact module order, keeping `eq` identity on unchanged entries.
// local
func xaAirM4bInlSplice(fns any, idx int64, emap any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		hit := alGet(emap, idx)
		return xaAirM4bInlSplice(
			alTail(fns),
			alWrap((idx + 1)),
			emap,
			alCons(func() any { if (hit == nil) { return alHead(fns) }; return hit }(), acc),
		)
	}
}

// Parallel bit-identical round of `xa-air-opt-h-inline-local-fns` (fusing `inline-fn` and inter-pass `-O2` fold).
// local
func xaAirM4bInlPassLoop(funcs any, dataKinds any, retsMap any, candMap any, rem int64) any {
	if ((rem <= 0) || (alLen(candMap) == 0)) {
		return funcs
	} else {
		devirtFns := xaAirOptParTcDevirtFns(funcs, funcs, candMap)
		candMap2 := func() any { if alEq(devirtFns, funcs) { return candMap }; return xaAirOptHInlineUpdateCands(funcs, devirtFns, dataKinds, retsMap, candMap) }()
		fixM := func() any { if alTruthy(xaAirOptHMvCandsP(mapKeys(candMap2), candMap2)) { return xaAirOptHFnSlotFixBuild(xaAirOptHFilterMvFns(devirtFns, nil)) }; return map[any]any{} }()
		foldP := (rem > 1)
		bks := xaAirLptPartition(xaAirM4bInlWeightIdx(devirtFns, 0, nil), 16)
		rv := pmapVec(xaAirM4bInlChunkWorker, xaAirM4bInlMkTasks(bks, candMap2, fixM, foldP, nil))
		emap := xaAirM4bInlCollectEdits(rv, 0, alLen(rv), map[any]any{})
		if (alLen(emap) == 0) {
			return devirtFns
		} else {
			pass1b := xaAirM4bInlSplice(devirtFns, 0, emap, nil)
			if (!alTruthy(foldP)) {
				return pass1b
			} else {
				candNext := xaAirOptHInlineUpdateCands(devirtFns, pass1b, dataKinds, retsMap, candMap2)
				return xaAirM4bInlPassLoop(pass1b, dataKinds, retsMap, candNext, alWrap((rem - 1)))
			}
		}
	}
}

// Split `funcs` into `k` contiguous chunks of size `q` (+1 for the first `r`) for parallel candidate screening.
// local
func xaAirM4bInlCandsTasks(funcs any, i int64, k int64, q int64, r int64, dataKinds any, retsMap any, acc any) any {
	if (i >= k) {
		return xaAirListToVec(reverse(acc))
	} else {
		sz := func() any { if (i < r) { return alWrap((q + 1)) }; return q }()
		pr := xaTakeDrop(funcs, sz, nil)
		return xaAirM4bInlCandsTasks(
			alTail(pr),
			alWrap((i + 1)),
			k,
			q,
			r,
			dataKinds,
			retsMap,
			alCons([]any{alHead(pr), dataKinds, retsMap}, acc),
		)
	}
}

// `pmap-vec` worker returning only the eligible `(name . fn)` pairs for one candidate-screening slice.
// local
func xaAirM4bInlCandsWorker(task any) any {
	cm := xaAirOptHInlineBuildCandsLoop(nth(0, task), nth(1, task), nth(2, task), map[any]any{})
	return xaAirM4bInlMapToPairs(mapKeys(cm), cm, nil)
}

// Convert a small map `m` into `(key . val)` pairs for lightweight `pmap-vec` return.
// local
func xaAirM4bInlMapToPairs(ks any, m any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaAirM4bInlMapToPairs(alTail(ks), m, alCons(alCons(alHead(ks), alGet(m, alHead(ks))), acc))
	}
}

// Merge worker candidate pair lists `rv[i..n)` into one `!map`.
// local
// !unique: acc: !map, -> !map
func xaAirM4bInlMergeCands(rv any, i int64, n int64, acc map[any]any) map[any]any {
	if (i >= n) {
		return acc
	} else {
		return xaAirM4bInlMergeCands(rv, alWrap((i + 1)), n, xaAirM4bInlPutEdits(alAt(rv, i), acc))
	}
}

// Parallel bit-identical twin of `xa-air-opt-h-inline-local-fns` for large M4b modules (`>= 64` functions).
// local
func xaAirM4bInlineLocalPar(funcs any, dataKinds any) any {
	n := xaListLen(funcs)
	if (n < 64) {
		return xaAirOptHInlineLocalFns(funcs, dataKinds)
	} else {
		retsMap := xaAirM4bInlRetsMap(funcs, map[any]any{})
		candMap := func() any {
			if (n < 256) {
				return xaAirOptHInlineBuildCandsLoop(funcs, dataKinds, retsMap, map[any]any{})
			} else {
				k := 8
				q := alWrap(alDiv(n, k))
				r := alWrap((n - alWrap((q * k))))
				rv := pmapVec(
					xaAirM4bInlCandsWorker,
					xaAirM4bInlCandsTasks(funcs, 0, k, q, r, dataKinds, retsMap, nil),
				)
				return xaAirM4bInlMergeCands(rv, 0, alLen(rv), map[any]any{})
			}
		}()
		return xaAirM4bInlPassLoop(
			funcs,
			dataKinds,
			retsMap,
			candMap,
			func() any { if alTruthy(xaAirOptParAnyLoopOptP(funcs)) { return 4 }; return 2 }(),
		)
	}
}

// Worker rewriting one bucket of `(idx . fn)` pairs with `xa-air-m4b-inline-air-one`, returning only changed entries.
// local
func xaAirM4bAirInlChunkLoop(items any, cands any, thin any, edits any) any {
	if (items == nil) {
		return edits
	} else {
		it := alHead(items)
		fn := alTail(it)
		nf := xaAirM4bInlineAirOne(fn, cands, thin)
		return xaAirM4bAirInlChunkLoop(
			alTail(items),
			cands,
			thin,
			func() any { if alEq(nf, fn) { return edits }; return alCons(alCons(alHead(it), nf), edits) }(),
		)
	}
}

// `pmap-vec` worker for parallel `xa-air-m4b-inline-air-fns`.
// local
func xaAirM4bAirInlWorker(task any) any {
	return xaAirM4bAirInlChunkLoop(nth(0, task), nth(1, task), nth(2, task), nil)
}

// Pack LPT buckets for `xa-air-m4b-air-inl-worker`.
// local
func xaAirM4bAirInlTasks(buckets any, cands any, thin any, acc any) any {
	if (buckets == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirM4bAirInlTasks(
			alTail(buckets),
			cands,
			thin,
			alCons([]any{alHead(buckets), cands, thin}, acc),
		)
	}
}

// Parallel bit-identical twin of `xa-air-m4b-inline-air-fns`, returning `fns` unchanged when no site matched.
// local
func xaAirM4bInlineAirFnsPar(fns any, cands any, thin any) any {
	if (xaListLen(fns) < 64) {
		return xaAirM4bInlineAirFns(fns, cands, thin, nil)
	} else {
		bks := xaAirLptPartition(xaAirM4bInlWeightIdx(fns, 0, nil), 16)
		rv := pmapVec(xaAirM4bAirInlWorker, xaAirM4bAirInlTasks(bks, cands, thin, nil))
		emap := xaAirM4bInlCollectEdits(rv, 0, alLen(rv), map[any]any{})
		if (alLen(emap) == 0) {
			return fns
		} else {
			return xaAirM4bInlSplice(fns, 0, emap, nil)
		}
	}
}

// Deterministic greedy thin-phase selector over precomputed per-function rewrites `emap`, preserving exact `room` order.
// local
func xaAirM4bThinPick(fns any, idx int64, emap any, loops any, room int64, changed any, acc any) any {
	if (fns == nil) {
		return []any{reverse(acc), room, changed}
	} else {
		fn := alHead(fns)
		nf := func() any { if (room > 0) { return alGet(emap, idx) }; return nil }()
		bs := func() any { if (nf == nil) { return nil }; return xaAirFnBlocks(fn) }()
		take := ((!(nf == nil)) && alEq(loops, xaAirM4bBlksLoopP(bs, 0, alLen(bs))))
		d := func() any { if alTruthy(take) { return alWrap((xaAirM4bFnInsts(nf) - xaAirM4bFnInsts(fn))) }; return 0 }()
		ok := alAnd(take, func() any { return (d <= room) })
		return xaAirM4bThinPick(
			alTail(fns),
			alWrap((idx + 1)),
			emap,
			loops,
			func() any { if alTruthy(ok) { return alWrap((room - d)) }; return room }(),
			alOr(changed, func() any { return ok }),
			alCons(func() any { if alTruthy(ok) { return nf }; return fn }(), acc),
		)
	}
}

// Thin phase: inline the thin callees `tc` (thin set `thin`) outside cold blocks, loop-carrying functions first, while the
// summed AIR-H instruction growth stays within 6% of the module's instructions plus the runtime estimate (thin sites
// mostly fold away: each replaces a call, and with it the boxes of its `f64` arguments and result). Returns the
// rewritten functions, or nil when nothing changed.
// local
func xaAirM4bInlineThinPhase(fns any, tc any, thin any, rtEst any) any {
	if (alLen(tc) == 0) {
		return nil
	} else {
		room := alWrap(alDiv(alWrap((6 * alWrap((xaAirM4bFnsInsts(fns, 0) + rtEst)))), 100))
		if (room <= 0) {
			return nil
		} else if (xaListLen(fns) < 64) {
			p1 := xaAirM4bThinPass(fns, tc, thin, true, room, nil, nil)
			p2 := xaAirM4bThinPass(nth(0, p1), tc, thin, nil, nth(1, p1), nth(2, p1), nil)
			if alTruthy(nth(2, p2)) {
				return nth(0, p2)
			} else {
				return nil
			}
		} else {
			bks := xaAirLptPartition(xaAirM4bInlWeightIdx(fns, 0, nil), 16)
			rv := pmapVec(xaAirM4bAirInlWorker, xaAirM4bAirInlTasks(bks, tc, thin, nil))
			emap := xaAirM4bInlCollectEdits(rv, 0, alLen(rv), map[any]any{})
			if (alLen(emap) == 0) {
				return nil
			} else {
				p1 := xaAirM4bThinPick(fns, 0, emap, true, room, nil, nil)
				p2 := xaAirM4bThinPick(nth(0, p1), 0, emap, nil, nth(1, p1), nth(2, p1), nil)
				if alTruthy(nth(2, p2)) {
					return nth(0, p2)
				} else {
					return nil
				}
			}
		}
	}
}

// Pre-plist stages of `xa-air-opt-h-inline-m4b-fns` using parallel local inlining: everything through `mv-stamp`,
// stopping before `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never changes AIR instruction count).
// local
func xaAirM4bOptHPrePlist(funcs any, dataKinds any) any {
	pre := xaAirIpaSpecHof(xaAirSroaCloFns(xaAirOptHKnownCloLocal(funcs), dataKinds), dataKinds)
	loc := xaAirM4bInlineLocalPar(pre, dataKinds)
	return xaAirOptHMvStampFnsDk(
		xaAirW13bPromoteMod(
			xaAirIpaRetSroa(xaAirOptHInlineLeafLoopsFns(xaAirIpaSpecFixnum(loc), dataKinds), dataKinds),
			dataKinds,
		),
		dataKinds,
	)
}

// Rewrite `fns` with the private candidates `pc` (at most 3 sites per caller), drop unreferenced `shk` names, and run
// the generic AIR-H inliner up through `mv-stamp` (deferring count-invariant `xa-air-ipa-plist-mod` to the winning branch).
// local
func xaAirM4bInlineApplyPrePlist(cmod any, fns any, pc any, shk any, kinds any) any {
	rw := func() any { if (alLen(pc) == 0) { return fns }; return xaAirM4bInlineAirFnsPar(fns, pc, map[any]any{}) }()
	shaken := xaAirM4bInlineShakeFns(
		rw,
		shk,
		xaAirM4bInlineLiveFns(rw, shk, map[any]any{}),
		map[any]any{},
		nil,
	)
	return alCons(xaCmodUpd(cmod, _funord, xaAirM4bInlineKeepOrd(xaCmodXcmfunord(cmod), alTail(shaken), nil)), xaAirM4bOptHPrePlist(alHead(shaken), kinds))
}

// Inline the candidates of `ct` `(cands . thin)` into `fns`: budgeted thin phase first, then private picks under the
// exact 1% AIR-H size guard; `xa-air-ipa-plist-mod` (which only stamps `(kind list)` facts and never alters instruction
// counts) runs once on the winning branch instead of redundantly on a rejected private-pick attempt. Returns `(cmod . fns)`.
// local
func xaAirM4bInlinePhases(cmod any, fns any, ct any, plan any, kinds any) any {
	cands := alHead(ct)
	thin := alTail(ct)
	rtEst := func() any { if alTruthy(xaAirM4bHfuncsJitP(fns)) { return 18000 }; return 6000 }()
	fnsT := xaAirM4bInlineThinPhase(
		fns,
		xaAirM4bInlineSubMap(mapKeys(cands), cands, thin, map[any]any{}),
		thin,
		rtEst,
	)
	thinOk := (!(fnsT == nil))
	fns1 := func() any { if alTruthy(thinOk) { return fnsT }; return fns }()
	pc := xaAirM4bInlinePrivateCands(mapKeys(cands), cands, plan, map[any]any{})
	tshk := func() any { if alTruthy(thinOk) { return xaAirM4bInlineShakeable(mapKeys(thin), plan, map[any]any{}) }; return map[any]any{} }()
	shk := xaAirM4bInlineShakeable(mapKeys(pc), plan, tshk)
	base := xaAirM4bCountFnsInsts(fns1, 0)
	r := func() any { if (alLen(pc) == 0) { return nil }; return xaAirM4bInlineApplyPrePlist(cmod, fns1, pc, shk, kinds) }()
	delta := func() any { if (r == nil) { return 0 }; return alWrap((xaAirM4bCountFnsInsts(alTail(r), 0) - base)) }()
	win := func() any {
		if ((!(r == nil)) && ((delta <= 0) || ((delta * 100) <= alWrap((base + rtEst))))) {
			return r
		} else if alTruthy(thinOk) {
			return xaAirM4bInlineApplyPrePlist(cmod, fnsT, map[any]any{}, tshk, kinds)
		} else {
			return alCons(cmod, xaAirM4bOptHPrePlist(fns, kinds))
		}
	}()
	return alCons(alHead(win), xaAirIpaPlistMod(alTail(win), kinds))
}

// Single-pass `-O2` inlining driver: lowers once, applies AIR-H private inlining + 1% AIR-H size guard, and compiles once
// (a pending deferred type check `chk` rides zero-copy at index 0 of the parallel codegen wave, else runs before sequential codegen).
func xaAirM4bO2InlineSinglePass(cmod any, plan0 any, chk any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	pk := xaAirM4bO2InlinePick(cmod, plan0, topFn)
	finalCmod := nth(0, pk)
	finalFns := nth(1, pk)
	data := nth(2, pk)
	if (xaListLen(finalFns) >= 64) {
		return xaAirM4bFinishHmodPar(finalCmod, topFn, nil, finalFns, data, chk)
	} else {
		return xaAirM4bFinishHmodChk(
			finalCmod,
			topFn,
			nil,
			nil,
			true,
			xaAirMkMod("module", data, finalFns, []any{"target-independent"}),
			nil,
			chk,
		)
	}
}

// Lower once and apply the `-O2` inline plan, returning `(cmod fns data)`; shared by the stock and checked builds so
// both inline identically. The plan gains the raw worker of each dual-entry candidate (xa-air-m4b-inline-plan-duals).
func xaAirM4bO2InlinePick(cmod any, plan0 any, topFn any) any {
	sr := xaAirLScanCmod(cmod, topFn, nil)
	sigs := func() any { if alTruthy(xaAirErrP(sr)) { return func() any { panic(alTail(sr)) }() }; return nth(0, alTail(sr)) }()
	plan := xaAirM4bInlinePlanDuals(mapKeys(plan0), sigs, plan0)
	defs := nth(1, alTail(sr))
	pureClo := xaAirLCmodPureCloP(cmod, true)
	hd := xaAirM4bLowerDefsPar(defs, sigs, topFn, pureClo)
	fns := xaAirLTagModLocals(alHead(hd), cmod, topFn, nil)
	data := alTail(hd)
	kinds := xaAirOptHInlineBuildDataKinds(data, map[any]any{})
	ct := xaAirM4bInlineFinalCands(
		xaAirM4bInlineAirCandidates(
			fns,
			plan,
			sigs,
			kinds,
			xaAirLBuildFnMap(fns, map[any]any{}),
			map[any]any{},
		),
		plan,
	)
	picked := func() any { if (alLen(alHead(ct)) == 0) { return alCons(cmod, xaAirIpaPlistMod(xaAirM4bOptHPrePlist(fns, kinds), kinds)) }; return xaAirM4bInlinePhases(cmod, fns, ct, plan, kinds) }()
	return []any{alHead(picked), alTail(picked), data}
}

// Back end of `xa-compile-air-m4b-elf-full-prof` on an already prepared module `cmod0` (the warm compile daemon prepares
// it with a per-request `--no-typecheck`), returning the packed ELF64; `prof` enables per-function profiler fids.
// Uses single-pass AIR-H inlining + parallel fused codegen at `-O2` when private inline candidates exist.
// !caps: (!jit !try)
func xaCompileAirM4bCmodElf(cmod any, prof any) any {
	return xaCompileAirM4bCmodElfChk(cmod, prof, nil)
}

// Single-pass `-O1` optimizer driver: lowers once, applies bounded tiny leaf `def-` inlining and closed-world in-place
// `_rmv` unboxing + `raw-mv` promotion, and compiles once (parallel LPT codegen for >= 64 functions, overlapped small path below).
func xaAirM4bO1OptSinglePass(cmod any, plan0 any, chk any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	pk := xaAirM4bO1OptPick(cmod, plan0, topFn)
	finalCmod := nth(0, pk)
	finalFns := nth(1, pk)
	data := nth(2, pk)
	if (xaListLen(finalFns) >= 64) {
		return xaAirM4bFinishHmodPar(finalCmod, topFn, nil, finalFns, data, chk)
	} else {
		return xaAirM4bFinishHmodChk(
			finalCmod,
			topFn,
			nil,
			nil,
			true,
			xaAirMkMod("module", data, finalFns, []any{"target-independent"}),
			nil,
			chk,
		)
	}
}

// Lower once and apply `-O1` strictly trap-free tiny leaf inlining (without shaking helpers or cloning generic local
// wrappers) plus closed-world in-place `_rmv` `f64` slot unboxing and `raw-mv` promotion. Returns `(cmod fns data)`.
func xaAirM4bO1OptPick(cmod any, plan0 any, topFn any) any {
	sr := xaAirLScanCmod(cmod, topFn, nil)
	sigs := func() any { if alTruthy(xaAirErrP(sr)) { return func() any { panic(alTail(sr)) }() }; return nth(0, alTail(sr)) }()
	plan := func() any { if (alLen(plan0) == 0) { return plan0 }; return xaAirM4bInlinePlanDuals(mapKeys(plan0), sigs, plan0) }()
	defs := nth(1, alTail(sr))
	pureClo := xaAirLCmodPureCloP(cmod, true)
	hd := xaAirM4bLowerDefsPar(defs, sigs, topFn, pureClo)
	fns0 := xaAirLTagModLocals(alHead(hd), cmod, topFn, nil)
	data := alTail(hd)
	kinds := xaAirOptHInlineBuildDataKinds(data, map[any]any{})
	cands0 := func() any {
		if (alLen(plan) == 0) {
			return map[any]any{}
		} else {
			return xaAirM4bInlineAirCandidates(
				fns0,
				plan,
				sigs,
				kinds,
				xaAirLBuildFnMap(fns0, map[any]any{}),
				map[any]any{},
			)
		}
	}()
	cp := func() any { if (alLen(cands0) == 0) { return alCons(map[any]any{}, map[any]any{}) }; return xaAirM4bO1LeafCands(mapKeys(cands0), cands0, plan, map[any]any{}, map[any]any{}) }()
	cands := alHead(cp)
	micro := alTail(cp)
	fns1 := func() any {
		if (alLen(cands) == 0) {
			return fns0
		} else {
			thin := xaAirM4bNameSet(mapKeys(cands), map[any]any{})
			room := alWrap(alDiv(alWrap((15 * alWrap((xaAirM4bFnsInsts(fns0, 0) + 200)))), 1000))
			p1 := xaAirM4bThinPass(fns0, cands, thin, true, room, nil, nil)
			p2 := func() any {
				if (alLen(micro) == 0) {
					return p1
				} else {
					return xaAirM4bThinPass(
						nth(0, p1),
						micro,
						xaAirM4bNameSet(mapKeys(micro), map[any]any{}),
						nil,
						nth(1, p1),
						nth(2, p1),
						nil,
					)
				}
			}()
			if alTruthy(nth(2, p2)) {
				return xaAirM4bF64CleanChanged(fns0, nth(0, p2), kinds, nil)
			} else {
				return fns0
			}
		}
	}()
	fns1b := func() any { if (xaListLen(fns1) < 64) { return xaAirOptHInlineLocalFns(fns1, alPut(kinds, alSym("keep-frames"), true)) }; return fns1 }()
	fns2 := xaAirIpaPlistMod(xaAirM4bO1UnboxRmvFns(fns1b, kinds), kinds)
	return []any{cmod, fns2, data}
}

// `xa-compile-air-m4b-cmod-elf` with a pending deferred frontend type check `chk` (or `nil`), which runs as a task of
// the parallel codegen wave, or before codegen on the sequential paths. A `--caps` build inlines like any other: the
// frontend has already checked the whole program against its grant, and every inlinee is capability-free
// (xa-air-m4b-inline-capfree-p); only the sandbox (whose step budget counts calls) keeps its calls.
// !caps: (!jit !try)
func xaCompileAirM4bCmodElfChk(cmod any, prof any, chk any) any {
	o2 := xaCmodO2P(cmod)
	canOpt := ((!alTruthy(xaCmodSandboxP(cmod))) && (!(alTruthy(xaAirM4bNoInlineP(cmod, prof)))))
	nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod)) + xaListLen(xaCmodXcmtops(cmod))))
	o1SmallP := alAnd(
		(!alTruthy(o2)),
		func() any {
			return alAnd(canOpt, func() any { return ((nF0 < 64) && (!alTruthy(xaAirM4bPreJitP(cmod)))) })
		},
	)
	plan := func() any {
		if (alTruthy(o2) && alTruthy(canOpt)) {
			return xaAirM4bInlinePlan(cmod)
		} else if alTruthy(o1SmallP) {
			return xaAirM4bO1InlinePlan(cmod)
		} else {
			return map[any]any{}
		}
	}()
	if (alTruthy(o2) && (alLen(plan) > 0)) {
		return xaAirM4bO2InlineSinglePass(cmod, plan, chk)
	} else if (alTruthy(o1SmallP) && ((alLen(plan) > 0) || alTruthy(xaAirM4bO1HasRmvP(cmod)))) {
		return xaAirM4bO1OptSinglePass(cmod, plan, chk)
	} else {
		return xaCompileAirM4bCmodElfPlan(cmod, prof, chk)
	}
}

// Emit the M4b pipeline using LPT-balanced parallel fused chunks and single-wave RT overlap when JIT is detected; a
// pending deferred type check `chk` rides at index 0 of the codegen wave, else runs before sequential codegen. Only
// the sandbox selects the sequential uninlined path; a `--caps` grant changes no code generation.
// !caps: (!jit !try)
func xaCompileAirM4bCmodElfPlan(cmod0 any, prof any, chk any) any {
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))))
	sb := xaCmodSandboxP(cmod0)
	noInl := xaAirM4bNoInlineP(cmod0, prof)
	inlineP := alAnd(xaCmodO2P(cmod0), func() any { return ((noInl == nil) && (sb == nil)) })
	wpP := alAnd(
		(sb == nil),
		func() any {
			return alAnd(
				(nF0 >= 64),
				func() any {
					return alOr(
						xaAirWproofModuleProposalsP(cmod0),
						func() any {
							return alAnd(
								xaCmodO2P(cmod0),
								func() any {
									return alAnd(
										(prof == nil),
										func() any {
											return alAnd((nF0 <= 2048), func() any { return xaAirPwfUtblPvecP(xaCmodUtbl(cmod0)) })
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
	parFusedP := ((sb == nil) && (nF0 >= 64) && (wpP == nil))
	if alTruthy(parFusedP) {
		sr := xaAirLScanCmod(cmod0, topFn, nil)
		fnLblMap0 := xaBeX64FpxLabelMap(xaAirAddScanDefLbls(sr, xaAirBuildFnLblMap(cmod0, topFn)))
		if alTruthy(xaAirErrP(sr)) {
			panic(alTail(sr))
		} else {
			fnSigs := nth(0, alTail(sr))
			dSp := xaAirSplitTopDefs(nth(1, alTail(sr)), topFn, nil, nil)
			defs := alHead(dSp)
			topDefs := alTail(dSp)
			preJitP := xaAirM4bPreJitP(cmod0)
			cmodp := xaParPreinternLoop(xaCmodXcmtops(cmod0), xaParPreinternDefuns(xaCmodXcmfunord(cmod0), cmod0))
			cmodw := xaAirM4bWorkerCmod(cmodp, prof)
			id0 := xaCmodXcmid(cmodp)
			bcloArg := func() any { if alTruthy(preJitP) { return nil }; return alSym("raw") }()
			target := xaAirRaTargetX64()
			pureClo := xaAirLCmodPureCloP(cmod0, true)
			nchunks := xaAirChooseNchunks(xaListLen(defs), preJitP)
			o1ParP := ((!alTruthy(xaCmodO2P(cmod0))) && (sb == nil) && (noInl == nil) && (!alTruthy(preJitP)))
			o1Prep := func() any { if alTruthy(o1ParP) { return xaAirM4bO1ParPrep(cmod0, fnSigs, defs, topDefs, topFn, pureClo, nchunks) }; return nil }()
			uChunks := func() any { if (o1Prep == nil) { return xaAirLptPartition(xaAirWeightDefsLoop(defs, nil), nchunks) }; return nth(0, o1Prep) }()
			hasRc := alAnd((!(o1Prep == nil)), func() any { return nth(1, o1Prep) })
			o1StdCtx := func() any { if ((!(o1Prep == nil)) && (alLen(nth(2, o1Prep)) > 0)) { return []any{nth(2, o1Prep), nth(3, o1Prep), nth(4, o1Prep), nil, nil} }; return nil }()
			o1RmvCtx := func() any { if alTruthy(hasRc) { return []any{nth(2, o1Prep), nth(3, o1Prep), nth(4, o1Prep), true, nth(5, o1Prep)} }; return nil }()
			wopts := func() any { if (o1StdCtx == nil) { return []any{preJitP, prof, inlineP, pureClo, bcloArg, target} }; return []any{preJitP, prof, inlineP, pureClo, bcloArg, target, o1StdCtx} }()
			woptsRc := func() any { if (o1RmvCtx == nil) { return wopts }; return []any{preJitP, prof, inlineP, pureClo, bcloArg, target, o1RmvCtx} }()
			kUser := xaListLen(uChunks)
			if alTruthy(preJitP) {
				uTasks := xaAirM4bMkDefTasks(uChunks, 0, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, alSym("def"), nil)
				topTask := func() any {
					if (topDefs == nil) {
						return nil
					} else {
						return alCons(alSym("def"), []any{
							kUser,
							(id0 + ((kUser + 1) * 10000000)),
							((kUser + 1) * 1000000),
							topDefs,
							cmodw,
							fnSigs,
							fnLblMap0,
							topFn,
							wopts,
						})
					}
				}()
				return xaAirM4bFinishUnifiedJit(cmodp, topFn, uTasks, topTask, kUser, id0, chk)
			} else {
				uTasks := func() any { if alTruthy(hasRc) { return alCons([]any{0, (id0 + 10000000), 1000000, alHead(uChunks), cmodw, fnSigs, fnLblMap0, topFn, woptsRc}, xaAirM4bMkDefTasks(alTail(uChunks), 1, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, nil, nil)) }; return xaAirM4bMkDefTasks(uChunks, 0, id0, cmodw, fnSigs, fnLblMap0, topFn, wopts, nil, nil) }()
				hasTop := (!(topDefs == nil))
				allTasks := xaAirListToVec(
					func() any {
						if alTruthy(hasTop) {
							return xaAppendFast(
								uTasks,
								[]any{
									[]any{
										kUser,
										(id0 + ((kUser + 1) * 10000000)),
										((kUser + 1) * 1000000),
										topDefs,
										cmodw,
										fnSigs,
										fnLblMap0,
										topFn,
										wopts,
									},
								},
							)
						} else {
							return uTasks
						}
					}(),
				)
				wave := xaAirM4bPmapDefBclo(allTasks, chk)
				rawVec := alHead(wave)
				bcloTbl := alTail(wave)
				topRaw := func() any { if alTruthy(hasTop) { return alAt(rawVec, kUser) }; return nil }()
				unp0 := xaAirM4bUnpackFusedLoop(
					rawVec,
					0,
					kUser,
					nil,
					preJitP,
					map[any]any{},
					nil,
					map[any]any{},
					nil,
					0,
				)
				unp := func() any {
					if (topRaw == nil) {
						return unp0
					} else {
						tUnp := xaAirM4bUnpackFusedLoop(
							[]any{topRaw},
							0,
							1,
							nil,
							nth(1, unp0),
							map[any]any{},
							nil,
							map[any]any{},
							nil,
							nth(4, unp0),
						)
						tj := nth(1, tUnp)
						tb := func() any { if alTruthy(tj) { return nil }; return xaAirM4bMergeBclos(nth(2, tUnp), nth(2, unp0)) }()
						tr := func() any { if alTruthy(tj) { return nil }; return xaAppendFast(nth(3, tUnp), nth(3, unp0)) }()
						return []any{nth(0, unp0), tj, tb, tr, nth(4, tUnp)}
					}
				}()
				userResVec := nth(0, unp)
				topCres := func() any { if (topRaw == nil) { return nil }; return nth(0, topRaw) }()
				jitChunks := nth(1, unp)
				chunkBclos := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bFilterBclos(nth(2, unp), bcloTbl, nil) }()
				uRefs := nth(3, unp)
				qsRoots := xaAirM4bQsRoots(nth(4, unp))
				cmodBclos := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bCmodBclosTbl(cmodp, bcloTbl) }()
				bcloRefs0 := func() any { if alTruthy(jitChunks) { return nil }; return xaAirM4bMergeBclos(chunkBclos, cmodBclos) }()
				usesJitP := alOr(jitChunks, func() any { return xaAirM4bAnyFullRuntimeRefP(bcloRefs0) })
				jitNoteP := xaAirM4bJitNoteP(usesJitP, cmodp)
				cmodRt0 := xaCmodUpd(cmodp, _id, (id0 + ((kUser + 3) * 10000000)))
				s2 := xaAirM4bStage2RtPrepTbl(
					uRefs,
					cmodRt0,
					usesJitP,
					bcloRefs0,
					qsRoots,
					jitNoteP,
					nil,
					true,
					bcloTbl,
				)
				cmod0d := nth(0, s2)
				sst2 := nth(1, s2)
				bcloRefs := nth(2, s2)
				jitSyms := nth(3, s2)
				pos0 := alHead(sst2)
				pad0 := func() any { if alTruthy(xaCmodO2P(cmod0d)) { return xaAlign32Pad(pos0) }; return 0 }()
				pos0a := alWrap((pos0 + pad0))
				acc0a := xaPushNops(pad0, nth(2, sst2))
				fpr := xaParMergeChunksOpts(
					userResVec,
					0,
					cmod0d,
					4194304,
					pos0a,
					nth(1, sst2),
					acc0a,
					xaCmodXcmcold(cmod0d),
					xaCmodXcmsyms(cmod0d),
					xaCmodXcmsymord(cmod0d),
					xaCmodXcmstrs(cmod0d),
					xaCmodXcmstrord(cmod0d),
					xaCmodXcmbigs(cmod0d),
					xaCmodXcmbigord(cmod0d),
					xaCmodXcmquos(cmod0d),
					xaCmodXcmdata(cmod0d),
					true,
				)
				cmod1a := xaCmodUpd(alHead(fpr), _code, nil)
				cmod1 := func() any { if (topCres == nil) { return cmod1a }; return xaAirMergeChunkCmod(topCres, cmod1a) }()
				sst3 := alTail(fpr)
				iq := xaAirM4bCompileInitProgramQs(cmod1, topFn, sst3)
				ipr := alHead(iq)
				modf := alHead(ipr)
				sstf0 := alTail(ipr)
				sstf := func() any { if (topCres == nil) { return sstf0 }; return xaAirAppendChunkCode(topCres, 4194304, sstf0) }()
				bcloRefsF := func() any { if alTruthy(usesJitP) { return bcloRefs }; return xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl)) }()
				udata := xaAirM4bUserDataQs(modf, alTail(iq))
				rtdata := xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl)
				return xaDwarfFinishElf(
					modf,
					sstf,
					rtdata,
					udata,
					func() any { if alTruthy(jitNoteP) { return alCat("M4B_X64_", "JIT_V01") }; return nil }(),
				)
			}
		}
	} else if alTruthy(wpP) {
		return xaAirM4bWproofRoute(cmod0, topFn, prof, chk)
	} else {
		lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
		hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
		return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, nil, chk)
	}
}

// Optimize the shared AIR-H module, then generate its runtime, user code, and ELF data.
func xaAirM4bFinishHmod(cmod0 any, topFn any, prof any, inlineP any, noInl any, hmod any) any {
	return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, nil, nil)
}

// Verify the fully optimized module before emission and request post-RA checks for every user function.
func xaAirM4bFinishHmodIr(cmod0 any, topFn any, prof any, inlineP any, noInl any, hmod any, verifyIr any) any {
	return xaAirM4bFinishHmodChk(cmod0, topFn, prof, inlineP, noInl, hmod, verifyIr, nil)
}

// Order-preserving small-module M4b backend overlapping `chk`, `bclo-tbl`, `kd-seeds`, and per-function AIR opt waves.
// local
func xaAirM4bFinishHmodChk(cmod0 any, topFn any, prof any, inlineP any, noInl any, hmod any, verifyIr any, chk any) any {
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	hfuncs0 := xaAirModFuncs(hmod)
	modData := xaAirModData(hmod)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	hfuncs1 := func() any { if alTruthy(inlineP) { return xaAirOptHInlineM4bFns(hfuncs0, xaAirOptHInlineBuildDataKinds(modData, map[any]any{})) }; return hfuncs0 }()
	hmod1 := func() any { if alTruthy(inlineP) { return xaAirMkMod(xaAirModName(hmod), modData, hfuncs1, xaAirModAttrs(hmod)) }; return hmod }()
	o0P := alEq(noInl, alSym("o0"))
	parSmall := ((!alTruthy(o0P)) &&
		(verifyIr == nil) &&
		(xaCmodSandboxP(cmod0) == nil) &&
		(xaListLen(hfuncs1) >= 4))
	optRes := func() any {
		if alTruthy(parSmall) {
			return xaAirM4bOptHmodParSmall(
				hmod1,
				alOr(inlineP, func() any { return noInl }),
				xaCmodO2P(cmod0),
				chk,
			)
		} else {
			_c := xaAirRunDeferredChk(chk)
			return alCons(xaAirOptCompileHmodOpts(o0P, hmod1, alOr(inlineP, func() any { return noInl })), nil)
		}
	}()
	lmod0 := alHead(optRes)
	lfuncs0 := xaAirModFuncs(lmod0)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs0, fnLblMap0, 0)
	cmod0b := xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs0, fnLblMap, topFn, cmod0))
	lmod0b := func() any {
		if (prof == nil) {
			return lmod0
		} else {
			return xaAirMkMod(
				xaAirModName(lmod0),
				xaAirModData(lmod0),
				xaAirAttachProfFidsLoop(lfuncs0, xaCmodXcmfuns(cmod0b), topFn, nil),
				xaAirModAttrs(lmod0),
			)
		}
	}()
	bcloTbl := func() any { if (alTail(optRes) == nil) { return xaAirRtBcloTable() }; return alTail(optRes) }()
	bcloRefs0 := xaAirM4bCollectBcloRefsTbl(lmod0b, cmod0b, bcloTbl)
	usesJitP := xaAirM4bModUsesJitP(lmod0b, bcloRefs0)
	lmod := func() any { if ((!alTruthy(usesJitP)) && (xaCmodSandboxP(cmod0b) == nil)) { return xaAirOptNoSb2Mod(lmod0b) }; return lmod0b }()
	_verify := func() any { if alTruthy(verifyIr) { return xaAirM4bVerifyUser(lmod) }; return true }()
	jitNoteP := xaAirM4bJitNoteP(usesJitP, cmod0b)
	s2 := xaAirM4bStage2RtOptsTbl(lmod, cmod0b, usesJitP, bcloRefs0, jitNoteP, bcloTbl)
	cmod0d := nth(0, s2)
	sst2 := nth(1, s2)
	bcloRefs := nth(2, s2)
	jitSyms := nth(3, s2)
	ipr := func() any { if alTruthy(verifyIr) { return xaAirM4bStage3Verified(xaAirModFuncs(lmod), fnLblMap, dataMap, cmod0d, topFn, sst2) }; return xaAirM4bStage3Compile(xaAirModFuncs(lmod), fnLblMap, dataMap, cmod0d, topFn, sst2) }()
	modf := alHead(ipr)
	sstf := alTail(ipr)
	bcloRefsF := func() any { if alTruthy(usesJitP) { return bcloRefs }; return xaAirM4bMergeBclos(bcloRefs, xaAirM4bCmodBclosTbl(modf, bcloTbl)) }()
	udata := xaBuildUserDataPooled(modf)
	rtdata := xaAirM4bRtDataForLiveTbl(bcloRefsF, jitSyms, usesJitP, sstf, udata, bcloTbl)
	return xaDwarfFinishElf(
		modf,
		sstf,
		rtdata,
		udata,
		func() any { if alTruthy(jitNoteP) { return alCat("M4B_X64_", "JIT_V01") }; return nil }(),
	)
}

// Emit checked functions and top-level initialization in the same order as the stock ELF path.
// Compile user AIR-L functions with the verified single-threaded IR pipeline, returning `(list modf sstf user-irs pre-init)`.
// local
func xaAirM4bStage3VerifiedIrs(funcs any, fnLblMap any, dataMap any, cmod any, topFn any, sst any) any {
	split := xaAirSplitTopFn(funcs, topFn, xaCmodXcmfuns(cmod), nil, nil)
	tgt := xaAirRaTargetX64()
	user := xaObjX64CompileFnsTdIr(alHead(split), fnLblMap, dataMap, cmod, tgt, nil, true, nil)
	top := xaObjX64CompileFnsTdIr(alTail(split), fnLblMap, dataMap, alHead(user), tgt, nil, true, nil)
	init := xaAirM4bCompileInitProgram(alHead(top), topFn, xaAirStreamIrs(alTail(user), sst))
	return []any{
		alHead(init),
		xaAirStreamIrs(alTail(top), alTail(init)),
		xaAppendFast(alTail(user), alTail(top)),
		alHead(top),
	}
}

// local
func xaAirM4bStage3Verified(funcs any, fnLblMap any, dataMap any, cmod any, topFn any, sst any) any {
	r := xaAirM4bStage3VerifiedIrs(funcs, fnLblMap, dataMap, cmod, topFn, sst)
	return alCons(nth(0, r), nth(1, r))
}

// A distinct native ELF entry prevents older compilers from silently accepting a verified build request.
// !caps: (!jit !io !fs-ro !try)
func xaCompileAirElfVerified(forms any, capsStr any, shk any, prof any, pure any, o2 any, contracts any, traceFn any, a64 any, dbg any) any {
	if (xaCliVerifyIrP() == nil) {
		panic("Missing --verify-ir for the verified ELF entry")
	} else if (alTruthy(a64) && alTruthy(dbg)) {
		return xaCompileAirA64ElfDbg(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, dbg)
	} else if alTruthy(a64) {
		return xaBeA64BuildElfFromAirOpts(forms, capsStr, shk, prof, pure, o2, contracts, traceFn)
	} else if alTruthy(dbg) {
		return xaCompileAirM4bElfDbg(forms, capsStr, shk, prof, pure, o2, contracts, traceFn, dbg)
	} else {
		return xaCompileAirM4bElfFullProf(forms, capsStr, shk, prof, pure, o2, contracts, traceFn)
	}
}

// Default-option M4b build (no profiling, contracts, or tracing).
// !caps: (!jit !io !try)
func xaCompileAirM4bElfFull(forms any, capsStr any, shk any, pure any, o2 any) any {
	return xaCompileAirM4bElfFullProf(forms, capsStr, shk, nil, pure, o2, nil, nil)
}

// Compile forms at `-O0` (fast dev compile: skips AIR-H/AIR-L optimization passes) into a packed M4b ELF64 binary.
// !caps: (!jit !io !try)
func xaCompileAirM4bElfO0(forms any) any {
	cmod := xaAirPrepCmodOpts(forms, "all", true, nil, true, nil, nil, nil, true)
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod), 0)
	lr := xaAirLLowerModCmodOpts(cmod, topFn, []any{"module", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	return xaAirM4bFinishHmodChk(cmod, topFn, nil, nil, alSym("o0"), hmod, xaCliVerifyIrP(), nil)
}

// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary.
// !caps: (!jit !io !try)
func xaCompileAirM4bElfPacked(forms any) any {
	return xaCompileAirM4bElfFull(forms, "all", true, true, nil)
}

// Compile forms at `-O2` into a packed shaken M4b AIR-runtime ELF64 binary (the `alien -O2` build).
// !caps: (!jit !io !try)
func xaCompileAirM4bElfO2(forms any) any {
	return xaCompileAirM4bElfFull(forms, "all", true, true, true)
}

// Compile forms into a packed shaken M4b AIR-runtime ELF64 binary with runtime `requires`/`ensures` checks enabled.
// !caps: (!jit !io !try)
func xaCompileAirM4bElfContracts(forms any) any {
	return xaCompileAirM4bElfFullProf(forms, "all", true, nil, true, nil, true, nil)
}

// `-O2` twin of `xa-compile-air-m4b-elf-contracts` (runtime contract checks on the `-O2` build).
// !caps: (!jit !io !try)
func xaCompileAirM4bElfContractsO2(forms any) any {
	return xaCompileAirM4bElfFullProf(forms, "all", true, nil, true, true, true, nil)
}

// Compile the trusted `tools/xa_eval_ext.aln` evaluator into a packed M4b ELF64 binary with the host actor stash ops
// (`__xa_recv_stash_take` / `__xa_recv_stash_put`) admitted; every other source keeps rejecting them.
// !caps: (!jit !io !try)
func xaCompileAirM4bElfEval(forms any) any {
	tcMode := func() any {
		if alTruthy(xaCliNoTypecheckP()) {
			return true
		} else if alTruthy(xaCliStrictTypesP()) {
			return alSym("strict")
		} else {
			return nil
		}
	}()
	return xaCompileAirM4bCmodElf(
		xaAirPrepCmodCore(forms, "all", true, nil, true, nil, nil, nil, true, tcMode, nil, true, nil),
		nil,
	)
}

// Compile forms into a hex-encoded M4b AIR-runtime ELF64 binary (string <= 32 MiB, or chunk list > 32 MiB).
// !caps: (!jit !io !try)
func xaCompileAirM4bElf(forms any) any {
	packed := xaCompileAirM4bElfPacked(forms)
	return xaChunksToHexSafe(alTail(packed))
}

// Portable `--compile-daemon` prefix hook (looked up by name by `rt_cli_run_comp_daemon`): M4b builds need
// no prebuilt runtime prefix, so the cached per-daemon prefix is nil.
func xaDaemonPrefix() any {
	return nil
}

// Portable `--compile-daemon` compile hook: build one packed, shaken M4b x86-64 ELF64 per request (the
// prefix is unused).
// !caps: (!jit !io !try)
func xaDaemonCompile(forms any, _pfx any) any {
	return xaCompileAirM4bElfPacked(forms)
}

// Resolve stub `(name . kind)` pairs against the final label table `tbl` into `(name kind start-va nil)`.
// local
func xaM4bImgStubs(pairs any, tbl any, acc any) any {
	if (pairs == nil) {
		return acc
	} else {
		nm := alHead(alHead(pairs))
		va := xaLblGetVal(nm, tbl)
		return xaM4bImgStubs(
			alTail(pairs),
			tbl,
			func() any { if numberp(va) { return alCons([]any{nm, alSym("stub"), va, nil}, acc) }; return acc }(),
		)
	}
}

// Resolve linked runtime routine names in `[4194496, code-end-va)` against `tbl` and the whole-runtime `fpre` table.
// local
func xaM4bImgRts(rnames any, fpre any, tbl any, codeEndVa any, seen any, acc any) any {
	if (rnames == nil) {
		return acc
	} else {
		nm := alHead(rnames)
		va := xaLblGetVal(nm, tbl)
		if (numberp(va) && (va >= 4194496) && (va < codeEndVa) && (!(alHas(seen, nm)))) {
			return xaM4bImgRts(
				alTail(rnames),
				fpre,
				tbl,
				codeEndVa,
				alPut(seen, nm, true),
				alCons([]any{nm, alSym("rt"), va, (!(xaSbGetVal(nm, fpre) == nil))}, acc),
			)
		} else {
			return xaM4bImgRts(alTail(rnames), fpre, tbl, codeEndVa, seen, acc)
		}
	}
}

// Resolve user AIR-L functions against `fn-lbl-map` and `tbl` into `(lbl 'user start-va air-name)`.
// local
func xaM4bImgUsers(lfuncs any, fnLblMap any, tbl any, seen any, acc any) any {
	if (lfuncs == nil) {
		return acc
	} else {
		nm := xaAirFnName(alHead(lfuncs))
		ent := alGet(fnLblMap, nm)
		lbl := func() any { if pairp(ent) { return alHead(ent) }; return nil }()
		va := func() any { if stringp(lbl) { return xaLblGetVal(lbl, tbl) }; return nil }()
		if (numberp(va) && (!(alHas(seen, lbl)))) {
			return xaM4bImgUsers(
				alTail(lfuncs),
				fnLblMap,
				tbl,
				alPut(seen, lbl, true),
				alCons([]any{lbl, alSym("user"), va, nm}, acc),
			)
		} else {
			return xaM4bImgUsers(alTail(lfuncs), fnLblMap, tbl, seen, acc)
		}
	}
}

// Collect all top-level tiled items (stubs, runtime routines, user functions, `xa_init_program`) for `(rt-air-v1 ...)`.
// local
func xaM4bImgCollectItems(trampIr any, stubIr any, rtKeptMap any, lfuncs any, fnLblMap any, fpre any, tbl any, codeEndVa any) any {
	s0 := xaM4bIrTopLabels(trampIr, alSym("stub"), map[any]any{}, nil)
	s1 := xaM4bIrTopLabels(stubIr, alSym("stub"), alHead(s0), alTail(s0))
	s2 := func() any { if numberp(xaLblGetVal("xa_init_program", tbl)) { return alCons(alCons("xa_init_program", alSym("stub")), alTail(s1)) }; return alTail(s1) }()
	seen1 := alPut(alHead(s1), "xa_init_program", true)
	a0 := xaM4bImgStubs(s2, tbl, nil)
	rnames := func() any { if (rtKeptMap == nil) { return nil }; return mapKeys(rtKeptMap) }()
	a1 := xaM4bImgRts(rnames, fpre, tbl, codeEndVa, seen1, a0)
	return xaM4bImgUsers(lfuncs, fnLblMap, tbl, seen1, a1)
}

// Compile `forms` to a verified production M4b x86-64 ELF at `elf-path` and write its matching `(rt-air-v1 ...)`
// AIR-H/AIR-L/MIR verification dump to `dump-path` for offline `alien-ir-verify --image` verification.
// !caps: (!fs-rw !jit !io !try)
func xaDumpAirM4bImageTo(forms any, elfPath any, dumpPath any, o2 any) any {
	cmod0 := xaXaoCmodFpContract(xaAirPrepCmodOpts(forms, "all", true, nil, true, o2, nil, nil, true))
	topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
	fnLblMap0 := xaAirBuildFnLblMap(cmod0, topFn)
	lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	lmod := xaAirOptCompileHmod(nil, hmod)
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
	cmod0b := xaAirPreinternDataLoop(modData, xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0))
	_verify := xaAirM4bVerifyUser(lmod)
	bcloRefs0 := xaAirRtCollectBcloRefs(lmod, cmod0b)
	bcloTbl := xaAirRtBcloTable()
	index := xaCompTmplIndex(xaAirM4bTmplTexts())
	uRefs := xaAirRtShakeScanModFns(lfuncs, nil)
	qRoots := xaAirM4bModInitRoots(lfuncs, modData)
	raw := xaAirM4bSelectRtRawPrep(uRefs, cmod0b, nil, bcloRefs0, qRoots, bcloTbl, index, nil, true)
	cliMainP := xaAirM4bMainExportP(cmod0b)
	trampIr := xaAirM4bTrampolineIrMask((xaAirM4bTrampMaskFromKept(cliMainP, nth(4, raw), uRefs, bcloRefs0) | func() any { if alTruthy(o2) { return 8192 }; return 0 }()))
	stubIr := xaAirM4bNonjitStubsIr(nth(4, raw))
	sst1a := xaStreamAddIr(trampIr, 4194304, xaStreamNew(xaElfCodeOff(), nil))
	sst1 := func() any { if (stubIr == nil) { return sst1a }; return xaStreamAddIr(stubIr, 4194304, sst1a) }()
	rpr := xaAirParLowerCompileRt(
		nth(1, raw),
		"x86-64",
		nth(2, raw),
		bcloTbl,
		nth(0, raw),
		nth(3, raw),
		nil,
		cmod0b,
		sst1,
		index,
	)
	sst2a := nth(1, rpr)
	sst2 := []any{
		alHead(sst2a),
		xaM4bApplyZeroStubLbls(xaAirRtZeroStubAlts(), nth(1, sst2a)),
		nth(2, sst2a),
	}
	bcloRefs := func() any {
		if pairp(nth(5, raw)) {
			return xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromLists(nth(2, rpr), alHead(nth(5, raw))))
		} else {
			return xaAirM4bMergeBclos(
				bcloRefs0,
				xaAirRtBcloRefsFromFnLists(nth(2, rpr), nth(0, raw), nil, bcloTbl),
			)
		}
	}()
	ipr3 := xaAirM4bStage3VerifiedIrs(lfuncs, fnLblMap, dataMap, nth(0, rpr), topFn, sst2)
	modf := nth(0, ipr3)
	sstf := nth(1, ipr3)
	userIrs := nth(2, ipr3)
	preInit := nth(3, ipr3)
	initQuos := reverse(xaCmodXcmquos(preInit))
	initArgs := []any{
		xaCmodXcmid(preInit),
		topFn,
		(!(xaCmodXcmtops(preInit) == nil)),
		reverse(xaCmodXcmsymord(preInit)),
		reverse(xaCmodXcmbigord(preInit)),
		func() any { if (initQuos == nil) { return nil }; return reverse(xaCmodXcmstrord(preInit)) }(),
		initQuos,
	}
	jtblM := xaM4bJtblsToMap(
		xaDumpAirMirExtractJtbls(xaCmodXcmdata(modf), nil, nil, map[any]any{}, nil),
		map[any]any{},
	)
	bcloRefsF := xaAirM4bMergeBclos(bcloRefs, xaAirRtCollectBcloRefs(nil, modf))
	udata := xaBuildUserDataPooled(modf)
	rtdata := xaAirM4bRtDataForLive(bcloRefsF, nil, nil, sstf, udata)
	bsssize := 0
	parts := xaStreamFinishElfParts(sstf, rtdata, udata, bsssize, nil)
	elfBytes := xaChunksToBytes(alTail(alAt(parts, 0)))
	_welf := xaObjWriteFile(elfPath, elfBytes)
	tbl3 := alAt(parts, 1)
	fpre := xaBeX64FpxUserTable()
	rawItems := xaM4bImgCollectItems(
		trampIr,
		stubIr,
		nth(4, raw),
		lfuncs,
		fnLblMap,
		fpre,
		tbl3,
		alWrap((4194304 + alAt(parts, 2))),
	)
	coreRoots := xaAirRtCompactCoreRoots()
	errRoots := xaAirM4bTmplErrRoots(coreRoots, nil)
	ctx := []any{
		alSym("rt-air-ctx"),
		elfBytes,
		tbl3,
		alAt(parts, 2),
		alAt(parts, 3),
		alAt(parts, 4),
		alAt(parts, 5),
		bcloRefsF,
		nil,
		rtdata,
		udata,
		bsssize,
		rawItems,
		coreRoots,
		errRoots,
		nil,
		nth(2, sstf),
		userIrs,
		initArgs,
	}
	smir := xaM4bFmtUserMirIrs(userIrs, lfuncs, fnLblMap, jtblM, xaCmodXcmdata(modf), alCons("(\n", nil))
	dump := xaCat5(
		xaCat5(
			"(",
			xaBeX64MirDumpRoot(),
			func() any { if alTruthy(o2) { return " \"air-m4b-o2\"" }; return " \"air-m4b\"" }(),
			"\n",
			xaAirPrintMod(hmod),
		),
		"\n",
		xaAirPrintMod(lmod),
		"\n",
		xaCat3(smir, xaBeX64MirDumpRtAir(ctx), ")\n"),
	)
	writeFile(dumpPath, dump)
	return "OK"
}

// Match `(l.and (l.shl x 3) (i 8*m))` with `0 <= 8*m <= 0x7ffffff8` and `x : i64`, returning `(list 'and-shl3 x m)` or nil.
func xaAirOptLMatchAndShl3(a0 any, a1 any, ca any, cb any, defM any, valtbl any) any {
	vop := func() any {
		if ((!(cb == nil)) && alEq(xaAirVOpTag(a0), alSym("var"))) {
			return a0
		} else if ((!(ca == nil)) && alEq(xaAirVOpTag(a1), alSym("var"))) {
			return a1
		} else {
			return nil
		}
	}()
	kv := func() any {
		if ((!(cb == nil)) && alEq(xaAirVOpTag(a0), alSym("var"))) {
			return alTail(cb)
		} else if ((!(ca == nil)) && alEq(xaAirVOpTag(a1), alSym("var"))) {
			return alTail(ca)
		} else {
			return nil
		}
	}()
	d := func() any { if (vop == nil) { return nil }; return alGet(defM, xaAirVOpArg1(vop)) }()
	if (pairp(d) &&
		alEq(alHead(d), alSym("shl")) &&
		(nth(2, d) == 3) &&
		numberp(kv) &&
		(!f64p(kv)) &&
		(kv >= 0) &&
		(kv <= 2147483640) &&
		(alMod(kv, 8) == 0) &&
		alEqual(alStr(xaAirVOpType(nth(1, d), valtbl)), "i64")) {
		return []any{alSym("and-shl3"), nth(1, d), alShr(kv, 3)}
	} else {
		return nil
	}
}

// Match `(l.eq/l.ne v 0)` where `v` was defined by `(l.and (l.shl x 3) (i 8*m))`, returning `(list x m)` or nil.
func xaAirOptLMatchCmpAndShl3(opstr any, a0 any, a1 any, ca any, cb any, defM any) any {
	if (alEqual(opstr, "l.eq") || alEqual(opstr, "l.ne")) {
		vop := func() any {
			if ((!(cb == nil)) && (alTail(cb) == 0) && alEq(xaAirVOpTag(a0), alSym("var"))) {
				return a0
			} else if ((!(ca == nil)) && (alTail(ca) == 0) && alEq(xaAirVOpTag(a1), alSym("var"))) {
				return a1
			} else {
				return nil
			}
		}()
		d := func() any { if (vop == nil) { return nil }; return alGet(defM, xaAirVOpArg1(vop)) }()
		if (pairp(d) && alEq(alHead(d), alSym("and-shl3"))) {
			return []any{nth(1, d), nth(2, d)}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Resolves an AIR-L i64 operand to a known integer constant from `'imm-i`, intra-block `ci64-m`, or a cross-block
// SSA `(l.add (imm-i k) (imm-i 0))` constant definition (valid everywhere in SSA scope).
func xaAirOptLOpConstI64X(opnd any, ci64M any, valtbl any, blocks any) any {
	c0 := xaAirOptLOpConstI64(opnd, ci64M)
	if (!(c0 == nil)) {
		return c0
	} else if (alEq(xaAirVOpTag(opnd), alSym("var")) && (!(valtbl == nil)) && (!(blocks == nil))) {
		site := xaAirOptLicmSite(xaAirVOpArg1(opnd), valtbl, blocks)
		dins := func() any { if (site == nil) { return nil }; return nth(1, site) }()
		if ((!(dins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(dins)), "l.add")) {
			da := xaAirInstArgs(dins)
			if (pairp(da) &&
				pairp(alTail(da)) &&
				(alTail(alTail(da)) == nil) &&
				alEq(xaAirVOpTag(nth(0, da)), alSym("imm-i")) &&
				alEq(xaAirVOpTag(nth(1, da)), alSym("imm-i")) &&
				(xaAirVOpArg1(nth(1, da)) == 0)) {
				return alCons(true, xaAirVOpArg1(nth(0, da)))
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

// Folds trivial zero-operand `l.{add,sub,mul}.ovf` identities (never overflows) and propagates `tag0`.
func xaAirOptLSrOverflow(insts []any, i int64, n int64, valtbl any, blocks any, tag0M any, ci64M any, cb1M any, notB1M any, defM any, subst any, ext1 any, tmpId any, acc any, chg any, accKeep any, nchgKeep any, opstr any, args any, d0 any, dsts any, ins any, fit61M any, allocM any, fstore1 any) any {
	a0 := nth(0, args)
	a1 := nth(1, args)
	ca := xaAirOptLOpConstI64X(a0, ci64M, valtbl, blocks)
	cb := xaAirOptLOpConstI64X(a1, ci64M, valtbl, blocks)
	d1 := func() any { if (pairp(dsts) && pairp(alTail(dsts))) { return xaAirVDstName(nth(1, dsts)) }; return nil }()
	isMul0 := ((!(d1 == nil)) &&
		alEqual(opstr, "l.mul.ovf") &&
		(((!(ca == nil)) && (alTail(ca) == 0)) || ((!(cb == nil)) && (alTail(cb) == 0))))
	add0Op := func() any {
		if (d1 == nil) {
			return nil
		} else if (alEqual(opstr, "l.add.ovf") && (!(ca == nil)) && (alTail(ca) == 0)) {
			return a1
		} else if ((alEqual(opstr, "l.add.ovf") || alEqual(opstr, "l.sub.ovf")) &&
			(!(cb == nil)) &&
			(alTail(cb) == 0)) {
			return a0
		} else {
			return nil
		}
	}()
	if alTruthy(isMul0) {
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			alPut(tag0M, d0, true),
			alPut(ci64M, d0, 0),
			alPut(cb1M, d1, alSym("false")),
			notB1M,
			defM,
			alPut(subst, d0, []any{alSym("imm-i"), 0}),
			[]any{alPut(fit61M, d0, true), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else if (!(add0Op == nil)) {
		cr := xaAirOptLCopyToOp(d0, add0Op, "i64", valtbl, tag0M, ci64M, defM, fit61M, subst)
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			nth(1, cr),
			nth(2, cr),
			alPut(cb1M, d1, alSym("false")),
			notB1M,
			nth(3, cr),
			nth(0, cr),
			[]any{nth(4, cr), allocM, fstore1},
			tmpId,
			xaAirOptLSrAcc(insts, i, ins, acc, chg, true),
			true,
		)
	} else {
		t0A := xaAirOptLOpTag0P(a0, tag0M)
		t0B := xaAirOptLOpTag0P(a1, tag0M)
		isT0 := func() any { if alEqual(opstr, "l.mul.ovf") { return alOr(t0A, func() any { return t0B }) }; return alAnd(t0A, func() any { return t0B }) }()
		ntag0 := func() any { if alTruthy(isT0) { return alPut(tag0M, d0, true) }; return tag0M }()
		return xaAirOptLSrInsts(
			insts,
			alWrap((i + 1)),
			n,
			valtbl,
			blocks,
			ntag0,
			ci64M,
			cb1M,
			notB1M,
			defM,
			subst,
			ext1,
			tmpId,
			accKeep,
			nchgKeep,
		)
	}
}

// True when operand `opnd` is an immediate or a variable defined in a different block than `dst-nm` (LICM candidate).
func xaAirOptLDiffBlkP(opnd any, dstNm any, valtbl any) any {
	tg := xaAirVOpTag(opnd)
	if alEq(tg, alSym("imm-i")) {
		return true
	} else if (!(alEq(tg, alSym("var")))) {
		return nil
	} else {
		de := func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, dstNm) }()
		oe := func() any { if (valtbl == nil) { return nil }; return alGet(valtbl, xaAirVOpArg1(opnd)) }()
		return (pairp(de) &&
			pairp(oe) &&
			numberp(nth(3, de)) &&
			numberp(nth(3, oe)) &&
			(!(nth(3, de) == nth(3, oe))))
	}
}

// True when `opnd` is an `l.sar(l.select)` arm eligible for shift distribution (immediate, outer-block var, or
// `(l.val.bits x)` where `x` lives in an outer block, so CSE + LICM hoist the distributed shifts out of loops).
func xaAirOptLSarSelArmP(opnd any, dstNm any, defM any, valtbl any) any {
	if alTruthy(xaAirOptLDiffBlkP(opnd, dstNm, valtbl)) {
		return true
	} else if alEq(xaAirVOpTag(opnd), alSym("var")) {
		d := alGet(defM, xaAirVOpArg1(opnd))
		return alAnd(
			pairp(d),
			func() any {
				return alAnd(
					alEq(alHead(d), alSym("val-bits")),
					func() any {
						return xaAirOptLDiffBlkP(nth(1, d), dstNm, valtbl)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Extracts the unwrapped tag0 `i64` operand `w` when `opnd` is a var defined by `(l.fix.word w)` with `w` tag0, else nil.
func xaAirOptLFixwordTag0(opnd any, defM any, tag0M any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")))) {
		return nil
	} else {
		d := alGet(defM, xaAirVOpArg1(opnd))
		if (pairp(d) && alEq(alHead(d), alSym("fix-word")) && alTruthy(xaAirOptLOpTag0P(nth(1, d), tag0M))) {
			return nth(1, d)
		} else {
			return nil
		}
	}
}

// Extracts exact singleton integer `(range k k)` from a fact list when `k` fits a 61-bit fixnum, else nil.
func xaAirOptLRangeSingleton(fs any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		pairp(alTail(alTail(alHead(fs)))) &&
		alTruthy(func() any {
			lo := nth(1, alHead(fs))
			hi := nth(2, alHead(fs))
			return alAnd(
				numberp(lo),
				func() any {
					return alAnd(
						(!f64p(lo)),
						func() any {
							return alAnd(
								numberp(hi),
								func() any {
									return alAnd(
										(!f64p(hi)),
										func() any {
											return alAnd((lo == hi), func() any { return xaAirLFixnumFits(lo) })
										},
									)
								},
							)
						},
					)
				},
			)
		}())) {
		return nth(1, alHead(fs))
	} else {
		return xaAirOptLRangeSingleton(alTail(fs))
	}
}

// Extracts fixnum constant `k` when `opnd` is a `var` defined (possibly cross-block) by `(h.const (imm-i k))`, else nil.
func xaAirOptLHconstFix(opnd any, valtbl any, blocks any) any {
	if (!(alEq(xaAirVOpTag(opnd), alSym("var")) && (!(valtbl == nil)) && (!(blocks == nil)))) {
		return nil
	} else {
		site := xaAirOptLicmSite(xaAirVOpArg1(opnd), valtbl, blocks)
		dins := func() any { if (site == nil) { return nil }; return nth(1, site) }()
		if ((!(dins == nil)) && alEqual(xaAirOptLicmOpstr(xaAirInstOp(dins)), "h.const")) {
			da := xaAirInstArgs(dins)
			if (pairp(da) &&
				alEq(xaAirVOpTag(alHead(da)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(da))))) {
				return xaAirVOpArg1(alHead(da))
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Entry IV value B0 at the dispatch block: constant preheader fixnum word when known, else raw bits of entry operand.
func xaAirOptLoopB0Lp(lp any, iv any, dk any, ms any, fx_2 any) any {
	a0 := alGet(alVecRef(dk, 2), alVecRef(iv, 1))
	if alTruthy(alVecRef(iv, 2)) {
		kw := xaAirOptLoopPreB0Imm(lp, iv, fx_2)
		if (kw == nil) {
			return xaAirOptLoopEmit(ms, "lv_b0", "i64", "l.val.bits", []any{a0}, fx_2)
		} else {
			return alCons([]any{alSym("imm-i"), kw}, ms)
		}
	} else {
		return alCons(a0, ms)
	}
}

// Return the 0-based index of parameter named `pnm` in `ps`, or -1 if absent.
// local
func xaAirOptLoopB0Pidx(ps any, pnm any, idx int64) any {
	if (ps == nil) {
		return -1
	} else if alEqual(xaAirVParamName(alHead(ps)), pnm) {
		return idx
	} else {
		return xaAirOptLoopB0Pidx(alTail(ps), pnm, alWrap((idx + 1)))
	}
}

// Resolve constant tagged fixnum word `(* k 8)` from the loop preheader's edge argument for a tagged IV, else nil.
func xaAirOptLoopPreB0Imm(lp any, iv any, fx_2 any) any {
	hblk := alVecRef(alVecRef(fx_2, 0), alVecRef(lp, 0))
	pidx := xaAirOptLoopB0Pidx(xaAirBlkParams(hblk), alVecRef(iv, 1), 0)
	pblk := alVecRef(alVecRef(fx_2, 0), alVecRef(lp, 4))
	term := xaAirBlkTerm(pblk)
	targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
	hnm := alVecRef(lp, 5)
	eop := func() any { if (pidx < 0) { return nil }; return xaAirOptLoopFindEdgeArg(targs, hnm, pidx) }()
	if (eop == nil) {
		return nil
	} else {
		kv0 := xaAirOptLHconstFix(eop, alVecRef(fx_2, 2), alVecRef(fx_2, 0))
		kv := func() any {
			if (!(kv0 == nil)) {
				return kv0
			} else if (alEq(xaAirVOpTag(eop), alSym("var")) &&
				alTruthy(xaAirOptLValHasFixP(eop, alVecRef(fx_2, 2), alVecRef(fx_2, 0)))) {
				return xaAirOptLRangeSingleton(xaAirVValFacts(xaAirVOpArg1(eop), alVecRef(fx_2, 2)))
			} else {
				return nil
			}
		}()
		if (kv == nil) {
			return nil
		} else {
			return (kv * 8)
		}
	}
}

// Find the `idx`-th argument on the first `blk-ref` in `ops` targeting `hnm`, else nil.
// local
func xaAirOptLoopFindEdgeArg(ops any, hnm any, idx int64) any {
	if (ops == nil) {
		return nil
	} else if (pairp(alHead(ops)) &&
		alEq(alHead(alHead(ops)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(ops)), hnm)) {
		ea := nth(2, alHead(ops))
		if (idx < xaListLen(ea)) {
			return nth(idx, ea)
		} else {
			return nil
		}
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("sw-arm"))) {
		return xaAirOptLoopFindEdgeArg(alCons(nth(2, alHead(ops)), alTail(ops)), hnm, idx)
	} else {
		return xaAirOptLoopFindEdgeArg(alTail(ops), hnm, idx)
	}
}

// True when AIR-L instruction `ins` is strictly read-only and no-alloc/no-GC/no-call (eligible for PTW pure leaf).
// local
func xaAirPtwLeafInstOkP(ins any) any {
	op := xaAirPwfOp(ins)
	if (alEqual(op, "l.store") || alEqual(op, "l.storex")) {
		return nil
	} else if (alTruthy(xaAirPwfSafeInstP(ins)) || alTruthy(xaAirPtwOvfAluP(op))) {
		return true
	} else if alEqual(op, "call.rt") {
		rtn := xaAirVCalleeName(xaAirInstArgs(ins))
		return alOr(xaAirPtwTrapRtP(rtn), func() any { return xaAirPtwRoRtP(rtn) })
	} else {
		return nil
	}
}

// Scan AIR-L instructions `i..n-1` verifying every instruction satisfies `xa-air-ptw-leaf-inst-ok-p`.
// local
func xaAirPtwLeafInstsOkP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (!(alTruthy(xaAirPtwLeafInstOkP(xaAirVInstAt(insts, i))))) {
		return nil
	} else {
		return xaAirPtwLeafInstsOkP(insts, alWrap((i + 1)), n)
	}
}

// Scan AIR-L blocks `b..nb-1` verifying zero handlers, zero calls/tailcalls, and strictly read-only leaf instructions.
// local
func xaAirPtwLeafBlksOkP(blocks any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		if ((!(alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")))) &&
			(alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "switch") ||
				alEqual(top, "ret") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable")) &&
			alTruthy(xaAirPtwLeafInstsOkP(insts, 0, xaAirVNinsts(insts)))) {
			return xaAirPtwLeafBlksOkP(blocks, alWrap((b + 1)), nb)
		} else {
			return nil
		}
	}
}

// Collect finalized AIR-L pure read-only `nogc` leaf functions that PTW candidates may call without losing writability.
func xaAirPtwCollectLeafs(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		blks := xaAirFnBlocks(fn)
		nb := func() any { if vecp(blks) { return alLen(blks) }; return 0 }()
		ok := alAnd(
			(nb >= 1),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(at, "entry")))),
					func() any {
						return alAnd(
							(!(alTruthy(xaAirVHasAttrP(at, "acr-preempt")))),
							func() any {
								return alAnd(
									(!(alTruthy(xaAirVHasAttrP(at, "ffi-export")))),
									func() any {
										return alAnd(
											(!(alTruthy(xaAirVHasAttrP(at, "wproof-calls")))),
											func() any {
												return alAnd(
													(!(alTruthy(xaAirVHasAttrP(at, "prof-id")))),
													func() any {
														return alAnd(
															(!(alTruthy(xaAirVHasAttrP(at, "prof-fid")))),
															func() any {
																return alAnd(
																	(!(alTruthy(xaAirVHasAttrP(at, "trace")))),
																	func() any {
																		return xaAirPtwLeafBlksOkP(blks, 0, nb)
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
		return xaAirPtwCollectLeafs(
			alTail(fns),
			func() any { if alTruthy(ok) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Record constant-fixnum or `'vary` call arguments for non-self calls in AIR-H instructions `i..n-1`.
// local
func xaAirPwfPtwCaArgs(cn any, args any, idx any, cfix any, cam any) any {
	if (args == nil) {
		return cam
	} else {
		a := alHead(args)
		tg := xaAirVOpTag(a)
		kv := func() any {
			if (alEq(tg, alSym("imm-i")) && alTruthy(xaAirLFixnumFits(xaAirVOpArg1(a)))) {
				return alCons(true, xaAirVOpArg1(a))
			} else if alEq(tg, alSym("var")) {
				return alGet(cfix, xaAirVOpArg1(a))
			} else {
				return nil
			}
		}()
		key := alCat(cn, alCat("#", alStr(idx)))
		prev := alGet(cam, key)
		nv := func() any {
			if alEq(prev, alSym("vary")) {
				return alSym("vary")
			} else if (kv == nil) {
				return alSym("vary")
			} else if (prev == nil) {
				return kv
			} else if (pairp(prev) && (alTail(prev) == alTail(kv))) {
				return prev
			} else {
				return alSym("vary")
			}
		}()
		return xaAirPwfPtwCaArgs(cn, alTail(args), alWrap((idx + 1)), cfix, alPut(cam, key, nv))
	}
}

// Mark any `imm-sym` appearing in operand list `ops` (including nested `blk-ref` / `sw-arm` operands) as escaped.
// local
func xaAirPwfPtwEscOps(ops any, esc any) any {
	if (ops == nil) {
		return esc
	} else {
		a := alHead(ops)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("imm-sym")) {
			return xaAirPwfPtwEscOps(alTail(ops), alPut(esc, alStr(xaAirVOpArg1(a)), true))
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirPwfPtwEscOps(xaAppendFast(nth(2, a), alTail(ops)), esc)
		} else if (pairp(a) && alEq(alHead(a), alSym("sw-arm"))) {
			return xaAirPwfPtwEscOps(alCons(nth(2, a), alTail(ops)), esc)
		} else {
			return xaAirPwfPtwEscOps(alTail(ops), esc)
		}
	}
}

// Scan AIR-H instructions `i..n-1` of `caller`, tracking same-block `h.const` fixnums, escaping sym refs, and call args.
// local
func xaAirPwfPtwCaInsts(insts any, i any, n any, caller any, cfix any, esc any, cam any) any {
	if (i >= n) {
		return []any{cfix, esc, cam}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		dst := xaAirPwfDst(ins)
		if (alEqual(op, "h.const") &&
			(!(dst == nil)) &&
			pairp(args) &&
			alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
			alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(args))))) {
			return xaAirPwfPtwCaInsts(
				insts,
				alWrap((i + 1)),
				n,
				caller,
				alPut(cfix, dst, alCons(true, xaAirVOpArg1(alHead(args)))),
				esc,
				cam,
			)
		} else if alEqual(op, "h.clo.new") {
			return xaAirPwfPtwCaInsts(insts, alWrap((i + 1)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam)
		} else if alTruthy(xaAirVCallOpP(op)) {
			cn := xaAirVCalleeName(args)
			if stringp(cn) {
				e1 := xaAirPwfPtwEscOps(
					alTail(args),
					func() any { if alEqual(cn, caller) { return alPut(esc, cn, true) }; return esc }(),
				)
				c1 := xaAirPwfPtwCaArgs(cn, alTail(args), 0, cfix, cam)
				return xaAirPwfPtwCaInsts(insts, alWrap((i + 1)), n, caller, cfix, e1, c1)
			} else {
				return xaAirPwfPtwCaInsts(insts, alWrap((i + 1)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam)
			}
		} else {
			return xaAirPwfPtwCaInsts(insts, alWrap((i + 1)), n, caller, cfix, xaAirPwfPtwEscOps(args, esc), cam)
		}
	}
}

// Scan AIR-H blocks `b..nb-1` of `caller` for escaping refs and constant-fixnum call arguments (ignoring self-tailcalls).
// Threads SSA `cfix` across blocks so constant fixnums defined in dominating blocks resolve at downstream call sites.
// local
func xaAirPwfPtwCaBlks(blks any, b any, nb any, caller any, cfix any, esc any, cam any) any {
	if (b >= nb) {
		return alCons(esc, cam)
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		r := xaAirPwfPtwCaInsts(ins, 0, xaAirVNinsts(ins), caller, cfix, esc, cam)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		isTc := (alEqual(top, "tailcall") && pairp(targs))
		cn := func() any { if alTruthy(isTc) { return xaAirVCalleeName(targs) }; return nil }()
		esc1 := xaAirPwfPtwEscOps(
			func() any { if (alTruthy(isTc) && stringp(cn)) { return alTail(targs) }; return targs }(),
			nth(1, r),
		)
		cam1 := func() any { if (stringp(cn) && (!(alEqual(cn, caller)))) { return xaAirPwfPtwCaArgs(cn, alTail(targs), 0, nth(0, r), nth(2, r)) }; return nth(2, r) }()
		return xaAirPwfPtwCaBlks(blks, alWrap((b + 1)), nb, caller, nth(0, r), esc1, cam1)
	}
}

// Pre-collect all `(h.const (imm-i k))` fixnum constants across all blocks of a function (SSA names are fn-unique).
// local
func xaAirPwfPtwCfixInsts(insts any, i any, n any, cfix any) any {
	if (i >= n) {
		return cfix
	} else {
		ins := xaAirVInstAt(insts, i)
		dst := xaAirPwfDst(ins)
		args := xaAirInstArgs(ins)
		return xaAirPwfPtwCfixInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if (alEqual(xaAirPwfOp(ins), "h.const") &&
					(!(dst == nil)) &&
					pairp(args) &&
					alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
					alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(args))))) {
					return alPut(cfix, dst, alCons(true, xaAirVOpArg1(alHead(args))))
				} else {
					return cfix
				}
			}(),
		)
	}
}

// Collect all `h.const` fixnum definitions across `blks[b..nb)`.
// local
func xaAirPwfPtwCfixBlks(blks any, b any, nb any, cfix any) any {
	if (b >= nb) {
		return cfix
	} else {
		ins := xaAirBlkInsts(alVecRef(blks, b))
		return xaAirPwfPtwCfixBlks(
			blks,
			alWrap((b + 1)),
			nb,
			xaAirPwfPtwCfixInsts(ins, 0, xaAirVNinsts(ins), cfix),
		)
	}
}

// Scan all module `hfuncs` building `(esc-map . const-arg-map)` for sound whole-module PTW entry `(range k k)` facts.
// Skips the redundant `cfix` pre-pass on single-block functions where forward SSA order already defines every `h.const` first.
func xaAirPwfPtwScanCargs(fns any, esc any, cam any) any {
	if (fns == nil) {
		return alCons(esc, cam)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		at := xaAirFnAttrs(fn)
		bs := xaAirFnBlocks(fn)
		nb := func() any { if vecp(bs) { return alLen(bs) }; return 0 }()
		e0 := func() any {
			if ((!(alTruthy(xaAirVHasAttrP(at, "mod-local")))) ||
				alTruthy(xaAirVHasAttrP(at, "entry")) ||
				alTruthy(xaAirVHasAttrP(at, "ffi-export"))) {
				return alPut(esc, nm, true)
			} else {
				return esc
			}
		}()
		cf0 := func() any { if (nb <= 1) { return map[any]any{} }; return xaAirPwfPtwCfixBlks(bs, 0, nb, map[any]any{}) }()
		r := xaAirPwfPtwCaBlks(bs, 0, nb, nm, cf0, e0, cam)
		return xaAirPwfPtwScanCargs(alTail(fns), alHead(r), alTail(r))
	}
}

// True when no instruction or terminator in `blks` calls or tailcalls `nm` (self-tailcalls are loop jumps in AIR-L).
// local
func xaAirPwfPtwNoSelfCallP(blks any, b any, nb any, nm any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		term := xaAirBlkTerm(blk)
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		if (alTruthy(xaAirPwfPtwInstsCallP(ins, 0, xaAirVNinsts(ins), nm)) ||
			(alEqual(top, "tailcall") && alEqual(xaAirVCalleeName(targs), nm))) {
			return nil
		} else {
			return xaAirPwfPtwNoSelfCallP(blks, alWrap((b + 1)), nb, nm)
		}
	}
}

// True when any block in `blks` jumps to `b0n` (i.e., block 0 is a loop header needing a pre-entry block).
// local
func xaAirPwfPtwB0ReenteredP(blks any, b any, nb any, b0n any) any {
	if (b >= nb) {
		return nil
	} else {
		term := xaAirBlkTerm(alVecRef(blks, b))
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if alTruthy(xaAirPwfPtwOpsHitBlkP(targs, b0n)) {
			return true
		} else {
			return xaAirPwfPtwB0ReenteredP(blks, alWrap((b + 1)), nb, b0n)
		}
	}
}

// Build pre-entry params `ptwc_0..`, materialized `(h.const (i k))` insts for constant-fixnum entry args, and jump args.
// Returns `(list params insts vars changed)` so `ptwc_pre0` is non-empty and passes literal `h.const` into block 0.
// local
func xaAirPwfPtwCpreBuild(ps any, idx any, orig any, cam any, pacc any, iacc any, vacc any, chg any) any {
	if (ps == nil) {
		return []any{reverse(pacc), reverse(iacc), reverse(vacc), chg}
	} else {
		p := alHead(ps)
		pt := xaAirVParamType(p)
		pf := xaAirVParamFacts(p)
		nn := alCat("ptwc_", alStr(idx))
		hit := func() any { if alEqual(alStr(pt), "val") { return alGet(cam, alCat(orig, alCat("#", alStr(idx)))) }; return nil }()
		if (pairp(hit) && alEq(alHead(hit), true)) {
			k := alTail(hit)
			cn := alCat("ptwc_k", alStr(idx))
			f1 := alCons([]any{"range", k, k}, xaAirOptFactsAdd(pf, "fix"))
			ins := xaAirMkInst([]any{[]any{cn, "val"}}, "h.const", []any{[]any{alSym("imm-i"), k}}, f1, nil, nil)
			return xaAirPwfPtwCpreBuild(
				alTail(ps),
				alWrap((idx + 1)),
				orig,
				cam,
				alCons([]any{nn, pt, f1}, pacc),
				alCons(ins, iacc),
				alCons([]any{alSym("var"), cn}, vacc),
				true,
			)
		} else {
			return xaAirPwfPtwCpreBuild(
				alTail(ps),
				alWrap((idx + 1)),
				orig,
				cam,
				alCons([]any{nn, pt, pf}, pacc),
				iacc,
				alCons([]any{alSym("var"), nn}, vacc),
				chg,
			)
		}
	}
}

// Shift block IDs in `blks[i..nb)` by +1 onto `acc` (used when prepending a pre-entry block at index 0).
// local
func xaAirPwfPtwShift1(blks any, i any, nb any, acc any) any {
	if (i >= nb) {
		return reverse(acc)
	} else {
		b := alVecRef(blks, i)
		return xaAirPwfPtwShift1(
			blks,
			alWrap((i + 1)),
			nb,
			alCons(xaAirMkBlk(
				alWrap((i + 1)),
				xaAirBlkName(b),
				xaAirBlkParams(b),
				xaAirBlkInsts(b),
				xaAirBlkTerm(b),
				xaAirBlkAttrs(b),
			), acc),
		)
	}
}

// True when any key in `ks` starts with `"ptwc_"`.
// local
func xaAirPwfPtwHasPtwcP(ks any) any {
	if (ks == nil) {
		return nil
	} else if ((alLen(alHead(ks)) >= 5) && alTruthy(stringEqAt(alHead(ks), 0, "ptwc_"))) {
		return true
	} else {
		return xaAirPwfPtwHasPtwcP(alTail(ks))
	}
}

// True when any instruction in `insts[i..n)` directly calls `nm`.
// local
func xaAirPwfPtwInstsCallP(insts any, i any, n any, nm any) any {
	if (i >= n) {
		return nil
	} else if alTruthy(func() any {
		ins := xaAirVInstAt(insts, i)
		return (alEqual(xaAirPwfOp(ins), "call") && alEqual(xaAirVCalleeName(xaAirInstArgs(ins)), nm))
	}()) {
		return true
	} else {
		return xaAirPwfPtwInstsCallP(insts, alWrap((i + 1)), n, nm)
	}
}

// True when any `blk-ref` in `ops` targets `b0n`.
// local
func xaAirPwfPtwOpsHitBlkP(ops any, b0n any) any {
	if (ops == nil) {
		return nil
	} else if (pairp(alHead(ops)) &&
		alEq(alHead(alHead(ops)), alSym("blk-ref")) &&
		alEqual(nth(1, alHead(ops)), b0n)) {
		return true
	} else if (pairp(alHead(ops)) && alEq(alHead(alHead(ops)), alSym("sw-arm"))) {
		return xaAirPwfPtwOpsHitBlkP(alCons(nth(2, alHead(ops)), alTail(ops)), b0n)
	} else {
		return xaAirPwfPtwOpsHitBlkP(alTail(ops), b0n)
	}
}

// Push vector elements `i..n-1` of a static `mod-data` payload onto worklist `wl`.
// local
func xaAirPwfPtwEscPushVec(v any, i int64, n int64, wl any) any {
	if (i >= n) {
		return wl
	} else {
		return xaAirPwfPtwEscPushVec(v, alWrap((i + 1)), n, alCons(alVecRef(v, i), wl))
	}
}

// Tail-recursive worklist scan marking any symbol/string inside a static `mod-data` payload as escaped.
// Fails closed by returning `'overflow` if `fuel` runs out while `wl` is still non-empty (never returns a partial map).
// local
func xaAirPwfPtwEscWl(wl any, esc any, fuel int64) any {
	if (wl == nil) {
		return esc
	} else if (fuel <= 0) {
		return alSym("overflow")
	} else {
		v := alHead(wl)
		rest := alTail(wl)
		if (v == nil) {
			return xaAirPwfPtwEscWl(rest, esc, alWrap((fuel - 1)))
		} else if symbolp(v) {
			s := alStr(v)
			return xaAirPwfPtwEscWl(rest, alPut(alPut(esc, s, true), stringDowncase(s), true), alWrap((fuel - 1)))
		} else if stringp(v) {
			return xaAirPwfPtwEscWl(rest, alPut(esc, v, true), alWrap((fuel - 1)))
		} else if pairp(v) {
			return xaAirPwfPtwEscWl(alCons(alHead(v), alCons(alTail(v), rest)), esc, alWrap((fuel - 1)))
		} else if vecp(v) {
			return xaAirPwfPtwEscWl(xaAirPwfPtwEscPushVec(v, 0, alLen(v), rest), esc, alWrap((fuel - 1)))
		} else {
			return xaAirPwfPtwEscWl(rest, esc, alWrap((fuel - 1)))
		}
	}
}

// Mark any function symbol potentially referenced by module `data` entries (e.g., closures or raw/quoted tables) as escaped.
// Returns the populated escape map, or `'overflow` (fail-closed) if any non-scalar payload exceeds the traversal fuel.
func xaAirPwfPtwEscData(items any, esc any) any {
	if ((items == nil) || alEq(esc, alSym("overflow"))) {
		return esc
	} else {
		it := alHead(items)
		kind := nth(1, it)
		pay := nth(2, it)
		if (alEqual(kind, "string") ||
			alEqual(kind, "bytes") ||
			alEqual(kind, "bigint") ||
			alEqual(kind, "f64")) {
			return xaAirPwfPtwEscData(alTail(items), esc)
		} else {
			return xaAirPwfPtwEscData(alTail(items), xaAirPwfPtwEscWl([]any{pay}, esc, 4096))
		}
	}
}

// Annotate entry params `ps` of AIR-H function `orig` with `"fix"` + `(range k k)` from whole-module `cam`.
// local
func xaAirPwfPtwTagCparams(ps any, idx any, orig any, cam any, acc any, chg any) any {
	if (ps == nil) {
		return alCons(reverse(acc), chg)
	} else {
		p := alHead(ps)
		pn := xaAirVParamName(p)
		pt := xaAirVParamType(p)
		pf := xaAirVParamFacts(p)
		hit := func() any { if alEqual(alStr(pt), "val") { return alGet(cam, alCat(orig, alCat("#", alStr(idx)))) }; return nil }()
		if (pairp(hit) && alEq(alHead(hit), true)) {
			k := alTail(hit)
			f1 := xaAirOptFactsAdd(pf, "fix")
			f2 := alCons([]any{"range", k, k}, f1)
			return xaAirPwfPtwTagCparams(
				alTail(ps),
				alWrap((idx + 1)),
				orig,
				cam,
				alCons([]any{pn, pt, f2}, acc),
				true,
			)
		} else {
			return xaAirPwfPtwTagCparams(alTail(ps), alWrap((idx + 1)), orig, cam, alCons(p, acc), chg)
		}
	}
}

// Apply sound whole-module constant-fixnum entry facts to non-escaping `mod-local` AIR-H functions in `pfns`
// BEFORE H-to-L + Loop BCE so `xa-air-opt-loop-b0-lp` folds `lv_b0` to `(imm-i (* k 8))` on the first pass.
// When block 0 is a loop header, prepends `ptwc_pre0` materializing `(h.const (i k))` so backedges stay un-narrowed.
func xaAirPwfPtwApplyCargs(fns any, esc any, cam any, wtbl any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		nm := xaAirFnName(fn)
		wpPin := alAnd(
			(!(wtbl == nil)),
			func() any {
				return func() any {
					we := xaSbGetVal(nm, wtbl)
					return ((!(we == nil)) && stringp(alVecRef(we, 1)))
				}()
			},
		)
		blks := func() any { if (alHas(esc, nm) || alTruthy(wpPin)) { return nil }; return xaAirFnBlocks(fn) }()
		nb := func() any { if vecp(blks) { return alLen(blks) }; return 0 }()
		ok := alAnd(
			(nb >= 1),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(fn), "h-final")))),
					func() any {
						return alAnd(
							xaAirPwfPtwNoSelfCallP(blks, 0, nb, nm),
							func() any {
								return ((!(alHas(xaAirFnBlkidx(fn), "ptwc_pre0"))) &&
									(!alTruthy(xaAirPwfPtwHasPtwcP(mapKeys(xaAirFnValtbl(fn))))))
							},
						)
					},
				)
			},
		)
		if (!alTruthy(ok)) {
			return xaAirPwfPtwApplyCargs(alTail(fns), esc, cam, wtbl, alCons(fn, acc))
		} else {
			b0 := alVecRef(blks, 0)
			b0n := xaAirBlkName(b0)
			if (!(alTruthy(xaAirPwfPtwB0ReenteredP(blks, 0, nb, b0n)))) {
				pr := xaAirPwfPtwTagCparams(xaAirBlkParams(b0), 0, nm, cam, nil, nil)
				if (!alTruthy(alTail(pr))) {
					return xaAirPwfPtwApplyCargs(alTail(fns), esc, cam, wtbl, alCons(fn, acc))
				} else {
					nb0 := xaAirMkBlk(
						xaAirBlkId(b0),
						b0n,
						alHead(pr),
						xaAirBlkInsts(b0),
						xaAirBlkTerm(b0),
						xaAirBlkAttrs(b0),
					)
					nblks := vecSet(blks, 0, nb0)
					fn1 := xaAirMkFn(
						nm,
						alHead(pr),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						nblks,
						map[any]any{},
						nil,
						map[any]any{},
						xaAirFnAttrs(fn),
					)
					return xaAirPwfPtwApplyCargs(alTail(fns), esc, cam, wtbl, alCons(xaAirOptRebuildFn(fn1, nblks), acc))
				}
			} else {
				cp := xaAirPwfPtwCpreBuild(xaAirBlkParams(b0), 0, nm, cam, nil, nil, nil, nil)
				if (!(alTruthy(nth(3, cp)))) {
					return xaAirPwfPtwApplyCargs(alTail(fns), esc, cam, wtbl, alCons(fn, acc))
				} else {
					pre := xaAirMkBlk(
						0,
						"ptwc_pre0",
						nth(0, cp),
						xaAirListToVec(nth(1, cp)),
						xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), b0n, nth(2, cp)}}, nil, nil),
						nil,
					)
					nblks := xaAirListToVec(alCons(pre, xaAirPwfPtwShift1(blks, 0, nb, nil)))
					fn1 := xaAirMkFn(
						nm,
						nth(0, cp),
						xaAirFnRets(fn),
						xaAirFnEffects(fn),
						xaAirFnCaps(fn),
						nblks,
						map[any]any{},
						nil,
						map[any]any{},
						xaAirFnAttrs(fn),
					)
					return xaAirPwfPtwApplyCargs(alTail(fns), esc, cam, wtbl, alCons(xaAirOptRebuildFn(fn1, nblks), acc))
				}
			}
		}
	}
}

// Collect direct `call`/`tailcall` targets of AIR-H block instructions into list `acc`.
// local
func xaAirPwfPtwHCsInsts(insts any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		ins := xaAirVInstAt(insts, i)
		op := xaAirPwfOp(ins)
		args := xaAirInstArgs(ins)
		cn := func() any { if (alEqual(op, "call") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(args))) }; return nil }()
		return xaAirPwfPtwHCsInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any { if (cn == nil) { return acc }; return alCons(cn, acc) }(),
		)
	}
}

// Collect direct `call`/`tailcall` targets across all blocks of AIR-H function `fn`.
// local
func xaAirPwfPtwHCsBlks(blks any, b any, nb any, acc any) any {
	if (b >= nb) {
		return acc
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		a1 := xaAirPwfPtwHCsInsts(ins, 0, xaAirVNinsts(ins), acc)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		cn := func() any { if (alEqual(top, "tailcall") && pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) { return alStr(xaAirVOpArg1(alHead(targs))) }; return nil }()
		return xaAirPwfPtwHCsBlks(
			blks,
			alWrap((b + 1)),
			nb,
			func() any { if (cn == nil) { return a1 }; return alCons(cn, a1) }(),
		)
	}
}

// True when AIR-H block instructions have no obvious allocation/mutation ops.
// local
func xaAirPwfPtwHRoInstsP(insts any, i any, n any) any {
	if (i >= n) {
		return true
	} else {
		op := xaAirPwfOp(xaAirVInstAt(insts, i))
		if (alEqual(op, "h.alloc") ||
			alEqual(op, "l.alloc") ||
			alEqual(op, "l.store") ||
			alEqual(op, "l.storex") ||
			alEqual(op, "l.store.wb") ||
			alEqual(op, "call.ind") ||
			alEqual(op, "call.clo") ||
			alEqual(op, "h.box") ||
			alEqual(op, "h.cons") ||
			alEqual(op, "h.make-vec")) {
			return nil
		} else {
			return xaAirPwfPtwHRoInstsP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when AIR-H function blocks have no handlers or obvious allocation/mutation ops.
// local
func xaAirPwfPtwHRoBlksP(blks any, b any, nb any) any {
	if (b >= nb) {
		return true
	} else {
		blk := alVecRef(blks, b)
		ins := xaAirBlkInsts(blk)
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			(!(alTruthy(xaAirPwfPtwHRoInstsP(ins, 0, xaAirVNinsts(ins)))))) {
			return nil
		} else {
			return xaAirPwfPtwHRoBlksP(blks, alWrap((b + 1)), nb)
		}
	}
}

// Index AIR-H functions by name in map `acc`.
// local
func xaAirPwfPtwHMap(fns any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		return xaAirPwfPtwHMap(alTail(fns), alPut(acc, xaAirFnName(alHead(fns)), alHead(fns)))
	}
}

// Forward BFS adding pure read-only AIR-H callees to `sel` so PTW `ro-fns` sees them.
// local
func xaAirPwfPtwFwdBfs(wl any, fmap any, sel any, budget any) any {
	if ((wl == nil) || (budget <= 0)) {
		return sel
	} else {
		fn := alGet(fmap, alHead(wl))
		if (fn == nil) {
			return xaAirPwfPtwFwdBfs(alTail(wl), fmap, sel, budget)
		} else {
			blks := xaAirFnBlocks(fn)
			cs := xaAirPwfPtwHCsBlks(blks, 0, alLen(blks), nil)
			return xaAirPwfPtwFwdPush(cs, alTail(wl), fmap, sel, budget)
		}
	}
}

// Enqueue unseen read-only candidate callees from `cs` into `sel` and `wl`.
// local
func xaAirPwfPtwFwdPush(cs any, wl any, fmap any, sel any, budget any) any {
	if ((cs == nil) || (budget <= 0)) {
		return xaAirPwfPtwFwdBfs(wl, fmap, sel, budget)
	} else {
		c := alHead(cs)
		cfn := func() any { if alHas(sel, c) { return nil }; return alGet(fmap, c) }()
		ok := alAnd(
			(!(cfn == nil)),
			func() any {
				return alAnd(
					(!(alTruthy(xaAirVHasAttrP(xaAirFnAttrs(cfn), "acr-preempt")))),
					func() any {
						return func() any {
							bs := xaAirFnBlocks(cfn)
							return alAnd(
								vecp(bs),
								func() any {
									return alAnd((alLen(bs) > 0), func() any { return xaAirPwfPtwHRoBlksP(bs, 0, alLen(bs)) })
								},
							)
						}()
					},
				)
			},
		)
		if alTruthy(ok) {
			return xaAirPwfPtwFwdPush(alTail(cs), alCons(c, wl), fmap, alPut(sel, c, true), alWrap((budget - 1)))
		} else {
			return xaAirPwfPtwFwdPush(alTail(cs), wl, fmap, sel, budget)
		}
	}
}

// Selective module-wide PTW pre-pass for parallel M4b `-O2` builds: pre-screens AIR-H functions in O(insts), tags
// closed-world constant-fixnum entry args before lowering, lowers only the packed-vector FBIP closure, runs
// `xa-air-ptw-mod-pass-safe`, promotes `sv-nomv`, and returns `(list hfuncs nil nil)` when zero twins remain.
func xaAirPwfPtwParPrep(hfuncs any, dataKinds any, modData any, flm0 any) any {
	sc := xaAirPwfPtwScanAll(hfuncs, map[any]any{}, map[any]any{}, nil)
	seeds := nth(2, sc)
	if (seeds == nil) {
		return []any{hfuncs, nil, nil}
	} else {
		allM := nth(0, sc)
		sel0 := xaAirPwfPtwBfs(seeds, nth(1, sc), allM, flm0, map[any]any{})
		sel := func() any { if (alLen(sel0) == 0) { return sel0 }; return xaAirPwfPtwFwdBfs(mapKeys(sel0), xaAirPwfPtwHMap(hfuncs, map[any]any{}), sel0, 64) }()
		if (alLen(sel) == 0) {
			return []any{hfuncs, nil, nil}
		} else {
			pt := xaAirPwfPtwPart(hfuncs, sel, nil, nil)
			esc0 := xaAirPwfPtwEscData(modData, map[any]any{})
			pfns := func() any {
				if alEq(esc0, alSym("overflow")) {
					return alHead(pt)
				} else {
					ca := xaAirPwfPtwScanCargs(hfuncs, esc0, map[any]any{})
					return xaAirPwfPtwApplyCargs(alHead(pt), alHead(ca), alTail(ca), xaAirWproofTbl(dataKinds), nil)
				}
			}()
			tg := xaAirOptParTagAll(pfns, 0, nil, 0)
			pre := func() any {
				if ((nth(1, tg) < 16) || (nth(2, tg) < 200)) {
					return xaAirOptHlFnsLoop(pfns, dataKinds, nil, nil)
				} else {
					nBks := func() any { if (nth(1, tg) >= 128) { return 32 }; return xaAirChooseNchunks(nth(1, tg), nil) }()
					bks := xaAirOptParLptBuckets(nth(0, tg), nBks)
					ts := xaAirOptParMkTasks(bks, alCons(dataKinds, nil), nil)
					m := xaAirOptParMergeRes(pmapVec(xaAirOptHlParChunk, ts))
					return xaAirOptParStripIdx(alTail(m), nil)
				}
			}()
			mid := xaAirPtwModPassSafe(pre, modData)
			if alEq(mid, pre) {
				return []any{hfuncs, nil, nil}
			} else {
				keep := xaAirPwfPtwChained(mid, xaAirPwfPtwTwinSet(mid, allM, map[any]any{}), map[any]any{})
				if (alLen(keep) == 0) {
					return []any{hfuncs, nil, nil}
				} else {
					mk := xaAirPwfPtwFilterMark(mid, allM, keep, xaAirPwfPtwFnMap(pre, map[any]any{}), nil, nil)
					lfns1 := xaAirIpaSvnmPromoteX64(alHead(mk))
					return []any{alTail(pt), lfns1, alTail(mk)}
				}
			}
		}
	}
}

// Collect cloned `l.sar(_, 3)` index names from BCE checks `cks` whose preheader proved `>= 0` and no overflow.
// local
func xaAirOptLCksSet(cks any, vmap any, fx_2 any, acc any) any {
	if (cks == nil) {
		return acc
	} else {
		ck := alHead(cks)
		cn := nth(1, ck)
		sp := nth(3, ck)
		ok := alAnd(
			alEq(nth(1, sp), alSym("x")),
			func() any {
				return alAnd(
					nth(2, sp),
					func() any {
						return alEqual(xaAirOptLoopDefOp([]any{alSym("var"), cn}, fx_2), "l.ult")
					},
				)
			},
		)
		ca := func() any { if alTruthy(ok) { return xaAirOptLoopDefArgs([]any{alSym("var"), cn}, fx_2) }; return nil }()
		mv := func() any { if (pairp(ca) && alEq(xaAirVOpTag(alHead(ca)), alSym("var"))) { return alGet(vmap, xaAirVOpArg1(alHead(ca))) }; return nil }()
		iv := func() any {
			if stringp(mv) {
				return mv
			} else if (pairp(mv) && alEq(xaAirVOpTag(mv), alSym("var"))) {
				return xaAirVOpArg1(mv)
			} else {
				return nil
			}
		}()
		return xaAirOptLCksSet(
			alTail(cks),
			vmap,
			fx_2,
			func() any { if stringp(iv) { return alPut(acc, iv, true) }; return acc }(),
		)
	}
}

// Record constant multiple-of-8 `l.add`/`l.sub` offsets across cloned instructions `insts[i..n)` into `am`.
// local
func xaAirOptLCksAddInsts(insts []any, i int64, n int64, am any) any {
	if (i >= n) {
		return am
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := ((alEqual(op, "l.add") || alEqual(op, "l.sub")) &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil))
		pair := func() any {
			if (!alTruthy(ok)) {
				return nil
			} else {
				a0 := nth(0, as)
				a1 := nth(1, as)
				if (alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
					return alCons(xaAirVOpArg1(a0), xaAirVOpArg1(a1))
				} else if (alEqual(op, "l.add") &&
					alEq(xaAirVOpTag(a0), alSym("imm-i")) &&
					alEq(xaAirVOpTag(a1), alSym("var"))) {
					return alCons(xaAirVOpArg1(a1), xaAirVOpArg1(a0))
				} else if (alEqual(op, "l.sub") &&
					alEq(xaAirVOpTag(a0), alSym("var")) &&
					alEq(xaAirVOpTag(a1), alSym("imm-i"))) {
					k := xaAirVOpArg1(a1)
					if (numberp(k) && (!f64p(k)) && alTruthy(xaAirLFixnumFits(k))) {
						return alCons(xaAirVOpArg1(a0), (0 - k))
					} else {
						return nil
					}
				} else {
					return nil
				}
			}
		}()
		return xaAirOptLCksAddInsts(
			insts,
			alWrap((i + 1)),
			n,
			func() any {
				if (pairp(pair) &&
					numberp(alTail(pair)) &&
					(!f64p(alTail(pair))) &&
					alTruthy(xaAirLFixnumFits(alTail(pair))) &&
					(alMod(alTail(pair), 8) == 0) &&
					(alTail(pair) >= -32768) &&
					(alTail(pair) <= 32768)) {
					return alPut(am, xaAirVDstName(alHead(ds)), pair)
				} else {
					return am
				}
			}(),
		)
	}
}

// Build block-name map and cloned `l.add`/`l.sub` offset map across `cblks`.
// local
func xaAirOptLCksMaps(cblks any, bm any, am any) any {
	if (cblks == nil) {
		return alCons(bm, am)
	} else {
		blk := alHead(cblks)
		ins := xaAirBlkInsts(blk)
		return xaAirOptLCksMaps(
			alTail(cblks),
			alPut(bm, xaAirBlkName(blk), blk),
			xaAirOptLCksAddInsts(ins, 0, alLen(ins), am),
		)
	}
}

// Resolve SSA variable `vn` through `am` up to `fuel` hops, returning `(root . k)` with `|8*k| <= 32768`.
// local
func xaAirOptLCksResolve(vn any, am any, off int64, fuel int64) any {
	hit := func() any { if (fuel > 0) { return alGet(am, vn) }; return nil }()
	if (hit == nil) {
		return alCons(vn, alDiv(off, 8))
	} else {
		ns := (off + alTail(hit))
		if ((ns >= -32768) && (ns <= 32768)) {
			return xaAirOptLCksResolve(alHead(hit), am, ns, alWrap((fuel - 1)))
		} else {
			return alCons(vn, alDiv(off, 8))
		}
	}
}

// Collect proven `(k_lo . k_hi)` intervals per `root` across `ck-set` `l.sar(_, 3)` defs in `insts[i..n)`.
// local
func xaAirOptLCksBndsInsts(insts []any, i int64, n int64, ckSet any, am any, bm any) any {
	if (i >= n) {
		return bm
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := (alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			alHas(ckSet, xaAirVDstName(alHead(ds))) &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))
		if (!alTruthy(ok)) {
			return xaAirOptLCksBndsInsts(insts, alWrap((i + 1)), n, ckSet, am, bm)
		} else {
			rk := xaAirOptLCksResolve(xaAirVOpArg1(nth(0, as)), am, 0, 8)
			rt := alHead(rk)
			k := alTail(rk)
			prev := alGet(bm, rt)
			nb := func() any { if (prev == nil) { return alCons(k, k) }; return alCons(func() any { if (k < alHead(prev)) { return k }; return alHead(prev) }(), func() any { if (k > alTail(prev)) { return k }; return alTail(prev) }()) }()
			return xaAirOptLCksBndsInsts(insts, alWrap((i + 1)), n, ckSet, am, alPut(bm, rt, nb))
		}
	}
}

// Collect proven `(k_lo . k_hi)` intervals per `root` across all blocks of `cblks`.
// local
func xaAirOptLCksBnds(cblks any, ckSet any, am any, bm any) any {
	if (cblks == nil) {
		return bm
	} else {
		ins := xaAirBlkInsts(alHead(cblks))
		return xaAirOptLCksBnds(
			alTail(cblks),
			ckSet,
			am,
			xaAirOptLCksBndsInsts(ins, 0, alLen(ins), ckSet, am, bm),
		)
	}
}

// Rewrite any `(l.sar (l.add root 8*k) 3)` in `insts[i..n)` whose `k` lies inside a proven `[k_lo, k_hi]` interval
// (`k_hi - k_lo <= 4096`) of `bnds` to `(l.add v0 (- k k0))`.
// Soundness: `d1` proved `s_lo, s_hi in [0, INT64_MAX]` with `s_hi = s_lo + 8*(k_hi - k_lo)`, so every `k in [k_lo, k_hi]`
// satisfies `0 <= s_lo <= root + 8*k <= s_hi <= INT64_MAX` with zero signed 64-bit wraparound possible.
// local
func xaAirOptLCksRwInsts(insts []any, i int64, n int64, bnds any, am any, baseM any, acc any, chg any) any {
	if (i >= n) {
		return []any{
			func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(),
			baseM,
			chg,
		}
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		ds := xaAirInstDsts(ins)
		as := xaAirInstArgs(ins)
		ok := (alEqual(op, "l.sar") &&
			pairp(ds) &&
			(alTail(ds) == nil) &&
			alEqual(alStr(xaAirVDstType(alHead(ds))), "i64") &&
			pairp(as) &&
			pairp(alTail(as)) &&
			(alTail(alTail(as)) == nil) &&
			alEq(xaAirVOpTag(nth(0, as)), alSym("var")) &&
			alEq(xaAirVOpTag(nth(1, as)), alSym("imm-i")) &&
			alEqual(xaAirVOpArg1(nth(1, as)), 3))
		if (!alTruthy(ok)) {
			return xaAirOptLCksRwInsts(
				insts,
				alWrap((i + 1)),
				n,
				bnds,
				am,
				baseM,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else {
			dn := xaAirVDstName(alHead(ds))
			rk := xaAirOptLCksResolve(xaAirVOpArg1(nth(0, as)), am, 0, 8)
			rt := alHead(rk)
			k := alTail(rk)
			iv := alGet(bnds, rt)
			inIv := (pairp(iv) &&
				(alHead(iv) < alTail(iv)) &&
				((alTail(iv) - alHead(iv)) <= 4096) &&
				(k >= alHead(iv)) &&
				(k <= alTail(iv)))
			if (!alTruthy(inIv)) {
				return xaAirOptLCksRwInsts(
					insts,
					alWrap((i + 1)),
					n,
					bnds,
					am,
					baseM,
					func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
					chg,
				)
			} else {
				prev := alGet(baseM, rt)
				if (prev == nil) {
					return xaAirOptLCksRwInsts(
						insts,
						alWrap((i + 1)),
						n,
						bnds,
						am,
						alPut(baseM, rt, alCons(dn, k)),
						func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
						chg,
					)
				} else {
					diff := (k - alTail(prev))
					nins := xaAirMkInst(
						ds,
						"l.add",
						[]any{[]any{alSym("var"), alHead(prev)}, []any{alSym("imm-i"), diff}},
						xaAirInstFacts(ins),
						xaAirInstSrc(ins),
						xaAirInstAttrs(ins),
					)
					return xaAirOptLCksRwInsts(
						insts,
						alWrap((i + 1)),
						n,
						bnds,
						am,
						baseM,
						alCons(nins, func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()),
						true,
					)
				}
			}
		}
	}
}

// Partition `cblks` putting block named `fh` first so `xa-air-opt-blks-pri` roots dominators at `fh` (block 0).
// local
func xaAirOptLCksFh0(cblks any, fh any, fblk any, rest any) any {
	if (cblks == nil) {
		if (fblk == nil) {
			return nil
		} else {
			return alCons(fblk, reverse(rest))
		}
	} else if alEqual(xaAirBlkName(alHead(cblks)), fh) {
		return xaAirOptLCksFh0(alTail(cblks), fh, alHead(cblks), rest)
	} else {
		return xaAirOptLCksFh0(alTail(cblks), fh, fblk, alCons(alHead(cblks), rest))
	}
}

// Build block-index map `blk-name -> i` across vector `cvec[i..n)`.
// local
func xaAirOptLCksBidx(cvec []any, i int64, n int64, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaAirOptLCksBidx(cvec, alWrap((i + 1)), n, alPut(m, xaAirBlkName(alVecRef(cvec, i)), i))
	}
}

// Walk `rpo` inheriting dominating `base-m` from each block's immediate dominator (`idom`), rewriting ONLY blocks
// dominated by the loop guard's continuing arm `cg` (never pre-guard header blocks where `iv == limit`).
// local
func xaAirOptLCksRpo(rpo any, cvec []any, idom any, cg int64, bnds any, am any, obm any, rwm any) any {
	if (rpo == nil) {
		return rwm
	} else {
		b := alHead(rpo)
		blk := alVecRef(cvec, b)
		bn := xaAirBlkName(blk)
		ins := xaAirBlkInsts(blk)
		par := func() any { if (b == 0) { return nil }; return xaSbGetVal(b, idom) }()
		ibm0 := func() any { if (par == nil) { return nil }; return alGet(obm, par) }()
		ibm := func() any { if (ibm0 == nil) { return map[any]any{} }; return ibm0 }()
		if (!(alTruthy(xaAirVDomP(cg, b, idom)))) {
			return xaAirOptLCksRpo(alTail(rpo), cvec, idom, cg, bnds, am, alPut(obm, b, ibm), rwm)
		} else {
			r := xaAirOptLCksRwInsts(ins, 0, alLen(ins), bnds, am, ibm, nil, nil)
			rwm1 := func() any {
				if alTruthy(nth(2, r)) {
					return alPut(rwm, bn, xaAirMkBlk(
						xaAirBlkId(blk),
						bn,
						xaAirBlkParams(blk),
						nth(0, r),
						xaAirBlkTerm(blk),
						xaAirBlkAttrs(blk),
					))
				} else {
					return rwm
				}
			}()
			return xaAirOptLCksRpo(alTail(rpo), cvec, idom, cg, bnds, am, alPut(obm, b, nth(1, r)), rwm1)
		}
	}
}

// Replace rewritten blocks in `cblks` preserving original block order.
// local
func xaAirOptLCksApply(cblks any, rwm any, acc any) any {
	if (cblks == nil) {
		return reverse(acc)
	} else {
		blk := alHead(cblks)
		hit := alGet(rwm, xaAirBlkName(blk))
		return xaAirOptLCksApply(
			alTail(cblks),
			rwm,
			alCons(func() any { if (hit == nil) { return blk }; return hit }(), acc),
		)
	}
}

// Inside a loop-versioned fast clone `cblks`, fold `(l.sar (l.add root 8*k) 3)` onto `(l.add v0 diff)` for `k`
// inside proven `[k_lo, k_hi]` check intervals across blocks dominated by the guard's continuing arm `cgn`.
func xaAirOptLoopFoldCksSar(cblks any, fh any, cgn any, cks any, vmap any, fx_2 any) any {
	ckSet := xaAirOptLCksSet(cks, vmap, fx_2, map[any]any{})
	if ((alLen(ckSet) < 2) || (!stringp(cgn))) {
		return cblks
	} else {
		ms := xaAirOptLCksMaps(cblks, map[any]any{}, map[any]any{})
		am := alTail(ms)
		bnds := xaAirOptLCksBnds(cblks, ckSet, am, map[any]any{})
		ord := func() any { if (alLen(bnds) == 0) { return nil }; return xaAirOptLCksFh0(cblks, fh, nil, nil) }()
		if (ord == nil) {
			return cblks
		} else {
			cvec := xaAirListToVec(ord)
			cidx := xaAirOptLCksBidx(cvec, 0, alLen(cvec), map[any]any{})
			cg := alGet(cidx, cgn)
			if (!numberp(cg)) {
				return cblks
			} else {
				pri := xaAirOptBlksPri(cvec, cidx)
				rwm := xaAirOptLCksRpo(nth(1, pri), cvec, nth(2, pri), cg, bnds, am, map[any]any{}, map[any]any{})
				if (alLen(rwm) == 0) {
					return cblks
				} else {
					return xaAirOptLCksApply(cblks, rwm, nil)
				}
			}
		}
	}
}

// True when fact list `fs` contains a `(range lo hi)` proving `|lo|, |hi| <= lim`.
// local
func xaAirOptLRangeWithinP(fs any, lim any) any {
	if (fs == nil) {
		return nil
	} else if (pairp(alHead(fs)) &&
		alEqual(alStr(alHead(alHead(fs))), "range") &&
		pairp(alTail(alHead(fs))) &&
		pairp(alTail(alTail(alHead(fs))))) {
		lo := nth(1, alHead(fs))
		hi := nth(2, alHead(fs))
		if (numberp(lo) && (!f64p(lo)) && numberp(hi) && (!f64p(hi)) && (lo >= (0 - lim)) && (hi <= lim)) {
			return true
		} else {
			return xaAirOptLRangeWithinP(alTail(fs), lim)
		}
	} else {
		return xaAirOptLRangeWithinP(alTail(fs), lim)
	}
}

// Record `i64` destination `dn` in `safe-m` when `ins` provably produces a value in `[-2^60, 2^60]` so `root + 8*k`
// (`|8*k| <= 32768`) cannot overflow signed 64-bit `INT64_MAX`/`INT64_MIN`.
func xaAirOptLIdxSafeTrack(op any, args any, dsts any, safeM any, valtbl any) any {
	if (!(pairp(dsts) && (alTail(dsts) == nil) && alEqual(xaAirVDstType(alHead(dsts)), "i64"))) {
		return safeM
	} else {
		dn := xaAirVDstName(alHead(dsts))
		if (alEqual(op, "l.zext") || alEqual(op, "l.sext")) {
			s := func() any { if (pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))) { return nth(1, args) }; return alHead(args) }()
			sty := func() any { if (s == nil) { return "" }; return alStr(xaAirVOpType(s, valtbl)) }()
			if (alEqual(sty, "b1") || alEqual(sty, "i8") || alEqual(sty, "i16") || alEqual(sty, "i32")) {
				return alPut(safeM, dn, true)
			} else {
				return safeM
			}
		} else if ((alEqual(op, "l.sar") || alEqual(op, "l.shr")) &&
			pairp(args) &&
			pairp(alTail(args)) &&
			alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i"))) {
			k := xaAirVOpArg1(nth(1, args))
			if (numberp(k) && (!f64p(k)) && (k >= 3) && (k <= 63)) {
				return alPut(safeM, dn, true)
			} else {
				return safeM
			}
		} else if (alEqual(op, "l.and") && pairp(args) && pairp(alTail(args))) {
			a0 := nth(0, args)
			a1 := nth(1, args)
			k := func() any {
				if alEq(xaAirVOpTag(a1), alSym("imm-i")) {
					return xaAirVOpArg1(a1)
				} else if alEq(xaAirVOpTag(a0), alSym("imm-i")) {
					return xaAirVOpArg1(a0)
				} else {
					return nil
				}
			}()
			if (numberp(k) && (!f64p(k)) && (k >= 0) && (k <= 1125899906842624)) {
				return alPut(safeM, dn, true)
			} else {
				return safeM
			}
		} else if (alEqual(op, "l.val.bits") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("var"))) {
			fs := xaAirVValFacts(xaAirVOpArg1(alHead(args)), valtbl)
			if (alTruthy(xaAirOptLicmTagP(fs, "fix")) && alTruthy(xaAirOptLRangeWithinP(fs, 1125899906842624))) {
				return alPut(safeM, dn, true)
			} else {
				return safeM
			}
		} else {
			return safeM
		}
	}
}

// True when `root` is provably bounded away from `INT64_MAX`/`INT64_MIN` so `root + 8*k` (`|8*k| <= 32768`) cannot wrap.
// local
func xaAirOptLSar3SafeRootP(vn any, safeM any, valtbl any) any {
	return alOr(
		alHas(safeM, vn),
		func() any {
			return xaAirOptLRangeWithinP(xaAirVValFacts(vn, valtbl), 1125899906842624)
		},
	)
}

// Extracts `(root-var . k)` when `ins` is `(= (d i64) (l.sar (var s) (imm-i 3)))` with `s` in `add-m` (k8 mod 8 == 0)
// or directly `(s . 0)`, enabling intra-block sibling `l.loadx`/`l.storex` index displacement folding.
func xaAirOptLIdxSar3Entry(args any, addM any, valtbl any) any {
	if (!(pairp(args) &&
		pairp(alTail(args)) &&
		(alTail(alTail(args)) == nil) &&
		alEq(xaAirVOpTag(nth(0, args)), alSym("var")) &&
		alEq(xaAirVOpTag(nth(1, args)), alSym("imm-i")) &&
		alEqual(xaAirVOpArg1(nth(1, args)), 3))) {
		return nil
	} else {
		snm := xaAirVOpArg1(nth(0, args))
		hit := alGet(addM, snm)
		if ((!(hit == nil)) &&
			(!(alEq(alHead(hit), alSym("shl")))) &&
			(alMod(alTail(hit), 8) == 0) &&
			(alTail(hit) >= -32768) &&
			(alTail(hit) <= 32768)) {
			return alCons(alHead(hit), alDiv(alTail(hit), 8))
		} else if alTruthy(xaAirVTypeIsP(xaAirVValType(snm, valtbl), "i64")) {
			return alCons(snm, 0)
		} else {
			return nil
		}
	}
}

// Folds a sibling `l.loadx`/`l.storex` whose index is `l.sar(l.add(root, 8*k), 3)` onto an earlier in-block
// access on `(base, root)` at `idx0 = l.sar(l.add(root, 8*k0), 3)` with `0 <= k - k0 <= 511` and `nd` in `0..4095`.
// Soundness: `sc == 8` is exact mod 2^64 unconditionally; `sc in {1, 2, 4}` requires `root` provably non-overflowing.
// Returns `(rewritten-or-nil . updated-bsar-m)`.
func xaAirOptLIdxFoldSar3(ins any, op any, args any, sar3M any, bsarM any, safeM any, valtbl any) any {
	isSt := alEqual(op, "l.storex")
	n := xaListLen(args)
	minN := func() any { if alTruthy(isSt) { return 5 }; return 4 }()
	maxN := func() any { if alTruthy(isSt) { return 6 }; return 5 }()
	if ((n < minN) ||
		(n > maxN) ||
		(!(alEq(xaAirVOpTag(nth(0, args)), alSym("imm-type")))) ||
		(!(alEq(xaAirVOpTag(nth(1, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(2, args)), alSym("var")))) ||
		(!(alEq(xaAirVOpTag(nth(3, args)), alSym("imm-i"))))) {
		return alCons(nil, bsarM)
	} else {
		idxNm := xaAirVOpArg1(nth(2, args))
		sh := alGet(sar3M, idxNm)
		sc := xaAirVOpArg1(nth(3, args))
		d := func() any {
			if (n == minN) {
				return 0
			} else if alEq(xaAirVOpTag(nth(4, args)), alSym("imm-i")) {
				return xaAirVOpArg1(nth(4, args))
			} else {
				return nil
			}
		}()
		if ((sh == nil) ||
			(d == nil) ||
			(!numberp(sc)) ||
			f64p(sc) ||
			(!alTruthy(xaAirLFixnumFits(sc))) ||
			(!numberp(d)) ||
			f64p(d) ||
			(!((sc == 1) || (sc == 2) || (sc == 4) || (sc == 8))) ||
			((!(sc == 8)) && (!(alTruthy(xaAirOptLSar3SafeRootP(alHead(sh), safeM, valtbl)))))) {
			return alCons(nil, bsarM)
		} else {
			key := alCat(xaAirVOpArg1(nth(1, args)), alCat(" ", alHead(sh)))
			prev := alGet(bsarM, key)
			if (prev == nil) {
				return alCons(nil, alPut(bsarM, key, alCons(idxNm, alTail(sh))))
			} else {
				diff := (alTail(sh) - alTail(prev))
				if ((diff < 0) || (diff > 511)) {
					return alCons(nil, bsarM)
				} else {
					nd := (d + (diff * sc))
					if ((nd >= 0) && (nd <= 4095)) {
						nargs := func() any {
							if alTruthy(isSt) {
								return []any{
									nth(0, args),
									nth(1, args),
									[]any{alSym("var"), alHead(prev)},
									nth(3, args),
									[]any{alSym("imm-i"), nd},
									func() any { if (n == 6) { return nth(5, args) }; return nth(4, args) }(),
								}
							} else {
								return []any{
									nth(0, args),
									nth(1, args),
									[]any{alSym("var"), alHead(prev)},
									nth(3, args),
									[]any{alSym("imm-i"), nd},
								}
							}
						}()
						return alCons(xaAirMkInst(
							func() any { if alTruthy(isSt) { return nil }; return xaAirInstDsts(ins) }(),
							op,
							nargs,
							xaAirInstFacts(ins),
							xaAirInstSrc(ins),
							xaAirInstAttrs(ins),
						), bsarM)
					} else {
						return alCons(nil, bsarM)
					}
				}
			}
		}
	}
}

// True when `op` is a pure single-result integer comparison that sets CPU flags for `l.select` fusion.
// local
func xaAirOptLScmpOpP(op any) any {
	return (alEqual(op, "l.eq") ||
		alEqual(op, "l.ne") ||
		alEqual(op, "l.lt") ||
		alEqual(op, "l.le") ||
		alEqual(op, "l.gt") ||
		alEqual(op, "l.ge") ||
		alEqual(op, "l.ult") ||
		alEqual(op, "l.ule") ||
		alEqual(op, "l.ugt") ||
		alEqual(op, "l.uge"))
}

// True when `op` is a pure non-trapping `i64` ALU op safe to hoist above a preceding comparison without changing semantics.
// local
func xaAirOptLPureAluP(op any) any {
	return (alEqual(op, "l.sar") ||
		alEqual(op, "l.shr") ||
		alEqual(op, "l.shl") ||
		alEqual(op, "l.add") ||
		alEqual(op, "l.sub") ||
		alEqual(op, "l.val.bits") ||
		alEqual(op, "l.zext") ||
		alEqual(op, "l.sext"))
}

// True when operand list `args` mentions SSA variable `vn`.
// local
func xaAirOptLArgsUseP(args any, vn any) any {
	if (args == nil) {
		return nil
	} else if (alEq(xaAirVOpTag(alHead(args)), alSym("var")) && alEqual(xaAirVOpArg1(alHead(args)), vn)) {
		return true
	} else {
		return xaAirOptLArgsUseP(alTail(args), vn)
	}
}

// True when `ins` is a single-result `l.select` reading boolean `cnm` as its condition.
// local
func xaAirOptLSelUsesP(ins any, cnm any) any {
	args := xaAirInstArgs(ins)
	return (alEqual(xaAirOptLicmOpstr(xaAirInstOp(ins)), "l.select") &&
		pairp(args) &&
		alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
		alEqual(xaAirVOpArg1(alHead(args)), cnm))
}

// Sink a single-result comparison (plus its immediately preceding `l.and` when fused into `test`) across one
// intervening pure `i64` ALU instruction (`l.sar`/`l.add`/...) so x86-64/AArch64 fuses `test/cmp` + `cmov`.
func xaAirOptLSinkCmpSel(insts []any, i int64, n int64, acc any, chg any) any {
	if (i >= n) {
		return alCons(func() any { if alTruthy(chg) { return xaAirListToVec(reverse(acc)) }; return insts }(), chg)
	} else {
		ins := alVecRef(insts, i)
		op := xaAirOptLicmOpstr(xaAirInstOp(ins))
		dsts := xaAirInstDsts(ins)
		canSwap := alAnd(
			(alWrap((i + 2)) < n),
			func() any {
				return alAnd(
					xaAirOptLScmpOpP(op),
					func() any {
						return alAnd(
							pairp(dsts),
							func() any {
								return alAnd(
									(alTail(dsts) == nil),
									func() any {
										return alAnd(
											alEqual(xaAirVDstType(alHead(dsts)), "b1"),
											func() any {
												return func() any {
													cnm := xaAirVDstName(alHead(dsts))
													i1 := alVecRef(insts, alWrap((i + 1)))
													op1 := xaAirOptLicmOpstr(xaAirInstOp(i1))
													d1 := xaAirInstDsts(i1)
													i2 := alVecRef(insts, alWrap((i + 2)))
													return alAnd(
														xaAirOptLPureAluP(op1),
														func() any {
															return alAnd(
																pairp(d1),
																func() any {
																	return alAnd(
																		(alTail(d1) == nil),
																		func() any {
																			return alAnd(
																				xaAirOptLSelUsesP(i2, cnm),
																				func() any {
																					return ((!(alTruthy(xaAirOptLArgsUseP(xaAirInstArgs(i1), cnm)))) &&
																						(!(alTruthy(xaAirOptLArgsUseP(xaAirInstArgs(ins), xaAirVDstName(alHead(d1)))))))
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
		if (!alTruthy(canSwap)) {
			return xaAirOptLSinkCmpSel(
				insts,
				alWrap((i + 1)),
				n,
				func() any { if alTruthy(chg) { return alCons(ins, acc) }; return acc }(),
				chg,
			)
		} else {
			i1 := alVecRef(insts, alWrap((i + 1)))
			t1 := xaAirVDstName(alHead(xaAirInstDsts(i1)))
			prevAcc := func() any { if alTruthy(chg) { return acc }; return xaAirOptGvnPrefix(insts, 0, i, nil) }()
			pullAnd := alAnd(
				pairp(prevAcc),
				func() any {
					return alAnd(
						(alEqual(op, "l.eq") || alEqual(op, "l.ne")),
						func() any {
							return func() any {
								ip := alHead(prevAcc)
								dp := xaAirInstDsts(ip)
								return alAnd(
									alEqual(xaAirOptLicmOpstr(xaAirInstOp(ip)), "l.and"),
									func() any {
										return alAnd(
											pairp(dp),
											func() any {
												return alAnd(
													(alTail(dp) == nil),
													func() any {
														return func() any {
															vp := xaAirVDstName(alHead(dp))
															return alAnd(
																xaAirOptLArgsUseP(xaAirInstArgs(ins), vp),
																func() any {
																	return ((!(alTruthy(xaAirOptLArgsUseP(xaAirInstArgs(i1), vp)))) &&
																		(!(alTruthy(xaAirOptLArgsUseP(xaAirInstArgs(ip), t1)))))
																},
															)
														}()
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
			if alTruthy(pullAnd) {
				return xaAirOptLSinkCmpSel(
					insts,
					alWrap((i + 2)),
					n,
					alCons(ins, alCons(alHead(prevAcc), alCons(i1, alTail(prevAcc)))),
					true,
				)
			} else {
				return xaAirOptLSinkCmpSel(insts, alWrap((i + 2)), n, alCons(ins, alCons(i1, prevAcc)), true)
			}
		}
	}
}

// Direct AIR-L regression probe for `xa-air-opt-l-idx-fold-sar3` overflow soundness: parses `src`, runs
// `xa-air-opt-l-idx-disp-fn`, and returns the printed AIR-L of its first function.
func xaAirOptLIdxSar3Probe(src any) any {
	pr := xaAirParseStr(src)
	if alTruthy(xaAirErrP(pr)) {
		return alCat("PARSE-ERR:", alTail(pr))
	} else {
		__th_1 := pr
		__th_2 := alTail(__th_1)
		__th_3 := xaAirModFuncs(__th_2)
		__th_4 := alHead(__th_3)
		__th_5 := xaAirOptLIdxDispFn(__th_4)
		return xaAirPrintFn(__th_5)
	}
}

// Build a list of `n` zeros prepended to `tail` for `xa-air-pwf-ptw-esc-data-probe`.
// local
func xaAirPwfPtwEscMklist(n int64, tail any) any {
	if (n <= 0) {
		return tail
	} else {
		return xaAirPwfPtwEscMklist(alWrap((n - 1)), alCons(0, tail))
	}
}

// Direct regression probe for `xa-air-pwf-ptw-esc-data`: returns `'overflow` on a `n`-element quoted list or
// whether symbol `target` is marked escaped in a small quoted table.
func xaAirPwfPtwEscDataProbe(n any, target any) any {
	xs := xaAirPwfPtwEscMklist(n, []any{target})
	r := xaAirPwfPtwEscData([]any{[]any{"d0", "list", xs}}, map[any]any{})
	if alEq(r, alSym("overflow")) {
		return alSym("overflow")
	} else if alHas(r, target) {
		return alSym("escaped")
	} else {
		return alSym("missed")
	}
}

// Collect deduplicated `rt_clo_*` references across `lmod` and `cmod` reusing an already-built `bclo-tbl`.
// local
func xaAirM4bCollectBcloRefsTbl(lmod any, cmod any, tbl any) any {
	r0 := func() any { if (lmod == nil) { return alCons(map[any]any{}, nil) }; return xaAirRtCollectFnsBclos(xaAirModFuncs(lmod), tbl, map[any]any{}, nil) }()
	r1 := func() any { if (lmod == nil) { return r0 }; return xaAirRtScanSexpBclos(xaAirModData(lmod), tbl, alHead(r0), alTail(r0)) }()
	r2 := func() any { if (cmod == nil) { return r1 }; return xaAirRtScanSexpBclos(xaCmodXcmdata(cmod), tbl, alHead(r1), alTail(r1)) }()
	r3 := func() any { if (cmod == nil) { return r2 }; return xaAirRtScanSexpBclos(xaCmodXcmquos(cmod), tbl, alHead(r2), alTail(r2)) }()
	return reverse(alTail(r3))
}

// Mark any `imm-sym` (and its checked wproof fallback partner) in operand worklist `stk` as escaped in `esc-m`.
// local
func xaAirM4bKdsEscOps(stk any, escM any) any {
	if (stk == nil) {
		return escM
	} else {
		a := alHead(stk)
		r := alTail(stk)
		tg := xaAirVOpTag(a)
		if alEq(tg, alSym("imm-sym")) {
			s := alStr(xaAirVOpArg1(a))
			pt := xaAirWproofPartner(s)
			e1 := alPut(escM, s, true)
			return xaAirM4bKdsEscOps(r, func() any { if (pt == nil) { return e1 }; return alPut(e1, pt, true) }())
		} else if alEq(tg, alSym("blk-ref")) {
			return xaAirM4bKdsEscOps(xaAppendFast(xaAirVOpArg2(a), r), escM)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaAirM4bKdsEscOps(alCons(nth(2, a), r), escM)
		} else {
			return xaAirM4bKdsEscOps(r, escM)
		}
	}
}

// Collect constant integer values defined locally in a caller block (exact mirror of `xa-air-opt-kd-caller-consts`).
// local
func xaAirM4bKdsConsts(insts []any, i int64, n int64, cm any) any {
	if (i >= n) {
		return cm
	} else {
		ins := alVecRef(insts, i)
		dsts := xaAirInstDsts(ins)
		dn := func() any { if (pairp(dsts) && (alTail(dsts) == nil)) { return xaAirVDstName(alHead(dsts)) }; return nil }()
		dty := func() any { if (dn == nil) { return "" }; return alStr(xaAirVDstType(alHead(dsts))) }()
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		tag0P := xaAirOptKdAttrTrueP(xaAirInstAttrs(ins), "tag0")
		ncm := func() any {
			if (dn == nil) {
				return cm
			} else if (alEqual(op, "h.const") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("imm-i")) &&
				alTruthy(xaAirLFixnumFits(xaAirVOpArg1(alHead(args))))) {
				w := (8 * xaAirVOpArg1(alHead(args)))
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.add") &&
				alEqual(dty, "i64") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alEq(xaAirVOpTag(nth(0, args)), alSym("imm-i")) &&
				alEqual(nth(1, args), []any{alSym("imm-i"), 0})) {
				w := xaAirOptKbWrap(xaAirVOpArg1(nth(0, args)))
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.fix.word") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-i"))) {
				w0 := xaAirOptKbWrap(xaAirVOpArg1(alHead(args)))
				w := func() any { if alTruthy(tag0P) { return w0 }; return xaAirOptKbAnd(w0, -8) }()
				return alPut(cm, dn, alCons(w, w))
			} else if (alEqual(op, "l.fix.word") &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(cm, xaAirVOpArg1(alHead(args)))) {
				r := alGet(cm, xaAirVOpArg1(alHead(args)))
				if alTruthy(tag0P) {
					return alPut(cm, dn, r)
				} else if (pairp(r) && (alHead(r) == alTail(r))) {
					w := xaAirOptKbAnd(alHead(r), -8)
					return alPut(cm, dn, alCons(w, w))
				} else {
					return cm
				}
			} else if ((alEqual(op, "l.val.bits") || alEqual(op, "h.refine")) &&
				pairp(args) &&
				alEq(xaAirVOpTag(alHead(args)), alSym("var")) &&
				alHas(cm, xaAirVOpArg1(alHead(args)))) {
				return alPut(cm, dn, alGet(cm, xaAirVOpArg1(alHead(args))))
			} else if alEqual(op, "call.rt") {
				return xaWordKdCallerU64Const(dn, args, cm)
			} else {
				return cm
			}
		}()
		return xaAirM4bKdsConsts(insts, alWrap((i + 1)), n, ncm)
	}
}

// Resolve call argument operands under `cm` into interval tuples and join them into `seed-m`.
// local
func xaAirM4bKdsCargs(args any, cm any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		a := alHead(args)
		tg := xaAirVOpTag(a)
		r := func() any {
			if alEq(tg, alSym("var")) {
				return alGet(cm, xaAirVOpArg1(a))
			} else if alEq(tg, alSym("imm-i")) {
				w := xaAirOptKbWrap(xaAirVOpArg1(a))
				return alCons(w, w)
			} else {
				return nil
			}
		}()
		return xaAirM4bKdsCargs(alTail(args), cm, alCons(r, acc))
	}
}

// Elementwise interval join of two call-site argument tuples `a` and `b`.
// local
func xaAirM4bKdsJoin(a any, b any, acc any) any {
	if ((a == nil) || (b == nil)) {
		return reverse(acc)
	} else {
		x := alHead(a)
		y := alHead(b)
		j := func() any { if ((x == nil) || (y == nil)) { return nil }; return alCons(func() any { if (alHead(x) < alHead(y)) { return alHead(x) }; return alHead(y) }(), func() any { if (alTail(x) > alTail(y)) { return alTail(x) }; return alTail(y) }()) }()
		return xaAirM4bKdsJoin(alTail(a), alTail(b), alCons(j, acc))
	}
}

// Record one call-site argument interval tuple `tup` into `seed-m` under `tgt`.
// local
func xaAirM4bKdsAdd1(tgt any, tup any, seedM any) any {
	if (!(alHas(seedM, tgt))) {
		return alPut(seedM, tgt, tup)
	} else {
		old := alGet(seedM, tgt)
		if ((!(alEq(old, alSym("bad")))) && (xaListLen(old) == xaListLen(tup))) {
			return alPut(seedM, tgt, xaAirM4bKdsJoin(old, tup, nil))
		} else {
			return alPut(seedM, tgt, alSym("bad"))
		}
	}
}

// Record `tup` for direct callee `tgt` and its checked wproof fallback partner when present.
// local
func xaAirM4bKdsAdd(tgt any, tup any, seedM any) any {
	sm1 := xaAirM4bKdsAdd1(tgt, tup, seedM)
	pt := xaAirWproofPartner(tgt)
	if (pt == nil) {
		return sm1
	} else {
		return xaAirM4bKdsAdd1(pt, tup, sm1)
	}
}

// Scan caller instructions `insts[i..n)` for escapes and call-site constant seeds without running `ipa-hrel`.
// local
func xaAirM4bKdsInsts(insts []any, i int64, n int64, cm any, escM any, seedM any) any {
	if (i >= n) {
		return alCons(escM, seedM)
	} else {
		ins := alVecRef(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		if (alEqual(op, "call") && pairp(args) && alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))) {
			return xaAirM4bKdsInsts(
				insts,
				alWrap((i + 1)),
				n,
				cm,
				xaAirM4bKdsEscOps(alTail(args), escM),
				xaAirM4bKdsAdd(
					alStr(xaAirVOpArg1(alHead(args))),
					xaAirM4bKdsCargs(alTail(args), cm, nil),
					seedM,
				),
			)
		} else {
			return xaAirM4bKdsInsts(insts, alWrap((i + 1)), n, cm, xaAirM4bKdsEscOps(args, escM), seedM)
		}
	}
}

// Scan caller blocks `blocks[b..nb)` accumulating escaped symbols and direct call-site constant seeds.
// local
func xaAirM4bKdsBlks(blocks []any, b int64, nb int64, cm any, escM any, seedM any) any {
	if (b >= nb) {
		return alCons(escM, seedM)
	} else {
		blk := alVecRef(blocks, b)
		insts := xaAirBlkInsts(blk)
		cm1 := xaAirM4bKdsConsts(insts, 0, alLen(insts), cm)
		ir := xaAirM4bKdsInsts(insts, 0, alLen(insts), cm1, escM, seedM)
		term := xaAirBlkTerm(blk)
		top := func() any { if (term == nil) { return "" }; return alStr(xaAirTermOp(term)) }()
		targs := func() any { if (term == nil) { return nil }; return xaAirTermArgs(term) }()
		if (alEqual(top, "tailcall") && pairp(targs) && alEq(xaAirVOpTag(alHead(targs)), alSym("imm-sym"))) {
			return xaAirM4bKdsBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				cm1,
				xaAirM4bKdsEscOps(alTail(targs), alHead(ir)),
				xaAirM4bKdsAdd(
					alStr(xaAirVOpArg1(alHead(targs))),
					xaAirM4bKdsCargs(alTail(targs), cm1, nil),
					alTail(ir),
				),
			)
		} else {
			return xaAirM4bKdsBlks(
				blocks,
				alWrap((b + 1)),
				nb,
				cm1,
				xaAirM4bKdsEscOps(targs, alHead(ir)),
				alTail(ir),
			)
		}
	}
}

// Mark any `(sym ...)` or `(imm-sym ...)` inside module data `stk` as escaped in `esc-m`.
// local
func xaAirM4bKdsData(stk any, escM any) any {
	if (stk == nil) {
		return escM
	} else {
		x := alHead(stk)
		r := alTail(stk)
		if (!pairp(x)) {
			return xaAirM4bKdsData(r, escM)
		} else if ((alEq(alHead(x), alSym("sym")) || alEq(alHead(x), alSym("imm-sym"))) && pairp(alTail(x))) {
			return xaAirM4bKdsData(r, alPut(escM, alStr(alHead(alTail(x))), true))
		} else {
			return xaAirM4bKdsData(alCons(alHead(x), alCons(alTail(x), r)), escM)
		}
	}
}

// Scan all module functions `fns` accumulating `(esc-m . seed-m)` without running `ipa-hrel`.
// local
func xaAirM4bKdsFns(fns any, escM any, seedM any) any {
	if (fns == nil) {
		return alCons(escM, seedM)
	} else {
		blks := xaAirFnBlocks(alHead(fns))
		r := xaAirM4bKdsBlks(blks, 0, alLen(blks), map[any]any{}, escM, seedM)
		return xaAirM4bKdsFns(alTail(fns), alHead(r), alTail(r))
	}
}

// Fast `(esc-m . seed-m)` collector mirroring `xa-air-opt-kd-collect-seeds` without `xa-air-ipa-hrel-mod`.
func xaAirM4bKdScanOnly(fns any, data any) any {
	return xaAirM4bKdsFns(fns, xaAirM4bKdsData(data, map[any]any{}), map[any]any{})
}

// Run fused `'def` tasks in parallel with `'bclotbl` and optional deferred type check `'tychk`, returning `(raw-vec . bclo-tbl)`.
// local
func xaAirM4bPmapDefBclo(tasks any, chk any) any {
	n := alLen(tasks)
	tail := alCons(alCons(alSym("bclotbl"), nil), func() any { if (chk == nil) { return nil }; return []any{alCons(alSym("tychk"), chk)} }())
	rv := pmapVec(
		xaAirM4bChkWaveWorker,
		xaAirListToVec(xaAirM4bTagTasksLoop(tasks, alSym("def"), alWrap((n - 1)), tail)),
	)
	return alCons(xaAirVecFromLoop(rv, 0, n, nil), alAt(rv, n))
}

// True when `hrel = (prng . rel-m)` would stamp any function in chunk metadata list `meta` (exact `hrel-apply-one` test).
// local
func xaAirM4bMetaHrelHitP(meta any, prng any, relM any) any {
	if ((meta == nil) || alEq(alHead(meta), alSym("meta"))) {
		return nil
	} else if alTruthy(func() any {
		ent := alHead(meta)
		knm := xaAirM4bBaseNm(nth(0, ent))
		fpR := xaAirIpaLrStampPs(nth(1, ent), knm, 0, map[any]any{}, prng, nil, nil)
		bpR := xaAirIpaLrStampPs(nth(2, ent), knm, 0, map[any]any{}, prng, nil, nil)
		rseed := xaAirIpaLsubSeedPs(knm, alHead(bpR), 0, alHead(bpR), relM, nil, map[any]any{})
		return alOr(
			alTail(fpR),
			func() any {
				return alOr(alTail(bpR), func() any { return (alLen(rseed) > 0) })
			},
		)
	}()) {
		return true
	} else {
		return xaAirM4bMetaHrelHitP(alTail(meta), prng, relM)
	}
}

// Collect chunk indices `i..n-1` whose speculative metadata in `rv` received at least one `hrel` stamp.
// local
func xaAirM4bFindHrelHits(rv any, i int64, n int64, prng any, relM any, acc any) any {
	if (i >= n) {
		return reverse(acc)
	} else {
		res := alAt(rv, i)
		meta := nth(4, res)
		return xaAirM4bFindHrelHits(
			rv,
			alWrap((i + 1)),
			n,
			prng,
			relM,
			func() any { if alTruthy(xaAirM4bMetaHrelHitP(meta, prng, relM)) { return alCons(i, acc) }; return acc }(),
		)
	}
}

// Rebuild one `hfn` task `tk` with updated `kd-full` and `want-meta = nil` for exact hit-chunk recompilation.
// local
func xaAirM4bHfnTaskWithKd(tk any, kdFull any) any {
	w := nth(7, tk)
	return []any{
		nth(0, tk),
		nth(1, tk),
		nth(2, tk),
		nth(3, tk),
		nth(4, tk),
		nth(5, tk),
		nth(6, tk),
		[]any{nth(0, w), nth(1, w), nth(2, w), nth(3, w), kdFull, nth(5, w), nil},
	}
}

// Build recompile task list for hit chunk indices `hits`.
// local
func xaAirM4bMkRecompTasks(hits any, tasks any, kdFull any, acc any) any {
	if (hits == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaAirM4bMkRecompTasks(
			alTail(hits),
			tasks,
			kdFull,
			alCons(xaAirM4bHfnTaskWithKd(alAt(tasks, alHead(hits)), kdFull), acc),
		)
	}
}

// Splice recompiled hit chunk results `rvec` back into their exact slots in `out-v`.
// local
func xaAirM4bSpliceHits(hits any, rvec any, j int64, outV any) any {
	if (hits == nil) {
		return outV
	} else {
		return xaAirM4bSpliceHits(
			alTail(hits),
			rvec,
			alWrap((j + 1)),
			vecSet(outV, alHead(hits), alAt(rvec, j)),
		)
	}
}

// Run fused `'hfn` tasks overlapped with `'bclotbl`, optional `'hrel` (`hrel-arg`), and optional `'tychk`;
// recompile only chunks whose metadata actually received an `hrel` stamp. Returns `(list raw-vec bclo-tbl)`.
// local
func xaAirM4bPmapHfnSpec(tasks any, chk any, hrelArg any, kdBase any) any {
	n := alLen(tasks)
	t0 := func() any { if (chk == nil) { return nil }; return []any{alCons(alSym("tychk"), chk)} }()
	t1 := func() any { if (hrelArg == nil) { return t0 }; return alCons(alCons(alSym("hrel"), hrelArg), t0) }()
	tail := alCons(alCons(alSym("bclotbl"), nil), t1)
	rv := pmapVec(
		xaAirM4bChkWaveWorker,
		xaAirListToVec(xaAirM4bTagTasksLoop(tasks, alSym("hfn"), alWrap((n - 1)), tail)),
	)
	raw0 := xaAirVecFromLoop(rv, 0, n, nil)
	bcloTbl := alAt(rv, n)
	hrel := func() any { if (hrelArg == nil) { return nil }; return alAt(rv, alWrap((n + 1))) }()
	if (hrel == nil) {
		return []any{raw0, bcloTbl}
	} else {
		hits := xaAirM4bFindHrelHits(raw0, 0, n, alHead(hrel), alTail(hrel), nil)
		if (hits == nil) {
			return []any{raw0, bcloTbl}
		} else {
			kdFull := alCons(alPut(alHead(kdBase), alSym("__hrel_ipa__"), hrel), alTail(kdBase))
			rvec := func() any { if (alTail(hits) == nil) { return []any{xaAirM4bParFusedHfuncChunk(xaAirM4bHfnTaskWithKd(alAt(tasks, alHead(hits)), kdFull))} }; return pmapVec(xaAirM4bParFusedHfuncChunk, xaAirM4bMkRecompTasks(hits, tasks, kdFull, nil)) }()
			return []any{xaAirM4bSpliceHits(hits, rvec, 0, raw0), bcloTbl}
		}
	}
}

// Lower one indexed AIR-H bucket through `xa-air-opt-h-fn-dk` and `xa-air-h2l-fn-with-data`.
// local
func xaAirM4bParH2lLoop(items any, dk any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		return xaAirM4bParH2lLoop(
			alTail(items),
			dk,
			alCons(alCons(alHead(it), xaAirH2lFnWithData(xaAirOptHFnDk(alTail(it), dk), dk)), acc),
		)
	}
}

// Bucket worker entry for order-preserving parallel AIR-H to AIR-L lowering.
// local
func xaAirM4bParH2lBucket(task any) any {
	return xaAirM4bParH2lLoop(alHead(task), alTail(task), nil)
}

// Fused `-O1` bucket loop running H-opt -> H2L -> KD apply -> `xa-air-m4b-opt-l-fn-pre` in one wave.
// local
func xaAirM4bParHl1Loop(items any, dk any, kdCtx any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		return xaAirM4bParHl1Loop(
			alTail(items),
			dk,
			kdCtx,
			alCons(alCons(alHead(it), xaAirM4bOptLFnPre(xaAirOptKdApplyOne(xaAirH2lFnWithData(xaAirOptHFnDk(alTail(it), dk), dk), kdCtx))), acc),
		)
	}
}

// Bucket worker entry for fused `-O1` order-preserving small-module lowering and pre-optimization.
// local
func xaAirM4bParHl1Bucket(task any) any {
	sh := alTail(task)
	return xaAirM4bParHl1Loop(alHead(task), alHead(sh), alTail(sh), nil)
}

// Apply KD seeds and `xa-air-m4b-opt-l-fn-pre` over one indexed AIR-L bucket.
// local
func xaAirM4bParLpreLoop(items any, kdCtx any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		return xaAirM4bParLpreLoop(
			alTail(items),
			kdCtx,
			alCons(alCons(alHead(it), xaAirM4bOptLFnPre(xaAirOptKdApplyOne(alTail(it), kdCtx))), acc),
		)
	}
}

// Bucket worker entry for order-preserving parallel AIR-L pre-optimization.
// local
func xaAirM4bParLpreBucket(task any) any {
	return xaAirM4bParLpreLoop(alHead(task), alTail(task), nil)
}

// Apply `xa-air-m4b-opt-l-fn-post-ro` over one indexed AIR-L bucket with shared `ro-fns`.
// local
func xaAirM4bParLpostLoop(items any, roFns any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		return xaAirM4bParLpostLoop(
			alTail(items),
			roFns,
			alCons(alCons(alHead(it), xaAirM4bOptLFnPostRo(alTail(it), roFns)), acc),
		)
	}
}

// Bucket worker entry for order-preserving parallel AIR-L post-optimization.
// local
func xaAirM4bParLpostBucket(task any) any {
	return xaAirM4bParLpostLoop(alHead(task), alTail(task), nil)
}

// Apply `xa-air-opt-r2-post-fn` over one indexed `-O2` AIR-L bucket.
// local
func xaAirM4bParR2postLoop(items any, acc any) any {
	if (items == nil) {
		return alCons(true, reverse(acc))
	} else {
		it := alHead(items)
		return xaAirM4bParR2postLoop(
			alTail(items),
			alCons(alCons(alHead(it), xaAirOptR2PostFn(alTail(it))), acc),
		)
	}
}

// Bucket worker entry for order-preserving parallel `-O2` R2 post-optimization.
// local
func xaAirM4bParR2postBucket(task any) any {
	return xaAirM4bParR2postLoop(alHead(task), nil)
}

// Sequential `xa-air-m4b-opt-l-fn-post-ro` over `fns` (avoids worker spawn overhead for tiny `-O1` post waves).
// local
func xaAirM4bSeqLpostLoop(fns any, roFns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		return xaAirM4bSeqLpostLoop(alTail(fns), roFns, alCons(xaAirM4bOptLFnPostRo(alHead(fns), roFns), acc))
	}
}

// Apply a pure bucket worker `tag` across `fns` in `k`-way LPT-balanced parallel buckets preserving exact order.
// local
func xaAirM4bParMapOrd(fns any, tag any, shared any, maxK int64) any {
	tg := xaAirOptParTagAll(fns, 0, nil, 0)
	n := nth(1, tg)
	k := func() any { if (n < maxK) { return n }; return maxK }()
	bks := xaAirOptParLptBuckets(nth(0, tg), k)
	ts := xaAirOptParMkTasks(bks, shared, nil)
	m := xaAirOptParMergeRes(
		pmapVec(
			xaAirM4bChkWaveWorker,
			xaAirListToVec(xaAirM4bTagTasksLoop(ts, tag, alWrap((alLen(ts) - 1)), nil)),
		),
	)
	return xaAirOptParStripIdx(alTail(m), nil)
}

// Revalidate or demote W13-C `wproof` sites only on functions carrying `(wproof-calls ...)`.
// local
func xaAirM4bWproofPreIpa(fns any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		return xaAirM4bWproofPreIpa(
			alTail(fns),
			alCons(func() any { if (xaAirWproofCallsOf(fn) == nil) { return fn }; return xaAirWproofLCheck(fn) }(), acc),
		)
	}
}

// Order-preserving parallel small-module optimizer replacing sequential `xa-air-opt-compile-hmod-opts` on `< 64`-fn
// builds (`bench/u64/u64_bench.aln` etc.): uses 1 fused wave at `-O1` (zero `ipa-hrel`, sequential `lpost`), and compact
// `k <= 4` waves at `-O2` while preserving 100% identical function order and ELF bytes. Returns `(lmod . bclo-tbl)`.
// local
func xaAirM4bOptHmodParSmall(hmod any, noInlineP any, o2P any, chk any) any {
	hmod1 := func() any { if alTruthy(noInlineP) { return hmod }; return xaAirOptHInlineMod(hmod) }()
	modData := xaAirModData(hmod1)
	dk0 := xaAirH2lBuildDataKinds(modData, map[any]any{})
	wcr := xaAirWproofCertifyFnsOpt(xaAirModFuncs(hmod1), dk0)
	hfns := alHead(wcr)
	dk := alTail(wcr)
	tg := xaAirOptParTagAll(hfns, 0, nil, 0)
	n := nth(1, tg)
	kLim := func() any { if (n <= 32) { return 4 }; return 8 }()
	k := func() any { if (n < kLim) { return n }; return kLim }()
	bks := xaAirOptParLptBuckets(nth(0, tg), k)
	t0 := func() any { if (chk == nil) { return nil }; return []any{alCons(alSym("tychk"), chk)} }()
	prePr := func() any {
		if (!alTruthy(o2P)) {
			kd1 := xaAirM4bKdScanOnly(hfns, modData)
			ts := xaAirOptParMkTasks(bks, alCons(dk, kd1), nil)
			nt := alLen(ts)
			tail := alCons(alCons(alSym("bclotbl"), nil), t0)
			rv := pmapVec(
				xaAirM4bChkWaveWorker,
				xaAirListToVec(xaAirM4bTagTasksLoop(ts, alSym("hl1"), alWrap((nt - 1)), tail)),
			)
			return alCons(xaAirOptParStripIdx(alTail(xaAirOptParMergeRes(xaAirVecFromLoop(rv, 0, nt, nil))), nil), alAt(rv, nt))
		} else {
			ts := xaAirOptParMkTasks(bks, dk, nil)
			nt := alLen(ts)
			tail := alCons(alCons(alSym("kdseeds"), alCons(hfns, modData)), alCons(alCons(alSym("bclotbl"), nil), t0))
			rv := pmapVec(
				xaAirM4bChkWaveWorker,
				xaAirListToVec(xaAirM4bTagTasksLoop(ts, alSym("h2l"), alWrap((nt - 1)), tail)),
			)
			h2lFns := xaAirOptParStripIdx(alTail(xaAirOptParMergeRes(xaAirVecFromLoop(rv, 0, nt, nil))), nil)
			return alCons(xaAirM4bParMapOrd(h2lFns, alSym("lpre"), alAt(rv, nt), kLim), alAt(rv, alWrap((nt + 1))))
		}
	}()
	pre := alHead(prePr)
	bcloTbl := alTail(prePr)
	mid := xaAirPtwModPassSafe(pre, modData)
	f0 := xaAirM4bWproofPreIpa(mid, nil)
	f1 := xaAirIpaLenRangeLMod(f0, modData)
	f1b := xaAirOptLInlineRoLoopFns(f1)
	f2 := func() any { if alTruthy(o2P) { return xaAirIpaSvnmPromoteX64(f1b) }; return f1b }()
	roFns := xaAirPwfRoFns(f2, map[any]any{})
	f2p := func() any { if (alTruthy(o2P) && (xaListLen(f2) >= 8)) { return xaAirM4bParMapOrd(f2, alSym("lpost"), roFns, 16) }; return xaAirM4bSeqLpostLoop(f2, roFns, nil) }()
	f3 := xaAirOptLInlineStraightMod(f2p)
	f4 := func() any {
		if ((!alTruthy(o2P)) || (!alTruthy(xaAirAnyO2NonSizeP(f3)))) {
			return f3
		} else if (xaListLen(f3) >= 8) {
			f3a := xaAirOptR3PropLenRetFnsData(
				xaAirOptR3IpaI32PwfFnsData(xaAirOptR3InlPwfFns(f3), modData),
				modData,
			)
			return xaAirOptR4PostModData(xaAirM4bParMapOrd(f3a, alSym("r2post"), nil, 16), modData)
		} else {
			return xaAirOptR2PostModData(f3, modData)
		}
	}()
	f5 := xaAirM4bWproofPreIpa(f4, nil)
	privP := xaAirVHasAttrP(xaAirModAttrs(hmod1), "privileged")
	lfns := xaAirLFixEffectsOpts(f5, privP)
	return alCons(xaAirMkMod(xaAirModName(hmod1), modData, lfns, xaAirModAttrs(hmod1)), bcloTbl)
}

