// [Alien pure view (go) | 224 fns, 0 structs | 0 effectful]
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

// True when outlined shadow-frame prologue/epilogue helpers may be emitted strictly as a matched pair.
// Disabled for functions with catch/try handlers (`has-hnd`) so `$fp`/`tprev` always use local-based restoration.
func xaBeWasmOutlinedFrameP(fx any, mc any) any {
	ng := alGet(fx, "noguard")
	return ((!(alTruthy(alGet(fx, "has-hnd")))) &&
		(!(xaBeWasmFnInfo("__wasm_epi", mc) == nil)) &&
		(!(xaBeWasmFnInfo("__wasm_epi1", mc) == nil)) &&
		(!(xaBeWasmFnInfo(
			func() any { if alTruthy(ng) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
			mc,
		) == nil)) &&
		(!(xaBeWasmFnInfo(
			func() any { if alTruthy(ng) { return "__wasm_pro0_ng" }; return "__wasm_pro0" }(),
			mc,
		) == nil)))
}

// Emit the frame epilogue (`$ssp += nat` for `ssp-only`, `__wasm_epi` for outlined frames, else inline restore).
func xaBeWasmEpi(fx any, mc any, acc any) any {
	if (!(alTruthy(alGet(fx, "framed")))) {
		return acc
	} else if alTruthy(alGet(fx, "ssp-only")) {
		nat := alGet(fx, "nat")
		f384 := alGet(fx, "ssp384")
		cmp := xaBeWasmO(mc, "compact")
		useOut := alOr(cmp, func() any { return (alGet(fx, "nb") > 8) })
		e384 := func() any { if (alTruthy(useOut) && alTruthy(f384)) { return xaBeWasmFnInfo("__wasm_epi_ssp384", mc) }; return nil }()
		es := func() any { if (alTruthy(cmp) && (e384 == nil)) { return xaBeWasmFnInfo("__wasm_epi_ssp", mc) }; return nil }()
		if (!(e384 == nil)) {
			return xaObjWasmCall(nth(0, e384), acc)
		} else if (!(es == nil)) {
			return xaBeWasmAsm(acc, i32(nat), call(nth(0, es)))
		} else {
			return xaBeWasmAsm(
				acc,
				gget(xaBeWasmGSsp()),
				i64(func() any { if alTruthy(f384) { return 384 }; return nat }()),
				op(124),
				gset(xaBeWasmGSsp()),
			)
		}
	} else if alTruthy(xaBeWasmOutlinedFrameP(fx, mc)) {
		return xaObjWasmCall(nth(0, xaBeWasmFnInfo("__wasm_epi", mc)), acc)
	} else {
		a1 := xaBeWasmAsm(
			acc,
			lget(alGet(fx, "tprev")),
			gset(xaBeWasmGFp()),
			lget(alGet(fx, "tsb")),
			op(173),
			i64(alWrap((8 * alWrap((alGet(fx, "N") + 2))))),
			op(124),
			gset(xaBeWasmGSsp()),
		)
		if alTruthy(xaBeWasmO(mc, "compact")) {
			return xaBeWasmSyncTsbFromFp(alGet(fx, "ti"), a1)
		} else {
			return a1
		}
	}
}

// True when runtime callee `nm` is a non-recursive fatal error leaf (bounded one-shot exit depth, safe for `noframe-nat`).
// local
func xaBeWasmNfFatalRtP(nm any) any {
	return (alEqual(nm, "rt_err_i64_val") ||
		alEqual(nm, "rt_err_not_num") ||
		alEqual(nm, "rt_err_type") ||
		alEqual(nm, "rt_err_pair") ||
		alEqual(nm, "rt_wasm_error_str"))
}

// Scan instructions of one block for acyclic bounded-depth `noframe-nat` analysis: tracks `(all-bad all-cs hot-bad hot-cs)`.
// Under `cold-wrap`, safepoints in `(attrs cold)` blocks push their own `__wasm_pro`, so they are excluded from `hot-cs`.
func xaBeWasmNfScanInsts(insts any, i any, n any, coldP any, known any, nogc any, ab any, ac any, hb any, hc any) any {
	if (i >= n) {
		return []any{ab, ac, hb, hc}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (!alTruthy(xaBeWasmCallOpP(op))) {
			return xaBeWasmNfScanInsts(insts, alWrap((i + 1)), n, coldP, known, nogc, ab, ac, hb, hc)
		} else {
			dirP := (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt"))
			nm := func() any { if alTruthy(dirP) { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
			rtLeaf := alAnd(
				alEqual(op, "call.rt"),
				func() any {
					return alAnd(
						stringp(nm),
						func() any {
							return alOr(xaBeWasmRtNogcP(nm), func() any { return xaBeWasmNfFatalRtP(nm) })
						},
					)
				},
			)
			knownP := alAnd(dirP, func() any { return (stringp(nm) && (!(alGet(known, nm) == nil))) })
			cwrapSp := alAnd(coldP, func() any { return xaBeWasmSafepointP(ins, nogc) })
			ab1 := alOr(ab, func() any { return ((!alTruthy(rtLeaf)) && (!alTruthy(knownP))) })
			ac1 := func() any { if (alTruthy(knownP) && (!alTruthy(rtLeaf))) { return alCons(nm, ac) }; return ac }()
			hb1 := func() any { if alTruthy(cwrapSp) { return hb }; return alOr(hb, func() any { return ((!alTruthy(rtLeaf)) && (!alTruthy(knownP))) }) }()
			hc1 := func() any { if (alTruthy(cwrapSp) || alTruthy(rtLeaf) || (!alTruthy(knownP))) { return hc }; return alCons(nm, hc) }()
			return xaBeWasmNfScanInsts(insts, alWrap((i + 1)), n, coldP, known, nogc, ab1, ac1, hb1, hc1)
		}
	}
}

// Scan one terminator for `xa-be-wasm-noframe-nat-set`: tracks `(all-bad all-cs hot-bad hot-cs tail-cs)`.
// Any tailcall lowered to `call` + `return` (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, or
// variadic callee) grows the native stack and goes into `all-cs`/`hot-cs`; true `return_call` edges go into `tail-cs`.
func xaBeWasmNfScanTerm(tm any, fnRes any, noTcP any, mc any, known any, ab any, ac any, hb any, hc any, tc any) any {
	if (tm == nil) {
		return []any{ab, ac, hb, hc, tc}
	} else {
		op := alStr(xaAirTermOp(tm))
		if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			nm := xaAirVCalleeName(xaAirTermArgs(tm))
			rtLeaf := alAnd(
				alEqual(op, "tailcall.rt"),
				func() any {
					return alAnd(stringp(nm), func() any { return xaBeWasmRtNogcP(nm) })
				},
			)
			knownP := (stringp(nm) && (!(alGet(known, nm) == nil)))
			bad := ((!alTruthy(rtLeaf)) && (!alTruthy(knownP)))
			info := func() any { if stringp(nm) { return xaBeWasmFnInfo(nm, mc) }; return nil }()
			tg := xaBeWasmRetguard(xaAirTermAttrs(tm))
			realTc := ((!alTruthy(noTcP)) &&
				(!(info == nil)) &&
				(tg == nil) &&
				alEqual(fnRes, xaBeWasmInfoRvts(info)) &&
				(!(alTruthy(xaBeWasmVariadicP(nm, mc)))))
			if (!alTruthy(realTc)) {
				ac1 := func() any { if (alTruthy(knownP) && (!alTruthy(rtLeaf))) { return alCons(nm, ac) }; return ac }()
				hc1 := func() any { if (alTruthy(knownP) && (!alTruthy(rtLeaf))) { return alCons(nm, hc) }; return hc }()
				return []any{alOr(ab, func() any { return bad }), ac1, alOr(hb, func() any { return bad }), hc1, tc}
			} else {
				tc1 := func() any { if (alTruthy(knownP) && (!alTruthy(rtLeaf))) { return alCons(nm, tc) }; return tc }()
				return []any{alOr(ab, func() any { return bad }), ac, alOr(hb, func() any { return bad }), hc, tc1}
			}
		} else if alEqual(op, "tailcall.clo") {
			return []any{true, ac, true, hc, tc}
		} else {
			return []any{ab, ac, hb, hc, tc}
		}
	}
}

// Scan all blocks of one function for `xa-be-wasm-noframe-nat-set`.
func xaBeWasmNfScanBlks(blks any, i any, n any, fnRes any, noTcP any, mc any, known any, nogc any, ab any, ac any, hb any, hc any, tc any) any {
	if (i >= n) {
		return []any{ab, ac, hb, hc, tc}
	} else {
		b := xaAirVBlkAt(blks, i)
		coldP := xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")
		insts := xaAirBlkInsts(b)
		r1 := xaBeWasmNfScanInsts(insts, 0, xaAirVNinsts(insts), coldP, known, nogc, ab, ac, hb, hc)
		r2 := xaBeWasmNfScanTerm(
			xaAirBlkTerm(b),
			fnRes,
			noTcP,
			mc,
			known,
			nth(0, r1),
			nth(1, r1),
			nth(2, r1),
			nth(3, r1),
			tc,
		)
		return xaBeWasmNfScanBlks(
			blks,
			alWrap((i + 1)),
			n,
			fnRes,
			noTcP,
			mc,
			known,
			nogc,
			nth(0, r2),
			nth(1, r2),
			nth(2, r2),
			nth(3, r2),
			nth(4, r2),
		)
	}
}

// Build per-function call-depth summaries `(name all-bad all-cs hot-bad hot-cs tail-cs)` across `fns`.
func xaBeWasmNfSummaries(fns any, known any, nogc any, noTcP any, mc any, acc any) any {
	if (fns == nil) {
		return acc
	} else {
		f := alHead(fns)
		fnm := xaAirFnName(f)
		info := func() any { if (alGet(mc, "fns") == nil) { return nil }; return xaBeWasmFnInfo(fnm, mc) }()
		fnRes := func() any { if (info == nil) { return xaBeWasmResVts(xaAirFnRets(f)) }; return xaBeWasmInfoRvts(info) }()
		blks := xaAirFnBlocks(f)
		r := xaBeWasmNfScanBlks(
			blks,
			0,
			xaAirVNblks(blks),
			fnRes,
			noTcP,
			mc,
			known,
			nogc,
			nil,
			nil,
			nil,
			nil,
			nil,
		)
		return xaBeWasmNfSummaries(alTail(fns), known, nogc, noTcP, mc, alCons(alCons(fnm, r), acc))
	}
}

// True when every callee name in `cs` is present in set `prev`.
func xaBeWasmNfAllInP(cs any, prev any) any {
	if (cs == nil) {
		return true
	} else if (alGet(prev, alHead(cs)) == nil) {
		return nil
	} else {
		return xaBeWasmNfAllInP(alTail(cs), prev)
	}
}

// Build reverse tail-call adjacency map `callee -> (callers ...)` from summaries `sums`.
func xaBeWasmNfTailRev(sums any, rev any) any {
	if (sums == nil) {
		return rev
	} else {
		s := alHead(sums)
		return xaBeWasmNfTailRev(alTail(sums), xaBeWasmGcAddCallers(nth(5, s), nth(0, s), rev))
	}
}

// Collect summary names absent from candidate set `cand` as worklist seeds for tail-closure pruning.
func xaBeWasmNfOutsideSeeds(sums any, cand any, acc any) any {
	if (sums == nil) {
		return acc
	} else {
		nm := nth(0, alHead(sums))
		return xaBeWasmNfOutsideSeeds(
			alTail(sums),
			cand,
			func() any { if (alGet(cand, nm) == nil) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Greatest-fixpoint tail closure of `cand`: removes every function that can reach a node outside `cand` via
// zero-weight tail-call edges (rejecting mixed `call` + `return_call` cycles like `F -> call G -> return_call F`).
func xaBeWasmNfTailClose(sums any, cand any, tailRev any) any {
	seeds := xaBeWasmNfOutsideSeeds(sums, cand, nil)
	bad := xaBeWasmGcClose(seeds, tailRev, map[any]any{})
	return xaBeWasmNfKeepNotBad(sums, bad, map[any]any{})
}

// Keep every summary name in `sums` absent from pruned set `bad`.
func xaBeWasmNfKeepNotBad(sums any, bad any, acc any) any {
	if (sums == nil) {
		return acc
	} else {
		nm := nth(0, alHead(sums))
		return xaBeWasmNfKeepNotBad(
			alTail(sums),
			bad,
			func() any { if (alGet(bad, nm) == nil) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// One bottom-up bounded-depth step (`use-hot` selects hot-only non-tail edges for `cold-wrap`), closed under tail edges.
func xaBeWasmNfStep(sums any, prev any, useHot any, tailRev any) any {
	return xaBeWasmNfTailClose(sums, xaBeWasmNfStepRaw(sums, prev, useHot, map[any]any{}), tailRev)
}

// Raw local depth check before tail-edge closure.
func xaBeWasmNfStepRaw(sums any, prev any, useHot any, acc any) any {
	if (sums == nil) {
		return acc
	} else {
		s := alHead(sums)
		nm := nth(0, s)
		bad := func() any { if alTruthy(useHot) { return nth(3, s) }; return nth(1, s) }()
		cs := func() any { if alTruthy(useHot) { return nth(4, s) }; return nth(2, s) }()
		return xaBeWasmNfStepRaw(
			alTail(sums),
			prev,
			useHot,
			func() any { if ((!alTruthy(bad)) && alTruthy(xaBeWasmNfAllInP(cs, prev))) { return alPut(acc, nm, true) }; return acc }(),
		)
	}
}

// Inter-procedural acyclic bounded-depth non-tail call sets `(hot-d0 hot-d2 all-d2)` for Wasm32 shadow-frame
// elision (with zero-weight tail-edge closure so mixed call/tailcall cycles keep frames): `all-d2` needs zero
// `nat` reserve when `K=S=R=0`; `hot-d0` (zero hot calls) and `hot-d2` (depth `<= 2`) enable cold-only shrink-wrap.
func xaBeWasmNoframeNatSet(fns any, nogc any, mc any) any {
	known := xaBeWasmFnNameSet(fns, map[any]any{})
	noTcP := xaBeWasmO(mc, "no-tail-call")
	sums := xaBeWasmNfSummaries(fns, known, nogc, noTcP, mc, nil)
	trev := xaBeWasmNfTailRev(sums, map[any]any{})
	d0 := xaBeWasmNfStep(sums, map[any]any{}, nil, trev)
	d1 := xaBeWasmNfStep(sums, d0, nil, trev)
	d2 := xaBeWasmNfStep(sums, d1, nil, trev)
	hd0 := xaBeWasmNfStep(sums, map[any]any{}, true, trev)
	hd2 := xaBeWasmNfStep(sums, d1, true, trev)
	return []any{hd0, hd2, d2}
}

// True when no instruction in `insts` is a safepoint under `nogc`.
func xaBeWasmInstsNoSpP(insts any, i any, n any, nogc any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xaBeWasmSafepointP(xaAirVInstAt(insts, i), nogc)) {
		return nil
	} else {
		return xaBeWasmInstsNoSpP(insts, alWrap((i + 1)), n, nogc)
	}
}

// True when every safepoint in `blks` lies inside an `(attrs cold)` block and no terminator has a ret-guard or
// `tailcall.clo` (safe to shrink-wrap `__wasm_pro` / `__wasm_epi` strictly around cold safepoint instructions).
func xaBeWasmAllSpColdP(blks any, i any, n any, nogc any) any {
	if (i >= n) {
		return true
	} else {
		b := xaAirVBlkAt(blks, i)
		coldP := xaAirVHasAttrP(xaAirBlkAttrs(b), "cold")
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		tmBad := ((!(tm == nil)) &&
			(alEqual(top, "tailcall.clo") || (!(xaBeWasmRetguard(xaAirTermAttrs(tm)) == nil))))
		insts := xaAirBlkInsts(b)
		if alTruthy(tmBad) {
			return nil
		} else if ((!alTruthy(coldP)) && (!(alTruthy(xaBeWasmInstsNoSpP(insts, 0, xaAirVNinsts(insts), nogc))))) {
			return nil
		} else {
			return xaBeWasmAllSpColdP(blks, alWrap((i + 1)), n, nogc)
		}
	}
}

// Emit the frame prologue via outlined `__wasm_pro0` (strictly N=0, R=0, tot=16) or `__wasm_pro`, paired with epilogue.
func xaBeWasmPro(fx any, mc any, acc any) any {
	if (!(alTruthy(alGet(fx, "framed")))) {
		return acc
	} else {
		n := alGet(fx, "N")
		rb := alGet(fx, "R")
		tot := alWrap((alWrap((8 * alWrap((n + 2)))) + rb))
		ng := alGet(fx, "noguard")
		outP := xaBeWasmOutlinedFrameP(fx, mc)
		if (alTruthy(outP) && (n == 0) && (rb == 0)) {
			_chk := func() any { if (tot == 16) { return true }; return func() any { panic("xa-be-wasm: __wasm_pro0 requires tot == 16") }() }()
			return xaObjWasmCall(
				nth(
					0,
					xaBeWasmFnInfo(
						func() any { if alTruthy(ng) { return "__wasm_pro0_ng" }; return "__wasm_pro0" }(),
						mc,
					),
				),
				acc,
			)
		} else if (alTruthy(outP) && alTruthy(alGet(fx, "ssp-only")) && alTruthy(alGet(fx, "ssp384"))) {
			return xaObjWasmCall(
				nth(
					0,
					xaBeWasmFnInfo(
						func() any { if alTruthy(ng) { return "__wasm_pro_ssp384_ng" }; return "__wasm_pro_ssp384" }(),
						mc,
					),
				),
				acc,
			)
		} else if (alTruthy(outP) && alTruthy(alGet(fx, "ssp-only"))) {
			return xaBeWasmAsm(
				acc,
				i32(alGet(fx, "nat")),
				call(
					nth(
						0,
						xaBeWasmFnInfo(
							func() any { if alTruthy(ng) { return "__wasm_pro_nat_ng" }; return "__wasm_pro_nat" }(),
							mc,
						),
					),
				),
			)
		} else if alTruthy(outP) {
			pinfo := xaBeWasmFnInfo(
				func() any { if alTruthy(ng) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
				mc,
			)
			a0 := xaBeWasmAsm(acc, i32(rb), i32(n), call(nth(0, pinfo)))
			if ((rb > 0) && (alLen(alGet(fx, "alloca")) > 0)) {
				return xaBeWasmAsm(a0, ltee(alGet(fx, "tsb")), i32(rb), op(107), lset(alGet(fx, "tlow")))
			} else {
				return xaObjWasmLocalSet(alGet(fx, "tsb"), a0)
			}
		} else {
			ta := alGet(fx, "ta")
			lim := func() any { if alTruthy(ng) { return xaBeWasmShadowLoMc(mc) }; return xaBeWasmShadowSoftMc(mc) }()
			err := xaBeWasmFidx(
				func() any { if alTruthy(ng) { return "rt_wasm_stack_trap" }; return "rt_sb_stack_err" }(),
				mc,
			)
			a0 := xaBeWasmAsm(
				acc,
				gget(xaBeWasmGSsp()),
				i64(tot),
				op(125),
				ltee(ta),
				i64(lim),
				op(83),
				if_(64),
				call(err),
				unreach(),
				end(),
				lget(ta),
				op(167),
				lset(alGet(fx, "tlow")),
				lget(ta),
				i64(rb),
				op(124),
				op(167),
				lset(alGet(fx, "tsb")),
				gget(xaBeWasmGFp()),
				lset(alGet(fx, "tprev")),
				lget(alGet(fx, "tsb")),
				lget(alGet(fx, "tprev")),
				mem(55, 3, alWrap((8 * alWrap((n + 1))))),
				lget(alGet(fx, "tsb")),
				i64(n),
				mem(55, 3, alWrap((8 * n))),
			)
			a1 := func() any { if (n > 0) { return xaBeWasmAsm(a0, lget(alGet(fx, "tsb")), i32(0), i32(alWrap((8 * n))), mfill()) }; return a0 }()
			__th_1 := a1
			__th_2 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_1)
			__th_3 := xaObjWasmOp(173, __th_2)
			__th_4 := xaObjWasmI64Const(alWrap((8 * alWrap((n + 1)))), __th_3)
			__th_5 := xaObjWasmOp(124, __th_4)
			__th_6 := xaObjWasmGlobalSet(xaBeWasmGFp(), __th_5)
			__th_7 := xaObjWasmLocalGet(ta, __th_6)
			return xaObjWasmGlobalSet(xaBeWasmGSsp(), __th_7)
		}
	}
}

// Index of an edge target in the emitted block order.
func xaBeWasmEdgeIdx(bref any, fx any) any {
	return alGet(alGet(fx, "bidx"), xaAirVOpArg1(bref))
}

// Number of structured labels already closed upon entering b.
func xaBeWasmLabelLevel(fx any, b any) any {
	return alGet(alGet(fx, "label-levels"), b)
}

// Translate a forward edge into its Wasm label depth, using `lstack` under structured CFG or failing closed.
func xaBeWasmFwdDepth(bi any, j any, d any, fx any) any {
	ls := alGet(fx, "lstack")
	if (!(ls == nil)) {
		return xaBeWasmScfgDepth(alSym("blk"), j, d, ls)
	} else {
		level := xaBeWasmLabelLevel(fx, j)
		if (level <= xaBeWasmLabelLevel(fx, alWrap((j - 1)))) {
			panic("xa-be-wasm: missing forward branch label")
		} else {
			return alWrap((alWrap((alWrap((level - xaBeWasmLabelLevel(fx, bi))) - 1)) + d))
		}
	}
}

// Emit the copy of an edge (sequential direct stores when conflict-free, else parallel stack copy).
func xaBeWasmEdgeCopy(bref any, j any, fx any, mc any, acc any) any {
	return xaBeWasmEdgeCopyOpt(xaAirVOpArg2(bref), alGet(alGet(fx, "bparams"), j), fx, mc, acc)
}

// Assign block-parameter locals and branch, omitting the jump on a top-level fallthrough.
func xaBeWasmEdge(bref any, bi any, d any, fx any, mc any, acc any) any {
	j := xaBeWasmEdgeIdx(bref, fx)
	r := xaBeWasmEdgeCopy(bref, j, fx, mc, acc)
	a1 := alHead(r)
	return alCons(func() any {
		if ((j == alWrap((bi + 1))) && (d == 0)) {
			return a1
		} else if (j > bi) {
			return xaObjWasmBr(xaBeWasmFwdDepth(bi, j, d, fx), a1)
		} else {
			return xaBeWasmBackEdge(bi, j, d, fx, a1)
		}
	}(), alTail(r))
}

// Jump back to the enclosing Wasm loop directly under structured CFG, or via `$tpc` dispatch for irreducible CFGs.
func xaBeWasmBackEdge(bi any, j any, d any, fx any, acc any) any {
	ls := alGet(fx, "lstack")
	if (!(ls == nil)) {
		return xaObjWasmBr(xaBeWasmScfgDepth(alSym("loop"), j, d, ls), acc)
	} else {
		route := alGet(fx, "dispatch")
		a1 := func() any { if (route == nil) { return acc }; return xaObjWasmLocalSet(alGet(fx, "tpc"), xaObjWasmI32Const(alGet(route, j), acc)) }()
		depth := alWrap((alGet(fx, "nlabels") - xaBeWasmLabelLevel(fx, bi)))
		return xaObjWasmBr(alWrap((depth + d)), a1)
	}
}

// Push edge arguments converted to the target parameters' valtypes.
func xaBeWasmEdgePush(eargs any, params any, fx any, mc any, acc any) any {
	if ((eargs == nil) && (params == nil)) {
		return alCons(acc, mc)
	} else if ((eargs == nil) || (params == nil)) {
		panic(alCat("xa-be-wasm: block argument count mismatch in ", alStr(alGet(fx, "name"))))
	} else {
		r := xaBeWasmOp(alHead(eargs), xaBeWasmLvt(alHead(params), fx), nil, fx, mc, acc)
		return xaBeWasmEdgePush(alTail(eargs), alTail(params), fx, alTail(r), alHead(r))
	}
}

// Pop edge values into the target parameter locals or shadow slots (reverse order).
func xaBeWasmEdgePop(rparams any, fx any, acc any) any {
	if (rparams == nil) {
		return acc
	} else {
		nm := alHead(rparams)
		srm := alGet(fx, "slot-res")
		sk := func() any { if (srm == nil) { return nil }; return alGet(srm, nm) }()
		if (!(sk == nil)) {
			wm := alGet(fx, "wslot-m")
			wf := func() any { if (wm == nil) { return nil }; return alGet(wm, sk) }()
			return xaBeWasmEdgePop(
				alTail(rparams),
				fx,
				func() any {
					if (!(wf == nil)) {
						return xaObjWasmCall(wf, acc)
					} else {
						ta := alGet(fx, "ta")
						__th_1 := acc
						__th_2 := xaObjWasmLocalSet(ta, __th_1)
						__th_3 := xaObjWasmLocalGet(alGet(fx, "tsb"), __th_2)
						__th_4 := xaObjWasmLocalGet(ta, __th_3)
						return xaObjWasmMem(55, 3, alWrap((8 * sk)), __th_4)
					}
				}(),
			)
		} else {
			return xaBeWasmEdgePop(alTail(rparams), fx, xaObjWasmLocalSet(xaBeWasmLoc(nm, fx), acc))
		}
	}
}

// A no-argument forward non-fallthrough edge (or structured back-edge) can branch on i32 directly via `br_if`.
func xaBeWasmBrifP(bref any, bi any, fx any) any {
	j := xaBeWasmEdgeIdx(bref, fx)
	return ((xaAirVOpArg2(bref) == nil) &&
		((j > alWrap((bi + 1))) || ((!(alGet(fx, "lstack") == nil)) && (j <= bi))))
}

// Emit `br_if` to the compact label of a no-argument forward edge or structured loop header.
func xaBeWasmBrif(bref any, bi any, d any, fx any, acc any) any {
	j := xaBeWasmEdgeIdx(bref, fx)
	if (j <= bi) {
		return xaObjWasmBrIf(xaBeWasmScfgDepth(alSym("loop"), j, d, alGet(fx, "lstack")), acc)
	} else {
		return xaObjWasmBrIf(xaBeWasmFwdDepth(bi, j, d, fx), acc)
	}
}

// An edge to the next emitted block can fall through after assigning its arguments.
func xaBeWasmFallP(bref any, bi any, fx any) any {
	return (xaBeWasmEdgeIdx(bref, fx) == alWrap((bi + 1)))
}

// Emit a conditional arm, treating the immediate successor as fallthrough out of the `if`.
func xaBeWasmBrArm(bref any, bi any, d any, fx any, mc any, acc any) any {
	if alTruthy(xaBeWasmFallP(bref, bi, fx)) {
		return xaBeWasmEdgeCopy(bref, alWrap((bi + 1)), fx, mc, acc)
	} else {
		return xaBeWasmEdge(bref, bi, d, fx, mc, acc)
	}
}

// Emit a top-level conditional terminator, folding same-target `select`, negated treed comparisons, and `br_if` polarity.
func xaBeWasmEmitBr(args any, bi any, fx any, mc any, acc any) any {
	c0 := nth(0, args)
	bt := nth(1, args)
	bf := nth(2, args)
	sel := xaBeWasmEmitBrSelect(c0, bt, bf, bi, fx, mc, acc)
	if (!(sel == nil)) {
		return sel
	} else {
		tf := xaBeWasmFallP(bt, bi, fx)
		ff := xaBeWasmFallP(bf, bi, fx)
		btBi := xaBeWasmBrifP(bt, bi, fx)
		bfBi := xaBeWasmBrifP(bf, bi, fx)
		if (alTruthy(btBi) && alTruthy(bfBi) && alTruthy(xaBeWasmBrPreferInvP(c0, fx))) {
			r0 := xaBeWasmPushBrCond(c0, true, fx, mc, acc)
			return xaBeWasmEdge(bt, bi, 0, fx, alTail(r0), xaBeWasmBrif(bf, bi, 0, fx, alHead(r0)))
		} else if alTruthy(btBi) {
			r0 := xaBeWasmPushBrCond(c0, nil, fx, mc, acc)
			return xaBeWasmEdge(bf, bi, 0, fx, alTail(r0), xaBeWasmBrif(bt, bi, 0, fx, alHead(r0)))
		} else if alTruthy(bfBi) {
			r0 := xaBeWasmPushBrCond(c0, true, fx, mc, acc)
			return xaBeWasmEdge(bt, bi, 0, fx, alTail(r0), xaBeWasmBrif(bf, bi, 0, fx, alHead(r0)))
		} else if (alTruthy(ff) && (xaAirVOpArg2(bf) == nil)) {
			r0 := xaBeWasmPushBrCond(c0, nil, fx, mc, acc)
			r1 := xaBeWasmBrArm(bt, bi, 1, fx, alTail(r0), xaObjWasmIf(64, alHead(r0)))
			return alCons(xaObjWasmEnd(alHead(r1)), alTail(r1))
		} else if (alTruthy(tf) && (xaAirVOpArg2(bt) == nil)) {
			r0 := xaBeWasmPushBrCond(c0, true, fx, mc, acc)
			r1 := xaBeWasmBrArm(bf, bi, 1, fx, alTail(r0), xaObjWasmIf(64, alHead(r0)))
			return alCons(xaObjWasmEnd(alHead(r1)), alTail(r1))
		} else {
			r0 := xaBeWasmPushBrCond(c0, nil, fx, mc, acc)
			r1 := xaBeWasmBrArm(bt, bi, 1, fx, alTail(r0), xaObjWasmIf(64, alHead(r0)))
			r2 := xaBeWasmBrArm(bf, bi, 1, fx, alTail(r1), xaObjWasmElse(alHead(r1)))
			a1 := xaObjWasmEnd(alHead(r2))
			return alCons(func() any { if (alTruthy(tf) || alTruthy(ff)) { return a1 }; return xaObjWasmUnreachable(a1) }(), alTail(r2))
		}
	}
}

// Lower `ret vals`: primary result, extra results into $mv globals, $mvn, frame pop, return.
func xaBeWasmEmitRet(vals any, fx any, mc any, acc any) any {
	res := alGet(fx, "res")
	r0 := func() any {
		if (res == nil) {
			return alCons(acc, mc)
		} else if (vals == nil) {
			return alCons(xaBeWasmConv(126, alHead(res), xaObjWasmI64Const(7, acc)), mc)
		} else {
			return xaBeWasmOp(alHead(vals), alHead(res), nil, fx, mc, acc)
		}
	}()
	r1 := xaBeWasmRetExtra(
		func() any { if (vals == nil) { return nil }; return alTail(vals) }(),
		1,
		fx,
		alTail(r0),
		alHead(r0),
	)
	cnt := func() any { if (vals == nil) { return 1 }; return xaListLen(vals) }()
	skipMvn := alAnd(
		(cnt == 1),
		func() any {
			return alOr(
				(res == nil),
				func() any {
					return alOr(
						(alHead(res) == 124),
						func() any {
							return alOr(
								(alHead(res) == 125),
								func() any {
									return alOr(alGet(fx, "sv-nomv"), func() any { return (!(alTruthy(alGet(fx, "mvn-obs")))) })
								},
							)
						},
					)
				},
			)
		},
	)
	e1 := func() any {
		if (alTruthy(alGet(fx, "framed")) &&
			(!(alTruthy(alGet(fx, "ssp-only")))) &&
			(cnt == 1) &&
			(!alTruthy(skipMvn)) &&
			alTruthy(xaBeWasmOutlinedFrameP(fx, alTail(r1)))) {
			return xaBeWasmFnInfo("__wasm_epi1", alTail(r1))
		} else {
			return nil
		}
	}()
	if (!(e1 == nil)) {
		return alCons(xaObjWasmReturn(xaObjWasmCall(nth(0, e1), alHead(r1))), alTail(r1))
	} else if alTruthy(skipMvn) {
		return alCons(xaObjWasmReturn(xaBeWasmEpi(fx, alTail(r1), alHead(r1))), alTail(r1))
	} else {
		return alCons(func() any {
			__th_1 := alHead(r1)
			__th_2 := xaObjWasmI32Const(cnt, __th_1)
			__th_3 := xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_2)
			__th_4 := xaBeWasmEpi(fx, alTail(r1), __th_3)
			return xaObjWasmReturn(__th_4)
		}(), alTail(r1))
	}
}

// Store extra results into $mv_k (as raw 64-bit words).
func xaBeWasmRetExtra(vals any, k any, fx any, mc any, acc any) any {
	if ((vals == nil) || (k > 7)) {
		return alCons(acc, mc)
	} else {
		vt := xaBeWasmVt(xaBeWasmOpty(alHead(vals), fx))
		r := xaBeWasmOp(
			alHead(vals),
			func() any { if (vt == 124) { return 124 }; return 126 }(),
			nil,
			fx,
			mc,
			acc,
		)
		a1 := xaObjWasmGlobalSet(
			xaBeWasmGMv(k),
			func() any { if (vt == 124) { return alCons(189, alHead(r)) }; return alHead(r) }(),
		)
		return xaBeWasmRetExtra(alTail(vals), alWrap((k + 1)), fx, alTail(r), a1)
	}
}

// After a non-tail call left a primary result of valtype pvt, convert it to this function's result and return.
func xaBeWasmRetAfterCall(pvt any, fx any, mc any, acc any) any {
	res := alGet(fx, "res")
	a1 := func() any {
		if (res == nil) {
			if (pvt == nil) {
				return acc
			} else {
				return xaObjWasmDrop(acc)
			}
		} else if (pvt == nil) {
			return xaBeWasmConv(126, alHead(res), xaObjWasmI64Const(7, acc))
		} else {
			return xaBeWasmConv(pvt, alHead(res), acc)
		}
	}()
	__th_1 := a1
	__th_2 := xaBeWasmEpi(fx, mc, __th_1)
	return xaObjWasmReturn(__th_2)
}

// Retguard code for a tailcall attribute list (0 = MV truncation only, nil = none).
func xaBeWasmRetguard(attrs any) any {
	return xaBeA64RetguardCode(attrs)
}

// Tail call f: `return_call`, or `call` + `return` under --wasm-no-tail-call (hosts without the tail-call proposal).
func xaBeWasmRcall(f any, mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "no-tail-call")) {
		return xaObjWasmReturn(xaObjWasmCall(f, acc))
	} else {
		return xaObjWasmReturnCall(f, acc)
	}
}

// Tail call through the closure table at type ty: `return_call_indirect`, or `call_indirect` + `return`.
func xaBeWasmRicall(ty any, mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "no-tail-call")) {
		return xaObjWasmReturn(xaObjWasmCallIndirect(ty, acc))
	} else {
		return xaObjWasmReturnCallIndirect(ty, acc)
	}
}

// Lower tailcall / tailcall.u: wasm `return_call` (call + return under --wasm-no-tail-call) when result types
// match, else call + return.
func xaBeWasmEmitTailcall(tm any, fx any, mc any, acc any) any {
	args := xaAirTermArgs(tm)
	nm := xaAirVCalleeName(args)
	info := xaBeWasmFnInfo(nm, mc)
	_ = func() any { if (info == nil) { return func() any { panic(alCat("unsupported on wasm32: tail call to unknown function ", alStr(nm))) }() }; return true }()
	res := alGet(fx, "res")
	same := alEqual(res, xaBeWasmInfoRvts(info))
	tg := xaBeWasmRetguard(xaAirTermAttrs(tm))
	if (alTruthy(same) && (tg == nil) && (!(alTruthy(xaBeWasmVariadicP(nm, mc))))) {
		r := xaBeWasmOps(alTail(args), xaBeWasmInfoPvts(info), fx, mc, acc)
		if alTruthy(xaBeWasmO(alTail(r), "no-tail-call")) {
			return alCons(func() any {
				__th_1 := alHead(r)
				__th_2 := xaObjWasmCall(nth(0, info), __th_1)
				__th_3 := xaBeWasmEpi(fx, alTail(r), __th_2)
				return xaObjWasmReturn(__th_3)
			}(), alTail(r))
		} else {
			return alCons(xaObjWasmReturnCall(nth(0, info), xaBeWasmEpi(fx, alTail(r), alHead(r))), alTail(r))
		}
	} else {
		cr := xaBeWasmEmitCallCore(nm, alTail(args), fx, mc, acc)
		return alCons(xaBeWasmGuardRet(tg, nth(2, cr), fx, nth(1, cr), xaBeWasmCallLegacy(info, nth(0, cr))), nth(1, cr))
	}
}

// Apply an optional return guard to the call result on the stack, then return it.
func xaBeWasmGuardRet(tg any, pvt any, fx any, mc any, acc any) any {
	if ((tg == nil) || (pvt == nil)) {
		return xaBeWasmRetAfterCall(pvt, fx, mc, acc)
	} else {
		a1 := func() any {
			if (tg == 0) {
				return acc
			} else {
				__th_1 := acc
				__th_2 := xaBeWasmConv(pvt, 126, __th_1)
				__th_3 := xaObjWasmI64Const(tg, __th_2)
				return xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_wasm_retguard", mc)), __th_3)
			}
		}()
		__th_1 := a1
		__th_2 := xaObjWasmI32Const(1, __th_1)
		__th_3 := xaObjWasmGlobalSet(xaBeWasmGMvn(), __th_2)
		return xaBeWasmRetAfterCall(func() any { if (tg == 0) { return pvt }; return 126 }(), fx, mc, __th_3)
	}
}

// Stage a tail-call handoff. The thunk consumes this buffer before the next safepoint.
func xaBeWasmStageTail(args any, j any, fx any, mc any, acc any) any {
	if (args == nil) {
		return alCons(acc, mc)
	} else {
		a0 := xaBeWasmAddr32("rt_wasm_tail_argv", (8 * j), acc)
		r := xaBeWasmOp(alHead(args), 126, nil, fx, mc, a0)
		return xaBeWasmStageTail(
			alTail(args),
			alWrap((j + 1)),
			fx,
			alTail(r),
			xaObjWasmMem(55, 3, 0, alHead(r)),
		)
	}
}

// Lower tailcall.clo: true `return_call_indirect` through the uniform closure ABI, or guarded call + return.
func xaBeWasmEmitTailcallClo(tm any, fx any, mc any, acc any) any {
	args := xaAirTermArgs(tm)
	cargs := alTail(args)
	tg := xaBeWasmRetguard(xaAirTermAttrs(tm))
	argc := xaListLen(cargs)
	tailP := ((!(alTruthy(xaBeWasmO(mc, "no-tail-call")))) &&
		(tg == nil) &&
		(argc <= 1024) &&
		alEqual(alGet(fx, "res"), []any{126}))
	r1 := func() any { if alTruthy(tailP) { return xaBeWasmStageTail(cargs, 0, fx, mc, acc) }; return xaBeWasmStage(cargs, 0, fx, mc, acc) }()
	r2 := xaBeWasmCloCallee(alHead(args), argc, tailP, fx, alTail(r1), alHead(r1))
	if alTruthy(tailP) {
		return alCons(xaBeWasmRicall(xaBeWasmCloType(), alTail(r2), xaBeWasmEpi(fx, alTail(r2), alHead(r2))), alTail(r2))
	} else {
		return alCons(xaBeWasmGuardRet(tg, 126, fx, alTail(r2), xaObjWasmCallIndirect(xaBeWasmCloType(), alHead(r2))), alTail(r2))
	}
}

// Map a trap kind to its runtime error routine.
func xaBeWasmTrapFn(kind any) any {
	if alEqual(kind, "user_str") {
		return "rt_wasm_error_str"
	} else {
		return xaBeA64TrapLabel(kind)
	}
}

// Lower a block's terminator at the outer level of its structured body.
func xaBeWasmLowerTerm(tm any, bi any, fx any, mc any, acc any) any {
	op := alStr(xaAirTermOp(tm))
	args := xaAirTermArgs(tm)
	if alEqual(op, "jump") {
		return xaBeWasmEdge(alHead(args), bi, 0, fx, mc, acc)
	} else if alEqual(op, "br") {
		return xaBeWasmEmitBr(args, bi, fx, mc, acc)
	} else if alEqual(op, "switch") {
		return xaBeWasmEmitSwitch(args, bi, 0, fx, mc, acc)
	} else if alEqual(op, "ret") {
		res := alGet(fx, "res")
		if (!pairp(alTail(res))) {
			return xaBeWasmEmitRet(args, fx, mc, acc)
		} else {
			r := xaBeWasmOps(args, res, fx, mc, acc)
			return alCons(xaObjWasmReturn(xaBeWasmEpi(fx, alTail(r), alHead(r))), alTail(r))
		}
	} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
		return xaBeWasmEmitTailcall(tm, fx, mc, acc)
	} else if alEqual(op, "tailcall.rt") {
		return xaBeWasmEmitTailcall(tm, fx, mc, acc)
	} else if alEqual(op, "tailcall.clo") {
		return xaBeWasmEmitTailcallClo(tm, fx, mc, acc)
	} else if alEqual(op, "trap") {
		kind := alStr(xaAirVOpArg1(alHead(args)))
		if alEqual(kind, "user") {
			targs := alTail(args)
			r := xaBeWasmStage(targs, 0, fx, mc, acc)
			return alCons(func() any {
				__th_1 := alHead(r)
				__th_2 := xaObjWasmI64Const(xaListLen(targs), __th_1)
				__th_3 := xaBeWasmArgv32(fx, __th_2)
				__th_4 := xaObjWasmOp(173, __th_3)
				__th_5 := xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_b_error", alTail(r))), __th_4)
				return xaObjWasmUnreachable(__th_5)
			}(), alTail(r))
		} else {
			fnm := xaBeWasmTrapFn(kind)
			info := xaBeWasmFnInfo(fnm, mc)
			_ = func() any { if (info == nil) { return func() any { panic(alCat("unsupported on wasm32: trap stub ", fnm)) }() }; return true }()
			np := xaListLen(nth(1, info))
			r := xaBeWasmOps(xaBeWasmTakePad(alTail(args), np, nil), xaBeWasmInfoPvts(info), fx, mc, acc)
			a1 := xaObjWasmCall(nth(0, info), alHead(r))
			a2 := func() any { if (xaBeWasmInfoRvt(info) == nil) { return a1 }; return xaObjWasmDrop(a1) }()
			return alCons(xaObjWasmUnreachable(a2), alTail(r))
		}
	} else if alEqual(op, "unreachable") {
		return alCons(xaObjWasmUnreachable(xaObjWasmCall(nth(0, xaBeWasmFnInfo("rt_err_type", mc)), acc)), mc)
	} else {
		panic(alCat("unsupported on wasm32: AIR terminator ", op))
	}
}

// True when a switch edge `bref` has no edge args and a direct Wasm label depth (forward incl. `bi + 1`, or structured loop).
// local
func xaBeWasmSwDirectP(bref any, bi any, fx any) any {
	j := xaBeWasmEdgeIdx(bref, fx)
	return ((xaAirVOpArg2(bref) == nil) && ((j > bi) || ((!(alGet(fx, "lstack") == nil)) && (j <= bi))))
}

// Compute the Wasm branch depth of direct switch edge `bref` from block `bi` at extra nesting `d`.
// local
func xaBeWasmSwDepth(bref any, bi any, d any, fx any) any {
	j := xaBeWasmEdgeIdx(bref, fx)
	if (j <= bi) {
		return xaBeWasmScfgDepth(alSym("loop"), j, d, alGet(fx, "lstack"))
	} else {
		return xaBeWasmFwdDepth(bi, j, d, fx)
	}
}

// Scan switch arms for `br_table` eligibility: returns `(list km min-k max-k)` or nil.
// local
func xaBeWasmSwScan(arms any, valp any, bi any, fx any, km any, lo any, hi any) any {
	if (arms == nil) {
		if ((alLen(km) >= 4) &&
			(!(lo == nil)) &&
			(!(hi == nil)) &&
			((hi - lo) <= 255) &&
			((hi - lo) <= alWrap((3 * alLen(km))))) {
			return []any{km, lo, hi}
		} else {
			return nil
		}
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref := xaAirVOpArg2(arm)
		if (numberp(key) &&
			(!f64p(key)) &&
			((!alTruthy(valp)) || alTruthy(xaBeA64FixnumFits(key))) &&
			alTruthy(xaBeWasmSwDirectP(bref, bi, fx))) {
			km2 := func() any { if (alGet(km, key) == nil) { return alPut(km, key, bref) }; return km }()
			lo2 := func() any { if ((lo == nil) || (key < lo)) { return key }; return lo }()
			hi2 := func() any { if ((hi == nil) || (key > hi)) { return key }; return hi }()
			return xaBeWasmSwScan(alTail(arms), valp, bi, fx, km2, lo2, hi2)
		} else {
			return nil
		}
	}
}

// Build dense `br_table` depth list for keys `k .. hi` in order, using `def-d` for gaps.
// local
func xaBeWasmSwDepths(k any, hi any, km any, bi any, d2 any, defD any, fx any, acc any) any {
	if (k > hi) {
		return reverse(acc)
	} else {
		bref := alGet(km, k)
		dp := func() any { if (bref == nil) { return defD }; return xaBeWasmSwDepth(bref, bi, d2, fx) }()
		return xaBeWasmSwDepths((k + 1), hi, km, bi, d2, defD, fx, alCons(dp, acc))
	}
}

// Emit O(1) `br_table` dispatch for dense integer or tagged-fixnum `switch` (using `i64.rotr 3` for `val` tags).
// local
func xaBeWasmSwEmitTable(scrut any, valp any, plan any, dflt any, bi any, d any, fx any, mc any, acc any) any {
	km := nth(0, plan)
	lo := nth(1, plan)
	hi := nth(2, plan)
	span := (hi - lo)
	dirDef := xaBeWasmSwDirectP(dflt, bi, fx)
	d2 := func() any { if alTruthy(dirDef) { return d }; return alWrap((d + 1)) }()
	defD := func() any { if alTruthy(dirDef) { return xaBeWasmSwDepth(dflt, bi, d, fx) }; return 0 }()
	depths := xaBeWasmSwDepths(lo, hi, km, bi, d2, defD, fx, nil)
	ta := alGet(fx, "ta")
	a0 := func() any { if alTruthy(dirDef) { return acc }; return xaObjWasmBlock(64, acc) }()
	r0 := xaBeWasmOp(scrut, 126, nil, fx, mc, a0)
	base := func() any { if alTruthy(valp) { return (lo * 8) }; return lo }()
	a1 := func() any { if (base == 0) { return alHead(r0) }; return alCons(125, xaObjWasmI64Const(base, alHead(r0))) }()
	a2 := func() any { if alTruthy(valp) { return alCons(138, xaObjWasmI64Const(3, a1)) }; return a1 }()
	a3 := xaBeWasmAsm(
		a2,
		ltee(ta),
		i64(span),
		op(86),
		xaObjWasmBrIf(defD),
		lget(ta),
		op(167),
		xaObjWasmBrTable(depths, defD),
	)
	if alTruthy(dirDef) {
		return alCons(a3, alTail(r0))
	} else {
		return xaBeWasmEdge(dflt, bi, d, fx, alTail(r0), xaObjWasmEnd(a3))
	}
}

// Lower `switch scrut arm... default`: O(1) `br_table` for dense integer/fixnum tables, else compare chain.
func xaBeWasmEmitSwitch(args any, bi any, d any, fx any, mc any, acc any) any {
	scrut := alHead(args)
	revRest := reverse(alTail(args))
	dflt := alHead(revRest)
	arms := reverse(alTail(revRest))
	valp := alEqual(xaBeWasmOpty(scrut, fx), "val")
	plan := xaBeWasmSwScan(arms, valp, bi, fx, map[any]any{}, nil, nil)
	if (!(plan == nil)) {
		return xaBeWasmSwEmitTable(scrut, valp, plan, dflt, bi, d, fx, mc, acc)
	} else {
		return xaBeWasmSwitchArms(scrut, valp, arms, dflt, bi, d, fx, mc, acc)
	}
}

// Emit each switch arm test (direct `br_if` when arm has no edge args), then the default edge.
func xaBeWasmSwitchArms(scrut any, valp any, arms any, dflt any, bi any, d any, fx any, mc any, acc any) any {
	if (arms == nil) {
		return xaBeWasmEdge(dflt, bi, d, fx, mc, acc)
	} else {
		arm := alHead(arms)
		key := xaAirVOpArg1(arm)
		bref := xaAirVOpArg2(arm)
		r0 := xaBeWasmOp(scrut, 126, nil, fx, mc, acc)
		r1 := func() any {
			if stringp(key) {
				return xaBeWasmSymConst(key, alTail(r0), alHead(r0))
			} else if alTruthy(valp) {
				return xaBeWasmIntVal(key, alTail(r0), alHead(r0))
			} else {
				return alCons(xaObjWasmI64Const(key, alHead(r0)), alTail(r0))
			}
		}()
		if alTruthy(xaBeWasmBrifP(bref, bi, fx)) {
			return xaBeWasmSwitchArms(
				scrut,
				valp,
				alTail(arms),
				dflt,
				bi,
				d,
				fx,
				alTail(r1),
				xaBeWasmBrif(bref, bi, d, fx, alCons(81, alHead(r1))),
			)
		} else {
			r2 := xaBeWasmEdge(bref, bi, alWrap((d + 1)), fx, alTail(r1), xaObjWasmIf(64, alCons(81, alHead(r1))))
			return xaBeWasmSwitchArms(
				scrut,
				valp,
				alTail(arms),
				dflt,
				bi,
				d,
				fx,
				alTail(r2),
				xaObjWasmEnd(alHead(r2)),
			)
		}
	}
}

// Ops the lowering dispatcher implements (used by the fail-closed pre-scan).
func xaBeWasmOpSupportedP(op any) any {
	return alOr(
		alEqual(op, "h.const"),
		func() any {
			return alOr(
				alEqual(op, "h.refine"),
				func() any {
					return alOr(
						alEqual(op, "h.clo.new"),
						func() any {
							return alOr(
								alEqual(op, "h.arena.enter"),
								func() any {
									return alOr(
										alEqual(op, "h.arena.exit"),
										func() any {
											return alOr(
												alEqual(op, "h.mv.call"),
												func() any {
													return alOr(
														alEqual(op, "call"),
														func() any {
															return alOr(
																alEqual(op, "call.u"),
																func() any {
																	return alOr(
																		alEqual(op, "call.rt"),
																		func() any {
																			return alOr(
																				alEqual(op, "call.clo"),
																				func() any {
																					return alOr(
																						alEqual(op, "call.ext"),
																						func() any {
																							return alOr(
																								alEqual(op, "call.ext.raw"),
																								func() any {
																									return alOr(
																										alEqual(op, "v.load"),
																										func() any {
																											return alOr(
																												alEqual(op, "v.store"),
																												func() any {
																													return alOr(
																														alEqual(op, "v.zeroupper"),
																														func() any {
																															return alOr(
																																xaBeWasmSimdOpP(op),
																																func() any {
																																	return ((alLen(op) >= 2) &&
																																		alEqual(alSub(op, 0, 2), "l.") &&
																																		(!(xaAirOpInfo(op) == nil)) &&
																																		(!(alEqual(op, "l.alloca.dyn"))) &&
																																		(!(alEqual(op, "l.load.vol"))) &&
																																		(!(alEqual(op, "l.store.vol"))) &&
																																		(!(alEqual(op, "l.isa"))))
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

// Return an "unsupported on wasm32" message for the first unsupported construct of a function, or nil.
func xaBeWasmFnUnsup(fn any, mc any) any {
	blks := xaAirFnBlocks(fn)
	return xaBeWasmUnsupBlks(blks, 0, xaAirVNblks(blks), mc)
}

// Scan blocks for unsupported constructs.
func xaBeWasmUnsupBlks(blks any, i any, n any, mc any) any {
	if (i >= n) {
		return nil
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		m1 := xaBeWasmUnsupInsts(insts, 0, xaAirVNinsts(insts), mc)
		if (!(m1 == nil)) {
			return m1
		} else {
			m2 := xaBeWasmUnsupTerm(xaAirBlkTerm(b), mc)
			if (!(m2 == nil)) {
				return m2
			} else {
				return xaBeWasmUnsupBlks(blks, alWrap((i + 1)), n, mc)
			}
		}
	}
}

// Format a user-facing reason for calling a native-only runtime routine on wasm32.
func xaBeWasmUnsupRtMsg(nm any, kind any) any {
	if alEqual(nm, "rt_b_xa_try") {
		return "xa-try"
	} else {
		return alCat(kind, " to native-only routine ", alStr(nm))
	}
}

// Scan instructions for unsupported constructs.
func xaBeWasmUnsupInsts(insts any, i any, n any, mc any) any {
	if (i >= n) {
		return nil
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		m := func() any {
			if (!alTruthy(xaBeWasmOpSupportedP(op))) {
				return alCat("AIR-L op ", op)
			} else if (alTruthy(xaBeWasmVopP(op)) &&
				(!(alEqual(op, "v.zeroupper"))) &&
				alTruthy(xaBeWasmO(mc, "no-simd"))) {
				return alCat("SIMD op ", op, " under --wasm-no-simd")
			} else if (alTruthy(xaBeWasmVopP(op)) && alTruthy(xaBeWasmVWideP(op, args, xaAirInstDsts(ins)))) {
				return alCat(op, " of a vector that is not 128 bits wide")
			} else if (alEqual(op, "l.fence") && alTruthy(xaAirVIoFenceOrd(args, xaAirInstAttrs(ins)))) {
				return "native hardware I/O fence"
			} else if alEqual(op, "call.ext.raw") {
				return alCat("native-only call.ext.raw ", alStr(xaAirVOpArg1(alHead(args))))
			} else if alEqual(op, "call.ext") {
				s := alStr(xaAirVOpArg1(alHead(args)))
				imp := alGet(alGet(mc, "imports"), s)
				if ((imp == nil) ||
					(!(xaAirVOpArg1(nth(1, args)) == 0)) ||
					(!(xaListLen(alTail(alTail(args))) == xaListLen(nth(1, imp))))) {
					return alCat("undeclared or mismatched host import ", s)
				} else {
					return nil
				}
			} else if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				nm := xaAirVCalleeName(args)
				if (xaBeWasmFnInfo(nm, mc) == nil) {
					return xaBeWasmUnsupRtMsg(nm, "call")
				} else {
					return nil
				}
			} else if alEqual(op, "l.sym.addr") {
				s := alStr(xaAirVOpArg1(alHead(args)))
				if ((xaBeWasmCodeLblName(s, mc) == nil) && (!(alTruthy(xaBeWasmDataLblKnownP(s, mc))))) {
					return alCat("address of native-only symbol ", s)
				} else {
					return nil
				}
			} else if (alEqual(op, "h.clo.new") && (alTail(args) == nil)) {
				if (xaBeA64CloLbl(xaAirVCalleeName(args), alGet(mc, "flm-any")) == nil) {
					return alCat("closure of ", xaAirVCalleeName(args))
				} else {
					return nil
				}
			} else {
				return nil
			}
		}()
		if (!(m == nil)) {
			return m
		} else {
			return xaBeWasmUnsupInsts(insts, alWrap((i + 1)), n, mc)
		}
	}
}

// Scan a terminator for unsupported constructs.
func xaBeWasmUnsupTerm(tm any, mc any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if (alEqual(op, "jump") ||
			alEqual(op, "br") ||
			alEqual(op, "switch") ||
			alEqual(op, "ret") ||
			alEqual(op, "unreachable") ||
			alEqual(op, "tailcall.clo")) {
			return nil
		} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			nm := xaAirVCalleeName(args)
			if (xaBeWasmFnInfo(nm, mc) == nil) {
				return xaBeWasmUnsupRtMsg(nm, "tail call")
			} else {
				return nil
			}
		} else if alEqual(op, "trap") {
			kind := alStr(xaAirVOpArg1(alHead(args)))
			if (alEqual(kind, "user") || (!(xaBeWasmFnInfo(xaBeWasmTrapFn(kind), mc) == nil))) {
				return nil
			} else {
				return alCat("trap stub ", xaBeWasmTrapFn(kind))
			}
		} else {
			return alCat("AIR terminator ", op)
		}
	}
}

// Is `s` a data label the image will define (runtime/user data, cmod-interned labels, or wasm pseudo labels)?
func xaBeWasmDataLblKnownP(s any, mc any) any {
	return (!(alGet(alGet(mc, "data-lbls"), s) == nil))
}

// Assign wasm locals: params first, then block params and instruction destinations, returning (loc lvt next ltypes-rev).
func xaBeWasmAssignLocals(blks any, i any, n any, loc any, lvt any, next any, lts any) any {
	if (i >= n) {
		return []any{loc, lvt, next, lts}
	} else {
		b := xaAirVBlkAt(blks, i)
		r1 := func() any { if (i == 0) { return []any{loc, lvt, next, lts} }; return xaBeWasmAssignParams(xaAirBlkParams(b), loc, lvt, next, lts) }()
		insts := xaAirBlkInsts(b)
		r2 := xaBeWasmAssignDsts(
			insts,
			0,
			xaAirVNinsts(insts),
			nth(0, r1),
			nth(1, r1),
			nth(2, r1),
			nth(3, r1),
		)
		return xaBeWasmAssignLocals(blks, alWrap((i + 1)), n, nth(0, r2), nth(1, r2), nth(2, r2), nth(3, r2))
	}
}

// Assign locals to block parameters.
func xaBeWasmAssignParams(ps any, loc any, lvt any, next any, lts any) any {
	if (ps == nil) {
		return []any{loc, lvt, next, lts}
	} else {
		nm := xaAirVParamName(alHead(ps))
		vt := xaBeWasmVt(xaAirVParamType(alHead(ps)))
		if (!(alGet(loc, nm) == nil)) {
			return xaBeWasmAssignParams(alTail(ps), loc, lvt, next, lts)
		} else {
			return xaBeWasmAssignParams(
				alTail(ps),
				alPut(loc, nm, next),
				alPut(lvt, nm, vt),
				alWrap((next + 1)),
				alCons(vt, lts),
			)
		}
	}
}

// Assign locals to instruction destinations of a block.
func xaBeWasmAssignDsts(insts any, i any, n any, loc any, lvt any, next any, lts any) any {
	if (i >= n) {
		return []any{loc, lvt, next, lts}
	} else {
		r := xaBeWasmAssignDlist(xaAirInstDsts(xaAirVInstAt(insts, i)), loc, lvt, next, lts)
		return xaBeWasmAssignDsts(insts, alWrap((i + 1)), n, nth(0, r), nth(1, r), nth(2, r), nth(3, r))
	}
}

// Assign locals to one destination list.
func xaBeWasmAssignDlist(ds any, loc any, lvt any, next any, lts any) any {
	if (ds == nil) {
		return []any{loc, lvt, next, lts}
	} else {
		nm := xaAirVDstName(alHead(ds))
		vt := xaBeWasmVt(xaAirVDstType(alHead(ds)))
		if (!(alGet(loc, nm) == nil)) {
			return xaBeWasmAssignDlist(alTail(ds), loc, lvt, next, lts)
		} else {
			return xaBeWasmAssignDlist(
				alTail(ds),
				alPut(loc, nm, next),
				alPut(lvt, nm, vt),
				alWrap((next + 1)),
				alCons(vt, lts),
			)
		}
	}
}

// Seed param locals (function params, aliased by the entry block's parameter names).
func xaBeWasmSeedParams(fps any, eps any, i any, loc any, lvt any) any {
	if (fps == nil) {
		return alCons(loc, lvt)
	} else {
		vt := xaBeWasmVt(xaAirVParamType(alHead(fps)))
		l1 := alPut(loc, xaAirVParamName(alHead(fps)), i)
		v1 := alPut(lvt, xaAirVParamName(alHead(fps)), vt)
		l2 := func() any { if pairp(eps) { return alPut(l1, xaAirVParamName(alHead(eps)), i) }; return l1 }()
		v2 := func() any { if pairp(eps) { return alPut(v1, xaAirVParamName(alHead(eps)), vt) }; return v1 }()
		return xaBeWasmSeedParams(
			alTail(fps),
			func() any { if pairp(eps) { return alTail(eps) }; return nil }(),
			alWrap((i + 1)),
			l2,
			v2,
		)
	}
}

// Peak stage-slot need of one instruction.
func xaBeWasmInstStage(ins any, mc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	if (alEqual(op, "call.clo") || alEqual(op, "h.mv.call")) {
		return alWrap((xaListLen(args) - 1))
	} else if (alEqual(op, "call.rt") || alEqual(op, "call") || alEqual(op, "call.u")) {
		if alTruthy(xaBeWasmVariadicP(xaAirVCalleeName(args), mc)) {
			return alWrap((xaListLen(args) - 1))
		} else {
			return 0
		}
	} else if alEqual(op, "h.arena.exit") {
		if (xaListLen(xaAirInstDsts(ins)) > 1) {
			return xaListLen(args)
		} else {
			return 0
		}
	} else {
		return 0
	}
}

// Peak stage-slot need of a terminator.
func xaBeWasmTermStage(tm any, mc any) any {
	if (tm == nil) {
		return 0
	} else {
		op := alStr(xaAirTermOp(tm))
		args := xaAirTermArgs(tm)
		if alEqual(op, "tailcall.clo") {
			return alWrap((xaListLen(args) - 1))
		} else if (alEqual(op, "tailcall.rt") || alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
			if alTruthy(xaBeWasmVariadicP(xaAirVCalleeName(args), mc)) {
				return alWrap((xaListLen(args) - 1))
			} else {
				return 0
			}
		} else if (alEqual(op, "trap") && alEqual(alStr(xaAirVOpArg1(alHead(args))), "user")) {
			return alWrap((xaListLen(args) - 1))
		} else {
			return 0
		}
	}
}

// True when terminator `tm` lowers to a Wasm `call`/`call_indirect` (not `return_call*`) that keeps the caller's
// engine frame live on the native stack (under `--wasm-no-tail-call`, retguard, return-valtype mismatch, variadic
// callee, or `tailcall.clo` with >1024 args / non-i64 return).
func xaBeWasmTermCallsP(tm any, fnRes any, mc any) any {
	if (tm == nil) {
		return nil
	} else {
		op := alStr(xaAirTermOp(tm))
		if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u") || alEqual(op, "tailcall.rt")) {
			nm := xaAirVCalleeName(xaAirTermArgs(tm))
			info := func() any { if stringp(nm) { return xaBeWasmFnInfo(nm, mc) }; return nil }()
			tg := xaBeWasmRetguard(xaAirTermAttrs(tm))
			return (!((!(alTruthy(xaBeWasmO(mc, "no-tail-call")))) &&
				(!(info == nil)) &&
				(tg == nil) &&
				alEqual(fnRes, xaBeWasmInfoRvts(info)) &&
				(!(alTruthy(xaBeWasmVariadicP(nm, mc))))))
		} else if alEqual(op, "tailcall.clo") {
			args := xaAirTermArgs(tm)
			tg := xaBeWasmRetguard(xaAirTermAttrs(tm))
			argc := alWrap((xaListLen(args) - 1))
			return alOr(
				xaBeWasmO(mc, "no-tail-call"),
				func() any {
					return ((!(tg == nil)) || (argc > 1024) || (!(alEqual(fnRes, []any{126}))))
				},
			)
		} else {
			return nil
		}
	}
}

// Scan a function for stage need, alloca offsets (16-byte aligned), fp.get use and non-tail calls:
// (S R alloca-map fp-p calls-p).
func xaBeWasmScanFn(blks any, i any, n any, fnRes any, mc any, s any, r any, am any, fpp any, cp any) any {
	if (i >= n) {
		return []any{s, r, am, fpp, cp}
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		tm := xaAirBlkTerm(b)
		res := xaBeWasmScanInsts(insts, 0, xaAirVNinsts(insts), mc, s, r, am, fpp, cp)
		s2 := func() any {
			ts := xaBeWasmTermStage(tm, mc)
			if (ts > nth(0, res)) {
				return ts
			} else {
				return nth(0, res)
			}
		}()
		cp2 := alOr(nth(4, res), func() any { return xaBeWasmTermCallsP(tm, fnRes, mc) })
		return xaBeWasmScanFn(
			blks,
			alWrap((i + 1)),
			n,
			fnRes,
			mc,
			s2,
			nth(1, res),
			nth(2, res),
			nth(3, res),
			cp2,
		)
	}
}

// True for the AIR ops lowered to a wasm call that keeps the caller's engine frame live while the callee runs
// (direct, runtime, closure and host import calls; tail calls are terminators and reuse the frame).
func xaBeWasmCallOpP(op any) any {
	return (alEqual(op, "call") ||
		alEqual(op, "call.u") ||
		alEqual(op, "call.rt") ||
		alEqual(op, "call.clo") ||
		alEqual(op, "h.mv.call") ||
		alEqual(op, "call.ext") ||
		alEqual(op, "call.ext.raw"))
}

// Shadow-stack bytes a function that makes calls reserves for its own engine frame: 10 bytes per wasm param or local
// plus 128, 16-aligned. V8's baseline frames measure about 8.3 bytes per local, so the 960 KiB above the red zone
// holds less recursion than V8's default 984 KiB stack, and deep Alien recursion raises the recoverable Stack overflow
// error before the engine could raise an uncatchable RangeError that skips every export-c cleanup.
func xaBeWasmNativeReserve(nvars any) any {
	return xaBeWasmAlign(alWrap((alWrap((10 * nvars)) + 128)), 16)
}

// True when instruction `ins` is a non-tail call that can grow the Wasm engine call stack (excludes bounded-depth
// `nat-leaf` targets and noreturn runtime traps).
// local
func xaBeWasmCallNeedsNatP(ins any, mc any) any {
	op := alStr(xaAirInstOp(ins))
	if (!alTruthy(xaBeWasmCallOpP(op))) {
		return nil
	} else {
		args := xaAirInstArgs(ins)
		nm := func() any { if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) { return xaAirVCalleeName(args) }; return nil }()
		nl := alGet(mc, "nat-leaf")
		return (!(stringp(nm) &&
			(((!(nl == nil)) && (!(alGet(nl, nm) == nil))) ||
				(alEqual(op, "call.rt") &&
					(alTruthy(xaBeA64CspEvNoreturnP(nm)) ||
						((alLen(nm) >= 8) &&
							alEqual(alSub(nm, 0, 8), "rt_wasm_") &&
							(!(alEqual(nm, "rt_wasm_retguard")))))))))
	}
}

// Scan blocks `i..n-1` of a `nogc` function for bounded-depth `nat-leaf` eligibility given already-proven `ok-callees`:
// returns `(ok-p . tail-callees)`. Every non-tail call must target a noreturn trap, `rt_wasm_*`, or `ok-callees`.
// local
func xaBeWasmNlBlkCallsOkP(insts any, i any, n any, okCallees any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		if (!alTruthy(xaBeWasmCallOpP(op))) {
			return xaBeWasmNlBlkCallsOkP(insts, alWrap((i + 1)), n, okCallees)
		} else {
			nm := func() any { if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) { return xaAirVCalleeName(xaAirInstArgs(ins)) }; return nil }()
			if (stringp(nm) &&
				(((!(okCallees == nil)) && (!(alGet(okCallees, nm) == nil))) ||
					(alEqual(op, "call.rt") &&
						(alTruthy(xaBeA64CspEvNoreturnP(nm)) ||
							((alLen(nm) >= 8) &&
								alEqual(alSub(nm, 0, 8), "rt_wasm_") &&
								(!(alEqual(nm, "rt_wasm_retguard")))))))) {
				return xaBeWasmNlBlkCallsOkP(insts, alWrap((i + 1)), n, okCallees)
			} else {
				return nil
			}
		}
	}
}

// Scan blocks `i..n-1` of a `nogc` function for `nat-leaf` eligibility: returns `(ok-p . tail-callees)`.
// local
func xaBeWasmNlScanBlks(blks any, i any, n any, known any, okCallees any, ok any, tc any) any {
	if ((!alTruthy(ok)) || (i >= n)) {
		return alCons(ok, tc)
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		if (!(alTruthy(xaBeWasmNlBlkCallsOkP(insts, 0, xaAirVNinsts(insts), okCallees)))) {
			return alCons(nil, nil)
		} else {
			tm := xaAirBlkTerm(b)
			top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
			if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u") || alEqual(top, "tailcall.rt")) {
				nm := xaAirVCalleeName(xaAirTermArgs(tm))
				if (!stringp(nm)) {
					return alCons(nil, nil)
				} else if (alEqual(top, "tailcall.rt") && alTruthy(xaBeA64CspEvNoreturnP(nm))) {
					return xaBeWasmNlScanBlks(blks, alWrap((i + 1)), n, known, okCallees, ok, tc)
				} else if (!(alGet(known, nm) == nil)) {
					return xaBeWasmNlScanBlks(blks, alWrap((i + 1)), n, known, okCallees, ok, alCons(nm, tc))
				} else {
					return alCons(nil, nil)
				}
			} else if (alEqual(top, "jump") ||
				alEqual(top, "br") ||
				alEqual(top, "br.cond") ||
				alEqual(top, "switch") ||
				alEqual(top, "trap") ||
				alEqual(top, "unreachable") ||
				alEqual(top, "ret") ||
				alEqual(top, "ret.u")) {
				return xaBeWasmNlScanBlks(blks, alWrap((i + 1)), n, known, okCallees, ok, tc)
			} else {
				return alCons(nil, nil)
			}
		}
	}
}

// Seed `nat-leaf` candidate map and reverse tail-call edges over all functions `fns` for one bounded-depth layer.
// local
func xaBeWasmNlSeed(fns any, nogc any, okCallees any, bad any, rev any) any {
	if (fns == nil) {
		return alCons(bad, rev)
	} else {
		f := alHead(fns)
		nm := xaAirFnName(f)
		if (alGet(nogc, nm) == nil) {
			return xaBeWasmNlSeed(alTail(fns), nogc, okCallees, alCons(nm, bad), rev)
		} else {
			blks := xaAirFnBlocks(f)
			r := xaBeWasmNlScanBlks(blks, 0, xaAirVNblks(blks), nogc, okCallees, true, nil)
			if alTruthy(alHead(r)) {
				return xaBeWasmNlSeed(alTail(fns), nogc, okCallees, bad, xaBeWasmGcAddCallers(alTail(r), nm, rev))
			} else {
				return xaBeWasmNlSeed(alTail(fns), nogc, okCallees, alCons(nm, bad), rev)
			}
		}
	}
}

// Compute one bounded-depth `nat-leaf` layer from already-proven lower-layer set `ok-callees`.
// local
func xaBeWasmNlLayer(fns any, nogc any, okCallees any) any {
	sd := xaBeWasmNlSeed(fns, nogc, okCallees, nil, map[any]any{})
	badM := xaBeWasmGcClose(alHead(sd), alTail(sd), map[any]any{})
	return xaBeWasmGcComplement(fns, badM, map[any]any{})
}

// Compute the inter-procedural bounded-depth `nat-leaf` set: `nogc` functions executing in O(1) engine stack depth
// (acyclic non-tail call DAG of depth <= 2, closed under tailcalls). Callers calling only `nat-leaf` need no stack guard.
func xaBeWasmNatLeafSet(fns any, nogc any) any {
	__th_1 := xaBeWasmNlLayer(fns, nogc, map[any]any{})
	__th_2 := xaBeWasmNlLayer(fns, nogc, __th_1)
	return xaBeWasmNlLayer(fns, nogc, __th_2)
}

// Scan instructions of one block (see xa-be-wasm-scan-fn).
func xaBeWasmScanInsts(insts any, i any, n any, mc any, s any, r any, am any, fpp any, cp any) any {
	if (i >= n) {
		return []any{s, r, am, fpp, cp}
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		st := xaBeWasmInstStage(ins, mc)
		s1 := func() any { if (st > s) { return st }; return s }()
		allocaP := alEqual(op, "l.alloca")
		asz := func() any {
			if alTruthy(allocaP) {
				a0 := alHead(xaAirInstArgs(ins))
				return xaBeWasmAlign(
					func() any { if alEq(xaAirVOpTag(a0), alSym("imm-i")) { return xaAirVOpArg1(a0) }; return 8 }(),
					16,
				)
			} else {
				return 0
			}
		}()
		am1 := func() any { if alTruthy(allocaP) { return alPut(am, xaAirVDstName(alHead(xaAirInstDsts(ins))), r) }; return am }()
		return xaBeWasmScanInsts(
			insts,
			alWrap((i + 1)),
			n,
			mc,
			s1,
			alWrap((r + asz)),
			am1,
			alOr(fpp, func() any { return alEqual(op, "l.fp.get") }),
			alOr(cp, func() any { return xaBeWasmCallOpP(op) }),
		)
	}
}

// Map block index -> parameter names (entry block uses its own parameter names, aliased to function params).
func xaBeWasmBparams(blks any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeWasmBparams(
			blks,
			alWrap((i + 1)),
			n,
			alPut(m, i, xaBeWasmParamNames(xaAirBlkParams(xaAirVBlkAt(blks, i)), nil)),
		)
	}
}

// Mark forward targets that need a label and backward targets that need a dispatcher case, excluding entry.
func xaBeWasmLabelTargets(succs any, i any, minJ any, marks any, back any) any {
	if (succs == nil) {
		return alCons(marks, back)
	} else {
		j := alHead(succs)
		if (j <= i) {
			return xaBeWasmLabelTargets(
				alTail(succs),
				i,
				minJ,
				func() any { if (j == 0) { return marks }; return alPut(marks, j, true) }(),
				alPut(back, j, true),
			)
		} else if (j >= minJ) {
			return xaBeWasmLabelTargets(alTail(succs), i, minJ, alPut(marks, j, true), back)
		} else {
			return xaBeWasmLabelTargets(alTail(succs), i, minJ, marks, back)
		}
	}
}

// Ignore normal fallthroughs and native 2-block loop bodies. An immediate successor of a switch can still be the target of a nested arm.
func xaBeWasmLabelMarks(blks any, infos any, nlb any, i any, n any, layout any) any {
	if (i >= n) {
		return layout
	} else if (!(alGet(nlb, i) == nil)) {
		return xaBeWasmLabelMarks(blks, infos, nlb, alWrap((i + 1)), n, layout)
	} else {
		tm := xaAirBlkTerm(xaAirVBlkAt(blks, i))
		minJ := func() any { if ((!(tm == nil)) && alEqual(alStr(xaAirTermOp(tm)), "switch")) { return alWrap((i + 1)) }; return alWrap((i + 2)) }()
		return xaBeWasmLabelMarks(
			blks,
			infos,
			nlb,
			alWrap((i + 1)),
			n,
			xaBeWasmLabelTargets(nth(0, alGet(infos, i)), i, minJ, alHead(layout), alTail(layout)),
		)
	}
}

// Map each block to the prefix count of used labels through its entry.
func xaBeWasmLabelLevels(marks any, i any, n any, level any, acc any) any {
	if (i >= n) {
		return acc
	} else {
		level1 := func() any { if (alGet(marks, i) == nil) { return level }; return alWrap((level + 1)) }()
		return xaBeWasmLabelLevels(marks, alWrap((i + 1)), n, level1, alPut(acc, i, level1))
	}
}

// Assign compact PCs to actual backward targets. The extra innermost block gives entry label depth 0.
func xaBeWasmDispatchPlan(back any, levels any, i any, n any, pc any, routes any, depths any) any {
	if (i >= n) {
		return alCons(routes, reverse(depths))
	} else if ((i == 0) || (!(alGet(back, i) == nil))) {
		return xaBeWasmDispatchPlan(
			back,
			levels,
			alWrap((i + 1)),
			n,
			alWrap((pc + 1)),
			alPut(routes, i, pc),
			alCons(alGet(levels, i), depths),
		)
	} else {
		return xaBeWasmDispatchPlan(back, levels, alWrap((i + 1)), n, pc, routes, depths)
	}
}

// True when any instruction in block `insts` is a catch/try handler op requiring local-based frame epilogues.
func xaBeWasmInstsHasHndP(insts any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		op := alStr(xaAirInstOp(xaAirVInstAt(insts, i)))
		if (alEqual(op, "h.catch.enter") ||
			alEqual(op, "h.catch.exit") ||
			alEqual(op, "l.catch.enter") ||
			alEqual(op, "h.try") ||
			alEqual(op, "l.try")) {
			return true
		} else {
			return xaBeWasmInstsHasHndP(insts, alWrap((i + 1)), n)
		}
	}
}

// True when any block in `blks` is a catch handler or contains a catch/try handler instruction.
func xaBeWasmFnHasHndP(blks any, bi any, nb any) any {
	if (bi >= nb) {
		return nil
	} else {
		blk := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(blk)
		if (alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(blk), "handler")) ||
			alTruthy(xaBeWasmInstsHasHndP(insts, 0, xaAirVNinsts(insts)))) {
			return true
		} else {
			return xaBeWasmFnHasHndP(blks, alWrap((bi + 1)), nb)
		}
	}
}

// Build the function context map (locals, liveness, slots, frame layout, structured CFG, bounds plan) for an AIR fn.
func xaBeWasmMkFx(fn any, dm any, flm any, rtP any, mc any) any {
	blks0 := xaAirFnBlocks(fn)
	nb0 := xaAirVNblks(blks0)
	hasHnd := xaBeWasmFnHasHndP(blks0, 0, nb0)
	scfg := xaBeWasmScfgPlan(blks0, nb0, hasHnd)
	blks := func() any { if (scfg == nil) { return blks0 }; return nth(0, scfg) }()
	nb := xaAirVNblks(blks)
	valtbl := xaAirFnValtbl(fn)
	fps := xaAirFnParams(fn)
	np := xaListLen(fps)
	eps := func() any { if (nb > 0) { return xaAirBlkParams(xaAirVBlkAt(blks, 0)) }; return nil }()
	sp := xaBeWasmSeedParams(fps, eps, 0, map[any]any{}, map[any]any{})
	al := xaBeWasmAssignLocals(blks, 0, nb, alHead(sp), alTail(sp), np, nil)
	next := nth(2, al)
	uses := xaBeWasmKconstUses(blks, 0, nb, map[any]any{})
	kcs := xaBeWasmKconstMap(blks, nb, nth(1, al), dm)
	kc := alHead(kcs)
	lvtbl := func() any { if (alLen(alTail(kcs)) == 0) { return valtbl }; return xaBeWasmKconstValtbl(mapKeys(alTail(kcs)), valtbl) }()
	cfg := xaBeWasmCfgInfo(blks, lvtbl)
	infos := nth(2, cfg)
	nloops := func() any { if (scfg == nil) { return xaBeWasmNloops(blks, infos, nth(1, cfg), nb) }; return alCons(map[any]any{}, map[any]any{}) }()
	layout := func() any { if (scfg == nil) { return xaBeWasmLabelMarks(blks, infos, alTail(nloops), 0, nb, alCons(map[any]any{}, map[any]any{})) }; return alCons(nth(2, scfg), map[any]any{}) }()
	levels := func() any { if (scfg == nil) { return xaBeWasmLabelLevels(alHead(layout), 0, nb, 0, map[any]any{}) }; return map[any]any{} }()
	back := alTail(layout)
	entryOnly := ((!(scfg == nil)) ||
		alEq(alLen(back), func() any { if (alGet(back, 0) == nil) { return 0 }; return 1 }()))
	dispatch := func() any { if alTruthy(entryOnly) { return nil }; return xaBeWasmDispatchPlan(back, levels, 0, nb, 0, map[any]any{}, nil) }()
	livein := xaBeWasmLiveFix(infos, map[any]any{}, nb)
	across := xaBeWasmAcrossAll(blks, infos, livein, 0, nb, lvtbl, alGet(mc, "nogc"), map[any]any{})
	sl := xaBeWasmAssignSlots(mapKeys(across), across, map[any]any{}, 0)
	bparams := xaBeWasmBparams(blks, 0, nb, map[any]any{})
	ssync0 := xaBeWasmSsyncSkip(blks, infos, nb, across, bparams, alHead(sl))
	rskip0 := func() any { if alTruthy(hasHnd) { return map[any]any{} }; return xaBeWasmRskipPlan(blks, nb, across, ssync0) }()
	ilb := func() any { if (scfg == nil) { return nil }; return nth(4, scfg) }()
	srm := xaBeWasmSlotResMapOpt(alHead(sl), across, rskip0, uses, blks, ilb, xaBeWasmO(mc, "compact"))
	vpair := xaBeWasmVpairPlan(blks, nb, nth(1, al), valtbl, uses, srm, alHead(sl))
	mchk := xaBeWasmMchkPlan(blks, infos, nb, scfg, xaBeWasmMcNogrow(mc), valtbl, alHead(vpair))
	useTlim8 := ((!(alTruthy(xaBeWasmO(mc, "compact")))) &&
		(!alTruthy(rtP)) &&
		(!(ilb == nil)) &&
		(alLen(ilb) > 0))
	k := alTail(sl)
	fnNm := xaAirFnName(fn)
	rets := xaAirFnRets(fn)
	fnRes := func() any {
		info := func() any { if (alGet(mc, "fns") == nil) { return nil }; return xaBeWasmFnInfo(fnNm, mc) }()
		if (info == nil) {
			return xaBeWasmResVts(rets)
		} else {
			return xaBeWasmInfoRvts(info)
		}
	}()
	scan := xaBeWasmScanFn(blks, 0, nb, fnRes, mc, 0, 0, map[any]any{}, nil, nil)
	s := nth(0, scan)
	r := nth(1, scan)
	hasV128 := alOr(
		xaBeWasmHasV128LocalP(nth(3, al)),
		func() any {
			return alOr(
				xaBeWasmFnHasSdotP(blks, 0, nb),
				func() any {
					return alAnd(
						(!(alTruthy(xaBeWasmO(mc, "no-simd")))),
						func() any {
							return alAnd(
								(!(alTruthy(xaBeWasmO(mc, "compact")))),
								func() any {
									return alAnd((!alTruthy(rtP)), func() any { return xaBeWasmFnHasF64LoadxP(blks, 0, nb) })
								},
							)
						},
					)
				},
			)
		},
	)
	temps := func() any {
		if alTruthy(hasV128) {
			return []any{
				126,
				126,
				126,
				124,
				124,
				125,
				125,
				127,
				127,
				127,
				127,
				127,
				126,
				126,
				127,
				127,
				127,
				123,
				123,
				123,
				123,
			}
		} else {
			return []any{126, 126, 126, 124, 124, 125, 125, 127, 127, 127, 127, 127, 126, 126, 127, 127, 127}
		}
	}()
	trees0 := xaBeWasmBuildTrees(blks, nb, kc, srm, alHead(sl))
	estLoc := xaBeWasmEstNlocals(xaListLen(nth(3, al)), kc, srm, trees0)
	npPad := func() any { if (np > 4) { return alWrap((2 * alWrap((np - 4)))) }; return 0 }()
	nat0 := func() any { if alTruthy(nth(4, scan)) { return xaBeWasmNativeReserve(alWrap((np + alWrap((npPad + alWrap((xaListLen(temps) + estLoc))))))) }; return 0 }()
	nfSets := alGet(mc, "noframe-nat")
	noNatPure := ((alWrap((k + s)) == 0) &&
		(r == 0) &&
		(!(alTruthy(nth(3, scan)))) &&
		(nat0 <= 2048) &&
		pairp(nfSets) &&
		(!(alGet(nth(2, nfSets), fnNm) == nil)))
	cwNfOk := (pairp(nfSets) &&
		((!(alGet(nth(0, nfSets), fnNm) == nil)) ||
			((nat0 <= 2048) && (!(alGet(nth(1, nfSets), fnNm) == nil)))))
	coldWrap := alAnd(
		(!alTruthy(noNatPure)),
		func() any {
			return alAnd(
				(!alTruthy(rtP)),
				func() any {
					return alAnd(
						(k > 0),
						func() any {
							return alAnd(
								(s == 0),
								func() any {
									return alAnd(
										(r == 0),
										func() any {
											return alAnd(
												(!(alTruthy(nth(3, scan)))),
												func() any {
													return alAnd(
														(!alTruthy(hasHnd)),
														func() any {
															return alAnd(cwNfOk, func() any { return xaBeWasmAllSpColdP(blks, 0, nb, alGet(mc, "nogc")) })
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
	nat := func() any { if alTruthy(noNatPure) { return 0 }; return nat0 }()
	srm1 := func() any { if alTruthy(coldWrap) { return map[any]any{} }; return srm }()
	trees := func() any { if (alTruthy(coldWrap) && (alLen(srm) > 0)) { return xaBeWasmBuildTrees(blks, nb, kc, srm1, alHead(sl)) }; return trees0 }()
	framed := func() any {
		if alTruthy(coldWrap) {
			return nil
		} else {
			return alOr(
				(alWrap((k + s)) > 0),
				func() any {
					return alOr((r > 0), func() any { return alOr(nth(3, scan), func() any { return (nat > 0) }) })
				},
			)
		}
	}()
	ng := xaAirVHasAttrP(xaAirFnAttrs(fn), "noguard")
	sspOnly := alAnd(
		framed,
		func() any {
			return ((!alTruthy(hasHnd)) &&
				(!(alTruthy(nth(3, scan)))) &&
				(alWrap((k + s)) == 0) &&
				(r == 0) &&
				(nat > 0) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng) { return "__wasm_pro_nat_ng" }; return "__wasm_pro_nat" }(),
					mc,
				) == nil)) &&
				(!(xaBeWasmFnInfo("__wasm_epi", mc) == nil)) &&
				(!(xaBeWasmFnInfo("__wasm_epi1", mc) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
					mc,
				) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng) { return "__wasm_pro0_ng" }; return "__wasm_pro0" }(),
					mc,
				) == nil)))
		},
	)
	ssp384 := alAnd(
		sspOnly,
		func() any {
			return ((nat <= 384) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng) { return "__wasm_pro_ssp384_ng" }; return "__wasm_pro_ssp384" }(),
					mc,
				) == nil)) &&
				(!(xaBeWasmFnInfo("__wasm_epi_ssp384", mc) == nil)))
		},
	)
	moSet := alGet(mc, "mvn-obs")
	mvnObs := func() any { if (moSet == nil) { return true }; return (!(alGet(moSet, fnNm) == nil)) }()
	__th_1 := map[any]any{}
	__th_2 := xaBeWasmMput("name", fnNm, __th_1)
	__th_3 := xaBeWasmMput("valtbl", valtbl, __th_2)
	__th_4 := xaBeWasmMput("kconst", kc, __th_3)
	__th_5 := xaBeWasmMput("tree", trees, __th_4)
	__th_6 := xaBeWasmMput("vpair-pos", alHead(vpair), __th_5)
	__th_7 := xaBeWasmMput("dead-add16", alTail(vpair), __th_6)
	__th_8 := xaBeWasmMput("nloop-hdr", alHead(nloops), __th_7)
	__th_9 := xaBeWasmMput("nloop-body", alTail(nloops), __th_8)
	__th_10 := xaBeWasmMput("scfg", scfg, __th_9)
	__th_11 := xaBeWasmMput("in-loop-blks", ilb, __th_10)
	__th_12 := xaBeWasmMput("use-tlim8", useTlim8, __th_11)
	__th_13 := xaBeWasmMput("mchk-skip", alHead(mchk), __th_12)
	__th_14 := xaBeWasmMput("mchk-span", alTail(mchk), __th_13)
	__th_15 := xaBeWasmMput("lvtbl", lvtbl, __th_14)
	__th_16 := xaBeWasmMput("loc", nth(0, al), __th_15)
	__th_17 := xaBeWasmMput("lvt", nth(1, al), __th_16)
	__th_18 := xaBeWasmMput("ltypes", xaBeWasmRevcat(temps, nth(3, al)), __th_17)
	__th_19 := xaBeWasmMput("ta", next, __th_18)
	__th_20 := xaBeWasmMput("tb", alWrap((next + 1)), __th_19)
	__th_21 := xaBeWasmMput("tc", alWrap((next + 2)), __th_20)
	__th_22 := xaBeWasmMput("tf", alWrap((next + 3)), __th_21)
	__th_23 := xaBeWasmMput("tf2", alWrap((next + 4)), __th_22)
	__th_24 := xaBeWasmMput("tg", alWrap((next + 5)), __th_23)
	__th_25 := xaBeWasmMput("tg2", alWrap((next + 6)), __th_24)
	__th_26 := xaBeWasmMput("ti", alWrap((next + 7)), __th_25)
	__th_27 := xaBeWasmMput("ti2", alWrap((next + 8)), __th_26)
	__th_28 := xaBeWasmMput("tpc", alWrap((next + 9)), __th_27)
	__th_29 := xaBeWasmMput("tsb", alWrap((next + 10)), __th_28)
	__th_30 := xaBeWasmMput("tlow", alWrap((next + 11)), __th_29)
	__th_31 := xaBeWasmMput("tprev", alWrap((next + 12)), __th_30)
	__th_32 := xaBeWasmMput("tlim8", alWrap((next + 13)), __th_31)
	__th_33 := xaBeWasmMput("tb32a", alWrap((next + 14)), __th_32)
	__th_34 := xaBeWasmMput("tb32b", alWrap((next + 15)), __th_33)
	__th_35 := xaBeWasmMput("tiv32", alWrap((next + 16)), __th_34)
	__th_36 := xaBeWasmMput(
		"tv0",
		func() any { if alTruthy(hasV128) { return alWrap((next + 17)) }; return nil }(),
		__th_35,
	)
	__th_37 := xaBeWasmMput(
		"tv1",
		func() any { if alTruthy(hasV128) { return alWrap((next + 18)) }; return nil }(),
		__th_36,
	)
	__th_38 := xaBeWasmMput(
		"tv2",
		func() any { if alTruthy(hasV128) { return alWrap((next + 19)) }; return nil }(),
		__th_37,
	)
	__th_39 := xaBeWasmMput(
		"tv3",
		func() any { if alTruthy(hasV128) { return alWrap((next + 20)) }; return nil }(),
		__th_38,
	)
	__th_40 := xaBeWasmMput("slots", alHead(sl), __th_39)
	__th_41 := xaBeWasmMput("slot-res", srm1, __th_40)
	__th_42 := xaBeWasmMput("K", k, __th_41)
	__th_43 := xaBeWasmMput("S", s, __th_42)
	__th_44 := xaBeWasmMput("N", alWrap((k + s)), __th_43)
	__th_45 := xaBeWasmMput("R", alWrap((xaBeWasmAlign(r, 16) + nat)), __th_44)
	__th_46 := xaBeWasmMput("nat", nat, __th_45)
	__th_47 := xaBeWasmMput("rb-alloca", xaBeWasmAlign(r, 16), __th_46)
	__th_48 := xaBeWasmMput("alloca", nth(2, scan), __th_47)
	__th_49 := xaBeWasmMput("framed", framed, __th_48)
	__th_50 := xaBeWasmMput("ssp-only", sspOnly, __th_49)
	__th_51 := xaBeWasmMput("ssp384", ssp384, __th_50)
	__th_52 := xaBeWasmMput("mvn-obs", mvnObs, __th_51)
	__th_53 := xaBeWasmMput("cold-wrap", coldWrap, __th_52)
	__th_54 := xaBeWasmMput("has-hnd", hasHnd, __th_53)
	__th_55 := xaBeWasmMput("noguard", ng, __th_54)
	__th_56 := xaBeWasmMput("sv-nomv", xaAirVHasAttrP(xaAirFnAttrs(fn), "sv-nomv"), __th_55)
	__th_57 := xaBeWasmMput("across", across, __th_56)
	__th_58 := xaBeWasmMput(
		"ssync",
		func() any { if alTruthy(coldWrap) { return map[any]any{} }; return ssync0 }(),
		__th_57,
	)
	__th_59 := xaBeWasmMput(
		"rskip",
		func() any { if alTruthy(coldWrap) { return map[any]any{} }; return rskip0 }(),
		__th_58,
	)
	__th_60 := xaBeWasmMput("bidx", nth(1, cfg), __th_59)
	__th_61 := xaBeWasmMput("bparams", bparams, __th_60)
	__th_62 := xaBeWasmMput("nb", nb, __th_61)
	__th_63 := xaBeWasmMput("back", (alLen(back) > 0), __th_62)
	__th_64 := xaBeWasmMput("dispatch", alHead(dispatch), __th_63)
	__th_65 := xaBeWasmMput("dispatch-depths", alTail(dispatch), __th_64)
	__th_66 := xaBeWasmMput("label-levels", levels, __th_65)
	__th_67 := xaBeWasmMput("nlabels", alLen(alHead(layout)), __th_66)
	__th_68 := xaBeWasmMput("res", fnRes, __th_67)
	__th_69 := xaBeWasmMput("rets", rets, __th_68)
	__th_70 := xaBeWasmMput("dm", dm, __th_69)
	__th_71 := xaBeWasmMput("flm", flm, __th_70)
	__th_72 := xaBeWasmMput("rt-p", rtP, __th_71)
	__th_73 := xaBeWasmMput(
		"rslot-m",
		func() any {
			ng_2 := xaAirVHasAttrP(xaAirFnAttrs(fn), "noguard")
			if (alTruthy(framed) &&
				(!alTruthy(hasHnd)) &&
				alTruthy(xaBeWasmO(mc, "compact")) &&
				(!(xaBeWasmFnInfo("__wasm_epi", mc) == nil)) &&
				(!(xaBeWasmFnInfo("__wasm_epi1", mc) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng_2) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
					mc,
				) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng_2) { return "__wasm_pro0_ng" }; return "__wasm_pro0" }(),
					mc,
				) == nil))) {
				return xaBeWasmSlotFidxMap("__wasm_r", 0, 16, mc, map[any]any{})
			} else {
				return nil
			}
		}(),
		__th_72,
	)
	return xaBeWasmMput(
		"wslot-m",
		func() any {
			ng_2 := xaAirVHasAttrP(xaAirFnAttrs(fn), "noguard")
			if (alTruthy(framed) &&
				(!alTruthy(hasHnd)) &&
				alTruthy(xaBeWasmO(mc, "compact")) &&
				(!(xaBeWasmFnInfo("__wasm_epi", mc) == nil)) &&
				(!(xaBeWasmFnInfo("__wasm_epi1", mc) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng_2) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
					mc,
				) == nil)) &&
				(!(xaBeWasmFnInfo(
					func() any { if alTruthy(ng_2) { return "__wasm_pro0_ng" }; return "__wasm_pro0" }(),
					mc,
				) == nil))) {
				return xaBeWasmSlotFidxMap("__wasm_w", 0, 16, mc, map[any]any{})
			} else {
				return nil
			}
		}(),
		__th_73,
	)
}

// Emit one block's instructions and terminator, wrapping native 2-block loops in a direct Wasm `loop ... br 0 ... end`.
func xaBeWasmEmitBlk(b any, bi any, fx any, mc any, acc any) any {
	hdr := alGet(alGet(fx, "nloop-hdr"), bi)
	bodyH := alGet(alGet(fx, "nloop-body"), bi)
	a0 := func() any { if (hdr == nil) { return acc }; return xaObjWasmLoop(64, acc) }()
	insts := xaAirBlkInsts(b)
	r := xaBeWasmEmitInsts(insts, 0, xaAirVNinsts(insts), bi, fx, mc, a0)
	tm := xaAirBlkTerm(b)
	r1 := func() any {
		if (tm == nil) {
			return alCons(xaObjWasmUnreachable(alHead(r)), alTail(r))
		} else if (!(hdr == nil)) {
			return xaBeWasmEmitNloopBr(tm, bi, fx, alTail(r), alHead(r))
		} else if (!(bodyH == nil)) {
			return xaBeWasmEmitNloopBack(tm, bodyH, fx, alTail(r), alHead(r))
		} else {
			return xaBeWasmLowerTerm(tm, bi, fx, alTail(r), alHead(r))
		}
	}()
	if (bodyH == nil) {
		return r1
	} else {
		return alCons(xaObjWasmEnd(alHead(r1)), alTail(r1))
	}
}

// Emit a block's instructions in order (skipping treed or fused-add16 defs, and fusing paired 2x128-bit vector accesses).
func xaBeWasmEmitInsts(insts any, i any, n any, bi any, fx any, mc any, acc any) any {
	if (i >= n) {
		return alCons(acc, mc)
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) &&
			((!(xaBeWasmTreeOf(dn, fx) == nil)) || (!(alGet(alGet(fx, "dead-add16"), dn) == nil)))) {
			return xaBeWasmEmitInsts(insts, alWrap((i + 1)), n, bi, fx, mc, acc)
		} else if (!(alGet(alGet(fx, "vpair-pos"), alWrap((alWrap((bi * 4294967296)) + i))) == nil)) {
			r := xaBeWasmEmitVpair(ins, xaAirVInstAt(insts, alWrap((i + 1))), bi, i, fx, mc, acc)
			return xaBeWasmEmitInsts(insts, alWrap((i + 2)), n, bi, fx, alTail(r), alHead(r))
		} else {
			src := xaAirInstSrc(ins)
			acc0 := func() any { if ((!(src == nil)) && (!(xaBeWasmO(mc, "dbg") == nil))) { return alCons([]any{alSym("dbg"), src}, acc) }; return acc }()
			cw := alAnd(alGet(fx, "cold-wrap"), func() any { return xaBeWasmSafepointP(ins, alGet(mc, "nogc")) })
			acc1 := func() any { if alTruthy(cw) { return xaBeWasmPro(alPut(fx, "framed", true), mc, acc0) }; return acc0 }()
			r := xaBeWasmLowerInst(ins, bi, i, fx, mc, acc1)
			a0 := func() any { if alTruthy(cw) { return xaBeWasmEpi(alPut(fx, "framed", true), alTail(r), alHead(r)) }; return alHead(r) }()
			a1 := func() any {
				if (alTruthy(alGet(fx, "use-tlim8")) &&
					alTruthy(xaBeWasmMayGrowP(ins, xaBeWasmMcNogrow(alTail(r))))) {
					return xaObjWasmLocalSet(alGet(fx, "tlim8"), xaObjWasmGlobalGet(xaBeWasmGLim(8), a0))
				} else {
					return a0
				}
			}()
			return xaBeWasmEmitInsts(insts, alWrap((i + 1)), n, bi, fx, alTail(r), a1)
		}
	}
}

// Emit all blocks in order, closing a Wasm label only when the next block has one.
func xaBeWasmEmitBlks(blks any, i any, n any, fx any, mc any, acc any) any {
	if (i >= n) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmEmitBlk(xaAirVBlkAt(blks, i), i, fx, mc, acc)
		close_2 := ((i < alWrap((n - 1))) && (xaBeWasmLabelLevel(fx, i) < xaBeWasmLabelLevel(fx, alWrap((i + 1)))))
		a1 := func() any { if alTruthy(close_2) { return xaObjWasmEnd(alHead(r)) }; return alHead(r) }()
		return xaBeWasmEmitBlks(blks, alWrap((i + 1)), n, fx, alTail(r), a1)
	}
}

// Open k nested void blocks.
func xaBeWasmOpenBlocks(k any, acc any) any {
	if (k <= 0) {
		return acc
	} else {
		return xaBeWasmOpenBlocks(alWrap((k - 1)), xaObjWasmBlock(64, acc))
	}
}

// Force a collection at the slow allocator boundary when the host enables the test mode.
func xaBeWasmAllocPro(nm any, mc any, acc any) any {
	if alEqual(nm, "rt_alloc") {
		__th_1 := acc
		__th_2 := xaObjWasmGlobalGet(xaBeWasmGGcStress(), __th_1)
		__th_3 := xaObjWasmIf(64, __th_2)
		__th_4 := xaObjWasmLocalGet(0, __th_3)
		__th_5 := xaBeWasmRcall(xaBeWasmFidx("rt_alloc_slow", mc), mc, __th_4)
		return xaObjWasmEnd(__th_5)
	} else if alEqual(nm, "rt_b_cons") {
		__th_1 := acc
		__th_2 := xaObjWasmGlobalGet(xaBeWasmGGcStress(), __th_1)
		__th_3 := xaObjWasmIf(64, __th_2)
		__th_4 := xaObjWasmLocalGet(0, __th_3)
		__th_5 := xaObjWasmLocalGet(1, __th_4)
		__th_6 := xaBeWasmRcall(xaBeWasmFidx("rt_cons_slow", mc), mc, __th_5)
		return xaObjWasmEnd(__th_6)
	} else if alEqual(nm, "rt_alloc_slow") {
		__th_1 := acc
		__th_2 := xaObjWasmGlobalGet(xaBeWasmGGcStress(), __th_1)
		__th_3 := xaObjWasmIf(64, __th_2)
		__th_4 := xaObjWasmCall(xaBeWasmFidx("rt_gc_entry", mc), __th_3)
		__th_5 := xaObjWasmGlobalGet(xaBeWasmGGcStressCount(), __th_4)
		__th_6 := xaObjWasmI64Const(1, __th_5)
		__th_7 := xaObjWasmOp(124, __th_6)
		__th_8 := xaObjWasmGlobalSet(xaBeWasmGGcStressCount(), __th_7)
		return xaObjWasmEnd(__th_8)
	} else {
		return acc
	}
}

// Enter the loop's first block or the block selected by a previously taken backward edge.
func xaBeWasmEmitDispatch(fx any, acc any) any {
	depths := alGet(fx, "dispatch-depths")
	if (depths == nil) {
		return acc
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmBlock(64, __th_1)
		__th_3 := xaObjWasmLocalGet(alGet(fx, "tpc"), __th_2)
		__th_4 := xaObjWasmBrTable(depths, 0, __th_3)
		return xaObjWasmEnd(__th_4)
	}
}

// Emit one slot-resident entry-parameter store via outlined `__wasm_w<k>` when available, else inline `i64.store`.
// local
func xaBeWasmInitSlotStore(k any, i any, tsb any, wm any, acc any) any {
	wf := func() any { if (wm == nil) { return nil }; return alGet(wm, k) }()
	if (!(wf == nil)) {
		return xaObjWasmCall(wf, xaObjWasmLocalGet(i, acc))
	} else {
		__th_1 := acc
		__th_2 := xaObjWasmLocalGet(tsb, __th_1)
		__th_3 := xaObjWasmLocalGet(i, __th_2)
		return xaObjWasmMem(55, 3, alWrap((8 * k)), __th_3)
	}
}

// Tail-recursive worker of xa-be-wasm-init-slot-params.
// local
func xaBeWasmInitSlotParamsLoop(fps any, eps any, i any, srm any, tsb any, wm any, acc any) any {
	if (fps == nil) {
		return acc
	} else {
		fnm := xaAirVParamName(alHead(fps))
		enm := func() any { if pairp(eps) { return xaAirVParamName(alHead(eps)) }; return nil }()
		k1 := alGet(srm, fnm)
		k2 := func() any { if ((!(enm == nil)) && (!(alEqual(enm, fnm)))) { return alGet(srm, enm) }; return nil }()
		a1 := func() any { if (k1 == nil) { return acc }; return xaBeWasmInitSlotStore(k1, i, tsb, wm, acc) }()
		a2 := func() any { if (k2 == nil) { return a1 }; return xaBeWasmInitSlotStore(k2, i, tsb, wm, a1) }()
		return xaBeWasmInitSlotParamsLoop(
			alTail(fps),
			func() any { if pairp(eps) { return alTail(eps) }; return nil }(),
			alWrap((i + 1)),
			srm,
			tsb,
			wm,
			a2,
		)
	}
}

// Spill any slot-resident entry parameters into their shadow slots before entering the CFG loop.
func xaBeWasmInitSlotParams(fn any, fx any, acc any) any {
	srm := alGet(fx, "slot-res")
	if ((srm == nil) || (alLen(srm) == 0)) {
		return acc
	} else {
		blks := xaAirFnBlocks(fn)
		eps := func() any { if (xaAirVNblks(blks) > 0) { return xaAirBlkParams(xaAirVBlkAt(blks, 0)) }; return nil }()
		return xaBeWasmInitSlotParamsLoop(
			xaAirFnParams(fn),
			eps,
			0,
			srm,
			alGet(fx, "tsb"),
			alGet(fx, "wslot-m"),
			acc,
		)
	}
}

// Emit the whole function body (prologue + structured reducible CFG or fallback dispatcher), returning (body-rev . mc).
func xaBeWasmEmitBody(fn any, fx any, mc any) any {
	if (!(alGet(fx, "scfg") == nil)) {
		return xaBeWasmScfgEmitBody(fn, fx, mc)
	} else {
		blks := xaAirFnBlocks(fn)
		a0 := xaBeWasmInitSlotParams(fn, fx, xaBeWasmPro(fx, mc, xaBeWasmAllocPro(xaAirFnName(fn), mc, nil)))
		back := alGet(fx, "back")
		a1 := xaBeWasmOpenBlocks(
			alGet(fx, "nlabels"),
			func() any { if alTruthy(back) { return xaObjWasmLoop(64, a0) }; return a0 }(),
		)
		r := xaBeWasmEmitBlks(blks, 0, alGet(fx, "nb"), fx, mc, xaBeWasmEmitDispatch(fx, a1))
		a2 := func() any { if alTruthy(back) { return xaObjWasmEnd(alHead(r)) }; return alHead(r) }()
		return alCons(xaObjWasmUnreachable(a2), alTail(r))
	}
}

// Compile one AIR function to (list name type-params type-results locals body-rev), threading mc. Dual-width AVX2
// selects legalize to 2x128-bit SIMD128 loops (failing closed to xa-air-opt-lv-avx2-strip-fn on unsupported shapes);
// under --wasm-no-simd they strip to 128-bit, scalarize 128-bit copies, and reject any remaining v128 value.
func xaBeWasmCompileFn(fn00 any, dm any, flm any, rtP any, mc any) any {
	ns := xaBeWasmO(mc, "no-simd")
	leaf := func() any { if alTruthy(rtP) { return xaBeWasmMediaLeafRec(xaAirFnName(fn00), ns) }; return nil }()
	if (!(leaf == nil)) {
		return alCons(leaf, mc)
	} else {
		fn0 := func() any { if alTruthy(ns) { return xaAirOptLvAvx2StripFn(fn00) }; return xaBeWasmW256Fn(fn00, mc) }()
		fn1 := func() any { if alTruthy(ns) { return xaBeWasmNosimdFn(fn0) }; return fn0 }()
		fn := xaBeWasmPruneFn(fn1)
		nm := xaAirFnName(fn)
		pv := xaBeWasmParamVts(xaAirFnParams(fn), nil)
		msg := xaBeWasmFnUnsup(fn, mc)
		if (!(msg == nil)) {
			panic(alCat("unsupported on wasm32: ", msg, " in ", alStr(nm)))
		} else {
			fx := xaBeWasmMkFx(fn, dm, flm, rtP, mc)
			_ = func() any {
				if (alTruthy(ns) &&
					(alTruthy(xaAirVInListP(123, pv)) ||
						alTruthy(xaAirVInListP(123, alGet(fx, "res"))) ||
						alTruthy(xaAirVInListP(123, alGet(fx, "ltypes"))))) {
					panic(alCat("unsupported on wasm32 with --wasm-no-simd: v128 value in ", alStr(nm)))
				} else {
					return true
				}
			}()
			r := xaBeWasmEmitBody(fn, fx, mc)
			mc1 := xaObjWasmRecDbgVmap(alTail(r), rtP, nm, fn, fx, pv)
			nspec := xaBeWasmNatPatchSpec(fx, mc1)
			return alCons(func() any { if (nspec == nil) { return []any{nm, pv, alGet(fx, "res"), reverse(alGet(fx, "ltypes")), alHead(r)} }; return []any{nm, pv, alGet(fx, "res"), reverse(alGet(fx, "ltypes")), alHead(r), nspec} }(), mc1)
		}
	}
}

// Add one reference to each of names in the count map m.
func xaBeWasmNsBump(names any, m any) any {
	if (names == nil) {
		return m
	} else {
		c := alGet(m, alHead(names))
		return xaBeWasmNsBump(
			alTail(names),
			alPut(m, alHead(names), func() any { if (c == nil) { return 1 }; return alWrap((c + 1)) }()),
		)
	}
}

// --wasm-no-simd use counts of a block's instructions, threading (all references, v.store value references, names
// defined by 128-bit v.load).
func xaBeWasmNsCountInsts(insts any, i any, n any, c any) any {
	if (i >= n) {
		return c
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		d := alHead(xaAirInstDsts(ins))
		v := func() any { if alEqual(op, "v.store") { return nth(3, args) }; return nil }()
		return xaBeWasmNsCountInsts(
			insts,
			alWrap((i + 1)),
			n,
			[]any{
				xaBeWasmNsBump(xaBeWasmOpsVars(args, nil), nth(0, c)),
				func() any { if alEq(xaAirVOpTag(v), alSym("var")) { return xaBeWasmNsBump([]any{nth(1, v)}, nth(1, c)) }; return nth(1, c) }(),
				func() any { if (alEqual(op, "v.load") && alTruthy(xaBeWasmV128TyP(xaAirVDstType(d)))) { return alPut(nth(2, c), xaAirVDstName(d), true) }; return nth(2, c) }(),
			},
		)
	}
}

// Use counts of all blocks, terminator operands included.
func xaBeWasmNsCount(blks any, i any, n any, c any) any {
	if (i >= n) {
		return c
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		c1 := xaBeWasmNsCountInsts(insts, 0, xaAirVNinsts(insts), c)
		tm := xaAirBlkTerm(b)
		return xaBeWasmNsCount(
			blks,
			alWrap((i + 1)),
			n,
			func() any { if (tm == nil) { return c1 }; return alCons(xaBeWasmNsBump(xaBeWasmOpsVars(xaAirTermArgs(tm), nil), alHead(c1)), alTail(c1)) }(),
		)
	}
}

// Whether 128-bit value nm is scalarized: a v.load result whose every reference is a v.store value.
func xaBeWasmNsP(nm any, c any) any {
	return alAnd(
		(!(nm == nil)),
		func() any {
			return alAnd(
				alGet(nth(2, c), nm),
				func() any {
					return alEqual(alGet(nth(0, c), nm), alGet(nth(1, c), nm))
				},
			)
		},
	)
}

// Rewrite a scalarized v.load (v.store) into two i64 l.load (l.store) at off and off + 8, adding the offset in a
// fresh i64 when it is not an immediate. Returns (insts-rev . valtbl).
func xaBeWasmNsSplit(ins any, nm any, bi any, i any, vt any, acc any) any {
	args := xaAirInstArgs(ins)
	ld := alEqual(alStr(xaAirInstOp(ins)), "v.load")
	off := nth(2, args)
	imm := alEq(xaAirVOpTag(off), alSym("imm-i"))
	tmp := alCat(alStr(nm), alCat("%o", alCat(alStr(bi), alCat("_", alStr(i)))))
	off8 := func() any { if alTruthy(imm) { return []any{alSym("imm-i"), (nth(1, off) + 8)} }; return []any{alSym("var"), tmp} }()
	pre := func() any {
		if alTruthy(imm) {
			return acc
		} else {
			return alCons(xaAirMkInst(
				[]any{[]any{tmp, "i64"}},
				"l.add",
				[]any{off, []any{alSym("imm-i"), 8}},
				nil,
				nil,
				nil,
			), acc)
		}
	}()
	lo := alCat(alStr(nm), "%lo")
	hi := alCat(alStr(nm), "%hi")
	ty := []any{alSym("imm-type"), "i64"}
	base := nth(1, args)
	vt0 := func() any { if alTruthy(imm) { return vt }; return xaBeWasmMput(tmp, []any{tmp, "i64", nil}, vt) }()
	vt1 := func() any {
		__th_1 := vt0
		__th_2 := xaBeWasmMput(lo, []any{lo, "i64", nil}, __th_1)
		return xaBeWasmMput(hi, []any{hi, "i64", nil}, __th_2)
	}()
	return alCons(func() any { if alTruthy(ld) { return alCons(xaAirMkInst([]any{[]any{hi, "i64"}}, "l.load", []any{ty, base, off8}, nil, nil, nil), alCons(xaAirMkInst([]any{[]any{lo, "i64"}}, "l.load", []any{ty, base, off}, nil, nil, nil), pre)) }; return alCons(xaAirMkInst(nil, "l.store", []any{ty, base, off8, []any{alSym("var"), hi}}, nil, nil, nil), alCons(xaAirMkInst(nil, "l.store", []any{ty, base, off, []any{alSym("var"), lo}}, nil, nil, nil), pre)) }(), vt1)
}

// Scalarize one block's instructions. Returns (insts-rev . valtbl).
func xaBeWasmNsInsts(insts any, i any, n any, bi any, c any, vt any, acc any) any {
	if (i >= n) {
		return alCons(acc, vt)
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		v := nth(3, xaAirInstArgs(ins))
		nm := func() any {
			if alEqual(op, "v.load") {
				return xaAirVDstName(alHead(xaAirInstDsts(ins)))
			} else if (alEqual(op, "v.store") && alEq(xaAirVOpTag(v), alSym("var"))) {
				return nth(1, v)
			} else {
				return nil
			}
		}()
		r := func() any { if alTruthy(xaBeWasmNsP(nm, c)) { return xaBeWasmNsSplit(ins, nm, bi, i, vt, acc) }; return alCons(alCons(ins, acc), vt) }()
		return xaBeWasmNsInsts(insts, alWrap((i + 1)), n, bi, c, alTail(r), alHead(r))
	}
}

// Scalarize every block. Returns (blocks-rev . valtbl).
func xaBeWasmNsBlks(blks any, i any, n any, c any, vt any, acc any) any {
	if (i >= n) {
		return alCons(acc, vt)
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		r := xaBeWasmNsInsts(insts, 0, xaAirVNinsts(insts), i, c, vt, nil)
		b1 := xaAirMkBlk(
			xaAirBlkId(b),
			xaAirBlkName(b),
			xaAirBlkParams(b),
			xaAirListToVec(reverse(alHead(r))),
			xaAirBlkTerm(b),
			xaAirBlkAttrs(b),
		)
		return xaBeWasmNsBlks(blks, alWrap((i + 1)), n, c, alTail(r), alCons(b1, acc))
	}
}

// --wasm-no-simd: lower the 128-bit copies of the runtime (a v.load feeding only v.stores, as in the GC's object
// moves) to scalar i64 loads and stores; any other vector code is left for the fail-closed pre-scan.
func xaBeWasmNosimdFn(fn any) any {
	blks := xaAirFnBlocks(fn)
	nb := xaAirVNblks(blks)
	c := xaBeWasmNsCount(blks, 0, nb, []any{map[any]any{}, map[any]any{}, map[any]any{}})
	if (alLen(nth(2, c)) == 0) {
		return fn
	} else {
		r := xaBeWasmNsBlks(
			blks,
			0,
			nb,
			c,
			func() any {
				vt := xaAirFnValtbl(fn)
				if (vt == nil) {
					return map[any]any{}
				} else {
					return vt
				}
			}(),
			nil,
		)
		return xaAirMkFn(
			xaAirFnName(fn),
			xaAirFnParams(fn),
			xaAirFnRets(fn),
			xaAirFnEffects(fn),
			xaAirFnCaps(fn),
			xaAirListToVec(reverse(alHead(r))),
			alTail(r),
			xaAirFnValord(fn),
			xaAirFnBlkidx(fn),
			xaAirFnAttrs(fn),
		)
	}
}

// Compile a list of AIR functions, accumulating compiled records (reversed).
func xaBeWasmCompileFns(fns any, dm any, flm any, rtP any, mc any, acc any) any {
	if (fns == nil) {
		return alCons(acc, mc)
	} else {
		r := xaBeWasmCompileFn(alHead(fns), dm, flm, rtP, mc)
		return xaBeWasmCompileFns(alTail(fns), dm, flm, rtP, alTail(r), alCons(alHead(r), acc))
	}
}

// (ety lanes lane-bytes bytes) of a 16-byte AIR vector type, failing closed on any other type or width: wasm32
// SIMD128 has only 128-bit vectors (256-bit AIR vectors are x86-64 AVX only).
func xaBeWasmVinfo(vty any) any {
	if (pairp(vty) && alEq(alHead(vty), alSym("vec")) && (nth(3, xaBeA64VecInfo(vty)) == 16)) {
		return xaBeA64VecInfo(vty)
	} else {
		panic(alCat("unsupported on wasm32: ", alCat(formatSexp(vty), " is not a 128-bit vector type")))
	}
}

// Declared AIR type of operand op (a vector variable's (vec T N) type).
func xaBeWasmVopTy(op any, fx any) any {
	return xaAirVOpType(op, alGet(fx, "valtbl"))
}

// Whether a lane element type is f32 or f64.
func xaBeWasmVflP(ety any) any {
	return (alEqual(ety, "f32") || alEqual(ety, "f64"))
}

// SIMD128 sub-opcode of a lane-wise binary AIR op on element type ety, or nil where the op needs an expansion
// (float and i64 min/max, i8 multiply). Integer compares and min/max are signed.
func xaBeWasmVbinCode(op any, ety any) any {
	k := func() any {
		if alEqual(ety, "i8") {
			return 0
		} else if alEqual(ety, "i16") {
			return 1
		} else if alEqual(ety, "i32") {
			return 2
		} else if alEqual(ety, "i64") {
			return 3
		} else if alEqual(ety, "f32") {
			return 4
		} else {
			return 5
		}
	}()
	return xaBeWasmStrCase(
		op,
		"v.add"(nth(k, []any{110, 142, 174, 206, 228, 240})),
		"v.sub"(nth(k, []any{113, 145, 177, 209, 229, 241})),
		"v.mul"(nth(k, []any{nil, 149, 181, 213, 230, 242})),
		"v.div"(nth(k, []any{nil, nil, nil, nil, 231, 243})),
		"v.cmpeq"(nth(k, []any{35, 45, 55, 214, 65, 71})),
		"v.cmpgt"(nth(k, []any{39, 49, 59, 217, 68, 74})),
		"v.min"(nth(k, []any{118, 150, 182, nil, nil, nil})),
		"v.max"(nth(k, []any{120, 152, 184, nil, nil, nil})),
		"v.and"(78),
		"v.or"(80),
		"v.xor"(81),
		else_(nil),
	)
}

// Push vector operands x then y and apply SIMD128 sub-opcode code. Returns (acc . mc).
func xaBeWasmVpush2(x any, y any, code any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(x, 123, nil, fx, mc, acc)
	r1 := xaBeWasmOp(y, 123, nil, fx, alTail(r0), alHead(r0))
	return alCons(xaObjWasmSimd(code, alHead(r1)), alTail(r1))
}

// pmin/pmax sub-opcode for f32/f64 lanes, applied to (b, a): pmin(b, a) = (a < b) ? a : b and pmax(b, a) =
// (a > b) ? a : b, exactly AIR float v.min/v.max (b on NaN or equal lanes, like minps/maxps with a as destination).
func xaBeWasmVfmmCode(minP any, ety any) any {
	if alEqual(ety, "f32") {
		if alTruthy(minP) {
			return 234
		} else {
			return 235
		}
	} else if alTruthy(minP) {
		return 246
	} else {
		return 247
	}
}

// i64x2 signed min/max: v128.bitselect(a, b, i64x2.gt_s(b, a)) for min, bitselect(a, b, gt_s(a, b)) for max.
func xaBeWasmEmitVI64mm(minP any, a any, b any, fx any, mc any, acc any) any {
	r0 := xaBeWasmOp(a, 123, nil, fx, mc, acc)
	r1 := xaBeWasmOp(b, 123, nil, fx, alTail(r0), alHead(r0))
	r2 := func() any { if alTruthy(minP) { return xaBeWasmVpush2(b, a, 217, fx, alTail(r1), alHead(r1)) }; return xaBeWasmVpush2(a, b, 217, fx, alTail(r1), alHead(r1)) }()
	return alCons(xaObjWasmSimd(82, alHead(r2)), alTail(r2))
}

// i8x16 wrapping multiply: the even (low) bytes of the i16x8.extmul_low/high_i8x16_s products, by one shuffle.
func xaBeWasmEmitVI8mul(a any, b any, fx any, mc any, acc any) any {
	r0 := xaBeWasmVpush2(a, b, 156, fx, mc, acc)
	r1 := xaBeWasmVpush2(a, b, 157, fx, alTail(r0), alHead(r0))
	return alCons(xaObjWasmSimdBytes(
		13,
		[]any{0, 2, 4, 6, 8, 10, 12, 14, 16, 18, 20, 22, 24, 26, 28, 30},
		alHead(r1),
	), alTail(r1))
}

// Push a lane-wise binary v.* op (add sub mul div min max and or xor cmpeq cmpgt) onto the Wasm stack, keeping
// the exact AIR operand order of every float op so NaN payload selection matches the scalar -O1 code.
func xaBeWasmPushVbin(ins any, op any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	a := nth(0, args)
	b := nth(1, args)
	ety := nth(0, xaBeWasmVinfo(xaBeWasmVopTy(a, fx)))
	code := xaBeWasmVbinCode(op, ety)
	mm := (alEqual(op, "v.min") || alEqual(op, "v.max"))
	if (!(code == nil)) {
		return xaBeWasmVpush2(a, b, code, fx, mc, acc)
	} else if (alTruthy(mm) && alTruthy(xaBeWasmVflP(ety))) {
		return xaBeWasmVpush2(b, a, xaBeWasmVfmmCode(alEqual(op, "v.min"), ety), fx, mc, acc)
	} else if (alTruthy(mm) && alEqual(ety, "i64")) {
		return xaBeWasmEmitVI64mm(alEqual(op, "v.min"), a, b, fx, mc, acc)
	} else if (alEqual(op, "v.mul") && alEqual(ety, "i8")) {
		return xaBeWasmEmitVI8mul(a, b, fx, mc, acc)
	} else {
		panic(alCat("unsupported on wasm32: ", alCat(op, alCat(" on ", ety))))
	}
}

// Lower a lane-wise binary v.* op into its v128 destination.
func xaBeWasmEmitVbin(ins any, op any, fx any, mc any, acc any) any {
	d0 := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	r := xaBeWasmPushVbin(ins, op, fx, mc, acc)
	return alCons(xaBeWasmSet(d0, 123, fx, alHead(r)), alTail(r))
}

// Push `v.sqrt` of `(vec f32 4)` (`f32x4.sqrt`, 227) or `(vec f64 2)` (`f64x2.sqrt`, 239) onto the Wasm stack.
func xaBeWasmPushVsqrt(ins any, fx any, mc any, acc any) any {
	src := alHead(xaAirInstArgs(ins))
	ety := nth(0, xaBeWasmVinfo(xaBeWasmVopTy(src, fx)))
	code := func() any {
		if alEqual(ety, "f32") {
			return 227
		} else if alEqual(ety, "f64") {
			return 239
		} else {
			panic(alCat("unsupported on wasm32: v.sqrt on ", ety))
		}
	}()
	r := xaBeWasmOp(src, 123, nil, fx, mc, acc)
	return alCons(xaObjWasmSimd(code, alHead(r)), alTail(r))
}

// Lower `v.sqrt` into its v128 destination, lane-wise IEEE-754 exactly like `l.fsqrt`.
func xaBeWasmEmitVsqrt(ins any, fx any, mc any, acc any) any {
	d0 := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	r := xaBeWasmPushVsqrt(ins, fx, mc, acc)
	return alCons(xaBeWasmSet(d0, 123, fx, alHead(r)), alTail(r))
}

// Push lane k of float vector op as an f64 (f32 lanes promoted exactly). Returns (acc . mc).
func xaBeWasmVlaneF64(op any, ety any, k any, fx any, mc any, acc any) any {
	r := xaBeWasmOp(op, 123, nil, fx, mc, acc)
	return alCons(func() any { if alEqual(ety, "f32") { return alCons(187, xaObjWasmSimdLane(31, k, alHead(r))) }; return xaObjWasmSimdLane(33, k, alHead(r)) }(), alTail(r))
}

// Push lane k of integer vector op as an i64, sign-extended from the lane width. Returns (acc . mc).
func xaBeWasmVlaneI64(op any, ety any, k any, fx any, mc any, acc any) any {
	r := xaBeWasmOp(op, 123, nil, fx, mc, acc)
	return alCons(xaBeWasmStrCase(
		ety,
		"i8"(alCons(172, xaObjWasmSimdLane(21, k, alHead(r)))),
		"i16"(alCons(172, xaObjWasmSimdLane(24, k, alHead(r)))),
		"i32"(alCons(172, xaObjWasmSimdLane(27, k, alHead(r)))),
		else_(xaObjWasmSimdLane(29, k, alHead(r))),
	), alTail(r))
}

// Prepend n lanes of the eb-byte little-endian two's-complement image of integer v (v128.const immediate bytes).
func xaBeWasmVconstRep(v any, eb any, n any, acc any) any {
	if (n <= 0) {
		return acc
	} else {
		return xaBeWasmVconstRep(v, eb, alWrap((n - 1)), xaObjWasmLe(v, eb, acc))
	}
}

// Lower v.broadcast: an integer immediate on integer lanes becomes v128.const (the low lane bits of the value), any
// other source a splat (i64 sources wrapped to i32 for i8/i16/i32 lanes, which keeps the low lane bits exactly).
func xaBeWasmEmitVpack(ins any, fx any, mc any, acc any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	rem := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return alTail(args) }; return args }()
	a0 := nth(0, rem)
	a1 := nth(1, rem)
	d := alHead(xaAirInstDsts(ins))
	hiP := alEqual(op, "v.packh")
	vecP := alOr(hiP, func() any { return xaAirVVecTypeP(xaBeWasmVopTy(a0, fx)) })
	if alTruthy(vecP) {
		r0 := xaBeWasmOp(a0, 123, nil, fx, mc, acc)
		r1 := xaBeWasmOp(a1, 123, nil, fx, alTail(r0), alHead(r0))
		lanes := func() any { if alTruthy(hiP) { return []any{8, 9, 10, 11, 12, 13, 14, 15, 24, 25, 26, 27, 28, 29, 30, 31} }; return []any{0, 1, 2, 3, 4, 5, 6, 7, 16, 17, 18, 19, 20, 21, 22, 23} }()
		s1 := xaObjWasmSimdBytes(13, lanes, alHead(r1))
		return alCons(xaBeWasmSet(xaAirVDstName(d), 123, fx, s1), alTail(r1))
	} else {
		r0 := xaBeWasmOp(a0, 124, nil, fx, mc, acc)
		s0 := xaObjWasmSimd(20, alHead(r0))
		r1 := xaBeWasmOp(a1, 124, nil, fx, alTail(r0), s0)
		s1 := xaObjWasmSimdLane(34, 1, alHead(r1))
		return alCons(xaBeWasmSet(xaAirVDstName(d), 123, fx, s1), alTail(r1))
	}
}

func xaBeWasmEmitVbcast(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	hasTy := alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))
	src := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
	d := alHead(xaAirInstDsts(ins))
	vi := xaBeWasmVinfo(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return xaAirVDstType(d) }())
	ety := nth(0, vi)
	fl := xaBeWasmVflP(ety)
	r := func() any {
		if (alEq(xaAirVOpTag(src), alSym("imm-i")) && (!alTruthy(fl))) {
			return alCons(xaBeWasmVconstRep(xaAirVOpArg1(src), nth(2, vi), nth(1, vi), xaObjWasmSimd(12, acc)), mc)
		} else {
			r0 := xaBeWasmOp(
				src,
				func() any {
					if alEqual(ety, "f64") {
						return 124
					} else if alEqual(ety, "f32") {
						return 125
					} else {
						return 126
					}
				}(),
				nil,
				fx,
				mc,
				acc,
			)
			a0 := func() any { if (alTruthy(fl) || alEqual(ety, "i64")) { return alHead(r0) }; return alCons(167, alHead(r0)) }()
			return alCons(xaObjWasmSimd(
				xaBeWasmStrCase(ety, "i8"(15), "i16"(16), "i32"(17), "i64"(18), "f32"(19), else_(20)),
				a0,
			), alTail(r0))
		}
	}()
	return alCons(xaBeWasmSet(xaAirVDstName(d), 123, fx, alHead(r)), alTail(r))
}

// Lower v.extract of scalar lane k: integer lanes sign-extended into the i64 local (the canonical narrow form, as
// AArch64 SMOV), float lanes into their f32/f64 local. Vector-part extraction needs a 256-bit source and fails closed.
func xaBeWasmEmitVextract(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	rem := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return alTail(args) }; return args }()
	src := nth(0, rem)
	k := xaAirVOpArg1(nth(1, rem))
	d := alHead(xaAirInstDsts(ins))
	vi := xaBeWasmVinfo(xaBeWasmVopTy(src, fx))
	ety := nth(0, vi)
	chk := func() any { if (pairp(xaAirVDstType(d)) || (!numberp(k)) || (k < 0) || (k >= nth(1, vi))) { return func() any { panic(alCat("unsupported on wasm32: v.extract lane ", formatSexp(nth(1, rem)))) }() }; return true }()
	r := func() any { if alTruthy(xaBeWasmVflP(ety)) { return xaBeWasmOp(src, 123, nil, fx, mc, acc) }; return xaBeWasmVlaneI64(src, ety, k, fx, mc, acc) }()
	pr := func() any {
		if alEqual(ety, "f32") {
			return alCons(125, xaObjWasmSimdLane(31, k, alHead(r)))
		} else if alEqual(ety, "f64") {
			return alCons(124, xaObjWasmSimdLane(33, k, alHead(r)))
		} else {
			return alCons(126, alHead(r))
		}
	}()
	return alCons(xaBeWasmSet(xaAirVDstName(d), alHead(pr), fx, alTail(pr)), alTail(r))
}

// Lower v.movemask: the lane sign bits in lane order (bit i from lane i, like pmovmskb / movmskps) through
// i8x16/i16x8/i32x4/i64x2.bitmask, zero-extended to the i64 destination.
func xaBeWasmEmitVmovemask(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	src := func() any { if alEq(xaAirVOpTag(alHead(args)), alSym("imm-type")) { return nth(1, args) }; return alHead(args) }()
	ety := nth(0, xaBeWasmVinfo(xaBeWasmVopTy(src, fx)))
	code := func() any {
		if alEqual(ety, "i8") {
			return 100
		} else if alEqual(ety, "i16") {
			return 132
		} else if (alEqual(ety, "i32") || alEqual(ety, "f32")) {
			return 164
		} else {
			return 196
		}
	}()
	r := xaBeWasmOp(src, 123, nil, fx, mc, acc)
	return alCons(xaBeWasmSet(
		xaAirVDstName(alHead(xaAirInstDsts(ins))),
		126,
		fx,
		alCons(173, xaObjWasmSimd(code, alHead(r))),
	), alTail(r))
}

// Lower v.widen of the low lanes to double width (the verified forms): i64x2.extend_low_i32x4_s for i32 -> i64 and
// f64x2.promote_low_f32x4 for f32 -> f64.
func xaBeWasmEmitVwiden(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	hasTy := alEq(xaAirVOpTag(alHead(args)), alSym("imm-type"))
	src := func() any { if alTruthy(hasTy) { return nth(1, args) }; return alHead(args) }()
	d := alHead(xaAirInstDsts(ins))
	dety := nth(
		0,
		xaBeWasmVinfo(func() any { if alTruthy(hasTy) { return xaAirVOpArg1(alHead(args)) }; return xaAirVDstType(d) }()),
	)
	sety := nth(0, xaBeWasmVinfo(xaBeWasmVopTy(src, fx)))
	code := func() any {
		if (alEqual(dety, "i64") && alEqual(sety, "i32")) {
			return 199
		} else if (alEqual(dety, "f64") && alEqual(sety, "f32")) {
			return 95
		} else {
			panic(alCat("unsupported on wasm32: v.widen ", alCat(sety, alCat(" -> ", dety))))
		}
	}()
	r := xaBeWasmOp(src, 123, nil, fx, mc, acc)
	return alCons(xaBeWasmSet(xaAirVDstName(d), 123, fx, xaObjWasmSimd(code, alHead(r))), alTail(r))
}

// Fold integer lanes k..n-1 of src into the i64 accumulator local tb with reduction rop (min/max select the lane
// on lane < acc / lane > acc, as the AArch64 csel fold).
func xaBeWasmVredI(rop any, src any, ety any, k any, n any, fx any, mc any, acc any) any {
	if (k >= n) {
		return alCons(acc, mc)
	} else {
		tb := alGet(fx, "tb")
		tc := alGet(fx, "tc")
		r := xaBeWasmVlaneI64(src, ety, k, fx, mc, acc)
		a1 := func() any {
			if (alEqual(rop, "min") || alEqual(rop, "max")) {
				return xaBeWasmAsm(
					alHead(r),
					lset(tc),
					lget(tc),
					lget(tb),
					lget(tc),
					lget(tb),
					op(func() any { if alEqual(rop, "min") { return 83 }; return 85 }()),
					select_(),
					lset(tb),
				)
			} else {
				return xaBeWasmAsm(
					alHead(r),
					lget(tb),
					op(
						xaBeWasmStrCase(
							rop,
							"mul"(126),
							"and"(131),
							"or"(132),
							"xor"(133),
							"add"(124),
							else_(func() any { panic(alCat("unsupported on wasm32: v.reduce ", rop)) }()),
						),
					),
					lset(tb),
				)
			}
		}()
		return xaBeWasmVredI(rop, src, ety, alWrap((k + 1)), n, fx, alTail(r), a1)
	}
}

// Fold float lanes k..n-1 of src into the f64 accumulator local tf: add/mul in lane order, min/max keeping a NaN
// accumulator, else taking a NaN lane, else the ordered min/max (the AArch64 kit's fold, bit for bit).
func xaBeWasmVredF(rop any, src any, ety any, k any, n any, fx any, mc any, acc any) any {
	if (k >= n) {
		return alCons(acc, mc)
	} else {
		tf := alGet(fx, "tf")
		tf2 := alGet(fx, "tf2")
		r := xaBeWasmVlaneF64(src, ety, k, fx, mc, acc)
		a1 := func() any {
			if (alEqual(rop, "min") || alEqual(rop, "max")) {
				return xaBeWasmAsm(
					alHead(r),
					lset(tf2),
					lget(tf),
					lget(tf2),
					lget(tf),
					lget(tf),
					op(98),
					lget(tf),
					lget(tf2),
					op(func() any { if alEqual(rop, "min") { return 101 }; return 102 }()),
					op(114),
					select_(),
					lset(tf),
				)
			} else {
				return xaBeWasmAsm(
					alHead(r),
					lset(tf2),
					lget(tf),
					lget(tf2),
					op(
						xaBeWasmStrCase(
							rop,
							"mul"(162),
							"add"(160),
							else_(func() any { panic(alCat("unsupported on wasm32: v.reduce ", rop)) }()),
						),
					),
					lset(tf),
				)
			}
		}()
		return xaBeWasmVredF(rop, src, ety, alWrap((k + 1)), n, fx, alTail(r), a1)
	}
}

// Keep the reduction accumulator on the stack in lane order, including f32's wide intermediate.
func xaBeWasmVredStack(code any, src any, ety any, k any, n any, fx any, mc any, acc any) any {
	if (k >= n) {
		return alCons(acc, mc)
	} else {
		r := func() any { if alTruthy(xaBeWasmVflP(ety)) { return xaBeWasmVlaneF64(src, ety, k, fx, mc, acc) }; return xaBeWasmVlaneI64(src, ety, k, fx, mc, acc) }()
		return xaBeWasmVredStack(
			code,
			src,
			ety,
			alWrap((k + 1)),
			n,
			fx,
			alTail(r),
			func() any { if (k == 0) { return alHead(r) }; return alCons(code, alHead(r)) }(),
		)
	}
}

// Select a stack-fold instruction only where the scalar lane order and operand types stay unchanged.
func xaBeWasmVredStackOp(rop any, ety any) any {
	if alTruthy(xaBeWasmVflP(ety)) {
		return xaBeWasmStrCase(rop, "add"(160), "mul"(162), else_(nil))
	} else {
		return xaBeWasmStrCase(rop, "add"(124), "mul"(126), "and"(131), "or"(132), "xor"(133), else_(nil))
	}
}

// Lower v.reduce (add mul and or xor min max, default add) of all lanes in lane order: integer lanes in i64 then
// wrapped to the lane width, float lanes in f64 with one final rounding for f32.
func xaBeWasmEmitVreduce(ins any, fx any, mc any, acc any) any {
	args := xaAirInstArgs(ins)
	hasRop := alEq(xaAirVOpTag(alHead(args)), alSym("imm-sym"))
	rop := func() any { if alTruthy(hasRop) { return stringDowncase(alStr(xaAirVOpArg1(alHead(args)))) }; return "add" }()
	rem := func() any { if alTruthy(hasRop) { return alTail(args) }; return args }()
	src := func() any { if alEq(xaAirVOpTag(alHead(rem)), alSym("imm-type")) { return nth(1, rem) }; return alHead(rem) }()
	vi := xaBeWasmVinfo(xaBeWasmVopTy(src, fx))
	ety := nth(0, vi)
	d0 := xaAirVDstName(alHead(xaAirInstDsts(ins)))
	code := xaBeWasmVredStackOp(rop, ety)
	if (!(code == nil)) {
		r := xaBeWasmVredStack(code, src, ety, 0, nth(1, vi), fx, mc, acc)
		a := alHead(r)
		return alCons(func() any {
			if alEqual(ety, "f32") {
				return xaBeWasmSet(d0, 125, fx, alCons(182, a))
			} else if alEqual(ety, "f64") {
				return xaBeWasmSet(d0, 124, fx, a)
			} else {
				return xaBeWasmSet(d0, 126, fx, xaBeWasmWrap(ety, a))
			}
		}(), alTail(r))
	} else if alTruthy(xaBeWasmVflP(ety)) {
		tf := alGet(fx, "tf")
		r0 := xaBeWasmVlaneF64(src, ety, 0, fx, mc, acc)
		r1 := xaBeWasmVredF(rop, src, ety, 1, nth(1, vi), fx, alTail(r0), xaObjWasmLocalSet(tf, alHead(r0)))
		a2 := xaObjWasmLocalGet(tf, alHead(r1))
		return alCons(func() any { if alEqual(ety, "f32") { return xaBeWasmSet(d0, 125, fx, alCons(182, a2)) }; return xaBeWasmSet(d0, 124, fx, a2) }(), alTail(r1))
	} else {
		tb := alGet(fx, "tb")
		r0 := xaBeWasmVlaneI64(src, ety, 0, fx, mc, acc)
		r1 := xaBeWasmVredI(rop, src, ety, 1, nth(1, vi), fx, alTail(r0), xaObjWasmLocalSet(tb, alHead(r0)))
		return alCons(xaBeWasmSet(d0, 126, fx, xaBeWasmWrap(ety, xaObjWasmLocalGet(tb, alHead(r1)))), alTail(r1))
	}
}

// SIMD128-lowered v.* ops beyond v.load / v.store / v.zeroupper (used by the fail-closed pre-scan).
func xaBeWasmSimdOpP(op any) any {
	return (alEqual(op, "v.add") ||
		alEqual(op, "v.sub") ||
		alEqual(op, "v.mul") ||
		alEqual(op, "v.min") ||
		alEqual(op, "v.max") ||
		alEqual(op, "v.and") ||
		alEqual(op, "v.or") ||
		alEqual(op, "v.xor") ||
		alEqual(op, "v.cmpeq") ||
		alEqual(op, "v.cmpgt") ||
		alEqual(op, "v.fma") ||
		alEqual(op, "v.sdot") ||
		alEqual(op, "v.broadcast") ||
		alEqual(op, "v.pack") ||
		alEqual(op, "v.packh") ||
		alEqual(op, "v.extract") ||
		alEqual(op, "v.movemask") ||
		alEqual(op, "v.widen") ||
		alEqual(op, "v.reduce") ||
		alEqual(op, "v.div") ||
		alEqual(op, "v.sqrt") ||
		alEqual(op, "v.f16.widen") ||
		alEqual(op, "v.f16.narrow"))
}

// Whether op is a v.* vector op (the fail-closed pre-scan width-checks every one of them).
func xaBeWasmVopP(op any) any {
	return (stringp(op) && (alLen(op) > 2) && alEqual(alSub(op, 0, 2), "v."))
}

// Whether vector type ty is a 16-byte (vec T N), the only width SIMD128 holds in one v128.
func xaBeWasmV128TyP(ty any) any {
	return (pairp(ty) && alEq(alHead(ty), alSym("vec")) && (nth(3, xaBeA64VecInfo(ty)) == 16))
}

// Whether any vector type among the dsts types is not 16 bytes wide.
func xaBeWasmVWideDstsP(dsts any) any {
	if (dsts == nil) {
		return nil
	} else if alTruthy(xaBeWasmVWideTyP(xaAirVDstType(alHead(dsts)))) {
		return true
	} else {
		return xaBeWasmVWideDstsP(alTail(dsts))
	}
}

// Whether ty is a (vec T N) type that is not 16 bytes wide (scalar types are never wide).
func xaBeWasmVWideTyP(ty any) any {
	return (pairp(ty) && alEq(alHead(ty), alSym("vec")) && (!alTruthy(xaBeWasmV128TyP(ty))))
}

// Whether v.* op names a vector type SIMD128 cannot hold: a v.load / v.store whose leading imm-type is not a 16-byte
// vector, any other v.* op whose leading imm-type or result is a vector of another width (every vector operand is
// some v.* op's result, so checking all of them covers every operand too).
func xaBeWasmVWideP(op any, args any, dsts any) any {
	a0 := func() any { if pairp(args) { return alHead(args) }; return nil }()
	ty := func() any { if alEq(xaAirVOpTag(a0), alSym("imm-type")) { return xaAirVOpArg1(a0) }; return nil }()
	if (alEqual(op, "v.load") || alEqual(op, "v.store")) {
		return (!alTruthy(xaBeWasmV128TyP(ty)))
	} else if alTruthy(xaBeWasmVWideTyP(ty)) {
		return true
	} else {
		return xaBeWasmVWideDstsP(dsts)
	}
}

// Pass 1 of bytecode peephole: elide single-use `local.set L; local.get L`, self-copy `local.get L; local.set L`,
// dead `local.tee L` (0 gets), and turn dead `local.set L` into `drop`.
func xaBeWasmPeepDeadRw(xs any, np any, gc any, sc any, tc any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(alHead(xs)) {
		return xaBeWasmPeepDeadRw(alTail(xs), np, gc, sc, tc, alCons(alHead(xs), acc))
	} else if (alHead(xs) == 34) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r1)
		if ((idx >= np) && (alGet(gc, idx) == nil)) {
			return xaBeWasmPeepDeadRw(alTail(r1), np, gc, sc, tc, acc)
		} else {
			cp := xaObjWasmPpCopyImm(34, alTail(xs), alCons(34, acc))
			return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
		}
	} else if (alHead(xs) == 32) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r1)
		sk := xaObjWasmPpSkipDbg(alTail(r1), acc)
		r2 := alHead(sk)
		if (pairp(r2) &&
			(!pairp(alHead(r2))) &&
			(alHead(r2) == 33) &&
			(alHead(xaObjWasmPpUleb(alTail(r2), 0, 1)) == idx)) {
			return xaBeWasmPeepDeadRw(alTail(xaObjWasmPpUleb(alTail(r2), 0, 1)), np, gc, sc, tc, alTail(sk))
		} else {
			cp := xaObjWasmPpCopyImm(32, alTail(xs), alCons(32, acc))
			return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
		}
	} else if (alHead(xs) == 33) {
		r1 := xaObjWasmPpUleb(alTail(xs), 0, 1)
		idx := alHead(r1)
		rest := alTail(r1)
		if ((idx >= np) && (alGet(gc, idx) == nil) && (alGet(tc, idx) == nil)) {
			return xaBeWasmPeepDeadRw(rest, np, gc, sc, tc, alCons(26, acc))
		} else if ((idx >= np) &&
			alEqual(alGet(sc, idx), 1) &&
			alEqual(alGet(gc, idx), 1) &&
			(alGet(tc, idx) == nil)) {
			sk := xaObjWasmPpSkipDbg(rest, acc)
			rest2 := alHead(sk)
			if (pairp(rest2) && (!pairp(alHead(rest2))) && (alHead(rest2) == 32)) {
				r2 := xaObjWasmPpUleb(alTail(rest2), 0, 1)
				if (alHead(r2) == idx) {
					return xaBeWasmPeepDeadRw(alTail(r2), np, gc, sc, tc, alTail(sk))
				} else {
					cp := xaObjWasmPpCopyImm(33, alTail(xs), alCons(33, acc))
					return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
				}
			} else {
				cp := xaObjWasmPpCopyImm(33, alTail(xs), alCons(33, acc))
				return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
			}
		} else {
			cp := xaObjWasmPpCopyImm(33, alTail(xs), alCons(33, acc))
			return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
		}
	} else {
		cp := xaObjWasmPpCopyImm(alHead(xs), alTail(xs), alCons(alHead(xs), acc))
		return xaBeWasmPeepDeadRw(alHead(cp), np, gc, sc, tc, alTail(cp))
	}
}

// Fold identity `i32.const 1; i32.and` (after bool), `i32.const -1; i32.and`, or `i64.const -1; i64.and`.
func xaBeWasmPeepAndId(andOp any, nextPrev any, rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == andOp)) {
		return []any{alTail(r), nextPrev, alTail(sk)}
	} else {
		return nil
	}
}

// Match `i64.const 3; i64.shl; [i64.const 8*K; i64.add/sub;] i64.const 3; i64.shr_s` right after a 32-bit or
// narrower i64 producer (`i64.extend_i32_{s,u}` or `i64.load{8,16,32}_{s,u}`), unscaling `8*K -> K` (saving 6+ B).
func xaBeWasmPeepNarrowUnscale(afterProd any, accProd any) any {
	sk1 := xaObjWasmPpSkipDbg(afterProd, accProd)
	r1 := alHead(sk1)
	if (!(pairp(r1) &&
		(!pairp(alHead(r1))) &&
		(alHead(r1) == 66) &&
		pairp(alTail(r1)) &&
		(!pairp(alHead(alTail(r1)))) &&
		(alHead(alTail(r1)) == 3))) {
		return nil
	} else {
		sk2 := xaObjWasmPpSkipDbg(alTail(alTail(r1)), alTail(sk1))
		r2 := alHead(sk2)
		if (!(pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 134))) {
			return nil
		} else {
			sk3 := xaObjWasmPpSkipDbg(alTail(r2), alTail(sk2))
			r3 := alHead(sk3)
			if (!(pairp(r3) && (!pairp(alHead(r3))) && (alHead(r3) == 66) && pairp(alTail(r3)))) {
				return nil
			} else {
				sl := xaBeWasmPeepSleb(alTail(r3), 0, 1)
				cv := alHead(sl)
				sk4 := xaObjWasmPpSkipDbg(alTail(sl), alTail(sk3))
				r4 := alHead(sk4)
				if (alEqual(cv, 3) && pairp(r4) && (!pairp(alHead(r4))) && (alHead(r4) == 135)) {
					return []any{alTail(r4), nil, alTail(sk4)}
				} else if (numberp(cv) &&
					(cv >= -2147483648) &&
					(cv <= 2147483640) &&
					((cv & 7) == 0) &&
					pairp(r4) &&
					(!pairp(alHead(r4))) &&
					((alHead(r4) == 124) || (alHead(r4) == 125))) {
					aop := alHead(r4)
					sk5 := xaObjWasmPpSkipDbg(alTail(r4), alTail(sk4))
					r5 := alHead(sk5)
					if (!(pairp(r5) &&
						(!pairp(alHead(r5))) &&
						(alHead(r5) == 66) &&
						pairp(alTail(r5)) &&
						(!pairp(alHead(alTail(r5)))) &&
						(alHead(alTail(r5)) == 3))) {
						return nil
					} else {
						sk6 := xaObjWasmPpSkipDbg(alTail(alTail(r5)), alTail(sk5))
						r6 := alHead(sk6)
						if (pairp(r6) && (!pairp(alHead(r6))) && (alHead(r6) == 135)) {
							k := alShr(cv, 3)
							a1 := func() any { if (k == 0) { return alTail(sk6) }; return alCons(aop, xaObjWasmI64Const(k, alTail(sk6))) }()
							return []any{alTail(r6), nil, a1}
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
}

// Split list `xs` at `k`, returning `(cons prefix-rev tail)`.
// local
func xaBeWasmSplitAt(xs any, k any, acc any) any {
	if ((xs == nil) || (k <= 0)) {
		return alCons(reverse(acc), xs)
	} else {
		return xaBeWasmSplitAt(alTail(xs), alWrap((k - 1)), alCons(alHead(xs), acc))
	}
}

// Classify function name `nm` + approximate token count `ntok` into a 1-char LZ77 cluster prefix:
// "0" = runtime `rt_*`, "1" = small getters/stubs (`<= 45` tokens), "2" = `make-*` constructors, "3" = other.
// local
func xaBeWasmKindPfx(nm any, ntok any) any {
	n := alLen(nm)
	if ((n >= 3) && alEqual(alSub(nm, 0, 3), "rt_")) {
		return "0"
	} else if (ntok <= 45) {
		return "1"
	} else if alTruthy(func() any {
		sl := stringFind(nm, "/make-", 0)
		return ((sl >= 0) || ((n >= 5) && alEqual(alSub(nm, 0, 5), "make-")))
	}()) {
		return "2"
	} else {
		return "3"
	}
}

// Build map `old-idx -> func-name` from `nms` starting at `i`.
// local
func xaBeWasmNmMap(nms any, i any, m any) any {
	if (nms == nil) {
		return m
	} else {
		return xaBeWasmNmMap(alTail(nms), alWrap((i + 1)), alPut(m, i, alHead(nms)))
	}
}

// Lexicographic byte comparison `a < b` (tail-recursive, Stage-0 safe).
// local
func xaBeWasmStrLt(a any, b any, i any, na any, nb any) any {
	if (i >= na) {
		return (na < nb)
	} else if (i >= nb) {
		return nil
	} else {
		ca := alAt(a, i)
		cb := alAt(b, i)
		if (ca == cb) {
			return xaBeWasmStrLt(a, b, alWrap((i + 1)), na, nb)
		} else {
			return (ca < cb)
		}
	}
}

// Compare two `(name . (old-idx . fn-rec))` entries by `(name, old-idx)` ascending.
// local
func xaBeWasmNmLt(a any, b any) any {
	sa := alHead(a)
	sb := alHead(b)
	if alEqual(sa, sb) {
		return (alHead(alTail(a)) < alHead(alTail(b)))
	} else {
		return xaBeWasmStrLt(sa, sb, 0, alLen(sa), alLen(sb))
	}
}

// Merge two name-sorted entry lists.
// local
func xaBeWasmNmMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaObjWasmPpRevcat(b, acc)
	} else if (b == nil) {
		return xaObjWasmPpRevcat(a, acc)
	} else if alTruthy(xaBeWasmNmLt(alHead(a), alHead(b))) {
		return xaBeWasmNmMerge(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaBeWasmNmMerge(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Merge adjacent sorted run pairs in one tail-recursive pass.
// local
func xaBeWasmNmPass(runs any, acc any) any {
	if (runs == nil) {
		return acc
	} else if (alTail(runs) == nil) {
		return alCons(alHead(runs), acc)
	} else {
		return xaBeWasmNmPass(
			alTail(alTail(runs)),
			alCons(reverse(xaBeWasmNmMerge(alHead(runs), alHead(alTail(runs)), nil)), acc),
		)
	}
}

// Repeatedly merge name-sorted runs until one sorted list remains (tail-recursive, Stage-0 safe).
// local
func xaBeWasmNmFold(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaBeWasmNmFold(xaBeWasmNmPass(runs, nil))
	}
}

// Count non-`dbg` tokens in a reversed body so `-g` DWARF markers never alter LZ77 function clustering.
// local
func xaBeWasmNodbgLen(xs any, n any) any {
	if (xs == nil) {
		return n
	} else if (pairp(alHead(xs)) && alEq(alHead(alHead(xs)), alSym("dbg"))) {
		return xaBeWasmNodbgLen(alTail(xs), n)
	} else {
		return xaBeWasmNodbgLen(alTail(xs), alWrap((n + 1)))
	}
}

// Re-key cold hot-entries with `((cat kind-pfx nm) . (old-idx . fn-rec))` for LZ77-friendly clustering.
// local
func xaBeWasmRekeyNm(es any, nmM any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		idx := alHead(alTail(e))
		revBody := nth(2, alTail(alTail(e)))
		nm := func() any {
			v := alGet(nmM, idx)
			if (v == nil) {
				return ""
			} else {
				return v
			}
		}()
		k := alCat(xaBeWasmKindPfx(nm, xaBeWasmNodbgLen(revBody, 0)), nm)
		return xaBeWasmRekeyNm(alTail(es), nmM, alCons(alCons(k, alTail(e)), acc))
	}
}

// Partition hot-entries `es` into `(cons named unnamed)` using `nm-m`, keeping unnamed thunks for the contiguous tail.
// local
func xaBeWasmSplitNamed(es any, nmM any, named any, unnamed any) any {
	if (es == nil) {
		return alCons(reverse(named), reverse(unnamed))
	} else {
		e := alHead(es)
		idx := alHead(alTail(e))
		if (xaBeWasmDebugName(alGet(nmM, idx)) == nil) {
			return xaBeWasmSplitNamed(alTail(es), nmM, named, alCons(alCons("", alTail(e)), unnamed))
		} else {
			return xaBeWasmSplitNamed(alTail(es), nmM, alCons(e, named), unnamed)
		}
	}
}

// Order surviving functions for `--wasm-compact`: top `128 - nimp` hottest named callees in 1-byte ULEB128 indices,
// remaining named functions clustered by `(kind, name)` for Gzip LZ77 matches, and unnamed thunks at the tail.
// local
func xaBeWasmCompactOrder(fs any, nimp any, seen any, allNms any) any {
	cnts := xaObjWasmPpCallCounts(fs, nimp, seen, map[any]any{})
	sorted := xaObjWasmPpSortHot(xaObjWasmPpHotEnts(fs, nimp, seen, cnts, nil))
	nmM := xaBeWasmNmMap(allNms, 0, map[any]any{})
	part := xaBeWasmSplitNamed(sorted, nmM, nil, nil)
	sp := xaBeWasmSplitAt(alHead(part), alWrap((128 - nimp)), nil)
	hot := alHead(sp)
	cold := xaBeWasmNmFold(xaObjWasmPpHotRuns(xaBeWasmRekeyNm(alTail(sp), nmM, nil), nil))
	thunks := xaBeWasmNmFold(xaObjWasmPpHotRuns(alTail(part), nil))
	return xaAppendFast(hot, xaAppendFast(cold, thunks))
}

// Compact Wasm32 shaker: places the top `128 - nimp` hottest named callees in 1-byte ULEB128 indices `nimp..127`,
// clusters remaining named functions by `(kind, name)` for Gzip LZ77 matches, and keeps unnamed thunks at the tail.
func xaBeWasmShakeCompact(fs any, nimp any, roots any, allNms any) any {
	seen := xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, map[any]any{}), map[any]any{})
	impM := xaObjWasmPpImpMap(0, nimp, map[any]any{})
	if (alWrap((nimp + alLen(seen))) <= 128) {
		remap := xaObjWasmPpRenum(fs, nimp, nimp, seen, impM)
		return alCons(xaObjWasmPpKeep(fs, nimp, seen, remap, nil), remap)
	} else {
		ordered := xaBeWasmCompactOrder(fs, nimp, seen, allNms)
		remap := xaObjWasmPpHotRenum(ordered, nimp, impM)
		return alCons(xaObjWasmPpHotKeep(ordered, remap, nil), remap)
	}
}

// Like `xa-be-wasm-shake-compact`, returning `(list funcs remap exact-dbg-rows lmaps)` so `-g` preserves exact Code bytes.
func xaBeWasmShakeCompactDbg(fs any, nimp any, roots any, allNms any) any {
	seen := xaObjWasmPpReach(roots, xaObjWasmPpCallmap(fs, nimp, map[any]any{}), map[any]any{})
	impM := xaObjWasmPpImpMap(0, nimp, map[any]any{})
	if (alWrap((nimp + alLen(seen))) <= 128) {
		remap := xaObjWasmPpRenum(fs, nimp, nimp, seen, impM)
		kr := xaObjWasmPpKeepDbg(fs, nimp, seen, remap, nil, nil, nil)
		return []any{nth(0, kr), remap, nth(1, kr), nth(2, kr)}
	} else {
		ordered := xaBeWasmCompactOrder(fs, nimp, seen, allNms)
		remap := xaObjWasmPpHotRenum(ordered, nimp, impM)
		kr := xaObjWasmPpHotKeepDbg(ordered, remap, nil, nil, nil)
		return []any{nth(0, kr), remap, nth(1, kr), nth(2, kr)}
	}
}

// True when operand `opnd` is a non-heap-pointer immediate (`imm-i` within 61-bit fixnum range, or `imm-nil`/`imm-true`/`imm-bool`).
// Rejects wide BigInt `imm-i` constants (which lower to heap BigInt objects via `xbig_*` and MUST stay GC-rooted).
// local
func xaBeWasmImmConstOpndP(opnd any) any {
	tg := xaAirVOpTag(opnd)
	if (alEq(tg, alSym("imm-nil")) || alEq(tg, alSym("imm-true")) || alEq(tg, alSym("imm-bool"))) {
		return true
	} else if alEq(tg, alSym("imm-i")) {
		v := xaAirVOpArg1(opnd)
		return (numberp(v) && (!f64p(v)) && (v >= -1152921504606846976) && (v <= 1152921504606846975))
	} else {
		return nil
	}
}

// True when any block in `blks[i..nb-1]` carries the `"handler"` attribute (in-function catch handler).
// local
func xaBeWasmImmHasHndP(blks any, i int64, nb int64) any {
	if (i >= nb) {
		return nil
	} else if alTruthy(xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blks, i)), "handler")) {
		return true
	} else {
		return xaBeWasmImmHasHndP(blks, alWrap((i + 1)), nb)
	}
}

// Scan instructions of one block to collect proven non-heap-pointer (`fix` / `nil` / `t`) `val` names.
// In block 0 before any GC safepoint (and only when `has-hnd` is false, so failed `chk_i64` cannot jump to an
// in-function catch handler), `call.rt rt_wasm_chk_i64(v)` proves `v` is a tagged fixnum for its lifetime.
// local
func xaBeWasmImmInsts(insts any, i any, n any, immM any, immFns any, blk0P any, hasHnd any, safeSeen any, emptyNg any) any {
	if (i >= n) {
		return immM
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		dst := xaBeWasmGdDst(ins)
		m1 := func() any {
			if (alTruthy(dst) &&
				alEqual(op, "h.const") &&
				pairp(args) &&
				alTruthy(xaBeWasmImmConstOpndP(alHead(args)))) {
				return alPut(immM, dst, true)
			} else if (alTruthy(dst) && alEqual(op, "l.tag.fix")) {
				return alPut(immM, dst, true)
			} else if (alEqual(op, "call.rt") && pairp(args)) {
				cn := xaAirVCalleeName(args)
				if (alTruthy(dst) && (!alTruthy(hasHnd)) && alEqual(cn, "rt_wasm_sget_i64")) {
					return alPut(immM, dst, true)
				} else if (alTruthy(blk0P) &&
					(!alTruthy(hasHnd)) &&
					(!alTruthy(safeSeen)) &&
					alEqual(cn, "rt_wasm_chk_i64") &&
					(xaListLen(args) == 2) &&
					alEq(xaAirVOpTag(nth(1, args)), alSym("var"))) {
					return alPut(immM, xaAirVOpArg1(nth(1, args)), true)
				} else {
					return immM
				}
			} else if (alTruthy(dst) &&
				(alEqual(op, "call") || alEqual(op, "call.u")) &&
				pairp(args) &&
				(!(alGet(immFns, xaAirVCalleeName(args)) == nil))) {
				return alPut(immM, dst, true)
			} else {
				return immM
			}
		}()
		ss1 := alOr(
			safeSeen,
			func() any {
				return alAnd(blk0P, func() any { return xaBeWasmSafepointP(ins, emptyNg) })
			},
		)
		return xaBeWasmImmInsts(insts, alWrap((i + 1)), n, m1, immFns, blk0P, hasHnd, ss1, emptyNg)
	}
}

// Scan all blocks of `fn` to collect proven non-heap-pointer `val` names.
// local
func xaBeWasmImmBlks(blks any, bi any, nb any, immM any, immFns any, hasHnd any, emptyNg any) any {
	if (bi >= nb) {
		return immM
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		m1 := xaBeWasmImmInsts(insts, 0, xaAirVNinsts(insts), immM, immFns, (bi == 0), hasHnd, nil, emptyNg)
		return xaBeWasmImmBlks(blks, alWrap((bi + 1)), nb, m1, immFns, hasHnd, emptyNg)
	}
}

// True when every return terminator across `blks` yields a proven non-heap-pointer immediate (rejecting unknown forms).
// local
func xaBeWasmImmRetsOkP(blks any, bi any, nb any, immM any, immFns any) any {
	if (bi >= nb) {
		return true
	} else {
		b := xaAirVBlkAt(blks, bi)
		tm := xaAirBlkTerm(b)
		op := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		ta := func() any { if (tm == nil) { return nil }; return xaAirTermArgs(tm) }()
		ok := func() any {
			if alEqual(op, "ret") {
				return alAnd(
					(xaListLen(ta) == 1),
					func() any {
						return alOr(
							xaBeWasmImmConstOpndP(alHead(ta)),
							func() any {
								return (alEq(xaAirVOpTag(alHead(ta)), alSym("var")) &&
									(!(alGet(immM, xaAirVOpArg1(alHead(ta))) == nil)))
							},
						)
					},
				)
			} else if alEqual(op, "tailcall.rt") {
				return (pairp(ta) && alEqual(xaAirVCalleeName(ta), "rt_wasm_sget_i64"))
			} else if (alEqual(op, "tailcall") || alEqual(op, "tailcall.u")) {
				return (pairp(ta) && (!(alGet(immFns, xaAirVCalleeName(ta)) == nil)))
			} else if (alEqual(op, "jump") ||
				alEqual(op, "br") ||
				alEqual(op, "switch") ||
				alEqual(op, "trap") ||
				alEqual(op, "unreachable") ||
				alEqual(op, "h.case")) {
				return true
			} else {
				return nil
			}
		}()
		if alTruthy(ok) {
			return xaBeWasmImmRetsOkP(blks, alWrap((bi + 1)), nb, immM, immFns)
		} else {
			return nil
		}
	}
}

// Collect names of 1-val-return functions in `fns` whose return value is proven immediate (`fix`/`nil`/`t`).
func xaBeWasmImmRetRound(fns any, immFns any, acc any, emptyNg any) any {
	if (fns == nil) {
		return acc
	} else {
		fn := alHead(fns)
		rets := xaAirFnRets(fn)
		blks := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks)
		ok := alAnd(
			(xaListLen(rets) == 1),
			func() any {
				return alAnd(
					alEqual(alHead(rets), "val"),
					func() any {
						return alAnd(
							(nb > 0),
							func() any {
								return func() any {
									hh := xaBeWasmImmHasHndP(blks, 0, nb)
									im := xaBeWasmImmBlks(blks, 0, nb, map[any]any{}, immFns, hh, emptyNg)
									return xaBeWasmImmRetsOkP(blks, 0, nb, im, immFns)
								}()
							},
						)
					},
				)
			},
		)
		return xaBeWasmImmRetRound(
			alTail(fns),
			immFns,
			func() any { if alTruthy(ok) { return alPut(acc, xaAirFnName(fn), true) }; return acc }(),
			emptyNg,
		)
	}
}

// Stamp `"nogc-imm"` fact onto proven immediate `val` entries in `vt` while preserving all 6 SSA metadata fields.
// local
func xaBeWasmStampVt(ks any, vt any) any {
	if (ks == nil) {
		return vt
	} else {
		k := alHead(ks)
		e := alGet(vt, k)
		vt1 := func() any {
			if (pairp(e) &&
				alEqual(xaBeWasmTyname(nth(1, e)), "val") &&
				(!(alTruthy(xaAirVHasFactP(nth(2, e), "fix")))) &&
				(!(alTruthy(xaAirVHasFactP(nth(2, e), "nogc-imm"))))) {
				return alPut(vt, k, alCons(nth(0, e), alCons(nth(1, e), alCons(alCons("nogc-imm", nth(2, e)), alTail(alTail(alTail(e)))))))
			} else {
				return vt
			}
		}()
		return xaBeWasmStampVt(alTail(ks), vt1)
	}
}

// Stamp "nogc-imm" across all functions in `fns` using `imm-fns`.
func xaBeWasmStampImmFns(fns any, immFns any, emptyNg any, acc any) any {
	if (fns == nil) {
		return reverse(acc)
	} else {
		fn := alHead(fns)
		blks := xaAirFnBlocks(fn)
		nb := xaAirVNblks(blks)
		im := func() any { if (nb > 0) { return xaBeWasmImmBlks(blks, 0, nb, map[any]any{}, immFns, xaBeWasmImmHasHndP(blks, 0, nb), emptyNg) }; return map[any]any{} }()
		fn1 := func() any {
			if (alLen(im) == 0) {
				return fn
			} else {
				vt0 := xaAirFnValtbl(fn)
				vt1 := xaBeWasmStampVt(mapKeys(im), vt0)
				return xaAirMkFn(
					xaAirFnName(fn),
					xaAirFnParams(fn),
					xaAirFnRets(fn),
					xaAirFnEffects(fn),
					xaAirFnCaps(fn),
					blks,
					vt1,
					xaAirFnValord(fn),
					xaAirFnBlkidx(fn),
					xaAirFnAttrs(fn),
				)
			}
		}()
		return xaBeWasmStampImmFns(alTail(fns), immFns, emptyNg, alCons(fn1, acc))
	}
}

// Recompute cached `$g_tsb` from restored `$fp` (0 when `$fp == 0`, else `(fp - 8) - 8 * load_i32(fp - 8)`),
// using i32 scratch local `tmp` so unwind/host-return/reset paths never leave `$g_tsb` pointing at an unwound frame.
func xaBeWasmSyncTsbFromFp(tmp any, acc any) any {
	return xaBeWasmAsm(
		acc,
		gget(xaBeWasmGFp()),
		op(167),
		ltee(tmp),
		if_(64),
		lget(tmp),
		i32(8),
		op(107),
		ltee(tmp),
		lget(tmp),
		mem(40, 2, 0),
		i32(3),
		op(116),
		op(107),
		gset(xaBeWasmGTsb()),
		else_(),
		i32(0),
		gset(xaBeWasmGTsb()),
		end(),
	)
}

// Write `$g_tsb` from local `loc` strictly in `--wasm-compact` mode (zero readers exist in default mode).
func xaBeWasmSetTsbOpt(loc any, mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "compact")) {
		return xaBeWasmAsm(acc, lget(loc), gset(xaBeWasmGTsb()))
	} else {
		return acc
	}
}

