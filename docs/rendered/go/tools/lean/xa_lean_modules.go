// [Alien pure view (go) | 174 fns, 0 structs | 1 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
func alApply(fn any, args any) any { _ = args; return fn }

// Recursively verifies that every typed-vector op (`i64`/`i32`/`u8`/`f32`) has provable bounds, ranges, or matching lengths.
func xalCheckI64vecExpr(expr any, vt any, fnName any, vmap any) any {
	if vecp(expr) {
		return alCons(true, nil)
	} else if (!pairp(expr)) {
		return alCons(true, nil)
	} else {
		hd := alHead(expr)
		if (!symbolp(hd)) {
			if alTruthy(xalProperListP(expr)) {
				return xalCheckI64vecList(expr, vt, fnName, vmap)
			} else {
				return alCons(true, nil)
			}
		} else if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
			return alCons(true, nil)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
			pairp(alTail(expr)) &&
			alTruthy(xalProperListP(alHead(alTail(expr))))) {
			return xalLetOk(
				(rb(xalCheckI64vecLetBinds(alHead(alTail(expr)), vt, vt, alEq(hd, alSym("let*")), fnName, vmap)))(),
				xalCheckI64vecList(alTail(alTail(expr)), rb, fnName, vmap),
			)
		} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
			pairp(alTail(expr)) &&
			pairp(alTail(alTail(expr)))) {
			return xalLetOk(
				(rv(xalCheckI64vecExpr(nth(2, expr), vt, fnName, vmap)))(),
				func() any {
					vt1 := func() any { if alTruthy(xalProperListP(alHead(alTail(expr)))) { return xalVtClearSyms(vt, xalExtractBindSyms(alHead(alTail(expr)), nil)) }; return vt }()
					return xalCheckI64vecList(alTail(alTail(alTail(expr))), vt1, fnName, vmap)
				}(),
			)
		} else if (alEq(hd, alSym("lambda")) && pairp(alTail(expr))) {
			vt1 := func() any {
				if alTruthy(xalProperListP(alHead(alTail(expr)))) {
					return xalBindLambdaVlenParams(
						alHead(alTail(expr)),
						xalVtClearSyms(vt, xalExtractBindSyms(alHead(alTail(expr)), nil)),
					)
				} else {
					return vt
				}
			}()
			rest := alTail(alTail(expr))
			body := func() any {
				if (pairp(rest) &&
					alTruthy(xalArrowSymP(alHead(rest))) &&
					pairp(alTail(rest)) &&
					pairp(alTail(alTail(rest)))) {
					return alTail(alTail(rest))
				} else {
					return rest
				}
			}()
			return xalCheckI64vecList(body, vt1, fnName, vmap)
		} else if (alEq(hd, alSym("if")) &&
			alTruthy(xalProperListP(expr)) &&
			((xalProperListLen(expr) == 3) || (xalProperListLen(expr) == 4))) {
			condE := nth(1, expr)
			return xalLetOk(
				(rc(xalCheckI64vecExpr(condE, vt, fnName, vmap)))(),
				func() any {
					rt := xalCheckI64vecExpr(nth(2, expr), xalVtAddNzFromPred(condE, vt), fnName, vmap)
					if (alHead(rt) == nil) {
						return rt
					} else if (xalProperListLen(expr) == 4) {
						return xalCheckI64vecExpr(
							nth(3, expr),
							xalVtAddNzFromPred([]any{alSym("not"), condE}, vt),
							fnName,
							vmap,
						)
					} else {
						return alCons(true, nil)
					}
				}(),
			)
		} else if alEq(hd, alSym("cond")) {
			return xalCheckI64vecCond(alTail(expr), vt, fnName, vmap)
		} else if ((alEq(hd, alSym("match")) || alEq(hd, alSym("case"))) && pairp(alTail(expr))) {
			return xalLetOk(
				(rs(xalCheckI64vecExpr(alHead(alTail(expr)), vt, fnName, vmap)))(),
				xalCheckI64vecMatchClauses(alTail(alTail(expr)), vt, alEq(hd, alSym("match")), fnName, vmap),
			)
		} else if alTruthy(xalT21cVecxOpP(hd)) {
			args := alTail(expr)
			ra := func() any { if alTruthy(xalProperListP(args)) { return xalCheckI64vecList(args, vt, fnName, vmap) }; return alCons(true, nil) }()
			if (alHead(ra) == nil) {
				return ra
			} else {
				return xalT21cAuditVecxExpr(hd, args, vt, fnName)
			}
		} else if alTruthy(xalVecSafeOpP(hd)) {
			args := alTail(expr)
			ra := func() any { if alTruthy(xalProperListP(args)) { return xalCheckI64vecList(args, vt, fnName, vmap) }; return alCons(true, nil) }()
			if (alHead(ra) == nil) {
				return ra
			} else if (alTruthy(xalProperListP(args)) && alTruthy(xalVecSafeP(hd, args, vt))) {
				return alCons(true, nil)
			} else {
				return alCons(nil, alCat("Lean verify error: unsafe ", alStr(hd), " in ", fnName, " (missing provable bounds, range, or matching length guard)"))
			}
		} else {
			if alTruthy(xalProperListP(alTail(expr))) {
				return xalCheckI64vecList(alTail(expr), vt, fnName, vmap)
			} else {
				return alCons(true, nil)
			}
		}
	}
}

// Audits `requires` clauses for typed-vector safety while accumulating their predicate facts into `vt`.
func xalCheckI64vecReqs(reqs any, vt any, fnName any, vmap any) any {
	if (reqs == nil) {
		return alCons(true, vt)
	} else {
		return xalLetOk(
			(r(xalCheckI64vecExpr(alHead(reqs), vt, fnName, vmap)))(),
			xalCheckI64vecReqs(alTail(reqs), xalVtAddNzFromPred(alHead(reqs), vt), fnName, vmap),
		)
	}
}

// Worklist scan checking whether any expression references a typed-vector safe op so top-level i64-vec checking can skip irrelevant forms.
func xalHasVecSafeOpLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if pairp(expr) {
			hd := alHead(expr)
			tl := alTail(expr)
			if symbolp(hd) {
				if (alTruthy(xalVecSafeOpP(hd)) || alTruthy(xalT21cVecxOpP(hd))) {
					return true
				} else {
					return xalHasVecSafeOpLoop(func() any { if (tl == nil) { return rem }; return alCons(tl, rem) }())
				}
			} else if pairp(hd) {
				return xalHasVecSafeOpLoop(func() any { if (tl == nil) { return alCons(hd, rem) }; return alCons(hd, alCons(tl, rem)) }())
			} else {
				return xalHasVecSafeOpLoop(func() any { if (tl == nil) { return rem }; return alCons(tl, rem) }())
			}
		} else if vecp(expr) {
			return xalHasVecSafeOpLoop(rem)
		} else {
			return xalHasVecSafeOpLoop(rem)
		}
	}
}

// One pass verifying non-recursive zero-`requires` defuns whose bodies statically match their declared packed-vector return length.
// local
func xalCollectDefunRetVlensPass(defuns any, smap any, dmap any, acc any, changed any) any {
	if (defuns == nil) {
		return alCons(changed, acc)
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		vl := xalPackedVecTypeLen(alAt(d, 4))
		if ((vl == nil) || alHas(acc, nm) || (!(alAt(d, 6) == nil)) || (!(alAt(d, 12) == nil))) {
			return xalCollectDefunRetVlensPass(alTail(defuns), smap, dmap, acc, changed)
		} else {
			vt0a := xalBindI64ParamsOnly(alAt(d, 1), alAt(d, 3), map[any]any{}, smap, dmap, nil)
			vt0 := func() any { if (mapKeys(acc) == nil) { return vt0a }; return alPut(vt0a, 14, acc) }()
			if alEqual(xalPrognExactVecLen(alAt(d, 2), vt0, nil), vl) {
				return xalCollectDefunRetVlensPass(
					alTail(defuns),
					smap,
					dmap,
					alPut(acc, nm, alCons(vl, xalParamVlensList(alAt(d, 3), nil))),
					true,
				)
			} else {
				return xalCollectDefunRetVlensPass(alTail(defuns), smap, dmap, acc, changed)
			}
		}
	}
}

// Fixed-point collection of `{fn-sym -> (ret-len . param-vlens)}` only for zero-`requires` defuns with verified body length.
// local
func xalCollectDefunRetVlens(defuns any, smap any, dmap any, acc any) any {
	res := xalCollectDefunRetVlensPass(defuns, smap, dmap, acc, nil)
	if alTruthy(alHead(res)) {
		return xalCollectDefunRetVlens(defuns, smap, dmap, alTail(res))
	} else {
		return alTail(res)
	}
}

// Runs the typed-vector soundness audit across every pure function's preconditions, body, postconditions, and measures.
// local
func xalCheckI64vecDefunsLoop(defuns any, smap any, dmap any, vmap any, fnVlens any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		body := alAt(d, 2)
		reqs := alAt(d, 6)
		ens := alAt(d, 7)
		decs := alAt(d, 8)
		stk := xalRevAppend(reqs, xalRevAppend(ens, xalRevAppend(decs, body)))
		if (!alTruthy(xalHasVecSafeOpLoop(stk))) {
			return xalCheckI64vecDefunsLoop(alTail(defuns), smap, dmap, vmap, fnVlens)
		} else {
			nm := alStr(alAt(d, 0))
			params := alAt(d, 1)
			ptypes := alAt(d, 3)
			retTy := alAt(d, 4)
			fnTparams := alAt(d, 12)
			smap1 := xalMapDelSyms(smap, fnTparams)
			dmap1 := xalMapDelSyms(dmap, fnTparams)
			retK := xalTypeKind(retTy, smap1, dmap1)
			allowBig := alAnd(pairp(retK), func() any { return xalnTagP(retK, alSym("struct")) })
			vt0a := xalBindI64ParamsOnly(params, ptypes, map[any]any{}, smap1, dmap1, allowBig)
			vt0 := func() any { if (mapKeys(fnVlens) == nil) { return vt0a }; return alPut(vt0a, 14, fnVlens) }()
			return xalLetOk(
				(vt(xalCheckI64vecReqs(reqs, vt0, nm, vmap)))(
					rb(xalCheckI64vecList(body, vt, nm, vmap)),
					re(xalCheckI64vecList(ens, vt, nm, vmap)),
					rd(xalCheckI64vecList(decs, vt, nm, vmap)),
				),
				xalCheckI64vecDefunsLoop(alTail(defuns), smap, dmap, vmap, fnVlens),
			)
		}
	}
}

// Entry point running the typed-vector soundness audit across all pure functions with verified return-length propagation.
func xalCheckI64vecDefuns(defuns any, smap any, dmap any, vmap any) any {
	return xalCheckI64vecDefunsLoop(
		defuns,
		smap,
		dmap,
		vmap,
		xalCollectDefunRetVlens(defuns, smap, dmap, map[any]any{}),
	)
}

// Verify typed-vector safety across both sides of every parsed `law`, `bidi-law`, or `verify-theorem`.
func xalCheckI64vecLaws(laws any, vmap any) any {
	if (laws == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(laws)
		return xalLetOk(
			(r(
				xalCheckI64vecList(
					[]any{nth(3, f), nth(4, f)},
					map[any]any{},
					alCat("law ", alStr(alHead(alTail(f)))),
					vmap,
				),
			))(),
			xalCheckI64vecLaws(alTail(laws), vmap),
		)
	}
}

// Verify typed-vector safety for non-declaration top-level expressions when a vector-safe op is present.
func xalCheckI64vecTopOther(topOther any, vmap any) any {
	if (topOther == nil) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(r(xalCheckI64vecExpr(alHead(topOther), map[any]any{}, "top-level", vmap)))(),
			xalCheckI64vecTopOther(alTail(topOther), vmap),
		)
	}
}

// Run typed-vector safety verification across pre-parsed defuns, laws, and (when vector-safe ops appear) other top-level expressions.
func xalCheckI64vecParsed(defuns any, laws any, topOther any, tenv any) any {
	smap := xalTenvSmap(tenv)
	dmap := xalTenvDmap(tenv)
	vmap := xalTenvVmap(tenv)
	return xalLetOk(
		(rd(xalCheckI64vecDefuns(defuns, smap, dmap, vmap)))(rl(func() any { if (laws == nil) { return alCons(true, nil) }; return xalCheckI64vecLaws(laws, vmap) }())),
		func() any { if ((topOther == nil) || (!alTruthy(xalHasVecSafeOpLoop(topOther)))) { return alCons(true, nil) }; return xalCheckI64vecTopOther(topOther, vmap) }(),
	)
}

// Classifies a type annotation as the exact `int` ('intx), the numeric union `num` ('num), or neither,
// looking through `(? T)` and `(or ...)` so an optional or union-typed value keeps its tag.
func xalInTagOfType(ty any) any {
	if alTruthy(xalIntExactTypeP(ty)) {
		return alSym("intx")
	} else if alTruthy(xalNumTypeP(ty)) {
		return alSym("num")
	} else if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return nil
	} else {
		h := xalUnbangTypeStr(alHead(ty))
		if (alEqual(h, "?") && (xalProperListLen(alTail(ty)) == 1)) {
			return xalInTagOfType(alHead(alTail(ty)))
		} else if alEqual(h, "or") {
			return xalInTagOfList(alTail(ty), nil)
		} else {
			return nil
		}
	}
}

// Joins the tags of a union's members: `num` dominates, then `intx`.
func xalInTagOfList(tys any, acc any) any {
	if (!pairp(tys)) {
		return acc
	} else {
		tg := xalInTagOfType(alHead(tys))
		return xalInTagOfList(
			alTail(tys),
			func() any {
				if alEq(acc, alSym("num")) {
					return acc
				} else if (tg == nil) {
					return acc
				} else {
					return tg
				}
			}(),
		)
	}
}

// Element type of a container type, the type a `car`, `at`, `nth` or `vec-ref` read yields.
func xalInElemTy(ty any) any {
	if (!(pairp(ty) && alTruthy(xalProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil)))) {
		return nil
	} else {
		h := xalUnbangTypeStr(alHead(ty))
		n := xalProperListLen(alTail(ty))
		if ((alEqual(h, "list") || alEqual(h, "pvec")) && (n == 1)) {
			return alHead(alTail(ty))
		} else if (alEqual(h, "vec") && (n >= 1)) {
			return alHead(alTail(ty))
		} else if (alEqual(h, "pair") && (n == 2)) {
			return alHead(alTail(ty))
		} else if (alEqual(h, "?") && (n == 1)) {
			return xalInElemTy(alHead(alTail(ty)))
		} else {
			return nil
		}
	}
}

// Recognizes every fixnum-only (`fx`-prefixed) operator, whose wrap/trap semantics need a proved fix61 range.
func xalInFxOpP(op any) any {
	return alAnd(
		symbolp(op),
		func() any {
			return alAnd(
				(!(op == nil)),
				func() any {
					return alAnd(
						(!(alEq(op, true))),
						func() any {
							return func() any {
								s := stringDowncase(alStr(op))
								return ((alLen(s) >= 3) && (alAt(s, 0) == 102) && (alAt(s, 1) == 120))
							}()
						},
					)
				},
			)
		},
	)
}

// Recognizes the arithmetic and comparison operators that have no faithful model over the `num` union.
func xalInArithOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return true
	case alSym("-"):
		return true
	case alSym("*"):
		return true
	case alSym("/"):
		return true
	case alSym("mod"):
		return true
	case alSym("rem"):
		return true
	case alSym("<"):
		return true
	case alSym(">"):
		return true
	case alSym("<="):
		return true
	case alSym(">="):
		return true
	case alSym("="):
		return true
	case alSym("eq"):
		return true
	case alSym("equal"):
		return true
	default:
		return xalInFxOpP(op)
	}
}

// Recognizes the integer arithmetic heads whose result type is the join of their operand types.
func xalInArithHeadP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("+"):
		return true
	case alSym("-"):
		return true
	case alSym("*"):
		return true
	case alSym("/"):
		return true
	case alSym("mod"):
		return true
	case alSym("rem"):
		return true
	default:
		return nil
	}
}

// Recognizes the reads that yield a container's element type.
func xalInElemReadP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("car"):
		return true
	case alSym("cadr"):
		return true
	case alSym("at"):
		return true
	case alSym("nth"):
		return true
	case alSym("vec-ref"):
		return true
	case alSym("pvec-ref"):
		return true
	case alSym("list-head-or"):
		return true
	case alSym("vec-get-or"):
		return true
	case alSym("pvec-get-or"):
		return true
	default:
		return nil
	}
}

// Recognizes the packed-vector operations whose element argument the runtime range-checks as `i64` or `f32`.
func xalInPackedOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("i64-vec-make"):
		return true
	case alSym("i64-vec-set"):
		return true
	case alSym("i32-vec-make"):
		return true
	case alSym("i32-vec-set"):
		return true
	case alSym("u8-vec-make"):
		return true
	case alSym("u8-vec-set"):
		return true
	case alSym("f32-vec-make"):
		return true
	case alSym("f32-vec-set"):
		return true
	case alSym("f32-vec-scale"):
		return true
	case alSym("f64-vec-make"):
		return true
	case alSym("f64-vec-set"):
		return true
	default:
		return nil
	}
}

// Joins two static types at a control-flow merge for tag purposes: the more dangerous tag wins.
func xalInJoinTy(a any, b any) any {
	ta := xalInTagOfType(a)
	tb := xalInTagOfType(b)
	if (alEq(ta, alSym("num")) || alEq(tb, alSym("num"))) {
		return alSym("num")
	} else if alEq(ta, alSym("intx")) {
		return a
	} else if alEq(tb, alSym("intx")) {
		return b
	} else {
		return nil
	}
}

// Joins the static types of a list of alternatives.
func xalInJoinList(es any, env any, acc any) any {
	if (!pairp(es)) {
		return acc
	} else {
		return xalInJoinList(alTail(es), env, xalInJoinTy(acc, xalInTyOf(alHead(es), env)))
	}
}

// Static type of the last expression of a body, the value a `let`, `progn` or clause produces.
func xalInLastTy(es any, env any) any {
	if (!pairp(es)) {
		return nil
	} else if (!pairp(alTail(es))) {
		return xalInTyOf(alHead(es), env)
	} else {
		return xalInLastTy(alTail(es), env)
	}
}

