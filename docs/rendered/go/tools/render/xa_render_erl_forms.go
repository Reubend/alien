// [Alien pure view (go) | 51 fns, 0 structs | 0 effectful]
package alien

// Alien semantics helpers used below
type AlPair struct {
	Head any
	Tail any
}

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

// Render termination `(decreases ...)` measures as indented `% decreases:` comments inside Erlang function bodies.
func xarErlRenderDecreases(decs any, env any, stbl any, acc any) any {
	if (decs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		es, _ := xarErlExpr(alHead(decs), env, stbl, nil, 0)
		return xarErlRenderDecreases(
			alTail(decs),
			env,
			stbl,
			alCons(alCat("    % decreases: ", xarSanitizeComment(es, nil), "\n"), acc),
		)
	}
}

// Format parameter type annotations into a comma-separated Erlang `-spec` argument list, defaulting untyped slots to `any()`.
func xarErlFmtSpecParams(ptypes any, acc any) any {
	if (ptypes == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		return xarErlFmtSpecParams(
			alTail(ptypes),
			alCons(func() any { if (alHead(ptypes) == nil) { return "any()" }; return alHead(ptypes) }(), acc),
		)
	}
}

// Check whether at least one parameter carries a type annotation so `-spec` comments are emitted only when typed.
func xarErlHasAnyTypeP(ptypes any) any {
	if (ptypes == nil) {
		return nil
	} else if (!(alHead(ptypes) == nil)) {
		return true
	} else {
		return xarErlHasAnyTypeP(alTail(ptypes))
	}
}

// Render a `def`/`defun`/`def-`/`defmacro` as an Erlang function clause with docblocks, `-spec` comments, contracts, and `Result` postcondition checks.
func xarErlRenderDefun(form any, isLocal any, isMacro any, env0 any, stbl any, doc any, annotate any) any {
	_, rawFn, tparams0 := xarSplitFnHdr(alHead(alTail(form)))
	tparamsAll, evars := xarPartitionTparams(tparams0)
	lenvs := xarT12LenTparams(form, tparamsAll)
	tparams := xarT12StripLenTps(tparamsAll, lenvs, nil)
	rawPs := alHead(alTail(alTail(form)))
	params := xarAppendFast(
		xarT15ErlWhereParams(alHead(alTail(form))),
		func() any { if alTruthy(xarProperListP(rawPs)) { return rawPs }; return nil }(),
	)
	rest := alTail(alTail(alTail(form)))
	kw := xarErlEnvKw(env0)
	cm := xarErlEnvCurmod(env0)
	fnName := xarErlFlatFnName(rawFn, cm, kw, stbl)
	modCtx := xarEnvToModCtx(xarEnvWithMod(xarEnvEmpty("py"), cm, xarErlEnvAliases(env0), xarErlEnvUnqual(env0)))
	tpset := xarT12TpsetWithLens(
		func() any { if (tparams == nil) { return nil }; return xarTparamStrsToSet(tparams, map[any]any{}) }(),
		lenvs,
	)
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	stblTp := xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(form) }; return "" }()
	hasRet, rawRet, hasCap, capSpec, reqs0, ens0, decs, body := xarSplitDefunPartsEv(rest, evset)
	retTyExpr, hasRpred, rpred := func() any { if alTruthy(hasRet) { return xarSplitRetRefinementTp(rawRet, stblTp, tpset, modCtx) }; return alValues(nil, nil, nil) }()
	fnEnv0 := xarErlEnvMake(
		map[any]any{},
		map[any]any{},
		kw,
		cm,
		xarErlEnvAliases(env0),
		xarErlEnvUnqual(env0),
		xarErlEnvFuns(env0),
		xarErlEnvVars(env0),
	)
	pnames, ptypes, paramReqs, uniqPs, env1 := xarErlBindParamsEx(params, isMacro, fnEnv0, stblTp, nil, nil, nil, nil)
	reqs := xarAppendFast(paramReqs, reqs0)
	ens := func() any { if alTruthy(hasRpred) { return alCons(rpred, ens0) }; return ens0 }()
	retTy := func() any { if alTruthy(hasRet) { return xarErlRenderType(retTyExpr, env1, stblTp, tpset) }; return nil }()
	uniqAll := func() any { if (alTruthy(hasRet) && alTruthy(xarTyIsUniqueP(retTyExpr))) { return xarAppendFast(uniqPs, []any{alCat("-> ", alStr(retTyExpr))}) }; return uniqPs }()
	specCmt := func() any { if (alTruthy(hasRet) || alTruthy(xarErlHasAnyTypeP(ptypes))) { return alCat("% -spec ", fnName, "(", xarErlFmtSpecParams(ptypes, nil), ") -> ", func() any { if alTruthy(hasRet) { return retTy }; return "any()" }(), ".\n") }; return "" }()
	bounds := xarTparamBounds(tparams, xarHdrConstraints(alHead(alTail(form))), nil)
	benv := []any{map[any]any{}, map[any]any{}, kw, cm, xarErlEnvAliases(env0), xarErlEnvUnqual(env0)}
	reqCmt := alCat(func() any {
		if alTruthy(xarAnyBoundsP(bounds)) {
			return alCat("% requires: ", xarSanitizeComment(
				xarBoundsNoteIn(xarPascalTparams(tparams, kw, nil), bounds, benv, stbl, kw, "py", nil),
				nil,
			), "\n")
		} else {
			return ""
		}
	}(), xarT15ErlWhereComment(alHead(alTail(form)), env1, stblTp))
	locCmt := func() any {
		if alTruthy(isMacro) {
			return "% @macro\n"
		} else if alTruthy(isLocal) {
			return "% local\n"
		} else {
			return ""
		}
	}()
	capS := func() any {
		if alTruthy(hasCap) {
			return xarFmtCapSpec(capSpec)
		} else if (!(evars == nil)) {
			return stringJoin(evars, " ")
		} else {
			return nil
		}
	}()
	capCmt := func() any { if (capS == nil) { return "" }; return alCat("% !caps: ", xarSanitizeComment(capS, nil), "\n") }()
	uniqCmt := func() any { if (uniqAll == nil) { return "" }; return alCat("% !unique: ", xarSanitizeComment(stringJoin(uniqAll, ", "), nil), "\n") }()
	borCmt := xarT21BorComment(params, pnames, "% &borrow: ")
	decS := xarErlRenderDecreases(decs, env1, stblTp, nil)
	reqLines, u1 := xarErlRenderAsserts(reqs, "requires", env1, stblTp, nil)
	env2 := xarErlEnvWithUsed(env1, u1)
	reqPfx := func() any { if (reqLines == nil) { return "" }; return alCat(stringJoin(reqLines, ",\n"), ",\n") }()
	if (ens == nil) {
		bstr, _ := xarErlRenderBody(body, env2, stblTp, true, 1)
		return alCat(ann, doc, locCmt, capCmt, uniqCmt, borCmt, reqCmt, specCmt, fnName, "(", stringJoin(pnames, ", "), ") ->\n", decS, reqPfx, "    ", bstr, ".\n\n")
	} else {
		rvar, env3 := xarErlFreshTmp("Result", env2)
		bstr, u2 := xarErlRenderBody(body, env3, stblTp, nil, 1)
		ensEnv := xarErlEnvMake(
			alPut(xarErlEnvRmap(env3), "result", rvar),
			u2,
			kw,
			cm,
			xarErlEnvAliases(env3),
			xarErlEnvUnqual(env3),
			xarErlEnvFuns(env3),
			xarErlEnvVars(env3),
		)
		ensLines, _ := xarErlRenderAsserts(ens, "ensures", ensEnv, stblTp, nil)
		return alCat(ann, doc, locCmt, capCmt, uniqCmt, borCmt, reqCmt, specCmt, fnName, "(", stringJoin(pnames, ", "), ") ->\n", decS, reqPfx, "    ", rvar, " = ", bstr, ",\n", stringJoin(ensLines, ",\n"), ",\n", "    ", rvar, ".\n\n")
	}
}

// Struct -> -record(name, {f1, f2}). + non-colliding make_/p/getter/with_ helpers
// Collect `(raw-field-str . mangled-field-atom)` pairs so getters/updaters derive names from raw
// Alien field spellings while record patterns match the mangled Erlang field atoms.
func xarErlStructFieldPairs(fields any, kw any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		fsym, _, _ := xarSplitTypedItem(alHead(fields))
		raw := alStr(fsym)
		return xarErlStructFieldPairs(alTail(fields), kw, alCons(alCons(raw, xarErlAtomIdent(raw, kw)), acc))
	}
}

// Extract the mangled Erlang field atom list from `(raw . atom)` struct field pairs.
func xarErlPairCdrs(ps any, acc any) any {
	if (ps == nil) {
		return reverse(acc)
	} else {
		return xarErlPairCdrs(alTail(ps), alCons(alTail(alHead(ps)), acc))
	}
}

// Build deduplicated Erlang constructor variable names and `field = Var` record initializer pairs from
// a struct's field atoms so distinct fields like `a-1` and `a1` never collide in the head pattern.
func xarErlStructCtorArgs(fatoms any, used any, accV any, accP any) (any, any) {
	if (fatoms == nil) {
		return reverse(accV), reverse(accP)
	} else {
		fa := alHead(fatoms)
		base := xarErlVarBase(fa)
		vn := func() any { if alHas(used, base) { return xarErlFreshVarLoop(base, 1, used) }; return base }()
		return xarErlStructCtorArgs(
			alTail(fatoms),
			alPut(used, vn, true),
			alCons(vn, accV),
			alCons(alCat(fa, " = ", vn), accP),
		)
	}
}