// Zero `n` 8-byte GC shadow slots at `tsb`: direct `i64.store 0` for `n <= 4` avoids V8/JSC dynamic `memory.fill` stubs.
func xaBeWasmProZeroSlots(tsb any, n any, nb any, acc any) any {
	return xaBeWasmAsm(
		acc,
		lget(n),
		if_(64),
		lget(n),
		i32(4),
		op(77),
		if_(64),
		lget(tsb),
		i64(0),
		mem(55, 3, 0),
		lget(n),
		i32(2),
		op(79),
		if_(64),
		lget(tsb),
		i64(0),
		mem(55, 3, 8),
		lget(n),
		i32(3),
		op(79),
		if_(64),
		lget(tsb),
		i64(0),
		mem(55, 3, 16),
		lget(n),
		i32(4),
		op(70),
		if_(64),
		lget(tsb),
		i64(0),
		mem(55, 3, 24),
		end(),
		end(),
		end(),
		else_(),
		lget(tsb),
		i32(0),
		lget(nb),
		mfill(),
		end(),
		end(),
	)
}

// Sync `$g_tsb` from restored `$fp` strictly in `--wasm-compact` mode.
func xaBeWasmSyncTsbOpt(tmp any, mc any, acc any) any {
	if alTruthy(xaBeWasmO(mc, "compact")) {
		return xaBeWasmSyncTsbFromFp(tmp, acc)
	} else {
		return acc
	}
}

