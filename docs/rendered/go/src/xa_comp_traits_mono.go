// [Alien pure view (go) | 229 fns, 0 structs | 0 effectful]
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

// Returns the recorded gradual type of a local binding, or nil when it is unknown.
func xaTrEnvTy(nm any, env any) any {
	hit := xaAvlGet(nm, env)
	if (hit == nil) {
		return nil
	} else {
		return alTail(hit)
	}
}

// Tests whether a name is bound by an enclosing parameter, `let` or `lambda` binder, which shadows
// both trait methods and constrained generics in head position.
func xaTrEnvHasP(nm any, env any) any {
	return (!(xaAvlGet(nm, env) == nil))
}

// Rejects a local binder taking a reserved `__xat_` name: locals shadow globals in head position, so such a
// binder would capture the impl helper or specialization calls Pass B writes inside its scope.
func xaTrChkLocal(nm any) any {
	if alTruthy(xaTrReservedNameP(nm)) {
		panic(alCat("Trait error: forbidden internal compiler name ", alCat(nm, ": the __xat_ prefix is reserved for trait lowering")))
	} else {
		return nm
	}
}

// Binds every parameter of a definition or lambda to its declared type for call-site inference.
func xaTrParamsEnv(ps any, env any) any {
	if (pairp(ps) == nil) {
		return env
	} else {
		p := alHead(ps)
		nm := func() any {
			if symbolp(p) {
				return xaTrChkLocal(stringDowncase(alStr(p)))
			} else if (pairp(p) && symbolp(alHead(p))) {
				return xaTrChkLocal(stringDowncase(alStr(alHead(p))))
			} else {
				return nil
			}
		}()
		ty := func() any { if (pairp(p) && pairp(alTail(p))) { return nth(1, p) }; return nil }()
		return xaTrParamsEnv(
			alTail(ps),
			func() any { if (nm == nil) { return env }; return xaAvlPut(nm, ty, env) }(),
		)
	}
}

// Binds every symbol of a `match` pattern as an unknown local so pattern binders shadow trait methods.
func xaTrPatEnv(stk any, env any) any {
	if (stk == nil) {
		return env
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrPatEnv(rem, env)
		} else if symbolp(x) {
			return xaTrPatEnv(rem, xaAvlPut(xaTrChkLocal(stringDowncase(alStr(x))), nil, env))
		} else if pairp(x) {
			return xaTrPatEnv(alCons(alHead(x), alCons(alTail(x), rem)), env)
		} else {
			return xaTrPatEnv(rem, env)
		}
	}
}

// Type arguments a scrutinee type supplies to its own declared type parameters: `(Box i64)` at owner `box`
// yields `(i64)`, a bare `Box` or an unrelated type yields nil, leaving every parameter unbound.
func xaTrTyArgs(ty any, owner any) any {
	if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), owner)) {
		return alTail(ty)
	} else {
		return nil
	}
}

// Binds a user type's declared parameters to the scrutinee's type arguments, stopping at the shorter list.
func xaTrBindTyArgs(tps any, tys any, acc any) any {
	if ((pairp(tps) == nil) || (pairp(tys) == nil)) {
		return acc
	} else {
		return xaTrBindTyArgs(alTail(tps), alTail(tys), xaAvlPut(alHead(tps), alHead(tys), acc))
	}
}

// Tests whether a call head reads a vector slot, the shape the ADT `match` expansion emits for a field.
func xaTrVecrefHeadP(hn any) any {
	return xaStrIn(hn, "vec-ref", "__xa_b_vec-ref")
}

// Lowercase name of the variable a constant-index vector read targets, or nil for any other expression.
func xaTrVecrefVar(e any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alTruthy(xaProperListP(e)) &&
		alTruthy(xaTrVecrefHeadP(stringDowncase(alStr(alHead(e))))) &&
		pairp(alTail(e)) &&
		symbolp(nth(1, e)) &&
		(!(nth(1, e) == nil)) &&
		pairp(alTail(alTail(e))) &&
		numberp(nth(2, e)) &&
		(f64p(nth(2, e)) == nil)) {
		return stringDowncase(alStr(nth(1, e)))
	} else {
		return nil
	}
}

// Scrutinee variable of the tag-extraction expression the ADT `match` expansion puts in `case` key position
// (`(if (and (vecp v) ...) (vec-ref v 0) -1)`), or nil for an ordinary `case`.
func xaTrCaseTagVar(e any) any {
	if (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "if") &&
		pairp(alTail(e)) &&
		pairp(alTail(alTail(e)))) {
		v := xaTrVecrefVar(nth(2, e))
		if (alTruthy(v) && alEqual(nth(2, nth(2, e)), 0)) {
			return v
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Extends a `case` arm's environment with the single ADT tag it selects, under a key no source name can take.
func xaTrCaseArmEnv(sv any, keys any, env any) any {
	if (alTruthy(sv) &&
		pairp(keys) &&
		alTruthy(xaProperListP(keys)) &&
		numberp(alHead(keys)) &&
		(f64p(alHead(keys)) == nil) &&
		(alTail(keys) == nil)) {
		return xaAvlPut(alCat(" ?tag:", sv), alHead(keys), env)
	} else {
		return env
	}
}

// Lowercase name of a metadata entry's variant, which arrives as a string or a symbol.
func xaTrNameLow(x any) any {
	if (x == nil) {
		return nil
	} else if stringp(x) {
		return stringDowncase(x)
	} else if symbolp(x) {
		return stringDowncase(alStr(x))
	} else {
		return nil
	}
}

// Declared field types of one variant of an expanded `__xa_data_meta`, by variant name.
func xaTrRawvarTys(vname any, rvs any) any {
	if (pairp(rvs) == nil) {
		return nil
	} else if (pairp(alHead(rvs)) && alEqual(xaTrNameLow(alHead(alHead(rvs))), vname)) {
		return alTail(alHead(rvs))
	} else {
		return xaTrRawvarTys(vname, alTail(rvs))
	}
}

// Normalizes a metadata type-parameter list into lowercase names.
func xaTrMetaTps(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaTrMetaTps(alTail(xs), alCons(xaTrNameLow(alHead(xs)), acc))
	}
}

// Records `(owner tparams field-types)` under each variant's runtime tag.
func xaTrAddVtags(vm any, rvs any, owner any, tps any, ctx any) any {
	if (pairp(vm) == nil) {
		return ctx
	} else {
		ve := alHead(vm)
		vname := func() any { if pairp(ve) { return xaTrNameLow(nth(0, ve)) }; return nil }()
		tag := func() any { if (pairp(ve) && pairp(alTail(ve)) && numberp(nth(1, ve)) && (f64p(nth(1, ve)) == nil)) { return nth(1, ve) }; return nil }()
		return xaTrAddVtags(
			alTail(vm),
			rvs,
			owner,
			tps,
			func() any { if ((vname == nil) || (tag == nil)) { return ctx }; return xaAvlPut(alCat("vtag:", alStr(tag)), []any{owner, tps, xaTrRawvarTys(vname, rvs)}, ctx) }(),
		)
	}
}

// Indexes one expanded `__xa_data_meta` by variant tag, the only handle Pass B has on a lowered ADT pattern,
// and by owning type so a field read the arm's tag does not cover can still resolve when every variant
// declares the same type there (always so for the single-variant ADTs a nested pattern leaves untagged).
func xaTrCollectDmeta(f any, ctx any) any {
	owner := xaTrNameLow(nth(1, f))
	tps := xaTrMetaTps(
		func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }(),
		nil,
	)
	rvs := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	if (owner == nil) {
		return ctx
	} else {
		return xaTrAddVtags(
			nth(3, f),
			rvs,
			owner,
			tps,
			xaAvlPut(alCat("dv:", owner), []any{tps, xaTrRawvarList(rvs, nil)}, ctx),
		)
	}
}

// Field-type lists of every variant of an expanded `__xa_data_meta`, in declaration order.
func xaTrRawvarList(rvs any, acc any) any {
	if (pairp(rvs) == nil) {
		return reverse(acc)
	} else {
		return xaTrRawvarList(
			alTail(rvs),
			alCons(func() any { if pairp(alHead(rvs)) { return alTail(alHead(rvs)) }; return nil }(), acc),
		)
	}
}

// Collects every expanded ADT's variant tags before Pass B rewrites the program.
func xaTrCollectDmetas(forms any, ctx any) any {
	if (forms == nil) {
		return ctx
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			stringp(nth(1, f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "__xa_data_meta") &&
			pairp(alTail(alTail(alTail(f))))) {
			return xaTrCollectDmetas(alTail(forms), xaTrCollectDmeta(f, ctx))
		} else {
			return xaTrCollectDmetas(alTail(forms), ctx)
		}
	}
}

// Lowercase head name of a type expression: `box` for both `Box` and `(Box i64)`.
func xaTrTyHead(ty any) any {
	if (ty == nil) {
		return nil
	} else if symbolp(ty) {
		return stringDowncase(alStr(ty))
	} else if (pairp(ty) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
		return stringDowncase(alStr(alHead(ty)))
	} else {
		return nil
	}
}

// Field type every variant declares at index `i`, or nil when one lacks that field or they disagree.
func xaTrCommonFieldTy(vs any, i any, cur any, first any) any {
	if (pairp(vs) == nil) {
		if alTruthy(first) {
			return nil
		} else {
			return cur
		}
	} else {
		fty := xaNthSafe(i, alHead(vs))
		if (fty == nil) {
			return nil
		} else if ((first == nil) && (alEqual(xaTrTyKey(fty), xaTrTyKey(cur)) == nil)) {
			return nil
		} else {
			return xaTrCommonFieldTy(alTail(vs), i, fty, nil)
		}
	}
}

// `(owner tparams field-type)` of the field at index `i` of the variant the arm's tag selected.
func xaTrVtagField(vt any, i any) any {
	fty := xaNthSafe(i, nth(2, vt))
	if (fty == nil) {
		return nil
	} else {
		return []any{nth(0, vt), nth(1, vt), fty}
	}
}

// The same, resolved from the scrutinee's own ADT type when every variant agrees at index `i`.
func xaTrDvField(owner any, i any, ctx any) any {
	h := func() any { if (owner == nil) { return nil }; return xaAvlGet(alCat("dv:", owner), ctx) }()
	if (h == nil) {
		return nil
	} else {
		fty := xaTrCommonFieldTy(nth(1, alTail(h)), i, nil, true)
		if (fty == nil) {
			return nil
		} else {
			return []any{owner, nth(0, alTail(h)), fty}
		}
	}
}

// Type of the ADT field a lowered `match` arm reads with `(vec-ref <scrutinee> <k>)`: the arm's tag names the
// variant and the scrutinee's own type supplies its type arguments. nil whenever the shape, the variant or
// the instantiation is unknown, which leaves the binding untyped exactly as before. A typed field-read marker
// (`xa-mac-adt-fld-proj`) is seen through to the read it wraps.
func xaTrAdtFieldTy(e0 any, env any, ctx any) any {
	e := func() any { if (pairp(e0) && alEqual(alHead(e0), alSym("__xa_uniq")) && alTruthy(xaGtypMfldSpec(alTail(e0)))) { return nth(2, e0) }; return e0 }()
	v := xaTrVecrefVar(e)
	i := func() any { if (v == nil) { return -1 }; return (nth(2, e) - 1) }()
	if (i < 0) {
		return nil
	} else {
		vty := xaTrEnvTy(v, env)
		th := xaAvlGet(alCat(" ?tag:", v), env)
		vt := func() any { if (th == nil) { return nil }; return xaAvlGet(alCat("vtag:", alStr(alTail(th))), ctx) }()
		fr := func() any { if (vt == nil) { return xaTrDvField(xaTrTyHead(vty), i, ctx) }; return xaTrVtagField(alTail(vt), i) }()
		if (fr == nil) {
			return nil
		} else {
			tps := nth(1, fr)
			return xaTrInstTy(
				nth(2, fr),
				xaTrBindTyArgs(tps, xaTrTyArgs(vty, nth(0, fr)), nil),
				xaStrListToAvl(tps, nil),
			)
		}
	}
}

// Keeps the type parameters of `tpset` that `tyenv` leaves unbound.
func xaTrUnboundLoop(ks any, tyenv any, acc any) any {
	if (ks == nil) {
		return acc
	} else if (xaAvlGet(alHead(ks), tyenv) == nil) {
		return xaTrUnboundLoop(alTail(ks), tyenv, xaAvlPut(alHead(ks), true, acc))
	} else {
		return xaTrUnboundLoop(alTail(ks), tyenv, acc)
	}
}

// Instantiates a declared type over its own type parameters `tpset` bound by `tyenv`, or nil when it mentions a
// parameter that stays unbound. Openness is decided before substitution, so an argument type that is one of
// the caller's own type variables (a constrained generic's template check, where `a` may meet an ADT's `a`) is
// never mistaken for an unbound parameter of the callee.
func xaTrInstTy(raw any, tyenv any, tpset any) any {
	if alTruthy(xaTrTyOpenP(raw, xaTrUnboundLoop(xaAvlKeysStk([]any{tpset}, nil), tyenv, nil))) {
		return nil
	} else {
		return xaTrSubstEnv(raw, tyenv)
	}
}

// Joins the result types of two branches: identical types survive, anything else widens to unknown.
func xaTrJoinTy(a any, b any) any {
	if (a == nil) {
		return nil
	} else if (b == nil) {
		return nil
	} else if alEqual(xaTrTyKey(a), xaTrTyKey(b)) {
		return a
	} else {
		return nil
	}
}

// Type of a quoted datum, so dispatch resolves on quoted literal arguments too. `'t` is the boolean `t` and types
// as `bool`, exactly as the typechecker (`xa-gtyp-quote-eval`) and the evaluator see it, never as `sym`.
func xaTrQuoteTy(args any) any {
	if (pairp(args) == nil) {
		return nil
	} else {
		q := alHead(args)
		if (q == nil) {
			return nil
		} else if alEq(q, true) {
			return alSym("bool")
		} else if stringp(q) {
			return alSym("str")
		} else if f64p(q) {
			return alSym("f64")
		} else if numberp(q) {
			if alTruthy(xaFixnumFits(q)) {
				return alSym("i64")
			} else {
				return nil
			}
		} else if symbolp(q) {
			return alSym("sym")
		} else {
			return nil
		}
	}
}

// Element type of a `(list T)`, `(vec T)`, `(vec T N)` or `(pvec T)` container, used to see through `car` and
// every constant-index element read. A fixed-size `(vec T N)` carries the same element type as `(vec T)`.
func xaTrElemTy(ty any) any {
	if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(ty))), "list", "vec", "pvec")) &&
		(alEqual(xaListLen(ty), 2) ||
			(alEqual(xaListLen(ty), 3) && alEqual(stringDowncase(alStr(alHead(ty))), "vec")))) {
		return nth(1, ty)
	} else {
		return nil
	}
}

// Component types of a positionally typed container: the two sides of a `(pair A B)` or the slots of a
// `(tuple T0 T1 ...)`. nil for every other type expression, element containers included.
func xaTrSlotTys(ty any) any {
	if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(ty))), "pair", "tuple")) &&
		pairp(alTail(ty))) {
		return alTail(ty)
	} else {
		return nil
	}
}

// The two component types of a `(pair A B)`, nil for anything else: the shape `car` and `cdr` take apart.
func xaTrPairTys(ty any) any {
	if (pairp(ty) &&
		alTruthy(xaProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "pair") &&
		alEqual(xaListLen(ty), 3)) {
		return alTail(ty)
	} else {
		return nil
	}
}

// Literal index of a constant-index element read `(at v 0)`, or -1 when the second argument is not a
// non-negative fixnum literal; only a literal index can name a slot of a `pair` or `tuple`.
func xaTrLitIdx(args any) any {
	i := xaNthSafe(1, args)
	if (numberp(i) && (f64p(i) == nil) && (i >= 0)) {
		return i
	} else {
		return -1
	}
}

// Call heads that read one element of a typed container: the slot readers `alien-verify` sees through, so a
// receiver inferred here matches the one the verifier infers for the same call. `pvec-ref` is the persistent
// vector's own reader, which `at` is statically rejected on.
func xaTrElemReadHeadP(hn any) any {
	return xaStrIn(
		hn,
		"vec-ref",
		"at",
		"vec-get-or",
		"pvec-ref",
		"pvec-get",
		"pvec-get-or",
		"list-head-or",
	)
}

// Type one element read yields: the element type of a `(list T)` / `(vec T)` / `(vec T N)` / `(pvec T)`, or the
// component a literal index selects inside a `(pair A B)` or `(tuple T0 ...)`. nil when the container type, or
// the index into a positional one, is unknown, which leaves the call untyped exactly as before.
func xaTrElemReadTy(cty any, args any) any {
	e := xaTrElemTy(cty)
	if (!(e == nil)) {
		return e
	} else {
		slots := xaTrSlotTys(cty)
		i := xaTrLitIdx(args)
		if ((slots == nil) || (i < 0)) {
			return nil
		} else {
			return xaNthSafe(i, slots)
		}
	}
}

// Type `car` reads: the element type of a container, or the left side of a `(pair A B)`.
func xaTrCarTy(cty any) any {
	e := xaTrElemTy(cty)
	if (!(e == nil)) {
		return e
	} else {
		p := xaTrPairTys(cty)
		if (p == nil) {
			return nil
		} else {
			return nth(0, p)
		}
	}
}

// Type `cdr` reads: a `(list T)` spine keeps its own type and a `(pair A B)` yields `B`. A vector or tuple tail
// has no type expression of its own, so it stays unknown.
func xaTrCdrTy(cty any) any {
	if alTruthy(xaTrListTyP(cty)) {
		return cty
	} else {
		p := xaTrPairTys(cty)
		if (p == nil) {
			return nil
		} else {
			return nth(1, p)
		}
	}
}

// Tests whether a type expression is a `(list T)` spine that `cdr` preserves.
func xaTrListTyP(ty any) any {
	return (pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), "list"))
}

// Tests whether every type of a list equals `want`, used by the numeric builtin rules.
func xaTrAllTyP(tys any, want any) any {
	if (tys == nil) {
		return true
	} else if (alTruthy(alHead(tys)) && alEqual(xaTrTyKey(alHead(tys)), want)) {
		return xaTrAllTyP(alTail(tys), want)
	} else {
		return nil
	}
}

// The one type every element of an argument list shares, or nil when any is unknown or two disagree.
func xaTrUniformTy(tys any, first any) any {
	if (tys == nil) {
		return first
	} else if (alHead(tys) == nil) {
		return nil
	} else if (first == nil) {
		return xaTrUniformTy(alTail(tys), alHead(tys))
	} else if alEqual(xaTrTyKey(alHead(tys)), xaTrTyKey(first)) {
		return xaTrUniformTy(alTail(tys), first)
	} else {
		return nil
	}
}

// Conservative result types of the builtins monomorphization must see through to resolve dispatch.
func xaTrBuiltinTy(hn any, tys any) any {
	if alTruthy(xaStrIn(hn, "len", "fx+", "fx-", "fx*", "fx/", "string-find", "int", "byte")) {
		return alSym("i64")
	} else if alTruthy(xaStrIn(hn, "cat", "str", "sub", "string-downcase", "string-upcase", "format-sexp")) {
		return alSym("str")
	} else if alEqual(hn, "sym") {
		return alSym("sym")
	} else if alTruthy(xaStrIn(
		hn,
		"null",
		"pairp",
		"vecp",
		"mapp",
		"numberp",
		"stringp",
		"symbolp",
		"f64p",
		"not",
		"equal",
		"eq",
		"<",
		">",
		"<=",
		">=",
		"=",
		"fx<",
		"fx>",
		"fx<=",
		"fx>=",
		"fx=",
		"f64<",
		"f64>",
		"f64=",
	)) {
		return alSym("bool")
	} else if alTruthy(xaStrIn(hn, "f64+", "f64-", "f64*", "f64/", "float")) {
		return alSym("f64")
	} else if alEqual(hn, "list") {
		u := xaTrUniformTy(tys, nil)
		if (u == nil) {
			return nil
		} else {
			return []any{alSym("list"), u}
		}
	} else if alEqual(hn, "vec") {
		u := xaTrUniformTy(tys, nil)
		if (u == nil) {
			return nil
		} else {
			return []any{alSym("vec"), u}
		}
	} else if alTruthy(xaStrIn(hn, "+", "-", "*")) {
		if alTruthy(xaTrAllTyP(tys, "i64")) {
			return alSym("i64")
		} else if alTruthy(xaTrAllTyP(tys, "f64")) {
			return alSym("f64")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Resolves `ty` to a `(record ...)` / `(!record ...)` form, expanding top-level type aliases not shadowed by `tps`.
func xaTrRecTy(ty any, tps any, ctx any) any {
	if (ty == nil) {
		return nil
	} else if alTruthy(xaRecTypeP(ty)) {
		return ty
	} else if (xaAvlGet(" ?ta", ctx) == nil) {
		return nil
	} else {
		tvs := func() any { if (tps == nil) { return nil }; return xaAvlKeysStk([]any{tps}, nil) }()
		et := xaTrExpTy(ty, tvs, ctx)
		if alTruthy(xaRecTypeP(et)) {
			return et
		} else {
			return nil
		}
	}
}

// Keyword name `":k"` pinned by a record lookup's literal key argument or its singleton type, else nil.
func xaTrRecKey(arg any, kt any) any {
	if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		alEqual(stringDowncase(alStr(alHead(arg))), "quote") &&
		pairp(alTail(arg))) {
		return xaRecKwName(nth(1, arg))
	} else if (pairp(kt) &&
		symbolp(alHead(kt)) &&
		alEqual(stringDowncase(alStr(alHead(kt))), "quote") &&
		pairp(alTail(kt))) {
		return xaRecKwName(nth(1, kt))
	} else {
		return nil
	}
}

// Value type `V` of a typed `(map K V)` / `(!map K V)` / `(&map K V)` (expanding type aliases), or nil.
func xaTrMapValTy(ty any, tps any, ctx any) any {
	et := func() any {
		if (ty == nil) {
			return nil
		} else if (pairp(ty) &&
			alTruthy(xaProperListP(ty)) &&
			symbolp(alHead(ty)) &&
			alEqual(xaListLen(ty), 3) &&
			alTruthy(xaStrIn(stringDowncase(alStr(alHead(ty))), "map", "!map", "&map"))) {
			return ty
		} else if (xaAvlGet(" ?ta", ctx) == nil) {
			return nil
		} else {
			tvs := func() any { if (tps == nil) { return nil }; return xaAvlKeysStk([]any{tps}, nil) }()
			return xaTrExpTy(ty, tvs, ctx)
		}
	}()
	if (pairp(et) &&
		alTruthy(xaProperListP(et)) &&
		symbolp(alHead(et)) &&
		alEqual(xaListLen(et), 3) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(et))), "map", "!map", "&map"))) {
		return xaTratFixTy(nth(2, et), tps, ctx)
	} else {
		return nil
	}
}

// Value type inferred for `(get|map-get|get-or|map-get-or m k [d])` when `m` is a typed `(map K V)`:
// `(? V)` for `get`/`map-get` or a literal-`nil` default, `V` for `get-or`/`map-get-or` when the default agrees.
func xaTrMapReadTy(isOr any, tys any, args any, tps any, ctx any) any {
	vt := func() any { if pairp(tys) { return xaTrMapValTy(alHead(tys), tps, ctx) }; return nil }()
	if (vt == nil) {
		return nil
	} else {
		isOpt := (pairp(vt) && symbolp(alHead(vt)) && alEqual(stringDowncase(alStr(alHead(vt))), "?"))
		darg := xaNthSafe(2, args)
		dty := xaNthSafe(2, tys)
		if ((isOr == nil) || (darg == nil)) {
			if alTruthy(isOpt) {
				return vt
			} else {
				return []any{alSym("?"), vt}
			}
		} else if ((dty == nil) || alEqual(xaTrTyKey(dty), xaTrTyKey(vt))) {
			return vt
		} else {
			return nil
		}
	}
}

