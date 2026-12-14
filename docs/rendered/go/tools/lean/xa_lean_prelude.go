// [Alien pure view (go) | 129 fns, 0 structs | 0 effectful]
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

// Expands type aliases in one type expression with a shared step/node budget, rejecting cycles, arity errors, and DoS blowups.
func xalTaExpandTypeBudget(ty any, taenv any, subst any, active any, depth any, budget any) any {
	amap := func() any { if pairp(taenv) { return alHead(taenv) }; return taenv }()
	tmap := func() any { if pairp(taenv) { return alTail(taenv) }; return nil }()
	if (budget <= 0) {
		return alCons(nil, "Type error: type alias expansion limit exceeded")
	} else if (depth <= 0) {
		return alCons(nil, "Type error: type alias expansion depth exceeded")
	} else if (ty == nil) {
		return alCons(true, alCons(nil, alWrap((budget - 1))))
	} else if symbolp(ty) {
		b1 := alWrap((budget - 1))
		if ((!(subst == nil)) && alHas(subst, ty)) {
			val := alGet(subst, ty)
			b2 := xalTaChargeSize([]any{val}, b1)
			if (b2 < 0) {
				return alCons(nil, "Type error: type alias expansion limit exceeded")
			} else {
				return alCons(true, alCons(val, b2))
			}
		} else if ((!(amap == nil)) && alHas(amap, ty)) {
			arec := alGet(amap, ty)
			atps := alAt(arec, 1)
			atarget := alAt(arec, 2)
			if (!(atps == nil)) {
				return alCons(nil, alCat("Type error: type alias ", alStr(ty), " expects ", alStr(xalProperListLen(atps)), " type arguments, got 0"))
			} else if alHas(active, ty) {
				return alCons(nil, alCat("Type error: cyclic type alias involving ", alStr(ty)))
			} else {
				return xalTaExpandTypeBudget(
					atarget,
					taenv,
					map[any]any{},
					alPut(active, ty, true),
					alWrap((depth - 1)),
					b1,
				)
			}
		} else {
			return alCons(true, alCons(ty, b1))
		}
	} else if (pairp(ty) &&
		alTruthy(xalProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		(!(alTruthy(xalnTagP(ty, true))))) {
		hd := alHead(ty)
		args := alTail(ty)
		n := xalProperListLen(args)
		s := xalUnbangTypeStr(hd)
		b1 := alWrap((budget - 1))
		if (alEq(hd, alSym("quote")) || alTruthy(xalT18CtrTypeP(ty))) {
			return alCons(true, alCons(ty, b1))
		} else if alTruthy(xalT14RefTypeP(ty)) {
			return xalLetOk(
				(er(xalTaExpandTypeBudget(alHead(alTail(ty)), taenv, subst, active, depth, b1)))(),
				alCons(true, alCons(alCons(hd, alCons(alHead(er), alTail(alTail(ty)))), alTail(er))),
			)
		} else if alEqual(s, "?") {
			if (!(n == 1)) {
				return alCons(nil, alCat("Type error: nullable type ? expects 1 type argument, got ", alStr(n)))
			} else {
				return xalLetOk(
					(er(xalTaExpandTypeBudget(alHead(args), taenv, subst, active, depth, b1)))(),
					alCons(true, alCons(xalTaMakeOpt(alHead(er)), alTail(er))),
				)
			}
		} else if alEqual(s, "pid") {
			if (!(n == 1)) {
				return alCons(nil, alCat("Type error: pid type expects 1 type argument, got ", alStr(n)))
			} else {
				return xalLetOk(
					(er(xalTaExpandTypeBudget(alHead(args), taenv, subst, active, depth, b1)))(),
					alCons(true, alCons([]any{alSym("pid"), alHead(er)}, alTail(er))),
				)
			}
		} else if alEqual(s, "or") {
			if (n < 2) {
				return alCons(nil, alCat("Type error: union type or expects at least 2 type arguments, got ", alStr(n)))
			} else {
				return xalLetOk(
					(eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, nil)))(flat(xalTaFlattenOr(alHead(eargs), nil, nil))),
					func() any {
						hasNil := alHead(flat)
						mems := alTail(flat)
						if (mems == nil) {
							return alCons(nil, "Type error: union type or cannot contain only nil")
						} else if alTruthy(hasNil) {
							if (alTail(mems) == nil) {
								return alCons(true, alCons(xalTaMakeOpt(alHead(mems)), alTail(eargs)))
							} else {
								return alCons(true, alCons([]any{alSym("?"), alCons(alSym("or"), mems)}, alTail(eargs)))
							}
						} else if (alTail(mems) == nil) {
							return alCons(true, alCons(alHead(mems), alTail(eargs)))
						} else {
							return alCons(true, alCons(alCons(alSym("or"), mems), alTail(eargs)))
						}
					}(),
				)
			}
		} else if alEqual(s, "tuple") {
			if (n < 1) {
				return alCons(nil, "Type error: tuple type expects at least 1 type argument")
			} else {
				return xalLetOk(
					(eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, nil)))(),
					alCons(true, alCons(alCons(hd, alHead(eargs)), alTail(eargs))),
				)
			}
		} else if alEqual(s, "values") {
			if (n < 1) {
				return alCons(nil, "Type error: values type expects at least 1 type argument")
			} else {
				return xalLetOk(
					(eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, nil)))(),
					alCons(true, alCons(alCons(hd, alHead(eargs)), alTail(eargs))),
				)
			}
		} else if alEqual(s, "future") {
			if (!(n == 1)) {
				return alCons(nil, alCat("Type error: future type expects 1 type argument, got ", alStr(n)))
			} else {
				return xalLetOk(
					(er(xalTaExpandTypeBudget(alHead(args), taenv, subst, active, depth, b1)))(),
					alCons(true, alCons([]any{hd, alHead(er)}, alTail(er))),
				)
			}
		} else if (alEqual(s, "fn") || alEqual(s, "function")) {
			if (((n == 2) || (n == 3)) && alTruthy(xalProperListP(alHead(args)))) {
				return xalLetOk(
					(ep(xalTaExpandTypeListBudget(alHead(args), taenv, subst, active, depth, b1, nil)))(er(xalTaExpandTypeBudget(alHead(alTail(args)), taenv, subst, active, depth, alTail(ep)))),
					func() any {
						if (n == 2) {
							return alCons(true, alCons([]any{hd, alHead(ep), alHead(er)}, alTail(er)))
						} else {
							se := xalTaSubstEff(nth(2, args), subst)
							b2 := xalTaChargeSize([]any{se}, alTail(er))
							if (b2 < 0) {
								return alCons(nil, "Type error: type alias expansion limit exceeded")
							} else {
								return alCons(true, alCons([]any{hd, alHead(ep), alHead(er), se}, b2))
							}
						}
					}(),
				)
			} else {
				return alCons(nil, alCat("Type error: malformed function type ", formatSexp(ty)))
			}
		} else if ((!(subst == nil)) && alHas(subst, hd)) {
			return alCons(nil, alCat("Type error: type parameter ", alStr(hd), " cannot take type arguments"))
		} else if ((!(amap == nil)) && alHas(amap, hd)) {
			arec := alGet(amap, hd)
			atps := alAt(arec, 1)
			atarget := alAt(arec, 2)
			expected := xalProperListLen(atps)
			if (expected == 0) {
				return alCons(nil, alCat("Type error: type alias ", alStr(hd), " takes no type arguments"))
			} else if (!(n == expected)) {
				return alCons(nil, alCat("Type error: type alias ", alStr(hd), " expects ", alStr(expected), " type arguments, got ", alStr(n)))
			} else if alHas(active, hd) {
				return alCons(nil, alCat("Type error: cyclic type alias involving ", alStr(hd)))
			} else {
				return xalLetOk(
					(eargs(
						xalTaExpandAppArgsBudget(
							args,
							xalTmapEntryFromParams(atps),
							taenv,
							subst,
							active,
							alWrap((depth - 1)),
							b1,
							nil,
						),
					))(),
					func() any {
						subst2 := xalTaBindSubst(atps, alHead(eargs), map[any]any{})
						return xalTaExpandTypeBudget(
							atarget,
							taenv,
							subst2,
							alPut(active, hd, true),
							alWrap((depth - 1)),
							alTail(eargs),
						)
					}(),
				)
			}
		} else {
			ent := func() any { if (tmap == nil) { return nil }; return alGet(tmap, hd) }()
			if (pairp(ent) && (n == xalProperListLen(ent))) {
				return xalLetOk(
					(eargs(xalTaExpandAppArgsBudget(args, ent, taenv, subst, active, depth, b1, nil)))(),
					alCons(true, alCons(alCons(hd, xalT14StoreAdtArgs(hd, alHead(eargs), amap)), alTail(eargs))),
				)
			} else {
				return xalLetOk(
					(eargs(xalTaExpandTypeListBudget(args, taenv, subst, active, depth, b1, nil)))(),
					alCons(true, alCons(alCons(hd, alHead(eargs)), alTail(eargs))),
				)
			}
		}
	} else {
		return alCons(true, alCons(ty, alWrap((budget - 1))))
	}
}

// Expands type aliases in one type expression under a fresh 4096-node expansion budget.
func xalTaExpandType(ty any, amap any, subst any, active any, depth any) any {
	return xalLetOk(
		(r(xalTaExpandTypeBudget(ty, amap, subst, active, depth, 4096)))(),
		alCons(true, alHead(r)),
	)
}

// Expands type aliases across parameter annotations and refinement predicates of a function or lambda header.
func xalTaExpandParams(ps any, amap any, subst any, depth any, acc any) any {
	if (ps == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(ps)) {
		return alCons(true, xalAppendFast(reverse(acc), ps))
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 2) && symbolp(alHead(p))) {
			return xalLetOk(
				(et(xalTaExpandType(alHead(alTail(p)), amap, subst, map[any]any{}, depth)))(),
				xalTaExpandParams(alTail(ps), amap, subst, depth, alCons([]any{alHead(p), et}, acc)),
			)
		} else if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 3) && symbolp(alHead(p))) {
			return xalLetOk(
				(et(xalTaExpandType(alHead(alTail(p)), amap, subst, map[any]any{}, depth)))(ep(xalTaExpandExpr(nth(2, p), amap, subst, depth))),
				xalTaExpandParams(alTail(ps), amap, subst, depth, alCons([]any{alHead(p), et, ep}, acc)),
			)
		} else {
			return xalTaExpandParams(alTail(ps), amap, subst, depth, alCons(p, acc))
		}
	}
}

// Expands type aliases inside typed `let`/`let*`/`par-let` bindings and their initializer expressions.
func xalTaExpandLetBinds(bnds any, amap any, subst any, depth any, acc any) any {
	if (bnds == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(bnds)
		if (pairp(b) && alTruthy(xalProperListP(b)) && (xalProperListLen(b) == 2)) {
			lhs := alHead(b)
			rhs := alHead(alTail(b))
			return xalLetOk(
				(elhs(
					func() any {
						if (pairp(lhs) &&
							alTruthy(xalProperListP(lhs)) &&
							(xalProperListLen(lhs) == 2) &&
							symbolp(alHead(lhs))) {
							return xalLetOk(
								(et(xalTaExpandType(alHead(alTail(lhs)), amap, subst, map[any]any{}, depth)))(),
								alCons(true, []any{alHead(lhs), et}),
							)
						} else {
							return alCons(true, lhs)
						}
					}(),
				))(erhs(xalTaExpandExpr(rhs, amap, subst, depth))),
				xalTaExpandLetBinds(alTail(bnds), amap, subst, depth, alCons([]any{elhs, erhs}, acc)),
			)
		} else {
			return xalTaExpandLetBinds(alTail(bnds), amap, subst, depth, alCons(b, acc))
		}
	}
}

// Expands type aliases inside typed `bind`/`mv-let` binder lists while leaving bare variable symbols intact.
func xalTaExpandMvBinders(bnds any, amap any, subst any, depth any, acc any) any {
	if (bnds == nil) {
		return alCons(true, reverse(acc))
	} else {
		b := alHead(bnds)
		if (pairp(b) && alTruthy(xalProperListP(b)) && (xalProperListLen(b) == 2) && symbolp(alHead(b))) {
			return xalLetOk(
				(et(xalTaExpandType(alHead(alTail(b)), amap, subst, map[any]any{}, depth)))(),
				xalTaExpandMvBinders(alTail(bnds), amap, subst, depth, alCons([]any{alHead(b), et}, acc)),
			)
		} else {
			return xalTaExpandMvBinders(alTail(bnds), amap, subst, depth, alCons(b, acc))
		}
	}
}

// Expands type annotations nested inside `cond` clause tests and bodies.
func xalTaExpandCondCls(cls any, amap any, subst any, depth any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xalProperListP(cl))) {
			return xalLetOk(
				(ecl(xalTaExpandExprList(cl, amap, subst, depth, nil)))(),
				xalTaExpandCondCls(alTail(cls), amap, subst, depth, alCons(ecl, acc)),
			)
		} else {
			return xalTaExpandCondCls(alTail(cls), amap, subst, depth, alCons(cl, acc))
		}
	}
}

// Expands type annotations nested inside `case` clause bodies while leaving datum keys intact.
func xalTaExpandCaseCls(cls any, amap any, subst any, depth any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xalProperListP(cl)) && pairp(alTail(cl))) {
			return xalLetOk(
				(eb(xalTaExpandExprList(alTail(cl), amap, subst, depth, nil)))(),
				xalTaExpandCaseCls(alTail(cls), amap, subst, depth, alCons(alCons(alHead(cl), eb), acc)),
			)
		} else {
			return xalTaExpandCaseCls(alTail(cls), amap, subst, depth, alCons(cl, acc))
		}
	}
}

// Expands type annotations nested inside `match` `:when` guards and arm bodies while preserving patterns.
func xalTaExpandMatchCls(cls any, amap any, subst any, depth any, acc any) any {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else {
		cl := alHead(cls)
		sr := xalSplitMatchClause(cl)
		if (alAt(sr, 0) == nil) {
			return xalTaExpandMatchCls(alTail(cls), amap, subst, depth, alCons(cl, acc))
		} else {
			pat := alAt(sr, 1)
			hasg := alAt(sr, 2)
			guard := alAt(sr, 3)
			body := alAt(sr, 4)
			return xalLetOk(
				(eg(func() any { if alTruthy(hasg) { return xalTaExpandExpr(guard, amap, subst, depth) }; return alCons(true, nil) }()))(eb(xalTaExpandExprList(body, amap, subst, depth, nil))),
				func() any {
					ncl := func() any { if alTruthy(hasg) { return alCons(pat, alCons(alSym(":when"), alCons(eg, eb))) }; return alCons(pat, eb) }()
					return xalTaExpandMatchCls(alTail(cls), amap, subst, depth, alCons(ncl, acc))
				}(),
			)
		}
	}
}

// Expands type aliases across a list of expressions.
func xalTaExpandExprList(xs any, amap any, subst any, depth any, acc any) any {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(ex(xalTaExpandExpr(alHead(xs), amap, subst, depth)))(),
			xalTaExpandExprList(alTail(xs), amap, subst, depth, alCons(ex, acc)),
		)
	}
}

// Recursively expands type aliases inside typed `let`/`lambda` annotations within an expression without altering quoted datums.
func xalTaExpandExpr(expr any, amap any, subst any, depth any) any {
	if ((!pairp(expr)) || (!alTruthy(xalProperListP(expr)))) {
		return alCons(true, expr)
	} else if (!symbolp(alHead(expr))) {
		return xalTaExpandExprList(expr, amap, subst, depth, nil)
	} else {
		hd := alHead(expr)
		args := alTail(expr)
		if (alEq(hd, alSym("quote")) || alEq(hd, alSym("__xa_vec_lit"))) {
			return alCons(true, expr)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("let*")) || alEq(hd, alSym("par-let"))) &&
			pairp(args) &&
			alTruthy(xalProperListP(alHead(args)))) {
			return xalLetOk(
				(eb(xalTaExpandLetBinds(alHead(args), amap, subst, depth, nil)))(ebd(xalTaExpandExprList(alTail(args), amap, subst, depth, nil))),
				alCons(true, alCons(hd, alCons(eb, ebd))),
			)
		} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) && pairp(args) && pairp(alTail(args))) {
			return xalLetOk(
				(eb(func() any { if alTruthy(xalProperListP(alHead(args))) { return xalTaExpandMvBinders(alHead(args), amap, subst, depth, nil) }; return alCons(true, alHead(args)) }()))(
					ep(xalTaExpandExpr(alHead(alTail(args)), amap, subst, depth)),
					ebd(xalTaExpandExprList(alTail(alTail(args)), amap, subst, depth, nil)),
				),
				alCons(true, alCons(hd, alCons(eb, alCons(ep, ebd)))),
			)
		} else if (alEq(hd, alSym("lambda")) && pairp(args) && alTruthy(xalProperListP(alHead(args)))) {
			return xalLetOk(
				(ep(xalTaExpandParams(alHead(args), amap, subst, depth, nil)))(),
				func() any {
					rest := alTail(args)
					if (pairp(rest) &&
						alTruthy(xalArrowSymP(alHead(rest))) &&
						pairp(alTail(rest)) &&
						pairp(alTail(alTail(rest)))) {
						return xalLetOk(
							(ert(xalTaExpandType(alHead(alTail(rest)), amap, subst, map[any]any{}, depth)))(ebd(xalTaExpandExprList(alTail(alTail(rest)), amap, subst, depth, nil))),
							alCons(true, alCons(hd, alCons(ep, alCons(alHead(rest), alCons(ert, ebd))))),
						)
					} else {
						return xalLetOk(
							(ebd(xalTaExpandExprList(rest, amap, subst, depth, nil)))(),
							alCons(true, alCons(hd, alCons(ep, ebd))),
						)
					}
				}(),
			)
		} else if alEq(hd, alSym("cond")) {
			return xalLetOk(
				(ec(xalTaExpandCondCls(args, amap, subst, depth, nil)))(),
				alCons(true, alCons(hd, ec)),
			)
		} else if (alEq(hd, alSym("case")) && pairp(args)) {
			return xalLetOk(
				(es(xalTaExpandExpr(alHead(args), amap, subst, depth)))(ec(xalTaExpandCaseCls(alTail(args), amap, subst, depth, nil))),
				alCons(true, alCons(hd, alCons(es, ec))),
			)
		} else if (alEq(hd, alSym("match")) && pairp(args)) {
			return xalLetOk(
				(es(xalTaExpandExpr(alHead(args), amap, subst, depth)))(ec(xalTaExpandMatchCls(alTail(args), amap, subst, depth, nil))),
				alCons(true, alCons(hd, alCons(es, ec))),
			)
		} else {
			return xalLetOk(
				(ea(xalTaExpandExprList(args, amap, subst, depth, nil)))(),
				alCons(true, alCons(hd, ea)),
			)
		}
	}
}

// Expands type aliases across field type annotations of a `struct` or `data` variant.
func xalTaExpandStructFields(fields any, amap any, subst any, depth any, acc any) any {
	if (fields == nil) {
		return alCons(true, reverse(acc))
	} else {
		fld := alHead(fields)
		if (pairp(fld) &&
			alTruthy(xalProperListP(fld)) &&
			(xalProperListLen(fld) == 2) &&
			symbolp(alHead(fld))) {
			return xalLetOk(
				(et(xalTaExpandType(alHead(alTail(fld)), amap, subst, map[any]any{}, depth)))(),
				xalTaExpandStructFields(alTail(fields), amap, subst, depth, alCons([]any{alHead(fld), et}, acc)),
			)
		} else {
			return xalTaExpandStructFields(alTail(fields), amap, subst, depth, alCons(fld, acc))
		}
	}
}

// Expands type aliases across all variant field types of a `data` declaration.
func xalTaExpandDataVars(vs any, amap any, subst any, depth any, acc any) any {
	if (vs == nil) {
		return alCons(true, reverse(acc))
	} else {
		v := alHead(vs)
		if (pairp(v) && alTruthy(xalProperListP(v)) && symbolp(alHead(v))) {
			return xalLetOk(
				(ef(xalTaExpandStructFields(alTail(v), amap, subst, depth, nil)))(),
				xalTaExpandDataVars(alTail(vs), amap, subst, depth, alCons(alCons(alHead(v), ef), acc)),
			)
		} else {
			return xalTaExpandDataVars(alTail(vs), amap, subst, depth, alCons(v, acc))
		}
	}
}

// Pre-scans top-level forms to validate `def`/`type` headers and index type aliases, `struct`/`data` param kinds, and Wave 1 tparams.
func xalTaCollectLoop(forms any, amap any, aorder any, baseTmap any, allTmap any, sdTparams any) any {
	if (forms == nil) {
		return alCons(true, []any{amap, reverse(aorder), baseTmap, allTmap, xalTmapWithTparams(allTmap, sdTparams)})
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "type") {
				if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 3))) {
					return alCons(nil, "Type error: malformed type alias (expected (type Name Target) or (type (Name tp1 ...) Target))")
				} else {
					return xalLetOk(
						hr(xalParseTypeAliasHeaderChecked(alHead(alTail(f))))(),
						func() any {
							aname := alAt(hr, 0)
							allPs := alAt(hr, 1)
							vtps := alAt(hr, 2)
							eps := alAt(hr, 3)
							ar := xalTmapEntryFromParams(allPs)
							if alHas(amap, aname) {
								return alCons(nil, alCat("Type error: duplicate type alias ", alStr(aname)))
							} else if alHas(baseTmap, aname) {
								return alCons(nil, alCat("Type error: type alias ", alStr(aname), " conflicts with type declaration"))
							} else {
								return xalTaCollectLoop(
									alTail(forms),
									alPut(amap, aname, []any{aname, allPs, nth(2, f), vtps, eps}),
									alCons(aname, aorder),
									baseTmap,
									alPut(allTmap, aname, ar),
									sdTparams,
								)
							}
						}(),
					)
				}
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct") || alEqual(hn, "data")) {
				if (alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2)) {
					hdr := xalParseTypeHeader(alHead(alTail(f)))
					if (hdr == nil) {
						return alCons(nil, alCat("Type error: invalid ", hn, " header ", formatSexp(alHead(alTail(f)))))
					} else {
						tn := alAt(hdr, 0)
						tps := alAt(hdr, 2)
						ar := xalTmapEntryFromParams(alAt(hdr, 1))
						if alHas(amap, tn) {
							return alCons(nil, alCat("Type error: type alias ", alStr(tn), " conflicts with type declaration"))
						} else {
							return xalTaCollectLoop(
								alTail(forms),
								amap,
								aorder,
								alPut(baseTmap, tn, ar),
								alPut(allTmap, tn, ar),
								xalRevAppend(tps, sdTparams),
							)
						}
					}
				} else {
					return xalTaCollectLoop(alTail(forms), amap, aorder, baseTmap, allTmap, sdTparams)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if (alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 2)) {
					return xalLetOk(
						_hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(),
						xalTaCollectLoop(alTail(forms), amap, aorder, baseTmap, allTmap, sdTparams),
					)
				} else {
					return xalTaCollectLoop(alTail(forms), amap, aorder, baseTmap, allTmap, sdTparams)
				}
			} else {
				return xalTaCollectLoop(alTail(forms), amap, aorder, baseTmap, allTmap, sdTparams)
			}
		} else {
			return xalTaCollectLoop(alTail(forms), amap, aorder, baseTmap, allTmap, sdTparams)
		}
	}
}

