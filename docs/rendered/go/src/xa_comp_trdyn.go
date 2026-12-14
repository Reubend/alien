// [Alien pure view (go) | 177 fns, 0 structs | 0 effectful]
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
func alGet(m any, k any) any { if mp, ok := m.(map[any]any); ok { return mp[k] }; panic("get: expected map[any]any") }

// Tests whether a lowercase name is one of the two Wave-T18 dyn names a definition, macro or type may not take.
func xaTrdynReservedNameP(nm any) any {
	return xaStrIn(nm, "dyn", "pack-dyn")
}

// Tests whether a datum is a list headed by the symbol named `nm` (case-insensitive).
func xaTrdynHeadP(x any, nm any) any {
	return (pairp(x) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(x))), nm))
}

// Tests whether a lowercase struct or type name is a dyn nominal (`" dyn:..."`).
func xaTrdynNameP(nm any) any {
	return (stringp(nm) && (alLen(nm) > 5) && alEqual(alSub(nm, 0, 5), " dyn:"))
}

// Name of the dyn nominal a raw type denotes (`| dyn:t|`, `(| dyn:t| E ...)` or the `(struct | dyn:t|)` reference
// alias expansion writes for `(type A (dyn T))`), or nil.
func xaTrdynTyName(ty any) any {
	u := xaTrdynUnref(ty)
	h := func() any {
		if symbolp(u) {
			return u
		} else if (pairp(u) && symbolp(alHead(u))) {
			return alHead(u)
		} else {
			return nil
		}
	}()
	if (alTruthy(h) && alTruthy(xaTrdynNameP(stringDowncase(alStr(h))))) {
		return stringDowncase(alStr(h))
	} else {
		return nil
	}
}

// Strips the `(struct X)` reference alias expansion wraps around a dyn nominal `X`, so an alias of a dyn type
// dispatches, packs and stays opaque exactly as the spelled `(dyn T)`; any other type is returned unchanged.
func xaTrdynUnref(ty any) any {
	if (alTruthy(xaTrStructRefP(ty)) && alTruthy(xaTrdynNameP(stringDowncase(alStr(nth(1, ty)))))) {
		return nth(1, ty)
	} else {
		return ty
	}
}

// Trait of a dyn nominal name (`xa-trdyn-nom-name` inverted): after `" dyn:"`, a `|<len>:` prefix gives the trait's
// byte length; otherwise the trait runs up to an optional `|(...)` binding suffix (a plain trait name holds no `|(`,
// and a binding list always starts with `(`).
func xaTrdynNameTrait(nm any) any {
	if ((alLen(nm) > 6) && alEqual(alAt(nm, 5), 124)) {
		c := stringFind(nm, ":", 6)
		n := func() any { if (c > 6) { return xaTrKNum(nm, 6, c, 0) }; return -1 }()
		e := (c + (1 + n))
		if ((n < 0) || (e > alLen(nm))) {
			return alSub(nm, 5, alLen(nm))
		} else {
			return alSub(nm, (c + 1), e)
		}
	} else {
		bar := stringFind(nm, "|(", 5)
		if (bar < 0) {
			return alSub(nm, 5, alLen(nm))
		} else {
			return alSub(nm, 5, bar)
		}
	}
}

// Parses a dyn spec `T` or `(T E ... (= (A) Ty) ...)` into `(tlow effect-args bindings)`.
func xaTrdynSpecParse(spec any) any {
	if (symbolp(spec) && (!(spec == nil))) {
		return []any{stringDowncase(alStr(spec)), nil, nil}
	} else if (pairp(spec) &&
		alTruthy(xaProperListP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		return xaTrdynSpecArgs(alTail(spec), stringDowncase(alStr(alHead(spec))), nil, nil)
	} else {
		panic(alCat("Type error: malformed dyn type ", formatSexp(spec)))
	}
}

// `xa-trdyn-spec-parse` with every binding's type expanded through the unit's type aliases, so a binding names
// one nominal however the alias is spelled.
func xaTrdynSpecParseX(spec any, ctx any) any {
	p := xaTrdynSpecParse(spec)
	_b := xaTrdynChkNoBorrow([]any{nth(2, p)})
	return []any{nth(0, p), nth(1, p), xaTrdynExpBinds(nth(2, p), ctx, nil)}
}

// Fails on a read-only borrow type anywhere inside a dyn spec's bindings (Wave-T18C allows `&` only at the top
// level of a `def` parameter; a binding would otherwise erase it into the nominal's name).
func xaTrdynChkNoBorrow(stk any) any {
	if (stk == nil) {
		return true
	} else if alTruthy(xaBorTypeP(alHead(stk))) {
		panic(xaBorPosMsg())
	} else if pairp(alHead(stk)) {
		return xaTrdynChkNoBorrow(xaTrdynPushElems(alHead(stk), alTail(stk)))
	} else {
		return xaTrdynChkNoBorrow(alTail(stk))
	}
}

// Alias-expanded `(name . type)` bindings.
func xaTrdynExpBinds(bs any, ctx any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		return xaTrdynExpBinds(
			alTail(bs),
			ctx,
			alCons(alCons(alHead(alHead(bs)), xaTrExpTy(alTail(alHead(bs)), nil, ctx)), acc),
		)
	}
}

// Argument walk of `xa-trdyn-spec-parse`: `(= (A) Ty)` entries are bindings, everything else an effect argument.
func xaTrdynSpecArgs(xs any, tlow any, effs any, binds any) any {
	if (xs == nil) {
		return []any{tlow, reverse(effs), reverse(binds)}
	} else if alTruthy(xaTrmpEqConP(alHead(xs))) {
		c := alHead(xs)
		if (alTruthy(xaProperListP(c)) &&
			alEqual(xaListLen(c), 3) &&
			pairp(nth(1, c)) &&
			(alTail(nth(1, c)) == nil) &&
			symbolp(alHead(nth(1, c))) &&
			(!(alHead(nth(1, c)) == nil))) {
			anm := stringDowncase(alStr(alHead(nth(1, c))))
			if alTruthy(xaTrdynBindOf(xaTrBaseName(anm), binds)) {
				panic(alCat("Type error: duplicate associated type binding ", alCat(anm, alCat(" in (dyn ", alCat(tlow, ")")))))
			} else {
				return xaTrdynSpecArgs(alTail(xs), tlow, effs, alCons(alCons(anm, nth(2, c)), binds))
			}
		} else {
			panic(alCat("Type error: malformed associated type binding ", alCat(formatSexp(c), " in a dyn type")))
		}
	} else if alTruthy(xaTrefEffargP(alHead(xs))) {
		return xaTrdynSpecArgs(alTail(xs), tlow, alCons(alHead(xs), effs), binds)
	} else {
		panic(alCat("Type error: invalid argument ", alCat(formatSexp(alHead(xs)), alCat(" of (dyn ", alCat(tlow, ")")))))
	}
}

// Tests whether a raw effect argument names `!dyn`.
func xaTrdynHasDynP(x any) any {
	return xaStrInListP("!dyn", xaTrefNorm(x, nil))
}

// Normal-form effect sets of a spec's effect arguments, padded with pure sets to the trait's arity.
func xaTrdynSpecSets(effs any, n any, tdisp any, acc any) any {
	if (effs == nil) {
		return xaTrefPad(reverse(acc), n, nil)
	} else if alTruthy(xaTrdynHasDynP(alHead(effs))) {
		panic(alCat("Type error: !dyn is not an effect argument of (dyn ", alCat(tdisp, ")")))
	} else {
		return xaTrdynSpecSets(alTail(effs), n, tdisp, alCons(xaTrefNorm(alHead(effs), nil), acc))
	}
}

// Canonical text of a binding list, sorted by associated type name (the struct-name suffix).
func xaTrdynBindsKey(binds any) any {
	if (binds == nil) {
		return ""
	} else {
		return alCat("|", stringDowncase(formatSexp(xaTrdynSortBinds(binds, nil))))
	}
}

// Sorts `(name . type)` bindings by name.
func xaTrdynSortBinds(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaTrdynSortBinds(alTail(bs), xaTrdynInsBind(alHead(bs), acc, nil))
	}
}

// Inserts one binding into a name-sorted list.
func xaTrdynInsBind(b any, xs any, acc any) any {
	if (xs == nil) {
		return xaTrRevOnto(acc, []any{b})
	} else if alTruthy(xaTrefStrLt(alHead(b), alHead(alHead(xs)))) {
		return xaTrRevOnto(acc, alCons(b, xs))
	} else {
		return xaTrdynInsBind(b, alTail(xs), alCons(alHead(xs), acc))
	}
}

// Nominal struct name of a parsed spec, injective in (trait, bindings): `" dyn:<trait><bindings-key>"` for a plain
// trait name, else `" dyn:|<len>:<trait><bindings-key>"`. A trait name may hold any bytes, so without the length
// prefix trait `|tt\|(("a" . i64))|` spelled the nominal of `(dyn (TT (= (A) i64)))` and one dyn type packed or
// dispatched as the other. The two forms never overlap: only the prefixed one has a `|` right after `" dyn:"`.
func xaTrdynNomName(tlow any, binds any) any {
	if alTruthy(xaTrdynPlainTraitP(tlow)) {
		return alCat(" dyn:", alCat(tlow, xaTrdynBindsKey(binds)))
	} else {
		return alCat(" dyn:|", alCat(xaTrKlen(tlow), xaTrdynBindsKey(binds)))
	}
}

// Tests whether a trait name keeps the readable nominal spelling `xa-trdyn-name-trait` splits back at the first
// `|(`: non-empty, not `|`-led and holding no `|(` (`a|b` qualifies, `a|(b` does not).
func xaTrdynPlainTraitP(tlow any) any {
	return ((alLen(tlow) > 0) && (!(alEqual(alAt(tlow, 0), 124))) && (stringFind(tlow, "|(", 0) < 0))
}

// The nominal type of a struct name at effect arguments (rendered sets, or bare variable symbols).
func xaTrdynNomType(nm any, args any) any {
	if (args == nil) {
		return alSym(nm)
	} else {
		return alCons(alSym(nm), args)
	}
}

// Rendered clauses of a list of normal-form sets.
func xaTrdynRenderAll(sets any, acc any) any {
	if (sets == nil) {
		return reverse(acc)
	} else {
		return xaTrdynRenderAll(alTail(sets), alCons(xaTrefRender(alHead(sets)), acc))
	}
}

// Methods of a trait and its supertraits in depth-first pre-order with first-visit de-duplication, as
// `((tlow . method-record) ...)`: the canonical vtable slot order every unit agrees on.
func xaTrdynSlotOrder(tlow any, ctx any) any {
	return xaTrdynOrderLoop([]any{tlow}, ctx, nil, nil, 0)
}

// Explicit-stack walk of `xa-trdyn-slot-order` (supertraits pushed in reverse so the first is visited next).
func xaTrdynOrderLoop(stk any, ctx any, seen any, acc any, n any) any {
	if ((stk == nil) || (n > xaTrSuperCap())) {
		return reverse(acc)
	} else if alTruthy(xaSbHasP(alHead(stk), seen)) {
		return xaTrdynOrderLoop(alTail(stk), ctx, seen, acc, (n + 1))
	} else {
		trec := xaTrmpTrec(alHead(stk), ctx)
		return xaTrdynOrderLoop(
			xaAppendFast(reverse(xaTrmpSmapNames(xaTrmpTrecSmaps(trec), nil)), alTail(stk)),
			ctx,
			xaAvlPut(alHead(stk), true, seen),
			xaTrdynPushMs(
				alHead(stk),
				func() any { if (trec == nil) { return nil }; return nth(2, trec) }(),
				acc,
			),
			(n + 1),
		)
	}
}

// Pushes `(tlow . rec)` for each method record onto a reversed list.
func xaTrdynPushMs(tlow any, recs any, acc any) any {
	if (recs == nil) {
		return acc
	} else {
		return xaTrdynPushMs(tlow, alTail(recs), alCons(alCons(tlow, alHead(recs)), acc))
	}
}

// Fails with the object-safety diagnostic of Section 4.2.
func xaTrdynUnsafe(tdisp any, why any) any {
	panic(alCat("Trait error: trait ", alCat(tdisp, alCat(" is not object safe: ", why))))
}

// Tests whether a type mentions the symbol named `tp` at any depth.
func xaTrdynMentionsP(stk any, tp any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaTrdynMentionsP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))), tp)
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(stk))), tp)) {
		return true
	} else {
		return xaTrdynMentionsP(alTail(stk), tp)
	}
}

// Tests whether a type mentions a dyn nominal (`| dyn:t|`) at any depth.
func xaTrdynHasNomP(stk any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		return xaTrdynHasNomP(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xaTrdynNameP(stringDowncase(alStr(alHead(stk)))))) {
		return true
	} else {
		return xaTrdynHasNomP(alTail(stk))
	}
}

// Rules O1 to O4 for one trait (supertraits included): one type parameter, every method dispatching on Self in
// its first parameter, Self nowhere else once bound associated types are substituted, object-safe supertraits.
func xaTrdynChkSafe(tlow any, binds any, ctx any, d any) any {
	trec := xaTrmpTrec(tlow, ctx)
	tdisp := xaTrTraitDisp(tlow, ctx)
	_k := func() any { if (trec == nil) { return func() any { panic(alCat("Type error: unknown trait ", alCat(tlow, " in a dyn type"))) }() }; return true }()
	tps := xaTrmpTrecTps(trec)
	_o1 := func() any {
		if alEqual(xaListLen(tps), 1) {
			return true
		} else {
			return xaTrdynUnsafe(
				tdisp,
				alCat("it has ", alCat(alStr(xaListLen(tps)), " type parameters (dyn needs exactly one)")),
			)
		}
	}()
	_ms := xaTrdynChkMethods(nth(2, trec), alHead(tps), binds, tlow, tdisp, ctx)
	return xaTrdynChkSupers(alTail(xaTrmpSuperNamesClose([]any{tlow}, ctx)), tdisp, binds, ctx, d)
}

// O4: every supertrait, transitively, is object safe (and takes no effect parameters of its own this wave).
func xaTrdynChkSupers(ss any, tdisp any, binds any, ctx any, d any) any {
	if (ss == nil) {
		return true
	} else if ((d > xaTrSuperCap()) || pairp(xaTrefTrecEps(xaTrmpTrec(alHead(ss), ctx)))) {
		return xaTrdynUnsafe(
			tdisp,
			alCat("supertrait ", alCat(xaTrTraitDisp(alHead(ss), ctx), " is not object safe")),
		)
	} else {
		ok := xaTrdynSafeTry(alHead(ss), binds, ctx, (d + 1))
		if alTruthy(ok) {
			return xaTrdynChkSupers(alTail(ss), tdisp, binds, ctx, d)
		} else {
			return xaTrdynUnsafe(
				tdisp,
				alCat("supertrait ", alCat(xaTrTraitDisp(alHead(ss), ctx), " is not object safe")),
			)
		}
	}
}

// Object safety of a supertrait as a boolean: one type parameter and every method passing O2 and O3.
func xaTrdynSafeTry(tlow any, binds any, ctx any, d any) any {
	trec := xaTrmpTrec(tlow, ctx)
	tps := xaTrmpTrecTps(trec)
	return alAnd(
		trec,
		func() any {
			return alAnd(
				alEqual(xaListLen(tps), 1),
				func() any {
					return xaTrdynMethodsOkP(nth(2, trec), alHead(tps), binds, tlow, ctx)
				},
			)
		},
	)
}

// Boolean form of the O2 / O3 method checks.
func xaTrdynMethodsOkP(recs any, tp any, binds any, tlow any, ctx any) any {
	if (recs == nil) {
		return true
	} else if (xaTrdynMethodWhy(alHead(recs), tp, binds, tlow, ctx) == nil) {
		return xaTrdynMethodsOkP(alTail(recs), tp, binds, tlow, ctx)
	} else {
		return nil
	}
}

// O2 / O3 with the Section 4.2 reason for each method of a trait.
func xaTrdynChkMethods(recs any, tp any, binds any, tlow any, tdisp any, ctx any) any {
	if (recs == nil) {
		return true
	} else {
		why := xaTrdynMethodWhy(alHead(recs), tp, binds, tlow, ctx)
		if (why == nil) {
			return xaTrdynChkMethods(alTail(recs), tp, binds, tlow, tdisp, ctx)
		} else {
			return xaTrdynUnsafe(tdisp, why)
		}
	}
}