// Estimate post-treeing local count before coloring for `no-nat-pure` / `cold-wrap` eligibility.
func xaBeWasmEstNlocals(ntot any, kc any, srm any, trees any) any {
	d := alWrap((ntot - alWrap((alLen(kc) + alWrap((alLen(srm) + alLen(trees)))))))
	if (d < 0) {
		return 0
	} else {
		return d
	}
}

// Seed `mchk` with proven linear-memory span `[0, align8(N))` right after a constant-size `l.alloc`.
func xaBeWasmMchkAllocSeed(ins any) any {
	if (!(alEqual(alStr(xaAirInstOp(ins)), "l.alloc"))) {
		return map[any]any{}
	} else {
		args := xaAirInstArgs(ins)
		ds := xaAirInstDsts(ins)
		if (pairp(args) && pairp(ds) && alTruthy(xaBeWasmAllocImmP(nth(0, args)))) {
			sz := xaBeWasmAlign(xaAirVOpArg1(nth(0, args)), 8)
			if (sz >= 8) {
				return alPut(map[any]any{}, alStr(xaAirVDstName(alHead(ds))), alPut(map[any]any{}, 0, sz))
			} else {
				return map[any]any{}
			}
		} else {
			return map[any]any{}
		}
	}
}

// Map both `flbl` and `clbl` entries of `fn-lbl-map` to their AIR function names in `m`.
// local
func xaBeWasmMvnFlmMap(ks any, flm any, m any) any {
	if (ks == nil) {
		return m
	} else {
		nm := alHead(ks)
		h := alGet(flm, nm)
		m1 := func() any { if (pairp(h) && stringp(nth(0, h))) { return alPut(m, nth(0, h), nm) }; return m }()
		m2 := func() any { if (pairp(h) && pairp(alTail(h)) && stringp(nth(1, h))) { return alPut(m1, nth(1, h), nm) }; return m1 }()
		return xaBeWasmMvnFlmMap(alTail(ks), flm, alPut(m2, nm, nm))
	}
}