// Validates every declared type alias for direct/mutual cycles, arity errors, undeclared effect vars, and well-formed expanded targets.
func xalTaValidateAll(aorder any, amap any, baseTmap any, allTmap any) any {
	if (aorder == nil) {
		return alCons(true, nil)
	} else {
		aname := alHead(aorder)
		arec := alGet(amap, aname)
		allPs := alAt(arec, 1)
		atarget := alAt(arec, 2)
		vtps := alAt(arec, 3)
		eps := alAt(arec, 4)
		epset := func() any { if (eps == nil) { return nil }; return xalModStrListToMap(eps, map[any]any{}) }()
		idSubst := xalTaIdSubst(allPs, map[any]any{})
		taenv := alCons(amap, allTmap)
		return xalLetOk(
			(et(xalTaExpandType(atarget, taenv, idSubst, alPut(map[any]any{}, aname, true), 64)))(),
			func() any {
				if ((!(et == nil)) &&
					(!(alEq(et, true))) &&
					(!(alEq(et, alSym("_")))) &&
					alTruthy(xalTypeExprPWithEff(et, xalTmapWithTparams(baseTmap, vtps), epset, true, nil))) {
					return xalTaValidateAll(alTail(aorder), amap, baseTmap, allTmap)
				} else {
					return alCons(nil, alCat("Type error: invalid target type in type alias ", alStr(aname)))
				}
			}(),
		)
	}
}

// Rewrites all top-level declarations and expressions with type aliases expanded, dropping `(type ...)` forms.
func xalTaRwFormsLoop(forms any, amap any, allTmap any, wave1Tmap any, acc any) any {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else {
		f := alHead(forms)
		taenv := alCons(amap, allTmap)
		if (pairp(f) && alTruthy(xalProperListP(f)) && symbolp(alHead(f)) && (!(alHead(f) == nil))) {
			hn := stringDowncase(alStr(alHead(f)))
			if alEqual(hn, "type") {
				return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, acc)
			} else if alEqual(hn, "export") {
				return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
			} else if (alEqual(hn, "struct") || alEqual(hn, "defstruct")) {
				hdr := func() any { if pairp(alTail(f)) { return xalParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if (hdr == nil) {
					return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
				} else {
					allPs := alAt(hdr, 1)
					tparams := alAt(hdr, 2)
					subst := xalTaIdSubst(allPs, map[any]any{})
					fields := xalDefstructRawFieldsWith(alTail(alTail(f)), allTmap, tparams)
					return xalLetOk(
						(ef(xalTaExpandStructFields(fields, taenv, subst, 64, nil)))(),
						func() any {
							nf := func() any { if (pairp(ef) && (alTail(ef) == nil) && pairp(alHead(ef))) { return []any{alHead(f), alHead(alTail(f)), ef} }; return alCons(alHead(f), alCons(alHead(alTail(f)), ef)) }()
							return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(nf, acc))
						}(),
					)
				}
			} else if alEqual(hn, "data") {
				hdr := func() any { if pairp(alTail(f)) { return xalParseTypeHeader(alHead(alTail(f))) }; return nil }()
				if (hdr == nil) {
					return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
				} else {
					subst := xalTaIdSubst(alAt(hdr, 1), map[any]any{})
					return xalLetOk(
						(ev(xalTaExpandDataVars(alTail(alTail(f)), taenv, subst, 64, nil)))(),
						xalTaRwFormsLoop(
							alTail(forms),
							amap,
							allTmap,
							wave1Tmap,
							alCons(alCons(alSym("data"), alCons(alHead(alTail(f)), ev)), acc),
						),
					)
				}
			} else if (alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local")) {
				if ((xalProperListLen(f) < 4) || (!(alTruthy(xalProperListP(nth(2, f)))))) {
					return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
				} else {
					return xalLetOk(
						hr(xalParseDefunHeaderChecked(alHead(alTail(f))))(),
						func() any {
							tparams := alAt(hr, 1)
							eparams := alAt(hr, 2)
							epset := func() any { if (eparams == nil) { return nil }; return xalModStrListToMap(eparams, map[any]any{}) }()
							subst := xalTaIdSubst(xalAppendFast(tparams, eparams), map[any]any{})
							tmapFn := func() any { if (tparams == nil) { return wave1Tmap }; return xalTmapWithTparams(allTmap, tparams) }()
							resIsTp := xalTparamsHasNameP(tparams, "result")
							return xalLetOk(
								(ep(xalTaExpandParams(nth(2, f), taenv, subst, 64, nil)))(),
								func() any {
									sig := xalModSplitDefunSig(alTail(alTail(alTail(f))))
									hasret := alAt(sig, 0)
									hascap := alAt(sig, 2)
									rawcap := alAt(sig, 3)
									return xalLetOk(
										(er(
											func() any {
												if alTruthy(hasret) {
													rr := xalSplitRetRefinementIn(alAt(sig, 1), tmapFn, epset, resIsTp)
													rt0 := alHead(rr)
													rp0 := alTail(rr)
													return xalLetOk(
														(ert(xalTaExpandType(rt0, taenv, subst, map[any]any{}, 64)))(),
														func() any { if (rp0 == nil) { return alCons(true, ert) }; return xalLetOk((erp(xalTaExpandExpr(rp0, taenv, subst, 64)))(), alCons(true, []any{ert, erp})) }(),
													)
												} else {
													return alCons(true, nil)
												}
											}(),
										))(eb(xalTaExpandExprList(alAt(sig, 4), taenv, subst, 64, nil))),
										func() any {
											withcap := func() any { if alTruthy(hascap) { return alCons(rawcap, eb) }; return eb }()
											nrest := func() any { if alTruthy(hasret) { return alCons(alSym("->"), alCons(er, withcap)) }; return withcap }()
											nf := alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ep, nrest)))
											return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(nf, acc))
										}(),
									)
								}(),
							)
						}(),
					)
				}
			} else if (alEqual(hn, "law") || alEqual(hn, "bidi-law") || alEqual(hn, "verify-theorem")) {
				if alTruthy(xalLawFormValidP(f)) {
					return xalLetOk(
						(el(xalTaExpandExpr(nth(3, f), taenv, map[any]any{}, 64)))(er(xalTaExpandExpr(nth(4, f), taenv, map[any]any{}, 64))),
						xalTaRwFormsLoop(
							alTail(forms),
							amap,
							allTmap,
							wave1Tmap,
							alCons([]any{alHead(f), alHead(alTail(f)), nth(2, f), el, er}, acc),
						),
					)
				} else {
					return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
				}
			} else {
				return xalLetOk(
					(ex(xalTaExpandExpr(f, taenv, map[any]any{}, 64)))(),
					xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(ex, acc)),
				)
			}
		} else {
			return xalTaRwFormsLoop(alTail(forms), amap, allTmap, wave1Tmap, alCons(f, acc))
		}
	}
}

// Fast worklist scan checking whether a target symbol appears anywhere in a parsed form list.
func xalHasSymLoop(stk any, target any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if alEq(e, target) {
			return true
		} else if pairp(e) {
			return xalHasSymLoop(alCons(alHead(e), alCons(alTail(e), rem)), target)
		} else {
			return xalHasSymLoop(rem, target)
		}
	}
}

// Fast worklist scan checking whether `?`, `or`, or `pid` (case-insensitively) appears anywhere in a parsed form list.
func xalHasNormTypeSymLoop(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		rem := alTail(stk)
		if (alEq(e, alSym("?")) || alEq(e, alSym("or")) || alEq(e, alSym("pid"))) {
			return true
		} else if (symbolp(e) && (!(e == nil)) && (!(alEq(e, true)))) {
			s := alStr(e)
			if ((alLen(s) <= 3) &&
				alTruthy(func() any {
					low := stringDowncase(s)
					return (alEqual(low, "or") || alEqual(low, "pid"))
				}())) {
				return true
			} else {
				return xalHasNormTypeSymLoop(rem)
			}
		} else if pairp(e) {
			return xalHasNormTypeSymLoop(alCons(alHead(e), alCons(alTail(e), rem)))
		} else {
			return xalHasNormTypeSymLoop(rem)
		}
	}
}

// Validates function type-parameter headers, expands `(type ...)` aliases, and normalizes `(? (? T))`, `(or ...)`, and `(pid M)` before purity/type checks.
func xalExpandTypeAliases(forms any) any {
	return xalLetOk(
		(col(xalTaCollectLoop(forms, map[any]any{}, nil, map[any]any{}, map[any]any{}, nil)))(),
		func() any {
			amap := alPut(alAt(col, 0), 0, xalT14DataNames(forms, map[any]any{}))
			aorder := alAt(col, 1)
			baseTmap := alAt(col, 2)
			allTmap := alAt(col, 3)
			wave1Tmap := alAt(col, 4)
			if ((aorder == nil) && (!alTruthy(xalHasNormTypeSymLoop([]any{forms})))) {
				return alCons(true, forms)
			} else {
				return xalLetOk(
					(_ok(xalTaValidateAll(aorder, amap, baseTmap, allTmap)))(),
					xalTaRwFormsLoop(forms, amap, allTmap, wave1Tmap, nil),
				)
			}
		}(),
	)
}

// Enforce Lean-extraction purity and type-annotation validity across pre-parsed `defun`, `struct`, `data`, laws, and top-level forms.
func xalVerifyPurityWithParsed(parsed any, tmap any, fnTmap any, allowed any, effects any, vmap any) any {
	if (parsed == nil) {
		return alCons(true, nil)
	} else {
		it := alHead(parsed)
		tag := alAt(it, 0)
		f := alAt(it, 1)
		if alEq(tag, alSym("defun")) {
			drec := alAt(it, 2)
			ftps := alAt(drec, 12)
			feps := alAt(drec, 13)
			hasRest := alAt(drec, 14)
			restName := alAt(drec, 15)
			restTy := alAt(drec, 16)
			epset := func() any { if (feps == nil) { return nil }; return xalModStrListToMap(feps, map[any]any{}) }()
			localFnTmap := func() any { if (ftps == nil) { return fnTmap }; return xalTmapWithTparams(tmap, ftps) }()
			if (!(alAt(drec, 10) == nil)) {
				return alCons(nil, alAt(drec, 10))
			} else if (!(alTruthy(xalCheckOptTypesValidEffP(alAt(drec, 3), localFnTmap, epset, true, nil)) &&
				((alAt(drec, 4) == nil) ||
					alTruthy(xalTypeExprPWithEff(alAt(drec, 4), localFnTmap, epset, true, nil))))) {
				return alCons(nil, alCat("invalid type annotation in defun ", alStr(alAt(drec, 0))))
			} else if (alTruthy(hasRest) &&
				alTruthy(xalTparamsHasNameP(alAt(drec, 1), stringDowncase(alStr(restName))))) {
				return alCons(nil, alCat("Type error: duplicate &rest parameter ", alStr(restName), " in defun ", alStr(alAt(drec, 0))))
			} else if (alTruthy(hasRest) &&
				(!(restTy == nil)) &&
				(!(alTruthy(xalRestListTypeP(restTy, localFnTmap, epset))))) {
				return alCons(nil, alCat("Type error: invalid &rest parameter type in defun ", alStr(alAt(drec, 0))))
			} else if alEq(alAt(drec, 9), alSym("effect")) {
				if ((!(alAt(drec, 6) == nil)) || (!(alAt(drec, 7) == nil)) || (!(alAt(drec, 8) == nil))) {
					return alCons(nil, alCat("Lean verify error: effectful function ", alStr(alAt(drec, 0)), " cannot have requires/ensures/decreases contracts"))
				} else {
					return xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap)
				}
			} else if alTruthy(hasRest) {
				return alCons(nil, alCat("Lean verify error: variadic &rest parameter in defun ", alStr(alAt(drec, 0)), " is unsupported in pure Lean extraction"))
			} else if (!(alTruthy(xalOptTypesPureOkP(alAt(drec, 3))) &&
				((alAt(drec, 4) == nil) || alTruthy(xalTypePureOkP(alAt(drec, 4)))))) {
				return alCons(nil, alCat("purity violation in defun ", alStr(alAt(drec, 0)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"))
			} else {
				fname := alStr(alAt(drec, 0))
				bnd0 := xalT18PureAddTypedParams(alAt(drec, 1), alAt(drec, 3), map[any]any{})
				ensBnd := alPut(bnd0, alSym("result"), true)
				stk0 := xalPurePush(reverse(alAt(drec, 2)), bnd0, nil)
				stk1 := xalPurePush(reverse(alAt(drec, 8)), bnd0, stk0)
				stk2 := xalPurePush(reverse(alAt(drec, 7)), ensBnd, stk1)
				stk3 := xalPurePush(reverse(alAt(drec, 6)), bnd0, stk2)
				return xalLetOk(
					(res(xalCheckExprPureLoop(stk3, alCat("defun ", fname), allowed, effects, vmap, localFnTmap, epset)))(),
					xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap),
				)
			}
		} else if alEq(tag, alSym("struct")) {
			srec := alAt(it, 2)
			tm2 := xalTmapWithTparams(tmap, alAt(srec, 4))
			seps := func() any { if (alLen(srec) >= 6) { return alAt(srec, 5) }; return nil }()
			sepset := func() any { if (seps == nil) { return nil }; return xalModStrListToMap(seps, map[any]any{}) }()
			if (!(alTruthy(xalCheckOptTypesValidEffP(alAt(srec, 2), tm2, sepset, nil, nil)))) {
				return alCons(nil, alCat("invalid type annotation in struct ", alStr(alAt(srec, 0))))
			} else if (!(alTruthy(xalOptTypesPureOkP(alAt(srec, 2))))) {
				return alCons(nil, alCat("purity violation in struct ", alStr(alAt(srec, 0)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"))
			} else {
				return xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap)
			}
		} else if alEq(tag, alSym("data")) {
			darec := alAt(it, 2)
			tm2 := xalTmapWithTparams(tmap, alAt(darec, 2))
			deps := func() any { if (alLen(darec) >= 4) { return alAt(darec, 3) }; return nil }()
			depset := func() any { if (deps == nil) { return nil }; return xalModStrListToMap(deps, map[any]any{}) }()
			if (!(alTruthy(xalCheckVariantsTypesValidEffP(alAt(darec, 1), tm2, depset)))) {
				return alCons(nil, alCat("invalid type annotation in data ", alStr(alAt(darec, 0))))
			} else if (!(alTruthy(xalVariantsTypesPureOkP(alAt(darec, 1))))) {
				return alCons(nil, alCat("purity violation in data ", alStr(alAt(darec, 0)), ": impure concurrency or effectful function type is unsupported in pure Lean extraction"))
			} else {
				return xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap)
			}
		} else if (!pairp(f)) {
			if (vecp(f) || symbolp(f)) {
				return xalLetOk(
					(res(
						xalCheckExprPureLoop(
							[]any{alCons(f, map[any]any{})},
							"top-level",
							allowed,
							effects,
							vmap,
							tmap,
							nil,
						),
					))(),
					xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap),
				)
			} else {
				return xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap)
			}
		} else {
			hd := alHead(f)
			if alTruthy(xalImpureOpP(hd)) {
				return alCons(nil, alCat("purity violation at top level: forbidden impure form (", alStr(hd), " ...)"))
			} else if (alEq(hd, alSym("export")) || alEq(hd, alSym("extern-c")) || alEq(hd, alSym("export-c"))) {
				return xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap)
			} else if (alEq(hd, alSym("law")) || alEq(hd, alSym("bidi-law")) || alEq(hd, alSym("verify-theorem"))) {
				if alTruthy(xalLawFormValidP(f)) {
					lname := alStr(alHead(alTail(f)))
					lbnd := xalPureAddSyms(nth(2, f), map[any]any{})
					stk0 := xalPurePush([]any{nth(4, f), nth(3, f)}, lbnd, nil)
					return xalLetOk(
						(res(xalCheckExprPureLoop(stk0, alCat("law ", lname), allowed, effects, vmap, tmap, nil)))(),
						xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap),
					)
				} else {
					return xalMalformedLaw(f)
				}
			} else {
				return xalLetOk(
					(res(
						xalCheckExprPureLoop(
							[]any{alCons(f, map[any]any{})},
							"top-level",
							allowed,
							effects,
							vmap,
							tmap,
							nil,
						),
					))(),
					xalVerifyPurityWithParsed(alTail(parsed), tmap, fnTmap, allowed, effects, vmap),
				)
			}
		}
	}
}

// Detects top-level declarations that shadow a modeled builtin or special form, which would break soundness.
func xalModeledNameConflict(names any) any {
	if (names == nil) {
		return nil
	} else {
		name := alHead(names)
		if (alTruthy(xalPureBuiltinP(name)) ||
			alTruthy(xalPureSpecialP(name)) ||
			alTruthy(xalUnmodeledBytesP(name))) {
			return name
		} else {
			return xalModeledNameConflict(alTail(names))
		}
	}
}

// Single-pass purity gate and top-level parser that expands type aliases, rejects shadowed modeled operators, verifies purity in a scratch arena, and returns parsed records.
func xalVerifyPurityAndParse(forms0 any) any {
	return xalLetOk(
		t12forms(xalT12DesugarForms(forms0))(forms(xalExpandTypeAliases(t12forms))),
		func() any {
			tmap := xalCollectTypeNamesLoop(forms, map[any]any{})
			ae := xalCollectAllowedOpsLoop(forms, tmap, map[any]any{}, map[any]any{}, nil)
			allowed := alAt(ae, 0)
			effects := alAt(ae, 1)
			parsed := alAt(ae, 2)
			vmap := xalCollectVmapFromParsed(parsed, map[any]any{})
			fnTmap := xalCollectAllTparamsTmap(parsed, tmap)
			conflict := alOr(
				xalModeledNameConflict(mapKeys(allowed)),
				func() any {
					return xalModeledNameConflict(mapKeys(effects))
				},
			)
			if (conflict == nil) {
				okR := func() any {
					// with-arena
					return xalVerifyPurityWithParsed(parsed, tmap, fnTmap, allowed, effects, vmap)
				}()
				if (alHead(okR) == nil) {
					return okR
				} else {
					return alCons(true, alCons(tmap, parsed))
				}
			} else {
				return alCons(nil, alCat("Lean verify error: declaration shadows modeled operator ", alStr(conflict)))
			}
		}(),
	)
}

// Top-level purity-verification pass: collects type/op tables, rejects builtin shadowing, and checks all forms.
func xalVerifyPurityLoop(forms any) any {
	r := xalVerifyPurityAndParse(forms)
	if (alHead(r) == nil) {
		return r
	} else {
		return alCons(true, nil)
	}
}

// Inserts each variant of a `data` declaration into the extractor's variant metadata map.
func xalRegVariantsLoop(tname AlSym, vs []any, tparams XalSymlist, vmap XalSymanyumap) XalSymanyumap {
	if (vs == nil) {
		return vmap
	} else {
		v := alHead(vs)
		vname := alAt(v, 0)
		fields := alAt(v, 1)
		ftypes := alAt(v, 2)
		return xalRegVariantsLoop(
			tname,
			alTail(vs),
			tparams,
			alPut(vmap, vname, []any{tname, vname, fields, ftypes, tparams}),
		)
	}
}

// Registers typed struct field getters and functional updaters in the struct-op dispatch table.
func xalRegStructOpsFields(sn AlSym, fields XalSymlist, ftypes []any, tparams XalSymlist, sopMap XalSymanyumap) XalSymanyumap {
	if (fields == nil) {
		return sopMap
	} else {
		fn := alHead(fields)
		ft := alListHeadOr(ftypes, nil)
		gsym := xalStructOpSymGet(sn, fn)
		ssym := xalStructOpSymSet(sn, fn)
		var m1 XalSymanyumap = alPut(sopMap, gsym, []any{alSym("get"), sn, fn, ft, tparams})
		var m2 XalSymanyumap = alPut(m1, ssym, []any{alSym("set"), sn, fn, ft, tparams})
		return xalRegStructOpsFields(
			sn,
			alTail(fields),
			func() any { if pairp(ftypes) { return alTail(ftypes) }; return nil }(),
			tparams,
			m2,
		)
	}
}

// Registers constructor and field ops for typed structs so the typed Lean emitter can lower them directly.
func xalRegStructOps(srec []any, sopMap XalSymanyumap) XalSymanyumap {
	if (alAt(srec, 3) == nil) {
		return sopMap
	} else {
		sn := alAt(srec, 0)
		fields := alAt(srec, 1)
		ftypes := alAt(srec, 2)
		tparams := alAt(srec, 4)
		mksym := xalStructOpSymMake(sn)
		var m1 XalSymanyumap = alPut(sopMap, mksym, []any{alSym("make"), sn, fields, ftypes, tparams})
		return xalRegStructOpsFields(sn, fields, ftypes, tparams, m1)
	}
}

