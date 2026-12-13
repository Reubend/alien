// [Alien pure view (go) | 162 fns, 0 structs | 0 effectful]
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

// Return true when a type symbol or parameterized unique container carries Alien's leading `!` linear/unique ownership sigil.
func xarTyIsUniqueP(ty any) any {
	if symbolp(ty) {
		s := alStr(ty)
		return ((alLen(s) > 1) && (alAt(s, 0) == 33))
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		isb, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		return alAnd(
			isb,
			func() any {
				return alOr(xarStrEq2(hn, "vec", "map"), func() any { return alEqual(hn, "record") })
			},
		)
	} else {
		return nil
	}
}

// Lowercased parameter name of one generic header element: a bare type parameter, or the head of a
// Wave-T9C constrained group `(a Ord Show)`.
func xarTparamEltName(x any) string {
	if (pairp(x) && symbolp(alHead(x))) {
		return stringDowncase(alStr(alHead(x)))
	} else {
		return stringDowncase(alStr(x))
	}
}

// Collect the raw (case-preserving) names of a proper symbol list, used for Wave-T9C constraint
// names so targets can render `A: Ord` with the declaration's own spelling.
func xarSymRawStrs(xs any, acc XarStrlist) XarStrlist {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarSymRawStrs(alTail(xs), alCons(alStr(alHead(xs)), acc))
	} else {
		return reverse(acc)
	}
}

// Constraint names declared on one generic header element, in source order, empty for an
// unconstrained parameter.
func xarTparamEltConstraints(x any) XarStrlist {
	if (pairp(x) && alTruthy(xarProperListP(x)) && symbolp(alHead(x))) {
		return xarSymRawStrs(alTail(x), nil)
	} else {
		panic("non-exhaustive")
	}
}

// Extract lowercased generic type parameter names from a parameterized type header, accepting the
// Wave-T9C constrained form `(a Ord)` beside a bare `a`.
func xarTparamStrs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if pairp(xs) {
		return xarTparamStrs(alTail(xs), alCons(xarTparamEltName(alHead(xs)), acc))
	} else {
		return reverse(acc)
	}
}

// Split a `struct`/`data`/`type` header (plain symbol or `(Name T1 T2)`) into `(values sym raw-name
// tparams)`.
func xarSplitTypeHdr(hdr any) (any, any, any) {
	if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alHead(hdr), alStr(alHead(hdr)), xarTparamStrs(alTail(hdr), nil)
	} else {
		return hdr, func() any { if symbolp(hdr) { return alStr(hdr) }; return "" }(), nil
	}
}

// Return true when every element of a proper list is a symbol (validating generic type parameter lists).
func xarAllSymsP(xs any) bool {
	return (alTruthy(xarProperListP(xs)) &&
		alTruthy(xarAllP(
			xs,
			func(x any) any {
				return symbolp(x)
			},
		)))
}

// Recognize a Wave-T9C constrained generic header element `(a Ord Show)`: a type-parameter symbol
// followed by at least one trait-constraint name.
func xarTparamConstrainedP(x any) bool {
	return (pairp(x) &&
		alTruthy(xarProperListP(x)) &&
		symbolp(alHead(x)) &&
		(!(alHead(x) == nil)) &&
		(!(alEq(alHead(x), true))) &&
		pairp(alTail(x)) &&
		alTruthy(xarAllSymsP(alTail(x))))
}

