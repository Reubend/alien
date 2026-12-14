// [Alien pure view (go) | 73 fns, 0 structs | 0 effectful]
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

// Higher-order builtin typing (`xa-gtyp-eval-ho-bi-core`) after `apply` through an unknown or bare `fn` callee checks
// its arguments as `any` parameters would (`xa-gtyp-chk-apply-unk-callee`); returns `nil` if unhandled.
func xaGtypEvalHoBi(hn any, argc any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	return xaGtypEvalHoBiCore(
		hn,
		argc,
		args_orig,
		arg_vals,
		env,
		state,
		xaGtypChkApplyUnkCallee(hn, arg_vals, args_orig, env, state, dyn),
	)
}

// Checks that every callable member of `ft` (a single `fn` or a union of functions) has an effect allowed in `state`.
// local
func xaGtypChkFnEffList(hn any, ms any, state any, subst any) any {
	if (ms == nil) {
		return true
	} else {
		_ok := xaGtypChkFnEffVal(hn, alHead(ms), state, subst)
		return xaGtypChkFnEffList(hn, alTail(ms), state, subst)
	}
}

// Checks that `ft` (a function type or closed union containing function types) only uses effects allowed in `state`.
// local
func xaGtypChkFnEffVal(hn any, ft any, state any, subst any) any {
	d := xaGtypDeref(ft, subst)
	if (pairp(d) && alEqual(alHead(d), "fn")) {
		return xaGtypChkCallEffAllowed(hn, xaGtypFnEff(d), state)
	} else if alTruthy(xaGtypOrP(d)) {
		return xaGtypChkFnEffList(hn, nth(1, d), state, subst)
	} else {
		return true
	}
}

// Type-checks `(map-fold fn init m)`: unifies `m`'s key/value types into `fn`'s `(acc k v)` parameters,
// enforces callback effect bounds and `--strict-types` pid/record soundness, checks the second fold step with
// `fn`'s return type, and joins `init` with it via `xa-gtyp-strict-fold-acc-join`.
// local
func xaGtypApplyMapFold(hn any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	gid := alTail(dyn)
	uk := []any{"uv", gid}
	uv := []any{"uv", (gid + 1)}
	uacc := []any{"uv", (gid + 2)}
	uret := []any{"uv", (gid + 3)}
	fexp := []any{"fn", []any{uacc, uk, uv}, uret}
	dyn0 := alCons(alHead(dyn), (gid + 4))
	tm := xaGtypVnUnindex(xaGtypDeref(nth(2, arg_vals), alHead(dyn0)))
	isGmap := (pairp(tm) &&
		(alEqual(alHead(tm), "g") || alEqual(alHead(tm), "m")) &&
		alEqual(nth(1, tm), "map"))
	isRec := xaGtrecTermP(tm)
	isUnkM := ((tm == nil) || alEqual(tm, "map") || (pairp(tm) && alEqual(alHead(tm), "uv")))
	dyn1 := func() any {
		if alTruthy(isRec) {
			fv := xaGtrecFlat(tm, alHead(dyn0))
			rr := xaGtypRecValType(tm, dyn0, alVecRef(state, 10))
			rv := alHead(rr)
			rdyn := alTail(rr)
			if ((alEq(rv, alSym("open")) || alEq(rv, alSym("het"))) &&
				alTruthy(xaGtrecNegClaimP(xaGtrecFFields(fv), alHead(rdyn)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": map-fold cannot widen a record whose fields make a negative effect claim to any")))
			} else if alEq(rv, alSym("open")) {
				if alTruthy(alVecRef(state, 10)) {
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), ": map-fold on an open record leaves extra keys untyped under --strict-types")))
				} else {
					return alCons(xaGtypAbsorbUnkDeep(uv, xaAvlPut(xaGtypUvKey(gid), "sym", alHead(rdyn))), alTail(rdyn))
				}
			} else if alEq(rv, alSym("empty")) {
				return alCons(xaAvlPut(xaGtypUvKey(gid), "sym", alHead(rdyn)), alTail(rdyn))
			} else if alEq(rv, alSym("het")) {
				return alCons(xaGtypAbsorbUnkDeep(uv, xaAvlPut(xaGtypUvKey(gid), "sym", alHead(rdyn))), alTail(rdyn))
			} else {
				return alCons(xaAvlPut(xaGtypUvKey((gid + 1)), rv, xaAvlPut(xaGtypUvKey(gid), "sym", alHead(rdyn))), alTail(rdyn))
			}
		} else if alTruthy(isUnkM) {
			return alCons(xaGtypAbsorbUnkDeep(uv, xaGtypAbsorbUnkDeep(uk, alHead(dyn0))), alTail(dyn0))
		} else if (alTruthy(isGmap) || alEqual(tm, "__err__")) {
			return dyn0
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to map-fold expected map, got ", xaGtypFmtEval(tm, alHead(dyn0), nil)))))
		}
	}()
	mexp := func() any { if alTruthy(isGmap) { return []any{"g", "map", []any{uk, uv}} }; return nil }()
	exps := []any{fexp, uacc, mexp}
	dyn2 := xaGtypChkArgPairs(hn, arg_vals, exps, state, dyn1)
	_pe := xaGtypStrictPidChkErasure(hn, arg_vals, exps, state, dyn2)
	_sl := xaGtypChkStrictLamArgs(args_orig, exps, state, dyn2)
	dyn3 := xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, exps, env, state, dyn2)
	ft := xaGtypDeref(nth(0, arg_vals), alHead(dyn3))
	_efok := xaGtypChkFnEffVal(hn, ft, state, alHead(dyn3))
	tinit := xaGtypOwnUvOrNil(xaGtypResolveEval(uacc, alHead(dyn3), nil), (gid + 2))
	tret := xaGtypOwnUvOrNil(xaGtypResolveEval(uret, alHead(dyn3), nil), (gid + 3))
	dyn4 := func() any {
		if ((!(tret == nil)) && (!(alEqual(tret, "__err__")))) {
			gid4 := alTail(dyn3)
			uret2 := []any{"uv", gid4}
			rk := xaGtypResolveEval(uk, alHead(dyn3), nil)
			rv := xaGtypResolveEval(uv, alHead(dyn3), nil)
			fexp2 := []any{"fn", []any{tret, rk, rv}, uret2}
			f0 := nth(0, args_orig)
			dyn4a := alCons(alHead(dyn3), (gid4 + 1))
			if (pairp(f0) && symbolp(alHead(f0)) && alEqual(alStr(alHead(f0)), "lambda")) {
				return xaGtypRefineLambdaArgs(hn, []any{f0}, []any{nth(0, arg_vals)}, []any{fexp2}, env, state, dyn4a)
			} else {
				return xaGtypChkArgPairs(hn, []any{nth(0, arg_vals)}, []any{fexp2}, state, dyn4a)
			}
		} else {
			return dyn3
		}
	}()
	return xaGtypStrictFoldAccJoin(tinit, tret, dyn4, alVecRef(state, 10))
}

// Type inference and checking for higher-order builtins (`funcall`, `apply`, `spawn`, `xa-try`, `pmap-vec`, `pmap`,
// `pfold`, `map-fold`); returns `nil` if unhandled. `apply` and `spawn` route through `xa-gtyp-eval-apply-like` in
// every mode, so a spawned function's claiming parameters (a refined newtype, an effect contract) are checked as a
// direct call checks them; `xa-try` erases its thunk's result into the `any` slot of its `#(ok val)` vector, so the
// thunk is checked as an `any` argument (`xa-gtyp-chk-any-args`).
func xaGtypEvalHoBiCore(hn any, argc any, args_orig any, arg_vals any, env any, state any, dyn any) any {
	if (alEqual(hn, "map-fold") && alEqual(argc, 3)) {
		return xaGtypApplyMapFold(hn, args_orig, arg_vals, env, state, dyn)
	} else if (alEqual(hn, "funcall") && pairp(arg_vals)) {
		_sl0 := func() any { if pairp(args_orig) { return xaGtypChkStrictLamArgs([]any{alHead(args_orig)}, nil, state, dyn) }; return true }()
		return xaGtypCallFnType(
			"funcall",
			alHead(arg_vals),
			alTail(arg_vals),
			func() any { if pairp(args_orig) { return alTail(args_orig) }; return nil }(),
			env,
			state,
			dyn,
		)
	} else if (alEqual(hn, "apply") &&
		alEqual(argc, 2) &&
		(!(xaGtypApplyVecElem(args_orig, arg_vals, env, state, alHead(dyn)) == nil))) {
		return alCons([]any{
			"g",
			"vec",
			[]any{alHead(xaGtypApplyVecElem(args_orig, arg_vals, env, state, alHead(dyn)))},
		}, dyn)
	} else if (alEqual(hn, "apply") && pairp(arg_vals)) {
		return xaGtypEvalApplyLike("apply", args_orig, arg_vals, env, state, dyn)
	} else if (alEqual(hn, "spawn") && alEqual(argc, 2) && pairp(arg_vals)) {
		return xaGtypEvalApplyLike("spawn", args_orig, arg_vals, env, state, dyn)
	} else if (alEqual(hn, "xa-try") && alEqual(argc, 1)) {
		_tk := xaGtypChkXatryThunk(alHead(arg_vals), state, alHead(dyn))
		dyn1 := xaGtypChkAnyArgs(hn, arg_vals, state, dyn)
		return alCons(xaGtypXatryRet(alHead(arg_vals), state, alHead(dyn1)), dyn1)
	} else if ((alEqual(hn, "pmap-vec") || alEqual(hn, "pmap")) && alEqual(argc, 2)) {
		ctor := func() any { if alEqual(hn, "pmap-vec") { return "vec" }; return "list" }()
		gid := alTail(dyn)
		ua := []any{"uv", gid}
		ub := []any{"uv", (gid + 1)}
		fexp := []any{"fn", []any{ua}, ub}
		cexp := []any{"g", ctor, []any{ua}}
		dyn1 := xaGtypHoHetChk(hn, nth(1, arg_vals), state, alCons(alHead(dyn), (gid + 2)))
		dyn2 := xaGtypChkArgPairs(hn, arg_vals, []any{fexp, cexp}, state, dyn1)
		_pe := xaGtypStrictPidChkErasure(hn, arg_vals, []any{fexp, cexp}, state, dyn2)
		_sl := xaGtypChkStrictLamArgs(args_orig, []any{fexp, cexp}, state, dyn2)
		dyn3 := xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, []any{fexp, cexp}, env, state, dyn2)
		_wp := xaGtypChkWorkerPure(hn, alHead(arg_vals), state, dyn3)
		rb := xaGtypResolveEval(ub, alHead(dyn3), nil)
		if ((rb == nil) || (xaGtypOwnUvOrNil(rb, (gid + 1)) == nil)) {
			return alCons(ctor, dyn3)
		} else {
			return alCons([]any{"g", ctor, []any{rb}}, dyn3)
		}
	} else if (alEqual(hn, "pfold") && alEqual(argc, 4)) {
		gid := alTail(dyn)
		ua := []any{"uv", gid}
		ub := []any{"uv", (gid + 1)}
		uacc := []any{"uv", (gid + 2)}
		uret := []any{"uv", (gid + 3)}
		fexp := []any{"fn", []any{ua}, ub}
		cexp := []any{"fn", []any{uacc, ub}, uret}
		dyn0 := xaGtypHoHetChk(hn, nth(3, arg_vals), state, alCons(alHead(dyn), (gid + 4)))
		txs := xaGtypVnUnindex(xaGtypDeref(nth(3, arg_vals), alHead(dyn0)))
		dyn1 := func() any {
			if (alEqual(txs, "i64-vec") || alEqual(txs, "i32-vec") || alEqual(txs, "u8-vec")) {
				return xaGtypChkArgPairs(hn, []any{"i64"}, []any{ua}, state, dyn0)
			} else if (alEqual(txs, "f64-vec") || alEqual(txs, "f32-vec")) {
				return xaGtypChkArgPairs(hn, []any{"f64"}, []any{ua}, state, dyn0)
			} else if ((txs == nil) || (pairp(txs) && alEqual(alHead(txs), "uv"))) {
				return alCons(xaGtypAbsorbUnkDeep(ua, alHead(dyn0)), alTail(dyn0))
			} else {
				return dyn0
			}
		}()
		xexp := func() any {
			if (alEqual(txs, "vec") ||
				(pairp(txs) && alEqual(alHead(txs), "h") && alEqual(nth(1, txs), "vec")) ||
				(pairp(txs) &&
					alEqual(alHead(txs), "g") &&
					(alEqual(nth(1, txs), "vec") || alEqual(nth(1, txs), "tuple")))) {
				return []any{"g", "vec", []any{ua}}
			} else if (alEqual(txs, "list") ||
				alEqual(txs, "pair") ||
				alEqual(txs, "nil") ||
				(pairp(txs) && alEqual(alHead(txs), "h") && alEqual(nth(1, txs), "list")) ||
				(pairp(txs) &&
					alEqual(alHead(txs), "g") &&
					(alEqual(nth(1, txs), "list") || alEqual(nth(1, txs), "pair")))) {
				return []any{"g", "list", []any{ua}}
			} else if (alTruthy(xaGtypPackedVecStrP(txs)) ||
				(txs == nil) ||
				alEqual(txs, "__err__") ||
				(pairp(txs) && alEqual(alHead(txs), "uv"))) {
				return nil
			} else {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to pfold expected vec/list/packed-vec, got ", xaGtypFmtEval(txs, alHead(dyn1), nil)))))
			}
		}()
		exps := []any{fexp, cexp, uacc, xexp}
		dyn2 := xaGtypChkArgPairs(hn, arg_vals, exps, state, dyn1)
		_pe := xaGtypStrictPidChkErasure(hn, arg_vals, exps, state, dyn2)
		_sl := xaGtypChkStrictLamArgs(args_orig, exps, state, dyn2)
		dyn3 := xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, exps, env, state, dyn2)
		_wp := xaGtypChkWorkersPure(hn, []any{nth(0, arg_vals), nth(1, arg_vals)}, state, dyn3)
		tinit0 := xaGtypResolveEval(uacc, alHead(dyn3), nil)
		tinit := xaGtypOwnUvOrNil(tinit0, (gid + 2))
		tret0 := xaGtypResolveEval(uret, alHead(dyn3), nil)
		tret := xaGtypOwnUvOrNil(tret0, (gid + 3))
		dyn4 := func() any {
			if ((!(tret == nil)) && (!(alEqual(tret, "__err__")))) {
				gid4 := alTail(dyn3)
				uret2 := []any{"uv", gid4}
				cexp2 := []any{"fn", []any{tret, xaGtypResolveEval(ub, alHead(dyn3), nil)}, uret2}
				c0 := nth(1, args_orig)
				dyn4a := alCons(alHead(dyn3), (gid4 + 1))
				if (pairp(c0) && symbolp(alHead(c0)) && alEqual(alStr(alHead(c0)), "lambda")) {
					return xaGtypRefineLambdaArgs(hn, []any{c0}, []any{nth(1, arg_vals)}, []any{cexp2}, env, state, dyn4a)
				} else {
					return xaGtypChkArgPairs(hn, []any{nth(1, arg_vals)}, []any{cexp2}, state, dyn4a)
				}
			} else {
				return dyn3
			}
		}()
		return xaGtypStrictFoldAccJoin(tinit, tret, dyn4, alVecRef(state, 10))
	} else {
		return nil
	}
}