// Partition pre-parsed top-level records into pure defuns, type declarations, laws, and other expressions while indexing def/struct/data/variant/struct-op maps.
func xalCollectParsedLoop(parsed []any, defuns []any, tdecls []any, laws []any, topOther []any, defMap XalSymanyumap, structMap XalSymanyumap, dataMap XalSymanyumap, variantMap XalSymanyumap, sopMap XalSymanyumap) (any, any, any, any, any, any) {
	if (parsed == nil) {
		return reverse(defuns), reverse(tdecls), reverse(laws), defMap, []any{structMap, dataMap, variantMap, sopMap}, reverse(topOther)
	} else {
		it := alHead(parsed)
		tag := alAt(it, 0)
		f := alAt(it, 1)
		if alEq(tag, alSym("defun")) {
			drec := alAt(it, 2)
			if alEq(alAt(drec, 9), alSym("effect")) {
				return xalCollectParsedLoop(
					alTail(parsed),
					defuns,
					tdecls,
					laws,
					topOther,
					defMap,
					structMap,
					dataMap,
					variantMap,
					sopMap,
				)
			} else {
				nm := alAt(drec, 0)
				return xalCollectParsedLoop(
					alTail(parsed),
					alCons(drec, defuns),
					tdecls,
					laws,
					topOther,
					alPut(defMap, nm, drec),
					structMap,
					dataMap,
					variantMap,
					sopMap,
				)
			}
		} else if alEq(tag, alSym("struct")) {
			srec := alAt(it, 2)
			sn := alAt(srec, 0)
			return xalCollectParsedLoop(
				alTail(parsed),
				defuns,
				alCons(alCons(alSym("struct"), srec), tdecls),
				laws,
				topOther,
				defMap,
				alPut(structMap, sn, srec),
				dataMap,
				variantMap,
				xalRegStructOps(srec, sopMap),
			)
		} else if alEq(tag, alSym("data")) {
			darec := alAt(it, 2)
			tn := alAt(darec, 0)
			vs := alAt(darec, 1)
			tps := alAt(darec, 2)
			return xalCollectParsedLoop(
				alTail(parsed),
				defuns,
				alCons(alCons(alSym("data"), darec), tdecls),
				laws,
				topOther,
				defMap,
				structMap,
				alPut(dataMap, tn, darec),
				xalRegVariantsLoop(tn, vs, tps, variantMap),
				sopMap,
			)
		} else if (pairp(f) &&
			(alTruthy(xalnTagP(f, alSym("law"))) ||
				alTruthy(xalnTagP(f, alSym("bidi-law"))) ||
				alTruthy(xalnTagP(f, alSym("verify-theorem")))) &&
			(xalProperListLen(f) >= 5) &&
			symbolp(alHead(alTail(f)))) {
			return xalCollectParsedLoop(
				alTail(parsed),
				defuns,
				tdecls,
				alCons(f, laws),
				topOther,
				defMap,
				structMap,
				dataMap,
				variantMap,
				sopMap,
			)
		} else if (pairp(f) &&
			(alTruthy(xalnTagP(f, alSym("export"))) ||
				alTruthy(xalnTagP(f, alSym("extern-c"))) ||
				alTruthy(xalnTagP(f, alSym("export-c"))))) {
			return xalCollectParsedLoop(
				alTail(parsed),
				defuns,
				tdecls,
				laws,
				topOther,
				defMap,
				structMap,
				dataMap,
				variantMap,
				sopMap,
			)
		} else {
			return xalCollectParsedLoop(
				alTail(parsed),
				defuns,
				tdecls,
				laws,
				alCons(f, topOther),
				defMap,
				structMap,
				dataMap,
				variantMap,
				sopMap,
			)
		}
	}
}

// Prepends an element to a small list only if it is not already present.
func xalAddUniq[A any](x A, xs []A) []A {
	if alTruthy(member(x, xs)) {
		return xs
	} else {
		return alCons(x, xs)
	}
}

// Walks an expression worklist to collect all distinct user-defined functions called in a body.
func xalCollectCallsLoop(stk any, defMap any, acc any) any {
	if (stk == nil) {
		return acc
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if (!pairp(expr)) {
			return xalCollectCallsLoop(rem, defMap, acc)
		} else {
			hd := alHead(expr)
			if (!symbolp(hd)) {
				return xalCollectCallsLoop(xalRevAppend(expr, rem), defMap, acc)
			} else if alEq(hd, alSym("quote")) {
				return xalCollectCallsLoop(rem, defMap, acc)
			} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let")) || alEq(hd, alSym("let*"))) &&
				pairp(alTail(expr))) {
				binds := alHead(alTail(expr))
				body := alTail(alTail(expr))
				stk1 := xalRevAppend(body, rem)
				stk2 := func() any { if alTruthy(xalProperListP(binds)) { return xalPushBindVals(binds, stk1) }; return stk1 }()
				return xalCollectCallsLoop(stk2, defMap, acc)
			} else if ((alEq(hd, alSym("mv-let")) || alEq(hd, alSym("bind"))) &&
				pairp(alTail(expr)) &&
				pairp(alTail(alTail(expr)))) {
				return xalCollectCallsLoop(xalRevAppend(alTail(alTail(expr)), rem), defMap, acc)
			} else if (alEq(hd, alSym("lambda")) && pairp(alTail(expr)) && pairp(alTail(alTail(expr)))) {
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
				return xalCollectCallsLoop(xalRevAppend(body, rem), defMap, acc)
			} else if alEq(hd, alSym("cond")) {
				return xalCollectCallsLoop(xalPushCondClauses(alTail(expr), rem), defMap, acc)
			} else if (alEq(hd, alSym("case")) && pairp(alTail(expr))) {
				scrut := alHead(alTail(expr))
				stk1 := xalPushCaseClauses(alTail(alTail(expr)), rem)
				return xalCollectCallsLoop(alCons(scrut, stk1), defMap, acc)
			} else if (alEq(hd, alSym("match")) && pairp(alTail(expr))) {
				scrut := alHead(alTail(expr))
				mr := xalPushMatchClauses(alTail(alTail(expr)), rem)
				stk1 := func() any { if alTruthy(alHead(mr)) { return alTail(mr) }; return xalPushCaseClauses(alTail(alTail(expr)), rem) }()
				return xalCollectCallsLoop(alCons(scrut, stk1), defMap, acc)
			} else {
				acc1 := func() any { if alHas(defMap, hd) { return xalAddUniq(hd, acc) }; return acc }()
				if alTruthy(xalProperListP(alTail(expr))) {
					return xalCollectCallsLoop(xalRevAppend(alTail(expr), rem), defMap, acc1)
				} else {
					return xalCollectCallsLoop(rem, defMap, acc1)
				}
			}
		}
	}
}

// Omit functions without callees so the SCC pass can skip terminal edges.
func xalBuildCallgraphLoop(defuns []any, defMap any, cg XalSymlistumap) XalSymlistumap {
	if (defuns == nil) {
		return cg
	} else {
		d := alHead(defuns)
		nm := alAt(d, 0)
		body := alAt(d, 2)
		callees := xalCollectCallsLoop(body, defMap, nil)
		return xalBuildCallgraphLoop(
			alTail(defuns),
			defMap,
			func() any { if (callees == nil) { return cg }; return alPut(cg, nm, callees) }(),
		)
	}
}

// Strips direct self-edges from the call graph to isolate cross-function dependencies.
func xalBuildNoselfCgLoop(defuns any, cg any, acc any) any {
	if (defuns == nil) {
		return acc
	} else {
		nm := alAt(alHead(defuns), 0)
		callees := xalRemoveSym(nm, alGet(cg, nm), nil)
		return xalBuildNoselfCgLoop(alTail(defuns), cg, alPut(acc, nm, callees))
	}
}

// Gabow's SCC walk keeps pending edge lists and symbol finish markers on
// the DFS stack. Active vertices retain their preorder until their component
// closes. Candidates contains the possible roots in descending preorder.
// Pops Gabow SCC root candidates with higher preorder numbers when a back-edge merges components.
func xalSccTrim(candidates any, preorder any) any {
	if (cdar(candidates) > preorder) {
		return xalSccTrim(alTail(candidates), preorder)
	} else {
		return candidates
	}
}

// Pops vertices of a multi-node strongly connected component and marks every member as mutually recursive.
func xalSccClose(active any, root any, seen any, cyclic any) any {
	fn := caar(active)
	rest := alTail(active)
	seen1 := alPut(seen, fn, alSym("done"))
	cyclic1 := alPut(cyclic, fn, alSym("mutual"))
	if alEq(fn, root) {
		return []any{rest, seen1, cyclic1}
	} else {
		return xalSccClose(rest, root, seen1, cyclic1)
	}
}

// Tail-recursive Gabow DFS pass over the call graph identifying self-recursive and mutually recursive fns.
func xalSccScan(stack any, cg any, seen any, active any, candidates any, preorder any, cyclic any) any {
	item := alHead(stack)
	rest := alTail(stack)
	if (stack == nil) {
		return alCons(seen, cyclic)
	} else if (item == nil) {
		return xalSccScan(rest, cg, seen, active, candidates, preorder, cyclic)
	} else if symbolp(item) {
		if (!(alEq(item, caar(candidates)))) {
			return xalSccScan(rest, cg, seen, active, candidates, preorder, cyclic)
		} else if alEq(item, caar(active)) {
			return xalSccScan(
				rest,
				cg,
				alPut(seen, item, alSym("done")),
				alTail(active),
				alTail(candidates),
				preorder,
				func() any { if alTruthy(member(item, alGet(cg, item))) { return alPut(cyclic, item, alSym("self")) }; return cyclic }(),
			)
		} else {
			closed := xalSccClose(active, item, seen, cyclic)
			return xalSccScan(
				rest,
				cg,
				alAt(closed, 1),
				alAt(closed, 0),
				alTail(candidates),
				preorder,
				alAt(closed, 2),
			)
		}
	} else {
		fn := alHead(item)
		pending := func() any { if (alTail(item) == nil) { return rest }; return alCons(alTail(item), rest) }()
		index := alGet(seen, fn)
		if numberp(index) {
			return xalSccScan(pending, cg, seen, active, xalSccTrim(candidates, index), preorder, cyclic)
		} else if (index == nil) {
			outgoing := alGet(cg, fn)
			if (outgoing == nil) {
				return xalSccScan(pending, cg, seen, active, candidates, preorder, cyclic)
			} else {
				entry := alCons(fn, preorder)
				return xalSccScan(
					alCons(outgoing, alCons(fn, pending)),
					cg,
					alPut(seen, fn, preorder),
					alCons(entry, active),
					alCons(entry, candidates),
					alWrap((preorder + 1)),
					cyclic,
				)
			}
		} else {
			return xalSccScan(pending, cg, seen, active, candidates, preorder, cyclic)
		}
	}
}

// A root whose callees are all leaves cannot be in a component with a cycle.
func xalSccNonterminalEdgeP(edges any, cg any) any {
	return alAnd(
		(!(edges == nil)),
		func() any {
			return alOr(alHas(cg, alHead(edges)), func() any { return xalSccNonterminalEdgeP(alTail(edges), cg) })
		},
	)
}

// Launches Gabow SCC scans from each unvisited function that has at least one non-leaf callee.
func xalFindCyclesLoop(defuns any, cg any, seen any, cyclic any) any {
	if (defuns == nil) {
		return cyclic
	} else {
		fn := alAt(alHead(defuns), 0)
		outgoing := alGet(cg, fn)
		if ((!(alHas(seen, fn))) && alTruthy(xalSccNonterminalEdgeP(outgoing, cg))) {
			entry := alCons(fn, 1)
			scan := xalSccScan([]any{outgoing, fn}, cg, alPut(seen, fn, 1), []any{entry}, []any{entry}, 2, cyclic)
			return xalFindCyclesLoop(alTail(defuns), cg, alHead(scan), alTail(scan))
		} else {
			return xalFindCyclesLoop(alTail(defuns), cg, seen, cyclic)
		}
	}
}

// Computes the map of all self-recursive and mutually recursive functions requiring termination fuel or wf.
func xalFindCycles(defuns any, cg any) any {
	return xalFindCyclesLoop(defuns, cg, map[any]any{}, map[any]any{})
}

// Add a caller to each callee's reverse edge list, used only when a recursive component exists.
// local
func xalAddCaller(deps XalSymlist, caller AlSym, rev XalSymlistumap) XalSymlistumap {
	if (deps == nil) {
		return rev
	} else {
		callee := alHead(deps)
		callers := alGet(rev, callee)
		return xalAddCaller(alTail(deps), caller, alPut(rev, callee, alCons(caller, callers)))
	}
}

// Reverse the call graph so needs-fuel reaches callers without rescanning unrelated definitions.
// local
func xalReverseCallgraph(fns XalSymlist, cg any, rev XalSymlistumap) XalSymlistumap {
	if (fns == nil) {
		return rev
	} else {
		caller := alHead(fns)
		return xalReverseCallgraph(alTail(fns), cg, xalAddCaller(alGet(cg, caller), caller, rev))
	}
}

// Seed a reachability worklist with the neighbors of already-marked recursive definitions.
// local
func xalFuelSeed(roots XalSymlist, edges any, work XalSymlist) XalSymlist {
	if (roots == nil) {
		return work
	} else {
		return xalFuelSeed(alTail(roots), edges, xalRevAppend(alGet(edges, alHead(roots)), work))
	}
}

// Visit each reached definition once; a non-nil domain limits the walk to fuel-taking functions.
// local
func xalFuelReach(work XalSymlist, edges any, domain any, marked any) any {
	if (work == nil) {
		return marked
	} else {
		name := alHead(work)
		rest := alTail(work)
		if (alHas(marked, name) || ((!(domain == nil)) && (!(alHas(domain, name))))) {
			return xalFuelReach(rest, edges, domain, marked)
		} else {
			return xalFuelReach(xalRevAppend(alGet(edges, name), rest), edges, domain, alPut(marked, name, true))
		}
	}
}

// Partition defuns:
//  1) pure-nonfuel: not in nf (emitted in topological order, NO fuel arg)
//  2) mutual-fuel: in cyc-map OR (in nf and called by some mutual-fuel fn)
//  3) wrapper-fuel: in nf and not in mutual-fuel (emitted after mutual block)
// Compute both fuel closures without changing function emission order or the SCC classification.
// local
func xalFuelClosures(cg any, cyc any) (any, any) {
	if (alLen(cyc) == 0) {
		return cyc, cyc
	} else {
		roots := mapKeys(cyc)
		rev := xalReverseCallgraph(mapKeys(cg), cg, map[any]any{})
		nf := xalFuelReach(xalFuelSeed(roots, rev, nil), rev, nil, cyc)
		mut := xalFuelReach(xalFuelSeed(roots, cg, nil), cg, nf, cyc)
		return nf, mut
	}
}

// Topological sort for acyclic subsets of defuns
// Checks whether all tracked dependencies of a function or type have already been emitted.
func xalDepsReadyP[K any, V any](deps []K, allowed map[K]V, emitted map[K]V) bool {
	if (deps == nil) {
		return true
	} else {
		d := alHead(deps)
		if (alHas(allowed, d) && (!(alHas(emitted, d)))) {
			return nil
		} else {
			return xalDepsReadyP(alTail(deps), allowed, emitted)
		}
	}
}

// Selects the first remaining function whose in-subset callees are already emitted, preserving source order.
func xalTopoPick(rem any, allowed any, emitted any, cg any, skipped any) any {
	if (rem == nil) {
		return alCons(nil, reverse(skipped))
	} else {
		d := alHead(rem)
		nm := alAt(d, 0)
		if alTruthy(xalDepsReadyP(alGet(cg, nm), allowed, emitted)) {
			return alCons(d, xalAppendFast(reverse(skipped), alTail(rem)))
		} else {
			return xalTopoPick(alTail(rem), allowed, emitted, cg, alCons(d, skipped))
		}
	}
}

// Repeatedly picks ready definitions to topologically sort an acyclic subset of functions.
func xalTopoSortLoop(rem any, allowed any, emitted any, cg any, acc any) any {
	if (rem == nil) {
		return reverse(acc)
	} else {
		d0 := alHead(rem)
		nm0 := alAt(d0, 0)
		if alTruthy(xalDepsReadyP(alGet(cg, nm0), allowed, emitted)) {
			return xalTopoSortLoop(alTail(rem), allowed, alPut(emitted, nm0, true), cg, alCons(d0, acc))
		} else {
			pick := xalTopoPick(alTail(rem), allowed, emitted, cg, []any{d0})
			if (alHead(pick) == nil) {
				return xalAppendFast(reverse(acc), rem)
			} else {
				d := alHead(pick)
				nm := alAt(d, 0)
				return xalTopoSortLoop(alTail(pick), allowed, alPut(emitted, nm, true), cg, alCons(d, acc))
			}
		}
	}
}

// Indexes the names of a defun subset into a fast membership map for topological sorting.
func xalBuildAllowedMap(defuns []any, m XalSymuset) XalSymuset {
	if (defuns == nil) {
		return m
	} else {
		return xalBuildAllowedMap(alTail(defuns), alPut(m, alAt(alHead(defuns), 0), true))
	}
}

// Emits an acyclic list of functions in callee-before-caller order required by Lean 4.
func xalTopoSort(defuns any, cg any) any {
	return xalTopoSortLoop(defuns, xalBuildAllowedMap(defuns, map[any]any{}), map[any]any{}, cg, nil)
}

// Type Declaration Validation (duplicate variant / type names) & Dependency Topo-Sort
// Rejects duplicate constructor names across `data` declarations to prevent ambiguous tag/pattern lowering.
func xalCheckDupVariantsInVs(tname any, vs any, seen any) any {
	if (vs == nil) {
		return alCons(true, seen)
	} else {
		vn := alAt(alHead(vs), 0)
		if alHas(seen, vn) {
			return alCons(nil, alCat("duplicate data variant '", alStr(vn), "' in data ", alStr(tname), " (already declared in ", alStr(alGet(seen, vn)), ")"))
		} else {
			return xalCheckDupVariantsInVs(tname, alTail(vs), alPut(seen, vn, tname))
		}
	}
}

// Validates that all struct/data type names and ADT constructor names are globally unique.
func xalCheckDupTdeclsLoop(tdecls any, seenTypes any, seenVariants any) any {
	if (tdecls == nil) {
		return alCons(true, nil)
	} else {
		td := alHead(tdecls)
		kind := alHead(td)
		rec := alTail(td)
		tname := alAt(rec, 0)
		if alHas(seenTypes, tname) {
			return alCons(nil, alCat("duplicate type declaration: ", alStr(tname)))
		} else {
			st2 := alPut(seenTypes, tname, true)
			if alEq(kind, alSym("data")) {
				return xalLetOk(
					(vr(xalCheckDupVariantsInVs(tname, alAt(rec, 1), seenVariants)))(),
					xalCheckDupTdeclsLoop(alTail(tdecls), st2, vr),
				)
			} else {
				return xalCheckDupTdeclsLoop(alTail(tdecls), st2, seenVariants)
			}
		}
	}
}

// Extracts the declared type name from a tagged `(struct . rec)` or `(data . rec)` declaration.
func xalTdeclName(td any) any {
	return alAt(alTail(td), 0)
}

// Maps every declared struct/data type name to t for type-dependency resolution.
func xalBuildTdeclNameMap(tdecls []any, m XalSymuset) XalSymuset {
	if (tdecls == nil) {
		return m
	} else {
		return xalBuildTdeclNameMap(alTail(tdecls), alPut(m, xalTdeclName(alHead(tdecls)), true))
	}
}

// Collects non-self references to user-declared types inside a single type expression.
func xalCollectTyDeps(ty any, selfName any, tmap any, acc any) any {
	if symbolp(ty) {
		if ((!(alEq(ty, selfName))) && alHas(tmap, ty)) {
			return xalAddUniq(ty, acc)
		} else {
			return acc
		}
	} else if (pairp(ty) && alTruthy(xalProperListP(ty))) {
		return xalCollectTylistDeps(ty, selfName, tmap, acc)
	} else {
		return acc
	}
}

// Collects user-type dependencies across a list of field or argument type expressions.
func xalCollectTylistDeps(tys any, selfName any, tmap any, acc any) any {
	if (tys == nil) {
		return acc
	} else {
		return xalCollectTylistDeps(
			alTail(tys),
			selfName,
			tmap,
			xalCollectTyDeps(alHead(tys), selfName, tmap, acc),
		)
	}
}

// Collects user-type dependencies referenced across all variants of a `data` declaration.
func xalCollectVariantsDeps(vs any, selfName any, tmap any, acc any) any {
	if (vs == nil) {
		return acc
	} else {
		return xalCollectVariantsDeps(
			alTail(vs),
			selfName,
			tmap,
			xalCollectTylistDeps(alAt(alHead(vs), 2), selfName, tmap, acc),
		)
	}
}

// Constructs the dependency graph among user-declared struct and data types for emission ordering.
func xalBuildTdeclDeps(tdecls []any, tmap XalSymset, depmap XalSymlistumap) XalSymlistumap {
	if (tdecls == nil) {
		return depmap
	} else {
		td := alHead(tdecls)
		kind := alHead(td)
		rec := alTail(td)
		tn := alAt(rec, 0)
		deps := func() any { if alEq(kind, alSym("data")) { return xalCollectVariantsDeps(alAt(rec, 1), tn, tmap, nil) }; return xalCollectTylistDeps(alAt(rec, 2), tn, tmap, nil) }()
		return xalBuildTdeclDeps(alTail(tdecls), tmap, alPut(depmap, tn, deps))
	}
}

// Picks the next struct/data declaration whose referenced user types have already been emitted.
func xalTdeclTopoPick(rem any, allowed any, emitted any, depmap any, skipped any) any {
	if (rem == nil) {
		return alCons(nil, reverse(skipped))
	} else {
		td := alHead(rem)
		tn := xalTdeclName(td)
		if alTruthy(xalDepsReadyP(alGet(depmap, tn), allowed, emitted)) {
			return alCons(td, xalAppendFast(reverse(skipped), alTail(rem)))
		} else {
			return xalTdeclTopoPick(alTail(rem), allowed, emitted, depmap, alCons(td, skipped))
		}
	}
}

// Topologically sorts type declarations and fails closed on cyclic mutual type dependencies.
func xalTdeclTopoSortLoop(rem any, allowed any, emitted any, depmap any, acc any) any {
	if (rem == nil) {
		return alCons(true, reverse(acc))
	} else {
		pick := xalTdeclTopoPick(rem, allowed, emitted, depmap, nil)
		if (alHead(pick) == nil) {
			return alCons(nil, alCat("cyclic type dependency involving: ", alStr(xalTdeclName(alHead(rem)))))
		} else {
			td := alHead(pick)
			tn := xalTdeclName(td)
			return xalTdeclTopoSortLoop(alTail(pick), allowed, alPut(emitted, tn, true), depmap, alCons(td, acc))
		}
	}
}

// Orders struct and data declarations so Lean sees every referenced type before its dependents.
func xalTopoSortTdecls(tdecls any) any {
	tmap := xalBuildTdeclNameMap(tdecls, map[any]any{})
	depmap := xalBuildTdeclDeps(tdecls, tmap, map[any]any{})
	return xalTdeclTopoSortLoop(tdecls, tmap, map[any]any{}, depmap, nil)
}

// Pure-Int Expression Detector (for optional unboxed Int -> Int sibling emission)
// Returns the 61-bit fixnum wrap modulus 2^61 computed via bigints to avoid fixnum overflow.
func xalFxModConst() any {
	return ((1048576 * 1048576) * 2097152)
}

// Returns the signed 61-bit fixnum half-range 2^60.
func xalFxHalfConst() any {
	return ((1048576 * 1048576) * 1048576)
}

// Recognizes division and modulo operators that require nonzero divisors for total Int companions.
func xalDivOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("/"):
		return true
	case alSym("mod"):
		return true
	case alSym("fx/"):
		return true
	case alSym("fxmod"):
		return true
	default:
		return nil
	}
}

// Distinguishes fixnum division/modulo (whose divisor wraps mod 2^61) from unbounded division.
func xalFxDivOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("fx/"):
		return true
	case alSym("fxmod"):
		return true
	default:
		return nil
	}
}

// Tests whether a literal divisor evaluates to zero (including multiples of 2^61 for fixnum ops).
func xalZeroLitP(expr any, isFx any) any {
	return alAnd(
		numberp(expr),
		func() any {
			return func() any { if alTruthy(isFx) { return (alMod(expr, xalFxModConst()) == 0) }; return (expr == 0) }()
		},
	)
}