// Emit non-colliding per-field record getter and functional-update (`with_`) helper functions for an
// Erlang `-record`, deriving function names from raw Alien field names and threading `seen`.
func xarErlStructFieldHelpers(rname any, sraw any, curmod any, fentries any, kw any, stbl any, seen any, acc any) (any, any) {
	if (fentries == nil) {
		return bytesConcat(reverse(acc)), seen
	} else {
		fraw := alHead(alHead(fentries))
		fa := alTail(alHead(fentries))
		gfn := xarErlFlatFnName(alCat(sraw, "-", fraw), curmod, kw, stbl)
		wfn := xarErlFlatFnName(alCat(sraw, "-with-", fraw), curmod, kw, stbl)
		gkey := alCat("__def_", gfn, "/1")
		wkey := alCat("__def_", wfn, "/2")
		hasG := alHas(seen, gkey)
		gline := func() any { if alTruthy(hasG) { return "" }; return alCat(gfn, "(#", rname, "{", fa, " = Val}) -> Val.\n") }()
		seen1 := func() any { if alTruthy(hasG) { return seen }; return alPut(seen, gkey, true) }()
		hasW := alHas(seen1, wkey)
		wline := func() any { if alTruthy(hasW) { return "" }; return alCat(wfn, "(Rec, Val) -> Rec#", rname, "{", fa, " = Val}.\n") }()
		seen2 := func() any { if alTruthy(hasW) { return seen1 }; return alPut(seen1, wkey, true) }()
		return xarErlStructFieldHelpers(
			rname,
			sraw,
			curmod,
			alTail(fentries),
			kw,
			stbl,
			seen2,
			alCons(alCat(gline, wline), acc),
		)
	}
}

// Render `(struct ...)` / `(defstruct ...)` as an Erlang `-record(...)` declaration plus non-colliding
// `make_*`, `*_p`, getter, and updater helpers (giving a field named `p` priority over `s_p/1` as in Alien).
func xarErlRenderStruct(form any, env any, stbl any, doc any, annotate any) (any, any, any) {
	_, snameRaw, tparams0 := xarSplitTypeHdr(alHead(alTail(form)))
	tparams, _ := xarPartitionTparams(tparams0)
	kw := xarErlEnvKw(env)
	cm := xarErlEnvCurmod(env)
	rname := xarErlFlatFnName(snameRaw, cm, kw, stbl)
	modCtx := xarEnvToModCtx(xarEnvWithMod(xarEnvEmpty("py"), cm, xarErlEnvAliases(env), xarErlEnvUnqual(env)))
	tpset := xarTparamStrsToSet(tparams, map[any]any{})
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams0)
	fields := xarStructFieldsCtx(form, stblTp, tpset, modCtx)
	fentries := xarErlStructFieldPairs(fields, kw, nil)
	fatoms := xarErlPairCdrs(fentries, nil)
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(form) }; return "" }()
	recDecl := alCat(ann, doc, "-record(", rname, ", {", stringJoin(fatoms, ", "), "}).\n\n")
	funs := xarErlEnvFuns(env)
	nfields := xarProperListLen(fatoms)
	mkFn := xarErlFlatFnName(alCat("make-", snameRaw), cm, kw, stbl)
	pFn := xarErlFlatFnName(alCat(snameRaw, "-p"), cm, kw, stbl)
	mkKey := alCat("__def_", mkFn, "/", alStr(nfields))
	pKey := alCat("__def_", pFn, "/1")
	vargs, fpairs := xarErlStructCtorArgs(fatoms, map[any]any{}, nil, nil)
	hasMk := alHas(funs, mkKey)
	mkLine := func() any { if alTruthy(hasMk) { return "" }; return alCat(mkFn, "(", stringJoin(vargs, ", "), ") -> #", rname, "{", stringJoin(fpairs, ", "), "}.\n") }()
	seen1 := func() any { if alTruthy(hasMk) { return funs }; return alPut(funs, mkKey, true) }()
	flines, seen2 := xarErlStructFieldHelpers(rname, snameRaw, cm, fentries, kw, stbl, seen1, nil)
	hasP := alHas(seen2, pKey)
	pLine := func() any { if alTruthy(hasP) { return "" }; return alCat(pFn, "(X) -> is_record(X, ", rname, ").\n") }()
	seen3 := func() any { if alTruthy(hasP) { return seen2 }; return alPut(seen2, pKey, true) }()
	hblock := alCat(mkLine, pLine, flines)
	return recDecl, func() any { if (alLen(hblock) == 0) { return "" }; return alCat(hblock, "\n") }(), seen3
}

// Data ADT -> tagged tuple -type comment/spec
func xarErlDataVarType(v any, env any, stbl any, tpset any) any {
	kw := xarErlEnvKw(env)
	if symbolp(v) {
		return alCat("{", xarErlAdtTag(alStr(v), kw), "}")
	} else if (!pairp(v)) {
		return "any()"
	} else {
		vraw := alStr(alHead(v))
		tag := xarErlAdtTag(vraw, kw)
		ftys := xarErlDataFieldTypes(alTail(v), env, stbl, tpset, nil)
		if (ftys == nil) {
			return alCat("{", tag, "}")
		} else {
			return alCat("{", tag, ", ", stringJoin(ftys, ", "), "}")
		}
	}
}

// Render the field types of an ADT variant into Erlang Dialyzer type strings, defaulting untyped fields to `any()`.
func xarErlDataFieldTypes(fields any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(fields)) {
		return reverse(acc)
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(fields))
		return xarErlDataFieldTypes(
			alTail(fields),
			env,
			stbl,
			tpset,
			alCons(func() any { if alTruthy(hasTy) { return xarErlRenderType(ty, env, stbl, tpset) }; return "any()" }(), acc),
		)
	}
}

// Render all variants of a `(data ...)` sum type into `{tag, ...}` Erlang tagged-tuple type expressions.
func xarErlDataVariantsTypes(vs any, env any, stbl any, tpset any, acc any) any {
	if (!pairp(vs)) {
		return reverse(acc)
	} else {
		return xarErlDataVariantsTypes(
			alTail(vs),
			env,
			stbl,
			tpset,
			alCons(xarErlDataVarType(alHead(vs), env, stbl, tpset), acc),
		)
	}
}

// Convert generic type parameter names into Erlang capitalized type variables for `%% -type` comments.
func xarErlTparamsVars(tps any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		return xarErlTparamsVars(alTail(tps), alCons(xarErlTvarName(alHead(tps)), acc))
	}
}

// Render an algebraic `(data ...)` type as a `%% -type name(Params) :: {tag, ...} | ...` tagged-tuple specification comment.
func xarErlRenderData(form any, env any, stbl any, doc any, annotate any) any {
	_, tnameRaw, tparams0 := xarSplitTypeHdr(alHead(alTail(form)))
	tparams, _ := xarPartitionTparams(tparams0)
	kw := xarErlEnvKw(env)
	cm := xarErlEnvCurmod(env)
	tatom := xarErlFlatFnName(tnameRaw, cm, kw, stbl)
	tpset := xarTparamStrsToSet(tparams, map[any]any{})
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams0)
	tvars := xarErlTparamsVars(tparams, nil)
	vstrs := xarErlDataVariantsTypes(alTail(alTail(form)), env, stblTp, tpset, nil)
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(form) }; return "" }()
	rhs := func() any { if (vstrs == nil) { return "none()" }; return stringJoin(vstrs, " | ") }()
	return alCat(ann, doc, "%% -type ", tatom, "(", stringJoin(tvars, ", "), ") :: ", rhs, ".\n\n")
}

// Recognize Alien primitive/container names that translate directly to built-in Erlang Dialyzer types.
func xarErlPrimTypeP(nm any) any {
	return (alEqual(nm, "i64") ||
		alEqual(nm, "int") ||
		alEqual(nm, "fixnum") ||
		alEqual(nm, "num") ||
		alEqual(nm, "f64") ||
		alEqual(nm, "float") ||
		alEqual(nm, "bool") ||
		alEqual(nm, "boolean") ||
		alEqual(nm, "str") ||
		alEqual(nm, "string") ||
		alEqual(nm, "slice") ||
		alEqual(nm, "sym") ||
		alEqual(nm, "symbol") ||
		alEqual(nm, "pid") ||
		alEqual(nm, "any") ||
		alEqual(nm, "val") ||
		alEqual(nm, "t") ||
		alEqual(nm, "f64-vec") ||
		alEqual(nm, "f32-vec") ||
		alEqual(nm, "i64-vec") ||
		alEqual(nm, "i32-vec") ||
		alEqual(nm, "u8-vec") ||
		alEqual(nm, "list") ||
		alEqual(nm, "vec") ||
		alEqual(nm, "vector") ||
		alEqual(nm, "pvec") ||
		alEqual(nm, "map") ||
		alEqual(nm, "pair") ||
		alEqual(nm, "tuple") ||
		alEqual(nm, "future"))
}

// Return the set of built-in Erlang `name/arity` type keys that must not be redefined by user `-type` attributes.
func xarErlBuiltinTypeSet() any {
	return xarListToSet(
		[]any{
			"integer/0",
			"string/0",
			"list/0",
			"list/1",
			"map/0",
			"boolean/0",
			"term/0",
			"number/0",
			"node/0",
			"timeout/0",
			"byte/0",
			"char/0",
			"any/0",
			"none/0",
			"tuple/0",
			"atom/0",
			"float/0",
			"binary/0",
			"bitstring/0",
			"pid/0",
			"port/0",
			"reference/0",
			"function/0",
			"fun/0",
			"iolist/0",
			"iodata/0",
			"module/0",
			"mfa/0",
			"arity/0",
			"identifier/0",
			"no_return/0",
			"pos_integer/0",
			"neg_integer/0",
			"non_neg_integer/0",
			"nonempty_list/0",
			"nonempty_list/1",
			"maybe_improper_list/0",
			"maybe_improper_list/2",
			"nonempty_improper_list/2",
			"nonempty_maybe_improper_list/0",
			"nonempty_maybe_improper_list/2",
			"nonempty_string/0",
			"nonempty_binary/0",
			"nonempty_bitstring/0",
			"nil/0",
			"dynamic/0",
		},
	)
}

