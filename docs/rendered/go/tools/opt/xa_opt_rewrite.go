// [Alien pure view (go) | 158 fns, 0 structs | 0 effectful]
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
func alMapGetOr(m any, k any, d any) any {
	mp, ok := m.(map[any]any)
	if !ok {
		panic("map-get-or: expected map")
	}
	if v, found := mp[k]; found {
		return v
	}
	return d
}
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
func alAssert(ok bool, kind string) { if !ok { panic(kind + " contract failed") } }
func alValues(xs ...any) []any { return xs }
func alNarrow[T any](x any) T {
	var zero T
	if x == nil { return zero }
	if v, ok := x.(T); ok { return v }
	switch any(zero).(type) {
	case int64:
		if n, ok := x.(int); ok { return any(int64(n)).(T) }
		if p, ok := x.(*int64); ok && p != nil { return any(*p).(T) }
	case *int64:
		switch n := x.(type) {
		case int64: return any(&n).(T)
		case int: v := int64(n); return any(&v).(T)
		}
	case *string:
		if s, ok := x.(string); ok { return any(&s).(T) }
	case *bool:
		if b, ok := x.(bool); ok { return any(&b).(T) }
	case *float64:
		if f, ok := x.(float64); ok { return any(&f).(T) }
	}
	return x.(T)
}

// Drop laws referencing any lexically shadowed symbol before proof verification.
func xaoFilterUnshadowedLawsLoop(laws any, shadow any, acc any) any {
	if (laws == nil) {
		return reverse(acc)
	} else {
		law := alHead(laws)
		if (alTruthy(xaoPatUsesShadowP(xaoLawLhs(law), shadow)) ||
			alTruthy(xaoPatUsesShadowP(xaoLawRhs(law), shadow))) {
			return xaoFilterUnshadowedLawsLoop(alTail(laws), shadow, acc)
		} else {
			return xaoFilterUnshadowedLawsLoop(alTail(laws), shadow, alCons(law, acc))
		}
	}
}

// Filter the law list to only unshadowed laws, short-circuiting when the shadow map is empty.
func xaoFilterUnshadowedLaws(laws any, shadow any) any {
	if ((shadow == nil) || (alLen(shadow) == 0)) {
		return laws
	} else {
		return xaoFilterUnshadowedLawsLoop(laws, shadow, nil)
	}
}

// Iterative pre-scan checking whether an expression calls any unshadowed law-indexed or constant-foldable operator so irrelevant expressions bypass e-graph building.
func xaoExprHasRelevantOpLoop(stk any, relOps any, shadow any) any {
	if (stk == nil) {
		return nil
	} else {
		cur := alHead(stk)
		rem := alTail(stk)
		if ((!pairp(cur)) ||
			(!symbolp(alHead(cur))) ||
			(!alTruthy(xaoProperListP(cur))) ||
			alTruthy(xaoSpecialOpaqueHeadP(alHead(cur))) ||
			alHas(shadow, alHead(cur))) {
			return xaoExprHasRelevantOpLoop(rem, relOps, shadow)
		} else if alHas(relOps, alHead(cur)) {
			return true
		} else {
			return xaoExprHasRelevantOpLoop(xaoRevAppend(alTail(cur), rem), relOps, shadow)
		}
	}
}

// Root-to-lambda operator paths in pre-order (quoted data skipped), one reversed head list per literal lambda.
func xaoLambdaPathsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		e := alHead(it)
		path := alTail(it)
		rem := alTail(stk)
		if ((!pairp(e)) || alTruthy(xaoFlFormP(e))) {
			return xaoLambdaPathsLoop(rem, acc)
		} else if (alEq(alHead(e), alSym("quote")) || alEq(alHead(e), alSym("quasiquote"))) {
			return xaoLambdaPathsLoop(rem, acc)
		} else {
			p2 := alCons(func() any { if symbolp(alHead(e)) { return alHead(e) }; return alSym("xao-call") }(), path)
			return xaoLambdaPathsLoop(
				xaoPushPathItems(e, p2, rem),
				func() any { if alEq(alHead(e), alSym("lambda")) { return alCons(path, acc) }; return acc }(),
			)
		}
	}
}

// Push every element of a (possibly dotted) list with the same parent path onto the lambda-path worklist.
func xaoPushPathItems(xs any, path any, stk any) any {
	if pairp(xs) {
		return xaoPushPathItems(alTail(xs), path, alCons(alCons(alHead(xs), path), stk))
	} else if (xs == nil) {
		return stk
	} else {
		return alCons(alCons(xs, path), stk)
	}
}

// A rewrite must not move, duplicate, drop or create a literal `(lambda ...)`: the compiler checks literal lambdas
// statically in call heads, typed bindings and fn-typed arguments (and xa-try exempts them), so that can change compilation.
func xaoLambdaMovedP(expr any, cand any) bool {
	return (!(alEqual(xaoLambdaPathsLoop([]any{alCons(expr, nil)}, nil), xaoLambdaPathsLoop([]any{alCons(cand, nil)}, nil))))
}

// Heads whose slot 0 the compiler reads as a constructor tag: a quoted '__pvec / '__struct_* symbol or an ADT tag
// number there makes the call a pvec, struct or data value statically.
func xaoVecLikeHeadP(h any) bool {
	return (alEq(h, alSym("vec")) ||
		alEq(h, alSym("__xa_raw_f64_struct")) ||
		alEq(h, alSym("__xa_raw_i64_struct")))
}

// Literal that may act as a constructor tag (number, string, float or quoted form); variables and calls never do.
func xaoTagLitP(x any) bool {
	if pairp(x) {
		return (alEq(alHead(x), alSym("quote")) || alTruthy(xaoFlFormP(x)))
	} else {
		return (!symbolp(x))
	}
}

// Printed keys of the literal slot-0 tags of every vec-like call (quoted data skipped), one per call.
func xaoVecTagsLoop(stk any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if ((!pairp(e)) || alTruthy(xaoFlFormP(e))) {
			return xaoVecTagsLoop(rem, acc)
		} else if (alEq(alHead(e), alSym("quote")) || alEq(alHead(e), alSym("quasiquote"))) {
			return xaoVecTagsLoop(rem, acc)
		} else {
			return xaoVecTagsLoop(
				xaoPushVecOrPair(e, rem),
				func() any {
					if (alTruthy(xaoVecLikeHeadP(alHead(e))) &&
						pairp(alTail(e)) &&
						alTruthy(xaoTagLitP(alHead(alTail(e))))) {
						return alCons(formatSexp(alHead(alTail(e))), acc)
					} else {
						return acc
					}
				}(),
			)
		}
	}
}

// Count how many times each key occurs in a list of strings.
func xaoCountKeys(ks any, m map[string]int64) any {
	if (ks == nil) {
		return m
	} else {
		return xaoCountKeys(alTail(ks), alPut(m, alHead(ks), alWrap((alMapGetOr(m, alHead(ks), 0) + 1))))
	}
}

// True when a rewrite puts a literal into the tag slot of more vec-like calls than before (F1: a folded '__pvec,
// '__struct_* or ADT number would retype a plain (vec ...) and can break compilation).
func xaoVecTagCreatedP(expr any, cand any) bool {
	kc := xaoVecTagsLoop([]any{cand}, nil)
	return ((!(kc == nil)) &&
		alTruthy(func() any {
			me := xaoCountKeys(xaoVecTagsLoop([]any{expr}, nil), map[any]any{})
			mc := xaoCountKeys(kc, map[any]any{})
			return xaoSomeKeyGrewP(mapKeys(mc), mc, me)
		}()))
}

// True when some key has a larger count in `mc` than in `me`.
func xaoSomeKeyGrewP(ks any, mc any, me any) bool {
	if (ks == nil) {
		return nil
	} else if (alGet(mc, alHead(ks)) > alMapGetOr(me, alHead(ks), 0)) {
		return true
	} else {
		return xaoSomeKeyGrewP(alTail(ks), mc, me)
	}
}

// Keep a vec-like call's original slot-0 argument when its separate optimization produced a new literal (F1).
func xaoKeepVecTag(hd any, args any, oargs any) any {
	if (alTruthy(xaoVecLikeHeadP(hd)) &&
		pairp(args) &&
		pairp(oargs) &&
		alTruthy(xaoTagLitP(alHead(oargs))) &&
		(!(alEqual(alHead(oargs), alHead(args))))) {
		return alCons(alHead(args), alTail(oargs))
	} else {
		return oargs
	}
}

// Return the cheapest possible root member directly: only a leaf or zero-argument shift can cost 10.
// The smallest node ID still wins ties, exactly as in extraction. All other candidates need relaxation.
// local
func xaoCost10Member(nids XaoIntList, raw XaoRawTable, red XaoIntSet, best int64) int64 {
	if (nids == nil) {
		return best
	} else {
		nid := alHead(nids)
		if (((best >= 0) && (nid >= best)) || alHas(red, nid)) {
			return xaoCost10Member(alTail(nids), raw, red, best)
		} else {
			enode := xaoNdEnode(alGet(raw, nid))
			return xaoCost10Member(
				alTail(nids),
				raw,
				red,
				func() any {
					if (alEq(alHead(enode), alSym("leaf")) ||
						((alHead(alTail(alTail(enode))) == nil) &&
							(alEq(alHead(alTail(enode)), alSym("fxshl")) || alEq(alHead(alTail(enode)), alSym("fxshr"))))) {
						return nid
					} else {
						return best
					}
				}(),
			)
		}
	}
}

// Resolve the known lower bound without a whole-graph table; otherwise use normal cycle-safe extraction.
// local
func xaoExtractRoot(rootNid int64, eg []any, impureFns any, shadow XaoShadowSet) (int64, []any) {
	cid := xaoFind(rootNid, xaoEgUf(eg))
	best := xaoCost10Member(alGet(xaoEgClasses(eg), cid), xaoEgRaw(eg), xaoEgReduced(eg), -1)
	if (best >= 0) {
		return best, eg
	} else {
		return xaoExtractBest(cid, xaoComputeCosts(eg), eg, map[any]any{}, impureFns, shadow)
	}
}

// Run proof-carrying e-graph saturation on a single expression (with opaque subforms already optimized)
// Returns (values opt-expr steps verified-p changed-p)
func xaoEgraphOptimizeSingle(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any) any {
	return xaoEgraphOptimizeSingleK(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, nil)
}

// E-graph optimization under root class `k` and effect/alias context `tctx`.
func xaoEgraphOptimizeSingleKCtx(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, k any, tctx any) (any, any, any, any) {
	if ((maxIters <= 0) ||
		(nodeCap <= 0) ||
		(!pairp(expr)) ||
		(!symbolp(alHead(expr))) ||
		(!alTruthy(xaoProperListP(expr))) ||
		alTruthy(xaoSpecialOpaqueHeadP(alHead(expr))) ||
		alHas(shadow, alHead(expr))) {
		return expr, nil, true, nil
	} else {
		lawIdx := xaoEnsureLawIndex(laws)
		litRules := alAt(lawIdx, 2)
		relOps := alAt(lawIdx, 3)
		if ((litRules == nil) && (!(alTruthy(xaoExprHasRelevantOpLoop([]any{expr}, relOps, shadow))))) {
			return expr, nil, true, nil
		} else {
			ares := func() any {
				// with-arena
				rootNid, eg1 := xaoAddExpr(expr, xaoEgEmpty(), impureFns, shadow)
				_, eg2 := xaoSatLoopCtx(
				eg1,
				rootNid,
				lawIdx,
				0,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				func() any { if (k == nil) { return nil }; return alCons(rootNid, k) }(),
				tctx,
			)
				if (xaoEgPedges(eg2) == nil) {
					return nil
				} else {
					bestNid, eg3 := xaoExtractRoot(rootNid, eg2, impureFns, shadow)
					nd := alGet(xaoEgRaw(eg3), bestNid)
					if (nd == nil) {
						return nil
					} else {
						cand := xaoNdExpr(nd)
						if (alEqual(cand, expr) ||
							alTruthy(xaoLambdaMovedP(expr, cand)) ||
							alTruthy(xaoVecTagCreatedP(expr, cand))) {
							return nil
						} else {
							steps := xaoExplain(rootNid, bestNid, eg3)
							ok := func() any { if (steps == nil) { return alEqual(expr, cand) }; return xaoVerifyChainLoopKCtx(expr, cand, steps, alAt(lawIdx, 4), impureFns, shadow, intVars, k, tctx) }()
							if alTruthy(ok) {
								return []any{cand, steps}
							} else {
								return 0
							}
						}
					}
				}
			}()
			if (ares == nil) {
				return expr, nil, true, nil
			} else if vecp(ares) {
				return alAt(ares, 0), alAt(ares, 1), true, true
			} else {
				return expr, nil, nil, nil
			}
		}
	}
}

// E-graph optimization where k (nil or the declared return class) marks expr as a def body root for the root exception.
func xaoEgraphOptimizeSingleK(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, k any) any {
	return xaoEgraphOptimizeSingleKCtx(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, k, nil)
}

// Recursive bottom-up optimizer preserving quote, let/let* bindings, lambda params,
// mv-let vars, case keys, setq target, etc., while tracking lexical shadowing, types & proof certs.
// Extract non-nil per-binding proof certificates from a list of let/let* binding cert records.
func xaoBcertsPcerts(bcerts any, acc any) any {
	if (bcerts == nil) {
		return reverse(acc)
	} else {
		bc := alHead(bcerts)
		if ((!(bc == nil)) && (!(alAt(bc, 3) == nil))) {
			return xaoBcertsPcerts(alTail(bcerts), alCons(alAt(bc, 3), acc))
		} else {
			return xaoBcertsPcerts(alTail(bcerts), acc)
		}
	}
}

// Remove any variables mutated by `setq` inside `expr` from the known-integer-variable map (preserving `'non-int` guards).
func xaoDropSetqIv(expr any, hasSetq any, iv any) any {
	if ((hasSetq == nil) || (alLen(iv) == 0)) {
		return iv
	} else {
		return xaoIntvarsDelMutSyms(xaoCollectSetqVars(expr, nil), iv)
	}
}

// Remove variables mutated by `setq` across a list of expressions from the known-integer-variable map (preserving `'non-int` guards).
func xaoDropSetqIvList(exprs any, hasSetq any, iv any) any {
	if ((hasSetq == nil) || (alLen(iv) == 0)) {
		return iv
	} else {
		return xaoIntvarsDelMutSyms(xaoCollectSetqVarsList(exprs, nil), iv)
	}
}

