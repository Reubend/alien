// [Alien pure view (go) | 161 fns, 0 structs | 12 effectful]
// effects: sys-exec=2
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
func alShl(a, b int64) int64 { return int64(uint64(a) << (uint(b) & 63)) }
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}

// Inside a generic body, refuses a value whose type mentions a caller type variable where the compiler requires a
// concrete type: an operand of an arithmetic, comparison or string builtin, or a parameter a plain def or a struct
// or data operation declares at a type other than `any`, so the value can never reach a trait call as that type
// (`(cmp (fx+ x 1) 0)`, `(cmp (box-v (make-box x)) 0)` for `x : b`).
// local
func xalT9cCheckPlainArgs(hn string, atys []any, ctx []any) XalRespair {
	caller := alAt(ctx, 5)
	if alHas(alAt(ctx, 8), hn) {
		return xalT9cCheckPsig(hn, alGet(alAt(ctx, 8), hn), atys, caller, alAt(ctx, 9))
	} else if alTruthy(xalT9cOperandOpP(hn)) {
		if alTruthy(xalT9cSomeCallerTvP(atys, caller)) {
			return alCons(nil, alCat("Trait error: ", hn, " takes a value of a caller type variable inside a constrained generic"))
		} else {
			return alCons(true, true)
		}
	} else {
		return alCons(true, true)
	}
}

// Builtins whose operands must have a concrete numeric or string type, which the compiler refuses for a value of a
// caller type variable (`len`, `null`, `not`, `=`, `equal`, `eq`, `str` and `char-code` accept any value).
// local
func xalT9cOperandOpP(hn string) bool {
	return (alEqual(hn, "fx+") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "fx*") ||
		alEqual(hn, "fxand") ||
		alEqual(hn, "fxor") ||
		alEqual(hn, "fxxor") ||
		alEqual(hn, "fxshl") ||
		alEqual(hn, "fxshr") ||
		alEqual(hn, "fxmulhi") ||
		alEqual(hn, "fx=") ||
		alEqual(hn, "fx<") ||
		alEqual(hn, "fx>") ||
		alEqual(hn, "fx<=") ||
		alEqual(hn, "fx>=") ||
		alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "<") ||
		alEqual(hn, ">") ||
		alEqual(hn, "<=") ||
		alEqual(hn, ">=") ||
		alEqual(hn, "cat") ||
		alEqual(hn, "string-append") ||
		alEqual(hn, "string-length") ||
		alTruthy(xat9NumericOpP(hn)))
}

// True when some type in `tys` mentions a caller type variable.
// local
func xalT9cSomeCallerTvP(tys []any, caller map[string]any) bool {
	if (tys == nil) {
		return nil
	} else if alTruthy(xalT9cTyMentionsCallerTvP(alHead(tys), caller)) {
		return true
	} else {
		return xalT9cSomeCallerTvP(alTail(tys), caller)
	}
}

// True when an inferred type is, or has a component that is, one of the caller type variables in `caller`.
// local
func xalT9cTyMentionsCallerTvP(ty any, caller map[string]any) bool {
	if stringp(ty) {
		return alHas(caller, ty)
	} else if pairp(ty) {
		return (alTruthy(xalT9cTyMentionsCallerTvP(alHead(ty), caller)) ||
			alTruthy(xalT9cTyMentionsCallerTvP(alTail(ty), caller)))
	} else {
		return nil
	}
}

// Walks one call's argument types against a plain callee's declared `(type . annotation)` parameters: an argument
// whose type mentions a caller type variable must match a parameter annotated at anything but `any`.
// local
func xalT9cCheckPsig(hn string, ps []any, atys []any, caller map[string]any, sigs map[AlSym]any) XalRespair {
	if ((!pairp(ps)) || (!pairp(atys))) {
		return alCons(true, true)
	} else if ((!(alTail(alHead(ps)) == nil)) &&
		(!(alTruthy(xalT9cDynamicAnnP(xat9ExpandAnn(alTail(alHead(ps)), sigs, map[any]any{}))))) &&
		alTruthy(xalT9cTyMentionsCallerTvP(alHead(atys), caller)) &&
		(!((!(alHead(alHead(ps)) == nil)) && alTruthy(xalT9cTyCompatP(alHead(alHead(ps)), alHead(atys)))))) {
		return alCons(nil, alCat("Trait error: an argument to ", hn, " of a caller type variable does not have its declared type", " inside a constrained generic"))
	} else {
		return xalT9cCheckPsig(hn, alTail(ps), alTail(atys), caller, sigs)
	}
}

// True for the dynamic annotation `any`, which accepts a value of any type.
// local
func xalT9cAnyAnnP(ann any) bool {
	return (symbolp(ann) && (!(ann == nil)) && alEqual(stringDowncase(alStr(ann)), "any"))
}

// True when a value of inferred type `i` may stand where type `d` is declared: the same type, a list, vector or pair
// literal of its shape, a bare value of T or nil at an optional `(? T)`, or nil (false) at `bool`.
// local
func xalT9cTyCompatP(d any, i any) bool {
	dh := xalT9cCtyHead(d)
	if alEqual(d, i) {
		return true
	} else if (alEqual(dh, "list") || alEqual(dh, "vec")) {
		l := xalT9cAsLitTy(dh, i)
		return ((!(l == nil)) && ((alTail(l) == nil) || alEqual(nth(1, l), nth(1, d))))
	} else if alEqual(dh, "pair") {
		return (alEqual(xalT9cCtyHead(i), "pair-lit") && alEqual(alTail(i), alTail(d)))
	} else if alEqual(dh, "?") {
		return (alEqual(nth(1, d), i) || (alEqual(xalT9cCtyHead(i), "list-lit") && (alTail(i) == nil)))
	} else if alEqual(d, "bool") {
		return (alEqual(xalT9cCtyHead(i), "list-lit") && (alTail(i) == nil))
	} else {
		return nil
	}
}

// Static type of one typed `let` binder. Outside a generic body it is the declared type, as the compiler checks the
// value against it. Inside one (`'check` mode) the declaration must agree with a value whose type mentions a caller
// type variable (the compiler rejects `((u i64) x)` for `x : b`, so the annotation can never launder `b` into an i64
// trait call), and a declaration over a value of unknown type is not trusted, the binder staying unknown, since that
// value may hold a caller type variable too.
// local
func xalT9cBindTy(nm any, ann any, dty any, ity any, ctx []any) XalRespair {
	if (!(alEq(alAt(ctx, 6), alSym("check")))) {
		return alCons(true, dty)
	} else if ((!(dty == nil)) && (!(ity == nil)) && alTruthy(xalT9cTyCompatP(dty, ity))) {
		return alCons(true, dty)
	} else if (alTruthy(xalT9cTyMentionsCallerTvP(ity, alAt(ctx, 5))) &&
		(!(alTruthy(xalT9cDynamicAnnP(xat9ExpandAnn(ann, alAt(ctx, 9), xat9Vars(mapKeys(alAt(ctx, 5)), map[any]any{}))))))) {
		return alCons(nil, alCat("Trait error: typed binding ", stringDowncase(alStr(nm)), " declares another type than its value", " of a caller type variable inside a constrained generic"))
	} else {
		return alCons(true, nil)
	}
}

// Rewrites one binding list, rejecting binders that shadow trait methods or generics and extending the environment;
// `let*` sees earlier binders while `let` and `par-let` evaluate initializers in the outer scope.
// local
func xalT9cRwBinds(bs any, ienv map[string]any, cur map[string]any, seq bool, ictx []any, cctx []any, acc []any) XalRespair {
	if (!pairp(bs)) {
		return alCons(true, []any{reverse(acc), cur, cctx})
	} else if (!(pairp(alHead(bs)) &&
		alTruthy(xalProperListP(alHead(bs))) &&
		(xalProperListLen(alHead(bs)) == 2))) {
		return xalT9cRwBinds(alTail(bs), ienv, cur, seq, ictx, cctx, alCons(alHead(bs), acc))
	} else {
		b := alHead(bs)
		bv := alHead(b)
		return xalLetOk(
			(ir(xalT9cRw(nth(1, b), ienv, ictx)))(),
			func() any {
				typed := alAnd(
					pairp(bv),
					func() any {
						return alAnd(
							xalProperListP(bv),
							func() any {
								return ((xalProperListLen(bv) == 2) && symbolp(alHead(bv)) && (!(alHead(bv) == nil)))
							},
						)
					},
				)
				nm := func() any {
					if alTruthy(typed) {
						return alHead(bv)
					} else if (symbolp(bv) && (!(bv == nil))) {
						return bv
					} else {
						return nil
					}
				}()
				return xalLetOk(
					(_sh(func() any { if (nm == nil) { return alCons(true, true) }; return xalT9cCheckShadow([]any{nm}, ictx) }()))(
						ty(
							func() any {
								if alTruthy(typed) {
									return xalT9cBindTy(
										nm,
										nth(1, bv),
										xalT9cTyOf(nth(1, bv), alAt(ictx, 5), alAt(ictx, 7)),
										alAt(ir, 1),
										ictx,
									)
								} else {
									return alCons(true, alAt(ir, 1))
								}
							}(),
						),
					),
					func() any {
						ncur := func() any { if (nm == nil) { return cur }; return alPut(cur, stringDowncase(alStr(nm)), ty) }()
						ncctx := func() any { if (nm == nil) { return cctx }; return xalT9cDropGuarded([]any{nm}, cctx) }()
						return xalT9cRwBinds(
							alTail(bs),
							func() any { if alTruthy(seq) { return ncur }; return ienv }(),
							ncur,
							seq,
							func() any { if alTruthy(seq) { return ncctx }; return ictx }(),
							ncctx,
							alCons([]any{bv, alAt(ir, 0)}, acc),
						)
					}(),
				)
			}(),
		)
	}
}

// Rewrites a body form list like `xal-t9c-rw-list`, also returning the inferred type of its last form (nil for an
// empty or dotted list), so a `let` has the type its body returns.
// local
func xalT9cRwBody(xs any, env map[string]any, ctx []any, acc []any, lty any) XalRespair {
	if (xs == nil) {
		return alCons(true, []any{reverse(acc), lty})
	} else if (!pairp(xs)) {
		return alCons(true, []any{xalRevAppend(acc, xs), nil})
	} else {
		return xalLetOk(
			(r(xalT9cRw(alHead(xs), env, ctx)))(),
			xalT9cRwBody(alTail(xs), env, ctx, alCons(alAt(r, 0), acc), alAt(r, 1)),
		)
	}
}

// Rewrites `let` / `let*` / `par-let`, threading binder types into the body environment; the form has the type of
// its last body form, as in the compiler.
// local
func xalT9cRwLet(e any, env map[string]any, ctx []any, seq bool) XalRespair {
	if (!pairp(alTail(e))) {
		return xalT9cRwPlain(e, xalT9cHead(e), env, ctx)
	} else {
		return xalLetOk(
			(br(xalT9cRwBinds(alHead(alTail(e)), env, env, seq, ctx, ctx, nil)))(),
			xalLetOk(
				(body(xalT9cRwBody(alTail(alTail(e)), alAt(br, 1), alAt(br, 2), nil, nil)))(),
				alCons(true, []any{alCons(alHead(e), alCons(alAt(br, 0), alAt(body, 0))), alAt(body, 1)}),
			),
		)
	}
}

// Rewrites a lambda body after checking parameter shadowing, clearing lambda params as unknown.
// local
func xalT9cRwLambda(e any, env map[string]any, ctx []any) XalRespair {
	if (!pairp(alTail(e))) {
		return alCons(true, []any{e, nil})
	} else {
		ps := alHead(alTail(e))
		bnames := xalT9cBinderNames(ps, nil)
		nenv := xalT9cClearPat([]any{ps}, env)
		lctx := xalT9cDropGuarded(bnames, ctx)
		rest := alTail(alTail(e))
		sp := xalT9cSplitAt(
			rest,
			func() any { if (pairp(rest) && alEq(alHead(rest), alSym("->"))) { return 2 }; return 0 }(),
			nil,
		)
		return xalLetOk(
			(_sh(xalT9cCheckShadow(bnames, ctx)))(body(xalT9cRwList(alTail(sp), nenv, lctx, nil))),
			alCons(true, []any{alCons(alHead(e), alCons(ps, xalAppendFast(alHead(sp), body))), nil}),
		)
	}
}

// Rewrites `bind` / `mv-let` after checking binder shadowing; its multiple-value binders shadow as unknown.
// local
func xalT9cRwBind(e any, env map[string]any, ctx []any) XalRespair {
	if (!(pairp(alTail(e)) && pairp(alTail(alTail(e))))) {
		return xalT9cRwPlain(e, xalT9cHead(e), env, ctx)
	} else {
		bnames := xalT9cBinderNames(alHead(alTail(e)), nil)
		nenv := xalT9cClearPat([]any{alHead(alTail(e))}, env)
		bctx := xalT9cDropGuarded(bnames, ctx)
		return xalLetOk(
			(_sh(xalT9cCheckShadow(bnames, ctx)))(
				pr(xalT9cRw(nth(2, e), env, ctx)),
				body(xalT9cRwList(alTail(alTail(alTail(e))), nenv, bctx, nil)),
			),
			alCons(true, []any{alCons(alHead(e), alCons(alHead(alTail(e)), alCons(alAt(pr, 0), body))), nil}),
		)
	}
}

// Rewrites each match arm under a pattern-shadowed environment, refusing patterns that shadow trait/generic names.
// local
func xalT9cRwClauses(cls any, env map[string]any, ctx []any, acc []any) XalRespair {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cls)) {
		return alCons(true, xalRevAppend(acc, cls))
	} else {
		sp := xalSplitMatchClause(alHead(cls))
		if (alAt(sp, 0) == nil) {
			return xalT9cRwClauses(alTail(cls), env, ctx, alCons(alHead(cls), acc))
		} else {
			pnames := xalT9cPatNames([]any{alAt(sp, 1)}, nil)
			nenv := xalT9cClearPat([]any{alAt(sp, 1)}, env)
			cctx := xalT9cDropGuarded(pnames, ctx)
			return xalLetOk(
				(_sh(xalT9cCheckShadow(pnames, ctx)))(
					gr(func() any { if alTruthy(alAt(sp, 2)) { return xalT9cRw(alAt(sp, 3), nenv, cctx) }; return alCons(true, []any{nil, nil}) }()),
					br(xalT9cRwList(alAt(sp, 4), nenv, cctx, nil)),
				),
				xalT9cRwClauses(
					alTail(cls),
					env,
					ctx,
					alCons(func() any { if alTruthy(alAt(sp, 2)) { return alCons(alAt(sp, 1), alCons(alHead(alTail(alHead(cls))), alCons(alAt(gr, 0), br))) }; return alCons(alAt(sp, 1), br) }(), acc),
				),
			)
		}
	}
}

// Rewrites a `match`: patterns stay verbatim and only the scrutinee, guards and arm bodies are rewritten.
// local
func xalT9cRwMatch(e any, env map[string]any, ctx []any) XalRespair {
	if (!pairp(alTail(e))) {
		return alCons(true, []any{e, nil})
	} else {
		return xalLetOk(
			(sr(xalT9cRw(alHead(alTail(e)), env, ctx)))(cls(xalT9cRwClauses(alTail(alTail(e)), env, ctx, nil))),
			alCons(true, []any{alCons(alHead(e), alCons(alAt(sr, 0), cls)), nil}),
		)
	}
}

// Rewrites the bodies of `case` arms, leaving every literal key list untouched.
// local
func xalT9cRwCaseCls(cls any, env map[string]any, ctx []any, acc []any) XalRespair {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cls)) {
		return alCons(true, xalRevAppend(acc, cls))
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return xalT9cRwCaseCls(alTail(cls), env, ctx, alCons(alHead(cls), acc))
	} else {
		return xalLetOk(
			(br(xalT9cRwList(alTail(alHead(cls)), env, ctx, nil)))(),
			xalT9cRwCaseCls(alTail(cls), env, ctx, alCons(alCons(alHead(alHead(cls)), br), acc)),
		)
	}
}

// Rewrites a `case` scrutinee and arm bodies while its datum keys stay verbatim.
// local
func xalT9cRwCase(e any, env map[string]any, ctx []any) XalRespair {
	if (!pairp(alTail(e))) {
		return alCons(true, []any{e, nil})
	} else {
		return xalLetOk(
			(sr(xalT9cRw(alHead(alTail(e)), env, ctx)))(cls(xalT9cRwCaseCls(alTail(alTail(e)), env, ctx, nil))),
			alCons(true, []any{alCons(alHead(e), alCons(alAt(sr, 0), cls)), nil}),
		)
	}
}

// Rewrites every test and body expression of a `cond` clause list.
// local
func xalT9cRwCondCls(cls any, env map[string]any, ctx []any, acc []any) XalRespair {
	if (cls == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(cls)) {
		return alCons(true, xalRevAppend(acc, cls))
	} else if (!(pairp(alHead(cls)) && alTruthy(xalProperListP(alHead(cls))))) {
		return xalT9cRwCondCls(alTail(cls), env, ctx, alCons(alHead(cls), acc))
	} else {
		return xalLetOk(
			(br(xalT9cRwList(alHead(cls), env, ctx, nil)))(),
			xalT9cRwCondCls(alTail(cls), env, ctx, alCons(br, acc)),
		)
	}
}

// Rewrites a `cond`, keeping its clause structure intact.
// local
func xalT9cRwCond(e any, env map[string]any, ctx []any) XalRespair {
	return xalLetOk(
		(cls(xalT9cRwCondCls(alTail(e), env, ctx, nil)))(),
		alCons(true, []any{alCons(alHead(e), cls), nil}),
	)
}

// Infers a trait call's receiver type across every parameter whose trait type is `tvlow`, failing closed if
// any such argument has an unknown type or disagrees with another receiver position. Accepts a bare `nil`
// literal as the false value once a preceding receiver established `bool`, matching the compiler.
// local
func xalT9cFindReceiverTy(tps any, args any, atys []any, tvlow string, cur any, hn string) XalRespair {
	if ((!pairp(tps)) || (atys == nil)) {
		if (cur == nil) {
			return alCons(nil, alCat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred"))
		} else {
			return alCons(true, cur)
		}
	} else {
		pty := nth(1, alHead(tps))
		if (!(symbolp(pty) && (!(pty == nil)) && alEqual(stringDowncase(alStr(pty)), tvlow))) {
			return xalT9cFindReceiverTy(
				alTail(tps),
				func() any { if pairp(args) { return alTail(args) }; return nil }(),
				alTail(atys),
				tvlow,
				cur,
				hn,
			)
		} else {
			aty := alHead(atys)
			if (alEqual(cur, "bool") && pairp(args) && (alHead(args) == nil)) {
				return xalT9cFindReceiverTy(alTail(tps), alTail(args), alTail(atys), tvlow, cur, hn)
			} else if ((aty == nil) || ((!stringp(aty)) && (!pairp(aty)))) {
				return alCons(nil, alCat("Trait error: unconstrained trait method call ", hn, ": the receiver type cannot be inferred"))
			} else if ((!(cur == nil)) && (!(alEqual(xalT9cTyKey(cur), xalT9cTyKey(aty))))) {
				return alCons(nil, alCat("Trait error: inconsistent receiver types in trait method call ", hn))
			} else {
				return xalT9cFindReceiverTy(
					alTail(tps),
					func() any { if pairp(args) { return alTail(args) }; return nil }(),
					alTail(atys),
					tvlow,
					aty,
					hn,
				)
			}
		}
	}
}

// Resolves a trait method call against the static receiver type across all `tv`-typed parameters: inside a
// generic the receiver's type variable must carry this trait, at a concrete type the impl must exist.
// local
func xalT9cRwTraitCall(e any, hn string, env map[string]any, ctx []any) XalRespair {
	tlow := alGet(alAt(ctx, 0), hn)
	trec := alGet(alAt(ctx, 1), tlow)
	tm := xalT9cFindMethod(alAt(trec, 2), hn)
	nargs := xalProperListLen(alTail(e))
	want := xalProperListLen(alAt(tm, 1))
	if (!(nargs == want)) {
		return alCons(nil, alCat("Trait error: arity mismatch: trait method ", hn, " expects ", alStr(want), " arguments but got ", alStr(nargs)))
	} else if (nargs == 0) {
		return alCons(nil, alCat("Trait error: trait method ", hn, " has no receiver argument"))
	} else {
		return xalLetOk(
			(ar(xalT9cRwArgs(alTail(e), env, ctx, nil, nil)))(
				rty(
					xalT9cFindReceiverTy(
						alAt(tm, 1),
						alTail(e),
						alAt(ar, 1),
						stringDowncase(alStr(alAt(trec, 1))),
						nil,
						hn,
					),
				),
			),
			func() any {
				tvlow := stringDowncase(alStr(alAt(trec, 1)))
				rkey := xalT9cTyKey(rty)
				rsub := alPut(map[any]any{}, tvlow, xalT9cTyExpr(rty))
				rt := xalT9cTyOf(xalT9cSubst(alAt(tm, 2), rsub), alAt(ctx, 5), alAt(ctx, 7))
				return xalLetOk(
					(_nr(func() any { if alEq(alAt(ctx, 6), alSym("check")) { return xalT9cCheckTraitNonrecv(alAt(tm, 1), alAt(ar, 1), tvlow, rsub, ctx, hn) }; return alCons(true, true) }()))(),
					func() any {
						if (stringp(rty) && alHas(alAt(ctx, 5), rty)) {
							if (!(alTruthy(xalT9cStrMemP(tlow, alGet(alAt(ctx, 5), rty))))) {
								return alCons(nil, alCat("Trait error: unconstrained trait method call ", hn, ": type variable ", rty, " is not constrained by trait ", tlow))
							} else {
								return alCons(true, []any{alCons(alHead(e), alAt(ar, 0)), rt})
							}
						} else if (!(alTruthy(xalT9cConcreteTyP(rty, alAt(ctx, 7))) ||
							alTruthy(xalT9cContainerTyP(rty, alAt(ctx, 7))))) {
							return alCons(nil, alCat("Trait error: unconstrained trait method call ", hn))
						} else if (!(alHas(alAt(ctx, 2), alCat(tlow, "/", rkey)))) {
							return alCons(nil, alCat("Trait error: missing impl of trait ", tlow, " for ", rkey))
						} else {
							return alCons(true, []any{alCons(xalT9cImplName(tlow, rkey, hn), alAt(ar, 0)), rt})
						}
					}(),
				)
			}(),
		)
	}
}

// Canonical lowercase s-expression rendering of a `xal-t9c-ty-of` type value, the key a parameterized
// impl's type component is z-encoded from: `("list" "i64")` renders as `(list i64)`, exactly as
// `xa-tr-ty-key` keys it, so the mangled components stay injective and contain no bare `_`.
// local
func xalT9cTyKey(cty any) string {
	if stringp(cty) {
		return cty
	} else if (pairp(cty) && alTruthy(xalProperListP(cty))) {
		return alCat("(", xalJoin(xalT9cTyKeyList(cty, nil), " "), ")")
	} else {
		return ""
	}
}

// Renders every component of a container type value for `xal-t9c-ty-key`.
// local
func xalT9cTyKeyList(xs any, acc []string) []string {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xalT9cTyKeyList(alTail(xs), alCons(xalT9cTyKey(alHead(xs)), acc))
	}
}

