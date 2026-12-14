// [Alien pure view (go) | 82 fns, 0 structs | 0 effectful]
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

// Wave-T15 reserves every declared name that starts with a space: Alien `|...|` symbols can begin with one, and the
// checker's record encoding uses space-led names, so no user declaration may ever spell one.
func xaoT15SpaceNameP(s string) bool {
	return ((alLen(s) > 0) && (alAt(s, 0) == 32))
}

// Keyword symbols (`:where`, `:type`, `:opt`, `:host`) are never type parameters, trait names or type names.
func xaoT15KwSymP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (alAt(s, 0) == 58))
		}()))
}

// Case-folded name test used for the reserved Wave-T15 heads and keywords.
// local
func xaoT15SymIsP(x any, name string) bool {
	return (alTruthy(xaoNonNilSymP(x)) && alEqual(stringDowncase(alStr(x)), name))
}

// Recognize the `record` / `!record` type heads of a structural record type.
func xaoT15RecHeadP(x any) bool {
	return (alTruthy(xaoT15SymIsP(x, "record")) || alTruthy(xaoT15SymIsP(x, "!record")))
}

// Shared Wave-T15 parameterized-impl rule (design 2.2): `(impl X Y ...)` is parameterized iff Y is a proper list whose
// head is a symbol that is neither a def-family head nor a keyword, so `(impl (Seq str) (:type Elem i64) ...)` and
// `(impl (T i64) (def- ...))` stay concrete while `(impl (a) (Seq (list a)) ...)` is parameterized.
func xaoT15PimplShapeP(f any) bool {
	return (pairp(f) &&
		alTruthy(xaoProperListP(f)) &&
		(xaoProperListLen(f) >= 3) &&
		alTruthy(func() any {
			y := nth(2, f)
			return alAnd(
				pairp(y),
				func() any {
					return alAnd(
						xaoProperListP(y),
						func() any {
							return alAnd(
								xaoNonNilSymP(alHead(y)),
								func() any {
									return ((!alTruthy(xaoDefunHeadP(alHead(y)))) && (!alTruthy(xaoT15KwSymP(alHead(y)))))
								},
							)
						},
					)
				},
			)
		}()))
}

// A trait, impl-variable or type-parameter symbol: a trait name that is also not a keyword.
func xaoT15TvarP(x any) bool {
	return (alTruthy(xaoTraitNameP(x)) && (!alTruthy(xaoT15KwSymP(x))))
}

// Validate a list of distinct type variables, at least `min` long.
// local
func xaoT15TvarsOkP(xs any, seen XaoStrSet, n int64, min_2 int64) bool {
	if (xs == nil) {
		return (n >= min_2)
	} else if (!pairp(xs)) {
		return nil
	} else if (!alTruthy(xaoT15TvarP(alHead(xs)))) {
		return nil
	} else {
		low := stringDowncase(alStr(alHead(xs)))
		if alHas(seen, low) {
			return nil
		} else {
			return xaoT15TvarsOkP(alTail(xs), alPut(seen, low, true), alWrap((n + 1)), min_2)
		}
	}
}

// An impl target position: a non-keyword, non-space-led type name or a symbol-headed type application.
// local
func xaoT15ImplTargetOkP(ty any) bool {
	if alTruthy(xaoNonNilSymP(ty)) {
		return ((!alTruthy(xaoT15KwSymP(ty))) && (!alTruthy(xaoT15SpaceNameP(alStr(ty)))))
	} else {
		return (alTruthy(xaoImplTypeExprOkP(ty)) &&
			alTruthy(xaoT15ImplTargetOkP(alHead(ty))) &&
			(!alTruthy(xaoT15RecHeadP(alHead(ty)))))
	}
}

// Validate every impl target position of an N-ary `(Trait T1 ... Tn)` head.
// local
func xaoT15ImplTargetsOkP(ts any, n int64) bool {
	if (ts == nil) {
		return (n >= 1)
	} else if (!pairp(ts)) {
		return nil
	} else if alTruthy(xaoT18bEffArgP(alHead(ts))) {
		return ((n >= 1) && alTruthy(xaoT18bEffTailP(ts)))
	} else if alTruthy(xaoT15ImplTargetOkP(alHead(ts))) {
		return xaoT15ImplTargetsOkP(alTail(ts), alWrap((n + 1)))
	} else {
		return nil
	}
}

// An N-ary impl head `(Trait T1 ... Tn)` with N >= 1 well-formed target positions.
func xaoT15ImplHeadOkP(h any) bool {
	return (pairp(h) &&
		alTruthy(xaoProperListP(h)) &&
		alTruthy(xaoT15TvarP(alHead(h))) &&
		alTruthy(xaoT15ImplTargetsOkP(alTail(h), 0)))
}

// Validate a parameterized impl's variable declarations: bare `a` or `(a Trait ...)`, pairwise distinct, at least one.
// local
func xaoT15PimplDeclsOkP(ds any, seen XaoStrSet, n int64) bool {
	if (ds == nil) {
		return (n > 0)
	} else if (!pairp(ds)) {
		return nil
	} else {
		d := alHead(ds)
		v := func() any { if pairp(d) { return alHead(d) }; return d }()
		if ((!alTruthy(xaoT15TvarP(v))) ||
			(pairp(d) && (!alTruthy(xaoFnHdrConstraintP(d)))) ||
			alHas(seen, stringDowncase(alStr(v)))) {
			return nil
		} else {
			return xaoT15PimplDeclsOkP(alTail(ds), alPut(seen, stringDowncase(alStr(v)), true), alWrap((n + 1)))
		}
	}
}

// Wave-T15 parameterized impl `(impl (tpdecl ...) (Trait P1 ... Pn) member ...)`.
func xaoT15PimplFormP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xaoT15PimplShapeP(f)) &&
		(alTruthy(xaoT15PimplDeclsOkP(alHead(alTail(f)), map[any]any{}, 0)) ||
			alTruthy(xaoFnHdrValidP(alCons(alSym("impl"), alHead(alTail(f)))))) &&
		alTruthy(xaoT15ImplHeadOkP(nth(2, f))))
}

