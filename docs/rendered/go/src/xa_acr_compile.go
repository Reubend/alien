// [Alien pure view (go) | 81 fns, 0 structs | 14 effectful]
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
func alList(xs ...any) []any { return xs }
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
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }

// Verify lowered SSA argument types match the exact expected native ABI parameter types.
// local
func xaAcrCAsmArgsMatch(args any, types any, table any) any {
	if (args == nil) {
		return (types == nil)
	} else if (types == nil) {
		return nil
	} else if alEqual(xaAirVOpType(alHead(args), table), alHead(types)) {
		return xaAcrCAsmArgsMatch(alTail(args), alTail(types), table)
	} else {
		return nil
	}
}

// Check a lowered call or tailcall against the indexed handwritten ASM root signature map.
// local
func xaAcrCAsmSigOk(args any, rets any, table any, rootsM any) any {
	root := xaSbGetVal(xaAirVCalleeName(args), rootsM)
	return alOr(
		(root == nil),
		func() any {
			return alAnd(
				alEqual(nth(2, root), rets),
				func() any {
					return xaAcrCAsmArgsMatch(alTail(args), nth(1, root), table)
				},
			)
		},
	)
}

// Walk all instructions in one AIR-L block and fail closed on any ASM root signature mismatch.
// local
func xaAcrCCheckAsmInsts(is any, i any, n any, table any, rootsM any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(is, i)
		op := xaAirInstOp(ins)
		if (alTruthy(xaAirVAnyCallOpP(op)) &&
			(!(alTruthy(xaAcrCAsmSigOk(xaAirInstArgs(ins), xaAcrParamTypes(xaAirInstDsts(ins), nil), table, rootsM))))) {
			panic(alCat("acr-compile: ASM call signature mismatch: ", xaAirVCalleeName(xaAirInstArgs(ins))))
		} else {
			return xaAcrCCheckAsmInsts(is, alWrap((i + 1)), n, table, rootsM)
		}
	}
}

// Walk all blocks and tailcall terminators of one AIR-L function to verify ASM root signatures.
// local
func xaAcrCCheckAsmBlocks(bs any, i any, n any, table any, rets any, rootsM any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(bs, i)
		is := xaAirBlkInsts(b)
		term := xaAirBlkTerm(b)
		op := xaAirTermOp(term)
		xaAcrCCheckAsmInsts(is, 0, xaAirVNinsts(is), table, rootsM)
		if ((alEqual(op, "tailcall.rt") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) &&
			(!(alTruthy(xaAcrCAsmSigOk(xaAirTermArgs(term), rets, table, rootsM))))) {
			panic(alCat("acr-compile: ASM tailcall signature mismatch: ", xaAirVCalleeName(xaAirTermArgs(term))))
		} else {
			return xaAcrCCheckAsmBlocks(bs, alWrap((i + 1)), n, table, rets, rootsM)
		}
	}
}

// Walk every lowered optional runtime routine against the indexed handwritten ASM root map.
// local
func xaAcrCCheckAsmCallsM(fs any, rootsM any) any {
	if (fs == nil) {
		return true
	} else {
		f := alHead(fs)
		bs := xaAirFnBlocks(f)
		xaAcrCCheckAsmBlocks(bs, 0, xaAirVNblks(bs), xaAirFnValtbl(f), xaAirFnRets(f), rootsM)
		return xaAcrCCheckAsmCallsM(alTail(fs), rootsM)
	}
}

// Check every lowered optional runtime routine against declared handwritten ASM root signatures.
// local
func xaAcrCCheckAsmCalls(fs any, roots any) any {
	return xaAcrCCheckAsmCallsM(fs, xaAcrIndexAsmRoots(roots, map[any]any{}))
}

// Optimize one compiled x86-64 user function IR list, matching stock non-sandbox -O2 peephole quality.
// local
func xaAcrCPeephole(irList any, cmod any, o2P any) any {
	if (alTruthy(o2P) || (xaCmodSandboxP(cmod) == nil)) {
		return xaPeepholeO2(irList)
	} else {
		return xaPeepholeForMod(irList, cmod)
	}
}

// Verify post-RA CFG directly on the numeric peephole output with exact TC-addressing mode r15-p.
// local
func xaAcrCVerifyUserIr(fname any, irList any, jtblMap any, preemptP any, r15P any) any {
	if (preemptP == nil) {
		return true
	} else {
		vr := xaAcrVerifyPostRaCfgNorm(fname, irList, jtblMap, r15P)
		if (pairp(vr) && alTruthy(alHead(vr))) {
			return true
		} else {
			panic(alCat("acr-compile: post-RA CFG verification failed in ", fname))
		}
	}
}

// Conservative upper bound on the stack bytes one compiled x86-64 function claims below its entry rsp: the return
// address plus every push / push-i, `sub rsp, +k`, `add rsp, -k`, `lea rsp, [rsp - k]`, and 16 bytes for `and rsp`.
// Sizes the green-stack guard margin so no guarded entry can step a frame over the guard page (rt_acr_ensure_sched).
// local
func xaAcrCFrameBytes(irList any, acc any) any {
	if (irList == nil) {
		return acc
	} else {
		ins := alHead(irList)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		add := func() any {
			__xar_case_k := op
			switch __xar_case_k {
			case 18, 20:
				return 8
			case 12:
				k := nth(2, ins)
				if (alEqual(nth(1, ins), 4) && numberp(k) && (k > 0)) {
					return k
				} else {
					return 0
				}
			case 11:
				k := nth(2, ins)
				if (alEqual(nth(1, ins), 4) && numberp(k) && (k < 0)) {
					return (0 - k)
				} else {
					return 0
				}
			case 14:
				k := nth(3, ins)
				if (alEqual(nth(1, ins), 4) && alEqual(nth(2, ins), 4) && numberp(k) && (k < 0)) {
					return (0 - k)
				} else {
					return 0
				}
			case 31:
				if alEqual(nth(1, ins), 4) {
					return 16
				} else {
					return 0
				}
			default:
				return 0
			}
		}()
		return xaAcrCFrameBytes(alTail(irList), (acc + add))
	}
}

// Larger of the running maximum frame claim `mf` and the claim of one compiled function IR list.
// local
func xaAcrCMaxFrame(mf any, irList any) any {
	fb := xaAcrCFrameBytes(irList, 8)
	if (fb > mf) {
		return fb
	} else {
		return mf
	}
}

// Compile and check one function with a pre-allocated RA target before handing IR to either assembler path.
// local
func xaAcrCCompileOne(afn any, fnLblMap any, dataMap any, cmod any, o2P any, preemptP any, target any) any {
	oldData := xaCmodXcmdata(cmod)
	res := xaBeX64CompileFnWithTgt(
		afn,
		fnLblMap,
		dataMap,
		cmod,
		nil,
		(!(xaCmodSandboxP(cmod) == nil)),
		target,
	)
	if alTruthy(xaAirErrP(res)) {
		panic(alTail(res))
	} else {
		payload := alTail(res)
		newCmod := nth(1, payload)
		opt0 := xaAcrCPeephole(alHead(payload), newCmod, o2P)
		opt := func() any { if alTruthy(preemptP) { return xaAcrInlinePollX64(opt0, xaAirFnName(afn), nil) }; return opt0 }()
		jtblMap := func() any { if alTruthy(preemptP) { return xaAcrExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}) }; return nil }()
		xaAcrCVerifyUserIr(
			xaAirFnName(afn),
			func() any { if (xaCmodXcmdbg(newCmod) == nil) { return opt }; return xaAcrCDropDbgLbls(opt, nil) }(),
			jtblMap,
			preemptP,
			nil,
		)
		return alCons(opt, xaParResetCode(newCmod))
	}
}

// `-g` IR without its zero-size `xdbg_*` statement labels, which encode no bytes and no instruction targets, so the
// post-RA CFG verifier checks exactly the machine code of the ordinary build instead of treating each one as an entry.
// local
func xaAcrCDropDbgLbls(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		return xaAcrCDropDbgLbls(
			alTail(xs),
			func() any {
				if (pairp(ins) &&
					alEqual(alHead(ins), 0) &&
					stringp(nth(1, ins)) &&
					(stringFind(nth(1, ins), "xdbg_", 0) == 0)) {
					return acc
				} else {
					return alCons(ins, acc)
				}
			}(),
		)
	}
}

// Stream checked non-top user definitions sequentially, retaining their maximum frame claim.
// local
func xaAcrCCompileUserFnsSeq(funcs any, fnLblMap any, dataMap any, cmod any, o2P any, preemptP any, target any, sst any, mf any) any {
	if (funcs == nil) {
		return []any{cmod, sst, mf}
	} else {
		r := xaAcrCCompileOne(alHead(funcs), fnLblMap, dataMap, cmod, o2P, preemptP, target)
		ir := alHead(r)
		return xaAcrCCompileUserFnsSeq(
			alTail(funcs),
			fnLblMap,
			dataMap,
			alTail(r),
			o2P,
			preemptP,
			target,
			xaStreamAddFnIr(ir, 4194304, sst),
			xaAcrCMaxFrame(mf, ir),
		)
	}
}

// Compile, verify post-RA CFG, and stream one parallel worker's chunk of ACR user functions.
// local
func xaAcrCParCompileUserLoop(funcs any, fnLblMap any, dataMap any, mod any, o2P any, preemptP any, target any, sst any, sdefs any, mf any) any {
	if (funcs == nil) {
		return []any{mod, sst, sdefs, mf}
	} else {
		r := xaAcrCCompileOne(alHead(funcs), fnLblMap, dataMap, mod, o2P, preemptP, target)
		opt := alHead(r)
		nmod := alTail(r)
		streamed := xaParStreamFn(opt, sst, sdefs)
		return xaAcrCParCompileUserLoop(
			alTail(funcs),
			fnLblMap,
			dataMap,
			nmod,
			o2P,
			preemptP,
			target,
			alHead(streamed),
			alTail(streamed),
			xaAcrCMaxFrame(mf, opt),
		)
	}
}

// Push bytes s[0..i] in reverse order onto acc so reversing acc places the last byte first in reverse cacc order.
// local
func xaAcrCPushStrPkRev(s any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaAcrCPushStrPkRev(s, alWrap((i - 1)), alCons(xaPk1(alAt(s, i)), acc))
	}
}

// Expand raw string chunks (opcode 48 ascii) in reverse code accumulator cacc into packed xa-pk1 fixnums
// for xa-par-pack-cacc without modifying stock xa_comp_mod.
// local
func xaAcrCNormCaccStrs(cacc any, acc any) any {
	if (cacc == nil) {
		return reverse(acc)
	} else {
		el := alHead(cacc)
		if stringp(el) {
			return xaAcrCNormCaccStrs(alTail(cacc), xaAcrCPushStrPkRev(el, alWrap((alLen(el) - 1)), acc))
		} else {
			return xaAcrCNormCaccStrs(alTail(cacc), alCons(el, acc))
		}
	}
}

// Parallel x86-64 ACR user codegen worker returning a 16-byte-aligned packed chunk plus its max frame claim.
func xaAcrCParCompileUserChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	mod1b := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	o2P := nth(5, task)
	preemptP := nth(6, task)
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
	res := xaAcrCParCompileUserLoop(
		chunkFuncs,
		fnLblMap,
		dataMap,
		m0,
		o2P,
		preemptP,
		target,
		xaStreamNew(0, nil),
		nil,
		0,
	)
	mfMod := nth(0, res)
	csst := nth(1, res)
	sdefs := nth(2, res)
	chunkMf := nth(3, res)
	cpos0 := alHead(csst)
	cpad := xaAlign32Pad(cpos0)
	cpos := alWrap((cpos0 + cpad))
	cacc := xaAcrCNormCaccStrs(xaPushNops(cpad, nth(2, csst)), nil)
	packed := xaParPackCacc(cacc, 0, nil, nil)
	return []any{
		cpos,
		nth(0, packed),
		nth(1, packed),
		nth(2, packed),
		sdefs,
		xaCmodXcmcold(mfMod),
		xaCmodXcmsymord(mfMod),
		xaCmodXcmstrord(mfMod),
		xaCmodXcmbigord(mfMod),
		xaCmodXcmquos(mfMod),
		xaCmodXcmdata(mfMod),
		chunkMf,
	}
}

// Fold the maximum frame byte claim across all parallel x86-64 worker chunk results.
// local
func xaAcrCFoldChunkMf(resVec any, i any, n any, mf any) any {
	if (i >= n) {
		return mf
	} else {
		cmf := nth(11, alAt(resVec, i))
		return xaAcrCFoldChunkMf(
			resVec,
			alWrap((i + 1)),
			n,
			func() any { if (cmf > mf) { return cmf }; return mf }(),
		)
	}
}

// Compile and post-RA verify non-top user functions using parallel pmap-vec workers when >= 16 functions exist.
// local
func xaAcrCCompileUserFns(funcs any, modData any, fnLblMap any, dataMap any, cmod any, o2P any, preemptP any, sst any, mf any) any {
	nFns := xaListLen(funcs)
	if ((nFns >= 16) && (xaCmodSandboxP(cmod) == nil)) {
		cmodp := xaAirPreinternDataLoop(modData, cmod)
		cmodw := xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp))
		nworkers := func() any { if (nFns >= 32) { return 8 }; return 4 }()
		id0 := xaCmodXcmid(cmodp)
		tasks := xaAirSplitChunksRr(funcs, nworkers, id0, 10000000, cmodw, fnLblMap, dataMap, o2P, preemptP)
		resVec := pmapVec(xaAcrCParCompileUserChunk, tasks)
		mf1 := xaAcrCFoldChunkMf(resVec, 0, alLen(resVec), mf)
		pos0 := alHead(sst)
		pad0 := xaAlign32Pad(pos0)
		pos0a := alWrap((pos0 + pad0))
		acc0a := xaPushNops(pad0, nth(2, sst))
		merged := xaParMergeChunksOpts(
			resVec,
			0,
			cmodp,
			4194304,
			pos0a,
			nth(1, sst),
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
		return []any{alHead(merged), alTail(merged), mf1}
	} else {
		return xaAcrCCompileUserFnsSeq(
			funcs,
			fnLblMap,
			dataMap,
			cmod,
			o2P,
			preemptP,
			xaAirRaTargetX64(),
			sst,
			mf,
		)
	}
}