// Static types of the bodies of `cond`, `case` or `match` clauses, joined.
func xalInClausesTy(cls any, env any, skip any, acc any) any {
	if (!pairp(cls)) {
		return acc
	} else {
		cl := alHead(cls)
		return xalInClausesTy(
			alTail(cls),
			env,
			skip,
			func() any {
				if (pairp(cl) && alTruthy(xalProperListP(cl))) {
					return xalInJoinTy(
						acc,
						xalInLastTy(func() any { if alTruthy(skip) { return alTail(cl) }; return cl }(), env),
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Extends the variable-type environment with one `let`/`let*` binding list.
func xalInBindEnv(binds any, env any, cur any, seqP any) any {
	if (!pairp(binds)) {
		return cur
	} else {
		b := alHead(binds)
		if (!(pairp(b) && (xalProperListLen(b) == 2))) {
			return xalInBindEnv(alTail(binds), env, cur, seqP)
		} else {
			lp := xalLetLhsParts(alHead(b))
			return xalInBindEnv(
				alTail(binds),
				env,
				func() any {
					if (lp == nil) {
						return cur
					} else {
						return xalInEnvPut(
							cur,
							alAt(lp, 0),
							func() any { if alTruthy(alAt(lp, 1)) { return alAt(lp, 2) }; return xalInTyOf(alHead(alTail(b)), func() any { if alTruthy(seqP) { return cur }; return env }()) }(),
						)
					}
				}(),
				seqP,
			)
		}
	}
}

// Records one variable's static type (nil clears a shadowed outer binding).
func xalInEnvPut(env any, nm any, ty any) any {
	if (symbolp(nm) && (!(nm == nil)) && (!(alEq(nm, true)))) {
		return []any{alPut(alAt(env, 0), nm, ty), alAt(env, 1), alAt(env, 2), alAt(env, 3), alAt(env, 4)}
	} else {
		return env
	}
}

// Clears a list of binder names so an inner binder never inherits an outer type.
func xalInEnvClear(env any, names any) any {
	if (names == nil) {
		return env
	} else {
		return xalInEnvClear(xalInEnvPut(env, alHead(names), nil), alTail(names))
	}
}

// Extends the environment with a typed parameter list (`(x int)` annotations; bare names clear).
func xalInEnvParams(ps any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return alHead(p) }; return p }()
		ty := func() any { if (pairp(p) && (xalProperListLen(p) >= 2)) { return alHead(alTail(p)) }; return nil }()
		return xalInEnvParams(alTail(ps), xalInEnvPut(env, nm, ty))
	}
}

// Binds a `match` pattern: a bare variable takes the scrutinee's type, a data-variant pattern binds each
// field to its declared field type, and every other binder is cleared.
func xalInBindPat(pat any, sty any, env any) any {
	vmap := alAt(env, 2)
	env0 := xalInEnvClear(env, xalCollectPatVars(pat, vmap, nil))
	if (symbolp(pat) && (!(pat == nil)) && (!(alEq(pat, true))) && (!(alHas(vmap, pat)))) {
		return xalInEnvPut(env0, pat, sty)
	} else {
		return xalInBindPatFields(pat, env0, vmap)
	}
}

// Binds the positional fields of a data-variant pattern to their declared field types, at any depth.
func xalInBindPatFields(pat any, env any, vmap any) any {
	if (!(pairp(pat) && alTruthy(xalProperListP(pat)))) {
		return env
	} else if (symbolp(alHead(pat)) && (!(alHead(pat) == nil)) && alHas(vmap, alHead(pat))) {
		return xalInBindPatArgs(alTail(pat), alAt(alGet(vmap, alHead(pat)), 3), env, vmap)
	} else {
		return xalInBindPatList(pat, env, vmap)
	}
}

// Binds one data-variant pattern's arguments to the variant's declared field types.
func xalInBindPatArgs(args any, ftypes any, env any, vmap any) any {
	if (!pairp(args)) {
		return env
	} else {
		a := alHead(args)
		ft := alListHeadOr(ftypes, nil)
		env1 := func() any { if (symbolp(a) && (!(a == nil)) && (!(alEq(a, true)))) { return xalInEnvPut(env, a, ft) }; return xalInBindPatFields(a, env, vmap) }()
		return xalInBindPatArgs(
			alTail(args),
			func() any { if pairp(ftypes) { return alTail(ftypes) }; return nil }(),
			env1,
			vmap,
		)
	}
}

// Walks a sub-pattern list rebinding every nested data-variant pattern it contains.
func xalInBindPatList(xs any, env any, vmap any) any {
	if (!pairp(xs)) {
		return env
	} else {
		return xalInBindPatList(alTail(xs), xalInBindPatFields(alHead(xs), env, vmap), vmap)
	}
}

// Static types of a `match`/`recv-match` arm body list, joined, with pattern binders bound.
func xalInMatchTy(cls any, sty any, env any, acc any) any {
	if (!pairp(cls)) {
		return acc
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalInMatchTy(alTail(cls), sty, env, acc)
		} else {
			sr := xalSplitMatchClause(cl)
			if (alAt(sr, 0) == nil) {
				return xalInMatchTy(alTail(cls), sty, env, acc)
			} else {
				return xalInMatchTy(
					alTail(cls),
					sty,
					env,
					xalInJoinTy(acc, xalInLastTy(alAt(sr, 4), xalInBindPat(alAt(sr, 1), sty, env))),
				)
			}
		}
	}
}

// Binds the targets of a `bind`/`mv-let` to the component types of a direct `(values ...)` producer.
func xalInBindMv(vars any, prod any, env any) any {
	vs := xalMvBinderSyms(vars, nil)
	if (pairp(prod) && alTruthy(xalnTagP(prod, alSym("values"))) && alTruthy(xalProperListP(prod))) {
		return xalInBindMvLoop(vs, alTail(prod), env)
	} else {
		return xalInEnvClear(env, vs)
	}
}

// Binds each `bind` target to the static type of the matching `(values ...)` component.
func xalInBindMvLoop(vs any, es any, env any) any {
	if (vs == nil) {
		return env
	} else {
		return xalInBindMvLoop(
			alTail(vs),
			func() any { if pairp(es) { return alTail(es) }; return nil }(),
			xalInEnvPut(
				env,
				alHead(vs),
				func() any { if pairp(es) { return xalInTyOf(alHead(es), env) }; return nil }(),
			),
		)
	}
}

// Static type of an applied lambda `((lambda (p ...) body) arg ...)`, with its parameters bound to the
// argument types so a value passed into an untyped lambda keeps its type.
func xalInLambdaAppTy(hd any, args any, env any) any {
	if (!(alTruthy(xalProperListP(hd)) &&
		(xalProperListLen(hd) >= 3) &&
		alTruthy(xalProperListP(alHead(alTail(hd)))))) {
		return nil
	} else {
		return xalInLastTy(alTail(alTail(hd)), xalInLambdaEnv(alHead(alTail(hd)), args, env))
	}
}

// Binds an applied lambda's parameters to the static types of the arguments at the call.
func xalInLambdaEnv(ps any, args any, env any) any {
	if (!pairp(ps)) {
		return env
	} else {
		p := alHead(ps)
		nm := func() any { if pairp(p) { return alHead(p) }; return p }()
		dty := func() any { if (pairp(p) && (xalProperListLen(p) >= 2)) { return alHead(alTail(p)) }; return nil }()
		aty := func() any { if pairp(args) { return xalInTyOf(alHead(args), env) }; return nil }()
		return xalInLambdaEnv(
			alTail(ps),
			func() any { if pairp(args) { return alTail(args) }; return nil }(),
			xalInEnvPut(env, nm, func() any { if (dty == nil) { return aty }; return dty }()),
		)
	}
}

// Static type of an expression: tracked variables, callee results, struct and variant field reads, element
// reads, arithmetic joins and every control-flow merge.  nil means "not tracked", never "safe to wrap".
func xalInTyOf(e any, env any) any {
	if numberp(e) {
		return nil
	} else if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true)))) {
		return alMapGetOr(alAt(env, 0), e, nil)
	} else if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return nil
	} else if (pairp(alHead(e)) && alEq(alHead(alHead(e)), alSym("lambda"))) {
		return xalInLambdaAppTy(alHead(e), alTail(e), env)
	} else if (!(symbolp(alHead(e)) && (!(alHead(e) == nil)))) {
		return nil
	} else if alHas(alAt(env, 0), alHead(e)) {
		return nil
	} else {
		hd := alHead(e)
		args := alTail(e)
		n := xalProperListLen(alTail(e))
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("quasiquote"))) {
			return nil
		} else if (alEq(hd, alSym("if")) && (n >= 3)) {
			return xalInJoinTy(xalInTyOf(nth(2, e), env), xalInTyOf(nth(3, e), env))
		} else if (alEq(hd, alSym("if")) && (n == 2)) {
			return xalInTyOf(nth(2, e), env)
		} else if alEq(hd, alSym("progn")) {
			return xalInLastTy(args, env)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) &&
			(n >= 1) &&
			alTruthy(xalProperListP(alHead(args)))) {
			return xalInLastTy(alTail(args), xalInBindEnv(alHead(args), env, env, (!(alEq(hd, alSym("let"))))))
		} else if alEq(hd, alSym("cond")) {
			return xalInClausesTy(args, env, true, nil)
		} else if (alEq(hd, alSym("case")) && (n >= 1)) {
			return xalInClausesTy(alTail(args), env, true, nil)
		} else if ((alEq(hd, alSym("match")) || alEq(hd, alSym("recv-match"))) && (n >= 1)) {
			return xalInMatchTy(alTail(args), xalInTyOf(alHead(args), env), env, nil)
		} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) &&
			(n >= 2) &&
			alTruthy(xalProperListP(alHead(args)))) {
			return xalInLastTy(alTail(alTail(args)), xalInBindMv(alHead(args), nth(1, args), env))
		} else if (alEq(hd, alSym("with-arena")) && (n >= 1)) {
			return xalInLastTy(args, env)
		} else if (alEq(hd, alSym("catch-return")) && (n >= 1)) {
			return xalInLastTy(args, env)
		} else if alTruthy(xalInArithHeadP(hd)) {
			return xalInJoinList(args, env, nil)
		} else if (alTruthy(xalInElemReadP(hd)) && (n >= 1)) {
			return xalInElemTy(
				xalInTyOf(
					func() any { if alEq(hd, alSym("nth")) { return nth(2, e) }; return alHead(args) }(),
					env,
				),
			)
		} else if alHas(alAt(env, 3), hd) {
			rec := alGet(alAt(env, 3), hd)
			if alEq(alAt(rec, 0), alSym("get")) {
				return alAt(rec, 3)
			} else if alEq(alAt(rec, 0), alSym("make")) {
				return alAt(rec, 1)
			} else {
				return nil
			}
		} else if alHas(alAt(env, 1), hd) {
			return alGet(alAt(env, 1), hd)
		} else {
			return nil
		}
	}
}

// The static tag of an expression: the only two tags this pass acts on.
func xalInTag(e any, env any) any {
	return xalInTagOfType(xalInTyOf(e, env))
}

// Reports the first argument carrying a rejected tag, or nil when every argument is acceptable.
func xalInBadArg(args any, env any, wantNumOnly any) any {
	if (!pairp(args)) {
		return nil
	} else {
		tg := xalInTag(alHead(args), env)
		if (alEq(tg, alSym("num")) || ((!alTruthy(wantNumOnly)) && alEq(tg, alSym("intx")))) {
			return alCons(tg, alHead(args))
		} else {
			return xalInBadArg(alTail(args), env, wantNumOnly)
		}
	}
}

// Rejects an operator application whose operand is statically `int` (fx ops) or `num` (all arithmetic).
func xalInCheckOp(hd any, args any, env any, where any) any {
	isFx := xalInFxOpP(hd)
	isAr := xalInArithOpP(hd)
	if (!(alTruthy(isFx) || alTruthy(isAr))) {
		return alCons(true, nil)
	} else {
		bad := xalInBadArg(args, env, (!alTruthy(isFx)))
		if (bad == nil) {
			return alCons(true, nil)
		} else if alEq(alHead(bad), alSym("intx")) {
			return alCons(nil, alCat("Type error: fixnum-only operator ", alStr(hd), " applied to the exact integer ", formatSexp(alTail(bad)), " in ", where, ": an int carries no 61-bit fixnum range"))
		} else {
			return alCons(nil, alCat("Type error: operator ", alStr(hd), " applied to the num value ", formatSexp(alTail(bad)), " in ", where, ": arithmetic over num is unmodelled float arithmetic"))
		}
	}
}

// Rejects an `int` or `num` value flowing into a position the runtime range-checks as `i64`: narrowing is
// never free, so it fails closed instead of extracting an unchecked boundary.
func xalInCheckNarrow(ty any, e any, env any, where any, what any) any {
	tg := xalInTag(e, env)
	if ((tg == nil) || (!(alTruthy(xalI64TypeP(ty)) || alTruthy(xalF64TypeP(ty))))) {
		return alCons(true, nil)
	} else {
		return alCons(nil, alCat("Type error: ", func() any { if alEq(tg, alSym("intx")) { return "exact integer " }; return "num value " }(), formatSexp(e), " flows into the ", xalUnbangTypeStr(ty), " ", what, " in ", where, ": narrowing needs a proved 61-bit fixnum range"))
	}
}

// Checks every argument of a call against the callee's declared parameter types.
func xalInCheckArgs(args any, ptypes any, env any, where any, callee any) any {
	if ((!pairp(args)) || (!pairp(ptypes))) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(r(xalInCheckNarrow(alHead(ptypes), alHead(args), env, where, alCat("parameter of ", callee))))(),
			xalInCheckArgs(alTail(args), alTail(ptypes), env, where, callee),
		)
	}
}

// Checks the element arguments of a packed-vector operation, whose values the runtime range-checks.
func xalInCheckPacked(args any, env any, where any, op any) any {
	if (!pairp(args)) {
		return alCons(true, nil)
	} else {
		tg := xalInTag(alHead(args), env)
		if (tg == nil) {
			return xalInCheckPacked(alTail(args), env, where, op)
		} else {
			return alCons(nil, alCat("Type error: ", func() any { if alEq(tg, alSym("intx")) { return "exact integer " }; return "num value " }(), formatSexp(alHead(args)), " passed to ", alStr(op), " in ", where, ": a packed vector element needs a proved 61-bit fixnum range"))
		}
	}
}

// Threads the audit across a list of expressions, stopping at the first rejection.
func xalInCheckList(es any, env any, where any) any {
	if (!pairp(es)) {
		return alCons(true, nil)
	} else {
		return xalLetOk((r(xalInCheckExpr(alHead(es), env, where)))(), xalInCheckList(alTail(es), env, where))
	}
}

// Checks one `let`/`let*` binding list and returns the extended environment.
func xalInCheckBinds(binds any, env any, cur any, seqP any, where any) any {
	if (!pairp(binds)) {
		return alCons(true, cur)
	} else {
		b := alHead(binds)
		if (!(pairp(b) && (xalProperListLen(b) == 2))) {
			return xalInCheckBinds(alTail(binds), env, cur, seqP, where)
		} else {
			ev := func() any { if alTruthy(seqP) { return cur }; return env }()
			lp := xalLetLhsParts(alHead(b))
			return xalLetOk(
				(r(xalInCheckExpr(alHead(alTail(b)), ev, where)))(_n(func() any { if ((!(lp == nil)) && alTruthy(alAt(lp, 1))) { return xalInCheckNarrow(alAt(lp, 2), alHead(alTail(b)), ev, where, "binder") }; return alCons(true, nil) }())),
				xalInCheckBinds(
					alTail(binds),
					env,
					func() any {
						if (lp == nil) {
							return cur
						} else {
							return xalInEnvPut(
								cur,
								alAt(lp, 0),
								func() any { if alTruthy(alAt(lp, 1)) { return alAt(lp, 2) }; return xalInTyOf(alHead(alTail(b)), ev) }(),
							)
						}
					}(),
					seqP,
					where,
				),
			)
		}
	}
}

// Audits every arm of a `match`/`recv-match` with its pattern binders bound.
func xalInCheckMatch(cls any, sty any, env any, where any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalInCheckMatch(alTail(cls), sty, env, where)
		} else {
			sr := xalSplitMatchClause(cl)
			if (alAt(sr, 0) == nil) {
				return xalInCheckMatch(alTail(cls), sty, env, where)
			} else {
				env2 := xalInBindPat(alAt(sr, 1), sty, env)
				return xalLetOk(
					(rg(func() any { if alTruthy(alAt(sr, 2)) { return xalInCheckExpr(alAt(sr, 3), env2, where) }; return alCons(true, nil) }()))(rb(xalInCheckList(alAt(sr, 4), env2, where))),
					xalInCheckMatch(alTail(cls), sty, env, where),
				)
			}
		}
	}
}

// Audits `case` clause bodies only: a clause head holds literal keys, never an applied operator.
func xalInCheckCase(cls any, env any, where any) any {
	if (!pairp(cls)) {
		return alCons(true, nil)
	} else {
		cl := alHead(cls)
		if (!(pairp(cl) && alTruthy(xalProperListP(cl)))) {
			return xalInCheckCase(alTail(cls), env, where)
		} else {
			return xalLetOk(
				(rb(xalInCheckList(alTail(cl), env, where)))(),
				xalInCheckCase(alTail(cls), env, where),
			)
		}
	}
}

// Collects the binder names of a parameter list so they shadow any outer binding.
func xalInParamSyms(ps any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		nm := func() any { if pairp(alHead(ps)) { return alHead(alHead(ps)) }; return alHead(ps) }()
		return xalInParamSyms(
			alTail(ps),
			func() any { if (symbolp(nm) && (!(nm == nil)) && (!(alEq(nm, true)))) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Recognizes `(fixnump x)` on a tracked variable: the Wave-T11 test whose true branch proves the value
// is an exact integer inside the 61-bit fixnum range, so an `int` or `num` receiver narrows to `i64` there.
func xalInFixnumpTestP(e any, env any) bool {
	return (pairp(e) &&
		alTruthy(xalProperListP(e)) &&
		(xalProperListLen(e) == 2) &&
		alEq(alHead(e), alSym("fixnump")) &&
		(!(alHas(alAt(env, 0), alSym("fixnump")))) &&
		symbolp(alHead(alTail(e))) &&
		(!(alHead(alTail(e)) == nil)) &&
		(!(alEq(alHead(alTail(e)), true))))
}

// Recursively audits one expression for every Wave-T11 fail-closed rule.
func xalInCheckExpr(e any, env any, where any) any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return alCons(true, nil)
	} else if (pairp(alHead(e)) && alEq(alHead(alHead(e)), alSym("lambda"))) {
		return xalLetOk(
			(ra(xalInCheckList(alTail(e), env, where)))(),
			xalInCheckList(
				alTail(alTail(alHead(e))),
				xalInLambdaEnv(alHead(alTail(alHead(e))), alTail(e), env),
				where,
			),
		)
	} else {
		hd := alHead(e)
		args := alTail(e)
		n := xalProperListLen(alTail(e))
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("quasiquote"))) {
			return alCons(true, nil)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) &&
			(n >= 1) &&
			alTruthy(xalProperListP(alHead(args)))) {
			return xalLetOk(
				(env2(xalInCheckBinds(alHead(args), env, env, (!(alEq(hd, alSym("let")))), where)))(),
				xalInCheckList(alTail(args), env2, where),
			)
		} else if (alEq(hd, alSym("lambda")) && (n >= 1) && alTruthy(xalProperListP(alHead(args)))) {
			return xalInCheckList(
				alTail(args),
				xalInEnvParams(alHead(args), xalInEnvClear(env, xalInParamSyms(alHead(args), nil))),
				where,
			)
		} else if (alEq(hd, alSym("if")) && (n >= 2) && alTruthy(xalInFixnumpTestP(alHead(args), env))) {
			return xalLetOk(
				(rc(xalInCheckExpr(alHead(args), env, where)))(
					rt(
						xalInCheckExpr(
							nth(1, args),
							xalInEnvPut(env, alHead(alTail(alHead(args))), alSym("i64")),
							where,
						),
					),
				),
				xalInCheckList(alTail(alTail(args)), env, where),
			)
		} else if ((alEq(hd, alSym("match")) || alEq(hd, alSym("recv-match"))) && (n >= 1)) {
			return xalLetOk(
				(rs(xalInCheckExpr(alHead(args), env, where)))(rn(func() any { if alTruthy(xalInPatsAllVarP(alTail(args))) { return alCons(true, nil) }; return xalInCheckNoNum(alHead(args), env, where, "match") }())),
				xalInCheckMatch(alTail(args), xalInTyOf(alHead(args), env), env, where),
			)
		} else if (alEq(hd, alSym("case")) && (n >= 1)) {
			return xalLetOk(
				(rs(xalInCheckExpr(alHead(args), env, where)))(rn(xalInCheckNoNum(alHead(args), env, where, "case"))),
				xalInCheckCase(alTail(args), env, where),
			)
		} else if ((alEq(hd, alSym("bind")) || alEq(hd, alSym("mv-let"))) &&
			(n >= 2) &&
			alTruthy(xalProperListP(alHead(args)))) {
			return xalLetOk(
				(rp(xalInCheckExpr(nth(1, args), env, where)))(),
				xalInCheckList(alTail(alTail(args)), xalInBindMv(alHead(args), nth(1, args), env), where),
			)
		} else if (!(symbolp(hd) && (!(hd == nil)) && (!(alEq(hd, true))))) {
			return xalInCheckList(e, env, where)
		} else if alHas(alAt(env, 0), hd) {
			return xalInCheckList(args, env, where)
		} else {
			return xalLetOk(
				(ro(xalInCheckOp(hd, args, env, where)))(
					rp(func() any { if alTruthy(xalInPackedOpP(hd)) { return xalInCheckPacked(alTail(args), env, where, hd) }; return alCons(true, nil) }()),
					rc(func() any { if alHas(alAt(env, 4), hd) { return xalInCheckArgs(args, alGet(alAt(env, 4), hd), env, where, alStr(hd)) }; return alCons(true, nil) }()),
					rs(func() any { if alHas(alAt(env, 3), hd) { return xalInCheckSop(alGet(alAt(env, 3), hd), args, env, where, hd) }; return alCons(true, nil) }()),
					rv(func() any { if alHas(alAt(env, 2), hd) { return xalInCheckArgs(args, alAt(alGet(alAt(env, 2), hd), 3), env, where, alStr(hd)) }; return alCons(true, nil) }()),
				),
				xalInCheckList(args, env, where),
			)
		}
	}
}

// Rejects dispatching on a `num` scrutinee: a literal key is compared with the runtime's `equal`, which
// parts company with the model on a float value.
func xalInCheckNoNum(e any, env any, where any, what any) any {
	if (!(alEq(xalInTag(e, env), alSym("num")))) {
		return alCons(true, nil)
	} else {
		return alCons(nil, alCat("Type error: ", what, " dispatches on the num value ", formatSexp(e), " in ", where, ": a num key comparison is unmodelled float equality"))
	}
}