// Reason one method breaks O2 or O3, or nil.
func xaTrdynMethodWhy(r any, tp any, binds any, tlow any, ctx any) any {
	ps := nth(2, r)
	p0 := func() any { if pairp(ps) { return alTail(alHead(ps)) }; return nil }()
	if ((pairp(ps) && symbolp(p0) && (!(p0 == nil)) && alEqual(stringDowncase(alStr(p0)), tp)) == nil) {
		return alCat("method ", alCat(nth(1, r), " does not take Self as its first parameter"))
	} else if alTruthy(xaTrdynMentionsP(
		[]any{
			xaTrdynBindTys(xaTrefPtys(alTail(ps), nil), binds, tp, nil),
			xaTrdynBindTy(nth(3, r), binds, tp),
		},
		tp,
	)) {
		return alCat("method ", alCat(nth(1, r), " mentions Self outside its receiver"))
	} else {
		return nil
	}
}

// Substitutes bound associated type projections `(A self)` in one type (unbound ones are left for the check).
func xaTrdynBindTy(ty any, binds any, tp any) any {
	if (binds == nil) {
		return ty
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(alHead(ty) == nil)) &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil) &&
		symbolp(nth(1, ty)) &&
		alEqual(stringDowncase(alStr(nth(1, ty))), tp) &&
		alTruthy(xaTrdynBindOf(xaTrBaseName(stringDowncase(alStr(alHead(ty)))), binds))) {
		return alTail(xaTrdynBindOf(xaTrBaseName(stringDowncase(alStr(alHead(ty)))), binds))
	} else if pairp(ty) {
		return alCons(xaTrdynBindTy1(alHead(ty), binds, tp), xaTrdynBindTy1(alTail(ty), binds, tp))
	} else {
		return ty
	}
}

// Indirection keeping `xa-trdyn-bind-ty` free of non-tail direct self-recursion.
func xaTrdynBindTy1(ty any, binds any, tp any) any {
	return xaTrdynBindTy(ty, binds, tp)
}

// Substitutes bindings in each type of a list.
func xaTrdynBindTys(tys any, binds any, tp any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xaTrdynBindTys(alTail(tys), binds, tp, alCons(xaTrdynBindTy(alHead(tys), binds, tp), acc))
	}
}

// The binding of one associated type name, or nil.
func xaTrdynBindOf(nm any, binds any) any {
	if (binds == nil) {
		return nil
	} else if alEqual(xaTrBaseName(alHead(alHead(binds))), nm) {
		return alHead(binds)
	} else {
		return xaTrdynBindOf(nm, alTail(binds))
	}
}

// First associated type projection over Self that a slot-order method uses and the spec leaves unbound, as
// `(assoc . method)`, or nil.
func xaTrdynUnboundAssoc(order any, binds any, ctx any) any {
	if (order == nil) {
		return nil
	} else {
		tlow := alHead(alHead(order))
		r := alTail(alHead(order))
		tp := alHead(xaTrmpTrecTps(xaTrmpTrec(tlow, ctx)))
		hit := xaTrdynProjIn(
			[]any{xaTrefPtys(nth(2, r), nil), nth(3, r)},
			tp,
			xaTrmpTrecAssocs(xaTrmpTrec(tlow, ctx)),
			binds,
		)
		if alTruthy(hit) {
			return alCons(hit, nth(1, r))
		} else {
			return xaTrdynUnboundAssoc(alTail(order), binds, ctx)
		}
	}
}

