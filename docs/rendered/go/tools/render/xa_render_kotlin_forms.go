// [Alien pure view (go) | 99 fns, 0 structs | 0 effectful]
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

// Remove one layer of wrapping parentheses around a Kotlin condition string when safe (string-aware balanced check).
// local
func xarKtStripOuterParens(s string) string {
	if alTruthy(xarBalancedWrapP(s, 40, 41)) {
		return alSub(s, 1, alWrap((alLen(s) - 1)))
	} else {
		return s
	}
}

// Emit a rendered Kotlin expression as a `return` statement, a tail expression (in `run`/lambda), or a bare statement.
// local
func xarKtEmitRetStr(s string, mode string, lvl int64) string {
	pad := xarKtIndent(lvl)
	s2 := xarIndentCont(s, pad)
	if (alEqual(mode, "void") || alEqual(mode, "expr") || alEqual(mode, "expr-typed")) {
		return alCat(pad, s2, "\n")
	} else {
		return alCat(pad, "return ", s2, "\n")
	}
}

// Emit a fallback statement for empty return/expression blocks, or empty text in void mode.
// local
func xarKtEmitPass(mode string, lvl int64) string {
	if alEqual(mode, "void") {
		return ""
	} else if alEqual(mode, "expr") {
		return alCat(xarKtIndent(lvl), "null\n")
	} else if (alEqual(mode, "ret-typed") || alEqual(mode, "expr-typed")) {
		return alCat(xarKtIndent(lvl), "error(\"non-exhaustive\")\n")
	} else {
		return alCat(xarKtIndent(lvl), "return null\n")
	}
}

// Format a single Kotlin local `val` or mutable `var` binding line, emitting a bare expression for `_` discards.
// local
func xarKtEmitLetLine(nm string, rstr string, tyS any, isMut bool, isU bool, pad string) string {
	r2 := xarIndentCont(rstr, pad)
	kw := func() any { if alTruthy(isMut) { return "var " }; return "val " }()
	ucmt := func() any { if alTruthy(isU) { return " // !unique" }; return "" }()
	if alEqual(nm, "_") {
		return alCat(pad, r2, ucmt, "\n")
	} else if (!(tyS == nil)) {
		return alCat(pad, kw, nm, ": ", tyS, " = ", r2, ucmt, "\n")
	} else {
		return alCat(pad, kw, nm, " = ", r2, ucmt, "\n")
	}
}

// Evaluate parallel `let`/`par-let` RHS expressions in the outer scope before allocating fresh Kotlin names.
// local
func xarKtLetPrepLoop(bnds any, body any, outerEnv any, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return reverse(acc), env, stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarKtRenderExpr(rhs, outerEnv, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		nm, env2 := xarKtEnvAllocWild(sym, env)
		tyS := func() any { if alTruthy(hasTy) { return xarKtRenderType(ty, xarEnvKw(env), outerEnv, stbl) }; return nil }()
		isMut := xarSkSymMutP(sym, body, "__kt_muts", stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		isStr := alAnd(
			(!(alEqual(nm, "_"))),
			func() any {
				return func() any { if stringp(tyS) { return xarKtIsStringTyP(tyS) }; return xarKtStrExprP(rhs, outerEnv, stbl) }()
			},
		)
		stbl2 := xarT15SkBindVarTy(
			func() any { if alTruthy(isStr) { return xarKtPutIn(stbl, "__kt_lstrs", nm, true) }; return stbl }(),
			sym,
			hasTy,
			ty,
			rhs,
		)
		return xarKtLetPrepLoop(
			alTail(bnds),
			body,
			outerEnv,
			env2,
			stbl2,
			alCons([]any{nm, rstr, tyS, isMut, isU}, acc),
		)
	}
}

// Emit prepared Kotlin `val`/`var` declarations at the requested indentation level.
// local
func xarKtEmitLetBnds(pbnds any, lvl int64, acc any) string {
	if (pbnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		b := alHead(pbnds)
		line := xarKtEmitLetLine(alAt(b, 0), alAt(b, 1), alAt(b, 2), alAt(b, 3), alAt(b, 4), xarKtIndent(lvl))
		return xarKtEmitLetBnds(alTail(pbnds), lvl, alCons(line, acc))
	}
}

// Emit sequential `let*` bindings in Kotlin, extending lexical scope and string-type tracking after each binding.
// local
func xarKtLetstarEmitLoop(bnds any, body any, lvl int64, env any, stbl any, acc any) (any, any, any) {
	if (bnds == nil) {
		return env, stbl, bytesConcat(reverse(acc))
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		rstr := xarKtRenderExpr(rhs, env, stbl)
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		tyS := func() any { if alTruthy(hasTy) { return xarKtRenderType(ty, xarEnvKw(env), env, stbl) }; return nil }()
		isMut := xarSkSymMutP(sym, alCons(alTail(bnds), body), "__kt_muts", stbl)
		isU := alAnd(hasTy, func() any { return xarTyIsUniqueP(ty) })
		nm, env2 := xarKtEnvAllocWild(sym, env)
		isStr := alAnd(
			(!(alEqual(nm, "_"))),
			func() any {
				return func() any { if stringp(tyS) { return xarKtIsStringTyP(tyS) }; return xarKtStrExprP(rhs, env, stbl) }()
			},
		)
		stbl2 := xarT15SkBindVarTy(
			func() any { if alTruthy(isStr) { return xarKtPutIn(stbl, "__kt_lstrs", nm, true) }; return stbl }(),
			sym,
			hasTy,
			ty,
			rhs,
		)
		line := xarKtEmitLetLine(nm, rstr, tyS, isMut, isU, xarKtIndent(lvl))
		return xarKtLetstarEmitLoop(alTail(bnds), body, lvl, env2, stbl2, alCons(line, acc))
	}
}

// Check whether any `mv-let`/`bind` target symbol is mutated by `setq` inside `body`.
// local
func xarKtMvletAnyMutP(vars any, body any, stbl any) bool {
	if (vars == nil) {
		return nil
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		if alTruthy(xarSkSymMutP(sym, body, "__kt_muts", stbl)) {
			return true
		} else {
			return xarKtMvletAnyMutP(alTail(vars), body, stbl)
		}
	}
}

// Allocate Kotlin destructuring target variable names for `mv-let`/`bind`.
// local
func xarKtMvletBindLoop(vars any, env any, acc any) (any, any) {
	if (vars == nil) {
		return reverse(acc), env
	} else {
		sym, _, _ := xarSplitLetLhs(alHead(vars))
		nm, env2 := xarKtEnvAllocWild(sym, env)
		return xarKtMvletBindLoop(alTail(vars), env2, alCons(nm, acc))
	}
}

// Emit a Kotlin destructuring `val (a, b) = ...` (or `var` when mutated) declaration for `mv-let`/`bind`.
// local
func xarKtEmitMvlet(vars any, prod any, body any, lvl int64, env any, stbl any) (any, any) {
	pad := xarKtIndent(lvl)
	if ((vars == nil) || (!alTruthy(xarProperListP(vars)))) {
		return env, xarKtEmitRetStr(xarKtRenderExpr(prod, env, stbl), "void", lvl)
	} else {
		nms, env2 := xarKtMvletBindLoop(vars, env, nil)
		rhs := xarIndentCont(xarKtRenderExpr(prod, env, stbl), pad)
		kw := func() any { if alTruthy(xarKtMvletAnyMutP(vars, body, stbl)) { return "var " }; return "val " }()
		lhs := func() any { if (alTail(nms) == nil) { return alHead(nms) }; return alCat("(", stringJoin(nms, ", "), ")") }()
		return env2, alCat(pad, kw, lhs, " = ", rhs, "\n")
	}
}

// Tail-recursively render arbitrarily deep nested Kotlin `if`/`when` statements in O(1) stack and O(N) time.
// local
func xarKtIfcondLoop(work any, mode string, env any, stbl any, acc any) string {
	if (work == nil) {
		return bytesConcat(reverse(acc))
	} else {
		fr := alHead(work)
		rem := alTail(work)
		tag := alAt(fr, 0)
		if alEq(tag, alSym("raw")) {
			return xarKtIfcondLoop(rem, mode, env, stbl, alCons(alAt(fr, 1), acc))
		} else if alEq(tag, alSym("stmts")) {
			return xarKtIfcondLoop(
				rem,
				mode,
				env,
				stbl,
				alCons(xarKtRenderStmts(alAt(fr, 1), mode, alAt(fr, 2), env, stbl, nil), acc),
			)
		} else if alEq(tag, alSym("stmt")) {
			e := alAt(fr, 1)
			lvl := alAt(fr, 2)
			ip := xarIfParts(e)
			if (!(ip == nil)) {
				return xarKtIfcondLoop(
					alCons([]any{alSym("if-chain"), alAt(ip, 0), alAt(ip, 1), alAt(ip, 2), lvl, true}, rem),
					mode,
					env,
					stbl,
					acc,
				)
			} else if (pairp(e) && symbolp(alHead(e)) && alEq(alHead(e), alSym("cond"))) {
				pad := xarKtIndent(lvl)
				return xarKtIfcondLoop(
					alCons([]any{alSym("cond-br"), alTail(e), alWrap((lvl + 1)), nil}, alCons([]any{alSym("raw"), alCat(pad, "}\n")}, rem)),
					mode,
					env,
					stbl,
					alCons(alCat(pad, "when {\n"), acc),
				)
			} else {
				return xarKtIfcondLoop(
					rem,
					mode,
					env,
					stbl,
					alCons(xarKtRenderStmts([]any{e}, mode, lvl, env, stbl, nil), acc),
				)
			}
		} else if alEq(tag, alSym("if-chain")) {
			tst := alAt(fr, 1)
			thn := alAt(fr, 2)
			els := alAt(fr, 3)
			lvl := alAt(fr, 4)
			isFirst := alAt(fr, 5)
			pad := xarKtIndent(lvl)
			cstr := xarIndentCont(xarKtStripOuterParens(xarKtRenderCond(tst, env, stbl)), pad)
			hdr := alCat(pad, func() any { if alTruthy(isFirst) { return "if (" }; return "} else if (" }(), cstr, ") {\n")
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
			return xarKtIfcondLoop(
				alCons([]any{alSym("stmt"), thn, alWrap((lvl + 1))}, after),
				mode,
				env,
				stbl,
				alCons(hdr, acc),
			)
		} else {
			clauses := alAt(fr, 1)
			lvl := alAt(fr, 2)
			hasDef := alAt(fr, 3)
			if (!pairp(clauses)) {
				acc2 := func() any {
					if (alTruthy(hasDef) || alEqual(mode, "void")) {
						return acc
					} else {
						pad := xarKtIndent(lvl)
						return alCons(alCat(pad, "else -> {\n", xarKtEmitPass(mode, alWrap((lvl + 1))), pad, "}\n"), acc)
					}
				}()
				return xarKtIfcondLoop(rem, mode, env, stbl, acc2)
			} else {
				cl := alHead(clauses)
				crem := alTail(clauses)
				if (!pairp(cl)) {
					return xarKtIfcondLoop(alCons([]any{alSym("cond-br"), crem, lvl, hasDef}, rem), mode, env, stbl, acc)
				} else {
					tst := alHead(cl)
					body := func() any { if (alTail(cl) == nil) { return []any{tst} }; return alTail(cl) }()
					isElse := ((alEq(tst, true) && (alGet(xarEnvRmap(env), "t") == nil)) ||
						(pairp(tst) && alEq(alHead(tst), alSym("quote")) && alEq(alHead(alTail(tst)), true)))
					pad := xarKtIndent(lvl)
					lhs := func() any { if alTruthy(isElse) { return "else" }; return xarIndentCont(xarKtRenderCond(tst, env, stbl), pad) }()
					nextBr := []any{
						alSym("cond-br"),
						func() any { if alTruthy(isElse) { return nil }; return crem }(),
						lvl,
						alOr(hasDef, func() any { return isElse }),
					}
					return xarKtIfcondLoop(
						xarIfcondPushBody(
							body,
							alWrap((lvl + 1)),
							alCons([]any{alSym("raw"), alCat(pad, "}\n")}, alCons(nextBr, rem)),
						),
						mode,
						env,
						stbl,
						alCons(alCat(pad, lhs, " -> {\n"), acc),
					)
				}
			}
		}
	}
}

// Render nested `(if ...)` trees as flat Kotlin `if (...) { ... } else if (...) { ... } else { ... }` chains.
// local
func xarKtRenderIfChain(tst any, thn any, els any, mode string, lvl int64, env any, stbl any, isFirst bool, acc any) string {
	return xarKtIfcondLoop(
		[]any{[]any{alSym("if-chain"), tst, thn, els, lvl, isFirst}},
		mode,
		env,
		stbl,
		acc,
	)
}

// Render `(cond ...)` as an idiomatic Kotlin `when { ... }` block in O(1) stack and O(N) time.
// local
func xarKtRenderCondStmt(clauses any, mode string, lvl int64, env any, stbl any) string {
	pad := xarKtIndent(lvl)
	return xarKtIfcondLoop(
		[]any{
			[]any{alSym("cond-br"), clauses, alWrap((lvl + 1)), nil},
			[]any{alSym("raw"), alCat(pad, "}\n")},
		},
		mode,
		env,
		stbl,
		[]any{alCat(pad, "when {\n")},
	)
}

// Render a list of `(case ...)` datum keys as comma-separated Kotlin `when` branch keys.
// local
func xarKtCaseKeysList(ks any, acc any) string {
	if (!pairp(ks)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarKtCaseKeysList(alTail(ks), alCons(xarKtRenderQuote(alHead(ks)), acc))
	}
}

// Emit Kotlin `when (key)` arms for `(case ...)`, adding `else ->` when needed in value-returning modes.
// local
func xarKtRenderCaseClauses(clauses any, mode string, lvl int64, env any, stbl any, hasDef bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarKtIndent(lvl)
		acc2 := func() any { if (alTruthy(hasDef) || alEqual(mode, "void")) { return acc }; return alCons(alCat(pad, "else -> {\n", xarKtEmitPass(mode, alWrap((lvl + 1))), pad, "}\n"), acc) }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarKtRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc)
		} else {
			kpat := alHead(cl)
			body := func() any { if (alTail(cl) == nil) { return []any{nil} }; return alTail(cl) }()
			isElse := xarCaseDefaultP(kpat)
			pad := xarKtIndent(lvl)
			keys := func() any { if alTruthy(isElse) { return nil }; return xarCaseKeys(kpat) }()
			if ((!alTruthy(isElse)) && (keys == nil)) {
				return xarKtRenderCaseClauses(rem, mode, lvl, env, stbl, hasDef, acc)
			} else if (alTruthy(isElse) && alTruthy(hasDef)) {
				return xarKtRenderCaseClauses(nil, mode, lvl, env, stbl, hasDef, acc)
			} else {
				lhs := func() any { if alTruthy(isElse) { return "else" }; return xarKtCaseKeysList(keys, nil) }()
				bstr := xarKtRenderStmts(body, mode, alWrap((lvl + 1)), env, stbl, nil)
				return xarKtRenderCaseClauses(
					func() any { if alTruthy(isElse) { return nil }; return rem }(),
					mode,
					lvl,
					env,
					stbl,
					alOr(hasDef, func() any { return isElse }),
					alCons(alCat(pad, lhs, " -> {\n", bstr, pad, "}\n"), acc),
				)
			}
		}
	}
}