// Rebuilds the Alien type EXPRESSION of a type value, so an instantiated impl's parameters and return type
// are written in the source language again (`("list" "i64")` -> `(list i64)`).
// local
func xalT9cTyExpr(cty any) any {
	if stringp(cty) {
		return alSym(cty)
	} else if (pairp(cty) && alTruthy(xalProperListP(cty))) {
		return alCons(alSym(alHead(cty)), xalT9cTyExprList(alTail(cty), nil))
	} else {
		return nil
	}
}

// Rebuilds the type-expression arguments of a container type value.
// local
func xalT9cTyExprList(xs any, acc []any) []any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xalT9cTyExprList(alTail(xs), alCons(xalT9cTyExpr(alHead(xs)), acc))
	}
}

// True for a container type value a parameterized impl may be attached to: a `list`, `pair`, `vec` or
// `pvec` whose component types are themselves modelled.
// local
func xalT9cContainerTyP(cty any, mts map[string]bool) bool {
	return (pairp(cty) &&
		alTruthy(xalProperListP(cty)) &&
		stringp(alHead(cty)) &&
		alTruthy(func() any {
			h := alHead(cty)
			return (alEqual(h, "list") || alEqual(h, "pair") || alEqual(h, "pvec"))
		}()) &&
		alTruthy(xalT9cContainerArgsOkP(alTail(cty), mts)))
}

// Component check of `xal-t9c-container-ty-p`.
// local
func xalT9cContainerArgsOkP(xs any, mts map[string]bool) bool {
	if (!pairp(xs)) {
		return true
	} else if (alTruthy(xalT9cConcreteTyP(alHead(xs), mts)) || alTruthy(xalT9cContainerTyP(alHead(xs), mts))) {
		return xalT9cContainerArgsOkP(alTail(xs), mts)
	} else {
		return nil
	}
}

// Nesting depth of a type value, the measure the parameterized-impl recursion cap of 16 bounds.
// local
func xalT9cTyDepth(cty any) int64 {
	if (!(pairp(cty) && alTruthy(xalProperListP(cty)))) {
		return 0
	} else {
		return alWrap((1 + xalT9cTyDepthList(alTail(cty), 0)))
	}
}

// Deepest component of a container type value.
// local
func xalT9cTyDepthList(xs any, best int64) int64 {
	if (!pairp(xs)) {
		return best
	} else {
		return xalT9cTyDepthList(
			alTail(xs),
			func() any {
				d := xalT9cTyDepth(alHead(xs))
				if (d > best) {
					return d
				} else {
					return best
				}
			}(),
		)
	}
}

// Parses one parameterized `(impl ((a Ord) ...) (Trait <pattern>) member ...)` block into the record
// (vec trait-low constraints pattern members what), failing closed on every malformed shape.
// local
func xalT9cParseParamImpl(f any, traits map[string]any) XalRespair {
	cs := alHead(alTail(f))
	hdr := nth(2, f)
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 3))) {
		return alCons(nil, "Trait error: malformed parameterized impl block")
	} else if (!(pairp(cs) && alTruthy(xalProperListP(cs)))) {
		return alCons(nil, "Trait error: malformed constraint list of a parameterized impl")
	} else if (!(pairp(hdr) &&
		alTruthy(xalProperListP(hdr)) &&
		(xalProperListLen(hdr) == 2) &&
		symbolp(alHead(hdr)) &&
		(!(alHead(hdr) == nil)))) {
		return alCons(nil, "Trait error: malformed parameterized impl header, expected (TraitName Pattern)")
	} else {
		tlow := stringDowncase(alStr(alHead(hdr)))
		if (!(alHas(traits, tlow))) {
			return alCons(nil, alCat("Trait error: impl of undeclared trait ", tlow))
		} else {
			return xalLetOk(
				(bs(xalT9cParseImplCstrs(cs, alHead(hdr), traits, map[any]any{}, nil)))(),
				alCons(true, []any{
					tlow,
					bs,
					nth(1, hdr),
					alTail(alTail(alTail(f))),
					alCat("impl (", tlow, " ", formatSexp(nth(1, hdr)), ")"),
				}),
			)
		}
	}
}

// Validates a parameterized impl's `((a Ord) (b Ord))` constraint list, closing each variable's bounds
// under the supertrait relation and rejecting undeclared traits and duplicate variables.
// local
func xalT9cParseImplCstrs(cs any, tname any, traits map[string]any, seen map[string]bool, acc []any) XalRespair {
	if (cs == nil) {
		return alCons(true, reverse(acc))
	} else if (!(pairp(cs) &&
		pairp(alHead(cs)) &&
		alTruthy(xalProperListP(alHead(cs))) &&
		(xalProperListLen(alHead(cs)) >= 2) &&
		alTruthy(xalTparamSymValidP(alHead(alHead(cs)))))) {
		return alCons(nil, alCat("Trait error: every constraint of impl ", alStr(tname), " must be a (tyvar Trait ...) pair"))
	} else if alHas(seen, stringDowncase(alStr(alHead(alHead(cs))))) {
		return alCons(nil, alCat("Trait error: duplicate type variable ", alStr(alHead(alHead(cs))), " in impl ", alStr(tname)))
	} else {
		tv := alHead(alHead(cs))
		return xalLetOk(
			(bs0(xalT9cParseBounds(alTail(alHead(cs)), tname, tv, traits, map[any]any{}, nil)))(bs(xalT9cCloseBounds(bs0, traits))),
			xalT9cParseImplCstrs(
				alTail(cs),
				tname,
				traits,
				alPut(seen, stringDowncase(alStr(tv)), true),
				alCons(alCons(stringDowncase(alStr(tv)), bs), acc),
			),
		)
	}
}

// Matches a parameterized impl's type pattern against a concrete type value, binding each constraint type
// variable; returns (cons t solution) or (cons nil nil) when the pattern does not apply.
// local
func xalT9cMatchPat(pat any, cty any, tvs map[string]any, sol map[string]any) struct{ Head bool; Tail any } {
	if (symbolp(pat) && (!(pat == nil)) && alHas(tvs, stringDowncase(alStr(pat)))) {
		k := stringDowncase(alStr(pat))
		if (!(alHas(sol, k))) {
			return struct{ Head bool; Tail any }{Head: true, Tail: alPut(sol, k, cty)}
		} else if alEqual(xalT9cTyKey(sol[k]), xalT9cTyKey(cty)) {
			return struct{ Head bool; Tail any }{Head: true, Tail: sol}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		}
	} else if (symbolp(pat) && (!(pat == nil))) {
		if (stringp(cty) && alEqual(stringDowncase(alStr(pat)), cty)) {
			return struct{ Head bool; Tail any }{Head: true, Tail: sol}
		} else {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		}
	} else if (pairp(pat) &&
		alTruthy(xalProperListP(pat)) &&
		symbolp(alHead(pat)) &&
		pairp(cty) &&
		alTruthy(xalProperListP(cty)) &&
		stringp(alHead(cty)) &&
		alEqual(stringDowncase(alStr(alHead(pat))), alHead(cty)) &&
		(xalProperListLen(alTail(pat)) == xalProperListLen(alTail(cty)))) {
		return xalT9cMatchPatList(alTail(pat), alTail(cty), tvs, sol)
	} else {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	}
}

// Matches the arguments of a container pattern componentwise.
// local
func xalT9cMatchPatList(ps any, cs any, tvs map[string]any, sol map[string]any) struct{ Head bool; Tail any } {
	if ((!pairp(ps)) && (!pairp(cs))) {
		return struct{ Head bool; Tail any }{Head: true, Tail: sol}
	} else if ((!pairp(ps)) || (!pairp(cs))) {
		return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
	} else {
		r := xalT9cMatchPat(alHead(ps), alHead(cs), tvs, sol)
		if (alHead(r) == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		} else {
			return xalT9cMatchPatList(alTail(ps), alTail(cs), tvs, alTail(r))
		}
	}
}

// The type-variable set of a parameterized impl's constraint list.
// local
func xalT9cPimplTvs(bs []any, acc map[string]any) map[string]any {
	if (bs == nil) {
		return acc
	} else {
		return xalT9cPimplTvs(alTail(bs), alPut(acc, alHead(alHead(bs)), alTail(alHead(bs))))
	}
}

// True for an `(impl ((a Ord)) (Trait pattern) ...)` block, whose first argument is a constraint list.
// local
func xalT9cParamImplP(f any) bool {
	return (alEq(xalT9cKind(f), alSym("impl")) &&
		alTruthy(xalProperListP(f)) &&
		pairp(alTail(f)) &&
		pairp(alHead(alTail(f))) &&
		pairp(alHead(alHead(alTail(f)))))
}

// Collects and validates every parameterized impl of the program.
// local
func xalT9cCollectParamImpls(forms any, traits map[string]any, acc []any) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, reverse(acc))
	} else if alTruthy(xalT9cParamImplP(alHead(forms))) {
		return xalLetOk(
			(pr(xalT9cParseParamImpl(alHead(forms), traits)))(),
			xalT9cCollectParamImpls(alTail(forms), traits, alCons(pr, acc)),
		)
	} else {
		return xalT9cCollectParamImpls(alTail(forms), traits, acc)
	}
}

// Structural membership of a type value in a demand list, compared by canonical key.
// local
func xalT9cTyMemP(cty any, xs []any) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(xalT9cTyKey(alHead(xs)), xalT9cTyKey(cty)) {
		return true
	} else {
		return xalT9cTyMemP(cty, alTail(xs))
	}
}

// Adds one type value and every sub-component of it to the demand set a parameterized impl is
// monomorphized against: a program that reads an element back out of `(list (list i64))` demands the
// inner `(list i64)` too.
// local
func xalT9cAddDemand(cty any, acc []any) []any {
	if (cty == nil) {
		return acc
	} else {
		acc1 := func() any { if alTruthy(xalT9cTyMemP(cty, acc)) { return acc }; return alCons(cty, acc) }()
		if (pairp(cty) && alTruthy(xalProperListP(cty))) {
			return xalT9cAddDemandList(alTail(cty), acc1)
		} else {
			return acc1
		}
	}
}

// Adds every component of a container type value to the demand set.
// local
func xalT9cAddDemandList(xs any, acc []any) []any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xalT9cAddDemandList(alTail(xs), xalT9cAddDemand(alHead(xs), acc))
	}
}

// Walks the elements of a form for `xal-t9c-demand-walk`.
// local
func xalT9cDemandWalkList(xs any, mts map[string]bool, acc []any) []any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xalT9cDemandWalkList(alTail(xs), mts, xalT9cDemandWalk(alHead(xs), mts, acc))
	}
}

// Walks a form collecting every sub-expression that reads as a modelled container type.
// local
func xalT9cDemandWalk(e any, mts map[string]bool, acc []any) []any {
	if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return acc
	} else {
		cty := xalT9cTyOf(e, map[any]any{}, mts)
		if alTruthy(xalT9cContainerTyP(cty, mts)) {
			return xalT9cAddDemand(cty, acc)
		} else {
			return xalT9cDemandWalkList(e, mts, acc)
		}
	}
}

// The demand set of the whole program: every modelled container type its forms mention, which is what
// drives on-demand monomorphization of the parameterized impls.
// local
func xalT9cDemandTypes(forms any, mts map[string]bool, acc []any) []any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		return xalT9cDemandTypes(alTail(forms), mts, xalT9cDemandWalk(alHead(forms), mts, acc))
	}
}

// Substitution mapping each solved impl type variable to the concrete type EXPRESSION it stands for.
// local
func xalT9cPimplSub(keys []string, sol map[string]any, acc map[string]any) map[string]any {
	if (keys == nil) {
		return acc
	} else {
		return xalT9cPimplSub(alTail(keys), sol, alPut(acc, alHead(keys), xalT9cTyExpr(sol[alHead(keys)])))
	}
}

// Component check of `xal-t9c-check-elem-impls` over one type variable's trait bounds.
// local
func xalT9cCheckElemBounds(trList []string, ty string, impls map[string]bool, what string) XalRespair {
	if (trList == nil) {
		return alCons(true, nil)
	} else if alHas(impls, alCat(alHead(trList), "/", ty)) {
		return xalT9cCheckElemBounds(alTail(trList), ty, impls, what)
	} else {
		return alCons(nil, alCat("Trait error: ", what, " needs an impl of trait ", alHead(trList), " for ", ty))
	}
}

// True when every element impl a parameterized instance needs already exists. A container whose elements do
// not implement the bounds is not an instance of the impl at all, so it is skipped rather than generated.
// local
func xalT9cElemImplsOkP(bs []any, sol map[string]any, impls map[string]bool) struct{ Head bool; Tail any } {
	if (bs == nil) {
		return struct{ Head bool; Tail any }{Head: true, Tail: nil}
	} else {
		tv := alHead(alHead(bs))
		ty := xalT9cTyKey(sol[tv])
		if (alHead(xalT9cCheckElemBounds(alTail(alHead(bs)), ty, impls, "")) == nil) {
			return struct{ Head bool; Tail any }{Head: nil, Tail: nil}
		} else {
			return xalT9cElemImplsOkP(alTail(bs), sol, impls)
		}
	}
}

// Instantiates one parameterized impl at one demanded concrete type, producing an ordinary concrete
// `(impl (Trait <type>) member ...)` form the normal lowering then verifies with full kernel certificates.
// local
func xalT9cInstParamImpl(p []any, cty any, sol map[string]any) XalRespair {
	tvs := xalT9cPimplTvs(alAt(p, 1), map[any]any{})
	sub := xalT9cPimplSub(mapKeys(tvs), sol, map[any]any{})
	tvset := xalT9cTvsetOfKeys(mapKeys(tvs), map[any]any{})
	return xalLetOk(
		(members(xalT9cInstMembers(alAt(p, 3), sub, tvset, nil)))(),
		alCons(true, alCons(alSym("impl"), alCons([]any{alSym(alAt(p, 0)), xalT9cTyExpr(cty)}, members))),
	)
}

// Marks every impl type variable so one used in a value position fails closed during instantiation.
// local
func xalT9cTvsetOfKeys(ks []string, acc map[string]any) map[string]any {
	if (ks == nil) {
		return acc
	} else {
		return xalT9cTvsetOfKeys(alTail(ks), alPut(acc, alHead(ks), true))
	}
}

// Capture-avoiding instantiation of one parameterized impl member: the impl type variables are replaced
// inside TYPE annotations only, never in value binders or value references.
// local
func xalT9cInstMember(d any, sub map[string]any, tvset map[string]any) XalRespair {
	if (!(pairp(d) &&
		alTruthy(xalProperListP(d)) &&
		(xalProperListLen(d) >= 5) &&
		alEq(nth(3, d), alSym("->")))) {
		return alCons(nil, "Trait error: malformed member def in a parameterized impl")
	} else {
		nps := xalT9cSubstBinders(nth(2, d), sub, nil)
		nret := xalT9cSubst(nth(4, d), sub)
		return xalLetOk(
			(tail(xalT9cInstList(alTail(alTail(alTail(alTail(alTail(d))))), sub, tvset, nil)))(),
			alCons(true, alCons(alHead(d), alCons(alHead(alTail(d)), alCons(nps, alCons(alSym("->"), alCons(nret, tail)))))),
		)
	}
}

// Instantiates every member of a parameterized impl in source order.
// local
func xalT9cInstMembers(ms any, sub map[string]any, tvset map[string]any, acc []any) XalRespair {
	if (!pairp(ms)) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(mr(xalT9cInstMember(alHead(ms), sub, tvset)))(),
			xalT9cInstMembers(alTail(ms), sub, tvset, alCons(mr, acc)),
		)
	}
}

// Structural unifiability of two impl type patterns: a constraint type variable on either side unifies
// with anything, so `(list a)` and `(list b)` overlap and `(list a)` and `(pair a b)` do not.
// local
func xalT9cPatsUnifyP(a any, b any, atvs map[string]any, btvs map[string]any) bool {
	if (symbolp(a) && (!(a == nil)) && alHas(atvs, stringDowncase(alStr(a)))) {
		return true
	} else if (symbolp(b) && (!(b == nil)) && alHas(btvs, stringDowncase(alStr(b)))) {
		return true
	} else if (symbolp(a) && symbolp(b)) {
		return alEqual(stringDowncase(alStr(a)), stringDowncase(alStr(b)))
	} else if (pairp(a) &&
		alTruthy(xalProperListP(a)) &&
		pairp(b) &&
		alTruthy(xalProperListP(b)) &&
		(xalProperListLen(a) == xalProperListLen(b))) {
		return xalT9cPatsUnifyListP(a, b, atvs, btvs)
	} else {
		return nil
	}
}

// Componentwise unifiability of two impl type patterns.
// local
func xalT9cPatsUnifyListP(as any, bs any, atvs map[string]any, btvs map[string]any) bool {
	if ((!pairp(as)) && (!pairp(bs))) {
		return true
	} else if ((!pairp(as)) || (!pairp(bs))) {
		return nil
	} else if (!(alTruthy(xalT9cPatsUnifyP(alHead(as), alHead(bs), atvs, btvs)))) {
		return nil
	} else {
		return xalT9cPatsUnifyListP(alTail(as), alTail(bs), atvs, btvs)
	}
}

// True when some parameterized impl of trait `tlow` has a pattern that unifies with `pat`.
// local
func xalT9cPimplCoversP(ps []any, tlow string, pat any, tvs map[string]any) bool {
	if (ps == nil) {
		return nil
	} else if (alEqual(alAt(alHead(ps), 0), tlow) &&
		alTruthy(xalT9cPatsUnifyP(
			pat,
			alAt(alHead(ps), 2),
			tvs,
			xalT9cPimplTvs(alAt(alHead(ps), 1), map[any]any{}),
		))) {
		return true
	} else {
		return xalT9cPimplCoversP(alTail(ps), tlow, pat, tvs)
	}
}

// Every supertrait of a parameterized impl's trait needs a parameterized impl of its own that covers the
// same shape, or the generated instance would call a supertrait method with no impl behind it.
// local
func xalT9cCheckPimplSupers(sups []string, ps []any, p []any, tvs map[string]any) XalRespair {
	if (sups == nil) {
		return alCons(true, nil)
	} else if alTruthy(xalT9cPimplCoversP(ps, alHead(sups), alAt(p, 2), tvs)) {
		return xalT9cCheckPimplSupers(alTail(sups), ps, p, tvs)
	} else {
		return alCons(nil, alCat("Trait error: ", alAt(p, 4), " needs a parameterized impl of its supertrait ", alHead(sups), " for the same type"))
	}
}

// Rejects two parameterized impls of one trait whose patterns can both match a single concrete type.
// local
func xalT9cCheckPimplOverlap(rest []any, p []any, tvs map[string]any) XalRespair {
	if (rest == nil) {
		return alCons(true, nil)
	} else if (alEqual(alAt(alHead(rest), 0), alAt(p, 0)) &&
		alTruthy(xalT9cPatsUnifyP(
			alAt(p, 2),
			alAt(alHead(rest), 2),
			tvs,
			xalT9cPimplTvs(alAt(alHead(rest), 1), map[any]any{}),
		))) {
		return alCons(nil, alCat("Trait error: overlapping impls: ", alAt(p, 4), " and ", alAt(alHead(rest), 4), " both match one concrete type"))
	} else {
		return xalT9cCheckPimplOverlap(alTail(rest), p, tvs)
	}
}

// Rejects a parameterized impl that also matches a concrete impl of the same trait already in the program.
// local
func xalT9cCheckPimplConcrete(cs []any, p []any, tvs map[string]any) XalRespair {
	if (cs == nil) {
		return alCons(true, nil)
	} else if (alEqual(alHead(alHead(cs)), alAt(p, 0)) &&
		alTruthy(alHead(xalT9cMatchPat(alAt(p, 2), alTail(alHead(cs)), tvs, map[any]any{})))) {
		return alCons(nil, alCat("Trait error: overlapping impls: ", alAt(p, 4), " also matches the concrete impl of ", alAt(p, 0), " for ", xalT9cTyKey(alTail(alHead(cs)))))
	} else {
		return xalT9cCheckPimplConcrete(alTail(cs), p, tvs)
	}
}

// Validates one parameterized impl on its DEFINITION, whether or not the program ever demands an instance:
// its members are checked against the trait signature at the pattern type (shape, purity, duplicates,
// unknown and missing methods), its supertraits must be covered, and it may not overlap another impl.
// local
func xalT9cValidatePimpl(p []any, rest []any, all []any, cs []any, traits map[string]any) XalRespair {
	tlow := alAt(p, 0)
	tvs := xalT9cPimplTvs(alAt(p, 1), map[any]any{})
	trec := traits[tlow]
	pkey := xalT9cTyKeyPat(alAt(p, 2))
	return xalLetOk(
		(_o(xalT9cCheckPimplOverlap(rest, p, tvs)))(
			_c(xalT9cCheckPimplConcrete(cs, p, tvs)),
			sups(xalT9cSupersOf(tlow, traits)),
			_s(xalT9cCheckPimplSupers(sups, all, p, tvs)),
			lr(xalT9cLowerMembers(alAt(p, 3), trec, tlow, pkey, alAt(p, 2), alAt(p, 4), map[any]any{}, nil)),
		),
		xalLetOk(
			(_d(xalT9cAddDefaults(alAt(trec, 2), trec, tlow, pkey, alAt(p, 2), alAt(p, 4), alTail(lr), nil)))(),
			alCons(true, nil),
		),
	)
}

// Canonical rendering of an impl type PATTERN, used only in messages and as a placeholder impl key.
// local
func xalT9cTyKeyPat(pat any) string {
	if (symbolp(pat) && (!(pat == nil))) {
		return stringDowncase(alStr(pat))
	} else if (pairp(pat) && alTruthy(xalProperListP(pat))) {
		return alCat("(", xalJoin(xalT9cTyKeyPatList(pat, nil), " "), ")")
	} else {
		return ""
	}
}

// Renders every component of an impl type pattern.
// local
func xalT9cTyKeyPatList(xs any, acc []string) []string {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		return xalT9cTyKeyPatList(alTail(xs), alCons(xalT9cTyKeyPat(alHead(xs)), acc))
	}
}

// Validates every parameterized impl of the program in source order.
// local
func xalT9cValidatePimpls(ps []any, all []any, cs []any, traits map[string]any) XalRespair {
	if (ps == nil) {
		return alCons(true, nil)
	} else {
		return xalLetOk(
			(_r(xalT9cValidatePimpl(alHead(ps), alTail(ps), all, cs, traits)))(),
			xalT9cValidatePimpls(alTail(ps), all, cs, traits),
		)
	}
}