// Map runtime label map `rt-name -> flbl` into `lbl->fn` map `m`.
// local
func xaBeWasmMvnRlmMap(ks any, rlm any, m any) any {
	if (ks == nil) {
		return m
	} else {
		nm := alHead(ks)
		l := alGet(rlm, nm)
		return xaBeWasmMvnRlmMap(
			alTail(ks),
			rlm,
			func() any { if stringp(l) { return alPut(alPut(m, l, nm), nm, nm) }; return alPut(m, nm, nm) }(),
		)
	}
}

// Record identity entries `name -> name` for all AIR functions in `fns`.
// local
func xaBeWasmMvnFnIds(fns any, m any) any {
	if (fns == nil) {
		return m
	} else {
		return xaBeWasmMvnFnIds(alTail(fns), alPut(m, xaAirFnName(alHead(fns)), xaAirFnName(alHead(fns))))
	}
}

// Seed any operand whose symbol/label resolves to a function in `l2n` (recursing into `blk-ref`/`sw-arm`).
// local
func xaBeWasmMvnSeedOps(ops any, l2n any, seeds any) any {
	if (ops == nil) {
		return seeds
	} else {
		o := alHead(ops)
		tg := xaAirVOpTag(o)
		if (alEq(tg, alSym("imm-sym")) ||
			alEq(tg, alSym("imm-str")) ||
			alEq(tg, alSym("sym")) ||
			alEq(tg, alSym("lbl")) ||
			alEq(tg, alSym("imm-s"))) {
			a1 := xaAirVOpArg1(o)
			hit := func() any { if ((!(a1 == nil)) && (stringp(a1) || symbolp(a1))) { return alGet(l2n, alStr(a1)) }; return nil }()
			return xaBeWasmMvnSeedOps(
				alTail(ops),
				l2n,
				func() any { if (hit == nil) { return seeds }; return alPut(seeds, hit, true) }(),
			)
		} else if alEq(tg, alSym("blk-ref")) {
			return xaBeWasmMvnSeedOps(xaAppendFast(xaAirVOpArg2(o), alTail(ops)), l2n, seeds)
		} else if alEq(tg, alSym("sw-arm")) {
			return xaBeWasmMvnSeedOps(alCons(xaAirVOpArg2(o), alTail(ops)), l2n, seeds)
		} else {
			return xaBeWasmMvnSeedOps(alTail(ops), l2n, seeds)
		}
	}
}

