// [Alien pure view (go) | 158 fns, 0 structs | 0 effectful]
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
func alDel(m any, k any) map[any]any {
	mp, ok := m.(map[any]any)
	if !ok { panic("map-del: expected map") }
	out := make(map[any]any, len(mp))
	for mk, mv := range mp { if mk != k { out[mk] = mv } }
	return out
}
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

// Return true when a lowercased name (without leading `!`) is an FBIP unique container base type.
func xarT18bFbipBaseP(nm string) bool {
	return (alTruthy(xarStrEq2(nm, "vec", "map")) ||
		alTruthy(xarStrEq2(nm, "record", "strbuf")) ||
		alTruthy(xarStrEq2(nm, "i64-vec", "f64-vec")) ||
		alTruthy(xarStrEq2(nm, "f32-vec", "i32-vec")) ||
		alTruthy(xarStrEq2(nm, "u8-vec", "pvec")))
}

// Return true when `x` is an effect symbol (`!pure`, `!cap`, or `!e`), excluding `!`-prefixed FBIP types.
func xarT18bEffSymP(x any) bool {
	return (symbolp(x) &&
		(!(x == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return ((alLen(s) > 1) && (alAt(s, 0) == 33) && (!(alTruthy(xarT18bFbipBaseP(alSub(s, 1, alLen(s)))))))
		}()))
}

// Return true when `x` is a trait/impl/constraint effect argument: `!e`, `!pure`, `!cap`, or `(!cap ...)`.
func xarT18bEffArgP(x any) bool {
	return (alTruthy(xarT18bEffSymP(x)) ||
		(pairp(x) && alTruthy(xarProperListP(x)) && alTruthy(xarAllP(x, xarT18bEffSymP))))
}

// Remove all effect arguments from a trait target, supertrait, or constraint argument list.
func xarT18bStripEffArgs(xs any) any {
	return xarFilter(
		xs,
		func(x any) any {
			return (!alTruthy(xarT18bEffArgP(x)))
		},
	)
}

// Recognize a parameterized impl parameter list, including T18B `!e` effect vars and `:where` tails.
func xarT18bImplConsShapeP(x any) bool {
	return (pairp(x) && alTruthy(xarProperListP(x)) && alTruthy(xarT18bImplConsTailP(x)))
}

// Walk a parameterized impl header list, validating bare params, shorthand groups, and an optional `:where` tail.
// local
func xarT18bImplConsTailP(xs any) bool {
	if (xs == nil) {
		return true
	} else if (!pairp(xs)) {
		return nil
	} else if alEq(alHead(xs), alSym(":where")) {
		return (pairp(alTail(xs)) &&
			alTruthy(xarAllP(
				alTail(xs),
				func(c any) any {
					return alAnd(
						pairp(c),
						func() any {
							return alAnd(xarProperListP(c), func() any { return (symbolp(alHead(c)) && pairp(alTail(c))) })
						},
					)
				},
			)))
	} else if (symbolp(alHead(xs)) && (!alTruthy(xarT15KeywordP(alHead(xs))))) {
		return xarT18bImplConsTailP(alTail(xs))
	} else if (pairp(alHead(xs)) &&
		alTruthy(xarProperListP(alHead(xs))) &&
		symbolp(alHead(alHead(xs))) &&
		alTruthy(xarAllSymsP(alTail(alHead(xs))))) {
		return xarT18bImplConsTailP(alTail(xs))
	} else {
		return nil
	}
}

// Extract normalized non-effect type parameters from a parameterized impl header, stopping at `:where`.
func xarT18bImplParams(f any) any {
	if (!alTruthy(xarT15ParamImplP(f))) {
		return nil
	} else {
		return xarT18bImplParamsLoop(alHead(alTail(f)), nil)
	}
}

// Collect normalized `(var Trait...)` impl type-parameter entries while skipping `!e` and stopping at `:where`.
// local
func xarT18bImplParamsLoop(xs any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if alEq(alHead(xs), alSym(":where")) {
		return reverse(acc)
	} else if alTruthy(xarT18bEffSymP(alHead(xs))) {
		return xarT18bImplParamsLoop(alTail(xs), acc)
	} else {
		return xarT18bImplParamsLoop(
			alTail(xs),
			alCons(func() any { if pairp(alHead(xs)) { return alHead(xs) }; return []any{alHead(xs)} }(), acc),
		)
	}
}

// Recognize a `(dyn <spec>)` existential type expression.
func xarT18bDynTypeP(ty any) bool {
	return (pairp(ty) &&
		alTruthy(xarProperListP(ty)) &&
		symbolp(alHead(ty)) &&
		alEqual(stringDowncase(alStr(alHead(ty))), "dyn") &&
		pairp(alTail(ty)) &&
		(alTail(alTail(ty)) == nil))
}

// Recognize a `(pack-dyn <spec> <expr>)` existential coercion form.
func xarT18bPackDynP(e any) bool {
	return (pairp(e) &&
		alTruthy(xarProperListP(e)) &&
		symbolp(alHead(e)) &&
		alEqual(stringDowncase(alStr(alHead(e))), "pack-dyn") &&
		pairp(alTail(e)) &&
		pairp(alTail(alTail(e))) &&
		(alTail(alTail(alTail(e))) == nil))
}

// Recognize renderer-internal T18B `dyn` pack and call markers.
func xarT18bDynFormP(h string) bool {
	return xarStrEq2(h, "__xar_t18b_dyn_pack", "__xar_t18b_dyn_call")
}

// Return the inferred Alien type carried by a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` marker.
func xarT18bMarkerTy(e any) any {
	if (pairp(e) && symbolp(alHead(e)) && pairp(alTail(e)) && pairp(alHead(alTail(e)))) {
		hn := alStr(alHead(e))
		meta := alHead(alTail(e))
		if alEqual(hn, "__xar_t18b_dyn_pack") {
			return nth(3, meta)
		} else if alEqual(hn, "__xar_t18b_dyn_call") {
			return nth(4, meta)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Walk child expressions of a `__xar_t18b_dyn_pack` or `__xar_t18b_dyn_call` inside `xar-t15-expr`.
func xarT18bWalkT15Dyn(x any, walkFn any) (any, any) {
	return alCons(alHead(x), alCons(alHead(alTail(x)), xarMapList(alTail(alTail(x)), walkFn))), xarT18bMarkerTy(x)
}

// Recognize an associated-type binding `(= (Assoc) T)` inside a `dyn` spec.
// local
func xarT18bDynAssocP(x any) bool {
	return (pairp(x) &&
		alTruthy(xarProperListP(x)) &&
		alEq(alHead(x), alSym("=")) &&
		(xarProperListLen(x) == 3) &&
		pairp(alHead(alTail(x))) &&
		alTruthy(xarProperListP(alHead(alTail(x)))) &&
		symbolp(caar(alTail(x))) &&
		(alTail(alHead(alTail(x))) == nil))
}

// Check whether an effect argument list contains the forbidden `!dyn` capability.
// local
func xarT18bHasBangDynP(e any) bool {
	if symbolp(e) {
		return alEqual(stringDowncase(alStr(e)), "!dyn")
	} else if pairp(e) {
		return (alTruthy(xarT18bHasBangDynP(alHead(e))) || alTruthy(xarT18bHasBangDynP(alTail(e))))
	} else {
		return nil
	}
}

// Partition trailing items of `(Trait E ... (= (Assoc) T) ...)` into effect args and assoc bindings.
// local
func xarT18bParseDynItems(xs any, effs any, assocs any) any {
	if (xs == nil) {
		return alValues(true, reverse(effs), reverse(assocs), "")
	} else if alTruthy(xarT18bDynAssocP(alHead(xs))) {
		a := alHead(xs)
		return xarT18bParseDynItems(alTail(xs), effs, alCons(alCons(caar(alTail(a)), nth(2, a)), assocs))
	} else if alTruthy(xarT18bEffArgP(alHead(xs))) {
		if alTruthy(xarT18bHasBangDynP(alHead(xs))) {
			return alValues(nil, nil, nil, "!dyn is not a valid effect argument")
		} else {
			return xarT18bParseDynItems(alTail(xs), alCons(alHead(xs), effs), assocs)
		}
	} else {
		return alValues(nil, nil, nil, alCat("invalid dyn argument ", formatSexp(alHead(xs))))
	}
}

// Parse a `dyn-spec` (`Trait` or `(Trait E ... (= (Assoc) T) ...)`) into `(values ok trait-sym effs assocs err)`.
func xarT18bParseDynSpec(spec any) any {
	if (symbolp(spec) && (!(spec == nil)) && (!(alEq(spec, true)))) {
		return alValues(true, spec, nil, nil, "")
	} else if (pairp(spec) &&
		alTruthy(xarProperListP(spec)) &&
		symbolp(alHead(spec)) &&
		(!(alHead(spec) == nil))) {
		ok, effs, assocs, err := xarT18bParseDynItems(alTail(spec), nil, nil)
		return alValues(ok, alHead(spec), effs, assocs, err)
	} else {
		return alValues(nil, nil, nil, nil, alCat("malformed dyn spec ", formatSexp(spec)))
	}
}

// Build a lowercased `assoc-name -> type` lookup map from parsed `dyn` associated-type bindings.
func xarT18bAssocBindMap(assocs any, acc any) any {
	if (!pairp(assocs)) {
		return acc
	} else {
		return xarT18bAssocBindMap(
			alTail(assocs),
			alPut(acc, stringDowncase(alStr(alHead(alHead(assocs)))), alTail(alHead(assocs))),
		)
	}
}

// Return the list of erased effect-parameter symbols recorded on a trait form, or `nil`.
func xarT18bTraitEffs(f any) any {
	if (!(pairp(f) && pairp(alTail(alTail(f))))) {
		return nil
	} else {
		hit := alHead(xarFilter(
			alTail(alTail(f)),
			func(x any) any {
				return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), ":alien-eff-params"))
			},
		))
		if (hit == nil) {
			return nil
		} else {
			return alTail(hit)
		}
	}
}

// Format a sanitized single-line effect-parameter comment for a trait declaration, or `""` when none were erased.
func xarT18bTraitEffComment(f any, pfx string) string {
	es := xarT18bTraitEffs(f)
	if (es == nil) {
		return ""
	} else {
		raw := stringJoin(
			xarMapList(
				es,
				func(e any) any {
					return alStr(e)
				},
			),
			" ",
		)
		isBlk := alEqual(pfx, " * ")
		return alCat(pfx, "Effects: ", xarCppSanitizeComment(raw, isBlk), "\n")
	}
}

// Return true when a trait form was marked `(:alien-t18b-dyn)` by the T18B pre-pass.
func xarT18bTraitIsDynP(f any) bool {
	return (pairp(f) &&
		pairp(alTail(alTail(f))) &&
		(!(alHead(xarFilter(
			alTail(alTail(f)),
			func(x any) any {
				return (pairp(x) && symbolp(alHead(x)) && alEqual(alStr(alHead(x)), ":alien-t18b-dyn"))
			},
		)) == nil)))
}

// Return true when a trait form resolved via `tkey` in `stbl` is marked `(:alien-t18b-dyn)`.
func xarT18bTkeyIsDynP(tkey string, stbl any) bool {
	tf := xarTraitFormOf(tkey, stbl)
	return ((!(tf == nil)) && alTruthy(xarT18bTraitIsDynP(tf)))
}

// Return true when a raw method name in `env`/`stbl` belongs to a dyn-used trait.
func xarT18bMethodIsDynP(raw string, env any, stbl any) bool {
	if (stbl == nil) {
		return nil
	} else {
		tl, _ := xarMethodTraitIn(raw, env, stbl)
		return ((!(tl == nil)) && alTruthy(xarT18bTkeyIsDynP(tl, stbl)))
	}
}

// Collect all methods of trait `tkey` and its transitive supertraits in canonical DFS pre-order
// (first-visit deduplication per Design Section 4.3), returning `((owner-tkey . method-decl) ...)`.
func xarT18bDynAllMethods(tkey string, stbl any) any {
	ms, _ := xarT18bDynMethodsDfs(tkey, stbl, map[any]any{}, nil)
	return reverse(ms)
}

// Recursive DFS pre-order collector over a trait and its `:super` headers using `stbl`.
// local
func xarT18bDynMethodsDfs(tkey string, stbl any, seen any, acc any) (any, any) {
	if ((tkey == nil) || alHas(seen, tkey)) {
		return acc, seen
	} else {
		tf := xarTraitFormOf(tkey, stbl)
		if (tf == nil) {
			return acc, alPut(seen, tkey, true)
		} else {
			seen1 := alPut(seen, tkey, true)
			acc1 := xarT18bAddOwnerMethods(tkey, xarTraitMethods(tf), acc)
			skeys := xarMapList(
				xarTraitSuperRaws(tf),
				func(r any) any {
					return xarT18bResolveKeyInMod(r, xarKeyMod(tkey), stbl)
				},
			)
			return xarT18bDynMethodsSupers(skeys, stbl, seen1, acc1)
		}
	}
}

// Prepend `(owner-tkey . method-decl)` pairs onto `acc` in declaration order.
// local
func xarT18bAddOwnerMethods(tkey string, ms any, acc any) any {
	if (ms == nil) {
		return acc
	} else {
		return xarT18bAddOwnerMethods(tkey, alTail(ms), alCons(alCons(tkey, alHead(ms)), acc))
	}
}

// Visit supertrait keys left-to-right for `xar-t18b-dyn-methods-dfs`.
// local
func xarT18bDynMethodsSupers(skeys any, stbl any, seen any, acc any) (any, any) {
	if (skeys == nil) {
		return acc, seen
	} else {
		acc1, seen1 := xarT18bDynMethodsDfs(alHead(skeys), stbl, seen, acc)
		return xarT18bDynMethodsSupers(alTail(skeys), stbl, seen1, acc1)
	}
}

// Resolve a supertrait name relative to `tmod` in `stbl`.
// local
func xarT18bResolveKeyInMod(raw string, tmod any, stbl any) string {
	low := stringDowncase(raw)
	if (bytesFindByte(low, 0, 47) >= 0) {
		return low
	} else if ((!(tmod == nil)) && (!(xarTraitFormOf(alCat(tmod, "/", low), stbl) == nil))) {
		return alCat(tmod, "/", low)
	} else {
		return low
	}
}

// Fast AST scan returning true when `forms` contains any T18B trait effect, impl effect, `:where` effect,
// `(dyn ...)`, or `(pack-dyn ...)` construct.
func xarT18bActiveP(todo any) bool {
	if (!pairp(todo)) {
		return nil
	} else {
		x := alHead(todo)
		rest := alTail(todo)
		if (!pairp(x)) {
			return xarT18bActiveP(rest)
		} else if (symbolp(alHead(x)) && alTruthy(xarStrEq2(alStr(alHead(x)), "quote", "quasiquote"))) {
			return xarT18bActiveP(rest)
		} else if (alTruthy(xarT18bDynTypeP(x)) || alTruthy(xarT18bPackDynP(x))) {
			return true
		} else if (alTruthy(xarTraitFormP(x)) && alTruthy(xarT18bTraitHasEffP(x))) {
			return true
		} else if (alTruthy(xarImplFormP(x)) && alTruthy(xarT18bImplHasEffP(x))) {
			return true
		} else if (symbolp(alHead(x)) &&
			alTruthy(xarT15DefHeadP(alHead(x))) &&
			pairp(alTail(x)) &&
			alTruthy(xarT18bHdrHasWhereEffP(alHead(alTail(x))))) {
			return true
		} else {
			return xarT18bActiveP(xarPushListRev(x, rest))
		}
	}
}

// Check whether a trait header or `:super` spec carries any effect parameter or effect argument.
// local
func xarT18bTraitHasEffP(f any) bool {
	return ((pairp(alHead(alTail(f))) && alTruthy(xarT18bAnyP(alTail(alHead(alTail(f))), xarT18bEffSymP))) ||
		alTruthy(xarT18bAnyP(
			xarTraitSupers(f),
			func(s any) any {
				return alAnd(pairp(s), func() any { return xarT18bAnyP(alTail(s), xarT18bEffArgP) })
			},
		)))
}

// Check whether any list element satisfies predicate `pred`.
// local
func xarT18bAnyP(xs any, pred any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(pred(alHead(xs))) {
		return true
	} else {
		return xarT18bAnyP(alTail(xs), pred)
	}
}

// Check whether an impl form carries effect parameters, `:where`, or target effect arguments.
// local
func xarT18bImplHasEffP(f any) bool {
	return (alTruthy(xarT18bAnyP(xarT15ImplTypes(f), xarT18bEffArgP)) ||
		(alTruthy(xarT15ParamImplP(f)) &&
			alTruthy(xarT18bAnyP(
				alHead(alTail(f)),
				func(p any) any {
					return alOr(alEq(p, alSym(":where")), func() any { return xarT18bEffSymP(p) })
				},
			))))
}

// Check whether a `def` header's `:where` tail carries any effect argument.
// local
func xarT18bHdrHasWhereEffP(hdr any) bool {
	cs := xarT15Where(hdr)
	return ((!(cs == nil)) &&
		alTruthy(xarT18bAnyP(
			cs,
			func(c any) any {
				return alAnd(
					pairp(c),
					func() any {
						return alAnd(
							(!(alEq(alHead(c), alSym("=")))),
							func() any {
								return xarT18bAnyP(alTail(c), xarT18bEffArgP)
							},
						)
					},
				)
			},
		)))
}

// Attach lexical module scope to a raw declaration name unless already slash-qualified.
// local
func xarT18bScopeKey(scope string, raw string) string {
	low := stringDowncase(raw)
	if (alEqual(scope, "") || (bytesFindByte(low, 0, 47) >= 0)) {
		return low
	} else {
		return alCat(scope, "/", low)
	}
}

// Resolve a trait name within `scope` against an indexed trait map `tmap`.
// local
func xarT18bResolveTkey(raw string, scope string, tmap any) string {
	low := stringDowncase(raw)
	loc := func() any { if alEqual(scope, "") { return low }; return alCat(scope, "/", low) }()
	if (bytesFindByte(low, 0, 47) >= 0) {
		return low
	} else if alHas(tmap, loc) {
		return loc
	} else {
		return low
	}
}