// Field or value type inferred for `(get r k)` / `(map-get r k)` (`is-or` nil) or `(get-or r k d)` /
// `(map-get-or r k d)` (`is-or` t) on a record type (including aliases) or a typed `(map K V)`.
func xaTrRecReadTy(isOr any, tys any, args any, tps any, ctx any) any {
	rty := func() any { if pairp(tys) { return xaTrRecTy(alHead(tys), tps, ctx) }; return nil }()
	k := func() any { if (rty == nil) { return nil }; return xaTrRecKey(xaNthSafe(1, args), xaNthSafe(1, tys)) }()
	f := func() any { if (k == nil) { return nil }; return xaRecFieldOf(xaRecPFields(xaRecParse(rty)), k) }()
	if (f == nil) {
		if (rty == nil) {
			return xaTrMapReadTy(isOr, tys, args, tps, ctx)
		} else {
			return nil
		}
	} else {
		ft := xaTratFixTy(nth(2, f), tps, ctx)
		req := nth(1, f)
		opt := ((req == nil) && ((isOr == nil) || (xaNthSafe(2, args) == nil)))
		if (alTruthy(opt) &&
			((pairp(ft) && symbolp(alHead(ft)) && alEqual(stringDowncase(alStr(alHead(ft))), "?")) == nil)) {
			return []any{alSym("?"), ft}
		} else {
			return ft
		}
	}
}

// Result type of an ordinary call: a declared return type, a constructor, an accessor, a container element read,
// a structural record field read or a builtin. A plain generic's open return type (an ADT accessor's `a`) is
// instantiated from the argument types at this call site, so reading a field of a `(Box i64)` yields `i64` and a
// trait method can dispatch on it. `args` carries the call's own arguments, the only place a literal slot index
// or record key can be read from.
func xaTrCallTy(hn0 any, tys any, args any, tps any, ctx any) any {
	hn := xaBiName(hn0)
	fh := xaAvlGet(alCat("f:", hn0), ctx)
	mk := xaAvlGet(alCat("mk:", hn0), ctx)
	vr := xaAvlGet(alCat("var:", hn0), ctx)
	ac := xaAvlGet(alCat("acc:", hn0), ctx)
	if (!(fh == nil)) {
		rec := alTail(fh)
		if (nth(2, rec) == nil) {
			return nth(1, rec)
		} else {
			return xaTrInstRet(nth(3, rec), nth(0, rec), tys, nth(2, rec))
		}
	} else if (!(mk == nil)) {
		return alSym(alTail(mk))
	} else if (!(vr == nil)) {
		return alSym(alTail(vr))
	} else if (!(ac == nil)) {
		return alTail(ac)
	} else if (alEqual(hn, "car") && pairp(tys)) {
		return xaTrCarTy(alHead(tys))
	} else if (alEqual(hn, "cdr") && pairp(tys)) {
		return xaTrCdrTy(alHead(tys))
	} else if (alTruthy(xaTrElemReadHeadP(hn)) && pairp(tys)) {
		return xaTrElemReadTy(alHead(tys), args)
	} else if (alTruthy(xaStrIn(hn, "get", "map-get")) && alEqual(xaListLen(args), 2)) {
		return xaTrRecReadTy(nil, tys, args, tps, ctx)
	} else if (alTruthy(xaStrIn(hn, "get-or", "map-get-or")) && alEqual(xaListLen(args), 3)) {
		return xaTrRecReadTy(true, tys, args, tps, ctx)
	} else {
		return xaTrxuXfTy(hn0, hn, tys, ctx)
	}
}

// Instantiates a generic function's declared return type from one call site's argument types; nil when the
// result still mentions an unbound type parameter, exactly as an unannotated return does.
func xaTrInstRet(rawret any, ps any, tys any, tpset any) any {
	if (rawret == nil) {
		return nil
	} else {
		return xaTrInstTy(rawret, xaTrUnifyParams(ps, tys, tpset, nil), tpset)
	}
}

// Binds a type parameter to the first concrete argument type that reaches its declared position.
func xaTrUnify(pat any, ty any, tpset any, tyenv any) any {
	if (pat == nil) {
		return tyenv
	} else if (ty == nil) {
		return tyenv
	} else if symbolp(pat) {
		s := stringDowncase(alStr(pat))
		if (alTruthy(xaSbHasP(s, tpset)) && (xaAvlGet(s, tyenv) == nil)) {
			return xaAvlPut(s, ty, tyenv)
		} else {
			return tyenv
		}
	} else if (alTruthy(xaRecTypeP(pat)) && alTruthy(xaRecTypeP(ty))) {
		return xaTrUnifyPairs(xaTrmpRecPairs(pat, ty, nil), tpset, tyenv)
	} else if (pairp(pat) && pairp(ty)) {
		return xaTrUnifyL(alTail(pat), alTail(ty), tpset, xaTrUnify1(alHead(pat), alHead(ty), tpset, tyenv))
	} else {
		return tyenv
	}
}

// Unifies label-aligned `(pattern . type)` field pairs of two record types (records are order-insensitive).
func xaTrUnifyPairs(prs any, tpset any, tyenv any) any {
	if (prs == nil) {
		return tyenv
	} else {
		return xaTrUnifyPairs(
			alTail(prs),
			tpset,
			xaTrUnify1(alHead(alHead(prs)), alTail(alHead(prs)), tpset, tyenv),
		)
	}
}

// Indirection keeping `xa-tr-unify` free of non-tail direct self-recursion.
func xaTrUnify1(pat any, ty any, tpset any, tyenv any) any {
	return xaTrUnify(pat, ty, tpset, tyenv)
}

// Unifies the tails of two type expressions position by position.
func xaTrUnifyL(ps any, ts any, tpset any, tyenv any) any {
	if (pairp(ps) && pairp(ts)) {
		return xaTrUnifyL(alTail(ps), alTail(ts), tpset, xaTrUnify1(alHead(ps), alHead(ts), tpset, tyenv))
	} else {
		return tyenv
	}
}

// Unifies every declared parameter type of a constrained generic with its inferred argument type.
func xaTrUnifyParams(ps any, tys any, tpset any, tyenv any) any {
	if (pairp(ps) == nil) {
		return tyenv
	} else {
		pty := func() any { if (pairp(alHead(ps)) && pairp(alTail(alHead(ps)))) { return nth(1, alHead(ps)) }; return nil }()
		aty := func() any { if pairp(tys) { return alHead(tys) }; return nil }()
		return xaTrUnifyParams(
			alTail(ps),
			func() any { if pairp(tys) { return alTail(tys) }; return nil }(),
			tpset,
			xaTrUnify(pty, aty, tpset, tyenv),
		)
	}
}

// Resolves each constrained type parameter to the concrete type the call site inferred.
func xaTrCpTypes(cps any, tyenv any, fname any, acc any) any {
	if (cps == nil) {
		return reverse(acc)
	} else {
		nm := alHead(alHead(cps))
		hit := xaAvlGet(nm, tyenv)
		if (hit == nil) {
			panic(alCat("Type error: cannot infer type argument ", alCat(nm, alCat(" of constrained generic ", fname))))
		} else {
			return xaTrCpTypes(alTail(cps), tyenv, fname, alCons(alTail(hit), acc))
		}
	}
}

// Rejects a type argument that cannot key one generated specialization, and returns the canonical identity of
// each: a named type's own name, or the structural key of a constructor application such as `(list i64)`.
func xaTrCpIdents(tys any, cps any, fname any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		nm := xaTrTyIdent(alHead(tys))
		if (nm == nil) {
			panic(alCat("Type error: type ", alCat(xaTrTyShow(alHead(tys)), alCat(" cannot instantiate type parameter ", alCat(alHead(alHead(cps)), alCat(" of ", fname))))))
		} else {
			return xaTrCpIdents(alTail(tys), alTail(cps), fname, alCons(nm, acc))
		}
	}
}

// The mangled name component of each type argument of one instantiation, in declaration order.
func xaTrCpComps(tys any, cps any, fname any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		c := xaTrTyComp(alHead(tys))
		if (c == nil) {
			panic(alCat("Type error: type ", alCat(xaTrTyShow(alHead(tys)), alCat(" cannot instantiate type parameter ", alCat(alHead(alHead(cps)), alCat(" of ", fname))))))
		} else {
			return xaTrCpComps(alTail(tys), alTail(cps), fname, alCons(c, acc))
		}
	}
}

// Binds the type parameters of a parameterized impl to the type arguments of one concrete target.
func xaTrZipEnv(ns any, tys any, acc any) any {
	if ((ns == nil) || (pairp(tys) == nil)) {
		return acc
	} else {
		return xaTrZipEnv(alTail(ns), alTail(tys), xaAvlPut(alHead(ns), alHead(tys), acc))
	}
}

// The concrete type bound to each type parameter of a parameterized impl, in declaration order.
func xaTrEnvTys(tps any, tyenv any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		h := xaAvlGet(alHead(alHead(tps)), tyenv)
		return xaTrEnvTys(
			alTail(tps),
			tyenv,
			alCons(func() any { if (h == nil) { return nil }; return alTail(h) }(), acc),
		)
	}
}

// Tests whether `ty` implements trait `tlow`: directly, through a registered impl of its own shape, or through
// the parameterized impl of its constructor once every element constraint that impl declares holds in turn.
// The recursion is bounded by the monomorphization depth cap, so a constraint chain that never bottoms out
// fails closed here exactly as the instantiation it would have driven does.
func xaTrHasImplP(tlow any, ty any, ctx any, d any) any {
	ident := xaTrTyIdent(ty)
	if (d > xaTrDepthCap()) {
		return nil
	} else if (alTruthy(ident) && alTruthy(xaSbHasP(alCat("i:", xaTrK2(tlow, ident)), ctx))) {
		return true
	} else {
		return xaTrHasPimplP(tlow, ty, ctx, d)
	}
}

// Resolution of one trait obligation through the parameterized impl of the type's own constructor.
func xaTrHasPimplP(tlow any, ty any, ctx any, d any) any {
	head := func() any { if (pairp(ty) && alTruthy(xaProperListP(ty))) { return xaTrTyHead(ty) }; return nil }()
	pr := func() any { if (head == nil) { return nil }; return xaAvlGet(alCat("p:", xaTrK2(tlow, head)), ctx) }()
	if (pr == nil) {
		return nil
	} else {
		rec := alTail(pr)
		args := alTail(ty)
		if (alEqual(xaListLen(nth(1, rec)), xaListLen(args)) == nil) {
			return nil
		} else {
			return xaTrHasCpsP(
				nth(0, rec),
				xaTrEnvTys(nth(0, rec), xaTrZipEnv(nth(1, rec), args, nil), nil),
				ctx,
				(d + 1),
			)
		}
	}
}

// Tests every element constraint of a parameterized impl against the types one target binds to it.
func xaTrHasCpsP(tps any, tys any, ctx any, d any) any {
	if (tps == nil) {
		return true
	} else if alTruthy(xaTrHasTraitsP(alTail(alHead(tps)), alHead(tys), ctx, d)) {
		return xaTrHasCpsP(alTail(tps), alTail(tys), ctx, d)
	} else {
		return nil
	}
}

// Tests every trait of one bound against a concrete element type; an element whose type stayed unknown
// satisfies nothing.
func xaTrHasTraitsP(traits any, ty any, ctx any, d any) any {
	if (traits == nil) {
		return true
	} else if (ty == nil) {
		return nil
	} else if alTruthy(xaTrHasImplP(stringDowncase(alHead(traits)), ty, ctx, d)) {
		return xaTrHasTraitsP(alTail(traits), ty, ctx, d)
	} else {
		return nil
	}
}

// Display name of a type in a diagnostic: a declared type's own spelling, or the type expression itself.
func xaTrTyDispOf(ty any, ctx any) any {
	nm := xaTrTyname(ty)
	if (nm == nil) {
		return xaTrTyShow(ty)
	} else {
		return xaTrTypeDisp(nm, ctx)
	}
}

// Enforces every trait constraint of one type parameter against the registered impls, resolving a structured
// type argument through the parameterized impl of its constructor.
func xaTrChkOneImpl(traits any, ty any, ctx any) any {
	if (traits == nil) {
		return true
	} else if alTruthy(xaTrHasImplP(stringDowncase(alHead(traits)), ty, ctx, 0)) {
		return xaTrChkOneImpl(alTail(traits), ty, ctx)
	} else {
		panic(alCat("Type error: type ", alCat(xaTrTyDispOf(ty, ctx), alCat(" does not implement trait ", alHead(traits)))))
	}
}

// Enforces the trait constraints of every type parameter of one instantiation.
func xaTrChkImpls(cps any, tys any, ctx any) any {
	if (cps == nil) {
		return true
	} else {
		_c := xaTrChkOneImpl(alTail(alHead(cps)), alHead(tys), ctx)
		return xaTrChkImpls(alTail(cps), alTail(tys), ctx)
	}
}

// Binds the constrained type parameters of a specialization to their concrete type arguments.
func xaTrBindCps(cps any, tys any, tyenv any) any {
	if (cps == nil) {
		return tyenv
	} else {
		return xaTrBindCps(alTail(cps), alTail(tys), xaAvlPut(alHead(alHead(cps)), alHead(tys), tyenv))
	}
}

// Tests whether one type parameter carries a trait constraint on this generic.
func xaTrCpMemberP(nm any, cps any) any {
	if (cps == nil) {
		return nil
	} else if alEqual(nm, alHead(alHead(cps))) {
		return true
	} else {
		return xaTrCpMemberP(nm, alTail(cps))
	}
}

// Keeps the unconstrained type parameters of a generic, which survive into the specialized header.
func xaTrFreeTps(alltp any, cps any, acc any) any {
	if (alltp == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrCpMemberP(alHead(alltp), cps)) {
		return xaTrFreeTps(alTail(alltp), cps, acc)
	} else {
		return xaTrFreeTps(alTail(alltp), cps, alCons(alHead(alltp), acc))
	}
}

// Converts a list of type-parameter names back into header symbols.
func xaTrSyms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaTrSyms(alTail(xs), alCons(alSym(alHead(xs)), acc))
	}
}

// Converts effect-parameter names back into `!e` header symbols, so a specialization re-declares every effect
// parameter its inherited capability spec still mentions.
func xaTrEffSyms(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaTrEffSyms(alTail(xs), alCons(alSym(alCat("!", alHead(xs))), acc))
	}
}

// Substitutes the concrete type arguments into the declared parameter list of a specialization.
func xaTrSubstParams(ps any, tyenv any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaTrSubstParams(
			alTail(ps),
			tyenv,
			alCons(func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaTratSubstSub(nth(1, p), tyenv), alTail(alTail(p)))) }; return p }(), acc),
		)
	}
}

// Builds the canonical owner key `<fn>|<t1>|<t2>...` (each part `xa-tr-klen`, so injective) of a monomorphized instance
// so two distinct concrete type-argument tuples whose z-encoded `<fn>__xat_...` symbols ever collide are detected.
func xaTrSpecOwnerLoop(names any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		return xaTrSpecOwnerLoop(alTail(names), alCat(acc, alCat("|", xaTrKlen(alHead(names)))))
	}
}

// Queues one monomorphized instance, rejecting z-encoded specialization name collisions and depth cap
// overflow. `benv` carries the complete type substitution of a parameterized impl's instance, which binds
// every type parameter of its template rather than only the constrained ones; `owner` names the module that
// wrote such an impl, so the generated helper keeps that module's privacy.
func xaTrEnqueue(fnlow any, spec any, names any, tyargs any, benv any, owner any, st any) any {
	okey := xaTrSpecOwnerLoop(names, xaTrKlen(fnlow))
	prev := xaAvlGet(alCat("s:", spec), nth(0, st))
	if ((!(prev == nil)) && alEqual(alTail(prev), okey)) {
		return st
	} else if (!(prev == nil)) {
		panic(alCat("Impl error: trait specializations ", alCat(alTail(prev), alCat(" and ", alCat(okey, alCat(" both generate ", alCat(spec, "; rename one so the generated names stay distinct")))))))
	} else {
		d := (nth(2, st) + 1)
		if (d > xaTrDepthCap()) {
			panic(alCat("Type error: trait specialization depth exceeded while instantiating ", fnlow))
		} else {
			return []any{
				xaAvlPut(
					alCat("s:", spec),
					okey,
					func() any { if (owner == nil) { return nth(0, st) }; return xaAvlPut(alCat("so:", spec), owner, nth(0, st)) }(),
				),
				alCons([]any{fnlow, spec, tyargs, d, benv}, nth(1, st)),
				nth(2, st),
			}
		}
	}
}

// Concrete type-parameter substitution of the specialization being rewritten, or nil outside one.
func xaTrSubOf(tps any) any {
	h := xaAvlGet(" ?sub", tps)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Tests whether the rewriter is walking a template's abstract check copy.
func xaTrAbsP(tps any) any {
	return xaSbHasP(" ?abs", tps)
}

// Tests whether a template type variable carries a given trait among its declared bounds (abstract mode only).
func xaTrTvBoundP(nm any, tlow any, tps any) any {
	h := xaAvlGet(nm, tps)
	return alAnd(
		(!(h == nil)),
		func() any {
			return alAnd(pairp(alTail(h)), func() any { return xaTrEffMemberP(tlow, alTail(h)) })
		},
	)
}

// Rewrites the declared type of one `(name T)` / `(name . T)` binder under a specialization's substitution.
func xaTrSubstBinder(v any, sub any) any {
	if ((sub == nil) || (pairp(v) == nil)) {
		return v
	} else if pairp(alTail(v)) {
		return alCons(alHead(v), alCons(xaTratSubstSub(nth(1, v), sub), alTail(alTail(v))))
	} else if (alTail(v) == nil) {
		return v
	} else {
		return alCons(alHead(v), xaTratSubstSub(alTail(v), sub))
	}
}

// Rewrites the declared types of a proper binder list (lambda parameters, `bind` binders) under a substitution.
func xaTrSubstPlist(ps any, sub any) any {
	if (alTruthy(sub) && pairp(ps) && alTruthy(xaProperListP(ps))) {
		return xaTrSubstParams(ps, sub, nil)
	} else {
		return ps
	}
}

// Rewrites a list of argument expressions, returning `(arguments types state)`.
func xaTrRwArgs(xs any, env any, tps any, ctx any, st any, acc any, tacc any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(acc), reverse(tacc), st}
	} else {
		r := xaTrRwExpr(alHead(xs), env, xaTrmpWantClear(tps), ctx, st)
		return xaTrRwArgs(
			alTail(xs),
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(nth(0, r), acc),
			alCons(nth(1, r), tacc),
		)
	}
}

// Rewrites a body form list, returning `(forms type-of-last state)`.
func xaTrRwBody(xs any, env any, tps any, ctx any, st any, acc any) any {
	if (pairp(xs) == nil) {
		return []any{reverse(acc), nil, st}
	} else {
		r := xaTrRwExpr(
			alHead(xs),
			env,
			func() any { if pairp(alTail(xs)) { return xaTrmpWantClear(tps) }; return tps }(),
			ctx,
			st,
		)
		if pairp(alTail(xs)) {
			return xaTrRwBody(alTail(xs), env, tps, ctx, nth(2, r), alCons(nth(0, r), acc))
		} else {
			return []any{reverse(alCons(nth(0, r), acc)), nth(1, r), nth(2, r)}
		}
	}
}

// Rewrites `let` / `let*` / `par-let` bindings, extending the inference environment as it goes. Inside a
// specialization each binder's declared type is instantiated, so `((tmp a) x)` binds `tmp` at the concrete type.
func xaTrRwBnds(bnds any, ienv any, benv any, seq any, tps any, ctx any, st any, acc any) any {
	if (pairp(bnds) == nil) {
		return []any{reverse(acc), benv, st}
	} else {
		b := alHead(bnds)
		v := xaTrSubstBinder(func() any { if pairp(b) { return alHead(b) }; return b }(), xaTrSubOf(tps))
		init := func() any { if (pairp(b) && pairp(alTail(b))) { return nth(1, b) }; return nil }()
		nm := func() any {
			if symbolp(v) {
				return xaTrChkLocal(stringDowncase(alStr(v)))
			} else if (pairp(v) && symbolp(alHead(v))) {
				return xaTrChkLocal(stringDowncase(alStr(alHead(v))))
			} else {
				return nil
			}
		}()
		dty := func() any {
			if (pairp(v) == nil) {
				return nil
			} else if pairp(alTail(v)) {
				return nth(1, v)
			} else if (alTail(v) == nil) {
				return nil
			} else {
				return alTail(v)
			}
		}()
		r := xaTrRwExpr(init, ienv, xaTrmpWantPut(tps, dty), ctx, st)
		ity := func() any { if (nth(1, r) == nil) { return xaTrAdtFieldTy(init, ienv, ctx) }; return nth(1, r) }()
		ty := func() any { if (dty == nil) { return ity }; return dty }()
		benv2 := func() any { if (nm == nil) { return benv }; return xaAvlPut(nm, ty, benv) }()
		nb := func() any { if pairp(b) { return alCons(v, alCons(nth(0, r), alTail(alTail(b)))) }; return b }()
		return xaTrRwBnds(
			alTail(bnds),
			func() any { if alTruthy(seq) { return benv2 }; return ienv }(),
			benv2,
			seq,
			tps,
			ctx,
			nth(2, r),
			alCons(nb, acc),
		)
	}
}

// Rewrites `cond` clauses, joining the result types of every arm.
func xaTrRwCls(cls any, env any, tps any, ctx any, st any, acc any, ty any, first any) any {
	if (pairp(cls) == nil) {
		return []any{reverse(acc), ty, st}
	} else {
		c := alHead(cls)
		r := xaTrRwBody(func() any { if pairp(c) { return c }; return nil }(), env, tps, ctx, st, nil)
		return xaTrRwCls(
			alTail(cls),
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(func() any { if pairp(c) { return nth(0, r) }; return c }(), acc),
			func() any { if alTruthy(first) { return nth(1, r) }; return xaTrJoinTy(ty, nth(1, r)) }(),
			nil,
		)
	}
}

// Rewrites `case` clause bodies while leaving the key datums of each clause intact; `sv` names the scrutinee
// variable when this `case` is a lowered ADT `match`, so each arm knows the variant its tag selects.
func xaTrRwCaseCls(cls any, sv any, env any, tps any, ctx any, st any, acc any) any {
	if (pairp(cls) == nil) {
		return []any{reverse(acc), st}
	} else {
		c := alHead(cls)
		benv := func() any { if pairp(c) { return xaTrCaseArmEnv(sv, alHead(c), env) }; return env }()
		r := xaTrRwBody(
			func() any { if pairp(c) { return alTail(c) }; return nil }(),
			benv,
			tps,
			ctx,
			st,
			nil,
		)
		return xaTrRwCaseCls(
			alTail(cls),
			sv,
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(func() any { if pairp(c) { return alCons(alHead(c), nth(0, r)) }; return c }(), acc),
		)
	}
}

