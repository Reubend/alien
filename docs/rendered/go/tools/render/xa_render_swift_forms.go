// [Alien pure view (go) | 89 fns, 0 structs | 0 effectful]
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
func alListHeadOr(xs any, d any) any {
	if xs == nil {
		return d
	}
	switch v := xs.(type) {
	case AlPair:
		return v.Head
	case []any:
		if len(v) == 0 {
			return d
		}
		return v[0]
	default:
		panic("list-head-or: expected list")
	}
}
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
func alRecv() any { return nil }
func alRecvTimeout(ms int64) any { _ = ms; return nil }
func alValues(xs ...any) []any { return xs }

// Emit a rendered Swift expression as a `return` statement in return mode or a bare statement in void mode (eliding bare `nil`).
// local
func xarSwEmitRetStr(s string, mode string, lvl int64) string {
	pad := xarSwIndent(lvl)
	s2 := xarIndentCont(s, pad)
	if (alEqual(mode, "void") && alEqual(s, "nil")) {
		return ""
	} else if alEqual(mode, "void") {
		return alCat(pad, s2, "\n")
	} else {
		return alCat(pad, "return ", s2, "\n")
	}
}

// Ensure a Swift `case:` / `default:` arm body contains at least one executable statement (emitting `break` if empty).
// local
func xarSwNonemptyCaseBody(bstr string, lvl int64) string {
	if (alLen(bstr) == 0) {
		return alCat(xarSwIndent(lvl), "break\n")
	} else {
		return bstr
	}
}

// Emit a fallback statement for empty return-mode blocks (`return nil` or `fatalError`), or empty in void mode.
// local
func xarSwEmitPass(mode string, lvl int64) string {
	if alEqual(mode, "void") {
		return ""
	} else if alEqual(mode, "ret-typed") {
		return alCat(xarSwIndent(lvl), "fatalError(\"non-exhaustive\")\n")
	} else {
		return alCat(xarSwIndent(lvl), "return nil\n")
	}
}

// Format a single Swift local `let` or mutable `var` binding line, using `_ =` for wildcards and optional `: Type`.
// local
func xarSwEmitLetLine(nm string, rstr string, tyS any, isMut bool, isU bool, pad string) string {
	r2 := xarIndentCont(rstr, pad)
	kw := func() any { if alTruthy(isMut) { return "var " }; return "let " }()
	ucmt := func() any { if alTruthy(isU) { return " // !unique" }; return "" }()
	if alEqual(nm, "_") {
		return alCat(pad, "_ = ", r2, ucmt, "\n")
	} else if (!(tyS == nil)) {
		return alCat(pad, kw, nm, ": ", tyS, " = ", r2, ucmt, "\n")
	} else {
		return alCat(pad, kw, nm, " = ", r2, ucmt, "\n")
	}
}

// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Swift names.
// local
func xarSwLetPrepLoop(bnds any, body any, outerEnv any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return reverse(acc), env, stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarSwRenderExpr(rhs, outerEnv, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		nm, env2 := xarSwEnvAllocWild(sym, env)
		tyS := func() any { if alTruthy(hasTy) { return xarSwRenderType(ty, xarEnvKw(env), outerEnv, stbl) }; return nil }()
		isMut := xarSkSymMutP(sym, body, "__sw_muts", stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		stbl2 := xarT15SkBindVarTy(stbl, sym, hasTy, ty, rhs)
		return xarSwLetPrepLoop(
			alTail(bnds),
			body,
			outerEnv,
			env2,
			stbl2,
			alCons([]any{nm, rstr, tyS, isMut, isU}, acc),
		)
	}
}

// Emit prepared Swift `let`/`var` declarations at the requested indentation level.
// local
func xarSwEmitLetBnds(pbnds any, lvl int64, acc any) string {
	if (pbnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		b := alHead(pbnds)
		line := xarSwEmitLetLine(alAt(b, 0), alAt(b, 1), alAt(b, 2), alAt(b, 3), alAt(b, 4), xarSwIndent(lvl))
		return xarSwEmitLetBnds(alTail(pbnds), lvl, alCons(line, acc))
	}
}

// Emit sequential `let*` bindings in Swift, extending scope after each binding.
// local
func xarSwLetstarEmitLoop(bnds any, body any, lvl int64, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return env, stbl, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarSwRenderExpr(rhs, env, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		tyS := func() any { if alTruthy(hasTy) { return xarSwRenderType(ty, xarEnvKw(env), env, stbl) }; return nil }()
		isMut := xarSkSymMutP(sym, alCons(alTail(bnds), body), "__sw_muts", stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		stbl2 := xarT15SkBindVarTy(stbl, sym, hasTy, ty, rhs)
		nm, env2 := xarSwEnvAllocWild(sym, env)
		line := xarSwEmitLetLine(nm, rstr, tyS, isMut, isU, xarSwIndent(lvl))
		return xarSwLetstarEmitLoop(alTail(bnds), body, lvl, env2, stbl2, alCons(line, acc))
	}
}

// Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
// local
func xarSwMvletAnyMutP(vars any, body any, stbl any) bool {
	if (vars == nil) {
		return nil
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		if alTruthy(xarSkSymMutP(sym, body, "__sw_muts", stbl)) {
			return true
		} else {
			return xarSwMvletAnyMutP(alTail(vars), body, stbl)
		}
	}
}

// Allocate Swift local variable names for `mv-let`/`bind` tuple destructuring.
// local
func xarSwMvletBindLoop(vars any, env any, acc any) (any, any) {
	if (vars == nil) {
		return reverse(acc), env
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		nm, env2 := xarSwEnvAllocWild(sym, env)
		return xarSwMvletBindLoop(alTail(vars), env2, alCons(nm, acc))
	}
}

// Emit a Swift tuple destructuring `let (a, b) = ...` (or `var` when mutated) for `mv-let`/`bind`.
// local
func xarSwEmitMvlet(vars any, prod any, body any, lvl int64, env any, stbl any) (any, any) {
	pad := xarSwIndent(lvl)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return env, xarSwEmitRetStr(xarSwRenderExpr(prod, env, stbl), "void", lvl)
	} else {
		nms, env2 := xarSwMvletBindLoop(vars, env, nil)
		rhs := xarIndentCont(xarSwRenderExpr(prod, env, stbl), pad)
		kw := func() any { if alTruthy(xarSwMvletAnyMutP(vars, body, stbl)) { return "var " }; return "let " }()
		lhs := func() any { if (alTail(nms) == nil) { return alHead(nms) }; return alCat("(", stringJoin(nms, ", "), ")") }()
		return env2, alCat(pad, kw, lhs, " = ", rhs, "\n")
	}
}

// Tail-recursively render arbitrarily deep nested Swift `if`/`cond` statements in O(1) stack and O(N) time.
// local
func xarSwIfcondLoop(work any, mode string, env any, stbl any, acc any) string {
	if (work == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarSwIfcondLoop(rem, mode, env, stbl, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("stmts")) {
			return xarSwIfcondLoop(
				rem,
				mode,
				env,
				stbl,
				alCons(xarSwRenderStmts(alAt(fr, 1), mode, alAt(fr, 2), env, stbl, nil), acc),
			)
		} else if alEq(tag, alSym("stmt")) {
			e := alAt(fr, 1)
			lvl := alAt(fr, 2)
			ip := xarIfParts(e)
			if (!(ip == nil)) {
				return xarSwIfcondLoop(
					alCons([]any{alSym("if-chain"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl, true}, rem),
					mode,
					env,
					stbl,
					acc,
				)
			} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
				return xarSwIfcondLoop(
					alCons([]any{alSym("cond-chain"), alTail(e), lvl, true}, rem),
					mode,
					env,
					stbl,
					acc,
				)
			} else {
				return xarSwIfcondLoop(
					rem,
					mode,
					env,
					stbl,
					alCons(xarSwRenderStmts([]any{e}, mode, lvl, env, stbl, nil), acc),
				)
			}
		} else if alEq(tag, alSym("if-chain")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			isFirst := alAt(fr, 5)
			pad := xarSwIndent(lvl)
			cstr := xarIndentCont(xarSwRenderCond(tst, env, stbl), pad)
			hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if " }; return "} else if " }(), cstr, " {\n")
			eip := xarIfParts(els)
			after := func() any {
				if (!(eip == nil)) {
					return alCons([]any{alSym("if-chain"), alAt(eip, 0), alAt(eip, 1), alAt(eip, 2), lvl, nil}, rem)
				} else if ((els == nil) && alEqual(mode, "void")) {
					return alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)
				} else {
					return alCons([]any{alSym("raw"), alCat(pad, "} else {\n")}, alCons([]any{alSym("stmt"), els, alWrap((lvl + 1))}, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)))
				}
			}()
			return xarSwIfcondLoop(
				alCons([]any{alSym("stmt"), thn, alWrap((lvl + 1))}, after),
				mode,
				env,
				stbl,
				alCons(hdr, acc),
			)
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			isFirst := alAt(fr, 3)
			if (!pairp(clauses)) {
				tail := func() any {
					if (!(alEqual(mode, "void"))) {
						pad := xarSwIndent(lvl)
						if alTruthy(isFirst) {
							return xarSwEmitPass(mode, lvl)
						} else {
							return alCat(pad, "} else {\n", xarSwEmitPass(mode, alWrap((lvl + 1))), pad, "}\n")
						}
					} else if alTruthy(isFirst) {
						return ""
					} else {
						return alCat(xarSwIndent(lvl), "}\n")
					}
				}()
				return xarSwIfcondLoop(
					rem,
					mode,
					env,
					stbl,
					func() any { if (alLen(tail) == 0) { return acc }; return alCons(tail, acc) }(),
				)
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarSwIfcondLoop(
						alCons([]any{alSym("cond-chain"), crem, lvl, isFirst}, rem),
						mode,
						env,
						stbl,
						acc,
					)
				} else {
					tst := alHead(cl)
					body := func() any { if (alTail(cl) == nil) { return []any{tst} }; return alTail(cl) }()
					isElse := ((alEq(tst, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
						(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true)))
					pad := xarSwIndent(lvl)
					if alTruthy(isElse) {
						if alTruthy(isFirst) {
							return xarSwIfcondLoop(xarIfcondPushBody(body, lvl, rem), mode, env, stbl, acc)
						} else {
							return xarSwIfcondLoop(
								xarIfcondPushBody(body, alWrap((lvl + 1)), alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)),
								mode,
								env,
								stbl,
								alCons(alCat(pad, "} else {\n"), acc),
							)
						}
					} else {
						cstr := xarIndentCont(xarSwRenderCond(tst, env, stbl), pad)
						hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if " }; return "} else if " }(), cstr, " {\n")
						return xarSwIfcondLoop(
							xarIfcondPushBody(
								body,
								alWrap((lvl + 1)),
								alCons([]any{alSym("cond-chain"), crem, lvl, nil}, rem),
							),
							mode,
							env,
							stbl,
							alCons(hdr, acc),
						)
					}
				}
			}
		}
	}
}