// Check whether a list of type parameter names contains duplicate Erlang variable spellings.
func xarErlTparamsDupP(tps any, seen any) any {
	if (tps == nil) {
		return nil
	} else {
		v := xarErlTvarName(alHead(tps))
		if alHas(seen, v) {
			return true
		} else {
			return xarErlTparamsDupP(alTail(tps), alPut(seen, v, true))
		}
	}
}

// Check whether a lowercased type parameter occurs anywhere inside a proper list of Alien type expressions.
func xarErlTvarUsedListP(tp any, xs any) any {
	if (xs == nil) {
		return nil
	} else if pairp(xs) {
		if alTruthy(xarErlTvarUsedP(tp, alHead(xs))) {
			return true
		} else {
			return xarErlTvarUsedListP(tp, alTail(xs))
		}
	} else {
		return nil
	}
}

// Check whether a lowercased type parameter is actually emitted by `xar-erl-render-type` for `ty`, matching its exact arity rules so unused Erlang `-type` params get `_`-prefixed.
func xarErlTvarUsedP(tp any, ty any) any {
	if alTruthy(xarT15RecordP(ty)) {
		return xarT15ErlRecordTvarUsedP(tp, ty)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return nil
	} else if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alEqual(nm, tp)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := alTail(ty)
		if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec") || alEqual(hn, "?")) {
			return alAnd(pairp(args), func() any { return xarErlTvarUsedP(tp, alHead(args)) })
		} else if alTruthy(xarStrEq2(hn, "map", "pair")) {
			return alOr(
				alAnd(pairp(args), func() any { return xarErlTvarUsedP(tp, alHead(args)) }),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(pairp(alTail(args)), func() any { return xarErlTvarUsedP(tp, alHead(alTail(args))) })
						},
					)
				},
			)
		} else if alTruthy(xarStrEq2(hn, "values", "tuple")) {
			return alAnd(xarProperListP(args), func() any { return xarErlTvarUsedListP(tp, args) })
		} else if alEqual(hn, "future") {
			return nil
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			return alOr(
				alAnd(
					pairp(args),
					func() any {
						return alAnd(xarProperListP(alHead(args)), func() any { return xarErlTvarUsedListP(tp, alHead(args)) })
					},
				),
				func() any {
					return alAnd(
						pairp(args),
						func() any {
							return alAnd(pairp(alTail(args)), func() any { return xarErlTvarUsedP(tp, alHead(alTail(args))) })
						},
					)
				},
			)
		} else if alEqual(hn, "struct") {
			return alAnd(
				pairp(args),
				func() any {
					return alAnd((alTail(args) == nil), func() any { return xarErlTvarUsedP(tp, alHead(args)) })
				},
			)
		} else if alEqual(hn, "or") {
			return alAnd(xarProperListP(args), func() any { return xarErlTvarUsedListP(tp, args) })
		} else if alEqual(hn, "pid") {
			return nil
		} else {
			return alAnd(xarProperListP(args), func() any { return xarErlTvarUsedListP(tp, args) })
		}
	} else {
		return nil
	}
}

// Format generic type parameters for an Erlang `-type` header, mapping bare `_` to `_V` and prefixing `_` on parameters unused in the RHS so `erlc` accepts them.
func xarErlAliasTparamsVars(tps any, ty any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		tp := alHead(tps)
		v0 := xarErlTvarName(tp)
		v := func() any { if (alTruthy(xarErlTvarUsedP(tp, ty)) || ((alLen(v0) > 0) && (alAt(v0, 0) == 95))) { return v0 }; return alCat("_", v0) }()
		return xarErlAliasTparamsVars(alTail(tps), ty, alCons(v, acc))
	}
}

// Validate that every type expression in a list is safe to emit inside a real Erlang `-type` attribute.
func xarErlTypeSafeListP(xs any, env any, stbl any, tpset any, safeSet any) any {
	if (xs == nil) {
		return true
	} else if pairp(xs) {
		if alTruthy(xarErlTypeSafeP(alHead(xs), env, stbl, tpset, safeSet)) {
			return xarErlTypeSafeListP(alTail(xs), env, stbl, tpset, safeSet)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Check whether an Alien type expression references only built-in Erlang types, scoped type vars, and declared safe `-type` aliases.
func xarErlTypeSafeP(ty any, env any, stbl any, tpset any, safeSet any) any {
	if alTruthy(xarT15RecordP(ty)) {
		return xarT15ErlRecordSafeP(ty, env, stbl, tpset, safeSet)
	} else if alTruthy(xarT18bDynTypeP(ty)) {
		return true
	} else if alTruthy(xarT15ProjectionTrait(ty, stbl)) {
		return true
	} else if symbolp(ty) {
		isb, nm := xarStripBang(stringDowncase(alStr(ty)))
		rawSym := func() any { if alTruthy(isb) { return alSub(alStr(ty), 1, alLen(alStr(ty))) }; return alStr(ty) }()
		if ((!(tpset == nil)) && alHas(tpset, nm)) {
			return true
		} else if alTruthy(xarErlPrimTypeP(nm)) {
			return true
		} else {
			tatom, isRem := xarErlResolveTypeAtom(rawSym, env, stbl)
			return ((!alTruthy(isRem)) && alHas(safeSet, alCat(tatom, "/0")))
		}
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		isb, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		args := alTail(ty)
		rawHd := func() any { if alTruthy(isb) { return alSub(alStr(alHead(ty)), 1, alLen(alStr(alHead(ty)))) }; return alStr(alHead(ty)) }()
		if (alEqual(hn, "list") || alEqual(hn, "vec") || alEqual(hn, "pvec") || alEqual(hn, "?")) {
			if pairp(args) {
				return xarErlTypeSafeP(alHead(args), env, stbl, tpset, safeSet)
			} else {
				return true
			}
		} else if alTruthy(xarStrEq2(hn, "map", "pair")) {
			return alAnd(
				func() any { if pairp(args) { return xarErlTypeSafeP(alHead(args), env, stbl, tpset, safeSet) }; return true }(),
				func() any {
					return func() any { if (pairp(args) && pairp(alTail(args))) { return xarErlTypeSafeP(alHead(alTail(args)), env, stbl, tpset, safeSet) }; return true }()
				},
			)
		} else if alTruthy(xarStrEq2(hn, "values", "tuple")) {
			return alAnd(
				xarProperListP(args),
				func() any {
					return xarErlTypeSafeListP(args, env, stbl, tpset, safeSet)
				},
			)
		} else if alEqual(hn, "future") {
			return true
		} else if alTruthy(xarStrEq2(hn, "fn", "function")) {
			return alAnd(
				func() any { if (pairp(args) && alTruthy(xarProperListP(alHead(args)))) { return xarErlTypeSafeListP(alHead(args), env, stbl, tpset, safeSet) }; return true }(),
				func() any {
					return func() any { if (pairp(args) && pairp(alTail(args))) { return xarErlTypeSafeP(alHead(alTail(args)), env, stbl, tpset, safeSet) }; return true }()
				},
			)
		} else if alEqual(hn, "struct") {
			if (pairp(args) && (alTail(args) == nil)) {
				return xarErlTypeSafeP(alHead(args), env, stbl, tpset, safeSet)
			} else {
				return true
			}
		} else if alEqual(hn, "or") {
			return alAnd(
				xarProperListP(args),
				func() any {
					return xarErlTypeSafeListP(args, env, stbl, tpset, safeSet)
				},
			)
		} else if alEqual(hn, "pid") {
			return true
		} else if alTruthy(xarPrimVecHeadP(hn)) {
			return (xarPrimVecLen(args) >= 0)
		} else {
			tatom, isRem := xarErlResolveTypeAtom(rawHd, env, stbl)
			vargs := xarStripEffTypeArgs(args, stringDowncase(alStr(alHead(ty))), stbl, xarEnvToModCtx(env))
			n := xarProperListLen(vargs)
			return alAnd(
				(!alTruthy(isRem)),
				func() any {
					return alAnd(
						(n >= 0),
						func() any {
							return alAnd(
								alHas(safeSet, alCat(tatom, "/", alStr(n))),
								func() any {
									return xarErlTypeSafeListP(vargs, env, stbl, tpset, safeSet)
								},
							)
						},
					)
				},
			)
		}
	} else {
		return true
	}
}

// Collect all `(type ...)` alias declarations across top-level and module forms, skipping duplicates and built-in Erlang type keys.
func xarErlCollectTypeAliasesLoop(forms any, env any, stbl any, posPfx any, idx any, builtins any, seen any, acc any) (any, any) {
	if (forms == nil) {
		return reverse(acc), seen
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		nidx := alWrap((idx + 1))
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			if alEqual(hn, "import") {
				return xarErlCollectTypeAliasesLoop(
					rem,
					xarErlEnvApplyImport(env, f, stbl),
					stbl,
					posPfx,
					nidx,
					builtins,
					seen,
					acc,
				)
			} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mlow := stringDowncase(alStr(alHead(alTail(f))))
				cpfx := func() any { if alEqual(posPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return alCat(posPfx, alStr(idx), ":") }()
				menv := xarErlEnvWithMod(env, mlow, map[any]any{}, map[any]any{})
				subEntries, seen1 := xarErlCollectTypeAliasesLoop(alTail(alTail(f)), menv, stbl, cpfx, 0, builtins, seen, nil)
				return xarErlCollectTypeAliasesLoop(
					rem,
					env,
					stbl,
					posPfx,
					nidx,
					builtins,
					seen1,
					xarRevAppend(subEntries, acc),
				)
			} else if ((alEqual(hn, "type") || alEqual(hn, "newtype")) &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				_, traw, tparams0 := xarSplitTypeHdr(alHead(alTail(f)))
				tparams, _ := xarPartitionTparams(tparams0)
				kw := xarErlEnvKw(env)
				cm := xarErlEnvCurmod(env)
				tatom := xarErlFlatFnName(traw, cm, kw, stbl)
				arity := xarProperListLen(tparams)
				taKey := alCat(tatom, "/", alStr(arity))
				posKey := alCat(posPfx, alStr(idx))
				dupTp := xarErlTparamsDupP(tparams, map[any]any{})
				rawTgt := alHead(alTail(alTail(f)))
				tgt := func() any {
					if alEqual(hn, "newtype") {
						bc, _ := xarT21aUnwrapBase(rawTgt, stbl, xarEnvToModCtx(env))
						return bc
					} else {
						return rawTgt
					}
				}()
				if (alTruthy(dupTp) || alHas(seen, taKey) || alHas(builtins, taKey)) {
					return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc)
				} else {
					return xarErlCollectTypeAliasesLoop(
						rem,
						env,
						stbl,
						posPfx,
						nidx,
						builtins,
						alPut(seen, taKey, true),
						alCons([]any{taKey, posKey, tparams, tgt, env, tparams0}, acc),
					)
				}
			} else {
				return xarErlCollectTypeAliasesLoop(rem, env, stbl, posPfx, nidx, builtins, seen, acc)
			}
		}
	}
}

// Run one filtering pass over collected Erlang type aliases, retaining only those whose RHS is `erlc`-safe under `safe-set`.
func xarErlFilterSafeOnce(entries any, stbl any, safeSet any, nextSet any, dropped any) (any, any) {
	if (entries == nil) {
		return nextSet, dropped
	} else {
		e := alHead(entries)
		taKey := alAt(e, 0)
		tparams := alAt(e, 2)
		target := alAt(e, 3)
		eenv := alAt(e, 4)
		tparams0 := func() any { if (alLen(e) > 5) { return alAt(e, 5) }; return tparams }()
		if (!(alHas(safeSet, taKey))) {
			return xarErlFilterSafeOnce(alTail(entries), stbl, safeSet, nextSet, dropped)
		} else {
			tpset := func() any { if (tparams == nil) { return nil }; return xarTparamStrsToSet(tparams, map[any]any{}) }()
			stblTp := xarStblWithHdrParams(stbl, tpset, tparams0)
			if alTruthy(xarErlTypeSafeP(target, eenv, stblTp, tpset, safeSet)) {
				return xarErlFilterSafeOnce(alTail(entries), stbl, safeSet, alPut(nextSet, taKey, true), dropped)
			} else {
				return xarErlFilterSafeOnce(alTail(entries), stbl, safeSet, nextSet, true)
			}
		}
	}
}

// Compute the greatest fixed point of mutually `erlc`-safe Erlang `-type` aliases.
func xarErlComputeSafeTypes(entries any, stbl any, safeSet any) any {
	nextSet, dropped := xarErlFilterSafeOnce(entries, stbl, safeSet, map[any]any{}, nil)
	if alTruthy(dropped) {
		return xarErlComputeSafeTypes(entries, stbl, nextSet)
	} else {
		return nextSet
	}
}

// Extract positional keys and ordered `atom/arity` export entries for all `erlc`-safe Erlang type aliases.
func xarErlFinalizeSafeTypes(entries any, safeSet any, safePos any, expAcc any) (any, any) {
	if (entries == nil) {
		return safePos, reverse(expAcc)
	} else {
		e := alHead(entries)
		taKey := alAt(e, 0)
		posKey := alAt(e, 1)
		if alHas(safeSet, taKey) {
			return xarErlFinalizeSafeTypes(
				alTail(entries),
				safeSet,
				alPut(safePos, posKey, true),
				alCons(taKey, expAcc),
			)
		} else {
			return xarErlFinalizeSafeTypes(alTail(entries), safeSet, safePos, expAcc)
		}
	}
}

// Render a `(type Alias Target)` or `(type (Alias tp1 ...) Target)` form as a real Erlang `-type` attribute when `erlc`-safe, or a `%% -type` comment otherwise.
func xarErlRenderTypeAlias(form any, env any, stbl any, doc any, annotate any, posKey any) any {
	_, tnameRaw, tparams0 := xarSplitTypeHdr(alHead(alTail(form)))
	tparams, _ := xarPartitionTparams(tparams0)
	targetTy := alHead(alTail(alTail(form)))
	kw := xarErlEnvKw(env)
	cm := xarErlEnvCurmod(env)
	tatom := xarErlFlatFnName(tnameRaw, cm, kw, stbl)
	tpset := func() any { if (tparams == nil) { return nil }; return xarTparamStrsToSet(tparams, map[any]any{}) }()
	stblTp := xarStblWithHdrParams(stbl, tpset, tparams0)
	tvars := xarErlAliasTparamsVars(tparams, targetTy, nil)
	rhs := xarErlRenderType(targetTy, env, stblTp, tpset)
	ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(form) }; return "" }()
	note := func() any { if alTruthy(xarT12RefineP(targetTy, stbl, xarEnvToModCtx(env))) { return alCat("% ", xarT12RefineNote(targetTy), "\n") }; return "" }()
	spos := func() any { if (stbl == nil) { return nil }; return alGet(stbl, "__erl_safe_pos") }()
	pfx := func() any { if ((!(spos == nil)) && alHas(spos, posKey)) { return "-type " }; return "%% -type " }()
	return alCat(ann, doc, note, pfx, tatom, "(", stringJoin(tvars, ", "), ") :: ", rhs, ".\n\n")
}

