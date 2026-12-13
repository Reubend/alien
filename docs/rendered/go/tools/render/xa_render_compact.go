// [Alien pure view (go) | 108 fns, 0 structs | 0 effectful]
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
func alHas(m any, k any) bool { if mp, ok := m.(map[any]any); ok { _, ok := mp[k]; return ok }; panic("map-has: expected map") }
func alQuasiquote(x any) any { return x }
func alUnquote(x any) any { return x }
func alUnquoteSplice(x any) any { return x }
func alValues(xs ...any) []any { return xs }

// Return true when symbol `x` equals any of the listed quoted symbols (evaluating `x` once).
// macro
func xarCsMSymIn(x any, syms ...any) any {
	go_ := func(self any, v any, xs any, acc any) any {
		if (xs == nil) {
			return reverse(acc)
		} else {
			return self(self, v, alTail(xs), alCons(alQuasiquote(alList(alSym("eq"), alUnquote(v), alList(alSym("quote"), alUnquote(alHead(xs))))), acc))
		}
	}
	return alQuasiquote(alList(alSym("let"), alList(alList(alSym("x#"), alUnquote(x))), alList(alSym("or"), alUnquoteSplice(go_(go_, alQuasiquote(alSym("x#")), syms, nil)))))
}

// Only aliases whose behaviour is identical for EVERY input (including ill-typed ones and
// error messages) may be canonicalized: verified against the compiler.  The polymorphic
// 1-token forms len/at/put/str/sym/int are NOT equivalent to the typed builtins
// (string-length, vec-ref, vec-set, number-to-string, string-to-number, ...): the typed
// ones raise on wrong types or differ on valid input (f64->str 5 = "5.0"), the polymorphic
// ones silently accept, so rewriting one into the other would change behaviour.
func xarCompactRenameBuiltin(hn any) any {
	return xarPjtrMStrCase(
		hn,
		"string-append"(alSym("cat")),
		"substring"(alSym("sub")),
		"map-get"(alSym("get")),
		"map-get-or"(alSym("get-or")),
		"map-has"(alSym("has")),
		"map-del"(alSym("del")),
		else_(nil),
	)
}

// Record a non-wildcard bound symbol in the compact rewriter's lexical shadow set.
func xarCompactBindSym(sym any, bound any) any {
	if symbolp(sym) {
		nm := alStr(sym)
		if alEqual(nm, "_") {
			return bound
		} else {
			return alPut(bound, nm, true)
		}
	} else {
		return bound
	}
}

// Extract the variable symbol from a possibly typed `let` binder and add it to the lexical shadow
// set.
func xarCompactBindLhs(lhs any, bound any) any {
	sym, _, _ := xarSplitLetLhs(lhs)
	return xarCompactBindSym(sym, bound)
}

// Add all parameter symbols (including rest parameters) of a `def`/`lambda` to the compact rewriter's
// shadow set.
func xarCompactBindParams(ps any, bound any) any {
	if (ps == nil) {
		return bound
	} else if pairp(ps) {
		sym, _, _ := xarSplitTypedItem(alHead(ps))
		return xarCompactBindParams(alTail(ps), xarCompactBindSym(sym, bound))
	} else if symbolp(ps) {
		return xarCompactBindSym(ps, bound)
	} else {
		return bound
	}
}

// Recursively compact refinement predicates inside typed parameter declarations while leaving plain
// parameters untouched.
func xarCompactParamsListCtx(ps any, bound any, stbl any, modCtx any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else if pairp(ps) {
		sym, _, ty, hasPred, pred := xarSplitTypedParam(alHead(ps))
		if alTruthy(hasPred) {
			return xarCompactParamsListCtx(
				alTail(ps),
				bound,
				stbl,
				modCtx,
				alCons([]any{sym, ty, xarCompactExprCtx(pred, bound, stbl, modCtx)}, acc),
			)
		} else {
			return xarCompactParamsListCtx(alTail(ps), bound, stbl, modCtx, alCons(alHead(ps), acc))
		}
	} else {
		return xarRevAppend(acc, ps)
	}
}

// Add all destructured binder variables of an `mv-let`/`bind` form to the compact rewriter's shadow
// set.
func xarCompactBindVarList(vars any, bound any) any {
	if (vars == nil) {
		return bound
	} else if pairp(vars) {
		return xarCompactBindVarList(alTail(vars), xarCompactBindLhs(alHead(vars), bound))
	} else if symbolp(vars) {
		return xarCompactBindSym(vars, bound)
	} else {
		return bound
	}
}

// Collect lexical binders introduced by a list of match sub-patterns for the compact rewriter.
func xarCompactPatBindList(pats any, bound any) any {
	if (pats == nil) {
		return bound
	} else if pairp(pats) {
		return xarCompactPatBindList(alTail(pats), xarCompactPatBind(alHead(pats), bound))
	} else {
		return xarCompactPatBind(pats, bound)
	}
}

// Record bindings introduced by `(record (:k) (:k pat) (:k :opt pat [dflt]) (:k :default e) &open rest)` field specs.
// local
func xarCompactRecPatBind(fs any, bound any) any {
	if (!pairp(fs)) {
		return bound
	} else {
		f := alHead(fs)
		return xarCompactRecPatBind(
			alTail(fs),
			func() any {
				if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
					ks := alStr(alHead(f))
					isKw := ((alLen(ks) > 1) && (alAt(ks, 0) == 58))
					tail := alTail(f)
					t0Low := func() any { if (pairp(tail) && symbolp(alHead(tail)) && (!(alHead(tail) == nil))) { return stringDowncase(alStr(alHead(tail))) }; return "" }()
					if (alTruthy(isKw) && ((tail == nil) || alEqual(t0Low, ":default"))) {
						pun := stringDowncase(alSub(ks, 1, alLen(ks)))
						if (alEqual(pun, "_") || alEqual(pun, "t") || alEqual(pun, "nil")) {
							return bound
						} else {
							return alPut(bound, pun, true)
						}
					} else if (alEqual(t0Low, ":opt") && pairp(alTail(tail))) {
						return xarCompactPatBind(alHead(alTail(tail)), bound)
					} else if pairp(tail) {
						return xarCompactPatBind(alHead(tail), bound)
					} else {
						return bound
					}
				} else if (symbolp(f) && (!(f == nil)) && (!(alEqual(stringDowncase(alStr(f)), "&open")))) {
					return xarCompactPatBind(f, bound)
				} else {
					return bound
				}
			}(),
		)
	}
}

// Record variable symbols bound by a `match` pattern (skipping literals, quotes, `_`, `nil`, `t`) so
// body rewrites respect shadowing.
func xarCompactPatBind(pat any, bound any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return bound
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") || alEqual(nm, "nil") || alEqual(nm, "t")) {
			return bound
		} else {
			return alPut(bound, nm, true)
		}
	} else if (!pairp(pat)) {
		return bound
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
		return bound
	} else if (symbolp(alHead(pat)) && alEq(alHead(pat), alSym("record"))) {
		return xarCompactRecPatBind(alTail(pat), bound)
	} else if symbolp(alHead(pat)) {
		return xarCompactPatBindList(alTail(pat), bound)
	} else {
		return bound
	}
}

// Apply semantics-preserving compact canonicalization to every expression in a list.
func xarCompactExprListCtx(xs any, bound any, stbl any, modCtx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xarCompactExprListCtx(
			alTail(xs),
			bound,
			stbl,
			modCtx,
			alCons(xarCompactExprCtx(alHead(xs), bound, stbl, modCtx), acc),
		)
	}
}

// Compact parallel `let`/`par-let` binding RHS expressions under the outer shadow set while
// accumulating newly bound names.
func xarCompactLetBndsCtx(bnds any, outerBound any, curBound any, stbl any, modCtx any, acc any) (any, any) {
	if (bnds == nil) {
		return reverse(acc), curBound
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			lhs := alHead(b)
			rhs2 := xarCompactExprCtx(alHead(alTail(b)), outerBound, stbl, modCtx)
			nb := alCons(lhs, alCons(rhs2, alTail(alTail(b))))
			nbound := xarCompactBindLhs(lhs, curBound)
			return xarCompactLetBndsCtx(alTail(bnds), outerBound, nbound, stbl, modCtx, alCons(nb, acc))
		} else {
			return xarCompactLetBndsCtx(
				alTail(bnds),
				outerBound,
				xarCompactBindLhs(b, curBound),
				stbl,
				modCtx,
				alCons(b, acc),
			)
		}
	}
}

// Compact sequential `let*` bindings, extending the lexical shadow set after each binding.
func xarCompactLetstarBndsCtx(bnds any, bound any, stbl any, modCtx any, acc any) (any, any) {
	if (bnds == nil) {
		return reverse(acc), bound
	} else {
		b := alHead(bnds)
		if (pairp(b) && pairp(alTail(b))) {
			lhs := alHead(b)
			rhs2 := xarCompactExprCtx(alHead(alTail(b)), bound, stbl, modCtx)
			nb := alCons(lhs, alCons(rhs2, alTail(alTail(b))))
			nbound := xarCompactBindLhs(lhs, bound)
			return xarCompactLetstarBndsCtx(alTail(bnds), nbound, stbl, modCtx, alCons(nb, acc))
		} else {
			return xarCompactLetstarBndsCtx(
				alTail(bnds),
				xarCompactBindLhs(b, bound),
				stbl,
				modCtx,
				alCons(b, acc),
			)
		}
	}
}

// Compact every test and body expression across all `(cond ...)` clauses.
func xarCompactCondClausesCtx(clauses any, bound any, stbl any, modCtx any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xarProperListP(cl))) {
			return xarCompactCondClausesCtx(
				alTail(clauses),
				bound,
				stbl,
				modCtx,
				alCons(xarCompactExprListCtx(cl, bound, stbl, modCtx, nil), acc),
			)
		} else {
			return xarCompactCondClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(cl, acc))
		}
	}
}

// Compact `case` clause bodies while leaving the literal key patterns in clause heads untouched.
func xarCompactCaseClausesCtx(clauses any, bound any, stbl any, modCtx any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xarProperListP(cl))) {
			ncl := alCons(alHead(cl), xarCompactExprListCtx(alTail(cl), bound, stbl, modCtx, nil))
			return xarCompactCaseClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(ncl, acc))
		} else {
			return xarCompactCaseClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(cl, acc))
		}
	}
}

// Compact `match` clause `:when` guards and bodies under each clause's pattern-extended shadow set.
func xarCompactMatchClausesCtx(clauses any, bound any, stbl any, modCtx any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xarProperListP(cl)) && pairp(alTail(cl))) {
			pat, hasG, guard, body := xarSplitMatchClause(cl)
			cbound := xarCompactPatBind(pat, bound)
			body2 := xarCompactExprListCtx(body, cbound, stbl, modCtx, nil)
			ncl := func() any { if alTruthy(hasG) { return alCons(pat, alCons(alHead(alTail(cl)), alCons(xarCompactExprCtx(guard, cbound, stbl, modCtx), body2))) }; return alCons(pat, body2) }()
			return xarCompactMatchClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(ncl, acc))
		} else {
			return xarCompactMatchClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(cl, acc))
		}
	}
}

// Compact `recv-match` `:after` timeout clauses and pattern-guarded message clauses.
func xarCompactRecvClausesCtx(clauses any, bound any, stbl any, modCtx any, acc any) any {
	if (clauses == nil) {
		return reverse(acc)
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xarProperListP(cl))) {
			if (pairp(alHead(cl)) &&
				symbolp(alHead(alHead(cl))) &&
				alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after")) {
				a0 := alHead(cl)
				na0 := func() any { if pairp(alTail(a0)) { return alCons(alHead(a0), alCons(xarCompactExprCtx(alHead(alTail(a0)), bound, stbl, modCtx), alTail(alTail(a0)))) }; return a0 }()
				ncl := alCons(na0, xarCompactExprListCtx(alTail(cl), bound, stbl, modCtx, nil))
				return xarCompactRecvClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(ncl, acc))
			} else {
				pat, hasG, guard, body := xarSplitMatchClause(cl)
				cbound := xarCompactPatBind(pat, bound)
				body2 := xarCompactExprListCtx(body, cbound, stbl, modCtx, nil)
				ncl := func() any { if alTruthy(hasG) { return alCons(pat, alCons(alHead(alTail(cl)), alCons(xarCompactExprCtx(guard, cbound, stbl, modCtx), body2))) }; return alCons(pat, body2) }()
				return xarCompactRecvClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(ncl, acc))
			}
		} else {
			return xarCompactRecvClausesCtx(alTail(clauses), bound, stbl, modCtx, alCons(cl, acc))
		}
	}
}

// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
// type parameters), capability/effect header, and body forms.
func xarCompactRetRestTpEv(rest any, bound any, stbl any, tpset any, evset any, modCtx any) any {
	hasRet, rawRet, hasCap, capSpec, reqs, ens, decs, _ := xarSplitDefunPartsEv(rest, evset)
	afterRetList := func() any {
		if alTruthy(hasRet) {
			r2 := alTail(alTail(rest))
			if alTruthy(hasCap) {
				return alTail(r2)
			} else {
				return r2
			}
		} else if alTruthy(hasCap) {
			return alTail(rest)
		} else {
			return rest
		}
	}()
	compRest := func() any { if ((hasRet == nil) && (hasCap == nil) && (reqs == nil) && (ens == nil) && (decs == nil)) { return xarCompactExprListCtx(rest, bound, stbl, modCtx, nil) }; return xarCompactExprListCtx(afterRetList, bound, stbl, modCtx, nil) }()
	withCap := func() any { if alTruthy(hasCap) { return alCons(capSpec, compRest) }; return compRest }()
	if (!alTruthy(hasRet)) {
		return withCap
	} else {
		rbase, hasRp, rpred := xarSplitRetRefinementTp(rawRet, stbl, tpset, modCtx)
		nret := func() any { if alTruthy(hasRp) { return []any{rbase, xarCompactExprCtx(rpred, alPut(bound, "result", true), stbl, modCtx)} }; return rawRet }()
		return alCons(alSym("->"), alCons(nret, withCap))
	}
}

// Compact a function/lambda's optional return refinement predicate (with `result` bound and local
// type parameters), static capability header, and body forms.
func xarCompactRetRestTp(rest any, bound any, stbl any, tpset any, modCtx any) any {
	return xarCompactRetRestTpEv(rest, bound, stbl, tpset, nil, modCtx)
}

// Compact a function/lambda's optional return refinement predicate (with `result` bound), capability
// header, and body forms.
func xarCompactRetRestCtx(rest any, bound any, stbl any, modCtx any) any {
	return xarCompactRetRestTp(rest, bound, stbl, nil, modCtx)
}

