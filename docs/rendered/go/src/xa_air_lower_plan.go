// [Alien pure view (go) | 160 fns, 0 structs | 0 effectful]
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

// Finalize a lowered expression value for the current tail/multi-value context and invoke the
// continuation machine.
func xaAirLReturn(vres any, inTail any, wantMv any, kstk any, st any) any {
	fr := xaAirLFinishVal(vres, inTail, wantMv, st)
	return xaAirLCont(alHead(fr), kstk, alTail(fr))
}

// Emit a `jump` to a control-flow join block, attaching `catch-result-count` when joining multi-value results.
func xaAirLJumpResult(jblk any, vals any, vres any, wantMv any, st any) any {
	jump := xaAirLJumpTerm(jblk, vals, st)
	if (wantMv <= 1) {
		return jump
	} else {
		return xaAirMkTerm(
			"jump",
			xaAirTermArgs(jump),
			nil,
			[]any{[]any{"catch-result-count", xaAirLResultCount(vres)}},
		)
	}
}

// Open a control-flow join block with fresh result parameters (plus mutable threads) and continue with
// its merged value(s).
func xaAirLOpenJoinReturn(jblk any, wantMv any, inTail any, rem any, st any) any {
	vr := xaAirLFreshValsLoop("mr_", wantMv, st, nil)
	pnames := alHead(vr)
	jparams := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(pnames, nil), nil)
	st1 := xaAirLOpenBlkMut(jblk, jparams, nil, alTail(vr))
	return xaAirLReturn(
		func() any { if (wantMv == 1) { return []any{alSym("ok"), alHead(pnames)} }; return []any{alSym("mv"), pnames, nil, []any{"join", jblk}} }(),
		inTail,
		wantMv,
		rem,
		st1,
	)
}

// Normalize an `(ok v)` or `(mv vs ...)` result to an exact list of `want-n` SSA variables, padding with
// `nil` or truncating.
func xaAirLResToVars(vres any, wantN any, st any) any {
	vs := func() any { if alEq(alHead(vres), alSym("ok")) { return []any{nth(1, vres)} }; return nth(1, vres) }()
	n := xaListLen(vs)
	if (n == wantN) {
		return alCons(vs, st)
	} else if (n < wantN) {
		return xaAirLPadValsLoop(vs, wantN, st, nil)
	} else {
		return alCons(xaAirLTakeN(vs, wantN, nil), st)
	}
}

// Check whether indirect closure calls may be marked `pure`: the per-function declared caps lack `!dyn`
// (bit 256) AND either the module-wide pure-clo flag is set or the capability checker already verified
// this module (pureclop = `'caps-verified`), so per-function declared caps are authoritative.
func xaAirLPureCloOkP(st any) any {
	return ((!(xaAirLStPureclop(st) == nil)) && ((xaAirLStFncaps(st) & 256) == 0))
}

// Return `((pure t))` when closure calls are statically known pure, otherwise `nil`.
func xaAirLCloCallAttrs(st any) any {
	if alTruthy(xaAirLPureCloOkP(st)) {
		return []any{[]any{"pure", true}}
	} else {
		return nil
	}
}

// Recognize a `case` catch-all clause key (`t` or `else`).
func xaAirLIsCaseDefaultP(hd any) any {
	return (alEq(hd, true) || (symbolp(hd) && alEqual(alStr(hd), "else")))
}

// Recognize an unshadowed `cond` default clause test (`t`, `else`, or `otherwise`).
func xaAirLIsCondDefaultP(tst any, env any, fnSigs any) any {
	return alOr(
		alAnd(alEq(tst, true), func() any { return xaAirLKwFreeP("t", env, fnSigs) }),
		func() any {
			return alOr(
				alAnd(
					symbolp(tst),
					func() any {
						return alAnd(alEqual(alStr(tst), "else"), func() any { return xaAirLKwFreeP("else", env, fnSigs) })
					},
				),
				func() any {
					return alAnd(
						symbolp(tst),
						func() any {
							return alAnd(
								alEqual(alStr(tst), "otherwise"),
								func() any {
									return xaAirLKwFreeP("otherwise", env, fnSigs)
								},
							)
						},
					)
				},
			)
		},
	)
}

// Emit `n` nested `h.arena.exit` instructions along a local `return-val` exit, promoting surviving
// result values out of each arena.
func xaAirLUnwindArenasLoop(n any, vars any, st any) any {
	if (n <= 0) {
		return alCons(vars, st)
	} else if (vars == nil) {
		nr := xaAirLEmitNil(st)
		er := xaAirLEmit1("ev", "val", "h.arena.exit", []any{[]any{alSym("var"), alHead(nr)}}, alTail(nr))
		return xaAirLUnwindArenasLoop(alWrap((n - 1)), nil, alTail(er))
	} else {
		er := xaAirLEmitMv("ev", xaListLen(vars), "h.arena.exit", xaAirLMapVars(vars, nil), nil, st)
		return xaAirLUnwindArenasLoop(alWrap((n - 1)), alHead(er), alTail(er))
	}
}

// Lower a sequential expression list (`progn`/body), discarding non-final results and forwarding tail/MV
// context to the last form.
func xaAirLEvalSeq(exprs any, env any, inTail any, wantMv any, kstk any, st any) any {
	if (exprs == nil) {
		nr := xaAirLEmitNil(st)
		return xaAirLReturn([]any{alSym("ok"), alHead(nr)}, inTail, wantMv, kstk, alTail(nr))
	} else if (alTail(exprs) == nil) {
		return xaAirLEval(alHead(exprs), env, inTail, wantMv, kstk, st)
	} else {
		return xaAirLEval(
			alHead(exprs),
			env,
			nil,
			1,
			alCons([]any{alSym("seq"), alTail(exprs), env, inTail, wantMv}, kstk),
			st,
		)
	}
}

// Check whether `args` of an `and` condition is the exact shadow-proof 61-bit fixnum guard pattern
// `((__xa_b_numberp x) (__xa_b_not (__xa_b_f64p x)) (__xa_b_>= x -2^60) (__xa_b_<= x 2^60-1))`, returning `x` or nil.
func xaAirLCondFixnumAndSym(args any) any {
	if (!(xaListLen(args) == 4)) {
		return nil
	} else {
		c0 := nth(0, args)
		if (!(pairp(c0) &&
			alTruthy(xaAirProperListP(c0)) &&
			(xaListLen(c0) == 2) &&
			alTruthy(xaAirLSymEq(alHead(c0), "__xa_b_numberp")) &&
			symbolp(nth(1, c0)) &&
			(!(nth(1, c0) == nil)) &&
			(!(alEq(nth(1, c0), true))))) {
			return nil
		} else {
			vs := nth(1, c0)
			cNf := nth(1, args)
			cLo := nth(2, args)
			cHi := nth(3, args)
			if (pairp(cNf) &&
				alTruthy(xaAirProperListP(cNf)) &&
				(xaListLen(cNf) == 2) &&
				alTruthy(xaAirLSymEq(alHead(cNf), "__xa_b_not")) &&
				alTruthy(func() any {
					nf1 := nth(1, cNf)
					return alAnd(
						pairp(nf1),
						func() any {
							return alAnd(
								xaAirProperListP(nf1),
								func() any {
									return alAnd(
										(xaListLen(nf1) == 2),
										func() any {
											return alAnd(xaAirLSymEq(alHead(nf1), "__xa_b_f64p"), func() any { return alEq(nth(1, nf1), vs) })
										},
									)
								},
							)
						},
					)
				}()) &&
				pairp(cLo) &&
				alTruthy(xaAirProperListP(cLo)) &&
				(xaListLen(cLo) == 3) &&
				alTruthy(xaAirLSymEq(alHead(cLo), "__xa_b_>=")) &&
				alEq(nth(1, cLo), vs) &&
				alEqual(nth(2, cLo), -1152921504606846976) &&
				pairp(cHi) &&
				alTruthy(xaAirProperListP(cHi)) &&
				(xaListLen(cHi) == 3) &&
				alTruthy(xaAirLSymEq(alHead(cHi), "__xa_b_<=")) &&
				alEq(nth(1, cHi), vs) &&
				alEqual(nth(2, cHi), 1152921504606846975)) {
				return vs
			} else {
				return nil
			}
		}
	}
}

// Return the immutable lexical variable name of symbol expression `e` when `allow` is true, else nil.
func xaAirLCondRefSym(allow any, e any, env any) any {
	if (alTruthy(allow) && symbolp(e) && (!(e == nil)) && (!(alEq(e, true)))) {
		sn := alStr(e)
		vh := xaSbGetVal(sn, env)
		if stringp(vh) {
			return sn
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Return the proven non-nil refinement kind of an elided `opt:<inner>` parameter named by symbol `e`, else nil.
func xaAirLKnownOptKind(e any, env any, st any) any {
	fb := xaAirLStFbip(st)
	if ((!pairp(fb)) ||
		(!pairp(alTail(fb))) ||
		(!pairp(alTail(alTail(fb)))) ||
		(!symbolp(e)) ||
		(e == nil) ||
		alEq(e, true)) {
		return nil
	} else {
		km := nth(2, fb)
		vh := xaSbGetVal(alStr(e), env)
		hit := func() any { if (stringp(vh) && (!(km == nil))) { return xaSbGetVal(vh, km) }; return nil }()
		if (pairp(hit) && alEq(alHead(hit), alSym("opt"))) {
			return alTail(hit)
		} else {
			return nil
		}
	}
}

// Lower a boolean condition directly into control-flow branches; under `-g` at the condition's own source line.
func xaAirLEvalCond(test any, env any, trueBlk any, falseBlk any, allowT any, allowF any, kstk any, st any) any {
	if (xaAirLStDbg(st) == nil) {
		return xaAirLEvalCondAt(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st)
	} else {
		return xaDwsLEvalCond(test, env, trueBlk, falseBlk, allowT, allowF, kstk, st)
	}
}

// Lower a boolean condition directly into control-flow branches
// (`and`/`or`/`not`/`null`/comparisons/`h.is`/plain-vec/raw-struct) with type-refinement propagation.
func xaAirLEvalCondAt(test any, env any, trueBlk any, falseBlk any, allowT any, allowF any, kstk any, st any) any {
	if (!(pairp(test) && alTruthy(xaAirProperListP(test)) && symbolp(alHead(test)))) {
		okind := func() any { if alTruthy(allowT) { return xaAirLKnownOptKind(test, env, st) }; return nil }()
		rsym := func() any { if (okind == nil) { return nil }; return xaAirLCondRefSym(allowT, test, env) }()
		return xaAirLEval(
			test,
			env,
			nil,
			1,
			alCons([]any{alSym("cond-val"), trueBlk, falseBlk, env, rsym, okind}, kstk),
			st,
		)
	} else {
		hn0 := alStr(alHead(test))
		isAlias := xaBiAliasP(hn0)
		hn := func() any { if alTruthy(isAlias) { return xaBiName(hn0) }; return hn0 }()
		args := alTail(test)
		fnSigs := xaAirLStFnsigs(st)
		if ((!alTruthy(isAlias)) && alEqual(hn, "and")) {
			fxSym := xaAirLCondFixnumAndSym(args)
			if (!(fxSym == nil)) {
				refSym := xaAirLCondRefSym(allowT, fxSym, env)
				return xaAirLEval(
					fxSym,
					env,
					nil,
					1,
					alCons([]any{alSym("cond-is"), "fix", refSym, trueBlk, falseBlk, env}, kstk),
					st,
				)
			} else if (args == nil) {
				st1 := xaAirLCloseBlk(xaAirLJumpTerm(trueBlk, nil, st), st)
				return xaAirLCont([]any{alSym("cond-done"), nil, true, nil, env, env}, kstk, st1)
			} else if (alTail(args) == nil) {
				return xaAirLEvalCond(alHead(args), env, trueBlk, falseBlk, allowT, allowF, kstk, st)
			} else {
				br := xaAirLFreshBlk("and_", st)
				nxt := alHead(br)
				st1 := alTail(br)
				return xaAirLEvalCond(
					alHead(args),
					env,
					nxt,
					falseBlk,
					true,
					nil,
					alCons([]any{alSym("cond-and-next"), nxt, alTail(args), env, trueBlk, falseBlk, allowT, allowF}, kstk),
					st1,
				)
			}
		} else if ((!alTruthy(isAlias)) && alEqual(hn, "or")) {
			if (args == nil) {
				st1 := xaAirLCloseBlk(xaAirLJumpTerm(falseBlk, nil, st), st)
				return xaAirLCont([]any{alSym("cond-done"), nil, nil, true, env, env}, kstk, st1)
			} else if (alTail(args) == nil) {
				return xaAirLEvalCond(alHead(args), env, trueBlk, falseBlk, allowT, allowF, kstk, st)
			} else {
				br := xaAirLFreshBlk("or_", st)
				nxt := alHead(br)
				st1 := alTail(br)
				return xaAirLEvalCond(
					alHead(args),
					env,
					trueBlk,
					nxt,
					nil,
					true,
					alCons([]any{alSym("cond-or-next"), nxt, alTail(args), env, trueBlk, falseBlk, allowT, allowF}, kstk),
					st1,
				)
			}
		} else if ((!alTruthy(isAlias)) && alEqual(hn, "progn")) {
			return xaAirLEvalCondBody(args, env, trueBlk, falseBlk, allowT, allowF, nil, kstk, st)
		} else if ((!alTruthy(isAlias)) &&
			(alEqual(hn, "let") || alEqual(hn, "let*")) &&
			alTruthy(xaAirLCondLetOkP(alEqual(hn, "let*"), args, st))) {
			return xaAirLEvalCondLet(alEqual(hn, "let*"), args, env, trueBlk, falseBlk, allowT, allowF, kstk, st)
		} else if ((!alTruthy(isAlias)) && alEqual(hn, "__xa_plain_vec_p") && (xaListLen(args) == 1)) {
			a0 := alHead(args)
			refSym := xaAirLCondRefSym(allowT, a0, env)
			return xaAirLEval(
				a0,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-plain-vec-p"), refSym, trueBlk, falseBlk, env}, kstk),
				st,
			)
		} else if ((!alTruthy(isAlias)) &&
			(alEqual(hn, "__xa_raw_f64_struct_p") || alEqual(hn, "__xa_raw_i64_struct_p")) &&
			(xaListLen(args) == 3) &&
			alTruthy(func() any {
				nf := nth(1, args)
				tagSym := xaAirLUnwrapTagSym(nth(2, args))
				return alAnd(
					numberp(nf),
					func() any {
						return alAnd(
							(!f64p(nf)),
							func() any {
								return alAnd(
									(nf >= 0),
									func() any {
										return alAnd(xaAirLFixnumFits((nf + 1)), func() any { return symbolp(tagSym) })
									},
								)
							},
						)
					},
				)
			}())) {
			sub := func() any { if alEqual(hn, "__xa_raw_f64_struct_p") { return 120 }; return 152 }()
			a0 := alHead(args)
			nf := nth(1, args)
			tagSym := xaAirLUnwrapTagSym(nth(2, args))
			refSym := xaAirLCondRefSym(allowT, a0, env)
			return xaAirLEval(
				a0,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-raw-struct-p"), sub, nf, tagSym, refSym, trueBlk, falseBlk, env}, kstk),
				st,
			)
		} else if ((!alTruthy(isAlias)) && (!(alTruthy(xaAirLKwFreeP(hn, env, fnSigs))))) {
			return xaAirLEval(
				test,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-val"), trueBlk, falseBlk, env, nil, nil}, kstk),
				st,
			)
		} else if (alEqual(hn, "not") && (xaListLen(args) == 1)) {
			return xaAirLEvalCond(
				alHead(args),
				env,
				falseBlk,
				trueBlk,
				allowF,
				allowT,
				alCons([]any{alSym("cond-swap")}, kstk),
				st,
			)
		} else if (alEqual(hn, "null") && (xaListLen(args) == 1)) {
			a0 := alHead(args)
			okind := func() any { if alTruthy(allowF) { return xaAirLKnownOptKind(a0, env, st) }; return nil }()
			rsym := func() any { if (okind == nil) { return nil }; return xaAirLCondRefSym(allowF, a0, env) }()
			return xaAirLEval(
				a0,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-null"), trueBlk, falseBlk, env, rsym, okind}, kstk),
				st,
			)
		} else if ((!(xaAirLCmpOp(hn) == nil)) && (xaListLen(args) == 2)) {
			cop := xaAirLCmpOp(hn)
			return xaAirLEval(
				alHead(args),
				env,
				nil,
				1,
				alCons([]any{alSym("cond-cmp-l"), cop, nth(1, args), env, trueBlk, falseBlk}, kstk),
				st,
			)
		} else if ((!(xaAirLPredKind(hn) == nil)) && (xaListLen(args) == 1)) {
			pk := xaAirLPredKind(hn)
			a0 := alHead(args)
			refSym := func() any { if (!(alEqual(pk, "number"))) { return xaAirLCondRefSym(allowT, a0, env) }; return nil }()
			return xaAirLEval(
				a0,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-is"), pk, refSym, trueBlk, falseBlk, env}, kstk),
				st,
			)
		} else {
			return xaAirLEval(
				test,
				env,
				nil,
				1,
				alCons([]any{alSym("cond-val"), trueBlk, falseBlk, env, nil, nil}, kstk),
				st,
			)
		}
	}
}

// Lower a `progn`/`let` body in test position: earlier forms as discarded values, the final form as the condition.
// `outer-env` is nil when the body binds nothing (its branch scopes then stand), else the scope of the `let` itself:
// the condition's scopes and refinement mention the `let` names, so the `cond-env-exit` frame reports `outer-env`.
func xaAirLEvalCondBody(body any, env any, trueBlk any, falseBlk any, allowT any, allowF any, outerEnv any, kstk any, st any) any {
	if (body == nil) {
		st1 := xaAirLCloseBlk(xaAirLJumpTerm(falseBlk, nil, st), st)
		oe := func() any { if (outerEnv == nil) { return env }; return outerEnv }()
		return xaAirLCont([]any{alSym("cond-done"), nil, nil, true, oe, oe}, kstk, st1)
	} else if (alTail(body) == nil) {
		return xaAirLEvalCond(
			alHead(body),
			env,
			trueBlk,
			falseBlk,
			allowT,
			allowF,
			func() any { if (outerEnv == nil) { return kstk }; return alCons([]any{alSym("cond-env-exit"), outerEnv}, kstk) }(),
			st,
		)
	} else {
		return xaAirLEval(
			alHead(body),
			env,
			nil,
			1,
			alCons([]any{alSym("cond-seq"), alTail(body), env, trueBlk, falseBlk, allowT, allowF, outerEnv}, kstk),
			st,
		)
	}
}

// True for a well-formed `let`/`let*` (proper binding list, every binding parseable, no duplicate `let` names) that
// binds no `__xa_setq`-assigned name (whose mutable slot would add block arguments to the condition's edges).
func xaAirLCondLetOkP(seqP any, args any, st any) any {
	return alAnd(
		pairp(args),
		func() any {
			return alAnd(
				xaAirProperListP(alHead(args)),
				func() any {
					return alAnd(
						xaAirLCondLetBindsOkP(alHead(args), xaAirLStSetqnames(st)),
						func() any {
							return alOr(
								seqP,
								func() any {
									return (!(alTruthy(xaAirErrP(xaAirLCheckLetBinds(alHead(args), map[any]any{})))))
								},
							)
						},
					)
				},
			)
		},
	)
}

// True when every binding parses and none of the bound names is in the setq name set `sq`.
func xaAirLCondLetBindsOkP(bs any, sq any) any {
	if (bs == nil) {
		return true
	} else {
		bn := xaAirLLetBindName(alHead(bs))
		return alAnd(
			(!(bn == nil)),
			func() any {
				return alAnd(
					((sq == nil) || (xaSbHasP(alHead(bn), sq) == nil)),
					func() any {
						return xaAirLCondLetBindsOkP(alTail(bs), sq)
					},
				)
			},
		)
	}
}

// Lower a well-formed `let`/`let*` in test position: bindings evaluate exactly as in value position, then the body
// runs in test position (`xa-air-l-eval-cond-body`) and the branch scopes revert to `env`.
func xaAirLEvalCondLet(seqP any, args any, env any, trueBlk any, falseBlk any, allowT any, allowF any, kstk any, st any) any {
	bs := alHead(args)
	body := alTail(args)
	if (bs == nil) {
		return xaAirLEvalCondBody(body, env, trueBlk, falseBlk, allowT, allowF, nil, kstk, st)
	} else {
		b0 := xaAirLLetBindName(alHead(bs))
		return xaAirLEval(
			nth(1, b0),
			env,
			nil,
			1,
			alCons(func() any {
				if alTruthy(seqP) {
					return []any{
						alSym("cond-letstar-rhs"),
						alHead(b0),
						alTail(bs),
						body,
						env,
						trueBlk,
						falseBlk,
						allowT,
						allowF,
						env,
					}
				} else {
					return []any{
						alSym("cond-let-rhs"),
						alHead(b0),
						alTail(bs),
						nil,
						body,
						env,
						trueBlk,
						falseBlk,
						allowT,
						allowF,
					}
				}
			}(), kstk),
			st,
		)
	}
}

// Emit a chain of `h.null?`/`h.eq`/`h.equal` branches testing a `case` subject against one clause's literal keys.
func xaAirLEvalCaseKeys(keys any, subj any, hitBlk any, nextBlk any, env any, kstk any, st any) any {
	if (keys == nil) {
		st1 := xaAirLCloseBlk(xaAirLJumpTerm(nextBlk, nil, st), st)
		return xaAirLCont([]any{alSym("case-keys-done")}, kstk, st1)
	} else {
		k := alHead(keys)
		rem := alTail(keys)
		kr := func() any {
			if (k == nil) {
				return xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), subj}}, st)
			} else if alEq(k, true) {
				r0 := xaAirLEmitT(st)
				r1 := xaAirLEmit1(
					"c",
					"b1",
					"h.eq",
					[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
					alTail(r0),
				)
				return r1
			} else if (numberp(k) && alTruthy(xaAirLFixnumFits(k))) {
				r0 := xaAirLEmitInt(k, st)
				r1 := xaAirLEmit1(
					"c",
					"b1",
					"h.eq",
					[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
					alTail(r0),
				)
				return r1
			} else if symbolp(k) {
				r0 := xaAirLEmitSym(alStr(k), st)
				r1 := xaAirLEmit1(
					"c",
					"b1",
					"h.eq",
					[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
					alTail(r0),
				)
				return r1
			} else {
				r0 := xaAirLQuoteEval(k, st)
				r1 := xaAirLEmit1(
					"c",
					"b1",
					"h.equal",
					[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
					alTail(r0),
				)
				return r1
			}
		}()
		cvar := alHead(kr)
		st1 := alTail(kr)
		if (rem == nil) {
			st2 := xaAirLCloseBlk(xaAirLBrTerm(cvar, hitBlk, nextBlk, st1), st1)
			return xaAirLCont([]any{alSym("case-keys-done")}, kstk, st2)
		} else {
			br := xaAirLFreshBlk("ck_", st1)
			nk := alHead(br)
			__th_1 := br
			__th_2 := alTail(__th_1)
			__th_3 := xaAirLCloseBlk(xaAirLBrTerm(cvar, hitBlk, nk, alTail(br)), __th_2)
			__th_4 := xaAirLOpenBlkMut(nk, nil, nil, __th_3)
			return xaAirLEvalCaseKeys(rem, subj, hitBlk, nextBlk, env, kstk, __th_4)
		}
	}
}

// Advance lowering through `case` clauses one by one, dispatching key tests or default/fallback `nil` arms.
func xaAirLStepCaseClause(cls any, subj any, env any, inTail any, wantMv any, jblk any, jcnt any, kstk any, st any) any {
	if (cls == nil) {
		nr := xaAirLEmitNil(st)
		return xaAirLReturn(
			[]any{alSym("ok"), alHead(nr)},
			inTail,
			wantMv,
			alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
			alTail(nr),
		)
	} else {
		cl := alHead(cls)
		rem := alTail(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: malformed case clause"}, kstk, st)
		} else {
			hd := alHead(cl)
			body := alTail(cl)
			if alTruthy(xaAirLIsCaseDefaultP(hd)) {
				return xaAirLEvalSeq(
					body,
					env,
					inTail,
					wantMv,
					alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
					st,
				)
			} else if (pairp(hd) && (!alTruthy(xaAirProperListP(hd)))) {
				return xaAirLCont([]any{alSym("err"), "air-lower: malformed case key list"}, kstk, st)
			} else {
				keys := func() any {
					if (hd == nil) {
						return nil
					} else if pairp(hd) {
						return hd
					} else {
						return []any{hd}
					}
				}()
				if (keys == nil) {
					return xaAirLStepCaseClause(rem, subj, env, inTail, wantMv, jblk, jcnt, kstk, st)
				} else {
					brh := xaAirLFreshBlk("chit_", st)
					hitB := alHead(brh)
					brn := xaAirLFreshBlk("cnxt_", alTail(brh))
					nxtB := alHead(brn)
					st1 := alTail(brn)
					return xaAirLEvalCaseKeys(
						keys,
						subj,
						hitB,
						nxtB,
						env,
						alCons([]any{alSym("case-after-keys"), hitB, nxtB, body, rem, subj, env, inTail, wantMv, jblk, jcnt}, kstk),
						st1,
					)
				}
			}
		}
	}
}

// Advance lowering through `cond` clauses, handling default clauses, 1-element value-returning tests,
// and guarded test/body arms.
func xaAirLStepCondClause(cls any, env any, inTail any, wantMv any, jblk any, jcnt any, kstk any, st any) any {
	if (cls == nil) {
		nr := xaAirLEmitNil(st)
		return xaAirLReturn(
			[]any{alSym("ok"), alHead(nr)},
			inTail,
			wantMv,
			alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
			alTail(nr),
		)
	} else {
		cl := alHead(cls)
		rem := alTail(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLCont([]any{alSym("err"), "air-lower: malformed cond clause"}, kstk, st)
		} else {
			tst := alHead(cl)
			body := alTail(cl)
			if alTruthy(xaAirLIsCondDefaultP(tst, env, xaAirLStFnsigs(st))) {
				if (body == nil) {
					tr := xaAirLEmitT(st)
					return xaAirLReturn(
						[]any{alSym("ok"), alHead(tr)},
						inTail,
						wantMv,
						alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
						alTail(tr),
					)
				} else {
					return xaAirLEvalSeq(
						body,
						env,
						inTail,
						wantMv,
						alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
						st,
					)
				}
			} else if ((!(body == nil)) && (numberp(tst) || stringp(tst))) {
				return xaAirLEvalSeq(
					body,
					env,
					inTail,
					wantMv,
					alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
					st,
				)
			} else if (body == nil) {
				return xaAirLEval(
					tst,
					env,
					nil,
					1,
					alCons([]any{alSym("cond-1test"), rem, env, inTail, wantMv, jblk, jcnt}, kstk),
					st,
				)
			} else {
				brt := xaAirLFreshBlk("cth_", st)
				thnB := alHead(brt)
				bre := xaAirLFreshBlk("cel_", alTail(brt))
				elsB := alHead(bre)
				st1 := alTail(bre)
				return xaAirLEvalCond(
					tst,
					env,
					thnB,
					elsB,
					true,
					true,
					alCons([]any{alSym("cond-after-test"), thnB, elsB, body, rem, env, inTail, wantMv, jblk, jcnt}, kstk),
					st1,
				)
			}
		}
	}
}

// Return t when `rt-name` is one of the 13 scalar FFI builtins lowered inline to AIR-L.
func xaAirLFfiInlineP(rtName any) any {
	return (alEqual(rtName, "rt_ffi_ptr_add") ||
		alEqual(rtName, "rt_ffi_read_i64") ||
		alEqual(rtName, "rt_ffi_read_i64_fx") ||
		alEqual(rtName, "rt_ffi_write_i64") ||
		alEqual(rtName, "rt_ffi_read_i32") ||
		alEqual(rtName, "rt_ffi_read_u32") ||
		alEqual(rtName, "rt_ffi_write_i32") ||
		alEqual(rtName, "rt_ffi_read_u8") ||
		alEqual(rtName, "rt_ffi_write_u8") ||
		alEqual(rtName, "rt_ffi_read_u32_be") ||
		alEqual(rtName, "rt_ffi_write_u32_be") ||
		alEqual(rtName, "rt_ffi_read_u64_be") ||
		alEqual(rtName, "rt_ffi_write_u64_be"))
}

// Shared helper: convert the fixnum-sum result `(sum . st)` from `xa-air-l-emit-ffi-addr-guard` into a
// cap-ffi-tagged raw foreign pointer; returns `(ptr-var . st)` for the open fast block.
func xaAirLEmitFfiAddrPtr(gr any) any {
	addr := xaAirLEmit1(
		"ffa",
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(gr)}, []any{alSym("imm-i"), 3}},
		alTail(gr),
	)
	return xaAirLEmit1Attrs(
		"ffp",
		"ptr",
		"l.i64.to.ptr",
		[]any{[]any{alSym("var"), alHead(addr)}},
		[]any{[]any{"cap", "ffi"}},
		alTail(addr),
	)
}

// Shared helper: from `(sum wp wo st)` produced by `xa-air-l-emit-ffi-addr-guard`, emit base `ptr`
// (`(l.i64.to.ptr (l.shr wp 3))`) and signed byte offset `(l.sar wo 3)` returning `(list ptr off st)`.
// local
func xaAirLEmitFfiBaseOff(wp any, wo any, st any) any {
	base := xaAirLEmit1("ffb", "i64", "l.shr", []any{[]any{alSym("var"), wp}, []any{alSym("imm-i"), 3}}, st)
	ptr := xaAirLEmit1Attrs(
		"ffp",
		"ptr",
		"l.i64.to.ptr",
		[]any{[]any{alSym("var"), alHead(base)}},
		[]any{[]any{"cap", "ffi"}},
		alTail(base),
	)
	off := xaAirLEmit1(
		"ffo",
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), wo}, []any{alSym("imm-i"), 3}},
		alTail(ptr),
	)
	return []any{alHead(ptr), alHead(off), alTail(off)}
}