// Apply (import ...) to Erlang env
func xarErlEnvApplyImport(env any, f any, stbl any) any {
	if (!(pairp(alTail(f)) && symbolp(alHead(alTail(f))))) {
		return env
	} else {
		tm := stringDowncase(alStr(alHead(alTail(f))))
		hasAl, alias, hasOn, onlys := xarParseImportOpts(alTail(alTail(f)), nil, nil, nil, nil)
		apfx := func() any { if alTruthy(hasAl) { return stringDowncase(alStr(alias)) }; return tm }()
		al1 := alPut(xarErlEnvAliases(env), apfx, tm)
		uq0 := xarErlEnvUnqual(env)
		uq1 := func() any {
			if (alTruthy(hasOn) && alTruthy(xarProperListP(onlys))) {
				return xarEnvAddOnly(uq0, tm, onlys)
			} else if alTruthy(hasAl) {
				return uq0
			} else {
				expAll := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exp_all_", tm)) }()
				exps := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_exps_", tm)) }()
				if ((!alTruthy(expAll)) && (!(exps == nil))) {
					return xarEnvAddKeys(uq0, tm, mapKeys(exps))
				} else {
					defs := func() any { if (stbl == nil) { return nil }; return alGet(stbl, alCat("__mod_defs_", tm)) }()
					if (defs == nil) {
						return uq0
					} else {
						return xarEnvAddKeys(uq0, tm, mapKeys(defs))
					}
				}
			}
		}()
		return xarErlEnvWithMod(env, xarErlEnvCurmod(env), al1, uq1)
	}
}