// Refuses an element-less heterogeneous collection `tc` owing an effect obligation (slot 3), or outside
// `--strict-types` (which keeps the elements opaque) a refined type parameter whose instance owes one, as the
// collection of a higher-order builtin, whose callback would receive its elements as `any`
// (`xa-gtyp-vecref-neg-chk`); returns `dyn`.
func xaGtypHoHetChk(hn any, tc any, state any, dyn any) any {
	d := xaGtypDeref(tc, alHead(dyn))
	if ((pairp(d) && alEqual(alHead(d), "h") && (xaGtypHetElems(d) == nil)) ||
		(pairp(d) && alEqual(alHead(d), "tp") && (alVecRef(state, 10) == nil))) {
		return alTail(xaGtypVecrefNegChk(hn, d, nil, state, alCons(nil, dyn)))
	} else {
		return dyn
	}
}

// Evaluates a call site in the generic typechecker and forwards its result to the same charged continuation.
func xaGtypApplyCall(hn any, args_orig any, arg_vals any, env any, kstk any, state any, dyn any) any {
	res := xaGtypApplyCallVal(hn, args_orig, arg_vals, env, state, dyn)
	if ((kstk == nil) && (alVecRef(state, 8) == nil)) {
		return res
	} else {
		return xaGtypCont(alHead(res), env, kstk, state, alTail(res))
	}
}

// Collects unification variable ids present in a call's instantiated parameter types `iptypes` into an AVL set.
func xaGtypCollectUvsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (!pairp(x)) {
			return xaGtypCollectUvsLoop(rem, acc)
		} else if alEqual(alHead(x), "uv") {
			return xaGtypCollectUvsLoop(rem, xaAvlPut(alStr(nth(1, x)), true, acc))
		} else {
			return xaGtypCollectUvsLoop(alCons(alHead(x), alCons(alTail(x), rem)), acc)
		}
	}
}

// Replaces any unbound UV in `uvset` (introduced by an untyped `nil` call argument) with `nil` (`any`) in a resolved return type.
func xaGtypEraseUvsetEval(t0 any, uvset any, kstk any) any {
	if (!pairp(t0)) {
		return xaGtypEraseUvsetCont(t0, uvset, kstk)
	} else if alEqual(alHead(t0), "uv") {
		return xaGtypEraseUvsetCont(
			func() any { if alTruthy(xaSbHasP(alStr(nth(1, t0)), uvset)) { return nil }; return t0 }(),
			uvset,
			kstk,
		)
	} else if (alEqual(alHead(t0), "g") || alEqual(alHead(t0), "m")) {
		as := nth(2, t0)
		if (as == nil) {
			return xaGtypEraseUvsetCont(t0, uvset, kstk)
		} else {
			return xaGtypEraseUvsetEval(
				alHead(as),
				uvset,
				alCons([]any{0, alHead(t0), nth(1, t0), nil, alTail(as)}, kstk),
			)
		}
	} else if alEqual(alHead(t0), "fn") {
		ps := nth(1, t0)
		rt := nth(2, t0)
		ef := xaGtypFnEff(t0)
		if (ps == nil) {
			return xaGtypEraseUvsetEval(rt, uvset, alCons([]any{2, nil, ef}, kstk))
		} else {
			return xaGtypEraseUvsetEval(alHead(ps), uvset, alCons([]any{1, nil, alTail(ps), rt, ef}, kstk))
		}
	} else if alEqual(alHead(t0), "values") {
		ts := nth(1, t0)
		if (ts == nil) {
			return xaGtypEraseUvsetCont(t0, uvset, kstk)
		} else {
			return xaGtypEraseUvsetEval(
				alHead(ts),
				uvset,
				alCons([]any{5, nil, alTail(ts), xaNthSafe(2, t0)}, kstk),
			)
		}
	} else if alEqual(alHead(t0), "?") {
		return xaGtypEraseUvsetEval(nth(1, t0), uvset, alCons([]any{6}, kstk))
	} else if alTruthy(xaGtypOrP(t0)) {
		ms := nth(1, t0)
		return xaGtypEraseUvsetEval(
			alHead(ms),
			uvset,
			alCons([]any{9, nil, alTail(ms), xaNthSafe(2, t0)}, kstk),
		)
	} else if alEqual(alHead(t0), "u") {
		return xaGtypEraseUvsetEval(nth(1, t0), uvset, alCons([]any{3, nth(2, t0)}, kstk))
	} else if alEqual(alHead(t0), "vn") {
		len0 := func() any { if alTruthy(xaVluLenHasUvInP(nth(3, t0), uvset)) { return nil }; return nth(3, t0) }()
		return xaGtypEraseUvsetEval(
			nth(2, t0),
			uvset,
			alCons([]any{10, nth(1, t0), len0, xaNthSafe(4, t0)}, kstk),
		)
	} else {
		return xaGtypEraseUvsetCont(t0, uvset, kstk)
	}
}

// Continuation dispatcher for `xa-gtyp-erase-uvset-eval`.
func xaGtypEraseUvsetCont(val any, uvset any, kstk any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(3, fr))
			rest := nth(4, fr)
			if (rest == nil) {
				return xaGtypEraseUvsetCont([]any{nth(1, fr), nth(2, fr), reverse(ndone)}, uvset, rem)
			} else {
				return xaGtypEraseUvsetEval(
					alHead(rest),
					uvset,
					alCons([]any{0, nth(1, fr), nth(2, fr), ndone, alTail(rest)}, rem),
				)
			}
		} else if alEqual(kind, 1) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			if (rest == nil) {
				return xaGtypEraseUvsetEval(nth(3, fr), uvset, alCons([]any{2, reverse(ndone), nth(4, fr)}, rem))
			} else {
				return xaGtypEraseUvsetEval(
					alHead(rest),
					uvset,
					alCons([]any{1, ndone, alTail(rest), nth(3, fr), nth(4, fr)}, rem),
				)
			}
		} else if alEqual(kind, 2) {
			return xaGtypEraseUvsetCont(xaGtypMkFn(nth(1, fr), val, nth(2, fr)), uvset, rem)
		} else if alEqual(kind, 3) {
			return xaGtypEraseUvsetEval(nth(1, fr), uvset, alCons([]any{4, val}, rem))
		} else if alEqual(kind, 4) {
			return xaGtypEraseUvsetCont([]any{"u", nth(1, fr), val}, uvset, rem)
		} else if alEqual(kind, 5) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			expl := nth(3, fr)
			if (rest == nil) {
				return xaGtypEraseUvsetCont(
					func() any { if alTruthy(expl) { return []any{"values", reverse(ndone), true} }; return []any{"values", reverse(ndone)} }(),
					uvset,
					rem,
				)
			} else {
				return xaGtypEraseUvsetEval(alHead(rest), uvset, alCons([]any{5, ndone, alTail(rest), expl}, rem))
			}
		} else if alEqual(kind, 9) {
			ndone := alCons(val, nth(1, fr))
			rest := nth(2, fr)
			inf := nth(3, fr)
			if (rest == nil) {
				return xaGtypEraseUvsetCont(xaGtypMkOrK(reverse(ndone), inf), uvset, rem)
			} else {
				return xaGtypEraseUvsetEval(alHead(rest), uvset, alCons([]any{9, ndone, alTail(rest), inf}, rem))
			}
		} else if alEqual(kind, 10) {
			return xaGtypEraseUvsetCont(
				func() any { if (nth(2, fr) == nil) { return func() any { if alEqual(nth(1, fr), "vec") { return []any{"g", "vec", []any{val}} }; return nth(1, fr) }() }; return xaGtypMkVnK(nth(1, fr), val, nth(2, fr), nth(3, fr)) }(),
				uvset,
				rem,
			)
		} else {
			return xaGtypEraseUvsetCont(xaGtypMkOpt(val), uvset, rem)
		}
	}
}

// Explicit-stack walk pairing an instantiated type `pt` with an actual type, classifying the occurrences of the
// unification variable `uid` in `pt`: 0 none, 1 every occurrence meets bottom ("__err__"), 2 some may hold a value.
// Occurrences under constructors other than `"g"` (functions, maps, unions, ...) conservatively count as values.
func xaGtypOccBotLoop(stk any, uid any, subst any, st any) any {
	if ((stk == nil) || alEqual(st, 2)) {
		return st
	} else {
		pt := alHead(alHead(stk))
		at := alTail(alHead(stk))
		rem := alTail(stk)
		if (pairp(pt) && alEqual(alHead(pt), "uv")) {
			if alEqual(nth(1, pt), uid) {
				return xaGtypOccBotLoop(
					rem,
					uid,
					subst,
					func() any { if alEqual(xaGtypDeref(at, subst), "__err__") { return func() any { if alEqual(st, 0) { return 1 }; return st }() }; return 2 }(),
				)
			} else {
				return xaGtypOccBotLoop(rem, uid, subst, st)
			}
		} else if (pairp(pt) && alEqual(alHead(pt), "?")) {
			d := xaGtypDeref(at, subst)
			if (alEqual(d, "__err__") || alEqual(d, "nil")) {
				return xaGtypOccBotLoop(alCons(alCons(nth(1, pt), "__err__"), rem), uid, subst, st)
			} else if (pairp(d) && alEqual(alHead(d), "?")) {
				return xaGtypOccBotLoop(alCons(alCons(nth(1, pt), nth(1, d)), rem), uid, subst, st)
			} else {
				return xaGtypOccBotLoop(alCons(alCons(nth(1, pt), d), rem), uid, subst, st)
			}
		} else if (pairp(pt) && alEqual(alHead(pt), "g")) {
			d := xaGtypDeref(at, subst)
			pargs := nth(2, pt)
			if alEqual(d, "__err__") {
				return xaGtypOccBotLoop(xaGtypPushPairs(pargs, pargs, rem), uid, subst, st)
			} else if (pairp(d) &&
				alEqual(alHead(d), "g") &&
				alEqual(nth(1, d), nth(1, pt)) &&
				alEqual(xaListLen(nth(2, d)), xaListLen(pargs))) {
				return xaGtypOccBotLoop(xaGtypPushPairs(pargs, nth(2, d), rem), uid, subst, st)
			} else {
				return xaGtypOccBotLoop(xaGtypOccUnknown(pargs, rem), uid, subst, st)
			}
		} else if (pairp(pt) && alTruthy(xaGtypOccursP(uid, []any{pt}, nil))) {
			return 2
		} else {
			return xaGtypOccBotLoop(rem, uid, subst, st)
		}
	}
}

// Pairs every sub-type with `nil` (an unknown actual) for `xa-gtyp-occ-bot-loop`.
func xaGtypOccUnknown(pts any, stk any) any {
	if (pts == nil) {
		return stk
	} else {
		return xaGtypOccUnknown(alTail(pts), alCons(alCons(alHead(pts), nil), stk))
	}
}

// Lists the names in `qs` whose marker variables ("p:<q>") in a return template meet bottom at every occurrence
// of an inferred body type.
func xaGtypBotQs(qs any, template any, inf any, acc any) any {
	if (qs == nil) {
		return reverse(acc)
	} else {
		return xaGtypBotQs(
			alTail(qs),
			template,
			inf,
			func() any { if alEqual(xaGtypOccBotLoop([]any{alCons(template, inf)}, alCat("p:", alHead(qs)), nil, 0), 1) { return alCons(alHead(qs), acc) }; return acc }(),
		)
	}
}

// Maps every type parameter name of a return type to its marker variable ("uv" "p:<q>") for return templates.
func xaGtypMarkerTmap(qs any, tmap any) any {
	if (qs == nil) {
		return tmap
	} else {
		return xaGtypMarkerTmap(alTail(qs), xaAvlPut(alHead(qs), []any{"uv", alCat("p:", alHead(qs))}, tmap))
	}
}

// Lists the type parameter names bound in a (possibly empty) type-parameter map.
func xaGtypTmapNames(tmap any) any {
	if (tmap == nil) {
		return nil
	} else {
		return mapKeys(tmap)
	}
}

// Fresh variables for the type parameters a polymorphic function's signature `(rawps rawret)` mentions: its own
// explicit `(def (name tp ...) ...)` parameters, then the module-wide data/struct parameters no declared nullary type
// shadows (or that it uses as a length or row variable).
func xaGtypFnTparamTmap(fn any, rawps any, rawret any, st0 any) any {
	sig := []any{rawps, rawret}
	fr := xaGtypFreshTmapLoop(
		sig,
		xaStrListToAvl(xaSbGetVal(alCat(" ?gfntp:", fn), st0), nil),
		nil,
		0,
		nil,
	)
	return alHead(xaGtypFreshTmapLoop(sig, xaSbGetVal(" ?all_tparams", st0), alHead(fr), alTail(fr), st0))
}

