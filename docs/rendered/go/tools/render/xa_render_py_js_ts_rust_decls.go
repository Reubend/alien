// [Alien pure view (go) | 145 fns, 0 structs | 0 effectful]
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
func alVecGetOr(v any, i any, d any) any {
	xs, ok := v.([]any)
	if !ok {
		panic("vec-get-or: expected vec")
	}
	var idx int64
	switch iv := i.(type) {
	case int64:
		idx = iv
	case int:
		idx = int64(iv)
	default:
		panic("vec-get-or: expected integer index")
	}
	if idx < 0 {
		idx += int64(len(xs))
	}
	if idx < 0 || idx >= int64(len(xs)) {
		return d
	}
	return xs[idx]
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

// Parameter type each target falls back to when a trait method header leaves a parameter untyped.
func xarTraitDfltTy(lang string) string {
	if alEqual(lang, "py") {
		return "object"
	} else if alEqual(lang, "rust") {
		return "Val"
	} else if alEqual(lang, "ts") {
		return "unknown"
	} else {
		return "any"
	}
}

// Render one trait method header into `(values name params-str ret-str)` under the trait's scoped
// type variable, so every target formats the same resolved signature.
func xarTraitMethodSig(d any, env any, stblTp any, lang any, kw any) (any, any, any) {
	mraw, params, hasRet, ret := xarTraitMethodParts(d)
	pn, pt := xarPrepStructFieldsIn(params, env, stblTp, lang, kw, nil, nil)
	return xarSanitizeIdent(mraw, lang, kw), xarPjtrMFmtFields(pn, pt, xarTraitDfltTy(lang), "", "", ", ", nil), func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, lang, kw, env, stblTp) }; return nil }()
}

// Check whether any expression in a proper list mentions `tyvar` inside a compound type.
func xarTyListMentionsSymP(xs any, tyvar string) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xarTyMentionsSymNestedP(alHead(xs), tyvar, nil)) {
		return true
	} else {
		return xarTyListMentionsSymP(alTail(xs), tyvar)
	}
}

// Check whether a raw type expression mentions `tyvar` inside a compound type (not bare at top
// level), the case where Rust requires `where Self: Sized` on a trait method item.
func xarTyMentionsSymNestedP(ty any, tyvar string, top bool) bool {
	if alEqual(tyvar, "") {
		return nil
	} else if symbolp(ty) {
		if alTruthy(top) {
			return nil
		} else {
			_, nm := xarStripBang(stringDowncase(alStr(ty)))
			return alEqual(nm, tyvar)
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if alTruthy(xarStrEq2(hn, "fn", "function")) {
			args := alTail(ty)
			return ((pairp(args) && alTruthy(xarTyListMentionsSymP(alHead(args), tyvar))) ||
				(pairp(args) &&
					pairp(alTail(args)) &&
					alTruthy(xarTyMentionsSymNestedP(alHead(alTail(args)), tyvar, nil))))
		} else {
			return xarTyListMentionsSymP(alTail(ty), tyvar)
		}
	} else if pairp(ty) {
		return xarTyListMentionsSymP(ty, tyvar)
	} else {
		return nil
	}
}

// Check whether any parameter of a trait method header mentions `tyvar` inside a compound type.
func xarParamsMentionSymNestedP(params any, tyvar string) bool {
	if (!pairp(params)) {
		return nil
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		if (alTruthy(hasTy) && alTruthy(xarTyMentionsSymNestedP(ty, tyvar, true))) {
			return true
		} else {
			return xarParamsMentionSymNestedP(alTail(params), tyvar)
		}
	}
}

// True when a Rust trait method needs `where Self: Sized` because `Self` appears inside a compound
// type such as `[Self; N]` or `impl Fn(Self, ...) -> R`.
func xarTraitMethodNeedsSizedP(d any, tyvar string) bool {
	if alEqual(tyvar, "") {
		return nil
	} else {
		_, params, hasRet, ret := xarTraitMethodParts(d)
		return (alTruthy(xarParamsMentionSymNestedP(params, tyvar)) ||
			(alTruthy(hasRet) && alTruthy(xarTyMentionsSymNestedP(ret, tyvar, true))))
	}
}

// One-line note repeated on every rendered trait so a reviewer sees that dispatch is resolved at
// compile time and costs nothing at run time.
func xarTraitNote(tname string) string {
	return alCat("Alien trait ", tname, ": statically monomorphized, zero runtime dispatch.")
}

// Join one parameter's Wave-T9C constraints with a target separator, rendering each trait name in `env`
// the way that target spells the trait itself.
func xarBoundsJoin(cs any, env any, stbl any, kw any, lang string, sep string, acc XarStrlist) string {
	if (cs == nil) {
		return stringJoin(reverse(acc), sep)
	} else {
		return xarBoundsJoin(
			alTail(cs),
			env,
			stbl,
			kw,
			lang,
			sep,
			alCons(xarTraitPascalIn(alHead(cs), env, stbl, kw, lang), acc),
		)
	}
}

// Render a Python PEP 695 type-parameter list, carrying a single constraint as the parameter's bound
// (Python has no intersection bound, so several constraints stay in the `requires` comment).
func xarPyTgen(tvars any, bounds any, env any, stbl any, kw any, acc XarStrlist) string {
	if (tvars == nil) {
		if (acc == nil) {
			return ""
		} else {
			return alCat("[", stringJoin(reverse(acc), ", "), "]")
		}
	} else {
		cs := func() any { if (bounds == nil) { return nil }; return alHead(bounds) }()
		return xarPyTgen(
			alTail(tvars),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			env,
			stbl,
			kw,
			alCons(func() any { if ((!(cs == nil)) && (alTail(cs) == nil)) { return alCat(alHead(tvars), ": ", xarTraitPascalIn(alHead(cs), env, stbl, kw, "py")) }; return alHead(tvars) }(), acc),
		)
	}
}

// Render a TypeScript (`A extends Ord & Eq`) or Rust (`A: Ord + Eq`) angle-bracket type-parameter
// list from the declaration's constraints.
func xarBrTgen(tvars any, bounds any, env any, stbl any, kw any, lang string, acc XarStrlist) string {
	if (tvars == nil) {
		if (acc == nil) {
			return ""
		} else {
			return alCat("<", stringJoin(reverse(acc), ", "), ">")
		}
	} else {
		cs := func() any { if (bounds == nil) { return nil }; return alHead(bounds) }()
		isTs := alEqual(lang, "ts")
		txt := func() any {
			if (cs == nil) {
				return alHead(tvars)
			} else {
				return alCat(alHead(tvars), func() any { if alTruthy(isTs) { return " extends " }; return ": " }(), xarBoundsJoin(
					cs,
					env,
					stbl,
					kw,
					lang,
					func() any { if alTruthy(isTs) { return " & " }; return " + " }(),
					nil,
				), func() any { if alTruthy(isTs) { return "" }; return " + Clone" }())
			}
		}()
		return xarBrTgen(
			alTail(tvars),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			env,
			stbl,
			kw,
			lang,
			alCons(txt, acc),
		)
	}
}

// Spell a declaration's constraints as `A: Ord, B: Show` in `env` for comment and JSDoc tags.
func xarBoundsNoteIn(tvars any, bounds any, env any, stbl any, kw any, lang string, acc XarStrlist) string {
	if (tvars == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		cs := func() any { if (bounds == nil) { return nil }; return alHead(bounds) }()
		return xarBoundsNoteIn(
			alTail(tvars),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			env,
			stbl,
			kw,
			lang,
			func() any { if (cs == nil) { return acc }; return alCons(alCat(alHead(tvars), ": ", xarBoundsJoin(cs, env, stbl, kw, lang, " + ", nil)), acc) }(),
		)
	}
}

// Spell a declaration's constraints as `A: Ord, B: Show` without module scope.
func xarBoundsNote(tvars any, bounds any, stbl any, kw any, acc XarStrlist) string {
	return xarBoundsNoteIn(tvars, bounds, nil, stbl, kw, "py", acc)
}

// True when some parameter carries more than one constraint, the case Python and TypeScript explain
// in a comment instead of a single bound.
func xarMultiBoundP(bounds any) bool {
	if (bounds == nil) {
		return nil
	} else if ((!(alHead(bounds) == nil)) && (!(alTail(alHead(bounds)) == nil))) {
		return true
	} else {
		return xarMultiBoundP(alTail(bounds))
	}
}

// Emit `export let <m>: any;` stubs inside a TS trait's namespace when its forwarder will be
// assigned from another module's namespace (`(a as any).show = ...`), ensuring the namespace is
// instantiated at runtime and `<m>` is a declared member.
func xarTsExtFwdDecls(mlows any, tkey string, stbl any, kw any, acc XarStrlist) string {
	if (mlows == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		return xarTsExtFwdDecls(
			alTail(mlows),
			tkey,
			stbl,
			kw,
			func() any { if alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl)) { return alCons(alCat("export let ", xarSanitizeIdent(mlow, "ts", kw), ": any;\n"), acc) }; return acc }(),
		)
	}
}

// Render a Wave-T9C `(trait (Ord a) ...)` declaration as a Python `Protocol`, a JSDoc typedef, a
// TypeScript interface or a Rust trait, carrying Wave-T11 `:super` supertraits and default methods.
func xarRenderTraitEnv(f any, env any, stbl any, lang any) any {
	if (alEqual(lang, "rust") && alTruthy(xarT18bTraitIsDynP(f))) {
		return xarT18bRustDynTrait(f, env, stbl)
	} else if alTruthy(xarT15TraitP(f)) {
		return alCat(xarT18bTraitEffComment(f, func() any { if alEqual(lang, "py") { return "# " }; return "// " }()), xarT15PjtrTrait(f, env, stbl, lang), func() any { if alEqual(lang, "ts") { return xarT18bTsDynIface(f, env, stbl) }; return "" }())
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
		ms := xarTraitMethods(f)
		note := xarSanitizeComment(xarTraitNote(tname), true)
		sups := xarMapList(
			xarTraitSuperRaws(f),
			func(r any) any {
				return xarTraitPascalIn(r, env, stbl, kw, lang)
			},
		)
		stblTp0, tv := xarTraitTpStbl(tyvar, lang, kw, stbl)
		stblTp := alPut(func() any { if (stblTp0 == nil) { return map[any]any{} }; return stblTp0 }(), "__cur_trait_form", f)
		body := xarPjtrMTraitMethods(ms, tyvar, env, stblTp, lang, kw, nil)
		supApp := func(s any) any {
			if alEqual(tv, "") {
				return s
			} else {
				return alCat(s, func() any { if alEqual(lang, "py") { return "[" }; return "<" }(), tv, func() any { if alEqual(lang, "py") { return "]" }; return ">" }())
			}
		}
		dcomp := xarTraitDefaultsCompanion(f, tname, env, stbl, lang, kw)
		if alEqual(lang, "py") {
			return alCat("# ", note, "\n", xarT18bTraitEffComment(f, "# "), "class ", tname, func() any { if alEqual(tv, "") { return "" }; return alCat("[", tv, "]") }(), "(", func() any { if (sups == nil) { return "" }; return alCat(stringJoin(xarMapList(sups, supApp), ", "), ", ") }(), "Protocol):\n", func() any { if (alLen(body) == 0) { return "    pass\n" }; return body }(), "\n")
		} else if alEqual(lang, "js") {
			return alCat("/**\n * ", note, "\n", xarT18bTraitEffComment(f, " * "), func() any { if alEqual(tv, "") { return "" }; return alCat(" * @template ", tv, "\n") }(), " * @typedef {Object} ", tname, "\n", bytesConcat(
				xarMapList(
					sups,
					func(s any) any {
						return alCat(" * @see ", s, " supertrait: every ", tname, " impl also implements ", supApp(s), "\n")
					},
				),
			), body, " */\n\n", dcomp)
		} else if alEqual(lang, "ts") {
			recs := xarTraitImplRecs(tkey, stbl)
			lmod := func() any { if (recs == nil) { return nil }; return xarImplRecMod(xarListLast(recs)) }()
			extDecls := func() any { if ((!(cm == nil)) && (!(lmod == nil)) && (!(alEqual(lmod, cm)))) { return xarTsExtFwdDecls(xarTraitMethodLows(f, xarTraitImpls(tkey, stbl)), tkey, stbl, kw, nil) }; return "" }()
			return alCat("/** ", note, " */\n", xarT18bTraitEffComment(f, "// "), "export interface ", tname, func() any { if alEqual(tv, "") { return "" }; return alCat("<", tv, " = unknown>") }(), func() any { if (sups == nil) { return "" }; return alCat(" extends ", stringJoin(xarMapList(sups, supApp), ", ")) }(), " {\n", body, "}\n\n", xarT18bTsDynIface(f, env, stbl), dcomp, func() any { if (alLen(extDecls) == 0) { return "" }; return alCat(extDecls, "\n") }())
		} else {
			recs := xarTraitImplRecs(tkey, stbl)
			fwd := func() any { if ((!(recs == nil)) && (!(alTruthy(xarTraitHasImplInModP(cm, recs))))) { return xarRustTraitForwarders(tkey, env, stbl) }; return "" }()
			return alCat("// ", note, "\n", xarT18bTraitEffComment(f, "// "), "pub trait ", tname, func() any { if (sups == nil) { return "" }; return alCat(": ", stringJoin(sups, " + ")) }(), " {\n", body, "}\n\n", fwd)
		}
	}
}

// Identifier-safe label of an impl's concrete type resolved in `env`/`stbl` (`i64`, `m_pt`, `n_pt`),
// keeping impl-record labels distinct across modules that implement one trait for same-named types.
func xarImplTyLabelIn(ty any, env any, stbl any) string {
	return xarLabelIdent(xarTyExprLabelIn(ty, env, stbl))
}

// Default method definition of trait method header `d` in the trait being rendered, or `nil`.
func xarTraitDfltOf(d any, stbl any) any {
	tf := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__cur_trait_form") }()
	if (tf == nil) {
		return nil
	} else {
		mlow := stringDowncase(alStr(alHead(d)))
		return alHead(xarFilter(
			xarTraitDefaults(tf),
			func(x any) any {
				return alEqual(stringDowncase(alStr(alHead(alTail(x)))), mlow)
			},
		))
	}
}

// Render a default method inside its trait: a Rust default trait method carrying the real body, or a
// concrete Python `Protocol` method delegating to the shared default function.
func xarTraitDefaultMethodCode(d any, dd any, nm string, ps string, rt any, env any, stbl any, lang string, kw any) string {
	tf := alGet(stbl, "__cur_trait_form")
	params := alHead(alTail(d))
	args := stringJoin(
		xarMapList(
			xarParamSyms(xarStripRestMarker(params, nil), nil),
			func(p any) any {
				return xarSanitizeIdent(alStr(p), lang, kw)
			},
		),
		", ",
	)
	_, _ = xarTraitHdr(tf)
	if alEqual(lang, "py") {
		return alCat("    def ", nm, "(self", func() any { if (alLen(ps) == 0) { return "" }; return alCat(", ", ps) }(), ")", func() any { if (rt == nil) { return "" }; return alCat(" -> ", rt) }(), ":\n", "        return ", xarRenderExpr(
			xarTraitDefaultRef(tf, stringDowncase(alStr(alHead(alTail(dd))))),
			env,
			stbl,
			lang,
		), "(", args, ")\n")
	} else {
		return alCat("    fn ", nm, "(", ps, ") -> ", func() any { if (rt == nil) { return "Val" }; return rt }(), " where Self: Sized + Clone {\n", xarRustDefaultBody(tf, dd, env, stbl), "    }\n")
	}
}

// Real body of a Rust default trait method: render the default itself with the trait's type
// variable scoped as `Self`, bounded by the trait and its transitive supertraits, so every trait call
// resolves through `Self::`; only the generated header line is dropped, the body is kept verbatim.
func xarRustDefaultBody(tf any, dd any, env any, stbl any) string {
	_, tyvar := xarTraitHdr(tf)
	lookup := func(tl any) any {
		return xarTraitFormOf(tl, stbl)
	}
	st0 := alDel(alDel(stbl, "__cur_trait_form"), "__cur_tpset")
	st1 := func() any { if alEqual(tyvar, "") { return alPut(st0, "__in_trait_impl", true) }; return alPut(alPut(alPut(st0, "__outer_tparams", []any{xarTraitSelfBound(tf, alHead(alTail(alHead(alTail(tf)))), lookup)}), "__outer_tp_names", alPut(map[any]any{}, tyvar, "Self")), "__in_trait_impl", true) }()
	code := xarRenderDefunEnv(alCons(alSym("def"), alTail(dd)), nil, env, st1, "rust")
	open := stringFind(code, " {\n", 0)
	inner := func() any { if (open < 0) { return "" }; return xarTrimTrailingBlank(alSub(code, alWrap((open + 3)), alLen(code))) }()
	n := alLen(inner)
	inner2 := func() any { if ((n >= 2) && alEqual(alSub(inner, alWrap((n - 2)), n), "}\n")) { return alSub(inner, 0, alWrap((n - 2))) }; return inner }()
	return xarIndentBlock(inner2, "    ")
}

// Companion object listing a trait's default methods in JavaScript and TypeScript, the base an impl
// that omits a method reaches through its stub (TypeScript lists only defaults homed in the trait's own
// namespace, since a module-private function in another namespace is not visible there).
func xarTraitDefaultsCompanion(f any, tname string, env any, stbl any, lang string, kw any) string {
	ds := xarFilter(
		xarTraitDefaults(f),
		func(d any) any {
			return (!(alEqual(lang, "ts") &&
				(stringFind(alStr(xarTraitDefaultRef(f, stringDowncase(alStr(alHead(alTail(d)))))), "/", 0) >= 0)))
		},
	)
	if (ds == nil) {
		return ""
	} else {
		traw, _ := xarTraitHdr(f)
		tlow := stringDowncase(traw)
		ents := stringJoin(
			xarMapList(
				ds,
				func(d any) any {
					ml := stringDowncase(alStr(alHead(alTail(d))))
					return alCat(xarSanitizeIdent(ml, lang, kw), ": ", xarRenderExpr(xarTraitDefaultRef(f, ml), env, stbl, lang))
				},
			),
			", ",
		)
		if alEqual(lang, "ts") {
			return alCat("/** Default methods of ", tname, ": an impl omitting one forwards here. */\n", "export const ", xarT11Fresh(alCat(tname, "Defaults"), stbl), " = { ", ents, " } as const;\n\n")
		} else {
			return alCat("/** Default methods of ", tname, ": an impl omitting one forwards here. */\n", "const ", xarT11Fresh(alCat(tname, "Defaults"), stbl), " = Object.freeze({ ", ents, " });\n\n")
		}
	}
}