// Confirms a divisor is a compile-time nonzero integer literal so unboxed Int lowering cannot divide by zero.
func xalNonzeroLitP(expr any, isFx any) any {
	return (numberp(expr) && (!(alTruthy(xalZeroLitP(expr, isFx)))))
}

// Recognizes integer arithmetic/bitwise operators that strictly accept two arguments.
func xalIntBinOnlyOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
	case alSym("/"):
		return true
	case alSym("mod"):
		return true
	case alSym("fx/"):
		return true
	case alSym("fxmod"):
		return true
	case alSym("fxand"):
		return true
	case alSym("fxor"):
		return true
	case alSym("fxxor"):
		return true
	case alSym("fxshl"):
		return true
	case alSym("fxshr"):
		return true
	case alSym("fxmulhi"):
		return true
	default:
		return nil
	}
}

// Recognizes integer arithmetic and bitwise operators eligible for unboxed Lean `Int` companion emission.
func xalIntArithOpP(op any) any {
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
	case alSym("fx+"):
		return true
	case alSym("fx-"):
		return true
	case alSym("fx*"):
		return true
	case alSym("fx/"):
		return true
	case alSym("fxmod"):
		return true
	case alSym("fxand"):
		return true
	case alSym("fxor"):
		return true
	case alSym("fxxor"):
		return true
	case alSym("fxshl"):
		return true
	case alSym("fxshr"):
		return true
	case alSym("fxmulhi"):
		return true
	default:
		return nil
	}
}

// Recognizes numeric comparison operators eligible as conditions inside unboxed `Int` expressions.
func xalIntCmpOpP(op any) any {
	__xar_case_k := op
	switch __xar_case_k {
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
	case alSym("fx<"):
		return true
	case alSym("fx>"):
		return true
	case alSym("fx<="):
		return true
	case alSym("fx>="):
		return true
	case alSym("fx="):
		return true
	default:
		return nil
	}
}