// Render `(case key ...)` as a native Kotlin `when (key) { ... }` statement.
// local
func xarKtRenderCaseStmt(key any, clauses any, mode string, lvl int64, env any, stbl any) string {
	pad := xarKtIndent(lvl)
	kstr := xarIndentCont(xarKtRenderExpr(key, env, stbl), pad)
	return alCat(pad, "when (", kstr, ") {\n", xarKtRenderCaseClauses(clauses, mode, alWrap((lvl + 1)), env, stbl, nil, nil), pad, "}\n")
}

// Test whether a pattern symbol is a plain variable/wildcard binder (not `nil`, `t`, or an ADT constructor).
// local
func xarKtPlainVarPatP(p any, env any, stbl any) bool {
	return (symbolp(p) &&
		alTruthy(func() any {
			nm := alStr(p)
			return ((!(alEqual(nm, "nil"))) &&
				(!(alEqual(nm, "t"))) &&
				(xarSwPrescanLookup("__kt_adts", nm, env, stbl) == nil))
		}()))
}

// Check whether a single pattern can be used directly as a Kotlin `when (expr)` subject branch (no nested conditions).
// local
func xarKtWhenSubjPatP(pat any, env any, stbl any) bool {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return true
	} else if symbolp(pat) {
		return true
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return true
	} else if (symbolp(alHead(pat)) &&
		alTruthy(xarProperListP(alTail(pat))) &&
		(!(xarSwPrescanLookup("__kt_adts", alStr(alHead(pat)), env, stbl) == nil))) {
		return xarAllP(
			alTail(pat),
			func(p any) any {
				return xarKtPlainVarPatP(p, env, stbl)
			},
		)
	} else {
		return nil
	}
}

// Record unguarded ADT variants covered by one pattern (including `or` alternatives) using bare lowercase names.
// local
func xarKtCollectPatAdt(pat any, env any, stbl any, ownerKey any, seen any) any {
	if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		return xarKtCollectPatAdtList(alTail(pat), env, stbl, ownerKey, seen)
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
						return xarKtPlainVarPatP(a, env, stbl)
					},
				))) {
				return alStr(alHead(pat))
			} else {
				return nil
			}
		}()
		vinfo := func() any { if (vraw == nil) { return nil }; return xarSwPrescanLookup("__kt_adts", vraw, env, stbl) }()
		if (vinfo == nil) {
			return alValues(ownerKey, seen)
		} else {
			ok2 := func() any { if (ownerKey == nil) { return alAt(vinfo, 6) }; return ownerKey }()
			if (!(alEqual(ok2, alAt(vinfo, 6)))) {
				return alValues(ownerKey, seen)
			} else {
				_, mem := xarResolveModSym(vraw, nil, env, stbl)
				bare := func() any { if (mem == nil) { return vraw }; return mem }()
				return alValues(ok2, alPut(seen, stringDowncase(bare), true))
			}
		}
	}
}

// Fold `xar-kt-collect-pat-adt` across the alternatives of an unguarded `(or ...)` pattern.
// local
func xarKtCollectPatAdtList(pats any, env any, stbl any, ownerKey any, seen any) (any, any) {
	if (!pairp(pats)) {
		return ownerKey, seen
	} else {
		ok2, seen2 := xarKtCollectPatAdt(alHead(pats), env, stbl, ownerKey, seen)
		return xarKtCollectPatAdtList(alTail(pats), env, stbl, ok2, seen2)
	}
}

// Collect unguarded ADT variant names covered by a `(match ...)` clause list to detect exhaustiveness.
// local
func xarKtCollectAdtCovered(clauses any, env any, stbl any, ownerKey any, seen any) (any, any) {
	if (!pairp(clauses)) {
		return ownerKey, seen
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarKtCollectAdtCovered(alTail(clauses), env, stbl, ownerKey, seen)
		} else {
			pat, hasG, _, _ := xarSplitMatchClause(cl)
			if alTruthy(hasG) {
				return xarKtCollectAdtCovered(alTail(clauses), env, stbl, ownerKey, seen)
			} else {
				ok2, seen2 := xarKtCollectPatAdt(pat, env, stbl, ownerKey, seen)
				return xarKtCollectAdtCovered(alTail(clauses), env, stbl, ok2, seen2)
			}
		}
	}
}

// Check whether all variants of the matched ADT are unconditionally covered (so no `else ->` is needed).
// local
func xarKtAdtExhaustiveP(clauses any, env any, stbl any) bool {
	okey, seen := xarKtCollectAdtCovered(clauses, env, stbl, nil, map[any]any{})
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

// Extract a canonical deduplication key for a Kotlin `when (expr)` branch head (or nil if wildcard/default).
// local
func xarKtPatHeadKey(pat any, env any, stbl any) any {
	vraw := func() any {
		if symbolp(pat) {
			return alStr(pat)
		} else if (pairp(pat) && symbolp(alHead(pat))) {
			return alStr(alHead(pat))
		} else {
			return nil
		}
	}()
	vinfo := func() any { if (vraw == nil) { return nil }; return xarSwPrescanLookup("__kt_adts", vraw, env, stbl) }()
	if (vinfo == nil) {
		return nil
	} else {
		return alCat("adt:", alAt(vinfo, 6), ":", alAt(vinfo, 2))
	}
}

// Verify that all `match` clauses are unguarded, subject-compatible, and have distinct ADT branch heads.
// local
func xarKtWhenSubjOkP(clauses any, env any, stbl any, seen any) bool {
	if (clauses == nil) {
		return true
	} else if (!pairp(clauses)) {
		return nil
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarKtWhenSubjOkP(alTail(clauses), env, stbl, seen)
		} else {
			pat, hasG, _, _ := xarSplitMatchClause(cl)
			if (alTruthy(hasG) || (!(alTruthy(xarKtWhenSubjPatP(pat, env, stbl))))) {
				return nil
			} else {
				hk := xarKtPatHeadKey(pat, env, stbl)
				if (hk == nil) {
					return xarKtWhenSubjOkP(alTail(clauses), env, stbl, seen)
				} else if alHas(seen, hk) {
					return nil
				} else {
					return xarKtWhenSubjOkP(alTail(clauses), env, stbl, alPut(seen, hk, true))
				}
			}
		}
	}
}

// Collect Kotlin `val x = scrut.field` bindings for an ADT or struct pattern's positional arguments.
// local
func xarKtPatFieldBinds(fnames any, pats any, access string, env any, stbl any, acc any) any {
	if ((!pairp(fnames)) || (!pairp(pats))) {
		return acc
	} else {
		return xarKtPatFieldBinds(
			alTail(fnames),
			alTail(pats),
			access,
			env,
			stbl,
			xarKtPatBinds(alHead(pats), alCat(access, ".", alHead(fnames)), env, stbl, acc),
		)
	}
}

// Collect indexed element bindings for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
func xarKtPatIdxBinds(pats any, idx int64, access string, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return acc
	} else {
		return xarKtPatIdxBinds(
			alTail(pats),
			alWrap((idx + 1)),
			access,
			env,
			stbl,
			xarKtPatBinds(alHead(pats), alCat(access, "[", alStr(idx), "]"), env, stbl, acc),
		)
	}
}

// Collect `(sym . access-expr)` bindings from any Alien `match` pattern for Kotlin.
// local
func xarKtPatBinds(pat any, access string, env any, stbl any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			(!(xarSwPrescanLookup("__kt_adts", nm, env, stbl) == nil))) {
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
		return xarKtPatBinds(
			alHead(alTail(alTail(pat))),
			alCat(access, ".second"),
			env,
			stbl,
			xarKtPatBinds(alHead(alTail(pat)), alCat(access, ".first"), env, stbl, acc),
		)
	} else if (symbolp(alHead(pat)) && (alEq(alHead(pat), alSym("list")) || alEq(alHead(pat), alSym("vec")))) {
		return xarKtPatIdxBinds(alTail(pat), 0, access, env, stbl, acc)
	} else if symbolp(alHead(pat)) {
		vinfo := xarSwPrescanLookup("__kt_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			return xarKtPatFieldBinds(alAt(vinfo, 5), alTail(pat), access, env, stbl, acc)
		} else if alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl)) {
			fnms := xarKtCollectFieldNames(xarStblGetFieldsIn(alStr(alHead(pat)), env, stbl), xarEnvKw(env), nil)
			return xarKtPatFieldBinds(fnms, alTail(pat), access, env, stbl, acc)
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Emit Kotlin `val x = expr` statements for collected pattern bindings.
// local
func xarKtEmitPatBinds(bnds any, lvl int64, env any, acc any) (any, any) {
	if (bnds == nil) {
		return env, bytesConcat(reverse(acc))
	} else {
		nm, env2 := xarKtEnvAllocWild(alHead(alHead(bnds)), env)
		line := func() any { if alEqual(nm, "_") { return "" }; return alCat(xarKtIndent(lvl), "val ", nm, " = ", alTail(alHead(bnds)), "\n") }()
		return xarKtEmitPatBinds(alTail(bnds), lvl, env2, alCons(line, acc))
	}
}

// Render the Kotlin `when (scrut)` branch header (`is Foo.Bar`, literal, or `else`) for a subject-compatible pattern.
// local
func xarKtWhenSubjLhs(pat any, env any, stbl any, isAdt bool) string {
	kw := xarEnvKw(env)
	if (pat == nil) {
		return "null"
	} else if alEq(pat, true) {
		if alTruthy(isAdt) {
			return "else"
		} else {
			return "true"
		}
	} else if (numberp(pat) || f64p(pat) || stringp(pat)) {
		return xarKtRenderExpr(pat, env, stbl)
	} else if symbolp(pat) {
		nm := alStr(pat)
		vinfo := xarSwPrescanLookup("__kt_adts", nm, env, stbl)
		if (!(vinfo == nil)) {
			return alCat("is ", xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2))
		} else if alEqual(nm, "nil") {
			return "null"
		} else if alEqual(nm, "t") {
			if alTruthy(isAdt) {
				return "else"
			} else {
				return "true"
			}
		} else {
			return "else"
		}
	} else if (pairp(pat) && symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return xarKtRenderQuote(alHead(alTail(pat)))
	} else if (pairp(pat) && symbolp(alHead(pat))) {
		vinfo := xarSwPrescanLookup("__kt_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			return alCat("is ", xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2))
		} else {
			return "else"
		}
	} else {
		return "else"
	}
}