// Scan instructions of one block seeding closure-addressed functions into `seeds`.
// local
func xaBeWasmMvnScanInsts(insts any, i any, n any, l2n any, seeds any) any {
	if (i >= n) {
		return seeds
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		args := xaAirInstArgs(ins)
		s1 := func() any {
			if alEqual(op, "h.clo.new") {
				cn := xaAirVCalleeName(args)
				hit := func() any { if stringp(cn) { return alGet(l2n, cn) }; return nil }()
				s0 := xaBeWasmMvnSeedOps(alTail(args), l2n, seeds)
				if (hit == nil) {
					if stringp(cn) {
						return alPut(s0, cn, true)
					} else {
						return s0
					}
				} else {
					return alPut(s0, hit, true)
				}
			} else if (alEqual(op, "call") || alEqual(op, "call.u") || alEqual(op, "call.rt")) {
				ds := xaAirInstDsts(ins)
				s0 := xaBeWasmMvnSeedOps(alTail(args), l2n, seeds)
				if (pairp(ds) && pairp(alTail(ds))) {
					cn := xaAirVCalleeName(args)
					hit := func() any { if stringp(cn) { return alGet(l2n, cn) }; return nil }()
					if (hit == nil) {
						if stringp(cn) {
							return alPut(s0, cn, true)
						} else {
							return s0
						}
					} else {
						return alPut(s0, hit, true)
					}
				} else {
					return s0
				}
			} else {
				return xaBeWasmMvnSeedOps(args, l2n, seeds)
			}
		}()
		return xaBeWasmMvnScanInsts(insts, alWrap((i + 1)), n, l2n, s1)
	}
}