// Index every `trait` form in `forms` (including inside inline modules) by canonical scope key.
// local
func xarT18bIndexTraits(forms any, scope string, acc any) any {
	if (!pairp(forms)) {
		return acc
	} else {
		f := alHead(forms)
		if (pairp(f) &&
			symbolp(alHead(f)) &&
			alEqual(alStr(alHead(f)), "module") &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f)))) {
			return xarT18bIndexTraits(
				alTail(forms),
				scope,
				xarT18bIndexTraits(alTail(alTail(f)), xarT18bScopeKey(scope, alStr(alHead(alTail(f)))), acc),
			)
		} else if alTruthy(xarTraitFormP(f)) {
			traw, _ := xarTraitHdr(f)
			return xarT18bIndexTraits(alTail(forms), scope, alPut(acc, xarT18bScopeKey(scope, traw), f))
		} else {
			return xarT18bIndexTraits(alTail(forms), scope, acc)
		}
	}
}

// Value type parameters of a trait header (with effect parameters removed).
// local
func xarT18bTraitVparams(tf any) any {
	if pairp(alHead(alTail(tf))) {
		return xarFilter(
			alTail(alHead(alTail(tf))),
			func(p any) any {
				return (!alTruthy(xarT18bEffSymP(p)))
			},
		)
	} else {
		return nil
	}
}

// Effect parameter symbols of a trait header.
// local
func xarT18bTraitEparams(tf any) any {
	if pairp(alHead(alTail(tf))) {
		return xarFilter(alTail(alHead(alTail(tf))), xarT18bEffSymP)
	} else {
		return nil
	}
}

// True when trait `tf` stays a Wave-T15 trait after effect erasure (>= 2 value params or >= 1 associated type).
// local
func xarT18bTraitIsT15P(tf any) bool {
	return ((!(tf == nil)) && (pairp(alTail(xarT18bTraitVparams(tf))) || pairp(xarT15Assocs(tf))))
}

// Check whether raw type expression `ty` mentions lowercased symbol `tv` outside associated-type projections in `aset`.
// local
func xarT18bTyMentionsP(ty any, tv string, aset any) bool {
	if symbolp(ty) {
		_, nm := xarStripBang(stringDowncase(alStr(ty)))
		return alEqual(nm, tv)
	} else if (pairp(ty) &&
		symbolp(alHead(ty)) &&
		(!(aset == nil)) &&
		alHas(aset, stringDowncase(alStr(alHead(ty))))) {
		return nil
	} else if pairp(ty) {
		return (alTruthy(xarT18bTyMentionsP(alHead(ty), tv, aset)) ||
			alTruthy(xarT18bTyMentionsP(alTail(ty), tv, aset)))
	} else {
		return nil
	}
}

// Check object safety rules O2 and O3 on each method of trait `tf` with Self variable `tv` and assoc set `aset`.
// local
func xarT18bChkMethodsSafe(ms any, tv string, aset any) string {
	if (!pairp(ms)) {
		return ""
	} else {
		d := alHead(ms)
		mraw, params, hasRet, ret := xarTraitMethodParts(d)
		if (!pairp(params)) {
			return alCat("method ", mraw, " does not take Self as its first parameter")
		} else {
			_, ht0, ty0 := xarSplitTypedItem(alHead(params))
			if (!(alTruthy(ht0) && symbolp(ty0) && alEqual(stringDowncase(alStr(ty0)), tv))) {
				return alCat("method ", mraw, " does not take Self as its first parameter")
			} else if alTruthy(xarT18bAnyP(
				alTail(params),
				func(p any) any {
					_, htp, typ := xarSplitTypedItem(p)
					return alAnd(htp, func() any { return xarT18bTyMentionsP(typ, tv, aset) })
				},
			)) {
				return alCat("method ", mraw, " mentions Self outside its receiver")
			} else if (alTruthy(hasRet) && alTruthy(xarT18bTyMentionsP(ret, tv, aset))) {
				return alCat("method ", mraw, " mentions Self outside its receiver")
			} else {
				return xarT18bChkMethodsSafe(alTail(ms), tv, aset)
			}
		}
	}
}

// Validate object safety (O1-O4) for trait `tkey` and its transitive supertraits; returns `""` on ok or error reason.
// local
func xarT18bChkObjSafe(tkey string, tmap any, seen any) string {
	if alHas(seen, tkey) {
		return ""
	} else {
		tf := alGet(tmap, tkey)
		if (tf == nil) {
			return ""
		} else {
			vps := xarT18bTraitVparams(tf)
			if (!(pairp(vps) && (alTail(vps) == nil))) {
				return alCat("it has ", alStr(xarProperListLen(vps)), " type parameters (dyn needs exactly one)")
			} else {
				tv := stringDowncase(alStr(alHead(vps)))
				as := xarT18bTraitAllAssocs(tkey, tmap, map[any]any{}, nil)
				aset := xarTparamStrsToSet(
					xarMapList(
						as,
						func(a any) any {
							return stringDowncase(alStr(a))
						},
					),
					map[any]any{},
				)
				merr := xarT18bChkMethodsSafe(xarTraitMethods(tf), tv, aset)
				if (alLen(merr) > 0) {
					return merr
				} else {
					return xarT18bChkSupersSafe(
						xarTraitSuperRaws(tf),
						alOr(xarKeyMod(tkey), func() any { return "" }),
						tmap,
						alPut(seen, tkey, true),
					)
				}
			}
		}
	}
}

// Validate object safety on every supertrait in `raws`.
// local
func xarT18bChkSupersSafe(raws any, scope string, tmap any, seen any) string {
	if (!pairp(raws)) {
		return ""
	} else {
		sk := xarT18bResolveTkey(alHead(raws), scope, tmap)
		err := xarT18bChkObjSafe(sk, tmap, seen)
		if (alLen(err) > 0) {
			return alCat("supertrait ", alHead(raws), " is not object safe (", err, ")")
		} else {
			return xarT18bChkSupersSafe(alTail(raws), scope, tmap, seen)
		}
	}
}

// Collect all associated-type names declared on `tkey` and its transitive supertraits.
// local
func xarT18bTraitAllAssocs(tkey string, tmap any, seen any, acc any) any {
	if alHas(seen, tkey) {
		return acc
	} else {
		tf := alGet(tmap, tkey)
		if (tf == nil) {
			return acc
		} else {
			seen1 := alPut(seen, tkey, true)
			acc1 := xarRevAppend(
				xarMapList(
					xarT15Assocs(tf),
					func(a any) any {
						return alHead(alTail(a))
					},
				),
				acc,
			)
			scope := alOr(xarKeyMod(tkey), func() any { return "" })
			return xarT18bTraitAllAssocsSupers(xarTraitSuperRaws(tf), scope, tmap, seen1, acc1)
		}
	}
}

// Accumulate associated types across supertrait names.
// local
func xarT18bTraitAllAssocsSupers(raws any, scope string, tmap any, seen any, acc any) any {
	if (!pairp(raws)) {
		return acc
	} else {
		sk := xarT18bResolveTkey(alHead(raws), scope, tmap)
		return xarT18bTraitAllAssocsSupers(
			alTail(raws),
			scope,
			tmap,
			seen,
			xarT18bTraitAllAssocs(sk, tmap, seen, acc),
		)
	}
}

// Mark `tkey` and all its transitive supertraits in `dset` as dyn-used.
// local
func xarT18bMarkDynClosure(tkey string, tmap any, dset any) any {
	if alHas(dset, tkey) {
		return dset
	} else {
		tf := alGet(tmap, tkey)
		dset1 := alPut(dset, tkey, true)
		if (tf == nil) {
			return dset1
		} else {
			return xarT18bMarkDynSupers(
				xarTraitSuperRaws(tf),
				alOr(xarKeyMod(tkey), func() any { return "" }),
				tmap,
				dset1,
			)
		}
	}
}

// Mark every supertrait in `raws` as dyn-used.
// local
func xarT18bMarkDynSupers(raws any, scope string, tmap any, dset any) any {
	if (!pairp(raws)) {
		return dset
	} else {
		return xarT18bMarkDynSupers(
			alTail(raws),
			scope,
			tmap,
			xarT18bMarkDynClosure(xarT18bResolveTkey(alHead(raws), scope, tmap), tmap, dset),
		)
	}
}

// Validate one `dyn-spec` and register its trait (and supertraits) in `dset`. As in the compiler, a `(dyn X)` list
// whose `X` names no declared trait (a binding of a variable named `dyn`) is not a dyn type and is skipped.
// local
func xarT18bValidateDynSpec(spec any, scope string, lang string, tmap any, dset any) any {
	ok, tsym, _, assocs, _ := xarT18bParseDynSpec(spec)
	if ((!alTruthy(ok)) || (!(alHas(tmap, xarT18bResolveTkey(alStr(tsym), scope, tmap))))) {
		return dset
	} else {
		tkey := xarT18bResolveTkey(alStr(tsym), scope, tmap)
		oerr := xarT18bChkObjSafe(tkey, tmap, map[any]any{})
		if (alLen(oerr) > 0) {
			panic(alCat("render: (dyn ", alStr(tsym), ") is not supported in ", lang, ": trait ", alStr(tsym), " is not object safe (", oerr, ")"))
		} else {
			allAs := xarT18bTraitAllAssocs(tkey, tmap, map[any]any{}, nil)
			bmap := xarT18bAssocBindMap(assocs, map[any]any{})
			miss := xarFilter(
				allAs,
				func(a any) any {
					return (!(alHas(bmap, stringDowncase(alStr(a)))))
				},
			)
			if pairp(miss) {
				panic(alCat("render: (dyn ", alStr(tsym), ") is not supported in ", lang, ": must bind associated type ", alStr(alHead(miss))))
			} else {
				return xarT18bMarkDynClosure(tkey, tmap, dset)
			}
		}
	}
}

// Scan `forms` for all `(dyn ...)` and `(pack-dyn ...)` sites, validating object safety and building `dset`.
// local
func xarT18bCollectDynTraits(forms any, scope string, lang string, tmap any, dset any) any {
	if (!pairp(forms)) {
		return dset
	} else {
		x := alHead(forms)
		rest := alTail(forms)
		if (!pairp(x)) {
			return xarT18bCollectDynTraits(rest, scope, lang, tmap, dset)
		} else if (symbolp(alHead(x)) && alTruthy(xarStrEq2(alStr(alHead(x)), "quote", "quasiquote"))) {
			return xarT18bCollectDynTraits(rest, scope, lang, tmap, dset)
		} else if (symbolp(alHead(x)) &&
			alEqual(alStr(alHead(x)), "module") &&
			pairp(alTail(x)) &&
			symbolp(alHead(alTail(x)))) {
			return xarT18bCollectDynTraits(
				rest,
				scope,
				lang,
				tmap,
				xarT18bCollectDynTraits(
					alTail(alTail(x)),
					xarT18bScopeKey(scope, alStr(alHead(alTail(x)))),
					lang,
					tmap,
					dset,
				),
			)
		} else if alTruthy(xarT18bDynTypeP(x)) {
			return xarT18bCollectDynTraits(
				rest,
				scope,
				lang,
				tmap,
				xarT18bValidateDynSpec(alHead(alTail(x)), scope, lang, tmap, dset),
			)
		} else if alTruthy(xarT18bPackDynP(x)) {
			d1 := xarT18bValidateDynSpec(alHead(alTail(x)), scope, lang, tmap, dset)
			return xarT18bCollectDynTraits(alCons(nth(2, x), rest), scope, lang, tmap, d1)
		} else {
			return xarT18bCollectDynTraits(xarPushListRev(x, rest), scope, lang, tmap, dset)
		}
	}
}

// Remove erased effect variables in `evset` from a function's capability/effect clause, keeping concrete caps.
// local
func xarT18bStripEvsetFromCap(c0 any, evset any) any {
	if symbolp(c0) {
		if alHas(evset, stringDowncase(alStr(c0))) {
			return alValues(nil, nil)
		} else {
			return alValues(true, c0)
		}
	} else if (pairp(c0) && alTruthy(xarProperListP(c0))) {
		kept := xarFilter(
			c0,
			func(x any) any {
				return (!(symbolp(x) && alHas(evset, stringDowncase(alStr(x)))))
			},
		)
		if (kept == nil) {
			return alValues(nil, nil)
		} else if (alTail(kept) == nil) {
			return alValues(true, alHead(kept))
		} else {
			return alValues(true, kept)
		}
	} else {
		return alValues(true, c0)
	}
}

// Strip erased trait/impl effect variables `evset` from a `def` form's header capability clause.
// local
func xarT18bEraseDefEffvars(d any, evset any) any {
	if ((evset == nil) ||
		(!(pairp(d) && alTruthy(xarT15DefHeadP(alHead(d))) && pairp(alTail(alTail(d)))))) {
		return d
	} else {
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
		after := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
		if (pairp(after) && alTruthy(xarCapSpecValidEvP(alHead(after), evset))) {
			keep, nc := xarT18bStripEvsetFromCap(alHead(after), evset)
			tail := func() any { if alTruthy(keep) { return alCons(nc, alTail(after)) }; return alTail(after) }()
			nrest := func() any { if alTruthy(hasRet) { return alCons(alHead(rest), alCons(alHead(alTail(rest)), tail)) }; return tail }()
			return alCons(alHead(d), alCons(alHead(alTail(d)), alCons(nth(2, d), nrest)))
		} else {
			return d
		}
	}
}

// Erase effect arguments from one `:super` specification (single header or list of headers).
// local
func xarT18bEraseSuperSpec(sp any) any {
	if (pairp(sp) && symbolp(alHead(sp))) {
		return alCons(alHead(sp), xarT18bStripEffArgs(alTail(sp)))
	} else if (pairp(sp) && alTruthy(xarProperListP(sp))) {
		return xarMapList(
			sp,
			func(h any) any {
				if (pairp(h) && symbolp(alHead(h))) {
					return alCons(alHead(h), xarT18bStripEffArgs(alTail(h)))
				} else {
					return h
				}
			},
		)
	} else {
		return sp
	}
}

// Rewrite trait body entries: strip effect args from `:super` and strip trait effect vars from method clauses.
// local
func xarT18bEraseTraitBody(xs any, evset any, acc any) any {
	if (!pairp(xs)) {
		return reverse(acc)
	} else if (symbolp(alHead(xs)) &&
		alEqual(stringDowncase(alStr(alHead(xs))), ":super") &&
		pairp(alTail(xs))) {
		return xarT18bEraseTraitBody(
			alTail(alTail(xs)),
			evset,
			alCons(xarT18bEraseSuperSpec(alHead(alTail(xs))), alCons(alHead(xs), acc)),
		)
	} else if (pairp(alHead(xs)) &&
		alTruthy(xarT15DefHeadP(alHead(alHead(xs)))) &&
		pairp(alTail(alTail(alHead(xs))))) {
		return xarT18bEraseTraitBody(alTail(xs), evset, alCons(xarT18bEraseDefEffvars(alHead(xs), evset), acc))
	} else {
		return xarT18bEraseTraitBody(alTail(xs), evset, alCons(alHead(xs), acc))
	}
}

// Rewrite a trait declaration: erase header effect params, record `(:alien-eff-params ...)` and `(:alien-t18b-dyn)`.
// local
func xarT18bEraseTrait(f any, scope string, dset any) any {
	traw, _ := xarTraitHdr(f)
	tkey := xarT18bScopeKey(scope, traw)
	vps := xarT18bTraitVparams(f)
	eps := xarT18bTraitEparams(f)
	evset := func() any {
		if (eps == nil) {
			return nil
		} else {
			return xarTparamStrsToSet(
				xarMapList(
					eps,
					func(e any) any {
						return stringDowncase(alStr(e))
					},
				),
				map[any]any{},
			)
		}
	}()
	nhdr := func() any { if pairp(alHead(alTail(f))) { return alCons(alHead(alHead(alTail(f))), vps) }; return alHead(alTail(f)) }()
	nbody0 := xarT18bEraseTraitBody(alTail(alTail(f)), evset, nil)
	nbody1 := func() any { if (eps == nil) { return nbody0 }; return xarAppendFast(nbody0, []any{alCons(alSym(":alien-eff-params"), eps)}) }()
	nbody := func() any { if alHas(dset, tkey) { return xarAppendFast(nbody1, []any{[]any{alSym(":alien-t18b-dyn")}}) }; return nbody1 }()
	return alCons(alHead(f), alCons(nhdr, nbody))
}

// Split a list at `:where` into `(values before after-where)`.
// local
func xarT18bSplitWhere(xs any, acc any) any {
	if (!pairp(xs)) {
		return alValues(reverse(acc), nil)
	} else if alEq(alHead(xs), alSym(":where")) {
		return alValues(reverse(acc), alTail(xs))
	} else {
		return xarT18bSplitWhere(alTail(xs), alCons(alHead(xs), acc))
	}
}

// Erase effect arguments from every non-equality constraint in a `:where` list.
// local
func xarT18bEraseWhere(cs any) any {
	return xarMapList(
		cs,
		func(c any) any {
			if (pairp(c) && symbolp(alHead(c)) && (!(alEq(alHead(c), alSym("="))))) {
				return alCons(alHead(c), xarT18bStripEffArgs(alTail(c)))
			} else {
				return c
			}
		},
	)
}

// Check whether a single erased `:where` constraint `(Trait v)` can fold into shorthand on a declared param `v`.
// local
func xarT18bFoldableUnaryCP(c any, pset any, scope string, tmap any, allowT15 any) bool {
	return (pairp(c) &&
		symbolp(alHead(c)) &&
		(!(alEq(alHead(c), alSym("=")))) &&
		pairp(alTail(c)) &&
		(alTail(alTail(c)) == nil) &&
		symbolp(alHead(alTail(c))) &&
		alHas(pset, stringDowncase(alStr(alHead(alTail(c))))) &&
		(alTruthy(allowT15) ||
			alTruthy(func() any {
				tf := alGet(tmap, xarT18bResolveTkey(alStr(alHead(c)), scope, tmap))
				return (!alTruthy(xarT18bTraitIsT15P(tf)))
			}())))
}