// Emit Kotlin `when (scrut)` branches for unguarded distinct ADT/literal `(match ...)` clauses.
// local
func xarKtRenderMatchSubjClauses(scrut string, clauses any, mode string, lvl int64, env any, stbl any, isAdt bool, isExh bool, hasDef bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarKtIndent(lvl)
		acc2 := func() any { if (alTruthy(hasDef) || alTruthy(isExh) || alEqual(mode, "void")) { return acc }; return alCons(alCat(pad, "else -> {\n", xarKtEmitPass(mode, alWrap((lvl + 1))), pad, "}\n"), acc) }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarKtRenderMatchSubjClauses(scrut, rem, mode, lvl, env, stbl, isAdt, isExh, hasDef, acc)
		} else {
			pat, _, _, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			pad := xarKtIndent(lvl)
			lhs := xarKtWhenSubjLhs(pat, env, stbl, isAdt)
			isElse := alEqual(lhs, "else")
			bnds := reverse(xarKtPatBinds(pat, scrut, env, stbl, nil))
			env2, bs := xarKtEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
			bstr := xarKtRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, nil)
			return xarKtRenderMatchSubjClauses(
				scrut,
				func() any { if alTruthy(isElse) { return nil }; return rem }(),
				mode,
				lvl,
				env,
				stbl,
				isAdt,
				isExh,
				alOr(hasDef, func() any { return isElse }),
				alCons(alCat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc),
			)
		}
	}
}

// Conjoin non-trivial Kotlin boolean predicates with ` && `, collapsing to `"true"` when empty.
// local
func xarKtJoinConds(cs any) string {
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

// Build element sub-pattern predicates for `(list ...)` / `(vec ...)` patterns in Kotlin.
// local
func xarKtPatIdxConds(pats any, idx int64, scrut string, env any, stbl any, acc any) any {
	if (!pairp(pats)) {
		return reverse(acc)
	} else {
		c := xarKtPatCond(alHead(pats), alCat(scrut, "[", alStr(idx), "]"), env, stbl)
		return xarKtPatIdxConds(
			alTail(pats),
			alWrap((idx + 1)),
			scrut,
			env,
			stbl,
			func() any { if alEqual(c, "true") { return acc }; return alCons(c, acc) }(),
		)
	}
}

// Build field sub-pattern predicates for ADT or struct patterns in Kotlin.
// local
func xarKtPatFieldConds(fnames any, pats any, scrut string, env any, stbl any, acc any) any {
	if ((!pairp(fnames)) || (!pairp(pats))) {
		return reverse(acc)
	} else {
		c := xarKtPatCond(alHead(pats), alCat(scrut, ".", alHead(fnames)), env, stbl)
		return xarKtPatFieldConds(
			alTail(fnames),
			alTail(pats),
			scrut,
			env,
			stbl,
			func() any { if alEqual(c, "true") { return acc }; return alCons(c, acc) }(),
		)
	}
}

// Compile any Alien `match` pattern (including nested sub-patterns) to a Kotlin boolean predicate over `scrut`.
// local
func xarKtPatCond(pat any, scrut string, env any, stbl any) string {
	kw := xarEnvKw(env)
	if (pat == nil) {
		return alCat(scrut, " == null")
	} else if alEq(pat, true) {
		return alCat(scrut, " == true")
	} else if (numberp(pat) || f64p(pat) || stringp(pat)) {
		return alCat(scrut, " == ", xarKtRenderExpr(pat, env, stbl))
	} else if symbolp(pat) {
		nm := alStr(pat)
		vinfo := xarSwPrescanLookup("__kt_adts", nm, env, stbl)
		if (!(vinfo == nil)) {
			return alCat(scrut, " is ", xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2))
		} else if alEqual(nm, "nil") {
			return alCat(scrut, " == null")
		} else if alEqual(nm, "t") {
			return alCat(scrut, " == true")
		} else {
			return "true"
		}
	} else if (!pairp(pat)) {
		return "true"
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return alCat(scrut, " == ", xarKtRenderQuote(alHead(alTail(pat))))
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("or"))) {
		return alCat("(", stringJoin(
			xarMapList(
				xarProperPrefix(alTail(pat)),
				func(p any) any {
					return xarKtPatCond(p, scrut, env, stbl)
				},
			),
			" || ",
		), ")")
	} else if (symbolp(alHead(pat)) &&
		alEq(alHead(pat), alSym("cons")) &&
		(xarProperListLen(alTail(pat)) == 2)) {
		return xarKtJoinConds(
			[]any{
				alCat(scrut, " is Pair<*, *>"),
				xarKtPatCond(alHead(alTail(pat)), alCat(scrut, ".first"), env, stbl),
				xarKtPatCond(alHead(alTail(alTail(pat))), alCat(scrut, ".second"), env, stbl),
			},
		)
	} else if (symbolp(alHead(pat)) && (alEq(alHead(pat), alSym("list")) || alEq(alHead(pat), alSym("vec")))) {
		return xarKtJoinConds(alCons(alCat(scrut, " is List<*> && ", scrut, ".size == ", alStr(xarProperListLen(alTail(pat)))), xarKtPatIdxConds(alTail(pat), 0, scrut, env, stbl, nil)))
	} else if symbolp(alHead(pat)) {
		vinfo := xarSwPrescanLookup("__kt_adts", alStr(alHead(pat)), env, stbl)
		if (!(vinfo == nil)) {
			return xarKtJoinConds(alCons(alCat(scrut, " is ", xarKtQualType(alAt(vinfo, 0), alAt(vinfo, 1), env, kw), ".", alAt(vinfo, 2)), xarKtPatFieldConds(alAt(vinfo, 5), alTail(pat), scrut, env, stbl, nil)))
		} else if alTruthy(xarStblHasInP(alStr(alHead(pat)), env, stbl)) {
			fnms := xarKtCollectFieldNames(xarStblGetFieldsIn(alStr(alHead(pat)), env, stbl), kw, nil)
			return xarKtJoinConds(alCons(alCat(scrut, " is ", xarKtLookupPascal(alStr(alHead(pat)), env, stbl, kw)), xarKtPatFieldConds(fnms, alTail(pat), scrut, env, stbl, nil)))
		} else {
			return "true"
		}
	} else {
		return "true"
	}
}

// Emit Kotlin subjectless `when { ... }` branches for guarded or complex `(match ...)` clauses.
// local
func xarKtRenderMatchWhenClauses(scrut string, clauses any, mode string, lvl int64, env any, stbl any, isAdt bool, hasDef bool, acc any) string {
	if (!pairp(clauses)) {
		pad := xarKtIndent(lvl)
		acc2 := func() any { if (alTruthy(hasDef) || alEqual(mode, "void")) { return acc }; return alCons(alCat(pad, "else -> {\n", xarKtEmitPass(mode, alWrap((lvl + 1))), pad, "}\n"), acc) }()
		return bytesConcat(reverse(acc2))
	} else {
		cl := alHead(clauses)
		rem := alTail(clauses)
		if (!pairp(cl)) {
			return xarKtRenderMatchWhenClauses(scrut, rem, mode, lvl, env, stbl, isAdt, hasDef, acc)
		} else {
			pat, hasG, guard, rawBody := xarSplitMatchClause(cl)
			body := func() any { if (rawBody == nil) { return []any{nil} }; return rawBody }()
			pad := xarKtIndent(lvl)
			isWild := alOr(
				alEq(pat, alSym("_")),
				func() any {
					return alAnd(isAdt, func() any { return alEq(pat, true) })
				},
			)
			cbase := func() any { if alTruthy(isWild) { return "true" }; return xarKtPatCond(pat, scrut, env, stbl) }()
			bnds := func() any { if alTruthy(isWild) { return nil }; return reverse(xarKtPatBinds(pat, scrut, env, stbl, nil)) }()
			isElse := ((!alTruthy(hasG)) && alEqual(cbase, "true"))
			genv := func() any { if alTruthy(hasG) { return xarSwGuardEnv(bnds, env) }; return env }()
			gstr := func() any { if alTruthy(hasG) { return xarKtRenderCond(guard, genv, stbl) }; return nil }()
			lhs := func() any {
				if alTruthy(isElse) {
					return "else"
				} else if (!alTruthy(hasG)) {
					return cbase
				} else if alEqual(cbase, "true") {
					return gstr
				} else {
					return alCat(cbase, " && ", gstr)
				}
			}()
			env2, bs := xarKtEmitPatBinds(bnds, alWrap((lvl + 1)), env, nil)
			bstr := xarKtRenderStmts(body, mode, alWrap((lvl + 1)), env2, stbl, nil)
			return xarKtRenderMatchWhenClauses(
				scrut,
				func() any { if alTruthy(isElse) { return nil }; return rem }(),
				mode,
				lvl,
				env,
				stbl,
				isAdt,
				alOr(hasDef, func() any { return isElse }),
				alCons(alCat(pad, lhs, " -> {\n", bs, bstr, pad, "}\n"), acc),
			)
		}
	}
}

// Check whether any pattern in `pats` binds a variable in Kotlin matching.
// local
func xarKtPatsAnyBindP(pats any, env any, stbl any) bool {
	if (!pairp(pats)) {
		return nil
	} else if alTruthy(xarKtPatHasBindP(alHead(pats), env, stbl)) {
		return true
	} else {
		return xarKtPatsAnyBindP(alTail(pats), env, stbl)
	}
}

// Return true when a Kotlin match pattern binds at least one variable (excluding wildcards, literals, and ADT constructors).
// local
func xarKtPatHasBindP(pat any, env any, stbl any) bool {
	if symbolp(pat) {
		nm := alStr(pat)
		return ((!(alEqual(nm, "_"))) &&
			(!(alEqual(nm, "nil"))) &&
			(!(alEqual(nm, "t"))) &&
			(xarSwPrescanLookup("__kt_adts", nm, env, stbl) == nil))
	} else if (!pairp(pat)) {
		return nil
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("quote"))) {
		return nil
	} else {
		return xarKtPatsAnyBindP(alTail(pat), env, stbl)
	}
}