// Quasiquote depth-aware walker for AST compact rewriting (Sol-5):
// never rewrites heads or keywords inside quasiquoted data; only rewrites active unquoted code at depth 1.
func xarCompactQqCtx(expr any, depth any, bound any, stbl any, modCtx any) any {
	if (!pairp(expr)) {
		return expr
	} else if (symbolp(alHead(expr)) && alTruthy(xarProperListP(expr)) && (xarProperListLen(expr) == 2)) {
		hn := alStr(alHead(expr))
		if alEqual(hn, "quasiquote") {
			return []any{
				alHead(expr),
				xarCompactQqCtx(alHead(alTail(expr)), alWrap((depth + 1)), bound, stbl, modCtx),
			}
		} else if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
			if (depth == 1) {
				return []any{alHead(expr), xarCompactExprCtx(alHead(alTail(expr)), bound, stbl, modCtx)}
			} else {
				return []any{
					alHead(expr),
					xarCompactQqCtx(alHead(alTail(expr)), alWrap((depth - 1)), bound, stbl, modCtx),
				}
			}
		} else {
			return alCons(xarCompactQqCtx(alHead(expr), depth, bound, stbl, modCtx), xarCompactQqCtx(alTail(expr), depth, bound, stbl, modCtx))
		}
	} else {
		return alCons(xarCompactQqCtx(alHead(expr), depth, bound, stbl, modCtx), xarCompactQqCtx(alTail(expr), depth, bound, stbl, modCtx))
	}
}

// AST-level compact canonicalizer rewriting exact aliases (`mv-let`->`bind`, 0-arg `make-map`->`map`,
// Strip any leading `mod/` prefix from a symbol name so qualified `lib/macros.aln` binders are recognized.
// local
func xarCompactBaseName(s string) string {
	n := alLen(s)
	return xarCompactBaseNameLoop(s, alWrap((n - 1)), n)
}

// Tail-recursive backward scan for `/` in `xar-compact-base-name`.
// local
func xarCompactBaseNameLoop(s string, i int64, n int64) string {
	if (i < 0) {
		return s
	} else if (alAt(s, i) == 47) {
		return alSub(s, alWrap((i + 1)), n)
	} else {
		return xarCompactBaseNameLoop(s, alWrap((i - 1)), n)
	}
}

// Rewrite `let-some` / `let-result` (both standard and 2-ctor forms) with sequential `let*` scoping.
// local
func xarCompactLetAdtCtx(hd any, args any, bound any, stbl any, modCtx any) any {
	if (pairp(args) &&
		pairp(alHead(args)) &&
		pairp(alHead(alHead(args))) &&
		alTruthy(xarProperListP(alHead(args)))) {
		bnds2, bound2 := xarCompactLetstarBndsCtx(alHead(args), bound, stbl, modCtx, nil)
		return alCons(hd, alCons(bnds2, xarCompactExprListCtx(alTail(args), bound2, stbl, modCtx, nil)))
	} else if (pairp(args) && pairp(alTail(args)) && alTruthy(xarProperListP(alHead(alTail(args))))) {
		bnds2, bound2 := xarCompactLetstarBndsCtx(alHead(alTail(args)), bound, stbl, modCtx, nil)
		return alCons(hd, alCons(alHead(args), alCons(bnds2, xarCompactExprListCtx(alTail(alTail(args)), bound2, stbl, modCtx, nil))))
	} else {
		return alCons(hd, xarCompactExprListCtx(args, bound, stbl, modCtx, nil))
	}
}

// Compact single-binding `(x e)` or multi-binding `((x e) ((y T) e2) ...)` `if-some`/`when-some`/`if-let`/`when-let`.
// local
func xarCompactSomeFormCtx(hd any, bhn any, args any, bound any, stbl any, modCtx any) any {
	bnds := alHead(args)
	rest := alTail(args)
	isIf := (alEqual(bhn, "if-some") || alEqual(bhn, "if-let"))
	nbnds, bound2 := func() any {
	if (symbolp(alHead(bnds)) && pairp(alTail(bnds))) {
		rhs2 := xarCompactExprCtx(alHead(alTail(bnds)), bound, stbl, modCtx)
		return alValues(alCons(alHead(bnds), alCons(rhs2, alTail(alTail(bnds)))), xarCompactBindLhs(alHead(bnds), bound))
	} else {
		return xarCompactLetstarBndsCtx(bnds, bound, stbl, modCtx, nil)
	}
}()
	if (alTruthy(isIf) && pairp(rest) && pairp(alTail(rest))) {
		return alCons(hd, alCons(nbnds, alCons(xarCompactExprCtx(alHead(rest), bound2, stbl, modCtx), alCons(xarCompactExprCtx(alHead(alTail(rest)), bound, stbl, modCtx), xarCompactExprListCtx(alTail(alTail(rest)), bound, stbl, modCtx, nil)))))
	} else {
		return alCons(hd, alCons(nbnds, xarCompactExprListCtx(rest, bound2, stbl, modCtx, nil)))
	}
}

// Canonicalize an expression AST by rewriting long-form builtins (`defun`->`def`, `mv-let`->`bind`,
// `string-append`->`cat`, etc.) while respecting lexical shadowing.
func xarCompactExprCtx(expr any, bound any, stbl any, modCtx any) any {
	if ((!pairp(expr)) || (!alTruthy(xarProperListP(expr)))) {
		return expr
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (!symbolp(hd)) {
			return alCons(xarCompactExprCtx(hd, bound, stbl, modCtx), xarCompactExprListCtx(args, bound, stbl, modCtx, nil))
		} else {
			hn := alStr(hd)
			bhn := xarCompactBaseName(hn)
			if alTruthy(xarStrEq2(hn, "quote", "__xa_vec_lit")) {
				return expr
			} else if (alEqual(hn, "quasiquote") && (xarProperListLen(args) == 1)) {
				return []any{hd, xarCompactQqCtx(alHead(args), 1, bound, stbl, modCtx)}
			} else if (alTruthy(xarStrEq2(hn, "mv-let", "bind")) && pairp(args) && pairp(alTail(args))) {
				vars := alHead(args)
				prod2 := xarCompactExprCtx(alHead(alTail(args)), bound, stbl, modCtx)
				bound2 := xarCompactBindVarList(vars, bound)
				body2 := xarCompactExprListCtx(alTail(alTail(args)), bound2, stbl, modCtx, nil)
				return alCons(alSym("bind"), alCons(vars, alCons(prod2, body2)))
			} else if (alTruthy(xarStrEq2(hn, "let", "par-let")) &&
				pairp(args) &&
				alTruthy(xarProperListP(alHead(args)))) {
				bnds2, bound2 := xarCompactLetBndsCtx(alHead(args), bound, bound, stbl, modCtx, nil)
				return alCons(func() any { if alEqual(hn, "par-let") { return alSym("par-let") }; return alSym("let") }(), alCons(bnds2, xarCompactExprListCtx(alTail(args), bound2, stbl, modCtx, nil)))
			} else if ((alEqual(hn, "let*") || alEqual(bhn, "let-ok") || alEqual(bhn, "and-let*")) &&
				pairp(args) &&
				alTruthy(xarProperListP(alHead(args)))) {
				bnds2, bound2 := xarCompactLetstarBndsCtx(alHead(args), bound, stbl, modCtx, nil)
				return alCons(hd, alCons(bnds2, xarCompactExprListCtx(alTail(args), bound2, stbl, modCtx, nil)))
			} else if (alEqual(bhn, "let-some") || alEqual(bhn, "let-result")) {
				return xarCompactLetAdtCtx(hd, args, bound, stbl, modCtx)
			} else if (alEqual(bhn, "do-with") &&
				pairp(args) &&
				pairp(alTail(args)) &&
				alTruthy(xarProperListP(alHead(alTail(args))))) {
				bf2 := xarCompactExprCtx(alHead(args), bound, stbl, modCtx)
				bnds2, bound2 := xarCompactLetstarBndsCtx(alHead(alTail(args)), bound, stbl, modCtx, nil)
				return alCons(hd, alCons(bf2, alCons(bnds2, xarCompactExprListCtx(alTail(alTail(args)), bound2, stbl, modCtx, nil))))
			} else if (alEqual(bhn, "as->") && pairp(args) && pairp(alTail(args))) {
				e2 := xarCompactExprCtx(alHead(args), bound, stbl, modCtx)
				nm := alHead(alTail(args))
				bound2 := xarCompactBindLhs(nm, bound)
				return alCons(hd, alCons(e2, alCons(nm, xarCompactExprListCtx(alTail(alTail(args)), bound2, stbl, modCtx, nil))))
			} else if (alEqual(hn, "lambda") && pairp(args)) {
				params := alHead(args)
				bound2 := xarCompactBindParams(params, bound)
				params2 := xarCompactParamsListCtx(params, bound2, stbl, modCtx, nil)
				rest2 := xarCompactRetRestCtx(alTail(args), bound2, stbl, modCtx)
				return alCons(alSym("lambda"), alCons(params2, rest2))
			} else if alEqual(hn, "cond") {
				return alCons(alSym("cond"), xarCompactCondClausesCtx(args, bound, stbl, modCtx, nil))
			} else if (alEqual(hn, "case") && pairp(args)) {
				return alCons(alSym("case"), alCons(xarCompactExprCtx(alHead(args), bound, stbl, modCtx), xarCompactCaseClausesCtx(alTail(args), bound, stbl, modCtx, nil)))
			} else if (alEqual(hn, "match") && pairp(args)) {
				return alCons(alSym("match"), alCons(xarCompactExprCtx(alHead(args), bound, stbl, modCtx), xarCompactMatchClausesCtx(alTail(args), bound, stbl, modCtx, nil)))
			} else if (alEqual(hn, "recv-match") && pairp(args)) {
				return alCons(alSym("recv-match"), xarCompactRecvClausesCtx(args, bound, stbl, modCtx, nil))
			} else if ((alEqual(bhn, "if-some") ||
					alEqual(bhn, "when-some") ||
					alEqual(bhn, "if-let") ||
					alEqual(bhn, "when-let")) &&
				pairp(args) &&
				pairp(alHead(args)) &&
				alTruthy(xarProperListP(alHead(args)))) {
				return xarCompactSomeFormCtx(hd, bhn, args, bound, stbl, modCtx)
			} else if ((alEqual(hn, "if-match") || alEqual(hn, "when-match")) && pairp(args) && pairp(alTail(args))) {
				pat := alHead(args)
				scrut2 := xarCompactExprCtx(alHead(alTail(args)), bound, stbl, modCtx)
				bound2 := xarCompactPatBind(pat, bound)
				rest := alTail(alTail(args))
				if (alEqual(hn, "if-match") && pairp(rest) && pairp(alTail(rest))) {
					return alCons(hd, alCons(pat, alCons(scrut2, alCons(xarCompactExprCtx(alHead(rest), bound2, stbl, modCtx), alCons(xarCompactExprCtx(alHead(alTail(rest)), bound, stbl, modCtx), xarCompactExprListCtx(alTail(alTail(rest)), bound, stbl, modCtx, nil))))))
				} else {
					return alCons(hd, alCons(pat, alCons(scrut2, xarCompactExprListCtx(rest, bound2, stbl, modCtx, nil))))
				}
			} else if (alEqual(hn, "pack-dyn") && pairp(args) && pairp(alTail(args))) {
				return alCons(hd, alCons(alHead(args), xarCompactExprListCtx(alTail(args), bound, stbl, modCtx, nil)))
			} else if alTruthy(xarStrEq2(hn, "with-arena", "->>")) {
				return alCons(hd, xarCompactExprListCtx(args, bound, stbl, modCtx, nil))
			} else if (alEqual(hn, "make-map") && (args == nil)) {
				if (alHas(bound, "make-map") || alHas(bound, "map")) {
					return expr
				} else {
					return []any{alSym("map")}
				}
			} else {
				ren := func() any { if alHas(bound, hn) { return nil }; return xarCompactRenameBuiltin(hn) }()
				nhd := func() any { if ((!(ren == nil)) && (!(alHas(bound, alStr(ren))))) { return ren }; return hd }()
				return alCons(nhd, xarCompactExprListCtx(args, bound, stbl, modCtx, nil))
			}
		}
	}
}

// Canonicalize top-level declarations (`defun`->`def`, `defun-local`->`def-`, `defstruct`->`struct`)
// with top-level shadow bindings seeded in `top-bound`.
func xarCompactTopFormCtxB(f any, topBound any, stbl any, modCtx any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && alTruthy(xarProperListP(f)))) {
		return xarCompactExprCtx(f, topBound, stbl, modCtx)
	} else {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		if ((alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-")) &&
			(flen >= 3) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			_, _, tps0 := xarSplitFnHdr(alHead(alTail(f)))
			tps, evs := xarPartitionTparams(tps0)
			nhd := func() any { if alTruthy(xarStrEq2(hn, "defun", "def")) { return alSym("def") }; return alSym("def-") }()
			fname := alHead(alTail(f))
			tpset := func() any { if (tps == nil) { return nil }; return xarTparamStrsToSet(tps, map[any]any{}) }()
			evset := func() any { if (evs == nil) { return nil }; return xarTparamStrsToSet(evs, map[any]any{}) }()
			params := alHead(alTail(alTail(f)))
			rest := alTail(alTail(alTail(f)))
			bound := xarCompactBindParams(params, topBound)
			params2 := xarCompactParamsListCtx(params, bound, stbl, modCtx, nil)
			rest2 := xarCompactRetRestTpEv(rest, bound, stbl, tpset, evset, modCtx)
			return alCons(nhd, alCons(fname, alCons(params2, rest2)))
		} else if alTruthy(xarTraitFormP(f)) {
			return f
		} else if alTruthy(xarT15AssocP(f)) {
			return f
		} else if (alTruthy(xarImplFormP(f)) && alTruthy(xarImplParamP(f))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(alHead(alTail(alTail(f))), xarMapList(
				alTail(alTail(alTail(f))),
				func(d any) any {
					return xarCompactTopFormCtxB(d, topBound, stbl, modCtx)
				},
			))))
		} else if alTruthy(xarImplFormP(f)) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), xarMapList(
				alTail(alTail(f)),
				func(d any) any {
					return xarCompactTopFormCtxB(d, topBound, stbl, modCtx)
				},
			)))
		} else if (alEqual(hn, "defmacro") && (flen >= 4) && symbolp(alHead(alTail(f)))) {
			params := alHead(alTail(alTail(f)))
			body := alTail(alTail(alTail(f)))
			bound := xarCompactBindParams(params, topBound)
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(params, xarCompactExprListCtx(body, bound, stbl, modCtx, nil))))
		} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return alCons(alSym("struct"), alTail(f))
		} else if (alEqual(hn, "data") &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return f
		} else if (alEqual(hn, "type") &&
			(flen >= 3) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return f
		} else if alTruthy(xarT21aNewtypeFormP(f)) {
			return f
		} else if alTruthy(xarStrEq2(hn, "export", "import")) {
			return f
		} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			mpfx := stringDowncase(alStr(alHead(alTail(f))))
			return alCons(alSym("module"), alCons(alHead(alTail(f)), xarCompactFormsCtxLoop(alTail(alTail(f)), topBound, stbl, xarModCtxEmpty(mpfx), nil)))
		} else {
			return xarCompactExprCtx(f, topBound, stbl, modCtx)
		}
	}
}

// Canonicalize a top-level declaration without pre-seeded top-level shadow bindings.
func xarCompactTopFormCtx(f any, stbl any, modCtx any) any {
	return xarCompactTopFormCtxB(f, map[any]any{}, stbl, modCtx)
}