// True when every pattern of a `match` is a plain binder, which never compares the scrutinee.
func xalInPatsAllVarP(cls any) any {
	if (!pairp(cls)) {
		return true
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return true
	} else {
		sr := xalSplitMatchClause(alHead(cls))
		return alAnd(
			alOr(
				(alAt(sr, 0) == nil),
				func() any {
					return func() any {
						pat := alAt(sr, 1)
						return (symbolp(pat) && (!(pat == nil)))
					}()
				},
			),
			func() any {
				return xalInPatsAllVarP(alTail(cls))
			},
		)
	}
}

// Checks a struct constructor or `-with-` updater argument against the declared field type.
func xalInCheckSop(rec any, args any, env any, where any, op any) any {
	if alEq(alAt(rec, 0), alSym("make")) {
		return xalInCheckArgs(args, alAt(rec, 3), env, where, alStr(op))
	} else if alEq(alAt(rec, 0), alSym("set")) {
		if (pairp(args) && pairp(alTail(args))) {
			return xalInCheckNarrow(alAt(rec, 3), nth(1, args), env, where, alCat("field of ", alStr(op)))
		} else {
			return alCons(true, nil)
		}
	} else {
		return alCons(true, nil)
	}
}

// Indexes every pure function's declared return type and parameter types, so a callee result keeps its tag
// and an argument is checked against the parameter the runtime range-checks.
func xalInCollectSigs(defuns any, rets any, ptys any) any {
	if (defuns == nil) {
		return alCons(rets, ptys)
	} else {
		return xalInCollectSigs(
			alTail(defuns),
			func() any {
				rt := alAt(alHead(defuns), 4)
				if (rt == nil) {
					return rets
				} else {
					return alPut(rets, alAt(alHead(defuns), 0), rt)
				}
			}(),
			alPut(ptys, alAt(alHead(defuns), 0), alAt(alHead(defuns), 3)),
		)
	}
}

// Rebuilds `(name type)` pairs from a parsed defun's parallel parameter and parameter-type lists.
func xalInZipParams(names any, types any, acc any) any {
	if (!pairp(names)) {
		return reverse(acc)
	} else {
		return xalInZipParams(
			alTail(names),
			func() any { if pairp(types) { return alTail(types) }; return nil }(),
			alCons([]any{alHead(names), alListHeadOr(types, nil)}, acc),
		)
	}
}

// Audits one function: its body, its contracts (where `result` carries the declared return type), its
// termination measures, and the narrowing its own return position performs.
func xalInCheckDefuns(defuns any, env any) any {
	if (defuns == nil) {
		return alCons(true, nil)
	} else {
		d := alHead(defuns)
		nm := alCat("function ", alStr(alAt(d, 0)))
		ret := alAt(d, 4)
		env1 := xalInEnvParams(xalInZipParams(alAt(d, 1), alAt(d, 3), nil), env)
		env2 := xalInEnvPut(env1, alSym("result"), ret)
		return xalLetOk(
			(rb(xalInCheckList(alAt(d, 2), env1, nm)))(
				rr(func() any { if (ret == nil) { return alCons(true, nil) }; return xalInCheckNarrow(ret, xalInBodyExpr(alAt(d, 2)), env1, nm, "return") }()),
				rq(xalInCheckList(alAt(d, 6), env2, nm)),
				re(xalInCheckList(alAt(d, 7), env2, nm)),
				rd(xalInCheckList(alAt(d, 8), env2, nm)),
			),
			xalInCheckDefuns(alTail(defuns), env),
		)
	}
}

// The expression a function's body returns, the one its declared return type range-checks.
func xalInBodyExpr(body any) any {
	if (!pairp(body)) {
		return nil
	} else if (!pairp(alTail(body))) {
		return alHead(body)
	} else {
		return xalInBodyExpr(alTail(body))
	}
}

// Audits both sides of every law under its quantified binders.
func xalInCheckLaws(laws any, env any) any {
	if (laws == nil) {
		return alCons(true, nil)
	} else {
		f := alHead(laws)
		env2 := xalInEnvParams(nth(2, f), xalInEnvClear(env, xalInParamSyms(nth(2, f), nil)))
		return xalLetOk(
			(r(xalInCheckList([]any{nth(3, f), nth(4, f)}, env2, alCat("law ", alStr(alHead(alTail(f)))))))(),
			xalInCheckLaws(alTail(laws), env),
		)
	}
}

// Entry point of the Wave-T11 exact-int / num audit over all parsed defuns, laws and top-level forms.
func xalCheckIntnumParsed(defuns any, laws any, topOther any, tenv any) any {
	sigs := xalInCollectSigs(defuns, map[any]any{}, map[any]any{})
	env := []any{map[any]any{}, alHead(sigs), xalTenvVmap(tenv), xalTenvSop(tenv), alTail(sigs)}
	return xalLetOk(
		(rd(xalInCheckDefuns(defuns, env)))(rl(xalInCheckLaws(laws, env))),
		xalInCheckList(topOther, env, "top-level"),
	)
}

// Checks whether a byte is an ASCII letter or underscore allowed to start a module path segment.
func xalModSegStartP(c any) any {
	return (((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122)) || (c == 95))
}

// Checks whether a byte is allowed inside a module path segment (alphanumeric, `_`, or `-`).
func xalModSegCharP(c any) any {
	return alOr(xalModSegStartP(c), func() any { return (((c >= 48) && (c <= 57)) || (c == 45)) })
}

// Verifies that every trailing character of a module segment satisfies `xal-mod-seg-char-p`.
func xalModValidSegLoop(s any, i any, n any) any {
	if (i >= n) {
		return true
	} else if alTruthy(xalModSegCharP(alAt(s, i))) {
		return xalModValidSegLoop(s, alWrap((i + 1)), n)
	} else {
		return nil
	}
}

// Validates a single module alias or segment name (1–64 chars, valid start and body characters).
func xalModValidSegP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd(
						(alLen(s) <= 64),
						func() any {
							return alAnd(xalModSegStartP(alAt(s, 0)), func() any { return xalModValidSegLoop(s, 1, alLen(s)) })
						},
					)
				},
			)
		},
	)
}

// Validates a dot-separated module path, enforcing non-empty segments and at most 8 segments.
func xalModValidNameLoop(s any, i any, n any, segLen any, segCnt any) any {
	if (i >= n) {
		return ((segLen > 0) && (segCnt <= 8))
	} else {
		c := alAt(s, i)
		if (c == 46) {
			if ((segLen == 0) || (segCnt >= 8)) {
				return nil
			} else {
				return xalModValidNameLoop(s, alWrap((i + 1)), n, 0, alWrap((segCnt + 1)))
			}
		} else if (segLen == 0) {
			if alTruthy(xalModSegStartP(c)) {
				return xalModValidNameLoop(s, alWrap((i + 1)), n, 1, segCnt)
			} else {
				return nil
			}
		} else if alTruthy(xalModSegCharP(c)) {
			return xalModValidNameLoop(s, alWrap((i + 1)), n, alWrap((segLen + 1)), segCnt)
		} else {
			return nil
		}
	}
}

// Validates a full dotted module name (1–64 chars, <= 8 segments) matching the compiler's module grammar.
func xalModValidNameP(s any) any {
	return alAnd(
		stringp(s),
		func() any {
			return alAnd(
				(alLen(s) >= 1),
				func() any {
					return alAnd((alLen(s) <= 64), func() any { return xalModValidNameLoop(s, 0, alLen(s), 0, 1) })
				},
			)
		},
	)
}

// Fast pre-check detecting whether a file contains any top-level `(module ...)` or `(import ...)` forms.
func xalModHasFormsP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && (!(alTruthy(xalnTagP(f, true))))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "module") || alEqual(hn, "import")) {
				return true
			} else {
				return xalModHasFormsP(alTail(forms))
			}
		} else {
			return xalModHasFormsP(alTail(forms))
		}
	}
}

// Ensures a module-local declaration/export symbol contains no `/` and returns its lowercased name.
func xalModCheckNoSlashSym(sym any, what any) any {
	if ((!symbolp(sym)) || (sym == nil) || alEq(sym, true)) {
		return alCons(nil, alCat("Module error: expected identifier for ", what))
	} else {
		s := alStr(sym)
		if (xalLastSlashLoop(s, 0, -1) >= 0) {
			return alCons(nil, alCat("Module error: identifier cannot contain '/': ", s))
		} else {
			return alCons(true, stringDowncase(s))
		}
	}
}

// Converts a list of symbols/strings into a lowercased membership map (e.g. generic type params).
func xalModStrListToMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		return xalModStrListToMap(alTail(xs), alPut(m, stringDowncase(alStr(alHead(xs))), true))
	}
}

// Adds bare or `(name type)` parameter symbols (ignoring `&rest`) into a lowercased lexical-scope map.
func xalModSymListToStrMap(xs any, m any) any {
	if (xs == nil) {
		return m
	} else {
		nm := func() any { if pairp(alHead(xs)) { return alHead(alHead(xs)) }; return alHead(xs) }()
		return xalModSymListToStrMap(
			alTail(xs),
			func() any { if (symbolp(nm) && (!alTruthy(xalRestSymP(nm)))) { return alPut(m, stringDowncase(alStr(nm)), true) }; return m }(),
		)
	}
}

// Copies key-value entries from a source map into a destination map.
func xalModMergeMaps(dst any, srcKeys any, src any) any {
	if (srcKeys == nil) {
		return dst
	} else {
		return xalModMergeMaps(alPut(dst, alHead(srcKeys), alGet(src, alHead(srcKeys))), alTail(srcKeys), src)
	}
}

// Pre-scans a module body for `struct`/`defstruct`/`data`/`type` declarations to map local type names to generic arity.
func xalModCollectBodyTnames(body any, tmap any) any {
	if (body == nil) {
		return tmap
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && (xalProperListLen(f) >= 2)) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alEqual(hn, "struct") ||
				alEqual(hn, "defstruct") ||
				alEqual(hn, "data") ||
				alEqual(hn, "type")) {
				hdr := xalParseTypeHeader(alHead(alTail(f)))
				if (!(hdr == nil)) {
					return xalModCollectBodyTnames(
						alTail(body),
						alPut(tmap, alAt(hdr, 0), xalTmapEntryFromParams(alAt(hdr, 1))),
					)
				} else {
					return xalModCollectBodyTnames(alTail(body), tmap)
				}
			} else {
				return xalModCollectBodyTnames(alTail(body), tmap)
			}
		} else {
			return xalModCollectBodyTnames(alTail(body), tmap)
		}
	}
}

// Extracts the field name symbol from either a bare field or typed `(field type)` specifier.
func xalModFieldNameSym(spec any) any {
	if pairp(spec) {
		return alHead(spec)
	} else {
		return spec
	}
}

// Registers a module struct's generated getter (`S-f`) and updater (`S-with-f`) names in the module defmap.
func xalModAddStructDefs(nstr any, fields any, defmap any) any {
	if (fields == nil) {
		return alCons(true, defmap)
	} else {
		return xalLetOk(
			(fnm(xalModCheckNoSlashSym(xalModFieldNameSym(alHead(fields)), alCat("field of struct ", nstr))))(),
			func() any {
				d1 := alPut(defmap, alCat(nstr, "-", fnm), true)
				d2 := alPut(d1, alCat(nstr, "-with-", fnm), true)
				return xalModAddStructDefs(nstr, alTail(fields), d2)
			}(),
		)
	}
}

// Registers a module ADT variant's generated field accessor names (`V-f`) in the module defmap.
func xalModAddDataVarDefs(vn any, fspecs any, defmap any) any {
	if (fspecs == nil) {
		return alCons(true, defmap)
	} else {
		return xalLetOk(
			(fr(xalModCheckNoSlashSym(xalModFieldNameSym(alHead(fspecs)), alCat("field of variant ", vn))))(),
			xalModAddDataVarDefs(vn, alTail(fspecs), alPut(defmap, alCat(vn, "-", fr), true)),
		)
	}
}

// Registers all variant constructors, predicates, field getters, and nullary/ctor tags for a module `data` form.
func xalModAddDataVars(tname any, vars any, defmap any, adtset any, mname any) any {
	if (vars == nil) {
		return alCons(true, alCons(defmap, adtset))
	} else {
		v := alHead(vars)
		vsym := func() any {
			if symbolp(v) {
				return v
			} else if pairp(v) {
				return alHead(v)
			} else {
				return nil
			}
		}()
		return xalLetOk(
			(vn(xalModCheckNoSlashSym(vsym, alCat("variant of ", tname))))(),
			func() any {
				fspecs := func() any {
					if symbolp(v) {
						return nil
					} else if alTruthy(xalProperListP(alTail(v))) {
						return alTail(v)
					} else {
						return nil
					}
				}()
				d1 := alPut(alPut(defmap, alCat(vn, "-p"), true), vn, true)
				return xalLetOk(
					(dr(xalModAddDataVarDefs(vn, fspecs, d1)))(),
					func() any {
						a1 := alPut(adtset, vn, func() any { if (fspecs == nil) { return alSym("nullary") }; return alSym("ctor") }())
						return xalModAddDataVars(tname, alTail(vars), dr, a1, mname)
					}(),
				)
			}(),
		)
	}
}

// Validates and collects exported symbol names from an `(export ...)` form inside a module.
func xalModAddExportsLoop(syms any, mname any, exps any) any {
	if (syms == nil) {
		return alCons(true, exps)
	} else {
		return xalLetOk(
			(sr(xalModCheckNoSlashSym(alHead(syms), alCat("export in module ", mname))))(),
			xalModAddExportsLoop(alTail(syms), mname, alCons(sr, exps)),
		)
	}
}

// Registers every member name of a module-scoped trait (bodyless specs, default `def` methods and Wave-T15
// `(:type Elem)` associated types) in the module defmap, so they qualify to `m/cmp` / `m/elem` and can be exported.
func xalModScanTraitMethods(xs any, mname any, defmap any) any {
	if (xs == nil) {
		return alCons(true, defmap)
	} else if (!pairp(xs)) {
		return alCons(nil, alCat("Trait error: malformed trait body in module ", mname))
	} else if alTruthy(xalModSuperKwP(alHead(xs))) {
		if (!pairp(alTail(xs))) {
			return alCons(nil, alCat("Trait error: :super needs a supertrait list in module ", mname))
		} else {
			return xalModScanTraitMethods(alTail(alTail(xs)), mname, defmap)
		}
	} else if (!(pairp(alHead(xs)) && alTruthy(xalProperListP(alHead(xs))) && pairp(alTail(alHead(xs))))) {
		return alCons(nil, alCat("Trait error: malformed method spec in module ", mname))
	} else {
		m := alHead(xs)
		h := func() any { if symbolp(alHead(m)) { return stringDowncase(alStr(alHead(m))) }; return "" }()
		isDef := (alEqual(h, "def") || alEqual(h, "defun"))
		nm := func() any { if (alTruthy(isDef) || alEqual(h, ":type")) { return alHead(alTail(m)) }; return alHead(m) }()
		return xalLetOk(
			(hr(func() any { if alTruthy(isDef) { return xalParseDefunHeaderChecked(nm) }; return alCons(true, []any{nm, nil}) }()))(
				nr(
					xalModCheckNoSlashSym(
						func() any { if alTruthy(isDef) { return alAt(hr, 0) }; return nm }(),
						alCat("trait method in module ", mname),
					),
				),
			),
			xalModScanTraitMethods(alTail(xs), mname, alPut(defmap, nr, true)),
		)
	}
}

// Returns (cons t (vec (reverse exps) defmap typmap adtset (reverse imps))) or (cons nil err)
func xalModScanBody(body any, mname any, bodyTmap any, exps any, defmap any, typmap any, adtset any, imps any) any {
	if (body == nil) {
		return alCons(true, []any{reverse(exps), defmap, typmap, adtset, reverse(imps)})
	} else {
		f := alHead(body)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				return alCons(nil, "Module error: nested modules are not allowed")
			} else if alEqual(hn, "import") {
				imps1 := func() any {
					if (alTruthy(xalProperListP(f)) &&
						pairp(alTail(f)) &&
						symbolp(alHead(alTail(f))) &&
						(!(alHead(alTail(f)) == nil)) &&
						(!(alEq(alHead(alTail(f)), true)))) {
						return alCons(stringDowncase(alStr(alHead(alTail(f)))), imps)
					} else {
						return imps
					}
				}()
				return xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps1)
			} else if alEqual(hn, "export") {
				if (!alTruthy(xalProperListP(f))) {
					return alCons(nil, alCat("Module error: invalid export form in module ", mname))
				} else {
					return xalLetOk(
						(er(xalModAddExportsLoop(alTail(f), mname, exps)))(),
						xalModScanBody(alTail(body), mname, bodyTmap, er, defmap, typmap, adtset, imps),
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
					return alCons(nil, alCat("Module error: malformed ", hn, " in module ", mname))
				} else if (alTruthy(xalModWhereDefP(f)) || alTruthy(xalModConstrainedDefP(f))) {
					return xalLetOk(
						(nr(xalModCheckNoSlashSym(alHead(alHead(alTail(f))), alCat(hn, " in module ", mname))))(),
						xalModScanBody(
							alTail(body),
							mname,
							bodyTmap,
							exps,
							alPut(defmap, nr, true),
							typmap,
							adtset,
							imps,
						),
					)
				} else {
					return xalLetOk(
						hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(nr(xalModCheckNoSlashSym(alAt(hr, 0), alCat(hn, " in module ", mname)))),
						xalModScanBody(
							alTail(body),
							mname,
							bodyTmap,
							exps,
							alPut(defmap, nr, true),
							typmap,
							adtset,
							imps,
						),
					)
				}
			} else if alEqual(hn, "defvar") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
					return alCons(nil, alCat("Module error: malformed ", hn, " in module ", mname))
				} else {
					return xalLetOk(
						(nr(xalModCheckNoSlashSym(alHead(alTail(f)), alCat(hn, " in module ", mname))))(),
						xalModScanBody(
							alTail(body),
							mname,
							bodyTmap,
							exps,
							alPut(defmap, nr, true),
							typmap,
							adtset,
							imps,
						),
					)
				}
			} else if alEqual(hn, "type") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 3))) {
					return alCons(nil, alCat("Type error: malformed type alias in module ", mname))
				} else {
					return xalLetOk(
						hr(xalParseTypeAliasHeaderChecked(alHead(alTail(f))))(aname(xalModCheckNoSlashSym(alAt(hr, 0), alCat("type alias in module ", mname)))),
						xalModScanBody(
							alTail(body),
							mname,
							bodyTmap,
							exps,
							alPut(defmap, aname, true),
							alPut(typmap, aname, xalTmapEntryFromParams(alAt(hr, 1))),
							adtset,
							imps,
						),
					)
				}
			} else if (alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) {
				if (alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 5)) {
					return xalLetOk(
						(nr(xalModCheckNoSlashSym(alHead(alTail(f)), alCat(hn, " in module ", mname))))(),
						xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps),
					)
				} else {
					return xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps)
				}
			} else if alEqual(hn, "trait") {
				if (!(alTruthy(xalProperListP(f)) &&
					(xalProperListLen(f) >= 3) &&
					pairp(alHead(alTail(f))) &&
					alTruthy(xalProperListP(alHead(alTail(f)))))) {
					return alCons(nil, alCat("Trait error: malformed trait in module ", mname))
				} else {
					return xalLetOk(
						(tn(xalModCheckNoSlashSym(alHead(alHead(alTail(f))), alCat("trait in module ", mname))))(dr(xalModScanTraitMethods(alTail(alTail(f)), mname, alPut(defmap, tn, true)))),
						xalModScanBody(
							alTail(body),
							mname,
							bodyTmap,
							exps,
							dr,
							xalModAssocTypmap(alTail(alTail(f)), xalProperListLen(alTail(alHead(alTail(f)))), typmap),
							adtset,
							imps,
						),
					)
				}
			} else if alEqual(hn, "impl") {
				return xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				if (!(alTruthy(xalProperListP(f)) && pairp(alTail(f)))) {
					return alCons(nil, alCat("Module error: invalid struct in module ", mname))
				} else {
					hdr := xalParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return alCons(nil, alCat("Module error: invalid struct header in module ", mname))
					} else {
						return xalLetOk(
							(sname(xalModCheckNoSlashSym(alAt(hdr, 0), alCat("struct in module ", mname))))(),
							func() any {
								tparams := alAt(hdr, 2)
								fields := xalDefstructRawFieldsWith(alTail(alTail(f)), bodyTmap, tparams)
								pres := xalParseParamList(fields)
								if ((alHead(pres) == nil) || (!(alAt(alTail(pres), 3) == nil))) {
									return alCons(nil, alCat("Module error: invalid struct fields in ", sname))
								} else {
									d0 := alPut(alPut(alPut(defmap, alCat(sname, "-p"), true), alCat("make-", sname), true), sname, true)
									return xalLetOk(
										(dr(xalModAddStructDefs(sname, fields, d0)))(),
										xalModScanBody(
											alTail(body),
											mname,
											bodyTmap,
											exps,
											dr,
											alPut(typmap, sname, xalTmapEntryFromParams(alAt(hdr, 1))),
											adtset,
											imps,
										),
									)
								}
							}(),
						)
					}
				}
			} else if alEqual(hn, "data") {
				if (!(alTruthy(xalProperListP(f)) && pairp(alTail(f)))) {
					return alCons(nil, alCat("Module error: invalid data type in module ", mname))
				} else {
					hdr := xalParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return alCons(nil, alCat("Module error: invalid data header in module ", mname))
					} else {
						return xalLetOk(
							(tname(xalModCheckNoSlashSym(alAt(hdr, 0), alCat("data type in module ", mname))))(),
							func() any {
								d0 := alPut(alPut(defmap, alCat(tname, "-p"), true), tname, true)
								return xalLetOk(
									(vr(xalModAddDataVars(tname, alTail(alTail(f)), d0, adtset, mname)))(),
									xalModScanBody(
										alTail(body),
										mname,
										bodyTmap,
										exps,
										alHead(vr),
										alPut(typmap, tname, xalTmapEntryFromParams(alAt(hdr, 1))),
										alTail(vr),
										imps,
									),
								)
							}(),
						)
					}
				}
			} else {
				return xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps)
			}
		} else {
			return xalModScanBody(alTail(body), mname, bodyTmap, exps, defmap, typmap, adtset, imps)
		}
	}
}