// Prepend reversed elements of `xs` onto `acc` for tail-safe list concatenation.
// local
func xarKtRevPrepend(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xarKtRevPrepend(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Flatten expanded alternatives of a binding `(or ...)` pattern for Kotlin matching.
// local
func xarKtExpandOrAlts(alts any, env any, stbl any, acc any) any {
	if (!pairp(alts)) {
		return reverse(acc)
	} else {
		return xarKtExpandOrAlts(
			alTail(alts),
			env,
			stbl,
			xarKtRevPrepend(xarKtExpandBindingOrPat(alHead(alts), env, stbl), acc),
		)
	}
}

// Form `(cons h tc)` combinations across `tail-combos` for one head pattern `h`.
// local
func xarKtPatProdOne(h any, tailCombos any, acc any) any {
	if (tailCombos == nil) {
		return acc
	} else {
		return xarKtPatProdOne(h, alTail(tailCombos), alCons(alCons(h, alHead(tailCombos)), acc))
	}
}

// Compute the Cartesian product of head pattern choices and tail argument combinations.
// local
func xarKtPatProduct(heads any, tailCombos any, acc any) any {
	if (heads == nil) {
		return reverse(acc)
	} else {
		return xarKtPatProduct(alTail(heads), tailCombos, xarKtPatProdOne(alHead(heads), tailCombos, acc))
	}
}

// Expand each sub-pattern of a compound pattern into argument-list combinations.
// local
func xarKtExpandPatArgs(args any, env any, stbl any) any {
	if (!pairp(args)) {
		return []any{nil}
	} else {
		hs := xarKtExpandBindingOrPat(alHead(args), env, stbl)
		tcs := xarKtExpandPatArgs(alTail(args), env, stbl)
		if (pairp(hs) && (alTail(hs) == nil) && pairp(tcs) && (alTail(tcs) == nil)) {
			return []any{alCons(alHead(hs), alHead(tcs))}
		} else {
			return xarKtPatProduct(hs, tcs, nil)
		}
	}
}

// Expand binding `(or ...)` patterns into per-alternative patterns while keeping non-binding `or` compact.
// local
func xarKtExpandBindingOrPat(pat any, env any, stbl any) any {
	if ((!pairp(pat)) || (!symbolp(alHead(pat))) || alEq(alHead(pat), alSym("quote"))) {
		return []any{pat}
	} else if alEq(alHead(pat), alSym("or")) {
		if alTruthy(xarKtPatsAnyBindP(alTail(pat), env, stbl)) {
			return xarKtExpandOrAlts(alTail(pat), env, stbl, nil)
		} else {
			return []any{pat}
		}
	} else if (!(alTruthy(xarKtPatsAnyBindP(alTail(pat), env, stbl)))) {
		return []any{pat}
	} else {
		combos := xarKtExpandPatArgs(alTail(pat), env, stbl)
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
func xarKtPrependExpanded(pats any, tail any, acc any) any {
	if (pats == nil) {
		return acc
	} else {
		return xarKtPrependExpanded(alTail(pats), tail, alCons(alCons(alHead(pats), tail), acc))
	}
}

// Expand Kotlin match clauses containing binding `(or ...)` patterns into separate per-alternative clauses.
// local
func xarKtExpandMatchClauses(clauses any, env any, stbl any, acc any) any {
	if (!pairp(clauses)) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (!pairp(cl)) {
			return xarKtExpandMatchClauses(alTail(clauses), env, stbl, alCons(cl, acc))
		} else {
			pats := xarKtExpandBindingOrPat(alHead(cl), env, stbl)
			return xarKtExpandMatchClauses(alTail(clauses), env, stbl, xarKtPrependExpanded(pats, alTail(cl), acc))
		}
	}
}

// Render `(match scrut ...)` as Kotlin `when (scrut)` when unguarded/distinct or `when { ... }` otherwise.
// local
func xarKtRenderMatchStmt(scrut any, rawClauses any, mode string, lvl int64, env any, stbl any) string {
	clauses := xarKtExpandMatchClauses(rawClauses, env, stbl, nil)
	pad := xarKtIndent(lvl)
	sstr := xarIndentCont(xarKtRenderExpr(scrut, env, stbl), pad)
	isAdt := xarMatchAdtInP(clauses, env, stbl)
	isSimpleVar := symbolp(scrut)
	useSubj := xarKtWhenSubjOkP(clauses, env, stbl, map[any]any{})
	isExh := alAnd(isAdt, func() any { return xarKtAdtExhaustiveP(clauses, env, stbl) })
	if alTruthy(isSimpleVar) {
		if alTruthy(useSubj) {
			return alCat(pad, "when (", sstr, ") {\n", xarKtRenderMatchSubjClauses(
				sstr,
				clauses,
				mode,
				alWrap((lvl + 1)),
				env,
				stbl,
				isAdt,
				isExh,
				nil,
				nil,
			), pad, "}\n")
		} else {
			return alCat(pad, "when {\n", xarKtRenderMatchWhenClauses(sstr, clauses, mode, alWrap((lvl + 1)), env, stbl, isAdt, nil, nil), pad, "}\n")
		}
	} else {
		mv, env2 := xarKtEnvAlloc(alSym("__match"), env)
		if alTruthy(useSubj) {
			return alCat(pad, "val ", mv, " = ", sstr, "\n", pad, "when (", mv, ") {\n", xarKtRenderMatchSubjClauses(
				mv,
				clauses,
				mode,
				alWrap((lvl + 1)),
				env2,
				stbl,
				isAdt,
				isExh,
				nil,
				nil,
			), pad, "}\n")
		} else {
			return alCat(pad, "val ", mv, " = ", sstr, "\n", pad, "when {\n", xarKtRenderMatchWhenClauses(mv, clauses, mode, alWrap((lvl + 1)), env2, stbl, isAdt, nil, nil), pad, "}\n")
		}
	}
}

// Render `(recv-match ...)` in Kotlin via `alRecv()` / `alRecvTimeout(...)` followed by pattern matching.
// local
func xarKtRenderRecvMatchStmt(clauses any, mode string, lvl int64, env any, stbl any) string {
	pcls, hasAfter, toE, abody := xarSplitRecvClauses(clauses, nil)
	pad := xarKtIndent(lvl)
	if (!alTruthy(hasAfter)) {
		mv, env2 := xarKtEnvAlloc(alSym("__msg"), env)
		return alCat(pad, "val ", mv, " = alRecv() // recv-match\n", func() any { if (pcls == nil) { return xarKtEmitPass(mode, lvl) }; return xarKtRenderMatchStmt(alSym(mv), pcls, mode, lvl, env2, stbl) }())
	} else {
		mv, env2 := xarKtEnvAlloc(alSym("__msg"), env)
		tstr := xarKtRenderExpr(toE, env, stbl)
		astr := xarKtRenderStmts(abody, mode, alWrap((lvl + 1)), env2, stbl, nil)
		mstr := func() any { if (pcls == nil) { return xarKtEmitPass(mode, alWrap((lvl + 1))) }; return xarKtRenderMatchStmt(alSym(mv), pcls, mode, alWrap((lvl + 1)), env2, stbl) }()
		return alCat(pad, "val ", mv, " = alRecvTimeout(", tstr, ") // recv-match\n", pad, "if (", mv, " == null) {\n", astr, pad, "} else {\n", mstr, pad, "}\n")
	}
}

// Render a single tail, expression, or void Kotlin statement form.
// local
func xarKtRenderOneStmt(cur any, mode string, lvl int64, env any, stbl any, acc any) string {
	if (!(pairp(cur) && symbolp(alHead(cur)))) {
		return bytesConcat(reverse(alCons(xarKtEmitRetStr(xarKtRenderExpr(cur, env, stbl), mode, lvl), acc)))
	} else {
		hn := alStr(alHead(cur))
		args := alTail(cur)
		if alEqual(hn, "progn") {
			if (args == nil) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				return xarKtRenderStmts(args, mode, lvl, env, stbl, acc)
			}
		} else if alEqual(hn, "with-arena") {
			pad := xarKtIndent(lvl)
			return bytesConcat(
				reverse(
					alCons(alCat(pad, "// with-arena\n", xarKtRenderStmts(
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
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarKtRenderStmts(body, mode, lvl, env, stbl, acc)
				} else {
					pbnds, env2, stbl2 := xarKtLetPrepLoop(bnds, body, env, env, stbl, nil)
					cmt := func() any { if alEqual(hn, "par-let") { return alCat(xarKtIndent(lvl), "// par-let\n") }; return "" }()
					bstr := alCat(cmt, xarKtEmitLetBnds(pbnds, lvl, nil))
					return xarKtRenderStmts(body, mode, lvl, env2, stbl2, alCons(bstr, acc))
				}
			}
		} else if alEqual(hn, "let*") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				bnds := alHead(args)
				body := func() any { if (alTail(args) == nil) { return []any{nil} }; return alTail(args) }()
				if (!alTruthy(xarProperListP(bnds))) {
					return xarKtRenderStmts(body, mode, lvl, env, stbl, acc)
				} else {
					env2, stbl2, bstr := xarKtLetstarEmitLoop(bnds, body, lvl, env, stbl, nil)
					return xarKtRenderStmts(body, mode, lvl, env2, stbl2, alCons(bstr, acc))
				}
			}
		} else if alTruthy(xarStrEq2(hn, "mv-let", "bind")) {
			if (!(pairp(args) && pairp(alTail(args)))) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				body := func() any { if (alTail(alTail(args)) == nil) { return []any{nil} }; return alTail(alTail(args)) }()
				env2, bstr := xarKtEmitMvlet(alHead(args), alHead(alTail(args)), body, lvl, env, stbl)
				return xarKtRenderStmts(body, mode, lvl, env2, stbl, alCons(bstr, acc))
			}
		} else if (alEqual(hn, "if") && (xarProperListLen(args) >= 2)) {
			els := func() any { if pairp(alTail(alTail(args))) { return alHead(alTail(alTail(args))) }; return nil }()
			return bytesConcat(reverse(alCons(xarKtRenderIfChain(alHead(args), alHead(alTail(args)), els, mode, lvl, env, stbl, true, nil), acc)))
		} else if alEqual(hn, "cond") {
			return bytesConcat(reverse(alCons(xarKtRenderCondStmt(args, mode, lvl, env, stbl), acc)))
		} else if alEqual(hn, "->>") {
			return xarKtRenderStmts([]any{xarDesugarThread(args, env)}, mode, lvl, env, stbl, acc)
		} else if alEqual(hn, "case") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				return bytesConcat(reverse(alCons(xarKtRenderCaseStmt(alHead(args), alTail(args), mode, lvl, env, stbl), acc)))
			}
		} else if alEqual(hn, "match") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				return bytesConcat(reverse(alCons(xarKtRenderMatchStmt(alHead(args), alTail(args), mode, lvl, env, stbl), acc)))
			}
		} else if alEqual(hn, "recv-match") {
			return bytesConcat(reverse(alCons(xarKtRenderRecvMatchStmt(args, mode, lvl, env, stbl), acc)))
		} else if alEqual(hn, "error") {
			vals := xarKtRenderExprList(args, env, stbl, nil)
			return bytesConcat(reverse(alCons(alCat(xarKtIndent(lvl), "error(", alListHeadOr(vals, "\"error\""), ")\n"), acc)))
		} else if alEqual(hn, "setq") {
			if (!((xarProperListLen(args) == 2) && symbolp(alHead(args)))) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				pad := xarKtIndent(lvl)
				vnm := xarKtEnvLookup(alStr(alHead(args)), env, stbl)
				val := xarIndentCont(xarKtRenderExpr(alHead(alTail(args)), env, stbl), pad)
				tail := func() any { if alEqual(mode, "void") { return "" }; return xarKtEmitRetStr(vnm, mode, lvl) }()
				return bytesConcat(reverse(alCons(alCat(pad, vnm, " = ", val, "\n", tail), acc)))
			}
		} else if alEqual(hn, "while") {
			if (!pairp(args)) {
				return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
			} else {
				pad := xarKtIndent(lvl)
				cstr := xarIndentCont(xarKtRenderCond(alHead(args), env, stbl), pad)
				bstr := xarKtRenderStmts(alTail(args), "void", alWrap((lvl + 1)), env, stbl, nil)
				tail := func() any { if alEqual(mode, "void") { return "" }; return xarKtEmitRetStr("null", mode, lvl) }()
				return bytesConcat(reverse(alCons(alCat(pad, "while (", cstr, ") {\n", bstr, pad, "}\n", tail), acc)))
			}
		} else {
			es0 := xarKtRenderExpr(cur, env, stbl)
			es := func() any {
				if ((alEqual(mode, "ret-typed") || alEqual(mode, "expr-typed")) &&
					(!(stbl == nil)) &&
					alTruthy(alGet(stbl, "__kt_ret_long")) &&
					alTruthy(xarT15KtLenCallP(cur))) {
					return alCat(es0, ".toLong()")
				} else {
					return es0
				}
			}()
			return bytesConcat(reverse(alCons(xarKtEmitRetStr(es, mode, lvl), acc)))
		}
	}
}

