// [Alien pure view (go) | 115 fns, 0 structs | 0 effectful]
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
func alPut(m any, k, v any) any {
	if mp, ok := m.(map[any]any); ok {
		out := make(map[any]any, len(mp)+1)
		for mk, mv := range mp { out[mk] = mv }
		out[k] = v
		return out
	}
	return m
}

// Prefix of every synthetic rigid parameter a projection over template variables becomes in a check copy.
func xaTratSkolemPfx() any {
	return "__xat_at_"
}

// Tests whether a type expression is a projection: a list headed by a declared associated type name.
func xaTratProjP(x any, ctx any) any {
	return alAnd(
		pairp(x),
		func() any {
			return alAnd(
				symbolp(alHead(x)),
				func() any {
					return alAnd(
						(!(alHead(x) == nil)),
						func() any {
							return xaSbHasP(alCat("at:", stringDowncase(alStr(alHead(x)))), ctx)
						},
					)
				},
			)
		},
	)
}

// Owning trait of an associated type name, or nil.
func xaTratOwner(alow any, ctx any) any {
	h := xaAvlGet(alCat("at:", alow), ctx)
	if (h == nil) {
		return nil
	} else {
		return alTail(h)
	}
}

// Registers each associated type of a trait in the program-wide member namespace.
func xaTratAddNames(assocs any, tlow any, ctx any) any {
	if (pairp(assocs) == nil) {
		return ctx
	} else {
		return xaTratAddNames(
			alTail(assocs),
			tlow,
			xaAvlPut(" ?hasat", true, xaAvlPut(alCat("at:", alHead(alHead(assocs))), tlow, ctx)),
		)
	}
}

// Validates the bounds of an associated type declaration: single-parameter traits already declared.
func xaTratBounds(xs any, adisp any, disp any, ctx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if ((pairp(xs) && symbolp(alHead(xs)) && (!(alHead(xs) == nil)) && (xaTrmpKwP(alHead(xs)) == nil)) == nil) {
		panic(alCat("Trait error: malformed bound of associated type ", alCat(adisp, alCat(" in trait ", disp))))
	} else {
		blow := stringDowncase(alStr(alHead(xs)))
		br := xaTrmpTrec(blow, ctx)
		if ((br == nil) && alTruthy(xaSbHasP(" ?iface", ctx))) {
			return xaTratBounds(alTail(xs), adisp, disp, ctx, alCons(blow, acc))
		} else if (br == nil) {
			panic(alCat("Trait error: unknown trait ", alCat(alStr(alHead(xs)), alCat(" bounding associated type ", adisp))))
		} else {
			_a := xaTrmpChkArity(alStr(alHead(xs)), xaTrmpTrecN(br), 1)
			return xaTratBounds(alTail(xs), adisp, disp, ctx, alCons(blow, acc))
		}
	}
}

// Diagnostic for an associated type name that collides with another declaration.
func xaTratCollide(adisp any, disp any, what any) any {
	panic(alCat("Trait error: associated type ", alCat(adisp, alCat(" of trait ", alCat(disp, alCat(" collides with ", what))))))
}

// Validates the name of one associated type against the Section 3.2 namespace rule.
func xaTratChkName(nm any, adisp any, disp any, tps any, ctx any, seen any) any {
	base := xaTrBaseName(nm)
	mh := xaAvlGet(alCat("m:", nm), ctx)
	ah := xaAvlGet(alCat("at:", nm), ctx)
	if ((xaTrQualNameOkP(nm) == nil) || alTruthy(xaTrReservedNameP(nm)) || alEqual(alAt(adisp, 0), 33)) {
		panic(alCat("Trait error: invalid associated type name ", alCat(adisp, alCat(" in trait ", disp))))
	} else if (alTruthy(xaPrimTypeNameP(base)) || alEqual(base, "record")) {
		return xaTratCollide(adisp, disp, alCat("builtin type ", base))
	} else if alTruthy(xaStrInListP(nm, tps)) {
		return xaTratCollide(adisp, disp, alCat("type parameter ", nm))
	} else if (alTruthy(xaSbHasP(alCat("ty:", nm), ctx)) || alTruthy(xaSbHasP(alCat("tya:", nm), ctx))) {
		return xaTratCollide(adisp, disp, alCat("type ", nm))
	} else if (!(mh == nil)) {
		return xaTratCollide(adisp, disp, alCat("trait ", alTail(mh)))
	} else if (!(ah == nil)) {
		return xaTratCollide(adisp, disp, alCat("trait ", alTail(ah)))
	} else if alTruthy(xaSbHasP(nm, seen)) {
		panic(alCat("Trait error: duplicate associated type ", alCat(adisp, alCat(" in trait ", disp))))
	} else {
		return true
	}
}

// Validates every `(:type Name Bound ...)` entry of a trait into `((name-low disp (bound-low ...)) ...)`.
func xaTratParseDecls(es any, disp any, tlow any, tps any, ctx any, seen any, acc any) any {
	if (pairp(es) == nil) {
		return reverse(acc)
	} else {
		e := alHead(es)
		_sh := func() any {
			if (alTruthy(xaProperListP(e)) &&
				pairp(alTail(e)) &&
				symbolp(nth(1, e)) &&
				(!(nth(1, e) == nil)) &&
				(xaTrmpKwP(nth(1, e)) == nil) &&
				(xaDeclNameBadP(nth(1, e)) == nil)) {
				return true
			} else {
				panic(alCat("Trait error: malformed associated type declaration ", alCat(formatSexp(e), alCat(" in trait ", disp))))
			}
		}()
		adisp := alStr(nth(1, e))
		nm := stringDowncase(adisp)
		_n := xaTratChkName(nm, adisp, disp, tps, ctx, seen)
		bs := xaTratBounds(alTail(alTail(e)), adisp, disp, ctx, nil)
		return xaTratParseDecls(
			alTail(es),
			disp,
			tlow,
			tps,
			ctx,
			xaAvlPut(nm, true, seen),
			alCons([]any{nm, adisp, bs}, acc),
		)
	}
}

// Replacement map of the bare associated type names of a trait (`elem` -> `(Elem a b)`) when `binds` is nil, or
// of an impl's bindings (`elem` -> its bound type) otherwise.
func xaTratBareEnv(assocs any, tps any, binds any, acc any) any {
	if (pairp(assocs) == nil) {
		return acc
	} else {
		a := alHead(assocs)
		rep := func() any { if (binds == nil) { return alCons(alSym(nth(1, a)), xaTrSyms(tps, nil)) }; return xaTratBindOf(alHead(a), binds) }()
		return xaTratBareEnv(
			alTail(assocs),
			tps,
			binds,
			func() any { if (rep == nil) { return acc }; return xaAvlPut(alHead(a), rep, acc) }(),
		)
	}
}

// Bound type of one associated type in an impl's `((name . type) ...)` bindings, or nil.
func xaTratBindOf(nm any, binds any) any {
	if (pairp(binds) == nil) {
		return nil
	} else if alEqual(nm, alHead(alHead(binds))) {
		return alTail(alHead(binds))
	} else {
		return xaTratBindOf(nm, alTail(binds))
	}
}

// Rewrites the bare associated type names of a type expression through `env`, leaving the head of an explicit
// projection in place so `(Elem c)` stays a projection.
func xaTratBareTy(ty any, env any) any {
	if (ty == nil) {
		return ty
	} else if symbolp(ty) {
		h := xaAvlGet(stringDowncase(alStr(ty)), env)
		if (h == nil) {
			return ty
		} else {
			return alTail(h)
		}
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		alTruthy(xaSbHasP(stringDowncase(alStr(alHead(ty))), env))) {
		return alCons(alHead(ty), xaTratBareList(alTail(ty), env, nil))
	} else if pairp(ty) {
		return xaTratBareList(ty, env, nil)
	} else {
		return ty
	}
}

// Spine walk of `xa-trat-bare-ty`, preserving a dotted tail.
func xaTratBareList(xs any, env any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaTrRevOnto(acc, xaTratBareTy1(xs, env))
	} else {
		return xaTratBareList(alTail(xs), env, alCons(xaTratBareTy1(alHead(xs), env), acc))
	}
}

// Indirection keeping `xa-trat-bare-ty` free of non-tail direct self-recursion.
func xaTratBareTy1(ty any, env any) any {
	return xaTratBareTy(ty, env)
}

// Rewrites bare associated type names inside the method entries of a trait (`binds` nil) or the method
// definitions of an impl: signature types directly, and the type annotations of a default body through the
// `xa-tr-dm-subst` walker in its environment mode.
func xaTratExpandBareMs(ms any, assocs any, tps any, binds any) any {
	env := xaTratBareEnv(assocs, tps, binds, nil)
	if (env == nil) {
		return ms
	} else {
		return xaTratBareMsLoop(ms, env, nil)
	}
}

// Rewrites each method entry of `xa-trat-expand-bare-ms`.
func xaTratBareMsLoop(ms any, env any, acc any) any {
	if (pairp(ms) == nil) {
		return reverse(acc)
	} else {
		return xaTratBareMsLoop(alTail(ms), env, alCons(xaTratBareEntry(alHead(ms), env), acc))
	}
}

// Rewrites one method entry: `(def m params -> R body ...)` (default or impl method) or `(m params -> R ...)`.
func xaTratBareEntry(m any, env any) any {
	if (alAnd(
		pairp(m),
		func() any {
			return alAnd(xaProperListP(m), func() any { return (symbolp(alHead(m)) && pairp(alTail(m))) })
		},
	) == nil) {
		return m
	} else if (alTruthy(xaStrIn(xaTrBaseName(stringDowncase(alStr(alHead(m)))), "def", "defun")) &&
		pairp(alTail(alTail(m)))) {
		return alCons(alHead(m), alCons(nth(1, m), xaTratBareSig(alTail(alTail(m)), env, true)))
	} else {
		return alCons(alHead(m), xaTratBareSig(alTail(m), env, nil))
	}
}