// Compile shaken optional ACR runtime routines in parallel via pmap-vec when >= 16 routines survive.
// local
func xaAcrCCompileOptFns(optFns any, optData any, mergedLbls any, optDm any, cmod0d any, sst2 any) any {
	nOpt := xaListLen(optFns)
	if ((nOpt >= 16) && (xaCmodSandboxP(cmod0d) == nil)) {
		cmodp := xaAirPreinternDataLoop(optData, cmod0d)
		cmodw := xaAirStripCmodWorker(cmodp, xaCmodXcmprof(cmodp))
		nworkers := func() any { if (nOpt >= 32) { return 8 }; return 4 }()
		id0 := xaCmodXcmid(cmodp)
		tasks := xaAirSplitChunksRr(optFns, nworkers, id0, 10000000, cmodw, mergedLbls, optDm, nil, nil)
		resVec := pmapVec(xaAirParCompileChunk, tasks)
		pos0 := alHead(sst2)
		pad0 := xaAlign32Pad(pos0)
		pos0a := alWrap((pos0 + pad0))
		acc0a := xaPushNops(pad0, nth(2, sst2))
		return xaParMergeChunksOpts(
			resVec,
			0,
			cmodp,
			4194304,
			pos0a,
			nth(1, sst2),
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
		return xaAirCompileFnsLoop(optFns, mergedLbls, optDm, cmod0d, nil, sst2)
	}
}

// Collect sequential top-init IR while retaining its contribution to the frame guard.
// local
func xaAcrCCompileTopFns(funcs any, fnLblMap any, dataMap any, cmod any, o2P any, preemptP any, target any, acc any, mf any) any {
	if (funcs == nil) {
		return []any{cmod, reverse(acc), mf}
	} else {
		r := xaAcrCCompileOne(alHead(funcs), fnLblMap, dataMap, cmod, o2P, preemptP, target)
		ir := alHead(r)
		return xaAcrCCompileTopFns(
			alTail(funcs),
			fnLblMap,
			dataMap,
			alTail(r),
			o2P,
			preemptP,
			target,
			alCons(ir, acc),
			xaAcrCMaxFrame(mf, ir),
		)
	}
}

// Rewrite the normalized ACR .data so the quad after (label "acr_max_frame") holds `mf`; fails closed when the
// label or its quad is missing (the runtime would otherwise size the guard margin for a zero-byte frame).
// local
func xaAcrCPatchMaxFrame(xs any, mf any, acc any) any {
	if (xs == nil) {
		panic("acr-compile: acr_max_frame missing from the ACR runtime .data")
	} else if (pairp(alHead(xs)) &&
		alEqual(alHead(alHead(xs)), 0) &&
		alEqual(nth(1, alHead(xs)), "acr_max_frame")) {
		if (pairp(alTail(xs)) && pairp(alHead(alTail(xs))) && alEqual(alHead(alHead(alTail(xs))), 46)) {
			return xaAppendFast(reverse(acc), alCons(alHead(xs), alCons([]any{46, mf}, alTail(alTail(xs)))))
		} else {
			panic("acr-compile: acr_max_frame is not followed by a quad")
		}
	} else {
		return xaAcrCPatchMaxFrame(alTail(xs), mf, alCons(alHead(xs), acc))
	}
}

// Return the 13-byte x86-64 prefetch sequence warming incoming stack frame and TC lines behind wrgsbase:
// prefetcht0 (%rsi) [0F 18 0E], prefetcht0 (%rdx) [0F 18 0A], prefetcht0 0x1e000(%rdx) [0F 18 8A 00 E0 01 00].
// local
func xaAcrCSwitchPrefetchBytes() any {
	return bytesConcat(
		[]any{
			bytesByte(15),
			bytesByte(24),
			bytesByte(14),
			bytesByte(15),
			bytesByte(24),
			bytesByte(10),
			bytesByte(15),
			bytesByte(24),
			bytesByte(138),
			bytesU32(122880),
		},
	)
}

// Inject prefetcht0 hints right before the first (push 5) inside rt_acr_ctx_switch (post-validation, pre-wrgsbase).
// Matches both numeric (xa-op-id) and string opcodes; fails closed if rt_acr_ctx_switch or its prologue push is missing.
// local
func xaAcrCPatchSwitchLoop(xs any, inSw any, done any, acc any) any {
	if (xs == nil) {
		if alTruthy(done) {
			return reverse(acc)
		} else {
			panic("acr-compile: rt_acr_ctx_switch prologue missing for prefetch injection")
		}
	} else if ((!alTruthy(done)) &&
		(alEqual(alHead(xs), []any{xaOpId("label"), "rt_acr_ctx_switch"}) ||
			alEqual(alHead(xs), []any{"label", "rt_acr_ctx_switch"}))) {
		return xaAcrCPatchSwitchLoop(alTail(xs), true, nil, alCons(alHead(xs), acc))
	} else if (alTruthy(inSw) &&
		(!alTruthy(done)) &&
		(alEqual(alHead(xs), []any{xaOpId("push"), 5}) || alEqual(alHead(xs), []any{"push", 5}))) {
		return xaAcrCPatchSwitchLoop(
			alTail(xs),
			nil,
			true,
			alCons(alHead(xs), alCons([]any{xaOpId("ascii"), xaAcrCSwitchPrefetchBytes()}, acc)),
		)
	} else {
		return xaAcrCPatchSwitchLoop(alTail(xs), inSw, done, alCons(alHead(xs), acc))
	}
}

// Apply the x86-64 rt_acr_ctx_switch prefetch transform to an ACR handwritten ASM IR list.
// local
func xaAcrCPatchSwitchIr(asmIr any) any {
	return xaAcrCPatchSwitchLoop(asmIr, nil, nil, nil)
}

// Build an Alien-S statement storing worker w's approximate stealable Split Chase-Lev deque length into out-sym
// (max(0, load-acq(stc+128000 [CL_SPLIT]) - load-acq(stc+127936 [CL_TOP])); 0 when stc is null).
func xaAcrClLenSetForm(wSym any, outSym any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("cl_ls"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48))), alList(alSym("if"), alList(alSym("=="), alSym("cl_ls"), 0), alList(alSym("set!"), alUnquote(outSym), 0), alList(alSym("let"), alList(alList(alSym("cl_ld"), alSym("i64"), alList(alSym("-"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ls"), 128000)), 0), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ls"), 127936)), 0)))), alList(alSym("set!"), alUnquote(outSym), alList(alSym("if"), alList(alSym(">"), alSym("cl_ld"), 0), alSym("cl_ld"), 0))))))
}

// Build an Alien-S statement storing worker w's exact owner-side Split Chase-Lev depth (bottom - top) into out-sym.
// Owner-only: reads CL_BOT (+128064) and refreshes CL_CTOP (+128072) only when non-empty.
func xaAcrClOwnerDepthForm(wSym any, outSym any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_ds"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48)), alList(alSym("cl_db"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ds"), 128064)), 0)), alList(alSym("cl_dc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ds"), 128072)), 0))), alList(alSym("if"), alList(alSym("<="), alSym("cl_db"), alSym("cl_dc")), alList(alSym("set!"), alUnquote(outSym), 0), alList(alSym("let"), alList(alList(alSym("cl_dt"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ds"), 127936)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ds"), 128072)), 0, alSym("cl_dt")), alList(alSym("set!"), alUnquote(outSym), alList(alSym("if"), alList(alSym(">"), alSym("cl_db"), alSym("cl_dt")), alList(alSym("-"), alSym("cl_db"), alSym("cl_dt")), 0))))))
}

// Build an Alien-S form setting empty-sym to 1 iff owner worker w's Split Chase-Lev deque is empty.
// Uses owner-private CL_BOT (+128064) and CL_CTOP (+128072) for a zero-atomic fast check.
func xaAcrClOwnerEmptyForm(wSym any, emptySym any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_es"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48)), alList(alSym("cl_eb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_es"), 128064)), 0)), alList(alSym("cl_ec"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_es"), 128072)), 0))), alList(alSym("if"), alList(alSym("<="), alSym("cl_eb"), alSym("cl_ec")), alList(alSym("set!"), alUnquote(emptySym), 1), alList(alSym("if"), alList(alSym(">"), alSym("cl_eb"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_es"), 128000)), 0)), alList(alSym("set!"), alUnquote(emptySym), 0), alList(alSym("let"), alList(alList(alSym("cl_et"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_es"), 127936)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_es"), 128072)), 0, alSym("cl_et")), alList(alSym("set!"), alUnquote(emptySym), alList(alSym("if"), alList(alSym("<="), alSym("cl_eb"), alSym("cl_et")), 1, 0)))))))
}

// Build an Alien-S owner push into worker w's 256-slot Split Chase-Lev deque (sched TC +127936 CL_TOP, +128000
// CL_SPLIT, +128064 CL_BOT, +128072 CL_CTOP, +128128 CL_BUF[256]). When pub-all-p is set or any peer worker is
// idle (acr_idle_sleepers/acr_idle_nappers != 0), publishes CL_SPLIT = CL_BOT immediately via store-rel; otherwise
// keeps up to 8 items private for zero-fence pops. Spills to locked FIFO rt_acr_runq_push_locked when full (256).
func xaAcrClPushExForm(wSym any, actSym any, heldLockP any, pubAllP any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_ps"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48)), alList(alSym("cl_pb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128064)), 0)), alList(alSym("cl_pt"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128072)), 0))), alList(alSym("if"), alList(alSym(">="), alList(alSym("-"), alSym("cl_pb"), alSym("cl_pt")), 256), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_pt"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 127936)), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128072)), 0, alSym("cl_pt")))), alList(alSym("if"), alList(alSym("<"), alList(alSym("-"), alSym("cl_pb"), alSym("cl_pt")), 256), alList(alSym("let"), alList(alList(alSym("cl_nb"), alSym("i64"), alList(alSym("+"), alSym("cl_pb"), 1)), alList(alSym("cl_sp"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128000)), 0))), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128128)), alList(alSym("and"), alSym("cl_pb"), 255), 8, 0, alUnquote(actSym)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128064)), 0, alSym("cl_nb")), alUnquote(func() any { if alTruthy(pubAllP) { return alQuasiquote(alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128000)), 0, alSym("cl_nb"))) }; return alQuasiquote(alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_nappers")), 0), 0)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128000)), 0, alSym("cl_nb")), alList(alSym("if"), alList(alSym(">="), alList(alSym("-"), alSym("cl_nb"), alSym("cl_sp")), 16), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ps"), 128000)), 0, alList(alSym("-"), alSym("cl_nb"), 8))))) }())), alUnquote(func() any { if alTruthy(heldLockP) { return alQuasiquote(alList(alSym("call-void"), "rt_acr_runq_push_locked", alUnquote(wSym), alUnquote(actSym))) }; return alQuasiquote(alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alUnquote(wSym))), alList(alSym("call-void"), "rt_acr_runq_push_locked", alUnquote(wSym), alUnquote(actSym)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 0))) }()))))
}

// Build an Alien-S owner push into worker w's Split Chase-Lev deque (publishes immediately when any peer is idle).
func xaAcrClPushForm(wSym any, actSym any, heldLockP any) any {
	return xaAcrClPushExForm(wSym, actSym, heldLockP, nil)
}

// Build an Alien-S owner push that unconditionally publishes CL_SPLIT = CL_BOT (delivery wakes & stolen remainders).
func xaAcrClPushPubForm(wSym any, actSym any, heldLockP any) any {
	return xaAcrClPushExForm(wSym, actSym, heldLockP, true)
}

// Build an Alien-S Split Chase-Lev owner LIFO pop into out-sym (0 if empty).
// Private fast path (CL_BOT > CL_SPLIT): zero fence, zero lock, zero CAS (~2 ns), publishing any remaining private
// items immediately if an idle peer appeared. Split boundary (CL_BOT == CL_SPLIT): reclaims at most 1 item while
// any peer is idle (leaving the rest public for thieves), or up to 8 items when all workers are busy.
func xaAcrClPopBottomForm(wSym any, outSym any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_bs"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48)), alList(alSym("cl_b0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0)), alList(alSym("cl_s0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0))), alList(alSym("if"), alList(alSym(">"), alSym("cl_b0"), alSym("cl_s0")), alList(alSym("let"), alList(alList(alSym("cl_b"), alSym("i64"), alList(alSym("-"), alSym("cl_b0"), 1))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0, alSym("cl_b")), alList(alSym("set!"), alUnquote(outSym), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128128)), alList(alSym("and"), alSym("cl_b"), 255), 8, 0)), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("cl_b"), alSym("cl_s0")), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_nappers")), 0), 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0, alSym("cl_b")))), alList(alSym("if"), alList(alSym(">"), alSym("cl_s0"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128072)), 0)), alList(alSym("let*"), alList(alList(alSym("cl_av"), alSym("i64"), alList(alSym("-"), alSym("cl_s0"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128072)), 0))), alList(alSym("cl_idle"), alSym("i64"), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_nappers")), 0), 0)), 1, 0)), alList(alSym("cl_tk0"), alSym("i64"), alList(alSym("shr"), alList(alSym("+"), alSym("cl_av"), 1), 1)), alList(alSym("cl_tk"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alSym("cl_idle"), 0), 1, alList(alSym("if"), alList(alSym("<"), alSym("cl_tk0"), 1), 1, alList(alSym("if"), alList(alSym(">"), alSym("cl_tk0"), 8), 8, alSym("cl_tk0"))))), alList(alSym("cl_ns"), alSym("i64"), alList(alSym("-"), alSym("cl_s0"), alSym("cl_tk")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0, alSym("cl_ns")), alList(alSym("fence")), alList(alSym("let"), alList(alList(alSym("cl_t"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 127936)), 0))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128072)), 0, alSym("cl_t")), alList(alSym("if"), alList(alSym("<"), alSym("cl_t"), alSym("cl_ns")), alList(alSym("let"), alList(alList(alSym("cl_p"), alSym("i64"), alList(alSym("-"), alSym("cl_s0"), 1))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0, alSym("cl_p")), alList(alSym("set!"), alUnquote(outSym), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128128)), alList(alSym("and"), alSym("cl_p"), 255), 8, 0))), alList(alSym("if"), alList(alSym("<"), alSym("cl_t"), alList(alSym("-"), alSym("cl_s0"), 1)), alList(alSym("let"), alList(alList(alSym("cl_p"), alSym("i64"), alList(alSym("-"), alSym("cl_s0"), 1))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0, alList(alSym("+"), alSym("cl_t"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0, alSym("cl_p")), alList(alSym("set!"), alUnquote(outSym), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128128)), alList(alSym("and"), alSym("cl_p"), 255), 8, 0))), alList(alSym("if"), alList(alSym("=="), alSym("cl_t"), alList(alSym("-"), alSym("cl_s0"), 1)), alList(alSym("let"), alList(alList(alSym("cl_a"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128128)), alList(alSym("and"), alSym("cl_t"), 255), 8, 0))), alList(alSym("let-mv"), alList(alList(alSym("_cl_o"), alSym("i64")), alList(alSym("cl_ok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 127936)), 0, alSym("cl_t"), alList(alSym("+"), alSym("cl_t"), 1)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0, alList(alSym("+"), alSym("cl_t"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0, alList(alSym("+"), alSym("cl_t"), 1)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128072)), 0, alList(alSym("+"), alSym("cl_t"), 1)), alList(alSym("if"), alSym("cl_ok"), alList(alSym("progn"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 152), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 130304)), 0), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 160, 1)), alList(alSym("set!"), alUnquote(outSym), alSym("cl_a")))))), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128000)), 0, alSym("cl_t")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_bs"), 128064)), 0, alSym("cl_t"))))))))))))
}

// Build an Alien-S Split Chase-Lev owner FIFO pop from CL_TOP into out-sym (0 if empty).
// Publishes any private items when public is empty so FIFO fairness never stalls behind private slots.
func xaAcrClPopTopForm(wSym any, outSym any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_ts"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48)), alList(alSym("cl_tb"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128064)), 0))), alList(alSym("if"), alList(alSym(">"), alSym("cl_tb"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128072)), 0)), alList(alSym("let"), alList(alList(alSym("cl_sp"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128000)), 0))), alList(alSym("if"), alList(alSym("and"), alList(alSym("<"), alSym("cl_sp"), alSym("cl_tb")), alList(alSym("<="), alSym("cl_sp"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 127936)), 0))), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_sp"), alSym("cl_tb")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128000)), 0, alSym("cl_sp")))), alList(alSym("while"), alList(alSym("=="), 1, 1), alList(alSym("let"), alList(alList(alSym("cl_tt"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 127936)), 0))), alList(alSym("if"), alList(alSym(">="), alSym("cl_tt"), alSym("cl_sp")), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128072)), 0, alSym("cl_tt")), alList(alSym("if"), alList(alSym("<"), alSym("cl_sp"), alSym("cl_tb")), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_sp"), alSym("cl_tb")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128000)), 0, alSym("cl_sp")), alList(alSym("continue")))), alList(alSym("break")))), alList(alSym("let"), alList(alList(alSym("cl_ta"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128128)), alList(alSym("and"), alSym("cl_tt"), 255), 8, 0))), alList(alSym("let-mv"), alList(alList(alSym("_cl_to"), alSym("i64")), alList(alSym("cl_tok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 127936)), 0, alSym("cl_tt"), alList(alSym("+"), alSym("cl_tt"), 1)), alList(alSym("if"), alSym("cl_tok"), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 128072)), 0, alList(alSym("+"), alSym("cl_tt"), 1)), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("+"), alSym("cl_tt"), 1), alSym("cl_tb")), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 152), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("cl_ts"), 130304)), 0), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 160, 1)), alList(alSym("set!"), alUnquote(outSym), alSym("cl_ta")), alList(alSym("break"))))))))))))
}

// Build an Alien-S form flushing worker w's batched load delta (tc+127576) and Chase-Lev stolen-out count
// (tc+127944) into w+56 while holding w.lock.
func xaAcrClFlushLoadLockedForm(wSym any, tcSym any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("cl_ld"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 127576)), 0)), alList(alSym("cl_so"), alSym("i64"), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 127944)), 0), 0), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 127944)), 0, 0), 0))), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alSym("cl_ld"), 0), alList(alSym("!="), alSym("cl_so"), 0)), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alSym("cl_ld"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 127576)), 0, 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 56, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 56), alList(alSym("-"), alSym("cl_ld"), alSym("cl_so"))))))))
}