// Render a sequence of Alien body forms into Kotlin statements in return, expression, or void mode.
func xarKtRenderStmts(stmts any, mode string, lvl int64, env any, stbl any, acc any) string {
	if (!pairp(stmts)) {
		return bytesConcat(reverse(alCons(xarKtEmitPass(mode, lvl), acc)))
	} else {
		cur := alHead(stmts)
		rem := alTail(stmts)
		if pairp(rem) {
			s1 := xarKtRenderOneStmt(cur, "void", lvl, env, stbl, nil)
			return xarKtRenderStmts(rem, mode, lvl, env, stbl, alCons(s1, acc))
		} else {
			return xarKtRenderOneStmt(cur, mode, lvl, env, stbl, acc)
		}
	}
}

// Allocate a Kotlin function parameter name, renaming bare `_` to a valid identifier (`_unused`) since Kotlin forbids `fun f(_: T)`.
// local
func xarKtAllocFnParam(sym any, env any) any {
	if (symbolp(sym) && (!(alEqual(alStr(sym), "_")))) {
		return xarKtEnvAlloc(sym, env)
	} else {
		return xarKtEnvAlloc(alSym("_unused"), env)
	}
}

// Bind function/lambda parameters into Kotlin scope, collecting names, types, `&rest` flag, refinements, and `!unique`.
// local
func xarKtBindParamsLoop(ps any, isMacro any, env any, stbl any, accN any, accT any, accP any, accU any) any {
	kw := xarEnvKw(env)
	if (ps == nil) {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	} else if (pairp(ps) && symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		if pairp(alTail(ps)) {
			sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(alTail(ps)))
			nm, env2 := xarKtAllocFnParam(sym, env)
			tys := func() any { if alTruthy(hasTy) { return xarKtRenderType(xarRestElemTy(ty, env, stbl), kw, env, stbl) }; return "Any?" }()
			np := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
			return alValues(reverse(alCons(nm, accN)), reverse(alCons(tys, accT)), true, reverse(np), reverse(accU), env2)
		} else {
			return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
		}
	} else if pairp(ps) {
		sym, hasTy, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
		nm, env2 := xarKtAllocFnParam(sym, env)
		tys := func() any { if alTruthy(hasTy) { return xarKtRenderType(xarT21BorErase(ty), kw, env, stbl) }; return "Any?" }()
		np := func() any { if alTruthy(hasPred) { return alCons(pred, accP) }; return accP }()
		nu := func() any { if (alTruthy(hasTy) && alTruthy(xarTyIsUniqueP(ty))) { return alCons(alCat(nm, ": ", alStr(ty)), accU) }; return accU }()
		return xarKtBindParamsLoop(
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
		nm, env2 := xarKtAllocFnParam(ps, env)
		return alValues(reverse(alCons(nm, accN)), reverse(alCons("Any?", accT)), isMacro, reverse(accP), reverse(accU), env2)
	} else {
		return alValues(reverse(accN), reverse(accT), nil, reverse(accP), reverse(accU), env)
	}
}

// Bind a parameter list in a fresh local used-set and merge bound names into the outer scope.
func xarKtBindParams(params any, isMacro any, env0 any, stbl any) (any, any, any, any, any, any) {
	topUsed := xarEnvUsed(env0)
	paramEnv0 := xarEnvWithUsed(env0, map[any]any{})
	pnames, ptypes, hasRest, preqs, uniqPs, env1Raw := xarKtBindParamsLoop(params, isMacro, paramEnv0, stbl, nil, nil, nil, nil)
	env1 := xarEnvWithUsed(env1Raw, xarMergeUsedLoop(mapKeys(xarEnvUsed(env1Raw)), topUsed))
	return pnames, ptypes, hasRest, preqs, uniqPs, env1
}

// Format Kotlin function parameter declarations (`a: Long`, or `vararg rest: T` for `&rest`).
// local
func xarKtFmtFnParams(pnames any, ptypes any, hasRest any, acc any) string {
	if (pnames == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		isLast := (alTail(pnames) == nil)
		entry := func() any { if (alTruthy(hasRest) && alTruthy(isLast)) { return alCat("vararg ", nm, ": ", ty) }; return alCat(nm, ": ", ty) }()
		return xarKtFmtFnParams(alTail(pnames), alTail(ptypes), hasRest, alCons(entry, acc))
	}
}

// Emit Kotlin `require(...)` or `check(...)` contract assertions at indentation `lvl`.
// local
func xarKtRenderContracts(exprs any, fnNm string, kind string, lvl int64, env any, stbl any, acc any) string {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarKtRenderCond(alHead(exprs), env, stbl)
		line := alCat(xarKtIndent(lvl), fnNm, "(", es, ") { \"", kind, " contract failed\" }\n")
		return xarKtRenderContracts(alTail(exprs), fnNm, kind, lvl, env, stbl, alCons(line, acc))
	}
}

// Emit Kotlin `// decreases: ...` contract notes at indentation `lvl`.
// local
func xarKtRenderContractCmts(exprs any, kind string, lvl int64, env any, stbl any, acc any) string {
	if (exprs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es := xarSanitizeComment(xarKtRenderExpr(alHead(exprs), env, stbl), nil)
		line := alCat(xarKtIndent(lvl), "// ", kind, ": ", es, "\n")
		return xarKtRenderContractCmts(alTail(exprs), kind, lvl, env, stbl, alCons(line, acc))
	}
}

// Render a Kotlin function body, wrapping in a `val result = ...` check block when `ensures` contracts exist.
// local
func xarKtRenderFnBody(body any, retMode string, retAnn string, lvl int64, ens any, env1 any, stbl any) string {
	if (ens == nil) {
		return xarKtRenderStmts(body, retMode, lvl, env1, stbl, nil)
	} else {
		resNm, envEns := xarKtEnvAlloc(alSym("result"), env1)
		pad := xarKtIndent(lvl)
		resBind := func() any {
			if ((alTail(body) == nil) && (!alTruthy(xarGoCompoundFormP(alHead(body))))) {
				return alCat(pad, "val ", resNm, " = ", xarKtRenderExpr(alHead(body), env1, stbl), "\n")
			} else {
				return alCat(pad, "val ", resNm, ": ", retAnn, " = run {\n", xarKtRenderStmts(
					body,
					func() any { if alEqual(retMode, "ret-typed") { return "expr-typed" }; return "expr" }(),
					alWrap((lvl + 1)),
					env1,
					stbl,
					nil,
				), pad, "}\n")
			}
		}()
		return alCat(resBind, xarKtRenderContracts(ens, "check", "ensures", lvl, envEns, stbl, nil), pad, "return ", resNm, "\n")
	}
}

// Record `Boolean` and `String`-typed Kotlin parameters in `stbl` so conditions and `len` lower natively.
func xarKtRecordParamTypes(pnames any, ptypes any, stbl any) any {
	if ((pnames == nil) || (ptypes == nil)) {
		return stbl
	} else {
		nm := alHead(pnames)
		ty := alHead(ptypes)
		s1 := func() any { if alEqual(ty, "Boolean") { return xarKtPutIn(stbl, "__kt_lbools", nm, true) }; return stbl }()
		s2 := func() any { if alTruthy(xarKtIsStringTyP(ty)) { return xarKtPutIn(s1, "__kt_lstrs", nm, true) }; return s1 }()
		return xarKtRecordParamTypes(alTail(pnames), alTail(ptypes), s2)
	}
}

// Render a `def`/`def-`/`defun`/`defmacro` form as an idiomatic Kotlin `fun` or `private fun`.
// local
func xarKtRenderDefunEnv(form any, kindTag string, lvl int64, env0 any, stbl any) string {
	_, fnRaw, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	params := alHead(alTail(alTail(form)))
	rest := alTail(alTail(alTail(form)))
	kw := xarEnvKw(env0)
	pad := xarKtIndent(lvl)
	fnName := xarKtSanitizeIdent(fnRaw, kw)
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
		if alEqual(kindTag, "local") {
			return "private "
		} else if alEqual(kindTag, "override") {
			return "override "
		} else {
			return ""
		}
	}()
	if (!((params == nil) || pairp(params) || symbolp(params))) {
		return alCat(pad, vis, "val ", fnName, " = ", xarKtRenderExpr(params, env0, stbl), "\n\n")
	} else {
		tvarsAll, wparams, stblW := xarT15KtPrepWhere(xarT15Where(alHead(alTail(form))), tvars, params, tpset, env0, stblTp)
		hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
		retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblW, tpset, modCtx) }; return alValues(nil, nil, nil) }()
		pnames, ptypes, hasRest, paramReqs, uniqPs, env1 := xarKtBindParams(params, alEqual(kindTag, "macro"), env0, stblW)
		tdecl := func() any { if (tvarsAll == nil) { return "" }; return alCat("<", stringJoin(tvarsAll, ", "), "> ") }()
		stblM := alPut(alPut(alPut(stblW, "__kt_lbools", map[any]any{}), "__kt_lstrs", map[any]any{}), "__kt_muts", xarSkCollectMuts(body, map[any]any{}))
		stblFn0 := xarStblWithParamTys(xarKtRecordParamTypes(pnames, ptypes, stblM), params)
		reqs := xarAppendFast(paramReqs, reqs0)
		ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
		retAnn := func() any { if alTruthy(hasRet) { return xarKtRenderTypeTp(retTyExpr, kw, env1, stblFn0, tpset) }; return "Any?" }()
		stblFn := func() any { if alEqual(retAnn, "Long") { return alPut(stblFn0, "__kt_ret_long", true) }; return stblFn0 }()
		retMode := func() any { if alEqual(retAnn, "Any?") { return "ret" }; return "ret-typed" }()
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
		pstr := xarT15SkJoinParams(wparams, xarKtFmtFnParams(pnames, ptypes, hasRest, nil))
		blvl := alWrap((lvl + 1))
		return alCat(mCmt, cCmt, uCmt, pad, vis, "fun ", tdecl, fnName, "(", pstr, "): ", retAnn, " {\n", xarKtRenderContractCmts(decs, "decreases", blvl, env1, stblFn, nil), xarKtRenderContracts(reqs, "require", "requires", blvl, env1, stblFn, nil), xarKtRenderFnBody(body, retMode, retAnn, blvl, ens, env1, stblFn), pad, "}\n\n")
	}
}

// Format Kotlin `data class` constructor properties (`val field: Type`).
// local
func xarKtStructPropList(fields any, env any, stbl any, kw any, tpset any, idx int64, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fnm := func() any { if symbolp(fsym) { return xarKtFieldIdent(alStr(fsym), kw) }; return alCat("v", alStr(idx)) }()
		fty := func() any { if alTruthy(hasTy) { return xarKtRenderTypeTp(ty, kw, env, stbl, tpset) }; return "Any?" }()
		return xarKtStructPropList(
			alTail(fields),
			env,
			stbl,
			kw,
			tpset,
			alWrap((idx + 1)),
			alCons(alCat("val ", fnm, ": ", fty), acc),
		)
	}
}