// Top-level walk collecting records, type specs, functions, and stray expressions with positional docblocks and recursive `pos-pfx` keys.
func xarErlRenderFormsLoop(forms any, env any, stbl any, docs any, docPfx any, posPfx any, idx any, annotate any, recAcc any, typeAcc any, fnAcc any, topAcc any) (any, any, any, any) {
	if (forms == nil) {
		return recAcc, typeAcc, fnAcc, topAcc
	} else {
		f := alHead(forms)
		rem := alTail(forms)
		nidx := alWrap((idx + 1))
		if (!(pairp(f) && symbolp(alHead(f)))) {
			return xarErlRenderFormsLoop(
				rem,
				env,
				stbl,
				docs,
				docPfx,
				posPfx,
				nidx,
				annotate,
				recAcc,
				typeAcc,
				fnAcc,
				alCons(f, topAcc),
			)
		} else {
			hn := alStr(alHead(f))
			flen := xarProperListLen(f)
			doc := xarRenderDocblockFor(f, docs, docPfx, idx, "erl")
			if ((flen >= 3) &&
				(((alEqual(hn, "def") ||
							alEqual(hn, "defun") ||
							alEqual(hn, "def-") ||
							alEqual(hn, "defun-local")) &&
						alTruthy(xarFnHdrP(alHead(alTail(f))))) ||
					(alEqual(hn, "defmacro") && symbolp(alHead(alTail(f)))))) {
				code := xarErlRenderDefun(
					f,
					xarStrEq2(hn, "def-", "defun-local"),
					alEqual(hn, "defmacro"),
					env,
					stbl,
					doc,
					annotate,
				)
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					alCons(code, fnAcc),
					topAcc,
				)
			} else if (alTruthy(xarStrEq2(hn, "struct", "defstruct")) &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				rdecl, hcode, funs2 := xarErlRenderStruct(f, env, stbl, doc, annotate)
				env2 := xarErlEnvMake(
					xarErlEnvRmap(env),
					xarErlEnvUsed(env),
					xarErlEnvKw(env),
					xarErlEnvCurmod(env),
					xarErlEnvAliases(env),
					xarErlEnvUnqual(env),
					funs2,
					xarErlEnvVars(env),
				)
				return xarErlRenderFormsLoop(
					rem,
					env2,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					alCons(rdecl, recAcc),
					typeAcc,
					func() any { if (alLen(hcode) == 0) { return fnAcc }; return alCons(hcode, fnAcc) }(),
					topAcc,
				)
			} else if (alEqual(hn, "data") &&
				(flen >= 2) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				tdecl := xarErlRenderData(f, env, stbl, doc, annotate)
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					alCons(tdecl, typeAcc),
					fnAcc,
					topAcc,
				)
			} else if (alEqual(hn, "type") &&
				(flen >= 3) &&
				(symbolp(alHead(alTail(f))) || (pairp(alHead(alTail(f))) && symbolp(alHead(alHead(alTail(f))))))) {
				tdecl := xarErlRenderTypeAlias(f, env, stbl, doc, annotate, alCat(posPfx, alStr(idx)))
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					alCons(tdecl, typeAcc),
					fnAcc,
					topAcc,
				)
			} else if alTruthy(xarT21aNewtypeFormP(f)) {
				tdecl := xarT21aRenderErlDecl(f, env, stbl, doc, annotate, alCat(posPfx, alStr(idx)))
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					alCons(tdecl, typeAcc),
					fnAcc,
					topAcc,
				)
			} else if (alEqual(hn, "defvar") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				raw := alStr(alHead(alTail(f)))
				kw := xarErlEnvKw(env)
				cm := xarErlEnvCurmod(env)
				vfn := xarErlFlatFnName(raw, cm, kw, stbl)
				init := func() any { if (flen >= 3) { return alHead(alTail(alTail(f))) }; return nil }()
				ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(f) }; return "" }()
				istr, _ := xarErlExpr(init, env, stbl, true, 1)
				code := alCat(ann, vfn, "() ->\n    ", istr, ".\n\n")
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					alCons(code, fnAcc),
					topAcc,
				)
			} else if alTruthy(xarTraitFormP(f)) {
				tdecl := xarErlRenderTrait(f, env, stbl, doc, annotate)
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					alCons(tdecl, typeAcc),
					fnAcc,
					topAcc,
				)
			} else if alTruthy(xarImplFormP(f)) {
				code := xarErlRenderImpl(f, env, stbl, doc, annotate)
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					alCons(code, fnAcc),
					topAcc,
				)
			} else if alEqual(hn, "export") {
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					fnAcc,
					topAcc,
				)
			} else if alEqual(hn, "extern-c") {
				code := alCat(doc, xarRenderExternC(f, xarEnvEmptyS("erl", stbl), "erl"))
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					alCons(code, fnAcc),
					topAcc,
				)
			} else if alEqual(hn, "export-c") {
				code := alCat(doc, xarRenderExportC(f, xarEnvEmptyS("erl", stbl), "erl"))
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					alCons(code, fnAcc),
					topAcc,
				)
			} else if alEqual(hn, "import") {
				env2 := xarErlEnvApplyImport(env, f, stbl)
				return xarErlRenderFormsLoop(
					rem,
					env2,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					fnAcc,
					topAcc,
				)
			} else if (alEqual(hn, "module") && (flen >= 2) && symbolp(alHead(alTail(f)))) {
				mraw := alStr(alHead(alTail(f)))
				mlow := stringDowncase(mraw)
				cpfx := func() any { if alEqual(docPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return "" }()
				pcpfx := func() any { if alEqual(posPfx, "t:") { return alCat("m:", alStr(idx), ":") }; return alCat(posPfx, alStr(idx), ":") }()
				mhdr := alCat(doc, "% module ", xarSanitizeComment(mraw, nil), "\n\n")
				menv := xarErlEnvWithMod(env, mlow, map[any]any{}, map[any]any{})
				r1, t1, f1, top1 := xarErlRenderFormsLoop(
	alTail(alTail(f)),
	menv,
	stbl,
	docs,
	cpfx,
	pcpfx,
	0,
	annotate,
	recAcc,
	typeAcc,
	alCons(mhdr, fnAcc),
	topAcc,
)
				return xarErlRenderFormsLoop(rem, env, stbl, docs, docPfx, posPfx, nidx, annotate, r1, t1, f1, top1)
			} else {
				return xarErlRenderFormsLoop(
					rem,
					env,
					stbl,
					docs,
					docPfx,
					posPfx,
					nidx,
					annotate,
					recAcc,
					typeAcc,
					fnAcc,
					alCons(f, topAcc),
				)
			}
		}
	}
}

// Scan rendered Erlang code for referenced `al_*` helpers and close transitive helper dependencies (`al_assert` -> `al_truthy`, `al_f64` -> `al_int`).
func xarErlHelpersUsed(body any) any {
	u0 := xarListToSet(xarHelpersUsedLoop(xarErlHelperNames(), body, nil))
	u1 := func() any { if alHas(u0, "al_assert") { return alPut(u0, "al_truthy", true) }; return u0 }()
	u2 := func() any { if alHas(u1, "al_f64") { return alPut(u1, "al_int", true) }; return u1 }()
	return u2
}

// Emit minimal Erlang definitions for only the `al_*` Alien semantics helper functions referenced in the rendered module.
func xarErlRenderHelpers(body any) any {
	used := xarErlHelpersUsed(body)
	if (mapKeys(used) == nil) {
		return ""
	} else {
		return alCat("%% Alien semantics helpers\n\n", xarCgeMPrelude(
			used,
			"al_truthy"(
				"al_truthy(nil) -> false;\n",
				"al_truthy(false) -> false;\n",
				"al_truthy(_) -> true.\n\n",
			),
			"al_assert"(
				"al_assert(Cond, Kind) ->\n",
				"    case al_truthy(Cond) of\n",
				"        true -> ok;\n",
				"        false -> erlang:error({contract_failed, Kind})\n",
				"    end.\n\n",
			),
			"al_div"(
				"al_div(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
				"    Q = A div B,\n",
				"    case (A rem B =/= 0) andalso ((A < 0) =/= (B < 0)) of\n",
				"        true -> Q - 1;\n",
				"        false -> Q\n",
				"    end;\n",
				"al_div(A, B) when is_float(A), is_float(B) ->\n",
				"    A / B.\n\n",
			),
			"al_mod"(
				"al_mod(A, B) when is_integer(A), is_integer(B), B =/= 0 ->\n",
				"    M = A rem B,\n",
				"    case (M =/= 0) andalso ((M < 0) =/= (B < 0)) of\n",
				"        true -> M + B;\n",
				"        false -> M\n",
				"    end.\n\n",
			),
			"al_wrap"(
				"al_wrap(X) when is_integer(X) ->\n",
				"    ((X + (1 bsl 60)) band ((1 bsl 61) - 1)) - (1 bsl 60).\n\n",
			),
			"al_equal"("al_equal(A, B) -> A =:= B.\n\n"),
			"al_eq"("al_eq(A, B) -> A =:= B.\n\n"),
			"al_vec"("al_vec(Xs) -> {al_vec, Xs}.\n\n"),
			"al_at"(
				"al_at(nil, _) -> nil;\n",
				"al_at({al_vec, L}, I) ->\n",
				"    Len = length(L),\n",
				"    K = case I < 0 of true -> Len + I; false -> I end,\n",
				"    lists:nth(K + 1, L);\n",
				"al_at(L, I) when is_list(L) ->\n",
				"    Len = length(L),\n",
				"    K = case I < 0 of true -> Len + I; false -> I end,\n",
				"    lists:nth(K + 1, L).\n\n",
			),
			"al_map_get_or"(
				"al_map_get_or(M, K, D) when is_map(M) ->\n",
				"    case maps:find(K, M) of\n",
				"        {ok, V} -> V;\n",
				"        error -> D\n",
				"    end;\n",
				"al_map_get_or(_, _, _) -> erlang:error(badarg).\n\n",
			),
			"al_map_fold"(
				"al_map_fold(Fn, Init, M) when is_function(Fn, 3), is_map(M) ->\n",
				"    maps:fold(fun(K, V, Acc) -> Fn(Acc, K, V) end, Init, M);\n",
				"al_map_fold(_, _, _) -> erlang:error(badarg).\n\n",
			),
			"al_vec_get_or"(
				"al_vec_get_or({al_vec, L}, I, D) when is_integer(I) ->\n",
				"    Len = length(L),\n",
				"    K = case I < 0 of true -> Len + I; false -> I end,\n",
				"    case K >= 0 andalso K < Len of\n",
				"        true -> lists:nth(K + 1, L);\n",
				"        false -> D\n",
				"    end;\n",
				"al_vec_get_or(_, _, _) -> erlang:error(badarg).\n\n",
			),
			"al_list_head_or"(
				"al_list_head_or(nil, D) -> D;\n",
				"al_list_head_or([], D) -> D;\n",
				"al_list_head_or([H | _], _) -> H;\n",
				"al_list_head_or(_, _) -> erlang:error(badarg).\n\n",
			),
			"al_try_parse_lisp"(
				"al_try_parse_lisp(S) when is_list(S) -> alien_rt:try_parse_lisp(S);\n",
				"al_try_parse_lisp(_) -> erlang:error(badarg).\n\n",
			),
			"al_put"(
				"al_put(M, K, V) when is_map(M) -> maps:put(K, V, M);\n",
				"al_put({al_vec, L}, I, V) ->\n",
				"    Len = length(L),\n",
				"    K = case I < 0 of true -> Len + I; false -> I end,\n",
				"    {Prefix, [_ | Suffix]} = lists:split(K, L),\n",
				"    {al_vec, Prefix ++ [V | Suffix]}.\n\n",
			),
			"al_len"(
				"al_len(nil) -> 0;\n",
				"al_len({al_vec, L}) -> length(L);\n",
				"al_len(M) when is_map(M) -> map_size(M);\n",
				"al_len(L) when is_list(L) -> length(L);\n",
				"al_len(B) when is_binary(B) -> byte_size(B).\n\n",
			),
			"al_sub"(
				"al_sub({al_vec, L}, I, J) -> {al_vec, lists:sublist(L, I + 1, J - I)};\n",
				"al_sub(L, I, J) when is_list(L) -> lists:sublist(L, I + 1, J - I).\n\n",
			),
			"al_nth"(
				"al_nth(I, L) when is_list(L), I >= 0 ->\n",
				"    case I < length(L) of\n",
				"        true -> lists:nth(I + 1, L);\n",
				"        false -> nil\n",
				"    end;\n",
				"al_nth(_, _) -> nil.\n\n",
			),
			"al_cons"("al_cons(H, nil) -> [H];\n", "al_cons(H, T) -> [H | T].\n\n"),
			"al_car"("al_car([H | _]) -> H;\n", "al_car(_) -> nil.\n\n"),
			"al_cdr"("al_cdr([_ | T]) -> T;\n", "al_cdr(_) -> nil.\n\n"),
			"al_str"(
				"al_str(X) when is_integer(X) -> integer_to_list(X);\n",
				"al_str(X) when is_float(X) -> float_to_list(X, [{decimals, 16}, compact]);\n",
				"al_str(X) when is_atom(X) -> atom_to_list(X);\n",
				"al_str(X) when is_list(X) -> X;\n",
				"al_str(X) -> lists:flatten(io_lib:format(\"~p\", [X])).\n\n",
			),
			"al_int"(
				"al_int(X) when is_integer(X) -> X;\n",
				"al_int(X) when is_float(X) -> trunc(X);\n",
				"al_int(S) when is_list(S) ->\n",
				"    case string:to_integer(string:trim(S, leading)) of\n",
				"        {N, _} when is_integer(N) -> N;\n",
				"        _ -> 0\n",
				"    end.\n\n",
			),
			"al_f64"(
				"al_f64(X) when is_float(X) -> X;\n",
				"al_f64(X) when is_integer(X) ->\n",
				"    try float(X)\n",
				"    catch\n",
				"        error:badarg -> case X < 0 of true -> al_neg_inf; false -> al_inf end;\n",
				"        error:badarith -> case X < 0 of true -> al_neg_inf; false -> al_inf end\n",
				"    end;\n",
				"al_f64(S) when is_list(S) ->\n",
				"    case string:to_float(S) of\n",
				"        {F, _} when is_float(F) -> F;\n",
				"        _ -> al_f64(al_int(S))\n",
				"    end.\n\n",
			),
			"al_f64_trunc"(
				"al_f64_trunc(X) when X == 0.0 -> X;\n",
				"al_f64_trunc(X) when X < 0.0 -> math:ceil(X);\n",
				"al_f64_trunc(X) -> math:floor(X).\n\n",
			),
			"al_sym"(
				"al_sym(S) when is_list(S) -> list_to_atom(S);\n",
				"al_sym(A) when is_atom(A) -> A.\n\n",
			),
			"al_vec_sum"(
				"al_vec_sum({al_vec, L}) -> lists:sum(L);\n",
				"al_vec_sum(L) when is_list(L) -> lists:sum(L).\n\n",
			),
			"al_apply"("al_apply(F, Args) when is_function(F) -> erlang:apply(F, Args).\n\n"),
			"al_future"(
				"al_future(Thunk) ->\n",
				"    Ref = make_ref(),\n",
				"    Parent = self(),\n",
				"    spawn(fun() -> Parent ! {Ref, Thunk()} end),\n",
				"    {al_future, Ref}.\n\n",
			),
			"al_force"("al_force({al_future, Ref}) ->\n", "    receive {Ref, Val} -> Val end.\n\n"),
			"al_try"(
				"al_try(Thunk) ->\n",
				"    try {al_vec, [ok, Thunk()]}\n",
				"    catch _:Reason -> {al_vec, [err, Reason]}\n",
				"    end.\n\n",
			),
			"al_while"(
				"al_while(Cond, Body) ->\n",
				"    case Cond() of\n",
				"        true -> Body(), al_while(Cond, Body);\n",
				"        false -> nil\n",
				"    end.\n\n",
			),
			"al_pairp"("al_pairp([_ | _]) -> true;\n", "al_pairp(_) -> false.\n\n"),
			"al_null"("al_null(nil) -> true;\n", "al_null([]) -> true;\n", "al_null(_) -> false.\n\n"),
			"al_vecp"("al_vecp({al_vec, _}) -> true;\n", "al_vecp(_) -> false.\n\n"),
			"al_futurep"("al_futurep({al_future, _}) -> true;\n", "al_futurep(_) -> false.\n\n"),
		))
	}
}