// Probes a polymorphic body's result with selected parameters overridden to bottom, reusing its mutability facts. The
// probe's substitution carries `" ?probe"`: it only computes bottom flags, so bottom sink checks stay off there.
func xaGtypProbeBody(fn any, funs any, ft2 any, st0 any, msets any, grtbl any, tmap any, wlim any, w any) any {
	frec := xaSbGetVal(fn, funs)
	rawps := alHead(xaSbGetVal(alCat(" ?gfn:", fn), st0))
	body := nth(3, frec)
	sktmap := xaGtypSkolemTmap(xaSbGetVal(alCat(" ?gfntp:", fn), st0), nil)
	ptmap := xaGtypTmapMerge(xaGtypTmapNames(tmap), tmap, sktmap)
	ptypes := xaGtypRawList(rawps, ptmap, st0, nil)
	env0 := xaGtypEnvBindParams(nth(2, frec), ptypes, alCons(nil, nil))
	state := xaGtypMakeState(fn, funs, ft2, st0, alGet(msets, fn), grtbl, true, sktmap, wlim)
	d0 := xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w))
	er := xaGtypEval(
		xaTypLastExpr(body),
		env0,
		nil,
		state,
		alCons(xaAvlPut(" ?probe", true, alHead(d0)), alTail(d0)),
	)
	return alCons(xaGtypResolveEval(alHead(er), alHead(alTail(er)), nil), func() any { if (wlim == nil) { return w }; return alTail(alTail(er)) }())
}

// Copies the entries named in `ks` from `src` over `dst`.
func xaGtypTmapMerge(ks any, src any, dst any) any {
	if (ks == nil) {
		return dst
	} else {
		return xaGtypTmapMerge(alTail(ks), src, xaAvlPut(alHead(ks), alTail(xaAvlGet(alHead(ks), src)), dst))
	}
}

// Keeps parameters whose result slots stay bottom when every corresponding input slot is bottom.
func xaGtypPresQs(qs any, bot any, template any, fn any, funs any, ft2 any, st0 any, msets any, grtbl any, acc any, wlim any, w any) any {
	if (qs == nil) {
		return alCons(reverse(acc), w)
	} else if alTruthy(member(alHead(qs), bot)) {
		return xaGtypPresQs(
			alTail(qs),
			bot,
			template,
			fn,
			funs,
			ft2,
			st0,
			msets,
			grtbl,
			alCons(alHead(qs), acc),
			wlim,
			w,
		)
	} else {
		pr := xaGtypProbeBody(fn, funs, ft2, st0, msets, grtbl, xaAvlPut(alHead(qs), "__err__", nil), wlim, w)
		inf := alHead(pr)
		return xaGtypPresQs(
			alTail(qs),
			bot,
			template,
			fn,
			funs,
			ft2,
			st0,
			msets,
			grtbl,
			func() any { if alEqual(xaGtypOccBotLoop([]any{alCons(template, inf)}, alCat("p:", alHead(qs)), nil, 0), 1) { return alCons(alHead(qs), acc) }; return acc }(),
			wlim,
			alTail(pr),
		)
	}
}

// Re-probes each function with surviving bottom flags, in order, without rewriting unchanged entries.
func xaGtypFlagsRound(cands any, funs any, ft2 any, st0 any, msets any, grtbl any, changed any, wlim any, w any) any {
	if (cands == nil) {
		return []any{grtbl, changed, w}
	} else {
		c := alHead(cands)
		fn := nth(0, c)
		template := nth(1, c)
		bkey := nth(3, c)
		pkey := nth(4, c)
		bot0 := xaSbGetVal(bkey, grtbl)
		pres0 := xaSbGetVal(pkey, grtbl)
		if ((bot0 == nil) && (pres0 == nil)) {
			return xaGtypFlagsRound(alTail(cands), funs, ft2, st0, msets, grtbl, changed, wlim, w)
		} else {
			bp := func() any { if (bot0 == nil) { return alCons(nil, w) }; return xaGtypProbeBody(fn, funs, ft2, st0, msets, grtbl, nil, wlim, w) }()
			bot1 := func() any { if (bot0 == nil) { return nil }; return xaGtypBotQs(bot0, template, alHead(bp), nil) }()
			pr := xaGtypPresQs(pres0, bot1, template, fn, funs, ft2, st0, msets, grtbl, nil, wlim, alTail(bp))
			pres1 := alHead(pr)
			bchg := (!(alEqual(bot0, bot1)))
			pchg := (!(alEqual(pres0, pres1)))
			gr1 := func() any { if alTruthy(bchg) { return xaSbPut(bkey, bot1, grtbl) }; return grtbl }()
			gr2 := func() any { if alTruthy(pchg) { return xaSbPut(pkey, pres1, gr1) }; return gr1 }()
			return xaGtypFlagsRound(
				alTail(cands),
				funs,
				ft2,
				st0,
				msets,
				gr2,
				alOr(changed, func() any { return alOr(bchg, func() any { return pchg }) }),
				wlim,
				alTail(pr),
			)
		}
	}
}

// Iterates optimistic bottom flags to convergence, or drops all flags at the round cap.
func xaGtypFlagsFix(cands any, funs any, ft2 any, st0 any, msets any, grtbl any, rounds any, wlim any, w any) any {
	if (rounds > 64) {
		return alCons(xaGtypFlagsClear(cands, grtbl), w)
	} else {
		r := xaGtypFlagsRound(cands, funs, ft2, st0, msets, grtbl, nil, wlim, w)
		if alTruthy(nth(1, r)) {
			return xaGtypFlagsFix(cands, funs, ft2, st0, msets, nth(0, r), (rounds + 1), wlim, nth(2, r))
		} else {
			return alCons(nth(0, r), nth(2, r))
		}
	}
}

// Drops the bottom flags of every candidate when the fixpoint fails to converge.
func xaGtypFlagsClear(cands any, grtbl any) any {
	if (cands == nil) {
		return grtbl
	} else {
		c := alHead(cands)
		return xaGtypFlagsClear(alTail(cands), xaSbPut(nth(4, c), nil, xaSbPut(nth(3, c), nil, grtbl)))
	}
}

// Seeds the optimistic fixpoint: every return-template parameter starts flagged both bottom and bottom-preserving.
func xaGtypFlagsSeed(cands any, grtbl any) any {
	if (cands == nil) {
		return grtbl
	} else {
		c := alHead(cands)
		return xaGtypFlagsSeed(
			alTail(cands),
			xaSbPut(nth(4, c), nth(2, c), xaSbPut(nth(3, c), nth(2, c), grtbl)),
		)
	}
}

// Collects polymorphic return templates and their flag keys in declaration order.
func xaGtypFlagCands(names any, funs any, st0 any, grtbl any, decl any, acc any) any {
	return xaGtypFlagCandsIdx(names, funs, st0, xaSbGetVal(" ?gfn-index", st0), grtbl, decl, acc)
}

// Indexed inner loop for `xa-gtyp-flag-cands` reusing `" ?gfn-index"` to avoid per-function key concatenation.
func xaGtypFlagCandsIdx(names any, funs any, st0 any, gidx any, grtbl any, decl any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		ghit := func() any { if (gidx == nil) { return xaSbGetVal(alCat(" ?gfn:", fn), st0) }; return alGet(gidx, fn) }()
		rawret := func() any { if (ghit == nil) { return nil }; return alTail(ghit) }()
		inf := func() any { if (alTruthy(decl) || alTruthy(rawret)) { return nil }; return xaSbGetVal(fn, grtbl) }()
		raw := func() any {
			if alTruthy(decl) {
				return rawret
			} else if alTruthy(inf) {
				return alHead(ghit)
			} else {
				return nil
			}
		}()
		if ((ghit == nil) || (raw == nil) || (nth(3, alGet(funs, fn)) == nil)) {
			return xaGtypFlagCandsIdx(alTail(names), funs, st0, gidx, grtbl, decl, acc)
		} else {
			qs := xaGtypTmapNames(
				xaGtypFnTparamTmap(
					fn,
					func() any { if alTruthy(decl) { return nil }; return raw }(),
					func() any { if alTruthy(decl) { return raw }; return nil }(),
					st0,
				),
			)
			c := func() any {
				if (qs == nil) {
					return nil
				} else {
					tm := xaGtypMarkerTmap(qs, nil)
					tpl := func() any { if alTruthy(decl) { return xaGtypRawEval(raw, tm, st0, nil) }; return nth(0, xaGtypFreshUvsEval(inf, tm, nil, nil, 0)) }()
					return []any{fn, tpl, qs, alCat(" ?bot:", fn), alCat(" ?pres:", fn)}
				}
			}()
			return xaGtypFlagCandsIdx(
				alTail(names),
				funs,
				st0,
				gidx,
				grtbl,
				decl,
				func() any { if (c == nil) { return acc }; return alCons(c, acc) }(),
			)
		}
	}
}

// Instantiates a polymorphic callee's result: a parameter whose result slots its body proves empty becomes bottom,
// and so does a bottom-preserving parameter whose every argument slot is bottom; the rest keep their variables.
func xaGtypCallRetTmap(hn any, tmap any, iptypes any, arg_vals any, subst any, grtbl any) any {
	if (tmap == nil) {
		return nil
	} else {
		bot := xaSbGetVal(alCat(" ?bot:", hn), grtbl)
		pres := xaSbGetVal(alCat(" ?pres:", hn), grtbl)
		return xaGtypCallRetPres(pres, iptypes, arg_vals, subst, xaGtypCallRetBot(bot, tmap))
	}
}

// Binds every body-proven bottom parameter to "__err__".
func xaGtypCallRetBot(qs any, tmap any) any {
	if (qs == nil) {
		return tmap
	} else {
		return xaGtypCallRetBot(alTail(qs), xaAvlPut(alHead(qs), "__err__", tmap))
	}
}

// Binds a bottom-preserving parameter to "__err__" when its variable is still unbound and all of its argument slots
// are bottom.
func xaGtypCallRetPres(qs any, iptypes any, arg_vals any, subst any, tmap any) any {
	if (qs == nil) {
		return tmap
	} else {
		hit := xaAvlGet(alHead(qs), tmap)
		u := func() any { if (hit == nil) { return nil }; return alTail(hit) }()
		d := func() any { if (pairp(u) && alEqual(alHead(u), "uv")) { return xaGtypDeref(u, subst) }; return nil }()
		allbot := (pairp(d) &&
			alEqual(alHead(d), "uv") &&
			alEqual(xaGtypOccBotLoop(xaGtypPushPairs(iptypes, arg_vals, nil), nth(1, u), subst, 0), 1))
		return xaGtypCallRetPres(
			alTail(qs),
			iptypes,
			arg_vals,
			subst,
			func() any { if alTruthy(allbot) { return xaAvlPut(alHead(qs), "__err__", tmap) }; return tmap }(),
		)
	}
}

// Erases the call's own unbound type variables in its result (`uvset` built from `terms`) to `any`, so a parameter
// the arguments do not determine and the body does not prove empty never acts as bottom in a later join.
func xaGtypEraseCallUvs(r0 any, terms any) any {
	if (!pairp(r0)) {
		return r0
	} else {
		uvset := xaGtypCollectUvsLoop(terms, nil)
		if (uvset == nil) {
			return r0
		} else {
			return xaGtypEraseUvsetEval(r0, uvset, nil)
		}
	}
}

// Extracts each thunk's primary return type for `__xa_par_vec` so `par-let` bindings preserve static types as a tuple.
func xaGtypParVecSlots(arg_vals any, subst any, acc any) any {
	if (arg_vals == nil) {
		return []any{"g", "tuple", reverse(acc)}
	} else {
		da := xaGtypDeref(alHead(arg_vals), subst)
		return xaGtypParVecSlots(
			alTail(arg_vals),
			subst,
			alCons(func() any { if (pairp(da) && alEqual(alHead(da), "fn")) { return xaGtypPrimaryType(nth(2, da), subst) }; return nil }(), acc),
		)
	}
}