// Guard inline scalar FFI base pointer and offset as fixnums with `wp > 0` and non-wrapping sum; branch to
// `b-cold` on any edge case and leave the fast block open returning `(list sum wp wo st)`.
func xaAirLEmitFfiAddrGuard(pv any, offv any, allowZeroSumP any, bCold any, st any) any {
	wpr := xaAirLEmit1("fpw", "i64", "l.val.bits", []any{[]any{alSym("var"), pv}}, st)
	wp := alHead(wpr)
	ptg := xaAirLEmit1(
		"fpt",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), wp}, []any{alSym("imm-i"), 7}},
		alTail(wpr),
	)
	pfix := xaAirLEmit1(
		"fpf",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(ptg)}, []any{alSym("imm-i"), 0}},
		alTail(ptg),
	)
	bp1 := xaAirLFreshBlk("ffp_", alTail(pfix))
	st1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(pfix)},
				[]any{alSym("blk-ref"), alHead(bp1), nil},
				[]any{alSym("blk-ref"), bCold, nil},
			},
			nil,
			nil,
		),
		alTail(bp1),
	)
	st1o := xaAirLOpenBlk(alHead(bp1), nil, nil, st1)
	ppos := xaAirLEmit1("fpp", "b1", "l.gt", []any{[]any{alSym("var"), wp}, []any{alSym("imm-i"), 0}}, st1o)
	bp2 := xaAirLFreshBlk("ffo_", alTail(ppos))
	st2 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(ppos)},
				[]any{alSym("blk-ref"), alHead(bp2), nil},
				[]any{alSym("blk-ref"), bCold, nil},
			},
			nil,
			nil,
		),
		alTail(bp2),
	)
	st2o := xaAirLOpenBlk(alHead(bp2), nil, nil, st2)
	wor := xaAirLEmit1("fow", "i64", "l.val.bits", []any{[]any{alSym("var"), offv}}, st2o)
	wo := alHead(wor)
	otg := xaAirLEmit1(
		"fot",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), wo}, []any{alSym("imm-i"), 7}},
		alTail(wor),
	)
	ofix := xaAirLEmit1(
		"fof",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(otg)}, []any{alSym("imm-i"), 0}},
		alTail(otg),
	)
	bp3 := xaAirLFreshBlk("ffs_", alTail(ofix))
	st3 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(ofix)},
				[]any{alSym("blk-ref"), alHead(bp3), nil},
				[]any{alSym("blk-ref"), bCold, nil},
			},
			nil,
			nil,
		),
		alTail(bp3),
	)
	st3o := xaAirLOpenBlk(alHead(bp3), nil, nil, st3)
	sumr := xaAirLEmit1(
		"fsu",
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), wp}, []any{alSym("var"), wo}},
		st3o,
	)
	sum := alHead(sumr)
	sok := xaAirLEmit1(
		"fsk",
		"b1",
		func() any { if alTruthy(allowZeroSumP) { return "l.ge" }; return "l.gt" }(),
		[]any{[]any{alSym("var"), sum}, []any{alSym("imm-i"), 0}},
		alTail(sumr),
	)
	bfast := xaAirLFreshBlk("fff_", alTail(sok))
	st4 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(sok)},
				[]any{alSym("blk-ref"), alHead(bfast), nil},
				[]any{alSym("blk-ref"), bCold, nil},
			},
			nil,
			nil,
		),
		alTail(bfast),
	)
	return []any{sum, wp, wo, xaAirLOpenBlk(alHead(bfast), nil, nil, st4)}
}

// Guard an inline FFI write value as a fixnum (and in `[0..255]` when `u8-p` is true), branching to
// `b-cold` on failure and returning `(wv . st)` in the open fast block.
func xaAirLEmitFfiValGuard(vv any, u8P any, bCold any, st any) any {
	wvr := xaAirLEmit1("fvw", "i64", "l.val.bits", []any{[]any{alSym("var"), vv}}, st)
	wv := alHead(wvr)
	vtg := xaAirLEmit1(
		"fvt",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 7}},
		alTail(wvr),
	)
	vfix := xaAirLEmit1(
		"fvf",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(vtg)}, []any{alSym("imm-i"), 0}},
		alTail(vtg),
	)
	bv1 := xaAirLFreshBlk("ffv_", alTail(vfix))
	st1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(vfix)},
				[]any{alSym("blk-ref"), alHead(bv1), nil},
				[]any{alSym("blk-ref"), bCold, nil},
			},
			nil,
			nil,
		),
		alTail(bv1),
	)
	st1o := xaAirLOpenBlk(alHead(bv1), nil, nil, st1)
	if (u8P == nil) {
		return alCons(wv, st1o)
	} else {
		vok := xaAirLEmit1(
			"fvu",
			"b1",
			"l.ule",
			[]any{[]any{alSym("var"), wv}, []any{alSym("imm-i"), 2040}},
			st1o,
		)
		bv2 := xaAirLFreshBlk("ffb_", alTail(vok))
		st2 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(vok)},
					[]any{alSym("blk-ref"), alHead(bv2), nil},
					[]any{alSym("blk-ref"), bCold, nil},
				},
				nil,
				nil,
			),
			alTail(bv2),
		)
		return alCons(wv, xaAirLOpenBlk(alHead(bv2), nil, nil, st2))
	}
}

// Emit the cold `call.rt` fallback block for an inline scalar FFI op and open `b-join` with its `val` result.
func xaAirLEmitFfiColdJoin(rtName any, vnames any, bCold any, bJoin any, st any) any {
	stc := xaAirLOpenBlk(bCold, nil, []any{"cold"}, st)
	cargs := alCons([]any{alSym("imm-sym"), rtName}, xaAirLMapVars(vnames, nil))
	cr := xaAirLEmit1Attrs("ffc", "val", "call.rt", cargs, []any{[]any{"cap", "ffi"}}, stc)
	st1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(cr)}}}},
			nil,
			nil,
		),
		alTail(cr),
	)
	resr := xaAirLFreshVal("ffr_", st1)
	return alCons(alHead(resr), xaAirLOpenBlk(bJoin, []any{[]any{alHead(resr), "val", nil}}, nil, alTail(resr)))
}

// Lower 32-bit scalar FFI ops (`rt_ffi_read_i32`, `rt_ffi_read_u32`, `rt_ffi_read_u32_be`, `rt_ffi_write_i32`, `rt_ffi_write_u32_be`) to inline AIR-L.
// local
func xaAirLEmitFfiI32(rtName any, pv any, offv any, vnames any, bCold any, bJoin any, st0 any) any {
	if (alEqual(rtName, "rt_ffi_write_i32") || alEqual(rtName, "rt_ffi_write_u32_be")) {
		beP := alEqual(rtName, "rt_ffi_write_u32_be")
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		vr := xaAirLEmitFfiValGuard(nth(2, vnames), nil, bCold, nth(3, gr))
		iv := xaAirLEmit1(
			"ffi",
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(vr)}, []any{alSym("imm-i"), 3}},
			alTail(vr),
		)
		ok := func() any {
			if alTruthy(beP) {
				return xaAirLEmit1(
					"ffq",
					"b1",
					"l.ule",
					[]any{[]any{alSym("var"), alHead(iv)}, []any{alSym("imm-i"), 4294967295}},
					alTail(iv),
				)
			} else {
				adj := xaAirLEmit1(
					"ffa",
					"i64",
					"l.add",
					[]any{[]any{alSym("var"), alHead(iv)}, []any{alSym("imm-i"), 2147483648}},
					alTail(iv),
				)
				return xaAirLEmit1(
					"ffq",
					"b1",
					"l.ule",
					[]any{[]any{alSym("var"), alHead(adj)}, []any{alSym("imm-i"), 6442450943}},
					alTail(adj),
				)
			}
		}()
		bok := xaAirLFreshBlk("ffok_", alTail(ok))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(ok)},
					[]any{alSym("blk-ref"), alHead(bok), nil},
					[]any{alSym("blk-ref"), bCold, nil},
				},
				nil,
				nil,
			),
			alTail(bok),
		)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), xaAirLOpenBlk(alHead(bok), nil, nil, st1))
		wv0 := xaAirLEmit1(
			"ffw",
			"i32",
			"l.trunc",
			[]any{[]any{alSym("imm-type"), "i32"}, []any{alSym("var"), alHead(iv)}},
			nth(2, bo),
		)
		wv := func() any { if alTruthy(beP) { return xaAirLEmit1("ffbs", "i32", "l.bswap", []any{[]any{alSym("var"), alHead(wv0)}}, alTail(wv0)) }; return wv0 }()
		sts := xaAirLEmit0(
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), "i32"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
				[]any{alSym("var"), alHead(wv)},
			},
			alTail(wv),
		)
		nr := xaAirLEmitNil(sts)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(nr)}}}},
				nil,
				nil,
			),
			alTail(nr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else {
		beP := alEqual(rtName, "rt_ffi_read_u32_be")
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), nth(3, gr))
		wr0 := xaAirLEmit1(
			"ffw",
			"i32",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i32"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
			},
			nth(2, bo),
		)
		wr := func() any { if alTruthy(beP) { return xaAirLEmit1("ffbs", "i32", "l.bswap", []any{[]any{alSym("var"), alHead(wr0)}}, alTail(wr0)) }; return wr0 }()
		exop := func() any { if alEqual(rtName, "rt_ffi_read_i32") { return "l.sext" }; return "l.zext" }()
		xr := xaAirLEmit1(
			"ffz",
			"i64",
			exop,
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(wr)}},
			alTail(wr),
		)
		sh := xaAirLEmit1(
			"ffh",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(xr)}, []any{alSym("imm-i"), 3}},
			alTail(xr),
		)
		fwr := xaAirLEmit1Attrs(
			"ffx",
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sh)}},
			[]any{[]any{"tag0", true}},
			alTail(sh),
		)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(fwr)}}}},
				nil,
				nil,
			),
			alTail(fwr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	}
}

// Lower big-endian 64-bit unsigned FFI ops (`rt_ffi_read_u64_be`, `rt_ffi_write_u64_be`) to inline AIR-L with `l.bswap`.
// local
func xaAirLEmitFfiU64Be(rtName any, pv any, offv any, vnames any, bCold any, bJoin any, st0 any) any {
	if alEqual(rtName, "rt_ffi_write_u64_be") {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		vr := xaAirLEmitFfiValGuard(nth(2, vnames), nil, bCold, nth(3, gr))
		ok := xaAirLEmit1(
			"ffq",
			"b1",
			"l.ge",
			[]any{[]any{alSym("var"), alHead(vr)}, []any{alSym("imm-i"), 0}},
			alTail(vr),
		)
		bok := xaAirLFreshBlk("ffok_", alTail(ok))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(ok)},
					[]any{alSym("blk-ref"), alHead(bok), nil},
					[]any{alSym("blk-ref"), bCold, nil},
				},
				nil,
				nil,
			),
			alTail(bok),
		)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), xaAirLOpenBlk(alHead(bok), nil, nil, st1))
		iv := xaAirLEmit1(
			"ffi",
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(vr)}, []any{alSym("imm-i"), 3}},
			nth(2, bo),
		)
		sw := xaAirLEmit1("ffbs", "i64", "l.bswap", []any{[]any{alSym("var"), alHead(iv)}}, alTail(iv))
		sts := xaAirLEmit0(
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
				[]any{alSym("var"), alHead(sw)},
			},
			alTail(sw),
		)
		nr := xaAirLEmitNil(sts)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(nr)}}}},
				nil,
				nil,
			),
			alTail(nr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), nth(3, gr))
		raw0 := xaAirLEmit1(
			"ffv",
			"i64",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
			},
			nth(2, bo),
		)
		raw := xaAirLEmit1("ffbs", "i64", "l.bswap", []any{[]any{alSym("var"), alHead(raw0)}}, alTail(raw0))
		fits := xaAirLEmit1(
			"ffq",
			"b1",
			"l.ult",
			[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), 1152921504606846976}},
			alTail(raw),
		)
		bok := xaAirLFreshBlk("ffok_", alTail(fits))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(fits)},
					[]any{alSym("blk-ref"), alHead(bok), nil},
					[]any{alSym("blk-ref"), bCold, nil},
				},
				nil,
				nil,
			),
			alTail(bok),
		)
		sh := xaAirLEmit1(
			"ffh",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), 3}},
			xaAirLOpenBlk(alHead(bok), nil, nil, st1),
		)
		fwr := xaAirLEmit1Attrs(
			"ffx",
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sh)}},
			[]any{[]any{"tag0", true}},
			alTail(sh),
		)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(fwr)}}}},
				nil,
				nil,
			),
			alTail(fwr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	}
}

// Lower scalar integer FFI builtins (`ffi-ptr-add`, `ffi-read/write-i64`, `ffi-read-i64-fx`, `ffi-read/write-i32/u32`, `ffi-read/write-u32/u64-be`, `ffi-read/write-u8`) to inline AIR-L fast paths,
// using `call.rt rt_ffi_*` on edge cases and, for memory accesses, in a Tier-1 sandbox (its entry gate refuses).
func xaAirLEmitFfiScalar(rtName any, vnames any, st any) any {
	bc := xaAirLFreshBlk("ffcl_", st)
	bj := xaAirLFreshBlk("ffjn_", alTail(bc))
	bCold := alHead(bc)
	bJoin := alHead(bj)
	st0 := func() any { if alEqual(rtName, "rt_ffi_ptr_add") { return alTail(bj) }; return xaAirLEmitSb2Br(bCold, alTail(bj)) }()
	pv := nth(0, vnames)
	offv := nth(1, vnames)
	if (alEqual(rtName, "rt_ffi_read_i32") ||
		alEqual(rtName, "rt_ffi_read_u32") ||
		alEqual(rtName, "rt_ffi_write_i32") ||
		alEqual(rtName, "rt_ffi_read_u32_be") ||
		alEqual(rtName, "rt_ffi_write_u32_be")) {
		return xaAirLEmitFfiI32(rtName, pv, offv, vnames, bCold, bJoin, st0)
	} else if (alEqual(rtName, "rt_ffi_read_u64_be") || alEqual(rtName, "rt_ffi_write_u64_be")) {
		return xaAirLEmitFfiU64Be(rtName, pv, offv, vnames, bCold, bJoin, st0)
	} else if alEqual(rtName, "rt_ffi_ptr_add") {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, true, bCold, st0)
		fwr := xaAirLEmit1Attrs(
			"ffx",
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(gr)}},
			[]any{[]any{"tag0", true}},
			nth(3, gr),
		)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(fwr)}}}},
				nil,
				nil,
			),
			alTail(fwr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else if (alEqual(rtName, "rt_ffi_read_i64") || alEqual(rtName, "rt_ffi_read_i64_fx")) {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), nth(3, gr))
		raw := xaAirLEmit1(
			"ffv",
			"i64",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
			},
			nth(2, bo),
		)
		sh := xaAirLEmit1(
			"ffh",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(raw)}, []any{alSym("imm-i"), 3}},
			alTail(raw),
		)
		chk := xaAirLEmit1(
			"ffk",
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(sh)}, []any{alSym("imm-i"), 3}},
			alTail(sh),
		)
		fits := xaAirLEmit1(
			"ffq",
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(chk)}, []any{alSym("var"), alHead(raw)}},
			alTail(chk),
		)
		bok := xaAirLFreshBlk("ffok_", alTail(fits))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(fits)},
					[]any{alSym("blk-ref"), alHead(bok), nil},
					[]any{alSym("blk-ref"), bCold, nil},
				},
				nil,
				nil,
			),
			alTail(bok),
		)
		fwr := xaAirLEmit1Attrs(
			"ffx",
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sh)}},
			[]any{[]any{"tag0", true}},
			xaAirLOpenBlk(alHead(bok), nil, nil, st1),
		)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(fwr)}}}},
				nil,
				nil,
			),
			alTail(fwr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else if alEqual(rtName, "rt_ffi_write_i64") {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		vr := xaAirLEmitFfiValGuard(nth(2, vnames), nil, bCold, nth(3, gr))
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), alTail(vr))
		iv := xaAirLEmit1(
			"ffi",
			"i64",
			"l.sar",
			[]any{[]any{alSym("var"), alHead(vr)}, []any{alSym("imm-i"), 3}},
			nth(2, bo),
		)
		sts := xaAirLEmit0(
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), "i64"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
				[]any{alSym("var"), alHead(iv)},
			},
			alTail(iv),
		)
		nr := xaAirLEmitNil(sts)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(nr)}}}},
				nil,
				nil,
			),
			alTail(nr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else if alEqual(rtName, "rt_ffi_read_u8") {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), nth(3, gr))
		br := xaAirLEmit1(
			"ffb",
			"i8",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
			},
			nth(2, bo),
		)
		zr := xaAirLEmit1(
			"ffz",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(br)}},
			alTail(br),
		)
		sh := xaAirLEmit1(
			"ffh",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(zr)}, []any{alSym("imm-i"), 3}},
			alTail(zr),
		)
		fwr := xaAirLEmit1Attrs(
			"ffx",
			"val",
			"l.fix.word",
			[]any{[]any{alSym("var"), alHead(sh)}},
			[]any{[]any{"tag0", true}},
			alTail(sh),
		)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(fwr)}}}},
				nil,
				nil,
			),
			alTail(fwr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	} else {
		gr := xaAirLEmitFfiAddrGuard(pv, offv, nil, bCold, st0)
		vr := xaAirLEmitFfiValGuard(nth(2, vnames), true, bCold, nth(3, gr))
		bo := xaAirLEmitFfiBaseOff(nth(1, gr), nth(2, gr), alTail(vr))
		iv := xaAirLEmit1(
			"ffi",
			"i64",
			"l.shr",
			[]any{[]any{alSym("var"), alHead(vr)}, []any{alSym("imm-i"), 3}},
			nth(2, bo),
		)
		bv := xaAirLEmit1(
			"ffb",
			"i8",
			"l.trunc",
			[]any{[]any{alSym("imm-type"), "i8"}, []any{alSym("var"), alHead(iv)}},
			alTail(iv),
		)
		sts := xaAirLEmit0(
			"l.storex",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nth(0, bo)},
				[]any{alSym("var"), nth(1, bo)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 0},
				[]any{alSym("var"), alHead(bv)},
			},
			alTail(bv),
		)
		nr := xaAirLEmitNil(sts)
		stf := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), bJoin, []any{[]any{alSym("var"), alHead(nr)}}}},
				nil,
				nil,
			),
			alTail(nr),
		)
		return xaAirLEmitFfiColdJoin(rtName, vnames, bCold, bJoin, stf)
	}
}

// Finish basic primitives or pass all produced values to the continuation.
// local
func xaAirLFinishArgsSimple(tag any, data any, vnames any, kstk any, st any) any {
	if alEq(tag, alSym("values")) {
		inTail := nth(0, data)
		wantMv := nth(1, data)
		return xaAirLReturn([]any{alSym("mv"), vnames}, inTail, wantMv, kstk, st)
	} else if alEq(tag, alSym("prim-h")) {
		op := nth(0, data)
		r := xaAirLEmit1("v", "val", op, xaAirLMapVars(vnames, nil), st)
		st1 := func() any { if alEqual(op, "h.vec.new") { return xaVlinSvPutVs(alHead(r), 104, xaListLen(vnames), alTail(r)) }; return alTail(r) }()
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, st1)
	} else if alEq(tag, alSym("prim-pair2")) {
		r1 := xaAirLEmit1("v", "val", nth(0, data), []any{[]any{alSym("var"), alHead(vnames)}}, st)
		r2 := xaAirLEmit1("v", "val", nth(1, data), []any{[]any{alSym("var"), alHead(r1)}}, alTail(r1))
		return xaAirLReturn([]any{alSym("ok"), alHead(r2)}, nth(2, data), nth(3, data), kstk, alTail(r2))
	} else if alEq(tag, alSym("prim-null")) {
		rc := xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), alHead(vnames)}}, st)
		rb := xaAirLB1ToVal(alHead(rc), alTail(rc))
		return xaAirLReturn([]any{alSym("ok"), alHead(rb)}, nth(0, data), nth(1, data), kstk, alTail(rb))
	} else if alEq(tag, alSym("prim-is")) {
		rc := xaAirLEmit1(
			"c",
			"b1",
			"h.is",
			[]any{[]any{alSym("imm-kind"), nth(0, data)}, []any{alSym("var"), alHead(vnames)}},
			st,
		)
		rb := xaAirLB1ToVal(alHead(rc), alTail(rc))
		return xaAirLReturn([]any{alSym("ok"), alHead(rb)}, nth(1, data), nth(2, data), kstk, alTail(rb))
	} else if alEq(tag, alSym("val-cmp")) {
		rc := xaAirLEmit1("c", "b1", nth(0, data), xaAirLMapVars(vnames, nil), st)
		rb := xaAirLB1ToVal(alHead(rc), alTail(rc))
		return xaAirLReturn([]any{alSym("ok"), alHead(rb)}, nth(1, data), nth(2, data), kstk, alTail(rb))
	} else {
		return nil
	}
}