// Build an Alien-S form (caller holds w.lock and MUST release w.lock via this form!) that pops 1 FIFO actor
// when servicing an I/O-woken batch (streak > 0 or cl_hd+128 != 0, keeping subsequent I/O actors in w+8 for
// 1-atomic strict-FIFO park_wait_io handoffs), else detaches w+8 in O(1) when w+152 <= available Split Chase-Lev
// room (~5 ns locked, zero actor cache misses inside w.lock) or unlinks a bounded 16-actor prefix otherwise.
func xaAcrClDrainOvfUnlockForm(wSym any, tcSym any, actSym any) any {
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("cl_hd"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 8)), alList(alSym("cl_ovf"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 152)), alList(alSym("cl_b"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128064)), 0)), alList(alSym("cl_t"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 127936)), 0)), alList(alSym("cl_batch"), alSym("i64"), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128072)), 0, alSym("cl_t")), alList(alSym("if"), alList(alSym("!="), alSym("cl_hd"), 0), alList(alSym("if"), alList(alSym("or"), alList(alSym(">"), alSym("streak"), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 128), 0)), alList(alSym("let"), alList(alList(alSym("cl_nx0"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 56, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 8, alSym("cl_nx0")), alList(alSym("if"), alList(alSym("=="), alSym("cl_nx0"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 16, 0)), alList(alSym("call-void"), "rt_acr_runq_dec_locked", alUnquote(wSym), 1), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 0), alList(alSym("set!"), alUnquote(actSym), alSym("cl_hd")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 16, 1)), alList(alSym("let"), alList(alList(alSym("cl_room"), alSym("i64"), alList(alSym("-"), 256, alList(alSym("-"), alSym("cl_b"), alSym("cl_t"))))), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alSym("cl_ovf"), 0), alList(alSym("<="), alSym("cl_ovf"), alSym("cl_room"))), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_batch"), alSym("cl_hd")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 8, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 16, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 152, 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("cl_ovf"), 1), alList(alSym("<="), alSym("cl_b"), alSym("cl_t")), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 130304)), 0), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 160, 1)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 0)), alList(alSym("let"), alList(alList(alSym("cl_lim"), alSym("i64"), alList(alSym("if"), alList(alSym(">"), alSym("cl_room"), 16), 16, alSym("cl_room"))), alList(alSym("cl_cur"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 56)), alList(alSym("cl_dr"), alSym("i64"), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 56, 0), alList(alSym("set!"), alUnquote(actSym), alSym("cl_hd")), alList(alSym("while"), alList(alSym("and"), alList(alSym("!="), alSym("cl_cur"), 0), alList(alSym("<"), alSym("cl_dr"), alSym("cl_lim"))), alList(alSym("let"), alList(alList(alSym("cl_nx"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_cur")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_cur")), 56, 0), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128128)), alList(alSym("and"), alList(alSym("+"), alSym("cl_b"), alSym("cl_dr")), 255), 8, 0, alSym("cl_cur")), alList(alSym("set!"), alSym("cl_dr"), alList(alSym("+"), alSym("cl_dr"), 1)), alList(alSym("set!"), alSym("cl_cur"), alSym("cl_nx")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 8, alSym("cl_cur")), alList(alSym("if"), alList(alSym("=="), alSym("cl_cur"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 16, 0)), alList(alSym("let"), alList(alList(alSym("cl_rem"), alSym("i64"), alList(alSym("-"), alSym("cl_ovf"), alList(alSym("+"), alSym("cl_dr"), 1)))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 152, alList(alSym("if"), alList(alSym(">"), alSym("cl_rem"), 0), alSym("cl_rem"), 0))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_hd")), 16, 1), alList(alSym("if"), alList(alSym(">"), alSym("cl_dr"), 0), alList(alSym("let"), alList(alList(alSym("cl_nb"), alSym("i64"), alList(alSym("+"), alSym("cl_b"), alSym("cl_dr")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128064)), 0, alSym("cl_nb")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128000)), 0, alSym("cl_nb")), alList(alSym("fence")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alUnquote(wSym))))))))), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 0, 0)), alList(alSym("if"), alList(alSym("!="), alSym("cl_batch"), 0), alList(alSym("let"), alList(alList(alSym("cl_cur2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_batch")), 56)), alList(alSym("cl_dr2"), alSym("i64"), 0)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_batch")), 56, 0), alList(alSym("set!"), alUnquote(actSym), alSym("cl_batch")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_batch")), 16, 1), alList(alSym("while"), alList(alSym("!="), alSym("cl_cur2"), 0), alList(alSym("let"), alList(alList(alSym("cl_nx2"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_cur2")), 56))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_cur2")), 56, 0), alList(alSym("storex"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128128)), alList(alSym("and"), alList(alSym("+"), alSym("cl_b"), alSym("cl_dr2")), 255), 8, 0, alSym("cl_cur2")), alList(alSym("set!"), alSym("cl_dr2"), alList(alSym("+"), alSym("cl_dr2"), 1)), alList(alSym("set!"), alSym("cl_cur2"), alSym("cl_nx2")))), alList(alSym("if"), alList(alSym(">"), alSym("cl_dr2"), 0), alList(alSym("let"), alList(alList(alSym("cl_nb2"), alSym("i64"), alList(alSym("+"), alSym("cl_b"), alSym("cl_dr2")))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128064)), 0, alSym("cl_nb2")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(tcSym), 128000)), 0, alSym("cl_nb2")), alList(alSym("fence")), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alUnquote(wSym)))))))))
}

// Build an Alien-S lock-free Split Chase-Lev steal loop from victim's public [CL_TOP .. CL_SPLIT) into thief w
// (zero victim.lock, zero w.lock). Steals up to clamp(v_cl / 2, 1, 16) actors via single-element cas(CL_TOP, t, t+1).
func xaAcrClStealVictimForm(wSym any, widSym any, victimSym any, vStcSym any, vClSym any, snapSym any) any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("cl_want"), alSym("i64"), alList(alSym("shr"), alUnquote(vClSym), 1)), alList(alSym("cl_lim"), alSym("i64"), alList(alSym("if"), alList(alSym("<"), alSym("cl_want"), 1), 1, alList(alSym("if"), alList(alSym(">"), alSym("cl_want"), 16), 16, alSym("cl_want")))), alList(alSym("cl_got"), alSym("i64"), 0), alList(alSym("cl_fail"), alSym("i64"), 0), alList(alSym("cl_first"), alSym("i64"), 0)), alList(alSym("while"), alList(alSym("and"), alList(alSym("<"), alSym("cl_got"), alSym("cl_lim")), alList(alSym("<"), alSym("cl_fail"), 3)), alList(alSym("let"), alList(alList(alSym("cl_st"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(vStcSym), 127936)), 0))), alList(alSym("fence")), alList(alSym("let"), alList(alList(alSym("cl_ss"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(vStcSym), 128000)), 0))), alList(alSym("if"), alList(alSym(">="), alSym("cl_st"), alSym("cl_ss")), alList(alSym("break"))), alList(alSym("let"), alList(alList(alSym("cl_sa"), alSym("i64"), alList(alSym("loadx"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(vStcSym), 128128)), alList(alSym("and"), alSym("cl_st"), 255), 8, 0))), alList(alSym("let-mv"), alList(alList(alSym("_cl_so"), alSym("i64")), alList(alSym("cl_sok"), alSym("b1"))), alList(alSym("cas"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(vStcSym), 127936)), 0, alSym("cl_st"), alList(alSym("+"), alSym("cl_st"), 1)), alList(alSym("if"), alSym("cl_sok"), alList(alSym("progn"), alList(alSym("set!"), alSym("cl_fail"), 0), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alUnquote(vStcSym), 127944)), 0, 1), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_sa")), 8, alUnquote(widSym)), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_sa")), 56, 0), alList(alSym("if"), alList(alSym("=="), alSym("cl_first"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_sa")), 16, 1), alList(alSym("set!"), alSym("cl_first"), alSym("cl_sa"))), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_sa")), 16, 0), alUnquote(xaAcrClPushPubForm(wSym, alSym("cl_sa"), nil)))), alList(alSym("set!"), alSym("cl_got"), alList(alSym("+"), alSym("cl_got"), 1))), alList(alSym("set!"), alSym("cl_fail"), alList(alSym("+"), alSym("cl_fail"), 1)))))))), alList(alSym("if"), alList(alSym("!="), alSym("cl_first"), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(snapSym)), 8, 0), alList(alSym("let"), alList(alList(alSym("cl_ldp"), alSym("i64"), alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alUnquote(wSym)), 48), 127576))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_ldp")), 0, alList(alSym("+"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("cl_ldp")), 0), alSym("cl_got")))), alList(alSym("if"), alList(alSym(">"), alSym("cl_got"), 1), alList(alSym("call-void"), "rt_acr_wake_sleeping_peer", alUnquote(wSym)), alList(alSym("if"), alList(alSym("and"), alList(alSym(">"), alUnquote(vClSym), alSym("cl_got")), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("sym-addr"), "acr_idle_sleepers")), 0), 0)), alList(alSym("call-void"), "rt_acr_signal_sleeping_peer", alUnquote(wSym)))), alList(alSym("ret"), alSym("cl_first"))))))
}

// Build the direct act -> next switch body inside rt_acr_park_wait_io (caller holds w.lock and verified
// next != 0, next != act, next+24 != 0, next+32 != 0, act+216 == 0). Releases w.lock on resume via w+96 = w - 64.
func xaAcrClParkIoSwitchForm() any {
	return []any{
		alSym("let"),
		[]any{
			[]any{
				alSym("ntc"),
				alSym("i64"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 32},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 16, 5},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("act")},
			120,
			[]any{
				alSym("+"),
				[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 120},
				1,
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("act")}, 128, 0},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntc"), 122896}},
			0,
			alSym("w"),
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 16, 1},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntc"), 122912}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntc"), 122928}},
			0,
			0,
		},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ntc"), 122880}},
			0,
			[]any{
				alSym("if"),
				[]any{
					alSym("=="),
					[]any{alSym("load-acq"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 192},
					2,
				},
				0,
				[]any{
					alSym("load-acq"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slice_budget"}},
					0,
				},
			},
		},
		[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w")}, 88, alSym("next")},
		[]any{
			alSym("store"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("w")},
			96,
			[]any{alSym("-"), alSym("w"), 64},
		},
		[]any{
			alSym("store-rel"),
			alSym("i64"),
			[]any{alSym("i64->ptr"), alSym("w")},
			120,
			[]any{alSym("+"), alSym("streak"), 1},
		},
		[]any{alSym("set!"), alSym("handed"), 1},
		[]any{
			alSym("call-void"),
			"rt_acr_ctx_switch",
			[]any{alSym("+"), alSym("act"), 24},
			[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("next")}, 24},
			alSym("ntc"),
		},
		[]any{
			alSym("let"),
			[]any{
				[]any{
					alSym("w2"),
					alSym("i64"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), []any{alSym("tc-load"), alSym("base")}, 122896}},
						0,
					},
				},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), alSym("w2"), 0},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("prev"),
							alSym("i64"),
							[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w2")}, 96},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("prev"), 0},
						[]any{
							alSym("progn"),
							[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("w2")}, 96, 0},
							[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("prev")}, 64, 0},
						},
					},
				},
			},
		},
	}
}

// Build the direct actor -> actor I/O handoff + empty-queue inline non-blocking epoll shard poll for rt_acr_park_wait_io.
// Allows up to 63 consecutive direct handoffs when the worker has no active actor timers (15 when timers exist).
// When local queues (w+8, w+80, Split Chase-Lev) are all empty, polls the own shard with take_first=1 so the first
// woken actor switches directly without a push/pop round-trip on w+8 or a peer-wake fence on single-event batches.
func xaAcrClParkIoHandoffForm() any {
	return alQuasiquote(alList(alSym("let*"), alList(alList(alSym("stc"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 48)), alList(alSym("th0"), alSym("i64"), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 24)), alList(alSym("slim"), alSym("i64"), alList(alSym("if"), alList(alSym("or"), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 126472)), 0), 0), alList(alSym("and"), alList(alSym("!="), alSym("th0"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("th0")), 0), 0))), 15, alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 80), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 130304)), 0), 0)), 127, 63)))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 184), 0), alList(alSym("<"), alSym("streak"), alSym("slim")), alList(alSym("=="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 144), 0)), alList(alSym("progn"), alList(alSym("impl"), alList(alSym("acr-no-reactor"), alList(alSym("progn"))), alList(alSym("portable"), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 80), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 130304)), 0), 0), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 192), 0), alList(alSym("<="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128064)), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128072)), 0)), alList(alSym("!="), alList(alSym("call"), "rt_acr_reactor_shard_has_waiters", alSym("w")), 0)), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("oa_p")), 0, 0), alList(alSym("call-void"), "rt_acr_reactor_poll_shard", alSym("w"), 0, 0, 1, alSym("oa_p")), alList(alSym("let"), alList(alList(alSym("next"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("oa_p")), 0))), alList(alSym("if"), alList(alSym("!="), alSym("next"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("next"), alSym("act")), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 24), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 32), 0)), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("progn"), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 16, 0), alList(alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("next")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0), alList(alSym("continue")))), alUnquote(xaAcrClParkIoSwitchForm())), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 16, 0), alList(alSym("call-void"), "rt_acr_runq_push_locked", alSym("w"), alSym("next")), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("continue"))))), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("continue"))), alList(alSym("if"), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128080)), 0, 1))))))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("handed"), 0), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8), 0)), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("progn"), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0), alList(alSym("continue")))), alList(alSym("let"), alList(alList(alSym("next"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8))), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("next"), 0), alList(alSym("!="), alSym("next"), alSym("act")), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 24), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 32), 0)), alList(alSym("let"), alList(alList(alSym("nxt"), alSym("i64"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 56)), alList(alSym("ql_d"), alSym("i64"), alList(alSym("-"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152), 1))), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 56, 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 8, alSym("nxt")), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 152, alSym("ql_d")), alList(alSym("if"), alList(alSym("=="), alSym("ql_d"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("<="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128064)), 0), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 127936)), 0)), alList(alSym("=="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 130304)), 0), 0)), alList(alSym("xadd"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 160, 1))), alList(alSym("if"), alList(alSym("=="), alSym("nxt"), 0), alList(alSym("store"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 16, 0)), alUnquote(xaAcrClParkIoSwitchForm())), alList(alSym("call-void"), "rt_spin_unlock", alSym("w")))))), alList(alSym("if"), alList(alSym("and"), alList(alSym("=="), alSym("handed"), 0), alList(alSym(">"), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128064)), 0), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alList(alSym("+"), alSym("stc"), 128072)), 0))), alList(alSym("let"), alList(alList(alSym("next"), alSym("i64"), 0)), alUnquote(xaAcrClPopTopForm(alSym("w"), alSym("next"))), alList(alSym("if"), alList(alSym("!="), alSym("next"), 0), alList(alSym("if"), alList(alSym("and"), alList(alSym("!="), alSym("next"), alSym("act")), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 24), 0), alList(alSym("!="), alList(alSym("load"), alSym("i64"), alList(alSym("i64->ptr"), alSym("next")), 32), 0)), alList(alSym("progn"), alList(alSym("if"), alList(alSym("!="), alList(alSym("xchg"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 1), 0), alList(alSym("call-void"), "rt_spin_lock", alSym("w"))), alList(alSym("if"), alList(alSym("!="), alList(alSym("load-acq"), alSym("i64"), alList(alSym("i64->ptr"), alSym("act")), 216), 0), alList(alSym("progn"), alUnquote(xaAcrClPushForm(alSym("w"), alSym("next"), true)), alList(alSym("store-rel"), alSym("i64"), alList(alSym("i64->ptr"), alSym("w")), 0, 0), alList(alSym("continue")))), alUnquote(xaAcrClParkIoSwitchForm())), alUnquote(xaAcrClPushForm(alSym("w"), alSym("next"), nil))))))))))
}

// Construct the combined ACR runtime + dirty I/O + epoll reactor + par manifest for x86-64 compilation.
// local
func xaAcrCFullManifest() any {
	return xaAcrCFullManifestR15(nil)
}

// Build the x86-64 ACR manifest; r15-p selects the tc-r15 (x86-64 Android) context switch and poll, which never
// touch %gs, FSGSBASE or arch_prctl, in place of the GS-based Linux ones, and the Android reactor stubs (io_uring and
// epoll_pwait2 return -ENOSYS without a syscall).
// local
func xaAcrCFullManifestR15(r15P any) any {
	allForms := xaAppendFast(
		xaAcrRtForms(),
		xaAppendFast(
			xaAcrDioForms(),
			xaAppendFast(xaAcrReactorForms(), xaAppendFast(xaAcrParForms(), xaAcrLibForms())),
		),
	)
	allSigs := xaAppendFast(
		xaAcrRtExpectedSigs(),
		xaAppendFast(
			xaAcrDioExpectedSigs(),
			xaAppendFast(
				xaAcrReactorExpectedSigs(),
				xaAppendFast(xaAcrParExpectedSigs(), xaAcrLibExpectedSigs()),
			),
		),
	)
	allAsm := xaAppendFast(
		xaAcrCPatchSwitchIr(func() any { if alTruthy(r15P) { return xaAcrRtAsmIrR15() }; return xaAcrRtAsmIr() }()),
		func() any { if alTruthy(r15P) { return xaAcrReactorX64AsmIrAndroid() }; return xaAcrReactorX64AsmIr() }(),
	)
	allRoots := xaAppendFast(xaAcrRtAsmRoots(), xaAcrReactorAsmRoots(true))
	allData := xaAppendFast(
		xaAcrRtDataIr(),
		xaAppendFast(
			xaAcrDioDataIr(),
			xaAppendFast(xaAcrReactorDataIr(), xaAppendFast(xaAcrParDataIr(), xaAcrUringDataIr())),
		),
	)
	allDlbls := xaAppendFast(
		xaAcrRtDataLabels(),
		xaAppendFast(
			xaAcrDioDataLabels(),
			xaAppendFast(
				xaAcrReactorDataLabels(),
				xaAppendFast(xaAcrParDataLabels(), xaAcrUringDataLabels()),
			),
		),
	)
	allRelocs := xaAppendFast(
		xaAcrRtRelocTargets(),
		xaAppendFast(
			xaAcrDioRelocTargets(),
			xaAppendFast(xaAcrReactorRelocTargets(), xaAcrParRelocTargets()),
		),
	)
	return xaAcrMkManifest(
		"xa_acr_runtime_dio_reactor_par",
		allForms,
		allSigs,
		nil,
		allAsm,
		allRoots,
		allData,
		allDlbls,
		allRelocs,
	)
}

