// [Alien pure view (go) | 254 fns, 0 structs | 32 effectful]
// effects: sys-exec=2, xa-jit-call=1, io=5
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

// Emit the stdlib runtime-bridge hook trampolines (`xfn___xa_*` -> `xfn:xa-std-*`) for an x86-64 AIR XAO unit
// when forced (the `std_` module) or when the unit itself defines `xa-std-parse-lisp`.
func xaXaoOptHooksAirX64(localSet any, force any) any {
	if (!(alTruthy(force) || (!(xaSbGet("xa-std-parse-lisp", localSet) == nil)))) {
		return nil
	} else {
		return reverse(
			xaAsm(
				nil,
				label("xfn___xa_parse_lisp"),
				jmp("xfn:xa-std-parse-lisp"),
				label("xfn___xa_format_sexp"),
				jmp("xfn:xa-std-format-sexp"),
				label("xfn___xa_format_program"),
				jmp("xfn:xa-std-format-program"),
				label("xfn___xa_sort_keys"),
				jmp("xfn:xa-std-sort-keys"),
				label("xfn___xa_f64_parse"),
				jmp("xfn:xa-std-f64-parse"),
			),
		)
	}
}

// Read `-O2` or `--O2` after the compiler's `--` delimiter (nil in Stage-0 where sys-argv is unavailable).
func xaCliO2Loop(av any) any {
	if (av == nil) {
		return nil
	} else if (alEqual(alHead(av), "-O2") || alEqual(alHead(av), "--O2")) {
		return true
	} else {
		return xaCliO2Loop(alTail(av))
	}
}

// True when `-O2` or `--O2` was passed after `--` to the native compiler process.
// !caps: (!io !try)
func xaCliO2P() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		return xaCliO2Loop(xaObjCliAfterDd(alTail(alAt(r, 1))))
	} else {
		return nil
	}
}

// Scan post-`--` driver flags for `--acr` (preemptive) or `--acr-coop` (cooperative), returning `'acr`, `'acr-coop`, or `nil`.
func xaCliAcrLoop(av any, mode any) any {
	if (av == nil) {
		return mode
	} else if alEqual(alHead(av), "--acr-coop") {
		return xaCliAcrLoop(alTail(av), alSym("acr-coop"))
	} else if alEqual(alHead(av), "--acr") {
		return xaCliAcrLoop(
			alTail(av),
			func() any { if alEq(mode, alSym("acr-coop")) { return mode }; return alSym("acr") }(),
		)
	} else {
		return xaCliAcrLoop(alTail(av), mode)
	}
}

// Read the opt-in ACR mode (`'acr`, `'acr-coop`, or `nil`) after `--` (nil in Stage-0 where sys-argv is unavailable).
// !caps: (!io !try)
func xaCliAcrMode() any {
	r := xaTry(
		func() any {
			return sysArgv()
		},
	)
	if (alEq(alAt(r, 0), alSym("ok")) && pairp(alAt(r, 1))) {
		return xaCliAcrLoop(xaObjCliAfterDd(alTail(alAt(r, 1))), nil)
	} else {
		return nil
	}
}

// Build `n` synthetic `val` parameter specs `((p0 val) ...)` and populate `valtbl`/`valord` for an external AIR stub.
func xaXaoAcrStubParams(i any, n any, ps any, vt any, vo any) any {
	if (i >= n) {
		return []any{reverse(ps), vt, reverse(vo)}
	} else {
		pnm := alCat("xp", alStr(i))
		return xaXaoAcrStubParams(
			alWrap((i + 1)),
			n,
			alCons([]any{pnm, "val"}, ps),
			alPut(vt, pnm, []any{"val", "param"}),
			alCons(pnm, vo),
		)
	}
}

// Build `n` `"val"` return type names and matching `(imm-nil)` return operands for an external AIR stub.
func xaXaoAcrStubRets(n any, tys any, ops any) any {
	if (n <= 0) {
		return alCons(tys, ops)
	} else {
		return xaXaoAcrStubRets(alWrap((n - 1)), alCons("val", tys), alCons([]any{alSym("imm-nil")}, ops))
	}
}

// Construct one synthetic 1-block `air-fn` stub matching an `ext-sigs` entry `(arity retcnt capmask)` so
// `xa-acr-audit-and-rewrite-mod` can verify sibling calls/closures and validate cross-unit ACR hook stubs.
func xaXaoAcrStubFn(nm any, sig any) any {
	ar := nth(0, sig)
	rc := nth(1, sig)
	cmask := nth(2, sig)
	pr := xaXaoAcrStubParams(0, ar, nil, map[any]any{}, nil)
	nret := func() any {
		if (rc < 0) {
			return 8
		} else if (rc > 1) {
			return rc
		} else {
			return 1
		}
	}()
	rr := xaXaoAcrStubRets(nret, nil, nil)
	attrs := func() any { if (rc < 0) { return []any{"var-results"} }; return nil }()
	blk := xaAirMkBlk(0, "entry", nth(0, pr), []any{}, xaAirMkTerm("ret", alTail(rr), nil, nil), nil)
	return xaAirMkFn(
		nm,
		nth(0, pr),
		alHead(rr),
		0,
		cmask,
		[]any{blk},
		nth(1, pr),
		nth(2, pr),
		alPut(map[any]any{}, "entry", 0),
		attrs,
	)
}

// Convert every entry of `ext-sigs` into a temporary trailing stub `air-fn` for ACR auditing/verification.
func xaXaoAcrExtStubs(ks any, extSigs any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaXaoAcrExtStubs(alTail(ks), extSigs, alCons(xaXaoAcrStubFn(k, alGet(extSigs, k)), acc))
	}
}

// Keep the first `n` elements of `xs` in order.
func xaXaoTakeN(xs any, n any, acc any) any {
	if ((n <= 0) || (xs == nil)) {
		return reverse(acc)
	} else {
		return xaXaoTakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Run ACR auditing, actor/hook rewriting, FFI pointer rematerialization, and preemption-poll insertion on an XAO AIR-L
// module, using temporary stubs for `ext-sigs` during `xa-acr-audit-and-rewrite-mod` and restoring conservative external
// call effects afterwards.
func xaXaoAcrRewriteLmod(lmod any, cmod0b any, extSigs any, preemptP any) any {
	if alTruthy(xaAirRtModUsesJitP(lmod)) {
		panic("acr-compile: JIT-host compilation is not supported by the ACR runtime")
	} else {
		realFns := xaAirModFuncs(lmod)
		nReal := xaListLen(realFns)
		stubs := func() any { if (extSigs == nil) { return nil }; return xaXaoAcrExtStubs(mapKeys(extSigs), extSigs, nil) }()
		lmodExt := func() any {
			if (stubs == nil) {
				return lmod
			} else {
				return xaAirMkMod(
					xaAirModName(lmod),
					xaAirModData(lmod),
					xaAppendFast(realFns, stubs),
					xaAirModAttrs(lmod),
				)
			}
		}()
		bclo0 := xaAirRtCollectBcloRefs(lmod, cmod0b)
		pr := xaAcrAuditAndRewriteMod(lmodExt, cmod0b, bclo0, preemptP)
		lmod1 := nth(0, pr)
		if (stubs == nil) {
			return lmod1
		} else {
			kept := xaXaoTakeN(xaAirModFuncs(lmod1), nReal, nil)
			fixed := xaAirLFixEffectsOpts(kept, nil)
			return xaAirMkMod(xaAirModName(lmod1), xaAirModData(lmod1), fixed, xaAirModAttrs(lmod1))
		}
	}
}

// Conservative stack-frame byte bound for one normalized x86-64 function IR list (matching `xa-acr-c-frame-bytes`).
func xaXaoAcrFrameBytes(irList any, acc any) any {
	if (irList == nil) {
		return acc
	} else {
		ins := alHead(irList)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		add := func() any {
			if (alEqual(op, 18) || alEqual(op, 20)) {
				return 8
			} else if alEqual(op, 12) {
				k := nth(2, ins)
				if (alEqual(nth(1, ins), 4) && numberp(k) && (k > 0)) {
					return k
				} else {
					return 0
				}
			} else if alEqual(op, 11) {
				k := nth(2, ins)
				if (alEqual(nth(1, ins), 4) && numberp(k) && (k < 0)) {
					return (0 - k)
				} else {
					return 0
				}
			} else if alEqual(op, 14) {
				k := nth(3, ins)
				if (alEqual(nth(1, ins), 4) && alEqual(nth(2, ins), 4) && numberp(k) && (k < 0)) {
					return (0 - k)
				} else {
					return 0
				}
			} else if alEqual(op, 31) {
				if alEqual(nth(1, ins), 4) {
					return 16
				} else {
					return 0
				}
			} else {
				return 0
			}
		}()
		return xaXaoAcrFrameBytes(alTail(irList), (acc + add))
	}
}

// Prefix `.Lacr_p_` / `.Lacr_pr_` inline poll labels with `objid` so they stay unit-local and never collide on COMDAT.
func xaXaoAcrLocLbl(s any, objid any) any {
	if (!stringp(s)) {
		return s
	} else if ((alLen(s) >= 8) && alEqual(alSub(s, 0, 8), ".Lacr_p_")) {
		return alCat(objid, alCat("xap_", alSub(s, 8, alLen(s))))
	} else if ((alLen(s) >= 9) && alEqual(alSub(s, 0, 9), ".Lacr_pr_")) {
		return alCat(objid, alCat("xapr_", alSub(s, 9, alLen(s))))
	} else {
		return s
	}
}

// Rewrite `.Lacr_p_*` / `.Lacr_pr_*` labels inside one compiled x86-64 function IR list to unit-local `objid`-prefixed names.
func xaXaoAcrLocIr(xs any, objid any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		ins := alHead(xs)
		op := func() any { if pairp(ins) { return alHead(ins) }; return -1 }()
		nins := func() any {
			if (alEqual(op, 0) || alEqual(op, 7) || alEqual(op, 8)) {
				return []any{op, xaXaoAcrLocLbl(nth(1, ins), objid)}
			} else if (alEqual(op, 5) || alEqual(op, 6)) {
				return []any{op, nth(1, ins), xaXaoAcrLocLbl(nth(2, ins), objid)}
			} else {
				return ins
			}
		}()
		return xaXaoAcrLocIr(alTail(xs), objid, alCons(nins, acc))
	}
}

// Peephole, optionally inline ACR preemption polls + verify post-RA CFG + localize poll labels, and track max frame bytes.
// Returns `(cons flat-rev-acc max-frame)`.
func xaAirXaoX64FlattenIrsAcr(irs any, fns any, mod any, objid any, preemptP any, jtblMap any, acc any, mf any) any {
	if (irs == nil) {
		return alCons(acc, mf)
	} else {
		opt0 := xaPeepholeForMod(alHead(irs), mod)
		fname := func() any { if pairp(fns) { return xaAirFnName(alHead(fns)) }; return "xao_fn" }()
		opt1 := func() any { if alTruthy(preemptP) { return xaAcrInlinePollX64(opt0, fname, nil) }; return opt0 }()
		_ver := func() any {
			if alTruthy(preemptP) {
				vr := xaAcrVerifyPostRaCfgNormPfx(fname, opt1, jtblMap, nil, objid)
				if (pairp(vr) && alTruthy(alHead(vr))) {
					return true
				} else {
					panic(alCat("acr-compile: post-RA CFG verification failed in ", fname))
				}
			} else {
				return true
			}
		}()
		opt := func() any { if alTruthy(preemptP) { return xaXaoAcrLocIr(opt1, objid, nil) }; return opt1 }()
		fb := xaXaoAcrFrameBytes(opt, 8)
		mf2 := func() any { if (fb > mf) { return fb }; return mf }()
		return xaAirXaoX64FlattenIrsAcr(
			alTail(irs),
			func() any { if pairp(fns) { return alTail(fns) }; return nil }(),
			mod,
			objid,
			preemptP,
			jtblMap,
			xaRevPrepend(opt, acc),
			mf2,
		)
	}
}

// Emit a startup `acr_max_frame = max(acr_max_frame, unit-mf)` guard when an ACR unit claims more than 4096 bytes.
func xaXaoAcrBumpMfIr(objid any, unitMf any, buf any) any {
	if (unitMf <= 4096) {
		return buf
	} else {
		okLbl := alCat(objid, "xmf_ok")
		return xaAsm(
			buf,
			movRrip(0, "acr_max_frame"),
			movRi(1, unitMf),
			cmpRr(0, 1),
			jcc("ge", okLbl),
			movRipr("acr_max_frame", 1),
			label(okLbl),
		)
	}
}

// Peephole each per-function x86-64 IR list and prepend it (reversed) onto one flat XAO text accumulator.
func xaAirXaoX64FlattenIrs(irs any, mod any, acc any) any {
	if (irs == nil) {
		return acc
	} else {
		opt := xaPeepholeForMod(alHead(irs), mod)
		return xaAirXaoX64FlattenIrs(alTail(irs), mod, xaRevPrepend(opt, acc))
	}
}

// Emit pre-interned `(weight qid . datum)` quotes in order as straight-line `xq_*` slot stores onto a reverse IR
// accumulator, using M4b's buffer-based quote emitter for AIR XAO7 init.
func xaAirXaoX64QuotesBuf(wquos any, qenv any, acc any) any {
	if (wquos == nil) {
		return acc
	} else {
		ent := alTail(alHead(wquos))
		qlbl := xaInitQenvLbl("xq_", alHead(ent), alAt(qenv, 3))
		a1 := xaInitEmitQvalBuf(alTail(ent), 0, qenv, acc)
		return xaAirXaoX64QuotesBuf(alTail(wquos), qenv, xaAsm(a1, movRipr(qlbl, 0)))
	}
}

// Build an XAO unit's `initlbl` routine (symbol/bignum interning, optional ACR `acr_max_frame` bump, and quoted data)
// and, when top-level forms exist, a separate `xa_top_<objpfx>` routine calling the synthetic top-level function.
func xaAirXaoX64InitIrAcr(initlbl any, allowskip any, cmod any, topFn any, fnLblMap any, acrMf any) any {
	qmod0 := xaCmodUpd(cmod, _code, nil, _cold, nil)
	pi := xaInitPreinternQuotes(reverse(xaCmodXcmquos(qmod0)), 0, 0, 0, nil, qmod0)
	smod2 := nth(3, pi)
	objpfx := xaCmodXcmobjpfx(smod2)
	qenv := []any{xaCmodXcmsyms(smod2), xaCmodXcmstrs(smod2), xaCmodXcmbigs(smod2), objpfx}
	nslots0 := (3 + nth(0, pi))
	nslots := func() any { if ((nslots0 & 1) == 0) { return alWrap((nslots0 + 1)) }; return nslots0 }()
	buf := xaAsm(nil, label(initlbl))
	buf_2 := xaRtProWith(nslots, 0, buf)
	buf_3 := func() any { if (acrMf > 4096) { return xaXaoAcrBumpMfIr(objpfx, acrMf, buf_2) }; return buf_2 }()
	buf_4 := xaInitSymsBuf(reverse(xaCmodXcmsymord(smod2)), objpfx, buf_3)
	buf_5 := xaInitBigsBuf(reverse(xaCmodXcmbigord(smod2)), objpfx, buf_4)
	buf_6 := xaAirXaoX64QuotesBuf(nth(2, pi), qenv, buf_5)
	hasTop := alOr((!(xaCmodXcmtops(smod2) == nil)), func() any { return xaSbHasP(topFn, fnLblMap) })
	topcode := func() any { if alTruthy(hasTop) { return xaAsm(nil, call(xaBeX64FnLbl(topFn, fnLblMap))) }; return nil }()
	splitP := alAnd(allowskip, func() any { return (xaCmodSandboxP(smod2) == nil) })
	tpr := func() any {
		if (!alTruthy(splitP)) {
			return xaEmitInitTopcode(topcode, allowskip, smod2, buf_6)
		} else if (topcode == nil) {
			return alCons(buf_6, smod2)
		} else {
			return xaEmitInitTopcode(
				topcode,
				true,
				smod2,
				xaRtProWith(nslots, 0, xaAsm(xaRtEpiOnto(buf_6), label(alCat("xa_top_", objpfx)))),
			)
		}
	}()
	smod2b := alTail(tpr)
	buf_7 := xaRtEpiOnto(alHead(tpr))
	opt := xaPeepholeForMod(reverse(buf_7), smod2b)
	smod3 := xaCmodUpd(smod2b, _code, nil)
	return alCons(smod3, opt)
}

// Standard non-ACR wrapper for `xa-air-xao-x64-init-ir-acr`.
func xaAirXaoX64InitIrAs(initlbl any, allowskip any, cmod any, topFn any, fnLblMap any) any {
	return xaAirXaoX64InitIrAcr(initlbl, allowskip, cmod, topFn, fnLblMap, 0)
}

// Parallel XAO codegen worker: compile one slice of AIR-L functions to x86-64 IR lists on a code-reset copy of
// the pre-interned module with a disjoint label-id base; returns the `xa-be-x64-compile-mod-loop-opts` result.
func xaAirXaoX64ParChunk(task any) any {
	baseId := nth(0, task)
	chunkFuncs := nth(1, task)
	cmod := nth(2, task)
	fnLblMap := nth(3, task)
	dataMap := nth(4, task)
	m0 := xaCmodUpd(
		cmod,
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
	return xaBeX64CompileModLoopOpts(chunkFuncs, fnLblMap, dataMap, m0, nil, nil, nil)
}

// Merge parallel XAO worker results in chunk order: concatenate IR lists and fold each worker's new
// symbol/string/bignum/quote/data interns back into the master module; propagates the first worker error.
func xaAirXaoX64ParMerge(resVec any, idx any, nchunks any, cmod any, newId any, irsRev any, syms any, symord any, strs any, strord any, bigs any, bigord any, quos any, data any) any {
	if (idx >= nchunks) {
		return xaAirOk(
			[]any{
				reverse(irsRev),
				xaCmodUpd(
					cmod,
					_code,
					nil,
					_cold,
					nil,
					_id,
					newId,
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
				),
			},
		)
	} else {
		cr := alAt(resVec, idx)
		if alTruthy(xaAirErrP(cr)) {
			return cr
		} else {
			pl := alTail(cr)
			cirs := nth(0, pl)
			cm := nth(1, pl)
			csymord := xaCmodXcmsymord(cm)
			cstrord := xaCmodXcmstrord(cm)
			cbigord := xaCmodXcmbigord(cm)
			return xaAirXaoX64ParMerge(
				resVec,
				alWrap((idx + 1)),
				nchunks,
				cmod,
				newId,
				xaRevPrepend(cirs, irsRev),
				xaParMergeInternMap(csymord, syms),
				xaAppendFast(csymord, symord),
				xaParMergeInternMap(cstrord, strs),
				xaAppendFast(cstrord, strord),
				xaParMergeInternMap(cbigord, bigs),
				xaAppendFast(cbigord, bigord),
				xaAppendFast(xaCmodXcmquos(cm), quos),
				xaAppendFast(xaCmodXcmdata(cm), data),
			)
		}
	}
}

// Compile XAO functions sequentially for checked builds or below 32 functions, otherwise use pre-interned workers.
func xaAirXaoX64CompilePar(funcs any, modData any, fnLblMap any, dataMap any, cmod any, checkP any) any {
	nfuncs := xaListLen(funcs)
	if (alTruthy(checkP) || (nfuncs < 32)) {
		return xaBeX64CompileModLoopOpts(funcs, fnLblMap, dataMap, cmod, nil, checkP, nil)
	} else {
		cmodp := func() any { if (modData == nil) { return cmod }; return xaAirPreinternDataLoop(modData, cmod) }()
		nworkers := 8
		q := alDiv(nfuncs, nworkers)
		r := alMod(nfuncs, nworkers)
		id0 := xaCmodXcmid(cmodp)
		tasks := xaAirSplitChunksLoop(
			funcs,
			0,
			nworkers,
			q,
			r,
			id0,
			10000000,
			cmodp,
			fnLblMap,
			dataMap,
			nil,
			nil,
			nil,
		)
		resVec := pmapVec(xaAirXaoX64ParChunk, tasks)
		newId := (id0 + ((nworkers + 1) * 10000000))
		return xaAirXaoX64ParMerge(
			resVec,
			0,
			nworkers,
			cmodp,
			newId,
			nil,
			xaCmodXcmsyms(cmodp),
			xaCmodXcmsymord(cmodp),
			xaCmodXcmstrs(cmodp),
			xaCmodXcmstrord(cmodp),
			xaCmodXcmbigs(cmodp),
			xaCmodXcmbigord(cmodp),
			xaCmodXcmquos(cmodp),
			xaCmodXcmdata(cmodp),
		)
	}
}

// Compile one x86-64 incremental module through the AIR pipeline (shared XAO frontend, optional -O2 / ACR passes,
// AIR lowering/opt, AIR x86-64 codegen for the portable or ACR runtime) into `XAO1` text or `XAO7` binary.
// !caps: (!jit !io !try)
func xaCompileXaoAirX64CoreFmt(forms0 any, objid any, extalist any, forcehooks any, ifitems any, xao7P any, xmeP any) any {
	ifm := xaXifPickItemMetas(ifitems, nil)
	unit := xaNtUnit(forms0, xmeP)
	mforms := xaExpandProgramIf(alHead(unit), ifm)
	privmap := xaModUnitPrivmap(alHead(unit), ifm, alTail(unit))
	_pchk := xaCheckPureSyntax(mforms)
	noTc := xaCliNoTypecheckP()
	strictTc := func() any { if alEqual(objid, "std_") { return nil }; return xaCliStrictTypesP() }()
	o2 := xaCliO2P()
	acrMode := xaCliAcrMode()
	preemptP := alEq(acrMode, alSym("acr"))
	mod0a := xaCmodNew()
	cflags := func() any { if (alTruthy(noTc) || alTruthy(strictTc)) { return xaCflagsWithTc(nil, noTc, strictTc) }; return nil }()
	mod0b := func() any { if (alTruthy(o2) || alTruthy(noTc) || alTruthy(strictTc)) { return xaCmodUpd(mod0a, _o2, []any{o2, nil, nil, cflags}) }; return mod0a }()
	mod0c := func() any { if alTruthy(preemptP) { return xaCmodWithAcrPreempt(mod0b) }; return mod0b }()
	mod0 := xaXaoCmodFpContract(xaCmodUpd(mod0c, _objpfx, objid))
	mod0e := xaXaoSeedExterns(extalist, mod0)
	mod1a := xaXifScanUnit(mforms, objid, xaTgxExtItems(ifitems), ifm, privmap, mod0e)
	_ffi := xaFfiValidateMod(mod1a)
	genRefs := xaXaoGenStdRefs(xaCmodXcmfuns(mod1a))
	mod1 := xaRstlLowerCmod(xaXaoSeedGenRefs(genRefs, mod1a))
	mod1u := xaCheckUniqueMod(xaCheckFnCapsMod(mod1, nil))
	mod1s0 := xaShakeMod(xaTrmKeepImpls(mod1u), nil)
	mod1s := func() any { if alEq(xaCmodXcmfunord(mod1s0), xaCmodXcmfunord(mod1u)) { return mod1s0 }; return xaCheckFnCapsMod(mod1s0, nil) }()
	mod1f := xaInferFixparams(mod1s)
	mres0 := func() any { if alTruthy(o2) { return xaO2MresBuild(xaCmodXcmfunord(mod1f), xaCmodXcmfuns(mod1f), nil) }; return nil }()
	mod1ty0 := func() any { if alTruthy(o2) { return xaAirPrepCmodCanonTail(mod1f, mres0, true) }; return xaInferTypesMod(mod1f) }()
	mod1ty := xaXaoEtaWrapEffpolyMod(mod1ty0)
	localSet := xaBuildNameSet(xaCmodXcmfunord(mod1ty), nil)
	extalist1 := xaXaoGenRefExterns(genRefs, localSet, extalist)
	aliasMetas := xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm))
	mvRetMap := xaXaoA64MvRetMap(xaTgxExtItems(ifitems), aliasMetas, map[any]any{})
	extSigs := xaXaoA64ExtSigsLoop(extalist1, localSet, mvRetMap, map[any]any{})
	fnLblMapExt := xaXaoA64ExtLblsLoop(extalist1, localSet, map[any]any{})
	topFn := xaAirPickTopFnPfx(xaCmodXcmfuns(mod1ty), fnLblMapExt, alCat("xa_top_", objid), 0)
	lr := xaAirLLowerModCmodOpts(mod1ty, topFn, []any{alCat("xao_", objid), true, extSigs})
	hmod := func() any { if alTruthy(xaAirErrP(lr)) { return func() any { panic(alTail(lr)) }() }; return alTail(lr) }()
	modData := xaAirModData(hmod)
	fnLblMapLoc := xaAirBuildFnLblMap(mod1ty, topFn)
	fnLblMap0 := xaXaoA64OverlayMap(mapKeys(fnLblMapLoc), fnLblMapLoc, fnLblMapExt)
	dataMap := xaAirBuildDataMapLoop(modData, map[any]any{})
	lmod0 := xaAirOptCompileHmod(nil, hmod)
	lmod := func() any { if alTruthy(acrMode) { return xaXaoAcrRewriteLmod(lmod0, mod1ty, extSigs, preemptP) }; return lmod0 }()
	verifyIr := xaCliVerifyIrP()
	_verify := func() any { if alTruthy(verifyIr) { return xaAirM4bRequireVerified(xaAirVerifyModExtOpts(lmod, nil, extSigs)) }; return true }()
	lfuncs := xaAirModFuncs(lmod)
	fnLblMap1 := xaAirRegLiftedLamsPfxLoop(lfuncs, fnLblMap0, objid, 0)
	fnLblMap := func() any { if alTruthy(acrMode) { return xaAcrAllBcloFnLbls(fnLblMap1) }; return fnLblMap1 }()
	cmod0b := xaAirEmitLamClos(lfuncs, fnLblMap, topFn, mod1ty)
	fSp := xaAirSplitTopFn(lfuncs, topFn, xaCmodXcmfuns(cmod0b), nil, nil)
	uRes := xaAirXaoX64CompilePar(alHead(fSp), modData, fnLblMap, dataMap, cmod0b, verifyIr)
	uPl := func() any { if alTruthy(xaAirErrP(uRes)) { return func() any { panic(alTail(uRes)) }() }; return alTail(uRes) }()
	uIrs := nth(0, uPl)
	cmod0c1 := xaCmodUpd(nth(1, uPl), _code, nil)
	tRes := func() any { if (alTail(fSp) == nil) { return xaAirOk([]any{nil, cmod0c1}) }; return xaAirXaoX64CompilePar(alTail(fSp), modData, fnLblMap, dataMap, cmod0c1, verifyIr) }()
	tPl := func() any { if alTruthy(xaAirErrP(tRes)) { return func() any { panic(alTail(tRes)) }() }; return alTail(tRes) }()
	tIrs := nth(0, tPl)
	cmod0c := xaCmodUpd(nth(1, tPl), _code, nil)
	jtblMap := func() any { if alTruthy(preemptP) { return xaAcrExtractJtblsPfx(xaCmodXcmdata(cmod0c), nil, nil, map[any]any{}, alCat(objid, "xjtbl_")) }; return nil }()
	uFlat := func() any { if alTruthy(acrMode) { return xaAirXaoX64FlattenIrsAcr(uIrs, alHead(fSp), cmod0c, objid, preemptP, jtblMap, nil, 0) }; return alCons(xaAirXaoX64FlattenIrs(uIrs, cmod0c, nil), 0) }()
	btEndLbl := alCat(objid, "xbt_end")
	tFlat := func() any {
		if alTruthy(acrMode) {
			return xaAirXaoX64FlattenIrsAcr(
				tIrs,
				alTail(fSp),
				cmod0c,
				objid,
				preemptP,
				jtblMap,
				xaAsm(alHead(uFlat), label(btEndLbl)),
				alTail(uFlat),
			)
		} else {
			return alCons(xaAirXaoX64FlattenIrs(tIrs, cmod0c, xaAsm(alHead(uFlat), label(btEndLbl))), 0)
		}
	}()
	hookIr := xaXaoOptHooksAirX64(localSet, forcehooks)
	initlbl := alCat("xa_init_", objid)
	ipr := xaAirXaoX64InitIrAcr(
		initlbl,
		true,
		cmod0c,
		topFn,
		fnLblMap,
		func() any { if alTruthy(acrMode) { return alTail(tFlat) }; return 0 }(),
	)
	mod5 := alHead(ipr)
	initIr := alTail(ipr)
	codeForms := reverse(xaRevPrepend(initIr, xaRevPrepend(hookIr, alHead(tFlat))))
	tres0 := func() any { if alTruthy(xao7P) { return xaXaoEncTextBin(codeForms) }; return xaXaoEncText(codeForms) }()
	utePr := xaXaoExtractUserTextEnd(nth(2, tres0), btEndLbl, nil)
	userTextEnd := alHead(utePr)
	tres := []any{nth(0, tres0), nth(1, tres0), alTail(utePr), nth(3, tres0)}
	g2 := xaEmitDataBigslots(reverse(xaCmodXcmbigord(mod5)), mod5, nil)
	g3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(mod5)), mod5, g2)
	g4 := xaEmitDataSymslots(reverse(xaCmodXcmsymord(mod5)), mod5, g3)
	gres := func() any { if alTruthy(xao7P) { return xaXaoEncDataBin(reverse(g4)) }; return xaXaoEncData(reverse(g4)) }()
	m1 := xaEmitDataGlobs(reverse(xaCmodXcmglobord(mod5)), mod5, nil)
	mres := func() any { if alTruthy(xao7P) { return xaXaoEncDataBin(reverse(m1)) }; return xaXaoEncData(reverse(m1)) }()
	c1 := xaEmitDataSymstrs(reverse(xaCmodXcmsymord(mod5)), mod5, nil)
	c2 := xaEmitDataBigstrs(reverse(xaCmodXcmbigord(mod5)), mod5, c1)
	c3 := xaEmitDataStrs(reverse(xaCmodXcmstrord(mod5)), mod5, c2)
	c4 := xaRevPrepend(reverse(xaCmodXcmdata(mod5)), c3)
	c5 := xaEmitDataFnclos(xaCmodXcmfunord(mod5), mod5, c4)
	cres := func() any { if alTruthy(xao7P) { return xaXaoEncDataBin(reverse(c5)) }; return xaXaoEncData(reverse(c5)) }()
	expnames := xaExportNamesFor(mod5)
	return xaXaoAbiDescEmit(
		mod5,
		lmod,
		xao7P,
		func() any { if alTruthy(xao7P) { return xaXao7Format(objid, initlbl, nil, tres, gres, mres, cres, expnames, mod5, nil, userTextEnd) }; return xaXaoFormat(objid, initlbl, tres, gres, mres, cres, expnames, mod5, userTextEnd) }(),
	)
}