// Rewrites `match` clause bodies with every pattern binder bound as an unknown local.
func xaTrRwMatchCls(cls any, env any, tps any, ctx any, st any, acc any) any {
	if (pairp(cls) == nil) {
		return []any{reverse(acc), st}
	} else {
		c := alHead(cls)
		benv := func() any { if pairp(c) { return xaTrPatEnv([]any{alHead(c)}, env) }; return env }()
		r := xaTrRwBody(
			func() any { if pairp(c) { return alTail(c) }; return nil }(),
			benv,
			tps,
			ctx,
			st,
			nil,
		)
		return xaTrRwMatchCls(
			alTail(cls),
			env,
			tps,
			ctx,
			nth(2, r),
			alCons(func() any { if pairp(c) { return alCons(alHead(c), nth(0, r)) }; return c }(), acc),
		)
	}
}

// Checks every argument of a resolved trait method call against the instantiated signature.
func xaTrChkArgs(ps any, tys any, tp any, dty any, mdisp any, i any) any {
	if (ps == nil) {
		return true
	} else {
		want := xaTrSubstTp(alTail(alHead(ps)), tp, dty)
		got := func() any { if pairp(tys) { return alHead(tys) }; return nil }()
		if ((got == nil) || alEqual(xaTrTyKey(want), "any") || alEqual(xaTrTyKey(got), xaTrTyKey(want))) {
			return xaTrChkArgs(
				alTail(ps),
				func() any { if pairp(tys) { return alTail(tys) }; return nil }(),
				tp,
				dty,
				mdisp,
				(i + 1),
			)
		} else {
			panic(alCat("Type error: argument ", alCat(alStr((i + 1)), alCat(" of trait method ", alCat(mdisp, alCat(" expects ", alCat(xaTrTyShow(want), alCat(" but got ", xaTrTyShow(got)))))))))
		}
	}
}

// Declared parameter types of a trait method instantiated at the receiver type.
func xaTrStubPtys(ps any, tp any, dty any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrStubPtys(alTail(ps), tp, dty, alCons(xaTrSubstTp(alTail(alHead(ps)), tp, dty), acc))
	}
}

// Typed stub parameters `((p0 T0) (p1 T1) ...)` over a list of parameter types.
func xaTrStubParams(ptys any, i any, acc any) any {
	if (pairp(ptys) == nil) {
		return reverse(acc)
	} else {
		return xaTrStubParams(
			alTail(ptys),
			(i + 1),
			alCons([]any{alSym(alCat("p", alStr(i))), alHead(ptys)}, acc),
		)
	}
}

// Binds each argument of a stubbed call to a fresh `__xat_a<i>` temporary, returning the `let` binding list.
func xaTrStubTmps(args any, i any, acc any) any {
	if (pairp(args) == nil) {
		return reverse(acc)
	} else {
		return xaTrStubTmps(
			alTail(args),
			(i + 1),
			alCons([]any{alSym(alCat("__xat_a", alStr(i))), alHead(args)}, acc),
		)
	}
}

// Capability clause re-declaring a trait method's normalized effects (lowercase `!cap` names) on its stub type, or
// `!pure` when it is pure (omitting the 3rd `fn` slot would leave the stub unannotated and require `!dyn` in any
// module that also has escaping effectful closures).
func xaTrStubCaps(effs any) any {
	if (effs == nil) {
		return alSym("!pure")
	} else if (alTail(effs) == nil) {
		return alSym(alHead(effs))
	} else {
		return xaTrSyms(effs, nil)
	}
}

// Stands in for a trait method call on a template type variable inside the template's abstract check copy:
//   (let ((__xat_a0 arg0) ...)
//     (let ((__xat_stub (__xa_uniq nil (lambda ((p0 T0) ...) -> R (error ...)) '(fn (T0 ...) R !eff))))
//       (funcall __xat_stub __xat_a0 ...)))
// (the typed binder in the shape macro expansion gives every annotated `let`). The arguments are evaluated first,
// outside every generated binder, and the declared function type carries the method's exact signature and
// effects (`!pure` when pure) at that type variable, so the typechecker and capability checker see the call the
// trait declares while no impl is chosen. The copy is never called, so the stub body never runs.
func xaTrStubCall(mrec any, tp any, dty any, args any) any {
	ptys := xaTrStubPtys(nth(2, mrec), tp, dty, nil)
	rty := xaTrSubstTp(nth(3, mrec), tp, dty)
	fty := []any{alSym("fn"), ptys, rty, xaTrStubCaps(nth(4, mrec))}
	lam := []any{
		alSym("lambda"),
		xaTrStubParams(ptys, 0, nil),
		alSym("->"),
		rty,
		[]any{alSym("error"), alCat("unreachable trait method stub ", nth(1, mrec))},
	}
	tmps := xaTrStubTmps(args, 0, nil)
	return []any{
		alSym("let"),
		tmps,
		[]any{
			alSym("let"),
			[]any{[]any{alSym("__xat_stub"), []any{alSym("__xa_uniq"), nil, lam, []any{alSym("quote"), fty}}}},
			alCons(alSym("funcall"), alCons(alSym("__xat_stub"), xaTrBinderSyms(tmps, nil))),
		},
	}
}

// The binder symbols of a `let` binding list, in order.
func xaTrBinderSyms(bnds any, acc any) any {
	if (pairp(bnds) == nil) {
		return reverse(acc)
	} else {
		return xaTrBinderSyms(alTail(bnds), alCons(alHead(alHead(bnds)), acc))
	}
}

// Looks up the generated helper of one trait method at a concrete receiver type, named or structured.
func xaTrImplHit(tlow any, dty any, hn any, ctx any) any {
	ident := xaTrTyIdent(dty)
	if (ident == nil) {
		return nil
	} else {
		return xaAvlGet(alCat("im:", xaTrK3(tlow, ident, hn)), ctx)
	}
}

// Resolves a concrete trait-method call directly to its impl helper, with zero runtime dispatch. A receiver
// typed by a type parameter is only legal inside a template's abstract check copy, and only when the trait is
// among that variable's declared bounds; it becomes a typed stub there (`xa-tr-stub-call`). A structured
// receiver with no impl of its own shape goes to the parameterized impl of its constructor.
func xaTrRwMethod(hn any, args any, tys any, tps any, ctx any, st any) any {
	if alTruthy(xaTrdynRecvP(tys)) {
		return xaTrdynRwCall(hn, args, tys, ctx, st)
	} else if alTruthy(xaTrmpMpTrecP(xaTrmpTrec(alTail(xaAvlGet(alCat("m:", hn), ctx)), ctx))) {
		return xaTrmpRwMethod(hn, args, tys, tps, ctx, st)
	} else {
		return xaTrRwMethod1(hn, args, tys, tps, ctx, st)
	}
}

// The Wave-T11 receiver-dispatch path of `xa-tr-rw-method`.
func xaTrRwMethod1(hn any, args any, tys any, tps any, ctx any, st any) any {
	tlow := alTail(xaAvlGet(alCat("m:", hn), ctx))
	trec := alTail(xaAvlGet(alCat("t:", tlow), ctx))
	tdisp := nth(0, trec)
	tp := nth(1, trec)
	mrec := xaTrFindMethod(nth(2, trec), hn)
	ps := nth(2, mrec)
	mdisp := nth(1, mrec)
	_ar := func() any { if alEqual(xaListLen(args), xaListLen(ps)) { return true }; return func() any { panic(alCat("Type error: trait method ", alCat(mdisp, alCat(" expects ", alCat(alStr(xaListLen(ps)), " arguments"))))) }() }()
	dty := nth(nth(5, mrec), tys)
	dname := xaTrTyname(dty)
	_u := func() any { if (dty == nil) { return func() any { panic(alCat("Type error: cannot infer the receiver type of trait method ", mdisp)) }() }; return true }()
	tvar := alAnd(dname, func() any { return xaSbHasP(dname, tps) })
	_tv := func() any { if (alTruthy(tvar) && (xaTrTvBoundP(dname, tlow, tps) == nil)) { return func() any { panic(alCat("Type error: type parameter ", alCat(dname, alCat(" lacks required trait constraint ", tdisp)))) }() }; return true }()
	rty := xaTrSubstTp(nth(3, mrec), tp, dty)
	_ck := xaTrChkArgs(ps, tys, tp, dty, mdisp, 0)
	impl := func() any { if alTruthy(tvar) { return nil }; return xaTrImplHit(tlow, dty, hn, ctx) }()
	if alTruthy(tvar) {
		return []any{xaTrStubCall(mrec, tp, dty, args), rty, st}
	} else if (!(impl == nil)) {
		return []any{alCons(alSym(alTail(impl)), args), rty, st}
	} else {
		return xaTrRwBmethod(
			hn,
			args,
			tps,
			ctx,
			st,
			tlow,
			tdisp,
			tp,
			mrec,
			xaTrdynDispTy(dty, tlow, tps, ctx),
			rty,
		)
	}
}

// Resolves a trait-method call whose receiver is a structured type through the parameterized impl of its
// constructor: the impl's type parameters are bound from the receiver, every element constraint is enforced,
// and the method template is monomorphized once per receiver type under the impl helper name of the shared
// naming contract (`(Ord (list i64))` reaches `__xat_impl_ord_list_i64_cmp`). A recursive call on the same
// receiver type finds that instance already queued, so the specialized body keeps its own tail recursion.
// Inside a template's abstract check copy the call becomes a typed stub instead, once the bounds of the
// template's own type variables are shown to cover the impl's element constraints.
func xaTrRwBmethod(hn any, args any, tps any, ctx any, st any, tlow any, tdisp any, tp any, mrec any, dty any, rty any) any {
	head := func() any { if (pairp(dty) && alTruthy(xaProperListP(dty))) { return xaTrTyHead(dty) }; return nil }()
	pr := func() any { if (head == nil) { return nil }; return xaAvlGet(alCat("p:", xaTrK2(tlow, head)), ctx) }()
	_im := func() any {
		if alTruthy(pr) {
			return true
		} else if (alTruthy(head) && alTruthy(xaTrxuPimplRefusal(tlow, xaTrZenc(head), ctx))) {
			return xaTrxuRefused(tdisp, xaTrTyShow(dty), xaTrxuPimplRefusal(tlow, xaTrZenc(head), ctx))
		} else {
			panic(alCat("Type error: type ", alCat(xaTrTyDispOf(dty, ctx), alCat(" does not implement trait ", tdisp))))
		}
	}()
	rec := alTail(pr)
	targs := nth(1, rec)
	tas := alTail(dty)
	_ar := func() any { if alEqual(xaListLen(targs), xaListLen(tas)) { return true }; return func() any { panic(alCat("Type error: type ", alCat(xaTrTyShow(dty), alCat(" does not implement trait ", tdisp)))) }() }()
	tyenv := xaTrZipEnv(targs, tas, nil)
	itps := nth(0, rec)
	itys := xaTrEnvTys(itps, tyenv, nil)
	if alTruthy(xaTrAbsP(tps)) {
		_en := xaTrChkEntail(itps, itys, tps, ctx, tdisp)
		return []any{xaTrStubCall(mrec, tp, dty, args), rty, st}
	} else {
		_el := xaTrChkImpls(itps, itys, ctx)
		_sp := xaTrChkConcSupers(xaTrAllSupers(tlow, ctx), dty, tdisp, ctx)
		comp := xaTrTyComp(dty)
		_c := func() any { if (comp == nil) { return func() any { panic(alCat("Type error: type ", alCat(xaTrTyShow(dty), alCat(" cannot instantiate trait ", tdisp)))) }() }; return true }()
		tmpl := xaTrBimplName(tlow, xaTrZenc(head), hn)
		own := xaAvlGet(alCat("io:", tmpl), ctx)
		spec := xaTrImplNameC(tlow, comp, hn)
		st1 := xaTrEnqueue(
			tmpl,
			spec,
			[]any{xaTrTyIdent(dty)},
			itys,
			tyenv,
			func() any { if (own == nil) { return nil }; return alTail(own) }(),
			st,
		)
		return []any{alCons(alSym(spec), args), rty, st1}
	}
}

// Re-checks every supertrait obligation at the concrete type one parameterized impl is instantiated for. Pass
// A proves the obligation structurally over the whole constructor; this proves it again for the exact element
// types the call supplies, so `(cmp (list (make-NoEq 1)) ...)` is rejected when `NoEq` has no `Eq` impl even
// though `(list a)` does have one for every `a` that is `Eq`.
func xaTrChkConcSupers(ss any, dty any, tdisp any, ctx any) any {
	if (ss == nil) {
		return true
	} else if alTruthy(xaTrHasImplP(alHead(ss), dty, ctx, 0)) {
		return xaTrChkConcSupers(alTail(ss), dty, tdisp, ctx)
	} else {
		panic(alCat("Type error: type ", alCat(xaTrTyShow(dty), alCat(" must implement supertrait ", alCat(xaTrTraitDisp(alHead(ss), ctx), alCat(" required by ", tdisp))))))
	}
}

// Requires every trait of a callee constraint among the bounds of the template type variable bound to it.
func xaTrChkTvTraits(traits any, nm any, tps any) any {
	if (traits == nil) {
		return true
	} else if alTruthy(xaTrTvBoundP(nm, stringDowncase(alHead(traits)), tps)) {
		return xaTrChkTvTraits(alTail(traits), nm, tps)
	} else {
		panic(alCat("Type error: type parameter ", alCat(nm, alCat(" lacks required trait constraint ", alHead(traits)))))
	}
}

// Entailment of one constraint by an open type argument inside a template's abstract check copy: the type's
// constructor must carry a parameterized impl of the trait. The impl's own element constraints are enforced
// when an instance is built, at the concrete types the caller supplies there.
func xaTrChkAbsTraits(traits any, ty any, ctx any) any {
	h := func() any { if (pairp(ty) && alTruthy(xaProperListP(ty))) { return xaTrTyHead(ty) }; return nil }()
	if (h == nil) {
		panic(alCat("Type error: type ", alCat(xaTrTyShow(ty), " cannot instantiate a trait-constrained type parameter")))
	} else {
		return xaTrChkAbsLoop(traits, ty, h, ctx)
	}
}

// Checks one open type argument against each trait of a bound, by the parameterized impls of its constructor.
func xaTrChkAbsLoop(traits any, ty any, h any, ctx any) any {
	if (traits == nil) {
		return true
	} else if alTruthy(xaSbHasP(alCat("p:", xaTrK2(stringDowncase(alHead(traits)), h)), ctx)) {
		return xaTrChkAbsLoop(alTail(traits), ty, h, ctx)
	} else {
		panic(alCat("Type error: type ", alCat(xaTrTyShow(ty), alCat(" does not implement trait ", alHead(traits)))))
	}
}

// Checks the trait constraints of one constrained generic call made inside a template's abstract check copy: a
// type argument that is one of the template's own type variables must carry every trait the callee requires
// (bounded polymorphism), a concrete one must be a named type implementing each of them, and a structured one
// must have a parameterized impl of each.
func xaTrChkEntail(cps any, tys any, tps any, ctx any, fname any) any {
	if (cps == nil) {
		return true
	} else {
		ty := alHead(tys)
		nm := xaTrTyname(ty)
		_c := func() any {
			if (alTruthy(nm) && alTruthy(xaSbHasP(nm, tps))) {
				return xaTrChkTvTraits(alTail(alHead(cps)), nm, tps)
			} else if (!(nm == nil)) {
				return xaTrChkOneImpl(alTail(alHead(cps)), ty, ctx)
			} else if pairp(ty) {
				return xaTrChkAbsTraits(alTail(alHead(cps)), ty, ctx)
			} else {
				panic(alCat("Type error: type ", alCat(xaTrTyShow(ty), alCat(" cannot instantiate type parameter ", alCat(alHead(alHead(cps)), alCat(" of ", fname))))))
			}
		}()
		return xaTrChkEntail(alTail(cps), alTail(tys), tps, ctx, fname)
	}
}

// Rewrites a call of a constrained generic to its monomorphized instance, queueing the instance. Inside a
// template's abstract check copy the call goes to the callee's own check copy instead, once the bounds of the
// template's type variables are shown to cover the callee's constraints; no instance is queued from there.
func xaTrRwGeneric(hn any, args any, tys any, tps any, ctx any, st any) any {
	return xaTrmpRwGeneric(hn, args, tys, tps, ctx, st)
}

// Tests whether a substituted type still mentions an unbound type parameter, making it unusable.
func xaTrTyOpenP(ty any, tpset any) any {
	return xaTrTyOpenLoop([]any{ty}, tpset)
}

// Explicit-stack scan for leftover type parameters inside a substituted type expression.
func xaTrTyOpenLoop(stk any, tpset any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if (x == nil) {
			return xaTrTyOpenLoop(rem, tpset)
		} else if symbolp(x) {
			if alTruthy(xaSbHasP(stringDowncase(alStr(x)), tpset)) {
				return true
			} else {
				return xaTrTyOpenLoop(rem, tpset)
			}
		} else if pairp(x) {
			return xaTrTyOpenLoop(alCons(alHead(x), alCons(alTail(x), rem)), tpset)
		} else {
			return xaTrTyOpenLoop(rem, tpset)
		}
	}
}