// ACR front half honoring `--caps` (caps-str, "all" when unrestricted), `--check-contracts` and `-g` (dbg: the module's
// `:dbg` value). Default options take `xa-acr-front` unchanged (byte-identical builds); otherwise the module is
// prepared with the static capability check and contract flags, flagged `:dbg`, and runs the canonical front half.
// !caps: (!jit !io !try)
func xaAcrFrontOpts(forms any, o2P any, preemptP any, jitMsg any, capsStr any, contracts any, dbg any) any {
	if (alEqual(capsStr, "all") && (contracts == nil) && (dbg == nil)) {
		return xaAcrFront(forms, o2P, preemptP, jitMsg)
	} else {
		cmod00 := xaAirPrepCmodOpts(forms, capsStr, true, nil, true, o2P, contracts, nil, true)
		cmod01 := func() any { if (dbg == nil) { return cmod00 }; return xaCmodUpd(cmod00, _dbg, dbg) }()
		cmod0 := func() any { if alTruthy(preemptP) { return xaCmodWithAcrPreempt(cmod01) }; return cmod01 }()
		topFn := xaAirPickTopFn(xaCmodXcmfuns(cmod0), 0)
		nF0 := alWrap((xaListLen(xaCmodXcmfunord(cmod0)) + xaListLen(xaCmodXcmtops(cmod0))))
		parP := ((xaCmodSandboxP(cmod0) == nil) &&
			(xaCmodCaps(cmod0) == nil) &&
			(nF0 >= 160) &&
			(xaAirWproofModuleProposalsP(cmod0) == nil))
		lw := xaAcrCFrontLower(cmod0, topFn, xaAirBuildFnLblMap(cmod0, topFn), parP)
		cmod0b := nth(1, lw)
		lmod := nth(3, lw)
		if alTruthy(xaAirRtModUsesJitP(lmod)) {
			panic(jitMsg)
		} else {
			pr := xaAcrAuditAndRewriteMod(lmod, cmod0b, xaAirRtCollectBcloRefs(lmod, cmod0b), preemptP)
			return []any{topFn, nth(0, lw), cmod0b, nth(2, lw), nth(0, pr), nth(1, pr), nth(2, pr)}
		}
	}
}

// Lowering step of the canonical ACR front half (`xa-acr-front`'s replay path): the 8-chunk parallel lowering for
// parallel-size programs (par-p) or whole-module lowering plus AIR optimization; returns (fn-lbl-map cmod0b data-map
// lmod).
// local
func xaAcrCFrontLower(cmod0 any, topFn any, fnLblMap0 any, parP any) any {
	if alTruthy(parP) {
		sr := xaAirLScanCmod(cmod0, topFn, nil)
		if alTruthy(xaAirErrP(sr)) {
			panic(alTail(sr))
		} else {
			defs := nth(1, alTail(sr))
			nDefs := xaListLen(defs)
			tasks := xaAirSplitChunksLoop(
				defs,
				0,
				8,
				alDiv(nDefs, 8),
				alMod(nDefs, 8),
				0,
				1000000,
				nth(0, alTail(sr)),
				topFn,
				xaAirLCmodPureCloP(cmod0, true),
				nil,
				nil,
				nil,
			)
			mpr := xaAirMergeLowerChunks(pmapVec(xaAirM4bParVhlChunk, tasks), 0, nil, nil)
			lfuncs := alHead(mpr)
			fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
			return []any{
				fnLblMap,
				xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0),
				xaAirBuildDataMapLoop(alTail(mpr), map[any]any{}),
				xaAirMkMod("module", alTail(mpr), lfuncs, []any{"target-independent"}),
			}
		}
	} else {
		lr := xaAirLLowerModCmodOpts(cmod0, topFn, []any{"module", true, nil})
		hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
		lmod := xaAirOptCompileHmod(nil, hmod)
		lfuncs := xaAirModFuncs(lmod)
		fnLblMap := xaAirRegLiftedLamsLoop(lfuncs, fnLblMap0, 0)
		return []any{
			fnLblMap,
			xaAirEmitLamClos(lfuncs, fnLblMap, topFn, cmod0),
			xaAirBuildDataMapLoop(xaAirModData(hmod), map[any]any{}),
			lmod,
		}
	}
}

// Route rt_gc_entry's call from stock rt_gc_run to ACR's pooled rt_acr_gc_run (fails closed if missing).
// local
func xaAcrCGcRunGateX64(ir any, seen any, acc any) any {
	if (ir == nil) {
		if alTruthy(seen) {
			return reverse(acc)
		} else {
			panic("acr-compile: rt_gc_entry call to rt_gc_run missing")
		}
	} else if (alEqual(alHead(ir), []any{9, "rt_gc_run"}) || alEqual(alHead(ir), []any{"call", "rt_gc_run"})) {
		return xaAcrCGcRunGateX64(alTail(ir), true, alCons([]any{alHead(alHead(ir)), "rt_acr_gc_run"}, acc))
	} else {
		return xaAcrCGcRunGateX64(alTail(ir), seen, alCons(alHead(ir), acc))
	}
}

// Link the shaken stock runtime for an x86-64 ACR ELF, routing rt_gc_entry to ACR's pooled rt_acr_gc_run.
// local
func xaAcrCStage2Rt(uRefs any, cmod0b any, bcloRefs0 any) any {
	bcloTbl := xaAirRtBcloTable()
	index := xaCompTmplIndex(xaAirM4bTmplTexts())
	raw := xaAirM4bSelectRtRawPrep(uRefs, cmod0b, nil, bcloRefs0, nil, bcloTbl, index, nil, nil)
	rtData := nth(0, raw)
	rtRforms := nth(1, raw)
	rtFnLblMap := nth(3, raw)
	cliMainP := xaAirM4bMainExportP(cmod0b)
	tramp := xaAcrCGcRunGateX64(xaAirM4bTrampolineIrOpts(cliMainP), nil, nil)
	sst1a := xaStreamAddIr(tramp, 4194304, xaStreamNew(xaElfCodeOff(), nil))
	stubs := xaAirM4bNonjitStubsIr(nth(4, raw))
	sst1 := func() any { if (stubs == nil) { return sst1a }; return xaStreamAddIr(stubs, 4194304, sst1a) }()
	rpr := xaAirParLowerCompileRt(
		rtRforms,
		"x86-64",
		nth(2, raw),
		bcloTbl,
		rtData,
		rtFnLblMap,
		nil,
		cmod0b,
		sst1,
		index,
	)
	bcloRefs := xaAirM4bMergeBclos(bcloRefs0, xaAirRtBcloRefsFromFnLists(nth(2, rpr), rtData, nil, bcloTbl))
	return []any{nth(0, rpr), nth(1, rpr), bcloRefs}
}

// Compile user forms with the bundled ACR green-actor runtime into a packed static ELF64 binary.
// Runs the shared ACR front half (stage 1, fail-closed JIT-host rejection, audit/rewrite + preemption poll pass),
// live-lowers only the reachable routines of the validated ACR runtime manifest, tree-shakes stock runtime via
// merged refs, verifies every user function post-RA CFG when preempt-p is truthy, and emits extended static .data.
// caps-str/contracts/dbg are those of `xa-acr-front-opts`; a `:dbg` module returns the `xa-dwarf-finish-elf` capture.
// local
// !caps: (!jit !io !try)
func xaAcrCompileUserForms(forms any, o2P any, preemptP any, capsStr any, contracts any, dbg any) any {
	fr := xaAcrFrontOpts(
		forms,
		o2P,
		preemptP,
		"acr-compile: JIT-host compilation is not supported by the ACR runtime",
		capsStr,
		contracts,
		dbg,
	)
	topFn := nth(0, fr)
	fnLblMap0 := nth(1, fr)
	cmod0b := nth(2, fr)
	dataMap := nth(3, fr)
	lmod1 := nth(4, fr)
	bcloRefs1 := nth(5, fr)
	fnLblMap := xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap0))))
	man := xaAcrCFullManifest()
	manifest := xaAcrPrepareManifest(man)
	stockRaw := alTail(manifest)
	vr := alHead(manifest)
	if (!alTruthy(xaAcrOkP(vr))) {
		panic(alTail(vr))
	} else if (!(xaAcrManBridgeMap(man) == nil)) {
		panic("acr-compile: unexpected bridge-map in bundled ACR runtime manifest")
	} else {
		vv := alTail(vr)
		optData := nth(0, vv)
		optRforms0 := nth(1, vv)
		optSigs := nth(2, vv)
		optLbls := nth(3, vv)
		asmNorm := nth(4, vv)
		dataNorm0 := nth(5, vv)
		userLfuncs := xaAirModFuncs(lmod1)
		uRefs0 := xaAirRtShakeScanModFns(userLfuncs, nil)
		hasStPut := xaAcrRefsHasP("rt_b_recv_stash_put", uRefs0)
		hasStTake := xaAcrRefsHasP("rt_b_recv_stash_take", uRefs0)
		optUserRefs0 := xaAcrAddStashOptRefs(
			uRefs0,
			func() any { if (bcloRefs1 == nil) { return uRefs0 }; return xaRevPrepend(bcloRefs1, uRefs0) }(),
		)
		optUserRefs1 := alCons("rt_acr_gc_run", optUserRefs0)
		optUserRefs := func() any { if alTruthy(preemptP) { return alCons("rt_acr_poll_slow", optUserRefs1) }; return optUserRefs1 }()
		asmOptRefs := xaAcrScanX64AsmRefs(asmNorm, nil)
		shaken := xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, "x86-64")
		optRforms := nth(0, shaken)
		dataNorm := nth(1, shaken)
		mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
		mergedLbls := xaAcrMergeMap(optLbls, nth(3, stockRaw))
		optFns0 := xaAirRtLowerRoutines(optRforms, nth(3, shaken), mergedSigs)
		optFns := xaAirLFixEffectsOpts(optFns0, true)
		_asmOk := xaAcrCCheckAsmCalls(optFns, xaAcrManAsmRoots(man))
		optLmod := xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"})
		ver := xaAcrVerifyModPar(optLmod, true)
		if (nth(0, ver) == nil) {
			panic(alCat("acr-compile: optional AIR verification failed: ", xaBeX64JoinErrs(nth(1, ver))))
		} else {
			uRefs1 := xaAcrDropStashRefs(xaAirRtShakeScanModFns(optFns, uRefs0), nil)
			asmRefs := xaAcrRtStockAsmRefs()
			uRefs := func() any { if (asmRefs == nil) { return uRefs1 }; return xaAppendFast(asmRefs, uRefs1) }()
			s2 := xaAcrCStage2Rt(uRefs, cmod0b, bcloRefs1)
			cmod0d := nth(0, s2)
			sst2 := nth(1, s2)
			bcloRefs := nth(2, s2)
			optDm := xaBeX64BuildDataMapLoop(optData, map[any]any{})
			opr := xaAcrCCompileOptFns(optFns, optData, mergedLbls, optDm, cmod0d, sst2)
			cmodOpt := xaCmodUpd(alHead(opr), _code, nil)
			sstOpt0 := alTail(opr)
			stIr0 := func() any { if alTruthy(hasStPut) { return xaNormInsts([]any{[]any{"label", "rt_b_recv_stash_put"}, []any{"jmp", "rt_acr_recv_stash_put"}}) }; return nil }()
			stIr := func() any {
				if alTruthy(hasStTake) {
					return xaAppendFast(
						stIr0,
						xaNormInsts([]any{[]any{"label", "rt_b_recv_stash_take"}, []any{"jmp", "rt_acr_recv_stash_take"}}),
					)
				} else {
					return stIr0
				}
			}()
			asmLive := xaAppendFast(stIr, xaAcrShakeAsm(asmNorm, 0, shaken))
			sstOpt := func() any { if (asmLive == nil) { return sstOpt0 }; return xaStreamAddIr(asmLive, 4194304, sstOpt0) }()
			fSp := xaAirSplitTopFn(userLfuncs, topFn, xaCmodXcmfuns(cmodOpt), nil, nil)
			fpr := xaAcrCCompileUserFns(
				alHead(fSp),
				xaAirModData(lmod1),
				fnLblMap,
				dataMap,
				cmodOpt,
				o2P,
				preemptP,
				sstOpt,
				0,
			)
			cmod1 := xaCmodUpd(nth(0, fpr), _code, nil)
			sst3 := nth(1, fpr)
			tpr := xaAcrCCompileTopFns(
				alTail(fSp),
				fnLblMap,
				dataMap,
				cmod1,
				o2P,
				preemptP,
				xaAirRaTargetX64(),
				nil,
				nth(2, fpr),
			)
			ipr := xaAirM4bCompileInitProgram(nth(0, tpr), topFn, sst3)
			modf := alHead(ipr)
			sstf := xaAirStreamIrs(nth(1, tpr), alTail(ipr))
			bcloRefsF := xaAirM4bMergeBclos(bcloRefs, xaAirRtCollectBcloRefs(nil, modf))
			rtdata0 := xaAirM4bRtDataOpts(bcloRefsF, nil)
			mf := nth(2, tpr)
			dataSplit := xaAcrUringSplitData(dataNorm)
			rtdata := xaAppendFast(
				rtdata0,
				alCons([]any{xaOpId("align8")}, xaAcrCPatchMaxFrame(alHead(dataSplit), mf, nil)),
			)
			udata := xaAppendFast(xaBuildUserData(modf), alTail(dataSplit))
			return xaDwarfFinishElf(modf, sstf, rtdata, udata, nil)
		}
	}
}

// Return the --acr --lib joinable-thread start wrapper and never-unmapped chunk ledger routines.
// local
func xaAcrLibThreadRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_spawn_tc",
			[]any{
				[]any{alSym("entry"), alSym("i64")},
				[]any{alSym("arg"), alSym("i64")},
				[]any{alSym("tc"), alSym("i64")},
				[]any{alSym("out_tid"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_lock"}},
							[]any{alSym("tp"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_tab"}},
							[]any{alSym("np"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("tab"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0},
								},
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("=="), alSym("tab"), 0},
								[]any{
									alSym("progn"),
									[]any{alSym("set!"), alSym("tab"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 8192}},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("tab"), 0}, []any{alSym("u>"), alSym("tab"), -4096}},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
											[]any{alSym("ret"), -12},
										},
									},
									[]any{alSym("store-rel"), alSym("i64"), []any{alSym("i64->ptr"), alSym("tp")}, 0, alSym("tab")},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("n"), 512},
								[]any{
									alSym("progn"),
									[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
									[]any{alSym("ret"), -11},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("rc"),
										alSym("i64"),
										[]any{
											alSym("call"),
											"rt_pal_thread_spawn_tc_opts",
											alSym("entry"),
											alSym("arg"),
											alSym("tc"),
											alSym("out_tid"),
											1,
											0,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("<"), alSym("rc"), 0},
									[]any{
										alSym("progn"),
										[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
										[]any{alSym("ret"), alSym("rc")},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("n"), 4}}},
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("out_tid")}, 0},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("n"), 4}}},
									8,
									alSym("tc"),
								},
								[]any{
									alSym("store-rel"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("np")},
									0,
									[]any{alSym("+"), alSym("n"), 1},
								},
								[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
								[]any{alSym("ret"), 0},
							},
						},
					},
				},
				[]any{
					alSym("portable"),
					[]any{
						alSym("tailcall"),
						"rt_pal_thread_spawn_tc",
						alSym("entry"),
						alSym("arg"),
						alSym("tc"),
						alSym("out_tid"),
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_thr_forget",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("tc"), alSym("i64"), []any{alSym("tc-load"), alSym("base")}},
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_lock"}},
							[]any{
								alSym("tab"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_tab"}},
									0,
								},
							},
							[]any{alSym("np"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("n"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("np")}, 0},
								},
							},
							[]any{
								alSym("while"),
								[]any{alSym("<"), alSym("i"), alSym("n")},
								[]any{
									alSym("if"),
									[]any{
										alSym("=="),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}}},
											8,
										},
										alSym("tc"),
									},
									[]any{
										alSym("progn"),
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}}},
											0,
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), []any{alSym("-"), alSym("n"), 1}, 4}},
												},
												0,
											},
										},
										[]any{
											alSym("store"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}}},
											8,
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), []any{alSym("-"), alSym("n"), 1}, 4}},
												},
												8,
											},
										},
										[]any{
											alSym("store-rel"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), alSym("np")},
											0,
											[]any{alSym("-"), alSym("n"), 1},
										},
										[]any{alSym("break")},
									},
								},
								[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{
							alSym("call-ext-raw-void"),
							"pthread_detach",
							0,
							[]any{alSym("call-ext-raw"), "pthread_self", 0},
						},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_track",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("len"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{
						alSym("let"),
						[]any{
							[]any{alSym("lk"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_thr_lock"}},
							[]any{alSym("hp"), alSym("i64"), []any{alSym("sym-addr"), "acr_lib_map_tab"}},
						},
						[]any{alSym("call-void"), "rt_spin_lock", alSym("lk")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("pg"),
									alSym("i64"),
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0},
								},
							},
							[]any{
								alSym("if"),
								[]any{
									alSym("or"),
									[]any{alSym("=="), alSym("pg"), 0},
									[]any{
										alSym(">="),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pg")}, 8},
										255,
									},
								},
								[]any{
									alSym("let"),
									[]any{[]any{alSym("nb"), alSym("i64"), []any{alSym("call"), "rt_pal_mmap_anon_raw", 4096}}},
									[]any{
										alSym("if"),
										[]any{alSym("or"), []any{alSym("<="), alSym("nb"), 0}, []any{alSym("u>"), alSym("nb"), -4096}},
										[]any{
											alSym("progn"),
											[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
											[]any{alSym("ret")},
										},
									},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("nb")}, 0, alSym("pg")},
									[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hp")}, 0, alSym("nb")},
									[]any{alSym("set!"), alSym("pg"), alSym("nb")},
								},
							},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("c"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pg")}, 8},
									},
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pg"), []any{alSym("shl"), alSym("c"), 4}}},
									16,
									alSym("addr"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pg"), []any{alSym("shl"), alSym("c"), 4}}},
									24,
									alSym("len"),
								},
								[]any{
									alSym("store"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), alSym("pg")},
									8,
									[]any{alSym("+"), alSym("c"), 1},
								},
							},
						},
						[]any{alSym("call-void"), "rt_spin_unlock", alSym("lk")},
						[]any{alSym("ret")},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret")}},
			},
		},
	}
}