// Wave-T15 concrete impl `(impl (Trait T1 ... Tn) member ...)`, N >= 1, never the parameterized shape.
func xaoT15CimplFormP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("impl")) &&
		alTruthy(xaoProperListP(f)) &&
		(xaoProperListLen(f) >= 2) &&
		(!alTruthy(xaoT15PimplShapeP(f))) &&
		alTruthy(xaoT15ImplHeadOkP(alHead(alTail(f)))))
}

// One `(:type Name Bound ...)` associated type declaration of a trait body, with a non-reserved member name.
func xaoT15AssocDeclP(m any) bool {
	return (pairp(m) &&
		alTruthy(xaoProperListP(m)) &&
		alTruthy(xaoT15SymIsP(alHead(m), ":type")) &&
		pairp(alTail(m)) &&
		alTruthy(xaoT15TvarP(alHead(alTail(m)))) &&
		alTruthy(xaoT15TvarsOkP(alTail(alTail(m)), map[any]any{}, 0, 0)))
}

// Every keyword-headed trait body entry must be a well-formed associated type declaration; `:super` options and
// method specs are left to the existing member walkers.
// local
func xaoT15TraitBodyOkP(ms any) bool {
	if (ms == nil) {
		return true
	} else if (!pairp(ms)) {
		return nil
	} else if alTruthy(xaoTraitSuperKwP(alHead(ms))) {
		return xaoT15TraitBodyOkP(func() any { if pairp(alTail(ms)) { return alTail(alTail(ms)) }; return nil }())
	} else if (pairp(alHead(ms)) && alTruthy(xaoT15KwSymP(alHead(alHead(ms))))) {
		return (alTruthy(xaoT15AssocDeclP(alHead(ms))) && alTruthy(xaoT15TraitBodyOkP(alTail(ms))))
	} else {
		return xaoT15TraitBodyOkP(alTail(ms))
	}
}

// Wave-T15 trait declaration `(trait (Name tp1 ... tpN) entry ...)`, N >= 1 distinct type parameters.
func xaoT15TraitFormP(f any) bool {
	return (pairp(f) &&
		alEq(alHead(f), alSym("trait")) &&
		alTruthy(xaoProperListP(f)) &&
		(xaoProperListLen(f) >= 2) &&
		pairp(alHead(alTail(f))) &&
		alTruthy(xaoProperListP(alHead(alTail(f)))) &&
		alTruthy(xaoT15TvarP(alHead(alHead(alTail(f))))) &&
		alTruthy(xaoT18bTraitParamsOkP(alTail(alHead(alTail(f))), map[any]any{}, nil)) &&
		alTruthy(xaoT15TraitBodyOkP(alTail(alTail(f)))))
}

// Header entries before `:where` (the type, constrained and effect parameters).
func xaoT15HdrPre(xs []any) []any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaoT15SymIsP(alHead(xs), ":where")) {
		return nil
	} else {
		return alCons(alHead(xs), xaoT15HdrPre(alTail(xs)))
	}
}

// Header entries after `:where`, or nil when the header has no `:where` tail.
func xaoT15HdrWhere(xs []any) []any {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaoT15SymIsP(alHead(xs), ":where")) {
		if pairp(alTail(xs)) {
			return alTail(xs)
		} else {
			return []any{alSym(":where")}
		}
	} else {
		return xaoT15HdrWhere(alTail(xs))
	}
}

// True when a header tail contains a `:where` marker.
func xaoT15HdrHasWhereP(xs []any) bool {
	if (!pairp(xs)) {
		return nil
	} else if alTruthy(xaoT15SymIsP(alHead(xs), ":where")) {
		return true
	} else {
		return xaoT15HdrHasWhereP(alTail(xs))
	}
}

// A type argument of a `:where` constraint: a non-keyword, non-space-led symbol or a symbol-headed type form.
// local
func xaoT15CtypeOkP(ty any) bool {
	if alTruthy(xaoNonNilSymP(ty)) {
		return ((!alTruthy(xaoT15KwSymP(ty))) && (!alTruthy(xaoT15SpaceNameP(alStr(ty)))))
	} else if (pairp(ty) && alTruthy(xaoProperListP(ty)) && alTruthy(xaoNonNilSymP(alHead(ty)))) {
		return (!alTruthy(xaoT15KwSymP(alHead(ty))))
	} else {
		return nil
	}
}

// Validate every argument of a constraint.
// local
func xaoT15CtypesOkP(ts any, n int64) bool {
	if (ts == nil) {
		return (n >= 1)
	} else if (!pairp(ts)) {
		return nil
	} else if alTruthy(xaoT15CtypeOkP(alHead(ts))) {
		return xaoT15CtypesOkP(alTail(ts), alWrap((n + 1)))
	} else {
		return nil
	}
}

// Trait or associated type name of a constraint head: a plain name or a module-qualified `M/Name` (design 2.8).
// local
func xaoT15CheadP(x any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		(!(alEq(x, true))) &&
		alTruthy(func() any {
			s := alStr(x)
			return ((alLen(s) > 0) && (!(alAt(s, 0) == 32)) && (!(alAt(s, 0) == 58)) && (!(alAt(s, 0) == 33)))
		}()))
}