// Rewrites one call form, resolving trait methods and constrained generics by their argument types.
func xaTrRwCall(hn any, e any, env any, tps any, ctx any, st any) any {
	r := xaTrmpRwCallArgs(hn, alTail(e), env, tps, ctx, st)
	if alTruthy(xaTrEnvHasP(hn, env)) {
		return []any{alCons(alHead(e), nth(0, r)), nil, nth(2, r)}
	} else if alTruthy(xaSbHasP(alCat("f:", hn), ctx)) {
		return xaTrdynNullWrap(hn, r, e, env, tps, ctx)
	} else if alTruthy(xaSbHasP(alCat("m:", hn), ctx)) {
		return xaTrRwMethod(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
	} else if alTruthy(xaSbHasP(alCat("g:", hn), ctx)) {
		return xaTrRwGeneric(hn, nth(0, r), nth(1, r), tps, ctx, nth(2, r))
	} else if (stringFind(hn, "__xat__chk", 0) >= 0) {
		panic(alCat("Trait error: forbidden internal compiler name ", alCat(hn, ": a template check copy is never callable")))
	} else {
		return xaTrdynNullWrap(hn, r, e, env, tps, ctx)
	}
}

// Rewrites a `lambda`, binding its parameters before walking the body. Inside a specialization the parameter and
// return annotations are instantiated at the concrete types.
func xaTrRwLambda(hd any, args any, env any, tps any, ctx any, st any) any {
	lh := xaParseLambdaHdr(args)
	sub := xaTrSubOf(tps)
	lps := xaTrSubstPlist(nth(0, lh), sub)
	lret := func() any { if (sub == nil) { return nth(3, lh) }; return xaTratSubstSub(nth(3, lh), sub) }()
	benv := xaTrParamsEnv(lps, env)
	r := xaTrRwBody(
		nth(4, lh),
		benv,
		xaTrmpWantPut(tps, func() any { if alTruthy(nth(2, lh)) { return lret }; return nil }()),
		ctx,
		st,
		nil,
	)
	pfx := func() any { if alTruthy(nth(2, lh)) { return []any{hd, lps, alSym("->"), lret} }; return []any{hd, lps} }()
	return []any{xaAppendFast(pfx, nth(0, r)), nil, nth(2, r)}
}

// Positional value types produced by a `bind`/`mv-let` producer type (`(values T1 T2 ...)` -> `(T1 T2 ...)`,
// any other concrete type -> `(T)`, nil -> nil), expanding top-level aliases when needed.
func xaTrValuesTys(pty any, tps any, ctx any) any {
	if (pty == nil) {
		return nil
	} else {
		et := func() any {
			if (pairp(pty) && symbolp(alHead(pty)) && alEqual(stringDowncase(alStr(alHead(pty))), "values")) {
				return pty
			} else if (xaAvlGet(" ?ta", ctx) == nil) {
				return pty
			} else {
				return xaTrExpTy(
					pty,
					func() any { if (tps == nil) { return nil }; return xaAvlKeysStk([]any{tps}, nil) }(),
					ctx,
				)
			}
		}()
		if (pairp(et) &&
			alTruthy(xaProperListP(et)) &&
			symbolp(alHead(et)) &&
			alEqual(stringDowncase(alStr(alHead(et))), "values")) {
			return alTail(et)
		} else {
			return []any{et}
		}
	}
}

// Binds `bind`/`mv-let` parameters into `env`, keeping explicit `(x T)` annotations and filling bare binders
// from the producer's positional `(values T1 T2 ...)` types `ptys`.
func xaTrBindParamsEnv(ps any, ptys any, env any) any {
	if (pairp(ps) == nil) {
		return env
	} else {
		p := alHead(ps)
		nm := func() any {
			if symbolp(p) {
				return xaTrChkLocal(stringDowncase(alStr(p)))
			} else if (pairp(p) && symbolp(alHead(p))) {
				return xaTrChkLocal(stringDowncase(alStr(alHead(p))))
			} else {
				return nil
			}
		}()
		pty := func() any { if pairp(ptys) { return alHead(ptys) }; return nil }()
		ty := func() any { if (pairp(p) && pairp(alTail(p))) { return nth(1, p) }; return pty }()
		return xaTrBindParamsEnv(
			alTail(ps),
			func() any { if pairp(ptys) { return alTail(ptys) }; return nil }(),
			func() any { if (nm == nil) { return env }; return xaAvlPut(nm, ty, env) }(),
		)
	}
}

// Rewrites `bind` / `mv-let`: the producer under the enclosing scope, the body with every bare or typed `(x T)`
// binder in scope (declared type or positional type from `(values ...)`), taking the body's type.
func xaTrRwBind(hd any, args any, e any, env any, tps any, ctx any, st any) any {
	if ((pairp(args) && pairp(alTail(args))) == nil) {
		return []any{e, nil, st}
	} else {
		bnds := xaTrSubstPlist(alHead(args), xaTrSubOf(tps))
		rp := xaTrRwExpr(nth(1, args), env, xaTrmpWantPut(tps, xaTrmpValuesWant(bnds)), ctx, st)
		ptys := xaTrValuesTys(nth(1, rp), tps, ctx)
		benv := func() any { if alTruthy(xaProperListP(bnds)) { return xaTrBindParamsEnv(bnds, ptys, env) }; return xaTrPatEnv([]any{bnds}, env) }()
		r := xaTrRwBody(alTail(alTail(args)), benv, tps, ctx, nth(2, rp), nil)
		return []any{alCons(hd, alCons(bnds, alCons(nth(0, rp), nth(0, r)))), nth(1, r), nth(2, r)}
	}
}

// Rewrites `__xa_uniq`, instantiating its quoted type annotation inside a specialization or normalizing any
// associated-type projection it carries, and failing closed if an unresolved projection remains.
func xaTrRwUniq(hd any, args any, env any, tps any, ctx any, st any) any {
	if alTruthy(xaMtyMarkerSpec(args)) {
		return xaTrRwMtyMarker(hd, args, env, tps, ctx, st)
	} else {
		return xaTrRwUniqAnn(hd, args, env, tps, ctx, st)
	}
}

// Rewrites a Wave-T18 pattern marker: the quoted spec gets the specialization's substitution (types inside type
// patterns), the wrapped code is rewritten, and the local inferencer learns the binder's type from the spec.
func xaTrRwMtyMarker(hd any, args any, env any, tps any, ctx any, st any) any {
	spec := xaMtyMarkerSpec(args)
	sub := xaTrSubOf(tps)
	nspec := func() any { if alTruthy(sub) { return xaTratSubstSub(spec, sub) }; return spec }()
	r := xaTrRwExpr(nth(1, args), env, xaTrmpWantClear(tps), ctx, st)
	return []any{
		[]any{hd, nil, nth(0, r), nil, []any{alSym("quote"), nspec}},
		xaTrMtyTy(nspec, nth(1, r), env),
		nth(2, r),
	}
}

// Raw type the local inferencer gives a marker: a type pattern's type (the wrapped type for `any`), the
// non-`nil` part for `__xa_nn`, a single static descriptor's type for `__xa_msrc`, else the wrapped type.
func xaTrMtyTy(spec any, ity any, env any) any {
	hd := alStr(alHead(spec))
	if alEqual(hd, "__xa_mty") {
		return xaTrMtyClip(spec, ity)
	} else if alEqual(hd, "__xa_nn") {
		if alEqual(xaMpatHn(ity), "?") {
			return nth(1, ity)
		} else {
			return ity
		}
	} else if alEqual(hd, "__xa_msrc") {
		if (pairp(alTail(spec)) && (alTail(alTail(spec)) == nil)) {
			return xaTrSdxTy(nth(1, spec), env)
		} else {
			return nil
		}
	} else if alEqual(hd, "__xa_many") {
		return nil
	} else {
		return ity
	}
}

// Raw type of a static descriptor (a variable, a type-pattern marker or a record field marker), else nil: the
// marker path down to the root variable is collected, then applied innermost first.
func xaTrSdxTy(sdx any, env any) any {
	return xaTrSdxPath(sdx, nil, env)
}

// Collects the marker path of a descriptor (innermost step first) and types its root.
func xaTrSdxPath(sdx any, ops any, env any) any {
	spec := func() any { if (pairp(sdx) && alEqual(alHead(sdx), alSym("__xa_uniq"))) { return xaMtyMarkerSpec(alTail(sdx)) }; return nil }()
	if (symbolp(sdx) && (!(sdx == nil))) {
		return xaTrSdxApply(ops, xaTrEnvTy(alStr(sdx), env))
	} else if (spec == nil) {
		return nil
	} else if alEqual(alStr(alHead(spec)), "__xa_mty") {
		return xaTrSdxPath(nth(2, sdx), alCons(spec, ops), env)
	} else if alEqual(alStr(alHead(spec)), "__xa_mfld") {
		return xaTrSdxPath(nth(1, spec), alCons(spec, ops), env)
	} else {
		return nil
	}
}

// Applies collected descriptor steps to a root type.
func xaTrSdxApply(ops any, ty any) any {
	if (ops == nil) {
		return ty
	} else if alEqual(alStr(alHead(alHead(ops))), "__xa_mty") {
		return xaTrSdxApply(alTail(ops), xaTrMtyClip(alHead(ops), ty))
	} else {
		return xaTrSdxApply(
			alTail(ops),
			xaTrFieldTy(ty, alStr(nth(2, alHead(ops))), alStr(nth(3, alHead(ops)))),
		)
	}
}

// Raw type of a type-pattern marker over a value of raw type `ity`: the pattern's type, or for `any` (a binder arm)
// `ity` without its `?` once an earlier unguarded arm matched `nil`.
func xaTrMtyClip(spec any, ity any) any {
	if ((symbolp(nth(1, spec)) && alEqual(stringDowncase(alStr(nth(1, spec))), "any")) == nil) {
		return nth(1, spec)
	} else if (alEqual(xaMpatHn(ity), "?") && alTruthy(xaMpatMemberEqualP([]any{"nil"}, nth(2, spec)))) {
		return nth(1, ity)
	} else {
		return ity
	}
}

// Raw type of field `k` (mode "req" / "opt" / "dflt") of a raw record or map type, else nil.
func xaTrFieldTy(ty any, k any, mode any) any {
	if alTruthy(xaRecTypeP(ty)) {
		f := assoc(k, xaRecPFields(xaRecParse(ty)))
		if (f == nil) {
			return nil
		} else if (alEqual(mode, "opt") && (nth(1, f) == nil)) {
			return []any{alSym("?"), nth(2, f)}
		} else {
			return nth(2, f)
		}
	} else if (alEqual(xaMpatHn(ty), "map") && alEqual(xaListLen(ty), 3)) {
		if alEqual(mode, "opt") {
			return []any{alSym("?"), nth(2, ty)}
		} else {
			return nth(2, ty)
		}
	} else {
		return nil
	}
}

// Rewrites `__xa_uniq` with a quoted type annotation (see `xa-tr-rw-uniq`).
func xaTrRwUniqAnn(hd any, args any, env any, tps any, ctx any, st any) any {
	q0 := xaNthSafe(2, args)
	qq := (pairp(q0) && symbolp(alHead(q0)) && alEqual(alStr(alHead(q0)), "quote") && pairp(alTail(q0)))
	sub := xaTrSubOf(tps)
	qt := func() any { if alTruthy(qq) { return func() any { if alTruthy(sub) { return xaTratSubstSub(nth(1, q0), sub) }; return xaTratFixTy(nth(1, q0), tps, ctx) }() }; return nil }()
	_up := func() any { if (alTruthy(qq) && alTruthy(xaTratHasProjP(qt, ctx))) { return func() any { panic(alCat("Type error: cannot resolve associated type projection ", formatSexp(qt))) }() }; return true }()
	r := xaTrmpRwArgsW(
		args,
		[]any{nil, func() any { if alTruthy(qq) { return xaTratFixTy(qt, tps, ctx) }; return nil }()},
		nil,
		nil,
		env,
		xaTrmpWantClear(tps),
		ctx,
		st,
		nil,
		nil,
	)
	chg := alAnd(
		qq,
		func() any {
			return alOr(sub, func() any { return xaTratHasProjP(nth(1, q0), ctx) })
		},
	)
	q := func() any { if alTruthy(chg) { return []any{alSym("quote"), qt} }; return q0 }()
	ra := nth(0, r)
	na := func() any { if alTruthy(chg) { return alCons(alHead(ra), alCons(nth(1, ra), alCons(q, alTail(alTail(alTail(ra)))))) }; return ra }()
	return []any{
		alCons(hd, na),
		func() any { if alTruthy(qq) { return nth(1, q) }; return xaNthSafe(1, nth(1, r)) }(),
		nth(2, r),
	}
}

// Rewrites one compound form, dispatching the binding forms before ordinary calls.
func xaTrRwForm(hd any, hn any, args any, e any, env any, tps any, ctx any, st any) any {
	if alTruthy(xaStrIn(hn, "quote", "__xa_vec_lit")) {
		return []any{
			e,
			func() any { if alEqual(hn, "quote") { return xaTrQuoteTy(args) }; return alSym("vec") }(),
			st,
		}
	} else if alTruthy(xaStrIn(hn, "let", "let*", "par-let")) {
		seq := alEqual(hn, "let*")
		rb := xaTrRwBnds(alHead(args), env, env, seq, xaTrmpWantClear(tps), ctx, st, nil)
		r := xaTrRwBody(alTail(args), nth(1, rb), tps, ctx, nth(2, rb), nil)
		return []any{alCons(hd, alCons(nth(0, rb), nth(0, r))), nth(1, r), nth(2, r)}
	} else if alEqual(hn, "lambda") {
		return xaTrRwLambda(hd, args, env, tps, ctx, st)
	} else if alTruthy(xaStrIn(hn, "mv-let", "bind")) {
		return xaTrRwBind(hd, args, e, env, tps, ctx, st)
	} else if alEqual(hn, "if") {
		r := xaTrmpRwIfArgs(args, env, tps, ctx, st)
		return []any{
			alCons(hd, nth(0, r)),
			func() any { if alEqual(xaListLen(args), 3) { return xaTrJoinTy(nth(1, nth(1, r)), nth(2, nth(1, r))) }; return nil }(),
			nth(2, r),
		}
	} else if alEqual(hn, "cond") {
		r := xaTrRwCls(args, env, tps, ctx, st, nil, nil, true)
		return []any{alCons(hd, nth(0, r)), nth(1, r), nth(2, r)}
	} else if alEqual(hn, "case") {
		rk := xaTrRwExpr(alHead(args), env, xaTrmpWantClear(tps), ctx, st)
		r := xaTrRwCaseCls(alTail(args), xaTrCaseTagVar(alHead(args)), env, tps, ctx, nth(2, rk), nil)
		return []any{alCons(hd, alCons(nth(0, rk), nth(0, r))), nil, nth(1, r)}
	} else if alEqual(hn, "match") {
		rk := xaTrRwExpr(alHead(args), env, xaTrmpWantClear(tps), ctx, st)
		r := xaTrRwMatchCls(alTail(args), env, tps, ctx, nth(2, rk), nil)
		return []any{alCons(hd, alCons(nth(0, rk), nth(0, r))), nil, nth(1, r)}
	} else if alEqual(hn, "recv-match") {
		r := xaTrRwMatchCls(args, env, tps, ctx, st, nil)
		return []any{alCons(hd, nth(0, r)), nil, nth(1, r)}
	} else if alTruthy(xaStrIn(hn, "progn", "with-arena", "catch-return")) {
		r := xaTrRwBody(args, env, tps, ctx, st, nil)
		return []any{alCons(hd, nth(0, r)), nth(1, r), nth(2, r)}
	} else if (alEqual(hn, "__xa_uniq") && alTruthy(xaTrdynMspec(args))) {
		return xaTrdynRwMarker(hd, args, st)
	} else if alEqual(hn, "__xa_uniq") {
		return xaTrRwUniq(hd, args, env, tps, ctx, st)
	} else if (alEqual(hn, "pack-dyn") && alTruthy(xaTrdynPackFormP(alCons(hd, args)))) {
		return xaTrdynRwPack(args, env, tps, ctx, st)
	} else {
		return xaTrRwCall(hn, e, env, tps, ctx, st)
	}
}

// Receiver type of an integer literal during trait dispatch, matching `xa-typ-int-lit-type` exactly: a 61-bit
// fixnum is `i64`; a BigInt literal still inside the signed 64-bit window stays unknown, because the
// `allowbig` codegen path legitimately takes one where an `i64` is declared; anything wider is the exact
// `int`, so `(sq 1000000000000000000000000)` dispatches to `(impl (Dbl int) ...)` instead of failing to infer
// a receiver at all.
func xaTrLitTy(e any) any {
	if alTruthy(xaFixnumFits(e)) {
		return alSym("i64")
	} else if ((e >= -9223372036854775808) && (e <= 9223372036854775807)) {
		return nil
	} else {
		return alSym("int")
	}
}

// Rewrites one expression, returning `(rewritten-form inferred-type state)`.
func xaTrRwExpr(e any, env any, tps any, ctx any, st any) any {
	if (e == nil) {
		return []any{e, nil, st}
	} else if stringp(e) {
		return []any{e, alSym("str"), st}
	} else if f64p(e) {
		return []any{e, alSym("f64"), st}
	} else if numberp(e) {
		return []any{e, xaTrLitTy(e), st}
	} else if symbolp(e) {
		s := stringDowncase(alStr(e))
		if (alTruthy(xaSbHasP(alCat("m:", s), ctx)) && (xaTrEnvHasP(s, env) == nil)) {
			panic(alCat("Unbound variable: ", s))
		} else {
			return []any{
				e,
				func() any { if alEqual(s, "t") { return alSym("bool") }; return xaTrEnvTy(s, env) }(),
				st,
			}
		}
	} else if (pairp(e) == nil) {
		return []any{e, nil, st}
	} else if (symbolp(alHead(e)) == nil) {
		r := xaTrRwArgs(e, env, tps, ctx, st, nil, nil)
		return []any{nth(0, r), nil, nth(2, r)}
	} else {
		return xaTrRwForm(alHead(e), stringDowncase(alStr(alHead(e))), alTail(e), e, env, tps, ctx, st)
	}
}

// Validates a `(a Trait ...)` constraint list and returns its trait names.
func xaTrCnames(xs any, fname any, nm any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) && symbolp(alHead(xs)) && ((alHead(xs) == nil) == nil)) {
		return xaTrCnames(alTail(xs), fname, nm, alCons(alStr(alHead(xs)), acc))
	} else {
		panic(alCat("Type error: invalid trait constraint on type parameter ", alCat(nm, alCat(" of ", fname))))
	}
}

// Collects the trait-constrained type parameters of one `def` header in declaration order.
func xaTrHdrCparams(ps any, fname any, acc any) any {
	if ((pairp(ps) == nil) || alTruthy(xaTrmpKwP(alHead(ps)))) {
		return reverse(acc)
	} else if pairp(alHead(ps)) {
		return xaTrHdrCparams(
			alTail(ps),
			fname,
			alCons(alCons(stringDowncase(alStr(alHead(alHead(ps)))), xaTrCnames(alTail(alHead(ps)), fname, alStr(alHead(alHead(ps))), nil)), acc),
		)
	} else {
		return xaTrHdrCparams(alTail(ps), fname, acc)
	}
}

// Fails closed when a constraint names a trait the program never declared.
func xaTrChkTraits(traits any, nm any, fname any, ctx any) any {
	if (traits == nil) {
		return true
	} else if alTruthy(xaSbHasP(alCat("t:", stringDowncase(alHead(traits))), ctx)) {
		return xaTrChkTraits(alTail(traits), nm, fname, ctx)
	} else {
		panic(alCat("Type error: unknown trait ", alCat(alHead(traits), alCat(" in constraint on type parameter ", alCat(nm, alCat(" of ", fname))))))
	}
}

// Validates every constraint of one constrained generic header.
func xaTrChkCparams(cps any, fname any, ctx any) any {
	if (cps == nil) {
		return true
	} else {
		_c := xaTrChkTraits(alTail(alHead(cps)), alHead(alHead(cps)), fname, ctx)
		return xaTrChkCparams(alTail(cps), fname, ctx)
	}
}

// Bounds of one constrained type parameter with the transitive supertraits of each declared bound appended, so
// a `(a Ord)` parameter of a generic whose trait declares `:super (Eq a)` also carries `Eq`: its body may call
// a supertrait method on `a` directly and pass `a` on to a generic constrained by the supertrait alone.
func xaTrCloseBounds(traits any, ctx any) any {
	return xaTrCloseBoundsLoop(traits, ctx, reverse(traits))
}

// Appends the supertrait closure of each declared bound onto the reversed bound list.
func xaTrCloseBoundsLoop(todo any, ctx any, acc any) any {
	if (todo == nil) {
		return reverse(acc)
	} else {
		return xaTrCloseBoundsLoop(
			alTail(todo),
			ctx,
			xaTrPushSupers(xaTrAllSupers(stringDowncase(alHead(todo)), ctx), ctx, acc),
		)
	}
}

// Pushes one supertrait closure onto a reversed bound list, skipping the traits it already names.
func xaTrPushSupers(ss any, ctx any, acc any) any {
	if (ss == nil) {
		return acc
	} else {
		return xaTrPushSupers(
			alTail(ss),
			ctx,
			func() any { if alTruthy(xaTrEffMemberP(alHead(ss), xaTrLowList(acc, nil))) { return acc }; return alCons(xaTrTraitDisp(alHead(ss), ctx), acc) }(),
		)
	}
}

// Closes the bounds of every constrained type parameter of one generic header under supertraits.
func xaTrCpsWithSupers(cps any, ctx any, acc any) any {
	if (cps == nil) {
		return reverse(acc)
	} else {
		return xaTrCpsWithSupers(
			alTail(cps),
			ctx,
			alCons(alCons(alHead(alHead(cps)), xaTrCloseBounds(alTail(alHead(cps)), ctx)), acc),
		)
	}
}

// Records one definition as either a constrained generic template or a plain callable signature. Slot 11 keeps
// the header's effect parameters, which `xa-parse-fn-hdr` reports apart from the type parameters of slot 10 and
// which every specialization must re-declare for its own `!e` capability spec to parse. A method template of a
// parameterized impl is always recorded as a template, even when the impl constrains none of its type
// parameters, so one worklist monomorphizes constrained and unconstrained blanket impls alike.
func xaTrAddSig(f any, ctx any) any {
	hdr := nth(1, f)
	hi := xaParseFnHdr(hdr, "Function error")
	fname := nth(0, hi)
	alltp := nth(2, hi)
	eps := nth(3, hi)
	tpset := xaStrListToAvl(alltp, nil)
	cps0 := func() any { if pairp(hdr) { return xaTrHdrCparams(alTail(hdr), fname, nil) }; return nil }()
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	ret := func() any { if alTruthy(nth(0, sig)) { return nth(1, sig) }; return nil }()
	_c := xaTrChkCparams(cps0, fname, ctx)
	_sh := xaTrefChkShorthand(cps0, fname, ctx)
	gc := func() any {
		if (alTruthy(xaTrBimplNameP(fname)) &&
			(alAnd(pairp(hdr), func() any { return xaTrmpSplitWhere(alTail(hdr)) }) == nil)) {
			return []any{cps0, nil, nil}
		} else {
			return xaTrmpGenericCons(hdr, fname, alltp, cps0, nth(2, f), ret, ctx)
		}
	}()
	cps1 := alHead(gc)
	if ((cps1 == nil) && (xaTrBimplNameP(fname) == nil)) {
		return xaAvlPut(
			alCat("f:", fname),
			[]any{
				nth(2, f),
				func() any { if alTruthy(xaTrTyOpenP(ret, tpset)) { return nil }; return ret }(),
				tpset,
				ret,
			},
			ctx,
		)
	} else {
		return xaAvlPut(
			alCat("g:", fname),
			[]any{
				alHead(f),
				hdr,
				nth(2, f),
				nth(0, sig),
				nth(1, sig),
				nth(2, sig),
				nth(3, sig),
				nth(4, sig),
				xaTrCpsWithSupers(cps1, ctx, nil),
				tpset,
				alltp,
				eps,
				nth(1, gc),
				nth(2, gc),
				xaTrefHdrEcons(hdr, eps, fname, ctx),
			},
			ctx,
		)
	}
}

// Collects every definition signature of the expanded program before monomorphization runs, reading a definition
// left wrapped by module flattening through its `__xa_mod_top` wrapper, and records macro and FFI import names
// (`x:`) so no trait method can take one.
func xaTrCollectSigs(forms any, ctx any) any {
	if (forms == nil) {
		return ctx
	} else {
		f0 := alHead(forms)
		f := func() any {
			if (pairp(f0) &&
				alEqual(alHead(f0), alSym("__xa_mod_top")) &&
				pairp(alTail(f0)) &&
				pairp(alTail(alTail(f0)))) {
				return nth(2, f0)
			} else {
				return f0
			}
		}()
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if (alTruthy(xaStrIn(hn, "defun", "defun-local", "def", "def-")) &&
			pairp(alTail(f)) &&
			pairp(alTail(alTail(f)))) {
			return xaTrCollectSigs(alTail(forms), xaTrAddSig(f, ctx))
		} else if (alTruthy(xaStrIn(hn, "defmacro", "extern-c")) &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			(!(nth(1, f) == nil))) {
			return xaTrCollectSigs(
				alTail(forms),
				xaAvlPut(alCat("x:", stringDowncase(alStr(nth(1, f)))), true, ctx),
			)
		} else {
			return xaTrCollectSigs(alTail(forms), ctx)
		}
	}
}

// Lowercase names of the top-level `defmacro` forms of a program.
func xaTrMacroNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		pairp(alTail(alHead(forms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(forms)))), "defmacro") &&
		symbolp(nth(1, alHead(forms))) &&
		(!(nth(1, alHead(forms)) == nil))) {
		return xaTrMacroNames(alTail(forms), xaAvlPut(stringDowncase(alStr(nth(1, alHead(forms)))), true, acc))
	} else {
		return xaTrMacroNames(alTail(forms), acc)
	}
}

// First `(method . trait)` of the top-level `trait` forms (and of the `__xa_trait_meta` records seeded from sibling
// interfaces) whose method name is a user macro, or nil.
func xaTrMacroHit(forms any, mset any) any {
	if (forms == nil) {
		return nil
	} else if (pairp(alHead(forms)) && symbolp(alHead(alHead(forms))) && pairp(alTail(alHead(forms)))) {
		f := alHead(forms)
		hn := stringDowncase(alStr(alHead(f)))
		hit := func() any {
			if (alEqual(hn, "trait") && pairp(nth(1, f)) && symbolp(alHead(nth(1, f)))) {
				return xaTrMacroHitMs(alTail(alTail(f)), stringDowncase(alStr(alHead(nth(1, f)))), mset, nil)
			} else if (alTruthy(xaStrIn(hn, "__xa_trait_meta", "__xa_trait_meta2")) &&
				pairp(alTail(alTail(alTail(alTail(f))))) &&
				stringp(nth(1, f))) {
				return xaTrMacroHitMs(xaAppendFast(nth(4, f), xaNthSafe(6, f)), nth(1, f), mset, true)
			} else {
				return nil
			}
		}()
		if (hit == nil) {
			return xaTrMacroHit(alTail(forms), mset)
		} else {
			return hit
		}
	} else {
		return xaTrMacroHit(alTail(forms), mset)
	}
}

// First method of one trait's method list (source signatures, or metadata tuples when `meta`) named like a macro.
func xaTrMacroHitMs(ms any, tlow any, mset any, meta any) any {
	if (pairp(ms) == nil) {
		return nil
	} else {
		m := alHead(ms)
		nm := func() any {
			if (alTruthy(meta) && pairp(m) && stringp(alHead(m))) {
				return stringDowncase(alHead(m))
			} else if ((meta == nil) && alTruthy(xaTrmpAssocEntryP(m)) && pairp(alTail(m)) && symbolp(nth(1, m))) {
				return stringDowncase(alStr(nth(1, m)))
			} else if ((meta == nil) && pairp(m) && symbolp(alHead(m)) && (!(alHead(m) == nil))) {
				return stringDowncase(alStr(alHead(m)))
			} else {
				return nil
			}
		}()
		if (alTruthy(nm) && alTruthy(xaSbHasP(nm, mset))) {
			return alCons(nm, tlow)
		} else {
			return xaTrMacroHitMs(alTail(ms), tlow, mset, meta)
		}
	}
}

// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is in `mset`.
func xaTrChkMacroSet(forms any, ifm any, mset any) any {
	if (mset == nil) {
		return true
	} else {
		hit := xaTrMacroHit(
			func() any { if (ifm == nil) { return forms }; return xaAppendFast(forms, ifm) }(),
			mset,
		)
		if (hit == nil) {
			return true
		} else {
			panic(alCat("Trait error: method ", alCat(alHead(hit), alCat(" of trait ", alCat(alTail(hit), alCat(" collides with the definition of ", alCat(alHead(hit), " in this unit")))))))
		}
	}
}

// Rejects a trait method named like a user macro before user macros are expanded and stripped: the macro would
// silently rewrite every call of the method (and, through a seeded trait, a sibling unit's method) into its
// expansion. Runs on the forms `xa-expand-user-macros-if` receives, with the sibling interface's metadata.
func xaTrChkMacroCollide(forms any, ifm any) any {
	return xaTrChkMacroSet(forms, ifm, xaTrMacroNames(forms, nil))
}

// Rejects any top-level `trait` in `forms` or seeded `__xa_trait_meta` in `ifm` whose method name is bound by an
// unqualified top-level `(import ...)` in `unqual` (`name -> (mod . "mod/name")`).
func xaTrChkUnqualImports(forms any, ifm any, unqual any) any {
	if (unqual == nil) {
		return true
	} else {
		hit := xaTrMacroHit(
			func() any { if (ifm == nil) { return forms }; return xaAppendFast(forms, ifm) }(),
			unqual,
		)
		if (hit == nil) {
			return true
		} else {
			uhit := xaAvlGet(alHead(hit), unqual)
			qn := func() any { if (uhit == nil) { return alHead(hit) }; return alTail(alTail(uhit)) }()
			panic(alCat("Trait error: method ", alCat(alHead(hit), alCat(" of trait ", alCat(alTail(hit), alCat(" collides with imported ", alCat(qn, " in this unit")))))))
		}
	}
}