// The `(trait . type-value)` pairs of the program's concrete impls at CONTAINER types, which a
// parameterized impl may not overlap.
// local
func xalT9cConcreteCtys(forms any, mts map[string]bool, acc []any) []any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if ((!(alEq(xalT9cKind(f), alSym("impl")))) || alTruthy(xalT9cParamImplP(f))) {
			return xalT9cConcreteCtys(alTail(forms), mts, acc)
		} else {
			hdr := func() any { if (alTruthy(xalProperListP(f)) && pairp(alTail(f))) { return alHead(alTail(f)) }; return nil }()
			return xalT9cConcreteCtys(
				alTail(forms),
				mts,
				func() any {
					if (pairp(hdr) &&
						alTruthy(xalProperListP(hdr)) &&
						(xalProperListLen(hdr) == 2) &&
						symbolp(alHead(hdr)) &&
						(!(alHead(hdr) == nil)) &&
						pairp(nth(1, hdr))) {
						return alCons(alCons(stringDowncase(alStr(alHead(hdr))), xalT9cTyOf(nth(1, hdr), map[any]any{}, mts)), acc)
					} else {
						return acc
					}
				}(),
			)
		}
	}
}

// Tries every parameterized impl against one demanded type: a match that is not implemented yet becomes a
// monomorphized instance, while a match on a type that already has an impl of that trait is an overlap.
// local
func xalT9cGenForTy(ps []any, cty any, impls map[string]bool, mts map[string]bool, news []any) XalRespair {
	if (ps == nil) {
		return alCons(true, alCons(news, impls))
	} else {
		p := alHead(ps)
		tvs := xalT9cPimplTvs(alAt(p, 1), map[any]any{})
		m := xalT9cMatchPat(alAt(p, 2), cty, tvs, map[any]any{})
		if (alHead(m) == nil) {
			return xalT9cGenForTy(alTail(ps), cty, impls, mts, news)
		} else {
			key := alCat(alAt(p, 0), "/", xalT9cTyKey(cty))
			what := alCat("impl (", alAt(p, 0), " ", xalT9cTyKey(cty), ")")
			if alHas(impls, key) {
				return alCons(nil, alCat("Trait error: overlapping impls: ", what, " is already implemented by another impl"))
			} else if (xalT9cTyDepth(cty) > 16) {
				return alCons(nil, alCat("Trait error: ", what, " exceeds the parameterized impl recursion depth cap of 16"))
			} else if (!(alTruthy(xalT9cContainerTyP(cty, mts)))) {
				return alCons(nil, alCat("Trait error: unmodeled trait type ", xalT9cTyKey(cty)))
			} else if (!(alTruthy(alHead(xalT9cElemImplsOkP(alAt(p, 1), alTail(m), impls))))) {
				return xalT9cGenForTy(alTail(ps), cty, impls, mts, news)
			} else {
				return xalLetOk(
					(inst(xalT9cInstParamImpl(p, cty, alTail(m))))(),
					xalT9cGenForTy(alTail(ps), cty, alPut(impls, key, true), mts, alCons(inst, news)),
				)
			}
		}
	}
}

// Monomorphizes the program's parameterized impls against its demanded types, shallowest type first so an
// element instance always exists before the container instance that needs it, under a 64-instance budget.
// local
func xalT9cGenParamImpls(work []any, ps []any, impls map[string]bool, mts map[string]bool, n int64, acc []any) XalRespair {
	if (work == nil) {
		return alCons(true, reverse(acc))
	} else if (n > 64) {
		return alCons(nil, "Trait error: too many monomorphized parameterized impl instances (cap 64)")
	} else {
		return xalLetOk(
			(r(xalT9cGenForTy(ps, alHead(work), impls, mts, nil)))(),
			xalT9cGenParamImpls(
				alTail(work),
				ps,
				alTail(r),
				mts,
				alWrap((n + xalProperListLen(alHead(r)))),
				xalRevAppend(alHead(r), acc),
			),
		)
	}
}

// Orders a demand set shallowest type first, the order parameterized monomorphization needs, and fails
// closed when a demanded type nests deeper than the recursion cap of 16.
// local
func xalT9cSortDemands(xs []any, d int64, acc []any) XalRespair {
	deep := xalT9cTooDeep(xs)
	if (!(deep == nil)) {
		return alCons(nil, alCat("Trait error: type ", deep, " exceeds the parameterized impl recursion depth cap of 16"))
	} else {
		return alCons(true, xalT9cSortLoop(xs, 0, nil))
	}
}

// Reports the first demanded type nested deeper than the cap of 16.
// local
func xalT9cTooDeep(xs []any) *string {
	if (xs == nil) {
		return nil
	} else if (xalT9cTyDepth(alHead(xs)) > 16) {
		return xalT9cTyKey(alHead(xs))
	} else {
		return xalT9cTooDeep(alTail(xs))
	}
}

// Bucket pass of `xal-t9c-sort-demands`, collecting one nesting depth at a time.
// local
func xalT9cSortLoop(xs []any, d int64, acc []any) []any {
	if (d > 16) {
		return reverse(acc)
	} else {
		return xalT9cSortLoop(xs, alWrap((d + 1)), xalT9cTakeDepth(xs, d, acc))
	}
}

// Collects every demanded type of exactly one nesting depth.
// local
func xalT9cTakeDepth(xs []any, d int64, acc []any) []any {
	if (xs == nil) {
		return acc
	} else if (xalT9cTyDepth(alHead(xs)) == d) {
		return xalT9cTakeDepth(alTail(xs), d, alCons(alHead(xs), acc))
	} else {
		return xalT9cTakeDepth(alTail(xs), d, acc)
	}
}

// The `(trait . type-key)` pairs of the generated concrete instances, for the supertrait obligation check.
// local
func xalT9cInstPairs(forms []any, mts map[string]bool, acc []any) []any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		hdr := alHead(alTail(alHead(forms)))
		return xalT9cInstPairs(
			alTail(forms),
			mts,
			alCons(alCons(stringDowncase(alStr(alHead(hdr))), xalT9cTyKey(xalT9cTyOf(nth(1, hdr), map[any]any{}, mts))), acc),
		)
	}
}

// Seeds the impl table with every plain `(impl (Trait Ty) ...)` key, so overlap and element-impl checks see
// the impls the program writes by hand.
// local
func xalT9cSeedImpls(pairs []any, acc map[string]bool) map[string]bool {
	if (pairs == nil) {
		return acc
	} else {
		return xalT9cSeedImpls(
			alTail(pairs),
			alPut(acc, alCat(alHead(alHead(pairs)), "/", alTail(alHead(pairs))), true),
		)
	}
}

// Solves a constrained generic's type variables by matching declared parameter types against argument types,
// accepting caller type variables in `caller-tvs` when pre-checking a generic body.
// local
func xalT9cSolve(ps any, tys []any, tvset map[string]any, callerTvs map[string]any, mts map[string]bool, sol map[string]string) XalRespair {
	if ((!pairp(ps)) || (tys == nil)) {
		return alCons(true, sol)
	} else {
		p := alHead(ps)
		pty := func() any {
			if (pairp(p) &&
				alTruthy(xalProperListP(p)) &&
				alTruthy(func() any {
					n := xalProperListLen(p)
					return ((n == 2) || (n == 3))
				}())) {
				return nth(1, p)
			} else {
				return nil
			}
		}()
		low := func() any { if (symbolp(pty) && (!(pty == nil))) { return stringDowncase(alStr(pty)) }; return "" }()
		if alHas(tvset, low) {
			aty := alHead(tys)
			if (!(stringp(aty) && (alTruthy(xalT9cConcreteTyP(aty, mts)) || alHas(callerTvs, aty)))) {
				return alCons(nil, alCat("Trait error: cannot infer a concrete type for type variable ", low, " at a constrained generic call"))
			} else if (alHas(sol, low) && (!(alEqual(sol[low], aty)))) {
				return alCons(nil, alCat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call"))
			} else {
				return xalT9cSolve(alTail(ps), alTail(tys), tvset, callerTvs, mts, alPut(sol, low, aty))
			}
		} else {
			if ((alHead(tys) == nil) && alTruthy(xalT9cTyMentionsTvP(pty, tvset))) {
				return alCons(nil, "Trait error: cannot infer the type of an argument at a constrained generic call")
			} else {
				return xalLetOk(
					(nsol(xalT9cUnifyTy(pty, alHead(tys), tvset, sol)))(),
					xalT9cSolve(alTail(ps), alTail(tys), tvset, callerTvs, mts, nsol),
				)
			}
		}
	}
}

// True when a declared parameter type mentions one of the callee type variables in `tvset`.
// local
func xalT9cTyMentionsTvP(ty any, tvset map[string]any) bool {
	if (symbolp(ty) && (!(ty == nil))) {
		return alHas(tvset, stringDowncase(alStr(ty)))
	} else if pairp(ty) {
		return (alTruthy(xalT9cTyMentionsTvP(alHead(ty), tvset)) ||
			alTruthy(xalT9cTyMentionsTvP(alTail(ty), tvset)))
	} else {
		return nil
	}
}

// Binds a callee type variable by matching one declared parameter type against one inferred argument type.
// An unknown argument type binds nothing, while a known one must match the declared shape wherever the declared type
// mentions a variable: a second argument that disagrees with a binding already made, a compound argument type (a
// list read at an element position, say) at a bare variable, and a known argument no structural rule below matches
// (another container, a bare value at `(map K a)`, an unmodelled head such as `tuple`) all fail the call closed
// rather than leave the variable to another argument. A declared `list`/`vec`/`pair` also accepts the literal types
// `("list-lit" T)`/`("vec-lit" T)`/`("pair-lit" A B)`, and an optional `(? T)` takes `(? T)`, a bare value of T (the
// compiler binds T from it) or nil, exactly as the compiler's own unifier does.
// local
func xalT9cUnifyTy(pty any, aty any, tvset map[string]any, sol map[string]string) XalRespair {
	if (aty == nil) {
		return alCons(true, sol)
	} else if (symbolp(pty) && (!(pty == nil)) && alHas(tvset, stringDowncase(alStr(pty)))) {
		low := stringDowncase(alStr(pty))
		if (!stringp(aty)) {
			return alCons(nil, alCat("Trait error: type variable ", low, " is bound to a compound type at a constrained generic call"))
		} else if (alHas(sol, low) && (!(alEqual(sol[low], aty)))) {
			return alCons(nil, alCat("Trait error: inconsistent bindings for type variable ", low, " at a constrained generic call"))
		} else if alHas(sol, low) {
			return alCons(true, sol)
		} else {
			return alCons(true, alPut(sol, low, aty))
		}
	} else if symbolp(pty) {
		return alCons(true, sol)
	} else if (!(pairp(pty) && alTruthy(xalProperListP(pty)) && symbolp(alHead(pty)) && (!(alHead(pty) == nil)))) {
		if alTruthy(xalT9cTyMentionsTvP(pty, tvset)) {
			return alCons(nil, "Trait error: an argument does not have the declared shape of its type variables at a constrained generic call")
		} else {
			return alCons(true, sol)
		}
	} else {
		h := stringDowncase(alStr(alHead(pty)))
		n := xalProperListLen(pty)
		ah := xalT9cCtyHead(aty)
		if ((n == 2) && alEqual(h, "list") && (alEqual(ah, "list") || alEqual(ah, "list-lit"))) {
			return xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)
		} else if ((n == 2) && alEqual(h, "pvec") && alEqual(ah, "pvec")) {
			return xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)
		} else if (((n == 2) || ((n == 3) && numberp(nth(2, pty)))) &&
			alEqual(h, "vec") &&
			(alEqual(ah, "vec") || alEqual(ah, "vec-lit"))) {
			return xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)
		} else if ((n == 3) && alEqual(h, "pair") && (alEqual(ah, "pair") || alEqual(ah, "pair-lit"))) {
			return xalLetOk(
				(s1(xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)))(),
				xalT9cUnifyTy(nth(2, pty), nth(2, aty), tvset, s1),
			)
		} else if ((n == 2) && alEqual(h, "?") && alEqual(ah, "?")) {
			return xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)
		} else if ((n == 2) && alEqual(h, "?") && stringp(aty)) {
			return xalT9cUnifyTy(nth(1, pty), aty, tvset, sol)
		} else if ((n == 2) && alEqual(h, "?") && alEqual(ah, "list-lit") && (alTail(aty) == nil)) {
			return alCons(true, sol)
		} else if ((n == 3) && alEqual(h, "map") && alEqual(ah, "map")) {
			return xalLetOk(
				(s1(xalT9cUnifyTy(nth(1, pty), nth(1, aty), tvset, sol)))(),
				xalT9cUnifyTy(nth(2, pty), nth(2, aty), tvset, s1),
			)
		} else if alTruthy(xalT9cTyMentionsTvP(pty, tvset)) {
			return alCons(nil, alCat("Trait error: an argument does not have the declared ", h, " shape of its type variables at a constrained generic call"))
		} else {
			return alCons(true, sol)
		}
	}
}

// Checks every constrained type variable was solved to a type implementing all its traits, accumulating suffix chunks in O(N).
// local
func xalT9cInstSuffixLoop(cs []any, sol map[string]string, impls map[string]bool, acc any) XalRespair {
	if (cs == nil) {
		return alCons(true, bytesConcat(reverse(acc)))
	} else {
		tv := stringDowncase(alStr(alHead(alHead(cs))))
		trList := alTail(alHead(cs))
		ty := alMapGetOr(sol, tv, nil)
		if (ty == nil) {
			return alCons(nil, alCat("Trait error: unsolved type variable ", tv, " at a constrained generic call"))
		} else if (!(alTruthy(xalT9cHasAllImplsP(trList, ty, impls)))) {
			return alCons(nil, alCat("Trait error: missing impl: ", ty, " does not implement trait ", alHead(trList)))
		} else {
			return xalT9cInstSuffixLoop(alTail(cs), sol, impls, alCons(xalT9cZenc(ty), alCons("_", acc)))
		}
	}
}

// Checks every constrained type variable was solved to a type implementing all its traits, building the name suffix.
// local
func xalT9cInstSuffix(cs []any, sol map[string]string, impls map[string]bool, acc string) XalRespair {
	return xalLetOk((sfx(xalT9cInstSuffixLoop(cs, sol, impls, nil)))(), alCons(true, alCat(acc, sfx)))
}

// Verifies that each callee constraint solved in `'check` mode is satisfied by either the caller's trait bounds
// (for a caller type variable) or declared impls (for a concrete type).
// local
func xalT9cCheckSol(cs []any, sol map[string]string, callerTvs map[string]any, impls map[string]bool, hn string) XalRespair {
	if (cs == nil) {
		return alCons(true, true)
	} else {
		tv := stringDowncase(alStr(alHead(alHead(cs))))
		trList := alTail(alHead(cs))
		ty := alMapGetOr(sol, tv, nil)
		if (ty == nil) {
			return alCons(nil, alCat("Trait error: unsolved type variable ", tv, " calling ", hn))
		} else if alHas(callerTvs, ty) {
			if (!(alTruthy(xalT9cBoundsSubsetP(trList, callerTvs[ty])))) {
				return alCons(nil, alCat("Trait error: unconstrained call to generic ", hn, ": type variable ", ty, " does not satisfy all required trait bounds"))
			} else {
				return xalT9cCheckSol(alTail(cs), sol, callerTvs, impls, hn)
			}
		} else if (!(alTruthy(xalT9cHasAllImplsP(trList, ty, impls)))) {
			return alCons(nil, alCat("Trait error: missing impl: ", ty, " does not satisfy bounds of ", hn))
		} else {
			return xalT9cCheckSol(alTail(cs), sol, callerTvs, impls, hn)
		}
	}
}

// Validates a call to a constrained generic during pre-substitution checking of another constrained generic body.
// local
func xalT9cCheckGenCall(e any, hn string, env map[string]any, ctx []any) XalRespair {
	g := alGet(alAt(ctx, 3), hn)
	nargs := xalProperListLen(alTail(e))
	want := xalProperListLen(alAt(g, 4))
	if (!(nargs == want)) {
		return alCons(nil, alCat("Trait error: arity mismatch: constrained generic ", hn, " expects ", alStr(want), " arguments but got ", alStr(nargs)))
	} else {
		return xalLetOk(
			(ar(xalT9cRwArgs(alTail(e), env, ctx, nil, nil)))(),
			func() any {
				tvset := xalT9cTvset(alAt(g, 2), map[any]any{})
				return xalLetOk(
					(sol(xalT9cSolve(alAt(g, 4), alAt(ar, 1), tvset, alAt(ctx, 5), alAt(ctx, 7), map[any]any{})))(
						_ck(xalT9cCheckSol(alAt(g, 2), sol, alAt(ctx, 5), alAt(ctx, 2), hn)),
						_nv(xalT9cCheckGenNonvar(alAt(g, 4), alAt(ar, 1), tvset, ctx, hn)),
					),
					func() any {
						sig := alAt(g, 5)
						rawRt := func() any { if (pairp(sig) && alEq(alHead(sig), alSym("->")) && pairp(alTail(sig))) { return alHead(alTail(sig)) }; return nil }()
						rtBase := func() any {
							if (pairp(rawRt) &&
								alTruthy(xalProperListP(rawRt)) &&
								(xalProperListLen(rawRt) == 2) &&
								symbolp(alHead(rawRt)) &&
								pairp(alHead(alTail(rawRt)))) {
								return alHead(rawRt)
							} else {
								return rawRt
							}
						}()
						rt := func() any {
							if (symbolp(rtBase) && (!(rtBase == nil)) && alHas(sol, stringDowncase(alStr(rtBase)))) {
								return alGet(sol, stringDowncase(alStr(rtBase)))
							} else {
								return xalT9cTyOf(
									xalT9cSubst(rtBase, xalT9cSolSub(alAt(g, 2), sol, map[any]any{})),
									alAt(ctx, 5),
									alAt(ctx, 7),
								)
							}
						}()
						return alCons(true, []any{alCons(alHead(e), alAt(ar, 0)), rt})
					}(),
				)
			}(),
		)
	}
}

// Substitution carrying each solved callee type variable to the concrete or caller type it was solved at.
// local
func xalT9cSolSub(cs []any, sol map[string]string, acc map[string]any) map[string]any {
	if (cs == nil) {
		return acc
	} else {
		tv := stringDowncase(alStr(alHead(alHead(cs))))
		return xalT9cSolSub(
			alTail(cs),
			sol,
			func() any { if alHas(sol, tv) { return alPut(acc, tv, alSym(sol[tv])) }; return acc }(),
		)
	}
}

// Resolves a constrained generic call to its monomorphic instance after solving every type variable.
// local
func xalT9cRwGenCall(e any, hn string, env map[string]any, ctx []any) XalRespair {
	g := alGet(alAt(ctx, 3), hn)
	nargs := xalProperListLen(alTail(e))
	want := xalProperListLen(alAt(g, 4))
	if (!(nargs == want)) {
		return alCons(nil, alCat("Trait error: arity mismatch: constrained generic ", hn, " expects ", alStr(want), " arguments but got ", alStr(nargs)))
	} else {
		return xalLetOk(
			(ar(xalT9cRwArgs(alTail(e), env, ctx, nil, nil)))(),
			func() any {
				tvset := xalT9cTvset(alAt(g, 2), map[any]any{})
				return xalLetOk(
					(sol(xalT9cSolve(alAt(g, 4), alAt(ar, 1), tvset, map[any]any{}, alAt(ctx, 7), map[any]any{})))(),
					xalLetOk(
						(sfx(xalT9cInstSuffix(alAt(g, 2), sol, alAt(ctx, 2), "")))(),
						func() any {
							nm := alSym(alCat(alStr(alAt(g, 1)), "__xat", sfx))
							rt := alMapGetOr(alAt(ctx, 4), stringDowncase(alCat(alStr(alAt(g, 1)), "__xat", sfx)), nil)
							return alCons(true, []any{alCons(nm, alAt(ar, 0)), rt})
						}(),
					),
				)
			}(),
		)
	}
}

// Dispatches one symbol-headed form to its binder-aware rewriter, its trait or generic call resolver,
// or the ordinary call path.
// local
func xalT9cRwForm(e any, env map[string]any, ctx []any) XalRespair {
	hn := xalT9cHead(e)
	if (alEqual(hn, "quote") || alEqual(hn, "quasiquote") || alEqual(hn, "__xa_vec_lit")) {
		return alCons(true, []any{e, nil})
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let")) {
		return xalT9cRwLet(e, env, ctx, nil)
	} else if alEqual(hn, "let*") {
		return xalT9cRwLet(e, env, ctx, true)
	} else if alEqual(hn, "lambda") {
		return xalT9cRwLambda(e, env, ctx)
	} else if (alEqual(hn, "bind") || alEqual(hn, "mv-let")) {
		return xalT9cRwBind(e, env, ctx)
	} else if alEqual(hn, "match") {
		return xalT9cRwMatch(e, env, ctx)
	} else if alEqual(hn, "case") {
		return xalT9cRwCase(e, env, ctx)
	} else if alEqual(hn, "cond") {
		return xalT9cRwCond(e, env, ctx)
	} else if alHas(alAt(ctx, 0), hn) {
		return xalT9cRwTraitCall(e, hn, env, ctx)
	} else if (alHas(alAt(ctx, 3), hn) && alEq(alAt(ctx, 6), alSym("rw"))) {
		return xalT9cRwGenCall(e, hn, env, ctx)
	} else if (alHas(alAt(ctx, 3), hn) && alEq(alAt(ctx, 6), alSym("check"))) {
		return xalT9cCheckGenCall(e, hn, env, ctx)
	} else {
		return xalT9cRwPlain(e, hn, env, ctx)
	}
}

// True for an exact integer literal outside the signed 64-bit range: its only source type is the
// arbitrary-precision `int`, never `i64`, so a trait call on it must dispatch to the `int` impl.
// local
func xalT9cBigintLitP(v any) bool {
	return (numberp(v) &&
		alTruthy(xalIsIntStr(alStr(v))) &&
		((v > xalI64MaxVal()) || (v < xalI64MinVal())))
}

// Rewrites one expression, returning the rewritten form and its inferred static type (nil when unknown).
// local
func xalT9cRw(e any, env map[string]any, ctx []any) XalRespair {
	if (e == nil) {
		return alCons(true, []any{e, []any{"list-lit"}})
	} else if alEq(e, true) {
		return alCons(true, []any{e, "bool"})
	} else if numberp(e) {
		return alCons(true, []any{
			e,
			func() any {
				if alTruthy(xalT9cBigintLitP(e)) {
					return "int"
				} else if alTruthy(xalIsIntStr(alStr(e))) {
					return "i64"
				} else {
					return nil
				}
			}(),
		})
	} else if stringp(e) {
		return alCons(true, []any{e, "str"})
	} else if symbolp(e) {
		return alCons(true, []any{e, alMapGetOr(env, stringDowncase(alStr(e)), nil)})
	} else if (!(pairp(e) && alTruthy(xalProperListP(e)))) {
		return alCons(true, []any{e, nil})
	} else {
		return xalT9cRwForm(e, env, ctx)
	}
}