// Rewrites `(params -> R rest ...)`: parameter types, the return type and, with `body`, the rest through the
// annotation walker; without it the rest (effects and contracts) is kept.
func xaTratBareSig(xs any, env any, body any) any {
	ps := alHead(xs)
	nps := func() any { if alTruthy(xaProperListP(ps)) { return xaTrDmBinders(ps, nil, xaAvlPut(" ?bare", env, nil), nil) }; return ps }()
	rest := alTail(xs)
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alEqual(alStr(alHead(rest)), "->") &&
		pairp(alTail(rest))) {
		return alCons(nps, alCons(alHead(rest), alCons(xaTratBareTy(nth(1, rest), env), func() any { if alTruthy(body) { return xaTrDmSubst(alTail(alTail(rest)), nil, xaAvlPut(" ?bare", env, nil)) }; return alTail(alTail(rest)) }())))
	} else {
		return alCons(nps, func() any { if alTruthy(body) { return xaTrDmSubst(rest, nil, xaAvlPut(" ?bare", env, nil)) }; return rest }())
	}
}

// The declaration of the associated type a binding names (matched by base name, so a module-qualified trait's
// `m/elem` and an impl's bare `Elem` agree), or nil.
func xaTratFindDecl(nm any, assocs any) any {
	if (assocs == nil) {
		return nil
	} else if alEqual(xaTrBaseName(alHead(alHead(assocs))), xaTrBaseName(nm)) {
		return alHead(assocs)
	} else {
		return xaTratFindDecl(nm, alTail(assocs))
	}
}

// Validates every `(:type Name T)` entry of an impl into `((name-low . T) ...)`: each associated type of the trait
// bound exactly once, by a closed type over the impl's own variables (Section 3.3).
func xaTratParseBindings(es any, trec any, tdisp any, tydisp any, ivs any, ctx any, acc any) any {
	if (pairp(es) == nil) {
		return xaTratChkAllBound(xaTrmpTrecAssocs(trec), acc, tdisp, tydisp)
	} else {
		e := alHead(es)
		_sh := func() any {
			if (alTruthy(xaProperListP(e)) &&
				alEqual(xaListLen(e), 3) &&
				symbolp(nth(1, e)) &&
				(!(nth(1, e) == nil))) {
				return true
			} else {
				panic(alCat("Impl error: malformed associated type binding ", alCat(formatSexp(e), alCat(" in impl of trait ", alCat(tdisp, alCat(" for ", tydisp))))))
			}
		}()
		d := xaTratFindDecl(stringDowncase(alStr(nth(1, e))), xaTrmpTrecAssocs(trec))
		_k := func() any { if (d == nil) { return func() any { panic(alCat("Impl error: trait ", alCat(tdisp, alCat(" has no associated type ", alStr(nth(1, e)))))) }() }; return true }()
		_dup := func() any { if (xaTratBindOf(alHead(d), acc) == nil) { return true }; return func() any { panic(alCat("Impl error: duplicate binding of associated type ", alCat(nth(1, d), alCat(" in impl of trait ", alCat(tdisp, alCat(" for ", tydisp)))))) }() }()
		ty := xaTrExpTy(nth(2, e), ivs, ctx)
		_v := xaTratChkBinding(nth(2, e), nth(1, d), ivs, ctx)
		_ve := xaTratChkBinding(ty, nth(1, d), ivs, ctx)
		return xaTratParseBindings(
			alTail(es),
			trec,
			tdisp,
			tydisp,
			ivs,
			ctx,
			alCons(alCons(alHead(d), ty), acc),
		)
	}
}

// Fails when an impl leaves an associated type of its trait unbound.
func xaTratChkAllBound(assocs any, binds any, tdisp any, tydisp any) any {
	if (assocs == nil) {
		return reverse(binds)
	} else if (xaTratBindOf(alHead(alHead(assocs)), binds) == nil) {
		panic(alCat("Impl error: impl of trait ", alCat(tdisp, alCat(" for ", alCat(tydisp, alCat(" does not bind associated type ", nth(1, alHead(assocs))))))))
	} else {
		return xaTratChkAllBound(alTail(assocs), binds, tdisp, tydisp)
	}
}

// Tests whether a type alias name is a refinement alias `(type Port (i64 p pred))`.
func xaTratRefinedAliasP(nm any, ctx any) any {
	h := xaAvlGet(alCat("tyar:", nm), ctx)
	return alAnd(h, func() any { return alTail(h) })
}

// Validates the shape of one associated type binding: no uniqueness annotation, no effect, length or row
// variable the impl does not declare (it declares none), and no refined alias.
func xaTratChkBinding(ty any, adisp any, ivs any, ctx any) any {
	return xaTratChkBindLoop([]any{ty}, ty, adisp, ivs, ctx)
}

// Diagnostic for a binding naming an undeclared variable.
func xaTratUndeclared(whole any, x any) any {
	panic(alCat("Type error: associated type binding ", alCat(formatSexp(whole), alCat(" names undeclared variable ", alStr(x)))))
}

// Explicit-stack walk of `xa-trat-chk-binding` over the type positions of a binding.
func xaTratChkBindLoop(stk any, whole any, adisp any, ivs any, ctx any) any {
	if (stk == nil) {
		return true
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if ((x == nil) || numberp(x) || stringp(x)) {
			return xaTratChkBindLoop(rem, whole, adisp, ivs, ctx)
		} else if symbolp(x) {
			_s := xaTratChkBindSym(x, whole, adisp, ivs, ctx)
			return xaTratChkBindLoop(rem, whole, adisp, ivs, ctx)
		} else if (alAnd(
			pairp(x),
			func() any {
				return alAnd(xaProperListP(x), func() any { return (symbolp(alHead(x)) && (!(alHead(x) == nil))) })
			},
		) == nil) {
			return xaTratUndeclared(whole, formatSexp(x))
		} else {
			return xaTratChkBindLoop(
				xaAppendFast(xaTratBindKids(x, whole, adisp, ivs, ctx), rem),
				whole,
				adisp,
				ivs,
				ctx,
			)
		}
	}
}

// Pushes the type positions of one compound binding type onto the walk stack, after checking its head.
func xaTratBindKids(x any, whole any, adisp any, ivs any, ctx any) any {
	h := stringDowncase(alStr(alHead(x)))
	if alEqual(alAt(h, 0), 33) {
		panic(alCat("Type error: associated type ", alCat(adisp, " cannot be bound to a unique type")))
	} else if alEqual(h, "quote") {
		return nil
	} else if alEqual(h, "record") {
		return xaTratBindRecKids(x, whole)
	} else if (alEqual(h, "dyn") && alEqual(xaListLen(x), 2)) {
		return xaTratBindDynKids(nth(1, x), whole, adisp, ctx)
	} else if alTruthy(xaTrdynNameP(h)) {
		return xaTratDynEffKids(alTail(x), nil)
	} else if (!(xaVecnParse(x) == nil)) {
		pr := xaVecnParse(x)
		if (xaVecnLenOkP(nth(2, pr)) == nil) {
			return xaTratUndeclared(whole, nth(2, pr))
		} else if alEqual(nth(0, pr), "vec") {
			return []any{nth(1, pr)}
		} else {
			return nil
		}
	} else if (alEqual(h, "fn") && pairp(alTail(x)) && alTruthy(xaProperListP(nth(1, x)))) {
		return xaAppendFast(nth(1, x), xaTratFnTail(alTail(alTail(x))))
	} else if alTruthy(xaTratRefinedAliasP(h, ctx)) {
		panic(alCat("Type error: associated type ", alCat(adisp, alCat(" cannot be bound to the refined alias ", alCat(alStr(alHead(x)), "; bind its base type")))))
	} else if (alTruthy(xaBuiltinTypeCtorP(h)) ||
		alTruthy(xaSbHasP(alCat("ty:", h), ctx)) ||
		alTruthy(xaSbHasP(alCat("tya:", h), ctx)) ||
		alTruthy(xaSbHasP(alCat("at:", h), ctx))) {
		return alTail(x)
	} else {
		return xaTratUndeclared(whole, formatSexp(alHead(x)))
	}
}

// Wave-T15 A+B: type positions of a structural record binding `(record (:k T) ... [&open])`: its field types (the
// field grammar checked by `xa-rec-parse`). A binding names no row variable (Section 3.3), not even an impl variable.
func xaTratBindRecKids(x any, whole any) any {
	rv := xaRecPRow(xaRecParse(x))
	if (!(rv == nil)) {
		return xaTratUndeclared(whole, rv)
	} else {
		return xaRecRawFieldTypes(x)
	}
}

// Type positions of a `(dyn spec)` associated type binding: validates the spec's trait and collects its effect
// arguments and associated-type binding values for the binding walk.
func xaTratBindDynKids(spec any, whole any, adisp any, ctx any) any {
	p := xaTrdynSpecParse(spec)
	tlow := nth(0, p)
	_k := func() any { if (xaTrmpTrec(tlow, ctx) == nil) { return func() any { panic(alCat("Type error: unknown trait ", alCat(tlow, " in a dyn type"))) }() }; return true }()
	return xaTratDynEffKids(nth(1, p), xaTratDynValKids(nth(2, p), nil))
}

// Collects the value types of `(name . type)` associated-type bindings inside a `(dyn ...)` spec.
func xaTratDynValKids(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaTratDynValKids(alTail(bs), alCons(alTail(alHead(bs)), acc))
	}
}

