// [Alien pure view (go) | 103 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Explicit-stack generic type evaluator implementing bidirectional HM inference, flow-sensitive narrowing,
// `let*` generalization, `mv-let`/`values` destructuring, `case`/`cond` joins, and lambda inference.
func xaGtypEval(expr any, env any, kstk any, state any, dyn any) any {
	if (expr == nil) {
		return xaGtypCont("nil", env, kstk, state, dyn)
	} else if f64p(expr) {
		return xaGtypCont("f64", env, kstk, state, dyn)
	} else if numberp(expr) {
		return xaGtypCont(xaGtypIntLitType(expr), env, kstk, state, dyn)
	} else if stringp(expr) {
		return xaGtypCont("str", env, kstk, state, dyn)
	} else if symbolp(expr) {
		sr := xaGtypEvalSym(expr, env, state, dyn)
		return xaGtypCont(alHead(sr), env, kstk, state, alTail(sr))
	} else if (pairp(expr) == nil) {
		return xaGtypCont(nil, env, kstk, state, dyn)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaGtypEval(hd, env, alCons([]any{0, "", expr, nil, args, env}, kstk), state, dyn)
		} else {
			__xar_case_k := hd
			switch __xar_case_k {
			case alSym("quote"):
				qr := xaGtypQuoteEval(alHead(args), nil, dyn)
				return xaGtypCont(alHead(qr), env, kstk, state, alTail(qr))
			case alSym("progn"), alSym("with-arena"):
				if (args == nil) {
					return xaGtypCont(nil, env, kstk, state, dyn)
				} else if (alTail(args) == nil) {
					return xaGtypEval(alHead(args), env, kstk, state, dyn)
				} else {
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{4, xaGtypPushPairsEnv(alTail(args), env), true, nil}, kstk),
						state,
						dyn,
					)
				}
			case alSym("let"), alSym("let*"):
				bnds := alHead(args)
				body := alTail(args)
				if (body == nil) {
					return xaGtypCont(nil, env, kstk, state, dyn)
				} else {
					bprog := xaMacMkProgn(body)
					if (bnds == nil) {
						return xaGtypEval(bprog, env, kstk, state, dyn)
					} else {
						b0 := alHead(bnds)
						v0 := alStr(xaMacBndVar(b0))
						r0 := nth(1, b0)
						bgid := alTail(dyn)
						fr := func() any { if alEq(hd, alSym("let*")) { return []any{3, v0, alTail(bnds), bprog, env, bgid, r0} }; return []any{2, v0, alTail(bnds), bprog, env, env, bgid, r0} }()
						return xaGtypEval(r0, env, alCons(fr, kstk), state, dyn)
					}
				}
			case alSym("mv-let"):
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaGtypCont(nil, env, kstk, state, dyn)
				} else {
					return xaGtypEval(
						nth(1, args),
						env,
						alCons([]any{14, alHead(args), alTail(alTail(args)), env}, kstk),
						state,
						dyn,
					)
				}
			case alSym("lambda"):
				return xaGtypEvalLambdaArm(args, env, kstk, state, dyn)
			case alSym("values"):
				if (args == nil) {
					return xaGtypCont([]any{"values", nil}, env, kstk, state, dyn)
				} else if (alTail(args) == nil) {
					return xaGtypEval(alHead(args), env, kstk, state, dyn)
				} else {
					return xaGtypEval(alHead(args), env, alCons([]any{13, nil, alTail(args), env}, kstk), state, dyn)
				}
			case alSym("future"):
				if pairp(args) {
					_wp := xaGtypChkWorkerEff(
						"future",
						xaGtypLamEffBody([]any{alHead(args)}, env, state, alHead(dyn)),
						state,
					)
					return xaGtypEval(alHead(args), env, alCons([]any{15, env}, kstk), state, dyn)
				} else {
					return xaGtypCont("future", env, kstk, state, dyn)
				}
			case alSym("if"):
				if (args == nil) {
					return xaGtypCont(nil, env, kstk, state, dyn)
				} else if (!pairp(alTail(args))) {
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{4, xaGtypPushPairsEnv(alTail(args), env), nil, nil}, kstk),
						state,
						dyn,
					)
				} else if (alTail(alTail(args)) == nil) {
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{5, []any{alHead(args), alHead(alTail(args)), nil}, env, true}, kstk),
						state,
						dyn,
					)
				} else if (pairp(alTail(alTail(args))) && (alTail(alTail(alTail(args))) == nil)) {
					return xaGtypEval(alHead(args), env, alCons([]any{5, args, env, nil}, kstk), state, dyn)
				} else {
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{4, xaGtypPushPairsEnv(alTail(args), env), nil, nil}, kstk),
						state,
						dyn,
					)
				}
			case alSym("cond"):
				return xaGtypEvalCond(args, env, nil, "__err__", kstk, state, dyn, nil)
			case alSym("case"):
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaGtypCont(nil, env, kstk, state, dyn)
				} else {
					scrut := alHead(args)
					_lchk := func() any { if (pairp(scrut) && alEqual(alHead(scrut), alSym("if"))) { return xaMtyChkLegacyCase(scrut, alTail(args), env, state, dyn) }; return true }()
					hasdef := xaGtypCaseHasDefP(alTail(args), nil)
					return xaGtypEval(scrut, env, alCons([]any{8, scrut, alTail(args), hasdef, env}, kstk), state, dyn)
				}
			case alSym("and"):
				if (args == nil) {
					return xaGtypCont("bool", env, kstk, state, dyn)
				} else if (alTail(args) == nil) {
					return xaGtypEval(alHead(args), env, alCons([]any{9, env, nil}, kstk), state, dyn)
				} else {
					_lchk := func() any {
						if (pairp(alHead(args)) &&
							symbolp(alHead(alHead(args))) &&
							alEqual(alStr(alHead(alHead(args))), "__xa_plain_vec_p")) {
							return xaMtyChkLegacyAnd(expr, env, state, dyn)
						} else {
							return true
						}
					}()
					items := xaGtypShortCircuitItems(args, true, env, state, dyn, nil)
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{4, alTail(items), true, []any{9, env, true}}, kstk),
						state,
						dyn,
					)
				}
			case alSym("or"):
				if (args == nil) {
					return xaGtypCont("nil", env, kstk, state, dyn)
				} else {
					items := xaGtypShortCircuitItems(args, nil, env, state, dyn, nil)
					return xaGtypEval(
						alHead(args),
						env,
						alCons([]any{1, "__err__", alTail(items), alSym("or")}, kstk),
						state,
						dyn,
					)
				}
			case alSym("catch-return"), alSym("return-val"):
				return xaGtypEvalEscape(alStr(hd), args, env, kstk, state, dyn)
			default:
				return xaGtypEvalElseArm(hd, args, expr, env, kstk, state, dyn)
			}
		}
	}
}

// `xa-gtyp-eval` symbol case helper: resolves a variable reference against the lexical env (instantiating a bound
// generic type), returns `bool` for `t`, and otherwise looks up a function reference.
// local
func xaGtypEvalSym(expr any, env any, state any, dyn any) any {
	nm := alStr(expr)
	bh := xaAvlGet(nm, alHead(env))
	if (!(bh == nil)) {
		typ := alTail(bh)
		if (typ == nil) {
			return alCons(nil, dyn)
		} else {
			return xaGtypEnvLookupInst(typ, dyn)
		}
	} else if alEq(expr, true) {
		return alCons("bool", dyn)
	} else {
		_n := xaNtChkPredValue(nm, alVecRef(state, 3))
		return xaGtypFnRefType(nm, state, dyn)
	}
}

// `xa-gtyp-eval` `lambda` arm helper: allocates fresh param uvars, computes the body effect, and directly tail-calls
// `xa-gtyp-cont` with the computed `(fn ...)` value when the lambda has a declared return, else tail-calls
// `xa-gtyp-eval` on the body under a vec-6 continuation frame that mints the function type on exit.
// local
func xaGtypEvalLambdaArm(args any, env any, kstk any, state any, dyn any) any {
	lh := xaParseLambdaHdr(args)
	rawps := nth(0, lh)
	hasret := nth(2, lh)
	rawret := nth(3, lh)
	lbody := nth(4, lh)
	if (lbody == nil) {
		return xaGtypCont([]any{"fn", xaGtypMkNils(xaListLen(rawps), nil), nil}, env, kstk, state, dyn)
	} else {
		isCallArg := (pairp(kstk) &&
			alEqual(alVecRef(alHead(kstk), 0), 0) &&
			((!(alEqual(alVecRef(alHead(kstk), 1), ""))) || pairp(alVecRef(alHead(kstk), 3))))
		al := xaGtypAllocLamParams(rawps, env, alTail(dyn), nil, state, (!alTruthy(isCallArg)))
		nenv := nth(0, al)
		puvs := nth(1, al)
		dyn1 := alCons(alHead(dyn), nth(2, al))
		leff := xaGtypLamEffBody(lbody, nenv, state, alHead(dyn1))
		if alTruthy(hasret) {
			_rv := xaGtypValidateBodyType(rawret, state)
			declret := xaGtypRawEval(rawret, alVecRef(state, 7), alVecRef(state, 3), nil)
			dyn2 := xaGtypChkLoop(xaGtypChkPushSeq(lbody, nenv, declret, nil), state, dyn1)
			subst2 := alHead(dyn2)
			rparams := xaGtypResolveList(puvs, subst2, nil)
			rret := xaGtypResolveEval(declret, subst2, nil)
			cparams := xaGtypCleanOrphanUvs(puvs, rparams, alCons(rret, rparams), subst2, nil)
			return xaGtypCont(xaGtypMkFn(cparams, rret, leff), env, kstk, state, dyn2)
		} else {
			return xaGtypEval(xaMacMkProgn(lbody), nenv, alCons([]any{6, env, puvs, leff}, kstk), state, dyn1)
		}
	}
}

// `xa-gtyp-eval` `(else)` arm helper: handles `__xa_vec_lit`, `__xa_uniq`/`__xa_while`/`__xa_setq`, bare `xa-try`
// (0-arg thunk), nullary calls, and then folds up to three atom arguments into the call site, directly tail-calling
// `xa-gtyp-cont` / `xa-gtyp-eval` / `xa-gtyp-apply-call` / `xa-gtyp-eval-uniq` / `xa-gtyp-eval-discard-args` to
// keep the explicit-stack CEK evaluator in O(1) native stack space (zero wrapper cons/vec allocations).
// local
func xaGtypEvalElseArm(hd any, args any, expr any, env any, kstk any, state any, dyn any) any {
	hn := alStr(hd)
	if alEqual(hn, "__xa_vec_lit") {
		qr := func() any { if alTruthy(xaTypNullaryAdtLiteral(args, alVecRef(state, 0), alVecRef(state, 3))) { return xaGtypEvalVec("vec", args, []any{"i64"}, state, dyn) }; return xaGtypQuoteEval(expr, nil, dyn) }()
		return xaGtypCont(alHead(qr), env, kstk, state, alTail(qr))
	} else if alEqual(hn, "__xa_uniq") {
		return xaGtypEvalUniq(args, env, kstk, state, dyn)
	} else if alEqual(hn, "__xa_while") {
		return xaGtypEvalDiscardArgs(args, env, kstk, state, dyn)
	} else if alEqual(hn, "__xa_setq") {
		if pairp(alTail(args)) {
			return xaGtypEval(nth(1, args), env, kstk, state, dyn)
		} else {
			return xaGtypCont(nil, env, kstk, state, dyn)
		}
	} else if ((alEqual(hn, "xa-try") || alEqual(hn, "__xa_b_xa-try")) &&
		(xaSbHasP(hn, alHead(env)) == nil) &&
		(xaSbHasP(hn, alVecRef(state, 1)) == nil) &&
		pairp(args) &&
		(alTail(args) == nil) &&
		pairp(alHead(args)) &&
		symbolp(alHead(alHead(args))) &&
		alEqual(alStr(alHead(alHead(args))), "lambda")) {
		lps := func() any { if pairp(alTail(alHead(args))) { return nth(1, alHead(args)) }; return nil }()
		if pairp(lps) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": xa-try expects a 0-argument thunk, got ", alCat(alStr(xaListLen(lps)), "-arg lambda")))))
		} else {
			return xaGtypEval(alHead(args), env, alCons([]any{12, "vec", env, "xa-try"}, kstk), state, dyn)
		}
	} else if (args == nil) {
		return xaGtypApplyCall(hn, nil, nil, env, kstk, state, dyn)
	} else if (alVecRef(state, 8) == nil) {
		return xaGtypEvalFoldAtoms(hn, args, env, kstk, state, dyn)
	} else {
		return xaGtypEval(
			alHead(args),
			env,
			alCons([]any{0, hn, args, nil, alTail(args), env}, kstk),
			state,
			dyn,
		)
	}
}

// Peels off up to three leading atom arguments, folding their types directly into the call site to short-circuit the
// continuation stack; the first non-atom argument becomes the next eval target (tail-call `xa-gtyp-eval`), else the
// fully folded call fires (tail-call `xa-gtyp-apply-call`) so the explicit-stack CEK evaluator stays O(1) native stack.
// local
func xaGtypEvalFoldAtoms(hn any, args any, env any, kstk any, state any, dyn any) any {
	lex := alHead(env)
	a0 := alHead(args)
	r1 := alTail(args)
	v0 := xaGtypTryAtomVal(a0, lex)
	if (v0 == nil) {
		return xaGtypEval(a0, env, alCons([]any{0, hn, args, nil, r1, env}, kstk), state, dyn)
	} else if (r1 == nil) {
		return xaGtypApplyCall(hn, args, []any{alTail(v0)}, env, kstk, state, dyn)
	} else {
		a1 := alHead(r1)
		r2 := alTail(r1)
		v1 := xaGtypTryAtomVal(a1, lex)
		if (v1 == nil) {
			return xaGtypEval(a1, env, alCons([]any{0, hn, args, []any{alTail(v0)}, r2, env}, kstk), state, dyn)
		} else if (r2 == nil) {
			return xaGtypApplyCall(hn, args, []any{alTail(v0), alTail(v1)}, env, kstk, state, dyn)
		} else {
			a2 := alHead(r2)
			r3 := alTail(r2)
			v2 := xaGtypTryAtomVal(a2, lex)
			if (v2 == nil) {
				return xaGtypEval(
					a2,
					env,
					alCons([]any{0, hn, args, []any{alTail(v1), alTail(v0)}, r3, env}, kstk),
					state,
					dyn,
				)
			} else if (r3 == nil) {
				return xaGtypApplyCall(hn, args, []any{alTail(v0), alTail(v1), alTail(v2)}, env, kstk, state, dyn)
			} else {
				return xaGtypEval(
					alHead(r3),
					env,
					alCons([]any{0, hn, args, []any{alTail(v2), alTail(v1), alTail(v0)}, alTail(r3), env}, kstk),
					state,
					dyn,
				)
			}
		}
	}
}

// Continuation machine for `xa-gtyp-eval` managing call args, branch joins, `let*` scoping, `case`/`cond`
// arms, and `setq` checks; each result type is first charged to the sandbox work clock (`xa-gtyp-charge`).
func xaGtypCont(val any, env any, kstk any, state any, dyn any) any {
	wlim := alVecRef(state, 8)
	return xaGtypContAt(
		val,
		env,
		kstk,
		state,
		func() any { if (wlim == nil) { return dyn }; return xaGtypCharge(val, wlim, dyn) }(),
	)
}

// Continuation dispatcher of `xa-gtyp-cont` once the sub-expression result has been charged to the work clock. A
// kind-12 frame `(vec 12 type env hn)` takes a value that escapes into `any` (an `xa-try` thunk, the value a
// `catch-return` or `return-val` hands over), checks it as an `any` argument of `hn` and continues with `type`.
func xaGtypContAt(val any, env any, kstk any, state any, dyn any) any {
	if (kstk == nil) {
		return alCons(val, dyn)
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alVecRef(fr, 0)
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			done := alVecRef(fr, 3)
			todo := alVecRef(fr, 4)
			oenv := alVecRef(fr, 5)
			hn := alVecRef(fr, 1)
			args_orig := alVecRef(fr, 2)
			if (todo == nil) {
				vals := func() any {
					if (done == nil) {
						return []any{val}
					} else if (alTail(done) == nil) {
						return []any{alHead(done), val}
					} else {
						return xaRevPrepend(done, []any{val})
					}
				}()
				return xaGtypApplyCall(hn, args_orig, vals, oenv, rem, state, dyn)
			} else {
				return xaGtypEval(
					alHead(todo),
					oenv,
					alCons([]any{0, hn, args_orig, alCons(val, done), alTail(todo), oenv}, rem),
					state,
					dyn,
				)
			}
		case 1:
			return xaGtypContAt1(val, env, fr, rem, state, dyn)
		case 2:
			return xaGtypContAt2(val, fr, rem, state, dyn)
		case 3:
			return xaGtypContAt3(val, fr, rem, state, dyn)
		case 4:
			todo := alVecRef(fr, 1)
			keep := alVecRef(fr, 2)
			after := alVecRef(fr, 3)
			if (todo == nil) {
				if (!(after == nil)) {
					return xaGtypCont(val, env, alCons(after, rem), state, dyn)
				} else {
					return xaGtypCont(func() any { if alTruthy(keep) { return val }; return nil }(), env, rem, state, dyn)
				}
			} else {
				nx := alHead(todo)
				if ((alTail(todo) == nil) && alTruthy(keep) && (after == nil)) {
					return xaGtypEval(alHead(nx), alTail(nx), rem, state, dyn)
				} else {
					return xaGtypEval(alHead(nx), alTail(nx), alCons([]any{4, alTail(todo), keep, after}, rem), state, dyn)
				}
			}
		case 5:
			args := alVecRef(fr, 1)
			oenv := alVecRef(fr, 2)
			snil := alVecRef(fr, 3)
			c0 := alHead(args)
			e1 := nth(1, args)
			e2 := nth(2, args)
			yes := xaGtypF64TestEnv(c0, true, oenv, state, alHead(dyn))
			no := xaGtypF64TestEnv(c0, nil, oenv, state, alHead(dyn))
			tenv := func() any { if alTruthy(yes) { return xaGtypIfThenEnv(c0, alTail(yes), state, dyn) }; return nil }()
			eenv := func() any { if alTruthy(no) { return xaGtypIfElseEnv(c0, alTail(no), state, dyn) }; return nil }()
			if (yes == nil) {
				if alTruthy(no) {
					return xaGtypEval(e2, eenv, rem, state, dyn)
				} else {
					return xaGtypCont("__err__", env, rem, state, dyn)
				}
			} else if (no == nil) {
				return xaGtypEval(e1, tenv, rem, state, dyn)
			} else {
				return xaGtypEval(
					e1,
					tenv,
					alCons([]any{
						1,
						"__err__",
						[]any{alCons(e2, eenv)},
						func() any { if alTruthy(snil) { return alSym("if2") }; return true }(),
					}, rem),
					state,
					dyn,
				)
			}
		case 6:
			oenv := alVecRef(fr, 1)
			puvs := alVecRef(fr, 2)
			leff := alVecRef(fr, 3)
			subst := alHead(dyn)
			rparams := xaGtypResolveList(puvs, subst, nil)
			rret := func() any { if alEqual(val, "__err__") { return nil }; return xaGtypResolveEval(val, subst, nil) }()
			cparams := xaGtypCleanOrphanUvs(puvs, rparams, alCons(rret, rparams), subst, nil)
			return xaGtypCont(xaGtypMkFn(cparams, rret, leff), oenv, rem, state, dyn)
		case 7:
			return xaGtypContAt7(val, fr, rem, state, dyn)
		case 8:
			scrut := alVecRef(fr, 1)
			cls := alVecRef(fr, 2)
			hasdef := xaSymCaseChkEval(scrut, xaGtypDeref(val, alHead(dyn)), cls, alVecRef(fr, 3), alVecRef(state, 6))
			oenv := alVecRef(fr, 4)
			arms := xaGtypPushCaseItems(scrut, cls, oenv, state, dyn, nil)
			if (arms == nil) {
				return xaGtypCont(nil, oenv, rem, state, dyn)
			} else {
				a0 := alHead(arms)
				return xaGtypEval(
					alHead(a0),
					alTail(a0),
					alCons([]any{1, "__err__", alTail(arms), hasdef}, rem),
					state,
					dyn,
				)
			}
		case 10:
			vnm := alVecRef(fr, 1)
			vexp := alVecRef(fr, 2)
			oenv := alVecRef(fr, 3)
			_bc := func() any { if alEqual(val, "__err__") { return true }; return xaGtrecChkBinderCast(val, vexp, alHead(dyn), "setq") }()
			if (alEqual(val, "__err__") || ((val == nil) && (xaGtypEffCastBadP(vexp, alHead(dyn)) == nil))) {
				return xaGtypCont(val, oenv, rem, state, dyn)
			} else {
				ur := xaGtypCompatOne(val, vexp, dyn)
				if alTruthy(alHead(ur)) {
					return xaGtypCont(val, oenv, rem, state, alTail(ur))
				} else {
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": setq ", alCat(vnm, alCat(" expected ", alCat(xaGtypFmtEval(vexp, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(val, alHead(dyn), nil)))))))))
				}
			}
		case 11:
			return xaGtypContAt11(val, fr, rem, state, dyn)
		case 12:
			return xaGtypContAt12(val, fr, rem, state, dyn)
		case 13:
			ndone := alCons(xaGtypPrimaryType(val, alHead(dyn)), alVecRef(fr, 1))
			todo := alVecRef(fr, 2)
			oenv := alVecRef(fr, 3)
			if (todo == nil) {
				return xaGtypCont([]any{"values", reverse(ndone)}, oenv, rem, state, dyn)
			} else {
				return xaGtypEval(alHead(todo), oenv, alCons([]any{13, ndone, alTail(todo), oenv}, rem), state, dyn)
			}
		case 14:
			vars := alVecRef(fr, 1)
			body := alVecRef(fr, 2)
			oenv := alVecRef(fr, 3)
			br := xaGtypBindMvlet(vars, val, oenv, state, dyn)
			nenv := alHead(br)
			dyn1 := alTail(br)
			if (body == nil) {
				return xaGtypCont(nil, oenv, rem, state, dyn1)
			} else {
				return xaGtypEval(xaMacMkProgn(body), nenv, rem, state, dyn1)
			}
		case 15:
			return xaGtypCont(
				[]any{"g", "future", []any{xaGtypPrimaryType(val, alHead(dyn))}},
				alVecRef(fr, 1),
				rem,
				state,
				dyn,
			)
		default:
			dval := xaGtypDerefRaw(val, alHead(dyn))
			multi := alVecRef(fr, 2)
			if (alEqual(dval, "bool") || alEqual(dval, "nil")) {
				return xaGtypCont("bool", alVecRef(fr, 1), rem, state, dyn)
			} else if (alTruthy(multi) && alTruthy(xaGtypEaP(dval))) {
				return xaGtypCont([]any{"ea"}, alVecRef(fr, 1), rem, state, dyn)
			} else if (alTruthy(multi) && alTruthy(xaGtypJaP(dval))) {
				return xaGtypCont(xaGtypMkJa([]any{dval, "nil"}), alVecRef(fr, 1), rem, state, dyn)
			} else if (alTruthy(multi) && (!(dval == nil)) && (!(alEqual(dval, "__err__")))) {
				return xaGtypCont(xaGtypMkOptK(dval, true), alVecRef(fr, 1), rem, state, dyn)
			} else {
				return xaGtypCont(
					func() any { if alTruthy(multi) { return nil }; return val }(),
					alVecRef(fr, 1),
					rem,
					state,
					dyn,
				)
			}
		}
	}
}