// Collects each module-scoped trait's method names, so exporting the trait exports its methods too (a trait
// is useless to an importer without them, and the compiler exports them with it).
func xalModTraitMethodsMap(body any, acc any) any {
	if (!pairp(body)) {
		return acc
	} else {
		f := alHead(body)
		if (pairp(f) &&
			alTruthy(xalProperListP(f)) &&
			symbolp(alHead(f)) &&
			(!(alHead(f) == nil)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "trait") &&
			pairp(alTail(f)) &&
			pairp(alHead(alTail(f))) &&
			symbolp(alHead(alHead(alTail(f))))) {
			return xalModTraitMethodsMap(
				alTail(body),
				alPut(acc, stringDowncase(alStr(alHead(alHead(alTail(f))))), xalModTraitMethodNames(alTail(alTail(f)), nil)),
			)
		} else {
			return xalModTraitMethodsMap(alTail(body), acc)
		}
	}
}

// Member names declared by one trait body: bodyless specs, default `def` methods and, as in the compiler's
// module pass, associated types, so exporting a trait exports its `m/Elem` with it.
func xalModTraitMethodNames(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alTruthy(xalModSuperKwP(alHead(xs))) {
		if pairp(alTail(xs)) {
			return xalModTraitMethodNames(alTail(alTail(xs)), acc)
		} else {
			return reverse(acc)
		}
	} else if (pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		pairp(alTail(alHead(xs))) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil))) {
		m := alHead(xs)
		h := stringDowncase(alStr(alHead(m)))
		nm := func() any {
			if (alEqual(h, "def") || alEqual(h, "defun")) {
				if pairp(alHead(alTail(m))) {
					return alHead(alHead(alTail(m)))
				} else {
					return alHead(alTail(m))
				}
			} else if alEqual(h, ":type") {
				return alHead(alTail(m))
			} else {
				return alHead(m)
			}
		}()
		return xalModTraitMethodNames(
			alTail(xs),
			func() any { if (symbolp(nm) && (!(nm == nil))) { return alCons(stringDowncase(alStr(nm)), acc) }; return acc }(),
		)
	} else {
		return xalModTraitMethodNames(alTail(xs), acc)
	}
}

// Adds the method names of every exported trait to a module's export map.
func xalModAddTraitExports(keys any, tmeths any, exps any) any {
	if (keys == nil) {
		return exps
	} else {
		return xalModAddTraitExports(
			alTail(keys),
			tmeths,
			func() any { if alHas(tmeths, alHead(keys)) { return xalModStrListToMap(alGet(tmeths, alHead(keys)), exps) }; return exps }(),
		)
	}
}

// Verifies that every symbol listed in a module's `(export ...)` clauses is actually defined in that module.
func xalModVerifyExports(exps any, defmap any, mname any, acc any) any {
	if (exps == nil) {
		return alCons(true, acc)
	} else {
		e := alHead(exps)
		if (!(alHas(defmap, e))) {
			return alCons(nil, alCat("Module error: exported symbol ", e, " is not defined in module ", mname))
		} else {
			return xalModVerifyExports(alTail(exps), defmap, mname, alPut(acc, e, true))
		}
	}
}

// Module record in modmap: (vec expmap defmap typmap adtset imps)
func xalModCollectLoop(forms any, topSymTmap any, modmap any, modOrder any, topdefs any, toptypes any, topadt any) any {
	if (forms == nil) {
		return alCons(true, []any{modmap, reverse(modOrder), topdefs, toptypes, topadt})
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				if ((!alTruthy(xalProperListP(f))) ||
					(!pairp(alTail(f))) ||
					(!symbolp(alHead(alTail(f)))) ||
					(alHead(alTail(f)) == nil) ||
					alEq(alHead(alTail(f)), true)) {
					return alCons(nil, "Module error: expected (module name ...)")
				} else {
					mname := stringDowncase(alStr(alHead(alTail(f))))
					if (!alTruthy(xalModValidNameP(mname))) {
						return alCons(nil, alCat("Module error: invalid module name ", alStr(alHead(alTail(f)))))
					} else if alHas(modmap, mname) {
						return alCons(nil, alCat("Module error: duplicate module ", mname))
					} else {
						body := alTail(alTail(f))
						bodyTmap := xalModCollectBodyTnames(body, topSymTmap)
						return xalLetOk(
							(sc(xalModScanBody(body, mname, bodyTmap, nil, map[any]any{}, map[any]any{}, map[any]any{}, nil)))(),
							func() any {
								exps := alAt(sc, 0)
								defmap := alAt(sc, 1)
								typmap := alAt(sc, 2)
								adtset := alAt(sc, 3)
								imps := alAt(sc, 4)
								return xalLetOk(
									(vr0(xalModVerifyExports(exps, defmap, mname, map[any]any{})))(),
									func() any {
										tmeths := xalModTraitMethodsMap(body, map[any]any{})
										vr := xalModAddTraitExports(mapKeys(vr0), tmeths, vr0)
										mrec := []any{vr, defmap, typmap, adtset, imps}
										return xalModCollectLoop(
											alTail(forms),
											topSymTmap,
											alPut(modmap, mname, mrec),
											alCons(mname, modOrder),
											topdefs,
											toptypes,
											topadt,
										)
									}(),
								)
							}(),
						)
					}
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
					return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
				} else if (alTruthy(xalModWhereDefP(f)) || alTruthy(xalModConstrainedDefP(f))) {
					return xalLetOk(
						(nr(xalModCheckNoSlashSym(alHead(alHead(alTail(f))), hn)))(),
						xalModCollectLoop(
							alTail(forms),
							topSymTmap,
							modmap,
							modOrder,
							alPut(topdefs, nr, true),
							toptypes,
							topadt,
						),
					)
				} else {
					return xalLetOk(
						hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(nr(xalModCheckNoSlashSym(alAt(hr, 0), hn))),
						xalModCollectLoop(
							alTail(forms),
							topSymTmap,
							modmap,
							modOrder,
							alPut(topdefs, nr, true),
							toptypes,
							topadt,
						),
					)
				}
			} else if alEqual(hn, "defvar") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
					return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
				} else {
					return xalLetOk(
						(nr(xalModCheckNoSlashSym(alHead(alTail(f)), hn)))(),
						xalModCollectLoop(
							alTail(forms),
							topSymTmap,
							modmap,
							modOrder,
							alPut(topdefs, nr, true),
							toptypes,
							topadt,
						),
					)
				}
			} else if alEqual(hn, "type") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 3))) {
					return alCons(nil, "Type error: malformed type alias")
				} else {
					return xalLetOk(
						hr(xalParseTypeAliasHeaderChecked(alHead(alTail(f))))(aname(xalModCheckNoSlashSym(alAt(hr, 0), "type alias"))),
						xalModCollectLoop(
							alTail(forms),
							topSymTmap,
							modmap,
							modOrder,
							topdefs,
							alPut(toptypes, aname, xalTmapEntryFromParams(alAt(hr, 1))),
							topadt,
						),
					)
				}
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				if (!(alTruthy(xalProperListP(f)) && pairp(alTail(f)))) {
					return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
				} else {
					hdr := xalParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
					} else {
						return xalLetOk(
							(sr(xalModCheckNoSlashSym(alAt(hdr, 0), "struct")))(),
							xalModCollectLoop(
								alTail(forms),
								topSymTmap,
								modmap,
								modOrder,
								topdefs,
								alPut(toptypes, sr, xalTmapEntryFromParams(alAt(hdr, 1))),
								topadt,
							),
						)
					}
				}
			} else if alEqual(hn, "data") {
				if (!(alTruthy(xalProperListP(f)) && pairp(alTail(f)))) {
					return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
				} else {
					hdr := xalParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
					} else {
						return xalLetOk(
							(tr(xalModCheckNoSlashSym(alAt(hdr, 0), "data")))(vr(xalModAddDataVars(tr, alTail(alTail(f)), topdefs, topadt, ""))),
							xalModCollectLoop(
								alTail(forms),
								topSymTmap,
								modmap,
								modOrder,
								alHead(vr),
								alPut(toptypes, tr, xalTmapEntryFromParams(alAt(hdr, 1))),
								alTail(vr),
							),
						)
					}
				}
			} else {
				return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
			}
		} else {
			return xalModCollectLoop(alTail(forms), topSymTmap, modmap, modOrder, topdefs, toptypes, topadt)
		}
	}
}

// Formats a circular module import path (`a -> b -> a`) from the DFS active stack for error reporting.
func xalModFmtCycleLoop(active any, target any, acc any) any {
	if (active == nil) {
		return xalJoin(alCons(target, acc), " -> ")
	} else {
		m := alHead(active)
		if alEqual(m, target) {
			return xalJoin(alCons(m, acc), " -> ")
		} else {
			return xalModFmtCycleLoop(alTail(active), target, alCons(m, acc))
		}
	}
}

// Pushes known imported module names onto the cycle-detection DFS stack.
func xalModPushCycleDeps(imps any, modmap any, stk any) any {
	if (imps == nil) {
		return stk
	} else {
		imp := alHead(imps)
		if alHas(modmap, imp) {
			return xalModPushCycleDeps(alTail(imps), modmap, alCons(alCons(alSym("visit"), imp), stk))
		} else {
			return xalModPushCycleDeps(alTail(imps), modmap, stk)
		}
	}
}

// Tail-recursive 3-color DFS over module imports that fails closed on circular module dependencies.
func xalModCycleDfsLoop(stk any, visiting any, active any, visited any, modmap any) any {
	if (stk == nil) {
		return alCons(true, nil)
	} else {
		fr := alHead(stk)
		rem := alTail(stk)
		tag := alHead(fr)
		mname := alTail(fr)
		if alEq(tag, alSym("finish")) {
			return xalModCycleDfsLoop(
				rem,
				alDel(visiting, mname),
				alTail(active),
				alPut(visited, mname, true),
				modmap,
			)
		} else if alHas(visited, mname) {
			return xalModCycleDfsLoop(rem, visiting, active, visited, modmap)
		} else if alHas(visiting, mname) {
			return alCons(nil, alCat("Module error: circular import detected: ", xalModFmtCycleLoop(active, mname, []any{mname})))
		} else {
			imps := alAt(alGet(modmap, mname), 4)
			st1 := alCons(alCons(alSym("finish"), mname), rem)
			st2 := xalModPushCycleDeps(reverse(imps), modmap, st1)
			return xalModCycleDfsLoop(st2, alPut(visiting, mname, true), alCons(mname, active), visited, modmap)
		}
	}
}

// Builds the initial DFS worklist of `(visit . mod-name)` frames in module declaration order.
func xalModInitCycleStk(modOrder any, acc any) any {
	if (modOrder == nil) {
		return reverse(acc)
	} else {
		return xalModInitCycleStk(alTail(modOrder), alCons(alCons(alSym("visit"), alHead(modOrder)), acc))
	}
}

// Checks the entire module dependency graph for circular imports before flattening.
func xalModCheckCycles(modOrder any, modmap any) any {
	return xalModCycleDfsLoop(xalModInitCycleStk(modOrder, nil), map[any]any{}, nil, map[any]any{}, modmap)
}

// Validates every symbol in an `(import mod :only (...))` list against the target module's export map.
func xalModParseOnlyList(syms any, tname any, expmap any, onlyset any) any {
	if (syms == nil) {
		return alCons(true, onlyset)
	} else {
		return xalLetOk(
			(s(xalModCheckNoSlashSym(alHead(syms), alCat(":only import of ", tname))))(),
			func() any { if (!(alHas(expmap, s))) { return alCons(nil, alCat("Module error: symbol ", s, " is not exported by module ", tname)) }; return xalModParseOnlyList(alTail(syms), tname, expmap, alPut(onlyset, s, true)) }(),
		)
	}
}

// Parses `:as` alias and `:only` filter options on an `(import ...)` declaration, rejecting duplicates/unknowns.
func xalModParseImpOpts(opts any, tname any, expmap any, alias any, onlyset any, hasonly any) any {
	if (opts == nil) {
		return alCons(true, []any{alias, onlyset, hasonly})
	} else {
		kw := alHead(opts)
		if (!symbolp(kw)) {
			return alCons(nil, alCat("Module error: invalid import option in import of ", tname))
		} else {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				if (!(alias == nil)) {
					return alCons(nil, alCat("Module error: duplicate :as option in import of ", tname))
				} else if ((!pairp(alTail(opts))) ||
					(!symbolp(alHead(alTail(opts)))) ||
					(alHead(alTail(opts)) == nil) ||
					alEq(alHead(alTail(opts)), true)) {
					return alCons(nil, alCat("Module error: invalid :as option in import of ", tname))
				} else {
					al := stringDowncase(alStr(alHead(alTail(opts))))
					if (!alTruthy(xalModValidSegP(al))) {
						return alCons(nil, alCat("Module error: invalid import alias ", alStr(alHead(alTail(opts)))))
					} else {
						return xalModParseImpOpts(alTail(alTail(opts)), tname, expmap, al, onlyset, hasonly)
					}
				}
			} else if alEqual(ks, ":only") {
				if (alTruthy(hasonly) ||
					(!pairp(alTail(opts))) ||
					(!alTruthy(xalProperListP(alHead(alTail(opts)))))) {
					return alCons(nil, alCat("Module error: invalid :only option in import of ", tname))
				} else {
					return xalLetOk(
						(xalModParseOnlyList(alHead(alTail(opts)), tname, expmap, map[any]any{}))(),
						xalModParseImpOpts(alTail(alTail(opts)), tname, expmap, alias, or, true),
					)
				}
			} else {
				return alCons(nil, alCat("Module error: unknown import option ", ks))
			}
		}
	}
}

// Binds unqualified imported names in scope while rejecting conflicts with local defs or other imports.
func xalModBindUnqualKeys(keys any, tname any, curmod any, localdefs any, unqual any) any {
	if (keys == nil) {
		return alCons(true, unqual)
	} else {
		k := alHead(keys)
		if ((!(curmod == nil)) && alHas(localdefs, k)) {
			return alCons(nil, alCat("Module error: ambiguous import of ", k, " conflicts with local definition in ", curmod))
		} else {
			prev := alGet(unqual, k)
			nq := alCat(tname, "/", k)
			if ((!(prev == nil)) && (!(alEqual(alTail(prev), nq)))) {
				return alCons(nil, alCat("Module error: ambiguous unqualified import of ", k, " from ", alHead(prev), " and ", tname))
			} else {
				return xalModBindUnqualKeys(
					alTail(keys),
					tname,
					curmod,
					localdefs,
					alPut(unqual, k, alCons(tname, nq)),
				)
			}
		}
	}
}

// Validates an `(import ...)` form (self-import, unknown module, alias clash) and updates unqualified/alias maps.
func xalModProcessImport(impform any, curmod any, localdefs any, unqual any, aliases any, modmap any) any {
	if ((!alTruthy(xalProperListP(impform))) ||
		(!pairp(alTail(impform))) ||
		(!symbolp(alHead(alTail(impform)))) ||
		(alHead(alTail(impform)) == nil) ||
		alEq(alHead(alTail(impform)), true)) {
		return alCons(nil, "Module error: invalid import declaration")
	} else {
		tname := stringDowncase(alStr(alHead(alTail(impform))))
		if (!alTruthy(xalModValidNameP(tname))) {
			return alCons(nil, alCat("Module error: invalid module name ", alStr(alHead(alTail(impform)))))
		} else if ((!(curmod == nil)) && alEqual(tname, curmod)) {
			return alCons(nil, alCat("Module error: module cannot import itself: ", curmod))
		} else if (!(alHas(modmap, tname))) {
			return alCons(nil, alCat("Module error: unknown module ", tname))
		} else {
			mrec := alGet(modmap, tname)
			expmap := alAt(mrec, 0)
			return xalLetOk(
				(op(xalModParseImpOpts(alTail(alTail(impform)), tname, expmap, nil, map[any]any{}, nil)))(),
				func() any {
					alias := alAt(op, 0)
					onlyset := alAt(op, 1)
					hasonly := alAt(op, 2)
					allowed := func() any { if alTruthy(hasonly) { return onlyset }; return expmap }()
					qallowed := func() any { if (alias == nil) { return expmap }; return allowed }()
					apfx := func() any { if (alias == nil) { return tname }; return alias }()
					aprev := alGet(aliases, apfx)
					if ((!(aprev == nil)) && (!(alEqual(alAt(aprev, 0), tname)))) {
						return alCons(nil, alCat("Module error: duplicate import alias ", apfx))
					} else {
						naliases := alPut(aliases, apfx, []any{tname, qallowed, expmap})
						if (alias == nil) {
							return xalLetOk(
								(ur(xalModBindUnqualKeys(mapKeys(allowed), tname, curmod, localdefs, unqual)))(),
								alCons(true, alCons(ur, naliases)),
							)
						} else {
							return alCons(true, alCons(unqual, naliases))
						}
					}
				}(),
			)
		}
	}
}

// env = (vec curmod defmap typmap adtset unqual aliases modmap tpset toptypes)
// Returns the generic arity of an exported type in a target module, or nil if absent or unexported.
func xalModTypeArityInMod(tmod any, nm any, modmap any) any {
	if (!(alHas(modmap, tmod))) {
		return nil
	} else {
		mrec := alGet(modmap, tmod)
		expmap := alAt(mrec, 0)
		typmap := alAt(mrec, 2)
		if (alHas(expmap, nm) && alHas(typmap, nm)) {
			return alGet(typmap, nm)
		} else {
			return nil
		}
	}
}

// Tests whether a name is an exported `struct` or `data` type of a given module.
func xalModIsExportedTypeP(tmod any, nm any, modmap any) any {
	return (!(xalModTypeArityInMod(tmod, nm, modmap) == nil))
}

// Tests whether a symbol name is recorded as a nullary ADT constructor in an `adtset` map.
func xalModIsNullaryAdtP(nm any, adtset any) any {
	return ((!(adtset == nil)) && alHas(adtset, nm) && alEq(alGet(adtset, nm), alSym("nullary")))
}

// Checks whether an unqualified match-pattern symbol resolves to a local or imported nullary ADT constructor.
func xalModIsAdtCtorP(nm any, unqual any, env any) any {
	curmod := alAt(env, 0)
	adtset := alAt(env, 3)
	modmap := alAt(env, 6)
	if ((!(curmod == nil)) && alTruthy(xalModIsNullaryAdtP(nm, adtset))) {
		return true
	} else if ((unqual == nil) || (!(alHas(unqual, nm)))) {
		return nil
	} else {
		tmod := alHead(alGet(unqual, nm))
		if (!(alHas(modmap, tmod))) {
			return nil
		} else {
			mrec := alGet(modmap, tmod)
			return alAnd(alHas(alAt(mrec, 0), nm), func() any { return xalModIsNullaryAdtP(nm, alAt(mrec, 3)) })
		}
	}
}