// Add trait `tr` to parameter `v`'s shorthand constraint list in `ps`.
// local
func xarT18bAddShorthandC(ps any, vlow string, tr any) any {
	return xarMapList(
		ps,
		func(p any) any {
			pn := xarTparamEltName(p)
			cur := func() any { if pairp(p) { return p }; return []any{p} }()
			if alEqual(pn, vlow) {
				return xarAppendFast(cur, []any{tr})
			} else {
				return p
			}
		},
	)
}

// Fold every unary `:where` constraint in `cs` onto the matching parameter in `ps`.
// local
func xarT18bFoldWhereIntoParams(ps any, cs any) any {
	if (!pairp(cs)) {
		return ps
	} else {
		c := alHead(cs)
		return xarT18bFoldWhereIntoParams(
			xarT18bAddShorthandC(ps, stringDowncase(alStr(alHead(alTail(c)))), alHead(c)),
			alTail(cs),
		)
	}
}

// Rewrite a generic `def` header: erase effect arguments from `:where`, folding pure-unary non-T15 constraints into shorthand.
// local
func xarT18bEraseDefHdr(hdr any, scope string, tmap any) any {
	if (!pairp(hdr)) {
		return hdr
	} else {
		ps0, cs0 := xarT18bSplitWhere(alTail(hdr), nil)
		if (cs0 == nil) {
			return hdr
		} else {
			cs := xarT18bEraseWhere(cs0)
			vsyms := xarFilter(
				ps0,
				func(p any) any {
					return (!alTruthy(xarT18bEffSymP(p)))
				},
			)
			pset := xarTparamStrsToSet(xarMapList(vsyms, xarTparamEltName), map[any]any{})
			canFold := xarAllP(
				cs,
				func(c any) any {
					return xarT18bFoldableUnaryCP(c, pset, scope, tmap, nil)
				},
			)
			if alTruthy(canFold) {
				return alCons(alHead(hdr), xarT18bFoldWhereIntoParams(ps0, cs))
			} else {
				return alCons(alHead(hdr), xarAppendFast(ps0, alCons(alSym(":where"), cs)))
			}
		}
	}
}

// Rewrite an `impl` declaration: strip target effect args, fold parameterized impl `:where`, strip impl effect vars from members.
// local
func xarT18bEraseImpl(f any, scope string, lang string, tmap any) any {
	isParam := xarT15ParamImplP(f)
	hdr0 := func() any { if alTruthy(isParam) { return nth(2, f) }; return alHead(alTail(f)) }()
	nhdr := alCons(alHead(hdr0), xarT18bStripEffArgs(alTail(hdr0)))
	body0 := func() any { if alTruthy(isParam) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()
	if (!alTruthy(isParam)) {
		return alCons(alHead(f), alCons(nhdr, body0))
	} else {
		ps0, cs0 := xarT18bSplitWhere(alHead(alTail(f)), nil)
		vps := xarFilter(
			ps0,
			func(p any) any {
				return (!alTruthy(xarT18bEffSymP(p)))
			},
		)
		eps := xarFilter(ps0, xarT18bEffSymP)
		evset := func() any {
			if (eps == nil) {
				return nil
			} else {
				return xarTparamStrsToSet(
					xarMapList(
						eps,
						func(e any) any {
							return stringDowncase(alStr(e))
						},
					),
					map[any]any{},
				)
			}
		}()
		cs := xarT18bEraseWhere(cs0)
		pset := xarTparamStrsToSet(xarMapList(vps, xarTparamEltName), map[any]any{})
		bad := xarFilter(
			cs,
			func(c any) any {
				return (!(alTruthy(xarT18bFoldableUnaryCP(c, pset, scope, tmap, true))))
			},
		)
		if pairp(bad) {
			panic(alCat("render: non-unary :where constraint ", formatSexp(alHead(bad)), " in parameterized impl is not supported in ", lang))
		} else {
			folded := xarT18bFoldWhereIntoParams(vps, cs)
			nbody := xarMapList(
				body0,
				func(d any) any {
					return xarT18bEraseDefEffvars(d, evset)
				},
			)
			if (folded == nil) {
				return alCons(alHead(f), alCons(nhdr, nbody))
			} else {
				return alCons(alHead(f), alCons(folded, alCons(nhdr, nbody)))
			}
		}
	}
}

// Rewrite top-level and inline-module forms in `xar-t18b-prepare-pre`.
// local
func xarT18bEraseForms(forms any, scope string, lang string, tmap any, dset any, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		nf := func() any {
			if (!(pairp(f) && symbolp(alHead(f)))) {
				return f
			} else if (alEqual(alStr(alHead(f)), "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				return alCons(alHead(f), alCons(alHead(alTail(f)), xarT18bEraseForms(
					alTail(alTail(f)),
					xarT18bScopeKey(scope, alStr(alHead(alTail(f)))),
					lang,
					tmap,
					dset,
					nil,
				)))
			} else if alTruthy(xarTraitFormP(f)) {
				return xarT18bEraseTrait(f, scope, dset)
			} else if alTruthy(xarImplFormP(f)) {
				return xarT18bEraseImpl(f, scope, lang, tmap)
			} else if (alTruthy(xarT15DefHeadP(alHead(f))) && pairp(alTail(f)) && pairp(alTail(alTail(f)))) {
				return alCons(alHead(f), alCons(xarT18bEraseDefHdr(alHead(alTail(f)), scope, tmap), alTail(alTail(f))))
			} else {
				return f
			}
		}()
		return xarT18bEraseForms(alTail(forms), scope, lang, tmap, dset, alCons(nf, acc))
	}
}

// Wave-T18B Phase 1 pre-pass (runs before `xar-t11-desugar`): erase effects from traits, impls, and `:where`
// constraints, validate object safety for all `dyn` traits, and mark dyn-used traits.
func xarT18bPreparePre(forms any, lang string) any {
	if (alEqual(lang, "compact") || (!alTruthy(xarT18bActiveP(forms)))) {
		return forms
	} else {
		tmap := xarT18bIndexTraits(forms, "", map[any]any{})
		dset := xarT18bCollectDynTraits(forms, "", lang, tmap, map[any]any{})
		return xarT18bEraseForms(forms, "", lang, tmap, dset, nil)
	}
}

// Fast scan returning true when `forms` contains any `(dyn ...)` type or `(pack-dyn ...)` expression.
// local
func xarT18bHasDynP(todo any) bool {
	if (!pairp(todo)) {
		return nil
	} else {
		x := alHead(todo)
		rest := alTail(todo)
		if (!pairp(x)) {
			return xarT18bHasDynP(rest)
		} else if (symbolp(alHead(x)) && alTruthy(xarStrEq2(alStr(alHead(x)), "quote", "quasiquote"))) {
			return xarT18bHasDynP(rest)
		} else if (alTruthy(xarT18bDynTypeP(x)) || alTruthy(xarT18bPackDynP(x))) {
			return true
		} else {
			return xarT18bHasDynP(xarPushListRev(x, rest))
		}
	}
}