// Render the parameter types of a trait method header for an Erlang callback comment.
func xarErlTraitPtys(params any, env any, stbl any, tpset any, acc XarStrlist) string {
	if (!pairp(params)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		return xarErlTraitPtys(
			alTail(params),
			env,
			stbl,
			tpset,
			alCons(func() any { if alTruthy(hasTy) { return xarErlRenderType(ty, env, stbl, tpset) }; return "any()" }(), acc),
		)
	}
}

// Emit one `-callback` comment per trait method, the Erlang reading of the contract each impl meets.
func xarErlTraitCallbacks(ms any, env any, stbl any, kw any, tpset any, acc XarStrlist) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		return xarErlTraitCallbacks(
			alTail(ms),
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("% -callback ", xarErlFlatFnName(mraw, xarErlEnvCurmod(env), kw, stbl), "(", xarErlTraitPtys(params, env, stbl, tpset, nil), ") -> ", func() any { if alTruthy(hasRet) { return xarErlRenderType(ret, env, stbl, tpset) }; return "any()" }(), ".\n"), acc),
		)
	}
}

// Render a Wave-T9C trait in Erlang: a commented callback block with supertrait and default notes,
// since the dispatch itself is resolved before any Erlang code exists.
func xarErlRenderTrait(f any, env any, stbl any, doc any, annotate any) any {
	if alTruthy(xarT15TraitP(f)) {
		return xarT15ErlRenderTrait(f, env, stbl, doc, annotate)
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarErlEnvKw(env)
		cm := xarErlEnvCurmod(env)
		tkey := xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl)
		tbase := alMapGetOr(stbl, alCat("__trait_pascal_", tkey), xarTraitKeyBase(tkey, stbl))
		tname := func() any { if ((!(cm == nil)) && (!(alTruthy(xarErlIsSingleModP(cm, stbl))))) { return alCat(xarErlModAtom(cm, kw), "__", tbase) }; return tbase }()
		tpset := func() any { if alEqual(tyvar, "") { return nil }; return xarTparamStrsToSet([]any{tyvar}, map[any]any{}) }()
		stblTp := xarStblWithTpset(stbl, tpset)
		ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(f) }; return "" }()
		return alCat(doc, ann, "% ", xarSanitizeComment(xarTraitNote(tname), nil), "\n", xarT18bTraitEffComment(f, "% "), xarErlTraitSupersNote(f, tname, stbl), xarErlTraitCallbacks(xarTraitMethods(f), env, stblTp, kw, tpset, nil), xarErlTraitDefaultsNote(f, kw, stbl), "\n")
	}
}

// Comment recording a trait's supertraits: every impl of the trait also implements each of them.
func xarErlTraitSupersNote(f any, tname string, stbl any) string {
	sups := xarMapList(
		xarTraitSuperRaws(f),
		func(r any) any {
			return alMapGetOr(stbl, alCat("__trait_pascal_", stringDowncase(r)), r)
		},
	)
	if (sups == nil) {
		return ""
	} else {
		return alCat("% Supertraits: ", stringJoin(sups, ", "), " (every ", tname, " impl also implements each).\n")
	}
}

// Comment marking a trait's default methods as optional callbacks and naming the shared default
// function an impl that omits one falls back to.
func xarErlTraitDefaultsNote(f any, kw any, stbl any) string {
	ds := xarTraitDefaults(f)
	if (ds == nil) {
		return ""
	} else {
		traw, _ := xarTraitHdr(f)
		tlow := stringDowncase(traw)
		arity := func(d any) any {
			return alStr(xarProperListLen(xarStripRestMarker(alHead(alTail(alTail(d))), nil)))
		}
		opts := xarMapList(
			ds,
			func(d any) any {
				return alCat(xarErlFlatFnName(alStr(alHead(alTail(d))), nil, kw, stbl), "/", arity(d))
			},
		)
		dfl := xarMapList(
			ds,
			func(d any) any {
				return alCat(xarErlFlatFnName(
					alStr(xarTraitDefaultRef(f, stringDowncase(alStr(alHead(alTail(d)))))),
					nil,
					kw,
					stbl,
				), "/", arity(d))
			},
		)
		return alCat("% -optional_callbacks([", stringJoin(opts, ", "), "]).\n", "% Defaults: an impl omitting a method falls back to ", stringJoin(dfl, ", "), ".\n")
	}
}

// Append an Erlang first-element guard on `{al_vec, L}` containers so `(vec i64 4)` and
// `(f64-vec 4)` stay disjoint regardless of impl declaration order.
func xarErlVecElemGuard(base string, vn string, elem string) string {
	if alEqual(elem, "f64") {
		return alCat(base, ", (element(2, ", vn, ") =:= [] orelse is_float(hd(element(2, ", vn, "))))")
	} else if alEqual(elem, "i64") {
		return alCat(base, ", (element(2, ", vn, ") =:= [] orelse is_integer(hd(element(2, ", vn, "))))")
	} else if alEqual(elem, "bool") {
		return alCat(base, ", (element(2, ", vn, ") =:= [] orelse is_boolean(hd(element(2, ", vn, "))) orelse hd(element(2, ", vn, ")) =:= nil)")
	} else if alEqual(elem, "str") {
		return alCat(base, ", (element(2, ", vn, ") =:= [] orelse is_list(hd(element(2, ", vn, "))))")
	} else {
		return base
	}
}