// Depth-bounded sequence optimizer invalidating type facts after any setq.
func xaoOptExprListD(exprs any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64, acc any, certs any, allOk any, anyChg any) (any, any, any, any) {
	if (exprs == nil) {
		return reverse(acc), allOk, anyChg, reverse(certs)
	} else {
		oe, _, ok, chg, pcert := xaoOptimizeExprRecD(
	alHead(exprs),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
		iv1 := xaoDropSetqIv(alHead(exprs), hasSetq, intVars)
		return xaoOptExprListD(
			alTail(exprs),
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			iv1,
			hasSetq,
			epset,
			depth,
			alCons(oe, acc),
			alCons(pcert, certs),
			alAnd(allOk, func() any { return ok }),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Optimize a sequence of expressions in order while invalidating type facts after any setq.
func xaoOptExprList(exprs any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, acc any, certs any, allOk any, anyChg any) any {
	return xaoOptExprListD(
		exprs,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		0,
		acc,
		certs,
		allOk,
		anyChg,
	)
}

// Optimize parallel let/par-let binding RHS expressions and collect per-binding proof certs.
func xaoOptBindings(binds any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64, acc any, bcerts any, allOk any, anyChg any) (any, any, any, any) {
	if (binds == nil) {
		return reverse(acc), allOk, anyChg, reverse(bcerts)
	} else {
		b := alHead(binds)
		if (pairp(b) && alTruthy(xaoListLenEqFast(b, 2))) {
			ov, _, ok, chg, pcert := xaoOptimizeExprRecD(
	alHead(alTail(b)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
			iv1 := xaoDropSetqIv(alHead(alTail(b)), hasSetq, intVars)
			bc := []any{xaoBindVarSym(b), alHead(alTail(b)), ov, pcert, alHead(b)}
			return xaoOptBindings(
				alTail(binds),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				iv1,
				hasSetq,
				epset,
				depth,
				alCons([]any{alHead(b), ov}, acc),
				alCons(bc, bcerts),
				alAnd(allOk, func() any { return ok }),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xaoOptBindings(
				alTail(binds),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				depth,
				alCons(b, acc),
				alCons(nil, bcerts),
				allOk,
				anyChg,
			)
		}
	}
}

// Optimize sequential let* binding RHSes while incrementally updating lexical shadow and type maps.
func xaoOptLetstarBindings(binds any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, muts any, depth int64, acc any, bcerts any, allOk any, anyChg any) (any, any, any, any) {
	if (binds == nil) {
		return reverse(acc), shadow, intVars, []any{allOk, anyChg, reverse(bcerts)}
	} else {
		b := alHead(binds)
		if (pairp(b) && alTruthy(xaoListLenEqFast(b, 2))) {
			ov, _, ok, chg, pcert := xaoOptimizeExprRecD(
	alHead(alTail(b)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
			nb := []any{alHead(b), ov}
			vs := xaoBindVarSym(nb)
			sh1 := func() any { if (vs == nil) { return shadow }; return alPut(shadow, vs, true) }()
			iv0 := xaoDropSetqIv(alHead(alTail(b)), hasSetq, intVars)
			iv1 := func() any { if (muts == nil) { return xaoBindUpdateIntvarsCtx(nb, shadow, iv0, epset) }; return xaoIntvarsDelMutSyms(muts, xaoBindUpdateIntvarsCtx(nb, shadow, iv0, epset)) }()
			bc := []any{vs, alHead(alTail(b)), ov, pcert, alHead(b)}
			return xaoOptLetstarBindings(
				alTail(binds),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				sh1,
				iv1,
				hasSetq,
				epset,
				muts,
				depth,
				alCons(nb, acc),
				alCons(bc, bcerts),
				alAnd(allOk, func() any { return ok }),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xaoOptLetstarBindings(
				alTail(binds),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				muts,
				depth,
				alCons(b, acc),
				alCons(nil, bcerts),
				allOk,
				anyChg,
			)
		}
	}
}

// Symbols the compiler reads as a cond catch-all test (t, else, otherwise when not bound): a rewritten test must
// never become one, since an unbound `else` is an error as an expression but a catch-all as a test.
func xaoCondMarkerP(x any) bool {
	return (symbolp(x) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return (alEqual(s, "t") || alEqual(s, "else") || alEqual(s, "otherwise"))
		}()))
}

// The match/recv-match guard marker (`:when`, compared case-insensitively like the compiler).
func xaoWhenKwP(x any) bool {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), ":when"))
}

// Guardless clause body after optimization: a first form rewritten into the `:when` marker would be re-read as a
// guard, so the original first form (never `:when` in a valid guardless clause) is put back.
func xaoGuardlessBodyFix(body any, obody any) any {
	if (pairp(obody) && alTruthy(xaoWhenKwP(alHead(obody))) && (!alTruthy(xaoWhenKwP(alHead(body))))) {
		return alCons(alHead(body), alTail(obody))
	} else {
		return obody
	}
}

// Optimize cond clause tests and bodies while preserving else/t markers and tracking setq mutations.
func xaoOptCondClauses(clauses any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64, acc any, certs any, allOk any, anyChg any) (any, any, any, any) {
	if (clauses == nil) {
		return reverse(acc), allOk, anyChg, []any{alSym("opaque"), certs}
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
			iv1 := xaoDropSetqIvList(cl, hasSetq, intVars)
			if (pairp(alTail(cl)) && (alEq(alHead(cl), alSym("else")) || alEq(alHead(cl), true))) {
				obody, ok, chg, bcerts := xaoOptExprListD(
	alTail(cl),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
				return xaoOptCondClauses(
					alTail(clauses),
					laws,
					maxIters,
					nodeCap,
					impureFns,
					shadow,
					iv1,
					hasSetq,
					epset,
					depth,
					alCons(alCons(alHead(cl), obody), acc),
					xaoAppendFast(bcerts, certs),
					alAnd(allOk, func() any { return ok }),
					alOr(anyChg, func() any { return chg }),
				)
			} else {
				ocl0, ok, chg0, ccerts := xaoOptExprListD(
	cl,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
				ocl := func() any { if ((!(alEqual(alHead(ocl0), alHead(cl)))) && alTruthy(xaoCondMarkerP(alHead(ocl0)))) { return alCons(alHead(cl), alTail(ocl0)) }; return ocl0 }()
				chg := alAnd(chg0, func() any { return (alEq(ocl, ocl0) || (!(alEqual(ocl, cl)))) })
				ccerts1 := func() any { if alEq(ocl, ocl0) { return ccerts }; return alCons(nil, alTail(ccerts)) }()
				return xaoOptCondClauses(
					alTail(clauses),
					laws,
					maxIters,
					nodeCap,
					impureFns,
					shadow,
					iv1,
					hasSetq,
					epset,
					depth,
					alCons(ocl, acc),
					xaoAppendFast(ccerts1, certs),
					alAnd(allOk, func() any { return ok }),
					alOr(anyChg, func() any { return chg }),
				)
			}
		} else {
			return xaoOptCondClauses(
				alTail(clauses),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				depth,
				alCons(cl, acc),
				certs,
				allOk,
				anyChg,
			)
		}
	}
}

// Optimize case branch bodies while keeping literal dispatch keys untouched.
func xaoOptCaseClauses(clauses any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64, acc any, certs any, allOk any, anyChg any) (any, any, any, any) {
	if (clauses == nil) {
		return reverse(acc), allOk, anyChg, []any{alSym("opaque"), certs}
	} else {
		cl := alHead(clauses)
		if (pairp(cl) && alTruthy(xaoProperListP(cl)) && pairp(alTail(cl))) {
			obody, ok, chg, bcerts := xaoOptExprListD(
	alTail(cl),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
			return xaoOptCaseClauses(
				alTail(clauses),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				depth,
				alCons(alCons(alHead(cl), obody), acc),
				xaoAppendFast(bcerts, certs),
				alAnd(allOk, func() any { return ok }),
				alOr(anyChg, func() any { return chg }),
			)
		} else {
			return xaoOptCaseClauses(
				alTail(clauses),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				depth,
				alCons(cl, acc),
				certs,
				allOk,
				anyChg,
			)
		}
	}
}

// Optimize a pattern clause without leaking pattern bindings or guard mutations into adjacent clauses; `scrut` and
// `scrut-k` supply the scrutinee expression and kind used to taint pattern binders against declared ADT/struct fields.
// local
func xaoOptPatternClause(cl any, scrut any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, scrutK any, depth int64) (any, any, any, any) {
	pat, hasG, guard, body, wkw := xaoSplitMatchClause(cl)
	opat, ok0, chgP, pcerts := xaoT18OptPatD(pat, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, depth)
	ivD := xaoDropSetqIvList(xaoT18CollectPatDflts(pat, nil), hasSetq, intVars)
	pvars := xaoCollectMatchPatVars(pat, nil)
	csh := xaoShadowAddSyms(pvars, shadow)
	civ := xaoMatchClauseIv(pat, scrut, scrutK, shadow, ivD, epset)
	if alTruthy(hasG) {
		og, _, ok1, chg1, gpc := xaoOptimizeExprRecD(guard, laws, maxIters, nodeCap, impureFns, csh, civ, hasSetq, epset, depth)
		civ1 := xaoDropSetqIv(guard, hasSetq, civ)
		obody, ok2, chg2, bcerts := xaoOptExprListD(
	body,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	csh,
	civ1,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		return alCons(opat, alCons(wkw, alCons(og, obody))), alAnd(ok0, func() any { return alAnd(ok1, func() any { return ok2 }) }), alOr(chgP, func() any { return alOr(chg1, func() any { return chg2 }) }), xaoAppendFast(pcerts, alCons(gpc, bcerts))
	} else {
		obody0, ok, chg0, bcerts := xaoOptExprListD(
	body,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	csh,
	civ,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		obody := xaoGuardlessBodyFix(body, obody0)
		chgB := alAnd(chg0, func() any { return (alEq(obody, obody0) || (!(alEqual(obody, body)))) })
		bcerts1 := func() any { if alEq(obody, obody0) { return bcerts }; return alCons(nil, alTail(bcerts)) }()
		return alCons(opat, obody), alAnd(ok0, func() any { return ok }), alOr(chgP, func() any { return chgB }), xaoAppendFast(pcerts, bcerts1)
	}
}

// Optimize a receive timeout before its body so assignments in the timeout invalidate body type facts.
// local
func xaoOptTimeoutClause(cl any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, depth int64) (any, any, any, any) {
	a0 := alHead(cl)
	if pairp(alTail(a0)) {
		oto, _, ok1, chg1, tpc := xaoOptimizeExprRecD(
	alHead(alTail(a0)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
)
		iv1 := xaoDropSetqIv(alHead(alTail(a0)), hasSetq, intVars)
		obody, ok2, chg2, bcerts := xaoOptExprListD(
	alTail(cl),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv1,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		return alCons(alCons(alHead(a0), alCons(oto, alTail(alTail(a0)))), obody), alAnd(ok1, func() any { return ok2 }), alOr(chg1, func() any { return chg2 }), alCons(tpc, bcerts)
	} else {
		obody, ok, chg, bcerts := xaoOptExprListD(
	alTail(cl),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		return alCons(a0, obody), ok, chg, bcerts
	}
}

// Traverse match and receive clauses in source order, keeping opaque certificate order and malformed clauses intact.
// local
func xaoOptPatternClauses(clauses any, scrut any, laws any, maxIters int64, nodeCap int64, impureFns any, shadow any, intVars any, hasSetq bool, epset any, recv bool, scrutK any, depth int64, acc any, certs any, allOk bool, anyChg bool) (any, any, any, any) {
	if (clauses == nil) {
		return reverse(acc), allOk, anyChg, []any{alSym("opaque"), certs}
	} else {
		cl := alHead(clauses)
		out, ok, chg, localCerts := func() any {
	if (!(pairp(cl) && alTruthy(xaoProperListP(cl)))) {
		return alValues(cl, true, nil, nil)
	} else if (alTruthy(recv) &&
		pairp(alHead(cl)) &&
		symbolp(alHead(alHead(cl))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(cl)))), ":after")) {
		return xaoOptTimeoutClause(
			cl,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			intVars,
			hasSetq,
			epset,
			depth,
		)
	} else if pairp(alTail(cl)) {
		return xaoOptPatternClause(
			cl,
			scrut,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			intVars,
			hasSetq,
			epset,
			scrutK,
			depth,
		)
	} else {
		return alValues(cl, true, nil, nil)
	}
}()
		return xaoOptPatternClauses(
			alTail(clauses),
			scrut,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			shadow,
			intVars,
			hasSetq,
			epset,
			recv,
			scrutK,
			depth,
			alCons(out, acc),
			xaoAppendFast(localCerts, certs),
			alAnd(allOk, func() any { return ok }),
			alOr(anyChg, func() any { return chg }),
		)
	}
}

// Match patterns inherit the caller's scrutinee expression and classification.
func xaoOptMatchClauses(clauses any, scrut any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, scrutK any, depth int64, acc any, certs any, allOk any, anyChg any) any {
	return xaoOptPatternClauses(
		clauses,
		scrut,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		nil,
		scrutK,
		depth,
		acc,
		certs,
		allOk,
		anyChg,
	)
}

// Actor messages may be any value including BigInts, and only receive allows an `:after` timeout clause.
func xaoOptRecvClauses(clauses any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64, acc any, certs any, allOk any, anyChg any) any {
	return xaoOptPatternClauses(
		clauses,
		nil,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		true,
		alSym("num"),
		depth,
		acc,
		certs,
		allOk,
		anyChg,
	)
}

// Single-pass classification of a regular call's subexpressions:
//   0 = no special/shadowed descendant AND no relevant law/const-fold op (skip completely!)
//   1 = no special/shadowed descendant, HAS relevant op (run e-graph directly)
//   2 = HAS special/shadowed descendant (optimize children bottom-up first)
func xaoClassifyExprLoop(stk any, relOps any, shadow any, hasRel any) any {
	if (stk == nil) {
		if alTruthy(hasRel) {
			return 1
		} else {
			return 0
		}
	} else {
		cur := alHead(stk)
		rem := alTail(stk)
		if (!pairp(cur)) {
			return xaoClassifyExprLoop(rem, relOps, shadow, hasRel)
		} else {
			hd := alHead(cur)
			if (!symbolp(hd)) {
				return 2
			} else if alEq(hd, alSym("quote")) {
				return xaoClassifyExprLoop(rem, relOps, shadow, hasRel)
			} else if (alTruthy(xaoSpecialOpaqueHeadP(hd)) || alHas(shadow, hd)) {
				return 2
			} else if alTruthy(xaoProperListP(alTail(cur))) {
				return xaoClassifyExprLoop(
					xaoRevAppend(alTail(cur), rem),
					relOps,
					shadow,
					alOr(hasRel, func() any { return alHas(relOps, hd) }),
				)
			} else {
				return 2
			}
		}
	}
}

// Depth-bounded bottom-up AST optimizer without root return-class exception.
func xaoOptimizeExprRecD(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64) any {
	return xaoOptimizeExprRecKD(
		expr,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		nil,
		depth,
	)
}

// Bottom-up AST optimizer preserving special forms, lexical shadowing, setq invalidation, effect scope, and proof certs.
func xaoOptimizeExprRec(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any) any {
	return xaoOptimizeExprRecKD(
		expr,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		nil,
		0,
	)
}

// xao-optimize-expr-rec where root-k (nil or a declared return class) applies the root exception to expr itself only;
// every nested call goes through xao-optimize-expr-rec-d, so no subexpression can narrow.
func xaoOptimizeExprRecK(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, rootK any) any {
	return xaoOptimizeExprRecKD(
		expr,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		shadow,
		intVars,
		hasSetq,
		epset,
		rootK,
		0,
	)
}

// Depth-bounded implementation of xao-optimize-expr-rec-k (leaves expressions past depth 256 verbatim without stack overflow).
func xaoOptimizeExprRecKD(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, rootK any, depth int64) (any, any, any, any, any) {
	if ((depth >= 256) || (!pairp(expr)) || (!alTruthy(xaoProperListP(expr)))) {
		return expr, nil, true, nil, nil
	} else {
		hd := alHead(expr)
		nd := alWrap((depth + 1))
		if (!symbolp(hd)) {
			iv1 := xaoDropSetqIv(hd, hasSetq, intVars)
			oargs, ok2, chg2, acerts := xaoOptExprListD(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv1,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			return func() any { if alTruthy(chg2) { return alCons(hd, oargs) }; return expr }(), nil, ok2, chg2, func() any { if alTruthy(chg2) { return []any{alSym("opaque"), alCons(nil, acerts)} }; return nil }()
		} else if (alEq(hd, alSym("quote")) ||
			alEq(hd, alSym("quasiquote")) ||
			alEq(hd, alSym("unquote")) ||
			alEq(hd, alSym("unquote-splicing"))) {
			return expr, nil, true, nil, nil
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) && (xaoProperListLen(expr) >= 3)) {
			return xaoOptRecLet(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd)
		} else if alEq(hd, alSym("pack-dyn")) {
			return xaoT18bOptPackD(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd)
		} else if alEq(hd, alSym("par-let")) {
			return expr, nil, true, nil, nil
		} else if (alEq(hd, alSym("future")) && alTruthy(xaoListLenEqFast(expr, 2))) {
			obody, _, ok, chg, fpc := xaoOptimizeExprRecD(
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
)
			return func() any { if alTruthy(chg) { return []any{alSym("future"), obody} }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), []any{fpc}} }; return nil }()
		} else if alEq(hd, alSym("future")) {
			return expr, nil, true, nil, nil
		} else if alEq(hd, alSym("->>")) {
			return expr, nil, true, nil, nil
		} else if (alEq(hd, alSym("let*")) && (xaoProperListLen(expr) >= 3)) {
			return xaoOptRecLetstar(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd)
		} else if alEq(hd, alSym("lambda")) {
			return xaoOptRecLambda(expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd)
		} else if (alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) {
			if (!((xaoProperListLen(expr) >= 4) &&
				alTruthy(xaoProperListP(alHead(alTail(expr)))) &&
				alTruthy(xaoValidTypedBindersWithP(alHead(alTail(expr)), epset)))) {
				return expr, nil, true, nil, nil
			} else {
				orhs, _, ok1, chg1, rpc := xaoOptimizeExprRecD(
	nth(2, expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
)
				bsh := xaoShadowAddParams(alHead(alTail(expr)), shadow)
				iv0 := xaoDropSetqIv(nth(2, expr), hasSetq, intVars)
				biv := xaoBindUpdateMvIntvars(alHead(alTail(expr)), nth(2, expr), shadow, intVars, iv0, epset)
				obody, ok2, chg2, bcerts := xaoOptExprListD(
	alTail(alTail(alTail(expr))),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	bsh,
	biv,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
				anyc := alOr(chg1, func() any { return chg2 })
				return func() any { if alTruthy(anyc) { return alCons(hd, alCons(alHead(alTail(expr)), alCons(orhs, obody))) }; return expr }(), nil, alAnd(ok1, func() any { return ok2 }), anyc, func() any { if alTruthy(anyc) { return []any{alSym("opaque"), alCons(rpc, bcerts)} }; return nil }()
			}
		} else if alEq(hd, alSym("cond")) {
			ocl, ok, chg, cpc := xaoOptCondClauses(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			return func() any { if alTruthy(chg) { return alCons(alSym("cond"), ocl) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return cpc }; return nil }()
		} else if (alEq(hd, alSym("case")) && (xaoProperListLen(expr) >= 2)) {
			oscrut, _, ok1, chg1, spc := xaoOptimizeExprRecD(
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
)
			civ := xaoDropSetqIv(alHead(alTail(expr)), hasSetq, intVars)
			ocl, ok2, chg2, cpc := xaoOptCaseClauses(
	alTail(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	civ,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			anyc := alOr(chg1, func() any { return chg2 })
			return func() any { if alTruthy(anyc) { return alCons(alSym("case"), alCons(oscrut, ocl)) }; return expr }(), nil, alAnd(ok1, func() any { return ok2 }), anyc, func() any { if alTruthy(anyc) { return []any{alSym("opaque"), []any{spc, cpc}} }; return nil }()
		} else if (alEq(hd, alSym("match")) && (xaoProperListLen(expr) >= 2)) {
			oscrut, _, ok1, chg1, spc := xaoOptimizeExprRecD(
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
)
			scrutK := xaoScrutineePvarKindCtx(
				alHead(alTail(expr)),
				xaoExprMayBeNonIntCtxP(alHead(alTail(expr)), shadow, intVars, epset),
				shadow,
				intVars,
				epset,
			)
			iv0 := xaoDropSetqIv(alHead(alTail(expr)), hasSetq, intVars)
			ocl, ok2, chg2, cpc := xaoOptMatchClauses(
	alTail(alTail(expr)),
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	scrutK,
	nd,
	nil,
	nil,
	true,
	nil,
)
			anyc := alOr(chg1, func() any { return chg2 })
			return func() any { if alTruthy(anyc) { return alCons(alSym("match"), alCons(oscrut, ocl)) }; return expr }(), nil, alAnd(ok1, func() any { return ok2 }), anyc, func() any { if alTruthy(anyc) { return []any{alSym("opaque"), []any{spc, cpc}} }; return nil }()
		} else if (alEq(hd, alSym("recv-match")) && (xaoProperListLen(expr) >= 1)) {
			ocl, ok, chg, cpc := xaoOptRecvClauses(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			return func() any { if alTruthy(chg) { return alCons(alSym("recv-match"), ocl) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return cpc }; return nil }()
		} else if (alEq(hd, alSym("if-some")) || alEq(hd, alSym("when-some"))) {
			return xaoT18OptSome(hd, expr, laws, maxIters, nodeCap, impureFns, shadow, intVars, hasSetq, epset, nd)
		} else if (alEq(hd, alSym("if-match")) || alEq(hd, alSym("when-match"))) {
			return xaoT18OptIfmatch(
				hd,
				expr,
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				nd,
			)
		} else if (alEq(hd, alSym("module")) || alEq(hd, alSym("import"))) {
			return expr, nil, true, nil, nil
		} else if alEq(hd, alSym("while")) {
			ivW := xaoDropSetqIvList(alTail(expr), hasSetq, intVars)
			oargs, ok, chg, certs := xaoOptExprListD(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	ivW,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			return func() any { if alTruthy(chg) { return alCons(alSym("while"), oargs) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), certs} }; return nil }()
		} else if (alEq(hd, alSym("progn")) ||
			alEq(hd, alSym("with-arena")) ||
			alEq(hd, alSym("catch-return")) ||
			alEq(hd, alSym("return-val"))) {
			oargs, ok, chg, certs := xaoOptExprListD(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			return func() any { if alTruthy(chg) { return alCons(hd, oargs) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), certs} }; return nil }()
		} else if (alEq(hd, alSym("setq")) && alTruthy(xaoListLenEqFast(expr, 3))) {
			ov, _, ok, chg, vpc := xaoOptimizeExprRecD(
	nth(2, expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
)
			return func() any { if alTruthy(chg) { return []any{alSym("setq"), alHead(alTail(expr)), ov} }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), []any{vpc}} }; return nil }()
		} else if alEq(hd, alSym("defvar")) {
			return expr, nil, true, nil, nil
		} else if alHas(shadow, hd) {
			oargs0, ok, chg0, certs0 := xaoOptExprListD(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	nd,
	nil,
	nil,
	true,
	nil,
)
			oargs := xaoKeepVecTag(hd, alTail(expr), oargs0)
			chg := alAnd(chg0, func() any { return (!(alEqual(oargs, alTail(expr)))) })
			certs := func() any { if alEq(oargs, oargs0) { return certs0 }; return alCons(nil, alTail(certs0)) }()
			return func() any { if alTruthy(chg) { return alCons(hd, oargs) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), certs} }; return nil }()
		} else {
			return xaoOptRecApp(
				hd,
				expr,
				laws,
				maxIters,
				nodeCap,
				impureFns,
				shadow,
				intVars,
				hasSetq,
				epset,
				rootK,
				nd,
			)
		}
	}
}

// xao-optimize-expr-rec-k-d arm for let/par-let: optimizes the bindings and then the body under the parallel
// binding envs, returning (values expr steps ok changed cert) with a let cert when the shape allows it.
func xaoOptRecLet(hd any, expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64) (any, any, any, any, any) {
	if (!(alTruthy(xaoProperListP(alHead(alTail(expr)))) &&
		alTruthy(xaoValidLetBindsWithP(alHead(alTail(expr)), nil, epset)))) {
		return expr, nil, true, nil, nil
	} else {
		muts := func() any { if alTruthy(hasSetq) { return xaoCollectSetqVarsList(alTail(alTail(expr)), xaoBindsRhsSetqSyms(alHead(alTail(expr)), nil)) }; return nil }()
		iv0 := func() any { if (muts == nil) { return intVars }; return xaoIntvarsDelMutSyms(muts, intVars) }()
		obinds, ok1, chg1, bcerts := xaoOptBindings(
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		bsh, biv0 := xaoLetUpdateEnvsCtx(obinds, shadow, iv0, shadow, iv0, epset)
		biv := func() any { if (muts == nil) { return biv0 }; return xaoIntvarsDelMutSyms(muts, biv0) }()
		obody, ok2, chg2, bodyCerts := xaoOptExprListD(
	alTail(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	bsh,
	biv,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		anyc := alOr(chg1, func() any { return chg2 })
		pc := func() any {
			if (!alTruthy(anyc)) {
				return nil
			} else if (alEq(hd, alSym("let")) &&
				alTruthy(xaoListLenEqFast(obody, 1)) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(expr)), nil, epset))) {
				return []any{alSym("let"), bcerts, alHead(bodyCerts)}
			} else {
				return []any{alSym("opaque"), xaoAppendFast(xaoBcertsPcerts(bcerts, nil), bodyCerts)}
			}
		}()
		return func() any { if alTruthy(anyc) { return alCons(hd, alCons(obinds, obody)) }; return expr }(), nil, alAnd(ok1, func() any { return ok2 }), anyc, pc
	}
}

// xao-optimize-expr-rec-k-d arm for let*: optimizes the bindings sequentially and the body under the final
// envs, returning (values expr steps ok changed cert) with a let* cert when the shape allows it.
func xaoOptRecLetstar(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64) (any, any, any, any, any) {
	if (!(alTruthy(xaoProperListP(alHead(alTail(expr)))) &&
		alTruthy(xaoValidLetBindsWithP(alHead(alTail(expr)), nil, epset)))) {
		return expr, nil, true, nil, nil
	} else {
		muts := func() any { if alTruthy(hasSetq) { return xaoCollectSetqVarsList(alTail(alTail(expr)), xaoBindsRhsSetqSyms(alHead(alTail(expr)), nil)) }; return nil }()
		iv0 := func() any { if (muts == nil) { return intVars }; return xaoIntvarsDelMutSyms(muts, intVars) }()
		obinds, bsh, biv, binfo := xaoOptLetstarBindings(
	alHead(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	iv0,
	hasSetq,
	epset,
	muts,
	depth,
	nil,
	nil,
	true,
	nil,
)
		ok1 := alAt(binfo, 0)
		chg1 := alAt(binfo, 1)
		bcerts := alAt(binfo, 2)
		obody, ok2, chg2, bodyCerts := xaoOptExprListD(
	alTail(alTail(expr)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	bsh,
	biv,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		anyc := alOr(chg1, func() any { return chg2 })
		pc := func() any {
			if (!alTruthy(anyc)) {
				return nil
			} else if (alTruthy(xaoListLenEqFast(obody, 1)) &&
				alTruthy(xaoValidLetBindsWithP(alHead(alTail(expr)), nil, epset))) {
				return []any{alSym("let*"), bcerts, alHead(bodyCerts)}
			} else {
				return []any{alSym("opaque"), xaoAppendFast(xaoBcertsPcerts(bcerts, nil), bodyCerts)}
			}
		}()
		return func() any { if alTruthy(anyc) { return alCons(alSym("let*"), alCons(obinds, obody)) }; return expr }(), nil, alAnd(ok1, func() any { return ok2 }), anyc, pc
	}
}

// xao-optimize-expr-rec-k-d arm for lambda: optimizes the body under the param-shadowed envs and never lets a
// rewritten first body form be re-read as a -> return annotation.
func xaoOptRecLambda(expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, depth int64) (any, any, any, any, any) {
	lok, params, rpre, body := xaoSplitLambdaPartsWith(expr, epset)
	if (lok == nil) {
		return expr, nil, true, nil, nil
	} else {
		psh := xaoShadowAddParams(params, shadow)
		piv0 := xaoIntvarsUpdateBinderParamsAl(params, intVars, xaoTctxCallerAliases(epset))
		piv := xaoDropSetqIvList(body, hasSetq, piv0)
		obody0, ok, chg0, certs0 := xaoOptExprListD(
	body,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	psh,
	piv,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		hijack := alAnd(
			chg0,
			func() any {
				return ((rpre == nil) &&
					pairp(obody0) &&
					symbolp(alHead(obody0)) &&
					alEqual(stringDowncase(alStr(alHead(obody0))), "->") &&
					(!(symbolp(alHead(body)) && alEqual(stringDowncase(alStr(alHead(body))), "->"))))
			},
		)
		obody := func() any { if alTruthy(hijack) { return alCons(alHead(body), alTail(obody0)) }; return obody0 }()
		chg := alAnd(chg0, func() any { return ((!alTruthy(hijack)) || (!(alEqual(obody, body)))) })
		certs := func() any { if alTruthy(hijack) { return func() any { if alTruthy(chg) { return alCons(nil, alTail(certs0)) }; return nil }() }; return certs0 }()
		return func() any { if alTruthy(chg) { return alCons(alSym("lambda"), alCons(params, xaoAppendFast(rpre, obody))) }; return expr }(), nil, ok, chg, func() any { if alTruthy(chg) { return []any{alSym("opaque"), certs} }; return nil }()
	}
}

// True when list `xs` has strictly more than `lim` elements without computing its full length.
// local
func xaoListLenGtP(xs any, lim int64) bool {
	if (!pairp(xs)) {
		return nil
	} else if (lim <= 0) {
		return true
	} else {
		return xaoListLenGtP(alTail(xs), alWrap((lim - 1)))
	}
}

// True when any directed rule in `drs` has a root pattern matching `arity` arguments.
// local
func xaoDrListArityP(drs [][]any, arity int64) bool {
	if (drs == nil) {
		return nil
	} else if alTruthy(func() any {
		pat := alAt(alHead(drs), 2)
		return alAnd(
			pairp(pat),
			func() any {
				return alAnd(alEq(alHead(pat), alSym("papp")), func() any { return xaoListLenEq(nth(2, pat), arity) })
			},
		)
	}()) {
		return true
	} else {
		return xaoDrListArityP(alTail(drs), arity)
	}
}

// True when a call `(hd a1 ... aN)` can match any directed rule or root constant-fold pass at its own head.
// local
func xaoRootCanMatchP(hd any, arity int64, lawIdx any, rootK any) bool {
	return (((arity == 2) &&
			(alTruthy(xaoConstFoldOpP(hd)) ||
				(alEq(rootK, alSym("i64")) &&
					(alEq(hd, alSym("+")) || alEq(hd, alSym("-")) || alEq(hd, alSym("*")))))) ||
		alTruthy(xaoDrListArityP(alMapGetOr(alAt(lawIdx, 1), hd, nil), arity)))
}

// xao-optimize-expr-rec-k-d arm for a regular call: classifies special descendants and relevant law ops, then
// optimizes args and runs the e-graph on the rebuilt call (root-k applies to this root only).
func xaoOptRecApp(hd any, expr any, laws any, maxIters any, nodeCap any, impureFns any, shadow any, intVars any, hasSetq any, epset any, rootK any, depth int64) any {
	lawIdx := xaoEnsureLawIndex(laws)
	litRules := alAt(lawIdx, 2)
	relOps := alAt(lawIdx, 3)
	cls := xaoClassifyExprLoop(alTail(expr), relOps, shadow, alHas(relOps, hd))
	wideSplit := alAnd(
		(cls == 1),
		func() any {
			return alAnd(
				(litRules == nil),
				func() any {
					return alAnd(
						xaoListLenGtP(alTail(expr), 8),
						func() any {
							return (!(alTruthy(xaoRootCanMatchP(hd, xaoProperListLen(alTail(expr)), lawIdx, rootK))))
						},
					)
				},
			)
		},
	)
	if ((cls == 0) && (litRules == nil)) {
		return alValues(expr, nil, true, nil, nil)
	} else if ((cls == 2) || alTruthy(wideSplit)) {
		oargs0, ok1, chg10, argCerts0 := xaoOptExprListD(
	alTail(expr),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	hasSetq,
	epset,
	depth,
	nil,
	nil,
	true,
	nil,
)
		oargs := xaoKeepVecTag(hd, alTail(expr), oargs0)
		chg1 := alAnd(chg10, func() any { return (!(alEqual(oargs, alTail(expr)))) })
		argCerts := func() any { if alEq(oargs, oargs0) { return argCerts0 }; return alCons(nil, alTail(argCerts0)) }()
		rebuilt := func() any { if alTruthy(chg1) { return alCons(hd, oargs) }; return expr }()
		ivOuter := xaoDropSetqIvList(oargs, hasSetq, intVars)
		if alTruthy(wideSplit) {
			return alValues(rebuilt, nil, ok1, chg1, func() any { if alTruthy(chg1) { return []any{alSym("app"), hd, alTail(expr), oargs, argCerts, nil} }; return nil }())
		} else {
			opt2, steps2, ok2, chg2 := xaoEgraphOptimizeSingleKCtx(
	rebuilt,
	lawIdx,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	ivOuter,
	rootK,
	epset,
)
			anyc := alOr(chg1, func() any { return chg2 })
			return alValues(opt2, steps2, alAnd(ok1, func() any { return ok2 }), anyc, func() any { if alTruthy(anyc) { return []any{alSym("app"), hd, alTail(expr), oargs, argCerts, steps2} }; return nil }())
		}
	} else {
		opt1, steps1, ok1, chg1 := xaoEgraphOptimizeSingleKCtx(
	expr,
	lawIdx,
	maxIters,
	nodeCap,
	impureFns,
	shadow,
	intVars,
	rootK,
	epset,
)
		return alValues(opt1, steps1, ok1, chg1, func() any { if alTruthy(chg1) { return []any{alSym("steps"), steps1} }; return nil }())
	}
}

// Public single-expression entry returning (values opt-expr steps verified-p)
func xaoOptimizeExpr(expr any, laws any, maxIters any, nodeCap any) (any, any, any) {
	lawIdx := xaoEnsureLawIndex(laws)
	hasSetq := (!(xaoCollectSetqVars(expr, nil) == nil))
	opt, steps, ok, _, _ := xaoOptimizeExprRec(
	expr,
	lawIdx,
	maxIters,
	nodeCap,
	nil,
	map[any]any{},
	map[any]any{},
	hasSetq,
	nil,
)
	return opt, steps, ok
}

// Insert both a symbol and its lowercased form into a linear top-level shadow map.
func xaoPutSymBoth(acc XaoUniqShadowSet, s any) XaoUniqShadowSet {
	if (!symbolp(s)) {
		return acc
	} else {
		st := alStr(s)
		low := stringDowncase(st)
		return alNarrow[XaoUniqShadowSet](alPut(alPut(acc, s, true), alSym(low), true))
	}
}

// Insert a struct/ADT type name as a type-only shadow entry: it shadows the builtin op but names no runtime value,
// so an existing value binding `t` (a def, defvar or variant of the same name) is never downgraded to `'type`.
func xaoPutSymType(acc XaoUniqShadowSet, s any) XaoUniqShadowSet {
	if (!symbolp(s)) {
		return acc
	} else {
		low := alSym(stringDowncase(alStr(s)))
		sv := alMapGetOr(acc, s, nil)
		var m1 XaoUniqShadowSet = func() any { if alEq(sv, true) { return acc }; return alPut(acc, s, alSym("type")) }()
		lv := alMapGetOr(m1, low, nil)
		if alEq(lv, true) {
			return m1
		} else {
			return alNarrow[XaoUniqShadowSet](alPut(m1, low, alSym("type")))
		}
	}
}

// Add auto-generated struct accessor (S-field) and updater (S-with-field) names to the top-level shadow map.
func xaoShadowStructFields(sn string, fields []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (fields == nil) {
		return acc
	} else {
		fld := alHead(fields)
		fsym := func() any { if pairp(fld) { return alHead(fld) }; return fld }()
		if (!symbolp(fsym)) {
			return xaoShadowStructFields(sn, alTail(fields), acc)
		} else {
			fstr := alStr(fsym)
			var m1 XaoUniqShadowSet = xaoPutSymBoth(acc, alSym(alCat(sn, "-", fstr)))
			var m2 XaoUniqShadowSet = xaoPutSymBoth(m1, alSym(alCat(sn, "-with-", fstr)))
			return xaoShadowStructFields(sn, alTail(fields), m2)
		}
	}
}

// A one-field struct body `(S (a b))` is ambiguous when `b` is a bare symbol that names no recognized field type
// and no type parameter: it reads either as one typed field `a : b` or as two untyped fields `a` and `b`. Returns
// the second reading's extra field specs, whose generated names may not exist at runtime, or nil when the parse is
// unambiguous.
// local
func xaoStructAmbiguousExtra(r2 any, tpset XaoStrSet) any {
	if (pairp(r2) && (alTail(r2) == nil) && pairp(alHead(r2)) && (!pairp(alHead(alHead(r2))))) {
		f0 := alHead(r2)
		if (alTruthy(xaoListLenEq(f0, 2)) &&
			alTruthy(xaoNonNilSymP(alHead(alTail(f0)))) &&
			(!alTruthy(xaoKnownFieldTypeP(alHead(alTail(f0))))) &&
			(!(alHas(tpset, stringDowncase(alStr(alHead(alTail(f0)))))))) {
			return alTail(f0)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Register the accessor and updater names of an AMBIGUOUS struct field reading as shadow-only (`'type`) entries:
// they still block a same-named builtin rewrite, but they never assert that the name is a defined total value, so
// a reference to one is not treated as non-trapping and cannot be dropped by an `if-same` style rewrite.
// local
func xaoShadowStructFieldsUncertain(sn string, fields []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (fields == nil) {
		return acc
	} else {
		fld := alHead(fields)
		fsym := func() any { if pairp(fld) { return alHead(fld) }; return fld }()
		if (!symbolp(fsym)) {
			return xaoShadowStructFieldsUncertain(sn, alTail(fields), acc)
		} else {
			fstr := alStr(fsym)
			var m1 XaoUniqShadowSet = xaoPutSymType(acc, alSym(alCat(sn, "-", fstr)))
			var m2 XaoUniqShadowSet = xaoPutSymType(m1, alSym(alCat(sn, "-with-", fstr)))
			return xaoShadowStructFieldsUncertain(sn, alTail(fields), m2)
		}
	}
}

// Add auto-generated ADT variant field accessor (V-field) names to the top-level shadow map.
func xaoShadowDataVarFields(vn string, fields []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (fields == nil) {
		return acc
	} else {
		fld := alHead(fields)
		fsym := func() any { if pairp(fld) { return alHead(fld) }; return fld }()
		if (!symbolp(fsym)) {
			return xaoShadowDataVarFields(vn, alTail(fields), acc)
		} else {
			return xaoShadowDataVarFields(
				vn,
				alTail(fields),
				xaoPutSymBoth(acc, alSym(alCat(vn, "-", alStr(fsym)))),
			)
		}
	}
}

// Add ADT variant constructors, predicates (V-p), and field accessors to the top-level shadow map.
func xaoShadowDataVariants(vs []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (vs == nil) {
		return acc
	} else {
		v := alHead(vs)
		if symbolp(v) {
			vstr := alStr(v)
			var m1 XaoUniqShadowSet = xaoPutSymBoth(acc, v)
			var m2 XaoUniqShadowSet = xaoPutSymBoth(m1, alSym(alCat(vstr, "-p")))
			return xaoShadowDataVariants(alTail(vs), m2)
		} else if (pairp(v) && symbolp(alHead(v))) {
			vstr := alStr(alHead(v))
			var m1 XaoUniqShadowSet = xaoPutSymBoth(acc, alHead(v))
			var m2 XaoUniqShadowSet = xaoPutSymBoth(m1, alSym(alCat(vstr, "-p")))
			var m3 XaoUniqShadowSet = func() any { if alTruthy(xaoProperListP(alTail(v))) { return xaoShadowDataVarFields(vstr, alTail(v), m2) }; return m2 }()
			return xaoShadowDataVariants(alTail(vs), m3)
		} else {
			return xaoShadowDataVariants(alTail(vs), acc)
		}
	}
}

// Recognize built-in field type annotations to disambiguate single-field vs parenthesized struct definitions.
func xaoKnownFieldTypeP(x any) bool {
	return (alTruthy(xaoIntTypeP(x)) ||
		alTruthy(xaoListTypeP(x)) ||
		alTruthy(xaoSymBangP(x)) ||
		(symbolp(x) &&
			alTruthy(func() any {
				s := stringDowncase(alStr(x))
				return (alEqual(s, "f64") ||
					alEqual(s, "float") ||
					alEqual(s, "bool") ||
					alEqual(s, "boolean") ||
					alEqual(s, "num") ||
					alEqual(s, "number") ||
					alEqual(s, "str") ||
					alEqual(s, "string") ||
					alEqual(s, "sym") ||
					alEqual(s, "symbol") ||
					alEqual(s, "any") ||
					alEqual(s, "val") ||
					alEqual(s, "map") ||
					alEqual(s, "vec") ||
					alEqual(s, "vector") ||
					alEqual(s, "pvec") ||
					alEqual(s, "i64-vec") ||
					alEqual(s, "f64-vec") ||
					alEqual(s, "f32-vec") ||
					alEqual(s, "i32-vec") ||
					alEqual(s, "u8-vec") ||
					alEqual(s, "pid") ||
					alEqual(s, "slice") ||
					alEqual(s, "pair") ||
					alEqual(s, "future") ||
					alEqual(s, "fn") ||
					alEqual(s, "function"))
			}())) ||
		(pairp(x) &&
			(!alTruthy(xaoFlFormP(x))) &&
			alTruthy(xaoProperListP(x)) &&
			symbolp(alHead(x)) &&
			(!(alHead(x) == nil))))
}

// Collect generic struct and function type parameter names into a lowercase set for field-list disambiguation and
// typing; a constrained `(tyvar TraitName)` binder registers its tyvar, so it types exactly like a plain type param.
func xaoTparamsSet(tps []any, acc XaoUniqStrSet) XaoUniqStrSet {
	if (tps == nil) {
		return acc
	} else if symbolp(alHead(tps)) {
		return xaoTparamsSet(alTail(tps), alPut(acc, stringDowncase(alStr(alHead(tps))), true))
	} else if (pairp(alHead(tps)) && alTruthy(xaoNonNilSymP(alHead(alHead(tps))))) {
		return xaoTparamsSet(alTail(tps), alPut(acc, stringDowncase(alStr(alHead(alHead(tps)))), true))
	} else {
		return xaoTparamsSet(alTail(tps), acc)
	}
}

// Collect function effect parameter names (!e) into a lowercase string set for cap and fn-effect validation.
func xaoEparamsSet(eps []any, acc XaoUniqStrSet) XaoUniqStrSet {
	return xaoTparamsSet(eps, acc)
}

// Extract the field specification list from either flat or parenthesized struct/defstruct syntax.
func xaoExtractStructFieldsWith(r2 any, tpset XaoStrSet) any {
	if (r2 == nil) {
		return nil
	} else if ((alTail(r2) == nil) && pairp(alHead(r2))) {
		f0 := alHead(r2)
		if pairp(alHead(f0)) {
			return f0
		} else if (alTruthy(xaoListLenEq(f0, 2)) &&
			(alTruthy(xaoKnownFieldTypeP(alHead(alTail(f0)))) ||
				(symbolp(alHead(alTail(f0))) && alHas(tpset, stringDowncase(alStr(alHead(alTail(f0)))))))) {
			return r2
		} else {
			return f0
		}
	} else {
		return r2
	}
}

// Extract struct field specifications with an empty generic type-parameter set.
func xaoExtractStructFields(r2 any) any {
	return xaoExtractStructFieldsWith(r2, map[any]any{})
}

// Recognize the Traits v2 `:super` header option keyword, whose following element lists supertraits rather than a
// method spec, so neither contributes a dispatchable method name.
func xaoTraitSuperKwP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Fail-closed taint kind a declared type in a result position (a return type or a field type) forces on every call
// site that reads it: `'ret-exact-int` for `int`/`integer` and `'ret-num` for `num`/`number`, else nil. A refined
// type such as `(int (> result 0))` is classified by its base.
func xaoDeclResultTaintKind(ty any) any {
	base := func() any { if (pairp(ty) && alTruthy(xaoProperListP(ty)) && pairp(alTail(ty))) { return alHead(ty) }; return ty }()
	if alTruthy(xaoExactIntTypeP(base)) {
		return alSym("ret-exact-int")
	} else if alTruthy(xaoNumTypeP(base)) {
		return alSym("ret-num")
	} else {
		return nil
	}
}

// Alias-aware result taint: a declared `(type ...)` alias of `int` or `num`, plain, refined or generic, taints the
// result exactly like the builtin spelling, so a call or field read through an alias can never reach a fixnum-only
// or trusted custom rewrite as an untyped value.
func xaoDeclResultTaintKindAl(ty any, aliases any) any {
	k := xaoDeclResultTaintKind(ty)
	if (!(k == nil)) {
		return k
	} else {
		rk := xaoDeclaredTypeKindAl(ty, aliases)
		if alEq(rk, alSym("exact-int")) {
			return alSym("ret-exact-int")
		} else if alEq(rk, alSym("num")) {
			return alSym("ret-num")
		} else {
			return nil
		}
	}
}

// Record a taint kind under both the exact and the lowercased spelling of a name, matching how shadow entries are
// keyed, so a call site spelled either way is covered.
// local
func xaoTaintsPutSym(acc XaoSymAnyMap, s any, k any) XaoSymAnyMap {
	if ((!symbolp(s)) || (k == nil)) {
		return acc
	} else {
		return alNarrow[XaoSymAnyMap](alPut(alPut(acc, s, k), alSym(stringDowncase(alStr(s))), k))
	}
}

// Declared return type of a def form's tail, or nil: `->` is always the first prefix element (xao-prefix-ret-type).
// local
func xaoDefunDeclRetType(f any) any {
	rest := alTail(alTail(alTail(f)))
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		(!(alHead(rest) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
		pairp(alTail(rest))) {
		return alHead(alTail(rest))
	} else {
		return nil
	}
}

// Lowercased names of a type header's type parameters.
// local
func xaoHdrTparamNames(hdr any) []string {
	return xaoTparamNamesLoop(xaoTypeHdrTparams(hdr), nil)
}

// Lowercases each type parameter name, reading a constrained `(tyvar Trait)` binder as its tyvar.
// local
func xaoTparamNamesLoop(tps []any, acc []string) []string {
	if (!pairp(tps)) {
		return acc
	} else {
		tp := func() any { if pairp(alHead(tps)) { return alHead(alHead(tps)) }; return alHead(tps) }()
		return xaoTparamNamesLoop(
			alTail(tps),
			func() any { if symbolp(tp) { return alCons(stringDowncase(alStr(tp)), acc) }; return acc }(),
		)
	}
}

// Result taint of one field read: an exact `int` for a raw all-`i64` struct slot, a fail-closed `num` for a field
// typed by a declaration type parameter (its instantiation is unknown at the call site), else the declared type's.
// local
func xaoFieldReadTaint(fty any, tps []string, raw bool, aliases any) any {
	if alTruthy(raw) {
		return alSym("ret-exact-int")
	} else if (symbolp(fty) && (!(fty == nil)) && (!(member(stringDowncase(alStr(fty)), tps) == nil))) {
		return alSym("ret-num")
	} else {
		return xaoDeclResultTaintKindAl(fty, aliases)
	}
}

// Record the `int`/`num` taint of every generated field accessor `<prefix>-<field>` of a struct or ADT variant.
// The `<prefix>-with-<field>` updater returns the aggregate, not the field, so it is never tainted.
// local
func xaoTaintsFields(pfx string, fields []any, acc XaoSymAnyMap, aliases any, tps []string, raw bool) XaoSymAnyMap {
	if (fields == nil) {
		return acc
	} else {
		fld := alHead(fields)
		if (!(pairp(fld) && symbolp(alHead(fld)) && pairp(alTail(fld)))) {
			return xaoTaintsFields(pfx, alTail(fields), acc, aliases, tps, raw)
		} else {
			return xaoTaintsFields(
				pfx,
				alTail(fields),
				xaoTaintsPutSym(
					acc,
					alSym(alCat(pfx, "-", alStr(alHead(fld)))),
					xaoFieldReadTaint(alHead(alTail(fld)), tps, raw, aliases),
				),
				aliases,
				tps,
				raw,
			)
		}
	}
}

// Record the field taints of every variant of an ADT declaration.
// local
func xaoTaintsDataVariants(vs []any, acc XaoSymAnyMap, aliases any, tps []string) XaoSymAnyMap {
	if (vs == nil) {
		return acc
	} else {
		v := alHead(vs)
		if (pairp(v) && symbolp(alHead(v)) && alTruthy(xaoProperListP(alTail(v)))) {
			return xaoTaintsDataVariants(
				alTail(vs),
				xaoTaintsFields(alStr(alHead(v)), alTail(v), acc, aliases, tps, nil),
				aliases,
				tps,
			)
		} else {
			return xaoTaintsDataVariants(alTail(vs), acc, aliases, tps)
		}
	}
}

// True for a struct the compiler stores with raw 64-bit `i64` slots (monomorphic, 1..6 fields, all `i64`).
// local
func xaoRawI64StructFieldsP(tps []string, fields []any, aliases any) bool {
	return ((tps == nil) &&
		alTruthy(xaoProperListP(fields)) &&
		alTruthy(xaoListAllPairsP(fields)) &&
		alTruthy(xaoRawI64FtysP(xaoFieldTypesLoop(fields, nil), aliases)))
}

// True when every element is a `(name type)` field spec.
// local
func xaoListAllPairsP(xs []any) bool {
	if (xs == nil) {
		return true
	} else if (pairp(alHead(xs)) && pairp(alTail(alHead(xs)))) {
		return xaoListAllPairsP(alTail(xs))
	} else {
		return nil
	}
}

// Declared types of a `(name type)` field-spec list, in order.
// local
func xaoFieldTypesLoop(fs []any, acc []any) []any {
	if (fs == nil) {
		return reverse(acc)
	} else {
		return xaoFieldTypesLoop(alTail(fs), alCons(alHead(alTail(alHead(fs))), acc))
	}
}

// Record the return taint of one trait member: a Traits v2 `(def m ... -> R ...)` default or declaration, or a
// bodyless Wave-T9C spec `(m (params) -> R ...)`.
// local
func xaoTaintsTraitMember(m any, acc XaoSymAnyMap, aliases any) XaoSymAnyMap {
	if (!(pairp(m) && alTruthy(xaoProperListP(m)) && pairp(alTail(m)))) {
		return acc
	} else if alTruthy(xaoDefunHeadP(alHead(m))) {
		if (xaoProperListLen(m) >= 4) {
			return xaoTaintsPutSym(
				acc,
				xaoFnHdrName(alHead(alTail(m))),
				xaoDeclResultTaintKindAl(xaoDefunDeclRetType(m), aliases),
			)
		} else {
			return acc
		}
	} else if alTruthy(xaoNonNilSymP(alHead(m))) {
		rest := alTail(alTail(m))
		if (pairp(rest) &&
			symbolp(alHead(rest)) &&
			(!(alHead(rest) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(rest))), "->") &&
			pairp(alTail(rest))) {
			return xaoTaintsPutSym(acc, alHead(m), xaoDeclResultTaintKindAl(alHead(alTail(rest)), aliases))
		} else {
			return acc
		}
	} else {
		return acc
	}
}

// Record the return taints of every member of a trait or impl block.
// local
func xaoTaintsMembers(ms []any, acc XaoSymAnyMap, aliases any) XaoSymAnyMap {
	if (ms == nil) {
		return acc
	} else {
		return xaoTaintsMembers(alTail(ms), xaoTaintsTraitMember(alHead(ms), acc, aliases), aliases)
	}
}

// Add the module-qualified `m/name` spelling of every name a module body declares as tainted.
// local
func xaoTaintsPrefixAll(ks []any, sub XaoSymAnyMap, mpfx string, acc XaoSymAnyMap) XaoSymAnyMap {
	if (ks == nil) {
		return acc
	} else {
		s := alHead(ks)
		return xaoTaintsPrefixAll(
			alTail(ks),
			sub,
			mpfx,
			xaoTaintsPutSym(acc, alSym(alCat(mpfx, "/", stringDowncase(alStr(s)))), alGet(sub, s)),
		)
	}
}

// Index every declared `int`/`num` result position a call site can read: def, impl and trait method return types
// and struct/ADT field accessors, module-qualified names included. The optimizer keeps no type for a call result,
// so without this index an `int` field or an `int`-returning callee would reach a fixnum-only or trusted custom
// rewrite as an untyped value; with it, every such operand fails closed exactly like an `int` parameter.
func xaoCollectTaintDeclsAl(forms []any, acc XaoSymAnyMap, aliases any) XaoSymAnyMap {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)) && alTruthy(xaoProperListP(f)))) {
			return xaoCollectTaintDeclsAl(alTail(forms), acc, aliases)
		} else {
			hd := alHead(f)
			if (alTruthy(xaoDefunHeadP(hd)) &&
				(xaoProperListLen(f) >= 4) &&
				alTruthy(xaoFnHdrValidP(alHead(alTail(f))))) {
				return xaoCollectTaintDeclsAl(
					alTail(forms),
					xaoTaintsPutSym(
						acc,
						xaoFnHdrName(alHead(alTail(f))),
						xaoDeclResultTaintKindAl(xaoDefunDeclRetType(f), aliases),
					),
					aliases,
				)
			} else if (alEq(hd, alSym("struct")) || alEq(hd, alSym("defstruct"))) {
				snSym := xaoTypeHdrName(alHead(alTail(f)))
				if (snSym == nil) {
					return xaoCollectTaintDeclsAl(alTail(forms), acc, aliases)
				} else {
					tpset := xaoTparamsSet(xaoTypeHdrTparams(alHead(alTail(f))), map[any]any{})
					tps := xaoHdrTparamNames(alHead(alTail(f)))
					fields := xaoExtractStructFieldsWith(alTail(alTail(f)), tpset)
					raw := xaoRawI64StructFieldsP(tps, fields, aliases)
					acc1 := func() any { if (xaoStructAmbiguousExtra(alTail(alTail(f)), tpset) == nil) { return acc }; return xaoTaintsFields(alStr(snSym), alTail(alTail(f)), acc, aliases, tps, raw) }()
					return xaoCollectTaintDeclsAl(
						alTail(forms),
						xaoTaintsFields(alStr(snSym), fields, acc1, aliases, tps, raw),
						aliases,
					)
				}
			} else if alEq(hd, alSym("newtype")) {
				return xaoCollectTaintDeclsAl(alTail(forms), xaoT21aTaintNewtype(f, acc, aliases), aliases)
			} else if alEq(hd, alSym("data")) {
				if alTruthy(xaoProperListP(alTail(alTail(f)))) {
					return xaoCollectTaintDeclsAl(
						alTail(forms),
						xaoTaintsDataVariants(alTail(alTail(f)), acc, aliases, xaoHdrTparamNames(alHead(alTail(f)))),
						aliases,
					)
				} else {
					return xaoCollectTaintDeclsAl(alTail(forms), acc, aliases)
				}
			} else if (alEq(hd, alSym("module")) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				mal := xaoTaintModuleAliases(alTail(alTail(f)), aliases)
				sub := xaoCollectTaintDeclsAl(alTail(alTail(f)), map[any]any{}, mal)
				return xaoCollectTaintDeclsAl(alTail(forms), xaoTaintsPrefixAll(mapKeys(sub), sub, mpfx, acc), aliases)
			} else if alTruthy(xaoOptTraitFormP(f)) {
				return xaoCollectTaintDeclsAl(
					alTail(forms),
					xaoTaintsMembers(alTail(alTail(f)), acc, aliases),
					aliases,
				)
			} else if alTruthy(xaoOptImplFormP(f)) {
				return xaoCollectTaintDeclsAl(
					alTail(forms),
					xaoTaintsMembers(alTail(alTail(f)), acc, aliases),
					aliases,
				)
			} else if alTruthy(xaoOptParamImplFormP(f)) {
				return xaoCollectTaintDeclsAl(
					alTail(forms),
					xaoTaintsMembers(alTail(alTail(alTail(f))), acc, aliases),
					aliases,
				)
			} else {
				return xaoCollectTaintDeclsAl(alTail(forms), acc, aliases)
			}
		}
	}
}

// A module body's own `(type ...)` declarations are in scope for its taints, so collect them over the enclosing
// scope; a malformed declaration set falls back to the enclosing aliases rather than dropping the scope.
// local
func xaoTaintModuleAliases(body []any, aliases any) any {
	r := xaoCollectTypeAliasesLoop(
		body,
		func() any { if (aliases == nil) { return map[any]any{} }; return aliases }(),
	)
	if alTruthy(alHead(r)) {
		return alTail(r)
	} else {
		return aliases
	}
}

// Index declared `int`/`num` result positions with no alias scope.
func xaoCollectTaintDecls(forms []any, acc XaoSymAnyMap) XaoSymAnyMap {
	return xaoCollectTaintDeclsAl(forms, acc, nil)
}

// Index the declared `int`/`num` result positions of a module body under both their plain and module-qualified
// spellings, so a call inside the module and a qualified call outside it fail closed alike.
func xaoCollectModuleTaintsAl(body []any, mpfx string, acc XaoSymAnyMap, aliases any) XaoSymAnyMap {
	sub := xaoCollectTaintDeclsAl(body, map[any]any{}, aliases)
	return xaoTaintsPrefixAll(mapKeys(sub), sub, mpfx, xaoTaintsMerge(mapKeys(sub), sub, acc))
}

// Index a module body's declared result positions with no alias scope.
func xaoCollectModuleTaints(body []any, mpfx string, acc XaoSymAnyMap) XaoSymAnyMap {
	return xaoCollectModuleTaintsAl(body, mpfx, acc, nil)
}

// Merge one taint map into another, keeping every entry of both.
func xaoTaintsMerge(ks []any, src XaoSymAnyMap, dst XaoSymAnyMap) XaoSymAnyMap {
	if (ks == nil) {
		return dst
	} else {
		return xaoTaintsMerge(alTail(ks), src, alPut(dst, alHead(ks), alGet(src, alHead(ks))))
	}
}

// A trait method name is callable wherever the trait is in scope and dispatches to an impl, so it shadows any
// same-named builtin for the whole file; bodyless member specs contribute their head symbol, Traits v2 `(def m ...)`
// default methods contribute the declared method name, and a `:super` option with its supertrait list contributes none.
func xaoShadowTraitMembers(ms []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (ms == nil) {
		return acc
	} else {
		m := alHead(ms)
		if alTruthy(xaoTraitSuperKwP(m)) {
			return xaoShadowTraitMembers(
				func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }(),
				acc,
			)
		} else if (pairp(m) && alTruthy(xaoDefunHeadP(alHead(m))) && pairp(alTail(m))) {
			mn := xaoFnHdrName(alHead(alTail(m)))
			return xaoShadowTraitMembers(
				alTail(ms),
				func() any { if alTruthy(xaoNonNilSymP(mn)) { return xaoPutSymBoth(acc, mn) }; return acc }(),
			)
		} else if (pairp(m) && alTruthy(xaoNonNilSymP(alHead(m)))) {
			return xaoShadowTraitMembers(alTail(ms), xaoPutSymBoth(acc, alHead(m)))
		} else {
			return xaoShadowTraitMembers(alTail(ms), acc)
		}
	}
}

// Collect all top-level definitions (defuns, defvars, structs, ADTs, traits, and module-qualified names) that shadow builtins.
func xaoCollectTopShadow(forms []any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (!(pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)))) {
			return xaoCollectTopShadow(alTail(forms), acc)
		} else {
			hd := alHead(f)
			if (alTruthy(xaoDefunHeadP(hd)) && alTruthy(xaoFnHdrValidP(alHead(alTail(f))))) {
				return xaoCollectTopShadow(alTail(forms), xaoPutSymBoth(acc, xaoFnHdrName(alHead(alTail(f)))))
			} else if (alTruthy(xaoDefunHeadP(hd)) &&
				pairp(alHead(alTail(f))) &&
				alTruthy(xaoNonNilSymP(alHead(alHead(alTail(f)))))) {
				return xaoCollectTopShadow(alTail(forms), xaoPutSymBoth(acc, alHead(alHead(alTail(f)))))
			} else if (alTruthy(xaoDefunHeadP(hd)) && alTruthy(xaoNonNilSymP(alHead(alTail(f))))) {
				return xaoCollectTopShadow(alTail(forms), xaoPutSymBoth(acc, alHead(alTail(f))))
			} else if (alEq(hd, alSym("defvar")) && symbolp(alHead(alTail(f)))) {
				return xaoCollectTopShadow(alTail(forms), xaoPutSymBoth(acc, alHead(alTail(f))))
			} else if (alEq(hd, alSym("defstruct")) || alEq(hd, alSym("struct"))) {
				snSym := xaoTypeHdrName(alHead(alTail(f)))
				if (snSym == nil) {
					return xaoCollectTopShadow(alTail(forms), acc)
				} else {
					sn := alStr(snSym)
					tpset := xaoTparamsSet(xaoTypeHdrTparams(alHead(alTail(f))), map[any]any{})
					fields := xaoExtractStructFieldsWith(alTail(alTail(f)), tpset)
					extra := xaoStructAmbiguousExtra(alTail(alTail(f)), tpset)
					var m1 XaoUniqShadowSet = xaoPutSymType(acc, snSym)
					var m2 XaoUniqShadowSet = xaoPutSymBoth(m1, alSym(alCat("make-", sn)))
					var m3 XaoUniqShadowSet = xaoPutSymBoth(m2, alSym(alCat(sn, "-p")))
					var m4 XaoUniqShadowSet = func() any { if (extra == nil) { return xaoShadowStructFields(sn, fields, m3) }; return xaoShadowStructFieldsUncertain(sn, extra, xaoShadowStructFields(sn, []any{alHead(fields)}, m3)) }()
					return xaoCollectTopShadow(alTail(forms), m4)
				}
			} else if alEq(hd, alSym("newtype")) {
				return xaoCollectTopShadow(alTail(forms), xaoT21aShadowNewtype(f, acc))
			} else if alEq(hd, alSym("data")) {
				tnSym := xaoTypeHdrName(alHead(alTail(f)))
				if (tnSym == nil) {
					return xaoCollectTopShadow(alTail(forms), acc)
				} else {
					tn := alStr(tnSym)
					var m1 XaoUniqShadowSet = xaoPutSymType(acc, tnSym)
					var m2 XaoUniqShadowSet = xaoPutSymBoth(m1, alSym(alCat(tn, "-p")))
					var m3 XaoUniqShadowSet = func() any { if alTruthy(xaoProperListP(alTail(alTail(f)))) { return xaoShadowDataVariants(alTail(alTail(f)), m2) }; return m2 }()
					return xaoCollectTopShadow(alTail(forms), m3)
				}
			} else if (alEq(hd, alSym("module")) && symbolp(alHead(alTail(f)))) {
				mpfx := stringDowncase(alStr(alHead(alTail(f))))
				sub := xaoCollectTopShadow(alTail(alTail(f)), map[any]any{})
				var acc1 XaoUniqShadowSet = xaoShadowPrefixAll(mapKeys(sub), sub, mpfx, acc)
				return xaoCollectTopShadow(alTail(forms), acc1)
			} else if alTruthy(xaoOptTraitFormP(f)) {
				return xaoCollectTopShadow(
					alTail(forms),
					xaoShadowTraitMembers(
						alTail(alTail(f)),
						xaoPutSymType(xaoT18bShadowTrait(f, acc), alHead(alHead(alTail(f)))),
					),
				)
			} else if alTruthy(xaoOptImplFormP(f)) {
				return xaoCollectTopShadow(alTail(forms), xaoCollectTopShadow(alTail(alTail(f)), acc))
			} else if alTruthy(xaoOptParamImplFormP(f)) {
				return xaoCollectTopShadow(alTail(forms), xaoCollectTopShadow(alTail(alTail(alTail(f))), acc))
			} else {
				return xaoCollectTopShadow(alTail(forms), acc)
			}
		}
	}
}

// Add module-qualified (mod/sym) shadow-only entries for every symbol defined inside a module.
// Marked `'type` (non-`t`) so unexported/unimported qualified names block builtin rewrites without becoming droppable total values.
func xaoShadowPrefixAll(ks []any, sub any, mpfx string, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (ks == nil) {
		return acc
	} else {
		s := alHead(ks)
		q := alSym(alCat(mpfx, "/", stringDowncase(alStr(s))))
		return xaoShadowPrefixAll(alTail(ks), sub, mpfx, alPut(acc, q, alSym("type")))
	}
}

// Insert shadow-only (`'type`) entries from `ks` into `dst` without downgrading existing proven value bindings (`t`).
func xaoShadowMergeOpOnlyLoop(ks []any, dst XaoShadowSet) XaoShadowSet {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		return xaoShadowMergeOpOnlyLoop(
			alTail(ks),
			func() any { if alEq(alMapGetOr(dst, k, nil), true) { return dst }; return alPut(dst, k, alSym("type")) }(),
		)
	}
}

// Merge operator-shadowing entries from `extra` into `base` without claiming imported/external symbols are droppable values.
func xaoShadowMergeOpOnly(base XaoShadowSet, extra XaoShadowSet) XaoShadowSet {
	return xaoShadowMergeOpOnlyLoop(mapKeys(extra), base)
}

// Insert entries from `src` into `dst`, setting `t` for value bindings and `'type` for shadow-only entries without downgrading existing `t` bindings.
func xaoShadowMergePreserveLoop(ks []any, src XaoShadowSet, dst XaoShadowSet) XaoShadowSet {
	if (ks == nil) {
		return dst
	} else {
		k := alHead(ks)
		v := alGet(src, k)
		ndst := func() any {
			if alEq(v, true) {
				return alPut(dst, k, true)
			} else if alEq(alMapGetOr(dst, k, nil), true) {
				return dst
			} else {
				return alPut(dst, k, alSym("type"))
			}
		}()
		return xaoShadowMergePreserveLoop(alTail(ks), src, ndst)
	}
}

// Merge shadow entries from `extra` into `base`, preserving existing `t` value bindings while keeping shadow-only `'type` entries non-`t`.
func xaoShadowMergePreserveVal(base XaoShadowSet, extra XaoShadowSet) XaoShadowSet {
	return xaoShadowMergePreserveLoop(mapKeys(extra), extra, base)
}

// Copy all entries from one map into another over an explicit key list.
func xaoShadowMergeLoop[K any, V any](ks []K, src map[K]V, dst map[K]V) map[K]V {
	if (ks == nil) {
		return dst
	} else {
		return xaoShadowMergeLoop(alTail(ks), src, alPut(dst, alHead(ks), src[alHead(ks)]))
	}
}

// Merge two maps without mutating either input (entries in `b` override `a`).
func xaoShadowMerge[K any, V any](a map[K]V, b map[K]V) map[K]V {
	return xaoShadowMergeLoop(mapKeys(b), b, a)
}

// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem with step-replay verification under `piv`/`law-map`/`tctx`.
// local
func xaoDefunCertifiablePCtx(params any, allowBig any, origBody any, optBody any, bodyCerts any, chg any, ok any, psh any, piv any, lawMap any, bmap any, tctx any) any {
	if ((chg == nil) ||
		(ok == nil) ||
		(!(alTruthy(xaoListLenEq(origBody, 1)))) ||
		(!(alTruthy(xaoListLenEq(optBody, 1)))) ||
		(!(alTruthy(xaoListLenEq(bodyCerts, 1))))) {
		return nil
	} else {
		pok, _, vmap, _ := xaoBuildParamCertEnvs(params, allowBig, map[any]any{}, nil, map[any]any{}, map[any]any{})
		if (pok == nil) {
			return nil
		} else {
			eOrig := alHead(origBody)
			eOpt := alHead(optBody)
			pc := alHead(bodyCerts)
			return alAnd(
				(!(alEqual(eOrig, eOpt))),
				func() any {
					return xaoCertPcertOkPCtx(eOrig, eOpt, pc, vmap, psh, piv, lawMap, bmap, tctx)
				},
			)
		}
	}
}

// Check whether a rewritten defun can emit a complete Lean 4 soundness theorem
func xaoDefunCertifiableP(params any, allowBig any, origBody any, optBody any, bodyCerts any, chg any, ok any, psh any, bmap any) any {
	return xaoDefunCertifiablePCtx(
		params,
		allowBig,
		origBody,
		optBody,
		bodyCerts,
		chg,
		ok,
		psh,
		nil,
		nil,
		bmap,
		nil,
	)
}

// Gather explicitly exported symbol names from (export ...) forms inside a module body.
func xaoCollectModBodyExps(body []any, exps XaoShadowSet, hasExp bool) struct{ Head bool; Tail XaoShadowSet } {
	if (body == nil) {
		return struct{ Head bool; Tail XaoShadowSet }{Head: hasExp, Tail: exps}
	} else {
		f := alHead(body)
		if (pairp(f) && alEq(alHead(f), alSym("export")) && alTruthy(xaoProperListP(f))) {
			return xaoCollectModBodyExps(alTail(body), xaoAppendSymsToMap(alTail(f), exps), true)
		} else {
			return xaoCollectModBodyExps(alTail(body), exps, hasExp)
		}
	}
}

// Shared-map variant inserting both a symbol and its lowercased spelling into a shadow/export map.
func xaoPutSymBothShared(acc XaoShadowSet, s any) XaoShadowSet {
	if (!symbolp(s)) {
		return acc
	} else {
		st := alStr(s)
		low := stringDowncase(st)
		return alNarrow[XaoShadowSet](alPut(alPut(acc, s, true), alSym(low), true))
	}
}

// Insert a list of symbol names (both exact and lowercased) into a shared shadow/export map.
func xaoAppendSymsToMap(xs []any, acc XaoShadowSet) XaoShadowSet {
	if (xs == nil) {
		return acc
	} else if symbolp(alHead(xs)) {
		return xaoAppendSymsToMap(alTail(xs), xaoPutSymBothShared(acc, alHead(xs)))
	} else {
		return xaoAppendSymsToMap(alTail(xs), acc)
	}
}

// Re-kind one explicit export/import name against the defining module's own shadow map, returning `t` only for
// genuine defined value bindings and `'type` (shadow-only) for types or missing names.
func xaoExportKind(s any, own any) any {
	if (alEq(alMapGetOr(own, s, nil), true) ||
		alEq(alMapGetOr(own, alSym(stringDowncase(alStr(s))), nil), true)) {
		return true
	} else {
		return alSym("type")
	}
}

// Carry each key of an explicit (export ...) map over at the kind the module body actually defines it with.
func xaoRekindExportsLoop(ks []any, own any, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		return xaoRekindExportsLoop(alTail(ks), own, alPut(acc, k, xaoExportKind(k, own)))
	}
}

// Project an explicit module export map onto the module body's definition kinds: an exported struct/ADT type name
// names no runtime value, so importers must not treat it as a bound value.
func xaoRekindExports(exps any, own any) XaoShadowSet {
	return xaoRekindExportsLoop(mapKeys(exps), own, map[any]any{})
}

// Insert an (import ... :only (...)) name list into a shadow map, marking a symbol as a bound value (`t`) only
// when the module explicitly exports it as a value; otherwise adding a shadow-only `'type` entry.
func xaoAppendOnlySyms(xs []any, emap any, acc XaoShadowSet) XaoShadowSet {
	if (xs == nil) {
		return acc
	} else if symbolp(alHead(xs)) {
		s := alHead(xs)
		low := alSym(stringDowncase(alStr(s)))
		isVal := ((!(emap == nil)) && alEq(xaoExportKind(s, emap), true))
		a1 := func() any {
			if alTruthy(isVal) {
				return alPut(acc, s, true)
			} else if alEq(alMapGetOr(acc, s, nil), true) {
				return acc
			} else {
				return alPut(acc, s, alSym("type"))
			}
		}()
		a2 := func() any {
			if alTruthy(isVal) {
				return alPut(a1, low, true)
			} else if alEq(alMapGetOr(a1, low, nil), true) {
				return a1
			} else {
				return alPut(a1, low, alSym("type"))
			}
		}()
		return xaoAppendOnlySyms(alTail(xs), emap, a2)
	} else {
		return xaoAppendOnlySyms(alTail(xs), emap, acc)
	}
}

// Collect per-module exported symbol sets while keeping exportless modules shadow-only (`'type`).
func xaoCollectModExportsWithImps(forms []any, acc XaoModExports) XaoModExports {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			(xaoProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			er := xaoCollectModBodyExps(alTail(alTail(f)), map[any]any{}, nil)
			emap := func() any {
				if alTruthy(alHead(er)) {
					return xaoRekindExports(alTail(er), xaoCollectTopShadow(alTail(alTail(f)), map[any]any{}))
				} else {
					return xaoShadowMergeOpOnly(
						map[any]any{},
						xaoApplyImportsInBody(
							alTail(alTail(f)),
							acc,
							xaoCollectTopShadow(alTail(alTail(f)), map[any]any{}),
						),
					)
				}
			}()
			return xaoCollectModExportsWithImps(alTail(forms), alPut(acc, mname, emap))
		} else {
			return xaoCollectModExportsWithImps(alTail(forms), acc)
		}
	}
}

// Return true if `forms` contains a top-level `(module <mname> ...)` matching `mname` case-insensitively.
func xaoHasTopModuleP(forms []any, mname string) bool {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) &&
		alEq(alHead(alHead(forms)), alSym("module")) &&
		(xaoProperListLen(alHead(forms)) >= 2) &&
		symbolp(alHead(alTail(alHead(forms)))) &&
		alEqual(stringDowncase(alStr(alHead(alTail(alHead(forms))))), mname)) {
		return true
	} else {
		return xaoHasTopModuleP(alTail(forms), mname)
	}
}