// Check whether a `def`/`def-`/`defun`/`defun-local` header is a symbol or a proper `(name tp1 ...)`
// list whose parameters are bare symbols or Wave-T9C constrained groups.
func xarFnHdrP(hdr any) any {
	return alOr(
		symbolp(hdr),
		func() any {
			return alAnd(
				pairp(hdr),
				func() any {
					return alAnd(
						xarProperListP(hdr),
						func() any {
							return alAnd(
								symbolp(alHead(hdr)),
								func() any {
									return alAnd(
										(!(alHead(hdr) == nil)),
										func() any {
											return alAnd((!(alEq(alHead(hdr), true))), func() any { return xarT15FnHdrTailP(alTail(hdr)) })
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

// Build the `lowercased parameter -> constraint names` map of a generic header tail, the single
// source every target renderer reads Wave-T9C bounds from.
func xarHdrConstraintsLoop(xs any, acc any) any {
	if (xs == nil) {
		return acc
	} else if pairp(xs) {
		cs := xarTparamEltConstraints(alHead(xs))
		return xarHdrConstraintsLoop(
			alTail(xs),
			func() any { if (cs == nil) { return acc }; return alPut(acc, xarTparamEltName(alHead(xs)), cs) }(),
		)
	} else {
		return acc
	}
}

// Constraint map of a `def` header (empty when the declaration constrains nothing).
func xarHdrConstraints(hdr any) any {
	if (pairp(hdr) && symbolp(alHead(hdr))) {
		return xarHdrConstraintsLoop(xarT15HeaderParams(hdr), map[any]any{})
	} else {
		return map[any]any{}
	}
}

// Constraint-name lists aligned with a declaration's value type parameters, so bound rendering
// walks parameters and bounds in lockstep.
func xarTparamBounds(tps any, cmap any, acc any) any {
	if (tps == nil) {
		return reverse(acc)
	} else {
		return xarTparamBounds(alTail(tps), cmap, alCons(alMapGetOr(cmap, alHead(tps), nil), acc))
	}
}

// True when at least one of a declaration's type parameters carries a Wave-T9C constraint.
func xarAnyBoundsP(bounds any) bool {
	if (bounds == nil) {
		return nil
	} else if (!(alHead(bounds) == nil)) {
		return true
	} else {
		return xarAnyBoundsP(alTail(bounds))
	}
}

// Split a function header (symbol or `(name tp1 ...)`) into `(values fn-sym raw-name tparams)`.
func xarSplitFnHdr(hdr any) (any, any, any) {
	if (pairp(hdr) && symbolp(alHead(hdr))) {
		return alHead(hdr), alStr(alHead(hdr)), xarTparamStrs(xarT15HeaderParams(hdr), nil)
	} else {
		return hdr, func() any { if symbolp(hdr) { return alStr(hdr) }; return "" }(), nil
	}
}

// Attach the active generic type-parameter set to an immutable symbol table copy for scoped type rendering.
func xarStblWithTpset(stbl any, tpset any) any {
	if (tpset == nil) {
		return stbl
	} else {
		return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cur_tpset", tpset)
	}
}

// Check whether a string already appears in a string list.
func xarStrInListP(s string, xs XarStrlist) bool {
	if (xs == nil) {
		return nil
	} else if alEqual(alHead(xs), s) {
		return true
	} else {
		return xarStrInListP(s, alTail(xs))
	}
}

// Index one parameter's constraints by canonical trait key, preserving every parameter that carries
// the same trait in declaration order so multi-parameter Rust call sites can pick the matching bound.
func xarBoundsAddTraits(cs any, tvname string, env any, stbl any, acc any) any {
	if (cs == nil) {
		return acc
	} else {
		return xarBoundsAddTraits(
			alTail(cs),
			tvname,
			env,
			stbl,
			func() any {
				k := xarResolveTraitKeyEnv(alHead(cs), env, stbl)
				prev := alMapGetOr(acc, k, nil)
				if alTruthy(xarStrInListP(tvname, prev)) {
					return acc
				} else {
					return alPut(acc, k, xarAppendFast(prev, []any{tvname}))
				}
			}(),
		)
	}
}

// Walk a declaration's parameters and constraint lists in lockstep, building `trait-key -> rendered
// parameter list`.
func xarStblBoundsMap(tps any, bounds any, tpset any, env any, stbl any, acc any) any {
	if (tps == nil) {
		return acc
	} else {
		tv := alMapGetOr(tpset, alHead(tps), alHead(tps))
		cs := func() any { if (bounds == nil) { return nil }; return alHead(bounds) }()
		return xarStblBoundsMap(
			alTail(tps),
			func() any { if (bounds == nil) { return nil }; return alTail(bounds) }(),
			tpset,
			env,
			stbl,
			func() any { if (cs == nil) { return acc }; return xarBoundsAddTraits(cs, tv, env, stbl, acc) }(),
		)
	}
}

// Attach the enclosing declaration's Wave-T9C bounds to a symbol-table copy, resolving each trait
// name in `env` so Rust call sites qualify module-scoped trait methods as `A::m(..)` too.
func xarStblWithBoundsIn(stbl any, env any, tps any, bounds any, tpset any) any {
	m := xarStblBoundsMap(tps, bounds, tpset, env, stbl, map[any]any{})
	if (alLen(mapKeys(m)) == 0) {
		return stbl
	} else {
		return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cur_bounds", m)
	}
}

// Attach top-level Wave-T9C bounds to a symbol-table copy when no module scope is active.
func xarStblWithBounds(stbl any, tps any, bounds any, tpset any) any {
	return xarStblWithBoundsIn(stbl, nil, tps, bounds, tpset)
}

// All rendered type parameters in scope whose bound declares a trait method resolved in `env`, in declaration order.
func xarCurBoundTvsIn(raw string, env any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		bm := alGet(stbl, "__cur_bounds")
		if (bm == nil) {
			return nil
		} else {
			tl, _ := xarMethodTraitIn(raw, env, stbl)
			if (tl == nil) {
				return nil
			} else {
				return alGet(bm, tl)
			}
		}
	}
}

// All rendered type parameters in scope whose bound declares a bare trait method, in declaration order.
func xarCurBoundTvs(mlow string, stbl any) any {
	return xarCurBoundTvsIn(mlow, nil, stbl)
}

// Unambiguous rendered type parameter whose bound declares a trait method resolved in `env`, or `nil`.
func xarCurBoundTvIn(raw string, env any, stbl any) any {
	tvs := xarCurBoundTvsIn(raw, env, stbl)
	if (pairp(tvs) && (alTail(tvs) == nil)) {
		return alHead(tvs)
	} else {
		return nil
	}
}

// Unambiguous rendered type parameter whose bound declares a bare trait method, or `nil`.
func xarCurBoundTv(mlow string, stbl any) any {
	return xarCurBoundTvIn(mlow, nil, stbl)
}

// Record typed parameter raw type expressions into `acc`, clearing untyped names so shadowing stays
// accurate when Rust resolves trait dispatch arguments.
func xarStblPutParamTysLoop(params any, acc any) any {
	if (!pairp(params)) {
		return acc
	} else if (symbolp(alHead(params)) && alEqual(stringDowncase(alStr(alHead(params))), "&rest")) {
		return xarStblPutParamTysLoop(alTail(params), acc)
	} else {
		psym, hasTy, ty, _, _ := xarSplitTypedParam(alHead(params))
		k := stringDowncase(alStr(psym))
		return xarStblPutParamTysLoop(
			alTail(params),
			func() any { if alTruthy(hasTy) { return alPut(acc, k, ty) }; return alPut(acc, k, nil) }(),
		)
	}
}

// Attach the enclosing function's parameter type expressions to `stbl` for Rust trait-call dispatch
// and non-Clone function-argument handling.
func xarStblWithParamTys(stbl any, params any) any {
	prev := func() any { if (stbl == nil) { return map[any]any{} }; return alMapGetOr(stbl, "__cur_var_tys", map[any]any{}) }()
	return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cur_var_tys", xarStblPutParamTysLoop(params, prev))
}

// Check whether a raw Alien type expression is a `(fn ...)` / `(function ...)` type (ignoring `!`).
func xarTyIsFnP(ty any) bool {
	return (pairp(ty) &&
		symbolp(alHead(ty)) &&
		alTruthy(func() any {
			_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
			return xarStrEq2(hn, "fn", "function")
		}()))
}

// Extract the compile-time length of a sized vector type (`(f64-vec N)`, `(vec T N)`, `(pvec T N)`),
// or `-1` when the type is not length-indexed.
func xarTySizedLen(ty any) int64 {
	if (pairp(ty) && symbolp(alHead(ty))) {
		_, hn := xarStripBang(stringDowncase(alStr(alHead(ty))))
		if alTruthy(xarPrimVecHeadP(hn)) {
			return xarPrimVecLen(alTail(ty))
		} else if (alEqual(hn, "vec") || alEqual(hn, "pvec")) {
			return xarVecTailLen(alTail(ty))
		} else {
			return -1
		}
	} else {
		return -1
	}
}

// Last element of a non-empty proper list, used to inspect the tail value of a `progn` expression.
func xarListLast(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (!pairp(alTail(xs))) {
		return alHead(xs)
	} else {
		return xarListLast(alTail(xs))
	}
}

// Best-effort inference of a call argument's raw Alien type expression from literals, tracked
// parameter/local types, container indexing, primitive ops, and simple conditionals.
func xarInferArgTy(arg any, stbl any) any {
	if (stbl == nil) {
		return nil
	} else if f64p(arg) {
		return alSym("f64")
	} else if numberp(arg) {
		return alSym("i64")
	} else if stringp(arg) {
		return alSym("str")
	} else if alEq(arg, true) {
		return alSym("bool")
	} else if (symbolp(arg) && (!(arg == nil))) {
		vt := alGet(stbl, "__cur_var_tys")
		if (vt == nil) {
			return nil
		} else {
			return alGet(vt, stringDowncase(alStr(arg)))
		}
	} else if (pairp(arg) && symbolp(alHead(arg))) {
		hn := stringDowncase(alStr(alHead(arg)))
		args := alTail(arg)
		if alEqual(hn, "__xar_t15_call") {
			return nth(5, alHead(alTail(arg)))
		} else if alTruthy(xarT18bDynFormP(hn)) {
			return xarT18bMarkerTy(arg)
		} else if (alEqual(hn, "cdr") && pairp(args)) {
			return xarT15PairItemType(alHead(args), 1, stbl)
		} else if ((alEqual(hn, "at") ||
				alEqual(hn, "vec-ref") ||
				alEqual(hn, "pvec-ref") ||
				alEqual(hn, "vec-get-or") ||
				alEqual(hn, "pvec-get-or") ||
				alEqual(hn, "car") ||
				alEqual(hn, "list-head-or")) &&
			pairp(args)) {
			cty := xarInferArgTy(alHead(args), stbl)
			if (pairp(cty) && symbolp(alHead(cty)) && pairp(alTail(cty))) {
				_, chn := xarStripBang(stringDowncase(alStr(alHead(cty))))
				if ((alEqual(hn, "car") && alEqual(chn, "pair")) ||
					alEqual(chn, "vec") ||
					alEqual(chn, "pvec") ||
					alEqual(chn, "list")) {
					return alHead(alTail(cty))
				} else {
					return nil
				}
			} else {
				return nil
			}
		} else if (alEqual(hn, "if") && pairp(args) && pairp(alTail(args))) {
			t1 := xarInferArgTy(alHead(alTail(args)), stbl)
			if (!(t1 == nil)) {
				return t1
			} else if pairp(alTail(alTail(args))) {
				return xarInferArgTy(alHead(alTail(alTail(args))), stbl)
			} else {
				return nil
			}
		} else if (alEqual(hn, "progn") && pairp(args)) {
			return xarInferArgTy(xarListLast(args), stbl)
		} else if (alEqual(hn, "fx+") ||
			alEqual(hn, "fx-") ||
			alEqual(hn, "fx*") ||
			alEqual(hn, "fx/") ||
			alEqual(hn, "fxmod") ||
			alEqual(hn, "fxand") ||
			alEqual(hn, "fxor") ||
			alEqual(hn, "fxxor") ||
			alEqual(hn, "fxshl") ||
			alEqual(hn, "fxshr") ||
			alEqual(hn, "+") ||
			alEqual(hn, "-") ||
			alEqual(hn, "*") ||
			alEqual(hn, "/") ||
			alEqual(hn, "mod") ||
			alEqual(hn, "len") ||
			alEqual(hn, "str-len") ||
			alEqual(hn, "vec-len") ||
			alEqual(hn, "pvec-len") ||
			alEqual(hn, "int")) {
			return alSym("i64")
		} else if (alEqual(hn, "f64+") ||
			alEqual(hn, "f64-") ||
			alEqual(hn, "f64*") ||
			alEqual(hn, "f64/") ||
			alEqual(hn, "f64-sqrt") ||
			alEqual(hn, "f64") ||
			alEqual(hn, "f64-fma") ||
			alEqual(hn, "f64-floor") ||
			alEqual(hn, "f64-ceil") ||
			alEqual(hn, "f64-trunc") ||
			alEqual(hn, "f32-fma") ||
			alEqual(hn, "f16-bits->f32")) {
			return alSym("f64")
		} else if alEqual(hn, "f32->f16-bits") {
			return alSym("i64")
		} else if (alEqual(hn, "cat") ||
			alEqual(hn, "str") ||
			alEqual(hn, "sub") ||
			alEqual(hn, "string-append") ||
			alEqual(hn, "substring")) {
			return alSym("str")
		} else if (alEqual(hn, "not") ||
			alEqual(hn, "=") ||
			alEqual(hn, "<") ||
			alEqual(hn, ">") ||
			alEqual(hn, "<=") ||
			alEqual(hn, ">=") ||
			alEqual(hn, "fx=") ||
			alEqual(hn, "fx<") ||
			alEqual(hn, "fx>") ||
			alEqual(hn, "fx<=") ||
			alEqual(hn, "fx>=") ||
			alEqual(hn, "f64=") ||
			alEqual(hn, "f64<") ||
			alEqual(hn, "f64>") ||
			alEqual(hn, "equal") ||
			alEqual(hn, "eq") ||
			alEqual(hn, "null")) {
			return alSym("bool")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Select the exact scalar float helper in the target's naming convention, rejecting invalid arity.
func xarFpxHelper(hn string, n int64, lang string) string {
	fma := xarStrEq2(hn, "f64-fma", "f32-fma")
	if (!(n == func() any { if alTruthy(fma) { return 3 }; return 1 }())) {
		panic(alCat(hn, ": expected ", func() any { if alTruthy(fma) { return "three operands" }; return "one operand" }()))
	} else if alEqual(lang, "go") {
		__xar_case_k := hn
		switch __xar_case_k {
		case "f64-fma":
			return "alF64Fma"
		case "f32-fma":
			return "alF32Fma"
		case "f64-floor":
			return "alF64Floor"
		case "f64-ceil":
			return "alF64Ceil"
		case "f64-trunc":
			return "alF64Trunc"
		case "f16-bits->f32":
			return "alF16Widen"
		default:
			return "alF16Narrow"
		}
	} else {
		__xar_case_k := hn
		switch __xar_case_k {
		case "f64-fma":
			return "al_f64_fma"
		case "f32-fma":
			return "al_f32_fma"
		case "f64-floor":
			return "al_f64_floor"
		case "f64-ceil":
			return "al_f64_ceil"
		case "f64-trunc":
			return "al_f64_trunc"
		case "f16-bits->f32":
			return "al_f16_widen"
		default:
			return "al_f16_narrow"
		}
	}
}

// Keep the exact builtin dispatch separate from ordinary target name mangling.
func xarFpxBuiltinP(hn string) bool {
	return (alTruthy(xarStrEq2(hn, "f64-fma", "f32-fma")) ||
		alTruthy(xarStrEq2(hn, "f16-bits->f32", "f32->f16-bits")) ||
		alTruthy(xarStrEq2(hn, "f64-floor", "f64-ceil")) ||
		alEqual(hn, "f64-trunc"))
}

// Update `__cur_var_tys` for parallel `let`/`par-let` bindings so local aliases propagate type
// parameters and shadowed names never leak outer types.
func xarStblLetTysLoop(bnds any, outerStbl any, acc any) any {
	if (!pairp(bnds)) {
		return acc
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		ity := func() any { if alTruthy(hasTy) { return ty }; return xarInferArgTy(rhs, outerStbl) }()
		return xarStblLetTysLoop(alTail(bnds), outerStbl, alPut(acc, stringDowncase(alStr(sym)), ity))
	}
}

// Update `__cur_var_tys` sequentially for `let*` bindings.
func xarStblLetstarTysLoop(bnds any, stbl any) any {
	if (!pairp(bnds)) {
		return stbl
	} else {
		b := alHead(bnds)
		lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
		rhs := func() any { if (pairp(b) && pairp(alTail(b))) { return alHead(alTail(b)) }; return nil }()
		sym, hasTy, ty := xarSplitLetLhs(lhs)
		ity := func() any { if alTruthy(hasTy) { return ty }; return xarInferArgTy(rhs, stbl) }()
		vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
		st2 := alPut(stbl, "__cur_var_tys", alPut(vt, stringDowncase(alStr(sym)), ity))
		return xarStblLetstarTysLoop(alTail(bnds), st2)
	}
}

// Return an updated `stbl` carrying `let`/`par-let`/`let*` binding types when Rust trait bounds or
// trait declarations are active, leaving `stbl` untouched otherwise.
func xarStblLetTys(stbl any, bnds any, isStar bool, lang string) any {
	st1 := func() any {
		if (alEqual(lang, "rust") &&
			(!(stbl == nil)) &&
			(alHas(stbl, "__cur_bounds") ||
				alHas(stbl, "__has_traits") ||
				alHas(stbl, "__xar_t18_rust_scope"))) {
			if alTruthy(isStar) {
				return xarStblLetstarTysLoop(bnds, stbl)
			} else {
				vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
				return alPut(stbl, "__cur_var_tys", xarStblLetTysLoop(bnds, stbl, vt))
			}
		} else {
			return stbl
		}
	}()
	if alEqual(lang, "rust") {
		return xarT21RustBorLetVars(st1, bnds, isStar)
	} else {
		return st1
	}
}

// Return an updated `stbl` recording lambda parameter types when Rust trait bounds or traits are active.
func xarStblLambdaTys(stbl any, params any, lang string) any {
	st1 := func() any {
		if (alEqual(lang, "rust") &&
			(!(stbl == nil)) &&
			(alHas(stbl, "__cur_bounds") || alHas(stbl, "__has_traits"))) {
			return xarStblWithParamTys(stbl, params)
		} else {
			return stbl
		}
	}()
	if alEqual(lang, "rust") {
		return xarT21RustBorShadow(st1, params)
	} else {
		return st1
	}
}

// Update `__cur_var_tys` for `mv-let`/`bind` binders: declared binder types win, then element types
// inferred from a direct `(values ...)` (or single-value) producer, else `nil` to clear shadowed outer types.
func xarStblMvletTysLoop(vars any, vals any, outerStbl any, acc any) any {
	if (!pairp(vars)) {
		return acc
	} else {
		sym, hasTy, ty := xarSplitLetLhs(alHead(vars))
		hasV := pairp(vals)
		ity := func() any {
			if alTruthy(hasTy) {
				return ty
			} else if alTruthy(hasV) {
				return xarInferArgTy(alHead(vals), outerStbl)
			} else {
				return nil
			}
		}()
		acc2 := func() any { if (symbolp(sym) && (!(alEqual(alStr(sym), "_")))) { return alPut(acc, stringDowncase(alStr(sym)), ity) }; return acc }()
		return xarStblMvletTysLoop(
			alTail(vars),
			func() any { if alTruthy(hasV) { return alTail(vals) }; return nil }(),
			outerStbl,
			acc2,
		)
	}
}

// Return an updated `stbl` recording `mv-let`/`bind` binder types when Rust trait bounds or traits are active.
func xarStblMvletTys(stbl any, vars any, prod any, lang string) any {
	st1 := func() any {
		if (alEqual(lang, "rust") &&
			(!(stbl == nil)) &&
			(alHas(stbl, "__cur_bounds") || alHas(stbl, "__has_traits")) &&
			alTruthy(xarProperListP(vars))) {
			vals := func() any {
				if (pairp(prod) && symbolp(alHead(prod)) && alEqual(stringDowncase(alStr(alHead(prod))), "values")) {
					return alTail(prod)
				} else if (pairp(vars) && (alTail(vars) == nil)) {
					return []any{prod}
				} else {
					return nil
				}
			}()
			vt := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
			return alPut(stbl, "__cur_var_tys", xarStblMvletTysLoop(vars, vals, stbl, vt))
		} else {
			return stbl
		}
	}()
	if (alEqual(lang, "rust") && alTruthy(xarProperListP(vars))) {
		return xarT21RustBorShadow(st1, vars)
	} else {
		return st1
	}
}

// Propagate struct/ADT field types into constructor sub-patterns and clear/retype shadowed match binders.
func xarStblPatTysFields(args any, ftys any, env any, stbl any, vt any) any {
	if (!pairp(args)) {
		return vt
	} else {
		ft := func() any { if pairp(ftys) { return alHead(ftys) }; return nil }()
		frem := func() any { if pairp(ftys) { return alTail(ftys) }; return nil }()
		return xarStblPatTysFields(
			alTail(args),
			frem,
			env,
			stbl,
			xarStblPatTysLoop(alHead(args), ft, env, stbl, vt),
		)
	}
}

// Apply `xar-stbl-pat-tys-loop` across every branch of an `(or ...)` pattern.
func xarStblPatTysOr(alts any, hint any, env any, stbl any, vt any) any {
	if (!pairp(alts)) {
		return vt
	} else {
		return xarStblPatTysOr(
			alTail(alts),
			hint,
			env,
			stbl,
			xarStblPatTysLoop(alHead(alts), hint, env, stbl, vt),
		)
	}
}

// Record every symbol bound by `pat` in `vt`, using `hint` or resolved struct/ADT field types so shadowed
// names never retain an outer type-parameter binding inside match guards or bodies.
func xarStblPatTysLoop(pat any, hint any, env any, stbl any, vt any) any {
	if ((pat == nil) || alEq(pat, true) || numberp(pat) || f64p(pat) || stringp(pat)) {
		return vt
	} else if symbolp(pat) {
		nm := alStr(pat)
		if (alEqual(nm, "_") ||
			alEqual(nm, "nil") ||
			alEqual(nm, "t") ||
			alTruthy(xarAdtZeroFieldInP(pat, env, stbl))) {
			return vt
		} else {
			return alPut(vt, stringDowncase(nm), hint)
		}
	} else if (!pairp(pat)) {
		return vt
	} else if (symbolp(alHead(pat)) &&
		(alEq(alHead(pat), alSym("quote")) || alEq(alHead(pat), alSym("__xa_vec_lit")))) {
		return vt
	} else if symbolp(alHead(pat)) {
		hn := alStr(alHead(pat))
		args := alTail(pat)
		if alEqual(hn, "or") {
			return xarStblPatTysOr(args, hint, env, stbl, vt)
		} else {
			ftys := xarStblGetFieldTysIn(hn, env, stbl)
			return xarStblPatTysFields(args, ftys, env, stbl, vt)
		}
	} else {
		return vt
	}
}

// Clear the transient match-scrutinee type hint on `stbl` before descending into an inner arm or `recv-match`.
func xarStblClearMatchScrut(stbl any) any {
	if ((!(stbl == nil)) && alHas(stbl, "__cur_match_scrut_ty")) {
		return alPut(stbl, "__cur_match_scrut_ty", nil)
	} else {
		return stbl
	}
}

// Return an updated `stbl` carrying pattern binder types for a `match`/`recv-match` arm and clearing
// shadowed Rust borrow-variable markers from `__cur_bor_vars`.
func xarStblPatTys(stbl any, pat any, env any, lang string) any {
	st1 := func() any {
		if (alEqual(lang, "rust") &&
			(!(stbl == nil)) &&
			(alHas(stbl, "__cur_bounds") || alHas(stbl, "__has_traits"))) {
			hint := alGet(stbl, "__cur_match_scrut_ty")
			__th_1 := alMapGetOr(stbl, "__cur_var_tys", map[any]any{})
			__th_2 := xarStblPatTysLoop(pat, hint, env, stbl, __th_1)
			__th_3 := alPut(stbl, "__cur_var_tys", __th_2)
			return xarStblClearMatchScrut(__th_3)
		} else {
			return stbl
		}
	}()
	if alEqual(lang, "rust") {
		return xarT21RustBorShadow(st1, xarT21PatBinders(pat, nil))
	} else {
		return st1
	}
}

// Collect all parameter indices of a trait method whose declared type is the trait's type variable.
func xarTraitDispatchIdxsLoop(params any, tyvar string, i int64, acc any) any {
	if (!pairp(params)) {
		return reverse(acc)
	} else {
		_, hasTy, ty := xarSplitTypedItem(alHead(params))
		return xarTraitDispatchIdxsLoop(
			alTail(params),
			tyvar,
			alWrap((i + 1)),
			func() any { if (alTruthy(hasTy) && symbolp(ty) && alEqual(stringDowncase(alStr(ty)), tyvar)) { return alCons(i, acc) }; return acc }(),
		)
	}
}

// All parameter indices of trait method `mlow` declared with the trait's implementing type variable.
func xarTraitDispatchIdxs(mlow string, tf any) any {
	if (tf == nil) {
		return []any{0}
	} else {
		_, tyvar := xarTraitHdr(tf)
		decls := xarFilter(
			xarTraitMethods(tf),
			func(d any) any {
				return alEqual(stringDowncase(alStr(alHead(d))), mlow)
			},
		)
		if ((decls == nil) || alEqual(tyvar, "")) {
			return nil
		} else {
			return xarTraitDispatchIdxsLoop(alHead(alTail(alHead(decls))), tyvar, 0, nil)
		}
	}
}

// Resolve an inferred raw type expression to a matching rendered type parameter in `tvs`, or `nil`.
func xarTyMatchBoundTv(aty any, tpset any, tvs XarStrlist) any {
	if (symbolp(aty) && (!(tpset == nil))) {
		_, nm := xarStripBang(stringDowncase(alStr(aty)))
		tv := alGet(tpset, nm)
		if (stringp(tv) && alTruthy(xarStrInListP(tv, tvs))) {
			return tv
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Pick the qualifying Rust type parameter by checking the trait method's dispatch argument indices.
func xarRustPickTvFromIdxs(idxs any, args any, nargs int64, tpset any, tvs XarStrlist, stbl any) any {
	if (idxs == nil) {
		return nil
	} else {
		idx := alHead(idxs)
		if ((idx >= 0) && (idx < nargs)) {
			hit := xarTyMatchBoundTv(xarInferArgTy(nth(idx, args), stbl), tpset, tvs)
			if (!(hit == nil)) {
				return hit
			} else {
				return xarRustPickTvFromIdxs(alTail(idxs), args, nargs, tpset, tvs, stbl)
			}
		} else {
			return xarRustPickTvFromIdxs(alTail(idxs), args, nargs, tpset, tvs, stbl)
		}
	}
}

// Fallback scan across all call arguments when no trait dispatch index matched.
func xarRustPickTvFromArgs(args any, tpset any, tvs XarStrlist, stbl any) any {
	if (!pairp(args)) {
		return nil
	} else {
		hit := xarTyMatchBoundTv(xarInferArgTy(alHead(args), stbl), tpset, tvs)
		if (!(hit == nil)) {
			return hit
		} else {
			return xarRustPickTvFromArgs(alTail(args), tpset, tvs, stbl)
		}
	}
}

// True when a call argument is a concrete literal or carries a known non-type-parameter type.
func xarRustArgIsConcreteP(arg any, tpset any, stbl any) bool {
	if (numberp(arg) || f64p(arg) || stringp(arg) || (arg == nil) || alEq(arg, true)) {
		return true
	} else {
		aty := xarInferArgTy(arg, stbl)
		if (aty == nil) {
			return nil
		} else if symbolp(aty) {
			_, nm := xarStripBang(stringDowncase(alStr(aty)))
			return ((tpset == nil) || (!(alHas(tpset, nm))))
		} else {
			return true
		}
	}
}

// True when any trait-dispatch argument at indices `idxs` is concrete rather than a type parameter.
func xarRustAnyIdxConcreteP(idxs any, args any, nargs int64, tpset any, stbl any) bool {
	if (idxs == nil) {
		return nil
	} else {
		idx := alHead(idxs)
		if ((idx >= 0) && (idx < nargs) && alTruthy(xarRustArgIsConcreteP(nth(idx, args), tpset, stbl))) {
			return true
		} else {
			return xarRustAnyIdxConcreteP(alTail(idxs), args, nargs, tpset, stbl)
		}
	}
}

// Pick the Rust type parameter (`A`, `B`, ...) that qualifies a trait-method call site resolved in `env`
// from its actual dispatch arguments, or `nil` when the call should stay unqualified.
func xarRustCallBoundTvIn(raw string, args any, env any, stbl any) any {
	tvs := xarCurBoundTvsIn(raw, env, stbl)
	if (tvs == nil) {
		return nil
	} else {
		tl, mlow := xarMethodTraitIn(raw, env, stbl)
		tpset := xarEffTpset(nil, stbl)
		tf := func() any { if (tl == nil) { return nil }; return xarTraitFormOf(tl, stbl) }()
		idxs := xarTraitDispatchIdxs(mlow, tf)
		nargs := xarProperListLen(args)
		hit := xarRustPickTvFromIdxs(idxs, args, nargs, tpset, tvs, stbl)
		if (!(hit == nil)) {
			return hit
		} else if (alTail(tvs) == nil) {
			if alTruthy(xarRustAnyIdxConcreteP(idxs, args, nargs, tpset, stbl)) {
				return nil
			} else {
				return alHead(tvs)
			}
		} else {
			return xarRustPickTvFromArgs(args, tpset, tvs, stbl)
		}
	}
}

// Pick the Rust type parameter qualifying a bare trait-method call site without module context.
func xarRustCallBoundTv(raw string, args any, stbl any) any {
	return xarRustCallBoundTvIn(raw, args, nil, stbl)
}

// Prepare arguments for a Rust bound-qualified trait call: borrow `(fn ...)`-typed identifiers with
// `&` (since `impl Fn` is not `Clone` and `&F` implements `Fn`), and `.clone()` other identifiers.
func xarRustCloneBoundArgsTyped(rawArgs any, vals any, stbl any, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		v := alHead(vals)
		hasRaw := pairp(rawArgs)
		r := func() any { if alTruthy(hasRaw) { return alHead(rawArgs) }; return nil }()
		rrem := func() any { if alTruthy(hasRaw) { return alTail(rawArgs) }; return nil }()
		out := func() any { if alTruthy(xarIdentLikeP(v)) { return func() any { if (alTruthy(hasRaw) && alTruthy(xarTyIsFnP(xarInferArgTy(r, stbl)))) { return alCat("&", v) }; return alCat(v, ".clone()") }() }; return v }()
		return xarRustCloneBoundArgsTyped(rrem, alTail(vals), stbl, alCons(out, acc))
	}
}

// Convert concrete `str` arguments to owned `String` (`.to_string()`) on unqualified Rust trait-method
// forwarder calls, matching `impl Trait for String` when Alien string literals or locals render as `&str`.
func xarRustCoerceTraitStrArgs(rawArgs any, vals any, stbl any, acc XarStrlist) XarStrlist {
	if (vals == nil) {
		return reverse(acc)
	} else {
		v := alHead(vals)
		hasRaw := pairp(rawArgs)
		r := func() any { if alTruthy(hasRaw) { return alHead(rawArgs) }; return nil }()
		rrem := func() any { if alTruthy(hasRaw) { return alTail(rawArgs) }; return nil }()
		out := func() any { if (alTruthy(hasRaw) && alEq(xarInferArgTy(r, stbl), alSym("str"))) { return alCat(xarWrapRecv(v), ".to_string()") }; return v }()
		return xarRustCoerceTraitStrArgs(rrem, alTail(vals), stbl, alCons(out, acc))
	}
}

// Attach the enclosing function's declared `!e` effect-variable set to an immutable symbol table copy, so a type
// application on an imported or otherwise unresolved constructor (`(ExtRouter !e)`) still erases its effect
// argument instead of leaking an undeclared target type parameter.
func xarStblWithEvset(stbl any, evset any) any {
	if (evset == nil) {
		return stbl
	} else {
		return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cur_evset", evset)
	}
}

// Attach the enclosing declaration's value type-parameter set and `!e` effect-variable set to `stbl`.
func xarStblWithHdrParams(stbl any, tpset any, tparams any) any {
	_, evars := xarPartitionTparams(tparams)
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	return xarStblWithEvset(xarStblWithTpset(stbl, tpset), evset)
}

// Resolve the enclosing function's effect-variable set from the symbol table's scoped slot.
func xarCurEvset(stbl any) any {
	if (stbl == nil) {
		return nil
	} else {
		return alGet(stbl, "__cur_evset")
	}
}

// Resolve the active generic type-parameter set from an explicit argument or the symbol table's scoped slot.
func xarEffTpset(tpset any, stbl any) any {
	if (!(tpset == nil)) {
		return tpset
	} else if (stbl == nil) {
		return nil
	} else {
		return alGet(stbl, "__cur_tpset")
	}
}

// Mark a symbol-table copy so Rust `(fn ...)` types inside aliases, structs, ADTs, containers, or nested fn types emit `Box<dyn Fn(...) -> R>`.
func xarStblRustDyn(stbl any, lang any) any {
	if alEqual(lang, "rust") {
		return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__rust_dyn_fn", true)
	} else {
		return stbl
	}
}

// Find the first unused numeric suffix (`Base2`, `Base3`, ...) for disambiguating colliding generic type parameters.
func xarTparamFresh(base string, k int64, taken XarStrset) string {
	cand := alCat(base, alStr(k))
	if alHas(taken, cand) {
		return xarTparamFresh(base, alWrap((k + 1)), taken)
	} else {
		return cand
	}
}

// Disambiguate generic type parameters per declaration into distinct PascalCase identifiers and a `raw-low -> rendered` lookup map.
func xarDisambigTparamsLoop(tps any, kw any, isGo any, taken any, accVs any, tpmap any) (any, any) {
	if (tps == nil) {
		return reverse(accVs), tpmap
	} else {
		tp := alHead(tps)
		base := func() any { if alTruthy(isGo) { return xarGoPascalIdent(tp, kw) }; return xarPascalIdent(tp, kw) }()
		chosen := func() any { if alHas(taken, base) { return xarTparamFresh(base, 2, taken) }; return base }()
		ntaken := alPut(taken, chosen, true)
		ntpmap := func() any { if alHas(tpmap, tp) { return tpmap }; return alPut(tpmap, tp, chosen) }()
		return xarDisambigTparamsLoop(alTail(tps), kw, isGo, ntaken, alCons(chosen, accVs), ntpmap)
	}
}

// Return true if a lowercased generic header parameter is a `!`-prefixed effect variable (e.g. `!e`).
func xarEffVarStrP(s string) bool {
	return ((alLen(s) > 1) && (alAt(s, 0) == 33))
}

// Tail-recursively partition generic header parameters into value type parameters and `!`-prefixed effect variables.
func xarPartitionTparamsLoop(tps any, accT any, accE any) (any, any) {
	if (tps == nil) {
		return reverse(accT), reverse(accE)
	} else {
		tp := alHead(tps)
		if alTruthy(xarEffVarStrP(tp)) {
			return xarPartitionTparamsLoop(alTail(tps), accT, alCons(tp, accE))
		} else {
			return xarPartitionTparamsLoop(alTail(tps), alCons(tp, accT), accE)
		}
	}
}

// Split a generic header parameter list into `(values value-tparams effect-vars)` preserving declaration order.
func xarPartitionTparams(tps any) any {
	return xarPartitionTparamsLoop(tps, nil, nil)
}

// Value (non-effect) parameters of a declared type header, the arity a target type application carries.
func xarValueTparams(tps any) any {
	vtps, _ := xarPartitionTparams(tps)
	return vtps
}

// Recognize a `(trait (Ord a) (m (params) -> R) ...)` declaration, the Wave-T9C trait form whose
// header names the trait and its single implementing type variable.
func xarTraitFormP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "trait") &&
		(xarProperListLen(f) >= 2) &&
		(symbolp(alHead(alTail(f))) ||
			(pairp(alHead(alTail(f))) &&
				alTruthy(xarProperListP(alHead(alTail(f)))) &&
				symbolp(alHead(alHead(alTail(f)))))))
}

// Split a trait header into `(values raw-name tyvar-low)`, where the type variable is `""` for the
// bare `(trait Name ...)` spelling.
func xarTraitHdr(f any) (any, any) {
	h := alHead(alTail(f))
	if symbolp(h) {
		return alStr(h), ""
	} else {
		return alStr(alHead(h)), func() any { if pairp(alTail(h)) { return stringDowncase(alStr(alHead(alTail(h)))) }; return "" }()
	}
}

// Recognize a Wave-T11 default method `(def m (params) [-> R] body...)` inside a trait body (also
// spelled `def-`, `defun` or `defun-local`), the shape whose body every impl omitting `m` reaches;
// a header with no body after its `-> R` marker is a declaration, not a default.
func xarTraitDefaultDefP(d any) bool {
	return (pairp(d) &&
		symbolp(alHead(d)) &&
		(alTruthy(xarStrEq2(alStr(alHead(d)), "def", "def-")) ||
			alTruthy(xarStrEq2(alStr(alHead(d)), "defun", "defun-local"))) &&
		alTruthy(xarProperListP(d)) &&
		(xarProperListLen(d) >= 4) &&
		symbolp(alHead(alTail(d))) &&
		alTruthy(xarProperListP(alHead(alTail(alTail(d))))) &&
		alTruthy(func() any {
			rest := alTail(alTail(alTail(d)))
			if (symbolp(alHead(rest)) && alTruthy(xarStrEq2(alStr(alHead(rest)), "->", "|->|"))) {
				return (xarProperListLen(rest) >= 3)
			} else {
				return true
			}
		}()))
}

// Recognize a bodyless `(def m (params) -> R)` inside a trait: a required method declaration spelled
// with a definition head, never a default.
func xarTraitBodylessDefP(d any) bool {
	return (pairp(d) &&
		symbolp(alHead(d)) &&
		(alTruthy(xarStrEq2(alStr(alHead(d)), "def", "def-")) ||
			alTruthy(xarStrEq2(alStr(alHead(d)), "defun", "defun-local"))) &&
		alTruthy(xarProperListP(d)) &&
		(xarProperListLen(d) >= 3) &&
		symbolp(alHead(alTail(d))) &&
		alTruthy(xarProperListP(alHead(alTail(alTail(d))))) &&
		(!alTruthy(xarTraitDefaultDefP(d))))
}

// Recognize the `:super` keyword that introduces a trait's supertrait header or header list.
// local
func xarSuperKwP(x any) bool {
	return (symbolp(x) && alEqual(stringDowncase(alStr(x)), ":super"))
}

// Recognize a renderer-internal `(:alien-... ...)` marker entry, which is never a trait method.
func xarT11MarkerP(d any) bool {
	return (pairp(d) &&
		symbolp(alHead(d)) &&
		alTruthy(func() any {
			s := alStr(alHead(d))
			return ((alLen(s) > 7) && alEqual(alSub(s, 0, 7), ":alien-"))
		}()))
}

// Declaration-shaped view `(m (params) -> R)` of a default method, so signature consumers treat
// defaulted and required methods alike.
func xarDefaultAsDecl(d any) any {
	rest := alTail(alTail(alTail(d)))
	if (pairp(rest) &&
		symbolp(alHead(rest)) &&
		alTruthy(xarStrEq2(alStr(alHead(rest)), "->", "|->|")) &&
		pairp(alTail(rest))) {
		return []any{alHead(alTail(d)), alHead(alTail(alTail(d))), alHead(rest), alHead(alTail(rest))}
	} else {
		return []any{alHead(alTail(d)), alHead(alTail(alTail(d)))}
	}
}

// Walk a trait body collecting method headers: skip `:super` and its operand and internal markers,
// turn default definitions into declaration headers, and drop malformed entries.
// local
func xarTraitItemsLoop(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alTruthy(xarSuperKwP(alHead(xs))) {
		return xarTraitItemsLoop(
			func() any { if pairp(alTail(xs)) { return alTail(alTail(xs)) }; return nil }(),
			acc,
		)
	} else if alTruthy(xarTraitDefaultDefP(alHead(xs))) {
		return xarTraitItemsLoop(alTail(xs), alCons(xarDefaultAsDecl(alHead(xs)), acc))
	} else if (alTruthy(xarT11MarkerP(alHead(xs))) || alTruthy(xarT15AssocP(alHead(xs)))) {
		return xarTraitItemsLoop(alTail(xs), acc)
	} else if alTruthy(xarTraitBodylessDefP(alHead(xs))) {
		return xarTraitItemsLoop(alTail(xs), alCons(xarDefaultAsDecl(alHead(xs)), acc))
	} else {
		d := alHead(xs)
		return xarTraitItemsLoop(
			alTail(xs),
			func() any {
				if (pairp(d) &&
					symbolp(alHead(d)) &&
					alTruthy(xarProperListP(d)) &&
					(xarProperListLen(d) >= 2) &&
					(!(alTruthy(xarStrEq2(alStr(alHead(d)), "def", "def-")))) &&
					(!(alTruthy(xarStrEq2(alStr(alHead(d)), "defun", "defun-local"))))) {
					return alCons(d, acc)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Method declaration headers of a trait (required and defaulted alike), in source order.
func xarTraitMethods(f any) any {
	return xarTraitItemsLoop(alTail(alTail(f)), nil)
}

// Default method definitions of a trait (`(def m ...)` entries with real bodies), in source order.
func xarTraitDefaults(f any) any {
	return xarFilter(
		alTail(alTail(f)),
		func(d any) any {
			return xarTraitDefaultDefP(d)
		},
	)
}

// Lowercased names of a trait's default methods.
func xarTraitDefaultLows(f any) any {
	return xarMapList(
		xarTraitDefaults(f),
		func(d any) any {
			return stringDowncase(alStr(alHead(alTail(d))))
		},
	)
}

// Find the operand following `:super` in a trait body, or `nil` when the trait has no supertraits.
// local
func xarTraitSuperArg(xs any) any {
	if (!pairp(xs)) {
		return nil
	} else if (alTruthy(xarSuperKwP(alHead(xs))) && pairp(alTail(xs))) {
		return alHead(alTail(xs))
	} else {
		return xarTraitSuperArg(alTail(xs))
	}
}

// Supertrait headers of a trait: `:super (Eq a)` yields one header and `:super ((Eq a) (Show a))`
// a list of them; anything else yields none.
func xarTraitSupers(f any) any {
	x := xarTraitSuperArg(alTail(alTail(f)))
	if (pairp(x) && symbolp(alHead(x))) {
		return []any{x}
	} else if (pairp(x) &&
		alTruthy(xarProperListP(x)) &&
		alTruthy(xarAllP(
			x,
			func(h any) any {
				return (pairp(h) && symbolp(alHead(h)))
			},
		))) {
		return x
	} else {
		return nil
	}
}

// Raw supertrait names of a trait (`Eq`, `Show`), the spellings bounds and extends clauses use.
func xarTraitSuperRaws(f any) any {
	return xarMapList(
		xarTraitSupers(f),
		func(h any) any {
			return alStr(alHead(h))
		},
	)
}

// Transitive supertrait closure of a trait, breadth first and deduplicated, resolving each
// supertrait through `lookup` (a `tlow -> trait-form` function); a cycle cannot loop.
func xarTraitSuperClosure(f any, lookup any) any {
	return xarSuperClosureLoop(xarTraitSuperRaws(f), lookup, map[any]any{}, nil)
}

// Worklist step of `xar-trait-super-closure`.
// local
func xarSuperClosureLoop(todo any, lookup any, seen any, acc any) any {
	if (todo == nil) {
		return reverse(acc)
	} else if alHas(seen, stringDowncase(alHead(todo))) {
		return xarSuperClosureLoop(alTail(todo), lookup, seen, acc)
	} else {
		r := alHead(todo)
		tf := lookup(stringDowncase(r))
		more := func() any { if (tf == nil) { return nil }; return xarTraitSuperRaws(tf) }()
		return xarSuperClosureLoop(
			xarAppendFast(alTail(todo), more),
			lookup,
			alPut(seen, stringDowncase(r), true),
			alCons(r, acc),
		)
	}
}

// Drop the `&rest` marker from a parameter list, keeping the typed tail parameter itself, so trait
// signatures and generated forwarders never declare a phantom parameter for the marker.
func xarStripRestMarker(params any, acc any) any {
	if (!pairp(params)) {
		return reverse(acc)
	} else if (symbolp(alHead(params)) && alEqual(stringDowncase(alStr(alHead(params))), "&rest")) {
		return xarStripRestMarker(alTail(params), acc)
	} else {
		return xarStripRestMarker(alTail(params), alCons(alHead(params), acc))
	}
}

// Split a trait method header into `(values raw-name params has-ret ret-expr)`, reading the `-> R`
// marker the declaration shares with `def`.
func xarTraitMethodParts(d any) (any, any, any, any) {
	raw := alStr(alHead(d))
	params := xarStripRestMarker(alHead(alTail(d)), nil)
	rest := alTail(alTail(d))
	hasRet := alAnd(
		pairp(rest),
		func() any {
			return alAnd(
				symbolp(alHead(rest)),
				func() any {
					return alAnd(xarStrEq2(alStr(alHead(rest)), "->", "|->|"), func() any { return pairp(alTail(rest)) })
				},
			)
		},
	)
	return raw, params, hasRet, func() any { if alTruthy(hasRet) { return alHead(alTail(rest)) }; return nil }()
}

// Recognize an `(impl (Ord i64) (def m ...) ...)` declaration (Wave-T9C) or its parameterized
// Wave-T11 form `(impl ((a Ord)) (Ord (list a)) ...)` binding one trait to a generic type.
func xarImplFormP(f any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		alEqual(alStr(alHead(f)), "impl") &&
		(xarProperListLen(f) >= 2) &&
		pairp(alHead(alTail(f))) &&
		alTruthy(xarProperListP(alHead(alTail(f)))) &&
		alTruthy(func() any { if alTruthy(xarT15ParamImplP(f)) { return alAnd(xarImplConsShapeP(alHead(alTail(f))), func() any { return pairp(alTail(nth(2, f))) }) }; return (symbolp(alHead(alHead(alTail(f)))) && pairp(alTail(alHead(alTail(f))))) }()))
}

// Recognize the Wave-T11 constraint list `((a Ord) (b))` or Wave-T18B `(s !e :where ...)` that opens a parameterized impl.
func xarImplConsShapeP(x any) bool {
	return xarT18bImplConsShapeP(x)
}

// True for a parameterized impl `(impl ((a Ord)) (Ord (list a)) ...)`.
func xarImplParamP(f any) bool {
	return xarT15ParamImplP(f)
}

// Header `(Trait Type)` of an impl, skipping the constraint list of a parameterized impl.
// local
func xarImplHdrForm(f any) any {
	if alTruthy(xarImplParamP(f)) {
		return alHead(alTail(alTail(f)))
	} else {
		return alHead(alTail(f))
	}
}

// Constraint list `((a Ord) ...)` of a parameterized impl, or `nil` for a concrete one.
func xarImplCons(f any) any {
	return xarT18bImplParams(f)
}

// Split an impl header into `(values trait-raw type-expr)`.
func xarImplHdr(f any) (any, any) {
	h := xarImplHdrForm(f)
	return alStr(alHead(h)), alHead(alTail(h))
}

// Member `def` forms of an impl, ignoring anything that is not a well-formed definition.
func xarImplMembers(f any) any {
	return xarFilter(
		func() any { if alTruthy(xarImplParamP(f)) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }(),
		func(d any) any {
			return alAnd(
				pairp(d),
				func() any {
					return alAnd(
						symbolp(alHead(d)),
						func() any {
							return alAnd(
								alOr(
									xarStrEq2(alStr(alHead(d)), "def", "def-"),
									func() any {
										return xarStrEq2(alStr(alHead(d)), "defun", "defun-local")
									},
								),
								func() any {
									return alAnd((xarProperListLen(d) >= 3), func() any { return xarFnHdrP(alHead(alTail(d))) })
								},
							)
						},
					)
				},
			)
		},
	)
}

// Flatten a type expression into a lowercase dashed label resolved in `env`/`stbl`, qualifying
// any inline-module type with its owning module (`Pt` inside `module m` -> `"m-pt"`, `geo/Color`
// -> `"geo-color"`) so impl-record labels never collide across modules defining same-named types.
func xarTyExprLabelIn(ty any, env any, stbl any) string {
	if symbolp(ty) {
		raw := alStr(ty)
		if ((env == nil) || (stbl == nil)) {
			return stringDowncase(raw)
		} else {
			tmod, mem := xarResolveModSym(raw, true, env, stbl)
			if (tmod == nil) {
				return stringDowncase(raw)
			} else {
				return alCat(xarSlashToDash(tmod), "-", stringDowncase(mem))
			}
		}
	} else if (ty == nil) {
		return "nil"
	} else if pairp(ty) {
		return stringJoin(
			xarMapList(
				ty,
				func(x any) any {
					return xarTyExprLabelIn(x, env, stbl)
				},
			),
			"-",
		)
	} else {
		return stringDowncase(alStr(ty))
	}
}

// Flatten a type expression into a lowercase dashed label (`i64`, `point`, `list-i64`) used to build
// per-impl function and type names that stay injective across impls of one trait.
func xarTyExprLabel(ty any) string {
	if symbolp(ty) {
		return stringDowncase(alStr(ty))
	} else if (ty == nil) {
		return "nil"
	} else if pairp(ty) {
		return stringJoin(
			xarMapList(
				ty,
				func(x any) any {
					return xarTyExprLabel(x)
				},
			),
			"-",
		)
	} else {
		return stringDowncase(alStr(ty))
	}
}

// Map a label's bytes to identifier-safe characters, turning separators into `_` so impl labels are
// legal names in every target.
func xarLabelIdentLoop(s string, i int64, n int64, acc XarStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return xarLabelIdentLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(func() any { if (((c >= 48) && (c <= 57)) || ((c >= 65) && (c <= 90)) || ((c >= 97) && (c <= 122))) { return alSub(s, i, alWrap((i + 1))) }; return "_" }(), acc),
		)
	}
}

// Identifier-safe spelling of a label built from a type expression.
func xarLabelIdent(s string) string {
	return xarLabelIdentLoop(s, 0, alLen(s), nil)
}

// Module prefix of a canonical slash-qualified key (`"m/ord"` -> `"m"`), or `nil` for a bare key.
func xarKeyMod(k string) any {
	n := alLen(k)
	sl := xarLastSlashLoop(k, 0, n, -1)
	if ((sl > 0) && (alWrap((sl + 1)) < n)) {
		return alSub(k, 0, sl)
	} else {
		return nil
	}
}

// Unqualified base segment of a canonical key (`"m/ord"` -> `"ord"`, `"ord"` -> `"ord"`).
func xarKeyBase(k string) string {
	n := alLen(k)
	sl := xarLastSlashLoop(k, 0, n, -1)
	if ((sl > 0) && (alWrap((sl + 1)) < n)) {
		return alSub(k, alWrap((sl + 1)), n)
	} else {
		return k
	}
}

// Replace `/` bytes with `-` in a canonical trait key so cross-module impl helper names stay bare identifiers.
func xarSlashToDashLoop(s string, i int64, n int64, acc XarStrlist) string {
	if (i >= n) {
		return bytesConcat(reverse(acc))
	} else {
		return xarSlashToDashLoop(
			s,
			alWrap((i + 1)),
			n,
			alCons(func() any { if (alAt(s, i) == 47) { return "-" }; return alSub(s, i, alWrap((i + 1))) }(), acc),
		)
	}
}

// Dash-separated spelling of a canonical trait key (`"m/ord"` -> `"m-ord"`).
func xarSlashToDash(s string) string {
	return xarSlashToDashLoop(s, 0, alLen(s), nil)
}

// Dashed base name of one impl (`ord-i64` in its declaring module, `m-ord-box` for cross-module impls),
// the stem every target derives its impl function names from.
func xarImplBaseRawIn(tkey string, implMod any, ty any) string {
	tmod := xarKeyMod(tkey)
	tbase := xarKeyBase(tkey)
	tstem := func() any { if ((tmod == nil) || alEqual(tmod, implMod)) { return tbase }; return xarSlashToDash(tkey) }()
	return alCat(tstem, "-", xarTyExprLabel(ty))
}

// Dashed base name of one impl without module context (`ord-i64`).
func xarImplBaseRaw(traitRaw any, ty any) string {
	return alCat(stringDowncase(traitRaw), "-", xarTyExprLabel(ty))
}

// Rewrite one impl member into a uniquely named top-level `def` (`cmp` -> `ord-i64-cmp`) so the
// ordinary function renderers emit its body and targets without overloading keep distinct names.
// A parameterized impl's constraints become the member's constrained generic header.
func xarImplMemberRename(base any, d any, cs any) any {
	hdr := alHead(alTail(d))
	mraw := func() any { if symbolp(hdr) { return alStr(hdr) }; return alStr(alHead(hdr)) }()
	nsym := alSym(alCat(base, "-", stringDowncase(mraw)))
	own := func() any { if symbolp(hdr) { return nil }; return alTail(hdr) }()
	tps := xarAppendFast(cs, own)
	nhdr := func() any { if (tps == nil) { return nsym }; return alCons(nsym, tps) }()
	return alCons(alHead(d), alCons(nhdr, alTail(alTail(d))))
}

// Give an impl member the impl's constrained generic header while keeping its source name, the shape
// overloading targets (C++20) and Rust impl items render a parameterized impl member from.
func xarImplMemberGeneric(d any, cs any) any {
	if (cs == nil) {
		return d
	} else {
		hdr := alHead(alTail(d))
		own := func() any { if symbolp(hdr) { return nil }; return alTail(hdr) }()
		nm := func() any { if symbolp(hdr) { return hdr }; return alHead(hdr) }()
		return alCons(alHead(d), alCons(alCons(nm, xarAppendFast(cs, own)), alTail(alTail(d))))
	}
}

// Method name of an impl member as written in the source.
func xarImplMemberName(d any) string {
	hdr := alHead(alTail(d))
	if symbolp(hdr) {
		return alStr(hdr)
	} else {
		return alStr(alHead(hdr))
	}
}

// All renamed member definitions of an impl using canonical trait key `tkey` and enclosing module `impl-mod`.
func xarImplRenamedMembersIn(f any, tkey string, implMod any) any {
	_, ty := xarImplHdr(f)
	base := xarImplBaseRawIn(tkey, implMod, ty)
	cs := xarImplCons(f)
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			return xarImplMemberRename(base, d, cs)
		},
	)
}

// All renamed member definitions of an impl without module context.
func xarImplRenamedMembers(f any) any {
	traw, ty := xarImplHdr(f)
	base := xarImplBaseRaw(traw, ty)
	return xarMapList(
		xarImplMembers(f),
		func(d any) any {
			return xarImplMemberRename(base, d, xarImplCons(f))
		},
	)
}

// Parameter symbols of a definition's parameter list, the argument names a synthesized forwarder
// passes straight through.
func xarParamSyms(params any, acc any) any {
	if (!pairp(params)) {
		return reverse(acc)
	} else {
		psym, _, _ := xarSplitTypedItem(alHead(params))
		return xarParamSyms(alTail(params), alCons(psym, acc))
	}
}

// Build the synthesized `(def cmp (params) -> R (ord-i64-cmp x y))` forwarder for one trait method
// with a single impl record, qualifying the callee with the impl's module when it differs from the trait's module.
func xarMakeForwarderDefIn(mlow string, tkey string, rec any) any {
	impl := xarImplRecForm(rec)
	imod := xarImplRecMod(rec)
	tmod := xarKeyMod(tkey)
	_, ty := xarImplHdr(impl)
	d := alHead(xarFilter(
		xarImplMembers(impl),
		func(m any) any {
			return alEqual(stringDowncase(xarImplMemberName(m)), mlow)
		},
	))
	fnBase := alCat(xarImplBaseRawIn(tkey, imod, ty), "-", mlow)
	fn := alSym(func() any { if ((!(imod == nil)) && (!(alEqual(imod, tmod)))) { return alCat(imod, "/", fnBase) }; return fnBase }())
	params, hasRet, ret := xarDefSigParts(d)
	call := alCons(fn, xarParamSyms(params, nil))
	if alTruthy(hasRet) {
		return []any{alSym("def"), alSym(mlow), params, alSym("->"), ret, call}
	} else {
		return []any{alSym("def"), alSym(mlow), params, call}
	}
}

// Build a synthesized forwarder definition for a bare impl form without module context.
func xarMakeForwarderDef(mlow string, impl any) any {
	return xarMakeForwarderDefIn(
		mlow,
		func() any {
			traw, _ := xarImplHdr(impl)
			return stringDowncase(traw)
		}(),
		[]any{impl, nil, map[any]any{}, map[any]any{}},
	)
}

// Collect one synthesized forwarder per trait method that exactly one impl provides and that the
// trait owns in its module.
func xarTraitFwdDefsLoop(mlows any, tkey any, recs any, stbl any, acc any) any {
	if (mlows == nil) {
		return reverse(acc)
	} else {
		mlow := alHead(mlows)
		defs := xarFilter(
			recs,
			func(r any) any {
				return xarImplHasMemberP(xarImplRecForm(r), mlow)
			},
		)
		return xarTraitFwdDefsLoop(
			alTail(mlows),
			tkey,
			recs,
			stbl,
			func() any {
				if ((defs == nil) ||
					(!(alTail(defs) == nil)) ||
					(!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))) {
					return acc
				} else {
					return alCons(xarMakeForwarderDefIn(mlow, tkey, alHead(defs)), acc)
				}
			}(),
		)
	}
}

// Synthesized monomorphic forwarder definitions of a trait.
func xarTraitForwarderDefs(tkey string, stbl any) any {
	tf := xarTraitFormOf(tkey, stbl)
	recs := xarTraitImplRecs(tkey, stbl)
	return xarTraitFwdDefsLoop(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tkey, recs, stbl, nil)
}

// Collect one synthesized definition per trait method that several impls provide, so the name and
// arity of a dispatching forwarder are registered even where its clauses are emitted by hand.
func xarTraitDispDefsLoop(mlows any, tkey any, recs any, stbl any, acc any) any {
	if (mlows == nil) {
		return reverse(acc)
	} else {
		mlow := alHead(mlows)
		defs := xarFilter(
			recs,
			func(r any) any {
				return xarImplHasMemberP(xarImplRecForm(r), mlow)
			},
		)
		return xarTraitDispDefsLoop(
			alTail(mlows),
			tkey,
			recs,
			stbl,
			func() any { if ((defs == nil) || (alTail(defs) == nil) || (!(alTruthy(xarTraitOwnsMethodP(tkey, mlow, stbl))))) { return acc }; return alCons(xarMakeForwarderDefIn(mlow, tkey, alHead(defs)), acc) }(),
		)
	}
}

// Synthesized definitions standing in for a trait's multi-impl dispatchers.
func xarTraitDispatchDefs(tkey string, stbl any) any {
	tf := xarTraitFormOf(tkey, stbl)
	recs := xarTraitImplRecs(tkey, stbl)
	return xarTraitDispDefsLoop(xarTraitMethodLows(tf, xarTraitImpls(tkey, stbl)), tkey, recs, stbl, nil)
}

// Return `(values impl-member-defs forwarder-defs)` for an impl resolved under canonical trait key `tkey`
// and enclosing module `impl-mod`, so callers register impl helpers in `impl-mod` and forwarders in `tmod`.
func xarImplExpansionPartsIn(f any, tkey string, implMod any, stbl any) (any, any) {
	mems := xarImplRenamedMembersIn(f, tkey, implMod)
	recs := xarTraitImplRecs(tkey, stbl)
	fwds := func() any { if ((!(alTruthy(xarT15ImplP(f, nil, stbl)))) && alTruthy(xarImplIsLastRecP(f, implMod, recs))) { return xarAppendFast(xarTraitForwarderDefs(tkey, stbl), xarTraitDispatchDefs(tkey, stbl)) }; return nil }()
	return mems, fwds
}

// Definitions one impl contributes to a target without module context.
func xarImplExpansionDefs(f any, stbl any) any {
	traw, _ := xarImplHdr(f)
	mems, fwds := xarImplExpansionPartsIn(f, stringDowncase(traw), nil, stbl)
	return xarAppendFast(mems, fwds)
}

// Replace every `impl` block by its canonical per-impl member definitions in `mod-ctx`/`stbl`,
// tracking `(import ...)` forms in source order so aliased or unqualified trait impls resolve cleanly.
func xarExpandImplFormsCtx(forms any, modCtx any, stbl any, acc any) any {
	if (forms == nil) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "import") && (!(stbl == nil))) {
			return xarExpandImplFormsCtx(
				alTail(forms),
				xarModCtxApplyImport(modCtx, f, stbl),
				stbl,
				alCons(f, acc),
			)
		} else if alTruthy(xarImplFormP(f)) {
			traw, _ := xarImplHdr(f)
			cm := func() any { if (modCtx == nil) { return nil }; return alGet(modCtx, "__curmod") }()
			tkey := func() any { if (stbl == nil) { return stringDowncase(traw) }; return xarResolveTraitKeyCtx(traw, modCtx, stbl) }()
			return xarExpandImplFormsCtx(
				alTail(forms),
				modCtx,
				stbl,
				xarRevAppend(xarImplRenamedMembersIn(f, tkey, cm), acc),
			)
		} else {
			return xarExpandImplFormsCtx(alTail(forms), modCtx, stbl, alCons(f, acc))
		}
	}
}

// Replace every `impl` block by its canonical per-impl member definitions in scope `env`/`stbl` for name collection.
func xarExpandImplFormsIn(forms any, env any, stbl any, acc any) any {
	mctx := func() any { if (env == nil) { return xarModCtxEmpty(nil) }; return xarEnvToModCtx(env) }()
	return xarExpandImplFormsCtx(forms, mctx, stbl, acc)
}

// Replace every `impl` block by the per-impl definitions it expands to without module context.
func xarExpandImplForms(forms any, acc any) any {
	return xarExpandImplFormsIn(forms, nil, nil, acc)
}

// Replace the trait's type variable by `ty` throughout a type expression, so a default method's
// signature can be restated for one impl's concrete (or parameterized) type.
func xarSubstTyvar(x any, tv string, ty any) any {
	if (symbolp(x) && alEqual(stringDowncase(alStr(x)), tv)) {
		return ty
	} else if pairp(x) {
		return alCons(xarSubstTyvar(alHead(x), tv, ty), xarSubstTyvar(alTail(x), tv, ty))
	} else {
		return x
	}
}

// Restate a parameter list with the trait's type variable replaced by `ty` in every annotation.
// local
func xarSubstParams(params any, tv string, ty any, acc any) any {
	if (!pairp(params)) {
		return reverse(acc)
	} else {
		p := alHead(params)
		return xarSubstParams(
			alTail(params),
			tv,
			ty,
			alCons(func() any { if (pairp(p) && symbolp(alHead(p)) && pairp(alTail(p))) { return alCons(alHead(p), xarSubstTyvar(alTail(p), tv, ty)) }; return p }(), acc),
		)
	}
}

// Normalized spelling of a name for cross-target collision checks: lowercase with `-` and `_`
// removed, so `Ord_list_a`, `ord-list-a` and `OrdListA` all compare equal.
func xarNameNorm(s string) string {
	return xarNameNormLoop(stringDowncase(s), 0, nil)
}

// Byte loop of `xar-name-norm`.
// local
func xarNameNormLoop(s string, i int64, acc XarStrlist) string {
	if (i >= alLen(s)) {
		return bytesConcat(reverse(acc))
	} else {
		c := alAt(s, i)
		return xarNameNormLoop(
			s,
			alWrap((i + 1)),
			func() any { if ((c == 45) || (c == 95)) { return acc }; return alCons(alSub(s, i, alWrap((i + 1))), acc) }(),
		)
	}
}

// Add the normalized names a declaration introduces (definition, struct, type, ADT and variant,
// trait, module members) to `acc`, the set synthesized names must never collide with.
// local
func xarUserNormsLoop(forms any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xarUserNormsLoop(
			alTail(forms),
			func() any {
				if (!(pairp(f) && symbolp(alHead(f)) && pairp(alTail(f)))) {
					return acc
				} else {
					hn := alStr(alHead(f))
					h := alHead(alTail(f))
					if alEqual(hn, "module") {
						return xarUserNormsLoop(alTail(alTail(f)), acc)
					} else if alEqual(hn, "data") {
						return xarUserNormsVariants(
							alTail(alTail(f)),
							alPut(acc, xarNameNorm(alStr(func() any { if pairp(h) { return alHead(h) }; return h }())), true),
						)
					} else if (symbolp(h) || (pairp(h) && symbolp(alHead(h)))) {
						return alPut(acc, xarNameNorm(alStr(func() any { if pairp(h) { return alHead(h) }; return h }())), true)
					} else if (symbolp(alHead(f)) && (alTail(f) == nil)) {
						return acc
					} else {
						return acc
					}
				}
			}(),
		)
	}
}

// Add the normalized name of every ADT variant (bare symbol or `(Variant fields...)`).
// local
func xarUserNormsVariants(vs any, acc any) any {
	if (!pairp(vs)) {
		return acc
	} else if symbolp(alHead(vs)) {
		return xarUserNormsVariants(alTail(vs), alPut(acc, xarNameNorm(alStr(alHead(vs))), true))
	} else if (pairp(alHead(vs)) && symbolp(alHead(alHead(vs)))) {
		return xarUserNormsVariants(alTail(vs), alPut(acc, xarNameNorm(alStr(alHead(alHead(vs)))), true))
	} else {
		return xarUserNormsVariants(alTail(vs), acc)
	}
}

// Normalized names a program declares, including bare ADT variant symbols.
func xarUserNorms(forms any) any {
	return xarUserNormsLoop(forms, map[any]any{})
}

// First of `base`, `base2`, `base3`, ... whose normalized spelling is not in `taken`.
func xarFreshName(base string, taken any) string {
	if ((taken == nil) || (!(alHas(taken, xarNameNorm(base))))) {
		return base
	} else {
		return xarFreshNameLoop(base, 2, taken)
	}
}

// Suffix search of `xar-fresh-name`.
// local
func xarFreshNameLoop(base string, k int64, taken any) string {
	cand := alCat(base, alStr(k))
	if alHas(taken, xarNameNorm(cand)) {
		return xarFreshNameLoop(base, alWrap((k + 1)), taken)
	} else {
		return cand
	}
}

// Name of the shared function holding a trait default's real body: the `(:alien-default-fn m name)`
// marker the desugaring left in the trait, else the canonical `ord-default-le` spelling.
func xarTraitDefaultFnSym(tf any, mlow string) any {
	hit := alHead(xarFilter(
		alTail(alTail(tf)),
		func(x any) any {
			return alAnd(
				xarT11MarkerP(x),
				func() any {
					return (alEqual(alStr(alHead(x)), ":alien-default-fn") &&
						pairp(alTail(x)) &&
						alEqual(stringDowncase(alStr(alHead(alTail(x)))), mlow))
				},
			)
		},
	))
	if (pairp(hit) && pairp(alTail(alTail(hit)))) {
		return alHead(alTail(alTail(hit)))
	} else {
		traw, _ := xarTraitHdr(tf)
		return alSym(alCat(stringDowncase(traw), "-default-", mlow))
	}
}

// Symbol the trait's own scope names a default's shared function by: the `(:alien-default-ref m sym)`
// marker (module-qualified when the function lives beside impls in another module), else its name.
func xarTraitDefaultRef(tf any, mlow string) any {
	hit := alHead(xarFilter(
		alTail(alTail(tf)),
		func(x any) any {
			return alAnd(
				xarT11MarkerP(x),
				func() any {
					return (alEqual(alStr(alHead(x)), ":alien-default-ref") &&
						pairp(alTail(x)) &&
						alEqual(stringDowncase(alStr(alHead(alTail(x)))), mlow))
				},
			)
		},
	))
	if (pairp(hit) && pairp(alTail(alTail(hit)))) {
		return alHead(alTail(alTail(hit)))
	} else {
		return xarTraitDefaultFnSym(tf, mlow)
	}
}

// Reference to a shared default function homed in scope `home` from code in scope `from`: the bare
// name within the same scope or towards the top level, else `module/name`.
// local
func xarT11ScopedRef(nm any, home string, from string) any {
	if (alEqual(home, from) || alEqual(home, "")) {
		return nm
	} else {
		return alSym(alCat(alSub(home, 1, alLen(home)), "/", alStr(nm)))
	}
}

// Pieces of a default method `(def m params [-> R] body...)` as `(values params has-ret ret body)`.
func xarDefaultParts(d any) (any, any, any, any) {
	params := alHead(alTail(alTail(d)))
	rest := alTail(alTail(alTail(d)))
	hasRet := alAnd(
		pairp(rest),
		func() any {
			return alAnd(
				symbolp(alHead(rest)),
				func() any {
					return alAnd(xarStrEq2(alStr(alHead(rest)), "->", "|->|"), func() any { return pairp(alTail(rest)) })
				},
			)
		},
	)
	return params, hasRet, func() any { if alTruthy(hasRet) { return alHead(alTail(rest)) }; return nil }(), func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
}

// Constraint entry `(a Ord Eq Base ...)` naming the trait and its transitive supertraits, the bound a
// Rust default body needs so every inherited method resolves through `Self::`.
func xarTraitSelfBound(f any, tvsym any, lookup any) any {
	return alCons(tvsym, alCons(alHead(alHead(alTail(f))), xarMapList(
		xarTraitSuperClosure(f, lookup),
		func(r any) any {
			return alSym(r)
		},
	)))
}

// True when a default method's signature mentions the trait's type variable (a parameter or the
// return type), the case its shared function must be generic over.
// local
func xarDefaultMentionsTyvarP(params any, hasRet any, ret any, tyvar string) bool {
	return ((!(alEqual(tyvar, ""))) &&
		((!(alEqual(xarSubstParams(params, tyvar, alSym("xar-no-tyvar"), nil), xarStripNonlist(params)))) ||
			(alTruthy(hasRet) && (!(alEqual(xarSubstTyvar(ret, tyvar, alSym("xar-no-tyvar")), ret))))))
}

// Normalize a parameter list to a proper list for comparisons (a dotted or atom tail is dropped).
// local
func xarStripNonlist(xs any) any {
	if pairp(xs) {
		return alCons(alHead(xs), xarStripNonlist(alTail(xs)))
	} else {
		return nil
	}
}

// Shared module-private function carrying one default's real body: `(def- (ord-default-le (a Ord)) ...)`
// (the trait bound implies its supertraits). Go leaves the parameter unconstrained because its trait
// dictionaries live on impl structs, never on the type itself; a default whose signature never
// mentions the type variable stays a plain function, since no call could infer it.
func xarTraitDefaultFnDef(f any, d any, lang string) any {
	_, tyvar := xarTraitHdr(f)
	params, hasRet, ret, body := xarDefaultParts(d)
	nm := xarTraitDefaultFnSym(f, stringDowncase(alStr(alHead(alTail(d)))))
	generic := xarDefaultMentionsTyvarP(params, hasRet, ret, tyvar)
	tp := func() any { if alEqual(lang, "go") { return alHead(alTail(alHead(alTail(f)))) }; return []any{alHead(alTail(alHead(alTail(f)))), alHead(alHead(alTail(f)))} }()
	hdr := func() any { if alTruthy(generic) { return []any{nm, tp} }; return nm }()
	if alTruthy(hasRet) {
		return alCons(alSym("def-"), alCons(hdr, alCons(params, alCons(alSym("->"), alCons(ret, body)))))
	} else {
		return alCons(alSym("def-"), alCons(hdr, alCons(params, body)))
	}
}

// True for a default whose type variable appears in its return type but in no parameter: no call can
// infer a shared generic function's type parameter, so each impl gets the body monomorphized instead.
func xarDefaultMonoP(f any, d any) bool {
	_, tyvar := xarTraitHdr(f)
	params, hasRet, ret, _ := xarDefaultParts(d)
	return ((!(alEqual(tyvar, ""))) &&
		alEqual(xarSubstParams(params, tyvar, alSym("xar-no-tyvar"), nil), xarStripNonlist(params)) &&
		alTruthy(hasRet) &&
		(!(alEqual(xarSubstTyvar(ret, tyvar, alSym("xar-no-tyvar")), ret))))
}

// Per-impl stub for an omitted default method: the default's signature restated for the impl type,
// forwarding to the shared default function (or, for a return-only type variable, carrying the
// monomorphized body itself), so every target's impl machinery sees a full method set.
func xarTraitDefaultStub(f any, d any, ty any, scope string) any {
	_, tyvar := xarTraitHdr(f)
	params, hasRet, ret, body := xarDefaultParts(d)
	fn := xarT11ScopedRef(
		xarTraitDefaultFnSym(f, stringDowncase(alStr(alHead(alTail(d))))),
		xarTraitDefaultHome(f),
		scope,
	)
	ps := func() any { if alEqual(tyvar, "") { return params }; return xarSubstParams(params, tyvar, ty, nil) }()
	tail := func() any { if alTruthy(xarDefaultMonoP(f, d)) { return body }; return []any{alCons(fn, xarParamSyms(xarStripRestMarker(params, nil), nil))} }()
	if alTruthy(hasRet) {
		return alCons(alSym("def"), alCons(alHead(alTail(d)), alCons(ps, alCons(alSym("->"), alCons(func() any { if alEqual(tyvar, "") { return ret }; return xarSubstTyvar(ret, tyvar, ty) }(), tail)))))
	} else {
		return alCons(alSym("def"), alCons(alHead(alTail(d)), alCons(ps, tail)))
	}
}

// Lowercased names of the monomorphized (return-only type variable) defaults an impl inherits.
func xarImplMonoStubLows(f any) any {
	hit := alHead(xarFilter(
		alTail(alTail(f)),
		func(x any) any {
			return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), ":alien-default-mono"))
		},
	))
	if (hit == nil) {
		return nil
	} else {
		return alTail(hit)
	}
}

// Marker an impl carries naming the default methods it inherits, so targets with native defaults
// (Rust trait defaults, Go embedding) skip the stub and reach the trait's own default instead.
func xarImplDefaultStubLows(f any) any {
	hit := alHead(xarFilter(
		alTail(alTail(f)),
		func(x any) any {
			return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), ":alien-default-stubs"))
		},
	))
	if (hit == nil) {
		return nil
	} else {
		return alTail(hit)
	}
}

// True when an impl member is a synthesized default stub rather than a user override.
func xarImplMemberStubP(f any, d any) bool {
	return xarStrInListP(stringDowncase(xarImplMemberName(d)), xarImplDefaultStubLows(f))
}

// True when a top-level form is a shared default function the desugaring synthesized (its name is
// registered under `__synth_defs`), which annotations must never present as user source.
func xarSynthDefP(f any, stbl any) bool {
	return (pairp(f) &&
		symbolp(alHead(f)) &&
		pairp(alTail(f)) &&
		(!(stbl == nil)) &&
		alHas(stbl, "__synth_defs") &&
		alTruthy(func() any {
			h := alHead(alTail(f))
			return alHas(alGet(stbl, "__synth_defs"), stringDowncase(alStr(func() any { if pairp(h) { return alHead(h) }; return h }())))
		}()))
}

// Lowercased shared default-function names a marked trait records.
func xarTraitSynthNames(tf any) any {
	return xarMapList(
		xarFilter(
			alTail(alTail(tf)),
			func(x any) any {
				return alAnd(
					xarT11MarkerP(x),
					func() any {
						return (alEqual(alStr(alHead(x)), ":alien-default-fn") && pairp(alTail(alTail(x))))
					},
				)
			},
		),
		func(x any) any {
			return stringDowncase(alStr(alHead(alTail(alTail(x)))))
		},
	)
}

// Canonical Wave-T11 key of a trait declared in `scope`: the scope path and the lowercased trait
// name (`Ord` at the top level is `"/ord"`, `Ord` inside `ma` is `"/ma/ord"`), so two modules
// declaring same-name traits never share one table entry, home scope or default-function name.
// local
func xarT11DeclKey(raw string, scope string) string {
	return alCat(scope, "/", stringDowncase(raw))
}

// Enclosing scope of a Wave-T11 scope path (`"/ma/mb"` -> `"/ma"`, `"/ma"` and `""` -> `""`).
// local
func xarT11ScopeUp(scope string) string {
	sl := xarLastSlashLoop(scope, 0, alLen(scope), -1)
	if (sl > 0) {
		return alSub(scope, 0, sl)
	} else {
		return ""
	}
}

// Nearest key of `keys` naming `low` as seen from `scope`: that scope first, then each enclosing
// scope out to the top level, `nil` when no enclosing scope declares it.
// local
func xarT11KeyUp(low string, scope string, keys any) any {
	k := alCat(scope, "/", low)
	if alHas(keys, k) {
		return k
	} else if alEqual(scope, "") {
		return nil
	} else {
		return xarT11KeyUp(low, xarT11ScopeUp(scope), keys)
	}
}

// The one key of `ks` whose base segment is `base`, or `nil` when none or several match: the
// last-resort fallback that keeps an aliased or re-exported trait spelling resolving while a
// genuinely ambiguous same-name pair stays scope-resolved.
// local
func xarT11KeyByBase(ks any, base string, hit any) any {
	if (ks == nil) {
		return hit
	} else if (!(alEqual(xarKeyBase(alHead(ks)), base))) {
		return xarT11KeyByBase(alTail(ks), base, hit)
	} else if (hit == nil) {
		return xarT11KeyByBase(alTail(ks), base, alHead(ks))
	} else {
		return nil
	}
}

// Canonical key the trait reference `traw` names from `scope`: a module-qualified spelling as an
// absolute path first, then the nearest enclosing scope, then the sole trait of that base name.
// local
func xarT11ResolveKey(traw string, scope string, keys any) any {
	low := stringDowncase(traw)
	abs := func() any { if (bytesFindByte(low, 0, 47) >= 0) { return alCat("/", low) }; return "" }()
	hit := func() any { if ((alLen(abs) > 0) && alHas(keys, abs)) { return abs }; return xarT11KeyUp(low, scope, keys) }()
	if (hit == nil) {
		return xarT11KeyByBase(mapKeys(keys), xarKeyBase(low), nil)
	} else {
		return hit
	}
}

// True when a shared default-function name is already claimed: by user source anywhere, or by
// another defaulting trait whose shared functions are homed in the same scope.
// local
func xarT11NameClaimedP(nm string, home string, taken any, claims any) bool {
	norm := xarNameNorm(nm)
	return (alHas(taken, norm) || alHas(claims, alCat(home, "|", norm)))
}

// Suffix search of `xar-t11-fresh-in-home`.
// local
func xarT11FreshInHomeLoop(base string, k int64, home string, taken any, claims any) string {
	cand := alCat(base, alStr(k))
	if alTruthy(xarT11NameClaimedP(cand, home, taken, claims)) {
		return xarT11FreshInHomeLoop(base, alWrap((k + 1)), home, taken, claims)
	} else {
		return cand
	}
}

// `base`, or the first numbered variant of it that no user definition and no trait homed in `home`
// has claimed.
// local
func xarT11FreshInHome(base string, home string, taken any, claims any) string {
	if alTruthy(xarT11NameClaimedP(base, home, taken, claims)) {
		return xarT11FreshInHomeLoop(base, 2, home, taken, claims)
	} else {
		return base
	}
}

// Fresh shared-function names for a trait's defaults, threading the per-home claim set so two
// same-name traits whose functions land in one scope never claim the same name.
// local
func xarT11FreshNames(base string, home string, ms any, taken any, claims any, acc any) (any, any) {
	if (ms == nil) {
		return reverse(acc), claims
	} else {
		nm := xarT11FreshInHome(alCat(base, "-default-", alHead(ms)), home, taken, claims)
		return xarT11FreshNames(
			base,
			home,
			alTail(ms),
			taken,
			alPut(claims, alCat(home, "|", xarNameNorm(nm)), true),
			alCons(alSym(nm), acc),
		)
	}
}

// Give each default of a trait a collision-free shared function name, recorded as
// `(:alien-default-fn m name)` markers appended to the trait form; returns the marked trait and the
// per-home claim set extended with the names it minted.
// local
func xarT11NameDefaults(f any, taken any, claims any, scope string, tkey string, homes any) (any, any) {
	traw, _ := xarTraitHdr(f)
	ms := xarTraitDefaultLows(f)
	home := alMapGetOr(homes, tkey, scope)
	names, claims2 := xarT11FreshNames(stringDowncase(traw), home, ms, taken, claims, nil)
	return xarAppendFast(
		f,
		xarAppendFast(
			xarMapList(
				xarZipPairs(ms, names, nil),
				func(p any) any {
					return []any{alSym(":alien-default-fn"), alSym(alHead(p)), alTail(p)}
				},
			),
			alCons([]any{alSym(":alien-default-home"), home}, xarMapList(
				xarZipPairs(ms, names, nil),
				func(p any) any {
					return []any{alSym(":alien-default-ref"), alSym(alHead(p)), xarT11ScopedRef(alTail(p), home, scope)}
				},
			)),
		),
	), claims2
}

// Pair two lists element-wise into `(a . b)` conses.
// local
func xarZipPairs(xs any, ys any, acc any) any {
	if ((!pairp(xs)) || (!pairp(ys))) {
		return reverse(acc)
	} else {
		return xarZipPairs(alTail(xs), alTail(ys), alCons(alCons(alHead(xs), alHead(ys)), acc))
	}
}

// Home scope a marked trait recorded for its shared default functions.
// local
func xarTraitDefaultHome(tf any) string {
	hit := alHead(xarFilter(
		alTail(alTail(tf)),
		func(x any) any {
			return alAnd(xarT11MarkerP(x), func() any { return alEqual(alStr(alHead(x)), ":alien-default-home") })
		},
	))
	if (pairp(hit) && pairp(alTail(hit))) {
		return alHead(alTail(hit))
	} else {
		return ""
	}
}

// Rewrite every defaulting trait (top level and inside inline modules) with its default-name
// markers, and collect the rewritten traits into a `canonical-key -> trait-form` table; the claimed
// name set is threaded so names minted in one scope stay distinct from those minted in another.
// local
func xarT11MarkTraits(forms any, taken any, scope string, homes any, tbl any, claims any, acc any) (any, any, any) {
	if (!pairp(forms)) {
		return reverse(acc), tbl, claims
	} else {
		f := alHead(forms)
		if (alTruthy(xarTraitFormP(f)) && (!alTruthy(xarT15TraitP(f))) && (!(xarTraitDefaults(f) == nil))) {
			traw, _ := xarTraitHdr(f)
			tkey := xarT11DeclKey(traw, scope)
			nf, claims2 := xarT11NameDefaults(f, taken, claims, scope, tkey, homes)
			return xarT11MarkTraits(
				alTail(forms),
				taken,
				scope,
				homes,
				alPut(tbl, tkey, nf),
				claims2,
				alCons(nf, acc),
			)
		} else if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "module") && pairp(alTail(f))) {
			body, tbl2, claims2 := xarT11MarkTraits(
	alTail(alTail(f)),
	taken,
	alCat(scope, "/", stringDowncase(alStr(alHead(alTail(f))))),
	homes,
	tbl,
	claims,
	nil,
)
			return xarT11MarkTraits(
				alTail(forms),
				taken,
				scope,
				homes,
				tbl2,
				claims2,
				alCons(alCons(alHead(f), alCons(alHead(alTail(f)), body)), acc),
			)
		} else {
			return xarT11MarkTraits(alTail(forms), taken, scope, homes, tbl, claims, alCons(f, acc))
		}
	}
}