// Arithmetic primitive completion for finished call arguments, folding empty and singleton argument lists.
// local
func xaAirLFinishArgsArith(tag any, data any, vnames any, kstk any, st any) any {
	if alEq(tag, alSym("prim-add")) {
		if (vnames == nil) {
			r := xaAirLEmitInt(0, st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else if (alTail(vnames) == nil) {
			rz := xaAirLEmitInt(0, st)
			r := xaAirLEmit1(
				"v",
				"val",
				"h.add",
				[]any{[]any{alSym("var"), alHead(vnames)}, []any{alSym("var"), alHead(rz)}},
				alTail(rz),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else {
			r := xaAirLFoldArith("h.add", vnames, st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		}
	} else if alEq(tag, alSym("prim-sub")) {
		if (alTail(vnames) == nil) {
			rz := xaAirLEmitInt(0, st)
			r := xaAirLEmit1(
				"v",
				"val",
				"h.sub",
				[]any{[]any{alSym("var"), alHead(rz)}, []any{alSym("var"), alHead(vnames)}},
				alTail(rz),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else {
			r := xaAirLFoldArith("h.sub", vnames, st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		}
	} else if alEq(tag, alSym("prim-mul")) {
		if (vnames == nil) {
			r := xaAirLEmitInt(1, st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else if (alTail(vnames) == nil) {
			ro := xaAirLEmitInt(1, st)
			r := xaAirLEmit1(
				"v",
				"val",
				"h.mul",
				[]any{[]any{alSym("var"), alHead(vnames)}, []any{alSym("var"), alHead(ro)}},
				alTail(ro),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else {
			r := xaAirLFoldArith("h.mul", vnames, st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		}
	} else if alEq(tag, alSym("prim-div")) {
		r := xaAirLFoldBinopLoop("h.div", alHead(vnames), alTail(vnames), st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
	} else if alEq(tag, alSym("prim-fxsub")) {
		if (alTail(vnames) == nil) {
			rz := xaAirLEmitInt(0, st)
			r := xaAirLEmit1(
				"v",
				"val",
				"h.fx.sub",
				[]any{[]any{alSym("var"), alHead(rz)}, []any{alSym("var"), alHead(vnames)}},
				alTail(rz),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else {
			r := xaAirLEmit1("v", "val", "h.fx.sub", xaAirLMapVars(vnames, nil), st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		}
	} else {
		return nil
	}
}

// Collection primitive completion for finished call arguments, building lists, strings, and maps.
// local
func xaAirLFinishArgsColl(tag any, data any, vnames any, kstk any, st any) any {
	if alEq(tag, alSym("prim-list")) {
		if (vnames == nil) {
			rn := xaAirLEmitNil(st)
			return xaAirLReturn([]any{alSym("ok"), alHead(rn)}, nth(0, data), nth(1, data), kstk, alTail(rn))
		} else {
			rn := xaAirLEmitNil(st)
			rl := xaAirLBuildListLoop(reverse(vnames), alHead(rn), alTail(rn))
			return xaAirLReturn([]any{alSym("ok"), alHead(rl)}, nth(0, data), nth(1, data), kstk, alTail(rl))
		}
	} else if alEq(tag, alSym("prim-cat")) {
		if (vnames == nil) {
			r := xaAirLEmitStrConst("", st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		} else if (alTail(vnames) == nil) {
			re := xaAirLEmitStrConst("", st)
			rc := xaAirLEmit1(
				"s",
				"val",
				"h.str.cat",
				[]any{[]any{alSym("var"), alHead(vnames)}, []any{alSym("var"), alHead(re)}},
				alTail(re),
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(rc)}, nth(0, data), nth(1, data), kstk, alTail(rc))
		} else {
			r := xaAirLEmit1("v", "val", "h.str.cat", xaAirLMapVars(vnames, nil), st)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
		}
	} else if alEq(tag, alSym("prim-map")) {
		rm := xaAirLEmit1("m", "val", "call.rt", []any{[]any{alSym("imm-sym"), "rt_b_make_map"}}, st)
		rp := xaAirLBuildMapLoop(vnames, alHead(rm), alTail(rm))
		return xaAirLReturn([]any{alSym("ok"), alHead(rp)}, nth(0, data), nth(1, data), kstk, alTail(rp))
	} else {
		return nil
	}
}

// Foreign and external call completion for finished call arguments, including error traps.
// local
func xaAirLFinishArgsFfiExt(tag any, data any, vnames any, kstk any, st any) any {
	if alEq(tag, alSym("prim-ffi-null-ptr")) {
		r := xaAirLEmitInt(0, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(0, data), nth(1, data), kstk, alTail(r))
	} else if alEq(tag, alSym("prim-ffi-ptr-null-p")) {
		rz := xaAirLEmitInt(0, st)
		rc := xaAirLEmit1(
			"c",
			"b1",
			"h.eq",
			[]any{[]any{alSym("var"), alHead(vnames)}, []any{alSym("var"), alHead(rz)}},
			alTail(rz),
		)
		rb := xaAirLB1ToVal(alHead(rc), alTail(rc))
		return xaAirLReturn([]any{alSym("ok"), alHead(rb)}, nth(0, data), nth(1, data), kstk, alTail(rb))
	} else if alEq(tag, alSym("call-ext")) {
		csym := nth(0, data)
		params := nth(1, data)
		rty := nth(2, data)
		inTail := nth(3, data)
		wantMv := nth(4, data)
		st0 := xaAirLEmitFfiSbGate(xaAirLStAddCap(st, 512))
		mr := xaAirLExtMarshalArgs(vnames, params, nil, 0, st0)
		rawOps := nth(0, mr)
		cstrCnt := nth(1, mr)
		st1 := nth(2, mr)
		cargs := alCons([]any{alSym("imm-sym"), csym}, alCons([]any{alSym("imm-i"), 0}, rawOps))
		attrs := []any{[]any{"cap", "ffi"}}
		cr := xaAirLExtEmitCall(rty, cargs, attrs, st1)
		rawRet := alHead(cr)
		st2 := xaAirLExtEmitCleanups(cstrCnt, alTail(cr))
		ur := xaAirLExtUnmarshalRet(rty, rawRet, st2)
		return xaAirLReturn([]any{alSym("ok"), alHead(ur)}, inTail, wantMv, kstk, alTail(ur))
	} else if alEq(tag, alSym("prim-error")) {
		if (vnames == nil) {
			rm := xaAirLEmitStrConst("error", st)
			st1 := xaAirLCloseBlk(
				xaAirMkTerm(
					"trap",
					[]any{[]any{alSym("imm-sym"), "user"}, []any{alSym("var"), alHead(rm)}},
					nil,
					nil,
				),
				alTail(rm),
			)
			return xaAirLCont([]any{alSym("term")}, kstk, st1)
		} else {
			st1 := xaAirLCloseBlk(
				xaAirMkTerm(
					"trap",
					alCons([]any{alSym("imm-sym"), "user"}, xaAirLMapVars(vnames, nil)),
					nil,
					nil,
				),
				st,
			)
			return xaAirLCont([]any{alSym("term")}, kstk, st1)
		}
	} else {
		return nil
	}
}

// Raw struct and element reference completion for finished call arguments, using checked or known offsets.
// local
func xaAirLFinishArgsRaw(tag any, data any, vnames any, kstk any, st any) any {
	if alEq(tag, alSym("raw-f64-struct")) {
		r := xaAirLEmitRawF64Struct(nth(0, data), vnames, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
	} else if alEq(tag, alSym("raw-i64-struct")) {
		r := xaAirLEmitRawI64Struct(nth(0, data), vnames, st)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
	} else if alEq(tag, alSym("raw-f64-ref")) {
		ci := nth(0, data)
		if numberp(ci) {
			r := func() any { if alTruthy(nth(3, data)) { return xaAirLEmitRawKnownF64Ref(nth(0, vnames), ci, st) }; return xaAirLEmitRawCheckedRef(120, nth(0, vnames), ci, st) }()
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
		} else {
			r := xaAirLEmit1(
				"rr",
				"val",
				"call.rt",
				alCons([]any{alSym("imm-sym"), "rt_b_vec_ref"}, xaAirLMapVars(vnames, nil)),
				st,
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
		}
	} else if alEq(tag, alSym("raw-i64-ref")) {
		ci := nth(0, data)
		if numberp(ci) {
			r := func() any { if alTruthy(nth(3, data)) { return xaAirLEmitRawKnownI64Ref(nth(0, vnames), ci, st) }; return xaAirLEmitRawCheckedRef(152, nth(0, vnames), ci, st) }()
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
		} else {
			r := xaAirLEmit1(
				"rr",
				"val",
				"call.rt",
				alCons([]any{alSym("imm-sym"), "rt_b_vec_ref"}, xaAirLMapVars(vnames, nil)),
				st,
			)
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, nth(1, data), nth(2, data), kstk, alTail(r))
		}
	} else {
		return nil
	}
}

// True when `rt-name` is a provably non-allocating `ext-bytes` or `mut-bytes` runtime leaf eligible for `(attr nogc t)`.
// local
func xaAirLExtBytesNogcRtP(rtName any) any {
	return (alEqual(rtName, "rt_ext_bytes_len") ||
		alEqual(rtName, "rt_ext_bytes_u8_at") ||
		alEqual(rtName, "rt_ext_bytes_u16_at") ||
		alEqual(rtName, "rt_ext_bytes_u32_at") ||
		alEqual(rtName, "rt_ext_bytes_eq") ||
		alEqual(rtName, "rt_ext_bytes_eq_str_at") ||
		alEqual(rtName, "rt_ext_bytes_cmp_str_range") ||
		alEqual(rtName, "rt_ext_bytes_crc32c") ||
		alEqual(rtName, "rt_mut_bytes_len") ||
		alEqual(rtName, "rt_mut_bytes_u8_at") ||
		alEqual(rtName, "rt_mut_bytes_u16_at") ||
		alEqual(rtName, "rt_mut_bytes_u32_at") ||
		alEqual(rtName, "rt_mut_bytes_set_u8") ||
		alEqual(rtName, "rt_mut_bytes_set_u16") ||
		alEqual(rtName, "rt_mut_bytes_set_u32") ||
		alEqual(rtName, "rt_mut_bytes_set_i64") ||
		alEqual(rtName, "rt_mut_bytes_fill") ||
		alEqual(rtName, "rt_mut_bytes_copy_from") ||
		alEqual(rtName, "rt_mut_bytes_swizzle4") ||
		alEqual(rtName, "rt_mut_bytes_color_conv") ||
		alEqual(rtName, "rt_mut_bytes_png_unfilter") ||
		alEqual(rtName, "rt_mut_bytes_yuv420_to_rgba"))
}

// Runtime call completion for finished call arguments, choosing tail, multi-value, FFI, and plain call emission.
// local
func xaAirLFinishArgsCallRt(data any, vnames any, kstk any, st any) any {
	rtName := nth(0, data)
	cap_2 := nth(1, data)
	inTail := nth(2, data)
	wantMv := nth(3, data)
	xattrs0 := xaAirLNthOrNil(data, 4)
	xattrs := func() any { if alTruthy(xaAirLExtBytesNogcRtP(rtName)) { return alCons([]any{"nogc", true}, xattrs0) }; return xattrs0 }()
	attrs := func() any { if (cap_2 == nil) { return xattrs }; return alCons([]any{"cap", cap_2}, xattrs) }()
	st1 := func() any { if (cap_2 == nil) { return st }; return xaAirLStAddCap(st, xaAirCapBit(cap_2)) }()
	mvRtP := (alEqual(rtName, "rt_b_apply") ||
		alEqual(rtName, "rt_b_funcall") ||
		alEqual(rtName, "rt_ffi_f64_dot_norm_ptr"))
	rcnt := xaAirLStRetcnt(st1)
	effMv0 := func() any { if (alTruthy(inTail) && (xaAirLRetcntCapacity(rcnt) > wantMv)) { return xaAirLRetcntCapacity(rcnt) }; return wantMv }()
	effMv := func() any { if (alEqual(rtName, "rt_ffi_f64_dot_norm_ptr") && (effMv0 < 2)) { return 2 }; return effMv0 }()
	callArgs := alCons([]any{alSym("imm-sym"), rtName}, xaAirLMapVars(vnames, nil))
	tg := xaAirLTailRetguardKind(st1)
	tgOk := ((tg == nil) || stringp(tg))
	if (alEqual(rtName, "rt_ffi_ext_bytes_wrap") && alTruthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st1)))) {
		return xaAirLCont([]any{alSym("err"), "ffi-ext-bytes-wrap is not supported on wasm32"}, kstk, st1)
	} else if (alEqual(rtName, "rt_b_funcall") && pairp(vnames) && (xaListLen(alTail(vnames)) > 1030)) {
		return xaAirLCont([]any{alSym("err"), "Too many call arguments (max 1030)"}, kstk, st1)
	} else if (alEqual(rtName, "rt_b_funcall") &&
		pairp(vnames) &&
		alTruthy(inTail) &&
		alTruthy(tgOk) &&
		(xaAirLStAdepth(st1) == 0) &&
		(xaAirLStCstack(st1) == nil)) {
		a0 := func() any { if (cap_2 == nil) { return []any{[]any{"pure", true}} }; return nil }()
		a1 := func() any { if stringp(tg) { return alCons([]any{"ret-guard", tg}, a0) }; return a0 }()
		st2 := xaAirLCloseBlk(xaAirMkTerm("tailcall.clo", xaAirLMapVars(vnames, nil), nil, a1), st1)
		return xaAirLCont([]any{alSym("term")}, kstk, st2)
	} else if (alTruthy(mvRtP) &&
		alTruthy(inTail) &&
		alTruthy(tgOk) &&
		(xaAirLStAdepth(st1) == 0) &&
		(xaAirLStCstack(st1) == nil)) {
		a1 := func() any { if stringp(tg) { return alCons([]any{"ret-guard", tg}, attrs) }; return attrs }()
		st2 := xaAirLCloseBlk(xaAirMkTerm("tailcall.rt", callArgs, nil, a1), st1)
		return xaAirLCont([]any{alSym("term")}, kstk, st2)
	} else if (alTruthy(mvRtP) && (effMv > 8)) {
		return xaAirLCont([]any{alSym("err"), "air-lower: call.rt exceeds max 8 return values"}, kstk, st1)
	} else if (alTruthy(mvRtP) && (effMv > 1)) {
		r := xaAirLEmitMv("r", effMv, "call.rt", callArgs, attrs, st1)
		return xaAirLReturn([]any{alSym("mv"), alHead(r), nil, "call"}, inTail, wantMv, kstk, alTail(r))
	} else if (alTruthy(xaAirLFfiInlineP(rtName)) &&
		(!(alEqual(rtName, "rt_ffi_ptr_add") && alTruthy(xaSbHasP(" ?wasm", xaAirLStFnsigs(st1)))))) {
		r := xaAirLEmitFfiScalar(rtName, vnames, st1)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else {
		svr := xaVlinSvTryCallRt(rtName, vnames, st1)
		if (!(svr == nil)) {
			return xaAirLReturn([]any{alSym("ok"), alHead(svr)}, inTail, wantMv, kstk, alTail(svr))
		} else {
			r := xaAirLEmit1Attrs("r", "val", "call.rt", callArgs, attrs, st1)
			st2 := xaVlinSvNoteRtRes(rtName, vnames, alHead(r), alTail(r))
			return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, st2)
		}
	}
}

// Direct function call completion for finished call arguments, covering self tail calls, guarded tail calls, and multi-value returns.
// local
func xaAirLFinishArgsCallFn(data any, vnames any, kstk any, st any) any {
	fname := nth(0, data)
	retcnt := nth(1, data)
	fcaps := nth(2, data)
	inTail := nth(3, data)
	wantMv := nth(4, data)
	calleeRg := nth(5, data)
	rcc := nth(7, data)
	st00 := xaAirLStAddCap(st, fcaps)
	effTail := alAnd(
		inTail,
		func() any {
			return ((xaAirLStAdepth(st00) == 0) && (xaAirLStCstack(st00) == nil))
		},
	)
	hasRg := (!(alTruthy(xaAirLRetGuardsCoveredP(xaAirLStRetguards(st00), calleeRg))))
	selfTgt := xaAirLStSelftgt(st00)
	selfP := alAnd(
		effTail,
		func() any {
			return (alEqual(fname, xaAirLStFn(st00)) && (xaListLen(vnames) == xaAirLStArity(st00)))
		},
	)
	cvr := func() any { if ((rcc == nil) || alTruthy(selfP)) { return alCons(xaAirLMapVars(vnames, nil), st00) }; return xaAirLRccConvArgs(vnames, alHead(rcc), st00, nil) }()
	vargs := alHead(cvr)
	st0 := alTail(cvr)
	calleeRty := func() any { if (rcc == nil) { return "val" }; return alTail(rcc) }()
	rtyOk := alEqual(calleeRty, xaAirLRccCurRty(st0))
	tg := xaAirLTailRetguardKind(st0)
	bm := xaBorUtblBmask(xaAirLDualRoot(fname, xaAirLStFnsigs(st0)), xaAirLNthOrNil(xaAirLStFbip(st0), 5))
	battrs := func() any { if (bm > 0) { return []any{[]any{"bmask", bm}} }; return nil }()
	if (xaListLen(vnames) > 1030) {
		return xaAirLCont([]any{alSym("err"), "Too many call arguments (max 1030)"}, kstk, st0)
	} else if (retcnt > 8) {
		return xaAirLCont(
			[]any{alSym("err"), alCat("air-lower: call exceeds max 8 return values calling ", fname)},
			kstk,
			st0,
		)
	} else if alTruthy(selfP) {
		pguards := xaAirLStPguards(st0)
		pgr := func() any { if (pguards == nil) { return alCons(vnames, st0) }; return xaAirLApplyPguardsLoop(vnames, pguards, st0, nil) }()
		sr := func() any { if (rcc == nil) { return alCons(xaAirLMapVars(alHead(pgr), nil), alTail(pgr)) }; return xaAirLRccConvArgs(alHead(pgr), alHead(rcc), alTail(pgr), nil) }()
		cvargs := alHead(sr)
		return xaAirLCont([]any{alSym("term")}, kstk, xaAirLS1SelfJump(vnames, cvargs, selfTgt, alTail(sr)))
	} else if (pairp(xaAirLNthOrNil(data, 8)) && (retcnt == 1) && (rcc == nil) && (xaListLen(vnames) == 1)) {
		r := xaAirLEmitSaccInline(fname, xaAirLNthOrNil(data, 8), alHead(vnames), st0)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if ((retcnt == 1) &&
		(rcc == nil) &&
		(xaListLen(vnames) == 3) &&
		alTruthy(xaAirLStdGetorCallP(fname, xaAirLStFnsigs(st0)))) {
		r := xaAirLEmit1Attrs(
			"r",
			"val",
			"call",
			alCons([]any{alSym("imm-sym"), fname}, vargs),
			[]any{[]any{"std-getor", true}},
			st0,
		)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	} else if (alTruthy(effTail) &&
		(!alTruthy(hasRg)) &&
		alTruthy(rtyOk) &&
		((retcnt == xaAirLStRetcnt(st0)) ||
			((retcnt >= 0) && ((xaAirLStRetcnt(st0) < 0) || (retcnt <= xaAirLStRetcnt(st0)))))) {
		st1 := xaAirLCloseBlk(
			xaAirMkTerm("tailcall", alCons([]any{alSym("imm-sym"), fname}, vargs), nil, nil),
			st0,
		)
		return xaAirLCont([]any{alSym("term")}, kstk, st1)
	} else if (alTruthy(effTail) && stringp(tg) && alTruthy(rtyOk)) {
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"tailcall",
				alCons([]any{alSym("imm-sym"), fname}, vargs),
				nil,
				[]any{[]any{"ret-guard", tg}},
			),
			st0,
		)
		return xaAirLCont([]any{alSym("term")}, kstk, st1)
	} else if (retcnt == 0) {
		st1 := func() any {
			if (battrs == nil) {
				return xaAirLEmit0("call", alCons([]any{alSym("imm-sym"), fname}, vargs), st0)
			} else {
				return xaAirLEmitInst(
					xaAirMkInst(nil, "call", alCons([]any{alSym("imm-sym"), fname}, vargs), nil, nil, battrs),
					st0,
				)
			}
		}()
		return xaAirLReturn([]any{alSym("mv"), nil}, inTail, wantMv, kstk, st1)
	} else if ((retcnt == 1) && alEqual(calleeRty, "f64")) {
		r := xaAirLEmit1Attrs(
			"rf",
			"f64",
			"call",
			alCons([]any{alSym("imm-sym"), fname}, vargs),
			battrs,
			st0,
		)
		b := xaAirLEmit1Facts(
			"r",
			"val",
			"h.f64.box",
			[]any{[]any{alSym("var"), alHead(r)}},
			[]any{[]any{"kind", "f64"}},
			alTail(r),
		)
		return xaAirLReturn([]any{alSym("ok"), alHead(b)}, inTail, wantMv, kstk, alTail(b))
	} else if (retcnt == 1) {
		rg0 := func() any { if (pairp(calleeRg) && (alTail(calleeRg) == nil)) { return alHead(calleeRg) }; return nil }()
		r := xaAirLEmitCall1Attrs(fname, vargs, rg0, battrs, st0)
		return xaAirLReturn(
			[]any{alSym("ok"), alHead(r)},
			inTail,
			wantMv,
			kstk,
			xaVlinSvNoteRetguard(alHead(r), rg0, xaAirLSaccNote(alHead(r), rg0, alTail(r))),
		)
	} else {
		r := xaAirLEmitMv(
			"r",
			xaAirLRetcntCapacity(retcnt),
			"call",
			alCons([]any{alSym("imm-sym"), fname}, vargs),
			func() any { if (alTruthy(nth(6, data)) && (retcnt >= 2)) { return alCons([]any{"mv-exact", true}, battrs) }; return battrs }(),
			st0,
		)
		return xaAirLReturn(
			[]any{
				alSym("mv"),
				alHead(r),
				nil,
				func() any { if (retcnt < 0) { return "call" }; return nil }(),
			},
			inTail,
			wantMv,
			kstk,
			alTail(r),
		)
	}
}

// Verifier-valid fact a single-value return guard descriptor proves for every value its callee returns, or nil.
func xaAirLRetguardFact(rg0 any) any {
	if stringp(rg0) {
		if alEqual(rg0, "fix") {
			return "fix"
		} else if alTruthy(xaAirLGkIntP(rg0)) {
			return nil
		} else if (!(xaAirKindInfo(rg0) == nil)) {
			return []any{"kind", rg0}
		} else {
			return nil
		}
	} else if pairp(rg0) {
		if (alEq(alHead(rg0), alSym("tup")) ||
			alEq(alHead(rg0), alSym("struct")) ||
			alEq(alHead(rg0), alSym("adt")) ||
			alEq(alHead(rg0), alSym("pvec"))) {
			return []any{"kind", "vec"}
		} else if alEq(alHead(rg0), alSym("tvec")) {
			return []any{"kind", nth(1, rg0)}
		} else if alTruthy(xaAirLGkRecP(rg0)) {
			return []any{"kind", "map"}
		} else if alEq(alHead(rg0), alSym("raw-f64-struct")) {
			return []any{"kind", "raw-f64-struct"}
		} else if alEq(alHead(rg0), alSym("raw-i64-struct")) {
			return []any{"kind", "raw-i64-struct"}
		} else if (alTruthy(xaAirLGkSymlitP(rg0)) ||
			(alTruthy(xaAirLGkOrP(rg0)) && alTruthy(xaAirLCwAllSymlitP(alTail(rg0))))) {
			return []any{"kind", "symbol"}
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves, plus `attrs`.
func xaAirLEmitCall1Attrs(fname any, vargs any, rg0 any, attrs any, st any) any {
	rfact := xaAirLRetguardFact(rg0)
	cargs := alCons([]any{alSym("imm-sym"), fname}, vargs)
	if (attrs == nil) {
		if (rfact == nil) {
			return xaAirLEmit1("r", "val", "call", cargs, st)
		} else {
			return xaAirLEmit1Facts("r", "val", "call", cargs, []any{rfact}, st)
		}
	} else if (rfact == nil) {
		return xaAirLEmit1Attrs("r", "val", "call", cargs, attrs, st)
	} else {
		vr := xaAirLFreshValLoop("r", xaAirLStVid(st), xaAirLStUsed(st))
		vn := alHead(vr)
		ins := xaAirMkInst([]any{[]any{vn, "val"}}, "call", cargs, []any{rfact}, nil, attrs)
		return alCons(vn, xaAirLStSetVidInst(st, alTail(vr), ins))
	}
}

// Emit a direct single-value `call` whose result carries the fact its callee's return guard `rg0` proves.
func xaAirLEmitCall1(fname any, vargs any, rg0 any, st any) any {
	return xaAirLEmitCall1Attrs(fname, vargs, rg0, nil, st)
}

// Key of the known-struct map entry proving that SSA value `v` is an exact boxed struct `(nf . tag)`.
func xaAirLSaccKey(v any) any {
	return alCat(v, " st")
}

// Record that SSA value `v` passed the boxed struct guard `rg0` (a `(struct nf tag)` descriptor), so later -O2
// accessor inlining on `v` skips its shape test; any other descriptor leaves the state unchanged.
func xaAirLSaccNote(v any, rg0 any, st any) any {
	if (stringp(v) && pairp(rg0) && alEq(alHead(rg0), alSym("struct"))) {
		km := xaAirLNthOrNil(xaAirLStFbip(st), 2)
		return xaAirLStSetFbipAt(
			st,
			2,
			xaSbPut(
				xaAirLSaccKey(v),
				alCons(nth(1, rg0), nth(2, rg0)),
				func() any { if (km == nil) { return map[any]any{} }; return km }(),
			),
		)
	} else {
		return st
	}
}

// True when SSA value `v` is proven to be a boxed struct with `nf` fields and tag `tag` in the current function.
func xaAirLSaccProvenP(v any, nf any, tag any, st any) any {
	km := xaAirLNthOrNil(xaAirLStFbip(st), 2)
	hit := func() any { if ((km == nil) || (!stringp(v))) { return nil }; return xaSbGetVal(xaAirLSaccKey(v), km) }()
	return (pairp(hit) && alEqual(alHead(hit), nf) && alEqual(alTail(hit), tag))
}

// Refine field value `v` at the head of the block its return-guard test `rg0` passed into with the fact that guard
// proves (pinned `h.refine`), so the accessor's join keeps it. Returns `(value . st)`.
func xaAirLSaccRefineField(v any, rg0 any, st any) any {
	f := xaAirLRetguardFact(rg0)
	if (f == nil) {
		return alCons(v, st)
	} else {
		return xaAirLEmit1(
			"sarf",
			"val",
			"h.refine",
			[]any{[]any{alSym("var"), v}, []any{alSym("imm-fact"), f}},
			st,
		)
	}
}

// Load field slot `k` of `obj` (a value of `vec` kind) into a fresh block: the current block jumps to it and its
// leading pinned `h.refine` gives the constant-offset load an in-bounds `vec` base. Returns `(field . st)`.
func xaAirLSaccLoad(obj any, k any, st any) any {
	bf := xaAirLFreshBlk("safl_", st)
	st1 := func() any {
		__th_1 := alTail(bf)
		__th_2 := xaAirLCloseBlk(
			xaAirMkTerm("jump", []any{[]any{alSym("blk-ref"), alHead(bf), nil}}, nil, nil),
			__th_1,
		)
		return xaAirLOpenBlk(alHead(bf), nil, nil, __th_2)
	}()
	rr := xaAirLEmit1(
		"sar",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), obj}, []any{alSym("imm-fact"), []any{"kind", "vec"}}},
		st1,
	)
	return xaAirLEmit1(
		"saf",
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(rr)},
			[]any{alSym("imm-i"), alWrap((11 + alWrap((8 * k))))},
		},
		alTail(rr),
	)
}

// Inline an accessor call on an `obj` proven to be its exact struct: a constant-offset load checked by the accessor's
// own return guard, whose failure raises the same `Type error` in place. Returns `(result . st)`.
func xaAirLEmitSaccProven(k any, rg0 any, obj any, st any) any {
	fr := xaAirLSaccLoad(obj, k, st)
	gr := func() any { if (rg0 == nil) { return fr }; return xaAirLEmitOneRetguardNonopt(alHead(fr), rg0, alTail(fr)) }()
	return alCons(alHead(gr), xaAirLSaccNote(alHead(gr), rg0, alTail(gr)))
}

// Inline an accessor call on an unproven `obj`: the accessor's struct shape test, a constant-offset load and its
// return-guard test; any failing test calls the accessor itself on a cold path, which raises exactly its own error.
// Returns `(result . st)`.
func xaAirLEmitSaccChecked(fname any, k any, nf any, tag any, rg0 any, obj any, st any) any {
	bfld := xaAirLFreshBlk("sash_", st)
	bok := xaAirLFreshBlk("saok_", alTail(bfld))
	bslow := xaAirLFreshBlk("sasl_", alTail(bok))
	bj := xaAirLFreshBlk("saj_", alTail(bslow))
	sr := xaAirLEmitStructRetguard(
		obj,
		[]any{alSym("struct"), nf, tag},
		alHead(bfld),
		alHead(bslow),
		alTail(bj),
	)
	fr := xaAirLSaccLoad(alHead(sr), k, xaAirLOpenBlk(alHead(bfld), nil, nil, alTail(sr)))
	gr := func() any { if (rg0 == nil) { return xaAirLEmitGuardJump(alHead(fr), alHead(bok), alTail(fr)) }; return xaAirLEmitGuardTestBr(alHead(fr), rg0, alHead(bok), alHead(bslow), alTail(fr)) }()
	vr := xaAirLSaccRefineField(alHead(fr), rg0, xaAirLOpenBlk(alHead(bok), nil, nil, alTail(gr)))
	st1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(vr)}}}},
			nil,
			nil,
		),
		alTail(vr),
	)
	cr := xaAirLEmitCall1(
		fname,
		[]any{[]any{alSym("var"), obj}},
		rg0,
		xaAirLOpenBlk(alHead(bslow), nil, []any{"cold"}, st1),
	)
	st2 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(cr)}}}},
			nil,
			nil,
		),
		alTail(cr),
	)
	resr := xaAirLFreshVal("sav_", st2)
	st3 := xaAirLOpenBlk(alHead(bj), []any{[]any{alHead(resr), "val", nil}}, nil, alTail(resr))
	return alCons(alHead(resr), xaAirLSaccNote(alHead(resr), rg0, st3))
}