// Scan all blocks of function `nm` collecting `$mvn` seeds and forward tail-call adjacency `tadj`.
// local
func xaBeWasmMvnScanBlks(nm any, blks any, i any, n any, l2n any, seeds any, tadj any) any {
	if (i >= n) {
		return alCons(seeds, tadj)
	} else {
		b := xaAirVBlkAt(blks, i)
		insts := xaAirBlkInsts(b)
		s1 := xaBeWasmMvnScanInsts(insts, 0, xaAirVNinsts(insts), l2n, seeds)
		tm := xaAirBlkTerm(b)
		top := func() any { if (tm == nil) { return "" }; return alStr(xaAirTermOp(tm)) }()
		if (alEqual(top, "tailcall") || alEqual(top, "tailcall.u") || alEqual(top, "tailcall.rt")) {
			targs := xaAirTermArgs(tm)
			cal0 := xaAirVCalleeName(targs)
			cal := func() any {
				if stringp(cal0) {
					h := alGet(l2n, cal0)
					if (h == nil) {
						return cal0
					} else {
						return h
					}
				} else {
					return nil
				}
			}()
			s2 := xaBeWasmMvnSeedOps(alTail(targs), l2n, s1)
			ta2 := func() any { if stringp(cal) { return alPut(tadj, nm, alCons(cal, alGet(tadj, nm))) }; return tadj }()
			return xaBeWasmMvnScanBlks(nm, blks, alWrap((i + 1)), n, l2n, s2, ta2)
		} else {
			s2 := func() any { if (tm == nil) { return s1 }; return xaBeWasmMvnSeedOps(xaAirTermArgs(tm), l2n, s1) }()
			return xaBeWasmMvnScanBlks(nm, blks, alWrap((i + 1)), n, l2n, s2, tadj)
		}
	}
}