// `cont-at` kind-1 frame (branch join): widens `or` operands, joins the per-branch value into `nacc` with the current
// strictness mode, and either finalizes (last branch, preserving non-exhaustive obligations/provenance via
// `xa-gtyp-join-nonexh`) or evaluates the next queued branch.
// local
func xaGtypContAt1(val any, env any, fr any, rem any, state any, dyn any) any {
	todo := alVecRef(fr, 2)
	keep := alVecRef(fr, 3)
	jval := func() any {
		if (alEq(keep, alSym("or")) && (!(todo == nil))) {
			dv := xaGtypDerefRaw(val, alHead(dyn))
			if alEqual(dv, "nil") {
				return "__err__"
			} else if alTruthy(xaGtypJaP(dv)) {
				return xaGtypJaStripNil(dv)
			} else if (pairp(dv) && alEqual(alHead(dv), "?")) {
				return nth(1, dv)
			} else {
				return val
			}
		} else {
			return val
		}
	}()
	strictP := alOr(
		alVecRef(state, 10),
		func() any {
			return (alEq(keep, alSym("if2")) || (alEq(keep, alSym("or")) && (todo == nil)))
		},
	)
	jr := xaGtypJoin2Strict(alVecRef(fr, 1), jval, dyn, strictP)
	nacc := alHead(jr)
	dyn1 := alTail(jr)
	if (todo == nil) {
		return xaGtypCont(
			func() any { if alTruthy(keep) { return func() any { if (nacc == nil) { return nil }; return nacc }() }; return xaGtypJoinNonexh(nacc, alHead(dyn1)) }(),
			env,
			rem,
			state,
			dyn1,
		)
	} else {
		nx := alHead(todo)
		return xaGtypEval(alHead(nx), alTail(nx), alCons([]any{1, nacc, alTail(todo), keep}, rem), state, dyn1)
	}
}

// `cont-at` kind-2 frame (`let` binding): computes the binding's type from the just-evaluated rhs, extends `cenv`
// via `xa-gtyp-env-put-alias`, and either evaluates the body or steps to the next binding under `oenv`.
// local
func xaGtypContAt2(val any, fr any, rem any, state any, dyn any) any {
	vn := alVecRef(fr, 1)
	btodo := alVecRef(fr, 2)
	bprog := alVecRef(fr, 3)
	oenv := alVecRef(fr, 4)
	cenv := alVecRef(fr, 5)
	bgid := alVecRef(fr, 6)
	rhs0 := alVecRef(fr, 7)
	mset := alVecRef(state, 4)
	pval := xaGtypPrimaryType(val, alHead(dyn))
	btyp := xaGtypBindValType(vn, pval, bgid, mset, alHead(dyn), state)
	nenv := xaVluEnvBindLen(
		vn,
		rhs0,
		oenv,
		mset,
		state,
		alHead(dyn),
		xaGtypEnvPutAlias(vn, btyp, rhs0, oenv, mset, cenv),
	)
	if (btodo == nil) {
		return xaGtypEval(bprog, nenv, rem, state, dyn)
	} else {
		bn := alHead(btodo)
		nvn := alStr(xaMacBndVar(bn))
		nrhs := nth(1, bn)
		return xaGtypEval(
			nrhs,
			oenv,
			alCons([]any{2, nvn, alTail(btodo), bprog, oenv, nenv, alTail(dyn), nrhs}, rem),
			state,
			dyn,
		)
	}
}

// `cont-at` kind-3 frame (`let*` binding): like kind 2 but each next rhs is evaluated under the extended `nenv`.
// local
func xaGtypContAt3(val any, fr any, rem any, state any, dyn any) any {
	vn := alVecRef(fr, 1)
	btodo := alVecRef(fr, 2)
	bprog := alVecRef(fr, 3)
	cenv := alVecRef(fr, 4)
	bgid := alVecRef(fr, 5)
	rhs0 := alVecRef(fr, 6)
	mset := alVecRef(state, 4)
	pval := xaGtypPrimaryType(val, alHead(dyn))
	btyp := xaGtypBindValType(vn, pval, bgid, mset, alHead(dyn), state)
	nenv := xaVluEnvBindLen(
		vn,
		rhs0,
		cenv,
		mset,
		state,
		alHead(dyn),
		xaGtypEnvPutAlias(vn, btyp, rhs0, cenv, mset, cenv),
	)
	if (btodo == nil) {
		return xaGtypEval(bprog, nenv, rem, state, dyn)
	} else {
		bn := alHead(btodo)
		nvn := alStr(xaMacBndVar(bn))
		nrhs := nth(1, bn)
		return xaGtypEval(
			nrhs,
			nenv,
			alCons([]any{3, nvn, alTail(btodo), bprog, nenv, alTail(dyn), nrhs}, rem),
			state,
			dyn,
		)
	}
}

// `cont-at` kind-7 frame (`cond` arm continuation): joins the just-finished test's result into `tacc` (preserving
// join-synthesized `"ja"` provenance), decides whether the fallthrough is closed, and either runs the next clause or
// finalizes via `xa-gtyp-join-cond-arms`.
// local
func xaGtypContAt7(val any, fr any, rem any, state any, dyn any) any {
	cls := alVecRef(fr, 1)
	oenv := alVecRef(fr, 2)
	arms := alVecRef(fr, 3)
	oexh := alVecRef(fr, 4)
	tacc := alVecRef(fr, 5)
	cl := alHead(cls)
	test := alHead(cl)
	isdef := xaTypCondCatchAllP(test, alHead(oenv), alVecRef(state, 1))
	branch := xaGtypF64TestEnv(test, true, oenv, state, alHead(dyn))
	next := xaGtypF64TestEnv(test, nil, oenv, state, alHead(dyn))
	tenv := func() any { if alTruthy(branch) { return xaGtypIfThenEnv(test, alTail(branch), state, dyn) }; return nil }()
	eenv := func() any { if alTruthy(next) { return xaGtypIfElseEnv(test, alTail(next), state, dyn) }; return nil }()
	tonly := alAnd(branch, func() any { return (alTail(cl) == nil) })
	narms := func() any { if (alTruthy(branch) && (!alTruthy(tonly))) { return alCons(alCons(xaMacMkProgn(alTail(cl)), tenv), arms) }; return arms }()
	strictP := alVecRef(state, 10)
	dt := xaGtypDerefRaw(xaGtypPrimaryType(val, alHead(dyn)), alHead(dyn))
	vt0 := func() any {
		if alTruthy(isdef) {
			return "bool"
		} else if alTruthy(xaGtypJaP(dt)) {
			return xaGtypJaStripNil(dt)
		} else if (pairp(dt) && alEqual(alHead(dt), "?") && pairp(alTail(dt))) {
			return xaGtypDerefRaw(nth(1, dt), alHead(dyn))
		} else {
			return dt
		}
	}()
	jr := func() any { if ((tonly == nil) || ((!alTruthy(isdef)) && alEqual(vt0, "nil"))) { return alCons(tacc, dyn) }; return xaGtypJoin2Strict(tacc, vt0, dyn, strictP) }()
	ntacc := alHead(jr)
	dyn1 := alTail(jr)
	closed := alOr((next == nil), func() any { return isdef })
	exh := alOr(oexh, func() any { return xaGtypCondLocalNeverNilP(test, oenv, state, alHead(dyn1)) })
	if (alTruthy(closed) || (alTail(cls) == nil)) {
		return xaGtypJoinCondArms(
			narms,
			ntacc,
			alOr(closed, func() any { return exh }),
			oenv,
			rem,
			state,
			dyn1,
		)
	} else {
		return xaGtypEvalCond(alTail(cls), eenv, narms, ntacc, rem, state, dyn1, exh)
	}
}

// `cont-at` kind-11 frame (typed `let` binder): checks the rhs type against the declared type `declt`, trying literal
// fit on mismatch; mismatches raise either a capability (`!e` subtyping) or a type error.
// local
func xaGtypContAt11(val any, fr any, rem any, state any, dyn any) any {
	declt := alVecRef(fr, 1)
	oenv := alVecRef(fr, 2)
	cval := xaGtypPrimaryType(val, alHead(dyn))
	if ((declt == nil) || alTruthy(xaGtypEaP(declt))) {
		return xaGtypCont(
			func() any { if (alTruthy(xaGtypEaP(declt)) && (xaGtypDerefRaw(cval, alHead(dyn)) == nil)) { return declt }; return cval }(),
			oenv,
			rem,
			state,
			dyn,
		)
	} else if alEqual(cval, "__err__") {
		return xaGtypCont(declt, oenv, rem, state, dyn)
	} else {
		_bc := xaGtrecChkBinderCast(cval, declt, alHead(dyn), "let binder")
		_nt := xaNtGchkRefined(cval, declt, state, dyn)
		ur0 := xaGtypCompatOne(cval, declt, dyn)
		ur := func() any { if alTruthy(alHead(ur0)) { return ur0 }; return xaGtypLitFit(alVecRef(fr, 3), cval, declt, oenv, state, dyn) }()
		if alTruthy(alHead(ur)) {
			dyn1 := alTail(ur)
			return xaGtypCont(
				func() any { if (stringp(declt) && alTruthy(xaGtypEffEraseBadP(cval, alHead(dyn1)))) { return xaGtypResolveEval(cval, alHead(dyn1), nil) }; return xaGtypResolveEval(declt, alHead(dyn1), nil) }(),
				oenv,
				rem,
				state,
				dyn1,
			)
		} else {
			da := xaGtypDeref(cval, alHead(dyn))
			dk := xaGtypDeref(declt, alHead(dyn))
			if (pairp(da) &&
				alEqual(alHead(da), "fn") &&
				pairp(dk) &&
				alEqual(alHead(dk), "fn") &&
				alEqual(xaListLen(nth(1, da)), xaListLen(nth(1, dk))) &&
				(!(alTruthy(xaGtypEffSubP(xaGtypFnEff(da), xaGtypFnEff(dk)))))) {
				panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": function effect ", alCat(xaGtypFmtEff(xaGtypFnEff(da)), alCat(" exceeds expected ", xaGtypFmtEff(xaGtypFnEff(dk))))))))
			} else {
				_w := xaGtrecRaiseWhy(state, cval, declt, alHead(dyn))
				panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": let binding expected ", alCat(xaGtypFmtEval(declt, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(cval, alHead(dyn), nil)))))))
			}
		}
	}
}

// Evaluates a tail expression in the generic typechecker and checks its result against the declared return type `exp`,
// supporting `(values ...)`, `(? T)` subtyping, `(tuple ...)`, and `(fn ... eff)` sub-effecting.
func xaGtypChkRet(expr any, env any, exp any, state any, dyn any) any {
	er := xaGtypEval(expr, env, nil, state, dyn)
	tr := alHead(er)
	dyn1 := alTail(er)
	_nt := xaNtGchkRefined(tr, exp, state, dyn1)
	if (((exp == nil) || alTruthy(xaGtypEaP(exp))) && (xaGtypEffClaimNegP(tr, alHead(dyn1)) == nil)) {
		return dyn1
	} else {
		dtr := xaGtypDeref(tr, alHead(dyn1))
		dexp := xaGtypDeref(exp, alHead(dyn1))
		strictP := alVecRef(state, 10)
		chkTr := func() any {
			if ((strictP == nil) &&
				pairp(dtr) &&
				alEqual(alHead(dtr), "values") &&
				(xaNthSafe(2, dtr) == nil) &&
				(!(pairp(dexp) && alEqual(alHead(dexp), "values")))) {
				if pairp(nth(1, dtr)) {
					return alHead(nth(1, dtr))
				} else {
					return "nil"
				}
			} else {
				return tr
			}
		}()
		ur0 := xaGtypCompatOne(chkTr, exp, dyn1)
		ur := func() any { if alTruthy(alHead(ur0)) { return ur0 }; return xaGtypLitFit(expr, chkTr, exp, env, state, dyn1) }()
		if alTruthy(alHead(ur)) {
			return alTail(ur)
		} else if (pairp(dtr) &&
			alEqual(alHead(dtr), "fn") &&
			pairp(dexp) &&
			alEqual(alHead(dexp), "fn") &&
			alEqual(xaListLen(nth(1, dtr)), xaListLen(nth(1, dexp))) &&
			(!(alTruthy(xaGtypEffSubP(xaGtypFnEff(dtr), xaGtypFnEff(dexp)))))) {
			panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": function effect ", alCat(xaGtypFmtEff(xaGtypFnEff(dtr)), alCat(" exceeds expected ", xaGtypFmtEff(xaGtypFnEff(dexp))))))))
		} else {
			_w := xaGtrecRaiseWhy(state, tr, exp, alHead(dyn1))
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": return expected ", alCat(xaGtypFmtEval(exp, alHead(dyn1), nil), alCat(", got ", xaGtypFmtEval(tr, alHead(dyn1), nil)))))))
		}
	}
}

// Pushes body expressions onto the generic typecheck stack, forwarding `exp` only to the final tail expression; a
// variable alone as a statement has no effect to check, so only a tail variable is typed (`xa-gtyp-chk-loop`).
func xaGtypChkPushSeq(exprs any, env any, exp any, stk any) any {
	if (exprs == nil) {
		return stk
	} else if (alTail(exprs) == nil) {
		return alCons([]any{alHead(exprs), env, exp}, stk)
	} else if symbolp(alHead(exprs)) {
		return xaGtypChkPushSeq(alTail(exprs), env, exp, stk)
	} else {
		return xaGtypChkPushSeq(alTail(exprs), env, exp, alCons([]any{alHead(exprs), env, nil}, stk))
	}
}

// Evaluates `let`/`let*` initializers in the generic typechecker and extends `cenv` with inferred/generalized types.
func xaGtypChkLetBnds(bnds any, isstar any, oenv any, cenv any, state any, dyn any) any {
	if (bnds == nil) {
		return alCons(cenv, dyn)
	} else {
		b := alHead(bnds)
		vn := alStr(xaMacBndVar(b))
		evalenv := func() any { if alTruthy(isstar) { return cenv }; return oenv }()
		bgid := alTail(dyn)
		er := xaGtypEval(nth(1, b), evalenv, nil, state, dyn)
		tb := xaGtypPrimaryType(alHead(er), alHead(alTail(er)))
		dyn1 := alTail(er)
		tbind := xaGtypBindValType(vn, tb, bgid, alVecRef(state, 4), alHead(dyn1), state)
		nenv := xaVluEnvBindLen(
			vn,
			nth(1, b),
			evalenv,
			alVecRef(state, 4),
			state,
			alHead(dyn1),
			xaGtypEnvPutAlias(vn, tbind, nth(1, b), evalenv, alVecRef(state, 4), cenv),
		)
		return xaGtypChkLetBnds(alTail(bnds), isstar, oenv, nenv, state, dyn1)
	}
}

// Checks the value of a reachable test-only `cond` clause, which is its truthy test (`t` for a catch-all keyword): the
// test's generic type `tt` without a `(? T)` wrapper must fit `exp` (message 18 included, so an `any` test never
// returns as a refined newtype); a `nil`-typed test never takes the clause.
func xaGtypChkTestOnly(tt any, exp any, state any, dyn any) any {
	dt := xaGtypDeref(xaGtypPrimaryType(tt, alHead(dyn)), alHead(dyn))
	if ((exp == nil) || alEqual(dt, "nil") || alEqual(dt, "__err__")) {
		return dyn
	} else {
		vt := func() any { if (pairp(dt) && alEqual(alHead(dt), "?") && pairp(alTail(dt))) { return xaGtypDeref(nth(1, dt), alHead(dyn)) }; return dt }()
		_nt := func() any { if alEqual(vt, "nil") { return true }; return xaNtGchkRefined(vt, exp, state, dyn) }()
		ur := func() any { if alEqual(vt, "nil") { return alCons(true, dyn) }; return xaGtypCompatOne(vt, exp, dyn) }()
		if alTruthy(alHead(ur)) {
			return alTail(ur)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": return expected ", alCat(xaGtypFmtEval(exp, alHead(dyn), nil), alCat(", got ", xaGtypFmtEval(vt, alHead(dyn), nil)))))))
		}
	}
}

// Checks reachable `cond` tests and queues bodies with flow-sensitive `then` and `else` refinements, stopping after a
// catch-all and checking the implicit `nil` fallthrough against `exp` unless a never-`nil` local test (`exh`) closed it.
func xaGtypChkCondCls(cls any, env any, exp any, state any, dyn any, stk any, exh any) any {
	if (cls == nil) {
		return alCons(dyn, func() any { if (alTruthy(exh) || (exp == nil)) { return stk }; return alCons([]any{nil, env, exp}, stk) }())
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaGtypChkCondCls(alTail(cls), env, exp, state, dyn, stk, exh)
		} else {
			test := alHead(cl)
			er := xaGtypEval(test, env, nil, state, dyn)
			dyn0 := alTail(er)
			isdef := xaTypCondCatchAllP(test, alHead(env), alVecRef(state, 1))
			branch := xaGtypF64TestEnv(test, true, env, state, alHead(dyn0))
			next := xaGtypF64TestEnv(test, nil, env, state, alHead(dyn0))
			tenv := func() any { if alTruthy(branch) { return xaGtypIfThenEnv(test, alTail(branch), state, dyn0) }; return nil }()
			eenv := func() any { if alTruthy(next) { return xaGtypIfElseEnv(test, alTail(next), state, dyn0) }; return nil }()
			tonly := alAnd(branch, func() any { return (alTail(cl) == nil) })
			dyn1 := func() any {
				if alTruthy(tonly) {
					return xaGtypChkTestOnly(
						func() any { if alTruthy(isdef) { return "bool" }; return alHead(er) }(),
						exp,
						state,
						dyn0,
					)
				} else {
					return dyn0
				}
			}()
			s1 := func() any { if (alTruthy(branch) && (!alTruthy(tonly))) { return xaGtypChkPushSeq(alTail(cl), tenv, exp, stk) }; return stk }()
			if ((next == nil) || alTruthy(isdef)) {
				return alCons(dyn1, s1)
			} else {
				return xaGtypChkCondCls(
					alTail(cls),
					eenv,
					exp,
					state,
					dyn1,
					s1,
					alOr(exh, func() any { return xaGtypCondLocalNeverNilP(test, env, state, alHead(dyn1)) }),
				)
			}
		}
	}
}

// Pushes element-wise `(expr env expected_slot)` items onto the check stack for bidirectional `(vec ...)` vs `(tuple ...)` checks.
func xaGtypChkPushTupleElems(args any, es any, env any, stk any) any {
	if ((args == nil) || (es == nil)) {
		return stk
	} else {
		return xaGtypChkPushTupleElems(
			alTail(args),
			alTail(es),
			env,
			alCons([]any{alHead(args), env, alHead(es)}, stk),
		)
	}
}

// Queues `case` clause bodies onto the generic typecheck stack under each arm's ADT-refined environment,
// checking implicit `nil` fallthrough against `exp` when no `else`/`t` default arm is present.
func xaGtypChkCaseCls(scrut any, cls any, hasdef any, env any, exp any, state any, dyn any, stk any) any {
	if (cls == nil) {
		if (alTruthy(hasdef) || (exp == nil)) {
			return stk
		} else {
			return alCons([]any{nil, env, exp}, stk)
		}
	} else {
		cl := alHead(cls)
		if (pairp(cl) == nil) {
			return xaGtypChkCaseCls(scrut, alTail(cls), hasdef, env, exp, state, dyn, stk)
		} else {
			nd := alOr(
				hasdef,
				func() any {
					return alAnd(pairp(alTail(cl)), func() any { return xaCaseIsDefHeadP(alHead(cl)) })
				},
			)
			aenv := xaGtypCaseArmEnv(scrut, cl, env, state, dyn)
			s1 := func() any { if (alTail(cl) == nil) { return func() any { if (exp == nil) { return stk }; return alCons([]any{nil, aenv, exp}, stk) }() }; return xaGtypChkPushSeq(alTail(cl), aenv, exp, stk) }()
			return xaGtypChkCaseCls(scrut, alTail(cls), nd, env, exp, state, dyn, s1)
		}
	}
}