// Fails closed when a trait method takes the name of a definition, macro or FFI import of this unit (generated
// struct and ADT helpers included), or a builtin, module-qualified or reserved name. A trait seeded from a
// sibling unit's interface is checked as well: calls resolve by head name, so such a method would silently
// capture every call of the existing function in this unit, a private `def-` helper or a builtin alike.
func xaTrChkCollisions(ks any, ctx any) any {
	if (ks == nil) {
		return true
	} else if ((alLen(alHead(ks)) > 2) && alEqual(alSub(alHead(ks), 0, 2), "m:")) {
		nm := alSub(alHead(ks), 2, alLen(alHead(ks)))
		tlow := alTail(xaAvlGet(alHead(ks), ctx))
		if ((xaTrQualNameOkP(nm) == nil) ||
			alTruthy(xaTrReservedNameP(nm)) ||
			alTruthy(xaTrBuiltinNameP(xaTrBaseName(nm)))) {
			panic(alCat("Trait error: invalid method name ", alCat(nm, alCat(" in trait ", tlow))))
		} else if (alTruthy(xaSbHasP(alCat("f:", nm), ctx)) ||
			alTruthy(xaSbHasP(alCat("g:", nm), ctx)) ||
			alTruthy(xaSbHasP(alCat("x:", nm), ctx))) {
			panic(alCat("Trait error: method ", alCat(nm, alCat(" of trait ", alCat(tlow, alCat(" collides with the definition of ", alCat(nm, " in this unit")))))))
		} else {
			return xaTrChkCollisions(alTail(ks), ctx)
		}
	} else {
		return xaTrChkCollisions(alTail(ks), ctx)
	}
}

// Splits a declared return spec into `(type . refinement-predicate)`: a two-element `(T pred)` whose predicate
// mentions `result` or starts with a comparison or type predicate (the shapes `xa-split-ret-refinement-tp` reads as
// refinements) yields its predicate; any other spec yields `(spec . nil)`.
func xaTrSplitRet(rawret any) any {
	if (pairp(rawret) &&
		alTruthy(xaProperListP(rawret)) &&
		pairp(alTail(rawret)) &&
		(alTail(alTail(rawret)) == nil) &&
		pairp(nth(1, rawret)) &&
		symbolp(alHead(rawret)) &&
		(!(alHead(rawret) == nil)) &&
		(xaStrIn(stringDowncase(alStr(alHead(rawret))), "values", "fn", "struct", "?", "tuple") == nil) &&
		(alTruthy(xaRetMentionsResultP(nth(1, rawret))) || alTruthy(xaRetPredHeadP(nth(1, rawret))))) {
		return alCons(alHead(rawret), nth(1, rawret))
	} else {
		return alCons(rawret, nil)
	}
}

// Rewrites the refinement predicate of every `(x T pred)` parameter under the parameter environment, so a trait
// call inside an inline refinement resolves like one in the body.
func xaTrRwPrefs(ps any, env any, tps any, ctx any, st any, acc any) any {
	if (pairp(ps) == nil) {
		return []any{reverse(acc), st}
	} else {
		p := alHead(ps)
		if (pairp(p) && alTruthy(xaProperListP(p)) && pairp(alTail(p)) && pairp(alTail(alTail(p)))) {
			r := xaTrRwExpr(nth(2, p), env, tps, ctx, st)
			return xaTrRwPrefs(
				alTail(ps),
				env,
				tps,
				ctx,
				nth(2, r),
				alCons(alCons(alHead(p), alCons(nth(1, p), alCons(nth(0, r), alTail(alTail(alTail(p)))))), acc),
			)
		} else {
			return xaTrRwPrefs(alTail(ps), env, tps, ctx, st, alCons(p, acc))
		}
	}
}

// Rewrites the leading `requires` / `ensures` / `decreases` clauses of a definition body, an `ensures` clause seeing
// `result` at the declared return type through `renv`; returns `(clauses remaining-body state)`.
func xaTrRwCtrs(body any, env any, renv any, tps any, ctx any, st any, acc any) any {
	if (pairp(body) &&
		pairp(alHead(body)) &&
		symbolp(alHead(alHead(body))) &&
		(!(alHead(alHead(body)) == nil)) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(body)))), "requires", "ensures", "decreases"))) {
		c := alHead(body)
		r := xaTrRwArgs(
			alTail(c),
			func() any { if alEqual(stringDowncase(alStr(alHead(c))), "ensures") { return renv }; return env }(),
			tps,
			ctx,
			st,
			nil,
			nil,
		)
		return xaTrRwCtrs(
			alTail(body),
			env,
			renv,
			tps,
			ctx,
			nth(2, r),
			alCons(alCons(alHead(c), nth(0, r)), acc),
		)
	} else {
		return []any{reverse(acc), body, st}
	}
}

// Rewrites a definition's signature and body: parameter refinements, the return refinement `rpred` and the leading
// contract clauses (both seeing `result` at the declared return type `rty`), then the body. Returns
// `(params return-predicate body state)`.
func xaTrRwSigBody(ps any, body any, env any, rty any, rpred any, tps any, ctx any, st any) any {
	pr := xaTrRwPrefs(ps, env, tps, ctx, st, nil)
	renv := xaAvlPut("result", rty, env)
	rr := func() any { if (rpred == nil) { return []any{nil, nil, nth(1, pr)} }; return xaTrRwExpr(rpred, renv, tps, ctx, nth(1, pr)) }()
	cr := xaTrRwCtrs(body, env, renv, tps, ctx, nth(2, rr), nil)
	br := xaTrRwBody(
		nth(1, cr),
		env,
		xaTrmpWantPut(tps, xaTratFixTy(rty, tps, ctx)),
		ctx,
		nth(2, cr),
		nil,
	)
	return []any{nth(0, pr), nth(0, rr), xaAppendFast(nth(0, cr), nth(0, br)), nth(2, br)}
}

// Rewrites one ordinary definition under its parameter environment: inline refinements, contracts and body.
func xaTrRwDef(f any, hi any, ctx any, st any) any {
	ps := nth(2, f)
	sig := xaSplitDefunSig(alTail(alTail(alTail(f))))
	spl := func() any { if alTruthy(nth(0, sig)) { return xaTrSplitRet(nth(1, sig)) }; return alCons(nil, nil) }()
	r := xaTrRwSigBody(
		ps,
		nth(4, sig),
		xaTrParamsEnv(ps, nil),
		alHead(spl),
		alTail(spl),
		xaTrmpDefTps(nth(0, hi), xaStrListToAvl(nth(2, hi), nil), ctx),
		ctx,
		st,
	)
	ret := func() any { if (alTail(spl) == nil) { return nth(1, sig) }; return []any{alHead(spl), nth(1, r)} }()
	tail := func() any { if alTruthy(nth(2, sig)) { return alCons(nth(3, sig), nth(2, r)) }; return nth(2, r) }()
	full := func() any { if alTruthy(nth(0, sig)) { return alCons(alSym("->"), alCons(ret, tail)) }; return tail }()
	return []any{alCons(alHead(f), alCons(nth(1, f), alCons(nth(0, r), full))), nth(3, r)}
}

// Builds one monomorphized instance of a constrained generic, rewriting its body at the bound types. The
// specialized header keeps the unconstrained type parameters and every effect parameter of the template, so a
// `!e` capability spec carried over from the template still names a declared effect variable. The body is
// walked with the concrete substitution in `tps`, so its local `let`, `lambda`, `bind` and `__xa_uniq`
// annotations are instantiated as well as its header. An instance of a parameterized impl's method template
// carries its own complete substitution, which binds every type parameter of the template and leaves none
// abstract in the generated helper.
func xaTrMakeSpec(it any, ctx any, st any) any {
	fnlow := nth(0, it)
	g := alTail(xaAvlGet(alCat("g:", fnlow), ctx))
	cps := nth(8, g)
	benv := xaNthSafe(4, it)
	tyenv := xaTrmpSpecEnv(
		func() any { if (benv == nil) { return xaTrBindCps(cps, nth(2, it), nil) }; return xaTrdynUnmarkEnv(nth(10, g), benv) }(),
		ctx,
	)
	rest := func() any { if (benv == nil) { return xaTrFreeTps(nth(10, g), cps, nil) }; return xaTrdynMarkedVars(nth(10, g), benv, nil) }()
	effenv := xaTrefSpecEffenv(xaNthSafe(14, g), xaTrefBangNames(nth(11, g), nil), tyenv, fnlow, ctx)
	gp := xaTrefSpecParts(g, effenv)
	hps := xaAppendFast(xaTrSyms(rest, nil), xaTrEffSyms(xaTrefUndet(nth(11, g), effenv, nil), nil))
	nps := xaTrSubstParams(nth(0, gp), tyenv, nil)
	nhdr := func() any { if (hps == nil) { return alSym(nth(1, it)) }; return alCons(alSym(nth(1, it)), hps) }()
	spl := func() any { if alTruthy(nth(3, g)) { return xaTrSplitRet(nth(1, gp)) }; return alCons(nil, nil) }()
	rty := xaTratSubstSub(alHead(spl), tyenv)
	r := xaTrRwSigBody(
		nps,
		nth(3, gp),
		xaTrParamsEnv(nps, nil),
		rty,
		alTail(spl),
		xaTrmpSpecTps(fnlow, g, tyenv, xaStrListToAvl(rest, nil), ctx),
		ctx,
		[]any{nth(0, st), nth(1, st), nth(3, it)},
	)
	ret := func() any { if (alTail(spl) == nil) { return rty }; return []any{rty, nth(1, r)} }()
	tail := func() any { if (alTruthy(nth(5, g)) && (xaTrefPureSymP(nth(2, gp)) == nil)) { return alCons(nth(2, gp), nth(2, r)) }; return nth(2, r) }()
	full := func() any { if alTruthy(nth(3, g)) { return alCons(alSym("->"), alCons(ret, tail)) }; return tail }()
	st2 := nth(3, r)
	return alCons(alCons(nth(0, g), alCons(nhdr, alCons(nth(0, r), full))), []any{nth(0, st2), nth(1, st2), nth(2, st)})
}

// Lowercase trait bounds of one type parameter of a template, or `t` when the template leaves it unconstrained.
func xaTrBoundsOf(nm any, cps any) any {
	if (cps == nil) {
		return true
	} else if alEqual(nm, alHead(alHead(cps))) {
		return xaTrLowList(alTail(alHead(cps)), nil)
	} else {
		return xaTrBoundsOf(nm, alTail(cps))
	}
}

// Lowercases every name of a list.
func xaTrLowList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaTrLowList(alTail(xs), alCons(stringDowncase(alHead(xs)), acc))
	}
}

// Maps every type parameter of a template to its bounds for the abstract-mode rewriter.
func xaTrAbsTps(alltp any, cps any, acc any) any {
	if (alltp == nil) {
		return acc
	} else {
		return xaTrAbsTps(alTail(alltp), cps, xaAvlPut(alHead(alltp), xaTrBoundsOf(alHead(alltp), cps), acc))
	}
}

// Builds the abstract check copy `<fn>__xat__chk` of a constrained generic template: the template with its type
// variables kept abstract (constraints dropped) and its body rewritten in abstract mode, where a trait call on a
// type variable must be covered by that variable's bounds and becomes a typed stub, and a constrained generic
// call checks its constraints and calls the callee's own check copy. Emitted as a private definition, the copy
// is typechecked and capability-checked like any dead code, so a template is checked even when nothing calls
// it, while the tree shaker drops the copy from the binary; nothing ever calls it.
func xaTrMakeChk(fnlow any, ctx any, st any) any {
	g := alTail(xaAvlGet(alCat("g:", fnlow), ctx))
	alltp := nth(10, g)
	ab := xaTrmpChkTps(fnlow, g, xaAvlPut(" ?abs", true, xaTrAbsTps(alltp, nth(8, g), nil)), ctx)
	tps := alHead(ab)
	hps := xaAppendFast(xaTrSyms(alltp, nil), xaAppendFast(alTail(ab), xaTrEffSyms(nth(11, g), nil)))
	nhdr := alCons(alSym(xaTrChkName(fnlow)), hps)
	ps := xaTrmpFixParams(nth(2, g), tps, ctx, nil)
	ret0 := xaTratFixTy(nth(4, g), tps, ctx)
	spl := func() any { if alTruthy(nth(3, g)) { return xaTrSplitRet(ret0) }; return alCons(nil, nil) }()
	r := xaTrRwSigBody(ps, nth(7, g), xaTrParamsEnv(ps, nil), alHead(spl), alTail(spl), tps, ctx, st)
	ret := func() any { if (alTail(spl) == nil) { return ret0 }; return []any{alHead(spl), nth(1, r)} }()
	tail := func() any { if alTruthy(nth(5, g)) { return alCons(nth(6, g), nth(2, r)) }; return nth(2, r) }()
	full := func() any { if alTruthy(nth(3, g)) { return alCons(alSym("->"), alCons(ret, tail)) }; return tail }()
	return []any{alCons(alSym("defun-local"), alCons(nhdr, alCons(nth(0, r), full))), nth(3, r)}
}

// Drains the specialization worklist, emitting each instance and queueing the ones it reaches.
func xaTrDrain(st any, ctx any, acc any) any {
	if (nth(1, st) == nil) {
		return alCons(reverse(acc), st)
	} else {
		it := alHead(nth(1, st))
		r := xaTrMakeSpec(it, ctx, []any{nth(0, st), alTail(nth(1, st)), nth(2, st)})
		return xaTrDrain(alTail(r), ctx, alCons(alHead(r), acc))
	}
}

// Walks the top level, replacing each constrained generic template by its abstract check copy and rewriting
// every other definition and expression; a form left wrapped by module flattening is rewritten inside its
// `__xa_mod_top` wrapper the same way.
func xaTrRwTop(forms any, ctx any, st any, acc any) any {
	if (forms == nil) {
		return []any{reverse(acc), st}
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) {
			hn := stringDowncase(alStr(alHead(f)))
			if (alTruthy(xaStrIn(hn, "defun", "defun-local", "def", "def-")) && pairp(alTail(alTail(f)))) {
				hi := xaParseFnHdr(nth(1, f), "Function error")
				r := func() any { if alTruthy(xaSbHasP(alCat("g:", nth(0, hi)), ctx)) { return xaTrMakeChk(nth(0, hi), ctx, st) }; return xaTrRwDef(f, hi, ctx, st) }()
				return xaTrRwTop(alTail(forms), ctx, nth(1, r), alCons(nth(0, r), acc))
			} else if alTruthy(xaStrIn(
				hn,
				"export",
				"extern-c",
				"export-c",
				"defmacro",
				"__xa_mod_priv_meta",
				"__xa_type_meta",
				"__xa_struct_meta",
				"__xa_data_meta",
			)) {
				return xaTrRwTop(alTail(forms), ctx, st, alCons(f, acc))
			} else if (alEqual(hn, "__xa_mod_top") && pairp(alTail(alTail(f)))) {
				r := xaTrRwTop1([]any{nth(2, f)}, ctx, st)
				return xaTrRwTop(
					alTail(forms),
					ctx,
					nth(1, r),
					alCons([]any{alSym("__xa_mod_top"), nth(1, f), alHead(nth(0, r))}, acc),
				)
			} else {
				r := xaTrRwExpr(f, nil, nil, ctx, st)
				return xaTrRwTop(alTail(forms), ctx, nth(2, r), alCons(nth(0, r), acc))
			}
		} else {
			return xaTrRwTop(alTail(forms), ctx, st, alCons(f, acc))
		}
	}
}

// Indirection keeping `xa-tr-rw-top` free of non-tail direct self-recursion.
func xaTrRwTop1(forms any, ctx any, st any) any {
	return xaTrRwTop(forms, ctx, st, nil)
}

// Start index of the last `__xat_` marker of a generated name: the split point between `<fn>` and its suffix.
func xaTrLastXat(s any, i any, best any) any {
	j := stringFind(s, "__xat_", i)
	if (j < 0) {
		return best
	} else {
		return xaTrLastXat(s, (j + 1), j)
	}
}

// Lowercase names of the module-qualified definitions the trait passes generated (the specializations and check
// copy of a module's constrained generic): exactly the `__xat_` names containing `/`, since user code can bind
// no `__xat_` name and an impl helper name never contains `/`.
func xaTrGenQualNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f := alHead(forms)
		nm := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				pairp(alTail(f)) &&
				alTruthy(xaStrIn(stringDowncase(alStr(alHead(f))), "defun", "defun-local", "def", "def-"))) {
				return xaTrDefName(f)
			} else {
				return nil
			}
		}()
		return xaTrGenQualNames(
			alTail(forms),
			func() any { if (alTruthy(nm) && alTruthy(xaTrReservedNameP(nm)) && (stringFind(nm, "/", 0) >= 0)) { return alCons(nm, acc) }; return acc }(),
		)
	}
}

// Grants one module authorization slot per generated module-qualified name.
func xaTrAuthCounts(names any, ac any) any {
	if (names == nil) {
		return ac
	} else {
		return xaTrAuthCounts(alTail(names), xaModAcInc(alCat("fn:", alHead(names)), ac))
	}
}

// Gives each generated module-qualified name the privacy of its template: a specialization or check copy of a
// module-private generic stays private to that module.
func xaTrAuthPriv(names any, pm any) any {
	if (names == nil) {
		return pm
	} else {
		nm := alHead(names)
		tm := xaAvlGet(alSub(nm, 0, xaTrLastXat(nm, 0, 0)), pm)
		return xaTrAuthPriv(
			alTail(names),
			func() any { if (tm == nil) { return pm }; return xaAvlPut(nm, alTail(tm), pm) }(),
		)
	}
}

// Carries the owning module of every impl helper Pass A lowered into the module privacy map, under the
// `__xat_own:<helper>` keys the enforcement pass reads. A key of that shape names no symbol a program can
// reference, so it extends the map without changing what it says about any name.
func xaTrOwnPrivs(owners any, pm any) any {
	if (owners == nil) {
		return pm
	} else {
		return xaTrOwnPrivs(
			alTail(owners),
			xaAvlPut(alCat("__xat_own:", alHead(alHead(owners))), alTail(alHead(owners)), pm),
		)
	}
}

// Rewrites the first module privacy record with the generated names authorized and every module impl helper's
// owning module recorded.
func xaTrAuthModLoop(forms any, names any, owners any, done any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if ((done == nil) &&
			pairp(f) &&
			alEqual(alHead(f), alSym("__xa_mod_priv_meta")) &&
			pairp(alTail(f))) {
			return xaTrAuthModLoop(
				alTail(forms),
				names,
				owners,
				true,
				alCons([]any{
					alSym("__xa_mod_priv_meta"),
					xaTrAuthPriv(names, xaTrOwnPrivs(owners, nth(1, f))),
					xaTrAuthCounts(names, xaNthSafe(2, f)),
				}, acc),
			)
		} else {
			return xaTrAuthModLoop(alTail(forms), names, owners, done, alCons(f, acc))
		}
	}
}

// Module flattening authorizes every `mod/name` definition it emits, and the enforcement pass rejects any other
// one as forged. A constrained generic declared inside a `(module ...)` is specialized under its qualified
// name, so the generated names are authorized here, keeping each owned by its module for privacy; the impl
// helpers of a module's `(impl ...)` keep that module's privacy through their recorded owner, and `extra`
// carries the same record for the helpers a module's parameterized impl was monomorphized into.
func xaTrAuthMod(forms any, ctx any, extra any) any {
	names := xaTrGenQualNames(forms, nil)
	owners := xaAppendFast(xaTrOwnKs(xaAvlKeysStk([]any{ctx}, nil), ctx, nil), extra)
	if ((names == nil) && (owners == nil)) {
		return forms
	} else {
		return xaTrAuthModLoop(forms, names, owners, nil, nil)
	}
}

// The owning module of every specialization Pass B built from a module's parameterized impl, read back from
// the `so:` keys of the worklist state. Such a helper is named only when its instance is queued, so its owner
// is carried through the worklist rather than through the trait table.
func xaTrSpecOwnerKs(ks any, seen any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaTrSpecOwnerKs(
			alTail(ks),
			seen,
			func() any { if ((alLen(k) > 3) && alEqual(alSub(k, 0, 3), "so:")) { return alCons(alCons(alSub(k, 3, alLen(k)), alTail(xaAvlGet(k, seen))), acc) }; return acc }(),
		)
	}
}

// Prepends `(nm . own)` to the impl-owner list, plus `((xa-tr-chk-name nm) . own)` for parameterized-impl
// templates (`__xat_bimpl_*`) so their Pass B abstract check copies keep the impl or trait module's privacy.
func xaTrOwnKsCons(nm any, own any, acc any) any {
	acc1 := alCons(alCons(nm, own), acc)
	if alTruthy(xaTrBimplNameP(nm)) {
		return alCons(alCons(xaTrChkName(nm), own), acc1)
	} else {
		return acc1
	}
}

// The impl helpers a module's impl lowered to, each paired with the module that wrote it, read back from the
// `io:` keys of the trait table.
func xaTrOwnKs(ks any, ctx any, acc any) any {
	if (ks == nil) {
		return reverse(acc)
	} else {
		k := alHead(ks)
		return xaTrOwnKs(
			alTail(ks),
			ctx,
			func() any { if ((alLen(k) > 3) && alEqual(alSub(k, 0, 3), "io:")) { return xaTrOwnKsCons(alSub(k, 3, alLen(k)), alTail(xaAvlGet(k, ctx)), acc) }; return acc }(),
		)
	}
}

// Pass B entry point: rejects trait methods that would capture an existing name, then direct dispatch, one
// abstract check copy per template, and every reachable monomorphized instance, appended in order.
func xaTrPassB(forms any, ctx0 any) any {
	return xaTrPassBX(forms, nil, ctx0)
}

// Pass B over `forms` with Wave-T14 templates imported from sibling units (`extra`): their signatures join the
// table, so calls in `forms` instantiate them, but they are neither rewritten nor given a check copy here (the
// defining unit checked them), and only the instances reached from this unit's code are emitted.
func xaTrPassBX(forms00 any, extra any, ctx0 any) any {
	forms := xaTrxuStripTdefs(forms00)
	ctx := xaTrCollectSigs(
		func() any { if (extra == nil) { return forms }; return xaAppendFast(forms, extra) }(),
		xaTrCollectDmetas(forms, ctx0),
	)
	_col := xaTrChkCollisions(xaAvlKeysStk([]any{ctx}, nil), ctx)
	_atc := xaTratChkDefCollisions(xaAvlKeysStk([]any{ctx}, nil), ctx)
	r := xaTrRwTop(forms, ctx, []any{nil, nil, 0}, nil)
	d := xaTrDrain(nth(1, r), ctx, nil)
	seen := nth(0, alTail(d))
	out := xaAppendFast(nth(0, r), xaAppendFast(alHead(d), xaTrdynThunkForms(seen)))
	return xaTrAuthMod(
		func() any { if (extra == nil) { return out }; return xaAppendFast(out, xaTgxChkStubs(out, extra, ctx)) }(),
		ctx,
		xaTrSpecOwnerKs(xaAvlKeysStk([]any{seen}, nil), seen, nil),
	)
}