// Render nested `(if ...)` trees as flat Swift `if` / `else if` / `else` chains.
// local
func xarSwRenderIfChain(tst any, thn any, els any, mode string, lvl int64, env any, stbl any, isFirst bool, acc any) string {
	return xarSwIfcondLoop(
		[]any{[]any{alSym("if-chain"), tst, thn, els, lvl, isFirst}},
		mode,
		env,
		stbl,
		acc,
	)
}

// Render `(cond ...)` clauses as Swift `if` / `else if` / `else` statements.
// local
func xarSwRenderCondChain(clauses any, mode string, lvl int64, env any, stbl any, isFirst bool, acc any) string {
	return xarSwIfcondLoop([]any{[]any{alSym("cond-chain"), clauses, lvl, isFirst}}, mode, env, stbl, acc)
}

// Render a list of `(case ...)` datum keys as comma-separated Swift `case` literals.
// local
func xarSwCaseKeysList(ks any, acc any) string {
	if (!pairp(ks)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarSwCaseKeysList(alTail(ks), alCons(xarSwRenderQuote(alHead(ks)), acc))
	}
}

// Emit Swift `switch` `case`/`default` arms for `(case ...)`, filling a `default:` arm for exhaustiveness.
// local
func xarSwRenderCaseClauses(clauses any, mode string, lvl int64, env any, stbl any, hasDef bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarSwIndent(lvl)
		acc2 := func() any { if alTruthy(hasDef) { return acc }; return alCons(alCat(pad, "default:\n", func() any { if alEqual(mode, "void") { return alCat(xarSwIndent(alWrap((lvl + 1))), "break\n") }; return xarSwEmitPass(mode, alWrap((lvl + 1))) }()), acc) }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarSwRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarSwIndent(lvl)
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarSwRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc)
			} else if (alTruthy(isElse) && alTruthy(hasDef)) {
				return xarSwRenderCaseClauses(nil, mode, lvl, env, stbl, hasDef, acc)
			} else {
				lbl := func() any { if alTruthy(isElse) { return alCat(pad, "default:\n") }; return alCat(pad, "case ", xarSwCaseKeysList(keys, nil), ":\n") }()
				bstr := xarSwNonemptyCaseBody(
					xarSwRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, nil),
					alWrap((lvl + 1)),
				)
				return xarSwRenderCaseClauses(
					func() any { if alTruthy(isElse) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					alOr(hasDef, func() any { return isElse }),
					alCons(bstr, alCons(lbl, acc)),
				)
			}
		}
	}
}

// Render `(case key ...)` as a native Swift `switch key { ... }` statement.
// local
func xarSwRenderCaseStmt(key any, clauses any, mode string, lvl int64, env any, stbl any) string {
	pad := xarSwIndent(lvl)
	kstr := xarIndentCont(xarSwRenderExpr(key, env, stbl), pad)
	return alCat(pad, "switch ", kstr, " {\n", xarSwRenderCaseClauses(clauses, mode, lvl, env, stbl, nil, nil), pad, "}\n")
}

// Check whether a single pattern is valid inside a Swift `switch` `case` (`allow-or` permits top-level `or` only).
// local
func xarSwSwitchPatP(pat any, env any, stbl any, allowOr bool) bool {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return true
	} else if symbolp(pat) {
		return true
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return true
	} else if (alTruthy(allowOr) &&
		symbolp(alHead(pat)) &&
		alEq(alHead(pat), alSym("or")) &&
		alTruthy(xarProperListP(alTail(pat)))) {
		return xarAllP(
			alTail(pat),
			func(p any) any {
				return xarSwSwitchPatP(p, env, stbl, nil)
			},
		)
	} else if (symbolp(alHead(pat)) &&
		alTruthy(xarProperListP(alTail(pat))) &&
		(!(xarSwPrescanLookup("__sw_adts", alStr(alHead(pat)), env, stbl) == nil))) {
		return xarAllP(
			alTail(pat),
			func(p any) any {
				return xarSwSwitchPatP(p, env, stbl, nil)
			},
		)
	} else {
		return nil
	}
}

// Check whether every clause in a `(match ...)` is compatible with native Swift `switch` syntax.
// local
func xarSwSwitchClausesP(clauses any, env any, stbl any) bool {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarSwSwitchClausesP(alTail(clauses), env, stbl)
		} else {
			pat, _, _, _ := xarSplitMatchClause(cl)
			if alTruthy(xarSwSwitchPatP(pat, env, stbl, true)) {
				return xarSwSwitchClausesP(alTail(clauses), env, stbl)
			} else {
				panic("non-exhaustive")
			}
		}
	}
}

// Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
// local
func xarSwCollectPatAdt(pat any, env any, stbl any, ownerKey any, seen any) any {
	if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		return xarSwCollectPatAdtList(alTail(pat), env, stbl, ownerKey, seen)
	} else {
		vraw := func() any {
			if symbolp(pat) {
				return alStr(pat)
			} else if (pairp(pat) &&
				symbolp(alHead(pat)) &&
				alTruthy(xarProperListP(alTail(pat))) &&
				alTruthy(xarAllP(
					alTail(pat),
					func(a any) any {
						return (symbolp(a) &&
							(!(alEqual(alStr(a), "nil"))) &&
							(!(alEqual(alStr(a), "t"))) &&
							(xarSwPrescanLookup("__sw_adts", alStr(a), env, stbl) == nil))
					},
				))) {
				return alStr(alHead(pat))
			} else {
				return nil
			}
		}()
		vinfo := func() any { if (vraw == nil) { return nil }; return xarSwPrescanLookup("__sw_adts", vraw, env, stbl) }()
		if (vinfo == nil) {
			return alValues(ownerKey, seen)
		} else {
			ok2 := func() any { if (ownerKey == nil) { return alAt(vinfo, 4) }; return ownerKey }()
			if (!(alEqual(ok2, alAt(vinfo, 4)))) {
				return alValues(ownerKey, seen)
			} else {
				_, mem := xarResolveModSym(vraw, nil, env, stbl)
				bare := func() any { if (mem == nil) { return vraw }; return mem }()
				return alValues(ok2, alPut(seen, stringDowncase(bare), true))
			}
		}
	}
}

// Fold `xar-sw-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
// local
func xarSwCollectPatAdtList(pats any, env any, stbl any, ownerKey any, seen any) (any, any) {
	if (!pairp(pats)) {
		return ownerKey, seen
	} else {
		ok2, seen2 := xarSwCollectPatAdt(alHead(pats), env, stbl, ownerKey, seen)
		return xarSwCollectPatAdtList(alTail(pats), env, stbl, ok2, seen2)
	}
}

// Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
// local
func xarSwCollectAdtCovered(clauses any, env any, stbl any, ownerKey any, seen any) (any, any) {
	if (!pairp(clauses)) {
		return ownerKey, seen
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarSwCollectAdtCovered(alTail(clauses), env, stbl, ownerKey, seen)
		} else {
			pat, hasG, _, _ := xarSplitMatchClause(cl)
			if alTruthy(hasG) {
				return xarSwCollectAdtCovered(alTail(clauses), env, stbl, ownerKey, seen)
			} else {
				ok2, seen2 := xarSwCollectPatAdt(pat, env, stbl, ownerKey, seen)
				return xarSwCollectAdtCovered(alTail(clauses), env, stbl, ok2, seen2)
			}
		}
	}
}

// Check whether all variants of the matched ADT are unconditionally covered (so no `default:` is needed).
// local
func xarSwAdtExhaustiveP(clauses any, env any, stbl any) bool {
	okey, seen := xarSwCollectAdtCovered(clauses, env, stbl, nil, map[any]any{})
	if ((okey == nil) || (stbl == nil)) {
		return nil
	} else {
		vraws := alGet(stbl, alCat("__adt_vraws_", okey))
		return (pairp(vraws) &&
			alTruthy(xarAllP(
				vraws,
				func(vr any) any {
					return alHas(seen, stringDowncase(alStr(vr)))
				},
			)))
	}
}

// Merge two Swift environments produced by sibling `(or ...)` pattern alternatives from a shared pre-`or` base.
// local
func xarSwMergeOrEnv(env1 any, env2 any) any {
	return []any{
		xarMergeMap(xarEnvRmap(env1), xarEnvRmap(env2)),
		xarMergeMap(xarEnvUsed(env1), xarEnvUsed(env2)),
		xarEnvKw(env1),
		xarEnvCurmod(env1),
		xarEnvAliases(env1),
		xarEnvUnqual(env1),
	}
}

// Render each alternative of a Swift `switch` `(or ...)` pattern from the same pre-`or` `env` so shared binder names match.
// local
func xarSwRenderSwitchOrPats(pats any, baseEnv any, envAcc any, stbl any, acc any) (any, any) {
	if (!pairp(pats)) {
		return reverse(acc), func() any { if (envAcc == nil) { return baseEnv }; return envAcc }()
	} else {
		ps, env2 := xarSwRenderSwitchPat(alHead(pats), baseEnv, stbl)
		nextEnv := func() any { if (envAcc == nil) { return env2 }; return xarSwMergeOrEnv(envAcc, env2) }()
		return xarSwRenderSwitchOrPats(alTail(pats), baseEnv, nextEnv, stbl, alCons(ps, acc))
	}
}

// Render a list of Swift `switch` sub-patterns while accumulating newly bound pattern variables in `env`.
// local
func xarSwRenderSwitchSubpats(pats any, env any, stbl any, acc any) (any, any) {
	if (!pairp(pats)) {
		return stringJoin(reverse(acc), ", "), env
	} else {
		ps, env2 := xarSwRenderSwitchPat(alHead(pats), env, stbl)
		return xarSwRenderSwitchSubpats(alTail(pats), env2, stbl, alCons(ps, acc))
	}
}