// Scan all functions in `fns` for `var-results`/multi-result, closure address-taken seeds, and forward tail-call edges.
// local
func xaBeWasmMvnScanFns(fns any, l2n any, seeds any, tadj any) any {
	if (fns == nil) {
		return alCons(seeds, tadj)
	} else {
		f := alHead(fns)
		nm := xaAirFnName(f)
		s0 := func() any { if (alTruthy(xaAirVHasAttrP(xaAirFnAttrs(f), "var-results")) || pairp(alTail(xaAirFnRets(f)))) { return alPut(seeds, nm, true) }; return seeds }()
		blks := xaAirFnBlocks(f)
		r := xaBeWasmMvnScanBlks(nm, blks, 0, xaAirVNblks(blks), l2n, s0, tadj)
		return xaBeWasmMvnScanFns(alTail(fns), l2n, alHead(r), alTail(r))
	}
}

// Seed functions whose labels appear in a list of label strings `lbls` or `(47 lbl)` data IR directives.
// local
func xaBeWasmMvnSeedLbls(lbls any, l2n any, seeds any) any {
	if (lbls == nil) {
		return seeds
	} else {
		hit := alGet(l2n, alStr(alHead(lbls)))
		return xaBeWasmMvnSeedLbls(
			alTail(lbls),
			l2n,
			func() any { if (hit == nil) { return seeds }; return alPut(seeds, hit, true) }(),
		)
	}
}

// Seed functions referenced by `(47 lbl)` quad-label directives in normalized data IR `ins`.
// local
func xaBeWasmMvnSeedData(ins any, l2n any, seeds any) any {
	if (ins == nil) {
		return seeds
	} else {
		x := alHead(ins)
		hit := func() any { if (pairp(x) && (alHead(x) == 47) && stringp(nth(1, x))) { return alGet(l2n, nth(1, x)) }; return nil }()
		return xaBeWasmMvnSeedData(
			alTail(ins),
			l2n,
			func() any { if (hit == nil) { return seeds }; return alPut(seeds, hit, true) }(),
		)
	}
}

// Forward BFS closing `$mvn`-observable functions along `tailcall` edges (`tadj`).
// local
func xaBeWasmMvnBfs(work any, tadj any, seen any) any {
	if (work == nil) {
		return seen
	} else if (!(alGet(seen, alHead(work)) == nil)) {
		return xaBeWasmMvnBfs(alTail(work), tadj, seen)
	} else {
		return xaBeWasmMvnBfs(
			xaAppendFast(alGet(tadj, alHead(work)), alTail(work)),
			tadj,
			alPut(seen, alHead(work), true),
		)
	}
}

// Compute closed-world set of AIR functions whose `$mvn` global can ever be read (`var-results`, thunks, tail-callees).
func xaBeWasmMvnObsSet(fns any, bcloFlbls any, cmod any, flm any, rlm any) any {
	l0 := xaBeWasmMvnFnIds(fns, map[any]any{})
	l1 := func() any { if mapp(flm) { return xaBeWasmMvnFlmMap(mapKeys(flm), flm, l0) }; return l0 }()
	l2n := func() any { if mapp(rlm) { return xaBeWasmMvnRlmMap(mapKeys(rlm), rlm, l1) }; return l1 }()
	sc := xaBeWasmMvnScanFns(fns, l2n, map[any]any{}, map[any]any{})
	s1 := xaBeWasmMvnSeedLbls(bcloFlbls, l2n, alHead(sc))
	s2 := func() any { if (cmod == nil) { return s1 }; return xaBeWasmMvnSeedData(xaNormInsts(xaCmodXcmdata(cmod)), l2n, s1) }()
	return xaBeWasmMvnBfs(mapKeys(s2), alTail(sc), map[any]any{})
}

// Build optional post-coloring `nat` patch descriptor for `xa-be-wasm-finish-one`, or nil when inapplicable.
func xaBeWasmNatPatchSpec(fx any, mc any) any {
	nat := alGet(fx, "nat")
	ng := alGet(fx, "noguard")
	if ((!(alTruthy(alGet(fx, "framed")))) ||
		(nat == nil) ||
		(nat <= 0) ||
		alTruthy(alGet(fx, "ssp384")) ||
		alTruthy(xaBeWasmO(mc, "no-tail-call")) ||
		(!(alTruthy(xaBeWasmOutlinedFrameP(fx, mc))))) {
		return nil
	} else if alTruthy(alGet(fx, "ssp-only")) {
		pf := nth(
			0,
			xaBeWasmFnInfo(
				func() any { if alTruthy(ng) { return "__wasm_pro_nat_ng" }; return "__wasm_pro_nat" }(),
				mc,
			),
		)
		ef := func() any {
			if alTruthy(xaBeWasmO(mc, "compact")) {
				ei := xaBeWasmFnInfo("__wasm_epi_ssp", mc)
				if (ei == nil) {
					return nil
				} else {
					return nth(0, ei)
				}
			} else {
				return nil
			}
		}()
		return []any{alSym("ssp"), nat, 0, 0, pf, ef, nil}
	} else if alTruthy(xaBeWasmO(mc, "compact")) {
		rb0 := alGet(fx, "rb-alloca")
		pf := nth(
			0,
			xaBeWasmFnInfo(
				func() any { if alTruthy(ng) { return "__wasm_pro_ng" }; return "__wasm_pro" }(),
				mc,
			),
		)
		pvi := xaBeWasmFnInfo(
			func() any { if alTruthy(ng) { return "__wasm_pro_v_ng" }; return "__wasm_pro_v" }(),
			mc,
		)
		return []any{
			alSym("pro"),
			nat,
			0,
			rb0,
			pf,
			func() any { if (pvi == nil) { return nil }; return nth(0, pvi) }(),
			(alLen(alGet(fx, "alloca")) > 0),
		}
	} else {
		return nil
	}
}

// Skip `(dbg src)` markers from forward stream `xs`, prepending them onto `acc`: `(rest . acc)`.
// local
func xaBeWasmPnDbg(xs any, acc any) any {
	if (pairp(xs) && pairp(alHead(xs)) && alEq(alHead(alHead(xs)), alSym("dbg"))) {
		return xaBeWasmPnDbg(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return alCons(xs, acc)
	}
}

// Match `i32.const v` (op 65) at head of `xs`, returning `(rest . dbg-acc)` if value equals `want`, else nil.
// local
func xaBeWasmPnI32(xs any, want any, acc any) any {
	sk := xaBeWasmPnDbg(xs, acc)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 65)) {
		sl := xaBeWasmPeepSleb(alTail(r), 0, 1)
		if alEqual(alHead(sl), want) {
			return alCons(alTail(sl), alTail(sk))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Match `(call 16 fidx)` at head of `xs`, returning `(rest . dbg-acc)` or nil.
// local
func xaBeWasmPnCall(xs any, fidx any, acc any) any {
	sk := xaBeWasmPnDbg(xs, acc)
	r := alHead(sk)
	if (pairp(r) &&
		pairp(alHead(r)) &&
		alEq(alHead(alHead(r)), alSym("call")) &&
		(nth(1, alHead(r)) == 16) &&
		(nth(2, alHead(r)) == fidx)) {
		return alCons(alTail(r), alTail(sk))
	} else {
		return nil
	}
}

// Patch `'ssp` prologue `i32.const old; call pro` and every `$ssp` epilogue (`old -> new`) in forward stream `xs`.
// local
func xaBeWasmPnSsp(xs any, old any, new_2 any, pf any, ef any, pcnt any, acc any) any {
	if (xs == nil) {
		if (pcnt == 1) {
			return acc
		} else {
			return nil
		}
	} else if pairp(alHead(xs)) {
		return xaBeWasmPnSsp(alTail(xs), old, new_2, pf, ef, pcnt, alCons(alHead(xs), acc))
	} else if (alHead(xs) == 65) {
		sl := xaBeWasmPeepSleb(alTail(xs), 0, 1)
		if (!(alEqual(alHead(sl), old))) {
			cp := xaObjWasmPpCopyImm(65, alTail(xs), alCons(65, acc))
			return xaBeWasmPnSsp(alHead(cp), old, new_2, pf, ef, pcnt, alTail(cp))
		} else {
			mp := xaBeWasmPnCall(alTail(sl), pf, nil)
			me := func() any { if (ef == nil) { return nil }; return xaBeWasmPnCall(alTail(sl), ef, nil) }()
			if (!(mp == nil)) {
				return xaBeWasmPnSsp(
					alHead(mp),
					old,
					new_2,
					pf,
					ef,
					alWrap((pcnt + 1)),
					alCons([]any{alSym("call"), 16, pf}, xaBeWasmPcpEmitDbg(reverse(alTail(mp)), xaObjWasmI32Const(new_2, acc))),
				)
			} else if (!(me == nil)) {
				return xaBeWasmPnSsp(
					alHead(me),
					old,
					new_2,
					pf,
					ef,
					pcnt,
					alCons([]any{alSym("call"), 16, ef}, xaBeWasmPcpEmitDbg(reverse(alTail(me)), xaObjWasmI32Const(new_2, acc))),
				)
			} else {
				cp := xaObjWasmPpCopyImm(65, alTail(xs), alCons(65, acc))
				return xaBeWasmPnSsp(alHead(cp), old, new_2, pf, ef, pcnt, alTail(cp))
			}
		}
	} else if ((ef == nil) &&
		(alHead(xs) == 35) &&
		pairp(alTail(xs)) &&
		(!pairp(alHead(alTail(xs)))) &&
		(alHead(alTail(xs)) == xaBeWasmGSsp())) {
		gs := xaBeWasmGSsp()
		sk1 := xaBeWasmPnDbg(alTail(alTail(xs)), nil)
		r1 := alHead(sk1)
		if (pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 66)) {
			sl := xaBeWasmPeepSleb(alTail(r1), 0, 1)
			sk2 := func() any { if alEqual(alHead(sl), old) { return xaBeWasmPnDbg(alTail(sl), nil) }; return nil }()
			r2 := func() any { if (sk2 == nil) { return nil }; return alHead(sk2) }()
			sk3 := func() any { if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 124)) { return xaBeWasmPnDbg(alTail(r2), nil) }; return nil }()
			r3 := func() any { if (sk3 == nil) { return nil }; return alHead(sk3) }()
			if (pairp(r3) &&
				(!pairp(alHead(r3))) &&
				(alHead(r3) == 36) &&
				pairp(alTail(r3)) &&
				(!pairp(alHead(alTail(r3)))) &&
				(alHead(alTail(r3)) == gs)) {
				a1 := xaBeWasmPcpEmitDbg(reverse(alTail(sk1)), alCons(gs, alCons(35, acc)))
				a2 := xaBeWasmPcpEmitDbg(reverse(alTail(sk2)), xaObjWasmI64Const(new_2, a1))
				a3 := xaBeWasmPcpEmitDbg(reverse(alTail(sk3)), alCons(124, a2))
				return xaBeWasmPnSsp(alTail(alTail(r3)), old, new_2, pf, ef, pcnt, alCons(gs, alCons(36, a3)))
			} else {
				cp := xaObjWasmPpCopyImm(35, alTail(xs), alCons(35, acc))
				return xaBeWasmPnSsp(alHead(cp), old, new_2, pf, ef, pcnt, alTail(cp))
			}
		} else {
			cp := xaObjWasmPpCopyImm(35, alTail(xs), alCons(35, acc))
			return xaBeWasmPnSsp(alHead(cp), old, new_2, pf, ef, pcnt, alTail(cp))
		}
	} else {
		cp := xaObjWasmPpCopyImm(alHead(xs), alTail(xs), alCons(alHead(xs), acc))
		return xaBeWasmPnSsp(alHead(cp), old, new_2, pf, ef, pcnt, alTail(cp))
	}
}

// Patch `'pro` prologue `i32.const old-rb; i32.const n; call (pf|pfv)` (+ alloca sub if `has-al`).
// local
func xaBeWasmPnPro(xs any, oldRb any, newRb any, pf any, pfv any, hasAl any, acc any) any {
	if (xs == nil) {
		return nil
	} else if pairp(alHead(xs)) {
		return xaBeWasmPnPro(alTail(xs), oldRb, newRb, pf, pfv, hasAl, alCons(alHead(xs), acc))
	} else if (alHead(xs) == 65) {
		m2 := xaBeWasmPnI32(xs, oldRb, nil)
		if (m2 == nil) {
			cp := xaObjWasmPpCopyImm(65, alTail(xs), alCons(65, acc))
			return xaBeWasmPnPro(alHead(cp), oldRb, newRb, pf, pfv, hasAl, alTail(cp))
		} else {
			sk3 := xaBeWasmPnDbg(alHead(m2), nil)
			r3 := alHead(sk3)
			sl3 := func() any { if (pairp(r3) && (!pairp(alHead(r3))) && (alHead(r3) == 65)) { return xaBeWasmPeepSleb(alTail(r3), 0, 1) }; return nil }()
			m4a := func() any { if (sl3 == nil) { return nil }; return xaBeWasmPnCall(alTail(sl3), pf, nil) }()
			m4b := func() any { if ((!(m4a == nil)) || (sl3 == nil) || (pfv == nil)) { return nil }; return xaBeWasmPnCall(alTail(sl3), pfv, nil) }()
			m4 := func() any { if (!(m4a == nil)) { return m4a }; return m4b }()
			cf := func() any { if (!(m4a == nil)) { return pf }; return pfv }()
			if (m4 == nil) {
				cp := xaObjWasmPpCopyImm(65, alTail(xs), alCons(65, acc))
				return xaBeWasmPnPro(alHead(cp), oldRb, newRb, pf, pfv, hasAl, alTail(cp))
			} else {
				a2 := xaObjWasmI32Const(newRb, xaBeWasmPcpEmitDbg(reverse(alTail(m2)), acc))
				a3 := xaObjWasmI32Const(alHead(sl3), xaBeWasmPcpEmitDbg(reverse(alTail(sk3)), a2))
				a4 := alCons([]any{alSym("call"), 16, cf}, xaBeWasmPcpEmitDbg(reverse(alTail(m4)), a3))
				if (!alTruthy(hasAl)) {
					return xaRevPrepend(alHead(m4), a4)
				} else {
					sk5 := xaBeWasmPnDbg(alHead(m4), a4)
					r5 := alHead(sk5)
					if (pairp(r5) &&
						pairp(alHead(r5)) &&
						alEq(alHead(alHead(r5)), alSym("loc")) &&
						(nth(1, alHead(r5)) == 34)) {
						m6 := xaBeWasmPnI32(alTail(r5), oldRb, alCons(alHead(r5), alTail(sk5)))
						if (m6 == nil) {
							return nil
						} else {
							return xaRevPrepend(alHead(m6), xaObjWasmI32Const(newRb, alTail(m6)))
						}
					} else {
						return nil
					}
				}
			}
		}
	} else {
		cp := xaObjWasmPpCopyImm(alHead(xs), alTail(xs), alCons(alHead(xs), acc))
		return xaBeWasmPnPro(alHead(cp), oldRb, newRb, pf, pfv, hasAl, alTail(cp))
	}
}

// Refine `nat` frame reservation in post-coloring reversed body `crev` using exact emitted Wasm var count `3*np + nloc`.
func xaBeWasmPatchNat(crev any, np any, nloc any, spec any) any {
	if (spec == nil) {
		return crev
	} else {
		kind := nth(0, spec)
		oldNat := nth(1, spec)
		exactNat := xaBeWasmNativeReserve(alWrap((alWrap((3 * np)) + nloc)))
		if (exactNat == oldNat) {
			return crev
		} else {
			patched := func() any {
				if alEq(kind, alSym("ssp")) {
					return xaBeWasmPnSsp(reverse(crev), oldNat, exactNat, nth(4, spec), nth(5, spec), 0, nil)
				} else {
					return xaBeWasmPnPro(
						reverse(crev),
						alWrap((nth(3, spec) + oldNat)),
						alWrap((nth(3, spec) + exactNat)),
						nth(4, spec),
						nth(5, spec),
						nth(6, spec),
						nil,
					)
				}
			}()
			if (patched == nil) {
				return crev
			} else {
				return patched
			}
		}
	}
}

// Filter out trivial self-moves `(var p) -> p`, returning `(arg . param)` pairs in reverse order so newest args peel first.
// local
func xaBeWasmTopoFilter(eargs any, params any, acc any) any {
	if ((eargs == nil) || (params == nil)) {
		return acc
	} else {
		a := alHead(eargs)
		p := alHead(params)
		return xaBeWasmTopoFilter(
			alTail(eargs),
			alTail(params),
			func() any { if (alEq(xaAirVOpTag(a), alSym("var")) && alEqual(xaAirVOpArg1(a), p)) { return acc }; return alCons(alCons(a, p), acc) }(),
		)
	}
}

// True when operand list `ops` (recursively expanding `tree` defs) references variable `target`.
// local
func xaBeWasmTopoUsesVarP(ops any, target any, fx any) any {
	if (ops == nil) {
		return nil
	} else {
		o := alHead(ops)
		if alEq(xaAirVOpTag(o), alSym("var")) {
			nm := xaAirVOpArg1(o)
			if alEqual(nm, target) {
				return true
			} else {
				tr := xaBeWasmTreeOf(nm, fx)
				return xaBeWasmTopoUsesVarP(
					func() any { if (tr == nil) { return alTail(ops) }; return xaAppendFast(xaAirInstArgs(tr), alTail(ops)) }(),
					target,
					fx,
				)
			}
		} else {
			return xaBeWasmTopoUsesVarP(alTail(ops), target, fx)
		}
	}
}

// Collect all arg operands from move pairs `ps` excluding pair `skip`.
// local
func xaBeWasmTopoOtherArgs(ps any, skip any, acc any) any {
	if (ps == nil) {
		return acc
	} else if alEq(alHead(ps), skip) {
		return xaBeWasmTopoOtherArgs(alTail(ps), skip, acc)
	} else {
		return xaBeWasmTopoOtherArgs(alTail(ps), skip, alCons(alHead(alHead(ps)), acc))
	}
}

// Find a move pair `(a . p)` in `ps` whose destination `p` is unread by all other pairs in `all`, returning `(pair . rest)` or nil.
// local
func xaBeWasmTopoPick(ps any, all any, fx any, prev any) any {
	if (ps == nil) {
		return nil
	} else {
		pr := alHead(ps)
		if (!(alTruthy(xaBeWasmTopoUsesVarP(xaBeWasmTopoOtherArgs(all, pr, nil), alTail(pr), fx)))) {
			return alCons(pr, xaRevPrepend(prev, alTail(ps)))
		} else {
			return xaBeWasmTopoPick(alTail(ps), all, fx, alCons(pr, prev))
		}
	}
}

// Split move pairs `ps` into `(args . params)` lists for parallel stack copy of remaining cycles.
// local
func xaBeWasmTopoUnzip(ps any, aacc any, pacc any) any {
	if (ps == nil) {
		return alCons(reverse(aacc), reverse(pacc))
	} else {
		return xaBeWasmTopoUnzip(
			alTail(ps),
			alCons(alHead(alHead(ps)), aacc),
			alCons(alTail(alHead(ps)), pacc),
		)
	}
}

// Peel conflict-free sequential moves one by one, then parallel stack-copy any remaining permutation cycles.
// local
func xaBeWasmTopoLoop(ps any, fx any, mc any, acc any) any {
	if (ps == nil) {
		return alCons(acc, mc)
	} else {
		pk := xaBeWasmTopoPick(ps, ps, fx, nil)
		if (!(pk == nil)) {
			pr := alHead(pk)
			nm := alTail(pr)
			sk := xaBeWasmSlotOf(nm, fx)
			vt := func() any { if (sk == nil) { return xaBeWasmLvt(nm, fx) }; return 126 }()
			r := xaBeWasmOp(alHead(pr), vt, nil, fx, mc, xaBeWasmSlotPre(sk, fx, acc))
			return xaBeWasmTopoLoop(alTail(pk), fx, alTail(r), xaBeWasmSetPre(nm, sk, vt, fx, alHead(r)))
		} else {
			uz := xaBeWasmTopoUnzip(ps, nil, nil)
			r := xaBeWasmEdgePush(alHead(uz), alTail(uz), fx, mc, acc)
			return alCons(xaBeWasmEdgePop(reverse(alTail(uz)), fx, alHead(r)), alTail(r))
		}
	}
}

// Emit edge copy dropping trivial self-copies, peeling sequential moves, and stack-copying only genuine cycles.
func xaBeWasmEdgeCopyTopo(eargs any, params any, fx any, mc any, acc any) any {
	return xaBeWasmTopoLoop(xaBeWasmTopoFilter(eargs, params, nil), fx, mc, acc)
}

// True when every instruction in `insts` is already skipped at emission (`kconst` or `tree`), so `mid` has 0 side effects.
func xaBeWasmInlifAllSkippedP(insts any, i any, n any, fx any) any {
	if (i >= n) {
		return true
	} else {
		ins := xaAirVInstAt(insts, i)
		ds := xaAirInstDsts(ins)
		dn := func() any { if (pairp(ds) && (alTail(ds) == nil)) { return xaAirVDstName(alHead(ds)) }; return nil }()
		if ((!(dn == nil)) &&
			((!(alGet(alGet(fx, "kconst"), dn) == nil)) || (!(xaBeWasmTreeOf(dn, fx) == nil)))) {
			return xaBeWasmInlifAllSkippedP(insts, alWrap((i + 1)), n, fx)
		} else {
			return nil
		}
	}
}

// Emit branchless Wasm `select` for a pure 1-parameter `inlif` diamond, or return nil to fall back to `if 64`.
func xaBeWasmScfgTrySelect(bm any, join any, ej any, c0 any, invP any, fx any, mc any, acc any) any {
	tm := xaAirBlkTerm(bm)
	jparams := alGet(alGet(fx, "bparams"), join)
	if (!((!(tm == nil)) &&
		alEqual(alStr(xaAirTermOp(tm)), "jump") &&
		pairp(jparams) &&
		(alTail(jparams) == nil))) {
		return nil
	} else {
		im := xaAirBlkInsts(bm)
		ejArgs := xaAirVOpArg2(ej)
		emArgs := xaAirVOpArg2(alHead(xaAirTermArgs(tm)))
		p := alHead(jparams)
		sk := xaBeWasmSlotOf(p, fx)
		vt := func() any { if (sk == nil) { return xaBeWasmLvt(p, fx) }; return 126 }()
		if (!(pairp(ejArgs) &&
			(alTail(ejArgs) == nil) &&
			pairp(emArgs) &&
			(alTail(emArgs) == nil) &&
			(!(vt == 123)) &&
			alTruthy(xaBeWasmInlifAllSkippedP(im, 0, xaAirVNinsts(im), fx)))) {
			return nil
		} else {
			aj := alHead(ejArgs)
			am := alHead(emArgs)
			a0 := xaBeWasmSlotPre(sk, fx, acc)
			v1 := func() any { if alTruthy(invP) { return aj }; return am }()
			v2 := func() any { if alTruthy(invP) { return am }; return aj }()
			r1 := xaBeWasmOp(v1, vt, nil, fx, mc, a0)
			r2 := xaBeWasmOp(v2, vt, nil, fx, alTail(r1), alHead(r1))
			r3 := xaBeWasmPushBrCond(c0, nil, fx, alTail(r2), alHead(r2))
			return alCons(xaBeWasmSetPre(p, sk, vt, fx, alCons(27, alHead(r3))), alTail(r3))
		}
	}
}

// Fold `i64.load{8,16,32}_s` + zero-extend mask into `i64.load{8,16,32}_u`, drop redundant `i64.extend{8,16,32}_s`,
// and chain into `xa-be-wasm-peep-narrow-unscale`.
func xaBeWasmPeepNarrowLoad(op any, rest any, acc any) any {
	cp := xaObjWasmPpCopyImm(op, rest, nil)
	after := alHead(cp)
	immFwd := reverse(alTail(cp))
	sk1 := xaObjWasmPpSkipDbg(after, nil)
	r1 := alHead(sk1)
	d1 := alTail(sk1)
	hit := func() any {
		if ((op == 48) && pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 66)) {
			sl := xaBeWasmPeepSleb(alTail(r1), 0, 1)
			sk2 := func() any { if alEqual(alHead(sl), 255) { return xaObjWasmPpSkipDbg(alTail(sl), d1) }; return nil }()
			r2 := func() any { if (sk2 == nil) { return nil }; return alHead(sk2) }()
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 131)) {
				return []any{49, alTail(r2), alTail(sk2)}
			} else {
				return nil
			}
		} else if ((op == 50) && pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 66)) {
			sl := xaBeWasmPeepSleb(alTail(r1), 0, 1)
			sk2 := func() any { if alEqual(alHead(sl), 65535) { return xaObjWasmPpSkipDbg(alTail(sl), d1) }; return nil }()
			r2 := func() any { if (sk2 == nil) { return nil }; return alHead(sk2) }()
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 131)) {
				return []any{51, alTail(r2), alTail(sk2)}
			} else {
				return nil
			}
		} else if ((op == 52) && pairp(r1) && (!pairp(alHead(r1))) && (alHead(r1) == 167)) {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), d1)
			r2 := alHead(sk2)
			if (pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 173)) {
				return []any{53, alTail(r2), alTail(sk2)}
			} else {
				return nil
			}
		} else if (pairp(r1) &&
			(!pairp(alHead(r1))) &&
			(((op == 48) && (alHead(r1) == 194)) ||
				((op == 50) && (alHead(r1) == 195)) ||
				((op == 52) && (alHead(r1) == 196)))) {
			return []any{op, alTail(r1), d1}
		} else {
			return nil
		}
	}()
	if (hit == nil) {
		return xaBeWasmPeepNarrowUnscale(after, xaObjWasmPpRevcat(immFwd, alCons(op, acc)))
	} else {
		a1 := xaObjWasmPpRevcat(reverse(nth(2, hit)), xaObjWasmPpRevcat(immFwd, alCons(nth(0, hit), acc)))
		u := xaBeWasmPeepNarrowUnscale(nth(1, hit), a1)
		if (!(u == nil)) {
			return u
		} else {
			return []any{nth(1, hit), nil, a1}
		}
	}
}

// Drop redundant `i64.extend32_s` / `i64.extend{8,16,32}_s` immediately after an identical sign-extension.
func xaBeWasmPeepExtDup(op any, rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, alCons(op, acc))
	r := alHead(sk)
	if (pairp(r) &&
		(!pairp(alHead(r))) &&
		((((op == 172) || (op == 196)) && (alHead(r) == 196)) ||
			((op == 194) && (alHead(r) == 194)) ||
			((op == 195) && (alHead(r) == 195)))) {
		return []any{alTail(r), nil, alTail(sk)}
	} else {
		return nil
	}
}