// First projection `(A self)` in a type list naming a declared associated type with no binding, or nil.
func xaTrdynProjIn(stk any, tp any, assocs any, binds any) any {
	if (stk == nil) {
		return nil
	} else if (pairp(alHead(stk)) == nil) {
		return xaTrdynProjIn(alTail(stk), tp, assocs, binds)
	} else if alTruthy(func() any {
		ty := alHead(stk)
		return alAnd(
			symbolp(alHead(ty)),
			func() any {
				return alAnd(
					(!(alHead(ty) == nil)),
					func() any {
						return alAnd(
							pairp(alTail(ty)),
							func() any {
								return alAnd(
									(alTail(alTail(ty)) == nil),
									func() any {
										return alAnd(
											symbolp(nth(1, ty)),
											func() any {
												return alAnd(
													alEqual(stringDowncase(alStr(nth(1, ty))), tp),
													func() any {
														return alAnd(
															xaTrdynAssocDeclaredP(xaTrBaseName(stringDowncase(alStr(alHead(ty)))), assocs),
															func() any {
																return (xaTrdynBindOf(xaTrBaseName(stringDowncase(alStr(alHead(ty)))), binds) == nil)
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
	}()) {
		return alStr(alHead(alHead(stk)))
	} else {
		return xaTrdynProjIn(xaTrdynPushElems(alHead(stk), alTail(stk)), tp, assocs, binds)
	}
}

// Tests whether an associated type name is declared by a trait record's assoc list.
func xaTrdynAssocDeclaredP(nm any, assocs any) any {
	if (assocs == nil) {
		return nil
	} else if alEqual(xaTrBaseName(alHead(alHead(assocs))), nm) {
		return true
	} else {
		return xaTrdynAssocDeclaredP(nm, alTail(assocs))
	}
}

// Tags every element of `xs` with walk mode `mode` onto stack `acc` (preserving order via reverse).
func xaTrdynTagMode(xs any, mode any, acc any) any {
	if pairp(xs) {
		return xaTrdynTagMode(alTail(xs), mode, alCons(alCons(alHead(xs), mode), acc))
	} else if (xs == nil) {
		return reverse(acc)
	} else {
		return reverse(alCons(alCons(xs, mode), acc))
	}
}

// Prepends `(el . mode)` for every element of proper list `xs` (or car/cdr for dotted pair) onto `rem`.
func xaTrdynPushMode(xs any, mode any, rem any) any {
	if alTruthy(xaProperListP(xs)) {
		return xaAppendFast(xaTrdynTagMode(xs, mode, nil), rem)
	} else {
		return alCons(alCons(alHead(xs), mode), alCons(alCons(alTail(xs), mode), rem))
	}
}

// Pushes typed parameter entries `((x T [pred...]) x ...)` onto the collect worklist (`T` as `'ty`, preds as `'expr`).
func xaTrdynColParams(ps any, rem any) any {
	if (!pairp(ps)) {
		return rem
	} else {
		p := alHead(ps)
		r1 := func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alCons(nth(1, p), alSym("ty")), xaTrdynPushMode(alTail(alTail(p)), alSym("expr"), rem)) }; return rem }()
		return xaTrdynColParams(alTail(ps), r1)
	}
}

// Pushes `let`/`let*`/`par-let` bindings onto the collect worklist (plain `(v rhs)` walks only `rhs` as `'expr`,
// typed `((v T [pred...]) rhs)` walks `T` as `'ty` and preds/`rhs` as `'expr`).
func xaTrdynColBnds(bs any, rem any) any {
	if (!pairp(bs)) {
		return rem
	} else {
		b := alHead(bs)
		r1 := func() any {
			if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
				r0 := alCons(alCons(nth(1, b), alSym("expr")), rem)
				if (pairp(alHead(b)) && pairp(alTail(alHead(b)))) {
					return alCons(alCons(nth(1, alHead(b)), alSym("ty")), xaTrdynPushMode(alTail(alTail(alHead(b))), alSym("expr"), r0))
				} else {
					return r0
				}
			} else {
				return alCons(alCons(b, alSym("expr")), rem)
			}
		}()
		return xaTrdynColBnds(alTail(bs), r1)
	}
}

// Pushes `if-some`/`when-some` binding spec (single `(v e)` / `((v T) e)` or list of bindings) onto `rem`.
func xaTrdynColSome(spec any, rem any) any {
	if (!pairp(spec)) {
		return rem
	} else if symbolp(alHead(spec)) {
		return xaTrdynColBnds([]any{spec}, rem)
	} else if (pairp(alHead(spec)) &&
		pairp(alTail(spec)) &&
		(alTail(alTail(spec)) == nil) &&
		symbolp(alHead(alHead(spec))) &&
		pairp(alTail(alHead(spec))) &&
		(alTail(alTail(alHead(spec))) == nil) &&
		(!(pairp(nth(1, spec)) && pairp(alTail(nth(1, spec))) && (alTail(alTail(nth(1, spec))) == nil)))) {
		return xaTrdynColBnds([]any{spec}, rem)
	} else {
		return xaTrdynColBnds(spec, rem)
	}
}

// Pushes `[-> ret] body...` tail of `def`/`lambda` onto `rem` (`ret` as `'ty`, rest as `'expr`).
func xaTrdynColSigTail(xs any, rem any) any {
	if (pairp(xs) &&
		symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(alStr(alHead(xs)), "->") &&
		pairp(alTail(xs))) {
		return alCons(alCons(nth(1, xs), alSym("ty")), xaTrdynPushMode(alTail(alTail(xs)), alSym("expr"), rem))
	} else {
		return xaTrdynPushMode(xs, alSym("expr"), rem)
	}
}

// Indirection keeping `xa-trdyn-col-sfields` free of non-tail direct self-recursion on wrapped field lists.
func xaTrdynColSfields1(fs any, rem any) any {
	return xaTrdynColSfields(fs, rem)
}

// Pushes `struct`/`defstruct` or `data`-variant field specs onto `rem` (`T` as `'ty`, preds as `'expr`).
func xaTrdynColSfields(fs any, rem any) any {
	if (!pairp(fs)) {
		return rem
	} else {
		f := alHead(fs)
		r1 := func() any {
			if (!pairp(f)) {
				return rem
			} else if pairp(alHead(f)) {
				return xaTrdynColSfields1(f, rem)
			} else if pairp(alTail(f)) {
				return alCons(alCons(nth(1, f), alSym("ty")), xaTrdynPushMode(alTail(alTail(f)), alSym("expr"), rem))
			} else {
				return rem
			}
		}()
		return xaTrdynColSfields(alTail(fs), r1)
	}
}

// Pushes `data` variant specs `(V field...)` onto `rem`.
func xaTrdynColDvars(vs any, rem any) any {
	if (!pairp(vs)) {
		return rem
	} else {
		v := alHead(vs)
		return xaTrdynColDvars(
			alTail(vs),
			func() any { if pairp(v) { return xaTrdynColSfields(alTail(v), rem) }; return rem }(),
		)
	}
}

// Pushes `case` clause bodies onto `rem`, skipping every clause's literal datum key head.
func xaTrdynColCaseCls(cls any, rem any) any {
	if (!pairp(cls)) {
		return rem
	} else {
		cl := alHead(cls)
		return xaTrdynColCaseCls(
			alTail(cls),
			func() any { if pairp(cl) { return xaTrdynPushMode(alTail(cl), alSym("expr"), rem) }; return rem }(),
		)
	}
}

// Pushes `match` (`recv-p` nil) or `recv-match` (`recv-p` t) clauses onto `rem`.
func xaTrdynColMcls(cls any, recvP any, rem any) any {
	if (!pairp(cls)) {
		return rem
	} else {
		cl := alHead(cls)
		r1 := func() any {
			if pairp(cl) {
				pat := alHead(cl)
				r0 := xaTrdynPushMode(alTail(cl), alSym("expr"), rem)
				if (alTruthy(recvP) && alTruthy(xaTrdynHeadP(pat, ":after"))) {
					return xaTrdynPushMode(alTail(pat), alSym("expr"), r0)
				} else {
					return alCons(alCons(pat, alSym("pat")), r0)
				}
			} else {
				return rem
			}
		}()
		return xaTrdynColMcls(alTail(cls), recvP, r1)
	}
}

// Pushes `(record ...)` pattern field items onto `rem` (defaults as `'expr`, sub-patterns as `'pat`).
func xaTrdynColRecItems(its any, rem any) any {
	if (!pairp(its)) {
		return rem
	} else {
		it := alHead(its)
		r1 := func() any {
			if (!(pairp(it) && alTruthy(xaProperListP(it)))) {
				return rem
			} else {
				n := xaListLen(it)
				if alEqual(n, 4) {
					return alCons(alCons(nth(3, it), alSym("expr")), rem)
				} else if alEqual(n, 3) {
					return alCons(alCons(nth(2, it), alSym("pat")), rem)
				} else if alEqual(n, 2) {
					return alCons(alCons(nth(1, it), alSym("pat")), rem)
				} else {
					return rem
				}
			}
		}()
		return xaTrdynColRecItems(alTail(its), r1)
	}
}

// Pushes `impl` body entries onto `rem`: `(:type A T)` walks `T` as `'ty`, method definitions as `'expr`.
func xaTrdynColImpl(es any, rem any) any {
	if (!pairp(es)) {
		return rem
	} else {
		e := alHead(es)
		r1 := func() any { if (alTruthy(xaTrdynHeadP(e, ":type")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) { return alCons(alCons(nth(2, e), alSym("ty")), rem) }; return alCons(alCons(e, alSym("expr")), rem) }()
		return xaTrdynColImpl(alTail(es), r1)
	}
}

// Dispatches one expression/form node `x` for `xa-trdyn-collect-m` in `'expr` mode.
func xaTrdynColExprStep(x any, rem any, acc any, ctx any) any {
	if (!(symbolp(alHead(x)) && (!(alHead(x) == nil)))) {
		return xaTrdynCollectM(xaTrdynPushMode(x, alSym("expr"), rem), acc, ctx)
	} else {
		hn := stringDowncase(alStr(alHead(x)))
		args := alTail(x)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return xaTrdynCollectM(rem, acc, ctx)
		} else if alTruthy(xaTrdynQqFormP(x)) {
			return xaTrdynCollectM(xaTrdynPushMode(xaTrdynQqHoles(x, nil), alSym("expr"), rem), acc, ctx)
		} else if alTruthy(xaTrdynPackFormP(x)) {
			return xaTrdynCollectM(
				xaTrdynPushMode(alTail(args), alSym("expr"), rem),
				func() any { if alTruthy(xaTrdynTyName(alHead(args))) { return acc }; return alCons(alHead(args), acc) }(),
				ctx,
			)
		} else if (alEqual(hn, "case") && pairp(args)) {
			return xaTrdynCollectM(
				alCons(alCons(alHead(args), alSym("expr")), xaTrdynColCaseCls(alTail(args), rem)),
				acc,
				ctx,
			)
		} else if (alTruthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(args)) {
			return xaTrdynCollectM(
				xaTrdynColBnds(alHead(args), xaTrdynPushMode(alTail(args), alSym("expr"), rem)),
				acc,
				ctx,
			)
		} else if (alTruthy(xaStrIn(hn, "mv-let", "bind")) && pairp(args)) {
			return xaTrdynCollectM(
				xaTrdynColParams(alHead(args), xaTrdynPushMode(alTail(args), alSym("expr"), rem)),
				acc,
				ctx,
			)
		} else if (alTruthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args)) {
			return xaTrdynCollectM(
				xaTrdynColSome(alHead(args), xaTrdynPushMode(alTail(args), alSym("expr"), rem)),
				acc,
				ctx,
			)
		} else if (alEqual(hn, "match") && pairp(args)) {
			return xaTrdynCollectM(
				alCons(alCons(alHead(args), alSym("expr")), xaTrdynColMcls(alTail(args), nil, rem)),
				acc,
				ctx,
			)
		} else if alEqual(hn, "recv-match") {
			return xaTrdynCollectM(xaTrdynColMcls(args, true, rem), acc, ctx)
		} else if (alTruthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args)) {
			return xaTrdynCollectM(
				alCons(alCons(alHead(args), alSym("pat")), xaTrdynPushMode(alTail(args), alSym("expr"), rem)),
				acc,
				ctx,
			)
		} else if (alEqual(hn, "lambda") && pairp(args)) {
			return xaTrdynCollectM(xaTrdynColParams(alHead(args), xaTrdynColSigTail(alTail(args), rem)), acc, ctx)
		} else if (alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			r1 := xaTrdynColParams(nth(1, args), xaTrdynColSigTail(alTail(alTail(args)), rem))
			r2 := func() any { if pairp(alHead(args)) { return xaTrdynPushMode(alTail(alHead(args)), alSym("ty"), r1) }; return r1 }()
			return xaTrdynCollectM(r2, acc, ctx)
		} else if (alTruthy(xaStrIn(hn, "struct", "defstruct")) && pairp(args)) {
			return xaTrdynCollectM(xaTrdynColSfields(alTail(args), rem), acc, ctx)
		} else if (alEqual(hn, "data") && pairp(args)) {
			return xaTrdynCollectM(xaTrdynColDvars(alTail(args), rem), acc, ctx)
		} else if (alTruthy(xaStrIn(hn, "type", "newtype")) && pairp(args) && pairp(alTail(args))) {
			return xaTrdynCollectM(alCons(alCons(nth(1, args), alSym("ty")), rem), acc, ctx)
		} else if (alEqual(hn, "impl") && pairp(args)) {
			return xaTrdynCollectM(xaTrdynColImpl(alTail(args), rem), acc, ctx)
		} else if (alEqual(hn, "__xa_mod_top") && pairp(args) && pairp(alTail(args))) {
			return xaTrdynCollectM(alCons(alCons(nth(1, args), alSym("expr")), rem), acc, ctx)
		} else if alTruthy(xaStrIn(
			hn,
			"__xa_struct_meta",
			"__xa_data_meta",
			"__xa_type_meta",
			"__xa_newtype_meta",
			"__xa_trait_meta",
			"__xa_trait_meta2",
		)) {
			return xaTrdynCollectM(xaTrdynPushMode(args, alSym("ty"), rem), acc, ctx)
		} else if (alEqual(hn, "__xa_uniq") && pairp(args) && pairp(alTail(args))) {
			q := xaNthSafe(2, args)
			r1 := func() any { if (alTruthy(xaTrdynHeadP(q, "quote")) && pairp(alTail(q))) { return alCons(alCons(nth(1, q), alSym("ty")), rem) }; return rem }()
			return xaTrdynCollectM(alCons(alCons(nth(1, args), alSym("expr")), r1), acc, ctx)
		} else if (alTruthy(xaStrIn(hn, "law", "bidi-law", "verify-theorem")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return xaTrdynCollectM(
				xaTrdynColParams(nth(1, args), xaTrdynPushMode(alTail(alTail(args)), alSym("expr"), rem)),
				acc,
				ctx,
			)
		} else {
			return xaTrdynCollectM(xaTrdynPushMode(args, alSym("expr"), rem), acc, ctx)
		}
	}
}

// Mode-tagged collector of dyn specs: `'ty` recognizes `(dyn spec)` types, `'pat` walks pattern type/default slots,
// and `'expr` walks declarations/expressions without treating local `(dyn ...)` calls, `let` bindings, or `case`
// datum lists as dyn types.
func xaTrdynCollectM(stk any, acc any, ctx any) any {
	if (stk == nil) {
		return acc
	} else {
		it := alHead(stk)
		x := alHead(it)
		mode := alTail(it)
		rem := alTail(stk)
		if (pairp(x) == nil) {
			return xaTrdynCollectM(rem, acc, ctx)
		} else if alEq(mode, alSym("ty")) {
			if (alTruthy(xaTrdynHeadP(x, "quote")) || alTruthy(xaTrdynHeadP(x, "__xa_vec_lit"))) {
				return xaTrdynCollectM(rem, acc, ctx)
			} else if alTruthy(xaTrdynQqFormP(x)) {
				return xaTrdynCollectM(xaTrdynPushMode(xaTrdynQqHoles(x, nil), alSym("expr"), rem), acc, ctx)
			} else if alTruthy(xaTrdynDynTyP(x, ctx)) {
				return xaTrdynCollectM(rem, alCons(nth(1, x), acc), ctx)
			} else if alTruthy(xaTrdynPackFormP(x)) {
				return xaTrdynCollectM(
					xaTrdynPushMode(alTail(alTail(x)), alSym("expr"), rem),
					func() any { if alTruthy(xaTrdynTyName(nth(1, x))) { return acc }; return alCons(nth(1, x), acc) }(),
					ctx,
				)
			} else {
				return xaTrdynCollectM(xaTrdynPushMode(x, alSym("ty"), rem), acc, ctx)
			}
		} else if alEq(mode, alSym("pat")) {
			if (alTruthy(xaTrdynHeadP(x, "quote")) || alTruthy(xaTrdynHeadP(x, "__xa_vec_lit"))) {
				return xaTrdynCollectM(rem, acc, ctx)
			} else if (alTruthy(xaTrdynHeadP(x, ":")) && alTruthy(xaProperListP(x)) && alEqual(xaListLen(x), 3)) {
				return xaTrdynCollectM(
					alCons(alCons(nth(1, x), alSym("pat")), alCons(alCons(nth(2, x), alSym("ty")), rem)),
					acc,
					ctx,
				)
			} else if alTruthy(xaTrdynHeadP(x, "record")) {
				return xaTrdynCollectM(xaTrdynColRecItems(alTail(x), rem), acc, ctx)
			} else {
				return xaTrdynCollectM(xaTrdynPushMode(alTail(x), alSym("pat"), rem), acc, ctx)
			}
		} else {
			return xaTrdynColExprStep(x, rem, acc, ctx)
		}
	}
}

// Every dyn spec written in type positions or `(pack-dyn spec e)` coercions of a form list, quoted data and
// non-type positions (`let` bindings, `case` keys, expression calls) excluded.
func xaTrdynCollect(stk any, acc any, ctx any) any {
	return xaTrdynCollectM(xaTrdynTagMode(stk, alSym("expr"), nil), acc, ctx)
}

// Every dyn spec written inside a list of pure type expressions (e.g. trait record signatures).
func xaTrdynCollectTy(stk any, acc any, ctx any) any {
	return xaTrdynCollectM(xaTrdynTagMode(stk, alSym("ty"), nil), acc, ctx)
}

// Tests whether a form is a `(dyn spec)` type: the spec names a declared or seeded trait (with `ctx` the symbol
// `all`, any spec). A list headed by a variable named `dyn`, such as the binding `(dyn (if ...))`, names none.
func xaTrdynDynTyP(x any, ctx any) any {
	return alAnd(
		xaTrdynHeadP(x, "dyn"),
		func() any {
			return alAnd(
				pairp(alTail(x)),
				func() any {
					return alAnd(
						(alTail(alTail(x)) == nil),
						func() any {
							return alOr(
								alEq(ctx, alSym("all")),
								func() any {
									return func() any {
										sp := nth(1, x)
										if (symbolp(sp) && (!(sp == nil))) {
											return (!(xaTrmpTrec(stringDowncase(alStr(sp)), ctx) == nil))
										} else if (pairp(sp) && symbolp(alHead(sp)) && (!(alHead(sp) == nil))) {
											return (!(xaTrmpTrec(stringDowncase(alStr(alHead(sp))), ctx) == nil))
										} else {
											return nil
										}
									}()
								},
							)
						},
					)
				},
			)
		},
	)
}

// Tests whether a form is a `(pack-dyn spec expr)` coercion: exactly two operands, so a `case` clause such as
// `(pack-dyn t)` that merely names the symbol is never read as one.
func xaTrdynPackFormP(x any) any {
	return alAnd(
		xaTrdynHeadP(x, "pack-dyn"),
		func() any {
			return (pairp(alTail(x)) && pairp(alTail(alTail(x))) && (alTail(alTail(alTail(x))) == nil))
		},
	)
}

// Tests whether a form is a one-operand `quasiquote` template: its body is data, and only its depth-0 `,` and `,@`
// holes are code, so a macro emitting `(pack-dyn Trait ,e)` names no trait of the unit that defines the macro.
func xaTrdynQqFormP(x any) any {
	return alAnd(
		xaTrdynHeadP(x, "quasiquote"),
		func() any {
			return (pairp(alTail(x)) && (alTail(alTail(x)) == nil))
		},
	)
}

// Pushes the depth-0 hole expressions of a `quasiquote` template onto a walk stack (the template itself is data).
func xaTrdynQqHoles(x any, rest any) any {
	return xaAppendFast(xaChkPushQqUnqRaw([]any{alCons(nth(1, x), 0)}, nil), rest)
}

// Pushes the elements of a list onto a walk stack (a list's tail is never itself treated as a form, so
// `(f x dyn (g))` names no dyn type); a dotted tail is pushed as one item.
func xaTrdynPushElems(x any, rest any) any {
	if alTruthy(xaProperListP(x)) {
		return xaAppendFast(x, rest)
	} else {
		return alCons(alHead(x), alCons(alTail(x), rest))
	}
}

// Fails on a quoted dyn struct tag written in source (`'|__struct_ dyn:t|`): dyn values are built only by
// pack-dyn, whose lowering Pass B emits after this check; source naming a generated thunk or stub fails too.
func xaTrdynChkForge(stk any) any {
	if (stk == nil) {
		return true
	} else if pairp(alHead(stk)) {
		return xaTrdynChkForge(alCons(alHead(alHead(stk)), alCons(alTail(alHead(stk)), alTail(stk))))
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(alLen(alStr(alHead(stk))) > 13) &&
		alEqual(stringDowncase(alSub(alStr(alHead(stk)), 0, 14)), "__struct_ dyn:")) {
		panic("Type error: dyn values are built only by pack-dyn")
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		alTruthy(xaTrdynGenNameP(stringDowncase(alStr(alHead(stk)))))) {
		panic(alCat("Type error: ", alCat(alStr(alHead(stk)), " names a compiler-generated dyn thunk or stub")))
	} else {
		return xaTrdynChkForge(alTail(stk))
	}
}

// Tests whether a name is one Pass B generates for dyn thunks (`__xat_dyn_`) or check-copy stubs (`__xat_stub_`).
func xaTrdynGenNameP(nm any) any {
	return (((alLen(nm) > 10) && alEqual(alSub(nm, 0, 10), "__xat_dyn_")) ||
		((alLen(nm) > 11) && alEqual(alSub(nm, 0, 11), "__xat_stub_")))
}

// Trait-pass gate (`xa-tr-needs-loop`): a form needs Pass A when it writes a `pack-dyn` or a forged dyn tag, so
// a trait-free unit still gets the unknown-trait and forging diagnostics (a `(dyn T)` type with no trait in
// scope is left to the type checker, as a list headed by a variable named `dyn` is not a type).
func xaTrdynNeedsP(stk any, n any) any {
	if (stk == nil) {
		return nil
	} else if pairp(alHead(stk)) {
		if alTruthy(xaTrdynPackFormP(alHead(stk))) {
			return true
		} else {
			return xaTrdynNeedsP(xaTrdynPushElems(alHead(stk), alTail(stk)), (n + 1))
		}
	} else if (symbolp(alHead(stk)) &&
		(!(alHead(stk) == nil)) &&
		(alLen(alStr(alHead(stk))) > 13) &&
		alEqual(stringDowncase(alSub(alStr(alHead(stk)), 0, 14)), "__struct_ dyn:")) {
		return true
	} else {
		return xaTrdynNeedsP(alTail(stk), (n + 1))
	}
}

// Tests whether a form list uses any dyn type or pack-dyn (Pass A's fast-path gate).
func xaTrdynFormsUseP(forms any) any {
	return pairp(xaTrdynCollect([]any{forms}, nil, alSym("all")))
}

// Nominal type of one dyn spec, validating its trait, effect arguments and bindings.
func xaTrdynSpecType(spec any, ctx any) any {
	p := xaTrdynSpecParseX(spec, ctx)
	trec := xaTrmpTrec(nth(0, p), ctx)
	tdisp := xaTrTraitDisp(nth(0, p), ctx)
	_k := func() any { if (trec == nil) { return func() any { panic(alCat("Type error: unknown trait ", alCat(nth(0, p), " in a dyn type"))) }() }; return true }()
	n := xaListLen(xaTrefTrecEps(trec))
	_n := func() any { if (xaListLen(nth(1, p)) > n) { return func() any { panic(alCat("Type error: (dyn ", alCat(tdisp, alCat(") gives more effect arguments than trait ", alCat(tdisp, " declares"))))) }() }; return true }()
	sets := xaTrdynSpecSets(nth(1, p), n, tdisp, nil)
	return xaTrdynNomType(xaTrdynNomName(nth(0, p), nth(2, p)), xaTrdynRenderAll(sets, nil))
}

// One metadata-only struct record per distinct dyn nominal the specs name, after the object-safety and binding
// checks; returns `(names-avl . metas)`.
func xaTrdynMetas(specs any, ctx any, seen any, acc any) any {
	if (specs == nil) {
		return alCons(seen, reverse(acc))
	} else {
		p := xaTrdynSpecParseX(alHead(specs), ctx)
		nm := xaTrdynNomName(nth(0, p), nth(2, p))
		if alTruthy(xaSbHasP(nm, seen)) {
			return xaTrdynMetas(alTail(specs), ctx, seen, acc)
		} else {
			_t := xaTrdynSpecType(alHead(specs), ctx)
			return xaTrdynMetas(
				alTail(specs),
				ctx,
				xaAvlPut(nm, true, seen),
				alCons(xaTrdynStructMeta(nth(0, p), nth(2, p), nm, ctx), acc),
			)
		}
	}
}

// The `(__xa_struct_meta " dyn:<t>" ...)` record of one nominal: slot 1 the receiver (`any`), then one field per
// slot-order method typed `(fn (any A2 ...) R E)`, the trait's effect parameters its own. The thunk's own dyn
// parameter is written `any` here so it adds no negative occurrence: the effect variance is the trait's.
func xaTrdynStructMeta(tlow any, binds any, nm any, ctx any) any {
	trec := xaTrmpTrec(tlow, ctx)
	tdisp := xaTrTraitDisp(tlow, ctx)
	order := xaTrdynSlotOrder(tlow, ctx)
	ub := xaTrdynUnboundAssoc(order, binds, ctx)
	_ub := func() any { if (ub == nil) { return true }; return func() any { panic(alCat("Type error: (dyn ", alCat(tdisp, alCat(") must bind associated type ", alCat(alHead(ub), alCat(" used by method ", alCat(alTail(ub), alCat("; write (dyn (", alCat(tdisp, alCat(" (= (", alCat(alHead(ub), ") T)))"))))))))))) }() }()
	_s := xaTrdynChkSafe(tlow, binds, ctx, 0)
	eps := xaTrefTrecEps(trec)
	raws := alCons(alSym("any"), xaTrdynFieldTypes(order, alSym("any"), binds, ctx, nil))
	return []any{
		alSym("__xa_struct_meta"),
		nm,
		xaListLen(raws),
		alCons("any", xaTrdynFnKinds(alTail(raws), nil)),
		xaListLen(eps),
		raws,
		eps,
	}
}

// `"fn"` kind strings, one per thunk field.
func xaTrdynFnKinds(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else {
		return xaTrdynFnKinds(alTail(xs), alCons("fn", acc))
	}
}

// Thunk field types of the slot-order methods.
func xaTrdynFieldTypes(order any, selft any, binds any, ctx any, acc any) any {
	if (order == nil) {
		return reverse(acc)
	} else {
		return xaTrdynFieldTypes(
			alTail(order),
			selft,
			binds,
			ctx,
			alCons(xaTrdynMethodFty(alHead(order), selft, binds, ctx, nil), acc),
		)
	}
}

// Function type of one slot's thunk: the dyn value, then the method's other parameters, its result and clause,
// all with bound associated types substituted and the effect clause under `sigma` (nil keeps variables).
func xaTrdynMethodFty(ent any, selft any, binds any, ctx any, sigma any) any {
	r := alTail(ent)
	tp := alHead(xaTrmpTrecTps(xaTrmpTrec(alHead(ent), ctx)))
	ps := xaTrefSubst(xaTrdynBindTys(xaTrefPtys(alTail(nth(2, r)), nil), binds, tp, nil), sigma)
	ret := xaTrefSubst(xaTrdynBindTy(nth(3, r), binds, tp), sigma)
	return []any{alSym("fn"), alCons(selft, ps), ret, xaTrefRender(xaTrefNorm(nth(4, r), sigma))}
}

// Rewrites `(dyn spec)` to its nominal type inside a pure type expression.
func xaTrdynRwTy(x any, ctx any) any {
	if (pairp(x) == nil) {
		return x
	} else if (alTruthy(xaTrdynHeadP(x, "quote")) || alTruthy(xaTrdynHeadP(x, "__xa_vec_lit"))) {
		return x
	} else if alTruthy(xaTrdynQqFormP(x)) {
		return []any{alHead(x), xaTrdynRwQq(nth(1, x), 0, ctx)}
	} else if alTruthy(xaTrdynDynTyP(x, ctx)) {
		return xaTrdynSpecType(nth(1, x), ctx)
	} else if alTruthy(xaTrdynPackFormP(x)) {
		return alCons(alHead(x), alCons(xaTrdynNominal(nth(1, x), ctx), xaTrdynRwElems(alTail(alTail(x)), ctx, nil)))
	} else {
		return xaTrdynRwTyElems(x, ctx, nil)
	}
}

// Rewrites each element of a type list in `'ty` mode, preserving dotted tails.
func xaTrdynRwTyElems(xs any, ctx any, acc any) any {
	if pairp(xs) {
		return xaTrdynRwTyElems(alTail(xs), ctx, alCons(xaTrdynRwTy1(alHead(xs), ctx), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Indirection keeping `xa-trdyn-rw-ty` free of non-tail direct self-recursion.
func xaTrdynRwTy1(x any, ctx any) any {
	return xaTrdynRwTy(x, ctx)
}

// Rewrites typed parameter entries `((x T [pred...]) x ...)` (`T` as type, preds as expr).
func xaTrdynRwParams(ps any, ctx any, acc any) any {
	if (!pairp(ps)) {
		return xaRevPrepend(acc, ps)
	} else {
		p := alHead(ps)
		np := func() any { if (pairp(p) && pairp(alTail(p))) { return alCons(alHead(p), alCons(xaTrdynRwTy1(nth(1, p), ctx), xaTrdynRwElems(alTail(alTail(p)), ctx, nil))) }; return p }()
		return xaTrdynRwParams(alTail(ps), ctx, alCons(np, acc))
	}
}

// Rewrites `let`/`let*`/`par-let` bindings (plain `(v rhs)` keeps `v` verbatim; typed `((v T [pred...]) rhs)` rewrites `T`).
func xaTrdynRwBnds(bs any, ctx any, acc any) any {
	if (!pairp(bs)) {
		return xaRevPrepend(acc, bs)
	} else {
		b := alHead(bs)
		nb := func() any {
			if (pairp(b) && pairp(alTail(b)) && (alTail(alTail(b)) == nil)) {
				nlhs := func() any { if (pairp(alHead(b)) && pairp(alTail(alHead(b)))) { return alCons(alHead(alHead(b)), alCons(xaTrdynRwTy1(nth(1, alHead(b)), ctx), xaTrdynRwElems(alTail(alTail(alHead(b))), ctx, nil))) }; return alHead(b) }()
				return []any{nlhs, xaTrdynRw1(nth(1, b), ctx)}
			} else {
				return xaTrdynRw1(b, ctx)
			}
		}()
		return xaTrdynRwBnds(alTail(bs), ctx, alCons(nb, acc))
	}
}

// Rewrites `if-some`/`when-some` binding spec.
func xaTrdynRwSome(spec any, ctx any) any {
	if (!pairp(spec)) {
		return spec
	} else if symbolp(alHead(spec)) {
		return alHead(xaTrdynRwBnds([]any{spec}, ctx, nil))
	} else if (pairp(alHead(spec)) &&
		pairp(alTail(spec)) &&
		(alTail(alTail(spec)) == nil) &&
		symbolp(alHead(alHead(spec))) &&
		pairp(alTail(alHead(spec))) &&
		(alTail(alTail(alHead(spec))) == nil) &&
		(!(pairp(nth(1, spec)) && pairp(alTail(nth(1, spec))) && (alTail(alTail(nth(1, spec))) == nil)))) {
		return alHead(xaTrdynRwBnds([]any{spec}, ctx, nil))
	} else {
		return xaTrdynRwBnds(spec, ctx, nil)
	}
}

// Rewrites `[-> ret] body...` tail of `def`/`lambda`.
func xaTrdynRwSigTail(xs any, ctx any) any {
	if (pairp(xs) &&
		symbolp(alHead(xs)) &&
		(!(alHead(xs) == nil)) &&
		alEqual(alStr(alHead(xs)), "->") &&
		pairp(alTail(xs))) {
		return alCons(alHead(xs), alCons(xaTrdynRwTy1(nth(1, xs), ctx), xaTrdynRwElems(alTail(alTail(xs)), ctx, nil)))
	} else {
		return xaTrdynRwElems(xs, ctx, nil)
	}
}

// Indirection keeping `xa-trdyn-rw-sfields` free of non-tail direct self-recursion on wrapped field lists.
func xaTrdynRwSfields1(fs any, ctx any) any {
	return xaTrdynRwSfields(fs, ctx, nil)
}

// Rewrites `struct`/`defstruct` or `data`-variant field specs.
func xaTrdynRwSfields(fs any, ctx any, acc any) any {
	if (!pairp(fs)) {
		return xaRevPrepend(acc, fs)
	} else {
		f := alHead(fs)
		nf := func() any {
			if (!pairp(f)) {
				return f
			} else if pairp(alHead(f)) {
				return xaTrdynRwSfields1(f, ctx)
			} else if pairp(alTail(f)) {
				return alCons(alHead(f), alCons(xaTrdynRwTy1(nth(1, f), ctx), xaTrdynRwElems(alTail(alTail(f)), ctx, nil)))
			} else {
				return f
			}
		}()
		return xaTrdynRwSfields(alTail(fs), ctx, alCons(nf, acc))
	}
}

// Rewrites `data` variant specs `(V field...)`.
func xaTrdynRwDvars(vs any, ctx any, acc any) any {
	if (!pairp(vs)) {
		return xaRevPrepend(acc, vs)
	} else {
		v := alHead(vs)
		nv := func() any { if pairp(v) { return alCons(alHead(v), xaTrdynRwSfields(alTail(v), ctx, nil)) }; return v }()
		return xaTrdynRwDvars(alTail(vs), ctx, alCons(nv, acc))
	}
}

// Rewrites `case` clause bodies while keeping each clause's literal datum key head verbatim.
func xaTrdynRwCaseCls(cls any, ctx any, acc any) any {
	if (!pairp(cls)) {
		return xaRevPrepend(acc, cls)
	} else {
		cl := alHead(cls)
		ncl := func() any { if pairp(cl) { return alCons(alHead(cl), xaTrdynRwElems(alTail(cl), ctx, nil)) }; return cl }()
		return xaTrdynRwCaseCls(alTail(cls), ctx, alCons(ncl, acc))
	}
}

// Rewrites a pattern: `(: inner T)` rewrites `T` as type, `(record ...)` defaults as expr, sub-patterns as pat.
func xaTrdynRwPat(p any, ctx any) any {
	if (!pairp(p)) {
		return p
	} else if (alTruthy(xaTrdynHeadP(p, "quote")) || alTruthy(xaTrdynHeadP(p, "__xa_vec_lit"))) {
		return p
	} else if (alTruthy(xaTrdynHeadP(p, ":")) && alTruthy(xaProperListP(p)) && alEqual(xaListLen(p), 3)) {
		return []any{alHead(p), xaTrdynRwPat1(nth(1, p), ctx), xaTrdynRwTy1(nth(2, p), ctx)}
	} else if alTruthy(xaTrdynHeadP(p, "record")) {
		return alCons(alHead(p), xaTrdynRwRecItems(alTail(p), ctx, nil))
	} else {
		return alCons(alHead(p), xaTrdynRwPatElems(alTail(p), ctx, nil))
	}
}

// Indirection keeping `xa-trdyn-rw-pat` free of non-tail direct self-recursion.
func xaTrdynRwPat1(p any, ctx any) any {
	return xaTrdynRwPat(p, ctx)
}

// Rewrites sub-pattern list elements in `'pat` mode.
func xaTrdynRwPatElems(xs any, ctx any, acc any) any {
	if pairp(xs) {
		return xaTrdynRwPatElems(alTail(xs), ctx, alCons(xaTrdynRwPat1(alHead(xs), ctx), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Rewrites `(record ...)` pattern field items.
func xaTrdynRwRecItems(its any, ctx any, acc any) any {
	if (!pairp(its)) {
		return xaRevPrepend(acc, its)
	} else {
		it := alHead(its)
		nit := func() any {
			if (!(pairp(it) && alTruthy(xaProperListP(it)))) {
				return it
			} else {
				n := xaListLen(it)
				if alEqual(n, 4) {
					return []any{nth(0, it), nth(1, it), nth(2, it), xaTrdynRw1(nth(3, it), ctx)}
				} else if alEqual(n, 3) {
					return []any{nth(0, it), nth(1, it), xaTrdynRwPat1(nth(2, it), ctx)}
				} else if alEqual(n, 2) {
					return []any{nth(0, it), xaTrdynRwPat1(nth(1, it), ctx)}
				} else {
					return it
				}
			}
		}()
		return xaTrdynRwRecItems(alTail(its), ctx, alCons(nit, acc))
	}
}

// Rewrites `match` / `recv-match` clauses.
func xaTrdynRwMcls(cls any, recvP any, ctx any, acc any) any {
	if (!pairp(cls)) {
		return xaRevPrepend(acc, cls)
	} else {
		cl := alHead(cls)
		ncl := func() any {
			if pairp(cl) {
				pat := alHead(cl)
				return alCons(func() any { if (alTruthy(recvP) && alTruthy(xaTrdynHeadP(pat, ":after"))) { return alCons(alHead(pat), xaTrdynRwElems(alTail(pat), ctx, nil)) }; return xaTrdynRwPat1(pat, ctx) }(), xaTrdynRwElems(alTail(cl), ctx, nil))
			} else {
				return cl
			}
		}()
		return xaTrdynRwMcls(alTail(cls), recvP, ctx, alCons(ncl, acc))
	}
}

// Rewrites `impl` body entries (`(:type A T)` rewrites `T` as type, methods as forms).
func xaTrdynRwImpl(es any, ctx any, acc any) any {
	if (!pairp(es)) {
		return xaRevPrepend(acc, es)
	} else {
		e := alHead(es)
		ne := func() any { if (alTruthy(xaTrdynHeadP(e, ":type")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) { return []any{nth(0, e), nth(1, e), xaTrdynRwTy1(nth(2, e), ctx)} }; return xaTrdynRw1(e, ctx) }()
		return xaTrdynRwImpl(alTail(es), ctx, alCons(ne, acc))
	}
}

// Rewrites `(dyn spec)` in type positions and `(pack-dyn spec e)` in expressions of a form/expression tree,
// leaving quoted data, quasiquote templates (outside holes), `case` datum lists, `let` binder pairs, and
// expression calls `(dyn ...)` untouched.
func xaTrdynRw(x any, ctx any) any {
	if (pairp(x) == nil) {
		return x
	} else if (!(symbolp(alHead(x)) && (!(alHead(x) == nil)))) {
		return xaTrdynRwElems(x, ctx, nil)
	} else {
		hd := alHead(x)
		hn := stringDowncase(alStr(alHead(x)))
		args := alTail(x)
		if (alEqual(hn, "quote") || alEqual(hn, "__xa_vec_lit")) {
			return x
		} else if alTruthy(xaTrdynQqFormP(x)) {
			return []any{hd, xaTrdynRwQq(alHead(args), 0, ctx)}
		} else if alTruthy(xaTrdynPackFormP(x)) {
			return alCons(hd, alCons(xaTrdynNominal(alHead(args), ctx), xaTrdynRwElems(alTail(args), ctx, nil)))
		} else if (alEqual(hn, "case") && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRw1(alHead(args), ctx), xaTrdynRwCaseCls(alTail(args), ctx, nil)))
		} else if (alTruthy(xaStrIn(hn, "let", "let*", "par-let")) && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRwBnds(alHead(args), ctx, nil), xaTrdynRwElems(alTail(args), ctx, nil)))
		} else if (alTruthy(xaStrIn(hn, "mv-let", "bind")) && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRwParams(alHead(args), ctx, nil), xaTrdynRwElems(alTail(args), ctx, nil)))
		} else if (alTruthy(xaStrIn(hn, "if-some", "when-some")) && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRwSome(alHead(args), ctx), xaTrdynRwElems(alTail(args), ctx, nil)))
		} else if (alEqual(hn, "match") && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRw1(alHead(args), ctx), xaTrdynRwMcls(alTail(args), nil, ctx, nil)))
		} else if alEqual(hn, "recv-match") {
			return alCons(hd, xaTrdynRwMcls(args, true, ctx, nil))
		} else if (alTruthy(xaStrIn(hn, "if-match", "when-match")) && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRwPat1(alHead(args), ctx), xaTrdynRwElems(alTail(args), ctx, nil)))
		} else if (alEqual(hn, "lambda") && pairp(args)) {
			return alCons(hd, alCons(xaTrdynRwParams(alHead(args), ctx, nil), xaTrdynRwSigTail(alTail(args), ctx)))
		} else if (alTruthy(xaStrIn(hn, "def", "def-", "defun", "defun-local")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			nhdr := func() any { if pairp(alHead(args)) { return alCons(alHead(alHead(args)), xaTrdynRwTyElems(alTail(alHead(args)), ctx, nil)) }; return alHead(args) }()
			return alCons(hd, alCons(nhdr, alCons(xaTrdynRwParams(nth(1, args), ctx, nil), xaTrdynRwSigTail(alTail(alTail(args)), ctx))))
		} else if (alTruthy(xaStrIn(hn, "struct", "defstruct")) && pairp(args)) {
			return alCons(hd, alCons(alHead(args), xaTrdynRwSfields(alTail(args), ctx, nil)))
		} else if (alEqual(hn, "data") && pairp(args)) {
			return alCons(hd, alCons(alHead(args), xaTrdynRwDvars(alTail(args), ctx, nil)))
		} else if (alTruthy(xaStrIn(hn, "type", "newtype")) && pairp(args) && pairp(alTail(args))) {
			return alCons(hd, alCons(alHead(args), alCons(xaTrdynRwTy1(nth(1, args), ctx), alTail(alTail(args)))))
		} else if (alEqual(hn, "impl") && pairp(args)) {
			return alCons(hd, alCons(alHead(args), xaTrdynRwImpl(alTail(args), ctx, nil)))
		} else if (alEqual(hn, "__xa_mod_top") && pairp(args) && pairp(alTail(args))) {
			return []any{hd, alHead(args), xaTrdynRw1(nth(1, args), ctx)}
		} else if alTruthy(xaStrIn(
			hn,
			"__xa_struct_meta",
			"__xa_data_meta",
			"__xa_type_meta",
			"__xa_newtype_meta",
			"__xa_trait_meta",
			"__xa_trait_meta2",
		)) {
			return alCons(hd, xaTrdynRwTyElems(args, ctx, nil))
		} else if (alEqual(hn, "__xa_uniq") && pairp(args) && pairp(alTail(args))) {
			q := xaNthSafe(2, args)
			nq := func() any { if (alTruthy(xaTrdynHeadP(q, "quote")) && pairp(alTail(q))) { return []any{alHead(q), xaTrdynRwTy1(nth(1, q), ctx)} }; return q }()
			if pairp(alTail(alTail(args))) {
				return alCons(hd, alCons(alHead(args), alCons(xaTrdynRw1(nth(1, args), ctx), alCons(nq, alTail(alTail(alTail(args)))))))
			} else {
				return []any{hd, alHead(args), xaTrdynRw1(nth(1, args), ctx)}
			}
		} else if (alTruthy(xaStrIn(hn, "law", "bidi-law", "verify-theorem")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return alCons(hd, alCons(alHead(args), alCons(xaTrdynRwParams(nth(1, args), ctx, nil), xaTrdynRwElems(alTail(alTail(args)), ctx, nil))))
		} else {
			return alCons(hd, xaTrdynRwElems(args, ctx, nil))
		}
	}
}

// Rewrites each element of a list (never its tails as forms), keeping a dotted tail as written.
func xaTrdynRwElems(xs any, ctx any, acc any) any {
	if pairp(xs) {
		return xaTrdynRwElems(alTail(xs), ctx, alCons(xaTrdynRw1(alHead(xs), ctx), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Indirection keeping `xa-trdyn-rw` free of non-tail direct self-recursion.
func xaTrdynRw1(x any, ctx any) any {
	return xaTrdynRw(x, ctx)
}

// Rebuilds a quasiquote template at nesting `depth`, rewriting only its depth-0 `,` / `,@` holes as code; nested
// templates step the depth exactly as `xa-chk-push-qq-unq-raw` does, and `__xa_vec_lit` elements stay elements.
func xaTrdynRwQq(x any, depth any, ctx any) any {
	if (pairp(x) == nil) {
		return x
	} else if ((alTruthy(xaTrdynHeadP(x, "unquote")) || alTruthy(xaTrdynHeadP(x, "unquote-splicing"))) &&
		pairp(alTail(x)) &&
		(alTail(alTail(x)) == nil)) {
		return []any{
			alHead(x),
			func() any { if alEqual(depth, 0) { return xaTrdynRw1(nth(1, x), ctx) }; return xaTrdynRwQq1(nth(1, x), (depth - 1), ctx) }(),
		}
	} else if alTruthy(xaTrdynQqFormP(x)) {
		return []any{alHead(x), xaTrdynRwQq1(nth(1, x), (depth + 1), ctx)}
	} else if alTruthy(xaTrdynHeadP(x, "__xa_vec_lit")) {
		return alCons(alHead(x), xaTrdynRwQqElems(alTail(x), depth, ctx, nil))
	} else {
		return alCons(xaTrdynRwQq1(alHead(x), depth, ctx), xaTrdynRwQq1(alTail(x), depth, ctx))
	}
}

// Rebuilds each element of a quasiquoted `__xa_vec_lit` element list, keeping a dotted tail as written.
func xaTrdynRwQqElems(xs any, depth any, ctx any, acc any) any {
	if pairp(xs) {
		return xaTrdynRwQqElems(alTail(xs), depth, ctx, alCons(xaTrdynRwQq1(alHead(xs), depth, ctx), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Indirection keeping `xa-trdyn-rw-qq` free of non-tail direct self-recursion.
func xaTrdynRwQq1(x any, depth any, ctx any) any {
	return xaTrdynRwQq(x, depth, ctx)
}

// Pass A entry (Section 4.2): checks object safety for every trait a dyn type or pack-dyn names, prepends one
// metadata-only struct record per nominal (no constructor, predicate or accessor) and rewrites dyn types; takes
// and returns Pass A's `(forms . ctx)`, recording each nominal's spec in `ctx` for Pass B.
func xaTrdynPassA(forms0 any, r any) any {
	forms := alHead(r)
	ctx0 := alTail(r)
	_fg := xaTrdynChkForge([]any{forms})
	tns := xaTrdynTraitNames(
		forms0,
		func() any {
			h := xaAvlGet(" ?ifm", ctx0)
			if alTruthy(h) {
				return alTail(h)
			} else {
				return nil
			}
		}(),
		nil,
	)
	notes := xaTrmpNotes(ctx0)
	specs := xaTrdynCollect(
		[]any{forms},
		xaTrdynAbSpecs(notes, ctx0, xaTrdynTrecSpecs(tns, ctx0, nil)),
		ctx0,
	)
	if (specs == nil) {
		return r
	} else {
		ctx := xaTrdynRwAbAll(notes, ctx0, xaTrdynRwTrecs(tns, ctx0, ctx0))
		mr := xaTrdynMetas(reverse(specs), ctx, nil, nil)
		return alCons(xaAppendFast(alTail(mr), xaTrdynRw(forms, ctx)), xaTrdynNoteNoms(specs, ctx))
	}
}

// Lowercase names of the traits a unit declares (its `trait` forms) and seeds (sibling trait records).
func xaTrdynTraitNames(forms any, ifm any, acc any) any {
	if pairp(forms) {
		f := alHead(forms)
		h := func() any { if (alTruthy(xaTrdynHeadP(f, "trait")) && pairp(alTail(f))) { return nth(1, f) }; return nil }()
		nm := func() any {
			if (symbolp(h) && (!(h == nil))) {
				return h
			} else if (pairp(h) && symbolp(alHead(h))) {
				return alHead(h)
			} else {
				return nil
			}
		}()
		return xaTrdynTraitNames(
			alTail(forms),
			ifm,
			func() any { if alTruthy(nm) { return alCons(stringDowncase(alStr(nm)), acc) }; return acc }(),
		)
	} else if pairp(ifm) {
		m := alHead(ifm)
		return xaTrdynTraitNames(
			nil,
			alTail(ifm),
			func() any {
				if ((alTruthy(xaTrdynHeadP(m, "__xa_trait_meta2")) || alTruthy(xaTrdynHeadP(m, "__xa_trait_meta"))) &&
					pairp(alTail(m)) &&
					stringp(nth(1, m))) {
					return alCons(stringDowncase(nth(1, m)), acc)
				} else {
					return acc
				}
			}(),
		)
	} else {
		return acc
	}
}

// Dyn specs written in the trait records' method signatures (Pass A lowers trait forms into records before
// the dyn rewrite, so their dyn types need the nominal structs too).
func xaTrdynTrecSpecs(tns any, ctx any, acc any) any {
	if (tns == nil) {
		return acc
	} else {
		return xaTrdynTrecSpecs(
			alTail(tns),
			ctx,
			xaTrdynCollectTy(xaTrdynTrecTypes(xaTrmpTrec(alHead(tns), ctx)), acc, ctx),
		)
	}
}

// Every method parameter and result type of a trait record (slot 2 holds the method records
// `(_ name ((param . type) ...) ret ...)`).
func xaTrdynTrecTypes(trec any) any {
	return xaTrdynMrecTypes(func() any { if pairp(trec) { return xaNthSafe(2, trec) }; return nil }(), nil)
}

// Parameter and result types of a list of method records.
func xaTrdynMrecTypes(recs any, acc any) any {
	if (pairp(recs) == nil) {
		return acc
	} else {
		r := alHead(recs)
		return xaTrdynMrecTypes(
			alTail(recs),
			func() any { if (pairp(r) && pairp(alTail(r)) && pairp(alTail(alTail(r)))) { return alCons(xaNthSafe(3, r), xaTrdynPtypes(nth(2, r), acc)) }; return acc }(),
		)
	}
}

// Types of `(param . type)` pairs.
func xaTrdynPtypes(ps any, acc any) any {
	if (pairp(ps) == nil) {
		return acc
	} else {
		return xaTrdynPtypes(
			alTail(ps),
			func() any { if pairp(alHead(ps)) { return alCons(alTail(alHead(ps)), acc) }; return acc }(),
		)
	}
}

// A trait record with the dyn types of its method parameters and results rewritten to nominals.
func xaTrdynRwTrec(trec any, ctx any) any {
	return xaTrefPutNth(trec, 2, xaTrdynRwMrecs(nth(2, trec), ctx, nil), nil)
}

// Method records with their parameter types and result rewritten.
func xaTrdynRwMrecs(recs any, ctx any, acc any) any {
	if (pairp(recs) == nil) {
		return reverse(acc)
	} else {
		r := alHead(recs)
		return xaTrdynRwMrecs(
			alTail(recs),
			ctx,
			alCons(func() any {
				if (pairp(r) && pairp(alTail(r)) && pairp(alTail(alTail(r))) && pairp(alTail(alTail(alTail(r))))) {
					return xaTrefPutNth(
						xaTrefPutNth(r, 2, xaTrdynRwPs(nth(2, r), ctx, nil), nil),
						3,
						xaTrdynRwTy(nth(3, r), ctx),
						nil,
					)
				} else {
					return r
				}
			}(), acc),
		)
	}
}

// `(param . type)` pairs with each type rewritten.
func xaTrdynRwPs(ps any, ctx any, acc any) any {
	if (pairp(ps) == nil) {
		return reverse(acc)
	} else {
		return xaTrdynRwPs(
			alTail(ps),
			ctx,
			alCons(func() any { if pairp(alHead(ps)) { return alCons(alHead(alHead(ps)), xaTrdynRwTy(alTail(alHead(ps)), ctx)) }; return alHead(ps) }(), acc),
		)
	}
}

// Rewrites the dyn types inside every listed trait record that has one, so trait method signatures compare
// against the nominal types callers use.
func xaTrdynRwTrecs(tns any, ctx0 any, ctx any) any {
	if (tns == nil) {
		return ctx
	} else {
		tr := xaTrmpTrec(alHead(tns), ctx0)
		return xaTrdynRwTrecs(
			alTail(tns),
			ctx0,
			func() any { if ((tr == nil) || (xaTrdynCollectTy(xaTrdynTrecTypes(tr), nil, ctx0) == nil)) { return ctx }; return xaAvlPut(alCat("t:", alHead(tns)), xaTrdynRwTrec(tr, ctx0), ctx) }(),
		)
	}
}

// Collects dyn specs written in local impls' associated-type bindings (`(:type A (dyn T))`), which Pass A lowered
// into `ctx` before `xa-trdyn-pass-a` ran.
func xaTrdynAbSpecs(notes any, ctx any, acc any) any {
	if (notes == nil) {
		return acc
	} else {
		return xaTrdynAbSpecs(alTail(notes), ctx, xaTrdynAbBindSpecs(nth(6, alHead(notes)), ctx, acc))
	}
}

// Collects dyn specs from one `(name . type)` associated-type binding list.
func xaTrdynAbBindSpecs(bs any, ctx any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaTrdynAbBindSpecs(alTail(bs), ctx, xaTrdynCollectTy([]any{alTail(alHead(bs))}, acc, ctx))
	}
}

// Rewrites `(dyn ...)` inside a `(name . type)` associated-type binding list.
func xaTrdynRwAbBinds(bs any, ctx any, acc any) any {
	if (bs == nil) {
		return reverse(acc)
	} else {
		return xaTrdynRwAbBinds(
			alTail(bs),
			ctx,
			alCons(alCons(alHead(alHead(bs)), xaTrdynRwTy(alTail(alHead(bs)), ctx)), acc),
		)
	}
}

// Rewrites associated-type bindings inside `pp:<trait>` parameterized impl records.
func xaTrdynRwPpRecs(recs any, ctx any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		rec := alHead(recs)
		return xaTrdynRwPpRecs(
			alTail(recs),
			ctx,
			alCons(func() any { if (nth(3, rec) == nil) { return rec }; return xaTrefPutNth(rec, 3, xaTrdynRwAbBinds(nth(3, rec), ctx, nil), nil) }(), acc),
		)
	}
}

// Rewrites associated-type bindings inside `ab:`, `pp:`, `p:`, and ` ?mpimpls` entries of `ctx`.
func xaTrdynRwAbAll(notes any, ctx0 any, ctx any) any {
	if (notes == nil) {
		return ctx
	} else {
		return xaTrdynRwAbLoop(notes, ctx0, ctx, nil, nil)
	}
}

// Worker of `xa-trdyn-rw-ab-all` updating concrete `ab:`, parameterized `pp:`/`p:`, and ` ?mpimpls` notes.
func xaTrdynRwAbLoop(notes any, ctx0 any, ctx any, ppseen any, nacc any) any {
	if (notes == nil) {
		return xaAvlPut(" ?mpimpls", reverse(nacc), ctx)
	} else {
		info := alHead(notes)
		bs := nth(6, info)
		if ((bs == nil) || (xaTrdynAbBindSpecs(bs, ctx0, nil) == nil)) {
			return xaTrdynRwAbLoop(alTail(notes), ctx0, ctx, ppseen, alCons(info, nacc))
		} else {
			tlow := nth(0, info)
			nbs := xaTrdynRwAbBinds(bs, ctx0, nil)
			ninfo := xaTrefPutNth(info, 6, nbs, nil)
			ivars := nth(5, info)
			if (ivars == nil) {
				ident := xaTrmpTupleIdent(nth(3, info))
				return xaTrdynRwAbLoop(
					alTail(notes),
					ctx0,
					xaAvlPut(alCat("ab:", xaTrK2(tlow, ident)), nbs, ctx),
					ppseen,
					alCons(ninfo, nacc),
				)
			} else {
				p0 := alHead(nth(2, info))
				ctx1 := func() any {
					if ((alTail(nth(2, info)) == nil) && alEq(alHead(p0), alSym("k")) && alTruthy(nth(7, info))) {
						pk := alCat("p:", xaTrK2(tlow, nth(1, p0)))
						ph := xaAvlGet(pk, ctx)
						if (ph == nil) {
							return ctx
						} else {
							return xaAvlPut(pk, xaTrefPutNth(alTail(ph), 4, nbs, nil), ctx)
						}
					} else {
						return ctx
					}
				}()
				ctx2 := func() any {
					if alTruthy(xaSbHasP(tlow, ppseen)) {
						return ctx1
					} else {
						pph := xaAvlGet(alCat("pp:", tlow), ctx1)
						if (pph == nil) {
							return ctx1
						} else {
							return xaAvlPut(alCat("pp:", tlow), xaTrdynRwPpRecs(alTail(pph), ctx0, nil), ctx1)
						}
					}
				}()
				return xaTrdynRwAbLoop(alTail(notes), ctx0, ctx2, xaAvlPut(tlow, true, ppseen), alCons(ninfo, nacc))
			}
		}
	}
}

// Parsed spec `(tlow bindings)` of a dyn nominal name, recorded by Pass A under `dyn:<name>`.
func xaTrdynNomInfo(nm any, ctx any) any {
	h := xaAvlGet(alCat("dyn:", nm), ctx)
	if (h == nil) {
		return []any{xaTrdynNameTrait(nm), nil}
	} else {
		return alTail(h)
	}
}

// Records the parsed spec of every nominal a spec list names, for Pass B.
func xaTrdynNoteNoms(specs any, ctx any) any {
	if (specs == nil) {
		return ctx
	} else {
		p := xaTrdynSpecParseX(alHead(specs), ctx)
		return xaTrdynNoteNoms(
			alTail(specs),
			xaAvlPut(alCat("dyn:", xaTrdynNomName(nth(0, p), nth(2, p))), []any{nth(0, p), nth(2, p)}, ctx),
		)
	}
}

// Effect sets a dyn nominal type carries (its effect arguments in normal form).
func xaTrdynTySets(ty any) any {
	if pairp(ty) {
		return xaTrefNormSets(alTail(ty), nil, nil)
	} else {
		return nil
	}
}

// Display of a dyn nominal type as its source spec, `(source !fs)`.
func xaTrdynShow(ty any, ctx any) any {
	nm := xaTrdynTyName(ty)
	return alCat("(", alCat(xaTrTraitDisp(xaTrdynNameTrait(nm), ctx), alCat(xaTrdynShowSets(xaTrdynTySets(ty), ""), alCat(xaTrdynShowBinds(nth(1, xaTrdynNomInfo(nm, ctx)), ""), ")"))))
}

// Space-led display of `(= (A) T)` bindings.
func xaTrdynShowBinds(bs any, acc any) any {
	if (bs == nil) {
		return acc
	} else {
		return xaTrdynShowBinds(
			alTail(bs),
			alCat(acc, alCat(" (= (", alCat(alHead(alHead(bs)), alCat(") ", alCat(xaTrTyShow(alTail(alHead(bs))), ")"))))),
		)
	}
}

// Space-led display of a list of sets.
func xaTrdynShowSets(sets any, acc any) any {
	if (sets == nil) {
		return acc
	} else {
		return xaTrdynShowSets(alTail(sets), alCat(acc, alCat(" ", xaTrefShow(alHead(sets)))))
	}
}

// Tests whether an inferred receiver type is unusable for packing: unknown, `any`, open or itself dyn.
func xaTrdynBadRecvP(c any, tps any) any {
	return alOr(
		(c == nil),
		func() any {
			return alOr(
				alEqual(xaTrTyKey(c), "any"),
				func() any {
					return alOr((!(xaTrdynTyName(c) == nil)), func() any { return xaTrTyOpenP(c, tps) })
				},
			)
		},
	)
}

// Variance check of a pack's effect arguments against the receiver's instance effects (Section 4.4).
func xaTrdynChkPackEffs(teps any, vars any, eff any, req any, tdisp any, cshow any, spec any) any {
	if ((teps == nil) || (eff == nil) || ((pairp(eff) == nil) && (pairp(req) == nil))) {
		return true
	} else {
		var_ := func() any { if pairp(vars) { return alHead(vars) }; return "inv" }()
		e := func() any { if pairp(eff) { return alHead(eff) }; return nil }()
		r := func() any { if pairp(req) { return alHead(req) }; return nil }()
		if alTruthy(xaTrefVarOkP(var_, e, r)) {
			return xaTrdynChkPackEffs(
				alTail(teps),
				func() any { if pairp(vars) { return alTail(vars) }; return nil }(),
				func() any { if pairp(eff) { return alTail(eff) }; return nil }(),
				func() any { if pairp(req) { return alTail(req) }; return nil }(),
				tdisp,
				cshow,
				spec,
			)
		} else {
			panic(xaTrefCatAll(
	[]any{
		"Type error: pack-dyn: impl ",
		tdisp,
		" for ",
		cshow,
		" has effects ",
		xaTrefShow(e),
		" incompatible with (dyn ",
		spec,
		") (",
		xaTrefVarWord(var_),
		" effect parameter ",
		alHead(teps),
		")",
	},
	"",
))
		}
	}
}

// Associated-type equality of a pack (Section 4.4): every binding of the spec equals the impl's own.
func xaTrdynChkPackBinds(binds any, tlow any, c any, tdisp any, cshow any, spec any, ctx any) any {
	if (binds == nil) {
		return true
	} else {
		ident := xaTrTyIdent(c)
		ab := func() any { if (ident == nil) { return nil }; return xaAvlGet(alCat("ab:", xaTrK2(tlow, ident)), ctx) }()
		hit0 := func() any { if (ab == nil) { return nil }; return xaTrdynBindOf(alHead(alHead(binds)), alTail(ab)) }()
		hit := func() any { if alTruthy(hit0) { return hit0 }; return xaTrdynProjBind(alHead(alHead(binds)), c, ctx) }()
		want := alTail(alHead(binds))
		if (alTruthy(hit) && alEqual(xaTrTyKey(alTail(hit)), xaTrTyKey(want))) {
			return xaTrdynChkPackBinds(alTail(binds), tlow, c, tdisp, cshow, spec, ctx)
		} else {
			panic(xaTrefCatAll(
	[]any{
		"Type error: pack-dyn: impl ",
		tdisp,
		" for ",
		cshow,
		" binds ",
		alHead(alHead(binds)),
		" to ",
		func() any { if alTruthy(hit) { return xaTrTyShow(alTail(hit)) }; return "nothing" }(),
		", but (dyn ",
		spec,
		") requires ",
		xaTrTyShow(want),
	},
	"",
))
		}
	}
}

// Binding of an associated type at receiver `c` that no concrete `ab:` record holds directly (a parameterized
// impl's binding, or one an object-safe supertrait's impl makes): the projection `(A c)` normalized through
// every impl, as `(name . type)`, or nil when no impl selects it.
func xaTrdynProjBind(aname any, c any, ctx any) any {
	proj := []any{alSym(aname), c}
	nt := func() any { if alTruthy(xaTratProjP(proj, ctx)) { return xaTratNormalize(proj, ctx, nil) }; return proj }()
	if alEqual(nt, proj) {
		return nil
	} else {
		return alCons(aname, nt)
	}
}

// Name of the thunk serving slot method `m` of trait `tlow` in a pack of receiver component `comp` into nominal `nm`.
// The thunk's first parameter has the nominal's type, so the name keys on it: the plain nominal of `tlow` keeps
// `__xat_dyn_<t>_<c>_<m>`, and any other one (a subtrait's, or one binding associated types) is prefixed as
// `__xat_dyn__<nominal>_<t>_<c>_<m>`. z-encoded components hold no `_` and are never empty, so the forms never meet.
func xaTrdynThunkName(nm any, tlow any, comp any, m any) any {
	tail := alCat(xaTrZenc(tlow), alCat("_", alCat(xaTrZenc(comp), alCat("_", xaTrZenc(xaTrBaseName(m))))))
	if alEqual(nm, xaTrdynNomName(tlow, nil)) {
		return alCat("__xat_dyn_", tail)
	} else {
		return alCat("__xat_dyn__", alCat(xaTrZenc(alSub(nm, 5, alLen(nm))), alCat("_", tail)))
	}
}

// Typed thunk parameters `((p1 A1) ...)`.
func xaTrdynThunkPs(tys any, i any, acc any) any {
	if (tys == nil) {
		return reverse(acc)
	} else {
		return xaTrdynThunkPs(
			alTail(tys),
			(i + 1),
			alCons([]any{alSym(alCat("__xa_dyn_p", alStr(i))), alHead(tys)}, acc),
		)
	}
}

// Builds (once per unit and nominal) and rewrites the thunk of one slot: a private `def-` taking the dyn value and
// the method's other parameters, declaring only the method's own effects under the receiver's impl, and calling the
// receiver's impl through a `__xa_dynself` read of slot 1. A receiver the naming contract cannot spell (`xa-tr-ty-comp`
// nil) is refused with `xa-tr-rw-bmethod`'s diagnostic instead of reaching the name encoder. `dth:<name>` records the
// canonical key (`xa-tr-ty-key`) of the receiver the thunk was built for: two receivers whose components meet (a `_`
// join, or a printed-form argument against a type name) would otherwise share one thunk, which calls the first
// receiver's impl on the second one's value, so a different key fails closed as in `xa-tr-enqueue`. Returns
// `(name . state)`.
func xaTrdynThunk(ent any, c any, dt any, nm any, binds any, ctx any, st any) any {
	comp := xaTrmpTupleComp([]any{c}, nil)
	_c := func() any { if (comp == nil) { return func() any { panic(alCat("Type error: type ", alCat(xaTrTyShow(xaTrdynUnmark(c)), alCat(" cannot instantiate trait ", xaTrTraitDisp(alHead(ent), ctx))))) }() }; return true }()
	name := xaTrdynThunkName(nm, alHead(ent), comp, nth(0, alTail(ent)))
	key := alCat("dth:", name)
	okey := xaTrTyKey(c)
	prev := xaAvlGet(key, nth(0, st))
	if ((!(prev == nil)) && alEqual(alTail(prev), okey)) {
		return alCons(name, st)
	} else if (!(prev == nil)) {
		panic(alCat("Impl error: pack-dyn receivers ", alCat(alTail(prev), alCat(" and ", alCat(okey, alCat(" both generate ", alCat(name, "; rename one so the generated names stay distinct")))))))
	} else {
		trec := xaTrmpTrec(alHead(ent), ctx)
		sigma := xaTrefMkSigma(xaTrefTrecEps(trec), xaTrefInstEffs(alHead(ent), []any{c}, ctx, 0), nil)
		fty := xaTrdynMethodFty(ent, dt, binds, ctx, sigma)
		ps := xaTrdynThunkPs(alTail(nth(1, fty)), 1, nil)
		recv := []any{
			alSym("__xa_uniq"),
			nil,
			[]any{alSym("__xa_b_vec-ref"), alSym("__xa_dyn_d"), 1},
			nil,
			[]any{alSym("quote"), []any{alSym("__xa_dynself"), xaTrdynUnmark(c), dt, c}},
		}
		body := alCons(alSym(nth(1, alTail(ent))), alCons(recv, xaTrBinderSyms(ps, nil)))
		eff := nth(3, fty)
		tail := func() any { if alTruthy(xaTrefPureSymP(eff)) { return []any{body} }; return []any{eff, body} }()
		f := alCons(alSym("defun-local"), alCons(alSym(name), alCons(alCons([]any{alSym("__xa_dyn_d"), dt}, ps), alCons(alSym("->"), alCons(nth(2, fty), tail)))))
		r := xaTrRwDef(f, xaParseFnHdr(alSym(name), "Function error"), ctx, st)
		s0 := nth(0, nth(1, r))
		old := xaAvlGet(" ?dynths", s0)
		return alCons(name, []any{
			xaAvlPut(
				" ?dynths",
				alCons(nth(0, r), func() any { if (old == nil) { return nil }; return alTail(old) }()),
				xaAvlPut(key, okey, s0),
			),
			nth(1, nth(1, r)),
			nth(2, nth(1, r)),
		})
	}
}

// Thunks of every slot-order method, returning `(names . state)`.
func xaTrdynThunks(order any, c any, dt any, nm any, binds any, ctx any, st any, acc any) any {
	if (order == nil) {
		return alCons(reverse(acc), st)
	} else {
		r := xaTrdynThunk(alHead(order), c, dt, nm, binds, ctx, st)
		return xaTrdynThunks(alTail(order), c, dt, nm, binds, ctx, alTail(r), alCons(alSym(alHead(r)), acc))
	}
}

// Every thunk definition built during Pass B, in creation order.
func xaTrdynThunkForms(seen any) any {
	h := xaAvlGet(" ?dynths", seen)
	if (h == nil) {
		return nil
	} else {
		return reverse(alTail(h))
	}
}

// Rewrites `(pack-dyn <nominal> e)`: types the operand with Pass B's inferencer, checks the receiver's impl, its
// effects by variance and its associated-type bindings, builds the slot thunks and lowers to
// `(__xa_uniq nil (__xa_b_vec '|__struct_ dyn:t| e th ...) nil '(__xa_dynpack <nominal> C))`. Inside a
// template's check copy the operand is only typed (`__xa_dynabs`); each specialization packs concretely.
func xaTrdynRwPack(args any, env any, tps any, ctx any, st any) any {
	nt := xaTrdynNominal(alHead(args), ctx)
	nm := xaTrdynTyName(nt)
	info := xaTrdynNomInfo(nm, ctx)
	tlow := nth(0, info)
	tdisp := xaTrTraitDisp(tlow, ctx)
	re := xaTrRwExpr(nth(1, args), env, xaTrmpWantClear(tps), ctx, st)
	c := nth(1, re)
	if (alTruthy(xaTrAbsP(tps)) && alTruthy(c) && alTruthy(xaTrTyOpenP(c, tps))) {
		_e := xaTrmpChkEntailed(tlow, tdisp, []any{c}, tps, ctx)
		return []any{
			[]any{
				alSym("__xa_uniq"),
				nil,
				nth(0, re),
				nil,
				[]any{alSym("quote"), []any{alSym("__xa_dynabs"), nt}},
			},
			nt,
			nth(2, re),
		}
	} else if alTruthy(xaTrdynErasableP(c, nth(1, info), tlow, tps, ctx)) {
		return xaTrdynRwPackC(nt, nm, info, tlow, tdisp, nth(0, re), xaTrdynMark(c), ctx, nth(2, re))
	} else if alTruthy(xaTrdynBadRecvP(c, tps)) {
		panic(alCat("Type error: pack-dyn needs a statically known receiver type for trait ", alCat(tdisp, "; annotate the operand")))
	} else {
		return xaTrdynRwPackC(nt, nm, info, tlow, tdisp, nth(0, re), c, ctx, nth(2, re))
	}
}

// Tests whether a pack receiver that mentions type variables of an unconstrained generic may pack through the one
// generic instance of a blanket impl (`xa-trdyn-mark`): outside a template's check copy, a structured receiver whose
// trait and every supertrait resolve through a blanket impl of its constructor with no element constraint (so no
// impl body or effect depends on its arguments), and no associated-type binding on the dyn spec (so no slot type
// mentions them).
func xaTrdynErasableP(c any, binds any, tlow any, tps any, ctx any) any {
	return alAnd(
		c,
		func() any {
			return alAnd(
				(binds == nil),
				func() any {
					return alAnd(
						(xaTrAbsP(tps) == nil),
						func() any {
							return alAnd(
								pairp(c),
								func() any {
									return alAnd(
										xaProperListP(c),
										func() any {
											return alAnd(
												xaTrTyOpenP(c, tps),
												func() any {
													return alAnd(
														(!(xaTrTyHead(c) == nil)),
														func() any {
															return xaTrdynFreeImplsP(alCons(tlow, xaTrAllSupers(tlow, ctx)), xaTrTyHead(c), ctx)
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

// True when each trait has a blanket impl for constructor `head` whose element constraints are all empty.
func xaTrdynFreeImplsP(tls any, head any, ctx any) any {
	if (tls == nil) {
		return true
	} else {
		pr := xaAvlGet(alCat("p:", xaTrK2(alHead(tls), head)), ctx)
		return alAnd(
			pr,
			func() any {
				return alAnd(
					xaTrdynCpsFreeP(nth(0, alTail(pr))),
					func() any {
						return xaTrdynFreeImplsP(alTail(tls), head, ctx)
					},
				)
			},
		)
	}
}

// True when no `(tvar trait ...)` element constraint of a blanket impl names a trait or effect.
func xaTrdynCpsFreeP(cps any) any {
	if (cps == nil) {
		return true
	} else if (pairp(alHead(cps)) && (alTail(alHead(cps)) == nil)) {
		return xaTrdynCpsFreeP(alTail(cps))
	} else {
		return nil
	}
}

// The receiver of a free blanket impl's generic instance: every argument of the constructor application `c`
// replaced by the marker `__xat_any`, so the instance (`xa-tr-make-spec`) keeps the impl's type variables as its
// own header parameters instead of fixing them, and its name differs from every concrete instance.
func xaTrdynMark(c any) any {
	return alCons(alHead(c), xaTrdynMarks(alTail(c), nil))
}

// One `__xat_any` marker per element of a list.
func xaTrdynMarks(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return acc
	} else {
		return xaTrdynMarks(alTail(xs), alCons(alSym("__xat_any"), acc))
	}
}

// Tests whether a type is the `__xat_any` marker.
func xaTrdynMarkP(x any) any {
	return (symbolp(x) && (!(x == nil)) && alEqual(stringDowncase(alStr(x)), "__xat_any"))
}

// The checker's view of a marked receiver: each `__xat_any` argument read as gradual `any` (identity otherwise).
func xaTrdynUnmark(c any) any {
	if (pairp(c) && alTruthy(xaProperListP(c)) && alTruthy(xaTrdynSomeMarkP(alTail(c)))) {
		return alCons(alHead(c), xaTrdynUnmarks(alTail(c), nil))
	} else {
		return c
	}
}

// Tests whether a list holds a `__xat_any` marker.
func xaTrdynSomeMarkP(xs any) any {
	if (pairp(xs) == nil) {
		return nil
	} else if alTruthy(xaTrdynMarkP(alHead(xs))) {
		return true
	} else {
		return xaTrdynSomeMarkP(alTail(xs))
	}
}

// Each marker of a list replaced by `any`.
func xaTrdynUnmarks(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else {
		return xaTrdynUnmarks(
			alTail(xs),
			alCons(func() any { if alTruthy(xaTrdynMarkP(alHead(xs))) { return alSym("any") }; return alHead(xs) }(), acc),
		)
	}
}

// The receiver a blanket-impl method call dispatches on: outside a check copy, a structured receiver open in
// `tps` whose constructor's impl of `tlow` constrains no element goes to the impl's generic instance (marked);
// any other receiver is returned unchanged.
func xaTrdynDispTy(dty any, tlow any, tps any, ctx any) any {
	pr := func() any {
		if (pairp(dty) &&
			alTruthy(xaProperListP(dty)) &&
			(xaTrAbsP(tps) == nil) &&
			alTruthy(xaTrTyOpenP(dty, tps)) &&
			(!(xaTrTyHead(dty) == nil))) {
			return xaAvlGet(alCat("p:", xaTrK2(tlow, xaTrTyHead(dty))), ctx)
		} else {
			return nil
		}
	}()
	if (alTruthy(pr) &&
		alTruthy(xaTrdynCpsFreeP(nth(0, alTail(pr)))) &&
		alEqual(xaListLen(nth(1, alTail(pr))), xaListLen(alTail(dty)))) {
		return xaTrdynMark(dty)
	} else {
		return dty
	}
}

// Type variables of a blanket-impl template that an instance binds to the marker (its generic header parameters).
func xaTrdynMarkedVars(tvs any, benv any, acc any) any {
	if (tvs == nil) {
		return reverse(acc)
	} else if alTruthy(func() any {
		h := xaAvlGet(alHead(tvs), benv)
		return alAnd(h, func() any { return xaTrdynMarkP(alTail(h)) })
	}()) {
		return xaTrdynMarkedVars(alTail(tvs), benv, alCons(alHead(tvs), acc))
	} else {
		return xaTrdynMarkedVars(alTail(tvs), benv, acc)
	}
}

// An instance substitution with each marker-bound type variable mapped to itself, so it stays generic.
func xaTrdynUnmarkEnv(tvs any, benv any) any {
	if (tvs == nil) {
		return benv
	} else if alTruthy(func() any {
		h := xaAvlGet(alHead(tvs), benv)
		return alAnd(h, func() any { return xaTrdynMarkP(alTail(h)) })
	}()) {
		return xaTrdynUnmarkEnv(alTail(tvs), xaAvlPut(alHead(tvs), alSym(alHead(tvs)), benv))
	} else {
		return xaTrdynUnmarkEnv(alTail(tvs), benv)
	}
}

// The concrete-receiver half of `xa-trdyn-rw-pack`.
func xaTrdynRwPackC(nt any, nm any, info any, tlow any, tdisp any, e any, c any, ctx any, st any) any {
	cshow := xaTrTyShow(xaTrdynUnmark(c))
	spec := alSub(xaTrdynShow(nt, ctx), 1, (alLen(xaTrdynShow(nt, ctx)) - 1))
	_im := func() any { if alTruthy(xaTrmpHasImplP(tlow, []any{c}, ctx, 0)) { return true }; return xaTrmpNoImpl(tdisp, []any{c}, ctx) }()
	trec := xaTrmpTrec(tlow, ctx)
	eff := xaTrefInstEffs(tlow, []any{c}, ctx, 0)
	_ef := xaTrdynChkPackEffs(
		xaTrefTrecEps(trec),
		xaTrefTrecVars(trec),
		eff,
		xaTrdynTySets(nt),
		tdisp,
		cshow,
		spec,
	)
	_bd := xaTrdynChkPackBinds(nth(1, info), tlow, c, tdisp, cshow, spec, ctx)
	dt := xaTrdynNomType(nm, xaTrdynRenderAll(eff, nil))
	tr := xaTrdynThunks(xaTrdynSlotOrder(tlow, ctx), c, dt, nm, nth(1, info), ctx, st, nil)
	vecf := alCons(alSym("__xa_b_vec"), alCons([]any{alSym("quote"), alSym(alCat("__struct_", nm))}, alCons(e, alHead(tr))))
	return []any{
		[]any{
			alSym("__xa_uniq"),
			nil,
			vecf,
			nil,
			[]any{
				alSym("quote"),
				[]any{
					alSym("__xa_dynpack"),
					nt,
					xaTrdynUnmark(c),
					func() any { if alTruthy(xaStrInListP("contra", xaTrefTrecVars(trec))) { return nil }; return dt }(),
				},
			},
		},
		nt,
		alTail(tr),
	}
}

// Index of a method in a slot order, or -1.
func xaTrdynSlotOf(m any, order any, i any) any {
	if (order == nil) {
		return -1
	} else if alEqual(nth(0, alTail(alHead(order))), m) {
		return i
	} else {
		return xaTrdynSlotOf(m, alTail(order), (i + 1))
	}
}

// Tests whether a trait method call's receiver (its first argument type) is a dyn value.
func xaTrdynRecvP(tys any) any {
	return alAnd(
		pairp(tys),
		func() any {
			return alOr(
				(!(xaTrdynTyName(alHead(tys)) == nil)),
				func() any {
					return xaTrdynHeadP(alHead(tys), "dyn")
				},
			)
		},
	)
}

// The nominal type of a dyn spec or type, accepting both Pass A's nominal and a raw `(dyn spec)` / bare spec a
// sibling's transported template still spells in source form.
func xaTrdynNominal(x any, ctx any) any {
	if (!(xaTrdynTyName(x) == nil)) {
		return xaTrdynUnref(x)
	} else if (alTruthy(xaTrdynHeadP(x, "dyn")) && pairp(alTail(x))) {
		return xaTrdynSpecType(nth(1, x), ctx)
	} else {
		return xaTrdynSpecType(x, ctx)
	}
}

// Rewrites a trait method call on a dyn receiver (Section 4.5):
//   (let ((__xa_dyn_r d)) (funcall (__xa_uniq nil (__xa_b_vec-ref __xa_dyn_r <2+i>) nil '(__xa_dynm <nominal> <fn-type>)) __xa_dyn_r x ...))
// the `fn` type being the slot's method at the receiver's effect arguments. Returns `(form type state)`.
func xaTrdynRwCall(hn any, args any, tys any, ctx any, st any) any {
	nt := xaTrdynNominal(alHead(tys), ctx)
	nm := xaTrdynTyName(nt)
	info := xaTrdynNomInfo(nm, ctx)
	tlow := nth(0, info)
	order := xaTrdynSlotOrder(tlow, ctx)
	i := xaTrdynSlotOf(hn, order, 0)
	_i := func() any { if (i < 0) { return func() any { panic(alCat("Type error: trait method ", alCat(hn, alCat(" is not a method of (dyn ", alCat(xaTrTraitDisp(tlow, ctx), ")"))))) }() }; return true }()
	ent := nth(i, order)
	_ar := func() any { if alEqual(xaListLen(args), xaListLen(nth(2, alTail(ent)))) { return true }; return func() any { panic(alCat("Type error: trait method ", alCat(hn, alCat(" expects ", alCat(alStr(xaListLen(nth(2, alTail(ent)))), " arguments"))))) }() }()
	sigma := func() any { if alEqual(alHead(ent), tlow) { return xaTrefMkSigma(xaTrefTrecEps(xaTrmpTrec(tlow, ctx)), xaTrdynTySets(nt), nil) }; return nil }()
	fty := xaTrdynMethodFty(ent, nt, nth(1, info), ctx, sigma)
	callee := []any{
		alSym("__xa_uniq"),
		nil,
		[]any{alSym("__xa_b_vec-ref"), alSym("__xa_dyn_r"), (i + 2)},
		nil,
		[]any{alSym("quote"), []any{alSym("__xa_dynm"), nt, fty}},
	}
	return []any{
		[]any{
			alSym("let"),
			[]any{[]any{alSym("__xa_dyn_r"), alHead(args)}},
			alCons(alSym("funcall"), alCons(callee, alCons(alSym("__xa_dyn_r"), alTail(args)))),
		},
		nth(2, fty),
		st,
	}
}

// Types a nullary variant of a generic ADT at its expected type (Wave-T20): the checker gives `(LNil)` the type
// `(LSeq any)`, which no dyn element or claiming type parameter accepts, so a call `(C)` whose expected type is
// `(Owner T ...)` mentioning a dyn nominal or an open type variable is wrapped in
// `(__xa_uniq nil (C) nil '(__xa_dynnull (Owner T ...)))`. Sound because a nullary variant holds no value, so it
// inhabits every instance. Otherwise returns the plain call's `(form type state)` built from the rewritten
// arguments `r0`.
func xaTrdynNullWrap(hn any, r0 any, e any, env any, tps any, ctx any) any {
	r := []any{
		alCons(alHead(e), nth(0, r0)),
		xaTrCallTy(hn, nth(1, r0), nth(0, r0), tps, ctx),
		nth(2, r0),
	}
	vf := func() any { if (pairp(alTail(e)) || alTruthy(xaTrEnvHasP(hn, env))) { return nil }; return xaAvlGet(alCat("vf:", hn), ctx) }()
	w := func() any { if (vf == nil) { return nil }; return xaTrmpUnopt(xaTrmpWantGet(tps)) }()
	if (alTruthy(vf) &&
		(alTail(alTail(alTail(vf))) == nil) &&
		pairp(alHead(alTail(alTail(vf)))) &&
		pairp(w) &&
		symbolp(alHead(w)) &&
		alEqual(stringDowncase(alStr(alHead(w))), alHead(alTail(vf))) &&
		alEqual(xaListLen(alTail(w)), xaListLen(alHead(alTail(alTail(vf))))) &&
		(xaTrdynMentionsP([]any{w}, "__xat_w") == nil) &&
		(xaTratHasProjP(w, ctx) == nil) &&
		(alTruthy(xaTrTyOpenP(w, tps)) || alTruthy(xaTrdynHasNomP([]any{w})))) {
		return []any{
			[]any{
				alSym("__xa_uniq"),
				nil,
				nth(0, r),
				nil,
				[]any{alSym("quote"), []any{alSym("__xa_dynnull"), w}},
			},
			w,
			nth(2, r),
		}
	} else {
		return r
	}
}

// The dyn marker spec `(__xa_dynpack ...)` / `(__xa_dynm ...)` / `(__xa_dynself ...)` / `(__xa_dynabs ...)` /
// `(__xa_dynnull ...)` of a 4-slot `__xa_uniq` argument list `(nil X nil 'spec)`, or nil.
func xaTrdynMspec(args any) any {
	if (pairp(args) &&
		(alHead(args) == nil) &&
		pairp(alTail(args)) &&
		pairp(alTail(alTail(args))) &&
		(nth(2, args) == nil) &&
		pairp(alTail(alTail(alTail(args)))) &&
		(alTail(alTail(alTail(alTail(args)))) == nil)) {
		q := nth(3, args)
		if (alTruthy(xaTrdynHeadP(q, "quote")) &&
			pairp(alTail(q)) &&
			pairp(nth(1, q)) &&
			symbolp(alHead(nth(1, q))) &&
			(!(alHead(nth(1, q)) == nil)) &&
			alTruthy(xaStrIn(
				stringDowncase(alStr(alHead(nth(1, q)))),
				"__xa_dynpack",
				"__xa_dynm",
				"__xa_dynself",
				"__xa_dynabs",
				"__xa_dynnull",
			))) {
			return nth(1, q)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Lowercase kind of a marker spec (`"__xa_dynm"`, ...).
func xaTrdynMkind(spec any) any {
	return stringDowncase(alStr(alHead(spec)))
}

// Pass B's local type of a dyn marker form (the form itself is already lowered): the packed nominal, the slot's
// `fn` type, the receiver type of a `__xa_dynself` read (its marked dispatch type when it records one), the abstract
// nominal, or a nullary variant's expected type.
func xaTrdynRwMarker(hd any, args any, st any) any {
	spec := xaTrdynMspec(args)
	k := xaTrdynMkind(spec)
	return []any{
		alCons(hd, args),
		func() any {
			if alEqual(k, "__xa_dynabs") {
				return nth(1, spec)
			} else if alEqual(k, "__xa_dynm") {
				return nth(2, spec)
			} else if (alEqual(k, "__xa_dynself") && pairp(alTail(alTail(alTail(spec))))) {
				return nth(3, spec)
			} else {
				return nth(1, spec)
			}
		}(),
		st,
	}
}

// Checker raw-type evaluation of a quoted type.
func xaTrdynRaw(rawt any, state any) any {
	return xaGtypRawEval(rawt, alVecRef(state, 7), alVecRef(state, 3), nil)
}

// Types a dyn marker in the generic checker (Section 4.5): the receiver of a pack is checked against `C` like
// an argument (Pass B's inference is re-checked, never trusted) and the pack has its nominal type; a slot read
// checks the dyn value against the marker's nominal and has the slot's `fn` type; a `__xa_dynself` read checks
// the thunk's dyn parameter and has the receiver type; the wrapped vector operation itself is never evaluated.
func xaTrdynEvalMarker(args any, env any, kstk any, state any, dyn any) any {
	spec := xaTrdynMspec(args)
	k := xaTrdynMkind(spec)
	rhs := nth(1, args)
	if alEqual(k, "__xa_dynpack") {
		return xaTrdynEvalPack(spec, rhs, env, kstk, state, dyn)
	} else if alEqual(k, "__xa_dynnull") {
		return xaTrdynEvalNull(spec, rhs, env, kstk, state, dyn)
	} else if alEqual(k, "__xa_dynm") {
		return xaGtypCont(
			xaTrdynRaw(nth(2, spec), state),
			env,
			kstk,
			state,
			xaTrdynChkRecv(nth(1, rhs), xaTrdynRaw(nth(1, spec), state), env, state, dyn),
		)
	} else if alEqual(k, "__xa_dynself") {
		return xaGtypCont(
			xaTrdynRaw(nth(1, spec), state),
			env,
			kstk,
			state,
			xaTrdynChkRecv(nth(1, rhs), xaTrdynRaw(nth(2, spec), state), env, state, dyn),
		)
	} else {
		return xaGtypCont(
			xaTrdynRaw(nth(1, spec), state),
			env,
			kstk,
			state,
			alTail(xaGtypEval(rhs, env, nil, state, dyn)),
		)
	}
}

// A pack in the checker: the receiver is checked against `C` in check mode (a possibly-`nil` or `any` operand is
// refused exactly as at a typed return), and the impl's own dyn type (its instance effects) must flow into the
// packed nominal through the metadata struct's effect variance (re-checking Pass B's variance check whenever the
// checker can express it: it has no contravariance, so a trait with a contravariant parameter records no impl
// type); the result is the packed nominal.
func xaTrdynEvalPack(spec any, rhs any, env any, kstk any, state any, dyn any) any {
	nt := xaTrdynRaw(nth(1, spec), state)
	d1 := xaGtypChkLoop([]any{[]any{nth(2, rhs), env, xaTrdynRaw(nth(2, spec), state)}}, state, dyn)
	dt := func() any { if (xaNthSafe(3, spec) == nil) { return nt }; return xaTrdynRaw(nth(3, spec), state) }()
	ur := xaGtypUnifyOne(dt, nt, d1)
	if alTruthy(alHead(ur)) {
		return xaGtypCont(nt, env, kstk, state, alTail(ur))
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": pack-dyn: the receiver's dyn type ", alCat(xaGtypFmtEval(dt, alHead(d1), nil), alCat(" does not flow into ", xaGtypFmtEval(nt, alHead(d1), nil)))))))
	}
}

// A `__xa_dynnull` marker in the checker: the call is typed as usual, then re-checked to be an unshadowed nullary
// variant of the ADT the recorded type applies (`xa-trdyn-null-ok-p`); only then does it take the recorded type,
// so a marker on anything else keeps the call's own type and the ordinary checks apply.
func xaTrdynEvalNull(spec any, rhs any, env any, kstk any, state any, dyn any) any {
	r := xaGtypEval(rhs, env, nil, state, dyn)
	dt := xaTrdynRaw(nth(1, spec), state)
	ct := xaGtypDeref(alHead(r), alHead(alTail(r)))
	return xaGtypCont(
		func() any { if alTruthy(xaTrdynNullOkP(rhs, ct, dt, env, state)) { return dt }; return alHead(r) }(),
		env,
		kstk,
		state,
		alTail(r),
	)
}

// Tests whether `rhs` is a call `(C)`, `C` not lexically bound, whose checker type `ct` and the recorded type `dt`
// are instances of one ADT and whose callee is that ADT's generated nullary constructor: no parameters and the
// single body form `(__xa_vec_lit k)` (a tag-only vector no source can spell), `k` a tag of the same ADT. A user
// definition replacing the constructor's name never matches. With no local body for `C` (none, or the body-less record
// of an extern), a sibling unit's constructor qualifies when its interface stub carried that generated body
// (`" ?xnull:<C>"`, `xa-xif-record-xnull`).
func xaTrdynNullOkP(rhs any, ct any, dt any, env any, state any) any {
	tname := func() any { if (pairp(dt) && alEqual(alHead(dt), "g") && pairp(alTail(dt)) && stringp(nth(1, dt))) { return nth(1, dt) }; return nil }()
	return alAnd(
		tname,
		func() any {
			return alAnd(
				pairp(rhs),
				func() any {
					return alAnd(
						symbolp(alHead(rhs)),
						func() any {
							return alAnd(
								(!(alHead(rhs) == nil)),
								func() any {
									return alAnd(
										(alTail(rhs) == nil),
										func() any {
											return alAnd(
												(xaAvlGet(alStr(alHead(rhs)), alHead(env)) == nil),
												func() any {
													return alAnd(
														(alEqual(ct, alCat("struct:", tname)) ||
															(pairp(ct) && alEqual(alHead(ct), "g") && alEqual(nth(1, ct), tname))),
														func() any {
															return func() any {
																frec := func() any { if (alVecRef(state, 1) == nil) { return nil }; return alGet(alVecRef(state, 1), alStr(alHead(rhs))) }()
																if ((frec == nil) || (pairp(frec) && alEqual(xaListLen(frec), 4) && (nth(3, frec) == nil))) {
																	return xaTrdynNullXctorP(alStr(alHead(rhs)), tname, alVecRef(state, 3))
																} else {
																	return xaTrdynNullCtorP(frec, tname, alVecRef(state, 3))
																}
															}()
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

// Tests whether a sibling interface proved `nm` a generated nullary constructor whose tag belongs to ADT `tname`.
func xaTrdynNullXctorP(nm any, tname any, st0 any) any {
	k := xaSbGetVal(alCat(" ?xnull:", stringDowncase(nm)), st0)
	return (numberp(k) && alEqual(xaSbGetVal(alCat("datatag:", alStr(k)), st0), alCat("struct:", tname)))
}

// Tests whether a function record `(idx n params body)` is a generated nullary constructor of ADT `tname`.
func xaTrdynNullCtorP(frec any, tname any, st0 any) any {
	b := func() any {
		if (pairp(frec) &&
			alEqual(xaListLen(frec), 4) &&
			(nth(2, frec) == nil) &&
			pairp(nth(3, frec)) &&
			(alTail(nth(3, frec)) == nil)) {
			return alHead(nth(3, frec))
		} else {
			return nil
		}
	}()
	return (pairp(b) &&
		symbolp(alHead(b)) &&
		alEqual(alStr(alHead(b)), "__xa_vec_lit") &&
		pairp(alTail(b)) &&
		(alTail(alTail(b)) == nil) &&
		numberp(nth(1, b)) &&
		(!(f64p(nth(1, b)))) &&
		alEqual(xaSbGetVal(alCat("datatag:", alStr(nth(1, b))), st0), alCat("struct:", tname)))
}

// Checks a marker's receiver expression against the type the marker records, like an argument against a
// parameter: its static type must unify with the expected one (an unknown type is absorbed). Returns the state.
func xaTrdynChkRecv(e any, exp any, env any, state any, dyn any) any {
	r := xaGtypEval(e, env, nil, state, dyn)
	ur := xaGtypUnifyOne(alHead(r), exp, alTail(r))
	if alTruthy(alHead(ur)) {
		return alTail(ur)
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": expected ", alCat(xaGtypFmtEval(exp, alHead(alTail(r)), nil), alCat(", got ", xaGtypFmtEval(alHead(r), alHead(alTail(r)), nil)))))))
	}
}

// Dyn nominal name of a checker type (`"struct: dyn:t"` or `("g" " dyn:t" ...)`), or nil.
func xaTrdynCtyName(t0 any) any {
	if (stringp(t0) &&
		(alLen(t0) > 12) &&
		alEqual(alSub(t0, 0, 7), "struct:") &&
		alTruthy(xaTrdynNameP(alSub(t0, 7, alLen(t0))))) {
		return alSub(t0, 7, alLen(t0))
	} else if (pairp(t0) &&
		alEqual(alHead(t0), "g") &&
		pairp(alTail(t0)) &&
		alTruthy(xaTrdynNameP(nth(1, t0)))) {
		return nth(1, t0)
	} else {
		return nil
	}
}

// Dyn nominal name inside a checker type, looking through closed unions `("or" (m ...))`, join unions
// `("ja" (m ...))`, two-sided joins `("u" a b)` and optionals `("?" t)` (bounded walk), or nil.
func xaTrdynCtyFind(stk any, n any) any {
	if ((stk == nil) || (n > 256)) {
		return nil
	} else if (!(xaTrdynCtyName(alHead(stk)) == nil)) {
		return xaTrdynCtyName(alHead(stk))
	} else if (pairp(alHead(stk)) &&
		alTruthy(xaStrIn(alHead(alHead(stk)), "or", "ja")) &&
		pairp(alTail(alHead(stk))) &&
		pairp(nth(1, alHead(stk)))) {
		return xaTrdynCtyFind(xaAppendFast(nth(1, alHead(stk)), alTail(stk)), (n + 1))
	} else if (pairp(alHead(stk)) && alTruthy(xaStrIn(alHead(alHead(stk)), "u", "?"))) {
		return xaTrdynCtyFind(xaAppendFast(alTail(alHead(stk)), alTail(stk)), (n + 1))
	} else {
		return xaTrdynCtyFind(alTail(stk), (n + 1))
	}
}

// Opacity (Section 4.4): fails when a vector read, write or comparison receives a dyn value.
func xaTrdynOpaqueChk(hn any, t0 any, state any) any {
	nm := xaTrdynCtyFind([]any{t0}, 0)
	if (nm == nil) {
		return true
	} else {
		panic(alCat("Type error in ", alCat(alVecRef(state, 0), alCat(": dyn values are opaque; call a trait method of ", xaTrdynNameTrait(nm)))))
	}
}

// Opacity over a builtin call (Section 4.4, Decision B11): structural readers, comparisons and hashing reject a
// dyn value in any argument, keyed collection operations in their target or key position, and a `map` literal
// in a key position; storing a dyn value (a list or vector element, a map value) and passing it stay legal.
func xaTrdynBiOpaque(hn any, argVals any, state any, dyn any) any {
	if alTruthy(xaStrIn(
		hn,
		"at",
		"vec-ref",
		"elt",
		"nth",
		"len",
		"vec-len",
		"length",
		"equal",
		"eq",
		"=",
		"hash",
		"vec->list",
		"vec-slice",
		"vec-sub",
		"vec-append",
		"vec-take",
		"vec-drop",
		"vec-tail",
		"vec-copy",
		"vec-concat",
		"pvec-ref",
		"pvec-get",
		"pvec-get-or",
		"pvec-len",
		"slice",
		"sub",
		"car",
		"cdr",
		"first",
		"rest",
		"reverse",
		"string-length",
		"aref",
	)) {
		return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0, 1000)
	} else if alTruthy(xaStrIn(
		hn,
		"put",
		"get",
		"get-or",
		"map-get",
		"map-get-or",
		"map-put",
		"has",
		"map-has",
		"del",
		"map-del",
		"vec-set",
		"vec-get-or",
	)) {
		return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0, 2)
	} else if alTruthy(xaStrIn(hn, "vec-push", "pvec-push", "pvec-set")) {
		return xaTrdynOpaqueArgs(hn, argVals, state, dyn, 0, 1)
	} else if alEqual(hn, "pmap-vec") {
		if (pairp(argVals) && pairp(alTail(argVals))) {
			return xaTrdynOpaqueChk(hn, xaGtypDerefRaw(nth(1, argVals), alHead(dyn)), state)
		} else {
			return true
		}
	} else if alEqual(hn, "pfold") {
		if (pairp(argVals) &&
			pairp(alTail(argVals)) &&
			pairp(alTail(alTail(argVals))) &&
			pairp(alTail(alTail(alTail(argVals))))) {
			return xaTrdynOpaqueChk(hn, xaGtypDerefRaw(nth(3, argVals), alHead(dyn)), state)
		} else {
			return true
		}
	} else if alEqual(hn, "map") {
		return xaTrdynOpaqueKeys(hn, argVals, state, dyn)
	} else {
		return true
	}
}

// Opacity check of argument positions `i` up to (not including) `lim`.
func xaTrdynOpaqueArgs(hn any, vals any, state any, dyn any, i any, lim any) any {
	if ((pairp(vals) == nil) || (i >= lim)) {
		return true
	} else {
		_c := xaTrdynOpaqueChk(hn, xaGtypDerefRaw(alHead(vals), alHead(dyn)), state)
		return xaTrdynOpaqueArgs(hn, alTail(vals), state, dyn, (i + 1), lim)
	}
}

// Opacity check of the key positions (even indices) of a `map` literal.
func xaTrdynOpaqueKeys(hn any, vals any, state any, dyn any) any {
	if (pairp(vals) == nil) {
		return true
	} else {
		_c := xaTrdynOpaqueChk(hn, xaGtypDerefRaw(alHead(vals), alHead(dyn)), state)
		return xaTrdynOpaqueKeys(
			hn,
			func() any { if pairp(alTail(vals)) { return alTail(alTail(vals)) }; return nil }(),
			state,
			dyn,
		)
	}
}

// `equal` / `eq` over two argument types: fails on a dyn operand, else answers the builtin's `bool`.
func xaTrdynEqChk(argVals any, state any, res any) any {
	_a := xaTrdynOpaqueChk("equal", alHead(argVals), state)
	_b := xaTrdynOpaqueChk("equal", nth(1, argVals), state)
	return res
}

// Tests whether an escaping function is a dyn thunk (Section 4.5): taken only by a pack, effect-tracked through
// the dyn type, so it needs no `!dyn`; an effectful one still sets the module's escape flag.
func xaTrdynThunkFnP(nm any) any {
	return (stringp(nm) && (alLen(nm) > 10) && alEqual(alSub(nm, 0, 10), "__xat_dyn_"))
}

// Escaping functions minus the dyn thunks: a pack does not inherit its thunks' effects (each dyn call is
// charged them through the dyn type instead).
func xaTrdynDropThunks(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrdynThunkFnP(alHead(xs))) {
		return xaTrdynDropThunks(alTail(xs), acc)
	} else {
		return xaTrdynDropThunks(alTail(xs), alCons(alHead(xs), acc))
	}
}

// The dyn thunks among escaping function names.
func xaTrdynKeepThunks(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrdynThunkFnP(alHead(xs))) {
		return xaTrdynKeepThunks(alTail(xs), alCons(alHead(xs), acc))
	} else {
		return xaTrdynKeepThunks(alTail(xs), acc)
	}
}

// Tests whether a dynamic call target is a `__xa_dynm` slot read (an effect-tracked call charged the method's
// effects by the checker, never a pure indirect call).
func xaTrdynDynmCalleeP(e any) any {
	return (pairp(e) &&
		symbolp(alHead(e)) &&
		alEqual(alStr(alHead(e)), "__xa_uniq") &&
		(!(xaTrdynMspec(alTail(e)) == nil)) &&
		alEqual(xaTrdynMkind(xaTrdynMspec(alTail(e))), "__xa_dynm"))
}

// A sibling's signature stub with every dyn type rewritten to this unit's nominal, as `(stub . mod)`: the trait
// comes from the sibling's seeded metadata, and a nominal this unit has not declared itself gets its
// metadata-only struct registered here (the struct is never published, so each importer synthesizes its own;
// layout and slot order depend only on the trait, so values cross units unchanged).
func xaTrdynStubFix(stub any, ifm any, mod any) any {
	if (xaTrdynCollect([]any{stub}, nil, alSym("all")) == nil) {
		return alCons(stub, mod)
	} else {
		ctx := xaTrSeedCtx(ifm, nil)
		specs := xaTrdynCollect([]any{stub}, nil, ctx)
		return alCons(xaTrdynRw(stub, ctx), xaTrdynRegStructs(specs, ctx, mod))
	}
}

// Registers the metadata-only struct of each spec's nominal unless the module's type table already has it.
func xaTrdynRegStructs(specs any, ctx any, mod any) any {
	if (specs == nil) {
		return mod
	} else {
		p := xaTrdynSpecParseX(alHead(specs), ctx)
		nm := xaTrdynNomName(nth(0, p), nth(2, p))
		tt := xaCmodTyptbl(mod)
		st := func() any { if (tt == nil) { return nil }; return alHead(alTail(tt)) }()
		have := xaSbGetVal(alCat("struct:", nm), st)
		return xaTrdynRegStructs(
			alTail(specs),
			ctx,
			func() any { if alTruthy(have) { return mod }; return xaScanPreStructMeta(xaTrdynStructMeta(nth(0, p), nth(2, p), nm, ctx), mod) }(),
		)
	}
}

// Rewrites the dyn types that expanding a sibling's type aliases exposed (Pass A ran before the seeded aliases
// were expanded), prepending the metadata struct of every nominal the unit did not already declare.
func xaTrdynPostAlias(forms any, ctx any) any {
	specs := func() any { if (ctx == nil) { return nil }; return xaTrdynCollect([]any{forms}, nil, ctx) }()
	if (specs == nil) {
		return forms
	} else {
		mr := xaTrdynMetas(reverse(specs), ctx, xaTrdynDeclared(forms, nil), nil)
		return xaAppendFast(alTail(mr), xaTrdynRw(forms, ctx))
	}
}

// Names of the dyn metadata structs a form list already declares, as an AVL set.
func xaTrdynDeclared(forms any, acc any) any {
	if (pairp(forms) == nil) {
		return acc
	} else if (alTruthy(xaTrdynHeadP(alHead(forms), "__xa_struct_meta")) &&
		alTruthy(xaTrdynNameP(xaNthSafe(1, alHead(forms))))) {
		return xaTrdynDeclared(alTail(forms), xaAvlPut(nth(1, alHead(forms)), true, acc))
	} else {
		return xaTrdynDeclared(alTail(forms), acc)
	}
}

// A published signature with every dyn type's effect arguments in normal form (sorted, de-duplicated capability
// lists, `!pure` written explicitly), so equal dyn types print identically in XIF1 (Section 9.1).
func xaTrdynCanon(x any) any {
	if (pairp(x) == nil) {
		return x
	} else if alTruthy(xaTrdynHeadP(x, "quote")) {
		return x
	} else if (alTruthy(xaTrdynHeadP(x, "dyn")) &&
		pairp(alTail(x)) &&
		(alTail(alTail(x)) == nil) &&
		pairp(nth(1, x)) &&
		symbolp(alHead(nth(1, x)))) {
		return []any{alHead(x), alCons(alHead(nth(1, x)), xaTrdynCanonArgs(alTail(nth(1, x)), nil))}
	} else {
		return xaTrdynCanonElems(x, nil)
	}
}

// `xa-trdyn-canon` over each element of a list.
func xaTrdynCanonElems(xs any, acc any) any {
	if pairp(xs) {
		return xaTrdynCanonElems(alTail(xs), alCons(xaTrdynCanon1(alHead(xs)), acc))
	} else {
		return xaRevPrepend(acc, xs)
	}
}

// Indirection keeping `xa-trdyn-canon` free of non-tail direct self-recursion.
func xaTrdynCanon1(x any) any {
	return xaTrdynCanon(x)
}

// Normal-form effect arguments of a dyn spec (bindings kept as written).
func xaTrdynCanonArgs(xs any, acc any) any {
	if (pairp(xs) == nil) {
		return reverse(acc)
	} else if alTruthy(xaTrefEffargP(alHead(xs))) {
		return xaTrdynCanonArgs(
			alTail(xs),
			alCons(func() any {
				n := xaTrefNorm(alHead(xs), nil)
				if (n == nil) {
					return alSym("!pure")
				} else {
					return xaTrefRender(n)
				}
			}(), acc),
		)
	} else {
		return xaTrdynCanonArgs(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Fails on a `(: x (dyn T))` type pattern: a dyn value's effect arguments are erased at run time, so no runtime
// test can tell `(dyn (T !io))` from `(dyn (T !pure))`; dispatch through a trait method instead.
func xaTrdynPatUntestable(nm any) any {
	panic(alCat("Match error: type pattern cannot test (dyn ", alCat(xaTrdynNameTrait(nm), "); call a trait method instead")))
}

// Tests whether a typed-match pattern member would take a dyn scrutinee member apart as a vector (Section 4.4
// opacity): a `vec` / `tuple` pattern against a dyn member.
func xaTrdynMtyOpaqueP(tm any, m any) any {
	return alAnd(
		(!(xaTrdynCtyFind([]any{m}, 0) == nil)),
		func() any {
			return alOr(
				alAnd(stringp(tm), func() any { return xaStrIn(tm, "vec", "tuple", "vector") }),
				func() any {
					return alAnd(
						pairp(tm),
						func() any {
							return alAnd(
								alEqual(alHead(tm), "g"),
								func() any {
									return xaStrIn(nth(1, tm), "vec", "tuple", "vector")
								},
							)
						},
					)
				},
			)
		},
	)
}

// Trait of the dyn nominal inside a checker member, for diagnostics.
func xaTrdynMtyTrait(m any) any {
	nm := xaTrdynCtyFind([]any{m}, 0)
	if (nm == nil) {
		return "?"
	} else {
		return xaTrdynNameTrait(nm)
	}
}