// Computes optional expected argument types for `vec-set`/`put` so `--strict-types` checks untyped lambda values against concrete container slots.
func xaGtypVecsetStrictExps(args_orig any, arg_vals any, subst any) any {
	t0 := xaGtypDeref(nth(0, arg_vals), subst)
	if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(nth(1, t0), "vec") &&
		alEqual(xaListLen(nth(2, t0)), 1)) {
		return []any{nil, nil, alHead(nth(2, t0))}
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		alEqual(nth(1, t0), "map") &&
		alEqual(xaListLen(nth(2, t0)), 2)) {
		return []any{nil, nth(0, nth(2, t0)), nth(1, nth(2, t0))}
	} else if (pairp(t0) && alEqual(alHead(t0), "g") && alEqual(nth(1, t0), "tuple")) {
		idx := nth(1, args_orig)
		ts := nth(2, t0)
		n := xaListLen(ts)
		if (numberp(idx) && (!f64p(idx))) {
			ridx := func() any { if (idx < 0) { return (n + idx) }; return idx }()
			if ((ridx >= 0) && (ridx < n)) {
				return []any{nil, nil, nth(ridx, ts)}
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

// True when every return type in `xs` is bottom (`"__err__"`).
func xaGtypGenUnionAllErrP(xs any) any {
	if (xs == nil) {
		return true
	} else if alEqual(alHead(xs), "__err__") {
		return xaGtypGenUnionAllErrP(alTail(xs))
	} else {
		return nil
	}
}

// True when any return type in `xs` is a multi-value `("values" ...)` term.
func xaGtypGenUnionHasValsP(xs any) any {
	if (xs == nil) {
		return nil
	} else if (pairp(alHead(xs)) && alEqual(alHead(alHead(xs)), "values")) {
		return true
	} else {
		return xaGtypGenUnionHasValsP(alTail(xs))
	}
}

// Joins a list of multi-value return types with `xa-gtyp-join2-strict`.
func xaGtypGenUnionJoinVals(xs any, acc any, dyn any) any {
	if (xs == nil) {
		return alCons(acc, dyn)
	} else {
		jr := xaGtypJoin2Strict(acc, alHead(xs), dyn, true)
		return xaGtypGenUnionJoinVals(alTail(xs), alHead(jr), alTail(jr))
	}
}

// Pre-checks that every closed-union member in `ms` is concrete (not `any` or an open `uv`) and fits a fresh
// instantiation of the 1-arg generic callee described by `spec`, without side effects on failure.
func xaGtypGenUnionFitsP(ms any, spec any, dyn any) any {
	if (ms == nil) {
		return true
	} else {
		dm := xaGtypDeref(alHead(ms), alHead(dyn))
		if ((dm == nil) || (pairp(dm) && alEqual(alHead(dm), "uv"))) {
			return nil
		} else {
			rawps := alVecRef(spec, 1)
			rawret := alVecRef(spec, 2)
			fntps := alVecRef(spec, 4)
			fneff := alVecRef(spec, 5)
			alltp := alVecRef(spec, 6)
			st0 := alVecRef(spec, 11)
			fr0 := xaGtypFreshFromList(fntps, nil, alTail(dyn))
			fr := xaGtypFreshTmapLoop([]any{rawps, rawret}, alltp, alHead(fr0), alTail(fr0), st0)
			tmap1 := alHead(fr)
			dyn1 := alCons(alHead(dyn), alTail(fr))
			iptypes0 := xaGtypRawList(rawps, tmap1, st0, nil)
			iptypes := func() any { if (fneff == nil) { return iptypes0 }; return xaGtypInstEffPtypes(iptypes0, fneff, nil) }()
			fit := xaGtypArgPairsFit([]any{dm}, iptypes, dyn1, 0)
			if (alHead(fit) < 0) {
				return xaGtypGenUnionFitsP(alTail(ms), spec, alTail(fit))
			} else {
				return nil
			}
		}
	}
}

// Evaluates a 1-arg generic call over every member of a closed union `ms` (already proven by
// `xa-gtyp-gen-union-fits-p`), checking effects and generic recheck refs per member and combining all member
// return types into a canonical closed union (or strict join for multi-value returns).
func xaGtypGenUnionEval(ms any, spec any, state any, dyn any, acc any) any {
	if (ms == nil) {
		rets := reverse(acc)
		if (rets == nil) {
			return alCons(nil, dyn)
		} else if alTruthy(xaGtypGenUnionHasValsP(rets)) {
			return xaGtypGenUnionJoinVals(alTail(rets), alHead(rets), dyn)
		} else if alTruthy(xaGtypGenUnionAllErrP(rets)) {
			return alCons("__err__", dyn)
		} else {
			return alCons(xaGtypMkOr(rets), dyn)
		}
	} else {
		hn := alVecRef(spec, 0)
		rawps := alVecRef(spec, 1)
		rawret := alVecRef(spec, 2)
		fhit := alVecRef(spec, 3)
		fntps := alVecRef(spec, 4)
		fneff := alVecRef(spec, 5)
		alltp := alVecRef(spec, 6)
		grhit := alVecRef(spec, 7)
		isinf := alVecRef(spec, 8)
		curfn := alVecRef(spec, 9)
		ft2 := alVecRef(spec, 10)
		st0 := alVecRef(spec, 11)
		grtbl := alVecRef(spec, 12)
		dm := xaGtypDeref(alHead(ms), alHead(dyn))
		av := []any{dm}
		fr0 := xaGtypFreshFromList(fntps, nil, alTail(dyn))
		fr := xaGtypFreshTmapLoop([]any{rawps, rawret}, alltp, alHead(fr0), alTail(fr0), st0)
		tmap1 := alHead(fr)
		dyn1 := alCons(alHead(dyn), alTail(fr))
		iptypes0 := xaGtypRawList(rawps, tmap1, st0, nil)
		iptypes := func() any { if (fneff == nil) { return iptypes0 }; return xaGtypInstEffPtypes(iptypes0, fneff, nil) }()
		dyn2a := xaGtypStrictPidFix(hn, av, iptypes, state, alTail(xaGtypArgPairsFit(av, iptypes, dyn1, 0)))
		_pe := xaGtypStrictPidChkErasure(hn, av, iptypes, state, dyn2a)
		dyn2 := xaGtypEffTpNoteRef(hn, xaGtypTmapNames(tmap1), tmap1, state, dyn2a)
		emap := func() any {
			if (fneff == nil) {
				return nil
			} else {
				return xaGtypBindRetOnly(
					hn,
					rawps,
					fneff,
					st0,
					xaGtypBindEffWork(xaGtypPushEffPairs(iptypes0, av, nil, nil), fneff, alHead(dyn2), nil, nil),
				)
			}
		}()
		_effok := func() any {
			if (fneff == nil) {
				return true
			} else {
				return xaGtypChkCallEffAllowed(
					hn,
					xaGtypEffSubstOne(xaGtypFnCapEff(hn, st0), fneff, emap, alSym("subst"), nil),
					state,
				)
			}
		}()
		rr := func() any {
			if (!(rawret == nil)) {
				rtmap := xaGtypCallRetTmap(hn, tmap1, iptypes, av, alHead(dyn2), grtbl)
				iret0 := xaGtypRawEval(rawret, rtmap, st0, nil)
				iret := func() any { if (fneff == nil) { return iret0 }; return xaGtypRwEffEval(iret0, fneff, emap, alSym("substt"), nil) }()
				r0 := xaGtypResolveEval(iret, alHead(dyn2), nil)
				return alCons(xaGtypEraseCallUvs(r0, alCons(iret, iptypes)), dyn2)
			} else if alTruthy(xaGtypWidenedP(grhit)) {
				return alCons(nil, dyn2)
			} else if (!(grhit == nil)) {
				rtmap := xaGtypCallRetTmap(hn, tmap1, iptypes, av, alHead(dyn2), grtbl)
				ufr := xaGtypFreshUvsEval(grhit, rtmap, nil, nil, alTail(dyn2))
				dyn3 := alCons(alHead(dyn2), nth(2, ufr))
				iret := func() any { if (fneff == nil) { return nth(0, ufr) }; return xaGtypRwEffEval(nth(0, ufr), fneff, emap, alSym("substt"), nil) }()
				r0 := xaGtypResolveEval(iret, alHead(dyn3), nil)
				return alCons(xaGtypEraseCallUvs(r0, []any{iret}), dyn3)
			} else if (alTruthy(isinf) && alEqual(hn, curfn)) {
				return alCons("__err__", dyn2)
			} else {
				rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
				iret := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
				return alCons(xaGtypResolveEval(iret, alHead(dyn2), nil), dyn2)
			}
		}()
		return xaGtypGenUnionEval(alTail(ms), spec, state, alTail(rr), alCons(alHead(rr), acc))
	}
}

// Attempts per-member checking of a 1-arg generic call on closed-union members `ms`, returning `(ret . dyn)`
// when every member fits or `nil` to fall back to the normal raising path.
func xaGtypGenUnionTry(ms any, spec any, state any, dyn any) any {
	if alTruthy(xaGtypGenUnionFitsP(ms, spec, dyn)) {
		return xaGtypGenUnionEval(ms, spec, state, dyn, nil)
	} else {
		return nil
	}
}

// Rejects a call through a function VALUE that would put an argument value into a bottom slot of the function's
// parameter type (`xa-gtyp-bot-sink-bad-p`): the function was checked or joined assuming that slot empty, as for the
// `(fn ((Opt __err__)) i64)` join of `(mk (None))` and a `pf` trusting `(Opt (Router !pure))`.
func xaGtypChkBotSinks(callee any, args any, fps any, state any, dyn any) any {
	if ((pairp(args) == nil) || (pairp(fps) == nil)) {
		return true
	} else if alTruthy(xaGtypBotSinkBadP(alHead(args), alHead(fps), alHead(dyn))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": argument to ", alCat(callee, alCat(" expected ", alCat(xaGtypFmtEval(alHead(fps), alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(alHead(args), alHead(dyn), nil)))))))))
	} else {
		return xaGtypChkBotSinks(callee, alTail(args), alTail(fps), state, dyn)
	}
}

// Core generic call-site type inference/checking handling polymorphic user functions, higher-order calls,
// `(future T)` thunks, generic structs/ADTs, tuples, and builtins.
func xaGtypApplyCallVal(hn any, args_orig any, arg_vals0 any, env any, state any, dyn any) any {
	arg_vals := xaGtypPrimaryList(arg_vals0, alHead(dyn), nil)
	hlen := alLen(hn)
	hc0 := func() any { if (hlen > 0) { return alAt(hn, 0) }; return 0 }()
	if (hlen == 0) {
		if pairp(arg_vals) {
			return xaGtypCallFnType(
				"<expr>",
				alHead(arg_vals),
				alTail(arg_vals),
				func() any { if pairp(args_orig) { return alTail(args_orig) }; return nil }(),
				env,
				state,
				dyn,
			)
		} else {
			return alCons(nil, dyn)
		}
	} else if ((hc0 == 95) && alTruthy(xaGtypApcvSysHeadP(hn, arg_vals, env, state, dyn))) {
		return xaGtypApplyCallValSys(hn, args_orig, arg_vals, state, dyn)
	} else if ((hc0 == 120) &&
		alEqual(hn, "xa-try") &&
		pairp(arg_vals) &&
		(alTail(arg_vals) == nil) &&
		alTruthy(xaGtypBuiltinHeadP(hn, env, state)) &&
		alTruthy(xaGtypFnArityPosP(alHead(arg_vals), dyn))) {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": xa-try expects a 0-argument thunk, got ", alCat(alStr(xaListLen(nth(1, xaGtypDeref(alHead(arg_vals), alHead(dyn))))), "-arg function")))))
	} else {
		ebh := xaAvlGet(hn, alHead(env))
		if (!(ebh == nil)) {
			ir := xaGtypEnvLookupInst(alTail(ebh), dyn)
			return xaGtypCallFnType(hn, alHead(ir), arg_vals, args_orig, env, state, alTail(ir))
		} else {
			argc := alLen(arg_vals)
			curfn := alVecRef(state, 0)
			funs := alVecRef(state, 1)
			ft2 := alVecRef(state, 2)
			st0 := alVecRef(state, 3)
			isinf := alVecRef(state, 6)
			ghit := xaGtypRawSignature(hn, state)
			isSp := xaGtypStdPolyP(hn)
			ustd := func() any { if alTruthy(isSp) { return ((!(alVecRef(state, 13) == nil)) && (!(xaSbGetVal(alCat(" ?user_std:", hn), st0) == nil))) }; return nil }()
			isUfn := func() any { if alTruthy(isSp) { return nil }; return alOr((!(ghit == nil)), func() any { return xaSbHasP(hn, funs) }) }()
			if alTruthy(xaGtrecOpSiteP(
				hn,
				argc,
				args_orig,
				arg_vals,
				func() any { if alTruthy(isSp) { return ustd }; return isUfn }(),
				alHead(dyn),
			)) {
				_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
				return xaGtypRecUpdKeepNeg(hn, arg_vals, xaGtrecOp(hn, args_orig, arg_vals, state, dyn), state)
			} else if (alTruthy(isSp) && (!alTruthy(ustd)) && alTruthy(xaGtypRawsigUntypedP(ghit))) {
				_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
				return xaGtypEvalStdPoly(hn, argc, args_orig, arg_vals, state, dyn)
			} else if (alTruthy(isUfn) || (alTruthy(isSp) && ((!(ghit == nil)) || alTruthy(xaSbHasP(hn, funs))))) {
				return xaGtypApcvUser(hn, args_orig, arg_vals, env, state, dyn, argc, ghit, curfn, ft2, st0, isinf)
			} else {
				return xaGtypApcvBi(hn, args_orig, arg_vals, env, state, dyn, argc)
			}
		}
	}
}

// Tests whether `hn` is one of the privileged `__xa_*` system builtins that `apply-call-val` handles directly: parallel
// splits (`__xa_par_vec`, `__xa_par_run`, `__xa_par_ref`), bare `__xa_future`, and the 0-arg `__xa_b_xa-try` thunk check.
// local
func xaGtypApcvSysHeadP(hn any, arg_vals any, env any, state any, dyn any) any {
	if alEqual(hn, "__xa_par_vec") {
		return true
	} else if alEqual(hn, "__xa_par_run") {
		return true
	} else if alEqual(hn, "__xa_par_ref") {
		return true
	} else if alEqual(hn, "__xa_future") {
		return true
	} else if (alEqual(hn, "__xa_b_xa-try") &&
		pairp(arg_vals) &&
		(alTail(arg_vals) == nil) &&
		alTruthy(xaGtypBuiltinHeadP(hn, env, state)) &&
		alTruthy(xaGtypFnArityPosP(alHead(arg_vals), dyn))) {
		return true
	} else {
		return nil
	}
}

// Types a privileged `__xa_*` system call: `par-vec` threads worker purity and tuple shape, `par-run` carries the
// thunk's return, `par-ref` indexes a tuple literal, `__xa_future` wraps a pure lambda's return, and `__xa_b_xa-try`
// without a 0-arg thunk raises.
// local
func xaGtypApplyCallValSys(hn any, args_orig any, arg_vals any, state any, dyn any) any {
	if alEqual(hn, "__xa_par_vec") {
		_wp := xaGtypChkWorkersPure("par-let", arg_vals, state, dyn)
		return alCons(xaGtypParVecSlots(arg_vals, alHead(dyn), nil), dyn)
	} else if alEqual(hn, "__xa_par_run") {
		return alCons(func() any { if pairp(arg_vals) { return xaGtypDeref(alHead(arg_vals), alHead(dyn)) }; return "vec" }(), dyn)
	} else if alEqual(hn, "__xa_par_ref") {
		if (alEqual(xaListLen(arg_vals), 2) && numberp(nth(1, args_orig)) && (!(f64p(nth(1, args_orig))))) {
			pv := xaGtypDeref(nth(0, arg_vals), alHead(dyn))
			idx := nth(1, args_orig)
			if (pairp(pv) &&
				alEqual(alHead(pv), "g") &&
				alEqual(nth(1, pv), "tuple") &&
				(idx >= 0) &&
				(idx < xaListLen(nth(2, pv)))) {
				return alCons(xaGtypResolveEval(nth(idx, nth(2, pv)), alHead(dyn), nil), dyn)
			} else {
				return alCons(nil, dyn)
			}
		} else {
			return alCons(nil, dyn)
		}
	} else if alEqual(hn, "__xa_future") {
		t0 := func() any { if pairp(arg_vals) { return xaGtypDeref(alHead(arg_vals), alHead(dyn)) }; return nil }()
		_wp := xaGtypChkWorkerPure("future", t0, state, dyn)
		if (pairp(t0) && alEqual(alHead(t0), "fn")) {
			return alCons([]any{"g", "future", []any{xaGtypPrimaryType(nth(2, t0), alHead(dyn))}}, dyn)
		} else {
			return alCons("future", dyn)
		}
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": xa-try expects a 0-argument thunk, got ", alCat(alStr(xaListLen(nth(1, xaGtypDeref(alHead(arg_vals), alHead(dyn))))), "-arg function")))))
	}
}