// Return the --acr --lib wakeup and stop/join routines: kick every idle ACR thread, then stop, join and free them.
// local
func xaAcrLibStopRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_bump_wake",
			[]any{[]any{alSym("addr"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{alSym("xadd"), alSym("i64"), []any{alSym("i64->ptr"), alSym("addr")}, 0, 1},
			[]any{
				alSym("impl"),
				[]any{
					alSym("apple"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("b"),
								alSym("i64"),
								[]any{
									alSym("+"),
									[]any{alSym("sym-addr"), "rt_pal_futex_table"},
									[]any{alSym("shl"), []any{alSym("and"), []any{alSym("shr"), alSym("addr"), 3}, 63}, 7},
								},
							},
						},
						[]any{alSym("call-ext-raw-void"), "pthread_mutex_lock", 0, alSym("b")},
						[]any{
							alSym("call-ext-raw-void"),
							"pthread_cond_broadcast",
							0,
							[]any{alSym("+"), alSym("b"), 64},
						},
						[]any{alSym("call-ext-raw-void"), "pthread_mutex_unlock", 0, alSym("b")},
					},
				},
				[]any{
					alSym("portable"),
					[]any{alSym("sys-void"), alSym("futex"), alSym("addr"), 129, 2147483647, 0, 0, 0},
				},
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_wake_all",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("warr"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_workers_ptr"}},
							0,
						},
					},
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("shs"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
							0,
						},
					},
					[]any{
						alSym("nsh"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
							0,
						},
					},
					[]any{
						alSym("sbase"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
							0,
						},
					},
					[]any{
						alSym("ns"),
						alSym("i64"),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
							0,
						},
					},
					[]any{alSym("one"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 32}}},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("one")}, 0, 1},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("warr"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nw")},
						[]any{
							alSym("call-void"),
							"rt_acr_lib_bump_wake",
							[]any{alSym("+"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i"), 192}}, 32},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("i"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shs"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("nsh")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("ev"),
									alSym("i64"),
									[]any{
										alSym("load"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("shs"), []any{alSym("shl"), alSym("i"), 7}}},
										16,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym(">="), alSym("ev"), 0},
								[]any{alSym("sys-void"), alSym("write"), alSym("ev"), alSym("one"), 8},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("set!"), alSym("i"), 0},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sbase"), 0},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("i"), alSym("ns")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("sb"),
									alSym("i64"),
									[]any{alSym("+"), alSym("sbase"), []any{alSym("shl"), alSym("i"), 7}},
								},
							},
							[]any{
								alSym("impl"),
								[]any{
									alSym("apple"),
									[]any{
										alSym("let"),
										[]any{[]any{alSym("kp"), alSym("ptr"), []any{alSym("i64->ptr"), alSym("one")}}},
										[]any{alSym("store"), alSym("i64"), alSym("kp"), 0, 1},
										[]any{alSym("store"), alSym("i16"), alSym("kp"), 8, []any{alSym("trunc"), alSym("i16"), -10}},
										[]any{alSym("store"), alSym("i16"), alSym("kp"), 10, []any{alSym("trunc"), alSym("i16"), 0}},
										[]any{
											alSym("store"),
											alSym("i32"),
											alSym("kp"),
											12,
											[]any{alSym("trunc"), alSym("i32"), 16777216},
										},
										[]any{alSym("store"), alSym("i64"), alSym("kp"), 16, 0},
										[]any{alSym("store"), alSym("i64"), alSym("kp"), 24, 0},
										[]any{
											alSym("call-ext-raw-void"),
											"kevent",
											0,
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
											alSym("one"),
											1,
											0,
											0,
											0,
										},
										[]any{alSym("store"), alSym("i64"), alSym("kp"), 0, 1},
									},
								},
								[]any{
									alSym("portable"),
									[]any{
										alSym("let"),
										[]any{
											[]any{
												alSym("ev"),
												alSym("i64"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16},
											},
										},
										[]any{
											alSym("if"),
											[]any{alSym(">="), alSym("ev"), 0},
											[]any{alSym("sys-void"), alSym("write"), alSym("ev"), alSym("one"), 8},
										},
									},
								},
							},
						},
						[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
					},
				},
				[]any{alSym("call-void"), "rt_acr_lib_bump_wake", []any{alSym("sym-addr"), "acr_ctrl_q_futex"}},
				[]any{alSym("call-void"), "rt_acr_lib_bump_wake", []any{alSym("sym-addr"), "acr_dio_q_futex"}},
				[]any{
					alSym("call-void"),
					"rt_acr_lib_bump_wake",
					[]any{alSym("sym-addr"), "acr_dio_fast_q_futex"},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_stop_threads",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("tab"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_tab"}},
									0,
								},
							},
							[]any{
								alSym("n"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
									0,
								},
							},
							[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
							[]any{alSym("waited"), alSym("i64"), 0},
							[]any{alSym("i"), alSym("i64"), 0},
						},
						[]any{
							alSym("if"),
							[]any{alSym("or"), []any{alSym("=="), alSym("tab"), 0}, []any{alSym("=="), alSym("n"), 0}},
							[]any{alSym("ret"), 0},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_stopping"}},
							0,
							1,
						},
						[]any{alSym("fence")},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
						[]any{
							alSym("while"),
							[]any{alSym("=="), 1, 1},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("live"), alSym("i64"), 0}},
								[]any{alSym("set!"), alSym("i"), 0},
								[]any{
									alSym("while"),
									[]any{alSym("<"), alSym("i"), alSym("n")},
									[]any{
										alSym("if"),
										[]any{
											alSym("=="),
											[]any{
												alSym("load-acq"),
												alSym("i64"),
												[]any{
													alSym("i64->ptr"),
													[]any{
														alSym("+"),
														[]any{
															alSym("load"),
															alSym("i64"),
															[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}}},
															8,
														},
														192,
													},
												},
												0,
											},
											0,
										},
										[]any{alSym("set!"), alSym("live"), []any{alSym("+"), alSym("live"), 1}},
									},
									[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
								},
								[]any{alSym("if"), []any{alSym("=="), alSym("live"), 0}, []any{alSym("break")}},
								[]any{alSym("if"), []any{alSym(">="), alSym("waited"), 5000}, []any{alSym("ret"), -1}},
								[]any{
									alSym("if"),
									[]any{alSym("=="), []any{alSym("and"), alSym("waited"), 15}, 0},
									[]any{alSym("call-void"), "rt_acr_lib_wake_all"},
								},
								[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
								[]any{alSym("set!"), alSym("waited"), []any{alSym("+"), alSym("waited"), 1}},
							},
						},
						[]any{alSym("set!"), alSym("i"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("n")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("ep"),
										alSym("i64"),
										[]any{alSym("+"), alSym("tab"), []any{alSym("shl"), alSym("i"), 4}},
									},
									[]any{
										alSym("tc"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 8},
									},
								},
								[]any{
									alSym("call-ext-raw-void"),
									"pthread_join",
									0,
									[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ep")}, 0},
									0,
								},
								[]any{
									alSym("let"),
									[]any{
										[]any{
											alSym("etc"),
											alSym("i64"),
											[]any{
												alSym("load"),
												alSym("i64"),
												[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 124104}},
												0,
											},
										},
									},
									[]any{
										alSym("call-void"),
										"rt_acr_lib_drain_cap_list",
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127520}},
											0,
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127520}},
										0,
										0,
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127520}},
										8,
										0,
									},
									[]any{
										alSym("call-void"),
										"rt_acr_lib_drain_cap_list",
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127600}},
											0,
										},
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127600}},
										0,
										0,
									},
									[]any{
										alSym("store"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("tc"), 127600}},
										8,
										0,
									},
									[]any{alSym("call-void"), "rt_acr_lib_drain_old_mags", alSym("tc")},
									[]any{alSym("call-void"), "rt_acr_lib_drain_nur_mags", alSym("tc")},
									[]any{alSym("call-void"), "rt_acr_lib_zero_words", []any{alSym("+"), alSym("tc"), 127616}, 22},
									[]any{alSym("call-void"), "rt_lib_tc_free", alSym("tc")},
									[]any{
										alSym("if"),
										[]any{alSym("!="), alSym("etc"), 0},
										[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("etc"), 131072},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
							0,
							0,
						},
						[]any{alSym("ret"), 0},
					},
				},
				[]any{alSym("portable"), []any{alSym("ret"), -1}},
			},
		},
	}
}

// Return the --acr --lib reactor teardown routines: shards, fd tables, scratch regions, hazard pins and staging slabs.
// local
func xaAcrLibFreeReactorRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_free_shards",
			[]any{[]any{alSym("base"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{alSym("if"), []any{alSym("=="), alSym("base"), 0}, []any{alSym("ret")}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("sb"),
								alSym("i64"),
								[]any{alSym("+"), alSym("base"), []any{alSym("shl"), alSym("i"), 7}},
							},
							[]any{
								alSym("ep"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 8},
							},
							[]any{
								alSym("ev"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 16},
							},
							[]any{
								alSym("hp"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 96},
							},
							[]any{
								alSym("cap"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("sb")}, 112},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("ep"), 0},
							[]any{alSym("sys-void"), alSym("close"), alSym("ep")},
						},
						[]any{
							alSym("if"),
							[]any{alSym(">="), alSym("ev"), 0},
							[]any{alSym("sys-void"), alSym("close"), alSym("ev")},
						},
						[]any{
							alSym("if"),
							[]any{alSym("and"), []any{alSym("!="), alSym("hp"), 0}, []any{alSym(">"), alSym("cap"), 0}},
							[]any{
								alSym("call-void"),
								"rt_pal_munmap_raw",
								alSym("hp"),
								[]any{alSym("shl"), alSym("cap"), 4},
							},
						},
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_free_reactor",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("sbase"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
							0,
						},
					},
					[]any{
						alSym("shs"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
							0,
						},
					},
					[]any{
						alSym("nsh"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
							0,
						},
					},
					[]any{
						alSym("fst"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
							0,
						},
					},
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
							0,
						},
					},
					[]any{
						alSym("rbufs"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_rbufs"}},
							0,
						},
					},
					[]any{
						alSym("pins"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_lib_free_shards",
					alSym("sbase"),
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
						0,
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("sbase"), 0},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("sbase"), 4096},
				},
				[]any{alSym("call-void"), "rt_acr_lib_free_shards", alSym("shs"), alSym("nsh")},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("shs"), 0},
					[]any{
						alSym("call-void"),
						"rt_pal_munmap_raw",
						alSym("shs"),
						[]any{alSym("and"), []any{alSym("+"), []any{alSym("shl"), alSym("nsh"), 7}, 4095}, -4096},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("fst"), 0},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("fst"), 67108864},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("rbufs"), 0},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("rbufs"), 50200576},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("pins"), 0},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("pins"), 16384},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{alSym("ub"), alSym("i64"), []any{alSym("sym-addr"), "acr_udp_batch_cache"}},
						[]any{alSym("us"), alSym("i64"), 0},
					},
					[]any{
						alSym("while"),
						[]any{alSym("<"), alSym("us"), 4},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("up"),
									alSym("i64"),
									[]any{
										alSym("xchg"),
										alSym("i64"),
										[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("ub"), []any{alSym("shl"), alSym("us"), 3}}},
										0,
										0,
									},
								},
							},
							[]any{
								alSym("if"),
								[]any{alSym("!="), alSym("up"), 0},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("up"), 69632},
							},
						},
						[]any{alSym("set!"), alSym("us"), []any{alSym("+"), alSym("us"), 1}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tbl"), 0},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("hi0"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_hi"}},
									0,
								},
							},
							[]any{
								alSym("hi"),
								alSym("i64"),
								[]any{alSym("if"), []any{alSym("u>"), alSym("hi0"), 1048576}, 1048576, alSym("hi0")},
							},
						},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("hi")},
							[]any{
								alSym("let*"),
								[]any{
									[]any{
										alSym("slot"),
										alSym("i64"),
										[]any{alSym("+"), alSym("tbl"), []any{alSym("shl"), alSym("i"), 6}},
									},
									[]any{
										alSym("fd1"),
										alSym("i64"),
										[]any{
											alSym("and"),
											[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("slot")}, 8},
											2097151,
										},
									},
								},
								[]any{alSym("call-void"), "rt_acr_upb_spill_drop", alSym("slot")},
								[]any{
									alSym("if"),
									[]any{alSym(">"), alSym("fd1"), 0},
									[]any{alSym("sys-void"), alSym("close"), []any{alSym("-"), alSym("fd1"), 1}},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tbl"), 67108864},
					},
				},
				[]any{alSym("call-void"), "rt_acr_upb_stg_drain"},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_cap"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_upb_stg_miss"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_shard_base"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nshards"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_wshards"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_nwshards"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_fdst"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_tbl"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_hi"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_rbufs"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_fd_pins_raw"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_inited"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_inited"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_nworkers"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_inited"}},
					0,
					0,
				},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_nworkers"}},
					0,
					0,
				},
				[]any{alSym("ret")},
			},
		},
	}
}