// Merge exported symbol tables from an externally imported module file (wrapped or bare) into `mod-exps`.
func xaoCollectExtModExports(extForms []any, mname string, modExps XaoModExports) XaoModExports {
	me0 := xaoCollectModExports(extForms, modExps)
	me1 := xaoCollectModExportsWithImps(extForms, me0)
	if alTruthy(xaoHasTopModuleP(extForms, mname)) {
		return me1
	} else {
		er := xaoCollectModBodyExps(extForms, map[any]any{}, nil)
		emap := func() any {
			if alTruthy(alHead(er)) {
				return xaoRekindExports(alTail(er), xaoCollectTopShadow(extForms, map[any]any{}))
			} else {
				return xaoShadowMergeOpOnly(
					map[any]any{},
					xaoApplyImportsInBody(extForms, me1, xaoCollectTopShadow(extForms, map[any]any{})),
				)
			}
		}()
		return alNarrow[XaoModExports](alPut(me1, mname, emap))
	}
}

// Map each in-file module name to its exported symbol table (keeping exportless modules shadow-only `'type`).
func xaoCollectModExports(forms []any, acc XaoModExports) XaoModExports {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			(xaoProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			mname := stringDowncase(alStr(alHead(alTail(f))))
			er := xaoCollectModBodyExps(alTail(alTail(f)), map[any]any{}, nil)
			own := xaoCollectTopShadow(alTail(alTail(f)), map[any]any{})
			emap := func() any { if alTruthy(alHead(er)) { return xaoRekindExports(alTail(er), own) }; return xaoShadowMergeOpOnly(map[any]any{}, own) }()
			return xaoCollectModExports(alTail(forms), alPut(acc, mname, emap))
		} else {
			return xaoCollectModExports(alTail(forms), acc)
		}
	}
}