// `apply-call-val` user/generic/mono function arm: splits into three sub-cases by whether `midx` holds a mono entry,
// `ghit` is absent (plain concrete signature), or the generic raw-signature path with fresh tmap, lit args, and effect
// polymorphism.
// local
func xaGtypApcvUser(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any, ghit any, curfn any, ft2 any, st0 any, isinf any) any {
	grhit := xaSbGetVal(hn, alVecRef(state, 5))
	_ph := xaGtypChkPureHoArgs(hn, arg_vals, state, dyn)
	midx := alVecRef(state, 11)
	mono := func() any { if (alTruthy(ghit) && alTruthy(midx)) { return alGet(midx, hn) }; return nil }()
	if (!(mono == nil)) {
		return xaGtypApcvMono(
			hn,
			args_orig,
			arg_vals,
			env,
			state,
			dyn,
			argc,
			grhit,
			curfn,
			ft2,
			st0,
			isinf,
			mono,
		)
	} else if (ghit == nil) {
		return xaGtypApcvPlain(hn, args_orig, arg_vals, env, state, dyn, argc, grhit, curfn, ft2, st0, isinf)
	} else {
		return xaGtypApcvGen(
			hn,
			args_orig,
			arg_vals,
			env,
			state,
			dyn,
			argc,
			ghit,
			grhit,
			curfn,
			ft2,
			st0,
			isinf,
			alVecRef(state, 5),
		)
	}
}

// `apcv-user` sub-case: a monomorphized generic entry `(mono ...)` was precomputed for `(hn, argc)`; checks arg
// counts/types/strictness and, when the mono carries an exact return, returns it, else falls through to the generic or
// concrete signature's result.
// local
func xaGtypApcvMono(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any, grhit any, curfn any, ft2 any, st0 any, isinf any, mono any) any {
	if (!(argc == alAt(mono, 0))) {
		return alCons(nil, dyn)
	} else {
		iptypes := alAt(mono, 1)
		dyn2 := func() any {
			if alTruthy(alAt(mono, 5)) {
				dyn2a := xaGtypChkAnyArgs(hn, arg_vals, state, dyn)
				_sl := func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a) }; return true }()
				return dyn2a
			} else {
				hasc := alAt(mono, 4)
				la := func() any { if alTruthy(hasc) { return xaGtypLitArgs(args_orig, arg_vals, iptypes, env, state, dyn, nil) }; return alCons(arg_vals, dyn) }()
				dyn2a := xaGtypChkArgPairs(hn, alHead(la), iptypes, state, alTail(la))
				_pe := xaGtypStrictPidChkErasure(hn, alHead(la), iptypes, state, dyn2a)
				_sl := func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a) }; return true }()
				if alTruthy(hasc) {
					return xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, iptypes, env, state, dyn2a)
				} else {
					return dyn2a
				}
			}
		}()
		if alTruthy(alAt(mono, 2)) {
			return alCons(alAt(mono, 3), dyn2)
		} else if alTruthy(xaGtypWidenedP(grhit)) {
			return alCons(nil, dyn2)
		} else if (!(grhit == nil)) {
			ufr := xaGtypFreshUvsEval(grhit, nil, nil, nil, alTail(dyn2))
			dyn3 := alCons(alHead(dyn2), nth(2, ufr))
			r0 := xaGtypResolveEval(nth(0, ufr), alHead(dyn3), nil)
			return alCons(xaGtypEraseCallUvs(r0, []any{nth(0, ufr)}), dyn3)
		} else if (alTruthy(isinf) && alEqual(hn, curfn)) {
			return alCons("__err__", dyn2)
		} else {
			fhit := xaSbGetVal(hn, ft2)
			rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
			iret := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
			return alCons(xaGtypResolveEval(iret, alHead(dyn2), nil), dyn2)
		}
	}
}

// `apcv-user` sub-case: no raw-signature for `hn` (`ghit` absent); uses the pre-indexed `fnent` or the `ft2`
// concrete signature, checks args against `ptypes`, and threads the inferred return (or the generic `grhit` fresh
// uvar) back.
// local
func xaGtypApcvPlain(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any, grhit any, curfn any, ft2 any, st0 any, isinf any) any {
	fnidx := alVecRef(state, 12)
	fnent := func() any { if (fnidx == nil) { return nil }; return alGet(fnidx, hn) }()
	fhit := func() any { if (!(fnent == nil)) { return nil }; return xaSbGetVal(hn, ft2) }()
	ptypes := func() any {
		if (!(fnent == nil)) {
			return alAt(fnent, 1)
		} else if (fhit == nil) {
			return nil
		} else {
			return xaGtypNormList(alHead(fhit), nil)
		}
	}()
	hasf := ((!(fnent == nil)) || (!(fhit == nil)))
	par := func() any { if (!(fnent == nil)) { return alAt(fnent, 0) }; return xaListLen(ptypes) }()
	_sl := func() any { if alTruthy(alVecRef(state, 10)) { return xaGtypChkStrictLamArgs(args_orig, ptypes, state, dyn) }; return true }()
	_nt := xaNtGchkCall(hn, argc, arg_vals, state, dyn)
	dyn1 := func() any {
		if alTruthy(xaGtypGenPredCallP(hn, argc, state)) {
			return dyn
		} else if (alTruthy(hasf) && (argc == par) && ((fnent == nil) || (alAt(fnent, 4) == nil))) {
			la := func() any { if ((fnent == nil) || alTruthy(alAt(fnent, 3))) { return xaGtypLitArgs(args_orig, arg_vals, ptypes, env, state, dyn, nil) }; return alCons(arg_vals, dyn) }()
			dn := xaGtypChkArgPairs(hn, alHead(la), ptypes, state, alTail(la))
			_pe := xaGtypStrictPidChkErasure(hn, alHead(la), ptypes, state, dn)
			return dn
		} else if ((hasf == nil) || (argc == par)) {
			return xaGtypChkAnyArgs(hn, arg_vals, state, dyn)
		} else {
			return dyn
		}
	}()
	if alTruthy(xaGtypWidenedP(grhit)) {
		return alCons(nil, dyn1)
	} else if (!(grhit == nil)) {
		fr := xaGtypFreshUvsEval(grhit, nil, nil, nil, alTail(dyn1))
		rt := xaGtypResolveEval(nth(0, fr), alHead(dyn1), nil)
		return alCons(rt, alCons(alHead(dyn1), nth(2, fr)))
	} else if (alTruthy(isinf) && alEqual(hn, curfn)) {
		return alCons("__err__", dyn1)
	} else if (!(fnent == nil)) {
		return alCons(alAt(fnent, 2), dyn1)
	} else {
		rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
		rt := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
		return alCons(rt, dyn1)
	}
}

// `apcv-user` sub-case: full generic raw-signature path. Builds a fresh tmap, maps raw params and return through it,
// threads effect-polymorphic `fneff` substitution, tries a union-fanout when `argc` is 1, and otherwise checks args
// before computing the return value.
// local
func xaGtypApcvGen(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any, ghit any, grhit any, curfn any, ft2 any, st0 any, isinf any, grtbl any) any {
	rawps := alHead(ghit)
	rawret := alTail(ghit)
	if (!(alEqual(argc, xaListLen(rawps)))) {
		return alCons(nil, dyn)
	} else {
		fhit := xaSbGetVal(hn, ft2)
		fntps := xaSbGetVal(alCat(" ?gfntp:", hn), st0)
		fneff := xaSbGetVal(alCat(" ?gfneff:", hn), st0)
		fr0 := xaGtypFreshFromList(fntps, nil, alTail(dyn))
		alltp := xaSbGetVal(" ?all_tparams", st0)
		fr := xaGtypFreshTmapLoop([]any{rawps, rawret}, alltp, alHead(fr0), alTail(fr0), st0)
		tmap1 := alHead(fr)
		dyn1 := alCons(alHead(dyn), alTail(fr))
		iptypes0 := xaGtypRawList(rawps, tmap1, st0, nil)
		iptypes := func() any { if (fneff == nil) { return iptypes0 }; return xaGtypInstEffPtypes(iptypes0, fneff, nil) }()
		la := xaGtypLitArgs(args_orig, arg_vals, iptypes, env, state, dyn1, nil)
		d0 := func() any { if alEqual(argc, 1) { return xaGtypDeref(alHead(alHead(la)), alHead(alTail(la))) }; return nil }()
		ucheck := func() any {
			if (alEqual(argc, 1) &&
				alTruthy(xaGtypOrP(d0)) &&
				pairp(nth(1, d0)) &&
				pairp(alTail(nth(1, d0))) &&
				(xaListLen(nth(1, d0)) <= xaGtypOrLim()) &&
				(alHead(xaGtypArgPairsFit(alHead(la), iptypes, alTail(la), 0)) >= 0)) {
				return xaGtypGenUnionTry(
					nth(1, d0),
					[]any{hn, rawps, rawret, fhit, fntps, fneff, alltp, grhit, isinf, curfn, ft2, st0, grtbl},
					state,
					dyn,
				)
			} else {
				return nil
			}
		}()
		if (!(ucheck == nil)) {
			return ucheck
		} else {
			return xaGtypApcvGenCheck(
				hn,
				args_orig,
				arg_vals,
				env,
				state,
				dyn,
				argc,
				rawps,
				rawret,
				fhit,
				fneff,
				tmap1,
				iptypes0,
				iptypes,
				la,
				grhit,
				curfn,
				ft2,
				st0,
				isinf,
				grtbl,
			)
		}
	}
}

// Finalizes `apcv-gen`: checks args, applies strict-lam/arg refinements, substitutes `fneff` into the return type and
// through the capability check, and returns either the raw-return projection, a fresh-uvar generic return, or the
// concrete fn-type return.
// local
func xaGtypApcvGenCheck(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any, rawps any, rawret any, fhit any, fneff any, tmap1 any, iptypes0 any, iptypes any, la any, grhit any, curfn any, ft2 any, st0 any, isinf any, grtbl any) any {
	dyn2a := xaVluChkArgPairsTmap(hn, alHead(la), iptypes, tmap1, state, alTail(la))
	_pe := xaGtypStrictPidChkErasure(hn, alHead(la), iptypes, state, dyn2a)
	_sl := xaGtypChkStrictLamArgs(args_orig, iptypes, state, dyn2a)
	dyn2b := xaGtypRefineLambdaArgs(hn, args_orig, arg_vals, iptypes, env, state, dyn2a)
	dyn2 := xaGtypEffTpNoteRef(hn, xaGtypTmapNames(tmap1), tmap1, state, dyn2b)
	emap := func() any {
		if (fneff == nil) {
			return nil
		} else {
			return xaGtypBindRetOnly(
				hn,
				rawps,
				fneff,
				st0,
				xaGtypBindEffWork(
					xaGtypPushEffPairs(iptypes0, arg_vals, nil, nil),
					fneff,
					alHead(dyn2),
					nil,
					nil,
				),
			)
		}
	}()
	_effok := func() any {
		if (fneff == nil) {
			return true
		} else {
			return xaGtypChkCallEffAllowed(
				hn,
				xaGtypEffSubstOne(xaGtypFnCapEff(hn, st0), fneff, emap, alSym("subst"), nil),
				state,
			)
		}
	}()
	if (!(rawret == nil)) {
		rtmap := xaGtypCallRetTmap(hn, tmap1, iptypes, arg_vals, alHead(dyn2), grtbl)
		iret0 := xaGtypRawEval(rawret, rtmap, st0, nil)
		iret := func() any { if (fneff == nil) { return iret0 }; return xaGtypRwEffEval(iret0, fneff, emap, alSym("substt"), nil) }()
		r0 := xaGtypResolveEval(iret, alHead(dyn2), nil)
		return alCons(xaGtypEraseCallUvs(r0, alCons(iret, iptypes)), dyn2)
	} else if alTruthy(xaGtypWidenedP(grhit)) {
		return alCons(nil, dyn2)
	} else if (!(grhit == nil)) {
		rtmap := xaGtypCallRetTmap(hn, tmap1, iptypes, arg_vals, alHead(dyn2), grtbl)
		ufr := xaGtypFreshUvsEval(grhit, rtmap, nil, nil, alTail(dyn2))
		dyn3 := alCons(alHead(dyn2), nth(2, ufr))
		iret := func() any { if (fneff == nil) { return nth(0, ufr) }; return xaGtypRwEffEval(nth(0, ufr), fneff, emap, alSym("substt"), nil) }()
		r0 := xaGtypResolveEval(iret, alHead(dyn3), nil)
		return alCons(xaGtypEraseCallUvs(r0, []any{iret}), dyn3)
	} else if (alTruthy(isinf) && alEqual(hn, curfn)) {
		return alCons("__err__", dyn2)
	} else {
		rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
		iret := func() any { if alTruthy(xaTypStypesGenericP(rbase, st0)) { return nil }; return rbase }()
		return alCons(xaGtypResolveEval(iret, alHead(dyn2), nil), dyn2)
	}
}