// Identifier-safe label of an impl's concrete type (`i64`, `point`, `list_i64`), the stem that keeps
// several impls of one trait distinct in every target namespace.
func xarImplTyLabel(ty any) string {
	return xarLabelIdent(xarTyExprLabel(ty))
}

// Name of the object, class or dictionary one impl renders to (`Ord_i64`, `M__Ord_i64`, `A__Show_m_pt`).
func xarImplLabelIn(tkey string, tname string, ty any, env any, stbl any, kw any, lang string) string {
	tmod := xarTraitKeyMod(tkey, stbl)
	tbase := xarTraitKeyBase(tkey, stbl)
	stem := func() any {
		if (alEqual(lang, "ts") && (!(tmod == nil)) && (!(alEqual(xarEnvCurmod(env), tmod)))) {
			hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__trait_pascal_", tkey)) }()
			pbase := xarFixIdentHead(
				func() any { if (hit == nil) { return xarPascalLoop(tbase, 0, alLen(tbase), true, nil) }; return hit }(),
				kw,
			)
			return xarFixIdentHead(alCat(xarModPascalPfx(tmod, kw), "__", pbase), kw)
		} else {
			return tname
		}
	}()
	return xarT11Fresh(alCat(stem, "_", xarImplTyLabelIn(ty, env, stbl)), stbl)
}

// TypeScript getters exposing the supertrait methods an impl object owes its declared `extends`
// interface: each reads the same type's supertrait impl object (or factory call) lazily, so the object
// type-checks against `Sub<T>` regardless of declaration order.
func xarTsSuperGetters(f any, tf any, ty any, tpset any, env any, stbl any, kw any) XarStrlist {
	lab := xarTyExprLabel(ty)
	lookup := func(tl any) any {
		return xarTraitFormOf(tl, stbl)
	}
	return xarTsSuperGettersLoop(xarTraitSuperClosure(tf, lookup), lab, tpset, env, stbl, kw, nil)
}

// Accumulate getters per supertrait of `xar-ts-super-getters`, resolving each supertrait and its
// impl through `env` so a module-scoped supertrait is found under its canonical key.
// local
func xarTsSuperGettersLoop(raws any, lab string, tpset any, env any, stbl any, kw any, acc any) any {
	if (raws == nil) {
		return reverse(acc)
	} else {
		r := alHead(raws)
		skey := xarResolveTraitKeyEnv(r, env, stbl)
		sf := xarTraitFormOf(skey, stbl)
		hit := alHead(xarFilter(
			xarTraitImpls(skey, stbl),
			func(i any) any {
				_, ity := xarImplHdr(i)
				return alEqual(xarTyExprLabel(ity), lab)
			},
		))
		if ((sf == nil) || (hit == nil)) {
			return xarTsSuperGettersLoop(alTail(raws), lab, tpset, env, stbl, kw, acc)
		} else {
			_, ity := xarImplHdr(hit)
			cs := xarImplCons(hit)
			obj0 := xarImplLabelIn(skey, xarTraitPascalIn(r, env, stbl, kw, "ts"), ity, env, stbl, kw, "ts")
			obj := func() any {
				if (cs == nil) {
					return obj0
				} else {
					return alCat(obj0, "<", stringJoin(
						xarMapList(
							cs,
							func(c any) any {
								v := stringDowncase(alStr(alHead(c)))
								return alMapGetOr(tpset, v, xarPascalIdent(v, kw))
							},
						),
						", ",
					), ">()")
				}
			}()
			gets := xarMapList(
				xarTraitMethods(sf),
				func(d any) any {
					m := xarSanitizeIdent(stringDowncase(alStr(alHead(d))), "ts", kw)
					return alCat("get ", m, "() { return ", obj, ".", m, "; }")
				},
			)
			return xarTsSuperGettersLoop(alTail(raws), lab, tpset, env, stbl, kw, xarRevAppend(gets, acc))
		}
	}
}

// Render the member definitions of an impl as ordinary top-level functions under their per-impl
// names, which every target without overloading calls through.
func xarRenderImplBodies(ds any, env any, stbl any, lang any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarRenderImplBodies(
			alTail(ds),
			env,
			stbl,
			lang,
			alCons(xarRenderDefunEnv(alHead(ds), nil, env, stbl, lang), acc),
		)
	}
}

// Render the Rust `impl Trait for Type` items by emitting each member inside the block with its
// source name, so calls through the trait bound resolve to these associated functions.
func xarRenderImplRustItems(ds any, env any, stbl any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		code := xarRenderDefunEnv(alHead(ds), nil, env, alPut(stbl, "__in_trait_impl", true), "rust")
		return xarRenderImplRustItems(alTail(ds), env, stbl, alCons(xarIndentBlock(code, "    "), acc))
	}
}

// Rendered name of one per-impl function defined in `imod`, as referenced from `emit-mod`.
func xarImplFnNameFor(raw string, imod any, emitMod any, lang string, kw any) string {
	base := xarSanitizeIdent(raw, lang, kw)
	if (alTruthy(xarStrEq2(lang, "py", "js")) && (!(imod == nil))) {
		return xarFixIdentHead(alCat(xarModFlatPfx(imod, lang, kw), "__", base), kw)
	} else if (alEqual(lang, "ts") && (!(imod == nil)) && (!(alEqual(imod, emitMod)))) {
		return alCat(xarFmtModPath(imod, "ts", kw), ".", base)
	} else {
		return base
	}
}

// Rust items of one impl: user members only (an inherited default is reached through the trait's
// own default method); a parameterized impl's type parameters are scoped and bounded around each
// member without being redeclared on it, since the `impl<...>` line declares them.
func xarRenderImplRustItemsOf(f any, env any, stbl any) string {
	cs := xarImplCons(f)
	ds := xarFilter(
		xarImplMembers(f),
		func(d any) any {
			return (!(alTruthy(xarImplMemberStubP(f, d))))
		},
	)
	st := func() any { if (cs == nil) { return stbl }; return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__outer_tparams", cs) }()
	return xarRenderImplRustItems(ds, env, st, nil)
}

// Entries of a TypeScript impl object: lazy supertrait getters, then the impl's own members.
func xarTsImplEntries(f any, ty any, tbl any, tpset any, env any, stbl any, kw any) string {
	traw, _ := xarImplHdr(f)
	tf := xarTraitFormOf(xarResolveTraitKeyEnv(traw, env, stbl), stbl)
	gets := func() any { if (tf == nil) { return nil }; return xarTsSuperGetters(f, tf, ty, tpset, env, stbl, kw) }()
	own := func() any { if (tbl == nil) { return nil }; return []any{xarImplObjEntries(tbl, nil)} }()
	return stringJoin(xarAppendFast(gets, own), ", ")
}

// Lowercased type-parameter names of a parameterized impl mapped to their rendered names.
func xarImplTpsetOf(tvars any, f any) any {
	return xarImplTpsetLoop(xarImplCons(f), tvars, map[any]any{})
}

// Rendered type-parameter names and constraint lists of a parameterized impl, plus the symbol table
// that resolves those parameters while its type and members render.
func xarImplTparams(f any, stbl any, lang string, kw any) (any, any, any) {
	cs := xarImplCons(f)
	tvars := xarMapList(
		cs,
		func(c any) any {
			return xarPascalIdent(stringDowncase(alStr(alHead(c))), kw)
		},
	)
	bounds := xarMapList(
		cs,
		func(c any) any {
			return xarMapList(
				alTail(c),
				func(b any) any {
					return stringDowncase(alStr(b))
				},
			)
		},
	)
	tpset := xarImplTpsetLoop(cs, tvars, map[any]any{})
	return tvars, bounds, func() any { if (cs == nil) { return stbl }; return xarStblWithTpset(stbl, tpset) }()
}

// Map each lowercased impl type parameter to its rendered name.
// local
func xarImplTpsetLoop(cs any, tvars any, m any) any {
	if ((cs == nil) || (tvars == nil)) {
		return m
	} else {
		return xarImplTpsetLoop(
			alTail(cs),
			alTail(tvars),
			alPut(m, stringDowncase(alStr(alHead(alHead(cs)))), alHead(tvars)),
		)
	}
}

// Rendered name of one per-impl function in a target, resolved through the active scope so a trait
// inside an inline module gets the same flattened module prefix its definitions carry.
func xarImplFnName(raw string, env any, stbl any, lang any, kw any) string {
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	return xarImplFnNameFor(raw, cm, cm, lang, kw)
}

// Pair every impl member with its canonical per-impl function name in `env` for the impl dictionary.
func xarImplMemberNamesIn(f any, tkey string, env any, lang any, kw any) XarStrlist {
	_, ty := xarImplHdr(f)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	base := xarImplBaseRawIn(tkey, cm, ty)
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			return xarImplFnNameFor(alCat(base, "-", stringDowncase(xarImplMemberName(d))), cm, cm, lang, kw)
		},
	)
}

// Format the `cmp: ord_i64_cmp` style member table one impl exposes, the shared body of the Python
// class, the frozen JavaScript object and the TypeScript dictionary.
func xarImplMemberTable(ds any, nms any, lang any, kw any, acc any) any {
	if (ds == nil) {
		return reverse(acc)
	} else {
		mn := xarSanitizeIdent(stringDowncase(xarImplMemberName(alHead(ds))), lang, kw)
		return xarImplMemberTable(alTail(ds), alTail(nms), lang, kw, alCons(alCons(mn, alHead(nms)), acc))
	}
}

// Emit Python `name = staticmethod(fn)` bindings for one impl.
func xarImplPyBinds(tbl any, acc XarStrlist) string {
	if (tbl == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarImplPyBinds(
			alTail(tbl),
			alCons(alCat("    ", alHead(alHead(tbl)), " = staticmethod(", alTail(alHead(tbl)), ")\n"), acc),
		)
	}
}

// Emit `name: fn` object entries for one impl (JavaScript and TypeScript).
func xarImplObjEntries(tbl any, acc XarStrlist) string {
	if (tbl == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarImplObjEntries(
			alTail(tbl),
			alCons(alCat(alHead(alHead(tbl)), ": ", alTail(alHead(tbl))), acc),
		)
	}
}

// True when `f` is the last registered impl of its trait, the point at which the monomorphic
// forwarders covering every impl can be emitted.
func xarImplIsLastP(f any, impls any) bool {
	if (impls == nil) {
		return true
	} else if (alTail(impls) == nil) {
		return alEqual(f, alHead(impls))
	} else {
		return xarImplIsLastP(f, alTail(impls))
	}
}

// True when every byte of a rendered type name is identifier-safe, the condition for using it in a
// generated `isinstance` or `instanceof` test.
func xarIdentLikeP(s string) bool {
	return ((alLen(s) > 0) &&
		alEqual(s, xarLabelIdent(s)) &&
		(!((alAt(s, 0) >= 48) && (alAt(s, 0) <= 57))))
}

// Clone the identifier arguments of a Rust call that goes through a trait bound: an Alien value
// stays usable after it is passed, while Rust would move it out of the caller.
func xarRustCloneBoundArgs(vals any, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		return xarRustCloneBoundArgs(
			alTail(vals),
			alCons(func() any { if alTruthy(xarIdentLikeP(alHead(vals))) { return alCat(alHead(vals), ".clone()") }; return alHead(vals) }(), acc),
		)
	}
}

// Head label of a concrete impl type (`i64`, `list`, `point`), the part a runtime test keys on.
func xarTyHeadLabel(ty any) string {
	if symbolp(ty) {
		return stringDowncase(alStr(ty))
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		return stringDowncase(alStr(alHead(ty)))
	} else {
		return ""
	}
}

// Extract the lowercased element type head of a parameterized container (`(vec i64 3)` -> `"i64"`),
// or `""` when untyped or not a sequence container.
func xarTyElemHead(ty any) string {
	if (pairp(ty) && symbolp(alHead(ty)) && pairp(alTail(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if (alEqual(hn, "vec") || alEqual(hn, "pvec") || alEqual(hn, "list")) {
			return xarTyHeadLabel(alHead(alTail(ty)))
		} else {
			return ""
		}
	} else {
		return ""
	}
}

// Append a Python first-element type check for typed sequence containers so `(vec i64 4)` and
// `(f64-vec 4)` stay disjoint regardless of impl declaration order.
func xarPyElemGuard(base string, vn string, elem string) string {
	if alEqual(elem, "f64") {
		return alCat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], float))")
	} else if alEqual(elem, "i64") {
		return alCat(base, " and (len(", vn, ") == 0 or (isinstance(", vn, "[0], int) and not isinstance(", vn, "[0], bool)))")
	} else if alEqual(elem, "str") {
		return alCat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], str))")
	} else if alEqual(elem, "bool") {
		return alCat(base, " and (len(", vn, ") == 0 or ", vn, "[0] is None or isinstance(", vn, "[0], bool))")
	} else if alEqual(elem, "sym") {
		return alCat(base, " and (len(", vn, ") == 0 or isinstance(", vn, "[0], _AlSym))")
	} else {
		return base
	}
}

// Append an optional length guard for sized vector types in Python, JS, and TS dispatchers.
func xarImplLenGuard(base string, vn string, vlen int64, lang string) string {
	if (vlen < 0) {
		return base
	} else if alEqual(lang, "py") {
		return alCat(base, " and len(", vn, ") == ", alStr(vlen))
	} else {
		return alCat(base, " && ", vn, ".length === ", alStr(vlen))
	}
}

// Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
// ADT key in `stbl` (handling current module, import aliases, and unqualified imports), or `nil`.
func xarImplResolveTkey(tlab string, env any, stbl any) any {
	if ((stbl == nil) || (alLen(tlab) == 0)) {
		return nil
	} else {
		n := alLen(tlab)
		sl := xarLastSlashLoop(tlab, 0, n, -1)
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(tlab, 0, sl))
			meml := stringDowncase(alSub(tlab, alWrap((sl + 1)), n))
			al := func() any { if (env == nil) { return nil }; return xarEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			qk := alCat(tm, "/", meml)
			if (alHas(stbl, alCat("__is_struct_", qk)) || alHas(stbl, alCat("__adt_vraws_", qk))) {
				return qk
			} else {
				return nil
			}
		} else {
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			uq := func() any { if (env == nil) { return nil }; return xarEnvUnqual(env) }()
			tm := func() any { if (uq == nil) { return nil }; return alGet(uq, tlab) }()
			ck := func() any { if (cm == nil) { return nil }; return alCat(cm, "/", tlab) }()
			uk := func() any { if (tm == nil) { return nil }; return alCat(tm, "/", tlab) }()
			if ((!(ck == nil)) &&
				(alHas(stbl, alCat("__is_struct_", ck)) || alHas(stbl, alCat("__adt_vraws_", ck)))) {
				return ck
			} else if ((!(uk == nil)) &&
				(alHas(stbl, alCat("__is_struct_", uk)) || alHas(stbl, alCat("__adt_vraws_", uk)))) {
				return uk
			} else if (alHas(stbl, alCat("__is_struct_", tlab)) || alHas(stbl, alCat("__adt_vraws_", tlab))) {
				return tlab
			} else {
				return nil
			}
		}
	}
}

// Recognize primitive JS/TS type keywords that are never valid right-hand operands of `instanceof`.
func xarJsPrimTynameP(s string) bool {
	return (alEqual(s, "string") ||
		alEqual(s, "number") ||
		alEqual(s, "boolean") ||
		alEqual(s, "bigint") ||
		alEqual(s, "symbol") ||
		alEqual(s, "object") ||
		alEqual(s, "unknown") ||
		alEqual(s, "any") ||
		alEqual(s, "void") ||
		alEqual(s, "never") ||
		alEqual(s, "null") ||
		alEqual(s, "undefined"))
}

// Extract the declaring module prefix of a resolved struct/ADT key (`geo/color` -> `"geo"`),
// returning `nil` for top-level types (including bar-escaped slash names like `|V/a|`).
func xarTkeyMod(tkey string, stbl any) any {
	sl := xarLastSlashLoop(tkey, 0, alLen(tkey), -1)
	if ((sl > 0) &&
		(alWrap((sl + 1)) < alLen(tkey)) &&
		alTruthy(xarModHasTypeP(alSub(tkey, 0, sl), alSub(tkey, alWrap((sl + 1)), alLen(tkey)), stbl))) {
		return alSub(tkey, 0, sl)
	} else {
		return nil
	}
}

// Render the Python class names of one ADT's variants for an `isinstance(x, (...))` guard.
func xarPyAdtVariantNames(vraws any, tmod any, env any, stbl any, kw any, acc any) any {
	if (!pairp(vraws)) {
		return reverse(acc)
	} else {
		vraw := alHead(vraws)
		qname := func() any { if (tmod == nil) { return vraw }; return alCat(tmod, "/", vraw) }()
		nm := xarLookupPascalIn(qname, env, stbl, kw, "py")
		return xarPyAdtVariantNames(alTail(vraws), tmod, env, stbl, kw, alCons(nm, acc))
	}
}

// Build a JS/TS tag-discriminant test checking `vn.<dtag> === "<Variant>"` across every variant
// of a declared ADT, honoring flattened module tags in JS and namespace-local tags in TS.
func xarJsAdtTagChecks(vraws any, tmod any, vn string, dtag string, lang string, env any, stbl any, kw any, acc any) any {
	if (!pairp(vraws)) {
		return reverse(acc)
	} else {
		vraw := alHead(vraws)
		cname := func() any {
			if alEqual(lang, "ts") {
				qlow := func() any { if (tmod == nil) { return stringDowncase(vraw) }; return alCat(tmod, "/", stringDowncase(vraw)) }()
				hit := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__pascal_", qlow)) }()
				base := func() any { if (hit == nil) { return xarPascalLoop(vraw, 0, alLen(vraw), true, nil) }; return hit }()
				return xarFixIdentHead(base, kw)
			} else {
				return xarLookupPascalIn(
					func() any { if (tmod == nil) { return vraw }; return alCat(tmod, "/", vraw) }(),
					env,
					stbl,
					kw,
					lang,
				)
			}
		}()
		return xarJsAdtTagChecks(
			alTail(vraws),
			tmod,
			vn,
			dtag,
			lang,
			env,
			stbl,
			kw,
			alCons(alCat(vn, ".", dtag, " === \"", cname, "\""), acc),
		)
	}
}

// Lexicographical byte-order less-than comparison on strings, used to canonicalize TS struct field sets.
func xarStrLtLoop(a string, b string, i int64) bool {
	if (i >= alLen(b)) {
		return nil
	} else if (i >= alLen(a)) {
		return true
	} else if (alAt(a, i) < alAt(b, i)) {
		return true
	} else if (alAt(a, i) > alAt(b, i)) {
		return nil
	} else {
		return xarStrLtLoop(a, b, alWrap((i + 1)))
	}
}

