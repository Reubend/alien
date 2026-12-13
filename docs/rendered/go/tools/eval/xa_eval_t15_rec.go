// [Alien pure view (go) | 63 fns, 0 structs | 0 effectful]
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

// Lowercase type parameter names of a struct header `(Name a !e ...)`, or nil for a plain `Name` header.
// local
func xaeT15rHdrTps(hdr any, acc any) any {
	if (!pairp(hdr)) {
		return reverse(acc)
	} else if (symbolp(alHead(hdr)) && (!(alHead(hdr) == nil))) {
		return xaeT15rHdrTps(alTail(hdr), alCons(stringDowncase(alStr(alHead(hdr))), acc))
	} else {
		return xaeT15rHdrTps(alTail(hdr), acc)
	}
}

// Builds a lowercase name set from a list of strings.
// local
func xaeT15rStrSet(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else {
		return xaeT15rStrSet(alTail(xs), alPut(acc, alHead(xs), true))
	}
}

// Registers `__t15_acc:<struct>-<field>` -> `#(struct tparams field-type)` in `smap` for every typed field of a raw
// `(struct ...)` / `(defstruct ...)` form, so the static record audit can type accessor results.
func xaeT15rRegStruct(f any, smap any) any {
	hdr := alHead(alTail(f))
	nsym := func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }()
	if (!(symbolp(nsym) && (!(nsym == nil)))) {
		return smap
	} else {
		nstr := stringDowncase(alStr(nsym))
		tps := func() any { if pairp(hdr) { return xaeT15rHdrTps(alTail(hdr), nil) }; return nil }()
		tpset := xaeT15rStrSet(tps, map[any]any{})
		fields := xaeDefstructRawFields(alTail(alTail(f)), tpset, smap)
		return xaeT15rRegFields(fields, nstr, tps, smap)
	}
}

// Walks raw struct field specs, recording each `(field T)` accessor's declared type.
// local
func xaeT15rRegFields(fields any, nstr string, tps any, smap any) any {
	if (!pairp(fields)) {
		return smap
	} else {
		fs := alHead(fields)
		return xaeT15rRegFields(
			alTail(fields),
			nstr,
			tps,
			func() any { if (pairp(fs) && symbolp(alHead(fs)) && (!(alHead(fs) == nil)) && pairp(alTail(fs))) { return alPut(smap, alSym(alCat("__t15_acc:", nstr, "-", stringDowncase(alStr(alHead(fs))))), []any{nstr, tps, alHead(alTail(fs))}) }; return smap }(),
		)
	}
}

// True for builtin heads whose result type is a projection of a typed container argument.
func xaeT15rProjHeadP(h string) bool {
	return (alEqual(h, "car") ||
		alEqual(h, "cdr") ||
		alEqual(h, "cadr") ||
		alEqual(h, "cddr") ||
		alEqual(h, "nth") ||
		alEqual(h, "at") ||
		alEqual(h, "elt") ||
		alEqual(h, "vec-ref") ||
		alEqual(h, "pvec-ref") ||
		alEqual(h, "reverse") ||
		alEqual(h, "list-head-or") ||
		alEqual(h, "vec-get-or") ||
		alEqual(h, "pvec-get-or"))
}

// Expands a named type alias and strips any refinement wrapper from `ty`.
// local
func xaeT15rUnalias(ty any, smap any) any {
	et := func() any {
		if (symbolp(ty) &&
			(!(ty == nil)) &&
			(!(alGet(smap, alSym(alCat("__typ_decl:", stringDowncase(alStr(ty))))) == nil))) {
			return xaeExpandType(ty, smap, map[any]any{}, map[any]any{}, map[any]any{})
		} else {
			return ty
		}
	}()
	if (pairp(et) && alTruthy(xaeT12RefineP(et, smap, map[any]any{}))) {
		return xaeT15rUnalias(alHead(et), smap)
	} else {
		return et
	}
}

// Normalizes a raw container type to `(kind . elem)` (`kind` one of "list", "vec", "pvec"), expanding a named alias
// and stripping a refinement wrapper; returns nil for anything else (unknown, optional, map, or scalar types).
// local
func xaeT15rContOf(ty any, smap any) any {
	et := xaeT15rUnalias(ty, smap)
	if (!(pairp(et) && symbolp(alHead(et)) && (!(alHead(et) == nil)) && pairp(alTail(et)))) {
		return nil
	} else {
		hs := xaeUnbangTypeStr(alHead(et))
		if (alEqual(hs, "list") || alEqual(hs, "vec") || alEqual(hs, "pvec")) {
			return alCons(hs, alHead(alTail(et)))
		} else {
			return nil
		}
	}
}