// Fold `i64.const` identity ops (`+0/-0/|0/^0/<<0/>>0/*1`), chained `add/sub/and`, and constant binary ops.
func xaBeWasmPeepI64Const(rest any, acc any) any {
	sl1 := xaBeWasmPeepSleb(rest, 0, 1)
	k1 := alHead(sl1)
	sk1 := xaObjWasmPpSkipDbg(alTail(sl1), acc)
	r1 := alHead(sk1)
	if (!(pairp(r1) && (!pairp(alHead(r1))))) {
		return nil
	} else {
		op1 := alHead(r1)
		if ((k1 == 0) &&
			((op1 == 124) ||
				(op1 == 125) ||
				(op1 == 132) ||
				(op1 == 133) ||
				(op1 == 134) ||
				(op1 == 135) ||
				(op1 == 136))) {
			return []any{alTail(r1), nil, alTail(sk1)}
		} else if ((k1 == 1) && (op1 == 126)) {
			return []any{alTail(r1), nil, alTail(sk1)}
		} else if (((op1 == 124) || (op1 == 125)) && (k1 >= -1125899906842624) && (k1 <= 1125899906842624)) {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 66))) {
				return nil
			} else {
				sl2 := xaBeWasmPeepSleb(alTail(r2), 0, 1)
				k2 := alHead(sl2)
				sk3 := xaObjWasmPpSkipDbg(alTail(sl2), alTail(sk2))
				r3 := alHead(sk3)
				if (pairp(r3) &&
					(!pairp(alHead(r3))) &&
					((alHead(r3) == 124) || (alHead(r3) == 125)) &&
					(k2 >= -1125899906842624) &&
					(k2 <= 1125899906842624)) {
					d1 := func() any { if (op1 == 124) { return k1 }; return (0 - k1) }()
					d2 := func() any { if (alHead(r3) == 124) { return k2 }; return (0 - k2) }()
					sum := (d1 + d2)
					if (sum == 0) {
						return []any{alTail(r3), nil, alTail(sk3)}
					} else if ((sum < 0) && ((0 - sum) <= 63)) {
						return []any{alTail(r3), nil, alCons(125, xaObjWasmI64Const((0 - sum), alTail(sk3)))}
					} else {
						return []any{alTail(r3), nil, alCons(124, xaObjWasmI64Const(sum, alTail(sk3)))}
					}
				} else {
					return nil
				}
			}
		} else if ((op1 == 131) && (k1 >= 0) && (k1 <= 1125899906842623)) {
			sk2 := xaObjWasmPpSkipDbg(alTail(r1), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) && (!pairp(alHead(r2))) && (alHead(r2) == 66))) {
				return nil
			} else {
				sl2 := xaBeWasmPeepSleb(alTail(r2), 0, 1)
				k2 := alHead(sl2)
				sk3 := xaObjWasmPpSkipDbg(alTail(sl2), alTail(sk2))
				r3 := alHead(sk3)
				if (pairp(r3) &&
					(!pairp(alHead(r3))) &&
					(alHead(r3) == 131) &&
					(k2 >= 0) &&
					(k2 <= 1125899906842623)) {
					return []any{alTail(r3), nil, alCons(131, xaObjWasmI64Const((k1 & k2), alTail(sk3)))}
				} else {
					return nil
				}
			}
		} else if ((op1 == 66) && (k1 >= -1073741824) && (k1 <= 1073741824)) {
			sl2 := xaBeWasmPeepSleb(alTail(r1), 0, 1)
			k2 := alHead(sl2)
			sk2 := xaObjWasmPpSkipDbg(alTail(sl2), alTail(sk1))
			r2 := alHead(sk2)
			if (!(pairp(r2) && (!pairp(alHead(r2))) && (k2 >= -1073741824) && (k2 <= 1073741824))) {
				return nil
			} else {
				op2 := alHead(r2)
				if (op2 == 124) {
					return []any{alTail(r2), nil, xaObjWasmI64Const((k1 + k2), alTail(sk2))}
				} else if (op2 == 125) {
					return []any{alTail(r2), nil, xaObjWasmI64Const((k1 - k2), alTail(sk2))}
				} else if ((op2 == 131) && (k1 >= 0) && (k2 >= 0)) {
					return []any{alTail(r2), nil, xaObjWasmI64Const((k1 & k2), alTail(sk2))}
				} else if ((op2 == 132) && (k1 >= 0) && (k2 >= 0)) {
					return []any{alTail(r2), nil, xaObjWasmI64Const((k1 | k2), alTail(sk2))}
				} else if ((op2 == 133) && (k1 >= 0) && (k2 >= 0)) {
					return []any{alTail(r2), nil, xaObjWasmI64Const((k1 ^ k2), alTail(sk2))}
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Extend interval end `e` past every loop `(ls . le)` entered from before `ls`.
// local
func xaBeWasmClrExtLoops2(loops any, s any, e any) any {
	if (loops == nil) {
		return e
	} else {
		lp := alHead(loops)
		ls := alHead(lp)
		le := alTail(lp)
		e2 := func() any { if ((s < ls) && (e >= ls) && (le > e)) { return le }; return e }()
		return xaBeWasmClrExtLoops2(alTail(loops), s, e2)
	}
}

// Record symmetric copy-affinity edge `a <-> b` in map `aff`.
// local
func xaBeWasmClrAddAff(a any, b any, aff any) any {
	return alPut(alPut(aff, a, alCons(b, alGet(aff, a))), b, alCons(a, alGet(aff, b)))
}

// Scan forward `pp-body-rw` stream with identical `pos` steps to `xa-be-wasm-clr-scan`, returning `(pinfo . aff)`.
func xaBeWasmClrScanAff(xs any, np any, pos any, pg any, pinfo any, aff any) any {
	if (xs == nil) {
		return alCons(pinfo, aff)
	} else {
		x := alHead(xs)
		if pairp(x) {
			if alEq(alHead(x), alSym("dbg")) {
				return xaBeWasmClrScanAff(alTail(xs), np, pos, pg, pinfo, aff)
			} else if alEq(alHead(x), alSym("loc")) {
				op := nth(1, x)
				v := nth(2, x)
				pi2 := func() any { if (v < np) { return alPut(pinfo, v, pos) }; return pinfo }()
				aff2 := func() any { if ((op == 33) && (pg >= 0) && (!(pg == v))) { return xaBeWasmClrAddAff(pg, v, aff) }; return aff }()
				pg2 := func() any { if (op == 32) { return v }; return -1 }()
				return xaBeWasmClrScanAff(alTail(xs), np, alWrap((pos + 1)), pg2, pi2, aff2)
			} else {
				return xaBeWasmClrScanAff(alTail(xs), np, alWrap((pos + 1)), -1, pinfo, aff)
			}
		} else {
			rest := alHead(xaObjWasmPpCopyImm(x, alTail(xs), nil))
			return xaBeWasmClrScanAff(rest, np, alWrap((pos + 1)), -1, pinfo, aff)
		}
	}
}

// Pre-seed initial color buckets `(end . param-idx)` for function parameters of valtype `vt`.
// local
func xaBeWasmClrParamBuckets(pvts any, idx any, vt any, pinfo any, loops any, acc any) any {
	if (pvts == nil) {
		return reverse(acc)
	} else {
		acc2 := func() any {
			if (alHead(pvts) == vt) {
				lp := alGet(pinfo, idx)
				pe := func() any { if (lp == nil) { return -1 }; return xaBeWasmClrExtLoops2(loops, -1, lp) }()
				return alCons(alCons(pe, idx), acc)
			} else {
				return acc
			}
		}()
		return xaBeWasmClrParamBuckets(alTail(pvts), alWrap((idx + 1)), vt, pinfo, loops, acc2)
	}
}

// Try to reuse specific color bucket `want` when its `end < s`, returning `(want . new-buckets)` or nil.
// local
func xaBeWasmClrTryBucket(want any, s any, e any, buckets any, prev any) any {
	if (buckets == nil) {
		return nil
	} else {
		b := alHead(buckets)
		if ((alTail(b) == want) && (alHead(b) < s)) {
			return alCons(want, xaRevPrepend(prev, alCons(alCons(e, want), alTail(buckets))))
		} else {
			return xaBeWasmClrTryBucket(want, s, e, alTail(buckets), alCons(b, prev))
		}
	}
}

// Try each copy-affinity partner `u` of `v` for an available same-type bucket (`end < s`).
// local
func xaBeWasmClrAllocAff(ps any, s any, e any, buckets any, cmap any, np any) any {
	if (ps == nil) {
		return nil
	} else {
		u := alHead(ps)
		c := func() any { if (u < np) { return u }; return alGet(cmap, u) }()
		hit := func() any { if (c == nil) { return nil }; return xaBeWasmClrTryBucket(c, s, e, buckets, nil) }()
		if (!(hit == nil)) {
			return hit
		} else {
			return xaBeWasmClrAllocAff(alTail(ps), s, e, buckets, cmap, np)
		}
	}
}

// First-fit fallback bucket allocation (`end < s`) or new bucket for `v`.
// local
func xaBeWasmClrAllocFf(s any, v any, e any, buckets any, prev any) any {
	if (buckets == nil) {
		return alCons(v, xaRevPrepend(prev, []any{alCons(e, v)}))
	} else {
		b := alHead(buckets)
		if (alHead(b) < s) {
			return alCons(alTail(b), xaRevPrepend(prev, alCons(alCons(e, alTail(b)), alTail(buckets))))
		} else {
			return xaBeWasmClrAllocFf(s, v, e, alTail(buckets), alCons(b, prev))
		}
	}
}

// Affinity-aware linear-scan coloring for one valtype's start-sorted intervals with optional dead-param buckets.
// local
func xaBeWasmClrAssignVtAff(ivs any, buckets any, aff any, np any, cmap any, changed any) any {
	if (ivs == nil) {
		return alCons(cmap, changed)
	} else {
		iv := alTail(alHead(ivs))
		s := nth(0, iv)
		v := nth(1, iv)
		e := nth(2, iv)
		hit := xaBeWasmClrAllocAff(alGet(aff, v), s, e, buckets, cmap, np)
		al := func() any { if (!(hit == nil)) { return hit }; return xaBeWasmClrAllocFf(s, v, e, buckets, nil) }()
		c := alHead(al)
		return xaBeWasmClrAssignVtAff(
			alTail(ivs),
			alTail(al),
			aff,
			np,
			alPut(cmap, v, c),
			alOr(changed, func() any { return (!(c == v)) }),
		)
	}
}

// Run affinity-aware linear-scan local coloring with dead-param reuse across all Wasm valtypes.
func xaBeWasmClrAssignAff(vts any, byVt any, pvts any, pinfo any, aff any, loops any, np any, cmap any, changed any) any {
	if (vts == nil) {
		return alCons(cmap, changed)
	} else {
		vt := alHead(vts)
		ivs := alGet(byVt, vt)
		pb := func() any { if (pvts == nil) { return nil }; return xaBeWasmClrParamBuckets(pvts, 0, vt, pinfo, loops, nil) }()
		if ((ivs == nil) || ((alTail(ivs) == nil) && (pb == nil))) {
			return xaBeWasmClrAssignAff(alTail(vts), byVt, pvts, pinfo, aff, loops, np, cmap, changed)
		} else {
			r := xaBeWasmClrAssignVtAff(xaAirRaSortCar(ivs), pb, aff, np, cmap, changed)
			return xaBeWasmClrAssignAff(alTail(vts), byVt, pvts, pinfo, aff, loops, np, alHead(r), alTail(r))
		}
	}
}

// Invert IEEE-754 float `eq`/`ne` (91<->92, 97<->98) across trailing `i32.eqz` (69), NaN-exact.
func xaBeWasmPeepFeqEqz(op any, rest any, acc any) any {
	sk := xaObjWasmPpSkipDbg(rest, acc)
	r := alHead(sk)
	if (pairp(r) && (!pairp(alHead(r))) && (alHead(r) == 69)) {
		inv := func() any {
			if (op == 91) {
				return 92
			} else if (op == 92) {
				return 91
			} else if (op == 97) {
				return 98
			} else {
				return 97
			}
		}()
		return []any{alTail(r), alSym("bool"), alCons(inv, alTail(sk))}
	} else {
		return nil
	}
}

// True when safepoint instruction `ins` unconditionally reloads `across` (excludes fast-path `l.alloc` and static `h.clo.new`).
// local
func xaBeWasmRskipUncondP(ins any) any {
	op := alStr(xaAirInstOp(ins))
	args := xaAirInstArgs(ins)
	return ((!(alEqual(op, "l.alloc") && pairp(args) && alTruthy(xaBeWasmAllocImmP(alHead(args))))) &&
		(!(alEqual(op, "h.clo.new") && pairp(args) && (alTail(args) == nil))))
}

// True when safepoint `ins` reads operands AFTER its reload (`l.alloc`, `l.alloc.fill`, `h.clo.new`).
// local
func xaBeWasmRskipPostReadP(op any) any {
	return (alEqual(op, "l.alloc") || alEqual(op, "l.alloc.fill") || alEqual(op, "h.clo.new"))
}

// Collect names in `xs` safe to skip reloading at `(bi, i)`: unread before `next-sp`, live & `ssync`ed at `next-sp`.
// local
func xaBeWasmRskipPick(xs any, uread any, postM any, nxs any, nss any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		v := alHead(xs)
		return xaBeWasmRskipPick(
			alTail(xs),
			uread,
			postM,
			nxs,
			nss,
			func() any {
				if ((alGet(uread, v) == nil) &&
					(alGet(postM, v) == nil) &&
					(!(alGet(nxs, v) == nil)) &&
					(!(alGet(nss, v) == nil))) {
					return alPut(acc, v, true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Backward O(N) scan of instructions `i` down to `0` of block `bi` recording dead intermediate reloads in `rskip`.
// local
func xaBeWasmRskipBlk(insts any, i any, bi any, across any, ssync any, uread any, nextSp any, rskip any) any {
	if (i < 0) {
		return rskip
	} else {
		ins := xaAirVInstAt(insts, i)
		op := alStr(xaAirInstOp(ins))
		avars := xaBeWasmOpsVars(xaAirInstArgs(ins), nil)
		k := alWrap((alWrap((bi * 100000)) + i))
		xs := alGet(across, k)
		rskip1 := func() any {
			if (pairp(xs) && (!(nextSp == nil))) {
				postM := func() any { if alTruthy(xaBeWasmRskipPostReadP(op)) { return xaBeWasmSetAddList(avars, map[any]any{}) }; return map[any]any{} }()
				sk := xaBeWasmRskipPick(xs, uread, postM, alHead(nextSp), alTail(nextSp), map[any]any{})
				if (alLen(sk) > 0) {
					return alPut(rskip, k, sk)
				} else {
					return rskip
				}
			} else {
				return rskip
			}
		}()
		if (pairp(xs) && alTruthy(xaBeWasmRskipUncondP(ins))) {
			ss := alGet(ssync, k)
			nsp := alCons(xaBeWasmSetAddList(xs, map[any]any{}), func() any { if (ss == nil) { return map[any]any{} }; return ss }())
			ur2 := xaBeWasmSetAddList(avars, map[any]any{})
			return xaBeWasmRskipBlk(insts, alWrap((i - 1)), bi, across, ssync, ur2, nsp, rskip1)
		} else {
			return xaBeWasmRskipBlk(
				insts,
				alWrap((i - 1)),
				bi,
				across,
				ssync,
				xaBeWasmSetAddList(avars, uread),
				nextSp,
				rskip1,
			)
		}
	}
}

// Plan dead intra-block shadow-stack reloads across blocks `bi..nb-1` (sound for `!has-hnd && !cold-wrap`).
// local
func xaBeWasmRskipBlks(blks any, bi any, nb any, across any, ssync any, rskip any) any {
	if (bi >= nb) {
		return rskip
	} else {
		insts := xaAirBlkInsts(xaAirVBlkAt(blks, bi))
		n := xaAirVNinsts(insts)
		return xaBeWasmRskipBlks(
			blks,
			alWrap((bi + 1)),
			nb,
			across,
			ssync,
			xaBeWasmRskipBlk(insts, alWrap((n - 1)), bi, across, ssync, map[any]any{}, nil, rskip),
		)
	}
}

// Build map `(bi*100000 + ii) -> skipped-reload-set` eliminating dead reloads between consecutive safepoints in a block.
func xaBeWasmRskipPlan(blks any, nb any, across any, ssync any) any {
	if ((alLen(across) == 0) || (alLen(ssync) == 0)) {
		return map[any]any{}
	} else {
		return xaBeWasmRskipBlks(blks, 0, nb, across, ssync, map[any]any{})
	}
}

// Collect variable names read inside any non-cold loop block `ilb` for loop-aware `slot-res` placement.
// local
func xaBeWasmLoopUseInsts(insts any, i any, n any, m any) any {
	if (i >= n) {
		return m
	} else {
		return xaBeWasmLoopUseInsts(
			insts,
			alWrap((i + 1)),
			n,
			xaBeWasmSetAddList(xaBeWasmOpsVars(xaAirInstArgs(xaAirVInstAt(insts, i)), nil), m),
		)
	}
}

// Collect all variables read inside non-cold loop blocks `ilb` across `bi..nb-1`.
// local
func xaBeWasmLoopUses(blks any, bi any, nb any, ilb any, m any) any {
	if (bi >= nb) {
		return m
	} else if (alGet(ilb, bi) == nil) {
		return xaBeWasmLoopUses(blks, alWrap((bi + 1)), nb, ilb, m)
	} else {
		b := xaAirVBlkAt(blks, bi)
		insts := xaAirBlkInsts(b)
		tm := xaAirBlkTerm(b)
		m1 := xaBeWasmLoopUseInsts(insts, 0, xaAirVNinsts(insts), m)
		m2 := func() any { if (tm == nil) { return m1 }; return xaBeWasmSetAddList(xaBeWasmOpsVars(xaAirTermArgs(tm), nil), m1) }()
		return xaBeWasmLoopUses(blks, alWrap((bi + 1)), nb, ilb, m2)
	}
}

// Count effective (non-rskip) reloads per variable across all `across` keys.
// local
func xaBeWasmEffAcntNames(xs any, sk any, m any) any {
	if (xs == nil) {
		return m
	} else {
		v := alHead(xs)
		return xaBeWasmEffAcntNames(
			alTail(xs),
			sk,
			func() any {
				if ((!(sk == nil)) && (!(alGet(sk, v) == nil))) {
					return m
				} else {
					return alPut(m, v, alWrap((1 + func() any {
						c := alGet(m, v)
						if (c == nil) {
							return 0
						} else {
							return c
						}
					}())))
				}
			}(),
		)
	}
}

// Accumulate effective (non-rskip) reload counts across `ks` of `across` (skipping cold blocks).
// local
func xaBeWasmEffAcnt(ks any, across any, rskip any, blks any, m any) any {
	if (ks == nil) {
		return m
	} else {
		k := alHead(ks)
		bi := alWrap(alDiv(k, 100000))
		cold := alAnd(
			(bi >= 0),
			func() any {
				return alAnd(
					(bi < xaAirVNblks(blks)),
					func() any {
						return xaAirVHasAttrP(xaAirBlkAttrs(xaAirVBlkAt(blks, bi)), "cold")
					},
				)
			},
		)
		return xaBeWasmEffAcnt(
			alTail(ks),
			across,
			rskip,
			blks,
			func() any { if alTruthy(cold) { return m }; return xaBeWasmEffAcntNames(alGet(across, k), alGet(rskip, k), m) }(),
		)
	}
}

// Choose exclusive shadow-slot-resident vals with `rskip`-adjusted reload counts, loop awareness, and compact stub sizing.
// local
func xaBeWasmSlotResOptLoop(names any, slots any, mult any, acnt any, uses any, luses any, compactP any, m any) any {
	if (names == nil) {
		return m
	} else {
		nm := alHead(names)
		sl := alGet(slots, nm)
		s := func() any {
			v := alGet(acnt, nm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		u := func() any {
			v := alGet(uses, nm)
			if (v == nil) {
				return 0
			} else {
				return v
			}
		}()
		inLp := (!(alGet(luses, nm) == nil))
		ok := alAnd(
			(alGet(mult, sl) == 1),
			func() any {
				return alAnd(
					(s >= 1),
					func() any {
						return func() any { if alTruthy(compactP) { return ((sl < 16) || (alWrap((3 * u)) <= alWrap((7 * s)))) }; return (((!alTruthy(inLp)) || (u <= 4)) && (alWrap((3 * u)) <= alWrap((7 * s)))) }()
					},
				)
			},
		)
		return xaBeWasmSlotResOptLoop(
			alTail(names),
			slots,
			mult,
			acnt,
			uses,
			luses,
			compactP,
			func() any { if alTruthy(ok) { return alPut(m, nm, sl) }; return m }(),
		)
	}
}

// Build mode- and loop-aware exclusive slot-resident map (`val-name -> shadow slot index`).
func xaBeWasmSlotResMapOpt(slots any, across any, rskip any, uses any, blks any, ilb any, compactP any) any {
	ks := mapKeys(slots)
	if (ks == nil) {
		return map[any]any{}
	} else {
		mult := xaBeWasmSlotMult(ks, slots, map[any]any{})
		acnt := xaBeWasmEffAcnt(mapKeys(across), across, rskip, blks, map[any]any{})
		luses := func() any { if ((ilb == nil) || (alLen(ilb) == 0)) { return map[any]any{} }; return xaBeWasmLoopUses(blks, 0, xaAirVNblks(blks), ilb, map[any]any{}) }()
		return xaBeWasmSlotResOptLoop(ks, slots, mult, acnt, uses, luses, compactP, map[any]any{})
	}
}

// Compact Wasm32 `rt_w1d_strbuf_push_i64` and `rt_fbip_strbuf_push_i64` (replaces 4 KiB unrolled SWAR8).
func xaBeWasmDietStrbufI64Routines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_w1d_strbuf_push_i64",
			[]any{
				[]any{alSym("sb"), alSym("val")},
				[]any{alSym("value"), alSym("val")},
				[]any{alSym("unique"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{
				alSym("let*"),
				[]any{
					[]any{alSym("x"), alSym("i64"), []any{alSym("call"), "rt_w1d_val_to_i64", alSym("value")}},
					[]any{alSym("neg"), alSym("i64"), []any{alSym("if"), []any{alSym("<"), alSym("x"), 0}, 1, 0}},
					[]any{
						alSym("u"),
						alSym("i64"),
						[]any{
							alSym("if"),
							[]any{alSym("<"), alSym("x"), 0},
							[]any{alSym("-"), 0, alSym("x")},
							alSym("x"),
						},
					},
					[]any{alSym("buf"), alSym("ptr"), []any{alSym("alloca"), 24}},
					[]any{alSym("idx"), alSym("i64"), 24},
				},
				[]any{
					alSym("if"),
					[]any{alSym("=="), alSym("u"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("idx"), 23},
						[]any{alSym("store"), alSym("i8"), alSym("buf"), 23, []any{alSym("trunc"), alSym("i8"), 48}},
					},
					[]any{
						alSym("while"),
						[]any{alSym("!="), alSym("u"), 0},
						[]any{alSym("set!"), alSym("idx"), []any{alSym("-"), alSym("idx"), 1}},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("buf"),
							alSym("idx"),
							[]any{alSym("trunc"), alSym("i8"), []any{alSym("+"), []any{alSym("urem"), alSym("u"), 10}, 48}},
						},
						[]any{alSym("set!"), alSym("u"), []any{alSym("udiv"), alSym("u"), 10}},
					},
				},
				[]any{
					alSym("if"),
					[]any{alSym("!="), alSym("neg"), 0},
					[]any{
						alSym("progn"),
						[]any{alSym("set!"), alSym("idx"), []any{alSym("-"), alSym("idx"), 1}},
						[]any{
							alSym("store"),
							alSym("i8"),
							alSym("buf"),
							alSym("idx"),
							[]any{alSym("trunc"), alSym("i8"), 45},
						},
					},
				},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("cnt"), alSym("i64"), []any{alSym("-"), 24, alSym("idx")}}},
					[]any{
						alSym("let-mv"),
						[]any{[]any{alSym("out"), alSym("val")}, []any{alSym("n"), alSym("i64")}},
						[]any{alSym("call"), "rt_w1d_strbuf_reserve", alSym("sb"), alSym("cnt"), alSym("unique")},
						[]any{
							alSym("let"),
							[]any{
								[]any{
									alSym("p"),
									alSym("ptr"),
									[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("out")}},
								},
							},
							[]any{
								alSym("memcpy"),
								[]any{alSym("ptr+"), alSym("p"), []any{alSym("+"), alSym("n"), 19}},
								[]any{alSym("ptr+"), alSym("buf"), alSym("idx")},
								alSym("cnt"),
							},
							[]any{alSym("store"), alSym("i64"), alSym("p"), 3, []any{alSym("+"), alSym("n"), alSym("cnt")}},
							[]any{alSym("ret"), alSym("out")},
						},
					},
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_fbip_strbuf_push_i64",
			[]any{[]any{alSym("sb"), alSym("val")}, []any{alSym("x"), alSym("val")}},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("tailcall"), "rt_w1d_strbuf_push_i64", alSym("sb"), alSym("x"), 1},
		},
	}
}

// Frameless struct-getter helpers (`rt_wasm_sget_*`) for `--wasm-compact` 1-block getter outlining.
func xaBeWasmDietSgetRoutines() any {
	return []any{
		[]any{
			alSym("routine"),
			"rt_wasm_sget_any",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("ret"),
				[]any{
					alSym("load"),
					alSym("val"),
					[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
					alSym("off"),
				},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sget_i64",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							alSym("off"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_chk_i64", alSym("r")},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sget_int",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							alSym("off"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_chk_int", alSym("r")},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sget_tag2",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							alSym("off"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_chk_tag2", alSym("r")},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sget_pair",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							alSym("off"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_chk_pair", alSym("r")},
				[]any{alSym("ret"), alSym("r")},
			},
		},
		[]any{
			alSym("routine"),
			"rt_wasm_sget_sub",
			[]any{
				[]any{alSym("v"), alSym("val")},
				[]any{alSym("len_fx"), alSym("i64")},
				[]any{alSym("sym"), alSym("val")},
				[]any{alSym("off"), alSym("i64")},
				[]any{alSym("sub"), alSym("i64")},
			},
			alSym("->"),
			[]any{alSym("val")},
			[]any{alSym("attrs"), alSym("noguard")},
			[]any{alSym("call-void"), "rt_wasm_chk_struct", alSym("v"), alSym("len_fx"), alSym("sym")},
			[]any{
				alSym("let"),
				[]any{
					[]any{
						alSym("r"),
						alSym("val"),
						[]any{
							alSym("load"),
							alSym("val"),
							[]any{alSym("i64->ptr"), []any{alSym("val->i64"), alSym("v")}},
							alSym("off"),
						},
					},
				},
				[]any{alSym("call-void"), "rt_wasm_chk_sub", alSym("r"), alSym("sub")},
				[]any{alSym("ret"), alSym("r")},
			},
		},
	}
}

// True when any parameter `(name . ty)` in `params` has FFI type string `want`.
// local
func xaBeWasmParamsHasTyP(params any, want any) any {
	if (params == nil) {
		return nil
	} else {
		p := alHead(params)
		ty := func() any { if pairp(p) { return alStr(alTail(p)) }; return alStr(p) }()
		if alEqual(ty, want) {
			return true
		} else {
			return xaBeWasmParamsHasTyP(alTail(params), want)
		}
	}
}

// True when any `export-c` declaration in `exps` takes a parameter of FFI type `want` (e.g. `"c-bytes"`).
func xaBeWasmExpsHasTyP(exps any, want any) any {
	if (exps == nil) {
		return nil
	} else if alTruthy(xaBeWasmParamsHasTyP(xaFfiExpParams(alHead(exps)), want)) {
		return true
	} else {
		return xaBeWasmExpsHasTyP(alTail(exps), want)
	}
}

// Convert each export parameter into a val stored in frame slot si (consuming 2 i32 locals for `c-bytes`).
func xaBeWasmExpParamsAt(ps any, si any, li any, fx any, mc any, acc any) any {
	if (ps == nil) {
		return acc
	} else {
		ty := alStr(alTail(alHead(ps)))
		if (alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) {
			rfn := func() any { if alEqual(ty, "c-mut-bytes") { return "rt_ffi_cmutbytes_to_val" }; return "rt_ffi_cbytes_to_val" }()
			push := xaBeWasmAsm(nil, lget(li), op(173), lget(alWrap((li + 1))), op(173), callFn(rfn, mc))
			return xaBeWasmExpParamsAt(
				alTail(ps),
				alWrap((si + 1)),
				alWrap((li + 2)),
				fx,
				mc,
				xaBeWasmSlotPut(si, push, fx, acc),
			)
		} else {
			return xaBeWasmExpParamsAt(
				alTail(ps),
				alWrap((si + 1)),
				alWrap((li + 1)),
				fx,
				mc,
				xaBeWasmSlotPut(si, xaBeWasmFfiIn(ty, mc, xaObjWasmLocalGet(li, nil)), fx, acc),
			)
		}
	}
}

// Convert each export parameter into a val stored in frame slot i.
func xaBeWasmExpParams(ps any, i any, fx any, mc any, acc any) any {
	return xaBeWasmExpParamsAt(ps, i, i, fx, mc, acc)
}

// Wasm valtypes of FFI parameters (`c-bytes` expands to two `i32` params: ptr, len).
func xaBeWasmFfiPvts(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		ty := alStr(alTail(alHead(ps)))
		if (alEqual(ty, "c-bytes") || alEqual(ty, "c-mut-bytes")) {
			return xaBeWasmFfiPvts(alTail(ps), alCons(127, alCons(127, acc)))
		} else {
			return xaBeWasmFfiPvts(alTail(ps), alCons(xaBeWasmFfiVt(ty), acc))
		}
	}
}