// Insert a string into an ascending-sorted list without duplicates.
func xarStrInsertSorted(s string, xs any) any {
	if (xs == nil) {
		return []any{s}
	} else if alEqual(s, alHead(xs)) {
		return xs
	} else if alTruthy(xarStrLtLoop(s, alHead(xs), 0)) {
		return alCons(s, xs)
	} else {
		return alCons(alHead(xs), xarStrInsertSorted(s, alTail(xs)))
	}
}

// Sort and deduplicate the sanitized TypeScript field names of a declared struct.
func xarTsSortFieldNames(fnames any, kw any, acc any) any {
	if (!pairp(fnames)) {
		return acc
	} else {
		raw := func() any { if symbolp(alHead(fnames)) { return alStr(alHead(fnames)) }; return alHead(fnames) }()
		fnm := xarSanitizeIdent(raw, "ts", kw)
		return xarTsSortFieldNames(alTail(fnames), kw, xarStrInsertSorted(fnm, acc))
	}
}

// Canonical sorted field-name set signature for a TypeScript struct entry (or `nil` for non-structs),
// used to detect indistinguishable structural interfaces across multi-impl trait dispatchers.
func xarTsEntryStructSig(e any, env any, stbl any) any {
	eenv := alVecGetOr(e, 5, env)
	tlab := alAt(e, 1)
	tkey := xarImplResolveTkey(tlab, eenv, stbl)
	if ((!(tkey == nil)) && alHas(stbl, alCat("__is_struct_", tkey))) {
		kw := func() any { if (eenv == nil) { return nil }; return xarEnvKw(eenv) }()
		fnames := alGet(stbl, tkey)
		sorted := xarTsSortFieldNames(fnames, kw, nil)
		return alCat("S:", stringJoin(sorted, ","))
	} else {
		return nil
	}
}

// Map each TypeScript struct field-set signature across `entries` to the list of struct type names
// sharing that exact structural shape.
func xarTsCollectStructSigs(entries any, env any, stbl any, acc any) any {
	if (!pairp(entries)) {
		return acc
	} else {
		e := alHead(entries)
		sig := xarTsEntryStructSig(e, env, stbl)
		return xarTsCollectStructSigs(
			alTail(entries),
			env,
			stbl,
			func() any { if (sig == nil) { return acc }; return alPut(acc, sig, alCons(alAt(e, 2), alMapGetOr(acc, sig, nil))) }(),
		)
	}
}

// Partition TypeScript forwarder entries into unambiguous entries and deduplicated ambiguous struct
// field-set groups `(vec representative-entry type-names)` so colliding structs never dispatch silently.
func xarTsSplitAmbigStructs(entries any, sigmap any, env any, stbl any, seen any, accOk any, accAmb any) (any, any) {
	if (!pairp(entries)) {
		return reverse(accOk), reverse(accAmb)
	} else {
		e := alHead(entries)
		sig := xarTsEntryStructSig(e, env, stbl)
		hit := func() any { if (sig == nil) { return nil }; return alGet(sigmap, sig) }()
		isAmb := (pairp(hit) && pairp(alTail(hit)))
		if (!alTruthy(isAmb)) {
			return xarTsSplitAmbigStructs(alTail(entries), sigmap, env, stbl, seen, alCons(e, accOk), accAmb)
		} else if alHas(seen, sig) {
			return xarTsSplitAmbigStructs(alTail(entries), sigmap, env, stbl, seen, accOk, accAmb)
		} else {
			return xarTsSplitAmbigStructs(
				alTail(entries),
				sigmap,
				env,
				stbl,
				alPut(seen, sig, true),
				accOk,
				alCons([]any{e, reverse(hit)}, accAmb),
			)
		}
	}
}

// Emit fail-closed TypeScript guards for struct impls sharing identical erased field-name sets.
func xarTsAmbigClauses(nm string, ambigs any, vn string, env any, stbl any, acc XarStrlist) string {
	if (!pairp(ambigs)) {
		return bytesConcat(reverse(acc))
	} else {
		g := alHead(ambigs)
		e := alAt(g, 0)
		eenv := alVecGetOr(e, 5, env)
		names := stringJoin(alAt(g, 1), ", ")
		test := xarImplTypeTestEx(alAt(e, 1), alAt(e, 3), alAt(e, 4), vn, "ts", alAt(e, 2), eenv, stbl)
		msg := xarEscapeStr(alCat("ambiguous TypeScript struct dispatch for ", nm, ": ", names, " share identical fields (Alien resolves this statically)"))
		return xarTsAmbigClauses(
			nm,
			alTail(ambigs),
			vn,
			env,
			stbl,
			alCons(alCat("  if (", test, ") {\n    throw new Error(", msg, ");\n  }\n"), acc),
		)
	}
}

// Build TypeScript `"field" in x` property checks for every field of a declared struct interface.
func xarTsStructInChecks(fnames any, vn string, kw any, acc any) any {
	if (!pairp(fnames)) {
		return reverse(acc)
	} else {
		raw := func() any { if symbolp(alHead(fnames)) { return alStr(alHead(fnames)) }; return alHead(fnames) }()
		fnm := xarSanitizeIdent(raw, "ts", kw)
		return xarTsStructInChecks(alTail(fnames), vn, kw, alCons(alCat("\"", fnm, "\" in ", vn), acc))
	}
}

// Runtime test a dispatching forwarder uses for one impl's concrete type (including primitives,
// symbols, nil-inclusive booleans, structs, ADTs, primitive vectors, maps, and length-indexed
// vectors), or `""` when the type has no cheap test and becomes the fallback clause.
func xarImplTypeTestEx(tlab string, vlen int64, elem string, vn string, lang string, tystr string, env any, stbl any) string {
	kw := func() any { if (env == nil) { return nil }; return xarEnvKw(env) }()
	tkey := xarImplResolveTkey(tlab, env, stbl)
	vraws := func() any { if (tkey == nil) { return nil }; return alGet(stbl, alCat("__adt_vraws_", tkey)) }()
	isStruct := ((!(tkey == nil)) && alHas(stbl, alCat("__is_struct_", tkey)))
	if alEqual(lang, "py") {
		if alTruthy(xarPjtrMStrIn(tlab, "int", "num", "number")) {
			if alTruthy(xarStrEq2(tlab, "num", "number")) {
				return alCat("isinstance(", vn, ", (int, float)) and not isinstance(", vn, ", bool)")
			} else {
				return alCat("isinstance(", vn, ", int) and not isinstance(", vn, ", bool)")
			}
		} else if alTruthy(xarPjtrMStrIn(tlab, "bool", "i64", "f64", "str", "sym", "map")) {
			return xarPjtrMStrCase(
				tlab,
				"bool"(alCat("(", vn, " is None or isinstance(", vn, ", bool))")),
				"i64"(alCat("isinstance(", vn, ", int) and not isinstance(", vn, ", bool)")),
				"f64"(alCat("isinstance(", vn, ", float)")),
				"str"(alCat("isinstance(", vn, ", str)")),
				"sym"(alCat("isinstance(", vn, ", _AlSym)")),
				else_(alCat("isinstance(", vn, ", dict)")),
			)
		} else if alTruthy(xarPjtrMStrIn(tlab, "f64-vec", "f32-vec")) {
			return xarPyElemGuard(xarImplLenGuard(alCat("isinstance(", vn, ", list)"), vn, vlen, "py"), vn, "f64")
		} else if alTruthy(xarPjtrMStrIn(tlab, "i64-vec", "i32-vec", "u8-vec")) {
			return xarPyElemGuard(xarImplLenGuard(alCat("isinstance(", vn, ", list)"), vn, vlen, "py"), vn, "i64")
		} else if alTruthy(xarPjtrMStrIn(tlab, "list", "vec", "pvec")) {
			return xarPyElemGuard(xarImplLenGuard(alCat("isinstance(", vn, ", list)"), vn, vlen, "py"), vn, elem)
		} else if (!(vraws == nil)) {
			tmod := xarTkeyMod(tkey, stbl)
			cls := xarPyAdtVariantNames(vraws, tmod, env, stbl, kw, nil)
			if (cls == nil) {
				return ""
			} else if (alTail(cls) == nil) {
				return alCat("isinstance(", vn, ", ", alHead(cls), ")")
			} else {
				return alCat("isinstance(", vn, ", (", stringJoin(cls, ", "), "))")
			}
		} else if alTruthy(xarIdentLikeP(tystr)) {
			return alCat("isinstance(", vn, ", ", tystr, ")")
		} else {
			return ""
		}
	} else if alTruthy(xarPjtrMStrIn(tlab, "int", "num", "number")) {
		if alTruthy(xarStrEq2(tlab, "num", "number")) {
			return alCat("(typeof ", vn, " === \"bigint\" || typeof ", vn, " === \"number\")")
		} else {
			return alCat("typeof ", vn, " === \"bigint\"")
		}
	} else if alTruthy(xarPjtrMStrIn(tlab, "bool", "i64", "f64", "str", "sym", "map")) {
		return xarPjtrMStrCase(
			tlab,
			"bool"(alCat("(", vn, " === null || typeof ", vn, " === \"boolean\")")),
			"i64"(alCat("typeof ", vn, " === \"bigint\"")),
			"f64"(alCat("typeof ", vn, " === \"number\"")),
			"str"(alCat("typeof ", vn, " === \"string\"")),
			"sym"(alCat("typeof ", vn, " === \"symbol\"")),
			else_(alCat(vn, " instanceof Map")),
		)
	} else if alTruthy(xarPjtrMStrIn(tlab, "f64-vec", "f32-vec", "i32-vec", "u8-vec")) {
		ct := xarPjtrMStrCase(
			tlab,
			"f64-vec"("Float64Array"),
			"f32-vec"("Float32Array"),
			"i32-vec"("Int32Array"),
			else_("Uint8Array"),
		)
		return xarImplLenGuard(alCat(vn, " instanceof ", ct), vn, vlen, lang)
	} else if alTruthy(xarPjtrMStrIn(tlab, "i64-vec", "list", "vec", "pvec")) {
		return xarImplLenGuard(alCat("Array.isArray(", vn, ")"), vn, vlen, lang)
	} else if (!(vraws == nil)) {
		tmod := xarTkeyMod(tkey, stbl)
		dtag := alMapGetOr(stbl, alCat("__adt_dtag_", tkey), "tag")
		chks := xarJsAdtTagChecks(vraws, tmod, vn, dtag, lang, env, stbl, kw, nil)
		if (chks == nil) {
			return ""
		} else if (alTail(chks) == nil) {
			return alCat("(", vn, " !== null && typeof ", vn, " === \"object\" && ", alHead(chks), ")")
		} else {
			return alCat("(", vn, " !== null && typeof ", vn, " === \"object\" && (", stringJoin(chks, " || "), "))")
		}
	} else if (alEqual(lang, "ts") && alTruthy(isStruct)) {
		fnames := alGet(stbl, tkey)
		inchks := xarTsStructInChecks(fnames, vn, kw, nil)
		nf := xarProperListLen(fnames)
		if (inchks == nil) {
			return alCat("(", vn, " !== null && typeof ", vn, " === \"object\" && !Array.isArray(", vn, ") && !(", vn, " instanceof Map) && Object.keys(", vn, ").length === 0)")
		} else {
			return alCat("(", vn, " !== null && typeof ", vn, " === \"object\" && !Array.isArray(", vn, ") && ", stringJoin(inchks, " && "), " && Object.keys(", vn, ").length === ", alStr(nf), ")")
		}
	} else if (alEqual(lang, "js") && alTruthy(xarIdentLikeP(tystr)) && (!alTruthy(xarJsPrimTynameP(tystr)))) {
		return alCat(vn, " instanceof ", tystr)
	} else {
		return ""
	}
}

// Split dispatcher entries into those carrying a cheap runtime test and those without one.
func xarSplitTestable(entries any, lang string, vn string, env any, stbl any, accT any, accU any) (any, any) {
	if (entries == nil) {
		return reverse(accT), reverse(accU)
	} else {
		e := alHead(entries)
		eenv := alVecGetOr(e, 5, env)
		tst := xarImplTypeTestEx(alAt(e, 1), alAt(e, 3), alAt(e, 4), vn, lang, alAt(e, 2), eenv, stbl)
		if (alLen(tst) == 0) {
			return xarSplitTestable(alTail(entries), lang, vn, env, stbl, accT, alCons(e, accU))
		} else {
			return xarSplitTestable(alTail(entries), lang, vn, env, stbl, alCons(e, accT), accU)
		}
	}
}

// Order dispatcher entries so every testable impl is checked before the single untestable impl that
// becomes the catch-all clause (a catch-all must never shadow a guarded one), with a `num` impl tested
// after the `int`/`i64`/`f64` impls whose values it also accepts.
func xarOrderEntries(entries any, lang string, vn string, env any, stbl any) any {
	tst0, unt := xarSplitTestable(entries, lang, vn, env, stbl, nil, nil)
	tst := xarNumImplsLast(
		tst0,
		func(e any) any {
			return alAt(e, 1)
		},
	)
	if (unt == nil) {
		return tst
	} else {
		return xarAppendFast(tst, []any{alHead(unt)})
	}
}

// Check whether an impl defines a given trait method.
func xarImplHasMemberP(f any, mlow string) bool {
	return (!(xarFilter(
		xarImplMembers(f),
		func(d any) any {
			return alEqual(stringDowncase(xarImplMemberName(d)), mlow)
		},
	) == nil))
}