// Return the --acr --lib scheduler and allocator teardown routines: word zeroer, magazine drains and sched free.
// local
func xaAcrLibFreeSchedRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_zero_words",
			[]any{[]any{alSym("addr"), alSym("i64")}, []any{alSym("n"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("i"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("i"), alSym("n")},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("addr"), []any{alSym("shl"), alSym("i"), 3}}},
						0,
						0,
					},
					[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_drain_cap_list",
			[]any{[]any{alSym("hd"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("pgz"),
						alSym("i64"),
						[]any{alSym("if"), []any{alSym("=="), []any{alSym("arch-id")}, 1}, 16384, 4096},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("hd"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nx"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
							},
						},
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("hd"), alSym("pgz")},
						[]any{alSym("set!"), alSym("hd"), alSym("nx")},
					},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_drain_old_mags",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("b"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 6},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("mslot"),
								alSym("i64"),
								[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 127792, []any{alSym("shl"), alSym("b"), 4}}},
							},
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
							},
							[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 65536, alSym("b")}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8, 0},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("hd"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nx"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
									},
								},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("hd"), alSym("sz")},
								[]any{alSym("set!"), alSym("hd"), alSym("nx")},
							},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_drain_nur_mags",
			[]any{[]any{alSym("tc"), alSym("i64")}},
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("b"), alSym("i64"), 0}},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 4},
					[]any{
						alSym("let*"),
						[]any{
							[]any{
								alSym("mslot"),
								alSym("i64"),
								[]any{alSym("+"), alSym("tc"), []any{alSym("+"), 130176, []any{alSym("shl"), alSym("b"), 4}}},
							},
							[]any{
								alSym("hd"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0},
							},
							[]any{alSym("sz"), alSym("i64"), []any{alSym("shl"), 32768, alSym("b")}},
						},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 0, 0},
						[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("mslot")}, 8, 0},
						[]any{
							alSym("while"),
							[]any{alSym("!="), alSym("hd"), 0},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("nx"),
										alSym("i64"),
										[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("hd")}, 0},
									},
								},
								[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("hd"), alSym("sz")},
								[]any{alSym("set!"), alSym("hd"), alSym("nx")},
							},
						},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("ret")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_free_sched",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("warr"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_workers_ptr"}},
							0,
						},
					},
					[]any{
						alSym("nw"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
							0,
						},
					},
					[]any{
						alSym("tbl"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tbl_ptr"}},
							0,
						},
					},
					[]any{
						alSym("cold"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_cold_pages"}},
							0,
						},
					},
					[]any{
						alSym("pg"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_map_tab"}},
							0,
						},
					},
					[]any{
						alSym("slab"),
						alSym("i64"),
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_enabled"}},
							0,
						},
					},
					[]any{alSym("i"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("warr"), 0},
					[]any{
						alSym("progn"),
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("nw")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("h"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("warr"), []any{alSym("*"), alSym("i"), 192}}},
											24,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{alSym("!="), alSym("h"), 0},
									[]any{
										alSym("call-void"),
										"rt_pal_munmap_raw",
										alSym("h"),
										[]any{
											alSym("shl"),
											[]any{
												alSym("+"),
												[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("h")}, 8},
												1,
											},
											4,
										},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{
							alSym("call-void"),
							"rt_pal_munmap_raw",
							alSym("warr"),
							[]any{alSym("and"), []any{alSym("+"), []any{alSym("*"), alSym("nw"), 192}, 4095}, -4096},
						},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("tbl"), 0},
					[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tbl"), 2113536},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("cold"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nx"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("cold")}, 0},
							},
						},
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("cold"), 4096},
						[]any{alSym("set!"), alSym("cold"), alSym("nx")},
					},
				},
				[]any{
					alSym("while"),
					[]any{alSym("!="), alSym("pg"), 0},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("nx"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pg")}, 0},
							},
							[]any{
								alSym("c"),
								alSym("i64"),
								[]any{alSym("load"), alSym("i64"), []any{alSym("i64->ptr"), alSym("pg")}, 8},
							},
						},
						[]any{alSym("set!"), alSym("i"), 0},
						[]any{
							alSym("while"),
							[]any{alSym("<"), alSym("i"), alSym("c")},
							[]any{
								alSym("let"),
								[]any{
									[]any{
										alSym("len"),
										alSym("i64"),
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pg"), []any{alSym("shl"), alSym("i"), 4}}},
											24,
										},
									},
								},
								[]any{
									alSym("if"),
									[]any{
										alSym("or"),
										[]any{alSym("=="), []any{alSym("and"), alSym("len"), []any{alSym("shl"), 1, 62}}, 0},
										[]any{alSym("!="), alSym("slab"), 0},
									},
									[]any{
										alSym("call-void"),
										"rt_pal_munmap_raw",
										[]any{
											alSym("load"),
											alSym("i64"),
											[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("pg"), []any{alSym("shl"), alSym("i"), 4}}},
											16,
										},
										[]any{alSym("and"), alSym("len"), 4294967295},
									},
								},
							},
							[]any{alSym("set!"), alSym("i"), []any{alSym("+"), alSym("i"), 1}},
						},
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("pg"), 4096},
						[]any{alSym("set!"), alSym("pg"), alSym("nx")},
					},
				},
				[]any{
					alSym("call-void"),
					"rt_acr_lib_drain_cap_list",
					[]any{
						alSym("load"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_free"}},
						0,
					},
				},
				[]any{
					alSym("let"),
					[]any{
						[]any{
							alSym("tab"),
							alSym("i64"),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_tab"}},
								0,
							},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("tab"), 0},
						[]any{alSym("call-void"), "rt_pal_munmap_raw", alSym("tab"), 8192},
					},
				},
				[]any{alSym("call-void"), "rt_acr_msg_pool_drain"},
				[]any{alSym("call-void"), "rt_acr_old_pool_drain"},
				[]any{alSym("call-void"), "rt_acr_nur_pool_drain"},
				[]any{alSym("tailcall"), "rt_acr_lib_reset_sched"},
			},
		},
	}
}

// Return the --acr --lib lifecycle routines: allocator reset and the shutdown preconditions.
// local
func xaAcrLibGateRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_reset_sched",
			nil,
			alSym("->"),
			nil,
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("call-void"),
				"rt_acr_lib_zero_words",
				[]any{alSym("sym-addr"), "acr_cblk_free"},
				32,
			},
			[]any{
				alSym("call-void"),
				"rt_acr_lib_zero_words",
				[]any{alSym("sym-addr"), "acr_cblk_batches"},
				32,
			},
			[]any{
				alSym("call-void"),
				"rt_acr_lib_zero_words",
				[]any{alSym("sym-addr"), "acr_dimg_hints"},
				64,
			},
			[]any{
				alSym("call-void"),
				"rt_acr_lib_zero_words",
				[]any{alSym("sym-addr"), "acr_sleep_bits"},
				32,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_tab"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_map_tab"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_workers_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nworkers"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tbl_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_desc_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_desc_end"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_desc_free"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_desc_batches"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_main_act"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_free"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_cur"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_end"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_batches"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_cold_pages"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_warm_count"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_growing"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_growing"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_act"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_seen"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_slab_trim_ns"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_act"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_seen"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_trim_ns"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sarg_free"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sarg_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sarg_end"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_sarg_batches"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_free"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_cur"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tcp_batches"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_attached"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_tc_eff_cap"}},
				0,
				1024,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_glane_any"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_nur_grown"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cblk_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cblk_end"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_ptr"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_end"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_stpl_bytes"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_msg_cap"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_idle_sleepers"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_idle_nappers"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_idle_spinner"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_free"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_cap_cnt"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_stopping"}},
				0,
				0,
			},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_inited"}},
				0,
				0,
			},
			[]any{alSym("ret")},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_precheck",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{
					alSym("!="),
					[]any{
						alSym("load-acq"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
						0,
					},
					0,
				},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bk"), alSym("i64"), []any{alSym("sym-addr"), "rt_peer_buckets"}},
					[]any{alSym("ts"), alSym("i64"), []any{alSym("ptr->i64"), []any{alSym("alloca"), 16}}},
					[]any{alSym("b"), alSym("i64"), 0},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 256},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bk"), []any{alSym("shl"), alSym("b"), 3}}},
								0,
							},
							0,
						},
						[]any{alSym("ret"), -1},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 0, 0},
				[]any{alSym("store"), alSym("i64"), []any{alSym("i64->ptr"), alSym("ts")}, 8, 1000000},
				[]any{alSym("set!"), alSym("b"), 0},
				[]any{
					alSym("while"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_live_actors"}},
							0,
						},
						0,
					},
					[]any{alSym("if"), []any{alSym(">="), alSym("b"), 2000}, []any{alSym("ret"), -1}},
					[]any{alSym("sys-void"), alSym("nanosleep"), alSym("ts"), 0},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
	}
}