// Rewrites a value or type symbol to its canonical `mod/name` form, enforcing export/import visibility rules.
func xalModRwSym(s any, lex any, istype any, env any) any {
	if ((!symbolp(s)) || (s == nil) || alEq(s, true)) {
		return alCons(true, s)
	} else {
		nm := stringDowncase(alStr(s))
		if (alEqual(nm, "/") || alEqual(nm, "fx/") || alEqual(nm, "f64/")) {
			return alCons(true, s)
		} else if ((!(lex == nil)) && alHas(lex, nm)) {
			return alCons(true, s)
		} else {
			curmod := alAt(env, 0)
			defmap := alAt(env, 1)
			typmap := alAt(env, 2)
			unqual := alAt(env, 4)
			aliases := alAt(env, 5)
			modmap := alAt(env, 6)
			sl := xalLastSlashLoop(nm, 0, -1)
			if (sl >= 0) {
				pfx := alSub(nm, 0, sl)
				mem := alSub(nm, alWrap((sl + 1)), alLen(nm))
				if ((alLen(pfx) == 0) || (alLen(mem) == 0)) {
					return alCons(nil, alCat("Module error: invalid qualified symbol ", nm))
				} else if (!(alHas(aliases, pfx))) {
					if (!(alHas(modmap, pfx))) {
						return alCons(nil, alCat("Module error: undefined alias ", pfx, " in ", nm))
					} else {
						expmap := alAt(alGet(modmap, pfx), 0)
						if (!(alHas(expmap, mem))) {
							return alCons(nil, alCat("Module error: symbol ", mem, " is not exported by module ", pfx))
						} else {
							return alCons(nil, alCat("Module error: module ", pfx, " is not imported for ", nm))
						}
					}
				} else {
					arec := alGet(aliases, pfx)
					tm := alAt(arec, 0)
					impAllowed := alAt(arec, 1)
					expAllowed := alAt(arec, 2)
					if (!(alHas(expAllowed, mem))) {
						return alCons(nil, alCat("Module error: symbol ", mem, " is not exported by module ", tm))
					} else if (!(alHas(impAllowed, mem))) {
						return alCons(nil, alCat("Module error: symbol ", mem, " is not imported from module ", tm))
					} else {
						return alCons(true, alSym(alCat(tm, "/", mem)))
					}
				}
			} else if alTruthy(istype) {
				if ((!(curmod == nil)) && (!(typmap == nil)) && alHas(typmap, nm)) {
					return alCons(true, alSym(alCat(curmod, "/", nm)))
				} else if ((!(unqual == nil)) && alHas(unqual, nm)) {
					uhit := alGet(unqual, nm)
					if alTruthy(xalModIsExportedTypeP(alHead(uhit), nm, modmap)) {
						return alCons(true, alSym(alTail(uhit)))
					} else {
						return alCons(true, s)
					}
				} else {
					return alCons(true, s)
				}
			} else if ((!(curmod == nil)) && (!(defmap == nil)) && alHas(defmap, nm)) {
				return alCons(true, alSym(alCat(curmod, "/", nm)))
			} else if ((!(unqual == nil)) && alHas(unqual, nm)) {
				return alCons(true, alSym(alTail(alGet(unqual, nm))))
			} else {
				return alCons(true, s)
			}
		}
	}
}

// Adds unqualified imported exported types and their generic arities to the active type-arity map.
func xalModCollectTypsUnqual(ks any, unqual any, modmap any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		k := alHead(ks)
		tmod := alHead(alGet(unqual, k))
		ar := xalModTypeArityInMod(tmod, k, modmap)
		return xalModCollectTypsUnqual(
			alTail(ks),
			unqual,
			modmap,
			func() any { if (ar == nil) { return acc }; return alPut(acc, k, ar) }(),
		)
	}
}

// Combines top-level types, current-module types, and unqualified imported types into a unified type-arity map.
func xalModAllTypesEnv(env any) any {
	typmap := alAt(env, 2)
	unqual := alAt(env, 4)
	modmap := alAt(env, 6)
	toptypes := alAt(env, 8)
	base0 := func() any { if (toptypes == nil) { return map[any]any{} }; return toptypes }()
	base1 := func() any { if (typmap == nil) { return base0 }; return xalModMergeMaps(base0, mapKeys(typmap), typmap) }()
	return xalModCollectTypsUnqual(
		func() any { if (unqual == nil) { return nil }; return mapKeys(unqual) }(),
		unqual,
		modmap,
		base1,
	)
}

// Converts a string-keyed type-arity map into a symbol-keyed map for `xal-defstruct-raw-fields-with`.
func xalModToSymTmap(keys any, m any, acc any) any {
	if (keys == nil) {
		return acc
	} else {
		k := alHead(keys)
		return xalModToSymTmap(alTail(keys), m, alPut(acc, alSym(k), alGet(m, k)))
	}
}

// Resolves the generic arity of a local, unqualified-imported, top-level, or alias-qualified type symbol.
func xalModTypeAritySym(t0 any, env any) any {
	if ((!symbolp(t0)) || (t0 == nil) || alEq(t0, true)) {
		return nil
	} else {
		nm := stringDowncase(alStr(t0))
		sl := xalLastSlashLoop(nm, 0, -1)
		modmap := alAt(env, 6)
		if (sl >= 0) {
			pfx := alSub(nm, 0, sl)
			mem := alSub(nm, alWrap((sl + 1)), alLen(nm))
			aliases := alAt(env, 5)
			if ((alLen(pfx) > 0) && (alLen(mem) > 0) && (!(aliases == nil)) && alHas(aliases, pfx)) {
				arec := alGet(aliases, pfx)
				tm := alAt(arec, 0)
				if alHas(alAt(arec, 1), mem) {
					return xalModTypeArityInMod(tm, mem, modmap)
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else {
			tpset := alAt(env, 7)
			typmap := alAt(env, 2)
			unqual := alAt(env, 4)
			toptypes := alAt(env, 8)
			if ((!(tpset == nil)) && alHas(tpset, nm)) {
				return 0
			} else if ((!(typmap == nil)) && alHas(typmap, nm)) {
				return alGet(typmap, nm)
			} else if ((!(unqual == nil)) && alHas(unqual, nm)) {
				return xalModTypeArityInMod(alHead(alGet(unqual, nm)), nm, modmap)
			} else if ((!(toptypes == nil)) && alHas(toptypes, nm)) {
				return alGet(toptypes, nm)
			} else {
				return nil
			}
		}
	}
}

// Validates a list of type arguments against the module flattener's visibility environment.
func xalModTypeExprListP(xs any, env any, allowBang any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) && alTruthy(xalModTypeExprPWith(alHead(xs), env, allowBang, true))) {
		return xalModTypeExprListP(alTail(xs), env, allowBang)
	} else {
		return nil
	}
}

// Validates union `(or T1 T2 ...)` members in module-flattening visibility: forbids `!unique` and all-nil unions.
func xalModOrMemberListP(xs any, env any, hasNonNil any) any {
	if (xs == nil) {
		return hasNonNil
	} else if (!pairp(xs)) {
		return nil
	} else if (alHead(xs) == nil) {
		return xalModOrMemberListP(alTail(xs), env, hasNonNil)
	} else if alTruthy(xalModTypeExprPWith(alHead(xs), env, nil, true)) {
		return xalModOrMemberListP(alTail(xs), env, true)
	} else {
		return nil
	}
}

// Validates positional type and effect arguments in module-flattening visibility against a declaration's param-kind list.
// local
func xalModCheckTypeAppArgsP(args any, kinds any, env any) any {
	if ((args == nil) && (kinds == nil)) {
		return true
	} else if ((args == nil) || (kinds == nil) || (!pairp(args)) || (!pairp(kinds))) {
		return nil
	} else if alEq(alHead(kinds), alSym("eff")) {
		if alTruthy(xalFnEffSpecShapeP(alHead(args))) {
			return xalModCheckTypeAppArgsP(alTail(args), alTail(kinds), env)
		} else {
			return nil
		}
	} else if alTruthy(xalModTypeExprPWith(alHead(args), env, nil, true)) {
		return xalModCheckTypeAppArgsP(alTail(args), alTail(kinds), env)
	} else {
		return nil
	}
}

// Recognizes built-in and module-visible user type expressions while enforcing `!` and type-arg placement rules.
func xalModTypeExprPWith(expr any, env any, allowBang any, inArg any) any {
	if (expr == nil) {
		return (inArg == nil)
	} else if symbolp(expr) {
		if (alEq(expr, true) || alEq(expr, alSym("_"))) {
			return (inArg == nil)
		} else if alTruthy(xalSymBangP(expr)) {
			return alAnd(allowBang, func() any { return xalKnownTypeSymP(expr) })
		} else {
			ar := xalModTypeAritySym(expr, env)
			return alOr(xalKnownTypeSymP(expr), func() any { return xalTmapEntryIsZeroP(ar) })
		}
	} else if (pairp(expr) &&
		alTruthy(xalProperListP(expr)) &&
		symbolp(alHead(expr)) &&
		(!(alHead(expr) == nil)) &&
		(!(alTruthy(xalnTagP(expr, true))))) {
		hd := alHead(expr)
		args := alTail(expr)
		hasBang := xalSymBangP(hd)
		s := xalUnbangTypeStr(hd)
		n := xalProperListLen(args)
		if alTruthy(hasBang) {
			return alAnd(
				allowBang,
				func() any {
					return func() any {
						if alEqual(s, "vec") {
							if (n == 1) {
								return xalModTypeExprPWith(alHead(args), env, nil, true)
							} else if (n == 2) {
								return alAnd(
									xalModTypeExprPWith(alHead(args), env, nil, true),
									func() any {
										return xalT21cLenSlotKP(alHead(alTail(args)))
									},
								)
							} else {
								return nil
							}
						} else if alTruthy(xalPackedVecBaseP(s)) {
							return alAnd((n == 1), func() any { return xalT21cLenSlotKP(alHead(args)) })
						} else if alEqual(s, "map") {
							return alAnd((n == 2), func() any { return xalModTypeExprListP(args, env, nil) })
						} else {
							return nil
						}
					}()
				},
			)
		} else if alEqual(s, "vec") {
			if (n == 1) {
				return xalModTypeExprPWith(alHead(args), env, nil, true)
			} else if (n == 2) {
				return alAnd(
					xalModTypeExprPWith(alHead(args), env, nil, true),
					func() any {
						return xalT21cLenSlotKP(alHead(alTail(args)))
					},
				)
			} else {
				return nil
			}
		} else if alTruthy(xalPackedVecBaseP(s)) {
			return alAnd((n == 1), func() any { return xalT21cLenSlotKP(alHead(args)) })
		} else if (alEqual(s, "list") ||
			alEqual(s, "pvec") ||
			alEqual(s, "?") ||
			alEqual(s, "future") ||
			alEqual(s, "pid")) {
			return alAnd((n == 1), func() any { return xalModTypeExprPWith(alHead(args), env, nil, true) })
		} else if alEqual(s, "or") {
			return alAnd((n >= 2), func() any { return xalModOrMemberListP(args, env, nil) })
		} else if (alEqual(s, "map") || alEqual(s, "pair")) {
			return alAnd((n == 2), func() any { return xalModTypeExprListP(args, env, nil) })
		} else if alEqual(s, "tuple") {
			return alAnd((n >= 1), func() any { return xalModTypeExprListP(args, env, nil) })
		} else if alEqual(s, "values") {
			return alAnd(
				(inArg == nil),
				func() any {
					return alAnd((n >= 1), func() any { return xalModTypeExprListP(args, env, nil) })
				},
			)
		} else if alEqual(s, "struct") {
			return alAnd(
				(n == 1),
				func() any {
					return alAnd(
						symbolp(alHead(args)),
						func() any {
							return alAnd(
								(!(alHead(args) == nil)),
								func() any {
									return alAnd(
										(!(alEq(alHead(args), true))),
										func() any {
											return alAnd(
												(!alTruthy(xalKnownTypeSymP(alHead(args)))),
												func() any {
													return xalTmapEntryIsZeroP(xalModTypeAritySym(alHead(args), env))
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
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			return alAnd(
				((n == 2) || (n == 3)),
				func() any {
					return alAnd(
						xalProperListP(alHead(args)),
						func() any {
							return alAnd(
								xalModTypeExprListP(alHead(args), env, nil),
								func() any {
									return alAnd(
										xalModTypeExprPWith(alHead(alTail(args)), env, nil, true),
										func() any {
											return alOr((n == 2), func() any { return xalFnEffSpecShapeP(nth(2, args)) })
										},
									)
								},
							)
						},
					)
				},
			)
		} else {
			ar := xalModTypeAritySym(hd, env)
			return alAnd(
				pairp(ar),
				func() any {
					return alAnd((n == xalProperListLen(ar)), func() any { return xalModCheckTypeAppArgsP(args, ar, env) })
				},
			)
		}
	} else {
		return nil
	}
}

// Tail-recursive type rewriter: returns (cons t new-type) or (cons nil err)
// CPS helper initiating tail-recursive rewriting over a list of type-expression components.
func xalModRwTypeList(xs any, tpset any, env any, kstk any) any {
	if (xs == nil) {
		return xalModRwTypeCont(alCons(true, nil), tpset, env, kstk)
	} else {
		return xalModRwTypeEval(alHead(xs), tpset, env, alCons([]any{nil, alTail(xs)}, kstk))
	}
}

// CPS evaluator rewriting type symbols in a type expression while leaving `!`-prefixed linear types intact.
func xalModRwTypeEval(texpr any, tpset any, env any, kstk any) any {
	if symbolp(texpr) {
		if ((texpr == nil) || alEq(texpr, true)) {
			return xalModRwTypeCont(alCons(true, texpr), tpset, env, kstk)
		} else {
			s := alStr(texpr)
			if (((alLen(s) > 0) && (alAt(s, 0) == 33)) || alEqual(stringDowncase(s), "dyn") || alEqual(s, "=")) {
				return xalModRwTypeCont(alCons(true, texpr), tpset, env, kstk)
			} else {
				return xalModRwTypeCont(xalModRwSym(texpr, tpset, true, env), tpset, env, kstk)
			}
		}
	} else if alTruthy(xalT21DynTypeP(texpr)) {
		return xalModRwTypeCont(xalT21RwDynType(texpr, tpset, env), tpset, env, kstk)
	} else if (pairp(texpr) && alTruthy(xalProperListP(texpr))) {
		return xalModRwTypeList(texpr, tpset, env, kstk)
	} else {
		return xalModRwTypeCont(alCons(true, texpr), tpset, env, kstk)
	}
}

// CPS continuation reconstructing rewritten compound type lists without recursion depth limits.
func xalModRwTypeCont(res any, tpset any, env any, kstk any) any {
	if (alHead(res) == nil) {
		return res
	} else if (kstk == nil) {
		return res
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		ndone := alCons(alTail(res), alAt(fr, 0))
		todo := alAt(fr, 1)
		if (todo == nil) {
			return xalModRwTypeCont(alCons(true, reverse(ndone)), tpset, env, rem)
		} else {
			return xalModRwTypeEval(alHead(todo), tpset, env, alCons([]any{ndone, alTail(todo)}, rem))
		}
	}
}

// Rewrites all module-local and imported type names inside a type expression into qualified `mod/type` symbols.
func xalModRwType(texpr any, tpset any, env any) any {
	effTp := func() any { if (tpset == nil) { return alAt(env, 7) }; return tpset }()
	return xalModRwTypeEval(texpr, effTp, env, nil)
}

// Tail-recursive match-pattern rewriter: returns (cons t (cons new-pat pvars)) or (cons nil err)
func xalModPatEval(pat any, headp any, env any, pvars any, kstk any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || stringp(pat)) {
		return xalModPatCont(alCons(true, pat), pvars, env, kstk)
	} else if symbolp(pat) {
		sn := stringDowncase(alStr(pat))
		if alEqual(sn, "_") {
			return xalModPatCont(alCons(true, pat), pvars, env, kstk)
		} else if alTruthy(headp) {
			return xalModPatCont(xalModRwSym(pat, nil, nil, env), pvars, env, kstk)
		} else if ((xalLastSlashLoop(sn, 0, -1) >= 0) || alTruthy(xalModIsAdtCtorP(sn, alAt(env, 4), env))) {
			return xalModPatCont(xalModRwSym(pat, nil, nil, env), pvars, env, kstk)
		} else {
			return xalModPatCont(alCons(true, pat), alPut(pvars, sn, true), env, kstk)
		}
	} else if ((!pairp(pat)) || (!alTruthy(xalProperListP(pat)))) {
		return xalModPatCont(alCons(true, pat), pvars, env, kstk)
	} else {
		hd := alHead(pat)
		if ((!symbolp(hd)) || (hd == nil) || alEq(hd, true)) {
			return xalModPatCont(alCons(true, pat), pvars, env, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xalModPatCont(alCons(true, pat), pvars, env, kstk)
			} else {
				return xalLetOk(
					(hdr(func() any { if (alEqual(hn, "cons") || alEqual(hn, "vec") || alEqual(hn, "list") || alEqual(hn, "or")) { return alCons(true, hd) }; return xalModRwSym(hd, nil, nil, env) }()))(),
					xalModPatList(alTail(pat), env, pvars, alCons([]any{0, hdr, nil}, kstk)),
				)
			}
		}
	}
}

// CPS helper rewriting sub-patterns of a compound `match` pattern while collecting bound pattern vars.
func xalModPatList(xs any, env any, pvars any, kstk any) any {
	if (xs == nil) {
		return xalModPatCont(alCons(true, nil), pvars, env, kstk)
	} else {
		return xalModPatEval(alHead(xs), nil, env, pvars, alCons([]any{1, nil, alTail(xs)}, kstk))
	}
}

// CPS continuation reassembling rewritten `match` patterns and threading collected pattern variables.
func xalModPatCont(res any, pvars any, env any, kstk any) any {
	if (alHead(res) == nil) {
		return res
	} else if (kstk == nil) {
		return alCons(true, alCons(alTail(res), pvars))
	} else {
		fr := alHead(kstk)
		rem := alTail(kstk)
		tag := alAt(fr, 0)
		if (tag == 0) {
			return xalModPatCont(alCons(true, alCons(alAt(fr, 1), alTail(res))), pvars, env, rem)
		} else {
			ndone := alCons(alTail(res), alAt(fr, 1))
			todo := alAt(fr, 2)
			if (todo == nil) {
				return xalModPatCont(alCons(true, reverse(ndone)), pvars, env, rem)
			} else {
				return xalModPatEval(alHead(todo), nil, env, pvars, alCons([]any{1, ndone, alTail(todo)}, rem))
			}
		}
	}
}

// Rewrites type annotations on typed `bind`/`mv-let` binders `(x T)` while preserving bare variable symbols.
func xalModRwMvBinders(bnds any, tpset any, env any, acc any) any {
	if (bnds == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(bnds)
		if (pairp(b) && alTruthy(xalProperListP(b)) && (xalProperListLen(b) == 2) && symbolp(alHead(b))) {
			return xalLetOk(
				(tr(xalModRwType(alHead(alTail(b)), tpset, env)))(),
				xalModRwMvBinders(alTail(bnds), tpset, env, alCons([]any{alHead(b), tr}, acc)),
			)
		} else {
			return xalModRwMvBinders(alTail(bnds), tpset, env, alCons(b, acc))
		}
	}
}

// Rewrites any type annotation on a `let`/`let*` binding LHS `(x ty)` without qualifying the bound variable name.
func xalModRwBndPair(b any, tpset any, env any) any {
	if (!pairp(b)) {
		return alCons(true, b)
	} else {
		lhs := alHead(b)
		if (pairp(lhs) &&
			alTruthy(xalProperListP(lhs)) &&
			pairp(alTail(lhs)) &&
			(alTail(alTail(lhs)) == nil)) {
			return xalLetOk(
				(tr(xalModRwType(alHead(alTail(lhs)), tpset, env)))(),
				alCons(true, []any{alHead(lhs), tr}),
			)
		} else {
			return alCons(true, lhs)
		}
	}
}

// Extracts the lowercased bound variable name from a bare or typed `let` binding LHS.
func xalModBndVarName(lhs any) any {
	s := func() any { if pairp(lhs) { return alHead(lhs) }; return lhs }()
	if (symbolp(s) && (!(s == nil)) && (!(alEq(s, true)))) {
		return stringDowncase(alStr(s))
	} else {
		return nil
	}
}

// Adds all variable names from a parallel `let` binding list into the lexical-shadowing map.
func xalModAddBndsLex(bnds any, lex any) any {
	if (bnds == nil) {
		return lex
	} else {
		b := alHead(bnds)
		vn := func() any { if pairp(b) { return xalModBndVarName(alHead(b)) }; return nil }()
		return xalModAddBndsLex(
			alTail(bnds),
			func() any { if (vn == nil) { return lex }; return alPut(lex, vn, true) }(),
		)
	}
}

// Rewrites parameter type annotations and refinement predicates in a function or lambda parameter list.
func xalModRwParamsLoop(ps any, lex any, env any, acc any) any {
	if (ps == nil) {
		return alCons(true, alCons(reverse(acc), lex))
	} else if (!pairp(ps)) {
		return alCons(nil, "Module error: malformed parameter list")
	} else {
		p := alHead(ps)
		if symbolp(p) {
			return xalModRwParamsLoop(alTail(ps), lex, env, alCons(p, acc))
		} else if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 2)) {
			return xalLetOk(
				(tr(xalModRwType(alHead(alTail(p)), nil, env)))(),
				xalModRwParamsLoop(alTail(ps), lex, env, alCons([]any{alHead(p), tr}, acc)),
			)
		} else if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 3)) {
			return xalLetOk(
				(tr(xalModRwType(alHead(alTail(p)), nil, env)))(pr(xalModRwExprEval(nth(2, p), lex, env, nil))),
				xalModRwParamsLoop(alTail(ps), lex, env, alCons([]any{alHead(p), tr, pr}, acc)),
			)
		} else {
			return xalModRwParamsLoop(alTail(ps), lex, env, alCons(p, acc))
		}
	}
}

// Extends lexical scope with parameter names before rewriting their type annotations and refinement clauses.
func xalModRwParams(ps any, lex any, env any) any {
	nlex := func() any {
		if alTruthy(xalProperListP(ps)) {
			return xalModSymListToStrMap(ps, func() any { if (lex == nil) { return map[any]any{} }; return lex }())
		} else if (lex == nil) {
			return map[any]any{}
		} else {
			return lex
		}
	}()
	return xalModRwParamsLoop(ps, nlex, env, nil)
}

// Tail-recursive expression rewriter: returns (cons t new-expr) or (cons nil err)
// CPS helper rewriting a list of expressions under a shared lexical environment.
func xalModRwExprList(xs any, lex any, env any, kstk any) any {
	if (xs == nil) {
		return xalModRwExprCont(alCons(true, nil), lex, env, kstk)
	} else {
		return xalModRwExprEval(alHead(xs), lex, env, alCons([]any{0, nil, alTail(xs), lex}, kstk))
	}
}

// CPS helper rewriting each `cond` clause's test and body expressions in sequence.
func xalModRwCondStep(cls any, ndone any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xalModRwExprCont(alCons(true, reverse(ndone)), lex, env, kstk)
	} else {
		cl0 := alHead(cls)
		if (pairp(cl0) && alTruthy(xalProperListP(cl0))) {
			return xalModRwExprList(cl0, lex, env, alCons([]any{5, ndone, alTail(cls), lex}, kstk))
		} else {
			return alCons(nil, "Module error: malformed cond clause")
		}
	}
}

// CPS helper rewriting `case` clause bodies while leaving quoted datum key lists untouched.
func xalModRwCaseStep(cls any, ndone any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xalModRwExprCont(alCons(true, reverse(ndone)), lex, env, kstk)
	} else {
		cl0 := alHead(cls)
		if (pairp(cl0) && alTruthy(xalProperListP(cl0))) {
			return xalModRwExprList(
				alTail(cl0),
				lex,
				env,
				alCons([]any{7, ndone, alTail(cls), alHead(cl0), lex}, kstk),
			)
		} else {
			return alCons(nil, "Module error: malformed case clause")
		}
	}
}

// CPS helper rewriting `match` arm patterns, optional `:when` guards, and bodies under pattern-extended lexical scope.
func xalModRwMatchStep(cls any, ndone any, lex any, env any, kstk any) any {
	if (cls == nil) {
		return xalModRwExprCont(alCons(true, reverse(ndone)), lex, env, kstk)
	} else {
		cl0 := alHead(cls)
		sr := xalSplitMatchClause(cl0)
		if (alAt(sr, 0) == nil) {
			return alCons(nil, "Module error: malformed match clause")
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body := alAt(sr, 4)
			return xalLetOk(
				(pr(
					xalModPatEval(
						pat,
						nil,
						env,
						func() any { if (lex == nil) { return map[any]any{} }; return lex }(),
						nil,
					),
				))(),
				func() any {
					npat := alHead(pr)
					clex := alTail(pr)
					if alTruthy(hasg) {
						return xalModRwExprEval(
							guard,
							clex,
							env,
							alCons([]any{9, ndone, alTail(cls), npat, body, clex, lex}, kstk),
						)
					} else {
						return xalModRwExprList(
							body,
							clex,
							env,
							alCons([]any{8, ndone, alTail(cls), npat, nil, nil, lex}, kstk),
						)
					}
				}(),
			)
		}
	}
}

// CPS expression rewriter qualifying module/imported references while respecting lexical shadowing and special forms.
func xalModRwExprEval(expr any, lex any, env any, kstk any) any {
	if vecp(expr) {
		return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
	} else if (!pairp(expr)) {
		if symbolp(expr) {
			return xalModRwExprCont(xalModRwSym(expr, lex, nil, env), lex, env, kstk)
		} else {
			return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
		}
	} else if (!alTruthy(xalProperListP(expr))) {
		return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if ((!symbolp(hd)) || (hd == nil) || alEq(hd, true)) {
			return xalModRwExprList(expr, lex, env, kstk)
		} else {
			hn := stringDowncase(alStr(hd))
			if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
				return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
			} else if alEqual(hn, "module") {
				return alCons(nil, "Module error: module must be at top level")
			} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
				if ((!pairp(args)) || (!alTruthy(xalProperListP(alHead(args))))) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					bnds := alHead(args)
					body := alTail(args)
					if (bnds == nil) {
						return xalModRwExprList(body, lex, env, alCons([]any{1, []any{hd, nil}}, kstk))
					} else {
						b0 := alHead(bnds)
						if (!(pairp(b0) && alTruthy(xalProperListP(b0)) && (xalProperListLen(b0) == 2))) {
							return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
						} else {
							return xalLetOk(
								(lr(xalModRwBndPair(b0, nil, env)))(),
								xalModRwExprEval(
									alHead(alTail(b0)),
									lex,
									env,
									alCons([]any{2, hd, nil, alTail(bnds), body, lr, lex, alEqual(hn, "let*"), lex}, kstk),
								),
							)
						}
					}
				}
			} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
				if ((!pairp(args)) || (!pairp(alTail(args))) || (!alTruthy(xalProperListP(alHead(args))))) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					return xalLetOk(
						(nbnds(xalModRwMvBinders(alHead(args), nil, env, nil)))(),
						func() any {
							nlex := xalModSymListToStrMap(
								nbnds,
								func() any { if (lex == nil) { return map[any]any{} }; return lex }(),
							)
							return xalModRwExprEval(
								alHead(alTail(args)),
								lex,
								env,
								alCons([]any{3, hd, nbnds, alTail(alTail(args)), nlex}, kstk),
							)
						}(),
					)
				}
			} else if alEqual(hn, "lambda") {
				if (!pairp(args)) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					return xalLetOk(
						(pr(xalModRwParams(alHead(args), lex, env)))(),
						func() any {
							nparams := alHead(pr)
							nlex := alTail(pr)
							rest := alTail(args)
							if (pairp(rest) &&
								alTruthy(xalArrowSymP(alHead(rest))) &&
								pairp(alTail(rest)) &&
								pairp(alTail(alTail(rest)))) {
								return xalLetOk(
									(rt(xalModRwType(alHead(alTail(rest)), nil, env)))(),
									xalModRwExprList(
										alTail(alTail(rest)),
										nlex,
										env,
										alCons([]any{1, []any{hd, nparams, alHead(rest), rt}}, kstk),
									),
								)
							} else {
								return xalModRwExprList(rest, nlex, env, alCons([]any{1, []any{hd, nparams}}, kstk))
							}
						}(),
					)
				}
			} else if alEqual(hn, "case") {
				if (!pairp(args)) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					return xalModRwExprEval(alHead(args), lex, env, alCons([]any{4, hd, alTail(args), lex}, kstk))
				}
			} else if alEqual(hn, "cond") {
				return xalModRwCondStep(args, nil, lex, env, alCons([]any{1, []any{hd}}, kstk))
			} else if alEqual(hn, "match") {
				if (!pairp(args)) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					return xalModRwExprEval(alHead(args), lex, env, alCons([]any{6, hd, alTail(args), lex}, kstk))
				}
			} else if (alEqual(hn, "pack-dyn") && (xalProperListLen(args) == 2)) {
				return xalLetOk(
					(sp(xalT21RwDynSpec(alHead(args), nil, env)))(),
					xalModRwExprList(alTail(args), lex, env, alCons([]any{1, []any{hd, sp}}, kstk)),
				)
			} else if (alEqual(hn, "if") ||
				alEqual(hn, "and") ||
				alEqual(hn, "or") ||
				alEqual(hn, "progn") ||
				alEqual(hn, "while") ||
				alEqual(hn, "with-arena") ||
				alEqual(hn, "values") ||
				alEqual(hn, "future") ||
				alEqual(hn, "->>")) {
				return xalModRwExprList(args, lex, env, alCons([]any{1, []any{hd}}, kstk))
			} else if (alEqual(hn, "setq") || alEqual(hn, "defvar")) {
				if (!pairp(args)) {
					return xalModRwExprCont(alCons(true, expr), lex, env, kstk)
				} else {
					return xalLetOk(
						(vr(xalModRwSym(alHead(args), lex, nil, env)))(),
						xalModRwExprList(alTail(args), lex, env, alCons([]any{1, []any{hd, vr}}, kstk)),
					)
				}
			} else {
				return xalLetOk(
					(hr(xalModRwSym(hd, lex, nil, env)))(),
					xalModRwExprList(args, lex, env, alCons([]any{1, []any{hr}}, kstk)),
				)
			}
		}
	}
}