// `apply-call-val` builtin arm: fast monomorphic bi-switch on `(at hn 0)`, then slow-path for `error`, `vec`, `at`,
// `put`, `vec-make`, packed vectors, higher-order (`map`/`filter`/...), and `eval-bi-poly`-dispatched ops.
// local
func xaGtypApcvBi(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any) any {
	hn_2 := xaBiName(hn)
	_dop := xaTrdynBiOpaque(hn_2, arg_vals, state, dyn)
	_nte := xaNtGchkCall(hn_2, argc, arg_vals, state, dyn)
	fastBi := func() any { if alTruthy(xaNtCastHeadP(hn_2)) { return alSym("slow") }; return xaGtypApcvFastBi(hn_2, argc, arg_vals, state) }()
	if alTruthy(xaNtCastHeadP(hn_2)) {
		return alCons(xaNtGcastTerm(args_orig, state), dyn)
	} else if (!(alEq(fastBi, alSym("slow")))) {
		return alCons(fastBi, dyn)
	} else if (alEqual(hn_2, "error") || alEqual(hn_2, "__xa_contract_fail")) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		return alCons("__err__", dyn)
	} else if alEqual(hn_2, "not") {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		return alCons("bool", dyn)
	} else if (alEqual(hn_2, "vec") ||
		alEqual(hn_2, "__xa_raw_f64_struct") ||
		alEqual(hn_2, "__xa_raw_i64_struct")) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		return xaGtypEvalVec(hn_2, args_orig, arg_vals, state, dyn)
	} else if alEqual(hn_2, "__xa_raw_f64_ref") {
		return alCons("f64", dyn)
	} else if alEqual(hn_2, "__xa_raw_i64_ref") {
		return alCons("i64", dyn)
	} else if (alEqual(hn_2, "__xa_plain_vec_p") ||
		alEqual(hn_2, "__xa_raw_f64_struct_p") ||
		alEqual(hn_2, "__xa_raw_i64_struct_p")) {
		return alCons("bool", dyn)
	} else if ((alEqual(hn_2, "vec-ref") || alEqual(hn_2, "at")) && alEqual(argc, 2)) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		dyn1 := func() any { if alEqual(hn_2, "at") { return xaGtypChkBiArgs(hn_2, argc, arg_vals, 0, state, dyn) }; return dyn }()
		return xaGtypEvalVecref(hn_2, args_orig, arg_vals, env, state, dyn1)
	} else if ((alEqual(hn_2, "vec-set") || alEqual(hn_2, "put")) && alEqual(argc, 3)) {
		_sl := xaGtypChkStrictLamArgs(
			args_orig,
			xaGtypVecsetStrictExps(args_orig, arg_vals, alHead(dyn)),
			state,
			dyn,
		)
		return xaGtypUpdKeepNeg(
			hn_2,
			alTail(arg_vals),
			xaGtypEvalVecset(hn_2, args_orig, arg_vals, state, dyn),
			state,
		)
	} else if (alEqual(hn_2, "vec-make") && alEqual(argc, 2)) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		return xaGtypEvalVecMake(args_orig, arg_vals, env, state, dyn)
	} else if alTruthy(xaVluBiP(hn_2, argc)) {
		_sl := func() any { if alEqual(hn_2, "vec-push") { return true }; return xaGtypChkStrictLamArgs(args_orig, nil, state, dyn) }()
		return xaVluEvalBi(hn_2, argc, args_orig, arg_vals, env, state, dyn)
	} else if alTruthy(xaGtypPackedBiP(hn_2, argc)) {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		pres := xaGtypEvalPackedVecn(hn_2, argc, args_orig, arg_vals, env, state, dyn)
		if (!(pres == nil)) {
			return pres
		} else {
			dyn1 := xaGtypChkBiArgs(hn_2, argc, arg_vals, 0, state, dyn)
			return alCons(xaGtypNormBase(xaTypBuiltinRet(hn_2, argc)), dyn1)
		}
	} else {
		return xaGtypApcvBiSlow(hn_2, args_orig, arg_vals, env, state, dyn, argc)
	}
}

// Fast monomorphic typing lookup for a handful of builtins keyed by `(at hn 0)`; returns the result base type or
// `'slow` to fall through.
// local
func xaGtypApcvFastBi(hn any, argc any, arg_vals any, state any) any {
	if ((alVecRef(state, 10) == nil) && (alLen(hn) > 0)) {
		__xar_case_k := alAt(hn, 0)
		switch __xar_case_k {
		case 98:
			if (alEqual(argc, 2) && alEqual(hn, "byte")) {
				t0 := nth(0, arg_vals)
				t1 := nth(1, arg_vals)
				if (((t0 == nil) || alEqual(t0, "str")) && ((t1 == nil) || alEqual(t1, "i64"))) {
					return "i64"
				} else {
					return alSym("slow")
				}
			} else {
				return alSym("slow")
			}
		case 99:
			if (alEqual(argc, 2) && alEqual(hn, "cat")) {
				t0 := nth(0, arg_vals)
				t1 := nth(1, arg_vals)
				if (((t0 == nil) || alEqual(t0, "str")) && ((t1 == nil) || alEqual(t1, "str"))) {
					return "str"
				} else {
					return alSym("slow")
				}
			} else {
				return alSym("slow")
			}
		case 101:
			if (alEqual(argc, 2) && (alEqual(hn, "eq") || alEqual(hn, "equal"))) {
				return xaTrdynEqChk(arg_vals, state, "bool")
			} else {
				return alSym("slow")
			}
		case 102:
			if (alEqual(argc, 1) && alEqual(hn, "f64p")) {
				return "bool"
			} else if (alEqual(argc, 2) && (alLen(hn) >= 3) && (alAt(hn, 1) == 120)) {
				t0 := nth(0, arg_vals)
				t1 := nth(1, arg_vals)
				if (((t0 == nil) || alEqual(t0, "i64")) && ((t1 == nil) || alEqual(t1, "i64"))) {
					if alTruthy(xaStrIn(
						hn,
						"fx+",
						"fx-",
						"fx*",
						"fx/",
						"fxmod",
						"fxand",
						"fxor",
						"fxxor",
						"fxshl",
						"fxshr",
						"fxmulhi",
					)) {
						return "i64"
					} else if alTruthy(xaStrIn(hn, "fx=", "fx<", "fx>", "fx<=", "fx>=")) {
						return "bool"
					} else {
						return alSym("slow")
					}
				} else {
					return alSym("slow")
				}
			} else {
				return alSym("slow")
			}
		case 109:
			if (alEqual(argc, 1) && alEqual(hn, "mapp")) {
				return "bool"
			} else {
				return alSym("slow")
			}
		case 110:
			if (alEqual(argc, 1) && (alEqual(hn, "null") || alEqual(hn, "not") || alEqual(hn, "numberp"))) {
				return "bool"
			} else {
				return alSym("slow")
			}
		case 112:
			if (alEqual(argc, 1) && alEqual(hn, "pairp")) {
				return "bool"
			} else {
				return alSym("slow")
			}
		case 115:
			if (alEqual(argc, 1) && alEqual(hn, "str")) {
				return "str"
			} else if (alEqual(argc, 1) && (alEqual(hn, "symbolp") || alEqual(hn, "stringp"))) {
				return "bool"
			} else {
				return alSym("slow")
			}
		case 118:
			if (alEqual(argc, 1) && alEqual(hn, "vecp")) {
				return "bool"
			} else {
				return alSym("slow")
			}
		default:
			return alSym("slow")
		}
	} else {
		return alSym("slow")
	}
}

// `apcv-bi` slow-path fallback: higher-order builtin override, then `eval-bi-poly`-handled polymorphic ops, and
// finally the generic numeric/comparison/`int` bi result or the declared builtin return.
// local
func xaGtypApcvBiSlow(hn any, args_orig any, arg_vals any, env any, state any, dyn any, argc any) any {
	hores := xaGtypEvalHoBi(hn, argc, args_orig, arg_vals, env, state, dyn)
	if (!(hores == nil)) {
		return hores
	} else {
		_sl := xaGtypChkStrictLamArgs(args_orig, nil, state, dyn)
		pres := xaGtypEvalBiPoly(hn, argc, args_orig, arg_vals, state, dyn)
		if (!(pres == nil)) {
			return pres
		} else {
			dyn1 := xaGtypChkBiArgs(hn, argc, arg_vals, 0, state, dyn)
			if (alEqual(hn, "int") && alEqual(argc, 1)) {
				t0 := xaGtypDeref(alHead(arg_vals), alHead(dyn1))
				return alCons(func() any {
					if (alEqual(t0, "f64") || alEqual(t0, "i64")) {
						return "i64"
					} else if (alEqual(t0, "int") || alEqual(t0, "num")) {
						return "int"
					} else {
						return nil
					}
				}(), dyn1)
			} else if alTruthy(xaStrIn(hn, "+", "-", "*", "/")) {
				dyn2 := xaGtypChkNumOps(hn, arg_vals, state, dyn1)
				return alCons(func() any { if (argc > 0) { return xaGtypNumResType(arg_vals, alHead(dyn2), "i64") }; return "i64" }(), dyn2)
			} else if (alEqual(hn, "mod") && alEqual(argc, 2)) {
				return alCons(xaGtypNumResType(alTail(arg_vals), alHead(dyn1), "i64"), dyn1)
			} else if alTruthy(xaStrIn(hn, "<", "<=", ">", ">=", "=")) {
				dyn2 := xaGtypChkNumOps(hn, arg_vals, state, dyn1)
				return alCons("bool", dyn2)
			} else if alTruthy(xaStrIn(hn, "assoc", "member")) {
				return xaGtypUpdKeepNeg(hn, arg_vals, alCons(xaGtypNormBase(xaTypBuiltinRet(hn, argc)), dyn1), state)
			} else {
				return alCons(xaGtypBiRetType(hn, argc), dyn1)
			}
		}
	}
}

// Builds `(arm-progn . refined-arm-env)` work items for every `case` clause using `xa-gtyp-case-arm-env`.
func xaGtypPushCaseItems(scrut any, cls any, env any, state any, dyn any, acc any) any {
	if (cls == nil) {
		return reverse(acc)
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return xaGtypPushCaseItems(scrut, alTail(cls), env, state, dyn, acc)
		} else {
			aenv := xaGtypCaseArmEnv(scrut, cl, env, state, dyn)
			return xaGtypPushCaseItems(
				scrut,
				alTail(cls),
				env,
				state,
				dyn,
				alCons(alCons(xaMacMkProgn(alTail(cl)), aenv), acc),
			)
		}
	}
}

// Checks whether a `case` form has an `else`/`t` default arm (required to avoid widening its join type to `nil`).
func xaGtypCaseHasDefP(cls any, hasdef any) any {
	if (cls == nil) {
		return hasdef
	} else {
		cl := alHead(cls)
		if ((pairp(cl) == nil) || (pairp(alTail(cl)) == nil)) {
			return nil
		} else {
			return xaGtypCaseHasDefP(alTail(cls), alOr(hasdef, func() any { return xaCaseIsDefHeadP(alHead(cl)) }))
		}
	}
}

// Expected argument type for `mut-bytes-*` builtins at `(argc, idx)`, or `0` (any).
func xaTypMutBytesArgType(hn any, argc any, idx any) any {
	if (!(alTruthy(stringEqAt(hn, 0, "mut-bytes-")))) {
		return 0
	} else if (alEqual(argc, 1) && alEqual(hn, "mut-bytes-len")) {
		return "mut-bytes"
	} else if (alEqual(argc, 2) &&
		alTruthy(xaStrIn(hn, "mut-bytes-u8-at", "mut-bytes-u16-at", "mut-bytes-u32-at", "mut-bytes-i64-at"))) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else {
			return 1
		}
	} else if (alEqual(argc, 3) &&
		alTruthy(xaStrIn(hn, "mut-bytes-set-u8!", "mut-bytes-set-u16!", "mut-bytes-set-u32!"))) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else {
			return 1
		}
	} else if (alEqual(argc, 3) && alEqual(hn, "mut-bytes-set-i64!")) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else if alEqual(idx, 1) {
			return 1
		} else {
			return "int"
		}
	} else if (alEqual(argc, 4) && alEqual(hn, "mut-bytes-fill!")) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else {
			return 1
		}
	} else if (alEqual(argc, 5) && alEqual(hn, "mut-bytes-copy-from!")) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else if alEqual(idx, 2) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 6) && alEqual(hn, "mut-bytes-swizzle4!")) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else if alEqual(idx, 2) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 9) &&
		alTruthy(xaStrIn(hn, "mut-bytes-color-conv!", "mut-bytes-png-unfilter-row!"))) {
		if alEqual(idx, 2) {
			return "mut-bytes"
		} else if (alEqual(idx, 4) || alEqual(idx, 6)) {
			return 0
		} else {
			return 1
		}
	} else if (alEqual(argc, 9) && alEqual(hn, "mut-bytes-yuv420-to-rgba!")) {
		if alEqual(idx, 0) {
			return "mut-bytes"
		} else if (alEqual(idx, 2) || alEqual(idx, 3) || alEqual(idx, 4)) {
			return 0
		} else {
			return 1
		}
	} else {
		return 0
	}
}

// Tests whether a resolved generic type never holds `nil` at runtime: scalar, string, symbol, slice, pid, packed
// vector, struct/ADT, function and non-`list` container types; `any`, `bool`, `list`, `(? T)` and variables may.
func xaGtypNeverNilP(tp any) any {
	if stringp(tp) {
		return alOr(
			xaTypIsStructP(tp),
			func() any {
				return alOr(
					xaSymLitP(tp),
					func() any {
						return xaStrIn(
							tp,
							"i64",
							"f64",
							"str",
							"sym",
							"slice",
							"strbuf",
							"ext-bytes",
							"mut-bytes",
							"pid",
							"vec",
							"pvec",
							"map",
							"pair",
							"fn",
							"future",
							"i64-vec",
							"f64-vec",
							"f32-vec",
							"i32-vec",
							"u8-vec",
						)
					},
				)
			},
		)
	} else if (pairp(tp) == nil) {
		return nil
	} else if alEqual(alHead(tp), "fn") {
		return true
	} else if (alEqual(alHead(tp), "g") || alEqual(alHead(tp), "m")) {
		return (stringp(nth(1, tp)) && (!(alEqual(nth(1, tp), "list"))))
	} else if alEqual(alHead(tp), "h") {
		return alEqual(nth(1, tp), "vec")
	} else if alEqual(alHead(tp), "vn") {
		return true
	} else if alEqual(alHead(tp), "or") {
		return xaGtypNeverNilAllP(nth(1, tp))
	} else {
		return nil
	}
}