// Compile one x86-64 AIR module into text-format `XAO1`.
// !caps: (!jit !io !try)
func xaCompileXaoAirX64Core(forms0 any, objid any, extalist any, forcehooks any, ifitems any) any {
	return xaCompileXaoAirX64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, nil, nil)
}

// Compile one x86-64 AIR module into binary `XAO7`.
// !caps: (!jit !io !try)
func xaCompileXao7AirX64Core(forms0 any, objid any, extalist any, forcehooks any, ifitems any) any {
	return xaCompileXaoAirX64CoreFmt(forms0, objid, extalist, forcehooks, ifitems, true, nil)
}

// Compile the full (unshaken) portable runtime with the M4b trampolines, JIT compat bridges, and JIT symtab into
// a linkable x86-64 `_runtime` `XAO1`/`XAO7` object (plus an `xa_init__rt_` routine if it interns literals).
func xaCompileRtXaoAirX64Fmt(xao7P any) any {
	rtPr := xaAirRtFullModAndLblMap("x86-64")
	rtMod := alHead(rtPr)
	rtFnLblMap := alTail(rtPr)
	fpre := xaBeX64FpxPreconds(rtMod)
	proofLabels := alPut(rtFnLblMap, alSym("xa-fpx-runtime-preconditions"), fpre)
	cmod0 := xaCmodUpd(xaCmodNew(), _objpfx, "_rt_")
	rtDm := xaBeX64BuildDataMapLoop(xaAirModData(rtMod), map[any]any{})
	rtRes := xaAirXaoX64CompilePar(xaAirModFuncs(rtMod), xaAirModData(rtMod), proofLabels, rtDm, cmod0, nil)
	rtPl := func() any { if alTruthy(xaAirErrP(rtRes)) { return func() any { panic(alTail(rtRes)) }() }; return alTail(rtRes) }()
	rtIrs := nth(0, rtPl)
	cmod1 := xaCmodUpd(nth(1, rtPl), _code, nil)
	needInit := ((!(xaCmodXcmquos(cmod1) == nil)) ||
		(!(xaCmodXcmsymord(cmod1) == nil)) ||
		(!(xaCmodXcmbigord(cmod1) == nil)))
	ipr := func() any { if alTruthy(needInit) { return xaAirXaoX64InitIrAs("xa_init__rt_", nil, cmod1, "", map[any]any{}) }; return alCons(cmod1, nil) }()
	cmod2 := alHead(ipr)
	initIr := alTail(ipr)
	trampCode := xaAppendFast(xaAirM4bTrampolineIr(), xaAirM4bJitCompatIr())
	rtCode0 := xaAirXaoX64FlattenIrs(rtIrs, cmod2, xaRevPrepend(trampCode, nil))
	rtCode := reverse(func() any { if alTruthy(needInit) { return xaRevPrepend(initIr, rtCode0) }; return rtCode0 }())
	bcloRefs := mapKeys(xaAirRtBcloTable())
	g2 := xaEmitDataBigslots(reverse(xaCmodXcmbigord(cmod2)), cmod2, nil)
	g3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(cmod2)), cmod2, g2)
	g4 := xaEmitDataSymslots(reverse(xaCmodXcmsymord(cmod2)), cmod2, g3)
	ec1 := xaEmitDataSymstrs(reverse(xaCmodXcmsymord(cmod2)), cmod2, nil)
	ec2 := xaEmitDataBigstrs(reverse(xaCmodXcmbigord(cmod2)), cmod2, ec1)
	ec3 := xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod2)), cmod2, ec2)
	extraC := reverse(xaRevPrepend(reverse(xaCmodXcmdata(cmod2)), ec3))
	rtData0 := xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, nil), extraC)
	defLbls := xaAirM4bCollectDataLbls(
		rtCode,
		xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nil)),
	)
	jitSyms := xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, fpre), defLbls, nil)
	rtData := xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, jitSyms), extraC)
	tres := func() any { if alTruthy(xao7P) { return xaXaoEncTextBin(rtCode) }; return xaXaoEncText(rtCode) }()
	gres := func() any {
		if (g4 == nil) {
			return []any{0, "", nil, nil}
		} else if alTruthy(xao7P) {
			return xaXaoEncDataBin(reverse(g4))
		} else {
			return xaXaoEncData(reverse(g4))
		}
	}()
	mres := []any{0, "", nil, nil}
	cres := func() any { if alTruthy(xao7P) { return xaXaoEncDataBin(rtData) }; return xaXaoEncData(rtData) }()
	if alTruthy(xao7P) {
		return xaXao7Format(
			"_runtime",
			func() any { if alTruthy(needInit) { return "xa_init__rt_" }; return nil }(),
			true,
			tres,
			gres,
			mres,
			cres,
			nil,
			xaCmodNew(),
			nil,
			0,
		)
	} else {
		return xaXaoFormat(
			"_runtime",
			func() any { if alTruthy(needInit) { return "xa_init__rt_" }; return "NONE" }(),
			tres,
			gres,
			mres,
			cres,
			nil,
			xaCmodNew(),
			0,
		)
	}
}

// Compile the x86-64 portable runtime into a `_runtime` `XAO1` text object.
func xaCompileRtXaoAirX64() any {
	return xaCompileRtXaoAirX64Fmt(nil)
}

// Compile the x86-64 portable runtime into a `_runtime` `XAO7` binary object.
func xaCompileRtXao7AirX64() any {
	return xaCompileRtXaoAirX64Fmt(true)
}

// Build the bundled Linux x86-64 ACR optional runtime manifest (core scheduler, dirty I/O, epoll/uring reactor, par).
func xaXaoAcrRtManifest() any {
	allForms := xaAppendFast(
		xaAcrRtForms(),
		xaAppendFast(xaAcrDioForms(), xaAppendFast(xaAcrReactorForms(), xaAcrParForms())),
	)
	allSigs := xaAppendFast(
		xaAcrRtExpectedSigs(),
		xaAppendFast(
			xaAcrDioExpectedSigs(),
			xaAppendFast(xaAcrReactorExpectedSigs(), xaAcrParExpectedSigs()),
		),
	)
	allAsm := xaAppendFast(xaAcrRtAsmIr(), xaAcrReactorX64AsmIr())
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
		"xa_acr_xao_runtime",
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

// Route `rt_gc_entry`'s call from stock `rt_gc_run` to ACR's pooled `rt_acr_gc_run` (fails closed if missing).
func xaXaoAcrGcGate(ir any, seen any, acc any) any {
	if (ir == nil) {
		if alTruthy(seen) {
			return reverse(acc)
		} else {
			panic("acr-xao: rt_gc_entry call to rt_gc_run missing")
		}
	} else if (alEqual(alHead(ir), []any{9, "rt_gc_run"}) || alEqual(alHead(ir), []any{"call", "rt_gc_run"})) {
		return xaXaoAcrGcGate(alTail(ir), true, alCons([]any{alHead(alHead(ir)), "rt_acr_gc_run"}, acc))
	} else {
		return xaXaoAcrGcGate(alTail(ir), seen, alCons(alHead(ir), acc))
	}
}

// Patch the quad after `(label "acr_max_frame")` in normalized ACR `.data` to `mf` (fails closed if absent).
func xaXaoAcrPatchMaxFrame(xs any, mf any, acc any) any {
	if (xs == nil) {
		panic("acr-xao: acr_max_frame missing from ACR runtime .data")
	} else if (pairp(alHead(xs)) &&
		alEqual(alHead(alHead(xs)), 0) &&
		alEqual(nth(1, alHead(xs)), "acr_max_frame")) {
		if (pairp(alTail(xs)) && pairp(alHead(alTail(xs))) && alEqual(alHead(alHead(alTail(xs))), 46)) {
			return xaAppendFast(reverse(acc), alCons(alHead(xs), alCons([]any{46, mf}, alTail(alTail(xs)))))
		} else {
			panic("acr-xao: acr_max_frame is not followed by a quad")
		}
	} else {
		return xaXaoAcrPatchMaxFrame(alTail(xs), mf, alCons(alHead(xs), acc))
	}
}

// Validate, lower, and verify the unshaken optional ACR runtime routines for `_runtime_acr` XAO compilation.
func xaXaoAcrLowerRt() any {
	man := xaXaoAcrRtManifest()
	manifest := xaAcrPrepareManifest(man)
	stockRaw := alTail(manifest)
	vr := alHead(manifest)
	if (!alTruthy(xaAcrOkP(vr))) {
		panic(alTail(vr))
	} else {
		vv := alTail(vr)
		optData := nth(0, vv)
		optRforms := nth(1, vv)
		optSigs := nth(2, vv)
		optLbls := nth(3, vv)
		asmNorm := nth(4, vv)
		dataNorm := xaXaoAcrPatchMaxFrame(nth(5, vv), 4096, nil)
		mergedSigs := xaAcrMergeMap(optSigs, nth(2, stockRaw))
		mergedLbls := xaAcrMergeMap(optLbls, nth(3, stockRaw))
		optFns0 := xaAirRtLowerRoutines(optRforms, "x86-64", mergedSigs)
		optFns := xaAirLFixEffectsOpts(optFns0, true)
		_asmOk := xaAcrCheckAsmCalls(optFns, xaAcrManAsmRoots(man))
		optLmod := xaAirMkMod(xaAcrManName(man), optData, optFns, []any{"privileged"})
		ver := xaAcrVerifyModPar(optLmod, true)
		if (nth(0, ver) == nil) {
			panic(alCat("acr-xao: optional AIR verification failed: ", xaBeX64JoinErrs(nth(1, ver))))
		} else {
			return []any{optFns, optData, mergedLbls, asmNorm, dataNorm}
		}
	}
}

// Compile the full portable runtime plus the full ACR green-actor runtime (scheduler, dirty I/O, reactor, par,
// handwritten switch/poll ASM, `rt_acr_gc_run` gate, and ACR `.data`) into a linkable x86-64 `_runtime` `XAO1`/`XAO7`.
func xaCompileRtAcrXaoAirX64Fmt(xao7P any) any {
	rtPr := xaAirRtFullModAndLblMap("x86-64")
	rtMod := alHead(rtPr)
	rtFnLblMap := alTail(rtPr)
	fpre := xaBeX64FpxPreconds(rtMod)
	proofLabels := alPut(rtFnLblMap, alSym("xa-fpx-runtime-preconditions"), fpre)
	acrRt := xaXaoAcrLowerRt()
	optFns := nth(0, acrRt)
	optData := nth(1, acrRt)
	mergedLbls := nth(2, acrRt)
	asmNorm := nth(3, acrRt)
	acrData := alCons([]any{xaOpId("align8")}, nth(4, acrRt))
	cmod0 := xaCmodUpd(xaCmodNew(), _objpfx, "_rt_")
	rtDm := xaBeX64BuildDataMapLoop(xaAirModData(rtMod), map[any]any{})
	rtRes := xaAirXaoX64CompilePar(xaAirModFuncs(rtMod), xaAirModData(rtMod), proofLabels, rtDm, cmod0, nil)
	rtPl := func() any { if alTruthy(xaAirErrP(rtRes)) { return func() any { panic(alTail(rtRes)) }() }; return alTail(rtRes) }()
	rtIrs := nth(0, rtPl)
	cmod1a := xaCmodUpd(nth(1, rtPl), _code, nil)
	optDm := xaBeX64BuildDataMapLoop(optData, map[any]any{})
	optRes := xaAirXaoX64CompilePar(optFns, optData, mergedLbls, optDm, cmod1a, nil)
	optPl := func() any { if alTruthy(xaAirErrP(optRes)) { return func() any { panic(alTail(optRes)) }() }; return alTail(optRes) }()
	optIrs := nth(0, optPl)
	cmod1 := xaCmodUpd(nth(1, optPl), _code, nil)
	needInit := ((!(xaCmodXcmquos(cmod1) == nil)) ||
		(!(xaCmodXcmsymord(cmod1) == nil)) ||
		(!(xaCmodXcmbigord(cmod1) == nil)))
	ipr := func() any { if alTruthy(needInit) { return xaAirXaoX64InitIrAs("xa_init__rt_", nil, cmod1, "", map[any]any{}) }; return alCons(cmod1, nil) }()
	cmod2 := alHead(ipr)
	initIr := alTail(ipr)
	trampCode := xaAppendFast(xaXaoAcrGcGate(xaAirM4bTrampolineIr(), nil, nil), xaAirM4bJitCompatIr())
	rtCode0 := xaAirXaoX64FlattenIrs(
		optIrs,
		cmod2,
		xaAirXaoX64FlattenIrs(rtIrs, cmod2, xaRevPrepend(asmNorm, xaRevPrepend(trampCode, nil))),
	)
	rtCode := reverse(func() any { if alTruthy(needInit) { return xaRevPrepend(initIr, rtCode0) }; return rtCode0 }())
	bcloRefs := mapKeys(xaAirRtBcloTable())
	g2 := xaEmitDataBigslots(reverse(xaCmodXcmbigord(cmod2)), cmod2, nil)
	g3 := xaEmitDataQuoslots(reverse(xaCmodXcmquos(cmod2)), cmod2, g2)
	g4 := xaEmitDataSymslots(reverse(xaCmodXcmsymord(cmod2)), cmod2, g3)
	ec1 := xaEmitDataSymstrs(reverse(xaCmodXcmsymord(cmod2)), cmod2, nil)
	ec2 := xaEmitDataBigstrs(reverse(xaCmodXcmbigord(cmod2)), cmod2, ec1)
	ec3 := xaEmitDataStrs(reverse(xaCmodXcmstrord(cmod2)), cmod2, ec2)
	extraC := xaAppendFast(reverse(xaRevPrepend(reverse(xaCmodXcmdata(cmod2)), ec3)), acrData)
	rtData0 := xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, nil), extraC)
	defLbls := xaAirM4bCollectDataLbls(
		rtCode,
		xaAirM4bCollectDataLbls(rtData0, xaLblPut("xa_bss_base", true, nil)),
	)
	jitSyms := xaAirRtFilterDefinedSyms(xaAirRtJitSymsX64(rtFnLblMap, fpre), defLbls, nil)
	rtData := xaAppendFast(xaAirM4bRtDataOpts(bcloRefs, jitSyms), extraC)
	tres := func() any { if alTruthy(xao7P) { return xaXaoEncTextBin(rtCode) }; return xaXaoEncText(rtCode) }()
	gres := func() any {
		if (g4 == nil) {
			return []any{0, "", nil, nil}
		} else if alTruthy(xao7P) {
			return xaXaoEncDataBin(reverse(g4))
		} else {
			return xaXaoEncData(reverse(g4))
		}
	}()
	mres := []any{0, "", nil, nil}
	cres := func() any { if alTruthy(xao7P) { return xaXaoEncDataBin(rtData) }; return xaXaoEncData(rtData) }()
	if alTruthy(xao7P) {
		return xaXao7Format(
			"_runtime",
			func() any { if alTruthy(needInit) { return "xa_init__rt_" }; return nil }(),
			true,
			tres,
			gres,
			mres,
			cres,
			nil,
			xaCmodNew(),
			nil,
			0,
		)
	} else {
		return xaXaoFormat(
			"_runtime",
			func() any { if alTruthy(needInit) { return "xa_init__rt_" }; return "NONE" }(),
			tres,
			gres,
			mres,
			cres,
			nil,
			xaCmodNew(),
			0,
		)
	}
}

// Compile the x86-64 ACR runtime into a `_runtime` `XAO1` text object.
func xaCompileRtAcrXaoAirX64() any {
	return xaCompileRtAcrXaoAirX64Fmt(nil)
}

// Compile the x86-64 ACR runtime into a `_runtime` `XAO7` binary object.
func xaCompileRtAcrXao7AirX64() any {
	return xaCompileRtAcrXaoAirX64Fmt(true)
}

// Compile the embedded standard library into an x86-64 AIR `std_` `XAO1` object with stdlib hooks enabled.
// !caps: (!jit !io !try)
func xaCompileStdlibXaoAirX64() any {
	return xaCompileXaoAirX64Core(xaStdEmbeddedForms(), "std_", nil, true, nil)
}

// Compile the embedded standard library into an x86-64 AIR `std_` `XAO7` object with stdlib hooks enabled.
// !caps: (!jit !io !try)
func xaCompileStdlibXao7AirX64() any {
	return xaCompileXao7AirX64Core(xaStdEmbeddedForms(), "std_", nil, true, nil)
}

// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO1`.
// !caps: (!jit !io !try)
func xaCompileXaoAirX64(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXaoAirX64Core(forms, objid, alHead(u), nil, alTail(u))
}

// Public entrypoint compiling user forms and validated `(externs-alist [interface-items])` into x86-64 AIR `XAO7`.
// !caps: (!jit !io !try)
func xaCompileXao7AirX64(forms any, objid any, extforms any) any {
	u := xaXaoUnpackExtforms(extforms)
	return xaCompileXao7AirX64Core(forms, objid, alHead(u), nil, alTail(u))
}

// Extract the bare type-parameter symbol of a generic header entry: the entry itself for a plain parameter or an
// `!e` effect variable, and `a` for a constrained pair `(a Ord ...)` whose tail names the traits it implements.
func xaTrmHdrTp(p any) any {
	if (pairp(p) && symbolp(alHead(p)) && (!(alHead(p) == nil))) {
		return alHead(p)
	} else {
		return p
	}
}

// Drop the trait constraints from a generic header tail, keeping the bare type and effect parameters in order.
func xaTrmHdrBareTail(ps any, acc any) any {
	if ((pairp(ps) == nil) || alTruthy(xaTrmpKwP(alHead(ps)))) {
		return reverse(acc)
	} else {
		return xaTrmHdrBareTail(alTail(ps), alCons(xaTrmHdrTp(alHead(ps)), acc))
	}
}

// Rebuild a `def` header without its trait constraints, so a walker that only needs `(name a b !e)` reads the
// same shape whether or not the source constrained the parameters.
func xaTrmHdrBare(hdr any) any {
	if (pairp(hdr) && symbolp(alHead(hdr)) && alTruthy(xaProperListP(hdr))) {
		return alCons(alHead(hdr), xaTrmHdrBareTail(alTail(hdr), nil))
	} else {
		return hdr
	}
}

// Test whether a top-level form head names a function definition that can appear as an impl method.
func xaTrmDefHeadP(hn any) any {
	return (alEqual(hn, "def") ||
		alEqual(hn, "defun") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defun-local"))
}

// Test whether a top-level form is a `(trait ...)` declaration.
func xaTrmTraitFormP(f any) any {
	return (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "trait"))
}

// Test whether a top-level form is an `(impl ...)` block.
func xaTrmImplFormP(f any) any {
	return (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "impl"))
}

// Test whether an `(impl ...)` block is the Wave-T11 parameterized spelling `(impl ((a Ord)) (Ord (list a)) ...)`,
// whose first form is a constraint list rather than the `(Trait Type)` header: a constraint list's first entry is
// itself a pair `(a Ord)`, while an unparameterized header `(Ord i64)` starts with the bare trait symbol.
func xaTrmImplConstrainedP(f any) any {
	return alAnd(pairp(f), func() any { return xaTrmpPimplFormP(f) })
}

// The `(Trait Type)` header form of an `(impl ...)` block, skipping a Wave-T11 leading constraint list, or nil
// when the block carries none.
func xaTrmImplHdrForm(f any) any {
	if alTruthy(xaTrmImplConstrainedP(f)) {
		if pairp(alTail(alTail(f))) {
			return nth(2, f)
		} else {
			return nil
		}
	} else if pairp(alTail(f)) {
		return nth(1, f)
	} else {
		return nil
	}
}

// The method forms of an `(impl ...)` block, skipping its header and any Wave-T11 leading constraint list, so a
// parameterized impl lowers exactly the same methods an unparameterized one does.
func xaTrmImplMethodForms(f any) any {
	if alTruthy(xaTrmImplConstrainedP(f)) {
		if pairp(alTail(alTail(f))) {
			return alTail(alTail(alTail(f)))
		} else {
			return nil
		}
	} else if pairp(alTail(f)) {
		return alTail(alTail(f))
	} else {
		return nil
	}
}

// Test whether a trait body entry is the Wave-T11 `:super` keyword introducing a supertrait specification.
func xaTrmSuperKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Trait body entries with every `:super <spec>` pair removed, so method collection never reads a supertrait
// specification as a method signature.
func xaTrmTraitMembers(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrmSuperKwP(alHead(ms))) {
		return xaTrmTraitMembers(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			acc,
		)
	} else {
		return xaTrmTraitMembers(alTail(ms), alCons(alHead(ms), acc))
	}
}

// Supertrait names declared by the `:super <spec>` entries of a trait body (`(Eq a)` contributes `eq`), which a
// sibling unit using the trait needs the interface of just as much as the trait's own name.
func xaTrmTraitSuperNames(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else if alTruthy(xaTrmSuperKwP(alHead(ms))) {
		sp := func() any { if pairp(alTail(ms)) { return nth(1, ms) }; return nil }()
		return xaTrmTraitSuperNames(
			func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
			xaTrmpSuperSpecNames(sp, acc),
		)
	} else {
		return xaTrmTraitSuperNames(alTail(ms), acc)
	}
}

// The method name one trait body entry introduces: a bare signature `(cmp ((x a)) -> i64)` or generic
// `((cmp b) ...)` names it directly, and a Wave-T11 default method `(def lt ((x a)) -> bool ...)` names it
// through its definition header, never through the `def` keyword itself. A trait body may not use the private
// `def-` or `defun-local` heads (`xa-tr-trait-def-head-p`), so such an entry is not read as a default method
// here either: the trait validator rejects the whole declaration.
func xaTrmTraitMemberName(m any) any {
	if (pairp(m) == nil) {
		return nil
	} else if (symbolp(alHead(m)) == nil) {
		if (pairp(alHead(m)) && symbolp(alHead(alHead(m))) && (!(alHead(alHead(m)) == nil))) {
			return alHead(alHead(m))
		} else {
			return nil
		}
	} else if (alHead(m) == nil) {
		return nil
	} else if alTruthy(xaTrmpAssocEntryP(m)) {
		if (pairp(alTail(m)) && symbolp(nth(1, m))) {
			return nth(1, m)
		} else {
			return nil
		}
	} else if (alTruthy(xaTrTraitDefHeadP(stringDowncase(alStr(alHead(m))))) && pairp(alTail(m))) {
		h := nth(1, m)
		if (symbolp(h) && (!(h == nil))) {
			return h
		} else if (pairp(h) && symbolp(alHead(h)) && (!(alHead(h) == nil))) {
			return alHead(h)
		} else {
			return nil
		}
	} else {
		return alHead(m)
	}
}