// Inline an -O2 call to the boxed struct field accessor `fname` described by `sacc` `(k nf tag rguards)` on `obj`,
// skipping the struct shape test when `obj` is proven to be that struct. Returns `(result . st)`.
func xaAirLEmitSaccInline(fname any, sacc any, obj any, st any) any {
	k := nth(0, sacc)
	nf := nth(1, sacc)
	tag := nth(2, sacc)
	rgs := nth(3, sacc)
	rg0 := func() any { if pairp(rgs) { return alHead(rgs) }; return nil }()
	if alTruthy(xaAirLSaccProvenP(obj, nf, tag, st)) {
		return xaAirLEmitSaccProven(k, rg0, obj, st)
	} else {
		return xaAirLEmitSaccChecked(fname, k, nf, tag, rg0, obj, st)
	}
}

// Closure call completion for finished call arguments, choosing tail, multi-value, and plain closure call emission.
// local
func xaAirLFinishArgsCallClo(data any, vnames any, kstk any, st any) any {
	inTail := nth(0, data)
	wantMv := nth(1, data)
	pureOk := xaAirLPureCloOkP(st)
	st0 := func() any { if alTruthy(pureOk) { return st }; return xaAirLStAddCap(st, 256) }()
	effTail := alAnd(
		inTail,
		func() any {
			return ((xaAirLStAdepth(st0) == 0) && (xaAirLStCstack(st0) == nil))
		},
	)
	tg := xaAirLTailRetguardKind(st0)
	vargs := xaAirLMapVars(vnames, nil)
	cattrs := xaAirLCloCallAttrs(st0)
	if (pairp(vnames) && (xaListLen(alTail(vnames)) > 1030)) {
		return xaAirLCont([]any{alSym("err"), "Too many call arguments (max 1030)"}, kstk, st0)
	} else if (wantMv > 8) {
		return xaAirLCont([]any{alSym("err"), "air-lower: h.mv.call exceeds max 8 return values"}, kstk, st0)
	} else if (alTruthy(effTail) && ((tg == nil) || stringp(tg))) {
		tattrs := func() any { if stringp(tg) { return alCons([]any{"ret-guard", tg}, cattrs) }; return cattrs }()
		st1 := xaAirLCloseBlk(xaAirMkTerm("tailcall.clo", vargs, nil, tattrs), st0)
		return xaAirLCont([]any{alSym("term")}, kstk, st1)
	} else if (wantMv > 1) {
		r := xaAirLEmitMv("r", wantMv, "h.mv.call", vargs, cattrs, st0)
		return xaAirLReturn([]any{alSym("mv"), alHead(r), nil, "call"}, inTail, wantMv, kstk, alTail(r))
	} else {
		r := xaAirLEmit1Attrs("r", "val", "call.clo", vargs, cattrs, st0)
		return xaAirLReturn([]any{alSym("ok"), alHead(r)}, inTail, wantMv, kstk, alTail(r))
	}
}

// Emit the AIR-H instruction or terminator for a planned primitive, raw-struct op, direct call, runtime
// call, or closure call after all arguments are evaluated.
func xaAirLFinishArgs(tag any, data any, vnames any, env any, kstk any, st any) any {
	if (alEq(tag, alSym("values")) ||
		alEq(tag, alSym("prim-h")) ||
		alEq(tag, alSym("prim-pair2")) ||
		alEq(tag, alSym("prim-null")) ||
		alEq(tag, alSym("prim-is")) ||
		alEq(tag, alSym("val-cmp"))) {
		return xaAirLFinishArgsSimple(tag, data, vnames, kstk, st)
	} else if (alEq(tag, alSym("prim-add")) ||
		alEq(tag, alSym("prim-sub")) ||
		alEq(tag, alSym("prim-mul")) ||
		alEq(tag, alSym("prim-div")) ||
		alEq(tag, alSym("prim-fxsub"))) {
		return xaAirLFinishArgsArith(tag, data, vnames, kstk, st)
	} else if (alEq(tag, alSym("prim-list")) || alEq(tag, alSym("prim-cat")) || alEq(tag, alSym("prim-map"))) {
		return xaAirLFinishArgsColl(tag, data, vnames, kstk, st)
	} else if alEq(tag, alSym("prim-call-rt")) {
		return xaAirLFinishArgsCallRt(data, vnames, kstk, st)
	} else if (alEq(tag, alSym("prim-ffi-null-ptr")) ||
		alEq(tag, alSym("prim-ffi-ptr-null-p")) ||
		alEq(tag, alSym("call-ext")) ||
		alEq(tag, alSym("prim-error"))) {
		return xaAirLFinishArgsFfiExt(tag, data, vnames, kstk, st)
	} else if (alEq(tag, alSym("raw-f64-struct")) ||
		alEq(tag, alSym("raw-i64-struct")) ||
		alEq(tag, alSym("raw-f64-ref")) ||
		alEq(tag, alSym("raw-i64-ref"))) {
		return xaAirLFinishArgsRaw(tag, data, vnames, kstk, st)
	} else if alEq(tag, alSym("call-fn")) {
		return xaAirLFinishArgsCallFn(data, vnames, kstk, st)
	} else {
		return xaAirLFinishArgsCallClo(data, vnames, kstk, st)
	}
}

// Evaluate call argument expressions left-to-right via the continuation stack and append pre-evaluated
// trailing values (used by `->>`).
func xaAirLEvalArgsLast(exprs any, lastVs any, env any, tag any, data any, kstk any, st any) any {
	if (exprs == nil) {
		return xaAirLFinishArgs(tag, data, lastVs, env, kstk, st)
	} else {
		return xaAirLEval(
			alHead(exprs),
			env,
			nil,
			1,
			alCons([]any{alSym("args-next"), alTail(exprs), env, nil, tag, data, lastVs}, kstk),
			st,
		)
	}
}

// Evaluate call argument expressions left-to-right before dispatching to `xa-air-l-finish-args`.
func xaAirLEvalArgs(exprs any, env any, tag any, data any, kstk any, st any) any {
	return xaAirLEvalArgsLast(exprs, nil, env, tag, data, kstk, st)
}

// Check whether a symbol passed as the callee to `apply`/`funcall` resolves to a statically known user
// function or non-higher-order builtin whose exact capabilities are verified directly on `h.clo.new`.
func xaAirLDirectCalleeSymP(s any, env any, fnSigs any) any {
	if ((!symbolp(s)) || alEq(s, true)) {
		return nil
	} else {
		raw := alStr(s)
		isAlias := xaBiAliasP(raw)
		nm := func() any { if alTruthy(isAlias) { return xaBiName(raw) }; return raw }()
		if alTruthy(isAlias) {
			return alAnd(xaAirLBuiltinSymP(nm), func() any { return (xaFncapHoKind(nm) == nil) })
		} else if alTruthy(xaSbHasP(nm, env)) {
			return nil
		} else if alTruthy(xaSbHasP(nm, fnSigs)) {
			return true
		} else if alTruthy(xaAirLBuiltinSymP(nm)) {
			return (xaFncapHoKind(nm) == nil)
		} else {
			return nil
		}
	}
}

// Check whether a `funcall`/`apply` callee expression is a statically known non-HO symbol or unshadowed inline
// `lambda` whose capabilities are checked directly on its `h.clo.new`.
func xaAirLDirectCalleeP(s any, env any, fnSigs any) any {
	return alOr(
		xaAirLDirectCalleeSymP(s, env, fnSigs),
		func() any {
			return alAnd(
				pairp(s),
				func() any {
					return alAnd(
						xaAirProperListP(s),
						func() any {
							return alAnd(
								xaAirLSymEq(alHead(s), "lambda"),
								func() any {
									return alAnd(pairp(alTail(s)), func() any { return xaAirLKwFreeP("lambda", env, fnSigs) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Format a compile-time call arity mismatch error.
func xaAirLArityErr(name any, lo any, hi any, argc any) any {
	return xaAirErr(
		alCat("Arity mismatch: ", alCat(name, alCat(" expects ", alCat(func() any {
			if (lo == hi) {
				return alCat(alStr(lo), func() any { if (lo == 1) { return " argument" }; return " arguments" }())
			} else if (hi < 0) {
				return alCat("at least ", alCat(alStr(lo), func() any { if (lo == 1) { return " argument" }; return " arguments" }()))
			} else {
				return alCat(alStr(lo), alCat(" to ", alCat(alStr(hi), " arguments")))
			}
		}(), alCat(", got ", alStr(argc)))))),
	)
}

// Validate arity and select the AIR-H lowering plan (tag + metadata) for a builtin or runtime primitive call.
func xaAirLPlanBuiltinOpts(fnName any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, pureCloOk any) any {
	if (alEqual(fnName, "not") || alEqual(fnName, "null")) {
		if (!(argc == 1)) {
			return xaAirLArityErr(fnName, 1, 1, argc)
		} else {
			return xaAirOk([]any{alSym("prim-null"), []any{inTail, wantMv}})
		}
	} else if (!(xaAirLPredKind(fnName) == nil)) {
		if (!(argc == 1)) {
			return xaAirLArityErr(fnName, 1, 1, argc)
		} else {
			return xaAirOk([]any{alSym("prim-is"), []any{xaAirLPredKind(fnName), inTail, wantMv}})
		}
	} else if (!(xaAirLCmpOp(fnName) == nil)) {
		if (!(argc == 2)) {
			return xaAirLArityErr(fnName, 2, 2, argc)
		} else {
			return xaAirOk([]any{alSym("val-cmp"), []any{xaAirLCmpOp(fnName), inTail, wantMv}})
		}
	} else if alEqual(fnName, "+") {
		return xaAirOk([]any{alSym("prim-add"), []any{inTail, wantMv}})
	} else if alEqual(fnName, "-") {
		if (argc == 0) {
			return xaAirLArityErr(fnName, 1, -1, argc)
		} else {
			return xaAirOk([]any{alSym("prim-sub"), []any{inTail, wantMv}})
		}
	} else if alEqual(fnName, "*") {
		return xaAirOk([]any{alSym("prim-mul"), []any{inTail, wantMv}})
	} else if alEqual(fnName, "/") {
		if (!(argc == 2)) {
			return xaAirLArityErr(fnName, 2, 2, argc)
		} else {
			return xaAirOk([]any{alSym("prim-div"), []any{inTail, wantMv}})
		}
	} else if alEqual(fnName, "fx-") {
		if ((argc < 1) || (argc > 2)) {
			return xaAirLArityErr(fnName, 1, 2, argc)
		} else {
			return xaAirOk([]any{alSym("prim-fxsub"), []any{inTail, wantMv}})
		}
	} else if (!(xaAirLUnaryHOp(fnName) == nil)) {
		if (!(argc == 1)) {
			return xaAirLArityErr(fnName, 1, 1, argc)
		} else {
			return xaAirOk([]any{alSym("prim-h"), []any{xaAirLUnaryHOp(fnName), inTail, wantMv}})
		}
	} else if (!(xaAirLCompoundPairOps(fnName) == nil)) {
		if (!(argc == 1)) {
			return xaAirLArityErr(fnName, 1, 1, argc)
		} else {
			ops := xaAirLCompoundPairOps(fnName)
			return xaAirOk([]any{alSym("prim-pair2"), []any{alHead(ops), alTail(ops), inTail, wantMv}})
		}
	} else if (!(xaAirLBinaryHOp(fnName) == nil)) {
		if (!(argc == 2)) {
			return xaAirLArityErr(fnName, 2, 2, argc)
		} else {
			return xaAirOk([]any{alSym("prim-h"), []any{xaAirLBinaryHOp(fnName), inTail, wantMv}})
		}
	} else if (!(xaAirLTernaryHOp(fnName) == nil)) {
		if (!(argc == 3)) {
			return xaAirLArityErr(fnName, 3, 3, argc)
		} else {
			return xaAirOk([]any{alSym("prim-h"), []any{xaAirLTernaryHOp(fnName), inTail, wantMv}})
		}
	} else if alEqual(fnName, "list") {
		return xaAirOk([]any{alSym("prim-list"), []any{inTail, wantMv}})
	} else if alEqual(fnName, "vec") {
		return xaAirOk([]any{alSym("prim-h"), []any{"h.vec.new", inTail, wantMv}})
	} else if (alEqual(fnName, "cat") || alEqual(fnName, "string-append")) {
		return xaAirOk([]any{alSym("prim-cat"), []any{inTail, wantMv}})
	} else if alEqual(fnName, "map") {
		if (!(alMod(argc, 2) == 0)) {
			return xaAirErr("air-lower: map literal requires even number of args")
		} else {
			return xaAirOk([]any{alSym("prim-map"), []any{inTail, wantMv}})
		}
	} else if alEqual(fnName, "ffi-null-ptr") {
		if (!(argc == 0)) {
			return xaAirLArityErr(fnName, 0, 0, argc)
		} else {
			return xaAirOk([]any{alSym("prim-ffi-null-ptr"), []any{inTail, wantMv}})
		}
	} else if alEqual(fnName, "ffi-ptr-null?") {
		if (!(argc == 1)) {
			return xaAirLArityErr(fnName, 1, 1, argc)
		} else {
			return xaAirOk([]any{alSym("prim-ffi-ptr-null-p"), []any{inTail, wantMv}})
		}
	} else if (alEqual(fnName, "error") || alEqual(fnName, "__xa_contract_fail")) {
		return xaAirOk([]any{alSym("prim-error"), nil})
	} else if (!(xaAirLRtBuiltin(fnName) == nil)) {
		bi := xaAirLRtBuiltin(fnName)
		mn := nth(0, bi)
		mx := nth(1, bi)
		rtn := nth(2, bi)
		cap0 := func() any { if alTruthy(xaOpStdioFdCallP(fnName, args)) { return "io" }; return nth(3, bi) }()
		cap_2 := func() any {
			if (alEqual(cap0, "dyn") &&
				(alTruthy(pureCloOk) ||
					(pairp(args) && alTruthy(xaAirLDirectCalleeP(alHead(args), env, fnSigs))))) {
				return nil
			} else {
				return cap0
			}
		}()
		if ((argc < mn) || ((mx >= 0) && (argc > mx))) {
			return xaAirLArityErr(fnName, mn, mx, argc)
		} else if (alEqual(rtn, "rt_b_funcall") && (alWrap((argc - 1)) > 1030)) {
			return xaAirErr("Too many call arguments (max 1030)")
		} else {
			return xaAirOk([]any{alSym("prim-call-rt"), []any{rtn, cap_2, inTail, wantMv}})
		}
	} else {
		if (xaBuiltinInfo(fnName) == nil) {
			return xaAirErr(alCat("Unbound variable: ", fnName))
		} else {
			return xaAirErr(alCat("air-lower: unknown function ", fnName))
		}
	}
}

// Plan a builtin call with `pure-clo-ok` disabled.
func xaAirLPlanBuiltin(fnName any, argc any, args any, env any, fnSigs any, inTail any, wantMv any) any {
	return xaAirLPlanBuiltinOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, nil)
}

// Resolve a symbol call following Lisp-1 precedence: `__xa_b_` aliases, lexical bindings (closure call),
// user functions, then builtins.
func xaAirLPlanCallOpts(fnName any, argc any, args any, env any, fnSigs any, inTail any, wantMv any, pureCloOk any) any {
	if ((alLen(fnName) > 0) && (alAt(fnName, 0) == 95) && alTruthy(xaBiAliasP(fnName))) {
		return xaAirLPlanBuiltinOpts(xaBiName(fnName), argc, args, env, fnSigs, inTail, wantMv, pureCloOk)
	} else if alTruthy(xaSbHasP(fnName, env)) {
		if (argc > 1030) {
			return xaAirErr("Too many call arguments (max 1030)")
		} else {
			return xaAirOk([]any{alSym("call-clo-sym"), []any{inTail, wantMv}})
		}
	} else {
		sig := xaSbGetVal(fnName, fnSigs)
		if pairp(sig) {
			arity := alHead(sig)
			t1 := alTail(sig)
			retcnt := alHead(t1)
			t2 := alTail(t1)
			fcaps := alHead(t2)
			t3 := alTail(t2)
			t4 := func() any { if pairp(t3) { return alTail(t3) }; return nil }()
			t5 := func() any { if pairp(t4) { return alTail(t4) }; return nil }()
			t6 := func() any { if pairp(t5) { return alTail(t5) }; return nil }()
			if (!(argc == arity)) {
				return xaAirLArityErr(fnName, arity, arity, argc)
			} else if (pairp(t6) && alEq(alHead(t6), alSym("extern-c"))) {
				t7 := alTail(t6)
				t8 := alTail(t7)
				return xaAirOk([]any{alSym("call-ext"), []any{alHead(t7), alHead(t8), alHead(alTail(t8)), inTail, wantMv}})
			} else if (argc > 1030) {
				return xaAirErr("Too many call arguments (max 1030)")
			} else {
				wn := func() any { if (pairp(t6) && alEq(alHead(t6), alSym("dual")) && pairp(alTail(t6))) { return alHead(alTail(t6)) }; return nil }()
				s3 := func() any { if (wn == nil) { return t3 }; return alTail(alTail(alTail(xaSbGetVal(wn, fnSigs)))) }()
				s4 := alTail(s3)
				s5 := alTail(s4)
				s6 := func() any { if pairp(s5) { return alTail(s5) }; return nil }()
				return xaAirOk(
					[]any{
						alSym("call-fn"),
						[]any{
							func() any { if (wn == nil) { return fnName }; return wn }(),
							retcnt,
							fcaps,
							inTail,
							wantMv,
							alHead(s3),
							alHead(s4),
							func() any { if pairp(s5) { return alHead(s5) }; return nil }(),
							func() any { if (pairp(s6) && alEq(alHead(s6), alSym("sacc")) && pairp(alTail(s6))) { return alHead(alTail(s6)) }; return nil }(),
						},
					},
				)
			}
		} else if (alEqual(fnName, "t") || alEqual(fnName, "nil")) {
			if (argc > 1030) {
				return xaAirErr("Too many call arguments (max 1030)")
			} else {
				return xaAirOk([]any{alSym("call-clo-sym"), []any{inTail, wantMv}})
			}
		} else {
			return xaAirLPlanBuiltinOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, pureCloOk)
		}
	}
}

// Plan a symbol call with `pure-clo-ok` disabled.
func xaAirLPlanCall(fnName any, argc any, args any, env any, fnSigs any, inTail any, wantMv any) any {
	return xaAirLPlanCallOpts(fnName, argc, args, env, fnSigs, inTail, wantMv, nil)
}

// Lower one `->>` pipeline step by planning the step callee with the threaded value appended as its
// final argument.
func xaAirLEvalThreadStep(step any, lastV any, env any, inTail any, wantMv any, kstk any, st any) any {
	hd := func() any { if symbolp(step) { return step }; return alHead(step) }()
	explicitArgs := func() any { if symbolp(step) { return nil }; return alTail(step) }()
	argc := alWrap((xaListLen(explicitArgs) + 1))
	if (!symbolp(hd)) {
		return xaAirLEvalArgsLast(
			alCons(hd, explicitArgs),
			[]any{lastV},
			env,
			alSym("call-clo"),
			[]any{inTail, wantMv},
			kstk,
			st,
		)
	} else {
		fnName := alStr(hd)
		pr := xaAirLPlanCallOpts(
			fnName,
			argc,
			explicitArgs,
			env,
			xaAirLStFnsigs(st),
			inTail,
			wantMv,
			xaAirLPureCloOkP(st),
		)
		if alTruthy(xaAirErrP(pr)) {
			return xaAirLCont([]any{alSym("err"), alTail(pr)}, kstk, st)
		} else {
			plan := alTail(pr)
			tag := nth(0, plan)
			data := nth(1, plan)
			if alEq(tag, alSym("call-clo-sym")) {
				return xaAirLEvalArgsLast(
					alCons(hd, explicitArgs),
					[]any{lastV},
					env,
					alSym("call-clo"),
					data,
					kstk,
					st,
				)
			} else {
				return xaAirLEvalArgsLast(explicitArgs, []any{lastV}, env, tag, data, kstk, st)
			}
		}
	}
}

// Push all elements of a list onto an iterative AST scan worklist, optionally pairing each with an extra
// tag/context.
func xaAirLPushListItems(xs any, itemTag any, extra any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirLPushListItems(
			alTail(xs),
			itemTag,
			extra,
			alCons(func() any { if (itemTag == nil) { return alHead(xs) }; return []any{alHead(xs), extra} }(), acc),
		)
	}
}

// Queue pair children of `xs` while validating proper-list termination in one pass, returning `orig` if improper.
// local
func xaAirLPushSetqProper(xs any, orig any, acc any) any {
	if (xs == nil) {
		return acc
	} else if (!pairp(xs)) {
		return orig
	} else {
		e := alHead(xs)
		return xaAirLPushSetqProper(
			alTail(xs),
			orig,
			func() any { if pairp(e) { return alCons(e, acc) }; return acc }(),
		)
	}
}

// Queue all `cond` clause test and body forms onto the `__xa_setq` scanner worklist.
func xaAirLPushCondScan(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaAirLPushCondScan(
			alTail(cls),
			func() any { if pairp(cl) { return xaAirLPushSetqProper(cl, acc, acc) }; return acc }(),
		)
	}
}

// Queue all `case` clause body forms onto the `__xa_setq` scanner worklist.
func xaAirLPushCaseScan(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		cl := alHead(cls)
		return xaAirLPushCaseScan(
			alTail(cls),
			func() any { if pairp(cl) { return xaAirLPushSetqProper(alTail(cl), acc, acc) }; return acc }(),
		)
	}
}

// Find `__xa_setq` targets without descending into quoted data or nested lambdas.
func xaAirLScanSetqLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (!pairp(e)) {
			return xaAirLScanSetqLoop(rem, acc)
		} else if (!symbolp(alHead(e))) {
			return xaAirLScanSetqLoop(xaAirLPushSetqProper(e, rem, rem), acc)
		} else {
			hn := alHead(e)
			args := alTail(e)
			if (alEq(hn, alSym("quote")) || alEq(hn, alSym("lambda")) || alEq(hn, alSym("__xa_vec_lit"))) {
				return xaAirLScanSetqLoop(rem, acc)
			} else if alEq(hn, alSym("__xa_setq")) {
				if (!alTruthy(xaAirProperListP(args))) {
					return xaAirLScanSetqLoop(rem, acc)
				} else {
					nm := func() any { if (pairp(args) && symbolp(alHead(args))) { return alStr(alHead(args)) }; return nil }()
					nacc := func() any { if (nm == nil) { return acc }; return xaSbPut(nm, true, acc) }()
					rhs := nth(1, args)
					return xaAirLScanSetqLoop(func() any { if pairp(rhs) { return alCons(rhs, rem) }; return rem }(), nacc)
				}
			} else if alEq(hn, alSym("case")) {
				if (!alTruthy(xaAirProperListP(args))) {
					return xaAirLScanSetqLoop(rem, acc)
				} else {
					tail := xaAirLPushCaseScan(alTail(args), rem)
					return xaAirLScanSetqLoop(
						func() any { if pairp(alHead(args)) { return alCons(alHead(args), tail) }; return tail }(),
						acc,
					)
				}
			} else if alEq(hn, alSym("cond")) {
				if (!alTruthy(xaAirProperListP(args))) {
					return xaAirLScanSetqLoop(rem, acc)
				} else {
					return xaAirLScanSetqLoop(xaAirLPushCondScan(args, rem), acc)
				}
			} else {
				return xaAirLScanSetqLoop(xaAirLPushSetqProper(args, rem, rem), acc)
			}
		}
	}
}

// Pre-scan a function or lambda body (which may be entirely immutable) for `__xa_setq` targets.
func xaAirLScanSetqNames(body any) any {
	return xaAirLScanSetqLoop(body, nil)
}

// Push every expression in a list onto a scope-aware AST worklist paired with the current bound-names set.
func xaAirLPushBoundAll(xs any, bnd any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaAirLPushBoundAll(alTail(xs), bnd, alCons([]any{alHead(xs), bnd}, acc))
	}
}

// Queue `let`/`let*` RHS expressions with their active bound-name set and return the extended sequential
// binding set.
func xaAirLPushLetBnd(bs any, seqP any, bnd any, acc any) any {
	if (bs == nil) {
		return alCons(bnd, acc)
	} else {
		bn := xaAirLLetBindName(alHead(bs))
		if (bn == nil) {
			return xaAirLPushLetBnd(alTail(bs), seqP, bnd, acc)
		} else {
			s1 := alCons([]any{nth(1, bn), bnd}, acc)
			nb := func() any { if alTruthy(seqP) { return xaSbPut(alHead(bn), true, bnd) }; return bnd }()
			return xaAirLPushLetBnd(alTail(bs), seqP, nb, s1)
		}
	}
}

// Queue `cond` clause test and body forms paired with the current lexical bound-name set.
func xaAirLPushCondBnd(cls any, bnd any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLPushCondBnd(alTail(cls), bnd, acc)
		} else {
			return xaAirLPushCondBnd(
				alTail(cls),
				bnd,
				xaAirLPushBoundAll(alTail(cl), bnd, alCons([]any{alHead(cl), bnd}, acc)),
			)
		}
	}
}

// Queue `case` clause body forms paired with the current lexical bound-name set.
func xaAirLPushCaseBnd(cls any, bnd any, acc any) any {
	if (cls == nil) {
		return acc
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return xaAirLPushCaseBnd(alTail(cls), bnd, acc)
		} else {
			return xaAirLPushCaseBnd(alTail(cls), bnd, xaAirLPushBoundAll(alTail(cl), bnd, acc))
		}
	}
}

// Walk expressions tracking lexical shadowing to find outer mutable-variable keys written by `__xa_setq`.
func xaAirLCollectMkeysLoop(stk any, env any, seen any, accRev any) any {
	if (stk == nil) {
		return reverse(accRev)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := nth(0, it)
		bnd := nth(1, it)
		if (!(pairp(e) && alTruthy(xaAirProperListP(e)))) {
			return xaAirLCollectMkeysLoop(rem, env, seen, accRev)
		} else if (!symbolp(alHead(e))) {
			return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(e, bnd, rem), env, seen, accRev)
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			if (alEqual(hn, "quote") || alEqual(hn, "lambda") || alEqual(hn, "__xa_vec_lit")) {
				return xaAirLCollectMkeysLoop(rem, env, seen, accRev)
			} else if alEqual(hn, "__xa_setq") {
				nm := func() any { if (pairp(args) && symbolp(alHead(args))) { return alStr(alHead(args)) }; return nil }()
				vh := func() any { if ((!(nm == nil)) && (xaSbHasP(nm, bnd) == nil)) { return xaSbGetVal(nm, env) }; return nil }()
				mkey := func() any { if (pairp(vh) && alEq(alHead(vh), alSym("mut"))) { return nth(1, vh) }; return nil }()
				addP := ((!(mkey == nil)) && (xaSbHasP(mkey, seen) == nil))
				nseen := func() any { if alTruthy(addP) { return xaSbPut(mkey, true, seen) }; return seen }()
				nacc := func() any { if alTruthy(addP) { return alCons(mkey, accRev) }; return accRev }()
				nstk := func() any { if pairp(alTail(args)) { return alCons([]any{nth(1, args), bnd}, rem) }; return rem }()
				return xaAirLCollectMkeysLoop(nstk, env, nseen, nacc)
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLCollectMkeysLoop(rem, env, seen, accRev)
				} else {
					seqP := alEqual(hn, "let*")
					pr := xaAirLPushLetBnd(alHead(args), seqP, bnd, rem)
					nbnd := func() any { if alTruthy(seqP) { return alHead(pr) }; return xaAirLBindLetNames(alHead(args), bnd) }()
					return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(alTail(args), nbnd, alTail(pr)), env, seen, accRev)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLCollectMkeysLoop(rem, env, seen, accRev)
				} else {
					nbnd := xaAirLBindSymNames(alHead(args), bnd)
					s1 := alCons([]any{nth(1, args), bnd}, rem)
					return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(alTail(alTail(args)), nbnd, s1), env, seen, accRev)
				}
			} else if alEqual(hn, "case") {
				nstk := func() any { if pairp(args) { return alCons([]any{alHead(args), bnd}, xaAirLPushCaseBnd(alTail(args), bnd, rem)) }; return rem }()
				return xaAirLCollectMkeysLoop(nstk, env, seen, accRev)
			} else if alEqual(hn, "cond") {
				return xaAirLCollectMkeysLoop(xaAirLPushCondBnd(args, bnd, rem), env, seen, accRev)
			} else {
				return xaAirLCollectMkeysLoop(xaAirLPushBoundAll(args, bnd, rem), env, seen, accRev)
			}
		}
	}
}