// Resolve a concrete impl type head label (`point`, `color`, `m/color`) to its canonical struct or
// ADT key in `stbl` using Erlang's module scope, aliases, and unqualified imports.
func xarErlImplResolveTkey(tlab string, env any, stbl any) any {
	if ((stbl == nil) || (alLen(tlab) == 0)) {
		return nil
	} else {
		n := alLen(tlab)
		sl := xarLastSlashLoop(tlab, 0, n, -1)
		if ((sl > 0) && (alWrap((sl + 1)) < n)) {
			pfx := stringDowncase(alSub(tlab, 0, sl))
			meml := stringDowncase(alSub(tlab, alWrap((sl + 1)), n))
			al := func() any { if (env == nil) { return nil }; return xarErlEnvAliases(env) }()
			tm := func() any { if (al == nil) { return pfx }; return alMapGetOr(al, pfx, pfx) }()
			qk := alCat(tm, "/", meml)
			if (alHas(stbl, alCat("__is_struct_", qk)) || alHas(stbl, alCat("__adt_vraws_", qk))) {
				return qk
			} else {
				return nil
			}
		} else {
			cm := func() any { if (env == nil) { return nil }; return xarErlEnvCurmod(env) }()
			uq := func() any { if (env == nil) { return nil }; return xarErlEnvUnqual(env) }()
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

// Build `element(1, X) =:= <tag>` disjuncts for every variant of an Erlang ADT tuple guard.
func xarErlAdtTagChecks(vraws any, vn string, kw any, acc any) any {
	if (!pairp(vraws)) {
		return reverse(acc)
	} else {
		tag := xarErlAdtTag(alHead(vraws), kw)
		return xarErlAdtTagChecks(alTail(vraws), vn, kw, alCons(alCat("element(1, ", vn, ") =:= ", tag), acc))
	}
}

// Compute the Erlang record atom for a resolved struct key (`point` or `m/point`).
func xarErlStructKeyAtom(tkey string, kw any, stbl any) string {
	sl := xarLastSlashLoop(tkey, 0, alLen(tkey), -1)
	if ((sl > 0) &&
		(alWrap((sl + 1)) < alLen(tkey)) &&
		alTruthy(xarModHasTypeP(alSub(tkey, 0, sl), alSub(tkey, alWrap((sl + 1)), alLen(tkey)), stbl))) {
		return xarErlFlatFnName(alSub(tkey, alWrap((sl + 1)), alLen(tkey)), alSub(tkey, 0, sl), kw, stbl)
	} else {
		return xarErlFlatFnName(tkey, nil, kw, stbl)
	}
}

// Erlang guard testing one impl's concrete type (including primitives, nil-inclusive booleans,
// non-boolean symbols, structs, ADTs, `{al_vec, L}` vectors, and length-indexed vectors), or `""`
// when the type has no cheap guard and becomes the catch-all.
func xarErlTypeGuard(ty any, vn string, env any, stbl any) string {
	tlab := xarTyHeadLabel(ty)
	vlen := xarTySizedLen(ty)
	elem := xarTyElemHead(ty)
	kw := func() any { if (env == nil) { return nil }; return xarErlEnvKw(env) }()
	tkey := xarErlImplResolveTkey(tlab, env, stbl)
	vraws := func() any { if (tkey == nil) { return nil }; return alGet(stbl, alCat("__adt_vraws_", tkey)) }()
	isStruct := ((!(tkey == nil)) && alHas(stbl, alCat("__is_struct_", tkey)))
	if alTruthy(xarStrEq2(tlab, "i64", "int")) {
		return alCat("is_integer(", vn, ")")
	} else if alTruthy(xarStrEq2(tlab, "num", "number")) {
		return alCat("is_number(", vn, ")")
	} else if alEqual(tlab, "f64") {
		return alCat("is_float(", vn, ")")
	} else if alEqual(tlab, "bool") {
		return alCat("(is_boolean(", vn, ") orelse ", vn, " =:= nil)")
	} else if (alEqual(tlab, "f64-vec") || alEqual(tlab, "f32-vec")) {
		base := alCat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))")
		lchk := func() any { if (vlen >= 0) { return alCat(", length(element(2, ", vn, ")) =:= ", alStr(vlen)) }; return "" }()
		return xarErlVecElemGuard(alCat(base, lchk), vn, "f64")
	} else if (alEqual(tlab, "i64-vec") || alEqual(tlab, "i32-vec") || alEqual(tlab, "u8-vec")) {
		base := alCat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))")
		lchk := func() any { if (vlen >= 0) { return alCat(", length(element(2, ", vn, ")) =:= ", alStr(vlen)) }; return "" }()
		return xarErlVecElemGuard(alCat(base, lchk), vn, "i64")
	} else if (alEqual(tlab, "vec") || alEqual(tlab, "pvec")) {
		base := alCat("is_tuple(", vn, "), tuple_size(", vn, ") =:= 2, element(1, ", vn, ") =:= al_vec, is_list(element(2, ", vn, "))")
		lchk := func() any { if (vlen >= 0) { return alCat(", length(element(2, ", vn, ")) =:= ", alStr(vlen)) }; return "" }()
		return xarErlVecElemGuard(alCat(base, lchk), vn, elem)
	} else if (alEqual(tlab, "str") || alEqual(tlab, "list")) {
		return alCat("is_list(", vn, ")")
	} else if alEqual(tlab, "sym") {
		return alCat("is_atom(", vn, ") andalso not is_boolean(", vn, ") andalso ", vn, " =/= nil")
	} else if alEqual(tlab, "map") {
		return alCat("is_map(", vn, ")")
	} else if alTruthy(isStruct) {
		rname := xarErlStructKeyAtom(tkey, kw, stbl)
		return alCat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, element(1, ", vn, ") =:= ", rname)
	} else if (!(vraws == nil)) {
		chks := xarErlAdtTagChecks(vraws, vn, kw, nil)
		if (chks == nil) {
			return ""
		} else if (alTail(chks) == nil) {
			return alCat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, ", alHead(chks))
		} else {
			return alCat("is_tuple(", vn, "), tuple_size(", vn, ") >= 1, (", stringJoin(chks, " orelse "), ")")
		}
	} else {
		return ""
	}
}

// Split Erlang impl records into those with a guard and those without, resolving each impl's target
// type in its own module scope so the unguarded catch-all lands last.
func xarErlSplitGuarded(recs any, vn string, env any, stbl any, accG any, accU any) (any, any) {
	if (recs == nil) {
		return reverse(accG), reverse(accU)
	} else {
		rec := alHead(recs)
		ienv := xarErlEnvWithMod(env, xarImplRecMod(rec), xarImplRecAl(rec), xarImplRecUq(rec))
		_, ty := xarImplHdr(xarImplRecForm(rec))
		if (alLen(xarErlTypeGuard(ty, vn, ienv, stbl)) == 0) {
			return xarErlSplitGuarded(alTail(recs), vn, env, stbl, accG, alCons(rec, accU))
		} else {
			return xarErlSplitGuarded(alTail(recs), vn, env, stbl, alCons(rec, accG), accU)
		}
	}
}

// Order Erlang dispatch impl records: every guarded clause first (a `num` impl after the `int`/`i64`/`f64`
// impls it subsumes), then the single catch-all clause.
func xarErlOrderImpls(recs any, vn string, env any, stbl any) any {
	g, u := xarErlSplitGuarded(recs, vn, env, stbl, nil, nil)
	g2 := xarNumImplsLast(
		g,
		func(r any) any {
			_, ty := xarImplHdr(xarImplRecForm(r))
			return xarTyHeadLabel(ty)
		},
	)
	if (u == nil) {
		return g2
	} else {
		return xarAppendFast(g2, []any{alHead(u)})
	}
}

// Erlang variable names of a parameter list, the arguments a dispatch clause threads through.
func xarErlParamVars(params any, acc XarStrlist) XarStrlist {
	if (!pairp(params)) {
		return reverse(acc)
	} else {
		psym, _, _ := xarSplitTypedItem(alHead(params))
		return xarErlParamVars(alTail(params), alCons(xarErlVarBase(alStr(psym)), acc))
	}
}

// Emit the guarded clauses of an Erlang trait-method dispatcher, resolving each impl record's guard
// and helper function in that impl's own module scope.
func xarErlDispatchClauses(nm string, tkey string, mlow string, recs any, vars XarStrlist, vn string, env any, kw any, stbl any, acc XarStrlist) string {
	if (recs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		rec := alHead(recs)
		f := xarImplRecForm(rec)
		imod := xarImplRecMod(rec)
		ienv := xarErlEnvWithMod(env, imod, xarImplRecAl(rec), xarImplRecUq(rec))
		_, ty := xarImplHdr(f)
		last := (alTail(recs) == nil)
		g := func() any { if alTruthy(last) { return "" }; return xarErlTypeGuard(ty, vn, ienv, stbl) }()
		call := alCat(xarErlFlatFnName(alCat(xarImplBaseRawIn(tkey, imod, ty), "-", mlow), imod, kw, stbl), "(", stringJoin(vars, ", "), ")")
		head := alCat(nm, "(", stringJoin(vars, ", "), ")", func() any { if (alLen(g) == 0) { return "" }; return alCat(" when ", g) }(), " ->\n    ", call, func() any { if alTruthy(last) { return ".\n\n" }; return ";\n" }())
		return xarErlDispatchClauses(nm, tkey, mlow, alTail(recs), vars, vn, env, kw, stbl, alCons(head, acc))
	}
}