// Set of the canonical keys of every defaulting trait (top level and in modules).
// local
func xarT11DfltKeys(forms any, scope string, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else if (alTruthy(xarTraitFormP(alHead(forms))) &&
		(!alTruthy(xarT15TraitP(alHead(forms)))) &&
		(!(xarTraitDefaults(alHead(forms)) == nil))) {
		return xarT11DfltKeys(
			alTail(forms),
			scope,
			func() any {
				traw, _ := xarTraitHdr(alHead(forms))
				return alPut(acc, xarT11DeclKey(traw, scope), true)
			}(),
		)
	} else if (pairp(alHead(forms)) &&
		symbolp(alHead(alHead(forms))) &&
		alEqual(alStr(alHead(alHead(forms))), "module") &&
		pairp(alTail(alHead(forms)))) {
		return xarT11DfltKeys(
			alTail(forms),
			scope,
			xarT11DfltKeys(
				alTail(alTail(alHead(forms))),
				alCat(scope, "/", stringDowncase(alStr(alHead(alTail(alHead(forms)))))),
				acc,
			),
		)
	} else {
		return xarT11DfltKeys(alTail(forms), scope, acc)
	}
}

// Complete one impl with stubs for the defaults it omits plus the marker naming them.
// local
func xarT11FillImpl(f any, tbl any, scope string) any {
	traw, ty := xarImplHdr(f)
	tkey := xarT11ResolveKey(traw, scope, tbl)
	tf := func() any { if (tkey == nil) { return nil }; return alGet(tbl, tkey) }()
	if (tf == nil) {
		return f
	} else {
		have := xarMapList(
			xarImplMembers(f),
			func(d any) any {
				return stringDowncase(xarImplMemberName(d))
			},
		)
		miss := xarFilter(
			xarTraitDefaults(tf),
			func(d any) any {
				return (!(alTruthy(xarStrInListP(stringDowncase(alStr(alHead(alTail(d)))), have))))
			},
		)
		if (miss == nil) {
			return f
		} else {
			return xarAppendFast(
				f,
				alCons(alCons(alSym(":alien-default-stubs"), xarMapList(
					miss,
					func(d any) any {
						return stringDowncase(alStr(alHead(alTail(d))))
					},
				)), alCons(alCons(alSym(":alien-default-mono"), xarMapList(
					xarFilter(
						miss,
						func(d any) any {
							return xarDefaultMonoP(tf, d)
						},
					),
					func(d any) any {
						return stringDowncase(alStr(alHead(alTail(d))))
					},
				)), xarMapList(
					miss,
					func(d any) any {
						return xarTraitDefaultStub(tf, d, ty, scope)
					},
				))),
			)
		}
	}
}