// Build the lowered global name `__xat_impl_<trait>_<type>_<method>` of one impl method: exactly the name Pass A
// gives the helper (`xa-tr-impl-name`, z-encoded components), so the interface stub a sibling unit links against
// is the very symbol the unit defines and the `__xa_impl_meta` record names.
func xaTrmImplFnName(trait any, type_ any, method any) any {
	return xaTrImplName(trait, type_, method)
}

// Test whether a name is a lowered impl method, the form tree shaking has to keep reachable from constrained
// generics and trait calls even when only a dispatch site names it.
func xaTrmImplFnP(nm any) any {
	return (stringp(nm) && (alLen(nm) >= 11) && alEqual(alSub(nm, 0, 11), "__xat_impl_"))
}

// Lowercased `(trait . type)` names of an `(impl (Ord i64) ...)` header, or nil when the header is malformed;
// a parameterized impl type `(list a)` contributes its head name, exactly as the lowering contract spells it,
// and a Wave-T11 leading constraint list `((a Ord))` is skipped before the header is read.
func xaTrmImplHead(f any) any {
	h := xaTrmImplHdrForm(f)
	if (pairp(h) && pairp(alTail(h))) {
		tr := alHead(h)
		ty0 := nth(1, h)
		ty := func() any { if pairp(ty0) { return alHead(ty0) }; return ty0 }()
		if (symbolp(tr) && (!(tr == nil)) && symbolp(ty) && (!(ty == nil))) {
			return alCons(stringDowncase(alStr(tr)), stringDowncase(alStr(ty)))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Rewrite one impl method into a top-level definition of its lowered name, keeping the original definition head
// (so a `def-` method stays module-private), the generic header tail, parameter list, return type, effects and
// body; a malformed method yields nil so the unit's own compile diagnoses it.
func xaTrmLowerMethod(m any, trait any, type_ any) any {
	if (pairp(m) &&
		symbolp(alHead(m)) &&
		alTruthy(xaProperListP(m)) &&
		pairp(alTail(m)) &&
		pairp(alTail(alTail(m))) &&
		alTruthy(xaTrmDefHeadP(stringDowncase(alStr(alHead(m)))))) {
		hdr := nth(1, m)
		nm := xaDefHdrName(hdr)
		if (nm == nil) {
			return nil
		} else {
			lname := alSym(xaTrmImplFnName(trait, type_, stringDowncase(alStr(nm))))
			nhdr := func() any { if pairp(hdr) { return alCons(lname, alTail(hdr)) }; return lname }()
			return alCons(alHead(m), alCons(nhdr, alTail(alTail(m))))
		}
	} else {
		return nil
	}
}

// Lower every method of one `(impl ...)` block.
func xaTrmLowerImplMethods(ms any, trait any, type_ any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		lw := xaTrmLowerMethod(alHead(ms), trait, type_)
		return xaTrmLowerImplMethods(
			alTail(ms),
			trait,
			type_,
			func() any { if (lw == nil) { return acc }; return alCons(lw, acc) }(),
		)
	}
}

// Lower every `(impl ...)` block of a top-level form list to its `def` methods, in source order.
func xaTrmLowerImpls(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		return xaTrmLowerImpls(
			alTail(forms),
			func() any {
				if (xaTrmImplFormP(f) == nil) {
					return acc
				} else if alTruthy(xaTrmpIfaceMpImplP(f)) {
					return xaRevPrepend(xaTrmpIfaceLowerImpl(f), acc)
				} else {
					hd := xaTrmImplHead(f)
					if (hd == nil) {
						return acc
					} else {
						return xaRevPrepend(xaTrmLowerImplMethods(xaTrmImplMethodForms(f), alHead(hd), alTail(hd), nil), acc)
					}
				}
			}(),
		)
	}
}

// Collect the method names a `(trait ...)` declaration introduces, so they become interface triggers. Wave-T11
// `:super <spec>` entries contribute no method, and a default `(def lt ...)` method contributes `lt`.
func xaTrmTraitMethodNames(ms any, acc any) any {
	mems := xaTrmTraitMembers(ms, nil)
	return xaTrmTraitMethodNamesLoop(mems, acc)
}

// Fold the method names of already `:super`-filtered trait body entries onto `acc`.
func xaTrmTraitMethodNamesLoop(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return acc
	} else {
		nm := xaTrmTraitMemberName(alHead(ms))
		return xaTrmTraitMethodNamesLoop(
			alTail(ms),
			func() any { if (nm == nil) { return acc }; return alCons(stringDowncase(alStr(nm)), acc) }(),
		)
	}
}

// Collect XIF1 trigger names from every `(trait ...)` and `(impl ...)` form of a unit: the trait name, each
// Wave-T11 `:super` supertrait name, each trait method name (default methods included) and each impl's trait
// and type name, so a sibling unit that mentions any of them pulls this module's interface and its lowered
// impl signatures.
func xaTrmFormTriggers(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else {
		f := alHead(forms)
		if alTruthy(xaTrmTraitFormP(f)) {
			hdr := func() any { if pairp(alTail(f)) { return nth(1, f) }; return nil }()
			tn := func() any {
				if (symbolp(hdr) && (!(hdr == nil))) {
					return hdr
				} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
					return alHead(hdr)
				} else {
					return nil
				}
			}()
			acc1 := func() any { if (tn == nil) { return acc }; return alCons(stringDowncase(alStr(tn)), acc) }()
			acc2 := xaTrmTraitSuperNames(alTail(alTail(f)), acc1)
			return xaTrmFormTriggers(alTail(forms), xaTrmTraitMethodNames(alTail(alTail(f)), acc2))
		} else if alTruthy(xaTrmImplFormP(f)) {
			hd := xaTrmImplHead(f)
			return xaTrmFormTriggers(
				alTail(forms),
				xaTrmpIfaceImplTrigs(
					f,
					func() any { if (hd == nil) { return acc }; return alCons(alHead(hd), alCons(alTail(hd), acc)) }(),
				),
			)
		} else {
			return xaTrmFormTriggers(alTail(forms), acc)
		}
	}
}

// Keep only the lowered impl methods of a name list, the tree-shaking roots a trait call or constrained generic
// can reach through a dispatch site no reachability scan can name.
func xaTrmImplRoots(names any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		return xaTrmImplRoots(
			alTail(names),
			func() any { if alTruthy(xaTrmImplFnP(alHead(names))) { return alCons(alHead(names), acc) }; return acc }(),
		)
	}
}

// Extend a module's explicit `(export ...)` roots with its lowered impl methods, so `--shake` with an export list
// never drops an impl a constrained generic or trait call still selects. A module without an explicit export list
// is left alone: its roots are computed from the public (or user) functions, which already cover the impls.
func xaTrmKeepImpls(mod any) any {
	exps := xaCmodXcmexports(mod)
	if (exps == nil) {
		return mod
	} else {
		impls := xaTrmImplRoots(xaCmodXcmfunord(mod), nil)
		if (impls == nil) {
			return mod
		} else {
			return xaCmodWithV(mod, alPut(alTail(alTail(alTail(mod))), 16, xaAppendFast(exps, impls)))
		}
	}
}

// Public shake roots of a module plus every lowered impl method it defines, private (`def-`) impls included.
func xaTrmPubImplRoots(mod any) any {
	return xaAppendFast(
		xaShakeCollectPub(xaCmodXcmfunord(mod), xaCmodXcmlocals(mod), nil),
		xaTrmImplRoots(xaCmodXcmfunord(mod), nil),
	)
}

// Check whether a form's head symbol (case-insensitively) matches one of the names in `names`.
func xaXifHeadInP(f any, names any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := stringDowncase(alStr(alHead(f)))
		return xaXifNameInP(hn, names)
	} else {
		return nil
	}
}

// Linear membership test for a lowercased string in a list of head names.
func xaXifNameInP(hn any, names any) any {
	if (names == nil) {
		return nil
	} else if alEqual(hn, alHead(names)) {
		return true
	} else {
		return xaXifNameInP(hn, alTail(names))
	}
}

// Filter a list of top-level forms down to those whose head symbol appears in `names`.
func xaXifPick(forms any, names any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		return xaXifPick(
			alTail(forms),
			names,
			func() any { if alTruthy(xaXifHeadInP(alHead(forms), names)) { return alCons(alHead(forms), acc) }; return acc }(),
		)
	}
}

// Strip refinement predicates from typed parameter specs, keeping only `(param type)` or bare param names for XIF stubs.
func xaXifStripParams(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaXifStripParams(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return []any{alHead(p), nth(1, p)} }; return p }(), acc),
		)
	}
}

// Test whether a parameter-list entry is the `&rest` marker, which names no parameter of its own: the spec after
// it (bare `xs` or typed `(xs (list T))`) is the one bound parameter the tail contributes.
func xaXifRestMarkerP(p any) any {
	return (symbolp(p) && (!(p == nil)) && alEqual(stringDowncase(alStr(p)), "&rest"))
}

// Count the parameters an XIF1 `S` line declares, skipping `&rest` markers so a typed `&rest (xs (list T))` tail
// is counted once, as the definition itself binds it.
func xaXifParamCount(ps any, n any) any {
	if (pairp(ps) == nil) {
		return n
	} else if alTruthy(xaXifRestMarkerP(alHead(ps))) {
		return xaXifParamCount(alTail(ps), n)
	} else {
		return xaXifParamCount(alTail(ps), (n + 1))
	}
}

// Test syntactically whether any parameter in `ps` carries a type annotation `(param type ...)`.
func xaXifParamsTypedP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if pairp(alHead(ps)) {
		return true
	} else {
		return xaXifParamsTypedP(alTail(ps))
	}
}

// True for the head of a Wave-T9B/T21 length-indexed packed vector type (`(f64-vec N)` .. `(u8-vec N)`), including
// its `!`-unique and `&`-borrowed spellings. The plain `(vec T N)` form is headed by `vec`.
func xaXifLenvecHeadP(hs any) any {
	return (alEqual(hs, "f64-vec") ||
		alEqual(hs, "i64-vec") ||
		alEqual(hs, "f32-vec") ||
		alEqual(hs, "i32-vec") ||
		alEqual(hs, "u8-vec") ||
		alEqual(hs, "!f64-vec") ||
		alEqual(hs, "!i64-vec") ||
		alEqual(hs, "!f32-vec") ||
		alEqual(hs, "!i32-vec") ||
		alEqual(hs, "!u8-vec") ||
		alEqual(hs, "&f64-vec") ||
		alEqual(hs, "&i64-vec") ||
		alEqual(hs, "&f32-vec") ||
		alEqual(hs, "&i32-vec") ||
		alEqual(hs, "&u8-vec"))
}