// Render a single pattern into Swift `switch` pattern syntax (`.bar(let x)`, literals, `_`, or `,`-joined `or`).
// local
func xarSwRenderSwitchPat(pat any, env any, stbl any) any {
	if (pat == nil) {
		return alValues("nil", env)
	} else if alEq(pat, true) {
		return alValues("true", env)
	} else if numberp(pat) {
		return alValues(xarSwIntLit(pat), env)
	} else if f64p(pat) {
		return alValues(xarSwF64Lit(pat), env)
	} else if stringp(pat) {
		return alValues(xarSwEscapeStr(pat), env)
	} else if symbolp(pat) {
		nm := alStr(pat)
		if alEqual(nm, "_") {
			return alValues("_", env)
		} else if alEqual(nm, "nil") {
			return alValues("nil", env)
		} else if alEqual(nm, "t") {
			return alValues("true", env)
		} else {
			vinfo := xarSwPrescanLookup("__sw_adts", nm, env, stbl)
			if ((!(vinfo == nil)) && alTruthy(alAt(vinfo, 3))) {
				return alValues(alCat(".", alAt(vinfo, 2)), env)
			} else {
				vnm, env2 := xarSwEnvAlloc(pat, env)
				return alValues(alCat("let ", vnm), env2)
			}
		}
	} else if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return alValues(xarSwRenderQuote(alHead(alTail(pat))), env)
	} else if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		plist, env2 := xarSwRenderSwitchOrPats(alTail(pat), env, nil, stbl, nil)
		return alValues(stringJoin(plist, ", "), env2)
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		vinfo := xarSwPrescanLookup("__sw_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			cname := alAt(vinfo, 2)
			if (alTail(pat) == nil) {
				return alValues(alCat(".", cname), env)
			} else {
				argsS, env2 := xarSwRenderSwitchSubpats(alTail(pat), env, stbl, nil)
				return alValues(alCat(".", cname, "(", argsS, ")"), env2)
			}
		} else {
			return alValues("_", env)
		}
	} else {
		return alValues("_", env)
	}
}

// Check whether a Swift switch pattern is an unconditional catch-all (`_` or bare variable `let x`).
// local
func xarSwCatchallPatP(pstr string, hasG bool) bool {
	return ((!alTruthy(hasG)) &&
		(alEqual(pstr, "_") || ((alLen(pstr) > 4) && alTruthy(stringEqAt(pstr, 0, "let ")))))
}

// Format a Swift `case ...:` header, attaching `where <guard>` to each alternative of a guarded `(or ...)` pattern.
// local
func xarSwFmtSwitchCaseHdr(pat any, hasG any, guard any, pad string, env any, stbl any) (any, any, any) {
	if (alTruthy(hasG) && pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		plist, env2 := xarSwRenderSwitchOrPats(alTail(pat), env, nil, stbl, nil)
		gstr := xarSwRenderCond(guard, env2, stbl)
		items := xarMapList(
			plist,
			func(p any) any {
				return alCat(p, " where ", gstr)
			},
		)
		return alCat(pad, "case ", stringJoin(items, ", "), ":\n"), stringJoin(plist, ", "), env2
	} else {
		pstr, env2 := xarSwRenderSwitchPat(pat, env, stbl)
		gstr := func() any { if alTruthy(hasG) { return alCat(" where ", xarSwRenderCond(guard, env2, stbl)) }; return "" }()
		hdr := func() any { if (alEqual(pstr, "_") && (!alTruthy(hasG))) { return alCat(pad, "default:\n") }; return alCat(pad, "case ", pstr, gstr, ":\n") }()
		return hdr, pstr, env2
	}
}

// Emit Swift `switch` arms for a switch-compatible `(match ...)` with native `where` guards and exhaustiveness fallback.
// local
func xarSwRenderMatchSwitchClauses(clauses any, mode string, lvl int64, env any, stbl any, isAdt bool, isExh bool, hasDef bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarSwIndent(lvl)
		acc2 := func() any { if (alTruthy(hasDef) || alTruthy(isExh)) { return acc }; return alCons(alCat(pad, "default:\n", func() any { if alEqual(mode, "void") { return alCat(xarSwIndent(alWrap((lvl + 1))), "break\n") }; return xarSwEmitPass(mode, alWrap((lvl + 1))) }()), acc) }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarSwRenderMatchSwitchClauses(rem, mode, lvl, env, stbl, isAdt, isExh, hasDef, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			pad := xarSwIndent(lvl)
			isWild := alAnd(
				(!alTruthy(hasG)),
				func() any {
					return alOr(
						alEq(pat, alSym("_")),
						func() any {
							return alAnd(isAdt, func() any { return alEq(pat, true) })
						},
					)
				},
			)
			if alTruthy(isWild) {
				bstr := xarSwNonemptyCaseBody(
					xarSwRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, nil),
					alWrap((lvl + 1)),
				)
				return bytesConcat(reverse(alCons(bstr, alCons(alCat(pad, "default:\n"), acc))))
			} else {
				hdr, pstr, env2 := xarSwFmtSwitchCaseHdr(pat, hasG, guard, pad, env, stbl)
				bstr := xarSwNonemptyCaseBody(
					xarSwRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, nil),
					alWrap((lvl + 1)),
				)
				nowDef := alOr(hasDef, func() any { return xarSwCatchallPatP(pstr, hasG) })
				return xarSwRenderMatchSwitchClauses(
					func() any { if alTruthy(nowDef) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					isAdt,
					isExh,
					nowDef,
					alCons(bstr, alCons(hdr, acc)),
				)
			}
		}
	}
}

// Conjoin non-trivial Swift boolean predicates with ` && `, collapsing to `"true"` when empty.
// local
func xarSwJoinConds(cs any) string {
	kept := xarFilter(
		cs,
		func(c any) any {
			return (!(alEqual(c, "true")))
		},
	)
	if (kept == nil) {
		return "true"
	} else if (alTail(kept) == nil) {
		return alHead(kept)
	} else {
		return stringJoin(kept, " && ")
	}
}

// Build element predicates for a `(list ...)` or `(vec ...)` pattern in Swift fallback matching.
// local
func xarSwPatIdxConds(pats any, idx int64, scrut string, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return reverse(acc)
	} else {
		c := xarSwPatCond(alHead(pats), alCat(scrut, "[", alStr(idx), "]"), env, stbl)
		return xarSwPatIdxConds(
			alTail(pats),
			alWrap((idx + 1)),
			scrut,
			env,
			stbl,
			func() any { if alEqual(c, "true") { return acc }; return alCons(c, acc) }(),
		)
	}
}

// Build named field predicates for a struct pattern in Swift fallback matching.
// local
func xarSwPatFieldConds(fields any, pats any, scrut string, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(pats))) {
		return reverse(acc)
	} else {
		fnm := xarSwMemberIdent(alStr(alHead(fields)), xarEnvKw(env))
		c := xarSwPatCond(alHead(pats), alCat(scrut, ".", fnm), env, stbl)
		return xarSwPatFieldConds(
			alTail(fields),
			alTail(pats),
			scrut,
			env,
			stbl,
			func() any { if alEqual(c, "true") { return acc }; return alCons(c, acc) }(),
		)
	}
}

// Build binder names `let _p0, let _p1` and sub-pattern predicates for an ADT fallback match in Swift.
// local
func xarSwPatAdtCondArgs(pats any, idx int64, env any, stbl any, accB any, accC any) (any, any) {
	if (!pairp(pats)) {
		return stringJoin(reverse(accB), ", "), xarSwJoinConds(reverse(accC))
	} else {
		vn := alCat("_p", alStr(idx))
		c := xarSwPatCond(alHead(pats), vn, env, stbl)
		return xarSwPatAdtCondArgs(
			alTail(pats),
			alWrap((idx + 1)),
			env,
			stbl,
			alCons(alCat("let ", vn), accB),
			alCons(c, accC),
		)
	}
}

// Compile a general non-switch match pattern (`cons`, `list`, `vec`, `or`, ADT, struct) to a Swift boolean check.
// local
func xarSwPatCond(pat any, scrut string, env any, stbl any) string {
	kw := xarEnvKw(env)
	if (pat == nil) {
		return alCat(scrut, " == nil")
	} else if alEq(pat, true) {
		return alCat(scrut, " == true")
	} else if (numberp(pat) || f64p(pat) || stringp(pat)) {
		return alCat(scrut, " == ", xarSwRenderExpr(pat, env, stbl))
	} else if symbolp(pat) {
		nm := alStr(pat)
		vinfo := xarSwPrescanLookup("__sw_adts", alStr(pat), env, stbl)
		if alEqual(nm, "nil") {
			return alCat(scrut, " == nil")
		} else if alEqual(nm, "t") {
			return alCat(scrut, " == true")
		} else if ((!(vinfo == nil)) && alTruthy(alAt(vinfo, 3))) {
			return alCat("({ if case ", xarSwQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2), " = ", scrut, " { return true }; return false }())")
		} else {
			return "true"
		}
	} else if (!pairp(pat)) {
		return "true"
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return alCat(scrut, " == ", xarSwRenderQuote(alHead(alTail(pat))))
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		return alCat("(", stringJoin(
			xarMapList(
				xarProperPrefix(alTail(pat)),
				func(p any) any {
					return xarSwPatCond(p, scrut, env, stbl)
				},
			),
			" || ",
		), ")")
	} else if (symbolp(alHead(pat)) &&
		alEq(alHead(pat), alSym("cons")) &&
		(xarProperListLen(alTail(pat)) == 2)) {
		return xarSwJoinConds(
			[]any{
				xarSwPatCond(alHead(alTail(pat)), alCat(scrut, ".0"), env, stbl),
				xarSwPatCond(alHead(alTail(alTail(pat))), alCat(scrut, ".1"), env, stbl),
			},
		)
	} else if (symbolp(alHead(pat)) && (alEq(alHead(pat), alSym("list")) || alEq(alHead(pat), alSym("vec")))) {
		return xarSwJoinConds(alCons(alCat(scrut, ".count == ", alStr(xarProperListLen(alTail(pat)))), xarSwPatIdxConds(alTail(pat), 0, scrut, env, stbl, nil)))
	} else if symbolp(alHead(pat)) {
		vinfo := xarSwPrescanLookup("__sw_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			qcase := alCat(xarSwQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2))
			if (alTail(pat) == nil) {
				return alCat("({ if case ", qcase, " = ", scrut, " { return true }; return false }())")
			} else {
				bstr, cstr := xarSwPatAdtCondArgs(alTail(pat), 0, env, stbl, nil, nil)
				return alCat("({ if case ", qcase, "(", bstr, ") = ", scrut, " { return ", cstr, " }; return false }())")
			}
		} else if alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl)) {
			return xarSwJoinConds(
				alCons(alCat(scrut, " is ", xarSwLookupPascal(alStr(alHead(pat)), env, stbl, kw)), xarSwPatFieldConds(
					xarStblGetFieldsIn(alStr(alHead(pat)), env, stbl),
					alTail(pat),
					scrut,
					env,
					stbl,
					nil,
				)),
			)
		} else {
			return "true"
		}
	} else {
		return "true"
	}
}