// Check whether a byte is a valid leading character of a module or alias segment (ASCII letter or underscore).
func xaoModSegStartP(c int64) bool {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Check whether a byte is valid inside a module or alias segment (alphanumeric, underscore, or hyphen).
func xaoModSegCharP(c int64) bool {
	return (alTruthy(xaoModSegStartP(c)) || ((c >= 48) && (c <= 57)) || (c == 45))
}

// Tail-recursively validate remaining bytes of a single module alias segment.
func xaoValidModSegLoop(s string, i int64, n int64) bool {
	if (i >= n) {
		return true
	} else if alTruthy(xaoModSegCharP(alAt(s, i))) {
		return xaoValidModSegLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Validate a single module alias segment (1..64 bytes, leading letter/underscore, rest alphanumeric/_/-).
func xaoValidModSegP(s string) bool {
	n := alLen(s)
	return ((n >= 1) &&
		(n <= 64) &&
		alTruthy(xaoModSegStartP(alAt(s, 0))) &&
		alTruthy(xaoValidModSegLoop(s, 1, n)))
}

// Tail-recursively validate 1..8 dot-separated module segments with safe identifier characters.
func xaoValidModNameLoop(s string, i int64, n int64, segLen int64, segCnt int64) bool {
	if (i >= n) {
		return ((segLen > 0) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			if ((segLen == 0) || (segCnt >= 8)) {
				return nil
			} else {
				return xaoValidModNameLoop(s, alWrap((i + 1)), n, 0, alWrap((segCnt + 1)))
			}
		} else if (segLen == 0) {
			if alTruthy(xaoModSegStartP(c)) {
				return xaoValidModNameLoop(s, alWrap((i + 1)), n, 1, segCnt)
			} else {
				panic("non-exhaustive")
			}
		} else if alTruthy(xaoModSegCharP(c)) {
			return xaoValidModNameLoop(s, alWrap((i + 1)), n, alWrap((segLen + 1)), segCnt)
		} else {
			return nil
		}
	}
}

// Enforce Alien module name syntax (1..64 bytes, 1..8 dotted identifier segments), blocking path traversal.
func xaoValidModNameP(s string) bool {
	n := alLen(s)
	return ((n >= 1) && (n <= 64) && alTruthy(xaoValidModNameLoop(s, 0, n, 0, 1)))
}

// Tail-recursively split a validated dotted module name on '.' into relative path segments.
func xaoSplitModSegsLoop(s string, i int64, n int64, start int64, acc XaoStrList) XaoStrList {
	if (i >= n) {
		return reverse(alCons(alSub(s, start, n), acc))
	} else if (alAt(s, i) == 46) {
		return xaoSplitModSegsLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(alSub(s, start, i), acc))
	} else {
		return xaoSplitModSegsLoop(s, alWrap((i + 1)), n, start, acc)
	}
}

// Map a validated dotted module name like "sub.evil" to its relative file path "sub/evil.aln".
func xaoModNameToRelpath(name string) string {
	return alCat(xaoJoin(xaoSplitModSegsLoop(name, 0, alLen(name), 0, nil), "/"), ".aln")
}

// Return true if every element of an :only symbol list is a symbol without a '/' separator.
func xaoAllSymsNoSlashP(xs []any) bool {
	if (xs == nil) {
		return true
	} else if (symbolp(alHead(xs)) && (!alTruthy(xaoStrHasSlash(alStr(alHead(xs)))))) {
		return xaoAllSymsNoSlashP(alTail(xs))
	} else {
		return nil
	}
}

// Strictly parse Alien (import mod [:as alias] [:only (...)]) options, returning #(ok-p alias has-only only-list).
func xaoParseImportOptsStrict(opts []any, alias any, hasOnly bool, onlyList []any) []any {
	if (opts == nil) {
		return []any{true, alias, hasOnly, onlyList}
	} else {
		k := alHead(opts)
		if (!symbolp(k)) {
			return []any{nil, nil, nil, nil}
		} else {
			ks := stringDowncase(alStr(k))
			if alEqual(ks, ":as") {
				if ((!(alias == nil)) || (!pairp(alTail(opts))) || (!symbolp(alHead(alTail(opts))))) {
					return []any{nil, nil, nil, nil}
				} else {
					al := stringDowncase(alStr(alHead(alTail(opts))))
					if alTruthy(xaoValidModSegP(al)) {
						return xaoParseImportOptsStrict(alTail(alTail(opts)), al, hasOnly, onlyList)
					} else {
						return []any{nil, nil, nil, nil}
					}
				}
			} else if alEqual(ks, ":only") {
				if (alTruthy(hasOnly) ||
					(!pairp(alTail(opts))) ||
					(!alTruthy(xaoProperListP(alHead(alTail(opts))))) ||
					(!alTruthy(xaoAllSymsNoSlashP(alHead(alTail(opts)))))) {
					return []any{nil, nil, nil, nil}
				} else {
					return xaoParseImportOptsStrict(alTail(alTail(opts)), alias, true, alHead(alTail(opts)))
				}
			} else {
				return []any{nil, nil, nil, nil}
			}
		}
	}
}

// Extend the lexical shadow map with any unqualified names brought into scope by an (import ...) form.
func xaoApplyImportShadow(impForm any, modExps XaoModExports, shadow XaoShadowSet) XaoShadowSet {
	if (!(pairp(impForm) &&
		alEq(alHead(impForm), alSym("import")) &&
		pairp(alTail(impForm)) &&
		symbolp(alHead(alTail(impForm))))) {
		return shadow
	} else {
		mname := stringDowncase(alStr(alHead(alTail(impForm))))
		opts := func() any { if alTruthy(xaoProperListP(alTail(alTail(impForm)))) { return xaoParseImportOptsStrict(alTail(alTail(impForm)), nil, nil, nil) }; return []any{nil, nil, nil, nil} }()
		optsOk := alAt(opts, 0)
		alias := alAt(opts, 1)
		hasOnly := alAt(opts, 2)
		onlyList := alAt(opts, 3)
		if (optsOk == nil) {
			return shadow
		} else if (!(alias == nil)) {
			return shadow
		} else if alTruthy(hasOnly) {
			return xaoAppendOnlySyms(onlyList, alGet(modExps, mname), shadow)
		} else {
			emap := alGet(modExps, mname)
			if (emap == nil) {
				return shadow
			} else {
				return xaoShadowMergePreserveVal(shadow, emap)
			}
		}
	}
}

// Apply all (import ...) forms inside a module body to build its effective shadow map.
func xaoApplyImportsInBody(body []any, modExps XaoModExports, shadow XaoShadowSet) XaoShadowSet {
	if (body == nil) {
		return shadow
	} else {
		f := alHead(body)
		if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			return xaoApplyImportsInBody(alTail(body), modExps, xaoApplyImportShadow(f, modExps, shadow))
		} else {
			return xaoApplyImportsInBody(alTail(body), modExps, shadow)
		}
	}
}

// True when some used step names a law that is not a built-in (user-supplied, unchecked).
// Verified counts carry custom-law defuns as 1000000 each; decoded in xao-optimize-program-cert-ex.
func xaoAnyCustomNameP(names XaoStrList, bmap XaoSymSet) bool {
	if (names == nil) {
		return nil
	} else if (!(alHas(bmap, alSym(alHead(names))))) {
		return true
	} else {
		return xaoAnyCustomNameP(alTail(names), bmap)
	}
}

// Return true if any proof certificate in a function's body used a non-built-in custom law.
func xaoCertsUseCustomP(certs []any, bmap XaoSymSet) bool {
	lnames, _ := xaoPcertListCollectRules(certs, nil, nil)
	return xaoAnyCustomNameP(lnames, bmap)
}

// Filter a shadow map to ONLY symbols that Lean cert validation/proof emission can ever consult
// (the 34 ops in xao-cert-op-info plus list/let/let*/t/__xa_nil_sym and any builtin/law ops).
// Avoids copying O(N_defuns) top-shadow entries inside every cert record across pmap-vec workers!
func xaoCertShadowKeys() []any {
	return []any{
		alSym("+"),
		alSym("-"),
		alSym("*"),
		alSym("fx+"),
		alSym("fx-"),
		alSym("fx*"),
		alSym("fxand"),
		alSym("fxor"),
		alSym("fxxor"),
		alSym("fxshl"),
		alSym("fxshr"),
		alSym("fx<"),
		alSym("fx>"),
		alSym("fx<="),
		alSym("fx>="),
		alSym("fx="),
		alSym("<"),
		alSym(">"),
		alSym("<="),
		alSym(">="),
		alSym("="),
		alSym("equal"),
		alSym("not"),
		alSym("null"),
		alSym("pairp"),
		alSym("numberp"),
		alSym("car"),
		alSym("cdr"),
		alSym("reverse"),
		alSym("cons"),
		alSym("append"),
		alSym("and"),
		alSym("or"),
		alSym("if"),
		alSym("list"),
		alSym("let"),
		alSym("let*"),
		true,
		alSym("__xa_nil_sym"),
		alSym("/"),
		alSym("mod"),
		alSym("eq"),
		alSym("stringp"),
		alSym("symbolp"),
		alSym("vecp"),
		alSym("mapp"),
		alSym("pidp"),
		alSym("f64p"),
		alSym("f32-vecp"),
		alSym("f64-vecp"),
		alSym("i32-vecp"),
		alSym("u8-vecp"),
		alSym("len"),
		alSym("length"),
		alSym("string-length"),
		alSym("vec-len"),
		alSym("map-len"),
		alSym("char-code"),
		alSym("vec"),
		alSym("quote"),
		alSym("lambda"),
		alSym("progn"),
	}
}

// Retain only keys from `ks` that appear in shadow map `sh` when building a minimal certificate shadow map,
// carrying each key's kind (`t` value binding vs `'type`) across unchanged.
func xaoNarrowCertShadowLoop(ks []any, sh XaoShadowSet, acc XaoUniqShadowSet) XaoUniqShadowSet {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		if alHas(sh, k) {
			return xaoNarrowCertShadowLoop(alTail(ks), sh, alPut(acc, k, alMapGetOr(sh, k, true)))
		} else {
			return xaoNarrowCertShadowLoop(alTail(ks), sh, acc)
		}
	}
}