// Seeds the macro table with a sibling module's `__xa_struct_meta` declaration for separate `.xao` compilation.
func xaMacSeedStructMeta(f any, stbl any) any {
	nstr := nth(1, f)
	nf := nth(2, f)
	ftypes := func() any { if pairp(alTail(alTail(alTail(f)))) { return nth(3, f) }; return nil }()
	ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
	tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	isf64raw := alAnd(alEqual(ntparams, 0), func() any { return xaTypAllF64FieldsP(ftypes) })
	isi64raw := func() any { if alTruthy(isf64raw) { return nil }; return alAnd(alEqual(ntparams, 0), func() any { return xaTypAllI64FieldsP(ftypes) }) }()
	rk := func() any {
		if alTruthy(isf64raw) {
			return alSym("f64")
		} else if alTruthy(isi64raw) {
			return alSym("i64")
		} else {
			return nil
		}
	}()
	st1 := xaAvlPut(alCat("__typ_decl:", nstr), []any{nil, ntparams, tparams}, stbl)
	st2 := func() any { if (rk == nil) { return st1 }; return xaAvlPut(alCat("__struct_raw:", nstr), rk, st1) }()
	return xaAvlPut(nstr, alCons(alSym(alCat("__struct_", nstr)), nf), st2)
}

// Seeds the macro table with a sibling module's `__xa_data_meta` ADT tags and variants for separate `.xao` compilation,
// failing closed when a different type already owns the same tag base (two units must never share a discriminant range).
func xaMacSeedDataMeta(f any, stbl any) any {
	tname := nth(1, f)
	base := nth(2, f)
	owner := xaAvlGet(alCat("__data_base:", alStr(base)), stbl)
	_bchk := func() any { if ((owner == nil) || alEqual(alTail(owner), tname)) { return true }; return func() any { panic(alCat("Data error: ADT tag base ", alCat(alStr(base), alCat(" is shared by ", alCat(alTail(owner), alCat(" and ", tname)))))) }() }()
	vmeta := nth(3, f)
	ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
	tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }()
	rawvars := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	__th_1 := stbl
	__th_2 := xaAvlPut(alCat("__data_base:", alStr(base)), tname, __th_1)
	__th_3 := xaAvlPut(
		alCat("__data_type:", tname),
		[]any{tname, base, vmeta, ntparams, tparams, rawvars},
		__th_2,
	)
	__th_4 := xaAvlPut(alCat("__typ_decl:", tname), []any{true, ntparams, tparams}, __th_3)
	return xaMacDataPutVars(vmeta, tname, base, vmeta, __th_4)
}

// Extracts the generic type-parameter list from either `__xa_struct_meta` or `__xa_data_meta`.
func xaMacMetaTparams(f any) any {
	if alEqual(alHead(f), alSym("__xa_struct_meta")) {
		if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) {
			return nth(6, f)
		} else {
			return nil
		}
	} else if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) {
		return nth(5, f)
	} else {
		return nil
	}
}

// Checks whether a qualified name `mod/base` belongs to a sibling module in `seed-mods` that does NOT export `base`.
func xaMacSeedIsPrivP(nm any, seedMods any) any {
	if (seedMods == nil) {
		return nil
	} else {
		sl := xaModLastSlash(nm, 0, -1)
		if (sl <= 0) {
			return nil
		} else {
			mhit := xaAvlGet(alSub(nm, 0, sl), seedMods)
			if (mhit == nil) {
				return nil
			} else {
				return (xaSbHasP(alSub(nm, (sl + 1), alLen(nm)), nth(0, alTail(mhit))) == nil)
			}
		}
	}
}

// Filters a sibling `__xa_data_meta` variant list to exclude module-private variants before registering `__data_var:` pattern heads.
func xaMacSeedPubVmeta(vmeta any, seedMods any, acc any) any {
	if (vmeta == nil) {
		return reverse(acc)
	} else {
		ent := alHead(vmeta)
		vname := stringDowncase(alHead(ent))
		return xaMacSeedPubVmeta(
			alTail(vmeta),
			seedMods,
			func() any { if alTruthy(xaMacSeedIsPrivP(vname, seedMods)) { return acc }; return alCons(ent, acc) }(),
		)
	}
}

// Registers a sibling `__xa_data_meta` into `stbl` while omitting module-private variants from pattern matching,
// failing closed when a different type already owns the same tag base.
func xaMacSeedDataMetaVis(f any, seedMods any, stbl any) any {
	tname := stringDowncase(nth(1, f))
	base := nth(2, f)
	owner := xaAvlGet(alCat("__data_base:", alStr(base)), stbl)
	_bchk := func() any { if ((owner == nil) || alEqual(alTail(owner), tname)) { return true }; return func() any { panic(alCat("Data error: ADT tag base ", alCat(alStr(base), alCat(" is shared by ", alCat(alTail(owner), alCat(" and ", tname)))))) }() }()
	vmeta := nth(3, f)
	ntparams := func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }()
	tparams := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(f)))))) { return nth(5, f) }; return nil }()
	rawvars := func() any { if pairp(alTail(alTail(alTail(alTail(alTail(alTail(f))))))) { return nth(6, f) }; return nil }()
	pubVmeta := func() any { if (seedMods == nil) { return vmeta }; return xaMacSeedPubVmeta(vmeta, seedMods, nil) }()
	s0 := xaAvlPut(
		alCat("__data_base:", alStr(base)),
		tname,
		xaAvlPut(
			alCat("__data_type:", tname),
			[]any{tname, base, vmeta, ntparams, tparams, rawvars},
			xaAvlPut(alCat("__typ_decl:", tname), []any{true, ntparams, tparams}, stbl),
		),
	)
	return xaMacDataPutVars(pubVmeta, tname, base, vmeta, s0)
}

// Tail-recursive worker for `xa-mac-seed-metas` respecting sibling module export privacy from `seed-mods`.
func xaMacSeedMetasLoop(ms any, seedMods any, stbl any, alltp any) any {
	if (ms == nil) {
		return xaAvlPut("__all_tparams", alltp, stbl)
	} else {
		f := alHead(ms)
		if (pairp(f) && alEqual(alHead(f), alSym("__xa_struct_meta"))) {
			nm := stringDowncase(nth(1, f))
			s1 := func() any {
				if alTruthy(xaMacSeedIsPrivP(nm, seedMods)) {
					return xaAvlPut(
						alCat("__typ_decl:", nm),
						[]any{
							true,
							func() any { if (pairp(alTail(alTail(alTail(alTail(f))))) && numberp(nth(4, f))) { return nth(4, f) }; return 0 }(),
							xaMacMetaTparams(f),
						},
						stbl,
					)
				} else {
					return xaMacSeedStructMeta(f, stbl)
				}
			}()
			return xaMacSeedMetasLoop(alTail(ms), seedMods, s1, xaStrListToAvl(xaMacMetaTparams(f), alltp))
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_data_meta"))) {
			return xaMacSeedMetasLoop(
				alTail(ms),
				seedMods,
				xaMacSeedDataMetaVis(f, seedMods, stbl),
				xaStrListToAvl(xaMacMetaTparams(f), alltp),
			)
		} else if (pairp(f) && alEqual(alHead(f), alSym("__xa_data_base"))) {
			return xaMacSeedMetasLoop(
				alTail(ms),
				seedMods,
				xaAvlPut(alCat("__data_base_pin:", stringDowncase(nth(1, f))), nth(2, f), stbl),
				alltp,
			)
		} else if alTruthy(xaNtMetaFormP(f)) {
			return xaMacSeedMetasLoop(
				alTail(ms),
				seedMods,
				xaAvlPut(alCat("__typ_decl:", nth(1, f)), []any{nil, nth(2, f), nth(3, f)}, stbl),
				xaStrListToAvl(xaNtPlainTps(nth(3, f), nil), alltp),
			)
		} else {
			return xaMacSeedMetasLoop(alTail(ms), seedMods, stbl, alltp)
		}
	}
}

// Populates an initial macro table and `__all_tparams` set from cross-module interface metadata forms. A linker
// `(__xa_data_base "name" base)` pin records the whole-program tag base the unit's own `data name` must take.
func xaMacSeedMetas(ms any, stbl any, alltp any) any {
	return xaNtCollectBases(ms, xaMacSeedMetasLoop(ms, xaModIfmMods(ms, nil), stbl, alltp))
}

// Runs macro expansion seeded with sibling-module `__xa_struct_meta`/`__xa_data_meta`/`__xa_type_meta` interfaces for
// incremental `.xao` builds.
func xaExpandMacrosSeeded(forms0 any, ifm any) any {
	return alHead(xaExpandMacrosSeededX(forms0, ifm, nil, nil, nil, nil))
}

// Seeded expansion returning `(forms . linked)`. With `plan-p` it also plans the unit's Wave-T14 templates
// (`xa-tgx-plan`) and returns the private functions they call, which the unit must compile as linkable symbols;
// the sibling templates `tgen` (`__xa_tgen_meta` records, never part of `ifm`) join Pass B (`xa-tgx-inject`), and the
// `xif-sig` items of `sigs` give Pass B the result types of sibling functions (`xa-trxu-seed-sigs`).
func xaExpandMacrosSeededX(forms0 any, ifm any, tgen any, privmap any, planP any, sigs any) any {
	if ((ifm == nil) && (tgen == nil)) {
		return xaTgxExpandPlain(forms0, privmap, planP)
	} else if ((xaMacTopNeedsP(forms0) == nil) &&
		(xaTaHasAliasP(forms0, ifm) == nil) &&
		(xaTrNeedsP(forms0) == nil) &&
		(xaTrIfmNeedsP(ifm) == nil) &&
		(tgen == nil)) {
		return alCons(xaNtRwForms(forms0, xaMacSeedMetas(ifm, nil, nil)), nil)
	} else {
		pre := xaExpandSeededPreB(forms0, ifm, (!(tgen == nil)))
		res0 := alHead(pre)
		pa := alTail(pre)
		lk := func() any { if (alTruthy(planP) && alTruthy(pa)) { return alTail(xaTgxPlan(res0, privmap, alTail(pa))) }; return nil }()
		imp := func() any { if (pa == nil) { return nil }; return xaTgxInject(res0, ifm, tgen) }()
		return alCons(xaModEnforcePrivsOpts(
			func() any { if (pa == nil) { return res0 }; return xaTrPassBX(res0, imp, xaTrxuSeedSigs(sigs, ifm, xaTrxuSeedB(tgen, alTail(pa)))) }(),
			nil,
		), lk)
	}
}

// Seeded expansion up to (not including) trait Pass B: `(res0 . pa)`, with `pa` the Pass A result or nil;
// `force` runs the trait passes even for a unit whose own forms and interface metas need none.
func xaExpandSeededPreB(forms0 any, ifm any, force any) any {
	_pre := xaModChkPrivsPre(forms0)
	need := alOr(
		force,
		func() any {
			return alOr(xaTrNeedsP(forms0), func() any { return xaTrIfmNeedsP(ifm) })
		},
	)
	pa := func() any { if alTruthy(need) { return xaTrPassA(forms0, xaTratRefinedSeedInto(forms0, xaTrSeedCtx(ifm, nil))) }; return nil }()
	forms := xaTrdynPostAlias(
		xaExpandTypeAliasesIf(
			func() any { if alTruthy(need) { return alHead(pa) }; return forms0 }(),
			ifm,
		),
		func() any { if alTruthy(need) { return alTail(pa) }; return nil }(),
	)
	seed := xaMacSeedMetas(ifm, nil, nil)
	alltp := func() any {
		h := xaAvlGet("__all_tparams", seed)
		if (h == nil) {
			return nil
		} else {
			return alTail(h)
		}
	}()
	st1 := xaMacCollectHdrs(forms, seed, alltp)
	stbl := xaTratMacAssocMap(pa, xaNtCollectBodies(forms, xaNtCollectBases(forms, st1)))
	return alCons(xaMacExpandTopLoop(xaNtRwForms(forms, stbl), stbl, alCons(1, xaMacUsedNames(forms, nil)), nil), pa)
}

// Reserved stdlib names: a program may define xa-std-* only when it carries the
// complete genuine stdlib itself (the compiler compiling its own sources).
// Predicate testing whether a symbol name starts with the reserved `xa-std-` embedded-stdlib prefix.
func xaPrepStdNameP(s any) any {
	low := stringDowncase(s)
	return ((alLen(low) >= 7) && alEqual(alSub(low, 0, 7), "xa-std-"))
}

// Private embedded-stdlib entry points that library code (`lib/result.aln`) calls directly so a user override of the
// public name (`pvec-len`, `pvec-ref`, `try-parse-lisp`) cannot hijack it; any reference embeds the stdlib.
func xaStdTwinNameP(nm any) any {
	return (alEqual(nm, "xa-pvec-ok-p") ||
		alEqual(nm, "xa-pvec-len") ||
		alEqual(nm, "xa-pvec-ref") ||
		alEqual(nm, "xa-std-parse-lisp-try"))
}

// Collects (as an AVL set) the lowercase names the embedded stdlib defines that are neither public API (users may
// override `pvec-len`, `get-or`, ...) nor `xa-std-*` (guarded by the complete-stdlib rule): every private `xa-pvec-*`.
func xaPrepStdPrivateNames(std any, acc any) any {
	if (std == nil) {
		return acc
	} else {
		f := alHead(std)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			pairp(alTail(f)) &&
			symbolp(nth(1, f)) &&
			alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f)))))) {
			nm := stringDowncase(alStr(nth(1, f)))
			return xaPrepStdPrivateNames(
				alTail(std),
				func() any { if (alTruthy(xaPubStdNameP(nm)) || alTruthy(xaPrepStdNameP(nm))) { return acc }; return xaAvlPut(nm, true, acc) }(),
			)
		} else {
			return xaPrepStdPrivateNames(alTail(std), acc)
		}
	}
}

// Returns the first user top-level definition whose name is a private embedded-stdlib helper (which would replace
// it for every stdlib caller, e.g. `xa-pvec-empty-node` hijacking `pvec-empty`), or nil.
func xaPrepFirstPrivateDef(forms any, priv any) any {
	if (forms == nil) {
		return nil
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		nm := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if ((!(nm == nil)) &&
			alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f))))) &&
			(!(xaSbHasP(stringDowncase(alStr(nm)), priv) == nil))) {
			return alStr(nm)
		} else {
			return xaPrepFirstPrivateDef(alTail(forms), priv)
		}
	}
}

// Recognizes top-level value/function definition heads (`defun`, `defun-local`, `def`, `def-`, `defvar`).
func xaPrepDefHeadP(hn any) any {
	return (alEqual(hn, "defun") ||
		alEqual(hn, "defun-local") ||
		alEqual(hn, "def") ||
		alEqual(hn, "def-") ||
		alEqual(hn, "defvar"))
}

// Collects all `xa-std-*` definitions written by user code into an AVL set for complete-stdlib verification.
func xaPrepUserStdDefs(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		if (pairp(f) && symbolp(alHead(f))) {
			if (alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f))))) &&
				pairp(alTail(f)) &&
				(!(xaDefHdrName(nth(1, f)) == nil)) &&
				alTruthy(xaPrepStdNameP(alStr(xaDefHdrName(nth(1, f)))))) {
				return xaPrepUserStdDefs(
					alTail(forms),
					xaAvlPut(stringDowncase(alStr(xaDefHdrName(nth(1, f)))), true, acc),
				)
			} else {
				return xaPrepUserStdDefs(alTail(forms), acc)
			}
		} else {
			return xaPrepUserStdDefs(alTail(forms), acc)
		}
	}
}

// Returns the first embedded-stdlib `xa-std-*` function missing from user code, or nil if the full stdlib is present.
func xaPrepStdMissing(std any, defs any) any {
	if (std == nil) {
		return nil
	} else {
		f := alHead(std)
		if (pairp(f) && symbolp(nth(1, f)) && alTruthy(xaPrepStdNameP(alStr(nth(1, f))))) {
			if (xaSbHasP(stringDowncase(alStr(nth(1, f))), defs) == nil) {
				return alStr(nth(1, f))
			} else {
				return xaPrepStdMissing(alTail(std), defs)
			}
		} else {
			return xaPrepStdMissing(alTail(std), defs)
		}
	}
}

// Finds the first user-defined `xa-std-*` symbol name to report in reserved-name diagnostics.
func xaPrepFirstStdDef(forms any) any {
	if (forms == nil) {
		return "xa-std-"
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		nm := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if ((!(nm == nil)) &&
			alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f))))) &&
			alTruthy(xaPrepStdNameP(alStr(nm)))) {
			return alStr(nm)
		} else {
			return xaPrepFirstStdDef(alTail(forms))
		}
	}
}

// User programs may redefine builtin names (reverse, get, str, ...), including via generic headers
// `(def (name tv...) ...)`. The embedded stdlib is compiled in the same namespace, so its calls to such
// builtins are respelled __xa_b_<name> (always the real builtin) before it is parsed.
// Collects builtin names redefined by user code so embedded-stdlib calls to them can be respelled `__xa_b_<name>`.
func xaPrepShadowNames(forms any, acc any) any {
	if (forms == nil) {
		return acc
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		nm := func() any { if (pairp(f) && symbolp(alHead(f)) && pairp(alTail(f))) { return xaDefHdrName(nth(1, f)) }; return nil }()
		if ((!(nm == nil)) &&
			alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f))))) &&
			((xaBuiltinInfo(stringDowncase(alStr(nm))) == nil) == nil)) {
			return xaPrepShadowNames(alTail(forms), alCons(stringDowncase(alStr(nm)), acc))
		} else {
			return xaPrepShadowNames(alTail(forms), acc)
		}
	}
}

// Tests whether the byte following a candidate builtin name in stdlib source text is a Lisp token delimiter.
func xaPrepDelimP(txt any, e any) any {
	if (e >= alLen(txt)) {
		return true
	} else {
		c := alAt(txt, e)
		return (alEqual(c, 32) || alEqual(c, 10) || alEqual(c, 41) || alEqual(c, 9))
	}
}

// Rewrites all call-position occurrences of `(<builtin>` in embedded-stdlib source text to `(__xa_b_<builtin>`.
func xaPrepRenameLoop(txt any, pat any, pos any, acc any) any {
	p := stringFind(txt, pat, pos)
	if (p < 0) {
		return xaJoinRev(alCons(alSub(txt, pos, alLen(txt)), acc))
	} else {
		e := (p + alLen(pat))
		if alTruthy(xaPrepDelimP(txt, e)) {
			return xaPrepRenameLoop(
				txt,
				pat,
				e,
				alCons(alCat("(__xa_b_", alSub(pat, 1, alLen(pat))), alCons(alSub(txt, pos, p), acc)),
			)
		} else {
			return xaPrepRenameLoop(txt, pat, e, alCons(alSub(txt, pos, e), acc))
		}
	}
}

// Applies `__xa_b_` call-site renaming across embedded-stdlib source text for every user-shadowed builtin.
func xaPrepRenameAll(txt any, names any) any {
	if (names == nil) {
		return txt
	} else {
		return xaPrepRenameAll(xaPrepRenameLoop(txt, alCat("(", alHead(names)), 0, nil), alTail(names))
	}
}

// Embedded-stdlib call sites (and value refs like (apply vec ...)) that a user definition would otherwise
// hijack are spelled __xa_b_<builtin>; they always resolve to the real builtin, never a user def.
func xaBiAliasP(hname any) any {
	return ((alLen(hname) > 7) &&
		(alAt(hname, 0) == 95) &&
		(alAt(hname, 1) == 95) &&
		alEqual(alSub(hname, 0, 7), "__xa_b_"))
}

// Strips the internal `__xa_b_` builtin-alias prefix when present to recover the canonical builtin name.
func xaBiName(hname any) any {
	if alTruthy(xaBiAliasP(hname)) {
		return alSub(hname, 7, alLen(hname))
	} else {
		return hname
	}
}

// True when `nm` is bound by a top-level `(extern-c ...)` of this module (` ?extern_c:<name>` in the struct table
// `st`). Lowering resolves such a name before any builtin of the same name (xa-air-l-plan-call-opts), as a call and
// as a value, so every effect, capability and purity check must read it as a foreign function (`!ffi`), never as the
// builtin it shadows. A `__xa_b_` alias is never an `extern-c` name, so it keeps the builtin, exactly as in lowering.
func xaExternCP(nm any, st any) any {
	return alAnd(
		(!(st == nil)),
		func() any {
			return alAnd(
				xaSbHasP(" ?has_extern_c", st),
				func() any {
					return xaSbHasP(alCat(" ?extern_c:", nm), st)
				},
			)
		},
	)
}

// Literal substring replacement loop used to rewrite `(apply vec ` to `(apply __xa_b_vec ` in embedded stdlib text.
func xaPrepRenameSubLoop(txt any, pat any, rep any, pos any, acc any) any {
	p := stringFind(txt, pat, pos)
	if (p < 0) {
		return xaJoinRev(alCons(alSub(txt, pos, alLen(txt)), acc))
	} else {
		e := (p + alLen(pat))
		return xaPrepRenameSubLoop(txt, pat, rep, e, alCons(rep, alCons(alSub(txt, pos, p), acc)))
	}
}

// Returns parsed embedded-stdlib forms, reparsing with `__xa_b_` aliases only when user code shadows a builtin.
func xaPrepStdForms(expanded any) any {
	return xaPrepStdFormsSn(xaPrepShadowNames(expanded, nil))
}

// Embedded-stdlib forms (xa-prep-std-forms) for the builtin names `names` user code shadows (xa-prep-shadow-names).
func xaPrepStdFormsSn(names any) any {
	std0 := func() any {
		if (names == nil) {
			return xaStdEmbeddedForms()
		} else {
			txt0 := xaStdEmbeddedText()
			txt1 := func() any { if alTruthy(xaStrInListP("vec", names)) { return xaPrepRenameSubLoop(txt0, "(apply vec ", "(apply __xa_b_vec ", 0, nil) }; return txt0 }()
			return xaStdParseLisp(xaPrepRenameAll(txt1, names))
		}
	}()
	return alCons([]any{alSym("__xa_std_begin")}, xaAppendFast(std0, []any{[]any{alSym("__xa_std_end")}}))
}

// Cheap pre-filter for `xa-prep-check-reserved-std`: does any expanded top-level def name start with `xa-`?
func xaPrepHasXaDefP(forms any) any {
	if (forms == nil) {
		return nil
	} else {
		f0 := alHead(forms)
		f := func() any { if (pairp(f0) && alEqual(alHead(f0), alSym("__xa_mod_top")) && pairp(alTail(alTail(f0)))) { return nth(2, f0) }; return f0 }()
		nm := func() any {
			if (pairp(f) &&
				symbolp(alHead(f)) &&
				pairp(alTail(f)) &&
				alTruthy(xaPrepDefHeadP(stringDowncase(alStr(alHead(f)))))) {
				return xaDefHdrName(nth(1, f))
			} else {
				return nil
			}
		}()
		ns := func() any { if (nm == nil) { return "" }; return stringDowncase(alStr(nm)) }()
		if ((alLen(ns) >= 3) && alEqual(alSub(ns, 0, 3), "xa-") && (!(alEqual(ns, "xa-cli-main")))) {
			return true
		} else {
			return xaPrepHasXaDefP(alTail(forms))
		}
	}
}