// Build Swift pattern-extraction IIFE for the `idx`-th payload element of an ADT case in fallback matching.
// local
func xarSwAdtExtractExpr(qcase string, arity int64, idx int64, access string, cur int64, acc any) string {
	if (cur >= arity) {
		return alCat("({ if case ", qcase, "(", stringJoin(reverse(acc), ", "), ") = ", access, " { return _e }; fatalError(\"match\") }())")
	} else {
		return xarSwAdtExtractExpr(
			qcase,
			arity,
			idx,
			access,
			alWrap((cur + 1)),
			alCons(func() any { if (cur == idx) { return "let _e" }; return "_" }(), acc),
		)
	}
}

// Collect positional payload bindings for an ADT pattern in Swift fallback matching.
// local
func xarSwPatAdtBinds(qcase string, arity int64, pats any, idx int64, access string, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		ax := xarSwAdtExtractExpr(qcase, arity, idx, access, 0, nil)
		return xarSwPatAdtBinds(
			qcase,
			arity,
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			xarSwPatBinds(alHead(pats), ax, env, stbl, acc),
		)
	}
}

// Collect `(sym . access-expr)` bindings from a general non-switch pattern for Swift fallback matching.
// local
func xarSwPatBinds(pat any, access string, env any, stbl any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			(!(xarSwPrescanLookup("__sw_adts", nm, env, stbl) == nil))) {
			return acc
		} else {
			return alCons(alCons(pat, access), acc)
		}
	} else if (!pairp(pat)) {
		return acc
	} else if (symbolp(alHead(pat)) && (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("or")))) {
		return acc
	} else if (symbolp(alHead(pat)) &&
		alEq(alHead(pat), alSym("cons")) &&
		(xarProperListLen(alTail(pat)) == 2)) {
		return xarSwPatBinds(
			alHead(alTail(alTail(pat))),
			alCat(access, ".1"),
			env,
			stbl,
			xarSwPatBinds(alHead(alTail(pat)), alCat(access, ".0"), env, stbl, acc),
		)
	} else if (symbolp(alHead(pat)) && (alEq(alHead(pat), alSym("list")) || alEq(alHead(pat), alSym("vec")))) {
		return xarSwPatIdxBinds(alTail(pat), 0, access, env, stbl, acc)
	} else if symbolp(alHead(pat)) {
		vinfo := xarSwPrescanLookup("__sw_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			qcase := alCat(xarSwQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, xarEnvKw(env)), ".", alAt(vinfo, 2))
			return xarSwPatAdtBinds(qcase, xarProperListLen(alTail(pat)), alTail(pat), 0, access, env, stbl, acc)
		} else if alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl)) {
			return xarSwPatFieldBinds(
				xarStblGetFieldsIn(alStr(alHead(pat)), env, stbl),
				alTail(pat),
				access,
				env,
				stbl,
				acc,
			)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Collect indexed element bindings for `(list ...)` / `(vec ...)` fallback patterns in Swift.
// local
func xarSwPatIdxBinds(pats any, idx int64, access string, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarSwPatIdxBinds(
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			xarSwPatBinds(alHead(pats), alCat(access, "[", alStr(idx), "]"), env, stbl, acc),
		)
	}
}

// Collect named struct field bindings for fallback struct patterns in Swift.
// local
func xarSwPatFieldBinds(fields any, pats any, access string, env any, stbl any, acc any) any {
	if ((!pairp(fields)) || (!pairp(pats))) {
		return acc
	} else {
		fnm := xarSwMemberIdent(alStr(alHead(fields)), xarEnvKw(env))
		return xarSwPatFieldBinds(
			alTail(fields),
			alTail(pats),
			access,
			env,
			stbl,
			xarSwPatBinds(alHead(pats), alCat(access, ".", fnm), env, stbl, acc),
		)
	}
}

// Emit Swift `let` statements for collected fallback pattern bindings.
// local
func xarSwEmitPatBinds(bnds any, lvl int64, env any, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		nm, env2 := xarSwEnvAllocWild(alHead(alHead(bnds)), env)
		line := alCat(xarSwIndent(lvl), "let ", nm, " = ", alTail(alHead(bnds)), "\n")
		return xarSwEmitPatBinds(alTail(bnds), lvl, env2, alCons(line, acc))
	}
}

// Map pattern variable symbols directly to their access expressions inside a Swift fallback `:when` guard.
// local
func xarSwGuardEnv(bnds any, env any) any {
	if (bnds == nil) {
		return env
	} else {
		sym := alHead(alHead(bnds))
		ax := alTail(alHead(bnds))
		rm := alPut(xarEnvRmap(env), alStr(sym), ax)
		return xarSwGuardEnv(
			alTail(bnds),
			[]any{
				rm,
				xarEnvUsed(env),
				xarEnvKw(env),
				xarEnvCurmod(env),
				xarEnvAliases(env),
				xarEnvUnqual(env),
			},
		)
	}
}

// Check whether any pattern in `pats` binds a variable in Swift fallback matching.
// local
func xarSwPatsAnyBindP(pats any, env any, stbl any) bool {
	if (!pairp(pats)) {
		return nil
	} else if alTruthy(xarSwPatHasBindP(alHead(pats), env, stbl)) {
		return true
	} else {
		return xarSwPatsAnyBindP(alTail(pats), env, stbl)
	}
}

// Return true when a Swift fallback pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
// local
func xarSwPatHasBindP(pat any, env any, stbl any) bool {
	if symbolp(pat) {
		nm := alStr(pat)
		return ((!(alEqual(nm, "_"))) &&
			(!(alEqual(nm, "nil"))) &&
			(!(alEqual(nm, "t"))) &&
			(xarSwPrescanLookup("__sw_adts", nm, env, stbl) == nil))
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return nil
	} else {
		return xarSwPatsAnyBindP(alTail(pat), env, stbl)
	}
}

// Flatten expanded alternatives of a binding `(or ...)` pattern for Swift fallback matching.
// local
func xarSwExpandOrAlts(alts any, env any, stbl any, acc any) any {
	if (!pairp(alts)) {
		return reverse(acc)
	} else {
		return xarSwExpandOrAlts(
			alTail(alts),
			env,
			stbl,
			xarRevPrepend(xarSwExpandBindingOrPat(alHead(alts), env, stbl), acc),
		)
	}
}

// Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
// local
func xarRevPrepend(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xarRevPrepend(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
// local
func xarSwPatProdOne(h any, tailCombos any, acc any) any {
	if (tailCombos == nil) {
		return acc
	} else {
		return xarSwPatProdOne(h, alTail(tailCombos), alCons(alCons(h, alHead(tailCombos)), acc))
	}
}

// Compute the Cartesian product of head pattern choices and tail argument combinations.
// local
func xarSwPatProduct(heads any, tailCombos any, acc any) any {
	if (heads == nil) {
		return reverse(acc)
	} else {
		return xarSwPatProduct(alTail(heads), tailCombos, xarSwPatProdOne(alHead(heads), tailCombos, acc))
	}
}

// Expand each sub-pattern of a compound pattern into argument-list combinations.
// local
func xarSwExpandPatArgs(args any, env any, stbl any) any {
	if (!pairp(args)) {
		return []any{nil}
	} else {
		hs := xarSwExpandBindingOrPat(alHead(args), env, stbl)
		tcs := xarSwExpandPatArgs(alTail(args), env, stbl)
		if (pairp(hs) && (alTail(hs) == nil) && pairp(tcs) && (alTail(tcs) == nil)) {
			return []any{alCons(alHead(hs), alHead(tcs))}
		} else {
			return xarSwPatProduct(hs, tcs, nil)
		}
	}
}

// Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
// local
func xarSwExpandBindingOrPat(pat any, env any, stbl any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat))) || alEq(alHead(pat), alSym("quote"))) {
		return []any{pat}
	} else if alEq(alHead(pat), alSym("or")) {
		if alTruthy(xarSwPatsAnyBindP(alTail(pat), env, stbl)) {
			return xarSwExpandOrAlts(alTail(pat), env, stbl, nil)
		} else {
			return []any{pat}
		}
	} else if (!(alTruthy(xarSwPatsAnyBindP(alTail(pat), env, stbl)))) {
		return []any{pat}
	} else {
		combos := xarSwExpandPatArgs(alTail(pat), env, stbl)
		if (pairp(combos) && (alTail(combos) == nil)) {
			return []any{pat}
		} else {
			return xarMapList(
				combos,
				func(as any) any {
					return alCons(alHead(pat), as)
				},
			)
		}
	}
}

// Prepend `(cons p tail)` for each expanded pattern `p` onto reversed clause accumulator `acc`.
// local
func xarSwPrependExpanded(pats any, tail any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xarSwPrependExpanded(alTail(pats), tail, alCons(alCons(alHead(pats), tail), acc))
	}
}

// Expand Swift fallback match clauses containing binding `(or ...)` patterns into per-alternative clauses.
// local
func xarSwExpandMatchClauses(clauses any, env any, stbl any, acc any) any {
	if (!pairp(clauses)) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarSwExpandMatchClauses(alTail(clauses), env, stbl, alCons(cl, acc))
		} else {
			pats := xarSwExpandBindingOrPat(alHead(cl), env, stbl)
			return xarSwExpandMatchClauses(alTail(clauses), env, stbl, xarSwPrependExpanded(pats, alTail(cl), acc))
		}
	}
}