// Flattens `(dyn ...)` effect arguments (bare `!cap` or `(!cap1 !cap2)`) onto `acc` for symbol validation.
func xaTratDynEffKids(es any, acc any) any {
	if (es == nil) {
		return acc
	} else if pairp(alHead(es)) {
		return xaTratDynEffKids(alTail(es), xaAppendFast(alHead(es), acc))
	} else {
		return xaTratDynEffKids(alTail(es), alCons(alHead(es), acc))
	}
}

// Type positions of a function type's tail `(R [effects])`: the return type, and each effect token of a
// concrete effect list on its own (so `(!io !fs)` is read as effects, never as a unique type).
func xaTratFnTail(xs any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if (pairp(alTail(xs)) &&
		pairp(nth(1, xs)) &&
		alTruthy(xaProperListP(nth(1, xs))) &&
		symbolp(alHead(nth(1, xs))) &&
		alTruthy(xaSymBangP(alHead(nth(1, xs))))) {
		return alCons(alHead(xs), xaAppendFast(nth(1, xs), alTail(alTail(xs))))
	} else {
		return xs
	}
}

// Checks one symbol in a type position of a binding: a declared or builtin type, an impl variable, a projection
// head or a concrete capability; a uniqueness annotation or any other name is rejected.
func xaTratChkBindSym(x any, whole any, adisp any, ivs any, ctx any) any {
	raw := alStr(x)
	low := stringDowncase(raw)
	if alEqual(alAt(raw, 0), 33) {
		k := xaEffTokenName(x)
		if alEq(k, alSym("cap")) {
			return true
		} else if (k == nil) {
			panic(alCat("Type error: associated type ", alCat(adisp, " cannot be bound to a unique type")))
		} else {
			return xaTratUndeclared(whole, raw)
		}
	} else if alTruthy(xaTratRefinedAliasP(low, ctx)) {
		panic(alCat("Type error: associated type ", alCat(adisp, alCat(" cannot be bound to the refined alias ", alCat(raw, "; bind its base type")))))
	} else if (alTruthy(xaStrInListP(low, ivs)) ||
		alTruthy(xaPrimTypeNameP(low)) ||
		alTruthy(xaSbHasP(alCat("ty:", low), ctx)) ||
		alTruthy(xaSbHasP(alCat("tya:", low), ctx)) ||
		alTruthy(xaSbHasP(alCat("at:", low), ctx)) ||
		alTruthy(xaTrdynNameP(low)) ||
		alTruthy(xaStrIn(low, "t", "nil"))) {
		return true
	} else {
		return xaTratUndeclared(whole, raw)
	}
}

// Records a `(type Name body)` alias name for the namespace checks (`tya:`), and `tyar:` when its body is a
// refinement `(Base var pred)` or mentions any refined alias, which an associated type binding may not name.
func xaTratNoteAlias(f any, disp any, ctx any) any {
	low := stringDowncase(disp)
	hdr := nth(1, f)
	tps := func() any { if pairp(hdr) { return xaStrListToAvl(xaTrHdrTvs(alTail(hdr), nil), nil) }; return nil }()
	b := func() any { if pairp(alTail(alTail(f))) { return nth(2, f) }; return nil }()
	ref := alAnd(
		pairp(b),
		func() any {
			return alAnd(
				xaProperListP(b),
				func() any {
					return (alEqual(xaListLen(b), 3) && symbolp(nth(1, b)) && pairp(nth(2, b)))
				},
			)
		},
	)
	return xaAvlPut(
		alCat("tyar:", low),
		alOr(
			ref,
			func() any {
				return alOr(
					xaTratRefinedAliasP(low, ctx),
					func() any {
						return xaTratTyHasRefP([]any{b}, tps, nil, ctx)
					},
				)
			},
		),
		xaAvlPut(alCat("tya:", low), disp, ctx),
	)
}

// Diagnostic of an exhausted shared work budget.
func xaTratBudgetErr(tlow any, ctx any) any {
	panic(alCat("Type error: trait resolution for ", alCat(xaTrTraitDisp(tlow, ctx), " exceeded its work budget")))
}

// Normalizes every projection inside a type expression whose arguments select an impl: `self` (an impl's own
// `(trait patterns bindings)` while it is being lowered) first, then the concrete `ab:` bindings and the
// parameterized `pp:` records. A projection no impl selects is kept (abstract), with normalized arguments.
// Returns the normalized type; the work budget and the active-path visited set fail closed on a cycle.
func xaTratNormalize(ty any, ctx any, self any) any {
	if ((pairp(ty) == nil) || (xaTratHasProjP(ty, ctx) == nil)) {
		return ty
	} else {
		return alHead(xaTratNorm(ty, ctx, self, xaTrmpBudget(), nil))
	}
}

// Tests whether a type expression contains any projection.
func xaTratHasProjP(ty any, ctx any) any {
	return xaTratHasProjLoop([]any{ty}, ctx)
}

// Explicit-stack walk of `xa-trat-has-proj-p`.
func xaTratHasProjLoop(stk any, ctx any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaTratHasProjLoop(alTail(stk), ctx)
	} else if alTruthy(xaTratProjP(alHead(stk), ctx)) {
		return true
	} else {
		return xaTratHasProjLoop(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), ctx)
	}
}

// Normalizes one type under a budget and a visited path, returning `(type . budget)`.
func xaTratNorm(ty any, ctx any, self any, bud any, path any) any {
	if (pairp(ty) == nil) {
		return alCons(ty, bud)
	} else if alTruthy(xaTratProjP(ty, ctx)) {
		ra := xaTratNormList(alTail(ty), ctx, self, bud, path, nil)
		return xaTratNormProj(alCons(alHead(ty), alHead(ra)), ctx, self, alTail(ra), path)
	} else {
		ra := xaTratNormList(ty, ctx, self, bud, path, nil)
		return alCons(alHead(ra), alTail(ra))
	}
}

// Normalizes each element of a list, threading the budget; returns `(list . budget)` (a dotted tail is kept).
func xaTratNormList(xs any, ctx any, self any, bud any, path any, acc any) any {
	if (xs == nil) {
		return alCons(reverse(acc), bud)
	} else if (pairp(xs) == nil) {
		return alCons(xaTrRevOnto(acc, xs), bud)
	} else {
		r := xaTratNorm1(alHead(xs), ctx, self, bud, path)
		return xaTratNormList(alTail(xs), ctx, self, alTail(r), path, alCons(alHead(r), acc))
	}
}

// Indirection keeping `xa-trat-norm` free of non-tail direct self-recursion.
func xaTratNorm1(ty any, ctx any, self any, bud any, path any) any {
	return xaTratNorm(ty, ctx, self, bud, path)
}

// Resolves one projection whose arguments are already normalized: the bound type of the impl its arguments
// select, normalized in turn; the projection itself when no impl is selected.
func xaTratNormProj(p any, ctx any, self any, bud any, path any) any {
	alow := stringDowncase(alStr(alHead(p)))
	tlow := xaTratOwner(alow, ctx)
	trec := xaTrmpTrec(tlow, ctx)
	_ar := xaTrmpChkArity(alStr(alHead(p)), xaTrmpTrecN(trec), xaListLen(alTail(p)))
	key := alCat("normalize|", xaTrK3(tlow, formatSexp(xaTrmpKeys(alTail(p), nil)), alow))
	_b := func() any { if (bud <= 0) { return xaTratBudgetErr(tlow, ctx) }; return true }()
	_c := func() any { if alTruthy(xaStrInListP(key, path)) { return func() any { panic(alCat("Type error: trait resolution for ", alCat(xaTrTraitDisp(tlow, ctx), " is cyclic"))) }() }; return true }()
	hit := xaTratLookup(alow, tlow, alTail(p), ctx, self)
	if (hit == nil) {
		return alCons(p, (bud - 1))
	} else {
		return xaTratNorm1(hit, ctx, self, (bud - 1), alCons(key, path))
	}
}

// Bound type of associated type `alow` at the argument tuple `tys` of trait `tlow`, or nil when no impl matches.
func xaTratLookup(alow any, tlow any, tys any, ctx any, self any) any {
	sh := func() any { if (alTruthy(self) && alEqual(nth(0, self), tlow)) { return xaTrmpPatsMatch(nth(1, self), tys, nil) }; return alSym("fail") }()
	ident := func() any { if alTruthy(xaTrmpClosedTupleP(tys)) { return xaTrmpTupleIdent(tys) }; return nil }()
	ab := func() any { if (ident == nil) { return nil }; return xaAvlGet(alCat("ab:", xaTrK2(tlow, ident)), ctx) }()
	if (alEq(sh, alSym("fail")) == nil) {
		return xaTratBoundIn(alow, nth(2, self), sh)
	} else if (!(ab == nil)) {
		return xaTratMustBind(alow, tlow, tys, xaTratBoundIn(alow, alTail(ab), nil), ctx)
	} else if (alTruthy(ident) && alTruthy(xaSbHasP(alCat("i:", xaTrK2(tlow, ident)), ctx))) {
		return xaTratMustBind(alow, tlow, tys, nil, ctx)
	} else {
		return xaTratLookupPp(alow, tys, xaTrmpPpOf(tlow, ctx), ctx)
	}
}

// A selected impl that lacks the binding (an impl seeded from a sibling unit whose own compile rejects it) fails
// with the same diagnostic that compile reports, whichever unit is built first.
func xaTratMustBind(alow any, tlow any, tys any, b any, ctx any) any {
	if (b == nil) {
		panic(alCat("Impl error: impl of trait ", alCat(xaTrTraitDisp(tlow, ctx), alCat(" for ", alCat(func() any { if (alTail(tys) == nil) { return xaTrTyShow(alHead(tys)) }; return xaTrmpTupleShow(tys) }(), alCat(" does not bind associated type ", alow))))))
	} else {
		return b
	}
}