// Pushes every expression in `xs` onto the generic typecheck stack with expected type `nil` (`any`).
func xaGtypChkPushAnyList(xs any, env any, stk any) any {
	if (xs == nil) {
		return stk
	} else {
		return xaGtypChkPushAnyList(alTail(xs), env, alCons([]any{alHead(xs), env, nil}, stk))
	}
}

// Explicit-stack bidirectional generic typechecker enforcing polymorphic argument, `let*`, `mv-let`, `lambda`,
// `(tuple ...)`, `case`, `cond`, `if`, and return constraints.
func xaGtypChkLoop(stk any, state any, dyn any) any {
	if (stk == nil) {
		return dyn
	} else {
		item := alHead(stk)
		rem := alTail(stk)
		expr := alHead(item)
		env := nth(1, item)
		exp := nth(2, item)
		if (pairp(expr) == nil) {
			if ((exp == nil) && (alVecRef(state, 8) == nil) && (symbolp(expr) == nil)) {
				return xaGtypChkLoop(rem, state, dyn)
			} else {
				return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
			}
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if (symbolp(hd) == nil) {
				return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
			} else {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("quote"):
					if ((exp == nil) && (alVecRef(state, 8) == nil)) {
						return xaGtypChkLoop(rem, state, dyn)
					} else {
						return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
					}
				case alSym("lambda"):
					cl := xaGtypChkLambdaArm(args, expr, env, exp, rem, state, dyn)
					return xaGtypChkLoop(alHead(cl), state, alTail(cl))
				case alSym("vec"):
					cv := xaGtypChkVecArm(args, expr, env, exp, rem, state, dyn)
					return xaGtypChkLoop(alHead(cv), state, alTail(cv))
				case alSym("list"):
					if ((exp == nil) &&
						(alVecRef(state, 8) == nil) &&
						(alVecRef(state, 10) == nil) &&
						(xaAvlGet("list", alHead(env)) == nil) &&
						(xaSbGet("list", alVecRef(state, 1)) == nil)) {
						return xaGtypChkLoop(xaGtypChkPushAnyList(args, env, rem), state, dyn)
					} else {
						return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
					}
				case alSym("cons"):
					if ((exp == nil) &&
						(alVecRef(state, 8) == nil) &&
						(alVecRef(state, 10) == nil) &&
						pairp(args) &&
						pairp(alTail(args)) &&
						(alTail(alTail(args)) == nil) &&
						(xaAvlGet("cons", alHead(env)) == nil) &&
						(xaSbGet("cons", alVecRef(state, 1)) == nil)) {
						return xaGtypChkLoop(
							alCons([]any{alHead(args), env, nil}, alCons([]any{nth(1, args), env, nil}, rem)),
							state,
							dyn,
						)
					} else {
						return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
					}
				case alSym("values"):
					if ((exp == nil) && (alVecRef(state, 8) == nil) && (alVecRef(state, 10) == nil)) {
						return xaGtypChkLoop(xaGtypChkPushAnyList(args, env, rem), state, dyn)
					} else {
						dexp := func() any { if (exp == nil) { return nil }; return xaGtypDeref(exp, alHead(dyn)) }()
						if (pairp(dexp) &&
							alEqual(alHead(dexp), "values") &&
							alEqual(xaListLen(args), xaListLen(nth(1, dexp)))) {
							return xaGtypChkLoop(xaGtypChkPushTupleElems(args, nth(1, dexp), env, rem), state, dyn)
						} else {
							return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
						}
					}
				case alSym("error"):
					if ((xaSbHasP("error", alHead(env)) == nil) && (xaSbGet("error", alVecRef(state, 1)) == nil)) {
						return xaGtypChkLoop(rem, state, alTail(xaGtypEval(expr, env, nil, state, dyn)))
					} else {
						return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
					}
				case alSym("progn"), alSym("with-arena"):
					return xaGtypChkLoop(xaGtypChkPushSeq(args, env, exp, rem), state, dyn)
				case alSym("let"), alSym("let*"):
					lr := xaGtypChkLetBnds(alHead(args), alEq(hd, alSym("let*")), env, env, state, dyn)
					return xaGtypChkLoop(xaGtypChkPushSeq(alTail(args), alHead(lr), exp, rem), state, alTail(lr))
				case alSym("mv-let"):
					pr := xaGtypEval(nth(1, args), env, nil, state, dyn)
					br := xaGtypBindMvlet(alHead(args), alHead(pr), env, state, alTail(pr))
					return xaGtypChkLoop(xaGtypChkPushSeq(alTail(alTail(args)), alHead(br), exp, rem), state, alTail(br))
				case alSym("if"):
					ci := xaGtypChkIfArm(args, env, exp, rem, state, dyn)
					return xaGtypChkLoop(alHead(ci), state, alTail(ci))
				case alSym("cond"):
					cr := xaGtypChkCondCls(args, env, exp, state, dyn, rem, nil)
					return xaGtypChkLoop(alTail(cr), state, alHead(cr))
				case alSym("case"):
					_lchk := func() any {
						if (pairp(args) &&
							pairp(alTail(args)) &&
							pairp(alHead(args)) &&
							alEqual(alHead(alHead(args)), alSym("if"))) {
							return xaMtyChkLegacyCase(alHead(args), alTail(args), env, state, dyn)
						} else {
							return true
						}
					}()
					sr := func() any { if pairp(args) { return xaGtypEval(alHead(args), env, nil, state, dyn) }; return alCons(nil, dyn) }()
					dyn1 := alTail(sr)
					s1 := func() any {
						if pairp(alTail(args)) {
							return xaGtypChkCaseCls(
								alHead(args),
								alTail(args),
								xaSymCaseChkGen(alHead(args), xaGtypDeref(alHead(sr), alHead(dyn1)), alTail(args), nil),
								env,
								exp,
								state,
								dyn1,
								rem,
							)
						} else if (exp == nil) {
							return rem
						} else {
							return alCons([]any{nil, env, exp}, rem)
						}
					}()
					return xaGtypChkLoop(s1, state, dyn1)
				case alSym("or"), alSym("and"):
					if (pairp(args) &&
						(alEq(hd, alSym("or")) || (alTail(args) == nil)) &&
						alTruthy(xaGtypFnExpP(exp, dyn))) {
						if alEq(hd, alSym("or")) {
							return xaGtypChkLoop(xaGtypChkPushAll(args, env, exp, rem), state, dyn)
						} else {
							return xaGtypChkLoop(xaGtypChkPushSeq(args, env, exp, rem), state, dyn)
						}
					} else {
						return xaGtypChkLoop(rem, state, xaGtypChkRet(expr, env, exp, state, dyn))
					}
				default:
					ce := xaGtypChkElseArm(hd, args, expr, env, exp, rem, state, dyn)
					return xaGtypChkLoop(alHead(ce), state, alTail(ce))
				}
			}
		}
	}
}

// `chk-loop` `lambda` arm: binds the lambda's parameters against the expected function type `(fn ...)`, validates its
// declared return and effect (`!e <= expected`), and queues the body under the expected return type.
// local
func xaGtypChkLambdaArm(args any, expr any, env any, exp any, rem any, state any, dyn any) any {
	dexp := xaGtypUnwrapOpt(exp, alHead(dyn))
	if (pairp(dexp) && alEqual(alHead(dexp), "fn") && pairp(args)) {
		lh := xaParseLambdaHdr(args)
		rawps := nth(0, lh)
		hasret := nth(2, lh)
		rawret := nth(3, lh)
		lbody := nth(4, lh)
		fps := nth(1, dexp)
		fret := nth(2, dexp)
		deff := xaGtypFnEff(dexp)
		if (!(alEqual(xaListLen(rawps), xaListLen(fps)))) {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": return expected ", alCat(xaGtypFmtEval(dexp, alHead(dyn), nil), alCat(", got ", alCat(alStr(xaListLen(rawps)), "-arg lambda")))))))
		} else {
			br := xaGtypBindLamExpected(rawps, fps, env, state, dyn)
			nenv := alHead(br)
			dyn0 := alTail(br)
			leff := xaGtypLamEffBody(lbody, nenv, state, alHead(dyn0))
			_efchk := func() any { if ((!(deff == nil)) && (!(alTruthy(xaGtypEffSubP(leff, deff))))) { return func() any { panic(alCat("Capability error in ", alCat(alVecRef(state, 0), alCat(": function effect ", alCat(xaGtypFmtEff(leff), alCat(" exceeds expected ", xaGtypFmtEff(deff))))))) }() }; return true }()
			if alTruthy(hasret) {
				_rv := xaGtypValidateBodyType(rawret, state)
				dret := xaGtypRawEval(rawret, alVecRef(state, 7), alVecRef(state, 3), nil)
				ur := func() any { if (fret == nil) { return alCons(true, dyn0) }; return xaGtypUnifyOne(dret, fret, dyn0) }()
				if alTruthy(alHead(ur)) {
					return alCons(xaGtypChkPushSeq(lbody, nenv, dret, rem), alTail(ur))
				} else {
					panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": return expected ", alCat(xaGtypFmtEval(fret, alHead(dyn0), nil), alCat(", got ", xaGtypFmtEval(dret, alHead(dyn0), nil)))))))
				}
			} else {
				return alCons(xaGtypChkPushSeq(lbody, nenv, fret, rem), dyn0)
			}
		}
	} else {
		return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
	}
}

// `chk-loop` `vec` arm: under an unrestricted `vec` builtin, queues each element unconstrained in untyped positions
// and against each slot of a `(tuple ...)` expectation, otherwise falls back to a normal return check.
// local
func xaGtypChkVecArm(args any, expr any, env any, exp any, rem any, state any, dyn any) any {
	if ((exp == nil) &&
		(alVecRef(state, 8) == nil) &&
		(alVecRef(state, 10) == nil) &&
		(xaAvlGet("vec", alHead(env)) == nil) &&
		(xaSbGet("vec", alVecRef(state, 1)) == nil)) {
		return alCons(xaGtypChkPushAnyList(args, env, rem), dyn)
	} else if ((!(exp == nil)) &&
		(xaAvlGet("vec", alHead(env)) == nil) &&
		(xaSbGet("vec", alVecRef(state, 1)) == nil) &&
		alTruthy(func() any {
			dexp := xaGtypUnwrapOpt(exp, alHead(dyn))
			return (pairp(dexp) && alEqual(alHead(dexp), "g") && alEqual(nth(1, dexp), "tuple"))
		}())) {
		dexp := xaGtypUnwrapOpt(exp, alHead(dyn))
		es := nth(2, dexp)
		if alEqual(xaListLen(args), xaListLen(es)) {
			return alCons(xaGtypChkPushTupleElems(args, es, env, rem), dyn)
		} else {
			panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": return expected ", alCat(xaGtypFmtEval(dexp, alHead(dyn), nil), alCat(", got ", alCat(alStr(xaListLen(args)), "-element vec")))))))
		}
	} else {
		return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
	}
}

// `chk-loop` `if` arm: evaluates the test to update `dyn`, then queues each live branch under the test's flow-sensitive
// `then`/`else` refinement.
// local
func xaGtypChkIfArm(args any, env any, exp any, rem any, state any, dyn any) any {
	dyn1 := func() any { if pairp(args) { return alTail(xaGtypEval(alHead(args), env, nil, state, dyn)) }; return dyn }()
	yes := func() any { if pairp(args) { return xaGtypF64TestEnv(alHead(args), true, env, state, alHead(dyn1)) }; return alCons(true, env) }()
	no := func() any { if pairp(args) { return xaGtypF64TestEnv(alHead(args), nil, env, state, alHead(dyn1)) }; return alCons(true, env) }()
	tenv := func() any {
		if (alTruthy(yes) && pairp(args)) {
			return xaGtypIfThenEnv(alHead(args), alTail(yes), state, dyn1)
		} else if alTruthy(yes) {
			return alTail(yes)
		} else {
			return env
		}
	}()
	eenv := func() any {
		if (alTruthy(no) && pairp(args)) {
			return xaGtypIfElseEnv(alHead(args), alTail(no), state, dyn1)
		} else if alTruthy(no) {
			return alTail(no)
		} else {
			return env
		}
	}()
	s1 := func() any {
		if alTruthy(no) {
			return alCons([]any{
				func() any { if pairp(alTail(alTail(args))) { return nth(2, args) }; return nil }(),
				eenv,
				exp,
			}, rem)
		} else {
			return rem
		}
	}()
	s2 := func() any { if (alTruthy(yes) && pairp(alTail(args))) { return alCons([]any{nth(1, args), tenv, exp}, s1) }; return s1 }()
	return alCons(s2, dyn1)
}

// `chk-loop` `(else)` arm: treats privileged `__xa_*` builtins (`__xa_vec_lit`, `__xa_contract_fail`, `__xa_b_error`,
// `__xa_uniq`) specially and otherwise falls back to a normal return check.
// local
func xaGtypChkElseArm(hd any, args any, expr any, env any, exp any, rem any, state any, dyn any) any {
	hn := alStr(hd)
	if ((alLen(hn) > 0) && (alAt(hn, 0) == 95)) {
		if alEqual(hn, "__xa_vec_lit") {
			if ((exp == nil) && (alVecRef(state, 8) == nil)) {
				return alCons(rem, dyn)
			} else {
				return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
			}
		} else if (alEqual(hn, "__xa_contract_fail") || alEqual(hn, "__xa_b_error")) {
			return alCons(rem, alTail(xaGtypEval(expr, env, nil, state, dyn)))
		} else if alEqual(hn, "__xa_uniq") {
			mspec := xaMtyMarkerSpec(args)
			if (pairp(mspec) && alEqual(alStr(alHead(mspec)), "__xa_mexh") && pairp(alTail(args))) {
				r := xaMtySync(nth(1, mspec), env, state, dyn)
				_a := xaMtyAnalyze(alHead(r), nth(2, mspec), nth(3, mspec), xaMtyCx(state, alTail(r)))
				return alCons(alCons([]any{nth(1, args), env, exp}, rem), alTail(r))
			} else if (pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
				return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
			} else {
				return alCons(func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), env, exp}, rem) }; return rem }(), dyn)
			}
		} else {
			return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
		}
	} else {
		return alCons(rem, xaGtypChkRet(expr, env, exp, state, dyn))
	}
}

// Tests whether the expectation is a function type for bidirectional checking of short-circuit operands.
func xaGtypFnExpP(exp any, dyn any) any {
	d := xaGtypDeref(exp, alHead(dyn))
	return (pairp(d) && alEqual(alHead(d), "fn"))
}

// Pushes `or` operands onto the check stack when expecting a function type `exp`: non-last operands may
// produce `nil` (checked against `(? exp)`), while the final operand must satisfy `exp` directly.
func xaGtypChkPushAll(xs any, env any, exp any, rem any) any {
	if (pairp(xs) == nil) {
		return rem
	} else if (alTail(xs) == nil) {
		return alCons([]any{alHead(xs), env, exp}, rem)
	} else if (alHead(xs) == nil) {
		return xaGtypChkPushAll(alTail(xs), env, exp, rem)
	} else {
		return xaGtypChkPushAll(alTail(xs), env, exp, alCons([]any{alHead(xs), env, xaGtypMkOpt(exp)}, rem))
	}
}

// Sentinel `grtbl` entry for a function whose inferred return type a later round contradicted: it reads as `any`
// everywhere and is sticky, so polymorphic recursion can neither keep the stale round-1 type nor oscillate back to it.
func xaGtypWidenedP(gr any) any {
	return alEqual(gr, "__any__")
}

// Explicit-stack structural equality of two inferred types up to a consistent bijective renaming of `"uv"` variables
// (fresh ids differ between inference rounds), used to detect the fixed point of `xa-gtyp-infer-fix`.
func xaGtypAlphaEqLoop(stk any, m1 any, m2 any) any {
	if (stk == nil) {
		return true
	} else {
		pr := alHead(stk)
		a := alHead(pr)
		b := alTail(pr)
		rem := alTail(stk)
		if (pairp(a) &&
			pairp(b) &&
			alEqual(alHead(a), "uv") &&
			alEqual(alHead(b), "uv") &&
			pairp(alTail(a)) &&
			pairp(alTail(b))) {
			ka := alStr(nth(1, a))
			kb := alStr(nth(1, b))
			ha := xaAvlGet(ka, m1)
			hb := xaAvlGet(kb, m2)
			if ((ha == nil) && (hb == nil)) {
				return xaGtypAlphaEqLoop(rem, xaAvlPut(ka, kb, m1), xaAvlPut(kb, ka, m2))
			} else if ((!(ha == nil)) && (!(hb == nil)) && alEqual(alTail(ha), kb) && alEqual(alTail(hb), ka)) {
				return xaGtypAlphaEqLoop(rem, m1, m2)
			} else {
				return nil
			}
		} else if (pairp(a) && pairp(b)) {
			return xaGtypAlphaEqLoop(
				alCons(alCons(alHead(a), alHead(b)), alCons(alCons(alTail(a), alTail(b)), rem)),
				m1,
				m2,
			)
		} else if (pairp(a) || pairp(b)) {
			return nil
		} else if alEqual(a, b) {
			return xaGtypAlphaEqLoop(rem, m1, m2)
		} else {
			return nil
		}
	}
}

// Tests whether a function last inferred at stamp `s` (`nil`: never) read a callee entry that changed after it: some
// callee in `cs` has a change stamp in `ctm` later than `s`.
func xaGtypStaleP(cs any, ctm any, s any) any {
	if (s == nil) {
		return true
	} else if (cs == nil) {
		return nil
	} else {
		c := alGet(ctm, alHead(cs))
		if ((!(c == nil)) && (c > s)) {
			return true
		} else {
			return xaGtypStaleP(alTail(cs), ctm, s)
		}
	}
}

// Runs one inter-procedural generic return-type inference pass over functions without explicit return annotations,
// returning `(grtbl w changed clk itm ctm)`: an entry contradicted by this round (now `any`/bottom), or a self-recursive
// function whose new type is not a fixed point of its own body (polymorphic recursion), is widened to the sticky
// `"__any__"` sentinel; `changed` lists the names whose entry was added, altered (modulo uv renaming), or widened.
// With a work budget `wlim` (Tier-1 sandbox) the work clock `w` carries over between functions. Each inference is
// stamped from clock `clk` in `itm` and each entry change in `ctm`; unless `full`, a function none of whose `deps`
// callees changed after its last stamp is skipped, since re-inferring it from identical inputs yields an alpha-equal
// type (its own entry is settled by the self-recursion re-check), so `grtbl` and `changed` match a full round.
func xaGtypInferRound(names any, funs any, ft2 any, st0 any, hasGen any, msets any, selfs any, grtbl any, wlim any, w any, chg any, full any, deps any, clk any, itm any, ctm any) any {
	if (names == nil) {
		return []any{grtbl, w, chg, clk, itm, ctm}
	} else {
		fn := alHead(names)
		old := xaSbGetVal(fn, grtbl)
		if (alTruthy(xaGtypWidenedP(old)) ||
			((full == nil) && (xaGtypStaleP(alGet(deps, fn), ctm, alGet(itm, fn)) == nil))) {
			return xaGtypInferRound(
				alTail(names),
				funs,
				ft2,
				st0,
				hasGen,
				msets,
				selfs,
				grtbl,
				wlim,
				w,
				chg,
				full,
				deps,
				clk,
				itm,
				ctm,
			)
		} else {
			frec := alGet(funs, fn)
			params := nth(2, frec)
			body := nth(3, frec)
			midx := func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfn-mono", st0) }; return nil }()
			mono := func() any { if (midx == nil) { return nil }; return alGet(midx, fn) }()
			fnidx := func() any { if (mono == nil) { return xaSbGetVal(" ?ft2-norm", st0) }; return nil }()
			fnent := func() any { if (fnidx == nil) { return nil }; return alGet(fnidx, fn) }()
			sktmap := func() any {
				if (!(mono == nil)) {
					return nil
				} else if (hasGen == nil) {
					return nil
				} else {
					tpidx := xaSbGetVal(" ?gfntp-index", st0)
					fntps := func() any { if (tpidx == nil) { return nil }; return alGet(tpidx, fn) }()
					if (fntps == nil) {
						return nil
					} else {
						return xaGtypSkolemTmap(fntps, nil)
					}
				}
			}()
			ptypes0 := func() any {
				if (!(mono == nil)) {
					return alAt(mono, 1)
				} else if (!(fnent == nil)) {
					return alAt(fnent, 1)
				} else {
					gidx := func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfn-index", st0) }; return nil }()
					ghit := func() any { if (gidx == nil) { return nil }; return alGet(gidx, fn) }()
					if (ghit == nil) {
						fhit := xaSbGetVal(fn, ft2)
						if (fhit == nil) {
							return nil
						} else {
							return xaGtypNormList(alHead(fhit), nil)
						}
					} else {
						return xaGtypRawList(alHead(ghit), sktmap, st0, nil)
					}
				}
			}()
			ptypes := xaRestFixPtypes(fn, st0, ptypes0)
			mset := alGet(msets, fn)
			r1 := xaGtypInferOne(fn, params, body, ptypes, sktmap, funs, ft2, st0, mset, grtbl, wlim, w)
			inf1 := alHead(r1)
			good := ((!(inf1 == nil)) && (!(alEqual(inf1, "__err__"))))
			fresh := alAnd(
				good,
				func() any {
					return ((old == nil) || (xaGtypAlphaEqLoop([]any{alCons(old, inf1)}, nil, nil) == nil))
				},
			)
			selfr := alAnd(fresh, func() any { return xaSbHasP(fn, selfs) })
			r2 := func() any {
				if alTruthy(selfr) {
					return xaGtypInferOne(
						fn,
						params,
						body,
						ptypes,
						sktmap,
						funs,
						ft2,
						st0,
						mset,
						xaSbPut(fn, inf1, grtbl),
						wlim,
						alTail(r1),
					)
				} else {
					return r1
				}
			}()
			w1 := alTail(r2)
			inf := func() any { if (alTruthy(selfr) && (xaGtypAlphaEqLoop([]any{alCons(inf1, alHead(r2))}, nil, nil) == nil)) { return "__any__" }; return inf1 }()
			itm1 := alPut(itm, fn, clk)
			clk1 := alWrap((clk + 1))
			if (good == nil) {
				if (old == nil) {
					return xaGtypInferRound(
						alTail(names),
						funs,
						ft2,
						st0,
						hasGen,
						msets,
						selfs,
						grtbl,
						wlim,
						w1,
						chg,
						full,
						deps,
						clk1,
						itm1,
						ctm,
					)
				} else {
					return xaGtypInferRound(
						alTail(names),
						funs,
						ft2,
						st0,
						hasGen,
						msets,
						selfs,
						xaSbPut(fn, "__any__", grtbl),
						wlim,
						w1,
						alCons(fn, chg),
						full,
						deps,
						clk1,
						itm1,
						alPut(ctm, fn, clk),
					)
				}
			} else if (fresh == nil) {
				return xaGtypInferRound(
					alTail(names),
					funs,
					ft2,
					st0,
					hasGen,
					msets,
					selfs,
					grtbl,
					wlim,
					w1,
					chg,
					full,
					deps,
					clk1,
					itm1,
					ctm,
				)
			} else {
				return xaGtypInferRound(
					alTail(names),
					funs,
					ft2,
					st0,
					hasGen,
					msets,
					selfs,
					xaSbPut(fn, inf, grtbl),
					wlim,
					w1,
					alCons(fn, chg),
					full,
					deps,
					clk1,
					itm1,
					alPut(ctm, fn, clk),
				)
			}
		}
	}
}