// CPS continuation machine reassembling rewritten expressions across list, `let`/`let*`, `bind`, `case`, `cond`, and `match` frames.
func xalModRwExprCont(res any, lex any, env any, kstk any) any {
	if (alHead(res) == nil) {
		return res
	} else if (kstk == nil) {
		return res
	} else {
		val := alTail(res)
		fr := alHead(kstk)
		rem := alTail(kstk)
		kind := alAt(fr, 0)
		__xar_case_k := kind
		switch __xar_case_k {
		case 0:
			ndone := alCons(val, alAt(fr, 1))
			todo := alAt(fr, 2)
			clex := alAt(fr, 3)
			if (todo == nil) {
				return xalModRwExprCont(alCons(true, reverse(ndone)), lex, env, rem)
			} else {
				return xalModRwExprEval(alHead(todo), clex, env, alCons([]any{0, ndone, alTail(todo), clex}, rem))
			}
		case 1:
			return xalModRwExprCont(alCons(true, xalAppendFast(alAt(fr, 1), val)), lex, env, rem)
		case 2:
			hd := alAt(fr, 1)
			ndone := alCons([]any{alAt(fr, 5), val}, alAt(fr, 2))
			btodo := alAt(fr, 3)
			body := alAt(fr, 4)
			curlex := alAt(fr, 6)
			isstar := alAt(fr, 7)
			baselex := alAt(fr, 8)
			vn := xalModBndVarName(alAt(fr, 5))
			nextlex := func() any { if (alTruthy(isstar) && (!(vn == nil))) { return alPut(func() any { if (curlex == nil) { return map[any]any{} }; return curlex }(), vn, true) }; return curlex }()
			if (btodo == nil) {
				rbnds := reverse(ndone)
				flex := func() any {
					if alTruthy(isstar) {
						return nextlex
					} else {
						return xalModAddBndsLex(
							rbnds,
							func() any { if (baselex == nil) { return map[any]any{} }; return baselex }(),
						)
					}
				}()
				return xalModRwExprList(body, flex, env, alCons([]any{1, []any{hd, rbnds}}, rem))
			} else {
				bn := alHead(btodo)
				if (!(pairp(bn) && alTruthy(xalProperListP(bn)) && (xalProperListLen(bn) == 2))) {
					return alCons(nil, "Module error: malformed let/let* binding")
				} else {
					return xalLetOk(
						(lr(xalModRwBndPair(bn, nil, env)))(),
						xalModRwExprEval(
							alHead(alTail(bn)),
							nextlex,
							env,
							alCons([]any{2, hd, ndone, alTail(btodo), body, lr, nextlex, isstar, baselex}, rem),
						),
					)
				}
			}
		case 3:
			return xalModRwExprList(
				alAt(fr, 3),
				alAt(fr, 4),
				env,
				alCons([]any{1, []any{alAt(fr, 1), alAt(fr, 2), val}}, rem),
			)
		case 4:
			return xalModRwCaseStep(
				alAt(fr, 2),
				nil,
				alAt(fr, 3),
				env,
				alCons([]any{1, []any{alAt(fr, 1), val}}, rem),
			)
		case 5:
			return xalModRwCondStep(alAt(fr, 2), alCons(val, alAt(fr, 1)), alAt(fr, 3), env, rem)
		case 6:
			return xalModRwMatchStep(
				alAt(fr, 2),
				nil,
				alAt(fr, 3),
				env,
				alCons([]any{1, []any{alAt(fr, 1), val}}, rem),
			)
		case 7:
			ncl := alCons(alAt(fr, 3), val)
			return xalModRwCaseStep(alAt(fr, 2), alCons(ncl, alAt(fr, 1)), alAt(fr, 4), env, rem)
		case 8:
			npat := alAt(fr, 3)
			hasg := alAt(fr, 4)
			gval := alAt(fr, 5)
			ncl := func() any { if alTruthy(hasg) { return alCons(npat, alCons(alSym(":when"), alCons(gval, val))) }; return alCons(npat, val) }()
			return xalModRwMatchStep(alAt(fr, 2), alCons(ncl, alAt(fr, 1)), alAt(fr, 6), env, rem)
		case 9:
			return xalModRwExprList(
				alAt(fr, 4),
				alAt(fr, 5),
				env,
				alCons([]any{8, alAt(fr, 1), alAt(fr, 2), alAt(fr, 3), true, val, alAt(fr, 6)}, rem),
			)
		default:
			return xalModRwExprCont(alCons(true, alApply(vec, val)), lex, env, rem)
		}
	}
}

// Entry point rewriting all module-qualified and imported references inside a single expression.
func xalModRwExpr(expr any, lex any, env any) any {
	return xalModRwExprEval(expr, lex, env, nil)
}

// Rewrites a list of top-level or contract expressions sequentially under a lexical environment.
func xalModRwExprsLoop(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(er(xalModRwExpr(alHead(xs), lex, env)))(),
			xalModRwExprsLoop(alTail(xs), lex, env, alCons(er, acc)),
		)
	}
}

// Decides whether a 2-element module return spec `(t0 p0)` is a return refinement `(ty pred)` vs a compound type.
func xalModRetIsRefinementP(rawret any, env any) any {
	t0 := alHead(rawret)
	p0 := alHead(alTail(rawret))
	tpset := alAt(env, 7)
	resIsTp := ((!(tpset == nil)) && alHas(tpset, "result"))
	if (alEq(p0, alSym("result")) &&
		(!alTruthy(resIsTp)) &&
		(!(alTruthy(xalModTypeExprPWith(p0, env, nil, true))))) {
		return true
	} else if (!pairp(p0)) {
		return nil
	} else if symbolp(t0) {
		ts := stringDowncase(alStr(t0))
		mres := alAnd((!alTruthy(resIsTp)), func() any { return xalRetMentionsResultP(p0) })
		if (alEqual(ts, "values") ||
			alEqual(ts, "fn") ||
			alEqual(ts, "function") ||
			alEqual(ts, "struct") ||
			alEqual(ts, "?") ||
			alEqual(ts, "tuple") ||
			alEqual(ts, "or")) {
			return nil
		} else if (alEqual(ts, "list") ||
			alEqual(ts, "vec") ||
			alEqual(ts, "pvec") ||
			alEqual(ts, "!vec") ||
			alEqual(ts, "map") ||
			alEqual(ts, "!map") ||
			alEqual(ts, "pair") ||
			alEqual(ts, "future") ||
			alEqual(ts, "pid")) {
			if ((!alTruthy(mres)) &&
				symbolp(alHead(p0)) &&
				alEqual(stringDowncase(alStr(alHead(p0))), "or") &&
				alTruthy(xalModTypeExprPWith(p0, env, nil, true))) {
				return nil
			} else {
				return alOr(mres, func() any { return xalRetPredHeadP(p0) })
			}
		} else {
			ent := xalModTypeAritySym(t0, env)
			ar := xalTmapEntryArity(ent)
			if (ar > 0) {
				if ((ar == 1) &&
					(!alTruthy(mres)) &&
					pairp(ent) &&
					alTruthy(func() any { if alEq(alHead(ent), alSym("eff")) { return xalFnEffSpecShapeP(p0) }; return xalModTypeExprPWith(p0, env, nil, true) }())) {
					return nil
				} else if alTruthy(mres) {
					return true
				} else {
					return nil
				}
			} else {
				return true
			}
		}
	} else {
		return true
	}
}

// Rewrites a function's return type and optional `(ty pred)` refinement predicate (with `result` in lexical scope).
func xalModRwRetSig(rawret any, lex any, env any) any {
	if (pairp(rawret) &&
		alTruthy(xalProperListP(rawret)) &&
		(xalProperListLen(rawret) == 2) &&
		alTruthy(xalModRetIsRefinementP(rawret, env))) {
		t0 := alHead(rawret)
		p0 := alHead(alTail(rawret))
		return xalLetOk(
			(tr(xalModRwType(t0, nil, env)))(),
			func() any {
				elex := alPut(func() any { if (lex == nil) { return map[any]any{} }; return lex }(), "result", true)
				return xalLetOk((pr(xalModRwExpr(p0, elex, env)))(), alCons(true, []any{tr, pr}))
			}(),
		)
	} else {
		return xalModRwType(rawret, nil, env)
	}
}

// Splits the tail of a `def`/`defun` after parameters into optional `-> ret`, optional `!cap`, and body forms.
func xalModSplitDefunSig(rest any) any {
	hasret := alAnd(
		pairp(rest),
		func() any {
			return alAnd(
				xalArrowSymP(alHead(rest)),
				func() any {
					return (pairp(alTail(rest)) && pairp(alTail(alTail(rest))))
				},
			)
		},
	)
	rawret := func() any { if alTruthy(hasret) { return alHead(alTail(rest)) }; return nil }()
	afterret := func() any { if alTruthy(hasret) { return alTail(alTail(rest)) }; return rest }()
	hascap := alAnd(
		pairp(afterret),
		func() any {
			return alAnd(pairp(alTail(afterret)), func() any { return xalCapFormP(alHead(afterret)) })
		},
	)
	rawcap := func() any { if alTruthy(hascap) { return alHead(afterret) }; return nil }()
	bforms := func() any { if alTruthy(hascap) { return alTail(afterret) }; return afterret }()
	return []any{hasret, rawret, hascap, rawcap, bforms}
}

// Rewrites leading `requires`/`ensures`/`decreases` clauses (adding `result` for `ensures`) followed by body expressions.
func xalModRwContractsBody(xs any, lex any, env any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(xs)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "ensures") {
				elex := alPut(func() any { if (lex == nil) { return map[any]any{} }; return lex }(), "result", true)
				return xalLetOk(
					(er(xalModRwExprsLoop(alTail(f), elex, env, nil)))(),
					xalModRwContractsBody(alTail(xs), lex, env, alCons(alCons(alHead(f), er), acc)),
				)
			} else if (alEqual(hn, "requires") || alEqual(hn, "decreases")) {
				return xalLetOk(
					(er(xalModRwExprsLoop(alTail(f), lex, env, nil)))(),
					xalModRwContractsBody(alTail(xs), lex, env, alCons(alCons(alHead(f), er), acc)),
				)
			} else {
				return xalLetOk(
					(er(xalModRwExprsLoop(xs, lex, env, nil)))(),
					alCons(true, xalAppendFast(reverse(acc), er)),
				)
			}
		} else {
			return xalLetOk(
				(er(xalModRwExprsLoop(xs, lex, env, nil)))(),
				alCons(true, xalAppendFast(reverse(acc), er)),
			)
		}
	}
}