// Projection of a `(pair A B)` type for `car`/`cdr`/`cadr`/`cddr`, or nil when `cty` is not a pair.
// local
func xaeT15rPairProj(h string, cty any, smap any) any {
	et := xaeT15rUnalias(cty, smap)
	if (pairp(et) &&
		alTruthy(xaeProperListP(et)) &&
		symbolp(alHead(et)) &&
		(!(alHead(et) == nil)) &&
		alEqual(xaeUnbangTypeStr(alHead(et)), "pair") &&
		(xaeProperListLenLoop(alTail(et), 0) == 2)) {
		if alEqual(h, "car") {
			return alHead(alTail(et))
		} else if alEqual(h, "cdr") {
			return nth(2, et)
		} else if alEqual(h, "cadr") {
			return xaeT15rProjRes("car", nth(2, et), smap, nil)
		} else if alEqual(h, "cddr") {
			return xaeT15rProjRes("cdr", nth(2, et), smap, nil)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Element type of a `(tuple T0 T1 ...)` at literal integer index `idx` (negative indices count from end), or nil.
// local
func xaeT15rTupleProj(h string, cty any, idx any, smap any) any {
	if (!((alEqual(h, "vec-ref") || alEqual(h, "at") || alEqual(h, "elt")) &&
		numberp(idx) &&
		(!f64p(idx)))) {
		return nil
	} else {
		et := xaeT15rUnalias(cty, smap)
		if (pairp(et) &&
			alTruthy(xaeProperListP(et)) &&
			symbolp(alHead(et)) &&
			(!(alHead(et) == nil)) &&
			alEqual(xaeUnbangTypeStr(alHead(et)), "tuple")) {
			ts := alTail(et)
			n := xaeProperListLenLoop(ts, 0)
			i := func() any { if (idx < 0) { return alWrap((idx + n)) }; return idx }()
			if ((i >= 0) && (i < n)) {
				return nth(i, ts)
			} else {
				return nil
			}
		} else {
			return nil
		}
	}
}

// Keyword string `":k"` of a literal quoted keyword expression `':k`, or nil.
// local
func xaeT15rLitKw(arg any) any {
	if (pairp(arg) &&
		symbolp(alHead(arg)) &&
		(!(alHead(arg) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(arg))), "quote") &&
		pairp(alTail(arg)) &&
		symbolp(alHead(alTail(arg))) &&
		(!(alHead(alTail(arg)) == nil))) {
		s := stringDowncase(alStr(alHead(alTail(arg))))
		if ((alLen(s) > 1) && (alAt(s, 0) == 58)) {
			return s
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Finds field descriptor `#(key opt-p ty)` matching keyword `k` in parsed record fields, or nil.
// local
func xaeT15rRecFind(flds any, k string) any {
	if (!pairp(flds)) {
		return nil
	} else if alEqual(alAt(alHead(flds), 0), k) {
		return alHead(flds)
	} else {
		return xaeT15rRecFind(alTail(flds), k)
	}
}

// Wraps `ty` in `(? ty)` unless it is already an option type.
// local
func xaeT15rWrapOpt(ty any, smap any) any {
	if (!(xaeT15UnwrapOptTy(ty, smap, 0) == nil)) {
		return ty
	} else {
		return []any{alSym("?"), ty}
	}
}

// Raw surface type for `(get|map-get|get-or|map-get-or m k [d])` on a `(record ...)` or typed `(map K V)`.
func xaeT15rMapRecRead(h string, args any, env any, ctx any) any {
	isOr := (alEqual(h, "get-or") || alEqual(h, "map-get-or"))
	n := xaeProperListLenLoop(args, 0)
	if (!(n == func() any { if alTruthy(isOr) { return 3 }; return 2 }())) {
		return nil
	} else {
		smap := alAt(ctx, 0)
		cty := xaeT15rUnalias(xaeT15InferRawTy(alHead(args), env, ctx), smap)
		if alTruthy(xaeT15RecordFormP(cty)) {
			kw := xaeT15rLitKw(alHead(alTail(args)))
			fld := func() any { if (kw == nil) { return nil }; return xaeT15rRecFind(alAt(xaeT15ParseRecord(cty), 1), kw) }()
			if (fld == nil) {
				return nil
			} else {
				ft := alAt(fld, 2)
				optP := alAt(fld, 1)
				if (!alTruthy(optP)) {
					return ft
				} else if ((!alTruthy(isOr)) || (nth(2, args) == nil)) {
					return xaeT15rWrapOpt(ft, smap)
				} else {
					dt := xaeT15InferRawTy(nth(2, args), env, ctx)
					if ((dt == nil) || alEqual(xaeT15TyNormStr(dt), xaeT15TyNormStr(ft))) {
						return ft
					} else {
						return nil
					}
				}
			}
		} else if (pairp(cty) &&
			alTruthy(xaeProperListP(cty)) &&
			symbolp(alHead(cty)) &&
			(!(alHead(cty) == nil)) &&
			alEqual(xaeUnbangTypeStr(alHead(cty)), "map") &&
			(xaeProperListLenLoop(alTail(cty), 0) == 2)) {
			vt := nth(2, cty)
			if ((!alTruthy(isOr)) || (nth(2, args) == nil)) {
				return xaeT15rWrapOpt(vt, smap)
			} else {
				dt := xaeT15InferRawTy(nth(2, args), env, ctx)
				if ((dt == nil) || alEqual(xaeT15TyNormStr(dt), xaeT15TyNormStr(vt))) {
					return vt
				} else {
					return nil
				}
			}
		} else {
			return nil
		}
	}
}

// Container kind each projection head accepts: "seq" (list or vec) or exactly one of "list", "vec", "pvec".
// local
func xaeT15rProjKind(h string) string {
	if (alEqual(h, "car") ||
		alEqual(h, "cadr") ||
		alEqual(h, "nth") ||
		alEqual(h, "cdr") ||
		alEqual(h, "cddr") ||
		alEqual(h, "reverse") ||
		alEqual(h, "list-head-or")) {
		return "list"
	} else if (alEqual(h, "elt") || alEqual(h, "at")) {
		return "seq"
	} else if (alEqual(h, "vec-ref") || alEqual(h, "vec-get-or")) {
		return "vec"
	} else {
		return "pvec"
	}
}

// True when projection `h` accepts a container of kind `k`.
// local
func xaeT15rKindOkP(h string, k string) bool {
	pk := xaeT15rProjKind(h)
	return (alEqual(pk, k) || (alEqual(pk, "seq") && (!(alEqual(k, "pvec")))))
}

// True for heads returning the container type itself rather than an element.
// local
func xaeT15rKeepContP(h string) bool {
	return (alEqual(h, "cdr") || alEqual(h, "cddr") || alEqual(h, "reverse"))
}

// True for `*-get-or` heads whose literal `nil` default makes the result optional.
// local
func xaeT15rGetorP(h string) bool {
	return (alEqual(h, "list-head-or") || alEqual(h, "vec-get-or") || alEqual(h, "pvec-get-or"))
}

// Result raw type of a container projection `h` given the container's raw type `cty`: the element type for element
// projections (`(? T)` for a `*-get-or` whose default `dflt-nil` is a literal nil), the list type itself for
// `cdr`/`cddr`/`reverse`, or pair component projections; nil when the container type is unknown or of the wrong kind.
// local
func xaeT15rProjRes(h string, cty any, smap any, dfltNil any) any {
	c := xaeT15rContOf(cty, smap)
	if (c == nil) {
		return xaeT15rPairProj(h, cty, smap)
	} else if (!(alTruthy(xaeT15rKindOkP(h, alHead(c))))) {
		return nil
	} else if alTruthy(xaeT15rKeepContP(h)) {
		return []any{alSym("list"), alTail(c)}
	} else if (alTruthy(dfltNil) && alTruthy(xaeT15rGetorP(h))) {
		return []any{alSym("?"), alTail(c)}
	} else {
		return alTail(c)
	}
}

// Container argument of projection `h` (`nth` takes the index first), or nil when the arity does not fit.
// local
func xaeT15rProjArg(h any, args any) any {
	n := xaeProperListLenLoop(args, 0)
	if ((n == 1) &&
		(alEqual(h, "car") ||
			alEqual(h, "cdr") ||
			alEqual(h, "cadr") ||
			alEqual(h, "cddr") ||
			alEqual(h, "reverse"))) {
		return alHead(args)
	} else if ((n == 2) && alEqual(h, "nth")) {
		return alHead(alTail(args))
	} else if ((n == 2) &&
		(alEqual(h, "at") ||
			alEqual(h, "elt") ||
			alEqual(h, "vec-ref") ||
			alEqual(h, "pvec-ref") ||
			alEqual(h, "list-head-or"))) {
		return alHead(args)
	} else if ((n == 3) && (alEqual(h, "vec-get-or") || alEqual(h, "pvec-get-or"))) {
		return alHead(args)
	} else {
		return nil
	}
}

// True when the `*-get-or` default (the last argument) is a literal nil.
// local
func xaeT15rDfltNilP(args any) bool {
	if (!pairp(args)) {
		return nil
	} else if (alTail(args) == nil) {
		return (alHead(args) == nil)
	} else {
		return xaeT15rDfltNilP(alTail(args))
	}
}

// Instantiates an accessor's declared field type for a generic struct from the argument's raw type `(S T ...)`;
// a monomorphic struct returns the field type unchanged and an uninstantiable generic one returns nil.
// local
func xaeT15rAccInst(ent any, aty any, ctx any) any {
	tps := alAt(ent, 1)
	if (tps == nil) {
		return alAt(ent, 2)
	} else if (pairp(aty) &&
		symbolp(alHead(aty)) &&
		(!(alHead(aty) == nil)) &&
		alEqual(stringDowncase(alStr(alHead(aty))), alAt(ent, 0)) &&
		(xaeProperListLenLoop(alTail(aty), 0) == xaeProperListLenLoop(tps, 0))) {
		return xaeT15SubstAndProj(alAt(ent, 2), xaeT15rZipMap(tps, alTail(aty), map[any]any{}), ctx, 0)
	} else {
		return nil
	}
}

// Zips parallel name and type lists into a substitution map.
// local
func xaeT15rZipMap(ks any, vs any, acc any) any {
	if ((!pairp(ks)) || (!pairp(vs))) {
		return acc
	} else {
		return xaeT15rZipMap(alTail(ks), alTail(vs), alPut(acc, alHead(ks), alHead(vs)))
	}
}

// True when raw inference has a projection rule for call head `h`: a container projection builtin or a registered
// struct accessor (callers have already ruled out local bindings and user definitions of `h`).
func xaeT15rRawHookP(h string, smap any) bool {
	return (alTruthy(xaeT15rProjHeadP(h)) || (!(alGet(smap, alSym(alCat("__t15_acc:", h))) == nil)))
}

// Raw surface type of a container projection or struct accessor call, or nil when the argument type is unknown.
func xaeT15rRawHook(h string, args any, env any, ctx any) any {
	smap := alAt(ctx, 0)
	if alTruthy(xaeT15rProjHeadP(h)) {
		ca := xaeT15rProjArg(h, args)
		if (ca == nil) {
			return nil
		} else {
			cty := xaeT15InferRawTy(ca, env, ctx)
			tt := func() any { if pairp(alTail(args)) { return xaeT15rTupleProj(h, cty, alHead(alTail(args)), smap) }; return nil }()
			if (!(tt == nil)) {
				return tt
			} else {
				return xaeT15rGetorAgree(h, xaeT15rProjRes(h, cty, smap, xaeT15rDfltNilP(args)), args, env, ctx)
			}
		}
	} else if (xaeProperListLenLoop(args, 0) == 1) {
		return xaeT15rAccInst(
			alGet(smap, alSym(alCat("__t15_acc:", h))),
			xaeT15InferRawTy(alHead(args), env, ctx),
			ctx,
		)
	} else {
		return nil
	}
}

// Keeps a `*-get-or` result type only when its non-nil default agrees with it (or has no inferred type); a default
// of another type is the compiler's type error, so the result stays unknown rather than steering resolution.
// local
func xaeT15rGetorAgree(h string, rt any, args any, env any, ctx any) any {
	if ((rt == nil) || (!alTruthy(xaeT15rGetorP(h))) || alTruthy(xaeT15rDfltNilP(args))) {
		return rt
	} else {
		dt := xaeT15InferRawTy(xaeT15rLast(args), env, ctx)
		if ((dt == nil) || alEqual(xaeT15TyNormStr(dt), xaeT15TyNormStr(rt))) {
			return rt
		} else {
			return nil
		}
	}
}

// True when the static audit types call head `h` by projection: it names the builtin or accessor itself.
func xaeT15rStaticHookP(h string, env any, ctx any) bool {
	return ((!(alHas(env, h))) &&
		(!(alHas(alAt(ctx, 4), h))) &&
		alTruthy(xaeT15rRawHookP(h, alAt(ctx, 0))))
}

// Static audit type of a projection call: the element (or list) of a typed container argument's static type, or the
// static form of an accessor's declared field type; arguments are audited first and unknown results stay `'any`.
func xaeT15rStaticHook(h string, args any, env any, ctx any) any {
	ca := func() any { if alTruthy(xaeT15rProjHeadP(h)) { return xaeT15rProjArg(h, args) }; return nil }()
	if (alTruthy(xaeT15rProjHeadP(h)) && (!(ca == nil))) {
		xaeT15rWalkOthers(args, ca, env, ctx)
		return xaeT15rStaticProj(h, xaeT15RecExprTy(ca, env, nil, ctx), xaeT15rDfltNilP(args))
	} else {
		xaeT15rWalkOthers(args, nil, env, ctx)
		rt := xaeT15InferRawTy(
			alCons(alSym(h), args),
			alMapGetOr(env, alSym("__raw_env"), map[any]any{}),
			ctx,
		)
		if (rt == nil) {
			return alSym("any")
		} else {
			return xaeT15StaticTy(rt, alAt(ctx, 0), map[any]any{})
		}
	}
}

// Audits every argument except the container argument `skip` (already audited by the caller).
// local
func xaeT15rWalkOthers(args any, skip any, env any, ctx any) any {
	if (!pairp(args)) {
		return true
	} else if ((!(skip == nil)) && alEq(alHead(args), skip)) {
		return xaeT15rWalkOthers(alTail(args), nil, env, ctx)
	} else {
		xaeT15RecExprTy(alHead(args), env, nil, ctx)
		return xaeT15rWalkOthers(alTail(args), skip, env, ctx)
	}
}

// Static projection of a container descriptor `#(cont kind elem)` mirroring `xae-t15r-proj-res`.
// local
func xaeT15rStaticProj(h string, st any, dfltNil any) any {
	if (!(vecp(st) && (alLen(st) >= 3) && alEq(alAt(st, 0), alSym("cont")))) {
		return alSym("any")
	} else if (!(alTruthy(xaeT15rKindOkP(h, alAt(st, 1))))) {
		return alSym("any")
	} else if alTruthy(xaeT15rKeepContP(h)) {
		if alEqual(alAt(st, 1), "list") {
			return st
		} else {
			return alSym("any")
		}
	} else if (alTruthy(dfltNil) && alTruthy(xaeT15rGetorP(h))) {
		return []any{alSym("opt"), alAt(st, 2)}
	} else {
		return alAt(st, 2)
	}
}

// Lowercase names of a parameterized impl's variables from `(a (b Trait ...) ...)`, as a set; malformed entries are
// skipped here and reported by the impl's own validation.
// local
func xaeT15rIvars(xs any, acc any) any {
	if (!pairp(xs)) {
		return acc
	} else if (symbolp(alHead(xs)) && (!(alHead(xs) == nil))) {
		return xaeT15rIvars(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(xs))), true))
	} else if (pairp(alHead(xs)) && symbolp(alHead(alHead(xs))) && (!(alHead(alHead(xs)) == nil))) {
		return xaeT15rIvars(alTail(xs), alPut(acc, stringDowncase(alStr(alHead(alHead(xs)))), true))
	} else {
		return xaeT15rIvars(alTail(xs), acc)
	}
}

// Expands type aliases at the head of `ty` without validating it (unknown names stay as written), letting the impl
// variables in `ivs` shadow aliases of the same name; depth-bounded so a cyclic alias cannot loop.
// local
func xaeT15rAliasHead(ty any, ivs any, smap any, d int64) any {
	hd := func() any {
		if (symbolp(ty) && (!(ty == nil))) {
			return ty
		} else if (pairp(ty) && alTruthy(xaeProperListP(ty)) && symbolp(alHead(ty)) && (!(alHead(ty) == nil))) {
			return alHead(ty)
		} else {
			return nil
		}
	}()
	low := func() any { if (hd == nil) { return "" }; return stringDowncase(alStr(hd)) }()
	al := func() any { if ((hd == nil) || alHas(ivs, low) || (d > 32)) { return nil }; return alGet(smap, alSym(alCat("__typ_alias:", low))) }()
	args := func() any { if pairp(ty) { return alTail(ty) }; return nil }()
	if (al == nil) {
		return ty
	} else if (!(xaeProperListLenLoop(alAt(al, 0), 0) == xaeProperListLenLoop(args, 0))) {
		return ty
	} else {
		return xaeT15rAliasHead(
			xaeT15SubstMany(alAt(al, 1), xaeT15rZipMap(alAt(al, 0), args, map[any]any{})),
			ivs,
			smap,
			alWrap((d + 1)),
		)
	}
}

// Rejects an impl whose target position is a structural record type, written directly or through an alias, with the
// native compiler's exact diagnostic (`xa-trmp-chk-rec-targets`) before any other impl validation; returns `args`.
func xaeT15rChkRecTargets(args any, smap any) any {
	isp := alAnd(
		xaeT15ImplParFormP(args),
		func() any {
			return (!(alTruthy(xaeImplPlainHdrP(alHead(args), smap))))
		},
	)
	hdr := func() any {
		if alTruthy(isp) {
			return alHead(alTail(args))
		} else if pairp(args) {
			return alHead(args)
		} else {
			return nil
		}
	}()
	ivs := func() any { if alTruthy(isp) { return xaeT15rIvars(alHead(args), map[any]any{}) }; return map[any]any{} }()
	if (pairp(hdr) && alTruthy(xaeProperListP(hdr))) {
		xaeT15rChkRecLoop(alTail(hdr), ivs, smap)
		return args
	} else {
		return args
	}
}

// Walks the target positions for `xae-t15r-chk-rec-targets`.
// local
func xaeT15rChkRecLoop(tys any, ivs any, smap any) bool {
	if (!pairp(tys)) {
		return true
	} else if alTruthy(xaeT15RecordFormP(xaeT15rAliasHead(alHead(tys), ivs, smap, 0))) {
		return xaeRaise("Impl error: a structural record type cannot be an impl target; wrap it in a struct")
	} else {
		return xaeT15rChkRecLoop(alTail(tys), ivs, smap)
	}
}

// Returns the audit context extended with slot 5, the variable set of the parameterized impl whose `(a (b Trait) ...)`
// list is `tpdecls`, so its method signatures read those variables as type variables, shadowing same-named aliases.
func xaeT15rCtxIvs(ctx any, tpdecls any) any {
	if (tpdecls == nil) {
		return ctx
	} else {
		return []any{
			alAt(ctx, 0),
			alAt(ctx, 1),
			alAt(ctx, 2),
			alAt(ctx, 3),
			alAt(ctx, 4),
			xaeT15rIvars(tpdecls, map[any]any{}),
		}
	}
}

// A method's own type-parameter set merged with the enclosing impl's variables (audit context slot 5).
func xaeT15rDefTpset(tpset any, ctx any) any {
	ivs := alVecGetOr(ctx, 5, map[any]any{})
	return xaeT15rAddKeys(mapKeys(ivs), tpset)
}

// Adds every key of `ks` to set `m`.
// local
func xaeT15rAddKeys(ks any, m any) any {
	if (!pairp(ks)) {
		return m
	} else {
		return xaeT15rAddKeys(alTail(ks), alPut(m, alHead(ks), true))
	}
}

// Rejects a definition whose declared scalar return type `want` receives a value whose type is one of its own rigid
// type variables (as the compiler's generic body check does): some tail of the body infers to a variable of `tpset`.
func xaeT15rChkRigidRet(want any, body any, env any, tpset any, ctx any) bool {
	if (!(stringp(want) && pairp(body))) {
		return true
	} else {
		tv := xaeT15rRigidTail(
			alCons(alSym("progn"), body),
			alMapGetOr(env, alSym("__raw_env"), map[any]any{}),
			tpset,
			ctx,
			0,
			alHas(env, "else"),
		)
		if (tv == nil) {
			return true
		} else {
			return xaeRaise(alCat("Type error: return expected ", want, ", got ", tv))
		}
	}
}

// Lowercase name of the first rigid type variable of `tpset` that a tail position of `e` (through `progn`, `let`,
// `let*`, both `if` branches and every `cond` clause) has as its raw inferred type, or nil. `eb` is true while a
// local binding named `else` is in scope, which makes an `(else ...)` clause an ordinary test.
// local
func xaeT15rRigidTail(e any, renv any, tpset any, ctx any, d int64, eb any) any {
	h := func() any { if (pairp(e) && alTruthy(xaeProperListP(e)) && symbolp(alHead(e)) && (!(alHead(e) == nil))) { return stringDowncase(alStr(alHead(e))) }; return "" }()
	if (d > 64) {
		return nil
	} else if (alEqual(h, "progn") && pairp(alTail(e))) {
		return xaeT15rRigidTail(xaeT15rLast(alTail(e)), renv, tpset, ctx, alWrap((d + 1)), eb)
	} else if ((alEqual(h, "let") || alEqual(h, "let*")) && pairp(alTail(e)) && pairp(alTail(alTail(e)))) {
		return xaeT15rRigidTail(
			xaeT15rLast(alTail(alTail(e))),
			xaeT15InferLetEnv(alHead(alTail(e)), renv, renv, alEqual(h, "let*"), ctx),
			tpset,
			ctx,
			alWrap((d + 1)),
			alOr(eb, func() any { return xaeT15rBindsElseP(alHead(alTail(e))) }),
		)
	} else if (alEqual(h, "if") && (xaeProperListLenLoop(alTail(e), 0) == 3)) {
		a := xaeT15rRigidTail(nth(2, e), renv, tpset, ctx, alWrap((d + 1)), eb)
		if (a == nil) {
			return xaeT15rRigidTail(nth(3, e), renv, tpset, ctx, alWrap((d + 1)), eb)
		} else {
			return a
		}
	} else if alEqual(h, "cond") {
		return xaeT15rRigidCls(alTail(e), renv, tpset, ctx, alWrap((d + 1)), eb)
	} else if (!(alEqual(h, ""))) {
		return xaeT15rTvOf(xaeT15InferRawTy(e, renv, ctx), tpset)
	} else if symbolp(e) {
		return xaeT15rTvOf(xaeT15InferRawTy(e, renv, ctx), tpset)
	} else {
		return nil
	}
}

// Checks the tail expression of each `cond` clause for `xae-t15r-rigid-tail`, stopping after an unconditional
// `(t ...)` / `(else ...)` clause: the clauses after it are dead and the compiler does not type them. An `else`
// test is unconditional only while no local binding named `else` is in scope (`eb`).
// local
func xaeT15rRigidCls(cls any, renv any, tpset any, ctx any, d int64, eb any) any {
	if (!pairp(cls)) {
		return nil
	} else {
		a := func() any { if (pairp(alHead(cls)) && pairp(alTail(alHead(cls)))) { return xaeT15rRigidTail(xaeT15rLast(alTail(alHead(cls))), renv, tpset, ctx, d, eb) }; return nil }()
		if (!(a == nil)) {
			return a
		} else if (pairp(alHead(cls)) && alTruthy(xaeT15rUncondTestP(alHead(alHead(cls)), eb))) {
			return nil
		} else {
			return xaeT15rRigidCls(alTail(cls), renv, tpset, ctx, d, eb)
		}
	}
}

// True for a `cond` test that always holds: `t`, or `else` when no local binding named `else` shadows it.
// local
func xaeT15rUncondTestP(c any, eb any) bool {
	return (alEq(c, true) ||
		((!alTruthy(eb)) && symbolp(c) && (!(c == nil)) && alEqual(stringDowncase(alStr(c)), "else")))
}

// True when a `let` / `let*` binding list (or a named `let`'s name) binds the name `else`.
// local
func xaeT15rBindsElseP(bnds any) bool {
	if (symbolp(bnds) && (!(bnds == nil))) {
		return alEqual(stringDowncase(alStr(bnds)), "else")
	} else if (!pairp(bnds)) {
		return nil
	} else if alTruthy(xaeT15rElseBinderP(alHead(bnds))) {
		return true
	} else {
		return xaeT15rBindsElseP(alTail(bnds))
	}
}

// True when one binding `(else v)`, `((else T) v)` or a bare `else` names `else`.
// local
func xaeT15rElseBinderP(b any) bool {
	lhs := func() any { if pairp(b) { return alHead(b) }; return b }()
	if (pairp(lhs) && symbolp(alHead(lhs)) && (!(alHead(lhs) == nil))) {
		return alEqual(stringDowncase(alStr(alHead(lhs))), "else")
	} else if (symbolp(lhs) && (!(lhs == nil))) {
		return alEqual(stringDowncase(alStr(lhs)), "else")
	} else {
		return nil
	}
}

// Lowercase name of raw type `rt` when it is a variable of `tpset`, else nil.
// local
func xaeT15rTvOf(rt any, tpset any) any {
	if (symbolp(rt) && (!(rt == nil)) && alHas(tpset, stringDowncase(alStr(rt)))) {
		return stringDowncase(alStr(rt))
	} else {
		return nil
	}
}

// Last element of a proper list.
// local
func xaeT15rLast(xs any) any {
	if pairp(alTail(xs)) {
		return xaeT15rLast(alTail(xs))
	} else {
		return alHead(xs)
	}
}

// Checks a new associated type name against the Section 3.2 namespace in the compiler's order and wording
// (`xa-trat-chk-name`): builtin type, trait type parameter, declared type or alias, another trait's method or
// associated type, then a duplicate in the same trait. Returns t when the name is free and raises otherwise.
func xaeT15rAssocClash(anm string, tname string, tpset any, smap any, seen any) bool {
	base := xaeBaseName(anm)
	mt := xaeTraitOfMethod(anm, smap)
	oat := alGet(smap, alSym(alCat("__trait_at:", anm)))
	what := func() any {
		if (alTruthy(xaeKnownTypeSymP(alSym(base))) || alEqual(base, "record")) {
			return alCat("builtin type ", base)
		} else if alHas(tpset, anm) {
			return alCat("type parameter ", anm)
		} else if ((!(alGet(smap, alSym(alCat("__stype:", anm))) == nil)) ||
			(!(alGet(smap, alSym(alCat("__dtype:", anm))) == nil)) ||
			(!(xaeLookupAlias(anm, smap) == nil))) {
			return alCat("type ", anm)
		} else if (!(mt == nil)) {
			return alCat("trait ", stringDowncase(alStr(mt)))
		} else if (!(oat == nil)) {
			return alCat("trait ", stringDowncase(alStr(alAt(oat, 0))))
		} else if alHas(seen, anm) {
			return xaeRaise(alCat("Trait error: duplicate associated type ", anm, " in trait ", tname))
		} else {
			return ""
		}
	}()
	if alEqual(what, "") {
		return true
	} else {
		return xaeRaise(alCat("Trait error: associated type ", anm, " of trait ", tname, " collides with ", what))
	}
}

// Binder wording of the compiler's unguarded record cast diagnostic (`xa-gtrec-chk-binder-cast`) for an audit flow
// context: `let binder`, `bind binder`, or `setq`.
func xaeT15rBinderWord(k AlSym) string {
	if alEq(k, alSym("bind")) {
		return "bind binder"
	} else if alEq(k, alSym("setq")) {
		return "setq"
	} else {
		return "let binder"
	}
}

// Compiler-style display of an impl's target tuple for diagnostics: the lone target as written, or the whole tuple.
func xaeT15rTgtDisp(targets any) string {
	return stringDowncase(xaeFormatSexp(func() any { if (pairp(targets) && (alTail(targets) == nil)) { return alHead(targets) }; return targets }()))
}

// Rejects the first expected required key that the actual record only has as optional.
func xaeT15rChkOptreq(ks any, aFm any, eFm any) bool {
	if (!pairp(ks)) {
		return true
	} else if (alHas(aFm, alHead(ks)) &&
		(!(alTruthy(alAt(alGet(eFm, alHead(ks)), 0)))) &&
		alTruthy(alAt(alGet(aFm, alHead(ks)), 0))) {
		return xaeRaise(alCat("Type error: optional record key ", alHead(ks), " cannot satisfy required key ", alHead(ks)))
	} else {
		return xaeT15rChkOptreq(alTail(ks), aFm, eFm)
	}
}

// Rejects the first expected key absent from the actual record: a required one always, an optional one when the
// open actual might hold it at another type.
func xaeT15rChkMissing(ks any, aCl any, aFm any, eFm any) bool {
	if (!pairp(ks)) {
		return true
	} else if alHas(aFm, alHead(ks)) {
		return xaeT15rChkMissing(alTail(ks), aCl, aFm, eFm)
	} else if (!(alTruthy(alAt(alGet(eFm, alHead(ks)), 0)))) {
		return xaeRaise(alCat("Type error: record is missing required key ", alHead(ks)))
	} else if (!alTruthy(aCl)) {
		return xaeRaise(alCat("Type error: open record may hold key ", alHead(ks), " at another type"))
	} else {
		return xaeT15rChkMissing(alTail(ks), aCl, aFm, eFm)
	}
}

// Rejects an associated type binding that names a variable the impl cannot declare, with the compiler's wording and
// walk order (`xa-trat-chk-bind-loop`): an effect variable such as `!e`, a row variable after `&open`, a symbolic
// `vec` length, or a constructor head that is neither builtin nor declared (`(i64 str)`, `(Foo i64)`). A `fn`
// parameter list is a list of types. Uniqueness annotations and plain symbols are left to the regular validation.
func xaeT15rChkBinding(x any, whole any, smap any) bool {
	h := func() any { if (pairp(x) && alTruthy(xaeProperListP(x)) && symbolp(alHead(x)) && (!(alHead(x) == nil))) { return stringDowncase(alStr(alHead(x))) }; return "" }()
	if (symbolp(x) && alTruthy(xaeEffSymShapeP(x))) {
		base := xaeUnbangTypeStr(x)
		if (alEqual(base, "pure") || alTruthy(xaeCapNameValidP(base))) {
			return true
		} else {
			return xaeT15rUndeclared(whole, x)
		}
	} else if (alEqual(h, "") || alEqual(h, "quote") || alEqual(alAt(h, 0), 33)) {
		return true
	} else if (alEqual(h, "fn") || alEqual(h, "function")) {
		if pairp(alHead(alTail(x))) {
			xaeT15rChkBindingList(alHead(alTail(x)), whole, smap)
		} else {
			xaeT15rChkBinding(alHead(alTail(x)), whole, smap)
		}
		return xaeT15rChkBindingList(alTail(alTail(x)), whole, smap)
	} else if alTruthy(xaeT15RecordHeadP(h)) {
		return xaeT15rChkBindingRec(alTail(x), whole, smap)
	} else if (alEqual(h, "dyn") && (xaeProperListLenLoop(x, 0) == 2)) {
		return xaeT15rChkBindingDyn(alHead(alTail(x)), whole, smap)
	} else if (!(xaeT15rVecnLen(x, h) == nil)) {
		n := alHead(xaeT15rVecnLen(x, h))
		if (!(numberp(n) && (!f64p(n)) && (n >= 0) && (n <= 1048576))) {
			return xaeT15rUndeclared(whole, n)
		} else if alEqual(h, "vec") {
			return xaeT15rChkBinding(alHead(alTail(x)), whole, smap)
		} else {
			return true
		}
	} else if alTruthy(xaeT15rBindHeadOkP(h, smap)) {
		return xaeT15rChkBindingList(alTail(x), whole, smap)
	} else {
		return xaeT15rUndeclared(whole, alHead(x))
	}
}

// Length slot of a length-indexed vector type, as the compiler's `xa-vecn-parse` reads one: `(list N)` for
// `(vec T N)` or a packed `(f64-vec N)` / `(i64-vec N)` / `(f32-vec N)` / `(i32-vec N)` / `(u8-vec N)` whose `N` is an
// integer literal or a plausible length name, else nil.
// local
func xaeT15rVecnLen(x any, h string) any {
	n := xaeProperListLenLoop(x, 0)
	if (alEqual(h, "vec") && (n == 3) && alTruthy(xaeT15rLenArgP(nth(2, x)))) {
		return []any{nth(2, x)}
	} else if ((alEqual(h, "f64-vec") ||
			alEqual(h, "i64-vec") ||
			alEqual(h, "f32-vec") ||
			alEqual(h, "i32-vec") ||
			alEqual(h, "u8-vec")) &&
		(n == 2) &&
		alTruthy(xaeT15rLenArgP(alHead(alTail(x))))) {
		return []any{alHead(alTail(x))}
	} else {
		return nil
	}
}

// True for a value that may sit in a vector length slot (`xa-vecn-len-arg-p`): an integer literal, or a symbol that
// is not an effect token, a reserved builtin type name or a numeric type name.
// local
func xaeT15rLenArgP(x any) bool {
	if numberp(x) {
		return (!f64p(x))
	} else if (!(symbolp(x) && (!(x == nil)))) {
		return nil
	} else {
		s := stringDowncase(alStr(x))
		return (!((alLen(s) == 0) || (alAt(s, 0) == 33) || alTruthy(xaeT15rReservedTypeNameP(s))))
	}
}

// The compiler's reserved builtin type names (`xa-builtin-type-name-p`) plus the numeric names `num` / `number`.
// local
func xaeT15rReservedTypeNameP(s string) bool {
	return alHas(xaeT15rStrSet(
		[]any{
			"any",
			"t",
			"nil",
			"_",
			"i64",
			"int",
			"fixnum",
			"f64",
			"float",
			"bool",
			"boolean",
			"str",
			"string",
			"sym",
			"symbol",
			"slice",
			"strbuf",
			"f64-vec",
			"i64-vec",
			"f32-vec",
			"i32-vec",
			"u8-vec",
			"vec",
			"vector",
			"pvec",
			"map",
			"pid",
			"pair",
			"list",
			"fn",
			"function",
			"values",
			"struct",
			"data",
			"type",
			"module",
			"import",
			"?",
			"tuple",
			"future",
			"or",
			"record",
			"num",
			"number",
		},
		map[any]any{},
	), s)
}

// Raises the compiler's undeclared-variable diagnostic for associated type binding `whole`.
// local
func xaeT15rUndeclared(whole any, x any) any {
	return xaeRaise(alCat("Type error: associated type binding ", xaeFormatSexp(whole), " names undeclared variable ", stringDowncase(func() any { if stringp(x) { return x }; return xaeFormatSexp(x) }())))
}

// Walks the elements of a compound binding type for `xae-t15r-chk-binding`.
// local
func xaeT15rChkBindingList(xs any, whole any, smap any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		xaeT15rChkBinding(alHead(xs), whole, smap)
		return xaeT15rChkBindingList(alTail(xs), whole, smap)
	}
}

// Walks a `(dyn spec)` associated type binding: verifies the trait exists and checks effect and `(= (A) Ty)` args.
// local
func xaeT15rChkBindingDyn(spec any, whole any, smap any) bool {
	if (symbolp(spec) && (!(spec == nil))) {
		tn := stringDowncase(alStr(spec))
		if (alGet(smap, alSym(alCat("__trait:", tn))) == nil) {
			return xaeRaise(alCat("Type error: unknown trait ", tn, " in a dyn type"))
		} else {
			return true
		}
	} else if (pairp(spec) &&
		alTruthy(xaeProperListP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		tn := stringDowncase(alStr(alHead(spec)))
		if (alGet(smap, alSym(alCat("__trait:", tn))) == nil) {
			return xaeRaise(alCat("Type error: unknown trait ", tn, " in a dyn type"))
		} else {
			return xaeT15rChkBindingDynArgs(alTail(spec), whole, smap)
		}
	} else {
		return xaeRaise(alCat("Type error: malformed dyn type ", xaeFormatSexp(spec)))
	}
}

// Checks effect arguments and `(= (A) Ty)` bindings inside a `(dyn (Trait ...))` associated type binding.
// local
func xaeT15rChkBindingDynArgs(xs any, whole any, smap any) bool {
	if (!pairp(xs)) {
		return true
	} else {
		a := alHead(xs)
		if (pairp(a) &&
			alTruthy(xaeProperListP(a)) &&
			(xaeProperListLenLoop(a, 0) == 3) &&
			symbolp(alHead(a)) &&
			(!(alHead(a) == nil)) &&
			alEqual(alStr(alHead(a)), "=")) {
			xaeT15rChkBinding(nth(2, a), whole, smap)
		} else if pairp(a) {
			xaeT15rChkBindingList(a, whole, smap)
		} else {
			xaeT15rChkBinding(a, whole, smap)
		}
		return xaeT15rChkBindingDynArgs(alTail(xs), whole, smap)
	}
}

// Walks the arguments of a `record` binding type: a row variable after `&open` is undeclared, field types are walked.
// local
func xaeT15rChkBindingRec(xs any, whole any, smap any) bool {
	if (!pairp(xs)) {
		return true
	} else if (symbolp(alHead(xs)) && alEqual(stringDowncase(alStr(alHead(xs))), "&open")) {
		if (pairp(alTail(xs)) && symbolp(alHead(alTail(xs))) && (!(alHead(alTail(xs)) == nil))) {
			return xaeT15rUndeclared(whole, alHead(alTail(xs)))
		} else {
			return true
		}
	} else if pairp(alHead(xs)) {
		xaeT15rChkBindingList(alTail(alHead(xs)), whole, smap)
		return xaeT15rChkBindingRec(alTail(xs), whole, smap)
	} else {
		return xaeT15rChkBindingRec(alTail(xs), whole, smap)
	}
}

// True for a constructor head a binding may apply: a builtin constructor (the compiler's `xa-builtin-type-ctor-p`)
// or a declared struct, data type, alias or associated type.
// local
func xaeT15rBindHeadOkP(h string, smap any) bool {
	return (alEqual(h, "vec") ||
		alEqual(h, "list") ||
		alEqual(h, "pvec") ||
		alEqual(h, "map") ||
		alEqual(h, "pair") ||
		alEqual(h, "values") ||
		alEqual(h, "struct") ||
		alEqual(h, "?") ||
		alEqual(h, "tuple") ||
		alEqual(h, "future") ||
		alEqual(h, "pid") ||
		alEqual(h, "or") ||
		(!(alGet(smap, alSym(alCat("__typ_decl:", h))) == nil)) ||
		(!(alGet(smap, alSym(alCat("__trait_at:", h))) == nil)) ||
		(!(xaeLookupAlias(h, smap) == nil)))
}

// Checks each method of a Wave-T15 impl against the trait signature instantiated at the impl's targets, as the
// compiler's `xa-tr-chk-params` and return check do: the trait type is alias-expanded with the trait parameters
// shadowing aliases, then instantiated through `submap`, and the impl type is expanded with the impl variables `btp`
// shadowing aliases. Positions whose trait type mentions an associated projection are left to resolution.
func xaeT15rChkMpSigs(dfs any, trec any, tname string, disp string, submap any, btp any, smap any) bool {
	if (!pairp(dfs)) {
		return true
	} else {
		d := alHead(dfs)
		rec := func() any {
			if (pairp(d) &&
				alTruthy(xaeProperListP(d)) &&
				pairp(alTail(d)) &&
				symbolp(alHead(alTail(d))) &&
				(!(alHead(alTail(d)) == nil))) {
				return xaeTraitMethodRec(alAt(trec, 2), stringDowncase(alStr(alHead(alTail(d)))))
			} else {
				return nil
			}
		}()
		if ((rec == nil) || (!pairp(alTail(alTail(d))))) {
			return xaeT15rChkMpSigs(alTail(dfs), trec, tname, disp, submap, btp, smap)
		} else {
			mlow := alAt(rec, 0)
			ttps := xaeT15rStrSet(xaeT15TrecTps(trec), map[any]any{})
			after := alTail(alTail(alTail(d)))
			xaeT15rChkMpParams(nth(2, d), alAt(rec, 1), mlow, tname, disp, ttps, submap, btp, smap)
			if (alTruthy(xaeReturnArrowP(after)) && pairp(alTail(after))) {
				xaeT15rChkMpOne(
					alHead(xaeSplitRetRefinement(alHead(alTail(after)), smap, btp)),
					alHead(xaeSplitRetRefinement(alAt(rec, 2), smap, ttps)),
					alCat("method ", mlow),
					"must return",
					tname,
					disp,
					ttps,
					submap,
					btp,
					smap,
					true,
				)
			} else {
				_ = true
			}
			return xaeT15rChkMpSigs(alTail(dfs), trec, tname, disp, submap, btp, smap)
		}
	}
}

// Checks impl parameters `ps` against trait parameter signatures `sigs` position by position.
// local
func xaeT15rChkMpParams(ps any, sigs any, mlow string, tname string, disp string, ttps any, submap any, btp any, smap any) bool {
	if ((!pairp(ps)) || (!pairp(sigs))) {
		return true
	} else if (!(pairp(alHead(ps)) &&
		symbolp(alHead(alHead(ps))) &&
		pairp(alTail(alHead(ps))) &&
		pairp(alHead(sigs)) &&
		pairp(alTail(alHead(sigs))))) {
		return xaeT15rChkMpParams(alTail(ps), alTail(sigs), mlow, tname, disp, ttps, submap, btp, smap)
	} else {
		xaeT15rChkMpOne(
			alHead(alTail(alHead(ps))),
			alHead(alTail(alHead(sigs))),
			alCat("parameter ", stringDowncase(alStr(alHead(alHead(ps)))), " of method ", mlow),
			"must have type",
			tname,
			disp,
			ttps,
			submap,
			btp,
			smap,
			nil,
		)
		return xaeT15rChkMpParams(alTail(ps), alTail(sigs), mlow, tname, disp, ttps, submap, btp, smap)
	}
}

// Compares one impl signature type with the instantiated trait type (effect arguments covariant, as for N = 1).
// local
func xaeT15rChkMpOne(actual any, expected any, pre string, verb string, tname string, disp string, ttps any, submap any, btp any, smap any, isRet bool) bool {
	if (alTruthy(xaeT15HasOpenTyP(expected, map[any]any{}, smap)) ||
		(!alTruthy(xaeTypeTreeProperP([]any{actual}))) ||
		(!alTruthy(xaeTypeTreeProperP([]any{expected})))) {
		return true
	} else {
		want := xaeImplSigType(
			xaeT15SubstMany(
				xaeExpandType(
					xaeT15rStripRefine(expected, smap, ttps),
					smap,
					ttps,
					map[any]any{},
					map[any]any{},
				),
				submap,
			),
			smap,
			btp,
		)
		got := xaeImplSigType(xaeT15rStripRefine(actual, smap, btp), smap, btp)
		if alTruthy(func() any { if alTruthy(isRet) { return xaeTyFlowsP(got, want, smap) }; return xaeTyFlowsP(want, got, smap) }()) {
			return true
		} else {
			return xaeRaise(alCat("Impl error: ", pre, " of trait ", tname, " for ", disp, " ", verb, " ", xaeFormatSexp(want)))
		}
	}
}

// Base type of an inline refinement type `(T v pred)` (the refinement is a contract, not part of the signature the
// impl checks compare, as the compiler's refinement desugaring leaves it); any other type is returned unchanged.
func xaeT15rStripRefine(ty any, smap any, tpset any) any {
	if alTruthy(xaeT12RefineP(ty, smap, tpset)) {
		return alHead(ty)
	} else {
		return ty
	}
}