// Enforces the same private-stdlib and partial-`xa-std-*` reservation as `xa-prep-embed-std` even when
// `embed` is nil (e.g. `air-m4b` / JIT fast paths that skip stdlib prepending).
func xaPrepCheckReservedStd(expanded any) any {
	if (xaPrepHasXaDefP(expanded) == nil) {
		return expanded
	} else {
		defs := xaPrepUserStdDefs(expanded, nil)
		std := xaStdEmbeddedForms()
		if (defs == nil) {
			pdef := xaPrepFirstPrivateDef(expanded, xaPrepStdPrivateNames(std, nil))
			if (pdef == nil) {
				return expanded
			} else {
				panic(alCat("Reserved internal name: ", alCat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
			}
		} else {
			miss := xaPrepStdMissing(std, defs)
			if (miss == nil) {
				return expanded
			} else {
				panic(alCat("Reserved internal name: ", alCat(xaPrepFirstStdDef(expanded), alCat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", alCat(miss, ")")))))
			}
		}
	}
}

// Prepends the embedded stdlib to expanded user forms (rejecting user redefinitions of its private helpers), or
// validates a complete self-hosted stdlib when user defines `xa-std-*`.
func xaPrepEmbedStd(expanded any) any {
	defs := xaPrepUserStdDefs(expanded, nil)
	std := xaPrepStdForms(expanded)
	if (defs == nil) {
		pdef := xaPrepFirstPrivateDef(expanded, xaPrepStdPrivateNames(std, nil))
		if (pdef == nil) {
			return xaAppendFast(std, expanded)
		} else {
			panic(alCat("Reserved internal name: ", alCat(pdef, " (private embedded stdlib helpers such as xa-pvec-* cannot be redefined)")))
		}
	} else {
		miss := xaPrepStdMissing(std, defs)
		if (miss == nil) {
			return expanded
		} else {
			panic(alCat("Reserved internal name: ", alCat(xaPrepFirstStdDef(expanded), alCat(" (xa-std-* names belong to the embedded stdlib; a program may only define them when it defines the complete stdlib, missing ", alCat(miss, ")")))))
		}
	}
}

// Code handed to the compiler as DATA (xa-jit-sandbox / --eval-fast / daemon compile / --jit-aln forms parsed with the
// stdlib parse-lisp) carries `#(...)` literals as real vector objects, whereas the file reader produces
// (__xa_vec_lit ...) forms. Normalise them so a vector literal means the same thing on every path (quoted or not).
// The same pass gives f64 literals (the readers return boxed f64 atoms for 1.5, -0.0, 1e5, ...) their meaning:
// an f64 atom in code position becomes (quote <f64>) -- a boxed constant built once at init and typed "f64" -- an
// f64 atom inside quoted data stays as is, and an f64 case key is a compile error (case keys compare with eq/equal
// semantics that do not exist for floats; use if with f64= instead).
// Visit kinds: 1 = code, 4 = quoted data, 5 = case clause, 6 = case key; frame kinds 2 / 3 rebuild a list / vec literal.
func xaNvlHasVecList(xs any, rem any) any {
	if pairp(xs) {
		hd := alHead(xs)
		tl := alTail(xs)
		if (vecp(hd) || f64p(hd)) {
			return true
		} else if pairp(hd) {
			return xaNvlHasVecList(tl, alCons(hd, rem))
		} else {
			return xaNvlHasVecList(tl, rem)
		}
	} else if (vecp(xs) || f64p(xs)) {
		return true
	} else {
		return xaNvlHasVec(rem)
	}
}

// Fast-path scan detecting whether an AST contains any raw vector or f64 literal atoms needing normalization.
func xaNvlHasVec(stk any) any {
	if (stk == nil) {
		return nil
	} else if (!pairp(stk)) {
		return (vecp(stk) || f64p(stk))
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if pairp(x) {
			return xaNvlHasVecList(x, rem)
		} else if (vecp(x) || f64p(x)) {
			return true
		} else {
			return xaNvlHasVec(rem)
		}
	}
}

// Pushes raw vector literal elements onto the normalization worklist in index order.
func xaNvlPushVecElems(v any, i any, mode any, acc any) any {
	if (i < 0) {
		return acc
	} else {
		return xaNvlPushVecElems(v, (i - 1), mode, alCons(alCons(mode, alVecRef(v, i)), acc))
	}
}

// Collects proper list spine elements in reverse order for `xa-nvl-pk3` worklist pushing.
func xaNvlRevKids(x any, acc any) any {
	if pairp(x) {
		return xaNvlRevKids(alTail(x), alCons(alHead(x), acc))
	} else {
		return acc
	}
}

// push the kids of list x (first kid ends on top); kid 0 gets visit kind ma, kid 1 mb, the rest mc
func xaNvlPk3(rev any, i any, ma any, mb any, mc any, stk any) any {
	if (rev == nil) {
		return stk
	} else {
		m := func() any {
			if alEqual(i, 0) {
				return ma
			} else if alEqual(i, 1) {
				return mb
			} else {
				return mc
			}
		}()
		return xaNvlPk3(alTail(rev), (i - 1), ma, mb, mc, alCons(alCons(m, alHead(rev)), stk))
	}
}

// Counts the proper prefix length of a possibly dotted list during literal normalization.
func xaNvlListLen(x any, n any) any {
	if pairp(x) {
		return xaNvlListLen(alTail(x), (n + 1))
	} else {
		return n
	}
}

// Returns the terminal cdr (nil or dotted atom) of a list during literal normalization.
func xaNvlListTail(x any) any {
	if pairp(x) {
		return xaNvlListTail(alTail(x))
	} else {
		return x
	}
}

// Pops `n` normalized values off the value stack and conses them onto `acc` to rebuild a list or vector literal.
func xaNvlPopN(n any, vals any, acc any) any {
	if alEqual(n, 0) {
		return alCons(acc, vals)
	} else {
		return xaNvlPopN((n - 1), alTail(vals), alCons(alHead(vals), acc))
	}
}

// True when rebuilt spine `a` has every element and its terminal tail `eq` to `b` (for O(n) copy-on-write).
func xaNvlSameP(a any, b any) any {
	if alEq(a, b) {
		return true
	} else if (pairp(a) && pairp(b) && alEq(alHead(a), alHead(b))) {
		return xaNvlSameP(alTail(a), alTail(b))
	} else {
		return nil
	}
}

// Normalizes an f64 atom: stays bare inside quotes and quasiquote templates, errors as a `case` key,
// and wraps in `(quote <f64>)` in code.
func xaNvlF64Atom(kind any, x any) any {
	if (alEqual(kind, 4) || (kind >= 10)) {
		return x
	} else if alEqual(kind, 6) {
		panic("Float literal not allowed as a case key (case keys are symbols, integers and strings; compare floats with f64= in an if)")
	} else {
		return []any{alSym("quote"), x}
	}
}

// Chooses element visit mode for a raw vector literal (`6` inside `case` keys, same depth inside quasiquote, `4` otherwise).
func xaNvlVecMode(kind any) any {
	if alEqual(kind, 6) {
		return kind
	} else if (kind >= 10) {
		return kind
	} else {
		return 4
	}
}

// visit modes of (kid0 kid1 kid2+) for a list visited with `kind` whose head symbol is hn
func xaNvlModes(kind any, hn any) any {
	if alEqual(kind, 4) {
		return []any{4, 4, 4}
	} else if alEqual(kind, 6) {
		return []any{6, 6, 6}
	} else if alEqual(kind, 5) {
		return []any{6, 1, 1}
	} else if alEqual(hn, "quote") {
		return []any{1, 4, 4}
	} else if alEqual(hn, "quasiquote") {
		return []any{1, 10, 10}
	} else if alEqual(hn, "case") {
		return []any{1, 1, 5}
	} else if alEqual(hn, "__xa_vec_lit") {
		return []any{4, 4, 4}
	} else {
		return []any{1, 1, 1}
	}
}

// Schedules child normalization for a cons pair inside a quasiquote template (kind >= 10), keeping
// `__xa_vec_lit` elements at `kind`, stepping depth on 1-arg `unquote`/`unquote-splicing`/`quasiquote`,
// and walking ordinary pairs cons-by-cons so dotted tails and tail unquotes normalize accurately.
func xaNvlVisitQqPair(kind any, x any, stk any, vals any) any {
	hd := alHead(x)
	tl := alTail(x)
	hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
	if alEqual(hn, "__xa_vec_lit") {
		n := xaNvlListLen(x, 0)
		dtl := xaNvlListTail(x)
		stk1 := func() any { if (!(dtl == nil)) { return alCons(alCons(kind, dtl), alCons(alCons(7, alCons(n, x)), stk)) }; return alCons(alCons(2, []any{n, nil, x}), stk) }()
		return xaNvlLoop(xaNvlPk3(xaNvlRevKids(x, nil), (n - 1), kind, kind, kind, stk1), vals)
	} else if ((alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) &&
		pairp(tl) &&
		(alTail(tl) == nil)) {
		nk := func() any { if alEqual(kind, 10) { return 1 }; return (kind - 1) }()
		return xaNvlLoop(
			alCons(alCons(1, hd), alCons(alCons(nk, alHead(tl)), alCons(alCons(2, []any{2, nil, x}), stk))),
			vals,
		)
	} else if (alEqual(hn, "quasiquote") && pairp(tl) && (alTail(tl) == nil)) {
		return xaNvlLoop(
			alCons(alCons(1, hd), alCons(alCons((kind + 1), alHead(tl)), alCons(alCons(2, []any{2, nil, x}), stk))),
			vals,
		)
	} else {
		return xaNvlLoop(alCons(alCons(kind, hd), alCons(alCons(kind, tl), alCons(alCons(8, x), stk))), vals)
	}
}

// Schedules child normalization for a cons list according to `xa-nvl-modes` and handles improper dotted tails.
func xaNvlVisitPair(kind any, x any, stk any, vals any) any {
	if (kind >= 10) {
		return xaNvlVisitQqPair(kind, x, stk, vals)
	} else {
		n := xaNvlListLen(x, 0)
		tl := xaNvlListTail(x)
		hn := func() any { if symbolp(alHead(x)) { return stringDowncase(alStr(alHead(x))) }; return "" }()
		md := xaNvlModes(kind, hn)
		stk1 := func() any { if ((!(tl == nil)) && (alEqual(kind, 4) || (alEqual(kind, 6) && f64p(tl)))) { return alCons(alCons(nth(2, md), tl), alCons(alCons(7, alCons(n, x)), stk)) }; return alCons(alCons(2, []any{n, tl, x}), stk) }()
		return xaNvlLoop(
			xaNvlPk3(xaNvlRevKids(x, nil), (n - 1), alHead(md), nth(1, md), nth(2, md), stk1),
			vals,
		)
	}
}

// Dispatches literal normalization on pairs, raw vectors (to `__xa_vec_lit`), f64 atoms, and pass-through atoms.
func xaNvlVisit(kind any, x any, stk any, vals any) any {
	if pairp(x) {
		return xaNvlVisitPair(kind, x, stk, vals)
	} else if vecp(x) {
		n := alLen(x)
		return xaNvlLoop(xaNvlPushVecElems(x, (n - 1), xaNvlVecMode(kind), alCons(alCons(3, n), stk)), vals)
	} else if f64p(x) {
		return xaNvlLoop(stk, alCons(xaNvlF64Atom(kind, x), vals))
	} else {
		return xaNvlLoop(stk, alCons(x, vals))
	}
}

// Explicit-stack driver normalizing raw `#(...)` vectors and f64 literals identically across file and
// data-reader paths, reusing unchanged pairs by identity (`eq`) so shared datums never split.
func xaNvlLoop(stk any, vals any) any {
	if (stk == nil) {
		return alHead(vals)
	} else {
		fr := alHead(stk)
		kind := alHead(fr)
		x := alTail(fr)
		if alEqual(kind, 2) {
			pr := xaNvlPopN(alHead(x), vals, nth(1, x))
			return xaNvlLoop(
				alTail(stk),
				alCons(func() any { if alTruthy(xaNvlSameP(alHead(pr), nth(2, x))) { return nth(2, x) }; return alHead(pr) }(), alTail(pr)),
			)
		} else if alEqual(kind, 3) {
			pr := xaNvlPopN(x, vals, nil)
			return xaNvlLoop(alTail(stk), alCons(alCons(alSym("__xa_vec_lit"), alHead(pr)), alTail(pr)))
		} else if alEqual(kind, 7) {
			pr := xaNvlPopN(alHead(x), alTail(vals), alHead(vals))
			return xaNvlLoop(
				alTail(stk),
				alCons(func() any { if alTruthy(xaNvlSameP(alHead(pr), alTail(x))) { return alTail(x) }; return alHead(pr) }(), alTail(pr)),
			)
		} else if alEqual(kind, 8) {
			a := alHead(alTail(vals))
			d := alHead(vals)
			return xaNvlLoop(
				alTail(stk),
				alCons(func() any { if (alEq(a, alHead(x)) && alEq(d, alTail(x))) { return x }; return alCons(a, d) }(), alTail(alTail(vals))),
			)
		} else {
			return xaNvlVisit(kind, x, alTail(stk), vals)
		}
	}
}

// Entry point normalizing raw vector and f64 literals per top-level form only when `xa-nvl-has-vec` detects them.
func xaNormVecLits(forms any) any {
	if alTruthy(xaNvlHasVec([]any{forms})) {
		return xaNvlForms(forms)
	} else {
		return forms
	}
}

// Public embedded-stdlib functions (the only stdlib names user code may call; everything else in the stdlib is
// xa-std-* internals). --jit-aln / xa-jit-call compile only embeds the stdlib when the program mentions one of them,
// so an in-process JIT call stays a sub-millisecond operation.
func xaPubStdNameP(nm any) any {
	return (alEqual(nm, "pvec-empty") ||
		alEqual(nm, "pvecp") ||
		alEqual(nm, "pvec-len") ||
		alEqual(nm, "pvec-ref") ||
		alEqual(nm, "pvec-set") ||
		alEqual(nm, "pvec-push") ||
		alEqual(nm, "map-get-or") ||
		alEqual(nm, "get-or") ||
		alEqual(nm, "vec-get-or") ||
		alEqual(nm, "pvec-get-or") ||
		alEqual(nm, "list-head-or") ||
		alEqual(nm, "try-parse-lisp"))
}

// Fast scan testing whether JIT user forms reference public stdlib (`pvec-*`), its private library entry points
// (`xa-std-twin-name-p`), or `unquote-splicing`, avoiding unneeded stdlib embedding. Raw `#(...)` vectors in
// data-built forms (`xa-jit-call` input, not yet normalized) are searched too, since a quasiquoted vector
// template evaluates its `,`/`,@` elements.
func xaFormsUseStdP(stk any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		if pairp(x) {
			return xaFormsUseStdP(alCons(alHead(x), alCons(alTail(x), alTail(stk))))
		} else if vecp(x) {
			return xaFormsUseStdP(alCons(xaQqVecToList(x, (alLen(x) - 1), nil), alTail(stk)))
		} else if (symbolp(x) && alTruthy(xaPubStdNameP(stringDowncase(alStr(x))))) {
			return true
		} else if (symbolp(x) && alTruthy(xaStdTwinNameP(stringDowncase(alStr(x))))) {
			return true
		} else if (symbolp(x) && alEqual(stringDowncase(alStr(x)), "unquote-splicing")) {
			return true
		} else {
			return xaFormsUseStdP(alTail(stk))
		}
	}
}

// Fused single-pass frontend scan flags: 1=has_vec/f64, 2=has_mod, 4=needs_mac, 8=has_uniq.
// Sets a feature bit in the fused frontend scan bitmask when `condp` holds.
func xaFeFlagSet(flags any, bit any, condp any) any {
	if (alTruthy(condp) && alEqual((flags & bit), 0)) {
		return (flags | bit)
	} else {
		return flags
	}
}

// Checks `case` datum key lists for raw vector/f64 literals to set frontend bit 1.
func xaFeCaseKeysHasVec(cls any, flags any) any {
	if (!(alEqual((flags & 1), 0))) {
		return flags
	} else if (pairp(cls) == nil) {
		return flags
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaNvlHasVec([]any{alHead(cl)}))) {
			return (flags | 1)
		} else {
			return xaFeCaseKeysHasVec(alTail(cls), flags)
		}
	}
}

// Checks `match`/`recv-match` patterns for raw vector/f64 literals to set frontend bit 1.
func xaFeMatchPatsHasVec(cls any, flags any) any {
	if (!(alEqual((flags & 1), 0))) {
		return flags
	} else if (pairp(cls) == nil) {
		return flags
	} else {
		cl := alHead(cls)
		if (pairp(cl) && alTruthy(xaNvlHasVec([]any{alHead(cl)}))) {
			return (flags | 1)
		} else {
			return xaFeMatchPatsHasVec(alTail(cls), flags)
		}
	}
}

// Validates `let`/`let*` binding names and type annotations against forbidden internal ops while pushing
// binding RHS expressions onto the frontend scan stack.
func xaChkLetBndsRaw(bnds any, acc any) any {
	if (bnds == nil) {
		return acc
	} else if (pairp(bnds) == nil) {
		return alCons(bnds, acc)
	} else {
		b := alHead(bnds)
		if pairp(b) {
			v := alHead(b)
			_ok := func() any {
				if symbolp(v) {
					if alTruthy(xaChkBadBindP(alStr(v), true)) {
						panic(alCat("Forbidden internal compiler op in user code: ", alStr(v)))
					} else {
						return true
					}
				} else if pairp(v) {
					vn := alHead(v)
					if symbolp(vn) {
						_vok := func() any { if alTruthy(xaChkBadBindP(alStr(vn), true)) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(vn))) }() }; return true }()
						return xaChkDeclLoop(xaChkPushList(alTail(v), nil))
					} else {
						return xaChkDeclLoop([]any{v})
					}
				} else {
					return true
				}
			}()
			return xaChkLetBndsRaw(alTail(bnds), xaChkPushList(alTail(b), acc))
		} else {
			_ok := func() any { if (symbolp(b) && alTruthy(xaChkBadBindP(alStr(b), true))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(b))) }() }; return true }()
			return xaChkLetBndsRaw(alTail(bnds), acc)
		}
	}
}

// Flattens `cond` clause test and body expressions onto the frontend scan stack so `xa-fe-scan-expr` validates every subform.
func xaChkCondClsRaw(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(cls, acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaChkCondClsRaw(alTail(cls), xaChkPushList(cl, acc))
		} else {
			return xaChkCondClsRaw(alTail(cls), alCons(cl, acc))
		}
	}
}

// Pushes `case` clause body expressions (skipping literal key datums) onto the frontend scan stack for `xa-fe-scan-expr`.
func xaChkCaseClsRaw(cls any, acc any) any {
	if (cls == nil) {
		return acc
	} else if (pairp(cls) == nil) {
		return alCons(cls, acc)
	} else {
		cl := alHead(cls)
		if pairp(cl) {
			return xaChkCaseClsRaw(alTail(cls), xaChkPushList(alTail(cl), acc))
		} else {
			return xaChkCaseClsRaw(alTail(cls), alCons(cl, acc))
		}
	}
}

// Explicit-stack expression validator and feature-flag scanner for non-top-level forms; checks special-form
// shapes/forbidden symbols and tracks literal-normalization (bit 1) and macro-expansion (bit 4) flags.
func xaFeScanExpr(stk any, flags any) any {
	if (stk == nil) {
		return flags
	} else {
		expr := alHead(stk)
		rem := alTail(stk)
		if symbolp(expr) {
			sn := alStr(expr)
			if alTruthy(xaChkBadValSymP(sn)) {
				panic(alCat("Forbidden internal compiler op in user code: ", sn))
			} else {
				return xaFeScanExpr(rem, flags)
			}
		} else if (pairp(expr) == nil) {
			return xaFeScanExpr(rem, xaFeFlagSet(flags, 1, (vecp(expr) || f64p(expr))))
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if symbolp(hd) {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("if"):
					n := xaChkPlen(args, 0)
					if ((n < 2) || (n > 3)) {
						if (n < 0) {
							panic("Malformed if: improper argument list")
						} else {
							panic("Malformed if")
						}
					} else {
						return xaFeScanExpr(xaChkPushList(args, rem), flags)
					}
				case alSym("let"):
					n := xaChkPlen(args, 0)
					if (n < 0) {
						panic("Malformed let: improper argument list")
					} else if (n < 2) {
						panic("Malformed let")
					} else {
						bnds := alHead(args)
						_sh := xaChkShapeLetBnds(bnds, "let")
						_dp := xaChkDupLetBnds(bnds, nil, "let")
						f1 := xaFeFlagSet(flags, 4, xaMacBndsTypedP(bnds))
						f2 := xaFeFlagSet(f1, 1, alAnd(((f1 & 1) == 0), func() any { return xaNvlHasVec(bnds) }))
						return xaFeScanExpr(xaChkPushList(alTail(args), xaChkLetBndsRaw(bnds, rem)), f2)
					}
				case alSym("let*"):
					n := xaChkPlen(args, 0)
					if (n < 0) {
						panic("Malformed let*: improper argument list")
					} else if (n < 2) {
						panic("Malformed let*")
					} else {
						bnds := alHead(args)
						_sh := xaChkShapeLetBnds(bnds, "let*")
						f1 := xaFeFlagSet(flags, 4, xaMacBndsTypedP(bnds))
						f2 := xaFeFlagSet(f1, 1, alAnd(((f1 & 1) == 0), func() any { return xaNvlHasVec(bnds) }))
						return xaFeScanExpr(xaChkPushList(alTail(args), xaChkLetBndsRaw(bnds, rem)), f2)
					}
				case alSym("cond"):
					if (xaChkPlen(args, 0) < 0) {
						panic("Malformed cond: improper argument list")
					} else {
						_sh := xaChkShapeCondCls(args)
						return xaFeScanExpr(xaChkCondClsRaw(args, rem), flags)
					}
				case alSym("case"):
					n := xaChkPlen(args, 0)
					if (n < 0) {
						panic("Malformed case: improper argument list")
					} else if (n < 1) {
						panic("case requires a key expression")
					} else {
						_sh := xaChkShapeCaseCls(alTail(args), nil)
						_dp := xaChkCaseDups(alTail(args), nil)
						f1 := xaFeCaseKeysHasVec(alTail(args), flags)
						return xaFeScanExpr(alCons(alHead(args), xaChkCaseClsRaw(alTail(args), rem)), f1)
					}
				case alSym("quote"):
					n := xaChkPlen(args, 0)
					if (n < 0) {
						panic("Malformed quote: improper argument list")
					} else if (!(n == 1)) {
						panic("quote expects 1 arg")
					} else {
						f1 := xaFeFlagSet(flags, 1, alAnd(((flags & 1) == 0), func() any { return xaNvlHasVec(args) }))
						return xaFeScanExpr(rem, f1)
					}
				case alSym("and"), alSym("or"), alSym("progn"), alSym("values"), alSym("catch-return"):
					if (xaChkPlen(args, 0) < 0) {
						panic(alCat("Malformed ", alCat(alStr(hd), ": improper argument list")))
					} else {
						return xaFeScanExpr(xaChkPushList(args, rem), flags)
					}
				case alSym("->>"):
					n := xaChkPlen(args, 0)
					if (n < 0) {
						panic("Malformed ->>: improper argument list")
					} else if (n < 1) {
						panic("Syntax error: ->> requires at least 1 argument")
					} else {
						_sh := xaChkShapeThreadSteps(alTail(args))
						return xaFeScanExpr(xaChkPushList(args, rem), xaFeFlagSet(flags, 4, true))
					}
				case alSym("quasiquote"), alSym("defmacro"), alSym("defvar"), alSym("setq"), alSym("while"), alSym("module"), alSym("import"), alSym("defstruct"), alSym("struct"), alSym("data"), alSym("type"), alSym("export"), alSym("defun"), alSym("defun-local"), alSym("def"), alSym("def-"), alSym("par-let"), alSym("match"), alSym("recv-match"), alSym("lambda"), alSym("mv-let"), alSym("bind"), alSym("future"), alSym("unquote"), alSym("unquote-splicing"), alSym("map"), alSym("with-arena"), alSym("return-val"):
					return xaFeScanExpr(rem, xaFeScanForm(hd, alStr(hd), args, nil, nil, flags))
				default:
					raw := alStr(hd)
					n := alLen(raw)
					if (n == 0) {
						return xaFeScanExpr(xaChkPushProperList(args, rem), flags)
					} else if (alAt(raw, 0) == 95) {
						return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, nil, nil, flags))
					} else if ((n < 2) || (n > 16)) {
						return xaFeScanExpr(xaChkPushProperList(args, rem), flags)
					} else {
						__xar_case_k_2 := alAt(raw, 0)
						switch __xar_case_k_2 {
						case 65, 66, 67, 68, 69, 70, 73, 76, 77, 79, 80, 81, 82, 83, 85, 86, 87:
							return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, nil, nil, flags))
						case 97, 98, 99, 100, 101, 102, 105, 108, 109, 111, 112, 113, 114, 115, 117, 118, 119:
							if alTruthy(xaStrHasUpperP(raw, 1, n)) {
								return xaFeScanExpr(rem, xaFeScanForm(hd, stringDowncase(raw), args, nil, nil, flags))
							} else {
								return xaFeScanExpr(xaChkPushProperList(args, rem), xaFeFlagSet(flags, 4, xaMpatBformNameP(raw)))
							}
						default:
							return xaFeScanExpr(xaChkPushProperList(args, rem), flags)
						}
					}
				}
			} else {
				return xaFeScanExpr(xaChkPushProperList(expr, rem), flags)
			}
		}
	}
}