// Evaluates one function body for return-type inference against `grtbl`, returning `(inferred-type . w)`
// (an inferred `fn` type with no concrete part collapses to bare `"fn"`).
func xaGtypInferOne(fn any, params any, body any, ptypes any, sktmap any, funs any, ft2 any, st0 any, mset any, grtbl any, wlim any, w any) any {
	env0 := xaGtypEnvBindParams(params, ptypes, alCons(nil, nil))
	state := xaGtypMakeState(fn, funs, ft2, st0, mset, grtbl, true, sktmap, wlim)
	er := xaGtypEval(
		xaTypLastExpr(body),
		env0,
		nil,
		state,
		xaVluWithFacts(xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w)), ptypes, nil),
	)
	w1 := func() any { if (wlim == nil) { return w }; return alTail(alTail(er)) }()
	inf0 := xaGtypResolveEval(alHead(er), alHead(alTail(er)), nil)
	inf := func() any {
		if (pairp(inf0) &&
			alEqual(alHead(inf0), "fn") &&
			(xaGtypFnHasConcreteP(inf0, alHead(alTail(er))) == nil)) {
			return "fn"
		} else if (alEqual(inf0, "nil") || (pairp(inf0) && alEqual(alHead(inf0), "?"))) {
			return nil
		} else {
			return xaGtypWidenInfOpt(inf0)
		}
	}()
	return alCons(inf, w1)
}

// Builds a symbol-keyed copy of `nset` mapping exact and lowercased symbols to canonical function names via `!map`.
// !unique: acc: !map, -> !map
func xaGtypNameSymSet(names any, nset any, acc map[any]any) map[any]any {
	if (names == nil) {
		return acc
	} else {
		fn := alHead(names)
		low := stringDowncase(alStr(fn))
		canon := alGet(nset, low)
		var a1 map[any]any = alPut(acc, alSym(fn), canon) // !unique
		return xaGtypNameSymSet(
			alTail(names),
			nset,
			func() any { if alEqual(low, fn) { return a1 }; return alPut(a1, alSym(low), canon) }(),
		)
	}
}

// Keeps the original case-insensitive vertex mapping, including collisions with declared functions.
// !unique: acc: !map, -> !map
func xaGtypNameSet(names any, acc map[any]any) map[any]any {
	if (names == nil) {
		return acc
	} else {
		return xaGtypNameSet(alTail(names), alPut(acc, stringDowncase(alStr(alHead(names))), alHead(names)))
	}
}

// Indexes bodies that participate in inference; declared returns and empty bodies have no inference step.
func xaGtypInferNames(names any, funs any, st0 any, hasGen any, acc any) any {
	return xaGtypInferNamesIdx(
		names,
		funs,
		func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfn-index", st0) }; return nil }(),
		acc,
	)
}

// Indexed worker for `xa-gtyp-infer-names` reading raw return annotations from `" ?gfn-index"`.
func xaGtypInferNamesIdx(names any, funs any, gidx any, acc any) any {
	if (names == nil) {
		return reverse(acc)
	} else {
		fn := alHead(names)
		body := nth(3, alGet(funs, fn))
		rawret := func() any { if (gidx == nil) { return nil }; return alTail(alGet(gidx, fn)) }()
		return xaGtypInferNamesIdx(
			alTail(names),
			funs,
			gidx,
			func() any { if (alTruthy(body) && (rawret == nil)) { return alCons(fn, acc) }; return acc }(),
		)
	}
}

// Advance fused call-graph builder to the next non-empty function body in `ns`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
func xaGtypCgNext(ns any, nset any, funs any, fid int64, nsym map[any]any, seen map[any]any, deps map[any]any, selfs map[any]any) any {
	if (ns == nil) {
		return alCons(deps, selfs)
	} else {
		fn := alHead(ns)
		body := nth(3, alGet(funs, fn))
		if (body == nil) {
			return xaGtypCgNext(alTail(ns), nset, funs, fid, nsym, seen, deps, selfs)
		} else {
			low := stringDowncase(fn)
			return xaGtypCgWalk(
				body,
				nil,
				[]any{alTail(ns), nset, funs, fn, low, alSym(fn), alSym(low)},
				fid,
				nil,
				nil,
				nsym,
				seen,
				deps,
				selfs,
			)
		}
	}
}

// Fused body-callee walker across all functions: caches non-function symbol misses as `0` in `!map` `nsym` across the
// module (eliminating repeated `str`/`xa-str-has-upper-p` scans) and reuses one epoch-stamped `!map` `seen`.
// local
// !unique: nsym: !map, seen: !map, deps: !map, selfs: !map
func xaGtypCgWalk(x any, stk any, info any, fid int64, acc any, selfr any, nsym map[any]any, seen map[any]any, deps map[any]any, selfs map[any]any) any {
	hasTail := pairp(x)
	hd := func() any { if alTruthy(hasTail) { return alHead(x) }; return x }()
	tl := func() any { if alTruthy(hasTail) { return alTail(x) }; return nil }()
	if (alTruthy(hasTail) && pairp(hd)) {
		return xaGtypCgWalk(
			hd,
			func() any { if (tl == nil) { return stk }; return alCons(tl, stk) }(),
			info,
			fid,
			acc,
			selfr,
			nsym,
			seen,
			deps,
			selfs,
		)
	} else if (symbolp(hd) && (!(hd == nil))) {
		if (alEq(hd, alVecRef(info, 5)) || alEq(hd, alVecRef(info, 6))) {
			if alTruthy(tl) {
				return xaGtypCgWalk(tl, stk, info, fid, acc, true, nsym, seen, deps, selfs)
			} else if (stk == nil) {
				fn := alVecRef(info, 3)
				return xaGtypCgNext(
					alVecRef(info, 0),
					alVecRef(info, 1),
					alVecRef(info, 2),
					alWrap((fid + 1)),
					nsym,
					seen,
					func() any { if alTruthy(acc) { return alPut(deps, fn, acc) }; return deps }(),
					alPut(selfs, fn, true),
				)
			} else {
				return xaGtypCgWalk(alHead(stk), alTail(stk), info, fid, acc, true, nsym, seen, deps, selfs)
			}
		} else {
			r0 := alGet(nsym, hd)
			if alEq(r0, 0) {
				if alTruthy(tl) {
					return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
				} else if (stk == nil) {
					fn := alVecRef(info, 3)
					return xaGtypCgNext(
						alVecRef(info, 0),
						alVecRef(info, 1),
						alVecRef(info, 2),
						alWrap((fid + 1)),
						nsym,
						seen,
						func() any { if alTruthy(acc) { return alPut(deps, fn, acc) }; return deps }(),
						func() any { if alTruthy(selfr) { return alPut(selfs, fn, true) }; return selfs }(),
					)
				} else {
					return xaGtypCgWalk(alHead(stk), alTail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)
				}
			} else if (!(r0 == nil)) {
				add := (!(alEqual(alGet(seen, r0), fid)))
				a1 := func() any { if alTruthy(add) { return alCons(r0, acc) }; return acc }()
				if alTruthy(tl) {
					return xaGtypCgWalk(
						tl,
						stk,
						info,
						fid,
						a1,
						selfr,
						nsym,
						func() any { if alTruthy(add) { return alPut(seen, r0, fid) }; return seen }(),
						deps,
						selfs,
					)
				} else if (stk == nil) {
					fn := alVecRef(info, 3)
					return xaGtypCgNext(
						alVecRef(info, 0),
						alVecRef(info, 1),
						alVecRef(info, 2),
						alWrap((fid + 1)),
						nsym,
						func() any { if alTruthy(add) { return alPut(seen, r0, fid) }; return seen }(),
						func() any { if alTruthy(a1) { return alPut(deps, fn, a1) }; return deps }(),
						func() any { if alTruthy(selfr) { return alPut(selfs, fn, true) }; return selfs }(),
					)
				} else {
					return xaGtypCgWalk(
						alHead(stk),
						alTail(stk),
						info,
						fid,
						a1,
						selfr,
						nsym,
						func() any { if alTruthy(add) { return alPut(seen, r0, fid) }; return seen }(),
						deps,
						selfs,
					)
				}
			} else {
				s := alStr(hd)
				slen := alLen(s)
				if alTruthy(xaStrHasUpperP(s, 0, slen)) {
					k := stringDowncase(s)
					isSelf := alEqual(k, alVecRef(info, 4))
					r := alAnd((!alTruthy(isSelf)), func() any { return alGet(alVecRef(info, 1), k) })
					add := alAnd(r, func() any { return (!(alEqual(alGet(seen, r), fid))) })
					a1 := func() any { if alTruthy(add) { return alCons(r, acc) }; return acc }()
					s1 := alOr(selfr, func() any { return isSelf })
					if alTruthy(tl) {
						return xaGtypCgWalk(
							tl,
							stk,
							info,
							fid,
							a1,
							s1,
							func() any { if (alTruthy(isSelf) || alTruthy(r)) { return nsym }; return alPut(nsym, hd, 0) }(),
							func() any { if alTruthy(add) { return alPut(seen, r, fid) }; return seen }(),
							deps,
							selfs,
						)
					} else if (stk == nil) {
						fn := alVecRef(info, 3)
						return xaGtypCgNext(
							alVecRef(info, 0),
							alVecRef(info, 1),
							alVecRef(info, 2),
							alWrap((fid + 1)),
							func() any { if (alTruthy(isSelf) || alTruthy(r)) { return nsym }; return alPut(nsym, hd, 0) }(),
							func() any { if alTruthy(add) { return alPut(seen, r, fid) }; return seen }(),
							func() any { if alTruthy(a1) { return alPut(deps, fn, a1) }; return deps }(),
							func() any { if alTruthy(s1) { return alPut(selfs, fn, true) }; return selfs }(),
						)
					} else {
						return xaGtypCgWalk(
							alHead(stk),
							alTail(stk),
							info,
							fid,
							a1,
							s1,
							func() any { if (alTruthy(isSelf) || alTruthy(r)) { return nsym }; return alPut(nsym, hd, 0) }(),
							func() any { if alTruthy(add) { return alPut(seen, r, fid) }; return seen }(),
							deps,
							selfs,
						)
					}
				} else if alTruthy(tl) {
					return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, alPut(nsym, hd, 0), seen, deps, selfs)
				} else if (stk == nil) {
					fn := alVecRef(info, 3)
					return xaGtypCgNext(
						alVecRef(info, 0),
						alVecRef(info, 1),
						alVecRef(info, 2),
						alWrap((fid + 1)),
						alPut(nsym, hd, 0),
						seen,
						func() any { if alTruthy(acc) { return alPut(deps, fn, acc) }; return deps }(),
						func() any { if alTruthy(selfr) { return alPut(selfs, fn, true) }; return selfs }(),
					)
				} else {
					return xaGtypCgWalk(
						alHead(stk),
						alTail(stk),
						info,
						fid,
						acc,
						selfr,
						alPut(nsym, hd, 0),
						seen,
						deps,
						selfs,
					)
				}
			}
		}
	} else if alTruthy(tl) {
		return xaGtypCgWalk(tl, stk, info, fid, acc, selfr, nsym, seen, deps, selfs)
	} else if (stk == nil) {
		fn := alVecRef(info, 3)
		return xaGtypCgNext(
			alVecRef(info, 0),
			alVecRef(info, 1),
			alVecRef(info, 2),
			alWrap((fid + 1)),
			nsym,
			seen,
			func() any { if alTruthy(acc) { return alPut(deps, fn, acc) }; return deps }(),
			func() any { if alTruthy(selfr) { return alPut(selfs, fn, true) }; return selfs }(),
		)
	} else {
		return xaGtypCgWalk(alHead(stk), alTail(stk), info, fid, acc, selfr, nsym, seen, deps, selfs)
	}
}

// Builds the forward dependency map and the self-mention set, retaining all vertices that can affect the old postorder.
// A dependency on a declared function can still order inferred functions through its body; the reverse map is
// rebuilt from `deps` by `xa-gtyp-rdeps-loop` only when a non-converged fixpoint needs it.
// !unique: nsym: !map, deps: !map, selfs: !map
func xaGtypCallGraph(ns any, nset any, nsym map[any]any, funs any, deps map[any]any, selfs map[any]any) any {
	return xaGtypCgNext(ns, nset, funs, 1, nsym, map[any]any{}, deps, selfs)
}

// Records `fn` as a caller of every callee in `cs` in the reverse call map.
// !unique: rdeps: !map, -> !map
func xaGtypAddCallers(cs any, fn any, rdeps map[any]any) map[any]any {
	if (cs == nil) {
		return rdeps
	} else {
		return xaGtypAddCallers(alTail(cs), fn, alPut(rdeps, alHead(cs), alCons(fn, alGet(rdeps, alHead(cs)))))
	}
}

// Rebuilds the reverse call map from the forward `deps` of `xa-gtyp-call-graph`, visiting vertices `ns` in the same
// order so every callee's caller list matches an eager build.
// !unique: rdeps: !map, -> !map
func xaGtypRdepsLoop(ns any, deps any, rdeps map[any]any) map[any]any {
	if (ns == nil) {
		return rdeps
	} else {
		return xaGtypRdepsLoop(alTail(ns), deps, xaGtypAddCallers(alGet(deps, alHead(ns)), alHead(ns), rdeps))
	}
}

// Marks the exact names to retain after touring the full dependency graph.
// !unique: acc: !map, -> !map
func xaGtypNameSetExact(names any, acc map[any]any) map[any]any {
	if (names == nil) {
		return acc
	} else {
		return xaGtypNameSetExact(alTail(names), alPut(acc, alHead(names), true))
	}
}

// Explicit-stack DFS in the original edge order, yielding only vertices with an inference step.
// !unique: seen: !map
func xaGtypTopoLoop(todo any, stk any, deps any, seen map[any]any, active any, acc any) any {
	if pairp(stk) {
		fr := alHead(stk)
		fn := alHead(fr)
		rem := alTail(fr)
		rest := alTail(stk)
		if (rem == nil) {
			return xaGtypTopoLoop(
				todo,
				rest,
				deps,
				seen,
				active,
				func() any { if ((active == nil) || alHas(active, fn)) { return alCons(fn, acc) }; return acc }(),
			)
		} else if alHas(seen, alHead(rem)) {
			return xaGtypTopoLoop(todo, alCons(alCons(fn, alTail(rem)), rest), deps, seen, active, acc)
		} else {
			c := alHead(rem)
			return xaGtypTopoLoop(
				todo,
				alCons(alCons(c, alGet(deps, c)), alCons(alCons(fn, alTail(rem)), rest)),
				deps,
				alPut(seen, c, true),
				active,
				acc,
			)
		}
	} else if (todo == nil) {
		return reverse(acc)
	} else if alHas(seen, alHead(todo)) {
		return xaGtypTopoLoop(alTail(todo), stk, deps, seen, active, acc)
	} else {
		return xaGtypTopoLoop(
			alTail(todo),
			[]any{alCons(alHead(todo), alGet(deps, alHead(todo)))},
			deps,
			alPut(seen, alHead(todo), true),
			active,
			acc,
		)
	}
}

// Widens the entries changed in a non-converged last round and every inferred entry that transitively depends on
// them (it may have been computed from their stale values) to `"__any__"`; unrelated entries keep their types.
func xaGtypWidenDeps(work any, rdeps any, grtbl any, seen any) any {
	if (work == nil) {
		return grtbl
	} else if alTruthy(xaSbHasP(alHead(work), seen)) {
		return xaGtypWidenDeps(alTail(work), rdeps, grtbl, seen)
	} else {
		fn := alHead(work)
		g2 := func() any { if (xaSbGetVal(fn, grtbl) == nil) { return grtbl }; return xaSbPut(fn, "__any__", grtbl) }()
		return xaGtypWidenDeps(
			xaRevPrepend(xaSbGetVal(fn, rdeps), alTail(work)),
			rdeps,
			g2,
			xaSbPut(fn, true, seen),
		)
	}
}

// Re-runs inference rounds (in call-graph postorder) from `grtbl` until a round changes nothing (a consistent fixed
// point, so no stale round-1 type survives a later widening); after `left` more rounds without convergence the last
// round's changes and their transitive dependents (through the reverse map of `deps` over `cgnames`) are widened.
// Rounds re-infer only stale functions unless `full`. Returns `(grtbl . w)`.
func xaGtypInferFix(names any, funs any, ft2 any, st0 any, hasGen any, msets any, selfs any, grtbl any, wlim any, w any, left any, cgnames any, deps any, chg any, full any, clk any, itm any, ctm any) any {
	if (left <= 0) {
		return alCons(xaGtypWidenDeps(chg, xaGtypRdepsLoop(cgnames, deps, map[any]any{}), grtbl, nil), w)
	} else {
		r := xaGtypInferRound(
			names,
			funs,
			ft2,
			st0,
			hasGen,
			msets,
			selfs,
			grtbl,
			wlim,
			w,
			nil,
			full,
			deps,
			clk,
			itm,
			ctm,
		)
		if (nth(2, r) == nil) {
			return alCons(nth(0, r), nth(1, r))
		} else {
			return xaGtypInferFix(
				names,
				funs,
				ft2,
				st0,
				hasGen,
				msets,
				selfs,
				nth(0, r),
				wlim,
				nth(1, r),
				(left - 1),
				cgnames,
				deps,
				nth(2, r),
				full,
				nth(3, r),
				nth(4, r),
				nth(5, r),
			)
		}
	}
}

// True when any element in type list `ts` is a compound pair (`(g ...)`, `(fn ...)`, `(or ...)`, etc.), ignoring `("ea")`.
func xaGtypListHasPairP(ts any) any {
	if (ts == nil) {
		return nil
	} else if (pairp(alHead(ts)) && (!alTruthy(xaGtypEaP(alHead(ts))))) {
		return true
	} else {
		return xaGtypListHasPairP(alTail(ts))
	}
}

// Predicate returning `t` when every element in an evaluated parameter type list is `nil` or explicit `("ea")`.
// local
func xaGtypAllAnyP(xs any) any {
	if (xs == nil) {
		return true
	} else if ((!(alHead(xs) == nil)) && (!alTruthy(xaGtypEaP(alHead(xs))))) {
		return nil
	} else {
		return xaGtypAllAnyP(alTail(xs))
	}
}

// Runs generic bidirectional typechecking across every function in the module using inferred `grtbl` return types,
// carrying the sandbox work clock `w` across functions when `wlim` is set; returns the final clock.
func xaGtypChkDefuns(names any, funs any, ft2 any, st0 any, hasGen any, msets any, grtbl any, wlim any, w any) any {
	return xaGtypChkDefunsIdx(
		names,
		funs,
		ft2,
		st0,
		hasGen,
		func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfn-index", st0) }; return nil }(),
		func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfn-mono", st0) }; return nil }(),
		func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfntp-index", st0) }; return nil }(),
		func() any { if alTruthy(hasGen) { return xaSbGetVal(" ?gfneff-index", st0) }; return nil }(),
		xaSbGetVal(" ?ft2-norm", st0),
		msets,
		grtbl,
		wlim,
		w,
	)
}