// Checks whether an `if` test is a binary integer comparison over pure-Int subexpressions.
func xalPureIntCondP(expr any, vars any) any {
	return alAnd(
		pairp(expr),
		func() any {
			return alAnd(
				symbolp(alHead(expr)),
				func() any {
					return alAnd(
						xalIntCmpOpP(alHead(expr)),
						func() any {
							return alAnd(
								(xalProperListLen(expr) == 3),
								func() any {
									return alAnd(
										xalPureIntExprP(nth(1, expr), vars),
										func() any {
											return xalPureIntExprP(nth(2, expr), vars)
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

// Verifies that every argument expression in an integer operator call is pure-Int.
func xalPureIntArgsP(args any, vars any) any {
	if (args == nil) {
		return true
	} else if alTruthy(xalPureIntExprP(alHead(args), vars)) {
		return xalPureIntArgsP(alTail(args), vars)
	} else {
		return nil
	}
}

// Checks that all let/let* bindings in a pure-Int function have integer-compatible types and values.
func xalPureIntBindsP(binds any, vars any, seqP any) any {
	if (binds == nil) {
		return alCons(true, vars)
	} else {
		b := alHead(binds)
		lp := func() any { if (pairp(b) && (xalProperListLen(b) == 2)) { return xalLetLhsParts(alHead(b)) }; return nil }()
		if ((!(lp == nil)) &&
			((alAt(lp, 1) == nil) || alEq(xalScalarKind(alAt(lp, 2)), alSym("int"))) &&
			alTruthy(xalPureIntExprP(alHead(alTail(b)), vars))) {
			return xalPureIntBindsP(
				alTail(binds),
				func() any { if alTruthy(seqP) { return alCons(alAt(lp, 0), vars) }; return vars }(),
				seqP,
			)
		} else {
			return alCons(nil, nil)
		}
	}
}

// Extracts bound variable names from a let binding list to extend the pure-Int variable environment.
func xalBindNames(binds any, acc any) any {
	if (binds == nil) {
		return acc
	} else {
		b := alHead(binds)
		vsym := func() any { if pairp(b) { return xalLetLhsSym(alHead(b)) }; return nil }()
		return xalBindNames(
			alTail(binds),
			func() any { if (vsym == nil) { return acc }; return alCons(vsym, acc) }(),
		)
	}
}

// Decides whether an expression stays strictly within total unboxed `Int` arithmetic for companion emission.
func xalPureIntExprP(expr any, vars any) any {
	if numberp(expr) {
		return true
	} else if symbolp(expr) {
		return (!(member(expr, vars) == nil))
	} else if (!pairp(expr)) {
		return nil
	} else if (!symbolp(alHead(expr))) {
		return nil
	} else if (!alTruthy(xalProperListP(expr))) {
		return nil
	} else {
		hd := alHead(expr)
		len_2 := xalProperListLen(expr)
		if alTruthy(xalDivOpP(hd)) {
			return alAnd(
				(len_2 == 3),
				func() any {
					return alAnd(
						xalNonzeroLitP(nth(2, expr), xalFxDivOpP(hd)),
						func() any {
							return xalPureIntExprP(nth(1, expr), vars)
						},
					)
				},
			)
		} else if alTruthy(xalIntBinOnlyOpP(hd)) {
			return alAnd((len_2 == 3), func() any { return xalPureIntArgsP(alTail(expr), vars) })
		} else if alTruthy(xalIntArithOpP(hd)) {
			return alAnd((len_2 >= 2), func() any { return xalPureIntArgsP(alTail(expr), vars) })
		} else if (alEq(hd, alSym("if")) && (len_2 == 4)) {
			return alAnd(
				xalPureIntCondP(nth(1, expr), vars),
				func() any {
					return alAnd(
						xalPureIntExprP(nth(2, expr), vars),
						func() any {
							return xalPureIntExprP(nth(3, expr), vars)
						},
					)
				},
			)
		} else if ((alEq(hd, alSym("let")) || alEq(hd, alSym("par-let"))) &&
			(len_2 == 3) &&
			alTruthy(xalProperListP(alHead(alTail(expr))))) {
			return alAnd(
				xalLetBindsNoDupP(alHead(alTail(expr)), map[any]any{}),
				func() any {
					return func() any {
						rb := xalPureIntBindsP(alHead(alTail(expr)), vars, nil)
						return alAnd(
							alHead(rb),
							func() any {
								return xalPureIntExprP(nth(2, expr), xalBindNames(alHead(alTail(expr)), vars))
							},
						)
					}()
				},
			)
		} else if (alEq(hd, alSym("let*")) && (len_2 == 3) && alTruthy(xalProperListP(alHead(alTail(expr))))) {
			rb := xalPureIntBindsP(alHead(alTail(expr)), vars, true)
			return alAnd(alHead(rb), func() any { return xalPureIntExprP(nth(2, expr), alTail(rb)) })
		} else {
			return nil
		}
	}
}

// Tests whether a function has a single-expression pure-Int body eligible for an unboxed `_int` sibling.
func xalDefunPureIntP(d any) any {
	params := alAt(d, 1)
	body := alAt(d, 2)
	return alAnd(
		(xalProperListLen(body) == 1),
		func() any {
			return xalPureIntExprP(alHead(body), params)
		},
	)
}

// Identifies Lean 4 reserved words, tactics, and kernel axioms that must be suffixed when sanitizing names.
func xalLeanKeywordP(s any) any {
	n := alLen(s)
	if ((n < 2) || (n > 13)) {
		return nil
	} else {
		__xar_case_k := alAt(s, 0)
		switch __xar_case_k {
		case 97:
			return (alEqual(s, "abbrev") ||
				alEqual(s, "axiom") ||
				alEqual(s, "at") ||
				alEqual(s, "as") ||
				alEqual(s, "admit"))
		case 98:
			return alEqual(s, "by")
		case 99:
			return (alEqual(s, "class") || alEqual(s, "calc") || alEqual(s, "casesOn"))
		case 100:
			return (alEqual(s, "def") || alEqual(s, "do") || alEqual(s, "deriving"))
		case 101:
			return (alEqual(s, "end") ||
				alEqual(s, "else") ||
				alEqual(s, "example") ||
				alEqual(s, "extends") ||
				alEqual(s, "exists") ||
				alEqual(s, "export"))
		case 102:
			return (alEqual(s, "fun") ||
				alEqual(s, "for") ||
				alEqual(s, "from") ||
				alEqual(s, "fuel") ||
				alEqual(s, "false") ||
				alEqual(s, "forall"))
		case 104:
			return (alEqual(s, "have") || alEqual(s, "hiding"))
		case 105:
			return (alEqual(s, "if") ||
				alEqual(s, "in") ||
				alEqual(s, "import") ||
				alEqual(s, "inductive") ||
				alEqual(s, "instance") ||
				alEqual(s, "is"))
		case 108:
			return (alEqual(s, "let") || alEqual(s, "lemma"))
		case 109:
			return (alEqual(s, "match") || alEqual(s, "mutual") || alEqual(s, "macro"))
		case 110:
			return (alEqual(s, "namespace") || alEqual(s, "noncomputable") || alEqual(s, "noConfusion"))
		case 111:
			return (alEqual(s, "open") || alEqual(s, "opaque") || alEqual(s, "of"))
		case 112:
			return (alEqual(s, "partial") ||
				alEqual(s, "private") ||
				alEqual(s, "protected") ||
				alEqual(s, "prop"))
		case 114:
			return (alEqual(s, "return") || alEqual(s, "rec") || alEqual(s, "renaming"))
		case 115:
			return (alEqual(s, "structure") ||
				alEqual(s, "section") ||
				alEqual(s, "show") ||
				alEqual(s, "syntax") ||
				alEqual(s, "set_option") ||
				alEqual(s, "sorry") ||
				alEqual(s, "sorryAx"))
		case 116:
			return (alEqual(s, "then") ||
				alEqual(s, "theorem") ||
				alEqual(s, "try") ||
				alEqual(s, "true") ||
				alEqual(s, "type") ||
				alEqual(s, "to"))
		case 117:
			return (alEqual(s, "universe") || alEqual(s, "using"))
		case 118:
			return alEqual(s, "variable")
		case 119:
			return (alEqual(s, "with") || alEqual(s, "where"))
		default:
			return nil
		}
	}
}

// Checks whether a byte is an ASCII alphanumeric or underscore allowed directly in Lean identifiers.
func xalIsIdentChar(c any) any {
	return (((c >= 97) && (c <= 122)) || ((c >= 65) && (c <= 90)) || ((c >= 48) && (c <= 57)) || (c == 95))
}

// Translates Alien punctuation characters (`-`, `?`, `!`, `+`, etc.) into readable Lean identifier fragments.
func xalSanChar(c any) any {
	if (c == 45) {
		return "_"
	} else if (c == 46) {
		return "_"
	} else if (c == 47) {
		return "_"
	} else if (c == 63) {
		return "_p"
	} else if (c == 33) {
		return "_bang"
	} else if (c == 43) {
		return "_plus"
	} else if (c == 42) {
		return "_star"
	} else if (c == 61) {
		return "_eq"
	} else if (c == 60) {
		return "_lt"
	} else if (c == 62) {
		return "_gt"
	} else {
		return alCat("_c", alStr(c), "_")
	}
}

// Sanitizes each byte of a symbol name into a Lean-safe identifier string.
func xalSanLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return s
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		c := alAt(s, i)
		if alTruthy(xalIsIdentChar(c)) {
			return xalSanLoop(s, alWrap((i + 1)), n, start, acc)
		} else {
			acc1 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
			return xalSanLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(xalSanChar(c), acc1))
		}
	}
}

// Maps an Alien top-level or type symbol to a Lean 4 identifier while avoiding keywords and reserved prefixes.
func xalLeanIdent(sym any) any {
	raw := func() any { if symbolp(sym) { return alStr(sym) }; return sym }()
	san := xalSanLoop(raw, 0, alLen(raw), 0, nil)
	san1 := func() any { if (alLen(san) == 0) { return "v_empty" }; return san }()
	c0 := alAt(san1, 0)
	san2 := func() any { if ((c0 >= 48) && (c0 <= 57)) { return alCat("v_", san1) }; return san1 }()
	san3 := func() any {
		if (alAt(san2, 0) == 95) {
			if (alTruthy(xalStrStartsWithP(san2, "__xal_")) ||
				alTruthy(xalStrStartsWithP(san2, "_xa_result")) ||
				alTruthy(xalStrStartsWithP(san2, "_h_req")) ||
				alEqual(san2, "_h") ||
				alEqual(san2, "_")) {
				return alCat("u", san2)
			} else {
				return san2
			}
		} else {
			return san2
		}
	}()
	if alTruthy(xalLeanKeywordP(san3)) {
		return alCat(san3, "_v")
	} else {
		return san3
	}
}

// Encode lexical identifiers injectively in a namespace reserved by
// xal-lean-ident. A local cannot capture a different local or an emitted helper.
func xalVarEncodeLoop(raw any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return raw
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(raw, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		byte_2 := alAt(raw, i)
		if (alTruthy(xalIsIdentChar(byte_2)) && (!(byte_2 == 95))) {
			return xalVarEncodeLoop(raw, alWrap((i + 1)), n, start, acc)
		} else {
			acc1 := func() any { if (i > start) { return alCons(alSub(raw, start, i), acc) }; return acc }()
			return xalVarEncodeLoop(
				raw,
				alWrap((i + 1)),
				n,
				alWrap((i + 1)),
				alCons(alCat("_", alStr(byte_2), "_"), acc1),
			)
		}
	}
}

// Encodes a local variable name injectively into the `__xal_var_` namespace so locals cannot clash or shadow helpers.
func xalLeanVar(sym any) any {
	raw := alStr(sym)
	return alCat("__xal_var_", xalVarEncodeLoop(raw, 0, alLen(raw), 0, nil))
}

// Escapes quotes, backslashes, and control characters for Lean 4 string literals.
func xalEscLoop(s any, i any, n any, start any, acc any) any {
	if (i >= n) {
		if ((acc == nil) && (start == 0)) {
			return s
		} else {
			acc1 := func() any { if (start < n) { return alCons(alSub(s, start, n), acc) }; return acc }()
			return bytesConcat(reverse(acc1))
		}
	} else {
		c := alAt(s, i)
		esc := func() any {
			__xar_case_k := c
			switch __xar_case_k {
			case 34:
				return "\\\""
			case 92:
				return "\\\\"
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
			return xalEscLoop(s, alWrap((i + 1)), n, start, acc)
		} else {
			acc1 := func() any { if (i > start) { return alCons(alSub(s, start, i), acc) }; return acc }()
			return xalEscLoop(s, alWrap((i + 1)), n, alWrap((i + 1)), alCons(esc, acc1))
		}
	}
}

// Wraps an Alien string in escaped double quotes for Lean 4 source emission.
func xalLeanStr(s any) any {
	return alCat("\"", xalEscLoop(s, 0, alLen(s), 0, nil), "\"")
}

// Injective model tag of a data variant: the length-prefixed type name fixes the type/variant boundary, so
// (data a_b (c)) and (data a (b_c)) get distinct tags (__data_3:a_b:c vs __data_1:a:b_c).  Only this prefix ever
// starts a tag; every other AVal.err message is a short fixed word (type, div0, not-fixnum, ...).
func xalDataTag(ty any, variant any) any {
	return alCat("__data_", alStr(alLen(alStr(ty))), ":", alStr(ty), ":", alStr(variant))
}

// Formats a Lean 4 integer literal, parenthesizing negative numbers to prevent application precedence bugs.
func xalLeanInt(n any) any {
	if (n < 0) {
		return alCat("(", alStr(n), ")")
	} else {
		return alStr(n)
	}
}

// Lists wildcard patterns for every `AVal` constructor to auto-generate off-diagonal `decAVal` branches.
func xalAvalCtorPats() any {
	return []any{
		".nil",
		".int _",
		".float _",
		".str _",
		".sym _",
		".pair _ _",
		".vec _",
		".rawStruct _ _ _",
		".i64vec _",
		".f64vec _",
		".f32vec _",
		".i32vec _",
		".u8vec _",
		".map _",
		".err _",
		".strbuf _",
	}
}

// Prebuild the two fixed fragments of each disequality clause, sharing them across the matrix.
func xalDecavalFragments(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xalDecavalFragments(
			alTail(ps),
			alCons(alCons(alCat("  | ", p, ", "), alCat(p, " => isFalse (by intro h; cases h)\n")), acc),
		)
	}
}

// Emit the off-diagonal clauses in constructor order, omitting the shared diagonal entry.
func xalDecavalOffdiagInner(p1 any, all any, acc any) any {
	if (all == nil) {
		return acc
	} else {
		p2 := alHead(all)
		return xalDecavalOffdiagInner(
			p1,
			alTail(all),
			func() any { if alEq(p1, p2) { return acc }; return alCons(alTail(p2), alCons(alHead(p1), acc)) }(),
		)
	}
}

// Assemble the complete matrix in one final join to keep Lean branch order stable.
func xalDecavalOffdiagLoop(ps any, all any, acc any) any {
	if (ps == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xalDecavalOffdiagLoop(alTail(ps), all, xalDecavalOffdiagInner(alHead(ps), all, acc))
	}
}

// Generate every distinct constructor case so `DecidableEq AVal` needs no overlapping catch-all.
func xalEmitDecavalOffdiag() any {
	ps := xalDecavalFragments(xalAvalCtorPats(), nil)
	return xalDecavalOffdiagLoop(ps, ps, nil)
}

// Wave-T11 `fixnump` prelude chunk: `t` exactly for an exact integer inside Alien's 61-bit tagged-fixnum range
// [-2^60, 2^60 - 1], so a wider BigInt, a float and every non-number are nil and a true `fixnump` test soundly
// narrows an `int` or `num` value into the `i64` domain.
// local
func xalEmitPreludeFix61() string {
	return bytesConcat(
		[]any{
			"@[simp] def aIsFix61 : AVal -> AVal\n",
			"  | AVal.int n => if decide (-1152921504606846976 ≤ n ∧ n ≤ 1152921504606846975) then aTrue else AVal.nil\n",
			"  | _ => AVal.nil\n",
		},
	)
}

// Declare the boxed value type shared by the model and the generated definitions.
// local
func xalEmitPreludeAval() string {
	return bytesConcat(
		[]any{
			"set_option linter.unusedVariables false\n",
			"set_option linter.unusedSectionVars false\n\n",
			"inductive AVal where\n",
			"  | nil : AVal\n",
			"  | int : Int -> AVal\n",
			"  | float : UInt64 -> AVal\n",
			"  | str : List UInt8 -> AVal\n",
			"  | sym : String -> AVal\n",
			"  | pair : AVal -> AVal -> AVal\n",
			"  | vec : List AVal -> AVal\n",
			"  | rawStruct : Nat -> String -> List AVal -> AVal\n",
			"  | i64vec : List Int -> AVal\n",
			"  | f64vec : List UInt64 -> AVal\n",
			"  | f32vec : List UInt32 -> AVal\n",
			"  | i32vec : List Int -> AVal\n",
			"  | u8vec : List Int -> AVal\n",
			"  | map : List (AVal × AVal) -> AVal\n",
			"  | err : String -> AVal\n",
			"  | strbuf : List UInt8 -> AVal\n",
			"  deriving Repr, BEq\n\n",
		},
	)
}

// Emit structural DecidableEq for AVal separately from runtime value equality.
// local
func xalEmitPreludeDecidableEquality() string {
	return bytesConcat(
		[]any{
			"mutual\n",
			"def decAVal : (a b : AVal) -> Decidable (a = b)\n",
			"  | .nil, .nil => isTrue rfl\n",
			"  | .int a, .int b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .float a, .float b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .str a, .str b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .sym a, .sym b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .pair a1 a2, .pair b1 b2 =>\n",
			"    match decAVal a1 b1, decAVal a2 b2 with\n",
			"    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
			"    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
			"    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
			"  | .vec xs, .vec ys =>\n",
			"    match decAValList xs ys with\n",
			"    | isTrue h => isTrue (by subst h; rfl)\n",
			"    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys =>\n",
			"    if hk : k1 = k2 then\n",
			"      if ht : t1 = t2 then\n",
			"        match decAValList xs ys with\n",
			"        | isTrue h => isTrue (by subst hk; subst ht; subst h; rfl)\n",
			"        | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
			"      else isFalse (by intro he; cases he; exact ht rfl)\n",
			"    else isFalse (by intro he; cases he; exact hk rfl)\n",
			"  | .i64vec xs, .i64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .f64vec xs, .f64vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .f32vec xs, .f32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .i32vec xs, .i32vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .u8vec xs, .u8vec ys => if h : xs = ys then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .map xs, .map ys =>\n",
			"    match decAValPairs xs ys with\n",
			"    | isTrue h => isTrue (by subst h; rfl)\n",
			"    | isFalse h => isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .err a, .err b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			"  | .strbuf a, .strbuf b => if h : a = b then isTrue (by subst h; rfl) else isFalse (by intro he; cases he; exact h rfl)\n",
			xalEmitDecavalOffdiag(),
			"def decAValList : (xs ys : List AVal) -> Decidable (xs = ys)\n",
			"  | [], [] => isTrue rfl\n",
			"  | x :: xs, y :: ys =>\n",
			"    match decAVal x y, decAValList xs ys with\n",
			"    | isTrue h1, isTrue h2 => isTrue (by subst h1; subst h2; rfl)\n",
			"    | isFalse h1, _ => isFalse (by intro he; cases he; exact h1 rfl)\n",
			"    | _, isFalse h2 => isFalse (by intro he; cases he; exact h2 rfl)\n",
			"  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
			"def decAValPairs : (xs ys : List (AVal × AVal)) -> Decidable (xs = ys)\n",
			"  | [], [] => isTrue rfl\n",
			"  | (k1, v1) :: xs, (k2, v2) :: ys =>\n",
			"    match decAVal k1 k2, decAVal v1 v2, decAValPairs xs ys with\n",
			"    | isTrue hk, isTrue hv, isTrue hr => isTrue (by subst hk; subst hv; subst hr; rfl)\n",
			"    | isFalse hk, _, _ => isFalse (by intro he; cases he; exact hk rfl)\n",
			"    | _, isFalse hv, _ => isFalse (by intro he; cases he; exact hv rfl)\n",
			"    | _, _, isFalse hr => isFalse (by intro he; cases he; exact hr rfl)\n",
			"  | [], _ :: _ | _ :: _, [] => isFalse (by intro h; cases h)\n",
			"end\n\n",
			"instance : DecidableEq AVal := decAVal\n\n",
		},
	)
}

// Declare the abstract interpreter for unmodelled values and the basic truth predicates.
// local
func xalEmitPreludeInterpretation() string {
	return bytesConcat(
		[]any{
			"instance : Inhabited AVal := ⟨AVal.nil⟩\n",
			"-- Unspecified operations take an explicit interpretation, with no global instance or default result.\n",
			"class AValModel where\n",
			"  unmodelled : String -> AVal -> AVal\n",
			"  isPid : AVal -> Bool\n",
			"  isUnmodelledTag : String -> AVal -> Bool\n\n",
			"variable [AValModel]\n\n",
			"def aUnmodelled (tag : String) (v : AVal) : AVal := AValModel.unmodelled tag v\n\n",
			"-- Arithmetic over two UNVALIDATED ints could operate on floats at runtime; leave its result unspecified.\n",
			"def aUtdInt (op : String) (a b : Int) : Int :=\n",
			"  match aUnmodelled op (AVal.pair (AVal.int a) (AVal.int b)) with\n",
			"  | AVal.int n => n\n",
			"  | _ => 0\n\n",
			"abbrev aTrue : AVal := AVal.sym \"t\"\n",
			"@[simp] def aBool (b : Bool) : AVal := if b then aTrue else AVal.nil\n",
			"@[simp] def aTruth : AVal -> Bool | AVal.nil => false | _ => true\n",
			"@[simp] def aIsErr : AVal -> Bool | AVal.err _ => true | _ => false\n",
			"@[simp] theorem aTruth_aBool (b : Bool) : aTruth (aBool b) = b := by cases b <;> rfl\n\n",
		},
	)
}

// Emit exact arithmetic, wrapped fixnum operations, and scalar comparisons.
// local
func xalEmitPreludeNumbers() string {
	return bytesConcat(
		[]any{
			"@[simp] def aAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a + b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a + Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
			"@[simp] def aSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a - b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a - Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
			"@[simp] def aMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => AVal.int (a * b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a * Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
			"@[simp] def aDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fdiv a b) | AVal.float a, AVal.float b => AVal.float (Float.ofBits a / Float.ofBits b).toBits | _, _ => AVal.err \"type\"\n",
			"@[simp] def aMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if b == 0 then AVal.err \"div0\" else AVal.int (Int.fmod a b) | _, _ => AVal.err \"type\"\n",
			"abbrev aFxModVal : Int := 2305843009213693952\n",
			"abbrev aFxHalf   : Int := 1152921504606846976\n",
			"@[simp] def aIsFix (n : Int) : Bool := decide (n >= -aFxHalf ∧ n < aFxHalf)\n",
			"@[simp] def aFxWrap (n : Int) : Int :=\n",
			"  let m := Int.emod n aFxModVal\n",
			"  if m >= aFxHalf then m - aFxModVal else m\n",
			"@[simp] def aFxAddInt (a b : Int) : Int := aFxWrap (aFxWrap a + aFxWrap b)\n",
			"@[simp] def aFxSubInt (a b : Int) : Int := aFxWrap (aFxWrap a - aFxWrap b)\n",
			"@[simp] def aFxMulInt (a b : Int) : Int := aFxWrap (aFxWrap a * aFxWrap b)\n",
			"-- rt_b_fxmulhi: floor(a * b / 2^60) of the exact product, wrapped like fx* (only -2^60 * -2^60 wraps).\n",
			"@[simp] def aFxMulHiInt (a b : Int) : Int := aFxWrap (Int.fdiv (aFxWrap a * aFxWrap b) aFxHalf)\n",
			"@[simp] def aFxDivInt (a b : Int) : Int :=\n",
			"  let b' := aFxWrap b\n",
			"  if b' == 0 then 0 else aFxWrap (Int.fdiv (aFxWrap a) b')\n",
			"private theorem aFxWrap_of_bounds {n : Int} (h1 : -aFxHalf ≤ n) (h2 : n < aFxHalf) : aFxWrap n = n := by\n",
			"  simp only [aFxWrap, aFxModVal, aFxHalf] at *\n",
			"  by_cases hn : 0 ≤ n\n",
			"  · have hm : Int.emod n 2305843009213693952 = n := Int.emod_eq_of_lt hn (by omega)\n",
			"    rw [hm]; split <;> omega\n",
			"  · have hm : Int.emod n 2305843009213693952 = n + 2305843009213693952 := by\n",
			"      have h1 : Int.emod (n + 2305843009213693952) 2305843009213693952 = Int.emod n 2305843009213693952 :=\n",
			"        Int.add_emod_right n 2305843009213693952\n",
			"      rw [← h1]; exact Int.emod_eq_of_lt (by omega) (by omega)\n",
			"    rw [hm]; split <;> omega\n",
			"private theorem aFxWrap_bound_lo (n : Int) : -aFxHalf ≤ aFxWrap n := by\n",
			"  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
			"  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
			"  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
			"  split <;> omega\n",
			"private theorem aFxWrap_bound_hi (n : Int) : aFxWrap n < aFxHalf := by\n",
			"  simp only [aFxWrap, aFxModVal, aFxHalf]\n",
			"  have h0 : 0 ≤ Int.emod n 2305843009213693952 := Int.emod_nonneg n (by omega)\n",
			"  have h1 : Int.emod n 2305843009213693952 < 2305843009213693952 := Int.emod_lt_of_pos n (by omega)\n",
			"  split <;> omega\n",
			"private theorem aFxWrap_idem (n : Int) : aFxWrap (aFxWrap n) = aFxWrap n :=\n",
			"  aFxWrap_of_bounds (aFxWrap_bound_lo n) (aFxWrap_bound_hi n)\n",
			"private theorem aFxWrap_aFxAddInt (a b : Int) : aFxWrap (aFxAddInt a b) = aFxAddInt a b := aFxWrap_idem _\n",
			"private theorem aFxWrap_aFxSubInt (a b : Int) : aFxWrap (aFxSubInt a b) = aFxSubInt a b := aFxWrap_idem _\n",
			"private theorem aFxWrap_aFxMulInt (a b : Int) : aFxWrap (aFxMulInt a b) = aFxMulInt a b := aFxWrap_idem _\n",
			"private theorem aFxWrap_aFxDivInt (a b : Int) : aFxWrap (aFxDivInt a b) = aFxDivInt a b := by\n",
			"  simp only [aFxDivInt]; split\n",
			"  · exact aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
			"  · exact aFxWrap_idem _\n",
			"private theorem aFxMulInt_of_small {a b : Int} (ha0 : -1000000000 ≤ a) (ha1 : a ≤ 1000000000) (hb0 : -1000000000 ≤ b) (hb1 : b ≤ 1000000000) : aFxMulInt a b = a * b := by\n",
			"  have hwa : aFxWrap a = a := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
			"  have hwb : aFxWrap b = b := aFxWrap_of_bounds (by simp only [aFxHalf]; omega) (by simp only [aFxHalf]; omega)\n",
			"  have h1 : 0 ≤ (1000000000 + a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
			"  have h2 : 0 ≤ (1000000000 - a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
			"  have h3 : (1000000000 + a) * (1000000000 - b) + (1000000000 - a) * (1000000000 + b) = 2000000000000000000 - 2 * (a * b) := by grind\n",
			"  have h4 : 0 ≤ (1000000000 + a) * (1000000000 + b) := Int.mul_nonneg (by omega) (by omega)\n",
			"  have h5 : 0 ≤ (1000000000 - a) * (1000000000 - b) := Int.mul_nonneg (by omega) (by omega)\n",
			"  have h6 : (1000000000 + a) * (1000000000 + b) + (1000000000 - a) * (1000000000 - b) = 2000000000000000000 + 2 * (a * b) := by grind\n",
			"  have hp1 : -aFxHalf ≤ a * b := by simp only [aFxHalf]; omega\n",
			"  have hp2 : a * b < aFxHalf := by simp only [aFxHalf]; omega\n",
			"  simp only [aFxMulInt, hwa, hwb, aFxWrap_of_bounds hp1 hp2]\n",
			"@[simp] def aFxModInt (a b : Int) : Int :=\n",
			"  let b' := aFxWrap b\n",
			"  if b' == 0 then 0 else aFxWrap (Int.fmod (aFxWrap a) b')\n",
			"@[simp] def aFxAndInt (a b : Int) : Int :=\n",
			"  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat &&& (Int.emod b aFxModVal).toNat))\n",
			"@[simp] def aFxOrInt (a b : Int) : Int :=\n",
			"  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ||| (Int.emod b aFxModVal).toNat))\n",
			"@[simp] def aFxXorInt (a b : Int) : Int :=\n",
			"  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat ^^^ (Int.emod b aFxModVal).toNat))\n",
			"@[simp] def aFxShlInt (a b : Int) : Int :=\n",
			"  let s := (Int.emod (aFxWrap b) 64).toNat\n",
			"  aFxWrap (Int.ofNat ((Int.emod a aFxModVal).toNat <<< s))\n",
			"@[simp] def aFxShrInt (a b : Int) : Int :=\n",
			"  let s := (Int.emod (aFxWrap b) 64).toNat\n",
			"  aFxWrap (Int.fdiv (aFxWrap a) ((2 : Int) ^ s))\n",
			"@[simp] def aFxAdd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAddInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxSub : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxSubInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxMul : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxMulHi : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxMulHiInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxDiv : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fdiv a b)) | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxMod : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if !(aIsFix a && aIsFix b) then AVal.err \"not-fixnum\" else if b == 0 then AVal.err \"div0\" else AVal.int (aFxWrap (Int.fmod a b)) | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxAnd : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxAndInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxOr  : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxOrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxXor : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxXorInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxShl : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShlInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxShr : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then AVal.int (aFxShrInt a b) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxShlLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShlInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxShrLit : AVal -> Int -> AVal | AVal.int a, k => if aIsFix a then AVal.int (aFxShrInt a k) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a < b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a < Float.ofBits b) | _, _ => AVal.err \"type\"\n",
			"@[simp] def aGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a > b)) | AVal.float a, AVal.float b => aBool (Float.ofBits b < Float.ofBits a) | _, _ => AVal.err \"type\"\n",
			"@[simp] def aLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a <= b)) | _, _ => AVal.err \"type\"\n",
			"@[simp] def aGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a >= b)) | _, _ => AVal.err \"type\"\n",
			"@[simp] def aNumEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => aBool (decide (a = b)) | AVal.float a, AVal.float b => aBool (Float.ofBits a == Float.ofBits b) | _, _ => AVal.err \"type\"\n",
			"@[simp] def aFxLt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a < b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxGt : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a > b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxLe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a <= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxGe : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a >= b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aFxEq : AVal -> AVal -> AVal | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else AVal.err \"not-fixnum\" | _, _ => AVal.err \"not-fixnum\"\n",
			"@[simp] def aEq : AVal -> AVal -> AVal\n",
			"  | AVal.nil, AVal.nil => aTrue\n",
			"  | AVal.sym a, AVal.sym b => aBool (decide (a = b))\n",
			"  | AVal.int a, AVal.int b => if aIsFix a && aIsFix b then aBool (decide (a = b)) else if aIsFix a || aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
			"  | AVal.nil, _ | _, AVal.nil | AVal.sym _, _ | _, AVal.sym _ => AVal.nil\n",
			"  | AVal.int a, _ => if aIsFix a then AVal.nil else AVal.err \"eq-bigint\"\n",
			"  | _, AVal.int b => if aIsFix b then AVal.nil else AVal.err \"eq-bigint\"\n",
			"  | _, _ => AVal.err \"eq-heap\"\n",
		},
	)
}

// Emit recursive value equality and the NaN scans used by equality and map operations.
// local
func xalEmitPreludeValueEquality() string {
	return bytesConcat(
		[]any{
			"@[simp] def aPairListAny (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
			"  | [] => false\n",
			"  | hd :: tl => p hd || aPairListAny p tl\n",
			"@[simp] def aPairListAll (p : AVal × AVal -> Bool) : List (AVal × AVal) -> Bool\n",
			"  | [] => true\n",
			"  | hd :: tl => p hd && aPairListAll p tl\n",
			"@[simp] def aF64ListEq : List UInt64 -> List UInt64 -> Bool\n",
			"  | [], [] => true\n",
			"  | x :: xs, y :: ys => (Float.ofBits x == Float.ofBits y) && aF64ListEq xs ys\n",
			"  | _, _ => false\n",
			"@[simp] def aF32ListEq : List UInt32 -> List UInt32 -> Bool\n",
			"  | [], [] => true\n",
			"  | x :: xs, y :: ys => ((Float32.ofBits x).toFloat == (Float32.ofBits y).toFloat) && aF32ListEq xs ys\n",
			"  | _, _ => false\n",
			"mutual\n",
			"@[simp] def aValEq : AVal -> AVal -> Bool\n",
			"  | .nil, .nil => true\n",
			"  | .int a, .int b => decide (a = b)\n",
			"  | .float a, .float b => Float.ofBits a == Float.ofBits b\n",
			"  | .str a, .str b => decide (a = b)\n",
			"  | .sym a, .sym b => decide (a = b)\n",
			"  | .pair a1 a2, .pair b1 b2 => aValEq a1 b1 && aValEq a2 b2\n",
			"  | .vec xs, .vec ys => aValListEq xs ys\n",
			"  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2) && aValListEq xs ys\n",
			"  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t') && aValListEq xs ys\n",
			"  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t) && aValListEq xs ys\n",
			"  | .i64vec xs, .i64vec ys => decide (xs = ys)\n",
			"  | .f64vec xs, .f64vec ys => aF64ListEq xs ys\n",
			"  | .f32vec xs, .f32vec ys => aF32ListEq xs ys\n",
			"  | .i32vec xs, .i32vec ys => decide (xs = ys)\n",
			"  | .u8vec xs, .u8vec ys => decide (xs = ys)\n",
			"  | .map xs, .map ys => aMapFwdEq xs ys && aPairListAll (fun q => aMapMemEq xs q.1 q.2) ys\n",
			"  | .err a, .err b => decide (a = b)\n",
			"  | _, _ => false\n",
			"@[simp] def aValListEq : List AVal -> List AVal -> Bool\n",
			"  | [], [] => true\n",
			"  | x :: xs, y :: ys => aValEq x y && aValListEq xs ys\n",
			"  | _, _ => false\n",
			"@[simp] def aMapFwdEq : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
			"  | [], _ => true\n",
			"  | (k, v) :: rest, ys => aPairListAny (fun q => aValEq k q.1 && aValEq v q.2) ys && aMapFwdEq rest ys\n",
			"@[simp] def aMapMemEq : List (AVal × AVal) -> AVal -> AVal -> Bool\n",
			"  | [], _, _ => false\n",
			"  | (k, v) :: rest, k', v' => (aValEq k k' && aValEq v v') || aMapMemEq rest k' v'\n",
			"end\n",
			"@[simp] def aF64IsNaN (b : UInt64) : Bool :=\n",
			"  ((b &&& (0x7FF0000000000000 : UInt64)) == (0x7FF0000000000000 : UInt64)) &&\n",
			"  ((b &&& (0x000FFFFFFFFFFFFF : UInt64)) != (0 : UInt64))\n",
			"@[simp] def aF32IsNaN (b : UInt32) : Bool :=\n",
			"  ((b &&& (0x7F800000 : UInt32)) == (0x7F800000 : UInt32)) &&\n",
			"  ((b &&& (0x007FFFFF : UInt32)) != (0 : UInt32))\n",
			"@[simp] def aF64ListHasNaN : List UInt64 -> Bool\n",
			"  | [] => false\n",
			"  | x :: xs => aF64IsNaN x || aF64ListHasNaN xs\n",
			"@[simp] def aF32ListHasNaN : List UInt32 -> Bool\n",
			"  | [] => false\n",
			"  | x :: xs => aF32IsNaN x || aF32ListHasNaN xs\n",
			"mutual\n",
			"-- A builder is also opaque here: runtime `equal` on a strbuf is unspecified, so every comparison with one\n",
			"-- (equal, case, assoc, member, map keys) stays model-dependent.\n",
			"@[simp] def aHasNaN : AVal -> Bool\n",
			"  | .float b => aF64IsNaN b\n",
			"  | .strbuf _ => true\n",
			"  | .f64vec xs => aF64ListHasNaN xs\n",
			"  | .f32vec xs => aF32ListHasNaN xs\n",
			"  | .pair a b => aHasNaN a || aHasNaN b\n",
			"  | .vec xs => aHasNaNList xs\n",
			"  | .rawStruct _ _ xs => aHasNaNList xs\n",
			"  | .map xs => aHasNaNPairs xs\n",
			"  | _ => false\n",
			"@[simp] def aHasNaNList : List AVal -> Bool\n",
			"  | [] => false\n",
			"  | x :: xs => aHasNaN x || aHasNaNList xs\n",
			"@[simp] def aHasNaNPairs : List (AVal × AVal) -> Bool\n",
			"  | [] => false\n",
			"  | (k, v) :: xs => aHasNaN k || aHasNaN v || aHasNaNPairs xs\n",
			"end\n",
		},
	)
}

// Recognize the length-prefixed marker used for runtime ADT tags.
// local
func xalEmitPreludeDataTagMarker() string {
	return bytesConcat(
		[]any{
			"@[simp] def aIsDataTagStr (s : String) : Bool :=\n",
			"  match s.toList with\n",
			"  | '_' :: '_' :: 'd' :: 'a' :: 't' :: 'a' :: '_' :: _ => true\n",
			"  | _ => false\n",
		},
	)
}

// Emit guarded equality, pattern matching, and basic pair and predicate operations.
// local
func xalEmitPreludeMatching() string {
	return bytesConcat(
		[]any{
			"mutual\n",
			"@[simp] def aHasDataTagIntCmp : AVal -> AVal -> Bool\n",
			"  | .err s, .int _ => aIsDataTagStr s\n",
			"  | .int _, .err s => aIsDataTagStr s\n",
			"  | .pair a1 a2, .pair b1 b2 => aHasDataTagIntCmp a1 b1 || aHasDataTagIntCmp a2 b2\n",
			"  | .vec xs, .vec ys => decide (xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
			"  | .rawStruct _ t xs, .vec (.sym t' :: ys) => decide (t = t' ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
			"  | .vec (.sym t' :: xs), .rawStruct _ t ys => decide (t' = t ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
			"  | .rawStruct k1 t1 xs, .rawStruct k2 t2 ys => decide (k1 = k2 ∧ t1 = t2 ∧ xs.length = ys.length) && aHasDataTagIntCmpList xs ys\n",
			"  | .map xs, .map ys => aHasDataTagIntCmpMap xs ys\n",
			"  | _, _ => false\n",
			"@[simp] def aHasDataTagIntCmpList : List AVal -> List AVal -> Bool\n",
			"  | [], [] => false\n",
			"  | x :: xs, y :: ys => aHasDataTagIntCmp x y || aHasDataTagIntCmpList xs ys\n",
			"  | _, _ => false\n",
			"@[simp] def aHasDataTagIntCmpMap : List (AVal × AVal) -> List (AVal × AVal) -> Bool\n",
			"  | [], _ => false\n",
			"  | (k, v) :: rest, ys => aPairListAny (fun q => aHasDataTagIntCmp k q.1 || aHasDataTagIntCmp v q.2) ys || aHasDataTagIntCmpMap rest ys\n",
			"end\n",
			"@[simp] def aEqual (a b : AVal) : AVal :=\n",
			"  if aHasNaN a || aHasNaN b then aUnmodelled \"equal-nan\" (AVal.pair a b)\n",
			"  else if aHasDataTagIntCmp a b then aUnmodelled \"equal-data-tag\" (AVal.pair a b)\n",
			"  else aBool (aValEq a b)\n",
			"-- An undecidable key comparison yields a marker over the scrutinee AND every remaining key: a 1-element list\n",
			"-- keeps the single-key \"case-opaque\" form expected by `alien-fuzz`'s `aCaseHit_int`, while multi-key lists use\n",
			"-- \"case-opaque-list\" over the remaining vector so neither later keys nor a 1-key vector can collide.\n",
			"@[simp] def aCaseHit (sc : AVal) : List AVal -> AVal\n",
			"  | [] => AVal.nil\n",
			"  | [k] =>\n",
			"    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque\" (AVal.pair sc k)\n",
			"    else if aValEq sc k then aTrue\n",
			"    else AVal.nil\n",
			"  | k :: k2 :: rest =>\n",
			"    if aHasNaN sc || aHasNaN k || aHasDataTagIntCmp sc k then aUnmodelled \"case-opaque-list\" (AVal.pair sc (AVal.vec (k :: k2 :: rest)))\n",
			"    else if aValEq sc k then aTrue\n",
			"    else aCaseHit sc (k2 :: rest)\n",
			"@[simp] def aPatEq (a b : AVal) : Option Bool :=\n",
			"  if aHasNaN a || aHasNaN b || aHasDataTagIntCmp a b then none else some (aValEq a b)\n",
			"@[simp] def aPatAnd : Option Bool -> Option Bool -> Option Bool\n",
			"  | some false, _ => some false\n",
			"  | some true, b => b\n",
			"  | none, some false => some false\n",
			"  | none, _ => none\n",
			"@[simp] def aPatOr : Option Bool -> Option Bool -> Option Bool\n",
			"  | some true, _ => some true\n",
			"  | some false, b => b\n",
			"  | none, _ => none\n",
			"-- Selects a `match` arm from its pattern test: a decided test picks the arm or the fallthrough outright, while\n",
			"-- an undecidable (none) test yields the model-dependent marker u, so BOTH the arm body and the fallthrough stay\n",
			"-- live under `if aTruth ...` and neither side's free variables can be discarded by the model.\n",
			"@[simp] def aPatTake : Option Bool -> AVal -> AVal\n",
			"  | some true, _ => aTrue\n",
			"  | some false, _ => AVal.nil\n",
			"  | none, u => u\n\n",
			"@[simp] def aCons (h t : AVal) : AVal := AVal.pair h t\n",
			"@[simp] def aCar : AVal -> AVal | AVal.pair h _ => h | _ => AVal.nil\n",
			"@[simp] def aListHeadOr : AVal -> AVal -> AVal | AVal.pair h _, _ => h | AVal.nil, d => d | _, _ => AVal.err \"list-head-or\"\n",
			"@[simp] def aCdr : AVal -> AVal | AVal.pair _ t => t | _ => AVal.nil\n",
			"@[simp] def aCadr (x : AVal) : AVal := aCar (aCdr x)\n",
			"@[simp] def aCddr (x : AVal) : AVal := aCdr (aCdr x)\n",
			"@[simp] def aCaar (x : AVal) : AVal := aCar (aCar x)\n",
			"@[simp] def aCdar (x : AVal) : AVal := aCdr (aCar x)\n",
			"@[simp] def aList : List AVal -> AVal | [] => AVal.nil | h :: t => AVal.pair h (aList t)\n",
			"@[simp] def aNull : AVal -> AVal | AVal.nil => aTrue | _ => AVal.nil\n",
			"@[simp] def aNot (x : AVal) : AVal := aBool (!aTruth x)\n",
			"@[simp] def aPairp : AVal -> AVal | AVal.pair _ _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aNumP : AVal -> AVal | AVal.int _ => aTrue | _ => AVal.nil\n",
			xalEmitPreludeFix61(),
			"@[simp] def aSymP : AVal -> AVal | AVal.sym _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aStrP : AVal -> AVal | AVal.str _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aVecP : AVal -> AVal | AVal.vec _ => aTrue | AVal.rawStruct _ _ _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aI64VecP : AVal -> AVal | AVal.i64vec _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aF64VecP : AVal -> AVal | AVal.f64vec _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aF32VecP : AVal -> AVal | AVal.f32vec _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aI32VecP : AVal -> AVal | AVal.i32vec _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aU8VecP : AVal -> AVal | AVal.u8vec _ => aTrue | _ => AVal.nil\n",
			"@[simp] def aMapP : AVal -> AVal | AVal.map _ => aTrue | _ => AVal.nil\n\n",
		},
	)
}

// Emit map operations and the disjoint-key rewrite laws in the equality stage.
// local
func xalEmitPreludeMaps() string {
	return bytesConcat(
		[]any{
			"-- Keep common scalar keys reducible in kernel computations. Compound keys use native structural equality.\n",
			"@[simp] def aKeyEq : AVal -> AVal -> Bool\n",
			"  | .sym x, .sym y => decide (x = y)\n",
			"  | .str x, .str y => decide (x = y)\n",
			"  | .int x, .int y => decide (x = y)\n",
			"  | .nil, .nil => true\n",
			"  | x, y => aValEq x y\n",
			"@[simp] def aMapEmpty : AVal := AVal.map []\n",
			"@[simp] def aMapAnyDataTagCmp (k : AVal) : List (AVal × AVal) -> Bool\n",
			"  | [] => false\n",
			"  | (k', _) :: rest => aHasDataTagIntCmp k k' || aMapAnyDataTagCmp k rest\n",
			"@[simp] theorem aMapAnyDataTagCmp_sym (s : String) (kvs : List (AVal × AVal)) :\n",
			"    aMapAnyDataTagCmp (AVal.sym s) kvs = false := by\n",
			"  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
			"@[simp] theorem aMapAnyDataTagCmp_str (s : List UInt8) (kvs : List (AVal × AVal)) :\n",
			"    aMapAnyDataTagCmp (AVal.str s) kvs = false := by\n",
			"  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
			"@[simp] theorem aMapAnyDataTagCmp_nil (kvs : List (AVal × AVal)) :\n",
			"    aMapAnyDataTagCmp AVal.nil kvs = false := by\n",
			"  induction kvs with | nil => rfl | cons hd tl ih => simp [aMapAnyDataTagCmp, aHasDataTagIntCmp, ih]\n",
			"@[simp] def aMapGetList (k : AVal) : List (AVal × AVal) -> AVal\n",
			"  | [] => AVal.nil\n",
			"  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetList k rest\n",
			"@[simp] def aMapGet : AVal -> AVal -> AVal\n",
			"  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-get-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetList k kvs\n",
			"  | _, _ => AVal.nil\n",
			"@[simp] def aMapGetOrList (k d : AVal) : List (AVal × AVal) -> AVal\n",
			"  | [] => d\n",
			"  | (k', v') :: rest => if aKeyEq k k' then v' else aMapGetOrList k d rest\n",
			"-- Wave-T15: call-by-value `map-get-or` evaluates all three arguments, so an error in any of them propagates\n",
			"-- even when the key is present (a trapping default is never discarded).\n",
			"@[simp] def aMapGetOr : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.err e, _, _ => AVal.err e\n",
			"  | _, AVal.err e, _ => AVal.err e\n",
			"  | _, _, AVal.err e => AVal.err e\n",
			"  | AVal.map kvs, k, d => if aHasNaN k then aUnmodelled \"map-get-or-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-get-or-data-tag\" (AVal.pair (AVal.map kvs) k) else aMapGetOrList k d kvs\n",
			"  | _, _, _ => AVal.err \"map-get-or\"\n",
			"@[simp] def aMapRemoveList (k : AVal) : List (AVal × AVal) -> List (AVal × AVal)\n",
			"  | [] => []\n",
			"  | (k', v') :: rest => if aKeyEq k k' then aMapRemoveList k rest else (k', v') :: aMapRemoveList k rest\n",
			"@[simp] def aMapPut : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.map kvs, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-put-data-tag\" (AVal.pair (AVal.map kvs) (AVal.pair k v)) else AVal.map ((k, v) :: aMapRemoveList k kvs)\n",
			"  | m, k, v => if aHasNaN k then aUnmodelled \"map-put-nan\" (AVal.pair m (AVal.pair k v)) else AVal.map [(k, v)]\n",
			"@[simp] def aMapHasList (k : AVal) : List (AVal × AVal) -> Bool\n",
			"  | [] => false\n",
			"  | (k', _) :: rest => if aKeyEq k k' then true else aMapHasList k rest\n",
			"@[simp] def aMapHas : AVal -> AVal -> AVal\n",
			"  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-has-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-has-data-tag\" (AVal.pair (AVal.map kvs) k) else aBool (aMapHasList k kvs)\n",
			"  | _, _ => AVal.nil\n",
			"@[simp] def aMapDel : AVal -> AVal -> AVal\n",
			"  | AVal.map kvs, k => if aHasNaN k then aUnmodelled \"map-del-nan\" (AVal.pair (AVal.map kvs) k) else if aMapAnyDataTagCmp k kvs then aUnmodelled \"map-del-data-tag\" (AVal.pair (AVal.map kvs) k) else AVal.map (aMapRemoveList k kvs)\n",
			"  | _, _ => AVal.map []\n",
			"@[simp] def aMapLen : AVal -> AVal | AVal.map kvs => AVal.int kvs.length | _ => AVal.nil\n",
			"-- Wave-T15 record predicates: boolean presence, no duplicate keys, and the entry count as a Nat.\n",
			"@[simp] def aMapHasB : AVal -> AVal -> Bool | AVal.map kvs, k => aMapHasList k kvs | _, _ => false\n",
			"@[simp] def aMapNoDupList : List (AVal × AVal) -> Bool\n",
			"  | [] => true\n",
			"  | (k, _) :: rest => !(aMapHasList k rest) && aMapNoDupList rest\n",
			"@[simp] def aMapNoDup : AVal -> Bool | AVal.map kvs => aMapNoDupList kvs | _ => false\n",
			"@[simp] def aMapLenN : AVal -> Nat | AVal.map kvs => kvs.length | _ => 0\n",
			"-- Distinct key classes share no matching stored key.\n",
			"def aKeysDisjoint (k1 k2 : AVal) : Prop :=\n",
			"  aKeyEq k2 k1 = false ∧ ∀ key, aKeyEq k1 key = true → aKeyEq k2 key = false\n",
			"@[simp] theorem aMapGetList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
			"    aMapGetList k2 (aMapRemoveList k1 kvs) = aMapGetList k2 kvs := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k, v⟩ := hd\n",
			"    cases hk : aKeyEq k1 k with\n",
			"    | false => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, ih]\n",
			"    | true => simp [-aKeyEq, aMapGetList, aMapRemoveList, hk, h.2 k hk, ih]\n",
			"@[simp] theorem aMapGetOrList_remove_ne (k1 k2 d : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
			"    aMapGetOrList k2 d (aMapRemoveList k1 kvs) = aMapGetOrList k2 d kvs := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k, v⟩ := hd\n",
			"    cases hk : aKeyEq k1 k with\n",
			"    | false => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, ih]\n",
			"    | true => simp [-aKeyEq, aMapGetOrList, aMapRemoveList, hk, h.2 k hk, ih]\n",
			"@[simp] theorem aMapHasList_remove_ne (k1 k2 : AVal) (kvs : List (AVal × AVal)) (h : aKeysDisjoint k1 k2) :\n",
			"    aMapHasList k2 (aMapRemoveList k1 kvs) = aMapHasList k2 kvs := by\n",
			"  induction kvs with\n",
			"  | nil => rfl\n",
			"  | cons hd tl ih =>\n",
			"    obtain ⟨k, v⟩ := hd\n",
			"    cases hk : aKeyEq k1 k with\n",
			"    | false => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, ih]\n",
			"    | true => simp [-aKeyEq, aMapHasList, aMapRemoveList, hk, h.2 k hk, ih]\n",
		},
	)
}

// Emit vector reads and runtime shape guards for typed values.
// local
func xalEmitPreludeShapes() string {
	return bytesConcat(
		[]any{
			"-- aVecRaw: raw element read (used only by data-constructor tag tests). A data-constructor tag is a runtime-assigned\n",
			"-- numeric id (compilation dependent, printed as a number), modelled by the err marker `AVal.err tag`; aVecRef therefore\n",
			"-- returns the model-dependent aUnmodelled for any err element (a data tag, or the product of a trap).\n",
			"@[simp] def aVecRaw : AVal -> AVal -> AVal\n",
			"  | AVal.err e, _ => AVal.err e\n",
			"  | AVal.vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
			"  | AVal.rawStruct _ tag fs, AVal.int i =>\n",
			"    let xs := AVal.sym tag :: fs\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil else (xs[ridx.toNat]?.getD AVal.nil)\n",
			"  | _, _ => AVal.nil\n",
			"@[simp] def aVecRef (v i : AVal) : AVal :=\n",
			"  match aVecRaw v i with\n",
			"  | AVal.err _ => aUnmodelled \"vec-ref-err\" (AVal.pair v i)\n",
			"  | x => x\n",
			"@[simp] def aPatDataTag (sv : AVal) (tag : String) : Option Bool :=\n",
			"  match aVecRaw sv (AVal.int 0) with\n",
			"  | AVal.err t => if aIsDataTagStr t then some (decide (t = tag)) else some false\n",
			"  | AVal.int _ => none\n",
			"  | _ => some false\n",
			"@[simp] def aVecGetOr (v i d : AVal) : AVal :=\n",
			"  match v, i with\n",
			"  | AVal.err _, _ => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
			"  | AVal.vec xs, AVal.int idx =>\n",
			"    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
			"    if ridx < 0 then d\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | none => d\n",
			"      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
			"      | some x => x\n",
			"  | AVal.vec _, _ => AVal.err \"vec-get-or-index\"\n",
			"  | AVal.rawStruct _ tag fs, AVal.int idx =>\n",
			"    let xs := AVal.sym tag :: fs\n",
			"    let ridx := if idx < 0 then idx + Int.ofNat xs.length else idx\n",
			"    if ridx < 0 then d\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | none => d\n",
			"      | some (AVal.err _) => aUnmodelled \"vec-get-or-err\" (AVal.pair v i)\n",
			"      | some x => x\n",
			"  | AVal.rawStruct _ _ _, _ => AVal.err \"vec-get-or-index\"\n",
			"  | _, _ => AVal.err \"vec-get-or-vec\"\n",
			"@[simp] def aVecLen : AVal -> AVal\n",
			"  | AVal.vec xs => AVal.int xs.length\n",
			"  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
			"  | _ => AVal.nil\n",
			"-- Typed i64 range guards (runtime: a typed i64 parameter / return / struct or data field outside the 61-bit fixnum range\n",
			"-- raises \"i64 overflow\"; all-i64 (raw) struct fields accept the full signed 64-bit range; a non-integer raises a type\n",
			"-- error).  A violated guard yields the unspecified-behaviour marker AVal.err or model-dependent aUnmodelled.\n",
			"@[simp] def aIn61 : AVal -> Bool\n",
			"  | AVal.int n => decide (-1152921504606846976 <= n ∧ n <= 1152921504606846975)\n",
			"  | _ => false\n",
			"@[simp] def aIn64 : AVal -> Bool\n",
			"  | AVal.int n => decide (-9223372036854775808 <= n ∧ n <= 9223372036854775807)\n",
			"  | _ => false\n",
			"-- Wave-T11 exact `int` and numeric `num`: an `int` is an arbitrary-precision mathematical integer with NO\n",
			"-- fix61 range (a typed `int` parameter / return / field only has to BE an integer at runtime), and a `num`\n",
			"-- is the numeric union i64 | int | f64.  Neither carries a 61-bit assumption, so no fx wrap/trap fact is\n",
			"-- ever available from them; the extractor fails closed on every fx op over `int` and on all arithmetic\n",
			"-- over `num` instead of modelling it.\n",
			"@[simp] def aIsInt : AVal -> Bool | AVal.int _ => true | _ => false\n",
			"@[simp] def aIsNum : AVal -> Bool | AVal.int _ => true | AVal.float _ => true | _ => false\n",
			"@[simp] def aGuard (ok : Bool) (v : AVal) : AVal := if ok then v else AVal.err \"i64-range\"\n",
			"@[simp] def aRet61 (v : AVal) : AVal := if aIn61 v then v else AVal.err \"i64-range\"\n",
			"@[simp] def aGuardTy (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"type\" (AVal.pair x v)\n",
			"@[simp] def aGuardUnion (ok : Bool) (x v : AVal) : AVal := if ok then v else aUnmodelled \"union\" (AVal.pair x v)\n",
			"@[simp] def aGuardUnmodelled (tag : String) (x v : AVal) : AVal := aUnmodelled tag (AVal.pair x v)\n",
			"@[simp] def aGuardOptUnmodelled (tag : String) (x v : AVal) : AVal :=\n",
			"  match x with\n",
			"  | AVal.nil => v\n",
			"  | _ => aUnmodelled tag (AVal.pair x v)\n",
			"def aIsPid (v : AVal) : Bool := AValModel.isPid v\n",
		},
	)
}

// Connect the truth predicate to the canonical true and nil values.
// local
func xalEmitPreludeTruthIf() string {
	return bytesConcat([]any{"@[simp] theorem aTruth_if_true_nil (b : Bool) : (match (if b = true then aTrue else AVal.nil) with | AVal.nil => false | _ => true) = b := by cases b <;> rfl\n"})
}

// Emit vector writes and the remaining typed container and data guards.
// local
func xalEmitPreludeShapePredicates() string {
	return bytesConcat(
		[]any{
			"def aIsUnmodelledTag (tag : String) (v : AVal) : Bool := AValModel.isUnmodelledTag tag v\n",
			"@[simp] def aIsBoolMember : AVal -> Bool\n",
			"  | AVal.nil => true\n",
			"  | AVal.sym \"t\" => true\n",
			"  | v => aIsUnmodelledTag \"bool\" v\n",
			"@[simp] def aIsUnion : List (AVal -> Bool) -> AVal -> Bool\n",
			"  | [], _ => false\n",
			"  | p :: ps, v => p v || aIsUnion ps v\n",
			"@[simp] def aIsFloat : AVal -> Bool | AVal.float _ => true | _ => false\n",
			"@[simp] def aVecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.vec xs, AVal.int i, v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.vec xs else AVal.vec (xs.set ridx.toNat v)\n",
			"  | AVal.rawStruct k tag fs, AVal.int i, v =>\n",
			"    let n := fs.length + 1\n",
			"    let ridx := if i < 0 then i + Int.ofNat n else i\n",
			"    if ridx < 0 || ridx >= Int.ofNat n then AVal.err \"oob\"\n",
			"    else if ridx == 0 then AVal.vec (v :: fs)\n",
			"    else\n",
			"      let fs' := fs.set (ridx - 1).toNat v\n",
			"      if k == 0 && aIn64 v then AVal.rawStruct 0 tag fs'\n",
			"      else if k == 1 && aIsFloat v then AVal.rawStruct 1 tag fs'\n",
			"      else AVal.vec (AVal.sym tag :: fs')\n",
			"  | AVal.rawStruct _ _ _, _, _ => AVal.err \"oob\"\n",
			"  | x, _, _ => x\n",
			"@[simp] def aIsStr : AVal -> Bool | AVal.str _ => true | _ => false\n",
			"@[simp] def aIsSym : AVal -> Bool | AVal.sym _ => true | _ => false\n",
			"@[simp] def aIsPair : AVal -> Bool | AVal.pair _ _ => true | _ => false\n",
			"@[simp] def aIsList : AVal -> Bool | AVal.nil => true | AVal.pair _ _ => true | _ => false\n",
			"@[simp] def aIsVec : AVal -> Bool | AVal.vec _ => true | AVal.rawStruct _ _ _ => true | _ => false\n",
			"@[simp] def aIsPvec : AVal -> Bool\n",
			"  | AVal.vec [AVal.sym \"__pvec\", AVal.int cnt, AVal.int sh, root, AVal.vec tail] =>\n",
			"    decide (0 <= cnt ∧ cnt <= 1152921504606846975 ∧ 5 <= sh ∧ sh <= 60 ∧ sh % 5 = 0 ∧ tail.length = 32) &&\n",
			"    (match root with | AVal.nil => true | AVal.vec r => decide (r.length = 32) | _ => false)\n",
			"  | _ => false\n",
			"@[simp] def aIsMap : AVal -> Bool | AVal.map _ => true | _ => false\n",
			"@[simp] def aIsI64Vec : AVal -> Bool | AVal.i64vec _ => true | _ => false\n",
			"@[simp] def aIsF64Vec : AVal -> Bool | AVal.f64vec _ => true | _ => false\n",
			"@[simp] def aIsF32Vec : AVal -> Bool | AVal.f32vec _ => true | _ => false\n",
			"@[simp] def aIsI32Vec : AVal -> Bool | AVal.i32vec _ => true | _ => false\n",
			"@[simp] def aIsU8Vec : AVal -> Bool | AVal.u8vec _ => true | _ => false\n",
			"@[simp] def aIsOpt (p : AVal -> Bool) : AVal -> Bool\n",
			"  | AVal.nil => true\n",
			"  | v => p v\n",
			"@[simp] def aIsTuple (n : Nat) : AVal -> Bool\n",
			"  | AVal.vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"-- Plain-vec length guard matching AOT's subtag-104 check (rejects rawStruct subtags 120/152;\n",
			"-- boxed structs are subtag-104 vectors of nf + 1 elements incl. their slot-0 tag, matching aIsTuple and vec-len).\n",
			"@[simp] def aIsVecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsI64VecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.i64vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsI32VecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.i32vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsU8VecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.u8vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsF64VecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.f64vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsF32VecLen (n : Nat) : AVal -> Bool\n",
			"  | AVal.f32vec xs => decide (xs.length = n)\n",
			"  | _ => false\n",
			"@[simp] def aIsRawStruct (kind : Nat) (tag : String) (nf : Nat) : AVal -> Bool\n",
			"  | AVal.rawStruct k t fs => decide (k = kind ∧ t = tag ∧ fs.length = nf)\n",
			"  | _ => false\n",
			"@[simp] def aIsBoxedStruct (tag : String) (nf : Nat) : AVal -> Bool\n",
			"  | AVal.vec (AVal.sym t :: fs) => decide (t = tag ∧ fs.length = nf)\n",
			"  | _ => false\n",
			"@[simp] def aIsDataTag (tag : String) : AVal -> Bool\n",
			"  | AVal.vec (AVal.err t :: _) => if aIsDataTagStr t then decide (t = tag) else false\n",
			"  | AVal.vec (AVal.int k :: rest) => aIsUnmodelledTag (\"data:\" ++ tag) (AVal.vec (AVal.int k :: rest))\n",
			"  | _ => false\n",
		},
	)
}

// Emit lane-specific vector models without changing the staged module boundary.
// local
func xalEmitPreludeVectors() string {
	return bytesConcat(
		[]any{
			"@[simp] def aI64VecMake : AVal -> AVal -> AVal\n",
			"  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i64vec (List.replicate n.toNat v)\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aPairListToInts : AVal -> List Int\n",
			"  | AVal.pair (AVal.int h) t => h :: aPairListToInts t\n",
			"  | AVal.pair _ t => 0 :: aPairListToInts t\n",
			"  | _ => []\n",
			"@[simp] def aI64VecFromList (xs : AVal) : AVal := AVal.i64vec (aPairListToInts xs)\n",
			"@[simp] def aI64VecLen : AVal -> AVal | AVal.i64vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
			"@[simp] def aI64VecRef : AVal -> AVal -> AVal\n",
			"  | AVal.i64vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | some v => AVal.int v\n",
			"      | none => AVal.nil\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aI64VecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.i64vec xs, AVal.int i, AVal.int v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.i64vec xs else AVal.i64vec (xs.set ridx.toNat v)\n",
			"  | x, _, _ => x\n",
			"@[simp] def aSumInts : List Int -> Int\n",
			"  | [] => 0\n",
			"  | n :: rest => n + aSumInts rest\n",
			"@[simp] def aI64VecSum : AVal -> AVal | AVal.i64vec xs => AVal.int (aSumInts xs) | _ => AVal.err \"type\"\n",
			"@[simp] def aI64VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
			"@[simp] def aI64VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat v\n",
			"@[simp] def aI64VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then 0 else (xs[ridx.toNat]?.getD 0)\n",
			"@[simp] def aI64VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then xs else xs.set ridx.toNat v\n",
			"@[simp] theorem aI64VecLenTyped_set (xs : List Int) (i v : Int) :\n",
			"    aI64VecLenTyped (aI64VecSetTyped xs i v) = aI64VecLenTyped xs := by\n",
			"  unfold aI64VecLenTyped aI64VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
			"@[simp] def aValToFloat : AVal -> Float\n",
			"  | AVal.float bits => Float.ofBits bits\n",
			"  | AVal.int n => Int.toFloat n\n",
			"  | _ => 0.0\n",
			"@[simp] def aValToF64Bits (v : AVal) : UInt64 := (aValToFloat v).toBits\n",
			"@[simp] def aF64VecRef : AVal -> AVal -> AVal\n",
			"  | AVal.f64vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | some b => AVal.float b\n",
			"      | none => AVal.nil\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aF64VecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.f64vec xs, AVal.int i, v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.f64vec xs else AVal.f64vec (xs.set ridx.toNat (aValToF64Bits v))\n",
			"  | x, _, _ => x\n",
			"-- Round an integer's magnitude directly to f32, using the significand's low bit for ties.\n",
			"@[simp] def aIntToF32Bits (n : Int) : UInt32 :=\n",
			"  let mag := n.natAbs\n",
			"  let e := mag.log2\n",
			"  let sign : Nat := if n < 0 then 2147483648 else 0\n",
			"  if mag = 0 then 0\n",
			"  else if e > 127 then UInt32.ofNat (sign + 2139095040)\n",
			"  else\n",
			"    let step := 2 ^ (e - 23)\n",
			"    let q := mag / step\n",
			"    let r := mag % step\n",
			"    let mant := if e < 23 then q * 2 ^ (23 - e)\n",
			"                else if 2 * r > step ∨ (2 * r = step ∧ q % 2 = 1) then q + 1 else q\n",
			"    UInt32.ofNat (sign + (e + 126) * 8388608 + mant)\n",
			"@[simp] def aIntToF32Float (n : Int) : Float := (Float32.ofBits (aIntToF32Bits n)).toFloat\n",
			"@[simp] def aValToF32Bits : AVal -> UInt32\n",
			"  | AVal.int n => aIntToF32Bits n\n",
			"  | v => (aValToFloat v).toFloat32.toBits\n",
			"@[simp] def aI32Wrap (n : Int) : Int :=\n",
			"  let m := n % 4294967296\n",
			"  if m >= 2147483648 then m - 4294967296 else m\n",
			"@[simp] def aU8Wrap (n : Int) : Int := n % 256\n",
			"@[simp] def aF32VecMake : AVal -> AVal -> AVal\n",
			"  | AVal.int n, v => if n < 0 then AVal.nil else AVal.f32vec (List.replicate n.toNat (aValToF32Bits v))\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aPairListToF32Bits : AVal -> List UInt32\n",
			"  | AVal.pair h t => aValToF32Bits h :: aPairListToF32Bits t\n",
			"  | _ => []\n",
			"@[simp] def aF32VecFromList (xs : AVal) : AVal := AVal.f32vec (aPairListToF32Bits xs)\n",
			"@[simp] def aF32VecLen : AVal -> AVal | AVal.f32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
			"@[simp] def aF32VecRef : AVal -> AVal -> AVal\n",
			"  | AVal.f32vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | some b => AVal.float (Float32.ofBits b).toFloat.toBits\n",
			"      | none => AVal.nil\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aF32VecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.f32vec xs, AVal.int i, v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.f32vec xs else AVal.f32vec (xs.set ridx.toNat (aValToF32Bits v))\n",
			"  | x, _, _ => x\n",
			"@[simp] def aF32VecAdd : AVal -> AVal -> AVal\n",
			"  | AVal.f32vec xs, AVal.f32vec ys =>\n",
			"    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
			"    else AVal.f32vec (List.zipWith (fun a b => (Float32.ofBits a + Float32.ofBits b).toBits) xs ys)\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aF32VecScale : AVal -> AVal -> AVal\n",
			"  | AVal.f32vec xs, s =>\n",
			"    let sb := aValToF32Bits s\n",
			"    AVal.f32vec (xs.map (fun a => (Float32.ofBits a * Float32.ofBits sb).toBits))\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aF32VecDot : AVal -> AVal -> AVal\n",
			"  | AVal.f32vec xs, AVal.f32vec ys =>\n",
			"    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
			"    else AVal.float (List.foldl (fun acc p => acc + (Float32.ofBits p.1).toFloat * (Float32.ofBits p.2).toFloat) 0.0 (xs.zip ys)).toBits\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aF32VecSum : AVal -> AVal\n",
			"  | AVal.f32vec xs => AVal.float (xs.foldl (fun acc b => acc + (Float32.ofBits b).toFloat) 0.0).toBits\n",
			"  | _ => AVal.err \"type\"\n",
		},
	)
}

// Emit narrow integer vectors and the typed lane helpers in their original order.
// local
func xalEmitPreludeSmallVectors() string {
	return bytesConcat(
		[]any{
			"@[simp] def aI32VecMake : AVal -> AVal -> AVal\n",
			"  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.i32vec (List.replicate n.toNat (aI32Wrap v))\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aPairListToI32s : AVal -> List Int\n",
			"  | AVal.pair (AVal.int h) t => aI32Wrap h :: aPairListToI32s t\n",
			"  | AVal.pair _ t => 0 :: aPairListToI32s t\n",
			"  | _ => []\n",
			"@[simp] def aI32VecFromList (xs : AVal) : AVal := AVal.i32vec (aPairListToI32s xs)\n",
			"@[simp] def aI32VecLen : AVal -> AVal | AVal.i32vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
			"@[simp] def aI32VecRef : AVal -> AVal -> AVal\n",
			"  | AVal.i32vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | some v => AVal.int (aI32Wrap v)\n",
			"      | none => AVal.nil\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aI32VecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.i32vec xs, AVal.int i, AVal.int v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.i32vec xs else AVal.i32vec (xs.set ridx.toNat (aI32Wrap v))\n",
			"  | x, _, _ => x\n",
			"@[simp] def aI32VecAdd : AVal -> AVal -> AVal\n",
			"  | AVal.i32vec xs, AVal.i32vec ys =>\n",
			"    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
			"    else AVal.i32vec (List.zipWith (fun a b => aI32Wrap (a + b)) xs ys)\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aI32VecDot : AVal -> AVal -> AVal\n",
			"  | AVal.i32vec xs, AVal.i32vec ys =>\n",
			"    if xs.length != ys.length then AVal.err \"pvec-len\"\n",
			"    else AVal.int (List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys))\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aI32VecSum : AVal -> AVal | AVal.i32vec xs => AVal.int (aSumInts (xs.map aI32Wrap)) | _ => AVal.err \"type\"\n",
			"@[simp] def aU8VecMake : AVal -> AVal -> AVal\n",
			"  | AVal.int n, AVal.int v => if n < 0 then AVal.nil else AVal.u8vec (List.replicate n.toNat (aU8Wrap v))\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aPairListToU8s : AVal -> List Int\n",
			"  | AVal.pair (AVal.int h) t => aU8Wrap h :: aPairListToU8s t\n",
			"  | AVal.pair _ t => 0 :: aPairListToU8s t\n",
			"  | _ => []\n",
			"@[simp] def aU8VecFromList (xs : AVal) : AVal := AVal.u8vec (aPairListToU8s xs)\n",
			"@[simp] def aU8VecLen : AVal -> AVal | AVal.u8vec xs => AVal.int xs.length | _ => AVal.err \"type\"\n",
			"@[simp] def aU8VecRef : AVal -> AVal -> AVal\n",
			"  | AVal.u8vec xs, AVal.int i =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.nil\n",
			"    else match xs[ridx.toNat]? with\n",
			"      | some v => AVal.int (aU8Wrap v)\n",
			"      | none => AVal.nil\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aU8VecSet : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.u8vec xs, AVal.int i, AVal.int v =>\n",
			"    let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"    if ridx < 0 then AVal.u8vec xs else AVal.u8vec (xs.set ridx.toNat (aU8Wrap v))\n",
			"  | x, _, _ => x\n",
			"@[simp] def aU8FindList (target : Int) (idx : Int) : List Int -> Int\n",
			"  | [] => -1\n",
			"  | x :: xs => if x == target then idx else aU8FindList target (idx + 1) xs\n",
			"@[simp] def aU8VecFind : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.u8vec xs, AVal.int ch, AVal.int start =>\n",
			"    if start < 0 || start > Int.ofNat xs.length then AVal.err \"oob\"\n",
			"    else AVal.int (aU8FindList (aU8Wrap ch) start (xs.drop start.toNat))\n",
			"  | _, _, _ => AVal.err \"type\"\n",
			"@[simp] def aU8VecSum : AVal -> AVal | AVal.u8vec xs => AVal.int (aSumInts (xs.map aU8Wrap)) | _ => AVal.err \"type\"\n",
			"@[simp] def aI32VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
			"@[simp] def aI32VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aI32Wrap v)\n",
			"@[simp] def aI32VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then 0 else aI32Wrap (xs[ridx.toNat]?.getD 0)\n",
			"@[simp] def aI32VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then xs else xs.set ridx.toNat (aI32Wrap v)\n",
			"@[simp] def aI32VecAddTyped (xs ys : List Int) : List Int := List.zipWith (fun a b => aI32Wrap (a + b)) xs ys\n",
			"@[simp] def aI32VecDotTyped (xs ys : List Int) : Int :=\n",
			"  List.foldl (fun acc p => acc + aI32Wrap p.1 * aI32Wrap p.2) 0 (xs.zip ys)\n",
			"@[simp] def aI32VecSumTyped (xs : List Int) : Int := aSumInts (xs.map aI32Wrap)\n",
			"@[simp] theorem aI32VecLenTyped_set (xs : List Int) (i v : Int) :\n",
			"    aI32VecLenTyped (aI32VecSetTyped xs i v) = aI32VecLenTyped xs := by\n",
			"  unfold aI32VecLenTyped aI32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
			"@[simp] def aU8VecLenTyped (xs : List Int) : Int := Int.ofNat xs.length\n",
			"@[simp] def aU8VecMakeTyped (n v : Int) : List Int := if n < 0 then [] else List.replicate n.toNat (aU8Wrap v)\n",
			"@[simp] def aU8VecRefTyped (xs : List Int) (i : Int) : Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then 0 else aU8Wrap (xs[ridx.toNat]?.getD 0)\n",
			"@[simp] def aU8VecSetTyped (xs : List Int) (i v : Int) : List Int :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then xs else xs.set ridx.toNat (aU8Wrap v)\n",
			"@[simp] theorem aU8VecLenTyped_set (xs : List Int) (i v : Int) :\n",
			"    aU8VecLenTyped (aU8VecSetTyped xs i v) = aU8VecLenTyped xs := by\n",
			"  unfold aU8VecLenTyped aU8VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
			"@[simp] def aU8VecFindTyped (xs : List Int) (ch start : Int) : Int :=\n",
			"  if start < 0 || start >= Int.ofNat xs.length then -1\n",
			"  else aU8FindList (aU8Wrap ch) start (xs.drop start.toNat)\n",
			"@[simp] def aF32Cast (x : Float) : Float := x.toFloat32.toFloat\n",
			"@[simp] def aF32VecLenTyped (xs : List Float) : Int := Int.ofNat xs.length\n",
			"@[simp] def aF32VecMakeTyped (n : Int) (v : Float) : List Float := if n < 0 then [] else List.replicate n.toNat (aF32Cast v)\n",
			"@[simp] def aF32VecRefTyped (xs : List Float) (i : Int) : Float :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then 0.0 else aF32Cast (xs[ridx.toNat]?.getD 0.0)\n",
			"@[simp] def aF32VecSetTyped (xs : List Float) (i : Int) (v : Float) : List Float :=\n",
			"  let ridx := if i < 0 then i + Int.ofNat xs.length else i\n",
			"  if ridx < 0 then xs else xs.set ridx.toNat (aF32Cast v)\n",
			"@[simp] theorem aF32VecLenTyped_set (xs : List Float) (i : Int) (v : Float) :\n",
			"    aF32VecLenTyped (aF32VecSetTyped xs i v) = aF32VecLenTyped xs := by\n",
			"  unfold aF32VecLenTyped aF32VecSetTyped; dsimp only; repeat (first | rfl | split | simp)\n",
			"@[simp] def aF32VecAddTyped (xs ys : List Float) : List Float :=\n",
			"  List.zipWith (fun a b => (a.toFloat32 + b.toFloat32).toFloat) xs ys\n",
			"@[simp] def aF32VecScaleTyped (xs : List Float) (s : Float) : List Float :=\n",
			"  let s32 := s.toFloat32\n",
			"  xs.map (fun a => (a.toFloat32 * s32).toFloat)\n",
			"@[simp] theorem aF32VecLenTyped_scale (xs : List Float) (s : Float) :\n",
			"    aF32VecLenTyped (aF32VecScaleTyped xs s) = aF32VecLenTyped xs := by\n",
			"  simp [aF32VecLenTyped, aF32VecScaleTyped]\n",
			"@[simp] def aF32VecDotTyped (xs ys : List Float) : Float :=\n",
			"  List.foldl (fun acc p => acc + (p.1.toFloat32.toFloat * p.2.toFloat32.toFloat)) 0.0 (xs.zip ys)\n",
			"@[simp] def aF32VecSumTyped (xs : List Float) : Float :=\n",
			"  xs.foldl (fun acc x => acc + x.toFloat32.toFloat) 0.0\n",
		},
	)
}

// Emit list access and the runtime equality semantics of association and membership.
// local
func xalEmitPreludeListOperations() string {
	return bytesConcat(
		[]any{
			"@[simp] def aAppend : AVal -> AVal -> AVal | AVal.pair h t, b => AVal.pair h (aAppend t b) | _, b => b\n",
			"@[simp] def aRevAcc : AVal -> AVal -> AVal | AVal.pair h t, acc => aRevAcc t (AVal.pair h acc) | _, acc => acc\n",
			"@[simp] def aReverse (xs : AVal) : AVal := aRevAcc xs AVal.nil\n",
			"@[simp] def aLenAcc : AVal -> Int -> Int | AVal.pair _ t, n => aLenAcc t (n + 1) | _, n => n\n",
			"-- runtime `length`: pair chain length; vector element count; string byte count; 0 for every other value (incl. typed vectors, maps, atoms)\n",
			"@[simp] def aLength : AVal -> AVal | AVal.vec xs => AVal.int xs.length | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1) | AVal.str s => AVal.int (Int.ofNat s.length) | xs => AVal.int (aLenAcc xs 0)\n",
			"@[simp] def aNthNat : Nat -> AVal -> AVal\n",
			"  | 0, AVal.pair h _ => h\n",
			"  | n + 1, AVal.pair _ t => aNthNat n t\n",
			"  | _, _ => AVal.nil\n",
			"@[simp] def aNth : AVal -> AVal -> AVal\n",
			"  | AVal.int i, xs => if i < 0 then AVal.nil else aNthNat i.toNat xs\n",
			"  | _, _ => AVal.nil\n",
			"-- A key whose comparison with an element pairs a data-constructor tag with an integer (equal at runtime when the\n",
			"-- integer is the tag's numeric id) makes the rest of the search kernel-opaque, exactly like `equal` and `case`.\n",
			"@[simp] def aAssocList (k : AVal) : AVal -> AVal\n",
			"  | AVal.pair (AVal.pair k' v') rest =>\n",
			"    if aHasDataTagIntCmp k k' then aUnmodelled \"assoc-data-tag\" (AVal.pair k (AVal.pair (AVal.pair k' v') rest))\n",
			"    else if aKeyEq k k' then AVal.pair k' v' else aAssocList k rest\n",
			"  | AVal.pair _ rest => aAssocList k rest\n",
			"  | _ => AVal.nil\n",
			"@[simp] def aAssoc (k xs : AVal) : AVal :=\n",
			"  if aHasNaN k then aUnmodelled \"assoc-nan\" (AVal.pair k xs) else aAssocList k xs\n",
			"@[simp] def aMemberList (x : AVal) : AVal -> AVal\n",
			"  | AVal.pair h t =>\n",
			"    if aHasDataTagIntCmp x h then aUnmodelled \"member-data-tag\" (AVal.pair x (AVal.pair h t))\n",
			"    else if aKeyEq x h then AVal.pair h t else aMemberList x t\n",
			"  | _ => AVal.nil\n",
			"@[simp] def aMember (x xs : AVal) : AVal :=\n",
			"  if aHasNaN x then aUnmodelled \"member-nan\" (AVal.pair x xs) else aMemberList x xs\n",
		},
	)
}

// Emit byte-aware string access, symbol folding, and basic text conversions.
// local
func xalEmitPreludeStrings() string {
	return bytesConcat(
		[]any{
			"@[simp] def aStrLen : AVal -> AVal | AVal.str s => AVal.int (Int.ofNat s.length) | _ => AVal.err \"not-str\"\n",
			"@[simp] def aStrAppend : AVal -> AVal -> AVal | AVal.str a, AVal.str b => AVal.str (a ++ b) | _, _ => AVal.err \"not-str\"\n",
			"-- Runtime interns symbols from strings with ASCII-only case folding (A-Z -> a-z; bytes >= 0x80 untouched).\n",
			"@[simp] def aFoldSym (s : String) : String := String.ofList (s.toList.map Char.toLower)\n",
			"-- A symbol name is text: interning a byte string that is not UTF-8 is model-dependent.\n",
			"@[simp] def aBytesToSym (bs : List UInt8) : AVal :=\n",
			"  match aDecodeUtf8 bs with\n",
			"  | some s => AVal.sym (aFoldSym s)\n",
			"  | none => aUnmodelled \"non-utf8-sym\" (AVal.str bs)\n",
			"@[simp] def aSymToStr : AVal -> AVal | AVal.sym s => AVal.str (aUtf8 s) | AVal.nil => AVal.str (aUtf8 \"nil\") | _ => AVal.err \"not-sym\"\n",
			"@[simp] def aStrToSym : AVal -> AVal | AVal.str s => aBytesToSym s | _ => AVal.err \"not-str\"\n",
			"@[simp] def aNumToStr : AVal -> AVal\n",
			"  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
			"  | AVal.float b => aUnmodelled \"number-to-string-float\" (AVal.float b)\n",
			"  | _ => AVal.err \"not-num\"\n",
		},
	)
}

// Emit generic indexed operations after their specialized container models are available.
// local
func xalEmitPreludeIndexedContainers() string {
	return bytesConcat(
		[]any{
			"@[simp] def aLen : AVal -> AVal\n",
			"  | AVal.str s => AVal.int (Int.ofNat s.length)\n",
			"  | AVal.vec xs => AVal.int xs.length\n",
			"  | AVal.rawStruct _ _ fs => AVal.int (fs.length + 1)\n",
			"  | AVal.i64vec xs => AVal.int xs.length\n",
			"  | AVal.f64vec xs => AVal.int xs.length\n",
			"  | AVal.f32vec xs => AVal.int xs.length\n",
			"  | AVal.i32vec xs => AVal.int xs.length\n",
			"  | AVal.u8vec xs => AVal.int xs.length\n",
			"  | AVal.map kvs => AVal.int kvs.length\n",
			"  | AVal.pair h t => AVal.int (aLenAcc (AVal.pair h t) 0)\n",
			"  | AVal.nil => AVal.int 0\n",
			"  | _ => AVal.err \"type\"\n",
			"@[simp] def aAt : AVal -> AVal -> AVal\n",
			"  | AVal.vec xs, AVal.int i => aVecRef (AVal.vec xs) (AVal.int i)\n",
			"  | AVal.rawStruct k tag fs, AVal.int i => aVecRef (AVal.rawStruct k tag fs) (AVal.int i)\n",
			"  | AVal.i64vec xs, AVal.int i => aI64VecRef (AVal.i64vec xs) (AVal.int i)\n",
			"  | AVal.f64vec xs, AVal.int i => aF64VecRef (AVal.f64vec xs) (AVal.int i)\n",
			"  | AVal.f32vec xs, AVal.int i => aF32VecRef (AVal.f32vec xs) (AVal.int i)\n",
			"  | AVal.i32vec xs, AVal.int i => aI32VecRef (AVal.i32vec xs) (AVal.int i)\n",
			"  | AVal.u8vec xs, AVal.int i => aU8VecRef (AVal.u8vec xs) (AVal.int i)\n",
			"  | AVal.str s, AVal.int i => aCharCodeAt (AVal.str s) (AVal.int i)\n",
			"  | AVal.pair h t, AVal.int i => aNth (AVal.int i) (AVal.pair h t)\n",
			"  | AVal.nil, AVal.int _ => AVal.nil\n",
			"-- Map indexing differs across runtimes. Preserve both operands in the model-dependent result.\n",
			"  | AVal.map kvs, k => aUnmodelled \"at-map\" (AVal.pair (AVal.map kvs) k)\n",
			"  | _, _ => AVal.err \"type\"\n",
			"@[simp] def aPut : AVal -> AVal -> AVal -> AVal\n",
			"  | AVal.map kvs, k, v => aMapPut (AVal.map kvs) k v\n",
			"  | AVal.vec xs, AVal.int i, v => aVecSet (AVal.vec xs) (AVal.int i) v\n",
			"  | AVal.rawStruct k tag fs, i, v => aVecSet (AVal.rawStruct k tag fs) i v\n",
			"  | AVal.i64vec xs, AVal.int i, v => aI64VecSet (AVal.i64vec xs) (AVal.int i) v\n",
			"  | AVal.f64vec xs, AVal.int i, v => aF64VecSet (AVal.f64vec xs) (AVal.int i) v\n",
			"  | AVal.f32vec xs, AVal.int i, v => aF32VecSet (AVal.f32vec xs) (AVal.int i) v\n",
			"  | AVal.i32vec xs, AVal.int i, v => aI32VecSet (AVal.i32vec xs) (AVal.int i) v\n",
			"  | AVal.u8vec xs, AVal.int i, v => aU8VecSet (AVal.u8vec xs) (AVal.int i) v\n",
			"  | _, k, v => AVal.map [(k, v)]\n",
		},
	)
}

// Emit the runtime printer, symbol escaping, and lenient integer parsing.
// local
func xalEmitPreludePrinting() string {
	return bytesConcat(
		[]any{
			"-- Runtime printer (str of compound values). Escapes only \\t \\n \\r \" \\ inside strings; (quote x) prints as 'x;\n",
			"-- vectors print without a fixed depth cutoff (bounded by runtime stack trap); typed vectors / maps print as #<kind:N>.\n",
			"@[simp] def aEscList : List Char -> List Char\n",
			"  | [] => []\n",
			"  | c :: t => (if c = '\\n' then ['\\\\', 'n'] else if c = '\\t' then ['\\\\', 't'] else if c = '\\r' then ['\\\\', 'r'] else if c = '\"' then ['\\\\', '\"'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aEscList t\n",
			"@[simp] def aIsQuoteSym : AVal -> Bool | AVal.sym s => decide (s = \"quote\") | _ => false\n",
			"-- Symbols print as their name unless the plain name would not read back (empty, nil, integer-like, \".\", leading #, ASCII A-Z, or any of whitespace ( ) ; ' \" ` , | \\): then |name| with | and \\ escaped.\n",
			"@[simp] def aSymBadChar (c : Char) : Bool := c = ' ' || c = '\\t' || c = '\\n' || c = '\\r' || c = '(' || c = ')' || c = ';' || c = '\\'' || c = '\"' || c = '`' || c = ',' || c = '|' || c = '\\\\' || (decide ('A' ≤ c) && decide (c ≤ 'Z'))\n",
			"@[simp] def aAllDigits : List Char -> Bool\n",
			"  | [] => true\n",
			"  | c :: t => decide ('0' ≤ c) && decide (c ≤ '9') && aAllDigits t\n",
			"@[simp] def aIntLike : List Char -> Bool\n",
			"  | [] => false\n",
			"  | c :: t => if c = '-' then (!t.isEmpty && aAllDigits t) else aAllDigits (c :: t)\n",
			"-- f64-literal-like names ([+-]? D+ (. D+)? ([eE] [+-]? D+)? with a fraction or exponent) also print as |name|: the readers turn them into floats.\n",
			"@[simp] def aSpanDig : List Char -> Nat × List Char\n",
			"  | [] => (0, [])\n",
			"  | c :: t => if decide ('0' ≤ c) && decide (c ≤ '9') then ((aSpanDig t).1 + 1, (aSpanDig t).2) else (0, c :: t)\n",
			"@[simp] def aSkipSign : List Char -> List Char\n",
			"  | [] => []\n",
			"  | c :: t => if c = '-' || c = '+' then t else c :: t\n",
			"@[simp] def aFloatTail (hasFrac : Bool) : List Char -> Bool\n",
			"  | [] => hasFrac\n",
			"  | c :: t => if c = 'e' || c = 'E' then (decide (0 < (aSpanDig (aSkipSign t)).1) && (aSpanDig (aSkipSign t)).2.isEmpty) else false\n",
			"@[simp] def aFloatFrac : List Char -> Bool\n",
			"  | '.' :: t => decide (0 < (aSpanDig t).1) && aFloatTail true (aSpanDig t).2\n",
			"  | l => aFloatTail false l\n",
			"@[simp] def aFloatLike (l : List Char) : Bool := decide (0 < (aSpanDig (aSkipSign l)).1) && aFloatFrac (aSpanDig (aSkipSign l)).2\n",
			"@[simp] def aSymNeedsBar (s : String) : Bool := s.isEmpty || decide (s = \"nil\") || decide (s = \".\") || decide (s.toList.head? = some '#') || aIntLike s.toList || aFloatLike s.toList || s.toList.any aSymBadChar\n",
			"@[simp] def aBarEsc : List Char -> List Char\n",
			"  | [] => []\n",
			"  | c :: t => (if c = '|' then ['\\\\', '|'] else if c = '\\\\' then ['\\\\', '\\\\'] else [c]) ++ aBarEsc t\n",
			"@[simp] def aSymRepr (s : String) : String := if aSymNeedsBar s then \"|\" ++ String.ofList (aBarEsc s.toList) ++ \"|\" else s\n",
			"mutual\n",
			"@[simp] def aHasUnprintable : AVal -> Bool\n",
			"  | .float _ => true\n",
			"  | .err _ => true\n",
			"  | .strbuf _ => true\n",
			"  | .str s => (aDecodeUtf8 s).isNone\n",
			"  | .pair a b => aHasUnprintable a || aHasUnprintable b\n",
			"  | .vec xs => aHasUnprintableList xs\n",
			"  | .rawStruct k _ xs => k == 1 || aHasUnprintableList xs\n",
			"  | _ => false\n",
			"@[simp] def aHasUnprintableList : List AVal -> Bool\n",
			"  | [] => false\n",
			"  | x :: xs => aHasUnprintable x || aHasUnprintableList xs\n",
			"end\n",
			"mutual\n",
			"@[simp] def aPrint : AVal -> String\n",
			"  | .nil => \"nil\"\n",
			"  | .int n => toString n\n",
			"  | .float _ => \"#<float>\"\n",
			"  | .str s => match aDecodeUtf8 s with | some t => \"\\\"\" ++ String.ofList (aEscList t.toList) ++ \"\\\"\" | none => \"#<bytes>\"\n",
			"  | .sym s => aSymRepr s\n",
			"  | .pair (.sym \"quote\") (.pair x .nil) => \"'\" ++ aPrint x\n",
			"  | .pair h t => \"(\" ++ aPrint h ++ aPrintTail t ++ \")\"\n",
			"  | .vec xs => \"#(\" ++ aPrintItems xs ++ \")\"\n",
			"  | .rawStruct _ tag xs => \"#(\" ++ aSymRepr tag ++ aPrintItemsTail xs ++ \")\"\n",
			"  | .i64vec xs => \"#<i64-vec:\" ++ toString xs.length ++ \">\"\n",
			"  | .f64vec xs => \"#<f64-vec:\" ++ toString xs.length ++ \">\"\n",
			"  | .f32vec xs => \"#<f32-vec:\" ++ toString xs.length ++ \">\"\n",
			"  | .i32vec xs => \"#<i32-vec:\" ++ toString xs.length ++ \">\"\n",
			"  | .u8vec xs => \"#<u8-vec:\" ++ toString xs.length ++ \">\"\n",
			"  | .map kvs => \"#<map:\" ++ toString kvs.length ++ \">\"\n",
			"  | .err _ => \"#<err>\"\n",
			"  | .strbuf _ => \"#<strbuf>\"\n",
			"@[simp] def aPrintTail : AVal -> String\n",
			"  | .nil => \"\"\n",
			"  | .pair h t => \" \" ++ aPrint h ++ aPrintTail t\n",
			"  | x => \" . \" ++ aPrint x\n",
			"@[simp] def aPrintItems : List AVal -> String\n",
			"  | [] => \"\"\n",
			"  | x :: xs => aPrint x ++ aPrintItemsTail xs\n",
			"@[simp] def aPrintItemsTail : List AVal -> String\n",
			"  | [] => \"\"\n",
			"  | x :: xs => \" \" ++ aPrint x ++ aPrintItemsTail xs\n",
			"end\n",
			"@[simp] def aStr : AVal -> AVal\n",
			"  | AVal.str s => AVal.str s\n",
			"  | AVal.sym s => AVal.str (aUtf8 s)\n",
			"  | AVal.int n => AVal.str (aUtf8 (toString n))\n",
			"  | AVal.nil => AVal.str (aUtf8 \"nil\")\n",
			"  | v => if aHasUnprintable v then aUnmodelled \"str\" v else AVal.str (aUtf8 (aPrint v))\n",
			"@[simp] def aSym : AVal -> AVal\n",
			"  | AVal.sym s => AVal.sym s\n",
			"  | AVal.str s => aBytesToSym s\n",
			"  | _ => AVal.err \"type\"\n",
			"-- Runtime integer parse (int / string-to-number on strings): skip leading ASCII blanks (9 10 13 32 only),\n",
			"-- optional single '+'/'-', then the maximal run of ASCII digits (value 0 if none); trailing text ignored; arbitrary precision.\n",
			"@[simp] def aSkipWs : List UInt8 -> List UInt8\n",
			"  | c :: t => if c = 32 || c = 10 || c = 13 || c = 9 then aSkipWs t else c :: t\n",
			"  | [] => []\n",
			"@[simp] def aDigitsAcc : List UInt8 -> Int -> Int\n",
			"  | c :: t, acc => if 48 <= c.toNat && c.toNat <= 57 then aDigitsAcc t (acc * 10 + Int.ofNat (c.toNat - 48)) else acc\n",
			"  | [], acc => acc\n",
			"@[simp] def aParseIntChars : List UInt8 -> Int\n",
			"  | 45 :: t => - aDigitsAcc t 0\n",
			"  | 43 :: t => aDigitsAcc t 0\n",
			"  | t => aDigitsAcc t 0\n",
			"@[simp] def aInt : AVal -> AVal\n",
			"  | AVal.int n => AVal.int n\n",
			"  | AVal.str s => AVal.int (aParseIntChars (aSkipWs s))\n",
			"  | AVal.float b => aUnmodelled \"int-float\" (AVal.float b)\n",
			"  | _ => AVal.err \"not-num\"\n",
			"\n",
		},
	)
}

// Generate one source of truth for standalone extraction and the self-test module build.
// Chunks carry their self-test module suffix, but standalone extraction concatenates them in source order.
// local
func xalEmitPreludeParts() []struct{ Head string; Tail string } {
	return []any{
		alCons("Core", alCat(xalEmitPreludeAval(), xalEmitPreludeBytesCore())),
		alCons("Dec", xalEmitPreludeDecidableEquality()),
		alCons("Core", xalEmitPreludeInterpretation()),
		alCons("Numbers", xalEmitPreludeNumbers()),
		alCons("Equality", xalEmitPreludeValueEquality()),
		alCons("Core", xalEmitPreludeDataTagMarker()),
		alCons("Equality", alCat(xalEmitPreludeMatching(), xalEmitPreludeMaps())),
		alCons("Shape", xalEmitPreludeShapes()),
		alCons("Core", xalEmitPreludeTruthIf()),
		alCons("Shape", xalEmitPreludeShapePredicates()),
		alCons("Vectors", alCat(xalEmitPreludeVectors(), xalEmitPreludeSmallVectors())),
		alCons("Equality", xalEmitPreludeListOperations()),
		alCons("Text", xalEmitPreludeStrings()),
		alCons("", alCat(xalEmitPreludeBytes(), xalEmitPreludeIndexedContainers())),
		alCons("Text", xalEmitPreludePrinting()),
		alCons("", xalEmitPreludeT18()),
		alCons("", xalEmitPreludeT21c()),
	}
}

// Emit the full prelude in its original declaration order for ordinary extraction.
func xalEmitPreludeBody() string {
	return bytesConcat(
		xalListMap(
			func(p struct{ Head string; Tail string }) string {
				return alTail(p)
			},
			xalEmitPreludeParts(),
		),
	)
}

// Alien's Minimal Formal Core Prelude (pure Lean 4 Init only, ZERO Mathlib, ZERO sorry, exact DecidableEq)
func xalEmitPrelude(modName any) any {
	return bytesConcat(
		[]any{
			"-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
			"namespace ",
			modName,
			"\n\n",
			xalEmitPreludeBody(),
		},
	)
}

// Emits the standalone shared AlienPrelude.lean module compiled once and imported by extracted bridges.
func xalEmitPreludeStandalone() string {
	return alCat(xalEmitPrelude("AlienPrelude"), "\nend AlienPrelude\n")
}

// Emits a proof-gate-compliant header importing AlienPrelude without `export` (valid under run_verify.aln).
func xalEmitPreludeOpen(modName any) string {
	return bytesConcat(
		[]any{
			"-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
			"import AlienPrelude\n\n",
			"namespace ",
			modName,
			"\n\n",
			"set_option linter.unusedVariables false\n",
			"set_option linter.unusedSectionVars false\n\n",
			"open AlienPrelude\n",
			"variable [AValModel]\n\n",
		},
	)
}

// Returns the space-separated export list of all AlienPrelude declarations re-exported into each self-test namespace.
func xalEmitPreludeExports() any {
	return bytesConcat(
		[]any{
			"AVal AValModel decAVal decAValList decAValPairs aUnmodelled aUtdInt aTrue aBool aTruth aIsErr aTruth_aBool ",
			"aAdd aSub aMul aDiv aMod aFxModVal aFxHalf aIsFix aFxWrap aFxAddInt ",
			"aFxSubInt aFxMulInt aFxMulHiInt aFxDivInt aFxModInt aFxAndInt aFxOrInt aFxXorInt aFxShlInt aFxShrInt aFxAdd ",
			"aFxSub aFxMul aFxMulHi aFxDiv aFxMod aFxAnd aFxOr aFxXor aFxShl aFxShr aFxShlLit ",
			"aFxShrLit aLt aGt aLe aGe aNumEq aFxLt aFxGt aFxLe aFxGe ",
			"aFxEq aEq aPairListAny aPairListAll aF64ListEq aF32ListEq aValEq aValListEq aMapFwdEq aMapMemEq ",
			"aF64IsNaN aF32IsNaN aF64ListHasNaN aF32ListHasNaN aHasNaN aHasNaNList aHasNaNPairs aIsDataTagStr aHasDataTagIntCmp aHasDataTagIntCmpList aHasDataTagIntCmpMap aEqual aCaseHit aPatEq aPatAnd aPatOr aPatTake aPatDataTag aCons ",
			"aCar aListHeadOr aCdr aCadr aCddr aCaar aCdar aList aNull aNot ",
			"aPairp aNumP aIsFix61 aSymP aStrP aVecP aI64VecP aF64VecP aF32VecP aI32VecP aU8VecP ",
			"aMapP aKeyEq aMapEmpty aMapAnyDataTagCmp aMapAnyDataTagCmp_sym aMapAnyDataTagCmp_str aMapAnyDataTagCmp_nil aMapGetList aMapGet aMapGetOrList aMapGetOr aMapRemoveList aMapPut aMapHasList ",
			"aMapHas aMapDel aMapLen aMapHasB aMapNoDupList aMapNoDup aMapLenN aKeysDisjoint aMapGetList_remove_ne aMapGetOrList_remove_ne aMapHasList_remove_ne aVecRaw aVecRef aVecGetOr ",
			"aVecSet aVecLen aIn61 aIn64 aIsInt aIsNum aGuard aRet61 aGuardTy aGuardUnion aGuardUnmodelled aGuardOptUnmodelled aIsPid aTruth_if_true_nil aIsUnmodelledTag aIsBoolMember aIsUnion aIsFloat aIsStr aIsSym aIsPair aIsList aIsVec aIsPvec aIsMap aIsI64Vec aIsF64Vec aIsF32Vec aIsI32Vec aIsU8Vec aIsOpt aIsTuple aIsVecLen aIsI64VecLen aIsI32VecLen aIsU8VecLen aIsF64VecLen aIsF32VecLen aIsRawStruct aIsBoxedStruct aIsDataTag aI64VecMake aPairListToInts aI64VecFromList aI64VecLen ",
			"aI64VecRef aI64VecSet aSumInts aI64VecSum aI64VecLenTyped aI64VecMakeTyped aI64VecRefTyped aI64VecSetTyped aI64VecLenTyped_set aValToFloat ",
			"aValToF64Bits aF64VecRef aF64VecSet aIntToF32Bits aIntToF32Float aValToF32Bits aI32Wrap aU8Wrap aF32VecMake aPairListToF32Bits ",
			"aF32VecFromList aF32VecLen aF32VecRef aF32VecSet aF32VecAdd aF32VecScale aF32VecDot aF32VecSum aI32VecMake aPairListToI32s ",
			"aI32VecFromList aI32VecLen aI32VecRef aI32VecSet aI32VecAdd aI32VecDot aI32VecSum aU8VecMake aPairListToU8s aU8VecFromList ",
			"aU8VecLen aU8VecRef aU8VecSet aU8FindList aU8VecFind aU8VecSum aI32VecLenTyped aI32VecMakeTyped aI32VecRefTyped aI32VecSetTyped ",
			"aI32VecAddTyped aI32VecDotTyped aI32VecSumTyped aI32VecLenTyped_set aU8VecLenTyped aU8VecMakeTyped aU8VecRefTyped aU8VecSetTyped aU8VecLenTyped_set aU8VecFindTyped ",
			"aF32Cast aF32VecLenTyped aF32VecMakeTyped aF32VecRefTyped aF32VecSetTyped aF32VecLenTyped_set aF32VecAddTyped aF32VecScaleTyped aF32VecLenTyped_scale aF32VecDotTyped ",
			"aF32VecSumTyped aAppend aRevAcc aReverse aLenAcc aLength aNthNat aNth aAssocList aAssoc ",
			"aMemberList aMember aStrLen aStrAppend aFoldSym aSymToStr aStrToSym aNumToStr aSubstring aCharCodeAt ",
			"aLen aAt aPut aEscList aIsQuoteSym aSymBadChar aAllDigits aIntLike aSpanDig aSkipSign ",
			"aFloatTail aFloatFrac aFloatLike aSymNeedsBar aBarEsc aSymRepr aHasUnprintable aHasUnprintableList aPrint aPrintTail ",
			"aPrintItems aPrintItemsTail aStr aSym aSkipWs aDigitsAcc aParseIntChars aInt aBytesToSym ",
			xalEmitPreludeBytesExports(),
			xalEmitPreludeT18Exports(),
			xalEmitPreludeT21cExports(),
		},
	)
}

// Emits a self-test header importing the precompiled AlienPrelude .olean and re-exporting all prelude names into mod-name.
func xalEmitPreludeImport(modName any) any {
	return bytesConcat(
		[]any{
			"-- Mechanically extracted from pure Alien by alien-lean (Lean 4 Init only)\n",
			"import AlienPrelude\n\n",
			"namespace ",
			modName,
			"\n\n",
			"set_option linter.unusedVariables false\n\n",
			"open AlienPrelude\n",
			"export AlienPrelude (",
			xalEmitPreludeExports(),
			")\n",
			"namespace AVal\n",
			"export AlienPrelude.AVal (nil int float str sym pair vec rawStruct i64vec f64vec f32vec i32vec u8vec map err strbuf)\n",
			"end AVal\n\n",
			"set_option linter.unusedSectionVars false\n",
			"variable [AValModel]\n\n",
		},
	)
}

// Extracts the struct-declaration map from the translator's 4-slot type environment vector.
func xalTenvSmap(tenv any) any {
	if (tenv == nil) {
		return nil
	} else {
		return alAt(tenv, 0)
	}
}

// Extracts the `data` ADT declaration map from the translator's type environment vector.
func xalTenvDmap(tenv any) any {
	if (tenv == nil) {
		return nil
	} else {
		return alAt(tenv, 1)
	}
}

// Extracts the constructor-variant lookup map from the translator's type environment vector.
func xalTenvVmap(tenv any) any {
	if (tenv == nil) {
		return nil
	} else {
		return alAt(tenv, 2)
	}
}

// Extracts the typed struct-operation dispatch map from the translator's type environment vector.
func xalTenvSop(tenv any) any {
	if (tenv == nil) {
		return nil
	} else {
		return alAt(tenv, 3)
	}
}

// Extracts the Wave-T15 structural record shape registry from slot 5 of `tenv`, or nil when absent.
func xalTenvRmap(tenv any) any {
	if ((!(tenv == nil)) && (alLen(tenv) >= 6)) {
		return alAt(tenv, 5)
	} else {
		return nil
	}
}

// Returns a copy of `tenv` carrying the structural record shape registry `rmap` in slot 5.
func xalTenvWithRmap(tenv any, rmap any) any {
	if (tenv == nil) {
		return nil
	} else {
		return []any{
			alAt(tenv, 0),
			alAt(tenv, 1),
			alAt(tenv, 2),
			alAt(tenv, 3),
			func() any { if (alLen(tenv) >= 5) { return alAt(tenv, 4) }; return nil }(),
			rmap,
		}
	}
}

// Emits a list of quoted S-expression elements as Lean `AVal` datum expressions.
func xalEmitDatumList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalEmitDatumList(alTail(xs), alCons(xalEmitDatum(alHead(xs)), acc))
	}
}

// Translates a quoted Alien datum (scalar, symbol, vector literal, or pair tree) into a Lean `AVal` literal.
func xalEmitDatum(d any) any {
	if (d == nil) {
		return "AVal.nil"
	} else if alEq(d, true) {
		return "aTrue"
	} else if numberp(d) {
		return alCat("(AVal.int ", xalLeanInt(d), ")")
	} else if stringp(d) {
		return alCat("(AVal.str ", xalLeanBytes(d), ")")
	} else if symbolp(d) {
		return alCat("(AVal.sym ", xalLeanStr(alStr(d)), ")")
	} else if vecp(d) {
		return alCat("(AVal.vec [", xalJoin(xalEmitDatumList(xalVecToList(d), nil), ", "), "])")
	} else if (pairp(d) && alEq(alHead(d), alSym("__xa_vec_lit")) && alTruthy(xalProperListP(alTail(d)))) {
		return alCat("(AVal.vec [", xalJoin(xalEmitDatumList(alTail(d), nil), ", "), "])")
	} else if pairp(d) {
		return alCat("(AVal.pair ", xalEmitDatum(alHead(d)), " ", xalEmitDatum(alTail(d)), ")")
	} else {
		return "AVal.nil"
	}
}

// Translates a list of argument expressions into Lean `AVal` expressions in source order.
func xalEmitExprList(xs any, nf any, intVars any, tenv any, bvars any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xalEmitExprList(
			alTail(xs),
			nf,
			intVars,
			tenv,
			bvars,
			alCons(xalEmitExpr(alHead(xs), nf, intVars, tenv, bvars), acc),
		)
	}
}

// Left-folds a binary Lean function name over emitted argument strings for variadic operators.
func xalFoldLeft(op any, items any, acc any) any {
	if (items == nil) {
		return acc
	} else {
		return xalFoldLeft(op, alTail(items), alCat("(", op, " ", acc, " ", alHead(items), ")"))
	}
}

// Right-folds a binary Lean function name (such as `aAppend`) over a reversed argument list.
func xalFoldRightRev(op any, ritems any, acc any) any {
	if (ritems == nil) {
		return acc
	} else {
		return xalFoldRightRev(op, alTail(ritems), alCat("(", op, " ", alHead(ritems), " ", acc, ")"))
	}
}

// Emits sequential `progn`/`with-arena` expressions via chained Lean `let _ := ...;` bindings.
func xalEmitProgn(exprs any, nf any, intVars any, tenv any, bvars any) any {
	if (exprs == nil) {
		return "AVal.nil"
	} else if (alTail(exprs) == nil) {
		return xalEmitExpr(alHead(exprs), nf, intVars, tenv, bvars)
	} else {
		return alCat("(let _ := ", xalEmitExpr(alHead(exprs), nf, intVars, tenv, bvars), "; ", xalEmitProgn(alTail(exprs), nf, intVars, tenv, bvars), ")")
	}
}

// Emits short-circuiting `and` using `aTruth`, returning the final value or `AVal.nil`.
func xalEmitAnd(args any, nf any, intVars any, tenv any, bvars any) any {
	if (args == nil) {
		return "aTrue"
	} else if (alTail(args) == nil) {
		return xalEmitExpr(alHead(args), nf, intVars, tenv, bvars)
	} else {
		return alCat("(if aTruth ", xalEmitExpr(alHead(args), nf, intVars, tenv, bvars), " then ", xalEmitAnd(alTail(args), nf, intVars, tenv, bvars), " else AVal.nil)")
	}
}

// Emits short-circuiting `or`, binding each test to `__xal_or` so truthy operands evaluate once.
func xalEmitOr(args any, nf any, intVars any, tenv any, bvars any) any {
	if (args == nil) {
		return "AVal.nil"
	} else if (alTail(args) == nil) {
		return xalEmitExpr(alHead(args), nf, intVars, tenv, bvars)
	} else {
		return alCat("(let __xal_or := ", xalEmitExpr(alHead(args), nf, intVars, tenv, bvars), "; if aTruth __xal_or then __xal_or else ", xalEmitOr(alTail(args), nf, intVars, tenv, bvars), ")")
	}
}

// Recognizes an unshadowed `t` cond clause as an unconditional fallback branch.
func xalEmitCondDefaultP(test any, intVars any, tenv any, bvars any) any {
	return (alEq(test, true) && (!(alTruthy(member(test, bvars)))) && (!(alTruthy(member(test, intVars)))))
}

// Translates `cond` clauses into nested Lean `if aTruth ... then ... else ...` expressions.
func xalEmitCond(clauses any, nf any, intVars any, tenv any, bvars any) any {
	if (clauses == nil) {
		return "AVal.nil"
	} else {
		cl := alHead(clauses)
		test := alHead(cl)
		body := alTail(cl)
		isDef := xalEmitCondDefaultP(test, intVars, tenv, bvars)
		bstr := func() any {
			if (body == nil) {
				if alTruthy(isDef) {
					return "aTrue"
				} else {
					return xalEmitExpr(test, nf, intVars, tenv, bvars)
				}
			} else {
				return xalEmitProgn(body, nf, intVars, tenv, bvars)
			}
		}()
		if alTruthy(isDef) {
			return bstr
		} else {
			return alCat("(if aTruth ", xalEmitExpr(test, nf, intVars, tenv, bvars), " then ", bstr, " else ", xalEmitCond(alTail(clauses), nf, intVars, tenv, bvars), ")")
		}
	}
}