// Index traits, struct constructors/accessors, ADT constructors, aliases, and function return types for dyn lowering.
// local
func xarT18bDynIndex(forms any, scope string, idx any) any {
	if (!pairp(forms)) {
		return idx
	} else {
		f := alHead(forms)
		hn := func() any { if (pairp(f) && symbolp(alHead(f))) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		idx1 := func() any {
			if (alEqual(hn, "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				return xarT18bDynIndex(alTail(alTail(f)), xarT18bScopeKey(scope, alStr(alHead(alTail(f)))), idx)
			} else if alTruthy(xarTraitFormP(f)) {
				return xarT18bDynIdxTrait(f, scope, idx)
			} else if (alTruthy(xarStrEq2(hn, "struct", "defstruct")) && pairp(alTail(f))) {
				return xarT18bDynIdxStruct(alHead(alTail(f)), alTail(alTail(f)), scope, idx)
			} else if (alTruthy(xarStrEq2(hn, "data", "deftype")) && pairp(alTail(f))) {
				return xarT18bDynIdxData(alHead(alTail(f)), alTail(alTail(f)), scope, idx)
			} else if (alEqual(hn, "type") &&
				pairp(alTail(f)) &&
				symbolp(alHead(alTail(f))) &&
				pairp(alTail(alTail(f)))) {
				return alPut(idx, alCat("alias/", xarT18bScopeKey(scope, alStr(alHead(alTail(f))))), nth(2, f))
			} else if (pairp(f) &&
				alTruthy(xarT15DefHeadP(alHead(f))) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				hdr := alHead(alTail(f))
				nm := alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())
				rt := xarT15Return(alTail(alTail(alTail(f))))
				if (rt == nil) {
					return idx
				} else {
					return alPut(idx, alCat("ret/", xarT18bScopeKey(scope, nm)), rt)
				}
			} else {
				return idx
			}
		}()
		return xarT18bDynIndex(alTail(forms), scope, idx1)
	}
}

// Index a trait form and its method declarations into `idx`.
// local
func xarT18bDynIdxTrait(f any, scope string, idx any) any {
	traw, _ := xarTraitHdr(f)
	tkey := xarT18bScopeKey(scope, traw)
	return alPut(idx, alCat("trait/", tkey), f)
}

// Index struct constructors (`S`, `make-S`) and field accessors (`S-field`) into `idx`.
// local
func xarT18bDynIdxStruct(hdr any, fields any, scope string, idx any) any {
	nm := alStr(func() any { if pairp(hdr) { return alHead(hdr) }; return hdr }())
	k1 := xarT18bScopeKey(scope, nm)
	k2 := xarT18bScopeKey(scope, alCat("make-", nm))
	i1 := alPut(alPut(idx, alCat("ret/", k1), hdr), alCat("ret/", k2), hdr)
	return xarT18bDynIdxSfields(nm, fields, scope, i1)
}

// Index each field accessor `S-field -> field-type` into `idx`.
// local
func xarT18bDynIdxSfields(snm string, fields any, scope string, idx any) any {
	if (!pairp(fields)) {
		return idx
	} else {
		fsym, ht, fty := xarSplitTypedItem(alHead(fields))
		idx1 := func() any { if alTruthy(ht) { return alPut(idx, alCat("ret/", xarT18bScopeKey(scope, alCat(snm, "-", alStr(fsym)))), fty) }; return idx }()
		return xarT18bDynIdxSfields(snm, alTail(fields), scope, idx1)
	}
}

// Index ADT variant constructors into `idx`.
// local
func xarT18bDynIdxData(hdr any, vs any, scope string, idx any) any {
	if (!pairp(vs)) {
		return idx
	} else {
		v := alHead(vs)
		nm := alStr(func() any { if pairp(v) { return alHead(v) }; return v }())
		k := xarT18bScopeKey(scope, nm)
		return xarT18bDynIdxData(hdr, alTail(vs), scope, alPut(idx, alCat("ret/", k), hdr))
	}
}

// Look up an entry under `ns` in `idx`, checking lexical `scope` first then top level.
// local
func xarT18bIdxGet(idx any, ns string, raw string, scope string) any {
	low := stringDowncase(raw)
	loc := func() any { if alEqual(scope, "") { return low }; return alCat(scope, "/", low) }()
	if (bytesFindByte(low, 0, 47) >= 0) {
		return alGet(idx, alCat(ns, low))
	} else if alHas(idx, alCat(ns, loc)) {
		return alGet(idx, alCat(ns, loc))
	} else {
		return alGet(idx, alCat(ns, low))
	}
}

// Expand top-level or scoped type aliases up to `lim` hops so `(type MyDyn (dyn Source))` resolves cleanly.
// local
func xarT18bExpandAlias(ty any, idx any, scope string, lim int64) any {
	if ((lim <= 0) || (!symbolp(ty))) {
		return ty
	} else {
		hit := xarT18bIdxGet(idx, "alias/", alStr(ty), scope)
		if (hit == nil) {
			return ty
		} else {
			return xarT18bExpandAlias(hit, idx, scope, alWrap((lim - 1)))
		}
	}
}

// Unwrap aliases and optional `(? T)` around a `(dyn ...)` type when resolving a method receiver.
// local
func xarT18bAsDynType(ty any, idx any, scope string) any {
	t1 := xarT18bExpandAlias(ty, idx, scope, 8)
	if alTruthy(xarT18bDynTypeP(t1)) {
		return t1
	} else if (pairp(t1) && symbolp(alHead(t1)) && alEqual(alStr(alHead(t1)), "?") && pairp(alTail(t1))) {
		t2 := xarT18bExpandAlias(alHead(alTail(t1)), idx, scope, 8)
		if alTruthy(xarT18bDynTypeP(t2)) {
			return t2
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Find method `mlow` on trait `tkey` or any transitive supertrait in `idx`, returning `(values owner-tkey method-decl)`.
// local
func xarT18bFindDynMethod(tkey string, mlow string, idx any, seen any) (any, any) {
	if alHas(seen, tkey) {
		return nil, nil
	} else {
		tf := alGet(idx, alCat("trait/", tkey))
		if (tf == nil) {
			return nil, nil
		} else {
			hit := alHead(xarFilter(
				xarTraitMethods(tf),
				func(d any) any {
					return alEqual(stringDowncase(alStr(alHead(d))), mlow)
				},
			))
			if (!(hit == nil)) {
				return tkey, hit
			} else {
				return xarT18bFindDynMethodSupers(
					xarTraitSuperRaws(tf),
					alOr(xarKeyMod(tkey), func() any { return "" }),
					mlow,
					idx,
					alPut(seen, tkey, true),
				)
			}
		}
	}
}

// Search supertraits for method `mlow` in `xar-t18b-find-dyn-method`.
// local
func xarT18bFindDynMethodSupers(raws any, scope string, mlow string, idx any, seen any) (any, any) {
	if (!pairp(raws)) {
		return nil, nil
	} else {
		low := stringDowncase(alHead(raws))
		sk := func() any {
			if (alEqual(scope, "") || (bytesFindByte(low, 0, 47) >= 0)) {
				return low
			} else if alHas(idx, alCat("trait/", scope, "/", low)) {
				return alCat(scope, "/", low)
			} else {
				return low
			}
		}()
		ok, d := xarT18bFindDynMethod(sk, mlow, idx, seen)
		if (!(ok == nil)) {
			return ok, d
		} else {
			return xarT18bFindDynMethodSupers(alTail(raws), scope, mlow, idx, seen)
		}
	}
}

// Substitute associated-type projections `(Elem s)` or bare `Elem` in `ty` using `dyn` spec bindings `bmap`.
func xarT18bSubstAssocs(ty any, bmap any) any {
	if ((ty == nil) || (bmap == nil)) {
		return ty
	} else if symbolp(ty) {
		return alMapGetOr(bmap, stringDowncase(alStr(ty)), ty)
	} else if (pairp(ty) && symbolp(alHead(ty))) {
		hit := alGet(bmap, stringDowncase(alStr(alHead(ty))))
		if (!(hit == nil)) {
			return hit
		} else {
			return alCons(alHead(ty), xarMapList(
				alTail(ty),
				func(x any) any {
					return xarT18bSubstAssocs(x, bmap)
				},
			))
		}
	} else if pairp(ty) {
		return alCons(xarT18bSubstAssocs(alHead(ty), bmap), xarT18bSubstAssocs(alTail(ty), bmap))
	} else {
		return ty
	}
}

// Bind parameter types into `vmap` (`var-low -> raw-type-or-nil`) for `xar-t18b-dyn-walk-expr`.
// local
func xarT18bBindParams(ps any, vmap any) any {
	if (!pairp(ps)) {
		return vmap
	} else if (symbolp(alHead(ps)) && alEqual(stringDowncase(alStr(alHead(ps))), "&rest")) {
		return xarT18bBindParams(alTail(ps), vmap)
	} else {
		psym, ht, ty := xarSplitTypedItem(alHead(ps))
		return xarT18bBindParams(
			alTail(ps),
			alPut(vmap, stringDowncase(alStr(psym)), func() any { if alTruthy(ht) { return ty }; return nil }()),
		)
	}
}

// Infer element type of a container type expression for `car`, `at`, `vec-ref`, `get`, etc.
// local
func xarT18bElemType(hn string, cty0 any, idx any, scope string) any {
	cty := xarT18bExpandAlias(cty0, idx, scope, 8)
	if (pairp(cty) && symbolp(alHead(cty)) && pairp(alTail(cty))) {
		_, chn := xarStripBang(stringDowncase(alStr(alHead(cty))))
		if ((alEqual(hn, "car") || alEqual(hn, "list-head-or")) &&
			(alEqual(chn, "list") || alEqual(chn, "pair"))) {
			return alHead(alTail(cty))
		} else if ((alEqual(hn, "at") ||
				alEqual(hn, "vec-ref") ||
				alEqual(hn, "pvec-ref") ||
				alEqual(hn, "vec-get-or") ||
				alEqual(hn, "pvec-get-or") ||
				alEqual(hn, "nth") ||
				alEqual(hn, "elt")) &&
			(alEqual(chn, "vec") || alEqual(chn, "pvec") || alEqual(chn, "list"))) {
			return alHead(alTail(cty))
		} else if ((alEqual(hn, "get") ||
				alEqual(hn, "map-get") ||
				alEqual(hn, "get-or") ||
				alEqual(hn, "map-get-or")) &&
			alEqual(chn, "map") &&
			pairp(alTail(alTail(cty)))) {
			return nth(2, cty)
		} else {
			return nil
		}
	} else {
		return nil
	}
}

// Walk a list of expressions under `vmap`, returning `(values new-exprs inferred-types)`.
// local
func xarT18bWalkExprs(xs any, vmap any, idx any, scope string, lang string, accE any, accT any) (any, any) {
	if (!pairp(xs)) {
		return reverse(accE), reverse(accT)
	} else {
		e, ty := xarT18bDynWalkExpr(alHead(xs), vmap, idx, scope, lang)
		return xarT18bWalkExprs(alTail(xs), vmap, idx, scope, lang, alCons(e, accE), alCons(ty, accT))
	}
}

// Walk `let` / `let*` / `par-let` bindings, threading inferred local types into `inner`.
// local
func xarT18bWalkLet(bs any, outer any, inner any, star bool, idx any, scope string, lang string, acc any) (any, any) {
	if (!pairp(bs)) {
		return reverse(acc), inner
	} else {
		b := alHead(bs)
		if (!(pairp(b) && pairp(alTail(b)))) {
			return xarT18bWalkLet(alTail(bs), outer, inner, star, idx, scope, lang, alCons(b, acc))
		} else {
			sym, ht, dty := xarSplitLetLhs(alHead(b))
			e, ity := xarT18bDynWalkExpr(
	alHead(alTail(b)),
	func() any { if alTruthy(star) { return inner }; return outer }(),
	idx,
	scope,
	lang,
)
			ty := func() any { if alTruthy(ht) { return dty }; return ity }()
			return xarT18bWalkLet(
				alTail(bs),
				outer,
				alPut(inner, stringDowncase(alStr(sym)), ty),
				star,
				idx,
				scope,
				lang,
				alCons(alCons(alHead(b), alCons(e, alTail(alTail(b)))), acc),
			)
		}
	}
}

// Walk `match` / `cond` / `case` clauses while clearing shadowed match binders.
// local
func xarT18bWalkClauses(cls any, mode string, vmap any, idx any, scope string, lang string, acc any) any {
	if (!pairp(cls)) {
		return reverse(acc)
	} else {
		c := alHead(cls)
		if (!pairp(c)) {
			return xarT18bWalkClauses(alTail(cls), mode, vmap, idx, scope, lang, alCons(c, acc))
		} else {
			hd, _ := func() any { if alEqual(mode, "cond") { return xarT18bDynWalkExpr(alHead(c), vmap, idx, scope, lang) }; return alValues(alHead(c), nil) }()
			bs, _ := xarT18bWalkExprs(alTail(c), vmap, idx, scope, lang, nil, nil)
			return xarT18bWalkClauses(alTail(cls), mode, vmap, idx, scope, lang, alCons(alCons(hd, bs), acc))
		}
	}
}

// Lower a `(pack-dyn spec expr)` expression into `(__xar_t18b_dyn_pack meta expr2)`.
// local
func xarT18bLowerPack(x any, vmap any, idx any, scope string, lang string) (any, any) {
	spec := alHead(alTail(x))
	_, tsym, _, _, _ := xarT18bParseDynSpec(spec)
	e2, cty0 := xarT18bDynWalkExpr(nth(2, x), vmap, idx, scope, lang)
	low := stringDowncase(alStr(tsym))
	tkey := func() any {
		if (alEqual(scope, "") || (bytesFindByte(low, 0, 47) >= 0)) {
			return low
		} else if alHas(idx, alCat("trait/", scope, "/", low)) {
			return alCat(scope, "/", low)
		} else {
			return low
		}
	}()
	cty := func() any { if (cty0 == nil) { return nil }; return xarT18bExpandAlias(cty0, idx, scope, 8) }()
	retTy := []any{alSym("dyn"), spec}
	return []any{alSym("__xar_t18b_dyn_pack"), []any{tkey, cty, spec, retTy}, e2}, retTy
}

// Lower a call expression, emitting `__xar_t18b_dyn_call` when arg 0 has a `(dyn ...)` type and callee is its method.
// local
func xarT18bLowerCall(x any, vmap any, idx any, scope string, lang string) (any, any) {
	hd := alHead(x)
	hn := stringDowncase(alStr(hd))
	es, ts := xarT18bWalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
	shadowed := alHas(vmap, hn)
	dty := func() any { if ((!alTruthy(shadowed)) && pairp(ts) && (!(alHead(ts) == nil))) { return xarT18bAsDynType(alHead(ts), idx, scope) }; return nil }()
	if (!(dty == nil)) {
		_, tsym, _, assocs, _ := xarT18bParseDynSpec(alHead(alTail(dty)))
		low := stringDowncase(alStr(tsym))
		tkey := func() any {
			if (alEqual(scope, "") || (bytesFindByte(low, 0, 47) >= 0)) {
				return low
			} else if alHas(idx, alCat("trait/", scope, "/", low)) {
				return alCat(scope, "/", low)
			} else {
				return low
			}
		}()
		mlow := xarKeyBase(hn)
		owner, mdecl := xarT18bFindDynMethod(tkey, mlow, idx, map[any]any{})
		if (!(owner == nil)) {
			mraw, _, hasRet, rty0 := xarTraitMethodParts(mdecl)
			rty := func() any { if alTruthy(hasRet) { return xarT18bSubstAssocs(rty0, xarT18bAssocBindMap(assocs, map[any]any{})) }; return nil }()
			return alCons(alSym("__xar_t18b_dyn_call"), alCons([]any{tkey, owner, alSym(mraw), alHead(alTail(dty)), rty}, es)), rty
		} else {
			return alCons(hd, es), xarT18bInferCallTy(hn, ts, idx, scope)
		}
	} else {
		return alCons(hd, es), xarT18bInferCallTy(hn, ts, idx, scope)
	}
}

// Infer the result type of a non-dyn call expression from builtins, container accessors, and indexed signatures.
// local
func xarT18bInferCallTy(hn string, ts any, idx any, scope string) any {
	if ((alEqual(hn, "car") ||
			alEqual(hn, "list-head-or") ||
			alEqual(hn, "at") ||
			alEqual(hn, "vec-ref") ||
			alEqual(hn, "pvec-ref") ||
			alEqual(hn, "vec-get-or") ||
			alEqual(hn, "pvec-get-or") ||
			alEqual(hn, "get") ||
			alEqual(hn, "map-get") ||
			alEqual(hn, "get-or") ||
			alEqual(hn, "map-get-or")) &&
		pairp(ts) &&
		(!(alHead(ts) == nil))) {
		return xarT18bElemType(hn, alHead(ts), idx, scope)
	} else if ((alEqual(hn, "nth") || alEqual(hn, "elt")) &&
		pairp(ts) &&
		pairp(alTail(ts)) &&
		(!(alHead(alTail(ts)) == nil))) {
		return xarT18bElemType(hn, alHead(alTail(ts)), idx, scope)
	} else if (alEqual(hn, "cdr") && pairp(ts)) {
		return alHead(ts)
	} else if ((alEqual(hn, "vec-append") ||
			alEqual(hn, "vec-push") ||
			alEqual(hn, "vec-sub") ||
			alEqual(hn, "vec-take") ||
			alEqual(hn, "vec-drop") ||
			alEqual(hn, "vec-tail")) &&
		pairp(ts)) {
		return alHead(ts)
	} else if (alEqual(hn, "list") && pairp(ts) && (!(alHead(ts) == nil))) {
		return []any{alSym("list"), alHead(ts)}
	} else if (alEqual(hn, "vec") && pairp(ts) && (!(alHead(ts) == nil))) {
		return []any{alSym("vec"), alHead(ts)}
	} else if (alEqual(hn, "+") ||
		alEqual(hn, "-") ||
		alEqual(hn, "*") ||
		alEqual(hn, "fx+") ||
		alEqual(hn, "fx-") ||
		alEqual(hn, "len")) {
		return alSym("i64")
	} else if (alEqual(hn, "cat") || alEqual(hn, "str") || alEqual(hn, "sub")) {
		return alSym("str")
	} else if (alEqual(hn, "f64+") || alEqual(hn, "f64-")) {
		return alSym("f64")
	} else if (alEqual(hn, "=") || alEqual(hn, "not") || alEqual(hn, "null")) {
		return alSym("bool")
	} else {
		return xarT18bIdxGet(idx, "ret/", hn, scope)
	}
}

// Walk one expression in `xar-t18b-prepare-dyn`, lowering `pack-dyn` and `dyn` method calls.
// local
func xarT18bDynWalkExpr(x any, vmap any, idx any, scope string, lang string) any {
	if f64p(x) {
		return alValues(x, alSym("f64"))
	} else if numberp(x) {
		return alValues(x, alSym("i64"))
	} else if stringp(x) {
		return alValues(x, alSym("str"))
	} else if alEq(x, true) {
		return alValues(x, alSym("bool"))
	} else if (symbolp(x) && (!(x == nil))) {
		return alValues(x, alOr(
			alGet(vmap, stringDowncase(alStr(x))),
			func() any {
				return xarT18bIdxGet(idx, "ret/", alStr(x), scope)
			},
		))
	} else if (!(pairp(x) && alTruthy(xarProperListP(x)))) {
		return alValues(x, nil)
	} else if (!symbolp(alHead(x))) {
		es, _ := xarT18bWalkExprs(x, vmap, idx, scope, lang, nil, nil)
		return alValues(es, nil)
	} else {
		h := stringDowncase(alStr(alHead(x)))
		if alTruthy(xarStrEq2(h, "quote", "quasiquote")) {
			return alValues(x, nil)
		} else if alTruthy(xarT18bPackDynP(x)) {
			return xarT18bLowerPack(x, vmap, idx, scope, lang)
		} else if ((alEqual(h, "let") || alEqual(h, "let*") || alEqual(h, "par-let")) &&
			pairp(alTail(x)) &&
			alTruthy(xarProperListP(alHead(alTail(x))))) {
			bs, inner := xarT18bWalkLet(alHead(alTail(x)), vmap, vmap, alEqual(h, "let*"), idx, scope, lang, nil)
			es, ts := xarT18bWalkExprs(alTail(alTail(x)), inner, idx, scope, lang, nil, nil)
			return alValues(alCons(alHead(x), alCons(bs, es)), func() any { if (ts == nil) { return nil }; return xarListLast(ts) }())
		} else if (alTruthy(xarStrEq2(h, "bind", "mv-let")) && pairp(alTail(x)) && pairp(alTail(alTail(x)))) {
			prod, _ := xarT18bDynWalkExpr(nth(2, x), vmap, idx, scope, lang)
			inner := xarT18bBindParams(alHead(alTail(x)), vmap)
			es, ts := xarT18bWalkExprs(alTail(alTail(alTail(x))), inner, idx, scope, lang, nil, nil)
			return alValues(alCons(alHead(x), alCons(alHead(alTail(x)), alCons(prod, es))), func() any { if (ts == nil) { return nil }; return xarListLast(ts) }())
		} else if (alEqual(h, "lambda") && pairp(alTail(x))) {
			inner := xarT18bBindParams(alHead(alTail(x)), vmap)
			es, _ := xarT18bWalkExprs(alTail(alTail(x)), inner, idx, scope, lang, nil, nil)
			return alValues(alCons(alHead(x), alCons(alHead(alTail(x)), es)), nil)
		} else if (alEqual(h, "if") && pairp(alTail(x))) {
			es, ts := xarT18bWalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
			ty := func() any {
				if (pairp(alTail(ts)) && (!(alHead(alTail(ts)) == nil))) {
					return alHead(alTail(ts))
				} else if pairp(alTail(alTail(ts))) {
					return alHead(alTail(alTail(ts)))
				} else {
					return nil
				}
			}()
			return alValues(alCons(alHead(x), es), ty)
		} else if alEqual(h, "progn") {
			es, ts := xarT18bWalkExprs(alTail(x), vmap, idx, scope, lang, nil, nil)
			return alValues(alCons(alHead(x), es), func() any { if (ts == nil) { return nil }; return xarListLast(ts) }())
		} else if alEqual(h, "cond") {
			return alValues(alCons(alHead(x), xarT18bWalkClauses(alTail(x), "cond", vmap, idx, scope, lang, nil)), nil)
		} else if (alTruthy(xarStrEq2(h, "case", "match")) && pairp(alTail(x))) {
			sc, _ := xarT18bDynWalkExpr(alHead(alTail(x)), vmap, idx, scope, lang)
			return alValues(alCons(alHead(x), alCons(sc, xarT18bWalkClauses(alTail(alTail(x)), h, vmap, idx, scope, lang, nil))), nil)
		} else {
			return xarT18bLowerCall(x, vmap, idx, scope, lang)
		}
	}
}

// Walk a `def` / `def-` / `defun` / `defun-local` form in `xar-t18b-prepare-dyn`.
// local
func xarT18bDynWalkDef(f any, idx any, scope string, lang string) any {
	ps := nth(2, f)
	rest := alTail(alTail(alTail(f)))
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
	afterRet := func() any { if alTruthy(hasRet) { return alTail(alTail(rest)) }; return rest }()
	vmap := xarT18bBindParams(ps, map[any]any{})
	tps0 := func() any {
		if alTruthy(xarFnHdrP(alHead(alTail(f)))) {
			_, _, ts := xarSplitFnHdr(alHead(alTail(f)))
			return ts
		} else {
			return nil
		}
	}()
	evars := func() any {
		_, evs := xarPartitionTparams(tps0)
		return evs
	}()
	evset := func() any { if (evars == nil) { return nil }; return xarTparamStrsToSet(evars, map[any]any{}) }()
	hasCap, capSpec, body0 := xarSplitDefunCapEv(afterRet, evset)
	body, _ := xarT18bWalkExprs(body0, vmap, idx, scope, lang, nil, nil)
	t1 := func() any { if alTruthy(hasCap) { return alCons(capSpec, body) }; return body }()
	t2 := func() any { if alTruthy(hasRet) { return alCons(alHead(rest), alCons(alHead(alTail(rest)), t1)) }; return t1 }()
	return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(ps, t2)))
}

// Walk top-level and module forms in `xar-t18b-prepare-dyn`.
// local
func xarT18bDynWalkForms(forms any, idx any, scope string, lang string, acc any) any {
	if (!pairp(forms)) {
		return reverse(acc)
	} else {
		f := alHead(forms)
		nf := func() any {
			if (!(pairp(f) && symbolp(alHead(f)))) {
				return f
			} else if (alEqual(alStr(alHead(f)), "module") && pairp(alTail(f)) && symbolp(alHead(alTail(f)))) {
				return alCons(alHead(f), alCons(alHead(alTail(f)), xarT18bDynWalkForms(
					alTail(alTail(f)),
					idx,
					xarT18bScopeKey(scope, alStr(alHead(alTail(f)))),
					lang,
					nil,
				)))
			} else if (alTruthy(xarT15DefHeadP(alHead(f))) &&
				pairp(alTail(alTail(f))) &&
				alTruthy(xarFnHdrP(alHead(alTail(f))))) {
				return xarT18bDynWalkDef(f, idx, scope, lang)
			} else if alTruthy(xarImplFormP(f)) {
				isp := xarT15ParamImplP(f)
				body := func() any { if alTruthy(isp) { return alTail(alTail(alTail(f))) }; return alTail(alTail(f)) }()
				nb := xarMapList(
					body,
					func(d any) any {
						if (pairp(d) && alTruthy(xarT15DefHeadP(alHead(d))) && pairp(alTail(alTail(d)))) {
							return xarT18bDynWalkDef(d, idx, scope, lang)
						} else {
							return d
						}
					},
				)
				if alTruthy(isp) {
					return alCons(alHead(f), alCons(alHead(alTail(f)), alCons(nth(2, f), nb)))
				} else {
					return alCons(alHead(f), alCons(alHead(alTail(f)), nb))
				}
			} else if (alTruthy(xarTraitFormP(f)) ||
				alTruthy(xarStrEq2(alStr(alHead(f)), "struct", "defstruct")) ||
				alTruthy(xarStrEq2(alStr(alHead(f)), "data", "type")) ||
				alTruthy(xarStrEq2(alStr(alHead(f)), "export", "import")) ||
				alEqual(alStr(alHead(f)), "defmacro")) {
				return f
			} else {
				e, _ := xarT18bDynWalkExpr(f, map[any]any{}, idx, scope, lang)
				return e
			}
		}()
		return xarT18bDynWalkForms(alTail(forms), idx, scope, lang, alCons(nf, acc))
	}
}

// Wave-T18B Phase 2 pass (runs after `xar-t11-desugar` and `xar-t11-num-pass`, before `xar-t15-prepare`):
// lower `(pack-dyn ...)` and trait method calls on `(dyn ...)` receivers into target-consumed markers.
func xarT18bPrepareDyn(forms any, lang string) any {
	if (alEqual(lang, "compact") || (!alTruthy(xarT18bHasDynP(forms)))) {
		return forms
	} else {
		idx := xarT18bDynIndex(forms, "", map[any]any{})
		return xarT18bDynWalkForms(forms, idx, "", lang, nil)
	}
}

// Render a `(dyn <spec>)` existential type in `lang` per Design Section 10.2.
func xarT18bRenderDynType(ty any, lang string, kw any, env any, stbl any, tpset any) string {
	ok, tsym, _, assocs, err := xarT18bParseDynSpec(alHead(alTail(ty)))
	if (!alTruthy(ok)) {
		panic(alCat("render: dyn type is not supported in ", lang, ": ", err))
	} else {
		traw := alStr(tsym)
		tkey := func() any { if (stbl == nil) { return stringDowncase(traw) }; return xarResolveTraitKeyEnv(traw, env, stbl) }()
		tf := xarTraitFormOf(tkey, stbl)
		anames := func() any { if (tf == nil) { return xarMapList(assocs, car) }; return xarT15NatTraitAssocNames(tf) }()
		bmap := xarT18bAssocBindMap(assocs, map[any]any{})
		if alEqual(lang, "py") {
			return xarTraitPascalIn(traw, env, stbl, kw, "py")
		} else if alEqual(lang, "js") {
			return xarTraitPascalIn(traw, env, stbl, kw, "js")
		} else if alEqual(lang, "ts") {
			base := alCat(xarTraitPascalIn(traw, env, stbl, kw, "ts"), "Dyn")
			aargs := xarT18bRenderAssocVals(anames, bmap, "ts", kw, env, stbl, tpset)
			if (aargs == nil) {
				return base
			} else {
				return alCat(base, "<", stringJoin(aargs, ", "), ">")
			}
		} else if alEqual(lang, "rust") {
			tname := xarTraitPascalIn(traw, env, stbl, kw, "rust")
			eqs := xarT18bRenderRustAssocEqs(anames, bmap, kw, env, stbl, tpset)
			return alCat("Box<dyn ", tname, func() any { if (eqs == nil) { return "" }; return alCat("<", stringJoin(eqs, ", "), ">") }(), ">")
		} else if alEqual(lang, "go") {
			tname := xarGoTraitNameIn(traw, env, stbl, kw)
			aargs := xarT18bRenderAssocVals(anames, bmap, "go", kw, env, stbl, tpset)
			if (anames == nil) {
				return tname
			} else {
				return alCat(tname, "Dyn[", stringJoin(aargs, ", "), "]")
			}
		} else if alEqual(lang, "erl") {
			return "{dyn, atom(), any()}"
		} else if alEqual(lang, "cpp") {
			base := alCat(xarCppTraitNameIn(traw, env, stbl, kw), "Dyn")
			aargs := xarT18bRenderAssocVals(anames, bmap, "cpp", kw, env, stbl, tpset)
			return alCat("std::shared_ptr<", base, func() any { if (aargs == nil) { return "" }; return alCat("<", stringJoin(aargs, ", "), ">") }(), ">")
		} else if alEqual(lang, "swift") {
			tname := xarSwLookupPascal(traw, env, stbl, kw)
			aargs := xarT18bRenderAssocVals(anames, bmap, "swift", kw, env, stbl, tpset)
			return alCat("any ", tname, func() any { if (aargs == nil) { return "" }; return alCat("<", stringJoin(aargs, ", "), ">") }())
		} else if alEqual(lang, "kotlin") {
			tname := xarKtLookupPascal(traw, env, stbl, kw)
			aargs := xarT18bRenderAssocVals(anames, bmap, "kotlin", kw, env, stbl, tpset)
			return alCat(tname, func() any { if (aargs == nil) { return "" }; return alCat("<", stringJoin(aargs, ", "), ">") }())
		} else {
			return formatSexp(ty)
		}
	}
}

// Render bound associated-type values in declaration order for generic `dyn` interfaces.
// local
func xarT18bRenderAssocVals(anames any, bmap any, lang string, kw any, env any, stbl any, tpset any) any {
	return xarMapList(
		anames,
		func(a any) any {
			at := alGet(bmap, stringDowncase(alStr(a)))
			if (at == nil) {
				return xarT15TypeIn(alSym("any"), lang, kw, env, stbl, tpset)
			} else {
				return xarT15TypeIn(at, lang, kw, env, stbl, tpset)
			}
		},
	)
}

// Render Rust `Assoc = Type` bindings inside `Box<dyn Trait<Assoc = Type>>`.
// local
func xarT18bRenderRustAssocEqs(anames any, bmap any, kw any, env any, stbl any, tpset any) any {
	return xarMapList(
		anames,
		func(a any) any {
			at := alGet(bmap, stringDowncase(alStr(a)))
			rt := xarRenderTypeIn(
				func() any { if (at == nil) { return alSym("any") }; return at }(),
				"rust",
				kw,
				env,
				xarStblWithTpset(stbl, tpset),
			)
			return alCat(xarPascalIdent(alStr(a), kw), " = ", rt)
		},
	)
}

// Render a TypeScript receiver-bound `export interface <Trait>Dyn` companion for a dyn-used trait.
func xarT18bTsDynIface(f any, env any, stbl any) string {
	if (!alTruthy(xarT18bTraitIsDynP(f))) {
		return ""
	} else {
		traw, _ := xarTraitHdr(f)
		kw := xarEnvKw(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tname := xarTraitPascalIn(traw, env, stbl, kw, "ts")
		anames := xarT15NatTraitAssocNames(f)
		avars := xarMapList(
			anames,
			func(a any) any {
				return xarPascalIdent(alStr(a), kw)
			},
		)
		tpset := xarT18bAssocTpset(anames, avars, map[any]any{})
		stblTp := xarStblWithTpset(stbl, tpset)
		allMs := xarT18bDynAllMethods(tkey, stbl)
		lines := xarT18bTsDynMethods(allMs, env, stblTp, kw, nil)
		return alCat("export interface ", tname, "Dyn", func() any {
			if (avars == nil) {
				return ""
			} else {
				return alCat("<", stringJoin(
					xarMapList(
						avars,
						func(v any) any {
							return alCat(v, " = unknown")
						},
					),
					", ",
				), ">")
			}
		}(), " {\n", lines, "}\n\n")
	}
}

// Build `assoc-low -> RenderedVar` map for dyn interface rendering.
// local
func xarT18bAssocTpset(anames any, avars any, acc any) any {
	if ((anames == nil) || (avars == nil)) {
		return acc
	} else {
		return xarT18bAssocTpset(
			alTail(anames),
			alTail(avars),
			alPut(acc, stringDowncase(alStr(alHead(anames))), alHead(avars)),
		)
	}
}

// Render receiver-less TypeScript method signatures for `<Trait>Dyn`.
// local
func xarT18bTsDynMethods(oms any, env any, stblTp any, kw any, acc any) string {
	if (oms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alTail(alHead(oms)))
		pn, pt := xarPrepStructFieldsIn(
	func() any { if pairp(params) { return alTail(params) }; return nil }(),
	env,
	stblTp,
	"ts",
	kw,
	nil,
	nil,
)
		pstr := xarT18bFmtTypedParams(pn, pt, "unknown", ": ", ", ", nil)
		rstr := func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, "ts", kw, env, stblTp) }; return "unknown" }()
		return xarT18bTsDynMethods(
			alTail(oms),
			env,
			stblTp,
			kw,
			alCons(alCat("  ", xarSanitizeIdent(mraw, "ts", kw), "(", pstr, "): ", rstr, ";\n"), acc),
		)
	}
}