// Indexed worker for `xa-gtyp-chk-defuns` reusing precomputed monomorphic and normalized signature tables.
func xaGtypChkDefunsIdx(names any, funs any, ft2 any, st0 any, hasGen any, gidx any, midx any, tpidx any, efidx any, fnidx any, msets any, grtbl any, wlim any, w any) any {
	if (names == nil) {
		return w
	} else {
		fn := alHead(names)
		frec := alGet(funs, fn)
		params := nth(2, frec)
		body := nth(3, frec)
		if (body == nil) {
			return xaGtypChkDefunsIdx(
				alTail(names),
				funs,
				ft2,
				st0,
				hasGen,
				gidx,
				midx,
				tpidx,
				efidx,
				fnidx,
				msets,
				grtbl,
				wlim,
				w,
			)
		} else {
			mono := func() any { if (midx == nil) { return nil }; return alGet(midx, fn) }()
			fnent := func() any { if ((mono == nil) && (!(fnidx == nil))) { return alGet(fnidx, fn) }; return nil }()
			ghit := func() any { if ((!(mono == nil)) || (gidx == nil)) { return nil }; return alGet(gidx, fn) }()
			rawps := func() any { if (ghit == nil) { return nil }; return alHead(ghit) }()
			rawret := func() any { if (ghit == nil) { return nil }; return alTail(ghit) }()
			fntps := func() any { if ((!(mono == nil)) || (tpidx == nil)) { return nil }; return alGet(tpidx, fn) }()
			sktmap0 := func() any { if (fntps == nil) { return nil }; return xaGtypSkolemTmap(fntps, nil) }()
			sktmap := func() any { if ((mono == nil) && (!(efidx == nil)) && alHas(efidx, fn)) { return xaGtypRetOnlyTmap(fn, rawps, st0, sktmap0) }; return sktmap0 }()
			fhit := func() any { if ((!(mono == nil)) || (!(fnent == nil))) { return nil }; return xaSbGetVal(fn, ft2) }()
			ptypes0 := func() any {
				if (!(mono == nil)) {
					return alAt(mono, 1)
				} else if (!(fnent == nil)) {
					return alAt(fnent, 1)
				} else if (ghit == nil) {
					if (fhit == nil) {
						return nil
					} else {
						return xaGtypNormList(alHead(fhit), nil)
					}
				} else {
					return xaGtypRawList(rawps, sktmap, st0, nil)
				}
			}()
			ptypes := xaRestFixPtypes(fn, st0, ptypes0)
			ret := func() any {
				if (!(mono == nil)) {
					if alTruthy(alAt(mono, 2)) {
						return alAt(mono, 3)
					} else {
						fh := xaSbGetVal(fn, ft2)
						rb := func() any { if (fh == nil) { return nil }; return xaGtypNormBase(alTail(fh)) }()
						if (alTruthy(hasGen) && alTruthy(xaTypStypesGenericP(rb, st0))) {
							return nil
						} else {
							return rb
						}
					}
				} else if (!(fnent == nil)) {
					return alAt(fnent, 2)
				} else if (!(rawret == nil)) {
					return xaGtypRawEval(rawret, sktmap, st0, nil)
				} else {
					rbase := func() any { if (fhit == nil) { return nil }; return xaGtypNormBase(alTail(fhit)) }()
					if (alTruthy(hasGen) && alTruthy(xaTypStypesGenericP(rbase, st0))) {
						return nil
					} else {
						return rbase
					}
				}
			}()
			mset := alGet(msets, fn)
			env0 := xaGtypEnvBindParams(params, ptypes, alCons(nil, nil))
			state := xaGtypMakeState(fn, funs, ft2, st0, mset, grtbl, nil, sktmap, wlim)
			dyn0 := xaGtypChkLoop(
				xaGtypChkPushSeq(body, env0, ret, nil),
				state,
				xaVluWithFacts(xaGtypWithFn(fn, xaGtypInitDyn(st0, wlim, w)), ptypes, ret),
			)
			dyn := xaGtypEffTpDrain(state, dyn0)
			return xaGtypChkDefunsIdx(
				alTail(names),
				funs,
				ft2,
				st0,
				hasGen,
				gidx,
				midx,
				tpidx,
				efidx,
				fnidx,
				msets,
				grtbl,
				wlim,
				func() any { if (wlim == nil) { return w }; return alTail(dyn) }(),
			)
		}
	}
}

// Single-pass index builder over `st0` keys collecting raw signatures, function type/effect params, `" ?user_std:"`,
// and whether any `struct:`/`data:` entries exist.
func xaGtypIndexAll(keys any, st0 any, gidx any, tpidx any, efidx any, hasUstd any, hasSd any) any {
	if (keys == nil) {
		return []any{gidx, tpidx, efidx, hasUstd, hasSd}
	} else {
		k := alHead(keys)
		n := alLen(k)
		if ((n >= 6) && alTruthy(stringEqAt(k, 0, " ?gfn:"))) {
			return xaGtypIndexAll(
				alTail(keys),
				st0,
				alPut(gidx, alSub(k, 6, n), alGet(st0, k)),
				tpidx,
				efidx,
				hasUstd,
				hasSd,
			)
		} else if ((n >= 8) && alTruthy(stringEqAt(k, 0, " ?gfntp:"))) {
			return xaGtypIndexAll(
				alTail(keys),
				st0,
				gidx,
				alPut(tpidx, alSub(k, 8, n), alGet(st0, k)),
				efidx,
				hasUstd,
				hasSd,
			)
		} else if ((n >= 9) && alTruthy(stringEqAt(k, 0, " ?gfneff:"))) {
			return xaGtypIndexAll(
				alTail(keys),
				st0,
				gidx,
				tpidx,
				alPut(efidx, alSub(k, 9, n), alGet(st0, k)),
				hasUstd,
				hasSd,
			)
		} else if ((hasUstd == nil) && (n >= 11) && alTruthy(stringEqAt(k, 0, " ?user_std:"))) {
			return xaGtypIndexAll(alTail(keys), st0, gidx, tpidx, efidx, true, hasSd)
		} else if ((hasSd == nil) &&
			(((n >= 7) && alTruthy(stringEqAt(k, 0, "struct:"))) ||
				((n >= 5) && alTruthy(stringEqAt(k, 0, "data:"))))) {
			return xaGtypIndexAll(alTail(keys), st0, gidx, tpidx, efidx, hasUstd, true)
		} else {
			return xaGtypIndexAll(alTail(keys), st0, gidx, tpidx, efidx, hasUstd, hasSd)
		}
	}
}

// Precomputes evaluated monomorphic signatures `#(argc iptypes has-rawret iret has-compound all-nil-p)` for every
// non-generic, non-effect-poly function in `gidx` so call sites and body checks skip raw-type re-evaluation.
func xaGtypBuildMono(ks any, gidx any, tpidx any, efidx any, alltp any, st0 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		fn := alHead(ks)
		ghit := alGet(gidx, fn)
		rawps := alHead(ghit)
		rawret := alTail(ghit)
		if ((alTruthy(tpidx) && alHas(tpidx, fn)) || (alTruthy(efidx) && alHas(efidx, fn))) {
			return xaGtypBuildMono(alTail(ks), gidx, tpidx, efidx, alltp, st0, acc)
		} else if ((rawret == nil) && alTruthy(xaGtypAllNilP(rawps))) {
			return xaGtypBuildMono(
				alTail(ks),
				gidx,
				tpidx,
				efidx,
				alltp,
				st0,
				alPut(acc, fn, []any{xaListLen(rawps), rawps, nil, nil, nil, true}),
			)
		} else if ((!(alltp == nil)) &&
			(!(alHead(xaGtypFreshTmapLoop([]any{rawps, rawret}, alltp, nil, 0, st0)) == nil))) {
			return xaGtypBuildMono(alTail(ks), gidx, tpidx, efidx, alltp, st0, acc)
		} else {
			iptypes := xaGtypRawList(rawps, nil, st0, nil)
			hasret := (!(rawret == nil))
			iret := func() any { if alTruthy(hasret) { return xaGtypRawEval(rawret, nil, st0, nil) }; return nil }()
			bigret := alAnd(
				hasret,
				func() any {
					return (pairp(iret) && (xaGtypSizeN([]any{iret}, nil, 0, xaGtypSizeLim()) > xaGtypSizeLim()))
				},
			)
			if alTruthy(bigret) {
				return xaGtypBuildMono(alTail(ks), gidx, tpidx, efidx, alltp, st0, acc)
			} else {
				hasc := xaGtypListHasPairP(iptypes)
				allnil := xaGtypAllAnyP(iptypes)
				return xaGtypBuildMono(
					alTail(ks),
					gidx,
					tpidx,
					efidx,
					alltp,
					st0,
					alPut(acc, fn, []any{xaListLen(rawps), iptypes, hasret, iret, hasc, allnil}),
				)
			}
		}
	}
}

// Pre-normalizes `ft2` signatures not covered by `gidx` into `#(argc ptypes ret has-compound all-nil-p)`.
func xaGtypBuildFt2Norm(ks any, ft2 any, gidx any, hasGen any, st0 any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		fn := alHead(ks)
		if (alTruthy(gidx) && alHas(gidx, fn)) {
			return xaGtypBuildFt2Norm(alTail(ks), ft2, gidx, hasGen, st0, acc)
		} else {
			fhit := alGet(ft2, fn)
			ptypes := xaGtypNormList(alHead(fhit), nil)
			rbase := xaGtypNormBase(alTail(fhit))
			rt := func() any { if (alTruthy(hasGen) && alTruthy(xaTypStypesGenericP(rbase, st0))) { return nil }; return rbase }()
			hasc := xaGtypListHasPairP(ptypes)
			allnil := xaGtypAllAnyP(ptypes)
			return xaGtypBuildFt2Norm(
				alTail(ks),
				ft2,
				gidx,
				hasGen,
				st0,
				alPut(acc, fn, []any{xaListLen(ptypes), ptypes, rt, hasc, allnil}),
			)
		}
	}
}

// Pre-indexes raw signatures once for this checker invocation, including cross-module signatures.
func xaGtypIndexRaws(keys any, st0 any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		n := alLen(k)
		a1 := func() any { if ((n >= 6) && alTruthy(stringEqAt(k, 0, " ?gfn:"))) { return xaSbPut(alSub(k, 6, n), alGet(st0, k), acc) }; return acc }()
		return xaGtypIndexRaws(alTail(keys), st0, a1)
	}
}