// True for a fixed literal or compound linear length index inside a type application, never a refinement predicate,
// so `-> (f64-vec 16)` and `-> (f64-vec (+ N 1))` survive an XIF1 round trip with their length intact.
func xaXifLenIndexP(x any) any {
	return alOr(
		(numberp(x) && (f64p(x) == nil) && (x >= 0)),
		func() any {
			return alAnd(
				pairp(x),
				func() any {
					return alAnd(
						xaProperListP(x),
						func() any {
							return alAnd(
								symbolp(alHead(x)),
								func() any {
									return alAnd(
										(!(alHead(x) == nil)),
										func() any {
											return func() any {
												op := alStr(alHead(x))
												return ((alEqual(op, "+") || alEqual(op, "-") || alEqual(op, "*")) &&
													pairp(alTail(x)) &&
													pairp(alTail(alTail(x))))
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
}

// True when a 2-element return annotation is a packed length-indexed vector `(f64-vec len)` rather than a refinement.
func xaXifLenvecRetP(rawret any) any {
	return alAnd(
		pairp(rawret),
		func() any {
			return alAnd(
				xaProperListP(rawret),
				func() any {
					return alAnd(
						pairp(alTail(rawret)),
						func() any {
							return alAnd(
								(alTail(alTail(rawret)) == nil),
								func() any {
									return alAnd(
										symbolp(alHead(rawret)),
										func() any {
											return alAnd(
												(!(alHead(rawret) == nil)),
												func() any {
													return alAnd(
														xaXifLenvecHeadP(stringDowncase(alStr(alHead(rawret)))),
														func() any {
															return alOr((!(pairp(nth(1, rawret)))), func() any { return xaXifLenIndexP(nth(1, rawret)) })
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

// Syntactically strip a `(Type (pred ...))` return refinement without validating unknown sibling type names.
// `(or ...)` joins the compound type heads that are never a refinement, so a union return type survives the
// round trip; `(pid M)` needs no entry because its module argument is a bare symbol, and adding one would stop
// a genuine `(pid (not (null result)))` refinement from being stripped. A nested union argument
// (`(list (or i64 str))`, `(pid (or i64 str))`) is a type too: `or` heads both a union and a refinement
// predicate, and only the predicate mentions `result`. A length-indexed `(f64-vec 16)` or `(f64-vec (+ N 1))` is a
// type as well: its argument is a length index, so it is never read as a refinement, while a genuine refinement on
// such a return (`((f64-vec (+ N 1)) (pred result))`) still strips to `(f64-vec (+ N 1))`.
func xaXifStripRetRef(rawret any, fntpset any) any {
	if (pairp(rawret) &&
		alTruthy(xaProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil) &&
		pairp(nth(1, rawret)) &&
		(xaXifLenvecRetP(rawret) == nil)) {
		t0 := alHead(rawret)
		p0 := nth(1, rawret)
		resIsTp := ((!(fntpset == nil)) && (!(xaSbHasP("result", fntpset) == nil)))
		mentRes := alAnd((resIsTp == nil), func() any { return xaRetMentionsResultP(p0) })
		if (symbolp(t0) &&
			(alEqual(stringDowncase(alStr(t0)), "values") ||
				alEqual(stringDowncase(alStr(t0)), "fn") ||
				alEqual(stringDowncase(alStr(t0)), "struct") ||
				alEqual(stringDowncase(alStr(t0)), "?") ||
				alEqual(stringDowncase(alStr(t0)), "or") ||
				alEqual(stringDowncase(alStr(t0)), "tuple") ||
				alEqual(stringDowncase(alStr(t0)), "future") ||
				alEqual(stringDowncase(alStr(t0)), "record") ||
				alEqual(stringDowncase(alStr(t0)), "!record"))) {
			return rawret
		} else if alTruthy(xaXifUnionTypeArgP(p0, mentRes)) {
			return rawret
		} else if (alTruthy(mentRes) || alTruthy(xaRetPredHeadP(p0))) {
			return t0
		} else {
			return rawret
		}
	} else {
		return rawret
	}
}

// True when the second item of a 2-element return spec is a closed union type argument rather than a
// refinement predicate, so `-> (list (or i64 str))` keeps its element type through an XIF1 stub.
func xaXifUnionTypeArgP(p0 any, mentRes any) any {
	return ((mentRes == nil) &&
		pairp(p0) &&
		symbolp(alHead(p0)) &&
		alEqual(stringDowncase(alStr(alHead(p0))), "or"))
}

// Build an AVL set of lowercase type-parameter names from a generic function header tail, skipping `!e` effect
// vars and reading the bare parameter out of a Wave-T9C constrained pair `(a Ord ...)`.
func xaXifHdrTpset(ps any, acc any) any {
	if ((pairp(ps) == nil) || alTruthy(xaTrmpKwP(alHead(ps)))) {
		return acc
	} else {
		p := xaTrmHdrTp(alHead(ps))
		if (symbolp(p) && (xaSymBangP(p) == nil)) {
			return xaXifHdrTpset(alTail(ps), xaAvlPut(stringDowncase(alStr(p)), true, acc))
		} else {
			return xaXifHdrTpset(alTail(ps), acc)
		}
	}
}

// Test whether a generic function header tail declares any `!e` effect variable (a constrained `(a Ord)` pair
// never is one: effect parameters carry no trait constraints).
func xaXifHdrHasEffvarP(ps any) any {
	if (pairp(ps) == nil) {
		return nil
	} else if alTruthy(xaSymBangP(xaTrmHdrTp(alHead(ps)))) {
		return true
	} else {
		return xaXifHdrHasEffvarP(alTail(ps))
	}
}

// Test whether a raw type worklist contains any effect-annotated `(fn (arg...) ret !caps)` form.
func xaXifRawHasFnEffP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (pairp(x) &&
			symbolp(alHead(x)) &&
			alEqual(stringDowncase(alStr(alHead(x))), "fn") &&
			pairp(alTail(x)) &&
			pairp(alTail(alTail(x))) &&
			pairp(alTail(alTail(alTail(x)))) &&
			alTruthy(func() any {
				ef := nth(3, x)
				return alOr(
					xaSymBangP(ef),
					func() any {
						return alAnd(pairp(ef), func() any { return xaSymBangP(alHead(ef)) })
					},
				)
			}())) {
			return true
		} else if pairp(x) {
			return xaXifRawHasFnEffP(alCons(alHead(x), alCons(alTail(x), rem)))
		} else {
			return xaXifRawHasFnEffP(rem)
		}
	}
}

// Map backslash, LF, and CR to single-line XIF1 escapes so S-expression payloads never break line framing.
func xaXifEscLineRep(c any) any {
	if alEqual(c, 92) {
		return "\\\\"
	} else if alEqual(c, 10) {
		return "\\n"
	} else if alEqual(c, 13) {
		return "\\r"
	} else {
		return nil
	}
}

// Iteratively escape backslash, LF, and CR bytes in a formatted XIF1 line payload.
func xaXifEscLineLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		return xaJoinRev(alCons(alSub(s, start, n), acc))
	} else {
		r := xaXifEscLineRep(alAt(s, i))
		if (r == nil) {
			return xaXifEscLineLoop(s, (i + 1), n, start, acc)
		} else {
			return xaXifEscLineLoop(s, (i + 1), n, (i + 1), alCons(r, alCons(alSub(s, start, i), acc)))
		}
	}
}

// Escape backslash, LF, and CR in an XIF1 `M` or `S` S-expression payload to preserve single-line framing.
func xaXifEscLine(s any) any {
	return xaXifEscLineLoop(s, 0, alLen(s), 0, nil)
}

// Return the last element of a non-empty list, or `nil` if empty.
func xaXifLastForm(xs any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaXifLastForm(alTail(xs))
	}
}

// Build a list of `n` `'any` type symbols for synthesizing an untyped `(values any ...)` XIF1 return stub.
func xaXifMkAnys(n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaXifMkAnys((n - 1), alCons(alSym("any"), acc))
	}
}

// Explicit-stack tail-recursive walker inferring a static multi-value return count (> 1) from tail expressions, or 1.
func xaXifBodyMvCountStk(stk any) any {
	if (stk == nil) {
		return 1
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) && symbolp(alHead(e))) {
			hn := stringDowncase(alStr(alHead(e)))
			args := alTail(e)
			if alEqual(hn, "values") {
				n := xaListLen(args)
				if (n > 1) {
					return n
				} else {
					return xaXifBodyMvCountStk(rem)
				}
			} else if (alEqual(hn, "progn") || alEqual(hn, "with-arena")) {
				laste := xaXifLastForm(args)
				return xaXifBodyMvCountStk(func() any { if (laste == nil) { return rem }; return alCons(laste, rem) }())
			} else if (alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) {
				laste := func() any { if pairp(alTail(args)) { return xaXifLastForm(alTail(args)) }; return nil }()
				return xaXifBodyMvCountStk(func() any { if (laste == nil) { return rem }; return alCons(laste, rem) }())
			} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
				laste := func() any { if (pairp(alTail(args)) && pairp(alTail(alTail(args)))) { return xaXifLastForm(alTail(alTail(args))) }; return nil }()
				return xaXifBodyMvCountStk(func() any { if (laste == nil) { return rem }; return alCons(laste, rem) }())
			} else if alEqual(hn, "if") {
				s1 := func() any { if pairp(alTail(alTail(args))) { return alCons(nth(2, args), rem) }; return rem }()
				s2 := func() any { if pairp(alTail(args)) { return alCons(nth(1, args), s1) }; return s1 }()
				return xaXifBodyMvCountStk(s2)
			} else {
				return xaXifBodyMvCountStk(rem)
			}
		} else {
			return xaXifBodyMvCountStk(rem)
		}
	}
}

// Infer a static multi-value return count (> 1) from an untyped function body's tail expression, or 1 if scalar/unknown.
func xaXifBodyMvCount(body any) any {
	e := xaXifLastForm(body)
	if (e == nil) {
		return 1
	} else {
		return xaXifBodyMvCountStk([]any{e})
	}
}

// Canonicalizes one compound linear length AST via `xa-vlin-parse` and `xa-vlin-fmt-user` into grammar-valid user AST.
func xaXifCanonVlinSlot(expr any) any {
	slot := xaVlinParse(expr)
	txt := xaVlinFmtUser(slot)
	fs := xaStdParseLisp(txt)
	if pairp(fs) {
		return alHead(fs)
	} else {
		return expr
	}
}

// Canonicalizes compound linear lengths across a list of raw type expressions, keeping non-tail recursion mutual.
func xaXifCanonVlinList(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaXifCanonVlinList(alTail(xs), alCons(xaXifCanonVlinRaw1(alHead(xs)), acc))
	}
}

// Canonicalizes compound linear lengths in structural record items, rejecting direct compound field lengths with C9.
func xaXifCanonVlinRec(items any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else if (symbolp(alHead(items)) &&
		(!(alHead(items) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(items))), "&open")) {
		return xaAppendFast(reverse(acc), items)
	} else {
		it := alHead(items)
		if (alAnd(
			pairp(it),
			func() any {
				return alAnd(xaProperListP(it), func() any { return pairp(alTail(it)) })
			},
		) == nil) {
			return xaXifCanonVlinRec(alTail(items), alCons(it, acc))
		} else if pairp(alTail(alTail(it))) {
			fty := nth(2, it)
			bad := xaXaoT21DirectVlinLen(fty)
			if (!(bad == nil)) {
				panic(alCat("Type error: record field length ", alCat(xaStdFormatSexp(bad), " must be a length variable or a literal")))
			} else {
				return xaXifCanonVlinRec(
					alTail(items),
					alCons([]any{nth(0, it), nth(1, it), xaXifCanonVlinRaw1(fty)}, acc),
				)
			}
		} else {
			fty := nth(1, it)
			bad := xaXaoT21DirectVlinLen(fty)
			if (!(bad == nil)) {
				panic(alCat("Type error: record field length ", alCat(xaStdFormatSexp(bad), " must be a length variable or a literal")))
			} else {
				return xaXifCanonVlinRec(alTail(items), alCons([]any{nth(0, it), xaXifCanonVlinRaw1(fty)}, acc))
			}
		}
	}
}

// Canonicalizes compound linear lengths inside associated-type RHS items of a `(dyn (Trait ...))` spec.
func xaXifCanonVlinDyn(items any, acc any) any {
	if (pairp(items) == nil) {
		return reverse(acc)
	} else if (pairp(alHead(items)) &&
		alTruthy(xaProperListP(alHead(items))) &&
		alEqual(xaListLen(alHead(items)), 3) &&
		symbolp(alHead(alHead(items))) &&
		alEqual(alStr(alHead(alHead(items))), "=")) {
		return xaXifCanonVlinDyn(
			alTail(items),
			alCons([]any{nth(0, alHead(items)), nth(1, alHead(items)), xaXifCanonVlinRaw1(nth(2, alHead(items)))}, acc),
		)
	} else {
		return xaXifCanonVlinDyn(alTail(items), alCons(alHead(items), acc))
	}
}

// Canonicalizes compound linear lengths inside a raw type expression into user-facing grammar-valid AST.
func xaXifCanonVlinRaw(ty any) any {
	if (alAnd(
		pairp(ty),
		func() any {
			return alAnd(xaProperListP(ty), func() any { return (symbolp(alHead(ty)) && (!(alHead(ty) == nil))) })
		},
	) == nil) {
		return ty
	} else {
		hs := stringDowncase(alStr(alHead(ty)))
		if alEqual(hs, "quote") {
			return ty
		} else if (alTruthy(xaXaoT21VecHeadP(hs)) && alEqual(xaListLen(ty), 3)) {
			et := xaXifCanonVlinRaw1(nth(1, ty))
			l0 := nth(2, ty)
			return []any{
				alHead(ty),
				et,
				func() any { if pairp(l0) { return xaXifCanonVlinSlot(l0) }; return l0 }(),
			}
		} else if (alTruthy(xaXaoT21LenvecHeadP(hs)) && alEqual(xaListLen(ty), 2)) {
			l0 := nth(1, ty)
			return []any{alHead(ty), func() any { if pairp(l0) { return xaXifCanonVlinSlot(l0) }; return l0 }()}
		} else if alTruthy(xaXaoT21RecHeadP(hs)) {
			return alCons(alHead(ty), xaXifCanonVlinRec(alTail(ty), nil))
		} else if (alEqual(hs, "fn") && pairp(alTail(ty)) && pairp(alTail(alTail(ty)))) {
			ps := func() any { if alTruthy(xaProperListP(nth(1, ty))) { return xaXifCanonVlinList(nth(1, ty), nil) }; return nth(1, ty) }()
			rt := xaXifCanonVlinRaw1(nth(2, ty))
			return alCons(alHead(ty), alCons(ps, alCons(rt, alTail(alTail(alTail(ty))))))
		} else if (alEqual(hs, "dyn") && pairp(alTail(ty)) && pairp(nth(1, ty))) {
			return []any{alHead(ty), alCons(alHead(nth(1, ty)), xaXifCanonVlinDyn(alTail(nth(1, ty)), nil))}
		} else {
			return alCons(alHead(ty), xaXifCanonVlinList(alTail(ty), nil))
		}
	}
}

// Mutual-recursion indirection for `xa-xif-canon-vlin-raw` to preserve Stage-0 zero direct non-tail recursion.
func xaXifCanonVlinRaw1(ty any) any {
	return xaXifCanonVlinRaw(ty)
}

// Canonicalizes compound linear lengths in the type annotations of a stub parameter list.
func xaXifCanonVlinParams(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps))) && (!(stringp(nth(1, alHead(ps)))))) {
		return xaXifCanonVlinParams(
			alTail(ps),
			alCons(alCons(alHead(alHead(ps)), alCons(xaXifCanonVlinRaw(nth(1, alHead(ps))), alTail(alTail(alHead(ps))))), acc),
		)
	} else {
		return xaXifCanonVlinParams(alTail(ps), alCons(alHead(ps), acc))
	}
}

// Canonicalizes raw variant field types `(vname ft1 ...)` of a `__xa_data_meta` `rawvars` list.
func xaXifCanonVlinRawvars(rvs any, acc any) any {
	if (pairp(rvs) == nil) {
		return reverse(acc)
	} else {
		v := alHead(rvs)
		return xaXifCanonVlinRawvars(
			alTail(rvs),
			alCons(func() any { if (pairp(v) && pairp(alTail(v))) { return alCons(alHead(v), xaXifCanonVlinList(alTail(v), nil)) }; return v }(), acc),
		)
	}
}

// Canonicalizes compound linear lengths in published `__xa_type_meta`, `__xa_struct_meta`, `__xa_data_meta` and `__xa_newtype_meta` records.
func xaXifCanonVlinMetas(ms any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		m := alHead(ms)
		mh := func() any { if (pairp(m) && symbolp(alHead(m))) { return stringDowncase(alStr(alHead(m))) }; return "" }()
		ml := func() any { if pairp(m) { return xaListLen(m) }; return 0 }()
		nm := func() any {
			if (alEqual(mh, "__xa_type_meta") && (ml >= 5)) {
				b1 := xaXifCanonVlinRaw(nth(4, m))
				if alEqual(ml, 6) {
					mk := nth(5, m)
					mk1 := func() any {
						if (pairp(mk) &&
							symbolp(alHead(mk)) &&
							alEqual(stringDowncase(alStr(alHead(mk))), "ctr") &&
							pairp(alTail(mk))) {
							return []any{alHead(mk), xaXifCanonVlinRaw(nth(1, mk))}
						} else {
							return mk
						}
					}()
					return []any{nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1, mk1}
				} else {
					return []any{nth(0, m), nth(1, m), nth(2, m), nth(3, m), b1}
				}
			} else if (alEqual(mh, "__xa_struct_meta") && alEqual(ml, 7)) {
				return []any{
					nth(0, m),
					nth(1, m),
					nth(2, m),
					nth(3, m),
					nth(4, m),
					xaXifCanonVlinList(nth(5, m), nil),
					nth(6, m),
				}
			} else if (alEqual(mh, "__xa_data_meta") && alEqual(ml, 7)) {
				return []any{
					nth(0, m),
					nth(1, m),
					nth(2, m),
					nth(3, m),
					nth(4, m),
					nth(5, m),
					xaXifCanonVlinRawvars(nth(6, m), nil),
				}
			} else if (alEqual(mh, "__xa_newtype_meta") && alEqual(ml, 7)) {
				return []any{
					nth(0, m),
					nth(1, m),
					nth(2, m),
					nth(3, m),
					xaXifCanonVlinRaw(nth(4, m)),
					nth(5, m),
					nth(6, m),
				}
			} else {
				return m
			}
		}()
		return xaXifCanonVlinMetas(alTail(ms), alCons(nm, acc))
	}
}

// Checks whether any published metadata record in `ms` carries a Pillar C compound length or `#L:` descriptor.
func xaXifMetasNeedT21P(ms any) any {
	if (pairp(ms) == nil) {
		return nil
	} else if alTruthy(xaXaoT21MetaNeedsP(alHead(ms))) {
		return true
	} else {
		return xaXifMetasNeedT21P(alTail(ms))
	}
}

// Format a typed, generic, unique-annotated, effect-polymorphic, untyped-MV, variadic, or generated function definition as `(cons S-line stub-ast)`
// without validating types against incomplete single-file `stypes`, canonicalizing compound linear lengths into user-facing text.
func xaXifSigLinePair(f0 any, stypes any, isgen any) any {
	f := xaNteUserSpell(f0)
	hdr := nth(1, f)
	isgenfn := pairp(hdr)
	hdn := xaDefHdrName(hdr)
	sthdr := xaTrmHdrBare(hdr)
	fname := func() any { if symbolp(hdn) { return stringDowncase(alStr(hdn)) }; return stringDowncase(alStr(hdr)) }()
	fntpset := func() any { if alTruthy(isgenfn) { return xaXifHdrTpset(alTail(hdr), nil) }; return nil }()
	params := nth(2, f)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	hasret := alHead(sig)
	rawret := func() any { if alTruthy(hasret) { return xaXifCanonVlinRaw(xaRecSortRaw(xaXifStripRetRef(nth(1, sig), fntpset))) }; return nil }()
	hascap := nth(2, sig)
	rawcap := nth(3, sig)
	mvCnt := func() any { if alTruthy(hasret) { return 1 }; return xaXifBodyMvCount(nth(4, sig)) }()
	if (alTruthy(isgen) ||
		alTruthy(isgenfn) ||
		alTruthy(hasret) ||
		alTruthy(xaXifParamsTypedP(params)) ||
		(xaRestMarkerIdx(params, 0) >= 0)) {
		sp := xaXifCanonVlinParams(xaRecSortRawParams(xaXifStripParams(params, nil), nil), nil)
		pts := xaXifParamRawTypes(sp, nil)
		rawtypes := func() any { if alTruthy(hasret) { return alCons(rawret, pts) }; return pts }()
		keepCap := alAnd(
			hascap,
			func() any {
				return alOr(
					alAnd(isgenfn, func() any { return xaXifHdrHasEffvarP(alTail(hdr)) }),
					func() any {
						return alOr(xaXifRawHasFnEffP(rawtypes), func() any { return xaTrmImplFnP(fname) })
					},
				)
			},
		)
		stub := func() any {
			if (alTruthy(hasret) && alTruthy(keepCap)) {
				return []any{alSym("def"), sthdr, sp, alSym("->"), rawret, rawcap, nil}
			} else if alTruthy(hasret) {
				return []any{alSym("def"), sthdr, sp, alSym("->"), rawret, xaXifNullBody(isgen, params, nth(4, sig))}
			} else if ((mvCnt > 1) && alTruthy(keepCap)) {
				return []any{
					alSym("def"),
					sthdr,
					sp,
					alSym("->"),
					alCons(alSym("values"), xaXifMkAnys(mvCnt, nil)),
					rawcap,
					nil,
				}
			} else if (mvCnt > 1) {
				return []any{
					alSym("def"),
					sthdr,
					sp,
					alSym("->"),
					alCons(alSym("values"), xaXifMkAnys(mvCnt, nil)),
					nil,
				}
			} else if alTruthy(keepCap) {
				return []any{alSym("def"), sthdr, sp, rawcap, nil}
			} else {
				return []any{alSym("def"), sthdr, sp, nil}
			}
		}()
		return alCons(xaCat5(
			"S ",
			xaXaoEsc(fname),
			" ",
			alStr(xaXifParamCount(params, 0)),
			alCat(" ", xaXifEscLine(xaStdFormatSexp(stub)), "\n"),
		), stub)
	} else if (mvCnt > 1) {
		sp := xaXifStripParams(params, nil)
		stub := []any{
			alSym("def"),
			sthdr,
			sp,
			alSym("->"),
			alCons(alSym("values"), xaXifMkAnys(mvCnt, nil)),
			nil,
		}
		return alCons(xaCat5(
			"S ",
			xaXaoEsc(fname),
			" ",
			alStr(xaXifParamCount(params, 0)),
			alCat(" ", xaXifEscLine(xaStdFormatSexp(stub)), "\n"),
		), stub)
	} else {
		return nil
	}
}

// Stub body of a generated definition: a nullary ADT constructor (no parameters, the single generated tag-only body
// `(__xa_vec_lit k)`) keeps that body, the proof a sibling's checker needs before it types `(C)` at an expected
// instance (`xa-xif-record-xnull`). A user definition never reaches here with `isgen`, so its stub body stays nil.
func xaXifNullBody(isgen any, params any, body any) any {
	if (alTruthy(isgen) &&
		(params == nil) &&
		pairp(body) &&
		(alTail(body) == nil) &&
		alTruthy(xaXifNullLitP(alHead(body)))) {
		return alHead(body)
	} else {
		return nil
	}
}

// True for a tag-only vector literal `(__xa_vec_lit k)` with an integer tag `k`.
func xaXifNullLitP(b any) any {
	return (pairp(b) &&
		symbolp(alHead(b)) &&
		alEqual(alStr(alHead(b)), "__xa_vec_lit") &&
		pairp(alTail(b)) &&
		(alTail(alTail(b)) == nil) &&
		numberp(nth(1, b)) &&
		(!(f64p(nth(1, b)))))
}

// Format one function definition as an `S <name> <arity> <stub>` XIF1 line, or nil if untyped scalar.
func xaXifSigLine(f any, stypes any, isgen any) any {
	pr := xaXifSigLinePair(f, stypes, isgen)
	if (pr == nil) {
		return nil
	} else {
		return alHead(pr)
	}
}

// Emit deduplicated `S` signature lines while tracking whether any emitted stub uses a Pillar C compound length.
func xaXifSigLinesT21(defs any, stypes any, isgen any, seen any, acc any, t21p any) any {
	if (defs == nil) {
		return []any{acc, seen, t21p}
	} else if (xaXifDefShapeOkP(alHead(defs)) == nil) {
		return xaXifSigLinesT21(alTail(defs), stypes, isgen, seen, acc, t21p)
	} else {
		f := alHead(defs)
		nm := stringDowncase(alStr(xaDefHdrName(nth(1, f))))
		if alTruthy(xaSbGet(nm, seen)) {
			return xaXifSigLinesT21(alTail(defs), stypes, isgen, seen, acc, t21p)
		} else {
			pr := xaXifSigLinePair(f, stypes, isgen)
			seen1 := xaSbPut(nm, true, seen)
			if (pr == nil) {
				return xaXifSigLinesT21(alTail(defs), stypes, isgen, seen1, acc, t21p)
			} else {
				return xaXifSigLinesT21(
					alTail(defs),
					stypes,
					isgen,
					seen1,
					alCons(alHead(pr), acc),
					alOr(t21p, func() any { return xaXaoT21StubNeedsP(alTail(pr)) }),
				)
			}
		}
	}
}

// Emit deduplicated `S` signature lines for a list of function definitions into an XIF1 accumulator.
func xaXifSigLines(defs any, stypes any, isgen any, seen any, acc any) any {
	r := xaXifSigLinesT21(defs, stypes, isgen, seen, acc, nil)
	return alCons(nth(0, r), nth(1, r))
}

// Tests that a `def`/`defun` form is a proper list with a header, a proper parameter list (`()` included), and a body
// tail, the only shape `xa-xif-sig-line` can stub without walking a dotted list or a bare-symbol parameter list.
func xaXifDefShapeOkP(f any) any {
	return alAnd(
		xaProperListP(f),
		func() any {
			return alAnd(
				pairp(alTail(f)),
				func() any {
					return alAnd(pairp(alTail(alTail(f))), func() any { return xaProperListP(nth(2, f)) })
				},
			)
		},
	)
}

// Collect all lowercase constructor names from an expanded `__xa_data_meta` variant descriptor list.
func xaXifVariantNames(vmeta any, acc any) any {
	if (vmeta == nil) {
		return acc
	} else {
		return xaXifVariantNames(alTail(vmeta), alCons(stringDowncase(alStr(alHead(alHead(vmeta)))), acc))
	}
}

// Collect type and variant trigger names from `__xa_struct_meta`/`__xa_data_meta` forms for XIF1 `T` lines.
func xaXifMetaTriggers(metas any, acc any) any {
	if (metas == nil) {
		return acc
	} else {
		m := alHead(metas)
		if (alEqual(alHead(m), alSym("__xa_mod_meta")) || alEqual(alHead(m), alSym("__xa_data_base"))) {
			return xaXifMetaTriggers(alTail(metas), acc)
		} else if alEqual(alHead(m), alSym("__xa_data_meta")) {
			return xaXifMetaTriggers(
				alTail(metas),
				xaXifVariantNames(nth(3, m), alCons(stringDowncase(alStr(nth(1, m))), acc)),
			)
		} else {
			return xaXifMetaTriggers(alTail(metas), alCons(stringDowncase(alStr(nth(1, m))), acc))
		}
	}
}

// Collect generated function names (constructors, accessors, predicates) as XIF1 `T` trigger names.
func xaXifDefTriggers(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		return xaXifDefTriggers(
			alTail(defs),
			alCons(stringDowncase(alStr(xaDefHdrName(nth(1, alHead(defs))))), acc),
		)
	}
}

// Collect `mod:<name>` triggers for top-level `(module <name> ...)` blocks and preserved `__xa_mod_meta` records.
func xaXifModTriggers(forms any, seen any, acc any) any {
	if (forms == nil) {
		return alCons(seen, acc)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alTruthy(func() any {
				hn := stringDowncase(alStr(alHead(f)))
				return (alEqual(hn, "module") || alEqual(hn, "__xa_mod_meta"))
			}()) &&
			pairp(alTail(f))) {
			mp := stringDowncase(alStr(nth(1, f)))
			if (xaAvlGet(mp, seen) == nil) {
				return xaXifModTriggers(alTail(forms), xaAvlPut(mp, true, seen), alCons(alCat("mod:", mp), acc))
			} else {
				return xaXifModTriggers(alTail(forms), seen, acc)
			}
		} else {
			return xaXifModTriggers(alTail(forms), seen, acc)
		}
	}
}

// Derive `mod:<prefix>` triggers from slash-qualified symbol names when definitions were pre-flattened.
func xaXifSlashModTriggers(names any, seen any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		sl := stringFind(nm, "/", 0)
		if ((sl > 0) && (xaAvlGet(alSub(nm, 0, sl), seen) == nil)) {
			mp := alSub(nm, 0, sl)
			return xaXifSlashModTriggers(alTail(names), xaAvlPut(mp, true, seen), alCons(alCat("mod:", mp), acc))
		} else {
			return xaXifSlashModTriggers(alTail(names), seen, acc)
		}
	}
}

// Format expanded struct/data metadata forms as `M <meta>` XIF1 lines.
func xaXifMetaLines(metas any, acc any) any {
	if (metas == nil) {
		return acc
	} else {
		return xaXifMetaLines(
			alTail(metas),
			alCons(alCat("M ", xaXifEscLine(xaStdFormatSexp(alHead(metas))), "\n"), acc),
		)
	}
}

// Prepend space-separated escaped trigger names onto an accumulator for building the XIF1 `T` line.
func xaXifJoinNames(ns XaCompStrList, acc XaCompStrList) XaCompStrList {
	if (ns == nil) {
		return acc
	} else {
		return xaXifJoinNames(alTail(ns), alCons(alCat(" ", xaXaoEsc(alHead(ns))), acc))
	}
}

// Strip function bodies across top-level forms and nested `module` blocks to accelerate module expansion during XIF extraction;
// a dotted form list keeps its tail so the module expander reports the malformed `module` form itself.
func xaXifStripForms(forms any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else if (pairp(forms) == nil) {
		return xaRevPrepend(acc, forms)
	} else {
		return xaXifStripForms(alTail(forms), alCons(xaXifStripDef(alHead(forms)), acc))
	}
}

// Replace a `def`/`defun` body with `nil` while preserving its parameter list, return-type arrow, and capability clause for fast XIF extraction.
func xaXifStripDef(f any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := stringDowncase(alStr(alHead(f)))
		if (alEqual(hn, "def") || alEqual(hn, "defun")) {
			if (pairp(alTail(f)) && pairp(alTail(alTail(f))) && pairp(alTail(alTail(alTail(f))))) {
				tail := alTail(alTail(alTail(f)))
				sig := xaSplitDefunSig(tail)
				if (alTruthy(alHead(sig)) && alTruthy(nth(2, sig))) {
					return []any{alHead(f), nth(1, f), nth(2, f), alSym("->"), nth(1, sig), nth(3, sig), nil}
				} else if alTruthy(alHead(sig)) {
					return []any{alHead(f), nth(1, f), nth(2, f), alSym("->"), nth(1, sig), nil}
				} else if alTruthy(nth(2, sig)) {
					return []any{alHead(f), nth(1, f), nth(2, f), nth(3, sig), nil}
				} else {
					return []any{alHead(f), nth(1, f), nth(2, f), nil}
				}
			} else {
				return f
			}
		} else if (alEqual(hn, "module") && pairp(alTail(f))) {
			return alCons(alHead(f), alCons(nth(1, f), xaXifStripForms(alTail(alTail(f)), nil)))
		} else if (alEqual(hn, "impl") && pairp(alTail(f))) {
			return alCons(alHead(f), alCons(nth(1, f), xaXifStripForms(alTail(alTail(f)), nil)))
		} else {
			return f
		}
	} else {
		return f
	}
}

// Derive a module's `XIF1` cross-module interface (triggers, struct/data/type metas, and typed/unique signature stubs) for incremental XAO linking.
// !caps: (!jit !try)
func xaXaoIface(forms0 any) any {
	return xaXaoIfaceCore(forms0, nil, nil, true, nil)
}

// Interface phase 2: re-derive the interface with the sibling `(xif-meta ...)` items (`extforms` = `(items)`) the
// unit's own compile will see, so its struct/data metas use cross-unit aliases, type names and the linker's ADT
// tag-base pins exactly as compiled. Pins alone (no sibling metas) repeat the isolated, provisional derivation.
// !caps: (!jit !try)
func xaXaoIfaceWith(forms0 any, extforms any) any {
	_shape := func() any { if ((extforms == nil) || (pairp(extforms) && (alTail(extforms) == nil))) { return true }; return func() any { panic("Malformed XAO extforms") }() }()
	rawItems := func() any { if pairp(extforms) { return alHead(extforms) }; return nil }()
	_ok := xaXaoChkIfitems(rawItems)
	items := xaNteItems(rawItems)
	_t18 := xaTrefChkItemsT18(items, nil, nil)
	ifm := xaXifPickItemMetas(items, nil)
	return xaXaoIfaceCore(forms0, ifm, xaXifPickDbasePins(items, nil), (ifm == nil), nil)
}

// Module-expands a module-using unit's body-stripped forms for its interface, after the whole-program frontend scan
// (`xa-fe-scan-forms-opts`) so a malformed form such as `(def f x -> i64 1)` inside a module gets the whole-program
// diagnostic instead of reaching (and crashing) the module rewriter, which trusts the shapes that scan enforces.
func xaXifExpandModForms(forms0 any, ifm any, partial any) any {
	_fe := xaFeScanFormsOpts(forms0, nil)
	return xaExpandModulesIfOpt(xaXifStripForms(forms0, nil), ifm, partial)
}

// Collects all lowercased symbol names appearing inside a raw type expression tree into an AVL set.
func xaXifCollectTypeSyms(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if symbolp(x) {
			return xaXifCollectTypeSyms(
				rem,
				func() any { if (x == nil) { return acc }; return xaAvlPut(stringDowncase(alStr(x)), true, acc) }(),
			)
		} else if pairp(x) {
			return xaXifCollectTypeSyms(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		} else {
			return xaXifCollectTypeSyms(rem, acc)
		}
	}
}

// Collects all type symbol names referenced in parameter or return annotations of exported `udefs` so opaque private structs/ADTs stay typecheckable.
func xaXifUdefsSigTypes(defs any, acc any) any {
	if (defs == nil) {
		return acc
	} else {
		f := alHead(defs)
		if alTruthy(xaXifDefShapeOkP(f)) {
			return xaXifUdefsSigTypes(alTail(defs), xaXifCollectTypeSyms(xaXifStubRawTypes(f), acc))
		} else {
			return xaXifUdefsSigTypes(alTail(defs), acc)
		}
	}
}

// Expand a macro-containing unit for interface derivation, deferring unknown sibling imports during Phase-1 (`partial`)
// so module-private `defmacro`s expand cleanly before sibling module metadata arrives.
// !caps: !jit
func xaXifExpandMacForms(forms0 any, ifm any, partial any) any {
	if (partial == nil) {
		return xaExpandProgramIf(forms0, ifm)
	} else {
		forms1 := xaNtDesugarForms(forms0)
		forms := xaNormVecLits(forms1)
		_chk := xaCheckNoInternalSymsOnlyOpts(forms, nil)
		_chkx := xaUmacChkNoXamDefs(forms)
		_nchk := xaModChkNestedModimp(forms)
		hasm := xaModHasFormsP(forms)
		mres := func() any { if alTruthy(hasm) { return xaExpandModulesWithModsExt(forms, xaModIfmTypes(ifm, nil), xaModIfmMods(ifm, nil), ifm, true) }; return alCons(forms, nil) }()
		mforms := alHead(mres)
		impUnqual := alTail(mres)
		_pchk := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(mforms) }; return nil }()
		_clash := xaUmacChkFnMacroClash(mforms, xaUmacTopMacroNames(mforms, nil))
		_tmc := xaTrChkMacroCollide(mforms, ifm)
		startId := (xaUmacMaxMgLoop([]any{mforms}, 0) + 1)
		res := xaUmacRunPassCore(mforms, startId, 0, nil, nil, xaUmacTotalFuel(), ifm, nil, impUnqual)
		if alTruthy(alHead(res)) {
			out0 := nth(0, alTail(res))
			hset := nth(1, alTail(res))
			out1 := func() any { if alTruthy(hasm) { return xaModEnforcePrivs(xaMhStrip(out0)) }; return out0 }()
			_chk2 := xaCheckNoInternalOpsOpts(out1, nil)
			return xaNtDesugarForms(xaUmacPruneDeadHelpers(out1, hset))
		} else {
			panic(alCat("Macro expansion error: ", alTail(res)))
		}
	}
}

// Shared interface derivation; `ifm` (sibling metas, or nil in isolation) seeds alias expansion and the struct table,
// and `pins` (linker `__xa_data_base` forms) fix the tag bases of the unit's own `data` declarations.
// !caps: (!jit !try)
func xaXaoIfaceCore(forms0 any, ifm any, pins any, partial any, xmeP any) any {
	tp0 := func() any { if alTruthy(xmeP) { return xaModXaoXmeMeta(forms0) }; return []any{forms0, nil, nil} }()
	forms0b := xaNtDesugarForms(nth(0, tp0))
	_pgchk := xaUmacChkPrognDefmacroLoop(xaUmacTagForms(forms0b, nil, nil))
	hasMac := xaUmacHasDefmacroP(forms0b)
	hasMod := func() any { if alTruthy(hasMac) { return nil }; return xaModHasFormsP(forms0b) }()
	mforms0 := func() any {
		if alTruthy(hasMac) {
			return xaXifExpandMacForms(forms0b, ifm, partial)
		} else if alTruthy(hasMod) {
			return xaXifExpandModForms(forms0b, ifm, partial)
		} else {
			return forms0b
		}
	}()
	uif := func() any { if alTruthy(xaModHasFormsP(forms0b)) { return xaModUnitIface(forms0b, ifm) }; return alCons(nil, nil) }()
	xmeMods := nth(2, tp0)
	modMetas := func() any { if (xmeMods == nil) { return alHead(uif) }; return xaAppendFast(alHead(uif), xmeMods) }()
	xmePriv := nth(1, tp0)
	privmap := func() any { if (xmePriv == nil) { return alTail(uif) }; return xaModPrivUnion(xaAvlKeysStk([]any{xmePriv}, nil), xmePriv, alTail(uif)) }()
	tares := xaTaXifExpandIf(mforms0, ifm)
	mforms := alHead(tares)
	tmetas := alTail(tares)
	sd0 := xaXifPick(mforms, []any{"struct", "defstruct", "data"}, nil)
	sd := func() any { if alTruthy(hasMac) { return sd0 }; return xaNormVecLits(sd0) }()
	init := func() any { if alTruthy(partial) { return xaAvlPut("__xif_partial_fields", true, nil) }; return nil }()
	seed := xaMacSeedMetas(xaAppendFast(ifm, pins), init, nil)
	alltp := alTail(xaAvlGet("__all_tparams", seed))
	stbl := xaNtCollectAll(sd, seed, alltp)
	exp := xaMacExpandTopLoop(sd, stbl, alCons(1, nil), nil)
	sdmetas := xaXifPick(exp, []any{"__xa_struct_meta", "__xa_data_meta", "__xa_newtype_meta"}, nil)
	mod1 := xaScanPreMetas(sdmetas, xaCmodNew())
	tt := xaCmodTyptbl(mod1)
	stypes := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	gdefs0 := xaXifPick(exp, []any{"defun"}, nil)
	_rsv := xaXaoChkReservedDefs(xaAppendFast(mforms, gdefs0))
	gpub := xaModFilterPubDefs(gdefs0, privmap, nil, nil)
	gdefs := alHead(gpub)
	gpubSet := alTail(gpub)
	gpubKeys := func() any { if (privmap == nil) { return nil }; return xaAvlKeysStk([]any{gpubSet}, nil) }()
	udefs0 := xaXifPick(mforms, []any{"def", "defun"}, nil)
	implDefs0 := xaXifPick(
		xaTrxuIfaceInh(mforms, ifm, xaTrmpIfaceAddInherited(mforms, xaTrmLowerImpls(mforms, nil))),
		[]any{"def", "defun"},
		nil,
	)
	implDefs := func() any { if (privmap == nil) { return implDefs0 }; return alHead(xaModFilterPubDefs(implDefs0, privmap, nil, nil)) }()
	udefs := func() any { if (implDefs == nil) { return udefs0 }; return xaAppendFast(udefs0, implDefs) }()
	tgen0 := xaTgxIfaceRecords(forms0b, ifm, pins, privmap, partial)
	tgen := xaTrxuPubRecs(tgen0, privmap, xaXifUdefsSigTypes(udefs, nil), nil)
	sigTypes := func() any { if (privmap == nil) { return nil }; return xaXifCollectTypeSyms([]any{tgen}, xaXifUdefsSigTypes(udefs, nil)) }()
	pubMetas := xaXifCanonVlinMetas(
		xaModFilterPubMetas(xaAppendFast(tmetas, sdmetas), privmap, gpubSet, gpubKeys, sigTypes, nil),
		nil,
	)
	trmetas := xaXifPubTraitMetas(xaTrxuMetasInh(xaTrMetas(mforms), mforms, ifm, nil), privmap, sigTypes, nil)
	metas0 := xaAppendFast(modMetas, xaAppendFast(pubMetas, xaAppendFast(trmetas, tgen)))
	atset := xaTratIfaceNames(xaAppendFast(mforms, ifm), nil)
	r1 := xaXifSigLinesT21(
		reverse(xaTrdynCanon(xaTratIfaceStrip(udefs, atset, nil))),
		stypes,
		nil,
		nil,
		nil,
		nil,
	)
	r2 := xaXifSigLinesT21(
		reverse(xaTrdynCanon(xaTratIfaceStrip(gdefs, atset, nil))),
		stypes,
		true,
		nth(1, r1),
		nth(0, r1),
		nth(2, r1),
	)
	dynp := xaTrdynFormsUseP([]any{udefs, gdefs})
	feat0 := func() any {
		if (alTruthy(xaTrmpHasMeta2P(trmetas)) ||
			alTruthy(xaRecFormsUseP([]any{udefs, gdefs, metas0})) ||
			alTruthy(dynp)) {
			if (alTruthy(dynp) || alTruthy(xaTrefXifT18P(trmetas))) {
				return []any{[]any{alSym("__xa_xif_feat"), "t15"}, []any{alSym("__xa_xif_feat"), "t18"}}
			} else {
				return []any{[]any{alSym("__xa_xif_feat"), "t15"}}
			}
		} else {
			return nil
		}
	}()
	t21p := alOr(
		nth(2, r2),
		func() any {
			return alOr(
				xaXifMetasNeedT21P(metas0),
				func() any {
					return xaNteIfaceT21P(pubMetas, []any{udefs, gdefs}, xaNteMetaNames(xaAppendFast(sdmetas, ifm), nil))
				},
			)
		},
	)
	feat := func() any { if alTruthy(t21p) { return xaAppendFast(feat0, []any{[]any{alSym("__xa_xif_feat"), "t21"}}) }; return feat0 }()
	metas := xaAppendFast(modMetas, xaAppendFast(pubMetas, xaAppendFast(xaAppendFast(feat, trmetas), tgen)))
	trigs0 := xaTgxTriggerNames(
		tgen,
		xaTrmFormTriggers(mforms, xaXifDefTriggers(gdefs, xaXifMetaTriggers(pubMetas, nil))),
	)
	mtrig := xaXifModTriggers(
		func() any { if (xmeMods == nil) { return forms0b }; return xaAppendFast(forms0b, xmeMods) }(),
		nil,
		trigs0,
	)
	trigs := xaXifSlashModTriggers(trigs0, alHead(mtrig), alTail(mtrig))
	tline := xaJoinRev(alCons("\n", xaXifJoinNames(trigs, []any{"T"})))
	mlines := xaXifMetaLines(metas, nil)
	return xaJoinRev(xaRevPrepend(reverse(nth(0, r2)), xaRevPrepend(reverse(mlines), []any{tline, "XIF1\n"})))
}

// Interface items handed to xa-compile-xao: (xif-meta <meta>) / (xif-sig "<name>" <arity> <stub>)
// Check whether a parsed XIF interface item tuple has head tag `kind` (`xif-meta` or `xif-sig`).
func xaXifItemKindP(it any, kind any) any {
	return (pairp(it) && symbolp(alHead(it)) && alEqual(stringDowncase(alStr(alHead(it))), kind))
}

// Extract the list of raw `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` forms from XIF interface items (the
// linker's `__xa_data_base` tag pins are left to `xa-xif-pick-dbase-pins`, Wave-T14 templates to `xa-tgx-pick-items`,
// and W13-C `abi-entry` records, which are no meta forms, to `xa-xif-abi-entry-stale-items`).
func xaXifPickItemMetas(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaXifPickItemMetas(
			alTail(items),
			func() any {
				if (alTruthy(xaXifItemKindP(it, "xif-meta")) &&
					(!alTruthy(xaXifDbasePinItemP(it))) &&
					(!(alTruthy(xaTgxMetaP(nth(1, it))))) &&
					(!alTruthy(xaXifAbiItemP(it)))) {
					return alCons(nth(1, it), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Check whether an interface item is a linker `(xif-meta (__xa_data_base ...))` ADT tag-base pin.
func xaXifDbasePinItemP(it any) any {
	m := nth(1, it)
	return (pairp(m) && symbolp(alHead(m)) && alEqual(stringDowncase(alStr(alHead(m))), "__xa_data_base"))
}

// Extract the `(__xa_data_base "name" base)` pins the linker computed so this unit's own `data` declarations take the
// same tag bases as in a whole-program build of the manifest.
func xaXifPickDbasePins(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		return xaXifPickDbasePins(
			alTail(items),
			func() any { if (alTruthy(xaXifItemKindP(it, "xif-meta")) && alTruthy(xaXifDbasePinItemP(it))) { return alCons(nth(1, it), acc) }; return acc }(),
		)
	}
}

// Record an external function's unique-parameter bitmask under `?xu <name>` in the module's globals map.
func xaXifRecordXu(name any, pu any, mod any) any {
	umask := xaXaoPuMask(pu, 0, 0)
	if (umask > 0) {
		k := alCat(" ?xu ", stringDowncase(name))
		nglobs := xaSbPut(k, umask, xaCmodXcmglobs(mod))
		return xaCmodUpd(mod, _globs, nglobs)
	} else {
		return mod
	}
}

// Check whether any raw type expression in worklist `stk` uses a parameterized container or generic type.
// A Wave-T9B length-indexed vector (`(f64-vec 16)` .. `(u8-vec 16)`, and their `!`-unique spellings) counts:
// its fixed length is part of the signature a sibling unit must see, so the raw form has to be recorded.
// `(vec T N)` needs no entry of its own, as `vec` is already a parameterized head. A Wave-T18 `&` borrow type counts
// too, so an importer learns the borrow slot from the raw signature.
func xaXifRawHasParamP(stk any, stypes any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if alTruthy(xaBorTypeP(x)) {
			return true
		} else if (pairp(x) && symbolp(alHead(x)) && pairp(alTail(x))) {
			hs := stringDowncase(alStr(alHead(x)))
			if (alEqual(hs, "vec") ||
				alEqual(hs, "!vec") ||
				alEqual(hs, "list") ||
				alEqual(hs, "pvec") ||
				alEqual(hs, "map") ||
				alEqual(hs, "!map") ||
				alEqual(hs, "pair") ||
				alEqual(hs, "slice") ||
				alEqual(hs, "fn") ||
				alEqual(hs, "?") ||
				alEqual(hs, "tuple") ||
				alEqual(hs, "future") ||
				alEqual(hs, "values")) {
				return true
			} else if alTruthy(xaXifLenvecHeadP(hs)) {
				return true
			} else if alEqual(hs, "struct") {
				return xaXifRawHasParamP(rem, stypes)
			} else {
				tm := func() any { if (stypes == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", hs), stypes) }()
				if ((!(tm == nil)) && (nth(0, tm) > 0)) {
					return true
				} else {
					return xaXifRawHasParamP(xaRevPrepend(alTail(x), rem), stypes)
				}
			}
		} else if pairp(x) {
			return xaXifRawHasParamP(alCons(alHead(x), alCons(alTail(x), rem)), stypes)
		} else {
			return xaXifRawHasParamP(rem, stypes)
		}
	}
}

// Record a cross-module function's raw parameterized signature under ` ?gfn:<fname>` and optional ` ?gfntp:<fname>` (enabling ` ?has_gen` when needed).
func xaXifRecordGfn(fname any, rawptypes any, rawret any, hasret any, fntps any, needGen any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st0 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	st1 := func() any {
		if ((alTruthy(needGen) || (!(fntps == nil))) &&
			((st0 == nil) || (xaSbGet(" ?has_gen", st0) == nil))) {
			return xaSbPut(" ?has_gen", true, st0)
		} else {
			return st0
		}
	}()
	if ((st1 == nil) || (xaSbGet(" ?has_gen", st1) == nil)) {
		return mod
	} else {
		st2 := xaSbPut(
			alCat(" ?gfn:", fname),
			alCons(rawptypes, func() any { if alTruthy(hasret) { return rawret }; return nil }()),
			st1,
		)
		st3 := func() any { if (fntps == nil) { return st2 }; return xaSbPut(alCat(" ?gfntp:", fname), fntps, st2) }()
		return xaCmodSetTyptbl(mod, []any{ft, st3})
	}
}

// Check whether a raw type expression in a sibling XIF stub references only types known to `stypes` or `fntpset`
// (strictly: an unknown bare name is not assumed to be a struct).
func xaXifTypeKnownP(rawt any, stypes any, fntpset any) any {
	return xaIsTypeExprLoop([]any{alCons(rawt, nil)}, stypes, true, fntpset, true, true)
}

// Fails closed when a sibling XIF stub type is unknown to this unit (its own and every pulled sibling's
// struct/data/alias metas are in `stypes` by now), instead of silently erasing it to `any` or misreading
// an alias name as a struct.
func xaXifChkKnownType(rawt any, stypes any, fntpset any, name any) any {
	if alTruthy(xaXifTypeKnownP(rawt, stypes, fntpset)) {
		return true
	} else {
		panic(alCat("Link error: interface of ", alCat(name, alCat(" references unknown type ", xaStdFormatSexp(rawt)))))
	}
}

// Checks every typed parameter of a sibling XIF stub with `xa-xif-chk-known-type`; a string-spelled type
// (`(v "!vec")`) is kept only for the uniqueness mask and drops to an untyped parameter, as before.
func xaXifSanitizeParams(ps any, stypes any, fntpset any, name any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		if ((pairp(p) && pairp(alTail(p))) == nil) {
			return xaXifSanitizeParams(alTail(ps), stypes, fntpset, name, alCons(p, acc))
		} else if stringp(nth(1, p)) {
			return xaXifSanitizeParams(alTail(ps), stypes, fntpset, name, alCons(alHead(p), acc))
		} else {
			_ok := xaXifChkKnownType(nth(1, p), stypes, fntpset, name)
			return xaXifSanitizeParams(alTail(ps), stypes, fntpset, name, alCons(p, acc))
		}
	}
}

// Register a sibling module's `xif-sig` stub (expanding any seeded `__xa_type_meta` aliases first) into the current module.
func xaXifApplySigIf(name any, stub0 any, ifm any, mod any) any {
	stub := func() any {
		if (ifm == nil) {
			return stub0
		} else {
			ex := xaExpandTypeAliasesIf([]any{stub0}, ifm)
			if pairp(ex) {
				return alHead(ex)
			} else {
				return stub0
			}
		}
	}()
	tt0 := xaCmodTyptbl(mod)
	stypes := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	hdr := func() any { if pairp(alTail(stub)) { return nth(1, stub) }; return nil }()
	isgenfn := pairp(hdr)
	hinfo := func() any { if alTruthy(isgenfn) { return xaParseFnHdr(hdr, "Function error") }; return nil }()
	fntps := func() any { if alTruthy(isgenfn) { return nth(2, hinfo) }; return nil }()
	fneff := func() any { if alTruthy(isgenfn) { return nth(3, hinfo) }; return nil }()
	fntpset := func() any { if (fntps == nil) { return nil }; return xaStrListToAvl(fntps, nil) }()
	effset := func() any { if (fneff == nil) { return nil }; return xaStrListToAvl(fneff, nil) }()
	rawparams := nth(2, stub)
	pu0 := xaParseParamUniques(rawparams, nil, nil)
	pu := alCons(xaBorCap60(alHead(pu0), 0, nil), alTail(pu0))
	params := xaXifSanitizeParams(rawparams, stypes, fntpset, name, nil)
	pr := xaParseTypedParamsTp(params, stypes, fntpset, nil, nil, nil, nil, nil)
	sig := xaSplitDefunSig(alTail(alTail(alTail(stub))))
	rawret0 := func() any { if alTruthy(alHead(sig)) { return func() any { if alTruthy(xaXifLenvecRetP(nth(1, sig))) { return nth(1, sig) }; return alHead(xaSplitRetRefinementTp(nth(1, sig), stypes, true, fntpset)) }() }; return nil }()
	retOk := alAnd(
		alHead(sig),
		func() any {
			return alAnd(
				(!stringp(rawret0)),
				func() any {
					return xaXifChkKnownType(rawret0, stypes, fntpset, name)
				},
			)
		},
	)
	rawret := func() any { if alTruthy(retOk) { return rawret0 }; return nil }()
	rtype := func() any { if alTruthy(retOk) { return xaNormTypeValIn(rawret, stypes, true, fntpset, true) }; return 0 }()
	runiq := func() any { if (alTruthy(alHead(sig)) && alTruthy(xaTypeIsUniqueP(rawret0))) { return xaTypeUniqueBase(rawret0) }; return nil }()
	sname := func() any {
		if alTruthy(isgenfn) {
			return alStr(alHead(hdr))
		} else if symbolp(hdr) {
			return alStr(hdr)
		} else {
			return name
		}
	}()
	rawptypes := nth(4, pr)
	_effok := xaValidateFnTypeEffs(
		func() any { if alTruthy(retOk) { return alCons(rawret, rawptypes) }; return rawptypes }(),
		effset,
	)
	cres := func() any { if alTruthy(nth(2, sig)) { return xaParseFnCapSpecIn(nth(3, sig), effset) }; return nil }()
	fneffdecl := func() any { if (cres == nil) { return nil }; return nth(1, cres) }()
	needGen := alOr(
		isgenfn,
		func() any {
			return alOr(
				(!(fneff == nil)),
				func() any {
					return alOr(
						(!(fneffdecl == nil)),
						func() any {
							return xaXifRawHasParamP(
								func() any { if alTruthy(retOk) { return alCons(rawret, rawptypes) }; return rawptypes }(),
								stypes,
							)
						},
					)
				},
			)
		},
	)
	mod1 := xaBorRecordXb(
		name,
		alHead(pu),
		xaXifRecordXu(
			name,
			alHead(pu),
			xaScanRecordFnmeta(sname, alCons(alTail(pu), alHead(pu)), runiq, nil, mod),
		),
	)
	mod2 := xaXifPutExtft(name, nth(1, pr), rtype, nth(2, pr), mod1)
	mod3 := func() any { if alEqual(sname, name) { return mod2 }; return xaXifPutExtft(sname, nth(1, pr), rtype, nth(2, pr), mod2) }()
	mod4 := xaXifRecordGfn(name, rawptypes, rawret, retOk, fntps, needGen, mod3)
	mod5 := func() any { if alEqual(sname, name) { return mod4 }; return xaXifRecordGfn(sname, rawptypes, rawret, retOk, fntps, needGen, mod4) }()
	mod6 := xaScanRecordFneff(name, fneff, fneffdecl, mod5)
	ridx := xaRestMarkerIdx(rawparams, 0)
	mod6b := xaXifRecordXnull(name, sname, rawparams, nth(4, sig), mod6)
	mod7 := func() any { if (ridx < 0) { return mod6b }; return xaXifRecordRest(name, ridx, mod6b) }()
	if alEqual(sname, name) {
		return mod7
	} else {
		mod8 := xaScanRecordFneff(sname, fneff, fneffdecl, mod7)
		if (ridx < 0) {
			return mod8
		} else {
			return xaXifRecordRest(sname, ridx, mod8)
		}
	}
}

// Records a sibling's generated nullary constructor, proven by its stub's tag-only body (`xa-xif-null-body`), under
// `" ?xnull:<name>"` = tag, which `xa-trdyn-null-ok-p` reads for a `(C)` call no local definition answers.
func xaXifRecordXnull(name any, sname any, rawparams any, body any, mod any) any {
	if ((rawparams == nil) &&
		pairp(body) &&
		(alTail(body) == nil) &&
		alTruthy(xaXifNullLitP(alHead(body)))) {
		tt := xaCmodTyptbl(mod)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		k := nth(1, alHead(body))
		st1 := xaSbPut(alCat(" ?xnull:", stringDowncase(name)), k, st)
		return xaCmodSetTyptbl(mod, []any{ft, xaSbPut(alCat(" ?xnull:", stringDowncase(sname)), k, st1)})
	} else {
		return mod
	}
}

// Record an imported sibling's `&rest` arity under `" ?rest:<name>"` and queue the name in `" ?rest_ext"`,
// the list `xa-rstl-lower-cmod` reads so a cross-unit variadic call packs exactly like a same-file one.
func xaXifRecordRest(name any, ridx any, mod any) any {
	tt := xaCmodTyptbl(mod)
	ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	st1 := xaSbPut(alCat(" ?rest:", name), ridx, st)
	return xaCmodSetTyptbl(
		mod,
		[]any{ft, xaSbPut(" ?rest_ext", alCons(name, xaSbGetVal(" ?rest_ext", st1)), st1)},
	)
}

// Append an external function's `(ptypes . rtype)` signature to the `?extft` entry of the module's type table.
func xaXifPutExtft(name any, ptypes any, rtype any, hastyp any, mod any) any {
	if (alTruthy(hastyp) || (!(alEqual(rtype, 0)))) {
		tt := xaCmodTyptbl(mod)
		ft := func() any { if (tt == nil) { return nil }; return alHead(tt) }()
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		old := func() any {
			h := xaSbGet(" ?extft", st)
			if (h == nil) {
				return nil
			} else {
				return alTail(h)
			}
		}()
		return xaCmodSetTyptbl(
			mod,
			[]any{ft, xaSbPut(" ?extft", alCons(alCons(name, alCons(ptypes, rtype)), old), st)},
		)
	} else {
		return mod
	}
}

// Tail-recursive worker applying all `xif-sig` items with seeded sibling `ifm` type-alias metadata, and marking every
// `xif-ustd` name (a sibling's user definition of a stdlib function) ` ?user_std:` like a same-unit override (U4).
func xaXifApplySigsLoop(items any, ifm any, mod any) any {
	if (items == nil) {
		return mod
	} else {
		it := alHead(items)
		if alTruthy(xaXifItemKindP(it, "xif-sig")) {
			fx_2 := xaTrdynStubFix(nth(3, it), ifm, mod)
			return xaXifApplySigsLoop(
				alTail(items),
				ifm,
				xaXifApplySigIf(nth(1, it), alHead(fx_2), ifm, alTail(fx_2)),
			)
		} else if alTruthy(xaXifItemKindP(it, "xif-ustd")) {
			return xaXifApplySigsLoop(alTail(items), ifm, xaScanPreMarkUserStd(nth(1, it), mod))
		} else {
			return xaXifApplySigsLoop(alTail(items), ifm, mod)
		}
	}
}

// Raw parameter and return type expressions of an (alias-expanded) `xif-sig` stub, skipping string-spelled types.
func xaXifStubRawTypes(stub any) any {
	ps := func() any { if pairp(alTail(alTail(stub))) { return nth(2, stub) }; return nil }()
	sig := xaSplitDefunSig(func() any { if pairp(alTail(alTail(stub))) { return alTail(alTail(alTail(stub))) }; return nil }())
	pts := xaXifParamRawTypes(ps, nil)
	if (alTruthy(alHead(sig)) && (!(stringp(nth(1, sig))))) {
		return alCons(nth(1, sig), pts)
	} else {
		return pts
	}
}

// Collects the declared raw types of a stub parameter list (non-string annotations only).
func xaXifParamRawTypes(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else if (pairp(alHead(ps)) && pairp(alTail(alHead(ps))) && (!(stringp(nth(1, alHead(ps)))))) {
		return xaXifParamRawTypes(alTail(ps), alCons(nth(1, alHead(ps)), acc))
	} else {
		return xaXifParamRawTypes(alTail(ps), acc)
	}
}

// Tests whether any sibling `xif-sig` stub is generic or uses a parameterized type known from the sibling metas, i.e.
// whether applying the stubs will turn on Wave-2 (`" ?has_gen"`).
func xaXifSigsNeedGenP(items any, ifm any, stypes any) any {
	if (items == nil) {
		return nil
	} else {
		it := alHead(items)
		if alTruthy(xaXifItemKindP(it, "xif-sig")) {
			stub0 := nth(3, it)
			stub := func() any {
				if (ifm == nil) {
					return stub0
				} else {
					ex := xaExpandTypeAliasesIf([]any{stub0}, ifm)
					if pairp(ex) {
						return alHead(ex)
					} else {
						return stub0
					}
				}
			}()
			hdr := func() any { if pairp(alTail(stub)) { return nth(1, stub) }; return nil }()
			if (pairp(hdr) || alTruthy(xaXifRawHasParamP(xaXifStubRawTypes(stub), stypes))) {
				return true
			} else {
				return xaXifSigsNeedGenP(alTail(items), ifm, stypes)
			}
		} else {
			return xaXifSigsNeedGenP(alTail(items), ifm, stypes)
		}
	}
}

// Stubs are applied after the unit's own scan, but a generic/parameterized sibling stub must turn on `" ?has_gen"`
// BEFORE it, so own functions record their raw `" ?gfn:"` signatures (and explicit `-> any` stays `any`).
func xaXifPreMarkGen(items any, ifm any, mod any) any {
	tt := xaCmodTyptbl(mod)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((!(st == nil)) && alTruthy(xaSbHasP(" ?has_gen", st))) {
		return mod
	} else if alTruthy(xaXifSigsNeedGenP(items, ifm, st)) {
		return xaScanPreMarkGen(mod)
	} else {
		return mod
	}
}

// Expand built-in macros (`struct`/`data`/type aliases) against sibling metas and the linker's ADT tag-base pins,
// localize module-private generated struct/data helpers, enforce reserved stdlib names on expanded defs (unless
// compiling `std_`), resolve caller and sibling aliases for Wave-2 pre-marking, and scan.
func xaXifScanUnit(forms any, objid any, items any, ifm any, privmap any, mod any) any {
	_pchk := xaCheckPureSyntax(forms)
	_nchk := xaModChkNestedModimp(forms)
	mforms := func() any { if alTruthy(xaModHasFormsP(forms)) { return xaExpandModulesIf(forms, ifm) }; return forms }()
	xr := xaExpandMacrosSeededX(
		mforms,
		xaAppendFast(ifm, xaXifPickDbasePins(items, nil)),
		xaTgxPickItems(items, nil),
		privmap,
		true,
		items,
	)
	linked := alTail(xr)
	xforms := xaTgxGlobalize(
		xaModLocalizePrivDefs(alHead(xr), privmap, nil),
		xaTgxUnion(nth(1, linked), nil),
		nil,
	)
	_rsv := func() any { if alEqual(objid, "std_") { return true }; return xaXaoChkReservedDefs(xforms) }()
	aliasMetas := xaAppendFast(ifm, xaTaOwnMetas(mforms, ifm))
	items_2 := xaNteRwItems(items, ifm)
	__th_1 := mod
	__th_2 := xaScanPreMetas(ifm, __th_1)
	__th_3 := xaXifPreMarkGen(items_2, aliasMetas, __th_2)
	__th_4 := xaScanPreMetas(xforms, __th_3)
	__th_5 := xaScanTopRaw(xforms, __th_4)
	__th_6 := xaXifApplySigsLoop(items_2, aliasMetas, __th_5)
	return xaTgxMarkMod(linked, __th_6)
}

// Check whether an ASCII byte is horizontal whitespace (space, tab, or CR) for manifest parsing.
func xaUxdWsP(ch int64) bool {
	return (alEqual(ch, 32) || alEqual(ch, 9) || alEqual(ch, 13))
}

// Advance an index past leading horizontal whitespace in a daemon manifest line.
func xaUxdSkipWsL(s string, i int64, end int64) int64 {
	if (i >= end) {
		return i
	} else if alTruthy(xaUxdWsP(alAt(s, i))) {
		return xaUxdSkipWsL(s, (i + 1), end)
	} else {
		return i
	}
}

// Trim trailing horizontal whitespace from a daemon manifest line.
func xaUxdTrimWsR(s string, l0 int64, i int64) int64 {
	if (i <= l0) {
		return i
	} else if alTruthy(xaUxdWsP(alAt(s, (i - 1)))) {
		return xaUxdTrimWsR(s, l0, (i - 1))
	} else {
		return i
	}
}

// Join a base directory and relative file path for daemon manifest resolution.
func xaUxdJoinPath(dir string, rel string) string {
	if alEqual(dir, ".") {
		return rel
	} else if alEqual(dir, "/") {
		return alCat("/", rel)
	} else {
		return alCat(dir, alCat("/", rel))
	}
}

// Check via `sys-stat` whether a path exists and is a regular file (rejects directories, FIFOs, sockets, and devices).
// !caps: !fs-ro
func xaUxdRegfileP(p any) any {
	st := sysStat(p)
	return (pairp(st) && ((nth(2, st) & 61440) == 32768))
}

// Parse a newline-delimited manifest file (ignoring comments/blanks) and parse all referenced `.aln` source files.
// !caps: !fs-ro
func xaUxdManLoop(text any, pos any, n any, mdir any, acc any) any {
	if (pos >= n) {
		return alCons(true, reverse(acc))
	} else {
		nl := stringFind(text, "\n", pos)
		rawEnd := func() any { if (nl < 0) { return n }; return nl }()
		nxt := func() any { if (nl < 0) { return n }; return (nl + 1) }()
		l0 := xaUxdSkipWsL(text, pos, rawEnd)
		l1 := xaUxdTrimWsR(text, l0, rawEnd)
		if ((l0 >= l1) || alEqual(alAt(text, l0), 35)) {
			return xaUxdManLoop(text, nxt, n, mdir, acc)
		} else {
			entry := alSub(text, l0, l1)
			fpath := func() any { if alEqual(alAt(entry, 0), 47) { return entry }; return xaUxdJoinPath(mdir, entry) }()
			if (xaUxdRegfileP(fpath) == nil) {
				return alCons(nil, alCat("manifest entry not found: ", entry))
			} else {
				pforms := xaStdParseLisp(readFile(fpath))
				return xaUxdManLoop(text, nxt, n, mdir, xaRevPrepend(pforms, acc))
			}
		}
	}
}

// Load and parse all source files listed in a compiler-daemon manifest file.
// !caps: !fs-ro
func xaUxdReadManifest(mpath any, cwd any) any {
	if (xaUxdRegfileP(mpath) == nil) {
		return alCons(nil, alCat("manifest file not found: ", mpath))
	} else {
		text := readFile(mpath)
		return xaUxdManLoop(text, 0, alLen(text), cwd, nil)
	}
}

// Replace CR/LF bytes with spaces so daemon protocol replies remain single-line framed.
func xaUxdOneLineLoop(s string, i int64, n int64, acc XaCompStrList) string {
	if (i >= n) {
		return xaJoinRev(acc)
	} else {
		c := alAt(s, i)
		p := func() any { if (alEqual(c, 10) || alEqual(c, 13)) { return " " }; return alSub(s, i, (i + 1)) }()
		return xaUxdOneLineLoop(s, (i + 1), n, alCons(p, acc))
	}
}

// Sanitize an arbitrary message string into a single-line daemon response.
func xaUxdOneLine(s string) string {
	return xaUxdOneLineLoop(s, 0, alLen(s), nil)
}

// Write a bounded-timeout reply to a client Unix socket fd and close it.
// !caps: !net
func xaUxdReplyClose(cfd any, msg any) any {
	_ = unixWriteBounded(cfd, msg, 2000)
	return unixClose(cfd)
}

// Verify a single capability token requested for daemon eval is empty or `none`.
func xaUxdEvalCapSafeP(c string) bool {
	return (alEqual(c, "") || alEqual(c, "none"))
}

// Verify every comma-separated capability token in a daemon eval request is safe (`none`).
func xaUxdEvalCapsListOkP(xs XaCompStrList) bool {
	if (xs == nil) {
		return true
	} else if alTruthy(xaUxdEvalCapSafeP(alHead(xs))) {
		return xaUxdEvalCapsListOkP(alTail(xs))
	} else {
		return nil
	}
}

// Reject any daemon `(eval ...)` request asking for capabilities beyond `none`.
func xaUxdEvalCapsOkP(caps any) any {
	if (caps == nil) {
		return true
	} else if stringp(caps) {
		if (alEqual(caps, "") || alEqual(caps, "none")) {
			return true
		} else {
			return xaUxdEvalCapsListOkP(xaSplitComma(caps))
		}
	} else {
		return nil
	}
}

// Check that a daemon compile request path is a non-empty absolute path starting with `/`.
func xaUxdAbsolutePathP(path any) any {
	return (stringp(path) && (alLen(path) > 0) && alEqual(alAt(path, 0), 47))
}

// Validate a 13- or 14-element `compile-v2` daemon request (compiler binary fingerprint and absolute paths) and
// read/parse its source or manifest.
// !caps: !fs
func xaUxdReadCompileReq(req any, fingerprint any) any {
	rlen := xaListLen(req)
	if (((!(alEqual(rlen, 13))) && (!(alEqual(rlen, 14)))) || (!(alEqual(nth(11, req), fingerprint)))) {
		return alCons(nil, "bad compile request or compiler identity mismatch")
	} else {
		srcPath := nth(1, req)
		outPath := nth(2, req)
		isMan := nth(9, req)
		if ((xaUxdAbsolutePathP(srcPath) == nil) ||
			(xaUxdAbsolutePathP(outPath) == nil) ||
			(xaUxdAbsolutePathP(nth(12, req)) == nil)) {
			return alCons(nil, "bad compile paths")
		} else if alTruthy(func() any {
			st := sysLstat(outPath)
			return (pairp(st) && (!((nth(2, st) & 61440) == 32768)))
		}()) {
			return alCons(nil, "refusing symlink or non-regular output path")
		} else if alTruthy(isMan) {
			return xaUxdReadManifest(srcPath, nth(12, req))
		} else if (xaUxdRegfileP(srcPath) == nil) {
			return alCons(nil, "file not found")
		} else {
			return alCons(true, xaStdParseLisp(readFile(srcPath)))
		}
	}
}

// Compile the `(forms . privmap)` of `xa-expand-user-macros-try` for a daemon `compile-v2` request through the AIR
// x86-64 pipeline (request caps, shake, -O2, contracts, trace, and `--no-typecheck`/`--strict-types`, as the cold
// `alien` build) and write the ELF.
// !caps: (!jit !try !fs)
func xaUxdHandleCompileAir(fpm any, req any) any {
	caps := nth(3, req)
	traceFn := nth(8, req)
	tfn := func() any { if (stringp(traceFn) && (alLen(traceFn) > 0)) { return traceFn }; return nil }()
	tcRaw := xaNthSafe(13, req)
	tcMode := func() any {
		if alEq(tcRaw, alSym("strict")) {
			return alSym("strict")
		} else if (!(tcRaw == nil)) {
			return true
		} else {
			return nil
		}
	}()
	cmod := xaAirPrepCmodTc(
		alHead(fpm),
		func() any { if (caps == nil) { return "all" }; return caps }(),
		nth(4, req),
		nth(10, req),
		nth(5, req),
		nth(6, req),
		nth(7, req),
		tfn,
		true,
		tcMode,
		func() any { if (alTail(fpm) == nil) { return true }; return alTail(fpm) }(),
	)
	packed := xaCompileAirM4bCmodElf(cmod, nth(10, req))
	_ = xaWriteElfRaw(nth(2, req), packed)
	return alCat("OK ", alCat(alStr(alHead(packed)), "\n"))
}

// Error payload of a failed `xa-try` (or an error message) as text.
func xaUxdErrText(v any) any {
	if stringp(v) {
		return v
	} else {
		return formatSexp(v)
	}
}

// Single-line `ERR <msg>` daemon reply for an error payload.
func xaUxdErrLine(v any) any {
	return alCat("ERR ", alCat(xaUxdOneLine(xaUxdErrText(v)), "\n"))
}

// Compile a prepared request inside `xa-try` and return its `OK <bytes>` / `ERR <msg>` reply line.
// !caps: (!jit !try !fs)
func xaUxdCompileAirReply(req any, fpm any) any {
	res := xaTry(
		func() any {
			return xaUxdHandleCompileAir(fpm, req)
		},
	)
	if alEqual(alAt(res, 0), alSym("ok")) {
		return alAt(res, 1)
	} else {
		return xaUxdErrLine(alAt(res, 1))
	}
}

// Parse and clamp a 7- or 8-element daemon `(eval ...)` request (checking capability safety, mem/step caps, and optional typecheck mode `nil`/`t`/`strict`).
func xaUxdEvalParse(req any) any {
	rlen := xaListLen(req)
	if ((!(alEqual(rlen, 7))) && (!(alEqual(rlen, 8)))) {
		return alCons(nil, "bad eval request")
	} else {
		formsRaw := nth(1, req)
		fnName := nth(2, req)
		argsRaw := nth(3, req)
		caps := nth(4, req)
		mbRaw := nth(5, req)
		msRaw := nth(6, req)
		tcRaw := xaNthSafe(7, req)
		tcMode := func() any {
			if alEq(tcRaw, alSym("strict")) {
				return alSym("strict")
			} else if (!(tcRaw == nil)) {
				return true
			} else {
				return nil
			}
		}()
		if (stringp(fnName) == nil) {
			return alCons(nil, "bad eval fn name")
		} else if (xaUxdEvalCapsOkP(caps) == nil) {
			return alCons(nil, "eval daemon forbids requested capability")
		} else {
			maxBytes := func() any { if (numberp(mbRaw) && (mbRaw > 0)) { return func() any { if (mbRaw > 67108864) { return 67108864 }; return mbRaw }() }; return 1048576 }()
			maxSteps := func() any { if (numberp(msRaw) && (msRaw > 0)) { return func() any { if (msRaw > 10000000) { return 10000000 }; return msRaw }() }; return 1000000 }()
			forms := func() any { if stringp(formsRaw) { return xaStdParseLisp(formsRaw) }; return formsRaw }()
			args := func() any {
				if stringp(argsRaw) {
					if (alEqual(argsRaw, "") || alEqual(argsRaw, "()")) {
						return nil
					} else {
						ap := xaStdParseLisp(argsRaw)
						if (ap == nil) {
							return nil
						} else {
							return alHead(ap)
						}
					}
				} else {
					return argsRaw
				}
			}()
			return alCons(true, []any{
				forms,
				fnName,
				args,
				func() any { if (caps == nil) { return "none" }; return caps }(),
				maxBytes,
				maxSteps,
				tcMode,
			})
		}
	}
}

// Worker-side evaluator running a single parsed `(eval ...)` request inside `xa-jit-sandbox` and formatting `OK`/`ERR`.
// !caps: !jit
func xaUxdRunEval(line any) any {
	parsed := xaStdParseLisp(line)
	if ((pairp(alHead(parsed)) == nil) ||
		alTruthy(alTail(parsed)) ||
		(!(alEq(alHead(alHead(parsed)), alSym("eval"))))) {
		return "ERR bad eval request"
	} else {
		p := xaUxdEvalParse(alHead(parsed))
		if (alHead(p) == nil) {
			return alCat("ERR ", alTail(p))
		} else {
			spec := alTail(p)
			res := xaJitSandbox(nth(0, spec), nth(1, spec), nth(2, spec), nth(3, spec), nth(4, spec), nth(5, spec))
			if alEqual(alAt(res, 0), alSym("ok")) {
				return alCat("OK ", xaUxdOneLine(formatSexp(alAt(res, 1))))
			} else {
				value := alAt(res, 1)
				return alCat("ERR ", xaUxdOneLine(func() any { if stringp(value) { return value }; return formatSexp(value) }()))
			}
		}
	}
}

// Entry point invoked in an isolated `prlimit`/`timeout` subprocess (`--call xa-uxd-eval-worker`) to run one eval line from stdin.
// !caps: (!io !jit)
func xaUxdEvalWorker() any {
	return xaUxdRunEval(readLine())
}

// Inspect a raw daemon `(eval ...)` wire line via pure `xa-std-parse-lisp-try` to decode its optional 8th element (`nil`, `t`, or `strict`).
func xaUxdEvalTcMode(line string) any {
	pres := xaStdParseLispTry(line)
	if (!(alEq(alAt(pres, 0), alSym("ok")))) {
		return nil
	} else {
		parsed := alAt(pres, 1)
		if (pairp(alHead(parsed)) &&
			(alTail(parsed) == nil) &&
			alEq(alHead(alHead(parsed)), alSym("eval"))) {
			v := xaNthSafe(7, alHead(parsed))
			if alEq(v, alSym("strict")) {
				return alSym("strict")
			} else if (!(v == nil)) {
				return true
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Spawn a CPU/AS/time-bounded child compiler subprocess to execute a daemon `(eval ...)` request safely.
// !caps: (!exec !net)
func xaUxdHandleEval(cfd any, line string) any {
	tcm := xaUxdEvalTcMode(line)
	cmd := func() any {
		if alEq(tcm, alSym("strict")) {
			return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --strict-types --call xa-uxd-eval-worker"
		} else if (!(tcm == nil)) {
			return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --no-typecheck --call xa-uxd-eval-worker"
		} else {
			return "exec /usr/bin/timeout --kill-after=1s 5s /usr/bin/prlimit --cpu=3:3 --as=536870912:536870912 --core=0:0 -- \"/proc/$PPID/exe\" --raw --call xa-uxd-eval-worker"
		}
	}()
	res := sysExec([]any{"/bin/sh", "-c", cmd}, alCat(line, "\n"))
	out := alHead(alTail(res))
	if (alEqual(alHead(res), 0) && (alLen(out) > 0) && (alLen(out) <= 262144)) {
		return xaUxdReplyClose(cfd, alCat(xaUxdOneLine(out), "\n"))
	} else {
		return xaUxdReplyClose(cfd, "ERR eval worker failed or exceeded a resource limit\n")
	}
}

// Parse one `(compile-v2 ...)` wire line (pure `xa-std-parse-lisp-try`), validate it under `xa-try`, read its sources
// and expand user macros: `(t req forms . privmap)` or `(nil . err-msg)`.
// !caps: (!try !fs !jit)
func xaUxdPrepCompile(line string, fingerprint any) any {
	pres := xaStdParseLispTry(line)
	if (!(alEq(alAt(pres, 0), alSym("ok")))) {
		return alCons(nil, "parse error")
	} else {
		parsed := alAt(pres, 1)
		if (!(pairp(alHead(parsed)) &&
			(alTail(parsed) == nil) &&
			alEq(alHead(alHead(parsed)), alSym("compile-v2")))) {
			return alCons(nil, "bad compile request")
		} else {
			req := alHead(parsed)
			rres := xaTry(
				func() any {
					return xaUxdReadCompileReq(req, fingerprint)
				},
			)
			if (!(alEqual(alAt(rres, 0), alSym("ok")))) {
				return alCons(nil, xaUxdErrText(alAt(rres, 1)))
			} else if (alHead(alAt(rres, 1)) == nil) {
				return alCons(nil, alTail(alAt(rres, 1)))
			} else {
				ures := xaExpandUserMacrosTry(alTail(alAt(rres, 1)))
				if (alHead(ures) == nil) {
					return ures
				} else {
					return alCons(true, alCons(req, alTail(ures)))
				}
			}
		}
	}
}

// Handle the control commands of one request line (`(ping)`, `(identity)`, `(eval ...)`, oversized and unknown
// requests reply and return t; `(quit)` replies and returns nil); a `(compile-v2 ...)` line returns 'compile.
// !caps: (!exec !net)
func xaUxdDispatchControl(cfd any, line any, fingerprint any) any {
	if alEqual(line, "(ping)") {
		_ = xaUxdReplyClose(cfd, "PONG\n")
		return true
	} else if alEqual(line, "(identity)") {
		_ = xaUxdReplyClose(cfd, alCat("PONG ", alCat(fingerprint, "\n")))
		return true
	} else if alEqual(line, "(quit)") {
		_ = xaUxdReplyClose(cfd, "BYE\n")
		return nil
	} else if (alLen(line) > 65535) {
		_ = xaUxdReplyClose(cfd, "ERR daemon request too large\n")
		return true
	} else if alTruthy(stringEqAt(line, 0, "(eval ")) {
		_ = xaUxdHandleEval(cfd, line)
		return true
	} else if alTruthy(stringEqAt(line, 0, "(compile-v2 ")) {
		return alSym("compile")
	} else {
		_ = xaUxdReplyClose(cfd, "ERR unknown command\n")
		return true
	}
}

// Route one daemon request: control and eval commands plus compiles; returns nil after `(quit)`.
// !caps: (!exec !net !try !fs !jit)
func xaUxdDispatchAir(cfd any, line any, fingerprint any) any {
	ctl := xaUxdDispatchControl(cfd, line, fingerprint)
	if (!(alEq(ctl, alSym("compile")))) {
		return ctl
	} else {
		pr := xaUxdPrepCompile(line, fingerprint)
		_ = xaUxdReplyClose(
			cfd,
			func() any { if alTruthy(alHead(pr)) { return xaUxdCompileAirReply(alHead(alTail(pr)), alTail(alTail(pr))) }; return xaUxdErrLine(alTail(pr)) }(),
		)
		return true
	}
}

// Close the daemon's listening socket and unlink its path (after `(quit)` or an accept failure), returning 0.
// !caps: (!net !fs)
func xaUxdShutdown(lfd any, sockPath any) any {
	_ = unixClose(lfd)
	_2 := sysUnlink(sockPath)
	return 0
}

// Accept loop of the warm compile daemon: serve one bounded request line per connection until `(quit)`.
// !caps: (!exec !net !try !fs !jit)
func xaUxdLoopAir(lfd any, sockPath any, fingerprint any) any {
	cfd := unixAccept(lfd)
	if (cfd == nil) {
		return xaUxdShutdown(lfd, sockPath)
	} else {
		line := unixReadLineBounded(cfd, 65535, 2000)
		if ((line == nil) || alEqual(alLen(line), 0)) {
			_ = unixClose(cfd)
			return xaUxdLoopAir(lfd, sockPath, fingerprint)
		} else if alTruthy(xaUxdDispatchAir(cfd, line, fingerprint)) {
			return xaUxdLoopAir(lfd, sockPath, fingerprint)
		} else {
			return xaUxdShutdown(lfd, sockPath)
		}
	}
}

// Fingerprint this daemon's own executable (`stat` of `/proc/$PPID/exe` from a child shell) as `dev:ino:size:mtime`.
// !caps: !exec
func xaUxdSelfFingerprint() any {
	identity := sysExec(
		[]any{"/bin/sh", "-c", "exec /usr/bin/stat -Lc '%d:%i:%s:%Y' -- \"/proc/$PPID/exe\""},
		"",
	)
	if (!(alEqual(alHead(identity), 0))) {
		panic("could not fingerprint running compiler")
	} else {
		fp := alHead(alTail(identity))
		return alSub(fp, 0, (alLen(fp) - 1))
	}
}

// Warm compiler daemon (`alien --daemon-start`): listens on `sock-path` and serves AIR x86-64 compiles, evals and
// control requests.
// !caps: (!exec !net !try !fs !jit)
func xaUnixDaemonServeAir(sockPath any) any {
	fingerprint := xaUxdSelfFingerprint()
	lfd := unixListen(sockPath)
	if (lfd == nil) {
		panic(alCat("unix-listen failed: ", sockPath))
	} else {
		return xaUxdLoopAir(lfd, sockPath, fingerprint)
	}
}

// Format a non-negative integer as a Lean 4 `Nat` literal (defaulting invalid values to `999` to fail closed).
func xaLeanNat(n any) any {
	if (numberp(n) && (n >= 0)) {
		return alStr(n)
	} else {
		return "999"
	}
}

// Format a signed integer as a Lean 4 `Int` literal (parenthesizing negatives; invalid values emit out-of-range sentinel).
func xaLeanInt(n any) any {
	if (numberp(n) == nil) {
		return "18446744073709551616"
	} else if (n < 0) {
		return xaCat3("(", alStr(n), ")")
	} else {
		return alStr(n)
	}
}

// Emit a `.invalidOp` Lean 4 `RawEncCheck` record so unrecognized/unresolved IR opcodes fail verification closed.
func xaLeanPushInvalid(op any, acc any) any {
	return alCons(alCat(".invalidOp ", xaLeanNat(op)), acc)
}

// Emit a `.branchRel` Lean 4 `RawEncCheck` with the resolved 32-bit PC-relative displacement.
func xaLeanPushBr(op any, lbl any, nextva any, tbl any, acc any) any {
	dst := xaSbGetVal(lbl, tbl)
	if (dst == nil) {
		return xaLeanPushInvalid(op, acc)
	} else {
		rel := (dst - nextva)
		return alCons(xaCat4(".branchRel ", xaLeanNat(op), " ", xaLeanInt(rel)), acc)
	}
}

// Emit a `.branchRel8` Lean 4 `RawEncCheck` with the resolved 8-bit short-branch displacement.
func xaLeanPushBr8(op any, lbl any, nextva any, tbl any, acc any) any {
	dst := xaSbGetVal(lbl, tbl)
	if (dst == nil) {
		return xaLeanPushInvalid(op, acc)
	} else {
		rel := (dst - nextva)
		return alCons(xaCat4(".branchRel8 ", xaLeanNat(op), " ", xaLeanInt(rel)), acc)
	}
}

// Emit a `.regReg` Lean 4 `RawEncCheck` recording opcode and register operand indices.
func xaLeanPushRegreg(op any, dst any, src any, acc any) any {
	return alCons(xaCat5(".regReg ", xaLeanNat(op), " ", xaLeanNat(dst), alCat(" ", xaLeanNat(src))), acc)
}

// Emit a `.regMem` Lean 4 `RawEncCheck` recording opcode, register, base register, and displacement.
func xaLeanPushRegmem(op any, reg any, base any, disp any, acc any) any {
	p1 := xaCat5(".regMem ", xaLeanNat(op), " ", xaLeanNat(reg), " ")
	return alCons(xaCat4(p1, xaLeanNat(base), " ", xaLeanInt(disp)), acc)
}

// Emit a `.memImm32` Lean 4 `RawEncCheck` for a `mov qword [base+disp], imm32` store (opcode 142 `mov-mi64`, e.g. the
// `-O2` GC slot-count stores and nil fills of `xa-gcd-rewrite`), recording base register, displacement, and immediate.
func xaLeanPushMemimm(op any, base any, disp any, imm any, acc any) any {
	p1 := xaCat5(".memImm32 ", xaLeanNat(op), " ", xaLeanNat(base), " ")
	return alCons(xaCat4(p1, xaLeanInt(disp), " ", xaLeanInt(imm)), acc)
}

// Emit a `.sibOp` Lean 4 `RawEncCheck` recording opcode, register, base, index, scale, and displacement.
func xaLeanPushSib(op any, reg any, base any, idx any, scale any, disp any, acc any) any {
	p1 := xaCat5(".sibOp ", xaLeanNat(op), " ", xaLeanNat(reg), " ")
	p2 := xaCat5(xaLeanNat(base), " ", xaLeanNat(idx), " ", xaLeanNat(scale))
	return alCons(xaCat4(p1, p2, " ", xaLeanInt(disp)), acc)
}

// Emit a `.vexOp` Lean 4 `RawEncCheck` recording a 3-register AVX/VEX opcode and operand register indices.
func xaLeanPushVex(op any, dst any, src1 any, src2 any, acc any) any {
	p1 := xaCat5(".vexOp ", xaLeanNat(op), " ", xaLeanNat(dst), " ")
	return alCons(xaCat4(p1, xaLeanNat(src1), " ", xaLeanNat(src2)), acc)
}

// Emit a `.vexImm` Lean 4 `RawEncCheck` recording a VEX opcode with an 8-bit immediate.
func xaLeanPushVeximm(op any, dst any, src any, imm8 any, acc any) any {
	p1 := xaCat5(".vexImm ", xaLeanNat(op), " ", xaLeanNat(dst), " ")
	return alCons(xaCat4(p1, xaLeanNat(src), " ", xaLeanNat(imm8)), acc)
}

// Emit a `.aluImm32` Lean 4 `RawEncCheck` recording an ALU/TLS immediate instruction.
func xaLeanPushAluimm(op any, dst any, imm any, acc any) any {
	p1 := xaCat5(".aluImm32 ", xaLeanNat(op), " ", xaLeanNat(dst), " ")
	return alCons(alCat(p1, xaLeanInt(imm)), acc)
}

// Emit a `.shiftImm` Lean 4 `RawEncCheck` recording a shift-by-immediate instruction.
func xaLeanPushShiftimm(op any, dst any, imm any, acc any) any {
	p1 := xaCat5(".shiftImm ", xaLeanNat(op), " ", xaLeanNat(dst), " ")
	return alCons(alCat(p1, xaLeanInt(imm)), acc)
}

// Emit a `.movImm64` Lean 4 `RawEncCheck` recording a 64-bit immediate move.
func xaLeanPushMovimm(dst any, imm any, acc any) any {
	return alCons(xaCat4(".movImm64 ", xaLeanNat(dst), " ", xaLeanInt(imm)), acc)
}

// Translate one x86-64 IR instruction at virtual address `va` into Lean 4 `RawEncCheck` encoding-bounds obligations
// (`setcc r8` / `movzx r32, r8` / `bswap r32` as one-register `.regReg`; `lea` with base+index*2^scale+disp32 as `.sibOp`;
// `vmovapd ymm, ymm` as a two-register `.vexOp`; `mov qword gs:[disp32], imm32` as a base-0 `.memImm32`).
func xaLeanInstChecks(ins any, va any, tbl any, acc any) any {
	op := alHead(ins)
	__xar_case_k := op
	switch __xar_case_k {
	case 0, 21, 46, 48, 49, 50, 51, 52, 53, 54, 55, 68, 75, 103, 104, 105, 243, 244:
		return acc
	case 191:
		if ((alTail(ins) == nil) ||
			((alTail(alTail(ins)) == nil) &&
				numberp(nth(1, ins)) &&
				(!(f64p(nth(1, ins)))) &&
				(nth(1, ins) >= 0) &&
				(nth(1, ins) <= 31))) {
			return acc
		} else {
			return xaLeanPushInvalid(191, acc)
		}
	case 47:
		if (!(alTruthy(xaSbHasP(nth(1, ins), tbl)))) {
			return xaLeanPushInvalid(47, acc)
		} else {
			return acc
		}
	case 1, 22, 23, 24, 25, 26, 27, 28, 29, 30, 37, 56, 69, 78, 189, 139, 79, 80, 82, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 93, 94, 99, 100, 101, 102, 116, 117, 118, 119, 132, 133, 152, 153, 154, 156, 158, 159, 160, 163, 168, 184, 185:
		return xaLeanPushRegreg(op, nth(1, ins), nth(2, ins), acc)
	case 2, 14, 38, 81, 95, 97, 106, 111, 114, 121, 126, 127, 134, 135, 143:
		return xaLeanPushRegmem(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 3, 39, 72, 73, 74, 96, 98, 107, 115, 122, 128, 136, 144, 151:
		return xaLeanPushRegmem(op, nth(3, ins), nth(1, ins), nth(2, ins), acc)
	case 4:
		return xaLeanPushMovimm(nth(1, ins), nth(2, ins), acc)
	case 142:
		return xaLeanPushMemimm(142, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 5:
		return xaLeanPushBr(5, nth(2, ins), (va + 6), tbl, acc)
	case 6:
		return xaLeanPushBr8(6, nth(2, ins), (va + 2), tbl, acc)
	case 7:
		return xaLeanPushBr(7, nth(1, ins), (va + 5), tbl, acc)
	case 8:
		return xaLeanPushBr8(8, nth(1, ins), (va + 2), tbl, acc)
	case 9:
		return xaLeanPushBr(9, nth(1, ins), (va + 5), tbl, acc)
	case 10, 11, 12, 13, 31, 32, 33, 70:
		return xaLeanPushAluimm(op, nth(1, ins), nth(2, ins), acc)
	case 15, 16:
		a1 := xaLeanPushRegreg(op, nth(1, ins), nth(1, ins), acc)
		return xaLeanPushBr(op, nth(2, ins), (va + 7), tbl, a1)
	case 17:
		a1 := xaLeanPushRegreg(17, nth(2, ins), nth(2, ins), acc)
		return xaLeanPushBr(17, nth(1, ins), (va + 7), tbl, a1)
	case 18, 19, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 238, 67, 138, 207:
		return xaLeanPushRegreg(op, nth(1, ins), nth(1, ins), acc)
	case 20:
		return xaLeanPushAluimm(20, 0, nth(1, ins), acc)
	case 34, 35, 36, 137, 183:
		return xaLeanPushShiftimm(op, nth(1, ins), nth(2, ins), acc)
	case 40:
		return xaLeanPushSib(40, nth(1, ins), nth(2, ins), nth(3, ins), 0, xaIdxDisp(ins), acc)
	case 41:
		return xaLeanPushSib(41, nth(3, ins), nth(1, ins), nth(2, ins), 0, xaIdxDisp(ins), acc)
	case 42:
		return xaLeanPushSib(42, nth(1, ins), nth(2, ins), nth(3, ins), 2, xaIdxDisp(ins), acc)
	case 120:
		return xaLeanPushSib(120, nth(1, ins), nth(2, ins), nth(3, ins), 2, xaIdxDisp(ins), acc)
	case 43:
		return xaLeanPushSib(43, nth(3, ins), nth(1, ins), nth(2, ins), 2, xaIdxDisp(ins), acc)
	case 44:
		return xaLeanPushSib(44, nth(1, ins), nth(2, ins), nth(3, ins), 3, xaIdxDisp(ins), acc)
	case 45:
		return xaLeanPushSib(45, nth(3, ins), nth(1, ins), nth(2, ins), 3, xaIdxDisp(ins), acc)
	case 187:
		return xaLeanPushSib(187, nth(1, ins), nth(2, ins), nth(3, ins), 0, xaIdxDisp(ins), acc)
	case 188:
		return xaLeanPushSib(188, nth(3, ins), nth(1, ins), nth(2, ins), 0, xaIdxDisp(ins), acc)
	case 196, 197:
		return xaLeanPushSib(op, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
	case 210, 211:
		if (!(numberp(nth(6, ins)) && (!(f64p(nth(6, ins)))) && (nth(6, ins) >= 0) && (nth(6, ins) <= 3))) {
			return xaLeanPushInvalid(op, acc)
		} else if (op == 210) {
			return xaLeanPushSib(210, nth(1, ins), nth(2, ins), nth(3, ins), nth(5, ins), nth(4, ins), acc)
		} else {
			return xaLeanPushSib(211, nth(3, ins), nth(1, ins), nth(2, ins), nth(5, ins), nth(4, ins), acc)
		}
	case 190:
		if alTruthy(xaBeX64RmwAluP(nth(5, ins))) {
			return xaLeanPushSib(190, nth(3, ins), nth(1, ins), nth(2, ins), 0, nth(4, ins), acc)
		} else {
			return xaLeanPushInvalid(190, acc)
		}
	case 71:
		return xaLeanPushAluimm(71, nth(2, ins), nth(1, ins), acc)
	case 76, 145:
		return xaLeanPushRegreg(op, nth(2, ins), nth(3, ins), acc)
	case 148:
		return xaLeanPushSib(148, nth(1, ins), nth(2, ins), nth(3, ins), nth(4, ins), nth(5, ins), acc)
	case 77:
		a1 := xaLeanPushRegreg(77, nth(1, ins), nth(2, ins), acc)
		return xaLeanPushAluimm(77, nth(1, ins), nth(3, ins), a1)
	case 108, 109, 110, 113, 123, 124, 125, 129, 130, 131, 161, 162, 212, 213:
		return xaLeanPushVex(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 112, 155, 157, 262:
		return xaLeanPushVeximm(op, nth(1, ins), nth(2, ins), nth(3, ins), acc)
	case 164, 214:
		return xaLeanPushVex(op, nth(1, ins), nth(2, ins), nth(2, ins), acc)
	case 140:
		return xaLeanPushRegreg(140, nth(2, ins), nth(2, ins), acc)
	case 141:
		return xaLeanPushRegreg(141, nth(1, ins), nth(1, ins), acc)
	case 150:
		return xaLeanPushMemimm(150, 0, nth(1, ins), nth(2, ins), acc)
	default:
		return xaLeanPushInvalid(op, acc)
	}
}

// Walk relaxed IR instructions tracking byte offsets to accumulate Lean 4 `RawEncCheck` items.
func xaLeanCollectIrRaw(insts any, pos any, vbase any, tbl any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		sz := xaInstSize(ins, pos)
		va := alWrap((vbase + pos))
		nacc := xaLeanInstChecks(ins, va, tbl, acc)
		return xaLeanCollectIrRaw(alTail(insts), alWrap((pos + sz)), vbase, tbl, nacc)
	}
}

// Collect Lean 4 `RawEncCheck` items for VEX/SIMD, SHA-NI, SIB, and extended runtime instructions emitted by the shared runtime.
func xaLeanCollectRtVexLoop(insts any, pos any, vbase any, tbl any, acc any) any {
	if (insts == nil) {
		return acc
	} else {
		ins := alHead(insts)
		sz := xaInstSize(ins, pos)
		op := alHead(ins)
		if (((op >= 106) && (op <= 135)) ||
			(op == 142) ||
			((op >= 151) && (op <= 163)) ||
			((op >= 40) && (op <= 45)) ||
			(op == 187) ||
			(op == 188) ||
			(op == 190) ||
			(op == 196) ||
			(op == 197) ||
			(op == 210) ||
			(op == 211)) {
			va := alWrap((vbase + pos))
			nacc := xaLeanInstChecks(ins, va, tbl, acc)
			return xaLeanCollectRtVexLoop(alTail(insts), alWrap((pos + sz)), vbase, tbl, nacc)
		} else {
			return xaLeanCollectRtVexLoop(alTail(insts), alWrap((pos + sz)), vbase, tbl, acc)
		}
	}
}

// Format a non-empty list of Lean 4 check terms as an indented `[ ... ]` list literal.
func xaLeanFmtItemsLoop(items any, first any, acc any) any {
	if (items == nil) {
		return xaJoinRev(alCons("  ]\n", acc))
	} else {
		pfx := func() any { if alTruthy(first) { return "  [ " }; return "  , " }()
		return xaLeanFmtItemsLoop(alTail(items), nil, alCons(xaCat3(pfx, alHead(items), "\n"), acc))
	}
}

// Format a list of Lean 4 `RawEncCheck` terms (or `[]` when empty).
func xaLeanFmtChecks(items any) any {
	if (items == nil) {
		return "  []\n"
	} else {
		return xaLeanFmtItemsLoop(items, true, nil)
	}
}

// Wrap collected `RawEncCheck` items into a complete Lean 4 file proving `verifyRawIRStream` and `allRawEncBoundsOK`.
func xaLeanFormatLiveIr(items any) any {
	hdr := "import alien_compiler_proofs\nopen AlienCompilerProofs\n\nnamespace AlienLiveIR\n\nset_option maxRecDepth 65536\nset_option maxHeartbeats 4000000\n\ndef liveIRChecks : List RawEncCheck :=\n"
	body := xaLeanFmtChecks(items)
	ftr := "\ntheorem live_ir_encoding_valid :\n    verifyRawIRStream liveIRChecks = true /\\\n    allRawEncBoundsOK liveIRChecks := by\n  have h : verifyRawIRStream liveIRChecks = true := by decide\n  exact And.intro h (verifyRawIRStream_sound liveIRChecks h)\n\n#print axioms live_ir_encoding_valid\n\nend AlienLiveIR\n"
	return xaCat3(hdr, body, ftr)
}

// Escape backslashes, quotes, and control characters when serializing IR string operands to S-expressions.
func xaIrSexpEscLoop(s any, i any, start any, n any, acc any) any {
	if (i >= n) {
		if (acc == nil) {
			return xaCat3("\"", s, "\"")
		} else {
			tail := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return xaJoinRev(alCons("\"", tail))
		}
	} else {
		c := alAt(s, i)
		esc := func() any {
			__xar_case_k := c
			switch __xar_case_k {
			case 92:
				return "\\\\"
			case 34:
				return "\\\""
			case 10:
				return "\\n"
			case 13:
				return "\\r"
			case 9:
				return "\\t"
			default:
				return nil
			}
		}()
		if (esc == nil) {
			return xaIrSexpEscLoop(s, alWrap((i + 1)), start, n, acc)
		} else {
			a1 := func() any { if (acc == nil) { return alCons("\"", acc) }; return acc }()
			a2 := func() any { if (start < i) { return alCons(alSub(s, start, i), a1) }; return a1 }()
			return xaIrSexpEscLoop(s, alWrap((i + 1)), alWrap((i + 1)), n, alCons(esc, a2))
		}
	}
}

// Serialize a string as a double-quoted escaped S-expression literal.
func xaIrSexpEsc(s any) any {
	return xaIrSexpEscLoop(s, 0, 0, alLen(s), nil)
}

// Format a single IR instruction argument (number, string, bool, or symbol) as S-expression text.
func xaIrSexpArg(v any) any {
	if numberp(v) {
		return alStr(v)
	} else if stringp(v) {
		return xaIrSexpEsc(v)
	} else if (v == nil) {
		return "nil"
	} else if alEq(v, true) {
		return "t"
	} else if symbolp(v) {
		return alStr(v)
	} else {
		return xaIrSexpEsc(alStr(v))
	}
}

// Format remaining operands of an instruction with 4+ arguments into an S-expression line.
func xaIrSexpArgsLoop(args any, acc any) any {
	if (args == nil) {
		return xaJoinRev(alCons(")\n", acc))
	} else {
		return xaIrSexpArgsLoop(alTail(args), alCons(xaIrSexpArg(alHead(args)), alCons(" ", acc)))
	}
}

// Format one IR instruction tuple as a single-line S-expression (summarizing opcode 48 ASCII blobs by byte length).
func xaIrSexpInst(ins any) any {
	op := alHead(ins)
	if (op == 48) {
		arg := nth(1, ins)
		n := func() any {
			if stringp(arg) {
				return alLen(arg)
			} else if numberp(arg) {
				return arg
			} else {
				return 0
			}
		}()
		return xaCat3("(48 ", alStr(n), ")\n")
	} else {
		args := alTail(ins)
		if (args == nil) {
			return xaCat3("(", alStr(op), ")\n")
		} else {
			a0 := xaIrSexpArg(alHead(args))
			r1 := alTail(args)
			if (r1 == nil) {
				return xaCat5("(", alStr(op), " ", a0, ")\n")
			} else {
				a1 := xaIrSexpArg(alHead(r1))
				r2 := alTail(r1)
				if (r2 == nil) {
					return xaCat4(xaCat4("(", alStr(op), " ", a0), " ", a1, ")\n")
				} else {
					a2 := xaIrSexpArg(alHead(r2))
					r3 := alTail(r2)
					if (r3 == nil) {
						return xaCat4(xaCat4("(", alStr(op), " ", a0), xaCat3(" ", a1, " "), a2, ")\n")
					} else {
						return xaIrSexpArgsLoop(args, alCons(alStr(op), alCons("(", nil)))
					}
				}
			}
		}
	}
}

// Serialize a list of IR instructions into an S-expression list body.
func xaIrSexpListLoop(insts any, acc any) any {
	if (insts == nil) {
		return xaJoinRev(alCons(")", acc))
	} else {
		return xaIrSexpListLoop(alTail(insts), alCons(xaIrSexpInst(alHead(insts)), acc))
	}
}

// Serialize an IR instruction sequence as a parenthesized S-expression list.
func xaIrSexpList(insts any) any {
	if (insts == nil) {
		return "()"
	} else {
		return xaIrSexpListLoop(insts, alCons("(\n", nil))
	}
}

// Assemble a raw code-IR instruction list directly into a minimal packed ELF64 binary (used by encoder/oracle tests).
func xaAssembleRawIrElf(codeinsts any) any {
	return xaEmitElfPacked(codeinsts, nil, 0)
}

// Emit GNU assembler (`.s`) text for a raw code-IR instruction list to `out-path`.
// !caps: !fs-rw
func xaEmitRawIrGasTo(codeinsts any, outPath any) any {
	txt := xaEmitGas(codeinsts, nil, 0)
	_ = writeFile(outPath, txt)
	return "OK"
}

// Return the byte length represented by one encoded assembler chunk (string, negative zero-fill, or packed word).
func xaEncChunkLen(ch any) any {
	if stringp(ch) {
		return alLen(ch)
	} else if (ch < 0) {
		return (0 - ch)
	} else {
		return alShr(ch, 56)
	}
}

// Sum the encoded byte lengths of all chunks produced for a single IR instruction.
func xaEncChunksLen(chs any, acc any) any {
	if (chs == nil) {
		return acc
	} else {
		return xaEncChunksLen(alTail(chs), (acc + xaEncChunkLen(alHead(chs))))
	}
}

// Verify every instruction's `xa-inst-size` prediction matches its actual `xa-enc-inst-raw` byte length and final `codeend`.
func xaCheckEncSizesLoop(insts any, pos any, codeend any, tbl any, idx any) any {
	if (insts == nil) {
		if (!(alEqual(pos, codeend))) {
			panic(xaCat4("enc-size total mismatch: pos=", alStr(pos), " codeend=", alStr(codeend)))
		} else {
			return alCat("OK:", alStr(idx))
		}
	} else {
		ins := alHead(insts)
		sz := xaInstSize(ins, pos)
		va := (4194304 + pos)
		chs := xaEncInstRaw(ins, va, tbl, nil)
		actual := xaEncChunksLen(chs, 0)
		if (!(alEqual(actual, sz))) {
			panic(xaCat5(
	xaCat4("enc-size mismatch at idx=", alStr(idx), " op=", alStr(alHead(ins))),
	" expected=",
	alStr(sz),
	" actual=",
	alStr(actual),
))
		} else {
			return xaCheckEncSizesLoop(alTail(insts), (pos + sz), codeend, tbl, (idx + 1))
		}
	}
}

// Self-check that relaxation size predictions match exact emitted machine-code sizes for an IR sequence.
func xaCheckEncSizes(codeinsts any) any {
	ninsts := xaNormInsts(codeinsts)
	codeoff := xaElfCodeOff()
	rel := xaRelaxCodeChunk(ninsts, codeoff, 4194304, nil)
	codeend := alHead(rel)
	tbl1 := nth(1, rel)
	rcode := nth(2, rel)
	return xaCheckEncSizesLoop(rcode, codeoff, codeend, tbl1, 0)
}

// Hex texts of the x86-64 encodings of code-IR instructions `insts` laid out from address 0 (label alist `lbls`), one
// per instruction: the encoder side of the linker length-decoder tiling self-test (tests/compiler/w13c_abi_entry_test).
func xaIrEncTileHex(insts any, lbls any) any {
	return xaIrEncTileLoop(insts, 0, lbls, nil)
}

// Encoding loop of xa-ir-enc-tile-hex at address `pos`.
func xaIrEncTileLoop(insts any, pos any, lbls any, acc any) any {
	if (insts == nil) {
		return reverse(acc)
	} else {
		chs := reverse(xaEncInstRaw(alHead(insts), pos, lbls, nil))
		return xaIrEncTileLoop(
			alTail(insts),
			alWrap((pos + xaEncChunksLen(chs, 0))),
			lbls,
			alCons(xaChunksToHexSafe(chs), acc),
		)
	}
}

// SHA-256 round constants.
func xaXifShaK() any {
	return []any{
		1116352408,
		1899447441,
		3049323471,
		3921009573,
		961987163,
		1508970993,
		2453635748,
		2870763221,
		3624381080,
		310598401,
		607225278,
		1426881987,
		1925078388,
		2162078206,
		2614888103,
		3248222580,
		3835390401,
		4022224774,
		264347078,
		604807628,
		770255983,
		1249150122,
		1555081692,
		1996064986,
		2554220882,
		2821834349,
		2952996808,
		3210313671,
		3336571891,
		3584528711,
		113926993,
		338241895,
		666307205,
		773529912,
		1294757372,
		1396182291,
		1695183700,
		1986661051,
		2177026350,
		2456956037,
		2730485921,
		2820302411,
		3259730800,
		3345764771,
		3516065817,
		3600352804,
		4094571909,
		275423344,
		430227734,
		506948616,
		659060556,
		883997877,
		958139571,
		1322822218,
		1537002063,
		1747873779,
		1955562222,
		2024104815,
		2227730452,
		2361852424,
		2428436474,
		2756734187,
		3204031479,
		3329325298,
	}
}

// 32-bit right rotation of `x` by `n`.
func xaXifRotr(x any, n any) any {
	return (alShr(x, n) | alWrap(alShl((x & alWrap((alWrap(alShl(1, n)) - 1))), alWrap((32 - n)))))
}

// Message bytes of string `s` (positions `i..`) consed in reverse onto `acc`.
func xaXifShaBytes(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		return xaXifShaBytes(s, alWrap((i + 1)), n, alCons(alAt(s, i), acc))
	}
}

// `k` zero bytes consed onto `acc`.
func xaXifShaZeros(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaXifShaZeros(alWrap((k - 1)), alCons(0, acc))
	}
}

// Big-endian bytes of the 64-bit bit length `bits`, the last `k` of them consed onto `acc` (low byte first).
func xaXifShaLen(bits any, k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaXifShaLen(alShr(bits, 8), alWrap((k - 1)), alCons((bits & 255), acc))
	}
}

// Padded message of `s` as a byte vector (a multiple of 64 bytes).
func xaXifShaPad(s any) any {
	n := alLen(s)
	r0 := alCons(128, xaXifShaBytes(s, 0, n, nil))
	z := (alWrap((56 - alMod(alWrap((n + 1)), 64))) & 63)
	r1 := xaXifShaZeros(z, r0)
	return xaAirListToVec(xaRevPrepend(r1, xaXifShaLen(alWrap((n * 8)), 8, nil)))
}

// Message schedule word `t` of the block at byte offset `off`, from the reversed list `ws` of words `0..t-1`.
func xaXifShaW(m any, off any, t any, ws any) any {
	if (t < 16) {
		return (alWrap(alShl(alVecRef(m, alWrap((off + alWrap((4 * t))))), 24)) | (alWrap(alShl(alVecRef(m, alWrap((off + alWrap((alWrap((4 * t)) + 1))))), 16)) | (alWrap(alShl(alVecRef(m, alWrap((off + alWrap((alWrap((4 * t)) + 2))))), 8)) | alVecRef(m, alWrap((off + alWrap((alWrap((4 * t)) + 3))))))))
	} else {
		w2 := nth(1, ws)
		w7 := nth(6, ws)
		w15 := nth(14, ws)
		w16 := nth(15, ws)
		s0 := (xaXifRotr(w15, 7) ^ (xaXifRotr(w15, 18) ^ alShr(w15, 3)))
		s1 := (xaXifRotr(w2, 17) ^ (xaXifRotr(w2, 19) ^ alShr(w2, 10)))
		return (alWrap((alWrap((w16 + s0)) + alWrap((w7 + s1)))) & 4294967295)
	}
}

// The 64 schedule words of the block at `off`, in reverse order.
func xaXifShaSched(m any, off any, t any, ws any) any {
	if (t >= 64) {
		return ws
	} else {
		return xaXifShaSched(m, off, alWrap((t + 1)), alCons(xaXifShaW(m, off, t, ws), ws))
	}
}

// Compression rounds `t..63` over the working state `st` (`(a b c d e f g h)`) with schedule vector `w`.
func xaXifShaRounds(st any, w any, t any, k any) any {
	if (t >= 64) {
		return st
	} else {
		a := nth(0, st)
		b := nth(1, st)
		c := nth(2, st)
		d := nth(3, st)
		e := nth(4, st)
		f := nth(5, st)
		g := nth(6, st)
		h := nth(7, st)
		s1 := (xaXifRotr(e, 6) ^ (xaXifRotr(e, 11) ^ xaXifRotr(e, 25)))
		ch := ((e & f) ^ ((e ^ 4294967295) & g))
		t1 := (alWrap((alWrap((h + s1)) + alWrap((ch + alWrap((alVecRef(k, t) + alVecRef(w, t))))))) & 4294967295)
		s0 := (xaXifRotr(a, 2) ^ (xaXifRotr(a, 13) ^ xaXifRotr(a, 22)))
		mj := ((a & b) ^ ((a & c) ^ (b & c)))
		t2 := (alWrap((s0 + mj)) & 4294967295)
		return xaXifShaRounds(
			[]any{(alWrap((t1 + t2)) & 4294967295), a, b, c, (alWrap((d + t1)) & 4294967295), e, f, g},
			w,
			alWrap((t + 1)),
			k,
		)
	}
}

// Pairwise 32-bit sums of state lists `xs` and `ys`.
func xaXifShaAdd(xs any, ys any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaXifShaAdd(
			alTail(xs),
			alTail(ys),
			alCons((alWrap((alHead(xs) + alHead(ys))) & 4294967295), acc),
		)
	}
}

// Hash state after the blocks of padded message `m` from byte offset `off`.
func xaXifShaBlocks(m any, off any, hs any, k any) any {
	if (off >= alLen(m)) {
		return hs
	} else {
		w := xaAirListToVec(reverse(xaXifShaSched(m, off, 0, nil)))
		return xaXifShaBlocks(m, alWrap((off + 64)), xaXifShaAdd(hs, xaXifShaRounds(hs, w, 0, k), nil), k)
	}
}

// Eight lowercase hex digits of the 32-bit word `x`, consed onto `acc` for xa-join-rev.
func xaXifShaHex8(x any, i any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaXifShaHex8(
			x,
			alWrap((i - 1)),
			alCons(alSub("0123456789abcdef", (alShr(x, alWrap((4 * i))) & 15), alWrap(((alShr(x, alWrap((4 * i))) & 15) + 1))), acc),
		)
	}
}

// Lowercase hex SHA-256 digest of the byte string `s`.
func xaXifSha256Hex(s any) any {
	hs := xaXifShaBlocks(
		xaXifShaPad(s),
		0,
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
		xaXifShaK(),
	)
	return xaJoinRev(xaXifShaHexLoop(hs, nil))
}

// Hex digits of every state word of `hs`, consed in order for xa-join-rev.
func xaXifShaHexLoop(hs any, acc any) any {
	if (hs == nil) {
		return acc
	} else {
		return xaXifShaHexLoop(alTail(hs), xaXifShaHex8(alHead(hs), 7, acc))
	}
}

// True for one record field `(key ...)` whose key is `k`.
func xaXifAbiFieldP(f any, k any) any {
	return (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), k))
}

// Field `(k ...)` of `abi-entry` record `m`, else nil.
func xaXifAbiField(m any, k any) any {
	if (!pairp(m)) {
		return nil
	} else if alTruthy(xaXifAbiFieldP(alHead(m), k)) {
		return alHead(m)
	} else {
		return xaXifAbiField(alTail(m), k)
	}
}

// True for an `(abi-entry ...)` record form.
func xaXifAbiEntryP(m any) any {
	return (pairp(m) && symbolp(alHead(m)) && alEqual(stringDowncase(alStr(alHead(m))), "abi-entry"))
}

// Record fields of `m` (after the head and the two names) without the `obj` field.
func xaXifAbiNoObj(fs any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(xaXifAbiFieldP(alHead(fs), "obj")) {
		return xaXifAbiNoObj(alTail(fs), acc)
	} else {
		return xaXifAbiNoObj(alTail(fs), alCons(alHead(fs), acc))
	}
}

// `<h16>` of `abi-entry` record `m`: the first 16 hex digits of the SHA-256 of its canonical text without the
// worker symbol and the `obj` field.
func xaXifAbiEntryH16(m any) any {
	return alSub(xaXifSha256Hex(xaStdFormatSexp(alCons(alSym("abi-entry"), alCons(nth(1, m), xaXifAbiNoObj(alTail(alTail(alTail(m))), nil))))), 0, 16)
}

// Hidden global alias `__air_w_<h16>_<name>` of `abi-entry` record `m`.
func xaXifAbiEntryWsym(m any) any {
	return alCat("__air_w_", alCat(xaXifAbiEntryH16(m), alCat("_", nth(1, m))))
}

// Record of a finalized worker of `name` in provider module `prov`: its kind, ordered parameter and result reps,
// dropped guards `(I FACT)`, the importer-visible target triple and semantic options, and the provider object hash.
func xaXifAbiEntryMk(name any, prov any, kind any, params any, rets any, dropped any, target any, opts any, obj any) any {
	m0 := []any{
		alSym("abi-entry"),
		name,
		"",
		[]any{alSym("abi"), 1},
		[]any{alSym("provider"), prov},
		[]any{alSym("target"), target},
		[]any{alSym("opts"), opts},
		[]any{alSym("obj"), obj},
		[]any{alSym("worker-kind"), alSym(kind)},
		alCons(alSym("params"), params),
		alCons(alSym("rets"), rets),
		alCons(alSym("dropped-guards"), dropped),
	}
	return alCons(alSym("abi-entry"), alCons(name, alCons(xaXifAbiEntryWsym(m0), alTail(alTail(alTail(m0))))))
}

// XIF1 metadata line of record `m`.
func xaXifAbiEntryLine(m any) any {
	return alCat("M ", alCat(xaXifEscLine(xaStdFormatSexp(m)), "\n"))
}

// True when every element of `xs` is a rep symbol (`val`, `i64`, `f64`).
func xaXifAbiRepsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (symbolp(alHead(xs)) &&
		alTruthy(func() any {
			r := alStr(alHead(xs))
			return (alEqual(r, "val") || alEqual(r, "i64") || alEqual(r, "f64"))
		}())) {
		return xaXifAbiRepsP(alTail(xs))
	} else {
		return nil
	}
}

// True when every element of `xs` is a dropped guard `(I FACT)` with a non-negative index.
func xaXifAbiGuardsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if (pairp(alHead(xs)) &&
		numberp(alHead(alHead(xs))) &&
		(alHead(alHead(xs)) >= 0) &&
		pairp(alTail(alHead(xs)))) {
		return xaXifAbiGuardsP(alTail(xs))
	} else {
		return nil
	}
}

// Count `(ngpr . nfp)` representations in rep list `rs`.
func xaXifAbiCntReps(rs any, ng any, nf any) any {
	if (rs == nil) {
		return alCons(ng, nf)
	} else if alEqual(alStr(alHead(rs)), "f64") {
		return xaXifAbiCntReps(alTail(rs), ng, alWrap((nf + 1)))
	} else {
		return xaXifAbiCntReps(alTail(rs), alWrap((ng + 1)), nf)
	}
}

// True when `(k, tgt, ps, rs)` satisfies target-aware worker-kind representation consistency.
func xaXifAbiWorkerKindOkP(k any, tgt any, ps any, rs any) any {
	nrs := xaListLen(rs)
	nps := xaListLen(ps)
	rc := xaXifAbiCntReps(rs, 0, 0)
	ng := alHead(rc)
	nf := alTail(rc)
	win64 := ((stringFind(tgt, "windows", 0) >= 0) || alEqual(tgt, "win64"))
	x64 := alOr(
		win64,
		func() any {
			return ((stringFind(tgt, "x86_64", 0) >= 0) || (stringFind(tgt, "x86-64", 0) >= 0))
		},
	)
	mvOk := ((nrs >= 2) &&
		(nrs <= 8) &&
		((!alTruthy(x64)) || (ng <= 4)) &&
		((!alTruthy(win64)) || (nf <= 6)))
	v2Ok := ((!alTruthy(win64)) && (nps <= 32) && (alTail(xaXifAbiCntReps(ps, 0, 0)) > 0))
	if (alEqual(k, "raw-f64") || alEqual(k, "raw-f64+unchecked")) {
		return ((nrs == 1) && ((alTail(xaXifAbiCntReps(ps, 0, 0)) > 0) || (nf > 0)))
	} else if alEqual(k, "unchecked") {
		return (nrs == 1)
	} else if (alEqual(k, "raw-f64-v2") || alEqual(k, "raw-f64-v2+unchecked")) {
		return alAnd((nrs == 1), func() any { return v2Ok })
	} else if (alEqual(k, "raw-mv") || alEqual(k, "raw-mv+unchecked")) {
		return mvOk
	} else if (alEqual(k, "raw-f64-v2+raw-mv") || alEqual(k, "raw-f64-v2+raw-mv+unchecked")) {
		return alAnd(mvOk, func() any { return v2Ok })
	} else {
		return nil
	}
}

// True for a well-formed, current `abi-entry` record: ABI version 1, string names, a provider module, a 64-digit
// `obj`, a known worker kind with target-consistent reps, dropped guards, and a worker symbol equal to the recomputed alias.
func xaXifAbiEntryValidP(m any) any {
	ab := xaXifAbiField(m, "abi")
	pv := xaXifAbiField(m, "provider")
	tg := xaXifAbiField(m, "target")
	op := xaXifAbiField(m, "opts")
	ob := xaXifAbiField(m, "obj")
	wk := xaXifAbiField(m, "worker-kind")
	ps := xaXifAbiField(m, "params")
	rs := xaXifAbiField(m, "rets")
	dg := xaXifAbiField(m, "dropped-guards")
	return alAnd(
		xaXifAbiEntryP(m),
		func() any {
			return alAnd(
				xaProperListP(m),
				func() any {
					return alAnd(
						stringp(nth(1, m)),
						func() any {
							return alAnd(
								stringp(nth(2, m)),
								func() any {
									return alAnd(
										pairp(ab),
										func() any {
											return alAnd(
												alEqual(nth(1, ab), 1),
												func() any {
													return alAnd(
														pairp(pv),
														func() any {
															return alAnd(
																stringp(nth(1, pv)),
																func() any {
																	return alAnd(
																		(alLen(nth(1, pv)) > 0),
																		func() any {
																			return alAnd(
																				pairp(tg),
																				func() any {
																					return alAnd(
																						stringp(nth(1, tg)),
																						func() any {
																							return alAnd(
																								pairp(op),
																								func() any {
																									return alAnd(
																										stringp(nth(1, op)),
																										func() any {
																											return alAnd(
																												pairp(ob),
																												func() any {
																													return alAnd(
																														stringp(nth(1, ob)),
																														func() any {
																															return alAnd(
																																(alLen(nth(1, ob)) == 64),
																																func() any {
																																	return alAnd(
																																		pairp(ps),
																																		func() any {
																																			return alAnd(
																																				xaXifAbiRepsP(alTail(ps)),
																																				func() any {
																																					return alAnd(
																																						pairp(rs),
																																						func() any {
																																							return alAnd(
																																								xaXifAbiRepsP(alTail(rs)),
																																								func() any {
																																									return alAnd(
																																										pairp(dg),
																																										func() any {
																																											return alAnd(
																																												xaXifAbiGuardsP(alTail(dg)),
																																												func() any {
																																													return alAnd(
																																														pairp(wk),
																																														func() any {
																																															return alAnd(
																																																pairp(alTail(wk)),
																																																func() any {
																																																	return alAnd(
																																																		(alTail(alTail(wk)) == nil),
																																																		func() any {
																																																			return alAnd(
																																																				symbolp(nth(1, wk)),
																																																				func() any {
																																																					return alAnd(
																																																						xaXifAbiWorkerKindOkP(alStr(nth(1, wk)), nth(1, tg), alTail(ps), alTail(rs)),
																																																						func() any {
																																																							return alEqual(nth(2, m), xaXifAbiEntryWsym(m))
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
								},
							)
						},
					)
				},
			)
		},
	)
}

// True for an interface item `(xif-meta (abi-entry ...))`.
func xaXifAbiItemP(it any) any {
	return alAnd(
		xaXifItemKindP(it, "xif-meta"),
		func() any {
			return alAnd(pairp(alTail(it)), func() any { return xaXifAbiEntryP(nth(1, it)) })
		},
	)
}

// Items `items` without every stale `abi-entry` record (malformed, another ABI version, or a worker symbol that no
// longer matches the record), consed in order onto `acc`.
func xaXifAbiEntryStaleLoop(items any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else if (alTruthy(xaXifAbiItemP(alHead(items))) &&
		(!(alTruthy(xaXifAbiEntryValidP(nth(1, alHead(items))))))) {
		return xaXifAbiEntryStaleLoop(alTail(items), acc)
	} else {
		return xaXifAbiEntryStaleLoop(alTail(items), alCons(alHead(items), acc))
	}
}

// Interface items of an XAO unit without its stale XIF1 `abi-entry` records, so a rebuilt importer never depends on a
// stale record and calls the checked entry; items without any record come back unchanged (`eq`).
func xaXifAbiEntryStaleItems(items any) any {
	if alTruthy(xaXifAbiAnyP(items)) {
		return xaXifAbiEntryStaleLoop(items, nil)
	} else {
		return items
	}
}

// True when some item of `items` is an `abi-entry` record.
func xaXifAbiAnyP(items any) any {
	if (items == nil) {
		return nil
	} else if alTruthy(xaXifAbiItemP(alHead(items))) {
		return true
	} else {
		return xaXifAbiAnyP(alTail(items))
	}
}

// XIF1 `abi-entry` self-test: SHA-256 known answers (empty, `abc`, the 56-byte two-block vector, 64 `a`s), a built
// record validates and its alias carries the recomputed `<h16>` (independent of `obj`, dependent on the provider), tampered or foreign-version records are invalid,
// and the stale filter drops exactly the invalid records. Returns the failing labels (nil when all pass).
func xaXifAbiEntrySelftest() any {
	obj := "0000000000000000000000000000000000000000000000000000000000000000"
	r := xaXifAbiEntryMk(
		"rows",
		"m1",
		"unchecked",
		[]any{alSym("val"), alSym("val"), alSym("val")},
		[]any{alSym("val")},
		[]any{[]any{0, []any{alSym("len-lin"), 1, []any{1, 1}}}},
		"x86_64-linux",
		"o2",
		obj,
	)
	r2 := xaXifAbiEntryMk(
		"rows",
		"m2",
		"unchecked",
		[]any{alSym("val"), alSym("val"), alSym("val")},
		[]any{alSym("val")},
		[]any{[]any{0, []any{alSym("len-lin"), 1, []any{1, 1}}}},
		"x86_64-linux",
		"o2",
		obj,
	)
	badName := alCons(alSym("abi-entry"), alCons("other", alTail(alTail(r))))
	badAbi := xaXifAbiStSet(r, "abi", []any{alSym("abi"), 2})
	badW64V2 := xaXifAbiEntryMk(
		"k",
		"m1",
		"raw-f64-v2",
		[]any{alSym("f64"), alSym("f64")},
		[]any{alSym("f64")},
		nil,
		"x86_64-pc-windows-msvc",
		"o2",
		obj,
	)
	badX64Mv := xaXifAbiEntryMk(
		"k",
		"m1",
		"raw-mv",
		[]any{alSym("i64")},
		[]any{alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64"), alSym("i64")},
		nil,
		"x86_64-linux",
		"o2",
		obj,
	)
	badW64Mvf := xaXifAbiEntryMk(
		"k",
		"m1",
		"raw-mv",
		[]any{alSym("f64")},
		[]any{
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
			alSym("f64"),
		},
		nil,
		"x86_64-pc-windows-msvc",
		"o2",
		obj,
	)
	wkStr0 := xaXifAbiStSet(r, "worker-kind", []any{alSym("worker-kind"), "unchecked"})
	wkStr := alCons(alSym("abi-entry"), alCons("rows", alCons(xaXifAbiEntryWsym(wkStr0), alTail(alTail(alTail(wkStr0))))))
	wkExt0 := xaXifAbiStSet(r, "worker-kind", []any{alSym("worker-kind"), alSym("unchecked"), alSym("extra")})
	wkExt := alCons(alSym("abi-entry"), alCons("rows", alCons(xaXifAbiEntryWsym(wkExt0), alTail(alTail(alTail(wkExt0))))))
	items := []any{
		[]any{alSym("xif-meta"), r},
		[]any{alSym("xif-sig"), "f", 1, nil},
		[]any{alSym("xif-meta"), badName},
		[]any{alSym("xif-meta"), badAbi},
	}
	cs := []any{
		alCons("sha-empty", alEqual(xaXifSha256Hex(""), "e3b0c44298fc1c149afbf4c8996fb92427ae41e4649b934ca495991b7852b855")),
		alCons("sha-abc", alEqual(xaXifSha256Hex("abc"), "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad")),
		alCons("sha-2blk", alEqual(xaXifSha256Hex("abcdbcdecdefdefgefghfghighijhijkijkljklmklmnlmnomnopnopq"), "248d6a61d20638b8e5c026930c3e6039a33ce45964ff2167f6ecedd419db06c1")),
		alCons("sha-64a", alEqual(xaXifSha256Hex("aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa"), "ffe054fe7ae0cb6dc65c3af9b61d5209f439851db43d0ba5997337df154668eb")),
		alCons("valid", xaXifAbiEntryValidP(r)),
		alCons("alias", alEqual(nth(2, r), alCat("__air_w_", alCat(xaXifAbiEntryH16(r), "_rows")))),
		alCons("obj-free-h16", alEqual(xaXifAbiEntryH16(r), xaXifAbiEntryH16(
			xaXifAbiStSet(
				r,
				"obj",
				[]any{alSym("obj"), "1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f1f"},
			),
		))),
		alCons("provider-h16", alAnd(xaXifAbiEntryValidP(r2), func() any { return (!(alEqual(nth(2, r), nth(2, r2)))) })),
		alCons("no-provider", (!(alTruthy(xaXifAbiEntryValidP(xaXifAbiStSet(r, "provider", []any{alSym("provider"), ""})))))),
		alCons("tampered", (!alTruthy(xaXifAbiEntryValidP(badName)))),
		alCons("version", (!alTruthy(xaXifAbiEntryValidP(badAbi)))),
		alCons("win64-v2", (!alTruthy(xaXifAbiEntryValidP(badW64V2)))),
		alCons("x64-mv5g", (!alTruthy(xaXifAbiEntryValidP(badX64Mv)))),
		alCons("win64-mv7f", (!alTruthy(xaXifAbiEntryValidP(badW64Mvf)))),
		alCons("wk-str", (!alTruthy(xaXifAbiEntryValidP(wkStr)))),
		alCons("wk-extra", (!alTruthy(xaXifAbiEntryValidP(wkExt)))),
		alCons("stale", alEqual(xaXifAbiEntryStaleItems(items), []any{alHead(items), nth(1, items)})),
		alCons("no-records-eq", func() any {
			xs := []any{[]any{alSym("xif-sig"), "f", 1, nil}}
			return alEq(xaXifAbiEntryStaleItems(xs), xs)
		}()),
	}
	return xaXifAbiStFails(cs, nil)
}

// Record `m` with its field `k` replaced by `f`.
func xaXifAbiStSet(m any, k any, f any) any {
	return alCons(alHead(m), alCons(nth(1, m), alCons(nth(2, m), xaXifAbiStSetLoop(alTail(alTail(alTail(m))), k, f, nil))))
}

// Field replacement loop of xa-xif-abi-st-set.
func xaXifAbiStSetLoop(fs any, k any, f any, acc any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if alTruthy(xaXifAbiFieldP(alHead(fs), k)) {
		return xaXifAbiStSetLoop(alTail(fs), k, f, alCons(f, acc))
	} else {
		return xaXifAbiStSetLoop(alTail(fs), k, f, alCons(alHead(fs), acc))
	}
}

// Labels of the failing `(label . ok)` cases of `cs`.
func xaXifAbiStFails(cs any, acc any) any {
	if (cs == nil) {
		return reverse(acc)
	} else if alTruthy(alTail(alHead(cs))) {
		return xaXifAbiStFails(alTail(cs), acc)
	} else {
		return xaXifAbiStFails(alTail(cs), alCons(alHead(alHead(cs)), acc))
	}
}

// Parse a non-negative decimal integer string into a fixnum (defaults to 0 on empty/non-digit input).
func xaXaoParseUidLoop(s any, i any, n any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		c := alAt(s, i)
		if ((c >= 48) && (c <= 57)) {
			return xaXaoParseUidLoop(s, alWrap((i + 1)), n, ((acc * 10) + (c - 48)))
		} else {
			return 0
		}
	}
}

// Convert a unit-index string argument into its non-negative integer unit id.
func xaXaoParseUid(s any) any {
	if (stringp(s) && (alLen(s) > 0)) {
		return xaXaoParseUidLoop(s, 0, alLen(s), 0)
	} else {
		return 0
	}
}

// Tail-recursively walk a worklist of form lists to test whether any `(import ...)` declaration appears.
func xaXaoUnitHasImportStk(stk any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaXaoUnitHasImportStk(alTail(stk))
	} else {
		f := alHead(alHead(stk))
		rest := alTail(alHead(stk))
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "import")) {
			return true
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f))) {
			return xaXaoUnitHasImportStk(alCons(alTail(alTail(f)), alCons(rest, alTail(stk))))
		} else {
			return xaXaoUnitHasImportStk(alCons(rest, alTail(stk)))
		}
	}
}

// Check whether a unit's top-level or module-body forms contain any `(import ...)` declaration.
func xaXaoUnitHasImportP(forms any) any {
	return xaXaoUnitHasImportStk([]any{forms})
}

// Collect lowercase export names from `(export ...)` forms inside a module body into an AVL set.
func xaXaoModExportSet(body any, acc any) any {
	if (pairp(body) == nil) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(stringDowncase(alStr(alHead(f))), "export")) {
			return xaXaoModExportSet(alTail(body), xaXaoModExportSyms(alTail(f), acc))
		} else {
			return xaXaoModExportSet(alTail(body), acc)
		}
	}
}

// Insert each symbol in an `(export ...)` tail into `acc`.
func xaXaoModExportSyms(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else {
		x := alHead(xs)
		return xaXaoModExportSyms(
			alTail(xs),
			func() any { if (symbolp(x) && (!(x == nil))) { return xaAvlPut(stringDowncase(alStr(x)), true, acc) }; return acc }(),
		)
	}
}

// Return true if any `defmacro` inside a module body is exported, malformed, reserved, nested, or macro-generating.
func xaXaoModBodyExpMacP(body any, exps any) any {
	if (pairp(body) == nil) {
		return nil
	} else {
		f := alHead(body)
		if alTruthy(xaUmacFormIsDefmacroP(f)) {
			if ((xaProperListP(f) == nil) || (xaListLen(f) < 4) || (symbolp(nth(1, f)) == nil)) {
				return true
			} else {
				mnm := stringDowncase(alStr(nth(1, f)))
				allS := xaUmacAllSymsLoop([]any{alTail(alTail(alTail(f)))}, nil)
				if (alTruthy(xaUmacReservedP(mnm)) ||
					(!(xaAvlGet(mnm, exps) == nil)) ||
					alTruthy(xaXaoSymInListP("defmacro", allS))) {
					return true
				} else {
					return xaXaoModBodyExpMacP(alTail(body), exps)
				}
			}
		} else if alTruthy(xaUmacHasDefmacroP([]any{f})) {
			return true
		} else {
			return xaXaoModBodyExpMacP(alTail(body), exps)
		}
	}
}

// Return true if `forms` contains any top-level, exported-module, nested, malformed, or macro-generating `defmacro`.
func xaXaoUnitHasExpMacP(forms any) any {
	if (pairp(forms) == nil) {
		return nil
	} else {
		f := alHead(forms)
		if alTruthy(xaUmacFormIsDefmacroP(f)) {
			return true
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "module") &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f))) {
			body := alTail(alTail(f))
			if alTruthy(xaXaoModBodyExpMacP(body, xaXaoModExportSet(body, nil))) {
				return true
			} else {
				return xaXaoUnitHasExpMacP(alTail(forms))
			}
		} else if alTruthy(xaUmacHasDefmacroP([]any{f})) {
			return true
		} else {
			return xaXaoUnitHasExpMacP(alTail(forms))
		}
	}
}

// True only for non-overridable syntax/special forms that cannot be shadowed by top-level user definitions.
func xaXaoSpecialFormP(nm any) any {
	return alOr(
		xaStrIn(
			nm,
			"t",
			"nil",
			"quote",
			"quasiquote",
			"unquote",
			"unquote-splicing",
			"if",
			"cond",
			"let",
			"let*",
			"progn",
		),
		func() any {
			return xaStrIn(nm, "begin", "and", "or", "not", "lambda", "case", "match", "bind", "values")
		},
	)
}

// Collect top-level (non-module) public def/struct/data/type/defmacro names defined in a unit into a list of lowercase
// strings; macro names let a sibling's macro-time use of this unit's macro force the full prelude.
func xaXaoCollectPubDefs(forms any, acc any) any {
	if (pairp(forms) == nil) {
		if (acc == nil) {
			return nil
		} else {
			return xaAvlKeysStk([]any{acc}, nil)
		}
	} else {
		f := alHead(forms)
		if (pairp(f) && alTruthy(xaProperListP(f)) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if ((alEqual(hn, "def") || alEqual(hn, "defun")) && (!(xaDefHdrName(nth(1, f)) == nil))) {
				return xaXaoCollectPubDefs(
					alTail(forms),
					xaAvlPut(stringDowncase(alStr(xaDefHdrName(nth(1, f)))), true, acc),
				)
			} else if ((alEqual(hn, "struct") || alEqual(hn, "defstruct")) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				hinfo := xaParseTypeHdr(nth(1, f), "Struct error")
				sn := nth(0, hinfo)
				fields := xaMacStructFieldsInWith(f, nil, xaStrListToAvl(nth(2, hinfo), nil))
				__th_1 := xaAvlPut(
					alCat("@t:", sn),
					true,
					xaAvlPut(sn, true, xaAvlPut(alCat("make-", sn), true, xaAvlPut(alCat(sn, "-p"), true, acc))),
				)
				__th_2 := xaUmacAddStructOps(sn, fields, true, __th_1)
				return xaXaoCollectPubDefs(alTail(forms), __th_2)
			} else if (alEqual(hn, "data") &&
				(xaListLen(f) >= 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				tn := nth(0, xaParseTypeHdr(nth(1, f), "Data error"))
				__th_1 := xaAvlPut(alCat("@t:", tn), true, xaAvlPut(tn, true, xaAvlPut(alCat(tn, "-p"), true, acc)))
				__th_2 := xaUmacAddDataOps(alTail(alTail(f)), true, __th_1)
				__th_3 := xaXaoAddDataTypeTags(alTail(alTail(f)), __th_2)
				return xaXaoCollectPubDefs(alTail(forms), __th_3)
			} else if (alEqual(hn, "type") &&
				alEqual(xaListLen(f), 3) &&
				(symbolp(nth(1, f)) || (pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))))) {
				tn := nth(0, xaParseTypeHdr(nth(1, f), "Type error"))
				return xaXaoCollectPubDefs(alTail(forms), xaAvlPut(alCat("@t:", tn), true, xaAvlPut(tn, true, acc)))
			} else if (alEqual(hn, "defmacro") && symbolp(nth(1, f))) {
				return xaXaoCollectPubDefs(alTail(forms), xaAvlPut(stringDowncase(alStr(nth(1, f))), true, acc))
			} else {
				return xaXaoCollectPubDefs(alTail(forms), acc)
			}
		} else {
			return xaXaoCollectPubDefs(alTail(forms), acc)
		}
	}
}

// Record every non-local, non-special-form evaluated value/type reference from `todo` into AVL set `acc`.
func xaXaoCollectTodoExtRefs(todo any, hmap any, tmap any, mmap any, acc any) any {
	if (todo == nil) {
		return acc
	} else {
		it := alHead(todo)
		nm := alTail(it)
		skip := func() any {
			if alTruthy(alHead(it)) {
				return alOr(
					(!(xaAvlGet(nm, tmap) == nil)),
					func() any {
						return xaStrIn(
							nm,
							"i64",
							"f64",
							"bool",
							"str",
							"sym",
							"any",
							"vec",
							"list",
							"map",
							"pair",
							"pvec",
							"slice",
							"fn",
						)
					},
				)
			} else {
				return alOr(
					(!(xaAvlGet(nm, hmap) == nil)),
					func() any {
						return alOr((!(xaAvlGet(nm, mmap) == nil)), func() any { return xaXaoSpecialFormP(nm) })
					},
				)
			}
		}()
		return xaXaoCollectTodoExtRefs(
			alTail(todo),
			hmap,
			tmap,
			mmap,
			func() any { if alTruthy(skip) { return acc }; return xaAvlPut(nm, true, acc) }(),
		)
	}
}

// Record all non-local evaluated and ADT/type-pattern references across a macro unit's reachable local helpers.
func xaXaoCollectHelpersExtRefs(helpers any, hmap any, tmap any, mmap any, acc any) any {
	if (helpers == nil) {
		if (acc == nil) {
			return nil
		} else {
			return xaAvlKeysStk([]any{acc}, nil)
		}
	} else {
		hf := alTail(alHead(helpers))
		hhd := func() any { if (pairp(hf) && symbolp(alHead(hf))) { return stringDowncase(alStr(alHead(hf))) }; return "" }()
		isDef := (alEqual(hhd, "def") ||
			alEqual(hhd, "defun") ||
			alEqual(hhd, "def-") ||
			alEqual(hhd, "defun-local"))
		hbody := func() any { if alTruthy(isDef) { return nth(4, xaSplitDefunSig(alTail(alTail(alTail(hf))))) }; return nil }()
		hlex := func() any { if alTruthy(isDef) { return xaUmacBindPsAvl(nth(2, hf), nil) }; return nil }()
		hsyms0 := func() any { if alTruthy(isDef) { return xaUmacTagValSyms(xaUmacScanEvalSyms(xaUmacPushLexList(hbody, hlex, nil), nil), nil) }; return nil }()
		hsyms := xaRevPrepend(xaXaoTaggedExtraSyms(hf, hmap), hsyms0)
		acc1 := xaXaoCollectTodoExtRefs(hsyms, hmap, tmap, mmap, acc)
		acc2 := func() any { if alTruthy(isDef) { return xaXaoPutTypeExtSyms(xaUmacAllSymsLoop([]any{hbody}, nil), hmap, tmap, acc1) }; return acc1 }()
		return xaXaoCollectHelpersExtRefs(alTail(helpers), hmap, tmap, mmap, acc2)
	}
}

// Extract one unit's cached prelude slice `(xao-unit-pre types mods has-exp-mac self-items need-full-pre pub-defs ext-refs)`
// for incremental per-unit prelude assembly in `alien-link`.
// !caps: !jit
func xaXaoUnitPreludeSlice(uforms any, uidStr any) any {
	u0 := xaNormVecLits(uforms)
	_chk1 := xaCheckNoInternalSymsOnly(u0)
	_chk2 := xaModChkNestedModimp(u0)
	_chk3 := xaUmacChkNoXamPreOnly(u0)
	typesAvl := xaModPrescanTypes(u0, nil)
	types := func() any { if (typesAvl == nil) { return nil }; return xaXaoPreTypeEntries(xaAvlKeysStk([]any{typesAvl}, nil), typesAvl, nil) }()
	hasm := xaModHasFormsP(u0)
	mods := func() any { if alTruthy(hasm) { return xaXaoModMetasToEntries(alHead(xaModUnitIface(u0, nil)), nil) }; return nil }()
	pubDefs := xaXaoCollectPubDefs(u0, nil)
	if (xaUmacHasDefmacroP(u0) == nil) {
		return []any{[]any{alSym("xao-unit-pre"), types, mods, nil, nil, nil, pubDefs, nil}}
	} else if (xaXaoUnitHasExpMacP(u0) == nil) {
		pr := xaXaoPrivMacExtRefs(u0, typesAvl)
		return []any{[]any{alSym("xao-unit-pre"), types, mods, nil, nil, alTail(pr), pubDefs, alHead(pr)}}
	} else if alTruthy(xaXaoUnitHasImportP(u0)) {
		return []any{[]any{alSym("xao-unit-pre"), types, mods, true, nil, true, pubDefs, nil}}
	} else {
		uid := xaXaoParseUid(uidStr)
		p1 := xaXaoPass1Units([]any{u0}, uid, nil, nil, typesAvl, nil)
		p2 := xaXaoPass2Units(alTail(p1), alHead(p1), nil, nil, nil, nil, alCons(nil, nil), nil)
		tmacs0 := nth(0, p2)
		hmap := nth(1, p2)
		tmap := nth(2, p2)
		pubRaw := alTail(nth(3, p2))
		if (tmacs0 == nil) {
			pmr := func() any { if alTruthy(hasm) { return xaXaoPrivMacExtRefs(u0, typesAvl) }; return alCons(nil, nil) }()
			return []any{[]any{alSym("xao-unit-pre"), types, mods, nil, nil, alTail(pmr), pubDefs, alHead(pmr)}}
		} else if (!(xaXaoMacgenSet(tmacs0, nil) == nil)) {
			return []any{[]any{alSym("xao-unit-pre"), types, mods, true, nil, true, pubDefs, nil}}
		} else {
			pmr := func() any { if alTruthy(hasm) { return xaXaoPrivMacExtRefs(u0, typesAvl) }; return alCons(nil, nil) }()
			mmap0 := xaXaoIndexMacMap(tmacs0, nil)
			todo0 := xaXaoSeedMacSyms(tmacs0, hmap, tmap, nil)
			rr0 := xaXaoReachAllExt(
				todo0,
				hmap,
				tmap,
				mmap0,
				alCons(nil, nil),
				alCons(nil, nil),
				nil,
				nil,
				nil,
				alHead(p1),
			)
			helpers0 := alHead(rr0)
			ext0 := xaXaoCollectMacTypeExtRefs(tmacs0, hmap, tmap, alTail(rr0))
			extRefs := xaAppendFast(xaXaoCollectHelpersExtRefs(helpers0, hmap, tmap, mmap0, ext0), alHead(pmr))
			pal := xaXaoCollectPubAliases(helpers0, pubRaw, nil, nil)
			items := xaXaoWrapPreItems(xaAppendFast(helpers0, tmacs0), nil)
			if alTruthy(alTail(pmr)) {
				return []any{[]any{alSym("xao-unit-pre"), types, mods, true, nil, true, pubDefs, nil}}
			} else {
				return []any{
					[]any{
						alSym("xao-unit-pre"),
						types,
						mods,
						true,
						xaAppendFast(items, alTail(pal)),
						nil,
						pubDefs,
						extRefs,
					},
				}
			}
		}
	}
}