// Format `name<sep>type` parameter lists joined by `jsep`.
// local
func xarT18bFmtTypedParams(fs any, ts any, dflt string, sep string, jsep string, acc any) string {
	if (fs == nil) {
		return stringJoin(reverse(acc), jsep)
	} else {
		ty := func() any { if ((ts == nil) || (alHead(ts) == nil)) { return dflt }; return alHead(ts) }()
		return xarT18bFmtTypedParams(
			alTail(fs),
			func() any { if pairp(ts) { return alTail(ts) }; return nil }(),
			dflt,
			sep,
			jsep,
			alCons(alCat(alHead(fs), sep, ty), acc),
		)
	}
}

// Render a dyn-used Rust trait with `&self` receiver methods so `Box<dyn Trait>` is object safe.
func xarT18bRustDynTrait(f any, env any, stbl any) string {
	traw, tyvar := xarTraitHdr(f)
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tname := xarTraitPascalIn(traw, env, stbl, kw, "rust")
	sups := xarMapList(
		xarTraitSuperRaws(f),
		func(r any) any {
			return xarTraitPascalIn(r, env, stbl, kw, "rust")
		},
	)
	anames := xarT15NatTraitAssocNames(f)
	adcls := bytesConcat(
		xarMapList(
			anames,
			func(a any) any {
				return alCat("    type ", xarPascalIdent(alStr(a), kw), ";\n")
			},
		),
	)
	stblTp := xarT18bRustAssocStbl(
		alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__cur_trait_form", f),
		tyvar,
		anames,
		kw,
	)
	body := xarT18bRustDynTraitMethods(xarTraitMethods(f), f, env, stblTp, kw, nil)
	recs := xarTraitImplRecs(tkey, stbl)
	fwd := func() any {
		if ((!alTruthy(xarT15TraitP(f))) &&
			(!(recs == nil)) &&
			(!(alTruthy(xarTraitHasImplInModP(cm, recs))))) {
			return xarRustTraitForwarders(tkey, env, stbl)
		} else {
			return ""
		}
	}()
	return alCat("// ", xarSanitizeComment(xarTraitNote(tname), true), "\n", xarT18bTraitEffComment(f, "// "), "pub trait ", tname, func() any { if (sups == nil) { return "" }; return alCat(": ", stringJoin(sups, " + ")) }(), " {\n", adcls, body, "}\n\n", fwd)
}

// Bind `Self` and `Self::Assoc` into `stbl` for Rust dyn-trait method rendering.
// local
func xarT18bRustAssocStbl(stbl any, tyvar string, anames any, kw any) any {
	__th_1 := func() any { if alEqual(tyvar, "") { return map[any]any{} }; return alPut(map[any]any{}, tyvar, "Self") }()
	__th_2 := xarT18bAddSelfAssocs(anames, kw, __th_1)
	return xarStblWithTpset(stbl, __th_2)
}

// Map each associated type name to `Self::<Assoc>` in a Rust trait type-parameter set.
// local
func xarT18bAddSelfAssocs(anames any, kw any, m any) any {
	if (anames == nil) {
		return m
	} else {
		a := alHead(anames)
		return xarT18bAddSelfAssocs(
			alTail(anames),
			kw,
			alPut(m, stringDowncase(alStr(a)), alCat("Self::", xarPascalIdent(alStr(a), kw))),
		)
	}
}

// Emit `&self` method items (required and default) inside a dyn-used Rust trait.
// local
func xarT18bRustDynTraitMethods(ms any, tf any, env any, stblTp any, kw any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ms)
		dd := xarTraitDfltOf(d, stblTp)
		mraw, params, hasRet, ret := xarTraitMethodParts(d)
		nm := xarSanitizeIdent(mraw, "rust", kw)
		p0 := func() any {
			if pairp(params) {
				ps, _, _ := xarSplitTypedItem(alHead(params))
				return xarSanitizeIdent(alStr(ps), "rust", kw)
			} else {
				return "self"
			}
		}()
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pn, pt := xarPrepStructFieldsIn(restPs, env, stblTp, "rust", kw, nil, nil)
		pstr := xarT18bFmtTypedParams(pn, pt, "Val", ": ", ", ", nil)
		sigPs := func() any { if (alLen(pstr) == 0) { return "&self" }; return alCat("&self, ", pstr) }()
		rstr := func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, "rust", kw, env, stblTp) }; return "Val" }()
		line := func() any {
			if (dd == nil) {
				return alCat("    fn ", nm, "(", sigPs, ") -> ", rstr, ";\n")
			} else {
				bstr := xarT18bRustDynMethodBody(tf, dd, p0, nil, env, stblTp)
				return alCat("    fn ", nm, "(", sigPs, ") -> ", rstr, " {\n", bstr, "    }\n")
			}
		}()
		return xarT18bRustDynTraitMethods(alTail(ms), tf, env, stblTp, kw, alCons(line, acc))
	}
}

// Render a Rust `&self` trait default or impl method body, binding the original receiver param `p0` to `self` or `self.clone()`.
// local
func xarT18bRustDynMethodBody(tf any, dd any, p0 string, doClone bool, env any, stbl any) string {
	st0 := alDel(alDel(stbl, "__cur_trait_form"), "__cur_tpset")
	st1 := func() any {
		if (alTruthy(doClone) || (tf == nil)) {
			return alPut(st0, "__in_trait_impl", true)
		} else {
			_, tyvar := xarTraitHdr(tf)
			if alEqual(tyvar, "") {
				return alPut(st0, "__in_trait_impl", true)
			} else {
				lookup := func(tl any) any {
					return xarTraitFormOf(tl, stbl)
				}
				return alPut(alPut(alPut(st0, "__outer_tparams", []any{xarTraitSelfBound(tf, alHead(alTail(alHead(alTail(tf)))), lookup)}), "__outer_tp_names", alPut(map[any]any{}, tyvar, "Self")), "__in_trait_impl", true)
			}
		}
	}()
	code := xarRenderDefunEnv(alCons(alSym("def"), alTail(dd)), nil, env, st1, "rust")
	open := stringFind(code, " {\n", 0)
	inner := func() any { if (open < 0) { return "" }; return xarTrimTrailingBlank(alSub(code, alWrap((open + 3)), alLen(code))) }()
	n := alLen(inner)
	inner2 := func() any { if ((n >= 2) && alEqual(alSub(inner, alWrap((n - 2)), n), "}\n")) { return alSub(inner, 0, alWrap((n - 2))) }; return inner }()
	bindLine := alCat("        let ", p0, " = ", func() any { if alTruthy(doClone) { return "self.clone()" }; return "self" }(), ";\n")
	return alCat(bindLine, xarIndentBlock(inner2, "    "))
}

// Render a Rust `impl Trait for Type` block for a dyn-used trait, emitting `&self` methods and associated type bindings.
func xarT18bRustDynImpl(f any, env any, stbl any) string {
	traw, ty := xarImplHdr(f)
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarKeyMod(tkey)
	tf := xarTraitFormOf(tkey, stbl)
	tname := xarTraitPascalIn(traw, env, stbl, kw, "rust")
	note := xarSanitizeComment(alCat("Alien impl (", tname, " ", xarTyExprLabel(ty), ")"), true)
	recs := xarTraitImplRecs(tkey, stbl)
	rsEmitFwd := alAnd(
		(!alTruthy(xarT15TraitP(tf))),
		func() any {
			return alAnd(alEqual(cm, tmod), func() any { return xarImplIsLastInModP(f, cm, tmod, recs) })
		},
	)
	fwd := func() any { if alTruthy(rsEmitFwd) { return xarRustTraitForwarders(tkey, env, stbl) }; return "" }()
	tvars, bounds, stblIp := xarImplTparams(f, stbl, "rust", kw)
	tystr := xarRenderTypeIn(ty, "rust", kw, env, xarStblRustDyn(stblIp, "rust"))
	asLines := bytesConcat(
		xarMapList(
			xarT15Assocs(f),
			func(a any) any {
				return alCat("    type ", xarPascalIdent(alStr(alHead(alTail(a))), kw), " = ", xarRenderTypeIn(nth(2, a), "rust", kw, env, stblIp), ";\n")
			},
		),
	)
	ds := xarFilter(
		xarImplMembers(f),
		func(d any) any {
			return (!(alTruthy(xarImplMemberStubP(f, d))))
		},
	)
	stM := func() any { if (xarImplCons(f) == nil) { return stbl }; return alPut(func() any { if (stbl == nil) { return map[any]any{} }; return stbl }(), "__outer_tparams", xarImplCons(f)) }()
	items := xarT18bRustDynImplItems(ds, tf, env, stM, kw, nil)
	return alCat("// ", note, "\nimpl", xarBrTgen(tvars, bounds, env, stbl, kw, "rust", nil), " ", tname, " for ", tystr, " {\n", asLines, items, "}\n\n", fwd)
}

// Render each `&self` method item inside a dyn-used Rust `impl` block.
// local
func xarT18bRustDynImplItems(ds any, tf any, env any, stbl any, kw any, acc any) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		mraw := xarImplMemberName(d)
		nm := xarSanitizeIdent(mraw, "rust", kw)
		params, hasRet, ret := xarDefSigParts(d)
		p0 := func() any {
			if pairp(params) {
				ps, _, _ := xarSplitTypedItem(alHead(params))
				return xarSanitizeIdent(alStr(ps), "rust", kw)
			} else {
				return "_self"
			}
		}()
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pn, pt := xarPrepStructFieldsIn(restPs, env, stbl, "rust", kw, nil, nil)
		pstr := xarT18bFmtTypedParams(pn, pt, "Val", ": ", ", ", nil)
		sigPs := func() any { if (alLen(pstr) == 0) { return "&self" }; return alCat("&self, ", pstr) }()
		rstr := func() any { if alTruthy(hasRet) { return xarRenderTypeIn(ret, "rust", kw, env, stbl) }; return "Val" }()
		bstr := xarT18bRustDynMethodBody(tf, d, p0, true, env, stbl)
		return xarT18bRustDynImplItems(
			alTail(ds),
			tf,
			env,
			stbl,
			kw,
			alCons(alCat("    fn ", nm, "(", sigPs, ") -> ", rstr, " {\n", bstr, "    }\n"), acc),
		)
	}
}

// Emit `#[derive(Clone)]\n` on a Rust struct when it has no `dyn` fields and a dyn trait exists in the program.
func xarT18bRustStructDerive(f any, env any, stbl any) string {
	if ((!(stbl == nil)) &&
		alTruthy(xarT18bStblHasDynP(stbl)) &&
		(!alTruthy(xarT18bHasDynP(alTail(alTail(f)))))) {
		return "#[derive(Clone)]\n"
	} else {
		return ""
	}
}