// Collect `(function-name head-label rendered-type sized-len elem-head impl-env)` for every impl record
// defining one trait method, using each impl's own module scope for function names and type guards.
func xarImplEntriesFor(mlow string, tkey string, recs any, lang any, kw any, env any, emitMod any, stbl any, acc any) any {
	if (recs == nil) {
		return reverse(acc)
	} else {
		rec := alHead(recs)
		f := xarImplRecForm(rec)
		imod := xarImplRecMod(rec)
		ienv := xarImplRecEnv(rec, env)
		_, ty := xarImplHdr(f)
		return xarImplEntriesFor(
			mlow,
			tkey,
			alTail(recs),
			lang,
			kw,
			env,
			emitMod,
			stbl,
			func() any {
				if alTruthy(xarImplHasMemberP(f, mlow)) {
					return alCons([]any{
						xarImplFnNameFor(alCat(xarImplBaseRawIn(tkey, imod, ty), "-", mlow), imod, emitMod, lang, kw),
						xarTyHeadLabel(ty),
						xarRenderTypeIn(ty, lang, kw, ienv, xarStblRustDyn(stbl, lang)),
						xarTySizedLen(ty),
						xarTyElemHead(ty),
						ienv,
					}, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Index of the parameter a trait method dispatches on: the first one declared with the trait's own
// type variable, or -1 when the header names none (such a method cannot be dispatched on).
func xarTraitDispatchIdxLoop(params any, tyvar string, i int64) int64 {
	if (!pairp(params)) {
		return -1
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		if (alTruthy(hasTy) && symbolp(ty) && alEqual(stringDowncase(alStr(ty)), tyvar)) {
			return i
		} else {
			return xarTraitDispatchIdxLoop(alTail(params), tyvar, alWrap((i + 1)))
		}
	}
}

// Dispatch parameter index of one trait method, read from the trait declaration when it is in scope.
func xarTraitDispatchIdx(mlow string, tf any) int64 {
	if (tf == nil) {
		return 0
	} else {
		_, tyvar := xarTraitHdr(tf)
		decls := xarFilter(
			xarTraitMethods(tf),
			func(d any) any {
				return alEqual(stringDowncase(alStr(alHead(d))), mlow)
			},
		)
		if ((decls == nil) || alEqual(tyvar, "")) {
			return -1
		} else {
			return xarTraitDispatchIdxLoop(alHead(alTail(alHead(decls))), tyvar, 0)
		}
	}
}

// Parameter names a forwarder declares, read from the trait method header when it is in scope and
// from the defining impl member otherwise.
func xarForwarderParams(mlow string, tf any, impls any, env any, stbl any, lang any, kw any) any {
	decls := func() any {
		if (tf == nil) {
			return nil
		} else {
			return xarFilter(
				xarTraitMethods(tf),
				func(d any) any {
					return alEqual(stringDowncase(alStr(alHead(d))), mlow)
				},
			)
		}
	}()
	params := func() any {
		if (!(decls == nil)) {
			return alHead(alTail(alHead(decls)))
		} else {
			ds := func() any {
				if (impls == nil) {
					return nil
				} else {
					return xarFilter(
						xarImplMembers(alHead(impls)),
						func(d any) any {
							return alEqual(stringDowncase(xarImplMemberName(d)), mlow)
						},
					)
				}
			}()
			if (ds == nil) {
				return nil
			} else {
				return alHead(alTail(alTail(alHead(ds))))
			}
		}
	}()
	pn, _ := xarPrepStructFieldsIn(params, env, stbl, lang, kw, nil, nil)
	return pn
}

// Emit the dispatch clauses of a multi-impl forwarder; unless `force-guard` is set, the last entry
// stays unguarded so the forwarder always resolves to some impl.
func xarForwarderClauses(entries any, pstr string, vn string, lang string, forceGuard bool, env any, stbl any, acc XarStrlist) string {
	if (entries == nil) {
		return bytesConcat(reverse(acc))
	} else {
		e := alHead(entries)
		eenv := alVecGetOr(e, 5, env)
		last := ((!alTruthy(forceGuard)) && (alTail(entries) == nil))
		test := func() any { if alTruthy(last) { return "" }; return xarImplTypeTestEx(alAt(e, 1), alAt(e, 3), alAt(e, 4), vn, lang, alAt(e, 2), eenv, stbl) }()
		call := alCat(alAt(e, 0), "(", pstr, ")")
		return xarForwarderClauses(
			alTail(entries),
			pstr,
			vn,
			lang,
			forceGuard,
			env,
			stbl,
			alCons(func() any {
				if alEqual(lang, "py") {
					if (alLen(test) == 0) {
						return alCat("    return ", call, "\n")
					} else {
						return alCat("    if ", test, ":\n        return ", call, "\n")
					}
				} else {
					if (alLen(test) == 0) {
						return alCat("  return ", call, ";\n")
					} else {
						return alCat("  if (", test, ") {\n    return ", call, ";\n  }\n")
					}
				}
			}(), acc),
		)
	}
}

// Render the monomorphic forwarder for one trait method: a direct alias when a single impl provides
// it, a first-argument type dispatch when several do, and fail-closed errors in TypeScript whenever
// multiple struct impls share identical erased field-name sets; `ts-lhs` when non-empty emits an
// assignment `(mod as any).nm = ...` for cross-namespace TypeScript impls.
func xarRenderForwarderEx(nm string, entries0 any, pns XarStrlist, lang string, didx int64, tsLhs string, env any, stbl any) string {
	note := "Alien resolves this trait method statically; this view forwards to the impls."
	vn := func() any { if ((didx < 0) || (didx >= xarProperListLen(pns))) { return "" }; return nth(didx, pns) }()
	useAssign := (alEqual(lang, "ts") && (alLen(tsLhs) > 0))
	if (alEqual(lang, "ts") && (!(alEqual(vn, ""))) && pairp(alTail(entries0))) {
		sigmap := xarTsCollectStructSigs(entries0, env, stbl, map[any]any{})
		okEntries, ambigs := xarTsSplitAmbigStructs(entries0, sigmap, env, stbl, map[any]any{}, nil, nil)
		if (!(ambigs == nil)) {
			tst, unt := xarSplitTestable(okEntries, "ts", vn, env, stbl, nil, nil)
			pstr := stringJoin(pns, ", ")
			okCode := xarForwarderClauses(tst, pstr, vn, "ts", true, env, stbl, nil)
			ambCode := xarTsAmbigClauses(nm, ambigs, vn, env, stbl, nil)
			tailCode := func() any { if (unt == nil) { return alCat("  throw new Error(", xarEscapeStr(alCat("no matching impl for ", nm)), ");\n") }; return alCat("  return ", alAt(alHead(unt), 0), "(", pstr, ");\n") }()
			if alTruthy(useAssign) {
				return alCat("// ", note, "\n", tsLhs, " = function(", xarTsAnyParams(pns, nil), "): any {\n", okCode, ambCode, tailCode, "};\n\n")
			} else {
				return alCat("// ", note, "\nexport function ", nm, "(", xarTsAnyParams(pns, nil), "): any {\n", okCode, ambCode, tailCode, "}\n\n")
			}
		} else {
			entries := xarOrderEntries(entries0, lang, vn, env, stbl)
			if (alTail(entries) == nil) {
				if alTruthy(useAssign) {
					return alCat("// ", note, "\n", tsLhs, " = ", alAt(alHead(entries), 0), ";\n\n")
				} else {
					return alCat("// ", note, "\nexport const ", nm, " = ", alAt(alHead(entries), 0), ";\n\n")
				}
			} else {
				pstr := stringJoin(pns, ", ")
				body := xarForwarderClauses(entries, pstr, vn, lang, nil, env, stbl, nil)
				if alTruthy(useAssign) {
					return alCat("// ", note, "\n", tsLhs, " = function(", xarTsAnyParams(pns, nil), "): any {\n", body, "};\n\n")
				} else {
					return alCat("// ", note, "\nexport function ", nm, "(", xarTsAnyParams(pns, nil), "): any {\n", body, "}\n\n")
				}
			}
		}
	} else {
		entries := func() any { if alEqual(vn, "") { return []any{alHead(entries0)} }; return xarOrderEntries(entries0, lang, vn, env, stbl) }()
		if (alTail(entries) == nil) {
			if alEqual(lang, "py") {
				return alCat("# ", note, "\n", nm, " = ", alAt(alHead(entries), 0), "\n\n")
			} else if alTruthy(useAssign) {
				return alCat("// ", note, "\n", tsLhs, " = ", alAt(alHead(entries), 0), ";\n\n")
			} else if alEqual(lang, "ts") {
				return alCat("// ", note, "\nexport const ", nm, " = ", alAt(alHead(entries), 0), ";\n\n")
			} else {
				return alCat("// ", note, "\nconst ", nm, " = ", alAt(alHead(entries), 0), ";\n\n")
			}
		} else {
			pstr := stringJoin(pns, ", ")
			body := xarForwarderClauses(entries, pstr, vn, lang, nil, env, stbl, nil)
			if alEqual(lang, "py") {
				return alCat("# ", note, "\ndef ", nm, "(", pstr, "):\n", body, "\n")
			} else if alTruthy(useAssign) {
				return alCat("// ", note, "\n", tsLhs, " = function(", xarTsAnyParams(pns, nil), "): any {\n", body, "};\n\n")
			} else if alEqual(lang, "ts") {
				return alCat("// ", note, "\nexport function ", nm, "(", xarTsAnyParams(pns, nil), "): any {\n", body, "}\n\n")
			} else {
				return alCat("// ", note, "\nfunction ", nm, "(", pstr, ") {\n", body, "}\n\n")
			}
		}
	}
}

// Type every forwarder parameter `any` in TypeScript, since one forwarder spans several impls.
func xarTsAnyParams(pns XarStrlist, acc XarStrlist) string {
	if (pns == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarTsAnyParams(alTail(pns), alCons(alCat(alHead(pns), ": any"), acc))
	}
}

// Method names a trait exposes, read from the declaration when it is in scope and from the first
// impl otherwise.
func xarTraitMethodLows(tf any, impls any) any {
	if (tf == nil) {
		if (impls == nil) {
			return nil
		} else {
			return xarMapList(
				xarImplMembers(alHead(impls)),
				func(d any) any {
					return stringDowncase(xarImplMemberName(d))
				},
			)
		}
	} else {
		return xarMapList(
			xarTraitMethods(tf),
			func(d any) any {
				return stringDowncase(alStr(alHead(d)))
			},
		)
	}
}

// Qualified forwarder identifier for a trait method in Py/JS (`m__cmp` when declared in module `m`),
// or bare identifier in TS/Rust where the enclosing namespace qualifies it.
func xarTraitFwdIdent(mlow string, tmod any, lang string, kw any) string {
	base := xarSanitizeIdent(mlow, lang, kw)
	if ((!(tmod == nil)) && alTruthy(xarStrEq2(lang, "py", "js"))) {
		return xarFixIdentHead(alCat(xarModFlatPfx(tmod, lang, kw), "__", base), kw)
	} else {
		return base
	}
}

// Emit every monomorphic forwarder of a trait once all its impls are known, skipping any method
// name the trait's module already defines as an ordinary function.
func xarRenderTraitForwardersLoop(mlows any, tkey string, tf any, recs any, impls any, env any, emitMod any, tsAssign bool, stbl any, lang any, kw any, acc XarStrlist) string {
	if (mlows == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		tmod := xarTraitKeyMod(tkey, stbl)
		entries := xarImplEntriesFor(mlow, tkey, recs, lang, kw, env, emitMod, stbl, nil)
		skip := ((entries == nil) || (!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl)))))
		nm := xarTraitFwdIdent(mlow, tmod, lang, kw)
		tsLhs := func() any { if (alTruthy(tsAssign) && (!(tmod == nil))) { return alCat("(", xarFmtModPath(tmod, "ts", kw), " as any).", nm) }; return "" }()
		code := func() any {
			if alTruthy(skip) {
				return ""
			} else {
				return xarRenderForwarderEx(
					nm,
					entries,
					xarForwarderParams(mlow, tf, impls, env, stbl, lang, kw),
					lang,
					xarTraitDispatchIdx(mlow, tf),
					tsLhs,
					env,
					stbl,
				)
			}
		}()
		return xarRenderTraitForwardersLoop(
			alTail(mlows),
			tkey,
			tf,
			recs,
			impls,
			env,
			emitMod,
			tsAssign,
			stbl,
			lang,
			kw,
			func() any { if (alLen(code) == 0) { return acc }; return alCons(code, acc) }(),
		)
	}
}

// Monomorphic forwarders for one trait, emitted beside its last impl so bare and qualified
// trait-method calls resolve in Py/JS/TS across both same-module and cross-module impls.
func xarRenderTraitForwarders(tkey string, env any, stbl any, lang any) string {
	tf := xarTraitFormOf(tkey, stbl)
	recs := xarTraitImplRecs(tkey, stbl)
	impls := xarTraitImpls(tkey, stbl)
	kw := xarEnvKw(env)
	tmod := xarTraitKeyMod(tkey, stbl)
	cm := xarEnvCurmod(env)
	tsWrapNs := (alEqual(lang, "ts") && (cm == nil) && (!(tmod == nil)))
	tsAssign := (alEqual(lang, "ts") && (!(cm == nil)) && (!(tmod == nil)) && (!(alEqual(cm, tmod))))
	emitMod := cm
	body := xarRenderTraitForwardersLoop(
		xarTraitMethodLows(tf, impls),
		tkey,
		tf,
		recs,
		impls,
		env,
		emitMod,
		tsAssign,
		stbl,
		lang,
		kw,
		nil,
	)
	if (alTruthy(tsWrapNs) && (alLen(body) > 0)) {
		return alCat("export namespace ", xarFmtModPath(tmod, "ts", kw), " {\n", xarIndentBlock(body, "  "), "}\n\n")
	} else {
		return body
	}
}

// Render the Rust forwarders of a trait: a generic free function per declared method, bounded by the
// trait so a bare trait-method call resolves for every impl, and a concrete forwarder when only an
// impl is in scope or a single impl provides a method no argument dispatches on (nothing could infer
// the generic's type parameter at a call).
func xarRustTraitFwdLoop(mlows any, tkey string, tf any, recs any, env any, stbl any, kw any, acc XarStrlist) string {
	if (mlows == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		defs := xarFilter(
			recs,
			func(r any) any {
				return xarImplHasMemberP(xarImplRecForm(r), mlow)
			},
		)
		decls := func() any {
			if (tf == nil) {
				return nil
			} else {
				return xarFilter(
					xarTraitMethods(tf),
					func(d any) any {
						return alEqual(stringDowncase(alStr(alHead(d))), mlow)
					},
				)
			}
		}()
		return xarRustTraitFwdLoop(
			alTail(mlows),
			tkey,
			tf,
			recs,
			env,
			stbl,
			kw,
			func() any {
				if ((defs == nil) || (!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))) {
					return acc
				} else if ((!(decls == nil)) && (alTail(defs) == nil) && (xarTraitDispatchIdxs(mlow, tf) == nil)) {
					return alCons(xarRustConcreteForwarder(mlow, tkey, alHead(defs), env, stbl, kw), acc)
				} else if (!(decls == nil)) {
					return alCons(xarRustGenericForwarder(mlow, alHead(decls), tf, tkey, env, stbl, kw), acc)
				} else if (!(alTail(defs) == nil)) {
					return acc
				} else {
					return alCons(xarRustConcreteForwarder(mlow, tkey, alHead(defs), env, stbl, kw), acc)
				}
			}(),
		)
	}
}

// Emit the generic Rust forwarder of one declared trait method, taking its implementing arguments as
// a bounded type parameter and calling the method through that bound.
func xarRustGenericForwarder(mlow string, decl any, tf any, tkey string, env any, stbl any, kw any) string {
	_, tyvar := xarTraitHdr(tf)
	tv := func() any { if alEqual(tyvar, "") { return "A" }; return xarPascalIdent(tyvar, kw) }()
	tvlow := func() any { if alEqual(tyvar, "") { return "a" }; return tyvar }()
	stblTp := xarStblWithTpset(stbl, alPut(map[any]any{}, tvlow, tv))
	tname := xarTraitPascalIn(tkey, env, stbl, kw, "rust")
	nm := xarSanitizeIdent(mlow, "rust", kw)
	_, params, hasRet, ret := xarTraitMethodParts(decl)
	pn, pt := xarPrepStructFieldsIn(params, env, stblTp, "rust", kw, nil, nil)
	return alCat("// ", xarSanitizeComment(
		alCat("Alien resolves trait method ", mlow, " statically; this view forwards through the trait bound."),
		true,
	), "\n", "pub fn ", nm, "<", tv, ": ", tname, func() any { if alTruthy(xarStrInListP(mlow, xarTraitDefaultLows(tf))) { return " + Clone" }; return "" }(), ">(", xarPjtrMFmtFields(pn, pt, "Val", "", "", ", ", nil), ") -> ", func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, "rust", kw, env, stblTp) }; return "Val" }(), " {\n    ", xarT18bRustFwdCall(tf, tv, nm, pn), "\n}\n\n")
}

// Emit a concrete Rust forwarder for a method whose trait declaration is not in scope: call the
// per-impl free function when the trait was never declared, or `<T as Trait>::m` when it was.
func xarRustConcreteForwarder(mlow string, tkey string, rec any, env any, stbl any, kw any) string {
	impl := xarImplRecForm(rec)
	imod := xarImplRecMod(rec)
	_, ty := xarImplHdr(impl)
	hasTrait := (!(xarTraitFormOf(tkey, stbl) == nil))
	d := alHead(xarFilter(
		xarImplMembers(impl),
		func(m any) any {
			return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
		},
	))
	tystr := xarRenderTypeIn(ty, "rust", kw, env, xarStblRustDyn(stbl, "rust"))
	tname := xarTraitPascalIn(tkey, env, stbl, kw, "rust")
	nm := xarSanitizeIdent(mlow, "rust", kw)
	target := func() any { if alTruthy(hasTrait) { return alCat("<", tystr, " as ", tname, ">::", nm) }; return xarImplFnNameFor(alCat(xarImplBaseRawIn(tkey, imod, ty), "-", mlow), imod, imod, "rust", kw) }()
	params, hasRet, ret := xarDefSigParts(d)
	pn, pt := xarPrepStructFieldsIn(params, env, stbl, "rust", kw, nil, nil)
	return alCat("// ", xarSanitizeComment(
		alCat("Alien resolves trait method ", mlow, " statically; this view forwards to the single impl."),
		true,
	), "\n", "pub fn ", nm, "(", xarPjtrMFmtFields(pn, pt, "Val", "", "", ", ", nil), ") -> ", func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, "rust", kw, env, stbl) }; return "Val" }(), " {\n    ", target, "(", stringJoin(pn, ", "), ")\n}\n\n")
}

// Monomorphic Rust forwarders for one trait, emitted in the trait's declaring module.
func xarRustTraitForwarders(tkey string, env any, stbl any) string {
	tf := xarTraitFormOf(tkey, stbl)
	recs := xarTraitImplRecs(tkey, stbl)
	impls := xarTraitImpls(tkey, stbl)
	return xarRustTraitFwdLoop(
		xarTraitMethodLows(tf, impls),
		tkey,
		tf,
		recs,
		env,
		stbl,
		xarEnvKw(env),
		nil,
	)
}

// Drop the trailing blank lines a nested rendered block carries, so an enclosing `impl` or class
// closes right after its last item.
func xarTrimTrailingBlank(s string) string {
	n := alLen(s)
	if ((n >= 2) && (alAt(s, alWrap((n - 1))) == 10) && (alAt(s, alWrap((n - 2))) == 10)) {
		return xarTrimTrailingBlank(alSub(s, 0, alWrap((n - 1))))
	} else {
		return s
	}
}