// Project a scope's shadow map onto the fixed set of certificate-relevant operator names so Lean proof certificates stay compact.
func xaoNarrowCertShadow(sh any) XaoShadowSet {
	if ((sh == nil) || (alLen(sh) == 0)) {
		return map[any]any{}
	} else {
		return xaoNarrowCertShadowLoop(xaoCertShadowKeys(), sh, map[any]any{})
	}
}

// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
// local
func xaoUserStructBaseWithP(base any, _tpset any) bool {
	if ((base == nil) || alTruthy(xaoFlFormP(base))) {
		return nil
	} else if alTruthy(xaoSymBangP(base)) {
		return nil
	} else if symbolp(base) {
		return (!alTruthy(xaoBuiltinTypeNameP(stringDowncase(alStr(base)))))
	} else if (pairp(base) && symbolp(alHead(base))) {
		hs := stringDowncase(alStr(alHead(base)))
		return (alEqual(hs, "struct") || (!alTruthy(xaoBuiltinTypeCtorP(hs))))
	} else {
		return nil
	}
}

// Check whether an already-split return base type names a user-defined struct, ADT, or type parameter.
func xaoUserStructBaseP(base any) bool {
	return xaoUserStructBaseWithP(base, nil)
}

// Pure per-defun optimizer with `(type ...)` alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
func xaoOptOneDefunFormA(f any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, requireLeanCert any, bmap any, aliases any) (any, any, any, any, any) {
	kw := nth(0, f)
	fhdr := nth(1, f)
	fname := xaoFnHdrName(fhdr)
	tpset := xaoTparamsSet(xaoFnHdrTparams(fhdr), map[any]any{})
	epset := xaoEparamsSet(xaoFnHdrEparams(fhdr), map[any]any{})
	tctx := xaoMakeTctxFullCtors(epset, xaoEnvAl(aliases), tpset, xaoEnvCtors(aliases))
	params := nth(2, f)
	rest := alTail(alTail(alTail(f)))
	pok, _, _ := xaoParseParamsWith(params, true, true, tpset, tctx)
	if (pok == nil) {
		return f, 1, 0, 0, nil
	} else {
		prefix, body := xaoSplitDefPartsWith(rest, epset)
		rawret := xaoPrefixRetType(prefix)
		rbase := func() any { if (rawret == nil) { return nil }; return alHead(xaoSplitRetRefinementWithCtx(rawret, tpset, tctx, topShadow)) }()
		rok := alAnd(
			alOr(
				(rawret == nil),
				func() any {
					return alAnd(
						(!(alTruthy(xaoInlineRefineTypeP(rawret, tpset, tctx)))),
						func() any {
							return xaoTypeExprPWithEff(rbase, tpset, tctx, true)
						},
					)
				},
			),
			func() any {
				return (!(alTruthy(xaoDefLengthClashP(params, rawret, tpset, xaoEnvAl(aliases)))))
			},
		)
		if (rok == nil) {
			return f, 1, 0, 0, nil
		} else {
			allowBig := xaoUserStructBaseWithP(rbase, tpset)
			psh, piv0 := xaoSplitParamInfoAl(
	params,
	topShadow,
	xaoEnvTaints(aliases),
	allowBig,
	xaoAliasesWithoutTpset(xaoEnvAl(aliases), tpset),
)
			setqVars := xaoCollectSetqVarsList(body, nil)
			hasSetq := (!(setqVars == nil))
			piv := func() any { if alTruthy(hasSetq) { return xaoIntvarsDelMutSyms(setqVars, piv0) }; return piv0 }()
			lg := func() any { if ((!alTruthy(hasSetq)) && alTruthy(xaoT15LitgetOnP(requireLeanCert, bmap))) { return xaoT15LitgetBody(body, psh, piv, impureFns) }; return alCons(body, 0) }()
			lgChg := alAnd(
				(alTail(lg) > 0),
				func() any {
					return xaoLitgetVerifyList(body, alHead(lg), psh, piv, impureFns)
				},
			)
			body1 := func() any { if alTruthy(lgChg) { return alHead(lg) }; return body }()
			obody00, ok, chg00, bodyCerts0 := func() any {
	rootK := xaoDefRootClass(fhdr, prefix, body1)
	if (rootK == nil) {
		return xaoOptExprList(
			body1,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			psh,
			piv,
			hasSetq,
			tctx,
			nil,
			nil,
			true,
			nil,
		)
	} else {
		return xaoOptRootBody(
			alHead(body1),
			laws,
			maxIters,
			nodeCap,
			impureFns,
			psh,
			piv,
			hasSetq,
			tctx,
			rootK,
		)
	}
}()
			chg0 := alOr(chg00, func() any { return lgChg })
			obody0 := func() any { if alTruthy(chg00) { return obody00 }; return body1 }()
			obody := func() any { if alTruthy(chg0) { return xaoDefBodyKeepHeader(prefix, body, obody0) }; return obody0 }()
			chg := alAnd(chg0, func() any { return (alEq(obody, obody0) || (!(alEqual(obody, body)))) })
			bodyCerts := func() any {
				if alEq(obody, obody0) {
					return bodyCerts0
				} else if alEq(obody, body) {
					return nil
				} else {
					return alCons(nil, alTail(bodyCerts0))
				}
			}()
			certPsh := func() any { if (alTruthy(requireLeanCert) && alTruthy(chg)) { return xaoNarrowCertShadow(psh) }; return nil }()
			lawMap := func() any { if (alTruthy(requireLeanCert) && alTruthy(chg)) { return alAt(xaoEnsureLawIndex(laws), 4) }; return nil }()
			revertP := alAnd(
				requireLeanCert,
				func() any {
					return alAnd(
						chg,
						func() any {
							return (!alTruthy(xaoDefunCertifiablePCtx(
								params,
								allowBig,
								body,
								obody,
								bodyCerts,
								chg,
								ok,
								certPsh,
								piv,
								lawMap,
								bmap,
								tctx,
							)))
						},
					)
				},
			)
			useObody := func() any { if alTruthy(revertP) { return body }; return obody }()
			useCerts := func() any { if alTruthy(revertP) { return nil }; return bodyCerts }()
			useChg := func() any { if alTruthy(revertP) { return nil }; return chg }()
			useOk := func() any { if alTruthy(revertP) { return true }; return ok }()
			nf := func() any { if (alTruthy(revertP) || (chg == nil)) { return f }; return alCons(kw, alCons(fhdr, alCons(params, xaoAppendFast(prefix, useObody)))) }()
			nrcnt := func() any { if alTruthy(useChg) { return 1 }; return 0 }()
			customP := alAnd(
				useChg,
				func() any {
					return alAnd(useOk, func() any { return xaoCertsUseCustomP(bodyCerts, bmap) })
				},
			)
			nvcnt := func() any {
				if (!(alTruthy(useChg) && alTruthy(useOk))) {
					return 0
				} else if alTruthy(customP) {
					return 1000000
				} else {
					return 1
				}
			}()
			crecs := func() any { if (alTruthy(requireLeanCert) && alTruthy(useChg) && alTruthy(useOk)) { return []any{[]any{fname, params, allowBig, body, useObody, useCerts, useChg, useOk, certPsh, piv, tctx}} }; return nil }()
			return nf, 1, nrcnt, nvcnt, crecs
		}
	}
}