// Return the --acr --lib teardown driver, liveness probe, failed-init rollback and the alien_lib_shutdown gate.
// local
func xaAcrLibShutdownRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_acr_lib_teardown",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_lib_precheck"}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_acr_lib_stop_threads"}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{
				alSym("if"),
				[]any{alSym("!="), []any{alSym("call"), "rt_lib_stop_threads"}, 0},
				[]any{alSym("ret"), -1},
			},
			[]any{alSym("call-void"), "rt_acr_lib_free_reactor"},
			[]any{alSym("call-void"), "rt_acr_lib_free_sched"},
			[]any{alSym("ret"), 0},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_live_p",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("bk"), alSym("i64"), []any{alSym("sym-addr"), "rt_peer_buckets"}},
					[]any{alSym("b"), alSym("i64"), 0},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_lib_thr_n"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_reactor_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_ctrl_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_dio_fast_inited"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("if"),
					[]any{
						alSym("!="),
						[]any{
							alSym("load-acq"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "acr_node_listen_claimed"}},
							0,
						},
						0,
					},
					[]any{alSym("ret"), 1},
				},
				[]any{
					alSym("while"),
					[]any{alSym("<"), alSym("b"), 256},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load-acq"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("+"), alSym("bk"), []any{alSym("shl"), alSym("b"), 3}}},
								0,
							},
							0,
						},
						[]any{alSym("ret"), 1},
					},
					[]any{alSym("set!"), alSym("b"), []any{alSym("+"), alSym("b"), 1}},
				},
				[]any{alSym("ret"), 0},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_init_rollback",
			[]any{[]any{alSym("itc"), alSym("i64")}},
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_lib_teardown"}, 0},
						[]any{alSym("ret"), -3},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), alSym("itc"), 0},
						[]any{alSym("call-void"), "rt_lib_tc_free", alSym("itc")},
					},
					[]any{alSym("call-void"), "rt_lib_release_globals"},
					[]any{alSym("ret"), -1},
				},
				[]any{alSym("portable"), []any{alSym("ret"), -1}},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_shutdown_poisoned",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("store-rel"),
				alSym("i64"),
				[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
				0,
				4,
			},
			[]any{alSym("call-void"), "rt_lib_lock_release"},
			[]any{
				alSym("let"),
				[]any{[]any{alSym("rc"), alSym("i64"), []any{alSym("call"), "rt_acr_lib_teardown"}}},
				[]any{alSym("call-void"), "rt_lib_lock_acquire"},
				[]any{
					alSym("store-rel"),
					alSym("i64"),
					[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
					0,
					-3,
				},
				[]any{alSym("call-void"), "rt_lib_lock_release"},
				[]any{alSym("if"), []any{alSym("!="), alSym("rc"), 0}, []any{alSym("ret"), -1}},
				[]any{alSym("tailcall"), "rt_lib_shutdown"},
			},
		},
		[]any{
			alSym("routine"),
			"rt_acr_lib_shutdown",
			nil,
			alSym("->"),
			[]any{alSym("i64")},
			[]any{alSym("attrs"), alSym("noguard"), alSym("no-tc")},
			[]any{
				alSym("impl"),
				[]any{
					alSym("acr-lib"),
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("let"),
						[]any{
							[]any{
								alSym("st"),
								alSym("i64"),
								[]any{
									alSym("load-acq"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
									0,
								},
							},
						},
						[]any{
							alSym("if"),
							[]any{alSym("=="), alSym("st"), -3},
							[]any{alSym("tailcall"), "rt_acr_lib_shutdown_poisoned"},
						},
						[]any{
							alSym("if"),
							[]any{alSym("!="), alSym("st"), 1},
							[]any{
								alSym("let"),
								[]any{[]any{alSym("live"), alSym("i64"), []any{alSym("call"), "rt_acr_lib_live_p"}}},
								[]any{alSym("call-void"), "rt_lib_lock_release"},
								[]any{alSym("if"), []any{alSym("!="), alSym("live"), 0}, []any{alSym("ret"), -1}},
								[]any{alSym("tailcall"), "rt_lib_shutdown"},
							},
						},
						[]any{
							alSym("if"),
							[]any{
								alSym("!="),
								[]any{
									alSym("load"),
									alSym("i64"),
									[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
									0,
								},
								0,
							},
							[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
						},
						[]any{
							alSym("store-rel"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
							0,
							3,
						},
						[]any{alSym("call-void"), "rt_lib_lock_release"},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_lib_precheck"}, 0},
						[]any{
							alSym("progn"),
							[]any{alSym("call-void"), "rt_lib_lock_acquire"},
							[]any{
								alSym("store-rel"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
								0,
								1,
							},
							[]any{alSym("call-void"), "rt_lib_lock_release"},
							[]any{alSym("ret"), -1},
						},
					},
					[]any{
						alSym("if"),
						[]any{alSym("!="), []any{alSym("call"), "rt_acr_lib_teardown"}, 0},
						[]any{alSym("ret"), -1},
					},
					[]any{alSym("call-void"), "rt_lib_lock_acquire"},
					[]any{
						alSym("if"),
						[]any{
							alSym("!="),
							[]any{
								alSym("load"),
								alSym("i64"),
								[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_count"}},
								0,
							},
							0,
						},
						[]any{alSym("progn"), []any{alSym("call-void"), "rt_lib_lock_release"}, []any{alSym("ret"), -1}},
					},
					[]any{
						alSym("store-rel"),
						alSym("i64"),
						[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_init_state"}},
						0,
						-2,
					},
					[]any{
						alSym("call-ext-raw-void"),
						"pthread_key_delete",
						0,
						[]any{
							alSym("load"),
							alSym("i64"),
							[]any{alSym("i64->ptr"), []any{alSym("sym-addr"), "rt_lib_tc_key"}},
							0,
						},
					},
					[]any{alSym("call-void"), "rt_lib_release_globals"},
					[]any{alSym("call-void"), "rt_lib_lock_release"},
					[]any{alSym("ret"), 0},
				},
				[]any{alSym("portable"), []any{alSym("tailcall"), "rt_lib_shutdown"}},
			},
		},
	}
}

// Return every --acr --lib teardown routine (shaken out of non-library builds, which never reference them).
func xaAcrLibForms() any {
	return xaAppendFast(
		xaAcrLibThreadRoutines(),
		xaAppendFast(
			xaAcrLibStopRoutines(),
			xaAppendFast(
				xaAcrLibFreeReactorRoutines(),
				xaAppendFast(
					xaAcrLibFreeSchedRoutines(),
					xaAppendFast(xaAcrLibGateRoutines(), xaAcrLibShutdownRoutines()),
				),
			),
		),
	)
}

// Return the exact signature allowlist matching xa-acr-lib-forms.
func xaAcrLibExpectedSigs() any {
	return []any{
		[]any{"rt_acr_lib_spawn_tc", []any{"i64", "i64", "i64", "i64"}, []any{"i64"}},
		[]any{"rt_acr_lib_thr_forget", nil, nil},
		[]any{"rt_acr_lib_track", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_lib_bump_wake", []any{"i64"}, nil},
		[]any{"rt_acr_lib_wake_all", nil, nil},
		[]any{"rt_acr_lib_stop_threads", nil, []any{"i64"}},
		[]any{"rt_acr_lib_free_shards", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_lib_free_reactor", nil, nil},
		[]any{"rt_acr_lib_zero_words", []any{"i64", "i64"}, nil},
		[]any{"rt_acr_lib_drain_cap_list", []any{"i64"}, nil},
		[]any{"rt_acr_lib_drain_old_mags", []any{"i64"}, nil},
		[]any{"rt_acr_lib_drain_nur_mags", []any{"i64"}, nil},
		[]any{"rt_acr_lib_free_sched", nil, nil},
		[]any{"rt_acr_lib_reset_sched", nil, nil},
		[]any{"rt_acr_lib_precheck", nil, []any{"i64"}},
		[]any{"rt_acr_lib_teardown", nil, []any{"i64"}},
		[]any{"rt_acr_lib_live_p", nil, []any{"i64"}},
		[]any{"rt_acr_lib_init_rollback", []any{"i64"}, []any{"i64"}},
		[]any{"rt_acr_lib_shutdown_poisoned", nil, []any{"i64"}},
		[]any{"rt_acr_lib_shutdown", nil, []any{"i64"}},
	}
}

// Object td: x86-64-linux and aarch64-linux ACR objects use the tc-r15/pthread runtime; library objects lead with "acr-lib".
func xaAcrLibTd(td any, libP any) any {
	td0 := func() any {
		if (alTruthy(xaTgtLinuxP(td)) && alTruthy(xaTgtX64P(td))) {
			return xaTgtLookup("x86-64-linux-android")
		} else if (alTruthy(libP) && alTruthy(xaTgtLinuxP(td))) {
			return xaTgtLookup("aarch64-linux-android")
		} else {
			return td
		}
	}()
	if (!alTruthy(libP)) {
		return td0
	} else {
		return []any{
			nth(0, td0),
			nth(1, td0),
			nth(2, td0),
			nth(3, td0),
			nth(4, td0),
			nth(5, td0),
			nth(6, td0),
			alCons("acr-lib", xaTgtImplChain(td0)),
		}
	}
}

// Optional-routine shake roots of a library: the shutdown gate, the failed-init rollback and the joinable spawn wrapper.
func xaAcrLibUserRefs(libP any, refs any) any {
	if alTruthy(libP) {
		return alCons("rt_acr_lib_shutdown", alCons("rt_acr_lib_init_rollback", alCons("rt_acr_lib_spawn_tc", refs)))
	} else {
		return refs
	}
}

// Library stock-runtime label map: adds the optional rt_acr_lib_init_rollback label from lbls so the acr-lib arm of the
// stock rt_lib_init_rollback reaches it (an added key, so no stock routine is renamed).
func xaAcrLibRtLbls(libP any, lbls any, rtLbls any) any {
	h := func() any { if alTruthy(libP) { return alGet(lbls, "rt_acr_lib_init_rollback") }; return nil }()
	if (h == nil) {
		return rtLbls
	} else {
		return xaSbPut("rt_acr_lib_init_rollback", h, rtLbls)
	}
}

// Add ACR GC and preemption slow-path roots to the optional runtime shake root list.
func xaAcrAddCoreOptRoots(preemptP any, refs any) any {
	return alCons("rt_acr_gc_run", func() any { if alTruthy(preemptP) { return alCons("rt_acr_poll_slow", refs) }; return refs }())
}

// Library ACR label map: ACR calls of rt_pal_thread_spawn_tc start recorded joinable threads via rt_acr_lib_spawn_tc.
func xaAcrLibLbls(libP any, lbls any) any {
	if alTruthy(libP) {
		return xaSbPut("rt_pal_thread_spawn_tc", []any{"rt_acr_lib_spawn_tc", nil, 4}, lbls)
	} else {
		return lbls
	}
}

// Every ACR builtin-closure label mapping (runtime, dirty I/O, reactor, par) over fn-lbl-map.
func xaAcrAllBcloFnLbls(fnLblMap any) any {
	return xaAcrParBcloFnLbls(xaAcrReactorBcloFnLbls(xaAcrDioBcloFnLbls(xaAcrRtBcloFnLbls(fnLblMap))))
}

// Compile user AIR-L functions to peepholed x86-64 IR lists for target td (tc-r15 register target), verifying the
// post-RA preemption CFG when preempt-p is set. Returns (list cmod irs-rev max-frame-bytes).
// local
func xaAcrX64ObjCompileUser(funcs any, fnLblMap any, dataMap any, cmod any, preemptP any, raTgt any, td any, irs any, mf any) any {
	if (funcs == nil) {
		return []any{cmod, irs, mf}
	} else {
		afn := alHead(funcs)
		oldData := xaCmodXcmdata(cmod)
		res := xaBeX64CompileFnTd(afn, fnLblMap, dataMap, cmod, nil, nil, raTgt, td)
		if alTruthy(xaAirErrP(res)) {
			panic(alTail(res))
		} else {
			payload := alTail(res)
			newCmod := nth(1, payload)
			ir0 := xaPeepholeForMod(nth(0, payload), newCmod)
			ir := func() any { if alTruthy(preemptP) { return xaAcrInlinePollX64(ir0, xaAirFnName(afn), true) }; return ir0 }()
			jtblMap := func() any { if alTruthy(preemptP) { return xaAcrExtractJtbls(xaCmodXcmdata(newCmod), oldData, nil, map[any]any{}) }; return nil }()
			xaAcrCVerifyUserIr(xaAirFnName(afn), ir, jtblMap, preemptP, true)
			return xaAcrX64ObjCompileUser(
				alTail(funcs),
				fnLblMap,
				dataMap,
				xaCmodUpd(newCmod, _code, nil),
				preemptP,
				raTgt,
				td,
				alCons(ir, irs),
				xaAcrCMaxFrame(mf, ir),
			)
		}
	}
}

// Point the tc-r15 x86-64 `<pfx>alien_lib_shutdown` lifecycle wrapper (jmp, op 7) at rt_acr_lib_shutdown, which
// stops and joins every ACR thread before the stock teardown (or fails closed with -1).
func xaAcrLibShutdownGateX64(ir any, acc any) any {
	if (ir == nil) {
		return reverse(acc)
	} else if alEqual(alHead(ir), []any{7, "rt_lib_shutdown"}) {
		return xaAcrLibShutdownGateX64(alTail(ir), alCons([]any{7, "rt_acr_lib_shutdown"}, acc))
	} else {
		return xaAcrLibShutdownGateX64(alTail(ir), alCons(alHead(ir), acc))
	}
}

// Emit x86-64 CRC32C, AVX2-detect, and SHA-NI trampolines only when referenced by rt-mod, opt-fns, or user-lfuncs.
// local
func xaAcrX64ShaniTrampIr(t2 any, rtMod any, optFns any, userLfuncs any) any {
	refs := xaAirRtShakeScanModFns(
		xaAirModFuncs(rtMod),
		xaAirRtShakeScanModFns(optFns, xaAirRtShakeScanModFns(userLfuncs, nil)),
	)
	t2b := func() any { if (!(xaAirRtInListP("rt_crc32c_hw", refs) == nil)) { return xaRtCrc32cHwOnto(t2) }; return t2 }()
	t2c0 := func() any {
		if ((!(xaAirRtInListP("rt_x64_detect_avx2_fma", refs) == nil)) ||
			(!(xaAirRtInListP("rt_x64_detect_avx512vl_dq", refs) == nil))) {
			return xaRtX64DetectAvx2Onto(t2b)
		} else {
			return t2b
		}
	}()
	t2c := func() any {
		if ((!(xaAirRtInListP("rt_x64_detect_sse41", refs) == nil)) ||
			(!(xaAirRtInListP("rt_x64_detect_sha_ni", refs) == nil))) {
			return xaRtX64DetectSse41Onto(t2c0)
		} else {
			return t2c0
		}
	}()
	if ((!(xaAirRtInListP("rt_sha256_blocks_shani", refs) == nil)) ||
		(!(xaAirRtInListP("rt_sha1_blocks_shani", refs) == nil))) {
		return xaAirM4bTrampShaniOnlyIr(t2c)
	} else {
		return t2c
	}
}

// Append needed x86-64 SysV crypto/BMI2 HW leaves onto ACR object trampoline IR based on `rt-mod` routine names.
// local
func xaAcrX64AppendHwLeaves(base any, rtMod any) any {
	rtNames := xaAirRtFnNamesMap(xaAirModFuncs(rtMod), map[any]any{})
	b1 := func() any { if alTruthy(xaRtAeadNeededP(rtNames)) { return xaAppendFast(base, xaRtAeadX64Ir()) }; return base }()
	b2 := func() any { if alTruthy(xaRtEccNeededP(rtNames)) { return xaAppendFast(b1, xaRtEccX64Ir()) }; return b1 }()
	b3 := func() any { if alTruthy(xaRtModexpNeededP(rtNames)) { return xaAppendFast(b2, xaRtModexpX64Ir()) }; return b2 }()
	if alTruthy(xaRtFfiBmi2NeededP(rtNames)) {
		return xaAppendFast(b3, xaRtFfiBmi2X64Ir())
	} else {
		return b3
	}
}

// Resolve an x86-64 ACR .o target: Linux and Android x86-64 both use the tc-r15 pthread runtime (zero %gs conflicts).
// local
func xaAcrX64ObjTd(td0 any, libP any) any {
	base := func() any { if (alTruthy(xaTgtLinuxP(td0)) && alTruthy(xaTgtX64P(td0))) { return xaTgtLookup("x86-64-linux-android") }; return td0 }()
	return xaAcrLibTd(base, libP)
}

// Compile user Alien forms with the x86-64 ACR runtime into a relocatable ELF64 .o for x86-64-linux-android: tc-r15
// TC register (zero %gs / FSGSBASE / arch_prctl), the Linux epoll reactor over raw syscalls, every scheduler,
// reactor, dirty-I/O and node thread started by Bionic pthread_create through the machine-level tc-r15 trampoline.
// Mirrors xa-acr-compile-a64-obj-td (optional routine shaking, post-RA CFG checks, acr_max_frame patch) and
// xa-obj-finish-x64 (object layout, .bss split); nursery-bytes sizes the main TC nursery of an executable.
// !caps: (!jit !io !try)
func xaAcrCompileX64ObjTd(forms any, td any, o2P any, preemptP any, libP any, libPfx any, nurseryBytes any) any {
	return xaAcrCompileX64ObjTdFpc(forms, td, o2P, preemptP, libP, libPfx, nurseryBytes, nil)
}

// `xa-acr-compile-x64-obj-td` threading explicit `--fp-contract` override (`"fast"`, `"off"`, or `nil` for CLI fallback).
// !caps: (!jit !io !try)
func xaAcrCompileX64ObjTdFpc(forms any, td any, o2P any, preemptP any, libP any, libPfx any, nurseryBytes any, fpContract any) any {
	td0 := func() any { if stringp(td) { return xaTgtLookup(td) }; return td }()
	_tchk := func() any { if (td0 == nil) { return func() any { panic(alCat("acr-compile-x64-obj: unknown target: ", alStr(td))) }() }; return true }()
	td1 := xaAcrX64ObjTd(td0, libP)
	_achk := func() any { if (alTruthy(xaTgtX64P(td1)) && alTruthy(xaTgtAndroidP(td1))) { return true }; return func() any { panic(alCat("acr-compile-x64-obj: not an x86-64 Linux or Android target: ", alStr(td))) }() }()
	pfx := func() any { if stringp(libPfx) { return libPfx }; return "" }()
	s1 := xaAirM4bStage1UserMtFpc(
		forms,
		"all",
		true,
		true,
		o2P,
		xaMtOptsMkCli(td1, true, libP, pfx, nil, nil, nil),
		preemptP,
		fpContract,
	)
	topFn := nth(0, s1)
	fnLblMap0 := nth(1, s1)
	cmod0b := nth(2, s1)
	dataMap := nth(3, s1)
	lmod0 := nth(4, s1)
	usesJitP := nth(5, s1)
	bcloRefs0 := nth(6, s1)
	if alTruthy(usesJitP) {
		panic("acr-compile-x64-obj: JIT-host compilation is not supported by the ACR runtime")
	} else {
		passRes := xaAcrAuditAndRewriteMod(lmod0, cmod0b, bcloRefs0, preemptP)
		lmod1 := nth(0, passRes)
		bcloRefs1 := nth(1, passRes)
		fnLblMap := xaAcrAllBcloFnLbls(fnLblMap0)
		man := xaAcrCFullManifestR15(true)
		manifest := xaAcrPrepareManifest(man)
		stockRaw := alTail(manifest)
		vr := alHead(manifest)
		if (!alTruthy(xaAcrOkP(vr))) {
			panic(alTail(vr))
		} else if (!(xaAcrManBridgeMap(man) == nil)) {
			panic("acr-compile-x64-obj: unexpected bridge-map in bundled ACR runtime manifest")
		} else {
			vv := alTail(vr)
			optData := nth(0, vv)
			optRforms0 := nth(1, vv)
			optSigs := nth(2, vv)
			optLbls := nth(3, vv)
			asmNorm := nth(4, vv)
			dataNorm0 := nth(5, vv)
			userLfuncs := xaAirModFuncs(lmod1)
			uRefs0 := xaAirRtShakeScanModFns(userLfuncs, nil)
			optUserRefs := xaAcrLibUserRefs(
				libP,
				xaAcrAddCoreOptRoots(
					preemptP,
					func() any { if (bcloRefs1 == nil) { return uRefs0 }; return xaRevPrepend(bcloRefs1, uRefs0) }(),
				),
			)
			asmOptRefs := xaAcrScanX64AsmRefs(asmNorm, nil)
			shaken := xaAcrShakeOptBundle(optRforms0, dataNorm0, asmOptRefs, optUserRefs, fnLblMap, td1)
			optRforms := nth(0, shaken)
			dataNorm := nth(1, shaken)
			mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
			mergedLbls := xaAcrLibLbls(libP, xaAcrMergeMap(optLbls, nth(3, stockRaw)))
			optFns0 := xaAirRtLowerRoutines(optRforms, td1, mergedSigs)
			optFns := xaAirLFixEffectsOpts(optFns0, true)
			_asmOk := xaAcrCCheckAsmCalls(optFns, xaAcrManAsmRoots(man))
			optLmod := xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"})
			ver := xaAcrVerifyModPar(optLmod, true)
			_ver := func() any { if (nth(0, ver) == nil) { return func() any { panic(alCat("acr-compile-x64-obj: optional AIR verification failed: ", xaBeX64JoinErrs(nth(1, ver)))) }() }; return true }()
			raTgt := xaAirRaTargetForX64Td(td1)
			cmod0p := xaAirPreinternDataLoop(xaAirModData(lmod1), cmod0b)
			ur := xaAcrX64ObjCompileUser(userLfuncs, fnLblMap, dataMap, cmod0p, preemptP, raTgt, td1, nil, 0)
			cmod0c := nth(0, ur)
			uIrs := reverse(nth(1, ur))
			mf := nth(2, ur)
			bcloTbl := xaAirRtBcloTable()
			bcloRefs2 := xaAirM4bMergeBclos(bcloRefs1, xaAirRtCollectBcloRefs(optLmod, cmod0c))
			bcloFlbls := xaBeA64CollectBcloFlbls(bcloRefs2, bcloTbl, nil)
			uRefs1 := xaAirRtShakeScanModFns(optFns, uRefs0)
			asmRefs := xaAcrRtStockAsmRefs()
			uRefs := func() any { if (asmRefs == nil) { return uRefs1 }; return xaAppendFast(asmRefs, uRefs1) }()
			ffi := xaCmodFfi(cmod0b)
			exts := func() any { if pairp(ffi) { return alHead(ffi) }; return nil }()
			exps := func() any { if pairp(ffi) { return alTail(ffi) }; return nil }()
			cbs := xaFfiCollectCallbacks(cmod0b)
			hasFfi := ((!(exps == nil)) || (!(exts == nil)) || (!(cbs == nil)))
			extraRoots := xaAppendFast(
				func() any { if alTruthy(libP) { return xaFfiEbRtRoots() }; return nil }(),
				xaAppendFast(uRefs, xaObjRtRootsFor(cmod0c, libP, hasFfi, bcloFlbls)),
			)
			rtPr := xaAirRtShakenModAndLblMapOpts(td1, nil, extraRoots, nil)
			rtMod := alHead(rtPr)
			rtLblMap := xaAcrLibRtLbls(libP, mergedLbls, alTail(rtPr))
			bcloRefs3 := xaAirM4bMergeBclos(bcloRefs2, xaAirRtCollectBcloRefs(rtMod, cmod0c))
			rtModData := xaAirModData(rtMod)
			rtDm := xaAirBuildDataMapLoop(rtModData, map[any]any{})
			cmod0r := xaAirPreinternDataLoop(rtModData, cmod0c)
			pswap := xaObjX64AndroidPthreadSwap(true, xaAirModFuncs(rtMod))
			rr := xaObjX64CompileRtTd(alHead(pswap), rtLblMap, rtDm, cmod0r, raTgt, td1)
			cmod1 := alHead(rr)
			rtIrs := alTail(rr)
			optDm := xaAirBuildDataMapLoop(optData, map[any]any{})
			cmod1p := xaAirPreinternDataLoop(optData, cmod1)
			or1 := xaObjX64CompileFnsTd(optFns, mergedLbls, optDm, cmod1p, raTgt, td1, nil)
			cmod2 := alHead(or1)
			optIrs := alTail(or1)
			ipr := xaObjX64InitProgramIrOpts(cmod2, topFn, true)
			modf := alHead(ipr)
			initIr := alTail(ipr)
			bcloRefs := xaAirM4bMergeBclos(bcloRefs3, xaAirRtCollectBcloRefs(nil, modf))
			t0 := xaAirM4bTrampCloIrOpts(nil, true)
			t1 := xaAirM4bTrampTryUnwindIrTd(t0, true, alOr(libP, func() any { return hasFfi }))
			t2 := xaAirM4bTrampParSbIrTd(t1, true, true)
			t3 := xaAcrX64ShaniTrampIr(t2, rtMod, optFns, userLfuncs)
			trampIr := xaAcrX64AppendHwLeaves(
				xaAppendFast(xaAcrCGcRunGateX64(reverse(t3), nil, nil), alTail(pswap)),
				rtMod,
			)
			expIr := xaBeX64EmitExportCTrampsTd(exps, pfx, td1, fnLblMap, libP, userLfuncs, uIrs)
			cbIr := xaBeX64EmitCallbackTramps(xaObjNormCbsForX64Loop(cbs, nil), td1, fnLblMap)
			saP := xaObjSaAnchorP(libP, exps, cbs)
			cbEnterIr := func() any { if alTruthy(saP) { return xaObjX64StandaloneCbEnterIr(true) }; return nil }()
			mainIr0 := func() any { if alTruthy(libP) { return nil }; return xaBeX64EmitX64CMainTd(xaObjPickEntryLbl(fnLblMap), td1, nurseryBytes) }()
			entryIr := func() any {
				if alTruthy(libP) {
					return xaAcrLibShutdownGateX64(xaBeX64EmitLibLifecycleWrappersTd(pfx, td1), nil)
				} else if alTruthy(saP) {
					return xaObjX64SaAnchorMain(mainIr0, true)
				} else {
					return mainIr0
				}
			}()
			codeAll := xaObjFlattenIrsRev(
				[]any{
					entryIr,
					cbEnterIr,
					expIr,
					cbIr,
					trampIr,
					asmNorm,
					xaObjFlattenIrsRev(rtIrs, nil),
					xaObjFlattenIrsRev(optIrs, nil),
					xaObjFlattenIrsRev(uIrs, nil),
					initIr,
				},
				nil,
			)
			rtSplit := xaRtBssSplit(xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, nil), xaAirM4bRtDataPalFor(td1)), 0, 49)
			rtBssLabels := alTail(alTail(rtSplit))
			dataSplit := xaAcrUringSplitData(dataNorm)
			acrData := alCons([]any{xaOpId("align8")}, xaAcrCPatchMaxFrame(
				alHead(dataSplit),
				func() any { if (mf > 4096) { return mf }; return 4096 }(),
				nil,
			))
			udata0 := xaBuildUserData(modf)
			udata := xaAppendFast(
				func() any { if alTruthy(saP) { return xaAppendFast(udata0, xaObjX64SaAnchorData()) }; return udata0 }(),
				alTail(dataSplit),
			)
			ncode := xaNormInsts(codeAll)
			ndata := xaNormInsts(xaAppendFast(alHead(rtSplit), xaAppendFast(acrData, udata)))
			watch := xaObjStrSetLoop(
				func() any { if alTruthy(libP) { return xaFfiLifecycleNamesForTgt(pfx, td1) }; return []any{"main"} }(),
				xaObjStrSetLoop(xaObjExportCSyms(exps, nil), map[any]any{}),
			)
			_dup := xaObjX64CheckDupLabels(ndata, watch, xaObjX64CheckDupLabels(ncode, watch, map[any]any{}))
			defM := func() any {
				__th_1 := alPut(map[any]any{}, "xa_bss_base", true)
				__th_2 := xaRtBssBindLabels(rtBssLabels, 0, __th_1)
				__th_3 := xaObjX64CollectDefs(ncode, __th_2)
				return xaObjX64CollectDefs(ndata, __th_3)
			}()
			_xcol := xaObjCheckExternCollisions(exts, defM)
			extSyms := xaObjX64CollectExts(ncode, defM, map[any]any{}, nil)
			acrExts := xaAirRtPalExtNamesLoop(optRforms0, nil)
			_xchk := xaObjCheckExts(extSyms, xaObjStrSetLoop(acrExts, xaObjAllowedExtsTd(exts, td1)))
			expCsyms := xaObjExportCSyms(exps, nil)
			gdefs := func() any { if alTruthy(libP) { return xaAppendFast(xaFfiLifecycleNamesForTgt(pfx, td1), expCsyms) }; return alCons("main", expCsyms) }()
			return alCons(xaObjElfEmit(
				xaEmitX64ObjBundleOpts(
					ncode,
					ndata,
					alHead(alTail(rtSplit)),
					gdefs,
					extSyms,
					[]any{
						alCons(alSym("lib-p"), libP),
						alCons(alSym("lib-pfx"), pfx),
						alCons(alSym("rt-bss-labels"), rtBssLabels),
						alCons(alSym("tc-r15"), true),
						alCons(alSym("win64"), nil),
						alCons(alSym("target"), td1),
					},
				),
			), ffi)
		}
	}
}

// CLI entrypoint compiling an x86-64 Android ACR source file to a relocatable ELF64 .o (tc-r15, epoll reactor,
// Bionic pthreads); --gc-size sets the executable's main nursery.
// !caps: (!io !fs !try !jit)
func xaAcrCompileX64ObjCli() any {
	av := xaObjCliAfterDd(sysArgv())
	defaults := alPut(alPut(map[any]any{}, "target", "x86-64-linux-android"), "lib-prefix", "")
	opts := xaObjCliParse(av, defaults)
	tgt := alGet(opts, "target")
	outObj := alGet(opts, "out-obj")
	filePath := alGet(opts, "file")
	libP := (!(alGet(opts, "lib") == nil))
	libPfx := alGet(opts, "lib-prefix")
	o2 := alGet(opts, "o2")
	_chk1 := func() any { if (stringp(outObj) && (alLen(outObj) > 0)) { return true }; return func() any { panic("xa-acr-compile-x64-obj-cli: missing --out-obj <path.o>") }() }()
	_chk2 := func() any { if (stringp(filePath) && (alLen(filePath) > 0)) { return true }; return func() any { panic("xa-acr-compile-x64-obj-cli: missing --file <path.aln>") }() }()
	_chk3 := func() any { if (!(alGet(opts, "lib-tc") == nil)) { return func() any { panic(alCat("Target error: --acr cannot be combined with --lib-tc=", alGet(opts, "lib-tc"))) }() }; return true }()
	_chk3w := func() any { if alTruthy(alGet(opts, "win64-leaf-tier2")) { return func() any { panic("Target error: --acr cannot be combined with --win64-leaf-tier2") }() }; return true }()
	forms := xaObjReadFormsLoop([]any{filePath}, nil)
	return xaAcrObjWriteOutputs(
		opts,
		outObj,
		xaAcrCompileX64ObjTdFpc(
			forms,
			tgt,
			o2,
			true,
			libP,
			libPfx,
			xaObjMainNurseryBytesTd(alGet(opts, "gc-size"), xaTgtLookup(tgt)),
			alGet(opts, "fp-contract"),
		),
	)
}

// Write an ACR object result (bytes . ffi) plus the optional --emit-header / --emit-modulemap outputs; returns out-obj.
// !caps: (!io !fs !try)
func xaAcrObjWriteOutputs(opts any, outObj any, res any) any {
	hdr := alGet(opts, "emit-header")
	mm := alGet(opts, "emit-modulemap")
	hasHdr := (stringp(hdr) && (alLen(hdr) > 0))
	hasMm := (stringp(mm) && (alLen(mm) > 0))
	ffi := alTail(res)
	pfx := func() any { if stringp(alGet(opts, "lib-prefix")) { return alGet(opts, "lib-prefix") }; return "" }()
	_mchk := func() any { if (alTruthy(hasMm) && (!alTruthy(hasHdr))) { return func() any { panic("acr-compile-obj: --emit-modulemap requires --emit-header <path>") }() }; return true }()
	hdrText := func() any {
		if alTruthy(hasHdr) {
			return xaFfiEmitHeaderExt(
				func() any { if pairp(ffi) { return alTail(ffi) }; return nil }(),
				func() any { if pairp(ffi) { return alHead(ffi) }; return nil }(),
				pfx,
			)
		} else {
			return nil
		}
	}()
	mmText := func() any { if alTruthy(hasMm) { return xaFfiEmitModulemap(xaObjModmapName(pfx, hdr), xaObjModmapHdrRef(mm, hdr, xaObjSafeCwd())) }; return nil }()
	if alTruthy(hasHdr) {
		xaObjCheckOutPathSafe(hdr, "--emit-header")
	} else {
		_ = true
	}
	if alTruthy(hasMm) {
		xaObjCheckOutPathSafe(mm, "--emit-modulemap")
	} else {
		_ = true
	}
	xaObjCheckOutPathSafe(outObj, "--out-obj")
	if alTruthy(hasHdr) {
		writeFile(hdr, hdrText)
	}
	if alTruthy(hasMm) {
		writeFile(mm, mmText)
	}
	xaObjWriteFile(outObj, alHead(res))
	return outObj
}

// Compile user Alien forms with the preemptive ACR green-actor runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
func xaAcrCompileElfPacked(forms any) any {
	return xaAcrCompileUserForms(forms, nil, true, "all", nil, nil)
}

// Compile user Alien forms with the preemptive ACR green-actor runtime at -O2 into a packed ELF64.
// !caps: (!jit !io !try)
func xaAcrCompileElfO2Packed(forms any) any {
	return xaAcrCompileUserForms(forms, true, true, "all", nil, nil)
}

// Compile user Alien forms with the cooperative (no-preempt ablation) ACR runtime at -O1 into a packed ELF64.
// !caps: (!jit !io !try)
func xaAcrCompileElfCoopPacked(forms any) any {
	return xaAcrCompileUserForms(forms, nil, nil, "all", nil, nil)
}

// Options entry of the x86-64 ACR ELF build (the CLI uses it for `--caps`, `--check-contracts` and `-g`): `-O2`
// (o2-p), preemption (nil for `--acr-coop`), `--acr-rt-qos` stamping, the capability spec (nil means "all"),
// contract checks, and the `-g` source description of `xa-dwarf-elf-from-capture` (nil: packed image, else ELF bytes).
// !caps: (!jit !io !fs-ro !try)
func xaAcrCompileElfOpts(forms any, o2P any, preemptP any, rtQosP any, capsStr any, contracts any, dbg any) any {
	r := xaAcrCompileUserForms(
		func() any { if alTruthy(rtQosP) { return xaAcrRtQosStampForms(forms) }; return forms }(),
		o2P,
		preemptP,
		func() any { if stringp(capsStr) { return capsStr }; return "all" }(),
		contracts,
		func() any { if (dbg == nil) { return nil }; return xaDwsCtx(nth(1, dbg)) }(),
	)
	if (dbg == nil) {
		return r
	} else if (vecp(r) && alEq(alAt(r, 0), alSym("xa-dwarf-capture"))) {
		return xaDwarfElfFromCapture(r, dbg, nil)
	} else {
		panic("-g: internal error: the ACR x86-64 pipeline dropped the debug-info request")
	}
}

// Print one self-test result line cleanly regardless of whether the check returned a string or value.
// local
// !caps: !io
func xaAcrCShowSelftest(res any) any {
	return print(func() any { if stringp(res) { return res }; return alStr(res) }())
}

// True when the quad right after (label lbl) in normalized .data xs holds exactly v.
func xaAcrCQuadAfterP(xs any, lbl any, v any) any {
	if ((xs == nil) || (alTail(xs) == nil)) {
		return nil
	} else if (alEqual(alHead(alHead(xs)), 0) && alEqual(nth(1, alHead(xs)), lbl)) {
		return (alEqual(alHead(alHead(alTail(xs))), 46) && alEqual(nth(1, alHead(alTail(xs))), v))
	} else {
		return xaAcrCQuadAfterP(alTail(xs), lbl, v)
	}
}

// Self-test the green-stack frame accounting behind the guard margin: pushes, `sub rsp, +k`, `add rsp, -k`,
// `lea rsp, [rsp - k]`, `and rsp`, ignoring positive stack restores, running max, and fail-closed .data patching.
// !caps: (!try)
func xaAcrSelftestFrameGuard() any {
	ir := []any{
		[]any{0, "xfn_fg"},
		[]any{70, 11, 504},
		[]any{22, 4, 11},
		[]any{5, "be", "rt_sb_stack_err"},
		[]any{18, 5},
		[]any{1, 5, 4},
		[]any{20, 3},
		[]any{18, 3},
		[]any{20, 7},
		[]any{12, 4, 4096},
		[]any{11, 4, -64},
		[]any{11, 4, 64},
		[]any{14, 4, 4, -128},
		[]any{14, 4, 4, 128},
		[]any{31, 4, -16},
		[]any{9, "rt_acr_poll"},
		[]any{1, 4, 5},
		[]any{19, 5},
		[]any{21},
	}
	fb := xaAcrCFrameBytes(ir, 8)
	mf := xaAcrCMaxFrame(xaAcrCMaxFrame(0, ir), []any{[]any{21}})
	dn := xaNormInsts(xaAcrRtDataIr())
	pd := xaAcrCPatchMaxFrame(dn, 12345, nil)
	miss := xaTry(
		func() any {
			return xaAcrCPatchMaxFrame([]any{[]any{0, "acr_other"}, []any{46, 0}}, 1, nil)
		},
	)
	if (!(alEqual(fb, 4344))) {
		panic(alCat("acr-frame-guard-selftest: frame bytes ", alStr(fb), " != 4344"))
	} else if (!(alEqual(mf, 4344))) {
		panic(alCat("acr-frame-guard-selftest: max frame ", alStr(mf), " != 4344"))
	} else if (!(alTruthy(xaAcrCQuadAfterP(pd, "acr_max_frame", 12345)))) {
		panic("acr-frame-guard-selftest: acr_max_frame was not patched")
	} else if (!(alEqual(xaListLen(pd), xaListLen(dn)))) {
		panic("acr-frame-guard-selftest: patch changed the .data length")
	} else if (vecp(miss) && alEq(alAt(miss, 0), alSym("ok"))) {
		panic("acr-frame-guard-selftest: missing acr_max_frame label accepted")
	} else {
		return "acr-frame-guard-selftest ok (frame=4344, patch + fail-closed)"
	}
}

// True when normalized x86-64 IR contains a raw byte run starting with the GS segment prefix (0x65, the GS poll) or
// FSGSBASE, or a `syscall` right after `mov eax, n` for n in nums.
// local
func xaAcrX64IrBadAndroidP(ir any, nums any, prev any) any {
	if (ir == nil) {
		return nil
	} else if alTruthy(func() any {
		ins := alHead(ir)
		return ((alHead(ins) == xaOpId("ascii")) &&
			stringp(nth(1, ins)) &&
			(alLen(nth(1, ins)) > 0) &&
			((alAt(nth(1, ins), 0) == 101) ||
				((alLen(nth(1, ins)) > 3) &&
					(alAt(nth(1, ins), 0) == 243) &&
					(alAt(nth(1, ins), 2) == 15) &&
					(alAt(nth(1, ins), 3) == 174))))
	}()) {
		return true
	} else if ((alHead(alHead(ir)) == xaOpId("syscall")) &&
		pairp(prev) &&
		(alHead(prev) == xaOpId("mov-ri")) &&
		alEqual(nth(1, prev), 0) &&
		(!(member(nth(2, prev), nums) == nil))) {
		return true
	} else {
		return xaAcrX64IrBadAndroidP(alTail(ir), nums, alHead(ir))
	}
}

// Self-test the x86-64 Android (tc-r15) ACR manifest: it validates, its handwritten IR has zero %gs / FSGSBASE bytes
// and zero arch_prctl / clone / clone3 / io_uring / epoll_pwait2 syscalls, and the Linux manifest keeps the GS poll.
// !caps: (!jit !io !try)
func xaAcrSelftestX64Android() any {
	man := xaAcrCFullManifestR15(true)
	vr := xaAcrValidateManifest(man)
	asmR15 := xaNormInsts(xaAcrManExtraAsmIr(man))
	asmLnx := xaNormInsts(xaAcrManExtraAsmIr(xaAcrCFullManifest()))
	if (!alTruthy(xaAcrOkP(vr))) {
		panic(alCat("acr-x64-android-selftest: manifest failed: ", alTail(vr)))
	} else if alTruthy(xaAcrX64IrBadAndroidP(asmR15, []any{158, 56, 435, 425, 426, 427, 441}, nil)) {
		panic("acr-x64-android-selftest: tc-r15 ACR IR touches %gs/FSGSBASE or issues a seccomp-blocked syscall")
	} else if (!(alTruthy(xaAcrX64IrBadAndroidP(asmLnx, []any{158}, nil)))) {
		panic("acr-x64-android-selftest: Linux ACR IR lost its GS poll / ARCH_SET_GS fallback (detector broken)")
	} else {
		return "acr-x64-android-selftest ok (tc-r15 switch + poll, zero %gs / arch_prctl / blocked syscalls)"
	}
}

// True when nested S-expression `form` contains a sublist equal to `needle` (bounded worklist scan, Stage-0 safe).
// local
func xaAcrCFormHasSubP(wl any, needle any) any {
	if (wl == nil) {
		return nil
	} else if alEqual(alHead(wl), needle) {
		return true
	} else if pairp(alHead(wl)) {
		return xaAcrCFormHasSubP(alCons(alHead(alHead(wl)), alCons(alTail(alHead(wl)), alTail(wl))), needle)
	} else {
		return xaAcrCFormHasSubP(alTail(wl), needle)
	}
}

// Find named `(routine name ...)` form in `forms`, or nil.
// local
func xaAcrCFindRoutine(forms any, name any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEqual(alStr(alHead(alHead(forms))), "routine") &&
		alEqual(nth(1, alHead(forms)), name)) {
		return alHead(forms)
	} else {
		return xaAcrCFindRoutine(alTail(forms), name)
	}
}

// Verify rt_acr_spawn and rt_acr_deliver_msg preserve the ql <= 2 Dekker StoreLoad + napping-peer wake trigger.
// local
func xaAcrCCheckDekkerPeerWake() any {
	rforms := xaAcrManRtForms(xaAcrRtManifest())
	sp := xaAcrCFindRoutine(rforms, "rt_acr_spawn_enqueue")
	dl := xaAcrCFindRoutine(rforms, "rt_acr_deliver_msg")
	qlPat := []any{alSym("<="), alSym("ql"), 2}
	if (!((!(sp == nil)) &&
		(!(dl == nil)) &&
		alTruthy(xaAcrCFormHasSubP([]any{sp}, qlPat)) &&
		alTruthy(xaAcrCFormHasSubP([]any{dl}, qlPat)))) {
		panic("acr-selftest: rt_acr_spawn_enqueue or rt_acr_deliver_msg missing (<= ql 2) Dekker/napping-peer wake gate")
	} else {
		return true
	}
}

// Run all ACR compiler self-tests (manifest validation, ASM signatures, runtime, dirty-io, reactor, pass,
// par, green-stack frame-guard accounting, opt-in soft-real-time QoS, and the x86-64 Android tc-r15 manifest).
// !caps: (!jit !io !try)
func xaAcrSelftestAll() any {
	_dk := xaAcrCCheckDekkerPeerWake()
	r1 := xaAcrSelftestManifest()
	_1 := xaAcrCShowSelftest(r1)
	r2 := xaAcrSelftestAsmSignature()
	_2 := xaAcrCShowSelftest(r2)
	r3 := xaAcrSelftestRuntime()
	_3 := xaAcrCShowSelftest(r3)
	r4 := xaAcrSelftestDirtyIo()
	_4 := xaAcrCShowSelftest(r4)
	r5 := xaAcrSelftestReactor()
	_5 := xaAcrCShowSelftest(r5)
	r6 := xaAcrSelftestPass()
	_6 := xaAcrCShowSelftest(r6)
	r7 := xaAcrSelftestPar()
	_7 := xaAcrCShowSelftest(r7)
	r8 := xaAcrSelftestFrameGuard()
	_8 := xaAcrCShowSelftest(r8)
	r9 := xaAcrSelftestRtQos()
	_9 := xaAcrCShowSelftest(r9)
	r10 := xaAcrSelftestX64Android()
	_10 := xaAcrCShowSelftest(r10)
	return "acr-selftest-all ok (10/10)"
}