// Render a Wave-T9C `(impl (Ord i64) ...)` declaration: the member bodies plus the idiomatic impl
// bundle each target uses (Python class, frozen JS object, typed TS dictionary, Rust impl block).
// When a trait was never declared in this unit, Rust emits plain functions instead of inventing an
// `impl` block and TypeScript omits the undeclared interface annotation. Parameterized impls become
// constrained generic classes, factories or `impl<...>` blocks.
func xarRenderImplEnv(f any, env any, stbl any, lang any) any {
	if (alEqual(lang, "rust") &&
		alTruthy(xarT18bTkeyIsDynP(xarResolveTraitKeyEnv(alStr(xarT15ImplTrait(f)), env, stbl), stbl))) {
		return xarT18bRustDynImpl(f, env, stbl)
	} else if alTruthy(xarT15ImplP(f, env, stbl)) {
		return xarT15PjtrImpl(f, env, stbl, lang)
	} else {
		traw, ty := xarImplHdr(f)
		kw := xarEnvKw(env)
		cm := xarEnvCurmod(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tmod := xarTraitKeyMod(tkey, stbl)
		hasTrait := (!(xarTraitFormOf(tkey, stbl) == nil))
		tname := xarTraitPascalIn(traw, env, stbl, kw, lang)
		label := xarImplLabelIn(tkey, tname, ty, env, stbl, kw, lang)
		ds := xarImplMembers(f)
		renamed := xarImplRenamedMembersIn(f, tkey, cm)
		nms := xarImplMemberNamesIn(f, tkey, env, lang, kw)
		tbl := xarImplMemberTable(ds, nms, lang, kw, nil)
		note := xarSanitizeComment(alCat("Alien impl (", tname, " ", xarTyExprLabel(ty), ")"), true)
		recs := xarTraitImplRecs(tkey, stbl)
		isLast := xarImplIsLastRecP(f, cm, recs)
		rsEmitFwd := func() any { if alTruthy(hasTrait) { return alAnd(alEqual(cm, tmod), func() any { return xarImplIsLastInModP(f, cm, tmod, recs) }) }; return isLast }()
		fwd := func() any {
			if alEqual(lang, "rust") {
				if alTruthy(rsEmitFwd) {
					return xarRustTraitForwarders(tkey, env, stbl)
				} else {
					return ""
				}
			} else if (!alTruthy(isLast)) {
				return ""
			} else {
				return xarRenderTraitForwarders(tkey, env, stbl, lang)
			}
		}()
		tvars, bounds, stblIp := xarImplTparams(f, stbl, lang, kw)
		tystr := xarRenderTypeIn(ty, lang, kw, env, xarStblRustDyn(stblIp, lang))
		cnote := func() any { if (tvars == nil) { return "" }; return alCat(" requires ", xarBoundsNoteIn(tvars, bounds, env, stbl, kw, lang, nil)) }()
		if alEqual(lang, "py") {
			bodies := xarRenderImplBodies(renamed, env, stbl, lang, nil)
			return alCat(bodies, "# ", note, cnote, "\nclass ", label, xarPyTgen(tvars, bounds, env, stbl, kw, nil), ":\n", func() any { if (tbl == nil) { return "    pass\n" }; return xarImplPyBinds(tbl, nil) }(), "\n", fwd)
		} else if alEqual(lang, "js") {
			bodies := xarRenderImplBodies(renamed, env, stbl, lang, nil)
			return alCat(bodies, "/** ", note, xarSanitizeComment(cnote, true), func() any { if (tvars == nil) { return "" }; return alCat(" @template ", stringJoin(tvars, ", ")) }(), " @type {", tname, "<", xarSanitizeComment(tystr, true), ">} */\n", "const ", label, " = Object.freeze({", func() any { if (tbl == nil) { return "" }; return alCat(" ", xarImplObjEntries(tbl, nil), " ") }(), "});\n\n", fwd)
		} else if (alEqual(lang, "ts") && (!(tvars == nil))) {
			bodies := xarRenderImplBodies(renamed, env, stbl, lang, nil)
			ents := xarTsImplEntries(f, ty, tbl, xarImplTpsetOf(tvars, f), env, stbl, kw)
			return alCat(bodies, "/** ", note, " */\n", "const ", label, " = ", xarBrTgen(tvars, bounds, env, stbl, kw, "ts", nil), "()", func() any { if alTruthy(hasTrait) { return alCat(": ", tname, "<", tystr, ">") }; return "" }(), " => ({", func() any { if (alLen(ents) == 0) { return "" }; return alCat(" ", ents, " ") }(), "});\n\n", fwd)
		} else if alEqual(lang, "ts") {
			bodies := xarRenderImplBodies(renamed, env, stbl, lang, nil)
			tann := func() any { if alTruthy(hasTrait) { return alCat(": ", tname, "<", tystr, ">") }; return "" }()
			ents := xarTsImplEntries(f, ty, tbl, map[any]any{}, env, stbl, kw)
			return alCat(bodies, "/** ", note, " */\n", "const ", label, tann, " = {", func() any { if (alLen(ents) == 0) { return "" }; return alCat(" ", ents, " ") }(), "};\n\n", fwd)
		} else if alTruthy(hasTrait) {
			return alCat("// ", note, "\nimpl", xarBrTgen(tvars, bounds, env, stbl, kw, "rust", nil), " ", tname, " for ", tystr, " {\n", xarTrimTrailingBlank(xarRenderImplRustItemsOf(f, env, stbl)), "}\n\n", fwd)
		} else {
			return alCat("// ", note, " (trait ", tname, " not declared in this unit)\n", xarRenderImplBodies(renamed, env, stbl, "rust", nil), fwd)
		}
	}
}

// Emit `this.field = field;` constructor assignments for a frozen JS struct class.
func xarJsStructAssigns(fs any, acc any) any {
	if (fs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarJsStructAssigns(
			alTail(fs),
			alCons(alCat("    this.", alHead(fs), " = ", alHead(fs), ";\n"), acc),
		)
	}
}

// Render an `(export ...)` form as a sanitized target-language comment listing exported symbols.
func xarRenderExport(args any, lang any) any {
	cmt := func() any { if alEqual(lang, "py") { return "# export: " }; return "// export: " }()
	names := xarExportNames(args, nil)
	return alCat(cmt, xarSanitizeComment(stringJoin(names, ", "), nil), "\n\n")
}

// Stringify the symbol list of an `(export ...)` declaration for comment rendering, tolerating malformed dotted tails.
func xarExportNames(args any, acc XarStrlist) XarStrlist {
	if pairp(args) {
		a := alHead(args)
		s := func() any { if symbolp(a) { return alStr(a) }; return formatSexp(a) }()
		return xarExportNames(alTail(args), alCons(s, acc))
	} else if (args == nil) {
		return reverse(acc)
	} else {
		s := func() any { if symbolp(args) { return alStr(args) }; return formatSexp(args) }()
		return reverse(alCons(s, acc))
	}
}

// Prepare ADT variant fields for target emission, wrapping self-referential Rust field types in
// `Box<...>`.
func xarPrepDataFieldsIn(fields any, env any, stbl any, lang any, kw any, tlow any, accN any, accT any, accRt any) (any, any, any) {
	if (!pairp(fields)) {
		return reverse(accN), reverse(accT), reverse(accRt)
	} else {
		fsym, hasTy, ty := xarSplitTypedItem(alHead(fields))
		fnm := xarSanitizeIdent(alStr(fsym), lang, kw)
		fty := func() any { if alTruthy(hasTy) { return xarRenderTypeIn(ty, lang, kw, env, stbl) }; return nil }()
		isSelf := alAnd(
			hasTy,
			func() any {
				return ((symbolp(ty) && alEqual(stringDowncase(alStr(ty)), tlow)) ||
					(pairp(ty) && symbolp(alHead(ty)) && alEqual(stringDowncase(alStr(alHead(ty))), tlow)))
			},
		)
		baseR := func() any { if (fty == nil) { return "Val" }; return fty }()
		rty := func() any { if alTruthy(isSelf) { return alCat("Box<", baseR, ">") }; return baseR }()
		return xarPrepDataFieldsIn(
			alTail(fields),
			env,
			stbl,
			lang,
			kw,
			tlow,
			alCons(fnm, accN),
			alCons(fty, accT),
			alCons(rty, accRt),
		)
	}
}

// Emit a JSDoc `/** ... */` signature comment for a JS ADT variant constructor function.
func xarJsDataJsdoc(fs any, ts any, retTy any, tvars any, acc any) any {
	if (fs == nil) {
		acc1 := func() any { if (tvars == nil) { return acc }; return alCons(alCat("@template ", stringJoin(tvars, ", ")), acc) }()
		acc2 := alCons(alCat("@returns {", retTy, "}"), acc1)
		return alCat("/** ", xarSanitizeComment(stringJoin(reverse(acc2), " "), true), " */\n")
	} else {
		ty := func() any { if (alHead(ts) == nil) { return "*" }; return alHead(ts) }()
		return xarJsDataJsdoc(
			alTail(fs),
			alTail(ts),
			retTy,
			tvars,
			alCons(alCat("@param {", ty, "} ", alHead(fs)), acc),
		)
	}
}

// Check whether any variant alias entry in a Python ADT shares the ADT's own class name `tname`.
func xarPyDataHasSelfP(nms any, tname any, aliasGen any) any {
	if (nms == nil) {
		return nil
	} else if (alEqual(alHead(nms), tname) || alEqual(alHead(nms), alCat(tname, aliasGen))) {
		return true
	} else {
		return xarPyDataHasSelfP(alTail(nms), tname, aliasGen)
	}
}

// Render an ADT as frozen Python dataclasses for each variant followed by a union type alias,
// avoiding runtime clobbering of `class T` whenever any variant shares the ADT's exact class name.
func xarRenderDataPyIn(variants any, env any, tname any, tlow any, tvars any, stbl any, kw any, accCls any, accNm any) any {
	clsGen := func() any { if (tvars == nil) { return "" }; return alCat("(Generic[", stringJoin(tvars, ", "), "])") }()
	aliasGen := func() any { if (tvars == nil) { return "" }; return alCat("[", stringJoin(tvars, ", "), "]") }()
	if (variants == nil) {
		hasSelf := xarPyDataHasSelfP(accNm, tname, aliasGen)
		alias := func() any {
			if (accNm == nil) {
				return alCat(tname, " = object\n\n")
			} else if ((alTail(accNm) == nil) && alTruthy(hasSelf)) {
				return ""
			} else if alTruthy(hasSelf) {
				return alCat("# union ", tname, " = ", stringJoin(reverse(accNm), " | "), "\n\n")
			} else {
				return alCat(tname, " = ", stringJoin(reverse(accNm), " | "), "\n\n")
			}
		}()
		return alCat(bytesConcat(reverse(accCls)), alias)
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		cname := xarLookupPascalIn(vraw, env, stbl, kw, "py")
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		fnames, ftypes, _ := xarPrepDataFieldsIn(fields, env, stbl, "py", kw, tlow, nil, nil, nil)
		flines := func() any { if (fnames == nil) { return "    pass\n" }; return xarPjtrMFmtFields(fnames, ftypes, "object", "    ", "\n", "", nil) }()
		cls := alCat("@dataclass(frozen=True)\nclass ", cname, clsGen, ":\n", flines, "\n")
		return xarRenderDataPyIn(
			alTail(variants),
			env,
			tname,
			tlow,
			tvars,
			stbl,
			kw,
			alCons(cls, accCls),
			alCons(alCat(cname, aliasGen), accNm),
		)
	}
}

// Render an ADT as a `#[derive(Debug, Clone, PartialEq)] pub enum` with `Box<T>` on recursive fields.
func xarRenderDataRustIn(variants any, env any, tname any, tlow any, tvars any, stbl any, kw any, acc any) any {
	tgen := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	if (variants == nil) {
		return alCat("#[derive(Debug, Clone, PartialEq)]\npub enum ", tname, tgen, " {\n", bytesConcat(reverse(acc)), "}\n\n")
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		cname := xarLookupPascalIn(vraw, env, stbl, kw, "rust")
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		_, _, rtypes := xarPrepDataFieldsIn(fields, env, stbl, "rust", kw, tlow, nil, nil, nil)
		line := func() any { if (rtypes == nil) { return alCat("    ", cname, ",\n") }; return alCat("    ", cname, "(", stringJoin(rtypes, ", "), "),\n") }()
		return xarRenderDataRustIn(alTail(variants), env, tname, tlow, tvars, stbl, kw, alCons(line, acc))
	}
}

// Render an ADT as a discriminated TypeScript union type plus exported constructor functions using
// the collision-free tag.
func xarRenderDataTsIn(variants any, env any, tname any, tlow any, tvars any, stbl any, kw any, dtag any, accTy any, accFn any) any {
	tgen := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	if (variants == nil) {
		tline := alCat("export type ", tname, tgen, " = ", func() any { if (accTy == nil) { return "never" }; return stringJoin(reverse(accTy), " | ") }(), ";\n")
		return alCat(tline, bytesConcat(reverse(accFn)), "\n")
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		cname := xarLookupPascalIn(vraw, env, stbl, kw, "ts")
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		fnames, ftypes, _ := xarPrepDataFieldsIn(fields, env, stbl, "ts", kw, tlow, nil, nil, nil)
		vty := func() any { if (fnames == nil) { return alCat("{ ", dtag, ": \"", cname, "\" }") }; return alCat("{ ", dtag, ": \"", cname, "\"; ", xarPjtrMFmtFields(fnames, ftypes, "unknown", "", "", "; ", nil), " }") }()
		fparams := xarFmtTsParams(fnames, ftypes, nil)
		retObj := func() any { if (fnames == nil) { return alCat("{ ", dtag, ": \"", cname, "\" }") }; return alCat("{ ", dtag, ": \"", cname, "\", ", stringJoin(fnames, ", "), " }") }()
		fn := alCat("export function ", cname, tgen, "(", fparams, "): ", tname, tgen, " { return ", retObj, "; }\n")
		return xarRenderDataTsIn(
			alTail(variants),
			env,
			tname,
			tlow,
			tvars,
			stbl,
			kw,
			dtag,
			alCons(vty, accTy),
			alCons(fn, accFn),
		)
	}
}

// Render an ADT as a JSDoc `@typedef` tagged union plus constructor functions using the
// collision-free discriminant tag.
func xarRenderDataJsIn(variants any, env any, tname any, tlow any, tvars any, stbl any, kw any, dtag any, accTy any, accFn any) any {
	tmpl := func() any { if (tvars == nil) { return "" }; return alCat("@template ", stringJoin(tvars, ", "), " ") }()
	retT := func() any { if (tvars == nil) { return tname }; return alCat(tname, "<", stringJoin(tvars, ", "), ">") }()
	if (variants == nil) {
		tdef := alCat("/** ", tmpl, "@typedef {", xarSanitizeComment(
			func() any { if (accTy == nil) { return "Object" }; return stringJoin(reverse(accTy), " | ") }(),
			true,
		), "} ", xarSanitizeComment(tname, true), " */\n")
		return alCat(tdef, bytesConcat(reverse(accFn)), "\n")
	} else {
		v := alHead(variants)
		vraw := func() any { if pairp(v) { return alStr(alHead(v)) }; return alStr(v) }()
		cname := xarLookupPascalIn(vraw, env, stbl, kw, "js")
		fields := func() any { if pairp(v) { return alTail(v) }; return nil }()
		fnames, ftypes, _ := xarPrepDataFieldsIn(fields, env, stbl, "js", kw, tlow, nil, nil, nil)
		vty := func() any { if (fnames == nil) { return alCat("{ ", dtag, ": \"", cname, "\" }") }; return alCat("{ ", dtag, ": \"", cname, "\", ", xarPjtrMFmtFields(fnames, ftypes, "*", "", "", ", ", nil), " }") }()
		jsdoc := xarJsDataJsdoc(fnames, ftypes, retT, tvars, nil)
		fparams := stringJoin(fnames, ", ")
		retObj := func() any { if (fnames == nil) { return alCat("{ ", dtag, ": \"", cname, "\" }") }; return alCat("{ ", dtag, ": \"", cname, "\", ", stringJoin(fnames, ", "), " }") }()
		fn := alCat(jsdoc, "function ", cname, "(", fparams, ") { return ", retObj, "; }\n")
		return xarRenderDataJsIn(
			alTail(variants),
			env,
			tname,
			tlow,
			tvars,
			stbl,
			kw,
			dtag,
			alCons(vty, accTy),
			alCons(fn, accFn),
		)
	}
}

// Dispatch a `(data ...)` ADT declaration to Python, JS, TS, or Rust using its precomputed
// discriminant tag and type params.
func xarRenderDataEnv(form any, env any, stbl any, lang any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	tlow := stringDowncase(tnameRaw)
	kw := xarEnvKw(env)
	tname := xarLookupPascalIn(tnameRaw, env, stbl, kw, lang)
	tvars, tpset := xarDisambigTparams(tparams, kw, nil)
	stblTp := xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang)
	variants := alTail(alTail(form))
	cm := xarEnvCurmod(env)
	dkey := func() any { if (cm == nil) { return tlow }; return alCat(cm, "/", tlow) }()
	dt := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__adt_dtag_", dkey)) }()
	dtag := func() any { if (dt == nil) { return "tag" }; return dt }()
	if alEqual(lang, "py") {
		return xarRenderDataPyIn(variants, env, tname, tlow, tvars, stblTp, kw, nil, nil)
	} else if alEqual(lang, "js") {
		return xarRenderDataJsIn(variants, env, tname, tlow, tvars, stblTp, kw, dtag, nil, nil)
	} else if alEqual(lang, "ts") {
		return xarRenderDataTsIn(variants, env, tname, tlow, tvars, stblTp, kw, dtag, nil, nil)
	} else {
		return xarRenderDataRustIn(variants, env, tname, tlow, tvars, stblTp, kw, nil)
	}
}

// Render a `(type Alias Target)` or generic `(type (Alias tp1 ...) Target)` alias declaration across
// Python (PEP 695), JS (JSDoc `@typedef`), TypeScript (`export type`), and Rust (`pub type`).
func xarRenderTypeAliasEnv(form any, env any, stbl any, lang any) any {
	_, tnameRaw, tparams := xarSplitTypeHdr(alHead(alTail(form)))
	targetTy := alHead(alTail(alTail(form)))
	kw := xarEnvKw(env)
	cname := xarLookupPascalIn(tnameRaw, env, stbl, kw, lang)
	tvars, tpset := xarDisambigTparams(tparams, kw, nil)
	stblTp := xarStblRustDyn(xarStblWithHdrParams(stbl, tpset, tparams), lang)
	rhs := xarRenderTypeIn(targetTy, lang, kw, env, stblTp)
	if alEqual(lang, "py") {
		tgen := func() any { if (tvars == nil) { return "" }; return alCat("[", stringJoin(tvars, ", "), "]") }()
		return alCat("type ", cname, tgen, " = ", rhs, "\n\n")
	} else if alEqual(lang, "js") {
		tmpl := func() any { if (tvars == nil) { return "" }; return alCat("@template ", stringJoin(tvars, ", "), " ") }()
		return alCat("/** ", tmpl, "@typedef {", xarSanitizeComment(rhs, true), "} ", xarSanitizeComment(cname, true), " */\n\n")
	} else if alEqual(lang, "ts") {
		tgen := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
		return alCat("export type ", cname, tgen, " = ", rhs, ";\n\n")
	} else {
		tgen := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
		return alCat("pub type ", cname, tgen, " = ", rhs, ";\n\n")
	}
}

// Tail-recursively prepend an indentation prefix to every non-empty line in a rendered multi-line
// block.
func xarIndentLinesLoop(s any, i any, n any, pad any, start any, acc any) any {
	if (i >= n) {
		if (start < n) {
			return bytesConcat(reverse(alCons(alSub(s, start, n), alCons(pad, acc))))
		} else {
			return bytesConcat(reverse(acc))
		}
	} else if (alAt(s, i) == 10) {
		line := alSub(s, start, alWrap((i + 1)))
		if (i == start) {
			return xarIndentLinesLoop(s, alWrap((i + 1)), n, pad, alWrap((i + 1)), alCons("\n", acc))
		} else {
			return xarIndentLinesLoop(s, alWrap((i + 1)), n, pad, alWrap((i + 1)), alCons(line, alCons(pad, acc)))
		}
	} else {
		return xarIndentLinesLoop(s, alWrap((i + 1)), n, pad, start, acc)
	}
}

// Indent every non-blank line of a rendered code block (used when nesting TS namespaces and Rust `pub
// mod` blocks).
func xarIndentBlock(s any, pad any) any {
	return xarIndentLinesLoop(s, 0, alLen(s), pad, 0, nil)
}

// Parse optional `:as <alias>` and `:only (<syms>)` modifiers from an `(import ...)` form.
func xarParseImportOpts(opts any, hasAl any, alias any, hasOn any, onlys any) (any, any, any, any) {
	if (!pairp(opts)) {
		return hasAl, alias, hasOn, onlys
	} else {
		kw := alHead(opts)
		if (symbolp(kw) && pairp(alTail(opts))) {
			ks := stringDowncase(alStr(kw))
			if alEqual(ks, ":as") {
				return xarParseImportOpts(alTail(alTail(opts)), true, alHead(alTail(opts)), hasOn, onlys)
			} else if alEqual(ks, ":only") {
				return xarParseImportOpts(alTail(alTail(opts)), hasAl, alias, true, alHead(alTail(opts)))
			} else {
				return hasAl, alias, hasOn, onlys
			}
		} else {
			return hasAl, alias, hasOn, onlys
		}
	}
}

// Sanitize a list of imported symbol names into target-language identifiers.
func xarSanSymList(xs any, lang any, kw any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarSanSymList(alTail(xs), lang, kw, alCons(xarSanitizeIdent(alStr(alHead(xs)), lang, kw), acc))
	} else {
		return reverse(acc)
	}
}