// Pure per-defun optimizer without pre-collected aliases.
func xaoOptOneDefunForm(f any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, requireLeanCert any, bmap any) any {
	return xaoOptOneDefunFormA(
		f,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		topShadow,
		requireLeanCert,
		bmap,
		nil,
	)
}

// Optimize the `def` members of an `(impl (Trait Type) ...)` block with the per-defun optimizer, keeping every
// non-def member verbatim, and accumulate defun/rewrite/verified counts and Lean certificate records in source order.
func xaoOptImplMembersLoop(ms any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, requireLeanCert any, bmap any, aliases any, acc any, crecs any, dcnt any, rcnt any, vcnt any) (any, any, any) {
	if (ms == nil) {
		return reverse(acc), []any{dcnt, rcnt, vcnt}, reverse(crecs)
	} else {
		m := alHead(ms)
		if alTruthy(xaoOptDefunFormP(m)) {
			nm, dd, dr, dv, mcrecs := xaoOptOneDefunFormA(
	m,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	topShadow,
	requireLeanCert,
	bmap,
	aliases,
)
			return xaoOptImplMembersLoop(
				alTail(ms),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				topShadow,
				requireLeanCert,
				bmap,
				aliases,
				alCons(nm, acc),
				func() any { if (mcrecs == nil) { return crecs }; return xaoRevAppend(mcrecs, crecs) }(),
				alWrap((dcnt + dd)),
				alWrap((rcnt + dr)),
				alWrap((vcnt + dv)),
			)
		} else {
			return xaoOptImplMembersLoop(
				alTail(ms),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				topShadow,
				requireLeanCert,
				bmap,
				aliases,
				alCons(m, acc),
				crecs,
				dcnt,
				rcnt,
				vcnt,
			)
		}
	}
}