// Emit `if`/`else if`/`else` fallback clauses for non-switch `(match ...)` forms in Swift.
// local
func xarSwRenderMatchIfClauses(scrut string, clauses any, mode string, lvl int64, env any, stbl any, first bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarSwIndent(lvl)
		if alEqual(mode, "void") {
			return bytesConcat(reverse(func() any { if alTruthy(first) { return acc }; return alCons(alCat(pad, "}\n"), acc) }()))
		} else {
			tail := func() any { if alTruthy(first) { return xarSwEmitPass(mode, lvl) }; return alCat(pad, "} else {\n", xarSwEmitPass(mode, alWrap((lvl + 1))), pad, "}\n") }()
			return bytesConcat(reverse(alCons(tail, acc)))
		}
	} else {
		pat, hasG, guard, rawBody := xarSplitMatchClause(alHead(clauses))
		body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
		pad := xarSwIndent(lvl)
		isWild := alEq(pat, alSym("_"))
		condBase := func() any { if alTruthy(isWild) { return "true" }; return xarSwPatCond(pat, scrut, env, stbl) }()
		bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarSwPatBinds(pat, scrut, env, stbl, nil)) }()
		isElse := ((!alTruthy(hasG)) && alEqual(condBase, "true"))
		if (alTruthy(first) && alTruthy(isElse)) {
			env2, bs := xarSwEmitPatBinds(bnds, lvl, env, nil)
			return bytesConcat(reverse(alCons(xarSwRenderStmts(body, mode, lvl, env2, stbl, nil), alCons(bs, acc))))
		} else if alTruthy(isElse) {
			env2, bs := xarSwEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
			bstr := xarSwRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, nil)
			return bytesConcat(reverse(alCons(alCat(pad, "}\n"), alCons(bstr, alCons(bs, alCons(alCat(pad, "} else {\n"), acc))))))
		} else {
			genv := func() any { if alTruthy(hasG) { return xarSwGuardEnv(bnds, env) }; return env }()
			gstr := func() any { if alTruthy(hasG) { return xarSwRenderCond(guard, genv, stbl) }; return nil }()
			cfull := func() any {
				if (!alTruthy(hasG)) {
					return condBase
				} else if alEqual(condBase, "true") {
					return gstr
				} else {
					return alCat(condBase, " && ", gstr)
				}
			}()
			hdr := alCat(pad, func() any { if alTruthy(first) { return "if " }; return "} else if " }(), cfull, " {\n")
			env2, bs := xarSwEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
			bstr := xarSwRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, nil)
			return xarSwRenderMatchIfClauses(
				scrut,
				alTail(clauses),
				mode,
				lvl,
				env,
				stbl,
				nil,
				alCons(bstr, alCons(bs, alCons(hdr, acc))),
			)
		}
	}
}

// Render `(match scrut ...)` in Swift as native `switch` when compatible or `if`/`else if` fallback otherwise.
// local
func xarSwRenderMatchStmt(scrut any, clauses any, mode string, lvl int64, env any, stbl any) string {
	pad := xarSwIndent(lvl)
	sstr := xarIndentCont(xarSwRenderExpr(scrut, env, stbl), pad)
	isAdt := xarMatchAdtInP(clauses, env, stbl)
	if alTruthy(xarSwSwitchClausesP(clauses, env, stbl)) {
		isExh := alAnd(isAdt, func() any { return xarSwAdtExhaustiveP(clauses, env, stbl) })
		return alCat(pad, "switch ", sstr, " {\n", xarSwRenderMatchSwitchClauses(clauses, mode, lvl, env, stbl, isAdt, isExh, nil, nil), pad, "}\n")
	} else {
		cls2 := xarSwExpandMatchClauses(clauses, env, stbl, nil)
		mv, env2 := xarSwEnvAlloc(alSym("__match"), env)
		return alCat(pad, "let ", mv, " = ", sstr, "\n", xarSwRenderMatchIfClauses(mv, cls2, mode, lvl, env2, stbl, true, nil))
	}
}

// Render `(recv-match ...)` in Swift via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
// local
func xarSwRenderRecvMatchStmt(clauses any, mode string, lvl int64, env any, stbl any) string {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(clauses, nil)
	pad := xarSwIndent(lvl)
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarSwEnvAlloc(alSym("__msg"), env)
		return alCat(pad, "let ", mv, " = alRecv() // recv-match\n", func() any { if (pcls == nil) { return xarSwEmitPass(mode, lvl) }; return xarSwRenderMatchStmt(alSym(mv), pcls, mode, lvl, env2, stbl) }())
	} else {
		mv, env2 := xarSwEnvAlloc(alSym("__msg"), env)
		tstr := xarSwRenderExpr(toE, env, stbl)
		astr := xarSwRenderStmts(abody, mode, alWrap((lvl + 1)), env2, stbl, nil)
		mstr := func() any { if (pcls == nil) { return xarSwEmitPass(mode, alWrap((lvl + 1))) }; return xarSwRenderMatchStmt(alSym(mv), pcls, mode, alWrap((lvl + 1)), env2, stbl) }()
		return alCat(pad, "let ", mv, " = alRecvTimeout(", tstr, ") // recv-match\n", pad, "if ", mv, " == nil {\n", astr, pad, "} else {\n", mstr, pad, "}\n")
	}
}

// Render a single tail or void Swift statement form.
// local
func xarSwRenderOneStmt(cur any, mode string, lvl int64, env any, stbl any, acc any) string {
	if (!(pairp(cur) && symbolp(alHead(cur)))) {
		return bytesConcat(reverse(alCons(xarSwEmitRetStr(xarSwRenderExpr(cur, env, stbl), mode, lvl), acc)))
	} else {
		hn := alStr(alHead(cur))
		args := alTail(cur)
		if alEqual(hn, "progn") {
			if (args == nil) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				return xarSwRenderStmts(args, mode, lvl, env, stbl, acc)
			}
		} else if alEqual(hn, "with-arena") {
			pad := xarSwIndent(lvl)
			return bytesConcat(
				reverse(
					alCons(alCat(pad, "// with-arena\n", xarSwRenderStmts(
						func() any { if (args == nil) { return []any{nil} }; return args }(),
						mode,
						lvl,
						env,
						stbl,
						nil,
					)), acc),
				),
			)
		} else if alTruthy(xarStrEq2(hn, "let", "par-let")) {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarSwRenderStmts(body, mode, lvl, env, stbl, acc)
				} else {
					pbnds, env2, stbl2 := xarSwLetPrepLoop(bnds, body, env, env, stbl, nil)
					cmt := func() any { if alEqual(hn, "par-let") { return alCat(xarSwIndent(lvl), "// par-let\n") }; return "" }()
					bstr := alCat(cmt, xarSwEmitLetBnds(pbnds, lvl, nil))
					return xarSwRenderStmts(body, mode, lvl, env2, stbl2, alCons(bstr, acc))
				}
			}
		} else if alEqual(hn, "let*") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarSwRenderStmts(body, mode, lvl, env, stbl, acc)
				} else {
					env2, stbl2, bstr := xarSwLetstarEmitLoop(bnds, body, lvl, env, stbl, nil)
					return xarSwRenderStmts(body, mode, lvl, env2, stbl2, alCons(bstr, acc))
				}
			}
		} else if alTruthy(xarStrEq2(hn, "mv-let", "bind")) {
			if (!(pairp(args) && pairp(alTail(args)))) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				body := func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }()
				env2, bstr := xarSwEmitMvlet(alHead(args), alHead(alTail(args)), body, lvl, env, stbl)
				return xarSwRenderStmts(body, mode, lvl, env2, stbl, alCons(bstr, acc))
			}
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 2)) {
			els := func() any { if pairp(alTail(alTail(args))) { return alHead(alTail(alTail(args))) }; return nil }()
			return bytesConcat(reverse(alCons(xarSwRenderIfChain(alHead(args), alHead(alTail(args)), els, mode, lvl, env, stbl, true, nil), acc)))
		} else if alEqual(hn, "cond") {
			return bytesConcat(reverse(alCons(xarSwRenderCondChain(args, mode, lvl, env, stbl, true, nil), acc)))
		} else if alEqual(hn, "->>") {
			return xarSwRenderStmts([]any{xarDesugarThread(args, env)}, mode, lvl, env, stbl, acc)
		} else if alEqual(hn, "case") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				return bytesConcat(reverse(alCons(xarSwRenderCaseStmt(alHead(args), alTail(args), mode, lvl, env, stbl), acc)))
			}
		} else if alEqual(hn, "match") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				return bytesConcat(reverse(alCons(xarSwRenderMatchStmt(alHead(args), alTail(args), mode, lvl, env, stbl), acc)))
			}
		} else if alEqual(hn, "recv-match") {
			return bytesConcat(reverse(alCons(xarSwRenderRecvMatchStmt(args, mode, lvl, env, stbl), acc)))
		} else if alEqual(hn, "error") {
			vals := xarSwRenderExprList(args, env, stbl, nil)
			return bytesConcat(reverse(alCons(alCat(xarSwIndent(lvl), "fatalError(", alListHeadOr(vals, "\"error\""), ")\n"), acc)))
		} else if alEqual(hn, "setq") {
			if (!((xarProperListLen(args) == 2) && symbolp(alHead(args)))) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				pad := xarSwIndent(lvl)
				vnm := xarSwEnvLookup(alStr(alHead(args)), env, stbl)
				val := xarIndentCont(xarSwRenderExpr(alHead(alTail(args)), env, stbl), pad)
				tail := func() any { if alEqual(mode, "void") { return "" }; return alCat(pad, "return ", vnm, "\n") }()
				return bytesConcat(reverse(alCons(alCat(pad, vnm, " = ", val, "\n", tail), acc)))
			}
		} else if alEqual(hn, "while") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
			} else {
				pad := xarSwIndent(lvl)
				cstr := xarIndentCont(xarSwRenderCond(alHead(args), env, stbl), pad)
				bstr := xarSwRenderStmts(alTail(args), "void", alWrap((lvl + 1)), env, stbl, nil)
				tail := func() any { if alEqual(mode, "void") { return "" }; return xarSwEmitRetStr("nil", mode, lvl) }()
				return bytesConcat(reverse(alCons(alCat(pad, "while ", cstr, " {\n", bstr, pad, "}\n", tail), acc)))
			}
		} else {
			return bytesConcat(reverse(alCons(xarSwEmitRetStr(xarSwRenderExpr(cur, env, stbl), mode, lvl), acc)))
		}
	}
}