// Inner loop for `xar-compact-forms-ctx` carrying top-level shadow bindings across forms.
func xarCompactFormsCtxLoop(forms any, topBound any, stbl any, modCtx any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		mctx2 := func() any { if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import")) { return xarModCtxApplyImport(modCtx, f, stbl) }; return modCtx }()
		return xarCompactFormsCtxLoop(
			alTail(forms),
			topBound,
			stbl,
			mctx2,
			alCons(xarCompactTopFormCtxB(f, topBound, stbl, modCtx), acc),
		)
	}
}

// Canonicalize a sequence of top-level forms while propagating `(import ...)` context and
// top-level user definitions (`def`/`defmacro`/`data`/`struct`) for shadow-safe renaming.
func xarCompactFormsCtx(forms any, stbl any, modCtx any, acc any) any {
	return xarCompactFormsCtxLoop(forms, xarCsCollectTopfns(forms), stbl, modCtx, acc)
}

// Tail-recursive flat formatter (handles strings with escapes, 'quote, #(vec), dotted pairs)
// Split a cons chain into its reversed proper elements and dotted tail, stopping before
// `__xa_vec_lit` tails.
func xarFmtCollectList(cur any, acc any) any {
	if (pairp(cur) && (!(symbolp(alHead(cur)) && alEq(alHead(cur), alSym("__xa_vec_lit"))))) {
		return xarFmtCollectList(alTail(cur), alCons(alHead(cur), acc))
	} else {
		return alCons(acc, cur)
	}
}

// Push reversed list elements separated by spaces onto the flat formatter's explicit work stack.
func xarFmtPushRevElems(relems any, stk any) any {
	if (relems == nil) {
		return stk
	} else {
		nxt := alTail(relems)
		s1 := alCons(alCons(1, alHead(relems)), stk)
		s2 := func() any { if (nxt == nil) { return s1 }; return alCons(alCons(0, " "), s1) }()
		return xarFmtPushRevElems(nxt, s2)
	}
}

// Tail-recursive stack machine serializing an S-expression onto a single line with escaped strings,
// `'quote`, `#(vec)`, and dotted pairs.
func xarFmtCompactFlatLoop(stk any, out any) any {
	if (stk == nil) {
		return bytesConcat(reverse(out))
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		tag := alHead(top)
		item := alTail(top)
		if (tag == 0) {
			return xarFmtCompactFlatLoop(rem, alCons(item, out))
		} else if (item == nil) {
			return xarFmtCompactFlatLoop(rem, alCons("nil", out))
		} else if alEq(item, true) {
			return xarFmtCompactFlatLoop(rem, alCons("t", out))
		} else if symbolp(item) {
			return xarFmtCompactFlatLoop(rem, alCons(formatSexp(item), out))
		} else if numberp(item) {
			return xarFmtCompactFlatLoop(rem, alCons(alStr(item), out))
		} else if f64p(item) {
			return xarFmtCompactFlatLoop(rem, alCons(alStr(item), out))
		} else if stringp(item) {
			return xarFmtCompactFlatLoop(rem, alCons(formatSexp(item), out))
		} else if vecp(item) {
			relems := reverse(xarVecToList(item))
			s1 := alCons(alCons(0, ")"), rem)
			s2 := xarFmtPushRevElems(relems, s1)
			return xarFmtCompactFlatLoop(s2, alCons("#(", out))
		} else if pairp(item) {
			if (symbolp(alHead(item)) &&
				alEq(alHead(item), alSym("quote")) &&
				pairp(alTail(item)) &&
				(alTail(alTail(item)) == nil)) {
				return xarFmtCompactFlatLoop(alCons(alCons(1, alHead(alTail(item))), rem), alCons("'", out))
			} else if (symbolp(alHead(item)) &&
				alEq(alHead(item), alSym("__xa_vec_lit")) &&
				alTruthy(xarProperListP(alTail(item)))) {
				relems := reverse(alTail(item))
				s1 := alCons(alCons(0, ")"), rem)
				s2 := xarFmtPushRevElems(relems, s1)
				return xarFmtCompactFlatLoop(s2, alCons("#(", out))
			} else if (symbolp(alHead(item)) &&
				(alEq(alHead(item), alSym("fn")) || alEq(alHead(item), alSym("function"))) &&
				pairp(alTail(item)) &&
				(alHead(alTail(item)) == nil) &&
				pairp(alTail(alTail(item))) &&
				(alTail(alTail(alTail(item))) == nil)) {
				return xarFmtCompactFlatLoop(
					alCons(alCons(0, alCat("(", alStr(alHead(item)), " () ")), alCons(alCons(1, alHead(alTail(alTail(item)))), alCons(alCons(0, ")"), rem))),
					out,
				)
			} else if (symbolp(alHead(item)) &&
				(alEq(alHead(item), alSym("fn")) || alEq(alHead(item), alSym("function"))) &&
				(xarProperListLen(item) == 4) &&
				alTruthy(xarEffSpecValidP(nth(3, item))) &&
				((alHead(alTail(item)) == nil) || (nth(3, item) == nil))) {
				pitem := alHead(alTail(item))
				ritem := nth(2, item)
				eitem := nth(3, item)
				sEnd := func() any { if (eitem == nil) { return alCons(alCons(0, " ())"), rem) }; return alCons(alCons(0, " "), alCons(alCons(1, eitem), alCons(alCons(0, ")"), rem))) }()
				sRet := alCons(alCons(0, " "), alCons(alCons(1, ritem), sEnd))
				sPar := func() any { if (pitem == nil) { return alCons(alCons(0, alCat("(", alStr(alHead(item)), " ()")), sRet) }; return alCons(alCons(0, alCat("(", alStr(alHead(item)), " ")), alCons(alCons(1, pitem), sRet)) }()
				return xarFmtCompactFlatLoop(sPar, out)
			} else {
				col := xarFmtCollectList(item, nil)
				relems := alHead(col)
				tail := alTail(col)
				s1 := alCons(alCons(0, ")"), rem)
				s2 := func() any { if (tail == nil) { return s1 }; return alCons(alCons(0, " . "), alCons(alCons(1, tail), s1)) }()
				s3 := xarFmtPushRevElems(relems, s2)
				return xarFmtCompactFlatLoop(s3, alCons("(", out))
			}
		} else {
			return xarFmtCompactFlatLoop(rem, alCons(formatSexp(item), out))
		}
	}
}

// Format an S-expression as a single flat canonical line.
func xarFmtCompactFlat(val any) any {
	return xarFmtCompactFlatLoop([]any{alCons(1, val)}, nil)
}