// Render `(struct ...)` / `(defstruct ...)` as a Kotlin `data class` (or `class` when empty).
// local
func xarKtRenderStructEnv(form any, lvl int64, env any, stbl any) string {
	_, snameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	cname := xarKtLookupPascal(snameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	fields := xarStructFieldsCtx(
		form,
		stblTp,
		func() any { if (tpset == nil) { return map[any]any{} }; return tpset }(),
		xarEnvToModCtx(env),
	)
	props := xarKtStructPropList(fields, env, stblTp, kw, tpset, 0, nil)
	if (props == nil) {
		return alCat(pad, "class ", cname, tdecl, "\n\n")
	} else if ((xarProperListLen(props) <= 2) && (alLen(stringJoin(props, ", ")) <= 72)) {
		return alCat(pad, "data class ", cname, tdecl, "(", stringJoin(props, ", "), ")\n\n")
	} else {
		pad1 := xarKtIndent(alWrap((lvl + 1)))
		return alCat(pad, "data class ", cname, tdecl, "(\n", pad1, stringJoin(props, alCat(",\n", pad1)), "\n", pad, ")\n\n")
	}
}

// Check whether a type expression places any declared type variable in a contravariant `(fn (args...) ...)` parameter position.
// local
func xarKtContraTyP(ty any, tpset any) bool {
	if (!pairp(ty)) {
		return nil
	} else if (symbolp(alHead(ty)) &&
		alTruthy(xarStrEq2(stringDowncase(alStr(alHead(ty))), "fn", "function")) &&
		pairp(alTail(ty))) {
		return (alTruthy(xarKtMentionsAnyTpP(alHead(alTail(ty)), tpset)) ||
			(pairp(alTail(alTail(ty))) && alTruthy(xarKtContraTyP(alHead(alTail(alTail(ty))), tpset))))
	} else {
		return (alTruthy(xarKtContraTyP(alHead(ty), tpset)) || alTruthy(xarKtContraTyP(alTail(ty), tpset)))
	}
}

// Check whether a type expression mentions any type parameter key in `tpset`.
// local
func xarKtMentionsAnyTpP(ty any, tpset any) bool {
	if (tpset == nil) {
		return nil
	} else if symbolp(ty) {
		return alHas(tpset, stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return (alTruthy(xarKtMentionsAnyTpP(alHead(ty), tpset)) ||
			alTruthy(xarKtMentionsAnyTpP(alTail(ty), tpset)))
	} else {
		return nil
	}
}

// Build `<out A, out B>` or `<A, B>` type parameter header for a Kotlin `sealed interface`.
// local
func xarKtFmtSealedTparams(tvars any, covar bool) string {
	if (tvars == nil) {
		return ""
	} else {
		return alCat("<", stringJoin(
			xarMapList(
				tvars,
				func(v any) any {
					if alTruthy(covar) {
						return alCat("out ", v)
					} else {
						return v
					}
				},
			),
			", ",
		), ">")
	}
}

// Build `<Nothing, ...>` supertype arguments for a covariant Kotlin `data object` ADT variant.
// local
func xarKtNothingArgs(tvars any) string {
	if (tvars == nil) {
		return ""
	} else {
		return alCat("<", stringJoin(
			xarMapList(
				tvars,
				func(_v any) any {
					return "Nothing"
				},
			),
			", ",
		), ">")
	}
}

// Render each variant of a `(data ...)` declaration inside a Kotlin `sealed interface`.
// local
func xarKtRenderDataVariants(vs any, lvl int64, tname string, tvars any, covar bool, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(vs)) {
		return bytesConcat(reverse(acc))
	} else {
		v := alHead(vs)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vcls := xarKtPascalIdent(vraw, kw)
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		pad := xarKtIndent(lvl)
		tuse := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
		tdecl := xarKtFmtSealedTparams(tvars, covar)
		line := func() any {
			if (fields == nil) {
				if ((tvars == nil) || alTruthy(covar)) {
					return alCat(pad, "data object ", vcls, " : ", tname, xarKtNothingArgs(tvars), "\n")
				} else {
					return alCat(pad, "class ", vcls, tdecl, " : ", tname, tuse, "\n")
				}
			} else {
				props := xarKtStructPropList(fields, env, stbl, kw, tpset, 0, nil)
				return alCat(pad, "data class ", vcls, tdecl, "(", stringJoin(props, ", "), ") : ", tname, tuse, "\n")
			}
		}()
		return xarKtRenderDataVariants(
			alTail(vs),
			lvl,
			tname,
			tvars,
			covar,
			env,
			stbl,
			kw,
			tpset,
			alCons(line, acc),
		)
	}
}

// Render `(data ...)` as an idiomatic Kotlin `sealed interface` with nested `data class` / `data object` variants.
// local
func xarKtRenderDataEnv(form any, lvl int64, env any, stbl any) string {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	tname := xarKtLookupPascal(tnameRaw, env, stbl, kw)
	vs := alTail(alTail(form))
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	covar := ((!(tvars == nil)) && (!(alTruthy(xarKtContraTyP(vs, tpset)))))
	tdecl := xarKtFmtSealedTparams(tvars, covar)
	return alCat(pad, "sealed interface ", tname, tdecl, " {\n", xarKtRenderDataVariants(vs, alWrap((lvl + 1)), tname, tvars, covar, env, stblTp, kw, tpset, nil), pad, "}\n\n")
}

// Render `(type Alias Target)` as a Kotlin `typealias`.
// local
func xarKtRenderTypeAliasEnv(form any, lvl int64, env any, stbl any) string {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	cname := xarKtLookupPascal(tnameRaw, env, stbl, kw)
	tvars, tpset := xarDisambigTparams(tparams, kw, true)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams)
	rhs := xarKtRenderTypeTp(alHead(alTail(alTail(form))), kw, env, stblTp, tpset)
	return alCat(pad, "typealias ", cname, tdecl, " = ", rhs, "\n\n")
}

// Render trait method signatures inside a Kotlin `interface`.
// local
func xarKtTraitMethods(ms any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		pn, pt, _, _, _, _ := xarKtBindParams(params, nil, env, stbl)
		rty := func() any { if alTruthy(hasRet) { return xarKtRenderTypeTp(ret, kw, env, stbl, tpset) }; return "Any?" }()
		return xarKtTraitMethods(
			alTail(ms),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarKtIndent(lvl), "fun ", xarKtSanitizeIdent(mraw, kw), "(", xarKtFmtFnParams(pn, pt, nil, nil), "): ", rty, "\n"), acc),
		)
	}
}

// Render a `(trait ...)` declaration as a Kotlin `interface` (dispatching Wave-T15 traits to multi-param/assoc interfaces).
// local
func xarKtRenderTraitEnv(f any, lvl int64, env any, stbl any) string {
	if alTruthy(xarT18bTraitIsDynP(f)) {
		return xarT18bKtDynTrait(f, lvl, env, stbl)
	} else if alTruthy(xarT15TraitP(f)) {
		return alCat(xarT18bTraitEffComment(f, alCat(xarKtIndent(lvl), "// ")), xarT15KtRenderTrait(f, lvl, env, stbl))
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		pad := xarKtIndent(lvl)
		tname := xarKtLookupPascal(traw, env, stbl, kw)
		tv := func() any { if alEqual(tyvar, "") { return "" }; return xarKtPascalIdent(tyvar, kw) }()
		tpset := func() any { if alEqual(tyvar, "") { return nil }; return alPut(map[any]any{}, tyvar, tv) }()
		stblTp := xarStblWithTpset(stbl, tpset)
		return alCat(xarT18bTraitEffComment(f, alCat(pad, "// ")), pad, "interface ", tname, func() any { if alEqual(tv, "") { return "" }; return alCat("<", tv, ">") }(), " {\n", xarKtTraitMethods(xarTraitMethods(f), alWrap((lvl + 1)), env, stblTp, kw, tpset, nil), pad, "}\n\n")
	}
}