// Fused frontend validator/scanner for top-level `def`/`defun` forms checking internal ops, types, and pass-need flags.
func xaFeScanDefun(hn any, args any, rem any, flags any) any {
	isgen := (pairp(args) && pairp(alHead(args)))
	fn := func() any { if pairp(args) { return xaDefHdrName(alHead(args)) }; return nil }()
	f0 := xaFeFlagSet(
		flags,
		4,
		alOr(isgen, func() any { return (alEqual(hn, "def") || alEqual(hn, "def-")) }),
	)
	if ((!(fn == nil)) && pairp(alTail(args)) && alTruthy(xaChkParamListP(nth(1, args)))) {
		_fnok := func() any { if alTruthy(xaChkBadBindP(alStr(fn), nil)) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(fn))) }() }; return true }()
		_hdok := func() any { if alTruthy(isgen) { return xaChkDeclLoop([]any{alHead(args)}) }; return true }()
		_pok := xaChkTypedParams(nth(1, args))
		rest := alTail(alTail(args))
		_rok := func() any { if alTruthy(xaDefunHasRetP(rest)) { return xaChkDeclLoop([]any{nth(1, rest)}) }; return true }()
		sig := xaSplitDefunSig(rest)
		_cok := func() any { if (nth(3, sig) == nil) { return true }; return xaChkDeclLoop([]any{nth(3, sig)}) }()
		f1 := xaFeFlagSet(
			f0,
			4,
			alOr(
				nth(2, sig),
				func() any {
					return alOr(
						xaMacRetNeedsP(alHead(sig), nth(1, sig)),
						func() any {
							return xaRefNeedsTopP([]any{alCons(alSym("defun"), args)})
						},
					)
				},
			),
		)
		f2 := xaFeFlagSet(
			f1,
			1,
			alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec([]any{nth(1, args), nth(1, sig)}) }),
		)
		fntps := func() any { if alTruthy(isgen) { return xaStrListToAvl(nth(2, xaParseFnHdr(alHead(args), "Function error")), nil) }; return nil }()
		sp := func() any { if (alTruthy(alHead(sig)) && pairp(nth(1, sig))) { return xaSplitRetRefinementTp(nth(1, sig), nil, nil, fntps) }; return alCons(nil, nil) }()
		s1 := xaChkPushList(nth(4, sig), nil)
		s2 := func() any { if (alTail(sp) == nil) { return s1 }; return alCons(alTail(sp), s1) }()
		return xaFeScanLoop(rem, xaFeScanExpr(s2, f2))
	} else {
		f1 := func() any {
			if ((!(fn == nil)) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
				sig := xaSplitDefunSig(alTail(alTail(args)))
				return xaFeFlagSet(
					f0,
					4,
					alOr(
						nth(2, sig),
						func() any {
							return alOr(
								xaMacParamsNeedP(nth(1, args)),
								func() any {
									return xaMacRetNeedsP(alHead(sig), nth(1, sig))
								},
							)
						},
					),
				)
			} else {
				return f0
			}
		}()
		return xaFeScanLoop(rem, xaFeScanExpr(xaChkPushList(args, nil), f1))
	}
}

// Fused single-pass dispatcher combining internal-op checks, `--pure` bans, module nesting checks, and pass-need flags.
func xaFeScanFormB(hd any, hn any, args any, istop any, rem any, flags any) any {
	if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
		f1 := xaFeFlagSet(flags, 1, alAnd(alEqual((flags & 1), 0), func() any { return xaNvlHasVec(args) }))
		return xaFeScanLoop(rem, f1)
	} else if alEqual(hn, "quasiquote") {
		f1 := xaFeFlagSet(flags, 4, true)
		f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(args) }))
		if (pairp(args) && (alTail(args) == nil)) {
			return xaFeScanLoop(xaChkPushQqUnq([]any{alCons(alHead(args), 0)}, rem), f2)
		} else {
			return xaFeScanLoop(rem, f2)
		}
	} else if (alTruthy(istop) && alEqual(hn, "defmacro")) {
		if (pairp(args) && pairp(alTail(args)) && pairp(alTail(alTail(args)))) {
			_mok := func() any { if (symbolp(alHead(args)) && alTruthy(xaChkBadBindP(alStr(alHead(args)), nil))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(args)))) }() }; return true }()
			_pok := xaChkDefmacroParamsBad(nth(1, args))
			f1 := xaFeFlagSet(
				flags,
				1,
				alAnd(
					alEqual((flags & 1), 0),
					func() any {
						return xaNvlHasVec([]any{alHead(args), nth(1, args)})
					},
				),
			)
			return xaFeScanLoop(xaChkPushExprs(alTail(alTail(args)), nil, rem), f1)
		} else {
			return xaFeScanLoop(rem, flags)
		}
	} else if alTruthy(xaChkBadOpHeadOpts(hn, (!(alEqual((flags & 16), 0))))) {
		panic(alCat("Forbidden internal compiler op in user code: ", alStr(hd)))
	} else if alEqual(hn, "defvar") {
		_ok := func() any { if (pairp(args) && symbolp(alHead(args)) && alTruthy(xaChkBadBindP(alStr(alHead(args)), nil))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(args)))) }() }; return true }()
		panic("Pure error: Alien is strictly pure; defvar is not supported")
	} else if alEqual(hn, "setq") {
		_ok := func() any { if (pairp(args) && symbolp(alHead(args)) && alTruthy(xaChkBadBindP(alStr(alHead(args)), true))) { return func() any { panic(alCat("Forbidden internal compiler op in user code: ", alStr(alHead(args)))) }() }; return true }()
		panic("Pure error: Alien is strictly pure; setq is not supported")
	} else if alEqual(hn, "while") {
		panic("Pure error: Alien is strictly pure; while is not supported")
	} else if alEqual(hn, "module") {
		if (istop == nil) {
			panic("Module error: module must be at top level")
		} else {
			f1 := xaFeFlagSet(flags, 2, true)
			if pairp(args) {
				return xaFeScanLoop(alCons(alCons(alHead(args), nil), xaChkPushExprs(alTail(args), true, rem)), f1)
			} else {
				return xaFeScanLoop(rem, f1)
			}
		}
	} else if alEqual(hn, "import") {
		if (istop == nil) {
			panic("Module error: (import ...) is only allowed at top level or inside (module ...)")
		} else {
			_ok := xaChkDeclLoop(xaChkPushList(args, nil))
			f1 := xaFeFlagSet(flags, 2, true)
			f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(args) }))
			return xaFeScanLoop(rem, f2)
		}
	} else if (alTruthy(istop) &&
		(alEqual(hn, "defstruct") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type"))) {
		_dok := xaChkDeclLoop(xaChkPushList(xaNtDeclArgs(hn, args), nil))
		f1 := xaFeFlagSet(flags, 4, true)
		f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(args) }))
		return xaFeScanLoop(rem, f2)
	} else if (alTruthy(istop) && alEqual(hn, "trait")) {
		f1 := xaFeFlagSet(flags, 4, true)
		f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(args) }))
		return xaFeScanLoop(xaChkTraitArgs(args, rem), f2)
	} else if (alTruthy(istop) && alEqual(hn, "impl")) {
		if pairp(args) {
			_dok := xaChkDeclLoop([]any{alHead(args)})
			f1 := xaFeFlagSet(flags, 4, true)
			f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(args) }))
			return xaFeScanLoop(xaChkPushExprs(alTail(args), true, rem), f2)
		} else {
			panic("Impl error: expected (impl (Trait Type) (def method ((x T) ...) -> R body) ...)")
		}
	} else if (alTruthy(istop) && alEqual(hn, "export")) {
		f1 := xaFeFlagSet(flags, 1, alAnd(alEqual((flags & 1), 0), func() any { return xaNvlHasVec(args) }))
		return xaFeScanLoop(xaChkSymsOrExprs(args, nil, rem), f1)
	} else if (alTruthy(istop) && (alEqual(hn, "extern-c") || alEqual(hn, "export-c"))) {
		_dok := xaChkDeclLoop(xaChkPushList(args, nil))
		return xaFeScanLoop(rem, flags)
	} else if (alTruthy(istop) &&
		(alEqual(hn, "defun") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "def") ||
			alEqual(hn, "def-"))) {
		return xaFeScanDefun(hn, args, rem, flags)
	} else if (alEqual(hn, "let") || alEqual(hn, "par-let") || alEqual(hn, "let*")) {
		if pairp(args) {
			f1 := xaFeFlagSet(
				flags,
				4,
				alOr(alEqual(hn, "par-let"), func() any { return xaMacBndsTypedP(alHead(args)) }),
			)
			f2 := xaFeFlagSet(f1, 1, alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec(alHead(args)) }))
			return xaFeScanLoop(xaChkPushExprs(alTail(args), nil, xaChkLetBnds(alHead(args), rem)), f2)
		} else {
			return xaFeScanLoop(xaChkPushExprs(args, nil, rem), xaFeFlagSet(flags, 4, alEqual(hn, "par-let")))
		}
	} else if alEqual(hn, "cond") {
		return xaFeScanLoop(xaChkCondCls(args, rem), flags)
	} else if alEqual(hn, "case") {
		if pairp(args) {
			f1 := xaFeCaseKeysHasVec(alTail(args), flags)
			return xaFeScanLoop(alCons(alCons(alHead(args), nil), xaChkCaseCls(alTail(args), rem)), f1)
		} else {
			return xaFeScanLoop(xaChkPushExprs(args, nil, rem), flags)
		}
	} else if alEqual(hn, "match") {
		f1 := xaFeFlagSet(flags, 4, true)
		if pairp(args) {
			f2 := xaFeMatchPatsHasVec(alTail(args), f1)
			return xaFeScanLoop(alCons(alCons(alHead(args), nil), xaChkMatchCls(alTail(args), rem)), f2)
		} else {
			return xaFeScanLoop(xaChkPushExprs(args, nil, rem), f1)
		}
	} else if alEqual(hn, "recv-match") {
		__th_1 := true
		__th_2 := xaFeFlagSet(flags, 4, __th_1)
		__th_3 := xaFeMatchPatsHasVec(args, __th_2)
		return xaFeScanLoop(xaChkRecvCls(args, rem), __th_3)
	} else if alEqual(hn, "lambda") {
		if pairp(args) {
			_idok := xaPureIdChk(xaRefLamStripPreds(alHead(args)))
			_pok := xaChkTypedParams(alHead(args))
			lh := xaParseLambdaHdr(args)
			_rok := func() any { if alTruthy(nth(2, lh)) { return xaChkDeclLoop([]any{nth(3, lh)}) }; return true }()
			f0 := xaFeFlagSet(flags, 4, xaRefLamBindersNeedP(alHead(args)))
			f1 := xaFeFlagSet(
				f0,
				1,
				alAnd(alEqual((f0 & 1), 0), func() any { return xaNvlHasVec([]any{nth(0, lh), nth(3, lh)}) }),
			)
			return xaFeScanLoop(xaChkPushExprs(nth(4, lh), nil, rem), f1)
		} else {
			return xaFeScanLoop(xaChkPushExprs(args, nil, rem), flags)
		}
	} else if (alEqual(hn, "mv-let") || alEqual(hn, "bind")) {
		f1 := xaFeFlagSet(flags, 4, alEqual(hn, "bind"))
		if pairp(args) {
			_idok := xaPureIdChk(alHead(args))
			_pok := xaChkTypedParams(alHead(args))
			f2 := xaFeFlagSet(
				f1,
				1,
				alAnd(alEqual((f1 & 1), 0), func() any { return xaNvlHasVec([]any{alHead(args)}) }),
			)
			return xaFeScanLoop(xaChkPushExprs(alTail(args), nil, rem), f2)
		} else {
			return xaFeScanLoop(xaChkPushExprs(args, nil, rem), f1)
		}
	} else if (alEqual(hn, "future") ||
		alEqual(hn, "->>") ||
		alEqual(hn, "unquote") ||
		alEqual(hn, "unquote-splicing") ||
		(alEqual(hn, "map") && alTruthy(xaMacEvenLenP(args)))) {
		return xaFeScanLoop(xaChkPushProperExprs(args, nil, rem), xaFeFlagSet(flags, 4, true))
	} else if alEqual(hn, "with-arena") {
		return xaFeScanLoop(xaChkPushProperExprs(args, nil, rem), xaFeFlagSet(flags, 8, true))
	} else {
		return xaFeScanLoop(xaChkPushProperExprs(args, nil, rem), flags)
	}
}

// Runs shape, duplicate-binder, and fused frontend checks on one compound form.
func xaFeScanForm(hd any, hn any, args any, istop any, rem any, flags any) any {
	_shape := xaChkShapeForm(hn, args)
	if alEqual(hn, "quote") {
		f1 := xaFeFlagSet(flags, 1, alAnd(alEqual((flags & 1), 0), func() any { return xaNvlHasVec(args) }))
		return xaFeScanLoop(rem, f1)
	} else if alEqual(hn, "__xa_vec_lit") {
		if (xaChkPlen(args, 0) < 0) {
			panic("Malformed vector literal: improper argument list")
		} else {
			f1 := xaFeFlagSet(flags, 1, alAnd(alEqual((flags & 1), 0), func() any { return xaNvlHasVec(args) }))
			return xaFeScanLoop(rem, f1)
		}
	} else {
		_dup := xaChkDupForm(hn, args)
		return xaFeScanFormB(hd, hn, args, istop, rem, flags)
	}
}

// Selectively normalizes vector/f64 literals per top-level form via `xa-nvl-loop`, skipping forms that
// contain none and falling back on improper lists.
func xaNvlFormsLoop(xs any, orig any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		f := alHead(xs)
		nf := func() any { if alTruthy(xaNvlHasVec([]any{f})) { return xaNvlLoop([]any{alCons(1, f)}, nil) }; return f }()
		return xaNvlFormsLoop(alTail(xs), orig, alCons(nf, acc))
	} else {
		return xaNvlLoop([]any{alCons(1, orig)}, nil)
	}
}

// Entry point for vector/f64 literal normalization, dispatching single symbol-headed forms directly to
// `xa-nvl-loop` and form lists through `xa-nvl-forms-loop`.
func xaNvlForms(forms0 any) any {
	if (pairp(forms0) && symbolp(alHead(forms0))) {
		return xaNvlLoop([]any{alCons(1, forms0)}, nil)
	} else {
		return xaNvlFormsLoop(forms0, forms0, nil)
	}
}

// Explicit-stack single-pass frontend scan validating user forms and computing `(vec|mod|mac|uniq)` feature flags.
func xaFeScanLoop(stk any, flags any) any {
	if (stk == nil) {
		return flags
	} else {
		top := alHead(stk)
		rem := alTail(stk)
		expr := alHead(top)
		istop := alTail(top)
		if symbolp(expr) {
			sn := alStr(expr)
			if alTruthy(xaChkBadValSymP(sn)) {
				panic(alCat("Forbidden internal compiler op in user code: ", sn))
			} else {
				return xaFeScanLoop(rem, flags)
			}
		} else if (pairp(expr) == nil) {
			f1 := xaFeFlagSet(flags, 1, (vecp(expr) || f64p(expr)))
			return xaFeScanLoop(rem, f1)
		} else {
			hd := alHead(expr)
			args := alTail(expr)
			if symbolp(hd) {
				__xar_case_k := hd
				switch __xar_case_k {
				case alSym("if"):
					n := xaChkPlen(args, 0)
					if ((n < 2) || (n > 3)) {
						if (n < 0) {
							panic("Malformed if: improper argument list")
						} else {
							panic("Malformed if")
						}
					} else {
						return xaFeScanLoop(xaChkPushExprs(args, nil, rem), flags)
					}
				case alSym("and"), alSym("or"), alSym("progn"), alSym("values"), alSym("catch-return"):
					if (xaChkPlen(args, 0) < 0) {
						panic(alCat("Malformed ", alCat(alStr(hd), ": improper argument list")))
					} else {
						return xaFeScanLoop(xaChkPushExprs(args, nil, rem), flags)
					}
				case alSym("quote"), alSym("quasiquote"), alSym("defmacro"), alSym("defvar"), alSym("setq"), alSym("while"), alSym("module"), alSym("import"), alSym("defstruct"), alSym("struct"), alSym("data"), alSym("type"), alSym("export"), alSym("defun"), alSym("defun-local"), alSym("def"), alSym("def-"), alSym("trait"), alSym("impl"), alSym("let"), alSym("par-let"), alSym("let*"), alSym("cond"), alSym("case"), alSym("match"), alSym("recv-match"), alSym("lambda"), alSym("mv-let"), alSym("bind"), alSym("future"), alSym("->>"), alSym("unquote"), alSym("unquote-splicing"), alSym("map"), alSym("with-arena"), alSym("return-val"):
					return xaFeScanForm(hd, alStr(hd), args, istop, rem, flags)
				default:
					raw := alStr(hd)
					n := alLen(raw)
					if ((n > 0) && (!(alAt(raw, 0) == 95)) && (xaStrHasUpperP(raw, 0, n) == nil)) {
						return xaFeScanLoop(xaChkPushProperExprs(args, nil, rem), xaFeFlagSet(flags, 4, xaMpatBformNameP(raw)))
					} else {
						return xaFeScanForm(hd, stringDowncase(raw), args, istop, rem, flags)
					}
				}
			} else {
				return xaFeScanLoop(xaChkPushProperExprs(expr, nil, rem), flags)
			}
		}
	}
}

// Entry point executing the fused frontend validation and feature-flag scan (flag bit 16 allows host stash ops).
func xaFeScanFormsOpts(forms any, allowStash any) any {
	return xaFeScanLoop(
		xaChkPushExprs(forms, true, nil),
		func() any { if alTruthy(allowStash) { return 16 }; return 0 }(),
	)
}

// Scans reversed top-level forms one by one in the exact order `xa-chk-push-exprs` pops them, recording which
// individual forms set flag bit 1 (vector/f64 literal) so `xa-nvl-loop` skips all remaining forms.
func xaFeScanRevForms(rforms any, baseFlags any, allFlags any, tagged any) any {
	if (rforms == nil) {
		return alCons(allFlags, tagged)
	} else {
		f := alHead(rforms)
		ff := xaFeScanLoop([]any{alCons(f, true)}, baseFlags)
		return xaFeScanRevForms(
			alTail(rforms),
			baseFlags,
			(allFlags | ff),
			alCons(alCons(f, (!((ff & 1) == 0))), tagged),
		)
	}
}

// Rebuilds top-level forms from `(form . has-vec)` tags, normalizing only forms that flagged bit 1.
func xaNvlApplyTagged(tagged any, acc any) any {
	if (tagged == nil) {
		return reverse(acc)
	} else {
		it := alHead(tagged)
		f := alHead(it)
		return xaNvlApplyTagged(
			alTail(tagged),
			alCons(func() any { if alTruthy(alTail(it)) { return xaNvlLoop([]any{alCons(1, f)}, nil) }; return f }(), acc),
		)
	}
}

// Frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding stdlib
// and allowing host stash ops in trusted evaluator builds. A program the scan finds nothing to expand in still
// runs the expansion when `xa-tr-needs-p` sees trait syntax or a binder taking the reserved `__xat_` namespace, so
// Pass A's reserved-name check covers a program of plain `defun` / `defun-local` / `extern-c` forms too, and when
// `xa-ref-needs-p` sees refinement syntax: a `defun`-only unit, or one whose modules a user-macro expansion already
// flattened into `defun`s, skipped `xa-ref-desugar` and failed "Type i64 expects 0 type arguments" on valid specs.
func xaPrepFormsOpts(forms0 any, embed any, allowStash any) any {
	properTop := alAnd(
		pairp(forms0),
		func() any {
			return alAnd(
				pairp(alTail(forms0)),
				func() any {
					return alAnd((!symbolp(alHead(forms0))), func() any { return xaProperListP(forms0) })
				},
			)
		},
	)
	sr := func() any {
		if alTruthy(properTop) {
			return xaFeScanRevForms(
				reverse(forms0),
				func() any { if alTruthy(allowStash) { return 16 }; return 0 }(),
				func() any { if alTruthy(allowStash) { return 16 }; return 0 }(),
				nil,
			)
		} else {
			return nil
		}
	}()
	flags := func() any { if alTruthy(properTop) { return alHead(sr) }; return xaFeScanFormsOpts(forms0, allowStash) }()
	forms := func() any {
		if ((flags & 1) == 0) {
			return forms0
		} else if alTruthy(properTop) {
			return xaNvlApplyTagged(alTail(sr), nil)
		} else {
			return xaNvlForms(forms0)
		}
	}()
	hasmod := (!(alEqual((flags & 2), 0)))
	modded := func() any { if alTruthy(hasmod) { return xaExpandModules(forms) }; return forms }()
	expanded := func() any {
		if alTruthy(hasmod) {
			return xaExpandMacros(modded)
		} else if (!(alEqual((flags & 4), 0))) {
			return xaExpandMacrosBody(modded, 0)
		} else if alTruthy(xaTrNeedsP(modded)) {
			return xaExpandMacrosBody(modded, 0)
		} else if alTruthy(xaRefNeedsP(modded)) {
			return xaExpandMacrosBody(modded, 0)
		} else {
			return modded
		}
	}()
	if alTruthy(embed) {
		return xaPrepEmbedStd(expanded)
	} else {
		return xaPrepCheckReservedStd(expanded)
	}
}

// Standard frontend pipeline running only the passes flagged by `xa-fe-scan-forms-opts`, optionally embedding the stdlib.
func xaPrepFormsWith(forms0 any, embed any) any {
	return xaPrepFormsOpts(forms0, embed, nil)
}