// Prevent single-line collapsing when an empty parameter/binding list (`nil`) must print as `()` via
// multi-line formatting.
func xarFmtCompactHasEmptyBindlistP(node any) any {
	if (pairp(node) && symbolp(alHead(node))) {
		hn := alStr(alHead(node))
		if (alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) {
			return (pairp(alTail(node)) && pairp(alTail(alTail(node))) && (alHead(alTail(alTail(node))) == nil))
		} else if (alEqual(hn, "lambda") ||
			alEqual(hn, "let") ||
			alEqual(hn, "par-let") ||
			alEqual(hn, "let*") ||
			alEqual(hn, "bind") ||
			alEqual(hn, "mv-let")) {
			return (pairp(alTail(node)) && (alHead(alTail(node)) == nil))
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Format a parameter or binder list, printing empty `nil` as `()` instead of `nil`.
func xarFmtCompactParams(ps any) any {
	if (ps == nil) {
		return "()"
	} else {
		return xarFmtCompactFlat(ps)
	}
}

// Format a sequence of indented child forms separated by a precomputed newline-and-padding string.
func xarFmtCompactItems(items any, col any, sep any, acc any) any {
	if (items == nil) {
		return bytesConcat(reverse(acc))
	} else {
		s := xarFmtCompactNode(alHead(items), col)
		return xarFmtCompactItems(alTail(items), col, sep, alCons(s, alCons(sep, acc)))
	}
}

// Pretty-print a `let`/`let*` binding pair on one line if it fits within column limits, or break
// before its RHS.
func xarFmtCompactBinding(b any, bcol any) any {
	bflat := xarFmtCompactFlat(b)
	if ((alLen(bflat) <= 72) && (alWrap((bcol + alLen(bflat))) <= 96)) {
		return bflat
	} else if (pairp(b) && alTruthy(xarProperListP(b)) && (xarProperListLen(b) == 2)) {
		lhsS := xarFmtCompactFlat(alHead(b))
		rhs := alHead(alTail(b))
		rhsCol := alWrap((bcol + alWrap((alLen(lhsS) + 2))))
		if (rhsCol <= 60) {
			return alCat("(", lhsS, " ", xarFmtCompactNode(rhs, rhsCol), ")")
		} else {
			return alCat("(", lhsS, "\n", xarSpacesLoop(alWrap((bcol + 2)), nil), xarFmtCompactNode(rhs, alWrap((bcol + 2))), ")")
		}
	} else {
		return bflat
	}
}

// Pretty-print a `let`/`let*` binding list with each binding aligned at the opening binding column.
func xarFmtCompactBindings(bnds any, bcol any, first any, acc any) any {
	if (bnds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		bs := xarFmtCompactBinding(alHead(bnds), bcol)
		pfx := func() any { if alTruthy(first) { return "" }; return alCat("\n", xarSpacesLoop(bcol, nil)) }()
		return xarFmtCompactBindings(alTail(bnds), bcol, nil, alCons(bs, alCons(pfx, acc)))
	}
}

// Pretty-print a `cond`/`case`/`match` clause flat when short, or with indented body lines when long.
func xarFmtCompactClause(cl any, col any) any {
	cflat := xarFmtCompactFlat(cl)
	if ((alLen(cflat) <= 72) && (alWrap((col + alLen(cflat))) <= 96)) {
		return cflat
	} else if (pairp(cl) && alTruthy(xarProperListP(cl))) {
		headS := xarFmtCompactNode(alHead(cl), alWrap((col + 1)))
		sep := alCat("\n", xarSpacesLoop(alWrap((col + 2)), nil))
		bodyS := xarFmtCompactItems(alTail(cl), alWrap((col + 2)), sep, nil)
		return alCat("(", headS, bodyS, ")")
	} else {
		return cflat
	}
}

// Pretty-print a sequence of `cond`/`case`/`match` clauses separated by a newline and indentation.
func xarFmtCompactClauses(clauses any, col any, sep any, acc any) any {
	if (clauses == nil) {
		return bytesConcat(reverse(acc))
	} else {
		cs := xarFmtCompactClause(alHead(clauses), col)
		return xarFmtCompactClauses(alTail(clauses), col, sep, alCons(cs, alCons(sep, acc)))
	}
}

// Pretty-print `def`/`def-`/`defun`/`lambda` keeping name, params, optional `-> RetType`, and
// capability/effect spec on the header line.
func xarFmtCompactDefun(hn any, node any, col any) any {
	isLam := alEqual(hn, "lambda")
	evset := func() any {
		if ((!alTruthy(isLam)) && alTruthy(xarFnHdrP(alHead(alTail(node))))) {
			_, _, tps0 := xarSplitFnHdr(alHead(alTail(node)))
			_, evs := xarPartitionTparams(tps0)
			if (evs == nil) {
				return nil
			} else {
				return xarTparamStrsToSet(evs, map[any]any{})
			}
		} else {
			return nil
		}
	}()
	params := func() any { if alTruthy(isLam) { return alHead(alTail(node)) }; return alHead(alTail(alTail(node))) }()
	pstr := xarFmtCompactParams(params)
	hdr0 := func() any { if alTruthy(isLam) { return alCat("(lambda ", pstr) }; return alCat("(", hn, " ", xarFmtCompactFlat(alHead(alTail(node))), " ", pstr) }()
	rest := func() any { if alTruthy(isLam) { return alTail(alTail(node)) }; return alTail(alTail(alTail(node))) }()
	hasRet := (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEq(alHead(rest), alSym("->")) &&
		pairp(alTail(rest)) &&
		pairp(alTail(alTail(rest))))
	hdr1 := func() any { if alTruthy(hasRet) { return alCat(hdr0, " -> ", xarFmtCompactFlat(alHead(alTail(rest)))) }; return hdr0 }()
	rest1 := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
	hasCap := alAnd(
		pairp(rest1),
		func() any {
			return alAnd(
				alOr(
					xarCapSpecValidEvP(alHead(rest1), evset),
					func() any {
						return xarT18bEffArgP(alHead(rest1))
					},
				),
				func() any {
					return pairp(alTail(rest1))
				},
			)
		},
	)
	hdr := func() any { if alTruthy(hasCap) { return alCat(hdr1, " ", xarFmtCompactFlat(alHead(rest1))) }; return hdr1 }()
	body := func() any { if alTruthy(hasCap) { return alTail(rest1) }; return rest1 }()
	bcol := alWrap((col + 2))
	sep := alCat("\n", xarSpacesLoop(bcol, nil))
	return alCat(hdr, xarFmtCompactItems(body, bcol, sep, nil), ")")
}

// Pretty-print `let`/`par-let`/`let*` with column-aligned bindings and 2-space indented body forms.
func xarFmtCompactLet(hn any, node any, col any) any {
	bnds := alHead(alTail(node))
	body := alTail(alTail(node))
	bcol := alWrap((col + func() any {
		if alEqual(hn, "let") {
			return 6
		} else if alEqual(hn, "let*") {
			return 7
		} else {
			return 10
		}
	}()))
	bndsS := func() any { if (bnds == nil) { return "()" }; return alCat("(", xarFmtCompactBindings(bnds, bcol, true, nil), ")") }()
	bodyCol := alWrap((col + 2))
	sep := alCat("\n", xarSpacesLoop(bodyCol, nil))
	return alCat("(", hn, " ", bndsS, xarFmtCompactItems(body, bodyCol, sep, nil), ")")
}

// Pretty-print `bind`/`mv-let`, keeping short producer expressions on the header line and wrapping
// long ones.
func xarFmtCompactBind(hn any, node any, col any) any {
	varsS := xarFmtCompactParams(alHead(alTail(node)))
	prod := alHead(alTail(alTail(node)))
	body := alTail(alTail(alTail(node)))
	pflat := xarFmtCompactFlat(prod)
	bcol := alWrap((col + 2))
	sep := alCat("\n", xarSpacesLoop(bcol, nil))
	pfxLen := alWrap((alLen(hn) + alWrap((alLen(varsS) + 3))))
	prodS := func() any { if ((alLen(pflat) <= 64) && (alWrap((col + alWrap((pfxLen + alLen(pflat))))) <= 96)) { return alCat(" ", pflat) }; return alCat(sep, xarFmtCompactNode(prod, bcol)) }()
	return alCat("(", hn, " ", varsS, prodS, xarFmtCompactItems(body, bcol, sep, nil), ")")
}

// Pretty-print `(if test then else)` with the test on the header line and branches indented by 2
// spaces.
func xarFmtCompactIf(node any, col any) any {
	tst := alHead(alTail(node))
	thn := alHead(alTail(alTail(node)))
	elsRest := alTail(alTail(alTail(node)))
	tflat := xarFmtCompactFlat(tst)
	tstS := func() any { if (alWrap((col + alWrap((4 + alLen(tflat))))) <= 88) { return tflat }; return xarFmtCompactNode(tst, alWrap((col + 4))) }()
	bcol := alWrap((col + 2))
	sep := alCat("\n", xarSpacesLoop(bcol, nil))
	thnS := alCat(sep, xarFmtCompactNode(thn, bcol))
	elsS := func() any { if (elsRest == nil) { return "" }; return alCat(sep, xarFmtCompactNode(alHead(elsRest), bcol)) }()
	return alCat("(if ", tstS, thnS, elsS, ")")
}

// Break a `trait` or `impl` across lines while keeping its header flat on the first line: the trait
// header with any `:super` operand, or the impl header with a parameterized impl's constraint list.
func xarFmtCompactTraitImpl(node any, col any) string {
	isTrait := alEqual(alStr(alHead(node)), "trait")
	nhead := func() any {
		if (alTruthy(isTrait) &&
			pairp(alTail(alTail(node))) &&
			symbolp(alHead(alTail(alTail(node)))) &&
			alEqual(stringDowncase(alStr(alHead(alTail(alTail(node))))), ":super") &&
			pairp(alTail(alTail(alTail(node))))) {
			return 4
		} else if ((!alTruthy(isTrait)) && alTruthy(xarImplParamP(node))) {
			return 3
		} else {
			return 2
		}
	}()
	bcol := alWrap((col + 2))
	sep := alCat("\n", xarSpacesLoop(bcol, nil))
	return alCat("(", stringJoin(
		xarMapList(
			xarTakeN(node, nhead, nil),
			func(x any) any {
				return xarFmtCompactFlat(x)
			},
		),
		" ",
	), xarFmtCompactItems(xarDropN(node, nhead), bcol, sep, nil), ")")
}

// List remaining after dropping the first `n` elements.
// local
func xarDropN(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xarDropN(alTail(xs), alWrap((n - 1)))
	}
}

// First `n` elements of a list, in order.
// local
func xarTakeN(xs any, n int64, acc any) any {
	if ((n <= 0) || (!pairp(xs))) {
		return reverse(acc)
	} else {
		return xarTakeN(alTail(xs), alWrap((n - 1)), alCons(alHead(xs), acc))
	}
}

// Pretty-print any compact S-expression node, keeping forms under 72 chars (and column 96) flat and
// breaking special forms idiomatically.
func xarFmtCompactNode(node any, col any) any {
	if ((!pairp(node)) || (!alTruthy(xarProperListP(node)))) {
		return xarFmtCompactFlat(node)
	} else {
		hd := alHead(node)
		if (symbolp(hd) &&
			((alEq(hd, alSym("quote")) && pairp(alTail(node)) && (alTail(alTail(node)) == nil)) ||
				alEq(hd, alSym("__xa_vec_lit")))) {
			return xarFmtCompactFlat(node)
		} else {
			flat := xarFmtCompactFlat(node)
			flen := alLen(flat)
			shortOk := ((flen <= 72) &&
				(alWrap((col + flen)) <= 96) &&
				(!alTruthy(xarFmtCompactHasEmptyBindlistP(node))))
			if alTruthy(shortOk) {
				return flat
			} else if symbolp(hd) {
				hn := alStr(hd)
				len_2 := xarProperListLen(node)
				if ((alEqual(hn, "def") ||
						alEqual(hn, "def-") ||
						alEqual(hn, "defun") ||
						alEqual(hn, "defun-local")) &&
					(len_2 >= 3)) {
					return xarFmtCompactDefun(hn, node, col)
				} else if (alEqual(hn, "lambda") && (len_2 >= 2)) {
					return xarFmtCompactDefun(hn, node, col)
				} else if ((alEqual(hn, "struct") ||
						alEqual(hn, "defstruct") ||
						alEqual(hn, "data") ||
						alEqual(hn, "type")) &&
					(len_2 >= 2)) {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(", hn, " ", xarFmtCompactFlat(alHead(alTail(node))), xarFmtCompactItems(alTail(alTail(node)), bcol, sep, nil), ")")
				} else if ((alEqual(hn, "trait") && alTruthy(xarTraitFormP(node))) ||
					(alEqual(hn, "impl") && alTruthy(xarImplFormP(node)))) {
					return xarFmtCompactTraitImpl(node, col)
				} else if alTruthy(xarT15RecordP(node)) {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(", hn, xarT15CompactRecordItems(alTail(node), bcol, sep, nil), ")")
				} else if (alTruthy(xarStrEq2(hn, "fn", "function")) &&
					(((len_2 == 3) && (alHead(alTail(node)) == nil)) ||
						((len_2 == 4) &&
							alTruthy(xarEffSpecValidP(nth(3, node))) &&
							((alHead(alTail(node)) == nil) || (nth(3, node) == nil))))) {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					pS := func() any { if (alHead(alTail(node)) == nil) { return " ()" }; return alCat(sep, xarFmtCompactNode(alHead(alTail(node)), bcol)) }()
					rS := xarFmtCompactNode(nth(2, node), bcol)
					eS := func() any { if (len_2 == 4) { return alCat(sep, func() any { if (nth(3, node) == nil) { return "()" }; return xarFmtCompactNode(nth(3, node), bcol) }()) }; return "" }()
					return alCat("(", hn, pS, sep, rS, eS, ")")
				} else if ((alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) &&
					(len_2 >= 2) &&
					alTruthy(xarProperListP(alHead(alTail(node))))) {
					return xarFmtCompactLet(hn, node, col)
				} else if (alTruthy(xarStrEq2(hn, "bind", "mv-let")) && (len_2 >= 3)) {
					return xarFmtCompactBind(hn, node, col)
				} else if (alEqual(hn, "if") && ((len_2 == 3) || (len_2 == 4))) {
					return xarFmtCompactIf(node, col)
				} else if alEqual(hn, "cond") {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(cond", xarFmtCompactClauses(alTail(node), bcol, sep, nil), ")")
				} else if (alTruthy(xarStrEq2(hn, "case", "match")) && (len_2 >= 2)) {
					scrut := alHead(alTail(node))
					sflat := xarFmtCompactFlat(scrut)
					scol := alWrap((col + alWrap((alLen(hn) + 2))))
					scrutS := func() any { if (alWrap((scol + alLen(sflat))) <= 88) { return sflat }; return xarFmtCompactNode(scrut, scol) }()
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(", hn, " ", scrutS, xarFmtCompactClauses(alTail(alTail(node)), bcol, sep, nil), ")")
				} else if alEqual(hn, "progn") {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(progn", xarFmtCompactItems(alTail(node), bcol, sep, nil), ")")
				} else if alEqual(hn, "with-arena") {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(with-arena", xarFmtCompactItems(alTail(node), bcol, sep, nil), ")")
				} else if (alEqual(hn, "recv-match") && (len_2 >= 1)) {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(recv-match", xarFmtCompactClauses(alTail(node), bcol, sep, nil), ")")
				} else if (alEqual(hn, "module") && (len_2 >= 2)) {
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					return alCat("(module ", xarFmtCompactFlat(alHead(alTail(node))), xarFmtCompactItems(alTail(alTail(node)), bcol, sep, nil), ")")
				} else {
					args := alTail(node)
					bcol := alWrap((col + 2))
					sep := alCat("\n", xarSpacesLoop(bcol, nil))
					if (args == nil) {
						return alCat("(", hn, ")")
					} else {
						a0flat := xarFmtCompactFlat(alHead(args))
						if (pairp(alTail(args)) &&
							(alLen(a0flat) <= 44) &&
							(alWrap((col + alWrap((alLen(hn) + alWrap((2 + alLen(a0flat))))))) <= 76)) {
							return alCat("(", hn, " ", a0flat, xarFmtCompactItems(alTail(args), bcol, sep, nil), ")")
						} else {
							return alCat("(", hn, xarFmtCompactItems(args, bcol, sep, nil), ")")
						}
					}
				}
			} else {
				hdS := xarFmtCompactNode(hd, alWrap((col + 1)))
				bcol := alWrap((col + 2))
				sep := alCat("\n", xarSpacesLoop(bcol, nil))
				return alCat("(", hdS, xarFmtCompactItems(alTail(node), bcol, sep, nil), ")")
			}
		}
	}
}

// Pretty-print all compacted top-level forms separated by blank lines with optional `; Alien:` source
// annotations.
func xarFmtCompactTopLoop(rawForms any, cmpForms any, annotate any, acc any) any {
	if (cmpForms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		rf := alHead(rawForms)
		cf := alHead(cmpForms)
		ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(rf, "compact") }; return "" }()
		code := xarFmtCompactNode(cf, 0)
		tail := func() any { if (alTail(cmpForms) == nil) { return "\n" }; return "\n\n" }()
		return xarFmtCompactTopLoop(
			alTail(rawForms),
			alTail(cmpForms),
			annotate,
			alCons(tail, alCons(code, alCons(ann, acc))),
		)
	}
}

// Run AST-based compact canonicalization and pretty-printing (used when comments/layout do not need
// to be preserved).
func xarRenderCompact(forms any, _path any, opts any) (any, any, any, any, any) {
	stats := xarPrescan(forms)
	df := alAt(stats, 0)
	st := alAt(stats, 1)
	ef := alAt(stats, 2)
	annotate := func() any { if (opts == nil) { return nil }; return alGet(opts, "annotate") }()
	cforms := xarCompactFormsCtx(forms, alAt(stats, 7), map[any]any{}, nil)
	out := xarFmtCompactTopLoop(forms, cforms, annotate, nil)
	lines := xarCountLines(out)
	return out, df, st, ef, lines
}

// Source-preserving, comment-preserving, indentation-preserving lexical-scope-aware rewriter
// Map exact 1:1 long builtin names to their short Alien aliases as strings for in-place source
// rewriting.
func xarCsRenameBuiltin(hn any) any {
	if alEqual(hn, "string-append") {
		return "cat"
	} else if alEqual(hn, "substring") {
		return "sub"
	} else if alEqual(hn, "map-get") {
		return "get"
	} else if alEqual(hn, "map-get-or") {
		return "get-or"
	} else if alEqual(hn, "map-has") {
		return "has"
	} else if alEqual(hn, "map-del") {
		return "del"
	} else {
		return nil
	}
}

// Collect top-level and inline-module user function names so the source rewriter never renames
// shadowed builtins.
// Record generated struct accessor (`S-field`) and updater (`S-with-field`) names in the top-level shadow map.
func xarCsAddStructFields(sn any, fnames any, acc any) any {
	if (fnames == nil) {
		return acc
	} else {
		fn := stringDowncase(alStr(alHead(fnames)))
		return xarCsAddStructFields(
			sn,
			alTail(fnames),
			alPut(alPut(acc, alCat(sn, "-", fn), true), alCat(sn, "-with-", fn), true),
		)
	}
}

// Record generated data variant field accessor (`V-field`) names in the top-level shadow map.
func xarCsAddDataFields(vn any, fnames any, acc any) any {
	if (fnames == nil) {
		return acc
	} else {
		fn := stringDowncase(alStr(alHead(fnames)))
		return xarCsAddDataFields(vn, alTail(fnames), alPut(acc, alCat(vn, "-", fn), true))
	}
}

// Record generated data constructor, predicate (`V-p`), and field accessor names in the top-level shadow map.
func xarCsAddDataVariants(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else {
		v := alHead(vs)
		if symbolp(v) {
			vn := stringDowncase(alStr(v))
			return xarCsAddDataVariants(alTail(vs), alPut(alPut(acc, vn, true), alCat(vn, "-p"), true))
		} else if (pairp(v) && symbolp(alHead(v))) {
			vn := stringDowncase(alStr(alHead(v)))
			__th_1 := true
			__th_2 := alPut(alPut(acc, vn, true), alCat(vn, "-p"), __th_1)
			__th_3 := xarCsAddDataFields(vn, xarFieldNamesLoop(alTail(v), nil), __th_2)
			return xarCsAddDataVariants(alTail(vs), __th_3)
		} else {
			return xarCsAddDataVariants(alTail(vs), acc)
		}
	}
}

// Record a list of imported symbol names in the top-level shadow map.
func xarCsAddSymList(syms any, acc any) any {
	if (!pairp(syms)) {
		return acc
	} else {
		s := alHead(syms)
		return xarCsAddSymList(
			alTail(syms),
			func() any { if symbolp(s) { return alPut(acc, stringDowncase(alStr(s)), true) }; return acc }(),
		)
	}
}

// Record a trait's method names as user definitions, so the compact rewriter never canonicalizes a
// trait method that happens to share a name with a builtin alias.
func xarCsAddTraitMethods(ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xarCsAddTraitMethods(alTail(ms), alPut(acc, stringDowncase(alStr(alHead(alHead(ms)))), true))
	}
}

// Record an impl's member names as user definitions for the same reason.
func xarCsAddImplMembers(ds any, acc any) any {
	if (ds == nil) {
		return acc
	} else {
		return xarCsAddImplMembers(alTail(ds), alPut(acc, stringDowncase(xarImplMemberName(alHead(ds))), true))
	}
}

// Collect all top-level and module-nested definition, macro, struct, data, and `:only`-imported names that shadow builtin aliases.
func xarCsCollectTopfnsLoop(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) && symbolp(alHead(f))) {
			if ((alEq(alHead(f), alSym("defun")) ||
					alEq(alHead(f), alSym("def")) ||
					alEq(alHead(f), alSym("defun-local")) ||
					alEq(alHead(f), alSym("def-"))) &&
				pairp(alTail(f)) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				return xarCsCollectTopfnsLoop(rem, alPut(acc, stringDowncase(fraw), true))
			} else if (alEq(alHead(f), alSym("defmacro")) && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				return xarCsCollectTopfnsLoop(rem, alPut(acc, stringDowncase(alStr(alHead(alTail(f)))), true))
			} else if ((alEq(alHead(f), alSym("struct")) || alEq(alHead(f), alSym("defstruct"))) && pairp(alTail(f))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				if (alLen(sraw) == 0) {
					return xarCsCollectTopfnsLoop(rem, acc)
				} else {
					sn := stringDowncase(sraw)
					a1 := alPut(alPut(alPut(acc, alCat("make-", sn), true), alCat(sn, "-p"), true), alCat(sn, "?"), true)
					fnames := xarFieldNamesLoop(xarStructFields(f, nil), nil)
					a2 := xarCsAddStructFields(sn, fnames, a1)
					return xarCsCollectTopfnsLoop(rem, a2)
				}
			} else if alTruthy(xarT21aNewtypeFormP(f)) {
				return xarCsCollectTopfnsLoop(rem, xarT21aCompactAddTopfns(f, acc))
			} else if (alEq(alHead(f), alSym("data")) && pairp(alTail(f))) {
				_, draw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				if (alLen(draw) == 0) {
					return xarCsCollectTopfnsLoop(rem, acc)
				} else {
					dn := stringDowncase(draw)
					__th_1 := true
					__th_2 := alPut(acc, alCat(dn, "-p"), __th_1)
					__th_3 := xarCsAddDataVariants(alTail(alTail(f)), __th_2)
					return xarCsCollectTopfnsLoop(rem, __th_3)
				}
			} else if (alEq(alHead(f), alSym("import")) && pairp(alTail(f))) {
				hasAl, _, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
				a1 := func() any { if ((!alTruthy(hasAl)) && alTruthy(hasOn) && pairp(onlys)) { return xarCsAddSymList(onlys, acc) }; return acc }()
				return xarCsCollectTopfnsLoop(rem, a1)
			} else if (alEq(alHead(f), alSym("module")) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return xarCsCollectTopfnsLoop(rem, xarCsCollectTopfnsLoop(alTail(alTail(f)), acc))
			} else if alTruthy(xarTraitFormP(f)) {
				return xarCsCollectTopfnsLoop(rem, xarCsAddTraitMethods(xarTraitMethods(f), acc))
			} else if alTruthy(xarImplFormP(f)) {
				return xarCsCollectTopfnsLoop(
					rem,
					xarCsCollectTopfnsLoop(xarImplMembers(f), xarCsAddImplMembers(xarImplMembers(f), acc)),
				)
			} else {
				return xarCsCollectTopfnsLoop(rem, acc)
			}
		} else {
			return xarCsCollectTopfnsLoop(rem, acc)
		}
	}
}