// Extract bare type-parameter symbols from a parameterized impl's constraint list (`((s Store))` -> `(s)`).
// local
func xarKtImplTpSyms(cs any, acc any) any {
	if (!pairp(cs)) {
		return reverse(acc)
	} else {
		c := alHead(cs)
		s := func() any { if pairp(c) { return alHead(c) }; return c }()
		return xarKtImplTpSyms(
			alTail(cs),
			func() any { if symbolp(s) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Attach enclosing impl type-parameter symbols onto an impl member's `def` header when non-empty.
// local
func xarKtImplAddTparams(d any, tps any) any {
	if (tps == nil) {
		return d
	} else {
		hdr := alHead(alTail(d))
		if symbolp(hdr) {
			return alCons(alHead(d), alCons(alCons(hdr, tps), alTail(alTail(d))))
		} else if pairp(hdr) {
			return alCons(alHead(d), alCons(alCons(alHead(hdr), xarAppendFast(tps, alTail(hdr))), alTail(alTail(d))))
		} else {
			return d
		}
	}
}

// Check whether raw Alien type expression `ty` mentions lowercased trait type variable `tyvar`.
// local
func xarKtMentionsTyvarP(ty any, tyvar string) bool {
	if symbolp(ty) {
		return alEqual(stringDowncase(alStr(ty)), tyvar)
	} else if pairp(ty) {
		return (alTruthy(xarKtMentionsTyvarP(alHead(ty), tyvar)) ||
			alTruthy(xarKtMentionsTyvarP(alTail(ty), tyvar)))
	} else {
		return nil
	}
}

// Return the 0-based index of the first parameter whose raw type equals `tyvar`, or -1 if absent.
// local
func xarKtFindTyvarParam(ps any, tyvar string, idx int64) int64 {
	if (!pairp(ps)) {
		return -1
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(ps))
		if (alTruthy(hasTy) && symbolp(ty) && alEqual(stringDowncase(alStr(ty)), tyvar)) {
			return idx
		} else {
			return xarKtFindTyvarParam(alTail(ps), tyvar, alWrap((idx + 1)))
		}
	}
}

// Count top-level commas at nesting depth 1 inside `<...>` of a Kotlin type string, or -1 if unbalanced.
// local
func xarKtCountTargsLoop(s string, i int64, end int64, depth int64, commas int64) int64 {
	if (i >= end) {
		if (depth == 1) {
			return commas
		} else {
			return -1
		}
	} else {
		c := alAt(s, i)
		if (c == 60) {
			return xarKtCountTargsLoop(s, alWrap((i + 1)), end, alWrap((depth + 1)), commas)
		} else if (c == 62) {
			if (depth <= 1) {
				return -1
			} else {
				return xarKtCountTargsLoop(s, alWrap((i + 1)), end, alWrap((depth - 1)), commas)
			}
		} else if ((c == 44) && (depth == 1)) {
			return xarKtCountTargsLoop(s, alWrap((i + 1)), end, depth, alWrap((commas + 1)))
		} else {
			return xarKtCountTargsLoop(s, alWrap((i + 1)), end, depth, commas)
		}
	}
}

// Build `n` star-projection tokens joined by `", "` (`1` -> `"*"`, `2` -> `"*, *"`).
// local
func xarKtStars(n int64, acc any) string {
	if (n <= 0) {
		return stringJoin(acc, ", ")
	} else {
		return xarKtStars(alWrap((n - 1)), alCons("*", acc))
	}
}

// Erase top-level Kotlin generic type arguments to star projections (`Wrap<S>` -> `Wrap<*>`); nil if invalid in `is`.
// local
func xarKtErasedTy(raw string) any {
	s := xarTrim(xarStripBlkCmts(raw))
	n := alLen(s)
	if (n == 0) {
		return nil
	} else if (alEqual(s, "Any") || alEqual(s, "Any?")) {
		return "Any?"
	} else if ((alAt(s, 0) == 40) || (alAt(s, alWrap((n - 1))) == 63)) {
		return nil
	} else {
		lt := bytesFindByte(s, 0, 60)
		if (lt < 0) {
			return s
		} else if (!(alAt(s, alWrap((n - 1))) == 62)) {
			return nil
		} else {
			commas := xarKtCountTargsLoop(s, alWrap((lt + 1)), alWrap((n - 1)), 1, 0)
			if (commas < 0) {
				return nil
			} else {
				return alCat(alSub(s, 0, alWrap((lt + 1))), xarKtStars(alWrap((commas + 1)), nil), ">")
			}
		}
	}
}

// Check whether an impl form defines a member whose lowercased name equals `mlow`.
// local
func xarKtImplHasMethodP(ifrm any, mlow string) bool {
	return (!(alHead(xarFilter(
		xarImplMembers(ifrm),
		func(d any) any {
			return alEqual(stringDowncase(xarImplMemberName(d)), mlow)
		},
	)) == nil))
}

// Build argument expressions for one `when` branch of a Kotlin unary-trait fallback dispatcher.
// local
func xarKtFwdCallArgs(pnames any, rawPs any, ridx int64, tyvar string, fullTy string, erased string, isParam bool, idx int64, acc any) any {
	if ((!pairp(pnames)) || (!pairp(rawPs))) {
		return reverse(acc)
	} else {
		pnm := alHead(pnames)
		_, hasTy, pty := xarSplitTypedItem(alHead(rawPs))
		arg := func() any {
			if (idx == ridx) {
				if ((!alTruthy(isParam)) && (!(alEqual(erased, fullTy)))) {
					return alCat("(", pnm, " as ", fullTy, ")")
				} else {
					return pnm
				}
			} else if (alTruthy(hasTy) && symbolp(pty) && alEqual(stringDowncase(alStr(pty)), tyvar)) {
				return alCat("(", pnm, " as ", func() any { if alTruthy(isParam) { return erased }; return fullTy }(), ")")
			} else {
				return pnm
			}
		}()
		return xarKtFwdCallArgs(
			alTail(pnames),
			alTail(rawPs),
			ridx,
			tyvar,
			fullTy,
			erased,
			isParam,
			alWrap((idx + 1)),
			alCons(arg, acc),
		)
	}
}

// Build `is T -> method(...)` branches across all impl records for one unary trait method, or `'skip`.
// local
func xarKtFwdBranches(recs any, mlow string, mname string, ridx int64, tyvar string, pnames any, rawPs any, cm any, pad1 string, env any, stbl any, kw any, seen any, acc any) any {
	if (!pairp(recs)) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		ifrm := xarImplRecForm(r)
		imod := xarImplRecMod(r)
		if (!(alTruthy(xarKtImplHasMethodP(ifrm, mlow)))) {
			return xarKtFwdBranches(
				alTail(recs),
				mlow,
				mname,
				ridx,
				tyvar,
				pnames,
				rawPs,
				cm,
				pad1,
				env,
				stbl,
				kw,
				seen,
				acc,
			)
		} else {
			_, ity := xarImplHdr(ifrm)
			cs := xarImplCons(ifrm)
			isParam := pairp(cs)
			rawTps := func() any { if alTruthy(isParam) { return xarTparamStrs(xarKtImplTpSyms(cs, nil), nil) }; return nil }()
			_, tpset := xarDisambigTparams(rawTps, kw, true)
			stblI := func() any { if (tpset == nil) { return stbl }; return xarStblWithTpset(stbl, tpset) }()
			fullTy := xarTrim(xarStripBlkCmts(xarKtRenderTypeTp(ity, kw, env, stblI, tpset)))
			erased := xarKtErasedTy(fullTy)
			if ((erased == nil) || alEqual(erased, "Any?")) {
				return alSym("skip")
			} else if alHas(seen, erased) {
				return xarKtFwdBranches(
					alTail(recs),
					mlow,
					mname,
					ridx,
					tyvar,
					pnames,
					rawPs,
					cm,
					pad1,
					env,
					stbl,
					kw,
					seen,
					acc,
				)
			} else {
				cpfx := func() any { if ((imod == nil) || alEqual(imod, cm)) { return "" }; return alCat(xarKtModNs(imod, kw), ".") }()
				cargs := xarKtFwdCallArgs(pnames, rawPs, ridx, tyvar, fullTy, erased, isParam, 0, nil)
				line := alCat(pad1, "is ", erased, " -> ", cpfx, mname, "(", stringJoin(cargs, ", "), ")\n")
				return xarKtFwdBranches(
					alTail(recs),
					mlow,
					mname,
					ridx,
					tyvar,
					pnames,
					rawPs,
					cm,
					pad1,
					env,
					stbl,
					kw,
					alPut(seen, erased, true),
					alCons(line, acc),
				)
			}
		}
	}
}

// Build parameter type strings for a Kotlin unary-trait fallback dispatcher (`Any?` wherever `tyvar` appears).
// local
func xarKtFwdParamTys(rawPs any, tyvar string, kw any, env any, stbl any, acc any) any {
	if (!pairp(rawPs)) {
		return reverse(acc)
	} else {
		_, hasTy, pty := xarSplitTypedItem(alHead(rawPs))
		tstr := func() any {
			if (!alTruthy(hasTy)) {
				return "Any?"
			} else if alTruthy(xarKtMentionsTyvarP(pty, tyvar)) {
				return "Any?"
			} else {
				return xarKtRenderTypeTp(pty, kw, env, stbl, nil)
			}
		}()
		return xarKtFwdParamTys(alTail(rawPs), tyvar, kw, env, stbl, alCons(tstr, acc))
	}
}

// Find the trait method declaration matching lowercased name `mlow` inside `ms`, or `nil`.
// local
func xarKtFindTraitMethod(ms any, mlow string) any {
	if (!pairp(ms)) {
		return nil
	} else if alEqual(stringDowncase(alStr(alHead(alHead(ms)))), mlow) {
		return alHead(ms)
	} else {
		return xarKtFindTraitMethod(alTail(ms), mlow)
	}
}

// Emit `when`-based `Any?` fallback dispatchers for a unary trait's methods so generic callers resolve in Kotlin.
// local
func xarKtTraitForwarders(mlows any, tf any, recs any, lvl int64, env any, stbl any, kw any, acc any) string {
	if ((!pairp(mlows)) || (tf == nil)) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		md := xarKtFindTraitMethod(xarTraitMethods(tf), mlow)
		if (md == nil) {
			return xarKtTraitForwarders(alTail(mlows), tf, recs, lvl, env, stbl, kw, acc)
		} else {
			_, tyvar := xarTraitHdr(tf)
			mraw, params, hasRet, ret := xarTraitMethodParts(md)
			ridx := func() any { if alEqual(tyvar, "") { return -1 }; return xarKtFindTyvarParam(params, tyvar, 0) }()
			if (ridx < 0) {
				return xarKtTraitForwarders(alTail(mlows), tf, recs, lvl, env, stbl, kw, acc)
			} else {
				pn, _, _, _, _, _ := xarKtBindParams(params, nil, env, stbl)
				mname := xarKtSanitizeIdent(mraw, kw)
				ptys := xarKtFwdParamTys(params, tyvar, kw, env, stbl, nil)
				rty := func() any {
					if (!alTruthy(hasRet)) {
						return "Any?"
					} else if alTruthy(xarKtMentionsTyvarP(ret, tyvar)) {
						return "Any?"
					} else {
						return xarKtRenderTypeTp(ret, kw, env, stbl, nil)
					}
				}()
				pad := xarKtIndent(lvl)
				pad1 := xarKtIndent(alWrap((lvl + 1)))
				cm := xarEnvCurmod(env)
				rnm := nth(ridx, pn)
				brs := xarKtFwdBranches(
					recs,
					mlow,
					mname,
					ridx,
					tyvar,
					pn,
					params,
					cm,
					pad1,
					env,
					stbl,
					kw,
					map[any]any{},
					nil,
				)
				if (alEq(brs, alSym("skip")) || (brs == nil)) {
					return xarKtTraitForwarders(alTail(mlows), tf, recs, lvl, env, stbl, kw, acc)
				} else {
					fnS := alCat(pad, "fun ", mname, "(", xarKtFmtFnParams(pn, ptys, nil, nil), "): ", rty, " = when (", rnm, ") {\n", bytesConcat(brs), pad1, "else -> error(\"no impl for ", mname, "\")\n", pad, "}\n\n")
					return xarKtTraitForwarders(alTail(mlows), tf, recs, lvl, env, stbl, kw, alCons(fnS, acc))
				}
			}
		}
	}
}

// Render an `(impl ...)` block in Kotlin (dispatching Wave-T15 impls to witness `object` or generic `class` declarations).
// local
func xarKtRenderImplEnv(f any, lvl int64, env any, stbl any) string {
	if alTruthy(xarT15ImplP(f, env, stbl)) {
		tkey := xarResolveTraitKeyEnv(alStr(xarT15ImplTrait(f)), env, stbl)
		tf := xarTraitFormOf(tkey, stbl)
		if ((!(tf == nil)) && alTruthy(xarT18bTraitIsDynP(tf))) {
			return xarT18bKtDynT15Impl(f, lvl, env, stbl)
		} else {
			return xarT15KtRenderImpl(f, lvl, env, stbl)
		}
	} else {
		traw, ty := xarImplHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		pad := xarKtIndent(lvl)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tf := xarTraitFormOf(tkey, stbl)
		recs := xarTraitImplRecs(tkey, stbl)
		tps := xarKtImplTpSyms(xarImplCons(f), nil)
		hdr := alCat(pad, "// impl (", xarSanitizeComment(alCat(traw, " ", xarTyExprLabel(ty)), nil), ")\n")
		bodies := xarKtRenderImplBodies(xarImplMembers(f), tps, lvl, env, stbl, nil)
		fwd := func() any {
			if ((!(tf == nil)) && alTruthy(xarImplIsLastRecP(f, cm, recs))) {
				return xarKtTraitForwarders(
					xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)),
					tf,
					recs,
					lvl,
					env,
					stbl,
					kw,
					nil,
				)
			} else {
				return ""
			}
		}()
		return alCat(hdr, bodies, fwd)
	}
}

// Render each method of an `(impl ...)` block as a Kotlin `fun`, carrying enclosing impl type parameters.
// local
func xarKtRenderImplBodies(ds any, tps any, lvl int64, env any, stbl any, acc any) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarKtRenderImplBodies(
			alTail(ds),
			tps,
			lvl,
			env,
			stbl,
			alCons(xarKtRenderDefunEnv(xarKtImplAddTparams(alHead(ds), tps), "pub", lvl, env, stbl), acc),
		)
	}
}

// Render an external `(import ...)` form as a Kotlin comment while eliding inline module imports.
// local
func xarKtRenderImport(args any, lvl int64, stbl any) string {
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
			return alCat(xarKtIndent(lvl), "// import ", xarSanitizeComment(alCat(mraw, ap, op), nil), "\n\n")
		}
	}
}

// Render an inline `(module M ...)` block as a Kotlin `object ModName { ... }` namespace.
// local
func xarKtRenderModuleEnv(form any, lvl int64, env any, stbl any, annotate any, docmap any, docPfx any) string {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	ns := xarKtModNs(mlow, kw)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarKtEnvEmpty(stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarKtEnvSeedTopDefs(body, menv0, stbl)
	bstr := xarKtRenderTopLoop(body, stbl, annotate, menv, docmap, docPfx, alWrap((lvl + 1)), 0, nil)
	return alCat(pad, "object ", ns, " {\n", bstr, pad, "}\n\n")
}

// Dispatch a top-level or module form to its Kotlin declaration renderer.
// local
func xarKtRenderTopForm(f any, lvl int64, env any, stbl any, annotate any, docmap any, docPfx any, idx any) string {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		pad := xarKtIndent(lvl)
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
			return xarKtRenderDefunEnv(f, ktag, lvl, env, stbl)
		} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarKtRenderStructEnv(f, lvl, env, stbl)
		} else if (alEqual(hn, "data") &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarKtRenderDataEnv(f, lvl, env, stbl)
		} else if (alEqual(hn, "type") &&
			(flen >= 3) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarKtRenderTypeAliasEnv(f, lvl, env, stbl)
		} else if alTruthy(xarT21aNewtypeFormP(f)) {
			return xarT21aRenderKtDecl(f, lvl, env, stbl)
		} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			vnm := xarKtSanitizeIdent(alStr(alHead(alTail(f))), xarEnvKw(env))
			vval := func() any { if (flen >= 3) { return xarKtRenderExpr(alHead(alTail(alTail(f))), env, stbl) }; return "null" }()
			return alCat(pad, "var ", vnm, " = ", vval, "\n\n")
		} else if alEqual(hn, "export") {
			return alCat(pad, "// export: ", xarSanitizeComment(stringJoin(xarExportNames(alTail(f), nil), ", "), nil), "\n\n")
		} else if alEqual(hn, "extern-c") {
			return xarKtIndentBlock(xarRenderExternC(f, env, "kotlin"), pad)
		} else if alEqual(hn, "export-c") {
			return xarKtIndentBlock(xarRenderExportC(f, env, "kotlin"), pad)
		} else if alEqual(hn, "import") {
			return xarKtRenderImport(alTail(f), lvl, stbl)
		} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
			return xarKtRenderModuleEnv(f, lvl, env, stbl, annotate, docmap, cpfx)
		} else if alTruthy(xarTraitFormP(f)) {
			return xarKtRenderTraitEnv(f, lvl, env, stbl)
		} else if alTruthy(xarImplFormP(f)) {
			return xarKtRenderImplEnv(f, lvl, env, stbl)
		} else {
			return xarKtRenderBareTop(f, lvl, idx, env, stbl)
		}
	} else {
		return xarKtRenderBareTop(f, lvl, idx, env, stbl)
	}
}