// Searches the parameterized impls of a trait for one whose patterns match a tuple.
func xaTratLookupPp(alow any, tys any, pps any, ctx any) any {
	if (pps == nil) {
		return nil
	} else {
		env := xaTrmpPatsMatch(alHead(alHead(pps)), tys, nil)
		if alEq(env, alSym("fail")) {
			return xaTratLookupPp(alow, tys, alTail(pps), ctx)
		} else if (alTruthy(xaTrmpClosedTupleP(tys)) &&
			(xaTrHasCpsP(nth(1, alHead(pps)), xaTrEnvTys(nth(1, alHead(pps)), env, nil), ctx, 1) == nil)) {
			panic(alCat("Type error: types ", alCat(xaTrmpTupleShow(tys), alCat(" do not satisfy the element constraints of the impl that would bind associated type ", alow))))
		} else {
			return xaTratBoundIn(alow, nth(3, alHead(pps)), env)
		}
	}
}

// One binding of an impl's bindings, instantiated at the pattern environment `env` (nil when none).
func xaTratBoundIn(alow any, binds any, env any) any {
	b := xaTratBindOfBase(alow, binds)
	if (b == nil) {
		return nil
	} else if (env == nil) {
		return b
	} else {
		return xaTrSubstEnv(b, env)
	}
}

// One binding by base name.
func xaTratBindOfBase(nm any, binds any) any {
	if (pairp(binds) == nil) {
		return nil
	} else if alEqual(xaTrBaseName(alHead(alHead(binds))), xaTrBaseName(nm)) {
		return alTail(alHead(binds))
	} else {
		return xaTratBindOfBase(nm, alTail(binds))
	}
}

// Normalizes the projections of a type the rewriter computed; inside a template's abstract check copy (`" ?abs"`)
// a projection still open over the template's variables becomes its synthetic rigid parameter, or the type an
// equality constraint (`" ?eqs"`) fixes it to. The identity when the program declares no associated type. The
// type parameters still bound in `tps` are protected while impls are selected (`xa-trmp-norm-prot`).
func xaTratFixTy(ty any, tps any, ctx any) any {
	if ((pairp(ty) == nil) || (xaSbHasP(" ?hasat", ctx) == nil)) {
		return ty
	} else {
		n := xaTrmpNormProt(ty, tps, ctx)
		if alTruthy(xaTrAbsP(tps)) {
			return xaTratSkolemize(n, tps, ctx)
		} else {
			return n
		}
	}
}

// Replaces every open projection of a normalized type by its equality-constrained type or synthetic parameter.
func xaTratSkolemize(ty any, tps any, ctx any) any {
	if (pairp(ty) == nil) {
		return ty
	} else if (alTruthy(xaTratProjP(ty, ctx)) && alTruthy(xaTrTyOpenP(ty, tps))) {
		eh := xaAvlGet(" ?eqs", tps)
		hit := func() any { if (eh == nil) { return nil }; return xaTratEqLookup(xaTrTyKey(ty), alTail(eh)) }()
		if (hit == nil) {
			return alSym(xaTratSkolemName(ty))
		} else if alTruthy(xaAvlGet(" ?eqv", tps)) {
			return hit
		} else {
			return xaTratSkolemize1(hit, xaAvlPut(" ?eqv", true, tps), ctx)
		}
	} else {
		return xaTratSkolemList(ty, tps, ctx, nil)
	}
}

// Spine walk of `xa-trat-skolemize`.
func xaTratSkolemList(xs any, tps any, ctx any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) == nil) {
		return xaTrRevOnto(acc, xs)
	} else {
		return xaTratSkolemList(alTail(xs), tps, ctx, alCons(xaTratSkolemize1(alHead(xs), tps, ctx), acc))
	}
}

// Indirection keeping `xa-trat-skolemize` free of non-tail direct self-recursion.
func xaTratSkolemize1(ty any, tps any, ctx any) any {
	return xaTratSkolemize(ty, tps, ctx)
}

// Type an equality constraint `((projection-key . T) ...)` fixes a projection to, or nil.
func xaTratEqLookup(k any, eqs any) any {
	if (eqs == nil) {
		return nil
	} else if alEqual(k, alHead(alHead(eqs))) {
		return alTail(alHead(eqs))
	} else {
		return xaTratEqLookup(k, alTail(eqs))
	}
}

// Name of the synthetic rigid parameter of a projection: `__xat_at_<name>_<arg>...` (z-encoded components), so
// equal projections share one name and no user name can take it (`__xat_` is reserved).
func xaTratSkolemName(p any) any {
	return alCat(xaTratSkolemPfx(), alCat(xaTrZenc(alStr(alHead(p))), xaTratSkolemArgs(alTail(p), "")))
}

// Appends `_<component>` per projection argument.
func xaTratSkolemArgs(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else {
		c := xaTrTyComp(alHead(xs))
		return xaTratSkolemArgs(
			alTail(xs),
			alCat(acc, alCat("_", func() any { if (c == nil) { return xaTrZenc(formatSexp(alHead(xs))) }; return c }())),
		)
	}
}

// Open projections of a form (signature and body), deduplicated by key: the synthetic parameters a check copy
// declares.
func xaTratCollectProjs(stk any, tps any, ctx any, seen any, acc any) any {
	if (stk == nil) {
		return reverse(acc)
	} else if (pairp(alHead(stk)) == nil) {
		return xaTratCollectProjs(alTail(stk), tps, ctx, seen, acc)
	} else if (alTruthy(xaTratProjP(alHead(stk), ctx)) && alTruthy(xaTrTyOpenP(alHead(stk), tps))) {
		k := xaTrTyKey(alHead(stk))
		return xaTratCollectProjs(
			alTail(stk),
			tps,
			ctx,
			xaAvlPut(k, true, seen),
			func() any { if alTruthy(xaSbHasP(k, seen)) { return acc }; return alCons(alHead(stk), acc) }(),
		)
	} else if (symbolp(alHead(alHead(stk))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(stk)))), "__xa_uniq") &&
		pairp(alTail(alHead(stk))) &&
		pairp(alTail(alTail(alHead(stk)))) &&
		pairp(alTail(alTail(alTail(alHead(stk)))))) {
		q := nth(3, alHead(stk))
		return xaTratCollectProjs(
			alCons(nth(2, alHead(stk)), func() any {
				if (pairp(q) &&
					symbolp(alHead(q)) &&
					alEqual(stringDowncase(alStr(alHead(q))), "quote") &&
					pairp(alTail(q))) {
					return alCons(nth(1, q), alTail(stk))
				} else {
					return alTail(stk)
				}
			}()),
			tps,
			ctx,
			seen,
			acc,
		)
	} else if (symbolp(alHead(alHead(stk))) && alEqual(stringDowncase(alStr(alHead(alHead(stk)))), "quote")) {
		return xaTratCollectProjs(alTail(stk), tps, ctx, seen, acc)
	} else {
		return xaTratCollectProjs(
			alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))),
			tps,
			ctx,
			seen,
			acc,
		)
	}
}

// Adds each synthetic parameter of `projs` (not fixed by an equality constraint) to the abstract mode map with the
// bounds its associated type declares, returning `(mode-map . header-symbols)`. A projection that normalized to a
// plain type (the binding of the parameterized impl a default method's check copy belongs to) needs none.
func xaTratAddSkolems(projs any, tps any, ctx any, hs any) any {
	if (projs == nil) {
		return alCons(tps, reverse(hs))
	} else if (pairp(alHead(projs)) == nil) {
		return xaTratAddSkolems(alTail(projs), tps, ctx, hs)
	} else {
		return xaTratAddSkolems1(projs, tps, ctx, hs)
	}
}

// One projection of `xa-trat-add-skolems`.
func xaTratAddSkolems1(projs any, tps any, ctx any, hs any) any {
	p := alHead(projs)
	eh := xaAvlGet(" ?eqs", tps)
	fixed := alAnd(eh, func() any { return xaTratEqLookup(xaTrTyKey(p), alTail(eh)) })
	nm := xaTratSkolemName(p)
	bs := xaTratAssocBounds(stringDowncase(alStr(alHead(p))), ctx)
	if (alTruthy(fixed) || alTruthy(xaStrInListP(nm, xaTratSymNames(hs, nil)))) {
		return xaTratAddSkolems(alTail(projs), tps, ctx, hs)
	} else {
		return xaTratAddSkolems(alTail(projs), xaAvlPut(nm, bs, tps), ctx, alCons(alSym(nm), hs))
	}
}

// Lowercase names of a symbol list.
func xaTratSymNames(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else {
		return xaTratSymNames(alTail(xs), alCons(stringDowncase(alStr(alHead(xs))), acc))
	}
}

// Declared bounds of an associated type (lowercase trait names), from its owning trait's record.
func xaTratAssocBounds(alow any, ctx any) any {
	tlow := xaTratOwner(alow, ctx)
	trec := func() any { if (tlow == nil) { return nil }; return xaTrmpTrec(tlow, ctx) }()
	d := func() any { if (trec == nil) { return nil }; return xaTratFindDecl(alow, xaTrmpTrecAssocs(trec)) }()
	if (d == nil) {
		return nil
	} else {
		return nth(2, d)
	}
}

// Substitution through a specialization's or check copy's `" ?sub"` map, then projection fixing through its
// `" ?fix"` entry `(ctx . mode-map)`: the instantiation of every local annotation of a rewritten body.
func xaTratSubstSub(ty any, sub any) any {
	r := xaTrSubstEnv(ty, sub)
	fx := xaAvlGet(" ?fix", sub)
	if (fx == nil) {
		return r
	} else {
		return xaTratFixTy(r, alTail(alTail(fx)), alHead(alTail(fx)))
	}
}