// Build the set of user-defined top-level function names for shadowing checks in the
// source-preserving compact rewriter.
func xarCsCollectTopfns(forms any) any {
	return xarCsCollectTopfnsLoop(forms, map[any]any{})
}

// Advance past a backslash-escaped string literal during raw-source compact rewriting.
func xarCsSkipStrEsc(s any, idx any, n any) any {
	if (idx >= n) {
		return n
	} else {
		cc := alAt(s, idx)
		if (cc == 34) {
			return alWrap((idx + 1))
		} else if ((cc == 92) && (alWrap((idx + 1)) < n)) {
			return xarCsSkipStrEsc(s, alWrap((idx + 2)), n)
		} else {
			return xarCsSkipStrEsc(s, alWrap((idx + 1)), n)
		}
	}
}

// Skip over a string literal verbatim so comments and text inside strings are never rewritten.
func xarCsSkipStr(s any, start any, n any) any {
	q := bytesFindByte(s, start, 34)
	if (q < 0) {
		return n
	} else {
		bs := xarFindBsBefore(s, start, q)
		if (bs < 0) {
			return alWrap((q + 1))
		} else {
			return xarCsSkipStrEsc(s, bs, n)
		}
	}
}

// Decode a |...| pipe-escaped symbol token using Alien's One Reader rules (\n, \t, \r, \x -> x)
func xarCsBarNameLoop(s any, i any, end any, acc any) any {
	if (i >= end) {
		return bytesConcat(reverse(acc))
	} else if ((alAt(s, i) == 92) && (alWrap((i + 1)) < end)) {
		e := alAt(s, alWrap((i + 1)))
		return xarCsBarNameLoop(
			s,
			alWrap((i + 2)),
			end,
			alCons(func() any {
				if (e == 110) {
					return "\n"
				} else if (e == 116) {
					return "\t"
				} else if (e == 114) {
					return "\r"
				} else {
					return alSub(s, alWrap((i + 1)), alWrap((i + 2)))
				}
			}(), acc),
		)
	} else {
		return xarCsBarNameLoop(s, alWrap((i + 1)), end, alCons(alSub(s, i, alWrap((i + 1))), acc))
	}
}

func xarCsBarTokP(s any, i any, end any) any {
	return ((alWrap((end - i)) >= 2) && (alAt(s, i) == 124) && (alAt(s, alWrap((end - 1))) == 124))
}

func xarCsDecodeSym(s any, i any, end any) any {
	if alTruthy(xarCsBarTokP(s, i, end)) {
		return stringDowncase(xarCsBarNameLoop(s, alWrap((i + 1)), alWrap((end - 1)), nil))
	} else {
		return stringDowncase(alSub(s, i, end))
	}
}

// Return the lowercased identifier name if a raw token can introduce a lexical binding (rejecting
// numbers, `#`, `.`, `_`, `nil`, `t`).
func xarCsBindableSym(s any, i any, end any) any {
	len_2 := alWrap((end - i))
	if (len_2 <= 0) {
		return nil
	} else if alTruthy(xarCsBarTokP(s, i, end)) {
		low := stringDowncase(xarCsBarNameLoop(s, alWrap((i + 1)), alWrap((end - 1)), nil))
		if alEqual(low, "_") {
			return nil
		} else if alEqual(low, "nil") {
			return "|nil"
		} else {
			return low
		}
	} else {
		c0 := alAt(s, i)
		if ((c0 >= 48) && (c0 <= 57)) {
			return nil
		} else if (c0 == 35) {
			return nil
		} else if ((c0 == 45) &&
			(len_2 > 1) &&
			alTruthy(func() any {
				c1 := alAt(s, alWrap((i + 1)))
				return ((c1 >= 48) && (c1 <= 57))
			}())) {
			return nil
		} else if ((len_2 == 1) && ((c0 == 46) || (c0 == 95))) {
			return nil
		} else {
			low := stringDowncase(alSub(s, i, end))
			if alTruthy(xarStrEq2(low, "nil", "t")) {
				return nil
			} else {
				return low
			}
		}
	}
}

// Apply pending reader prefixes ('q, 'qq, 'uq) in source order to parent (fq, qq) -> (values nfq nqq)
func xarCsApplyPendingLoop(ops any, fq any, qq any) (any, any) {
	if (ops == nil) {
		return fq, qq
	} else {
		op := alHead(ops)
		if (fq > 0) {
			return 1, qq
		} else if alEq(op, alSym("q")) {
			return 1, qq
		} else if alEq(op, alSym("qq")) {
			return xarCsApplyPendingLoop(alTail(ops), 0, alWrap((qq + 1)))
		} else if alEq(op, alSym("uq")) {
			return xarCsApplyPendingLoop(
				alTail(ops),
				0,
				func() any { if (qq > 0) { return alWrap((qq - 1)) }; return 0 }(),
			)
		} else {
			return xarCsApplyPendingLoop(alTail(ops), fq, qq)
		}
	}
}

func xarCsApplyPending(pending any, fq any, qq any) (any, any) {
	if (pending == nil) {
		return fq, qq
	} else {
		return xarCsApplyPendingLoop(reverse(pending), fq, qq)
	}
}

// Increment a parser-stack frame's element index and clear transient `ret-ty` state after consuming
// one form, reusing the frame untouched once `expr` argument index >= 1 or in `raw` mode.
func xarCsBump(fr any) any {
	fk := alAt(fr, 0)
	fidx := alAt(fr, 1)
	ctx := alAt(fr, 5)
	if ((ctx == nil) && (alEq(fk, alSym("raw")) || (alEq(fk, alSym("expr")) && (fidx >= 1)))) {
		return fr
	} else {
		return []any{
			fk,
			alWrap((fidx + 1)),
			alAt(fr, 2),
			alAt(fr, 3),
			alAt(fr, 4),
			func() any { if alEq(ctx, alSym("ret-ty")) { return nil }; return ctx }(),
			alAt(fr, 6),
		}
	}
}

// Pop a completed S-expression frame in the source rewriter and propagate bound variables (`params`,
// `bnds`, `pat`) into its parent.
func xarCsCloseFrame(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		fr := alHead(stk)
		rem := alTail(stk)
		if (rem == nil) {
			return nil
		} else {
			fk := alAt(fr, 0)
			par := alHead(rem)
			pk := alAt(par, 0)
			if (alEq(pk, alSym("expr")) &&
				(alAt(par, 1) >= 1) &&
				(alAt(par, 5) == nil) &&
				(!(alTruthy(xarCsMSymIn(fk, params, paramPair, bnd, bnds, bndsStar, someBnds, pat, recField, recDef))))) {
				return rem
			} else {
				fextra0 := alAt(fr, 4)
				fextra := func() any { if (alEq(fk, alSym("rec-field")) && stringp(alAt(fr, 5))) { return alPut(fextra0, alAt(fr, 5), true) }; return fextra0 }()
				pidx := alWrap((alAt(par, 1) + 1))
				pq := alAt(par, 2)
				pbound := alAt(par, 3)
				pextra := alAt(par, 4)
				pctx := func() any {
					if alEq(alAt(par, 5), alSym("ret-ty")) {
						return nil
					} else if (alEq(pk, alSym("rec-field")) && alEq(fk, alSym("pat"))) {
						return nil
					} else if (alEq(pk, alSym("let-adt")) &&
						alEq(fk, alSym("bnds-star")) &&
						alEq(alAt(fr, 5), alSym("atom-pair"))) {
						return alSym("need-bnds")
					} else if (alEq(pk, alSym("let-adt")) && alEq(fk, alSym("bnds-star"))) {
						return nil
					} else {
						return alAt(par, 5)
					}
				}()
				pqq := alAt(par, 6)
				nb := func() any {
					if (alEq(fk, alSym("params")) && (!(alEq(pk, alSym("bind"))))) {
						return fextra
					} else if (alEq(fk, alSym("bnd")) && alTruthy(xarCsMSymIn(pk, bndsStar, someBnds))) {
						return fextra
					} else if (alEq(fk, alSym("bnds-star")) &&
						alEq(pk, alSym("let-adt")) &&
						alEq(alAt(fr, 5), alSym("atom-pair"))) {
						return pbound
					} else if (alTruthy(xarCsMSymIn(fk, bnds, bndsStar)) &&
						alTruthy(xarCsMSymIn(pk, let, parLet, letStar, letAdt, doWith))) {
						return fextra
					} else if (alEq(fk, alSym("pat")) && alEq(pk, alSym("match-cl"))) {
						return fextra
					} else {
						return pbound
					}
				}()
				ne := func() any {
					if (alEq(fk, alSym("params")) && alEq(pk, alSym("bind"))) {
						return fextra
					} else if (alEq(fk, alSym("param-pair")) && alTruthy(xarCsMSymIn(pk, params, bnd))) {
						return fextra
					} else if (alEq(fk, alSym("bnd")) && alTruthy(xarCsMSymIn(pk, bnds, bndsStar, someBnds))) {
						return fextra
					} else if (alEq(fk, alSym("some-bnds")) && alTruthy(xarCsMSymIn(pk, ifSome, whenSome))) {
						return fextra
					} else if (alEq(fk, alSym("pat")) && alTruthy(xarCsMSymIn(pk, pat, recField, ifMatch, whenMatch))) {
						return fextra
					} else if ((alEq(fk, alSym("rec-field")) || alEq(fk, alSym("rec-def"))) && alEq(pk, alSym("pat"))) {
						return fextra
					} else {
						return pextra
					}
				}()
				return alCons([]any{pk, pidx, pq, nb, ne, pctx, pqq}, alTail(rem))
			}
		}
	}
}

// Push a context-typed frame (`expr`, `params`, `bnds`, `pat`, `raw`, etc.) on `(` to track lexical
// scope and quote nesting.
func xarCsPushOpen(stk any, pending any) any {
	if (stk == nil) {
		nfq, nqq := xarCsApplyPending(pending, 0, 0)
		return alCons([]any{
			func() any { if (nfq > 0) { return alSym("raw") }; return alSym("expr") }(),
			0,
			nfq,
			map[any]any{},
			nil,
			nil,
			nqq,
		}, nil)
	} else {
		fr := alHead(stk)
		fk := alAt(fr, 0)
		fidx := alAt(fr, 1)
		fq := alAt(fr, 2)
		fbound := alAt(fr, 3)
		fextra := alAt(fr, 4)
		fctx := alAt(fr, 5)
		fqq := alAt(fr, 6)
		nfq, nqq := xarCsApplyPending(pending, fq, fqq)
		child := func() any {
			if ((!(pending == nil)) && (nfq > 0)) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if ((pending == nil) && alEq(fk, alSym("params"))) {
				return []any{alSym("param-pair"), 0, 1, fbound, fextra, nil, 0}
			} else if ((pending == nil) && (alEq(fk, alSym("bnds")) || alEq(fk, alSym("bnds-star")))) {
				return []any{alSym("bnd"), 0, 0, fbound, fextra, nil, 0}
			} else if ((pending == nil) && alEq(fk, alSym("some-bnds")) && (!(alEq(fctx, alSym("single"))))) {
				return []any{alSym("bnd"), 0, 0, fbound, fextra, nil, 0}
			} else if ((pending == nil) && alEq(fk, alSym("bnd")) && (fidx == 0)) {
				return []any{alSym("param-pair"), 0, 1, fbound, fextra, nil, 0}
			} else if ((pending == nil) && alEq(fk, alSym("pat")) && alEq(fctx, alSym("rec-pat")) && (fidx >= 1)) {
				return []any{alSym("rec-field"), 0, 1, fbound, fextra, nil, 0}
			} else if ((pending == nil) &&
				alEq(fk, alSym("rec-field")) &&
				((fidx == 1) || ((fidx == 2) && alEq(fctx, alSym("opt"))))) {
				return []any{alSym("pat"), 0, 1, fbound, fextra, nil, 0}
			} else if ((pending == nil) && alEq(fk, alSym("pat")) && (!(alEq(fctx, alSym("no-bind")))) && (fidx >= 1)) {
				return []any{alSym("pat"), 0, 1, fbound, fextra, nil, 0}
			} else if (nfq > 0) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if (nqq > 0) {
				return []any{alSym("expr"), 0, 0, fbound, nil, nil, nqq}
			} else if (alEq(fk, alSym("defun")) && (fidx == 1)) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if (alEq(fk, alSym("pack-dyn")) && (fidx == 1)) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if ((alEq(fk, alSym("defun")) && (fidx == 2)) ||
				(alEq(fk, alSym("lambda")) && (fidx == 1)) ||
				(alEq(fk, alSym("bind")) && (fidx == 1))) {
				return []any{alSym("params"), 0, 1, fbound, fbound, nil, 0}
			} else if ((alEq(fk, alSym("defun")) || alEq(fk, alSym("lambda"))) && alEq(fctx, alSym("ret-ty"))) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if ((alEq(fk, alSym("let")) || alEq(fk, alSym("par-let"))) && (fidx == 1)) {
				return []any{alSym("bnds"), 0, 1, fbound, fbound, nil, 0}
			} else if (alEq(fk, alSym("let*")) && (fidx == 1)) {
				return []any{alSym("bnds-star"), 0, 1, fbound, fbound, nil, 0}
			} else if (alEq(fk, alSym("let-adt")) && ((fidx == 1) || alEq(fctx, alSym("need-bnds")))) {
				return []any{alSym("bnds-star"), 0, 1, fbound, fbound, nil, 0}
			} else if (alEq(fk, alSym("do-with")) && (fidx == 2)) {
				return []any{alSym("bnds-star"), 0, 1, fbound, fbound, nil, 0}
			} else if ((alEq(fk, alSym("if-some")) || alEq(fk, alSym("when-some"))) && (fidx == 1)) {
				return []any{alSym("some-bnds"), 0, 0, fbound, fbound, nil, 0}
			} else if ((alEq(fk, alSym("if-match")) || alEq(fk, alSym("when-match"))) && (fidx == 1)) {
				return []any{alSym("pat"), 0, 1, fbound, fbound, nil, 0}
			} else if (alEq(fk, alSym("case")) && (fidx >= 2)) {
				return []any{alSym("case-cl"), 0, 0, fbound, nil, nil, 0}
			} else if (alEq(fk, alSym("case-cl")) && (fidx == 0)) {
				return []any{alSym("raw"), 0, 1, fbound, nil, nil, 0}
			} else if (alEq(fk, alSym("match")) && (fidx >= 2)) {
				return []any{alSym("match-cl"), 0, 0, fbound, nil, nil, 0}
			} else if (alEq(fk, alSym("recv-match")) && (fidx >= 1)) {
				return []any{alSym("match-cl"), 0, 0, fbound, nil, nil, 0}
			} else if (alEq(fk, alSym("match-cl")) && (fidx == 0)) {
				return []any{alSym("pat"), 0, 1, fbound, fbound, nil, 0}
			} else {
				ebound := func() any {
					if ((alEq(fk, alSym("bind")) && (fidx >= 3)) ||
						(alEq(fk, alSym("if-some")) && (fidx == 2)) ||
						(alEq(fk, alSym("when-some")) && (fidx >= 2)) ||
						(alEq(fk, alSym("if-match")) && (fidx == 3)) ||
						(alEq(fk, alSym("when-match")) && (fidx >= 3))) {
						return fextra
					} else {
						return fbound
					}
				}()
				return []any{alSym("expr"), 0, 0, ebound, nil, nil, 0}
			}
		}()
		return alCons(child, stk)
	}
}