// Render a sequence of Alien body forms into Swift statements in return or void mode.
func xarSwRenderStmts(stmts any, mode string, lvl int64, env any, stbl any, acc any) string {
	if (!pairp(stmts)) {
		return bytesConcat(reverse(alCons(xarSwEmitPass(mode, lvl), acc)))
	} else {
		cur := alHead(stmts)
		rem := alTail(stmts)
		if pairp(rem) {
			s1 := xarSwRenderOneStmt(cur, "void", lvl, env, stbl, nil)
			return xarSwRenderStmts(rem, mode, lvl, env, stbl, alCons(s1, acc))
		} else {
			return xarSwRenderOneStmt(cur, mode, lvl, env, stbl, acc)
		}
	}
}

// Bind function/closure parameters into Swift scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
// local
func xarSwBindParamsLoop(ps any, isMacro any, env any, stbl any, accN any, accT any, accP any, accU any) any {
	kw := xarEnvKw(env)
	if (ps == nil) {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(alTail(ps)))
			nm, env2 := xarSwEnvAllocWild(sym, env)
			tys := func() any { if alTruthy(hasTy) { return xarSwRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl) }; return "Any?" }()
			np := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
			return alValues(reverse(alCons(nm, accN)), reverse(alCons(tys, accT)), true, reverse(np), reverse(accU), env2)
		} else {
			return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
		}
	} else if pairp(ps) {
		sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
		nm, env2 := xarSwEnvAllocWild(sym, env)
		tys := func() any { if alTruthy(hasTy) { return xarSwRenderType(xarT21BorErase(ty), kw, env, stbl) }; return "Any?" }()
		np := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
		nu := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
		return xarSwBindParamsLoop(
			alTail(ps),
			isMacro,
			env2,
			stbl,
			alCons(nm, accN),
			alCons(tys, accT),
			np,
			nu,
		)
	} else if symbolp(ps) {
		nm, env2 := xarSwEnvAllocWild(ps, env)
		return alValues(reverse(alCons(nm, accN)), reverse(alCons("Any?", accT)), isMacro, reverse(accP), reverse(accU), env2)
	} else {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	}
}

// Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
func xarSwBindParams(params any, isMacro any, env0 any, stbl any) (any, any, any, any, any, any) {
	topUsed := xarEnvUsed(env0)
	paramEnv0 := xarEnvWithUsed(env0, map[any]any{})
	pnames, ptypes, hasRest, preqs, uniqPs, env1Raw := xarSwBindParamsLoop(params, isMacro, paramEnv0, stbl, nil, nil, nil, nil)
	env1 := xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed))
	return pnames, ptypes, hasRest, preqs, uniqPs, env1
}

// Format Swift function parameter declarations using unlabeled `_ name: Type` (or `_: Type` for wildcards and `Type...` for `&rest`).
// local
func xarSwFmtFnParams(pnames any, ptypes any, hasRest any, acc any) string {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isLast := (alTail(pnames) == nil)
		pname := func() any { if alEqual(nm, "_") { return "_" }; return alCat("_ ", nm) }()
		entry := func() any { if (alTruthy(hasRest) && alTruthy(isLast)) { return alCat(pname, ": ", ty, "...") }; return alCat(pname, ": ", ty) }()
		return xarSwFmtFnParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Emit Swift `precondition(...)` checks for `requires` or `ensures` contracts at indentation `lvl`.
// local
func xarSwRenderPreconds(exprs any, kind string, lvl int64, env any, stbl any, acc any) string {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarSwRenderCond(alHead(exprs), env, stbl)
		line := alCat(xarSwIndent(lvl), "precondition(", es, ", \"", kind, " contract failed\")\n")
		return xarSwRenderPreconds(alTail(exprs), kind, lvl, env, stbl, alCons(line, acc))
	}
}

// Emit Swift `// decreases: ...` contract notes at indentation `lvl`.
// local
func xarSwRenderContractCmts(exprs any, kind string, lvl int64, env any, stbl any, acc any) string {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarSanitizeComment(xarSwRenderExpr(alHead(exprs), env, stbl), nil)
		line := alCat(xarSwIndent(lvl), "// ", kind, ": ", es, "\n")
		return xarSwRenderContractCmts(alTail(exprs), kind, lvl, env, stbl, alCons(line, acc))
	}
}

// Render a Swift function body, wrapping in a `let result = ...` check block when `ensures` contracts exist.
// local
func xarSwRenderFnBody(body any, retMode string, retAnn string, lvl int64, ens any, env1 any, stbl any) string {
	if (ens == nil) {
		return xarSwRenderStmts(body, retMode, lvl, env1, stbl, nil)
	} else {
		resNm, envEns := xarSwEnvAlloc(alSym("result"), env1)
		pad := xarSwIndent(lvl)
		resBind := func() any { if ((alTail(body) == nil) && (!alTruthy(xarGoCompoundFormP(alHead(body))))) { return alCat(pad, "let ", resNm, " = ", xarSwRenderExpr(alHead(body), env1, stbl), "\n") }; return alCat(pad, "let ", resNm, ": ", retAnn, " = {\n", xarSwRenderStmts(body, retMode, alWrap((lvl + 1)), env1, stbl, nil), pad, "}()\n") }()
		return alCat(resBind, xarSwRenderPreconds(ens, "ensures", lvl, envEns, stbl, nil), pad, "return ", resNm, "\n")
	}
}

// Record `Bool`-typed Swift parameters in `stbl["__sw_lbools"]` so conditions test them directly without `!= nil`.
// local
func xarSwRecordBoolParams(pnames any, ptypes any, stbl any) any {
	if ((pnames == nil) || (ptypes == nil)) {
		return stbl
	} else {
		s1 := func() any { if alEqual(alHead(ptypes), "Bool") { return xarSwPutIn(stbl, "__sw_lbools", alHead(pnames), true) }; return stbl }()
		return xarSwRecordBoolParams(alTail(pnames), alTail(ptypes), s1)
	}
}

// Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Swift `func` or `private func` (or `static func` in a module).
// local
func xarSwRenderDefunEnv(form any, kindTag string, lvl int64, inMod bool, env0 any, stbl any) string {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	pad := xarSwIndent(lvl)
	fnName := xarSwSanitizeIdent(fnRaw, kw)
	modCtx := xarEnvToModCtx(env0)
	tvars, tpset0 := xarDisambigTparams(tparams, kw, true)
	tpsetOwn := xarT12TpsetWithLens(tpset0, lenvs)
	tpset := xarT15SkMergeTpset(
		func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cur_tpset") }(),
		tpsetOwn,
	)
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	stblTp := xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
	vis := func() any {
		if (alEqual(kindTag, "local") && alTruthy(inMod)) {
			return "private static "
		} else if alEqual(kindTag, "local") {
			return "private "
		} else if alTruthy(inMod) {
			return "static "
		} else {
			return ""
		}
	}()
	if (!((params == nil) || pairp(params) || symbolp(params))) {
		return alCat(pad, vis, "let ", fnName, " = ", xarSwRenderExpr(params, env0, stbl), "\n\n")
	} else {
		tvarsAll, wparams, wstr, stblW := xarT15SwPrepWhere(xarT15Where(alHead(alTail(form))), tvars, params, tpset, env0, stblTp)
		hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
		retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblW, tpset, modCtx) }; return alValues(nil, nil, nil) }()
		pnames, ptypes, hasRest, paramReqs, uniqPs, env1 := xarSwBindParams(params, alEqual(kindTag, "macro"), env0, stblW)
		tdecl := func() any { if (tvarsAll == nil) { return "" }; return alCat("<", stringJoin(tvarsAll, ", "), ">") }()
		stblM := alPut(alPut(stblW, "__sw_lbools", map[any]any{}), "__sw_muts", xarSkCollectMuts(body, map[any]any{}))
		stblFn := xarStblWithParamTys(xarSwRecordBoolParams(pnames, ptypes, stblM), params)
		reqs := xarAppendFast(paramReqs, reqs0)
		ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
		retAnn := func() any { if alTruthy(hasRet) { return xarSwRenderTypeTp(retTyExpr, kw, env1, stblFn, tpset) }; return "Any?" }()
		retMode := func() any { if (alEqual(retAnn, "Any?") || alEqual(retAnn, "Any")) { return "ret" }; return "ret-typed" }()
		capS := func() any {
			if alTruthy(hasCap) {
				return xarFmtCapSpec(capSpec)
			} else if (!(evars == nil)) {
				return stringJoin(evars, " ")
			} else {
				return nil
			}
		}()
		mCmt := func() any { if alEqual(kindTag, "macro") { return alCat(pad, "// macro\n") }; return "" }()
		cCmt := func() any { if (capS == nil) { return "" }; return alCat(pad, "// !caps: ", xarSanitizeComment(capS, nil), "\n") }()
		uAll := func() any { if (alTruthy(hasRet) && alTruthy(xarTyIsUniqueP(retTyExpr))) { return xarAppendFast(uniqPs, []any{alCat("-> ", alStr(retTyExpr))}) }; return uniqPs }()
		uCmt := func() any { if (uAll == nil) { return "" }; return alCat(pad, "// !unique: ", xarSanitizeComment(stringJoin(uAll, ", "), nil), "\n") }()
		pstr := xarT15SkJoinParams(wparams, xarSwFmtFnParams(pnames, ptypes, hasRest, nil))
		blvl := alWrap((lvl + 1))
		return alCat(mCmt, cCmt, uCmt, pad, vis, "func ", fnName, tdecl, "(", pstr, ") -> ", retAnn, wstr, " {\n", xarSwRenderContractCmts(decs, "decreases", blvl, env1, stblFn, nil), xarSwRenderPreconds(reqs, "requires", blvl, env1, stblFn, nil), xarSwRenderFnBody(body, retMode, retAnn, blvl, ens, env1, stblFn), pad, "}\n\n")
	}
}

// Format Swift `struct` field declarations (`let field: Type`) indented at `lvl`.
// local
func xarSwStructFieldLines(fields any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(fields)) {
		return bytesConcat(reverse(acc))
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fnm := xarSwMemberIdent(alStr(fsym), kw)
		fty := func() any { if alTruthy(hasTy) { return xarSwRenderTypeTp(ty, kw, env, stbl, tpset) }; return "Any" }()
		return xarSwStructFieldLines(
			alTail(fields),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "let ", fnm, ": ", fty, "\n"), acc),
		)
	}
}