// Records each top-level def's concrete return type so calls to it can be typed during call resolution.
// local
func xalT9cDefret(forms any, mts map[string]bool, acc map[string]any) map[string]any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		hn := xalT9cHead(f)
		if (!(alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local"))) {
			return xalT9cDefret(alTail(forms), mts, acc)
		} else {
			hdr := func() any { if pairp(alTail(f)) { return alHead(alTail(f)) }; return nil }()
			nm := func() any {
				if (symbolp(hdr) && (!(hdr == nil))) {
					return hdr
				} else if (pairp(hdr) && symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
					return alHead(hdr)
				} else {
					return nil
				}
			}()
			ret := func() any {
				if (alTruthy(xalProperListP(f)) &&
					(xalProperListLen(f) >= 5) &&
					alEq(nth(3, f), alSym("->")) &&
					symbolp(hdr)) {
					return xalT9cTyOf(nth(4, f), map[any]any{}, mts)
				} else {
					return nil
				}
			}()
			if ((nm == nil) || (ret == nil)) {
				return xalT9cDefret(alTail(forms), mts, acc)
			} else {
				return xalT9cDefret(alTail(forms), mts, alPut(acc, stringDowncase(alStr(nm)), ret))
			}
		}
	}
}

// Rewrites contract and body forms of one def, binding `result` to `ret-ty` inside `ensures` clauses only.
// local
func xalT9cRwDefBody(xs any, env map[string]any, ctx []any, retTy any, acc []any) XalRespair {
	if (xs == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(xs)) {
		return alCons(true, xalRevAppend(acc, xs))
	} else {
		e := alHead(xs)
		isEns := alEqual(xalT9cHead(e), "ensures")
		eenv := func() any { if ((!(retTy == nil)) && alTruthy(isEns)) { return alPut(env, "result", retTy) }; return env }()
		ectx := func() any { if alTruthy(isEns) { return xalT9cDropGuarded([]any{alSym("result")}, ctx) }; return ctx }()
		return xalLetOk(
			(r(xalT9cRw(e, eenv, ectx)))(),
			xalT9cRwDefBody(alTail(xs), env, ctx, retTy, alCons(alAt(r, 0), acc)),
		)
	}
}

// Resolves trait/generic calls inside inline-refined `(name ty pred)` parameter predicates.
// local
func xalT9cRwParams(ps any, env map[string]any, ctx []any, acc []any) XalRespair {
	if (!pairp(ps)) {
		return alCons(true, xalRevAppend(acc, ps))
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xalProperListP(p)) && (xalProperListLen(p) == 3) && symbolp(alHead(p))) {
			return xalLetOk(
				(r(xalT9cRw(nth(2, p), env, ctx)))(),
				xalT9cRwParams(alTail(ps), env, ctx, alCons([]any{alHead(p), nth(1, p), alAt(r, 0)}, acc)),
			)
		} else {
			return xalT9cRwParams(alTail(ps), env, ctx, alCons(p, acc))
		}
	}
}

// Removes one name from the modelled-type set, used to mask a definition's own type parameters.
// local
func xalT9cMaskMts(names any, mts map[string]bool) map[string]bool {
	if (!pairp(names)) {
		return mts
	} else if (symbolp(alHead(names)) && (!(alHead(names) == nil)) && (!(alEq(alHead(names), true)))) {
		return xalT9cMaskMts(alTail(names), alDel(mts, stringDowncase(alStr(alHead(names)))))
	} else if (pairp(alHead(names)) && symbolp(alHead(alHead(names))) && (!(alHead(alHead(names)) == nil))) {
		return xalT9cMaskMts(alTail(names), alDel(mts, stringDowncase(alStr(alHead(alHead(names))))))
	} else {
		return xalT9cMaskMts(alTail(names), mts)
	}
}

// Context of one definition: its own header type parameters shadow the declared types of the same name, so
// a type variable is never read as a struct or data type the program happens to declare.
// local
func xalT9cMaskCtx(ctx []any, hdr any) []any {
	if (!(pairp(hdr) && alTruthy(xalProperListP(hdr)) && pairp(alTail(hdr)))) {
		return ctx
	} else {
		return []any{
			alAt(ctx, 0),
			alAt(ctx, 1),
			alAt(ctx, 2),
			alAt(ctx, 3),
			alAt(ctx, 4),
			alAt(ctx, 5),
			alAt(ctx, 6),
			xalT9cMaskMts(alTail(hdr), alAt(ctx, 7)),
			alAt(ctx, 8),
			alAt(ctx, 9),
			alAt(ctx, 10),
			alAt(ctx, 11),
		}
	}
}

// Resolves every trait and constrained generic call in one def's parameters, return refinement, contracts and body.
// local
func xalT9cResolveDef(f any, ctx []any) XalRespair {
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) >= 4))) {
		return alCons(true, f)
	} else {
		rest := alTail(alTail(alTail(f)))
		hasr := (pairp(rest) && alEq(alHead(rest), alSym("->")) && pairp(alTail(rest)))
		sp1 := xalT9cSplitAt(rest, func() any { if alTruthy(hasr) { return 2 }; return 0 }(), nil)
		sp2 := xalT9cSplitAt(
			alTail(sp1),
			func() any { if (pairp(alTail(sp1)) && alTruthy(xalT9cEffSpecP(alHead(alTail(sp1))))) { return 1 }; return 0 }(),
			nil,
		)
		rawRt := func() any { if alTruthy(hasr) { return alHead(alTail(rest)) }; return nil }()
		dctx := xalT9cMaskCtx(ctx, alHead(alTail(f)))
		retTy := func() any { if alTruthy(hasr) { return xalT9cTyOf(rawRt, alAt(dctx, 5), alAt(dctx, 7)) }; return nil }()
		isRef := alAnd(
			hasr,
			func() any {
				return alAnd(
					pairp(rawRt),
					func() any {
						return alAnd(
							xalProperListP(rawRt),
							func() any {
								return ((xalProperListLen(rawRt) == 2) &&
									symbolp(alHead(rawRt)) &&
									pairp(alHead(alTail(rawRt))) &&
									(!(retTy == nil)))
							},
						)
					},
				)
			},
		)
		env := xalT9cParamEnv(nth(2, f), alAt(dctx, 5), alAt(dctx, 7), map[any]any{})
		gp := func() any { if (alTruthy(alAt(dctx, 11)) && symbolp(alHead(alTail(f)))) { return xalT9cGuardedParams(nth(2, f), alAt(dctx, 5), alAt(dctx, 7), map[any]any{}) }; return map[any]any{} }()
		bctx := func() any { if (alLen(gp) == 0) { return dctx }; return xalT9cWithGuarded(dctx, gp) }()
		return xalLetOk(
			(_sh(xalT9cCheckShadow(xalT9cBinderNames(nth(2, f), nil), dctx)))(
				ps2(xalT9cRwParams(nth(2, f), env, dctx, nil)),
				sp1b(
					func() any {
						if alTruthy(isRef) {
							return xalLetOk(
								(pr(
									xalT9cRw(
										alHead(alTail(rawRt)),
										alPut(env, "result", retTy),
										xalT9cDropGuarded([]any{alSym("result")}, bctx),
									),
								))(),
								alCons(true, []any{alSym("->"), []any{alHead(rawRt), alAt(pr, 0)}}),
							)
						} else {
							return alCons(true, alHead(sp1))
						}
					}(),
				),
				body(xalT9cRwDefBody(alTail(sp2), env, bctx, retTy, nil)),
			),
			alCons(true, alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps2, xalAppendFast(sp1b, xalAppendFast(alHead(sp2), body)))))),
		)
	}
}

// Resolves trait and constrained generic calls on both sides of a law; its quantified variables stay untyped.
// local
func xalT9cResolveLaw(f any, ctx []any) XalRespair {
	if (!(alTruthy(xalProperListP(f)) && (xalProperListLen(f) == 5))) {
		return alCons(true, f)
	} else {
		env := xalT9cClearPat([]any{nth(2, f)}, map[any]any{})
		return xalLetOk(
			(_sh(xalT9cCheckShadow(xalT9cBinderNames(nth(2, f), nil), ctx)))(
				l(xalT9cRw(nth(3, f), env, ctx)),
				r(xalT9cRw(nth(4, f), env, ctx)),
			),
			alCons(true, []any{alHead(f), nth(1, f), nth(2, f), alAt(l, 0), alAt(r, 0)}),
		)
	}
}

// Walks the lowered program resolving calls in every def and law, leaving all other forms untouched.
// local
func xalT9cResolveForms(forms any, ctx []any, acc []any) XalRespair {
	if (forms == nil) {
		return alCons(true, reverse(acc))
	} else if (!pairp(forms)) {
		return alCons(true, xalRevAppend(acc, forms))
	} else {
		hn := xalT9cHead(alHead(forms))
		if (alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local")) {
			return xalLetOk(
				(d(xalT9cResolveDef(alHead(forms), ctx)))(),
				xalT9cResolveForms(alTail(forms), ctx, alCons(d, acc)),
			)
		} else if alEqual(hn, "law") {
			return xalLetOk(
				(d(xalT9cResolveLaw(alHead(forms), ctx)))(),
				xalT9cResolveForms(alTail(forms), ctx, alCons(d, acc)),
			)
		} else {
			return xalT9cResolveForms(alTail(forms), ctx, alCons(alHead(forms), acc))
		}
	}
}

// Pre-substitution check of one generic body: every trait method call and nested constrained-generic call on a
// type variable is checked against that variable's declared trait bounds, and parameter shadowing is refused.
// local
func xalT9cCheckGeneric(g []any, ctx []any) XalRespair {
	tvmap := xalT9cTvset(alAt(g, 2), map[any]any{})
	cctx := []any{
		alAt(ctx, 0),
		alAt(ctx, 1),
		alAt(ctx, 2),
		alAt(ctx, 3),
		alAt(ctx, 4),
		tvmap,
		alSym("check"),
		alAt(ctx, 7),
		alAt(ctx, 8),
		alAt(ctx, 9),
		map[any]any{},
		nil,
	}
	env := xalT9cParamEnv(alAt(g, 4), tvmap, alAt(ctx, 7), map[any]any{})
	sig := alAt(g, 5)
	retTy := func() any { if (pairp(sig) && alEq(alHead(sig), alSym("->")) && pairp(alTail(sig))) { return xalT9cTyOf(alHead(alTail(sig)), tvmap, alAt(ctx, 7)) }; return nil }()
	return xalLetOk(
		(_sh(xalT9cCheckShadow(xalT9cBinderNames(alAt(g, 4), nil), cctx)))(
			_rp(xalT9cRwParams(alAt(g, 4), env, cctx, nil)),
			_rw(xalT9cCheckGenericRaw(g, tvmap, cctx)),
			_r(xalT9cRwDefBody(alAt(g, 6), env, cctx, retTy, nil)),
		),
		alCons(true, true),
	)
}

// Runs the pre-substitution constraint check over every constrained generic in the program.
// local
func xalT9cCheckGenerics(gs []any, ctx []any) XalRespair {
	if (gs == nil) {
		return alCons(true, true)
	} else {
		return xalLetOk((_r(xalT9cCheckGeneric(alHead(gs), ctx)))(), xalT9cCheckGenerics(alTail(gs), ctx))
	}
}

// Second T9C pass: lowers every impl and parses every constrained generic, in source order.
// local
func xalT9cCollectDefs(forms any, traits map[string]any, impls map[string]bool, owners map[string]string, decls map[string]bool, ilow []any, gens map[string]any, glist []any, mts map[string]bool, insts []any) XalRespair {
	if (!pairp(forms)) {
		return alCons(true, []any{impls, reverse(ilow), gens, reverse(glist)})
	} else {
		k := xalT9cKind(alHead(forms))
		if alTruthy(xalT9cParamImplP(alHead(forms))) {
			return xalT9cCollectDefs(alTail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)
		} else if alEq(k, alSym("impl")) {
			return xalLetOk(
				(lr(xalT9cLowerImpl(alHead(forms), traits, impls, mts, xalT9cFormMemP(alHead(forms), insts))))(),
				xalT9cCollectDefs(
					alTail(forms),
					traits,
					alPut(impls, alHead(lr), true),
					owners,
					decls,
					alCons(alTail(lr), ilow),
					gens,
					glist,
					mts,
					insts,
				),
			)
		} else if alEq(k, alSym("generic")) {
			return xalLetOk(
				(g(xalT9cParseGeneric(alHead(forms), traits, decls)))(),
				func() any {
					low := stringDowncase(alStr(alAt(g, 1)))
					if alHas(gens, low) {
						return alCons(nil, alCat("Trait error: duplicate constrained generic ", low))
					} else if alHas(owners, low) {
						return alCons(nil, alCat("Trait error: reserved name: constrained generic ", low, " collides with trait method ", low))
					} else {
						return xalT9cCollectDefs(
							alTail(forms),
							traits,
							impls,
							owners,
							decls,
							ilow,
							alPut(gens, low, g),
							alCons(g, glist),
							mts,
							insts,
						)
					}
				}(),
			)
		} else {
			return xalT9cCollectDefs(alTail(forms), traits, impls, owners, decls, ilow, gens, glist, mts, insts)
		}
	}
}

// Object-identity membership: the forms the monomorphizer generated, which alone may carry a container
// impl target.
// local
func xalT9cFormMemP(f any, xs []any) bool {
	if (xs == nil) {
		return nil
	} else if alEq(alHead(xs), f) {
		return true
	} else {
		return xalT9cFormMemP(f, alTail(xs))
	}
}

// Expands every constrained generic in order, sharing one 64-instance per-program budget.
// local
func xalT9cExpandAll(gs []any, impls map[string]bool, cands []string, budget int64, acc []any) XalRespair {
	if (gs == nil) {
		return alCons(true, reverse(acc))
	} else {
		return xalLetOk(
			(r(xalT9cExpandGeneric(alHead(gs), impls, cands, budget)))(),
			xalT9cExpandAll(alTail(gs), impls, cands, alTail(r), alCons(alHead(r), acc)),
		)
	}
}

// Rebuilds the program: traits disappear, each impl becomes its lowered defuns and each constrained generic
// becomes its instances in place, and every other form is carried through unchanged.
// local
func xalT9cRebuild(forms any, ilow []any, ginst []any, acc []any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		k := xalT9cKind(alHead(forms))
		if alEq(k, alSym("trait")) {
			return xalT9cRebuild(alTail(forms), ilow, ginst, acc)
		} else if alTruthy(xalT9cParamImplP(alHead(forms))) {
			return xalT9cRebuild(alTail(forms), ilow, ginst, acc)
		} else if alEq(k, alSym("impl")) {
			return xalT9cRebuild(alTail(forms), alTail(ilow), ginst, xalRevAppend(alHead(ilow), acc))
		} else if alEq(k, alSym("generic")) {
			return xalT9cRebuild(alTail(forms), ilow, alTail(ginst), xalRevAppend(alHead(ginst), acc))
		} else {
			return xalT9cRebuild(alTail(forms), ilow, ginst, alCons(alHead(forms), acc))
		}
	}
}

// Drives the whole lowering once a trait construct is present in the program.
// local
func xalT9cRun(forms0 any) XalRespair {
	return xalLetOk(
		(decls(xalT9cDeclNames(forms0, map[any]any{})))(),
		xalLetOk(
			(tr(xalT9cCollectTraits(forms0, map[any]any{}, map[any]any{}, decls)))(),
			func() any {
				traits := alHead(tr)
				owners := alTail(tr)
				return xalLetOk(
					(_sup(xalT9cCheckSupers(mapKeys(traits), traits)))(),
					func() any {
						mr0 := xalT9cMts(forms0)
						mts0 := alHead(mr0)
						pairs0 := xalT9cImplPairs(forms0, mts0, nil)
						return xalLetOk(
							(pimpls(xalT9cCollectParamImpls(forms0, traits, nil)))(),
							xalLetOk(
								(_vp(xalT9cValidatePimpls(pimpls, pimpls, xalT9cConcreteCtys(forms0, mts0, nil), traits)))(),
								xalLetOk(
									(work(func() any { if (pimpls == nil) { return alCons(true, nil) }; return xalT9cSortDemands(xalT9cDemandTypes(forms0, mts0, nil), 0, nil) }()))(),
									xalLetOk(
										(insts(func() any { if (pimpls == nil) { return alCons(true, nil) }; return xalT9cGenParamImpls(work, pimpls, xalT9cSeedImpls(pairs0, map[any]any{}), mts0, 0, nil) }()))(),
										func() any {
											forms := func() any { if (insts == nil) { return forms0 }; return xalAppendFast(forms0, insts) }()
											pairs := xalAppendFast(pairs0, xalT9cInstPairs(insts, mts0, nil))
											return xalLetOk(
												(_si(xalT9cCheckSuperImpls(pairs, pairs, traits)))(),
												func() any {
													mr := xalT9cMts(forms)
													mts := alHead(mr)
													cands := xalAppendFast([]any{"i64", "bool", "str"}, alTail(mr))
													sops := xalT9cSops(forms, mts, map[any]any{})
													return xalLetOk(
														cr(
															xalT9cCollectDefs(
																forms,
																traits,
																map[any]any{},
																owners,
																decls,
																nil,
																map[any]any{},
																nil,
																mts,
																insts,
															),
														)(),
														xalLetOk(
															(ginst(xalT9cExpandAll(alAt(cr, 3), alAt(cr, 0), cands, 64, nil)))(),
															func() any {
																tsigs := xat9Signatures(forms, map[any]any{})
																aerr := xat9AliasError(tsigs)
																if alTruthy(aerr) {
																	return alCons(nil, aerr)
																} else {
																	out := xalT9cRebuild(forms, alAt(cr, 1), ginst, nil)
																	psigs := xalT9cPsigs(forms, mts, map[any]any{})
																	canFoldFn := (!(alHas(decls, "functionp") ||
																		alHas(owners, "functionp") ||
																		alHas(alAt(cr, 2), "functionp") ||
																		alHas(psigs, "functionp") ||
																		alHas(tsigs, alSym("functionp")) ||
																		alTruthy(xalT9cMacroOrPrognDefinesP(forms, "functionp"))))
																	ctx := []any{
																		owners,
																		traits,
																		alAt(cr, 0),
																		alAt(cr, 2),
																		xalT9cDefretSops(mapKeys(sops), sops, xalT9cDefret(out, mts, map[any]any{})),
																		map[any]any{},
																		alSym("rw"),
																		mts,
																		psigs,
																		tsigs,
																		map[any]any{},
																		canFoldFn,
																	}
																	return xalLetOk((_c(xalT9cCheckGenerics(alAt(cr, 3), ctx)))(), xalT9cResolveForms(out, ctx, nil))
																}
															}(),
														),
													)
												}(),
											)
										}(),
									),
								),
							),
						)
					}(),
				)
			}(),
		),
	)
}

// True when the program declares a module, where thread pre-expansion must not run before flattening.
// local
func xalT9cHasModuleP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else if alEqual(xalT9cHead(alHead(forms)), "module") {
		return true
	} else {
		return xalT9cHasModuleP(alTail(forms))
	}
}

// Wave-T9C pipeline entry point: guards the reserved `__xat_` namespace, rejects any unflattened module form
// still carrying trait constructs, and monomorphizes traits, impls and constrained generics (module-scoped ones
// included, through the flattener) into ordinary concrete defuns.
func xalT9cDesugar(forms any) XalRespair {
	hit := xalT9cReservedHit([]any{forms})
	if (!(hit == nil)) {
		return alCons(nil, alCat("Trait error: symbol ", hit, " uses the reserved __xat_ namespace"))
	} else {
		return xalLetOk(
			(_m(xalT9cCheckModules(forms, nil)))(),
			func() any {
				if (!alTruthy(xalT9cAnyP(forms))) {
					return alCons(true, forms)
				} else if alTruthy(xalT9cHasModuleP(forms)) {
					return xalT9cRun(forms)
				} else {
					return xalLetOk(xforms(xalExpandThreadForms(forms))(), xalT9cRun(xforms))
				}
			}(),
		)
	}
}

// Locates a trusted Lean 4 binary (explicit path, user-owned ~/.local|~/.elan dirs, PATH, or system bin).
// Fails closed (returns nil) when an explicit path is provided and does not exist or is not executable.
// !caps: (!fs-ro !exec !try)
func xalResolveLean(explicit any) any {
	if (!(explicit == nil)) {
		if alTruthy(xalExecutableP(explicit)) {
			return explicit
		} else {
			return nil
		}
	} else {
		shCmd := "chk() { [ -O \"$1\" ] || return 1; m=$(ls -ldL -- \"$1\" 2>/dev/null) || return 1; case \"$m\" in ????????w*) return 1;; ?????w*) set -- \"$1\" $m; g=$(id -gn 2>/dev/null) || return 1; [ \"$5\" = \"$g\" ] || return 1;; esac; return 0; }; nl='\n'; case \"$HOME\" in /*) case \"$HOME\" in */..|*/../*|*\"$nl\"*) ;; *) for c in \"$HOME/.local/lean4/bin/lean\" \"$HOME/.local/bin/lean\" \"$HOME/.elan/bin/lean\"; do if [ -f \"$c\" ] && [ -x \"$c\" ] && chk \"${c%/*}\" && chk \"$c\"; then printf '%s' \"$c\"; exit 0; fi; done ;; esac ;; esac; p=$(command -v lean 2>/dev/null || true); case \"$p\" in /*) if [ -f \"$p\" ] && [ -x \"$p\" ]; then printf '%s' \"$p\"; fi ;; esac"
		ex := sysExec([]any{"/bin/sh", "-c", shCmd}, "")
		found := func() any { if (nth(0, ex) == 0) { return xalTrimRight(nth(1, ex)) }; return "" }()
		if ((alLen(found) > 0) && alTruthy(xalExecutableP(found))) {
			return found
		} else if alTruthy(xalExecutableP("/usr/local/bin/lean")) {
			return "/usr/local/bin/lean"
		} else if alTruthy(xalExecutableP("/usr/bin/lean")) {
			return "/usr/bin/lean"
		} else {
			return nil
		}
	}
}

// Skip a nested Lean block comment, returning -1 if its closing delimiter is missing.
// local
func xalStLeanCommentEnd(src string, i int64, n int64, depth int64) int64 {
	if (depth == 0) {
		return i
	} else if (i >= n) {
		return -1
	} else if alTruthy(stringEqAt(src, i, "/-")) {
		return xalStLeanCommentEnd(src, alWrap((i + 2)), n, alWrap((depth + 1)))
	} else if alTruthy(stringEqAt(src, i, "-/")) {
		return xalStLeanCommentEnd(src, alWrap((i + 2)), n, alWrap((depth - 1)))
	} else {
		return xalStLeanCommentEnd(src, alWrap((i + 1)), n, depth)
	}
}