// Rewrites field type annotations inside a `struct` or `data` variant definition under its generic type parameters.
func xalModRwStructFields(fields any, tpset any, env any, acc any) any {
	if (fields == nil) {
		return alCons(true, reverse(acc))
	} else {
		sp := alHead(fields)
		if (pairp(sp) && pairp(alTail(sp))) {
			return xalLetOk(
				(tr(xalModRwType(alHead(alTail(sp)), tpset, env)))(),
				xalModRwStructFields(alTail(fields), tpset, env, alCons([]any{alHead(sp), tr}, acc)),
			)
		} else {
			return xalModRwStructFields(alTail(fields), tpset, env, alCons(sp, acc))
		}
	}
}

// Qualifies every variant constructor name of a module `data` declaration and rewrites its field types.
func xalModRwDataVars(vars any, curmod any, tpset any, env any, acc any) any {
	if (vars == nil) {
		return alCons(true, reverse(acc))
	} else {
		v := alHead(vars)
		if symbolp(v) {
			nv := func() any { if (curmod == nil) { return v }; return alSym(alCat(curmod, "/", stringDowncase(alStr(v)))) }()
			return xalModRwDataVars(alTail(vars), curmod, tpset, env, alCons(nv, acc))
		} else if pairp(v) {
			vn := stringDowncase(alStr(alHead(v)))
			nv := func() any { if (curmod == nil) { return alHead(v) }; return alSym(alCat(curmod, "/", vn)) }()
			return xalLetOk(
				(fr(xalModRwStructFields(alTail(v), tpset, env, nil)))(),
				xalModRwDataVars(alTail(vars), curmod, tpset, env, alCons(alCons(nv, fr), acc)),
			)
		} else {
			return xalModRwDataVars(alTail(vars), curmod, tpset, env, alCons(v, acc))
		}
	}
}

// Qualifies a `struct` or `data` header type name with `curmod/` while preserving generic type parameters.
func xalModRwTopHdr(hdr any, curmod any) any {
	if (curmod == nil) {
		return hdr
	} else if symbolp(hdr) {
		return alSym(alCat(curmod, "/", stringDowncase(alStr(hdr))))
	} else {
		return alCons(alSym(alCat(curmod, "/", stringDowncase(alStr(alHead(hdr))))), alTail(hdr))
	}
}

// Qualifies a module `def`/`defun` name (preserving explicit type parameters) and rewrites its parameters, return signature, contracts, and body.
func xalModRwDefForm(f any, env any) any {
	if ((!alTruthy(xalProperListP(f))) || (xalProperListLen(f) < 4)) {
		return alCons(true, f)
	} else {
		return xalLetOk(
			hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(),
			func() any {
				curmod := alAt(env, 0)
				fnm := alAt(hr, 0)
				tparams := alAt(hr, 1)
				nfnm := func() any { if (curmod == nil) { return fnm }; return alSym(alCat(curmod, "/", stringDowncase(alStr(fnm)))) }()
				nhdr := func() any { if symbolp(alHead(alTail(f))) { return nfnm }; return alCons(nfnm, alTail(alHead(alTail(f)))) }()
				tpset := func() any { if (tparams == nil) { return nil }; return xalModStrListToMap(tparams, map[any]any{}) }()
				env2 := func() any {
					if (tpset == nil) {
						return env
					} else {
						return []any{
							alAt(env, 0),
							alAt(env, 1),
							alAt(env, 2),
							alAt(env, 3),
							alAt(env, 4),
							alAt(env, 5),
							alAt(env, 6),
							tpset,
							alAt(env, 8),
						}
					}
				}()
				return xalLetOk(
					(pr(xalModRwParams(nth(2, f), nil, env2)))(),
					func() any {
						nparams := alHead(pr)
						lex0 := alTail(pr)
						sig := xalModSplitDefunSig(alTail(alTail(alTail(f))))
						hasret := alAt(sig, 0)
						return xalLetOk(
							(rr(func() any { if alTruthy(hasret) { return xalModRwRetSig(alAt(sig, 1), lex0, env2) }; return alCons(true, nil) }()))(),
							func() any {
								hascap := alAt(sig, 2)
								rawcap := alAt(sig, 3)
								return xalLetOk(
									(br(xalModRwContractsBody(alAt(sig, 4), lex0, env2, nil)))(),
									func() any {
										withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, br) }; return br }()
										nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(rr, withcap)) }; return withcap }()
										return alCons(true, alCons(alHead(f), alCons(nhdr, alCons(nparams, nrest))))
									}(),
								)
							}(),
						)
					}(),
				)
			}(),
		)
	}
}

// Qualifies a module `law`/`bidi-law`/`verify-theorem` name and rewrites its LHS/RHS under its quantified vars.
func xalModRwLawForm(f any, env any) any {
	if (!alTruthy(xalLawFormValidP(f))) {
		return xalMalformedLaw(f)
	} else {
		curmod := alAt(env, 0)
		lnm := alHead(alTail(f))
		nlnm := func() any { if (curmod == nil) { return lnm }; return alSym(alCat(curmod, "/", stringDowncase(alStr(lnm)))) }()
		vars := nth(2, f)
		lex := xalModSymListToStrMap(vars, map[any]any{})
		return xalLetOk(
			(lr(xalModRwExpr(nth(3, f), lex, env)))(rr(xalModRwExpr(nth(4, f), lex, env))),
			alCons(true, []any{alHead(f), nlnm, vars, lr, rr}),
		)
	}
}

// Qualifies a module-scoped trait or trait-method name with `curmod/`, leaving a top-level name untouched.
func xalModQualName(nm any, curmod any) any {
	if (curmod == nil) {
		return nm
	} else {
		return alSym(alCat(curmod, "/", stringDowncase(alStr(nm))))
	}
}

// Builds the module rewriting env with one trait or impl type-variable set in scope.
func xalModEnvWithTpset(env any, tpset any) any {
	return []any{
		alAt(env, 0),
		alAt(env, 1),
		alAt(env, 2),
		alAt(env, 3),
		alAt(env, 4),
		alAt(env, 5),
		alAt(env, 6),
		tpset,
		alAt(env, 8),
	}
}

// Recognizes the `:super` trait-header keyword in any ASCII case.
func xalModSuperKwP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Resolves one supertrait reference `(Eq a)` or `Eq` to its qualified trait name under import visibility.
func xalModRwSuperOne(s any, env any) any {
	if (pairp(s) && alTruthy(xalProperListP(s)) && symbolp(alHead(s)) && (!(alHead(s) == nil))) {
		return xalLetOk((tr(xalModRwSym(alHead(s), nil, nil, env)))(), alCons(true, alCons(tr, alTail(s))))
	} else if (symbolp(s) && (!(s == nil))) {
		return xalModRwSym(s, nil, nil, env)
	} else {
		return alCons(nil, "Trait error: malformed supertrait reference")
	}
}

// Resolves every supertrait of a `:super ((Eq a) (Show a))` list.
func xalModRwSuperMany(ss any, env any, acc any) any {
	if (ss == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(sr(xalModRwSuperOne(alHead(ss), env)))(),
			xalModRwSuperMany(alTail(ss), env, alCons(sr, acc)),
		)
	}
}

// Resolves a `:super` argument, accepting one supertrait application or a list of them.
func xalModRwSuperList(ss any, env any) any {
	if (pairp(ss) && alTruthy(xalProperListP(ss)) && symbolp(alHead(ss)) && (!(alHead(ss) == nil))) {
		return xalModRwSuperOne(ss, env)
	} else if (pairp(ss) && alTruthy(xalProperListP(ss))) {
		return xalModRwSuperMany(ss, env, nil)
	} else {
		return alCons(nil, "Trait error: malformed :super supertrait list")
	}
}

// Rejects a trait or trait-method name that another name already owns in this scope: the flattener rewrites
// call sites by name, so a trait method shadowed by an unqualified import would be silently uncallable.
func xalModCheckTraitName(nm any, curmod any, env any, what any) any {
	want := xalModQualName(nm, curmod)
	return xalLetOk(
		(got(xalModRwSym(nm, nil, nil, env)))(),
		func() any { if alEq(got, want) { return alCons(true, want) }; return alCons(nil, alCat("Trait error: ", what, " ", stringDowncase(alStr(nm)), " collides with the imported name ", stringDowncase(alStr(got)))) }(),
	)
}

// Rewrites one bodyless trait method spec, qualifying its name and rewriting its types and contracts.
func xalModRwTraitSpec(m any, curmod any, env2 any) any {
	if (!(pairp(m) &&
		alTruthy(xalProperListP(m)) &&
		(xalProperListLen(m) >= 4) &&
		symbolp(alHead(m)) &&
		(!(alHead(m) == nil)) &&
		alEq(nth(2, m), alSym("->")))) {
		return alCons(nil, "Trait error: malformed method spec in a module trait")
	} else {
		return xalLetOk(
			(_n(xalModCheckNoSlashSym(alHead(m), "trait method")))(
				nnm(xalModCheckTraitName(alHead(m), curmod, env2, "trait method")),
				pr(xalModRwParams(alHead(alTail(m)), nil, env2)),
			),
			func() any {
				lex0 := alTail(pr)
				tail0 := alTail(alTail(alTail(alTail(m))))
				hasCap := alAnd(
					pairp(tail0),
					func() any {
						return alOr(
							xalSymBangP(alHead(tail0)),
							func() any {
								return alAnd(pairp(alHead(tail0)), func() any { return xalSymBangP(alHead(alHead(tail0))) })
							},
						)
					},
				)
				tail1 := func() any { if alTruthy(hasCap) { return alTail(tail0) }; return tail0 }()
				return xalLetOk(
					(rr(xalModRwRetSig(nth(3, m), lex0, env2)))(cr(xalModRwContractsBody(tail1, lex0, env2, nil))),
					func() any {
						tail2 := func() any { if alTruthy(hasCap) { return alCons(alHead(tail0), cr) }; return cr }()
						return alCons(true, alCons(nnm, alCons(alHead(pr), alCons(alSym("->"), alCons(rr, tail2)))))
					}(),
				)
			}(),
		)
	}
}

// Rewrites a trait body: `:super` options, associated types, bodyless method specs and default-method `def` forms.
func xalModRwTraitBody(xs any, curmod any, env2 any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(xs)) {
		return alCons(nil, "Trait error: malformed trait body")
	} else if alTruthy(xalModSuperKwP(alHead(xs))) {
		if (!pairp(alTail(xs))) {
			return alCons(nil, "Trait error: :super needs a supertrait list")
		} else {
			return xalLetOk(
				(sr(xalModRwSuperList(alHead(alTail(xs)), env2)))(),
				xalModRwTraitBody(alTail(alTail(xs)), curmod, env2, alCons(sr, alCons(alHead(xs), acc))),
			)
		}
	} else if alTruthy(xalModAssocEntryP(alHead(xs))) {
		return xalLetOk(
			(ar(xalModRwAssocDecl(alHead(xs), curmod, env2)))(),
			xalModRwTraitBody(alTail(xs), curmod, env2, alCons(ar, acc)),
		)
	} else if (pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		symbolp(alHead(alHead(xs))) &&
		(!(alHead(alHead(xs)) == nil)) &&
		alTruthy(func() any {
			h := stringDowncase(alStr(alHead(alHead(xs))))
			return (alEqual(h, "def") || alEqual(h, "defun"))
		}())) {
		return xalLetOk(
			hr(xalParseDefunHeaderChecked(alHead(alTail(alHead(xs)))))(
				_c(xalModCheckTraitName(alAt(hr, 0), curmod, env2, "trait default method")),
				dr(xalModRwDefForm(alHead(xs), env2)),
			),
			xalModRwTraitBody(alTail(xs), curmod, env2, alCons(dr, acc)),
		)
	} else {
		return xalLetOk(
			(mr(xalModRwTraitSpec(alHead(xs), curmod, env2)))(),
			xalModRwTraitBody(alTail(xs), curmod, env2, alCons(mr, acc)),
		)
	}
}

// True when every entry of a trait header's parameter list is a non-nil symbol; distinctness, keywords and
// reserved spellings are still checked by the trait passes after flattening, as for a top-level trait.
func xalModTyvarListP(xs any) any {
	if (xs == nil) {
		return true
	} else if (!(pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!(alEq(alHead(xs), true))))) {
		return nil
	} else {
		return xalModTyvarListP(alTail(xs))
	}
}

// A Wave-T15 associated type entry `(:type Name ...)` of a trait or impl body.
func xalModAssocEntryP(e any) any {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		(!(alHead(e) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(e))), ":type"))
}

// Records every associated type a module trait declares in the module typmap with the trait's arity, as the
// compiler's module scan does, so `Elem` and `(Elem c)` resolve to `m/elem` in the module's type scope.
func xalModAssocTypmap(xs any, n any, typmap any) any {
	if (!pairp(xs)) {
		return typmap
	} else if (alTruthy(xalModAssocEntryP(alHead(xs))) &&
		pairp(alTail(alHead(xs))) &&
		symbolp(alHead(alTail(alHead(xs)))) &&
		(!(alHead(alTail(alHead(xs))) == nil))) {
		return xalModAssocTypmap(
			alTail(xs),
			n,
			alPut(typmap, stringDowncase(alStr(alHead(alTail(alHead(xs))))), n),
		)
	} else {
		return xalModAssocTypmap(alTail(xs), n, typmap)
	}
}

// Rewrites a trait's `(:type Name Bound ...)` declaration: the name becomes the member `m/name` (the spelling
// the module's type scope resolves it to) and each bound resolves as a trait name.
func xalModRwAssocDecl(e any, curmod any, env any) any {
	if (!(alTruthy(xalProperListP(e)) && pairp(alTail(e)))) {
		return alCons(nil, "Trait error: malformed associated type declaration, expected (:type Name Bound ...)")
	} else {
		return xalLetOk(
			(_n(xalModCheckNoSlashSym(alHead(alTail(e)), "associated type")))(bs(xalModRwSuperMany(alTail(alTail(e)), env, nil))),
			alCons(true, alCons(alHead(e), alCons(xalModQualName(alHead(alTail(e)), curmod), bs))),
		)
	}
}

// Rewrites an impl's `(:type Name T)` binding: the name resolves through the module's type scope and imports
// to the trait's `m/name` member (an unresolvable one stays bare and the trait pass refuses it), `T` as a type.
func xalModRwAssocBind(e any, env any, tpset any) any {
	if (!(alTruthy(xalProperListP(e)) &&
		(xalProperListLen(e) == 3) &&
		symbolp(alHead(alTail(e))) &&
		(!(alHead(alTail(e)) == nil)))) {
		return alCons(nil, "Trait error: malformed associated type binding, expected (:type Name T)")
	} else {
		return xalLetOk(
			(nr(xalModRwSym(alHead(alTail(e)), nil, true, env)))(tr(xalModRwType(nth(2, e), tpset, env))),
			alCons(true, []any{alHead(e), nr, tr}),
		)
	}
}

// Flattens one `(trait (Ord a ...) ...)` declaration, qualifying the trait and all of its method and associated
// type names. A Wave-T15 trait may take several type parameters; all of them stay unqualified in its members.
func xalModRwTraitForm(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
	if (!(pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))) &&
		alTruthy(xalModTyvarListP(alTail(hdr))))) {
		return alCons(nil, "Trait error: malformed trait header, expected (TraitName tyvar ...)")
	} else {
		return xalLetOk(
			(_n(xalModCheckNoSlashSym(alHead(hdr), "trait name")))(ntn(xalModCheckTraitName(alHead(hdr), curmod, env, "trait"))),
			func() any {
				tvs := alTail(hdr)
				tpset := xalModStrListToMap(tvs, map[any]any{})
				env2 := xalModEnvWithTpset(env, tpset)
				nhdr := alCons(ntn, tvs)
				return xalLetOk(
					(mr(xalModRwTraitBody(alTail(alTail(f)), curmod, env2, nil)))(),
					alCons(true, alCons(alHead(f), alCons(nhdr, mr))),
				)
			}(),
		)
	}
}

// Rewrites one impl member `def`, renaming it to the trait method it implements (resolved through imports).
func xalModRwImplMember(f any, env any, tpfx any) any {
	if (!(pairp(f) &&
		alTruthy(xalProperListP(f)) &&
		(xalProperListLen(f) >= 4) &&
		symbolp(alHead(f)) &&
		(!(alHead(f) == nil)))) {
		return alCons(nil, "Trait error: an impl member must be a (def name params -> type body) form")
	} else {
		hn := stringDowncase(alStr(alHead(f)))
		if (!(alEqual(hn, "def") || alEqual(hn, "defun"))) {
			return alCons(nil, alCat("Trait error: unsupported form (", hn, ") inside an impl block"))
		} else {
			return xalLetOk(
				hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(
					mn(xalModCheckNoSlashSym(alAt(hr, 0), "impl member")),
					dr(xalModRwDefForm(f, env)),
				),
				alCons(true, alCons(alHead(dr), alCons(xalSymPerm(alCat(tpfx, mn)), alTail(alTail(dr))))),
			)
		}
	}
}

// Rewrites every member of an impl block in source order under the trait's own module prefix; an associated
// type binding resolves its name in the type scope instead.
func xalModRwImplMembers(ms any, env any, tpfx any, acc any) any {
	if (ms == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(mr(func() any { if alTruthy(xalModAssocEntryP(alHead(ms))) { return xalModRwAssocBind(alHead(ms), env, alAt(env, 7)) }; return xalModRwImplMember(alHead(ms), env, tpfx) }()))(),
			xalModRwImplMembers(alTail(ms), env, tpfx, alCons(mr, acc)),
		)
	}
}

// Module prefix (`m/` or the empty string) of a resolved trait symbol, the prefix its methods carry.
func xalModTraitPrefix(tr any) any {
	return alHead(xalModSplitPrefix(tr))
}

// Rewrites an `(Ord T ...)` impl head: the trait name through import visibility, every type (one per
// Wave-T15 trait parameter) as a type expression.
func xalModRwImplHead(hdr any, env any, tpset any) any {
	if (!(pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) >= 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)) &&
		(!(alEq(alHead(hdr), true))))) {
		return alCons(nil, "Trait error: malformed impl header, expected (TraitName ConcreteType ...)")
	} else {
		return xalLetOk(
			(tr(xalModRwSym(alHead(hdr), nil, nil, env)))(tys(xalModRwTypeAll(alTail(hdr), tpset, env, nil))),
			alCons(true, alCons(tr, tys)),
		)
	}
}

// Rewrites every type of a list as a type expression.
func xalModRwTypeAll(ts any, tpset any, env any, acc any) any {
	if (ts == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(r(xalModRwType(alHead(ts), tpset, env)))(),
			xalModRwTypeAll(alTail(ts), tpset, env, alCons(r, acc)),
		)
	}
}

// Collects the type variables of a parameterized impl's `((a Ord) b !e :where ...)` parameter list.
func xalModImplCstrTvs(cs any, acc any) any {
	if (!pairp(cs)) {
		return acc
	} else if alEq(alHead(cs), alSym(":where")) {
		return acc
	} else {
		return xalModImplCstrTvs(
			alTail(cs),
			func() any {
				if (pairp(alHead(cs)) && symbolp(alHead(alHead(cs)))) {
					return alPut(acc, stringDowncase(alStr(alHead(alHead(cs)))), true)
				} else if (symbolp(alHead(cs)) && (!(alHead(cs) == nil)) && (!alTruthy(xalSymBangP(alHead(cs))))) {
					return alPut(acc, stringDowncase(alStr(alHead(cs))), true)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Resolves the trait names inside a parameterized impl's parameter list `((a Ord) b !e :where ...)`.
func xalModRwImplCstrs(cs any, env any, acc any) any {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cs)) {
		return alCons(nil, "Trait error: malformed impl constraint list")
	} else if alEq(alHead(cs), alSym(":where")) {
		return xalLetOk(
			(wr(xalModRwWhereCons(alTail(cs), env, nil)))(),
			alCons(true, xalModRevOnto(acc, alCons(alHead(cs), wr))),
		)
	} else if (symbolp(alHead(cs)) && (!(alHead(cs) == nil)) && (!(alEq(alHead(cs), true)))) {
		return xalModRwImplCstrs(alTail(cs), env, alCons(alHead(cs), acc))
	} else if (!(pairp(alHead(cs)) &&
		alTruthy(xalProperListP(alHead(cs))) &&
		(xalProperListLen(alHead(cs)) >= 2))) {
		return alCons(nil, "Trait error: malformed impl constraint, expected (tyvar Trait ...)")
	} else {
		return xalLetOk(
			(br(xalModRwSuperMany(alTail(alHead(cs)), env, nil)))(),
			xalModRwImplCstrs(alTail(cs), env, alCons(alCons(alHead(alHead(cs)), br), acc)),
		)
	}
}

// Flattens one `(impl ...)` block, plain or parameterized, qualifying its trait, types and member names.
func xalModRwImplForm(f any, env any) any {
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2))) {
		return alCons(nil, "Trait error: malformed impl block")
	} else {
		a1 := alHead(alTail(f))
		if alTruthy(xalT15PimplP(f)) {
			if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 3))) {
				return alCons(nil, "Trait error: a parameterized impl needs a trait head after its constraints")
			} else {
				tpset := xalModImplCstrTvs(a1, map[any]any{})
				env2 := xalModEnvWithTpset(env, tpset)
				return xalLetOk(
					(cr(xalModRwImplCstrs(a1, env2, nil)))(hr(xalModRwImplHead(nth(2, f), env2, tpset))),
					xalLetOk(
						(mr(xalModRwImplMembers(alTail(alTail(alTail(f))), env2, xalModTraitPrefix(alHead(hr)), nil)))(),
						alCons(true, alCons(alHead(f), alCons(cr, alCons(hr, mr)))),
					),
				)
			}
		} else {
			return xalLetOk(
				(hr(xalModRwImplHead(a1, env, map[any]any{})))(),
				xalLetOk(
					(mr(xalModRwImplMembers(alTail(alTail(f)), env, xalModTraitPrefix(alHead(hr)), nil)))(),
					alCons(true, alCons(alHead(f), alCons(hr, mr))),
				),
			)
		}
	}
}