// One `:where` constraint: `(Trait T1 ... Tn)` or an equality `(= (Assoc T ...) T)`.
func xaoT15ConstraintOkP(c any) bool {
	return (pairp(c) &&
		alTruthy(xaoProperListP(c)) &&
		alTruthy(func() any {
			if alTruthy(xaoT15SymIsP(alHead(c), "=")) {
				return alAnd(
					xaoListLenEq(c, 3),
					func() any {
						return alAnd(
							pairp(alHead(alTail(c))),
							func() any {
								return alAnd(
									xaoProperListP(alHead(alTail(c))),
									func() any {
										return alAnd(
											xaoT15CheadP(alHead(alHead(alTail(c)))),
											func() any {
												return alAnd(
													xaoT15CtypesOkP(alTail(alHead(alTail(c))), 0),
													func() any {
														return xaoT15CtypeOkP(nth(2, c))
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
				return alAnd(
					xaoT15CheadP(alHead(c)),
					func() any {
						return xaoT18bTraitArgsOkP(alTail(c), xaoT15CtypeOkP, nil)
					},
				)
			}
		}()))
}

// Validate a non-empty `:where` tail (an empty one, or any non-constraint entry, is rejected).
// local
func xaoT15ConstraintsOkP(cs any, n int64) bool {
	if (cs == nil) {
		return (n > 0)
	} else if (!pairp(cs)) {
		return nil
	} else if alTruthy(xaoT15ConstraintOkP(alHead(cs))) {
		return xaoT15ConstraintsOkP(alTail(cs), alWrap((n + 1)))
	} else {
		return nil
	}
}

// Validate the `:where` part of a header tail: absent, or present with at least one constraint and at least one
// header type parameter before it.
func xaoT15HdrWhereOkP(xs []any) bool {
	if (!alTruthy(xaoT15HdrHasWhereP(xs))) {
		return true
	} else {
		return (pairp(xaoT15HdrPre(xs)) && alTruthy(xaoT15ConstraintsOkP(xaoT15HdrWhere(xs), 0)))
	}
}

// Most record types one annotation may nest before it is rejected (design 4.1).
func xaoT15MaxRecDepth() any {
	return 16
}

// Record nesting depth of a type form, counted through every subform and capped one past the limit.
func xaoT15RecDepth(ty any, d int64) int64 {
	if (d > xaoT15MaxRecDepth()) {
		return d
	} else if (!pairp(ty)) {
		return d
	} else {
		d1 := func() any { if alTruthy(xaoT15RecHeadP(alHead(ty))) { return alWrap((d + 1)) }; return d }()
		return xaoT15RecDepthList(alTail(ty), d1, d1)
	}
}

// Maximum nesting depth over a list of subforms.
// local
func xaoT15RecDepthList(xs any, d int64, best int64) int64 {
	if (!pairp(xs)) {
		return best
	} else {
		dx := xaoT15RecDepth(alHead(xs), d)
		return xaoT15RecDepthList(alTail(xs), d, func() any { if (dx > best) { return dx }; return best }())
	}
}

// A record key: a keyword symbol with at least one byte after the colon.
func xaoT15RecKeyP(k any) bool {
	return (alTruthy(xaoT15KwSymP(k)) && (alLen(alStr(k)) > 1) && (!(alTruthy(xaoT15SymIsP(k, ":opt")))))
}

// Split and validate the entries of `(record field ... [&open [r]])` into the list of field types, or `'bad`.
// Keys are distinct after case folding, `&open` comes last with at most one row variable, which must be a header
// type parameter in `tpset`.
func xaoT15RecFieldTypes(fs []any, seen XaoStrSet, tpset any, acc []any) any {
	if (fs == nil) {
		return reverse(acc)
	} else if (!pairp(fs)) {
		return alSym("bad")
	} else if alTruthy(xaoT15SymIsP(alHead(fs), "&open")) {
		if (alTail(fs) == nil) {
			return reverse(acc)
		} else if (pairp(alTail(fs)) &&
			(alTail(alTail(fs)) == nil) &&
			alTruthy(xaoT15TvarP(alHead(alTail(fs)))) &&
			(!(tpset == nil)) &&
			alHas(tpset, stringDowncase(alStr(alHead(alTail(fs)))))) {
			return reverse(acc)
		} else {
			return alSym("bad")
		}
	} else {
		f := alHead(fs)
		okShape := alAnd(
			pairp(f),
			func() any {
				return alAnd(
					xaoProperListP(f),
					func() any {
						return alAnd(
							xaoT15RecKeyP(alHead(f)),
							func() any {
								return alOr(
									alAnd(xaoListLenEq(f, 2), func() any { return (!alTruthy(xaoT15KwSymP(alHead(alTail(f))))) }),
									func() any {
										return alAnd(
											xaoListLenEq(f, 3),
											func() any {
												return alAnd(
													xaoT15SymIsP(alHead(alTail(f)), ":opt"),
													func() any {
														return (!(alTruthy(xaoT15KwSymP(nth(2, f)))))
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
		low := func() any { if alTruthy(okShape) { return stringDowncase(alStr(alHead(f))) }; return "" }()
		if ((!alTruthy(okShape)) || alHas(seen, low)) {
			return alSym("bad")
		} else {
			return xaoT15RecFieldTypes(
				alTail(fs),
				alPut(seen, low, true),
				tpset,
				alCons(func() any { if alTruthy(xaoListLenEq(f, 2)) { return alHead(alTail(f)) }; return nth(2, f) }(), acc),
			)
		}
	}
}

// Validate a record application for xao-type-expr-app-step: returns the field types to push (possibly nil) or
// `'bad`. `!record` is a top-level-only uniqueness form, exactly like `!map`.
func xaoT15RecAppFields(expr any, intarg any, tpset any) any {
	if (alTruthy(xaoT15SymIsP(alHead(expr), "!record")) && (!(intarg == nil))) {
		return alSym("bad")
	} else if (xaoT15RecDepth(expr, 0) > xaoT15MaxRecDepth()) {
		return alSym("bad")
	} else {
		return xaoT15RecFieldTypes(alTail(expr), map[any]any{}, tpset, nil)
	}
}

// Most type nodes one taint scan visits before it gives up and taints (fail closed).
// local
func xaoT15TaintBudget() any {
	return 4096
}

// The alias-map key under which a declared associated type name is registered for taint purposes. Space-led keys
// can never collide with a declared type (those names are rejected).
func xaoT15AssocKey(s string) string {
	return alCat(" assoc:", s)
}

// Last `/`-separated segment of a lowercased name, so `m/elem` and an import alias `q/elem` resolve like `elem`.
// local
func xaoT15NameTail(s string, i int64, start int64) string {
	if (i >= alLen(s)) {
		return alSub(s, start, alLen(s))
	} else if (alAt(s, i) == 47) {
		return xaoT15NameTail(s, alWrap((i + 1)), alWrap((i + 1)))
	} else {
		return xaoT15NameTail(s, alWrap((i + 1)), start)
	}
}

// True when a type head or bare type name is a declared associated type, so the type is a projection.
func xaoT15AssocNameP(x any, aliases any) bool {
	return (alTruthy(xaoNonNilSymP(x)) &&
		(!(aliases == nil)) &&
		alTruthy(func() any {
			s := stringDowncase(alStr(x))
			return (alHas(aliases, xaoT15AssocKey(s)) || alHas(aliases, xaoT15AssocKey(xaoT15NameTail(s, 0, 0))))
		}()))
}

// Explicit-stack scan over `(type . alias-scope)` pairs. Mode `'taint`: does a type mention `int`/`num` or an
// associated type (anywhere, so `(? (Elem c))` and `(list Elem)` count)? Mode `'rec`: does it reach a structural
// record? Mode `'assoc`: does it mention an associated type anywhere? Aliases are followed in their defining module's scope and struct/data definitions through their field
// specs (so a generic `(Box num)` whose field is `(record (:v a))` is seen). Exhausting the budget answers t, so a
// pathological annotation can only block rewrites.
// local
func xaoT15Scan(stk []any, mode AlSym, visiting XaoStrSet, budget int64) bool {
	if (stk == nil) {
		return nil
	} else if (budget <= 0) {
		return true
	} else {
		e := alHead(alHead(stk))
		al := alTail(alHead(stk))
		rem := alTail(stk)
		if pairp(e) {
			if (alEq(mode, alSym("rec")) && alTruthy(xaoT15RecHeadP(alHead(e)))) {
				return true
			} else if (alTruthy(member(mode, []any{alSym("taint"), alSym("assoc")})) &&
				alTruthy(xaoT15AssocNameP(alHead(e), al))) {
				return true
			} else {
				return xaoT15Scan(
					alCons(alCons(alHead(e), al), alCons(alCons(alTail(e), al), rem)),
					mode,
					visiting,
					alWrap((budget - 1)),
				)
			}
		} else if alTruthy(xaoNonNilSymP(e)) {
			s := stringDowncase(alStr(e))
			if (alEq(mode, alSym("taint")) &&
				(alEqual(s, "int") || alEqual(s, "integer") || alEqual(s, "num") || alEqual(s, "number"))) {
				return true
			} else if (alTruthy(member(mode, []any{alSym("taint"), alSym("assoc")})) &&
				alTruthy(xaoT15AssocNameP(e, al))) {
				return true
			} else if ((!(al == nil)) && alHas(al, s) && (!(alHas(visiting, s)))) {
				entry := alGet(al, s)
				eal := func() any {
					if ((alLen(entry) > 3) &&
						vecp(entry) &&
						(!(symbolp(alAt(entry, 3)))) &&
						(!(alAt(entry, 3) == nil))) {
						return alAt(entry, 3)
					} else {
						return al
					}
				}()
				return xaoT15Scan(
					alCons(alCons(alAt(entry, 2), eal), rem),
					mode,
					alPut(visiting, s, true),
					alWrap((budget - 1)),
				)
			} else {
				return xaoT15Scan(rem, mode, visiting, alWrap((budget - 1)))
			}
		} else {
			return xaoT15Scan(rem, mode, visiting, alWrap((budget - 1)))
		}
	}
}

// Taint scan of a list of types under one alias map (see xao-t15-scan).
// local
func xaoT15TaintScan(tys []any, aliases any, visiting XaoStrSet, budget int64) bool {
	return xaoT15Scan(xaoT15Scoped(tys, aliases, nil), alSym("taint"), visiting, budget)
}

// Record-reachability scan of a list of types under one alias map (see xao-t15-scan).
// local
func xaoT15HasRecScan(tys []any, aliases any, visiting XaoStrSet, budget int64) bool {
	return xaoT15Scan(xaoT15Scoped(tys, aliases, nil), alSym("rec"), visiting, budget)
}

// Pair every type with an alias scope.
// local
func xaoT15Scoped(tys any, al any, acc any) any {
	if (!pairp(tys)) {
		return reverse(acc)
	} else {
		return xaoT15Scoped(alTail(tys), al, alCons(alCons(alHead(tys), al), acc))
	}
}

// Collect the bound types of a generic alias substitution, so a record body reached through `(Box int)` also sees
// the `int` bound to its parameter.
// local
func xaoT15SubstVals(subst any) []any {
	if ((subst == nil) || (!mapp(subst))) {
		return nil
	} else {
		return xaoT15SubstValsLoop(mapKeys(subst), subst, nil)
	}
}

// Loop of xao-t15-subst-vals.
// local
func xaoT15SubstValsLoop(ks any, subst any, acc any) any {
	if (ks == nil) {
		return acc
	} else {
		return xaoT15SubstValsLoop(alTail(ks), subst, alCons(alGet(subst, alHead(ks)), acc))
	}
}

// Wave-T15 kind of a declared annotation: `'num` when it is an associated type projection (or a bare associated type
// name) or when it reaches a record whose fields may hold an `int`/`num`, else nil. Field reads (`get` of a record)
// carry no type of their own in the optimizer, so the whole binder fails closed instead.
func xaoT15DeclKind(ty any, subst any, aliases any) any {
	if alTruthy(xaoT15AssocNameP(func() any { if pairp(ty) { return alHead(ty) }; return ty }(), aliases)) {
		return alSym("num")
	} else if alTruthy(xaoT15Scan([]any{alCons(ty, aliases)}, alSym("assoc"), map[any]any{}, xaoT15TaintBudget())) {
		return alSym("num")
	} else if (!(alTruthy(xaoT15HasRecScan([]any{ty}, aliases, map[any]any{}, xaoT15TaintBudget())))) {
		return nil
	} else if alTruthy(xaoT15TaintScan(alCons(ty, xaoT15SubstVals(subst)), aliases, map[any]any{}, xaoT15TaintBudget())) {
		return alSym("num")
	} else {
		return nil
	}
}

// Register the associated type names of one trait body (bare and module-qualified) in an alias map.
// local
func xaoT15RegAssocMembers(ms any, mpfx string, aliases any) any {
	if (!pairp(ms)) {
		return aliases
	} else if alTruthy(xaoT15AssocDeclP(alHead(ms))) {
		s := stringDowncase(alStr(alHead(alTail(alHead(ms)))))
		a1 := alPut(aliases, xaoT15AssocKey(s), []any{alSym("alias"), nil, alSym("num")})
		a2 := func() any { if alEqual(mpfx, "") { return a1 }; return alPut(a1, xaoT15AssocKey(alCat(mpfx, "/", s)), []any{alSym("alias"), nil, alSym("num")}) }()
		return xaoT15RegAssocMembers(alTail(ms), mpfx, a2)
	} else {
		return xaoT15RegAssocMembers(alTail(ms), mpfx, aliases)
	}
}

// Register every associated type declared by any trait of a program, module bodies included, so a projection
// anywhere (bare, qualified or imported) is recognized and tainted.
func xaoT15RegAssoc(forms any, mpfx string, aliases any) any {
	if (!pairp(forms)) {
		return aliases
	} else {
		f := alHead(forms)
		if (pairp(f) && alEq(alHead(f), alSym("trait")) && alTruthy(xaoProperListP(f))) {
			return xaoT15RegAssoc(alTail(forms), mpfx, xaoT15RegAssocMembers(alTail(alTail(f)), mpfx, aliases))
		} else if (pairp(f) &&
			alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f)) &&
			symbolp(alHead(alTail(f))) &&
			alTruthy(xaoProperListP(f))) {
			return xaoT15RegAssoc(
				alTail(forms),
				mpfx,
				xaoT15RegAssoc(alTail(alTail(f)), stringDowncase(alStr(alHead(alTail(f)))), aliases),
			)
		} else {
			return xaoT15RegAssoc(alTail(forms), mpfx, aliases)
		}
	}
}

// A declaration head whose name is space-led (struct, data, type, defstruct).
// local
func xaoT15SpaceDeclP(f any) bool {
	return (pairp(f) &&
		alTruthy(member(
			alHead(f),
			[]any{alSym("struct"), alSym("defstruct"), alSym("data"), alSym("type"), alSym("newtype")},
		)) &&
		pairp(alTail(f)) &&
		alTruthy(func() any {
			h := func() any { if pairp(alHead(alTail(f))) { return alHead(alHead(alTail(f))) }; return alHead(alTail(f)) }()
			return alAnd(xaoNonNilSymP(h), func() any { return xaoT15SpaceNameP(alStr(h)) })
		}()))
}

// True when a program holds a trait or impl the optimizer cannot read (its method names would then fail to shadow
// same-named builtins) or a reserved space-led declaration: the guarded entry keeps such a program verbatim.
func xaoT15UnsafeFormsP(forms any) bool {
	if (!pairp(forms)) {
		return nil
	} else {
		f := alHead(forms)
		if (!pairp(f)) {
			return xaoT15UnsafeFormsP(alTail(forms))
		} else if (alEq(alHead(f), alSym("trait")) && (!alTruthy(xaoOptTraitFormP(f)))) {
			return true
		} else if (alEq(alHead(f), alSym("impl")) &&
			(!alTruthy(xaoOptImplFormP(f))) &&
			(!alTruthy(xaoOptParamImplFormP(f)))) {
			return true
		} else if alTruthy(xaoT15SpaceDeclP(f)) {
			return true
		} else if (alEq(alHead(f), alSym("module")) &&
			pairp(alTail(f)) &&
			alTruthy(xaoProperListP(f)) &&
			alTruthy(xaoT15UnsafeFormsP(alTail(alTail(f))))) {
			return true
		} else {
			return xaoT15UnsafeFormsP(alTail(forms))
		}
	}
}

// Builtin names the law relies on; any lexical or top-level shadowing of one disables the law at that point.
func xaoT15LitgetNames() any {
	return []any{
		alSym("get"),
		alSym("map-get"),
		alSym("map"),
		alSym("make-map"),
		alSym("map-put"),
		alSym("put"),
		alSym("quote"),
	}
}

// True when any law builtin is shadowed in `shadow`.
// local
func xaoT15LitgetShadowedP(shadow any) bool {
	return xaoT15AnyShadowedP(xaoT15LitgetNames(), shadow)
}

// Loop of xao-t15-litget-shadowed-p.
// local
func xaoT15AnyShadowedP(ns any, shadow any) bool {
	if (ns == nil) {
		return nil
	} else if alHas(shadow, alHead(ns)) {
		return true
	} else {
		return xaoT15AnyShadowedP(alTail(ns), shadow)
	}
}

// A literal key: `(quote s)` of a non-nil, non-t symbol; its runtime identity is the case-folded name.
func xaoT15LitKeyP(k any) bool {
	return (pairp(k) &&
		alEq(alHead(k), alSym("quote")) &&
		alTruthy(xaoListLenEq(k, 2)) &&
		alTruthy(xaoNonNilSymP(alHead(alTail(k)))) &&
		(!(alEq(alHead(alTail(k)), true))))
}

// Runtime identity of a literal key: the reader interns symbols case-folded, so `':A` and `':a` are one key.
func xaoT15LitKeyName(k any) string {
	return stringDowncase(alStr(alHead(alTail(k))))
}

// Tail-recursively flatten nested `put`/`map-put` chains onto a literal map base in O(N) time.
// local
func xaoT15LitmapEntriesLoop(m any, tail any) any {
	if (!(pairp(m) && alTruthy(xaoProperListP(m)))) {
		return alSym("bad")
	} else if (alTruthy(member(alHead(m), []any{alSym("make-map"), alSym("map")})) && (alTail(m) == nil)) {
		return tail
	} else if alEq(alHead(m), alSym("map")) {
		ps := xaoT15LitmapPairs(alTail(m), nil)
		if alEq(ps, alSym("bad")) {
			return alSym("bad")
		} else {
			return xaoAppendFast(ps, tail)
		}
	} else if (alTruthy(member(alHead(m), []any{alSym("map-put"), alSym("put")})) &&
		alTruthy(xaoListLenEq(m, 4)) &&
		alTruthy(xaoT15LitKeyP(nth(2, m)))) {
		return xaoT15LitmapEntriesLoop(alHead(alTail(m)), alCons(alCons(nth(2, m), nth(3, m)), tail))
	} else {
		return alSym("bad")
	}
}

// Flatten a literal map construction into an ordered `((key . value) ...)` list, or `'bad`: `(map 'k v ...)` with
// an even argument count, `(make-map)`, `(map)`, and `map-put` / `put` chains over one of those.
func xaoT15LitmapEntries(m any) any {
	return xaoT15LitmapEntriesLoop(m, nil)
}

// Pair up the arguments of a `map` literal, every key a literal key.
// local
func xaoT15LitmapPairs(xs any, acc any) any {
	if (xs == nil) {
		return reverse(acc)
	} else if (pairp(xs) && pairp(alTail(xs)) && alTruthy(xaoT15LitKeyP(alHead(xs)))) {
		return xaoT15LitmapPairs(alTail(alTail(xs)), alCons(alCons(alHead(xs), alHead(alTail(xs))), acc))
	} else {
		return alSym("bad")
	}
}

// True when no two entries share a runtime key.
// local
func xaoT15KeysDistinctP(es any, seen XaoStrSet) bool {
	if (es == nil) {
		return true
	} else if alHas(seen, xaoT15LitKeyName(alHead(alHead(es)))) {
		return nil
	} else {
		return xaoT15KeysDistinctP(alTail(es), alPut(seen, xaoT15LitKeyName(alHead(alHead(es))), true))
	}
}

// True when every value other than the selected key's is pure and total, so dropping it is unobservable.
// local
func xaoT15OthersDroppableP(es any, kn string, shadow any, intVars any, impureFns any) bool {
	if (es == nil) {
		return true
	} else if alEqual(xaoT15LitKeyName(alHead(alHead(es))), kn) {
		return xaoT15OthersDroppableP(alTail(es), kn, shadow, intVars, impureFns)
	} else if (alTruthy(xaoPureExprShP(alTail(alHead(es)), shadow, impureFns)) &&
		alTruthy(xaoTotalExprP(alTail(alHead(es)), shadow, intVars))) {
		return xaoT15OthersDroppableP(alTail(es), kn, shadow, intVars, impureFns)
	} else {
		return nil
	}
}

// Value stored under a runtime key name, or `'absent`.
// local
func xaoT15EntryFor(es any, kn string) any {
	if (es == nil) {
		return alSym("absent")
	} else if alEqual(xaoT15LitKeyName(alHead(alHead(es))), kn) {
		return alTail(alHead(es))
	} else {
		return xaoT15EntryFor(alTail(es), kn)
	}
}

// Rewrite one candidate redex `(get M 'k)` / `(map-get M 'k)`: the selected value when every law condition holds,
// else `'none`. Absent keys are never folded.
func xaoT15LitgetStep(e any, shadow any, intVars any, impureFns any) any {
	if (!(pairp(e) &&
		alTruthy(member(alHead(e), []any{alSym("get"), alSym("map-get")})) &&
		alTruthy(xaoListLenEq(e, 3)) &&
		alTruthy(xaoT15LitKeyP(nth(2, e))) &&
		(!alTruthy(xaoT15LitgetShadowedP(shadow))))) {
		return alSym("none")
	} else {
		es := xaoT15LitmapEntries(alHead(alTail(e)))
		kn := xaoT15LitKeyName(nth(2, e))
		if alEq(es, alSym("bad")) {
			return alSym("none")
		} else if (!(alTruthy(xaoT15KeysDistinctP(es, map[any]any{})))) {
			return alSym("none")
		} else if alEq(xaoT15EntryFor(es, kn), alSym("absent")) {
			return alSym("none")
		} else if (!(alTruthy(xaoT15OthersDroppableP(es, kn, shadow, intVars, impureFns)))) {
			return alSym("none")
		} else {
			return xaoT15EntryFor(es, kn)
		}
	}
}

// Binder symbols of a `let`/`let*`/`par-let` binding list.
// local
func xaoT15LetBinders(bs any, shadow any) any {
	if (!pairp(bs)) {
		return shadow
	} else {
		s := xaoBindVarSym(alHead(bs))
		return xaoT15LetBinders(
			alTail(bs),
			func() any { if alTruthy(xaoNonNilSymP(s)) { return alPut(shadow, s, true) }; return shadow }(),
		)
	}
}

// Every symbol bound by a `match` pattern (including record puns and default binders), entered as `'type`:
// it shadows a builtin of that name without trusting it as a value.
// local
func xaoT15PatSyms(p any, shadow any) any {
	return xaoT15AddTypeSyms(xaoCollectMatchPatVars(p, nil), shadow)
}

// Marks a list of bound symbols as `'type` in `shadow` for the literal-get pass.
// local
func xaoT15AddTypeSyms(vs any, shadow any) any {
	if (vs == nil) {
		return shadow
	} else {
		return xaoT15AddTypeSyms(alTail(vs), alPut(shadow, alHead(vs), alSym("type")))
	}
}

// Marks bound pattern symbols across all clauses of a `match` as `'type` in `shadow`.
// local
func xaoT15ClsPatSyms(cls any, shadow any) any {
	if (!pairp(cls)) {
		return shadow
	} else {
		cl := alHead(cls)
		return xaoT15ClsPatSyms(
			alTail(cls),
			func() any { if pairp(cl) { return xaoT15PatSyms(alHead(cl), shadow) }; return shadow }(),
		)
	}
}

// Names a binding form introduces for its body (let binders, lambda / bind / mv-let parameters, match pattern
// symbols), or nil for any other form.
func xaoT15BinderNames(e any) any {
	if (!(pairp(e) && pairp(alTail(e)))) {
		return nil
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xaoT15LetNames(alHead(alTail(e)), nil)
	} else if alTruthy(member(alHead(e), []any{alSym("lambda"), alSym("bind"), alSym("mv-let")})) {
		return xaoT15ParamNames(alHead(alTail(e)), nil)
	} else if alEq(alHead(e), alSym("match")) {
		return mapKeys(xaoT15ClsPatSyms(alTail(alTail(e)), map[any]any{}))
	} else {
		return nil
	}
}

// Binder names of a let binding list.
// local
func xaoT15LetNames(bs any, acc any) any {
	if (!pairp(bs)) {
		return acc
	} else {
		s := xaoBindVarSym(alHead(bs))
		return xaoT15LetNames(
			alTail(bs),
			func() any { if alTruthy(xaoNonNilSymP(s)) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Parameter names of a lambda / bind parameter list (type annotations are not names).
// local
func xaoT15ParamNames(ps any, acc any) any {
	if (!pairp(ps)) {
		return acc
	} else {
		s := xaoParamSym(alHead(ps))
		return xaoT15ParamNames(
			alTail(ps),
			func() any { if alTruthy(xaoNonNilSymP(s)) { return alCons(s, acc) }; return acc }(),
		)
	}
}

// Integer facts in force inside a binding form's body: a rebound name loses its outer i64 fact.
func xaoT15FormIv(e any, intVars any) any {
	return xaoIntvarsDelSyms(xaoT15BinderNames(e), intVars)
}

// Rewrite the forms of a list iteratively (O(1) stack across wide calls) under one shadow map and depth cap.
// local
func xaoT15LgListLoop(xs any, orig any, shadow any, intVars any, impureFns any, depth int64, acc any, cnt int64) any {
	if (!pairp(xs)) {
		return alCons(func() any { if (cnt == 0) { return orig }; return reverse(acc) }(), cnt)
	} else {
		a := xaoT15LgExprD(alHead(xs), shadow, intVars, impureFns, depth)
		return xaoT15LgListLoop(
			alTail(xs),
			orig,
			shadow,
			intVars,
			impureFns,
			depth,
			alCons(alHead(a), acc),
			alWrap((cnt + alTail(a))),
		)
	}
}

// Rewrite the forms of a list under one shadow map, returning `(new-list . count)`.
// local
func xaoT15LgList(xs any, shadow any, intVars any, impureFns any, depth int64) any {
	return xaoT15LgListLoop(xs, xs, shadow, intVars, impureFns, depth, nil, 0)
}

// Rewrite the bodies of `match` clauses iteratively (O(1) stack across wide match forms), each under its pattern's binders.
// local
func xaoT15LgClausesLoop(cls any, orig any, shadow any, intVars any, impureFns any, depth int64, acc any, cnt int64) any {
	if (!pairp(cls)) {
		return alCons(func() any { if (cnt == 0) { return orig }; return reverse(acc) }(), cnt)
	} else {
		cl := alHead(cls)
		a := func() any {
			if (pairp(cl) && alTruthy(xaoProperListP(cl))) {
				r := xaoT15LgList(
					alTail(cl),
					xaoT15PatSyms(alHead(cl), shadow),
					xaoIntvarsDelSyms(mapKeys(xaoT15PatSyms(alHead(cl), map[any]any{})), intVars),
					impureFns,
					depth,
				)
				return alCons(func() any { if (alTail(r) == 0) { return cl }; return alCons(alHead(cl), alHead(r)) }(), alTail(r))
			} else {
				return alCons(cl, 0)
			}
		}()
		return xaoT15LgClausesLoop(
			alTail(cls),
			orig,
			shadow,
			intVars,
			impureFns,
			depth,
			alCons(alHead(a), acc),
			alWrap((cnt + alTail(a))),
		)
	}
}

// Rewrite the bodies of `match` clauses, each under its pattern's binders.
// local
func xaoT15LgClauses(cls any, shadow any, intVars any, impureFns any, depth int64) any {
	return xaoT15LgClausesLoop(cls, cls, shadow, intVars, impureFns, depth, nil, 0)
}

// Rewrite a binding form whose binders (in `binder-part`) shadow names for the remaining subforms.
// local
func xaoT15LgBinding(e any, nskip int64, sh2 any, shadow any, intVars any, impureFns any, depth int64) any {
	head := xaoT15Take(e, nskip)
	tailf := xaoT15Drop(e, nskip)
	r := xaoT15LgList(tailf, sh2, intVars, impureFns, depth)
	if (alTail(r) == 0) {
		return alCons(e, 0)
	} else {
		return alCons(xaoAppendFast(head, alHead(r)), alTail(r))
	}
}

// First `n` elements of a list.
// local
func xaoT15Take(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return nil
	} else {
		return alCons(alHead(xs), xaoT15Take(alTail(xs), alWrap((n - 1))))
	}
}

// The list after its first `n` elements.
// local
func xaoT15Drop(xs any, n int64) any {
	if ((n <= 0) || (!pairp(xs))) {
		return xs
	} else {
		return xaoT15Drop(alTail(xs), alWrap((n - 1)))
	}
}

// Depth-bounded literal-get rewriter (capped at depth 512 so hostile deep ASTs stay untouched without stack overflow).
func xaoT15LgExprD(e any, shadow any, intVars any, impureFns any, depth int64) any {
	if (depth >= 512) {
		return alCons(e, 0)
	} else if (!(pairp(e) && alTruthy(xaoProperListP(e)))) {
		return alCons(e, 0)
	} else if (!symbolp(alHead(e))) {
		return xaoT15LgList(e, shadow, intVars, impureFns, alWrap((depth + 1)))
	} else if alEq(alHead(e), alSym("pack-dyn")) {
		return xaoT18bLitgetPackD(e, shadow, intVars, impureFns, alWrap((depth + 1)))
	} else if alTruthy(xaoT15LgOpaqueHeadP(alHead(e))) {
		return alCons(e, 0)
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		if pairp(alTail(e)) {
			return xaoT15LgBinding(
				e,
				2,
				xaoT15LetBinders(alHead(alTail(e)), shadow),
				shadow,
				xaoT15FormIv(e, intVars),
				impureFns,
				alWrap((depth + 1)),
			)
		} else {
			return alCons(e, 0)
		}
	} else if alEq(alHead(e), alSym("lambda")) {
		if (pairp(alTail(e)) && alTruthy(xaoProperListP(alHead(alTail(e))))) {
			return xaoT15LgBinding(
				e,
				2,
				xaoShadowAddParams(alHead(alTail(e)), shadow),
				shadow,
				xaoT15FormIv(e, intVars),
				impureFns,
				alWrap((depth + 1)),
			)
		} else {
			return alCons(e, 0)
		}
	} else if alTruthy(member(alHead(e), []any{alSym("bind"), alSym("mv-let")})) {
		if (pairp(alTail(e)) && pairp(alTail(alTail(e))) && alTruthy(xaoProperListP(alHead(alTail(e))))) {
			return xaoT15LgBinding(
				e,
				3,
				xaoShadowAddParams(alHead(alTail(e)), shadow),
				shadow,
				xaoT15FormIv(e, intVars),
				impureFns,
				alWrap((depth + 1)),
			)
		} else {
			return alCons(e, 0)
		}
	} else if alEq(alHead(e), alSym("match")) {
		if pairp(alTail(e)) {
			s := xaoT15LgExprD(alHead(alTail(e)), shadow, intVars, impureFns, alWrap((depth + 1)))
			c := xaoT15LgClauses(alTail(alTail(e)), shadow, intVars, impureFns, alWrap((depth + 1)))
			if ((alTail(s) == 0) && (alTail(c) == 0)) {
				return alCons(e, 0)
			} else {
				return alCons(alCons(alSym("match"), alCons(alHead(s), alHead(c))), alWrap((alTail(s) + alTail(c))))
			}
		} else {
			return alCons(e, 0)
		}
	} else if alHas(shadow, alHead(e)) {
		r := xaoT15LgList(alTail(e), shadow, intVars, impureFns, alWrap((depth + 1)))
		if (alTail(r) == 0) {
			return alCons(e, 0)
		} else {
			return alCons(alCons(alHead(e), alHead(r)), alTail(r))
		}
	} else {
		v := xaoT15LitgetStep(e, shadow, intVars, impureFns)
		if alEq(v, alSym("none")) {
			r := xaoT15LgList(alTail(e), shadow, intVars, impureFns, alWrap((depth + 1)))
			if (alTail(r) == 0) {
				return alCons(e, 0)
			} else {
				return alCons(alCons(alHead(e), alHead(r)), alTail(r))
			}
		} else {
			r := xaoT15LgExprD(v, shadow, intVars, impureFns, alWrap((depth + 1)))
			return alCons(alHead(r), alWrap((alTail(r) + 1)))
		}
	}
}

// Rewrite literal-get redexes bottom-up inside one expression, tracking the binders of `let`, `let*`, `par-let`,
// `lambda`, `bind`, `mv-let` and `match`; quoted data and the forms the optimizer never enters are left alone.
// Returns `(new-expr . count)`.
func xaoT15LgExpr(e any, shadow any, intVars any, impureFns any) any {
	return xaoT15LgExprD(e, shadow, intVars, impureFns, 0)
}

// Shadow map in force for the subforms of `e`: the outer map extended by every binder `e` introduces when it is a
// binding form. The verifier uses it for all subforms; the rewriter never rewrites the subforms outside a binder's
// scope (initializers, producers), so a verified rewrite always lies inside the scope this map describes.
func xaoT15FormShadow(e any, shadow any) any {
	if (!(pairp(e) && pairp(alTail(e)))) {
		return shadow
	} else if alTruthy(member(alHead(e), []any{alSym("let"), alSym("let*"), alSym("par-let")})) {
		return xaoT15LetBinders(alHead(alTail(e)), shadow)
	} else if alTruthy(member(alHead(e), []any{alSym("lambda"), alSym("bind"), alSym("mv-let")})) {
		if alTruthy(xaoProperListP(alHead(alTail(e)))) {
			return xaoShadowAddParams(alHead(alTail(e)), shadow)
		} else {
			return shadow
		}
	} else if alEq(alHead(e), alSym("match")) {
		return xaoT15ClsPatSyms(alTail(alTail(e)), shadow)
	} else {
		return shadow
	}
}

// Heads whose subforms the literal-get rewriter never enters.
func xaoT15LgOpaqueHeadP(h any) bool {
	return (symbolp(h) &&
		(!(member(
			h,
			[]any{
				alSym("quote"),
				alSym("quasiquote"),
				alSym("unquote"),
				alSym("unquote-splicing"),
				alSym("->>"),
				alSym("module"),
				alSym("import"),
				alSym("defvar"),
				alSym("defmacro"),
				alSym("recv-match"),
				alSym("if-some"),
				alSym("when-some"),
				alSym("if-match"),
				alSym("when-match"),
			},
		) == nil)))
}

// Apply the literal-get law to a def body (a list of forms), returning `(new-body . count)`. The law is disabled
// outright when any law builtin is shadowed at the def's scope (a parameter or a top-level definition).
func xaoT15LitgetBody(body any, shadow any, intVars any, impureFns any) any {
	if alTruthy(xaoT15LitgetShadowedP(shadow)) {
		return alCons(body, 0)
	} else {
		return xaoT15LgList(body, shadow, intVars, impureFns, 0)
	}
}

// Sentinel entry in the builtin-law name map that enables the literal-get law. Its space-led name can never be a
// law name (custom law names that start with a space are rejected), and it is added only outside both certifying
// paths (`--emit-lean-proof` and `--equiv-orig`).
func xaoT15LitgetFlag() any {
	return alSym(" litget")
}

// True when the literal-get law may run for a def: never under the Lean-certificate mode and only when enabled.
func xaoT15LitgetOnP(requireLeanCert bool, bmap any) bool {
	return ((!alTruthy(requireLeanCert)) && (!(bmap == nil)) && alHas(bmap, xaoT15LitgetFlag()))
}

// One `(:type Name T)` associated type binding of an impl body.
func xaoT15AssocBindingP(m any) bool {
	return (pairp(m) &&
		alTruthy(xaoProperListP(m)) &&
		alTruthy(xaoListLenEq(m, 3)) &&
		alTruthy(xaoT15SymIsP(alHead(m), ":type")) &&
		alTruthy(xaoT15TvarP(alHead(alTail(m)))))
}

// Impl members without their associated type bindings, which are declarations rather than calls (so the macro
// guard must not read them as top-level macro invocations).
func xaoT15DropAssocBindings(ms any) any {
	if (!pairp(ms)) {
		return nil
	} else if alTruthy(xaoT15AssocBindingP(alHead(ms))) {
		return xaoT15DropAssocBindings(alTail(ms))
	} else {
		return alCons(alHead(ms), xaoT15DropAssocBindings(alTail(ms)))
	}
}