// Render `(struct ...)` / `(defstruct ...)` as a clean Swift `struct` declaration.
// local
func xarSwRenderStructEnv(form any, lvl int64, env any, stbl any) string {
	_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	cname := xarSwLookupPascal(snameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	fields := xarStructFieldsCtx(
		form,
		stblTp,
		func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
		xarEnvToModCtx(env),
	)
	if (fields == nil) {
		return alCat(pad, "struct ", cname, tdecl, " {}\n\n")
	} else {
		return alCat(pad, "struct ", cname, tdecl, " {\n", xarSwStructFieldLines(fields, alWrap((lvl + 1)), env, stblTp, kw, tpset, nil), pad, "}\n\n")
	}
}

// Test whether a type expression mentions `tlow` directly or recursively (requiring Swift `indirect enum`).
// local
func xarSwTyMentionsP(ty any, tlow string) bool {
	if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alEqual(nm, tlow)
	} else if pairp(ty) {
		return (alTruthy(xarSwTyMentionsP(alHead(ty), tlow)) || alTruthy(xarSwTyMentionsP(alTail(ty), tlow)))
	} else {
		return nil
	}
}

// Test whether any variant of a `(data ...)` declaration recursively references `tlow`.
// local
func xarSwDataRecursiveP(variants any, tlow string) bool {
	if (!pairp(variants)) {
		return nil
	} else {
		v := alHead(variants)
		if (pairp(v) && alTruthy(xarSwTyMentionsP(alTail(v), tlow))) {
			return true
		} else {
			return xarSwDataRecursiveP(alTail(variants), tlow)
		}
	}
}

// Format the associated-value types of a Swift `enum` `case` declaration.
// local
func xarSwEnumCaseTypes(fields any, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(fields)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		return xarSwEnumCaseTypes(
			alTail(fields),
			env,
			stbl,
			kw,
			tpset,
			alCons(func() any { if alTruthy(hasTy) { return xarSwRenderTypeTp(ty, kw, env, stbl, tpset) }; return "Any" }(), acc),
		)
	}
}

// Render each variant of a `(data ...)` declaration as a Swift `case name(...)` line.
// local
func xarSwRenderDataCases(variants any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(variants)) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		cname := xarSwMemberIdent(vraw, kw)
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		pad := xarSwIndent(lvl)
		line := func() any { if (fields == nil) { return alCat(pad, "case ", cname, "\n") }; return alCat(pad, "case ", cname, "(", xarSwEnumCaseTypes(fields, env, stbl, kw, tpset, nil), ")\n") }()
		return xarSwRenderDataCases(alTail(variants), lvl, env, stbl, kw, tpset, alCons(line, acc))
	}
}

// Render `(data ...)` as an idiomatic Swift `enum` (or `indirect enum` when self-recursive).
// local
func xarSwRenderDataEnv(form any, lvl int64, env any, stbl any) string {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	tname := xarSwLookupPascal(tnameRaw, env, stbl, kw)
	vs := alTail(alTail(form))
	isRec := xarSwDataRecursiveP(vs, stringDowncase(tnameRaw))
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	return alCat(pad, func() any { if alTruthy(isRec) { return "indirect enum " }; return "enum " }(), tname, tdecl, " {\n", xarSwRenderDataCases(vs, alWrap((lvl + 1)), env, stblTp, kw, tpset, nil), pad, "}\n\n")
}

// Render `(type Alias Target)` as a Swift `typealias`.
// local
func xarSwRenderTypeAliasEnv(form any, lvl int64, env any, stbl any) string {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	cname := xarSwLookupPascal(tnameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	rhs := xarSwRenderTypeTp(alHead(alTail(alTail(form))), kw, env, stblTp, tpset)
	return alCat(pad, "typealias ", cname, tdecl, " = ", rhs, "\n\n")
}

// Render a trait method requirement line inside a Swift `protocol`.
// local
func xarSwTraitMethods(ms any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		pn, pt, _, _, _, _ := xarSwBindParams(params, nil, env, stbl)
		rty := func() any { if alTruthy(hasRet) { return xarSwRenderTypeTp(ret, kw, env, stbl, tpset) }; return "Any" }()
		return xarSwTraitMethods(
			alTail(ms),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "func ", xarSwSanitizeIdent(mraw, kw), "(", xarSwFmtFnParams(pn, pt, nil, nil), ") -> ", rty, "\n"), acc),
		)
	}
}

// Render a `(trait ...)` declaration as a Swift `protocol` (dispatching Wave-T15 traits to witness protocols).
// local
func xarSwRenderTraitEnv(f any, lvl int64, env any, stbl any) string {
	if alTruthy(xarT18bTraitIsDynP(f)) {
		return xarT18bSwDynTrait(f, lvl, env, stbl)
	} else if alTruthy(xarT15TraitP(f)) {
		return alCat(xarT18bTraitEffComment(f, alCat(xarSwIndent(lvl), "// ")), xarT15SwRenderTrait(f, lvl, env, stbl))
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		pad := xarSwIndent(lvl)
		tname := xarSwLookupPascal(traw, env, stbl, kw)
		tpset := func() any { if alEqual(tyvar, "") { return nil }; return alPut(map[any]any{}, tyvar, "Self") }()
		stblTp := xarStblWithTpset(stbl, tpset)
		return alCat(xarT18bTraitEffComment(f, alCat(pad, "// ")), pad, "protocol ", tname, " {\n", xarSwTraitMethods(xarTraitMethods(f), alWrap((lvl + 1)), env, stblTp, kw, tpset, nil), pad, "}\n\n")
	}
}

// Render an `(impl ...)` block in Swift (dispatching Wave-T15 impls to concrete `enum` or generic `struct` witnesses).
// local
func xarSwRenderImplEnv(f any, lvl int64, inMod bool, env any, stbl any) string {
	if alTruthy(xarT15ImplP(f, env, stbl)) {
		return xarT15SwRenderImpl(f, lvl, env, stbl)
	} else {
		traw, ty := xarImplHdr(f)
		pad := xarSwIndent(lvl)
		hdr := alCat(pad, "// impl (", xarSanitizeComment(alCat(traw, " ", xarTyExprLabel(ty)), nil), ")\n")
		ds := xarImplMembers(f)
		return alCat(hdr, xarSwRenderImplBodies(ds, lvl, inMod, env, stbl, nil))
	}
}

// Render each method of an `(impl ...)` block as a Swift function.
// local
func xarSwRenderImplBodies(ds any, lvl int64, inMod bool, env any, stbl any, acc any) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarSwRenderImplBodies(
			alTail(ds),
			lvl,
			inMod,
			env,
			stbl,
			alCons(xarSwRenderDefunEnv(alHead(ds), "pub", lvl, inMod, env, stbl), acc),
		)
	}
}

// Render an external `(import ...)` form as a Swift comment while eliding inline module imports.
// local
func xarSwRenderImport(args any, lvl int64, stbl any) string {
	if ((args == nil) || (!symbolp(alHead(args)))) {
		return ""
	} else {
		mraw := alStr(alHead(args))
		mlow := stringDowncase(mraw)
		if alTruthy(xarInlineModP(mlow, stbl)) {
			return ""
		} else {
			hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(args), nil, nil, nil, nil)
			ap := func() any { if alTruthy(hasAl) { return alCat(" as ", alStr(alias)) }; return "" }()
			op := func() any { if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) { return alCat(" (", stringJoin(xarExportNames(onlys, nil), ", "), ")") }; return "" }()
			return alCat(xarSwIndent(lvl), "// import ", xarSanitizeComment(alCat(mraw, ap, op), nil), "\n\n")
		}
	}
}

// Render an inline `(module M ...)` block as a Swift `enum ModName { ... }` namespace.
// local
func xarSwRenderModuleEnv(form any, lvl int64, env any, stbl any, annotate any, docmap any, docPfx any) string {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	ns := xarSwModNs(mlow, kw)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarSwEnvEmpty(stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarSwEnvSeedTopDefs(body, menv0, stbl)
	bstr := xarSwRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, alWrap((lvl + 1)), true, 0, nil)
	return alCat(pad, "enum ", ns, " {\n", bstr, pad, "}\n\n")
}

// Dispatch a top-level or module form to its Swift declaration renderer.
// local
func xarSwRenderTopForm(f any, lvl int64, inMod bool, env any, stbl any, annotate any, docmap any, docPfx any, idx any) string {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		pad := xarSwIndent(lvl)
		if ((flen >= 3) &&
			(((alEqual(hn, "defun") ||
						alEqual(hn, "defun-local") ||
						alEqual(hn, "def") ||
						alEqual(hn, "def-")) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
			ktag := func() any {
				if alTruthy(xarStrEq2(hn, "defun-local", "def-")) {
					return "local"
				} else if alEqual(hn, "defmacro") {
					return "macro"
				} else {
					return "pub"
				}
			}()
			return xarSwRenderDefunEnv(f, ktag, lvl, inMod, env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarSwRenderStructEnv(f, lvl, env, stbl)
		} else if (alEqual(hn, "data") &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarSwRenderDataEnv(f, lvl, env, stbl)
		} else if (alEqual(hn, "type") &&
			(flen >= 3) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarSwRenderTypeAliasEnv(f, lvl, env, stbl)
		} else if alTruthy(xarT21aNewtypeFormP(f)) {
			return xarT21aRenderSwDecl(f, lvl, env, stbl)
		} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			vnm := xarSwSanitizeIdent(alStr(alHead(alTail(f))), xarEnvKw(env))
			vval := func() any { if (flen >= 3) { return xarSwRenderExpr(alHead(alTail(alTail(f))), env, stbl) }; return "nil" }()
			return alCat(pad, func() any { if alTruthy(inMod) { return "static " }; return "" }(), "var ", vnm, " = ", vval, "\n\n")
		} else if alEqual(hn, "export") {
			return alCat(pad, "// export: ", xarSanitizeComment(stringJoin(xarExportNames(alTail(f), nil), ", "), nil), "\n\n")
		} else if alEqual(hn, "extern-c") {
			return xarSwIndentBlock(xarRenderExternC(f, env, "swift"), pad)
		} else if alEqual(hn, "export-c") {
			return xarSwIndentBlock(xarRenderExportC(f, env, "swift"), pad)
		} else if alEqual(hn, "import") {
			return xarSwRenderImport(alTail(f), lvl, stbl)
		} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
			return xarSwRenderModuleEnv(f, lvl, env, stbl, annotate, docmap, cpfx)
		} else if alTruthy(xarTraitFormP(f)) {
			return xarSwRenderTraitEnv(f, lvl, env, stbl)
		} else if alTruthy(xarImplFormP(f)) {
			return xarSwRenderImplEnv(f, lvl, inMod, env, stbl)
		} else {
			return xarSwRenderBareTop(f, lvl, inMod, idx, env, stbl)
		}
	} else {
		return xarSwRenderBareTop(f, lvl, inMod, idx, env, stbl)
	}
}