// Runs postorder return inference and bottom-flag discovery before checking each definition.
// The sandbox keeps the original order of every charged inference, probe, and body check. A module with generics
// also records its mutation sets (for generic re-checks) and its nominal effect-claim table in `st0`.
func xaGtypCheckModLim(names any, funs any, tops any, ft2 any, st0 any, msets any, wlim any) any {
	hasGen := xaSbHasP(" ?has_gen", st0)
	st1 := func() any { if (st0 == nil) { return map[any]any{} }; return st0 }()
	keys := mapKeys(st1)
	ix := xaGtypIndexAll(keys, st1, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil)
	gidx0 := nth(0, ix)
	tpidx0 := nth(1, ix)
	efidx0 := nth(2, ix)
	hasUstd := nth(3, ix)
	hasSd := nth(4, ix)
	gidx := func() any { if (alTruthy(hasGen) && (alLen(gidx0) > 0)) { return gidx0 }; return nil }()
	tpidx := func() any { if (alTruthy(hasGen) && (alLen(tpidx0) > 0)) { return tpidx0 }; return nil }()
	efidx := func() any { if (alTruthy(hasGen) && (alLen(efidx0) > 0)) { return efidx0 }; return nil }()
	alltp := func() any { if (gidx == nil) { return nil }; return xaSbGetVal(" ?all_tparams", st1) }()
	midx := func() any { if (gidx == nil) { return nil }; return xaGtypBuildMono(mapKeys(gidx), gidx, tpidx, efidx, alltp, st1, map[any]any{}) }()
	fnidx := func() any { if (ft2 == nil) { return nil }; return xaGtypBuildFt2Norm(mapKeys(ft2), ft2, gidx, hasGen, st1, map[any]any{}) }()
	st0a := alPut(alPut(alPut(alPut(alPut(alPut(alPut(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", hasUstd), " ?has-struct-data", hasSd)
	st0b := xaGtypWithNtNoms(
		keys,
		func() any {
			if alTruthy(hasGen) {
				return xaGtypWithFnNoms(
					keys,
					xaGtypWithPidNoms(
						keys,
						xaGtypWithClaimNoms(keys, xaGtypWithTvarNoms(keys, alPut(st0a, " ?gtyp-msets", msets))),
					),
				)
			} else {
				return st0a
			}
		}(),
	)
	evtbl := func() any { if alTruthy(hasGen) { return xaGtypEffvarTbl(keys, st0b) }; return nil }()
	st0_2 := func() any { if (evtbl == nil) { return st0b }; return alPut(st0b, " ?effcov", evtbl) }()
	eligible := xaGtypInferNames(names, funs, st0_2, hasGen, nil)
	c1 := func() any { if alTruthy(hasGen) { return xaGtypFlagCands(names, funs, st0_2, nil, true, nil) }; return nil }()
	f1 := func() any { if (c1 == nil) { return alCons(nil, 1) }; return xaGtypFlagsFix(c1, funs, ft2, st0_2, msets, xaGtypFlagsSeed(c1, nil), 0, wlim, 1) }()
	r3 := func() any { if (eligible == nil) { return f1 }; return xaGtypInferMod(names, eligible, funs, ft2, st0_2, hasGen, msets, wlim, f1) }()
	gr3 := alHead(r3)
	w3 := xaGtypChkDefuns(names, funs, ft2, st0_2, hasGen, msets, gr3, wlim, alTail(r3))
	if (tops == nil) {
		return true
	} else {
		tmset := xaTypScanMsetLoop(tops, nil)
		tstate := xaGtypMakeState("<top>", funs, ft2, st0_2, tmset, gr3, nil, nil, wlim)
		tdyn := xaGtypChkLoop(
			xaGtypChkPushSeq(tops, alCons(nil, nil), nil, nil),
			tstate,
			xaGtypWithFn("<top>", xaGtypInitDyn(st0_2, wlim, w3)),
		)
		_dr := xaGtypEffTpDrain(tstate, tdyn)
		return true
	}
}

// Inference keeps the postorder of the full dependency graph, even through non-inferred definitions. Fixpoint rounds
// re-infer only stale functions (see `xa-gtyp-infer-round`) except under a sandbox work budget, whose clock must
// charge every body, or when two definitions share a case-folded name (the case-insensitive edges could then miss a
// read entry).
func xaGtypInferMod(names any, eligible any, funs any, ft2 any, st0 any, hasGen any, msets any, wlim any, f1 any) any {
	nset := xaGtypNameSet(names, map[any]any{})
	var nsym map[any]any = xaGtypNameSymSet(names, nset, map[any]any{}) // !unique
	nn := alLen(names)
	cg := xaGtypCallGraph(names, nset, nsym, funs, map[any]any{}, map[any]any{})
	deps := alHead(cg)
	selfs := alTail(cg)
	full := ((!(wlim == nil)) || (!(alLen(nset) == nn)))
	active := func() any { if alEq(alLen(eligible), nn) { return nil }; return xaGtypNameSetExact(eligible, map[any]any{}) }()
	inames := xaGtypTopoLoop(names, nil, deps, map[any]any{}, active, nil)
	r1 := xaGtypInferRound(
		inames,
		funs,
		ft2,
		st0,
		hasGen,
		msets,
		selfs,
		alHead(f1),
		wlim,
		alTail(f1),
		nil,
		true,
		deps,
		0,
		map[any]any{},
		map[any]any{},
	)
	gr1 := nth(0, r1)
	ch1 := nth(2, r1)
	r2 := func() any {
		if ((gr1 == nil) || ((wlim == nil) && (ch1 == nil))) {
			return alCons(gr1, nth(1, r1))
		} else {
			return xaGtypInferFix(
				inames,
				funs,
				ft2,
				st0,
				hasGen,
				msets,
				selfs,
				gr1,
				wlim,
				nth(1, r1),
				4,
				names,
				deps,
				ch1,
				full,
				nth(3, r1),
				nth(4, r1),
				nth(5, r1),
			)
		}
	}()
	gr2 := alHead(r2)
	c2 := func() any { if (alTruthy(hasGen) && alTruthy(gr2)) { return xaGtypFlagCands(eligible, funs, st0, gr2, nil, nil) }; return nil }()
	if (c2 == nil) {
		return r2
	} else {
		f2 := xaGtypFlagsFix(c2, funs, ft2, st0, msets, xaGtypFlagsSeed(c2, gr2), 0, wlim, alTail(r2))
		r3a := xaGtypInferRound(
			inames,
			funs,
			ft2,
			st0,
			hasGen,
			msets,
			selfs,
			alHead(f2),
			wlim,
			alTail(f2),
			nil,
			true,
			deps,
			0,
			map[any]any{},
			map[any]any{},
		)
		if (nth(2, r3a) == nil) {
			return alCons(nth(0, r3a), nth(1, r3a))
		} else {
			return xaGtypInferFix(
				inames,
				funs,
				ft2,
				st0,
				hasGen,
				msets,
				selfs,
				nth(0, r3a),
				wlim,
				nth(1, r3a),
				4,
				names,
				deps,
				nth(2, r3a),
				full,
				nth(3, r3a),
				nth(4, r3a),
				nth(5, r3a),
			)
		}
	}
}

// `pmap-vec` worker entry checking gradual types on one slice of functions (`t` or `nil`, trapping on first error).
func xaTypChkChunkWorker(task any) any {
	return xaTypChkDefuns(alAt(task, 0), alAt(task, 1), alAt(task, 2), alAt(task, 3), alAt(task, 4))
}

// Builds chunk task vector for parallel `xa-typ-chk-defuns-par`.
func xaTypChkMkTasks(chunks any, funs any, ftypes any, stypes any, msets any, acc any) any {
	if (chunks == nil) {
		return xaAirListToVec(reverse(acc))
	} else {
		return xaTypChkMkTasks(
			alTail(chunks),
			funs,
			ftypes,
			stypes,
			msets,
			alCons([]any{alHead(chunks), funs, ftypes, stypes, msets}, acc),
		)
	}
}

// Verifies every worker chunk in `res-vec` returned non-nil.
func xaTypChkAllOkP(rv any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alAt(rv, i) == nil) {
		return nil
	} else {
		return xaTypChkAllOkP(rv, alWrap((i + 1)), n)
	}
}

// Runs gradual typechecking over `names`, parallelizing via `pmap-vec` only for large non-sandbox modules (>=1024 defs).
func xaTypChkDefunsPar(names any, funs any, ftypes any, stypes any, msets any, sb any) any {
	n := xaListLen(names)
	if ((sb == nil) && (n >= 1024)) {
		nw := 8
		chunks := xaO2SplitNamesLoop(names, nw, alWrap(alDiv(n, nw)), alMod(n, nw), nil)
		tasks := xaTypChkMkTasks(chunks, funs, ftypes, stypes, msets, nil)
		rv := pmapVec(xaTypChkChunkWorker, tasks)
		return xaTypChkAllOkP(rv, 0, alLen(rv))
	} else {
		return xaTypChkDefuns(names, funs, ftypes, stypes, msets)
	}
}

// Runs non-generic gradual bidirectional typechecking over all module functions against their declared signatures.
func xaTypChkDefuns(names any, funs any, ftypes any, stypes any, msets any) any {
	if (names == nil) {
		return true
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		params := nth(2, frec)
		body := nth(3, frec)
		if (body == nil) {
			return xaTypChkDefuns(alTail(names), funs, ftypes, stypes, msets)
		} else {
			fhit := xaSbGetVal(fn, ftypes)
			ptypes := func() any { if (fhit == nil) { return nil }; return alHead(fhit) }()
			ret := func() any { if (fhit == nil) { return 0 }; return alTail(fhit) }()
			mset := alGet(msets, fn)
			env0 := xaTypEnvBindParams(params, ptypes, nil)
			state := []any{fn, ftypes, stypes, mset, nil, funs}
			if alTruthy(xaTypChkLoop(xaTypChkPushSeq(body, env0, ret, nil), state)) {
				return xaTypChkDefuns(alTail(names), funs, ftypes, stypes, msets)
			} else {
				return nil
			}
		}
	}
}

// Tests whether `stypes` holds no real type/generic/struct/data metadata, ignoring the soft `" ?has_ho"` /
// `" ?has_ho_strong"` pre-scan flags and the `" ?rest_none"` marker `xa-rstl-lower-cmod` leaves on a module
// without `&rest`.
func xaTypStHasOnlyHoP(st any) any {
	return ((st == nil) ||
		(mapp(st) &&
			alEqual(alLen(st), (func() any { if alHas(st, " ?has_ho") { return 1 }; return 0 }() + (func() any { if alHas(st, " ?has_ho_strong") { return 1 }; return 0 }() + func() any { if alHas(st, " ?rest_none") { return 1 }; return 0 }())))))
}

// Fast-path check testing whether both `ftypes` and `stypes` have no type/generic metadata (ignoring HO pre-scan flags).
func xaTypTableEmptyP(tt any) any {
	return alOr(
		(tt == nil),
		func() any {
			return alAnd((alHead(tt) == nil), func() any { return xaTypStHasOnlyHoP(alHead(alTail(tt))) })
		},
	)
}

// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating non-nullable runtime value `vsym` against `pt`
// (matching `defun` guards on 61-bit fixnum `i64`, `pvec` invariants, plain subtag-104 tuples/boxed structs/ADTs, and raw `f64`/`i64` structs).
func xaInlineTypeGuardBase(vsym any, pt any, st0 any) any {
	if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
		return nil
	} else if alTruthy(xaNormOrDescP(pt)) {
		return xaInlineOrGuard(alTail(pt), vsym, st0, nil)
	} else if alEqual(pt, 1) {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_b_numberp"), vsym},
			[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), vsym}},
			[]any{alSym("__xa_b_>="), vsym, -1152921504606846976},
			[]any{alSym("__xa_b_<="), vsym, 1152921504606846975},
		}
	} else if alEqual(pt, "f64") {
		return []any{alSym("__xa_b_f64p"), vsym}
	} else if alEqual(pt, "int") {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_b_numberp"), vsym},
			[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), vsym}},
		}
	} else if alEqual(pt, "num") {
		return []any{alSym("or"), []any{alSym("__xa_b_numberp"), vsym}, []any{alSym("__xa_b_f64p"), vsym}}
	} else if alEqual(pt, "str") {
		return []any{alSym("__xa_b_stringp"), vsym}
	} else if alEqual(pt, "sym") {
		return []any{alSym("__xa_b_symbolp"), vsym}
	} else if alTruthy(xaSymLitP(pt)) {
		return xaSymGuardAst(vsym, xaSymLitName(pt))
	} else if alEqual(pt, "pair") {
		return []any{alSym("__xa_b_pairp"), vsym}
	} else if alEqual(pt, "fn") {
		return []any{alSym("__xa_b_functionp"), vsym}
	} else if alEqual(pt, "list") {
		return []any{alSym("or"), []any{alSym("__xa_b_null"), vsym}, []any{alSym("__xa_b_pairp"), vsym}}
	} else if alEqual(pt, "vec") {
		return []any{alSym("__xa_b_vecp"), vsym}
	} else if alEqual(pt, "map") {
		return []any{alSym("__xa_b_mapp"), vsym}
	} else if alTruthy(xaTypRecCodeP(pt)) {
		return xaRecGuardAst(vsym, pt, alSym("inline"), st0)
	} else if alEqual(pt, "slice") {
		return []any{alSym("__xa_b_slicep"), vsym}
	} else if alEqual(pt, "strbuf") {
		return []any{alSym("__xa_b_strbufp"), vsym}
	} else if alEqual(pt, "ext-bytes") {
		return []any{alSym("__xa_b_ext-bytes-p"), vsym}
	} else if alEqual(pt, "mut-bytes") {
		return []any{alSym("__xa_b_mut-bytes-p"), vsym}
	} else if alEqual(pt, "pid") {
		return []any{alSym("__xa_b_pidp"), vsym}
	} else if alEqual(pt, "future") {
		return []any{alSym("__xa_b_futurep"), vsym}
	} else if alEqual(pt, "i64-vec") {
		return []any{alSym("__xa_b_i64-vecp"), vsym}
	} else if alEqual(pt, "f64-vec") {
		return []any{alSym("__xa_b_f64-vecp"), vsym}
	} else if alEqual(pt, "f32-vec") {
		return []any{alSym("__xa_b_f32-vecp"), vsym}
	} else if alEqual(pt, "i32-vec") {
		return []any{alSym("__xa_b_i32-vecp"), vsym}
	} else if alEqual(pt, "u8-vec") {
		return []any{alSym("__xa_b_u8-vecp"), vsym}
	} else if alEqual(pt, "pvec") {
		return []any{
			alSym("and"),
			[]any{alSym("__xa_plain_vec_p"), vsym},
			[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vsym}, 5},
			[]any{alSym("__xa_b_symbolp"), []any{alSym("__xa_b_vec-ref"), vsym, 0}},
			[]any{
				alSym("__xa_b_equal"),
				[]any{alSym("__xa_b_str"), []any{alSym("__xa_b_vec-ref"), vsym, 0}},
				"__pvec",
			},
			[]any{
				alSym("let"),
				[]any{
					[]any{alSym("__xa_pv_c"), []any{alSym("__xa_b_vec-ref"), vsym, 1}},
					[]any{alSym("__xa_pv_s"), []any{alSym("__xa_b_vec-ref"), vsym, 2}},
					[]any{alSym("__xa_pv_r"), []any{alSym("__xa_b_vec-ref"), vsym, 3}},
					[]any{alSym("__xa_pv_t"), []any{alSym("__xa_b_vec-ref"), vsym, 4}},
				},
				[]any{
					alSym("and"),
					[]any{alSym("__xa_b_numberp"), alSym("__xa_pv_c")},
					[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), alSym("__xa_pv_c")}},
					[]any{alSym("__xa_b_>="), alSym("__xa_pv_c"), 0},
					[]any{alSym("__xa_b_<="), alSym("__xa_pv_c"), 1152921504606846975},
					[]any{alSym("__xa_b_numberp"), alSym("__xa_pv_s")},
					[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), alSym("__xa_pv_s")}},
					[]any{alSym("__xa_b_>="), alSym("__xa_pv_s"), 5},
					[]any{alSym("__xa_b_<="), alSym("__xa_pv_s"), 60},
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_fxmod"), alSym("__xa_pv_s"), 5}, 0},
					[]any{alSym("__xa_plain_vec_p"), alSym("__xa_pv_t")},
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), alSym("__xa_pv_t")}, 32},
					[]any{
						alSym("or"),
						[]any{alSym("__xa_b_null"), alSym("__xa_pv_r")},
						[]any{
							alSym("and"),
							[]any{alSym("__xa_plain_vec_p"), alSym("__xa_pv_r")},
							[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), alSym("__xa_pv_r")}, 32},
						},
					},
				},
			},
		}
	} else if alTruthy(xaTypIsVecnP(pt)) {
		k := xaTypVecnKind(pt)
		n := xaTypVecnLen(pt)
		if alEqual(k, "vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_plain_vec_p"), vsym},
				[]any{alSym("__xa_b_vec-len"), vsym},
				n,
			)
		} else if alEqual(k, "f64-vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_b_f64-vecp"), vsym},
				[]any{alSym("__xa_b_f64-vec-len"), vsym},
				n,
			)
		} else if alEqual(k, "i64-vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_b_i64-vecp"), vsym},
				[]any{alSym("__xa_b_i64-vec-len"), vsym},
				n,
			)
		} else if alEqual(k, "f32-vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_b_f32-vecp"), vsym},
				[]any{alSym("__xa_b_f32-vec-len"), vsym},
				n,
			)
		} else if alEqual(k, "i32-vec") {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_b_i32-vecp"), vsym},
				[]any{alSym("__xa_b_i32-vec-len"), vsym},
				n,
			)
		} else {
			return xaVecnGuardAndLen(
				[]any{alSym("__xa_b_u8-vecp"), vsym},
				[]any{alSym("__xa_b_u8-vec-len"), vsym},
				n,
			)
		}
	} else if alTruthy(xaTypIsTupP(pt)) {
		n := xaParseUintStr(alSub(pt, 4, alLen(pt)), 0, 0)
		return []any{
			alSym("and"),
			[]any{alSym("__xa_plain_vec_p"), vsym},
			[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vsym}, n},
		}
	} else if (stringp(pt) && alTruthy(xaTypIsStructP(pt)) && (!(st0 == nil))) {
		srec := xaSbGetVal(pt, st0)
		if (srec == nil) {
			return nil
		} else if (numberp(alHead(srec)) && (alHead(srec) >= 0)) {
			sn := alSub(pt, 7, alLen(pt))
			tsym := alSym(alCat("__struct_", sn))
			tm := xaSbGetVal(alCat(" ?typmeta:", sn), st0)
			ntp := func() any { if (tm == nil) { return 0 }; return nth(0, tm) }()
			isf64 := alAnd(alEqual(ntp, 0), func() any { return xaTypAllF64FieldsP(alTail(srec)) })
			isi64 := func() any { if alTruthy(isf64) { return nil }; return alAnd(alEqual(ntp, 0), func() any { return xaTypAllI64FieldsP(alTail(srec)) }) }()
			if alTruthy(isf64) {
				return []any{alSym("__xa_raw_f64_struct_p"), vsym, alHead(srec), []any{alSym("quote"), tsym}}
			} else if alTruthy(isi64) {
				return []any{alSym("__xa_raw_i64_struct_p"), vsym, alHead(srec), []any{alSym("quote"), tsym}}
			} else {
				return []any{
					alSym("and"),
					[]any{alSym("__xa_plain_vec_p"), vsym},
					[]any{alSym("__xa_b_fx="), []any{alSym("__xa_b_vec-len"), vsym}, (alHead(srec) + 1)},
					[]any{alSym("__xa_b_eq"), []any{alSym("__xa_b_vec-ref"), vsym, 0}, []any{alSym("quote"), tsym}},
				}
			}
		} else if (numberp(alHead(srec)) && alEqual(alHead(srec), -1) && pairp(alTail(srec))) {
			drec := alTail(srec)
			base := alHead(drec)
			nvars := xaListLen(nth(1, drec))
			return []any{
				alSym("and"),
				[]any{alSym("__xa_plain_vec_p"), vsym},
				[]any{alSym("__xa_b_>="), []any{alSym("__xa_b_vec-len"), vsym}, 1},
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xa_adt_t"), []any{alSym("__xa_b_vec-ref"), vsym, 0}}},
					[]any{
						alSym("and"),
						[]any{alSym("__xa_b_numberp"), alSym("__xa_adt_t")},
						[]any{alSym("__xa_b_not"), []any{alSym("__xa_b_f64p"), alSym("__xa_adt_t")}},
						[]any{alSym("__xa_b_>="), alSym("__xa_adt_t"), base},
						[]any{alSym("__xa_b_<"), alSym("__xa_adt_t"), (base + nvars)},
					},
				},
			}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Builds a shadow-proof `__xa_b_*` boolean predicate AST validating runtime value `vsym` against normalized type `pt`
// (including nullable `"opt:..."` / `(opt . union)` wrappers and closed unions without direct self-recursion).
func xaInlineTypeGuardCore(vsym any, pt any, st0 any) any {
	if (stringp(pt) && alTruthy(xaTypIsOptP(pt))) {
		ig := xaInlineTypeGuardBase(vsym, xaTypOptInner(pt), st0)
		if (ig == nil) {
			return nil
		} else {
			return []any{alSym("or"), []any{alSym("__xa_b_null"), vsym}, ig}
		}
	} else if (pairp(pt) && alEq(alHead(pt), alSym("opt"))) {
		ig := xaInlineTypeGuardBase(vsym, alTail(pt), st0)
		if (ig == nil) {
			return nil
		} else {
			return []any{alSym("or"), []any{alSym("__xa_b_null"), vsym}, ig}
		}
	} else {
		return xaInlineTypeGuardBase(vsym, pt, st0)
	}
}

// Builds the `(or <m1-guard> <m2-guard> ...)` runtime check of a closed union, or `nil` when any member
// is unguardable (an unguardable member makes the whole union unconstrained).
func xaInlineOrGuard(ms any, vsym any, st0 any, acc any) any {
	if (ms == nil) {
		if (acc == nil) {
			return nil
		} else {
			return alCons(alSym("or"), reverse(acc))
		}
	} else {
		g := xaInlineTypeGuardCore(vsym, alHead(ms), st0)
		if (g == nil) {
			return nil
		} else {
			return xaInlineOrGuard(alTail(ms), vsym, st0, alCons(g, acc))
		}
	}
}

// Normalizes a raw surface type inside a `lambda` parameter or return annotation for runtime guard emission
// (passing `isstypes = t` for `st0` and treating function type parameters in `tpset` as erased `0`).
func xaInlineNormLamType(rawt any, st0 any, tpset any) any {
	return xaNormTypeIn(rawt, st0, true, tpset, true)
}

// Builds a guard statement `(if <pred> nil (__xa_b_error msg))` for `vsym` against `rawt`, or `nil` if unconstrained.
func xaInlineTypeGuardStmt(vsym any, rawt any, msg any, st0 any, tpset any) any {
	pt := xaInlineNormLamType(rawt, st0, tpset)
	pred := xaInlineTypeGuardCore(vsym, pt, st0)
	if (pred == nil) {
		return nil
	} else {
		return []any{alSym("if"), pred, nil, []any{alSym("__xa_b_error"), msg}}
	}
}

// Collects inline runtime parameter guard statements for all typed parameters `(x T)` of a `lambda`.
func xaWrapLamParamGuards(rawps any, st0 any, tpset any, acc any) any {
	if (rawps == nil) {
		return reverse(acc)
	} else {
		p := alHead(rawps)
		if (pairp(p) && pairp(alTail(p))) {
			psym := alHead(p)
			rawt := nth(1, p)
			g := xaInlineTypeGuardStmt(
				psym,
				rawt,
				alCat("Type error: lambda parameter ", alCat(alStr(psym), " failed runtime type check")),
				st0,
				tpset,
			)
			return xaWrapLamParamGuards(
				alTail(rawps),
				st0,
				tpset,
				func() any { if (g == nil) { return acc }; return alCons(g, acc) }(),
			)
		} else {
			return xaWrapLamParamGuards(alTail(rawps), st0, tpset, acc)
		}
	}
}

// Collects temporary symbols and inline runtime return guard statements for `(values T1 ... TN)` lambda return types.
func xaWrapLamMvRetLoop(ts any, idx any, st0 any, tpset any, syms any, guards any) any {
	if (ts == nil) {
		return alCons(reverse(syms), reverse(guards))
	} else {
		vs := alSym(alCat("__xa_lr", alStr(idx)))
		g := xaInlineTypeGuardStmt(
			vs,
			alHead(ts),
			alCat("Type error: lambda return slot ", alCat(alStr(idx), " failed runtime type check")),
			st0,
			tpset,
		)
		return xaWrapLamMvRetLoop(
			alTail(ts),
			(idx + 1),
			st0,
			tpset,
			alCons(vs, syms),
			func() any { if (g == nil) { return guards }; return alCons(g, guards) }(),
		)
	}
}

// Maps a normalized single-value lambda return type `pt` to its O(1)-stack `rt_tail_guard` AIR kind
// (`"any"` for unconstrained/bool/type-param, scalar/built-in kind string, or `nil` for composite guards).
func xaLamRtTailGuardKind(pt any) any {
	if ((pt == nil) || alEqual(pt, 0) || alEqual(pt, "bool")) {
		return "any"
	} else if alEqual(pt, 1) {
		return "fix"
	} else if alEqual(pt, "str") {
		return "string"
	} else if alEqual(pt, "sym") {
		return "symbol"
	} else if alEqual(pt, "fn") {
		return "closure"
	} else if (stringp(pt) &&
		alTruthy(xaStrIn(
			pt,
			"f64",
			"pair",
			"list",
			"vec",
			"map",
			"slice",
			"ext-bytes",
			"mut-bytes",
			"pid",
			"future",
			"i64-vec",
			"f64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
		))) {
		return pt
	} else {
		return nil
	}
}

// Wraps a single-value (or 1-slot `(values T)`) lambda return, selecting O(1)-stack AIR `rt_tail_guard`
// via `(cons gk body)` for `any`/bool/type-param/scalar/built-in types and an inline guard for composite types.
func xaWrapLamSingleRetGuard(body any, rawt any, st0 any, tpset any) any {
	pt := xaInlineNormLamType(rawt, st0, tpset)
	tgk := xaLamRtTailGuardKind(pt)
	if (!(tgk == nil)) {
		return alCons(tgk, body)
	} else {
		pred := xaInlineTypeGuardCore(alSym("__xa_lr"), pt, st0)
		if (pred == nil) {
			return alCons("any", body)
		} else {
			return alCons(nil, []any{
				[]any{
					alSym("let"),
					[]any{[]any{alSym("__xa_lr"), xaMacMkProgn(body)}},
					[]any{alSym("if"), pred, alSym("__xa_lr"), []any{alSym("__xa_b_error"), "Runtime type error\n"}},
				},
			})
		}
	}
}

// Wraps a stripped `lambda` body with return-guard metadata (`(cons tail-gk body)`): single-value and
// 1-slot `(values T)` scalar/any/bool returns use O(1)-stack `rt_tail_guard`; composite single returns and
// guarded 2+-slot `(values ...)` use inline guards; unguarded 2+-slot `(values ...)` stays unwrapped for TCO.
func xaWrapLamRetGuard(body any, hasret any, rawret any, st0 any, tpset any) any {
	if ((hasret == nil) || (body == nil)) {
		return alCons(nil, body)
	} else if (pairp(rawret) &&
		symbolp(alHead(rawret)) &&
		alEqual(stringDowncase(alStr(alHead(rawret))), "values") &&
		pairp(alTail(rawret))) {
		slots := alTail(rawret)
		if (alTail(slots) == nil) {
			return xaWrapLamSingleRetGuard(body, alHead(slots), st0, tpset)
		} else {
			mvr := xaWrapLamMvRetLoop(slots, 0, st0, tpset, nil, nil)
			syms := alHead(mvr)
			guards := alTail(mvr)
			if (guards == nil) {
				return alCons(nil, body)
			} else {
				return alCons(nil, []any{alCons(alSym("mv-let"), alCons(syms, alCons(xaMacMkProgn(body), xaAppendFast(guards, []any{alCons(alSym("values"), syms)}))))})
			}
		}
	} else {
		return xaWrapLamSingleRetGuard(body, rawret, st0, tpset)
	}
}

// Explicit-stack list walker helper for `xa-strip-la-eval` removing post-typecheck let/bind/lambda annotations.
func xaStripLaList(xs any, kstk any, st0 any, tpset any) any {
	if (xs == nil) {
		return xaStripLaCont(nil, kstk, st0, tpset)
	} else {
		return xaStripLaEval(alHead(xs), alCons([]any{0, nil, alTail(xs)}, kstk), st0, tpset)
	}
}

// Explicit-stack `case` clause walker helper for `xa-strip-la-eval`.
func xaStripLaClauses(cls any, kstk any, st0 any, tpset any) any {
	if (cls == nil) {
		return xaStripLaCont(nil, kstk, st0, tpset)
	} else {
		cl0 := alHead(cls)
		return xaStripLaList(alTail(cl0), alCons([]any{4, nil, alTail(cls), alHead(cl0)}, kstk), st0, tpset)
	}
}

// Strips 3-arg `(__xa_uniq ...)` wrappers, typed `mv-let` binders, and typed `lambda` headers after type checking,
// injecting shadow-proof `__xa_b_*` runtime parameter/return guards on typed lambdas. A contract's non-copying `!T`
// rebind of a `cc-borrow` read (xa-cc-borrow-read-p) loses its cast too, so AIR lowering grants the rebound name no
// in-place ownership of the parameter an `ensures` reads after the body.
func xaStripLaEval(expr any, kstk any, st0 any, tpset any) any {
	if (pairp(expr) == nil) {
		return xaStripLaCont(expr, kstk, st0, tpset)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (symbolp(hd) == nil) {
			return xaStripLaList(expr, kstk, st0, tpset)
		} else {
			hn := alStr(hd)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaStripLaCont(expr, kstk, st0, tpset)
			} else if alEqual(hn, "__xa_uniq") {
				if (pairp(alTail(args)) == nil) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else if ((alHead(args) == nil) || alTruthy(xaCcBorrowReadP(nth(1, args)))) {
					return xaStripLaEval(nth(1, args), kstk, st0, tpset)
				} else {
					return xaStripLaEval(nth(1, args), alCons([]any{5, hd, alHead(args)}, kstk), st0, tpset)
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				bnds := alHead(args)
				body := alTail(args)
				if (bnds == nil) {
					return xaStripLaList(body, alCons([]any{1, []any{hd, nil}}, kstk), st0, tpset)
				} else {
					b0 := alHead(bnds)
					return xaStripLaEval(
						nth(1, b0),
						alCons([]any{2, hd, nil, alTail(bnds), body, alHead(b0)}, kstk),
						st0,
						tpset,
					)
				}
			} else if alEqual(hn, "cond") {
				if (args == nil) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else {
					return xaStripLaList(
						alHead(args),
						alCons([]any{3, nil, alTail(args)}, alCons([]any{1, []any{hd}}, kstk)),
						st0,
						tpset,
					)
				}
			} else if alEqual(hn, "case") {
				if (pairp(args) == nil) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else {
					return xaStripLaEval(alHead(args), alCons([]any{6, hd, alTail(args)}, kstk), st0, tpset)
				}
			} else if alEqual(hn, "mv-let") {
				if ((pairp(args) == nil) || (pairp(alTail(args)) == nil)) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else {
					vnames := xaPureParamNames(alHead(args), nil)
					return xaStripLaEval(
						nth(1, args),
						alCons([]any{7, hd, vnames, alTail(alTail(args))}, kstk),
						st0,
						tpset,
					)
				}
			} else if alEqual(hn, "lambda") {
				if (pairp(args) == nil) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else {
					lh := xaParseLambdaHdr(args)
					rawps := nth(0, lh)
					pnames := nth(1, lh)
					hasret := nth(2, lh)
					rawret := nth(3, lh)
					lbody := nth(4, lh)
					return xaStripLaList(lbody, alCons([]any{8, hd, rawps, pnames, hasret, rawret}, kstk), st0, tpset)
				}
			} else if alEqual(hn, "__xa_setq") {
				if (pairp(alTail(args)) == nil) {
					return xaStripLaCont(expr, kstk, st0, tpset)
				} else {
					return xaStripLaEval(nth(1, args), alCons([]any{5, hd, alHead(args)}, kstk), st0, tpset)
				}
			} else {
				return xaStripLaList(args, alCons([]any{1, []any{hd}}, kstk), st0, tpset)
			}
		}
	}
}

// Continuation step rebuilding rewritten AST forms (including guarded stripped lambdas) for `xa-strip-la-eval`.
func xaStripLaCont(val any, kstk any, st0 any, tpset any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alHead(fr)
		if alEqual(kind, 0) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaStripLaCont(reverse(ndone), rem, st0, tpset)
			} else {
				return xaStripLaEval(alHead(todo), alCons([]any{0, ndone, alTail(todo)}, rem), st0, tpset)
			}
		} else if alEqual(kind, 1) {
			return xaStripLaCont(xaAppendFast(nth(1, fr), val), rem, st0, tpset)
		} else if alEqual(kind, 2) {
			hd := nth(1, fr)
			ndone := alCons([]any{nth(5, fr), val}, nth(2, fr))
			btodo := nth(3, fr)
			body := nth(4, fr)
			if (btodo == nil) {
				return xaStripLaList(body, alCons([]any{1, []any{hd, reverse(ndone)}}, rem), st0, tpset)
			} else {
				bn := alHead(btodo)
				return xaStripLaEval(
					nth(1, bn),
					alCons([]any{2, hd, ndone, alTail(btodo), body, alHead(bn)}, rem),
					st0,
					tpset,
				)
			}
		} else if alEqual(kind, 3) {
			ndone := alCons(val, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaStripLaCont(reverse(ndone), rem, st0, tpset)
			} else {
				return xaStripLaList(alHead(todo), alCons([]any{3, ndone, alTail(todo)}, rem), st0, tpset)
			}
		} else if alEqual(kind, 4) {
			ncl := alCons(nth(3, fr), val)
			ndone := alCons(ncl, nth(1, fr))
			todo := nth(2, fr)
			if (todo == nil) {
				return xaStripLaCont(reverse(ndone), rem, st0, tpset)
			} else {
				nxt := alHead(todo)
				return xaStripLaList(alTail(nxt), alCons([]any{4, ndone, alTail(todo), alHead(nxt)}, rem), st0, tpset)
			}
		} else if alEqual(kind, 5) {
			return xaStripLaCont([]any{nth(1, fr), nth(2, fr), val}, rem, st0, tpset)
		} else if alEqual(kind, 6) {
			return xaStripLaClauses(nth(2, fr), alCons([]any{1, []any{nth(1, fr), val}}, rem), st0, tpset)
		} else if alEqual(kind, 7) {
			return xaStripLaList(nth(3, fr), alCons([]any{1, []any{nth(1, fr), nth(2, fr), val}}, rem), st0, tpset)
		} else {
			hd := nth(1, fr)
			rawps := nth(2, fr)
			pnames := nth(3, fr)
			hasret := nth(4, fr)
			rawret := nth(5, fr)
			rg := xaWrapLamRetGuard(val, hasret, rawret, st0, tpset)
			retgk := alHead(rg)
			b1 := alTail(rg)
			pgs := xaWrapLamParamGuards(rawps, st0, tpset, nil)
			b2 := func() any { if (pgs == nil) { return b1 }; return xaAppendFast(pgs, b1) }()
			b3 := func() any { if (retgk == nil) { return b2 }; return alCons([]any{alSym("__xa_lam_ret"), retgk}, b2) }()
			return xaStripLaCont(alCons(hd, alCons(pnames, b3)), rem, st0, tpset)
		}
	}
}