// Deduplicate and append mutable-variable keys while preserving first-seen order.
func xaAirLUnionMkeysLoop(xs any, seen any, accRev any) any {
	if (xs == nil) {
		return reverse(accRev)
	} else {
		k := alHead(xs)
		if alTruthy(xaSbHasP(k, seen)) {
			return xaAirLUnionMkeysLoop(alTail(xs), seen, accRev)
		} else {
			return xaAirLUnionMkeysLoop(alTail(xs), xaSbPut(k, true, seen), alCons(k, accRev))
		}
	}
}

// Collect the ordered union of outer mutable-variable keys and any keys mutated within a list of expressions.
func xaAirLCollectSetqMkeys(exprs any, env any, outerMkeys any) any {
	initStk := xaAirLPushBoundAll(exprs, map[any]any{}, nil)
	found := xaAirLCollectMkeysLoop(initStk, env, map[any]any{}, nil)
	return xaAirLUnionMkeysLoop(
		found,
		map[any]any{},
		reverse(xaAirLUnionMkeysLoop(outerMkeys, map[any]any{}, nil)),
	)
}

// Queue `->>` step symbols and subexpressions paired with the current lexical bound-name set for
// free-variable analysis.
func xaAirLPushThreadBnd(steps any, bnd any, acc any) any {
	if (steps == nil) {
		return acc
	} else {
		s := alHead(steps)
		s1 := func() any {
			if symbolp(s) {
				return alCons([]any{s, bnd}, acc)
			} else if (pairp(s) && alTruthy(xaAirProperListP(s))) {
				return xaAirLPushBoundAll(s, bnd, acc)
			} else {
				return acc
			}
		}()
		return xaAirLPushThreadBnd(alTail(steps), bnd, s1)
	}
}

// Compute the ordered list of captured `(name . outer-ssa)` free variables referenced inside a `lambda` body.
func xaAirLFreeVarsLoop(stk any, env any, st any, seen any, accRev any) any {
	if (stk == nil) {
		return reverse(accRev)
	} else {
		it := alHead(stk)
		rem := alTail(stk)
		e := nth(0, it)
		bnd := nth(1, it)
		if symbolp(e) {
			nm := alStr(e)
			if ((!alTruthy(xaBiAliasP(nm))) && (xaSbHasP(nm, bnd) == nil) && (xaSbHasP(nm, seen) == nil)) {
				ev := xaSbGetVal(nm, env)
				if (!(ev == nil)) {
					ssa := xaAirLLookupVar(ev, st)
					return xaAirLFreeVarsLoop(rem, env, st, xaSbPut(nm, true, seen), alCons(alCons(nm, ssa), accRev))
				} else {
					return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
				}
			} else {
				return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
			}
		} else if (!(pairp(e) && alTruthy(xaAirProperListP(e)))) {
			return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
		} else if (!symbolp(alHead(e))) {
			return xaAirLFreeVarsLoop(xaAirLPushBoundAll(e, bnd, rem), env, st, seen, accRev)
		} else {
			hn := alStr(alHead(e))
			args := alTail(e)
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
			} else if alEqual(hn, "lambda") {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
				} else {
					pr := xaAirLParseParamsFull(alHead(args))
					if alTruthy(xaAirErrP(pr)) {
						return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
					} else {
						rns := nth(2, alTail(pr))
						nbnd := xaAirLSeedParamNamesSet(rns, bnd)
						return xaAirLFreeVarsLoop(xaAirLPushBoundAll(alTail(args), nbnd, rem), env, st, seen, accRev)
					}
				}
			} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
				if ((args == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
				} else {
					seqP := alEqual(hn, "let*")
					pr := xaAirLPushLetBnd(alHead(args), seqP, bnd, rem)
					nbnd := func() any { if alTruthy(seqP) { return alHead(pr) }; return xaAirLBindLetNames(alHead(args), bnd) }()
					return xaAirLFreeVarsLoop(xaAirLPushBoundAll(alTail(args), nbnd, alTail(pr)), env, st, seen, accRev)
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((args == nil) || (alTail(args) == nil) || (!alTruthy(xaAirProperListP(alHead(args))))) {
					return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
				} else {
					nbnd := xaAirLBindSymNames(alHead(args), bnd)
					s1 := alCons([]any{nth(1, args), bnd}, rem)
					return xaAirLFreeVarsLoop(xaAirLPushBoundAll(alTail(alTail(args)), nbnd, s1), env, st, seen, accRev)
				}
			} else if alEqual(hn, "case") {
				nstk := func() any { if pairp(args) { return alCons([]any{alHead(args), bnd}, xaAirLPushCaseBnd(alTail(args), bnd, rem)) }; return rem }()
				return xaAirLFreeVarsLoop(nstk, env, st, seen, accRev)
			} else if alEqual(hn, "cond") {
				return xaAirLFreeVarsLoop(xaAirLPushCondBnd(args, bnd, rem), env, st, seen, accRev)
			} else if alEqual(hn, "->>") {
				if (args == nil) {
					return xaAirLFreeVarsLoop(rem, env, st, seen, accRev)
				} else {
					return xaAirLFreeVarsLoop(
						alCons([]any{alHead(args), bnd}, xaAirLPushThreadBnd(alTail(args), bnd, rem)),
						env,
						st,
						seen,
						accRev,
					)
				}
			} else if (alTruthy(xaAirLSpecialFormP(hn)) || alTruthy(xaBiAliasP(hn))) {
				return xaAirLFreeVarsLoop(xaAirLPushBoundAll(args, bnd, rem), env, st, seen, accRev)
			} else {
				return xaAirLFreeVarsLoop(xaAirLPushBoundAll(e, bnd, rem), env, st, seen, accRev)
			}
		}
	}
}

// Seed a function or lambda entry environment from parameters, allocating mutable slots for any
// parameter mutated by `__xa_setq`.
func xaAirLSeedParamEnvMut(params any, rawPnames any, env any, used any, st any) any {
	if (params == nil) {
		return []any{env, used, st}
	} else {
		ssaNm := nth(0, alHead(params))
		rawNm := func() any { if pairp(rawPnames) { return alHead(rawPnames) }; return ssaNm }()
		br := xaAirLBindLex(rawNm, ssaNm, env, st)
		return xaAirLSeedParamEnvMut(
			alTail(params),
			func() any { if pairp(rawPnames) { return alTail(rawPnames) }; return nil }(),
			alHead(br),
			xaSbPut(ssaNm, true, used),
			alTail(br),
		)
	}
}

// Bind post-guard `body_0` SSA block parameters back to source parameter names, creating mutable slots
// where needed.
func xaAirLBindBodyParamsMut(rawPnames any, bnames any, env any, bparamsAcc any, st any) any {
	if (rawPnames == nil) {
		return []any{env, reverse(bparamsAcc), st}
	} else {
		rawNm := alHead(rawPnames)
		bnm := alHead(bnames)
		br := xaAirLBindLex(rawNm, bnm, env, st)
		return xaAirLBindBodyParamsMut(
			alTail(rawPnames),
			alTail(bnames),
			alHead(br),
			alCons([]any{bnm, "val", nil}, bparamsAcc),
			alTail(br),
		)
	}
}

// Emit `l.load` instructions at offsets `36 + 8*i` from `l.clo.self` to unpack captured closure
// variables into the lambda entry environment.
func xaAirLEmitLamCapsLoop(caps any, selfClo any, idx any, env any, st any) any {
	if (caps == nil) {
		return alCons(env, st)
	} else {
		origNm := alHead(alHead(caps))
		off := alWrap((36 + alWrap((8 * idx))))
		lr := xaAirLEmit1(
			"cap",
			"val",
			"l.load",
			[]any{[]any{alSym("imm-type"), "val"}, []any{alSym("var"), selfClo}, []any{alSym("imm-i"), off}},
			st,
		)
		br := xaAirLBindLex(origNm, alHead(lr), env, alTail(lr))
		return xaAirLEmitLamCapsLoop(alTail(caps), selfClo, alWrap((idx + 1)), alHead(br), alTail(br))
	}
}

// Mint a unique lifted lambda function name `__air_lam_<root>_<id>` avoiding collisions with existing signatures.
func xaAirLFreshLamName(rootFn any, lamId any, fnSigs any) any {
	cand := xaCat4("__air_lam_", rootFn, "_", alStr(lamId))
	if (xaSbHasP(cand, fnSigs) == nil) {
		return alCons(cand, alWrap((lamId + 1)))
	} else {
		return xaAirLFreshLamName(rootFn, alWrap((lamId + 1)), fnSigs)
	}
}

// Extract `(var <ssa>)` operands for captured outer values to pass into `h.clo.new`.
func xaAirLCapVarsLoop(caps any, acc any) any {
	if (caps == nil) {
		return reverse(acc)
	} else {
		return xaAirLCapVarsLoop(alTail(caps), alCons([]any{alSym("var"), alTail(alHead(caps))}, acc))
	}
}

// Extract a compiler-injected leading `(__xa_lam_ret "<kind>")` return-guard directive from a lambda body,
// returning `(cons kind-str remaining-body)` or `(cons nil body0)` when absent.
func xaAirLExtractLamRet(body0 any) any {
	if (pairp(body0) && pairp(alTail(body0))) {
		hd := alHead(body0)
		if (pairp(hd) &&
			alTruthy(xaAirProperListP(hd)) &&
			(xaListLen(hd) == 2) &&
			alTruthy(xaAirLSymEq(alHead(hd), "__xa_lam_ret")) &&
			stringp(nth(1, hd))) {
			return alCons(nth(1, hd), alTail(body0))
		} else {
			return alCons(nil, body0)
		}
	} else {
		return alCons(nil, body0)
	}
}

// Lambda-lift an anonymous `(lambda params body...)` into a top-level AIR function, record it in module
// state, and emit `h.clo.new` with its captures.
func xaAirLLowerLambda(pforms any, body0 any, env any, st any) any {
	if (!alTruthy(xaAirProperListP(pforms))) {
		return alCons(xaAirErr("air-lower: lambda params must be proper list"), st)
	} else {
		pr := xaAirLParseParamsFull(pforms)
		if alTruthy(xaAirErrP(pr)) {
			return alCons(pr, st)
		} else {
			pinfo := alTail(pr)
			params := nth(0, pinfo)
			pguards := nth(1, pinfo)
			rawPnames := nth(2, pinfo)
			lret := xaAirLExtractLamRet(body0)
			lamRetGk := alHead(lret)
			body := xaAirLStripContracts(alTail(lret))
			if (xaListLen(params) > 1030) {
				return alCons(xaAirErr("air-lower: Too many function parameters (max 1030)"), st)
			} else if (body == nil) {
				return alCons(xaAirErr("air-lower: empty lambda body"), st)
			} else {
				bnd0 := xaAirLSeedParamNamesSet(rawPnames, map[any]any{})
				caps := xaAirLFreeVarsLoop(xaAirLPushBoundAll(body, bnd0, nil), env, st, map[any]any{}, nil)
				fnSigs0 := xaAirLStFnsigs(st)
				root0 := func() any {
					rf := xaAirLStRootfn(st)
					if (stringp(rf) && (alLen(rf) > 0)) {
						return rf
					} else {
						cf := xaAirLStFn(st)
						if stringp(cf) {
							return cf
						} else {
							return "fn"
						}
					}
				}()
				lnr := xaAirLFreshLamName(root0, xaAirLStLamid(st), fnSigs0)
				lamName := alHead(lnr)
				nlamId := alTail(lnr)
				retcnt := func() any { if (!(lamRetGk == nil)) { return 1 }; return xaAirLInferFnRetcnt(body, xaAppendFast(rawPnames, caps), alCons(fnSigs0, true)) }()
				rguards := func() any {
					if ((lamRetGk == nil) || alEqual(lamRetGk, "any")) {
						return nil
					} else {
						gk := xaAirLGuardKindSym(lamRetGk)
						if (gk == nil) {
							return nil
						} else {
							return []any{gk}
						}
					}
				}()
				if (retcnt > 8) {
					return alCons(xaAirErr("values: more than 8 return values not supported"), st)
				} else {
					hasPguards := xaAirLHasNonnilP(pguards)
					selfTgt := func() any { if alTruthy(hasPguards) { return "body_0" }; return "entry" }()
					sq := xaAirLScanSetqNames(body)
					eu := xaAirLSeedParamEnv(params, map[any]any{}, map[any]any{})
					used0 := alTail(eu)
					stLam1 := xaAirLStInheritUret(
						st,
						xaAirLStMkLam(
							st,
							lamName,
							xaListLen(params),
							retcnt,
							fnSigs0,
							rguards,
							selfTgt,
							func() any { if alTruthy(hasPguards) { return pguards }; return nil }(),
							nlamId,
							sq,
							root0,
							used0,
						),
					)
					stEnt0 := xaAirLOpenBlk("entry", params, nil, stLam1)
					capRes := func() any {
						if (caps == nil) {
							return alCons(map[any]any{}, stEnt0)
						} else {
							scr := xaAirLEmit1("sclo", "val", "l.clo.self", nil, stEnt0)
							return xaAirLEmitLamCapsLoop(caps, alHead(scr), 0, map[any]any{}, alTail(scr))
						}
					}()
					env1 := alHead(capRes)
					stEnt1 := alTail(capRes)
					prep := func() any {
						if (!alTruthy(hasPguards)) {
							se := xaAirLSeedParamEnvMut(params, rawPnames, env1, used0, stEnt1)
							return alCons(nth(0, se), nth(2, se))
						} else {
							gr := xaAirLEmitParamGuardsLoop(params, pguards, stEnt1, nil)
							gvars := alHead(gr)
							st1 := xaAirLCloseBlk(xaAirLJumpTerm("body_0", gvars, alTail(gr)), alTail(gr))
							bvr := xaAirLFreshValsLoop("bp_", xaListLen(params), st1, nil)
							bpnames := alHead(bvr)
							bpSpecs := xaAirLParamsAddNilFacts(xaAirLMkDstSpecs(bpnames, nil), nil)
							st2 := xaAirLOpenBlkMut("body_0", bpSpecs, nil, alTail(bvr))
							bb := xaAirLBindBodyParamsMut(rawPnames, bpnames, env1, nil, st2)
							return alCons(nth(0, bb), nth(2, bb))
						}
					}()
					res := xaAirLEvalSeq(body, alHead(prep), true, xaAirLRetcntCapacity(retcnt), nil, alTail(prep))
					vres := alHead(res)
					stEnd := alTail(res)
					if alEq(alHead(vres), alSym("err")) {
						return alCons(xaAirErr(nth(1, vres)), st)
					} else {
						rawBlks := reverse(xaAirLStFblks(stEnd))
						bi := xaAirLBuildBlksLoop(
							rawBlks,
							0,
							xaAirLStLoophdr(stEnd),
							selfTgt,
							nil,
							map[any]any{},
							nil,
							0,
							map[any]any{},
						)
						rets := xaAirLNVals(xaAirLRetcntCapacity(retcnt), nil)
						lamCaps := xaAirLStRcaps(stEnd)
						lamFn := xaAirMkFn(
							lamName,
							params,
							rets,
							0,
							lamCaps,
							xaAirListToVec(nth(0, bi)),
							nth(1, bi),
							nth(2, bi),
							nth(3, bi),
							func() any { if (retcnt < 0) { return []any{"var-results"} }; return nil }(),
						)
						fnSigs1 := xaSbPut(lamName, []any{xaListLen(params), retcnt, lamCaps, rguards}, xaAirLStFnsigs(stEnd))
						nlifted := alCons(lamFn, xaAirLStLifted(stEnd))
						stBack := xaAirLStRestoreLam(st, stEnd, fnSigs1, nlifted)
						cattrs := xaAirLCapsAttrs(lamCaps)
						stCap := xaAirLStAddCap(stBack, lamCaps)
						cloArgs := alCons([]any{alSym("imm-sym"), lamName}, xaAirLCapVarsLoop(caps, nil))
						cr := xaAirLEmit1Attrs("clo", "val", "h.clo.new", cloArgs, cattrs, stCap)
						return alCons(xaAirOk(alHead(cr)), alTail(cr))
					}
				}
			}
		}
	}
}

// Unbox raw-f64-struct constructor fields: an `h.check` of kind `f64` (trapping with `type` like a field type guard;
// dropped when the field is proven f64) then `h.f64.unbox`, which reuses the raw register of a same-block f64 result
// whose box H->L lowering then elides.
func xaAirLUnboxF64Loop(vnames any, st any, acc any) any {
	if (vnames == nil) {
		return alCons(reverse(acc), st)
	} else {
		v := alHead(vnames)
		cr := xaAirLEmit1(
			"fc",
			"val",
			"h.check",
			[]any{[]any{alSym("imm-kind"), "f64"}, []any{alSym("var"), v}},
			st,
		)
		ur := xaAirLEmit1("fu", "f64", "h.f64.unbox", []any{[]any{alSym("var"), alHead(cr)}}, alTail(cr))
		return xaAirLUnboxF64Loop(alTail(vnames), alTail(ur), alCons(alHead(ur), acc))
	}
}

// Store unboxed `f64` or `i64` field values sequentially at byte offsets `16 + 8*i` of a freshly
// allocated raw struct.
func xaAirLStoreRawFields(mty any, p any, uvars any, idx any, st any) any {
	if (uvars == nil) {
		return st
	} else {
		st1 := xaAirLEmit0(
			"l.store",
			[]any{
				[]any{alSym("imm-type"), mty},
				[]any{alSym("var"), p},
				[]any{alSym("imm-i"), alWrap((16 + alWrap((idx * 8))))},
				[]any{alSym("var"), alHead(uvars)},
			},
			st,
		)
		return xaAirLStoreRawFields(mty, p, alTail(uvars), alWrap((idx + 1)), st1)
	}
}

// Strip an outer `(quote sym)` wrapper from a raw-struct tag argument if present.
func xaAirLUnwrapTagSym(tagQ any) any {
	if (pairp(tagQ) &&
		alTruthy(xaAirProperListP(tagQ)) &&
		alTruthy(xaAirLSymEq(alHead(tagQ), "quote")) &&
		pairp(alTail(tagQ))) {
		return nth(1, tagQ)
	} else {
		return tagQ
	}
}

// Lower `__xa_raw_f64_struct`: unbox f64 fields, allocate a subtag-120 object, store its tag and unboxed
// fields, and tag as pointer 5.
func xaAirLEmitRawF64Struct(tagQ any, vnames any, st any) any {
	ur := xaAirLUnboxF64Loop(vnames, st, nil)
	uvars := alHead(ur)
	st1 := alTail(ur)
	tr := xaAirLQuoteEval(xaAirLUnwrapTagSym(tagQ), st1)
	tagV := alHead(tr)
	st2 := alTail(tr)
	k := xaListLen(uvars)
	totb := alWrap((16 + alWrap((k * 8))))
	hdr := alWrap((alWrap((totb * 256)) + 120))
	pr := xaAirLEmit1(
		"rs",
		"ptr",
		"l.alloc",
		[]any{[]any{alSym("imm-i"), totb}, []any{alSym("imm-i"), hdr}},
		st2,
	)
	p := alHead(pr)
	__th_1 := xaAirLEmit0(
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), p},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("var"), tagV},
		},
		alTail(pr),
	)
	__th_2 := xaAirLStoreRawFields("f64", p, uvars, 0, __th_1)
	return xaAirLEmit1(
		"rfs",
		"val",
		"l.tag",
		[]any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 5}},
		__th_2,
	)
}

// Emit inline fixnum-shift fast paths plus bignum `rt_val_to_raw_i64` / `trap i64` slow paths to unbox
// raw-i64-struct fields.
func xaAirLUnboxI64Loop(vnames any, st any, acc any) any {
	if (vnames == nil) {
		return alCons(reverse(acc), st)
	} else {
		v := alHead(vnames)
		wr := xaAirLEmit1("iw", "i64", "l.val.bits", []any{[]any{alSym("var"), v}}, st)
		w := alHead(wr)
		tgr := xaAirLEmit1(
			"itg",
			"i64",
			"l.and",
			[]any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 7}},
			alTail(wr),
		)
		isf := xaAirLEmit1(
			"ifx",
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 0}},
			alTail(tgr),
		)
		bf := xaAirLFreshBlk("rif_", alTail(isf))
		bs := xaAirLFreshBlk("ris_", alTail(bf))
		bd := xaAirLFreshBlk("rid_", alTail(bs))
		bt := xaAirLFreshBlk("rit_", alTail(bd))
		bb := xaAirLFreshBlk("rib_", alTail(bt))
		st1 := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(isf)},
					[]any{alSym("blk-ref"), alHead(bf), nil},
					[]any{alSym("blk-ref"), alHead(bs), nil},
				},
				nil,
				nil,
			),
			alTail(bb),
		)
		st2 := xaAirLOpenBlk(alHead(bf), nil, nil, st1)
		rfr := xaAirLEmit1("irf", "i64", "l.sar", []any{[]any{alSym("var"), w}, []any{alSym("imm-i"), 3}}, st2)
		st3 := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), alHead(bd), []any{[]any{alSym("var"), alHead(rfr)}}}},
				nil,
				nil,
			),
			alTail(rfr),
		)
		st4 := xaAirLOpenBlk(alHead(bs), nil, []any{"cold"}, st3)
		is6 := xaAirLEmit1(
			"ib6",
			"b1",
			"l.eq",
			[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 6}},
			st4,
		)
		st4a := xaAirLCloseBlk(
			xaAirMkTerm(
				"br",
				[]any{
					[]any{alSym("var"), alHead(is6)},
					[]any{alSym("blk-ref"), alHead(bb), nil},
					[]any{alSym("blk-ref"), alHead(bt), nil},
				},
				nil,
				nil,
			),
			alTail(is6),
		)
		st4b := xaAirLOpenBlk(alHead(bt), nil, []any{"cold"}, st4a)
		st4c := xaAirLCloseBlk(
			xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "i64"}, []any{alSym("var"), v}}, nil, nil),
			st4b,
		)
		st4d := xaAirLOpenBlk(alHead(bb), nil, []any{"cold"}, st4c)
		rsr := xaAirLEmit1(
			"irs",
			"i64",
			"call.rt",
			[]any{[]any{alSym("imm-sym"), "rt_val_to_raw_i64"}, []any{alSym("var"), v}},
			st4d,
		)
		st5 := xaAirLCloseBlk(
			xaAirMkTerm(
				"jump",
				[]any{[]any{alSym("blk-ref"), alHead(bd), []any{[]any{alSym("var"), alHead(rsr)}}}},
				nil,
				nil,
			),
			alTail(rsr),
		)
		rvr := xaAirLFreshVal("iru_", st5)
		st6 := xaAirLOpenBlk(alHead(bd), []any{[]any{alHead(rvr), "i64", nil}}, nil, alTail(rvr))
		return xaAirLUnboxI64Loop(alTail(vnames), st6, alCons(alHead(rvr), acc))
	}
}

// Lower `__xa_raw_i64_struct`: unbox i64 fields, allocate a subtag-152 object, store its tag and unboxed
// fields, and tag as pointer 5.
func xaAirLEmitRawI64Struct(tagQ any, vnames any, st any) any {
	ur := xaAirLUnboxI64Loop(vnames, st, nil)
	rvars := alHead(ur)
	st1 := alTail(ur)
	tr := xaAirLQuoteEval(xaAirLUnwrapTagSym(tagQ), st1)
	tagV := alHead(tr)
	st2 := alTail(tr)
	k := xaListLen(rvars)
	totb := alWrap((16 + alWrap((k * 8))))
	hdr := alWrap((alWrap((totb * 256)) + 152))
	pr := xaAirLEmit1(
		"rs",
		"ptr",
		"l.alloc",
		[]any{[]any{alSym("imm-i"), totb}, []any{alSym("imm-i"), hdr}},
		st2,
	)
	p := alHead(pr)
	__th_1 := xaAirLEmit0(
		"l.store",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), p},
			[]any{alSym("imm-i"), 8},
			[]any{alSym("var"), tagV},
		},
		alTail(pr),
	)
	__th_2 := xaAirLStoreRawFields("i64", p, rvars, 0, __th_1)
	return xaAirLEmit1(
		"ris",
		"val",
		"l.tag",
		[]any{[]any{alSym("var"), p}, []any{alSym("imm-i"), 5}},
		__th_2,
	)
}

// Lower constant-index `__xa_raw_f64_ref` on a raw f64 struct known to hold field `ci`: load the field and box it with
// `h.f64.box` (elided by H->L lowering when only same-block f64 consumers use it).
func xaAirLEmitRawKnownF64Ref(objV any, ci any, st any) any {
	fvr := xaAirLEmit1(
		"rfv",
		"f64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "f64"},
			[]any{alSym("var"), objV},
			[]any{alSym("imm-i"), alWrap((11 + alWrap((alWrap((ci - 1)) * 8))))},
		},
		st,
	)
	return xaAirLEmit1("rfb", "val", "h.f64.box", []any{[]any{alSym("var"), alHead(fvr)}}, alTail(fvr))
}