// Render the Erlang dispatchers of a trait's multi-impl methods under the trait's declaring module.
func xarErlTraitDispatchers(mlows any, tkey string, recs any, env any, stbl any, acc XarStrlist) string {
	if (mlows == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mlow := alHead(mlows)
		tmod := xarTraitKeyMod(tkey, stbl)
		kw := xarErlEnvKw(env)
		defs := xarFilter(
			recs,
			func(r any) any {
				return xarImplHasMemberP(xarImplRecForm(r), mlow)
			},
		)
		return xarErlTraitDispatchers(
			alTail(mlows),
			tkey,
			recs,
			env,
			stbl,
			func() any {
				if ((defs == nil) || (alTail(defs) == nil) || (!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))) {
					return acc
				} else {
					d := alHead(xarFilter(
						xarImplMembers(xarImplRecForm(alHead(defs))),
						func(m any) any {
							return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
						},
					))
					params, _, _ := xarDefSigParts(d)
					vars := xarErlParamVars(params, nil)
					didx := xarTraitDispatchIdx(mlow, xarTraitFormOf(tkey, stbl))
					vn := func() any { if ((didx < 0) || (didx >= xarProperListLen(vars))) { return "" }; return nth(didx, vars) }()
					ordered := func() any { if alEqual(vn, "") { return []any{alHead(defs)} }; return xarErlOrderImpls(defs, vn, env, stbl) }()
					return alCons(alCat("% ", xarSanitizeComment(
						alCat("Alien resolves trait method ", mlow, " statically; this view dispatches on the implementing argument."),
						nil,
					), "\n", xarErlDispatchClauses(
						xarErlFlatFnName(mlow, tmod, kw, stbl),
						tkey,
						mlow,
						ordered,
						vars,
						func() any { if alEqual(vn, "") { return func() any { if (vars == nil) { return "X" }; return alHead(vars) }() }; return vn }(),
						env,
						kw,
						stbl,
						nil,
					)), acc)
				}
			}(),
		)
	}
}

// Render every definition one impl expands to with the ordinary Erlang function renderer.
func xarErlRenderImplDefs(ds any, env any, stbl any, annotate any, acc XarStrlist) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		return xarErlRenderImplDefs(
			alTail(ds),
			env,
			stbl,
			annotate,
			alCons(xarErlRenderDefun(
				alHead(ds),
				nil,
				nil,
				env,
				stbl,
				"",
				alAnd(annotate, func() any { return (!(alTruthy(xarErlStubDefP(alHead(ds), stbl)))) }),
			), acc),
		)
	}
}

// True when an expanded impl member is a synthesized default stub (named after one of its impl's
// inherited defaults), which `--annotate` must not present as user source.
func xarErlStubDefP(d any, stbl any) bool {
	nm := stringDowncase(xarImplMemberName(d))
	return alNarrow[bool](alMapGetOr(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), alCat("__stub_def_", nm), nil))
}

// Render a Wave-T9C impl in Erlang: the per-impl functions in their own module plus, at the trait's
// last impl, the monomorphic forwarders under the trait's declaring module.
func xarErlRenderImpl(f any, env any, stbl any, doc any, annotate any) any {
	if alTruthy(xarT15ImplP(f, env, stbl)) {
		cm := xarErlEnvCurmod(env)
		tkey := xarResolveTraitKeyRaw(
			alStr(xarT15ImplTrait(f)),
			cm,
			xarErlEnvAliases(env),
			xarErlEnvUnqual(env),
			stbl,
		)
		recs := xarTraitImplRecs(tkey, stbl)
		ddisp := func() any { if alTruthy(xarImplIsLastRecP(f, cm, recs)) { return xarT18bErlDynDispatchers(tkey, recs, env, stbl) }; return "" }()
		return alCat(xarT15ErlRenderImpl(f, env, stbl, doc, annotate), ddisp)
	} else {
		traw, ty := xarImplHdr(f)
		cm := xarErlEnvCurmod(env)
		kw := xarErlEnvKw(env)
		tkey := xarResolveTraitKeyRaw(traw, cm, xarErlEnvAliases(env), xarErlEnvUnqual(env), stbl)
		tmod := xarTraitKeyMod(tkey, stbl)
		tbase := alMapGetOr(stbl, alCat("__trait_pascal_", tkey), xarTraitKeyBase(tkey, stbl))
		tname := func() any { if ((!(tmod == nil)) && (!(alTruthy(xarErlIsSingleModP(tmod, stbl))))) { return alCat(xarErlModAtom(tmod, kw), "__", tbase) }; return tbase }()
		recs := xarTraitImplRecs(tkey, stbl)
		impls := xarTraitImpls(tkey, stbl)
		isLast := xarImplIsLastRecP(f, cm, recs)
		ann := func() any { if alTruthy(annotate) { return xarErlAnnotateLine(f) }; return "" }()
		mems := xarImplRenamedMembersIn(f, tkey, cm)
		fwds := func() any { if alTruthy(isLast) { return xarTraitForwarderDefs(tkey, stbl) }; return nil }()
		fwdEnv := xarErlEnvWithMod(env, tmod, xarErlEnvAliases(env), xarErlEnvUnqual(env))
		disp := func() any {
			if alTruthy(isLast) {
				return xarErlTraitDispatchers(
					xarTraitMethodLows(xarTraitFormOf(tkey, stbl), impls),
					tkey,
					recs,
					env,
					stbl,
					nil,
				)
			} else {
				return ""
			}
		}()
		ddisp := func() any { if alTruthy(isLast) { return xarT18bErlDynDispatchers(tkey, recs, env, stbl) }; return "" }()
		return alCat(doc, ann, "% ", xarSanitizeComment(alCat("Alien impl (", tname, " ", xarTyExprLabel(ty), ")"), nil), "\n", xarErlRenderImplDefs(mems, env, stbl, annotate, nil), xarErlRenderImplDefs(fwds, fwdEnv, stbl, annotate, nil), disp, ddisp)
	}
}

// Full Erlang rendering pipeline combining the Wave-T11 preparation, prescan, injective mangling,
// single-module naming, records, functions, `al_toplevel/0`, and selective (and checked `num`) helpers.
func xarRenderErlProgramDocs(forms0 any, annotate any, cases any, docs any) (any, any, any, any, any) {
	r := func() any {
		// with-arena
		forms, info := xarT11Prepare(forms0, "erl")
		stats := xarPrescanWithCases(forms, cases)
		df := alAt(stats, 0)
		st := alAt(stats, 1)
		ef := alAt(stats, 2)
		kw := xarErlBuildMangle(forms, alAt(stats, 7))
		smod := xarErlSingleMod(forms)
		stbl0 := alPut(alAt(stats, 7), "__kw_erl", kw)
		stbl := func() any { if (smod == nil) { return stbl0 }; return alPut(stbl0, "__erl_single_mod", smod) }()
		modName := func() any { if (smod == nil) { return "alien_mod" }; return xarErlModAtom(smod, kw) }()
		eff := xarFormatEffects(stats)
		banner := alCat("% [Alien pure view (erlang) | ", alStr(df), " fns, ", alStr(st), " structs | ", alStr(ef), " effectful]\n", func() any { if (eff == nil) { return "" }; return alCat("% effects: ", eff, "\n") }())
		funs, vars, exps := xarErlCollectFunsLoop(
		forms,
		nil,
		xarModCtxEmpty(nil),
		kw,
		stbl,
		map[any]any{},
		map[any]any{},
		nil,
		map[any]any{},
	)
		env0 := xarErlEnvMake(map[any]any{}, map[any]any{}, kw, nil, map[any]any{}, map[any]any{}, funs, vars)
		taEntries, taSeen := xarErlCollectTypeAliasesLoop(
		forms,
		env0,
		stbl,
		"t:",
		0,
		xarErlBuiltinTypeSet(),
		map[any]any{},
		nil,
	)
		safeKeys := xarErlComputeSafeTypes(taEntries, stbl, taSeen)
		safePos, expTypes := xarErlFinalizeSafeTypes(taEntries, safeKeys, map[any]any{}, nil)
		stbl2 := alPut(stbl, "__erl_safe_pos", safePos)
		recAcc, typeAcc, fnAcc, topAcc := xarErlRenderFormsLoop(forms, env0, stbl2, docs, "t:", "t:", 0, annotate, nil, nil, nil, nil)
		topExprs := reverse(topAcc)
		topFn := func() any {
			if (topExprs == nil) {
				return ""
			} else {
				tb, _ := xarErlRenderBody(topExprs, env0, stbl2, true, 1)
				return alCat("al_toplevel() ->\n    ", tb, ".\n\n")
			}
		}()
		expsAll := func() any { if (topExprs == nil) { return exps }; return xarAppendFast(exps, []any{"al_toplevel/0"}) }()
		expTypeLine := func() any { if (expTypes == nil) { return "" }; return alCat("-export_type([", stringJoin(expTypes, ", "), "]).\n") }()
		modHdr := alCat("-module(", modName, ").\n", func() any { if (expsAll == nil) { return "-export([]).\n" }; return alCat("-export([", stringJoin(expsAll, ", "), "]).\n") }(), expTypeLine, "\n")
		recStr := bytesConcat(reverse(recAcc))
		typeStr := bytesConcat(reverse(typeAcc))
		fnStr := alCat(bytesConcat(reverse(fnAcc)), topFn)
		helperStr := alCat(xarErlRenderHelpers(fnStr), xarT11ErlNumHelpers(info), xarT21ErlPrelude(fnStr))
		out := xarGoFixUtf8(alCat(banner, modHdr, recStr, typeStr, fnStr, helperStr))
		return []any{out, df, st, ef, xarCountLines(out)}
	}()
	return alAt(r, 0), alAt(r, 1), alAt(r, 2), alAt(r, 3), alAt(r, 4)
}

// Render parsed Alien forms to Erlang without raw-source docblocks.
func xarRenderErlProgram(forms any, annotate any, cases any) any {
	return xarRenderErlProgramDocs(forms, annotate, cases, map[any]any{})
}