// Pure per-form optimizer with alias map `aliases`, returning (values opt-form dcnt rcnt vcnt crecs-list).
func xaoOptOneTopFormA(f any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, modExps any, requireLeanCert any, bmap any, allowPar any, aliases any) any {
	if alTruthy(xaoOptModuleFormP(f)) {
		mar := xaoCollectAndValidateAliasesWith(alTail(alTail(f)), xaoEnvAl(aliases), xaoEnvMt(aliases))
		if (alAt(mar, 0) == nil) {
			return alValues(f, xaoCountDefuns(alTail(alTail(f)), 0), 0, 0, nil)
		} else {
			modShadow := xaoShadowMerge(topShadow, xaoCollectTopShadow(alTail(alTail(f)), map[any]any{}))
			mobody, mcnts, mcrecs := xaoOptProgramLoopExA(
	alTail(alTail(f)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	modShadow,
	modExps,
	requireLeanCert,
	bmap,
	allowPar,
	xaoPackTdecls(
		alAt(mar, 1),
		alAt(mar, 2),
		xaoCollectModuleTaintsAl(
			alTail(alTail(f)),
			stringDowncase(alStr(alHead(alTail(f)))),
			xaoEnvTaints(aliases),
			alAt(mar, 1),
		),
	),
)
			return alValues(alCons(alSym("module"), alCons(alHead(alTail(f)), mobody)), alAt(mcnts, 0), alAt(mcnts, 1), alAt(mcnts, 2), mcrecs)
		}
	} else if alTruthy(xaoT18bPreserveImplP(f, topShadow)) {
		return alValues(f, xaoCountDefuns(xaoImplMemberForms(f), 0), 0, 0, nil)
	} else if alTruthy(xaoOptImplFormP(f)) {
		implShadow := xaoShadowMerge(topShadow, xaoCollectTopShadow(alTail(alTail(f)), map[any]any{}))
		ibody, icnts, icrecs := xaoOptImplMembersLoop(
	alTail(alTail(f)),
	laws,
	maxIters,
	nodeCap,
	impureFns,
	implShadow,
	requireLeanCert,
	bmap,
	aliases,
	nil,
	nil,
	0,
	0,
	0,
)
		return alValues(alCons(alSym("impl"), alCons(alHead(alTail(f)), ibody)), alAt(icnts, 0), alAt(icnts, 1), alAt(icnts, 2), icrecs)
	} else if alTruthy(xaoOptParamImplFormP(f)) {
		pms := alTail(alTail(alTail(f)))
		pimplShadow := xaoShadowMerge(topShadow, xaoCollectTopShadow(pms, map[any]any{}))
		pbody, pcnts, pcrecs := xaoOptImplMembersLoop(
	pms,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	pimplShadow,
	requireLeanCert,
	bmap,
	aliases,
	nil,
	nil,
	0,
	0,
	0,
)
		return alValues(alCons(alSym("impl"), alCons(alHead(alTail(f)), alCons(nth(2, f), pbody))), alAt(pcnts, 0), alAt(pcnts, 1), alAt(pcnts, 2), pcrecs)
	} else if alTruthy(xaoOptDefunFormP(f)) {
		return xaoOptOneDefunFormA(
			f,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			topShadow,
			requireLeanCert,
			bmap,
			aliases,
		)
	} else {
		return alValues(f, 0, 0, 0, nil)
	}
}

// Pure per-form optimizer returning (values opt-form dcnt rcnt vcnt crecs-list)
func xaoOptOneTopForm(f any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, modExps any, requireLeanCert any, bmap any, allowPar any) any {
	return xaoOptOneTopFormA(
		f,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		topShadow,
		modExps,
		requireLeanCert,
		bmap,
		allowPar,
		nil,
	)
}

// Packed single-form task wrapper returning (vec opt-form dcnt rcnt vcnt crecs-list)
func xaoOptOneFormTask(f any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, requireLeanCert any, bmap any) any {
	nf, dd, dr, dv, fcrecs := xaoOptOneTopFormA(
	f,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	topShadow,
	map[any]any{},
	requireLeanCert,
	bmap,
	nil,
	nil,
)
	return []any{nf, dd, dr, dv, fcrecs}
}

// Sequential program loop with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
func xaoOptProgramSeqLoopMA(forms any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, modExps any, requireLeanCert any, bmap any, allowPar any, aliases any, acc any, crecs any, dcnt any, rcnt any, vcnt any) (any, any, any) {
	if (forms == nil) {
		return reverse(acc), []any{dcnt, rcnt, vcnt}, reverse(crecs)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			nshadow := xaoApplyImportShadow(f, modExps, topShadow)
			return xaoOptProgramSeqLoopMA(
				alTail(forms),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				nshadow,
				modExps,
				requireLeanCert,
				bmap,
				allowPar,
				aliases,
				alCons(f, acc),
				crecs,
				dcnt,
				rcnt,
				vcnt,
			)
		} else {
			nf, dd, dr, dv, fcrecs := xaoOptOneTopFormA(
	f,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	topShadow,
	modExps,
	requireLeanCert,
	bmap,
	allowPar,
	aliases,
)
			return xaoOptProgramSeqLoopMA(
				alTail(forms),
				laws,
				maxIters,
				nodeCap,
				impureFns,
				topShadow,
				modExps,
				requireLeanCert,
				bmap,
				allowPar,
				aliases,
				alCons(nf, acc),
				func() any { if (fcrecs == nil) { return crecs }; return xaoRevAppend(fcrecs, crecs) }(),
				alWrap((dcnt + dd)),
				alWrap((rcnt + dr)),
				alWrap((vcnt + dv)),
			)
		}
	}
}

// Sequential program loop returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs)
func xaoOptProgramSeqLoopM(forms any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, modExps any, requireLeanCert any, bmap any, allowPar any, acc any, crecs any, dcnt any, rcnt any, vcnt any) any {
	return xaoOptProgramSeqLoopMA(
		forms,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		topShadow,
		modExps,
		requireLeanCert,
		bmap,
		allowPar,
		nil,
		acc,
		crecs,
		dcnt,
		rcnt,
		vcnt,
	)
}

// Sequential whole-program optimization driver collecting in-file module exports and type declarations first.
func xaoOptProgramSeqLoop(forms any, laws any, maxIters any, nodeCap any, impureFns any, topShadow any, requireLeanCert any, bmap any, allowPar any, acc any, crecs any, dcnt any, rcnt any, vcnt any) (any, any, any) {
	ar := xaoCollectAndValidateAliasesWith(forms, map[any]any{}, map[any]any{})
	if (alAt(ar, 0) == nil) {
		return forms, []any{xaoCountDefuns(forms, 0), 0, 0}, nil
	} else {
		return xaoOptProgramSeqLoopMA(
			forms,
			xaoEnsureLawIndex(laws),
			maxIters,
			nodeCap,
			impureFns,
			topShadow,
			xaoCollectModExports(forms, map[any]any{}),
			requireLeanCert,
			bmap,
			allowPar,
			xaoPackTdecls(
				alAt(ar, 1),
				alAt(ar, 2),
				xaoCollectTaintDeclsAl(forms, map[any]any{}, alAt(ar, 1)),
			),
			acc,
			crecs,
			dcnt,
			rcnt,
			vcnt,
		)
	}
}

// Pre-tag each top-level form with its effective shadow map across sequential (import ...) forms
func xaoPairFormsWithShadow(forms any, shadow any, modExps any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("import"))) {
			nshadow := xaoApplyImportShadow(f, modExps, shadow)
			return xaoPairFormsWithShadow(alTail(forms), nshadow, modExps, alCons(alCons(shadow, f), acc))
		} else {
			return xaoPairFormsWithShadow(alTail(forms), shadow, modExps, alCons(alCons(shadow, f), acc))
		}
	}
}