// Emit a bare top-level or module-level expression in Swift, wrapping inside `private static func` when inside a module enum.
// local
func xarSwRenderBareTop(f any, lvl int64, inMod bool, idx int64, env any, stbl any) string {
	if alTruthy(inMod) {
		pad := xarSwIndent(lvl)
		return alCat(pad, "private static func alInit", alStr(idx), "() {\n", xarSwRenderStmts([]any{f}, "void", alWrap((lvl + 1)), env, stbl, nil), pad, "}\n\n")
	} else {
		return xarSwRenderStmts([]any{f}, "void", lvl, env, stbl, nil)
	}
}

// Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Swift module enum.
// local
func xarSwIndentBlock(s string, pad string) string {
	if ((alLen(s) == 0) || (alLen(pad) == 0)) {
		return s
	} else {
		return alCat(pad, xarIndentCont(
			func() any { if (alAt(s, alWrap((alLen(s) - 1))) == 10) { return alSub(s, 0, alWrap((alLen(s) - 1))) }; return s }(),
			pad,
		), "\n")
	}
}

// Walk top-level or module forms in order, applying imports and prepending docblocks and optional `--annotate` lines.
// local
func xarSwRenderTopLoop(forms any, stbl any, annotate any, env any, docmap any, docPfx any, lvl int64, inMod bool, idx int64, acc any) string {
	if (forms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		isImp := (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import"))
		env2 := func() any { if alTruthy(isImp) { return xarSwEnvApplyImport(env, f, stbl) }; return env }()
		code := xarSwRenderTopForm(f, lvl, inMod, env, stbl, annotate, docmap, docPfx, idx)
		if (alTruthy(isImp) && (alLen(code) == 0)) {
			return xarSwRenderTopLoop(
				alTail(forms),
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				lvl,
				inMod,
				alWrap((idx + 1)),
				acc,
			)
		} else {
			pad := xarSwIndent(lvl)
			ann := func() any { if alTruthy(annotate) { return xarSwIndentBlock(xarAnnotateLine(f, "swift"), pad) }; return "" }()
			doc := xarSwIndentBlock(xarRenderDocblockFor(f, docmap, docPfx, idx, "swift"), pad)
			return xarSwRenderTopLoop(
				alTail(forms),
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				lvl,
				inMod,
				alWrap((idx + 1)),
				alCons(code, alCons(doc, alCons(ann, acc))),
			)
		}
	}
}

// Insert `key -> val` into nested prescan table `stbl[tbl]`.
// local
func xarSwPutIn(stbl any, tbl string, key string, val any) any {
	m0 := alGet(stbl, tbl)
	return alPut(stbl, tbl, alPut(func() any { if (m0 == nil) { return map[any]any{} }; return m0 }(), key, val))
}

// Collect rendered Swift member field names from a struct field list.
// local
func xarSwCollectFieldNames(fields any, kw any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		fsym, _, _ := xarSplitTypedItem(alHead(fields))
		return xarSwCollectFieldNames(alTail(fields), kw, alCons(xarSwMemberIdent(alStr(fsym), kw), acc))
	}
}

// Register Swift `<struct>-<field>` accessors and `<struct>-with-<field>` updaters in `stbl`.
// local
func xarSwPrescanStructFields(modPfx any, slow string, sname string, allFnms any, fields any, kw any, stbl any) any {
	if (!pairp(fields)) {
		return stbl
	} else {
		fsym, _, _ := xarSplitTypedItem(alHead(fields))
		flow := stringDowncase(alStr(fsym))
		fnm := xarSwMemberIdent(alStr(fsym), kw)
		akey := func() any { if (modPfx == nil) { return alCat(slow, "-", flow) }; return alCat(modPfx, "/", slow, "-", flow) }()
		ukey := func() any { if (modPfx == nil) { return alCat(slow, "-with-", flow) }; return alCat(modPfx, "/", slow, "-with-", flow) }()
		s1 := xarSwPutIn(stbl, "__sw_accs", akey, fnm)
		s2 := xarSwPutIn(s1, "__sw_upds", ukey, []any{modPfx, sname, allFnms, fnm})
		return xarSwPrescanStructFields(modPfx, slow, sname, allFnms, alTail(fields), kw, s2)
	}
}

// Register Swift ADT variant constructors (`(vec mod owner case-name is-zero-field owner-key)`) in `stbl`.
// local
func xarSwPrescanDataVariants(vs any, modPfx any, tname string, okey string, kw any, stbl any) any {
	if (!pairp(vs)) {
		return stbl
	} else {
		v := alHead(vs)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vlow := stringDowncase(vraw)
		vkey := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
		cname := xarSwMemberIdent(vraw, kw)
		isZero := ((!pairp(v)) || (alTail(v) == nil))
		s1 := xarSwPutIn(stbl, "__sw_adts", vkey, []any{modPfx, tname, cname, isZero, okey})
		return xarSwPrescanDataVariants(alTail(vs), modPfx, tname, okey, kw, s1)
	}
}

// Prescan structs, ADTs, and `-> bool` functions across top-level and inline module forms.
// local
func xarSwPrescanExtras(forms any, modPfx any, kw any, stbl any) any {
	if (forms == nil) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarSwPrescanExtras(rem, modPfx, kw, stbl)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				s1 := xarSwPrescanExtras(alTail(alTail(f)), stringDowncase(alStr(alHead(alTail(f)))), kw, stbl)
				return xarSwPrescanExtras(rem, modPfx, kw, s1)
			} else if ((flen >= 3) &&
				(alEqual(hn, "def") ||
					alEqual(hn, "defun") ||
					alEqual(hn, "def-") ||
					alEqual(hn, "defun-local")) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				hasRet, rawRet, _, _, _, _, _, _ := xarSplitDefunPartsEv(alTail(alTail(alTail(f))), nil)
				isB := alAnd(
					hasRet,
					func() any {
						return alAnd(
							symbolp(rawRet),
							func() any {
								return xarStrEq2(stringDowncase(alStr(rawRet)), "bool", "boolean")
							},
						)
					},
				)
				fkey := func() any { if (modPfx == nil) { return stringDowncase(fraw) }; return alCat(modPfx, "/", stringDowncase(fraw)) }()
				s1 := func() any { if alTruthy(isB) { return xarSwPutIn(stbl, "__sw_bfns", fkey, true) }; return stbl }()
				s2 := func() any { if alTruthy(hasRet) { return alPut(s1, alCat("__t15_ret_", fkey), rawRet) }; return s1 }()
				return xarSwPrescanExtras(rem, modPfx, kw, s2)
			} else if (alTruthy(xarStrEq2(hn, "struct", "defstruct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				slow := stringDowncase(sraw)
				menv := xarEnvWithMod(xarSwEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				sname := xarSwLookupPascal(sraw, menv, stbl, kw)
				fields := xarStructFieldsCtx(f, stbl, map[any]any{}, xarEnvToModCtx(menv))
				fnms := xarSwCollectFieldNames(fields, kw, nil)
				mkey := func() any { if (modPfx == nil) { return alCat("make-", slow) }; return alCat(modPfx, "/make-", slow) }()
				pkey := func() any { if (modPfx == nil) { return alCat(slow, "-p") }; return alCat(modPfx, "/", slow, "-p") }()
				s1 := xarSwPutIn(stbl, "__sw_ctors", mkey, []any{modPfx, sname, fnms})
				__th_1 := sname
				__th_2 := []any{modPfx, __th_1}
				__th_3 := xarSwPutIn(s1, "__sw_preds", pkey, __th_2)
				__th_4 := xarSwPrescanStructFields(modPfx, slow, sname, fnms, fields, kw, __th_3)
				return xarSwPrescanExtras(rem, modPfx, kw, __th_4)
			} else if (alEqual(hn, "data") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				menv := xarEnvWithMod(xarSwEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				tname := xarSwLookupPascal(traw, menv, stbl, kw)
				tlow := stringDowncase(traw)
				okey := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
				s1 := xarSwPrescanDataVariants(alTail(alTail(f)), modPfx, tname, okey, kw, stbl)
				return xarSwPrescanExtras(rem, modPfx, kw, s1)
			} else {
				return xarSwPrescanExtras(rem, modPfx, kw, stbl)
			}
		}
	}
}

// Emit the Swift header banner comment with function/struct/effect counts.
// local
func xarSwRenderBanner(stats any) string {
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	eff := xarFormatEffects(stats)
	effLine := func() any { if (eff == nil) { return "" }; return alCat("// effects: ", eff, "\n") }()
	return alCat("// Generated by alien-render --lang swift\n", "// [Alien pure view (swift) | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n", effLine, "\n")
}

// Full Swift rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
func xarRenderSwiftProgramFull(forms0 any, annotate any, cases any, docs any) (any, any, any, any, any) {
	r := func() any {
		// with-arena
		forms, info := xarT11Prepare(forms0, "swift")
		stats := xarPrescanWithCases(forms, cases)
		kw := xarSwBuildMangle(forms, alAt(stats, 7))
		stbl0 := xarT11Stbl(xarFixPascalCollisions(alPut(alAt(stats, 7), "__kw_swift", kw)), info, "swift")
		stbl := xarSwPrescanExtras(forms, nil, kw, stbl0)
		env0 := xarSwEnvSeedTopDefs(forms, xarSwEnvEmpty(stbl), stbl)
		banner := xarSwRenderBanner(stats)
		body := xarSwRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0, nil, 0, nil)
		out := xarGoFixUtf8(alCat(banner, xarT18SwiftPrelude(body), xarT21SwiftPrelude(body), body))
		return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