// Lower constant-index `__xa_raw_i64_ref` on a raw i64 struct known to hold field `ci`: load the field and box it as a
// fixnum, or as a bignum through cold `rt_i64_to_val` when it does not fit.
func xaAirLEmitRawKnownI64Ref(objV any, ci any, st any) any {
	rvr := xaAirLEmit1(
		"rrv",
		"i64",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "i64"},
			[]any{alSym("var"), objV},
			[]any{alSym("imm-i"), alWrap((11 + alWrap((alWrap((ci - 1)) * 8))))},
		},
		st,
	)
	rv := alHead(rvr)
	shr := xaAirLFreshVal("rsh_", alTail(rvr))
	ovfr := xaAirLFreshVal("rov_", alTail(shr))
	st1 := xaAirLEmitInst(
		xaAirMkInst(
			[]any{[]any{alHead(shr), "i64"}, []any{alHead(ovfr), "b1"}},
			"l.mul.ovf",
			[]any{[]any{alSym("var"), rv}, []any{alSym("imm-i"), 8}},
			nil,
			nil,
			nil,
		),
		alTail(ovfr),
	)
	bo := xaAirLFreshBlk("rso_", st1)
	bv := xaAirLFreshBlk("rsv_", alTail(bo))
	bj := xaAirLFreshBlk("rsj_", alTail(bv))
	st2 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(ovfr)},
				[]any{alSym("blk-ref"), alHead(bv), nil},
				[]any{alSym("blk-ref"), alHead(bo), nil},
			},
			nil,
			nil,
		),
		alTail(bj),
	)
	fwr := xaAirLEmit1(
		"rfx",
		"val",
		"l.fix.word",
		[]any{[]any{alSym("var"), alHead(shr)}},
		xaAirLOpenBlk(alHead(bo), nil, nil, st2),
	)
	st3 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(fwr)}}}},
			nil,
			nil,
		),
		alTail(fwr),
	)
	bvr := xaAirLEmit1(
		"rbg",
		"val",
		"call.rt",
		[]any{[]any{alSym("imm-sym"), "rt_i64_to_val"}, []any{alSym("var"), rv}},
		xaAirLOpenBlk(alHead(bv), nil, []any{"cold"}, st3),
	)
	st4 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(bvr)}}}},
			nil,
			nil,
		),
		alTail(bvr),
	)
	resr := xaAirLFreshVal("rr_", st4)
	return alCons(alHead(resr), xaAirLOpenBlk(alHead(bj), []any{[]any{alHead(resr), "val", nil}}, nil, alTail(resr)))
}

// Field count of the raw struct (subtag `sub`) that symbol `e` names in `env` when it is a struct parameter whose
// guard dominates the whole body (or was elided as proven): the third table of the function's FBIP slot. Else nil.
func xaAirLKnownRawStructNf(sub any, e any, env any, st any) any {
	fb := xaAirLStFbip(st)
	if ((!pairp(fb)) || (!pairp(alTail(fb))) || (!pairp(alTail(alTail(fb)))) || (!symbolp(e))) {
		return nil
	} else {
		km := nth(2, fb)
		vh := xaSbGetVal(alStr(e), env)
		hit := func() any { if (stringp(vh) && (!(km == nil))) { return xaSbGetVal(vh, km) }; return nil }()
		if (pairp(hit) && alEqual(alHead(hit), sub)) {
			return alTail(hit)
		} else {
			return nil
		}
	}
}

// Map `(pname sub nf)` struct/tuple, `(pname 'opt kind)` optional and `(pname 'st (nf . tag))` exact boxed struct
// parameter entries through the entry environment to SSA name -> `(sub . nf)` or `('opt . kind)`, and
// `xa-air-l-sacc-key` of the SSA name -> `(nf . tag)`.
func xaAirLKnownStructMap(kst any, env any, acc any) any {
	if (kst == nil) {
		return acc
	} else {
		it := alHead(kst)
		vh := xaSbGetVal(nth(0, it), env)
		tag := nth(1, it)
		return xaAirLKnownStructMap(
			alTail(kst),
			env,
			func() any {
				if alEq(tag, alSym("notc")) {
					return xaSbPut(" ?notc", true, acc)
				} else if (!stringp(vh)) {
					return acc
				} else if alEq(tag, alSym("st")) {
					return xaSbPut(xaAirLSaccKey(vh), nth(2, it), acc)
				} else if alEq(tag, alSym("vs")) {
					return xaSbPut(xaVlinSvVsKey(vh), nth(2, it), acc)
				} else if (numberp(tag) || alEq(tag, alSym("opt"))) {
					return xaSbPut(vh, alCons(tag, nth(2, it)), acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Map `(pname uniq base)` unique (`!T`) parameter entries through the entry environment to ownership entries at arena
// depth 0 (the `__u:<param>` seeds).
func xaAirLUniqParamMap(kst any, env any, acc any) any {
	if (kst == nil) {
		return acc
	} else {
		vh := xaSbGetVal(nth(0, alHead(kst)), env)
		return xaAirLUniqParamMap(
			alTail(kst),
			env,
			func() any { if (stringp(vh) && alEq(nth(1, alHead(kst)), alSym("uniq"))) { return xaSbPut(xaAirLUniqKey(nth(0, alHead(kst)), vh), alCons(nth(2, alHead(kst)), 0), acc) }; return acc }(),
		)
	}
}

// Explicit-stack walk behind xa-air-l-uniq-expr-base over `(expr . shadow)` items; `shadow` maps each name a walked
// `let`/`let*`/`mv-let` binds to its `!T` kind ("" for a plain binder). Every value leaf must yield the one kind `acc`: a leaf
// with no unique kind, or a second kind, fails the walk with nil, and a diverging leaf (`error`) adds no kind.
func xaAirLUniqWalk(stk any, acc any, env any, st any) any {
	if (stk == nil) {
		return acc
	} else {
		step := xaAirLUniqStep(alHead(alHead(stk)), alTail(alHead(stk)), env, st)
		if (step == nil) {
			return nil
		} else if alEq(step, alSym("div")) {
			return xaAirLUniqWalk(alTail(stk), acc, env, st)
		} else if stringp(step) {
			if ((acc == nil) || alEqual(acc, step)) {
				return xaAirLUniqWalk(alTail(stk), step, env, st)
			} else {
				return nil
			}
		} else {
			return xaAirLUniqWalk(xaAppendFast(step, alTail(stk)), acc, env, st)
		}
	}
}

// One xa-air-l-uniq-walk step: the unique container kind leaf `e` yields, `'div` for a form that never returns, the
// `(expr . shadow)` items (join arms, an update target, a `__xa_uniq` initializer) that decide its kind, or nil.
func xaAirLUniqStep(e any, sh any, env any, st any) any {
	if symbolp(e) {
		return xaAirLUniqSymSh(e, sh, env, st)
	} else if (!(pairp(e) && symbolp(alHead(e)) && (!(alHead(e) == nil)) && alTruthy(xaAirProperListP(e)))) {
		return nil
	} else {
		return xaAirLUniqFormStep(alStr(alHead(e)), alTail(e), sh, env, st)
	}
}

// Kind a symbol leaf owns: a walked `let` binder shadows the function scope (a `!T` binder owns its kind, a plain
// binder none); any other name owns what xa-air-l-uniq-sym-base finds for it in the function scope.
func xaAirLUniqSymSh(e any, sh any, env any, st any) any {
	nm := func() any { if ((e == nil) || alEq(e, true)) { return "" }; return alStr(e) }()
	if ((!(alEqual(nm, ""))) && alTruthy(xaSbHasP(nm, sh))) {
		k := xaSbGetVal(nm, sh)
		if alEqual(k, "") {
			return nil
		} else {
			return k
		}
	} else {
		return xaAirLUniqSymBase(e, env, st)
	}
}

// Step for a call form `(hn . args)`: a join yields its value arms (a two-armed `if`, which falls through to a shared
// nil, yields none), `__xa_uniq` its initializer (a contract `cc-borrow` read, or the nil-based marker of a typed match,
// whose third slot is not `cc-borrow`, is entered or refused accordingly), `return-val` diverges, a local head yields no
// kind and a module function head its `!T` return kind, else the builtin step.
func xaAirLUniqFormStep(hn any, args any, sh any, env any, st any) any {
	argc := xaListLen(args)
	if alEqual(hn, "if") {
		if (argc == 3) {
			return []any{alCons(nth(1, args), sh), alCons(nth(2, args), sh)}
		} else {
			return nil
		}
	} else if alEqual(hn, "cond") {
		return xaAirLUniqCondArms(args, sh, env, st, nil)
	} else if alEqual(hn, "case") {
		if (argc >= 2) {
			return xaAirLUniqCaseArms(alTail(args), sh, nil)
		} else {
			return nil
		}
	} else if alEqual(hn, "progn") {
		if (argc >= 1) {
			return []any{alCons(xaAirLUniqLast(args), sh)}
		} else {
			return nil
		}
	} else if (alEqual(hn, "let") || alEqual(hn, "let*")) {
		return xaAirLUniqLetArm(args, sh, st)
	} else if alEqual(hn, "mv-let") {
		return xaAirLUniqMvletArm(args, sh)
	} else if alEqual(hn, "__xa_uniq") {
		if ((argc >= 2) && (!((argc >= 3) && alEq(nth(2, args), alSym("cc-borrow"))))) {
			return []any{alCons(nth(1, args), sh)}
		} else {
			return nil
		}
	} else if alEqual(hn, "return-val") {
		return alSym("div")
	} else if ((!alTruthy(xaBiAliasP(hn))) && (alTruthy(xaSbHasP(hn, sh)) || alTruthy(xaSbHasP(hn, env)))) {
		return nil
	} else if ((!alTruthy(xaBiAliasP(hn))) && alTruthy(xaSbHasP(hn, xaAirLStFnsigs(st)))) {
		return xaAirLUniqCallBase(hn, st)
	} else {
		return xaAirLUniqBiStep(xaBiName(hn), args, argc, sh, env, st)
	}
}

// Builtin step: a fresh container's kind, an ownership-preserving update's target arm, `'div` for `error` (also its
// `__xa_b_error` alias, the `match` fallthrough), or nil.
func xaAirLUniqBiStep(bn any, args any, argc any, sh any, env any, st any) any {
	fp := xaAirLUniqFreshBase(bn, argc)
	ui := func() any { if (fp == nil) { return xaAirLUniqUpdIdx(bn, argc) }; return -1 }()
	if (!(fp == nil)) {
		return fp
	} else if (ui >= 0) {
		return []any{alCons(nth(ui, args), sh)}
	} else if (alEqual(bn, "error") || alEqual(bn, "__xa_contract_fail")) {
		return alSym("div")
	} else if (alTruthy(xaAirLApplyVecP(bn, args, env, st)) &&
		(!(alTruthy(xaSbHasP(alStr(alHead(args)), sh))))) {
		return "vec"
	} else {
		return nil
	}
}

// Value arms of a `cond` whose every clause has a body and whose last test is an unshadowed `t`, `else` or
// `otherwise` (a catch-all for codegen and the uniqueness checker alike, so no fallthrough yields nil), else nil.
func xaAirLUniqCondArms(cls any, sh any, env any, st any, acc any) any {
	if (!(pairp(cls) &&
		pairp(alHead(cls)) &&
		alTruthy(xaAirProperListP(alHead(cls))) &&
		pairp(alTail(alHead(cls))))) {
		return nil
	} else if pairp(alTail(cls)) {
		return xaAirLUniqCondArms(
			alTail(cls),
			sh,
			env,
			st,
			alCons(alCons(xaAirLUniqLast(alTail(alHead(cls))), sh), acc),
		)
	} else if alTruthy(xaAirLUniqCatchAllP(alHead(alHead(cls)), sh, env, st)) {
		return alCons(alCons(xaAirLUniqLast(alTail(alHead(cls))), sh), acc)
	} else {
		return nil
	}
}

// True for a `cond` test codegen (xa-air-l-is-cond-default-p) and the uniqueness checker both take as unconditional,
// with no walked `let` binder shadowing the keyword.
func xaAirLUniqCatchAllP(tst any, sh any, env any, st any) any {
	return alAnd(
		symbolp(tst),
		func() any {
			return alAnd(
				(!(tst == nil)),
				func() any {
					return alAnd(
						xaAirLIsCondDefaultP(tst, env, xaAirLStFnsigs(st)),
						func() any {
							return (!(alTruthy(xaSbHasP(alStr(tst), sh))))
						},
					)
				},
			)
		},
	)
}

// Value arms of `case` clauses that all have a body, the last one a `t`/`else` default, else nil.
func xaAirLUniqCaseArms(cls any, sh any, acc any) any {
	if (!(pairp(cls) &&
		pairp(alHead(cls)) &&
		alTruthy(xaAirProperListP(alHead(cls))) &&
		pairp(alTail(alHead(cls))))) {
		return nil
	} else if pairp(alTail(cls)) {
		return xaAirLUniqCaseArms(
			alTail(cls),
			sh,
			alCons(alCons(xaAirLUniqLast(alTail(alHead(cls))), sh), acc),
		)
	} else if alTruthy(xaAirLIsCaseDefaultP(alHead(alHead(cls)))) {
		return alCons(alCons(xaAirLUniqLast(alTail(alHead(cls))), sh), acc)
	} else {
		return nil
	}
}

// Body value of a walked `let`/`let*` as one arm whose shadow adds the binders, else nil for a malformed form.
func xaAirLUniqLetArm(args any, sh any, st any) any {
	if (pairp(args) && pairp(alTail(args)) && alTruthy(xaAirProperListP(alHead(args)))) {
		sh2 := xaAirLUniqLetShadow(alHead(args), sh, xaAirLStSetqnames(st))
		if alEq(sh2, alSym("bad")) {
			return nil
		} else {
			return []any{alCons(xaAirLUniqLast(alTail(args)), sh2)}
		}
	} else {
		return nil
	}
}

// Last body form of a walked `mv-let` as one arm whose shadow adds its binders as plain names (the uniqueness checker
// binds them shared), else nil for a malformed form or an empty body.
func xaAirLUniqMvletArm(args any, sh any) any {
	if (pairp(args) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		alTruthy(xaAirProperListP(alHead(args)))) {
		sh2 := xaAirLUniqPlainShadow(alHead(args), sh)
		if alEq(sh2, alSym("bad")) {
			return nil
		} else {
			return []any{alCons(xaAirLUniqLast(alTail(alTail(args))), sh2)}
		}
	} else {
		return nil
	}
}

// Shadow map extended with symbol binders that own nothing (""), or `'bad` for a non-symbol binder.
func xaAirLUniqPlainShadow(vars any, sh any) any {
	if (vars == nil) {
		return sh
	} else if ((!symbolp(alHead(vars))) || (alHead(vars) == nil)) {
		return alSym("bad")
	} else {
		return xaAirLUniqPlainShadow(alTail(vars), xaSbPut(alStr(alHead(vars)), "", sh))
	}
}

// Shadow map extended with a binding list in order: a binder whose initializer is a `(__xa_uniq "kind" ...)` cast (a
// `!T` binding the uniqueness checker verified) owns that kind; any other binder, or a name `__xa_setq` mutates, owns
// none (""); `'bad` for a malformed binding.
func xaAirLUniqLetShadow(bnds any, sh any, sq any) any {
	if (bnds == nil) {
		return sh
	} else {
		b0 := xaAirLLetBindName(alHead(bnds))
		if (b0 == nil) {
			return alSym("bad")
		} else {
			return xaAirLUniqLetShadow(
				alTail(bnds),
				xaSbPut(
					alHead(b0),
					func() any { if alTruthy(xaSbHasP(alHead(b0), sq)) { return "" }; return xaAirLUniqInitKind(nth(1, b0)) }(),
					sh,
				),
				sq,
			)
		}
	}
}

// Kind a `!T` binder's `(__xa_uniq "kind" init ...)` initializer casts to, else "" (a contract's non-copying rebind of
// a `cc-borrow` read owns nothing, see xa-cc-borrow-read-p).
func xaAirLUniqInitKind(rhs any) any {
	if (pairp(rhs) &&
		symbolp(alHead(rhs)) &&
		(!(alHead(rhs) == nil)) &&
		alEqual(alStr(alHead(rhs)), "__xa_uniq") &&
		pairp(alTail(rhs)) &&
		pairp(alTail(alTail(rhs))) &&
		stringp(nth(1, rhs)) &&
		(!(alTruthy(xaCcBorrowReadP(nth(2, rhs)))))) {
		return nth(1, rhs)
	} else {
		return ""
	}
}

// Last element of a non-empty proper list.
func xaAirLUniqLast(xs any) any {
	if pairp(alTail(xs)) {
		return xaAirLUniqLast(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Lower constant-index `__xa_raw_{f64,i64}_ref`: check tag/subtag via `h.is`, refine to the exact raw-struct kind
// after the subtag check, verify header size, load and box the raw field (with overflow-to-bignum for i64), or
// fall back to `rt_b_vec_ref`.
func xaAirLEmitRawCheckedRef(sub any, objV any, ci any, st any) any {
	reqb := alWrap((16 + alWrap((ci * 8))))
	off := alWrap((11 + alWrap((alWrap((ci - 1)) * 8))))
	kstr := func() any { if (sub == 120) { return "raw-f64-struct" }; return "raw-i64-struct" }()
	kr := xaAirLEmit1(
		"rsk",
		"b1",
		"h.is",
		[]any{[]any{alSym("imm-kind"), kstr}, []any{alSym("var"), objV}},
		st,
	)
	bl := xaAirLFreshBlk("rsl_", alTail(kr))
	bf := xaAirLFreshBlk("rsf_", alTail(bl))
	bs := xaAirLFreshBlk("rss_", alTail(bf))
	bj := xaAirLFreshBlk("rsj_", alTail(bs))
	st1 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(kr)},
				[]any{alSym("blk-ref"), alHead(bl), nil},
				[]any{alSym("blk-ref"), alHead(bs), nil},
			},
			nil,
			nil,
		),
		alTail(bj),
	)
	st2 := xaAirLOpenBlk(alHead(bl), nil, nil, st1)
	vrv := xaAirLEmit1(
		"rsr",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), objV}, []any{alSym("imm-fact"), []any{"kind", kstr}}},
		st2,
	)
	rv := alHead(vrv)
	hdrr := xaAirLEmit1(
		"rhdr",
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), rv}, []any{alSym("imm-i"), -5}},
		alTail(vrv),
	)
	szr := xaAirLEmit1(
		"rsz",
		"i64",
		"l.shr",
		[]any{[]any{alSym("var"), alHead(hdrr)}, []any{alSym("imm-i"), 8}},
		alTail(hdrr),
	)
	szok := xaAirLEmit1(
		"rlen",
		"b1",
		"l.uge",
		[]any{[]any{alSym("var"), alHead(szr)}, []any{alSym("imm-i"), reqb}},
		alTail(szr),
	)
	st3 := xaAirLCloseBlk(
		xaAirMkTerm(
			"br",
			[]any{
				[]any{alSym("var"), alHead(szok)},
				[]any{alSym("blk-ref"), alHead(bf), nil},
				[]any{alSym("blk-ref"), alHead(bs), nil},
			},
			nil,
			nil,
		),
		alTail(szok),
	)
	st4 := xaAirLOpenBlk(alHead(bf), nil, nil, st3)
	st5 := func() any {
		if (sub == 120) {
			fvr := xaAirLEmit1(
				"rfv",
				"f64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "f64"}, []any{alSym("var"), rv}, []any{alSym("imm-i"), off}},
				st4,
			)
			bpr := xaAirLEmit1(
				"fbp",
				"ptr",
				"l.alloc",
				[]any{[]any{alSym("imm-i"), 16}, []any{alSym("imm-i"), 4312}},
				alTail(fvr),
			)
			st4a := xaAirLEmit0(
				"l.store",
				[]any{
					[]any{alSym("imm-type"), "f64"},
					[]any{alSym("var"), alHead(bpr)},
					[]any{alSym("imm-i"), 8},
					[]any{alSym("var"), alHead(fvr)},
				},
				alTail(bpr),
			)
			bxr := xaAirLEmit1(
				"fbx",
				"val",
				"l.tag",
				[]any{[]any{alSym("var"), alHead(bpr)}, []any{alSym("imm-i"), 5}},
				st4a,
			)
			return xaAirLCloseBlk(
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(bxr)}}}},
					nil,
					nil,
				),
				alTail(bxr),
			)
		} else {
			rvr := xaAirLEmit1(
				"rrv",
				"i64",
				"l.load",
				[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), rv}, []any{alSym("imm-i"), off}},
				st4,
			)
			iv := alHead(rvr)
			shr := xaAirLFreshVal("rsh_", alTail(rvr))
			ovfr := xaAirLFreshVal("rov_", alTail(shr))
			st4a := xaAirLEmitInst(
				xaAirMkInst(
					[]any{[]any{alHead(shr), "i64"}, []any{alHead(ovfr), "b1"}},
					"l.mul.ovf",
					[]any{[]any{alSym("var"), iv}, []any{alSym("imm-i"), 8}},
					nil,
					nil,
					nil,
				),
				alTail(ovfr),
			)
			bo := xaAirLFreshBlk("rso_", st4a)
			bv := xaAirLFreshBlk("rsv_", alTail(bo))
			st4b := xaAirLCloseBlk(
				xaAirMkTerm(
					"br",
					[]any{
						[]any{alSym("var"), alHead(ovfr)},
						[]any{alSym("blk-ref"), alHead(bv), nil},
						[]any{alSym("blk-ref"), alHead(bo), nil},
					},
					nil,
					nil,
				),
				alTail(bv),
			)
			st4c := xaAirLOpenBlk(alHead(bo), nil, nil, st4b)
			fwr := xaAirLEmit1("rfx", "val", "l.fix.word", []any{[]any{alSym("var"), alHead(shr)}}, st4c)
			st4d := xaAirLCloseBlk(
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(fwr)}}}},
					nil,
					nil,
				),
				alTail(fwr),
			)
			st4e := xaAirLOpenBlk(alHead(bv), nil, []any{"cold"}, st4d)
			bvr := xaAirLEmit1(
				"rbg",
				"val",
				"call.rt",
				[]any{[]any{alSym("imm-sym"), "rt_i64_to_val"}, []any{alSym("var"), iv}},
				st4e,
			)
			return xaAirLCloseBlk(
				xaAirMkTerm(
					"jump",
					[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(bvr)}}}},
					nil,
					nil,
				),
				alTail(bvr),
			)
		}
	}()
	st6 := xaAirLOpenBlk(alHead(bs), nil, []any{"cold"}, st5)
	cir := xaAirLEmitInt(ci, st6)
	svr := xaAirLEmit1(
		"rsv",
		"val",
		"call.rt",
		[]any{
			[]any{alSym("imm-sym"), "rt_b_vec_ref"},
			[]any{alSym("var"), objV},
			[]any{alSym("var"), alHead(cir)},
		},
		alTail(cir),
	)
	st7 := xaAirLCloseBlk(
		xaAirMkTerm(
			"jump",
			[]any{[]any{alSym("blk-ref"), alHead(bj), []any{[]any{alSym("var"), alHead(svr)}}}},
			nil,
			nil,
		),
		alTail(svr),
	)
	resr := xaAirLFreshVal("rr_", st7)
	st8 := xaAirLOpenBlk(alHead(bj), []any{[]any{alHead(resr), "val", nil}}, nil, alTail(resr))
	return alCons(alHead(resr), st8)
}

// Return true when every byte of `s` from index `i` through `n - 1` is 7-bit ASCII (< 128).
func xaAirLSymcaseAsciiP(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if (alAt(s, i) >= 128) {
		return nil
	} else {
		return xaAirLSymcaseAsciiP(s, alWrap((i + 1)), n)
	}
}

// Sample one discriminating byte from a symbol name (`>= 0` fixed offset, `-1` last, `-2` mid, `<= -100` clamped).
func xaAirLSymcaseByteAt(s any, sel any) any {
	if (sel >= 0) {
		return alAt(s, sel)
	} else if (sel == -1) {
		return alAt(s, alWrap((alLen(s) - 1)))
	} else if (sel <= -100) {
		k := alWrap((-100 - sel))
		lst := alWrap((alLen(s) - 1))
		return alAt(s, func() any { if (k < lst) { return k }; return lst }())
	} else {
		return alAt(s, alShr(alLen(s), 1))
	}
}

// Pack symbol length and up to two sampled bytes into a compact hash pre-key.
func xaAirLSymcaseKey(s any, sel1 any, sel2 any) any {
	n := alLen(s)
	b1 := func() any { if (sel1 == nil) { return 0 }; return xaAirLSymcaseByteAt(s, sel1) }()
	b2 := func() any { if (sel2 == nil) { return 0 }; return xaAirLSymcaseByteAt(s, sel2) }()
	return alWrap((alWrap(alShl(n, 16)) + alWrap((alWrap(alShl(b1, 8)) + b2))))
}

// Combine symbol length and three sampled bytes via shifts and XOR when two bytes cannot disambiguate all keys.
func xaAirLSymcaseKey3(s any, sel1 any, sel2 any, sel3 any) any {
	n := alLen(s)
	b1 := xaAirLSymcaseByteAt(s, sel1)
	b2 := xaAirLSymcaseByteAt(s, sel2)
	b3 := xaAirLSymcaseByteAt(s, sel3)
	return (((alWrap(alShl(n, 18)) ^ alWrap(alShl(b1, 11))) ^ alWrap(alShl(b2, 5))) ^ b3)
}

// Build candidate byte-offset selectors `0..lim-1` plus `-1` (last byte) and `-2` (midpoint).
func xaAirLSymcaseCandsLoop(cur any, lim any, acc any) any {
	if (cur >= lim) {
		return reverse(alCons(-2, alCons(-1, acc)))
	} else {
		return xaAirLSymcaseCandsLoop(alWrap((cur + 1)), lim, alCons(cur, acc))
	}
}

// Build clamped byte-offset selectors `-100 - k` for offsets `k` in `cur..lim-1` to distinguish mixed-length names.
func xaAirLSymcaseClampCandsLoop(cur any, lim any, acc any) any {
	if (cur >= lim) {
		return reverse(acc)
	} else {
		return xaAirLSymcaseClampCandsLoop(alWrap((cur + 1)), lim, alCons(alWrap((-100 - cur)), acc))
	}
}