// Format TypeScript `:only` ES import specifiers while filtering out `(module, chosen-id)` pairs
// already emitted in `seen`, adding `as <alias>` when prescan disambiguated a colliding name.
func xarTsFmtOnlySpecsSeen(onlyL any, mlow any, stbl any, seen any, acc any) (any, any) {
	if (onlyL == nil) {
		return reverse(acc), seen
	} else {
		symId := alHead(onlyL)
		chosen := func() any { if (stbl == nil) { return symId }; return alMapGetOr(stbl, alCat("__ts_ext_only_", mlow, ":", symId), symId) }()
		skey := alCat("only:", mlow, ":", chosen)
		if alHas(seen, skey) {
			return xarTsFmtOnlySpecsSeen(alTail(onlyL), mlow, stbl, seen, acc)
		} else {
			spec := func() any { if alEqual(chosen, symId) { return symId }; return alCat(symId, " as ", chosen) }()
			return xarTsFmtOnlySpecsSeen(alTail(onlyL), mlow, stbl, alPut(seen, skey, true), alCons(spec, acc))
		}
	}
}

// Format TypeScript `:only` ES import specifiers without prior-emission filtering.
func xarTsFmtOnlySpecs(onlyL any, mlow any, stbl any, acc any) any {
	specs, _ := xarTsFmtOnlySpecsSeen(onlyL, mlow, stbl, map[any]any{}, acc)
	return stringJoin(specs, ", ")
}

// Render an external TypeScript ES `import` while deduplicating individual `:only` bindings and
// namespace aliases against `seen` so overlapping hoisted/top-level imports never redeclare bindings.
func xarTsRenderExtImportSeen(args any, stbl any, seen any) (any, any) {
	if ((args == nil) || (!symbolp(alHead(args)))) {
		return "", seen
	} else {
		mraw := alStr(alHead(args))
		mlow := stringDowncase(mraw)
		kw := xarStblKw(stbl, "ts")
		mpath := alCat("./", stringJoin(xarSplitDotLoop(mraw, 0, alLen(mraw), 0, nil), "/"))
		msan := xarSanitizeIdent(mraw, "ts", kw)
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(args), nil, nil, nil, nil)
		onlyL := func() any { if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) { return xarSanSymList(onlys, "ts", kw, nil) }; return nil }()
		if (!(onlyL == nil)) {
			specs, seen2 := xarTsFmtOnlySpecsSeen(onlyL, mlow, stbl, seen, nil)
			if (specs == nil) {
				return "", seen2
			} else {
				acmt := func() any { if alTruthy(hasAl) { return alCat(" // as ", xarSanitizeComment(alStr(alias), nil)) }; return "" }()
				return alCat("import { ", stringJoin(specs, ", "), " } from ", xarEscapeStr(mpath), ";", acmt, "\n\n"), seen2
			}
		} else {
			wantId := func() any { if alTruthy(hasAl) { return xarSanitizeIdent(alStr(alias), "ts", kw) }; return msan }()
			chosen := func() any { if (stbl == nil) { return wantId }; return alMapGetOr(stbl, alCat("__ts_ext_id_", mlow, ":", wantId), wantId) }()
			skey := alCat("mod:", mlow, ":", chosen)
			if alHas(seen, skey) {
				return "", seen
			} else {
				return alCat("import * as ", chosen, " from ", xarEscapeStr(mpath), ";\n\n"), alPut(seen, skey, true)
			}
		}
	}
}

// Format `:only` import symbols for Rust, preserving PascalCase for traits declared in inline module `mlow`.
func xarRustOnlySyms(xs any, mlow string, stbl any, kw any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else {
		raw := alStr(alHead(xs))
		low := stringDowncase(raw)
		tkey := alCat(mlow, "/", low)
		nm := func() any {
			if ((!(stbl == nil)) && alHas(stbl, alCat("__trait_", tkey))) {
				hit := alGet(stbl, alCat("__trait_pascal_", tkey))
				return xarFixIdentHead(
					func() any { if (hit == nil) { return xarPascalLoop(raw, 0, alLen(raw), true, nil) }; return hit }(),
					kw,
				)
			} else {
				return xarSanitizeIdent(raw, "rust", kw)
			}
		}()
		return xarRustOnlySyms(alTail(xs), mlow, stbl, kw, alCons(nm, acc))
	}
}

// Render an `(import ...)` form per target (eliding flattened inline-module imports in Py/JS,
// emitting `use crate::...` in Rust, and honoring disambiguated TS external import aliases).
func xarRenderImportIn(args any, lang any, stbl any) any {
	if ((args == nil) || (!symbolp(alHead(args)))) {
		return ""
	} else {
		mraw := alStr(alHead(args))
		mlow := stringDowncase(mraw)
		if (alTruthy(xarStrEq2(lang, "py", "js")) && alTruthy(xarInlineModP(mlow, stbl))) {
			return ""
		} else {
			kw := xarStblKw(stbl, lang)
			hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(args), nil, nil, nil, nil)
			onlyL := func() any { if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) { return xarSanSymList(onlys, lang, kw, nil) }; return nil }()
			if alEqual(lang, "py") {
				mp := xarFmtModPath(mraw, "py", kw)
				if (!(onlyL == nil)) {
					acmt := func() any { if alTruthy(hasAl) { return alCat("  # as ", xarSanitizeComment(alStr(alias), nil)) }; return "" }()
					return alCat("from ", mp, " import ", stringJoin(onlyL, ", "), acmt, "\n\n")
				} else if alTruthy(hasAl) {
					return alCat("import ", mp, " as ", xarSanitizeIdent(alStr(alias), "py", kw), "\n\n")
				} else {
					return alCat("import ", mp, "\n\n")
				}
			} else if alEqual(lang, "js") {
				ap := func() any { if alTruthy(hasAl) { return alCat(" as ", alStr(alias)) }; return "" }()
				op := func() any { if (!(onlyL == nil)) { return alCat(" (", stringJoin(onlyL, ", "), ")") }; return "" }()
				return alCat("// import ", xarSanitizeComment(alCat(mraw, ap, op), nil), "\n\n")
			} else if alEqual(lang, "ts") {
				if alTruthy(xarInlineModP(mlow, stbl)) {
					mp := xarFmtModPath(mraw, "ts", kw)
					if (!(onlyL == nil)) {
						acmt := func() any { if alTruthy(hasAl) { return alCat(" // as ", xarSanitizeComment(alStr(alias), nil)) }; return "" }()
						return alCat("const { ", stringJoin(onlyL, ", "), " } = ", mp, ";", acmt, "\n\n")
					} else if alTruthy(hasAl) {
						alLow := stringDowncase(alStr(alias))
						alId := xarSanitizeIdent(alStr(alias), "ts", kw)
						if alTruthy(xarInlineModRootP(alLow, stbl)) {
							return alCat("// local namespace alias ", xarSanitizeComment(alStr(alias), nil), " -> ", mp, "\n\n")
						} else {
							return alCat("import ", alId, " = ", mp, ";\n\n")
						}
					} else {
						return alCat("// local namespace ", mp, "\n\n")
					}
				} else {
					mpath := alCat("./", stringJoin(xarSplitDotLoop(mraw, 0, alLen(mraw), 0, nil), "/"))
					msan := xarSanitizeIdent(mraw, "ts", kw)
					if (!(onlyL == nil)) {
						acmt := func() any { if alTruthy(hasAl) { return alCat(" // as ", xarSanitizeComment(alStr(alias), nil)) }; return "" }()
						return alCat("import { ", xarTsFmtOnlySpecs(onlyL, mlow, stbl, nil), " } from ", xarEscapeStr(mpath), ";", acmt, "\n\n")
					} else if alTruthy(hasAl) {
						wantId := xarSanitizeIdent(alStr(alias), "ts", kw)
						chosen := func() any { if (stbl == nil) { return wantId }; return alMapGetOr(stbl, alCat("__ts_ext_id_", mlow, ":", wantId), wantId) }()
						return alCat("import * as ", chosen, " from ", xarEscapeStr(mpath), ";\n\n")
					} else {
						chosen := func() any { if (stbl == nil) { return msan }; return alMapGetOr(stbl, alCat("__ts_ext_id_", mlow, ":", msan), msan) }()
						return alCat("import * as ", chosen, " from ", xarEscapeStr(mpath), ";\n\n")
					}
				}
			} else {
				mp0 := xarFmtModPath(mraw, "rust", kw)
				mp := func() any { if alTruthy(xarInlineModP(mlow, stbl)) { return alCat("crate::", mp0) }; return mp0 }()
				if (!(onlyL == nil)) {
					acmt := func() any { if alTruthy(hasAl) { return alCat(" // as ", xarSanitizeComment(alStr(alias), nil)) }; return "" }()
					rsOnly := func() any { if (alTruthy(xarInlineModP(mlow, stbl)) && (!(stbl == nil)) && alHas(stbl, "__has_traits")) { return xarRustOnlySyms(onlys, mlow, stbl, kw, nil) }; return onlyL }()
					return alCat("use ", mp, "::{", stringJoin(rsOnly, ", "), "};", acmt, "\n\n")
				} else if alTruthy(hasAl) {
					return alCat("use ", mp, " as ", xarSanitizeIdent(alStr(alias), "rust", kw), ";\n\n")
				} else {
					return alCat("use ", mp, "::*;\n\n")
				}
			}
		}
	}
}

// Wrap a rendered module body in nested `pub mod seg { ... }` blocks for dotted module paths in Rust.
func xarWrapRustMods(segs any, body any, kw any) any {
	if (segs == nil) {
		return body
	} else {
		inner := xarWrapRustMods(alTail(segs), body, kw)
		nm := xarSanitizeIdent(alHead(segs), "rust", kw)
		return alCat("pub mod ", nm, " {\n", xarIndentBlock(inner, "    "), "}\n")
	}
}

// Pre-register flattened `mod__fn` names of an inline module's definitions in the `used` set for
// Py/JS.
func xarCollectModFlatDefs(forms any, lang any, kw any, mlow any, used any) any {
	if (forms == nil) {
		return used
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEqual(alStr(alHead(f)), "defun") ||
						alEqual(alStr(alHead(f)), "defun-local") ||
						alEqual(alStr(alHead(f)), "def") ||
						alEqual(alStr(alHead(f)), "def-")) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEqual(alStr(alHead(f)), "defmacro") && symbolp(alHead(alTail(f)))))) {
			_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
			baseFn := xarSanitizeIdent(fraw, lang, kw)
			flatFn := xarFixIdentHead(alCat(xarModFlatPfx(mlow, lang, kw), "__", baseFn), kw)
			return xarCollectModFlatDefs(rem, lang, kw, mlow, alPut(used, flatFn, true))
		} else {
			return xarCollectModFlatDefs(rem, lang, kw, mlow, used)
		}
	}
}

// Seed the `used` set with all top-level and flattened inline-module function names to prevent local
// binder shadowing.
func xarCollectTopDefsLoop(forms any, lang any, kw any, curmod any, used any) any {
	if (forms == nil) {
		return used
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarCollectTopDefsLoop(rem, lang, kw, curmod, used)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if ((flen >= 3) &&
				(((alEqual(hn, "defun") ||
							alEqual(hn, "defun-local") ||
							alEqual(hn, "def") ||
							alEqual(hn, "def-")) &&
						alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
					(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				baseFn := xarSanitizeIdent(fraw, lang, kw)
				u1 := alPut(used, baseFn, true)
				u2 := func() any { if ((!(curmod == nil)) && alTruthy(xarStrEq2(lang, "py", "js"))) { return alPut(u1, xarFixIdentHead(alCat(xarModFlatPfx(curmod, lang, kw), "__", baseFn), kw), true) }; return u1 }()
				return xarCollectTopDefsLoop(rem, lang, kw, curmod, u2)
			} else if (alEqual(hn, "module") &&
				(flen >= 2) &&
				symbolp(alHead(alTail(f))) &&
				alTruthy(xarStrEq2(lang, "py", "js"))) {
				mlow := stringDowncase(alStr(alHead(alTail(f))))
				u1 := xarCollectModFlatDefs(alTail(alTail(f)), lang, kw, mlow, used)
				return xarCollectTopDefsLoop(rem, lang, kw, curmod, u1)
			} else {
				return xarCollectTopDefsLoop(rem, lang, kw, curmod, used)
			}
		}
	}
}

// Top-level (and module-level) defs shadow same-named builtins, as in the compiler: record every def's raw name in the
// environment's rename map so heads/values with that name render as ordinary user calls, never as builtin helpers.
func xarSeedDefNamesLoop(forms any, rmap any, lang any, kw any, curmod any) any {
	if (forms == nil) {
		return rmap
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			(xarProperListLen(f) >= 3) &&
			(((alEq(alHead(f), alSym("def")) ||
						alEq(alHead(f), alSym("defun")) ||
						alEq(alHead(f), alSym("def-")) ||
						alEq(alHead(f), alSym("defun-local"))) &&
					alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
				(alEq(alHead(f), alSym("defmacro")) && symbolp(alHead(alTail(f)))))) {
			_, raw, _ := xarSplitFnHdr(alHead(alTail(f)))
			base := xarSanitizeIdent(raw, lang, kw)
			nm := func() any { if ((!(curmod == nil)) && (alEqual(lang, "py") || alEqual(lang, "js"))) { return xarFixIdentHead(alCat(xarModFlatPfx(curmod, lang, kw), "__", base), kw) }; return base }()
			return xarSeedDefNamesLoop(alTail(forms), alPut(rmap, raw, nm), lang, kw, curmod)
		} else {
			return xarSeedDefNamesLoop(alTail(forms), rmap, lang, kw, curmod)
		}
	}
}

// Populate a scope environment's `used` set and builtin-shadowing `rmap` from all definitions in a
// form list, using canonical module-aware impl member names when `stbl` is supplied.
func xarEnvSeedTopDefsIn(forms0 any, env any, stbl any, lang any) any {
	forms := xarExpandImplFormsIn(forms0, env, stbl, nil)
	kw := xarEnvKw(env)
	u1 := xarCollectTopDefsLoop(forms, lang, kw, xarEnvCurmod(env), xarEnvUsed(env))
	rm := xarSeedDefNamesLoop(forms, xarEnvRmap(env), lang, kw, xarEnvCurmod(env))
	return []any{rm, u1, kw, xarEnvCurmod(env), xarEnvAliases(env), xarEnvUnqual(env)}
}

// Populate a scope environment's `used` set and builtin-shadowing `rmap` without a symbol table.
func xarEnvSeedTopDefs(forms0 any, env any, lang any) any {
	return xarEnvSeedTopDefsIn(forms0, env, nil, lang)
}

// Decide whether a parsed declaration form accepts an attached docblock (`def*`, `struct`, `defstruct`, `data`, `type`, `module`, `defmacro`).
func xarDocblockFormP(f any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		return (alEqual(hn, "def") ||
			alEqual(hn, "def-") ||
			alEqual(hn, "defun") ||
			alEqual(hn, "defun-local") ||
			alEqual(hn, "struct") ||
			alEqual(hn, "defstruct") ||
			alEqual(hn, "data") ||
			alEqual(hn, "type") ||
			alEqual(hn, "module") ||
			alEqual(hn, "defmacro") ||
			alEqual(hn, "extern-c") ||
			alEqual(hn, "export-c") ||
			alEqual(hn, "trait") ||
			alEqual(hn, "impl"))
	} else {
		return nil
	}
}

// Format sanitized docblock lines with a line-comment prefix (`# ` or `/// `), emitting bare prefixes on blank interior lines.
func xarRenderDocPrefixLoop(lines any, pfx any, emptyLine any, acc any) any {
	if (lines == nil) {
		return bytesConcat(reverse(acc))
	} else {
		clean := xarSanitizeComment(alHead(lines), nil)
		ln := func() any { if alTruthy(xarDocBlankLineP(clean)) { return emptyLine }; return alCat(pfx, clean, "\n") }()
		return xarRenderDocPrefixLoop(alTail(lines), pfx, emptyLine, alCons(ln, acc))
	}
}

// Format interior lines of a multi-line JSDoc comment with ` * ` prefixes while escaping embedded `*/` sequences.
func xarRenderDocJsdocBody(lines any, acc any) any {
	if (lines == nil) {
		return bytesConcat(reverse(acc))
	} else {
		clean := xarSanitizeComment(alHead(lines), true)
		ln := func() any { if alTruthy(xarDocBlankLineP(clean)) { return " *\n" }; return alCat(" * ", clean, "\n") }()
		return xarRenderDocJsdocBody(alTail(lines), alCons(ln, acc))
	}
}

// Render extracted docblock lines into native comment syntax for Python (`#`), JS/TS (`/** ... */`), Rust/C++20 (`///`), Go (`//`), or Erlang (`%%`).
func xarRenderDocblockLines(lines any, lang any) any {
	if (lines == nil) {
		return ""
	} else if alEqual(lang, "py") {
		return xarRenderDocPrefixLoop(lines, "# ", "#\n", nil)
	} else if (alEqual(lang, "js") || alEqual(lang, "ts")) {
		if (alTail(lines) == nil) {
			return alCat("/** ", xarSanitizeComment(alHead(lines), true), " */\n")
		} else {
			return alCat("/**\n", xarRenderDocJsdocBody(lines, nil), " */\n")
		}
	} else if (alEqual(lang, "rust") || alEqual(lang, "cpp") || alEqual(lang, "swift")) {
		return xarRenderDocPrefixLoop(lines, "/// ", "///\n", nil)
	} else if alTruthy(xarStrEq2(lang, "go", "kotlin")) {
		return xarRenderDocPrefixLoop(lines, "// ", "//\n", nil)
	} else if alEqual(lang, "erl") {
		return xarRenderDocPrefixLoop(lines, "%% ", "%%\n", nil)
	} else {
		return ""
	}
}

// Look up and render the scanned docblock for an indexed top-level or module-level declaration when present.
func xarRenderDocblockFor(f any, docmap any, docPfx any, idx any, lang any) any {
	if ((docmap == nil) || (alLen(docPfx) == 0) || (!alTruthy(xarDocblockFormP(f)))) {
		return ""
	} else {
		lines := alGet(docmap, alCat(docPfx, alStr(idx)))
		if (lines == nil) {
			return ""
		} else {
			return xarRenderDocblockLines(lines, lang)
		}
	}
}

// Return true when a form is an external TypeScript `(import ...)` targeting a module not defined
// inline in the current file (and therefore emitted as a top-level ES `import ... from "..."`).
func xarTsExtImportP(f any, stbl any) any {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "import") &&
		pairp(alTail(f)) &&
		symbolp(alHead(alTail(f))) &&
		(!(alTruthy(xarInlineModP(stringDowncase(alStr(alHead(alTail(f)))), stbl)))))
}