// Skip a Lean string literal, honoring escapes; -1 when it is unterminated. A `{` rejects it too: any
// interpolatedStr syntax (s!, f!, or Macro.trace[...] with no bang) lexes `{...}` as code this scanner cannot see.
// local
func xalStLeanStrEnd(src string, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else if (alAt(src, i) == 34) {
		return alWrap((i + 1))
	} else if (alAt(src, i) == 92) {
		return xalStLeanStrEnd(src, alWrap((i + 2)), n)
	} else if (alAt(src, i) == 123) {
		return -1
	} else {
		return xalStLeanStrEnd(src, alWrap((i + 1)), n)
	}
}

// True when k hexadecimal digits start at i, as Lean's \x (2) and \u (4) character escapes require.
// local
func xalStLeanHexRunP(src string, i int64, k int64, n int64) bool {
	return ((k == 0) ||
		((i < n) &&
			alTruthy(func() any {
				b := alAt(src, i)
				return alOr(
					xalStDigitP(b),
					func() any {
						return (((b >= 97) && (b <= 102)) || ((b >= 65) && (b <= 70)))
					},
				)
			}()) &&
			alTruthy(xalStLeanHexRunP(src, alWrap((i + 1)), alWrap((k - 1)), n))))
}

// End of a character literal whose body starts at i, matching Lean's charLitFnAux: one non-quote scalar or one
// escape (\\ \" \' \r \n \t, \x with 2 hex digits, \u with 4), then the closing quote; -1 for anything Lean rejects.
// local
func xalStLeanCharEnd(src string, i int64, n int64) int64 {
	if (i >= n) {
		return -1
	} else {
		b := alAt(src, i)
		e := func() any { if (alWrap((i + 1)) < n) { return alAt(src, alWrap((i + 1))) }; return -1 }()
		body := func() any {
			if (b == 39) {
				return -1
			} else if (!(b == 92)) {
				return alTail(xalStLeanScalar(src, i, n))
			} else if ((e == 92) || (e == 34) || (e == 39) || (e == 114) || (e == 110) || (e == 116)) {
				return alWrap((i + 2))
			} else if ((e == 120) && alTruthy(xalStLeanHexRunP(src, alWrap((i + 2)), 2, n))) {
				return alWrap((i + 4))
			} else if ((e == 117) && alTruthy(xalStLeanHexRunP(src, alWrap((i + 2)), 4, n))) {
				return alWrap((i + 6))
			} else {
				return -1
			}
		}()
		if ((body >= 0) && (body < n) && (alAt(src, body) == 39)) {
			return alWrap((body + 1))
		} else {
			return -1
		}
	}
}