// Wrap a bare top-level or module-level expression in Kotlin (`init { ... }` inside an `object`, `private fun alInit<idx>()` at file top level).
// local
func xarKtRenderBareTop(f any, lvl int64, idx int64, env any, stbl any) string {
	pad := xarKtIndent(lvl)
	hdr := func() any { if (lvl > 0) { return "init {\n" }; return alCat("private fun alInit", alStr(idx), "() {\n") }()
	return alCat(pad, hdr, xarKtRenderStmts([]any{f}, "void", alWrap((lvl + 1)), env, stbl, nil), pad, "}\n\n")
}

// Indent each line of a docblock or annotation comment block by `pad` when rendering inside a Kotlin module object.
// local
func xarKtIndentBlock(s string, pad string) string {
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
func xarKtRenderTopLoop(forms any, stbl any, annotate any, env any, docmap any, docPfx any, lvl int64, idx int64, acc any) string {
	if (forms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		f := alHead(forms)
		isImp := (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import"))
		env2 := func() any { if alTruthy(isImp) { return xarKtEnvApplyImport(env, f, stbl) }; return env }()
		code := xarKtRenderTopForm(f, lvl, env, stbl, annotate, docmap, docPfx, idx)
		if (alTruthy(isImp) && (alLen(code) == 0)) {
			return xarKtRenderTopLoop(
				alTail(forms),
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				lvl,
				alWrap((idx + 1)),
				acc,
			)
		} else {
			pad := xarKtIndent(lvl)
			ann := func() any { if alTruthy(annotate) { return xarKtIndentBlock(xarAnnotateLine(f, "kotlin"), pad) }; return "" }()
			doc := xarKtIndentBlock(xarRenderDocblockFor(f, docmap, docPfx, idx, "kotlin"), pad)
			return xarKtRenderTopLoop(
				alTail(forms),
				stbl,
				annotate,
				env2,
				docmap,
				docPfx,
				lvl,
				alWrap((idx + 1)),
				alCons(code, alCons(doc, alCons(ann, acc))),
			)
		}
	}
}

// Insert `key -> val` into nested prescan table `stbl[tbl]`.
// local
func xarKtPutIn(stbl any, tbl string, key string, val any) any {
	m0 := alGet(stbl, tbl)
	return alPut(stbl, tbl, alPut(func() any { if (m0 == nil) { return map[any]any{} }; return m0 }(), key, val))
}

// Collect rendered Kotlin property names from a struct or ADT variant field list.
func xarKtCollectFieldNames(fields any, kw any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		fsym, _, _ := xarSplitTypedItem(alHead(fields))
		fnm := func() any { if symbolp(fsym) { return xarKtFieldIdent(alStr(fsym), kw) }; return alCat("v", alStr(xarProperListLen(acc))) }()
		return xarKtCollectFieldNames(alTail(fields), kw, alCons(fnm, acc))
	}
}

// Check whether a raw Alien type expression denotes a `String` type (including refined `(str ...)` and `'sym`).
// local
func xarKtAlienStrTyP(ty any) bool {
	if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return (alEqual(nm, "str") ||
			alEqual(nm, "string") ||
			alEqual(nm, "slice") ||
			alEqual(nm, "sym") ||
			alEqual(nm, "symbol"))
	} else if alTruthy(xarT12SymLitP(ty)) {
		return true
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		hn := stringDowncase(alStr(alHead(ty)))
		if (alEqual(hn, "str") ||
			alEqual(hn, "string") ||
			alEqual(hn, "slice") ||
			alEqual(hn, "sym") ||
			alEqual(hn, "symbol")) {
			return true
		} else if (alEqual(hn, "?") && pairp(alTail(ty))) {
			return xarKtAlienStrTyP(alHead(alTail(ty)))
		} else if alEqual(hn, "or") {
			return (!(xarT12SymUnionNames(xarFlattenOrArgs(alTail(ty))) == nil))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Register Kotlin `<struct>-<field>` accessors, string-field markers, and `<struct>-with-<field>` `.copy(...)` updaters in `stbl`.
// local
func xarKtPrescanStructFields(modPfx any, slow string, fields any, kw any, stbl any) any {
	if (!pairp(fields)) {
		return stbl
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		flow := stringDowncase(alStr(fsym))
		fnm := xarKtFieldIdent(alStr(fsym), kw)
		akey := func() any { if (modPfx == nil) { return alCat(slow, "-", flow) }; return alCat(modPfx, "/", slow, "-", flow) }()
		ukey := func() any { if (modPfx == nil) { return alCat(slow, "-with-", flow) }; return alCat(modPfx, "/", slow, "-with-", flow) }()
		s1 := xarKtPutIn(stbl, "__kt_accs", akey, fnm)
		s2 := xarKtPutIn(s1, "__kt_upds", ukey, fnm)
		s3 := func() any { if (alTruthy(hasTy) && alTruthy(xarKtAlienStrTyP(ty))) { return xarKtPutIn(s2, "__kt_saccs", akey, true) }; return s2 }()
		return xarKtPrescanStructFields(modPfx, slow, alTail(fields), kw, s3)
	}
}

// Register Kotlin ADT variant constructors `(vec mod owner variant-class is-zero is-data-object field-names owner-key)` in `stbl`.
// local
func xarKtPrescanDataVariants(vs any, modPfx any, tname string, okey string, isObjOk bool, kw any, stbl any) any {
	if (!pairp(vs)) {
		return stbl
	} else {
		v := alHead(vs)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		vlow := stringDowncase(vraw)
		vkey := func() any { if (modPfx == nil) { return vlow }; return alCat(modPfx, "/", vlow) }()
		vcls := xarKtPascalIdent(vraw, kw)
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		isZero := (fields == nil)
		fnms := xarKtCollectFieldNames(fields, kw, nil)
		s1 := xarKtPutIn(
			stbl,
			"__kt_adts",
			vkey,
			[]any{modPfx, tname, vcls, isZero, alAnd(isZero, func() any { return isObjOk }), fnms, okey},
		)
		return xarKtPrescanDataVariants(alTail(vs), modPfx, tname, okey, isObjOk, kw, s1)
	}
}

// Register `-> bool` and `-> str` trait method signatures in `stbl` for Kotlin expression type tracking.
// local
func xarKtPrescanTraitMethods(ms any, modPfx any, stbl any) any {
	if (ms == nil) {
		return stbl
	} else {
		mraw, _, hasRet, ret := xarTraitMethodParts(alHead(ms))
		mkey := func() any { if (modPfx == nil) { return stringDowncase(mraw) }; return alCat(modPfx, "/", stringDowncase(mraw)) }()
		isB := alAnd(
			hasRet,
			func() any {
				return alAnd(
					symbolp(ret),
					func() any {
						return xarStrEq2(stringDowncase(alStr(ret)), "bool", "boolean")
					},
				)
			},
		)
		isS := alAnd(hasRet, func() any { return xarKtAlienStrTyP(ret) })
		s1 := func() any { if alTruthy(isB) { return xarKtPutIn(stbl, "__kt_bfns", mkey, true) }; return stbl }()
		s2 := func() any { if alTruthy(isS) { return xarKtPutIn(s1, "__kt_sfns", mkey, true) }; return s1 }()
		return xarKtPrescanTraitMethods(alTail(ms), modPfx, s2)
	}
}

// Prescan structs, ADTs, traits/impls, and `-> bool`/`-> str` functions across top-level and inline module forms.
// local
func xarKtPrescanExtras(forms any, modPfx any, kw any, stbl any) any {
	if (forms == nil) {
		return stbl
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarKtPrescanExtras(rem, modPfx, kw, stbl)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				s1 := xarKtPrescanExtras(alTail(alTail(f)), stringDowncase(alStr(alHead(alTail(f)))), kw, stbl)
				return xarKtPrescanExtras(rem, modPfx, kw, s1)
			} else if alTruthy(xarImplFormP(f)) {
				s1 := xarKtPrescanExtras(xarImplMembers(f), modPfx, kw, stbl)
				return xarKtPrescanExtras(rem, modPfx, kw, s1)
			} else if alTruthy(xarTraitFormP(f)) {
				s1 := xarKtPrescanTraitMethods(xarTraitMethods(f), modPfx, stbl)
				return xarKtPrescanExtras(rem, modPfx, kw, s1)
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
				isS := alAnd(hasRet, func() any { return xarKtAlienStrTyP(rawRet) })
				fkey := func() any { if (modPfx == nil) { return stringDowncase(fraw) }; return alCat(modPfx, "/", stringDowncase(fraw)) }()
				s1 := func() any { if alTruthy(isB) { return xarKtPutIn(stbl, "__kt_bfns", fkey, true) }; return stbl }()
				s2 := func() any { if alTruthy(isS) { return xarKtPutIn(s1, "__kt_sfns", fkey, true) }; return s1 }()
				s3 := func() any { if alTruthy(hasRet) { return alPut(s2, alCat("__t15_ret_", fkey), rawRet) }; return s2 }()
				return xarKtPrescanExtras(rem, modPfx, kw, s3)
			} else if (alTruthy(xarStrEq2(hn, "struct", "defstruct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				slow := stringDowncase(sraw)
				menv := xarEnvWithMod(xarKtEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				sname := xarKtLookupPascal(sraw, menv, stbl, kw)
				fields := xarStructFieldsCtx(f, stbl, map[any]any{}, xarEnvToModCtx(menv))
				mkey := func() any { if (modPfx == nil) { return alCat("make-", slow) }; return alCat(modPfx, "/make-", slow) }()
				pkey := func() any { if (modPfx == nil) { return alCat(slow, "-p") }; return alCat(modPfx, "/", slow, "-p") }()
				s1 := xarKtPutIn(stbl, "__kt_ctors", mkey, []any{modPfx, sname})
				__th_1 := sname
				__th_2 := []any{modPfx, __th_1}
				__th_3 := xarKtPutIn(s1, "__kt_preds", pkey, __th_2)
				__th_4 := xarKtPrescanStructFields(modPfx, slow, fields, kw, __th_3)
				return xarKtPrescanExtras(rem, modPfx, kw, __th_4)
			} else if (alEqual(hn, "data") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, tparams := xarSplitTypeHdr(alHead(alTail(f)))
				tvars, tpset := xarDisambigTparams(tparams, kw, true)
				menv := xarEnvWithMod(xarKtEnvEmpty(stbl), modPfx, map[any]any{}, map[any]any{})
				tname := xarKtLookupPascal(traw, menv, stbl, kw)
				tlow := stringDowncase(traw)
				okey := func() any { if (modPfx == nil) { return tlow }; return alCat(modPfx, "/", tlow) }()
				vs := alTail(alTail(f))
				isObjOk := ((tvars == nil) || (!(alTruthy(xarKtContraTyP(vs, tpset)))))
				s1 := xarKtPrescanDataVariants(vs, modPfx, tname, okey, isObjOk, kw, stbl)
				return xarKtPrescanExtras(rem, modPfx, kw, s1)
			} else {
				return xarKtPrescanExtras(rem, modPfx, kw, stbl)
			}
		}
	}
}

// Emit the Kotlin header banner comment with function/struct/effect counts.
// local
func xarKtRenderBanner(stats any) string {
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	eff := xarFormatEffects(stats)
	effLine := func() any { if (eff == nil) { return "" }; return alCat("// effects: ", eff, "\n") }()
	return alCat("// Generated by alien-render --lang kotlin\n", "// [Alien pure view (kotlin) | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n", effLine, "\n")
}

// Full Kotlin rendering pipeline combining prescan, injective mangling, native struct/ADT lowering, and UTF-8 hygiene.
func xarRenderKotlinProgramFull(forms0 any, annotate any, cases any, docs any) (any, any, any, any, any) {
	r := func() any {
		// with-arena
		forms, info := xarT11Prepare(forms0, "kotlin")
		stats := xarPrescanWithCases(forms, cases)
		kw := xarKtBuildMangle(forms, alAt(stats, 7))
		stbl0 := xarT11Stbl(xarFixPascalCollisions(alPut(alAt(stats, 7), "__kw_kotlin", kw)), info, "kotlin")
		stbl := xarKtPrescanExtras(forms, nil, kw, stbl0)
		env0 := xarKtEnvSeedTopDefs(forms, xarKtEnvEmpty(stbl), stbl)
		banner := xarKtRenderBanner(stats)
		body := xarKtRenderTopLoop(forms, stbl, annotate, env0, docs, "t:", 0, 0, nil)
		out := xarGoFixUtf8(alCat(banner, xarT21KotlinPrelude(body), body))
		return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