// Pushes the field value types of a `(record ...)` / `(!record ...)` form onto `stk`, stopping at `&open` so a
// row variable is never mistaken for a refined alias.
func xaTratRecRefKids(items any, stk any) any {
	if (pairp(items) == nil) {
		return stk
	} else if alTruthy(xaRecSymIsP(alHead(items), "&open")) {
		return stk
	} else {
		it := alHead(items)
		return xaTratRecRefKids(
			alTail(items),
			func() any {
				if ((pairp(it) && pairp(alTail(it))) == nil) {
					return stk
				} else if pairp(alTail(alTail(it))) {
					return alCons(nth(2, it), stk)
				} else {
					return alCons(nth(1, it), stk)
				}
			}(),
		)
	}
}

// Explicit-stack test of whether a type expression mentions any refined alias in `ctx` (outside `tps` and
// quoted singleton symbols) or contains an inline refinement `(Base var pred)` when `tnames` is provided.
func xaTratTyHasRefP(stk any, tps any, tnames any, ctx any) any {
	if (stk == nil) {
		return nil
	} else {
		x := alHead(stk)
		rem := alTail(stk)
		if ((x == nil) || numberp(x) || stringp(x)) {
			return xaTratTyHasRefP(rem, tps, tnames, ctx)
		} else if symbolp(x) {
			low := stringDowncase(alStr(x))
			if ((alAnd(tps, func() any { return xaSbHasP(low, tps) }) == nil) &&
				alTruthy(xaTratRefinedAliasP(low, ctx))) {
				return true
			} else {
				return xaTratTyHasRefP(rem, tps, tnames, ctx)
			}
		} else if (alAnd(
			pairp(x),
			func() any {
				return alAnd(xaProperListP(x), func() any { return (symbolp(alHead(x)) && (!(alHead(x) == nil))) })
			},
		) == nil) {
			return xaTratTyHasRefP(rem, tps, tnames, ctx)
		} else {
			h := stringDowncase(alStr(alHead(x)))
			if (alEqual(h, "quote") || alEqual(h, "struct")) {
				return xaTratTyHasRefP(rem, tps, tnames, ctx)
			} else if (alTruthy(tnames) && alEqual(xaRefSpecKind(x, tnames, tps), 2)) {
				return true
			} else if ((alAnd(tps, func() any { return xaSbHasP(h, tps) }) == nil) &&
				alTruthy(xaTratRefinedAliasP(h, ctx))) {
				return true
			} else if alTruthy(xaRecTypeP(x)) {
				return xaTratTyHasRefP(xaTratRecRefKids(alTail(x), rem), tps, tnames, ctx)
			} else if (alEqual(h, "fn") && pairp(alTail(x)) && alTruthy(xaProperListP(nth(1, x)))) {
				return xaTratTyHasRefP(
					xaAppendFast(nth(1, x), xaAppendFast(xaTratFnTail(alTail(alTail(x))), rem)),
					tps,
					tnames,
					ctx,
				)
			} else {
				return xaTratTyHasRefP(xaAppendFast(alTail(x), rem), tps, tnames, ctx)
			}
		}
	}
}

// Collects `(name-low tpset body)` for every `(type ...)` and `__xa_type_meta` in `forms`, seeding `tyar:` for
// any foreign `__xa_type_meta` already marked refined. Returns `(aliases . ctx)`.
func xaTratRefCollect(forms any, acc any, ctx any) any {
	if (pairp(forms) == nil) {
		return alCons(acc, ctx)
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "type") &&
			alTruthy(xaProperListP(f)) &&
			alEqual(xaListLen(f), 3)) {
			disp := xaTrHdrDisp(nth(1, f))
			if (disp == nil) {
				return xaTratRefCollect(alTail(forms), acc, ctx)
			} else {
				tps := func() any { if pairp(nth(1, f)) { return xaStrListToAvl(xaTrHdrTvs(alTail(nth(1, f)), nil), nil) }; return nil }()
				return xaTratRefCollect(alTail(forms), alCons([]any{stringDowncase(disp), tps, nth(2, f)}, acc), ctx)
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(stringDowncase(alStr(alHead(f))), "__xa_type_meta") &&
			alTruthy(xaProperListP(f)) &&
			(xaListLen(f) >= 5) &&
			stringp(nth(1, f))) {
			low := stringDowncase(nth(1, f))
			tps := xaStrListToAvl(xaTrMetaTps(nth(3, f), nil), nil)
			ctx1 := func() any { if (alEqual(xaListLen(f), 6) && (!(nth(5, f) == nil))) { return xaAvlPut(alCat("tyar:", low), true, ctx) }; return ctx }()
			return xaTratRefCollect(alTail(forms), alCons([]any{low, tps, nth(4, f)}, acc), ctx1)
		} else {
			return xaTratRefCollect(alTail(forms), acc, ctx)
		}
	}
}

// One pass of the `tyar:` fixed point over `aliases`, returning `(changed-p . ctx)`.
func xaTratRefStep(aliases any, tnames any, ctx any, chg any) any {
	if (aliases == nil) {
		return alCons(chg, ctx)
	} else {
		a := alHead(aliases)
		low := nth(0, a)
		if (alTruthy(xaTratRefinedAliasP(low, ctx)) ||
			(xaTratTyHasRefP([]any{nth(2, a)}, nth(1, a), tnames, ctx) == nil)) {
			return xaTratRefStep(alTail(aliases), tnames, ctx, chg)
		} else {
			return xaTratRefStep(alTail(aliases), tnames, xaAvlPut(alCat("tyar:", low), true, ctx), true)
		}
	}
}

// Iterates `xa-trat-ref-step` until no new alias becomes refined, making `tyar:` independent of declaration order.
func xaTratRefFp(aliases any, tnames any, ctx any) any {
	r := xaTratRefStep(aliases, tnames, ctx, nil)
	if alTruthy(alHead(r)) {
		return xaTratRefFp(aliases, tnames, alTail(r))
	} else {
		return alTail(r)
	}
}

// Seeds `ctx` with `tyar:` for every direct and transitive refined alias in `forms00` (and any seeded `ifm`
// stashed under `" ?ifm"`), computed as a fixed point before `xa-ref-desugar` strips refinement predicates.
func xaTratRefinedSeedInto(forms00 any, ctx any) any {
	tnames := xaRefCollectTnames(forms00, nil)
	c0 := xaTratRefinedPut(xaRefRefinedNames(forms00), ctx)
	ifmh := func() any { if (ctx == nil) { return nil }; return xaAvlGet(" ?ifm", ctx) }()
	col0 := func() any { if (ifmh == nil) { return alCons(nil, c0) }; return xaTratRefCollect(alTail(ifmh), nil, c0) }()
	col := xaTratRefCollect(forms00, alHead(col0), alTail(col0))
	if (alHead(col) == nil) {
		return alTail(col)
	} else {
		return xaTratRefFp(alHead(col), tnames, alTail(col))
	}
}

// Seed context marking the program's refined aliases (`tyar:`), read from the forms before `xa-ref-desugar`
// rewrites each into a plain alias, so Pass A can reject an associated type bound to one; nil when there is none.
func xaTratRefinedSeed(forms00 any) any {
	return xaTratRefinedSeedInto(forms00, nil)
}

// Puts `tyar:<name>` for each refined alias name.
func xaTratRefinedPut(ns any, ctx any) any {
	if (ns == nil) {
		return ctx
	} else {
		return xaTratRefinedPut(alTail(ns), xaAvlPut(alCat("tyar:", alHead(ns)), true, ctx))
	}
}

// Collects `assoc-name -> trait-arity` from Pass A's context keys into an AVL map for macro-time validation.
func xaTratMacAssocLoop(ks any, ctx any, acc any) any {
	if (ks == nil) {
		return acc
	} else if ((alLen(alHead(ks)) > 3) && alEqual(alSub(alHead(ks), 0, 3), "at:")) {
		nm := alSub(alHead(ks), 3, alLen(alHead(ks)))
		tlow := alTail(xaAvlGet(alHead(ks), ctx))
		trec := xaTrmpTrec(tlow, ctx)
		ar := func() any { if (trec == nil) { return 0 }; return xaTrmpTrecN(trec) }()
		return xaTratMacAssocLoop(alTail(ks), ctx, xaAvlPut(nm, ar, acc))
	} else {
		return xaTratMacAssocLoop(alTail(ks), ctx, acc)
	}
}

// Attaches Pass A's declared associated types (`__assoc_types`) to macro table `stbl` so `let` binder
// validation defers associated-type projections `(Assoc T ...)` until Pass B normalizes or skolemizes them.
func xaTratMacAssocMap(pa any, stbl any) any {
	if ((pa == nil) || (xaSbHasP(" ?hasat", alTail(pa)) == nil)) {
		return stbl
	} else {
		atmap := xaTratMacAssocLoop(xaAvlKeysStk([]any{alTail(pa)}, nil), alTail(pa), nil)
		if (atmap == nil) {
			return stbl
		} else {
			return xaAvlPut("__assoc_types", atmap, stbl)
		}
	}
}

// Adds the associated type names a module trait declares to the module's type scope (arity: the trait's own
// parameter count), so a bare `Elem` or a projection `(Elem c)` written in the module or by an importer
// resolves to the one member `m/elem`, as a module struct or alias name does.
func xaTratModAssocTypes(f any, typmap any) any {
	n := func() any { if (pairp(alTail(f)) && pairp(nth(1, f))) { return xaListLen(alTail(nth(1, f))) }; return 0 }()
	return xaTratModAssocLoop(
		func() any { if pairp(alTail(f)) { return alTail(alTail(f)) }; return nil }(),
		n,
		typmap,
	)
}