// Tests whether every member of a closed union never holds `nil` at runtime.
func xaGtypNeverNilAllP(ms any) any {
	if (ms == nil) {
		return true
	} else if alTruthy(xaGtypNeverNilP(alHead(ms))) {
		return xaGtypNeverNilAllP(alTail(ms))
	} else {
		return nil
	}
}

// Recognizes a `cond` test naming an unmutated local whose flow-refined generic type never holds `nil`, so the clause
// always runs (a nullable, `bool` or untyped local keeps the fallthrough).
func xaGtypCondLocalNeverNilP(test any, env any, state any, subst any) any {
	if ((test == nil) || (symbolp(test) == nil)) {
		return nil
	} else {
		nm := alStr(test)
		hit := xaAvlGet(nm, alHead(env))
		return alAnd(
			(!(hit == nil)),
			func() any {
				return alAnd(
					(xaSbHasP(nm, alVecRef(state, 4)) == nil),
					func() any {
						return xaGtypNeverNilP(xaGtypDeref(alTail(hit), subst))
					},
				)
			},
		)
	}
}

// Pushes the paired structural children of `a` and `b` so `xa-gtyp-ja-wash-loop` detects any join-synthesized `"ja"`
// paired against a negative-obligation member at top level or inside a compound type (including het-vec vs tuple).
// local
func xaGtypJaWashPush(a any, b any, rem any, subst any) any {
	if (pairp(a) && alEqual(alHead(a), "?") && pairp(b) && alEqual(alHead(b), "?")) {
		return alCons(alCons(nth(1, a), nth(1, b)), rem)
	} else if (pairp(a) && alEqual(alHead(a), "?")) {
		return alCons(alCons(nth(1, a), b), rem)
	} else if (pairp(b) && alEqual(alHead(b), "?")) {
		return alCons(alCons(a, nth(1, b)), rem)
	} else if (pairp(a) && alEqual(alHead(a), "u")) {
		return alCons(alCons(nth(1, a), b), alCons(alCons(nth(2, a), b), rem))
	} else if (pairp(b) && alEqual(alHead(b), "u")) {
		return alCons(alCons(a, nth(1, b)), alCons(alCons(a, nth(2, b)), rem))
	} else if ((pairp(a) == nil) || (pairp(b) == nil)) {
		return rem
	} else if (alTruthy(xaGtrecTermP(a)) && alTruthy(xaGtrecTermP(b))) {
		return xaGtrecClaimPairs(a, b, rem)
	} else if (alEqual(alHead(a), "values") &&
		alEqual(alHead(b), "values") &&
		alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b)))) {
		return xaGtypPushPairs(nth(1, a), nth(1, b), rem)
	} else if ((alEqual(alHead(a), "g") || alEqual(alHead(a), "m")) &&
		(alEqual(alHead(b), "g") || alEqual(alHead(b), "m")) &&
		alEqual(nth(1, a), nth(1, b)) &&
		alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(2, a), nth(2, b), rem)
	} else if (alEqual(alHead(a), "g") &&
		alEqual(alHead(b), "g") &&
		alEqual(nth(1, a), "list") &&
		alEqual(xaListLen(nth(2, a)), 1) &&
		alEqual(nth(1, b), "pair") &&
		alEqual(xaListLen(nth(2, b)), 2)) {
		r1 := alCons(alCons(alHead(nth(2, a)), alHead(nth(2, b))), rem)
		if alEqual(xaGtypDeref(nth(1, nth(2, b)), subst), "nil") {
			return r1
		} else {
			return alCons(alCons(a, nth(1, nth(2, b))), r1)
		}
	} else if (alEqual(alHead(a), "g") &&
		alEqual(alHead(b), "g") &&
		alEqual(nth(1, a), "pair") &&
		alEqual(xaListLen(nth(2, a)), 2) &&
		alEqual(nth(1, b), "list") &&
		alEqual(xaListLen(nth(2, b)), 1)) {
		r1 := alCons(alCons(alHead(nth(2, a)), alHead(nth(2, b))), rem)
		if alEqual(xaGtypDeref(nth(1, nth(2, a)), subst), "nil") {
			return r1
		} else {
			return alCons(alCons(nth(1, nth(2, a)), b), r1)
		}
	} else if (alEqual(alHead(a), "fn") &&
		alEqual(alHead(b), "fn") &&
		alEqual(xaListLen(nth(1, a)), xaListLen(nth(1, b)))) {
		return alCons(alCons(nth(2, a), nth(2, b)), rem)
	} else if (alTruthy(xaGtypHetVecSlotsP(a)) &&
		alTruthy(xaGtypHetVecSlotsP(b)) &&
		alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(2, a), nth(2, b), rem)
	} else if (alTruthy(xaGtypHetVecSlotsP(a)) &&
		alEqual(alHead(b), "g") &&
		alEqual(nth(1, b), "tuple") &&
		alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(2, a), nth(2, b), rem)
	} else if (alTruthy(xaGtypHetVecSlotsP(b)) &&
		alEqual(alHead(a), "g") &&
		alEqual(nth(1, a), "tuple") &&
		alEqual(xaListLen(nth(2, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(2, a), nth(2, b), rem)
	} else if (alEqual(alHead(a), "g") &&
		alEqual(nth(1, a), "vec") &&
		pairp(xaNthSafe(3, a)) &&
		alEqual(alHead(b), "g") &&
		alEqual(nth(1, b), "tuple") &&
		alEqual(xaListLen(nth(3, a)), xaListLen(nth(2, b)))) {
		return xaGtypPushPairs(nth(3, a), nth(2, b), rem)
	} else if (alEqual(alHead(b), "g") &&
		alEqual(nth(1, b), "vec") &&
		pairp(xaNthSafe(3, b)) &&
		alEqual(alHead(a), "g") &&
		alEqual(nth(1, a), "tuple") &&
		alEqual(xaListLen(nth(3, b)), xaListLen(nth(2, a)))) {
		return xaGtypPushPairs(nth(2, a), nth(3, b), rem)
	} else {
		return rem
	}
}

// Worklist worker of `xa-gtyp-ja-wash-p`: true when some paired slot puts a non-explicit `any` (`nil` or `("ja" ...)`)
// against a type owing a negative effect obligation, so unification must not silently wash that slot; fails closed on overflow.
// local
func xaGtypJaWashLoop(stk any, subst any, n any) any {
	if (stk == nil) {
		return nil
	} else {
		pr := alHead(stk)
		a := xaGtypDerefRaw(alHead(pr), subst)
		b := xaGtypDerefRaw(alTail(pr), subst)
		rem := alTail(stk)
		if (n > (4 * xaGtypSizeLim())) {
			return true
		} else if (alTruthy(xaGtypEaP(a)) ||
			alTruthy(xaGtypEaP(b)) ||
			alEqual(a, "__err__") ||
			alEqual(b, "__err__")) {
			return xaGtypJaWashLoop(rem, subst, (n + 1))
		} else if ((pairp(a) && alEqual(alHead(a), "eff")) || (pairp(b) && alEqual(alHead(b), "eff"))) {
			return xaGtypJaWashLoop(rem, subst, (n + 1))
		} else if (((a == nil) || alTruthy(xaGtypJaP(a))) && alTruthy(xaGtypEffClaimNegP(b, subst))) {
			return true
		} else if (((b == nil) || alTruthy(xaGtypJaP(b))) && alTruthy(xaGtypEffClaimNegP(a, subst))) {
			return true
		} else if ((a == nil) || (b == nil) || alTruthy(xaGtypJaP(a)) || alTruthy(xaGtypJaP(b))) {
			return xaGtypJaWashLoop(rem, subst, (n + 1))
		} else {
			return xaGtypJaWashLoop(xaGtypJaWashPush(a, b, rem, subst), subst, (n + 1))
		}
	}
}

// True when unifying `t1` and `t2` would silently wash a non-explicit `any` (`nil` or `("ja" ...)`) slot into a
// negative-obligation member at top level or inside a compound type.
func xaGtypJaWashP(t1 any, t2 any, subst any) any {
	return alAnd(
		alOr(
			pairp(t1),
			func() any {
				return alOr(
					pairp(t2),
					func() any {
						return alOr(
							alAnd(stringp(t1), func() any { return xaTypIsStructP(t1) }),
							func() any {
								return alAnd(stringp(t2), func() any { return xaTypIsStructP(t2) })
							},
						)
					},
				)
			},
		),
		func() any {
			return xaGtypJaWashLoop([]any{alCons(t1, t2)}, subst, 0)
		},
	)
}

// Finalizes a non-exhaustive `cond`/`case` join `acc`: keeps `(? acc)` when `acc` owes a negative effect obligation so
// the implicit `nil` fallthrough never widens the obligation away, preserves explicit `("ea")` and join-synthesized
// provenance `("ja" ...)` for concrete or `"ja"` accumulators, and keeps inferred `nil` for `nil`/`"__err__"`.
func xaGtypJoinNonexh(acc any, subst any) any {
	d := xaGtypDerefRaw(acc, subst)
	if alTruthy(xaGtypEaP(d)) {
		return []any{"ea"}
	} else if ((d == nil) || alEqual(d, "__err__")) {
		return nil
	} else if alTruthy(xaGtypEffClaimNegP(d, subst)) {
		return xaGtypJoinNilWith(d, true)
	} else {
		return xaGtypMkJa([]any{d, "nil"})
	}
}

// Evaluates each reachable `cond` test before refining the environments for its body and fallthrough; `exh` records
// that a never-`nil` local test already closed the fallthrough, and `tacc` holds pre-joined test-only clause types.
func xaGtypEvalCond(cls any, env any, arms any, tacc any, kstk any, state any, dyn any, exh any) any {
	if (cls == nil) {
		return xaGtypJoinCondArms(arms, tacc, exh, env, kstk, state, dyn)
	} else if pairp(alHead(cls)) {
		return xaGtypEval(
			alHead(alHead(cls)),
			env,
			alCons([]any{7, cls, env, arms, exh, tacc}, kstk),
			state,
			dyn,
		)
	} else {
		return xaGtypEvalCond(alTail(cls), env, arms, tacc, kstk, state, dyn, exh)
	}
}

// Joins the reachable `cond` bodies after the last reachable test, seeding the accumulator with pre-joined
// test-only clause types `tacc`; a non-exhaustive `cond` finalizes via `xa-gtyp-join-nonexh`.
func xaGtypJoinCondArms(arms any, tacc any, exhaustive any, env any, kstk any, state any, dyn any) any {
	items := reverse(arms)
	if (items == nil) {
		return xaGtypCont(
			func() any {
				if alEqual(tacc, "__err__") {
					return nil
				} else if alTruthy(exhaustive) {
					return tacc
				} else {
					return xaGtypJoinNonexh(tacc, alHead(dyn))
				}
			}(),
			env,
			kstk,
			state,
			dyn,
		)
	} else {
		return xaGtypEval(
			alHead(alHead(items)),
			alTail(alHead(items)),
			alCons([]any{1, tacc, alTail(items), exhaustive}, kstk),
			state,
			dyn,
		)
	}
}

// Tail-recursive helper pairing each expression in a list with its active generic type environment.
func xaGtypPushPairsEnvLoop[A any, B any](xs []A, env B, acc XaCompAnaPairList[A, B]) XaCompAnaPairList[A, B] {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaGtypPushPairsEnvLoop(alTail(xs), env, alCons(alCons(alHead(xs), env), acc))
	}
}

// Pairs a list of expressions with `env` for sequential generic type evaluation.
func xaGtypPushPairsEnv[A any, B any](xs []A, env B) XaCompAnaPairList[A, B] {
	return xaGtypPushPairsEnvLoop(xs, env, nil)
}

// Pairs reachable short-circuit operands with flow-sensitive `then` (for `and`) or `else` (for `or`) refinements.
func xaGtypShortCircuitItems(args any, truth any, env any, state any, dyn any, acc any) any {
	if (args == nil) {
		return reverse(acc)
	} else {
		val := alHead(args)
		done := alCons(alCons(val, env), acc)
		next := xaGtypF64TestEnv(val, truth, env, state, alHead(dyn))
		if alTruthy(next) {
			nenv := func() any { if alTruthy(truth) { return xaGtypIfThenEnv(val, alTail(next), state, dyn) }; return xaGtypIfElseEnv(val, alTail(next), state, dyn) }()
			return xaGtypShortCircuitItems(alTail(args), truth, nenv, state, dyn, done)
		} else {
			return reverse(done)
		}
	}
}

// Explicit-stack scan of tail positions (`if`/`cond`/`case` arms, `let`/`let*`/`progn` bodies) for a literal
// `lambda`, so a typed `fn` let binding checks such branch lambdas bidirectionally instead of only by unification.
func xaGtypTailLambdaP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) && symbolp(alHead(e)) && alTruthy(xaProperListP(e))) {
			hn := alStr(alHead(e))
			args := alTail(e)
			if alEqual(hn, "lambda") {
				return true
			} else if alEqual(hn, "if") {
				return xaGtypTailLambdaP(func() any { if pairp(args) { return xaRevPrepend(alTail(args), rem) }; return rem }())
			} else if (alEqual(hn, "progn") || alEqual(hn, "let") || alEqual(hn, "let*")) {
				body := func() any {
					if alEqual(hn, "progn") {
						return args
					} else if pairp(args) {
						return alTail(args)
					} else {
						return nil
					}
				}()
				return xaGtypTailLambdaP(func() any { if pairp(body) { return alCons(xaGtypLastElt(body), rem) }; return rem }())
			} else if (alEqual(hn, "cond") || alEqual(hn, "case")) {
				return xaGtypTailLambdaP(
					xaGtypPushClauseTails(
						func() any { if alEqual(hn, "case") { return func() any { if pairp(args) { return alTail(args) }; return nil }() }; return args }(),
						rem,
					),
				)
			} else if alEqual(hn, "or") {
				return xaGtypTailLambdaP(xaRevPrepend(args, rem))
			} else if alEqual(hn, "and") {
				return xaGtypTailLambdaP(func() any { if pairp(args) { return alCons(xaGtypLastElt(args), rem) }; return rem }())
			} else {
				return xaGtypTailLambdaP(rem)
			}
		} else {
			return xaGtypTailLambdaP(rem)
		}
	}
}