// Optimize a chunk of shadow-tagged top-level forms sequentially under `aliases` and accumulate counts and proof records.
func xaoOptPformsSeqLoopA(pforms any, laws any, maxIters any, nodeCap any, impureFns any, modExps any, requireLeanCert any, bmap any, aliases any, acc any, crecs any, dcnt any, rcnt any, vcnt any) (any, any, any) {
	if (pforms == nil) {
		return reverse(acc), []any{dcnt, rcnt, vcnt}, reverse(crecs)
	} else {
		pf := alHead(pforms)
		fshadow := alHead(pf)
		f := alTail(pf)
		nf, dd, dr, dv, fcrecs := xaoOptOneTopFormA(
	f,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	fshadow,
	modExps,
	requireLeanCert,
	bmap,
	nil,
	aliases,
)
		return xaoOptPformsSeqLoopA(
			alTail(pforms),
			laws,
			maxIters,
			nodeCap,
			impureFns,
			modExps,
			requireLeanCert,
			bmap,
			aliases,
			alCons(nf, acc),
			func() any { if (fcrecs == nil) { return crecs }; return xaoRevAppend(fcrecs, crecs) }(),
			alWrap((dcnt + dd)),
			alWrap((rcnt + dr)),
			alWrap((vcnt + dv)),
		)
	}
}

// Worker entrypoint optimizing one AST-weighted chunk of top-level forms under `aliases` for pmap-vec parallel execution.
func xaoOptProgramChunkA(pforms any, laws any, maxIters any, nodeCap any, impureFns any, modExps any, requireLeanCert any, bmap any, aliases any) any {
	oforms, cnts, crecs := xaoOptPformsSeqLoopA(
	pforms,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	modExps,
	requireLeanCert,
	bmap,
	aliases,
	nil,
	nil,
	0,
	0,
	0,
)
	return []any{oforms, cnts, crecs}
}

// Worker entrypoint optimizing one AST-weighted chunk of top-level forms without pre-collected aliases.
func xaoOptProgramChunk(pforms any, laws any, maxIters any, nodeCap any, impureFns any, modExps any, requireLeanCert any, bmap any) any {
	return xaoOptProgramChunkA(
		pforms,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		modExps,
		requireLeanCert,
		bmap,
		nil,
	)
}

// AST-weighted 4-chunk deterministic splitter for balanced 4-core pmap-vec dispatch
// Estimate optimization work weight for a top-level form using its AST size (defuns, modules and impls weighted, others 1).
func xaoFormOptWeight(f any) int64 {
	if (pairp(f) &&
		(alTruthy(xaoDefunHeadP(alHead(f))) ||
			alEq(alHead(f), alSym("module")) ||
			alEq(alHead(f), alSym("impl")))) {
		return alWrap((xaoAstSize(f) + 1))
	} else {
		return 1
	}
}

// Annotate each item with its integer optimization weight using a checked weight function and sum the total weight.
func xaoWeighItemsLoop[A any](items []A, weightFn func(A) int64, tot int64, acc []struct{ Head int64; Tail A }) (int64, []struct{ Head int64; Tail A }) {
	if (items == nil) {
		return tot, reverse(acc)
	} else {
		it := alHead(items)
		w := weightFn(it)
		return xaoWeighItemsLoop(alTail(items), weightFn, alWrap((tot + w)), alCons(alCons(w, it), acc))
	}
}

// Strip weight prefixes from a list of weighted items.
func xaoUnwrapWformsLoop[A any, B any](wforms []struct{ Head A; Tail B }, acc []B) []B {
	if (wforms == nil) {
		return reverse(acc)
	} else {
		return xaoUnwrapWformsLoop(alTail(wforms), alCons(alTail(alHead(wforms)), acc))
	}
}

// Greedily slice a prefix of weighted items closest to a target weight budget.
func xaoTakeWeightChunk[A any](wforms []struct{ Head int64; Tail A }, target int64, curW int64, acc []A) ([]A, []struct{ Head int64; Tail A }, int64) {
	if (wforms == nil) {
		return reverse(acc), nil, curW
	} else {
		item := alHead(wforms)
		w := alHead(item)
		f := alTail(item)
		nw := alWrap((curW + w))
		if ((!(acc == nil)) && (nw > target) && (alWrap((nw - target)) > alWrap((target - curW)))) {
			return reverse(acc), wforms, curW
		} else {
			return xaoTakeWeightChunk(alTail(wforms), target, nw, alCons(f, acc))
		}
	}
}

// Partition items into 4 weight-balanced deterministic chunks using a checked weight function.
func xaoSplit4ChunksBy[A any](items []A, weightFn func(A) int64) [][]A {
	tot, wforms0 := xaoWeighItemsLoop(items, weightFn, 0, nil)
	t0 := alDiv(tot, 4)
	ch0, rem1, w0 := xaoTakeWeightChunk(wforms0, t0, 0, nil)
	remw1 := alWrap((tot - w0))
	t1 := alDiv(remw1, 3)
	ch1, rem2, w1 := xaoTakeWeightChunk(rem1, t1, 0, nil)
	remw2 := alWrap((remw1 - w1))
	t2 := alDiv(remw2, 2)
	ch2, rem3, _ := xaoTakeWeightChunk(rem2, t2, 0, nil)
	ch3 := xaoUnwrapWformsLoop(rem3, nil)
	return []any{ch0, ch1, ch2, ch3}
}

// Partition shadow-tagged top-level forms into 4 AST-balanced deterministic chunks for 4-core pmap-vec optimization.
func xaoSplit4Chunks(pforms []struct{ Head XaoShadowSet; Tail any }) []any {
	result := xaoSplit4ChunksBy(
	pforms,
	func(pf any) any {
		return xaoFormOptWeight(alTail(pf))
	},
)
	alAssert(alTruthy([]any{pair(xaoShadowSet, any)}), "ensures")
	return result
}

// Run a checked worker function across a vector of work chunks in parallel via pmap-vec.
func xaoPmapChunks[A any, B any](worker func(A) B, chunks []A) []B {
	return pmapVec(worker, chunks)
}

// Reassemble optimized forms, rewrite/verification counts, and Lean cert records from 4 parallel chunks in exact order.
func xaoMergeChunkResults(res [][]any) ([]any, []any, [][]any) {
	r0 := alAt(res, 0)
	r1 := alAt(res, 1)
	r2 := alAt(res, 2)
	r3 := alAt(res, 3)
	c0 := alAt(r0, 1)
	c1 := alAt(r1, 1)
	c2 := alAt(r2, 1)
	c3 := alAt(r3, 1)
	dcnt := alWrap((alWrap((alAt(c0, 0) + alAt(c1, 0))) + alWrap((alAt(c2, 0) + alAt(c3, 0)))))
	rcnt := alWrap((alWrap((alAt(c0, 1) + alAt(c1, 1))) + alWrap((alAt(c2, 1) + alAt(c3, 1)))))
	vcnt := alWrap((alWrap((alAt(c0, 2) + alAt(c1, 2))) + alWrap((alAt(c2, 2) + alAt(c3, 2)))))
	oforms := xaoAppendFast(alAt(r0, 0), xaoAppendFast(alAt(r1, 0), xaoAppendFast(alAt(r2, 0), alAt(r3, 0))))
	crecs := xaoAppendFast(alAt(r0, 2), xaoAppendFast(alAt(r1, 2), xaoAppendFast(alAt(r2, 2), alAt(r3, 2))))
	return oforms, []any{dcnt, rcnt, vcnt}, crecs
}

// Detect whether a program contains any top-level `import` form so parallel chunking knows whether per-form import shadowing must be precomputed.
func xaoHasTopImportP(forms []any) bool {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) && alEq(alHead(alHead(forms)), alSym("import"))) {
		return true
	} else {
		return xaoHasTopImportP(alTail(forms))
	}
}

// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map and `aliases`.
func xaoOptFormsChunkUniformA(forms []any, laws any, maxIters int64, nodeCap int64, impureFns any, topShadow XaoShadowSet, modExps XaoModExports, requireLeanCert bool, bmap XaoSymSet, aliases any) []any {
	oforms, cnts, crecs := xaoOptProgramSeqLoopMA(
	forms,
	laws,
	maxIters,
	nodeCap,
	impureFns,
	topShadow,
	modExps,
	requireLeanCert,
	bmap,
	nil,
	aliases,
	nil,
	nil,
	0,
	0,
	0,
)
	return []any{oforms, cnts, crecs}
}

// Optimize one chunk of top-level forms sharing a uniform `top-shadow` map without pre-collected aliases.
func xaoOptFormsChunkUniform(forms []any, laws any, maxIters int64, nodeCap int64, impureFns any, topShadow XaoShadowSet, modExps XaoModExports, requireLeanCert bool, bmap XaoSymSet) []any {
	return xaoOptFormsChunkUniformA(
		forms,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		topShadow,
		modExps,
		requireLeanCert,
		bmap,
		nil,
	)
}

// Partition plain top-level forms into 4 weight-balanced chunks for parallel optimization via `pmap-vec`.
func xaoSplit4ChunksPlain(forms []any) [][]any {
	return xaoSplit4ChunksBy(forms, xaoFormOptWeight)
}

// Whole-program optimizer with alias map `aliases`, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
func xaoOptProgramLoopExA(forms []any, laws any, maxIters int64, nodeCap int64, impureFns any, topShadow XaoShadowSet, modExps XaoModExports, requireLeanCert bool, bmap XaoSymSet, allowPar bool, aliases any) any {
	if ((allowPar == nil) || (xaoProperListLen(forms) < 8)) {
		return xaoOptProgramSeqLoopMA(
			forms,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			topShadow,
			modExps,
			requireLeanCert,
			bmap,
			allowPar,
			aliases,
			nil,
			nil,
			0,
			0,
			0,
		)
	} else if alTruthy(xaoHasTopImportP(forms)) {
		__th_1 := nil
		__th_2 := xaoPairFormsWithShadow(forms, topShadow, modExps, __th_1)
		__th_3 := xaoSplit4Chunks(__th_2)
		__th_4 := xaoPmapChunks(
			func(ch any) any {
				return xaoOptProgramChunkA(
					ch,
					laws,
					maxIters,
					nodeCap,
					impureFns,
					modExps,
					requireLeanCert,
					bmap,
					aliases,
				)
			},
			__th_3,
		)
		return xaoMergeChunkResults(__th_4)
	} else {
		__th_1 := forms
		__th_2 := xaoSplit4ChunksPlain(__th_1)
		__th_3 := xaoPmapChunks(
			func(ch any) any {
				return xaoOptFormsChunkUniformA(
					ch,
					laws,
					maxIters,
					nodeCap,
					impureFns,
					topShadow,
					modExps,
					requireLeanCert,
					bmap,
					aliases,
				)
			},
			__th_2,
		)
		return xaoMergeChunkResults(__th_3)
	}
}

// Whole-program optimizer without pre-collected aliases, returning (values opt-forms (vec dcnt rcnt vcnt) cert-recs).
func xaoOptProgramLoopEx(forms []any, laws any, maxIters int64, nodeCap int64, impureFns any, topShadow XaoShadowSet, modExps XaoModExports, requireLeanCert bool, bmap XaoSymSet, allowPar bool) any {
	return xaoOptProgramLoopExA(
		forms,
		laws,
		maxIters,
		nodeCap,
		impureFns,
		topShadow,
		modExps,
		requireLeanCert,
		bmap,
		allowPar,
		nil,
	)
}

// Top-level program optimization loop with module-export and type-declaration resolution and parallel dispatch enabled.
func xaoOptProgramLoop(forms []any, laws any, maxIters int64, nodeCap int64, impureFns any, topShadow XaoShadowSet, requireLeanCert bool, bmap XaoSymSet) (any, any, any) {
	ar := xaoCollectAndValidateAliasesWith(forms, map[any]any{}, map[any]any{})
	if (alAt(ar, 0) == nil) {
		return forms, []any{xaoCountDefuns(forms, 0), 0, 0}, nil
	} else {
		return xaoOptProgramLoopExA(
			forms,
			laws,
			maxIters,
			nodeCap,
			impureFns,
			topShadow,
			xaoCollectModExports(forms, map[any]any{}),
			requireLeanCert,
			bmap,
			true,
			xaoPackTdecls(
				alAt(ar, 1),
				alAt(ar, 2),
				xaoCollectTaintDeclsAl(forms, map[any]any{}, alAt(ar, 1)),
			),
		)
	}
}

// Optimize a whole program under an initial `top-shadow`, `mod-exps`, and pre-resolved external `mod-tdecls` table.
// Wave-T15: `litget` enables the literal-get law (callers pass nil under `--equiv-orig`; it never runs under
// `require-lean-cert` either way).
// local
func xaoOptimizeProgramCertWithShadowExT(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, topShadow XaoShadowSet, modExps XaoModExports, modTdecls any) any {
	return xaoOptimizeProgramCertWithShadowExTl(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		topShadow,
		modExps,
		modTdecls,
		(!alTruthy(requireLeanCert)),
	)
}

// Optimize a whole program under an initial `top-shadow`, `mod-exps`, external `mod-tdecls` and the literal-get switch.
func xaoOptimizeProgramCertWithShadowExTl(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, topShadow XaoShadowSet, modExps XaoModExports, modTdecls any, litget bool) (any, any, any) {
	origNodes := xaoProgAstSize(forms)
	ar := xaoCollectAndValidateAliasesWith(
		forms,
		map[any]any{},
		func() any { if (modTdecls == nil) { return map[any]any{} }; return modTdecls }(),
	)
	if (alAt(ar, 0) == nil) {
		return forms, []any{xaoCountDefuns(forms, 0), 0, 0, origNodes, origNodes, 0}, nil
	} else {
		aliases := xaoPackTdecls(
			alAt(ar, 1),
			alAt(ar, 2),
			xaoCollectTaintDeclsAl(forms, map[any]any{}, alAt(ar, 1)),
		)
		impureFns := xaoFindImpureDefunsWith(forms, aliases)
		lawIdx := xaoEnsureLawIndex(laws)
		bmap0 := xaoBuiltinLawNamesMap()
		bmap := func() any { if (alTruthy(litget) && (!alTruthy(requireLeanCert))) { return alPut(bmap0, xaoT15LitgetFlag(), true) }; return bmap0 }()
		oforms, cnts, crecs := xaoOptProgramLoopExA(
	forms,
	lawIdx,
	maxIters,
	nodeCap,
	impureFns,
	topShadow,
	modExps,
	requireLeanCert,
	bmap,
	true,
	aliases,
)
		rcnt := alAt(cnts, 1)
		optNodes := func() any { if (rcnt == 0) { return origNodes }; return xaoProgAstSize(oforms) }()
		return oforms, []any{
			alAt(cnts, 0),
			rcnt,
			alMod(alAt(cnts, 2), 1000000),
			origNodes,
			optNodes,
			alDiv(alAt(cnts, 2), 1000000),
		}, crecs
	}
}

// Optimize a whole program under an initial `top-shadow` map and return rewritten forms, node/rewrite statistics, and Lean certificate records.
func xaoOptimizeProgramCertWithShadowEx(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, topShadow XaoShadowSet, modExps XaoModExports) any {
	return xaoOptimizeProgramCertWithShadowExT(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		topShadow,
		modExps,
		map[any]any{},
	)
}

// Optimize a whole program under a given `top-shadow` map while computing in-file module exports on demand.
func xaoOptimizeProgramCertWithShadow(forms []any, laws any, maxIters int64, nodeCap int64, requireLeanCert bool, topShadow XaoShadowSet) any {
	return xaoOptimizeProgramCertWithShadowEx(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		topShadow,
		xaoCollectModExports(forms, map[any]any{}),
	)
}

// Run whole-program optimization with impurity/shadow analysis, decoding verified vs unverified-custom rewrite counts.
func xaoOptimizeProgramCertEx(forms any, laws any, maxIters any, nodeCap any, requireLeanCert any) any {
	return xaoOptimizeProgramCertWithShadow(
		forms,
		laws,
		maxIters,
		nodeCap,
		requireLeanCert,
		xaoCollectTopShadow(forms, map[any]any{}),
	)
}

// Optimize a program while enforcing Lean 4 certificateability (reverting uncertifiable rewrites).
func xaoOptimizeProgramCert(forms any, laws any, maxIters any, nodeCap any) any {
	return xaoOptimizeProgramCertEx(forms, laws, maxIters, nodeCap, true)
}

// Optimize a program without requiring Lean 4 certificate emission, returning forms and summary counts.
func xaoOptimizeProgram(forms any, laws any, maxIters any, nodeCap any) (any, any, any, any, any, any) {
	oforms, sv, _ := xaoOptimizeProgramCertEx(forms, laws, maxIters, nodeCap, nil)
	return oforms, alAt(sv, 0), alAt(sv, 1), alAt(sv, 2), alAt(sv, 3), alAt(sv, 4)
}