// Return true when `stbl` records at least one dyn-used trait declaration.
// local
func xarT18bStblHasDynP(stbl any) bool {
	return xarT18bAnyP(
		mapKeys(stbl),
		func(k any) any {
			return alAnd(
				stringEqAt(k, 0, "__trait_"),
				func() any {
					return alAnd(
						(!(alTruthy(stringEqAt(k, 0, "__trait_of_")))),
						func() any {
							return alAnd(
								(!(alTruthy(stringEqAt(k, 0, "__trait_pascal_")))),
								func() any {
									return alAnd(
										(!(alTruthy(stringEqAt(k, 0, "__trait_methods_")))),
										func() any {
											return xarT18bTraitIsDynP(alGet(stbl, k))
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

// Adjust Rust bound-call arguments when calling a `&self` method on a dyn-used trait bound (`&recv` for arg 0).
func xarT18bRustBoundArgs(rawHd string, vals any, env any, stbl any) any {
	if (pairp(vals) && alTruthy(xarT18bMethodIsDynP(rawHd, env, stbl))) {
		a0 := alHead(vals)
		n := alLen(a0)
		base := func() any { if ((n > 8) && alEqual(alSub(a0, alWrap((n - 8)), n), ".clone()")) { return alSub(a0, 0, alWrap((n - 8))) }; return a0 }()
		return alCons(alCat("&", base), alTail(vals))
	} else {
		return vals
	}
}

// Adjust Rust monomorphic forwarder call expression when `tf` is a dyn-used trait (`x.m(args...)`).
func xarT18bRustFwdCall(tf any, tv string, nm string, pn any) string {
	if (alTruthy(xarT18bTraitIsDynP(tf)) && pairp(pn)) {
		return alCat(alHead(pn), ".", nm, "(", stringJoin(alTail(pn), ", "), ")")
	} else {
		return alCat(tv, "::", nm, "(", stringJoin(pn, ", "), ")")
	}
}

// Resolve the JS/TS impl dictionary expression for `(owner-tkey, concrete-ty)`, or `nil` when none matches.
// local
func xarT18bJstsImplObj(ownerTkey string, cty any, env any, stbl any, kw any, lang string) any {
	if (cty == nil) {
		return nil
	} else {
		tf := xarTraitFormOf(ownerTkey, stbl)
		recs := xarTraitImplRecs(ownerTkey, stbl)
		want := xarTyExprLabel(cty)
		wantHead := xarT15NatPatternLabel(cty)
		hit := xarT18bFindImplForTy(recs, want, wantHead)
		if (hit == nil) {
			return nil
		} else {
			imp := xarImplRecForm(hit)
			isT15 := xarT15TraitP(tf)
			tname := xarTraitPascalIn(ownerTkey, env, stbl, kw, lang)
			if alTruthy(isT15) {
				wn := xarT15PjtrWitnessName(alStr(xarT15ImplTrait(imp)), xarT15ImplTypes(imp), env, stbl, kw, lang)
				cs := xarImplCons(imp)
				if (alEqual(lang, "ts") && (!(cs == nil))) {
					return alCat(wn, "()")
				} else {
					return wn
				}
			} else {
				_, ity := xarImplHdr(imp)
				lbl := xarImplLabelIn(ownerTkey, tname, ity, env, stbl, kw, lang)
				cs := xarImplCons(imp)
				if (alEqual(lang, "ts") && (!(cs == nil))) {
					targs := func() any {
						if (pairp(cty) && pairp(alTail(cty))) {
							return xarMapList(
								alTail(cty),
								func(t0 any) any {
									return xarRenderTypeIn(t0, "ts", kw, env, stbl)
								},
							)
						} else {
							return xarMapList(
								cs,
								func(_c any) any {
									return "any"
								},
							)
						}
					}()
					return alCat(lbl, "<", stringJoin(targs, ", "), ">()")
				} else {
					return lbl
				}
			}
		}
	}
}

// Locate the impl record in `recs` matching exact type label `want`, or parameterized head `want-head`.
// local
func xarT18bFindImplForTy(recs any, want string, wantHead string) any {
	exact := alHead(xarFilter(
		recs,
		func(r any) any {
			_, ity := xarImplHdr(xarImplRecForm(r))
			return alEqual(xarTyExprLabel(ity), want)
		},
	))
	if (!(exact == nil)) {
		return exact
	} else {
		return alHead(xarFilter(
			recs,
			func(r any) any {
				_, ity := xarImplHdr(xarImplRecForm(r))
				return alEqual(xarT15NatPatternLabel(ity), wantHead)
			},
		))
	}
}

// Render JS/TS method closure entries `{ m1: (a, b) => Impl.m1(__d, a, b), ... }` for `pack-dyn`.
// local
func xarT18bJstsPackEntries(oms any, cty any, env any, stbl any, kw any, lang string, traw string, acc any) string {
	if (oms == nil) {
		return stringJoin(reverse(acc), ", ")
	} else {
		owner := alHead(alHead(oms))
		mdecl := alTail(alHead(oms))
		tf := xarTraitFormOf(owner, stbl)
		obj := xarT18bJstsImplObj(owner, cty, env, stbl, kw, lang)
		mraw, params, _, _ := xarTraitMethodParts(mdecl)
		mnm := xarSanitizeIdent(mraw, lang, kw)
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pnames := xarMapList(
			restPs,
			func(p any) any {
				ps, _, _ := xarSplitTypedItem(p)
				return xarSanitizeIdent(alStr(ps), lang, kw)
			},
		)
		pstr := func() any {
			if alEqual(lang, "ts") {
				pn, pt := xarPrepStructFieldsIn(restPs, env, stbl, "ts", kw, nil, nil)
				return xarT18bFmtTypedParams(pn, pt, "unknown", ": ", ", ", nil)
			} else {
				return stringJoin(pnames, ", ")
			}
		}()
		callArgs := func() any { if (pnames == nil) { return "__d" }; return alCat("__d, ", stringJoin(pnames, ", ")) }()
		if (!(obj == nil)) {
			return xarT18bJstsPackEntries(
				alTail(oms),
				cty,
				env,
				stbl,
				kw,
				lang,
				traw,
				alCons(alCat(mnm, ": (", pstr, ") => ", obj, ".", mnm, "(", callArgs, ")"), acc),
			)
		} else if ((!(tf == nil)) && (!alTruthy(xarT15TraitP(tf))) && (!(xarTraitImplRecs(owner, stbl) == nil))) {
			return xarT18bJstsPackEntries(
				alTail(oms),
				cty,
				env,
				stbl,
				kw,
				lang,
				traw,
				alCons(alCat(mnm, ": (", pstr, ") => ", mnm, "(", callArgs, ")"), acc),
			)
		} else {
			panic(alCat("render: (pack-dyn ", traw, ") requires a statically known receiver type in ", lang))
		}
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in Python, JavaScript, TypeScript, or Rust.
func xarT18bPjtrDynPack(args any, env any, stbl any, lang string) string {
	meta := alHead(args)
	tkey := alHead(meta)
	cty := alHead(alTail(meta))
	spec := nth(2, meta)
	retTy := nth(3, meta)
	eStr := xarRenderExpr(alHead(alTail(args)), env, stbl, lang)
	kw := xarEnvKw(env)
	tf := xarTraitFormOf(tkey, stbl)
	if alEqual(lang, "rust") {
		return alCat("(Box::new(", eStr, ") as ", xarT18bRenderDynType(retTy, "rust", kw, env, stbl, nil), ")")
	} else if alEqual(lang, "py") {
		if ((!(tf == nil)) && alTruthy(xarT15TraitP(tf))) {
			hit := func() any {
				if (cty == nil) {
					return nil
				} else {
					return xarT18bFindImplForTy(
						xarTraitImplRecs(tkey, stbl),
						xarTyExprLabel(cty),
						xarT15NatPatternLabel(cty),
					)
				}
			}()
			if (hit == nil) {
				panic(alCat("render: (pack-dyn ", formatSexp(spec), ") requires a statically known receiver type in py"))
			} else {
				wn := xarT15PjtrWitnessName(
					alStr(xarT15ImplTrait(xarImplRecForm(hit))),
					xarT15ImplTypes(xarImplRecForm(hit)),
					env,
					stbl,
					kw,
					"py",
				)
				return alCat("(", wn, ", ", eStr, ")")
			}
		} else {
			return eStr
		}
	} else {
		if (tf == nil) {
			panic(alCat("render: (pack-dyn ", formatSexp(spec), ") for undeclared trait is not supported in ", lang))
		} else {
			oms := xarT18bDynAllMethods(tkey, stbl)
			ents := xarT18bJstsPackEntries(oms, cty, env, stbl, kw, lang, formatSexp(spec), nil)
			dty := func() any { if (alEqual(lang, "ts") && (!(cty == nil))) { return alCat(": ", xarRenderTypeIn(cty, "ts", kw, env, stbl)) }; return "" }()
			tann := func() any { if alEqual(lang, "ts") { return alCat(": ", xarT18bRenderDynType(retTy, "ts", kw, env, stbl, nil)) }; return "" }()
			return alCat("((__d", dty, ")", tann, " => ({ ", ents, " }))(", eStr, ")")
		}
	}
}

// Coerce string literals to `String` on Rust `dyn` method call arguments whose trait method param is `str`.
// local
func xarT18bRustDynCallArgs(rawArgs any, vals any, params any, stbl any, acc any) any {
	if (vals == nil) {
		return reverse(acc)
	} else {
		v := alHead(vals)
		r := func() any { if pairp(rawArgs) { return alHead(rawArgs) }; return nil }()
		p := func() any { if pairp(params) { return alHead(params) }; return nil }()
		isStr := alAnd(
			(!(p == nil)),
			func() any {
				return func() any {
					_, ht, ty := xarSplitTypedItem(p)
					return alAnd(
						ht,
						func() any {
							return alAnd(symbolp(ty), func() any { return xarStrEq2(stringDowncase(alStr(ty)), "str", "string") })
						},
					)
				}()
			},
		)
		out := func() any { if (alTruthy(isStr) && (stringp(r) || alEq(xarInferArgTy(r, stbl), alSym("str")))) { return func() any { if alTruthy(xarStrContainsP(v, ".to_string()")) { return v }; return alCat(xarWrapRecv(v), ".to_string()") }() }; return v }()
		return xarT18bRustDynCallArgs(
			func() any { if pairp(rawArgs) { return alTail(rawArgs) }; return nil }(),
			alTail(vals),
			func() any { if pairp(params) { return alTail(params) }; return nil }(),
			stbl,
			alCons(out, acc),
		)
	}
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in Python, JavaScript, TypeScript, or Rust.
func xarT18bPjtrDynCall(args any, env any, stbl any, lang string) string {
	meta := alHead(args)
	tkey := alHead(meta)
	owner := alHead(alTail(meta))
	mraw := alStr(nth(2, meta))
	recvAst := alHead(alTail(args))
	callAsts := alTail(alTail(args))
	kw := xarEnvKw(env)
	tf := xarTraitFormOf(tkey, stbl)
	otf := xarTraitFormOf(owner, stbl)
	recv := xarRenderExpr(recvAst, env, stbl, lang)
	vals0 := xarRenderExprList(callAsts, env, stbl, lang, nil)
	mnm := xarSanitizeIdent(mraw, lang, kw)
	if alEqual(lang, "py") {
		if ((!(tf == nil)) && alTruthy(xarT15TraitP(tf))) {
			a := func() any { if (vals0 == nil) { return alCat(xarWrapRecv(recv), "[1]") }; return alCat(xarWrapRecv(recv), "[1], ", stringJoin(vals0, ", ")) }()
			return alCat(xarWrapRecv(recv), "[0].", mnm, "(", a, ")")
		} else if (!(xarTraitImplRecs(owner, stbl) == nil)) {
			fn := xarEnvLookupInOpt(mraw, env, stbl, "py", nil)
			return alCat(fn, "(", stringJoin(alCons(recv, vals0), ", "), ")")
		} else {
			return alCat(xarWrapRecv(recv), ".", mnm, "(", stringJoin(vals0, ", "), ")")
		}
	} else if alEqual(lang, "rust") {
		mdecl := func() any {
			if (otf == nil) {
				return nil
			} else {
				return alHead(xarFilter(
					xarTraitMethods(otf),
					func(d any) any {
						return alEqual(stringDowncase(alStr(alHead(d))), stringDowncase(mraw))
					},
				))
			}
		}()
		ps := func() any {
			if (mdecl == nil) {
				return nil
			} else {
				_, p0, _, _ := xarTraitMethodParts(mdecl)
				if pairp(p0) {
					return alTail(p0)
				} else {
					return nil
				}
			}
		}()
		vals := xarT18bRustDynCallArgs(callAsts, vals0, ps, stbl, nil)
		return alCat(xarWrapRecv(recv), ".", mnm, "(", stringJoin(vals, ", "), ")")
	} else {
		return alCat(xarWrapRecv(recv), ".", mnm, "(", stringJoin(vals0, ", "), ")")
	}
}

// Return true when `ty` is a non-generic local struct defined in this Go package (can hold Go receiver methods directly).
// local
func xarT18bGoLocalStructP(ty any, env any, stbl any) bool {
	if ((stbl == nil) || (!symbolp(ty))) {
		return nil
	} else {
		low := stringDowncase(alStr(ty))
		cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
		key := func() any { if ((!(cm == nil)) && alHas(stbl, alCat("__is_struct_", cm, "/", low))) { return alCat(cm, "/", low) }; return low }()
		return (alHas(stbl, alCat("__is_struct_", key)) && (alGet(stbl, alCat("__type_tparams_", key)) == nil))
	}
}

// Go wrapper struct name for a non-local or T15 impl packed into `dyn` (`sourceDynI64`).
// local
func xarT18bGoWrapName(tname string, ty any, env any, stbl any, kw any) string {
	return xarGoSanitizeIdent(alCat(tname, "-dyn-", xarGoImplTyLabel(ty, env, stbl)), kw)
}

// Render a Go non-generic `type Source interface { readKey(k string) *string }` for a unary dyn-used trait.
func xarT18bGoDynTrait(f any, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	tname := xarGoTraitNameIn(traw, env, stbl, kw)
	sups := xarMapList(
		xarTraitSuperRaws(f),
		func(r any) any {
			return alCat("\t", xarGoTraitNameIn(r, env, stbl, kw), "\n")
		},
	)
	body := xarT18bGoDynIfaceMethods(xarTraitMethods(f), env, stbl, kw, nil, nil)
	return alCat("// ", xarSanitizeComment(xarTraitNote(tname), nil), "\n", xarT18bTraitEffComment(f, "// "), "type ", tname, " interface {\n", bytesConcat(sups), body, "}\n\n")
}

// Render a companion `type SeqDyn[Elem any] interface { seqHead() Elem }` after a T15 dyn-used Go trait.
func xarT18bGoT15DynIface(f any, env any, stbl any) string {
	if (!alTruthy(xarT18bTraitIsDynP(f))) {
		return ""
	} else {
		traw, _ := xarTraitHdr(f)
		kw := xarEnvKw(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		tname := xarGoTraitNameIn(traw, env, stbl, kw)
		anames := xarT15NatTraitAssocNames(f)
		avars := xarMapList(
			anames,
			func(a any) any {
				return xarGoPascalIdent(alStr(a), kw)
			},
		)
		tpset := xarT18bAssocTpset(anames, avars, map[any]any{})
		stblTp := xarStblWithTpset(stbl, tpset)
		allMs := xarMapList(xarT18bDynAllMethods(tkey, stbl), cdr)
		body := xarT18bGoDynIfaceMethods(allMs, env, stblTp, kw, tpset, nil)
		return alCat("type ", tname, "Dyn", func() any {
			if (avars == nil) {
				return ""
			} else {
				return alCat("[", stringJoin(
					xarMapList(
						avars,
						func(v any) any {
							return alCat(v, " any")
						},
					),
					", ",
				), "]")
			}
		}(), " interface {\n", body, "}\n\n")
	}
}

// Emit receiver-less Go interface method signatures for a `dyn` interface.
// local
func xarT18bGoDynIfaceMethods(ms any, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		return xarT18bGoDynIfaceMethods(
			alTail(ms),
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("\t", xarGoSanitizeIdent(mraw, kw), "(", xarGoSigParams(restPs, env, stbl, kw, tpset, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetTypeTp(ret, kw, env, stbl, tpset) }; return "any" }(), "\n"), acc),
		)
	}
}

// Render Go receiver methods (on local structs) or a wrapper struct (for builtins/non-local/T15 types) for a dyn impl.
func xarT18bGoDynImplExtra(f any, env any, stbl any) string {
	traw, ty := xarImplHdr(f)
	kw := xarEnvKw(env)
	cm := xarEnvCurmod(env)
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tf := xarTraitFormOf(tkey, stbl)
	if ((tf == nil) || (!alTruthy(xarT18bTraitIsDynP(tf))) || (!(xarImplCons(f) == nil))) {
		return ""
	} else {
		tname := xarGoTraitNameIn(traw, env, stbl, kw)
		isT15 := xarT15TraitP(tf)
		tystr := xarGoRenderType(ty, kw, env, stbl)
		direct := alAnd((!alTruthy(isT15)), func() any { return xarT18bGoLocalStructP(ty, env, stbl) })
		base := xarImplBaseRawIn(tkey, cm, ty)
		if alTruthy(direct) {
			return alCat(xarT18bGoDirectMethods(xarImplMembers(f), tystr, base, env, stbl, kw, nil), "var _ ", tname, " = ", tystr, "{}\n\n")
		} else {
			wn := xarT18bGoWrapName(tname, ty, env, stbl, kw)
			oms := xarT18bDynAllMethods(tkey, stbl)
			anames := xarT15NatTraitAssocNames(tf)
			bmap := xarT18bAssocBindMap(
				xarMapList(
					xarT15Assocs(f),
					func(a any) any {
						return alCons(alHead(alTail(a)), nth(2, a))
					},
				),
				map[any]any{},
			)
			aargs := xarT18bRenderAssocVals(anames, bmap, "go", kw, env, stbl, nil)
			iface := func() any { if (!alTruthy(isT15)) { return tname }; return alCat(tname, "Dyn[", stringJoin(aargs, ", "), "]") }()
			msCode := xarT18bGoWrapMethods(oms, wn, ty, bmap, env, stbl, kw, nil)
			return alCat("type ", wn, " struct{ recv ", tystr, " }\n\n", msCode, "var _ ", iface, " = ", wn, "{}\n\n")
		}
	}
}

// Emit direct Go value-receiver methods on local struct `tystr` forwarding to per-impl functions.
// local
func xarT18bGoDirectMethods(ds any, tystr string, base string, env any, stbl any, kw any, acc any) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		mlow := stringDowncase(xarImplMemberName(d))
		fn := xarGoModFnName(alCat(base, "-", mlow), env, stbl, kw)
		params, hasRet, ret := xarDefSigParts(d)
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		rargs := xarGoSigArgs(restPs, kw, nil)
		allArgs := func() any { if (alLen(rargs) == 0) { return "x" }; return alCat("x, ", rargs) }()
		return xarT18bGoDirectMethods(
			alTail(ds),
			tystr,
			base,
			env,
			stbl,
			kw,
			alCons(alCat("func (x ", tystr, ") ", xarGoSanitizeIdent(mlow, kw), "(", xarGoSigParams(restPs, env, stbl, kw, nil, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, env, stbl) }; return "any" }(), " {\n", "\treturn ", fn, "(", allArgs, ")\n}\n\n"), acc),
		)
	}
}

// Emit wrapper methods on Go struct `wn` for all trait + supertrait methods.
// local
func xarT18bGoWrapMethods(oms any, wn string, ty any, bmap any, env any, stbl any, kw any, acc any) string {
	if (oms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		owner := alHead(alHead(oms))
		mdecl := alTail(alHead(oms))
		otf := xarTraitFormOf(owner, stbl)
		isT15 := xarT15TraitP(otf)
		cm := xarEnvCurmod(env)
		mraw, params, hasRet, ret0 := xarTraitMethodParts(mdecl)
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		rargs := xarGoSigArgs(restPs, kw, nil)
		allArgs := func() any { if (alLen(rargs) == 0) { return "w.recv" }; return alCat("w.recv, ", rargs) }()
		ret := xarT18bSubstAssocs(ret0, bmap)
		call := func() any { if alTruthy(isT15) { return alCat(xarT15GoWitnessName(alSym(xarKeyBase(owner)), []any{ty}, kw, stbl), "{}.", xarT15GoMethodName(mraw, kw), "(", allArgs, ")") }; return alCat(xarGoModFnName(alCat(xarImplBaseRawIn(owner, cm, ty), "-", stringDowncase(mraw)), env, stbl, kw), "(", allArgs, ")") }()
		return xarT18bGoWrapMethods(
			alTail(oms),
			wn,
			ty,
			bmap,
			env,
			stbl,
			kw,
			alCons(alCat("func (w ", wn, ") ", xarGoSanitizeIdent(mraw, kw), "(", xarGoSigParams(restPs, env, stbl, kw, nil, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, env, stbl) }; return "any" }(), " {\n", "\treturn ", call, "\n}\n\n"), acc),
		)
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in Go as `Source(e)` (or `Source(sourceDynI64{recv: e})`).
func xarT18bGoDynPack(args any, env any, stbl any) string {
	meta := alHead(args)
	tkey := alHead(meta)
	cty := alHead(alTail(meta))
	spec := nth(2, meta)
	retTy := nth(3, meta)
	kw := xarEnvKw(env)
	tf := xarTraitFormOf(tkey, stbl)
	eStr := xarGoRenderExpr(alHead(alTail(args)), env, stbl)
	iface := xarT18bRenderDynType(retTy, "go", kw, env, stbl, nil)
	if (tf == nil) {
		panic(alCat("render: (pack-dyn ", formatSexp(spec), ") for undeclared trait is not supported in go"))
	} else if (cty == nil) {
		panic(alCat("render: (pack-dyn ", formatSexp(spec), ") requires a statically known receiver type in go"))
	} else if ((!alTruthy(xarT15TraitP(tf))) && alTruthy(xarT18bGoLocalStructP(cty, env, stbl))) {
		return alCat(iface, "(", eStr, ")")
	} else {
		wn := xarT18bGoWrapName(xarGoTraitNameIn(tkey, env, stbl, kw), cty, env, stbl, kw)
		return alCat(iface, "(", wn, "{recv: ", eStr, "})")
	}
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in Go as `d.readKey(k)` (direct slice index for `vec-ref`/`at`, narrowing `any` expressions when needed).
func xarT18bGoDynCall(args any, env any, stbl any) string {
	meta := alHead(args)
	mraw := alStr(nth(2, meta))
	spec := nth(3, meta)
	kw := xarEnvKw(env)
	recvAst := alHead(alTail(args))
	isIdx := alAnd(
		pairp(recvAst),
		func() any {
			return alAnd(
				symbolp(alHead(recvAst)),
				func() any {
					return alAnd(
						xarStrEq2(stringDowncase(alStr(alHead(recvAst))), "vec-ref", "at"),
						func() any {
							return (pairp(alTail(recvAst)) && pairp(alTail(alTail(recvAst))))
						},
					)
				},
			)
		},
	)
	iface := xarT18bRenderDynType([]any{alSym("dyn"), spec}, "go", kw, env, stbl, nil)
	recv := func() any {
		if alTruthy(isIdx) {
			return alCat(xarGoWrapRecv(xarGoRenderExpr(alHead(alTail(recvAst)), env, stbl)), "[", xarGoRenderExpr(nth(2, recvAst), env, stbl), "]")
		} else if (symbolp(recvAst) || (pairp(recvAst) && alEq(alHead(recvAst), alSym("__xar_t18b_dyn_pack")))) {
			return xarGoWrapRecv(xarGoRenderExpr(recvAst, env, stbl))
		} else {
			return alCat("alNarrow[", iface, "](", xarGoRenderExpr(recvAst, env, stbl), ")")
		}
	}()
	vals := xarGoRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(recv, ".", xarGoSanitizeIdent(mraw, kw), "(", stringJoin(vals, ", "), ")")
}

// Return the Go element type string when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
func xarT18bGoDynListElem(args any, env any, stbl any) any {
	if (!pairp(args)) {
		return nil
	} else {
		t0 := xarT18bPackRetTy(alHead(args))
		if ((!(t0 == nil)) &&
			alTruthy(xarAllP(
				alTail(args),
				func(a any) any {
					return alEqual(xarT18bPackRetTy(a), t0)
				},
			))) {
			return xarT18bRenderDynType(t0, "go", xarEnvKw(env), env, stbl, nil)
		} else {
			return nil
		}
	}
}

// Return true when `f` is a parameterized impl targeting a local generic struct `(StructName t1 ...)`.
func xarT18bGoPstructImplP(f any, env any, stbl any) bool {
	cs := xarImplCons(f)
	if ((cs == nil) || (stbl == nil)) {
		return nil
	} else {
		_, ty := xarImplHdr(f)
		if (pairp(ty) && symbolp(alHead(ty)) && pairp(alTail(ty))) {
			low := stringDowncase(alStr(alHead(ty)))
			cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
			key := func() any { if ((!(cm == nil)) && alHas(stbl, alCat("__is_struct_", cm, "/", low))) { return alCat(cm, "/", low) }; return low }()
			return (alHas(stbl, alCat("__is_struct_", key)) &&
				(!(alGet(stbl, alCat("__type_tparams_", key)) == nil)))
		} else {
			panic("non-exhaustive")
		}
	}
}

// Return true when `ty` mentions any type parameter declared in `cs`.
// local
func xarT18bTyMentionsAnyP(ty any, cs any) bool {
	return xarT18bAnyP(
		cs,
		func(c any) any {
			return xarT18bTyMentionsP(
				ty,
				stringDowncase(alStr(func() any { if pairp(c) { return alHead(c) }; return c }())),
				nil,
			)
		},
	)
}

// Return true when impl method `d` can dispatch via a monomorphic Go interface method on receiver param 0.
// local
func xarT18bGoPstructMethodOkP(d any, ty any, cs any) bool {
	params, hasRet, ret := xarDefSigParts(d)
	return (pairp(params) &&
		alTruthy(func() any {
			_, ht0, ty0 := xarSplitTypedItem(alHead(params))
			return alAnd(ht0, func() any { return alEqual(ty0, ty) })
		}()) &&
		(!(alTruthy(xarT18bAnyP(
			alTail(params),
			func(p any) any {
				_, ht, pt := xarSplitTypedItem(p)
				return alAnd(ht, func() any { return xarT18bTyMentionsAnyP(pt, cs) })
			},
		)))) &&
		((!alTruthy(hasRet)) || (!(alTruthy(xarT18bTyMentionsAnyP(ret, cs))))))
}

// Go interface-method name for a parameterized generic struct impl (`alDispStoreStoreGet`).
// local
func xarT18bGoPstructMname(tkey string, mlow string, kw any) string {
	return xarGoSanitizeIdent(alCat("al-disp-", xarSlashToDash(tkey), "-", mlow), kw)
}

// Format bare Go parameter types (`int64, string`) for an inline interface assertion signature.
// local
func xarT18bGoParamTypes(ps any, env any, stbl any, kw any, acc any) string {
	if (!pairp(ps)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		_, ht, ty := xarSplitTypedItem(alHead(ps))
		return xarT18bGoParamTypes(
			alTail(ps),
			env,
			stbl,
			kw,
			alCons(func() any { if alTruthy(ht) { return xarGoRenderType(ty, kw, env, stbl) }; return "any" }(), acc),
		)
	}
}

// Go receiver declarations can name positional type variables, not partial or repeated type patterns.
// local
func xarT18bGoPstructBareArgsP(args any, cs any, seen any) bool {
	if (args == nil) {
		return true
	} else {
		arg := alHead(args)
		nm := func() any { if symbolp(arg) { return stringDowncase(alStr(arg)) }; return "" }()
		return ((!(alEqual(nm, ""))) &&
			(!(alHas(seen, nm))) &&
			alTruthy(xarT18bAnyP(
				cs,
				func(c any) any {
					return alEqual(nm, stringDowncase(alStr(func() any { if pairp(c) { return alHead(c) }; return c }())))
				},
			)) &&
			alTruthy(xarT18bGoPstructBareArgsP(alTail(args), cs, alPut(seen, nm, true))))
	}
}

// Emit Go receiver methods on a local generic struct for a parameterized impl so multi-impl forwarders
// dispatch any instantiation (`Wrap[Adder]`, `Wrap[Fixed]`) safely, or fail closed if Go cannot express the pattern.
func xarT18bGoPstructMethods(f any, tkey string, base string, tvars any, stblIp any, env any, stbl any, kw any) string {
	if (!(alTruthy(xarT18bGoPstructImplP(f, env, stbl)))) {
		return ""
	} else {
		traw, ty := xarImplHdr(f)
		cs := xarImplCons(f)
		ds := xarImplMembers(f)
		bad := xarFilter(
			ds,
			func(d any) any {
				return (!(alTruthy(xarT18bGoPstructMethodOkP(d, ty, cs))))
			},
		)
		if (pairp(bad) || (!(alTruthy(xarT18bGoPstructBareArgsP(alTail(ty), cs, map[any]any{}))))) {
			panic(alCat("render: parameterized generic struct impl ", traw, " ", formatSexp(ty), " is not supported in go"))
		} else {
			recvTy := xarGoRenderType(ty, kw, env, stblIp)
			targs := alCat("[", stringJoin(tvars, ", "), "]")
			return xarT18bGoPstructMethodsLoop(ds, tkey, base, recvTy, targs, env, stbl, kw, nil)
		}
	}
}

// Emit one Go receiver method per member of a parameterized generic struct impl.
// local
func xarT18bGoPstructMethodsLoop(ds any, tkey string, base string, recvTy string, targs string, env any, stbl any, kw any, acc any) string {
	if (ds == nil) {
		return bytesConcat(reverse(acc))
	} else {
		d := alHead(ds)
		mlow := stringDowncase(xarImplMemberName(d))
		dm := xarT18bGoPstructMname(tkey, mlow, kw)
		fn := alCat(xarGoModFnName(alCat(base, "-", mlow), env, stbl, kw), targs)
		params, hasRet, ret := xarDefSigParts(d)
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		rargs := xarGoSigArgs(restPs, kw, nil)
		allArgs := func() any { if (alLen(rargs) == 0) { return "x" }; return alCat("x, ", rargs) }()
		return xarT18bGoPstructMethodsLoop(
			alTail(ds),
			tkey,
			base,
			recvTy,
			targs,
			env,
			stbl,
			kw,
			alCons(alCat("func (x ", recvTy, ") ", dm, "(", xarGoSigParams(restPs, env, stbl, kw, nil, nil), ") ", func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, env, stbl) }; return "any" }(), " {\n", "\treturn ", fn, "(", allArgs, ")\n}\n\n"), acc),
		)
	}
}

// Emit a Go forwarder clause dispatching a parameterized generic struct impl through its monomorphic interface method,
// or `nil` when `f` is not a local generic struct impl.
func xarT18bGoPstructFwdClause(f any, d any, tkey string, mlow string, fnames any, vn string, last bool, ienv any, stbl any, kw any) any {
	if (!(alTruthy(xarT18bGoPstructImplP(f, ienv, stbl)))) {
		return nil
	} else {
		traw, ty := xarImplHdr(f)
		cs := xarImplCons(f)
		if ((!(alTruthy(xarT18bGoPstructMethodOkP(d, ty, cs)))) ||
			(fnames == nil) ||
			(!(alEqual(vn, alHead(fnames))))) {
			panic(alCat("render: parameterized generic struct impl ", traw, " ", formatSexp(ty), " is not supported in go"))
		} else {
			params, hasRet, ret := xarDefSigParts(d)
			dm := xarT18bGoPstructMname(tkey, mlow, kw)
			restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
			ptys := xarT18bGoParamTypes(restPs, ienv, stbl, kw, nil)
			rty := func() any { if alTruthy(hasRet) { return xarGoRenderRetType(ret, kw, ienv, stbl) }; return "any" }()
			iface := alCat("interface{ ", dm, "(", ptys, ") ", rty, " }")
			aargs := xarGoAssertArgs(alTail(fnames), restPs, ienv, stbl, kw, nil)
			if alTruthy(last) {
				return alCat("\treturn ", vn, ".(", iface, ").", dm, "(", aargs, ")\n")
			} else {
				return alCat("\tif __w, ok := ", vn, ".(", iface, "); ok {\n\t\treturn __w.", dm, "(", aargs, ")\n\t}\n")
			}
		}
	}
}

// Return the `(dyn ...)` result type of `e` when `e` is a `__xar_t18b_dyn_pack`, else `nil`.
// local
func xarT18bPackRetTy(e any) any {
	if (pairp(e) && alEq(alHead(e), alSym("__xar_t18b_dyn_pack")) && pairp(alTail(e))) {
		return nth(3, alHead(alTail(e)))
	} else {
		return nil
	}
}

// Canonical Erlang atom tag identifying `(tkey, concrete-ty)` inside `{dyn, Tag, Recv}` (e.g. `source_mem`).
// local
func xarT18bErlDynTag(tkey string, ty any, env any, stbl any, kw any) string {
	return xarErlFlatFnName(alCat(xarKeyBase(tkey), "-", xarTyExprLabel(ty)), nil, kw, stbl)
}

// Canonical Erlang dispatcher function name `al_dyn_<trait>_<method>` for a dyn-used trait method.
// local
func xarT18bErlDynFn(tkey string, mraw string, kw any, stbl any) string {
	return xarErlFlatFnName(alCat("al-dyn-", xarKeyBase(tkey), "-", stringDowncase(mraw)), nil, kw, stbl)
}

// Emit `al_dyn_<trait>_<method>({dyn, Tag, Recv}, ...)` Erlang dispatchers for a dyn-used trait at its last impl.
func xarT18bErlDynDispatchers(tkey string, recs any, env any, stbl any) string {
	tf := xarTraitFormOf(tkey, stbl)
	if ((tf == nil) || (!alTruthy(xarT18bTraitIsDynP(tf)))) {
		return ""
	} else {
		oms := xarT18bDynAllMethods(tkey, stbl)
		kw := xarErlEnvKw(env)
		return xarT18bErlDynDispLoop(oms, tkey, recs, env, stbl, kw, nil)
	}
}

// Emit one `al_dyn_<trait>_<method>` function per method in `oms`.
// local
func xarT18bErlDynDispLoop(oms any, tkey string, recs any, env any, stbl any, kw any, acc any) string {
	if (oms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		owner := alHead(alHead(oms))
		mdecl := alTail(alHead(oms))
		otf := xarTraitFormOf(owner, stbl)
		isT15 := xarT15TraitP(otf)
		mraw, params, _, _ := xarTraitMethodParts(mdecl)
		dname := xarT18bErlDynFn(tkey, mraw, kw, stbl)
		pvars := xarErlParamVars(func() any { if pairp(params) { return alTail(params) }; return nil }(), nil)
		clauses := xarT18bErlDynClauses(
			dname,
			tkey,
			owner,
			stringDowncase(mraw),
			isT15,
			recs,
			pvars,
			kw,
			stbl,
			nil,
		)
		return xarT18bErlDynDispLoop(alTail(oms), tkey, recs, env, stbl, kw, alCons(clauses, acc))
	}
}

// Build the clauses of one `al_dyn_<trait>_<method>` Erlang dispatcher over every impl record in `recs`.
// local
func xarT18bErlDynClauses(dname string, tkey string, owner string, mlow string, isT15 bool, recs any, pvars any, kw any, stbl any, acc any) string {
	if (recs == nil) {
		return bytesConcat(reverse(acc))
	} else {
		rec := alHead(recs)
		f := xarImplRecForm(rec)
		imod := xarImplRecMod(rec)
		last := (alTail(recs) == nil)
		_, ty := xarImplHdr(f)
		tag := xarT18bErlDynTag(tkey, ty, nil, stbl, kw)
		callFn := func() any { if alTruthy(isT15) { return xarT15ErlImplFnRaw(mlow, xarT15ImplTypes(f), kw, stbl) }; return xarErlFlatFnName(alCat(xarImplBaseRawIn(owner, imod, ty), "-", mlow), imod, kw, stbl) }()
		aList := func() any { if (pvars == nil) { return "Recv" }; return alCat("Recv, ", stringJoin(pvars, ", ")) }()
		hArgs := func() any { if (pvars == nil) { return alCat("{dyn, ", tag, ", Recv}") }; return alCat("{dyn, ", tag, ", Recv}, ", stringJoin(pvars, ", ")) }()
		cl := alCat(dname, "(", hArgs, ") ->\n    ", callFn, "(", aList, ")", func() any { if alTruthy(last) { return ".\n\n" }; return ";\n" }())
		return xarT18bErlDynClauses(
			dname,
			tkey,
			owner,
			mlow,
			isT15,
			alTail(recs),
			pvars,
			kw,
			stbl,
			alCons(cl, acc),
		)
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in Erlang as `{dyn, <tag>, <E>}` per Design Section 10.2.
func xarT18bErlDynPack(args any, env any, stbl any) (any, any) {
	meta := alHead(args)
	tkey := alHead(meta)
	cty := alHead(alTail(meta))
	spec := nth(2, meta)
	kw := xarErlEnvKw(env)
	tf := xarTraitFormOf(tkey, stbl)
	if ((tf == nil) || (cty == nil)) {
		panic(alCat("render: (pack-dyn ", formatSexp(spec), ") requires a statically known receiver type in erl"))
	} else {
		hit := xarT18bFindImplForTy(
			xarTraitImplRecs(tkey, stbl),
			xarTyExprLabel(cty),
			xarT15NatPatternLabel(cty),
		)
		if (hit == nil) {
			panic(alCat("render: (pack-dyn ", formatSexp(spec), ") has no matching impl for ", formatSexp(cty), " in erl"))
		} else {
			_, ity := xarImplHdr(xarImplRecForm(hit))
			es, u1 := xarErlExpr(alHead(alTail(args)), env, stbl, nil, 0)
			return alCat("{dyn, ", xarT18bErlDynTag(tkey, ity, env, stbl, kw), ", ", es, "}"), u1
		}
	}
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in Erlang as `al_dyn_<trait>_<method>(Recv, Args...)`.
func xarT18bErlDynCall(args any, env any, stbl any) (any, any) {
	meta := alHead(args)
	tkey := alHead(meta)
	mraw := alStr(nth(2, meta))
	kw := xarErlEnvKw(env)
	dname := xarT18bErlDynFn(tkey, mraw, kw, stbl)
	avals, u1 := xarErlExprList(alTail(args), env, stbl, nil)
	return alCat(dname, "(", stringJoin(avals, ", "), ")"), u1
}

// Build the C++20 `make_<trait>_dyn` factory function name for trait `traw` in `env`/`stbl`.
// local
func xarT18bCppMakeDynName(traw string, env any, stbl any, kw any) string {
	tkey := xarResolveTraitKeyEnv(traw, env, stbl)
	tmod := xarKeyMod(tkey)
	cm := func() any { if (env == nil) { return nil }; return xarEnvCurmod(env) }()
	fn := xarCppSanitizeIdent(alCat("make-", xarKeyBase(tkey), "-dyn"), kw)
	if ((tmod == nil) || alEqual(tmod, cm)) {
		return fn
	} else {
		return alCat(xarCppFmtModPath(tmod, kw), "::", fn)
	}
}

// Emit C++20 `SourceDyn` base class, `SourceDynModel<T>` wrapper, and `make_source_dyn<T>` factory for a dyn-used trait.
func xarT18bCppDynCompanion(f any, env any, stbl any) string {
	if (!alTruthy(xarT18bTraitIsDynP(f))) {
		return ""
	} else {
		traw, tyvar := xarTraitHdr(f)
		kw := xarEnvKw(env)
		tkey := xarResolveTraitKeyEnv(traw, env, stbl)
		cname := xarCppTraitNameIn(traw, env, stbl, kw)
		dname := alCat(cname, "Dyn")
		mname := alCat(cname, "DynModel")
		mk := xarCppSanitizeIdent(alCat("make-", xarKeyBase(tkey), "-dyn"), kw)
		isT15 := xarT15TraitP(f)
		anames := xarT15NatTraitAssocNames(f)
		avars := xarMapList(
			anames,
			func(a any) any {
				return xarPascalIdent(alStr(a), kw)
			},
		)
		tpset := xarT18bAssocTpset(anames, avars, map[any]any{})
		abmap := xarT18bAssocBindMap(
			xarMapList(
				anames,
				func(a any) any {
					return alCons(a, a)
				},
			),
			map[any]any{},
		)
		stblTp := xarStblWithTpset(stbl, tpset)
		oms := xarT18bDynAllMethods(tkey, stbl)
		tplBase := func() any {
			if (avars == nil) {
				return ""
			} else {
				return alCat("template <", stringJoin(
					xarMapList(
						avars,
						func(v any) any {
							return alCat("typename ", v)
						},
					),
					", ",
				), ">\n")
			}
		}()
		baseTargs := func() any {
			if (anames == nil) {
				return ""
			} else {
				return alCat("<", stringJoin(
					xarMapList(
						anames,
						func(a any) any {
							return alCat("typename ", cname, "<T>::", xarPascalIdent(alStr(a), kw))
						},
					),
					", ",
				), ">")
			}
		}()
		baseInst := alCat(dname, baseTargs)
		vdecls := xarT18bCppDynVdecls(oms, abmap, env, stblTp, kw, tpset, nil)
		overs := xarT18bCppDynOverrides(oms, cname, tyvar, isT15, anames, env, stblTp, kw, tpset, nil)
		return alCat(tplBase, "struct ", dname, " {\n", "  virtual ~", dname, "() = default;\n", vdecls, "};\n\n", "template <typename T>\n", "struct ", mname, " final : ", baseInst, " {\n", "  T recv;\n", "  explicit ", mname, "(T r) : recv(std::move(r)) {}\n", overs, "};\n\n", "template <typename T>\n", "[[nodiscard]] inline std::shared_ptr<", baseInst, "> ", mk, "(T x) {\n", "  return std::make_shared<", mname, "<std::decay_t<T>>>(std::move(x));\n", "}\n\n")
	}
}

// Render pure-virtual method declarations inside C++20 `struct <Trait>Dyn`.
// local
func xarT18bCppDynVdecls(oms any, abmap any, env any, stbl any, kw any, tpset any, acc any) string {
	if (oms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret0 := xarTraitMethodParts(alTail(alHead(oms)))
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pstr := xarT18bCppDynParams(restPs, abmap, env, stbl, kw, tpset, nil)
		ret := func() any { if alTruthy(hasRet) { return xarT18bSubstAssocs(ret0, abmap) }; return nil }()
		rstr := func() any { if alTruthy(hasRet) { return xarCppRenderTypeTp(ret, kw, env, stbl, tpset) }; return "AlVal" }()
		return xarT18bCppDynVdecls(
			alTail(oms),
			abmap,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("  virtual ", rstr, " ", xarCppSanitizeIdent(mraw, kw), "(", pstr, ") const = 0;\n"), acc),
		)
	}
}

// Render override method definitions inside C++20 `struct <Trait>DynModel<T>`.
// local
func xarT18bCppDynOverrides(oms any, cname string, tyvar string, isT15 bool, anames any, env any, stbl any, kw any, tpset any, acc any) string {
	if (oms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		owner := alHead(alHead(oms))
		mdecl := alTail(alHead(oms))
		omod := xarKeyMod(owner)
		qPfx := func() any { if (omod == nil) { return "::" }; return alCat(xarCppFmtModPath(omod, kw), "::") }()
		mraw, params, hasRet, ret := xarTraitMethodParts(mdecl)
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		mTpset := xarT18bCppModelTpset(
			anames,
			cname,
			func() any { if alEqual(tyvar, "") { return map[any]any{} }; return alPut(map[any]any{}, tyvar, "T") }(),
		)
		mStbl := xarStblWithTpset(stbl, mTpset)
		pstr := xarT18bCppDynParams(restPs, nil, env, mStbl, kw, mTpset, nil)
		mnm := xarCppSanitizeIdent(mraw, kw)
		rstr := func() any { if alTruthy(hasRet) { return xarCppRenderTypeTp(ret, kw, env, mStbl, mTpset) }; return "AlVal" }()
		aExprs := xarMapList(
			restPs,
			func(p any) any {
				ps, _, _ := xarSplitTypedItem(p)
				return alCat("std::move(", xarCppSanitizeIdent(alStr(ps), kw), ")")
			},
		)
		callArgs := func() any { if (aExprs == nil) { return "recv" }; return alCat("recv, ", stringJoin(aExprs, ", ")) }()
		callee := func() any { if alTruthy(isT15) { return alCat(cname, "<T>::", mnm) }; return alCat(qPfx, mnm) }()
		return xarT18bCppDynOverrides(
			alTail(oms),
			cname,
			tyvar,
			isT15,
			anames,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat("  ", rstr, " ", mnm, "(", pstr, ") const override {\n", "    return ", callee, "(", callArgs, ");\n  }\n"), acc),
		)
	}
}

// Build `assoc-low -> typename Trait<T>::Assoc` substitution map for C++20 `DynModel<T>` overrides.
// local
func xarT18bCppModelTpset(anames any, cname string, acc any) any {
	if (anames == nil) {
		return acc
	} else {
		a := alHead(anames)
		return xarT18bCppModelTpset(
			alTail(anames),
			cname,
			alPut(acc, stringDowncase(alStr(a)), alCat("typename ", cname, "<T>::", xarPascalIdent(alStr(a), map[any]any{}))),
		)
	}
}

// Format parameter declarations for a C++20 virtual method signature.
// local
func xarT18bCppDynParams(ps any, abmap any, env any, stbl any, kw any, tpset any, acc any) string {
	if (!pairp(ps)) {
		return stringJoin(reverse(acc), ", ")
	} else {
		psym, ht, ty0 := xarSplitTypedItem(alHead(ps))
		ty := func() any { if (alTruthy(ht) && (!(abmap == nil))) { return xarT18bSubstAssocs(ty0, abmap) }; return ty0 }()
		tstr := func() any { if alTruthy(ht) { return xarCppRenderTypeTp(ty, kw, env, stbl, tpset) }; return "AlVal" }()
		return xarT18bCppDynParams(
			alTail(ps),
			abmap,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(tstr, " ", xarCppSanitizeIdent(alStr(psym), kw)), acc),
		)
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in C++20 as `make_<trait>_dyn(expr)` per Design Section 10.2.
func xarT18bCppDynPack(args any, env any, stbl any) string {
	meta := alHead(args)
	tkey := alHead(meta)
	kw := xarEnvKw(env)
	mk := xarT18bCppMakeDynName(tkey, env, stbl, kw)
	return alCat(mk, "(", xarCppRenderExpr(alHead(alTail(args)), env, stbl), ")")
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in C++20 as `d->method(args...)`.
func xarT18bCppDynCall(args any, env any, stbl any) string {
	meta := alHead(args)
	mraw := alStr(nth(2, meta))
	kw := xarEnvKw(env)
	recv := xarCppWrapRecv(xarCppRenderExpr(alHead(alTail(args)), env, stbl))
	vals := xarCppRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(recv, "->", xarCppSanitizeIdent(mraw, kw), "(", stringJoin(vals, ", "), ")")
}

// Return the C++20 element type when every element of a `list`/`vec` literal is a `__xar_t18b_dyn_pack` of the same dyn type.
func xarT18bCppDynListElem(args any, env any, stbl any) any {
	if (!pairp(args)) {
		return nil
	} else {
		t0 := xarT18bPackRetTy(alHead(args))
		if ((!(t0 == nil)) &&
			alTruthy(xarAllP(
				alTail(args),
				func(a any) any {
					return alEqual(xarT18bPackRetTy(a), t0)
				},
			))) {
			return xarT18bRenderDynType(t0, "cpp", xarEnvKw(env), env, stbl, nil)
		} else {
			return nil
		}
	}
}

// Render a dyn-used Swift `protocol` with receiver-less methods (and primary associated types when present).
func xarT18bSwDynTrait(f any, lvl int64, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	pad := xarSwIndent(lvl)
	tname := xarSwLookupPascal(traw, env, stbl, kw)
	sups := xarMapList(
		xarTraitSuperRaws(f),
		func(r any) any {
			return xarSwLookupPascal(r, env, stbl, kw)
		},
	)
	anames := xarT15NatTraitAssocNames(f)
	avars := xarMapList(
		anames,
		func(a any) any {
			return xarPascalIdent(alStr(a), kw)
		},
	)
	tpset := xarT18bAssocTpset(anames, avars, map[any]any{})
	stblTp := xarStblWithTpset(stbl, tpset)
	atLines := bytesConcat(
		xarMapList(
			avars,
			func(v any) any {
				return alCat(xarSwIndent(alWrap((lvl + 1))), "associatedtype ", v, "\n")
			},
		),
	)
	msCode := xarT18bSwDynMethods(xarTraitMethods(f), alWrap((lvl + 1)), env, stblTp, kw, tpset, nil)
	return alCat(xarT18bTraitEffComment(f, alCat(pad, "// ")), pad, "protocol ", tname, func() any { if (avars == nil) { return "" }; return alCat("<", stringJoin(avars, ", "), ">") }(), func() any { if (sups == nil) { return "" }; return alCat(": ", stringJoin(sups, ", ")) }(), " {\n", atLines, msCode, pad, "}\n\n")
}

// Render receiver-less Swift protocol method signatures for a dyn-used trait.
// local
func xarT18bSwDynMethods(ms any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pn, pt, _, _, _, _ := xarSwBindParams(restPs, nil, env, stbl)
		rty := func() any { if alTruthy(hasRet) { return xarSwRenderTypeTp(ret, kw, env, stbl, tpset) }; return "Any" }()
		return xarT18bSwDynMethods(
			alTail(ms),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarSwIndent(lvl), "func ", xarSwSanitizeIdent(mraw, kw), "(", xarSwFmtFnParams(pn, pt, nil, nil), ") -> ", rty, "\n"), acc),
		)
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in Swift as `(e as any Source)` per Design Section 10.2.
func xarT18bSwDynPack(args any, env any, stbl any) string {
	meta := alHead(args)
	retTy := nth(3, meta)
	eStr := xarSwRenderExpr(alHead(alTail(args)), env, stbl)
	dty := xarT18bRenderDynType(retTy, "swift", xarEnvKw(env), env, stbl, nil)
	return alCat("(", eStr, " as ", dty, ")")
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in Swift as `d.method(args...)`.
func xarT18bSwDynCall(args any, env any, stbl any) string {
	meta := alHead(args)
	mraw := alStr(nth(2, meta))
	kw := xarEnvKw(env)
	recv := xarSwRenderExpr(alHead(alTail(args)), env, stbl)
	vals := xarSwRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(recv, ".", xarSwSanitizeIdent(mraw, kw), "(", stringJoin(vals, ", "), ")")
}

// Render a dyn-used Kotlin `interface` with receiver-less methods (and associated type params when present).
func xarT18bKtDynTrait(f any, lvl int64, env any, stbl any) string {
	traw, _ := xarTraitHdr(f)
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	tname := xarKtLookupPascal(traw, env, stbl, kw)
	sups := xarMapList(
		xarTraitSuperRaws(f),
		func(r any) any {
			return xarKtLookupPascal(r, env, stbl, kw)
		},
	)
	anames := xarT15NatTraitAssocNames(f)
	avars := xarMapList(
		anames,
		func(a any) any {
			return xarPascalIdent(alStr(a), kw)
		},
	)
	tpset := xarT18bAssocTpset(anames, avars, map[any]any{})
	stblTp := xarStblWithTpset(stbl, tpset)
	msCode := xarT18bKtDynMethods(xarTraitMethods(f), alWrap((lvl + 1)), env, stblTp, kw, tpset, nil)
	return alCat(xarT18bTraitEffComment(f, alCat(pad, "// ")), pad, "interface ", tname, func() any { if (avars == nil) { return "" }; return alCat("<", stringJoin(avars, ", "), ">") }(), func() any { if (sups == nil) { return "" }; return alCat(" : ", stringJoin(sups, ", ")) }(), " {\n", msCode, pad, "}\n\n")
}

// Render receiver-less Kotlin interface method signatures for a dyn-used trait.
// local
func xarT18bKtDynMethods(ms any, lvl int64, env any, stbl any, kw any, tpset any, acc any) string {
	if (ms == nil) {
		return bytesConcat(reverse(acc))
	} else {
		mraw, params, hasRet, ret := xarTraitMethodParts(alHead(ms))
		restPs := func() any { if pairp(params) { return alTail(params) }; return nil }()
		pn, pt, _, _, _, _ := xarKtBindParams(restPs, nil, env, stbl)
		rty := func() any { if alTruthy(hasRet) { return xarKtRenderTypeTp(ret, kw, env, stbl, tpset) }; return "Any?" }()
		return xarT18bKtDynMethods(
			alTail(ms),
			lvl,
			env,
			stbl,
			kw,
			tpset,
			alCons(alCat(xarKtIndent(lvl), "fun ", xarKtSanitizeIdent(mraw, kw), "(", xarKtFmtFnParams(pn, pt, nil, nil), "): ", rty, "\n"), acc),
		)
	}
}

// Render `(__xar_t18b_dyn_pack meta expr)` in Kotlin as `(e as Source)` per Design Section 10.2.
func xarT18bKtDynPack(args any, env any, stbl any) string {
	meta := alHead(args)
	retTy := nth(3, meta)
	eStr := xarKtRenderExpr(alHead(alTail(args)), env, stbl)
	dty := xarT18bRenderDynType(retTy, "kotlin", xarEnvKw(env), env, stbl, nil)
	return alCat("(", eStr, " as ", dty, ")")
}

// Render `(__xar_t18b_dyn_call meta recv args...)` in Kotlin as `d.method(args...)`.
func xarT18bKtDynCall(args any, env any, stbl any) string {
	meta := alHead(args)
	mraw := alStr(nth(2, meta))
	kw := xarEnvKw(env)
	recv := xarKtRenderExpr(alHead(alTail(args)), env, stbl)
	vals := xarKtRenderExprList(alTail(alTail(args)), env, stbl, nil)
	return alCat(recv, ".", xarKtSanitizeIdent(mraw, kw), "(", stringJoin(vals, ", "), ")")
}

// Render each method of a Kotlin dyn-used T15 witness object/class without `override`.
// local
func xarT18bKtDynImplMethods(ds any, lvl int64, env any, stbl any, acc any) string {
	if (!pairp(ds)) {
		return xarT15SkTrimTrailNl(bytesConcat(reverse(acc)))
	} else {
		return xarT18bKtDynImplMethods(
			alTail(ds),
			lvl,
			env,
			stbl,
			alCons(xarKtRenderDefunEnv(alHead(ds), "pub", lvl, env, stbl), acc),
		)
	}
}

// Render a T15 `(impl ...)` for a dyn-used trait (such as `Seq` with `(:type Elem)`) as a plain Kotlin witness
// `object`/`class` so it does not clash with the receiver-less `interface Seq<Elem>` dyn surface.
func xarT18bKtDynT15Impl(f any, lvl int64, env any, stbl any) string {
	kw := xarEnvKw(env)
	pad := xarKtIndent(lvl)
	traitSym := xarT15ImplTrait(f)
	implTys := xarT15ImplTypes(f)
	consList := xarImplCons(f)
	isParam := pairp(consList)
	wname := xarT15KtWitnessName(traitSym, implTys, true, nil, env, stbl)
	rawTps := func() any { if alTruthy(isParam) { return xarTparamStrs(xarMapList(consList, xarT15SkConsSym), nil) }; return nil }()
	tvars, implTp := xarDisambigTparams(rawTps, kw, true)
	stblIm := xarStblWithTpset(stbl, implTp)
	tdecl := func() any { if (tvars == nil) { return "" }; return alCat("<", stringJoin(tvars, ", "), ">") }()
	rcmt := func() any {
		if alTruthy(isParam) {
			return xarT15SkRequiresCmt(
				consList,
				func() any { if (implTp == nil) { return map[any]any{} }; return implTp }(),
				pad,
			)
		} else {
			return ""
		}
	}()
	kwDecl := func() any { if alTruthy(isParam) { return "class " }; return "object " }()
	return alCat(rcmt, pad, kwDecl, wname, tdecl, " {\n", xarT18bKtDynImplMethods(xarImplMembers(f), alWrap((lvl + 1)), env, stblIm, nil), pad, "}\n\n")
}