// Take at most `n` leading elements of `xs` to bound the 3-byte selector triple search.
func xaAirLSymcaseTake(xs any, n any, acc any) any {
	if ((xs == nil) || (n <= 0)) {
		return reverse(acc)
	} else {
		return xaAirLSymcaseTake(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Test whether a 0-, 1-, or 2-byte selector tuple assigns a unique pre-key to every symbol entry.
func xaAirLSymcasePairKeys(syms any, sel1 any, sel2 any, seen any, acc any) any {
	if (syms == nil) {
		return reverse(acc)
	} else {
		it := alHead(syms)
		k := xaAirLSymcaseKey(alHead(it), sel1, sel2)
		if alTruthy(xaSbHasP(k, seen)) {
			return nil
		} else {
			return xaAirLSymcasePairKeys(
				alTail(syms),
				sel1,
				sel2,
				xaSbPut(k, true, seen),
				alCons(alCons(k, it), acc),
			)
		}
	}
}

// Test whether a 3-byte selector triple assigns a unique pre-key to every symbol entry.
func xaAirLSymcasePairKeys3(syms any, sel1 any, sel2 any, sel3 any, seen any, acc any) any {
	if (syms == nil) {
		return reverse(acc)
	} else {
		it := alHead(syms)
		k := xaAirLSymcaseKey3(alHead(it), sel1, sel2, sel3)
		if alTruthy(xaSbHasP(k, seen)) {
			return nil
		} else {
			return xaAirLSymcasePairKeys3(
				alTail(syms),
				sel1,
				sel2,
				sel3,
				xaSbPut(k, true, seen),
				alCons(alCons(k, it), acc),
			)
		}
	}
}

// Search pairs of byte-offset selectors for a collision-free symbol pre-key.
func xaAirLSymcaseFindSels2(syms any, c1 any, rem2 any, allc any) any {
	if (c1 == nil) {
		return nil
	} else if (rem2 == nil) {
		nx := alTail(c1)
		if ((nx == nil) || (alTail(nx) == nil)) {
			return nil
		} else {
			return xaAirLSymcaseFindSels2(syms, nx, alTail(nx), allc)
		}
	} else {
		res := xaAirLSymcasePairKeys(syms, alHead(c1), alHead(rem2), nil, nil)
		if (!(res == nil)) {
			return []any{alHead(c1), alHead(rem2), res}
		} else {
			return xaAirLSymcaseFindSels2(syms, c1, alTail(rem2), allc)
		}
	}
}

// Try single byte-offset selectors first before falling back to 2-byte selector pairs.
func xaAirLSymcaseFindSels1(syms any, cands any, allc any) any {
	if (cands == nil) {
		return xaAirLSymcaseFindSels2(
			syms,
			allc,
			func() any { if pairp(allc) { return alTail(allc) }; return nil }(),
			allc,
		)
	} else {
		res := xaAirLSymcasePairKeys(syms, alHead(cands), nil, nil, nil)
		if (!(res == nil)) {
			return []any{alHead(cands), nil, res}
		} else {
			return xaAirLSymcaseFindSels1(syms, alTail(cands), allc)
		}
	}
}

// Search ordered selector triples from the candidate list for a collision-free 3-byte pre-key.
func xaAirLSymcaseFindSels3(syms any, c1 any, c2 any, c3 any) any {
	if (c1 == nil) {
		return nil
	} else if ((c2 == nil) || (alTail(c2) == nil)) {
		if (alTail(c1) == nil) {
			return nil
		} else {
			n2 := alTail(alTail(c1))
			return xaAirLSymcaseFindSels3(
				syms,
				alTail(c1),
				n2,
				func() any { if pairp(n2) { return alTail(n2) }; return nil }(),
			)
		}
	} else if (c3 == nil) {
		return xaAirLSymcaseFindSels3(syms, c1, alTail(c2), alTail(alTail(c2)))
	} else {
		r := xaAirLSymcasePairKeys3(syms, alHead(c1), alHead(c2), alHead(c3), nil, nil)
		if (!(r == nil)) {
			return []any{alHead(c1), alHead(c2), alHead(c3), r}
		} else {
			return xaAirLSymcaseFindSels3(syms, c1, c2, alTail(c3))
		}
	}
}

// Find the simplest collision-free byte-selector tuple (0, 1, 2, or 3 bytes) distinguishing all case symbols.
func xaAirLSymcaseFindSels(syms any, minlen any, maxlen any) any {
	res0 := xaAirLSymcasePairKeys(syms, nil, nil, nil, nil)
	if (!(res0 == nil)) {
		return []any{nil, nil, nil, res0}
	} else {
		lim := func() any { if (minlen < 16) { return minlen }; return 16 }()
		clim := func() any { if (maxlen < 16) { return maxlen }; return 16 }()
		cands := xaAppendFast(xaAirLSymcaseCandsLoop(0, lim, nil), xaAirLSymcaseClampCandsLoop(lim, clim, nil))
		r12 := xaAirLSymcaseFindSels1(syms, cands, cands)
		if (!(r12 == nil)) {
			return []any{alHead(r12), nth(1, r12), nil, nth(2, r12)}
		} else {
			r3 := xaAirLSymcasePairKeys3(syms, 0, -2, -1, nil, nil)
			if (!(r3 == nil)) {
				return []any{0, -2, -1, r3}
			} else {
				tc := xaAirLSymcaseTake(cands, 12, nil)
				return xaAirLSymcaseFindSels3(
					syms,
					tc,
					func() any { if pairp(tc) { return alTail(tc) }; return nil }(),
					func() any { if (pairp(tc) && pairp(alTail(tc))) { return alTail(alTail(tc)) }; return nil }(),
				)
			}
		}
	}
}

// Round a symbol count up to the next power of two (minimum `p`) for perfect-hash table sizing.
func xaAirLSymcaseNextPow2(n any, p any) any {
	if (p >= n) {
		return p
	} else {
		return xaAirLSymcaseNextPow2(n, alWrap((p * 2)))
	}
}

// Test whether `((key * mult) >> sh) & mask` maps every symbol pre-key to a distinct table slot.
func xaAirLSymcaseTrySlots(klist any, mask any, mult any, sh any, smap any) any {
	if (klist == nil) {
		return smap
	} else {
		it := alHead(klist)
		key := alHead(it)
		slot := (alShr(alWrap((key * mult)), sh) & mask)
		if alTruthy(xaSbHasP(slot, smap)) {
			return nil
		} else {
			return xaAirLSymcaseTrySlots(alTail(klist), mask, mult, sh, xaSbPut(slot, alTail(it), smap))
		}
	}
}

// Search candidate right-shift amounts for a collision-free multiplicative perfect hash.
func xaAirLSymcaseTryShifts(klist any, mask any, mult any, shifts any) any {
	if (shifts == nil) {
		return nil
	} else {
		sh := alHead(shifts)
		hit := xaAirLSymcaseTrySlots(klist, mask, mult, sh, nil)
		if (!(hit == nil)) {
			return alCons(sh, hit)
		} else {
			return xaAirLSymcaseTryShifts(klist, mask, mult, alTail(shifts))
		}
	}
}

// Search candidate hash multipliers for a collision-free slot mapping.
func xaAirLSymcaseTryMults(klist any, mask any, mults any, shifts any) any {
	if (mults == nil) {
		return nil
	} else {
		mult := alHead(mults)
		hit := xaAirLSymcaseTryShifts(klist, mask, mult, shifts)
		if (!(hit == nil)) {
			return alCons(mult, hit)
		} else {
			return xaAirLSymcaseTryMults(klist, mask, alTail(mults), shifts)
		}
	}
}

// Search candidate power-of-two table sizes (up to 256) for a minimal collision-free perfect hash.
func xaAirLSymcaseTryMs(klist any, ms any, mults any, shifts any) any {
	if (ms == nil) {
		return nil
	} else {
		m := alHead(ms)
		hit := xaAirLSymcaseTryMults(klist, alWrap((m - 1)), mults, shifts)
		if (!(hit == nil)) {
			return []any{m, alHead(hit), alHead(alTail(hit)), alTail(alTail(hit))}
		} else {
			return xaAirLSymcaseTryMs(klist, alTail(ms), mults, shifts)
		}
	}
}

// Solve an O(1) multiplicative perfect hash `(sel1 sel2 msz mult sh smap sel3)` for a symbol `case`, or nil.
func xaAirLSymcaseSolve(syms any, cnt any, minlen any, maxlen any) any {
	sels := xaAirLSymcaseFindSels(syms, minlen, maxlen)
	if (sels == nil) {
		return nil
	} else {
		sel1 := alHead(sels)
		sel2 := nth(1, sels)
		sel3 := nth(2, sels)
		klist := nth(3, sels)
		m0 := xaAirLSymcaseNextPow2(cnt, 4)
		m1 := func() any { if (alWrap((m0 * 2)) < 256) { return alWrap((m0 * 2)) }; return 256 }()
		m2 := func() any { if (alWrap((m0 * 4)) < 256) { return alWrap((m0 * 4)) }; return 256 }()
		ms := func() any {
			if (m0 > 256) {
				return nil
			} else if (m0 == 256) {
				return []any{256}
			} else if (m1 == m2) {
				return []any{m0, m1}
			} else {
				return []any{m0, m1, m2}
			}
		}()
		s1 := []any{16, 8, 0, 12, 4, 20, 24, 28, 22, 18, 14, 10, 6, 2, 26, 30, 32, 34, 36}
		h1 := xaAirLSymcaseTryMs(klist, ms, []any{1}, []any{0, 8, 16, 1, 2, 4, 12, 20})
		sol := func() any {
			if (!(h1 == nil)) {
				return h1
			} else {
				return xaAirLSymcaseTryMs(
					klist,
					ms,
					[]any{
						1103515245,
						1664525,
						2147483629,
						1597334677,
						2050157723,
						1839767929,
						134775813,
						2000000033,
						1013904223,
						48271,
					},
					s1,
				)
			}
		}()
		if (sol == nil) {
			return nil
		} else {
			return []any{sel1, sel2, alHead(sol), nth(1, sol), nth(2, sol), nth(3, sol), sel3}
		}
	}
}

// Bucket canonical symbol names by first byte and length. Reject skewed tables rather than growing a linear search.
func xaAirLSymcasePrefixSlots(syms any, mask any, slots any) any {
	if (syms == nil) {
		return slots
	} else {
		it := alHead(syms)
		s := alHead(it)
		k := (alWrap((alAt(s, 0) + alWrap(alShl(alLen(s), 2)))) & mask)
		bucket := xaSbGetVal(k, slots)
		if (pairp(bucket) && pairp(alTail(bucket)) && pairp(alTail(alTail(bucket)))) {
			return nil
		} else {
			return xaAirLSymcasePrefixSlots(alTail(syms), mask, xaSbPut(k, alCons(alTail(it), bucket), slots))
		}
	}
}

// Prefer a cheap bounded prefix dispatch on medium-sized, well-distributed cases; keep the PHF for skewed names.
func xaAirLSymcasePrefix(syms any, cnt any) any {
	if ((cnt >= 12) && (cnt <= 64)) {
		n := xaAirLSymcaseNextPow2(alWrap((cnt * 2)), 32)
		slots := xaAirLSymcasePrefixSlots(syms, alWrap((n - 1)), map[any]any{})
		if (slots == nil) {
			return nil
		} else {
			return []any{alSym("prefix"), n, slots}
		}
	} else {
		return nil
	}
}

// Classify and deduplicate one `case` clause's keys (nil, t, PHF/non-PHF symbol, fixnum, other), keeping first match.
func xaAirLCaseScanKeys(keys any, armIdx any, pst any, keptP any) any {
	if (keys == nil) {
		return alCons(keptP, pst)
	} else {
		k := alHead(keys)
		rem := alTail(keys)
		seenSym := nth(0, pst)
		seenFx := nth(1, pst)
		seenNil := nth(2, pst)
		tArm := nth(3, pst)
		pi := nth(4, pst)
		nonphf := nth(5, pst)
		fi := nth(6, pst)
		allRev := nth(7, pst)
		if (k == nil) {
			if alTruthy(seenNil) {
				return xaAirLCaseScanKeys(rem, armIdx, pst, keptP)
			} else {
				return xaAirLCaseScanKeys(
					rem,
					armIdx,
					[]any{seenSym, seenFx, true, tArm, pi, nonphf, fi, alCons([]any{nil, nil, armIdx}, allRev)},
					true,
				)
			}
		} else if (alEq(k, true) || (symbolp(k) && alEqual(stringDowncase(alStr(k)), "t"))) {
			if (!(tArm == nil)) {
				return xaAirLCaseScanKeys(rem, armIdx, pst, keptP)
			} else {
				return xaAirLCaseScanKeys(
					rem,
					armIdx,
					[]any{
						seenSym,
						seenFx,
						seenNil,
						armIdx,
						pi,
						nonphf,
						fi,
						alCons([]any{true, true, armIdx}, allRev),
					},
					true,
				)
			}
		} else if symbolp(k) {
			orig := alStr(k)
			low := stringDowncase(orig)
			if alTruthy(xaSbHasP(low, seenSym)) {
				return xaAirLCaseScanKeys(rem, armIdx, pst, keptP)
			} else {
				nsym := xaSbPut(low, true, seenSym)
				slen := alLen(low)
				if ((slen >= 1) && (slen < 256) && alTruthy(xaAirLSymcaseAsciiP(low, 0, slen))) {
					pc := nth(1, pi)
					nmin := func() any {
						if (pc == 0) {
							return slen
						} else if (slen < nth(2, pi)) {
							return slen
						} else {
							return nth(2, pi)
						}
					}()
					nmax := func() any {
						if (pc == 0) {
							return slen
						} else if (slen > nth(3, pi)) {
							return slen
						} else {
							return nth(3, pi)
						}
					}()
					npi := []any{alCons([]any{low, orig, armIdx}, nth(0, pi)), alWrap((pc + 1)), nmin, nmax}
					return xaAirLCaseScanKeys(
						rem,
						armIdx,
						[]any{
							nsym,
							seenFx,
							seenNil,
							tArm,
							npi,
							nonphf,
							fi,
							alCons([]any{alSym("phf-sym"), orig, armIdx}, allRev),
						},
						true,
					)
				} else {
					return xaAirLCaseScanKeys(
						rem,
						armIdx,
						[]any{
							nsym,
							seenFx,
							seenNil,
							tArm,
							pi,
							alCons([]any{orig, armIdx}, nonphf),
							fi,
							alCons([]any{alSym("nonphf-sym"), orig, armIdx}, allRev),
						},
						true,
					)
				}
			}
		} else if (numberp(k) && (!f64p(k)) && alTruthy(xaAirLFixnumFits(k))) {
			if alTruthy(xaSbHasP(k, seenFx)) {
				return xaAirLCaseScanKeys(rem, armIdx, pst, keptP)
			} else {
				nfx := xaSbPut(k, true, seenFx)
				fc := nth(1, fi)
				nmin := func() any {
					if (fc == 0) {
						return k
					} else if (k < nth(2, fi)) {
						return k
					} else {
						return nth(2, fi)
					}
				}()
				nmax := func() any {
					if (fc == 0) {
						return k
					} else if (k > nth(3, fi)) {
						return k
					} else {
						return nth(3, fi)
					}
				}()
				nfi := []any{alCons(alCons(k, armIdx), nth(0, fi)), alWrap((fc + 1)), nmin, nmax}
				return xaAirLCaseScanKeys(
					rem,
					armIdx,
					[]any{
						seenSym,
						nfx,
						seenNil,
						tArm,
						pi,
						nonphf,
						nfi,
						alCons([]any{alSym("fix"), k, armIdx}, allRev),
					},
					true,
				)
			}
		} else {
			return xaAirLCaseScanKeys(
				rem,
				armIdx,
				[]any{
					seenSym,
					seenFx,
					seenNil,
					tArm,
					pi,
					nonphf,
					fi,
					alCons([]any{alSym("other"), k, armIdx}, allRev),
				},
				true,
			)
		}
	}
}

// Scan `case` clauses up to the first default clause; return `(pst arms def-body)` or nil on malformed syntax.
func xaAirLCaseScanClauses(cls any, pst any, armsRev any, nextArm any) any {
	if (cls == nil) {
		return []any{pst, reverse(armsRev), nil}
	} else {
		cl := alHead(cls)
		rem := alTail(cls)
		if (!(pairp(cl) && alTruthy(xaAirProperListP(cl)))) {
			return nil
		} else {
			hd := alHead(cl)
			body := alTail(cl)
			if alTruthy(xaAirLIsCaseDefaultP(hd)) {
				return []any{pst, reverse(armsRev), body}
			} else if (pairp(hd) && (!alTruthy(xaAirProperListP(hd)))) {
				return nil
			} else {
				keys := func() any {
					if (hd == nil) {
						return nil
					} else if pairp(hd) {
						return hd
					} else {
						return []any{hd}
					}
				}()
				if (keys == nil) {
					return xaAirLCaseScanClauses(rem, pst, armsRev, nextArm)
				} else {
					kr := xaAirLCaseScanKeys(keys, nextArm, pst, nil)
					if alTruthy(alHead(kr)) {
						return xaAirLCaseScanClauses(
							rem,
							alTail(kr),
							alCons(alCons(nextArm, body), armsRev),
							alWrap((nextArm + 1)),
						)
					} else {
						return xaAirLCaseScanClauses(rem, alTail(kr), armsRev, nextArm)
					}
				}
			}
		}
	}
}

// Keep only keys that can still match in the fallback chain after tag-partitioned symbol PHF and/or fixnum dispatch.
func xaAirLCaseFilterRem(items any, useSym any, useFx any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		kd := nth(0, it)
		rem := alTail(items)
		if (alEq(kd, alSym("phf-sym")) || alEq(kd, alSym("nonphf-sym"))) {
			if alTruthy(useSym) {
				return xaAirLCaseFilterRem(rem, useSym, useFx, acc)
			} else {
				return xaAirLCaseFilterRem(
					rem,
					useSym,
					useFx,
					alCons([]any{alSym("sym"), nth(1, it), nth(2, it)}, acc),
				)
			}
		} else if alEq(kd, true) {
			if alTruthy(useSym) {
				return xaAirLCaseFilterRem(rem, useSym, useFx, acc)
			} else {
				return xaAirLCaseFilterRem(rem, useSym, useFx, alCons(it, acc))
			}
		} else if alEq(kd, alSym("fix")) {
			if alTruthy(useFx) {
				return xaAirLCaseFilterRem(rem, useSym, useFx, acc)
			} else {
				return xaAirLCaseFilterRem(rem, useSym, useFx, alCons(it, acc))
			}
		} else {
			return xaAirLCaseFilterRem(rem, useSym, useFx, alCons(it, acc))
		}
	}
}

// Plan fast-path `case` lowering (symbol PHF and/or fixnum switch/BST plus remaining chain), or nil to use the linear chain.
func xaAirLCasePlan(cls any) any {
	initPst := []any{
		map[any]any{},
		map[any]any{},
		nil,
		nil,
		[]any{nil, 0, 0, 0},
		nil,
		[]any{nil, 0, 0, 0},
		nil,
	}
	sc := xaAirLCaseScanClauses(cls, initPst, nil, 0)
	if (sc == nil) {
		return nil
	} else {
		pst := nth(0, sc)
		arms := nth(1, sc)
		defBody := nth(2, sc)
		tArm := nth(3, pst)
		pi := nth(4, pst)
		phfSyms := reverse(nth(0, pi))
		phfCnt := nth(1, pi)
		phfMin := nth(2, pi)
		phfMax := nth(3, pi)
		nonphf := reverse(nth(5, pst))
		fi := nth(6, pst)
		fxItems := reverse(nth(0, fi))
		fxCnt := nth(1, fi)
		fxMin := nth(2, fi)
		fxMax := nth(3, fi)
		allItems := reverse(nth(7, pst))
		prefix := xaAirLSymcasePrefix(phfSyms, phfCnt)
		sol := func() any {
			if alTruthy(prefix) {
				return prefix
			} else if ((phfCnt >= 4) && (phfCnt <= 256)) {
				return xaAirLSymcaseSolve(phfSyms, phfCnt, phfMin, phfMax)
			} else {
				return nil
			}
		}()
		useSym := (!(sol == nil))
		useFx := (fxCnt >= 4)
		if ((!alTruthy(useSym)) && (!alTruthy(useFx))) {
			return nil
		} else {
			symSpec := func() any { if alTruthy(useSym) { return []any{sol, phfMin, phfMax, tArm, nonphf} }; return nil }()
			fxSpec := func() any { if alTruthy(useFx) { return []any{fxItems, fxCnt, fxMin, fxMax} }; return nil }()
			remItems := xaAirLCaseFilterRem(allItems, useSym, useFx, nil)
			return []any{arms, defBody, symSpec, fxSpec, remItems}
		}
	}
}

// Allocate one shared arm block per reachable `case` clause and return `(arm-blk-map arm-blks st)`.
func xaAirLCaseAllocArms(arms any, abMap any, abAcc any, st any) any {
	if (arms == nil) {
		return []any{abMap, reverse(abAcc), st}
	} else {
		a := alHead(arms)
		br := xaAirLFreshBlk("csa_", st)
		ab := alHead(br)
		return xaAirLCaseAllocArms(
			alTail(arms),
			xaSbPut(alHead(a), ab, abMap),
			alCons(alCons(ab, alTail(a)), abAcc),
			alTail(br),
		)
	}
}

// Emit AIR-L instructions loading and zero-extending one discriminating byte from symbol name `nm` (length `ln`).
func xaAirLSymcaseEmitByte(nm any, ln any, lm1Opt any, sel any, st any) any {
	if (sel >= 0) {
		rb := xaAirLEmit1(
			"csb",
			"i8",
			"l.load",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nm},
				[]any{alSym("imm-i"), alWrap((14 + sel))},
			},
			st,
		)
		return xaAirLEmit1(
			"csbz",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(rb)}},
			alTail(rb),
		)
	} else if (sel == -1) {
		ri := func() any { if (lm1Opt == nil) { return xaAirLEmit1("csi", "i64", "l.sub", []any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 1}}, st) }; return alCons(lm1Opt, st) }()
		rb := xaAirLEmit1(
			"csb",
			"i8",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nm},
				[]any{alSym("var"), alHead(ri)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 14},
			},
			alTail(ri),
		)
		return xaAirLEmit1(
			"csbz",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(rb)}},
			alTail(rb),
		)
	} else if (sel <= -100) {
		k := alWrap((-100 - sel))
		rl := func() any { if (lm1Opt == nil) { return xaAirLEmit1("csl", "i64", "l.sub", []any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 1}}, st) }; return alCons(lm1Opt, st) }()
		rc := xaAirLEmit1(
			"csc",
			"b1",
			"l.ult",
			[]any{[]any{alSym("var"), alHead(rl)}, []any{alSym("imm-i"), k}},
			alTail(rl),
		)
		ri := xaAirLEmit1(
			"csi",
			"i64",
			"l.select",
			[]any{
				[]any{alSym("var"), alHead(rc)},
				[]any{alSym("var"), alHead(rl)},
				[]any{alSym("imm-i"), k},
			},
			alTail(rc),
		)
		rb := xaAirLEmit1(
			"csb",
			"i8",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nm},
				[]any{alSym("var"), alHead(ri)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 14},
			},
			alTail(ri),
		)
		return xaAirLEmit1(
			"csbz",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(rb)}},
			alTail(rb),
		)
	} else {
		ri := xaAirLEmit1("csi", "i64", "l.shr", []any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 1}}, st)
		rb := xaAirLEmit1(
			"csb",
			"i8",
			"l.loadx",
			[]any{
				[]any{alSym("imm-type"), "i8"},
				[]any{alSym("var"), nm},
				[]any{alSym("var"), alHead(ri)},
				[]any{alSym("imm-i"), 1},
				[]any{alSym("imm-i"), 14},
			},
			alTail(ri),
		)
		return xaAirLEmit1(
			"csbz",
			"i64",
			"l.zext",
			[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), alHead(rb)}},
			alTail(rb),
		)
	}
}

// Emit AIR-L instructions computing the packed length+bytes hash pre-key matching `xa-air-l-symcase-key`/`key3`.
func xaAirLSymcaseEmitKey(nm any, ln any, lm1Opt any, sel1 any, sel2 any, sel3 any, st any) any {
	if (!(sel3 == nil)) {
		k0 := xaAirLEmit1(
			"csk",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 18}},
			st,
		)
		b1 := xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel1, alTail(k0))
		s1 := xaAirLEmit1(
			"css",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(b1)}, []any{alSym("imm-i"), 11}},
			alTail(b1),
		)
		k1 := xaAirLEmit1(
			"csk",
			"i64",
			"l.xor",
			[]any{[]any{alSym("var"), alHead(k0)}, []any{alSym("var"), alHead(s1)}},
			alTail(s1),
		)
		b2 := xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel2, alTail(k1))
		s2 := xaAirLEmit1(
			"css",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), alHead(b2)}, []any{alSym("imm-i"), 5}},
			alTail(b2),
		)
		k2 := xaAirLEmit1(
			"csk",
			"i64",
			"l.xor",
			[]any{[]any{alSym("var"), alHead(k1)}, []any{alSym("var"), alHead(s2)}},
			alTail(s2),
		)
		b3 := xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel3, alTail(k2))
		return xaAirLEmit1(
			"csk",
			"i64",
			"l.xor",
			[]any{[]any{alSym("var"), alHead(k2)}, []any{alSym("var"), alHead(b3)}},
			alTail(b3),
		)
	} else {
		k0 := xaAirLEmit1(
			"csk",
			"i64",
			"l.shl",
			[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 16}},
			st,
		)
		k1 := func() any {
			if (sel1 == nil) {
				return k0
			} else {
				b1 := xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel1, alTail(k0))
				s1 := xaAirLEmit1(
					"css",
					"i64",
					"l.shl",
					[]any{[]any{alSym("var"), alHead(b1)}, []any{alSym("imm-i"), 8}},
					alTail(b1),
				)
				return xaAirLEmit1(
					"csk",
					"i64",
					"l.or",
					[]any{[]any{alSym("var"), alHead(k0)}, []any{alSym("var"), alHead(s1)}},
					alTail(s1),
				)
			}
		}()
		if (sel2 == nil) {
			return k1
		} else {
			b2 := xaAirLSymcaseEmitByte(nm, ln, lm1Opt, sel2, alTail(k1))
			return xaAirLEmit1(
				"csk",
				"i64",
				"l.or",
				[]any{[]any{alSym("var"), alHead(k1)}, []any{alSym("var"), alHead(b2)}},
				alTail(b2),
			)
		}
	}
}

// Build dense `sw-arm` entries for all `0..lim-1` PHF slots, allocating a verification block for each occupied slot.
func xaAirLSymcaseBuildSlots(idx any, lim any, smap any, abMap any, missB any, margs any, swAcc any, sbAcc any, st any) any {
	if (idx >= lim) {
		return []any{reverse(swAcc), reverse(sbAcc), st}
	} else {
		hit := xaSbGetVal(idx, smap)
		if (hit == nil) {
			return xaAirLSymcaseBuildSlots(
				alWrap((idx + 1)),
				lim,
				smap,
				abMap,
				missB,
				margs,
				alCons([]any{alSym("sw-arm"), idx, []any{alSym("blk-ref"), missB, margs}}, swAcc),
				sbAcc,
				st,
			)
		} else {
			br := xaAirLFreshBlk("css_", st)
			sb := alHead(br)
			ab := xaSbGetVal(nth(2, hit), abMap)
			return xaAirLSymcaseBuildSlots(
				alWrap((idx + 1)),
				lim,
				smap,
				abMap,
				missB,
				margs,
				alCons([]any{alSym("sw-arm"), idx, []any{alSym("blk-ref"), sb, margs}}, swAcc),
				alCons([]any{sb, nth(1, hit), ab}, sbAcc),
				alTail(br),
			)
		}
	}
}

// Emit exact `h.eq` symbol verification blocks for every occupied PHF slot.
func xaAirLSymcaseEmitSlotBlks(sblks any, subj any, missB any, st any) any {
	if (sblks == nil) {
		return st
	} else {
		it := alHead(sblks)
		sb := nth(0, it)
		orig := nth(1, it)
		ab := nth(2, it)
		st1 := xaAirLOpenBlkMut(sb, nil, nil, st)
		sr := xaAirLEmitSym(orig, st1)
		er := xaAirLEmit1(
			"cse",
			"b1",
			"h.eq",
			[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(sr)}},
			alTail(sr),
		)
		st2 := xaAirLCloseBlk(xaAirLBrTerm(alHead(er), ab, missB, alTail(er)), alTail(er))
		return xaAirLSymcaseEmitSlotBlks(alTail(sblks), subj, missB, st2)
	}
}