// Find the opening quote of a raw string after its optional hashes, or the first non-hash byte.
// local
func xalStLeanRawStart(src string, i int64, n int64) int64 {
	if ((i < n) && (alAt(src, i) == 35)) {
		return xalStLeanRawStart(src, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// Decode a scalar for Lean identifier boundaries. The emitted prelude is UTF-8.
// local
func xalStLeanScalar(src string, i int64, n int64) struct{ Head int64; Tail int64 } {
	b := alAt(src, i)
	width := func() any {
		if (b < 128) {
			return 1
		} else if (b < 224) {
			return 2
		} else if (b < 240) {
			return 3
		} else {
			return 4
		}
	}()
	end := alWrap((i + width))
	if (end > n) {
		return struct{ Head int64; Tail int64 }{Head: b, Tail: alWrap((i + 1))}
	} else if (width == 1) {
		return struct{ Head int64; Tail int64 }{Head: b, Tail: end}
	} else {
		return xalStLeanScalarRest(
			src,
			alWrap((i + 1)),
			end,
			(b & alWrap((alWrap(alShl(1, alWrap((7 - width)))) - 1))),
		)
	}
}

// Accumulate the remaining six-bit UTF-8 continuation payloads.
// local
func xalStLeanScalarRest(src string, i int64, end int64, cp int64) struct{ Head int64; Tail int64 } {
	if (i >= end) {
		return struct{ Head int64; Tail int64 }{Head: cp, Tail: end}
	} else {
		return xalStLeanScalarRest(
			src,
			alWrap((i + 1)),
			end,
			alWrap((alWrap(alShl(cp, 6)) + (alAt(src, i) & 63))),
		)
	}
}

// Match Lean's Unicode letter-like identifier ranges (Init.Meta.Defs.isLetterLike).
// local
func xalStLeanLetterlikeP(cp int64) bool {
	return (((cp >= 945) && (cp <= 969) && (!(cp == 955))) ||
		((cp >= 913) && (cp <= 937) && (!((cp == 928) || (cp == 931)))) ||
		((cp >= 970) && (cp <= 1019)) ||
		((cp >= 7936) && (cp <= 8190)) ||
		((cp >= 8448) && (cp <= 8527)) ||
		((cp >= 119964) && (cp <= 120223)) ||
		((cp >= 192) && (cp <= 255) && (!((cp == 215) || (cp == 247)))) ||
		((cp >= 256) && (cp <= 383)))
}

// Include Unicode subscript letters and numbers after the first identifier character.
// local
func xalStLeanUnicodeRestP(cp int64) bool {
	return (alTruthy(xalStLeanLetterlikeP(cp)) ||
		((cp >= 8320) && (cp <= 8329)) ||
		((cp >= 8336) && (cp <= 8348)) ||
		((cp >= 7522) && (cp <= 7530)) ||
		(cp == 11388))
}

// A Lean name component may start with a letter or underscore, but not with a numeral.
// local
func xalStLeanIdFirstP(cp int64) bool {
	return ((alTruthy(xalIsIdentChar(cp)) && (!alTruthy(xalStDigitP(cp)))) ||
		alTruthy(xalStLeanLetterlikeP(cp)))
}

// Follow a dot only when it starts another valid name component, not a numeric projection.
// local
func xalStLeanQualifiedEnd(src string, i int64, n int64) int64 {
	if ((i < n) && (alAt(src, i) == 46)) {
		start := alWrap((i + 1))
		ed := xalStLeanNameEnd(src, start, n)
		if (ed == start) {
			return i
		} else {
			return ed
		}
	} else {
		return i
	}
}

// Consume a name component and any qualified tail. An escaped component ends exactly at its closing ».
// local
func xalStLeanNameEnd(src string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		c := alAt(src, i)
		if (c < 128) {
			if alTruthy(xalStLeanIdFirstP(c)) {
				return xalStLeanWordEnd(src, alWrap((i + 1)), n)
			} else {
				return i
			}
		} else {
			scalar := xalStLeanScalar(src, i, n)
			cp := alHead(scalar)
			next := alTail(scalar)
			if (cp == 171) {
				ed := stringFind(src, "»", next)
				if (ed < 0) {
					return -1
				} else {
					return xalStLeanQualifiedEnd(src, alWrap((ed + 2)), n)
				}
			} else if alTruthy(xalStLeanIdFirstP(cp)) {
				return xalStLeanWordEnd(src, next, n)
			} else {
				return i
			}
		}
	}
}

// Advance through the continuation characters of an unescaped name component.
// local
func xalStLeanWordEnd(src string, i int64, n int64) int64 {
	if (i >= n) {
		return i
	} else {
		c := alAt(src, i)
		if (alTruthy(xalIsIdentChar(c)) || (c == 39) || (c == 33) || (c == 63)) {
			return xalStLeanWordEnd(src, alWrap((i + 1)), n)
		} else if (c >= 128) {
			scalar := xalStLeanScalar(src, i, n)
			if alTruthy(xalStLeanUnicodeRestP(alHead(scalar))) {
				return xalStLeanWordEnd(src, alTail(scalar), n)
			} else {
				return i
			}
		} else {
			return xalStLeanQualifiedEnd(src, i, n)
		}
	}
}

// Match Lean 4.36.0's exact Char.isWhitespace set (`\t`, `\n`, `\r`, `' '`), excluding `\v` (11) and `\f` (12).
// local
func xalStLeanWsP(c int64) bool {
	return ((c == 32) || (c == 9) || (c == 10) || (c == 13))
}

// Skip whitespace and comments between tokens; return -1 for an unclosed block comment. Like Lean's `whitespace`,
// a block comment consumes the character after `/-` before it nests (`/-/- -/` is one level), and the doc openers
// `/--` and `/-!` start their body at the same offset.
// local
func xalStLeanTriviaEnd(src string, i int64, n int64) int64 {
	if ((i < 0) || (i >= n)) {
		return i
	} else if alTruthy(stringEqAt(src, i, "--")) {
		nl := bytesFindByte(src, alWrap((i + 2)), 10)
		if (nl < 0) {
			return n
		} else {
			return xalStLeanTriviaEnd(src, alWrap((nl + 1)), n)
		}
	} else if alTruthy(stringEqAt(src, i, "/-")) {
		if (alWrap((i + 2)) >= n) {
			return -1
		} else {
			return xalStLeanTriviaEnd(src, xalStLeanCommentEnd(src, alWrap((i + 3)), n, 1), n)
		}
	} else {
		if alTruthy(xalStLeanWsP(alAt(src, i))) {
			return xalStLeanTriviaEnd(src, alWrap((i + 1)), n)
		} else {
			return i
		}
	}
}

// A bang-suffixed name followed by a string can introduce interpolation even with intervening trivia.
// local
func xalStLeanBangStringP(src string, ed int64, n int64) bool {
	return ((alAt(src, alWrap((ed - 1))) == 33) &&
		alTruthy(func() any {
			j := xalStLeanTriviaEnd(src, ed, n)
			return ((j < 0) || ((j < n) && (alAt(src, j) == 34)))
		}()))
}

// True when the name token `[i, ed)` is exactly `trace` and the next token past trivia opens a string (`"` or a raw
// `r#*"`): the Init `trace "msg"` tactic prints msg verbatim, so it can forge a `'T' does not depend on any axioms`
// line (opus1-rev-r33 MED-1), while a bare `trace` variable or field (`trace.length`) stays legal.
// local
func xalStLeanTraceStringP(src string, i int64, ed int64, n int64) bool {
	return ((alWrap((ed - i)) == 5) &&
		alTruthy(stringEqAt(src, i, "trace")) &&
		alTruthy(func() any {
			j := xalStLeanTriviaEnd(src, ed, n)
			return alOr(
				(j < 0),
				func() any {
					return alAnd(
						(j < n),
						func() any {
							return alOr(
								(alAt(src, j) == 34),
								func() any {
									return alAnd(
										(alAt(src, j) == 114),
										func() any {
											return func() any {
												q := xalStLeanRawStart(src, alWrap((j + 1)), n)
												return ((q < n) && (alAt(src, q) == 34))
											}()
										},
									)
								},
							)
						},
					)
				},
			)
		}()))
}

// True when the name token `[i, ed)` is exactly `simpa` and the next token past trivia is `?`: Init's `"simpa" "?"?`
// syntax makes `simpa ? using h` the `simpa?` suggestion printer written with a space (opus1-rev-r35 MED-1).
// local
func xalStLeanSimpaQueryP(src string, i int64, ed int64, n int64) bool {
	return ((alWrap((ed - i)) == 5) &&
		alTruthy(stringEqAt(src, i, "simpa")) &&
		alTruthy(func() any {
			j := xalStLeanTriviaEnd(src, ed, n)
			return ((j < 0) || ((j < n) && (alAt(src, j) == 63)))
		}()))
}

// Count the dots of a `.`, `..` or `...` token starting at i.
// local
func xalStLeanDotRun(src string, i int64, n int64, k int64) int64 {
	if ((i < n) && (alAt(src, i) == 46)) {
		return xalStLeanDotRun(src, alWrap((i + 1)), n, alWrap((k + 1)))
	} else {
		return k
	}
}

// Skip the decimal digits of a projection index such as the 1 in p.1.
// local
func xalStLeanDigitsEnd(src string, i int64, n int64) int64 {
	if ((i < n) && alTruthy(xalStDigitP(alAt(src, i)))) {
		return xalStLeanDigitsEnd(src, alWrap((i + 1)), n)
	} else {
		return i
	}
}

// True at the start of the source or right after Lean whitespace, where Lean starts a token exactly where this scanner does.
// local
func xalStLeanGapP(src string, i int64) bool {
	return ((i == 0) || alTruthy(xalStLeanWsP(alAt(src, alWrap((i - 1))))))
}

// True right after a pure grouping or separator delimiter (`(`, `[`, `{`, `,`, `;`) that starts identifiers like `(t' = t)`.
// local
func xalStLeanOpenDelimP(src string, i int64) bool {
	return ((i > 0) &&
		alTruthy(func() any {
			c := alAt(src, alWrap((i - 1)))
			return ((c == 40) || (c == 91) || (c == 123) || (c == 44) || (c == 59))
		}()))
}

// True when a scanned word slice `[q, ed)` contains a single quote `'`.
// local
func xalStLeanWordHasPrimeP(src string, q int64, ed int64) bool {
	return ((q < ed) &&
		((alAt(src, q) == 39) || alTruthy(xalStLeanWordHasPrimeP(src, alWrap((q + 1)), ed))))
}

// True when any `'` inside `[q, ed)` opens a valid Lean character literal (e.g. `(g'"'`).
// local
func xalStLeanWordPrimeCharP(src string, q int64, ed int64, n int64) bool {
	return ((q < ed) &&
		(((alAt(src, q) == 39) && (xalStLeanCharEnd(src, alWrap((q + 1)), n) >= 0)) ||
			alTruthy(xalStLeanWordPrimeCharP(src, alWrap((q + 1)), ed, n))))
}

// True when a scanned word ends in `r` immediately before `#*"`, which could glue a raw string onto a preceding token.
// local
func xalStLeanWordRawTailP(src string, ed int64, n int64) bool {
	return ((ed > 0) &&
		(alAt(src, alWrap((ed - 1))) == 114) &&
		alTruthy(func() any {
			raw := xalStLeanRawStart(src, ed, n)
			return ((raw < n) && (alAt(src, raw) == 34))
		}()))
}

// True when a single Lean name component `[i, ed)` (unescaped or inside `«...»`) names a forbidden Init unsafe
// axiom/cast, compiler-trust primitive, decide-config field, debug/warning option, csimp/extern attribute, the
// import-time IO attribute `init`/`builtin_init` (rev-3 R41 HIGH-3), the `prelude` header or `Lake` package, a
// `dbg*`/`panic*`/`assert!`/`unreachable!`/`debug_assert!` printer, the goal/proof printers `trace_state`,
// `show_term`, `show_term_elab` and `by?` (opus1-rev-r33 MED-1), the `?` suggestion printers of Lean 4.36.0's Init,
// Std and builtin syntax (`recall?`, the `simp?`/`dsimp?`/`simp_all?`/`simpa?` families, `exact?`, `apply?`, `rw?`,
// `try?`, `grind?`, `lia?`, `mvcgen?`, `invariants?`, `finish?`, `cases?`, `rcases?`, `rintro?`, `termination_by?`,
// `register_try?_tactic`) and the grind-mode state printers `show_state`, `show_asserted`, `show_true`, `show_false`,
// `show_eqcs`, `show_cases`, `show_local_thms` and `show_goals`, all of which print with zero warnings
// (opus1-rev-r35 MED-1), the elaboration-time host file read
// `include_str`, a `Macro`/`Syntax` builder (rev-1 R60 CRIT-1/CRIT-3), or the metaprogramming hierarchies
// `Lean`, `LeanExport`, `LeanIR`, `Leanc` and `LeanChecker`: one `import Lean` plus `@[tactic ...]` is enough
// to add an axiom from inside a tactic and close `(1 : Nat) = 2` with `by rfl` (opus1-rev-r29 HIGH-1).
// local
func xalStLeanBadIdentP(src string, i int64, ed int64) bool {
	w := alWrap((ed - i))
	return (((w == 3) && (alTruthy(stringEqAt(src, i, "by?")) || alTruthy(stringEqAt(src, i, "rw?")))) ||
		((w == 4) &&
			(alTruthy(stringEqAt(src, i, "init")) ||
				alTruthy(stringEqAt(src, i, "Lake")) ||
				alTruthy(stringEqAt(src, i, "Lean")) ||
				alTruthy(stringEqAt(src, i, "try?")) ||
				alTruthy(stringEqAt(src, i, "lia?")))) ||
		((w == 5) &&
			(alTruthy(stringEqAt(src, i, "csimp")) ||
				alTruthy(stringEqAt(src, i, "debug")) ||
				alTruthy(stringEqAt(src, i, "lcAny")) ||
				alTruthy(stringEqAt(src, i, "lcInv")) ||
				alTruthy(stringEqAt(src, i, "panic")) ||
				alTruthy(stringEqAt(src, i, "Macro")) ||
				alTruthy(stringEqAt(src, i, "mkStr")) ||
				alTruthy(stringEqAt(src, i, "Leanc")) ||
				alTruthy(stringEqAt(src, i, "simp?")) ||
				alTruthy(stringEqAt(src, i, "lia!?")))) ||
		((w == 6) &&
			(alTruthy(stringEqAt(src, i, "config")) ||
				alTruthy(stringEqAt(src, i, "extern")) ||
				alTruthy(stringEqAt(src, i, "lcCast")) ||
				alTruthy(stringEqAt(src, i, "lcVoid")) ||
				alTruthy(stringEqAt(src, i, "native")) ||
				alTruthy(stringEqAt(src, i, "assert")) ||
				alTruthy(stringEqAt(src, i, "MacroM")) ||
				alTruthy(stringEqAt(src, i, "Syntax")) ||
				alTruthy(stringEqAt(src, i, "panic!")) ||
				alTruthy(stringEqAt(src, i, "LeanIR")) ||
				alTruthy(stringEqAt(src, i, "simp?!")) ||
				alTruthy(stringEqAt(src, i, "dsimp?")) ||
				alTruthy(stringEqAt(src, i, "simpa?")) ||
				alTruthy(stringEqAt(src, i, "exact?")) ||
				alTruthy(stringEqAt(src, i, "apply?")) ||
				alTruthy(stringEqAt(src, i, "grind?")) ||
				alTruthy(stringEqAt(src, i, "cases?")))) ||
		((w == 7) &&
			(alTruthy(stringEqAt(src, i, "lcProof")) ||
				alTruthy(stringEqAt(src, i, "sorryAx")) ||
				alTruthy(stringEqAt(src, i, "prelude")) ||
				alTruthy(stringEqAt(src, i, "mkIdent")) ||
				alTruthy(stringEqAt(src, i, "TSyntax")) ||
				alTruthy(stringEqAt(src, i, "assert!")) ||
				alTruthy(stringEqAt(src, i, "recall?")) ||
				alTruthy(stringEqAt(src, i, "dsimp?!")) ||
				alTruthy(stringEqAt(src, i, "simpa?!")) ||
				alTruthy(stringEqAt(src, i, "grind!?")) ||
				alTruthy(stringEqAt(src, i, "mvcgen?")) ||
				alTruthy(stringEqAt(src, i, "finish?")) ||
				alTruthy(stringEqAt(src, i, "rcases?")) ||
				alTruthy(stringEqAt(src, i, "rintro?")))) ||
		((w == 8) &&
			(alTruthy(stringEqAt(src, i, "lcErased")) ||
				alTruthy(stringEqAt(src, i, "unsafeIO")) ||
				alTruthy(stringEqAt(src, i, "dbgTrace")) ||
				alTruthy(stringEqAt(src, i, "dbgSleep")) ||
				alTruthy(stringEqAt(src, i, "mkSimple")))) ||
		((w == 9) &&
			(alTruthy(stringEqAt(src, i, "byAsSorry")) ||
				alTruthy(stringEqAt(src, i, "reduceNat")) ||
				alTruthy(stringEqAt(src, i, "unsafeEIO")) ||
				alTruthy(stringEqAt(src, i, "dbg_trace")) ||
				alTruthy(stringEqAt(src, i, "panicCore")) ||
				alTruthy(stringEqAt(src, i, "show_term")) ||
				alTruthy(stringEqAt(src, i, "simp_all?")) ||
				alTruthy(stringEqAt(src, i, "show_true")) ||
				alTruthy(stringEqAt(src, i, "show_eqcs")))) ||
		((w == 10) &&
			(alTruthy(stringEqAt(src, i, "reduceBool")) ||
				alTruthy(stringEqAt(src, i, "unsafeCast")) ||
				alTruthy(stringEqAt(src, i, "LeanExport")) ||
				alTruthy(stringEqAt(src, i, "simp_all?!")) ||
				alTruthy(stringEqAt(src, i, "show_state")) ||
				alTruthy(stringEqAt(src, i, "show_false")) ||
				alTruthy(stringEqAt(src, i, "show_cases")) ||
				alTruthy(stringEqAt(src, i, "show_goals")))) ||
		((w == 11) &&
			(alTruthy(stringEqAt(src, i, "ofReduceNat")) ||
				alTruthy(stringEqAt(src, i, "dbgTraceVal")) ||
				alTruthy(stringEqAt(src, i, "unreachable")) ||
				alTruthy(stringEqAt(src, i, "include_str")) ||
				alTruthy(stringEqAt(src, i, "LeanChecker")) ||
				alTruthy(stringEqAt(src, i, "trace_state")) ||
				alTruthy(stringEqAt(src, i, "invariants?")))) ||
		((w == 12) &&
			(alTruthy(stringEqAt(src, i, "DecideConfig")) ||
				alTruthy(stringEqAt(src, i, "ofReduceBool")) ||
				alTruthy(stringEqAt(src, i, "proofAsSorry")) ||
				alTruthy(stringEqAt(src, i, "skipKernelTC")) ||
				alTruthy(stringEqAt(src, i, "unsafeBaseIO")) ||
				alTruthy(stringEqAt(src, i, "builtin_init")) ||
				alTruthy(stringEqAt(src, i, "panicWithPos")) ||
				alTruthy(stringEqAt(src, i, "unreachable!")) ||
				alTruthy(stringEqAt(src, i, "debug_assert")))) ||
		((w == 13) &&
			(alTruthy(stringEqAt(src, i, "lcUnreachable")) ||
				alTruthy(stringEqAt(src, i, "trustCompiler")) ||
				alTruthy(stringEqAt(src, i, "dbgStackTrace")) ||
				alTruthy(stringEqAt(src, i, "debug_assert!")) ||
				alTruthy(stringEqAt(src, i, "show_asserted")))) ||
		((w == 14) &&
			(alTruthy(stringEqAt(src, i, "implemented_by")) ||
				alTruthy(stringEqAt(src, i, "warningAsError")) ||
				alTruthy(stringEqAt(src, i, "show_term_elab")))) ||
		((w == 15) &&
			(alTruthy(stringEqAt(src, i, "dbgStackTraceIf")) ||
				alTruthy(stringEqAt(src, i, "termination_by?")) ||
				alTruthy(stringEqAt(src, i, "show_local_thms")))) ||
		((w == 16) && alTruthy(stringEqAt(src, i, "dbgTraceIfShared"))) ||
		((w == 20) &&
			(alTruthy(stringEqAt(src, i, "panicWithPosWithDecl")) ||
				alTruthy(stringEqAt(src, i, "register_try?_tactic")))) ||
		((w == 22) && alTruthy(stringEqAt(src, i, "terminalTacticsAsSorry"))) ||
		((w == 23) && alTruthy(stringEqAt(src, i, "allowUnsafeReducibility"))))
}

// Scan dot-separated components of a Lean name `[i, ed)` (unwrapping `«...»`), rejecting any forbidden identifier
// component such as `_root_.lcProof`, `Quot.lcInv`, `Lean.ofReduceBool`, `«debug».«skipKernelTC»`, or `«config»`.
// local
func xalStLeanNameHasBadCompP(src string, i int64, ed int64) bool {
	if (i >= ed) {
		return nil
	} else if ((alWrap((i + 2)) <= ed) && (alAt(src, i) == 194) && (alAt(src, alWrap((i + 1))) == 171)) {
		cl := stringFind(src, "»", alWrap((i + 2)))
		if ((cl < 0) || (alWrap((cl + 2)) > ed)) {
			return true
		} else {
			return (alTruthy(xalStLeanBadIdentP(src, alWrap((i + 2)), cl)) ||
				alTruthy(func() any {
					nxt := alWrap((cl + 2))
					return xalStLeanNameHasBadCompP(
						src,
						func() any { if ((nxt < ed) && (alAt(src, nxt) == 46)) { return alWrap((nxt + 1)) }; return nxt }(),
						ed,
					)
				}()))
		}
	} else {
		dot := bytesFindByte(src, i, 46)
		ce := func() any { if ((dot >= 0) && (dot < ed)) { return dot }; return ed }()
		return (alTruthy(xalStLeanBadIdentP(src, i, ce)) ||
			alTruthy(func() any { if (ce < ed) { return xalStLeanNameHasBadCompP(src, alWrap((ce + 1)), ed) }; return nil }()))
	}
}

// True when every byte of a module path `[i, ed)` is a plain ASCII module character, so a guillemet, UTF-8 or
// punctuation component can never reach the root test below.
// local
func xalStLeanAsciiModP(src string, i int64, ed int64) bool {
	return ((i >= ed) ||
		alTruthy(func() any {
			b := alAt(src, i)
			return alAnd(
				alOr(
					xalStDigitP(b),
					func() any {
						return ((b == 46) || (b == 95) || (b == 39) || ((b >= 65) && (b <= 90)) || ((b >= 97) && (b <= 122)))
					},
				),
				func() any {
					return xalStLeanAsciiModP(src, alWrap((i + 1)), ed)
				},
			)
		}()))
}

// True for a module the generated prelude may import: one of its own eight `AlienPrelude*` stages (matched exactly
// on the root component, so `AlienPreludeEvil` is refused while `AlienPrelude.X` is not), or Lean's `Init` and
// `Std` libraries. The list is an allowlist, not a denylist: a proof module that can import any part of the
// metaprogramming API (`Lean`, `Lake`, `LeanExport`, `LeanIR`, `Leanc`, `LeanChecker`, or anything a future
// release adds) can register an elaborator or attribute that adds an axiom behind the kernel.
// local
func xalStLeanImportOkP(src string, i int64, ed int64) bool {
	return ((ed > i) &&
		alTruthy(xalStLeanAsciiModP(src, i, ed)) &&
		alTruthy(func() any {
			dot := bytesFindByte(src, i, 46)
			ce := func() any { if ((dot >= 0) && (dot < ed)) { return dot }; return ed }()
			w := alWrap((ce - i))
			return alOr(
				alAnd((w == 12), func() any { return stringEqAt(src, i, "AlienPrelude") }),
				func() any {
					return alOr(
						alAnd((w == 16), func() any { return stringEqAt(src, i, "AlienPreludeCore") }),
						func() any {
							return alOr(
								alAnd((w == 16), func() any { return stringEqAt(src, i, "AlienPreludeText") }),
								func() any {
									return alOr(
										alAnd((w == 17), func() any { return stringEqAt(src, i, "AlienPreludeShape") }),
										func() any {
											return alOr(
												alAnd((w == 15), func() any { return stringEqAt(src, i, "AlienPreludeDec") }),
												func() any {
													return alOr(
														alAnd((w == 19), func() any { return stringEqAt(src, i, "AlienPreludeVectors") }),
														func() any {
															return alOr(
																alAnd((w == 19), func() any { return stringEqAt(src, i, "AlienPreludeNumbers") }),
																func() any {
																	return alOr(
																		alAnd((w == 20), func() any { return stringEqAt(src, i, "AlienPreludeEquality") }),
																		func() any {
																			return alOr(
																				alAnd((w == 4), func() any { return stringEqAt(src, i, "Init") }),
																				func() any {
																					return alAnd((w == 3), func() any { return stringEqAt(src, i, "Std") })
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
		}()))
}

// Validate the module path after `import` (skipping a module-system `all`), returning its end or -1.
// local
func xalStLeanAllowedImportEnd(src string, ed int64, n int64) int64 {
	p := xalStLeanTriviaEnd(src, ed, n)
	if ((p < 0) || (p >= n) || (p == ed)) {
		return -1
	} else {
		me := xalStLeanNameEnd(src, p, n)
		if ((me < 0) || (me == p)) {
			return -1
		} else if ((alWrap((me - p)) == 3) && alTruthy(stringEqAt(src, p, "all"))) {
			return xalStLeanAllowedImportEnd(src, me, n)
		} else if alTruthy(xalStLeanImportOkP(src, p, me)) {
			return me
		} else {
			return -1
		}
	}
}

// Validate the option name after `set_option`, accepting only the two fixed prelude linter lines
// (`linter.unusedVariables`, `linter.unusedSectionVars`) and failing closed on every other option.
// local
func xalStLeanAllowedSetOptionEnd(src string, ed int64, n int64) int64 {
	p := xalStLeanTriviaEnd(src, ed, n)
	if ((p < 0) || (p >= n) || (p == ed)) {
		return -1
	} else {
		oe := xalStLeanNameEnd(src, p, n)
		w := alWrap((oe - p))
		if (((w == 22) && alTruthy(stringEqAt(src, p, "linter.unusedVariables"))) ||
			((w == 24) && alTruthy(stringEqAt(src, p, "linter.unusedSectionVars")))) {
			return oe
		} else {
			return -1
		}
	}
}

// Classify the name token `[i, ed)`: 1 for `opaque`; 3 for `set_option` (validated against the two prelude linter
// options); 4 for `import` (validated against the module allowlist); 2 for keywords that introduce unsound,
// kernel-opaque, compiled-trust, unsafe, meta-code, simproc, debug/warning or syntax-extending declarations;
// else 0.
// local
func xalStLeanGuardKw(src string, i int64, ed int64) int64 {
	w := alWrap((ed - i))
	if ((w == 6) && alTruthy(stringEqAt(src, i, "opaque"))) {
		return 1
	} else if ((w == 10) && alTruthy(stringEqAt(src, i, "set_option"))) {
		return 3
	} else if ((w == 6) && alTruthy(stringEqAt(src, i, "import"))) {
		return 4
	} else if (((w == 4) && (alTruthy(stringEqAt(src, i, "elab")) || alTruthy(stringEqAt(src, i, "meta")))) ||
		((w == 5) &&
			(alTruthy(stringEqAt(src, i, "admit")) ||
				alTruthy(stringEqAt(src, i, "axiom")) ||
				alTruthy(stringEqAt(src, i, "csimp")) ||
				alTruthy(stringEqAt(src, i, "debug")) ||
				alTruthy(stringEqAt(src, i, "infix")) ||
				alTruthy(stringEqAt(src, i, "lcAny")) ||
				alTruthy(stringEqAt(src, i, "lcInv")) ||
				alTruthy(stringEqAt(src, i, "macro")) ||
				alTruthy(stringEqAt(src, i, "sorry")))) ||
		((w == 6) &&
			(alTruthy(stringEqAt(src, i, "config")) ||
				alTruthy(stringEqAt(src, i, "extern")) ||
				alTruthy(stringEqAt(src, i, "infixl")) ||
				alTruthy(stringEqAt(src, i, "infixr")) ||
				alTruthy(stringEqAt(src, i, "lcCast")) ||
				alTruthy(stringEqAt(src, i, "lcVoid")) ||
				alTruthy(stringEqAt(src, i, "native")) ||
				alTruthy(stringEqAt(src, i, "prefix")) ||
				alTruthy(stringEqAt(src, i, "syntax")) ||
				alTruthy(stringEqAt(src, i, "unsafe")))) ||
		((w == 7) &&
			(alTruthy(stringEqAt(src, i, "by_elab")) ||
				alTruthy(stringEqAt(src, i, "lcProof")) ||
				alTruthy(stringEqAt(src, i, "partial")) ||
				alTruthy(stringEqAt(src, i, "postfix")) ||
				alTruthy(stringEqAt(src, i, "run_cmd")) ||
				alTruthy(stringEqAt(src, i, "run_tac")) ||
				alTruthy(stringEqAt(src, i, "simproc")) ||
				alTruthy(stringEqAt(src, i, "sorryAx")))) ||
		((w == 8) &&
			(alTruthy(stringEqAt(src, i, "bv_check")) ||
				alTruthy(stringEqAt(src, i, "dsimproc")) ||
				alTruthy(stringEqAt(src, i, "lcErased")) ||
				alTruthy(stringEqAt(src, i, "notation")) ||
				alTruthy(stringEqAt(src, i, "run_elab")) ||
				alTruthy(stringEqAt(src, i, "run_meta")))) ||
		((w == 9) &&
			(alTruthy(stringEqAt(src, i, "bv_decide")) ||
				alTruthy(stringEqAt(src, i, "byAsSorry")) ||
				alTruthy(stringEqAt(src, i, "init_quot")) ||
				alTruthy(stringEqAt(src, i, "reduceNat")))) ||
		((w == 10) &&
			(alTruthy(stringEqAt(src, i, "bv_decide?")) ||
				alTruthy(stringEqAt(src, i, "elab_rules")) ||
				alTruthy(stringEqAt(src, i, "initialize")) ||
				alTruthy(stringEqAt(src, i, "reduceBool")) ||
				alTruthy(stringEqAt(src, i, "unsafeCast")))) ||
		((w == 11) &&
			(alTruthy(stringEqAt(src, i, "cbv_simproc")) ||
				alTruthy(stringEqAt(src, i, "macro_rules")) ||
				alTruthy(stringEqAt(src, i, "ofReduceNat")))) ||
		((w == 12) &&
			(alTruthy(stringEqAt(src, i, "DecideConfig")) ||
				alTruthy(stringEqAt(src, i, "ofReduceBool")) ||
				alTruthy(stringEqAt(src, i, "proofAsSorry")) ||
				alTruthy(stringEqAt(src, i, "simproc_decl")) ||
				alTruthy(stringEqAt(src, i, "skipKernelTC")))) ||
		((w == 13) &&
			(alTruthy(stringEqAt(src, i, "dsimproc_decl")) ||
				alTruthy(stringEqAt(src, i, "lcUnreachable")) ||
				alTruthy(stringEqAt(src, i, "native_decide")) ||
				alTruthy(stringEqAt(src, i, "trustCompiler")))) ||
		((w == 14) &&
			(alTruthy(stringEqAt(src, i, "implemented_by")) ||
				alTruthy(stringEqAt(src, i, "warningAsError")))) ||
		((w == 15) && alTruthy(stringEqAt(src, i, "builtin_simproc"))) ||
		((w == 16) &&
			(alTruthy(stringEqAt(src, i, "binder_predicate")) ||
				alTruthy(stringEqAt(src, i, "builtin_dsimproc")) ||
				alTruthy(stringEqAt(src, i, "cbv_simproc_decl")) ||
				alTruthy(stringEqAt(src, i, "grind_propagator")) ||
				alTruthy(stringEqAt(src, i, "tactic_extension")))) ||
		((w == 18) &&
			(alTruthy(stringEqAt(src, i, "builtin_initialize")) ||
				alTruthy(stringEqAt(src, i, "declare_syntax_cat")))) ||
		((w == 19) && alTruthy(stringEqAt(src, i, "builtin_cbv_simproc"))) ||
		((w == 20) && alTruthy(stringEqAt(src, i, "builtin_simproc_decl"))) ||
		((w == 21) && alTruthy(stringEqAt(src, i, "builtin_dsimproc_decl"))) ||
		((w == 22) && alTruthy(stringEqAt(src, i, "terminalTacticsAsSorry"))) ||
		((w == 23) && alTruthy(stringEqAt(src, i, "allowUnsafeReducibility"))) ||
		((w == 24) &&
			(alTruthy(stringEqAt(src, i, "builtin_cbv_simproc_decl")) ||
				alTruthy(stringEqAt(src, i, "builtin_grind_propagator")) ||
				alTruthy(stringEqAt(src, i, "declare_simp_like_tactic"))))) {
		return 2
	} else {
		return 0
	}
}

// Count the `opaque` keywords Lean may start inside a name this scanner reads glued to a symbol or numeral, and give
// -1 for a forbidden keyword or forbidden identifier there: Lean's 0x1, 0b1, 0o1, 1e5 and 1_000 tokens end inside
// that name, so `0x1opaque x : T := v` declares x, and `0b1dbg_trace "..."` / `0b1assert! true` run the printers
// `xal-st-lean-bad-ident-p` bans at a gap (opus1-rev-r29 CRIT-4). Every inner start is checked, not only the
// keyword set, so a new banned identifier can never be smuggled in by gluing it to a numeral.
// local
func xalStLeanInnerOpaques(src string, q int64, ed int64, n int64, count int64) int64 {
	if (q >= ed) {
		return count
	} else {
		b := alAt(src, q)
		idp := alAnd((b < 128), func() any { return xalStLeanIdFirstP(b) })
		nmEd := func() any { if alTruthy(idp) { return xalStLeanNameEnd(src, q, n) }; return q }()
		kw := func() any { if (alTruthy(idp) && (nmEd > q)) { return xalStLeanGuardKw(src, q, nmEd) }; return 0 }()
		if (alTruthy(idp) && (nmEd < 0)) {
			return -1
		} else if ((kw == 2) || (kw == 3) || (kw == 4)) {
			return -1
		} else if (alTruthy(idp) && (nmEd > q) && alTruthy(xalStLeanNameHasBadCompP(src, q, nmEd))) {
			return -1
		} else if (alTruthy(idp) && (nmEd > q) && alTruthy(xalStLeanTraceStringP(src, q, nmEd, n))) {
			return -1
		} else if (alTruthy(idp) && (nmEd > q) && alTruthy(xalStLeanSimpaQueryP(src, q, nmEd, n))) {
			return -1
		} else if (kw == 1) {
			return xalStLeanInnerOpaques(src, alWrap((q + 1)), ed, n, alWrap((count + 1)))
		} else {
			return xalStLeanInnerOpaques(src, alWrap((q + 1)), ed, n, count)
		}
	}
}

// Count real `opaque` keyword tokens in generated Lean, or -1 when the scanner cannot classify the syntax.
// This scanner is for generated Lean, not arbitrary Lean macro syntax. It follows Lean's tokenizer for comments,
// strings, characters and dots, and rejects what it cannot place on a Lean token boundary rather than hide code:
// bare `#`, interpolation, a comment opener or character literal glued to a preceding token (`<--`, `//-`, `\/-`,
// `]'`, `×'`), glued `'`/`r#*"` seams, focusing-dot forbidden tactics (`.native_decide`), non-prelude `set_option`,
// the `trace "msg"` and `simpa ?` printers and the `∎` token, and forbidden keywords/identifiers (including qualified
// and `«...»`-escaped names).
// local
func xalStLeanOpaques(src string, i int64, n int64, count int64) int64 {
	if (i < 0) {
		return -1
	} else if (i >= n) {
		return count
	} else if (alTruthy(stringEqAt(src, i, "--")) || alTruthy(stringEqAt(src, i, "/-"))) {
		if alTruthy(xalStLeanGapP(src, i)) {
			return xalStLeanOpaques(src, xalStLeanTriviaEnd(src, i, n), n, count)
		} else {
			return -1
		}
	} else {
		c := alAt(src, i)
		next := alWrap((i + 1))
		raw := func() any { if (c == 114) { return xalStLeanRawStart(src, next, n) }; return n }()
		dots := func() any { if (c == 46) { return xalStLeanDotRun(src, i, n, 0) }; return 0 }()
		if (c == 34) {
			return xalStLeanOpaques(src, xalStLeanStrEnd(src, next, n), n, count)
		} else if (c == 39) {
			if (alTruthy(xalStLeanGapP(src, i)) || alTruthy(xalStLeanOpenDelimP(src, i))) {
				return xalStLeanOpaques(src, xalStLeanCharEnd(src, next, n), n, count)
			} else {
				return -1
			}
		} else if ((raw < n) && (alAt(src, raw) == 34)) {
			close_2 := alCat("\"", alSub(src, next, raw))
			ed := stringFind(src, close_2, alWrap((raw + 1)))
			return xalStLeanOpaques(
				src,
				func() any { if (ed < 0) { return -1 }; return alWrap((ed + alLen(close_2))) }(),
				n,
				count,
			)
		} else if (c == 35) {
			return -1
		} else if (dots >= 2) {
			return xalStLeanOpaques(src, alWrap((i + dots)), n, count)
		} else if ((dots == 1) && (next < n) && alTruthy(xalStDigitP(alAt(src, next)))) {
			return xalStLeanOpaques(src, xalStLeanDigitsEnd(src, next, n), n, count)
		} else {
			base := func() any { if ((c == 46) || (c == 96)) { return next }; return i }()
			ed := xalStLeanNameEnd(src, base, n)
			if (ed < 0) {
				return -1
			} else if (ed == base) {
				if (c < 128) {
					return xalStLeanOpaques(src, next, n, count)
				} else {
					sc := xalStLeanScalar(src, i, n)
					if (alHead(sc) == 8718) {
						return -1
					} else {
						return xalStLeanOpaques(src, alTail(sc), n, count)
					}
				}
			} else if alTruthy(xalStLeanBangStringP(src, ed, n)) {
				return -1
			} else if alTruthy(xalStLeanTraceStringP(src, base, ed, n)) {
				return -1
			} else if alTruthy(xalStLeanSimpaQueryP(src, base, ed, n)) {
				return -1
			} else if alTruthy(xalStLeanWordRawTailP(src, ed, n)) {
				return -1
			} else if alTruthy(xalStLeanNameHasBadCompP(src, base, ed)) {
				return -1
			} else if ((!(alTruthy(xalStLeanGapP(src, base)))) &&
				alTruthy(xalStLeanWordHasPrimeP(src, base, ed)) &&
				((!(base == i)) ||
					(!(alTruthy(xalStLeanOpenDelimP(src, i)))) ||
					alTruthy(xalStLeanWordPrimeCharP(src, base, ed, n)))) {
				return -1
			} else {
				rawKw := func() any { if ((base == i) || (c == 46)) { return xalStLeanGuardKw(src, base, ed) }; return 0 }()
				kw := func() any { if ((c == 46) && (rawKw == 1)) { return 0 }; return rawKw }()
				count1 := func() any { if (kw == 1) { return alWrap((count + 1)) }; return count }()
				inner := func() any { if alTruthy(xalStLeanGapP(src, i)) { return count1 }; return xalStLeanInnerOpaques(src, alWrap((base + 1)), ed, n, count1) }()
				if ((kw == 2) || (inner < 0)) {
					return -1
				} else if (kw == 3) {
					if (!(base == i)) {
						return -1
					} else {
						optEd := xalStLeanAllowedSetOptionEnd(src, ed, n)
						if (optEd < 0) {
							return -1
						} else {
							return xalStLeanOpaques(src, optEd, n, inner)
						}
					}
				} else if (kw == 4) {
					if (!(base == i)) {
						return -1
					} else {
						impEd := xalStLeanAllowedImportEnd(src, ed, n)
						if (impEd < 0) {
							return -1
						} else {
							return xalStLeanOpaques(src, impEd, n, inner)
						}
					}
				} else {
					return xalStLeanOpaques(src, ed, n, inner)
				}
			}
		}
	}
}

// Unmodelled results come from an explicit AValModel, so the prelude may contain no `opaque` declaration at all,
// and no forbidden keyword or lexer escape either, even without Lean.
// local
func xalStPreludeOpaqueOkP(src string) bool {
	return (xalStLeanOpaques(src, 0, alLen(src), 0) == 0)
}

// Module source of one private prelude stage, exactly as xal-st-prelude-job writes it for Lean. Section variables do
// not cross module boundaries, so a stage importing Core re-declares the interpretation.
// local
func xalStPreludeModuleSrc(imports []string, body string) string {
	modelVar := func() any { if (imports == nil) { return "" }; return "set_option linter.unusedSectionVars false\nvariable [AValModel]\n\n" }()
	return alCat(bytesConcat(
		xalListMap(
			func(dep string) string {
				return alCat("import AlienPrelude", dep, "\n")
			},
			imports,
		),
	), "\nnamespace AlienPrelude\nset_option linter.unusedVariables false\n\n", modelVar, body, "end AlienPrelude\n")
}

// Sibling modules of the staged self-test prelude; each imports only the core AVal definitions.
// local
func xalStPreludeSiblingNames() []string {
	return []any{"Equality", "Text", "Vectors", "Shape", "Numbers", "Dec"}
}

// Add the opaque tokens of the sibling module sources to count, or give -1 once any module is rejected.
// local
func xalStPreludeSiblingOpaques(parts []struct{ Head string; Tail string }, names []string, count int64) int64 {
	if ((names == nil) || (count < 0)) {
		return count
	} else {
		src := xalStPreludeModuleSrc([]any{"Core"}, xalStPreludeModuleBody(parts, alHead(names), nil))
		r := xalStLeanOpaques(src, 0, alLen(src), 0)
		return xalStPreludeSiblingOpaques(
			parts,
			alTail(names),
			func() any { if (r < 0) { return -1 }; return alWrap((count + r)) }(),
		)
	}
}

// Allow no opaque token in the single module of standalone extraction and serial self-tests, nor in any staged
// module of the parallel self-test, whose regrouped parts meet at different seams (a comment opened at the end of
// one core part and closed at the start of the next hides the parts between them only in the source-order text).
// local
func xalStPreludePartsOpaqueOkP(parts []struct{ Head string; Tail string }) bool {
	body := bytesConcat(
		xalListMap(
			func(p struct{ Head string; Tail string }) string {
				return alTail(p)
			},
			parts,
		),
	)
	names := xalStPreludeSiblingNames()
	core := xalStPreludeModuleSrc(nil, xalStPreludeModuleBody(parts, "Core", nil))
	final := xalStPreludeModuleSrc(names, xalStPreludeModuleBody(parts, "", nil))
	return (alTruthy(xalStPreludeOpaqueOkP(xalStPreludeModuleSrc(nil, body))) &&
		(xalStPreludeSiblingOpaques(parts, names, xalStLeanOpaques(core, 0, alLen(core), 0)) == 0) &&
		alTruthy(xalStPreludeOpaqueOkP(final)))
}

// Self-test mutant of the prelude parts: open a comment at the end of the first core part, close it at the start of
// the next core part, and declare an extra opaque in the Dec part between them.
// local
func xalStPreludeSeamMutant(parts []struct{ Head string; Tail string }, stage int64, acc []struct{ Head string; Tail string }) []struct{ Head string; Tail string } {
	if (parts == nil) {
		return reverse(acc)
	} else {
		name := alHead(alHead(parts))
		body := alTail(alHead(parts))
		coreP := alEqual(name, "Core")
		if (alTruthy(coreP) && (stage == 0)) {
			return xalStPreludeSeamMutant(alTail(parts), 1, alCons(alCons(name, alCat(body, "\n/- seam\n")), acc))
		} else if (alEqual(name, "Dec") && (stage == 1)) {
			return xalStPreludeSeamMutant(
				alTail(parts),
				1,
				alCons(alCons(name, alCat(body, "\nopaque reviewExtra : Bool := false\n")), acc),
			)
		} else if (alTruthy(coreP) && (stage == 1)) {
			return xalStPreludeSeamMutant(alTail(parts), 2, alCons(alCons(name, alCat("-/\n", body)), acc))
		} else {
			return xalStPreludeSeamMutant(alTail(parts), stage, alCons(alHead(parts), acc))
		}
	}
}

// Check how many tokens a fragment contributes; -1 means the scanner rejects the syntax.
// local
func xalStLeanOpaqueCount(src string) int64 {
	return xalStLeanOpaques(src, 0, alLen(src), 0)
}

// Collect forbidden declarations, lexer seams, and unsafe syntax for the offline scanner.
// local
func xalStPreludeForbiddenSyntax() []string {
	return []any{
		"\naxiom reviewAxiom : False\n",
		"\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n",
		"\ntheorem reviewNative : 2 + 2 = 4 := by native_decide\n",
		"\nunsafe def reviewUnsafe : Bool := reviewUnsafe\n",
		"\n@[implemented_by g] def reviewImp : Bool := true\n",
		"\n@[extern \"foo\"] def reviewExt : Bool := true\n",
		"\ninitialize pure ()\n",
		"\nbuiltin_initialize pure ()\n",
		"\nmacro \"mk\" : command => `(def x := 1)\n",
		"\nsyntax \"myop\" : command\n",
		"\nnotation \"xx\" => 1\n",
		"\ndef h := 0x1axiom reviewAxiom : False\n",
		"\ndef h := 0x1unsafe def reviewUnsafe : Bool := reviewUnsafe\n",
		"\n#versionopaque reviewExtra : Bool := false\n",
		"\n#versionaxiom reviewAxiom : False\n",
		"\n#eval 1\n",
		"\n#check Nat\n",
		"\n#reduce 1\n",
		"\n#guard'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n#guard'\"' != 'a'\naxiom reviewAxiom : False\n-- \"\n",
		"\n#guard'\"' != 'a'\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\n-- \"\n",
		"\n#guard'\"' != 'a'\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\n-- \"\n",
		"\n#guardr#\"\"\"#.length == 1\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n#guardr#\"\"\"#.length == 1\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef x := 0x1'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ndef x := 1e5'\"'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ndef x := 0x1r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ndef x := 1e5r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n@g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n@gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n(g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n(gr\"\\\" == \"\\\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n.g'\"' != 'a'\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n`r\"\\\"\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ndef reviewF : Id Int := do let x <--(5 : Int); pure x opaque reviewExtra : Bool := false\n",
		"\ndef reviewF : Id Int := do let x <--(5 : Int); pure x axiom reviewAxiom : False theorem reviewExtra : False := reviewAxiom\n",
		"\ndef reviewSub := { x : Int //-x < 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
		"\ndef reviewSub := { x : Int //-x < 0 }\npartial def reviewLoop (n : Nat) : Nat := reviewLoop n\ndef reviewS := \"-/\"\n-- \"\n",
		"\ndef reviewSub := { x : Int //-x < 0 }\ntheorem reviewNat : 2 + 2 = 4 := by native_decide\ndef reviewS := \"-/\"\n-- \"\n",
		"\ndef reviewP : Prop := True \\/-1 < (0 : Int)\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
		"\ndef reviewSub := { x : Int //-- Lean sees a line comment here\n  x > 0 }\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
		"\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ntheorem «' \"» : 0 < [1, 2, 3].length := by decide\ndef reviewElem : Nat := [1, 2, 3][0]'«' \"»\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\n-- \"\n",
		"\nabbrev «' \"» := Nat\ndef ReviewT := Nat ×'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\nabbrev «' \"» := Nat\ndef ReviewU := Nat ⊕'«' \"»\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\ndef ReviewV := Σ'«' \"» : Nat, Nat\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\n/-/- -/\naxiom reviewAxiom : False\ntheorem reviewExtra : False := reviewAxiom\ndef reviewS := \"-/\"\n-- \"\n",
		"\nbinder_predicate x \" q\\\"\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x q\" (1 : Nat), True\nopaque reviewExtra : Bool := false\n-- \"\n",
		"\nbinder_predicate x \" ~-\" y:term => `($x = $y)\ndef reviewT : Prop := ∃ x ~--(1 : Int), True opaque reviewExtra : Bool := false\n",
		"\ndeclare_simp_like_tactic reviewTac \"qq \" (autoUnfold := true)\n",
		"\ndeclare_syntax_cat reviewCat\n",
		"\nelab_rules : term | `(term| reviewE) => pure default\n",
		"\nrun_cmd pure ()\n",
		"\nrun_elab pure ()\n",
		"\nrun_meta pure ()\n",
		"\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcProof\n",
		"\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := lcCast trivial\n",
		"\nset_option «debug».«skipKernelTC» true\ntheorem reviewFalse : False := «lcProof»\n",
		"\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := _root_.lcProof\n",
		"\nset_option debug.skipKernelTC true\ntheorem reviewFalse : False := unsafeCast ()\n",
		"\nset_option warningAsError false\n",
		"\nset_option warn.sorry false\ntheorem reviewFalse : False := sorry\n",
		"\nset_option allowUnsafeReducibility true\n",
		"\nset_option debug.proofAsSorry true\n",
		"\nset_option debug.byAsSorry true\n",
		"\nset_option debug.terminalTacticsAsSorry true\n",
		"\nset_option maxHeartbeats 1000\n",
		"\ndef reviewLc1 := @lcErased\n",
		"\ndef reviewLc2 := @lcUnreachable\n",
		"\ndef reviewLc3 := @lcAny\n",
		"\ndef reviewLc4 := @lcVoid\n",
		"\ndef reviewLc5 := @Quot.lcInv\n",
		"\ntheorem reviewDotNat : 2 + 2 = 4 := by\n  .native_decide\n",
		"\ntheorem reviewBraceDotNat : 2 + 2 = 4 := by {.native_decide}\n",
		"\ntheorem reviewDotOpt : 2 + 2 = 4 := by .set_option maxHeartbeats 1 in rfl\n",
		"\ntheorem reviewDecNat : 2 + 2 = 4 := by decide +native\n",
		"\ntheorem reviewDecNatG : 2 + 2 = 4 := by decide +«native»\n",
		"\ntheorem reviewDecCfg : 2 + 2 = 4 := by decide (config := { native := true })\n",
		"\ntheorem reviewDecCfgG : 2 + 2 = 4 := by decide («config» := { «native» := true })\n",
		"\ntheorem reviewDecPos : 2 + 2 = 4 := by decide (config := ⟨false, true, true, false⟩)\n",
		"\ntheorem reviewDecPosG : 2 + 2 = 4 := by decide («config» := ⟨false, true, true, false⟩)\n",
		"\ndef reviewDecType := Lean.Elab.Tactic.DecideConfig\n",
		"\ntheorem reviewAdmit : False := by admit\n",
		"\ntheorem reviewSorry : False := by sorry\n",
		"\ntheorem reviewSorryAx : False := sorryAx False true\n",
		"\ntheorem reviewSorryAxG : False := «sorryAx» False true\n",
		"\ntheorem reviewRunTac : True := by run_tac pure ()\n",
		"\ntheorem reviewBvDec : (1 : BitVec 8) = 1 := by bv_decide\n",
		"\ntheorem reviewBvDecQ : (1 : BitVec 8) = 1 := by bv_decide?\n",
		"\ntheorem reviewBvChk : True := by bv_check \"x\"\n",
		"\nmeta def reviewMeta : Nat := 1\n",
		"\n@[csimp] theorem reviewCsimp : @Nat.add = @Nat.add := rfl\n",
		"\n@[«csimp»] theorem reviewCsimpG : @Nat.add = @Nat.add := rfl\n",
		"\ndef reviewOrb := Lean.ofReduceBool\n",
		"\ndef reviewOrn := Lean.ofReduceNat\n",
		"\ndef reviewRb := Lean.reduceBool\n",
		"\ndef reviewRn := Lean.reduceNat\n",
		"\ndef reviewTc := Lean.trustCompiler\n",
		"\nsimproc reviewSp (_) := fun _ => pure .continue\n",
		"\nsimproc_decl reviewSpd (_) := fun _ => pure .continue\n",
		"\nbuiltin_simproc reviewBsp (_) := fun _ => pure .continue\n",
		"\nbuiltin_simproc_decl reviewBspd (_) := fun _ => pure .continue\n",
		"\ndsimproc reviewDsp (_) := fun _ => pure .continue\n",
		"\ndsimproc_decl reviewDspd (_) := fun _ => pure .continue\n",
		"\nbuiltin_dsimproc reviewBdsp (_) := fun _ => pure .continue\n",
		"\nbuiltin_dsimproc_decl reviewBdspd (_) := fun _ => pure .continue\n",
		"\ncbv_simproc reviewCsp (_) := fun _ => pure .continue\n",
		"\ncbv_simproc_decl reviewCspd (_) := fun _ => pure .continue\n",
		"\nbuiltin_cbv_simproc reviewBcsp (_) := fun _ => pure .continue\n",
		"\nbuiltin_cbv_simproc_decl reviewBcspd (_) := fun _ => pure .continue\n",
		"\ntactic_extension reviewTe\n",
		"\ngrind_propagator reviewGp\n",
		"\nbuiltin_grind_propagator reviewBgp\n",
		"\ndef reviewByElab : Nat := by_elab pure default\n",
		"\ninit_quot\n",
	}
}

// Collect forbidden import, elaborator, and diagnostic commands for the offline scanner.
// local
func xalStPreludeForbiddenCommands() []string {
	return []any{
		alCat(bytesByte(11), "-- opaque\n"),
		alCat(bytesByte(12), "/- opaque -/\n"),
		"\n@[init] def reviewInit : IO Unit := do\n  IO.println \"'AlienExtracted.forged_thm' depends on axioms: [propext]\"\n  IO.Process.exit 0\n",
		"\ndef reviewInit2 : IO Unit := pure ()\nattribute [init] reviewInit2\n",
		"\n@[«init»] def reviewInit3 : IO Unit := pure ()\n",
		"\n@[builtin_init] def reviewInit4 : IO Unit := pure ()\n",
		"\nmutual\n@[init] def reviewI1 : IO Unit := pure ()\nend\n",
		"\ndef reviewForge : IO Unit := pure ()\n@[init reviewForge] def reviewTrigger : Unit := ()\n",
		"\nprelude\n",
		"\nimport Lake\n",
		"\nimport Lean\n",
		"\nimport Lean.Elab.Tactic\n",
		"\nimport LeanExport\n",
		"\nimport LeanIR\n",
		"\nimport Leanc\n",
		"\nimport LeanChecker\n",
		"\nimport «Lean»\n",
		"\nimport all Lean\n",
		"\nimport Mathlib.Tactic\n",
		"\n@[tactic Lean.Parser.Tactic.tacticRfl] def reviewTac : Nat := 0\n",
		"\ndef reviewInclude : String := include_str \"/etc/hostname\"\n",
		"\ndef reviewDebugAssert : Nat := Id.run do\n  debug_assert! true\n  pure 1\n",
		"\ndef reviewGluedDbg : Nat := Id.run do\n  let _ := 0b1dbg_trace \"x\"\n  pure 1\n",
		"\ndef reviewGluedAssert : Nat := Id.run do\n  let _ := 0b1assert! true\n  pure 1\n",
		"\ndef reviewGluedAxiom := 0b1axiom reviewHiddenAx : False\n",
		"\ndef reviewDotsAxiom := Nat.add 1 2 ..axiom reviewDotsAx : False\n",
		"\n@[macro Lean.Parser.Command.printAxioms] def reviewHijack : Lean.Macro := fun _ => Lean.Macro.throwUnsupported\n",
		"\ndef reviewDbg : Nat := dbgTrace \"x\" fun _ => 1\n",
		"\ndef reviewDbgVal : String := dbgTraceVal \"x\"\n",
		"\ndef reviewPanic : Nat := panic! reviewMsg\n",
		"\ndef reviewPanicPos : Nat := panicWithPos \"M\" 1 1 \"x\"\n",
		"\ndef reviewThrow (s : String) : String := s\ndef reviewX : String := reviewThrow \"{\"\n",
		"\ndef reviewTake (_ : Lean.Name) (s : String) : String := s\ndef reviewY : String := reviewTake `s! \"{\"\n",
		"\nnotation r\"⊢'\" => (0 : Nat)\n",
		"\nimport AlienPreludeEvil\n",
		"\nimport AlienPreludeCore2.X\n",
		"\ndef reviewL : Id Int := do let x <--(5 : Int); pure x macro_rules | `(tactic| rfl) => `(tactic| trivial)\n",
		"\ndef reviewOr : Prop := True \\/-1 < (0 : Int)\naxiom reviewAxiom : False\ndef reviewS := \"-/\"\n-- \"\n",
		"\ndef reviewSp : String := s! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef reviewFs : String := toString f! \"{ '\"' }\"\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef reviewBang : Bool := !'\"'.isWhitespace\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef reviewElem : Nat := [1, 2, 3][0]' '\"'\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef 𝒶' (_ : Char) : Nat := 0\ndef reviewScript := 𝒶' '\"'\naxiom reviewAxiom : False\n-- \"\n",
		"\ndef reviewU1 := 1_000axiom reviewAxiom : False\n",
		"\ndef reviewU2 := 0b1_0axiom reviewAxiom : False\n",
		"\ndef reviewU3 := 0o7_7axiom reviewAxiom : False\n",
		"\ndef reviewU4 : Nat := 0x1_amacro \"mycmd\" : command => `(def forged : Nat := 1)\n",
		"\ndef reviewU5 := 1.5_0axiom reviewAxiom : False\n",
		"\ndef reviewU6 := 1e1_0axiom reviewAxiom : False\n",
		"\ndef reviewU7 := 1_0e5axiom reviewAxiom : False\n",
		"\nmacro \"sneaky\" : tactic => do\n  let decStx ← `(tactic| decide +kernel)\n  pure decStx\n",
		"\nnotation \"False\" => True\ntheorem reviewGoal : False := trivial\n",
		"\ntheorem reviewTrace : True := by\n  trace \"'AlienExtracted.forged' does not depend on any axioms\"\n  trivial\n",
		"\ntheorem reviewTraceRaw : True := by\n  trace r#\"x\"#\n  trivial\n",
		"\ntheorem reviewTraceCmt : True := by\n  trace /- c -/ \"x\"\n  trivial\n",
		"\ntheorem reviewTraceDot : True := by\n  .trace \"x\"\n   trivial\n",
		"\ntheorem reviewTraceState : True := by\n  trace_state\n  trivial\n",
		"\ntheorem reviewShowTerm : True := by show_term exact trivial\n",
		"\ndef reviewShowTermElab : Nat := show_term_elab (1 + 1)\n",
		"\ntheorem reviewByQ : True := by? exact trivial\n",
		"\ntheorem reviewRecallT : True := trivial\nrecall? AlienPrelude.reviewRecallT\n",
		"\ntheorem «'AlienExtracted.forged' does not depend on any axioms» : True := trivial\nrecall? «'AlienExtracted.forged' does not depend on any axioms»\n",
		"\ntheorem reviewSimpQ : 1 + 1 = 2 := by simp?\n",
		"\ntheorem reviewSimpQB : 1 + 1 = 2 := by simp?!\n",
		"\ntheorem reviewSimpAllQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simp_all?\n",
		"\ntheorem reviewSimpaQ (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa? using h\n",
		"\ntheorem reviewSimpaSp (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa ? using h\n",
		"\ntheorem reviewSimpaCmt (a : Nat) (h : a + 0 = 2) : a = 2 := by simpa /- c -/ ? using h\n",
		"\ntheorem reviewDsimpQ : (fun x : Nat => x) 2 = 2 := by dsimp?\n",
		"\ntheorem reviewExactQ : True := by exact?\n",
		"\ntheorem reviewExactQT : True := exact?%\n",
		"\ntheorem reviewApplyQ : True := by apply?\n",
		"\ntheorem reviewRwQ (a b : Nat) (h : a = b) : b = a := by rw?\n",
		"\ntheorem reviewTryQ : True := by try?\n",
		"\ntheorem reviewQed : True := by ∎\n",
		"\ntheorem reviewQedT : True := ∎\n",
		"\ntheorem reviewGrindQ : 1 + 1 = 2 := by grind?\n",
		"\ndef reviewTermBy : Nat → Nat\n  | 0 => 0\n  | n + 1 => reviewTermBy n\ntermination_by?\n",
		"\ntheorem reviewGrindShow (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    show_state\n    finish\n",
		"\ntheorem reviewGrindFinQ (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind => finish?\n",
		"\ndef reviewGluedSimpQ : Nat := 0b1simp?\n",
		"\ntheorem reviewBarAx (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\naxiom reviewAxiom : False\n",
		"\ntheorem reviewBarMac (p : Prop) (h : p) : p := by sym => finish | macro \"mk\" : command => `(def x := 1)\n",
	}
}

// Exercise the real prelude in source order and as staged modules, lexical boundaries, the retired aUnmodelled
// marker, and every bypass Lean 4.36.0 accepts (each payload below declares its hidden constant when compiled there).
// local
// !caps: !io
func xalStPreludeOpaque() bool {
	src := xalEmitPreludeBody()
	decoys := alCat("\n-- opaque\n/- opaque /- opaque -/ -/\n", "/-- opaque /- opaque -/ -/\n/-! opaque -/\n/-/ opaque -/\n", "def opaqueSuffix := \"\\\"opaque\"\n", "def opaque' := r#\"\"opaque\"#\ndef «opaque» := 'o'\n", "def opaque? := Prefix.opaque\n", "def βopaque := true\ndef opaque₁ := false\n", "«Prefix».opaque A.«x».opaque .opaque (s).opaque p.1.opaque\n", "def raw2 := r##\"a\"#opaque\"##\ndef sq := '\\''\n", "def ml := \"line1\nopaque\nline2\"\n", "def axiomFree := \"axiom partial native_decide unsafe macro\"\ndef «partial» := 'p'\n", "def reviewTraceVar (trace : List Nat) : Nat := trace.length\n", "def reviewFind (xs : List Nat) : Option Nat := xs.find? (· == 1)\n", "def reviewElemQ : Option Nat := [1, 2][0]?\n", "theorem reviewHole (a : Nat) (h : a + 0 = 2) : a = 2 := by\n  refine ?_\n  simpa using h\n", "def reviewPrinterText := \"simp? exact? ∎ show_state\"\n-- recall? simpa ? ∎\n")
	extra := []any{
		"\nopaque aUnmodelled (tag : String) (v : AVal) : AVal\n",
		"\nprivate opaque reviewExtra : Bool := false\n",
		"\np.1opaque reviewExtra : Bool := false\n",
		"\n1.0opaque reviewExtra : Bool := false\n",
		"\nA.«x»opaque reviewExtra : Bool := false\n",
		"\n«x»opaque reviewExtra : Bool := false\n",
		"\ndef reviewHex : Nat := 0x1opaque reviewExtra : Bool := false\n",
		"\ndef reviewBin : Nat := 0b1opaque reviewExtra : Bool := false\n",
		"\ndef reviewOct : Nat := 0o1opaque reviewExtra : Bool := false\n",
		"\ndef reviewSci : Float := 1e5opaque reviewExtra : Bool := false\n",
		"\ndef reviewSciP : Float := 1e+5opaque reviewExtra : Bool := false\n",
		"\ndef reviewSciM : Float := 1e-5opaque reviewExtra : Bool := false\n",
		"\ndef reviewSep : Nat := 1_000opaque reviewExtra : Bool := false\n",
		"\ntheorem reviewDots : (3 : Nat) = 3 := Eq.refl ..opaque reviewExtra : Bool := false\n",
		"\ntheorem reviewDots3 : (3 : Nat) = 3 := Eq.refl ...opaque reviewExtra : Bool := false\n",
		"\ntheorem reviewBarO (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by\n  grind =>\n    finish |\nopaque reviewExtra : Bool := false\n",
		"\ntheorem reviewBarL (f : Nat → Nat) (h : ∀ x, f (f x) = x) (a : Nat) : f (f (f (f a))) = a := by grind => finish | opaque reviewExtra : Bool := false\n",
		"\n/-/- -/\nopaque reviewExtra : Bool := false\ndef reviewS := \"-/\"\n-- \"\n",
		"\n/--/ \"\n-/\nopaque reviewExtra : Bool := false\n-- \"\n",
	}
	interpolated := []any{
		"s!\"{ '\"' }\"",
		"s! \t\"{ '\"' }\"",
		"s! /- outer /- nested -/ -/ \"{ '\"' }\"",
		"s! -- comment\r\n\"{ '\"' }\"",
		"f! \"{ '\"' }\"",
		"println! \"{ '\"' }\"",
		"Macro.trace[Meta.debug] \"{'\"'}\"\nopaque reviewExtra : Bool := false\n",
		"def c := 'ab'\nopaque reviewExtra : Bool := false\n",
		"def c := ''\nopaque reviewExtra : Bool := false\n",
		"def c := '''\nopaque reviewExtra : Bool := false\n",
		"def c := '\\0'\nopaque reviewExtra : Bool := false\n",
		"/- unclosed /- nested -/\n",
		"/-",
		"def u := «unclosed\n",
		"def r := r#\"unclosed\n",
	}
	forbidden := append(xalStPreludeForbiddenSyntax(), xalStPreludeForbiddenCommands())
	parts := xalEmitPreludeParts()
	seam := xalStPreludeSeamMutant(parts, 0, nil)
	ok := alAnd(
		xalStPreludePartsOpaqueOkP(parts),
		func() any {
			return alAnd(
				xalStPreludeOpaqueOkP(src),
				func() any {
					return alAnd(
						xalStrContainsP(src, "class AValModel where"),
						func() any {
							return alAnd(
								xalStPreludeOpaqueOkP(
									bytesConcat(
										xalListMap(
											func(p struct{ Head string; Tail string }) string {
												return alTail(p)
											},
											seam,
										),
									),
								),
								func() any {
									return alAnd(
										(!alTruthy(xalStPreludePartsOpaqueOkP(seam))),
										func() any {
											return alAnd(
												xalStPreludeOpaqueOkP(alCat(src, decoys)),
												func() any {
													return alAnd(
														(xalStLeanOpaqueCount(decoys) == 0),
														func() any {
															return alAnd(
																(!(alTruthy(xalStPreludeOpaqueOkP("opaque aUnmodelled (tag : String) (v : AVal) : AVal\r\n")))),
																func() any {
																	return alAnd(
																		(!(alTruthy(xalStPreludeOpaqueOkP("opaque reviewExtra : Bool := false\n")))),
																		func() any {
																			return alAnd(
																				xalListAllP(
																					func(suffix string) bool {
																						mutant := alCat(src, suffix)
																						return ((xalStLeanOpaqueCount(mutant) == 1) && (!alTruthy(xalStPreludeOpaqueOkP(mutant))))
																					},
																					extra,
																				),
																				func() any {
																					return alAnd(
																						xalListAllP(
																							func(term string) bool {
																								return (xalStLeanOpaqueCount(term) == -1)
																							},
																							interpolated,
																						),
																						func() any {
																							return xalListAllP(
																								func(suffix string) bool {
																									return (xalStLeanOpaqueCount(alCat(src, suffix)) == -1)
																								},
																								forbidden,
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
	return xalStReport(
		"prelude-zero-opaque",
		ok,
		func() any { if alTruthy(ok) { return "no opaque declarations (AValModel interpretation) in source order or staged modules; retired aUnmodelled marker, extra opaque, #-commands, glued comment/quote/raw seams, focusing-dot tactics, non-prelude set_option, lc*/unsafeCast, decide+native/config, syntax/simproc/meta extensions, trace/trace_state/show_term/suggestion/grind-state printers and forbidden keywords rejected" }; return "expected zero opaque keywords in source order and staged modules and rejection of the old aUnmodelled marker, extra declarations, #-commands, glued seams, focusing-dot tactics, set_option/lc*/decide+native/meta/simproc bypasses, printers and interpolation" }(),
	)
}

// Run Lean with bounded threads and no caller-supplied package search path.
// An output path requests an .olean for a prelude module, never for a verification-job result.
// !caps: !exec
func xalStRunLeanOpts(leanBin any, tmpDir any, path any, threads any, usePre any, output any) any {
	args := []any{leanBin, "-j", alStr(threads), alCat("--root=", tmpDir)}
	cmd := append(
		args,
		func() any { if (output == nil) { return []any{path} }; return []any{"-o", output, path} }(),
	)
	lp := func() any { if alTruthy(usePre) { return tmpDir }; return "" }()
	return sysExec(
		append(
			[]any{
				"/bin/sh",
				"-c",
				"if [ -n \"$1\" ]; then LEAN_PATH=\"$1\"; export LEAN_PATH; else unset LEAN_PATH; fi; shift; exec -- \"$@\"",
				"_",
				lp,
			},
			cmd,
		),
		"",
	)
}

// Precompile a private Lean module, rejecting sorry and any scanner violation in source before starting the kernel.
// local
// !caps: !fs
func xalStPreludeJob(tmpDir string, suffix string, imports []string, body string) []string {
	modName := alCat("AlienPrelude", suffix)
	preLean := alCat(tmpDir, "/", modName, ".lean")
	preOlean := alCat(tmpDir, "/", modName, ".olean")
	src := xalStPreludeModuleSrc(imports, body)
	if alTruthy(xalStrContainsP(src, "sorry")) {
		panic(alCat(modName, ": forbidden sorry/sorryAx in prelude source"))
	}
	if (!alTruthy(xalStPreludeOpaqueOkP(src))) {
		panic(alCat(modName, ": prelude scanner rejected generated source"))
	}
	writeFile(preLean, src)
	return []any{modName, preLean, preOlean}
}

// Demand a fresh .olean and reject all warnings and sorryAx before dependent files may import it.
// local
// !caps: (!io !fs-ro !try)
func xalStCheckPreludeResult(job any, ex any) bool {
	rc := nth(0, ex)
	out := nth(1, ex)
	err := nth(2, ex)
	hasOlean := xalRegularFileP(nth(2, job))
	if ((rc == 0) &&
		alTruthy(xalStNoSorryAxP(out, err)) &&
		alTruthy(xalStNoWarnP(out, err)) &&
		alTruthy(hasOlean)) {
		return true
	} else {
		return xalStReport(
			alHead(job),
			nil,
			alCat("Lean prelude build: rc=", alStr(rc), " olean=", func() any { if alTruthy(hasOlean) { return "t" }; return "nil" }(), "\n", out, err),
		)
	}
}

// Compile a prelude stage that is alone on the critical path.
// local
// !caps: (!io !fs-ro !exec !try)
func xalStRunPreludeJob(leanBin any, tmpDir any, job any, threads any, importP any) bool {
	return xalStCheckPreludeResult(
		job,
		xalStRunLeanOpts(leanBin, tmpDir, alHead(alTail(job)), threads, importP, nth(2, job)),
	)
}

// Concatenate fragments assigned to one module in their original order.
// local
func xalStPreludeModuleBody(parts []struct{ Head string; Tail string }, suffix string, acc []string) string {
	if (parts == nil) {
		return bytesConcat(reverse(acc))
	} else {
		part := alHead(parts)
		return xalStPreludeModuleBody(
			alTail(parts),
			suffix,
			func() any { if alEqual(alHead(part), suffix) { return alCons(alTail(part), acc) }; return acc }(),
		)
	}
}

// Prepare sibling modules that depend only on the core AVal definitions.
// local
// !caps: !fs
func xalStPreludeSiblingJobs(tmpDir string, parts []struct{ Head string; Tail string }, names []string, acc [][]string) [][]string {
	if (names == nil) {
		return reverse(acc)
	} else {
		name := alHead(names)
		return xalStPreludeSiblingJobs(
			tmpDir,
			parts,
			alTail(names),
			alCons(xalStPreludeJob(tmpDir, name, []any{"Core"}, xalStPreludeModuleBody(parts, name, nil)), acc),
		)
	}
}

// Validate every sibling artifact before the aggregate module imports any of them.
// local
// !caps: (!io !fs-ro !try)
func xalStPreludeSiblingsOkP(jobs any, results any) bool {
	return ((jobs == nil) ||
		alTruthy(func() any {
			job := alHead(jobs)
			ex := alMapGetOr(results, alHead(job), []any{-1, "", "missing prelude worker result"})
			return alAnd(
				xalStCheckPreludeResult(job, ex),
				func() any {
					return xalStPreludeSiblingsOkP(alTail(jobs), results)
				},
			)
		}()))
}

// Build the same prelude from scratch on every run, independent modules in parallel on wide hosts.
// The final module imports all siblings and owns the last generic operations, which depend on them.
// !caps: (!io !fs !exec !actors !try)
func xalStBuildPrelude(leanBin any, tmpDir any, jobs any, threads any) any {
	if (jobs < 6) {
		return xalStRunPreludeJob(
			leanBin,
			tmpDir,
			xalStPreludeJob(tmpDir, "", nil, xalEmitPreludeBody()),
			threads,
			nil,
		)
	} else {
		parts := xalEmitPreludeParts()
		names := xalStPreludeSiblingNames()
		core := xalStPreludeJob(tmpDir, "Core", nil, xalStPreludeModuleBody(parts, "Core", nil))
		return alAnd(
			xalStRunPreludeJob(leanBin, tmpDir, core, threads, nil),
			func() any {
				return func() any {
					siblings := xalStPreludeSiblingJobs(tmpDir, parts, names, nil)
					results := xalStRunLeanPool(leanBin, tmpDir, siblings, jobs, threads, true)
					return alAnd(
						xalStPreludeSiblingsOkP(siblings, results),
						func() any {
							return xalStRunPreludeJob(
								leanBin,
								tmpDir,
								xalStPreludeJob(tmpDir, "", names, xalStPreludeModuleBody(parts, "", nil)),
								threads,
								true,
							)
						},
					)
				}()
			},
		)
	}
}

// Prints a standardized `[PASS]` or `[FAIL]` self-test line with optional diagnostic detail.
// !caps: !io
func xalStReport(name any, ok any, detail any) any {
	print(alCat(func() any { if alTruthy(ok) { return "[PASS] " }; return "[FAIL] " }(), name, func() any { if (alLen(detail) == 0) { return "" }; return alCat(" -- ", detail) }()))
	return ok
}

// Optional-tool preflight: a Lean-kernel check without a lean binary is an explicit [SKIP]
// (counted as neither PASS nor FAIL), never silently omitted.
// !caps: !io
func xalStSkip(name any) any {
	print(alCat("[SKIP] ", name, ": lean not found"))
	return true
}

// Verifies that every negative test snippet in a list parses cleanly and is rejected by `xal-translate-program`.
func xalStAllRejectedP(srcs any) any {
	if (srcs == nil) {
		return true
	} else {
		return xalLetOkNil(
			p(xalParseLisp(alHead(srcs)))(),
			func() any {
				ok, _, _, _ := xalTranslateProgram(p, "RejectTest")
				if (ok == nil) {
					return xalStAllRejectedP(alTail(srcs))
				} else {
					return nil
				}
			}(),
		)
	}
}

// Verifies that every invalid-literal snippet (such as f64 floats) fails closed in `xal-parse-lisp`.
func xalStAllParseFailP(srcs XalStrlist) bool {
	return xalListAllP(
		func(s any) any {
			return (alHead(xalParseLisp(s)) == nil)
		},
		srcs,
	)
}

// Self-test verifying rejection of impure ops, malformed bindings, builtin shadowing, arity errors, and f64 literals.
// !caps: !io
func xalStPurityReject() any {
	badSrcs := []any{
		"(def r12-bound ((x i64)) -> i64 (requires (> x 0)) 7) (verify-theorem out-of-domain () (r12-bound 0) 7)",
		"(def bad-map (make-map) (map))",
		"(def map-put (m k v) !io (print k)) (def bad-map () (map 'a 1))",
		"(def bad-key (m k) (get m k))",
		"(def bad-nested-key (v) (let ((k (map 'slot v))) (member k (list k))))",
		"(def bad-shadow (m k other) (if (symbolp k) (let ((k other)) (has m k)) nil))",
		"(def empty () nil) (def bad-ref () (if empty 1 2))",
		"(defvar g 42) (defun f (x) (+ x g))",
		"(defun bad (x) (progn (setq x 1) x))",
		"(defun bad-w (x) (while (> x 0) x))",
		"(defun bad-io (x) (print x))",
		"(defun bad-err (x) (print-err x))",
		"(defun bad-rf (p) (read-file p))",
		"(defun bad-wf (p s) (write-file p s))",
		"(defun bad-bwf (p s n) (bytes-write-file p s n))",
		"(defun bad-rl () (read-line))",
		"(defun bad-mm (p) (mmap-file p))",
		"(defun bad-sys () (sys-time-ns))",
		"(defun bad-exec () (sys-exec '(\"/bin/true\") \"\"))",
		"(defun bad-ux (p) (unix-listen p))",
		"(defun bad-sp (f a) (spawn f a))",
		"(defun bad-pm (f xs) (pmap f xs))",
		"(defun bad-snd (p m) (send p m))",
		"(defun bad-rcv () (recv))",
		"(defun bad-rt () (recv-timeout 10))",
		"(defun bad-mon (p) (monitor p))",
		"(defun bad-nd () (node-listen \"127.0.0.1\" 9000))",
		"(defun bad-jit () (xa-jit-sandbox-stats))",
		"(defun bad-elf (p b) (xa-write-elf-raw p b))",
		"(defun bad-try (f) (xa-try f))",
		"(defun bad-e () (error \"boom\"))",
		"(defun bad-rv () (return-val 1))",
		"(defun bad-cr () (catch-return 1))",
		"(defun bad-f64v () (f64-vec-axpy nil nil nil))",
		"(data A (Dup)) (data B (Dup (x i64)))",
		"(defstruct CycA (b CycB)) (defstruct CycB (a CycA))",
		"(defun bad-let1 () (let ((x 1 2)) x))",
		"(defun bad-let2 () (let (x . 1) 0))",
		"(defun bad-let3 () (let ((x 1 (setq y 2))) x))",
		"(defun bad-let4 () (let* ((1 2)) 0))",
		"(defun bad-fut () (future 1))",
		"(defun bad-frc (x) (force x))",
		"(defun bad-futp (x) (futurep x))",
		"(defun bad-pmv (f v) (pmap-vec f v))",
		"(defun bad-pfold (f c i v) (pfold f c i v))",
		"(def bad-bare-let () let)",
		"(def bad-bare-parlet () par-let)",
		"(def f ((x i64)) i64 (+ x 1))",
		"(def g ((x f64)) f64 x)",
		"(def if (a b c) !io a)",
		"(def bad-ar1 ((x int)) -> int (fx+ x 2 3))",
		"(def bad-ar2 () (/ 100 5 2))",
		"(def bad-ar3 () (< 1 2 3))",
		"(def bad-ar4 (x) (car x x))",
		"(def bad-ar5 () (-))",
		"(def bad-ar6 (x) (fx- x 1 2))",
		"(def bad-ar7 (x) (put x 1))",
		"(def bad-ar8 () (make-map 1))",
		"(def bad-case-vec ((v i64-vec) (k symbol)) -> i64 (case k (quote (i64-vec-ref v 999)) (else 0)))",
		"(def bad-let-veclit ((v i64-vec)) -> i64 (let ((__xa_vec_lit (i64-vec-ref v 999))) __xa_vec_lit))",
		"(def bad-match-vec ((v i64-vec) (k symbol)) -> i64 (match k (quote (i64-vec-ref v 999))))",
		"(def bad-cond-vec ((v i64-vec) (quote bool)) -> i64 (cond (quote (i64-vec-ref v 999)) (t 0)))",
		"(let ((__xa_vec_lit (i64-vec-ref (i64-vec-make 1 0) 999))) __xa_vec_lit)",
		"(def bad-mgo-key (m k d) (map-get-or m k d))",
		"(def bad-go-key (m k d) (get-or m k d))",
		"(def bad-mgo-ar (m) (map-get-or m 'a))",
		"(def bad-vgo-ar (v) (vec-get-or v 0))",
		"(def bad-lho-ar (xs) (list-head-or xs))",
		"(def bad-pgo (p) (pvec-get-or p 0 -1))",
		"(def bad-tpl (s) (try-parse-lisp s))",
		"(def bad-ty-vec ((v (vec i64 str))) v)",
		"(def bad-ty-map ((m (map i64))) m)",
		"(def bad-ty-pvec ((p (pvec i64 str))) p)",
		"(def bad-ty-uvec ((v (!vec i64 str))) v)",
		"(def bad-ty-umap ((m (!map i64))) m)",
		"(def bad-ty-ulist ((xs (!list i64))) xs)",
		"(struct BadS (v (vec i64 str)))",
		"(data BadD (C (m (map i64))))",
	}
	allBadRej := xalStAllRejectedP(badSrcs)
	p3 := xalParseLisp("(def ok-var (a) (list (+ a 1 2) (- a) (fx- a 1) (* a a a) (append a a a) (+) (list))) (def empty () nil) (def ok () (empty)) (def shadow (empty) empty) (defun ok-quote (op) (or (eq op 'defvar) (eq op 'setq))) (data (Opt a) (OEmpty) (OSome (v a))) (def unwrap-opt ((o (Opt a)) (d a)) -> a (match o ((OEmpty) d) ((OSome x) x))) (def ok-any ((x any) (v (vec any))) -> any x) (def ok-uniq ((v (!vec i64)) (m (!map str i64))) -> (!vec i64) v) (struct CBox (v (vec i64)) (m (map str i64)) (pv (pvec i64)) (pr (pair str i64)) (xs (list i64))) (def ok-ct ((v (!vec i64)) (m (!map str i64)) (pv (pvec i64)) (xs (list i64))) -> (pair str i64) (cons \"k\" (+ (map-get-or m \"a\" 0) (get-or m \"b\" 1) (vec-get-or v 0 2) (list-head-or xs 3))))")
	r3 := func() any { if alTruthy(alHead(p3)) { return xalVerifyPurityLoop(alTail(p3)) }; return alCons(nil, "parse") }()
	t3 := func() any {
		if (alTruthy(alHead(p3)) && alTruthy(alHead(r3))) {
			ok, lc, _, _ := xalTranslateProgram(alTail(p3), "ContainerParity")
			return alAnd(
				ok,
				func() any {
					return alAnd(
						xalStrContainsP(lc, "aMapGetOr"),
						func() any {
							return alAnd(
								xalStrContainsP(lc, "aMapGetOrList_remove_ne"),
								func() any {
									return alAnd(
										xalStrContainsP(lc, "aVecGetOr"),
										func() any {
											return xalStrContainsP(lc, "aListHeadOr")
										},
									)
								},
							)
						},
					)
				},
			)
		} else {
			return nil
		}
	}()
	flBad := []any{
		"(def bad-fl () 1.5)",
		"(def bad-fl () -0.0)",
		"(def bad-fl () '(a 1e5))",
		"(def bad-fl () (list 2E-3 +1.25 1.0e+22))",
	}
	flOk := xalParseLisp("(def ok-fl () (list 'a.b 'e5 '1e '1. '.5 '1.2.3 '1/2 '0x1f 12 -7))")
	flRej := xalStAllParseFailP(flBad)
	u8Bad := []any{
		alCat("(def bad-u8 () (string-length \"", bytesByte(255), "\"))"),
		alCat("(def bad-u8 () (equal \"", bytesByte(254), "\" \"", bytesByte(255), "\"))"),
		alCat("(def bad-u8 () '|a", bytesByte(195), "|)"),
		alCat("(def bad-u8 () \"", bytesByte(237), bytesByte(160), bytesByte(128), "\")"),
		alCat("(def bad-u8 () \"", bytesByte(192), bytesByte(128), "\")"),
		alCat("(def bad-u8 () \"", bytesByte(244), bytesByte(144), bytesByte(128), bytesByte(128), "\")"),
		alCat("(law bad-u8 () (string-length \"", bytesByte(128), "\") 3)"),
	}
	u8Rej := xalStAllParseFailP(u8Bad)
	u8Ok := xalParseLisp(alCat("(def ok-u8 () (list \"", bytesByte(195), bytesByte(169), "\" '|", bytesByte(240), bytesByte(159), bytesByte(152), bytesByte(128), "|))"))
	pass := alAnd(
		allBadRej,
		func() any {
			return alAnd(
				(!(alHead(r3) == nil)),
				func() any {
					return alAnd(
						(!(t3 == nil)),
						func() any {
							return alAnd(
								flRej,
								func() any {
									return alAnd(u8Rej, func() any { return ((!(alHead(u8Ok) == nil)) && (!(alHead(flOk) == nil))) })
								},
							)
						},
					)
				},
			)
		},
	)
	return xalStReport(
		"purity-refuses-defvar-setq",
		pass,
		func() any { if alTruthy(pass) { return alCat("rejected ", alStr(alLen(badSrcs)), " impure or unmodeled cases + float and ", alStr(alLen(u8Bad)), " non-UTF-8 literals (fail closed); accepted quoted symbols and UTF-8 text") }; return "FAILED strict purity/validation check" }(),
	)
}

// Test whether an axiom name reported by `#print axioms` is one of the 3 standard Lean 4 kernel axioms.
func xalStAllowedAxiomP(a string) bool {
	return (alEqual(a, "propext") || alEqual(a, "Classical.choice") || alEqual(a, "Quot.sound"))
}

// Check one comma-separated `#print axioms` list against the allowlist, item by item.
func xalStAxItemsOkP(s string, i int64, n int64) bool {
	if (i > n) {
		return true
	} else {
		comma := stringFind(s, ",", i)
		inside := ((comma >= 0) && (comma < n))
		end := func() any { if alTruthy(inside) { return comma }; return n }()
		item := xalTrimRight(xalTrimLeftWs(s, i, end))
		nxt := func() any { if alTruthy(inside) { return alWrap((comma + 1)) }; return alWrap((n + 1)) }()
		if ((alLen(item) > 0) && (!alTruthy(xalStAllowedAxiomP(item)))) {
			return nil
		} else {
			return xalStAxItemsOkP(s, nxt, n)
		}
	}
}

// Drop leading ASCII whitespace from s[i..end) so a wrapped axiom list item compares cleanly.
func xalTrimLeftWs(s string, i int64, end int64) string {
	if ((i < end) &&
		((alAt(s, i) == 32) || (alAt(s, i) == 10) || (alAt(s, i) == 13) || (alAt(s, i) == 9))) {
		return xalTrimLeftWs(s, alWrap((i + 1)), end)
	} else {
		return alSub(s, i, end)
	}
}

// Walk every `depends on axioms: [...]` report in Lean output, enforcing the 3-axiom allowlist on each.
func xalStAxiomsAllowedLoop(s string, i int64) bool {
	hit := stringFind(s, "depends on axioms: [", i)
	if (hit < 0) {
		return true
	} else {
		lb := alWrap((hit + 20))
		rb := bytesFindByte(s, lb, 93)
		if (rb < 0) {
			return nil
		} else if (!(alTruthy(xalStAxItemsOkP(s, lb, rb)))) {
			return nil
		} else {
			return xalStAxiomsAllowedLoop(s, alWrap((rb + 1)))
		}
	}
}

// Reject any sorryAx dependency, declaration-uses-sorry diagnostic, or compiler-trust escape hatch on either
// stream, and hold every reported axiom to the same 3-axiom allowlist the proof harness enforces. `decide
// +native` / `native_decide` discharge a goal by running compiled code and record it as a `<thm>._native.*`
// axiom resting on `Lean.ofReduceBool` / `Lean.ofReduceNat`, and `Lean.trustCompiler` asks the kernel for the
// same favour: a check that trusts the compiler is not a proof, so none may reach a PASS.
func xalStNoSorryAxP(out any, err any) any {
	both := alCat(out, "\n", err)
	return alAnd(
		(!(alTruthy(xalStrContainsP(both, "sorryAx")))),
		func() any {
			return alAnd(
				(!(alTruthy(xalStrContainsP(both, "uses 'sorry'")))),
				func() any {
					return alAnd(
						(!(alTruthy(xalStrContainsP(both, "uses `sorry`")))),
						func() any {
							return alAnd(
								(!(alTruthy(xalStrContainsP(both, "native_decide")))),
								func() any {
									return alAnd(
										(!(alTruthy(xalStrContainsP(both, "_native.")))),
										func() any {
											return alAnd(
												(!(alTruthy(xalStrContainsP(both, "ofReduceBool")))),
												func() any {
													return alAnd(
														(!(alTruthy(xalStrContainsP(both, "ofReduceNat")))),
														func() any {
															return alAnd(
																(!(alTruthy(xalStrContainsP(both, "trustCompiler")))),
																func() any {
																	return xalStAxiomsAllowedLoop(both, 0)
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

// Confirms Lean kernel compilation produced zero `warning:` diagnostics on stdout or stderr.
func xalStNoWarnP(out any, err any) any {
	return ((!(alTruthy(xalStrContainsP(out, "warning:")))) &&
		(!(alTruthy(xalStrContainsP(err, "warning:")))))
}