// Recursively hoist external ES `import` declarations out of a TypeScript `(module ...)` (including
// nested modules), deduplicating individual `:only` bindings and aliases against `seen`.
func xarTsHoistModImports(forms any, stbl any, annotate any, seen any, acc any) (any, any) {
	if (forms == nil) {
		return bytesConcat(reverse(acc)), seen
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if alTruthy(xarTsExtImportP(f, stbl)) {
			code, seen2 := xarTsRenderExtImportSeen(alTail(f), stbl, seen)
			if (alLen(code) == 0) {
				return xarTsHoistModImports(rem, stbl, annotate, seen2, acc)
			} else {
				ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(f, "ts") }; return "" }()
				return xarTsHoistModImports(rem, stbl, annotate, seen2, alCons(code, alCons(ann, acc)))
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(alStr(alHead(f)), "module") &&
			(xarProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			nested, seen2 := xarTsHoistModImports(alTail(alTail(f)), stbl, annotate, seen, nil)
			return xarTsHoistModImports(
				rem,
				stbl,
				annotate,
				seen2,
				func() any { if (alLen(nested) == 0) { return acc }; return alCons(nested, acc) }(),
			)
		} else {
			return xarTsHoistModImports(rem, stbl, annotate, seen, acc)
		}
	}
}

// Render a `(module ...)` block: comment-delimited flattened defs in Py/JS, `export namespace` in TS,
// nested `pub mod` in Rust.
func xarRenderModuleEnv(form any, env any, stbl any, lang any, annotate any, docmap any, docPfx any) any {
	mname := alStr(alHead(alTail(form)))
	mlow := stringDowncase(mname)
	body := alTail(alTail(form))
	menv0 := xarEnvWithMod(
		xarEnvWithUsed(xarEnvEmptyS(lang, stbl), xarEnvUsed(env)),
		mlow,
		map[any]any{},
		map[any]any{},
	)
	menv := xarEnvSeedTopDefsIn(body, menv0, stbl, lang)
	bstr := xarRenderTopLoopEnv(body, stbl, lang, annotate, menv, docmap, docPfx, 0, nil)
	if alEqual(lang, "py") {
		return alCat("# module ", xarSanitizeComment(mname, nil), "\n\n", bstr)
	} else if alEqual(lang, "js") {
		return alCat("// module ", xarSanitizeComment(mname, nil), "\n\n", bstr)
	} else if alEqual(lang, "ts") {
		return alCat("export namespace ", xarFmtModPath(mname, "ts", xarStblKw(stbl, "ts")), " {\n", xarIndentBlock(bstr, "  "), "}\n\n")
	} else {
		return alCat(xarWrapRustMods(xarSplitDotLoop(mname, 0, alLen(mname), 0, nil), bstr, xarStblKw(stbl, "rust")), "\n")
	}
}

// Pick the lowest unused `<base>_<k>` identifier for a disambiguated TypeScript external ES import.
func xarTsFreshImpId(base any, k any, taken any) any {
	cand := alCat(base, "_", alStr(k))
	if alHas(taken, cand) {
		return xarTsFreshImpId(base, alWrap((k + 1)), taken)
	} else {
		return cand
	}
}

// Seed a list of already-sanitized identifier strings into the TypeScript `taken` set.
func xarTsSeedIdList(ids any, taken any) any {
	if (ids == nil) {
		return taken
	} else {
		return xarTsSeedIdList(alTail(ids), alPut(taken, alHead(ids), true))
	}
}

// Seed all variant constructor names of a top-level `(data ...)` declaration into TypeScript `taken`.
func xarTsSeedDataVariants(vs any, kw any, stbl any, taken any) any {
	if (!pairp(vs)) {
		return taken
	} else {
		v := alHead(vs)
		vraw := func() any {
			if (symbolp(v) && (!(v == nil))) {
				return alStr(v)
			} else if (pairp(v) && symbolp(alHead(v)) && (!(alHead(v) == nil))) {
				return alStr(alHead(v))
			} else {
				return nil
			}
		}()
		t2 := func() any { if (vraw == nil) { return taken }; return alPut(taken, xarLookupPascal(vraw, stbl, kw), true) }()
		return xarTsSeedDataVariants(alTail(vs), kw, stbl, t2)
	}
}

// Seed file-level TypeScript names already claimed by inline module roots, top-level declarations,
// `data` variant constructors, and inline `(import ...)` aliases/bindings so external ES imports
// never redeclare an existing file-scope binding.
func xarTsSeedTopTaken(forms any, kw any, stbl any, taken any) any {
	if (forms == nil) {
		return taken
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarTsSeedTopTaken(rem, kw, stbl, taken)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mraw := alStr(alHead(alTail(f)))
				r0 := alHead(xarSplitDotLoop(mraw, 0, alLen(mraw), 0, nil))
				rid := xarSanitizeIdent(r0, "ts", kw)
				return xarTsSeedTopTaken(rem, kw, stbl, alPut(taken, rid, true))
			} else if (alEqual(hn, "import") &&
				(flen >= 2) &&
				symbolp(alHead(alTail(f))) &&
				alTruthy(xarInlineModP(stringDowncase(alStr(alHead(alTail(f)))), stbl))) {
				hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
				t2 := func() any {
					if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
						return xarTsSeedIdList(xarSanSymList(onlys, "ts", kw, nil), taken)
					} else if alTruthy(hasAl) {
						return alPut(taken, xarSanitizeIdent(alStr(alias), "ts", kw), true)
					} else {
						return taken
					}
				}()
				return xarTsSeedTopTaken(rem, kw, stbl, t2)
			} else if ((flen >= 3) &&
				(((alEqual(hn, "defun") ||
							alEqual(hn, "defun-local") ||
							alEqual(hn, "def") ||
							alEqual(hn, "def-")) &&
						alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
					(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
				_, fraw, _ := xarSplitFnHdr(alHead(alTail(f)))
				return xarTsSeedTopTaken(rem, kw, stbl, alPut(taken, xarSanitizeIdent(fraw, "ts", kw), true))
			} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, sraw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				return xarTsSeedTopTaken(rem, kw, stbl, alPut(taken, xarLookupPascal(sraw, stbl, kw), true))
			} else if (alEqual(hn, "data") &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, draw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				t1 := alPut(taken, xarLookupPascal(draw, stbl, kw), true)
				return xarTsSeedTopTaken(rem, kw, stbl, xarTsSeedDataVariants(alTail(alTail(f)), kw, stbl, t1))
			} else if (alEqual(hn, "type") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, _ := xarSplitTypeHdr(alHead(alTail(f)))
				return xarTsSeedTopTaken(rem, kw, stbl, alPut(taken, xarLookupPascal(traw, stbl, kw), true))
			} else {
				return xarTsSeedTopTaken(rem, kw, stbl, taken)
			}
		}
	}
}

// Assign unique file-level TypeScript names for each `:only` symbol of an external import, reusing
// the same name for identical `(module, symbol)` pairs.
func xarTsPrescanOnlyIds(onlyL any, mlow any, stbl any, taken any) (any, any) {
	if (onlyL == nil) {
		return stbl, taken
	} else {
		symId := alHead(onlyL)
		okey := alCat("__ts_ext_only_", mlow, ":", symId)
		if alHas(stbl, okey) {
			return xarTsPrescanOnlyIds(alTail(onlyL), mlow, stbl, taken)
		} else {
			chosen := func() any { if alHas(taken, symId) { return xarTsFreshImpId(symId, 2, taken) }; return symId }()
			return xarTsPrescanOnlyIds(alTail(onlyL), mlow, alPut(stbl, okey, chosen), alPut(taken, chosen, true))
		}
	}
}

// Walk all top-level and nested module forms to pre-assign collision-free file-scope identifiers for
// external TypeScript ES imports, preserving deduplication for identical imports.
func xarTsPrescanImportsLoop(forms any, kw any, stbl any, taken any) (any, any) {
	if (forms == nil) {
		return stbl, taken
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		if alTruthy(xarTsExtImportP(f, stbl)) {
			mraw := alStr(alHead(alTail(f)))
			mlow := stringDowncase(mraw)
			hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
			onlyL := func() any { if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) { return xarSanSymList(onlys, "ts", kw, nil) }; return nil }()
			if (!(onlyL == nil)) {
				s1, t1 := xarTsPrescanOnlyIds(onlyL, mlow, stbl, taken)
				return xarTsPrescanImportsLoop(rem, kw, s1, t1)
			} else {
				wantId := func() any { if alTruthy(hasAl) { return xarSanitizeIdent(alStr(alias), "ts", kw) }; return xarSanitizeIdent(mraw, "ts", kw) }()
				ikey := alCat("__ts_ext_id_", mlow, ":", wantId)
				if alHas(stbl, ikey) {
					return xarTsPrescanImportsLoop(rem, kw, stbl, taken)
				} else {
					chosen := func() any { if alHas(taken, wantId) { return xarTsFreshImpId(wantId, 2, taken) }; return wantId }()
					return xarTsPrescanImportsLoop(rem, kw, alPut(stbl, ikey, chosen), alPut(taken, chosen, true))
				}
			}
		} else if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(alStr(alHead(f)), "module") &&
			(xarProperListLen(f) >= 2) &&
			symbolp(alHead(alTail(f)))) {
			s1, t1 := xarTsPrescanImportsLoop(alTail(alTail(f)), kw, stbl, taken)
			return xarTsPrescanImportsLoop(rem, kw, s1, t1)
		} else {
			return xarTsPrescanImportsLoop(rem, kw, stbl, taken)
		}
	}
}

// Precompute file-level disambiguated identifiers for all external TypeScript ES imports into `stbl`.
func xarTsPrescanImports(forms any, stbl any) any {
	kw := xarStblKw(stbl, "ts")
	taken0 := xarTsSeedTopTaken(forms, kw, stbl, map[any]any{})
	stbl2, _ := xarTsPrescanImportsLoop(forms, kw, stbl, taken0)
	return stbl2
}

// Top-level wrapper rendering a `(module ...)` form with an empty scope environment (hoisting
// external TypeScript ES imports above `export namespace`).
func xarRenderModule(form any, stbl any, lang any, annotate any) any {
	stbl1 := func() any { if alEqual(lang, "ts") { return xarTsPrescanImports([]any{form}, stbl) }; return stbl }()
	body := xarRenderModuleEnv(form, xarEnvEmptyS(lang, stbl1), stbl1, lang, annotate, map[any]any{}, "")
	if alEqual(lang, "ts") {
		hoisted, _ := xarTsHoistModImports(alTail(alTail(form)), stbl1, annotate, map[any]any{}, nil)
		return alCat(hoisted, body)
	} else {
		return body
	}
}

// Map an Alien FFI boundary type name to its sanitized Rust C-ABI type string.
func xarFfiRustTy(tname string, kw any) string {
	if (alEqual(tname, "i64") || alEqual(tname, "int")) {
		return "i64"
	} else if alEqual(tname, "u64") {
		return "u64"
	} else if alEqual(tname, "i32") {
		return "i32"
	} else if alEqual(tname, "u32") {
		return "u32"
	} else if alEqual(tname, "i16") {
		return "i16"
	} else if alEqual(tname, "u16") {
		return "u16"
	} else if alEqual(tname, "i8") {
		return "i8"
	} else if alEqual(tname, "u8") {
		return "u8"
	} else if alEqual(tname, "isize") {
		return "isize"
	} else if alEqual(tname, "usize") {
		return "usize"
	} else if alEqual(tname, "f64") {
		return "f64"
	} else if alEqual(tname, "f32") {
		return "f32"
	} else if alEqual(tname, "bool") {
		return "bool"
	} else if alEqual(tname, "c-ptr") {
		return "*mut core::ffi::c_void"
	} else if alEqual(tname, "c-str") {
		return "*const core::ffi::c_char"
	} else if alEqual(tname, "void") {
		return "()"
	} else {
		return xarPascalIdent(tname, kw)
	}
}

// Format typed FFI parameter list `((p1 t1) ...)` for Rust signatures or comment declarations.
func xarFfiFmtParamsLoop(ps any, lang any, kw any, acc any) any {
	if (!pairp(ps)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		p := alHead(ps)
		pn := func() any { if (pairp(p) && symbolp(alHead(p))) { return xarSanitizeIdent(alStr(alHead(p)), lang, kw) }; return xarSanitizeIdent(alStr(p), lang, kw) }()
		pty := func() any { if (pairp(p) && pairp(alTail(p))) { return alHead(alTail(p)) }; return nil }()
		ts := func() any {
			if alTruthy(xarFfiCfnTyP(pty)) {
				return xarFfiCfnText(pty, lang, kw)
			} else if (pty == nil) {
				return "i64"
			} else if alEqual(lang, "rust") {
				return xarFfiRustTy(stringDowncase(alStr(pty)), kw)
			} else {
				return stringDowncase(alStr(pty))
			}
		}()
		return xarFfiFmtParamsLoop(alTail(ps), lang, kw, alCons(alCat(pn, ": ", ts), acc))
	}
}

// Recognize a structured FFI v2 callback type `(c-fn ((p t) ...) -> ret)` in an extern-c parameter position.
func xarFfiCfnTyP(ty any) bool {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "c-fn") &&
		pairp(alTail(ty)) &&
		pairp(alTail(alTail(ty))) &&
		pairp(alTail(alTail(alTail(ty)))))
}

// Collect the member type spellings of a `c-fn` parameter list (Rust C-ABI types for `rust`, Alien names otherwise).
func xarFfiCfnMemberTys(ps any, lang any, kw any, acc any) any {
	if (!pairp(ps)) {
		return reverse(acc)
	} else {
		p := alHead(ps)
		t0 := func() any { if (pairp(p) && pairp(alTail(p))) { return stringDowncase(alStr(alHead(alTail(p)))) }; return "i64" }()
		return xarFfiCfnMemberTys(
			alTail(ps),
			lang,
			kw,
			alCons(func() any { if alEqual(lang, "rust") { return xarFfiRustTy(t0, kw) }; return t0 }(), acc),
		)
	}
}

// Render a `c-fn` callback type: a Rust `extern "C" fn(..) -> R` pointer type, or `c-fn(..) -> R` text in comments.
func xarFfiCfnText(ty any, lang string, kw any) string {
	ps := alHead(alTail(ty))
	rty := stringDowncase(alStr(nth(3, ty)))
	mts := stringJoin(xarFfiCfnMemberTys(ps, lang, kw, nil), ", ")
	if alEqual(lang, "rust") {
		return alCat("extern \"C\" fn(", mts, ")", func() any { if alEqual(rty, "void") { return "" }; return alCat(" -> ", xarFfiRustTy(rty, kw)) }())
	} else {
		return alCat("c-fn(", mts, ") -> ", rty)
	}
}

// Render-side canonical callback signature text `t1,t2->ret` for an `ffi-callback` parameter list and return type.
func xarFfiCbSigText(ps any, rty any) string {
	return alCat(stringJoin(xarFfiCfnMemberTys(ps, "alien", map[any]any{}, nil), ","), "->", stringDowncase(alStr(rty)))
}

// Rewrite executable callbacks for target-language emitters, keeping syntax and data positions intact.
func xarFfiCbNormExpr(e any) any {
	if (!pairp(e)) {
		return e
	} else {
		hd := alHead(e)
		args := alTail(e)
		hn := func() any { if symbolp(hd) { return stringDowncase(alStr(hd)) }; return "" }()
		if (alEqual(hn, "quote") ||
			alEqual(hn, "__xa_vec_lit") ||
			alEqual(hn, "extern-c") ||
			alEqual(hn, "export-c")) {
			return e
		} else if (alEqual(hn, "quasiquote") && pairp(args) && (alTail(args) == nil)) {
			return []any{hd, xarFfiCbNormQq(alHead(args), 1)}
		} else if (alEqual(hn, "ffi-callback") &&
			(xarProperListLen(e) == 5) &&
			symbolp(alHead(alTail(e))) &&
			symbolp(nth(3, e)) &&
			alEqual(alStr(nth(3, e)), "->")) {
			return []any{hd, alHead(alTail(e)), xarFfiCbSigText(nth(2, e), nth(4, e))}
		} else if ((alEqual(hn, "case") || alEqual(hn, "match")) && pairp(args)) {
			return alCons(hd, alCons(xarFfiCbNormExpr(alHead(args)), xarFfiCbNormItems(alTail(args), nil)))
		} else if alEqual(hn, "recv-match") {
			return alCons(hd, xarFfiCbNormItems(args, nil))
		} else if alEqual(hn, "cond") {
			return alCons(hd, xarFfiCbNormClauses(args, nil))
		} else if ((alEqual(hn, "let") || alEqual(hn, "let*") || alEqual(hn, "par-let")) && pairp(args)) {
			return alCons(hd, alCons(xarFfiCbNormItems(alHead(args), nil), xarFfiCbNormList(alTail(args), nil)))
		} else if ((alEqual(hn, "lambda") || alEqual(hn, "bind") || alEqual(hn, "mv-let")) && pairp(args)) {
			return alCons(hd, alCons(alHead(args), xarFfiCbNormList(alTail(args), nil)))
		} else if ((alEqual(hn, "def") ||
				alEqual(hn, "def-") ||
				alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "defmacro")) &&
			pairp(args) &&
			pairp(alTail(args))) {
			return alCons(hd, alCons(alHead(args), alCons(alHead(alTail(args)), xarFfiCbNormList(alTail(alTail(args)), nil))))
		} else {
			return xarFfiCbNormList(e, nil)
		}
	}
}

// Walk quasiquoted data without rewriting it; only depth-one unquotes return to executable code.
// local
func xarFfiCbNormQq(e any, depth int64) any {
	if (!pairp(e)) {
		return e
	} else {
		hd := alHead(e)
		args := alTail(e)
		hn := func() any { if (symbolp(hd) && pairp(args) && (alTail(args) == nil)) { return stringDowncase(alStr(hd)) }; return "" }()
		if alEqual(hn, "quasiquote") {
			return []any{hd, xarFfiCbNormQq(alHead(args), alWrap((depth + 1)))}
		} else if (alEqual(hn, "unquote") || alEqual(hn, "unquote-splicing")) {
			return []any{
				hd,
				func() any { if (depth == 1) { return xarFfiCbNormExpr(alHead(args)) }; return xarFfiCbNormQq(alHead(args), alWrap((depth - 1))) }(),
			}
		} else {
			return alCons(xarFfiCbNormQq(hd, depth), xarFfiCbNormQq(args, depth))
		}
	}
}

// Keep case keys, match patterns, and let binders opaque while normalizing each executable tail.
// local
func xarFfiCbNormItems(xs any, acc any) any {
	if (!pairp(xs)) {
		return xarFfiCbRevOnto(acc, xs)
	} else {
		it := alHead(xs)
		item := func() any { if pairp(it) { return alCons(alHead(it), xarFfiCbNormList(alTail(it), nil)) }; return it }()
		return xarFfiCbNormItems(alTail(xs), alCons(item, acc))
	}
}