// Shared default functions of the defaulting traits homed in one scope (a return-only type variable
// default has no callable shared generic in C++20 or Go, whose impls carry its body instead).
// local
func xarT11ScopeDefaultFns(tlows any, tbl any, lang string, acc any) any {
	if (tlows == nil) {
		return reverse(acc)
	} else {
		tf := alGet(tbl, alHead(tlows))
		return xarT11ScopeDefaultFns(
			alTail(tlows),
			tbl,
			lang,
			xarRevAppend(
				xarMapList(
					xarFilter(
						xarTraitDefaults(tf),
						func(d any) any {
							return (!(alTruthy(xarStrEq2(lang, "cpp", "go")) && alTruthy(xarDefaultMonoP(tf, d))))
						},
					),
					func(d any) any {
						return xarTraitDefaultFnDef(tf, d, lang)
					},
				),
				acc,
			),
		)
	}
}

// Scope (`""` for the top level, else the module path) where each defaulting trait's shared functions
// live: beside its last impl, where its forwarders are emitted, else beside the trait itself.
// local
func xarT11HomeScopes(forms any, scope string, tbl any, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		return xarT11HomeScopes(
			alTail(forms),
			scope,
			tbl,
			func() any {
				if (alTruthy(xarTraitFormP(f)) && (!(xarTraitDefaults(f) == nil))) {
					traw, _ := xarTraitHdr(f)
					k := xarT11DeclKey(traw, scope)
					if alHas(acc, alCat("i:", k)) {
						return acc
					} else {
						return alPut(acc, k, scope)
					}
				} else if alTruthy(xarImplFormP(f)) {
					traw, _ := xarImplHdr(f)
					k := xarT11ResolveKey(traw, scope, tbl)
					if (k == nil) {
						return acc
					} else {
						return alPut(alPut(acc, k, scope), alCat("i:", k), true)
					}
				} else if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "module") && pairp(alTail(f))) {
					return xarT11HomeScopes(
						alTail(alTail(f)),
						alCat(scope, "/", stringDowncase(alStr(alHead(alTail(f))))),
						tbl,
						acc,
					)
				} else {
					return acc
				}
			}(),
		)
	}
}