// Walks the trait body entries of `xa-trat-mod-assoc-types`.
func xaTratModAssocLoop(es any, n any, typmap any) any {
	if (pairp(es) == nil) {
		return typmap
	} else if (alTruthy(xaTrmpAssocEntryP(alHead(es))) &&
		pairp(alTail(alHead(es))) &&
		symbolp(nth(1, alHead(es))) &&
		(!(nth(1, alHead(es)) == nil))) {
		return xaTratModAssocLoop(
			alTail(es),
			n,
			xaAvlPut(stringDowncase(alStr(nth(1, alHead(es)))), n, typmap),
		)
	} else {
		return xaTratModAssocLoop(alTail(es), n, typmap)
	}
}

// Fails closed when an associated type takes the name of a definition, macro or FFI import of this unit, exactly
// as a trait method may not (`xa-tr-chk-collisions`).
func xaTratChkDefCollisions(ks any, ctx any) any {
	if (ks == nil) {
		return true
	} else if ((alLen(alHead(ks)) > 3) && alEqual(alSub(alHead(ks), 0, 3), "at:")) {
		nm := alSub(alHead(ks), 3, alLen(alHead(ks)))
		if (alTruthy(xaSbHasP(alCat("f:", nm), ctx)) ||
			alTruthy(xaSbHasP(alCat("g:", nm), ctx)) ||
			alTruthy(xaSbHasP(alCat("x:", nm), ctx))) {
			panic(alCat("Trait error: associated type ", alCat(nm, alCat(" of trait ", alCat(alTail(xaAvlGet(alHead(ks), ctx)), alCat(" collides with the definition of ", alCat(nm, " in this unit")))))))
		} else {
			return xaTratChkDefCollisions(alTail(ks), ctx)
		}
	} else {
		return xaTratChkDefCollisions(alTail(ks), ctx)
	}
}

// Associated type names declared by the unit's own trait forms and by the meta2 records of its sibling interface,
// as an AVL set: a projection over one of them in an `S` line is a template detail no sibling can resolve.
func xaTratIfaceNames(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(forms)))), "trait")) {
		return xaTratIfaceNames(alTail(forms), xaTratIfaceDeclNames(alTail(alTail(alHead(forms))), acc))
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(stringDowncase(alStr(alHead(alHead(forms)))), "__xa_trait_meta2")) {
		return xaTratIfaceNames(alTail(forms), xaTratIfaceMetaNames(xaNthSafe(6, alHead(forms)), acc))
	} else {
		return xaTratIfaceNames(alTail(forms), acc)
	}
}

// Names of the `(:type Name ...)` entries of a trait body.
func xaTratIfaceDeclNames(es any, acc any) any {
	if (pairp(es) == nil) {
		return acc
	} else if (alTruthy(xaTrmpAssocEntryP(alHead(es))) &&
		pairp(alTail(alHead(es))) &&
		symbolp(nth(1, alHead(es)))) {
		return xaTratIfaceDeclNames(alTail(es), xaAvlPut(stringDowncase(alStr(nth(1, alHead(es)))), true, acc))
	} else {
		return xaTratIfaceDeclNames(alTail(es), acc)
	}
}

// Names of the associated type slot of a meta2 record.
func xaTratIfaceMetaNames(as any, acc any) any {
	if (pairp(as) == nil) {
		return acc
	} else {
		return xaTratIfaceMetaNames(alTail(as), xaAvlPut(stringDowncase(alHead(alHead(as))), true, acc))
	}
}

// Tests whether a type mentions a projection over a name of `atset`. The left side of a dyn binding
// `(= (Elem) T)` names an associated type, not a projection, so only its right side is scanned.
func xaTratIfaceProjP(stk any, atset any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaTratIfaceProjP(alTail(stk), atset)
	} else if (symbolp(alHead(alHead(stk))) &&
		alEqual(alStr(alHead(alHead(stk))), "=") &&
		pairp(alTail(alHead(stk))) &&
		pairp(alTail(alTail(alHead(stk))))) {
		return xaTratIfaceProjP(alCons(alTail(alTail(alHead(stk))), alTail(stk)), atset)
	} else if (symbolp(alHead(alHead(stk))) &&
		(!(alHead(alHead(stk)) == nil)) &&
		alTruthy(xaSbHasP(stringDowncase(alStr(alHead(alHead(stk)))), atset))) {
		return true
	} else {
		return xaTratIfaceProjP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), atset)
	}
}

// Drops every parameter or return annotation that mentions a projection from the definitions an interface
// publishes `S` lines for (the parameter stays, untyped), so a sibling never meets an unresolvable type.
func xaTratIfaceStrip(defs any, atset any, acc any) any {
	if (atset == nil) {
		return defs
	} else if (pairp(defs) == nil) {
		return reverse(acc)
	} else {
		return xaTratIfaceStrip(alTail(defs), atset, alCons(xaTratStripDef(alHead(defs), atset), acc))
	}
}

// One definition of `xa-trat-iface-strip`.
func xaTratStripDef(f any, atset any) any {
	if (alAnd(
		pairp(f),
		func() any {
			return alAnd(
				pairp(alTail(f)),
				func() any {
					return alAnd(pairp(alTail(alTail(f))), func() any { return xaProperListP(nth(2, f)) })
				},
			)
		},
	) == nil) {
		return f
	} else {
		ps := xaTratStripParams(nth(2, f), atset, nil)
		rest := alTail(alTail(alTail(f)))
		nrest := func() any {
			if (pairp(rest) &&
				symbolp(alHead(rest)) &&
				alEqual(alStr(alHead(rest)), "->") &&
				pairp(alTail(rest)) &&
				alTruthy(xaTratIfaceProjP([]any{nth(1, rest)}, atset))) {
				return alTail(alTail(rest))
			} else {
				return rest
			}
		}()
		return alCons(alHead(f), alCons(nth(1, f), alCons(ps, nrest)))
	}
}

// Parameters with projection-typed annotations reduced to bare names.
func xaTratStripParams(ps any, atset any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		return xaTratStripParams(
			alTail(ps),
			atset,
			alCons(func() any { if (pairp(p) && pairp(alTail(p)) && alTruthy(xaTratIfaceProjP([]any{nth(1, p)}, atset))) { return alHead(p) }; return p }(), acc),
		)
	}
}

// Tests whether a list is a proper list of non-empty strings.
func xaTrmpStrsP(xs any) any {
	if (xs == nil) {
		return true
	} else if (pairp(xs) == nil) {
		return nil
	} else if alTruthy(xaTrMetaStrP(alHead(xs))) {
		return xaTrmpStrsP(alTail(xs))
	} else {
		return nil
	}
}

// Validates the method tuples of a meta2 trait record.
func xaTrmpValidMethods2P(ms any) any {
	if (ms == nil) {
		return true
	} else if (pairp(ms) == nil) {
		return nil
	} else if (pairp(alHead(ms)) &&
		alTruthy(xaProperListP(alHead(ms))) &&
		alEqual(xaListLen(alHead(ms)), 5) &&
		alTruthy(xaTrMetaStrP(nth(0, alHead(ms)))) &&
		alTruthy(xaTrValidParamsP(nth(1, alHead(ms)))) &&
		(!(nth(2, alHead(ms)) == nil)) &&
		alTruthy(xaTrValidEffsP(nth(3, alHead(ms)))) &&
		alTruthy(xaTrValidCtrsP(nth(4, alHead(ms))))) {
		return xaTrmpValidMethods2P(alTail(ms))
	} else {
		return nil
	}
}

// Validates the `(("<super>" idx ...) ...)` slot against the trait's arity.
func xaTrmpValidSmapsP(sm any, n any) any {
	if (sm == nil) {
		return true
	} else if (pairp(sm) == nil) {
		return nil
	} else if (pairp(alHead(sm)) &&
		alTruthy(xaProperListP(alHead(sm))) &&
		alTruthy(xaTrMetaStrP(alHead(alHead(sm)))) &&
		pairp(alTail(alHead(sm))) &&
		alTruthy(xaTrmpIdxsP(alTail(alHead(sm)), n))) {
		return xaTrmpValidSmapsP(alTail(sm), n)
	} else {
		return nil
	}
}

// Tests whether every element is a fixnum index below `n`.
func xaTrmpIdxsP(xs any, n any) any {
	if (xs == nil) {
		return true
	} else if (numberp(alHead(xs)) && (f64p(alHead(xs)) == nil) && (alHead(xs) >= 0) && (alHead(xs) < n)) {
		return xaTrmpIdxsP(alTail(xs), n)
	} else {
		return nil
	}
}

// Validates the associated type slot `(("<assoc>" ("<bound>" ...)) ...)`.
func xaTrmpValidAssocsP(as any) any {
	if (as == nil) {
		return true
	} else if (pairp(as) == nil) {
		return nil
	} else if (pairp(alHead(as)) &&
		alTruthy(xaProperListP(alHead(as))) &&
		alEqual(xaListLen(alHead(as)), 2) &&
		alTruthy(xaTrMetaStrP(alHead(alHead(as)))) &&
		alTruthy(xaTrmpStrsP(nth(1, alHead(as))))) {
		return xaTrmpValidAssocsP(alTail(as))
	} else {
		return nil
	}
}