// Normalize each executable test and body in a cond clause, not the clause spine itself.
// local
func xarFfiCbNormClauses(xs any, acc any) any {
	if (!pairp(xs)) {
		return xarFfiCbRevOnto(acc, xs)
	} else {
		return xarFfiCbNormClauses(alTail(xs), alCons(xarFfiCbNormList(alHead(xs), nil), acc))
	}
}

// Rewrite each element of (possibly improper) list `xs` with `xar-ffi-cb-norm-expr`, preserving any dotted tail.
func xarFfiCbNormList(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarFfiCbNormList(alTail(xs), alCons(xarFfiCbNormExpr(alHead(xs)), acc))
	} else {
		return xarFfiCbRevOnto(acc, xarFfiCbNormExpr(xs))
	}
}

// Cons reversed accumulator `racc` back onto tail `tl`, rebuilding a dotted list in original order.
func xarFfiCbRevOnto(racc any, tl any) any {
	if (racc == nil) {
		return tl
	} else {
		return xarFfiCbRevOnto(alTail(racc), alCons(alHead(racc), tl))
	}
}

// Test whether any `ffi-callback` head occurs in `stk` (iterative), so callback-free programs skip normalization.
func xarFfiCbAnyP(stk any) bool {
	if (stk == nil) {
		return nil
	} else {
		e := alHead(stk)
		if (!pairp(e)) {
			return xarFfiCbAnyP(alTail(stk))
		} else if (symbolp(alHead(e)) && alEqual(stringDowncase(alStr(alHead(e))), "ffi-callback")) {
			return true
		} else {
			return xarFfiCbAnyP(alCons(alHead(e), alCons(alTail(e), alTail(stk))))
		}
	}
}

// Normalize `ffi-callback` forms in a whole program before rendering (identity when the program has none).
func xarFfiCbNormForms(forms any) any {
	if alTruthy(xarFfiCbAnyP([]any{forms})) {
		return xarFfiCbNormList(forms, nil)
	} else {
		return forms
	}
}

// Extract sanitized argument names from an FFI parameter list for Rust `export-c` forwarding calls.
func xarFfiArgNamesLoop(ps any, lang any, kw any, acc any) any {
	if (!pairp(ps)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		p := alHead(ps)
		pn := func() any { if (pairp(p) && symbolp(alHead(p))) { return xarSanitizeIdent(alStr(alHead(p)), lang, kw) }; return xarSanitizeIdent(alStr(p), lang, kw) }()
		return xarFfiArgNamesLoop(alTail(ps), lang, kw, alCons(pn, acc))
	}
}

// Extract the lowercased return type name following optional `->` in an FFI declaration tail.
func xarFfiRetName(tail any) string {
	if (pairp(tail) &&
		symbolp(alHead(tail)) &&
		alEqual(alStr(alHead(tail)), "->") &&
		pairp(alTail(tail))) {
		return stringDowncase(alStr(alHead(alTail(tail))))
	} else if pairp(tail) {
		return stringDowncase(alStr(alHead(tail)))
	} else {
		return "void"
	}
}

// Sanitize one single-line FFI comment payload using C++20 rules (trailing `\` splice + trigraphs + bidi) when `lang` is `"cpp"`.
// local
func xarFfiSanLine(s string, lang string) string {
	if alEqual(lang, "cpp") {
		return xarCppSanitizeComment(s, nil)
	} else {
		return xarSanitizeComment(s, nil)
	}
}

// Render `(extern-c alien-name "c_sym" ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
func xarRenderExternC(f any, env any, lang any) string {
	kw := xarEnvKw(env)
	aname := func() any { if pairp(alTail(f)) { return alStr(alHead(alTail(f))) }; return "extern_fn" }()
	csym := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return alStr(nth(2, f)) }; return aname }()
	ps := func() any { if (xarProperListLen(f) >= 4) { return nth(3, f) }; return nil }()
	rtail := func() any { if (xarProperListLen(f) >= 5) { return alTail(alTail(alTail(alTail(f)))) }; return nil }()
	rname := xarFfiRetName(rtail)
	san := xarSanitizeIdent(aname, lang, kw)
	pstr := xarFfiFmtParamsLoop(ps, lang, kw, nil)
	if alEqual(lang, "rust") {
		retS := func() any { if alEqual(rname, "void") { return "" }; return alCat(" -> ", xarFfiRustTy(rname, kw)) }()
		lnk := func() any { if alEqual(san, csym) { return "" }; return alCat("    #[link_name = ", xarEscapeStr(csym), "]\n") }()
		return alCat("// !caps: !ffi\nextern \"C\" {\n", lnk, "    pub fn ", san, "(", pstr, ")", retS, ";\n}\n\n")
	} else {
		body := xarFfiSanLine(alCat(aname, " -> \"", csym, "\"(", pstr, ") -> ", rname), lang)
		if alEqual(lang, "py") {
			return alCat("# !caps: !ffi\n# extern-c: ", body, "\n\n")
		} else if alEqual(lang, "erl") {
			return alCat("% !caps: !ffi\n% extern-c: ", body, "\n\n")
		} else {
			return alCat("// !caps: !ffi\n// extern-c: ", body, "\n\n")
		}
	}
}

// Render `(export-c "c_sym" alien-fn ((p t) ...) -> ret)` across Py, JS, TS, Rust, Go, C++20, Swift, Kotlin, and Erlang.
func xarRenderExportC(f any, env any, lang any) string {
	kw := xarEnvKw(env)
	csym := func() any { if pairp(alTail(f)) { return alStr(alHead(alTail(f))) }; return "export_fn" }()
	afn := func() any { if (pairp(alTail(f)) && pairp(alTail(alTail(f)))) { return alStr(nth(2, f)) }; return csym }()
	ps := func() any { if (xarProperListLen(f) >= 4) { return nth(3, f) }; return nil }()
	rtail := func() any { if (xarProperListLen(f) >= 5) { return alTail(alTail(alTail(alTail(f)))) }; return nil }()
	rname := xarFfiRetName(rtail)
	pstr := xarFfiFmtParamsLoop(ps, lang, kw, nil)
	if alEqual(lang, "rust") {
		cSan := xarSanitizeIdent(csym, "rust", kw)
		attr := func() any { if alEqual(cSan, csym) { return "#[no_mangle]\n" }; return alCat("#[export_name = ", xarEscapeStr(csym), "]\n") }()
		fnSan := xarSanitizeIdent(afn, "rust", kw)
		argsS := xarFfiArgNamesLoop(ps, "rust", kw, nil)
		isVoid := alEqual(rname, "void")
		retS := func() any { if alTruthy(isVoid) { return "" }; return alCat(" -> ", xarFfiRustTy(rname, kw)) }()
		callS := alCat(fnSan, "(", argsS, ")", func() any { if alTruthy(isVoid) { return ";" }; return "" }())
		return alCat(attr, "pub extern \"C\" fn ", cSan, "(", pstr, ")", retS, " {\n    ", callS, "\n}\n\n")
	} else {
		body := xarFfiSanLine(alCat("\"", csym, "\" -> ", afn, "(", pstr, ") -> ", rname), lang)
		if alEqual(lang, "py") {
			return alCat("# export-c: ", body, "\n\n")
		} else if alEqual(lang, "erl") {
			return alCat("% export-c: ", body, "\n\n")
		} else {
			return alCat("// export-c: ", body, "\n\n")
		}
	}
}

// Return true when a top-level or module form renders as a declaration item rather than a bare statement.
func xarTopDeclFormP(f any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		return alOr(
			alAnd(
				(alEqual(hn, "defun") ||
					alEqual(hn, "defun-local") ||
					alEqual(hn, "def") ||
					alEqual(hn, "def-")),
				func() any {
					return alAnd((flen >= 3), func() any { return xarFnHdrP(alHead(alTail(f))) })
				},
			),
			func() any {
				return alOr(
					(alEqual(hn, "defmacro") && (flen >= 3) && symbolp(alHead(alTail(f)))),
					func() any {
						return alOr(
							alAnd(
								xarStrEq2(hn, "defstruct", "struct"),
								func() any {
									return ((flen >= 2) &&
										(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f)))))))
								},
							),
							func() any {
								return alOr(
									(alEqual(hn, "data") &&
										(flen >= 2) &&
										(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))),
									func() any {
										return alOr(
											(alEqual(hn, "type") &&
												(flen >= 3) &&
												(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))),
											func() any {
												return alOr(
													xarT21aNewtypeFormP(f),
													func() any {
														return alOr(
															alEqual(hn, "export"),
															func() any {
																return alOr(
																	alEqual(hn, "import"),
																	func() any {
																		return alOr(
																			alEqual(hn, "extern-c"),
																			func() any {
																				return alOr(
																					alEqual(hn, "export-c"),
																					func() any {
																						return alOr(
																							(alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))),
																							func() any {
																								return alOr(xarTraitFormP(f), func() any { return xarImplFormP(f) })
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
	} else {
		return nil
	}
}

// Dispatch a single top-level or module-level form
// (`def`/`defmacro`/`struct`/`data`/`export`/`import`/`module`/statement) to its renderer.
func xarRenderTopFormEnv(f any, env any, stbl any, lang any, annotate any, docmap any, docPfx any, idx any) any {
	if (pairp(f) && symbolp(alHead(f))) {
		hn := alStr(alHead(f))
		flen := xarProperListLen(f)
		if ((alEqual(hn, "defun") ||
				alEqual(hn, "defun-local") ||
				alEqual(hn, "def") ||
				alEqual(hn, "def-")) &&
			(flen >= 3) &&
			alTruthy(xarFnHdrP(alHead(alTail(f))))) {
			return xarRenderDefunEnv(f, xarStrEq2(hn, "defun-local", "def-"), env, stbl, lang)
		} else if (alEqual(hn, "defmacro") && (flen >= 3) && symbolp(alHead(alTail(f)))) {
			return xarRenderDefunEnvEx(f, nil, true, env, stbl, lang)
		} else if (alTruthy(xarStrEq2(hn, "defstruct", "struct")) &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarRenderDefstructEnv(f, env, stbl, lang)
		} else if (alEqual(hn, "data") &&
			(flen >= 2) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarRenderDataEnv(f, env, stbl, lang)
		} else if (alEqual(hn, "type") &&
			(flen >= 3) &&
			(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
			return xarRenderTypeAliasEnv(f, env, stbl, lang)
		} else if alTruthy(xarT21aNewtypeFormP(f)) {
			return xarT21aRenderPjtrDecl(f, env, stbl, lang)
		} else if alEqual(hn, "export") {
			return xarRenderExport(alTail(f), lang)
		} else if alEqual(hn, "extern-c") {
			return xarRenderExternC(f, env, lang)
		} else if alEqual(hn, "export-c") {
			return xarRenderExportC(f, env, lang)
		} else if alEqual(hn, "import") {
			if (alEqual(lang, "ts") && (!(xarEnvCurmod(env) == nil)) && alTruthy(xarTsExtImportP(f, stbl))) {
				return ""
			} else {
				return xarRenderImportIn(alTail(f), lang, stbl)
			}
		} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
			cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
			return xarRenderModuleEnv(f, env, stbl, lang, annotate, docmap, cpfx)
		} else if alTruthy(xarTraitFormP(f)) {
			return xarRenderTraitEnv(f, env, stbl, lang)
		} else if alTruthy(xarImplFormP(f)) {
			return xarRenderImplEnv(f, env, stbl, lang)
		} else if alEqual(lang, "rust") {
			return alCat("pub fn al_toplevel() {\n", xarRenderStmts([]any{f}, "void", 1, env, stbl, "rust", nil), "}\n\n")
		} else if (alTruthy(xarStrEq2(lang, "js", "ts")) && alTruthy(xarStmtNeedsBlockP(f, nil))) {
			return alCat("{\n", xarRenderStmts([]any{f}, "void", 1, env, stbl, lang, nil), "}\n\n")
		} else {
			return alCat(xarRenderStmts([]any{f}, "void", 0, env, stbl, lang, nil), "\n")
		}
	} else if alEqual(lang, "rust") {
		return alCat("pub fn al_toplevel() {\n", xarRenderStmts([]any{f}, "void", 1, env, stbl, "rust", nil), "}\n\n")
	} else {
		return alCat(xarRenderStmts([]any{f}, "void", 0, env, stbl, lang, nil), "\n")
	}
}

// Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
// TypeScript ES import hoisting/deduplication, Rust top-level statement wrapping, and `--annotate`.
func xarRenderTopLoopEnvFull(forms any, stbl any, lang any, annotate any, env any, docmap any, docPfx any, idx any, seen any, rustTops any, acc any) any {
	if (forms == nil) {
		if (rustTops == nil) {
			return bytesConcat(reverse(acc))
		} else {
			tlNm, _ := xarEnvAlloc(alSym("al_toplevel"), env, "rust", true)
			tlFn := alCat("pub fn ", tlNm, "() {\n", bytesConcat(reverse(rustTops)), "}\n\n")
			return bytesConcat(reverse(alCons(tlFn, acc)))
		}
	} else {
		f := alHead(forms)
		isImp := (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import"))
		isTopTs := (alEqual(lang, "ts") && (xarEnvCurmod(env) == nil))
		isTopTsMod := alAnd(
			isTopTs,
			func() any {
				return (pairp(f) &&
					symbolp(alHead(f)) &&
					alEqual(alStr(alHead(f)), "module") &&
					(xarProperListLen(f) >= 2) &&
					symbolp(alHead(alTail(f))))
			},
		)
		env2 := func() any { if alTruthy(isImp) { return xarEnvApplyImport(env, f, stbl, lang) }; return env }()
		if (alEqual(lang, "rust") && (!alTruthy(xarTopDeclFormP(f)))) {
			ann := func() any { if alTruthy(annotate) { return alCat("    ", xarAnnotateLine(f, "rust")) }; return "" }()
			st0 := func() any { if alTruthy(xarStmtNeedsBlockP(f, nil)) { return alCat("    {\n", xarRenderStmts([]any{f}, "void", 2, env, stbl, "rust", nil), "    }\n") }; return xarRenderStmts([]any{f}, "void", 1, env, stbl, "rust", nil) }()
			return xarRenderTopLoopEnvFull(
				alTail(forms),
				stbl,
				lang,
				annotate,
				env2,
				docmap,
				docPfx,
				alWrap((idx + 1)),
				seen,
				alCons(alCat(ann, st0), rustTops),
				acc,
			)
		} else if (alTruthy(isTopTs) && alTruthy(isImp) && alTruthy(xarTsExtImportP(f, stbl))) {
			code, seen2 := xarTsRenderExtImportSeen(alTail(f), stbl, seen)
			if (alLen(code) == 0) {
				return xarRenderTopLoopEnvFull(
					alTail(forms),
					stbl,
					lang,
					annotate,
					env2,
					docmap,
					docPfx,
					alWrap((idx + 1)),
					seen2,
					rustTops,
					acc,
				)
			} else {
				ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(f, lang) }; return "" }()
				doc := xarRenderDocblockFor(f, docmap, docPfx, idx, lang)
				return xarRenderTopLoopEnvFull(
					alTail(forms),
					stbl,
					lang,
					annotate,
					env2,
					docmap,
					docPfx,
					alWrap((idx + 1)),
					seen2,
					rustTops,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		} else {
			code := xarRenderTopFormEnv(f, env, stbl, lang, annotate, docmap, docPfx, idx)
			if (alTruthy(isImp) && (alLen(code) == 0)) {
				return xarRenderTopLoopEnvFull(
					alTail(forms),
					stbl,
					lang,
					annotate,
					env2,
					docmap,
					docPfx,
					alWrap((idx + 1)),
					seen,
					rustTops,
					acc,
				)
			} else if alTruthy(isTopTsMod) {
				hoisted, seen2 := xarTsHoistModImports(alTail(alTail(f)), stbl, annotate, seen, nil)
				ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(f, lang) }; return "" }()
				doc := xarRenderDocblockFor(f, docmap, docPfx, idx, lang)
				return xarRenderTopLoopEnvFull(
					alTail(forms),
					stbl,
					lang,
					annotate,
					env2,
					docmap,
					docPfx,
					alWrap((idx + 1)),
					seen2,
					rustTops,
					alCons(code, alCons(doc, alCons(ann, func() any { if (alLen(hoisted) == 0) { return acc }; return alCons(hoisted, acc) }()))),
				)
			} else {
				ann := func() any { if alTruthy(annotate) { return xarAnnotateLine(f, lang) }; return "" }()
				doc := xarRenderDocblockFor(f, docmap, docPfx, idx, lang)
				return xarRenderTopLoopEnvFull(
					alTail(forms),
					stbl,
					lang,
					annotate,
					env2,
					docmap,
					docPfx,
					alWrap((idx + 1)),
					seen,
					rustTops,
					alCons(code, alCons(doc, alCons(ann, acc))),
				)
			}
		}
	}
}

// Render a sequence of top-level or module forms while threading `(import ...)` scope updates,
// TypeScript ES import hoisting/deduplication, and optional `--annotate` comments.
func xarRenderTopLoopEnvSeen(forms any, stbl any, lang any, annotate any, env any, docmap any, docPfx any, idx any, seen any, acc any) any {
	return xarRenderTopLoopEnvFull(forms, stbl, lang, annotate, env, docmap, docPfx, idx, seen, nil, acc)
}

// Render a sequence of top-level forms while threading `(import ...)` scope updates and optional
// `--annotate` comments.
func xarRenderTopLoopEnv(forms any, stbl any, lang any, annotate any, env any, docmap any, docPfx any, idx any, acc any) any {
	if (alEqual(lang, "ts") && (xarEnvCurmod(env) == nil)) {
		stbl2 := xarT15PjtrSeedTsStbl(forms, stbl)
		body := xarRenderTopLoopEnvSeen(
			forms,
			stbl2,
			lang,
			annotate,
			env,
			docmap,
			docPfx,
			idx,
			map[any]any{},
			acc,
		)
		accs := xarT15PjtrTsAccessors(forms, env, stbl2)
		return alCat(body, accs)
	} else if (alEqual(lang, "rust") && (xarEnvCurmod(env) == nil)) {
		return xarRenderTopLoopEnvSeen(
			forms,
			xarT15PjtrSeedRustStbl(forms, stbl),
			lang,
			annotate,
			env,
			docmap,
			docPfx,
			idx,
			map[any]any{},
			acc,
		)
	} else {
		return xarRenderTopLoopEnvSeen(
			forms,
			stbl,
			lang,
			annotate,
			env,
			docmap,
			docPfx,
			idx,
			map[any]any{},
			acc,
		)
	}
}