// Returns the last element of a non-empty proper list.
func xaGtypLastElt(xs any) any {
	if (alTail(xs) == nil) {
		return alHead(xs)
	} else {
		return xaGtypLastElt(alTail(xs))
	}
}

// Pushes the final body expression of every well-formed `cond`/`case` clause onto worklist `rem`.
func xaGtypPushClauseTails(cls any, rem any) any {
	if (pairp(cls) == nil) {
		return rem
	} else if (pairp(alHead(cls)) && alTruthy(xaProperListP(alHead(cls))) && pairp(alTail(alHead(cls)))) {
		return xaGtypPushClauseTails(alTail(cls), alCons(xaGtypLastElt(alTail(alHead(cls))), rem))
	} else {
		return xaGtypPushClauseTails(alTail(cls), rem)
	}
}

// Evaluates sequence operands without propagating their final type, retaining each work charge.
func xaGtypEvalDiscardArgs(args any, env any, kstk any, state any, dyn any) any {
	if (args == nil) {
		return xaGtypCont(nil, env, kstk, state, dyn)
	} else {
		return xaGtypEval(
			alHead(args),
			env,
			alCons([]any{4, xaGtypPushPairsEnv(alTail(args), env), nil, nil}, kstk),
			state,
			dyn,
		)
	}
}

// Types `(catch-return body...)` and `(return-val e)` (`hn`): in gradual mode both return `any`, while under
// `--strict-types` `return-val` returns bottom `"__err__"` (never returns normally) and `catch-return` returns opaque
// `"__unk__"` so a dynamic `return-val` cannot forge a nominal, typed pid, or scalar return. The escaped value is
// always checked as an `any` argument (`xa-gtyp-chk-any-args`).
func xaGtypEvalEscape(hn any, args any, env any, kstk any, state any, dyn any) any {
	ret := func() any { if alTruthy(alVecRef(state, 10)) { return func() any { if alEqual(hn, "return-val") { return "__err__" }; return "__unk__" }() }; return nil }()
	if (args == nil) {
		return xaGtypCont(ret, env, kstk, state, dyn)
	} else {
		return xaGtypEval(
			alHead(args),
			env,
			alCons([]any{4, xaGtypPushPairsEnv(alTail(args), env), true, []any{12, ret, env, hn}}, kstk),
			state,
			dyn,
		)
	}
}

// `(accessor type)` spec of an ADT `match` field-read marker `(__xa_uniq nil (vec-ref v i) nil (quote spec))`
// emitted by `xa-mac-adt-fld-proj`, or nil for any other `__xa_uniq` form (Wave-T18 `__xa_` specs included).
func xaGtypMfldSpec(args any) any {
	if (pairp(args) &&
		(xaMtyMarkerSpec(args) == nil) &&
		(alHead(args) == nil) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(nth(2, args) == nil) &&
		pairp(alTail(alTail(alTail(args)))) &&
		(alTail(alTail(alTail(alTail(args)))) == nil)) {
		q := nth(3, args)
		if (pairp(q) &&
			alEqual(alHead(q), alSym("quote")) &&
			pairp(alTail(q)) &&
			pairp(nth(1, q)) &&
			symbolp(alHead(nth(1, q))) &&
			pairp(alTail(nth(1, q))) &&
			stringp(nth(1, nth(1, q))) &&
			(xaTrdynMspec(args) == nil)) {
			return nth(1, q)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Types an ADT `match` field binder directly against the generated accessor's module signature (`xa-gtyp-apcv-user`),
// bypassing local lexical shadowing of `acc` because runtime projection lowers to `__xa_b_vec-ref` and never calls
// the shadowed local. Under `--strict-types`, rigid type parameters evaluate `rhs` directly, while a non-ADT scrutinee
// or missing accessor binds a fresh opaque rigid type instead of `any`. A matched union holding a newtype over the
// ADT is refused (`xa-mty-chk-nom-member`): the variant test passes the newtype's erased values too.
func xaGtypEvalMfld(rhs any, spec any, env any, kstk any, state any, dyn any) any {
	vs := func() any { if (pairp(rhs) && pairp(alTail(rhs)) && symbolp(nth(1, rhs)) && (!(nth(1, rhs) == nil))) { return nth(1, rhs) }; return nil }()
	acc := alStr(alHead(spec))
	tname := nth(1, spec)
	av := func() any { if (vs == nil) { return nil }; return xaGtypTryAtomVal(vs, alHead(env)) }()
	vt := func() any { if (av == nil) { return nil }; return xaGtypDeref(alTail(av), alHead(dyn)) }()
	adtP := ((stringp(vt) && alEqual(vt, alCat("struct:", tname))) ||
		(pairp(vt) && alEqual(alHead(vt), "g") && alEqual(nth(1, vt), tname)))
	strictP := alVecRef(state, 10)
	_nt := func() any { if (alTruthy(adtP) || (vt == nil)) { return true }; return xaMtyChkNomMember(vt, tname, xaMtyCx(state, dyn)) }()
	if (alTruthy(strictP) && pairp(vt) && alEqual(alHead(vt), "tp")) {
		return xaGtypEval(rhs, env, kstk, state, dyn)
	} else if (alTruthy(strictP) && (!(vt == nil)) && (!alTruthy(adtP))) {
		gid := alTail(dyn)
		return xaGtypCont(
			[]any{"tp", alCons(nil, alCat("#mf:", alStr(gid)))},
			env,
			kstk,
			state,
			alCons(alHead(dyn), (gid + 1)),
		)
	} else if (vs == nil) {
		if alTruthy(strictP) {
			gid := alTail(dyn)
			return xaGtypCont(
				[]any{"tp", alCons(nil, alCat("#mf:", alStr(gid)))},
				env,
				kstk,
				state,
				alCons(alHead(dyn), (gid + 1)),
			)
		} else {
			return xaGtypCont(nil, env, kstk, state, dyn)
		}
	} else {
		ghit := xaGtypRawSignature(acc, state)
		res := xaGtypApcvUser(
			acc,
			[]any{vs},
			[]any{func() any { if alTruthy(adtP) { return vt }; return nil }()},
			env,
			state,
			dyn,
			1,
			ghit,
			alVecRef(state, 0),
			alVecRef(state, 2),
			alVecRef(state, 3),
			alVecRef(state, 6),
		)
		if ((kstk == nil) && (alVecRef(state, 8) == nil)) {
			return res
		} else {
			return xaGtypCont(alHead(res), env, kstk, state, alTail(res))
		}
	}
}

// Checks a typed uniqueness/let-annotation wrapper (including bidirectional typed-lambda, effect, and branch checks),
// preserving parameter static types across contract snapshot wrappers.
func xaGtypEvalUniq(args any, env any, kstk any, state any, dyn any) any {
	if alTruthy(xaMtyMarkerSpec(args)) {
		return xaMtyEval(xaMtyMarkerSpec(args), args, env, kstk, state, dyn)
	} else if alTruthy(xaTrdynMspec(args)) {
		return xaTrdynEvalMarker(args, env, kstk, state, dyn)
	} else if alTruthy(xaGtypMfldSpec(args)) {
		return xaGtypEvalMfld(nth(1, args), xaGtypMfldSpec(args), env, kstk, state, dyn)
	} else if (pairp(alTail(args)) && pairp(alTail(alTail(args))) && alTruthy(xaCcCopyTagP(nth(2, args)))) {
		return xaGtypEval(nth(1, nth(2, args)), env, kstk, state, dyn)
	} else if (pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		pairp(nth(2, args)) &&
		alEqual(alHead(nth(2, args)), alSym("quote")) &&
		pairp(alTail(nth(2, args)))) {
		rawt := nth(1, nth(2, args))
		declt := xaGtypRawEval(rawt, alVecRef(state, 7), alVecRef(state, 3), nil)
		rhs := nth(1, args)
		if (pairp(declt) &&
			alEqual(alHead(declt), "fn") &&
			pairp(rhs) &&
			symbolp(alHead(rhs)) &&
			alEqual(alStr(alHead(rhs)), "lambda") &&
			pairp(alTail(rhs))) {
			lh := xaParseLambdaHdr(alTail(rhs))
			rawps := nth(0, lh)
			hasret := nth(2, lh)
			rawret := nth(3, lh)
			lbody := nth(4, lh)
			fps := nth(1, declt)
			fret := nth(2, declt)
			deff := xaGtypFnEff(declt)
			if (!(alEqual(xaListLen(rawps), xaListLen(fps)))) {
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": let binding expected ", alCat(xaGtypFmtEval(declt, alHead(dyn), nil), alCat(", got ", alCat(alStr(xaListLen(rawps)), "-arg lambda")))))))
			} else {
				br := xaGtypBindLamExpected(rawps, fps, env, state, dyn)
				nenv := alHead(br)
				dyn0 := alTail(br)
				leff := xaGtypLamEffBody(lbody, nenv, state, alHead(dyn0))
				_efchk := func() any { if ((!(deff == nil)) && (!(alTruthy(xaGtypEffSubP(leff, deff))))) { return func() any { panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": function effect ", alCat(xaGtypFmtEff(leff), alCat(" exceeds expected ", xaGtypFmtEff(deff))))))) }() }; return true }()
				dyn1 := func() any {
					if alTruthy(hasret) {
						_rv := xaGtypValidateBodyType(rawret, state)
						dret := xaGtypRawEval(rawret, alVecRef(state, 7), alVecRef(state, 3), nil)
						d1 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, dret, nil), state, dyn0)
						ur := xaGtypUnifyOne(dret, fret, d1)
						if alTruthy(alHead(ur)) {
							return alTail(ur)
						} else {
							panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": let binding expected return ", alCat(xaGtypFmtEval(fret, alHead(d1), nil), alCat(", got ", xaGtypFmtEval(dret, alHead(d1), nil)))))))
						}
					} else {
						return xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, fret, nil), state, dyn0)
					}
				}()
				return xaGtypCont(xaGtypResolveEval(declt, alHead(dyn1), nil), env, kstk, state, dyn1)
			}
		} else if (pairp(declt) && alEqual(alHead(declt), "fn") && alTruthy(xaGtypTailLambdaP([]any{rhs}))) {
			dyn1 := xaGtypChkLoop([]any{[]any{rhs, env, declt}}, state, dyn)
			return xaGtypCont(xaGtypResolveEval(declt, alHead(dyn1), nil), env, kstk, state, dyn1)
		} else if ((!(declt == nil)) &&
			pairp(rhs) &&
			symbolp(alHead(rhs)) &&
			(xaGtrecTopRecP(declt, alHead(dyn)) == nil) &&
			(alTruthy(xaStrIn(alStr(alHead(rhs)), "if", "cond", "case", "progn", "let", "let*", "mv-let")) ||
				(alEqual(alStr(alHead(rhs)), "lambda") &&
					alTruthy(func() any {
						u := xaGtypUnwrapOpt(declt, alHead(dyn))
						return (pairp(u) && alEqual(alHead(u), "fn"))
					}())) ||
				(alEqual(alStr(alHead(rhs)), "vec") &&
					alTruthy(func() any {
						u := xaGtypUnwrapOpt(declt, alHead(dyn))
						return (pairp(u) && alEqual(alHead(u), "g") && alEqual(nth(1, u), "tuple"))
					}())) ||
				(alEqual(alStr(alHead(rhs)), "values") && pairp(declt) && alEqual(alHead(declt), "values")))) {
			dyn1 := xaGtypChkLoop([]any{[]any{rhs, env, declt}}, state, dyn)
			return xaGtypCont(xaGtypResolveEval(declt, alHead(dyn1), nil), env, kstk, state, dyn1)
		} else {
			return xaGtypEval(rhs, env, alCons([]any{11, declt, env, rhs}, kstk), state, dyn)
		}
	} else if pairp(alTail(args)) {
		return xaGtypEval(nth(1, args), env, kstk, state, dyn)
	} else {
		return xaGtypCont(nil, env, kstk, state, dyn)
	}
}

// Fast zero-frame evaluator for atomic arguments (literals and non-scheme local variables); returns `('ok . typ)` or `nil`.
func xaGtypTryAtomVal(e any, lex any) any {
	if (e == nil) {
		return alCons(alSym("ok"), "nil")
	} else if f64p(e) {
		return alCons(alSym("ok"), "f64")
	} else if numberp(e) {
		if alTruthy(xaFixnumFits(e)) {
			return alCons(alSym("ok"), "i64")
		} else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
			return alCons(alSym("ok"), "i64b")
		} else {
			return alCons(alSym("ok"), "int")
		}
	} else if stringp(e) {
		return alCons(alSym("ok"), "str")
	} else if symbolp(e) {
		nm := alStr(e)
		bh := xaAvlGet(nm, lex)
		if (!(bh == nil)) {
			typ := alTail(bh)
			if (pairp(typ) && alEqual(alHead(typ), "poly")) {
				return nil
			} else if (typ == nil) {
				return []any{alSym("ok")}
			} else {
				return alCons(alSym("ok"), typ)
			}
		} else if alEq(e, true) {
			return alCons(alSym("ok"), "bool")
		} else {
			return nil
		}
	} else if (pairp(e) == nil) {
		return alCons(alSym("ok"), nil)
	} else {
		return nil
	}
}