// Read-only mirror of an AST rewriter's traversal: walks the current item list `xs` of `kind` (0: expressions,
// 1: checked `let` bindings, 2: `cond` clauses, 3: `case` clauses, 4: a `case` scrutinee then its clauses) and the
// suspended `(kind . items)` frames in `stk`, dispatching heads as `xa-strip-la-eval` (mode 0) or
// `xa-ta-rw-expr-eval` (mode 1) does: returns t when the rewrite could rebuild a node differently (a form it rewrites,
// a shape it normalizes, or a malformed list it rejects).
func xaRwNeedLoop(kind any, xs any, stk any, mode any) any {
	if (xs == nil) {
		if (stk == nil) {
			return nil
		} else {
			fr := alHead(stk)
			return xaRwNeedLoop(alHead(fr), alTail(fr), alTail(stk), mode)
		}
	} else if (pairp(xs) == nil) {
		return true
	} else {
		x := alHead(xs)
		rest := alTail(xs)
		if alEqual(kind, 1) {
			return xaRwNeedStep(alHead(alTail(x)), 1, rest, stk, mode)
		} else if alEqual(kind, 2) {
			if (x == nil) {
				return xaRwNeedLoop(2, rest, stk, mode)
			} else if pairp(x) {
				return xaRwNeedLoop(0, x, xaRwNeedPush(2, rest, stk), mode)
			} else {
				return true
			}
		} else if alEqual(kind, 3) {
			if (pairp(x) && (xaMpatRichP(alHead(x)) == nil)) {
				return xaRwNeedLoop(0, alTail(x), xaRwNeedPush(3, rest, stk), mode)
			} else {
				return true
			}
		} else if alEqual(kind, 4) {
			return xaRwNeedStep(x, 3, rest, stk, mode)
		} else {
			return xaRwNeedStep(x, 0, rest, stk, mode)
		}
	}
}

// Suspends the remaining items `rest` of `kind` on `stk` (an exhausted list needs no frame).
func xaRwNeedPush(kind any, rest any, stk any) any {
	if (rest == nil) {
		return stk
	} else {
		return alCons(alCons(kind, rest), stk)
	}
}

// Examines one expression `x` for `xa-rw-need-loop`, then resumes with the remaining items `rest` of `kind`.
func xaRwNeedStep(x any, kind any, rest any, stk any, mode any) any {
	if (pairp(x) == nil) {
		return xaRwNeedLoop(kind, rest, stk, mode)
	} else if alEqual(mode, 0) {
		return xaStripLaNeedExpr(x, kind, rest, stk)
	} else {
		return xaTaRwNeedExpr(x, kind, rest, stk)
	}
}

// Compound-expression step of `xa-rw-need-loop` mode 0, dispatching on the head exactly as `xa-strip-la-eval` does
// (symbols are interned case-folded, so `case` keys match its name comparisons).
func xaStripLaNeedExpr(x any, kind any, rest any, stk any) any {
	hd := alHead(x)
	args := alTail(x)
	if (symbolp(hd) == nil) {
		return xaRwNeedLoop(0, x, xaRwNeedPush(kind, rest, stk), 0)
	} else {
		__xar_case_k := hd
		switch __xar_case_k {
		case alSym("quote"):
			return xaRwNeedLoop(kind, rest, stk, 0)
		case alSym("let"), alSym("let*"):
			if (pairp(args) && alTruthy(xaModBndsPairListP(alHead(args)))) {
				return xaRwNeedLoop(1, alHead(args), xaRwNeedPush(0, alTail(args), xaRwNeedPush(kind, rest, stk)), 0)
			} else {
				return true
			}
		case alSym("cond"):
			if (args == nil) {
				return xaRwNeedLoop(kind, rest, stk, 0)
			} else {
				return xaRwNeedLoop(2, args, xaRwNeedPush(kind, rest, stk), 0)
			}
		case alSym("case"):
			if pairp(args) {
				return xaRwNeedLoop(4, args, xaRwNeedPush(kind, rest, stk), 0)
			} else {
				return xaRwNeedLoop(kind, rest, stk, 0)
			}
		case alSym("mv-let"):
			if (pairp(args) && pairp(alTail(args))) {
				return true
			} else {
				return xaRwNeedLoop(kind, rest, stk, 0)
			}
		case alSym("lambda"):
			if pairp(args) {
				return true
			} else {
				return xaRwNeedLoop(kind, rest, stk, 0)
			}
		default:
			hn := alStr(hd)
			if alEqual(hn, "__xa_vec_lit") {
				return xaRwNeedLoop(kind, rest, stk, 0)
			} else if (alEqual(hn, "__xa_uniq") || alEqual(hn, "__xa_setq")) {
				if pairp(alTail(args)) {
					return true
				} else {
					return xaRwNeedLoop(kind, rest, stk, 0)
				}
			} else {
				return xaRwNeedLoop(0, args, xaRwNeedPush(kind, rest, stk), 0)
			}
		}
	}
}

// Applies `xa-strip-la-list` across all module `defun` bodies so downstream `-O2` and codegen see clean guarded ASTs;
// a 4-slot record whose body stripping would rebuild unchanged (`xa-rw-need-loop` mode 0) is kept as is.
func xaStripLaDefuns(names any, funs any, st0 any) any {
	if (names == nil) {
		return funs
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		if ((frec == nil) ||
			(nth(3, frec) == nil) ||
			((alTail(alTail(alTail(alTail(frec)))) == nil) &&
				(xaRwNeedLoop(0, nth(3, frec), nil, 0) == nil))) {
			return xaStripLaDefuns(alTail(names), funs, st0)
		} else {
			fntps := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?gfntp:", fn), st0) }()
			tpset := func() any { if (fntps == nil) { return nil }; return xaStrListToAvl(fntps, nil) }()
			nbody := xaStripLaList(nth(3, frec), nil, st0, tpset)
			nrec := []any{nth(0, frec), nth(1, frec), nth(2, frec), nbody}
			return xaStripLaDefuns(alTail(names), xaSbPut(fn, nrec, funs), st0)
		}
	}
}

// Strips typed-let/bind/lambda annotation wrappers from `mod` when `" ?has_let_ann"` is set, emitting lambda runtime guards.
func xaStripLetAnnMod(mod any) any {
	tt := xaCmodTyptbl(mod)
	st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	if ((st == nil) || (xaSbGetVal(" ?has_let_ann", st) == nil)) {
		return mod
	} else {
		names := func() any { if alTruthy(xaSbHasP(" ?let_ann_fns", st)) { return xaSbGetVal(" ?let_ann_fns", st) }; return xaCmodXcmfunord(mod) }()
		nfuns := xaStripLaDefuns(names, xaCmodXcmfuns(mod), st)
		ntops := func() any {
			ts := xaCmodXcmtops(mod)
			if ((ts == nil) || (xaRwNeedLoop(0, ts, nil, 0) == nil)) {
				return ts
			} else {
				return xaStripLaList(ts, nil, st, nil)
			}
		}()
		v := alTail(alTail(alTail(mod)))
		mod1 := xaCmodWithV(mod, alPut(alPut(v, 0, nfuns), 4, ntops))
		nst := xaSbPut(
			" ?has_let_ann",
			nil,
			func() any { if alTruthy(xaSbHasP(" ?let_ann_fns", st)) { return alDel(st, " ?let_ann_fns") }; return st }(),
		)
		return xaCmodSetTyptbl(mod1, []any{alHead(tt), nst})
	}
}

// Explicit-stack validator enforcing `--strict-types` on one raw type expression: rejects explicit `any` and
// bare unparameterized containers (`vec`, `list`, `map`, `pair`, `pvec`, `fn`, `future`, `tuple`, generic user types).
func xaStrictCheckRawTypeLoop(stk any, st0 any, ctx any, what any) any {
	if (stk == nil) {
		return true
	} else {
		t0 := alHead(stk)
		rem := alTail(stk)
		if (t0 == nil) {
			return xaStrictCheckRawTypeLoop(rem, st0, ctx, what)
		} else if alTruthy(xaBorTypeP(t0)) {
			return xaStrictCheckRawTypeLoop(alCons(xaBorErase(t0), rem), st0, ctx, what)
		} else if (!(xaEffTokenName(t0) == nil)) {
			return xaStrictCheckRawTypeLoop(rem, st0, ctx, what)
		} else if symbolp(t0) {
			raws := stringDowncase(alStr(t0))
			low := func() any { if alTruthy(xaTypeIsUniqueP(t0)) { return xaTypeUniqueBase(t0) }; return raws }()
			if (alEqual(low, "any") || alEqual(low, "t")) {
				panic(alCat("Strict type error in ", alCat(ctx, alCat(": explicit '", alCat(low, alCat("' is forbidden in ", what))))))
			} else if alEqual(low, "pid") {
				panic(alCat("Strict type error in ", alCat(ctx, alCat(": bare pid requires a message type argument (pid M) in ", what))))
			} else if alTruthy(xaStrIn(
				low,
				"vec",
				"vector",
				"list",
				"map",
				"pair",
				"pvec",
				"fn",
				"function",
				"future",
				"tuple",
			)) {
				panic(alCat("Strict type error in ", alCat(ctx, alCat(": unparameterized container '", alCat(low, alCat("' is forbidden in ", what))))))
			} else if alTruthy(func() any {
				tm := func() any { if (st0 == nil) { return nil }; return xaSbGetVal(alCat(" ?typmeta:", low), st0) }()
				return ((!(tm == nil)) && (nth(0, tm) > 0))
			}()) {
				panic(alCat("Strict type error in ", alCat(ctx, alCat(": unparameterized generic type '", alCat(low, alCat("' is forbidden in ", what))))))
			} else {
				return xaStrictCheckRawTypeLoop(rem, st0, ctx, what)
			}
		} else if (pairp(t0) && symbolp(alHead(t0))) {
			hs := stringDowncase(alStr(alHead(t0)))
			if alEqual(hs, "quote") {
				return xaStrictCheckRawTypeLoop(rem, st0, ctx, what)
			} else if alEqual(hs, "fn") {
				args := alTail(t0)
				fps := func() any { if pairp(args) { return alHead(args) }; return nil }()
				fret := func() any { if (pairp(args) && pairp(alTail(args))) { return nth(1, args) }; return nil }()
				s1 := func() any { if alTruthy(xaProperListP(fps)) { return xaRevPrepend(fps, rem) }; return rem }()
				return xaStrictCheckRawTypeLoop(alCons(fret, s1), st0, ctx, what)
			} else {
				return xaStrictCheckRawTypeLoop(
					func() any { if alTruthy(xaProperListP(alTail(t0))) { return xaRevPrepend(alTail(t0), rem) }; return alCons(alTail(t0), rem) }(),
					st0,
					ctx,
					what,
				)
			}
		} else if pairp(t0) {
			return xaStrictCheckRawTypeLoop(alCons(alHead(t0), alCons(alTail(t0), rem)), st0, ctx, what)
		} else {
			return xaStrictCheckRawTypeLoop(rem, st0, ctx, what)
		}
	}
}

// Pushes post-expansion `let`/`let*` initializer expressions onto the `--strict-types` body walk stack without
// rejecting compiler-synthesized `__xa_*` bindings.
func xaStrictPushLetBnds(bnds any, rem any) any {
	if (pairp(bnds) == nil) {
		return rem
	} else {
		b := alHead(bnds)
		return xaStrictPushLetBnds(
			alTail(bnds),
			func() any { if (pairp(b) && pairp(alTail(b))) { return alCons(nth(1, b), rem) }; return rem }(),
		)
	}
}

// Pushes `case` clause bodies (skipping key datums like `quote`) onto the `--strict-types` body walk stack.
func xaStrictPushCaseCls(cls any, rem any) any {
	if (pairp(cls) == nil) {
		return rem
	} else {
		cl := alHead(cls)
		return xaStrictPushCaseCls(
			alTail(cls),
			func() any { if pairp(cl) { return xaRevPrepend(alTail(cl), rem) }; return rem }(),
		)
	}
}

// Pushes all `cond` clause test and body expressions onto the `--strict-types` body walk stack.
func xaStrictPushCondCls(cls any, rem any) any {
	if (pairp(cls) == nil) {
		return rem
	} else {
		cl := alHead(cls)
		return xaStrictPushCondCls(
			alTail(cls),
			func() any { if pairp(cl) { return xaRevPrepend(cl, rem) }; return rem }(),
		)
	}
}

// Validates all inline surface type annotations inside `exprs` (`let`, `lambda`, `mv-let`/`bind`) under `--strict-types`.
func xaStrictCheckBodyLoop(stk any, st0 any, fn any) any {
	if (stk == nil) {
		return true
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (pairp(e) == nil) {
			return xaStrictCheckBodyLoop(rem, st0, fn)
		} else {
			hd := alHead(e)
			args := alTail(e)
			if (symbolp(hd) == nil) {
				return xaStrictCheckBodyLoop(xaRevPrepend(e, rem), st0, fn)
			} else {
				hn := alStr(hd)
				if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
					return xaStrictCheckBodyLoop(rem, st0, fn)
				} else if (alEqual(hn, "__xa_uniq") &&
					pairp(alTail(args)) &&
					pairp(alTail(alTail(args))) &&
					pairp(nth(2, args)) &&
					alEqual(alHead(nth(2, args)), alSym("quote")) &&
					pairp(alTail(nth(2, args)))) {
					_ok := xaStrictCheckRawTypeLoop([]any{nth(1, nth(2, args))}, st0, fn, "let binding")
					return xaStrictCheckBodyLoop(alCons(nth(1, args), rem), st0, fn)
				} else if (alEqual(hn, "lambda") && pairp(args)) {
					lh := xaParseLambdaHdr(args)
					_pk := xaStrictCheckTypedBinders(nth(0, lh), st0, fn, "lambda parameter")
					_rk := func() any { if alTruthy(nth(2, lh)) { return xaStrictCheckRawTypeLoop([]any{nth(3, lh)}, st0, fn, "lambda return type") }; return true }()
					return xaStrictCheckBodyLoop(xaRevPrepend(nth(4, lh), rem), st0, fn)
				} else if (alEqual(hn, "mv-let") && pairp(args) && pairp(alTail(args))) {
					_bk := xaStrictCheckTypedBinders(alHead(args), st0, fn, "bind variable")
					return xaStrictCheckBodyLoop(alCons(nth(1, args), xaRevPrepend(alTail(alTail(args)), rem)), st0, fn)
				} else if ((alEqual(hn, "let") || alEqual(hn, "let*")) && pairp(args)) {
					return xaStrictCheckBodyLoop(
						xaRevPrepend(alTail(args), xaStrictPushLetBnds(alHead(args), rem)),
						st0,
						fn,
					)
				} else if (alEqual(hn, "case") && pairp(args)) {
					return xaStrictCheckBodyLoop(alCons(alHead(args), xaStrictPushCaseCls(alTail(args), rem)), st0, fn)
				} else if alEqual(hn, "cond") {
					return xaStrictCheckBodyLoop(xaStrictPushCondCls(args, rem), st0, fn)
				} else {
					return xaStrictCheckBodyLoop(xaRevPrepend(args, rem), st0, fn)
				}
			}
		}
	}
}

// Checks every explicitly typed binder `(x T)` in a `lambda` or `mv-let` binder list under `--strict-types`; the
// reserved element binder `__xa_re` of a generated element-refinement check is exempt (user code cannot bind it).
func xaStrictCheckTypedBinders(bs any, st0 any, fn any, what any) any {
	if (pairp(bs) == nil) {
		return true
	} else {
		b := alHead(bs)
		if (pairp(b) && pairp(alTail(b)) && (!(alEq(alHead(b), alSym("__xa_re"))))) {
			_ok := xaStrictCheckRawTypeLoop([]any{nth(1, b)}, st0, fn, alCat(what, alCat(" ", alStr(alHead(b)))))
			return xaStrictCheckTypedBinders(alTail(bs), st0, fn, what)
		} else {
			return xaStrictCheckTypedBinders(alTail(bs), st0, fn, what)
		}
	}
}

// Checks all parameter annotations of user function `fn` under `--strict-types`.
func xaStrictCheckFnParams(fn any, params any, rawps any, st0 any) any {
	if (params == nil) {
		return true
	} else {
		p := alHead(params)
		rt := func() any { if pairp(rawps) { return alHead(rawps) }; return nil }()
		if alTruthy(xaRestMarkerP(p)) {
			return xaStrictCheckFnParams(
				fn,
				alTail(params),
				func() any { if pairp(rawps) { return alTail(rawps) }; return nil }(),
				st0,
			)
		} else if (rt == nil) {
			panic(alCat("Strict type error in ", alCat(fn, alCat(": missing type annotation for parameter ", alStr(p)))))
		} else {
			_ok := xaStrictCheckRawTypeLoop([]any{rt}, st0, fn, alCat("parameter ", alStr(p)))
			return xaStrictCheckFnParams(
				fn,
				alTail(params),
				func() any { if pairp(rawps) { return alTail(rawps) }; return nil }(),
				st0,
			)
		}
	}
}

// Checks all field type annotations of a user `struct` or `data` variant list under `--strict-types`.
func xaStrictCheckFields(fts any, st0 any, ctx any) any {
	if (fts == nil) {
		return true
	} else if ((alHead(fts) == nil) || alEqual(alHead(fts), 0)) {
		panic(alCat("Strict type error in ", alCat(ctx, ": missing field type annotation")))
	} else {
		_ok := xaStrictCheckRawTypeLoop([]any{alHead(fts)}, st0, ctx, "field")
		return xaStrictCheckFields(alTail(fts), st0, ctx)
	}
}

// Checks every variant of a user `data` declaration under `--strict-types`.
func xaStrictCheckDataVars(vars any, st0 any, ctx any) any {
	if (vars == nil) {
		return true
	} else {
		v := alHead(vars)
		_ok := func() any { if pairp(v) { return xaStrictCheckFields(alTail(v), st0, ctx) }; return true }()
		return xaStrictCheckDataVars(alTail(vars), st0, ctx)
	}
}

// Checks all user `struct` and `data` definitions recorded under `" ?user_types"` for `--strict-types` (the
// compiler's metadata-only dyn structs, whose internal receiver slot is unnameable, are exempt).
func xaStrictCheckUserTypes(names any, st0 any) any {
	if (names == nil) {
		return true
	} else {
		nm := alHead(names)
		tm := xaSbGetVal(alCat(" ?typmeta:", nm), st0)
		if ((tm == nil) || alTruthy(xaTrdynNameP(nm))) {
			return xaStrictCheckUserTypes(alTail(names), st0)
		} else {
			_ok := func() any { if alTruthy(nth(3, tm)) { return xaStrictCheckDataVars(nth(2, tm), st0, alCat("data ", nm)) }; return xaStrictCheckFields(nth(2, tm), st0, alCat("struct ", nm)) }()
			return xaStrictCheckUserTypes(alTail(names), st0)
		}
	}
}