// Traits whose shared default functions are homed in `scope`.
// local
func xarT11ScopeTraits(homes any, scope string, tbl any) any {
	return xarFilter(
		mapKeys(tbl),
		func(k any) any {
			return alEqual(alMapGetOr(homes, k, ""), scope)
		},
	)
}

// Fill impls and append each scope's shared default functions at the end of that scope (the top
// level or an inline module body), keeping positional docblock indices aligned. Rust renders
// defaults inside the trait and gets stubs only.
// local
func xarT11FillScope(forms any, tbl any, lang string, scope string, homes any) any {
	filled := xarMapList(
		forms,
		func(f any) any {
			if alTruthy(xarImplFormP(f)) {
				return xarT11FillImpl(f, tbl, scope)
			} else if (pairp(f) && symbolp(alHead(f)) && alEqual(alStr(alHead(f)), "module") && pairp(alTail(f))) {
				return alCons(alHead(f), alCons(alHead(alTail(f)), xarT11FillScope(
					alTail(alTail(f)),
					tbl,
					lang,
					alCat(scope, "/", stringDowncase(alStr(alHead(alTail(f))))),
					homes,
				)))
			} else {
				return f
			}
		},
	)
	if alEqual(lang, "rust") {
		return filled
	} else {
		return xarAppendFast(
			filled,
			xarT11ScopeDefaultFns(xarT11ScopeTraits(homes, scope, tbl), tbl, lang, nil),
		)
	}
}

// Wave-T11 pre-pass: name each default's shared function collision-free, stub omitted default
// methods into every impl (descending into inline modules) and home the shared functions.
func xarT11Desugar(forms any, lang string) any {
	taken := xarUserNorms(forms)
	homes := xarT11HomeScopes(forms, "", xarT11DfltKeys(forms, "", map[any]any{}), map[any]any{})
	marked, tbl, _ := xarT11MarkTraits(forms, taken, "", homes, map[any]any{}, map[any]any{}, nil)
	if (alLen(mapKeys(tbl)) == 0) {
		return forms
	} else {
		return xarT11FillScope(marked, tbl, lang, "", homes)
	}
}

// Numeric kind of a type annotation: `int` for the exact integer, `num` for any number (`number` is
// its alias), else `nil`.
func xarNumKindOfType(ty any) any {
	if symbolp(ty) {
		s := stringDowncase(alStr(ty))
		if alEqual(s, "int") {
			return alSym("int")
		} else if alTruthy(xarStrEq2(s, "num", "number")) {
			return alSym("num")
		} else {
			return nil
		}
	} else {
		return nil
	}
}