// Emit the linear `h.eq` tail chain for excluded non-PHF symbol keys (empty, >= 256 bytes, or non-ASCII).
func xaAirLSymcaseEmitNonphf(items any, subj any, abMap any, defB any, st any) any {
	it := alHead(items)
	rem := alTail(items)
	ab := xaSbGetVal(nth(1, it), abMap)
	sr := xaAirLEmitSym(nth(0, it), st)
	er := xaAirLEmit1(
		"csne",
		"b1",
		"h.eq",
		[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(sr)}},
		alTail(sr),
	)
	if (rem == nil) {
		return xaAirLCloseBlk(xaAirLBrTerm(alHead(er), ab, defB, alTail(er)), alTail(er))
	} else {
		br := xaAirLFreshBlk("csnt_", alTail(er))
		nb := alHead(br)
		__th_1 := br
		__th_2 := alTail(__th_1)
		__th_3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(er), ab, nb, alTail(br)), __th_2)
		__th_4 := xaAirLOpenBlkMut(nb, nil, nil, __th_3)
		return xaAirLSymcaseEmitNonphf(rem, subj, abMap, defB, __th_4)
	}
}

// Build a dense switch with one exact-match chain per nonempty bucket; misses keep the non-PHF fallback.
func xaAirLSymcasePrefixArms(idx any, n any, slots any, missB any, margs any, arms any, checks any, st any) any {
	if (idx >= n) {
		return []any{reverse(arms), checks, st}
	} else {
		bucket := xaSbGetVal(idx, slots)
		b := func() any { if (bucket == nil) { return alCons(missB, st) }; return xaAirLFreshBlk("csp_", st) }()
		return xaAirLSymcasePrefixArms(
			alWrap((idx + 1)),
			n,
			slots,
			missB,
			margs,
			alCons([]any{alSym("sw-arm"), idx, []any{alSym("blk-ref"), alHead(b), margs}}, arms),
			func() any { if (bucket == nil) { return checks }; return alCons(alCons(alHead(b), bucket), checks) }(),
			alTail(b),
		)
	}
}

// Compare the interned symbol, not just the hash, so an unlisted name can never select a case body.
func xaAirLSymcasePrefixChecks(checks any, subj any, abMap any, missB any, st any) any {
	if (checks == nil) {
		return st
	} else {
		entry := alHead(checks)
		__th_1 := st
		__th_2 := xaAirLOpenBlkMut(alHead(entry), nil, nil, __th_1)
		__th_3 := xaAirLSymcaseEmitNonphf(reverse(alTail(entry)), subj, abMap, missB, __th_2)
		return xaAirLSymcasePrefixChecks(alTail(checks), subj, abMap, missB, __th_3)
	}
}

// Dispatch on a canonical name's first byte and length. Even an empty name has a NUL byte at offset zero.
func xaAirLSymcaseEmitPrefix(nm any, ln any, subj any, sol any, abMap any, missB any, st any) any {
	n := nth(1, sol)
	br := xaAirLSymcaseEmitByte(nm, ln, nil, 0, st)
	lr := xaAirLEmit1(
		"cspl",
		"i64",
		"l.shl",
		[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), 2}},
		alTail(br),
	)
	kr := xaAirLEmit1(
		"cspk",
		"i64",
		"l.add",
		[]any{[]any{alSym("var"), alHead(br)}, []any{alSym("var"), alHead(lr)}},
		alTail(lr),
	)
	sr := xaAirLEmit1(
		"csps",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(kr)}, []any{alSym("imm-i"), alWrap((n - 1))}},
		alTail(kr),
	)
	margs := xaAirLMutBlkArgs(alTail(sr))
	ar := xaAirLSymcasePrefixArms(0, n, nth(2, sol), missB, margs, nil, nil, alTail(sr))
	sw := xaAirMkTerm(
		"switch",
		alCons([]any{alSym("var"), alHead(sr)}, xaAppendFast(nth(0, ar), []any{[]any{alSym("blk-ref"), missB, margs}})),
		nil,
		nil,
	)
	st1 := xaAirLCloseBlk(sw, nth(2, ar))
	return xaAirLSymcasePrefixChecks(nth(1, ar), subj, abMap, missB, st1)
}

// Emit the O(1) symbol dispatch subgraph and check its candidate names by identity.
func xaAirLSymcaseEmit(symB any, subj any, symSpec any, abMap any, defB any, st any) any {
	sol := nth(0, symSpec)
	tArm := nth(3, symSpec)
	nonphf := nth(4, symSpec)
	mr := func() any { if (nonphf == nil) { return alCons(defB, st) }; return xaAirLFreshBlk("csnp_", st) }()
	missB := alHead(mr)
	st0 := xaAirLOpenBlkMut(symB, nil, nil, alTail(mr))
	st1 := func() any {
		if (tArm == nil) {
			return st0
		} else {
			tab := xaSbGetVal(tArm, abMap)
			tv := xaAirLEmitT(st0)
			te := xaAirLEmit1(
				"cst",
				"b1",
				"h.eq",
				[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(tv)}},
				alTail(tv),
			)
			bp := xaAirLFreshBlk("csph_", alTail(te))
			__th_1 := bp
			__th_2 := alTail(__th_1)
			__th_3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(te), tab, alHead(bp), alTail(bp)), __th_2)
			return xaAirLOpenBlkMut(alHead(bp), nil, nil, __th_3)
		}
	}()
	subjr := xaAirLEmit1(
		"cssr",
		"val",
		"h.refine",
		[]any{[]any{alSym("var"), subj}, []any{alSym("imm-fact"), []any{"kind", "symbol"}}},
		st1,
	)
	nmr := xaAirLEmit1(
		"csnm",
		"val",
		"l.load",
		[]any{
			[]any{alSym("imm-type"), "val"},
			[]any{alSym("var"), alHead(subjr)},
			[]any{alSym("imm-i"), 5},
		},
		alTail(subjr),
	)
	nm := alHead(nmr)
	lnr := xaAirLEmit1(
		"csln",
		"i64",
		"l.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("var"), nm}, []any{alSym("imm-i"), 6}},
		alTail(nmr),
	)
	ln := alHead(lnr)
	st2 := func() any { if alEq(alHead(sol), alSym("prefix")) { return xaAirLSymcaseEmitPrefix(nm, ln, subj, sol, abMap, missB, alTail(lnr)) }; return xaAirLSymcaseEmitPhf(nm, ln, subj, symSpec, abMap, missB, alTail(lnr)) }()
	if (nonphf == nil) {
		return st2
	} else {
		return xaAirLSymcaseEmitNonphf(nonphf, subj, abMap, defB, xaAirLOpenBlkMut(missB, nil, nil, st2))
	}
}

// Emit the multiplicative PHF when the bounded prefix buckets are unsuitable.
func xaAirLSymcaseEmitPhf(nm any, ln any, subj any, symSpec any, abMap any, missB any, st any) any {
	sol := nth(0, symSpec)
	minlen := nth(1, symSpec)
	maxlen := nth(2, symSpec)
	sel1 := nth(0, sol)
	sel2 := nth(1, sol)
	msz := nth(2, sol)
	mult := nth(3, sol)
	sh := nth(4, sol)
	smap := nth(5, sol)
	sel3 := nth(6, sol)
	lres := func() any {
		if (minlen == maxlen) {
			r := xaAirLEmit1(
				"cslk",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), minlen}},
				st,
			)
			return []any{nil, alHead(r), alTail(r)}
		} else {
			dr := xaAirLEmit1(
				"csld",
				"i64",
				"l.sub",
				[]any{[]any{alSym("var"), ln}, []any{alSym("imm-i"), minlen}},
				st,
			)
			r := xaAirLEmit1(
				"cslk",
				"b1",
				"l.ule",
				[]any{[]any{alSym("var"), alHead(dr)}, []any{alSym("imm-i"), alWrap((maxlen - minlen))}},
				alTail(dr),
			)
			return []any{func() any { if (minlen == 1) { return alHead(dr) }; return nil }(), alHead(r), alTail(r)}
		}
	}()
	lm1Opt := nth(0, lres)
	lokV := nth(1, lres)
	bh := xaAirLFreshBlk("csh_", nth(2, lres))
	st2 := func() any {
		__th_1 := bh
		__th_2 := alTail(__th_1)
		__th_3 := xaAirLCloseBlk(xaAirLBrTerm(lokV, alHead(bh), missB, alTail(bh)), __th_2)
		return xaAirLOpenBlkMut(alHead(bh), nil, nil, __th_3)
	}()
	sr := func() any {
		if ((sel1 == nil) && (sel2 == nil) && (sel3 == nil) && (mult == 1) && (sh == 16)) {
			return alCons(ln, st2)
		} else {
			kr := xaAirLSymcaseEmitKey(nm, ln, lm1Opt, sel1, sel2, sel3, st2)
			pr := func() any {
				if (mult == 1) {
					return kr
				} else {
					return xaAirLEmit1(
						"csm",
						"i64",
						"l.mul",
						[]any{[]any{alSym("var"), alHead(kr)}, []any{alSym("imm-i"), mult}},
						alTail(kr),
					)
				}
			}()
			if (sh == 0) {
				return pr
			} else {
				return xaAirLEmit1(
					"csh",
					"i64",
					"l.shr",
					[]any{[]any{alSym("var"), alHead(pr)}, []any{alSym("imm-i"), sh}},
					alTail(pr),
				)
			}
		}
	}()
	slr := xaAirLEmit1(
		"cssl",
		"i64",
		"l.and",
		[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), alWrap((msz - 1))}},
		alTail(sr),
	)
	margs := xaAirLMutBlkArgs(alTail(slr))
	slb := xaAirLSymcaseBuildSlots(0, msz, smap, abMap, missB, margs, nil, nil, alTail(slr))
	swArms := nth(0, slb)
	sblks := nth(1, slb)
	swTerm := xaAirMkTerm(
		"switch",
		alCons([]any{alSym("var"), alHead(slr)}, xaAppendFast(swArms, []any{[]any{alSym("blk-ref"), missB, margs}})),
		nil,
		nil,
	)
	st3 := xaAirLCloseBlk(swTerm, nth(2, slb))
	return xaAirLSymcaseEmitSlotBlks(sblks, subj, missB, st3)
}

// Wrap each `(key . arm-idx)` pair into a singleton sorted run for bottom-up tail-recursive merge sort.
func xaAirLCaseFxRuns(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaAirLCaseFxRuns(alTail(xs), alCons([]any{alHead(xs)}, acc))
	}
}

// Merge two sorted lists of `(key . arm-idx)` pairs by ascending fixnum key.
func xaAirLCaseFxMerge(a any, b any, acc any) any {
	if (a == nil) {
		return xaRevPrepend(acc, b)
	} else if (b == nil) {
		return xaRevPrepend(acc, a)
	} else if (alHead(alHead(a)) < alHead(alHead(b))) {
		return xaAirLCaseFxMerge(alTail(a), b, alCons(alHead(a), acc))
	} else {
		return xaAirLCaseFxMerge(a, alTail(b), alCons(alHead(b), acc))
	}
}

// Perform one pairwise merge pass over a list of sorted fixnum-key runs.
func xaAirLCaseFxMergePass(runs any, acc any) any {
	if (runs == nil) {
		return reverse(acc)
	} else if (alTail(runs) == nil) {
		return reverse(alCons(alHead(runs), acc))
	} else {
		return xaAirLCaseFxMergePass(
			alTail(alTail(runs)),
			alCons(xaAirLCaseFxMerge(alHead(runs), alHead(alTail(runs)), nil), acc),
		)
	}
}

// Sort `(key . arm-idx)` runs to a single ascending list using bottom-up merge sort.
func xaAirLCaseFxSortLoop(runs any) any {
	if (runs == nil) {
		return nil
	} else if (alTail(runs) == nil) {
		return alHead(runs)
	} else {
		return xaAirLCaseFxSortLoop(xaAirLCaseFxMergePass(runs, nil))
	}
}

// Build `sw-arm` operands mapping each fixnum `(key . arm-idx)` entry to its shared arm block.
func xaAirLCaseFxMkArms(items any, abMap any, margs any, acc any) any {
	if (items == nil) {
		return reverse(acc)
	} else {
		it := alHead(items)
		ab := xaSbGetVal(alTail(it), abMap)
		return xaAirLCaseFxMkArms(
			alTail(items),
			abMap,
			margs,
			alCons([]any{alSym("sw-arm"), alHead(it), []any{alSym("blk-ref"), ab, margs}}, acc),
		)
	}
}

// Emit a balanced binary search tree of `l.lt`/`l.eq` compares over sorted vector `arr` using an explicit worklist.
func xaAirLCaseFxEmitBst(work any, arr any, kv any, abMap any, defB any, st any) any {
	if (work == nil) {
		return st
	} else {
		item := alHead(work)
		rem := alTail(work)
		blk := nth(0, item)
		lo := nth(1, item)
		hi := nth(2, item)
		openP := nth(3, item)
		n := alWrap((hi - lo))
		st0 := func() any { if alTruthy(openP) { return st }; return xaAirLOpenBlkMut(blk, nil, nil, st) }()
		if (n == 1) {
			e0 := alVecRef(arr, lo)
			ab0 := xaSbGetVal(alTail(e0), abMap)
			cr := xaAirLEmit1(
				"csbe",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), kv}, []any{alSym("imm-i"), alHead(e0)}},
				st0,
			)
			st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(cr), ab0, defB, alTail(cr)), alTail(cr))
			return xaAirLCaseFxEmitBst(rem, arr, kv, abMap, defB, st1)
		} else if (n == 2) {
			e0 := alVecRef(arr, lo)
			ab0 := xaSbGetVal(alTail(e0), abMap)
			br1 := xaAirLFreshBlk("csb_", st0)
			cr := xaAirLEmit1(
				"csbe",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), kv}, []any{alSym("imm-i"), alHead(e0)}},
				alTail(br1),
			)
			st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(cr), ab0, alHead(br1), alTail(cr)), alTail(cr))
			return xaAirLCaseFxEmitBst(
				alCons([]any{alHead(br1), alWrap((lo + 1)), hi, nil}, rem),
				arr,
				kv,
				abMap,
				defB,
				st1,
			)
		} else {
			mid := alWrap((lo + alShr(n, 1)))
			piv := alHead(alVecRef(arr, mid))
			brl := xaAirLFreshBlk("csbl_", st0)
			brr := xaAirLFreshBlk("csbr_", alTail(brl))
			cr := xaAirLEmit1(
				"csbl",
				"b1",
				"l.lt",
				[]any{[]any{alSym("var"), kv}, []any{alSym("imm-i"), piv}},
				alTail(brr),
			)
			st1 := xaAirLCloseBlk(xaAirLBrTerm(alHead(cr), alHead(brl), alHead(brr), alTail(cr)), alTail(cr))
			return xaAirLCaseFxEmitBst(
				alCons([]any{alHead(brl), lo, mid, nil}, alCons([]any{alHead(brr), mid, hi, nil}, rem)),
				arr,
				kv,
				abMap,
				defB,
				st1,
			)
		}
	}
}

// Emit fixnum `case` dispatch inside `int-b`: unbox `k`, then emit a dense/small `switch` or O(log n) balanced BST.
func xaAirLCaseFxEmit(intB any, subj any, bitsOpt any, fxSpec any, abMap any, defB any, st any) any {
	fxItems := nth(0, fxSpec)
	fxCnt := nth(1, fxSpec)
	fxMin := nth(2, fxSpec)
	fxMax := nth(3, fxSpec)
	span := ((fxMax - fxMin) + 1)
	denseP := ((span > 0) && (span <= 256) && (span <= (alWrap((2 * fxCnt)) + 8)))
	st0 := xaAirLOpenBlkMut(intB, nil, nil, st)
	wr := func() any { if (bitsOpt == nil) { return xaAirLEmit1("sww", "i64", "l.val.bits", []any{[]any{alSym("var"), subj}}, st0) }; return alCons(bitsOpt, st0) }()
	kr := xaAirLEmit1(
		"swk",
		"i64",
		"l.sar",
		[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 3}},
		alTail(wr),
	)
	if (alTruthy(denseP) || (fxCnt < 8)) {
		margs := xaAirLMutBlkArgs(alTail(kr))
		swArms := xaAirLCaseFxMkArms(fxItems, abMap, margs, nil)
		swTerm := xaAirMkTerm(
			"switch",
			alCons([]any{alSym("var"), alHead(kr)}, xaAppendFast(swArms, []any{[]any{alSym("blk-ref"), defB, margs}})),
			nil,
			nil,
		)
		return xaAirLCloseBlk(swTerm, alTail(kr))
	} else {
		sorted := xaAirLCaseFxSortLoop(xaAirLCaseFxRuns(fxItems, nil))
		arr := xaAirListToVec(sorted)
		return xaAirLCaseFxEmitBst(
			[]any{[]any{intB, 0, fxCnt, true}},
			arr,
			alHead(kr),
			abMap,
			defB,
			alTail(kr),
		)
	}
}

// Emit one condition check (`h.null?`, `h.eq`, or `h.equal`) for a fallback-chain `case` key item.
func xaAirLCaseEmitRemTest(it any, subj any, st any) any {
	kd := nth(0, it)
	k := nth(1, it)
	if alEq(kd, nil) {
		return xaAirLEmit1("c", "b1", "h.null?", []any{[]any{alSym("var"), subj}}, st)
	} else if alEq(kd, true) {
		r0 := xaAirLEmitT(st)
		return xaAirLEmit1(
			"c",
			"b1",
			"h.eq",
			[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
			alTail(r0),
		)
	} else if alEq(kd, alSym("sym")) {
		r0 := xaAirLEmitSym(k, st)
		return xaAirLEmit1(
			"c",
			"b1",
			"h.eq",
			[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
			alTail(r0),
		)
	} else if alEq(kd, alSym("fix")) {
		r0 := xaAirLEmitInt(k, st)
		return xaAirLEmit1(
			"c",
			"b1",
			"h.eq",
			[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
			alTail(r0),
		)
	} else {
		r0 := xaAirLQuoteEval(k, st)
		return xaAirLEmit1(
			"c",
			"b1",
			"h.equal",
			[]any{[]any{alSym("var"), subj}, []any{alSym("var"), alHead(r0)}},
			alTail(r0),
		)
	}
}

// Emit the remaining linear chain over keys not handled by symbol PHF or fixnum dispatch, falling through to `def-b`.
func xaAirLCaseEmitRemChain(items any, subj any, abMap any, defB any, st any) any {
	it := alHead(items)
	rem := alTail(items)
	ab := xaSbGetVal(nth(2, it), abMap)
	cr := xaAirLCaseEmitRemTest(it, subj, st)
	if (rem == nil) {
		return xaAirLCloseBlk(xaAirLBrTerm(alHead(cr), ab, defB, alTail(cr)), alTail(cr))
	} else {
		br := xaAirLFreshBlk("csr_", alTail(cr))
		nb := alHead(br)
		__th_1 := br
		__th_2 := alTail(__th_1)
		__th_3 := xaAirLCloseBlk(xaAirLBrTerm(alHead(cr), ab, nb, alTail(br)), __th_2)
		__th_4 := xaAirLOpenBlkMut(nb, nil, nil, __th_3)
		return xaAirLCaseEmitRemChain(rem, subj, abMap, defB, __th_4)
	}
}

// Lower each fast-path `case` arm block sequentially, finishing with the default block once all arms are emitted.
func xaAirLStepSwArm(armBlks any, defB any, defBody any, env any, inTail any, wantMv any, jblk any, jcnt any, kstk any, st any) any {
	if (armBlks == nil) {
		st1 := xaAirLOpenBlkMut(defB, nil, nil, st)
		if (defBody == nil) {
			nr := xaAirLEmitNil(st1)
			return xaAirLReturn(
				[]any{alSym("ok"), alHead(nr)},
				inTail,
				wantMv,
				alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
				alTail(nr),
			)
		} else {
			return xaAirLEvalSeq(
				defBody,
				env,
				inTail,
				wantMv,
				alCons([]any{alSym("cond-def-end"), inTail, wantMv, jblk, jcnt}, kstk),
				st1,
			)
		}
	} else {
		arm := alHead(armBlks)
		ab := alHead(arm)
		body := alTail(arm)
		rem := alTail(armBlks)
		st1 := xaAirLOpenBlkMut(ab, nil, nil, st)
		if (body == nil) {
			nr := xaAirLEmitNil(st1)
			return xaAirLReturn(
				[]any{alSym("ok"), alHead(nr)},
				inTail,
				wantMv,
				alCons([]any{alSym("switch-after-arm"), rem, defB, defBody, env, inTail, wantMv, jblk, jcnt}, kstk),
				alTail(nr),
			)
		} else {
			return xaAirLEvalSeq(
				body,
				env,
				inTail,
				wantMv,
				alCons([]any{alSym("switch-after-arm"), rem, defB, defBody, env, inTail, wantMv, jblk, jcnt}, kstk),
				st1,
			)
		}
	}
}

// Lower a planned fast-path `case`: partition by scrutinee tag into symbol PHF, fixnum switch/BST, and remaining chain.
// The symbol branch tests `h.is (kind symbol)`, so a constant scrutinee such as an inlined `nil` folds it away instead
// of leaving the symbol name loads in a dead block that the AIR verifier rejects.
func xaAirLEmitCasePlan(subj any, plan any, env any, inTail any, wantMv any, kstk any, st any) any {
	arms := nth(0, plan)
	defBody := nth(1, plan)
	symSpec := nth(2, plan)
	fxSpec := nth(3, plan)
	remItems := nth(4, plan)
	hasSym := (!(symSpec == nil))
	hasFx := (!(fxSpec == nil))
	hasRem := (!(remItems == nil))
	ar := xaAirLCaseAllocArms(arms, map[any]any{}, nil, st)
	abMap := nth(0, ar)
	armBlks := nth(1, ar)
	brd := xaAirLFreshBlk("csd_", nth(2, ar))
	defB := alHead(brd)
	brj := xaAirLFreshBlk("csj_", alTail(brd))
	jblk := alHead(brj)
	brn := func() any { if alTruthy(hasRem) { return xaAirLFreshBlk("csn_", alTail(brj)) }; return alCons(defB, alTail(brj)) }()
	nextB := alHead(brn)
	brs := func() any { if alTruthy(hasSym) { return xaAirLFreshBlk("cssy_", alTail(brn)) }; return alCons(nil, alTail(brn)) }()
	symB := alHead(brs)
	bri := func() any { if alTruthy(hasFx) { return xaAirLFreshBlk("csi_", alTail(brs)) }; return alCons(nil, alTail(brs)) }()
	intB := alHead(bri)
	st1 := alTail(bri)
	st2 := func() any {
		if (alTruthy(hasSym) && alTruthy(hasFx)) {
			brc := xaAirLFreshBlk("csci_", st1)
			chkB := alHead(brc)
			wr := xaAirLEmit1("csw", "i64", "l.val.bits", []any{[]any{alSym("var"), subj}}, alTail(brc))
			tgr := xaAirLEmit1(
				"cstg",
				"i64",
				"l.and",
				[]any{[]any{alSym("var"), alHead(wr)}, []any{alSym("imm-i"), 7}},
				alTail(wr),
			)
			iss := xaAirLEmit1(
				"cssm",
				"b1",
				"h.is",
				[]any{[]any{alSym("imm-kind"), "symbol"}, []any{alSym("var"), subj}},
				alTail(tgr),
			)
			sa := xaAirLCloseBlk(xaAirLBrTerm(alHead(iss), symB, chkB, alTail(iss)), alTail(iss))
			sb := xaAirLSymcaseEmit(symB, subj, symSpec, abMap, defB, sa)
			sc := xaAirLOpenBlkMut(chkB, nil, nil, sb)
			isf := xaAirLEmit1(
				"csfx",
				"b1",
				"l.eq",
				[]any{[]any{alSym("var"), alHead(tgr)}, []any{alSym("imm-i"), 0}},
				sc,
			)
			sd := xaAirLCloseBlk(xaAirLBrTerm(alHead(isf), intB, nextB, alTail(isf)), alTail(isf))
			return xaAirLCaseFxEmit(intB, subj, alHead(wr), fxSpec, abMap, defB, sd)
		} else if alTruthy(hasSym) {
			iss := xaAirLEmit1(
				"cssm",
				"b1",
				"h.is",
				[]any{[]any{alSym("imm-kind"), "symbol"}, []any{alSym("var"), subj}},
				st1,
			)
			sa := xaAirLCloseBlk(xaAirLBrTerm(alHead(iss), symB, nextB, alTail(iss)), alTail(iss))
			return xaAirLSymcaseEmit(symB, subj, symSpec, abMap, defB, sa)
		} else {
			isf := xaAirLEmit1(
				"csfx",
				"b1",
				"h.is",
				[]any{[]any{alSym("imm-kind"), "fix"}, []any{alSym("var"), subj}},
				st1,
			)
			sa := xaAirLCloseBlk(xaAirLBrTerm(alHead(isf), intB, nextB, alTail(isf)), alTail(isf))
			return xaAirLCaseFxEmit(intB, subj, nil, fxSpec, abMap, defB, sa)
		}
	}()
	st3 := func() any { if alTruthy(hasRem) { return xaAirLCaseEmitRemChain(remItems, subj, abMap, defB, xaAirLOpenBlkMut(nextB, nil, nil, st2)) }; return st2 }()
	return xaAirLStepSwArm(armBlks, defB, defBody, env, inTail, wantMv, jblk, 0, kstk, st3)
}

// Test TC `sandbox` == 2, the Tier-1 mode in which AOT code runs for a host closure handed to `xa-jit-sandbox`;
// no sandbox holds `ffi`, so foreign code must not run there. Returns `(b1-var . st)`.
func xaAirLEmitSb2Test(st any) any {
	sr := xaAirLEmit1(
		"sbm",
		"i64",
		"l.tc.load",
		[]any{[]any{alSym("imm-type"), "i64"}, []any{alSym("imm-sym"), "sandbox"}},
		st,
	)
	return xaAirLEmit1(
		"sbc",
		"b1",
		"l.eq",
		[]any{[]any{alSym("var"), alHead(sr)}, []any{alSym("imm-i"), 2}},
		alTail(sr),
	)
}

// Emit the Tier-1 gate ahead of an `extern-c` call or an `ffi-callback` address: under a Tier-1 sandbox a cold block
// traps "Capability violation" (trap kind `cap`). The normal path is one TC load, a compare and a not-taken branch;
// returns the state positioned in the passing block.
func xaAirLEmitFfiSbGate(st any) any {
	cr := xaAirLEmitSb2Test(st)
	bt := xaAirLFreshBlk("sbt_", alTail(cr))
	bo := xaAirLFreshBlk("sbo_", alTail(bt))
	__th_1 := alTail(bo)
	__th_2 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(cr), alHead(bt), alHead(bo)), __th_1)
	__th_3 := xaAirLOpenBlk(alHead(bt), nil, []any{"cold"}, __th_2)
	__th_4 := xaAirLCloseBlk(xaAirMkTerm("trap", []any{[]any{alSym("imm-sym"), "cap"}}, nil, nil), __th_3)
	return xaAirLOpenBlk(alHead(bo), nil, nil, __th_4)
}

// Under a Tier-1 sandbox, branch to block `b-tier1` (an inline FFI op's cold `call.rt` path, whose runtime entry gate
// raises "Capability violation"); returns the state positioned in a fresh fall-through block.
func xaAirLEmitSb2Br(bTier1 any, st any) any {
	cr := xaAirLEmitSb2Test(st)
	bo := xaAirLFreshBlk("sbo_", alTail(cr))
	__th_1 := alTail(bo)
	__th_2 := xaAirLCloseBlk(xaAirLEmitBrPlain(alHead(cr), bTier1, alHead(bo)), __th_1)
	return xaAirLOpenBlk(alHead(bo), nil, nil, __th_2)
}