// Validates a `__xa_trait_meta2` record (mirrored by `xal-xif-valid-meta2-p` in the linker).
func xaTrmpValidTrait2P(m any) any {
	return alAnd(
		xaProperListP(m),
		func() any {
			return alAnd(
				xaStrIn(alStr(xaListLen(m)), "8", "9"),
				func() any {
					return alAnd(
						xaTrefValidTraitSlotP(m),
						func() any {
							return alAnd(
								xaTrmpMetaNameP(nth(1, m)),
								func() any {
									return alAnd(
										xaTrMetaStrP(nth(2, m)),
										func() any {
											return alAnd(
												pairp(nth(3, m)),
												func() any {
													return alAnd(
														xaTrmpStrsP(nth(3, m)),
														func() any {
															return alAnd(
																xaTrmpFreshP(xaTrmpLowsOf(nth(3, m), nil), nil),
																func() any {
																	return alAnd(
																		pairp(nth(4, m)),
																		func() any {
																			return alAnd(
																				xaTrmpValidMethods2P(nth(4, m)),
																				func() any {
																					return alAnd(
																						xaTrmpValidSmapsP(nth(5, m), xaListLen(nth(3, m))),
																						func() any {
																							return alAnd(
																								(xaTrmpSelfSuperP(nth(5, m), nth(1, m)) == nil),
																								func() any {
																									return alAnd(xaTrmpValidAssocsP(nth(6, m)), func() any { return xaTrmpStrsP(nth(7, m)) })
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

// A published template header's `:where` tail: the keyword is `:where` and at least one constraint follows,
// each a proper list `(Trait T ...)` or `(= (Assoc T ...) T)` of type expressions (symbols and proper lists).
func xaTrmpTgxWhereP(kw any, cs any) any {
	return alAnd(
		alEqual(stringDowncase(alStr(kw)), ":where"),
		func() any {
			return alAnd(pairp(cs), func() any { return xaTrmpTgxConsP(cs) })
		},
	)
}

// Each constraint of a published `:where` tail.
func xaTrmpTgxConsP(cs any) any {
	if (cs == nil) {
		return true
	} else if (pairp(cs) &&
		pairp(alHead(cs)) &&
		alTruthy(xaProperListP(alHead(cs))) &&
		symbolp(alHead(alHead(cs))) &&
		(!(alHead(alHead(cs)) == nil)) &&
		pairp(alTail(alHead(cs))) &&
		alTruthy(xaTrmpTgxTyxP([]any{alTail(alHead(cs))}))) {
		return xaTrmpTgxConsP(alTail(cs))
	} else {
		return nil
	}
}

// Explicit-stack test that a list of type expressions holds only non-nil symbols, non-negative integers and
// proper lists (accepting length-indexed vector counts such as `(f64-vec 4)` in `:where` constraints).
func xaTrmpTgxTyxP(stk any) any {
	if (stk == nil) {
		return true
	} else if (alHead(stk) == nil) {
		return xaTrmpTgxTyxP(alTail(stk))
	} else if symbolp(alHead(stk)) {
		return xaTrmpTgxTyxP(alTail(stk))
	} else if (numberp(alHead(stk)) && (f64p(alHead(stk)) == nil) && (alHead(stk) >= 0)) {
		return xaTrmpTgxTyxP(alTail(stk))
	} else if (pairp(alHead(stk)) && alTruthy(xaProperListP(alHead(stk)))) {
		return xaTrmpTgxTyxP(xaAppendFast(alHead(stk), alTail(stk)))
	} else {
		return nil
	}
}

// A published trait name: a non-empty string that is neither space-led (reserved) nor a keyword.
func xaTrmpMetaNameP(s any) any {
	return alAnd(
		xaTrMetaStrP(s),
		func() any {
			return ((alEqual(alAt(s, 0), 32) == nil) && (alEqual(alAt(s, 0), 58) == nil))
		},
	)
}

// Lowercase copies of a list of strings.
func xaTrmpLowsOf(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaTrmpLowsOf(alTail(xs), alCons(stringDowncase(alHead(xs)), acc))
	}
}

// Tests whether a supertrait slot names the trait itself.
func xaTrmpSelfSuperP(sm any, tlow any) any {
	if (pairp(sm) == nil) {
		return nil
	} else if alEqual(stringDowncase(alHead(alHead(sm))), stringDowncase(tlow)) {
		return true
	} else {
		return xaTrmpSelfSuperP(alTail(sm), tlow)
	}
}

// Tests whether every declared impl variable occurs in the published patterns.
func xaTrmpIvarsUsedP(ivs any, pats any) any {
	if (ivs == nil) {
		return true
	} else if alTruthy(xaTrmpTyMentionsP([]any{pats}, alHead(ivs))) {
		return xaTrmpIvarsUsedP(alTail(ivs), pats)
	} else {
		return nil
	}
}

// Validates one published pattern against the impl's variable names (each variable at most once overall).
func xaTrmpValidPatsP(ps any, ivs any, seen any, anchored any) any {
	if (ps == nil) {
		return alOr(anchored, func() any { return (ivs == nil) })
	} else if (pairp(ps) == nil) {
		return nil
	} else if alTruthy(xaTrMetaStrP(alHead(ps))) {
		return xaTrmpValidPatsP(alTail(ps), ivs, seen, true)
	} else if (symbolp(alHead(ps)) && (!(alHead(ps) == nil))) {
		v := stringDowncase(alStr(alHead(ps)))
		return alAnd(
			xaStrInListP(v, ivs),
			func() any {
				return alAnd(
					(xaSbHasP(v, seen) == nil),
					func() any {
						return xaTrmpValidPatsP(alTail(ps), ivs, xaAvlPut(v, true, seen), anchored)
					},
				)
			},
		)
	} else if (pairp(alHead(ps)) &&
		alTruthy(xaProperListP(alHead(ps))) &&
		symbolp(alHead(alHead(ps))) &&
		pairp(alTail(alHead(ps)))) {
		vs := xaTrLows(alTail(alHead(ps)), nil)
		return alAnd(
			alEqual(xaListLen(vs), xaListLen(alTail(alHead(ps)))),
			func() any {
				return alAnd(
					xaTrmpAllInP(vs, ivs),
					func() any {
						return alAnd(
							xaTrmpFreshP(vs, seen),
							func() any {
								return xaTrmpValidPatsP(alTail(ps), ivs, xaStrListToAvl(vs, seen), true)
							},
						)
					},
				)
			},
		)
	} else {
		return nil
	}
}

// Tests whether no name of a list is in `seen` and none repeats.
func xaTrmpFreshP(vs any, seen any) any {
	if (vs == nil) {
		return true
	} else if alTruthy(xaSbHasP(alHead(vs), seen)) {
		return nil
	} else {
		return xaTrmpFreshP(alTail(vs), xaAvlPut(alHead(vs), true, seen))
	}
}

// Validates a `__xa_impl_meta2` record: arity-free patterns that are linear and anchored, method pairs,
// variable constraint lists and binding pairs.
func xaTrmpValidImpl2P(m any) any {
	return alAnd(
		xaProperListP(m),
		func() any {
			return alAnd(
				xaStrIn(alStr(xaListLen(m)), "6", "7"),
				func() any {
					return alAnd(
						xaTrmpMetaNameP(nth(1, m)),
						func() any {
							return alAnd(
								pairp(nth(2, m)),
								func() any {
									return alAnd(
										xaProperListP(nth(2, m)),
										func() any {
											return alAnd(
												xaProperListP(nth(4, m)),
												func() any {
													return alAnd(
														xaTrmpValidIvarsP(nth(4, m)),
														func() any {
															return alAnd(
																xaTrefIvarsCleanP(nth(4, m)),
																func() any {
																	return alAnd(
																		xaTrefValidImplSlotP(m, xaTrmpIvarNames(nth(4, m), nil)),
																		func() any {
																			return alAnd(
																				xaTrmpValidPatsP(nth(2, m), xaTrmpIvarNames(nth(4, m), nil), nil, nil),
																				func() any {
																					return alAnd(
																						xaTrmpIvarsUsedP(xaTrmpIvarNames(nth(4, m), nil), nth(2, m)),
																						func() any {
																							return alAnd(
																								xaProperListP(nth(3, m)),
																								func() any {
																									return alAnd(xaTrValidImplMethodsP(nth(3, m)), func() any { return xaTrmpValidBindsP(nth(5, m)) })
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

// Validates `(("<var>" "<trait>" ...) ...)`.
func xaTrmpValidIvarsP(es any) any {
	if (es == nil) {
		return true
	} else if (pairp(alHead(es)) && alTruthy(xaTrmpStrsP(alHead(es)))) {
		return xaTrmpValidIvarsP(alTail(es))
	} else {
		return nil
	}
}

// Variable names of a validated variable list.
func xaTrmpIvarNames(es any, acc any) any {
	if (es == nil) {
		return reverse(acc)
	} else {
		return xaTrmpIvarNames(alTail(es), alCons(stringDowncase(alHead(alHead(es))), acc))
	}
}

// Validates `(("<assoc>" <type>) ...)`.
func xaTrmpValidBindsP(bs any) any {
	if (bs == nil) {
		return true
	} else if (pairp(bs) == nil) {
		return nil
	} else if (pairp(alHead(bs)) &&
		alTruthy(xaProperListP(alHead(bs))) &&
		alEqual(xaListLen(alHead(bs)), 2) &&
		alTruthy(xaTrMetaStrP(alHead(alHead(bs)))) &&
		(!(nth(1, alHead(bs)) == nil))) {
		return xaTrmpValidBindsP(alTail(bs))
	} else {
		return nil
	}
}

// Tests whether an interface record is a well-formed meta2 record or an accepted XIF1 feature marker.
func xaTrmpValidMetaP(m any) any {
	h := stringDowncase(alStr(alHead(m)))
	if alEqual(h, "__xa_trait_meta2") {
		return xaTrmpValidTrait2P(m)
	} else if alEqual(h, "__xa_impl_meta2") {
		return xaTrmpValidImpl2P(m)
	} else if alEqual(h, "__xa_xif_feat") {
		return alAnd(
			xaProperListP(m),
			func() any {
				return alAnd(alEqual(xaListLen(m), 2), func() any { return xaStrIn(nth(1, m), "t15", "t18", "t21") })
			},
		)
	} else {
		return nil
	}
}

// Orders interface records so every trait record (and every other declaration) is seeded before any impl
// record, whichever unit's records came first: an impl is registered against its trait's record.
func xaTrmpImplsLast(forms any, pre any, post any) any {
	if (forms == nil) {
		return xaAppendFast(reverse(pre), reverse(post))
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alTruthy(xaStrIn(stringDowncase(alStr(alHead(alHead(forms)))), "__xa_impl_meta", "__xa_impl_meta2"))) {
		return xaTrmpImplsLast(alTail(forms), pre, alCons(alHead(forms), post))
	} else {
		return xaTrmpImplsLast(alTail(forms), alCons(alHead(forms), pre), post)
	}
}

// Tests whether an impl form is lowered for the interface the Wave-T15 way: several target positions or an
// associated type binding (a single-position impl without one keeps the Wave-T11 path byte for byte).
func xaTrmpIfaceMpImplP(f any) any {
	h := xaTrmpImplHdr(f)
	return alAnd(
		pairp(h),
		func() any {
			return alAnd(
				pairp(alTail(h)),
				func() any {
					return alOr(
						pairp(alTail(alTail(h))),
						func() any {
							return xaTrmpHasAssocP(func() any { if alTruthy(xaTrmpPimplFormP(f)) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }())
						},
					)
				},
			)
		},
	)
}

// Interface lowering of a Wave-T15 impl: a concrete impl's methods become `def`s of their shared-contract helper
// names (the `S` stubs siblings link against); a parameterized impl publishes no callable helper.
func xaTrmpIfaceLowerImpl(f any) any {
	h := xaTrmpImplHdr(f)
	tlow := func() any { if symbolp(alHead(h)) { return stringDowncase(alStr(alHead(h))) }; return nil }()
	comp := func() any { if (tlow == nil) { return nil }; return xaTrmpTupleComp(alTail(h), nil) }()
	if ((comp == nil) || alTruthy(xaTrmpPimplFormP(f))) {
		return nil
	} else {
		return xaTrmpIfaceLowerMs(alTail(alTail(f)), tlow, comp, nil)
	}
}

// Rewrites each method definition of a concrete Wave-T15 impl to its helper name, skipping `(:type ...)` entries.
func xaTrmpIfaceLowerMs(ds any, tlow any, comp any, acc any) any {
	if (pairp(ds) == nil) {
		return reverse(acc)
	} else {
		d := alHead(ds)
		nm := func() any {
			if (pairp(d) &&
				symbolp(alHead(d)) &&
				alTruthy(xaProperListP(d)) &&
				pairp(alTail(d)) &&
				pairp(alTail(alTail(d))) &&
				alTruthy(xaTrmDefHeadP(stringDowncase(alStr(alHead(d)))))) {
				return xaDefHdrName(nth(1, d))
			} else {
				return nil
			}
		}()
		return xaTrmpIfaceLowerMs(
			alTail(ds),
			tlow,
			comp,
			func() any { if (nm == nil) { return acc }; return alCons(alCons(alHead(d), alCons(alSym(xaTrImplNameC(tlow, comp, xaTrBaseName(stringDowncase(alStr(nm))))), alTail(alTail(d)))), acc) }(),
		)
	}
}

// Interface triggers of an impl's other target positions (the Wave-T11 path names only the first).
func xaTrmpIfaceImplTrigs(f any, acc any) any {
	h := xaTrmpImplHdr(f)
	if (pairp(h) && pairp(alTail(h))) {
		return xaTrmpTrigHeads(alTail(alTail(h)), acc)
	} else {
		return acc
	}
}

// Lowercase head names of a list of target types.
func xaTrmpTrigHeads(tys any, acc any) any {
	if (pairp(tys) == nil) {
		return acc
	} else {
		hd := xaTrTyHead(alHead(tys))
		return xaTrmpTrigHeads(
			alTail(tys),
			func() any { if (hd == nil) { return acc }; return alCons(hd, acc) }(),
		)
	}
}

// 28-bit FNV-1a style hash of a string's bytes from `h`, kept in fixnum range on every target.
func xaTrmpFnv(s any, i any, n any, h any) any {
	if (i >= n) {
		return h
	} else {
		return xaTrmpFnv(s, (i + 1), n, alMod(((h ^ alAt(s, i)) * 16777619), 268435399))
	}
}

// Generated-body identity of one compiled function: two independent hashes of its normalized definition record,
// combined into one 56-bit value (never zero).
func xaTrmpGenIdent(txt any) any {
	n := alLen(txt)
	return ((xaTrmpFnv(txt, 0, n, 2166136261) * 268435456) ^ xaTrmpFnv(txt, 0, n, 84696351))
}

// `CAP_EXPORT __xat_gid:<fn> <identity>` object lines for every compiler-generated (`__xat_`) function of a unit:
// the generated-body identity the linker requires to agree before it folds two units' definitions of one
// generated symbol (carried in the CAP_EXPORT table under a name no function can take). `gctx` is the identity
// context of `xa-trxu-gid-ctx`, which gives the members of a recursive generated group their group identity.
func xaTrmpFmtGenIdents(names any, funs any, gctx any, objid any, acc any) any {
	if (names == nil) {
		return acc
	} else {
		nm := alHead(names)
		low := stringDowncase(nm)
		hit := func() any { if (stringFind(low, "__xat_", 0) >= 0) { return xaSbGet(nm, funs) }; return nil }()
		return xaTrmpFmtGenIdents(
			alTail(names),
			funs,
			gctx,
			objid,
			func() any {
				if (hit == nil) {
					return acc
				} else {
					return alCons(xaCat5(
						"CAP_EXPORT ",
						xaXaoEsc(alCat("__xat_gid:", low)),
						" ",
						alStr(xaTrxuGid(nm, hit, gctx, objid)),
						"\n",
					), acc)
				}
			}(),
		)
	}
}

// Identity of one generated function: its arity, parameters and body, then its declared parameter and return
// types (the instance signature, which drives its runtime guards), with the unit's own prefix removed.
func xaTrmpGidOf(nm any, hit any, sigs any, objid any) any {
	sh := func() any { if (sigs == nil) { return nil }; return xaSbGet(nm, sigs) }()
	txt := alCat(formatSexp(xaTrmpFnBodyRec(hit)), alCat(" |sig ", func() any { if (sh == nil) { return "-" }; return formatSexp(alTail(sh)) }()))
	return (1 | xaTrmpGenIdent(xaTrmpUnprefix(txt, objid, 0, "")))
}

// True for the head of a trait-system interface record a sibling interface may carry (Wave-T11 and Wave-T15).
func xaTrmpTraitMetaHeadP(mh any) any {
	return xaStrIn(
		mh,
		"__xa_trait_meta",
		"__xa_impl_meta",
		"__xa_trait_meta2",
		"__xa_impl_meta2",
		"__xa_xif_feat",
	)
}

// XAO1 CAP_EXPORT lines of a unit's public functions followed by its generated-body identities.
func xaTrmpFmtCapGid(pubs any, mod any, objid any, acc any) any {
	return xaTrmpFmtGenIdents(
		xaCmodXcmfunord(mod),
		xaCmodXcmfuns(mod),
		xaTrxuGidCtx(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrmpGidSigs(mod), objid),
		objid,
		xaXaoFmtCapExports(pubs, mod, acc),
	)
}

// Function signature table of a unit (`xa-cmod-typtbl`), whose parameter and return types join each identity.
func xaTrmpGidSigs(mod any) any {
	tt := xaCmodTyptbl(mod)
	if pairp(tt) {
		return alHead(tt)
	} else {
		return nil
	}
}

// XAO7 CAP_EXPORT map of a unit: its public functions' capability masks plus its generated-body identities.
func xaTrmpCexpGid(pubs any, mod any, objid any) any {
	return xaTrmpGenIdentPut(
		xaCmodXcmfunord(mod),
		xaCmodXcmfuns(mod),
		xaTrxuGidCtx(xaCmodXcmfunord(mod), xaCmodXcmfuns(mod), xaTrmpGidSigs(mod), objid),
		objid,
		xaXao6CollectCexp(pubs, mod, map[any]any{}),
	)
}

// Puts the generated-body identity of every compiler-generated (`__xat_`) function of a unit into an XAO7
// CAP_EXPORT map under `__xat_gid:<fn>` (the binary-object twin of `xa-trmp-fmt-gen-idents`).
func xaTrmpGenIdentPut(names any, funs any, gctx any, objid any, mp any) any {
	if (names == nil) {
		return mp
	} else {
		nm := alHead(names)
		low := stringDowncase(nm)
		hit := func() any { if (stringFind(low, "__xat_", 0) >= 0) { return xaSbGet(nm, funs) }; return nil }()
		return xaTrmpGenIdentPut(
			alTail(names),
			funs,
			gctx,
			objid,
			func() any { if (hit == nil) { return mp }; return alPut(mp, alCat("__xat_gid:", low), xaTrxuGid(nm, hit, gctx, objid)) }(),
		)
	}
}

// The part of a compiled function record that describes the function itself: its arity, parameters and body,
// without the unit-local function index that leads the record.
func xaTrmpFnBodyRec(hit any) any {
	r := alTail(hit)
	if pairp(r) {
		return alTail(r)
	} else {
		return r
	}
}

// The definition text with every occurrence of the unit's own object id (the prefix of its unit-local symbols)
// removed, so the identity of one generated body is the same in every unit that generates it.
func xaTrmpUnprefix(s any, pfx any, i any, acc any) any {
	j := func() any { if alEqual(alLen(pfx), 0) { return -1 }; return stringFind(s, pfx, i) }()
	if (j < 0) {
		return alCat(acc, alSub(s, i, alLen(s)))
	} else {
		return xaTrmpUnprefix(s, pfx, (j + alLen(pfx)), alCat(acc, alSub(s, i, j)))
	}
}