// Update a `pat` or `rec-field` frame on one raw atom token (handling `:opt`, `:default`, and record field puns).
// local
func xarCsStepPatFrame(src any, i any, end any, fr any) any {
	fk := alAt(fr, 0)
	fidx := alAt(fr, 1)
	fq := alAt(fr, 2)
	fbound := alAt(fr, 3)
	fextra := alAt(fr, 4)
	fctx := alAt(fr, 5)
	fqq := alAt(fr, 6)
	if alEq(fk, alSym("rec-field")) {
		if (fidx == 0) {
			hn := xarCsDecodeSym(src, i, end)
			pun0 := func() any {
				if ((alLen(hn) > 1) &&
					(alAt(hn, 0) == 58) &&
					(!(alEqual(hn, ":default"))) &&
					(!(alEqual(hn, ":opt")))) {
					return alSub(hn, 1, alLen(hn))
				} else {
					return nil
				}
			}()
			pun := func() any { if ((pun0 == nil) || alEqual(pun0, "_") || alEqual(pun0, "t") || alEqual(pun0, "nil")) { return nil }; return pun0 }()
			return []any{fk, 1, fq, fbound, fextra, pun, fqq}
		} else if ((fidx == 1) && alEqual(xarCsDecodeSym(src, i, end), ":default")) {
			return []any{
				alSym("rec-def"),
				2,
				0,
				fbound,
				func() any { if stringp(fctx) { return alPut(fextra, fctx, true) }; return fextra }(),
				nil,
				0,
			}
		} else if ((fidx == 1) && alEqual(xarCsDecodeSym(src, i, end), ":opt")) {
			return []any{fk, 2, fq, fbound, fextra, alSym("opt"), fqq}
		} else if (fidx == 1) {
			nm := xarCsBindableSym(src, i, end)
			return []any{
				fk,
				2,
				fq,
				fbound,
				func() any { if (nm == nil) { return fextra }; return alPut(fextra, nm, true) }(),
				nil,
				fqq,
			}
		} else if ((fidx == 2) && alEq(fctx, alSym("opt"))) {
			nm := xarCsBindableSym(src, i, end)
			return []any{
				alSym("rec-def"),
				3,
				0,
				fbound,
				func() any { if (nm == nil) { return fextra }; return alPut(fextra, nm, true) }(),
				nil,
				0,
			}
		} else if ((fidx == 2) && alEqual(xarCsDecodeSym(src, i, end), ":default")) {
			return []any{alSym("rec-def"), 3, 0, fbound, fextra, nil, 0}
		} else {
			return xarCsBump(fr)
		}
	} else if (fidx == 0) {
		hn := xarCsDecodeSym(src, i, end)
		nctx := func() any {
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit") || alEqual(hn, ":after")) {
				return alSym("no-bind")
			} else if alEqual(hn, "record") {
				return alSym("rec-pat")
			} else {
				return fctx
			}
		}()
		return []any{fk, 1, fq, fbound, fextra, nctx, fqq}
	} else if (!(alEq(fctx, alSym("no-bind")))) {
		nm := xarCsBindableSym(src, i, end)
		if ((nm == nil) || (alEq(fctx, alSym("rec-pat")) && alEqual(nm, "&open"))) {
			return xarCsBump(fr)
		} else {
			return []any{fk, alWrap((fidx + 1)), fq, fbound, alPut(fextra, nm, true), fctx, fqq}
		}
	} else {
		return xarCsBump(fr)
	}
}

// Flush the unmodified raw-source slice up to the current token and append its canonical replacement.
func xarCsEmit(src any, spanStart any, i any, rep any, out any) any {
	out1 := func() any { if (spanStart < i) { return alCons(alSub(src, spanStart, i), out) }; return out }()
	return alCons(rep, out1)
}

// Process one raw atom token: update binding frames, track `->` return types, and rewrite unshadowed
// aliases (`defun`, `mv-let`, `string-append`, etc.).
func xarCsHandleAtom(src any, i any, end any, n any, topfns any, stk any, pending any, spanStart any, out any) (any, any, any) {
	if (stk == nil) {
		return nil, spanStart, out
	} else {
		fr := alHead(stk)
		fk := alAt(fr, 0)
		fidx := alAt(fr, 1)
		fq := alAt(fr, 2)
		fqq := alAt(fr, 6)
		if ((pending == nil) && alEq(fk, alSym("expr")) && (fidx >= 1) && (fq == 0) && (fqq == 0)) {
			return stk, spanStart, out
		} else {
			rem := alTail(stk)
			fbound := alAt(fr, 3)
			fextra := alAt(fr, 4)
			fctx := alAt(fr, 5)
			afq, aqq := xarCsApplyPending(pending, fq, fqq)
			if (!(pending == nil)) {
				return alCons(xarCsBump(fr), rem), spanStart, out
			} else if (afq > 0) {
				if (alEq(fk, alSym("params")) || (alEq(fk, alSym("param-pair")) && (fidx == 0))) {
					nm := xarCsBindableSym(src, i, end)
					if (nm == nil) {
						return alCons(xarCsBump(fr), rem), spanStart, out
					} else {
						return alCons([]any{fk, alWrap((fidx + 1)), fq, fbound, alPut(fextra, nm, true), fctx, fqq}, rem), spanStart, out
					}
				} else if (alEq(fk, alSym("bnds")) || alEq(fk, alSym("bnds-star"))) {
					nm := xarCsBindableSym(src, i, end)
					if (nm == nil) {
						return alCons(xarCsBump(fr), rem), spanStart, out
					} else {
						nextra := alPut(fextra, nm, true)
						nbound := func() any { if alEq(fk, alSym("bnds-star")) { return nextra }; return fbound }()
						return alCons([]any{fk, alWrap((fidx + 1)), fq, nbound, nextra, alSym("atom-pair"), fqq}, rem), spanStart, out
					}
				} else if (alEq(fk, alSym("pat")) || alEq(fk, alSym("rec-field"))) {
					return alCons(xarCsStepPatFrame(src, i, end, fr), rem), spanStart, out
				} else {
					return alCons(xarCsBump(fr), rem), spanStart, out
				}
			} else if (aqq > 0) {
				if (alEq(fk, alSym("expr")) && (fidx == 0)) {
					hn := xarCsDecodeSym(src, i, end)
					if alEqual(hn, "quasiquote") {
						return alCons([]any{alSym("qq"), 1, 0, fbound, fextra, nil, alWrap((fqq + 1))}, rem), spanStart, out
					} else if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
						return alCons([]any{alSym("uq"), 1, 0, fbound, fextra, nil, alWrap((fqq - 1))}, rem), spanStart, out
					} else {
						return alCons(xarCsBump(fr), rem), spanStart, out
					}
				} else {
					return alCons(xarCsBump(fr), rem), spanStart, out
				}
			} else if ((alEq(fk, alSym("bnd")) || alEq(fk, alSym("some-bnds"))) && (fidx == 0)) {
				nm := xarCsBindableSym(src, i, end)
				nctx := func() any { if alEq(fk, alSym("some-bnds")) { return alSym("single") }; return fctx }()
				if (nm == nil) {
					return alCons([]any{fk, 1, 0, fbound, fextra, nctx, 0}, rem), spanStart, out
				} else {
					return alCons([]any{fk, 1, 0, fbound, alPut(fextra, nm, true), nctx, 0}, rem), spanStart, out
				}
			} else if ((alEq(fk, alSym("if-match")) || alEq(fk, alSym("when-match"))) && (fidx == 1)) {
				nm := xarCsBindableSym(src, i, end)
				if (nm == nil) {
					return alCons(xarCsBump(fr), rem), spanStart, out
				} else {
					return alCons([]any{fk, 2, 0, fbound, alPut(fextra, nm, true), fctx, 0}, rem), spanStart, out
				}
			} else if (alEq(fk, alSym("match-cl")) && (fidx == 0)) {
				nm := xarCsBindableSym(src, i, end)
				if (nm == nil) {
					return alCons(xarCsBump(fr), rem), spanStart, out
				} else {
					return alCons([]any{fk, 1, 0, alPut(fbound, nm, true), fextra, fctx, 0}, rem), spanStart, out
				}
			} else if (alEq(fk, alSym("as-arrow")) && (fidx == 2)) {
				nm := xarCsBindableSym(src, i, end)
				if (nm == nil) {
					return alCons(xarCsBump(fr), rem), spanStart, out
				} else {
					return alCons([]any{fk, 3, 0, alPut(fbound, nm, true), fextra, fctx, 0}, rem), spanStart, out
				}
			} else if (alEq(fk, alSym("case-cl")) && (fidx == 0)) {
				return alCons(xarCsBump(fr), rem), spanStart, out
			} else if ((alEq(fk, alSym("defun")) || alEq(fk, alSym("lambda"))) && alEq(fctx, alSym("ret-ty"))) {
				return alCons([]any{fk, alWrap((fidx + 1)), 0, fbound, fextra, nil, 0}, rem), spanStart, out
			} else if ((alEq(fk, alSym("defun")) || alEq(fk, alSym("lambda"))) &&
				(fidx == func() any { if alEq(fk, alSym("defun")) { return 3 }; return 2 }())) {
				if alEqual(xarCsDecodeSym(src, i, end), "->") {
					return alCons([]any{fk, alWrap((fidx + 1)), 0, fbound, fextra, alSym("ret-ty"), 0}, rem), spanStart, out
				} else {
					return alCons(xarCsBump(fr), rem), spanStart, out
				}
			} else if (alEq(fk, alSym("expr")) && (fidx == 0)) {
				hn := xarCsDecodeSym(src, i, end)
				bhn := xarCompactBaseName(hn)
				isBar := xarCsBarTokP(src, i, end)
				if alTruthy(xarPjtrMStrIn(hn, "quote", "export", "import", ":type")) {
					return alCons([]any{fk, 1, 1, fbound, fextra, nil, 0}, rem), spanStart, out
				} else if alEqual(hn, "pack-dyn") {
					return alCons([]any{alSym("pack-dyn"), 1, 0, fbound, fextra, nil, 0}, rem), spanStart, out
				} else if alEqual(hn, "quasiquote") {
					return alCons([]any{alSym("qq"), 1, 0, fbound, fextra, nil, 1}, rem), spanStart, out
				} else if alEqual(hn, "make-map") {
					nfr := []any{alSym("expr"), 1, 0, fbound, fextra, nil, 0}
					if ((!alTruthy(isBar)) &&
						(!(alHas(fbound, "make-map"))) &&
						(!(alHas(topfns, "make-map"))) &&
						(!(alHas(fbound, "map"))) &&
						(!(alHas(topfns, "map"))) &&
						alTruthy(func() any {
							nxt := xarSkipWs(src, end, n)
							return ((nxt < n) && (alAt(src, nxt) == 41))
						}())) {
						return alCons(nfr, rem), end, xarCsEmit(src, spanStart, i, "map", out)
					} else {
						return alCons(nfr, rem), spanStart, out
					}
				} else if (alTruthy(xarPjtrMStrIn(
						hn,
						"defun",
						"def",
						"defun-local",
						"def-",
						"defmacro",
						"lambda",
						"let",
						"par-let",
						"let*",
						"mv-let",
						"bind",
						"if-some",
						"when-some",
						"if-match",
						"when-match",
						"case",
						"match",
						"recv-match",
						"defstruct",
						"struct",
						"data",
						"type",
					)) ||
					alTruthy(xarPjtrMStrIn(
						bhn,
						"if-let",
						"when-let",
						"let-ok",
						"and-let*",
						"let-some",
						"let-result",
						"do-with",
						"as->",
					))) {
					nfr := xarPjtrMStrCase(
						bhn,
						"if-let"("if-some")([]any{alSym("if-some"), 1, 0, fbound, fbound, nil, 0}),
						"when-let"("when-some")([]any{alSym("when-some"), 1, 0, fbound, fbound, nil, 0}),
						("let*"("let-ok", "and-let*"))([]any{alSym("let*"), 1, 0, fbound, fextra, nil, 0}),
						"let-some"("let-result")([]any{alSym("let-adt"), 1, 0, fbound, fextra, nil, 0}),
						"do-with"([]any{alSym("do-with"), 1, 0, fbound, fextra, nil, 0}),
						"as->"([]any{alSym("as-arrow"), 1, 0, fbound, fextra, nil, 0}),
						else_(
							xarPjtrMStrCase(
								hn,
								("defun"("def", "defun-local", "def-", "defmacro"))([]any{alSym("defun"), 1, 0, fbound, fextra, nil, 0}),
								"lambda"([]any{alSym("lambda"), 1, 0, fbound, fextra, nil, 0}),
								"let"([]any{alSym("let"), 1, 0, fbound, fextra, nil, 0}),
								"par-let"([]any{alSym("par-let"), 1, 0, fbound, fextra, nil, 0}),
								"mv-let"("bind")([]any{alSym("bind"), 1, 0, fbound, fbound, nil, 0}),
								"if-match"([]any{alSym("if-match"), 1, 0, fbound, fbound, nil, 0}),
								"when-match"([]any{alSym("when-match"), 1, 0, fbound, fbound, nil, 0}),
								"case"([]any{alSym("case"), 1, 0, fbound, fextra, nil, 0}),
								"match"([]any{alSym("match"), 1, 0, fbound, fextra, nil, 0}),
								"recv-match"([]any{alSym("recv-match"), 1, 0, fbound, fextra, nil, 0}),
								else_([]any{alSym("struct"), 1, 1, fbound, fextra, nil, 0}),
							),
						),
					)
					rep := func() any {
						if alTruthy(isBar) {
							return nil
						} else {
							return xarPjtrMStrCase(
								hn,
								"defun"("def"),
								"defun-local"("def-"),
								"mv-let"("bind"),
								"defstruct"("struct"),
								else_(nil),
							)
						}
					}()
					if (rep == nil) {
						return alCons(nfr, rem), spanStart, out
					} else {
						return alCons(nfr, rem), end, xarCsEmit(src, spanStart, i, rep, out)
					}
				} else {
					nfr := []any{alSym("expr"), 1, 0, fbound, fextra, nil, 0}
					rep := func() any { if alTruthy(isBar) { return nil }; return xarCsRenameBuiltin(hn) }()
					if ((!(rep == nil)) &&
						(!(alHas(fbound, hn))) &&
						(!(alHas(topfns, hn))) &&
						(!(alHas(fbound, rep))) &&
						(!(alHas(topfns, rep)))) {
						return alCons(nfr, rem), end, xarCsEmit(src, spanStart, i, rep, out)
					} else {
						return alCons(nfr, rem), spanStart, out
					}
				}
			} else {
				return alCons(xarCsBump(fr), rem), spanStart, out
			}
		}
	}
}