// Checks all user `(type Name ...)` alias targets recorded under `" ?user_taliases"` for `--strict-types`.
func xaStrictCheckUserTaliases(aliases any, st0 any) any {
	if (aliases == nil) {
		return true
	} else {
		al := alHead(aliases)
		_ok := xaStrictCheckRawTypeLoop([]any{alTail(al)}, st0, alCat("type ", alHead(al)), "alias target")
		return xaStrictCheckUserTaliases(alTail(aliases), st0)
	}
}

// Checks all non-stdlib, non-generated user `def`/`def-` declarations in `mod` under `--strict-types`.
func xaStrictCheckDefuns(names any, funs any, st0 any) any {
	if (names == nil) {
		return true
	} else {
		fn := alHead(names)
		frec := xaSbGetVal(fn, funs)
		skip := ((frec == nil) ||
			(nth(3, frec) == nil) ||
			((alLen(fn) >= 5) && alEqual(alSub(fn, 0, 5), "__xa_")) ||
			(!(xaSbGetVal(alCat(" ?std_fn:", fn), st0) == nil)) ||
			(!(xaSbGetVal(alCat(" ?genfn:", fn), st0) == nil)))
		if alTruthy(skip) {
			return xaStrictCheckDefuns(alTail(names), funs, st0)
		} else {
			params := nth(2, frec)
			body := nth(3, frec)
			ghit := xaSbGetVal(alCat(" ?gfn:", fn), st0)
			rawps := func() any { if (ghit == nil) { return nil }; return alHead(ghit) }()
			rawret := func() any { if (ghit == nil) { return nil }; return alTail(ghit) }()
			_pk := xaStrictCheckFnParams(fn, params, rawps, st0)
			_rk := func() any { if (rawret == nil) { return func() any { panic(alCat("Strict type error in ", alCat(fn, ": missing return type annotation"))) }() }; return xaStrictCheckRawTypeLoop([]any{rawret}, st0, fn, "return type") }()
			_bk := xaStrictCheckBodyLoop(body, st0, fn)
			return xaStrictCheckDefuns(alTail(names), funs, st0)
		}
	}
}

// Top-level `--strict-types` structural verifier enforcing explicit parameter/return/field types and forbidding
// `any` and bare unparameterized container types across user declarations and bodies.
func xaStrictCheckMod(mod any) any {
	tt := xaCmodTyptbl(mod)
	st0 := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
	_ut := xaStrictCheckUserTypes(
		func() any { if (st0 == nil) { return nil }; return xaSbGetVal(" ?user_types", st0) }(),
		st0,
	)
	_ua := xaStrictCheckUserTaliases(
		func() any { if (st0 == nil) { return nil }; return xaSbGetVal(" ?user_taliases", st0) }(),
		st0,
	)
	_ud := xaStrictCheckDefuns(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), st0)
	tops := xaCmodXcmtops(mod)
	if (tops == nil) {
		return true
	} else {
		return xaStrictCheckBodyLoop(tops, st0, "<top-level>")
	}
}

// Validation-only gradual/generic check for dropped dead functions: infers return types across `mod`'s reachable
// closure (`names`), then checks only `chk-names` (`dead`), skipping unused AST annotation-strip/f64abi materialization.
func xaInferTypesModChkSubset(mod any, chkNames any) any {
	_cf := xaCheckStrictNotcConflict(mod)
	strictP := xaCmodStrictTypesP(mod)
	tt0 := xaCmodTyptbl(mod)
	hasexp := alOr(strictP, func() any { return (!alTruthy(xaTypTableEmptyP(tt0))) })
	st0pre := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	untyped_ho := alAnd(
		(hasexp == nil),
		func() any {
			return alAnd(
				(!(st0pre == nil)),
				func() any {
					return alAnd(
						xaSbHasP(" ?has_ho_strong", st0pre),
						func() any {
							return ((xaCmodSandboxP(mod) == nil) && (xaSbHasP(" ?o2_transformed", st0pre) == nil))
						},
					)
				},
			)
		},
	)
	if ((hasexp == nil) &&
		(untyped_ho == nil) &&
		(xaCmodO2P(mod) == nil) &&
		(xaNteNeededP(st0pre) == nil)) {
		return true
	} else {
		ft0 := func() any { if (tt0 == nil) { return nil }; return alHead(tt0) }()
		st0 := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
		names := xaCmodXcmfunord(mod)
		funs := xaCmodXcmfuns(mod)
		synced := xaTypSyncFixLoop(names, funs, ft0, xaCmodXcmfixparams(mod))
		ft0s := alHead(synced)
		notc := (!(xaNthSafe(6, xaCmodCflags(mod)) == nil))
		_sck := func() any {
			if (alTruthy(strictP) &&
				(notc == nil) &&
				((st0 == nil) || (xaSbHasP(" ?o2_transformed", st0) == nil))) {
				return xaStrictCheckMod(mod)
			} else {
				return true
			}
		}()
		runGtyp := alAnd(
			(notc == nil),
			func() any {
				return alOr(
					untyped_ho,
					func() any {
						return alAnd(
							hasexp,
							func() any {
								return alAnd(
									alOr(
										strictP,
										func() any {
											return alOr(
												xaSbHasP(" ?has_gen", st0),
												func() any {
													return alOr(
														xaSbHasP(" ?has_ho", st0),
														func() any {
															return alOr(
																xaSbHasP(" ?has_ho_strong", st0),
																func() any {
																	return alAnd(xaNteNeededP(st0), func() any { return (xaSbHasP(" ?nt_erased", st0) == nil) })
																},
															)
														},
													)
												},
											)
										},
									),
									func() any {
										return ((st0 == nil) || (xaSbHasP(" ?o2_transformed", st0) == nil))
									},
								)
							},
						)
					},
				)
			},
		)
		ut0 := xaCmodUtbl(mod)
		msets := func() any {
			if alTruthy(notc) {
				return map[any]any{}
			} else if ((!(ut0 == nil)) && alTruthy(xaSbHasP(" ?saw_setq_scan", ut0))) {
				sfns := xaSbGetVal(" ?setq_fns", ut0)
				if (sfns == nil) {
					return map[any]any{}
				} else {
					return xaTypBuildMsets(sfns, funs, map[any]any{})
				}
			} else {
				return xaTypBuildMsets(names, funs, map[any]any{})
			}
		}()
		ft1 := func() any { if alTruthy(notc) { return ft0s }; return xaTypInferRound(names, funs, ft0s, st0, msets) }()
		ft2 := func() any { if (alTruthy(notc) || alEq(ft1, ft0s)) { return ft1 }; return xaTypInferRound(names, funs, ft1, st0, msets) }()
		ftc0 := func() any {
			if (alTruthy(notc) || alEq(ft0s, ft0)) {
				return ft2
			} else {
				fc1 := xaTypInferRound(names, funs, ft0, st0, msets)
				if alEq(fc1, ft0) {
					return fc1
				} else {
					return xaTypInferRound(names, funs, fc1, st0, msets)
				}
			}
		}()
		ftc := func() any { if alTruthy(notc) { return ft2 }; return xaXifMergeExtft(ftc0, st0) }()
		stg0 := func() any {
			if alTruthy(runGtyp) {
				s1 := xaSbPut(" ?xfglobs", xaCmodXcmglobs(mod), st0)
				if alTruthy(strictP) {
					return xaSbPut(" ?strict_tc", true, s1)
				} else {
					return s1
				}
			} else {
				return st0
			}
		}()
		if (alTruthy(hasexp) && (notc == nil)) {
			if alTruthy(xaTypChkDefunsPar(chkNames, funs, ftc, st0, msets, xaCmodSandboxP(mod))) {
				if alTruthy(runGtyp) {
					return xaGtypCheckModLimSub(names, chkNames, funs, nil, ftc, stg0, msets, xaGtypWorkLim(mod))
				} else {
					return true
				}
			} else {
				return nil
			}
		} else if alTruthy(runGtyp) {
			return xaGtypCheckModLimSub(names, chkNames, funs, nil, ftc, stg0, msets, xaGtypWorkLim(mod))
		} else {
			return true
		}
	}
}

// Core gradual/generic type inference and checking pass with optional type-check and `$f64` ABI gates,
// enforcing `--strict-types`, syncing fixparams, stripping let/bind/lambda annotations, and honoring `--no-typecheck`.
func xaInferTypesModOpts(mod any, doChk any, doF64abi any) any {
	return alHead(xaInferTypesModCore(mod, doChk, doF64abi, nil))
}

// Runs the generic checker now, or with `defer` returns it as a deferred `(gtyp names funs tops ft2 st0 msets wlim)`
// check: the checker only validates (it returns `t` or raises), so its verdict never changes the typed module. The
// check keeps the pre-strip `funs`/`tops`, so `xa-strip-let-ann-mod` never changes what it sees. A sandbox work budget
// (`wlim`) always checks inline.
func xaTypGtypRunOrDefer(defer_ any, names any, funs any, tops any, ft2 any, st0 any, msets any, wlim any) any {
	if (alTruthy(defer_) && (wlim == nil)) {
		return alCons(true, []any{alSym("gtyp"), names, funs, tops, ft2, st0, msets, wlim})
	} else {
		return alCons(xaGtypCheckModLim(names, funs, tops, ft2, st0, msets, wlim), nil)
	}
}

// `xa-infer-types-mod-opts` returning `(module . deferred-check)`: with `defer`, the generic checker is handed back as
// a `(gtyp ...)` check (see `xa-typ-gtyp-run-or-defer`) for the caller to run, else the check slot is `nil`. A deferred
// check has not run when the annotation strip raises, so a deferring caller must fall back to the canonical order.
func xaInferTypesModCore(mod any, doChk any, doF64abi any, defer_ any) any {
	_cf := xaCheckStrictNotcConflict(mod)
	strictP := xaCmodStrictTypesP(mod)
	tt0 := xaCmodTyptbl(mod)
	hasexp := alOr(strictP, func() any { return (!alTruthy(xaTypTableEmptyP(tt0))) })
	st0pre := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
	untyped_ho := alAnd(
		(hasexp == nil),
		func() any {
			return alAnd(
				(!(st0pre == nil)),
				func() any {
					return alAnd(
						xaSbHasP(" ?has_ho_strong", st0pre),
						func() any {
							return ((xaCmodSandboxP(mod) == nil) && (xaSbHasP(" ?o2_transformed", st0pre) == nil))
						},
					)
				},
			)
		},
	)
	fixp0 := xaCmodXcmfixparams(mod)
	if ((hasexp == nil) &&
		(untyped_ho == nil) &&
		(xaCmodO2P(mod) == nil) &&
		(xaNteNeededP(st0pre) == nil)) {
		if (fixp0 == nil) {
			return alCons(mod, nil)
		} else {
			names := xaCmodXcmfunord(mod)
			funs := xaCmodXcmfuns(mod)
			synced := xaTypSyncFixLoop(names, funs, nil, fixp0)
			v := alTail(alTail(alTail(mod)))
			mod1 := xaCmodWithV(mod, alPut(v, 17, alTail(synced)))
			return alCons(xaCmodSetTyptbl(mod1, []any{alHead(synced), nil}), nil)
		}
	} else {
		ft0 := func() any { if (tt0 == nil) { return nil }; return alHead(tt0) }()
		st0 := func() any { if (tt0 == nil) { return nil }; return alHead(alTail(tt0)) }()
		names := xaCmodXcmfunord(mod)
		funs := xaCmodXcmfuns(mod)
		synced := xaTypSyncFixLoop(names, funs, ft0, fixp0)
		ft0s := alHead(synced)
		notc := (!(xaNthSafe(6, xaCmodCflags(mod)) == nil))
		_sck := func() any {
			if (alTruthy(doChk) &&
				alTruthy(strictP) &&
				(notc == nil) &&
				((st0 == nil) || (xaSbHasP(" ?o2_transformed", st0) == nil))) {
				return xaStrictCheckMod(mod)
			} else {
				return true
			}
		}()
		runGtyp := alAnd(
			doChk,
			func() any {
				return alAnd(
					(notc == nil),
					func() any {
						return alOr(
							untyped_ho,
							func() any {
								return alAnd(
									hasexp,
									func() any {
										return alAnd(
											alOr(
												strictP,
												func() any {
													return alOr(
														xaSbHasP(" ?has_gen", st0),
														func() any {
															return alOr(
																xaSbHasP(" ?has_ho", st0),
																func() any {
																	return alOr(
																		xaSbHasP(" ?has_ho_strong", st0),
																		func() any {
																			return alAnd(xaNteNeededP(st0), func() any { return (xaSbHasP(" ?nt_erased", st0) == nil) })
																		},
																	)
																},
															)
														},
													)
												},
											),
											func() any {
												return ((st0 == nil) || (xaSbHasP(" ?o2_transformed", st0) == nil))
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
		ut0 := xaCmodUtbl(mod)
		msets := func() any {
			if alTruthy(notc) {
				return map[any]any{}
			} else if ((!(ut0 == nil)) && alTruthy(xaSbHasP(" ?saw_setq_scan", ut0))) {
				sfns := xaSbGetVal(" ?setq_fns", ut0)
				if (sfns == nil) {
					return map[any]any{}
				} else {
					return xaTypBuildMsets(sfns, funs, map[any]any{})
				}
			} else {
				return xaTypBuildMsets(names, funs, map[any]any{})
			}
		}()
		ft1 := func() any { if alTruthy(notc) { return ft0s }; return xaTypInferRound(names, funs, ft0s, st0, msets) }()
		ft2 := func() any { if (alTruthy(notc) || alEq(ft1, ft0s)) { return ft1 }; return xaTypInferRound(names, funs, ft1, st0, msets) }()
		ftc0 := func() any {
			if (alTruthy(notc) || (doChk == nil) || alEq(ft0s, ft0)) {
				return ft2
			} else {
				fc1 := xaTypInferRound(names, funs, ft0, st0, msets)
				if alEq(fc1, ft0) {
					return fc1
				} else {
					return xaTypInferRound(names, funs, fc1, st0, msets)
				}
			}
		}()
		ftc := func() any { if (alTruthy(notc) || (doChk == nil)) { return ft2 }; return xaXifMergeExtft(ftc0, st0) }()
		stg0 := func() any {
			if alTruthy(runGtyp) {
				s1 := xaSbPut(" ?xfglobs", xaCmodXcmglobs(mod), st0)
				if alTruthy(strictP) {
					return xaSbPut(" ?strict_tc", true, s1)
				} else {
					return s1
				}
			} else {
				return st0
			}
		}()
		okc := func() any {
			if (alTruthy(doChk) && alTruthy(hasexp) && (notc == nil)) {
				if alTruthy(xaTypChkDefunsPar(names, funs, ftc, st0, msets, xaCmodSandboxP(mod))) {
					tops := xaCmodXcmtops(mod)
					oktop := func() any {
						if (tops == nil) {
							return true
						} else {
							tmset := xaTypScanMsetLoop(tops, nil)
							return xaTypChkLoop(xaTypChkPushAll0(tops, nil, nil), []any{"<top>", ftc, st0, tmset, nil, funs})
						}
					}()
					if (alTruthy(oktop) && alTruthy(runGtyp)) {
						return xaTypGtypRunOrDefer(defer_, names, funs, tops, ftc, stg0, msets, xaGtypWorkLim(mod))
					} else {
						return alCons(oktop, nil)
					}
				} else {
					return alCons(nil, nil)
				}
			} else if alTruthy(runGtyp) {
				return xaTypGtypRunOrDefer(
					defer_,
					names,
					funs,
					xaCmodXcmtops(mod),
					ftc,
					stg0,
					msets,
					xaGtypWorkLim(mod),
				)
			} else {
				return alCons(true, nil)
			}
		}()
		if alTruthy(alHead(okc)) {
			v := alTail(alTail(alTail(mod)))
			mod1 := xaCmodWithV(mod, alPut(v, 17, alTail(synced)))
			mod2 := func() any { if (alTruthy(xaNteNeededP(st0)) && (xaSbHasP(" ?nt_erased", st0) == nil)) { return xaNteFinish(xaNteCmodWith(mod1, ft2, st0)) }; return xaCmodSetTyptbl(mod1, []any{ft2, st0}) }()
			mod3 := xaStripLetAnnMod(mod2)
			return alCons(xaNteAssertDone(func() any { if (alTruthy(doF64abi) && (notc == nil)) { return xaO2AttachF64abi(mod3) }; return mod3 }()), alTail(okc))
		} else {
			return alCons(mod, nil)
		}
	}
}

// Top-level gradual/generic type inference and checking pass syncing fixparams, running 2 infer rounds,
// checking, and attaching `$f64` ABI.
func xaInferTypesMod(mod any) any {
	return xaInferTypesModOpts(mod, true, true)
}

// Extern (sibling-module) function types recorded by the linker interface live
// under " ?extft" in the struct table. They only feed the static type check (so
// cross-module calls are checked like whole-program builds); they never enter
// the fn-type table that drives code generation / calling conventions.
// Merges sibling-module `" ?extft"` function signatures into a temporary checker `ft` map without
// overwriting local defs.
func xaXifMergeExtftLoop(es any, ft any) any {
	if (es == nil) {
		return ft
	} else {
		e := alHead(es)
		return xaXifMergeExtftLoop(
			alTail(es),
			func() any { if (xaSbGet(alHead(e), ft) == nil) { return xaSbPut(alHead(e), alTail(e), ft) }; return ft }(),
		)
	}
}

// Augments the static checker's `ft` map with cross-module extern signatures from `" ?extft"` while keeping
// codegen `ftypes` clean.
func xaXifMergeExtft(ft any, st any) any {
	h := xaSbGet(" ?extft", st)
	if (h == nil) {
		return ft
	} else {
		return xaXifMergeExtftLoop(alTail(h), ft)
	}
}

// Runs postorder return inference and bottom-flag discovery across `names`, then body-checks `chk-names` (subset or all).
func xaGtypCheckModLimSub(names any, chkNames any, funs any, tops any, ft2 any, st0 any, msets any, wlim any) any {
	hasGen := xaSbHasP(" ?has_gen", st0)
	st1 := func() any { if (st0 == nil) { return map[any]any{} }; return st0 }()
	keys := mapKeys(st1)
	ix := xaGtypIndexAll(keys, st1, map[any]any{}, map[any]any{}, map[any]any{}, nil, nil)
	gidx0 := nth(0, ix)
	tpidx0 := nth(1, ix)
	efidx0 := nth(2, ix)
	hasUstd := nth(3, ix)
	hasSd := nth(4, ix)
	gidx := func() any { if (alTruthy(hasGen) && (alLen(gidx0) > 0)) { return gidx0 }; return nil }()
	tpidx := func() any { if (alTruthy(hasGen) && (alLen(tpidx0) > 0)) { return tpidx0 }; return nil }()
	efidx := func() any { if (alTruthy(hasGen) && (alLen(efidx0) > 0)) { return efidx0 }; return nil }()
	alltp := func() any { if (gidx == nil) { return nil }; return xaSbGetVal(" ?all_tparams", st1) }()
	midx := func() any { if (gidx == nil) { return nil }; return xaGtypBuildMono(mapKeys(gidx), gidx, tpidx, efidx, alltp, st1, map[any]any{}) }()
	fnidx := func() any { if (ft2 == nil) { return nil }; return xaGtypBuildFt2Norm(mapKeys(ft2), ft2, gidx, hasGen, st1, map[any]any{}) }()
	st0a := alPut(alPut(alPut(alPut(alPut(alPut(alPut(st1, " ?gfn-index", gidx), " ?gfntp-index", tpidx), " ?gfneff-index", efidx), " ?gfn-mono", midx), " ?ft2-norm", fnidx), " ?has-user-std", hasUstd), " ?has-struct-data", hasSd)
	st0b := xaGtypWithNtNoms(
		keys,
		func() any {
			if alTruthy(hasGen) {
				return xaGtypWithFnNoms(
					keys,
					xaGtypWithPidNoms(
						keys,
						xaGtypWithClaimNoms(keys, xaGtypWithTvarNoms(keys, alPut(st0a, " ?gtyp-msets", msets))),
					),
				)
			} else {
				return st0a
			}
		}(),
	)
	evtbl := func() any { if alTruthy(hasGen) { return xaGtypEffvarTbl(keys, st0b) }; return nil }()
	st0_2 := func() any { if (evtbl == nil) { return st0b }; return alPut(st0b, " ?effcov", evtbl) }()
	eligible := xaGtypInferNames(names, funs, st0_2, hasGen, nil)
	c1 := func() any { if alTruthy(hasGen) { return xaGtypFlagCands(names, funs, st0_2, nil, true, nil) }; return nil }()
	f1 := func() any { if (c1 == nil) { return alCons(nil, 1) }; return xaGtypFlagsFix(c1, funs, ft2, st0_2, msets, xaGtypFlagsSeed(c1, nil), 0, wlim, 1) }()
	r3 := func() any { if (eligible == nil) { return f1 }; return xaGtypInferMod(names, eligible, funs, ft2, st0_2, hasGen, msets, wlim, f1) }()
	gr3 := alHead(r3)
	w3 := xaGtypChkDefuns(chkNames, funs, ft2, st0_2, hasGen, msets, gr3, wlim, alTail(r3))
	if (tops == nil) {
		return true
	} else {
		tmset := xaTypScanMsetLoop(tops, nil)
		tstate := xaGtypMakeState("<top>", funs, ft2, st0_2, tmset, gr3, nil, nil, wlim)
		tdyn := xaGtypChkLoop(
			xaGtypChkPushSeq(tops, alCons(nil, nil), nil, nil),
			tstate,
			xaGtypWithFn("<top>", xaGtypInitDyn(st0_2, wlim, w3)),
		)
		_dr := xaGtypEffTpDrain(tstate, tdyn)
		return true
	}
}