// Rewrites the type-parameter list of a module-scoped constrained generic, resolving every trait name through
// import visibility; `!e` effect binders are carried through unchanged. In a Wave-T15 `:where` header (`wm`) a
// bare type variable is allowed before `:where` and the constraint tail is rewritten by `xal-mod-rw-where-cons`.
func xalModRwGenHdr(xs any, env any, wm any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(xs)) {
		return alCons(nil, "Trait error: malformed constrained generic header")
	} else if (alTruthy(wm) && alEq(alHead(xs), alSym(":where"))) {
		return xalLetOk(
			(wr(xalModRwWhereCons(alTail(xs), env, nil)))(),
			alCons(true, xalModRevOnto(acc, alCons(alHead(xs), wr))),
		)
	} else if alTruthy(xalSymBangP(alHead(xs))) {
		return xalModRwGenHdr(alTail(xs), env, wm, alCons(alHead(xs), acc))
	} else if (alTruthy(wm) && symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xalModRwGenHdr(alTail(xs), env, wm, alCons(alHead(xs), acc))
	} else if (!(pairp(alHead(xs)) &&
		alTruthy(xalProperListP(alHead(xs))) &&
		(xalProperListLen(alHead(xs)) >= 2) &&
		symbolp(alHead(alHead(xs))))) {
		return alCons(nil, "Trait error: every type parameter of a constrained generic must be a (tyvar Trait ...) constraint")
	} else {
		return xalLetOk(
			(br(xalModRwSuperMany(alTail(alHead(xs)), env, nil)))(),
			xalModRwGenHdr(alTail(xs), env, wm, alCons(alCons(alHead(alHead(xs)), br), acc)),
		)
	}
}

// Prepends the reverse of `acc` onto `tail`.
func xalModRevOnto(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xalModRevOnto(alTail(acc), alCons(alHead(acc), tail))
	}
}

// Rewrites the constraints of a Wave-T15 `:where` tail exactly as the compiler's module pass does: each trait
// name resolves through import visibility, and every type argument and both sides of an `(= (m/Elem c) T)`
// equality are rewritten as types with the header's type variables (in `env`'s type-parameter set) kept.
func xalModRwWhereCons(cs any, env any, acc any) any {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cs)) {
		return alCons(nil, "Trait error: malformed :where constraint list")
	} else {
		c := alHead(cs)
		if (pairp(c) && alTruthy(xalProperListP(c)) && alEq(alHead(c), alSym("="))) {
			return xalLetOk(
				(r(xalModRwTypeAll(alTail(c), alAt(env, 7), env, nil)))(),
				xalModRwWhereCons(alTail(cs), env, alCons(alCons(alHead(c), r), acc)),
			)
		} else if (pairp(c) &&
			alTruthy(xalProperListP(c)) &&
			symbolp(alHead(c)) &&
			(!(alHead(c) == nil)) &&
			(!(alEq(alHead(c), true)))) {
			return xalLetOk(
				(tn(xalModRwSym(alHead(c), nil, nil, env)))(r(xalModRwTypeAll(alTail(c), alAt(env, 7), env, nil))),
				xalModRwWhereCons(alTail(cs), env, alCons(alCons(tn, r), acc)),
			)
		} else {
			return xalModRwWhereCons(alTail(cs), env, alCons(c, acc))
		}
	}
}

// Collects the type variables bound by a constrained generic header (bare or `(tyvar Trait ...)`, up to a
// `:where` tail) so its parameter types and constraints resolve locally.
func xalModGenTvs(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if alEq(alHead(xs), alSym(":where")) {
		return acc
	} else if (pairp(alHead(xs)) && symbolp(alHead(alHead(xs)))) {
		return xalModGenTvs(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(alHead(xs)))), true))
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (!alTruthy(xalSymBangP(alHead(xs))))) {
		return xalModGenTvs(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	} else {
		return xalModGenTvs(alTail(xs), acc)
	}
}

// Flattens a module-scoped constrained generic `(def (f (a Ord)) ...)` or Wave-T15 `(def (f a b :where ...) ...)`:
// the function name is qualified and every trait bound and constraint is resolved, so the trait passes see an
// ordinary top-level generic over `m/ord`.
func xalModRwGenericDef(f any, env any) any {
	curmod := alAt(env, 0)
	hdr := alHead(alTail(f))
	fnm := alHead(hdr)
	wm := xalModWhereDefP(f)
	env2 := xalModEnvWithTpset(env, xalModGenTvs(alTail(hdr), map[any]any{}))
	return xalLetOk(
		(_n(xalModCheckNoSlashSym(fnm, "constrained generic")))(
			nf(xalModCheckTraitName(fnm, curmod, env, "constrained generic")),
			cr(xalModRwGenHdr(alTail(hdr), env2, wm, nil)),
		),
		xalLetOk(
			(pr(xalModRwParams(nth(2, f), nil, env2)))(),
			func() any {
				lex0 := alTail(pr)
				sig := xalModSplitDefunSig(alTail(alTail(alTail(f))))
				hasret := alAt(sig, 0)
				return xalLetOk(
					(rr(func() any { if alTruthy(hasret) { return xalModRwRetSig(alAt(sig, 1), lex0, env2) }; return alCons(true, nil) }()))(br(xalModRwContractsBody(alAt(sig, 4), lex0, env2, nil))),
					func() any {
						withcap := func() any { if alTruthy(alAt(sig, 2)) { return alCons(alAt(sig, 3), br) }; return br }()
						nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(rr, withcap)) }; return withcap }()
						return alCons(true, alCons(alHead(f), alCons(alCons(nf, cr), alCons(alHead(pr), nrest))))
					}(),
				)
			}(),
		),
	)
}

// True for a `def` whose generic header carries a Wave-T15 `:where` constraint tail.
func xalModWhereDefP(f any) any {
	return alAnd(
		xalProperListP(f),
		func() any {
			return alAnd(
				pairp(alTail(f)),
				func() any {
					return alAnd(
						pairp(alHead(alTail(f))),
						func() any {
							return alAnd(
								xalProperListP(alHead(alTail(f))),
								func() any {
									return (symbolp(alHead(alHead(alTail(f)))) &&
										(!(alHead(alHead(alTail(f))) == nil)) &&
										(!(member(alSym(":where"), alTail(alHead(alTail(f)))) == nil)))
								},
							)
						},
					)
				},
			)
		},
	)
}

// True for a `def` whose header carries a `(tyvar Trait ...)` trait constraint.
func xalModConstrainedDefP(f any) any {
	return alAnd(
		xalProperListP(f),
		func() any {
			return alAnd(
				pairp(alTail(f)),
				func() any {
					return alAnd(
						pairp(alHead(alTail(f))),
						func() any {
							return alAnd(
								xalProperListP(alHead(alTail(f))),
								func() any {
									return alAnd(
										symbolp(alHead(alHead(alTail(f)))),
										func() any {
											return alAnd(
												(!(alHead(alHead(alTail(f))) == nil)),
												func() any {
													return xalT9cHasConstraintP(alTail(alHead(alTail(f))))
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

// Flattens `(module ...)` blocks and `(import ...)` forms into qualified top-level forms matching compiler semantics.
func xalModRwTopList(forms any, env any, stk any, acc any) any {
	if (forms == nil) {
		if (stk == nil) {
			return alCons(true, reverse(acc))
		} else {
			top := alHead(stk)
			return xalModRwTopList(alTail(top), alHead(top), alTail(stk), acc)
		}
	} else {
		f := alHead(forms)
		curmod := alAt(env, 0)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "module") {
				mname := stringDowncase(alStr(alHead(alTail(f))))
				mrec := alGet(alAt(env, 6), mname)
				menv := []any{
					mname,
					alAt(mrec, 1),
					alAt(mrec, 2),
					alAt(mrec, 3),
					map[any]any{},
					map[any]any{},
					alAt(env, 6),
					nil,
					alAt(env, 8),
				}
				return xalModRwTopList(alTail(alTail(f)), menv, alCons(alCons(env, alTail(forms)), stk), acc)
			} else if alEqual(hn, "import") {
				return xalLetOk(
					(ir(xalModProcessImport(f, curmod, alAt(env, 1), alAt(env, 4), alAt(env, 5), alAt(env, 6))))(),
					func() any {
						nenv := []any{
							curmod,
							alAt(env, 1),
							alAt(env, 2),
							alAt(env, 3),
							alHead(ir),
							alTail(ir),
							alAt(env, 6),
							nil,
							alAt(env, 8),
						}
						return xalModRwTopList(alTail(forms), nenv, stk, acc)
					}(),
				)
			} else if alEqual(hn, "export") {
				if (curmod == nil) {
					return xalModRwTopList(alTail(forms), env, stk, alCons(f, acc))
				} else {
					return xalModRwTopList(alTail(forms), env, stk, acc)
				}
			} else if alEqual(hn, "type") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 3))) {
					return alCons(nil, "Type error: malformed type alias")
				} else {
					return xalLetOk(
						hr(xalParseTypeAliasHeaderChecked(alHead(alTail(f))))(),
						func() any {
							tpset := xalModStrListToMap(alAt(hr, 2), map[any]any{})
							nhdr := xalModRwTopHdr(alHead(alTail(f)), curmod)
							return xalLetOk(
								(tr(xalModRwType(nth(2, f), tpset, env)))(),
								xalModRwTopList(alTail(forms), env, stk, alCons([]any{alSym("type"), nhdr, tr}, acc)),
							)
						}(),
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if (alTruthy(xalModWhereDefP(f)) || alTruthy(xalModConstrainedDefP(f))) {
					return xalLetOk(
						(gr(xalModRwGenericDef(f, env)))(),
						xalModRwTopList(alTail(forms), env, stk, alCons(gr, acc)),
					)
				} else {
					return xalLetOk(
						(dr(xalModRwDefForm(f, env)))(),
						xalModRwTopList(alTail(forms), env, stk, alCons(dr, acc)),
					)
				}
			} else if (alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) {
				return xalLetOk(
					(lr(xalModRwLawForm(f, env)))(),
					xalModRwTopList(alTail(forms), env, stk, alCons(lr, acc)),
				)
			} else if alEqual(hn, "trait") {
				return xalLetOk(
					(tr(xalModRwTraitForm(f, env)))(),
					xalModRwTopList(alTail(forms), env, stk, alCons(tr, acc)),
				)
			} else if alEqual(hn, "impl") {
				return xalLetOk(
					(ir(xalModRwImplForm(f, env)))(),
					xalModRwTopList(alTail(forms), env, stk, alCons(ir, acc)),
				)
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hdr := func() any { if pairp(alTail(f)) { return xalParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if (hdr == nil) {
					return alCons(nil, "Module error: invalid struct definition")
				} else {
					tparams := alAt(hdr, 2)
					tpset := xalModStrListToMap(tparams, map[any]any{})
					allTm := xalModAllTypesEnv(env)
					symTm := xalModToSymTmap(mapKeys(allTm), allTm, map[any]any{})
					fields := xalDefstructRawFieldsWith(alTail(alTail(f)), symTm, tparams)
					nhdr := xalModRwTopHdr(alHead(alTail(f)), curmod)
					return xalLetOk(
						(fr(xalModRwStructFields(fields, tpset, env, nil)))(),
						xalModRwTopList(alTail(forms), env, stk, alCons(alCons(alHead(f), alCons(nhdr, fr)), acc)),
					)
				}
			} else if alEqual(hn, "data") {
				hdr := func() any { if pairp(alTail(f)) { return xalParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if (hdr == nil) {
					return alCons(nil, "Module error: invalid data definition")
				} else {
					tpset := xalModStrListToMap(alAt(hdr, 2), map[any]any{})
					nhdr := xalModRwTopHdr(alHead(alTail(f)), curmod)
					return xalLetOk(
						(vr(xalModRwDataVars(alTail(alTail(f)), curmod, tpset, env, nil)))(),
						xalModRwTopList(alTail(forms), env, stk, alCons(alCons(alSym("data"), alCons(nhdr, vr)), acc)),
					)
				}
			} else if alEqual(hn, "defvar") {
				if (!(xalProperListLen(f) == 3)) {
					return xalModRwTopList(alTail(forms), env, stk, alCons(f, acc))
				} else {
					nv := func() any { if (curmod == nil) { return alHead(alTail(f)) }; return alSym(alCat(curmod, "/", stringDowncase(alStr(alHead(alTail(f)))))) }()
					return xalLetOk(
						(rr(xalModRwExpr(nth(2, f), nil, env)))(),
						xalModRwTopList(alTail(forms), env, stk, alCons([]any{alHead(f), nv, rr}, acc)),
					)
				}
			} else {
				return xalLetOk(
					(er(xalModRwExpr(f, nil, env)))(),
					xalModRwTopList(alTail(forms), env, stk, alCons(er, acc)),
				)
			}
		} else {
			return xalLetOk(
				(er(xalModRwExpr(f, nil, env)))(),
				xalModRwTopList(alTail(forms), env, stk, alCons(er, acc)),
			)
		}
	}
}

// Top-level module flattener: collects modules, checks import cycles, validates exports, and rewrites all forms.
func xalExpandModules(forms any) any {
	if (!alTruthy(xalModHasFormsP(forms))) {
		return alCons(true, forms)
	} else {
		topSymTmap := xalModCollectBodyTnames(forms, map[any]any{})
		return xalLetOk(
			col(
				xalModCollectLoop(
					forms,
					topSymTmap,
					map[any]any{},
					nil,
					map[any]any{},
					map[any]any{},
					map[any]any{},
				),
			)(_cyc(xalModCheckCycles(alAt(col, 1), alAt(col, 0)))),
			func() any {
				env0 := []any{
					nil,
					alAt(col, 2),
					alAt(col, 3),
					alAt(col, 4),
					map[any]any{},
					map[any]any{},
					alAt(col, 0),
					nil,
					alAt(col, 3),
				}
				return xalModRwTopList(forms, env0, nil, nil)
			}(),
		)
	}
}

// True for an exact borrow head name (lowercased), never a prefix: `&rest` and `&open` are not borrows.
func xalT18cLeanBorHeadP(s any) bool {
	return (stringp(s) &&
		(alEqual(s, "&vec") ||
			alEqual(s, "&map") ||
			alEqual(s, "&record") ||
			alEqual(s, "&strbuf") ||
			alEqual(s, "&i64-vec") ||
			alEqual(s, "&f64-vec") ||
			alEqual(s, "&f32-vec") ||
			alEqual(s, "&i32-vec") ||
			alEqual(s, "&u8-vec")))
}

// The base type of a borrow type (`(&vec T)` -> `(vec T)`, `&strbuf` -> `strbuf`); any other type unchanged.
func xalT18cLeanEraseType(ty any) any {
	if (symbolp(ty) && (!(ty == nil)) && alTruthy(xalT18cLeanBorHeadP(stringDowncase(alStr(ty))))) {
		return alSym(alSub(alStr(ty), 1, alLen(alStr(ty))))
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xalT18cLeanBorHeadP(stringDowncase(alStr(alHead(ty)))))) {
		return alCons(alSym(alSub(alStr(alHead(ty)), 1, alLen(alStr(alHead(ty))))), alTail(ty))
	} else {
		return ty
	}
}

// Reverses `acc` in front of an (improper) tail.
func xalT18cLeanRevTail(acc any, tail any) any {
	if (acc == nil) {
		return tail
	} else {
		return xalT18cLeanRevTail(alTail(acc), alCons(alHead(acc), tail))
	}
}

// A parameter list with the top-level type of every `(name Type ...)` parameter erased.
func xalT18cLeanEraseParams(ps any, acc any) any {
	if (!pairp(ps)) {
		return xalT18cLeanRevTail(acc, ps)
	} else {
		p := alHead(ps)
		return xalT18cLeanEraseParams(
			alTail(ps),
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xalT18cLeanEraseType(alHead(alTail(p))), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// One top-level form with borrow parameter types erased (`def` / `def-` and long forms; `module` bodies).
func xalT18cLeanEraseForm(f any) any {
	if (!(pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil)) && pairp(alTail(f)))) {
		return f
	} else {
		h := stringDowncase(alStr(alHead(f)))
		if ((alEqual(h, "def") || alEqual(h, "def-") || alEqual(h, "defun") || alEqual(h, "defun-local")) &&
			pairp(alTail(alTail(f)))) {
			return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(xalT18cLeanEraseParams(alHead(alTail(alTail(f))), nil), alTail(alTail(alTail(f))))))
		} else if alEqual(h, "module") {
			return alCons(alHead(f), alCons(alHead(alTail(f)), xalT18cLeanEraseForms(alTail(alTail(f)), nil)))
		} else {
			return f
		}
	}
}

// Every top-level form with borrow parameter types erased.
func xalT18cLeanEraseForms(forms any, acc any) any {
	if (!pairp(forms)) {
		return xalT18cLeanRevTail(acc, forms)
	} else {
		return xalT18cLeanEraseForms(alTail(forms), alCons(xalT18cLeanEraseForm(alHead(forms)), acc))
	}
}

// Self-test source using `&` borrow parameters (`bor` t) or the same program with plain base types (`bor` nil).
func xalT18cLeanStSrc(bor bool) string {
	return alCat("(def rd ((v ", func() any { if alTruthy(bor) { return "(&vec i64)" }; return "(vec i64)" }(), ") (m ", func() any { if alTruthy(bor) { return "(&map str i64)" }; return "(map str i64)" }(), ")) -> i64\n", "  (+ (len v) (map-get-or m \"k\" 0)))\n", "(def- tot ((v ", func() any { if alTruthy(bor) { return "(&vec i64)" }; return "(vec i64)" }(), ") (i i64) (acc i64)) -> i64\n", "  (if (>= i (len v)) acc (tot v (+ i 1) (+ acc 1))))\n")
}

// Wave-T18 self-check: extracting a program with `&` borrow parameters gives byte-identical Lean to the same program
// with plain base types (the erasure is exact), and a borrow type outside a parameter fails closed.
// !caps: !io
func xalStT18cLeanErasure() bool {
	pb := xalParseLispGuarded(xalT18cLeanStSrc(true))
	pp := xalParseLispGuarded(xalT18cLeanStSrc(nil))
	pf := xalParseLispGuarded("(struct S (a (&vec i64)))\n(def f ((s S)) -> i64 1)\n")
	ok := alAnd(
		alHead(pb),
		func() any {
			return alAnd(
				alHead(pp),
				func() any {
					return alAnd(
						alHead(pf),
						func() any {
							return func() any {
								ok1, r1, _, _ := xalTranslateProgramRoots(xalT18cLeanEraseForms(alTail(pb), nil), "T18c", nil, nil)
								ok2, r2, _, _ := xalTranslateProgramRoots(alTail(pp), "T18c", nil, nil)
								ok3, _, _, _ := xalTranslateProgramRoots(xalT18cLeanEraseForms(alTail(pf), nil), "T18c", nil, nil)
								return alAnd(
									ok1,
									func() any {
										return alAnd(ok2, func() any { return (alEqual(r1, r2) && (ok3 == nil)) })
									},
								)
							}()
						},
					)
				},
			)
		},
	)
	print(alCat(func() any { if alTruthy(ok) { return "[PASS] " }; return "[FAIL] " }(), "Wave-T18 & borrow erasure: borrow program extracts byte-identically to its base-type twin; a borrow field fails closed"))
	return ok
}