// Single-pass streaming source rewriter preserving comments, whitespace, and indentation while
// canonicalizing exact aliases and optionally emitting `; Alien:` annotations before top-level forms.
func xarCsLoopAnn(src any, idx any, n any, topfns any, stk any, pending any, spanStart any, out any, annotate any, remForms any) any {
	i := xarSkipWs(src, idx, n)
	if (i >= n) {
		finalOut := func() any { if (spanStart < n) { return alCons(alSub(src, spanStart, n), out) }; return out }()
		return bytesConcat(reverse(finalOut))
	} else {
		cc := alAt(src, i)
		needAnn := alAnd(
			annotate,
			func() any {
				return ((stk == nil) && (pending == nil) && pairp(remForms) && (!(cc == 41)))
			},
		)
		out0 := func() any { if alTruthy(needAnn) { return xarCsEmit(src, spanStart, i, xarAnnotateLine(alHead(remForms), "compact"), out) }; return out }()
		span0 := func() any { if alTruthy(needAnn) { return i }; return spanStart }()
		rem0 := func() any { if alTruthy(needAnn) { return alTail(remForms) }; return remForms }()
		if (cc == 39) {
			return xarCsLoopAnn(
				src,
				alWrap((i + 1)),
				n,
				topfns,
				stk,
				alCons(alSym("q"), pending),
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if (cc == 96) {
			return xarCsLoopAnn(
				src,
				alWrap((i + 1)),
				n,
				topfns,
				stk,
				alCons(alSym("qq"), pending),
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if (cc == 44) {
			nxt := func() any { if ((alWrap((i + 1)) < n) && (alAt(src, alWrap((i + 1))) == 64)) { return alWrap((i + 2)) }; return alWrap((i + 1)) }()
			return xarCsLoopAnn(
				src,
				nxt,
				n,
				topfns,
				stk,
				alCons(alSym("uq"), pending),
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if (cc == 40) {
			return xarCsLoopAnn(
				src,
				alWrap((i + 1)),
				n,
				topfns,
				xarCsPushOpen(stk, pending),
				nil,
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if ((cc == 35) && (alWrap((i + 1)) < n) && (alAt(src, alWrap((i + 1))) == 40)) {
			b := func() any { if (stk == nil) { return map[any]any{} }; return alAt(alHead(stk), 3) }()
			return xarCsLoopAnn(
				src,
				alWrap((i + 2)),
				n,
				topfns,
				alCons([]any{alSym("raw"), 0, 1, b, nil, nil, 0}, stk),
				nil,
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if (cc == 41) {
			return xarCsLoopAnn(
				src,
				alWrap((i + 1)),
				n,
				topfns,
				xarCsCloseFrame(stk),
				nil,
				span0,
				out0,
				annotate,
				rem0,
			)
		} else if (cc == 34) {
			nidx := xarCsSkipStr(src, alWrap((i + 1)), n)
			nstk := func() any { if (stk == nil) { return nil }; return alCons(xarCsBump(alHead(stk)), alTail(stk)) }()
			return xarCsLoopAnn(src, nidx, n, topfns, nstk, nil, span0, out0, annotate, rem0)
		} else {
			end := xarAtomEnd(src, i, n, alWrap((i + 1)))
			nstk, nspan, nout := xarCsHandleAtom(src, i, end, n, topfns, stk, pending, span0, out0)
			return xarCsLoopAnn(src, end, n, topfns, nstk, nil, nspan, nout, annotate, rem0)
		}
	}
}

// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
// canonicalization and optional `; Alien:` top-level form annotations.
func xarCompactSrcRewriteOpts(src any, forms any, annotate any) any {
	n := alLen(src)
	return xarCsLoopAnn(
		src,
		xarSkipShebang(src, n),
		n,
		xarCsCollectTopfns(forms),
		nil,
		nil,
		0,
		nil,
		annotate,
		forms,
	)
}

// Entry point rewriting raw Alien source text in place with lexical-scope-aware compact alias
// canonicalization.
func xarCompactSrcRewrite(src any, forms any) any {
	return xarCompactSrcRewriteOpts(src, forms, nil)
}

// Render compact Alien by preserving original layout/comments via `xar-compact-src-rewrite-opts`
// inside a temporary arena, honoring `--annotate`.
func xarRenderCompactSrc(src any, forms any, opts any) (any, any, any, any, any) {
	annotate := alAnd((!(opts == nil)), func() any { return alGet(opts, "annotate") })
	r := func() any {
		// with-arena
		stats := xarPrescan(forms)
		out := xarCompactSrcRewriteOpts(src, forms, annotate)
		return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

// Collects every declared ADT variant name (lowercased), descending into module bodies.
func xarMnormVariants(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alTruthy(xarProperListP(alHead(forms)))) {
		f := alHead(forms)
		hn := stringDowncase(alStr(alHead(f)))
		return xarMnormVariants(
			alTail(forms),
			func() any {
				if (alEqual(hn, "data") && pairp(alTail(f))) {
					return xarMnormVariantNames(alTail(alTail(f)), acc)
				} else if (alEqual(hn, "module") && pairp(alTail(f))) {
					return xarMnormVariants(alTail(alTail(f)), acc)
				} else {
					return acc
				}
			}(),
		)
	} else {
		return xarMnormVariants(alTail(forms), acc)
	}
}

// Adds the names of a `data` form's variant specs (bare symbols or `(Name fields...)`).
func xarMnormVariantNames(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else if (symbolp(alHead(vs)) && (!(alHead(vs) == nil))) {
		return xarMnormVariantNames(alTail(vs), alPut(acc, stringDowncase(alStr(alHead(vs))), true))
	} else if (pairp(alHead(vs)) && symbolp(alHead(alHead(vs))) && (!(alHead(alHead(vs)) == nil))) {
		return xarMnormVariantNames(alTail(vs), alPut(acc, stringDowncase(alStr(alHead(alHead(vs)))), true))
	} else {
		return xarMnormVariantNames(alTail(vs), acc)
	}
}

// Collects the variables one `or` alternative binds (a nested `or` contributes its first alternative).
func xarMnormAltVars(pat any, vars any, acc any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return acc
	} else if symbolp(pat) {
		nm := stringDowncase(alStr(pat))
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alHas(vars, nm) ||
			(stringFind(nm, "/", 0) >= 0)) {
			return acc
		} else {
			return alPut(acc, nm, true)
		}
	} else if (pairp(pat) && alTruthy(xarProperListP(pat)) && symbolp(alHead(pat))) {
		if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
			return acc
		} else if alEq(alHead(pat), alSym("or")) {
			if pairp(alTail(pat)) {
				return xarMnormAltVars(alHead(alTail(pat)), vars, acc)
			} else {
				return acc
			}
		} else {
			return xarMnormAltVarsList(alTail(pat), vars, acc)
		}
	} else {
		return acc
	}
}

// Folds `xar-mnorm-alt-vars` over the sub-patterns of a compound pattern.
func xarMnormAltVarsList(pats any, vars any, acc any) any {
	if pairp(pats) {
		return xarMnormAltVarsList(alTail(pats), vars, xarMnormAltVars(alHead(pats), vars, acc))
	} else {
		return acc
	}
}

// Raises the compiler's error for an empty `or` or for `or` alternatives binding different variables, at any depth.
func xarMnormCheckPat(pat any, vars any) any {
	if (!(pairp(pat) && alTruthy(xarProperListP(pat)) && symbolp(alHead(pat)))) {
		return true
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return true
	} else if alEq(alHead(pat), alSym("or")) {
		if (alTail(pat) == nil) {
			panic("Match error: invalid or-pattern")
		} else {
			ref := xarMnormAltVars(alHead(alTail(pat)), vars, map[any]any{})
			xarMnormCheckAlts(alTail(alTail(pat)), vars, ref)
			return xarMnormCheckPats(alTail(pat), vars)
		}
	} else {
		return xarMnormCheckPats(alTail(pat), vars)
	}
}

// Checks every sub-pattern of a compound pattern.
func xarMnormCheckPats(pats any, vars any) any {
	if pairp(pats) {
		xarMnormCheckPat(alHead(pats), vars)
		return xarMnormCheckPats(alTail(pats), vars)
	} else {
		return true
	}
}

// Compares each remaining `or` alternative's bound-variable set with the first alternative's.
func xarMnormCheckAlts(alts any, vars any, ref any) any {
	if (alts == nil) {
		return true
	} else {
		vs := xarMnormAltVars(alHead(alts), vars, map[any]any{})
		if ((alLen(vs) == alLen(ref)) && alTruthy(xarMapSameKeysLoop(mapKeys(vs), ref))) {
			return xarMnormCheckAlts(alTail(alts), vars, ref)
		} else {
			panic("Match error: or-pattern alternatives must bind identical variables")
		}
	}
}

// Returns the ADT constructor an alternative requires (a declared variant name), or nil.
func xarMnormCtor(pat any, vars any) any {
	if (symbolp(pat) && (!(pat == nil)) && alHas(vars, stringDowncase(alStr(pat)))) {
		return stringDowncase(alStr(pat))
	} else if (pairp(pat) &&
		symbolp(alHead(pat)) &&
		(!(alHead(pat) == nil)) &&
		alHas(vars, stringDowncase(alStr(alHead(pat))))) {
		return stringDowncase(alStr(alHead(pat)))
	} else {
		return nil
	}
}

// Proves two patterns can never match the same value (different constructors, literals or vector arities at some
// common position); nil means they may overlap.
func xarMnormDisjointP(p1 any, p2 any, vars any) any {
	c1 := xarMnormCtor(p1, vars)
	c2 := xarMnormCtor(p2, vars)
	if ((!(c1 == nil)) && (!(c2 == nil))) {
		if alEqual(c1, c2) {
			return alAnd(
				pairp(p1),
				func() any {
					return alAnd(pairp(p2), func() any { return xarMnormDisjointListP(alTail(p1), alTail(p2), vars) })
				},
			)
		} else {
			return true
		}
	} else if (numberp(p1) && numberp(p2)) {
		return (!(alEqual(p1, p2)))
	} else if (stringp(p1) && stringp(p2)) {
		return (!(alEqual(p1, p2)))
	} else if (((p1 == nil) && alEq(p2, true)) || (alEq(p1, true) && (p2 == nil))) {
		return true
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("cons")) &&
		alEq(alHead(p2), alSym("cons")) &&
		(xarProperListLen(p1) == 3) &&
		(xarProperListLen(p2) == 3)) {
		return xarMnormDisjointListP(alTail(p1), alTail(p2), vars)
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("vec")) &&
		alEq(alHead(p2), alSym("vec")) &&
		alTruthy(xarProperListP(p1)) &&
		alTruthy(xarProperListP(p2))) {
		if (xarProperListLen(p1) == xarProperListLen(p2)) {
			return xarMnormDisjointListP(alTail(p1), alTail(p2), vars)
		} else {
			return true
		}
	} else if (pairp(p1) &&
		pairp(p2) &&
		alEq(alHead(p1), alSym("list")) &&
		alEq(alHead(p2), alSym("list")) &&
		alTruthy(xarProperListP(p1)) &&
		alTruthy(xarProperListP(p2))) {
		if (xarProperListLen(p1) == xarProperListLen(p2)) {
			return xarMnormDisjointListP(alTail(p1), alTail(p2), vars)
		} else {
			return true
		}
	} else if ((alTruthy(xarMnormSeqKindP(p1, alSym("list"))) && alTruthy(xarMnormSeqKindP(p2, alSym("vec")))) ||
		(alTruthy(xarMnormSeqKindP(p1, alSym("vec"))) && alTruthy(xarMnormSeqKindP(p2, alSym("list"))))) {
		return true
	} else {
		return nil
	}
}

// Classifies a pattern as matching only lists (`cons`/`list`) or only vectors (`vec`), so the two never overlap.
func xarMnormSeqKindP(p any, kind any) any {
	return alAnd(
		pairp(p),
		func() any {
			return alAnd(
				symbolp(alHead(p)),
				func() any {
					return func() any { if alEq(kind, alSym("vec")) { return alEq(alHead(p), alSym("vec")) }; return (alEq(alHead(p), alSym("cons")) || alEq(alHead(p), alSym("list"))) }()
				},
			)
		},
	)
}

// Tests whether some pair of corresponding sub-patterns is disjoint.
func xarMnormDisjointListP(ps1 any, ps2 any, vars any) any {
	if ((!pairp(ps1)) || (!pairp(ps2))) {
		return nil
	} else if alTruthy(xarMnormDisjointP(alHead(ps1), alHead(ps2), vars)) {
		return true
	} else {
		return xarMnormDisjointListP(alTail(ps1), alTail(ps2), vars)
	}
}

// Tests whether the alternatives of an `or` pattern are pairwise disjoint.
func xarMnormAltsDisjointP(alts any, vars any) any {
	if (alts == nil) {
		return true
	} else if alTruthy(xarMnormDisjointAllP(alHead(alts), alTail(alts), vars)) {
		return xarMnormAltsDisjointP(alTail(alts), vars)
	} else {
		return nil
	}
}

// Tests whether an alternative is disjoint from every alternative in a list.
func xarMnormDisjointAllP(p any, ps any, vars any) any {
	if (ps == nil) {
		return true
	} else if alTruthy(xarMnormDisjointP(p, alHead(ps), vars)) {
		return xarMnormDisjointAllP(p, alTail(ps), vars)
	} else {
		return nil
	}
}

// Finds a variable-binding `or` the target cannot render faithfully: a guarded overlapping one in
// Rust/Erlang (they re-run the guard per alternative, while Alien runs it only on the first match).
func xarMnormBadOrP(pat any, vars any, lang any, hasg any) any {
	if (!(pairp(pat) && alTruthy(xarProperListP(pat)) && symbolp(alHead(pat)))) {
		return nil
	} else if (alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit"))) {
		return nil
	} else if (alEq(alHead(pat), alSym("or")) &&
		(alLen(xarMnormAltVars(pat, vars, map[any]any{})) > 0) &&
		alTruthy(hasg) &&
		(alEqual(lang, "rust") || alEqual(lang, "erl")) &&
		(!(alTruthy(xarMnormAltsDisjointP(alTail(pat), vars))))) {
		return true
	} else {
		return xarMnormBadOrListP(alTail(pat), vars, lang, hasg)
	}
}

// Tests whether any sub-pattern contains an unsupported binding `or`.
func xarMnormBadOrListP(pats any, vars any, lang any, hasg any) any {
	if (!pairp(pats)) {
		return nil
	} else if alTruthy(xarMnormBadOrP(alHead(pats), vars, lang, hasg)) {
		return true
	} else {
		return xarMnormBadOrListP(alTail(pats), vars, lang, hasg)
	}
}

// Normalizes and validates the clause patterns of a `match`/`recv-match` clause list (`:after` arms kept).
func xarMnormClauses(cls any, vars any, lang any, racc any) any {
	if (cls == nil) {
		return reverse(racc)
	} else if (!pairp(cls)) {
		return xarRevAppend(racc, cls)
	} else if (!pairp(alHead(cls))) {
		return xarMnormClauses(alTail(cls), vars, lang, alCons(alHead(cls), racc))
	} else {
		cl := alHead(cls)
		pat := alHead(cl)
		hasg := (pairp(alTail(cl)) &&
			symbolp(alHead(alTail(cl))) &&
			(!(alHead(alTail(cl)) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(alTail(cl)))), ":when"))
		if (pairp(pat) && symbolp(alHead(pat)) && alEqual(stringDowncase(alStr(alHead(pat))), ":after")) {
			return xarMnormClauses(alTail(cls), vars, lang, alCons(cl, racc))
		} else if (symbolp(pat) && (!(pat == nil)) && alEqual(stringDowncase(alStr(pat)), "else")) {
			return xarMnormClauses(alTail(cls), vars, lang, alCons(alCons(alSym("_"), alTail(cl)), racc))
		} else {
			xarMnormCheckPat(pat, vars)
			if alTruthy(xarMnormBadOrP(pat, vars, lang, hasg)) {
				panic(alCat("Match error: ", lang, " rendering does not support a guarded variable-binding or-pattern", " with overlapping alternatives"))
			}
			return xarMnormClauses(alTail(cls), vars, lang, alCons(cl, racc))
		}
	}
}

// Normalizes the clause patterns of one `match`/`recv-match` form.
func xarMnormMatchForm(e any, vars any, lang any) any {
	if alEq(alHead(e), alSym("recv-match")) {
		return alCons(alHead(e), xarMnormClauses(alTail(e), vars, lang, nil))
	} else if pairp(alTail(e)) {
		return alCons(alHead(e), alCons(alHead(alTail(e)), xarMnormClauses(alTail(alTail(e)), vars, lang, nil)))
	} else {
		return e
	}
}

// Walk proper lists in depth-first order, retaining the original spine unless a descendant changed.
// local
func xarMnormEval(e any, vars map[any]any, lang string, kstk [][]any) any {
	if ((!pairp(e)) ||
		(!alTruthy(xarProperListP(e))) ||
		alEq(alHead(e), alSym("quote")) ||
		alEq(alHead(e), alSym("__xa_vec_lit")) ||
		alEq(alHead(e), alSym("quasiquote"))) {
		return xarMnormCont(e, vars, lang, kstk)
	} else {
		forms := func() any { if (alEq(alHead(e), alSym("match")) || alEq(alHead(e), alSym("recv-match"))) { return xarMnormMatchForm(e, vars, lang) }; return e }()
		return xarMnormItems(forms, forms, nil, vars, lang, kstk)
	}
}

// Visit only compound children; atoms never need match normalization or a continuation frame.
// local
func xarMnormItems(forms any, rest any, edits []AlPair, vars map[any]any, lang string, kstk [][]any) any {
	if (rest == nil) {
		return xarMnormCont(
			func() any { if (edits == nil) { return forms }; return xarMnormPatch(forms, reverse(edits), nil) }(),
			vars,
			lang,
			kstk,
		)
	} else if pairp(alHead(rest)) {
		return xarMnormEval(alHead(rest), vars, lang, alCons([]any{forms, rest, edits}, kstk))
	} else {
		return xarMnormItems(forms, alTail(rest), edits, vars, lang, kstk)
	}
}

// Record just the changed child and the identity of its original list cell.
// local
func xarMnormCont(val any, vars map[any]any, lang string, kstk [][]any) any {
	if (kstk == nil) {
		return val
	} else {
		fr := alHead(kstk)
		cell := alAt(fr, 1)
		edits := alAt(fr, 2)
		next := func() any { if alEq(val, alHead(cell)) { return edits }; return alCons(alCons(cell, val), edits) }()
		return xarMnormItems(alAt(fr, 0), alTail(cell), next, vars, lang, alTail(kstk))
	}
}

// Rebuild through the last edited cell, sharing the untouched suffix with the input.
// local
func xarMnormPatch(forms any, edits []AlPair, acc []any) any {
	if (edits == nil) {
		return xarRevAppend(acc, forms)
	} else if alEq(forms, caar(edits)) {
		return xarMnormPatch(alTail(forms), alTail(edits), alCons(cdar(edits), acc))
	} else {
		return xarMnormPatch(alTail(forms), edits, alCons(alHead(forms), acc))
	}
}

// Zero-allocation check whether an AST subtree contains any unquoted `match` or `recv-match` form.
// local
func xarMnormHasMatchP(x any) bool {
	if (!pairp(x)) {
		return nil
	} else {
		a := alHead(x)
		if (alEq(a, alSym("quote")) || alEq(a, alSym("__xa_vec_lit")) || alEq(a, alSym("quasiquote"))) {
			return nil
		} else if (alEq(a, alSym("match")) || alEq(a, alSym("recv-match"))) {
			return true
		} else if (pairp(a) && alTruthy(xarMnormHasMatchP(a))) {
			return true
		} else {
			return xarMnormHasMatchP(alTail(x))
		}
	}
}

// Normalize top-level forms, running the continuation-passing rewriter only on forms containing `match`/`recv-match`.
// local
func xarMnormTopLoop(forms any, vars any, lang any, acc any, chg any) any {
	if (forms == nil) {
		if alTruthy(chg) {
			return reverse(acc)
		} else {
			return nil
		}
	} else {
		f := alHead(forms)
		nf := func() any { if alTruthy(xarMnormHasMatchP(f)) { return xarMnormEval(f, vars, lang, nil) }; return f }()
		return xarMnormTopLoop(
			alTail(forms),
			vars,
			lang,
			alCons(nf, acc),
			alOr(chg, func() any { return (!(alEq(nf, f))) }),
		)
	}
}

// Normalizes every match clause pattern of a program before rendering it in `lang`.
func xarMnormForms(forms any, lang any) any {
	if (!alTruthy(xarMnormHasMatchP(forms))) {
		return forms
	} else {
		vars := xarMnormVariants(forms, map[any]any{})
		res := xarMnormTopLoop(forms, vars, lang, nil, nil)
		if (res == nil) {
			return forms
		} else {
			return res
		}
	}
}

// Return true when every byte in `s[i..end)` is a Python ASCII identifier character (`[A-Za-z0-9_]`).
func xarPyIdentSpanP(s any, i any, end any) any {
	if (i >= end) {
		return true
	} else {
		b := alAt(s, i)
		if (((b >= 97) && (b <= 122)) || ((b >= 65) && (b <= 90)) || ((b >= 48) && (b <= 57)) || (b == 95)) {
			return xarPyIdentSpanP(s, alWrap((i + 1)), end)
		} else {
			return nil
		}
	}
}

// Scan rendered Python lines for function parameter annotations (`def ...(...: ...):`) or top-level
// annotated assignments (`ident: Type = ...`) that require `from __future__ import annotations`.
func xarPyHasParamAnnLoop(body any, i any, n any) any {
	if (i >= n) {
		return nil
	} else {
		nl := bytesFindByte(body, i, 10)
		eol := func() any { if (nl < 0) { return n }; return nl }()
		llen := alWrap((eol - i))
		if ((llen >= 6) && alTruthy(stringEqAt(body, i, "def "))) {
			lp := bytesFindByte(body, alWrap((i + 4)), 40)
			if ((lp >= 0) && (lp < eol)) {
				col := stringFind(body, ": ", alWrap((lp + 1)))
				if ((col >= 0) && (col < eol)) {
					return true
				} else {
					return xarPyHasParamAnnLoop(body, alWrap((eol + 1)), n)
				}
			} else {
				return xarPyHasParamAnnLoop(body, alWrap((eol + 1)), n)
			}
		} else if ((llen >= 6) &&
			alTruthy(func() any {
				c0 := alAt(body, i)
				return (((c0 >= 97) && (c0 <= 122)) || ((c0 >= 65) && (c0 <= 90)) || (c0 == 95))
			}())) {
			col := stringFind(body, ": ", i)
			if ((col > i) &&
				(col < eol) &&
				alTruthy(xarPyIdentSpanP(body, i, col)) &&
				alTruthy(func() any {
					eqp := stringFind(body, " = ", alWrap((col + 2)))
					return ((eqp >= 0) && (eqp < eol))
				}())) {
				return true
			} else {
				return xarPyHasParamAnnLoop(body, alWrap((eol + 1)), n)
			}
		} else {
			return xarPyHasParamAnnLoop(body, alWrap((eol + 1)), n)
		}
	}
}

// Detect whether rendered Python code references postponed annotations (`Any`, `Pid`, `Callable`,
// type aliases, parameter/return annotations, or top-level annotated bindings) requiring
// `from __future__ import annotations`.
func xarPyNeedsFutureAnnP(body any, stbl any) any {
	return alOr(
		alHas(stbl, "__has_type_alias"),
		func() any {
			return alOr(
				xarStrContainsP(body, "Callable["),
				func() any {
					return alOr(
						xarStrContainsP(body, "Future["),
						func() any {
							return alOr(
								xarStrContainsP(body, ": Any"),
								func() any {
									return alOr(
										xarStrContainsP(body, "-> Any"),
										func() any {
											return alOr(
												xarStrContainsP(body, "[Any"),
												func() any {
													return alOr(
														xarStrContainsP(body, ", Any"),
														func() any {
															return alOr(
																xarStrContainsP(body, "Any |"),
																func() any {
																	return alOr(
																		xarStrContainsP(body, ": Pid"),
																		func() any {
																			return alOr(
																				xarStrContainsP(body, "-> Pid"),
																				func() any {
																					return alOr(
																						xarStrContainsP(body, "[Pid"),
																						func() any {
																							return alOr(
																								xarStrContainsP(body, ", Pid"),
																								func() any {
																									return alOr(
																										xarStrContainsP(body, ") -> "),
																										func() any {
																											return xarPyHasParamAnnLoop(body, 0, alLen(body))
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

// Full rendering pipeline: match normalization, then per target the Wave-T11 preparation, pre-scan,
// injective mangling, PascalCase collision fix, TS import disambiguation, banner, body, minimal
// `al_*` prelude, and UTF-8 byte escaping.
func xarRenderProgramWithCases(forms0 any, lang any, annotate any, cases any, docmap any) any {
	forms := func() any { if alEqual(lang, "compact") { return forms0 }; return xarMnormForms(xarFfiCbNormForms(xarT18Forms(forms0, lang)), lang) }()
	return xarRenderProgramDispatch(forms, lang, annotate, cases, docmap)
}

// Dispatches a (normalized) program to the compact, Go, Erlang, C++20, Swift, Kotlin, or shared py/js/ts/rust renderer.
func xarRenderProgramDispatch(forms any, lang any, annotate any, cases any, docmap any) any {
	if alEqual(lang, "compact") {
		return xarRenderCompact(
			forms,
			"",
			func() any { if alTruthy(annotate) { return alPut(map[any]any{}, "annotate", true) }; return map[any]any{} }(),
		)
	} else if alEqual(lang, "go") {
		return xarRenderGoProgramFull(forms, annotate, cases, docmap)
	} else if alEqual(lang, "erl") {
		return xarRenderErlProgramDocs(forms, annotate, cases, docmap)
	} else if alEqual(lang, "cpp") {
		return xarRenderCppProgramFull(forms, annotate, cases, docmap)
	} else if alEqual(lang, "swift") {
		return xarRenderSwiftProgramFull(forms, annotate, cases, docmap)
	} else if alEqual(lang, "kotlin") {
		return xarRenderKotlinProgramFull(forms, annotate, cases, docmap)
	} else {
		r := func() any {
			// with-arena
			forms_2, info := xarT11Prepare(forms, lang)
			stats := xarPrescanWithCases(forms_2, cases)
			stbl00 := xarFixPascalCollisions(alPut(alAt(stats, 7), alCat("__kw_", lang), xarBuildMangle(forms_2, lang, alAt(stats, 7))))
			stbl0 := xarT11Stbl(stbl00, info, lang)
			stbl1 := func() any { if alEqual(lang, "ts") { return xarTsPrescanImports(forms_2, stbl0) }; return stbl0 }()
			stbl := func() any { if alEqual(lang, "rust") { return xarT21PrescanBorfns(forms_2, stbl1, nil) }; return stbl1 }()
			banner0 := xarRenderBanner(stats, lang)
			body := xarRenderTopLoopEnv(
				forms_2,
				stbl,
				lang,
				annotate,
				xarEnvSeedTopDefsIn(forms_2, xarEnvEmptyS(lang, stbl), stbl, lang),
				docmap,
				"t:",
				0,
				nil,
			)
			banner1 := func() any {
				if (alEqual(lang, "py") &&
					(!(alTruthy(xarStrContainsP(banner0, "from __future__ import annotations")))) &&
					alTruthy(xarPyNeedsFutureAnnP(body, stbl))) {
					return alCat(banner0, "from __future__ import annotations\n")
				} else {
					return banner0
				}
			}()
			banner := func() any { if alEqual(lang, "py") { return alCat(banner1, xarT21PyBorImports(body)) }; return banner1 }()
			prelude := alCat(xarT11NumPrelude(lang, stbl), xarRenderPrelude(body, lang))
			out := xarFixBytes(
				func() any { if (alLen(body) == 0) { return banner }; return alCat(banner, prelude, "\n", body) }(),
				lang,
			)
			return []any{out, alAt(stats, 0), alAt(stats, 1), alAt(stats, 2), xarCountLines(out)}
		}()
		return alValues(alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4))
	}
}

// Render a parsed program while scanning raw source text first to preserve original type/variant
// casing and positional docblocks across all rendered target languages.
func xarRenderProgramSrc(src any, forms any, lang any, annotate any) any {
	docmap := func() any { if alEqual(lang, "compact") { return map[any]any{} }; return xarScanDocblocks(src) }()
	return xarRenderProgramWithCases(forms, lang, annotate, xarScanDeclCases(src), docmap)
}

// Render a parsed program without raw source casing metadata.
func xarRenderProgram(forms any, lang any, annotate any) any {
	return xarRenderProgramWithCases(forms, lang, annotate, map[any]any{}, map[any]any{})
}

